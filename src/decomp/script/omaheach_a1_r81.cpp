// script / OMAHEACH mission section, agent 1 round 81: omaheach level script functions (one per code shape; the functions of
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

// BroLvl_omaha_beach_BlowBridge_WaitNotify_69AA90 (0069AA90): the texts fire_gate, objective_complete_6, blow_bridge, trigger, bridge_blown, Incoming!, SQD_HAW_INA_02_Incoming, fire_barrier, shell_incoming, bridge_exp, bridge_fire; calls ScriptString_FromText, ScriptString_Release, BroScr_TriggerOff, ScrWait_NotifyName, Scr_HashName, BroScr_TriggerOn, ScrCall_SendGameMessageBoldCStr_OMAHEACH, Scr_Wait, BroScr_Exploder, ScriptString_Copy, Mission_StartThread13D650; the script interface's 0x9221C4, 0x9221A4, 0x92220C, 0x9221DC; an SEH frame
void BroLvl_omaha_beach_BlowBridge_WaitNotify_69AA90(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0069AA90 push 0xFFFFFFFF
    Push(c, 0x35BFD4u);  // 0069AA92 push 0x35BFD4
    c.eax = R32(c.fs_base);  // 0069AA97 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0069AA9D push eax
    W32(c.fs_base, c.esp);  // 0069AA9E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0069AAA5 sub esp, 0x08
    Push(c, c.ebx);  // 0069AAA8 push ebx
    Push(c, c.esi);  // 0069AAA9 push esi
    Push(c, c.edi);  // 0069AAAA push edi
    Push(c, 0x81649Cu);  // 0069AAAB push 0x81649C
    c.ecx = c.esp + 0x10u;  // 0069AAB0 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0069AAB9);  // 0069AAB4 call 0x0011EB50
    Push(c, 0x0u);  // 0069AAB9 push 0x00
    Push(c, 0x0u);  // 0069AABB push 0x00
    Push(c, 0x0u);  // 0069AABD push 0x00
    c.eax = c.esp + 0x18u;  // 0069AABF lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 0069AAC3 push 0xD786B4C
    Push(c, c.eax);  // 0069AAC8 push eax
    W32(c.esp + 0x30u, 0x0u);  // 0069AAC9 mov dword ptr [esp+0x30], 0x00
    CallAt(c, R32(0x9221C4u), 0x0069AAD7);  // 0069AAD1 call [0x009221C4]
    c.edi = c.edi | 0xFFFFFFFFu;  // 0069AAD7 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 0069AADA add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0069AADD lea ecx, [esp+0x0C]
    c.ebx = c.eax;  // 0069AAE1 mov ebx, eax
    W32(c.esp + 0x1Cu, c.edi);  // 0069AAE3 mov [esp+0x1C], edi
    CallAt(c, 0x0011D640, 0x0069AAEC);  // 0069AAE7 call 0x0011D640
    Push(c, c.ecx);  // 0069AAEC push ecx
    c.eax = c.esp;  // 0069AAED mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0069AAEF mov [esp+0x10], esp
    W32(c.eax, c.ebx);  // 0069AAF3 mov [eax], ebx
    CallAt(c, 0x0019B830, 0x0069AAFA);  // 0069AAF5 call 0x0019B830
    c.eax = R32(0x921F94u);  // 0069AAFA mov eax, [0x00921F94]
    c.esp = c.esp + 0x4u;  // 0069AAFF add esp, 0x04
    if (c.eax != 0) {  // 0069AB04 jz 0x0069AB0B
        c.ecx = c.eax + 0x4u;  // 0069AB06 lea ecx, [eax+0x04]
        goto loc_0069AB0D;  // 0069AB09 jmp 0x0069AB0D
    }
    c.ecx = 0u;  // 0069AB0B xor ecx, ecx
loc_0069AB0D:
    Push(c, 0x815CA0u);  // 0069AB0D push 0x815CA0
    Push(c, c.ecx);  // 0069AB12 push ecx
    c.ecx = R32(c.ecx);  // 0069AB13 mov ecx, [ecx]
    c.eax = c.esp;  // 0069AB15 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0069AB17 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 0069AB1B mov [eax], ecx
    CallAt(c, 0x0011E750, 0x0069AB22);  // 0069AB1D call 0x0011E750
    c.esp = c.esp + 0x8u;  // 0069AB22 add esp, 0x08
    Push(c, 0x816490u);  // 0069AB25 push 0x816490
    c.ecx = c.esp + 0x10u;  // 0069AB2A lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0069AB33);  // 0069AB2E call 0x0011EB50
    Push(c, 0x0u);  // 0069AB33 push 0x00
    Push(c, 0x0u);  // 0069AB35 push 0x00
    Push(c, 0x0u);  // 0069AB37 push 0x00
    c.edx = c.esp + 0x18u;  // 0069AB39 lea edx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 0069AB3D push 0xD786B4C
    Push(c, c.edx);  // 0069AB42 push edx
    W32(c.esp + 0x30u, 0x1u);  // 0069AB43 mov dword ptr [esp+0x30], 0x01
    CallAt(c, R32(0x9221C4u), 0x0069AB51);  // 0069AB4B call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0069AB51 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0069AB54 lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 0069AB58 mov esi, eax
    W32(c.esp + 0x1Cu, c.edi);  // 0069AB5A mov [esp+0x1C], edi
    CallAt(c, 0x0011D640, 0x0069AB63);  // 0069AB5E call 0x0011D640
    Push(c, 0x83AA58u);  // 0069AB63 push 0x83AA58
    Push(c, c.ecx);  // 0069AB68 push ecx
    c.eax = c.esp;  // 0069AB69 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0069AB6B mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 0069AB6F mov [eax], esi
    CallAt(c, 0x0011E750, 0x0069AB76);  // 0069AB71 call 0x0011E750
    c.eax = R32(0x921F94u);  // 0069AB76 mov eax, [0x00921F94]
    c.esp = c.esp + 0x8u;  // 0069AB7B add esp, 0x08
    if (c.eax != 0) {  // 0069AB80 jz 0x0069AB87
        c.esi = c.eax + 0x4u;  // 0069AB82 lea esi, [eax+0x04]
        goto loc_0069AB89;  // 0069AB85 jmp 0x0069AB89
    }
    c.esi = 0u;  // 0069AB87 xor esi, esi
loc_0069AB89:
    c.eax = c.esp + 0xCu;  // 0069AB89 lea eax, [esp+0x0C]
    Push(c, 0x816480u);  // 0069AB8D push 0x816480
    Push(c, c.eax);  // 0069AB92 push eax
    CallAt(c, 0x0011D890, 0x0069AB98);  // 0069AB93 call 0x0011D890
    c.eax = R32(c.eax);  // 0069AB98 mov eax, [eax]
    c.ecx = R32(c.esi);  // 0069AB9A mov ecx, [esi]
    Push(c, c.eax);  // 0069AB9C push eax
    Push(c, c.ecx);  // 0069AB9D push ecx
    CallAt(c, R32(0x9221A4u), 0x0069ABA4);  // 0069AB9E call [0x009221A4]
    c.esp = c.esp + 0xCu;  // 0069ABA4 add esp, 0x0C
    c.eax = c.esp;  // 0069ABA7 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0069ABA9 mov [esp+0x10], esp
    W32(c.eax, c.ebx);  // 0069ABAD mov [eax], ebx
    CallAt(c, 0x0019B940, 0x0069ABB4);  // 0069ABAF call 0x0019B940
    Push(c, 0x816474u);  // 0069ABB4 push 0x816474
    CallAt(c, 0x006D1000, 0x0069ABBE);  // 0069ABB9 call 0x006D1000
    c.esp = c.esp + 0x8u;  // 0069ABBE add esp, 0x08
    Push(c, 0x8161E0u);  // 0069ABC1 push 0x8161E0
    c.ecx = c.esp + 0x10u;  // 0069ABC6 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0069ABCF);  // 0069ABCA call 0x0011EB50
    c.ecx = R32(0x921F94u);  // 0069ABCF mov ecx, [0x00921F94]
    c.eax = R32(c.ecx + 0x8A0u);  // 0069ABD5 mov eax, [ecx+0x8A0]
    Push(c, 0x0u);  // 0069ABDB push 0x00
    Push(c, 0x4DC7AA96u);  // 0069ABDD push 0x4DC7AA96
    c.edx = c.esp + 0x14u;  // 0069ABE2 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0069ABE6 push edx
    Push(c, c.eax);  // 0069ABE7 push eax
    W32(c.esp + 0x2Cu, 0x2u);  // 0069ABE8 mov dword ptr [esp+0x2C], 0x02
    CallAt(c, R32(0x92220Cu), 0x0069ABF6);  // 0069ABF0 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0069ABF6 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 0069ABF9 lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, c.edi);  // 0069ABFD mov [esp+0x1C], edi
    CallAt(c, 0x0011D640, 0x0069AC06);  // 0069AC01 call 0x0011D640
    Push(c, 0x816464u);  // 0069AC06 push 0x816464
    c.ecx = c.esp + 0x10u;  // 0069AC0B lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0069AC14);  // 0069AC0F call 0x0011EB50
    Push(c, 0x0u);  // 0069AC14 push 0x00
    Push(c, 0x0u);  // 0069AC16 push 0x00
    Push(c, 0x0u);  // 0069AC18 push 0x00
    c.eax = c.esp + 0x18u;  // 0069AC1A lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 0069AC1E push 0xD786B4C
    Push(c, c.eax);  // 0069AC23 push eax
    W32(c.esp + 0x30u, 0x3u);  // 0069AC24 mov dword ptr [esp+0x30], 0x03
    CallAt(c, R32(0x9221C4u), 0x0069AC32);  // 0069AC2C call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0069AC32 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0069AC35 lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 0069AC39 mov esi, eax
    W32(c.esp + 0x1Cu, c.edi);  // 0069AC3B mov [esp+0x1C], edi
    CallAt(c, 0x0011D640, 0x0069AC44);  // 0069AC3F call 0x0011D640
    Push(c, 0x816454u);  // 0069AC44 push 0x816454
    c.ecx = c.esp + 0x10u;  // 0069AC49 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0069AC52);  // 0069AC4D call 0x0011EB50
    Push(c, 0x0u);  // 0069AC52 push 0x00
    Push(c, 0x0u);  // 0069AC54 push 0x00
    Push(c, 0x0u);  // 0069AC56 push 0x00
    c.ecx = c.esp + 0x18u;  // 0069AC58 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0069AC5C push ecx
    Push(c, c.esi);  // 0069AC5D push esi
    W32(c.esp + 0x30u, 0x4u);  // 0069AC5E mov dword ptr [esp+0x30], 0x04
    CallAt(c, R32(0x9221DCu), 0x0069AC6C);  // 0069AC66 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0069AC6C add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0069AC6F lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, c.edi);  // 0069AC73 mov [esp+0x1C], edi
    CallAt(c, 0x0011D640, 0x0069AC7C);  // 0069AC77 call 0x0011D640
    Push(c, 0x3FC00000u);  // 0069AC7C push 0x3FC00000
    CallAt(c, 0x0011E4F0, 0x0069AC86);  // 0069AC81 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0069AC86 add esp, 0x04
    Push(c, 0x816448u);  // 0069AC89 push 0x816448
    c.ecx = c.esp + 0x10u;  // 0069AC8E lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0069AC97);  // 0069AC92 call 0x0011EB50
    Push(c, 0x0u);  // 0069AC97 push 0x00
    Push(c, 0x0u);  // 0069AC99 push 0x00
    Push(c, 0x0u);  // 0069AC9B push 0x00
    c.edx = c.esp + 0x18u;  // 0069AC9D lea edx, [esp+0x18]
    Push(c, c.edx);  // 0069ACA1 push edx
    W32(c.esp + 0x2Cu, 0x5u);  // 0069ACA2 mov dword ptr [esp+0x2C], 0x05
    Push(c, c.esi);  // 0069ACAA push esi
    CallAt(c, R32(0x9221DCu), 0x0069ACB1);  // 0069ACAB call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0069ACB1 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0069ACB4 lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, c.edi);  // 0069ACB8 mov [esp+0x1C], edi
    CallAt(c, 0x0011D640, 0x0069ACC1);  // 0069ACBC call 0x0011D640
    c.eax = R32(0x921F94u);  // 0069ACC1 mov eax, [0x00921F94]
    if (c.eax != 0) {  // 0069ACC8 jz 0x0069ACCF
        c.ecx = c.eax + 0x4u;  // 0069ACCA lea ecx, [eax+0x04]
        goto loc_0069ACD1;  // 0069ACCD jmp 0x0069ACD1
    }
    c.ecx = 0u;  // 0069ACCF xor ecx, ecx
loc_0069ACD1:
    Push(c, c.ecx);  // 0069ACD1 push ecx
    c.eax = c.esp;  // 0069ACD2 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0069ACD4 mov [esp+0x10], esp
    Push(c, c.ecx);  // 0069ACD8 push ecx
    W32(c.eax, 0x1F4u);  // 0069ACD9 mov dword ptr [eax], 0x1F4
    c.ecx = R32(c.ecx);  // 0069ACDF mov ecx, [ecx]
    c.eax = c.esp;  // 0069ACE1 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0069ACE3 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 0069ACE7 mov [eax], ecx
    CallAt(c, 0x001A9BF0, 0x0069ACEE);  // 0069ACE9 call 0x001A9BF0
    c.eax = R32(0x921F94u);  // 0069ACEE mov eax, [0x00921F94]
    c.esp = c.esp + 0x8u;  // 0069ACF3 add esp, 0x08
    if (c.eax != 0) {  // 0069ACF8 jz 0x0069ACFF
        c.ecx = c.eax + 0x4u;  // 0069ACFA lea ecx, [eax+0x04]
        goto loc_0069AD01;  // 0069ACFD jmp 0x0069AD01
    }
    c.ecx = 0u;  // 0069ACFF xor ecx, ecx
loc_0069AD01:
    Push(c, c.ecx);  // 0069AD01 push ecx
    c.eax = c.esp;  // 0069AD02 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0069AD04 mov [esp+0x10], esp
    W32(c.eax, 0x1F5u);  // 0069AD08 mov dword ptr [eax], 0x1F5
    c.edx = R32(c.ecx);  // 0069AD0E mov edx, [ecx]
    Push(c, c.ecx);  // 0069AD10 push ecx
    c.eax = c.esp;  // 0069AD11 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0069AD13 mov [esp+0x14], esp
    W32(c.eax, c.edx);  // 0069AD17 mov [eax], edx
    CallAt(c, 0x001A9BF0, 0x0069AD1E);  // 0069AD19 call 0x001A9BF0
    c.esp = c.esp + 0x4u;  // 0069AD1E add esp, 0x04
    c.ecx = c.esp;  // 0069AD21 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 0069AD23 mov [esp+0x10], esp
    Push(c, 0x922E90u);  // 0069AD27 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x0069AD31);  // 0069AD2C call 0x0011D5E0
    Push(c, c.ecx);  // 0069AD31 push ecx
    c.eax = c.esp;  // 0069AD32 mov eax, esp
    W32(c.eax, 0x1u);  // 0069AD34 mov dword ptr [eax], 0x01
    W32(c.esp + 0x14u, c.esp);  // 0069AD3A mov [esp+0x14], esp
    Push(c, c.ecx);  // 0069AD3E push ecx
    c.eax = c.esp;  // 0069AD3F mov eax, esp
    W32(c.eax, 0x5u);  // 0069AD41 mov dword ptr [eax], 0x05
    W32(c.esp + 0x18u, c.esp);  // 0069AD47 mov [esp+0x18], esp
    Push(c, c.ecx);  // 0069AD4B push ecx
    c.eax = c.esp;  // 0069AD4C mov eax, esp
    W32(c.eax, 0xAu);  // 0069AD4E mov dword ptr [eax], 0x0A
    W32(c.esp + 0x1Cu, c.esp);  // 0069AD54 mov [esp+0x1C], esp
    Push(c, c.ecx);  // 0069AD58 push ecx
    c.eax = c.esp;  // 0069AD59 mov eax, esp
    W32(c.eax, 0x28u);  // 0069AD5B mov dword ptr [eax], 0x28
    W32(c.esp + 0x20u, c.esp);  // 0069AD61 mov [esp+0x20], esp
    Push(c, c.ecx);  // 0069AD65 push ecx
    c.eax = c.esp;  // 0069AD66 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0069AD68 mov [esp+0x24], esp
    Push(c, c.ecx);  // 0069AD6C push ecx
    W32(c.eax, 0x3u);  // 0069AD6D mov dword ptr [eax], 0x03
    c.ecx = R32(0x921FA8u);  // 0069AD73 mov ecx, [0x00921FA8]
    c.eax = c.esp;  // 0069AD79 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0069AD7B mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 0069AD7F mov [eax], ecx
    CallAt(c, 0x00145000, 0x0069AD86);  // 0069AD81 call 0x00145000
    Push(c, 0x3F800000u);  // 0069AD86 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0069AD90);  // 0069AD8B call 0x0011E4F0
    c.esp = c.esp + 0x20u;  // 0069AD90 add esp, 0x20
    Push(c, 0x81643Cu);  // 0069AD93 push 0x81643C
    c.ecx = c.esp + 0x14u;  // 0069AD98 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0069ADA1);  // 0069AD9C call 0x0011EB50
    Push(c, 0x0u);  // 0069ADA1 push 0x00
    Push(c, 0x0u);  // 0069ADA3 push 0x00
    Push(c, 0x0u);  // 0069ADA5 push 0x00
    c.edx = c.esp + 0x1Cu;  // 0069ADA7 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0069ADAB push edx
    Push(c, c.esi);  // 0069ADAC push esi
    W32(c.esp + 0x30u, 0x6u);  // 0069ADAD mov dword ptr [esp+0x30], 0x06
    CallAt(c, R32(0x9221DCu), 0x0069ADBB);  // 0069ADB5 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0069ADBB add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0069ADBE lea ecx, [esp+0x10]
    W32(c.esp + 0x1Cu, c.edi);  // 0069ADC2 mov [esp+0x1C], edi
    CallAt(c, 0x0011D640, 0x0069ADCB);  // 0069ADC6 call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 0069ADCB mov ecx, [esp+0x14]
    c.edi = Pop(c);  // 0069ADCF pop edi
    c.esi = Pop(c);  // 0069ADD0 pop esi
    W32(c.fs_base, c.ecx);  // 0069ADD1 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0069ADD8 pop ebx
    c.esp = c.esp + 0x14u;  // 0069ADD9 add esp, 0x14
    return Ret(c);  // 0069ADDC ret
}

// BroLvl_omaha_beach_WarehouseKelly_WaitOnObject_69B0D0 (0069B0D0): the texts blocker, warehouse_kelly, Cpl. Kelly, kelly, redshirt, omaha_beach_zone08, omaha_beach_lci, omaha_beach_zone10, omaha_beach_zone12; calls ScriptString_FromText, ScriptString_Release, ScriptString_Copy, Scr_WaitOnObject; the script interface's 0x9221C4, 0x922564, 0x922520, 0x922D2C, 0x922C44, 0x922928, 0x92216C, 0x922D24, 0x922C8C, 0x922494, 0x9224A4; an SEH frame
void BroLvl_omaha_beach_WarehouseKelly_WaitOnObject_69B0D0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0069B0D0 push 0xFFFFFFFF
    Push(c, 0x35C048u);  // 0069B0D2 push 0x35C048
    c.eax = R32(c.fs_base);  // 0069B0D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0069B0DD push eax
    W32(c.fs_base, c.esp);  // 0069B0DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0069B0E5 sub esp, 0x0C
    Push(c, c.ebx);  // 0069B0E8 push ebx
    Push(c, c.ebp);  // 0069B0E9 push ebp
    Push(c, c.esi);  // 0069B0EA push esi
    Push(c, c.edi);  // 0069B0EB push edi
    Push(c, 0x816514u);  // 0069B0EC push 0x816514
    c.ecx = c.esp + 0x14u;  // 0069B0F1 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0069B0FA);  // 0069B0F5 call 0x0011EB50
    Push(c, 0x0u);  // 0069B0FA push 0x00
    Push(c, 0x0u);  // 0069B0FC push 0x00
    Push(c, 0x0u);  // 0069B0FE push 0x00
    c.eax = c.esp + 0x1Cu;  // 0069B100 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0069B104 push 0xD786B4C
    Push(c, c.eax);  // 0069B109 push eax
    W32(c.esp + 0x38u, 0x0u);  // 0069B10A mov dword ptr [esp+0x38], 0x00
    CallAt(c, R32(0x9221C4u), 0x0069B118);  // 0069B112 call [0x009221C4]
    c.esi = c.esi | 0xFFFFFFFFu;  // 0069B118 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 0069B11B add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0069B11E lea ecx, [esp+0x10]
    c.edi = c.eax;  // 0069B122 mov edi, eax
    W32(c.esp + 0x24u, c.esi);  // 0069B124 mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x0069B12D);  // 0069B128 call 0x0011D640
    Push(c, c.edi);  // 0069B12D push edi
    CallAt(c, R32(0x922564u), 0x0069B134);  // 0069B12E call [0x00922564]
    c.esp = c.esp + 0x4u;  // 0069B134 add esp, 0x04
    Push(c, 0x816504u);  // 0069B137 push 0x816504
    c.ecx = c.esp + 0x14u;  // 0069B13C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0069B145);  // 0069B140 call 0x0011EB50
    Push(c, 0x0u);  // 0069B145 push 0x00
    Push(c, 0x0u);  // 0069B147 push 0x00
    Push(c, 0x0u);  // 0069B149 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 0069B14B lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0069B14F push 0xD786B4C
    Push(c, c.ecx);  // 0069B154 push ecx
    W32(c.esp + 0x38u, 0x1u);  // 0069B155 mov dword ptr [esp+0x38], 0x01
    CallAt(c, R32(0x9221C4u), 0x0069B163);  // 0069B15D call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0069B163 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0069B166 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 0069B16A mov edi, eax
    W32(c.esp + 0x24u, c.esi);  // 0069B16C mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x0069B175);  // 0069B170 call 0x0011D640
    Push(c, 0x0u);  // 0069B175 push 0x00
    Push(c, c.edi);  // 0069B177 push edi
    CallAt(c, R32(0x922520u), 0x0069B17E);  // 0069B178 call [0x00922520]
    c.edx = R32(0x921F94u);  // 0069B17E mov edx, [0x00921F94]
    c.esp = c.esp + 0x8u;  // 0069B184 add esp, 0x08
    Push(c, 0x7F5FBCu);  // 0069B187 push 0x7F5FBC
    c.ecx = c.esp + 0x14u;  // 0069B18C lea ecx, [esp+0x14]
    W32(c.edx + 0x840u, c.eax);  // 0069B190 mov [edx+0x840], eax
    CallAt(c, 0x0011EB50, 0x0069B19B);  // 0069B196 call 0x0011EB50
    c.edi = R32(0x921F94u);  // 0069B19B mov edi, [0x00921F94]
    Push(c, c.ecx);  // 0069B1A1 push ecx
    c.eax = c.esp + 0x14u;  // 0069B1A2 lea eax, [esp+0x14]
    c.ecx = c.esp;  // 0069B1A6 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0069B1A8 mov [esp+0x1C], esp
    Push(c, c.eax);  // 0069B1AC push eax
    W32(c.esp + 0x2Cu, 0x2u);  // 0069B1AD mov dword ptr [esp+0x2C], 0x02
    c.edi = c.edi + 0x840u;  // 0069B1B5 add edi, 0x840
    CallAt(c, 0x0011D5E0, 0x0069B1C0);  // 0069B1BB call 0x0011D5E0
    c.ecx = R32(c.edi);  // 0069B1C0 mov ecx, [edi]
    Push(c, c.ecx);  // 0069B1C2 push ecx
    CallAt(c, R32(0x922D2Cu), 0x0069B1C9);  // 0069B1C3 call [0x00922D2C]
    c.esp = c.esp + 0x8u;  // 0069B1C9 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0069B1CC lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, c.esi);  // 0069B1D0 mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x0069B1D9);  // 0069B1D4 call 0x0011D640
    Push(c, 0x7F6024u);  // 0069B1D9 push 0x7F6024
    c.ecx = c.esp + 0x14u;  // 0069B1DE lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0069B1E7);  // 0069B1E2 call 0x0011EB50
    c.edi = R32(0x921F94u);  // 0069B1E7 mov edi, [0x00921F94]
    Push(c, c.ecx);  // 0069B1ED push ecx
    c.edx = c.esp + 0x14u;  // 0069B1EE lea edx, [esp+0x14]
    c.ecx = c.esp;  // 0069B1F2 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0069B1F4 mov [esp+0x1C], esp
    Push(c, c.edx);  // 0069B1F8 push edx
    W32(c.esp + 0x2Cu, 0x3u);  // 0069B1F9 mov dword ptr [esp+0x2C], 0x03
    c.edi = c.edi + 0x840u;  // 0069B201 add edi, 0x840
    CallAt(c, 0x0011D5E0, 0x0069B20C);  // 0069B207 call 0x0011D5E0
    c.eax = R32(c.edi);  // 0069B20C mov eax, [edi]
    Push(c, c.eax);  // 0069B20E push eax
    CallAt(c, R32(0x922C44u), 0x0069B215);  // 0069B20F call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0069B215 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0069B218 lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, c.esi);  // 0069B21C mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x0069B225);  // 0069B220 call 0x0011D640
    c.eax = R32(0x922EC0u);  // 0069B225 mov eax, [0x00922EC0]
    c.ecx = R32(0x921F94u);  // 0069B22A mov ecx, [0x00921F94]
    LoadSS(c, 0, R32(0x922EACu));  // 0069B230 movss xmm0, dword ptr [0x00922EAC]
    c.edi = R32(c.ecx + 0x840u);  // 0069B238 mov edi, [ecx+0x840]
    Push(c, 0x1Cu);  // 0069B23E push 0x1C
    c.ebx = c.eax;  // 0069B240 mov ebx, eax
    c.ebp = c.eax;  // 0069B242 mov ebp, eax
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0069B244 movss [esp+0x1C], xmm0
    W32(c.esp + 0x14u, c.eax);  // 0069B24A mov [esp+0x14], eax
    CallAt(c, R32(0x922928u), 0x0069B254);  // 0069B24E call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0069B254 add esp, 0x04
    if (c.eax != 0) {  // 0069B259 jz 0x0069B27F
        c.ecx = R32(c.esp + 0x18u);  // 0069B25B mov ecx, [esp+0x18]
        W32(c.eax, 0x7F49F8u);  // 0069B25F mov dword ptr [eax], 0x7F49F8
        W32(c.eax + 0x4u, 0x19BBF0u);  // 0069B265 mov dword ptr [eax+0x04], 0x19BBF0
        W32(c.eax + 0x8u, c.edi);  // 0069B26C mov [eax+0x08], edi
        c.edx = c.ebp;  // 0069B26F mov edx, ebp
        W32(c.eax + 0xCu, c.edx);  // 0069B271 mov [eax+0x0C], edx
        W32(c.eax + 0x10u, c.ecx);  // 0069B274 mov [eax+0x10], ecx
        W32(c.eax + 0x14u, c.ebp);  // 0069B277 mov [eax+0x14], ebp
        W32(c.eax + 0x18u, c.ebx);  // 0069B27A mov [eax+0x18], ebx
        goto loc_0069B281;  // 0069B27D jmp 0x0069B281
    }
    c.eax = 0u;  // 0069B27F xor eax, eax
loc_0069B281:
    Push(c, 0x0u);  // 0069B281 push 0x00
    Push(c, c.eax);  // 0069B283 push eax
    Push(c, c.edi);  // 0069B284 push edi
    Push(c, 0x0u);  // 0069B285 push 0x00
    Push(c, 0x0u);  // 0069B287 push 0x00
    Push(c, 0x0u);  // 0069B289 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0069B291);  // 0069B28B call [0x0092216C]
    c.edx = R32(0x921F94u);  // 0069B291 mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x840u);  // 0069B297 mov eax, [edx+0x840]
    Push(c, 0x0u);  // 0069B29D push 0x00
    Push(c, c.eax);  // 0069B29F push eax
    CallAt(c, R32(0x922D24u), 0x0069B2A6);  // 0069B2A0 call [0x00922D24]
    c.ecx = R32(0x921F94u);  // 0069B2A6 mov ecx, [0x00921F94]
    c.edx = R32(c.ecx + 0x840u);  // 0069B2AC mov edx, [ecx+0x840]
    Push(c, 0x49800000u);  // 0069B2B2 push 0x49800000
    Push(c, c.edx);  // 0069B2B7 push edx
    CallAt(c, R32(0x922C8Cu), 0x0069B2BE);  // 0069B2B8 call [0x00922C8C]
    c.esp = c.esp + 0x28u;  // 0069B2BE add esp, 0x28
    Push(c, 0x80C900u);  // 0069B2C1 push 0x80C900
    c.ecx = c.esp + 0x14u;  // 0069B2C6 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0069B2CF);  // 0069B2CA call 0x0011EB50
    Push(c, 0x0u);  // 0069B2CF push 0x00
    Push(c, 0x0u);  // 0069B2D1 push 0x00
    Push(c, 0x0u);  // 0069B2D3 push 0x00
    c.eax = c.esp + 0x1Cu;  // 0069B2D5 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0069B2D9 push 0xD786B4C
    Push(c, c.eax);  // 0069B2DE push eax
    W32(c.esp + 0x38u, 0x4u);  // 0069B2DF mov dword ptr [esp+0x38], 0x04
    CallAt(c, R32(0x9221C4u), 0x0069B2ED);  // 0069B2E7 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0069B2ED add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0069B2F0 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 0069B2F4 mov edi, eax
    W32(c.esp + 0x24u, c.esi);  // 0069B2F6 mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x0069B2FF);  // 0069B2FA call 0x0011D640
    Push(c, 0x0u);  // 0069B2FF push 0x00
    Push(c, c.edi);  // 0069B301 push edi
    CallAt(c, R32(0x922520u), 0x0069B308);  // 0069B302 call [0x00922520]
    c.esp = c.esp + 0x8u;  // 0069B308 add esp, 0x08
    Push(c, 0x80C900u);  // 0069B30B push 0x80C900
    c.ecx = c.esp + 0x14u;  // 0069B310 lea ecx, [esp+0x14]
    c.edi = c.eax;  // 0069B314 mov edi, eax
    CallAt(c, 0x0011EB50, 0x0069B31B);  // 0069B316 call 0x0011EB50
    Push(c, c.ecx);  // 0069B31B push ecx
    c.edx = c.esp + 0x14u;  // 0069B31C lea edx, [esp+0x14]
    c.ecx = c.esp;  // 0069B320 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0069B322 mov [esp+0x1C], esp
    Push(c, c.edx);  // 0069B326 push edx
    W32(c.esp + 0x2Cu, 0x5u);  // 0069B327 mov dword ptr [esp+0x2C], 0x05
    CallAt(c, 0x0011D5E0, 0x0069B334);  // 0069B32F call 0x0011D5E0
    Push(c, c.edi);  // 0069B334 push edi
    CallAt(c, R32(0x922C44u), 0x0069B33B);  // 0069B335 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0069B33B add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0069B33E lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, c.esi);  // 0069B342 mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x0069B34B);  // 0069B346 call 0x0011D640
    Push(c, 0x8164F0u);  // 0069B34B push 0x8164F0
    c.ecx = c.esp + 0x14u;  // 0069B350 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0069B359);  // 0069B354 call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 0069B359 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0069B35D push eax
    W32(c.esp + 0x28u, 0x6u);  // 0069B35E mov dword ptr [esp+0x28], 0x06
    CallAt(c, R32(0x922494u), 0x0069B36C);  // 0069B366 call [0x00922494]
    c.esp = c.esp + 0x4u;  // 0069B36C add esp, 0x04
    c.ecx = c.esp + 0x10u;  // 0069B36F lea ecx, [esp+0x10]
    c.edi = c.eax;  // 0069B373 mov edi, eax
    W32(c.esp + 0x24u, c.esi);  // 0069B375 mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x0069B37E);  // 0069B379 call 0x0011D640
    Push(c, 0xBF800000u);  // 0069B37E push 0xBF800000
    Push(c, c.edi);  // 0069B383 push edi
    CallAt(c, R32(0x9224A4u), 0x0069B38A);  // 0069B384 call [0x009224A4]
    c.esp = c.esp + 0x8u;  // 0069B38A add esp, 0x08
    Push(c, 0x8164E0u);  // 0069B38D push 0x8164E0
    c.ecx = c.esp + 0x14u;  // 0069B392 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0069B39B);  // 0069B396 call 0x0011EB50
    c.ecx = c.esp + 0x10u;  // 0069B39B lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, 0x7u);  // 0069B39F mov dword ptr [esp+0x24], 0x07
    Push(c, c.ecx);  // 0069B3A7 push ecx
    CallAt(c, R32(0x922494u), 0x0069B3AE);  // 0069B3A8 call [0x00922494]
    c.esp = c.esp + 0x4u;  // 0069B3AE add esp, 0x04
    c.ecx = c.esp + 0x10u;  // 0069B3B1 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 0069B3B5 mov edi, eax
    W32(c.esp + 0x24u, c.esi);  // 0069B3B7 mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x0069B3C0);  // 0069B3BB call 0x0011D640
    Push(c, 0xBF800000u);  // 0069B3C0 push 0xBF800000
    Push(c, c.edi);  // 0069B3C5 push edi
    CallAt(c, R32(0x9224A4u), 0x0069B3CC);  // 0069B3C6 call [0x009224A4]
    c.esp = c.esp + 0x8u;  // 0069B3CC add esp, 0x08
    Push(c, 0x8164CCu);  // 0069B3CF push 0x8164CC
    c.ecx = c.esp + 0x14u;  // 0069B3D4 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0069B3DD);  // 0069B3D8 call 0x0011EB50
    c.edx = c.esp + 0x10u;  // 0069B3DD lea edx, [esp+0x10]
    Push(c, c.edx);  // 0069B3E1 push edx
    W32(c.esp + 0x28u, 0x8u);  // 0069B3E2 mov dword ptr [esp+0x28], 0x08
    CallAt(c, R32(0x922494u), 0x0069B3F0);  // 0069B3EA call [0x00922494]
    c.esp = c.esp + 0x4u;  // 0069B3F0 add esp, 0x04
    c.ecx = c.esp + 0x10u;  // 0069B3F3 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 0069B3F7 mov edi, eax
    W32(c.esp + 0x24u, c.esi);  // 0069B3F9 mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x0069B402);  // 0069B3FD call 0x0011D640
    Push(c, 0x8164B8u);  // 0069B402 push 0x8164B8
    c.ecx = c.esp + 0x18u;  // 0069B407 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0069B410);  // 0069B40B call 0x0011EB50
    c.eax = c.esp + 0x14u;  // 0069B410 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0069B414 push eax
    W32(c.esp + 0x28u, 0x9u);  // 0069B415 mov dword ptr [esp+0x28], 0x09
    CallAt(c, R32(0x922494u), 0x0069B423);  // 0069B41D call [0x00922494]
    c.esp = c.esp + 0x4u;  // 0069B423 add esp, 0x04
    c.ecx = c.esp + 0x14u;  // 0069B426 lea ecx, [esp+0x14]
    c.ebx = c.eax;  // 0069B42A mov ebx, eax
    W32(c.esp + 0x24u, c.esi);  // 0069B42C mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x0069B435);  // 0069B430 call 0x0011D640
    Push(c, 0x0u);  // 0069B435 push 0x00
    Push(c, c.edi);  // 0069B437 push edi
    CallAt(c, R32(0x9224A4u), 0x0069B43E);  // 0069B438 call [0x009224A4]
    Push(c, 0x0u);  // 0069B43E push 0x00
    Push(c, c.ebx);  // 0069B440 push ebx
    CallAt(c, R32(0x9224A4u), 0x0069B447);  // 0069B441 call [0x009224A4]
    Push(c, c.edi);  // 0069B447 push edi
    CallAt(c, 0x0011E780, 0x0069B44D);  // 0069B448 call 0x0011E780
    c.ecx = R32(c.esp + 0x30u);  // 0069B44D mov ecx, [esp+0x30]
    c.esp = c.esp + 0x14u;  // 0069B451 add esp, 0x14
    c.edi = Pop(c);  // 0069B454 pop edi
    c.esi = Pop(c);  // 0069B455 pop esi
    c.ebp = Pop(c);  // 0069B456 pop ebp
    W32(c.fs_base, c.ecx);  // 0069B457 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0069B45E pop ebx
    c.esp = c.esp + 0x18u;  // 0069B45F add esp, 0x18
    return Ret(c);  // 0069B462 ret
}

