// script / BUCHHOLZ mission section, agent 1 round 69: buchholz level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_buchholz_PrintScriptMessage (00765790): the texts event, dialogue, hint, ^3Hint: , todo, ^1TODO: , radio, [Radio]: , buildnote, ^5BuildNote: , Someone: ; calls ScriptString_FromRep, ScriptString_Equals, ScriptString_FromText, ScriptString_Concat, ScriptString_Assign, ScriptString_Release, BroLvl_pianlupo_SendGameMessageBold, ScrHandle_GetString2B50, ScrHandle_GetString2D28, ScriptString_ConcatText; the script interface's 0x922188; a loop; an SEH frame
void BroLvl_buchholz_PrintScriptMessage(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00765790 push 0xFFFFFFFF
    Push(c, 0x367E10u);  // 00765792 push 0x367E10
    c.eax = R32(c.fs_base);  // 00765797 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0076579D push eax
    W32(c.fs_base, c.esp);  // 0076579E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 007657A5 sub esp, 0x28
    Push(c, c.ebx);  // 007657A8 push ebx
    Push(c, c.esi);  // 007657A9 push esi
    c.esi = R32(c.esp + 0x40u);  // 007657AA mov esi, [esp+0x40]
    Push(c, 0x6730AE8u);  // 007657AE push 0x6730AE8
    Push(c, c.esi);  // 007657B3 push esi
    W32(c.esp + 0x40u, 0x1u);  // 007657B4 mov dword ptr [esp+0x40], 0x01
    CallAt(c, R32(0x922188u), 0x007657C2);  // 007657BC call [0x00922188]
    c.eax = R32(c.esp + 0x4Cu);  // 007657C2 mov eax, [esp+0x4C]
    c.esp = c.esp + 0x8u;  // 007657C6 add esp, 0x08
    if (c.eax == 0) goto loc_0076586B;  // 007657CB jz 0x0076586B
    Push(c, 0x0u);  // 007657D1 push 0x00
    c.ecx = c.esp + 0x10u;  // 007657D3 lea ecx, [esp+0x10]
    CallAt(c, 0x0011D5D0, 0x007657DC);  // 007657D7 call 0x0011D5D0
    c.eax = c.esp + 0x44u;  // 007657DC lea eax, [esp+0x44]
    Push(c, 0x81094Cu);  // 007657E0 push 0x81094C
    SetLow8(c.ebx, 0x2u);  // 007657E5 mov bl, 0x02
    Push(c, c.eax);  // 007657E7 push eax
    W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 007657E8 mov byte ptr [esp+0x40], bl
    CallAt(c, 0x0011D7C0, 0x007657F1);  // 007657EC call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 007657F1 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_0076589B;  // 007657F6 jz 0x0076589B
    Push(c, 0x810948u);  // 007657FC push 0x810948
    c.ecx = c.esp + 0x44u;  // 00765801 lea ecx, [esp+0x44]
    CallAt(c, 0x0011EB50, 0x0076580A);  // 00765805 call 0x0011EB50
    c.ecx = c.esp + 0x48u;  // 0076580A lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 0076580E push ecx
    c.edx = c.esp + 0x44u;  // 0076580F lea edx, [esp+0x44]
    Push(c, c.edx);  // 00765813 push edx
    c.eax = c.esp + 0x18u;  // 00765814 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00765818 push eax
    W8(c.esp + 0x44u, uint8_t(0x3u));  // 00765819 mov byte ptr [esp+0x44], 0x03
    CallAt(c, 0x0011E340, 0x00765823);  // 0076581E call 0x0011E340
    c.esp = c.esp + 0xCu;  // 00765823 add esp, 0x0C
    Push(c, c.eax);  // 00765826 push eax
    c.ecx = c.esp + 0x10u;  // 00765827 lea ecx, [esp+0x10]
    W8(c.esp + 0x3Cu, uint8_t(0x4u));  // 0076582B mov byte ptr [esp+0x3C], 0x04
    CallAt(c, 0x0011D600, 0x00765835);  // 00765830 call 0x0011D600
    W8(c.esp + 0x38u, uint8_t(0x3u));  // 00765835 mov byte ptr [esp+0x38], 0x03
loc_0076583A:
    c.ecx = c.esp + 0x10u;  // 0076583A lea ecx, [esp+0x10]
    CallAt(c, 0x0011D640, 0x00765843);  // 0076583E call 0x0011D640
    c.ecx = c.esp + 0x40u;  // 00765843 lea ecx, [esp+0x40]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 00765847 mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x00765850);  // 0076584B call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 00765850 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00765854 push ecx
    CallAt(c, 0x00660590, 0x0076585A);  // 00765855 call 0x00660590
    c.esp = c.esp + 0x4u;  // 0076585A add esp, 0x04
loc_0076585D:
    c.ecx = c.esp + 0xCu;  // 0076585D lea ecx, [esp+0x0C]
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 00765861 mov byte ptr [esp+0x38], 0x01
    CallAt(c, 0x0011D640, 0x0076586B);  // 00765866 call 0x0011D640
loc_0076586B:
    c.ecx = c.esp + 0x44u;  // 0076586B lea ecx, [esp+0x44]
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 0076586F mov byte ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D640, 0x00765879);  // 00765874 call 0x0011D640
    c.ecx = c.esp + 0x48u;  // 00765879 lea ecx, [esp+0x48]
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 0076587D mov dword ptr [esp+0x38], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0076588A);  // 00765885 call 0x0011D640
    c.ecx = R32(c.esp + 0x30u);  // 0076588A mov ecx, [esp+0x30]
    c.esi = Pop(c);  // 0076588E pop esi
    W32(c.fs_base, c.ecx);  // 0076588F mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00765896 pop ebx
    c.esp = c.esp + 0x34u;  // 00765897 add esp, 0x34
    return Ret(c);  // 0076589A ret
loc_0076589B:
    c.ecx = c.esp + 0x44u;  // 0076589B lea ecx, [esp+0x44]
    Push(c, 0x81093Cu);  // 0076589F push 0x81093C
    Push(c, c.ecx);  // 007658A4 push ecx
    CallAt(c, 0x0011D7C0, 0x007658AA);  // 007658A5 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 007658AA add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 007658AF jz 0x00765A0B
        c.edx = c.esp + 0x48u;  // 007658B5 lea edx, [esp+0x48]
        Push(c, c.edx);  // 007658B9 push edx
        c.ecx = c.esp + 0x10u;  // 007658BA lea ecx, [esp+0x10]
        CallAt(c, 0x0011D600, 0x007658C3);  // 007658BE call 0x0011D600
        c.ecx = c.esp + 0x10u;  // 007658C3 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 007658C7 push ecx
        c.ecx = c.esp + 0x44u;  // 007658C8 lea ecx, [esp+0x44]
        CallAt(c, 0x00119EF0, 0x007658D1);  // 007658CC call 0x00119EF0
        ua = R32(c.eax); ub = 0x0u;
        c.ecx = c.esp + 0x10u;  // 007658D4 lea ecx, [esp+0x10]
        W8(c.esp + 0xBu, uint8_t((ua != ub) ? 1u : 0u));  // 007658D8 setnz byte ptr [esp+0x0B]
        CallAt(c, 0x0011D640, 0x007658E2);  // 007658DD call 0x0011D640
        SetLow8(c.eax, uint32_t(R8(c.esp + 0xBu)));  // 007658E2 mov al, byte ptr [esp+0x0B]
        if ((c.eax & 0xFF) == 0) goto loc_00765B73;  // 007658E8 jz 0x00765B73
        Push(c, 0x8207A4u);  // 007658EE push 0x8207A4
        c.ecx = c.esp + 0x14u;  // 007658F3 lea ecx, [esp+0x14]
        CallAt(c, 0x0011EB50, 0x007658FC);  // 007658F7 call 0x0011EB50
        c.edx = c.esp + 0x2Cu;  // 007658FC lea edx, [esp+0x2C]
        Push(c, c.edx);  // 00765900 push edx
        c.ecx = c.esp + 0x44u;  // 00765901 lea ecx, [esp+0x44]
        W8(c.esp + 0x3Cu, uint8_t(0xDu));  // 00765905 mov byte ptr [esp+0x3C], 0x0D
        CallAt(c, 0x0011CAE0, 0x0076590F);  // 0076590A call 0x0011CAE0
        c.esi = c.eax;  // 0076590F mov esi, eax
        c.eax = c.esp + 0x28u;  // 00765911 lea eax, [esp+0x28]
        Push(c, c.eax);  // 00765915 push eax
        c.ecx = c.esp + 0x44u;  // 00765916 lea ecx, [esp+0x44]
        W8(c.esp + 0x3Cu, uint8_t(0xEu));  // 0076591A mov byte ptr [esp+0x3C], 0x0E
        CallAt(c, 0x00119EF0, 0x00765924);  // 0076591F call 0x00119EF0
        Push(c, c.eax);  // 00765924 push eax
        c.ecx = c.esp + 0x14u;  // 00765925 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00765929 push ecx
        c.edx = c.esp + 0x2Cu;  // 0076592A lea edx, [esp+0x2C]
        Push(c, c.edx);  // 0076592E push edx
        W8(c.esp + 0x44u, uint8_t(0xFu));  // 0076592F mov byte ptr [esp+0x44], 0x0F
        CallAt(c, 0x0011E340, 0x00765939);  // 00765934 call 0x0011E340
        Push(c, 0x8207A0u);  // 00765939 push 0x8207A0
        Push(c, c.eax);  // 0076593E push eax
        c.eax = c.esp + 0x34u;  // 0076593F lea eax, [esp+0x34]
        Push(c, c.eax);  // 00765943 push eax
        W8(c.esp + 0x50u, uint8_t(0x10u));  // 00765944 mov byte ptr [esp+0x50], 0x10
        CallAt(c, 0x0011EEC0, 0x0076594E);  // 00765949 call 0x0011EEC0
        Push(c, c.esi);  // 0076594E push esi
        Push(c, c.eax);  // 0076594F push eax
        c.ecx = c.esp + 0x3Cu;  // 00765950 lea ecx, [esp+0x3C]
        Push(c, c.ecx);  // 00765954 push ecx
        W8(c.esp + 0x5Cu, uint8_t(0x11u));  // 00765955 mov byte ptr [esp+0x5C], 0x11
        CallAt(c, 0x0011E340, 0x0076595F);  // 0076595A call 0x0011E340
        Push(c, 0x810938u);  // 0076595F push 0x810938
        Push(c, c.eax);  // 00765964 push eax
        c.edx = c.esp + 0x44u;  // 00765965 lea edx, [esp+0x44]
        Push(c, c.edx);  // 00765969 push edx
        W8(c.esp + 0x68u, uint8_t(0x12u));  // 0076596A mov byte ptr [esp+0x68], 0x12
        CallAt(c, 0x0011EEC0, 0x00765974);  // 0076596F call 0x0011EEC0
        c.ecx = c.esp + 0x3Cu;  // 00765974 lea ecx, [esp+0x3C]
        Push(c, c.ecx);  // 00765978 push ecx
        Push(c, c.eax);  // 00765979 push eax
        c.edx = c.esp + 0x4Cu;  // 0076597A lea edx, [esp+0x4C]
        Push(c, c.edx);  // 0076597E push edx
        W8(c.esp + 0x74u, uint8_t(0x13u));  // 0076597F mov byte ptr [esp+0x74], 0x13
        CallAt(c, 0x0011E340, 0x00765989);  // 00765984 call 0x0011E340
        Push(c, c.eax);  // 00765989 push eax
        W8(c.esp + 0x78u, uint8_t(0x14u));  // 0076598A mov byte ptr [esp+0x78], 0x14
        CallAt(c, 0x00660590, 0x00765994);  // 0076598F call 0x00660590
        c.esp = c.esp + 0x40u;  // 00765994 add esp, 0x40
        c.ecx = c.esp + 0x14u;  // 00765997 lea ecx, [esp+0x14]
        W8(c.esp + 0x38u, uint8_t(0x13u));  // 0076599B mov byte ptr [esp+0x38], 0x13
        CallAt(c, 0x0011D640, 0x007659A5);  // 007659A0 call 0x0011D640
        c.ecx = c.esp + 0x18u;  // 007659A5 lea ecx, [esp+0x18]
        W8(c.esp + 0x38u, uint8_t(0x12u));  // 007659A9 mov byte ptr [esp+0x38], 0x12
        CallAt(c, 0x0011D640, 0x007659B3);  // 007659AE call 0x0011D640
        c.ecx = c.esp + 0x1Cu;  // 007659B3 lea ecx, [esp+0x1C]
        W8(c.esp + 0x38u, uint8_t(0x11u));  // 007659B7 mov byte ptr [esp+0x38], 0x11
        CallAt(c, 0x0011D640, 0x007659C1);  // 007659BC call 0x0011D640
        c.ecx = c.esp + 0x20u;  // 007659C1 lea ecx, [esp+0x20]
        W8(c.esp + 0x38u, uint8_t(0x10u));  // 007659C5 mov byte ptr [esp+0x38], 0x10
        CallAt(c, 0x0011D640, 0x007659CF);  // 007659CA call 0x0011D640
        c.ecx = c.esp + 0x24u;  // 007659CF lea ecx, [esp+0x24]
        W8(c.esp + 0x38u, uint8_t(0xFu));  // 007659D3 mov byte ptr [esp+0x38], 0x0F
        CallAt(c, 0x0011D640, 0x007659DD);  // 007659D8 call 0x0011D640
        c.ecx = c.esp + 0x28u;  // 007659DD lea ecx, [esp+0x28]
        W8(c.esp + 0x38u, uint8_t(0xEu));  // 007659E1 mov byte ptr [esp+0x38], 0x0E
        CallAt(c, 0x0011D640, 0x007659EB);  // 007659E6 call 0x0011D640
        c.ecx = c.esp + 0x2Cu;  // 007659EB lea ecx, [esp+0x2C]
        W8(c.esp + 0x38u, uint8_t(0xDu));  // 007659EF mov byte ptr [esp+0x38], 0x0D
        CallAt(c, 0x0011D640, 0x007659F9);  // 007659F4 call 0x0011D640
        W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 007659F9 mov byte ptr [esp+0x38], bl
        c.ecx = c.esp + 0x10u;  // 007659FD lea ecx, [esp+0x10]
        CallAt(c, 0x0011D640, 0x00765A06);  // 00765A01 call 0x0011D640
        goto loc_0076585D;  // 00765A06 jmp 0x0076585D
    }
    c.eax = c.esp + 0x44u;  // 00765A0B lea eax, [esp+0x44]
    Push(c, 0x833094u);  // 00765A0F push 0x833094
    Push(c, c.eax);  // 00765A14 push eax
    CallAt(c, 0x0011D7C0, 0x00765A1A);  // 00765A15 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00765A1A add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 00765A1F jz 0x00765A64
        Push(c, 0x81092Cu);  // 00765A21 push 0x81092C
        c.ecx = c.esp + 0x44u;  // 00765A26 lea ecx, [esp+0x44]
        CallAt(c, 0x0011EB50, 0x00765A2F);  // 00765A2A call 0x0011EB50
        c.ecx = c.esp + 0x48u;  // 00765A2F lea ecx, [esp+0x48]
        Push(c, c.ecx);  // 00765A33 push ecx
        c.edx = c.esp + 0x44u;  // 00765A34 lea edx, [esp+0x44]
        Push(c, c.edx);  // 00765A38 push edx
        c.eax = c.esp + 0x18u;  // 00765A39 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00765A3D push eax
        W8(c.esp + 0x44u, uint8_t(0x5u));  // 00765A3E mov byte ptr [esp+0x44], 0x05
        CallAt(c, 0x0011E340, 0x00765A48);  // 00765A43 call 0x0011E340
        c.esp = c.esp + 0xCu;  // 00765A48 add esp, 0x0C
        Push(c, c.eax);  // 00765A4B push eax
        c.ecx = c.esp + 0x10u;  // 00765A4C lea ecx, [esp+0x10]
        W8(c.esp + 0x3Cu, uint8_t(0x6u));  // 00765A50 mov byte ptr [esp+0x3C], 0x06
        CallAt(c, 0x0011D600, 0x00765A5A);  // 00765A55 call 0x0011D600
        W8(c.esp + 0x38u, uint8_t(0x5u));  // 00765A5A mov byte ptr [esp+0x38], 0x05
        goto loc_0076583A;  // 00765A5F jmp 0x0076583A
    }
    c.ecx = c.esp + 0x44u;  // 00765A64 lea ecx, [esp+0x44]
    Push(c, 0x810924u);  // 00765A68 push 0x810924
    Push(c, c.ecx);  // 00765A6D push ecx
    CallAt(c, 0x0011D7C0, 0x00765A73);  // 00765A6E call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00765A73 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 00765A78 jz 0x00765ABD
        Push(c, 0x810918u);  // 00765A7A push 0x810918
        c.ecx = c.esp + 0x44u;  // 00765A7F lea ecx, [esp+0x44]
        CallAt(c, 0x0011EB50, 0x00765A88);  // 00765A83 call 0x0011EB50
        c.edx = c.esp + 0x48u;  // 00765A88 lea edx, [esp+0x48]
        Push(c, c.edx);  // 00765A8C push edx
        c.eax = c.esp + 0x44u;  // 00765A8D lea eax, [esp+0x44]
        Push(c, c.eax);  // 00765A91 push eax
        c.ecx = c.esp + 0x18u;  // 00765A92 lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 00765A96 push ecx
        W8(c.esp + 0x44u, uint8_t(0x7u));  // 00765A97 mov byte ptr [esp+0x44], 0x07
        CallAt(c, 0x0011E340, 0x00765AA1);  // 00765A9C call 0x0011E340
        c.esp = c.esp + 0xCu;  // 00765AA1 add esp, 0x0C
        Push(c, c.eax);  // 00765AA4 push eax
        c.ecx = c.esp + 0x10u;  // 00765AA5 lea ecx, [esp+0x10]
        W8(c.esp + 0x3Cu, uint8_t(0x8u));  // 00765AA9 mov byte ptr [esp+0x3C], 0x08
        CallAt(c, 0x0011D600, 0x00765AB3);  // 00765AAE call 0x0011D600
        W8(c.esp + 0x38u, uint8_t(0x7u));  // 00765AB3 mov byte ptr [esp+0x38], 0x07
        goto loc_0076583A;  // 00765AB8 jmp 0x0076583A
    }
    c.edx = c.esp + 0x44u;  // 00765ABD lea edx, [esp+0x44]
    Push(c, 0x8078A8u);  // 00765AC1 push 0x8078A8
    Push(c, c.edx);  // 00765AC6 push edx
    CallAt(c, 0x0011D7C0, 0x00765ACC);  // 00765AC7 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00765ACC add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 00765AD1 jz 0x00765B16
        Push(c, 0x820794u);  // 00765AD3 push 0x820794
        c.ecx = c.esp + 0x44u;  // 00765AD8 lea ecx, [esp+0x44]
        CallAt(c, 0x0011EB50, 0x00765AE1);  // 00765ADC call 0x0011EB50
        c.eax = c.esp + 0x48u;  // 00765AE1 lea eax, [esp+0x48]
        Push(c, c.eax);  // 00765AE5 push eax
        c.ecx = c.esp + 0x44u;  // 00765AE6 lea ecx, [esp+0x44]
        Push(c, c.ecx);  // 00765AEA push ecx
        c.edx = c.esp + 0x18u;  // 00765AEB lea edx, [esp+0x18]
        Push(c, c.edx);  // 00765AEF push edx
        W8(c.esp + 0x44u, uint8_t(0x9u));  // 00765AF0 mov byte ptr [esp+0x44], 0x09
        CallAt(c, 0x0011E340, 0x00765AFA);  // 00765AF5 call 0x0011E340
        c.esp = c.esp + 0xCu;  // 00765AFA add esp, 0x0C
        Push(c, c.eax);  // 00765AFD push eax
        c.ecx = c.esp + 0x10u;  // 00765AFE lea ecx, [esp+0x10]
        W8(c.esp + 0x3Cu, uint8_t(0xAu));  // 00765B02 mov byte ptr [esp+0x3C], 0x0A
        CallAt(c, 0x0011D600, 0x00765B0C);  // 00765B07 call 0x0011D600
        W8(c.esp + 0x38u, uint8_t(0x9u));  // 00765B0C mov byte ptr [esp+0x38], 0x09
        goto loc_0076583A;  // 00765B11 jmp 0x0076583A
    }
    c.eax = c.esp + 0x44u;  // 00765B16 lea eax, [esp+0x44]
    Push(c, 0x820788u);  // 00765B1A push 0x820788
    Push(c, c.eax);  // 00765B1F push eax
    CallAt(c, 0x0011D7C0, 0x00765B25);  // 00765B20 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00765B25 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_0076585D;  // 00765B2A jz 0x0076585D
    Push(c, 0x820778u);  // 00765B30 push 0x820778
    c.ecx = c.esp + 0x44u;  // 00765B35 lea ecx, [esp+0x44]
    CallAt(c, 0x0011EB50, 0x00765B3E);  // 00765B39 call 0x0011EB50
    c.ecx = c.esp + 0x48u;  // 00765B3E lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 00765B42 push ecx
    c.edx = c.esp + 0x44u;  // 00765B43 lea edx, [esp+0x44]
    Push(c, c.edx);  // 00765B47 push edx
    c.eax = c.esp + 0x18u;  // 00765B48 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00765B4C push eax
    W8(c.esp + 0x44u, uint8_t(0xBu));  // 00765B4D mov byte ptr [esp+0x44], 0x0B
    CallAt(c, 0x0011E340, 0x00765B57);  // 00765B52 call 0x0011E340
    c.esp = c.esp + 0xCu;  // 00765B57 add esp, 0x0C
    Push(c, c.eax);  // 00765B5A push eax
    c.ecx = c.esp + 0x10u;  // 00765B5B lea ecx, [esp+0x10]
    W8(c.esp + 0x3Cu, uint8_t(0xCu));  // 00765B5F mov byte ptr [esp+0x3C], 0x0C
    CallAt(c, 0x0011D600, 0x00765B69);  // 00765B64 call 0x0011D600
    W8(c.esp + 0x38u, uint8_t(0xBu));  // 00765B69 mov byte ptr [esp+0x38], 0x0B
    goto loc_0076583A;  // 00765B6E jmp 0x0076583A