// BroLvl_omaha_beach_Event3aBoatDrones_WaitTillLoop_6A4B00 (006A4B00): the texts boat_drone, script_origin, OMA_E03a_L, OMA_E03a_R, oma_ev3a, default, fade; calls ScriptString_FromText, Scr_GetArgStrings, ScriptString_Release, DynArray_Resize, Scr_WaitTill, ScrWait_NotifyName, Scr_Free; the script interface's 0x922540, 0x922B20, 0x9222F0, 0x9221E8, 0x922A30, 0x92290C, 0x922A78, 0x922624, 0x922A34, 0x9221EC, 0x922928, 0x92216C; a loop; an SEH frame
void BroLvl_omaha_beach_Event3aBoatDrones_WaitTillLoop_6A4B00(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006A4B00 push 0xFFFFFFFF
    Push(c, 0x35CB82u);  // 006A4B02 push 0x35CB82
    c.eax = R32(c.fs_base);  // 006A4B07 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006A4B0D push eax
    W32(c.fs_base, c.esp);  // 006A4B0E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x3Cu;  // 006A4B15 sub esp, 0x3C
    Push(c, c.ebx);  // 006A4B18 push ebx
    Push(c, c.ebp);  // 006A4B19 push ebp
    c.ebx = 0u;  // 006A4B1A xor ebx, ebx
    Push(c, c.esi);  // 006A4B1C push esi
    Push(c, c.edi);  // 006A4B1D push edi
    W32(c.esp + 0x1Cu, c.ebx);  // 006A4B1E mov [esp+0x1C], ebx
    W32(c.esp + 0x20u, c.ebx);  // 006A4B22 mov [esp+0x20], ebx
    W32(c.esp + 0x24u, c.ebx);  // 006A4B26 mov [esp+0x24], ebx
    Push(c, 0x8172E8u);  // 006A4B2A push 0x8172E8
    c.ecx = c.esp + 0x14u;  // 006A4B2F lea ecx, [esp+0x14]
    W32(c.esp + 0x58u, c.ebx);  // 006A4B33 mov [esp+0x58], ebx
    CallAt(c, 0x0011EB50, 0x006A4B3C);  // 006A4B37 call 0x0011EB50
    Push(c, c.ebx);  // 006A4B3C push ebx
    c.ecx = c.esp + 0x20u;  // 006A4B3D lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 006A4B41 push ecx
    c.eax = 0xD786B4Cu;  // 006A4B42 mov eax, 0xD786B4C
    Push(c, c.eax);  // 006A4B47 push eax
    c.edx = c.esp + 0x1Cu;  // 006A4B48 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006A4B4C push edx
    W8(c.esp + 0x64u, uint8_t(0x1u));  // 006A4B4D mov byte ptr [esp+0x64], 0x01
    CallAt(c, 0x0011F5D0, 0x006A4B57);  // 006A4B52 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006A4B57 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 006A4B5A lea ecx, [esp+0x10]
    W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 006A4B5E mov byte ptr [esp+0x54], bl
    CallAt(c, 0x0011D640, 0x006A4B67);  // 006A4B62 call 0x0011D640
    c.ecx = R32(c.esp + 0x24u);  // 006A4B67 mov ecx, [esp+0x24]
    c.eax = 0u;  // 006A4B6B xor eax, eax
    c.esi = 0u;  // 006A4B6D xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 006A4B71 setnle al
    if (c.eax == c.ebx) goto loc_006A4BB9;  // 006A4B76 jz 0x006A4BB9
loc_006A4B78:
    if (c.esi < c.ecx) {  // 006A4B7A jnb 0x006A4B85
        c.eax = R32(c.esp + 0x1Cu);  // 006A4B7C mov eax, [esp+0x1C]
        c.eax = c.eax + c.esi * 4;  // 006A4B80 lea eax, [eax+esi*4]
        goto loc_006A4B9D;  // 006A4B83 jmp 0x006A4B9D
    }
    c.eax = c.esi + 0x1u;  // 006A4B85 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 006A4B88 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 006A4B8B push ecx
    Push(c, c.eax);  // 006A4B8C push eax
    c.ecx = c.esp + 0x24u;  // 006A4B8D lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x006A4B96);  // 006A4B91 call 0x00015A90
    c.edx = R32(c.esp + 0x1Cu);  // 006A4B96 mov edx, [esp+0x1C]
    c.eax = c.edx + c.esi * 4;  // 006A4B9A lea eax, [edx+esi*4]
loc_006A4B9D:
    c.eax = R32(c.eax);  // 006A4B9D mov eax, [eax]
    Push(c, c.eax);  // 006A4B9F push eax
    CallAt(c, R32(0x922540u), 0x006A4BA6);  // 006A4BA0 call [0x00922540]
    c.ecx = R32(c.esp + 0x28u);  // 006A4BA6 mov ecx, [esp+0x28]
    c.esp = c.esp + 0x4u;  // 006A4BAA add esp, 0x04
    c.esi = c.esi + 1u;  // 006A4BAD inc esi
    c.eax = 0u;  // 006A4BAE xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 006A4BB2 setl al
    if (c.eax != c.ebx) goto loc_006A4B78;  // 006A4BB7 jnz 0x006A4B78
loc_006A4BB9:
    Push(c, 0x83AB88u);  // 006A4BB9 push 0x83AB88
    c.ecx = c.esp + 0x14u;  // 006A4BBE lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006A4BC7);  // 006A4BC2 call 0x0011EB50
    c.eax = R32(0x921FA8u);  // 006A4BC7 mov eax, [0x00921FA8]
    Push(c, c.eax);  // 006A4BCC push eax
    c.ecx = c.esp + 0x44u;  // 006A4BCD lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 006A4BD1 push ecx
    W8(c.esp + 0x5Cu, uint8_t(0x2u));  // 006A4BD2 mov byte ptr [esp+0x5C], 0x02
    CallAt(c, R32(0x922B20u), 0x006A4BDD);  // 006A4BD7 call [0x00922B20]
    c.edx = R32(c.eax);  // 006A4BDD mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 006A4BDF mov ecx, [eax+0x04]
    W32(c.esp + 0x30u, c.edx);  // 006A4BE2 mov [esp+0x30], edx
    c.edx = R32(c.eax + 0x8u);  // 006A4BE6 mov edx, [eax+0x08]
    LoadSS(c, 2, R32(c.esp + 0x30u));  // 006A4BE9 movss xmm2, dword ptr [esp+0x30]
    W32(c.esp + 0x34u, c.ecx);  // 006A4BEF mov [esp+0x34], ecx
    LoadSS(c, 1, R32(c.esp + 0x34u));  // 006A4BF3 movss xmm1, dword ptr [esp+0x34]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(0x7E5BF0u);  // 006A4BF9 subss xmm1, [0x007E5BF0]
    Push(c, c.ebx);  // 006A4C01 push ebx
    c.eax = c.esp + 0x40u;  // 006A4C02 lea eax, [esp+0x40]
    W32(c.esp + 0x3Cu, c.edx);  // 006A4C06 mov [esp+0x3C], edx
    LoadSS(c, 0, R32(c.esp + 0x3Cu));  // 006A4C0A movss xmm0, dword ptr [esp+0x3C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EB3Cu));  // 006A4C10 addss xmm0, [0x0083EB3C]
    Push(c, c.eax);  // 006A4C18 push eax
    c.ecx = c.esp + 0x20u;  // 006A4C19 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 006A4C1D push ecx
    W32(c.esp + 0x48u, c.xmm[2].u[0]);  // 006A4C1E movss [esp+0x48], xmm2
    W32(c.esp + 0x4Cu, c.xmm[1].u[0]);  // 006A4C24 movss [esp+0x4C], xmm1
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 006A4C2A movss [esp+0x50], xmm0
    CallAt(c, R32(0x9222F0u), 0x006A4C36);  // 006A4C30 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 006A4C36 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006A4C39 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 006A4C3D mov esi, eax
    W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 006A4C3F mov byte ptr [esp+0x54], bl
    CallAt(c, 0x0011D640, 0x006A4C48);  // 006A4C43 call 0x0011D640
    Push(c, 0x83AB88u);  // 006A4C48 push 0x83AB88
    c.ecx = c.esp + 0x14u;  // 006A4C4D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006A4C56);  // 006A4C51 call 0x0011EB50
    c.edx = R32(0x921FA8u);  // 006A4C56 mov edx, [0x00921FA8]
    Push(c, c.edx);  // 006A4C5C push edx
    c.eax = c.esp + 0x44u;  // 006A4C5D lea eax, [esp+0x44]
    Push(c, c.eax);  // 006A4C61 push eax
    W8(c.esp + 0x5Cu, uint8_t(0x3u));  // 006A4C62 mov byte ptr [esp+0x5C], 0x03
    CallAt(c, R32(0x922B20u), 0x006A4C6D);  // 006A4C67 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006A4C6D mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 006A4C6F mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006A4C72 mov eax, [eax+0x08]
    W32(c.esp + 0x30u, c.ecx);  // 006A4C75 mov [esp+0x30], ecx
    LoadSS(c, 2, R32(c.esp + 0x30u));  // 006A4C79 movss xmm2, dword ptr [esp+0x30]
    W32(c.esp + 0x34u, c.edx);  // 006A4C7F mov [esp+0x34], edx
    LoadSS(c, 1, R32(c.esp + 0x34u));  // 006A4C83 movss xmm1, dword ptr [esp+0x34]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(0x7E5BF0u));  // 006A4C89 addss xmm1, [0x007E5BF0]
    Push(c, c.ebx);  // 006A4C91 push ebx
    c.ecx = c.esp + 0x40u;  // 006A4C92 lea ecx, [esp+0x40]
    W32(c.esp + 0x3Cu, c.eax);  // 006A4C96 mov [esp+0x3C], eax
    LoadSS(c, 0, R32(c.esp + 0x3Cu));  // 006A4C9A movss xmm0, dword ptr [esp+0x3C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EB3Cu));  // 006A4CA0 addss xmm0, [0x0083EB3C]
    Push(c, c.ecx);  // 006A4CA8 push ecx
    c.edx = c.esp + 0x20u;  // 006A4CA9 lea edx, [esp+0x20]
    Push(c, c.edx);  // 006A4CAD push edx
    W32(c.esp + 0x48u, c.xmm[2].u[0]);  // 006A4CAE movss [esp+0x48], xmm2
    W32(c.esp + 0x4Cu, c.xmm[1].u[0]);  // 006A4CB4 movss [esp+0x4C], xmm1
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 006A4CBA movss [esp+0x50], xmm0
    CallAt(c, R32(0x9222F0u), 0x006A4CC6);  // 006A4CC0 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 006A4CC6 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006A4CC9 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 006A4CCD mov edi, eax
    W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 006A4CCF mov byte ptr [esp+0x54], bl
    CallAt(c, 0x0011D640, 0x006A4CD8);  // 006A4CD3 call 0x0011D640
    Push(c, 0x8172DCu);  // 006A4CD8 push 0x8172DC
    c.ecx = c.esp + 0x14u;  // 006A4CDD lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006A4CE6);  // 006A4CE1 call 0x0011EB50
    Push(c, c.ebx);  // 006A4CE6 push ebx
    Push(c, 0x25635B90u);  // 006A4CE7 push 0x25635B90
    c.eax = c.esp + 0x18u;  // 006A4CEC lea eax, [esp+0x18]
    Push(c, c.eax);  // 006A4CF0 push eax
    Push(c, c.esi);  // 006A4CF1 push esi
    W8(c.esp + 0x64u, uint8_t(0x4u));  // 006A4CF2 mov byte ptr [esp+0x64], 0x04
    CallAt(c, R32(0x9221E8u), 0x006A4CFD);  // 006A4CF7 call [0x009221E8]
    c.esp = c.esp + 0x10u;  // 006A4CFD add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 006A4D00 lea ecx, [esp+0x10]
    c.ebp = c.eax;  // 006A4D04 mov ebp, eax
    W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 006A4D06 mov byte ptr [esp+0x54], bl
    CallAt(c, 0x0011D640, 0x006A4D0F);  // 006A4D0A call 0x0011D640
    c.eax = 0x25635B90u;  // 006A4D0F mov eax, 0x25635B90
    Push(c, c.eax);  // 006A4D14 push eax
    Push(c, c.ecx);  // 006A4D15 push ecx
    c.eax = c.esp;  // 006A4D16 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 006A4D18 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 006A4D1C mov [eax], esi
    CallAt(c, 0x0011E570, 0x006A4D23);  // 006A4D1E call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006A4D23 add esp, 0x08
    Push(c, 0x8172D0u);  // 006A4D26 push 0x8172D0
    c.ecx = c.esp + 0x14u;  // 006A4D2B lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006A4D34);  // 006A4D2F call 0x0011EB50
    Push(c, c.ebx);  // 006A4D34 push ebx
    Push(c, 0x25635B90u);  // 006A4D35 push 0x25635B90
    c.ecx = c.esp + 0x18u;  // 006A4D3A lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006A4D3E push ecx
    Push(c, c.edi);  // 006A4D3F push edi
    W8(c.esp + 0x64u, uint8_t(0x5u));  // 006A4D40 mov byte ptr [esp+0x64], 0x05
    CallAt(c, R32(0x9221E8u), 0x006A4D4B);  // 006A4D45 call [0x009221E8]
    c.esp = c.esp + 0x10u;  // 006A4D4B add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 006A4D4E lea ecx, [esp+0x10]
    W32(c.esp + 0x18u, c.eax);  // 006A4D52 mov [esp+0x18], eax
    W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 006A4D56 mov byte ptr [esp+0x54], bl
    CallAt(c, 0x0011D640, 0x006A4D5F);  // 006A4D5A call 0x0011D640
    c.eax = 0x25635B90u;  // 006A4D5F mov eax, 0x25635B90
    Push(c, c.eax);  // 006A4D64 push eax
    Push(c, c.ecx);  // 006A4D65 push ecx
    c.eax = c.esp;  // 006A4D66 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006A4D68 mov [esp+0x1C], esp
    W32(c.eax, c.edi);  // 006A4D6C mov [eax], edi
    CallAt(c, 0x0011E570, 0x006A4D73);  // 006A4D6E call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006A4D73 add esp, 0x08
    Push(c, 0x8172C4u);  // 006A4D76 push 0x8172C4
    c.ecx = c.esp + 0x14u;  // 006A4D7B lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006A4D84);  // 006A4D7F call 0x0011EB50
    c.eax = R32(c.esp + 0x10u);  // 006A4D84 mov eax, [esp+0x10]
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x54u, uint8_t(0x6u));  // 006A4D8A mov byte ptr [esp+0x54], 0x06
    if (ua != ub) {  // 006A4D8F jz 0x006A4D96
        c.eax = c.eax + 0x6u;  // 006A4D91 add eax, 0x06
        goto loc_006A4D98;  // 006A4D94 jmp 0x006A4D98
    }
    c.eax = 0u;  // 006A4D96 xor eax, eax
loc_006A4D98:
    Push(c, 0x1u);  // 006A4D98 push 0x01
    Push(c, c.ebx);  // 006A4D9A push ebx
    Push(c, c.ebx);  // 006A4D9B push ebx
    Push(c, 0x1B79B3C7u);  // 006A4D9C push 0x1B79B3C7
    Push(c, c.eax);  // 006A4DA1 push eax
    CallAt(c, R32(0x922A30u), 0x006A4DA8);  // 006A4DA2 call [0x00922A30]
    c.esp = c.esp + 0x14u;  // 006A4DA8 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006A4DAB lea ecx, [esp+0x10]
    W32(c.esp + 0x14u, c.eax);  // 006A4DAF mov [esp+0x14], eax
    W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 006A4DB3 mov byte ptr [esp+0x54], bl
    CallAt(c, 0x0011D640, 0x006A4DBC);  // 006A4DB7 call 0x0011D640
    c.eax = R32(0x921F94u);  // 006A4DBC mov eax, [0x00921F94]
    if (c.eax != c.ebx) {  // 006A4DC3 jz 0x006A4DCA
        c.ecx = c.eax + 0x4u;  // 006A4DC5 lea ecx, [eax+0x04]
        goto loc_006A4DCC;  // 006A4DC8 jmp 0x006A4DCC
    }
    c.ecx = 0u;  // 006A4DCA xor ecx, ecx
loc_006A4DCC:
    c.edx = R32(c.ecx);  // 006A4DCC mov edx, [ecx]
    c.eax = 0x1B79B3C7u;  // 006A4DCE mov eax, 0x1B79B3C7
    Push(c, c.eax);  // 006A4DD3 push eax
    Push(c, c.ecx);  // 006A4DD4 push ecx
    c.eax = c.esp;  // 006A4DD5 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 006A4DD7 mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 006A4DDB mov [eax], edx
    CallAt(c, 0x0011E570, 0x006A4DE2);  // 006A4DDD call 0x0011E570
    c.eax = R32(0x921F94u);  // 006A4DE2 mov eax, [0x00921F94]
    c.eax = c.eax + 0x2E0u;  // 006A4DE7 add eax, 0x2E0
    Push(c, 0x40000000u);  // 006A4DEC push 0x40000000
    Push(c, c.eax);  // 006A4DF1 push eax
    CallAt(c, R32(0x92290Cu), 0x006A4DF8);  // 006A4DF2 call [0x0092290C]
    c.eax = R32(0x921F94u);  // 006A4DF8 mov eax, [0x00921F94]
    c.ecx = R32(c.eax + 0x2E0u);  // 006A4DFD mov ecx, [eax+0x2E0]
    Push(c, c.ebx);  // 006A4E03 push ebx
    Push(c, c.ecx);  // 006A4E04 push ecx
    CallAt(c, R32(0x922A78u), 0x006A4E0B);  // 006A4E05 call [0x00922A78]
    c.esp = c.esp + 0x18u;  // 006A4E0B add esp, 0x18
    Push(c, 0x831F70u);  // 006A4E0E push 0x831F70
    c.ecx = c.esp + 0x14u;  // 006A4E13 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006A4E1C);  // 006A4E17 call 0x0011EB50
    c.eax = R32(0x921FA8u);  // 006A4E1C mov eax, [0x00921FA8]
    Push(c, 0x41700000u);  // 006A4E21 push 0x41700000
    c.edx = c.esp + 0x14u;  // 006A4E26 lea edx, [esp+0x14]
    Push(c, c.edx);  // 006A4E2A push edx
    Push(c, c.eax);  // 006A4E2B push eax
    W8(c.esp + 0x60u, uint8_t(0x7u));  // 006A4E2C mov byte ptr [esp+0x60], 0x07
    CallAt(c, R32(0x922624u), 0x006A4E37);  // 006A4E31 call [0x00922624]
    c.esp = c.esp + 0xCu;  // 006A4E37 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 006A4E3A lea ecx, [esp+0x10]
    W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 006A4E3E mov byte ptr [esp+0x54], bl
    CallAt(c, 0x0011D640, 0x006A4E47);  // 006A4E42 call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 006A4E47 mov ecx, [esp+0x14]
    Push(c, c.ebx);  // 006A4E4B push ebx
    Push(c, 0xC0CC371Fu);  // 006A4E4C push 0xC0CC371F
    Push(c, c.ecx);  // 006A4E51 push ecx
    CallAt(c, R32(0x922A34u), 0x006A4E58);  // 006A4E52 call [0x00922A34]
    Push(c, c.ebp);  // 006A4E58 push ebp
    CallAt(c, R32(0x9221ECu), 0x006A4E5F);  // 006A4E59 call [0x009221EC]
    c.edx = R32(c.esp + 0x28u);  // 006A4E5F mov edx, [esp+0x28]
    Push(c, c.edx);  // 006A4E63 push edx
    CallAt(c, R32(0x9221ECu), 0x006A4E6A);  // 006A4E64 call [0x009221EC]
    c.esp = c.esp + 0x14u;  // 006A4E6A add esp, 0x14
    Push(c, 0x839B44u);  // 006A4E6D push 0x839B44
    Push(c, c.ecx);  // 006A4E72 push ecx
    c.ecx = R32(0x921F94u);  // 006A4E73 mov ecx, [0x00921F94]
    c.edx = R32(c.ecx + 0x854u);  // 006A4E79 mov edx, [ecx+0x854]
    c.eax = c.esp;  // 006A4E7F mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 006A4E81 mov [esp+0x20], esp
    W32(c.eax, c.edx);  // 006A4E85 mov [eax], edx
    CallAt(c, 0x0011E750, 0x006A4E8C);  // 006A4E87 call 0x0011E750
    c.eax = R32(0x921F94u);  // 006A4E8C mov eax, [0x00921F94]
    c.esp = c.esp + 0x8u;  // 006A4E91 add esp, 0x08
    if (c.eax != c.ebx) {  // 006A4E96 jz 0x006A4E9D
        c.eax = c.eax + 0x4u;  // 006A4E98 add eax, 0x04
        goto loc_006A4E9F;  // 006A4E9B jmp 0x006A4E9F
    }
    c.eax = 0u;  // 006A4E9D xor eax, eax
loc_006A4E9F:
    c.ebp = R32(c.eax);  // 006A4E9F mov ebp, [eax]
    Push(c, 0xCu);  // 006A4EA1 push 0x0C
    CallAt(c, R32(0x922928u), 0x006A4EA9);  // 006A4EA3 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006A4EA9 add esp, 0x04
    if (c.eax != c.ebx) {  // 006A4EAE jz 0x006A4EC2
        W32(c.eax, 0x7F5BA0u);  // 006A4EB0 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6963B0u);  // 006A4EB6 mov dword ptr [eax+0x04], 0x6963B0
        W32(c.eax + 0x8u, c.ebp);  // 006A4EBD mov [eax+0x08], ebp
        goto loc_006A4EC4;  // 006A4EC0 jmp 0x006A4EC4
    }
    c.eax = 0u;  // 006A4EC2 xor eax, eax
loc_006A4EC4:
    Push(c, c.ebx);  // 006A4EC4 push ebx
    Push(c, c.eax);  // 006A4EC5 push eax
    Push(c, c.ebp);  // 006A4EC6 push ebp
    Push(c, c.ebx);  // 006A4EC7 push ebx
    Push(c, c.ebx);  // 006A4EC8 push ebx
    Push(c, c.ebx);  // 006A4EC9 push ebx
    CallAt(c, R32(0x92216Cu), 0x006A4ED0);  // 006A4ECA call [0x0092216C]
    c.eax = R32(0x921F94u);  // 006A4ED0 mov eax, [0x00921F94]
    c.esp = c.esp + 0x18u;  // 006A4ED5 add esp, 0x18
    if (c.eax != c.ebx) {  // 006A4EDA jz 0x006A4EE1
        c.ecx = c.eax + 0x4u;  // 006A4EDC lea ecx, [eax+0x04]
        goto loc_006A4EE3;  // 006A4EDF jmp 0x006A4EE3
    }
    c.ecx = 0u;  // 006A4EE1 xor ecx, ecx
loc_006A4EE3:
    c.eax = 0xC0CC371Fu;  // 006A4EE3 mov eax, 0xC0CC371F
    Push(c, c.eax);  // 006A4EE8 push eax
    Push(c, c.ecx);  // 006A4EE9 push ecx
    c.ecx = R32(c.ecx);  // 006A4EEA mov ecx, [ecx]
    c.eax = c.esp;  // 006A4EEC mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 006A4EEE mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 006A4EF2 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006A4EF9);  // 006A4EF4 call 0x0011E570
    Push(c, c.esi);  // 006A4EF9 push esi
    CallAt(c, R32(0x922540u), 0x006A4F00);  // 006A4EFA call [0x00922540]
    Push(c, c.edi);  // 006A4F00 push edi
    CallAt(c, R32(0x922540u), 0x006A4F07);  // 006A4F01 call [0x00922540]
    c.eax = R32(c.esp + 0x2Cu);  // 006A4F07 mov eax, [esp+0x2C]
    c.esp = c.esp + 0x10u;  // 006A4F0B add esp, 0x10
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x54u, 0xFFFFFFFFu);  // 006A4F10 mov dword ptr [esp+0x54], 0xFFFFFFFF
    if (ua != ub) {  // 006A4F18 jz 0x006A4F23
        Push(c, c.eax);  // 006A4F1A push eax
        CallAt(c, 0x002F5E10, 0x006A4F20);  // 006A4F1B call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006A4F20 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x4Cu);  // 006A4F23 mov ecx, [esp+0x4C]
    c.edi = Pop(c);  // 006A4F27 pop edi
    c.esi = Pop(c);  // 006A4F28 pop esi
    c.ebp = Pop(c);  // 006A4F29 pop ebp
    W32(c.fs_base, c.ecx);  // 006A4F2A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006A4F31 pop ebx
    c.esp = c.esp + 0x48u;  // 006A4F32 add esp, 0x48
    return Ret(c);  // 006A4F35 ret
}

// BroLvl_omaha_beach_LciBeachedFallguys_WaitTillLoop_6A56CD (006A56CD): a piece of BroLvl_omaha_beach_LciBeachedFallguys (+0x78D); the texts impact_flesh, event3_raft_done, fake_mg; calls DynArray_Resize, Scr_WaitTill, ScriptString_FromText, ScriptString_Release, Scr_Wait, Scr_HashName, Scr_GetArgStrings, BroScr_PutGunInHand, Scr_Free; the script interface's 0x922928, 0x92216C, 0x9221DC, 0x9221A4, 0x922540; a loop
void BroLvl_omaha_beach_LciBeachedFallguys_WaitTillLoop_6A56CD(X86Context& c) {
    uint32_t ua = 0;
    goto loc_006A56CD;
loc_006A56C7:
    c.ecx = R32(c.esp + 0x10u);  // 006A56C7 mov ecx, [esp+0x10]
    goto loc_006A56D0;  // 006A56CB jmp 0x006A56D0
loc_006A56CD:
    c.ecx = c.ecx;  // 006A56CD lea ecx, [ecx]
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

// BroLvl_omaha_beach_SpawnGroup_WaitFramesLoop_6A8FA0 (006A8FA0): the texts _spawner_gmi::Axis_Death, _spawner_gmi::Allies_Death, _spawner_gmi::KillFriends_MissionFail_OnDeath; calls Scr_GetArgStrings, ScriptString_FromRep, DynArray_Resize, ScrHandle_GetString2C18, Scr_HashScriptString, ScriptString_Release, Scr_WaitFrames, BroLvl_prologue_DynArray_At_Resize, PtrArray_RemoveValue, Scr_HashName, Scr_Free; the script interface's 0x922220, 0x92221C, 0x922214, 0x9221A4, 0x9221C0, 0x922540; a loop; an SEH frame
void BroLvl_omaha_beach_SpawnGroup_WaitFramesLoop_6A8FA0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006A8FA0 push 0xFFFFFFFF
    Push(c, 0x35D0EAu);  // 006A8FA2 push 0x35D0EA
    c.eax = R32(c.fs_base);  // 006A8FA7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006A8FAD push eax
    W32(c.fs_base, c.esp);  // 006A8FAE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 006A8FB5 sub esp, 0x28
    Push(c, c.ebx);  // 006A8FB8 push ebx
    Push(c, c.ebp);  // 006A8FB9 push ebp
    Push(c, c.esi);  // 006A8FBA push esi
    Push(c, c.edi);  // 006A8FBB push edi
    c.ebx = 0u;  // 006A8FBC xor ebx, ebx
    W32(c.esp + 0x40u, c.ebx);  // 006A8FBE mov [esp+0x40], ebx
    W32(c.esp + 0x2Cu, c.ebx);  // 006A8FC2 mov [esp+0x2C], ebx
    W32(c.esp + 0x30u, c.ebx);  // 006A8FC6 mov [esp+0x30], ebx
    W32(c.esp + 0x34u, c.ebx);  // 006A8FCA mov [esp+0x34], ebx
    c.ecx = R32(c.esp + 0x50u);  // 006A8FCE mov ecx, [esp+0x50]
    Push(c, c.ebx);  // 006A8FD2 push ebx
    c.eax = c.esp + 0x30u;  // 006A8FD3 lea eax, [esp+0x30]
    Push(c, c.eax);  // 006A8FD7 push eax
    Push(c, c.ecx);  // 006A8FD8 push ecx
    c.edx = c.esp + 0x58u;  // 006A8FD9 lea edx, [esp+0x58]
    Push(c, c.edx);  // 006A8FDD push edx
    W8(c.esp + 0x50u, uint8_t(0x1u));  // 006A8FDE mov byte ptr [esp+0x50], 0x01
    CallAt(c, 0x0011F5D0, 0x006A8FE8);  // 006A8FE3 call 0x0011F5D0
    c.eax = R32(c.esp + 0x44u);  // 006A8FE8 mov eax, [esp+0x44]
    c.esi = 0x1u;  // 006A8FEC mov esi, 0x01
    c.esp = c.esp + 0x10u;  // 006A8FF1 add esp, 0x10
    if (int32_t(c.eax) < int32_t(c.esi)) goto loc_006A931C;  // 006A8FF6 jl 0x006A931C
    Push(c, c.ebx);  // 006A8FFC push ebx
    c.ecx = c.esp + 0x18u;  // 006A8FFD lea ecx, [esp+0x18]
    CallAt(c, 0x0011D5D0, 0x006A9006);  // 006A9001 call 0x0011D5D0
    c.ecx = R32(c.esp + 0x34u);  // 006A9006 mov ecx, [esp+0x34]
    c.eax = 0u;  // 006A900A xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 006A900E setnle al
    W8(c.esp + 0x40u, uint8_t(0x2u));  // 006A9011 mov byte ptr [esp+0x40], 0x02
    if (c.eax == c.ebx) goto loc_006A930E;  // 006A9018 jz 0x006A930E
    c.edi = 0u;  // 006A901E xor edi, edi
loc_006A9020:
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x54u)));  // 006A9020 mov al, byte ptr [esp+0x54]
    if ((c.eax & 0xFF) != 0) goto loc_006A909B;  // 006A9026 jnz 0x006A909B
    c.ebx = c.esi - 0x1u;  // 006A9028 lea ebx, [esi-0x01]
    if (c.ebx < c.ecx) {  // 006A902D jnb 0x006A9037
        c.eax = R32(c.esp + 0x2Cu);  // 006A902F mov eax, [esp+0x2C]
        c.eax = c.eax + c.edi;  // 006A9033 add eax, edi
        goto loc_006A904C;  // 006A9035 jmp 0x006A904C
    }
    c.ecx = c.esi + 0x3u;  // 006A9037 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 006A903A push ecx
    Push(c, c.esi);  // 006A903B push esi
    c.ecx = c.esp + 0x34u;  // 006A903C lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x006A9045);  // 006A9040 call 0x00015A90
    c.edx = R32(c.esp + 0x2Cu);  // 006A9045 mov edx, [esp+0x2C]
    c.eax = c.edi + c.edx * 1;  // 006A9049 lea eax, [edi+edx*1]