loc_00765B73:
    c.eax = R32(0x922078u);  // 00765B73 mov eax, [0x00922078]
    if (c.eax != 0) {  // 00765B7A jz 0x00765B81
        c.eax = c.eax + 0x4u;  // 00765B7C add eax, 0x04
        goto loc_00765B83;  // 00765B7F jmp 0x00765B83
    }
    c.eax = 0u;  // 00765B81 xor eax, eax
loc_00765B83:
    ua = c.esi; ub = R32(c.eax);
    c.ecx = c.esp + 0x40u;  // 00765B85 lea ecx, [esp+0x40]
    if (ua == ub) {  // 00765B89 jnz 0x00765BDC
        Push(c, 0x82076Cu);  // 00765B8B push 0x82076C
        CallAt(c, 0x0011EB50, 0x00765B95);  // 00765B90 call 0x0011EB50
        c.eax = c.esp + 0x48u;  // 00765B95 lea eax, [esp+0x48]
        Push(c, c.eax);  // 00765B99 push eax
        c.ecx = c.esp + 0x44u;  // 00765B9A lea ecx, [esp+0x44]
        Push(c, c.ecx);  // 00765B9E push ecx
        c.edx = c.esp + 0x34u;  // 00765B9F lea edx, [esp+0x34]
        Push(c, c.edx);  // 00765BA3 push edx
        W8(c.esp + 0x44u, uint8_t(0x15u));  // 00765BA4 mov byte ptr [esp+0x44], 0x15
        CallAt(c, 0x0011E340, 0x00765BAE);  // 00765BA9 call 0x0011E340
        Push(c, c.eax);  // 00765BAE push eax
        W8(c.esp + 0x48u, uint8_t(0x16u));  // 00765BAF mov byte ptr [esp+0x48], 0x16
        CallAt(c, 0x00660590, 0x00765BB9);  // 00765BB4 call 0x00660590
        c.esp = c.esp + 0x10u;  // 00765BB9 add esp, 0x10
        c.ecx = c.esp + 0x2Cu;  // 00765BBC lea ecx, [esp+0x2C]
        W8(c.esp + 0x38u, uint8_t(0x15u));  // 00765BC0 mov byte ptr [esp+0x38], 0x15
        CallAt(c, 0x0011D640, 0x00765BCA);  // 00765BC5 call 0x0011D640
        c.ecx = c.esp + 0x40u;  // 00765BCA lea ecx, [esp+0x40]
        W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 00765BCE mov byte ptr [esp+0x38], bl
        CallAt(c, 0x0011D640, 0x00765BD7);  // 00765BD2 call 0x0011D640
        goto loc_0076585D;  // 00765BD7 jmp 0x0076585D
    }
    c.eax = c.esp + 0x20u;  // 00765BDC lea eax, [esp+0x20]
    Push(c, c.eax);  // 00765BE0 push eax
    CallAt(c, 0x0011CAE0, 0x00765BE6);  // 00765BE1 call 0x0011CAE0
    Push(c, 0x810938u);  // 00765BE6 push 0x810938
    Push(c, c.eax);  // 00765BEB push eax
    c.ecx = c.esp + 0x2Cu;  // 00765BEC lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 00765BF0 push ecx
    W8(c.esp + 0x44u, uint8_t(0x17u));  // 00765BF1 mov byte ptr [esp+0x44], 0x17
    CallAt(c, 0x0011EEC0, 0x00765BFB);  // 00765BF6 call 0x0011EEC0
    c.edx = c.esp + 0x18u;  // 00765BFB lea edx, [esp+0x18]
    Push(c, c.edx);  // 00765BFF push edx
    Push(c, c.eax);  // 00765C00 push eax
    c.eax = c.esp + 0x3Cu;  // 00765C01 lea eax, [esp+0x3C]
    Push(c, c.eax);  // 00765C05 push eax
    W8(c.esp + 0x50u, uint8_t(0x18u));  // 00765C06 mov byte ptr [esp+0x50], 0x18
    CallAt(c, 0x0011E340, 0x00765C10);  // 00765C0B call 0x0011E340
    Push(c, c.eax);  // 00765C10 push eax
    W8(c.esp + 0x54u, uint8_t(0x19u));  // 00765C11 mov byte ptr [esp+0x54], 0x19
    CallAt(c, 0x00660590, 0x00765C1B);  // 00765C16 call 0x00660590
    c.esp = c.esp + 0x1Cu;  // 00765C1B add esp, 0x1C
    c.ecx = c.esp + 0x28u;  // 00765C1E lea ecx, [esp+0x28]
    W8(c.esp + 0x38u, uint8_t(0x18u));  // 00765C22 mov byte ptr [esp+0x38], 0x18
    CallAt(c, 0x0011D640, 0x00765C2C);  // 00765C27 call 0x0011D640
    c.ecx = c.esp + 0x24u;  // 00765C2C lea ecx, [esp+0x24]
    W8(c.esp + 0x38u, uint8_t(0x17u));  // 00765C30 mov byte ptr [esp+0x38], 0x17
    CallAt(c, 0x0011D640, 0x00765C3A);  // 00765C35 call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 00765C3A lea ecx, [esp+0x20]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 00765C3E mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x00765C47);  // 00765C42 call 0x0011D640
    goto loc_0076585D;  // 00765C47 jmp 0x0076585D
}