loc_006A904C:
    c.eax = R32(c.eax);  // 006A904C mov eax, [eax]
    Push(c, c.eax);  // 006A904E push eax
    CallAt(c, R32(0x922220u), 0x006A9055);  // 006A904F call [0x00922220]
    c.esp = c.esp + 0x4u;  // 006A9055 add esp, 0x04
    if (c.eax != 0) goto loc_006A92F2;  // 006A905A jnz 0x006A92F2
    if (c.ebx < R32(c.esp + 0x34u)) {  // 006A9064 jnb 0x006A906E
        c.eax = R32(c.esp + 0x2Cu);  // 006A9066 mov eax, [esp+0x2C]
        c.eax = c.eax + c.edi;  // 006A906A add eax, edi
        goto loc_006A9083;  // 006A906C jmp 0x006A9083
    }
    c.ecx = c.esi + 0x3u;  // 006A906E lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 006A9071 push ecx
    Push(c, c.esi);  // 006A9072 push esi
    c.ecx = c.esp + 0x34u;  // 006A9073 lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x006A907C);  // 006A9077 call 0x00015A90
    c.edx = R32(c.esp + 0x2Cu);  // 006A907C mov edx, [esp+0x2C]
    c.eax = c.edi + c.edx * 1;  // 006A9080 lea eax, [edi+edx*1]
loc_006A9083:
    c.eax = R32(c.eax);  // 006A9083 mov eax, [eax]
    Push(c, c.eax);  // 006A9085 push eax
    CallAt(c, R32(0x92221Cu), 0x006A908C);  // 006A9086 call [0x0092221C]
    c.esp = c.esp + 0x4u;  // 006A908C add esp, 0x04
    if (c.eax != 0) goto loc_006A92F2;  // 006A9091 jnz 0x006A92F2
    c.ecx = R32(c.esp + 0x34u);  // 006A9097 mov ecx, [esp+0x34]
loc_006A909B:
    c.ebx = c.esi - 0x1u;  // 006A909B lea ebx, [esi-0x01]
    if (c.ebx < c.ecx) {  // 006A90A0 jnb 0x006A90AA
        c.eax = R32(c.esp + 0x2Cu);  // 006A90A2 mov eax, [esp+0x2C]
        c.eax = c.eax + c.edi;  // 006A90A6 add eax, edi
        goto loc_006A90BF;  // 006A90A8 jmp 0x006A90BF
    }
    c.ecx = c.esi + 0x3u;  // 006A90AA lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 006A90AD push ecx
    Push(c, c.esi);  // 006A90AE push esi
    c.ecx = c.esp + 0x34u;  // 006A90AF lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x006A90B8);  // 006A90B3 call 0x00015A90
    c.edx = R32(c.esp + 0x2Cu);  // 006A90B8 mov edx, [esp+0x2C]
    c.eax = c.edi + c.edx * 1;  // 006A90BC lea eax, [edi+edx*1]
loc_006A90BF:
    c.eax = R32(c.eax);  // 006A90BF mov eax, [eax]
    Push(c, c.eax);  // 006A90C1 push eax
    CallAt(c, R32(0x922214u), 0x006A90C8);  // 006A90C2 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006A90C8 add esp, 0x04
    if (c.eax == 0) goto loc_006A92F2;  // 006A90CD jz 0x006A92F2
    if (c.ebx < R32(c.esp + 0x34u)) {  // 006A90D7 jnb 0x006A90E1
        c.ecx = R32(c.esp + 0x2Cu);  // 006A90D9 mov ecx, [esp+0x2C]
        c.ecx = c.ecx + c.edi;  // 006A90DD add ecx, edi
        goto loc_006A90F6;  // 006A90DF jmp 0x006A90F6
    }
    c.edx = c.esi + 0x3u;  // 006A90E1 lea edx, [esi+0x03]
    Push(c, c.edx);  // 006A90E4 push edx
    Push(c, c.esi);  // 006A90E5 push esi
    c.ecx = c.esp + 0x34u;  // 006A90E6 lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x006A90EF);  // 006A90EA call 0x00015A90
    c.eax = R32(c.esp + 0x2Cu);  // 006A90EF mov eax, [esp+0x2C]
    c.ecx = c.edi + c.eax * 1;  // 006A90F3 lea ecx, [edi+eax*1]
loc_006A90F6:
    c.edx = c.esp + 0x10u;  // 006A90F6 lea edx, [esp+0x10]
    Push(c, c.edx);  // 006A90FA push edx
    CallAt(c, 0x0011A030, 0x006A9100);  // 006A90FB call 0x0011A030
    Push(c, c.eax);  // 006A9100 push eax
    c.eax = c.esp + 0x1Cu;  // 006A9101 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 006A9105 push eax
    W8(c.esp + 0x48u, uint8_t(0x3u));  // 006A9106 mov byte ptr [esp+0x48], 0x03
    CallAt(c, 0x0011D8B0, 0x006A9110);  // 006A910B call 0x0011D8B0
    c.ebp = R32(c.eax);  // 006A9110 mov ebp, [eax]
    c.esp = c.esp + 0x8u;  // 006A9112 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 006A9115 lea ecx, [esp+0x10]
    W8(c.esp + 0x40u, uint8_t(0x2u));  // 006A9119 mov byte ptr [esp+0x40], 0x02
    CallAt(c, 0x0011D640, 0x006A9123);  // 006A911E call 0x0011D640
    if (c.ebp != 0x678B1A5u) goto loc_006A91DD;  // 006A9129 jnz 0x006A91DD
    if (c.ebx < R32(c.esp + 0x34u)) {  // 006A9133 jnb 0x006A913E
        c.ecx = R32(c.esp + 0x2Cu);  // 006A9135 mov ecx, [esp+0x2C]
        c.eax = c.edi + c.ecx * 1;  // 006A9139 lea eax, [edi+ecx*1]
        goto loc_006A9152;  // 006A913C jmp 0x006A9152
    }
    c.edx = c.esi + 0x3u;  // 006A913E lea edx, [esi+0x03]
    Push(c, c.edx);  // 006A9141 push edx
    Push(c, c.esi);  // 006A9142 push esi
    c.ecx = c.esp + 0x34u;  // 006A9143 lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x006A914C);  // 006A9147 call 0x00015A90
    c.eax = R32(c.esp + 0x2Cu);  // 006A914C mov eax, [esp+0x2C]
    c.eax = c.eax + c.edi;  // 006A9150 add eax, edi
loc_006A9152:
    c.eax = R32(c.eax);  // 006A9152 mov eax, [eax]
    Push(c, 0xF9ED2681u);  // 006A9154 push 0xF9ED2681
    Push(c, c.eax);  // 006A9159 push eax
    CallAt(c, R32(0x9221A4u), 0x006A9160);  // 006A915A call [0x009221A4]
    Push(c, 0x2u);  // 006A9160 push 0x02
    CallAt(c, 0x0011E540, 0x006A9167);  // 006A9162 call 0x0011E540
    c.eax = R32(c.esp + 0x40u);  // 006A9167 mov eax, [esp+0x40]
    c.esp = c.esp + 0xCu;  // 006A916B add esp, 0x0C
    if (c.ebx < c.eax) {  // 006A9170 jnb 0x006A917B
        c.ecx = R32(c.esp + 0x2Cu);  // 006A9172 mov ecx, [esp+0x2C]
        c.eax = c.edi + c.ecx * 1;  // 006A9176 lea eax, [edi+ecx*1]
        goto loc_006A918F;  // 006A9179 jmp 0x006A918F
    }
    c.edx = c.esi + 0x3u;  // 006A917B lea edx, [esi+0x03]
    Push(c, c.edx);  // 006A917E push edx
    Push(c, c.esi);  // 006A917F push esi
    c.ecx = c.esp + 0x34u;  // 006A9180 lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x006A9189);  // 006A9184 call 0x00015A90
    c.eax = R32(c.esp + 0x2Cu);  // 006A9189 mov eax, [esp+0x2C]
    c.eax = c.eax + c.edi;  // 006A918D add eax, edi
loc_006A918F:
    c.ecx = R32(c.eax);  // 006A918F mov ecx, [eax]
    Push(c, c.ecx);  // 006A9191 push ecx
    CallAt(c, R32(0x922214u), 0x006A9198);  // 006A9192 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006A9198 add esp, 0x04
    if (c.eax == 0) goto loc_006A92F2;  // 006A919D jz 0x006A92F2
    c.edx = R32(0x921F94u);  // 006A91A3 mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x778u);  // 006A91A9 mov eax, [edx+0x778]
    if (int32_t(c.eax) <= 0) goto loc_006A91DD;  // 006A91B1 jle 0x006A91DD
    Push(c, c.ebx);  // 006A91B3 push ebx
    c.ecx = c.esp + 0x30u;  // 006A91B4 lea ecx, [esp+0x30]
    CallAt(c, 0x0045CB70, 0x006A91BD);  // 006A91B8 call 0x0045CB70
    c.eax = R32(c.eax);  // 006A91BD mov eax, [eax]
    Push(c, c.ecx);  // 006A91BF push ecx
    c.ecx = c.esp;  // 006A91C0 mov ecx, esp
    W32(c.ecx, c.eax);  // 006A91C2 mov [ecx], eax
    c.ecx = R32(0x921F94u);  // 006A91C4 mov ecx, [0x00921F94]
    c.ecx = c.ecx + 0x770u;  // 006A91CA add ecx, 0x770
    W32(c.esp + 0x20u, c.esp);  // 006A91D0 mov [esp+0x20], esp
    Push(c, c.ecx);  // 006A91D4 push ecx
    CallAt(c, 0x0019BA60, 0x006A91DA);  // 006A91D5 call 0x0019BA60
    c.esp = c.esp + 0x8u;  // 006A91DA add esp, 0x08
loc_006A91DD:
    if (c.ebx < R32(c.esp + 0x34u)) {  // 006A91E1 jnb 0x006A91EC
        c.edx = R32(c.esp + 0x2Cu);  // 006A91E3 mov edx, [esp+0x2C]
        c.ebp = c.edi + c.edx * 1;  // 006A91E7 lea ebp, [edi+edx*1]
        goto loc_006A9201;  // 006A91EA jmp 0x006A9201
    }
    c.eax = c.esi + 0x3u;  // 006A91EC lea eax, [esi+0x03]
    Push(c, c.eax);  // 006A91EF push eax
    Push(c, c.esi);  // 006A91F0 push esi
    c.ecx = c.esp + 0x34u;  // 006A91F1 lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x006A91FA);  // 006A91F5 call 0x00015A90
    c.ecx = R32(c.esp + 0x2Cu);  // 006A91FA mov ecx, [esp+0x2C]
    c.ebp = c.edi + c.ecx * 1;  // 006A91FE lea ebp, [edi+ecx*1]
loc_006A9201:
    c.edx = c.esp + 0x20u;  // 006A9201 lea edx, [esp+0x20]
    Push(c, 0x7F51B0u);  // 006A9205 push 0x7F51B0
    Push(c, c.edx);  // 006A920A push edx
    CallAt(c, 0x0011D890, 0x006A9210);  // 006A920B call 0x0011D890
    c.eax = R32(c.eax);  // 006A9210 mov eax, [eax]
    c.ecx = R32(c.ebp);  // 006A9212 mov ecx, [ebp]
    Push(c, c.eax);  // 006A9215 push eax
    Push(c, 0x6730AE8u);  // 006A9216 push 0x6730AE8
    Push(c, c.ecx);  // 006A921B push ecx
    CallAt(c, R32(0x9221C0u), 0x006A9222);  // 006A921C call [0x009221C0]
    c.eax = R32(c.esp + 0x48u);  // 006A9222 mov eax, [esp+0x48]
    c.esp = c.esp + 0x14u;  // 006A9226 add esp, 0x14
    if (c.ebx < c.eax) {  // 006A922B jnb 0x006A9236
        c.eax = R32(c.esp + 0x2Cu);  // 006A922D mov eax, [esp+0x2C]
        c.ebp = c.edi + c.eax * 1;  // 006A9231 lea ebp, [edi+eax*1]
        goto loc_006A924B;  // 006A9234 jmp 0x006A924B
    }
    c.ecx = c.esi + 0x3u;  // 006A9236 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 006A9239 push ecx
    Push(c, c.esi);  // 006A923A push esi
    c.ecx = c.esp + 0x34u;  // 006A923B lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x006A9244);  // 006A923F call 0x00015A90
    c.edx = R32(c.esp + 0x2Cu);  // 006A9244 mov edx, [esp+0x2C]
    c.ebp = c.edi + c.edx * 1;  // 006A9248 lea ebp, [edi+edx*1]
loc_006A924B:
    c.eax = c.esp + 0x24u;  // 006A924B lea eax, [esp+0x24]
    Push(c, 0x7F5194u);  // 006A924F push 0x7F5194
    Push(c, c.eax);  // 006A9254 push eax
    CallAt(c, 0x0011D890, 0x006A925A);  // 006A9255 call 0x0011D890
    c.eax = R32(c.eax);  // 006A925A mov eax, [eax]
    c.ecx = R32(c.ebp);  // 006A925C mov ecx, [ebp]
    Push(c, c.eax);  // 006A925F push eax
    Push(c, 0x6730AE8u);  // 006A9260 push 0x6730AE8
    Push(c, c.ecx);  // 006A9265 push ecx
    CallAt(c, R32(0x9221C0u), 0x006A926C);  // 006A9266 call [0x009221C0]
    c.eax = R32(c.esp + 0x48u);  // 006A926C mov eax, [esp+0x48]
    c.esp = c.esp + 0x14u;  // 006A9270 add esp, 0x14
    if (c.ebx < c.eax) {  // 006A9275 jnb 0x006A9280
        c.ecx = R32(c.esp + 0x2Cu);  // 006A9277 mov ecx, [esp+0x2C]
        c.ebp = c.edi + c.ecx * 1;  // 006A927B lea ebp, [edi+ecx*1]
        goto loc_006A9295;  // 006A927E jmp 0x006A9295
    }
    c.edx = c.esi + 0x3u;  // 006A9280 lea edx, [esi+0x03]
    Push(c, c.edx);  // 006A9283 push edx
    Push(c, c.esi);  // 006A9284 push esi
    c.ecx = c.esp + 0x34u;  // 006A9285 lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x006A928E);  // 006A9289 call 0x00015A90
    c.eax = R32(c.esp + 0x2Cu);  // 006A928E mov eax, [esp+0x2C]
    c.ebp = c.edi + c.eax * 1;  // 006A9292 lea ebp, [edi+eax*1]
loc_006A9295:
    c.ecx = c.esp + 0x28u;  // 006A9295 lea ecx, [esp+0x28]
    Push(c, 0x7F5164u);  // 006A9299 push 0x7F5164
    Push(c, c.ecx);  // 006A929E push ecx
    CallAt(c, 0x0011D890, 0x006A92A4);  // 006A929F call 0x0011D890
    c.eax = R32(c.eax);  // 006A92A4 mov eax, [eax]
    c.ecx = R32(c.ebp);  // 006A92A6 mov ecx, [ebp]
    Push(c, c.eax);  // 006A92A9 push eax
    Push(c, 0x6730AE8u);  // 006A92AA push 0x6730AE8
    Push(c, c.ecx);  // 006A92AF push ecx
    CallAt(c, R32(0x9221C0u), 0x006A92B6);  // 006A92B0 call [0x009221C0]
    c.eax = R32(c.esp + 0x48u);  // 006A92B6 mov eax, [esp+0x48]
    c.esp = c.esp + 0x14u;  // 006A92BA add esp, 0x14
    if (c.ebx < c.eax) {  // 006A92BF jnb 0x006A92CA
        c.edx = R32(c.esp + 0x2Cu);  // 006A92C1 mov edx, [esp+0x2C]
        c.eax = c.edi + c.edx * 1;  // 006A92C5 lea eax, [edi+edx*1]
        goto loc_006A92DF;  // 006A92C8 jmp 0x006A92DF
    }
    c.eax = c.esi + 0x3u;  // 006A92CA lea eax, [esi+0x03]
    Push(c, c.eax);  // 006A92CD push eax
    Push(c, c.esi);  // 006A92CE push esi
    c.ecx = c.esp + 0x34u;  // 006A92CF lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x006A92D8);  // 006A92D3 call 0x00015A90
    c.ecx = R32(c.esp + 0x2Cu);  // 006A92D8 mov ecx, [esp+0x2C]
    c.eax = c.edi + c.ecx * 1;  // 006A92DC lea eax, [edi+ecx*1]
loc_006A92DF:
    c.eax = R32(c.eax);  // 006A92DF mov eax, [eax]
    Push(c, c.eax);  // 006A92E1 push eax
    CallAt(c, R32(0x922540u), 0x006A92E8);  // 006A92E2 call [0x00922540]
    Push(c, 0x0u);  // 006A92E8 push 0x00
    CallAt(c, 0x0011E540, 0x006A92EF);  // 006A92EA call 0x0011E540
    c.esp = c.esp + 0x8u;  // 006A92EF add esp, 0x08
loc_006A92F2:
    c.ecx = R32(c.esp + 0x34u);  // 006A92F2 mov ecx, [esp+0x34]
    c.esi = c.esi + 1u;  // 006A92F6 inc esi
    c.eax = 0u;  // 006A92F7 xor eax, eax
    c.edi = c.edi + 0x4u;  // 006A92F9 add edi, 0x04
    c.edx = c.esi - 0x1u;  // 006A92FC lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 006A9301 setl al
    c.ebx = 0u;  // 006A9304 xor ebx, ebx
    if (c.eax != c.ebx) goto loc_006A9020;  // 006A9308 jnz 0x006A9020
loc_006A930E:
    c.ecx = c.esp + 0x14u;  // 006A930E lea ecx, [esp+0x14]
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 006A9312 mov byte ptr [esp+0x40], 0x01
    CallAt(c, 0x0011D640, 0x006A931C);  // 006A9317 call 0x0011D640
loc_006A931C:
    c.eax = R32(c.esp + 0x2Cu);  // 006A931C mov eax, [esp+0x2C]
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x40u, uint8_t(0x0u));  // 006A9322 mov byte ptr [esp+0x40], 0x00
    if (ua != ub) {  // 006A9327 jz 0x006A9332
        Push(c, c.eax);  // 006A9329 push eax
        CallAt(c, 0x002F5E10, 0x006A932F);  // 006A932A call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006A932F add esp, 0x04
    }
    c.ecx = c.esp + 0x4Cu;  // 006A9332 lea ecx, [esp+0x4C]
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 006A9336 mov dword ptr [esp+0x40], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006A9343);  // 006A933E call 0x0011D640
    c.ecx = R32(c.esp + 0x38u);  // 006A9343 mov ecx, [esp+0x38]
    c.edi = Pop(c);  // 006A9347 pop edi
    c.esi = Pop(c);  // 006A9348 pop esi
    c.ebp = Pop(c);  // 006A9349 pop ebp
    W32(c.fs_base, c.ecx);  // 006A934A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006A9351 pop ebx
    c.esp = c.esp + 0x34u;  // 006A9352 add esp, 0x34
    return Ret(c);  // 006A9355 ret
}

// BroLvl_omaha_beach_Second88BunkerTop_WaitNotify_6AE3C0 (006AE3C0): the texts 2nd_88_bunker_top_1, 2nd_88_bunker_top_2, finished spawning, omaha_depot::BunkerGuyOneDeath, node_2nd_88_bunker_top_1, omaha_depot::BunkerGuyTwoDeath, node_2nd_88_bunker_top_2; calls ScriptString_FromText, DynArray_Resize, ScriptString_Release, ScrWait_NotifyName, Scr_HashName, BroLvl_omaheach_Call; the script interface's 0x9221C4, 0x922520, 0x9221BC; an SEH frame
void BroLvl_omaha_beach_Second88BunkerTop_WaitNotify_6AE3C0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006AE3C0 push 0xFFFFFFFF
    Push(c, 0x35D738u);  // 006AE3C2 push 0x35D738
    c.eax = R32(c.fs_base);  // 006AE3C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006AE3CD push eax
    W32(c.fs_base, c.esp);  // 006AE3CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 006AE3D5 sub esp, 0x08
    Push(c, c.ebx);  // 006AE3D8 push ebx
    Push(c, c.ebp);  // 006AE3D9 push ebp
    Push(c, c.esi);  // 006AE3DA push esi
    Push(c, c.edi);  // 006AE3DB push edi
    Push(c, 0x817C3Cu);  // 006AE3DC push 0x817C3C
    c.ecx = c.esp + 0x14u;  // 006AE3E1 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006AE3EA);  // 006AE3E5 call 0x0011EB50
    Push(c, 0x0u);  // 006AE3EA push 0x00
    Push(c, 0x0u);  // 006AE3EC push 0x00
    Push(c, 0x0u);  // 006AE3EE push 0x00
    c.eax = c.esp + 0x1Cu;  // 006AE3F0 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006AE3F4 push 0xD786B4C
    Push(c, c.eax);  // 006AE3F9 push eax
    W32(c.esp + 0x34u, 0x0u);  // 006AE3FA mov dword ptr [esp+0x34], 0x00
    CallAt(c, R32(0x9221C4u), 0x006AE408);  // 006AE402 call [0x009221C4]
    c.esi = R32(0x921F94u);  // 006AE408 mov esi, [0x00921F94]
    c.esi = c.esi + 0xA60u;  // 006AE40E add esi, 0xA60
    c.edi = c.eax;  // 006AE414 mov edi, eax
    c.eax = R32(c.esi + 0x8u);  // 006AE416 mov eax, [esi+0x08]
    c.esp = c.esp + 0x14u;  // 006AE419 add esp, 0x14
    ua = c.eax;
    c.ebx = 0x1u;  // 006AE41E mov ebx, 0x01
    if (int32_t(ua) == 0) {  // 006AE423 jnbe 0x006AE42F
        Push(c, 0x4u);  // 006AE425 push 0x04
        Push(c, c.ebx);  // 006AE427 push ebx
        c.ecx = c.esi;  // 006AE428 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006AE42F);  // 006AE42A call 0x00015A90
    }
    c.esi = R32(c.esi);  // 006AE42F mov esi, [esi]
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 006AE431 or ebp, 0xFFFFFFFF
    c.ecx = c.esp + 0x10u;  // 006AE434 lea ecx, [esp+0x10]
    W32(c.esi, c.edi);  // 006AE438 mov [esi], edi
    W32(c.esp + 0x20u, c.ebp);  // 006AE43A mov [esp+0x20], ebp
    CallAt(c, 0x0011D640, 0x006AE443);  // 006AE43E call 0x0011D640
    Push(c, 0x817C28u);  // 006AE443 push 0x817C28
    c.ecx = c.esp + 0x14u;  // 006AE448 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006AE451);  // 006AE44C call 0x0011EB50
    Push(c, 0x0u);  // 006AE451 push 0x00
    Push(c, 0x0u);  // 006AE453 push 0x00
    Push(c, 0x0u);  // 006AE455 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 006AE457 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006AE45B push 0xD786B4C
    Push(c, c.ecx);  // 006AE460 push ecx
    W32(c.esp + 0x34u, c.ebx);  // 006AE461 mov [esp+0x34], ebx
    CallAt(c, R32(0x9221C4u), 0x006AE46B);  // 006AE465 call [0x009221C4]
    c.esi = R32(0x921F94u);  // 006AE46B mov esi, [0x00921F94]
    c.esi = c.esi + 0xA60u;  // 006AE471 add esi, 0xA60
    c.edi = c.eax;  // 006AE477 mov edi, eax
    c.eax = R32(c.esi + 0x8u);  // 006AE479 mov eax, [esi+0x08]
    c.esp = c.esp + 0x14u;  // 006AE47C add esp, 0x14
    if (c.eax <= c.ebx) {  // 006AE481 jnbe 0x006AE48E
        Push(c, 0x5u);  // 006AE483 push 0x05
        Push(c, 0x2u);  // 006AE485 push 0x02
        c.ecx = c.esi;  // 006AE487 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006AE48E);  // 006AE489 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 006AE48E mov esi, [esi]
    c.esi = c.esi + 0x4u;  // 006AE490 add esi, 0x04
    c.ecx = c.esp + 0x10u;  // 006AE493 lea ecx, [esp+0x10]
    W32(c.esi, c.edi);  // 006AE497 mov [esi], edi
    W32(c.esp + 0x20u, c.ebp);  // 006AE499 mov [esp+0x20], ebp
    CallAt(c, 0x0011D640, 0x006AE4A2);  // 006AE49D call 0x0011D640
    c.esi = R32(0x921F94u);  // 006AE4A2 mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0xA68u);  // 006AE4A8 mov eax, [esi+0xA68]
    c.esi = c.esi + 0xA60u;  // 006AE4AE add esi, 0xA60
    if (int32_t(c.eax) == 0) {  // 006AE4B6 jnbe 0x006AE4C2
        Push(c, 0x4u);  // 006AE4B8 push 0x04
        Push(c, c.ebx);  // 006AE4BA push ebx
        c.ecx = c.esi;  // 006AE4BB mov ecx, esi
        CallAt(c, 0x00015A90, 0x006AE4C2);  // 006AE4BD call 0x00015A90
    }
    c.esi = R32(c.esi);  // 006AE4C2 mov esi, [esi]
    c.eax = R32(c.esi);  // 006AE4C4 mov eax, [esi]
    Push(c, 0x0u);  // 006AE4C6 push 0x00
    Push(c, c.eax);  // 006AE4C8 push eax
    CallAt(c, R32(0x922520u), 0x006AE4CF);  // 006AE4C9 call [0x00922520]
    c.esi = R32(0x921F94u);  // 006AE4CF mov esi, [0x00921F94]
    c.esi = c.esi + 0x9F8u;  // 006AE4D5 add esi, 0x9F8
    c.edi = c.eax;  // 006AE4DB mov edi, eax
    c.eax = R32(c.esi + 0x8u);  // 006AE4DD mov eax, [esi+0x08]
    c.esp = c.esp + 0x8u;  // 006AE4E0 add esp, 0x08
    if (int32_t(c.eax) == 0) {  // 006AE4E5 jnbe 0x006AE4F1
        Push(c, 0x4u);  // 006AE4E7 push 0x04
        Push(c, c.ebx);  // 006AE4E9 push ebx
        c.ecx = c.esi;  // 006AE4EA mov ecx, esi
        CallAt(c, 0x00015A90, 0x006AE4F1);  // 006AE4EC call 0x00015A90
    }
    c.esi = R32(c.esi);  // 006AE4F1 mov esi, [esi]
    W32(c.esi, c.edi);  // 006AE4F3 mov [esi], edi
    c.esi = R32(0x921F94u);  // 006AE4F5 mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0xA00u);  // 006AE4FB mov eax, [esi+0xA00]
    c.esi = c.esi + 0x9F8u;  // 006AE501 add esi, 0x9F8
    if (int32_t(c.eax) == 0) {  // 006AE509 jnbe 0x006AE515
        Push(c, 0x4u);  // 006AE50B push 0x04
        Push(c, c.ebx);  // 006AE50D push ebx
        c.ecx = c.esi;  // 006AE50E mov ecx, esi
        CallAt(c, 0x00015A90, 0x006AE515);  // 006AE510 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 006AE515 mov esi, [esi]
    c.edx = R32(c.esi);  // 006AE517 mov edx, [esi]
    Push(c, 0x7F6000u);  // 006AE519 push 0x7F6000
    Push(c, c.ecx);  // 006AE51E push ecx
    c.eax = c.esp;  // 006AE51F mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 006AE521 mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 006AE525 mov [eax], edx
    CallAt(c, 0x0011E750, 0x006AE52C);  // 006AE527 call 0x0011E750
    c.esi = R32(0x921F94u);  // 006AE52C mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0xA00u);  // 006AE532 mov eax, [esi+0xA00]
    c.esi = c.esi + 0x9F8u;  // 006AE538 add esi, 0x9F8
    c.esp = c.esp + 0x8u;  // 006AE53E add esp, 0x08
    if (int32_t(c.eax) == 0) {  // 006AE543 jnbe 0x006AE54F
        Push(c, 0x4u);  // 006AE545 push 0x04
        Push(c, c.ebx);  // 006AE547 push ebx
        c.ecx = c.esi;  // 006AE548 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006AE54F);  // 006AE54A call 0x00015A90
    }
    c.esi = R32(c.esi);  // 006AE54F mov esi, [esi]
    c.eax = c.esp + 0x10u;  // 006AE551 lea eax, [esp+0x10]
    Push(c, 0x817C08u);  // 006AE555 push 0x817C08
    Push(c, c.eax);  // 006AE55A push eax
    CallAt(c, 0x0011D890, 0x006AE560);  // 006AE55B call 0x0011D890
    c.eax = R32(c.eax);  // 006AE560 mov eax, [eax]
    c.ecx = R32(c.esi);  // 006AE562 mov ecx, [esi]
    Push(c, c.eax);  // 006AE564 push eax
    Push(c, 0x6730AE8u);  // 006AE565 push 0x6730AE8
    Push(c, c.ecx);  // 006AE56A push ecx
    CallAt(c, R32(0x9221BCu), 0x006AE571);  // 006AE56B call [0x009221BC]
    c.esp = c.esp + 0x10u;  // 006AE571 add esp, 0x10
    c.ecx = c.esp;  // 006AE574 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 006AE576 mov [esp+0x14], esp
    Push(c, 0x817BECu);  // 006AE57A push 0x817BEC
    CallAt(c, 0x0011EB50, 0x006AE584);  // 006AE57F call 0x0011EB50
    c.esi = R32(0x921F94u);  // 006AE584 mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0xA00u);  // 006AE58A mov eax, [esi+0xA00]
    c.esi = c.esi + 0x9F8u;  // 006AE590 add esi, 0x9F8
    ua = c.eax;
    W32(c.esp + 0x24u, 0x2u);  // 006AE598 mov dword ptr [esp+0x24], 0x02
    if (int32_t(ua) == 0) {  // 006AE5A0 jnbe 0x006AE5AC
        Push(c, 0x4u);  // 006AE5A2 push 0x04
        Push(c, c.ebx);  // 006AE5A4 push ebx
        c.ecx = c.esi;  // 006AE5A5 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006AE5AC);  // 006AE5A7 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 006AE5AC mov esi, [esi]
    Push(c, c.ecx);  // 006AE5AE push ecx
    c.ecx = R32(c.esi);  // 006AE5AF mov ecx, [esi]
    c.eax = c.esp;  // 006AE5B1 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 006AE5B3 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 006AE5B7 mov [eax], ecx
    W32(c.esp + 0x28u, c.ebp);  // 006AE5B9 mov [esp+0x28], ebp
    CallAt(c, 0x0069C070, 0x006AE5C2);  // 006AE5BD call 0x0069C070
    c.esi = R32(0x921F94u);  // 006AE5C2 mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0xA68u);  // 006AE5C8 mov eax, [esi+0xA68]
    c.esi = c.esi + 0xA60u;  // 006AE5CE add esi, 0xA60
    c.esp = c.esp + 0x8u;  // 006AE5D4 add esp, 0x08
    if (c.eax <= c.ebx) {  // 006AE5D9 jnbe 0x006AE5E6
        Push(c, 0x5u);  // 006AE5DB push 0x05
        Push(c, 0x2u);  // 006AE5DD push 0x02
        c.ecx = c.esi;  // 006AE5DF mov ecx, esi
        CallAt(c, 0x00015A90, 0x006AE5E6);  // 006AE5E1 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 006AE5E6 mov eax, [esi]
    c.eax = c.eax + 0x4u;  // 006AE5E8 add eax, 0x04
    c.eax = R32(c.eax);  // 006AE5EB mov eax, [eax]
    Push(c, 0x0u);  // 006AE5ED push 0x00
    Push(c, c.eax);  // 006AE5EF push eax
    CallAt(c, R32(0x922520u), 0x006AE5F6);  // 006AE5F0 call [0x00922520]
    c.esi = R32(0x921F94u);  // 006AE5F6 mov esi, [0x00921F94]
    c.esi = c.esi + 0x9F8u;  // 006AE5FC add esi, 0x9F8
    c.edi = c.eax;  // 006AE602 mov edi, eax
    c.eax = R32(c.esi + 0x8u);  // 006AE604 mov eax, [esi+0x08]
    c.esp = c.esp + 0x8u;  // 006AE607 add esp, 0x08
    if (c.eax <= c.ebx) {  // 006AE60C jnbe 0x006AE619
        Push(c, 0x5u);  // 006AE60E push 0x05
        Push(c, 0x2u);  // 006AE610 push 0x02
        c.ecx = c.esi;  // 006AE612 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006AE619);  // 006AE614 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 006AE619 mov eax, [esi]
    c.eax = c.eax + 0x4u;  // 006AE61B add eax, 0x04
    W32(c.eax, c.edi);  // 006AE61E mov [eax], edi
    c.esi = R32(0x921F94u);  // 006AE620 mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0xA00u);  // 006AE626 mov eax, [esi+0xA00]
    c.esi = c.esi + 0x9F8u;  // 006AE62C add esi, 0x9F8
    if (c.eax <= c.ebx) {  // 006AE634 jnbe 0x006AE641
        Push(c, 0x5u);  // 006AE636 push 0x05
        Push(c, 0x2u);  // 006AE638 push 0x02
        c.ecx = c.esi;  // 006AE63A mov ecx, esi
        CallAt(c, 0x00015A90, 0x006AE641);  // 006AE63C call 0x00015A90
    }
    c.eax = R32(c.esi);  // 006AE641 mov eax, [esi]
    c.edx = R32(c.eax + 0x4u);  // 006AE643 mov edx, [eax+0x04]
    Push(c, 0x7F6000u);  // 006AE646 push 0x7F6000
    Push(c, c.ecx);  // 006AE64B push ecx
    c.eax = c.eax + 0x4u;  // 006AE64C add eax, 0x04
    c.ecx = c.esp;  // 006AE64F mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 006AE651 mov [esp+0x18], esp
    W32(c.ecx, c.edx);  // 006AE655 mov [ecx], edx
    CallAt(c, 0x0011E750, 0x006AE65C);  // 006AE657 call 0x0011E750
    c.esi = R32(0x921F94u);  // 006AE65C mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0xA00u);  // 006AE662 mov eax, [esi+0xA00]
    c.esi = c.esi + 0x9F8u;  // 006AE668 add esi, 0x9F8
    c.esp = c.esp + 0x8u;  // 006AE66E add esp, 0x08
    if (c.eax <= c.ebx) {  // 006AE673 jnbe 0x006AE680
        Push(c, 0x5u);  // 006AE675 push 0x05
        Push(c, 0x2u);  // 006AE677 push 0x02
        c.ecx = c.esi;  // 006AE679 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006AE680);  // 006AE67B call 0x00015A90
    }
    c.esi = R32(c.esi);  // 006AE680 mov esi, [esi]
    c.eax = c.esp + 0x14u;  // 006AE682 lea eax, [esp+0x14]
    Push(c, 0x817BCCu);  // 006AE686 push 0x817BCC
    Push(c, c.eax);  // 006AE68B push eax
    c.esi = c.esi + 0x4u;  // 006AE68C add esi, 0x04
    CallAt(c, 0x0011D890, 0x006AE694);  // 006AE68F call 0x0011D890
    c.eax = R32(c.eax);  // 006AE694 mov eax, [eax]
    c.esi = R32(c.esi);  // 006AE696 mov esi, [esi]
    Push(c, c.eax);  // 006AE698 push eax
    Push(c, 0x6730AE8u);  // 006AE699 push 0x6730AE8
    Push(c, c.esi);  // 006AE69E push esi
    CallAt(c, R32(0x9221BCu), 0x006AE6A5);  // 006AE69F call [0x009221BC]
    c.esp = c.esp + 0x10u;  // 006AE6A5 add esp, 0x10
    c.ecx = c.esp;  // 006AE6A8 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 006AE6AA mov [esp+0x14], esp
    Push(c, 0x817BB0u);  // 006AE6AE push 0x817BB0
    CallAt(c, 0x0011EB50, 0x006AE6B8);  // 006AE6B3 call 0x0011EB50
    c.esi = R32(0x921F94u);  // 006AE6B8 mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0xA00u);  // 006AE6BE mov eax, [esi+0xA00]
    c.esi = c.esi + 0x9F8u;  // 006AE6C4 add esi, 0x9F8
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x24u, 0x3u);  // 006AE6CC mov dword ptr [esp+0x24], 0x03
    if (ua <= ub) {  // 006AE6D4 jnbe 0x006AE6E1
        Push(c, 0x5u);  // 006AE6D6 push 0x05
        Push(c, 0x2u);  // 006AE6D8 push 0x02
        c.ecx = c.esi;  // 006AE6DA mov ecx, esi
        CallAt(c, 0x00015A90, 0x006AE6E1);  // 006AE6DC call 0x00015A90
    }
    c.esi = R32(c.esi);  // 006AE6E1 mov esi, [esi]
    Push(c, c.ecx);  // 006AE6E3 push ecx
    c.ecx = R32(c.esi + 0x4u);  // 006AE6E4 mov ecx, [esi+0x04]
    c.esi = c.esi + 0x4u;  // 006AE6E7 add esi, 0x04
    c.eax = c.esp;  // 006AE6EA mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 006AE6EC mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 006AE6F0 mov [eax], ecx
    W32(c.esp + 0x28u, c.ebp);  // 006AE6F2 mov [esp+0x28], ebp
    CallAt(c, 0x0069C070, 0x006AE6FB);  // 006AE6F6 call 0x0069C070
    c.ecx = R32(c.esp + 0x20u);  // 006AE6FB mov ecx, [esp+0x20]
    c.esp = c.esp + 0x8u;  // 006AE6FF add esp, 0x08
    c.edi = Pop(c);  // 006AE702 pop edi
    c.esi = Pop(c);  // 006AE703 pop esi
    c.ebp = Pop(c);  // 006AE704 pop ebp
    W32(c.fs_base, c.ecx);  // 006AE705 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006AE70C pop ebx
    c.esp = c.esp + 0x14u;  // 006AE70D add esp, 0x14
    return Ret(c);  // 006AE710 ret
}

// BroLvl_omaha_beach_MortarPits_WaitNotify_6B2020 (006B2020): the texts trigger, mortar_pit1, mortar_pit3, plant_bomb, mortar_pit_destroyed, ALL PITS DESTROYED!!!, objective_complete_6, outstanding!!!!, OMA_E07L04n_HAW_Outstandi; calls ScrWait_NotifyName, ScrHandle_GetString2B50, ScriptString_Equals, ScriptString_Release, ScrField_hce29c482, DynArray_Resize4_PROLOGUE, BroScr_TriggerOff, ScrHandle_GetString2B48, ScriptString_FromText, BroLvl_omaheach_GetCurrentZoneId_ScrHudElem_Set_04_stopwatch, Scr_WaitFrames, Scr_HashName, ScrCall_SendGameMessageBoldCStr_KASSPASS, ScrCall_SendGameMessageBoldCStr_LIBEATOR; the script interface's 0x9225C0, 0x922928, 0x92216C, 0x9221C4, 0x9221DC, 0x922544, 0x922168, 0x92218C, 0x922540, 0x9221A4, 0x9222C4, 0x92220C; an SEH frame
void BroLvl_omaha_beach_MortarPits_WaitNotify_6B2020(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006B2020 push 0xFFFFFFFF
    Push(c, 0x35DB1Bu);  // 006B2022 push 0x35DB1B
    c.eax = R32(c.fs_base);  // 006B2027 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006B202D push eax
    W32(c.fs_base, c.esp);  // 006B202E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 006B2035 sub esp, 0x0C
    Push(c, c.ebx);  // 006B2038 push ebx
    Push(c, c.ebp);  // 006B2039 push ebp
    c.ebp = R32(c.esp + 0x24u);  // 006B203A mov ebp, [esp+0x24]
    Push(c, c.esi);  // 006B203E push esi
    Push(c, c.edi);  // 006B203F push edi
    Push(c, 0x483620D5u);  // 006B2040 push 0x483620D5
    Push(c, c.ebp);  // 006B2045 push ebp
    CallAt(c, R32(0x9225C0u), 0x006B204C);  // 006B2046 call [0x009225C0]
    c.esp = c.esp + 0x8u;  // 006B204C add esp, 0x08
    Push(c, 0x83AA58u);  // 006B204F push 0x83AA58
    Push(c, c.ecx);  // 006B2054 push ecx
    c.eax = c.esp;  // 006B2055 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 006B2057 mov [esp+0x20], esp
    W32(c.eax, c.ebp);  // 006B205B mov [eax], ebp
    CallAt(c, 0x0011E750, 0x006B2062);  // 006B205D call 0x0011E750
    c.esp = c.esp + 0x8u;  // 006B2062 add esp, 0x08
    c.eax = c.esp + 0x14u;  // 006B2065 lea eax, [esp+0x14]
    Push(c, c.eax);  // 006B2069 push eax
    c.ecx = c.esp + 0x30u;  // 006B206A lea ecx, [esp+0x30]
    CallAt(c, 0x00119EF0, 0x006B2073);  // 006B206E call 0x00119EF0
    Push(c, 0x8180B8u);  // 006B2073 push 0x8180B8
    Push(c, c.eax);  // 006B2078 push eax
    W32(c.esp + 0x2Cu, 0x0u);  // 006B2079 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, 0x0011D7C0, 0x006B2086);  // 006B2081 call 0x0011D7C0
    c.edi = c.edi | 0xFFFFFFFFu;  // 006B2086 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 006B2089 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 006B208C lea ecx, [esp+0x14]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 006B2090 mov bl, al
    W32(c.esp + 0x24u, c.edi);  // 006B2092 mov [esp+0x24], edi
    CallAt(c, 0x0011D640, 0x006B209B);  // 006B2096 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_006B20E7;  // 006B209D jz 0x006B20E7
    c.eax = R32(0x921F94u);  // 006B209F mov eax, [0x00921F94]
    if (c.eax != 0) {  // 006B20A6 jz 0x006B20AD
        c.eax = c.eax + 0x4u;  // 006B20A8 add eax, 0x04
        goto loc_006B20AF;  // 006B20AB jmp 0x006B20AF
    }
    c.eax = 0u;  // 006B20AD xor eax, eax
loc_006B20AF:
    c.esi = R32(c.eax);  // 006B20AF mov esi, [eax]
    Push(c, 0xCu);  // 006B20B1 push 0x0C
    CallAt(c, R32(0x922928u), 0x006B20B9);  // 006B20B3 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006B20B9 add esp, 0x04
    if (c.eax != 0) {  // 006B20BE jz 0x006B20D2
        W32(c.eax, 0x7F5BA0u);  // 006B20C0 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x69A8E0u);  // 006B20C6 mov dword ptr [eax+0x04], 0x69A8E0
        W32(c.eax + 0x8u, c.esi);  // 006B20CD mov [eax+0x08], esi
        goto loc_006B20D4;  // 006B20D0 jmp 0x006B20D4
    }
    c.eax = 0u;  // 006B20D2 xor eax, eax
loc_006B20D4:
    Push(c, 0x0u);  // 006B20D4 push 0x00
    Push(c, c.eax);  // 006B20D6 push eax
    Push(c, c.esi);  // 006B20D7 push esi
    Push(c, 0x0u);  // 006B20D8 push 0x00
    Push(c, 0x0u);  // 006B20DA push 0x00
    Push(c, 0x0u);  // 006B20DC push 0x00
    CallAt(c, R32(0x92216Cu), 0x006B20E4);  // 006B20DE call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006B20E4 add esp, 0x18
loc_006B20E7:
    c.ecx = c.esp + 0x14u;  // 006B20E7 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 006B20EB push ecx
    c.ecx = c.esp + 0x30u;  // 006B20EC lea ecx, [esp+0x30]
    CallAt(c, 0x00119EF0, 0x006B20F5);  // 006B20F0 call 0x00119EF0
    Push(c, 0x8180ACu);  // 006B20F5 push 0x8180AC
    Push(c, c.eax);  // 006B20FA push eax
    W32(c.esp + 0x2Cu, 0x1u);  // 006B20FB mov dword ptr [esp+0x2C], 0x01
    CallAt(c, 0x0011D7C0, 0x006B2108);  // 006B2103 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 006B2108 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 006B210B lea ecx, [esp+0x14]
    W32(c.esp + 0x24u, c.edi);  // 006B210F mov [esp+0x24], edi
    CallAt(c, 0x0011D640, 0x006B2118);  // 006B2113 call 0x0011D640
    Push(c, c.ecx);  // 006B2118 push ecx
    c.eax = c.esp;  // 006B2119 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006B211B mov [esp+0x1C], esp
    W32(c.eax, c.ebp);  // 006B211F mov [eax], ebp
    CallAt(c, 0x0018F890, 0x006B2126);  // 006B2121 call 0x0018F890
    c.edi = R32(0x921F94u);  // 006B2126 mov edi, [0x00921F94]
    c.esi = R32(c.eax);  // 006B212C mov esi, [eax]
    c.eax = R32(c.edi + 0x8D8u);  // 006B212E mov eax, [edi+0x8D8]
    c.edi = c.edi + 0x8D0u;  // 006B2134 add edi, 0x8D0
    c.esp = c.esp + 0x4u;  // 006B213A add esp, 0x04
    if (c.esi >= c.eax) {  // 006B213F jb 0x006B2150
        c.eax = c.esi + 0x4u;  // 006B2141 lea eax, [esi+0x04]
        Push(c, c.eax);  // 006B2144 push eax
        c.ecx = c.esi + 0x1u;  // 006B2145 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 006B2148 push ecx
        c.ecx = c.edi;  // 006B2149 mov ecx, edi
        CallAt(c, 0x0045CAD0, 0x006B2150);  // 006B214B call 0x0045CAD0
    }
    c.edx = R32(c.edi);  // 006B2150 mov edx, [edi]
    c.eax = c.edx + c.esi * 4;  // 006B2152 lea eax, [edx+esi*4]
    Push(c, c.ecx);  // 006B2155 push ecx
    W32(c.eax, 0x1u);  // 006B2156 mov dword ptr [eax], 0x01
    c.eax = c.esp;  // 006B215C mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006B215E mov [esp+0x1C], esp
    W32(c.eax, c.ebp);  // 006B2162 mov [eax], ebp
    CallAt(c, 0x0019B830, 0x006B2169);  // 006B2164 call 0x0019B830
    c.esp = c.esp + 0x4u;  // 006B2169 add esp, 0x04
    c.eax = c.esp + 0x14u;  // 006B216C lea eax, [esp+0x14]
    Push(c, c.eax);  // 006B2170 push eax
    c.ecx = c.esp + 0x30u;  // 006B2171 lea ecx, [esp+0x30]
    CallAt(c, 0x00119E50, 0x006B217A);  // 006B2175 call 0x00119E50
    Push(c, 0x0u);  // 006B217A push 0x00
    Push(c, 0x0u);  // 006B217C push 0x00
    Push(c, 0x0u);  // 006B217E push 0x00
    Push(c, 0xD786B4Cu);  // 006B2180 push 0xD786B4C
    Push(c, c.eax);  // 006B2185 push eax
    W32(c.esp + 0x38u, 0x2u);  // 006B2186 mov dword ptr [esp+0x38], 0x02
    CallAt(c, R32(0x9221C4u), 0x006B2194);  // 006B218E call [0x009221C4]
    c.esi = c.eax;  // 006B2194 mov esi, eax
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 006B2196 or ebx, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 006B2199 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 006B219C lea ecx, [esp+0x14]
    W32(c.esp + 0x18u, c.esi);  // 006B21A0 mov [esp+0x18], esi
    W32(c.esp + 0x24u, c.ebx);  // 006B21A4 mov [esp+0x24], ebx
    CallAt(c, 0x0011D640, 0x006B21AD);  // 006B21A8 call 0x0011D640
    Push(c, 0x7FFCB4u);  // 006B21AD push 0x7FFCB4
    c.ecx = c.esp + 0x30u;  // 006B21B2 lea ecx, [esp+0x30]
    CallAt(c, 0x0011EB50, 0x006B21BB);  // 006B21B6 call 0x0011EB50
    Push(c, 0x0u);  // 006B21BB push 0x00
    Push(c, 0x0u);  // 006B21BD push 0x00
    Push(c, 0x0u);  // 006B21BF push 0x00
    c.ecx = c.esp + 0x38u;  // 006B21C1 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 006B21C5 push ecx
    Push(c, c.esi);  // 006B21C6 push esi
    W32(c.esp + 0x38u, 0x3u);  // 006B21C7 mov dword ptr [esp+0x38], 0x03
    CallAt(c, R32(0x9221DCu), 0x006B21D5);  // 006B21CF call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006B21D5 add esp, 0x14
    c.ecx = c.esp + 0x2Cu;  // 006B21D8 lea ecx, [esp+0x2C]
    W32(c.esp + 0x24u, c.ebx);  // 006B21DC mov [esp+0x24], ebx
    CallAt(c, 0x0011D640, 0x006B21E5);  // 006B21E0 call 0x0011D640
    Push(c, 0x0u);  // 006B21E5 push 0x00
    Push(c, c.esi);  // 006B21E7 push esi
    CallAt(c, R32(0x922544u), 0x006B21EE);  // 006B21E8 call [0x00922544]
    CallAt(c, 0x00695600, 0x006B21F3);  // 006B21EE call 0x00695600
    Push(c, 0xCu);  // 006B21F3 push 0x0C
    CallAt(c, R32(0x922928u), 0x006B21FB);  // 006B21F5 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 006B21FB add esp, 0x0C
    if (c.eax != 0) {  // 006B2200 jz 0x006B2214
        W32(c.eax, 0x7F5BA0u);  // 006B2202 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6953D0u);  // 006B2208 mov dword ptr [eax+0x04], 0x6953D0
        W32(c.eax + 0x8u, c.esi);  // 006B220F mov [eax+0x08], esi
        goto loc_006B2216;  // 006B2212 jmp 0x006B2216
    }
    c.eax = 0u;  // 006B2214 xor eax, eax
loc_006B2216:
    Push(c, 0x0u);  // 006B2216 push 0x00
    Push(c, c.eax);  // 006B2218 push eax
    Push(c, c.esi);  // 006B2219 push esi
    Push(c, 0x0u);  // 006B221A push 0x00
    Push(c, 0x0u);  // 006B221C push 0x00
    Push(c, 0x0u);  // 006B221E push 0x00
    CallAt(c, R32(0x922168u), 0x006B2226);  // 006B2220 call [0x00922168]
    c.esp = c.esp + 0x18u;  // 006B2226 add esp, 0x18
    CallAt(c, R32(0x92218Cu), 0x006B222F);  // 006B2229 call [0x0092218C]
    if ((c.eax & 0xFF) != 0) {  // 006B2231 jz 0x006B223D
        Push(c, 0x0u);  // 006B2233 push 0x00
        CallAt(c, 0x0011E540, 0x006B223A);  // 006B2235 call 0x0011E540
        c.esp = c.esp + 0x4u;  // 006B223A add esp, 0x04
    }
    c.edx = c.esp + 0x2Cu;  // 006B223D lea edx, [esp+0x2C]
    Push(c, c.edx);  // 006B2241 push edx
    c.ecx = c.esp + 0x1Cu;  // 006B2242 lea ecx, [esp+0x1C]
    CallAt(c, 0x00119E50, 0x006B224B);  // 006B2246 call 0x00119E50
    Push(c, 0x0u);  // 006B224B push 0x00
    Push(c, 0x0u);  // 006B224D push 0x00
    Push(c, 0x0u);  // 006B224F push 0x00
    Push(c, 0xD786B4Cu);  // 006B2251 push 0xD786B4C
    Push(c, c.eax);  // 006B2256 push eax
    W32(c.esp + 0x38u, 0x4u);  // 006B2257 mov dword ptr [esp+0x38], 0x04
    CallAt(c, R32(0x9221C4u), 0x006B2265);  // 006B225F call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006B2265 add esp, 0x14
    c.ecx = c.esp + 0x2Cu;  // 006B2268 lea ecx, [esp+0x2C]
    c.edi = c.eax;  // 006B226C mov edi, eax
    W32(c.esp + 0x24u, c.ebx);  // 006B226E mov [esp+0x24], ebx
    CallAt(c, 0x0011D640, 0x006B2277);  // 006B2272 call 0x0011D640
    Push(c, c.edi);  // 006B2277 push edi
    CallAt(c, R32(0x922540u), 0x006B227E);  // 006B2278 call [0x00922540]
    Push(c, c.esi);  // 006B227E push esi
    CallAt(c, R32(0x922540u), 0x006B2285);  // 006B227F call [0x00922540]
    Push(c, c.ebp);  // 006B2285 push ebp
    CallAt(c, R32(0x922540u), 0x006B228C);  // 006B2286 call [0x00922540]
    c.eax = R32(0x921F94u);  // 006B228C mov eax, [0x00921F94]
    c.edx = R32(c.eax + 0x9F4u);  // 006B2291 mov edx, [eax+0x9F4]
    c.esp = c.esp + 0xCu;  // 006B2297 add esp, 0x0C
    c.edx = c.edx - 1u;  // 006B229A dec edx
    W32(c.eax + 0x9F4u, c.edx);  // 006B229B mov [eax+0x9F4], edx
    c.eax = R32(0x921F94u);  // 006B22A1 mov eax, [0x00921F94]
    if (c.eax != 0) {  // 006B22A8 jz 0x006B22AF
        c.esi = c.eax + 0x4u;  // 006B22AA lea esi, [eax+0x04]
        goto loc_006B22B1;  // 006B22AD jmp 0x006B22B1
    }
    c.esi = 0u;  // 006B22AF xor esi, esi
loc_006B22B1:
    c.eax = c.esp + 0x2Cu;  // 006B22B1 lea eax, [esp+0x2C]
    Push(c, 0x816FA8u);  // 006B22B5 push 0x816FA8
    Push(c, c.eax);  // 006B22BA push eax
    CallAt(c, 0x0011D890, 0x006B22C0);  // 006B22BB call 0x0011D890
    c.eax = R32(c.eax);  // 006B22C0 mov eax, [eax]
    c.ecx = R32(c.esi);  // 006B22C2 mov ecx, [esi]
    Push(c, c.eax);  // 006B22C4 push eax
    Push(c, c.ecx);  // 006B22C5 push ecx
    CallAt(c, R32(0x9221A4u), 0x006B22CC);  // 006B22C6 call [0x009221A4]
    c.ecx = R32(0x921F94u);  // 006B22CC mov ecx, [0x00921F94]
    c.eax = R32(c.ecx + 0x9F4u);  // 006B22D2 mov eax, [ecx+0x9F4]
    c.edx = 0u;  // 006B22D8 xor edx, edx
    c.esp = c.esp + 0x10u;  // 006B22DA add esp, 0x10
    SetLow8(c.edx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 006B22DF setnle dl
    c.eax = c.edx;  // 006B22E2 mov eax, edx
    if (c.eax == 0) goto loc_006B2334;  // 006B22E6 jz 0x006B2334
    c.esi = R32(c.ecx + 0x4u);  // 006B22E8 mov esi, [ecx+0x04]
    Push(c, 0xCu);  // 006B22EB push 0x0C
    CallAt(c, R32(0x922928u), 0x006B22F3);  // 006B22ED call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006B22F3 add esp, 0x04
    if (c.eax != 0) {  // 006B22F8 jz 0x006B230C
        W32(c.eax, 0x7F5BA0u);  // 006B22FA mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6A18F0u);  // 006B2300 mov dword ptr [eax+0x04], 0x6A18F0
        W32(c.eax + 0x8u, c.esi);  // 006B2307 mov [eax+0x08], esi
        goto loc_006B230E;  // 006B230A jmp 0x006B230E
    }
    c.eax = 0u;  // 006B230C xor eax, eax
loc_006B230E:
    Push(c, 0x0u);  // 006B230E push 0x00
    Push(c, c.eax);  // 006B2310 push eax
    Push(c, c.esi);  // 006B2311 push esi
    Push(c, 0x0u);  // 006B2312 push 0x00
    Push(c, 0x0u);  // 006B2314 push 0x00
    Push(c, 0x0u);  // 006B2316 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006B231E);  // 006B2318 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006B231E add esp, 0x18
    c.ecx = R32(c.esp + 0x1Cu);  // 006B2321 mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 006B2325 mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 006B232C pop edi
    c.esi = Pop(c);  // 006B232D pop esi
    c.ebp = Pop(c);  // 006B232E pop ebp
    c.ebx = Pop(c);  // 006B232F pop ebx
    c.esp = c.esp + 0x18u;  // 006B2330 add esp, 0x18
    return Ret(c);  // 006B2333 ret
loc_006B2334:
    Push(c, 0x818094u);  // 006B2334 push 0x818094
    CallAt(c, 0x0052CD50, 0x006B233E);  // 006B2339 call 0x0052CD50
    c.ecx = R32(0x922EC0u);  // 006B233E mov ecx, [0x00922EC0]
    c.eax = R32(0x921F94u);  // 006B2344 mov eax, [0x00921F94]
    c.eax = R32(c.eax + 0x850u);  // 006B2349 mov eax, [eax+0x850]
    Push(c, c.ecx);  // 006B234F push ecx
    Push(c, 0x2681968u);  // 006B2350 push 0x2681968
    Push(c, c.eax);  // 006B2355 push eax
    CallAt(c, R32(0x9222C4u), 0x006B235C);  // 006B2356 call [0x009222C4]
    c.eax = R32(0x921F94u);  // 006B235C mov eax, [0x00921F94]
    c.esp = c.esp + 0x10u;  // 006B2361 add esp, 0x10
    if (c.eax != 0) {  // 006B2366 jz 0x006B236D
        c.esi = c.eax + 0x4u;  // 006B2368 lea esi, [eax+0x04]
        goto loc_006B236F;  // 006B236B jmp 0x006B236F
    }
    c.esi = 0u;  // 006B236D xor esi, esi
loc_006B236F:
    c.edx = c.esp + 0x2Cu;  // 006B236F lea edx, [esp+0x2C]
    Push(c, 0x815CA0u);  // 006B2373 push 0x815CA0
    Push(c, c.edx);  // 006B2378 push edx
    CallAt(c, 0x0011D890, 0x006B237E);  // 006B2379 call 0x0011D890
    c.eax = R32(c.eax);  // 006B237E mov eax, [eax]
    c.ecx = R32(c.esi);  // 006B2380 mov ecx, [esi]
    Push(c, c.eax);  // 006B2382 push eax
    Push(c, c.ecx);  // 006B2383 push ecx
    CallAt(c, R32(0x9221A4u), 0x006B238A);  // 006B2384 call [0x009221A4]
    Push(c, 0x817E1Cu);  // 006B238A push 0x817E1C
    CallAt(c, 0x005B45B0, 0x006B2394);  // 006B238F call 0x005B45B0
    c.esp = c.esp + 0x14u;  // 006B2394 add esp, 0x14
    Push(c, 0x817E00u);  // 006B2397 push 0x817E00
    c.ecx = c.esp + 0x14u;  // 006B239C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006B23A5);  // 006B23A0 call 0x0011EB50
    c.eax = R32(0x921F94u);  // 006B23A5 mov eax, [0x00921F94]
    c.eax = R32(c.eax + 0x8A0u);  // 006B23AA mov eax, [eax+0x8A0]
    Push(c, 0x0u);  // 006B23B0 push 0x00
    Push(c, 0x4DC7AA96u);  // 006B23B2 push 0x4DC7AA96
    c.ecx = c.esp + 0x18u;  // 006B23B7 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006B23BB push ecx
    Push(c, c.eax);  // 006B23BC push eax
    W32(c.esp + 0x34u, 0x5u);  // 006B23BD mov dword ptr [esp+0x34], 0x05
    CallAt(c, R32(0x92220Cu), 0x006B23CB);  // 006B23C5 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006B23CB add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 006B23CE lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, c.ebx);  // 006B23D2 mov [esp+0x24], ebx
    CallAt(c, 0x0011D640, 0x006B23DB);  // 006B23D6 call 0x0011D640
    c.ecx = R32(c.esp + 0x1Cu);  // 006B23DB mov ecx, [esp+0x1C]
    c.edi = Pop(c);  // 006B23DF pop edi
    c.esi = Pop(c);  // 006B23E0 pop esi
    c.ebp = Pop(c);  // 006B23E1 pop ebp
    W32(c.fs_base, c.ecx);  // 006B23E2 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006B23E9 pop ebx
    c.esp = c.esp + 0x18u;  // 006B23EA add esp, 0x18
    return Ret(c);  // 006B23ED ret
}

// BroLvl_omaha_beach_MortarPits_WaitLoop_6B23F0 (006B23F0): a piece of BroLvl_omaha_beach_MortarPits (+0x3D0); the texts pre_warehouse, targetname, bunker_end, 500, 505, 510, 515, 520, 525, 530, bunker_end_fight, bunker_end_guy, warehouse_ext_right, OMA_Warehouse_door; calls BroLvl_omaheach_AxisDamageAll, ScriptString_FromText, BroScr_MoveFriendlyChainTrigger, ScriptString_Release, BroScr_GetFriendlyChainTriggers, BroScr_TriggerOn, Scr_GetArgStrings, DynArray_Resize, Scr_Wait, Scr_Free; the script interface's 0x9221CC, 0x922618, 0x9221C4, 0x922520, 0x922B20, 0x922794, 0x9221DC, 0x922574; a loop; an SEH frame
void BroLvl_omaha_beach_MortarPits_WaitLoop_6B23F0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 006B23F0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006B23F6 push 0xFFFFFFFF
    Push(c, 0x35DB65u);  // 006B23F8 push 0x35DB65
    Push(c, c.eax);  // 006B23FD push eax
    c.eax = R32(0x921F94u);  // 006B23FE mov eax, [0x00921F94]
    W32(c.fs_base, c.esp);  // 006B2403 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x4Cu;  // 006B240A sub esp, 0x4C
    Push(c, c.ebx);  // 006B240D push ebx
    Push(c, c.ebp);  // 006B240E push ebp
    c.ebx = 0u;  // 006B240F xor ebx, ebx
    ua = c.eax; ub = c.ebx;
    Push(c, c.esi);  // 006B2413 push esi
    Push(c, c.edi);  // 006B2414 push edi
    if (ua != ub) {  // 006B2415 jz 0x006B241C
        c.ecx = c.eax + 0x4u;  // 006B2417 lea ecx, [eax+0x04]
        goto loc_006B241E;  // 006B241A jmp 0x006B241E
    }
    c.ecx = 0u;  // 006B241C xor ecx, ecx
loc_006B241E:
    Push(c, c.ecx);  // 006B241E push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 006B241F mov [esp+0x1C], esp
    c.ecx = R32(c.ecx);  // 006B2423 mov ecx, [ecx]
    c.eax = c.esp;  // 006B2425 mov eax, esp
    W32(c.eax, c.ecx);  // 006B2427 mov [eax], ecx
    CallAt(c, 0x006A2870, 0x006B242E);  // 006B2429 call 0x006A2870
    c.ecx = c.esp;  // 006B242E mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 006B2430 mov [esp+0x18], esp
    Push(c, 0x81812Cu);  // 006B2434 push 0x81812C
    CallAt(c, 0x0011EB50, 0x006B243E);  // 006B2439 call 0x0011EB50
    CallAt(c, 0x001A7B70, 0x006B2443);  // 006B243E call 0x001A7B70
    c.esp = c.esp + 0x4u;  // 006B2443 add esp, 0x04
    Push(c, 0x82DDA8u);  // 006B2446 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 006B244B lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006B2454);  // 006B244F call 0x0011EB50
    Push(c, 0x818120u);  // 006B2454 push 0x818120
    c.ecx = c.esp + 0x14u;  // 006B2459 lea ecx, [esp+0x14]
    W32(c.esp + 0x68u, c.ebx);  // 006B245D mov [esp+0x68], ebx
    CallAt(c, 0x0011EB50, 0x006B2466);  // 006B2461 call 0x0011EB50
    Push(c, c.ebx);  // 006B2466 push ebx
    Push(c, c.ebx);  // 006B2467 push ebx
    c.edx = c.esp + 0x1Cu;  // 006B2468 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006B246C push edx
    c.eax = c.esp + 0x1Cu;  // 006B246D lea eax, [esp+0x1C]
    Push(c, c.eax);  // 006B2471 push eax
    W8(c.esp + 0x74u, uint8_t(0x1u));  // 006B2472 mov byte ptr [esp+0x74], 0x01
    CallAt(c, R32(0x9221CCu), 0x006B247D);  // 006B2477 call [0x009221CC]
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 006B247D or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 006B2480 add esp, 0x10
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x18u, c.eax);  // 006B2485 mov [esp+0x18], eax
    if (ua == ub) {  // 006B2489 jnz 0x006B248F
        W32(c.esp + 0x18u, c.ebx);  // 006B248B mov [esp+0x18], ebx
    }
    c.ecx = c.esp + 0x10u;  // 006B248F lea ecx, [esp+0x10]
    W8(c.esp + 0x64u, uint8_t((c.ebx & 0xFF)));  // 006B2493 mov byte ptr [esp+0x64], bl
    CallAt(c, 0x0011D640, 0x006B249C);  // 006B2497 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 006B249C lea ecx, [esp+0x14]
    W32(c.esp + 0x64u, c.ebp);  // 006B24A0 mov [esp+0x64], ebp
    CallAt(c, 0x0011D640, 0x006B24A9);  // 006B24A4 call 0x0011D640
    c.ecx = R32(0x921F94u);  // 006B24A9 mov ecx, [0x00921F94]
    c.eax = R32(c.ecx + 0x7F8u);  // 006B24AF mov eax, [ecx+0x7F8]
    c.edx = c.esp + 0x18u;  // 006B24B5 lea edx, [esp+0x18]
    Push(c, c.edx);  // 006B24B9 push edx
    Push(c, c.eax);  // 006B24BA push eax
    CallAt(c, R32(0x922618u), 0x006B24C1);  // 006B24BB call [0x00922618]
    c.esp = c.esp + 0x4u;  // 006B24C1 add esp, 0x04
    c.ecx = c.esp;  // 006B24C4 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 006B24C6 mov [esp+0x18], esp
    Push(c, 0x832FE0u);  // 006B24CA push 0x832FE0
    CallAt(c, 0x0011EB50, 0x006B24D4);  // 006B24CF call 0x0011EB50
    CallAt(c, 0x001A7A00, 0x006B24D9);  // 006B24D4 call 0x001A7A00
    c.ecx = c.esp;  // 006B24D9 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 006B24DB mov [esp+0x18], esp
    Push(c, 0x81811Cu);  // 006B24DF push 0x81811C
    CallAt(c, 0x0011EB50, 0x006B24E9);  // 006B24E4 call 0x0011EB50
    CallAt(c, 0x001A7A00, 0x006B24EE);  // 006B24E9 call 0x001A7A00
    c.ecx = c.esp;  // 006B24EE mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 006B24F0 mov [esp+0x18], esp
    Push(c, 0x80AE2Cu);  // 006B24F4 push 0x80AE2C
    CallAt(c, 0x0011EB50, 0x006B24FE);  // 006B24F9 call 0x0011EB50
    CallAt(c, 0x001A7A00, 0x006B2503);  // 006B24FE call 0x001A7A00
    c.ecx = c.esp;  // 006B2503 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 006B2505 mov [esp+0x18], esp
    Push(c, 0x818118u);  // 006B2509 push 0x818118
    CallAt(c, 0x0011EB50, 0x006B2513);  // 006B250E call 0x0011EB50
    CallAt(c, 0x001A7A00, 0x006B2518);  // 006B2513 call 0x001A7A00
    c.ecx = c.esp;  // 006B2518 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 006B251A mov [esp+0x18], esp
    Push(c, 0x809444u);  // 006B251E push 0x809444
    CallAt(c, 0x0011EB50, 0x006B2528);  // 006B2523 call 0x0011EB50
    CallAt(c, 0x001A7A00, 0x006B252D);  // 006B2528 call 0x001A7A00
    c.ecx = c.esp;  // 006B252D mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 006B252F mov [esp+0x18], esp
    Push(c, 0x818114u);  // 006B2533 push 0x818114
    CallAt(c, 0x0011EB50, 0x006B253D);  // 006B2538 call 0x0011EB50
    CallAt(c, 0x001A7A00, 0x006B2542);  // 006B253D call 0x001A7A00
    c.ecx = c.esp;  // 006B2542 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 006B2544 mov [esp+0x18], esp
    Push(c, 0x818110u);  // 006B2548 push 0x818110
    CallAt(c, 0x0011EB50, 0x006B2552);  // 006B254D call 0x0011EB50
    CallAt(c, 0x001A7A00, 0x006B2557);  // 006B2552 call 0x001A7A00
    c.esp = c.esp + 0x4u;  // 006B2557 add esp, 0x04
    Push(c, 0x8180FCu);  // 006B255A push 0x8180FC
    c.ecx = c.esp + 0x18u;  // 006B255F lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006B2568);  // 006B2563 call 0x0011EB50
    Push(c, c.ebx);  // 006B2568 push ebx
    Push(c, c.ebx);  // 006B2569 push ebx
    Push(c, c.ebx);  // 006B256A push ebx
    c.eax = c.esp + 0x20u;  // 006B256B lea eax, [esp+0x20]
    Push(c, 0x93C97595u);  // 006B256F push 0x93C97595
    Push(c, c.eax);  // 006B2574 push eax
    W32(c.esp + 0x78u, 0x2u);  // 006B2575 mov dword ptr [esp+0x78], 0x02
    CallAt(c, R32(0x9221C4u), 0x006B2583);  // 006B257D call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006B2583 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 006B2586 lea ecx, [esp+0x14]
    c.esi = c.eax;  // 006B258A mov esi, eax
    W32(c.esp + 0x64u, c.ebp);  // 006B258C mov [esp+0x64], ebp
    CallAt(c, 0x0011D640, 0x006B2595);  // 006B2590 call 0x0011D640
    Push(c, c.ecx);  // 006B2595 push ecx
    c.eax = c.esp;  // 006B2596 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 006B2598 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 006B259C mov [eax], esi
    CallAt(c, 0x0019B940, 0x006B25A3);  // 006B259E call 0x0019B940
    c.esp = c.esp + 0x4u;  // 006B25A3 add esp, 0x04
    W32(c.esp + 0x20u, c.ebx);  // 006B25A6 mov [esp+0x20], ebx
    W32(c.esp + 0x24u, c.ebx);  // 006B25AA mov [esp+0x24], ebx
    W32(c.esp + 0x28u, c.ebx);  // 006B25AE mov [esp+0x28], ebx
    c.edi = 0u;  // 006B25B2 xor edi, edi
    W32(c.esp + 0x64u, 0x3u);  // 006B25B4 mov dword ptr [esp+0x64], 0x03
    W32(c.esp + 0x2Cu, c.edi);  // 006B25BC mov [esp+0x2C], edi
    W32(c.esp + 0x30u, c.ebx);  // 006B25C0 mov [esp+0x30], ebx
    W32(c.esp + 0x34u, c.ebx);  // 006B25C4 mov [esp+0x34], ebx
    Push(c, 0x8180ECu);  // 006B25C8 push 0x8180EC
    c.ecx = c.esp + 0x18u;  // 006B25CD lea ecx, [esp+0x18]
    W8(c.esp + 0x68u, uint8_t(0x4u));  // 006B25D1 mov byte ptr [esp+0x68], 0x04
    CallAt(c, 0x0011EB50, 0x006B25DB);  // 006B25D6 call 0x0011EB50
    Push(c, c.ebx);  // 006B25DB push ebx
    c.ecx = c.esp + 0x24u;  // 006B25DC lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 006B25E0 push ecx
    c.eax = 0xD786B4Cu;  // 006B25E1 mov eax, 0xD786B4C
    Push(c, c.eax);  // 006B25E6 push eax
    c.edx = c.esp + 0x20u;  // 006B25E7 lea edx, [esp+0x20]
    Push(c, c.edx);  // 006B25EB push edx
    W8(c.esp + 0x74u, uint8_t(0x5u));  // 006B25EC mov byte ptr [esp+0x74], 0x05
    CallAt(c, 0x0011F5D0, 0x006B25F6);  // 006B25F1 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006B25F6 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 006B25F9 lea ecx, [esp+0x14]
    W8(c.esp + 0x64u, uint8_t(0x4u));  // 006B25FD mov byte ptr [esp+0x64], 0x04
    CallAt(c, 0x0011D640, 0x006B2607);  // 006B2602 call 0x0011D640
    c.eax = R32(c.esp + 0x28u);  // 006B2607 mov eax, [esp+0x28]
    c.ecx = 0u;  // 006B260B xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 006B260F setnle cl
    if (c.ecx == c.ebx) goto loc_006B269C;  // 006B2614 jz 0x006B269C
    c.esi = 0x1u;  // 006B261A mov esi, 0x01
loc_006B2620:
    c.ecx = c.esi - 0x1u;  // 006B2620 lea ecx, [esi-0x01]
    if (c.ecx < c.eax) {  // 006B2625 jnb 0x006B262F
        c.eax = R32(c.esp + 0x20u);  // 006B2627 mov eax, [esp+0x20]
        c.eax = c.eax + c.edi;  // 006B262B add eax, edi
        goto loc_006B2644;  // 006B262D jmp 0x006B2644
    }
    c.ecx = c.esi + 0x3u;  // 006B262F lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 006B2632 push ecx
    Push(c, c.esi);  // 006B2633 push esi
    c.ecx = c.esp + 0x28u;  // 006B2634 lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x006B263D);  // 006B2638 call 0x00015A90
    c.edx = R32(c.esp + 0x20u);  // 006B263D mov edx, [esp+0x20]
    c.eax = c.edi + c.edx * 1;  // 006B2641 lea eax, [edi+edx*1]
loc_006B2644:
    c.eax = R32(c.eax);  // 006B2644 mov eax, [eax]
    Push(c, c.ebx);  // 006B2646 push ebx
    Push(c, c.eax);  // 006B2647 push eax
    CallAt(c, R32(0x922520u), 0x006B264E);  // 006B2648 call [0x00922520]
    c.ecx = R32(c.esp + 0x3Cu);  // 006B264E mov ecx, [esp+0x3C]
    c.ebp = c.eax;  // 006B2652 mov ebp, eax
    c.eax = c.esi - 0x1u;  // 006B2654 lea eax, [esi-0x01]
    c.esp = c.esp + 0x8u;  // 006B2657 add esp, 0x08
    if (c.eax < c.ecx) {  // 006B265C jnb 0x006B2666
        c.eax = R32(c.esp + 0x2Cu);  // 006B265E mov eax, [esp+0x2C]
        c.eax = c.eax + c.edi;  // 006B2662 add eax, edi
        goto loc_006B267B;  // 006B2664 jmp 0x006B267B
    }
    c.ecx = c.esi + 0x3u;  // 006B2666 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 006B2669 push ecx
    Push(c, c.esi);  // 006B266A push esi
    c.ecx = c.esp + 0x34u;  // 006B266B lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x006B2674);  // 006B266F call 0x00015A90
    c.edx = R32(c.esp + 0x2Cu);  // 006B2674 mov edx, [esp+0x2C]
    c.eax = c.edi + c.edx * 1;  // 006B2678 lea eax, [edi+edx*1]
loc_006B267B:
    c.esi = c.esi + 1u;  // 006B267B inc esi
    c.edx = 0u;  // 006B267C xor edx, edx
    W32(c.eax, c.ebp);  // 006B267E mov [eax], ebp
    c.eax = R32(c.esp + 0x28u);  // 006B2680 mov eax, [esp+0x28]
    c.ecx = c.esi - 0x1u;  // 006B2684 lea ecx, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 006B2687 add edi, 0x04
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 006B268C setl dl
    c.ecx = c.edx;  // 006B268F mov ecx, edx
    if (c.ecx != c.ebx) goto loc_006B2620;  // 006B2693 jnz 0x006B2620
    c.edi = R32(c.esp + 0x2Cu);  // 006B2695 mov edi, [esp+0x2C]
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 006B2699 or ebp, 0xFFFFFFFF
loc_006B269C:
    Push(c, 0x40A00000u);  // 006B269C push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x006B26A6);  // 006B26A1 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006B26A6 add esp, 0x04
    Push(c, 0x8180D8u);  // 006B26A9 push 0x8180D8
    c.ecx = c.esp + 0x18u;  // 006B26AE lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006B26B7);  // 006B26B2 call 0x0011EB50
    Push(c, c.ebx);  // 006B26B7 push ebx
    Push(c, c.ebx);  // 006B26B8 push ebx
    Push(c, c.ebx);  // 006B26B9 push ebx
    c.eax = c.esp + 0x20u;  // 006B26BA lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 006B26BE push 0xD786B4C
    Push(c, c.eax);  // 006B26C3 push eax
    W8(c.esp + 0x78u, uint8_t(0x6u));  // 006B26C4 mov byte ptr [esp+0x78], 0x06
    CallAt(c, R32(0x9221C4u), 0x006B26CF);  // 006B26C9 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006B26CF add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 006B26D2 lea ecx, [esp+0x14]
    c.esi = c.eax;  // 006B26D6 mov esi, eax
    W8(c.esp + 0x64u, uint8_t(0x4u));  // 006B26D8 mov byte ptr [esp+0x64], 0x04
    CallAt(c, 0x0011D640, 0x006B26E2);  // 006B26DD call 0x0011D640
    c.ecx = c.esp + 0x50u;  // 006B26E2 lea ecx, [esp+0x50]
    Push(c, c.esi);  // 006B26E6 push esi
    Push(c, c.ecx);  // 006B26E7 push ecx
    CallAt(c, R32(0x922B20u), 0x006B26EE);  // 006B26E8 call [0x00922B20]
    c.edx = R32(c.eax);  // 006B26EE mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 006B26F0 mov ecx, [eax+0x04]
    Push(c, 0x3F000000u);  // 006B26F3 push 0x3F000000
    W32(c.esp + 0x44u, c.edx);  // 006B26F8 mov [esp+0x44], edx
    c.edx = R32(c.eax + 0x8u);  // 006B26FC mov edx, [eax+0x08]
    LoadSS(c, 2, R32(c.esp + 0x44u));  // 006B26FF movss xmm2, dword ptr [esp+0x44]
    Push(c, 0x3F000000u);  // 006B2705 push 0x3F000000
    Push(c, 0x40800000u);  // 006B270A push 0x40800000
    c.eax = c.esp + 0x58u;  // 006B270F lea eax, [esp+0x58]
    W32(c.esp + 0x50u, c.ecx);  // 006B2713 mov [esp+0x50], ecx
    LoadSS(c, 0, R32(c.esp + 0x50u));  // 006B2717 movss xmm0, dword ptr [esp+0x50]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EB68u);  // 006B271D subss xmm0, [0x0083EB68]
    Push(c, c.eax);  // 006B2725 push eax
    W32(c.esp + 0x58u, c.edx);  // 006B2726 mov [esp+0x58], edx
    LoadSS(c, 1, R32(c.esp + 0x58u));  // 006B272A movss xmm1, dword ptr [esp+0x58]
    Push(c, c.esi);  // 006B2730 push esi
    W32(c.esp + 0x60u, c.xmm[2].u[0]);  // 006B2731 movss [esp+0x60], xmm2
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 006B2737 movss [esp+0x64], xmm0
    W32(c.esp + 0x68u, c.xmm[1].u[0]);  // 006B273D movss [esp+0x68], xmm1
    CallAt(c, R32(0x922794u), 0x006B2749);  // 006B2743 call [0x00922794]
    c.esp = c.esp + 0x1Cu;  // 006B2749 add esp, 0x1C
    Push(c, 0x8180C4u);  // 006B274C push 0x8180C4
    c.ecx = c.esp + 0x20u;  // 006B2751 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x006B275A);  // 006B2755 call 0x0011EB50
    Push(c, c.ebx);  // 006B275A push ebx
    Push(c, c.ebx);  // 006B275B push ebx
    Push(c, c.ebx);  // 006B275C push ebx
    c.ecx = c.esp + 0x28u;  // 006B275D lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 006B2761 push ecx
    Push(c, c.esi);  // 006B2762 push esi
    W8(c.esp + 0x78u, uint8_t(0x7u));  // 006B2763 mov byte ptr [esp+0x78], 0x07
    CallAt(c, R32(0x9221DCu), 0x006B276E);  // 006B2768 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006B276E add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 006B2771 lea ecx, [esp+0x1C]
    W8(c.esp + 0x64u, uint8_t(0x4u));  // 006B2775 mov byte ptr [esp+0x64], 0x04
    CallAt(c, 0x0011D640, 0x006B277F);  // 006B277A call 0x0011D640
    Push(c, c.esi);  // 006B277F push esi
    CallAt(c, R32(0x922574u), 0x006B2786);  // 006B2780 call [0x00922574]
    c.esp = c.esp + 0x4u;  // 006B2786 add esp, 0x04
    ua = c.edi; ub = c.ebx;
    W8(c.esp + 0x64u, uint8_t(0x3u));  // 006B278B mov byte ptr [esp+0x64], 0x03
    if (ua != ub) {  // 006B2790 jz 0x006B279B
        Push(c, c.edi);  // 006B2792 push edi
        CallAt(c, 0x002F5E10, 0x006B2798);  // 006B2793 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006B2798 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x20u);  // 006B279B mov eax, [esp+0x20]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x64u, c.ebp);  // 006B27A1 mov [esp+0x64], ebp
    if (ua != ub) {  // 006B27A5 jz 0x006B27B0
        Push(c, c.eax);  // 006B27A7 push eax
        CallAt(c, 0x002F5E10, 0x006B27AD);  // 006B27A8 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006B27AD add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x5Cu);  // 006B27B0 mov ecx, [esp+0x5C]
    c.edi = Pop(c);  // 006B27B4 pop edi
    c.esi = Pop(c);  // 006B27B5 pop esi
    c.ebp = Pop(c);  // 006B27B6 pop ebp
    W32(c.fs_base, c.ecx);  // 006B27B7 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006B27BE pop ebx
    c.esp = c.esp + 0x58u;  // 006B27BF add esp, 0x58
    return Ret(c);  // 006B27C2 ret
}

// BroLvl_omaha_beach_WaitLoop_6C3400 (006C3400): calls ScrField_script_delay_min_IsDefined, ScrField_script_delay_max_IsDefined, ScrField_script_delay_min, ScrField_script_delay_max, ScrField_6C6AD902_IsDefined_OMAHEACH, ScrIface_Jump9E8, ScriptKeyTable_GetArray, PtrVector_Assign_PROLOGUE_45C270, IntArray_SwapPairs, ScriptKeyTable_Find, KeyTable_Set, DynArray_Resize, Scr_Wait, Scr_Free; the script interface's 0x922928, 0x92216C, 0x922238, 0x9221A4; a loop; an SEH frame
void BroLvl_omaha_beach_WaitLoop_6C3400(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006C3400 push 0xFFFFFFFF
    Push(c, 0x35E9AEu);  // 006C3402 push 0x35E9AE
    c.eax = R32(c.fs_base);  // 006C3407 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006C340D push eax
    W32(c.fs_base, c.esp);  // 006C340E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x34u;  // 006C3415 sub esp, 0x34
    Push(c, c.ebx);  // 006C3418 push ebx
    Push(c, c.ebp);  // 006C3419 push ebp
    c.ebp = 0u;  // 006C341A xor ebp, ebp
    Push(c, c.esi);  // 006C341C push esi
    Push(c, c.edi);  // 006C341D push edi
    W32(c.esp + 0x2Cu, c.ebp);  // 006C341E mov [esp+0x2C], ebp
    W32(c.esp + 0x30u, c.ebp);  // 006C3422 mov [esp+0x30], ebp
    W32(c.esp + 0x34u, c.ebp);  // 006C3426 mov [esp+0x34], ebp
    W32(c.esp + 0x4Cu, c.ebp);  // 006C342A mov [esp+0x4C], ebp
    W32(c.esp + 0x38u, c.ebp);  // 006C342E mov [esp+0x38], ebp
    W32(c.esp + 0x3Cu, c.ebp);  // 006C3432 mov [esp+0x3C], ebp
    W32(c.esp + 0x40u, c.ebp);  // 006C3436 mov [esp+0x40], ebp
    c.ebx = R32(c.esp + 0x54u);  // 006C343A mov ebx, [esp+0x54]
    Push(c, c.ecx);  // 006C343E push ecx
    c.eax = c.esp;  // 006C343F mov eax, esp
    W32(c.eax, c.ebx);  // 006C3441 mov [eax], ebx
    c.eax = c.esp + 0x17u;  // 006C3443 lea eax, [esp+0x17]
    W32(c.esp + 0x2Cu, c.esp);  // 006C3447 mov [esp+0x2C], esp
    Push(c, c.eax);  // 006C344B push eax
    W8(c.esp + 0x54u, uint8_t(0x1u));  // 006C344C mov byte ptr [esp+0x54], 0x01
    CallAt(c, 0x00190540, 0x006C3456);  // 006C3451 call 0x00190540
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 006C3456 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 006C3458 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_006C34A7;  // 006C345D jz 0x006C34A7
    Push(c, c.ecx);  // 006C345F push ecx
    c.eax = c.esp;  // 006C3460 mov eax, esp
    c.ecx = c.esp + 0x17u;  // 006C3462 lea ecx, [esp+0x17]
    W32(c.esp + 0x2Cu, c.esp);  // 006C3466 mov [esp+0x2C], esp
    Push(c, c.ecx);  // 006C346A push ecx
    W32(c.eax, c.ebx);  // 006C346B mov [eax], ebx
    CallAt(c, 0x0018FB60, 0x006C3472);  // 006C346D call 0x0018FB60
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 006C3472 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 006C3474 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_006C34A7;  // 006C3479 jz 0x006C34A7
    Push(c, c.ecx);  // 006C347B push ecx
    c.eax = c.esp;  // 006C347C mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006C347E mov [esp+0x2C], esp
    W32(c.eax, c.ebx);  // 006C3482 mov [eax], ebx
    CallAt(c, 0x001904F0, 0x006C3489);  // 006C3484 call 0x001904F0
    c.edx = R32(c.eax);  // 006C3489 mov edx, [eax]
    c.eax = c.esp;  // 006C348B mov eax, esp
    W32(c.esp + 0x18u, c.edx);  // 006C348D mov [esp+0x18], edx
    W32(c.esp + 0x2Cu, c.esp);  // 006C3491 mov [esp+0x2C], esp
    W32(c.eax, c.ebx);  // 006C3495 mov [eax], ebx
    CallAt(c, 0x0018FB10, 0x006C349C);  // 006C3497 call 0x0018FB10
    c.eax = R32(c.eax);  // 006C349C mov eax, [eax]
    c.esp = c.esp + 0x4u;  // 006C349E add esp, 0x04
    W32(c.esp + 0x1Cu, c.eax);  // 006C34A1 mov [esp+0x1C], eax
    goto loc_006C3515;  // 006C34A5 jmp 0x006C3515
loc_006C34A7:
    Push(c, c.ecx);  // 006C34A7 push ecx
    c.eax = c.esp;  // 006C34A8 mov eax, esp
    c.esi = c.esp + 0x17u;  // 006C34AA lea esi, [esp+0x17]
    W32(c.esp + 0x2Cu, c.esp);  // 006C34AE mov [esp+0x2C], esp
    W32(c.eax, c.ebx);  // 006C34B2 mov [eax], ebx
    CallAt(c, 0x006B4B10, 0x006C34B9);  // 006C34B4 call 0x006B4B10
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 006C34B9 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 006C34BB add esp, 0x04
    if ((c.ecx & 0xFF) != 0) {  // 006C34C0 jz 0x006C34F9
        LoadSS(c, 0, R32(0x83EB20u));  // 006C34C2 movss xmm0, dword ptr [0x0083EB20]
        c.xmm[1].f[0] = float(int32_t(R32(c.esp + 0x40u)));  // 006C34CA cvtsi2ss xmm1, [esp+0x40]
        c.xmm[2] = c.xmm[0];  // 006C34D0 movaps xmm2, xmm0
        c.xmm[2].f[0] = c.xmm[2].f[0] / c.xmm[1].f[0];  // 006C34D3 divss xmm2, xmm1
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83EAF4u));  // 006C34D7 mulss xmm1, [0x0083EAF4]
        W32(c.esp + 0x14u, c.xmm[2].u[0]);  // 006C34DF movss [esp+0x14], xmm2
        c.ecx = R32(c.esp + 0x14u);  // 006C34E5 mov ecx, [esp+0x14]
        W32(c.esp + 0x24u, c.ecx);  // 006C34E9 mov [esp+0x24], ecx
        c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 006C34ED divss xmm0, xmm1
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x24u));  // 006C34F1 addss xmm0, [esp+0x24]
        goto loc_006C350F;  // 006C34F7 jmp 0x006C350F
    }
    LoadSS(c, 0, R32(0x83EC24u));  // 006C34F9 movss xmm0, dword ptr [0x0083EC24]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 006C3501 movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(0x83EBA8u));  // 006C3507 movss xmm0, dword ptr [0x0083EBA8]
loc_006C350F:
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 006C350F movss [esp+0x1C], xmm0
loc_006C3515:
    Push(c, c.ecx);  // 006C3515 push ecx
    c.eax = c.esp;  // 006C3516 mov eax, esp
    c.esi = c.esp + 0x17u;  // 006C3518 lea esi, [esp+0x17]
    W32(c.esp + 0x2Cu, c.esp);  // 006C351C mov [esp+0x2C], esp
    W32(c.eax, c.ebx);  // 006C3520 mov [eax], ebx
    CallAt(c, 0x006B4B10, 0x006C3527);  // 006C3522 call 0x006B4B10
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 006C3527 mov al, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 006C3529 add esp, 0x04
    if ((c.eax & 0xFF) != 0) {  // 006C352E jz 0x006C3558
        Push(c, c.ebx);  // 006C3530 push ebx
        CallAt(c, 0x0011DB20, 0x006C3536);  // 006C3531 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 006C3536 add esp, 0x04
        if (c.eax == c.ebp) {  // 006C353B jnz 0x006C3542
            c.eax = 0x922E94u;  // 006C353D mov eax, 0x922E94
        }
        Push(c, 0x6C6AD902u);  // 006C3542 push 0x6C6AD902
        c.ecx = c.eax;  // 006C3547 mov ecx, eax
        CallAt(c, 0x0045CD50, 0x006C354E);  // 006C3549 call 0x0045CD50
        Push(c, c.eax);  // 006C354E push eax
        c.ecx = c.esp + 0x3Cu;  // 006C354F lea ecx, [esp+0x3C]
        CallAt(c, 0x0045C270, 0x006C3558);  // 006C3553 call 0x0045C270
    }
    Push(c, c.ebx);  // 006C3558 push ebx
    CallAt(c, 0x0011DB20, 0x006C355E);  // 006C3559 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006C355E add esp, 0x04
    if (c.eax == c.ebp) {  // 006C3563 jnz 0x006C356A
        c.eax = 0x922E94u;  // 006C3565 mov eax, 0x922E94
    }
    Push(c, 0x828396C6u);  // 006C356A push 0x828396C6
    c.ecx = c.eax;  // 006C356F mov ecx, eax
    CallAt(c, 0x0045CD50, 0x006C3576);  // 006C3571 call 0x0045CD50
    Push(c, c.eax);  // 006C3576 push eax
    c.ecx = c.esp + 0x30u;  // 006C3577 lea ecx, [esp+0x30]
    CallAt(c, 0x0045C270, 0x006C3580);  // 006C357B call 0x0045C270
    if (R32(c.esp + 0x30u) == c.ebp) goto loc_006C378C;  // 006C3584 jz 0x006C378C
    if (R32(c.esp + 0x3Cu) != c.ebp) {  // 006C358E jz 0x006C359D
        c.edx = c.esp + 0x38u;  // 006C3590 lea edx, [esp+0x38]
        Push(c, c.edx);  // 006C3594 push edx
        CallAt(c, 0x001A95E0, 0x006C359A);  // 006C3595 call 0x001A95E0
        c.esp = c.esp + 0x4u;  // 006C359A add esp, 0x04
    }
    W32(c.esp + 0x20u, c.ebp);  // 006C359D mov [esp+0x20], ebp
loc_006C35A1:
    Push(c, c.ebx);  // 006C35A1 push ebx
    CallAt(c, 0x0011DB20, 0x006C35A7);  // 006C35A2 call 0x0011DB20
    c.esi = c.eax;  // 006C35A7 mov esi, eax
    c.esp = c.esp + 0x4u;  // 006C35A9 add esp, 0x04
    if (c.esi == c.ebp) {  // 006C35AE jnz 0x006C35B5
        c.esi = 0x922E94u;  // 006C35B0 mov esi, 0x922E94
    }
    Push(c, 0x8D3BA799u);  // 006C35B5 push 0x8D3BA799
    c.ecx = c.esi;  // 006C35BA mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006C35C1);  // 006C35BC call 0x0011DB70
    if (c.eax == c.ebp) {  // 006C35C3 jnz 0x006C35D7
        c.eax = R32(0x922EC0u);  // 006C35C5 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 006C35CA push eax
        Push(c, 0x8D3BA799u);  // 006C35CB push 0x8D3BA799
        c.ecx = c.esi;  // 006C35D0 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x006C35D7);  // 006C35D2 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 006C35D7 mov eax, [eax]
    c.edx = R32(c.esp + 0x20u);  // 006C35D9 mov edx, [esp+0x20]
    c.ecx = 0u;  // 006C35DD xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.edx) < int32_t(c.eax)) ? 1u : 0u);  // 006C35E1 setl cl
    c.eax = c.ecx;  // 006C35E4 mov eax, ecx
    if (c.eax == c.ebp) goto loc_006C378C;  // 006C35E8 jz 0x006C378C
    c.edx = c.esp + 0x2Cu;  // 006C35EE lea edx, [esp+0x2C]
    Push(c, c.edx);  // 006C35F2 push edx
    CallAt(c, 0x001A95E0, 0x006C35F8);  // 006C35F3 call 0x001A95E0
    c.edx = R32(c.esp + 0x38u);  // 006C35F8 mov edx, [esp+0x38]
    c.esp = c.esp + 0x4u;  // 006C35FC add esp, 0x04
    c.edi = 0u;  // 006C35FF xor edi, edi
    ua = c.edx; ub = c.ebp;
    W32(c.esp + 0x18u, c.ebp);  // 006C3603 mov [esp+0x18], ebp
    if (int32_t(ua) <= int32_t(ub)) goto loc_006C3783;  // 006C3607 jle 0x006C3783
    c.ecx = c.ecx;  // 006C360D lea ecx, [ecx]
loc_006C3610:
    if (R32(c.esp + 0x3Cu) == c.ebp) goto loc_006C36D7;  // 006C3614 jz 0x006C36D7
    c.ecx = R32(c.esp + 0x40u);  // 006C361A mov ecx, [esp+0x40]
    c.eax = R32(c.esp + 0x18u);  // 006C361E mov eax, [esp+0x18]
    c.eax = c.eax + c.ecx;  // 006C3622 add eax, ecx
    if (int32_t(c.eax) < int32_t(c.edi)) {  // 006C3626 jnl 0x006C362C
        W32(c.esp + 0x18u, c.edi);  // 006C3628 mov [esp+0x18], edi
    }
    c.eax = R32(0x921F94u);  // 006C362C mov eax, [0x00921F94]
    if (c.eax != c.ebp) {  // 006C3633 jz 0x006C363E
        c.eax = c.eax + 0x4u;  // 006C3635 add eax, 0x04
        W32(c.esp + 0x24u, c.eax);  // 006C3638 mov [esp+0x24], eax
        goto loc_006C3642;  // 006C363C jmp 0x006C3642
    }
    W32(c.esp + 0x24u, c.ebp);  // 006C363E mov [esp+0x24], ebp
loc_006C3642:
    c.esi = R32(c.esp + 0x18u);  // 006C3642 mov esi, [esp+0x18]
    c.esi = c.esi - c.edi;  // 006C3646 sub esi, edi
    if (c.esi >= c.ecx) {  // 006C364A jb 0x006C3661
        c.edx = c.esi + 0x4u;  // 006C364C lea edx, [esi+0x04]
        Push(c, c.edx);  // 006C364F push edx
        c.eax = c.esi + 0x1u;  // 006C3650 lea eax, [esi+0x01]
        Push(c, c.eax);  // 006C3653 push eax
        c.ecx = c.esp + 0x40u;  // 006C3654 lea ecx, [esp+0x40]
        CallAt(c, 0x00015A90, 0x006C365D);  // 006C3658 call 0x00015A90
        c.edx = R32(c.esp + 0x34u);  // 006C365D mov edx, [esp+0x34]
    }
    ua = c.edi; ub = c.edx;
    c.ecx = R32(c.esp + 0x38u);  // 006C3663 mov ecx, [esp+0x38]
    c.ebx = c.ecx + c.esi * 4;  // 006C3667 lea ebx, [ecx+esi*4]
    if (ua >= ub) {  // 006C366A jb 0x006C367D
        c.eax = c.edi + 0x1u;  // 006C366C lea eax, [edi+0x01]
        c.ecx = c.eax + 0x3u;  // 006C366F lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 006C3672 push ecx
        Push(c, c.eax);  // 006C3673 push eax
        c.ecx = c.esp + 0x34u;  // 006C3674 lea ecx, [esp+0x34]
        CallAt(c, 0x00015A90, 0x006C367D);  // 006C3678 call 0x00015A90
    }
    c.edx = R32(c.esp + 0x2Cu);  // 006C367D mov edx, [esp+0x2C]
    c.eax = R32(c.esp + 0x24u);  // 006C3681 mov eax, [esp+0x24]
    c.esi = R32(c.eax);  // 006C3685 mov esi, [eax]
    Push(c, 0x18u);  // 006C3687 push 0x18
    c.ebp = c.edx + c.edi * 4;  // 006C3689 lea ebp, [edx+edi*4]
    CallAt(c, R32(0x922928u), 0x006C3692);  // 006C368C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006C3692 add esp, 0x04
    if (c.eax != 0) {  // 006C3697 jz 0x006C36BF
        W32(c.eax, 0x80E578u);  // 006C3699 mov dword ptr [eax], 0x80E578
        W32(c.eax + 0x4u, 0x6C1450u);  // 006C369F mov dword ptr [eax+0x04], 0x6C1450
        W32(c.eax + 0x8u, c.esi);  // 006C36A6 mov [eax+0x08], esi
        c.ecx = R32(c.ebp);  // 006C36A9 mov ecx, [ebp]
        W32(c.eax + 0xCu, c.ecx);  // 006C36AC mov [eax+0x0C], ecx
        c.edx = R32(c.ebx);  // 006C36AF mov edx, [ebx]
        W32(c.eax + 0x10u, c.edx);  // 006C36B1 mov [eax+0x10], edx
        c.ecx = R32(0x922EBCu);  // 006C36B4 mov ecx, [0x00922EBC]
        W32(c.eax + 0x14u, c.ecx);  // 006C36BA mov [eax+0x14], ecx
        goto loc_006C36C1;  // 006C36BD jmp 0x006C36C1
    }
    c.eax = 0u;  // 006C36BF xor eax, eax
loc_006C36C1:
    Push(c, 0x0u);  // 006C36C1 push 0x00
    Push(c, c.eax);  // 006C36C3 push eax
    Push(c, c.esi);  // 006C36C4 push esi
    Push(c, 0x0u);  // 006C36C5 push 0x00
    Push(c, 0x0u);  // 006C36C7 push 0x00
    Push(c, 0x0u);  // 006C36C9 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006C36D1);  // 006C36CB call [0x0092216C]
    c.ebx = R32(c.esp + 0x6Cu);  // 006C36D1 mov ebx, [esp+0x6C]
    goto loc_006C3750;  // 006C36D5 jmp 0x006C3750
loc_006C36D7:
    c.eax = R32(0x921F94u);  // 006C36D7 mov eax, [0x00921F94]
    if (c.eax != c.ebp) {  // 006C36DE jz 0x006C36E5
        c.esi = c.eax + 0x4u;  // 006C36E0 lea esi, [eax+0x04]
        goto loc_006C36E7;  // 006C36E3 jmp 0x006C36E7
    }
    c.esi = 0u;  // 006C36E5 xor esi, esi
loc_006C36E7:
    if (c.edi >= c.edx) {  // 006C36E9 jb 0x006C36FC
        c.eax = c.edi + 0x1u;  // 006C36EB lea eax, [edi+0x01]
        c.ecx = c.eax + 0x3u;  // 006C36EE lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 006C36F1 push ecx
        Push(c, c.eax);  // 006C36F2 push eax
        c.ecx = c.esp + 0x34u;  // 006C36F3 lea ecx, [esp+0x34]
        CallAt(c, 0x00015A90, 0x006C36FC);  // 006C36F7 call 0x00015A90
    }
    c.edx = R32(c.esp + 0x2Cu);  // 006C36FC mov edx, [esp+0x2C]
    c.esi = R32(c.esi);  // 006C3700 mov esi, [esi]
    Push(c, 0x18u);  // 006C3702 push 0x18
    c.ebp = c.edx + c.edi * 4;  // 006C3704 lea ebp, [edx+edi*4]
    CallAt(c, R32(0x922928u), 0x006C370D);  // 006C3707 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006C370D add esp, 0x04
    if (c.eax != 0) {  // 006C3712 jz 0x006C373E
        W32(c.eax, 0x80E578u);  // 006C3714 mov dword ptr [eax], 0x80E578
        W32(c.eax + 0x4u, 0x6C1450u);  // 006C371A mov dword ptr [eax+0x04], 0x6C1450
        W32(c.eax + 0x8u, c.esi);  // 006C3721 mov [eax+0x08], esi
        c.ecx = R32(c.ebp);  // 006C3724 mov ecx, [ebp]
        W32(c.eax + 0xCu, c.ecx);  // 006C3727 mov [eax+0x0C], ecx
        c.edx = R32(0x922E84u);  // 006C372A mov edx, [0x00922E84]
        W32(c.eax + 0x10u, c.edx);  // 006C3730 mov [eax+0x10], edx
        c.ecx = R32(0x922EBCu);  // 006C3733 mov ecx, [0x00922EBC]
        W32(c.eax + 0x14u, c.ecx);  // 006C3739 mov [eax+0x14], ecx
        goto loc_006C3740;  // 006C373C jmp 0x006C3740
    }
    c.eax = 0u;  // 006C373E xor eax, eax
loc_006C3740:
    Push(c, 0x0u);  // 006C3740 push 0x00
    Push(c, c.eax);  // 006C3742 push eax
    Push(c, c.esi);  // 006C3743 push esi
    Push(c, 0x0u);  // 006C3744 push 0x00
    Push(c, 0x0u);  // 006C3746 push 0x00
    Push(c, 0x0u);  // 006C3748 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006C3750);  // 006C374A call [0x0092216C]
loc_006C3750:
    c.edx = R32(c.esp + 0x34u);  // 006C3750 mov edx, [esp+0x34]
    c.eax = R32(c.esp + 0x2Cu);  // 006C3754 mov eax, [esp+0x2C]
    c.esp = c.esp + 0x18u;  // 006C3758 add esp, 0x18
    Push(c, c.edx);  // 006C375B push edx
    Push(c, c.eax);  // 006C375C push eax
    CallAt(c, R32(0x922238u), 0x006C3763);  // 006C375D call [0x00922238]
    FstpF(c, c.esp + 0x30u);  // 006C3763 fstp [esp+0x30]
    c.ecx = R32(c.esp + 0x30u);  // 006C3767 mov ecx, [esp+0x30]
    Push(c, c.ecx);  // 006C376B push ecx
    CallAt(c, 0x0011E4F0, 0x006C3771);  // 006C376C call 0x0011E4F0
    c.edx = R32(c.esp + 0x40u);  // 006C3771 mov edx, [esp+0x40]
    c.esp = c.esp + 0xCu;  // 006C3775 add esp, 0x0C
    c.edi = c.edi + 1u;  // 006C3778 inc edi
    c.ebp = 0u;  // 006C3779 xor ebp, ebp
    if (int32_t(c.edi) < int32_t(c.edx)) goto loc_006C3610;  // 006C377D jl 0x006C3610
loc_006C3783:
    W32(c.esp + 0x20u, R32(c.esp + 0x20u) + 1u);  // 006C3783 inc [esp+0x20]
    goto loc_006C35A1;  // 006C3787 jmp 0x006C35A1
loc_006C378C:
    c.edx = R32(0x921F94u);  // 006C378C mov edx, [0x00921F94]
    W8(c.edx + 0xA38u, uint8_t(0x0u));  // 006C3792 mov byte ptr [edx+0xA38], 0x00
    c.eax = R32(0x921F94u);  // 006C3799 mov eax, [0x00921F94]
    if (c.eax != c.ebp) {  // 006C37A0 jz 0x006C37A7
        c.eax = c.eax + 0x4u;  // 006C37A2 add eax, 0x04
        goto loc_006C37A9;  // 006C37A5 jmp 0x006C37A9
    }
    c.eax = 0u;  // 006C37A7 xor eax, eax
loc_006C37A9:
    c.eax = R32(c.eax);  // 006C37A9 mov eax, [eax]
    Push(c, 0xC5C651A4u);  // 006C37AB push 0xC5C651A4
    Push(c, c.eax);  // 006C37B0 push eax
    CallAt(c, R32(0x9221A4u), 0x006C37B7);  // 006C37B1 call [0x009221A4]
    c.eax = R32(c.esp + 0x40u);  // 006C37B7 mov eax, [esp+0x40]
    c.esp = c.esp + 0x8u;  // 006C37BB add esp, 0x08
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x4Cu, uint8_t(0x0u));  // 006C37C0 mov byte ptr [esp+0x4C], 0x00
    if (ua != ub) {  // 006C37C5 jz 0x006C37D0
        Push(c, c.eax);  // 006C37C7 push eax
        CallAt(c, 0x002F5E10, 0x006C37CD);  // 006C37C8 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006C37CD add esp, 0x04
    }
    c.eax = R32(c.esp + 0x2Cu);  // 006C37D0 mov eax, [esp+0x2C]
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x4Cu, 0xFFFFFFFFu);  // 006C37D6 mov dword ptr [esp+0x4C], 0xFFFFFFFF
    if (ua != ub) {  // 006C37DE jz 0x006C37E9
        Push(c, c.eax);  // 006C37E0 push eax
        CallAt(c, 0x002F5E10, 0x006C37E6);  // 006C37E1 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006C37E6 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x44u);  // 006C37E9 mov ecx, [esp+0x44]
    c.edi = Pop(c);  // 006C37ED pop edi
    c.esi = Pop(c);  // 006C37EE pop esi
    c.ebp = Pop(c);  // 006C37EF pop ebp
    W32(c.fs_base, c.ecx);  // 006C37F0 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006C37F7 pop ebx
    c.esp = c.esp + 0x40u;  // 006C37F8 add esp, 0x40
    return Ret(c);  // 006C37FB ret
}