// BroLvl_buchholz_InitLevelHashTables (0077B680): fills the level object's hash maps (hash to value) and its entity-array map; calls HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_464380, EntArrayMap_Index_PROLOGUE, DynArray_ReserveInt0_PROLOGUE
void BroLvl_buchholz_InitLevelHashTables(X86Context& c) {
    Push(c, c.ebp);  // 0077B680 push ebp
    c.ebp = c.esp;  // 0077B681 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF8u;  // 0077B683 and esp, 0xFFFFFFF8
    c.esp = c.esp - 0x10u;  // 0077B686 sub esp, 0x10
    c.ecx = R32(0x8CF5E8u);  // 0077B689 mov ecx, [0x008CF5E8]
    c.eax = R32(0x922078u);  // 0077B68F mov eax, [0x00922078]
    Push(c, c.ebx);  // 0077B694 push ebx
    Push(c, c.ebp);  // 0077B695 push ebp
    Push(c, c.esi);  // 0077B696 push esi
    W32(c.eax + 0x8D4u, c.ecx);  // 0077B697 mov [eax+0x8D4], ecx
    c.ecx = R32(0x922078u);  // 0077B69D mov ecx, [0x00922078]
    Push(c, c.edi);  // 0077B6A3 push edi
    c.edx = c.esp + 0x10u;  // 0077B6A4 lea edx, [esp+0x10]
    c.edi = 0x13C3D9C2u;  // 0077B6A8 mov edi, 0x13C3D9C2
    c.ebx = 0x18F3A8CEu;  // 0077B6AD mov ebx, 0x18F3A8CE
    Push(c, c.edx);  // 0077B6B2 push edx
    c.ecx = c.ecx + 0x19Cu;  // 0077B6B3 add ecx, 0x19C
    W32(c.esp + 0x1Cu, c.edi);  // 0077B6B9 mov [esp+0x1C], edi
    W32(c.esp + 0x14u, c.ebx);  // 0077B6BD mov [esp+0x14], ebx
    CallAt(c, 0x004641E0, 0x0077B6C6);  // 0077B6C1 call 0x004641E0
    c.esi = c.eax;  // 0077B6C6 mov esi, eax
    c.eax = c.esp + 0x18u;  // 0077B6C8 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0077B6CC push eax
    c.ecx = c.esp + 0x14u;  // 0077B6CD lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0077B6D1 push ecx
    c.ecx = c.esi;  // 0077B6D2 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0077B6D9);  // 0077B6D4 call 0x0045E6D0
    c.eax = R32(c.esp + 0x10u);  // 0077B6D9 mov eax, [esp+0x10]
    c.ecx = R32(c.esi + 0x8u);  // 0077B6DD mov ecx, [esi+0x08]
    c.ebp = 0u;  // 0077B6E0 xor ebp, ebp
    if (c.eax == c.ecx) {  // 0077B6E4 jnz 0x0077B701
        c.edx = c.esp + 0x18u;  // 0077B6E6 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0077B6EA push edx
        c.eax = c.esp + 0x14u;  // 0077B6EB lea eax, [esp+0x14]
        Push(c, c.eax);  // 0077B6EF push eax
        c.ecx = c.esi;  // 0077B6F0 mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 0077B6F2 mov [esp+0x20], edi
        W32(c.esp + 0x24u, c.ebp);  // 0077B6F6 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0077B6FF);  // 0077B6FA call 0x004608A0
        c.eax = R32(c.eax);  // 0077B6FF mov eax, [eax]
    }
    c.ecx = R32(0x8CC884u);  // 0077B701 mov ecx, [0x008CC884]
    W32(c.eax + 0xCu, c.ecx);  // 0077B707 mov [eax+0x0C], ecx
    c.ecx = R32(0x922078u);  // 0077B70A mov ecx, [0x00922078]
    c.edx = c.esp + 0x18u;  // 0077B710 lea edx, [esp+0x18]
    c.edi = 0x99C3DD0Bu;  // 0077B714 mov edi, 0x99C3DD0B
    Push(c, c.edx);  // 0077B719 push edx
    c.ecx = c.ecx + 0x19Cu;  // 0077B71A add ecx, 0x19C
    W32(c.esp + 0x14u, c.edi);  // 0077B720 mov [esp+0x14], edi
    W32(c.esp + 0x1Cu, c.ebx);  // 0077B724 mov [esp+0x1C], ebx
    CallAt(c, 0x004641E0, 0x0077B72D);  // 0077B728 call 0x004641E0
    c.esi = c.eax;  // 0077B72D mov esi, eax
    c.eax = c.esp + 0x10u;  // 0077B72F lea eax, [esp+0x10]
    Push(c, c.eax);  // 0077B733 push eax
    c.ecx = c.esp + 0x1Cu;  // 0077B734 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0077B738 push ecx
    c.ecx = c.esi;  // 0077B739 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0077B740);  // 0077B73B call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0077B740 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0077B747 jnz 0x0077B764
        c.edx = c.esp + 0x18u;  // 0077B749 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0077B74D push edx
        c.eax = c.esp + 0x14u;  // 0077B74E lea eax, [esp+0x14]
        Push(c, c.eax);  // 0077B752 push eax
        c.ecx = c.esi;  // 0077B753 mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 0077B755 mov [esp+0x20], edi
        W32(c.esp + 0x24u, c.ebp);  // 0077B759 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0077B762);  // 0077B75D call 0x004608A0
        c.eax = R32(c.eax);  // 0077B762 mov eax, [eax]
    }
    c.ecx = R32(0x8CC89Cu);  // 0077B764 mov ecx, [0x008CC89C]
    W32(c.eax + 0xCu, c.ecx);  // 0077B76A mov [eax+0x0C], ecx
    c.ecx = R32(0x922078u);  // 0077B76D mov ecx, [0x00922078]
    c.edx = c.esp + 0x18u;  // 0077B773 lea edx, [esp+0x18]
    c.edi = 0x21271036u;  // 0077B777 mov edi, 0x21271036
    Push(c, c.edx);  // 0077B77C push edx
    c.ecx = c.ecx + 0x19Cu;  // 0077B77D add ecx, 0x19C
    W32(c.esp + 0x14u, c.edi);  // 0077B783 mov [esp+0x14], edi
    W32(c.esp + 0x1Cu, c.ebx);  // 0077B787 mov [esp+0x1C], ebx
    CallAt(c, 0x004641E0, 0x0077B790);  // 0077B78B call 0x004641E0
    c.esi = c.eax;  // 0077B790 mov esi, eax
    c.eax = c.esp + 0x10u;  // 0077B792 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0077B796 push eax
    c.ecx = c.esp + 0x1Cu;  // 0077B797 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0077B79B push ecx
    c.ecx = c.esi;  // 0077B79C mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0077B7A3);  // 0077B79E call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0077B7A3 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0077B7AA jnz 0x0077B7C7
        c.edx = c.esp + 0x18u;  // 0077B7AC lea edx, [esp+0x18]
        Push(c, c.edx);  // 0077B7B0 push edx
        c.eax = c.esp + 0x14u;  // 0077B7B1 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0077B7B5 push eax
        c.ecx = c.esi;  // 0077B7B6 mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 0077B7B8 mov [esp+0x20], edi
        W32(c.esp + 0x24u, c.ebp);  // 0077B7BC mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0077B7C5);  // 0077B7C0 call 0x004608A0
        c.eax = R32(c.eax);  // 0077B7C5 mov eax, [eax]
    }
    c.ecx = R32(0x8CC890u);  // 0077B7C7 mov ecx, [0x008CC890]
    W32(c.eax + 0xCu, c.ecx);  // 0077B7CD mov [eax+0x0C], ecx
    c.ecx = R32(0x922078u);  // 0077B7D0 mov ecx, [0x00922078]
    c.edx = c.esp + 0x18u;  // 0077B7D6 lea edx, [esp+0x18]
    c.edi = 0xAF3E289Au;  // 0077B7DA mov edi, 0xAF3E289A
    c.ebp = 0xCCF134C0u;  // 0077B7DF mov ebp, 0xCCF134C0
    Push(c, c.edx);  // 0077B7E4 push edx
    c.ecx = c.ecx + 0x19Cu;  // 0077B7E5 add ecx, 0x19C
    W32(c.esp + 0x14u, c.edi);  // 0077B7EB mov [esp+0x14], edi
    W32(c.esp + 0x1Cu, c.ebp);  // 0077B7EF mov [esp+0x1C], ebp
    CallAt(c, 0x004641E0, 0x0077B7F8);  // 0077B7F3 call 0x004641E0
    c.esi = c.eax;  // 0077B7F8 mov esi, eax
    c.eax = c.esp + 0x10u;  // 0077B7FA lea eax, [esp+0x10]
    Push(c, c.eax);  // 0077B7FE push eax
    c.ecx = c.esp + 0x1Cu;  // 0077B7FF lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0077B803 push ecx
    c.ecx = c.esi;  // 0077B804 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0077B80B);  // 0077B806 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0077B80B mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0077B812 jnz 0x0077B833
        c.edx = c.esp + 0x18u;  // 0077B814 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0077B818 push edx
        c.eax = c.esp + 0x14u;  // 0077B819 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0077B81D push eax
        c.ecx = c.esi;  // 0077B81E mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 0077B820 mov [esp+0x20], edi
        W32(c.esp + 0x24u, 0x0u);  // 0077B824 mov dword ptr [esp+0x24], 0x00
        CallAt(c, 0x004608A0, 0x0077B831);  // 0077B82C call 0x004608A0
        c.eax = R32(c.eax);  // 0077B831 mov eax, [eax]
    }
    c.ecx = R32(0x8CC860u);  // 0077B833 mov ecx, [0x008CC860]
    W32(c.eax + 0xCu, c.ecx);  // 0077B839 mov [eax+0x0C], ecx
    c.ecx = R32(0x922078u);  // 0077B83C mov ecx, [0x00922078]
    c.edx = c.esp + 0x18u;  // 0077B842 lea edx, [esp+0x18]
    c.edi = 0x1C593687u;  // 0077B846 mov edi, 0x1C593687
    c.ebx = 0xAF4E289Au;  // 0077B84B mov ebx, 0xAF4E289A
    Push(c, c.edx);  // 0077B850 push edx
    c.ecx = c.ecx + 0x19Cu;  // 0077B851 add ecx, 0x19C
    W32(c.esp + 0x14u, c.edi);  // 0077B857 mov [esp+0x14], edi
    W32(c.esp + 0x1Cu, c.ebx);  // 0077B85B mov [esp+0x1C], ebx
    CallAt(c, 0x004641E0, 0x0077B864);  // 0077B85F call 0x004641E0
    c.esi = c.eax;  // 0077B864 mov esi, eax
    c.eax = c.esp + 0x10u;  // 0077B866 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0077B86A push eax
    c.ecx = c.esp + 0x1Cu;  // 0077B86B lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0077B86F push ecx
    c.ecx = c.esi;  // 0077B870 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0077B877);  // 0077B872 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0077B877 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0077B87E jnz 0x0077B89F
        c.edx = c.esp + 0x18u;  // 0077B880 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0077B884 push edx
        c.eax = c.esp + 0x14u;  // 0077B885 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0077B889 push eax
        c.ecx = c.esi;  // 0077B88A mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 0077B88C mov [esp+0x20], edi
        W32(c.esp + 0x24u, 0x0u);  // 0077B890 mov dword ptr [esp+0x24], 0x00
        CallAt(c, 0x004608A0, 0x0077B89D);  // 0077B898 call 0x004608A0
        c.eax = R32(c.eax);  // 0077B89D mov eax, [eax]
    }
    c.ecx = R32(0x8CC830u);  // 0077B89F mov ecx, [0x008CC830]
    W32(c.eax + 0xCu, c.ecx);  // 0077B8A5 mov [eax+0x0C], ecx
    c.ecx = R32(0x922078u);  // 0077B8A8 mov ecx, [0x00922078]
    c.edx = c.esp + 0x18u;  // 0077B8AE lea edx, [esp+0x18]
    Push(c, c.edx);  // 0077B8B2 push edx
    c.ecx = c.ecx + 0x19Cu;  // 0077B8B3 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebp);  // 0077B8B9 mov [esp+0x14], ebp
    W32(c.esp + 0x1Cu, c.ebx);  // 0077B8BD mov [esp+0x1C], ebx
    CallAt(c, 0x004641E0, 0x0077B8C6);  // 0077B8C1 call 0x004641E0
    c.esi = c.eax;  // 0077B8C6 mov esi, eax
    c.eax = c.esp + 0x10u;  // 0077B8C8 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0077B8CC push eax
    c.ecx = c.esp + 0x1Cu;  // 0077B8CD lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0077B8D1 push ecx
    c.ecx = c.esi;  // 0077B8D2 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0077B8D9);  // 0077B8D4 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0077B8D9 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0077B8E0 jnz 0x0077B901
        c.edx = c.esp + 0x18u;  // 0077B8E2 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0077B8E6 push edx
        c.eax = c.esp + 0x14u;  // 0077B8E7 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0077B8EB push eax
        c.ecx = c.esi;  // 0077B8EC mov ecx, esi
        W32(c.esp + 0x20u, c.ebp);  // 0077B8EE mov [esp+0x20], ebp
        W32(c.esp + 0x24u, 0x0u);  // 0077B8F2 mov dword ptr [esp+0x24], 0x00
        CallAt(c, 0x004608A0, 0x0077B8FF);  // 0077B8FA call 0x004608A0
        c.eax = R32(c.eax);  // 0077B8FF mov eax, [eax]
    }
    c.ecx = R32(0x8CC83Cu);  // 0077B901 mov ecx, [0x008CC83C]
    W32(c.eax + 0xCu, c.ecx);  // 0077B907 mov [eax+0x0C], ecx
    c.ecx = R32(0x922078u);  // 0077B90A mov ecx, [0x00922078]
    c.edx = c.esp + 0x18u;  // 0077B910 lea edx, [esp+0x18]
    c.edi = 0xEE26A0D2u;  // 0077B914 mov edi, 0xEE26A0D2
    Push(c, c.edx);  // 0077B919 push edx
    c.ecx = c.ecx + 0x19Cu;  // 0077B91A add ecx, 0x19C
    W32(c.esp + 0x14u, c.edi);  // 0077B920 mov [esp+0x14], edi
    W32(c.esp + 0x1Cu, c.ebx);  // 0077B924 mov [esp+0x1C], ebx
    CallAt(c, 0x004641E0, 0x0077B92D);  // 0077B928 call 0x004641E0
    c.esi = c.eax;  // 0077B92D mov esi, eax
    c.eax = c.esp + 0x10u;  // 0077B92F lea eax, [esp+0x10]
    Push(c, c.eax);  // 0077B933 push eax
    c.ecx = c.esp + 0x1Cu;  // 0077B934 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0077B938 push ecx
    c.ecx = c.esi;  // 0077B939 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0077B940);  // 0077B93B call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0077B940 mov eax, [esp+0x18]
    c.ecx = R32(c.esi + 0x8u);  // 0077B944 mov ecx, [esi+0x08]
    c.ebp = 0u;  // 0077B947 xor ebp, ebp
    if (c.eax == c.ecx) {  // 0077B94B jnz 0x0077B968
        c.edx = c.esp + 0x18u;  // 0077B94D lea edx, [esp+0x18]
        Push(c, c.edx);  // 0077B951 push edx
        c.eax = c.esp + 0x14u;  // 0077B952 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0077B956 push eax
        c.ecx = c.esi;  // 0077B957 mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 0077B959 mov [esp+0x20], edi
        W32(c.esp + 0x24u, c.ebp);  // 0077B95D mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0077B966);  // 0077B961 call 0x004608A0
        c.eax = R32(c.eax);  // 0077B966 mov eax, [eax]
    }
    c.ecx = R32(0x8CC854u);  // 0077B968 mov ecx, [0x008CC854]
    W32(c.eax + 0xCu, c.ecx);  // 0077B96E mov [eax+0x0C], ecx
    c.ecx = R32(0x922078u);  // 0077B971 mov ecx, [0x00922078]
    c.edx = c.esp + 0x18u;  // 0077B977 lea edx, [esp+0x18]
    c.edi = 0x7072AE8u;  // 0077B97B mov edi, 0x7072AE8
    Push(c, c.edx);  // 0077B980 push edx
    c.ecx = c.ecx + 0x19Cu;  // 0077B981 add ecx, 0x19C
    W32(c.esp + 0x14u, c.edi);  // 0077B987 mov [esp+0x14], edi
    W32(c.esp + 0x1Cu, c.ebx);  // 0077B98B mov [esp+0x1C], ebx
    CallAt(c, 0x004641E0, 0x0077B994);  // 0077B98F call 0x004641E0
    c.esi = c.eax;  // 0077B994 mov esi, eax
    c.eax = c.esp + 0x10u;  // 0077B996 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0077B99A push eax
    c.ecx = c.esp + 0x1Cu;  // 0077B99B lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0077B99F push ecx
    c.ecx = c.esi;  // 0077B9A0 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0077B9A7);  // 0077B9A2 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0077B9A7 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0077B9AE jnz 0x0077B9CB
        c.edx = c.esp + 0x18u;  // 0077B9B0 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0077B9B4 push edx
        c.eax = c.esp + 0x14u;  // 0077B9B5 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0077B9B9 push eax
        c.ecx = c.esi;  // 0077B9BA mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 0077B9BC mov [esp+0x20], edi
        W32(c.esp + 0x24u, c.ebp);  // 0077B9C0 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0077B9C9);  // 0077B9C4 call 0x004608A0
        c.eax = R32(c.eax);  // 0077B9C9 mov eax, [eax]
    }
    c.ecx = R32(0x8CC848u);  // 0077B9CB mov ecx, [0x008CC848]
    W32(c.eax + 0xCu, c.ecx);  // 0077B9D1 mov [eax+0x0C], ecx
    c.ecx = R32(0x922078u);  // 0077B9D4 mov ecx, [0x00922078]
    c.edx = c.esp + 0x18u;  // 0077B9DA lea edx, [esp+0x18]
    Push(c, c.edx);  // 0077B9DE push edx
    c.eax = c.esp + 0x14u;  // 0077B9DF lea eax, [esp+0x14]
    c.ebx = 0x51E3857u;  // 0077B9E3 mov ebx, 0x51E3857
    Push(c, c.eax);  // 0077B9E8 push eax
    c.ecx = c.ecx + 0x744u;  // 0077B9E9 add ecx, 0x744
    W32(c.esp + 0x20u, 0x9C0F4C1Au);  // 0077B9EF mov dword ptr [esp+0x20], 0x9C0F4C1A
    W32(c.esp + 0x18u, c.ebx);  // 0077B9F7 mov [esp+0x18], ebx
    CallAt(c, 0x00464380, 0x0077BA00);  // 0077B9FB call 0x00464380
    c.ecx = c.eax;  // 0077BA00 mov ecx, eax
    CallAt(c, 0x004612F0, 0x0077BA07);  // 0077BA02 call 0x004612F0
    c.esi = c.eax;  // 0077BA07 mov esi, eax
    if (R32(c.esi + 0x8u) <= c.ebp) {  // 0077BA0C jnbe 0x0077BA19
        Push(c, 0x4u);  // 0077BA0E push 0x04
        Push(c, 0x1u);  // 0077BA10 push 0x01
        c.ecx = c.esi;  // 0077BA12 mov ecx, esi
        CallAt(c, 0x0045D480, 0x0077BA19);  // 0077BA14 call 0x0045D480
    }
    c.ecx = R32(0x8CC86Cu);  // 0077BA19 mov ecx, [0x008CC86C]
    c.esi = R32(c.esi);  // 0077BA1F mov esi, [esi]
    W32(c.esi, c.ecx);  // 0077BA21 mov [esi], ecx
    c.ecx = R32(0x922078u);  // 0077BA23 mov ecx, [0x00922078]
    c.edx = c.esp + 0x18u;  // 0077BA29 lea edx, [esp+0x18]
    c.edi = 0xEF6C2D97u;  // 0077BA2D mov edi, 0xEF6C2D97
    Push(c, c.edx);  // 0077BA32 push edx
    c.ecx = c.ecx + 0x19Cu;  // 0077BA33 add ecx, 0x19C
    W32(c.esp + 0x14u, c.edi);  // 0077BA39 mov [esp+0x14], edi
    W32(c.esp + 0x1Cu, c.ebx);  // 0077BA3D mov [esp+0x1C], ebx
    CallAt(c, 0x004641E0, 0x0077BA46);  // 0077BA41 call 0x004641E0
    c.esi = c.eax;  // 0077BA46 mov esi, eax
    c.eax = c.esp + 0x10u;  // 0077BA48 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0077BA4C push eax
    c.ecx = c.esp + 0x1Cu;  // 0077BA4D lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0077BA51 push ecx
    c.ecx = c.esi;  // 0077BA52 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0077BA59);  // 0077BA54 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0077BA59 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0077BA60 jnz 0x0077BA8E
        c.edx = c.esp + 0x18u;  // 0077BA62 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0077BA66 push edx
        c.eax = c.esp + 0x14u;  // 0077BA67 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0077BA6B push eax
        c.ecx = c.esi;  // 0077BA6C mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 0077BA6E mov [esp+0x20], edi
        W32(c.esp + 0x24u, c.ebp);  // 0077BA72 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0077BA7B);  // 0077BA76 call 0x004608A0
        c.eax = R32(c.eax);  // 0077BA7B mov eax, [eax]
        c.ecx = R32(0x8CC878u);  // 0077BA7D mov ecx, [0x008CC878]
        W32(c.eax + 0xCu, c.ecx);  // 0077BA83 mov [eax+0x0C], ecx
        c.edi = Pop(c);  // 0077BA86 pop edi
        c.esi = Pop(c);  // 0077BA87 pop esi
        c.ebp = Pop(c);  // 0077BA88 pop ebp
        c.ebx = Pop(c);  // 0077BA89 pop ebx
        c.esp = c.ebp;  // 0077BA8A mov esp, ebp
        c.ebp = Pop(c);  // 0077BA8C pop ebp
        return Ret(c);  // 0077BA8D ret
    }
    c.edx = R32(0x8CC878u);  // 0077BA8E mov edx, [0x008CC878]
    c.edi = Pop(c);  // 0077BA94 pop edi
    W32(c.eax + 0xCu, c.edx);  // 0077BA95 mov [eax+0x0C], edx
    c.esi = Pop(c);  // 0077BA98 pop esi
    c.ebp = Pop(c);  // 0077BA99 pop ebp
    c.ebx = Pop(c);  // 0077BA9A pop ebx
    c.esp = c.ebp;  // 0077BA9B mov esp, ebp
    c.ebp = Pop(c);  // 0077BA9D pop ebp
    return Ret(c);  // 0077BA9E ret
}