// BroLvl_omaha_beach_Event8aHedgerowSeparation_WaitNotify_6C40B0 (006C40B0): the texts tree, hedgerow_enter, trigger, ***EVENT 8a - HEDGEROWS/SEPARATION***, Go check out that parachute, near_tree, Parachute checked. He's dead Jim., objective_complete_6, targetname, cross_field, ambush, ambush_cover, artillery_generic, old_tree, mortars start!!!, flank_done, hedgerow_mortar; calls ScriptString_FromText, ScriptString_Release, ScrWait_NotifyName, ScrCall_SendGameMessageBoldCStr_GELA, Scr_Wait, ScrCall_SendGameMessageBoldCStr_LIBEATOR, ScrCall_SendGameMessageBoldCStr_KASSPASS, Scr_HashName, Scr_StartThread_ent_str_PROLOGUE, Scr_StartThread_ent_str_str_PROLOGUE; the script interface's 0x9221C4, 0x922568, 0x9221A4, 0x9221CC, 0x922618, 0x9221DC, 0x922540; an SEH frame
void BroLvl_omaha_beach_Event8aHedgerowSeparation_WaitNotify_6C40B0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006C40B0 push 0xFFFFFFFF
    Push(c, 0x35EA64u);  // 006C40B2 push 0x35EA64
    c.eax = R32(c.fs_base);  // 006C40B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006C40BD push eax
    W32(c.fs_base, c.esp);  // 006C40BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 006C40C5 sub esp, 0x14
    Push(c, c.ebx);  // 006C40C8 push ebx
    Push(c, c.ebp);  // 006C40C9 push ebp
    Push(c, c.esi);  // 006C40CA push esi
    Push(c, c.edi);  // 006C40CB push edi
    Push(c, 0x818D84u);  // 006C40CC push 0x818D84
    c.ecx = c.esp + 0x18u;  // 006C40D1 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006C40DA);  // 006C40D5 call 0x0011EB50
    c.ebp = 0u;  // 006C40DA xor ebp, ebp
    Push(c, c.ebp);  // 006C40DC push ebp
    Push(c, c.ebp);  // 006C40DD push ebp
    Push(c, c.ebp);  // 006C40DE push ebp
    c.eax = c.esp + 0x20u;  // 006C40DF lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 006C40E3 push 0xD786B4C
    Push(c, c.eax);  // 006C40E8 push eax
    W32(c.esp + 0x40u, c.ebp);  // 006C40E9 mov [esp+0x40], ebp
    CallAt(c, R32(0x9221C4u), 0x006C40F3);  // 006C40ED call [0x009221C4]
    c.esi = c.esi | 0xFFFFFFFFu;  // 006C40F3 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 006C40F6 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 006C40F9 lea ecx, [esp+0x14]
    c.edi = c.eax;  // 006C40FD mov edi, eax
    W32(c.esp + 0x2Cu, c.esi);  // 006C40FF mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x006C4108);  // 006C4103 call 0x0011D640
    Push(c, c.edi);  // 006C4108 push edi
    CallAt(c, R32(0x922568u), 0x006C410F);  // 006C4109 call [0x00922568]
    c.esp = c.esp + 0x4u;  // 006C410F add esp, 0x04
    Push(c, 0x818D74u);  // 006C4112 push 0x818D74
    c.ecx = c.esp + 0x18u;  // 006C4117 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006C4120);  // 006C411B call 0x0011EB50
    Push(c, c.ebp);  // 006C4120 push ebp
    Push(c, c.ebp);  // 006C4121 push ebp
    Push(c, c.ebp);  // 006C4122 push ebp
    c.ecx = c.esp + 0x20u;  // 006C4123 lea ecx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 006C4127 push 0xD786B4C
    Push(c, c.ecx);  // 006C412C push ecx
    W32(c.esp + 0x40u, 0x1u);  // 006C412D mov dword ptr [esp+0x40], 0x01
    CallAt(c, R32(0x9221C4u), 0x006C413B);  // 006C4135 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006C413B add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 006C413E lea ecx, [esp+0x14]
    c.edi = c.eax;  // 006C4142 mov edi, eax
    W32(c.esp + 0x2Cu, c.esi);  // 006C4144 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x006C414D);  // 006C4148 call 0x0011D640
    Push(c, 0x83AA58u);  // 006C414D push 0x83AA58
    Push(c, c.ecx);  // 006C4152 push ecx
    c.eax = c.esp;  // 006C4153 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 006C4155 mov [esp+0x20], esp
    W32(c.eax, c.edi);  // 006C4159 mov [eax], edi
    CallAt(c, 0x0011E750, 0x006C4160);  // 006C415B call 0x0011E750
    Push(c, 0x818D4Cu);  // 006C4160 push 0x818D4C
    CallAt(c, 0x006025B0, 0x006C416A);  // 006C4165 call 0x006025B0
    Push(c, 0x3F800000u);  // 006C416A push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x006C4174);  // 006C416F call 0x0011E4F0
    Push(c, 0x818D30u);  // 006C4174 push 0x818D30
    CallAt(c, 0x005B45B0, 0x006C417E);  // 006C4179 call 0x005B45B0
    c.esp = c.esp + 0x14u;  // 006C417E add esp, 0x14
    Push(c, 0x818D24u);  // 006C4181 push 0x818D24
    c.ecx = c.esp + 0x18u;  // 006C4186 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006C418F);  // 006C418A call 0x0011EB50
    Push(c, c.ebp);  // 006C418F push ebp
    Push(c, c.ebp);  // 006C4190 push ebp
    Push(c, c.ebp);  // 006C4191 push ebp
    c.edx = c.esp + 0x20u;  // 006C4192 lea edx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 006C4196 push 0xD786B4C
    Push(c, c.edx);  // 006C419B push edx
    W32(c.esp + 0x40u, 0x2u);  // 006C419C mov dword ptr [esp+0x40], 0x02
    CallAt(c, R32(0x9221C4u), 0x006C41AA);  // 006C41A4 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006C41AA add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 006C41AD lea ecx, [esp+0x14]
    c.edi = c.eax;  // 006C41B1 mov edi, eax
    W32(c.esp + 0x2Cu, c.esi);  // 006C41B3 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x006C41BC);  // 006C41B7 call 0x0011D640
    Push(c, 0x83AA58u);  // 006C41BC push 0x83AA58
    Push(c, c.ecx);  // 006C41C1 push ecx
    c.eax = c.esp;  // 006C41C2 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 006C41C4 mov [esp+0x20], esp
    W32(c.eax, c.edi);  // 006C41C8 mov [eax], edi
    CallAt(c, 0x0011E750, 0x006C41CF);  // 006C41CA call 0x0011E750
    Push(c, 0x818D00u);  // 006C41CF push 0x818D00
    CallAt(c, 0x0052CD50, 0x006C41D9);  // 006C41D4 call 0x0052CD50
    c.eax = R32(0x921F94u);  // 006C41D9 mov eax, [0x00921F94]
    c.esp = c.esp + 0xCu;  // 006C41DE add esp, 0x0C
    if (c.eax != c.ebp) {  // 006C41E3 jz 0x006C41EA
        c.edi = c.eax + 0x4u;  // 006C41E5 lea edi, [eax+0x04]
        goto loc_006C41EC;  // 006C41E8 jmp 0x006C41EC
    }
    c.edi = 0u;  // 006C41EA xor edi, edi
loc_006C41EC:
    c.eax = c.esp + 0x18u;  // 006C41EC lea eax, [esp+0x18]
    Push(c, 0x815CA0u);  // 006C41F0 push 0x815CA0
    Push(c, c.eax);  // 006C41F5 push eax
    CallAt(c, 0x0011D890, 0x006C41FB);  // 006C41F6 call 0x0011D890
    c.eax = R32(c.eax);  // 006C41FB mov eax, [eax]
    c.ecx = R32(c.edi);  // 006C41FD mov ecx, [edi]
    Push(c, c.eax);  // 006C41FF push eax
    Push(c, c.ecx);  // 006C4200 push ecx
    CallAt(c, R32(0x9221A4u), 0x006C4207);  // 006C4201 call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 006C4207 add esp, 0x10
    Push(c, 0x82DDA8u);  // 006C420A push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 006C420F lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006C4218);  // 006C4213 call 0x0011EB50
    c.ebx = 0x3u;  // 006C4218 mov ebx, 0x03
    Push(c, 0x818CF4u);  // 006C421D push 0x818CF4
    c.ecx = c.esp + 0x18u;  // 006C4222 lea ecx, [esp+0x18]
    W32(c.esp + 0x30u, c.ebx);  // 006C4226 mov [esp+0x30], ebx
    CallAt(c, 0x0011EB50, 0x006C422F);  // 006C422A call 0x0011EB50
    Push(c, c.ebp);  // 006C422F push ebp
    Push(c, c.ebp);  // 006C4230 push ebp
    c.ecx = c.esp + 0x20u;  // 006C4231 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 006C4235 push ecx
    c.edx = c.esp + 0x20u;  // 006C4236 lea edx, [esp+0x20]
    Push(c, c.edx);  // 006C423A push edx
    W8(c.esp + 0x3Cu, uint8_t(0x4u));  // 006C423B mov byte ptr [esp+0x3C], 0x04
    CallAt(c, R32(0x9221CCu), 0x006C4246);  // 006C4240 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 006C4246 add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x10u, c.eax);  // 006C424B mov [esp+0x10], eax
    if (ua == ub) {  // 006C424F jnz 0x006C4255
        W32(c.esp + 0x10u, c.ebp);  // 006C4251 mov [esp+0x10], ebp
    }
    c.ecx = c.esp + 0x14u;  // 006C4255 lea ecx, [esp+0x14]
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 006C4259 mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x006C4262);  // 006C425D call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 006C4262 lea ecx, [esp+0x18]
    W32(c.esp + 0x2Cu, c.esi);  // 006C4266 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x006C426F);  // 006C426A call 0x0011D640
    c.eax = R32(0x921F94u);  // 006C426F mov eax, [0x00921F94]
    c.eax = R32(c.eax + 0x7F8u);  // 006C4274 mov eax, [eax+0x7F8]
    c.ecx = c.esp + 0x10u;  // 006C427A lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006C427E push ecx
    Push(c, c.eax);  // 006C427F push eax
    CallAt(c, R32(0x922618u), 0x006C4286);  // 006C4280 call [0x00922618]
    c.esp = c.esp + 0x8u;  // 006C4286 add esp, 0x08
    Push(c, 0x818CECu);  // 006C4289 push 0x818CEC
    c.ecx = c.esp + 0x1Cu;  // 006C428E lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006C4297);  // 006C4292 call 0x0011EB50
    Push(c, c.ebp);  // 006C4297 push ebp
    Push(c, c.ebp);  // 006C4298 push ebp
    Push(c, c.ebp);  // 006C4299 push ebp
    c.edx = c.esp + 0x24u;  // 006C429A lea edx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 006C429E push 0xD786B4C
    Push(c, c.edx);  // 006C42A3 push edx
    W32(c.esp + 0x40u, 0x5u);  // 006C42A4 mov dword ptr [esp+0x40], 0x05
    CallAt(c, R32(0x9221C4u), 0x006C42B2);  // 006C42AC call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006C42B2 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 006C42B5 lea ecx, [esp+0x18]
    c.edi = c.eax;  // 006C42B9 mov edi, eax
    W32(c.esp + 0x2Cu, c.esi);  // 006C42BB mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x006C42C4);  // 006C42BF call 0x0011D640
    Push(c, 0x83AA58u);  // 006C42C4 push 0x83AA58
    Push(c, c.ecx);  // 006C42C9 push ecx
    c.eax = c.esp;  // 006C42CA mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 006C42CC mov [esp+0x20], esp
    W32(c.eax, c.edi);  // 006C42D0 mov [eax], edi
    CallAt(c, 0x0011E750, 0x006C42D7);  // 006C42D2 call 0x0011E750
    Push(c, 0x3F000000u);  // 006C42D7 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x006C42E1);  // 006C42DC call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 006C42E1 add esp, 0x0C
    Push(c, 0x82DDA8u);  // 006C42E4 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 006C42E9 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006C42F2);  // 006C42ED call 0x0011EB50
    c.ebx = 0x6u;  // 006C42F2 mov ebx, 0x06
    Push(c, 0x818CDCu);  // 006C42F7 push 0x818CDC
    c.ecx = c.esp + 0x1Cu;  // 006C42FC lea ecx, [esp+0x1C]
    W32(c.esp + 0x30u, c.ebx);  // 006C4300 mov [esp+0x30], ebx
    CallAt(c, 0x0011EB50, 0x006C4309);  // 006C4304 call 0x0011EB50
    Push(c, c.ebp);  // 006C4309 push ebp
    Push(c, c.ebp);  // 006C430A push ebp
    c.eax = c.esp + 0x1Cu;  // 006C430B lea eax, [esp+0x1C]
    Push(c, c.eax);  // 006C430F push eax
    c.ecx = c.esp + 0x24u;  // 006C4310 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 006C4314 push ecx
    W8(c.esp + 0x3Cu, uint8_t(0x7u));  // 006C4315 mov byte ptr [esp+0x3C], 0x07
    CallAt(c, R32(0x9221CCu), 0x006C4320);  // 006C431A call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 006C4320 add esp, 0x10
    if (c.eax == c.esi) c.eax = c.ebp;  // 006C4325 cmovz eax, ebp (flags of 006C4323 cmp eax, esi)
    c.ecx = c.esp + 0x18u;  // 006C4328 lea ecx, [esp+0x18]
    W32(c.esp + 0x10u, c.eax);  // 006C432C mov [esp+0x10], eax
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 006C4330 mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x006C4339);  // 006C4334 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 006C4339 lea ecx, [esp+0x14]
    W32(c.esp + 0x2Cu, c.esi);  // 006C433D mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x006C4346);  // 006C4341 call 0x0011D640
    c.edx = R32(0x921F94u);  // 006C4346 mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x7F8u);  // 006C434C mov eax, [edx+0x7F8]
    c.ecx = c.esp + 0x10u;  // 006C4352 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006C4356 push ecx
    Push(c, c.eax);  // 006C4357 push eax
    CallAt(c, R32(0x922618u), 0x006C435E);  // 006C4358 call [0x00922618]
    c.esp = c.esp + 0x8u;  // 006C435E add esp, 0x08
    Push(c, 0x818D84u);  // 006C4361 push 0x818D84
    c.ecx = c.esp + 0x1Cu;  // 006C4366 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006C436F);  // 006C436A call 0x0011EB50
    Push(c, c.ebp);  // 006C436F push ebp
    W32(c.esp + 0x30u, 0x8u);  // 006C4370 mov dword ptr [esp+0x30], 0x08
    Push(c, c.ebp);  // 006C4378 push ebp
    Push(c, c.ebp);  // 006C4379 push ebp
    c.edx = c.esp + 0x24u;  // 006C437A lea edx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 006C437E push 0xD786B4C
    Push(c, c.edx);  // 006C4383 push edx
    CallAt(c, R32(0x9221C4u), 0x006C438A);  // 006C4384 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006C438A add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 006C438D lea ecx, [esp+0x18]
    c.edi = c.eax;  // 006C4391 mov edi, eax
    W32(c.esp + 0x2Cu, c.esi);  // 006C4393 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x006C439C);  // 006C4397 call 0x0011D640
    Push(c, 0x7F50F0u);  // 006C439C push 0x7F50F0
    c.ecx = c.esp + 0x1Cu;  // 006C43A1 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006C43AA);  // 006C43A5 call 0x0011EB50
    Push(c, c.ebp);  // 006C43AA push ebp
    Push(c, c.ebp);  // 006C43AB push ebp
    Push(c, c.ebp);  // 006C43AC push ebp
    c.eax = c.esp + 0x24u;  // 006C43AD lea eax, [esp+0x24]
    Push(c, c.eax);  // 006C43B1 push eax
    Push(c, c.edi);  // 006C43B2 push edi
    W32(c.esp + 0x40u, 0x9u);  // 006C43B3 mov dword ptr [esp+0x40], 0x09
    CallAt(c, R32(0x9221DCu), 0x006C43C1);  // 006C43BB call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006C43C1 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 006C43C4 lea ecx, [esp+0x18]
    W32(c.esp + 0x2Cu, c.esi);  // 006C43C8 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x006C43D1);  // 006C43CC call 0x0011D640
    c.eax = R32(0x921F94u);  // 006C43D1 mov eax, [0x00921F94]
    if (c.eax != c.ebp) {  // 006C43D8 jz 0x006C43DF
        c.edi = c.eax + 0x4u;  // 006C43DA lea edi, [eax+0x04]
        goto loc_006C43E1;  // 006C43DD jmp 0x006C43E1
    }
    c.edi = 0u;  // 006C43DF xor edi, edi
loc_006C43E1:
    Push(c, 0x818D84u);  // 006C43E1 push 0x818D84
    c.ecx = c.esp + 0x1Cu;  // 006C43E6 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006C43EF);  // 006C43EA call 0x0011EB50
    Push(c, c.eax);  // 006C43EF push eax
    Push(c, c.ecx);  // 006C43F0 push ecx
    c.ecx = R32(c.edi);  // 006C43F1 mov ecx, [edi]
    c.eax = c.esp;  // 006C43F3 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006C43F5 mov [esp+0x1C], esp
    Push(c, 0x694320u);  // 006C43F9 push 0x694320
    Push(c, c.ebp);  // 006C43FE push ebp
    Push(c, c.ebp);  // 006C43FF push ebp
    Push(c, c.ebp);  // 006C4400 push ebp
    Push(c, c.ebp);  // 006C4401 push ebp
    W32(c.esp + 0x48u, 0xAu);  // 006C4402 mov dword ptr [esp+0x48], 0x0A
    W32(c.eax, c.ecx);  // 006C440A mov [eax], ecx
    CallAt(c, 0x0045A7C0, 0x006C4411);  // 006C440C call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 006C4411 add esp, 0x1C
    c.ecx = c.esp + 0x18u;  // 006C4414 lea ecx, [esp+0x18]
    W32(c.esp + 0x2Cu, c.esi);  // 006C4418 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x006C4421);  // 006C441C call 0x0011D640
    Push(c, 0x818CD0u);  // 006C4421 push 0x818CD0
    c.ecx = c.esp + 0x1Cu;  // 006C4426 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006C442F);  // 006C442A call 0x0011EB50
    Push(c, c.ebp);  // 006C442F push ebp
    Push(c, c.ebp);  // 006C4430 push ebp
    Push(c, c.ebp);  // 006C4431 push ebp
    c.edx = c.esp + 0x24u;  // 006C4432 lea edx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 006C4436 push 0xD786B4C
    Push(c, c.edx);  // 006C443B push edx
    W32(c.esp + 0x40u, 0xBu);  // 006C443C mov dword ptr [esp+0x40], 0x0B
    CallAt(c, R32(0x9221C4u), 0x006C444A);  // 006C4444 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006C444A add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 006C444D lea ecx, [esp+0x18]
    c.edi = c.eax;  // 006C4451 mov edi, eax
    W32(c.esp + 0x2Cu, c.esi);  // 006C4453 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x006C445C);  // 006C4457 call 0x0011D640
    Push(c, c.edi);  // 006C445C push edi
    CallAt(c, R32(0x922540u), 0x006C4463);  // 006C445D call [0x00922540]
    Push(c, 0x818CBCu);  // 006C4463 push 0x818CBC
    CallAt(c, 0x005B45B0, 0x006C446D);  // 006C4468 call 0x005B45B0
    c.eax = R32(0x921F94u);  // 006C446D mov eax, [0x00921F94]
    c.esp = c.esp + 0x8u;  // 006C4472 add esp, 0x08
    if (c.eax != c.ebp) {  // 006C4477 jz 0x006C447C
        c.ebp = c.eax + 0x4u;  // 006C4479 lea ebp, [eax+0x04]
    }
    Push(c, 0x81702Cu);  // 006C447C push 0x81702C
    c.ecx = c.esp + 0x24u;  // 006C4481 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x006C448A);  // 006C4485 call 0x0011EB50
    c.edi = c.eax;  // 006C448A mov edi, eax
    c.ebx = 0xCu;  // 006C448C mov ebx, 0x0C
    Push(c, 0x818CACu);  // 006C4491 push 0x818CAC
    c.ecx = c.esp + 0x20u;  // 006C4496 lea ecx, [esp+0x20]
    W32(c.esp + 0x30u, c.ebx);  // 006C449A mov [esp+0x30], ebx
    CallAt(c, 0x0011EB50, 0x006C44A3);  // 006C449E call 0x0011EB50
    Push(c, c.edi);  // 006C44A3 push edi
    Push(c, c.eax);  // 006C44A4 push eax
    Push(c, c.ecx);  // 006C44A5 push ecx
    c.ecx = R32(c.ebp);  // 006C44A6 mov ecx, [ebp]
    c.eax = c.esp;  // 006C44A9 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 006C44AB mov [esp+0x24], esp
    Push(c, 0x6C3E70u);  // 006C44AF push 0x6C3E70
    Push(c, 0x0u);  // 006C44B4 push 0x00
    Push(c, 0x0u);  // 006C44B6 push 0x00
    Push(c, 0x0u);  // 006C44B8 push 0x00
    Push(c, 0x0u);  // 006C44BA push 0x00
    W8(c.esp + 0x4Cu, uint8_t(0xDu));  // 006C44BC mov byte ptr [esp+0x4C], 0x0D
    W32(c.eax, c.ecx);  // 006C44C1 mov [eax], ecx
    CallAt(c, 0x0045AFF0, 0x006C44C8);  // 006C44C3 call 0x0045AFF0
    c.esp = c.esp + 0x20u;  // 006C44C8 add esp, 0x20
    c.ecx = c.esp + 0x1Cu;  // 006C44CB lea ecx, [esp+0x1C]
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 006C44CF mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x006C44D8);  // 006C44D3 call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 006C44D8 lea ecx, [esp+0x20]
    W32(c.esp + 0x2Cu, c.esi);  // 006C44DC mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x006C44E5);  // 006C44E0 call 0x0011D640
    c.ecx = R32(c.esp + 0x24u);  // 006C44E5 mov ecx, [esp+0x24]
    c.edi = Pop(c);  // 006C44E9 pop edi
    c.esi = Pop(c);  // 006C44EA pop esi
    c.ebp = Pop(c);  // 006C44EB pop ebp
    W32(c.fs_base, c.ecx);  // 006C44EC mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006C44F3 pop ebx
    c.esp = c.esp + 0x20u;  // 006C44F4 add esp, 0x20
    return Ret(c);  // 006C44F7 ret
}