// BroLvl_buchholz_SetCrewTags (00778860): a piece of BroScr_SetWheelSmokeFxCall_TUNISIA_2 (+0x1C20); the texts tag_leader, ejecter, tag_loader, loader, tag_passer, passer; calls ScrIface_Jump9E8, ScriptKeyTable_GetString, ScriptString_SetText, ScrField_Slot_62BEA65, BroLvl_tunisia_GetHashMapKeyField, HashMap_Index_PROLOGUE_13, ScriptKeyTable_Find, BroLvl_prologue_KeyTable_SetFromPtr; the script interface's 0x9224F4 (the same code as BroLvl_tunisia_SetCrewTags, 0x004DB660, of TUNISIA)
void BroLvl_buchholz_SetCrewTags(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.esp + 0xCu);  // 00778860 mov eax, [esp+0x0C]
    c.esp = c.esp - 0x18u;  // 00778864 sub esp, 0x18
    ua = c.eax;
    Push(c, c.ebx);  // 00778869 push ebx
    Push(c, c.esi);  // 0077886A push esi
    Push(c, c.edi);  // 0077886B push edi
    if (ua == 0) {  // 0077886C jnz 0x00778A7E
        c.esi = R32(c.esp + 0x28u);  // 00778872 mov esi, [esp+0x28]
        Push(c, 0x7FF398u);  // 00778876 push 0x7FF398
        Push(c, c.esi);  // 0077887B push esi
        CallAt(c, 0x0011DB20, 0x00778881);  // 0077887C call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00778881 add esp, 0x04
        if (c.eax == 0) {  // 00778886 jnz 0x0077888D
            c.eax = 0x922E94u;  // 00778888 mov eax, 0x922E94
        }
        Push(c, 0x1B231515u);  // 0077888D push 0x1B231515
        c.ecx = c.eax;  // 00778892 mov ecx, eax
        CallAt(c, 0x00458DA0, 0x00778899);  // 00778894 call 0x00458DA0
        c.ecx = c.eax;  // 00778899 mov ecx, eax
        CallAt(c, 0x0011DD20, 0x007788A0);  // 0077889B call 0x0011DD20
        Push(c, 0x7FF390u);  // 007788A0 push 0x7FF390
        Push(c, c.ecx);  // 007788A5 push ecx
        c.eax = c.esp;  // 007788A6 mov eax, esp
        W32(c.eax, c.esi);  // 007788A8 mov [eax], esi
        CallAt(c, 0x0012C840, 0x007788AF);  // 007788AA call 0x0012C840
        c.esp = c.esp + 0x4u;  // 007788AF add esp, 0x04
        c.ecx = c.eax;  // 007788B2 mov ecx, eax
        CallAt(c, 0x0011DD20, 0x007788B9);  // 007788B4 call 0x0011DD20
        c.eax = c.esp + 0x30u;  // 007788B9 lea eax, [esp+0x30]
        Push(c, c.eax);  // 007788BD push eax
        Push(c, c.esi);  // 007788BE push esi
        W32(c.esp + 0x38u, 0xE2651DF9u);  // 007788BF mov dword ptr [esp+0x38], 0xE2651DF9
        CallAt(c, 0x0011DB20, 0x007788CC);  // 007788C7 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 007788CC add esp, 0x04
        if (c.eax == 0) {  // 007788D1 jnz 0x007788D8
            c.eax = 0x922E94u;  // 007788D3 mov eax, 0x922E94
        }
        Push(c, 0xCBA2ABE2u);  // 007788D8 push 0xCBA2ABE2
        c.ecx = c.eax;  // 007788DD mov ecx, eax
        CallAt(c, 0x004E9B30, 0x007788E4);  // 007788DF call 0x004E9B30
        c.ecx = c.eax;  // 007788E4 mov ecx, eax
        CallAt(c, 0x00461030, 0x007788EB);  // 007788E6 call 0x00461030
        c.ecx = R32(0x8CD260u);  // 007788EB mov ecx, [0x008CD260]
        c.edx = c.esp + 0x30u;  // 007788F1 lea edx, [esp+0x30]
        Push(c, c.edx);  // 007788F5 push edx
        Push(c, c.esi);  // 007788F6 push esi
        W32(c.eax, c.ecx);  // 007788F7 mov [eax], ecx
        W32(c.esp + 0x38u, 0x3BDA2Eu);  // 007788F9 mov dword ptr [esp+0x38], 0x3BDA2E
        CallAt(c, 0x0011DB20, 0x00778906);  // 00778901 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00778906 add esp, 0x04
        if (c.eax == 0) {  // 0077890B jnz 0x00778912
            c.eax = 0x922E94u;  // 0077890D mov eax, 0x922E94
        }
        Push(c, 0xCBA2ABE2u);  // 00778912 push 0xCBA2ABE2
        c.ecx = c.eax;  // 00778917 mov ecx, eax
        CallAt(c, 0x004E9B30, 0x0077891E);  // 00778919 call 0x004E9B30
        c.ecx = c.eax;  // 0077891E mov ecx, eax
        CallAt(c, 0x00461030, 0x00778925);  // 00778920 call 0x00461030
        c.ecx = R32(0x8CD278u);  // 00778925 mov ecx, [0x008CD278]
        c.edx = c.esp + 0x30u;  // 0077892B lea edx, [esp+0x30]
        Push(c, c.edx);  // 0077892F push edx
        Push(c, c.esi);  // 00778930 push esi
        W32(c.eax, c.ecx);  // 00778931 mov [eax], ecx
        W32(c.esp + 0x38u, 0x32AA25u);  // 00778933 mov dword ptr [esp+0x38], 0x32AA25
        CallAt(c, 0x0011DB20, 0x00778940);  // 0077893B call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00778940 add esp, 0x04
        if (c.eax == 0) {  // 00778945 jnz 0x0077894C
            c.eax = 0x922E94u;  // 00778947 mov eax, 0x922E94
        }
        Push(c, 0xCBA2ABE2u);  // 0077894C push 0xCBA2ABE2
        c.ecx = c.eax;  // 00778951 mov ecx, eax
        CallAt(c, 0x004E9B30, 0x00778958);  // 00778953 call 0x004E9B30
        c.ecx = c.eax;  // 00778958 mov ecx, eax
        CallAt(c, 0x00461030, 0x0077895F);  // 0077895A call 0x00461030
        c.ecx = R32(0x8CD23Cu);  // 0077895F mov ecx, [0x008CD23C]
        c.edx = c.esp + 0x30u;  // 00778965 lea edx, [esp+0x30]
        Push(c, c.edx);  // 00778969 push edx
        Push(c, c.esi);  // 0077896A push esi
        W32(c.eax, c.ecx);  // 0077896B mov [eax], ecx
        W32(c.esp + 0x38u, 0x351DE5u);  // 0077896D mov dword ptr [esp+0x38], 0x351DE5
        CallAt(c, 0x0011DB20, 0x0077897A);  // 00778975 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0077897A add esp, 0x04
        if (c.eax == 0) {  // 0077897F jnz 0x00778986
            c.eax = 0x922E94u;  // 00778981 mov eax, 0x922E94
        }
        Push(c, 0xCBA2ABE2u);  // 00778986 push 0xCBA2ABE2
        c.ecx = c.eax;  // 0077898B mov ecx, eax
        CallAt(c, 0x004E9B30, 0x00778992);  // 0077898D call 0x004E9B30
        c.ecx = c.eax;  // 00778992 mov ecx, eax
        CallAt(c, 0x00461030, 0x00778999);  // 00778994 call 0x00461030
        c.ecx = R32(0x8CD254u);  // 00778999 mov ecx, [0x008CD254]
        c.edx = c.esp + 0x30u;  // 0077899F lea edx, [esp+0x30]
        Push(c, c.edx);  // 007789A3 push edx
        Push(c, c.esi);  // 007789A4 push esi
        W32(c.eax, c.ecx);  // 007789A5 mov [eax], ecx
        W32(c.esp + 0x38u, 0xEF455C08u);  // 007789A7 mov dword ptr [esp+0x38], 0xEF455C08
        CallAt(c, 0x0011DB20, 0x007789B4);  // 007789AF call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 007789B4 add esp, 0x04
        if (c.eax == 0) {  // 007789B9 jnz 0x007789C0
            c.eax = 0x922E94u;  // 007789BB mov eax, 0x922E94
        }
        Push(c, 0xCBA2ABE2u);  // 007789C0 push 0xCBA2ABE2
        c.ecx = c.eax;  // 007789C5 mov ecx, eax
        CallAt(c, 0x004E9B30, 0x007789CC);  // 007789C7 call 0x004E9B30
        c.ecx = c.eax;  // 007789CC mov ecx, eax
        CallAt(c, 0x00461030, 0x007789D3);  // 007789CE call 0x00461030
        c.ecx = R32(0x8CD290u);  // 007789D3 mov ecx, [0x008CD290]
        c.ebx = R32(c.esp + 0x2Cu);  // 007789D9 mov ebx, [esp+0x2C]
        Push(c, c.ebx);  // 007789DD push ebx
        W32(c.eax, c.ecx);  // 007789DE mov [eax], ecx
        CallAt(c, 0x0011DB20, 0x007789E5);  // 007789E0 call 0x0011DB20
        c.edi = c.eax;  // 007789E5 mov edi, eax
        c.esp = c.esp + 0x4u;  // 007789E7 add esp, 0x04
        if (c.edi == 0) {  // 007789EC jnz 0x007789F3
            c.edi = 0x922E94u;  // 007789EE mov edi, 0x922E94
        }
        Push(c, 0xCC9734DCu);  // 007789F3 push 0xCC9734DC
        c.ecx = c.edi;  // 007789F8 mov ecx, edi
        CallAt(c, 0x0011DB70, 0x007789FF);  // 007789FA call 0x0011DB70
        if (c.eax == 0) {  // 00778A01 jnz 0x00778A18
            c.edx = c.esp + 0x30u;  // 00778A03 lea edx, [esp+0x30]
            Push(c, c.edx);  // 00778A07 push edx
            Push(c, 0xCC9734DCu);  // 00778A08 push 0xCC9734DC
            c.ecx = c.edi;  // 00778A0D mov ecx, edi
            W32(c.esp + 0x38u, c.eax);  // 00778A0F mov [esp+0x38], eax
            CallAt(c, 0x00458E10, 0x00778A18);  // 00778A13 call 0x00458E10
        }
        c.xmm[0] = X86Xmm{};  // 00778A18 xorps xmm0, xmm0
        Push(c, c.esi);  // 00778A1B push esi
        W32(c.eax, c.esi);  // 00778A1C mov [eax], esi
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00778A1E movss [esp+0x10], xmm0
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00778A24 movss [esp+0x14], xmm0
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00778A2A movss [esp+0x18], xmm0
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00778A30 movss [esp+0x1C], xmm0
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00778A36 movss [esp+0x20], xmm0
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00778A3C movss [esp+0x24], xmm0
        CallAt(c, 0x0011DB20, 0x00778A47);  // 00778A42 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00778A47 add esp, 0x04
        if (c.eax == 0) {  // 00778A4C jnz 0x00778A53
            c.eax = 0x922E94u;  // 00778A4E mov eax, 0x922E94
        }
        Push(c, 0x1B231515u);  // 00778A53 push 0x1B231515
        c.ecx = c.eax;  // 00778A58 mov ecx, eax
        CallAt(c, 0x00458DA0, 0x00778A5F);  // 00778A5A call 0x00458DA0
        Push(c, 0x0u);  // 00778A5F push 0x00
        c.ecx = c.esp + 0x10u;  // 00778A61 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 00778A65 push ecx
        c.edx = c.esp + 0x20u;  // 00778A66 lea edx, [esp+0x20]
        Push(c, c.edx);  // 00778A6A push edx
        Push(c, c.eax);  // 00778A6B push eax
        Push(c, c.ebx);  // 00778A6C push ebx
        Push(c, c.esi);  // 00778A6D push esi
        CallAt(c, R32(0x9224F4u), 0x00778A74);  // 00778A6E call [0x009224F4]
        c.esp = c.esp + 0x18u;  // 00778A74 add esp, 0x18
        c.edi = Pop(c);  // 00778A77 pop edi
        c.esi = Pop(c);  // 00778A78 pop esi
        c.ebx = Pop(c);  // 00778A79 pop ebx
        c.esp = c.esp + 0x18u;  // 00778A7A add esp, 0x18
        return Ret(c);  // 00778A7D ret
    }
    if (c.eax == 0x1u) {  // 00778A81 jnz 0x00778BF3
        c.esi = R32(c.esp + 0x28u);  // 00778A87 mov esi, [esp+0x28]
        Push(c, 0x7FF384u);  // 00778A8B push 0x7FF384
        Push(c, c.esi);  // 00778A90 push esi
        CallAt(c, 0x0011DB20, 0x00778A96);  // 00778A91 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00778A96 add esp, 0x04
        if (c.eax == 0) {  // 00778A9B jnz 0x00778AA2
            c.eax = 0x922E94u;  // 00778A9D mov eax, 0x922E94
        }
        Push(c, 0x1B231515u);  // 00778AA2 push 0x1B231515
        c.ecx = c.eax;  // 00778AA7 mov ecx, eax
        CallAt(c, 0x00458DA0, 0x00778AAE);  // 00778AA9 call 0x00458DA0
        c.ecx = c.eax;  // 00778AAE mov ecx, eax
        CallAt(c, 0x0011DD20, 0x00778AB5);  // 00778AB0 call 0x0011DD20
        Push(c, 0x7FF37Cu);  // 00778AB5 push 0x7FF37C
        Push(c, c.ecx);  // 00778ABA push ecx
        c.eax = c.esp;  // 00778ABB mov eax, esp
        W32(c.eax, c.esi);  // 00778ABD mov [eax], esi
        CallAt(c, 0x0012C840, 0x00778AC4);  // 00778ABF call 0x0012C840
        c.esp = c.esp + 0x4u;  // 00778AC4 add esp, 0x04
        c.ecx = c.eax;  // 00778AC7 mov ecx, eax
        CallAt(c, 0x0011DD20, 0x00778ACE);  // 00778AC9 call 0x0011DD20
        c.eax = c.esp + 0x30u;  // 00778ACE lea eax, [esp+0x30]
        Push(c, c.eax);  // 00778AD2 push eax
        Push(c, c.esi);  // 00778AD3 push esi
        W32(c.esp + 0x38u, 0xE2651DF9u);  // 00778AD4 mov dword ptr [esp+0x38], 0xE2651DF9
        CallAt(c, 0x0011DB20, 0x00778AE1);  // 00778ADC call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00778AE1 add esp, 0x04
        if (c.eax == 0) {  // 00778AE6 jnz 0x00778AED
            c.eax = 0x922E94u;  // 00778AE8 mov eax, 0x922E94
        }
        Push(c, 0xCBA2ABE2u);  // 00778AED push 0xCBA2ABE2
        c.ecx = c.eax;  // 00778AF2 mov ecx, eax
        CallAt(c, 0x004E9B30, 0x00778AF9);  // 00778AF4 call 0x004E9B30
        c.ecx = c.eax;  // 00778AF9 mov ecx, eax
        CallAt(c, 0x00461030, 0x00778B00);  // 00778AFB call 0x00461030
        c.ecx = R32(0x8CD314u);  // 00778B00 mov ecx, [0x008CD314]
        c.edx = c.esp + 0x30u;  // 00778B06 lea edx, [esp+0x30]
        Push(c, c.edx);  // 00778B0A push edx
        Push(c, c.esi);  // 00778B0B push esi
        W32(c.eax, c.ecx);  // 00778B0C mov [eax], ecx
        W32(c.esp + 0x38u, 0x3BDA2Eu);  // 00778B0E mov dword ptr [esp+0x38], 0x3BDA2E
        CallAt(c, 0x0011DB20, 0x00778B1B);  // 00778B16 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00778B1B add esp, 0x04
        if (c.eax == 0) {  // 00778B20 jnz 0x00778B27
            c.eax = 0x922E94u;  // 00778B22 mov eax, 0x922E94
        }
        Push(c, 0xCBA2ABE2u);  // 00778B27 push 0xCBA2ABE2
        c.ecx = c.eax;  // 00778B2C mov ecx, eax
        CallAt(c, 0x004E9B30, 0x00778B33);  // 00778B2E call 0x004E9B30
        c.ecx = c.eax;  // 00778B33 mov ecx, eax
        CallAt(c, 0x00461030, 0x00778B3A);  // 00778B35 call 0x00461030
        c.ecx = R32(0x8CD32Cu);  // 00778B3A mov ecx, [0x008CD32C]
        c.edx = c.esp + 0x30u;  // 00778B40 lea edx, [esp+0x30]
        Push(c, c.edx);  // 00778B44 push edx
        Push(c, c.esi);  // 00778B45 push esi
        W32(c.eax, c.ecx);  // 00778B46 mov [eax], ecx
        W32(c.esp + 0x38u, 0x32AA25u);  // 00778B48 mov dword ptr [esp+0x38], 0x32AA25
        CallAt(c, 0x0011DB20, 0x00778B55);  // 00778B50 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00778B55 add esp, 0x04
        if (c.eax == 0) {  // 00778B5A jnz 0x00778B61
            c.eax = 0x922E94u;  // 00778B5C mov eax, 0x922E94
        }
        Push(c, 0xCBA2ABE2u);  // 00778B61 push 0xCBA2ABE2
        c.ecx = c.eax;  // 00778B66 mov ecx, eax
        CallAt(c, 0x004E9B30, 0x00778B6D);  // 00778B68 call 0x004E9B30
        c.ecx = c.eax;  // 00778B6D mov ecx, eax
        CallAt(c, 0x00461030, 0x00778B74);  // 00778B6F call 0x00461030
        c.ecx = R32(0x8CD2F0u);  // 00778B74 mov ecx, [0x008CD2F0]
        c.edx = c.esp + 0x30u;  // 00778B7A lea edx, [esp+0x30]
        Push(c, c.edx);  // 00778B7E push edx
        Push(c, c.esi);  // 00778B7F push esi
        W32(c.eax, c.ecx);  // 00778B80 mov [eax], ecx
        W32(c.esp + 0x38u, 0x351DE5u);  // 00778B82 mov dword ptr [esp+0x38], 0x351DE5
        CallAt(c, 0x0011DB20, 0x00778B8F);  // 00778B8A call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00778B8F add esp, 0x04
        if (c.eax == 0) {  // 00778B94 jnz 0x00778B9B
            c.eax = 0x922E94u;  // 00778B96 mov eax, 0x922E94
        }
        Push(c, 0xCBA2ABE2u);  // 00778B9B push 0xCBA2ABE2
        c.ecx = c.eax;  // 00778BA0 mov ecx, eax
        CallAt(c, 0x004E9B30, 0x00778BA7);  // 00778BA2 call 0x004E9B30
        c.ecx = c.eax;  // 00778BA7 mov ecx, eax
        CallAt(c, 0x00461030, 0x00778BAE);  // 00778BA9 call 0x00461030
        c.ecx = R32(0x8CD308u);  // 00778BAE mov ecx, [0x008CD308]
        c.edx = c.esp + 0x30u;  // 00778BB4 lea edx, [esp+0x30]
        Push(c, c.edx);  // 00778BB8 push edx
        Push(c, c.esi);  // 00778BB9 push esi
        W32(c.eax, c.ecx);  // 00778BBA mov [eax], ecx
        W32(c.esp + 0x38u, 0xEF455C08u);  // 00778BBC mov dword ptr [esp+0x38], 0xEF455C08
        CallAt(c, 0x0011DB20, 0x00778BC9);  // 00778BC4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00778BC9 add esp, 0x04
        if (c.eax == 0) {  // 00778BCE jnz 0x00778BD5
            c.eax = 0x922E94u;  // 00778BD0 mov eax, 0x922E94
        }
        Push(c, 0xCBA2ABE2u);  // 00778BD5 push 0xCBA2ABE2
        c.ecx = c.eax;  // 00778BDA mov ecx, eax
        CallAt(c, 0x004E9B30, 0x00778BE1);  // 00778BDC call 0x004E9B30
        c.ecx = c.eax;  // 00778BE1 mov ecx, eax
        CallAt(c, 0x00461030, 0x00778BE8);  // 00778BE3 call 0x00461030
        c.ecx = R32(0x8CD344u);  // 00778BE8 mov ecx, [0x008CD344]
        goto loc_00778D63;  // 00778BEE jmp 0x00778D63
    }
    if (c.eax != 0x2u) goto loc_00778DC6;  // 00778BF6 jnz 0x00778DC6
    c.esi = R32(c.esp + 0x28u);  // 00778BFC mov esi, [esp+0x28]
    Push(c, 0x7FF370u);  // 00778C00 push 0x7FF370
    Push(c, c.esi);  // 00778C05 push esi
    CallAt(c, 0x0011DB20, 0x00778C0B);  // 00778C06 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00778C0B add esp, 0x04
    if (c.eax == 0) {  // 00778C10 jnz 0x00778C17
        c.eax = 0x922E94u;  // 00778C12 mov eax, 0x922E94
    }
    Push(c, 0x1B231515u);  // 00778C17 push 0x1B231515
    c.ecx = c.eax;  // 00778C1C mov ecx, eax
    CallAt(c, 0x00458DA0, 0x00778C23);  // 00778C1E call 0x00458DA0
    c.ecx = c.eax;  // 00778C23 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00778C2A);  // 00778C25 call 0x0011DD20
    Push(c, 0x7FF368u);  // 00778C2A push 0x7FF368
    Push(c, c.ecx);  // 00778C2F push ecx
    c.eax = c.esp;  // 00778C30 mov eax, esp
    W32(c.eax, c.esi);  // 00778C32 mov [eax], esi
    CallAt(c, 0x0012C840, 0x00778C39);  // 00778C34 call 0x0012C840
    c.esp = c.esp + 0x4u;  // 00778C39 add esp, 0x04
    c.ecx = c.eax;  // 00778C3C mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00778C43);  // 00778C3E call 0x0011DD20
    c.eax = c.esp + 0x30u;  // 00778C43 lea eax, [esp+0x30]
    Push(c, c.eax);  // 00778C47 push eax
    Push(c, c.esi);  // 00778C48 push esi
    W32(c.esp + 0x38u, 0xE2651DF9u);  // 00778C49 mov dword ptr [esp+0x38], 0xE2651DF9
    CallAt(c, 0x0011DB20, 0x00778C56);  // 00778C51 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00778C56 add esp, 0x04
    if (c.eax == 0) {  // 00778C5B jnz 0x00778C62
        c.eax = 0x922E94u;  // 00778C5D mov eax, 0x922E94
    }
    Push(c, 0xCBA2ABE2u);  // 00778C62 push 0xCBA2ABE2
    c.ecx = c.eax;  // 00778C67 mov ecx, eax
    CallAt(c, 0x004E9B30, 0x00778C6E);  // 00778C69 call 0x004E9B30
    c.ecx = c.eax;  // 00778C6E mov ecx, eax
    CallAt(c, 0x00461030, 0x00778C75);  // 00778C70 call 0x00461030
    c.ecx = R32(0x8CD368u);  // 00778C75 mov ecx, [0x008CD368]
    c.edx = c.esp + 0x30u;  // 00778C7B lea edx, [esp+0x30]
    Push(c, c.edx);  // 00778C7F push edx
    Push(c, c.esi);  // 00778C80 push esi
    W32(c.eax, c.ecx);  // 00778C81 mov [eax], ecx
    W32(c.esp + 0x38u, 0x3BDA2Eu);  // 00778C83 mov dword ptr [esp+0x38], 0x3BDA2E
    CallAt(c, 0x0011DB20, 0x00778C90);  // 00778C8B call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00778C90 add esp, 0x04
    if (c.eax == 0) {  // 00778C95 jnz 0x00778C9C
        c.eax = 0x922E94u;  // 00778C97 mov eax, 0x922E94
    }
    Push(c, 0xCBA2ABE2u);  // 00778C9C push 0xCBA2ABE2
    c.ecx = c.eax;  // 00778CA1 mov ecx, eax
    CallAt(c, 0x004E9B30, 0x00778CA8);  // 00778CA3 call 0x004E9B30
    c.ecx = c.eax;  // 00778CA8 mov ecx, eax
    CallAt(c, 0x00461030, 0x00778CAF);  // 00778CAA call 0x00461030
    c.ecx = R32(0x8CD374u);  // 00778CAF mov ecx, [0x008CD374]
    c.edx = c.esp + 0x30u;  // 00778CB5 lea edx, [esp+0x30]
    Push(c, c.edx);  // 00778CB9 push edx
    Push(c, c.esi);  // 00778CBA push esi
    W32(c.eax, c.ecx);  // 00778CBB mov [eax], ecx
    W32(c.esp + 0x38u, 0x32AA25u);  // 00778CBD mov dword ptr [esp+0x38], 0x32AA25
    CallAt(c, 0x0011DB20, 0x00778CCA);  // 00778CC5 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00778CCA add esp, 0x04
    if (c.eax == 0) {  // 00778CCF jnz 0x00778CD6
        c.eax = 0x922E94u;  // 00778CD1 mov eax, 0x922E94
    }
    Push(c, 0xCBA2ABE2u);  // 00778CD6 push 0xCBA2ABE2
    c.ecx = c.eax;  // 00778CDB mov ecx, eax
    CallAt(c, 0x004E9B30, 0x00778CE2);  // 00778CDD call 0x004E9B30
    c.ecx = c.eax;  // 00778CE2 mov ecx, eax
    CallAt(c, 0x00461030, 0x00778CE9);  // 00778CE4 call 0x00461030
    c.ecx = R32(0x8CD350u);  // 00778CE9 mov ecx, [0x008CD350]
    c.edx = c.esp + 0x30u;  // 00778CEF lea edx, [esp+0x30]
    Push(c, c.edx);  // 00778CF3 push edx
    Push(c, c.esi);  // 00778CF4 push esi
    W32(c.eax, c.ecx);  // 00778CF5 mov [eax], ecx
    W32(c.esp + 0x38u, 0x351DE5u);  // 00778CF7 mov dword ptr [esp+0x38], 0x351DE5
    CallAt(c, 0x0011DB20, 0x00778D04);  // 00778CFF call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00778D04 add esp, 0x04
    if (c.eax == 0) {  // 00778D09 jnz 0x00778D10
        c.eax = 0x922E94u;  // 00778D0B mov eax, 0x922E94
    }
    Push(c, 0xCBA2ABE2u);  // 00778D10 push 0xCBA2ABE2
    c.ecx = c.eax;  // 00778D15 mov ecx, eax
    CallAt(c, 0x004E9B30, 0x00778D1C);  // 00778D17 call 0x004E9B30
    c.ecx = c.eax;  // 00778D1C mov ecx, eax
    CallAt(c, 0x00461030, 0x00778D23);  // 00778D1E call 0x00461030
    c.ecx = R32(0x8CD35Cu);  // 00778D23 mov ecx, [0x008CD35C]
    c.edx = c.esp + 0x30u;  // 00778D29 lea edx, [esp+0x30]
    Push(c, c.edx);  // 00778D2D push edx
    Push(c, c.esi);  // 00778D2E push esi
    W32(c.eax, c.ecx);  // 00778D2F mov [eax], ecx
    W32(c.esp + 0x38u, 0xEF455C08u);  // 00778D31 mov dword ptr [esp+0x38], 0xEF455C08
    CallAt(c, 0x0011DB20, 0x00778D3E);  // 00778D39 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00778D3E add esp, 0x04
    if (c.eax == 0) {  // 00778D43 jnz 0x00778D4A
        c.eax = 0x922E94u;  // 00778D45 mov eax, 0x922E94
    }
    Push(c, 0xCBA2ABE2u);  // 00778D4A push 0xCBA2ABE2
    c.ecx = c.eax;  // 00778D4F mov ecx, eax
    CallAt(c, 0x004E9B30, 0x00778D56);  // 00778D51 call 0x004E9B30
    c.ecx = c.eax;  // 00778D56 mov ecx, eax
    CallAt(c, 0x00461030, 0x00778D5D);  // 00778D58 call 0x00461030
    c.ecx = R32(0x8CD380u);  // 00778D5D mov ecx, [0x008CD380]
loc_00778D63:
    c.xmm[0] = X86Xmm{};  // 00778D63 xorps xmm0, xmm0
    Push(c, c.esi);  // 00778D66 push esi
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00778D67 movss [esp+0x18], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00778D6D movss [esp+0x14], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00778D73 movss [esp+0x10], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00778D79 movss [esp+0x24], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00778D7F movss [esp+0x20], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00778D85 movss [esp+0x1C], xmm0
    W32(c.eax, c.ecx);  // 00778D8B mov [eax], ecx
    CallAt(c, 0x0011DB20, 0x00778D92);  // 00778D8D call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00778D92 add esp, 0x04
    if (c.eax == 0) {  // 00778D97 jnz 0x00778D9E
        c.eax = 0x922E94u;  // 00778D99 mov eax, 0x922E94
    }
    c.ecx = c.eax;  // 00778D9E mov ecx, eax
    Push(c, 0x1B231515u);  // 00778DA0 push 0x1B231515
    CallAt(c, 0x00458DA0, 0x00778DAA);  // 00778DA5 call 0x00458DA0
    Push(c, 0x0u);  // 00778DAA push 0x00
    c.edx = c.esp + 0x1Cu;  // 00778DAC lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00778DB0 push edx
    c.edx = R32(c.esp + 0x34u);  // 00778DB1 mov edx, [esp+0x34]
    c.ecx = c.esp + 0x14u;  // 00778DB5 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00778DB9 push ecx
    Push(c, c.eax);  // 00778DBA push eax
    Push(c, c.edx);  // 00778DBB push edx
    Push(c, c.esi);  // 00778DBC push esi
    CallAt(c, R32(0x9224F4u), 0x00778DC3);  // 00778DBD call [0x009224F4]
    c.esp = c.esp + 0x18u;  // 00778DC3 add esp, 0x18
loc_00778DC6:
    c.edi = Pop(c);  // 00778DC6 pop edi
    c.esi = Pop(c);  // 00778DC7 pop esi
    c.ebx = Pop(c);  // 00778DC8 pop ebx
    c.esp = c.esp + 0x18u;  // 00778DC9 add esp, 0x18
    return Ret(c);  // 00778DCC ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00765790) { decomp::BroLvl_buchholz_PrintScriptMessage(ctx); }
DECOMP_FUNC(0077B680) { decomp::BroLvl_buchholz_InitLevelHashTables(ctx); }
DECOMP_FUNC(00778860) { decomp::BroLvl_buchholz_SetCrewTags(ctx); }