// BroLvl_omaha_beach_BeachMortars_WaitNotify_6C4500 (006C4500): the texts artillery_dirt, beach_mortar, lci_sinking, stop_mortars, beach, artillery_water, water_mortar, water; calls HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, StringMap_Index_PROLOGUE_461120, ScriptString_SetText, ScriptString_FromText, Scr_GetArgStrings, ScriptString_Release, ScrWait_NotifyName, Scr_HashName, Scr_StartThread_ent_vec_f_str_GELA, Scr_StartThread_ent_arrent_str_i_f_f_b_OMAHEACH, Scr_Free; an SEH frame
void BroLvl_omaha_beach_BeachMortars_WaitNotify_6C4500(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006C4500 push 0xFFFFFFFF
    Push(c, 0x35EA9Eu);  // 006C4502 push 0x35EA9E
    c.eax = R32(c.fs_base);  // 006C4507 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006C450D push eax
    W32(c.fs_base, c.esp);  // 006C450E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x3Cu;  // 006C4515 sub esp, 0x3C
    Push(c, c.ebx);  // 006C4518 push ebx
    Push(c, c.esi);  // 006C4519 push esi
    c.esi = R32(0x921F94u);  // 006C451A mov esi, [0x00921F94]
    Push(c, c.edi);  // 006C4520 push edi
    c.eax = c.esp + 0xCu;  // 006C4521 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 006C4525 push eax
    c.ecx = c.esp + 0x14u;  // 006C4526 lea ecx, [esp+0x14]
    c.esi = c.esi + 0x8DCu;  // 006C452A add esi, 0x8DC
    Push(c, c.ecx);  // 006C4530 push ecx
    c.edi = 0x6130808u;  // 006C4531 mov edi, 0x6130808
    c.ecx = c.esi;  // 006C4536 mov ecx, esi
    W32(c.esp + 0x14u, c.edi);  // 006C4538 mov [esp+0x14], edi
    CallAt(c, 0x0045E6D0, 0x006C4541);  // 006C453C call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 006C4541 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x10u);  // 006C4544 mov eax, [esp+0x10]
    if (c.eax == c.ecx) {  // 006C454A jnz 0x006C456D
        c.edx = R32(0x922EC0u);  // 006C454C mov edx, [0x00922EC0]
        c.eax = c.esp + 0x28u;  // 006C4552 lea eax, [esp+0x28]
        Push(c, c.eax);  // 006C4556 push eax
        c.ecx = c.esp + 0x18u;  // 006C4557 lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 006C455B push ecx
        c.ecx = c.esi;  // 006C455C mov ecx, esi
        W32(c.esp + 0x30u, c.edi);  // 006C455E mov [esp+0x30], edi
        W32(c.esp + 0x34u, c.edx);  // 006C4562 mov [esp+0x34], edx
        CallAt(c, 0x004608A0, 0x006C456B);  // 006C4566 call 0x004608A0
        c.eax = R32(c.eax);  // 006C456B mov eax, [eax]
    }
    W32(c.eax + 0xCu, 0x5u);  // 006C456D mov dword ptr [eax+0x0C], 0x05
    c.esi = R32(0x921F94u);  // 006C4574 mov esi, [0x00921F94]
    c.edx = c.esp + 0x10u;  // 006C457A lea edx, [esp+0x10]
    Push(c, c.edx);  // 006C457E push edx
    c.eax = c.esp + 0x10u;  // 006C457F lea eax, [esp+0x10]
    c.esi = c.esi + 0x938u;  // 006C4583 add esi, 0x938
    Push(c, c.eax);  // 006C4589 push eax
    c.ecx = c.esi;  // 006C458A mov ecx, esi
    W32(c.esp + 0x18u, c.edi);  // 006C458C mov [esp+0x18], edi
    CallAt(c, 0x0045E6D0, 0x006C4595);  // 006C4590 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 006C4595 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0xCu);  // 006C4598 mov eax, [esp+0x0C]
    if (c.eax == c.ecx) {  // 006C459E jnz 0x006C45C1
        c.ecx = R32(0x922EC0u);  // 006C45A0 mov ecx, [0x00922EC0]
        c.edx = c.esp + 0x28u;  // 006C45A6 lea edx, [esp+0x28]
        Push(c, c.edx);  // 006C45AA push edx
        c.eax = c.esp + 0x18u;  // 006C45AB lea eax, [esp+0x18]
        W32(c.esp + 0x30u, c.ecx);  // 006C45AF mov [esp+0x30], ecx
        Push(c, c.eax);  // 006C45B3 push eax
        c.ecx = c.esi;  // 006C45B4 mov ecx, esi
        W32(c.esp + 0x30u, c.edi);  // 006C45B6 mov [esp+0x30], edi
        CallAt(c, 0x004608A0, 0x006C45BF);  // 006C45BA call 0x004608A0
        c.eax = R32(c.eax);  // 006C45BF mov eax, [eax]
    }
    W32(c.eax + 0xCu, 0x8u);  // 006C45C1 mov dword ptr [eax+0x0C], 0x08
    c.esi = R32(0x921F94u);  // 006C45C8 mov esi, [0x00921F94]
    c.ecx = c.esp + 0x10u;  // 006C45CE lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006C45D2 push ecx
    c.edx = c.esp + 0x10u;  // 006C45D3 lea edx, [esp+0x10]
    c.esi = c.esi + 0x858u;  // 006C45D7 add esi, 0x858
    Push(c, c.edx);  // 006C45DD push edx
    c.ecx = c.esi;  // 006C45DE mov ecx, esi
    W32(c.esp + 0x18u, c.edi);  // 006C45E0 mov [esp+0x18], edi
    CallAt(c, 0x0045E6D0, 0x006C45E9);  // 006C45E4 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 006C45E9 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0xCu);  // 006C45EC mov eax, [esp+0x0C]
    if (c.eax == c.ecx) {  // 006C45F2 jnz 0x006C4614
        c.eax = R32(0x922EC0u);  // 006C45F4 mov eax, [0x00922EC0]
        c.ecx = c.esp + 0x28u;  // 006C45F9 lea ecx, [esp+0x28]
        Push(c, c.ecx);  // 006C45FD push ecx
        c.edx = c.esp + 0x18u;  // 006C45FE lea edx, [esp+0x18]
        Push(c, c.edx);  // 006C4602 push edx
        c.ecx = c.esi;  // 006C4603 mov ecx, esi
        W32(c.esp + 0x30u, c.edi);  // 006C4605 mov [esp+0x30], edi
        W32(c.esp + 0x34u, c.eax);  // 006C4609 mov [esp+0x34], eax
        CallAt(c, 0x004608A0, 0x006C4612);  // 006C460D call 0x004608A0
        c.eax = R32(c.eax);  // 006C4612 mov eax, [eax]
    }
    c.ebx = 0u;  // 006C4614 xor ebx, ebx
    W32(c.eax + 0xCu, c.ebx);  // 006C4616 mov [eax+0x0C], ebx
    c.ecx = R32(0x921F94u);  // 006C4619 mov ecx, [0x00921F94]
    Push(c, 0x7F7C7Cu);  // 006C461F push 0x7F7C7C
    c.eax = c.esp + 0x14u;  // 006C4624 lea eax, [esp+0x14]
    Push(c, c.eax);  // 006C4628 push eax
    c.ecx = c.ecx + 0x984u;  // 006C4629 add ecx, 0x984
    W32(c.esp + 0x18u, c.edi);  // 006C462F mov [esp+0x18], edi
    CallAt(c, 0x00461120, 0x006C4638);  // 006C4633 call 0x00461120
    c.ecx = c.eax;  // 006C4638 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x006C463F);  // 006C463A call 0x0011DD20
    W32(c.esp + 0x3Cu, c.ebx);  // 006C463F mov [esp+0x3C], ebx
    W32(c.esp + 0x40u, c.ebx);  // 006C4643 mov [esp+0x40], ebx
    W32(c.esp + 0x44u, c.ebx);  // 006C4647 mov [esp+0x44], ebx
    Push(c, 0x818D9Cu);  // 006C464B push 0x818D9C
    c.ecx = c.esp + 0x10u;  // 006C4650 lea ecx, [esp+0x10]
    W32(c.esp + 0x54u, c.ebx);  // 006C4654 mov [esp+0x54], ebx
    CallAt(c, 0x0011EB50, 0x006C465D);  // 006C4658 call 0x0011EB50
    Push(c, c.ebx);  // 006C465D push ebx
    c.ecx = c.esp + 0x40u;  // 006C465E lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 006C4662 push ecx
    c.eax = 0xD786B4Cu;  // 006C4663 mov eax, 0xD786B4C
    Push(c, c.eax);  // 006C4668 push eax
    c.edx = c.esp + 0x18u;  // 006C4669 lea edx, [esp+0x18]
    Push(c, c.edx);  // 006C466D push edx
    W8(c.esp + 0x60u, uint8_t(0x1u));  // 006C466E mov byte ptr [esp+0x60], 0x01
    CallAt(c, 0x0011F5D0, 0x006C4678);  // 006C4673 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006C4678 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 006C467B lea ecx, [esp+0x0C]
    W8(c.esp + 0x50u, uint8_t((c.ebx & 0xFF)));  // 006C467F mov byte ptr [esp+0x50], bl
    CallAt(c, 0x0011D640, 0x006C4688);  // 006C4683 call 0x0011D640
    c.eax = R32(0x921F94u);  // 006C4688 mov eax, [0x00921F94]
    if (c.eax != c.ebx) {  // 006C468F jz 0x006C4696
        c.ecx = c.eax + 0x4u;  // 006C4691 lea ecx, [eax+0x04]
        goto loc_006C4698;  // 006C4694 jmp 0x006C4698
    }
    c.ecx = 0u;  // 006C4696 xor ecx, ecx
loc_006C4698:
    Push(c, 0x815FB0u);  // 006C4698 push 0x815FB0
    Push(c, c.ecx);  // 006C469D push ecx
    c.ecx = R32(c.ecx);  // 006C469E mov ecx, [ecx]
    c.eax = c.esp;  // 006C46A0 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 006C46A2 mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 006C46A6 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x006C46AD);  // 006C46A8 call 0x0011E750
    c.eax = R32(0x921F94u);  // 006C46AD mov eax, [0x00921F94]
    c.esp = c.esp + 0x8u;  // 006C46B2 add esp, 0x08
    if (c.eax != c.ebx) {  // 006C46B7 jz 0x006C46BE
        c.edi = c.eax + 0x4u;  // 006C46B9 lea edi, [eax+0x04]
        goto loc_006C46C0;  // 006C46BC jmp 0x006C46C0
    }
    c.edi = 0u;  // 006C46BE xor edi, edi
loc_006C46C0:
    Push(c, 0x8175E0u);  // 006C46C0 push 0x8175E0
    c.ecx = c.esp + 0x14u;  // 006C46C5 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006C46CE);  // 006C46C9 call 0x0011EB50
    c.esi = c.eax;  // 006C46CE mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 006C46D0 lea edx, [esp+0x1C]
    Push(c, 0x818CA4u);  // 006C46D4 push 0x818CA4
    Push(c, c.edx);  // 006C46D9 push edx
    W8(c.esp + 0x58u, uint8_t(0x2u));  // 006C46DA mov byte ptr [esp+0x58], 0x02
    CallAt(c, 0x0011D890, 0x006C46E4);  // 006C46DF call 0x0011D890
    c.esp = c.esp + 0x8u;  // 006C46E4 add esp, 0x08
    Push(c, c.eax);  // 006C46E7 push eax
    Push(c, c.esi);  // 006C46E8 push esi
    c.eax = c.esp + 0x44u;  // 006C46E9 lea eax, [esp+0x44]
    Push(c, c.eax);  // 006C46ED push eax
    Push(c, c.ecx);  // 006C46EE push ecx
    c.ecx = R32(c.edi);  // 006C46EF mov ecx, [edi]
    c.eax = c.esp;  // 006C46F1 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 006C46F3 mov [esp+0x24], esp
    Push(c, 0x6C15B0u);  // 006C46F7 push 0x6C15B0
    Push(c, c.ebx);  // 006C46FC push ebx
    Push(c, c.ebx);  // 006C46FD push ebx
    Push(c, c.ebx);  // 006C46FE push ebx
    Push(c, c.ebx);  // 006C46FF push ebx
    W32(c.eax, c.ecx);  // 006C4700 mov [eax], ecx
    CallAt(c, 0x00602B40, 0x006C4707);  // 006C4702 call 0x00602B40
    c.esp = c.esp + 0x24u;  // 006C4707 add esp, 0x24
    c.ecx = c.esp + 0x10u;  // 006C470A lea ecx, [esp+0x10]
    W8(c.esp + 0x50u, uint8_t((c.ebx & 0xFF)));  // 006C470E mov byte ptr [esp+0x50], bl
    CallAt(c, 0x0011D640, 0x006C4717);  // 006C4712 call 0x0011D640
    c.esi = R32(0x921F94u);  // 006C4717 mov esi, [0x00921F94]
    c.edx = c.esp + 0x10u;  // 006C471D lea edx, [esp+0x10]
    Push(c, c.edx);  // 006C4721 push edx
    c.eax = c.esp + 0x10u;  // 006C4722 lea eax, [esp+0x10]
    c.esi = c.esi + 0x8DCu;  // 006C4726 add esi, 0x8DC
    c.edi = 0x7415CD2u;  // 006C472C mov edi, 0x7415CD2
    Push(c, c.eax);  // 006C4731 push eax
    c.ecx = c.esi;  // 006C4732 mov ecx, esi
    W32(c.esp + 0x18u, c.edi);  // 006C4734 mov [esp+0x18], edi
    CallAt(c, 0x0045E6D0, 0x006C473D);  // 006C4738 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 006C473D mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0xCu);  // 006C4740 mov eax, [esp+0x0C]
    if (c.eax == c.ecx) {  // 006C4746 jnz 0x006C4769
        c.ecx = R32(0x922EC0u);  // 006C4748 mov ecx, [0x00922EC0]
        c.edx = c.esp + 0x28u;  // 006C474E lea edx, [esp+0x28]
        Push(c, c.edx);  // 006C4752 push edx
        c.eax = c.esp + 0x24u;  // 006C4753 lea eax, [esp+0x24]
        W32(c.esp + 0x30u, c.ecx);  // 006C4757 mov [esp+0x30], ecx
        Push(c, c.eax);  // 006C475B push eax
        c.ecx = c.esi;  // 006C475C mov ecx, esi
        W32(c.esp + 0x30u, c.edi);  // 006C475E mov [esp+0x30], edi
        CallAt(c, 0x004608A0, 0x006C4767);  // 006C4762 call 0x004608A0
        c.eax = R32(c.eax);  // 006C4767 mov eax, [eax]
    }
    W32(c.eax + 0xCu, 0x5u);  // 006C4769 mov dword ptr [eax+0x0C], 0x05
    c.esi = R32(0x921F94u);  // 006C4770 mov esi, [0x00921F94]
    c.ecx = c.esp + 0x10u;  // 006C4776 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006C477A push ecx
    c.edx = c.esp + 0x10u;  // 006C477B lea edx, [esp+0x10]
    c.esi = c.esi + 0x938u;  // 006C477F add esi, 0x938
    Push(c, c.edx);  // 006C4785 push edx
    c.ecx = c.esi;  // 006C4786 mov ecx, esi
    W32(c.esp + 0x18u, c.edi);  // 006C4788 mov [esp+0x18], edi
    CallAt(c, 0x0045E6D0, 0x006C4791);  // 006C478C call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 006C4791 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0xCu);  // 006C4794 mov eax, [esp+0x0C]
    if (c.eax == c.ecx) {  // 006C479A jnz 0x006C47BC
        c.eax = R32(0x922EC0u);  // 006C479C mov eax, [0x00922EC0]
        c.ecx = c.esp + 0x28u;  // 006C47A1 lea ecx, [esp+0x28]
        Push(c, c.ecx);  // 006C47A5 push ecx
        c.edx = c.esp + 0x24u;  // 006C47A6 lea edx, [esp+0x24]
        Push(c, c.edx);  // 006C47AA push edx
        c.ecx = c.esi;  // 006C47AB mov ecx, esi
        W32(c.esp + 0x30u, c.edi);  // 006C47AD mov [esp+0x30], edi
        W32(c.esp + 0x34u, c.eax);  // 006C47B1 mov [esp+0x34], eax
        CallAt(c, 0x004608A0, 0x006C47BA);  // 006C47B5 call 0x004608A0
        c.eax = R32(c.eax);  // 006C47BA mov eax, [eax]
    }
    W32(c.eax + 0xCu, 0x8u);  // 006C47BC mov dword ptr [eax+0x0C], 0x08
    c.ecx = R32(0x921F94u);  // 006C47C3 mov ecx, [0x00921F94]
    Push(c, 0x7F7ABCu);  // 006C47C9 push 0x7F7ABC
    c.eax = c.esp + 0x14u;  // 006C47CE lea eax, [esp+0x14]
    Push(c, c.eax);  // 006C47D2 push eax
    c.ecx = c.ecx + 0x984u;  // 006C47D3 add ecx, 0x984
    W32(c.esp + 0x18u, c.edi);  // 006C47D9 mov [esp+0x18], edi
    CallAt(c, 0x00461120, 0x006C47E2);  // 006C47DD call 0x00461120
    c.ecx = c.eax;  // 006C47E2 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x006C47E9);  // 006C47E4 call 0x0011DD20
    W32(c.esp + 0x30u, c.ebx);  // 006C47E9 mov [esp+0x30], ebx
    W32(c.esp + 0x34u, c.ebx);  // 006C47ED mov [esp+0x34], ebx
    W32(c.esp + 0x38u, c.ebx);  // 006C47F1 mov [esp+0x38], ebx
    Push(c, 0x818D8Cu);  // 006C47F5 push 0x818D8C
    c.ecx = c.esp + 0x10u;  // 006C47FA lea ecx, [esp+0x10]
    W8(c.esp + 0x54u, uint8_t(0x3u));  // 006C47FE mov byte ptr [esp+0x54], 0x03
    CallAt(c, 0x0011EB50, 0x006C4808);  // 006C4803 call 0x0011EB50
    Push(c, c.ebx);  // 006C4808 push ebx
    c.ecx = c.esp + 0x34u;  // 006C4809 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 006C480D push ecx
    c.eax = 0xD786B4Cu;  // 006C480E mov eax, 0xD786B4C
    Push(c, c.eax);  // 006C4813 push eax
    c.edx = c.esp + 0x18u;  // 006C4814 lea edx, [esp+0x18]
    Push(c, c.edx);  // 006C4818 push edx
    W8(c.esp + 0x60u, uint8_t(0x4u));  // 006C4819 mov byte ptr [esp+0x60], 0x04
    CallAt(c, 0x0011F5D0, 0x006C4823);  // 006C481E call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006C4823 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 006C4826 lea ecx, [esp+0x0C]
    W8(c.esp + 0x50u, uint8_t(0x3u));  // 006C482A mov byte ptr [esp+0x50], 0x03
    CallAt(c, 0x0011D640, 0x006C4834);  // 006C482F call 0x0011D640
    c.eax = R32(0x921F94u);  // 006C4834 mov eax, [0x00921F94]
    if (c.eax != c.ebx) {  // 006C483B jz 0x006C4842
        c.edi = c.eax + 0x4u;  // 006C483D lea edi, [eax+0x04]
        goto loc_006C4844;  // 006C4840 jmp 0x006C4844
    }
    c.edi = 0u;  // 006C4842 xor edi, edi
loc_006C4844:
    Push(c, 0x8175E0u);  // 006C4844 push 0x8175E0
    c.ecx = c.esp + 0x20u;  // 006C4849 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x006C4852);  // 006C484D call 0x0011EB50
    c.esi = c.eax;  // 006C4852 mov esi, eax
    LoadSS(c, 0, R32(0x80E5ECu));  // 006C4854 movss xmm0, dword ptr [0x0080E5EC]
    c.eax = c.esp + 0x10u;  // 006C485C lea eax, [esp+0x10]
    Push(c, c.eax);  // 006C4860 push eax
    c.ecx = c.esp + 0x24u;  // 006C4861 lea ecx, [esp+0x24]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 006C4865 movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(0x7F7BF8u));  // 006C486B movss xmm0, dword ptr [0x007F7BF8]
    Push(c, 0x833FB8u);  // 006C4873 push 0x833FB8
    Push(c, c.ecx);  // 006C4878 push ecx
    W8(c.esp + 0x5Cu, uint8_t(0x5u));  // 006C4879 mov byte ptr [esp+0x5C], 0x05
    W32(c.esp + 0x1Cu, c.ebx);  // 006C487E mov [esp+0x1C], ebx
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 006C4882 movss [esp+0x20], xmm0
    CallAt(c, 0x0011D890, 0x006C488D);  // 006C4888 call 0x0011D890
    c.esp = c.esp + 0x8u;  // 006C488D add esp, 0x08
    Push(c, c.eax);  // 006C4890 push eax
    Push(c, c.esi);  // 006C4891 push esi
    c.edx = c.esp + 0x18u;  // 006C4892 lea edx, [esp+0x18]
    Push(c, c.edx);  // 006C4896 push edx
    c.edx = R32(c.edi);  // 006C4897 mov edx, [edi]
    c.eax = c.esp + 0x24u;  // 006C4899 lea eax, [esp+0x24]
    Push(c, c.eax);  // 006C489D push eax
    c.ecx = c.esp + 0x44u;  // 006C489E lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 006C48A2 push ecx
    Push(c, c.ecx);  // 006C48A3 push ecx
    c.eax = c.esp;  // 006C48A4 mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 006C48A6 mov [esp+0x44], esp
    Push(c, 0x6C3800u);  // 006C48AA push 0x6C3800
    Push(c, c.ebx);  // 006C48AF push ebx
    Push(c, c.ebx);  // 006C48B0 push ebx
    Push(c, c.ebx);  // 006C48B1 push ebx
    Push(c, c.ebx);  // 006C48B2 push ebx
    W32(c.eax, c.edx);  // 006C48B3 mov [eax], edx
    CallAt(c, 0x006D19F0, 0x006C48BA);  // 006C48B5 call 0x006D19F0
    c.esp = c.esp + 0x30u;  // 006C48BA add esp, 0x30
    c.ecx = c.esp + 0x1Cu;  // 006C48BD lea ecx, [esp+0x1C]
    W8(c.esp + 0x50u, uint8_t(0x3u));  // 006C48C1 mov byte ptr [esp+0x50], 0x03
    CallAt(c, 0x0011D640, 0x006C48CB);  // 006C48C6 call 0x0011D640
    c.eax = R32(c.esp + 0x30u);  // 006C48CB mov eax, [esp+0x30]
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x50u, uint8_t((c.ebx & 0xFF)));  // 006C48D1 mov byte ptr [esp+0x50], bl
    if (ua != ub) {  // 006C48D5 jz 0x006C48E0
        Push(c, c.eax);  // 006C48D7 push eax
        CallAt(c, 0x002F5E10, 0x006C48DD);  // 006C48D8 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006C48DD add esp, 0x04
    }
    c.eax = R32(c.esp + 0x3Cu);  // 006C48E0 mov eax, [esp+0x3C]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x50u, 0xFFFFFFFFu);  // 006C48E6 mov dword ptr [esp+0x50], 0xFFFFFFFF
    if (ua != ub) {  // 006C48EE jz 0x006C48F9
        Push(c, c.eax);  // 006C48F0 push eax
        CallAt(c, 0x002F5E10, 0x006C48F6);  // 006C48F1 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006C48F6 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x48u);  // 006C48F9 mov ecx, [esp+0x48]
    c.edi = Pop(c);  // 006C48FD pop edi
    c.esi = Pop(c);  // 006C48FE pop esi
    W32(c.fs_base, c.ecx);  // 006C48FF mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006C4906 pop ebx
    c.esp = c.esp + 0x48u;  // 006C4907 add esp, 0x48
    return Ret(c);  // 006C490A ret
}

// BroLvl_omaha_beach_Nest1_WaitTillLoop_6C4910 (006C4910): the texts nest_1, nest_1_extra, trigger_nest_1_wave_2; calls ScriptString_FromText, Scr_GetArgStrings, ScriptString_Release, DynArray_Resize, Scr_WaitTill, Scr_Wait, Scr_Free; the script interface's 0x922928, 0x92216C, 0x9221C4, 0x922230; a loop; an SEH frame
void BroLvl_omaha_beach_Nest1_WaitTillLoop_6C4910(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006C4910 push 0xFFFFFFFF
    Push(c, 0x35EAD0u);  // 006C4912 push 0x35EAD0
    c.eax = R32(c.fs_base);  // 006C4917 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006C491D push eax
    W32(c.fs_base, c.esp);  // 006C491E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 006C4925 sub esp, 0x1C
    Push(c, c.ebx);  // 006C4928 push ebx
    Push(c, c.ebp);  // 006C4929 push ebp
    c.ebx = 0u;  // 006C492A xor ebx, ebx
    Push(c, c.esi);  // 006C492C push esi
    Push(c, c.edi);  // 006C492D push edi
    W32(c.esp + 0x20u, c.ebx);  // 006C492E mov [esp+0x20], ebx
    W32(c.esp + 0x24u, c.ebx);  // 006C4932 mov [esp+0x24], ebx
    W32(c.esp + 0x28u, c.ebx);  // 006C4936 mov [esp+0x28], ebx
    W32(c.esp + 0x34u, c.ebx);  // 006C493A mov [esp+0x34], ebx
    W32(c.esp + 0x14u, c.ebx);  // 006C493E mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.ebx);  // 006C4942 mov [esp+0x18], ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 006C4946 mov [esp+0x1C], ebx
    Push(c, 0x818450u);  // 006C494A push 0x818450
    c.ecx = c.esp + 0x14u;  // 006C494F lea ecx, [esp+0x14]
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 006C4953 mov byte ptr [esp+0x38], 0x01
    CallAt(c, 0x0011EB50, 0x006C495D);  // 006C4958 call 0x0011EB50
    Push(c, c.ebx);  // 006C495D push ebx
    c.ecx = c.esp + 0x24u;  // 006C495E lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 006C4962 push ecx
    c.eax = 0x2D36ED4Eu;  // 006C4963 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 006C4968 push eax
    c.edx = c.esp + 0x1Cu;  // 006C4969 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006C496D push edx
    W8(c.esp + 0x44u, uint8_t(0x2u));  // 006C496E mov byte ptr [esp+0x44], 0x02
    CallAt(c, 0x0011F5D0, 0x006C4978);  // 006C4973 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006C4978 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 006C497B lea ecx, [esp+0x10]
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 006C497F mov byte ptr [esp+0x34], 0x01
    CallAt(c, 0x0011D640, 0x006C4989);  // 006C4984 call 0x0011D640
    c.ecx = R32(0x921F94u);  // 006C4989 mov ecx, [0x00921F94]
    c.eax = R32(c.esp + 0x28u);  // 006C498F mov eax, [esp+0x28]
    W32(c.ecx + 0x960u, c.eax);  // 006C4993 mov [ecx+0x960], eax
    Push(c, 0x818440u);  // 006C4999 push 0x818440
    c.ecx = c.esp + 0x14u;  // 006C499E lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006C49A7);  // 006C49A2 call 0x0011EB50
    Push(c, c.ebx);  // 006C49A7 push ebx
    c.edx = c.esp + 0x18u;  // 006C49A8 lea edx, [esp+0x18]
    Push(c, c.edx);  // 006C49AC push edx
    c.eax = 0x2D36ED4Eu;  // 006C49AD mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 006C49B2 push eax
    c.eax = c.esp + 0x1Cu;  // 006C49B3 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 006C49B7 push eax
    W8(c.esp + 0x44u, uint8_t(0x3u));  // 006C49B8 mov byte ptr [esp+0x44], 0x03
    CallAt(c, 0x0011F5D0, 0x006C49C2);  // 006C49BD call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006C49C2 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 006C49C5 lea ecx, [esp+0x10]
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 006C49C9 mov byte ptr [esp+0x34], 0x01
    CallAt(c, 0x0011D640, 0x006C49D3);  // 006C49CE call 0x0011D640
    c.ecx = R32(c.esp + 0x1Cu);  // 006C49D3 mov ecx, [esp+0x1C]
    c.edx = R32(0x921F94u);  // 006C49D7 mov edx, [0x00921F94]
    c.ebp = R32(c.esp + 0x3Cu);  // 006C49DD mov ebp, [esp+0x3C]
    W32(c.edx + 0x964u, c.ecx);  // 006C49E1 mov [edx+0x964], ecx
    c.eax = R32(c.esp + 0x28u);  // 006C49E7 mov eax, [esp+0x28]
    c.ecx = 0u;  // 006C49EB xor ecx, ecx
    c.esi = 0u;  // 006C49ED xor esi, esi
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 006C49F1 setnle cl
    if (c.ecx == c.ebx) goto loc_006C4A64;  // 006C49F6 jz 0x006C4A64
loc_006C49F8:
    if (c.esi < c.eax) {  // 006C49FA jnb 0x006C4A05
        c.eax = R32(c.esp + 0x20u);  // 006C49FC mov eax, [esp+0x20]
        c.edi = c.eax + c.esi * 4;  // 006C4A00 lea edi, [eax+esi*4]
        goto loc_006C4A1D;  // 006C4A03 jmp 0x006C4A1D
    }
    c.eax = c.esi + 0x1u;  // 006C4A05 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 006C4A08 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 006C4A0B push ecx
    Push(c, c.eax);  // 006C4A0C push eax
    c.ecx = c.esp + 0x28u;  // 006C4A0D lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x006C4A16);  // 006C4A11 call 0x00015A90
    c.edx = R32(c.esp + 0x20u);  // 006C4A16 mov edx, [esp+0x20]
    c.edi = c.edx + c.esi * 4;  // 006C4A1A lea edi, [edx+esi*4]
loc_006C4A1D:
    Push(c, 0x10u);  // 006C4A1D push 0x10
    CallAt(c, R32(0x922928u), 0x006C4A25);  // 006C4A1F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006C4A25 add esp, 0x04
    if (c.eax != c.ebx) {  // 006C4A2A jz 0x006C4A43
        W32(c.eax, 0x7F4A28u);  // 006C4A2C mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x6C32B0u);  // 006C4A32 mov dword ptr [eax+0x04], 0x6C32B0
        W32(c.eax + 0x8u, c.ebp);  // 006C4A39 mov [eax+0x08], ebp
        c.ecx = R32(c.edi);  // 006C4A3C mov ecx, [edi]
        W32(c.eax + 0xCu, c.ecx);  // 006C4A3E mov [eax+0x0C], ecx
        goto loc_006C4A45;  // 006C4A41 jmp 0x006C4A45
    }
    c.eax = 0u;  // 006C4A43 xor eax, eax
loc_006C4A45:
    Push(c, c.ebx);  // 006C4A45 push ebx
    Push(c, c.eax);  // 006C4A46 push eax
    Push(c, c.ebp);  // 006C4A47 push ebp
    Push(c, c.ebx);  // 006C4A48 push ebx
    Push(c, c.ebx);  // 006C4A49 push ebx
    Push(c, c.ebx);  // 006C4A4A push ebx
    CallAt(c, R32(0x92216Cu), 0x006C4A51);  // 006C4A4B call [0x0092216C]
    c.eax = R32(c.esp + 0x40u);  // 006C4A51 mov eax, [esp+0x40]
    c.esp = c.esp + 0x18u;  // 006C4A55 add esp, 0x18
    c.esi = c.esi + 1u;  // 006C4A58 inc esi
    c.ecx = 0u;  // 006C4A59 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 006C4A5D setl cl
    if (c.ecx != c.ebx) goto loc_006C49F8;  // 006C4A62 jnz 0x006C49F8
loc_006C4A64:
    Push(c, 0x818C8Cu);  // 006C4A64 push 0x818C8C
    c.ecx = c.esp + 0x40u;  // 006C4A69 lea ecx, [esp+0x40]
    CallAt(c, 0x0011EB50, 0x006C4A72);  // 006C4A6D call 0x0011EB50
    c.eax = 0xE2A210CFu;  // 006C4A72 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 006C4A77 push eax
    Push(c, c.ecx);  // 006C4A78 push ecx
    W32(c.esp + 0x18u, c.esp);  // 006C4A79 mov [esp+0x18], esp
    c.esi = c.esp;  // 006C4A7D mov esi, esp
    Push(c, c.ebx);  // 006C4A7F push ebx
    Push(c, c.ebx);  // 006C4A80 push ebx
    Push(c, c.ebx);  // 006C4A81 push ebx
    c.edx = c.esp + 0x50u;  // 006C4A82 lea edx, [esp+0x50]
    Push(c, 0xD786B4Cu);  // 006C4A86 push 0xD786B4C
    Push(c, c.edx);  // 006C4A8B push edx
    W8(c.esp + 0x50u, uint8_t(0x4u));  // 006C4A8C mov byte ptr [esp+0x50], 0x04
    CallAt(c, R32(0x9221C4u), 0x006C4A97);  // 006C4A91 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006C4A97 add esp, 0x14
    W32(c.esi, c.eax);  // 006C4A9A mov [esi], eax
    CallAt(c, 0x0011E570, 0x006C4AA1);  // 006C4A9C call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006C4AA1 add esp, 0x08
    c.ecx = c.esp + 0x3Cu;  // 006C4AA4 lea ecx, [esp+0x3C]
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 006C4AA8 mov byte ptr [esp+0x34], 0x01
    CallAt(c, 0x0011D640, 0x006C4AB2);  // 006C4AAD call 0x0011D640
    c.eax = R32(0x921F94u);  // 006C4AB2 mov eax, [0x00921F94]
    if (c.eax != c.ebx) {  // 006C4AB9 jz 0x006C4AC0
        c.eax = c.eax + 0x4u;  // 006C4ABB add eax, 0x04
        goto loc_006C4AC2;  // 006C4ABE jmp 0x006C4AC2
    }
    c.eax = 0u;  // 006C4AC0 xor eax, eax
loc_006C4AC2:
    c.esi = R32(c.eax);  // 006C4AC2 mov esi, [eax]
    Push(c, 0xCu);  // 006C4AC4 push 0x0C
    CallAt(c, R32(0x922928u), 0x006C4ACC);  // 006C4AC6 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006C4ACC add esp, 0x04
    if (c.eax != c.ebx) {  // 006C4AD1 jz 0x006C4AE5
        W32(c.eax, 0x7F5BA0u);  // 006C4AD3 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x698450u);  // 006C4AD9 mov dword ptr [eax+0x04], 0x698450
        W32(c.eax + 0x8u, c.esi);  // 006C4AE0 mov [eax+0x08], esi
        goto loc_006C4AE7;  // 006C4AE3 jmp 0x006C4AE7
    }
    c.eax = 0u;  // 006C4AE5 xor eax, eax
loc_006C4AE7:
    Push(c, c.ebx);  // 006C4AE7 push ebx
    Push(c, c.eax);  // 006C4AE8 push eax
    Push(c, c.esi);  // 006C4AE9 push esi
    Push(c, c.ebx);  // 006C4AEA push ebx
    Push(c, c.ebx);  // 006C4AEB push ebx
    Push(c, c.ebx);  // 006C4AEC push ebx
    CallAt(c, R32(0x92216Cu), 0x006C4AF3);  // 006C4AED call [0x0092216C]
    Push(c, 0x40200000u);  // 006C4AF3 push 0x40200000
    CallAt(c, R32(0x922230u), 0x006C4AFE);  // 006C4AF8 call [0x00922230]
    FstpF(c, c.esp + 0x18u);  // 006C4AFE fstp [esp+0x18]
    c.esp = c.esp + 0x18u;  // 006C4B02 add esp, 0x18
    CallAt(c, 0x0011E4F0, 0x006C4B0A);  // 006C4B05 call 0x0011E4F0
    c.edx = R32(c.esp + 0x20u);  // 006C4B0A mov edx, [esp+0x20]
    c.eax = 0u;  // 006C4B0E xor eax, eax
    c.esp = c.esp + 0x4u;  // 006C4B10 add esp, 0x04
    c.esi = 0u;  // 006C4B13 xor esi, esi
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.ebx)) ? 1u : 0u);  // 006C4B17 setnle al
    if (c.eax == c.ebx) goto loc_006C4BA9;  // 006C4B1C jz 0x006C4BA9
loc_006C4B22:
    if (c.esi == 0x3u) {  // 006C4B25 jnz 0x006C4B2E
        Push(c, 0x40A00000u);  // 006C4B27 push 0x40A00000
        goto loc_006C4B38;  // 006C4B2C jmp 0x006C4B38
    }
    if (c.esi != 0x4u) goto loc_006C4B40;  // 006C4B31 jnz 0x006C4B40
    Push(c, 0x3FB33333u);  // 006C4B33 push 0x3FB33333
loc_006C4B38:
    CallAt(c, 0x0011E4F0, 0x006C4B3D);  // 006C4B38 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006C4B3D add esp, 0x04
loc_006C4B40:
    if (c.esi >= R32(c.esp + 0x1Cu)) {  // 006C4B44 jb 0x006C4B57
        c.ecx = c.esi + 0x4u;  // 006C4B46 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 006C4B49 push ecx
        c.edx = c.esi + 0x1u;  // 006C4B4A lea edx, [esi+0x01]
        Push(c, c.edx);  // 006C4B4D push edx
        c.ecx = c.esp + 0x1Cu;  // 006C4B4E lea ecx, [esp+0x1C]
        CallAt(c, 0x00015A90, 0x006C4B57);  // 006C4B52 call 0x00015A90
    }
    c.eax = R32(c.esp + 0x14u);  // 006C4B57 mov eax, [esp+0x14]
    Push(c, 0x10u);  // 006C4B5B push 0x10
    c.edi = c.eax + c.esi * 4;  // 006C4B5D lea edi, [eax+esi*4]
    CallAt(c, R32(0x922928u), 0x006C4B66);  // 006C4B60 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006C4B66 add esp, 0x04
    if (c.eax != c.ebx) {  // 006C4B6B jz 0x006C4B84
        W32(c.eax, 0x7F4A28u);  // 006C4B6D mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x6987D0u);  // 006C4B73 mov dword ptr [eax+0x04], 0x6987D0
        W32(c.eax + 0x8u, c.ebp);  // 006C4B7A mov [eax+0x08], ebp
        c.ecx = R32(c.edi);  // 006C4B7D mov ecx, [edi]
        W32(c.eax + 0xCu, c.ecx);  // 006C4B7F mov [eax+0x0C], ecx
        goto loc_006C4B86;  // 006C4B82 jmp 0x006C4B86
    }
    c.eax = 0u;  // 006C4B84 xor eax, eax
loc_006C4B86:
    Push(c, c.ebx);  // 006C4B86 push ebx
    Push(c, c.eax);  // 006C4B87 push eax
    Push(c, c.ebp);  // 006C4B88 push ebp
    Push(c, c.ebx);  // 006C4B89 push ebx
    Push(c, c.ebx);  // 006C4B8A push ebx
    Push(c, c.ebx);  // 006C4B8B push ebx
    CallAt(c, R32(0x92216Cu), 0x006C4B92);  // 006C4B8C call [0x0092216C]
    c.edx = R32(c.esp + 0x34u);  // 006C4B92 mov edx, [esp+0x34]
    c.esp = c.esp + 0x18u;  // 006C4B96 add esp, 0x18
    c.esi = c.esi + 1u;  // 006C4B99 inc esi
    c.eax = 0u;  // 006C4B9A xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edx)) ? 1u : 0u);  // 006C4B9E setl al
    if (c.eax != c.ebx) goto loc_006C4B22;  // 006C4BA3 jnz 0x006C4B22
loc_006C4BA9:
    c.eax = R32(0x921F94u);  // 006C4BA9 mov eax, [0x00921F94]
    if (c.eax != c.ebx) {  // 006C4BB0 jz 0x006C4BB7
        c.ecx = c.eax + 0x4u;  // 006C4BB2 lea ecx, [eax+0x04]
        goto loc_006C4BB9;  // 006C4BB5 jmp 0x006C4BB9
    }
    c.ecx = 0u;  // 006C4BB7 xor ecx, ecx
loc_006C4BB9:
    c.edx = R32(c.ecx);  // 006C4BB9 mov edx, [ecx]
    c.eax = 0x9C814421u;  // 006C4BBB mov eax, 0x9C814421
    Push(c, c.eax);  // 006C4BC0 push eax
    Push(c, c.ecx);  // 006C4BC1 push ecx
    c.eax = c.esp;  // 006C4BC2 mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 006C4BC4 mov [esp+0x44], esp
    W32(c.eax, c.edx);  // 006C4BC8 mov [eax], edx
    CallAt(c, 0x0011E570, 0x006C4BCF);  // 006C4BCA call 0x0011E570
    Push(c, 0xCu);  // 006C4BCF push 0x0C
    CallAt(c, R32(0x922928u), 0x006C4BD7);  // 006C4BD1 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 006C4BD7 add esp, 0x0C
    if (c.eax != c.ebx) {  // 006C4BDC jz 0x006C4BF0
        W32(c.eax, 0x7F5BA0u);  // 006C4BDE mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6BD5F0u);  // 006C4BE4 mov dword ptr [eax+0x04], 0x6BD5F0
        W32(c.eax + 0x8u, c.ebp);  // 006C4BEB mov [eax+0x08], ebp
        goto loc_006C4BF2;  // 006C4BEE jmp 0x006C4BF2
    }
    c.eax = 0u;  // 006C4BF0 xor eax, eax
loc_006C4BF2:
    Push(c, c.ebx);  // 006C4BF2 push ebx
    Push(c, c.eax);  // 006C4BF3 push eax
    Push(c, c.ebp);  // 006C4BF4 push ebp
    Push(c, c.ebx);  // 006C4BF5 push ebx
    Push(c, c.ebx);  // 006C4BF6 push ebx
    Push(c, c.ebx);  // 006C4BF7 push ebx
    CallAt(c, R32(0x92216Cu), 0x006C4BFE);  // 006C4BF8 call [0x0092216C]
    c.eax = R32(c.esp + 0x2Cu);  // 006C4BFE mov eax, [esp+0x2C]
    c.esp = c.esp + 0x18u;  // 006C4C02 add esp, 0x18
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 006C4C07 mov byte ptr [esp+0x34], bl
    if (ua != ub) {  // 006C4C0B jz 0x006C4C16
        Push(c, c.eax);  // 006C4C0D push eax
        CallAt(c, 0x002F5E10, 0x006C4C13);  // 006C4C0E call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006C4C13 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x20u);  // 006C4C16 mov eax, [esp+0x20]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 006C4C1C mov dword ptr [esp+0x34], 0xFFFFFFFF
    if (ua != ub) {  // 006C4C24 jz 0x006C4C2F
        Push(c, c.eax);  // 006C4C26 push eax
        CallAt(c, 0x002F5E10, 0x006C4C2C);  // 006C4C27 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006C4C2C add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x2Cu);  // 006C4C2F mov ecx, [esp+0x2C]
    c.edi = Pop(c);  // 006C4C33 pop edi
    c.esi = Pop(c);  // 006C4C34 pop esi
    c.ebp = Pop(c);  // 006C4C35 pop ebp
    W32(c.fs_base, c.ecx);  // 006C4C36 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006C4C3D pop ebx
    c.esp = c.esp + 0x28u;  // 006C4C3E add esp, 0x28
    return Ret(c);  // 006C4C41 ret
}

// BroLvl_omaha_beach_PlayerBoatIntro_Wait_6CF510 (006CF510): the texts player_boat, lci, tag_player, fog_player_omahaintro_a, Player is on boat, player_on_done, targetname, gameplay_start, player_boat_start; calls ScriptString_FromText, ScriptString_Release, ScriptString_Copy, Scr_Wait, Scr_StartThread_ent_str_PROLOGUE, Scr_HashName; the script interface's 0x9221C4, 0x922C44, 0x9223A4, 0x922928, 0x92216C, 0x92261C, 0x9227F4, 0x922500, 0x9221A4, 0x9221D0, 0x92287C, 0x922880; an SEH frame
void BroLvl_omaha_beach_PlayerBoatIntro_Wait_6CF510(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006CF510 push 0xFFFFFFFF
    Push(c, 0x35F2FAu);  // 006CF512 push 0x35F2FA
    c.eax = R32(c.fs_base);  // 006CF517 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006CF51D push eax
    W32(c.fs_base, c.esp);  // 006CF51E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 006CF525 sub esp, 0x24
    Push(c, c.ebx);  // 006CF528 push ebx
    Push(c, c.ebp);  // 006CF529 push ebp
    Push(c, c.esi);  // 006CF52A push esi
    Push(c, c.edi);  // 006CF52B push edi
    Push(c, 0x817604u);  // 006CF52C push 0x817604
    c.ecx = c.esp + 0x18u;  // 006CF531 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006CF53A);  // 006CF535 call 0x0011EB50
    Push(c, 0x0u);  // 006CF53A push 0x00
    Push(c, 0x0u);  // 006CF53C push 0x00
    Push(c, 0x0u);  // 006CF53E push 0x00
    c.eax = c.esp + 0x20u;  // 006CF540 lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 006CF544 push 0xD786B4C
    Push(c, c.eax);  // 006CF549 push eax
    W32(c.esp + 0x50u, 0x0u);  // 006CF54A mov dword ptr [esp+0x50], 0x00
    CallAt(c, R32(0x9221C4u), 0x006CF558);  // 006CF552 call [0x009221C4]
    c.edi = c.edi | 0xFFFFFFFFu;  // 006CF558 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 006CF55B add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 006CF55E lea ecx, [esp+0x14]
    c.esi = c.eax;  // 006CF562 mov esi, eax
    W32(c.esp + 0x3Cu, c.edi);  // 006CF564 mov [esp+0x3C], edi
    CallAt(c, 0x0011D640, 0x006CF56D);  // 006CF568 call 0x0011D640
    Push(c, 0x817600u);  // 006CF56D push 0x817600
    c.ecx = c.esp + 0x18u;  // 006CF572 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006CF57B);  // 006CF576 call 0x0011EB50
    Push(c, c.ecx);  // 006CF57B push ecx
    c.edx = c.esp + 0x18u;  // 006CF57C lea edx, [esp+0x18]
    c.ecx = c.esp;  // 006CF580 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006CF582 mov [esp+0x1C], esp
    c.ebx = 0x1u;  // 006CF586 mov ebx, 0x01
    Push(c, c.edx);  // 006CF58B push edx
    W32(c.esp + 0x44u, c.ebx);  // 006CF58C mov [esp+0x44], ebx
    CallAt(c, 0x0011D5E0, 0x006CF595);  // 006CF590 call 0x0011D5E0
    Push(c, c.esi);  // 006CF595 push esi
    CallAt(c, R32(0x922C44u), 0x006CF59C);  // 006CF596 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 006CF59C add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 006CF59F lea ecx, [esp+0x14]
    W32(c.esp + 0x3Cu, c.edi);  // 006CF5A3 mov [esp+0x3C], edi
    CallAt(c, 0x0011D640, 0x006CF5AC);  // 006CF5A7 call 0x0011D640
    c.eax = R32(0x921F94u);  // 006CF5AC mov eax, [0x00921F94]
    Push(c, 0x0u);  // 006CF5B1 push 0x00
    Push(c, c.ebx);  // 006CF5B3 push ebx
    Push(c, c.esi);  // 006CF5B4 push esi
    W32(c.eax + 0x8BCu, c.esi);  // 006CF5B5 mov [eax+0x8BC], esi
    CallAt(c, R32(0x9223A4u), 0x006CF5C1);  // 006CF5BB call [0x009223A4]
    c.eax = R32(0x921F94u);  // 006CF5C1 mov eax, [0x00921F94]
    c.esp = c.esp + 0xCu;  // 006CF5C6 add esp, 0x0C
    if (c.eax != 0) {  // 006CF5CB jz 0x006CF5D2
        c.ecx = c.eax + 0x4u;  // 006CF5CD lea ecx, [eax+0x04]
        goto loc_006CF5D4;  // 006CF5D0 jmp 0x006CF5D4
    }
    c.ecx = 0u;  // 006CF5D2 xor ecx, ecx
loc_006CF5D4:
    c.esi = R32(c.ecx);  // 006CF5D4 mov esi, [ecx]
    Push(c, 0x10u);  // 006CF5D6 push 0x10
    c.ebp = c.eax + 0x8BCu;  // 006CF5D8 lea ebp, [eax+0x8BC]
    CallAt(c, R32(0x922928u), 0x006CF5E4);  // 006CF5DE call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006CF5E4 add esp, 0x04
    if (c.eax != 0) {  // 006CF5E9 jz 0x006CF603
        W32(c.eax, 0x7F4A28u);  // 006CF5EB mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x6A6790u);  // 006CF5F1 mov dword ptr [eax+0x04], 0x6A6790
        W32(c.eax + 0x8u, c.esi);  // 006CF5F8 mov [eax+0x08], esi
        c.ecx = R32(c.ebp);  // 006CF5FB mov ecx, [ebp]
        W32(c.eax + 0xCu, c.ecx);  // 006CF5FE mov [eax+0x0C], ecx
        goto loc_006CF605;  // 006CF601 jmp 0x006CF605
    }
    c.eax = 0u;  // 006CF603 xor eax, eax
loc_006CF605:
    Push(c, 0x0u);  // 006CF605 push 0x00
    Push(c, c.eax);  // 006CF607 push eax
    Push(c, c.esi);  // 006CF608 push esi
    Push(c, 0x0u);  // 006CF609 push 0x00
    Push(c, 0x0u);  // 006CF60B push 0x00
    Push(c, 0x0u);  // 006CF60D push 0x00
    CallAt(c, R32(0x92216Cu), 0x006CF615);  // 006CF60F call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006CF615 add esp, 0x18
    Push(c, 0x838A54u);  // 006CF618 push 0x838A54
    c.ecx = c.esp + 0x18u;  // 006CF61D lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006CF626);  // 006CF621 call 0x0011EB50
    c.edx = R32(0x921F94u);  // 006CF626 mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x8BCu);  // 006CF62C mov eax, [edx+0x8BC]
    LoadSS(c, 0, R32(0x922EB8u));  // 006CF632 movss xmm0, dword ptr [0x00922EB8]
    c.ecx = c.esp + 0x14u;  // 006CF63A lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 006CF63E push ecx
    c.edx = c.esp + 0x20u;  // 006CF63F lea edx, [esp+0x20]
    Push(c, c.edx);  // 006CF643 push edx
    Push(c, c.eax);  // 006CF644 push eax
    W32(c.esp + 0x48u, 0x2u);  // 006CF645 mov dword ptr [esp+0x48], 0x02
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 006CF64D movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 006CF653 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 006CF659 movss [esp+0x30], xmm0
    CallAt(c, R32(0x92261Cu), 0x006CF665);  // 006CF65F call [0x0092261C]
    c.ecx = R32(c.esp + 0x2Cu);  // 006CF665 mov ecx, [esp+0x2C]
    c.eax = R32(c.esp + 0x28u);  // 006CF669 mov eax, [esp+0x28]
    c.edx = R32(c.esp + 0x30u);  // 006CF66D mov edx, [esp+0x30]
    W32(c.esp + 0x38u, c.ecx);  // 006CF671 mov [esp+0x38], ecx
    c.esp = c.esp + 0xCu;  // 006CF675 add esp, 0x0C
    c.ecx = c.esp + 0x14u;  // 006CF678 lea ecx, [esp+0x14]
    W32(c.esp + 0x28u, c.eax);  // 006CF67C mov [esp+0x28], eax
    W32(c.esp + 0x30u, c.edx);  // 006CF680 mov [esp+0x30], edx
    W32(c.esp + 0x3Cu, c.edi);  // 006CF684 mov [esp+0x3C], edi
    CallAt(c, 0x0011D640, 0x006CF68D);  // 006CF688 call 0x0011D640
    c.eax = R32(0x921F94u);  // 006CF68D mov eax, [0x00921F94]
    c.eax = R32(c.eax + 0x7F8u);  // 006CF692 mov eax, [eax+0x7F8]
    c.ecx = c.esp + 0x28u;  // 006CF698 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 006CF69C push ecx
    Push(c, c.eax);  // 006CF69D push eax
    CallAt(c, R32(0x9227F4u), 0x006CF6A4);  // 006CF69E call [0x009227F4]
    c.esp = c.esp + 0x8u;  // 006CF6A4 add esp, 0x08
    Push(c, 0x838A54u);  // 006CF6A7 push 0x838A54
    c.ecx = c.esp + 0x18u;  // 006CF6AC lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006CF6B5);  // 006CF6B0 call 0x0011EB50
    LoadSS(c, 0, R32(0x83EC24u));  // 006CF6B5 movss xmm0, dword ptr [0x0083EC24]
    c.eax = R32(0x921F94u);  // 006CF6BD mov eax, [0x00921F94]
    c.edx = c.esp + 0x1Cu;  // 006CF6C2 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006CF6C6 push edx
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 006CF6C7 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 006CF6CD movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 006CF6D3 movss [esp+0x28], xmm0
    c.ecx = R32(c.eax + 0x8BCu);  // 006CF6D9 mov ecx, [eax+0x8BC]
    c.eax = R32(c.eax + 0x7F8u);  // 006CF6DF mov eax, [eax+0x7F8]
    c.edx = c.esp + 0x18u;  // 006CF6E5 lea edx, [esp+0x18]
    Push(c, c.edx);  // 006CF6E9 push edx
    Push(c, c.ecx);  // 006CF6EA push ecx
    Push(c, c.eax);  // 006CF6EB push eax
    W32(c.esp + 0x4Cu, 0x3u);  // 006CF6EC mov dword ptr [esp+0x4C], 0x03
    CallAt(c, R32(0x922500u), 0x006CF6FA);  // 006CF6F4 call [0x00922500]
    c.esp = c.esp + 0x10u;  // 006CF6FA add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 006CF6FD lea ecx, [esp+0x14]
    W32(c.esp + 0x3Cu, c.edi);  // 006CF701 mov [esp+0x3C], edi
    CallAt(c, 0x0011D640, 0x006CF70A);  // 006CF705 call 0x0011D640
    c.eax = R32(0x921F94u);  // 006CF70A mov eax, [0x00921F94]
    Push(c, 0x3E4CCCCDu);  // 006CF70F push 0x3E4CCCCD
    W8(c.eax + 0xA1Cu, uint8_t((c.ebx & 0xFF)));  // 006CF714 mov byte ptr [eax+0xA1C], bl
    CallAt(c, 0x0011E4F0, 0x006CF71F);  // 006CF71A call 0x0011E4F0
    c.eax = R32(0x921F94u);  // 006CF71F mov eax, [0x00921F94]
    c.esp = c.esp + 0x4u;  // 006CF724 add esp, 0x04
    if (c.eax != 0) {  // 006CF729 jz 0x006CF730
        c.esi = c.eax + 0x4u;  // 006CF72B lea esi, [eax+0x04]
        goto loc_006CF732;  // 006CF72E jmp 0x006CF732
    }
    c.esi = 0u;  // 006CF730 xor esi, esi
loc_006CF732:
    Push(c, 0x8199A0u);  // 006CF732 push 0x8199A0
    c.ecx = c.esp + 0x1Cu;  // 006CF737 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006CF740);  // 006CF73B call 0x0011EB50
    Push(c, c.eax);  // 006CF740 push eax
    Push(c, c.ecx);  // 006CF741 push ecx
    c.ecx = R32(c.esi);  // 006CF742 mov ecx, [esi]
    c.eax = c.esp;  // 006CF744 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006CF746 mov [esp+0x1C], esp
    Push(c, 0x6964D0u);  // 006CF74A push 0x6964D0
    Push(c, 0x0u);  // 006CF74F push 0x00
    Push(c, 0x0u);  // 006CF751 push 0x00
    Push(c, 0x0u);  // 006CF753 push 0x00
    Push(c, 0x0u);  // 006CF755 push 0x00
    W32(c.esp + 0x58u, 0x4u);  // 006CF757 mov dword ptr [esp+0x58], 0x04
    W32(c.eax, c.ecx);  // 006CF75F mov [eax], ecx
    CallAt(c, 0x0045A7C0, 0x006CF766);  // 006CF761 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 006CF766 add esp, 0x1C
    c.ecx = c.esp + 0x18u;  // 006CF769 lea ecx, [esp+0x18]
    W32(c.esp + 0x3Cu, c.edi);  // 006CF76D mov [esp+0x3C], edi
    CallAt(c, 0x0011D640, 0x006CF776);  // 006CF771 call 0x0011D640
    c.eax = R32(0x921F94u);  // 006CF776 mov eax, [0x00921F94]
    if (c.eax != 0) {  // 006CF77D jz 0x006CF784
        c.esi = c.eax + 0x4u;  // 006CF77F lea esi, [eax+0x04]
        goto loc_006CF786;  // 006CF782 jmp 0x006CF786
    }
    c.esi = 0u;  // 006CF784 xor esi, esi
loc_006CF786:
    Push(c, 0x81998Cu);  // 006CF786 push 0x81998C
    c.ecx = c.esp + 0x1Cu;  // 006CF78B lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006CF794);  // 006CF78F call 0x0011EB50
    c.edx = R32(c.esi);  // 006CF794 mov edx, [esi]
    Push(c, c.eax);  // 006CF796 push eax
    Push(c, c.ecx);  // 006CF797 push ecx
    c.eax = c.esp;  // 006CF798 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006CF79A mov [esp+0x1C], esp
    Push(c, 0x692420u);  // 006CF79E push 0x692420
    Push(c, 0x0u);  // 006CF7A3 push 0x00
    Push(c, 0x0u);  // 006CF7A5 push 0x00
    Push(c, 0x0u);  // 006CF7A7 push 0x00
    Push(c, 0x0u);  // 006CF7A9 push 0x00
    W32(c.esp + 0x58u, 0x5u);  // 006CF7AB mov dword ptr [esp+0x58], 0x05
    W32(c.eax, c.edx);  // 006CF7B3 mov [eax], edx
    CallAt(c, 0x0045A7C0, 0x006CF7BA);  // 006CF7B5 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 006CF7BA add esp, 0x1C
    c.ecx = c.esp + 0x18u;  // 006CF7BD lea ecx, [esp+0x18]
    W32(c.esp + 0x3Cu, c.edi);  // 006CF7C1 mov [esp+0x3C], edi
    CallAt(c, 0x0011D640, 0x006CF7CA);  // 006CF7C5 call 0x0011D640
    c.eax = R32(0x921F94u);  // 006CF7CA mov eax, [0x00921F94]
    if (c.eax != 0) {  // 006CF7D1 jz 0x006CF7D8
        c.esi = c.eax + 0x4u;  // 006CF7D3 lea esi, [eax+0x04]
        goto loc_006CF7DA;  // 006CF7D6 jmp 0x006CF7DA
    }
    c.esi = 0u;  // 006CF7D8 xor esi, esi
loc_006CF7DA:
    c.eax = c.esp + 0x18u;  // 006CF7DA lea eax, [esp+0x18]
    Push(c, 0x818340u);  // 006CF7DE push 0x818340
    Push(c, c.eax);  // 006CF7E3 push eax
    CallAt(c, 0x0011D890, 0x006CF7E9);  // 006CF7E4 call 0x0011D890
    c.eax = R32(c.eax);  // 006CF7E9 mov eax, [eax]
    c.ecx = R32(c.esi);  // 006CF7EB mov ecx, [esi]
    Push(c, c.eax);  // 006CF7ED push eax
    Push(c, c.ecx);  // 006CF7EE push ecx
    CallAt(c, R32(0x9221A4u), 0x006CF7F5);  // 006CF7EF call [0x009221A4]
    c.ecx = R32(0x921F94u);  // 006CF7F5 mov ecx, [0x00921F94]
    W32(c.esp + 0x20u, c.edi);  // 006CF7FB mov [esp+0x20], edi
    c.eax = R32(c.ecx + 0x844u);  // 006CF7FF mov eax, [ecx+0x844]
    c.esp = c.esp + 0x10u;  // 006CF805 add esp, 0x10
    ua = c.eax; ub = c.ebx;
    Push(c, 0x82DDA8u);  // 006CF80A push 0x82DDA8
    if (ua == ub) {  // 006CF80F jnz 0x006CF864
        c.ecx = c.esp + 0x1Cu;  // 006CF811 lea ecx, [esp+0x1C]
        CallAt(c, 0x0011EB50, 0x006CF81A);  // 006CF815 call 0x0011EB50
        c.ebx = 0x6u;  // 006CF81A mov ebx, 0x06
        Push(c, 0x81693Cu);  // 006CF81F push 0x81693C
        c.ecx = c.esp + 0x18u;  // 006CF824 lea ecx, [esp+0x18]
        W32(c.esp + 0x40u, c.ebx);  // 006CF828 mov [esp+0x40], ebx
        CallAt(c, 0x0011EB50, 0x006CF831);  // 006CF82C call 0x0011EB50
        Push(c, 0x0u);  // 006CF831 push 0x00
        Push(c, 0x0u);  // 006CF833 push 0x00
        c.edx = c.esp + 0x20u;  // 006CF835 lea edx, [esp+0x20]
        Push(c, c.edx);  // 006CF839 push edx
        c.eax = c.esp + 0x20u;  // 006CF83A lea eax, [esp+0x20]
        Push(c, c.eax);  // 006CF83E push eax
        W8(c.esp + 0x4Cu, uint8_t(0x7u));  // 006CF83F mov byte ptr [esp+0x4C], 0x07
        CallAt(c, R32(0x9221D0u), 0x006CF84A);  // 006CF844 call [0x009221D0]
        c.esp = c.esp + 0x10u;  // 006CF84A add esp, 0x10
        c.ecx = c.esp + 0x14u;  // 006CF84D lea ecx, [esp+0x14]
        W32(c.esp + 0x10u, c.eax);  // 006CF851 mov [esp+0x10], eax
        W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 006CF855 mov byte ptr [esp+0x3C], bl
        CallAt(c, 0x0011D640, 0x006CF85E);  // 006CF859 call 0x0011D640
        c.ecx = c.esp + 0x18u;  // 006CF85E lea ecx, [esp+0x18]
        goto loc_006CF8B5;  // 006CF862 jmp 0x006CF8B5
    }
    c.ecx = c.esp + 0x18u;  // 006CF864 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006CF86D);  // 006CF868 call 0x0011EB50
    c.ebx = 0x8u;  // 006CF86D mov ebx, 0x08
    Push(c, 0x819978u);  // 006CF872 push 0x819978
    c.ecx = c.esp + 0x1Cu;  // 006CF877 lea ecx, [esp+0x1C]
    W32(c.esp + 0x40u, c.ebx);  // 006CF87B mov [esp+0x40], ebx
    CallAt(c, 0x0011EB50, 0x006CF884);  // 006CF87F call 0x0011EB50
    Push(c, 0x0u);  // 006CF884 push 0x00
    Push(c, 0x0u);  // 006CF886 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 006CF888 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 006CF88C push ecx
    c.edx = c.esp + 0x24u;  // 006CF88D lea edx, [esp+0x24]
    Push(c, c.edx);  // 006CF891 push edx
    W8(c.esp + 0x4Cu, uint8_t(0x9u));  // 006CF892 mov byte ptr [esp+0x4C], 0x09
    CallAt(c, R32(0x9221D0u), 0x006CF89D);  // 006CF897 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 006CF89D add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 006CF8A0 lea ecx, [esp+0x18]
    W32(c.esp + 0x10u, c.eax);  // 006CF8A4 mov [esp+0x10], eax
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 006CF8A8 mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x006CF8B1);  // 006CF8AC call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 006CF8B1 lea ecx, [esp+0x14]
loc_006CF8B5:
    W32(c.esp + 0x3Cu, c.edi);  // 006CF8B5 mov [esp+0x3C], edi
    CallAt(c, 0x0011D640, 0x006CF8BE);  // 006CF8B9 call 0x0011D640
    c.ecx = R32(0x921F94u);  // 006CF8BE mov ecx, [0x00921F94]
    c.edx = R32(c.ecx + 0x8BCu);  // 006CF8C4 mov edx, [ecx+0x8BC]
    c.eax = c.esp + 0x10u;  // 006CF8CA lea eax, [esp+0x10]
    Push(c, c.eax);  // 006CF8CE push eax
    Push(c, c.edx);  // 006CF8CF push edx
    CallAt(c, R32(0x92287Cu), 0x006CF8D6);  // 006CF8D0 call [0x0092287C]
    c.eax = R32(0x921F94u);  // 006CF8D6 mov eax, [0x00921F94]
    c.ecx = R32(c.eax + 0x8BCu);  // 006CF8DB mov ecx, [eax+0x8BC]
    Push(c, c.ecx);  // 006CF8E1 push ecx
    CallAt(c, R32(0x922880u), 0x006CF8E8);  // 006CF8E2 call [0x00922880]
    c.eax = R32(0x921F94u);  // 006CF8E8 mov eax, [0x00921F94]
    c.esp = c.esp + 0xCu;  // 006CF8ED add esp, 0x0C
    if (c.eax != 0) {  // 006CF8F2 jz 0x006CF8F9
        c.eax = c.eax + 0x4u;  // 006CF8F4 add eax, 0x04
        goto loc_006CF8FB;  // 006CF8F7 jmp 0x006CF8FB
    }
    c.eax = 0u;  // 006CF8F9 xor eax, eax
loc_006CF8FB:
    c.esi = R32(c.eax);  // 006CF8FB mov esi, [eax]
    Push(c, 0xCu);  // 006CF8FD push 0x0C
    CallAt(c, R32(0x922928u), 0x006CF905);  // 006CF8FF call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006CF905 add esp, 0x04
    if (c.eax != 0) {  // 006CF90A jz 0x006CF91E
        W32(c.eax, 0x7F5BA0u);  // 006CF90C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6CE310u);  // 006CF912 mov dword ptr [eax+0x04], 0x6CE310
        W32(c.eax + 0x8u, c.esi);  // 006CF919 mov [eax+0x08], esi
        goto loc_006CF920;  // 006CF91C jmp 0x006CF920
    }
    c.eax = 0u;  // 006CF91E xor eax, eax
loc_006CF920:
    Push(c, 0x0u);  // 006CF920 push 0x00
    Push(c, c.eax);  // 006CF922 push eax
    Push(c, c.esi);  // 006CF923 push esi
    Push(c, 0x0u);  // 006CF924 push 0x00
    Push(c, 0x0u);  // 006CF926 push 0x00
    Push(c, 0x0u);  // 006CF928 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006CF930);  // 006CF92A call [0x0092216C]
    c.ecx = R32(c.esp + 0x4Cu);  // 006CF930 mov ecx, [esp+0x4C]
    c.esp = c.esp + 0x18u;  // 006CF934 add esp, 0x18
    c.edi = Pop(c);  // 006CF937 pop edi
    c.esi = Pop(c);  // 006CF938 pop esi
    c.ebp = Pop(c);  // 006CF939 pop ebp
    W32(c.fs_base, c.ecx);  // 006CF93A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006CF941 pop ebx
    c.esp = c.esp + 0x30u;  // 006CF942 add esp, 0x30
    return Ret(c);  // 006CF945 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0069AA90) { decomp::BroLvl_omaha_beach_BlowBridge_WaitNotify_69AA90(ctx); }
DECOMP_FUNC(0069B0D0) { decomp::BroLvl_omaha_beach_WarehouseKelly_WaitOnObject_69B0D0(ctx); }
DECOMP_FUNC(006A4B00) { decomp::BroLvl_omaha_beach_Event3aBoatDrones_WaitTillLoop_6A4B00(ctx); }
DECOMP_FUNC(006A56CD) { decomp::BroLvl_omaha_beach_LciBeachedFallguys_WaitTillLoop_6A56CD(ctx); }
DECOMP_FUNC(006A8FA0) { decomp::BroLvl_omaha_beach_SpawnGroup_WaitFramesLoop_6A8FA0(ctx); }
DECOMP_FUNC(006AE3C0) { decomp::BroLvl_omaha_beach_Second88BunkerTop_WaitNotify_6AE3C0(ctx); }
DECOMP_FUNC(006B2020) { decomp::BroLvl_omaha_beach_MortarPits_WaitNotify_6B2020(ctx); }
DECOMP_FUNC(006B23F0) { decomp::BroLvl_omaha_beach_MortarPits_WaitLoop_6B23F0(ctx); }
DECOMP_FUNC(006C3400) { decomp::BroLvl_omaha_beach_WaitLoop_6C3400(ctx); }
DECOMP_FUNC(006C40B0) { decomp::BroLvl_omaha_beach_Event8aHedgerowSeparation_WaitNotify_6C40B0(ctx); }
DECOMP_FUNC(006C4500) { decomp::BroLvl_omaha_beach_BeachMortars_WaitNotify_6C4500(ctx); }
DECOMP_FUNC(006C4910) { decomp::BroLvl_omaha_beach_Nest1_WaitTillLoop_6C4910(ctx); }
DECOMP_FUNC(006CF510) { decomp::BroLvl_omaha_beach_PlayerBoatIntro_Wait_6CF510(ctx); }
