// script / KASSPASS mission section, agent 1 round 82: kasspass level script functions (one per code shape; the functions of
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

// BroLvl_kasserine_pass_SpawnEvent5Panzers_RunOnLoop_4FCAD0 (004FCAD0): the texts e5_panzeriv_, origin, angles, panzeriv, v_panzeriv_desert, _d1, smk_thick_plume_medium_black_a, targetname, e5_sdk_start, Sdkfz222_kpass, sdk, v_Sdkfz222_desert; calls BroLvl_kasserine_pass_WaitOnObject_4FB4F0, ScrString_AppendInt, ScriptString_ConcatText, ScriptString_Release, Scr_HashScriptString, ScriptString_FromText, ScrHandle_GetString2B28, ScrField_Slot_D6EAFAD9, ScriptString_Assign, ScrField_Slot_CC2BACA1, ScriptString_SetText, ScrHandle_GetString2AE8; the script interface's 0x922328, 0x9222FC, 0x9228B0, 0x922548, 0x922570, 0x9221D0, 0x922AF8, 0x922AF0; a loop; an SEH frame
void BroLvl_kasserine_pass_SpawnEvent5Panzers_RunOnLoop_4FCAD0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 004FCAD0 push 0xFFFFFFFF
    Push(c, 0x346CF6u);  // 004FCAD2 push 0x346CF6
    c.eax = R32(c.fs_base);  // 004FCAD7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004FCADD push eax
    W32(c.fs_base, c.esp);  // 004FCADE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x68u;  // 004FCAE5 sub esp, 0x68
    Push(c, c.ebx);  // 004FCAE8 push ebx
    Push(c, c.ebp);  // 004FCAE9 push ebp
    Push(c, c.esi);  // 004FCAEA push esi
    Push(c, c.edi);  // 004FCAEB push edi
    Push(c, c.ecx);  // 004FCAEC push ecx
    c.eax = c.esp;  // 004FCAED mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 004FCAEF mov [esp+0x38], esp
    Push(c, c.ecx);  // 004FCAF3 push ecx
    W8(c.eax, uint8_t(0x1u));  // 004FCAF4 mov byte ptr [eax], 0x01
    c.eax = c.esp;  // 004FCAF7 mov eax, esp
    c.ebx = 0x2u;  // 004FCAF9 mov ebx, 0x02
    W32(c.esp + 0x3Cu, c.esp);  // 004FCAFE mov [esp+0x3C], esp
    W32(c.eax, c.ebx);  // 004FCB02 mov [eax], ebx
    CallAt(c, 0x004FB4F0, 0x004FCB09);  // 004FCB04 call 0x004FB4F0
    c.esp = c.esp + 0x8u;  // 004FCB09 add esp, 0x08
    c.edi = 0u;  // 004FCB0C xor edi, edi
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 004FCB0E or ebp, 0xFFFFFFFF
loc_004FCB11:
    Push(c, c.edi);  // 004FCB11 push edi
    c.eax = c.esp + 0x20u;  // 004FCB12 lea eax, [esp+0x20]
    Push(c, 0x80098Cu);  // 004FCB16 push 0x80098C
    Push(c, c.eax);  // 004FCB1B push eax
    CallAt(c, 0x0011A7D0, 0x004FCB21);  // 004FCB1C call 0x0011A7D0
    Push(c, 0x82B1B8u);  // 004FCB21 push 0x82B1B8
    Push(c, c.eax);  // 004FCB26 push eax
    c.ecx = c.esp + 0x24u;  // 004FCB27 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 004FCB2B push ecx
    W32(c.esp + 0x98u, 0x0u);  // 004FCB2C mov dword ptr [esp+0x98], 0x00
    CallAt(c, 0x0011EEC0, 0x004FCB3C);  // 004FCB37 call 0x0011EEC0
    c.esp = c.esp + 0x18u;  // 004FCB3C add esp, 0x18
    c.ecx = c.esp + 0x1Cu;  // 004FCB3F lea ecx, [esp+0x1C]
    W8(c.esp + 0x80u, uint8_t((c.ebx & 0xFF)));  // 004FCB43 mov byte ptr [esp+0x80], bl
    CallAt(c, 0x0011D640, 0x004FCB4F);  // 004FCB4A call 0x0011D640
    LoadSS(c, 0, R32(0x922EB8u));  // 004FCB4F movss xmm0, dword ptr [0x00922EB8]
    Push(c, 0x833AA8u);  // 004FCB57 push 0x833AA8
    c.edx = c.esp + 0x14u;  // 004FCB5C lea edx, [esp+0x14]
    Push(c, c.edx);  // 004FCB60 push edx
    c.eax = c.esp + 0x28u;  // 004FCB61 lea eax, [esp+0x28]
    Push(c, c.eax);  // 004FCB65 push eax
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 004FCB66 movss [esp+0x60], xmm0
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 004FCB6C movss [esp+0x64], xmm0
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 004FCB72 movss [esp+0x68], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 004FCB78 movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 004FCB7E movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 004FCB84 movss [esp+0x5C], xmm0
    CallAt(c, 0x0011EEC0, 0x004FCB8F);  // 004FCB8A call 0x0011EEC0
    Push(c, c.eax);  // 004FCB8F push eax
    c.ecx = c.esp + 0x50u;  // 004FCB90 lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 004FCB94 push ecx
    W8(c.esp + 0x94u, uint8_t(0x3u));  // 004FCB95 mov byte ptr [esp+0x94], 0x03
    CallAt(c, 0x0011D8B0, 0x004FCBA2);  // 004FCB9D call 0x0011D8B0
    c.eax = R32(c.eax);  // 004FCBA2 mov eax, [eax]
    Push(c, c.eax);  // 004FCBA4 push eax
    c.edx = c.esp + 0x78u;  // 004FCBA5 lea edx, [esp+0x78]
    Push(c, c.edx);  // 004FCBA9 push edx
    CallAt(c, R32(0x922328u), 0x004FCBB0);  // 004FCBAA call [0x00922328]
    c.ecx = R32(c.eax);  // 004FCBB0 mov ecx, [eax]
    W32(c.esp + 0x70u, c.ecx);  // 004FCBB2 mov [esp+0x70], ecx
    c.edx = R32(c.eax + 0x4u);  // 004FCBB6 mov edx, [eax+0x04]
    W32(c.esp + 0x74u, c.edx);  // 004FCBB9 mov [esp+0x74], edx
    c.eax = R32(c.eax + 0x8u);  // 004FCBBD mov eax, [eax+0x08]
    c.esp = c.esp + 0x1Cu;  // 004FCBC0 add esp, 0x1C
    c.ecx = c.esp + 0x20u;  // 004FCBC3 lea ecx, [esp+0x20]
    W32(c.esp + 0x5Cu, c.eax);  // 004FCBC7 mov [esp+0x5C], eax
    W8(c.esp + 0x80u, uint8_t((c.ebx & 0xFF)));  // 004FCBCB mov byte ptr [esp+0x80], bl
    CallAt(c, 0x0011D640, 0x004FCBD7);  // 004FCBD2 call 0x0011D640
    Push(c, 0x833AA0u);  // 004FCBD7 push 0x833AA0
    c.ecx = c.esp + 0x14u;  // 004FCBDC lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 004FCBE0 push ecx
    c.edx = c.esp + 0x2Cu;  // 004FCBE1 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 004FCBE5 push edx
    CallAt(c, 0x0011EEC0, 0x004FCBEB);  // 004FCBE6 call 0x0011EEC0
    Push(c, c.eax);  // 004FCBEB push eax
    c.eax = c.esp + 0x54u;  // 004FCBEC lea eax, [esp+0x54]
    Push(c, c.eax);  // 004FCBF0 push eax
    W8(c.esp + 0x94u, uint8_t(0x4u));  // 004FCBF1 mov byte ptr [esp+0x94], 0x04
    CallAt(c, 0x0011D8B0, 0x004FCBFE);  // 004FCBF9 call 0x0011D8B0
    c.eax = R32(c.eax);  // 004FCBFE mov eax, [eax]
    Push(c, c.eax);  // 004FCC00 push eax
    c.ecx = c.esp + 0x84u;  // 004FCC01 lea ecx, [esp+0x84]
    Push(c, c.ecx);  // 004FCC08 push ecx
    CallAt(c, R32(0x922328u), 0x004FCC0F);  // 004FCC09 call [0x00922328]
    c.edx = R32(c.eax);  // 004FCC0F mov edx, [eax]
    W32(c.esp + 0x64u, c.edx);  // 004FCC11 mov [esp+0x64], edx
    c.ecx = R32(c.eax + 0x4u);  // 004FCC15 mov ecx, [eax+0x04]
    W32(c.esp + 0x68u, c.ecx);  // 004FCC18 mov [esp+0x68], ecx
    c.edx = R32(c.eax + 0x8u);  // 004FCC1C mov edx, [eax+0x08]
    c.esp = c.esp + 0x1Cu;  // 004FCC1F add esp, 0x1C
    c.ecx = c.esp + 0x24u;  // 004FCC22 lea ecx, [esp+0x24]
    W32(c.esp + 0x50u, c.edx);  // 004FCC26 mov [esp+0x50], edx
    W8(c.esp + 0x80u, uint8_t((c.ebx & 0xFF)));  // 004FCC2A mov byte ptr [esp+0x80], bl
    CallAt(c, 0x0011D640, 0x004FCC36);  // 004FCC31 call 0x0011D640
    Push(c, 0x7F755Cu);  // 004FCC36 push 0x7F755C
    c.ecx = c.esp + 0x1Cu;  // 004FCC3B lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004FCC44);  // 004FCC3F call 0x0011EB50
    Push(c, 0x7FE6F8u);  // 004FCC44 push 0x7FE6F8
    c.ecx = c.esp + 0x18u;  // 004FCC49 lea ecx, [esp+0x18]
    W8(c.esp + 0x84u, uint8_t(0x5u));  // 004FCC4D mov byte ptr [esp+0x84], 0x05
    CallAt(c, 0x0011EB50, 0x004FCC5A);  // 004FCC55 call 0x0011EB50
    Push(c, c.edi);  // 004FCC5A push edi
    c.eax = c.esp + 0x2Cu;  // 004FCC5B lea eax, [esp+0x2C]
    Push(c, 0x80098Cu);  // 004FCC5F push 0x80098C
    Push(c, c.eax);  // 004FCC64 push eax
    W8(c.esp + 0x8Cu, uint8_t(0x6u));  // 004FCC65 mov byte ptr [esp+0x8C], 0x06
    CallAt(c, 0x0011A7D0, 0x004FCC72);  // 004FCC6D call 0x0011A7D0
    c.ecx = R32(0x921DBCu);  // 004FCC72 mov ecx, [0x00921DBC]
    c.ecx = R32(c.ecx + 0x844u);  // 004FCC78 mov ecx, [ecx+0x844]
    Push(c, c.ecx);  // 004FCC7E push ecx
    c.edx = c.esp + 0x58u;  // 004FCC7F lea edx, [esp+0x58]
    Push(c, c.edx);  // 004FCC83 push edx
    c.ecx = c.esp + 0x68u;  // 004FCC84 lea ecx, [esp+0x68]
    Push(c, c.ecx);  // 004FCC88 push ecx
    c.edx = c.esp + 0x30u;  // 004FCC89 lea edx, [esp+0x30]
    Push(c, c.edx);  // 004FCC8D push edx
    Push(c, c.eax);  // 004FCC8E push eax
    c.eax = c.esp + 0x34u;  // 004FCC8F lea eax, [esp+0x34]
    Push(c, c.eax);  // 004FCC93 push eax
    W8(c.esp + 0xA4u, uint8_t(0x7u));  // 004FCC94 mov byte ptr [esp+0xA4], 0x07
    CallAt(c, R32(0x9222FCu), 0x004FCCA2);  // 004FCC9C call [0x009222FC]
    c.esi = c.eax;  // 004FCCA2 mov esi, eax
    c.esp = c.esp + 0x24u;  // 004FCCA4 add esp, 0x24
    c.ecx = c.esp + 0x28u;  // 004FCCA7 lea ecx, [esp+0x28]
    W32(c.esp + 0x2Cu, c.esi);  // 004FCCAB mov [esp+0x2C], esi
    W8(c.esp + 0x80u, uint8_t(0x6u));  // 004FCCAF mov byte ptr [esp+0x80], 0x06
    CallAt(c, 0x0011D640, 0x004FCCBC);  // 004FCCB7 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 004FCCBC lea ecx, [esp+0x14]
    W8(c.esp + 0x80u, uint8_t(0x5u));  // 004FCCC0 mov byte ptr [esp+0x80], 0x05
    CallAt(c, 0x0011D640, 0x004FCCCD);  // 004FCCC8 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 004FCCCD lea ecx, [esp+0x18]
    W8(c.esp + 0x80u, uint8_t((c.ebx & 0xFF)));  // 004FCCD1 mov byte ptr [esp+0x80], bl
    CallAt(c, 0x0011D640, 0x004FCCDD);  // 004FCCD8 call 0x0011D640
    Push(c, c.esi);  // 004FCCDD push esi
    CallAt(c, R32(0x9228B0u), 0x004FCCE4);  // 004FCCDE call [0x009228B0]
    c.esp = c.esp + 0x4u;  // 004FCCE4 add esp, 0x04
    c.ecx = c.esp + 0x34u;  // 004FCCE7 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 004FCCEB push ecx
    c.ecx = c.esp + 0x30u;  // 004FCCEC lea ecx, [esp+0x30]
    CallAt(c, 0x00119DE0, 0x004FCCF5);  // 004FCCF0 call 0x00119DE0
    Push(c, 0x800180u);  // 004FCCF5 push 0x800180
    Push(c, c.eax);  // 004FCCFA push eax
    c.edx = c.esp + 0x38u;  // 004FCCFB lea edx, [esp+0x38]
    Push(c, c.edx);  // 004FCCFF push edx
    W8(c.esp + 0x8Cu, uint8_t(0x8u));  // 004FCD00 mov byte ptr [esp+0x8C], 0x08
    CallAt(c, 0x0011EEC0, 0x004FCD0D);  // 004FCD08 call 0x0011EEC0
    c.esp = c.esp + 0xCu;  // 004FCD0D add esp, 0x0C
    Push(c, c.eax);  // 004FCD10 push eax
    Push(c, c.ecx);  // 004FCD11 push ecx
    c.eax = c.esp;  // 004FCD12 mov eax, esp
    W8(c.esp + 0x88u, uint8_t(0x9u));  // 004FCD14 mov byte ptr [esp+0x88], 0x09
    W32(c.esp + 0x34u, c.esp);  // 004FCD1C mov [esp+0x34], esp
    W32(c.eax, c.esi);  // 004FCD20 mov [eax], esi
    CallAt(c, 0x0012CF80, 0x004FCD27);  // 004FCD22 call 0x0012CF80
    c.esp = c.esp + 0x4u;  // 004FCD27 add esp, 0x04
    c.ecx = c.eax;  // 004FCD2A mov ecx, eax
    CallAt(c, 0x0011D600, 0x004FCD31);  // 004FCD2C call 0x0011D600
    c.ecx = c.esp + 0x30u;  // 004FCD31 lea ecx, [esp+0x30]
    W8(c.esp + 0x80u, uint8_t(0x8u));  // 004FCD35 mov byte ptr [esp+0x80], 0x08
    CallAt(c, 0x0011D640, 0x004FCD42);  // 004FCD3D call 0x0011D640
    c.ecx = c.esp + 0x34u;  // 004FCD42 lea ecx, [esp+0x34]
    W8(c.esp + 0x80u, uint8_t((c.ebx & 0xFF)));  // 004FCD46 mov byte ptr [esp+0x80], bl
    CallAt(c, 0x0011D640, 0x004FCD52);  // 004FCD4D call 0x0011D640
    Push(c, 0x7FFDD0u);  // 004FCD52 push 0x7FFDD0
    Push(c, c.ecx);  // 004FCD57 push ecx
    c.eax = c.esp;  // 004FCD58 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 004FCD5A mov [esp+0x34], esp
    W32(c.eax, c.esi);  // 004FCD5E mov [eax], esi
    CallAt(c, 0x0012BC60, 0x004FCD65);  // 004FCD60 call 0x0012BC60
    c.esp = c.esp + 0x4u;  // 004FCD65 add esp, 0x04
    c.ecx = c.eax;  // 004FCD68 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x004FCD6F);  // 004FCD6A call 0x0011DD20
    Push(c, c.ecx);  // 004FCD6F push ecx
    c.eax = c.esp;  // 004FCD70 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 004FCD72 mov [esp+0x30], esp
    W32(c.eax, c.esi);  // 004FCD76 mov [eax], esi
    CallAt(c, 0x0012CF80, 0x004FCD7D);  // 004FCD78 call 0x0012CF80
    Push(c, 0x0u);  // 004FCD7D push 0x00
    Push(c, c.eax);  // 004FCD7F push eax
    Push(c, c.esi);  // 004FCD80 push esi
    CallAt(c, R32(0x922548u), 0x004FCD87);  // 004FCD81 call [0x00922548]
    Push(c, c.esi);  // 004FCD87 push esi
    CallAt(c, R32(0x922570u), 0x004FCD8E);  // 004FCD88 call [0x00922570]
    c.esp = c.esp + 0x14u;  // 004FCD8E add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 004FCD91 lea ecx, [esp+0x10]
    W32(c.esp + 0x80u, c.ebp);  // 004FCD95 mov [esp+0x80], ebp
    CallAt(c, 0x0011D640, 0x004FCDA1);  // 004FCD9C call 0x0011D640
    c.edi = c.edi + 1u;  // 004FCDA1 inc edi
    c.eax = 0u;  // 004FCDA2 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(0x3u)) ? 1u : 0u);  // 004FCDA7 setl al
    if (c.eax != 0) goto loc_004FCB11;  // 004FCDAC jnz 0x004FCB11
    Push(c, 0x82DDA8u);  // 004FCDB2 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 004FCDB7 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004FCDC0);  // 004FCDBB call 0x0011EB50
    c.ebx = 0xAu;  // 004FCDC0 mov ebx, 0x0A
    Push(c, 0x80097Cu);  // 004FCDC5 push 0x80097C
    c.ecx = c.esp + 0x1Cu;  // 004FCDCA lea ecx, [esp+0x1C]
    W32(c.esp + 0x84u, c.ebx);  // 004FCDCE mov [esp+0x84], ebx
    CallAt(c, 0x0011EB50, 0x004FCDDA);  // 004FCDD5 call 0x0011EB50
    Push(c, 0x0u);  // 004FCDDA push 0x00
    Push(c, 0x0u);  // 004FCDDC push 0x00
    c.eax = c.esp + 0x1Cu;  // 004FCDDE lea eax, [esp+0x1C]
    Push(c, c.eax);  // 004FCDE2 push eax
    c.ecx = c.esp + 0x24u;  // 004FCDE3 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 004FCDE7 push ecx
    W8(c.esp + 0x90u, uint8_t(0xBu));  // 004FCDE8 mov byte ptr [esp+0x90], 0x0B
    CallAt(c, R32(0x9221D0u), 0x004FCDF6);  // 004FCDF0 call [0x009221D0]
    c.esi = c.eax;  // 004FCDF6 mov esi, eax
    c.esp = c.esp + 0x10u;  // 004FCDF8 add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 004FCDFB lea ecx, [esp+0x18]
    W32(c.esp + 0x10u, c.esi);  // 004FCDFF mov [esp+0x10], esi
    W8(c.esp + 0x80u, uint8_t((c.ebx & 0xFF)));  // 004FCE03 mov byte ptr [esp+0x80], bl
    CallAt(c, 0x0011D640, 0x004FCE0F);  // 004FCE0A call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 004FCE0F lea ecx, [esp+0x14]
    W32(c.esp + 0x80u, c.ebp);  // 004FCE13 mov [esp+0x80], ebp
    CallAt(c, 0x0011D640, 0x004FCE1F);  // 004FCE1A call 0x0011D640
    c.edx = c.esp + 0x14u;  // 004FCE1F lea edx, [esp+0x14]
    Push(c, c.edx);  // 004FCE23 push edx
    c.ecx = c.esp + 0x14u;  // 004FCE24 lea ecx, [esp+0x14]
    CallAt(c, 0x00119BE0, 0x004FCE2D);  // 004FCE28 call 0x00119BE0
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x14u;  // 004FCE30 lea ecx, [esp+0x14]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 004FCE34 setnz bl
    CallAt(c, 0x0011D640, 0x004FCE3C);  // 004FCE37 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_004FCEDE;  // 004FCE3E jz 0x004FCEDE
    goto loc_004FCE50;  // 004FCE44 jmp 0x004FCE50
loc_004FCE50:
    Push(c, 0x82DDA8u);  // 004FCE50 push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 004FCE55 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004FCE5E);  // 004FCE59 call 0x0011EB50
    c.eax = c.esp + 0x34u;  // 004FCE5E lea eax, [esp+0x34]
    Push(c, c.eax);  // 004FCE62 push eax
    c.ecx = c.esp + 0x14u;  // 004FCE63 lea ecx, [esp+0x14]
    W32(c.esp + 0x84u, 0xCu);  // 004FCE67 mov dword ptr [esp+0x84], 0x0C
    CallAt(c, 0x00119BE0, 0x004FCE77);  // 004FCE72 call 0x00119BE0
    Push(c, 0x0u);  // 004FCE77 push 0x00
    Push(c, 0x0u);  // 004FCE79 push 0x00
    c.ecx = c.esp + 0x20u;  // 004FCE7B lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 004FCE7F push ecx
    Push(c, c.eax);  // 004FCE80 push eax
    W8(c.esp + 0x90u, uint8_t(0xDu));  // 004FCE81 mov byte ptr [esp+0x90], 0x0D
    CallAt(c, R32(0x9221D0u), 0x004FCE8F);  // 004FCE89 call [0x009221D0]
    c.esi = c.eax;  // 004FCE8F mov esi, eax
    c.esp = c.esp + 0x10u;  // 004FCE91 add esp, 0x10
    c.ecx = c.esp + 0x34u;  // 004FCE94 lea ecx, [esp+0x34]
    W32(c.esp + 0x10u, c.esi);  // 004FCE98 mov [esp+0x10], esi
    W8(c.esp + 0x80u, uint8_t(0xCu));  // 004FCE9C mov byte ptr [esp+0x80], 0x0C
    CallAt(c, 0x0011D640, 0x004FCEA9);  // 004FCEA4 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 004FCEA9 lea ecx, [esp+0x18]
    W32(c.esp + 0x80u, c.ebp);  // 004FCEAD mov [esp+0x80], ebp
    CallAt(c, 0x0011D640, 0x004FCEB9);  // 004FCEB4 call 0x0011D640
    c.edx = c.esp + 0x14u;  // 004FCEB9 lea edx, [esp+0x14]
    Push(c, c.edx);  // 004FCEBD push edx
    c.ecx = c.esp + 0x14u;  // 004FCEBE lea ecx, [esp+0x14]
    CallAt(c, 0x00119BE0, 0x004FCEC7);  // 004FCEC2 call 0x00119BE0
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x14u;  // 004FCECA lea ecx, [esp+0x14]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 004FCECE setnz bl
    CallAt(c, 0x0011D640, 0x004FCED6);  // 004FCED1 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) goto loc_004FCE50;  // 004FCED8 jnz 0x004FCE50
loc_004FCEDE:
    Push(c, 0x80096Cu);  // 004FCEDE push 0x80096C
    c.ecx = c.esp + 0x14u;  // 004FCEE3 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004FCEEC);  // 004FCEE7 call 0x0011EB50
    Push(c, 0x800968u);  // 004FCEEC push 0x800968
    c.ecx = c.esp + 0x18u;  // 004FCEF1 lea ecx, [esp+0x18]
    W32(c.esp + 0x84u, 0xEu);  // 004FCEF5 mov dword ptr [esp+0x84], 0x0E
    CallAt(c, 0x0011EB50, 0x004FCF05);  // 004FCF00 call 0x0011EB50
    SetLow8(c.ebx, 0xFu);  // 004FCF05 mov bl, 0x0F
    Push(c, 0x800954u);  // 004FCF07 push 0x800954
    c.ecx = c.esp + 0x1Cu;  // 004FCF0C lea ecx, [esp+0x1C]
    W8(c.esp + 0x84u, uint8_t((c.ebx & 0xFF)));  // 004FCF10 mov byte ptr [esp+0x84], bl
    CallAt(c, 0x0011EB50, 0x004FCF1C);  // 004FCF17 call 0x0011EB50
    c.eax = c.esp + 0x6Cu;  // 004FCF1C lea eax, [esp+0x6C]
    Push(c, c.esi);  // 004FCF20 push esi
    Push(c, c.eax);  // 004FCF21 push eax
    W8(c.esp + 0x88u, uint8_t(0x10u));  // 004FCF22 mov byte ptr [esp+0x88], 0x10
    CallAt(c, R32(0x922AF8u), 0x004FCF30);  // 004FCF2A call [0x00922AF8]
    c.ecx = R32(c.eax);  // 004FCF30 mov ecx, [eax]
    W32(c.esp + 0x5Cu, c.ecx);  // 004FCF32 mov [esp+0x5C], ecx
    c.edx = R32(c.eax + 0x4u);  // 004FCF36 mov edx, [eax+0x04]
    W32(c.esp + 0x60u, c.edx);  // 004FCF39 mov [esp+0x60], edx
    c.eax = R32(c.eax + 0x8u);  // 004FCF3D mov eax, [eax+0x08]
    c.ecx = c.esp + 0x68u;  // 004FCF40 lea ecx, [esp+0x68]
    Push(c, c.esi);  // 004FCF44 push esi
    Push(c, c.ecx);  // 004FCF45 push ecx
    W32(c.esp + 0x6Cu, c.eax);  // 004FCF46 mov [esp+0x6C], eax
    CallAt(c, R32(0x922AF0u), 0x004FCF50);  // 004FCF4A call [0x00922AF0]
    c.edx = R32(c.eax);  // 004FCF50 mov edx, [eax]
    W32(c.esp + 0x58u, c.edx);  // 004FCF52 mov [esp+0x58], edx
    c.ecx = R32(c.eax + 0x4u);  // 004FCF56 mov ecx, [eax+0x04]
    W32(c.esp + 0x5Cu, c.ecx);  // 004FCF59 mov [esp+0x5C], ecx
    c.edx = R32(c.eax + 0x8u);  // 004FCF5D mov edx, [eax+0x08]
    c.eax = R32(0x921DBCu);  // 004FCF60 mov eax, [0x00921DBC]
    W32(c.esp + 0x60u, c.edx);  // 004FCF65 mov [esp+0x60], edx
    c.eax = R32(c.eax + 0x844u);  // 004FCF69 mov eax, [eax+0x844]
    Push(c, c.eax);  // 004FCF6F push eax
    c.ecx = c.esp + 0x68u;  // 004FCF70 lea ecx, [esp+0x68]
    Push(c, c.ecx);  // 004FCF74 push ecx
    c.edx = c.esp + 0x60u;  // 004FCF75 lea edx, [esp+0x60]
    Push(c, c.edx);  // 004FCF79 push edx
    c.eax = c.esp + 0x2Cu;  // 004FCF7A lea eax, [esp+0x2C]
    Push(c, c.eax);  // 004FCF7E push eax
    c.ecx = c.esp + 0x34u;  // 004FCF7F lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 004FCF83 push ecx
    c.edx = c.esp + 0x3Cu;  // 004FCF84 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 004FCF88 push edx
    CallAt(c, R32(0x9222FCu), 0x004FCF8F);  // 004FCF89 call [0x009222FC]
    c.esi = c.eax;  // 004FCF8F mov esi, eax
    c.esp = c.esp + 0x28u;  // 004FCF91 add esp, 0x28
    c.ecx = c.esp + 0x18u;  // 004FCF94 lea ecx, [esp+0x18]
    W32(c.esp + 0x34u, c.esi);  // 004FCF98 mov [esp+0x34], esi
    W8(c.esp + 0x80u, uint8_t((c.ebx & 0xFF)));  // 004FCF9C mov byte ptr [esp+0x80], bl
    CallAt(c, 0x0011D640, 0x004FCFA8);  // 004FCFA3 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 004FCFA8 lea ecx, [esp+0x14]
    W8(c.esp + 0x80u, uint8_t(0xEu));  // 004FCFAC mov byte ptr [esp+0x80], 0x0E
    CallAt(c, 0x0011D640, 0x004FCFB9);  // 004FCFB4 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 004FCFB9 lea ecx, [esp+0x10]
    W32(c.esp + 0x80u, c.ebp);  // 004FCFBD mov [esp+0x80], ebp
    CallAt(c, 0x0011D640, 0x004FCFC9);  // 004FCFC4 call 0x0011D640
    Push(c, c.esi);  // 004FCFC9 push esi
    CallAt(c, R32(0x9228B0u), 0x004FCFD0);  // 004FCFCA call [0x009228B0]
    c.esp = c.esp + 0x4u;  // 004FCFD0 add esp, 0x04
    c.eax = c.esp + 0x3Cu;  // 004FCFD3 lea eax, [esp+0x3C]
    Push(c, c.eax);  // 004FCFD7 push eax
    c.ecx = c.esp + 0x38u;  // 004FCFD8 lea ecx, [esp+0x38]
    CallAt(c, 0x00119DE0, 0x004FCFE1);  // 004FCFDC call 0x00119DE0
    Push(c, 0x800180u);  // 004FCFE1 push 0x800180
    Push(c, c.eax);  // 004FCFE6 push eax
    c.ecx = c.esp + 0x40u;  // 004FCFE7 lea ecx, [esp+0x40]
    c.ebx = 0x11u;  // 004FCFEB mov ebx, 0x11
    Push(c, c.ecx);  // 004FCFF0 push ecx
    W32(c.esp + 0x8Cu, c.ebx);  // 004FCFF1 mov [esp+0x8C], ebx
    CallAt(c, 0x0011EEC0, 0x004FCFFD);  // 004FCFF8 call 0x0011EEC0
    c.esp = c.esp + 0xCu;  // 004FCFFD add esp, 0x0C
    W8(c.esp + 0x80u, uint8_t(0x12u));  // 004FD000 mov byte ptr [esp+0x80], 0x12
    Push(c, c.eax);  // 004FD008 push eax
    Push(c, c.ecx);  // 004FD009 push ecx
    c.eax = c.esp;  // 004FD00A mov eax, esp
    W32(c.esp + 0x4Cu, c.esp);  // 004FD00C mov [esp+0x4C], esp
    W32(c.eax, c.esi);  // 004FD010 mov [eax], esi
    CallAt(c, 0x0012CF80, 0x004FD017);  // 004FD012 call 0x0012CF80
    c.esp = c.esp + 0x4u;  // 004FD017 add esp, 0x04
    c.ecx = c.eax;  // 004FD01A mov ecx, eax
    CallAt(c, 0x0011D600, 0x004FD021);  // 004FD01C call 0x0011D600
    c.ecx = c.esp + 0x38u;  // 004FD021 lea ecx, [esp+0x38]
    W8(c.esp + 0x80u, uint8_t((c.ebx & 0xFF)));  // 004FD025 mov byte ptr [esp+0x80], bl
    CallAt(c, 0x0011D640, 0x004FD031);  // 004FD02C call 0x0011D640
    c.ecx = c.esp + 0x3Cu;  // 004FD031 lea ecx, [esp+0x3C]
    W32(c.esp + 0x80u, c.ebp);  // 004FD035 mov [esp+0x80], ebp
    CallAt(c, 0x0011D640, 0x004FD041);  // 004FD03C call 0x0011D640
    Push(c, 0x7FFDD0u);  // 004FD041 push 0x7FFDD0
    Push(c, c.ecx);  // 004FD046 push ecx
    c.eax = c.esp;  // 004FD047 mov eax, esp
    W32(c.esp + 0x4Cu, c.esp);  // 004FD049 mov [esp+0x4C], esp
    W32(c.eax, c.esi);  // 004FD04D mov [eax], esi
    CallAt(c, 0x0012BC60, 0x004FD054);  // 004FD04F call 0x0012BC60
    c.esp = c.esp + 0x4u;  // 004FD054 add esp, 0x04
    c.ecx = c.eax;  // 004FD057 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x004FD05E);  // 004FD059 call 0x0011DD20
    Push(c, c.ecx);  // 004FD05E push ecx
    c.eax = c.esp;  // 004FD05F mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 004FD061 mov [esp+0x48], esp
    W32(c.eax, c.esi);  // 004FD065 mov [eax], esi
    CallAt(c, 0x0012CF80, 0x004FD06C);  // 004FD067 call 0x0012CF80
    Push(c, 0x0u);  // 004FD06C push 0x00
    Push(c, c.eax);  // 004FD06E push eax
    Push(c, c.esi);  // 004FD06F push esi
    CallAt(c, R32(0x922548u), 0x004FD076);  // 004FD070 call [0x00922548]
    c.ecx = R32(c.esp + 0x88u);  // 004FD076 mov ecx, [esp+0x88]
    c.esp = c.esp + 0x10u;  // 004FD07D add esp, 0x10
    c.edi = Pop(c);  // 004FD080 pop edi
    c.esi = Pop(c);  // 004FD081 pop esi
    c.ebp = Pop(c);  // 004FD082 pop ebp
    W32(c.fs_base, c.ecx);  // 004FD083 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004FD08A pop ebx
    c.esp = c.esp + 0x74u;  // 004FD08B add esp, 0x74
    return Ret(c);  // 004FD08E ret
}

// BroLvl_kasserine_pass_Event1To3Defenders_WaitNotifyLoop_4FE710 (004FE710): the texts e3_foxhole_guard_crap, event1_defensive_soldier_, event2_foxhole_, finished spawning, targetname, e1-3_ruins_redshirt, e1_back_camp_trigger, trigger, event1_defensive_soldier, event2_retreat_pos; calls ScriptString_FromRep, ScriptString_FromText, ScriptString_Release, ScrString_AppendInt, ScriptString_ConcatText, ScriptString_Assign, ScrWait_NotifyName, ScrString_CopyAppendInt, ScriptString_SetText, ScrBuffer_AppendInt, Scr_Alloc, Scr_Free; the script interface's 0x9221C4, 0x922570, 0x922B88, 0x922520, 0x9221CC, 0x922688, 0x922DF4; a loop; an SEH frame
void BroLvl_kasserine_pass_Event1To3Defenders_WaitNotifyLoop_4FE710(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004FE710 push 0xFFFFFFFF
    Push(c, 0x346F6Au);  // 004FE712 push 0x346F6A
    c.eax = R32(c.fs_base);  // 004FE717 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004FE71D push eax
    W32(c.fs_base, c.esp);  // 004FE71E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 004FE725 sub esp, 0x20
    Push(c, c.ebx);  // 004FE728 push ebx
    Push(c, c.ebp);  // 004FE729 push ebp
    Push(c, c.esi);  // 004FE72A push esi
    Push(c, c.edi);  // 004FE72B push edi
    c.ebx = 0u;  // 004FE72C xor ebx, ebx
    Push(c, c.ebx);  // 004FE72E push ebx
    c.ecx = c.esp + 0x14u;  // 004FE72F lea ecx, [esp+0x14]
    W32(c.esp + 0x18u, c.ebx);  // 004FE733 mov [esp+0x18], ebx
    CallAt(c, 0x0011D5D0, 0x004FE73C);  // 004FE737 call 0x0011D5D0
    Push(c, 0x800284u);  // 004FE73C push 0x800284
    c.ecx = c.esp + 0x1Cu;  // 004FE741 lea ecx, [esp+0x1C]
    W32(c.esp + 0x3Cu, c.ebx);  // 004FE745 mov [esp+0x3C], ebx
    CallAt(c, 0x0011EB50, 0x004FE74E);  // 004FE749 call 0x0011EB50
    Push(c, c.ebx);  // 004FE74E push ebx
    Push(c, c.ebx);  // 004FE74F push ebx
    Push(c, c.ebx);  // 004FE750 push ebx
    c.eax = c.esp + 0x24u;  // 004FE751 lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 004FE755 push 0xD786B4C
    Push(c, c.eax);  // 004FE75A push eax
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 004FE75B mov byte ptr [esp+0x4C], 0x01
    CallAt(c, R32(0x9221C4u), 0x004FE766);  // 004FE760 call [0x009221C4]
    Push(c, c.eax);  // 004FE766 push eax
    CallAt(c, R32(0x922570u), 0x004FE76D);  // 004FE767 call [0x00922570]
    c.esp = c.esp + 0x18u;  // 004FE76D add esp, 0x18
    c.ecx = c.esp + 0x18u;  // 004FE770 lea ecx, [esp+0x18]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 004FE774 mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x004FE77D);  // 004FE778 call 0x0011D640
    c.ebp = 0x1u;  // 004FE77D mov ebp, 0x01
loc_004FE782:
    Push(c, c.ebp);  // 004FE782 push ebp
    c.ecx = c.esp + 0x20u;  // 004FE783 lea ecx, [esp+0x20]
    Push(c, 0x800AD4u);  // 004FE787 push 0x800AD4
    Push(c, c.ecx);  // 004FE78C push ecx
    CallAt(c, 0x0011A7D0, 0x004FE792);  // 004FE78D call 0x0011A7D0
    Push(c, c.ebx);  // 004FE792 push ebx
    Push(c, c.ebx);  // 004FE793 push ebx
    Push(c, c.ebx);  // 004FE794 push ebx
    Push(c, 0xD786B4Cu);  // 004FE795 push 0xD786B4C
    Push(c, c.eax);  // 004FE79A push eax
    W8(c.esp + 0x58u, uint8_t(0x2u));  // 004FE79B mov byte ptr [esp+0x58], 0x02
    CallAt(c, R32(0x9221C4u), 0x004FE7A6);  // 004FE7A0 call [0x009221C4]
    c.esp = c.esp + 0x20u;  // 004FE7A6 add esp, 0x20
    c.ecx = c.esp + 0x1Cu;  // 004FE7A9 lea ecx, [esp+0x1C]
    c.esi = c.eax;  // 004FE7AD mov esi, eax
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 004FE7AF mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x004FE7B8);  // 004FE7B3 call 0x0011D640
    Push(c, c.ebp);  // 004FE7B8 push ebp
    c.edx = c.esp + 0x28u;  // 004FE7B9 lea edx, [esp+0x28]
    Push(c, 0x800AC4u);  // 004FE7BD push 0x800AC4
    Push(c, c.edx);  // 004FE7C2 push edx
    CallAt(c, 0x0011A7D0, 0x004FE7C8);  // 004FE7C3 call 0x0011A7D0
    Push(c, 0x82B1B8u);  // 004FE7C8 push 0x82B1B8
    Push(c, c.eax);  // 004FE7CD push eax
    c.eax = c.esp + 0x34u;  // 004FE7CE lea eax, [esp+0x34]
    Push(c, c.eax);  // 004FE7D2 push eax
    W8(c.esp + 0x50u, uint8_t(0x3u));  // 004FE7D3 mov byte ptr [esp+0x50], 0x03
    CallAt(c, 0x0011EEC0, 0x004FE7DD);  // 004FE7D8 call 0x0011EEC0
    c.esp = c.esp + 0x18u;  // 004FE7DD add esp, 0x18
    Push(c, c.eax);  // 004FE7E0 push eax
    c.ecx = c.esp + 0x14u;  // 004FE7E1 lea ecx, [esp+0x14]
    W8(c.esp + 0x3Cu, uint8_t(0x4u));  // 004FE7E5 mov byte ptr [esp+0x3C], 0x04
    CallAt(c, 0x0011D600, 0x004FE7EF);  // 004FE7EA call 0x0011D600
    c.ecx = c.esp + 0x20u;  // 004FE7EF lea ecx, [esp+0x20]
    W8(c.esp + 0x38u, uint8_t(0x3u));  // 004FE7F3 mov byte ptr [esp+0x38], 0x03
    CallAt(c, 0x0011D640, 0x004FE7FD);  // 004FE7F8 call 0x0011D640
    c.ecx = c.esp + 0x24u;  // 004FE7FD lea ecx, [esp+0x24]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 004FE801 mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x004FE80A);  // 004FE805 call 0x0011D640
    Push(c, c.esi);  // 004FE80A push esi
    CallAt(c, R32(0x922B88u), 0x004FE811);  // 004FE80B call [0x00922B88]
    c.ecx = 0u;  // 004FE811 xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 004FE813 add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 004FE818 setnle cl
    c.eax = c.ecx;  // 004FE81B mov eax, ecx
    if (c.eax == c.ebx) goto loc_004FE8D4;  // 004FE81F jz 0x004FE8D4
loc_004FE825:
    Push(c, c.ebx);  // 004FE825 push ebx
    Push(c, c.esi);  // 004FE826 push esi
    CallAt(c, R32(0x922520u), 0x004FE82D);  // 004FE827 call [0x00922520]
    c.esp = c.esp + 0x8u;  // 004FE82D add esp, 0x08
    Push(c, 0x7F6000u);  // 004FE830 push 0x7F6000
    Push(c, c.ecx);  // 004FE835 push ecx
    c.edi = c.eax;  // 004FE836 mov edi, eax
    c.eax = c.esp;  // 004FE838 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 004FE83A mov [esp+0x34], esp
    W32(c.eax, c.edi);  // 004FE83E mov [eax], edi
    CallAt(c, 0x0011E750, 0x004FE845);  // 004FE840 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 004FE845 add esp, 0x08
    Push(c, 0x82DDA8u);  // 004FE848 push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 004FE84D lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004FE856);  // 004FE851 call 0x0011EB50
    Push(c, c.esi);  // 004FE856 push esi
    W8(c.esp + 0x3Cu, uint8_t(0x5u));  // 004FE857 mov byte ptr [esp+0x3C], 0x05
    CallAt(c, R32(0x922B88u), 0x004FE862);  // 004FE85C call [0x00922B88]
    Push(c, c.eax);  // 004FE862 push eax
    c.edx = c.esp + 0x18u;  // 004FE863 lea edx, [esp+0x18]
    Push(c, c.edx);  // 004FE867 push edx
    c.eax = c.esp + 0x34u;  // 004FE868 lea eax, [esp+0x34]
    Push(c, c.eax);  // 004FE86C push eax
    CallAt(c, 0x0011B1C0, 0x004FE872);  // 004FE86D call 0x0011B1C0
    Push(c, c.ebx);  // 004FE872 push ebx
    Push(c, c.ebx);  // 004FE873 push ebx
    c.ecx = c.esp + 0x30u;  // 004FE874 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 004FE878 push ecx
    Push(c, c.eax);  // 004FE879 push eax
    W8(c.esp + 0x58u, uint8_t(0x6u));  // 004FE87A mov byte ptr [esp+0x58], 0x06
    CallAt(c, R32(0x9221CCu), 0x004FE885);  // 004FE87F call [0x009221CC]
    c.esp = c.esp + 0x20u;  // 004FE885 add esp, 0x20
    if (c.eax == 0xFFFFFFFFu) c.eax = c.ebx;  // 004FE88B cmovz eax, ebx (flags of 004FE888 cmp eax, 0xFFFFFFFF)
    c.ecx = c.esp + 0x28u;  // 004FE88E lea ecx, [esp+0x28]
    W32(c.esp + 0x14u, c.eax);  // 004FE892 mov [esp+0x14], eax
    W8(c.esp + 0x38u, uint8_t(0x5u));  // 004FE896 mov byte ptr [esp+0x38], 0x05
    CallAt(c, 0x0011D640, 0x004FE8A0);  // 004FE89B call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 004FE8A0 lea ecx, [esp+0x18]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 004FE8A4 mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x004FE8AD);  // 004FE8A8 call 0x0011D640
    c.edx = c.esp + 0x14u;  // 004FE8AD lea edx, [esp+0x14]
    Push(c, c.edx);  // 004FE8B1 push edx
    Push(c, c.edi);  // 004FE8B2 push edi
    CallAt(c, R32(0x922688u), 0x004FE8B9);  // 004FE8B3 call [0x00922688]
    Push(c, c.esi);  // 004FE8B9 push esi
    CallAt(c, R32(0x922B88u), 0x004FE8C0);  // 004FE8BA call [0x00922B88]
    c.ecx = 0u;  // 004FE8C0 xor ecx, ecx
    c.esp = c.esp + 0xCu;  // 004FE8C2 add esp, 0x0C
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 004FE8C7 setnle cl
    c.eax = c.ecx;  // 004FE8CA mov eax, ecx
    if (c.eax != c.ebx) goto loc_004FE825;  // 004FE8CE jnz 0x004FE825
loc_004FE8D4:
    c.ebp = c.ebp + 1u;  // 004FE8D4 inc ebp
    if (int32_t(c.ebp) <= int32_t(0x2u)) goto loc_004FE782;  // 004FE8D8 jle 0x004FE782
    Push(c, 0x800AB0u);  // 004FE8DE push 0x800AB0
    c.ecx = c.esp + 0x1Cu;  // 004FE8E3 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004FE8EC);  // 004FE8E7 call 0x0011EB50
    Push(c, c.ebx);  // 004FE8EC push ebx
    Push(c, c.ebx);  // 004FE8ED push ebx
    Push(c, c.ebx);  // 004FE8EE push ebx
    c.edx = c.esp + 0x24u;  // 004FE8EF lea edx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 004FE8F3 push 0xD786B4C
    Push(c, c.edx);  // 004FE8F8 push edx
    W8(c.esp + 0x4Cu, uint8_t(0x7u));  // 004FE8F9 mov byte ptr [esp+0x4C], 0x07
    CallAt(c, R32(0x9221C4u), 0x004FE904);  // 004FE8FE call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004FE904 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 004FE907 lea ecx, [esp+0x18]
    c.esi = c.eax;  // 004FE90B mov esi, eax
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 004FE90D mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x004FE916);  // 004FE911 call 0x0011D640
    Push(c, c.ebx);  // 004FE916 push ebx
    Push(c, c.esi);  // 004FE917 push esi
    CallAt(c, R32(0x922520u), 0x004FE91E);  // 004FE918 call [0x00922520]
    c.esp = c.esp + 0x8u;  // 004FE91E add esp, 0x08
    Push(c, 0x7F6000u);  // 004FE921 push 0x7F6000
    Push(c, c.ecx);  // 004FE926 push ecx
    c.esi = c.eax;  // 004FE927 mov esi, eax
    c.eax = c.esp;  // 004FE929 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 004FE92B mov [esp+0x34], esp
    W32(c.eax, c.esi);  // 004FE92F mov [eax], esi
    CallAt(c, 0x0011E750, 0x004FE936);  // 004FE931 call 0x0011E750
    c.eax = R32(0x921DBCu);  // 004FE936 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x8u;  // 004FE93B add esp, 0x08
    Push(c, 0x800A98u);  // 004FE93E push 0x800A98
    c.ecx = c.esp + 0x1Cu;  // 004FE943 lea ecx, [esp+0x1C]
    W32(c.eax + 0x8A8u, c.esi);  // 004FE947 mov [eax+0x8A8], esi
    CallAt(c, 0x0011EB50, 0x004FE952);  // 004FE94D call 0x0011EB50
    Push(c, c.ebx);  // 004FE952 push ebx
    Push(c, c.ebx);  // 004FE953 push ebx
    Push(c, c.ebx);  // 004FE954 push ebx
    c.ecx = c.esp + 0x24u;  // 004FE955 lea ecx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 004FE959 push 0xD786B4C
    Push(c, c.ecx);  // 004FE95E push ecx
    W8(c.esp + 0x4Cu, uint8_t(0x8u));  // 004FE95F mov byte ptr [esp+0x4C], 0x08
    CallAt(c, R32(0x9221C4u), 0x004FE96A);  // 004FE964 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004FE96A add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 004FE96D lea ecx, [esp+0x18]
    c.esi = c.eax;  // 004FE971 mov esi, eax
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 004FE973 mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x004FE97C);  // 004FE977 call 0x0011D640
    Push(c, 0x83AA58u);  // 004FE97C push 0x83AA58
    Push(c, c.ecx);  // 004FE981 push ecx
    c.eax = c.esp;  // 004FE982 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 004FE984 mov [esp+0x34], esp
    W32(c.eax, c.esi);  // 004FE988 mov [eax], esi
    CallAt(c, 0x0011E750, 0x004FE98F);  // 004FE98A call 0x0011E750
    c.esp = c.esp + 0x8u;  // 004FE98F add esp, 0x08
    Push(c, 0x800A7Cu);  // 004FE992 push 0x800A7C
    c.ecx = c.esp + 0x1Cu;  // 004FE997 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004FE9A0);  // 004FE99B call 0x0011EB50
    Push(c, c.ebx);  // 004FE9A0 push ebx
    Push(c, c.ebx);  // 004FE9A1 push ebx
    Push(c, c.ebx);  // 004FE9A2 push ebx
    c.edx = c.esp + 0x24u;  // 004FE9A3 lea edx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 004FE9A7 push 0xD786B4C
    Push(c, c.edx);  // 004FE9AC push edx
    W8(c.esp + 0x4Cu, uint8_t(0x9u));  // 004FE9AD mov byte ptr [esp+0x4C], 0x09
    CallAt(c, R32(0x9221C4u), 0x004FE9B8);  // 004FE9B2 call [0x009221C4]
    c.ebp = c.eax;  // 004FE9B8 mov ebp, eax
    c.esp = c.esp + 0x14u;  // 004FE9BA add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 004FE9BD lea ecx, [esp+0x18]
    W32(c.esp + 0x1Cu, c.ebp);  // 004FE9C1 mov [esp+0x1C], ebp
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 004FE9C5 mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x004FE9CE);  // 004FE9C9 call 0x0011D640
    Push(c, c.ebp);  // 004FE9CE push ebp
    c.esi = 0u;  // 004FE9CF xor esi, esi
    CallAt(c, R32(0x922B88u), 0x004FE9D7);  // 004FE9D1 call [0x00922B88]
    c.ecx = 0u;  // 004FE9D7 xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 004FE9D9 add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 004FE9DE setnle cl
    c.eax = c.ecx;  // 004FE9E1 mov eax, ecx
    if (c.eax == c.ebx) goto loc_004FEB3A;  // 004FE9E5 jz 0x004FEB3A
    goto loc_004FE9F1;  // 004FE9EB jmp 0x004FE9F1
loc_004FE9ED:
    c.esi = R32(c.esp + 0x28u);  // 004FE9ED mov esi, [esp+0x28]
loc_004FE9F1:
    Push(c, 0x800A68u);  // 004FE9F1 push 0x800A68
    c.ecx = c.esp + 0x14u;  // 004FE9F6 lea ecx, [esp+0x14]
    CallAt(c, 0x0011DD20, 0x004FE9FF);  // 004FE9FA call 0x0011DD20
    Push(c, c.esi);  // 004FE9FF push esi
    c.ecx = c.esp + 0x14u;  // 004FEA00 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EC30, 0x004FEA09);  // 004FEA04 call 0x0011EC30
    Push(c, c.ebx);  // 004FEA09 push ebx
    Push(c, c.ebp);  // 004FEA0A push ebp
    CallAt(c, R32(0x922520u), 0x004FEA11);  // 004FEA0B call [0x00922520]
    c.esp = c.esp + 0x8u;  // 004FEA11 add esp, 0x08
    c.edi = c.eax;  // 004FEA14 mov edi, eax
    Push(c, 0x7F6000u);  // 004FEA16 push 0x7F6000
    Push(c, c.ecx);  // 004FEA1B push ecx
    c.eax = c.esp;  // 004FEA1C mov eax, esp
    W32(c.esp + 0x28u, c.edi);  // 004FEA1E mov [esp+0x28], edi
    W32(c.esp + 0x34u, c.esp);  // 004FEA22 mov [esp+0x34], esp
    W32(c.eax, c.edi);  // 004FEA26 mov [eax], edi
    CallAt(c, 0x0011E750, 0x004FEA2D);  // 004FEA28 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 004FEA2D add esp, 0x08
    c.esi = c.esi + 1u;  // 004FEA30 inc esi
    Push(c, 0x82DDA8u);  // 004FEA31 push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 004FEA36 lea ecx, [esp+0x1C]
    W32(c.esp + 0x2Cu, c.esi);  // 004FEA3A mov [esp+0x2C], esi
    CallAt(c, 0x0011EB50, 0x004FEA43);  // 004FEA3E call 0x0011EB50
    Push(c, c.ebx);  // 004FEA43 push ebx
    Push(c, c.ebx);  // 004FEA44 push ebx
    c.edx = c.esp + 0x20u;  // 004FEA45 lea edx, [esp+0x20]
    Push(c, c.edx);  // 004FEA49 push edx
    c.eax = c.esp + 0x1Cu;  // 004FEA4A lea eax, [esp+0x1C]
    Push(c, c.eax);  // 004FEA4E push eax
    W8(c.esp + 0x48u, uint8_t(0xAu));  // 004FEA4F mov byte ptr [esp+0x48], 0x0A
    CallAt(c, R32(0x9221CCu), 0x004FEA5A);  // 004FEA54 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 004FEA5A add esp, 0x10
    if (c.eax == 0xFFFFFFFFu) c.eax = c.ebx;  // 004FEA60 cmovz eax, ebx (flags of 004FEA5D cmp eax, 0xFFFFFFFF)
    c.ecx = c.esp + 0x18u;  // 004FEA63 lea ecx, [esp+0x18]
    W32(c.esp + 0x14u, c.eax);  // 004FEA67 mov [esp+0x14], eax
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 004FEA6B mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x004FEA74);  // 004FEA6F call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 004FEA74 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 004FEA78 push ecx
    Push(c, c.edi);  // 004FEA79 push edi
    CallAt(c, R32(0x922688u), 0x004FEA80);  // 004FEA7A call [0x00922688]
    Push(c, c.ebx);  // 004FEA80 push ebx
    Push(c, c.edi);  // 004FEA81 push edi
    CallAt(c, R32(0x922DF4u), 0x004FEA88);  // 004FEA82 call [0x00922DF4]
    c.esi = R32(0x921DBCu);  // 004FEA88 mov esi, [0x00921DBC]
    c.eax = R32(c.esi + 0x858u);  // 004FEA8E mov eax, [esi+0x858]
    c.ecx = R32(c.esi + 0x854u);  // 004FEA94 mov ecx, [esi+0x854]
    c.esi = c.esi + 0x850u;  // 004FEA9A add esi, 0x850
    c.esp = c.esp + 0x10u;  // 004FEAA0 add esp, 0x10
    if (c.eax < c.ecx) goto loc_004FEB10;  // 004FEAA5 jb 0x004FEB10
    c.eax = c.eax + 0x4u;  // 004FEAA7 add eax, 0x04
    c.ebp = c.eax * 4;  // 004FEAAA lea ebp, [eax*4]
    Push(c, 0x4u);  // 004FEAB1 push 0x04
    Push(c, c.ebp);  // 004FEAB3 push ebp
    W32(c.esp + 0x2Cu, c.eax);  // 004FEAB4 mov [esp+0x2C], eax
    CallAt(c, 0x002FB3D0, 0x004FEABD);  // 004FEAB8 call 0x002FB3D0
    c.edi = c.eax;  // 004FEABD mov edi, eax
    c.ebp = c.ebp + c.edi;  // 004FEABF add ebp, edi
    c.esp = c.esp + 0x8u;  // 004FEAC1 add esp, 0x08
    if (c.edi == c.ebp) goto loc_004FEAD5;  // 004FEAC6 jz 0x004FEAD5
loc_004FEAC8:
    if (c.eax != c.ebx) {  // 004FEACA jz 0x004FEACE
        W32(c.eax, c.ebx);  // 004FEACC mov [eax], ebx
    }
    c.eax = c.eax + 0x4u;  // 004FEACE add eax, 0x04
    if (c.eax != c.ebp) goto loc_004FEAC8;  // 004FEAD3 jnz 0x004FEAC8
loc_004FEAD5:
    c.ecx = R32(c.esi + 0x8u);  // 004FEAD5 mov ecx, [esi+0x08]
    c.eax = 0u;  // 004FEAD8 xor eax, eax
    if (c.ecx <= c.ebx) goto loc_004FEAF0;  // 004FEADC jbe 0x004FEAF0
    c.edi = c.edi;  // 004FEADE mov edi, edi
loc_004FEAE0:
    c.edx = R32(c.esi);  // 004FEAE0 mov edx, [esi]
    c.ecx = R32(c.edx + c.eax * 4);  // 004FEAE2 mov ecx, [edx+eax*4]
    W32(c.edi + c.eax * 4, c.ecx);  // 004FEAE5 mov [edi+eax*4], ecx
    c.ecx = R32(c.esi + 0x8u);  // 004FEAE8 mov ecx, [esi+0x08]
    c.eax = c.eax + 1u;  // 004FEAEB inc eax
    if (c.eax < c.ecx) goto loc_004FEAE0;  // 004FEAEE jb 0x004FEAE0
loc_004FEAF0:
    c.eax = R32(c.esi);  // 004FEAF0 mov eax, [esi]
    if (c.eax != c.ebx) {  // 004FEAF4 jz 0x004FEAFF
        Push(c, c.eax);  // 004FEAF6 push eax
        CallAt(c, 0x002F5E10, 0x004FEAFC);  // 004FEAF7 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004FEAFC add esp, 0x04
    }
    c.edx = R32(c.esp + 0x24u);  // 004FEAFF mov edx, [esp+0x24]
    c.ebp = R32(c.esp + 0x1Cu);  // 004FEB03 mov ebp, [esp+0x1C]
    W32(c.esi, c.edi);  // 004FEB07 mov [esi], edi
    c.edi = R32(c.esp + 0x20u);  // 004FEB09 mov edi, [esp+0x20]
    W32(c.esi + 0x4u, c.edx);  // 004FEB0D mov [esi+0x04], edx
loc_004FEB10:
    c.eax = R32(c.esi + 0x8u);  // 004FEB10 mov eax, [esi+0x08]
    c.ecx = R32(c.esi);  // 004FEB13 mov ecx, [esi]
    W32(c.ecx + c.eax * 4, c.edi);  // 004FEB15 mov [ecx+eax*4], edi
    c.ecx = R32(c.esi + 0x8u);  // 004FEB18 mov ecx, [esi+0x08]
    c.ecx = c.ecx + 1u;  // 004FEB1B inc ecx
    Push(c, c.ebp);  // 004FEB1C push ebp
    W32(c.esi + 0x8u, c.ecx);  // 004FEB1D mov [esi+0x08], ecx
    CallAt(c, R32(0x922B88u), 0x004FEB26);  // 004FEB20 call [0x00922B88]
    c.edx = 0u;  // 004FEB26 xor edx, edx
    c.esp = c.esp + 0x4u;  // 004FEB28 add esp, 0x04
    SetLow8(c.edx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 004FEB2D setnle dl
    c.eax = c.edx;  // 004FEB30 mov eax, edx
    if (c.eax != c.ebx) goto loc_004FE9ED;  // 004FEB34 jnz 0x004FE9ED
loc_004FEB3A:
    c.ecx = c.esp + 0x10u;  // 004FEB3A lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 004FEB3E mov dword ptr [esp+0x38], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004FEB4B);  // 004FEB46 call 0x0011D640
    c.ecx = R32(c.esp + 0x30u);  // 004FEB4B mov ecx, [esp+0x30]
    c.edi = Pop(c);  // 004FEB4F pop edi
    c.esi = Pop(c);  // 004FEB50 pop esi
    c.ebp = Pop(c);  // 004FEB51 pop ebp
    W32(c.fs_base, c.ecx);  // 004FEB52 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004FEB59 pop ebx
    c.esp = c.esp + 0x2Cu;  // 004FEB5A add esp, 0x2C
    return Ret(c);  // 004FEB5D ret
}

// BroLvl_kasserine_pass_Event9PanzerIV_WaitLoop_505A80 (00505A80): the texts targetname, e9_panzeriv_path_early, panzeriv, e9_panzeriv_poo, v_panzeriv_desert_lean, e9_panzeriv_path; calls ScriptString_FromText, ScrArray_AppendList, ScriptString_Release, DynArray_ReserveIntNeg1_PROLOGUE, Scr_Wait, ScrField_Slot_D6EAFAD9, ScriptString_SetText, DynArray_PushBack, Scr_WaitTill, ScriptString_Copy, ScrField_Default_2F68C7A5, DynArray_Resize, Scr_Free; the script interface's 0x922AF8, 0x922AF0, 0x9222FC, 0x922234, 0x922B94, 0x922928, 0x92216C, 0x92287C, 0x922880, 0x922230; a loop; an SEH frame
void BroLvl_kasserine_pass_Event9PanzerIV_WaitLoop_505A80(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00505A80 push 0xFFFFFFFF
    Push(c, 0x3476ADu);  // 00505A82 push 0x3476AD
    c.eax = R32(c.fs_base);  // 00505A87 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00505A8D push eax
    W32(c.fs_base, c.esp);  // 00505A8E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x60u;  // 00505A95 sub esp, 0x60
    Push(c, c.ebx);  // 00505A98 push ebx
    Push(c, c.ebp);  // 00505A99 push ebp
    Push(c, c.esi);  // 00505A9A push esi
    Push(c, c.edi);  // 00505A9B push edi
    c.edi = 0u;  // 00505A9C xor edi, edi
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 00505A9E mov dword ptr [esp+0x10], 0xFFFFFFFF
    W32(c.esp + 0x28u, c.edi);  // 00505AA6 mov [esp+0x28], edi
    W32(c.esp + 0x2Cu, c.edi);  // 00505AAA mov [esp+0x2C], edi
    W32(c.esp + 0x30u, c.edi);  // 00505AAE mov [esp+0x30], edi
    Push(c, 0x82DDA8u);  // 00505AB2 push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 00505AB7 lea ecx, [esp+0x1C]
    W32(c.esp + 0x7Cu, c.edi);  // 00505ABB mov [esp+0x7C], edi
    CallAt(c, 0x0011EB50, 0x00505AC4);  // 00505ABF call 0x0011EB50
    Push(c, 0x8011ECu);  // 00505AC4 push 0x8011EC
    c.ecx = c.esp + 0x18u;  // 00505AC9 lea ecx, [esp+0x18]
    W8(c.esp + 0x7Cu, uint8_t(0x1u));  // 00505ACD mov byte ptr [esp+0x7C], 0x01
    CallAt(c, 0x0011EB50, 0x00505AD7);  // 00505AD2 call 0x0011EB50
    c.eax = c.esp + 0x28u;  // 00505AD7 lea eax, [esp+0x28]
    Push(c, c.eax);  // 00505ADB push eax
    c.ecx = c.esp + 0x1Cu;  // 00505ADC lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00505AE0 push ecx
    c.edx = c.esp + 0x1Cu;  // 00505AE1 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00505AE5 push edx
    W8(c.esp + 0x84u, uint8_t(0x2u));  // 00505AE6 mov byte ptr [esp+0x84], 0x02
    CallAt(c, 0x0011F320, 0x00505AF3);  // 00505AEE call 0x0011F320
    c.esp = c.esp + 0xCu;  // 00505AF3 add esp, 0x0C
    c.ecx = c.esp + 0x14u;  // 00505AF6 lea ecx, [esp+0x14]
    W8(c.esp + 0x78u, uint8_t(0x1u));  // 00505AFA mov byte ptr [esp+0x78], 0x01
    CallAt(c, 0x0011D640, 0x00505B04);  // 00505AFF call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 00505B04 lea ecx, [esp+0x18]
    W8(c.esp + 0x78u, uint8_t(0x0u));  // 00505B08 mov byte ptr [esp+0x78], 0x00
    CallAt(c, 0x0011D640, 0x00505B12);  // 00505B0D call 0x0011D640
    c.ecx = R32(c.esp + 0x30u);  // 00505B12 mov ecx, [esp+0x30]
    c.eax = 0u;  // 00505B16 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.edi)) ? 1u : 0u);  // 00505B1A setnle al
    if (c.eax == c.edi) goto loc_00505CFA;  // 00505B1F jz 0x00505CFA
    SetLow8(c.ebx, 0x3u);  // 00505B25 mov bl, 0x03
    c.ebp = 0x1566C0u;  // 00505B27 mov ebp, 0x1566C0
    c.esp = c.esp;  // 00505B2C lea esp, [esp]
loc_00505B30:
    if (c.edi < c.ecx) {  // 00505B32 jnb 0x00505B3D
        c.eax = R32(c.esp + 0x28u);  // 00505B34 mov eax, [esp+0x28]
        c.eax = c.eax + c.edi * 4;  // 00505B38 lea eax, [eax+edi*4]
        goto loc_00505B55;  // 00505B3B jmp 0x00505B55
    }
    c.eax = c.edi + 0x1u;  // 00505B3D lea eax, [edi+0x01]
    c.ecx = c.eax + 0x3u;  // 00505B40 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 00505B43 push ecx
    Push(c, c.eax);  // 00505B44 push eax
    c.ecx = c.esp + 0x30u;  // 00505B45 lea ecx, [esp+0x30]
    CallAt(c, 0x0045C4A0, 0x00505B4E);  // 00505B49 call 0x0045C4A0
    c.edx = R32(c.esp + 0x28u);  // 00505B4E mov edx, [esp+0x28]
    c.eax = c.edx + c.edi * 4;  // 00505B52 lea eax, [edx+edi*4]
loc_00505B55:
    c.eax = R32(c.eax);  // 00505B55 mov eax, [eax]
    Push(c, 0x7F755Cu);  // 00505B57 push 0x7F755C
    c.ecx = c.esp + 0x20u;  // 00505B5C lea ecx, [esp+0x20]
    W32(c.esp + 0x14u, c.eax);  // 00505B60 mov [esp+0x14], eax
    CallAt(c, 0x0011EB50, 0x00505B69);  // 00505B64 call 0x0011EB50
    Push(c, 0x8011DCu);  // 00505B69 push 0x8011DC
    c.ecx = c.esp + 0x18u;  // 00505B6E lea ecx, [esp+0x18]
    W8(c.esp + 0x7Cu, uint8_t((c.ebx & 0xFF)));  // 00505B72 mov byte ptr [esp+0x7C], bl
    CallAt(c, 0x0011EB50, 0x00505B7B);  // 00505B76 call 0x0011EB50
    Push(c, 0x8011C4u);  // 00505B7B push 0x8011C4
    c.ecx = c.esp + 0x1Cu;  // 00505B80 lea ecx, [esp+0x1C]
    W8(c.esp + 0x7Cu, uint8_t(0x4u));  // 00505B84 mov byte ptr [esp+0x7C], 0x04
    CallAt(c, 0x0011EB50, 0x00505B8E);  // 00505B89 call 0x0011EB50
    c.ecx = R32(c.esp + 0x10u);  // 00505B8E mov ecx, [esp+0x10]
    Push(c, c.ecx);  // 00505B92 push ecx
    c.edx = c.esp + 0x50u;  // 00505B93 lea edx, [esp+0x50]
    Push(c, c.edx);  // 00505B97 push edx
    W8(c.esp + 0x80u, uint8_t(0x5u));  // 00505B98 mov byte ptr [esp+0x80], 0x05
    CallAt(c, R32(0x922AF8u), 0x00505BA6);  // 00505BA0 call [0x00922AF8]
    c.ecx = R32(c.eax);  // 00505BA6 mov ecx, [eax]
    W32(c.esp + 0x3Cu, c.ecx);  // 00505BA8 mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x4u);  // 00505BAC mov edx, [eax+0x04]
    c.ecx = R32(c.esp + 0x18u);  // 00505BAF mov ecx, [esp+0x18]
    W32(c.esp + 0x40u, c.edx);  // 00505BB3 mov [esp+0x40], edx
    c.eax = R32(c.eax + 0x8u);  // 00505BB7 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 00505BBA push ecx
    c.edx = c.esp + 0x64u;  // 00505BBB lea edx, [esp+0x64]
    Push(c, c.edx);  // 00505BBF push edx
    W32(c.esp + 0x4Cu, c.eax);  // 00505BC0 mov [esp+0x4C], eax
    CallAt(c, R32(0x922AF0u), 0x00505BCA);  // 00505BC4 call [0x00922AF0]
    c.ecx = R32(c.eax);  // 00505BCA mov ecx, [eax]
    W32(c.esp + 0x50u, c.ecx);  // 00505BCC mov [esp+0x50], ecx
    c.edx = R32(c.eax + 0x4u);  // 00505BD0 mov edx, [eax+0x04]
    c.ecx = R32(0x921DBCu);  // 00505BD3 mov ecx, [0x00921DBC]
    W32(c.esp + 0x54u, c.edx);  // 00505BD9 mov [esp+0x54], edx
    c.eax = R32(c.eax + 0x8u);  // 00505BDD mov eax, [eax+0x08]
    W32(c.esp + 0x58u, c.eax);  // 00505BE0 mov [esp+0x58], eax
    c.eax = R32(c.ecx + 0x844u);  // 00505BE4 mov eax, [ecx+0x844]
    Push(c, c.eax);  // 00505BEA push eax
    c.edx = c.esp + 0x48u;  // 00505BEB lea edx, [esp+0x48]
    Push(c, c.edx);  // 00505BEF push edx
    c.eax = c.esp + 0x58u;  // 00505BF0 lea eax, [esp+0x58]
    Push(c, c.eax);  // 00505BF4 push eax
    c.ecx = c.esp + 0x38u;  // 00505BF5 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 00505BF9 push ecx
    c.edx = c.esp + 0x34u;  // 00505BFA lea edx, [esp+0x34]
    Push(c, c.edx);  // 00505BFE push edx
    c.eax = c.esp + 0x3Cu;  // 00505BFF lea eax, [esp+0x3C]
    Push(c, c.eax);  // 00505C03 push eax
    CallAt(c, R32(0x9222FCu), 0x00505C0A);  // 00505C04 call [0x009222FC]
    c.esi = c.eax;  // 00505C0A mov esi, eax
    c.esp = c.esp + 0x28u;  // 00505C0C add esp, 0x28
    c.ecx = c.esp + 0x18u;  // 00505C0F lea ecx, [esp+0x18]
    W32(c.esp + 0x20u, c.esi);  // 00505C13 mov [esp+0x20], esi
    W8(c.esp + 0x78u, uint8_t(0x4u));  // 00505C17 mov byte ptr [esp+0x78], 0x04
    CallAt(c, 0x0011D640, 0x00505C21);  // 00505C1C call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00505C21 lea ecx, [esp+0x14]
    W8(c.esp + 0x78u, uint8_t((c.ebx & 0xFF)));  // 00505C25 mov byte ptr [esp+0x78], bl
    CallAt(c, 0x0011D640, 0x00505C2E);  // 00505C29 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 00505C2E lea ecx, [esp+0x1C]
    W8(c.esp + 0x78u, uint8_t(0x0u));  // 00505C32 mov byte ptr [esp+0x78], 0x00
    CallAt(c, 0x0011D640, 0x00505C3C);  // 00505C37 call 0x0011D640
    Push(c, 0x0u);  // 00505C3C push 0x00
    CallAt(c, 0x0011E4F0, 0x00505C43);  // 00505C3E call 0x0011E4F0
    Push(c, 0x5DCu);  // 00505C43 push 0x5DC
    Push(c, 0x3E8u);  // 00505C48 push 0x3E8
    CallAt(c, R32(0x922234u), 0x00505C53);  // 00505C4D call [0x00922234]
    Push(c, c.eax);  // 00505C53 push eax
    Push(c, c.esi);  // 00505C54 push esi
    CallAt(c, R32(0x922B94u), 0x00505C5B);  // 00505C55 call [0x00922B94]
    Push(c, 0xCu);  // 00505C5B push 0x0C
    CallAt(c, R32(0x922928u), 0x00505C63);  // 00505C5D call [0x00922928]
    c.esp = c.esp + 0x18u;  // 00505C63 add esp, 0x18
    if (c.eax != 0) {  // 00505C68 jz 0x00505C78
        W32(c.eax, 0x7F5BA0u);  // 00505C6A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.ebp);  // 00505C70 mov [eax+0x04], ebp
        W32(c.eax + 0x8u, c.esi);  // 00505C73 mov [eax+0x08], esi
        goto loc_00505C7A;  // 00505C76 jmp 0x00505C7A
    }
    c.eax = 0u;  // 00505C78 xor eax, eax
loc_00505C7A:
    Push(c, 0x0u);  // 00505C7A push 0x00
    Push(c, c.eax);  // 00505C7C push eax
    Push(c, c.esi);  // 00505C7D push esi
    Push(c, 0x0u);  // 00505C7E push 0x00
    Push(c, 0x0u);  // 00505C80 push 0x00
    Push(c, 0x0u);  // 00505C82 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00505C8A);  // 00505C84 call [0x0092216C]
    Push(c, 0x0u);  // 00505C8A push 0x00
    CallAt(c, 0x0011E4F0, 0x00505C91);  // 00505C8C call 0x0011E4F0
    c.ecx = c.esp + 0x2Cu;  // 00505C91 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 00505C95 push ecx
    Push(c, c.esi);  // 00505C96 push esi
    CallAt(c, R32(0x92287Cu), 0x00505C9D);  // 00505C97 call [0x0092287C]
    Push(c, 0x3DCCCCCDu);  // 00505C9D push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x00505CA7);  // 00505CA2 call 0x0011E4F0
    Push(c, c.esi);  // 00505CA7 push esi
    CallAt(c, R32(0x922880u), 0x00505CAE);  // 00505CA8 call [0x00922880]
    c.esp = c.esp + 0x2Cu;  // 00505CAE add esp, 0x2C
    Push(c, 0x8011C4u);  // 00505CB1 push 0x8011C4
    Push(c, c.ecx);  // 00505CB6 push ecx
    c.eax = c.esp;  // 00505CB7 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00505CB9 mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 00505CBD mov [eax], esi
    CallAt(c, 0x0012CF80, 0x00505CC4);  // 00505CBF call 0x0012CF80
    c.esp = c.esp + 0x4u;  // 00505CC4 add esp, 0x04
    c.ecx = c.eax;  // 00505CC7 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00505CCE);  // 00505CC9 call 0x0011DD20
    c.ecx = R32(0x921DBCu);  // 00505CCE mov ecx, [0x00921DBC]
    c.edx = c.esp + 0x20u;  // 00505CD4 lea edx, [esp+0x20]
    c.ecx = c.ecx + 0x89Cu;  // 00505CD8 add ecx, 0x89C
    Push(c, c.edx);  // 00505CDE push edx
    CallAt(c, 0x00015B50, 0x00505CE4);  // 00505CDF call 0x00015B50
    c.ecx = R32(c.esp + 0x30u);  // 00505CE4 mov ecx, [esp+0x30]
    c.edi = c.edi + 1u;  // 00505CE8 inc edi
    c.eax = 0u;  // 00505CE9 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(c.ecx)) ? 1u : 0u);  // 00505CED setl al
    if (c.eax != 0) goto loc_00505B30;  // 00505CF2 jnz 0x00505B30
    c.edi = 0u;  // 00505CF8 xor edi, edi
loc_00505CFA:
    c.ecx = R32(0x921DBCu);  // 00505CFA mov ecx, [0x00921DBC]
    if (c.ecx != c.edi) {  // 00505D02 jz 0x00505D09
        c.ecx = c.ecx + 0x4u;  // 00505D04 add ecx, 0x04
        goto loc_00505D0B;  // 00505D07 jmp 0x00505D0B
    }
    c.ecx = 0u;  // 00505D09 xor ecx, ecx
loc_00505D0B:
    c.eax = 0x9FC70364u;  // 00505D0B mov eax, 0x9FC70364
    Push(c, c.eax);  // 00505D10 push eax
    Push(c, c.ecx);  // 00505D11 push ecx
    c.ecx = R32(c.ecx);  // 00505D12 mov ecx, [ecx]
    c.eax = c.esp;  // 00505D14 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00505D16 mov [esp+0x2C], esp
    W32(c.eax, c.ecx);  // 00505D1A mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00505D21);  // 00505D1C call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00505D21 add esp, 0x08
    Push(c, 0x82DDA8u);  // 00505D24 push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 00505D29 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00505D32);  // 00505D2D call 0x0011EB50
    SetLow8(c.ebx, 0x6u);  // 00505D32 mov bl, 0x06
    Push(c, 0x8011B0u);  // 00505D34 push 0x8011B0
    c.ecx = c.esp + 0x20u;  // 00505D39 lea ecx, [esp+0x20]
    W8(c.esp + 0x7Cu, uint8_t((c.ebx & 0xFF)));  // 00505D3D mov byte ptr [esp+0x7C], bl
    CallAt(c, 0x0011EB50, 0x00505D46);  // 00505D41 call 0x0011EB50
    c.edx = c.esp + 0x28u;  // 00505D46 lea edx, [esp+0x28]
    Push(c, c.edx);  // 00505D4A push edx
    c.eax = c.esp + 0x1Cu;  // 00505D4B lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00505D4F push eax
    c.ecx = c.esp + 0x24u;  // 00505D50 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00505D54 push ecx
    W8(c.esp + 0x84u, uint8_t(0x7u));  // 00505D55 mov byte ptr [esp+0x84], 0x07
    CallAt(c, 0x0011F320, 0x00505D62);  // 00505D5D call 0x0011F320
    c.esp = c.esp + 0xCu;  // 00505D62 add esp, 0x0C
    c.ecx = c.esp + 0x1Cu;  // 00505D65 lea ecx, [esp+0x1C]
    W8(c.esp + 0x78u, uint8_t((c.ebx & 0xFF)));  // 00505D69 mov byte ptr [esp+0x78], bl
    CallAt(c, 0x0011D640, 0x00505D72);  // 00505D6D call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 00505D72 lea ecx, [esp+0x18]
    W8(c.esp + 0x78u, uint8_t(0x0u));  // 00505D76 mov byte ptr [esp+0x78], 0x00
    CallAt(c, 0x0011D640, 0x00505D80);  // 00505D7B call 0x0011D640
    W32(c.esp + 0x34u, c.edi);  // 00505D80 mov [esp+0x34], edi
    W32(c.esp + 0x38u, c.edi);  // 00505D84 mov [esp+0x38], edi
    W32(c.esp + 0x3Cu, c.edi);  // 00505D88 mov [esp+0x3C], edi
    c.eax = R32(c.esp + 0x30u);  // 00505D8C mov eax, [esp+0x30]
    c.ecx = 0u;  // 00505D90 xor ecx, ecx
    c.ebp = 0u;  // 00505D92 xor ebp, ebp
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.edi)) ? 1u : 0u);  // 00505D96 setnle cl
    SetLow8(c.ebx, 0x8u);  // 00505D99 mov bl, 0x08
    W8(c.esp + 0x78u, uint8_t((c.ebx & 0xFF)));  // 00505D9B mov byte ptr [esp+0x78], bl
    if (c.ecx == c.edi) goto loc_00505F8D;  // 00505DA1 jz 0x00505F8D
loc_00505DA7:
    if (c.ebp >= c.eax) {  // 00505DA9 jb 0x00505DBC
        c.eax = c.ebp + 0x1u;  // 00505DAB lea eax, [ebp+0x01]
        c.ecx = c.eax + 0x3u;  // 00505DAE lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 00505DB1 push ecx
        Push(c, c.eax);  // 00505DB2 push eax
        c.ecx = c.esp + 0x30u;  // 00505DB3 lea ecx, [esp+0x30]
        CallAt(c, 0x0045C4A0, 0x00505DBC);  // 00505DB7 call 0x0045C4A0
    }
    c.edx = R32(c.esp + 0x28u);  // 00505DBC mov edx, [esp+0x28]
    c.eax = c.edx + c.ebp * 4;  // 00505DC0 lea eax, [edx+ebp*4]
    c.eax = R32(c.eax);  // 00505DC3 mov eax, [eax]
    Push(c, 0x7F755Cu);  // 00505DC5 push 0x7F755C
    c.ecx = c.esp + 0x18u;  // 00505DCA lea ecx, [esp+0x18]
    W32(c.esp + 0x14u, c.eax);  // 00505DCE mov [esp+0x14], eax
    CallAt(c, 0x0011EB50, 0x00505DD7);  // 00505DD2 call 0x0011EB50
    Push(c, 0x8011DCu);  // 00505DD7 push 0x8011DC
    c.ecx = c.esp + 0x1Cu;  // 00505DDC lea ecx, [esp+0x1C]
    W8(c.esp + 0x7Cu, uint8_t(0x9u));  // 00505DE0 mov byte ptr [esp+0x7C], 0x09
    CallAt(c, 0x0011EB50, 0x00505DEA);  // 00505DE5 call 0x0011EB50
    Push(c, 0x8011C4u);  // 00505DEA push 0x8011C4
    c.ecx = c.esp + 0x20u;  // 00505DEF lea ecx, [esp+0x20]
    W8(c.esp + 0x7Cu, uint8_t(0xAu));  // 00505DF3 mov byte ptr [esp+0x7C], 0x0A
    CallAt(c, 0x0011EB50, 0x00505DFD);  // 00505DF8 call 0x0011EB50
    c.ecx = R32(c.esp + 0x10u);  // 00505DFD mov ecx, [esp+0x10]
    Push(c, c.ecx);  // 00505E01 push ecx
    c.edx = c.esp + 0x5Cu;  // 00505E02 lea edx, [esp+0x5C]
    Push(c, c.edx);  // 00505E06 push edx
    W8(c.esp + 0x80u, uint8_t(0xBu));  // 00505E07 mov byte ptr [esp+0x80], 0x0B
    CallAt(c, R32(0x922AF8u), 0x00505E15);  // 00505E0F call [0x00922AF8]
    c.ecx = R32(c.eax);  // 00505E15 mov ecx, [eax]
    W32(c.esp + 0x48u, c.ecx);  // 00505E17 mov [esp+0x48], ecx
    c.edx = R32(c.eax + 0x4u);  // 00505E1B mov edx, [eax+0x04]
    c.ecx = R32(c.esp + 0x18u);  // 00505E1E mov ecx, [esp+0x18]
    W32(c.esp + 0x4Cu, c.edx);  // 00505E22 mov [esp+0x4C], edx
    c.eax = R32(c.eax + 0x8u);  // 00505E26 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 00505E29 push ecx
    c.edx = c.esp + 0x70u;  // 00505E2A lea edx, [esp+0x70]
    Push(c, c.edx);  // 00505E2E push edx
    W32(c.esp + 0x58u, c.eax);  // 00505E2F mov [esp+0x58], eax
    CallAt(c, R32(0x922AF0u), 0x00505E39);  // 00505E33 call [0x00922AF0]
    c.ecx = R32(c.eax);  // 00505E39 mov ecx, [eax]
    W32(c.esp + 0x5Cu, c.ecx);  // 00505E3B mov [esp+0x5C], ecx
    c.edx = R32(c.eax + 0x4u);  // 00505E3F mov edx, [eax+0x04]
    c.ecx = R32(0x921DBCu);  // 00505E42 mov ecx, [0x00921DBC]
    W32(c.esp + 0x60u, c.edx);  // 00505E48 mov [esp+0x60], edx
    c.eax = R32(c.eax + 0x8u);  // 00505E4C mov eax, [eax+0x08]
    W32(c.esp + 0x64u, c.eax);  // 00505E4F mov [esp+0x64], eax
    c.eax = R32(c.ecx + 0x844u);  // 00505E53 mov eax, [ecx+0x844]
    Push(c, c.eax);  // 00505E59 push eax
    c.edx = c.esp + 0x54u;  // 00505E5A lea edx, [esp+0x54]
    Push(c, c.edx);  // 00505E5E push edx
    c.eax = c.esp + 0x64u;  // 00505E5F lea eax, [esp+0x64]
    Push(c, c.eax);  // 00505E63 push eax
    c.ecx = c.esp + 0x30u;  // 00505E64 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 00505E68 push ecx
    c.edx = c.esp + 0x38u;  // 00505E69 lea edx, [esp+0x38]
    Push(c, c.edx);  // 00505E6D push edx
    c.eax = c.esp + 0x40u;  // 00505E6E lea eax, [esp+0x40]
    Push(c, c.eax);  // 00505E72 push eax
    CallAt(c, R32(0x9222FCu), 0x00505E79);  // 00505E73 call [0x009222FC]
    c.esi = c.eax;  // 00505E79 mov esi, eax
    c.esp = c.esp + 0x28u;  // 00505E7B add esp, 0x28
    c.ecx = c.esp + 0x1Cu;  // 00505E7E lea ecx, [esp+0x1C]
    W32(c.esp + 0x20u, c.esi);  // 00505E82 mov [esp+0x20], esi
    W8(c.esp + 0x78u, uint8_t(0xAu));  // 00505E86 mov byte ptr [esp+0x78], 0x0A
    CallAt(c, 0x0011D640, 0x00505E90);  // 00505E8B call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 00505E90 lea ecx, [esp+0x18]
    W8(c.esp + 0x78u, uint8_t(0x9u));  // 00505E94 mov byte ptr [esp+0x78], 0x09
    CallAt(c, 0x0011D640, 0x00505E9E);  // 00505E99 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00505E9E lea ecx, [esp+0x14]
    W8(c.esp + 0x78u, uint8_t((c.ebx & 0xFF)));  // 00505EA2 mov byte ptr [esp+0x78], bl
    CallAt(c, 0x0011D640, 0x00505EAB);  // 00505EA6 call 0x0011D640
    Push(c, 0x5DCu);  // 00505EAB push 0x5DC
    Push(c, 0x3E8u);  // 00505EB0 push 0x3E8
    CallAt(c, R32(0x922234u), 0x00505EBB);  // 00505EB5 call [0x00922234]
    Push(c, c.eax);  // 00505EBB push eax
    Push(c, c.esi);  // 00505EBC push esi
    CallAt(c, R32(0x922B94u), 0x00505EC3);  // 00505EBD call [0x00922B94]
    Push(c, 0x0u);  // 00505EC3 push 0x00
    CallAt(c, 0x0011E4F0, 0x00505ECA);  // 00505EC5 call 0x0011E4F0
    Push(c, 0x10u);  // 00505ECA push 0x10
    CallAt(c, R32(0x922928u), 0x00505ED2);  // 00505ECC call [0x00922928]
    c.edi = c.eax;  // 00505ED2 mov edi, eax
    c.esp = c.esp + 0x18u;  // 00505ED4 add esp, 0x18
    W32(c.esp + 0x24u, c.edi);  // 00505ED7 mov [esp+0x24], edi
    if (c.edi != 0) {  // 00505EDD jz 0x00505F03
        W32(c.edi, 0x7F4A40u);  // 00505EDF mov dword ptr [edi], 0x7F4A40
        W32(c.edi + 0x4u, 0x166FF0u);  // 00505EE5 mov dword ptr [edi+0x04], 0x166FF0
        Push(c, 0x922E90u);  // 00505EEC push 0x922E90
        c.ecx = c.edi + 0xCu;  // 00505EF1 lea ecx, [edi+0x0C]
        W8(c.esp + 0x7Cu, uint8_t(0xDu));  // 00505EF4 mov byte ptr [esp+0x7C], 0x0D
        W32(c.edi + 0x8u, c.esi);  // 00505EF9 mov [edi+0x08], esi
        CallAt(c, 0x0011D5E0, 0x00505F01);  // 00505EFC call 0x0011D5E0
        goto loc_00505F05;  // 00505F01 jmp 0x00505F05
    }
    c.edi = 0u;  // 00505F03 xor edi, edi
loc_00505F05:
    Push(c, 0x0u);  // 00505F05 push 0x00
    Push(c, c.edi);  // 00505F07 push edi
    Push(c, c.esi);  // 00505F08 push esi
    Push(c, 0x0u);  // 00505F09 push 0x00
    Push(c, 0x0u);  // 00505F0B push 0x00
    Push(c, 0x0u);  // 00505F0D push 0x00
    W8(c.esp + 0x90u, uint8_t((c.ebx & 0xFF)));  // 00505F0F mov byte ptr [esp+0x90], bl
    CallAt(c, R32(0x92216Cu), 0x00505F1C);  // 00505F16 call [0x0092216C]
    Push(c, 0x0u);  // 00505F1C push 0x00
    CallAt(c, 0x0011E4F0, 0x00505F23);  // 00505F1E call 0x0011E4F0
    c.esp = c.esp + 0x18u;  // 00505F23 add esp, 0x18
    c.eax = c.esp;  // 00505F26 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00505F28 mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 00505F2C mov [eax], esi
    CallAt(c, 0x00134E60, 0x00505F33);  // 00505F2E call 0x00134E60
    c.esp = c.esp + 0x4u;  // 00505F33 add esp, 0x04
    Push(c, 0x8011C4u);  // 00505F36 push 0x8011C4
    Push(c, c.ecx);  // 00505F3B push ecx
    c.eax = c.esp;  // 00505F3C mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00505F3E mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 00505F42 mov [eax], esi
    CallAt(c, 0x0012CF80, 0x00505F49);  // 00505F44 call 0x0012CF80
    c.esp = c.esp + 0x4u;  // 00505F49 add esp, 0x04
    c.ecx = c.eax;  // 00505F4C mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00505F53);  // 00505F4E call 0x0011DD20
    c.ecx = R32(0x921DBCu);  // 00505F53 mov ecx, [0x00921DBC]
    c.edx = c.esp + 0x20u;  // 00505F59 lea edx, [esp+0x20]
    c.ecx = c.ecx + 0x89Cu;  // 00505F5D add ecx, 0x89C
    Push(c, c.edx);  // 00505F63 push edx
    CallAt(c, 0x00015B50, 0x00505F69);  // 00505F64 call 0x00015B50
    c.eax = c.esp + 0x20u;  // 00505F69 lea eax, [esp+0x20]
    Push(c, c.eax);  // 00505F6D push eax
    c.ecx = c.esp + 0x38u;  // 00505F6E lea ecx, [esp+0x38]
    CallAt(c, 0x00015B50, 0x00505F77);  // 00505F72 call 0x00015B50
    c.eax = R32(c.esp + 0x30u);  // 00505F77 mov eax, [esp+0x30]
    c.ebp = c.ebp + 1u;  // 00505F7B inc ebp
    c.ecx = 0u;  // 00505F7C xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.ebp) < int32_t(c.eax)) ? 1u : 0u);  // 00505F80 setl cl
    if (c.ecx != 0) goto loc_00505DA7;  // 00505F85 jnz 0x00505DA7
    c.edi = 0u;  // 00505F8B xor edi, edi
loc_00505F8D:
    c.ecx = 0u;  // 00505F8D xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.edi)) ? 1u : 0u);  // 00505F91 setnle cl
    if (c.ecx == c.edi) goto loc_0050606A;  // 00505F96 jz 0x0050606A
    c.esi = 0x1u;  // 00505F9C mov esi, 0x01
loc_00505FA1:
    c.ebp = c.esi - 0x1u;  // 00505FA1 lea ebp, [esi-0x01]
    if (c.ebp < c.eax) {  // 00505FA6 jnb 0x00505FB1
        c.ecx = R32(c.esp + 0x28u);  // 00505FA8 mov ecx, [esp+0x28]
        c.ebx = c.edi + c.ecx * 1;  // 00505FAC lea ebx, [edi+ecx*1]
        goto loc_00505FC6;  // 00505FAF jmp 0x00505FC6
    }
    c.edx = c.esi + 0x3u;  // 00505FB1 lea edx, [esi+0x03]
    Push(c, c.edx);  // 00505FB4 push edx
    Push(c, c.esi);  // 00505FB5 push esi
    c.ecx = c.esp + 0x30u;  // 00505FB6 lea ecx, [esp+0x30]
    CallAt(c, 0x0045C4A0, 0x00505FBF);  // 00505FBA call 0x0045C4A0
    c.eax = R32(c.esp + 0x28u);  // 00505FBF mov eax, [esp+0x28]
    c.ebx = c.edi + c.eax * 1;  // 00505FC3 lea ebx, [edi+eax*1]
loc_00505FC6:
    if (c.ebp < R32(c.esp + 0x3Cu)) {  // 00505FCA jnb 0x00505FD5
        c.ecx = R32(c.esp + 0x34u);  // 00505FCC mov ecx, [esp+0x34]
        c.ebp = c.edi + c.ecx * 1;  // 00505FD0 lea ebp, [edi+ecx*1]
        goto loc_00505FEA;  // 00505FD3 jmp 0x00505FEA
    }
    c.edx = c.esi + 0x3u;  // 00505FD5 lea edx, [esi+0x03]
    Push(c, c.edx);  // 00505FD8 push edx
    Push(c, c.esi);  // 00505FD9 push esi
    c.ecx = c.esp + 0x3Cu;  // 00505FDA lea ecx, [esp+0x3C]
    CallAt(c, 0x00015A90, 0x00505FE3);  // 00505FDE call 0x00015A90
    c.eax = R32(c.esp + 0x34u);  // 00505FE3 mov eax, [esp+0x34]
    c.ebp = c.edi + c.eax * 1;  // 00505FE7 lea ebp, [edi+eax*1]
loc_00505FEA:
    c.eax = c.ebp;  // 00505FEA mov eax, ebp
    c.eax = R32(c.eax);  // 00505FEC mov eax, [eax]
    Push(c, c.ebx);  // 00505FEE push ebx
    Push(c, c.eax);  // 00505FEF push eax
    CallAt(c, R32(0x92287Cu), 0x00505FF6);  // 00505FF0 call [0x0092287C]
    Push(c, 0x3DCCCCCDu);  // 00505FF6 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x00506000);  // 00505FFB call 0x0011E4F0
    c.ecx = R32(c.esp + 0x48u);  // 00506000 mov ecx, [esp+0x48]
    c.eax = c.esi - 0x1u;  // 00506004 lea eax, [esi-0x01]
    c.esp = c.esp + 0xCu;  // 00506007 add esp, 0x0C
    if (c.eax >= c.ecx) {  // 0050600C jb 0x00506023
        c.ecx = c.esi + 0x3u;  // 0050600E lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 00506011 push ecx
        Push(c, c.esi);  // 00506012 push esi
        c.ecx = c.esp + 0x3Cu;  // 00506013 lea ecx, [esp+0x3C]
        CallAt(c, 0x00015A90, 0x0050601C);  // 00506017 call 0x00015A90
        c.edx = R32(c.esp + 0x34u);  // 0050601C mov edx, [esp+0x34]
        c.ebp = c.edi + c.edx * 1;  // 00506020 lea ebp, [edi+edx*1]
    }
    c.eax = R32(c.ebp);  // 00506023 mov eax, [ebp]
    Push(c, c.eax);  // 00506026 push eax
    CallAt(c, R32(0x922880u), 0x0050602D);  // 00506027 call [0x00922880]
    Push(c, 0x40800000u);  // 0050602D push 0x40800000
    CallAt(c, R32(0x922230u), 0x00506038);  // 00506032 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EBA8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00506038 fadd [0x0083EBA8]
    c.esp = c.esp + 0x4u;  // 0050603E add esp, 0x04
    FstpF(c, c.esp);  // 00506041 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x00506049);  // 00506044 call 0x0011E4F0
    c.eax = R32(c.esp + 0x34u);  // 00506049 mov eax, [esp+0x34]
    c.esp = c.esp + 0x4u;  // 0050604D add esp, 0x04
    c.esi = c.esi + 1u;  // 00506050 inc esi
    c.edx = 0u;  // 00506051 xor edx, edx
    c.ecx = c.esi - 0x1u;  // 00506053 lea ecx, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 00506056 add edi, 0x04
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 0050605B setl dl
    c.ecx = c.edx;  // 0050605E mov ecx, edx
    if (c.ecx != 0) goto loc_00505FA1;  // 00506062 jnz 0x00505FA1
    c.edi = 0u;  // 00506068 xor edi, edi
loc_0050606A:
    c.eax = R32(c.esp + 0x34u);  // 0050606A mov eax, [esp+0x34]
    ua = c.eax; ub = c.edi;
    W8(c.esp + 0x78u, uint8_t(0x0u));  // 00506070 mov byte ptr [esp+0x78], 0x00
    if (ua != ub) {  // 00506075 jz 0x00506080
        Push(c, c.eax);  // 00506077 push eax
        CallAt(c, 0x002F5E10, 0x0050607D);  // 00506078 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0050607D add esp, 0x04
    }
    c.eax = R32(c.esp + 0x28u);  // 00506080 mov eax, [esp+0x28]
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x78u, 0xFFFFFFFFu);  // 00506086 mov dword ptr [esp+0x78], 0xFFFFFFFF
    if (ua != ub) {  // 0050608E jz 0x00506099
        Push(c, c.eax);  // 00506090 push eax
        CallAt(c, 0x002F5E10, 0x00506096);  // 00506091 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00506096 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x70u);  // 00506099 mov ecx, [esp+0x70]
    c.edi = Pop(c);  // 0050609D pop edi
    c.esi = Pop(c);  // 0050609E pop esi
    c.ebp = Pop(c);  // 0050609F pop ebp
    W32(c.fs_base, c.ecx);  // 005060A0 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005060A7 pop ebx
    c.esp = c.esp + 0x6Cu;  // 005060A8 add esp, 0x6C
    return Ret(c);  // 005060AB ret
}

// BroLvl_kasserine_pass_Event7Convoy_WaitLoop_510CB0 (00510CB0): the texts e8_precave_guys, e7_convoy_0, e7_convoy_1; calls ScriptString_FromText, Scr_GetArgStrings, ScriptString_Release, DynArray_Resize, Scr_Wait, Scr_StartThread_ent_str_PROLOGUE, Scr_WaitTill, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, PtrVector_Assign_PROLOGUE_45C270, PtrVector_Assign_KASSPASS_52D850, Scr_Free; the script interface's 0x922210, 0x922B90, 0x922558, 0x9221A0, 0x922A40, 0x922214, 0x922540, 0x922928, 0x92216C; a loop; an SEH frame
void BroLvl_kasserine_pass_Event7Convoy_WaitLoop_510CB0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00510CB0 push 0xFFFFFFFF
    Push(c, 0x347FD4u);  // 00510CB2 push 0x347FD4
    c.eax = R32(c.fs_base);  // 00510CB7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00510CBD push eax
    W32(c.fs_base, c.esp);  // 00510CBE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 00510CC5 sub esp, 0x20
    Push(c, c.ebx);  // 00510CC8 push ebx
    Push(c, c.ebp);  // 00510CC9 push ebp
    c.ebx = 0u;  // 00510CCA xor ebx, ebx
    Push(c, c.esi);  // 00510CCC push esi
    Push(c, c.edi);  // 00510CCD push edi
    W32(c.esp + 0x18u, c.ebx);  // 00510CCE mov [esp+0x18], ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 00510CD2 mov [esp+0x1C], ebx
    W32(c.esp + 0x20u, c.ebx);  // 00510CD6 mov [esp+0x20], ebx
    Push(c, 0x801800u);  // 00510CDA push 0x801800
    c.ecx = c.esp + 0x14u;  // 00510CDF lea ecx, [esp+0x14]
    W32(c.esp + 0x3Cu, c.ebx);  // 00510CE3 mov [esp+0x3C], ebx
    CallAt(c, 0x0011EB50, 0x00510CEC);  // 00510CE7 call 0x0011EB50
    Push(c, c.ebx);  // 00510CEC push ebx
    c.ecx = c.esp + 0x1Cu;  // 00510CED lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00510CF1 push ecx
    c.eax = 0x2D36ED4Eu;  // 00510CF2 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 00510CF7 push eax
    c.edx = c.esp + 0x1Cu;  // 00510CF8 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00510CFC push edx
    W8(c.esp + 0x48u, uint8_t(0x1u));  // 00510CFD mov byte ptr [esp+0x48], 0x01
    CallAt(c, 0x0011F5D0, 0x00510D07);  // 00510D02 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00510D07 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00510D0A lea ecx, [esp+0x10]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 00510D0E mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x00510D17);  // 00510D12 call 0x0011D640
    c.ecx = R32(c.esp + 0x20u);  // 00510D17 mov ecx, [esp+0x20]
    c.eax = 0u;  // 00510D1B xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 00510D1F setnle al
    if (c.eax == c.ebx) goto loc_00510E1C;  // 00510D24 jz 0x00510E1C
    c.edi = 0u;  // 00510D2A xor edi, edi
    c.esi = 0x1u;  // 00510D2C mov esi, 0x01
loc_00510D31:
    c.ebp = c.esi - 0x1u;  // 00510D31 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 00510D36 jnb 0x00510D40
        c.eax = R32(c.esp + 0x18u);  // 00510D38 mov eax, [esp+0x18]
        c.eax = c.eax + c.edi;  // 00510D3C add eax, edi
        goto loc_00510D55;  // 00510D3E jmp 0x00510D55
    }
    c.ecx = c.esi + 0x3u;  // 00510D40 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00510D43 push ecx
    Push(c, c.esi);  // 00510D44 push esi
    c.ecx = c.esp + 0x20u;  // 00510D45 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x00510D4E);  // 00510D49 call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 00510D4E mov edx, [esp+0x18]
    c.eax = c.edi + c.edx * 1;  // 00510D52 lea eax, [edi+edx*1]
loc_00510D55:
    c.eax = R32(c.eax);  // 00510D55 mov eax, [eax]
    Push(c, c.eax);  // 00510D57 push eax
    CallAt(c, R32(0x922210u), 0x00510D5E);  // 00510D58 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00510D5E add esp, 0x04
    if (c.eax == 0) goto loc_00510E00;  // 00510D63 jz 0x00510E00
    c.xmm[0] = X86Xmm{};  // 00510D69 xorps xmm0, xmm0
    ua = c.ebp; ub = R32(c.esp + 0x20u);
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00510D70 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00510D76 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00510D7C movss [esp+0x2C], xmm0
    if (ua < ub) {  // 00510D82 jnb 0x00510D8C
        c.eax = R32(c.esp + 0x18u);  // 00510D84 mov eax, [esp+0x18]
        c.eax = c.eax + c.edi;  // 00510D88 add eax, edi
        goto loc_00510DA1;  // 00510D8A jmp 0x00510DA1
    }
    c.ecx = c.esi + 0x3u;  // 00510D8C lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00510D8F push ecx
    Push(c, c.esi);  // 00510D90 push esi
    c.ecx = c.esp + 0x20u;  // 00510D91 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x00510D9A);  // 00510D95 call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 00510D9A mov edx, [esp+0x18]
    c.eax = c.edi + c.edx * 1;  // 00510D9E lea eax, [edi+edx*1]
loc_00510DA1:
    c.eax = R32(c.eax);  // 00510DA1 mov eax, [eax]
    Push(c, c.eax);  // 00510DA3 push eax
    CallAt(c, R32(0x922B90u), 0x00510DAA);  // 00510DA4 call [0x00922B90]
    c.ecx = R32(c.esp + 0x24u);  // 00510DAA mov ecx, [esp+0x24]
    c.ebp = c.eax;  // 00510DAE mov ebp, eax
    c.eax = c.esi - 0x1u;  // 00510DB0 lea eax, [esi-0x01]
    c.esp = c.esp + 0x4u;  // 00510DB3 add esp, 0x04
    if (c.eax < c.ecx) {  // 00510DB8 jnb 0x00510DC3
        c.ecx = R32(c.esp + 0x18u);  // 00510DBA mov ecx, [esp+0x18]
        c.eax = c.edi + c.ecx * 1;  // 00510DBE lea eax, [edi+ecx*1]
        goto loc_00510DD7;  // 00510DC1 jmp 0x00510DD7
    }
    c.edx = c.esi + 0x3u;  // 00510DC3 lea edx, [esi+0x03]
    Push(c, c.edx);  // 00510DC6 push edx
    Push(c, c.esi);  // 00510DC7 push esi
    c.ecx = c.esp + 0x20u;  // 00510DC8 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x00510DD1);  // 00510DCC call 0x00015A90
    c.eax = R32(c.esp + 0x18u);  // 00510DD1 mov eax, [esp+0x18]
    c.eax = c.eax + c.edi;  // 00510DD5 add eax, edi
loc_00510DD7:
    c.eax = R32(c.eax);  // 00510DD7 mov eax, [eax]
    c.ebp = c.ebp - 1u;  // 00510DD9 dec ebp
    W32(c.esp + 0x10u, c.ebp);  // 00510DDA mov [esp+0x10], ebp
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00510DDE fild [esp+0x10]
    c.ecx = c.esp + 0x24u;  // 00510DE2 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00510DE6 push ecx
    FstpF(c, c.esp + 0x14u);  // 00510DE7 fstp [esp+0x14]
    c.edx = R32(c.esp + 0x14u);  // 00510DEB mov edx, [esp+0x14]
    Push(c, c.edx);  // 00510DEF push edx
    Push(c, c.eax);  // 00510DF0 push eax
    CallAt(c, R32(0x922558u), 0x00510DF7);  // 00510DF1 call [0x00922558]
    Push(c, c.ebx);  // 00510DF7 push ebx
    CallAt(c, 0x0011E4F0, 0x00510DFD);  // 00510DF8 call 0x0011E4F0
    c.esp = c.esp + 0x10u;  // 00510DFD add esp, 0x10
loc_00510E00:
    c.ecx = R32(c.esp + 0x20u);  // 00510E00 mov ecx, [esp+0x20]
    c.esi = c.esi + 1u;  // 00510E04 inc esi
    c.edx = 0u;  // 00510E05 xor edx, edx
    c.eax = c.esi - 0x1u;  // 00510E07 lea eax, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 00510E0A add edi, 0x04
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 00510E0F setl dl
    c.eax = c.edx;  // 00510E12 mov eax, edx
    if (c.eax != c.ebx) goto loc_00510D31;  // 00510E16 jnz 0x00510D31
loc_00510E1C:
    Push(c, 0x8017F4u);  // 00510E1C push 0x8017F4
    c.ecx = c.esp + 0x14u;  // 00510E21 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00510E2A);  // 00510E25 call 0x0011EB50
    c.esi = R32(c.esp + 0x40u);  // 00510E2A mov esi, [esp+0x40]
    Push(c, c.eax);  // 00510E2E push eax
    Push(c, c.ecx);  // 00510E2F push ecx
    c.eax = c.esp;  // 00510E30 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00510E32 mov [esp+0x1C], esp
    Push(c, 0x50FCE0u);  // 00510E36 push 0x50FCE0
    Push(c, c.ebx);  // 00510E3B push ebx
    Push(c, c.ebx);  // 00510E3C push ebx
    Push(c, c.ebx);  // 00510E3D push ebx
    Push(c, c.ebx);  // 00510E3E push ebx
    W8(c.esp + 0x54u, uint8_t(0x2u));  // 00510E3F mov byte ptr [esp+0x54], 0x02
    W32(c.eax, c.esi);  // 00510E44 mov [eax], esi
    CallAt(c, 0x0045A7C0, 0x00510E4B);  // 00510E46 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 00510E4B add esp, 0x1C
    c.ecx = c.esp + 0x10u;  // 00510E4E lea ecx, [esp+0x10]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 00510E52 mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x00510E5B);  // 00510E56 call 0x0011D640
    c.eax = R32(0x921DBCu);  // 00510E5B mov eax, [0x00921DBC]
    if (c.eax != c.ebx) {  // 00510E62 jz 0x00510E69
        c.ecx = c.eax + 0x4u;  // 00510E64 lea ecx, [eax+0x04]
        goto loc_00510E6B;  // 00510E67 jmp 0x00510E6B
    }
    c.ecx = 0u;  // 00510E69 xor ecx, ecx
loc_00510E6B:
    c.eax = 0x423C7949u;  // 00510E6B mov eax, 0x423C7949
    Push(c, c.eax);  // 00510E70 push eax
    Push(c, c.ecx);  // 00510E71 push ecx
    c.ecx = R32(c.ecx);  // 00510E72 mov ecx, [ecx]
    c.eax = c.esp;  // 00510E74 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 00510E76 mov [esp+0x48], esp
    W32(c.eax, c.ecx);  // 00510E7A mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00510E81);  // 00510E7C call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00510E81 add esp, 0x08
    Push(c, 0x8017E8u);  // 00510E84 push 0x8017E8
    c.ecx = c.esp + 0x44u;  // 00510E89 lea ecx, [esp+0x44]
    CallAt(c, 0x0011EB50, 0x00510E92);  // 00510E8D call 0x0011EB50
    Push(c, c.eax);  // 00510E92 push eax
    Push(c, c.ecx);  // 00510E93 push ecx
    c.eax = c.esp;  // 00510E94 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00510E96 mov [esp+0x1C], esp
    Push(c, 0x50FCE0u);  // 00510E9A push 0x50FCE0
    Push(c, c.ebx);  // 00510E9F push ebx
    Push(c, c.ebx);  // 00510EA0 push ebx
    Push(c, c.ebx);  // 00510EA1 push ebx
    Push(c, c.ebx);  // 00510EA2 push ebx
    W8(c.esp + 0x54u, uint8_t(0x3u));  // 00510EA3 mov byte ptr [esp+0x54], 0x03
    W32(c.eax, c.esi);  // 00510EA8 mov [eax], esi
    CallAt(c, 0x0045A7C0, 0x00510EAF);  // 00510EAA call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 00510EAF add esp, 0x1C
    c.ecx = c.esp + 0x40u;  // 00510EB2 lea ecx, [esp+0x40]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 00510EB6 mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x00510EBF);  // 00510EBA call 0x0011D640
    c.eax = R32(0x921DBCu);  // 00510EBF mov eax, [0x00921DBC]
    if (c.eax != c.ebx) {  // 00510EC6 jz 0x00510ECD
        c.ecx = c.eax + 0x4u;  // 00510EC8 lea ecx, [eax+0x04]
        goto loc_00510ECF;  // 00510ECB jmp 0x00510ECF
    }
    c.ecx = 0u;  // 00510ECD xor ecx, ecx
loc_00510ECF:
    c.edx = R32(c.ecx);  // 00510ECF mov edx, [ecx]
    c.eax = 0x423C7949u;  // 00510ED1 mov eax, 0x423C7949
    Push(c, c.eax);  // 00510ED6 push eax
    Push(c, c.ecx);  // 00510ED7 push ecx
    c.eax = c.esp;  // 00510ED8 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 00510EDA mov [esp+0x48], esp
    W32(c.eax, c.edx);  // 00510EDE mov [eax], edx
    CallAt(c, 0x0011E570, 0x00510EE5);  // 00510EE0 call 0x0011E570
    c.eax = R32(0x921DBCu);  // 00510EE5 mov eax, [0x00921DBC]
    c.eax = R32(c.eax + 0x880u);  // 00510EEA mov eax, [eax+0x880]
    Push(c, c.eax);  // 00510EF0 push eax
    CallAt(c, 0x0011DB20, 0x00510EF6);  // 00510EF1 call 0x0011DB20
    c.esi = c.eax;  // 00510EF6 mov esi, eax
    c.esp = c.esp + 0xCu;  // 00510EF8 add esp, 0x0C
    if (c.esi == c.ebx) {  // 00510EFD jnz 0x00510F04
        c.esi = 0x922E94u;  // 00510EFF mov esi, 0x922E94
    }
    Push(c, 0x991CE6DCu);  // 00510F04 push 0x991CE6DC
    c.ecx = c.esi;  // 00510F09 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00510F10);  // 00510F0B call 0x0011DB70
    if (c.eax == c.ebx) {  // 00510F12 jnz 0x00510F26
        c.eax = R32(0x922EC0u);  // 00510F14 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00510F19 push eax
        Push(c, 0x991CE6DCu);  // 00510F1A push 0x991CE6DC
        c.ecx = c.esi;  // 00510F1F mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00510F26);  // 00510F21 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 00510F26 mov eax, [eax]
    Push(c, c.eax);  // 00510F28 push eax
    CallAt(c, R32(0x9221A0u), 0x00510F2F);  // 00510F29 call [0x009221A0]
    c.ecx = R32(0x921DBCu);  // 00510F2F mov ecx, [0x00921DBC]
    c.eax = R32(c.ecx + 0x880u);  // 00510F35 mov eax, [ecx+0x880]
    Push(c, c.eax);  // 00510F3B push eax
    CallAt(c, R32(0x922A40u), 0x00510F42);  // 00510F3C call [0x00922A40]
    c.eax = R32(0x921DBCu);  // 00510F42 mov eax, [0x00921DBC]
    c.esi = R32(c.eax + 0x868u);  // 00510F47 mov esi, [eax+0x868]
    c.ecx = 0u;  // 00510F4D xor ecx, ecx
    c.esp = c.esp + 0x8u;  // 00510F4F add esp, 0x08
    SetLow8(c.ecx, (int32_t(c.esi) > int32_t(c.ebx)) ? 1u : 0u);  // 00510F54 setnle cl
    if (c.ecx == c.ebx) goto loc_00511003;  // 00510F59 jz 0x00511003
    c.ebp = 0u;  // 00510F5F xor ebp, ebp
    c.esi = 0x1u;  // 00510F61 mov esi, 0x01
    goto loc_00510F70;  // 00510F66 jmp 0x00510F70
loc_00510F70:
    c.ecx = R32(c.eax + 0x868u);  // 00510F70 mov ecx, [eax+0x868]
    c.edi = c.eax + 0x860u;  // 00510F76 lea edi, [eax+0x860]
    c.eax = c.esi - 0x1u;  // 00510F7C lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 00510F81 jb 0x00510F8F
        c.edx = c.esi + 0x3u;  // 00510F83 lea edx, [esi+0x03]
        Push(c, c.edx);  // 00510F86 push edx
        Push(c, c.esi);  // 00510F87 push esi
        c.ecx = c.edi;  // 00510F88 mov ecx, edi
        CallAt(c, 0x00015A90, 0x00510F8F);  // 00510F8A call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00510F8F mov eax, [edi]
    c.eax = c.eax + c.ebp;  // 00510F91 add eax, ebp
    c.eax = R32(c.eax);  // 00510F93 mov eax, [eax]
    Push(c, c.eax);  // 00510F95 push eax
    CallAt(c, R32(0x922214u), 0x00510F9C);  // 00510F96 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00510F9C add esp, 0x04
    if (c.eax != 0) {  // 00510FA1 jz 0x00510FD8
        c.edi = R32(0x921DBCu);  // 00510FA3 mov edi, [0x00921DBC]
        c.ecx = R32(c.edi + 0x868u);  // 00510FA9 mov ecx, [edi+0x868]
        c.edi = c.edi + 0x860u;  // 00510FAF add edi, 0x860
        c.eax = c.esi - 0x1u;  // 00510FB5 lea eax, [esi-0x01]
        if (c.eax >= c.ecx) {  // 00510FBA jb 0x00510FC8
            c.ecx = c.esi + 0x3u;  // 00510FBC lea ecx, [esi+0x03]
            Push(c, c.ecx);  // 00510FBF push ecx
            Push(c, c.esi);  // 00510FC0 push esi
            c.ecx = c.edi;  // 00510FC1 mov ecx, edi
            CallAt(c, 0x00015A90, 0x00510FC8);  // 00510FC3 call 0x00015A90
        }
        c.eax = R32(c.edi);  // 00510FC8 mov eax, [edi]
        c.eax = c.eax + c.ebp;  // 00510FCA add eax, ebp
        c.eax = R32(c.eax);  // 00510FCC mov eax, [eax]
        Push(c, c.eax);  // 00510FCE push eax
        CallAt(c, R32(0x922540u), 0x00510FD5);  // 00510FCF call [0x00922540]
        c.esp = c.esp + 0x4u;  // 00510FD5 add esp, 0x04
    }
    c.eax = R32(0x921DBCu);  // 00510FD8 mov eax, [0x00921DBC]
    c.ecx = R32(c.eax + 0x868u);  // 00510FDD mov ecx, [eax+0x868]
    c.esi = c.esi + 1u;  // 00510FE3 inc esi
    W32(c.esp + 0x40u, c.eax);  // 00510FE4 mov [esp+0x40], eax
    c.eax = 0u;  // 00510FE8 xor eax, eax
    c.ebp = c.ebp + 0x4u;  // 00510FEA add ebp, 0x04
    c.edx = c.esi - 0x1u;  // 00510FED lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 00510FF2 setl al
    c.ecx = c.eax;  // 00510FF5 mov ecx, eax
    ua = c.ecx; ub = c.ebx;
    c.eax = R32(c.esp + 0x40u);  // 00510FF9 mov eax, [esp+0x40]
    if (ua != ub) goto loc_00510F70;  // 00510FFD jnz 0x00510F70
loc_00511003:
    c.eax = R32(c.eax + 0x880u);  // 00511003 mov eax, [eax+0x880]
    Push(c, c.eax);  // 00511009 push eax
    CallAt(c, R32(0x922540u), 0x00511010);  // 0051100A call [0x00922540]
    c.esp = c.esp + 0x4u;  // 00511010 add esp, 0x04
    W32(c.esp + 0x24u, c.ebx);  // 00511013 mov [esp+0x24], ebx
    W32(c.esp + 0x28u, c.ebx);  // 00511017 mov [esp+0x28], ebx
    W32(c.esp + 0x2Cu, c.ebx);  // 0051101B mov [esp+0x2C], ebx
    c.ecx = R32(0x921DBCu);  // 0051101F mov ecx, [0x00921DBC]
    c.eax = c.esp + 0x24u;  // 00511025 lea eax, [esp+0x24]
    Push(c, c.eax);  // 00511029 push eax
    c.ecx = c.ecx + 0x860u;  // 0051102A add ecx, 0x860
    W8(c.esp + 0x3Cu, uint8_t(0x4u));  // 00511030 mov byte ptr [esp+0x3C], 0x04
    CallAt(c, 0x0045C270, 0x0051103A);  // 00511035 call 0x0045C270
    W32(c.esp + 0x24u, c.ebx);  // 0051103A mov [esp+0x24], ebx
    W32(c.esp + 0x28u, c.ebx);  // 0051103E mov [esp+0x28], ebx
    W32(c.esp + 0x2Cu, c.ebx);  // 00511042 mov [esp+0x2C], ebx
    c.ecx = c.esp + 0x24u;  // 00511046 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0051104A push ecx
    c.ecx = R32(0x921DBCu);  // 0051104B mov ecx, [0x00921DBC]
    c.ecx = c.ecx + 0x960u;  // 00511051 add ecx, 0x960
    W8(c.esp + 0x3Cu, uint8_t(0x5u));  // 00511057 mov byte ptr [esp+0x3C], 0x05
    CallAt(c, 0x0045C270, 0x00511061);  // 0051105C call 0x0045C270
    W32(c.esp + 0x24u, c.ebx);  // 00511061 mov [esp+0x24], ebx
    W32(c.esp + 0x28u, c.ebx);  // 00511065 mov [esp+0x28], ebx
    W32(c.esp + 0x2Cu, c.ebx);  // 00511069 mov [esp+0x2C], ebx
    c.ecx = R32(0x921DBCu);  // 0051106D mov ecx, [0x00921DBC]
    c.edx = c.esp + 0x24u;  // 00511073 lea edx, [esp+0x24]
    Push(c, c.edx);  // 00511077 push edx
    c.ecx = c.ecx + 0x978u;  // 00511078 add ecx, 0x978
    W8(c.esp + 0x3Cu, uint8_t(0x6u));  // 0051107E mov byte ptr [esp+0x3C], 0x06
    CallAt(c, 0x0045C270, 0x00511088);  // 00511083 call 0x0045C270
    W32(c.esp + 0x24u, c.ebx);  // 00511088 mov [esp+0x24], ebx
    W32(c.esp + 0x28u, c.ebx);  // 0051108C mov [esp+0x28], ebx
    W32(c.esp + 0x2Cu, c.ebx);  // 00511090 mov [esp+0x2C], ebx
    c.ecx = R32(0x921DBCu);  // 00511094 mov ecx, [0x00921DBC]
    c.eax = c.esp + 0x24u;  // 0051109A lea eax, [esp+0x24]
    Push(c, c.eax);  // 0051109E push eax
    c.ecx = c.ecx + 0x988u;  // 0051109F add ecx, 0x988
    W8(c.esp + 0x3Cu, uint8_t(0x7u));  // 005110A5 mov byte ptr [esp+0x3C], 0x07
    CallAt(c, 0x0052D850, 0x005110AF);  // 005110AA call 0x0052D850
    c.ecx = R32(0x921DBCu);  // 005110AF mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x884u);  // 005110B5 mov edx, [ecx+0x884]
    Push(c, c.edx);  // 005110BB push edx
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 005110BC mov byte ptr [esp+0x3C], bl
    CallAt(c, R32(0x922214u), 0x005110C6);  // 005110C0 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 005110C6 add esp, 0x04
    if (c.eax != 0) {  // 005110CB jz 0x005110E2
        c.eax = R32(0x921DBCu);  // 005110CD mov eax, [0x00921DBC]
        c.eax = R32(c.eax + 0x884u);  // 005110D2 mov eax, [eax+0x884]
        Push(c, c.eax);  // 005110D8 push eax
        CallAt(c, R32(0x922540u), 0x005110DF);  // 005110D9 call [0x00922540]
        c.esp = c.esp + 0x4u;  // 005110DF add esp, 0x04
    }
    c.eax = R32(0x921DBCu);  // 005110E2 mov eax, [0x00921DBC]
    if (c.eax != c.ebx) {  // 005110E9 jz 0x005110F0
        c.eax = c.eax + 0x4u;  // 005110EB add eax, 0x04
        goto loc_005110F2;  // 005110EE jmp 0x005110F2
    }
    c.eax = 0u;  // 005110F0 xor eax, eax
loc_005110F2:
    c.esi = R32(c.eax);  // 005110F2 mov esi, [eax]
    Push(c, 0xCu);  // 005110F4 push 0x0C
    CallAt(c, R32(0x922928u), 0x005110FC);  // 005110F6 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005110FC add esp, 0x04
    if (c.eax != c.ebx) {  // 00511101 jz 0x00511115
        W32(c.eax, 0x7F5BA0u);  // 00511103 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4EDC40u);  // 00511109 mov dword ptr [eax+0x04], 0x4EDC40
        W32(c.eax + 0x8u, c.esi);  // 00511110 mov [eax+0x08], esi
        goto loc_00511117;  // 00511113 jmp 0x00511117
    }
    c.eax = 0u;  // 00511115 xor eax, eax
loc_00511117:
    Push(c, c.ebx);  // 00511117 push ebx
    Push(c, c.eax);  // 00511118 push eax
    Push(c, c.esi);  // 00511119 push esi
    Push(c, c.ebx);  // 0051111A push ebx
    Push(c, c.ebx);  // 0051111B push ebx
    Push(c, c.ebx);  // 0051111C push ebx
    CallAt(c, R32(0x92216Cu), 0x00511123);  // 0051111D call [0x0092216C]
    c.ecx = R32(0x921DBCu);  // 00511123 mov ecx, [0x00921DBC]
    W8(c.ecx + 0x994u, uint8_t(0x1u));  // 00511129 mov byte ptr [ecx+0x994], 0x01
    c.eax = R32(c.esp + 0x30u);  // 00511130 mov eax, [esp+0x30]
    c.esp = c.esp + 0x18u;  // 00511134 add esp, 0x18
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 00511139 mov dword ptr [esp+0x38], 0xFFFFFFFF
    if (ua != ub) {  // 00511141 jz 0x0051114C
        Push(c, c.eax);  // 00511143 push eax
        CallAt(c, 0x002F5E10, 0x00511149);  // 00511144 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00511149 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x30u);  // 0051114C mov ecx, [esp+0x30]
    c.edi = Pop(c);  // 00511150 pop edi
    c.esi = Pop(c);  // 00511151 pop esi
    c.ebp = Pop(c);  // 00511152 pop ebp
    W32(c.fs_base, c.ecx);  // 00511153 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0051115A pop ebx
    c.esp = c.esp + 0x2Cu;  // 0051115B add esp, 0x2C
    return Ret(c);  // 0051115E ret
}

// BroLvl_kasserine_pass_WaitTillLoop_5149D0 (005149D0): a piece of FUN_005141b0 (+0x820); the texts m2a1_guys_, howitzer_guys_, targetname, m2a1_guys_goal_, finished spawning, howitzer, guy; calls ScrString_AppendInt, Scr_HashScriptString, Scr_WaitTill, ScriptString_Release, ScriptString_FromText, ScrWait_NotifyName, Scr_Alloc, Scr_Free, ScrField_hasweapon, BroScr_PutGunInHand, ScrHandle_GetString2AA0, ScriptString_ConcatText, ScrString_CopyAppendInt, ScriptString_Copy, DynArray_Resize, FUN_00513e30; the script interface's 0x9221C4, 0x9221CC, 0x922B88, 0x922520, 0x922928, 0x92216C, 0x922B54, 0x922C1C; a loop; an SEH frame
void BroLvl_kasserine_pass_WaitTillLoop_5149D0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 005149D0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 005149D6 push 0xFFFFFFFF
    Push(c, 0x34822Cu);  // 005149D8 push 0x34822C
    Push(c, c.eax);  // 005149DD push eax
    W32(c.fs_base, c.esp);  // 005149DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x38u;  // 005149E5 sub esp, 0x38
    Push(c, c.ebx);  // 005149E8 push ebx
    Push(c, c.ebp);  // 005149E9 push ebp
    Push(c, c.esi);  // 005149EA push esi
    c.esi = R32(0x921DBCu);  // 005149EB mov esi, [0x00921DBC]
    c.ebx = 0u;  // 005149F1 xor ebx, ebx
    ua = c.esi; ub = c.ebx;
    Push(c, c.edi);  // 005149F5 push edi
    if (ua != ub) {  // 005149F6 jz 0x005149FD
        c.esi = c.esi + 0x4u;  // 005149F8 add esi, 0x04
        goto loc_005149FF;  // 005149FB jmp 0x005149FF
    }
    c.esi = 0u;  // 005149FD xor esi, esi
loc_005149FF:
    c.edi = R32(c.esp + 0x5Cu);  // 005149FF mov edi, [esp+0x5C]
    Push(c, c.edi);  // 00514A03 push edi
    c.eax = c.esp + 0x24u;  // 00514A04 lea eax, [esp+0x24]
    Push(c, 0x801934u);  // 00514A08 push 0x801934
    Push(c, c.eax);  // 00514A0D push eax
    CallAt(c, 0x0011A7D0, 0x00514A13);  // 00514A0E call 0x0011A7D0
    Push(c, c.eax);  // 00514A13 push eax
    c.ecx = c.esp + 0x44u;  // 00514A14 lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 00514A18 push ecx
    W32(c.esp + 0x64u, c.ebx);  // 00514A19 mov [esp+0x64], ebx
    CallAt(c, 0x0011D8B0, 0x00514A22);  // 00514A1D call 0x0011D8B0
    c.edx = R32(c.eax);  // 00514A22 mov edx, [eax]
    c.esp = c.esp + 0x14u;  // 00514A24 add esp, 0x14
    Push(c, c.edx);  // 00514A27 push edx
    Push(c, c.ecx);  // 00514A28 push ecx
    c.ecx = R32(c.esi);  // 00514A29 mov ecx, [esi]
    c.eax = c.esp;  // 00514A2B mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 00514A2D mov [esp+0x38], esp
    W32(c.eax, c.ecx);  // 00514A31 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00514A38);  // 00514A33 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00514A38 add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 00514A3B lea ecx, [esp+0x20]
    W32(c.esp + 0x50u, 0xFFFFFFFFu);  // 00514A3F mov dword ptr [esp+0x50], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00514A4C);  // 00514A47 call 0x0011D640
    c.ebp = 0u;  // 00514A4C xor ebp, ebp
    W32(c.esp + 0x3Cu, c.ebx);  // 00514A4E mov [esp+0x3C], ebx
    W32(c.esp + 0x40u, c.ebp);  // 00514A52 mov [esp+0x40], ebp
    W32(c.esp + 0x44u, c.ebx);  // 00514A56 mov [esp+0x44], ebx
    Push(c, c.edi);  // 00514A5A push edi
    c.eax = 0x1u;  // 00514A5B mov eax, 0x01
    c.edx = c.esp + 0x1Cu;  // 00514A60 lea edx, [esp+0x1C]
    Push(c, 0x801924u);  // 00514A64 push 0x801924
    Push(c, c.edx);  // 00514A69 push edx
    W32(c.esp + 0x5Cu, c.eax);  // 00514A6A mov [esp+0x5C], eax
    W32(c.esp + 0x20u, c.eax);  // 00514A6E mov [esp+0x20], eax
    CallAt(c, 0x0011A7D0, 0x00514A77);  // 00514A72 call 0x0011A7D0
    Push(c, c.edi);  // 00514A77 push edi
    c.eax = c.esp + 0x2Cu;  // 00514A78 lea eax, [esp+0x2C]
    Push(c, 0x801934u);  // 00514A7C push 0x801934
    Push(c, c.eax);  // 00514A81 push eax
    W8(c.esp + 0x68u, uint8_t(0x2u));  // 00514A82 mov byte ptr [esp+0x68], 0x02
    CallAt(c, 0x0011A7D0, 0x00514A8C);  // 00514A87 call 0x0011A7D0
    Push(c, c.ebp);  // 00514A8C push ebp
    Push(c, c.ebp);  // 00514A8D push ebp
    Push(c, c.ebp);  // 00514A8E push ebp
    Push(c, 0xD786B4Cu);  // 00514A8F push 0xD786B4C
    Push(c, c.eax);  // 00514A94 push eax
    W8(c.esp + 0x7Cu, uint8_t(0x3u));  // 00514A95 mov byte ptr [esp+0x7C], 0x03
    CallAt(c, R32(0x9221C4u), 0x00514AA0);  // 00514A9A call [0x009221C4]
    c.esi = c.eax;  // 00514AA0 mov esi, eax
    c.esp = c.esp + 0x2Cu;  // 00514AA2 add esp, 0x2C
    c.ecx = c.esp + 0x1Cu;  // 00514AA5 lea ecx, [esp+0x1C]
    W32(c.esp + 0x20u, c.esi);  // 00514AA9 mov [esp+0x20], esi
    W8(c.esp + 0x50u, uint8_t(0x2u));  // 00514AAD mov byte ptr [esp+0x50], 0x02
    CallAt(c, 0x0011D640, 0x00514AB7);  // 00514AB2 call 0x0011D640
    Push(c, 0x82DDA8u);  // 00514AB7 push 0x82DDA8
    c.ecx = c.esp + 0x20u;  // 00514ABC lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00514AC5);  // 00514AC0 call 0x0011EB50
    Push(c, c.edi);  // 00514AC5 push edi
    c.ecx = c.esp + 0x28u;  // 00514AC6 lea ecx, [esp+0x28]
    Push(c, 0x801914u);  // 00514ACA push 0x801914
    Push(c, c.ecx);  // 00514ACF push ecx
    W8(c.esp + 0x5Cu, uint8_t(0x4u));  // 00514AD0 mov byte ptr [esp+0x5C], 0x04
    CallAt(c, 0x0011A7D0, 0x00514ADA);  // 00514AD5 call 0x0011A7D0
    Push(c, c.ebp);  // 00514ADA push ebp
    Push(c, c.ebp);  // 00514ADB push ebp
    c.edx = c.esp + 0x30u;  // 00514ADC lea edx, [esp+0x30]
    Push(c, c.edx);  // 00514AE0 push edx
    Push(c, c.eax);  // 00514AE1 push eax
    W8(c.esp + 0x6Cu, uint8_t(0x5u));  // 00514AE2 mov byte ptr [esp+0x6C], 0x05
    CallAt(c, R32(0x9221CCu), 0x00514AED);  // 00514AE7 call [0x009221CC]
    c.esp = c.esp + 0x1Cu;  // 00514AED add esp, 0x1C
    if (c.eax == 0xFFFFFFFFu) {  // 00514AF3 jnz 0x00514AF7
        c.eax = 0u;  // 00514AF5 xor eax, eax
    }
    c.ecx = c.esp + 0x24u;  // 00514AF7 lea ecx, [esp+0x24]
    W32(c.esp + 0x10u, c.eax);  // 00514AFB mov [esp+0x10], eax
    W8(c.esp + 0x50u, uint8_t(0x4u));  // 00514AFF mov byte ptr [esp+0x50], 0x04
    CallAt(c, 0x0011D640, 0x00514B09);  // 00514B04 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 00514B09 lea ecx, [esp+0x1C]
    W8(c.esp + 0x50u, uint8_t(0x2u));  // 00514B0D mov byte ptr [esp+0x50], 0x02
    CallAt(c, 0x0011D640, 0x00514B17);  // 00514B12 call 0x0011D640
    Push(c, c.esi);  // 00514B17 push esi
    CallAt(c, R32(0x922B88u), 0x00514B1E);  // 00514B18 call [0x00922B88]
    c.ecx = 0u;  // 00514B1E xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 00514B20 add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 00514B25 setnle cl
    c.eax = c.ecx;  // 00514B28 mov eax, ecx
    if (c.eax == 0) goto loc_00514E0C;  // 00514B2C jz 0x00514E0C
    goto loc_00514B40;  // 00514B32 jmp 0x00514B40
loc_00514B34:
    c.esi = R32(c.esp + 0x20u);  // 00514B34 mov esi, [esp+0x20]
    c.ebx = R32(c.esp + 0x44u);  // 00514B38 mov ebx, [esp+0x44]
    c.esp = c.esp;  // 00514B3C lea esp, [esp]
loc_00514B40:
    Push(c, 0x0u);  // 00514B40 push 0x00
    Push(c, c.esi);  // 00514B42 push esi
    CallAt(c, R32(0x922520u), 0x00514B49);  // 00514B43 call [0x00922520]
    Push(c, 0xCu);  // 00514B49 push 0x0C
    c.esi = c.eax;  // 00514B4B mov esi, eax
    CallAt(c, R32(0x922928u), 0x00514B53);  // 00514B4D call [0x00922928]
    c.esp = c.esp + 0xCu;  // 00514B53 add esp, 0x0C
    if (c.eax != 0) {  // 00514B58 jz 0x00514B6C
        W32(c.eax, 0x7F5BA0u);  // 00514B5A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4EDE40u);  // 00514B60 mov dword ptr [eax+0x04], 0x4EDE40
        W32(c.eax + 0x8u, c.esi);  // 00514B67 mov [eax+0x08], esi
        goto loc_00514B6E;  // 00514B6A jmp 0x00514B6E
    }
    c.eax = 0u;  // 00514B6C xor eax, eax
loc_00514B6E:
    Push(c, 0x0u);  // 00514B6E push 0x00
    Push(c, c.eax);  // 00514B70 push eax
    Push(c, c.esi);  // 00514B71 push esi
    Push(c, 0x0u);  // 00514B72 push 0x00
    Push(c, 0x0u);  // 00514B74 push 0x00
    Push(c, 0x0u);  // 00514B76 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00514B7E);  // 00514B78 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00514B7E add esp, 0x18
    Push(c, 0x7F6000u);  // 00514B81 push 0x7F6000
    Push(c, c.ecx);  // 00514B86 push ecx
    c.eax = c.esp;  // 00514B87 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 00514B89 mov [esp+0x40], esp
    W32(c.eax, c.esi);  // 00514B8D mov [eax], esi
    CallAt(c, 0x0011E750, 0x00514B94);  // 00514B8F call 0x0011E750
    c.esp = c.esp + 0x8u;  // 00514B94 add esp, 0x08
    if (c.ebx < c.ebp) goto loc_00514C09;  // 00514B99 jb 0x00514C09
    c.eax = c.ebx + 0x4u;  // 00514B9B lea eax, [ebx+0x04]
    c.ebp = c.eax * 4;  // 00514B9E lea ebp, [eax*4]
    Push(c, 0x4u);  // 00514BA5 push 0x04
    Push(c, c.ebp);  // 00514BA7 push ebp
    CallAt(c, 0x002FB3D0, 0x00514BAD);  // 00514BA8 call 0x002FB3D0
    c.edi = c.eax;  // 00514BAD mov edi, eax
    c.ecx = c.edi + c.ebp * 1;  // 00514BAF lea ecx, [edi+ebp*1]
    c.esp = c.esp + 0x8u;  // 00514BB2 add esp, 0x08
    if (c.edi == c.ecx) goto loc_00514BD1;  // 00514BB7 jz 0x00514BD1
    c.esp = c.esp;  // 00514BB9 lea esp, [esp]
loc_00514BC0:
    if (c.eax != 0) {  // 00514BC2 jz 0x00514BCA
        W32(c.eax, 0x0u);  // 00514BC4 mov dword ptr [eax], 0x00
    }
    c.eax = c.eax + 0x4u;  // 00514BCA add eax, 0x04
    if (c.eax != c.ecx) goto loc_00514BC0;  // 00514BCF jnz 0x00514BC0
loc_00514BD1:
    if (int32_t(c.ebx) == 0) goto loc_00514BEB;  // 00514BD3 jbe 0x00514BEB
    c.ecx = R32(c.esp + 0x3Cu);  // 00514BD5 mov ecx, [esp+0x3C]
    c.eax = c.edi;  // 00514BD9 mov eax, edi
    c.ecx = c.ecx - c.edi;  // 00514BDB sub ecx, edi
    c.edx = c.ebx;  // 00514BDD mov edx, ebx
loc_00514BE0:
    c.ebp = R32(c.ecx + c.eax * 1);  // 00514BE0 mov ebp, [ecx+eax*1]
    W32(c.eax, c.ebp);  // 00514BE3 mov [eax], ebp
    c.eax = c.eax + 0x4u;  // 00514BE5 add eax, 0x04
    c.edx = c.edx - 1u;  // 00514BE8 dec edx
    if (c.edx != 0) goto loc_00514BE0;  // 00514BE9 jnz 0x00514BE0
loc_00514BEB:
    c.eax = R32(c.esp + 0x3Cu);  // 00514BEB mov eax, [esp+0x3C]
    if (c.eax != 0) {  // 00514BF1 jz 0x00514BFC
        Push(c, c.eax);  // 00514BF3 push eax
        CallAt(c, 0x002F5E10, 0x00514BF9);  // 00514BF4 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00514BF9 add esp, 0x04
    }
    c.eax = c.ebx + 0x4u;  // 00514BFC lea eax, [ebx+0x04]
    c.ebp = c.eax;  // 00514BFF mov ebp, eax
    W32(c.esp + 0x3Cu, c.edi);  // 00514C01 mov [esp+0x3C], edi
    W32(c.esp + 0x40u, c.ebp);  // 00514C05 mov [esp+0x40], ebp
loc_00514C09:
    c.edx = R32(c.esp + 0x3Cu);  // 00514C09 mov edx, [esp+0x3C]
    Push(c, c.ecx);  // 00514C0D push ecx
    W32(c.edx + c.ebx * 4, c.esi);  // 00514C0E mov [edx+ebx*4], esi
    c.eax = c.esp;  // 00514C11 mov eax, esp
    c.ebx = c.ebx + 1u;  // 00514C13 inc ebx
    W32(c.esp + 0x48u, c.ebx);  // 00514C14 mov [esp+0x48], ebx
    W32(c.esp + 0x3Cu, c.esp);  // 00514C18 mov [esp+0x3C], esp
    W32(c.eax, c.esi);  // 00514C1C mov [eax], esi
    CallAt(c, 0x001951F0, 0x00514C23);  // 00514C1E call 0x001951F0
    W32(c.eax, 0x0u);  // 00514C23 mov dword ptr [eax], 0x00
    c.esp = c.esp + 0x4u;  // 00514C29 add esp, 0x04
    c.eax = 0x36B1A5u;  // 00514C2C mov eax, 0x36B1A5
    Push(c, c.eax);  // 00514C31 push eax
    Push(c, c.ecx);  // 00514C32 push ecx
    c.eax = c.esp;  // 00514C33 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 00514C35 mov [esp+0x40], esp
    W32(c.eax, c.esi);  // 00514C39 mov [eax], esi
    CallAt(c, 0x001AD3F0, 0x00514C40);  // 00514C3B call 0x001AD3F0
    Push(c, 0x10u);  // 00514C40 push 0x10
    CallAt(c, R32(0x922928u), 0x00514C48);  // 00514C42 call [0x00922928]
    c.edi = R32(c.esp + 0x64u);  // 00514C48 mov edi, [esp+0x64]
    c.esp = c.esp + 0xCu;  // 00514C4C add esp, 0x0C
    if (c.eax != 0) {  // 00514C51 jz 0x00514C68
        W32(c.eax, 0x7F4A28u);  // 00514C53 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x4F6C00u);  // 00514C59 mov dword ptr [eax+0x04], 0x4F6C00
        W32(c.eax + 0x8u, c.edi);  // 00514C60 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 00514C63 mov [eax+0x0C], esi
        goto loc_00514C6A;  // 00514C66 jmp 0x00514C6A
    }
    c.eax = 0u;  // 00514C68 xor eax, eax
loc_00514C6A:
    Push(c, 0x0u);  // 00514C6A push 0x00
    Push(c, c.eax);  // 00514C6C push eax
    Push(c, c.edi);  // 00514C6D push edi
    Push(c, 0x0u);  // 00514C6E push 0x00
    Push(c, 0x0u);  // 00514C70 push 0x00
    Push(c, 0x0u);  // 00514C72 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00514C7A);  // 00514C74 call [0x0092216C]
    Push(c, 0x18u);  // 00514C7A push 0x18
    CallAt(c, R32(0x922928u), 0x00514C82);  // 00514C7C call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 00514C82 add esp, 0x1C
    if (c.eax != 0) {  // 00514C87 jz 0x00514CAC
        c.ecx = R32(c.esp + 0x10u);  // 00514C89 mov ecx, [esp+0x10]
        c.edx = R32(c.esp + 0x14u);  // 00514C8D mov edx, [esp+0x14]
        W32(c.eax, 0x7FFBFCu);  // 00514C91 mov dword ptr [eax], 0x7FFBFC
        W32(c.eax + 0x4u, 0x4F2630u);  // 00514C97 mov dword ptr [eax+0x04], 0x4F2630
        W32(c.eax + 0x8u, c.edi);  // 00514C9E mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 00514CA1 mov [eax+0x0C], esi
        W32(c.eax + 0x10u, c.ecx);  // 00514CA4 mov [eax+0x10], ecx
        W32(c.eax + 0x14u, c.edx);  // 00514CA7 mov [eax+0x14], edx
        goto loc_00514CAE;  // 00514CAA jmp 0x00514CAE
    }
    c.eax = 0u;  // 00514CAC xor eax, eax
loc_00514CAE:
    Push(c, 0x0u);  // 00514CAE push 0x00
    Push(c, c.eax);  // 00514CB0 push eax
    Push(c, c.edi);  // 00514CB1 push edi
    Push(c, 0x0u);  // 00514CB2 push 0x00
    Push(c, 0x0u);  // 00514CB4 push 0x00
    Push(c, 0x0u);  // 00514CB6 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00514CBE);  // 00514CB8 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00514CBE add esp, 0x18
    c.eax = c.esp + 0x24u;  // 00514CC1 lea eax, [esp+0x24]
    Push(c, c.eax);  // 00514CC5 push eax
    c.ecx = c.esp + 0x14u;  // 00514CC6 lea ecx, [esp+0x14]
    CallAt(c, 0x00119A80, 0x00514CCF);  // 00514CCA call 0x00119A80
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x24u;  // 00514CD2 lea ecx, [esp+0x24]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 00514CD6 setnz bl
    CallAt(c, 0x0011D640, 0x00514CDE);  // 00514CD9 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 00514CE0 jz 0x00514D42
        Push(c, 0x82DDA8u);  // 00514CE2 push 0x82DDA8
        c.ecx = c.esp + 0x20u;  // 00514CE7 lea ecx, [esp+0x20]
        CallAt(c, 0x0011EB50, 0x00514CF0);  // 00514CEB call 0x0011EB50
        c.ecx = c.esp + 0x28u;  // 00514CF0 lea ecx, [esp+0x28]
        Push(c, c.ecx);  // 00514CF4 push ecx
        c.ecx = c.esp + 0x14u;  // 00514CF5 lea ecx, [esp+0x14]
        W8(c.esp + 0x54u, uint8_t(0x6u));  // 00514CF9 mov byte ptr [esp+0x54], 0x06
        CallAt(c, 0x00119A80, 0x00514D03);  // 00514CFE call 0x00119A80
        Push(c, 0x0u);  // 00514D03 push 0x00
        Push(c, 0x0u);  // 00514D05 push 0x00
        c.edx = c.esp + 0x24u;  // 00514D07 lea edx, [esp+0x24]
        Push(c, c.edx);  // 00514D0B push edx
        Push(c, c.eax);  // 00514D0C push eax
        W8(c.esp + 0x60u, uint8_t(0x7u));  // 00514D0D mov byte ptr [esp+0x60], 0x07
        CallAt(c, R32(0x9221CCu), 0x00514D18);  // 00514D12 call [0x009221CC]
        c.esp = c.esp + 0x10u;  // 00514D18 add esp, 0x10
        if (c.eax == 0xFFFFFFFFu) {  // 00514D1E jnz 0x00514D22
            c.eax = 0u;  // 00514D20 xor eax, eax
        }
        c.ecx = c.esp + 0x28u;  // 00514D22 lea ecx, [esp+0x28]
        W32(c.esp + 0x10u, c.eax);  // 00514D26 mov [esp+0x10], eax
        W8(c.esp + 0x50u, uint8_t(0x6u));  // 00514D2A mov byte ptr [esp+0x50], 0x06
        CallAt(c, 0x0011D640, 0x00514D34);  // 00514D2F call 0x0011D640
        c.ecx = c.esp + 0x1Cu;  // 00514D34 lea ecx, [esp+0x1C]
        W8(c.esp + 0x50u, uint8_t(0x2u));  // 00514D38 mov byte ptr [esp+0x50], 0x02
        CallAt(c, 0x0011D640, 0x00514D42);  // 00514D3D call 0x0011D640
    }
    c.eax = R32(c.esp + 0x5Cu);  // 00514D42 mov eax, [esp+0x5C]
    Push(c, c.eax);  // 00514D46 push eax
    c.ecx = c.esp + 0x38u;  // 00514D47 lea ecx, [esp+0x38]
    Push(c, 0x801908u);  // 00514D4B push 0x801908
    Push(c, c.ecx);  // 00514D50 push ecx
    CallAt(c, 0x0011A7D0, 0x00514D56);  // 00514D51 call 0x0011A7D0
    Push(c, 0x801904u);  // 00514D56 push 0x801904
    Push(c, c.eax);  // 00514D5B push eax
    c.edx = c.esp + 0x44u;  // 00514D5C lea edx, [esp+0x44]
    Push(c, c.edx);  // 00514D60 push edx
    W8(c.esp + 0x68u, uint8_t(0x8u));  // 00514D61 mov byte ptr [esp+0x68], 0x08
    CallAt(c, 0x0011EEC0, 0x00514D6B);  // 00514D66 call 0x0011EEC0
    c.edi = R32(c.esp + 0x2Cu);  // 00514D6B mov edi, [esp+0x2C]
    Push(c, c.edi);  // 00514D6F push edi
    Push(c, c.eax);  // 00514D70 push eax
    c.eax = c.esp + 0x4Cu;  // 00514D71 lea eax, [esp+0x4C]
    Push(c, c.eax);  // 00514D75 push eax
    W8(c.esp + 0x74u, uint8_t(0x9u));  // 00514D76 mov byte ptr [esp+0x74], 0x09
    CallAt(c, 0x0011B1C0, 0x00514D80);  // 00514D7B call 0x0011B1C0
    c.esp = c.esp + 0x20u;  // 00514D80 add esp, 0x20
    c.ecx = c.esp;  // 00514D83 mov ecx, esp
    W32(c.esp + 0x3Cu, c.esp);  // 00514D85 mov [esp+0x3C], esp
    Push(c, c.eax);  // 00514D89 push eax
    W8(c.esp + 0x58u, uint8_t(0xAu));  // 00514D8A mov byte ptr [esp+0x58], 0x0A
    CallAt(c, 0x0011D5E0, 0x00514D94);  // 00514D8F call 0x0011D5E0
    Push(c, c.esi);  // 00514D94 push esi
    CallAt(c, R32(0x922B54u), 0x00514D9B);  // 00514D95 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 00514D9B add esp, 0x08
    c.ecx = c.esp + 0x2Cu;  // 00514D9E lea ecx, [esp+0x2C]
    W8(c.esp + 0x50u, uint8_t(0x9u));  // 00514DA2 mov byte ptr [esp+0x50], 0x09
    CallAt(c, 0x0011D640, 0x00514DAC);  // 00514DA7 call 0x0011D640
    c.ecx = c.esp + 0x30u;  // 00514DAC lea ecx, [esp+0x30]
    W8(c.esp + 0x50u, uint8_t(0x8u));  // 00514DB0 mov byte ptr [esp+0x50], 0x08
    CallAt(c, 0x0011D640, 0x00514DBA);  // 00514DB5 call 0x0011D640
    c.ecx = c.esp + 0x34u;  // 00514DBA lea ecx, [esp+0x34]
    W8(c.esp + 0x50u, uint8_t(0x2u));  // 00514DBE mov byte ptr [esp+0x50], 0x02
    CallAt(c, 0x0011D640, 0x00514DC8);  // 00514DC3 call 0x0011D640
    Push(c, c.ecx);  // 00514DC8 push ecx
    c.edx = c.esp + 0x1Cu;  // 00514DC9 lea edx, [esp+0x1C]
    c.ecx = c.esp;  // 00514DCD mov ecx, esp
    W32(c.esp + 0x3Cu, c.esp);  // 00514DCF mov [esp+0x3C], esp
    Push(c, c.edx);  // 00514DD3 push edx
    CallAt(c, 0x0011D5E0, 0x00514DD9);  // 00514DD4 call 0x0011D5E0
    Push(c, c.esi);  // 00514DD9 push esi
    CallAt(c, R32(0x922C1Cu), 0x00514DE0);  // 00514DDA call [0x00922C1C]
    c.eax = R32(c.esp + 0x28u);  // 00514DE0 mov eax, [esp+0x28]
    c.edi = c.edi + 1u;  // 00514DE4 inc edi
    Push(c, c.eax);  // 00514DE5 push eax
    W32(c.esp + 0x20u, c.edi);  // 00514DE6 mov [esp+0x20], edi
    CallAt(c, R32(0x922B88u), 0x00514DF0);  // 00514DEA call [0x00922B88]
    c.ecx = 0u;  // 00514DF0 xor ecx, ecx
    c.esp = c.esp + 0xCu;  // 00514DF2 add esp, 0x0C
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 00514DF7 setnle cl
    c.eax = c.ecx;  // 00514DFA mov eax, ecx
    if (c.eax != 0) goto loc_00514B34;  // 00514DFE jnz 0x00514B34
    c.eax = R32(c.esp + 0x44u);  // 00514E04 mov eax, [esp+0x44]
    if (int32_t(c.eax) != 0) goto loc_00514E19;  // 00514E0A jnbe 0x00514E19
loc_00514E0C:
    Push(c, 0x4u);  // 00514E0C push 0x04
    Push(c, 0x1u);  // 00514E0E push 0x01
    c.ecx = c.esp + 0x44u;  // 00514E10 lea ecx, [esp+0x44]
    CallAt(c, 0x00015A90, 0x00514E19);  // 00514E14 call 0x00015A90
loc_00514E19:
    Push(c, 0x14u);  // 00514E19 push 0x14
    CallAt(c, R32(0x922928u), 0x00514E21);  // 00514E1B call [0x00922928]
    c.ebx = R32(c.esp + 0x40u);  // 00514E21 mov ebx, [esp+0x40]
    c.esi = R32(c.esp + 0x5Cu);  // 00514E25 mov esi, [esp+0x5C]
    c.esp = c.esp + 0x4u;  // 00514E29 add esp, 0x04
    ua = c.eax;
    c.ebp = 0x509FF0u;  // 00514E2E mov ebp, 0x509FF0
    if (ua != 0) {  // 00514E33 jz 0x00514E4F
        W32(c.eax, 0x7F4AF4u);  // 00514E35 mov dword ptr [eax], 0x7F4AF4
        W32(c.eax + 0x4u, c.ebp);  // 00514E3B mov [eax+0x04], ebp
        W32(c.eax + 0x8u, c.esi);  // 00514E3E mov [eax+0x08], esi
        c.edx = R32(c.ebx);  // 00514E41 mov edx, [ebx]
        W32(c.eax + 0xCu, c.edx);  // 00514E43 mov [eax+0x0C], edx
        W32(c.eax + 0x10u, 0x1u);  // 00514E46 mov dword ptr [eax+0x10], 0x01
        goto loc_00514E51;  // 00514E4D jmp 0x00514E51
    }
    c.eax = 0u;  // 00514E4F xor eax, eax
loc_00514E51:
    Push(c, 0x0u);  // 00514E51 push 0x00
    Push(c, c.eax);  // 00514E53 push eax
    Push(c, c.esi);  // 00514E54 push esi
    Push(c, 0x0u);  // 00514E55 push 0x00
    Push(c, 0x0u);  // 00514E57 push 0x00
    Push(c, 0x0u);  // 00514E59 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00514E61);  // 00514E5B call [0x0092216C]
    c.eax = R32(c.esp + 0x5Cu);  // 00514E61 mov eax, [esp+0x5C]
    c.esp = c.esp + 0x18u;  // 00514E65 add esp, 0x18
    if (c.eax > 0x1u) {  // 00514E6B jbe 0x00514E72
        c.edi = c.ebx + 0x4u;  // 00514E6D lea edi, [ebx+0x04]
        goto loc_00514E8A;  // 00514E70 jmp 0x00514E8A
    }
    Push(c, 0x5u);  // 00514E72 push 0x05
    Push(c, 0x2u);  // 00514E74 push 0x02
    c.ecx = c.esp + 0x44u;  // 00514E76 lea ecx, [esp+0x44]
    CallAt(c, 0x00015A90, 0x00514E7F);  // 00514E7A call 0x00015A90
    c.edi = R32(c.esp + 0x3Cu);  // 00514E7F mov edi, [esp+0x3C]
    c.ebx = R32(c.esp + 0x3Cu);  // 00514E83 mov ebx, [esp+0x3C]
    c.edi = c.edi + 0x4u;  // 00514E87 add edi, 0x04
loc_00514E8A:
    Push(c, 0x14u);  // 00514E8A push 0x14
    CallAt(c, R32(0x922928u), 0x00514E92);  // 00514E8C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00514E92 add esp, 0x04
    if (c.eax != 0) {  // 00514E97 jz 0x00514EB3
        W32(c.eax, 0x7F4AF4u);  // 00514E99 mov dword ptr [eax], 0x7F4AF4
        W32(c.eax + 0x4u, c.ebp);  // 00514E9F mov [eax+0x04], ebp
        W32(c.eax + 0x8u, c.esi);  // 00514EA2 mov [eax+0x08], esi
        c.ecx = R32(c.edi);  // 00514EA5 mov ecx, [edi]
        W32(c.eax + 0xCu, c.ecx);  // 00514EA7 mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, 0x2u);  // 00514EAA mov dword ptr [eax+0x10], 0x02
        goto loc_00514EB5;  // 00514EB1 jmp 0x00514EB5
    }
    c.eax = 0u;  // 00514EB3 xor eax, eax
loc_00514EB5:
    Push(c, 0x0u);  // 00514EB5 push 0x00
    Push(c, c.eax);  // 00514EB7 push eax
    Push(c, c.esi);  // 00514EB8 push esi
    Push(c, 0x0u);  // 00514EB9 push 0x00
    Push(c, 0x0u);  // 00514EBB push 0x00
    Push(c, 0x0u);  // 00514EBD push 0x00
    CallAt(c, R32(0x92216Cu), 0x00514EC5);  // 00514EBF call [0x0092216C]
    c.eax = R32(c.esp + 0x5Cu);  // 00514EC5 mov eax, [esp+0x5C]
    c.esp = c.esp + 0x18u;  // 00514EC9 add esp, 0x18
    if (c.eax > 0x2u) {  // 00514ECF jbe 0x00514ED6
        c.edi = c.ebx + 0x8u;  // 00514ED1 lea edi, [ebx+0x08]
        goto loc_00514EEE;  // 00514ED4 jmp 0x00514EEE
    }
    Push(c, 0x6u);  // 00514ED6 push 0x06
    Push(c, 0x3u);  // 00514ED8 push 0x03
    c.ecx = c.esp + 0x44u;  // 00514EDA lea ecx, [esp+0x44]
    CallAt(c, 0x00015A90, 0x00514EE3);  // 00514EDE call 0x00015A90
    c.edi = R32(c.esp + 0x3Cu);  // 00514EE3 mov edi, [esp+0x3C]
    c.ebx = R32(c.esp + 0x3Cu);  // 00514EE7 mov ebx, [esp+0x3C]
    c.edi = c.edi + 0x8u;  // 00514EEB add edi, 0x08
loc_00514EEE:
    Push(c, 0x14u);  // 00514EEE push 0x14
    CallAt(c, R32(0x922928u), 0x00514EF6);  // 00514EF0 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00514EF6 add esp, 0x04
    if (c.eax != 0) {  // 00514EFB jz 0x00514F17
        W32(c.eax, 0x7F4AF4u);  // 00514EFD mov dword ptr [eax], 0x7F4AF4
        W32(c.eax + 0x4u, c.ebp);  // 00514F03 mov [eax+0x04], ebp
        W32(c.eax + 0x8u, c.esi);  // 00514F06 mov [eax+0x08], esi
        c.edx = R32(c.edi);  // 00514F09 mov edx, [edi]
        W32(c.eax + 0xCu, c.edx);  // 00514F0B mov [eax+0x0C], edx
        W32(c.eax + 0x10u, 0x3u);  // 00514F0E mov dword ptr [eax+0x10], 0x03
        goto loc_00514F19;  // 00514F15 jmp 0x00514F19
    }
    c.eax = 0u;  // 00514F17 xor eax, eax
loc_00514F19:
    Push(c, 0x0u);  // 00514F19 push 0x00
    Push(c, c.eax);  // 00514F1B push eax
    Push(c, c.esi);  // 00514F1C push esi
    Push(c, 0x0u);  // 00514F1D push 0x00
    Push(c, 0x0u);  // 00514F1F push 0x00
    Push(c, 0x0u);  // 00514F21 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00514F29);  // 00514F23 call [0x0092216C]
    c.eax = R32(0x921DBCu);  // 00514F29 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x18u;  // 00514F2E add esp, 0x18
    if (c.eax != 0) {  // 00514F33 jz 0x00514F3A
        c.esi = c.eax + 0x4u;  // 00514F35 lea esi, [eax+0x04]
        goto loc_00514F3C;  // 00514F38 jmp 0x00514F3C
    }
    c.esi = 0u;  // 00514F3A xor esi, esi
loc_00514F3C:
    c.eax = 0x2D36ED4Eu;  // 00514F3C mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 00514F41 push eax
    c.eax = R32(0x922EC0u);  // 00514F42 mov eax, [0x00922EC0]
    Push(c, c.eax);  // 00514F47 push eax
    Push(c, c.ecx);  // 00514F48 push ecx
    c.edx = c.esp + 0x24u;  // 00514F49 lea edx, [esp+0x24]
    c.ecx = c.esp;  // 00514F4D mov ecx, esp
    W32(c.esp + 0x64u, c.esp);  // 00514F4F mov [esp+0x64], esp
    Push(c, c.edx);  // 00514F53 push edx
    CallAt(c, 0x0011D5E0, 0x00514F59);  // 00514F54 call 0x0011D5E0
    Push(c, c.ecx);  // 00514F59 push ecx
    c.ecx = R32(c.esi);  // 00514F5A mov ecx, [esi]
    c.eax = c.esp;  // 00514F5C mov eax, esp
    W32(c.esp + 0x68u, c.esp);  // 00514F5E mov [esp+0x68], esp
    W32(c.eax, c.ecx);  // 00514F62 mov [eax], ecx
    CallAt(c, 0x00513E30, 0x00514F69);  // 00514F64 call 0x00513E30
    c.esp = c.esp + 0x10u;  // 00514F69 add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 00514F6C lea ecx, [esp+0x18]
    W8(c.esp + 0x50u, uint8_t(0x1u));  // 00514F70 mov byte ptr [esp+0x50], 0x01
    CallAt(c, 0x0011D640, 0x00514F7A);  // 00514F75 call 0x0011D640
    ua = c.ebx;
    W32(c.esp + 0x50u, 0xFFFFFFFFu);  // 00514F7C mov dword ptr [esp+0x50], 0xFFFFFFFF
    if (ua != 0) {  // 00514F84 jz 0x00514F8F
        Push(c, c.ebx);  // 00514F86 push ebx
        CallAt(c, 0x002F5E10, 0x00514F8C);  // 00514F87 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00514F8C add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x48u);  // 00514F8F mov ecx, [esp+0x48]
    c.edi = Pop(c);  // 00514F93 pop edi
    c.esi = Pop(c);  // 00514F94 pop esi
    c.ebp = Pop(c);  // 00514F95 pop ebp
    W32(c.fs_base, c.ecx);  // 00514F96 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00514F9D pop ebx
    c.esp = c.esp + 0x44u;  // 00514F9E add esp, 0x44
    return Ret(c);  // 00514FA1 ret
}

// BroLvl_kasserine_pass_Event3TankCommander_WaitOnObject_517C30 (00517C30): a piece of BroLvl_kasserine_pass_Event3TankCommander (+0xBD0); the texts event2_foxhole_1_0_bleh, targetname, molloy2534, stuart, us_tank1, v_stuart, e3_hawkins_tank_commander, e3_denley_tank_commander; calls BroLvl_kasserine_pass_WaitOnObject_4FB4F0, BroLvl_kasserine_pass_SpawnDestroyMeVehicles, BroLvl_kasspass_LoadVehicleSets, ScriptString_FromText, ScriptString_Release, Scr_WaitOnObject, BroLvl_kasspass_WalkTargetChain; the script interface's 0x922928, 0x92216C, 0x9221C4, 0x922B20, 0x9227F4, 0x92249C, 0x9221D0, 0x922AF8, 0x922AF0, 0x9222FC, 0x9221CC, 0x922AC0, 0x922AB8, 0x9226F8; an SEH frame
void BroLvl_kasserine_pass_Event3TankCommander_WaitOnObject_517C30(X86Context& c) {
    c.eax = R32(c.fs_base);  // 00517C30 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00517C36 push 0xFFFFFFFF
    Push(c, 0x34855Eu);  // 00517C38 push 0x34855E
    Push(c, c.eax);  // 00517C3D push eax
    W32(c.fs_base, c.esp);  // 00517C3E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x38u;  // 00517C45 sub esp, 0x38
    Push(c, c.ebx);  // 00517C48 push ebx
    Push(c, c.esi);  // 00517C49 push esi
    Push(c, c.edi);  // 00517C4A push edi
    Push(c, c.ecx);  // 00517C4B push ecx
    c.eax = 0x1u;  // 00517C4C mov eax, 0x01
    c.ecx = c.esp;  // 00517C51 mov ecx, esp
    Push(c, c.eax);  // 00517C53 push eax
    W8(c.ecx, uint8_t(0x0u));  // 00517C54 mov byte ptr [ecx], 0x00
    CallAt(c, 0x004FB4F0, 0x00517C5C);  // 00517C57 call 0x004FB4F0
    c.eax = R32(0x921DBCu);  // 00517C5C mov eax, [0x00921DBC]
    c.esp = c.esp + 0x8u;  // 00517C61 add esp, 0x08
    if (c.eax != 0) {  // 00517C66 jz 0x00517C6D
        c.ecx = c.eax + 0x4u;  // 00517C68 lea ecx, [eax+0x04]
        goto loc_00517C6F;  // 00517C6B jmp 0x00517C6F
    }
    c.ecx = 0u;  // 00517C6D xor ecx, ecx
loc_00517C6F:
    Push(c, c.ecx);  // 00517C6F push ecx
    c.ecx = R32(c.ecx);  // 00517C70 mov ecx, [ecx]
    c.eax = c.esp;  // 00517C72 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00517C74 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 00517C78 mov [eax], ecx
    CallAt(c, 0x004F3EB0, 0x00517C7F);  // 00517C7A call 0x004F3EB0
    CallAt(c, 0x004FB580, 0x00517C84);  // 00517C7F call 0x004FB580
    c.eax = 0x1u;  // 00517C84 mov eax, 0x01
    c.ecx = c.esp;  // 00517C89 mov ecx, esp
    Push(c, c.eax);  // 00517C8B push eax
    W8(c.ecx, uint8_t(0x0u));  // 00517C8C mov byte ptr [ecx], 0x00
    CallAt(c, 0x004FB4F0, 0x00517C94);  // 00517C8F call 0x004FB4F0
    Push(c, 0xCu);  // 00517C94 push 0x0C
    CallAt(c, R32(0x922928u), 0x00517C9C);  // 00517C96 call [0x00922928]
    c.ecx = R32(c.esp + 0x60u);  // 00517C9C mov ecx, [esp+0x60]
    c.esp = c.esp + 0xCu;  // 00517CA0 add esp, 0x0C
    if (c.eax != 0) {  // 00517CA5 jz 0x00517CB9
        W32(c.eax, 0x7F5BA0u);  // 00517CA7 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4EB3C0u);  // 00517CAD mov dword ptr [eax+0x04], 0x4EB3C0
        W32(c.eax + 0x8u, c.ecx);  // 00517CB4 mov [eax+0x08], ecx
        goto loc_00517CBB;  // 00517CB7 jmp 0x00517CBB
    }
    c.eax = 0u;  // 00517CB9 xor eax, eax
loc_00517CBB:
    Push(c, 0x0u);  // 00517CBB push 0x00
    Push(c, c.eax);  // 00517CBD push eax
    Push(c, c.ecx);  // 00517CBE push ecx
    Push(c, 0x0u);  // 00517CBF push 0x00
    Push(c, 0x0u);  // 00517CC1 push 0x00
    Push(c, 0x0u);  // 00517CC3 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00517CCB);  // 00517CC5 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00517CCB add esp, 0x18
    Push(c, 0x801B84u);  // 00517CCE push 0x801B84
    c.ecx = c.esp + 0x58u;  // 00517CD3 lea ecx, [esp+0x58]
    CallAt(c, 0x0011EB50, 0x00517CDC);  // 00517CD7 call 0x0011EB50
    Push(c, 0x0u);  // 00517CDC push 0x00
    Push(c, 0x0u);  // 00517CDE push 0x00
    Push(c, 0x0u);  // 00517CE0 push 0x00
    c.edx = c.esp + 0x60u;  // 00517CE2 lea edx, [esp+0x60]
    Push(c, 0xD786B4Cu);  // 00517CE6 push 0xD786B4C
    Push(c, c.edx);  // 00517CEB push edx
    W32(c.esp + 0x60u, 0x0u);  // 00517CEC mov dword ptr [esp+0x60], 0x00
    CallAt(c, R32(0x9221C4u), 0x00517CFA);  // 00517CF4 call [0x009221C4]
    c.edi = c.edi | 0xFFFFFFFFu;  // 00517CFA or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 00517CFD add esp, 0x14
    c.ecx = c.esp + 0x54u;  // 00517D00 lea ecx, [esp+0x54]
    c.esi = c.eax;  // 00517D04 mov esi, eax
    W32(c.esp + 0x4Cu, c.edi);  // 00517D06 mov [esp+0x4C], edi
    CallAt(c, 0x0011D640, 0x00517D0F);  // 00517D0A call 0x0011D640
    c.eax = c.esp + 0x20u;  // 00517D0F lea eax, [esp+0x20]
    Push(c, c.esi);  // 00517D13 push esi
    Push(c, c.eax);  // 00517D14 push eax
    CallAt(c, R32(0x922B20u), 0x00517D1B);  // 00517D15 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00517D1B mov ecx, [eax]
    W32(c.esp + 0x1Cu, c.ecx);  // 00517D1D mov [esp+0x1C], ecx
    c.edx = R32(c.eax + 0x4u);  // 00517D21 mov edx, [eax+0x04]
    W32(c.esp + 0x20u, c.edx);  // 00517D24 mov [esp+0x20], edx
    c.edx = R32(0x921DD0u);  // 00517D28 mov edx, [0x00921DD0]
    c.eax = R32(c.eax + 0x8u);  // 00517D2E mov eax, [eax+0x08]
    c.ecx = c.esp + 0x1Cu;  // 00517D31 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00517D35 push ecx
    Push(c, c.edx);  // 00517D36 push edx
    W32(c.esp + 0x2Cu, c.eax);  // 00517D37 mov [esp+0x2C], eax
    CallAt(c, R32(0x9227F4u), 0x00517D41);  // 00517D3B call [0x009227F4]
    c.eax = c.esp + 0x30u;  // 00517D41 lea eax, [esp+0x30]
    Push(c, c.esi);  // 00517D45 push esi
    Push(c, c.eax);  // 00517D46 push eax
    CallAt(c, R32(0x922B20u), 0x00517D4D);  // 00517D47 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00517D4D mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00517D4F mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00517D52 mov eax, [eax+0x08]
    Push(c, c.eax);  // 00517D55 push eax
    Push(c, c.edx);  // 00517D56 push edx
    Push(c, c.ecx);  // 00517D57 push ecx
    CallAt(c, R32(0x92249Cu), 0x00517D5E);  // 00517D58 call [0x0092249C]
    Push(c, c.eax);  // 00517D5E push eax
    CallAt(c, 0x0011E780, 0x00517D64);  // 00517D5F call 0x0011E780
    c.esp = c.esp + 0x28u;  // 00517D64 add esp, 0x28
    Push(c, 0x82DDA8u);  // 00517D67 push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 00517D6C lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00517D75);  // 00517D70 call 0x0011EB50
    Push(c, 0x801B78u);  // 00517D75 push 0x801B78
    c.ecx = c.esp + 0x58u;  // 00517D7A lea ecx, [esp+0x58]
    W32(c.esp + 0x50u, 0x1u);  // 00517D7E mov dword ptr [esp+0x50], 0x01
    CallAt(c, 0x0011EB50, 0x00517D8B);  // 00517D86 call 0x0011EB50
    Push(c, 0x0u);  // 00517D8B push 0x00
    Push(c, 0x0u);  // 00517D8D push 0x00
    c.ecx = c.esp + 0x14u;  // 00517D8F lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00517D93 push ecx
    c.edx = c.esp + 0x60u;  // 00517D94 lea edx, [esp+0x60]
    Push(c, c.edx);  // 00517D98 push edx
    W8(c.esp + 0x5Cu, uint8_t(0x2u));  // 00517D99 mov byte ptr [esp+0x5C], 0x02
    CallAt(c, R32(0x9221D0u), 0x00517DA4);  // 00517D9E call [0x009221D0]
    Push(c, c.eax);  // 00517DA4 push eax
    c.eax = c.esp + 0x24u;  // 00517DA5 lea eax, [esp+0x24]
    Push(c, c.eax);  // 00517DA9 push eax
    CallAt(c, 0x004EBA00, 0x00517DAF);  // 00517DAA call 0x004EBA00
    c.esi = R32(c.eax);  // 00517DAF mov esi, [eax]
    c.esp = c.esp + 0x18u;  // 00517DB1 add esp, 0x18
    c.ecx = c.esp + 0x54u;  // 00517DB4 lea ecx, [esp+0x54]
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 00517DB8 mov byte ptr [esp+0x4C], 0x01
    CallAt(c, 0x0011D640, 0x00517DC2);  // 00517DBD call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 00517DC2 lea ecx, [esp+0x0C]
    W32(c.esp + 0x4Cu, c.edi);  // 00517DC6 mov [esp+0x4C], edi
    CallAt(c, 0x0011D640, 0x00517DCF);  // 00517DCA call 0x0011D640
    Push(c, 0x800940u);  // 00517DCF push 0x800940
    c.ecx = c.esp + 0x14u;  // 00517DD4 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00517DDD);  // 00517DD8 call 0x0011EB50
    Push(c, 0x801B6Cu);  // 00517DDD push 0x801B6C
    c.ecx = c.esp + 0x10u;  // 00517DE2 lea ecx, [esp+0x10]
    W32(c.esp + 0x50u, 0x3u);  // 00517DE6 mov dword ptr [esp+0x50], 0x03
    CallAt(c, 0x0011EB50, 0x00517DF3);  // 00517DEE call 0x0011EB50
    SetLow8(c.ebx, 0x4u);  // 00517DF3 mov bl, 0x04
    Push(c, 0x7FF18Cu);  // 00517DF5 push 0x7FF18C
    c.ecx = c.esp + 0x58u;  // 00517DFA lea ecx, [esp+0x58]
    W8(c.esp + 0x50u, uint8_t((c.ebx & 0xFF)));  // 00517DFE mov byte ptr [esp+0x50], bl
    CallAt(c, 0x0011EB50, 0x00517E07);  // 00517E02 call 0x0011EB50
    c.ecx = c.esp + 0x2Cu;  // 00517E07 lea ecx, [esp+0x2C]
    Push(c, c.esi);  // 00517E0B push esi
    Push(c, c.ecx);  // 00517E0C push ecx
    W8(c.esp + 0x54u, uint8_t(0x5u));  // 00517E0D mov byte ptr [esp+0x54], 0x05
    CallAt(c, R32(0x922AF8u), 0x00517E18);  // 00517E12 call [0x00922AF8]
    c.edx = R32(c.eax);  // 00517E18 mov edx, [eax]
    W32(c.esp + 0x1Cu, c.edx);  // 00517E1A mov [esp+0x1C], edx
    c.ecx = R32(c.eax + 0x4u);  // 00517E1E mov ecx, [eax+0x04]
    W32(c.esp + 0x20u, c.ecx);  // 00517E21 mov [esp+0x20], ecx
    c.edx = R32(c.eax + 0x8u);  // 00517E25 mov edx, [eax+0x08]
    c.eax = c.esp + 0x40u;  // 00517E28 lea eax, [esp+0x40]
    Push(c, c.esi);  // 00517E2C push esi
    Push(c, c.eax);  // 00517E2D push eax
    W32(c.esp + 0x2Cu, c.edx);  // 00517E2E mov [esp+0x2C], edx
    CallAt(c, R32(0x922AF0u), 0x00517E38);  // 00517E32 call [0x00922AF0]
    c.ecx = R32(c.eax);  // 00517E38 mov ecx, [eax]
    W32(c.esp + 0x30u, c.ecx);  // 00517E3A mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x4u);  // 00517E3E mov edx, [eax+0x04]
    c.ecx = R32(0x921DBCu);  // 00517E41 mov ecx, [0x00921DBC]
    W32(c.esp + 0x34u, c.edx);  // 00517E47 mov [esp+0x34], edx
    c.eax = R32(c.eax + 0x8u);  // 00517E4B mov eax, [eax+0x08]
    W32(c.esp + 0x38u, c.eax);  // 00517E4E mov [esp+0x38], eax
    c.eax = R32(c.ecx + 0x844u);  // 00517E52 mov eax, [ecx+0x844]
    Push(c, c.eax);  // 00517E58 push eax
    c.edx = c.esp + 0x28u;  // 00517E59 lea edx, [esp+0x28]
    Push(c, c.edx);  // 00517E5D push edx
    c.eax = c.esp + 0x38u;  // 00517E5E lea eax, [esp+0x38]
    Push(c, c.eax);  // 00517E62 push eax
    c.ecx = c.esp + 0x2Cu;  // 00517E63 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 00517E67 push ecx
    c.edx = c.esp + 0x2Cu;  // 00517E68 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 00517E6C push edx
    c.eax = c.esp + 0x78u;  // 00517E6D lea eax, [esp+0x78]
    Push(c, c.eax);  // 00517E71 push eax
    CallAt(c, R32(0x9222FCu), 0x00517E78);  // 00517E72 call [0x009222FC]
    c.esp = c.esp + 0x28u;  // 00517E78 add esp, 0x28
    c.ecx = c.esp + 0x54u;  // 00517E7B lea ecx, [esp+0x54]
    c.esi = c.eax;  // 00517E7F mov esi, eax
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 00517E81 mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x00517E8A);  // 00517E85 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 00517E8A lea ecx, [esp+0x0C]
    W8(c.esp + 0x4Cu, uint8_t(0x3u));  // 00517E8E mov byte ptr [esp+0x4C], 0x03
    CallAt(c, 0x0011D640, 0x00517E98);  // 00517E93 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00517E98 lea ecx, [esp+0x10]
    W32(c.esp + 0x4Cu, c.edi);  // 00517E9C mov [esp+0x4C], edi
    CallAt(c, 0x0011D640, 0x00517EA5);  // 00517EA0 call 0x0011D640
    c.ecx = R32(0x921DBCu);  // 00517EA5 mov ecx, [0x00921DBC]
    W32(c.ecx + 0x92Cu, c.esi);  // 00517EAB mov [ecx+0x92C], esi
    Push(c, 0x82DDA8u);  // 00517EB1 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 00517EB6 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00517EBF);  // 00517EBA call 0x0011EB50
    c.ebx = 0x6u;  // 00517EBF mov ebx, 0x06
    Push(c, 0x801B38u);  // 00517EC4 push 0x801B38
    c.ecx = c.esp + 0x58u;  // 00517EC9 lea ecx, [esp+0x58]
    W32(c.esp + 0x50u, c.ebx);  // 00517ECD mov [esp+0x50], ebx
    CallAt(c, 0x0011EB50, 0x00517ED6);  // 00517ED1 call 0x0011EB50
    Push(c, 0x0u);  // 00517ED6 push 0x00
    Push(c, 0x0u);  // 00517ED8 push 0x00
    c.edx = c.esp + 0x18u;  // 00517EDA lea edx, [esp+0x18]
    W8(c.esp + 0x54u, uint8_t(0x7u));  // 00517EDE mov byte ptr [esp+0x54], 0x07
    Push(c, c.edx);  // 00517EE3 push edx
    c.eax = c.esp + 0x60u;  // 00517EE4 lea eax, [esp+0x60]
    Push(c, c.eax);  // 00517EE8 push eax
    CallAt(c, R32(0x9221CCu), 0x00517EEF);  // 00517EE9 call [0x009221CC]
    c.esi = c.eax;  // 00517EEF mov esi, eax
    c.esp = c.esp + 0x10u;  // 00517EF1 add esp, 0x10
    if (c.esi == c.edi) {  // 00517EF6 jnz 0x00517EFA
        c.esi = 0u;  // 00517EF8 xor esi, esi
    }
    c.ecx = c.esp + 0x54u;  // 00517EFA lea ecx, [esp+0x54]
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 00517EFE mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x00517F07);  // 00517F02 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00517F07 lea ecx, [esp+0x10]
    W32(c.esp + 0x4Cu, c.edi);  // 00517F0B mov [esp+0x4C], edi
    CallAt(c, 0x0011D640, 0x00517F14);  // 00517F0F call 0x0011D640
    c.ecx = c.esp + 0x38u;  // 00517F14 lea ecx, [esp+0x38]
    Push(c, c.esi);  // 00517F18 push esi
    Push(c, c.ecx);  // 00517F19 push ecx
    CallAt(c, R32(0x922AC0u), 0x00517F20);  // 00517F1A call [0x00922AC0]
    c.edx = R32(c.eax);  // 00517F20 mov edx, [eax]
    W32(c.esp + 0x28u, c.edx);  // 00517F22 mov [esp+0x28], edx
    c.ecx = R32(c.eax + 0x4u);  // 00517F26 mov ecx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.ecx);  // 00517F29 mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x8u);  // 00517F2D mov edx, [eax+0x08]
    c.eax = c.esp + 0x34u;  // 00517F30 lea eax, [esp+0x34]
    Push(c, c.esi);  // 00517F34 push esi
    Push(c, c.eax);  // 00517F35 push eax
    W32(c.esp + 0x38u, c.edx);  // 00517F36 mov [esp+0x38], edx
    CallAt(c, R32(0x922AB8u), 0x00517F40);  // 00517F3A call [0x00922AB8]
    c.ecx = R32(c.eax);  // 00517F40 mov ecx, [eax]
    W32(c.esp + 0x24u, c.ecx);  // 00517F42 mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x4u);  // 00517F46 mov edx, [eax+0x04]
    c.ecx = R32(0x921DBCu);  // 00517F49 mov ecx, [0x00921DBC]
    W32(c.esp + 0x28u, c.edx);  // 00517F4F mov [esp+0x28], edx
    c.eax = R32(c.eax + 0x8u);  // 00517F53 mov eax, [eax+0x08]
    Push(c, 0x1u);  // 00517F56 push 0x01
    W32(c.esp + 0x30u, c.eax);  // 00517F58 mov [esp+0x30], eax
    c.eax = R32(c.ecx + 0x880u);  // 00517F5C mov eax, [ecx+0x880]
    c.edx = c.esp + 0x34u;  // 00517F62 lea edx, [esp+0x34]
    Push(c, c.edx);  // 00517F66 push edx
    c.ecx = c.esp + 0x2Cu;  // 00517F67 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 00517F6B push ecx
    Push(c, c.eax);  // 00517F6C push eax
    CallAt(c, R32(0x9226F8u), 0x00517F73);  // 00517F6D call [0x009226F8]
    c.esp = c.esp + 0x20u;  // 00517F73 add esp, 0x20
    Push(c, 0x82DDA8u);  // 00517F76 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 00517F7B lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00517F84);  // 00517F7F call 0x0011EB50
    c.ebx = 0x8u;  // 00517F84 mov ebx, 0x08
    Push(c, 0x801B1Cu);  // 00517F89 push 0x801B1C
    c.ecx = c.esp + 0x58u;  // 00517F8E lea ecx, [esp+0x58]
    W32(c.esp + 0x50u, c.ebx);  // 00517F92 mov [esp+0x50], ebx
    CallAt(c, 0x0011EB50, 0x00517F9B);  // 00517F96 call 0x0011EB50
    Push(c, 0x0u);  // 00517F9B push 0x00
    Push(c, 0x0u);  // 00517F9D push 0x00
    c.edx = c.esp + 0x18u;  // 00517F9F lea edx, [esp+0x18]
    Push(c, c.edx);  // 00517FA3 push edx
    c.eax = c.esp + 0x60u;  // 00517FA4 lea eax, [esp+0x60]
    Push(c, c.eax);  // 00517FA8 push eax
    W8(c.esp + 0x5Cu, uint8_t(0x9u));  // 00517FA9 mov byte ptr [esp+0x5C], 0x09
    CallAt(c, R32(0x9221CCu), 0x00517FB4);  // 00517FAE call [0x009221CC]
    c.esi = c.eax;  // 00517FB4 mov esi, eax
    c.esp = c.esp + 0x10u;  // 00517FB6 add esp, 0x10
    if (c.esi == c.edi) {  // 00517FBB jnz 0x00517FBF
        c.esi = 0u;  // 00517FBD xor esi, esi
    }
    c.ecx = c.esp + 0x54u;  // 00517FBF lea ecx, [esp+0x54]
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 00517FC3 mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x00517FCC);  // 00517FC7 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00517FCC lea ecx, [esp+0x10]
    W32(c.esp + 0x4Cu, c.edi);  // 00517FD0 mov [esp+0x4C], edi
    CallAt(c, 0x0011D640, 0x00517FD9);  // 00517FD4 call 0x0011D640
    c.ecx = c.esp + 0x38u;  // 00517FD9 lea ecx, [esp+0x38]
    Push(c, c.esi);  // 00517FDD push esi
    Push(c, c.ecx);  // 00517FDE push ecx
    CallAt(c, R32(0x922AC0u), 0x00517FE5);  // 00517FDF call [0x00922AC0]
    c.edx = R32(c.eax);  // 00517FE5 mov edx, [eax]
    W32(c.esp + 0x28u, c.edx);  // 00517FE7 mov [esp+0x28], edx
    c.ecx = R32(c.eax + 0x4u);  // 00517FEB mov ecx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.ecx);  // 00517FEE mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x8u);  // 00517FF2 mov edx, [eax+0x08]
    c.eax = c.esp + 0x34u;  // 00517FF5 lea eax, [esp+0x34]
    Push(c, c.esi);  // 00517FF9 push esi
    Push(c, c.eax);  // 00517FFA push eax
    W32(c.esp + 0x38u, c.edx);  // 00517FFB mov [esp+0x38], edx
    CallAt(c, R32(0x922AB8u), 0x00518005);  // 00517FFF call [0x00922AB8]
    c.ecx = R32(c.eax);  // 00518005 mov ecx, [eax]
    W32(c.esp + 0x24u, c.ecx);  // 00518007 mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x4u);  // 0051800B mov edx, [eax+0x04]
    W32(c.esp + 0x28u, c.edx);  // 0051800E mov [esp+0x28], edx
    c.eax = R32(c.eax + 0x8u);  // 00518012 mov eax, [eax+0x08]
    Push(c, 0x1u);  // 00518015 push 0x01
    W32(c.esp + 0x30u, c.eax);  // 00518017 mov [esp+0x30], eax
    c.eax = R32(0x921DBCu);  // 0051801B mov eax, [0x00921DBC]
    c.ecx = c.esp + 0x34u;  // 00518020 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 00518024 push ecx
    c.ecx = R32(c.eax + 0x974u);  // 00518025 mov ecx, [eax+0x974]
    c.edx = c.esp + 0x2Cu;  // 0051802B lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0051802F push edx
    Push(c, c.ecx);  // 00518030 push ecx
    CallAt(c, R32(0x9226F8u), 0x00518037);  // 00518031 call [0x009226F8]
    c.eax = R32(0x921DBCu);  // 00518037 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x20u;  // 0051803C add esp, 0x20
    if (c.eax != 0) {  // 00518041 jz 0x00518048
        c.eax = c.eax + 0x4u;  // 00518043 add eax, 0x04
        goto loc_0051804A;  // 00518046 jmp 0x0051804A
    }
    c.eax = 0u;  // 00518048 xor eax, eax
loc_0051804A:
    c.esi = R32(c.eax);  // 0051804A mov esi, [eax]
    Push(c, 0xCu);  // 0051804C push 0x0C
    CallAt(c, R32(0x922928u), 0x00518054);  // 0051804E call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00518054 add esp, 0x04
    if (c.eax != 0) {  // 00518059 jz 0x0051806D
        W32(c.eax, 0x7F5BA0u);  // 0051805B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x517060u);  // 00518061 mov dword ptr [eax+0x04], 0x517060
        W32(c.eax + 0x8u, c.esi);  // 00518068 mov [eax+0x08], esi
        goto loc_0051806F;  // 0051806B jmp 0x0051806F
    }
    c.eax = 0u;  // 0051806D xor eax, eax
loc_0051806F:
    Push(c, 0x0u);  // 0051806F push 0x00
    Push(c, c.eax);  // 00518071 push eax
    Push(c, c.esi);  // 00518072 push esi
    Push(c, 0x0u);  // 00518073 push 0x00
    Push(c, 0x0u);  // 00518075 push 0x00
    Push(c, 0x0u);  // 00518077 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0051807F);  // 00518079 call [0x0092216C]
    c.eax = R32(0x921DBCu);  // 0051807F mov eax, [0x00921DBC]
    c.esp = c.esp + 0x18u;  // 00518084 add esp, 0x18
    if (c.eax != 0) {  // 00518089 jz 0x00518090
        c.eax = c.eax + 0x4u;  // 0051808B add eax, 0x04
        goto loc_00518092;  // 0051808E jmp 0x00518092
    }
    c.eax = 0u;  // 00518090 xor eax, eax
loc_00518092:
    c.esi = R32(c.eax);  // 00518092 mov esi, [eax]
    Push(c, 0xCu);  // 00518094 push 0x0C
    CallAt(c, R32(0x922928u), 0x0051809C);  // 00518096 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0051809C add esp, 0x04
    if (c.eax != 0) {  // 005180A1 jz 0x005180B5
        W32(c.eax, 0x7F5BA0u);  // 005180A3 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4EDD90u);  // 005180A9 mov dword ptr [eax+0x04], 0x4EDD90
        W32(c.eax + 0x8u, c.esi);  // 005180B0 mov [eax+0x08], esi
        goto loc_005180B7;  // 005180B3 jmp 0x005180B7
    }
    c.eax = 0u;  // 005180B5 xor eax, eax
loc_005180B7:
    Push(c, 0x0u);  // 005180B7 push 0x00
    Push(c, c.eax);  // 005180B9 push eax
    Push(c, c.esi);  // 005180BA push esi
    Push(c, 0x0u);  // 005180BB push 0x00
    Push(c, 0x0u);  // 005180BD push 0x00
    Push(c, 0x0u);  // 005180BF push 0x00
    CallAt(c, R32(0x92216Cu), 0x005180C7);  // 005180C1 call [0x0092216C]
    c.ecx = R32(c.esp + 0x5Cu);  // 005180C7 mov ecx, [esp+0x5C]
    c.esp = c.esp + 0x18u;  // 005180CB add esp, 0x18
    c.edi = Pop(c);  // 005180CE pop edi
    c.esi = Pop(c);  // 005180CF pop esi
    W32(c.fs_base, c.ecx);  // 005180D0 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005180D7 pop ebx
    c.esp = c.esp + 0x44u;  // 005180D8 add esp, 0x44
    return Ret(c);  // 005180DB ret
}

// BroLvl_kasserine_pass_SetupEvent9Drones_WaitTillLoop_51BEF0 (0051BEF0): a piece of BroLvl_kasserine_pass_SetupEvent9Drones (+0x740); calls ScrHandle_GetString2C40, Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, ScriptString_Release, Scr_WaitTill, HashMap_Index_PROLOGUE_13; the script interface's 0x922BA0, 0x922B20, 0x9224C0; a loop; an SEH frame
void BroLvl_kasserine_pass_SetupEvent9Drones_WaitTillLoop_51BEF0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 0051BEF0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0051BEF6 push 0xFFFFFFFF
    Push(c, 0x3485D2u);  // 0051BEF8 push 0x3485D2
    Push(c, c.eax);  // 0051BEFD push eax
    c.eax = R32(c.esp + 0x14u);  // 0051BEFE mov eax, [esp+0x14]
    W32(c.fs_base, c.esp);  // 0051BF02 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x84u;  // 0051BF09 sub esp, 0x84
    ua = c.eax; ub = 0x1u;
    Push(c, c.ebx);  // 0051BF12 push ebx
    Push(c, c.ebp);  // 0051BF13 push ebp
    Push(c, c.esi);  // 0051BF14 push esi
    Push(c, c.edi);  // 0051BF15 push edi
    if (ua != ub) goto loc_0051C033;  // 0051BF16 jnz 0x0051C033
    c.esi = R32(c.esp + 0xA4u);  // 0051BF1C mov esi, [esp+0xA4]
    W32(c.esp + 0x18u, 0x41980071u);  // 0051BF23 mov dword ptr [esp+0x18], 0x41980071
    c.ebp = 0x54E3B2B6u;  // 0051BF2B mov ebp, 0x54E3B2B6
loc_0051BF30:
    c.eax = c.esp + 0x14u;  // 0051BF30 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0051BF34 push eax
    c.ecx = c.esp + 0xA8u;  // 0051BF35 lea ecx, [esp+0xA8]
    CallAt(c, 0x0011A170, 0x0051BF41);  // 0051BF3C call 0x0011A170
    Push(c, c.eax);  // 0051BF41 push eax
    c.ecx = c.esp + 0x44u;  // 0051BF42 lea ecx, [esp+0x44]
    c.ebx = 0u;  // 0051BF46 xor ebx, ebx
    Push(c, c.ecx);  // 0051BF48 push ecx
    W32(c.esp + 0xA4u, c.ebx);  // 0051BF49 mov [esp+0xA4], ebx
    CallAt(c, 0x0011D8B0, 0x0051BF55);  // 0051BF50 call 0x0011D8B0
    c.ecx = R32(0x921DBCu);  // 0051BF55 mov ecx, [0x00921DBC]
    c.esp = c.esp + 0x8u;  // 0051BF5B add esp, 0x08
    Push(c, c.eax);  // 0051BF5E push eax
    c.ecx = c.ecx + 0x19Cu;  // 0051BF5F add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x0051BF6A);  // 0051BF65 call 0x004641E0
    c.edi = c.eax;  // 0051BF6A mov edi, eax
    c.edx = c.esp + 0x18u;  // 0051BF6C lea edx, [esp+0x18]
    Push(c, c.edx);  // 0051BF70 push edx
    c.eax = c.esp + 0x14u;  // 0051BF71 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0051BF75 push eax
    c.ecx = c.edi;  // 0051BF76 mov ecx, edi
    CallAt(c, 0x0045E6D0, 0x0051BF7D);  // 0051BF78 call 0x0045E6D0
    c.ecx = R32(c.edi + 0x8u);  // 0051BF7D mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x10u);  // 0051BF80 mov eax, [esp+0x10]
    if (c.eax == c.ecx) {  // 0051BF86 jnz 0x0051BFAB
        c.ecx = c.esp + 0x1Cu;  // 0051BF88 lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 0051BF8C push ecx
        c.edx = c.esp + 0x48u;  // 0051BF8D lea edx, [esp+0x48]
        Push(c, c.edx);  // 0051BF91 push edx
        c.ecx = c.edi;  // 0051BF92 mov ecx, edi
        W32(c.esp + 0x24u, 0x41980071u);  // 0051BF94 mov dword ptr [esp+0x24], 0x41980071
        W32(c.esp + 0x28u, c.ebx);  // 0051BF9C mov [esp+0x28], ebx
        CallAt(c, 0x004608A0, 0x0051BFA5);  // 0051BFA0 call 0x004608A0
        c.eax = R32(c.eax);  // 0051BFA5 mov eax, [eax]
        W32(c.esp + 0x10u, c.eax);  // 0051BFA7 mov [esp+0x10], eax
    }
    c.edi = R32(c.eax + 0xCu);  // 0051BFAB mov edi, [eax+0x0C]
    c.eax = c.esp + 0x70u;  // 0051BFAE lea eax, [esp+0x70]
    Push(c, c.esi);  // 0051BFB2 push esi
    Push(c, c.eax);  // 0051BFB3 push eax
    CallAt(c, R32(0x922BA0u), 0x0051BFBA);  // 0051BFB4 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 0051BFBA mov ecx, [eax]
    W32(c.esp + 0x2Cu, c.ecx);  // 0051BFBC mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0051BFC0 mov edx, [eax+0x04]
    W32(c.esp + 0x30u, c.edx);  // 0051BFC3 mov [esp+0x30], edx
    c.eax = R32(c.eax + 0x8u);  // 0051BFC7 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x6Cu;  // 0051BFCA lea ecx, [esp+0x6C]
    Push(c, c.esi);  // 0051BFCE push esi
    Push(c, c.ecx);  // 0051BFCF push ecx
    W32(c.esp + 0x3Cu, c.eax);  // 0051BFD0 mov [esp+0x3C], eax
    CallAt(c, R32(0x922B20u), 0x0051BFDA);  // 0051BFD4 call [0x00922B20]
    c.edx = R32(c.eax);  // 0051BFDA mov edx, [eax]
    W32(c.esp + 0x44u, c.edx);  // 0051BFDC mov [esp+0x44], edx
    c.ecx = R32(c.eax + 0x4u);  // 0051BFE0 mov ecx, [eax+0x04]
    W32(c.esp + 0x48u, c.ecx);  // 0051BFE3 mov [esp+0x48], ecx
    c.edx = R32(c.eax + 0x8u);  // 0051BFE7 mov edx, [eax+0x08]
    Push(c, c.edi);  // 0051BFEA push edi
    c.eax = c.esp + 0x38u;  // 0051BFEB lea eax, [esp+0x38]
    Push(c, c.eax);  // 0051BFEF push eax
    c.ecx = c.esp + 0x4Cu;  // 0051BFF0 lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 0051BFF4 push ecx
    Push(c, 0x54E3B2B6u);  // 0051BFF5 push 0x54E3B2B6
    Push(c, c.esi);  // 0051BFFA push esi
    W32(c.esp + 0x60u, c.edx);  // 0051BFFB mov [esp+0x60], edx
    CallAt(c, R32(0x9224C0u), 0x0051C005);  // 0051BFFF call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 0051C005 add esp, 0x24
    c.ecx = c.esp + 0x14u;  // 0051C008 lea ecx, [esp+0x14]
    W32(c.esp + 0x9Cu, 0xFFFFFFFFu);  // 0051C00C mov dword ptr [esp+0x9C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0051C01C);  // 0051C017 call 0x0011D640
    Push(c, c.ebp);  // 0051C01C push ebp
    Push(c, c.ecx);  // 0051C01D push ecx
    c.eax = c.esp;  // 0051C01E mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 0051C020 mov [esp+0x38], esp
    W32(c.eax, c.esi);  // 0051C024 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0051C02B);  // 0051C026 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0051C02B add esp, 0x08
    goto loc_0051BF30;  // 0051C02E jmp 0x0051BF30
loc_0051C033:
    if (c.eax != 0x2u) goto loc_0051C156;  // 0051C036 jnz 0x0051C156
    c.esi = R32(c.esp + 0xA4u);  // 0051C03C mov esi, [esp+0xA4]
    c.ebx = 0x6E82942Fu;  // 0051C043 mov ebx, 0x6E82942F
    W32(c.esp + 0x14u, c.ebx);  // 0051C048 mov [esp+0x14], ebx
    c.ebp = 0x54E3B2B6u;  // 0051C04C mov ebp, 0x54E3B2B6
loc_0051C051:
    c.edx = c.esp + 0x18u;  // 0051C051 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0051C055 push edx
    c.ecx = c.esp + 0xA8u;  // 0051C056 lea ecx, [esp+0xA8]
    CallAt(c, 0x0011A170, 0x0051C062);  // 0051C05D call 0x0011A170
    Push(c, c.eax);  // 0051C062 push eax
    c.eax = c.esp + 0x34u;  // 0051C063 lea eax, [esp+0x34]
    Push(c, c.eax);  // 0051C067 push eax
    W32(c.esp + 0xA4u, 0x1u);  // 0051C068 mov dword ptr [esp+0xA4], 0x01
    CallAt(c, 0x0011D8B0, 0x0051C078);  // 0051C073 call 0x0011D8B0
    c.ecx = R32(0x921DBCu);  // 0051C078 mov ecx, [0x00921DBC]
    c.esp = c.esp + 0x8u;  // 0051C07E add esp, 0x08
    Push(c, c.eax);  // 0051C081 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0051C082 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x0051C08D);  // 0051C088 call 0x004641E0
    c.ecx = c.esp + 0x14u;  // 0051C08D lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0051C091 push ecx
    c.edi = c.eax;  // 0051C092 mov edi, eax
    c.edx = c.esp + 0x14u;  // 0051C094 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0051C098 push edx
    c.ecx = c.edi;  // 0051C099 mov ecx, edi
    CallAt(c, 0x0045E6D0, 0x0051C0A0);  // 0051C09B call 0x0045E6D0
    c.ecx = R32(c.edi + 0x8u);  // 0051C0A0 mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x10u);  // 0051C0A3 mov eax, [esp+0x10]
    if (c.eax == c.ecx) {  // 0051C0A9 jnz 0x0051C0CE
        c.eax = c.esp + 0x1Cu;  // 0051C0AB lea eax, [esp+0x1C]
        Push(c, c.eax);  // 0051C0AF push eax
        c.ecx = c.esp + 0x48u;  // 0051C0B0 lea ecx, [esp+0x48]
        Push(c, c.ecx);  // 0051C0B4 push ecx
        c.ecx = c.edi;  // 0051C0B5 mov ecx, edi
        W32(c.esp + 0x24u, c.ebx);  // 0051C0B7 mov [esp+0x24], ebx
        W32(c.esp + 0x28u, 0x0u);  // 0051C0BB mov dword ptr [esp+0x28], 0x00
        CallAt(c, 0x004608A0, 0x0051C0C8);  // 0051C0C3 call 0x004608A0
        c.eax = R32(c.eax);  // 0051C0C8 mov eax, [eax]
        W32(c.esp + 0x10u, c.eax);  // 0051C0CA mov [esp+0x10], eax
    }
    c.edi = R32(c.eax + 0xCu);  // 0051C0CE mov edi, [eax+0x0C]
    c.edx = c.esp + 0x64u;  // 0051C0D1 lea edx, [esp+0x64]
    Push(c, c.esi);  // 0051C0D5 push esi
    Push(c, c.edx);  // 0051C0D6 push edx
    CallAt(c, R32(0x922BA0u), 0x0051C0DD);  // 0051C0D7 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 0051C0DD mov ecx, [eax]
    W32(c.esp + 0x3Cu, c.ecx);  // 0051C0DF mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0051C0E3 mov edx, [eax+0x04]
    W32(c.esp + 0x40u, c.edx);  // 0051C0E6 mov [esp+0x40], edx
    c.eax = R32(c.eax + 0x8u);  // 0051C0EA mov eax, [eax+0x08]
    c.ecx = c.esp + 0x78u;  // 0051C0ED lea ecx, [esp+0x78]
    Push(c, c.esi);  // 0051C0F1 push esi
    Push(c, c.ecx);  // 0051C0F2 push ecx
    W32(c.esp + 0x4Cu, c.eax);  // 0051C0F3 mov [esp+0x4C], eax
    CallAt(c, R32(0x922B20u), 0x0051C0FD);  // 0051C0F7 call [0x00922B20]
    c.edx = R32(c.eax);  // 0051C0FD mov edx, [eax]
    W32(c.esp + 0x34u, c.edx);  // 0051C0FF mov [esp+0x34], edx
    c.ecx = R32(c.eax + 0x4u);  // 0051C103 mov ecx, [eax+0x04]
    W32(c.esp + 0x38u, c.ecx);  // 0051C106 mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x8u);  // 0051C10A mov edx, [eax+0x08]
    Push(c, c.edi);  // 0051C10D push edi
    c.eax = c.esp + 0x48u;  // 0051C10E lea eax, [esp+0x48]
    Push(c, c.eax);  // 0051C112 push eax
    c.ecx = c.esp + 0x3Cu;  // 0051C113 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 0051C117 push ecx
    Push(c, 0x54E3B2B6u);  // 0051C118 push 0x54E3B2B6
    Push(c, c.esi);  // 0051C11D push esi
    W32(c.esp + 0x50u, c.edx);  // 0051C11E mov [esp+0x50], edx
    CallAt(c, R32(0x9224C0u), 0x0051C128);  // 0051C122 call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 0051C128 add esp, 0x24
    c.ecx = c.esp + 0x18u;  // 0051C12B lea ecx, [esp+0x18]
    W32(c.esp + 0x9Cu, 0xFFFFFFFFu);  // 0051C12F mov dword ptr [esp+0x9C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0051C13F);  // 0051C13A call 0x0011D640
    Push(c, c.ebp);  // 0051C13F push ebp
    Push(c, c.ecx);  // 0051C140 push ecx
    c.eax = c.esp;  // 0051C141 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 0051C143 mov [esp+0x48], esp
    W32(c.eax, c.esi);  // 0051C147 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0051C14E);  // 0051C149 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0051C14E add esp, 0x08
    goto loc_0051C051;  // 0051C151 jmp 0x0051C051
loc_0051C156:
    c.ebp = 0x3u;  // 0051C156 mov ebp, 0x03
    if (c.eax != c.ebp) goto loc_0051C285;  // 0051C15D jnz 0x0051C285
    c.esi = R32(c.esp + 0xA4u);  // 0051C163 mov esi, [esp+0xA4]
    c.ebx = 0x41980071u;  // 0051C16A mov ebx, 0x41980071
    W32(c.esp + 0x14u, c.ebx);  // 0051C16F mov [esp+0x14], ebx
    c.ebp = 0x54E3B2B6u;  // 0051C173 mov ebp, 0x54E3B2B6
    goto loc_0051C180;  // 0051C178 jmp 0x0051C180
loc_0051C180:
    c.edx = c.esp + 0x18u;  // 0051C180 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0051C184 push edx
    c.ecx = c.esp + 0xA8u;  // 0051C185 lea ecx, [esp+0xA8]
    CallAt(c, 0x0011A170, 0x0051C191);  // 0051C18C call 0x0011A170
    Push(c, c.eax);  // 0051C191 push eax
    c.eax = c.esp + 0x34u;  // 0051C192 lea eax, [esp+0x34]
    Push(c, c.eax);  // 0051C196 push eax
    W32(c.esp + 0xA4u, 0x2u);  // 0051C197 mov dword ptr [esp+0xA4], 0x02
    CallAt(c, 0x0011D8B0, 0x0051C1A7);  // 0051C1A2 call 0x0011D8B0
    c.ecx = R32(0x921DBCu);  // 0051C1A7 mov ecx, [0x00921DBC]
    c.esp = c.esp + 0x8u;  // 0051C1AD add esp, 0x08
    Push(c, c.eax);  // 0051C1B0 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0051C1B1 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x0051C1BC);  // 0051C1B7 call 0x004641E0
    c.ecx = c.esp + 0x14u;  // 0051C1BC lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0051C1C0 push ecx
    c.edi = c.eax;  // 0051C1C1 mov edi, eax
    c.edx = c.esp + 0x14u;  // 0051C1C3 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0051C1C7 push edx
    c.ecx = c.edi;  // 0051C1C8 mov ecx, edi
    CallAt(c, 0x0045E6D0, 0x0051C1CF);  // 0051C1CA call 0x0045E6D0
    c.ecx = R32(c.edi + 0x8u);  // 0051C1CF mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x10u);  // 0051C1D2 mov eax, [esp+0x10]
    if (c.eax == c.ecx) {  // 0051C1D8 jnz 0x0051C1FD
        c.eax = c.esp + 0x1Cu;  // 0051C1DA lea eax, [esp+0x1C]
        Push(c, c.eax);  // 0051C1DE push eax
        c.ecx = c.esp + 0x48u;  // 0051C1DF lea ecx, [esp+0x48]
        Push(c, c.ecx);  // 0051C1E3 push ecx
        c.ecx = c.edi;  // 0051C1E4 mov ecx, edi
        W32(c.esp + 0x24u, c.ebx);  // 0051C1E6 mov [esp+0x24], ebx
        W32(c.esp + 0x28u, 0x0u);  // 0051C1EA mov dword ptr [esp+0x28], 0x00
        CallAt(c, 0x004608A0, 0x0051C1F7);  // 0051C1F2 call 0x004608A0
        c.eax = R32(c.eax);  // 0051C1F7 mov eax, [eax]
        W32(c.esp + 0x10u, c.eax);  // 0051C1F9 mov [esp+0x10], eax
    }
    c.edi = R32(c.eax + 0xCu);  // 0051C1FD mov edi, [eax+0x0C]
    c.edx = c.esp + 0x64u;  // 0051C200 lea edx, [esp+0x64]
    Push(c, c.esi);  // 0051C204 push esi
    Push(c, c.edx);  // 0051C205 push edx
    CallAt(c, R32(0x922BA0u), 0x0051C20C);  // 0051C206 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 0051C20C mov ecx, [eax]
    W32(c.esp + 0x3Cu, c.ecx);  // 0051C20E mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0051C212 mov edx, [eax+0x04]
    W32(c.esp + 0x40u, c.edx);  // 0051C215 mov [esp+0x40], edx
    c.eax = R32(c.eax + 0x8u);  // 0051C219 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x78u;  // 0051C21C lea ecx, [esp+0x78]
    Push(c, c.esi);  // 0051C220 push esi
    Push(c, c.ecx);  // 0051C221 push ecx
    W32(c.esp + 0x4Cu, c.eax);  // 0051C222 mov [esp+0x4C], eax
    CallAt(c, R32(0x922B20u), 0x0051C22C);  // 0051C226 call [0x00922B20]
    c.edx = R32(c.eax);  // 0051C22C mov edx, [eax]
    W32(c.esp + 0x34u, c.edx);  // 0051C22E mov [esp+0x34], edx
    c.ecx = R32(c.eax + 0x4u);  // 0051C232 mov ecx, [eax+0x04]
    W32(c.esp + 0x38u, c.ecx);  // 0051C235 mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x8u);  // 0051C239 mov edx, [eax+0x08]
    Push(c, c.edi);  // 0051C23C push edi
    c.eax = c.esp + 0x48u;  // 0051C23D lea eax, [esp+0x48]
    Push(c, c.eax);  // 0051C241 push eax
    c.ecx = c.esp + 0x3Cu;  // 0051C242 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 0051C246 push ecx
    Push(c, 0x54E3B2B6u);  // 0051C247 push 0x54E3B2B6
    Push(c, c.esi);  // 0051C24C push esi
    W32(c.esp + 0x50u, c.edx);  // 0051C24D mov [esp+0x50], edx
    CallAt(c, R32(0x9224C0u), 0x0051C257);  // 0051C251 call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 0051C257 add esp, 0x24
    c.ecx = c.esp + 0x18u;  // 0051C25A lea ecx, [esp+0x18]
    W32(c.esp + 0x9Cu, 0xFFFFFFFFu);  // 0051C25E mov dword ptr [esp+0x9C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0051C26E);  // 0051C269 call 0x0011D640
    Push(c, c.ebp);  // 0051C26E push ebp
    Push(c, c.ecx);  // 0051C26F push ecx
    c.eax = c.esp;  // 0051C270 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 0051C272 mov [esp+0x48], esp
    W32(c.eax, c.esi);  // 0051C276 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0051C27D);  // 0051C278 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0051C27D add esp, 0x08
    goto loc_0051C180;  // 0051C280 jmp 0x0051C180
loc_0051C285:
    if (c.eax != 0x4u) goto loc_0051C373;  // 0051C288 jnz 0x0051C373
    c.esi = R32(c.esp + 0xA4u);  // 0051C28E mov esi, [esp+0xA4]
    W32(c.esp + 0x14u, 0x6E82942Fu);  // 0051C295 mov dword ptr [esp+0x14], 0x6E82942F
    c.ebx = 0x54E3B2B6u;  // 0051C29D mov ebx, 0x54E3B2B6
loc_0051C2A2:
    c.edx = c.esp + 0x10u;  // 0051C2A2 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0051C2A6 push edx
    c.ecx = c.esp + 0xA8u;  // 0051C2A7 lea ecx, [esp+0xA8]
    CallAt(c, 0x0011A170, 0x0051C2B3);  // 0051C2AE call 0x0011A170
    c.ecx = c.esp + 0x14u;  // 0051C2B3 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0051C2B7 push ecx
    Push(c, c.eax);  // 0051C2B8 push eax
    c.edx = c.esp + 0x24u;  // 0051C2B9 lea edx, [esp+0x24]
    Push(c, c.edx);  // 0051C2BD push edx
    W32(c.esp + 0xA8u, c.ebp);  // 0051C2BE mov [esp+0xA8], ebp
    CallAt(c, 0x0011D8B0, 0x0051C2CA);  // 0051C2C5 call 0x0011D8B0
    c.ecx = R32(0x921DBCu);  // 0051C2CA mov ecx, [0x00921DBC]
    c.esp = c.esp + 0x8u;  // 0051C2D0 add esp, 0x08
    Push(c, c.eax);  // 0051C2D3 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0051C2D4 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x0051C2DF);  // 0051C2DA call 0x004641E0
    c.ecx = c.eax;  // 0051C2DF mov ecx, eax
    CallAt(c, 0x00461030, 0x0051C2E6);  // 0051C2E1 call 0x00461030
    c.edi = R32(c.eax);  // 0051C2E6 mov edi, [eax]
    c.eax = c.esp + 0x7Cu;  // 0051C2E8 lea eax, [esp+0x7C]
    Push(c, c.esi);  // 0051C2EC push esi
    Push(c, c.eax);  // 0051C2ED push eax
    CallAt(c, R32(0x922BA0u), 0x0051C2F4);  // 0051C2EE call [0x00922BA0]
    c.ecx = R32(c.eax);  // 0051C2F4 mov ecx, [eax]
    W32(c.esp + 0x54u, c.ecx);  // 0051C2F6 mov [esp+0x54], ecx
    c.edx = R32(c.eax + 0x4u);  // 0051C2FA mov edx, [eax+0x04]
    W32(c.esp + 0x58u, c.edx);  // 0051C2FD mov [esp+0x58], edx
    c.eax = R32(c.eax + 0x8u);  // 0051C301 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x90u;  // 0051C304 lea ecx, [esp+0x90]
    Push(c, c.esi);  // 0051C30B push esi
    Push(c, c.ecx);  // 0051C30C push ecx
    W32(c.esp + 0x64u, c.eax);  // 0051C30D mov [esp+0x64], eax
    CallAt(c, R32(0x922B20u), 0x0051C317);  // 0051C311 call [0x00922B20]
    c.edx = R32(c.eax);  // 0051C317 mov edx, [eax]
    W32(c.esp + 0x68u, c.edx);  // 0051C319 mov [esp+0x68], edx
    c.ecx = R32(c.eax + 0x4u);  // 0051C31D mov ecx, [eax+0x04]
    W32(c.esp + 0x6Cu, c.ecx);  // 0051C320 mov [esp+0x6C], ecx
    c.edx = R32(c.eax + 0x8u);  // 0051C324 mov edx, [eax+0x08]
    Push(c, c.edi);  // 0051C327 push edi
    c.eax = c.esp + 0x60u;  // 0051C328 lea eax, [esp+0x60]
    Push(c, c.eax);  // 0051C32C push eax
    c.ecx = c.esp + 0x70u;  // 0051C32D lea ecx, [esp+0x70]
    Push(c, c.ecx);  // 0051C331 push ecx
    Push(c, 0x54E3B2B6u);  // 0051C332 push 0x54E3B2B6
    Push(c, c.esi);  // 0051C337 push esi
    W32(c.esp + 0x84u, c.edx);  // 0051C338 mov [esp+0x84], edx
    CallAt(c, R32(0x9224C0u), 0x0051C345);  // 0051C33F call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 0051C345 add esp, 0x24
    c.ecx = c.esp + 0x10u;  // 0051C348 lea ecx, [esp+0x10]
    W32(c.esp + 0x9Cu, 0xFFFFFFFFu);  // 0051C34C mov dword ptr [esp+0x9C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0051C35C);  // 0051C357 call 0x0011D640
    Push(c, c.ebx);  // 0051C35C push ebx
    Push(c, c.ecx);  // 0051C35D push ecx
    c.eax = c.esp;  // 0051C35E mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 0051C360 mov [esp+0x38], esp
    W32(c.eax, c.esi);  // 0051C364 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0051C36B);  // 0051C366 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0051C36B add esp, 0x08
    goto loc_0051C2A2;  // 0051C36E jmp 0x0051C2A2
loc_0051C373:
    c.ecx = R32(c.esp + 0x94u);  // 0051C373 mov ecx, [esp+0x94]
    c.edi = Pop(c);  // 0051C37A pop edi
    c.esi = Pop(c);  // 0051C37B pop esi
    c.ebp = Pop(c);  // 0051C37C pop ebp
    W32(c.fs_base, c.ecx);  // 0051C37D mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0051C384 pop ebx
    c.esp = c.esp + 0x90u;  // 0051C385 add esp, 0x90
    return Ret(c);  // 0051C38B ret
}

// BroLvl_kasserine_pass_WaitTillLoop_51D19D (0051D19D): a piece of FUN_0051cd30 (+0x46D); the texts jeep is no longer in idle state; calls ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, Scr_WaitTill, Scr_Wait, ScrCall_SendGameMessageBoldCStr_KASSPASS, Scr_WaitFrames, ScriptString_Release; the script interface's 0x922214, 0x922BA0, 0x922B20, 0x9224C0; a loop
void BroLvl_kasserine_pass_WaitTillLoop_51D19D(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    goto loc_0051D19D;
loc_0051CE58:
    Push(c, c.esi);  // 0051CE58 push esi
    CallAt(c, 0x0011DB20, 0x0051CE5E);  // 0051CE59 call 0x0011DB20
    c.edi = c.eax;  // 0051CE5E mov edi, eax
    c.esp = c.esp + 0x4u;  // 0051CE60 add esp, 0x04
    if (c.edi == c.ebx) {  // 0051CE65 jnz 0x0051CE6C
        c.edi = 0x922E94u;  // 0051CE67 mov edi, 0x922E94
    }
    Push(c, 0x65A4B507u);  // 0051CE6C push 0x65A4B507
    c.ecx = c.edi;  // 0051CE71 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0051CE78);  // 0051CE73 call 0x0011DB70
    if (c.eax == c.ebx) {  // 0051CE7A jnz 0x0051CE8E
        c.eax = R32(0x922EB4u);  // 0051CE7C mov eax, [0x00922EB4]
        Push(c, c.eax);  // 0051CE81 push eax
        Push(c, 0x65A4B507u);  // 0051CE82 push 0x65A4B507
        c.ecx = c.edi;  // 0051CE87 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0051CE8E);  // 0051CE89 call 0x0011EA10
    }
    c.ecx = R32(c.eax);  // 0051CE8E mov ecx, [eax]
    Push(c, c.ebp);  // 0051CE90 push ebp
    W32(c.esp + 0x1Cu, c.ecx);  // 0051CE91 mov [esp+0x1C], ecx
    CallAt(c, R32(0x922214u), 0x0051CE9B);  // 0051CE95 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0051CE9B add esp, 0x04
    if (c.eax == 0) goto loc_0051D2EB;  // 0051CEA0 jz 0x0051D2EB
    Push(c, c.ebp);  // 0051CEA6 push ebp
    CallAt(c, 0x0011DB20, 0x0051CEAC);  // 0051CEA7 call 0x0011DB20
    c.edi = c.eax;  // 0051CEAC mov edi, eax
    c.esp = c.esp + 0x4u;  // 0051CEAE add esp, 0x04
    if (c.edi == c.ebx) {  // 0051CEB3 jnz 0x0051CEBA
        c.edi = 0x922E94u;  // 0051CEB5 mov edi, 0x922E94
    }
    Push(c, 0xF895A04Cu);  // 0051CEBA push 0xF895A04C
    c.ecx = c.edi;  // 0051CEBF mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0051CEC6);  // 0051CEC1 call 0x0011DB70
    if (c.eax == c.ebx) {  // 0051CEC8 jnz 0x0051CEDC
        c.eax = R32(0x922EB4u);  // 0051CECA mov eax, [0x00922EB4]
        Push(c, c.eax);  // 0051CECF push eax
        Push(c, 0xF895A04Cu);  // 0051CED0 push 0xF895A04C
        c.ecx = c.edi;  // 0051CED5 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0051CEDC);  // 0051CED7 call 0x0011EA10
    }
    ua = R32(c.eax); ub = 0xE2AAA9BEu;
    Push(c, c.ebp);  // 0051CEE2 push ebp
    if (ua != ub) goto loc_0051D106;  // 0051CEE3 jnz 0x0051D106
    CallAt(c, R32(0x922214u), 0x0051CEEF);  // 0051CEE9 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0051CEEF add esp, 0x04
    if (c.eax == 0) goto loc_0051CE58;  // 0051CEF4 jz 0x0051CE58
    c.ebx = c.ebx;  // 0051CEFA lea ebx, [ebx]
loc_0051CF00:
    Push(c, c.ebp);  // 0051CF00 push ebp
    CallAt(c, 0x0011DB20, 0x0051CF06);  // 0051CF01 call 0x0011DB20
    c.edi = c.eax;  // 0051CF06 mov edi, eax
    c.esp = c.esp + 0x4u;  // 0051CF08 add esp, 0x04
    if (c.edi == c.ebx) {  // 0051CF0D jnz 0x0051CF14
        c.edi = 0x922E94u;  // 0051CF0F mov edi, 0x922E94
    }
    Push(c, 0xF895A04Cu);  // 0051CF14 push 0xF895A04C
    c.ecx = c.edi;  // 0051CF19 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0051CF20);  // 0051CF1B call 0x0011DB70
    if (c.eax == c.ebx) {  // 0051CF22 jnz 0x0051CF36
        c.eax = R32(0x922EB4u);  // 0051CF24 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 0051CF29 push eax
        Push(c, 0xF895A04Cu);  // 0051CF2A push 0xF895A04C
        c.ecx = c.edi;  // 0051CF2F mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0051CF36);  // 0051CF31 call 0x0011EA10
    }
    if (R32(c.eax) != 0xE2AAA9BEu) goto loc_0051CE58;  // 0051CF3C jnz 0x0051CE58
    Push(c, c.esi);  // 0051CF42 push esi
    CallAt(c, 0x0011DB20, 0x0051CF48);  // 0051CF43 call 0x0011DB20
    c.edi = c.eax;  // 0051CF48 mov edi, eax
    c.esp = c.esp + 0x4u;  // 0051CF4A add esp, 0x04
    if (c.edi == c.ebx) {  // 0051CF4F jnz 0x0051CF56
        c.edi = 0x922E94u;  // 0051CF51 mov edi, 0x922E94
    }
    Push(c, 0x65A4B507u);  // 0051CF56 push 0x65A4B507
    c.ecx = c.edi;  // 0051CF5B mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0051CF62);  // 0051CF5D call 0x0011DB70
    if (c.eax == c.ebx) {  // 0051CF64 jnz 0x0051CF78
        c.eax = R32(0x922EB4u);  // 0051CF66 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 0051CF6B push eax
        Push(c, 0x65A4B507u);  // 0051CF6C push 0x65A4B507
        c.ecx = c.edi;  // 0051CF71 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0051CF78);  // 0051CF73 call 0x0011EA10
    }
    c.edx = R32(c.eax);  // 0051CF78 mov edx, [eax]
    Push(c, c.esi);  // 0051CF7A push esi
    W32(c.esp + 0x1Cu, c.edx);  // 0051CF7B mov [esp+0x1C], edx
    CallAt(c, 0x0011DB20, 0x0051CF84);  // 0051CF7F call 0x0011DB20
    c.edi = c.eax;  // 0051CF84 mov edi, eax
    c.esp = c.esp + 0x4u;  // 0051CF86 add esp, 0x04
    if (c.edi == c.ebx) {  // 0051CF8B jnz 0x0051CF92
        c.edi = 0x922E94u;  // 0051CF8D mov edi, 0x922E94
    }
    Push(c, 0x801B0287u);  // 0051CF92 push 0x801B0287
    c.ecx = c.edi;  // 0051CF97 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0051CF9E);  // 0051CF99 call 0x0011DB70
    if (c.eax == c.ebx) {  // 0051CFA0 jnz 0x0051CFBC
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0051CFA2 mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x20u, uint8_t((c.eax & 0xFF)));  // 0051CFA7 mov byte ptr [esp+0x20], al
        c.ecx = R32(c.esp + 0x20u);  // 0051CFAB mov ecx, [esp+0x20]
        Push(c, c.ecx);  // 0051CFAF push ecx
        Push(c, 0x801B0287u);  // 0051CFB0 push 0x801B0287
        c.ecx = c.edi;  // 0051CFB5 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0051CFBC);  // 0051CFB7 call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) != (c.ebx & 0xFF)) goto loc_0051D0E6;  // 0051CFBE jnz 0x0051D0E6
    Push(c, c.esi);  // 0051CFC4 push esi
    CallAt(c, 0x0011DB20, 0x0051CFCA);  // 0051CFC5 call 0x0011DB20
    c.edi = c.eax;  // 0051CFCA mov edi, eax
    c.esp = c.esp + 0x4u;  // 0051CFCC add esp, 0x04
    if (c.edi == c.ebx) {  // 0051CFD1 jnz 0x0051CFD8
        c.edi = 0x922E94u;  // 0051CFD3 mov edi, 0x922E94
    }
    Push(c, 0xC5DC77E2u);  // 0051CFD8 push 0xC5DC77E2
    c.ecx = c.edi;  // 0051CFDD mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0051CFE4);  // 0051CFDF call 0x0011DB70
    if (c.eax == c.ebx) {  // 0051CFE6 jnz 0x0051D003
        SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 0051CFE8 mov dl, byte ptr [0x00922ED0]
        W8(c.esp + 0x24u, uint8_t((c.edx & 0xFF)));  // 0051CFEE mov byte ptr [esp+0x24], dl
        c.eax = R32(c.esp + 0x24u);  // 0051CFF2 mov eax, [esp+0x24]
        Push(c, c.eax);  // 0051CFF6 push eax
        Push(c, 0xC5DC77E2u);  // 0051CFF7 push 0xC5DC77E2
        c.ecx = c.edi;  // 0051CFFC mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0051D003);  // 0051CFFE call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) != (c.ebx & 0xFF)) goto loc_0051D0E6;  // 0051D005 jnz 0x0051D0E6
    c.ecx = c.esp + 0x18u;  // 0051D00B lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0051D00F push ecx
    c.ecx = R32(0x921DBCu);  // 0051D010 mov ecx, [0x00921DBC]
    c.ecx = c.ecx + 0x19Cu;  // 0051D016 add ecx, 0x19C
    W32(c.esp + 0x18u, 0x555537BDu);  // 0051D01C mov dword ptr [esp+0x18], 0x555537BD
    CallAt(c, 0x004641E0, 0x0051D029);  // 0051D024 call 0x004641E0
    c.edi = c.eax;  // 0051D029 mov edi, eax
    c.edx = c.esp + 0x14u;  // 0051D02B lea edx, [esp+0x14]
    Push(c, c.edx);  // 0051D02F push edx
    c.eax = c.esp + 0x20u;  // 0051D030 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0051D034 push eax
    c.ecx = c.edi;  // 0051D035 mov ecx, edi
    CallAt(c, 0x0045E6D0, 0x0051D03C);  // 0051D037 call 0x0045E6D0
    c.ecx = R32(c.edi + 0x8u);  // 0051D03C mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x1Cu);  // 0051D03F mov eax, [esp+0x1C]
    if (c.eax == c.ecx) {  // 0051D045 jnz 0x0051D06A
        c.ecx = c.esp + 0x28u;  // 0051D047 lea ecx, [esp+0x28]
        Push(c, c.ecx);  // 0051D04B push ecx
        c.edx = c.esp + 0x6Cu;  // 0051D04C lea edx, [esp+0x6C]
        Push(c, c.edx);  // 0051D050 push edx
        c.ecx = c.edi;  // 0051D051 mov ecx, edi
        W32(c.esp + 0x30u, 0x555537BDu);  // 0051D053 mov dword ptr [esp+0x30], 0x555537BD
        W32(c.esp + 0x34u, c.ebx);  // 0051D05B mov [esp+0x34], ebx
        CallAt(c, 0x004608A0, 0x0051D064);  // 0051D05F call 0x004608A0
        c.eax = R32(c.eax);  // 0051D064 mov eax, [eax]
        W32(c.esp + 0x1Cu, c.eax);  // 0051D066 mov [esp+0x1C], eax
    }
    c.edi = R32(c.eax + 0xCu);  // 0051D06A mov edi, [eax+0x0C]
    c.eax = c.esp + 0x90u;  // 0051D06D lea eax, [esp+0x90]
    Push(c, c.esi);  // 0051D074 push esi
    Push(c, c.eax);  // 0051D075 push eax
    CallAt(c, R32(0x922BA0u), 0x0051D07C);  // 0051D076 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 0051D07C mov ecx, [eax]
    W32(c.esp + 0x40u, c.ecx);  // 0051D07E mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x4u);  // 0051D082 mov edx, [eax+0x04]
    W32(c.esp + 0x44u, c.edx);  // 0051D085 mov [esp+0x44], edx
    c.eax = R32(c.eax + 0x8u);  // 0051D089 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x80u;  // 0051D08C lea ecx, [esp+0x80]
    Push(c, c.esi);  // 0051D093 push esi
    Push(c, c.ecx);  // 0051D094 push ecx
    W32(c.esp + 0x50u, c.eax);  // 0051D095 mov [esp+0x50], eax
    CallAt(c, R32(0x922B20u), 0x0051D09F);  // 0051D099 call [0x00922B20]
    c.edx = R32(c.eax);  // 0051D09F mov edx, [eax]
    W32(c.esp + 0x54u, c.edx);  // 0051D0A1 mov [esp+0x54], edx
    c.ecx = R32(c.eax + 0x4u);  // 0051D0A5 mov ecx, [eax+0x04]
    W32(c.esp + 0x58u, c.ecx);  // 0051D0A8 mov [esp+0x58], ecx
    c.edx = R32(c.eax + 0x8u);  // 0051D0AC mov edx, [eax+0x08]
    Push(c, c.edi);  // 0051D0AF push edi
    c.eax = c.esp + 0x4Cu;  // 0051D0B0 lea eax, [esp+0x4C]
    Push(c, c.eax);  // 0051D0B4 push eax
    c.ecx = c.esp + 0x5Cu;  // 0051D0B5 lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 0051D0B9 push ecx
    Push(c, 0x54E3B2B6u);  // 0051D0BA push 0x54E3B2B6
    Push(c, c.esi);  // 0051D0BF push esi
    W32(c.esp + 0x70u, c.edx);  // 0051D0C0 mov [esp+0x70], edx
    CallAt(c, R32(0x9224C0u), 0x0051D0CA);  // 0051D0C4 call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 0051D0CA add esp, 0x24
    c.eax = 0x54E3B2B6u;  // 0051D0CD mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 0051D0D2 push eax
    Push(c, c.ecx);  // 0051D0D3 push ecx
    c.eax = c.esp;  // 0051D0D4 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0051D0D6 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 0051D0DA mov [eax], esi
    CallAt(c, 0x0011E570, 0x0051D0E1);  // 0051D0DC call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0051D0E1 add esp, 0x08
    goto loc_0051D0EF;  // 0051D0E4 jmp 0x0051D0EF
loc_0051D0E6:
    Push(c, c.ebx);  // 0051D0E6 push ebx
    CallAt(c, 0x0011E4F0, 0x0051D0EC);  // 0051D0E7 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0051D0EC add esp, 0x04
loc_0051D0EF:
    Push(c, c.ebp);  // 0051D0EF push ebp
    CallAt(c, R32(0x922214u), 0x0051D0F6);  // 0051D0F0 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0051D0F6 add esp, 0x04
    if (c.eax != 0) goto loc_0051CF00;  // 0051D0FB jnz 0x0051CF00
    goto loc_0051CE58;  // 0051D101 jmp 0x0051CE58
loc_0051D106:
    CallAt(c, 0x0011DB20, 0x0051D10B);  // 0051D106 call 0x0011DB20
    c.edi = c.eax;  // 0051D10B mov edi, eax
    c.esp = c.esp + 0x4u;  // 0051D10D add esp, 0x04
    if (c.edi == c.ebx) {  // 0051D112 jnz 0x0051D119
        c.edi = 0x922E94u;  // 0051D114 mov edi, 0x922E94
    }
    Push(c, 0xF895A04Cu);  // 0051D119 push 0xF895A04C
    c.ecx = c.edi;  // 0051D11E mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0051D125);  // 0051D120 call 0x0011DB70
    if (c.eax == c.ebx) {  // 0051D127 jnz 0x0051D13B
        c.eax = R32(0x922EB4u);  // 0051D129 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 0051D12E push eax
        Push(c, 0xF895A04Cu);  // 0051D12F push 0xF895A04C
        c.ecx = c.edi;  // 0051D134 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0051D13B);  // 0051D136 call 0x0011EA10
    }
    if (R32(c.eax) == 0x385D90u) goto loc_0051CE58;  // 0051D141 jz 0x0051CE58
    Push(c, c.ebp);  // 0051D147 push ebp
    CallAt(c, 0x0011DB20, 0x0051D14D);  // 0051D148 call 0x0011DB20
    c.edi = c.eax;  // 0051D14D mov edi, eax
    c.esp = c.esp + 0x4u;  // 0051D14F add esp, 0x04
    if (c.edi == c.ebx) {  // 0051D154 jnz 0x0051D15B
        c.edi = 0x922E94u;  // 0051D156 mov edi, 0x922E94
    }
    Push(c, 0xF895A04Cu);  // 0051D15B push 0xF895A04C
    c.ecx = c.edi;  // 0051D160 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0051D167);  // 0051D162 call 0x0011DB70
    if (c.eax == c.ebx) {  // 0051D169 jnz 0x0051D17D
        c.eax = R32(0x922EB4u);  // 0051D16B mov eax, [0x00922EB4]
        Push(c, c.eax);  // 0051D170 push eax
        Push(c, 0xF895A04Cu);  // 0051D171 push 0xF895A04C
        c.ecx = c.edi;  // 0051D176 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0051D17D);  // 0051D178 call 0x0011EA10
    }
    if (R32(c.eax) != 0x351DE5u) goto loc_0051D2DC;  // 0051D183 jnz 0x0051D2DC
    Push(c, c.ebp);  // 0051D189 push ebp
    CallAt(c, R32(0x922214u), 0x0051D190);  // 0051D18A call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0051D190 add esp, 0x04
    if (c.eax == 0) goto loc_0051D2CA;  // 0051D195 jz 0x0051D2CA
    goto loc_0051D1A0;  // 0051D19B jmp 0x0051D1A0
loc_0051D19D:
    c.ecx = c.ecx;  // 0051D19D lea ecx, [ecx]
loc_0051D1A0:
    Push(c, c.ebp);  // 0051D1A0 push ebp
    CallAt(c, 0x0011DB20, 0x0051D1A6);  // 0051D1A1 call 0x0011DB20
    c.edi = c.eax;  // 0051D1A6 mov edi, eax
    c.esp = c.esp + 0x4u;  // 0051D1A8 add esp, 0x04
    if (c.edi == c.ebx) {  // 0051D1AD jnz 0x0051D1B4
        c.edi = 0x922E94u;  // 0051D1AF mov edi, 0x922E94
    }
    Push(c, 0xF895A04Cu);  // 0051D1B4 push 0xF895A04C
    c.ecx = c.edi;  // 0051D1B9 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0051D1C0);  // 0051D1BB call 0x0011DB70
    if (c.eax == c.ebx) {  // 0051D1C2 jnz 0x0051D1D6
        c.eax = R32(0x922EB4u);  // 0051D1C4 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 0051D1C9 push eax
        Push(c, 0xF895A04Cu);  // 0051D1CA push 0xF895A04C
        c.ecx = c.edi;  // 0051D1CF mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0051D1D6);  // 0051D1D1 call 0x0011EA10
    }
    if (R32(c.eax) != 0x351DE5u) goto loc_0051D2CA;  // 0051D1DC jnz 0x0051D2CA
    c.ecx = R32(0x921DBCu);  // 0051D1E2 mov ecx, [0x00921DBC]
    c.edx = c.esp + 0x18u;  // 0051D1E8 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0051D1EC push edx
    c.ecx = c.ecx + 0x19Cu;  // 0051D1ED add ecx, 0x19C
    W32(c.esp + 0x18u, 0x351DE5u);  // 0051D1F3 mov dword ptr [esp+0x18], 0x351DE5
    CallAt(c, 0x004641E0, 0x0051D200);  // 0051D1FB call 0x004641E0
    c.edi = c.eax;  // 0051D200 mov edi, eax
    c.eax = c.esp + 0x14u;  // 0051D202 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0051D206 push eax
    c.ecx = c.esp + 0x14u;  // 0051D207 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0051D20B push ecx
    c.ecx = c.edi;  // 0051D20C mov ecx, edi
    CallAt(c, 0x0045E6D0, 0x0051D213);  // 0051D20E call 0x0045E6D0
    c.ecx = R32(c.edi + 0x8u);  // 0051D213 mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x10u);  // 0051D216 mov eax, [esp+0x10]
    if (c.eax == c.ecx) {  // 0051D21C jnz 0x0051D241
        c.edx = c.esp + 0x30u;  // 0051D21E lea edx, [esp+0x30]
        Push(c, c.edx);  // 0051D222 push edx
        c.eax = c.esp + 0x74u;  // 0051D223 lea eax, [esp+0x74]
        Push(c, c.eax);  // 0051D227 push eax
        c.ecx = c.edi;  // 0051D228 mov ecx, edi
        W32(c.esp + 0x38u, 0x351DE5u);  // 0051D22A mov dword ptr [esp+0x38], 0x351DE5
        W32(c.esp + 0x3Cu, c.ebx);  // 0051D232 mov [esp+0x3C], ebx
        CallAt(c, 0x004608A0, 0x0051D23B);  // 0051D236 call 0x004608A0
        c.eax = R32(c.eax);  // 0051D23B mov eax, [eax]
        W32(c.esp + 0x10u, c.eax);  // 0051D23D mov [esp+0x10], eax
    }
    c.edi = R32(c.eax + 0xCu);  // 0051D241 mov edi, [eax+0x0C]
    c.ecx = c.esp + 0x84u;  // 0051D244 lea ecx, [esp+0x84]
    Push(c, c.esi);  // 0051D24B push esi
    Push(c, c.ecx);  // 0051D24C push ecx
    CallAt(c, R32(0x922BA0u), 0x0051D253);  // 0051D24D call [0x00922BA0]
    c.edx = R32(c.eax);  // 0051D253 mov edx, [eax]
    W32(c.esp + 0x64u, c.edx);  // 0051D255 mov [esp+0x64], edx
    c.ecx = R32(c.eax + 0x4u);  // 0051D259 mov ecx, [eax+0x04]
    W32(c.esp + 0x68u, c.ecx);  // 0051D25C mov [esp+0x68], ecx
    c.edx = R32(c.eax + 0x8u);  // 0051D260 mov edx, [eax+0x08]
    c.eax = c.esp + 0xA4u;  // 0051D263 lea eax, [esp+0xA4]
    Push(c, c.esi);  // 0051D26A push esi
    Push(c, c.eax);  // 0051D26B push eax
    W32(c.esp + 0x74u, c.edx);  // 0051D26C mov [esp+0x74], edx
    CallAt(c, R32(0x922B20u), 0x0051D276);  // 0051D270 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0051D276 mov ecx, [eax]
    W32(c.esp + 0x60u, c.ecx);  // 0051D278 mov [esp+0x60], ecx
    c.edx = R32(c.eax + 0x4u);  // 0051D27C mov edx, [eax+0x04]
    Push(c, c.edi);  // 0051D27F push edi
    W32(c.esp + 0x68u, c.edx);  // 0051D280 mov [esp+0x68], edx
    c.eax = R32(c.eax + 0x8u);  // 0051D284 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x70u;  // 0051D287 lea ecx, [esp+0x70]
    Push(c, c.ecx);  // 0051D28B push ecx
    c.edx = c.esp + 0x68u;  // 0051D28C lea edx, [esp+0x68]
    Push(c, c.edx);  // 0051D290 push edx
    Push(c, 0x54E3B2B6u);  // 0051D291 push 0x54E3B2B6
    Push(c, c.esi);  // 0051D296 push esi
    W32(c.esp + 0x7Cu, c.eax);  // 0051D297 mov [esp+0x7C], eax
    CallAt(c, R32(0x9224C0u), 0x0051D2A1);  // 0051D29B call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 0051D2A1 add esp, 0x24
    c.eax = 0x54E3B2B6u;  // 0051D2A4 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 0051D2A9 push eax
    Push(c, c.ecx);  // 0051D2AA push ecx
    c.eax = c.esp;  // 0051D2AB mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0051D2AD mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 0051D2B1 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0051D2B8);  // 0051D2B3 call 0x0011E570
    Push(c, c.ebp);  // 0051D2B8 push ebp
    CallAt(c, R32(0x922214u), 0x0051D2BF);  // 0051D2B9 call [0x00922214]
    c.esp = c.esp + 0xCu;  // 0051D2BF add esp, 0x0C
    if (c.eax != 0) goto loc_0051D1A0;  // 0051D2C4 jnz 0x0051D1A0
loc_0051D2CA:
    Push(c, 0x801C94u);  // 0051D2CA push 0x801C94
    CallAt(c, 0x0052CD50, 0x0051D2D4);  // 0051D2CF call 0x0052CD50
    c.esp = c.esp + 0x4u;  // 0051D2D4 add esp, 0x04
    goto loc_0051CE58;  // 0051D2D7 jmp 0x0051CE58
loc_0051D2DC:
    Push(c, 0x5u);  // 0051D2DC push 0x05
    CallAt(c, 0x0011E540, 0x0051D2E3);  // 0051D2DE call 0x0011E540
    c.esp = c.esp + 0x4u;  // 0051D2E3 add esp, 0x04
    goto loc_0051CE58;  // 0051D2E6 jmp 0x0051CE58
loc_0051D2EB:
    c.ecx = c.esp + 0xC0u;  // 0051D2EB lea ecx, [esp+0xC0]
    W32(c.esp + 0xB0u, 0xFFFFFFFFu);  // 0051D2F2 mov dword ptr [esp+0xB0], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0051D302);  // 0051D2FD call 0x0011D640
    c.ecx = R32(c.esp + 0xA8u);  // 0051D302 mov ecx, [esp+0xA8]
    c.edi = Pop(c);  // 0051D309 pop edi
    c.esi = Pop(c);  // 0051D30A pop esi
    c.ebp = Pop(c);  // 0051D30B pop ebp
    W32(c.fs_base, c.ecx);  // 0051D30C mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0051D313 pop ebx
    c.esp = c.esp + 0xA4u;  // 0051D314 add esp, 0xA4
    return Ret(c);  // 0051D31A ret
}

// BroLvl_kasserine_pass_TruckLoaders_Wait_51D940 (0051D940): the texts loader2, loader1, script_model, c_1stInfafr_Multi_4, truck_loader; calls ScriptString_FromText, ScriptString_Release, DynArray_PushBack, ScriptString_Copy, ScrHandle_GetString2C40, Scr_HashScriptString, StringMap_Index_PROLOGUE_461120, Scr_Wait; the script interface's 0x9221C4, 0x922B20, 0x92249C, 0x9222F0, 0x922BA0, 0x922BA4, 0x922674, 0x922C44, 0x9225F0, 0x922928, 0x92216C, 0x922540; an SEH frame
void BroLvl_kasserine_pass_TruckLoaders_Wait_51D940(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0051D940 push 0xFFFFFFFF
    Push(c, 0x3486E0u);  // 0051D942 push 0x3486E0
    c.eax = R32(c.fs_base);  // 0051D947 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0051D94D push eax
    W32(c.fs_base, c.esp);  // 0051D94E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x44u;  // 0051D955 sub esp, 0x44
    Push(c, c.ebx);  // 0051D958 push ebx
    Push(c, c.ebp);  // 0051D959 push ebp
    Push(c, c.esi);  // 0051D95A push esi
    Push(c, c.edi);  // 0051D95B push edi
    Push(c, 0x801CE8u);  // 0051D95C push 0x801CE8
    c.ecx = c.esp + 0x14u;  // 0051D961 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0051D96A);  // 0051D965 call 0x0011EB50
    Push(c, 0x0u);  // 0051D96A push 0x00
    Push(c, 0x0u);  // 0051D96C push 0x00
    Push(c, 0x0u);  // 0051D96E push 0x00
    c.eax = c.esp + 0x1Cu;  // 0051D970 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0051D974 push 0xD786B4C
    Push(c, c.eax);  // 0051D979 push eax
    W32(c.esp + 0x70u, 0x0u);  // 0051D97A mov dword ptr [esp+0x70], 0x00
    CallAt(c, R32(0x9221C4u), 0x0051D988);  // 0051D982 call [0x009221C4]
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 0051D988 or ebx, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 0051D98B add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0051D98E lea ecx, [esp+0x10]
    c.ebp = c.eax;  // 0051D992 mov ebp, eax
    W32(c.esp + 0x5Cu, c.ebx);  // 0051D994 mov [esp+0x5C], ebx
    CallAt(c, 0x0011D640, 0x0051D99D);  // 0051D998 call 0x0011D640
    Push(c, 0x801CE0u);  // 0051D99D push 0x801CE0
    c.ecx = c.esp + 0x14u;  // 0051D9A2 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0051D9AB);  // 0051D9A6 call 0x0011EB50
    Push(c, 0x0u);  // 0051D9AB push 0x00
    Push(c, 0x0u);  // 0051D9AD push 0x00
    Push(c, 0x0u);  // 0051D9AF push 0x00
    c.ecx = c.esp + 0x1Cu;  // 0051D9B1 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0051D9B5 push 0xD786B4C
    Push(c, c.ecx);  // 0051D9BA push ecx
    W32(c.esp + 0x70u, 0x1u);  // 0051D9BB mov dword ptr [esp+0x70], 0x01
    CallAt(c, R32(0x9221C4u), 0x0051D9C9);  // 0051D9C3 call [0x009221C4]
    c.edi = c.eax;  // 0051D9C9 mov edi, eax
    c.esp = c.esp + 0x14u;  // 0051D9CB add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0051D9CE lea ecx, [esp+0x10]
    W32(c.esp + 0x1Cu, c.edi);  // 0051D9D2 mov [esp+0x1C], edi
    W32(c.esp + 0x5Cu, c.ebx);  // 0051D9D6 mov [esp+0x5C], ebx
    CallAt(c, 0x0011D640, 0x0051D9DF);  // 0051D9DA call 0x0011D640
    Push(c, 0x83AB98u);  // 0051D9DF push 0x83AB98
    c.ecx = c.esp + 0x14u;  // 0051D9E4 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0051D9ED);  // 0051D9E8 call 0x0011EB50
    c.edx = c.esp + 0x3Cu;  // 0051D9ED lea edx, [esp+0x3C]
    Push(c, c.edi);  // 0051D9F1 push edi
    Push(c, c.edx);  // 0051D9F2 push edx
    W32(c.esp + 0x64u, 0x2u);  // 0051D9F3 mov dword ptr [esp+0x64], 0x02
    CallAt(c, R32(0x922B20u), 0x0051DA01);  // 0051D9FB call [0x00922B20]
    c.ecx = R32(c.eax + 0x4u);  // 0051DA01 mov ecx, [eax+0x04]
    c.edx = R32(c.eax + 0x8u);  // 0051DA04 mov edx, [eax+0x08]
    c.esi = R32(c.eax);  // 0051DA07 mov esi, [eax]
    c.eax = c.esp + 0x50u;  // 0051DA09 lea eax, [esp+0x50]
    Push(c, c.edi);  // 0051DA0D push edi
    Push(c, c.eax);  // 0051DA0E push eax
    W32(c.esp + 0x38u, c.ecx);  // 0051DA0F mov [esp+0x38], ecx
    W32(c.esp + 0x3Cu, c.edx);  // 0051DA13 mov [esp+0x3C], edx
    CallAt(c, R32(0x922B20u), 0x0051DA1D);  // 0051DA17 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0051DA1D mov ecx, [eax]
    W32(c.esp + 0x40u, c.ecx);  // 0051DA1F mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x4u);  // 0051DA23 mov edx, [eax+0x04]
    c.ecx = R32(c.esp + 0x3Cu);  // 0051DA26 mov ecx, [esp+0x3C]
    W32(c.esp + 0x44u, c.edx);  // 0051DA2A mov [esp+0x44], edx
    c.edx = R32(c.esp + 0x38u);  // 0051DA2E mov edx, [esp+0x38]
    c.eax = R32(c.eax + 0x8u);  // 0051DA32 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 0051DA35 push ecx
    Push(c, c.edx);  // 0051DA36 push edx
    Push(c, c.esi);  // 0051DA37 push esi
    W32(c.esp + 0x54u, c.eax);  // 0051DA38 mov [esp+0x54], eax
    CallAt(c, R32(0x92249Cu), 0x0051DA42);  // 0051DA3C call [0x0092249C]
    Push(c, c.eax);  // 0051DA42 push eax
    c.eax = c.esp + 0x50u;  // 0051DA43 lea eax, [esp+0x50]
    Push(c, c.eax);  // 0051DA47 push eax
    c.ecx = c.esp + 0x34u;  // 0051DA48 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 0051DA4C push ecx
    CallAt(c, R32(0x9222F0u), 0x0051DA53);  // 0051DA4D call [0x009222F0]
    c.esi = c.eax;  // 0051DA53 mov esi, eax
    c.esp = c.esp + 0x28u;  // 0051DA55 add esp, 0x28
    W32(c.esp + 0x14u, c.esi);  // 0051DA58 mov [esp+0x14], esi
    W32(c.esp + 0x5Cu, c.ebx);  // 0051DA5C mov [esp+0x5C], ebx
    c.ecx = c.esp + 0x10u;  // 0051DA60 lea ecx, [esp+0x10]
    CallAt(c, 0x0011D640, 0x0051DA69);  // 0051DA64 call 0x0011D640
    c.edx = c.esp + 0x48u;  // 0051DA69 lea edx, [esp+0x48]
    Push(c, c.edi);  // 0051DA6D push edi
    Push(c, c.edx);  // 0051DA6E push edx
    CallAt(c, R32(0x922BA0u), 0x0051DA75);  // 0051DA6F call [0x00922BA0]
    c.edx = R32(c.eax);  // 0051DA75 mov edx, [eax]
    Push(c, c.ecx);  // 0051DA77 push ecx
    c.ecx = c.esp;  // 0051DA78 mov ecx, esp
    W32(c.ecx, c.edx);  // 0051DA7A mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 0051DA7C mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0051DA7F mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 0051DA82 mov [ecx+0x04], edx
    Push(c, c.esi);  // 0051DA85 push esi
    W32(c.ecx + 0x8u, c.eax);  // 0051DA86 mov [ecx+0x08], eax
    CallAt(c, R32(0x922BA4u), 0x0051DA8F);  // 0051DA89 call [0x00922BA4]
    c.esp = c.esp + 0x10u;  // 0051DA8F add esp, 0x10
    Push(c, 0x83AB98u);  // 0051DA92 push 0x83AB98
    c.ecx = c.esp + 0x14u;  // 0051DA97 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0051DAA0);  // 0051DA9B call 0x0011EB50
    c.ecx = c.esp + 0x48u;  // 0051DAA0 lea ecx, [esp+0x48]
    Push(c, c.ebp);  // 0051DAA4 push ebp
    Push(c, c.ecx);  // 0051DAA5 push ecx
    W32(c.esp + 0x64u, 0x3u);  // 0051DAA6 mov dword ptr [esp+0x64], 0x03
    CallAt(c, R32(0x922B20u), 0x0051DAB4);  // 0051DAAE call [0x00922B20]
    c.edx = R32(c.eax + 0x4u);  // 0051DAB4 mov edx, [eax+0x04]
    c.edi = R32(c.eax);  // 0051DAB7 mov edi, [eax]
    c.eax = R32(c.eax + 0x8u);  // 0051DAB9 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x44u;  // 0051DABC lea ecx, [esp+0x44]
    Push(c, c.ebp);  // 0051DAC0 push ebp
    Push(c, c.ecx);  // 0051DAC1 push ecx
    W32(c.esp + 0x44u, c.edx);  // 0051DAC2 mov [esp+0x44], edx
    W32(c.esp + 0x48u, c.eax);  // 0051DAC6 mov [esp+0x48], eax
    CallAt(c, R32(0x922B20u), 0x0051DAD0);  // 0051DACA call [0x00922B20]
    c.edx = R32(c.eax);  // 0051DAD0 mov edx, [eax]
    W32(c.esp + 0x34u, c.edx);  // 0051DAD2 mov [esp+0x34], edx
    c.ecx = R32(c.eax + 0x4u);  // 0051DAD6 mov ecx, [eax+0x04]
    W32(c.esp + 0x38u, c.ecx);  // 0051DAD9 mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x8u);  // 0051DADD mov edx, [eax+0x08]
    c.eax = R32(c.esp + 0x48u);  // 0051DAE0 mov eax, [esp+0x48]
    c.ecx = R32(c.esp + 0x44u);  // 0051DAE4 mov ecx, [esp+0x44]
    Push(c, c.eax);  // 0051DAE8 push eax
    Push(c, c.ecx);  // 0051DAE9 push ecx
    Push(c, c.edi);  // 0051DAEA push edi
    W32(c.esp + 0x48u, c.edx);  // 0051DAEB mov [esp+0x48], edx
    CallAt(c, R32(0x92249Cu), 0x0051DAF5);  // 0051DAEF call [0x0092249C]
    Push(c, c.eax);  // 0051DAF5 push eax
    c.edx = c.esp + 0x44u;  // 0051DAF6 lea edx, [esp+0x44]
    Push(c, c.edx);  // 0051DAFA push edx
    c.eax = c.esp + 0x34u;  // 0051DAFB lea eax, [esp+0x34]
    Push(c, c.eax);  // 0051DAFF push eax
    CallAt(c, R32(0x9222F0u), 0x0051DB06);  // 0051DB00 call [0x009222F0]
    c.edi = c.eax;  // 0051DB06 mov edi, eax
    c.esp = c.esp + 0x28u;  // 0051DB08 add esp, 0x28
    c.ecx = c.esp + 0x10u;  // 0051DB0B lea ecx, [esp+0x10]
    W32(c.esp + 0x18u, c.edi);  // 0051DB0F mov [esp+0x18], edi
    W32(c.esp + 0x5Cu, c.ebx);  // 0051DB13 mov [esp+0x5C], ebx
    CallAt(c, 0x0011D640, 0x0051DB1C);  // 0051DB17 call 0x0011D640
    c.ecx = c.esp + 0x48u;  // 0051DB1C lea ecx, [esp+0x48]
    Push(c, c.ebp);  // 0051DB20 push ebp
    Push(c, c.ecx);  // 0051DB21 push ecx
    CallAt(c, R32(0x922BA0u), 0x0051DB28);  // 0051DB22 call [0x00922BA0]
    Push(c, c.ecx);  // 0051DB28 push ecx
    c.ecx = R32(c.eax);  // 0051DB29 mov ecx, [eax]
    c.edx = c.esp;  // 0051DB2B mov edx, esp
    W32(c.edx, c.ecx);  // 0051DB2D mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 0051DB2F mov ecx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0051DB32 mov eax, [eax+0x08]
    W32(c.edx + 0x4u, c.ecx);  // 0051DB35 mov [edx+0x04], ecx
    Push(c, c.edi);  // 0051DB38 push edi
    W32(c.edx + 0x8u, c.eax);  // 0051DB39 mov [edx+0x08], eax
    CallAt(c, R32(0x922BA4u), 0x0051DB42);  // 0051DB3C call [0x00922BA4]
    c.ecx = R32(0x921DBCu);  // 0051DB42 mov ecx, [0x00921DBC]
    c.esp = c.esp + 0x10u;  // 0051DB48 add esp, 0x10
    c.edx = c.esp + 0x14u;  // 0051DB4B lea edx, [esp+0x14]
    c.ecx = c.ecx + 0x9B8u;  // 0051DB4F add ecx, 0x9B8
    Push(c, c.edx);  // 0051DB55 push edx
    CallAt(c, 0x00015B50, 0x0051DB5B);  // 0051DB56 call 0x00015B50
    c.ecx = R32(0x921DBCu);  // 0051DB5B mov ecx, [0x00921DBC]
    c.ecx = c.ecx + 0x9B8u;  // 0051DB61 add ecx, 0x9B8
    c.eax = c.esp + 0x18u;  // 0051DB67 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0051DB6B push eax
    CallAt(c, 0x00015B50, 0x0051DB71);  // 0051DB6C call 0x00015B50
    Push(c, 0x7F9BD8u);  // 0051DB71 push 0x7F9BD8
    c.ecx = c.esp + 0x14u;  // 0051DB76 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0051DB7F);  // 0051DB7A call 0x0011EB50
    c.ecx = c.esp + 0x10u;  // 0051DB7F lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0051DB83 push ecx
    Push(c, c.esi);  // 0051DB84 push esi
    W32(c.esp + 0x64u, 0x4u);  // 0051DB85 mov dword ptr [esp+0x64], 0x04
    CallAt(c, R32(0x922674u), 0x0051DB93);  // 0051DB8D call [0x00922674]
    c.esp = c.esp + 0x8u;  // 0051DB93 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0051DB96 lea ecx, [esp+0x10]
    W32(c.esp + 0x5Cu, c.ebx);  // 0051DB9A mov [esp+0x5C], ebx
    CallAt(c, 0x0011D640, 0x0051DBA3);  // 0051DB9E call 0x0011D640
    Push(c, 0x7F9BD8u);  // 0051DBA3 push 0x7F9BD8
    c.ecx = c.esp + 0x14u;  // 0051DBA8 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0051DBB1);  // 0051DBAC call 0x0011EB50
    c.edx = c.esp + 0x10u;  // 0051DBB1 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0051DBB5 push edx
    Push(c, c.edi);  // 0051DBB6 push edi
    W32(c.esp + 0x64u, 0x5u);  // 0051DBB7 mov dword ptr [esp+0x64], 0x05
    CallAt(c, R32(0x922674u), 0x0051DBC5);  // 0051DBBF call [0x00922674]
    c.esp = c.esp + 0x8u;  // 0051DBC5 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0051DBC8 lea ecx, [esp+0x10]
    W32(c.esp + 0x5Cu, c.ebx);  // 0051DBCC mov [esp+0x5C], ebx
    CallAt(c, 0x0011D640, 0x0051DBD5);  // 0051DBD0 call 0x0011D640
    Push(c, 0x801CD0u);  // 0051DBD5 push 0x801CD0
    c.ecx = c.esp + 0x14u;  // 0051DBDA lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0051DBE3);  // 0051DBDE call 0x0011EB50
    Push(c, c.ecx);  // 0051DBE3 push ecx
    c.eax = c.esp + 0x14u;  // 0051DBE4 lea eax, [esp+0x14]
    c.ecx = c.esp;  // 0051DBE8 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 0051DBEA mov [esp+0x24], esp
    Push(c, c.eax);  // 0051DBEE push eax
    W32(c.esp + 0x64u, 0x6u);  // 0051DBEF mov dword ptr [esp+0x64], 0x06
    CallAt(c, 0x0011D5E0, 0x0051DBFC);  // 0051DBF7 call 0x0011D5E0
    Push(c, c.esi);  // 0051DBFC push esi
    CallAt(c, R32(0x922C44u), 0x0051DC03);  // 0051DBFD call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0051DC03 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0051DC06 lea ecx, [esp+0x10]
    W32(c.esp + 0x5Cu, c.ebx);  // 0051DC0A mov [esp+0x5C], ebx
    CallAt(c, 0x0011D640, 0x0051DC13);  // 0051DC0E call 0x0011D640
    Push(c, 0x801CD0u);  // 0051DC13 push 0x801CD0
    c.ecx = c.esp + 0x14u;  // 0051DC18 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0051DC21);  // 0051DC1C call 0x0011EB50
    Push(c, c.ecx);  // 0051DC21 push ecx
    c.edx = c.esp + 0x14u;  // 0051DC22 lea edx, [esp+0x14]
    c.ecx = c.esp;  // 0051DC26 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 0051DC28 mov [esp+0x24], esp
    Push(c, c.edx);  // 0051DC2C push edx
    W32(c.esp + 0x64u, 0x7u);  // 0051DC2D mov dword ptr [esp+0x64], 0x07
    CallAt(c, 0x0011D5E0, 0x0051DC3A);  // 0051DC35 call 0x0011D5E0
    Push(c, c.edi);  // 0051DC3A push edi
    CallAt(c, R32(0x922C44u), 0x0051DC41);  // 0051DC3B call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0051DC41 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0051DC44 lea ecx, [esp+0x10]
    W32(c.esp + 0x5Cu, c.ebx);  // 0051DC48 mov [esp+0x5C], ebx
    CallAt(c, 0x0011D640, 0x0051DC51);  // 0051DC4C call 0x0011D640
    c.eax = c.esp + 0x10u;  // 0051DC51 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0051DC55 push eax
    c.ecx = c.esp + 0x18u;  // 0051DC56 lea ecx, [esp+0x18]
    CallAt(c, 0x0011A170, 0x0051DC5F);  // 0051DC5A call 0x0011A170
    Push(c, c.eax);  // 0051DC5F push eax
    c.ecx = c.esp + 0x24u;  // 0051DC60 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0051DC64 push ecx
    W32(c.esp + 0x64u, 0x8u);  // 0051DC65 mov dword ptr [esp+0x64], 0x08
    CallAt(c, 0x0011D8B0, 0x0051DC72);  // 0051DC6D call 0x0011D8B0
    c.ecx = R32(0x921DBCu);  // 0051DC72 mov ecx, [0x00921DBC]
    c.esp = c.esp + 0x8u;  // 0051DC78 add esp, 0x08
    Push(c, c.eax);  // 0051DC7B push eax
    c.ecx = c.ecx + 0x238u;  // 0051DC7C add ecx, 0x238
    CallAt(c, 0x00461120, 0x0051DC87);  // 0051DC82 call 0x00461120
    Push(c, c.eax);  // 0051DC87 push eax
    Push(c, c.esi);  // 0051DC88 push esi
    CallAt(c, R32(0x9225F0u), 0x0051DC8F);  // 0051DC89 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 0051DC8F add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0051DC92 lea ecx, [esp+0x10]
    W32(c.esp + 0x5Cu, c.ebx);  // 0051DC96 mov [esp+0x5C], ebx
    CallAt(c, 0x0011D640, 0x0051DC9F);  // 0051DC9A call 0x0011D640
    c.edx = c.esp + 0x14u;  // 0051DC9F lea edx, [esp+0x14]
    Push(c, c.edx);  // 0051DCA3 push edx
    c.ecx = c.esp + 0x1Cu;  // 0051DCA4 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011A170, 0x0051DCAD);  // 0051DCA8 call 0x0011A170
    Push(c, c.eax);  // 0051DCAD push eax
    c.eax = c.esp + 0x24u;  // 0051DCAE lea eax, [esp+0x24]
    Push(c, c.eax);  // 0051DCB2 push eax
    W32(c.esp + 0x64u, 0x9u);  // 0051DCB3 mov dword ptr [esp+0x64], 0x09
    CallAt(c, 0x0011D8B0, 0x0051DCC0);  // 0051DCBB call 0x0011D8B0
    c.ecx = R32(0x921DBCu);  // 0051DCC0 mov ecx, [0x00921DBC]
    c.esp = c.esp + 0x8u;  // 0051DCC6 add esp, 0x08
    Push(c, c.eax);  // 0051DCC9 push eax
    c.ecx = c.ecx + 0x238u;  // 0051DCCA add ecx, 0x238
    CallAt(c, 0x00461120, 0x0051DCD5);  // 0051DCD0 call 0x00461120
    Push(c, c.eax);  // 0051DCD5 push eax
    Push(c, c.edi);  // 0051DCD6 push edi
    CallAt(c, R32(0x9225F0u), 0x0051DCDD);  // 0051DCD7 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 0051DCDD add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0051DCE0 lea ecx, [esp+0x14]
    W32(c.esp + 0x5Cu, c.ebx);  // 0051DCE4 mov [esp+0x5C], ebx
    CallAt(c, 0x0011D640, 0x0051DCED);  // 0051DCE8 call 0x0011D640
    Push(c, 0x10u);  // 0051DCED push 0x10
    CallAt(c, R32(0x922928u), 0x0051DCF5);  // 0051DCEF call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0051DCF5 add esp, 0x04
    ua = c.eax;
    c.ebx = 0x51BEF0u;  // 0051DCFA mov ebx, 0x51BEF0
    if (ua != 0) {  // 0051DCFF jz 0x0051DD16
        W32(c.eax, 0x7F4A1Cu);  // 0051DD01 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, c.ebx);  // 0051DD07 mov [eax+0x04], ebx
        W32(c.eax + 0x8u, c.esi);  // 0051DD0A mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x1u);  // 0051DD0D mov dword ptr [eax+0x0C], 0x01
        goto loc_0051DD18;  // 0051DD14 jmp 0x0051DD18
    }
    c.eax = 0u;  // 0051DD16 xor eax, eax
loc_0051DD18:
    Push(c, 0x0u);  // 0051DD18 push 0x00
    Push(c, c.eax);  // 0051DD1A push eax
    Push(c, c.esi);  // 0051DD1B push esi
    Push(c, 0x0u);  // 0051DD1C push 0x00
    Push(c, 0x0u);  // 0051DD1E push 0x00
    Push(c, 0x0u);  // 0051DD20 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0051DD28);  // 0051DD22 call [0x0092216C]
    Push(c, 0x10u);  // 0051DD28 push 0x10
    CallAt(c, R32(0x922928u), 0x0051DD30);  // 0051DD2A call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 0051DD30 add esp, 0x1C
    if (c.eax != 0) {  // 0051DD35 jz 0x0051DD4C
        W32(c.eax, 0x7F4A1Cu);  // 0051DD37 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, c.ebx);  // 0051DD3D mov [eax+0x04], ebx
        W32(c.eax + 0x8u, c.edi);  // 0051DD40 mov [eax+0x08], edi
        W32(c.eax + 0xCu, 0x2u);  // 0051DD43 mov dword ptr [eax+0x0C], 0x02
        goto loc_0051DD4E;  // 0051DD4A jmp 0x0051DD4E
    }
    c.eax = 0u;  // 0051DD4C xor eax, eax
loc_0051DD4E:
    Push(c, 0x0u);  // 0051DD4E push 0x00
    Push(c, c.eax);  // 0051DD50 push eax
    Push(c, c.edi);  // 0051DD51 push edi
    Push(c, 0x0u);  // 0051DD52 push 0x00
    Push(c, 0x0u);  // 0051DD54 push 0x00
    Push(c, 0x0u);  // 0051DD56 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0051DD5E);  // 0051DD58 call [0x0092216C]
    Push(c, 0x3F800000u);  // 0051DD5E push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0051DD68);  // 0051DD63 call 0x0011E4F0
    Push(c, c.ebp);  // 0051DD68 push ebp
    CallAt(c, R32(0x922540u), 0x0051DD6F);  // 0051DD69 call [0x00922540]
    c.ecx = R32(c.esp + 0x3Cu);  // 0051DD6F mov ecx, [esp+0x3C]
    Push(c, c.ecx);  // 0051DD73 push ecx
    CallAt(c, R32(0x922540u), 0x0051DD7A);  // 0051DD74 call [0x00922540]
    Push(c, 0xCu);  // 0051DD7A push 0x0C
    CallAt(c, R32(0x922928u), 0x0051DD82);  // 0051DD7C call [0x00922928]
    c.esp = c.esp + 0x28u;  // 0051DD82 add esp, 0x28
    ua = c.eax;
    c.ebx = 0x4FF000u;  // 0051DD87 mov ebx, 0x4FF000
    if (ua != 0) {  // 0051DD8C jz 0x0051DD9C
        W32(c.eax, 0x7F5BA0u);  // 0051DD8E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.ebx);  // 0051DD94 mov [eax+0x04], ebx
        W32(c.eax + 0x8u, c.esi);  // 0051DD97 mov [eax+0x08], esi
        goto loc_0051DD9E;  // 0051DD9A jmp 0x0051DD9E
    }
    c.eax = 0u;  // 0051DD9C xor eax, eax
loc_0051DD9E:
    Push(c, 0x0u);  // 0051DD9E push 0x00
    Push(c, c.eax);  // 0051DDA0 push eax
    Push(c, c.esi);  // 0051DDA1 push esi
    Push(c, 0x0u);  // 0051DDA2 push 0x00
    Push(c, 0x0u);  // 0051DDA4 push 0x00
    Push(c, 0x0u);  // 0051DDA6 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0051DDAE);  // 0051DDA8 call [0x0092216C]
    Push(c, 0xCu);  // 0051DDAE push 0x0C
    CallAt(c, R32(0x922928u), 0x0051DDB6);  // 0051DDB0 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 0051DDB6 add esp, 0x1C
    if (c.eax != 0) {  // 0051DDBB jz 0x0051DDCB
        W32(c.eax, 0x7F5BA0u);  // 0051DDBD mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.ebx);  // 0051DDC3 mov [eax+0x04], ebx
        W32(c.eax + 0x8u, c.edi);  // 0051DDC6 mov [eax+0x08], edi
        goto loc_0051DDCD;  // 0051DDC9 jmp 0x0051DDCD
    }
    c.eax = 0u;  // 0051DDCB xor eax, eax
loc_0051DDCD:
    Push(c, 0x0u);  // 0051DDCD push 0x00
    Push(c, c.eax);  // 0051DDCF push eax
    Push(c, c.edi);  // 0051DDD0 push edi
    Push(c, 0x0u);  // 0051DDD1 push 0x00
    Push(c, 0x0u);  // 0051DDD3 push 0x00
    Push(c, 0x0u);  // 0051DDD5 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0051DDDD);  // 0051DDD7 call [0x0092216C]
    c.ecx = R32(c.esp + 0x6Cu);  // 0051DDDD mov ecx, [esp+0x6C]
    c.esp = c.esp + 0x18u;  // 0051DDE1 add esp, 0x18
    c.edi = Pop(c);  // 0051DDE4 pop edi
    c.esi = Pop(c);  // 0051DDE5 pop esi
    c.ebp = Pop(c);  // 0051DDE6 pop ebp
    W32(c.fs_base, c.ecx);  // 0051DDE7 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0051DDEE pop ebx
    c.esp = c.esp + 0x50u;  // 0051DDEF add esp, 0x50
    return Ret(c);  // 0051DDF2 ret
}

// BroLvl_kasserine_pass_SpawnEvent5GermanTanks_WaitOnObjectLoop_522750 (00522750): the texts targetname, e5_german_tank_start_, panzeriv, v_panzeriv_desert, e5_panzeriv_; calls Scr_WaitOnObject, BroLvl_kasserine_pass_WaitOnObject_4FB4F0, DynArray_Resize4_PROLOGUE, ScriptString_FromText, ScrString_AppendInt, ScriptString_Release, ScrField_h147beb00, ScriptString_Copy, Scr_StartThread_ent_str_PROLOGUE, Scr_Wait, ScrField_Default_2F68C7A5, DynArray_PushBack, Scr_WaitTill, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, Scr_Free; the script interface's 0x92249C, 0x9221D0, 0x922AF8, 0x922AF0, 0x9222FC, 0x922C2C, 0x922928, 0x92216C, 0x92287C, 0x922880, 0x92222C, 0x922B94, 0x9228C0, 0x9221A4; a loop; an SEH frame
void BroLvl_kasserine_pass_SpawnEvent5GermanTanks_WaitOnObjectLoop_522750(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00522750 push 0xFFFFFFFF
    Push(c, 0x348A5Cu);  // 00522752 push 0x348A5C
    c.eax = R32(c.fs_base);  // 00522757 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0052275D push eax
    W32(c.fs_base, c.esp);  // 0052275E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x6Cu;  // 00522765 sub esp, 0x6C
    Push(c, c.ebx);  // 00522768 push ebx
    Push(c, c.ebp);  // 00522769 push ebp
    Push(c, c.esi);  // 0052276A push esi
    Push(c, c.edi);  // 0052276B push edi
    Push(c, 0x43000000u);  // 0052276C push 0x43000000
    Push(c, 0x46178000u);  // 00522771 push 0x46178000
    Push(c, 0x45F30000u);  // 00522776 push 0x45F30000
    CallAt(c, R32(0x92249Cu), 0x00522781);  // 0052277B call [0x0092249C]
    Push(c, c.eax);  // 00522781 push eax
    CallAt(c, 0x0011E780, 0x00522787);  // 00522782 call 0x0011E780
    c.esp = c.esp + 0xCu;  // 00522787 add esp, 0x0C
    c.eax = c.esp;  // 0052278A mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 0052278C mov [esp+0x30], esp
    Push(c, c.ecx);  // 00522790 push ecx
    W8(c.eax, uint8_t(0x1u));  // 00522791 mov byte ptr [eax], 0x01
    c.eax = c.esp;  // 00522794 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 00522796 mov [esp+0x34], esp
    W32(c.eax, 0x2u);  // 0052279A mov dword ptr [eax], 0x02
    CallAt(c, 0x004FB4F0, 0x005227A5);  // 005227A0 call 0x004FB4F0
    c.ebp = 0u;  // 005227A5 xor ebp, ebp
    c.esp = c.esp + 0x8u;  // 005227A7 add esp, 0x08
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 005227AA mov dword ptr [esp+0x10], 0xFFFFFFFF
    W32(c.esp + 0x34u, c.ebp);  // 005227B2 mov [esp+0x34], ebp
    W32(c.esp + 0x38u, c.ebp);  // 005227B6 mov [esp+0x38], ebp
    W32(c.esp + 0x3Cu, c.ebp);  // 005227BA mov [esp+0x3C], ebp
    W32(c.esp + 0x84u, c.ebp);  // 005227BE mov [esp+0x84], ebp
    W32(c.esp + 0x40u, c.ebp);  // 005227C5 mov [esp+0x40], ebp
    W32(c.esp + 0x44u, c.ebp);  // 005227C9 mov [esp+0x44], ebp
    W32(c.esp + 0x48u, c.ebp);  // 005227CD mov [esp+0x48], ebp
    c.ebx = 0x4u;  // 005227D1 mov ebx, 0x04
    Push(c, c.ebx);  // 005227D6 push ebx
    Push(c, 0x1u);  // 005227D7 push 0x01
    c.ecx = c.esp + 0x3Cu;  // 005227D9 lea ecx, [esp+0x3C]
    W8(c.esp + 0x8Cu, uint8_t(0x1u));  // 005227DD mov byte ptr [esp+0x8C], 0x01
    CallAt(c, 0x0045CAD0, 0x005227EA);  // 005227E5 call 0x0045CAD0
    ua = R32(c.esp + 0x3Cu); ub = 0x1u;
    c.eax = R32(c.esp + 0x34u);  // 005227EF mov eax, [esp+0x34]
    LoadSS(c, 0, R32(0x83ED78u));  // 005227F3 movss xmm0, dword ptr [0x0083ED78]
    W32(c.eax, c.xmm[0].u[0]);  // 005227FB movss [eax], xmm0
    if (ua > ub) {  // 005227FF jbe 0x00522806
        c.ecx = c.eax + 0x4u;  // 00522801 lea ecx, [eax+0x04]
        goto loc_0052281E;  // 00522804 jmp 0x0052281E
    }
    Push(c, 0x5u);  // 00522806 push 0x05
    Push(c, 0x2u);  // 00522808 push 0x02
    c.ecx = c.esp + 0x3Cu;  // 0052280A lea ecx, [esp+0x3C]
    CallAt(c, 0x0045CAD0, 0x00522813);  // 0052280E call 0x0045CAD0
    c.ecx = R32(c.esp + 0x34u);  // 00522813 mov ecx, [esp+0x34]
    c.eax = R32(c.esp + 0x34u);  // 00522817 mov eax, [esp+0x34]
    c.ecx = c.ecx + 0x4u;  // 0052281B add ecx, 0x04
loc_0052281E:
    LoadSS(c, 0, R32(0x83ECD0u));  // 0052281E movss xmm0, dword ptr [0x0083ECD0]
    W32(c.ecx, c.xmm[0].u[0]);  // 00522826 movss [ecx], xmm0
    if (R32(c.esp + 0x3Cu) <= 0x2u) {  // 0052282F jnbe 0x00522842
        Push(c, 0x6u);  // 00522831 push 0x06
        Push(c, 0x3u);  // 00522833 push 0x03
        c.ecx = c.esp + 0x3Cu;  // 00522835 lea ecx, [esp+0x3C]
        CallAt(c, 0x0045CAD0, 0x0052283E);  // 00522839 call 0x0045CAD0
        c.eax = R32(c.esp + 0x34u);  // 0052283E mov eax, [esp+0x34]
    }
    LoadSS(c, 0, R32(0x83EF10u));  // 00522842 movss xmm0, dword ptr [0x0083EF10]
    c.eax = c.eax + 0x8u;  // 0052284A add eax, 0x08
    W32(c.eax, c.xmm[0].u[0]);  // 0052284D movss [eax], xmm0
    c.eax = R32(0x921DBCu);  // 00522851 mov eax, [0x00921DBC]
    W32(c.eax + 0x930u, 0x3u);  // 00522856 mov dword ptr [eax+0x930], 0x03
    c.edi = 0u;  // 00522860 xor edi, edi
loc_00522862:
    Push(c, 0x82DDA8u);  // 00522862 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 00522867 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00522870);  // 0052286B call 0x0011EB50
    Push(c, c.edi);  // 00522870 push edi
    c.ecx = c.esp + 0x24u;  // 00522871 lea ecx, [esp+0x24]
    Push(c, 0x801F78u);  // 00522875 push 0x801F78
    Push(c, c.ecx);  // 0052287A push ecx
    W8(c.esp + 0x90u, uint8_t(0x2u));  // 0052287B mov byte ptr [esp+0x90], 0x02
    CallAt(c, 0x0011A7D0, 0x00522888);  // 00522883 call 0x0011A7D0
    Push(c, c.ebp);  // 00522888 push ebp
    Push(c, c.ebp);  // 00522889 push ebp
    c.edx = c.esp + 0x28u;  // 0052288A lea edx, [esp+0x28]
    Push(c, c.edx);  // 0052288E push edx
    Push(c, c.eax);  // 0052288F push eax
    W8(c.esp + 0xA0u, uint8_t(0x3u));  // 00522890 mov byte ptr [esp+0xA0], 0x03
    CallAt(c, R32(0x9221D0u), 0x0052289E);  // 00522898 call [0x009221D0]
    c.esp = c.esp + 0x1Cu;  // 0052289E add esp, 0x1C
    c.ecx = c.esp + 0x20u;  // 005228A1 lea ecx, [esp+0x20]
    W32(c.esp + 0x10u, c.eax);  // 005228A5 mov [esp+0x10], eax
    W8(c.esp + 0x84u, uint8_t(0x2u));  // 005228A9 mov byte ptr [esp+0x84], 0x02
    CallAt(c, 0x0011D640, 0x005228B6);  // 005228B1 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 005228B6 lea ecx, [esp+0x14]
    W8(c.esp + 0x84u, uint8_t(0x1u));  // 005228BA mov byte ptr [esp+0x84], 0x01
    CallAt(c, 0x0011D640, 0x005228C7);  // 005228C2 call 0x0011D640
    Push(c, 0x7F755Cu);  // 005228C7 push 0x7F755C
    c.ecx = c.esp + 0x20u;  // 005228CC lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x005228D5);  // 005228D0 call 0x0011EB50
    Push(c, 0x7FE6F8u);  // 005228D5 push 0x7FE6F8
    c.ecx = c.esp + 0x1Cu;  // 005228DA lea ecx, [esp+0x1C]
    W8(c.esp + 0x88u, uint8_t((c.ebx & 0xFF)));  // 005228DE mov byte ptr [esp+0x88], bl
    CallAt(c, 0x0011EB50, 0x005228EA);  // 005228E5 call 0x0011EB50
    Push(c, c.edi);  // 005228EA push edi
    c.eax = c.esp + 0x28u;  // 005228EB lea eax, [esp+0x28]
    Push(c, 0x80098Cu);  // 005228EF push 0x80098C
    Push(c, c.eax);  // 005228F4 push eax
    W8(c.esp + 0x90u, uint8_t(0x5u));  // 005228F5 mov byte ptr [esp+0x90], 0x05
    CallAt(c, 0x0011A7D0, 0x00522902);  // 005228FD call 0x0011A7D0
    c.esi = c.eax;  // 00522902 mov esi, eax
    c.ecx = R32(c.esp + 0x1Cu);  // 00522904 mov ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00522908 push ecx
    c.edx = c.esp + 0x74u;  // 00522909 lea edx, [esp+0x74]
    Push(c, c.edx);  // 0052290D push edx
    W8(c.esp + 0x98u, uint8_t(0x6u));  // 0052290E mov byte ptr [esp+0x98], 0x06
    CallAt(c, R32(0x922AF8u), 0x0052291C);  // 00522916 call [0x00922AF8]
    c.ecx = R32(c.eax);  // 0052291C mov ecx, [eax]
    W32(c.esp + 0x60u, c.ecx);  // 0052291E mov [esp+0x60], ecx
    c.edx = R32(c.eax + 0x4u);  // 00522922 mov edx, [eax+0x04]
    c.ecx = R32(c.esp + 0x24u);  // 00522925 mov ecx, [esp+0x24]
    W32(c.esp + 0x64u, c.edx);  // 00522929 mov [esp+0x64], edx
    c.eax = R32(c.eax + 0x8u);  // 0052292D mov eax, [eax+0x08]
    Push(c, c.ecx);  // 00522930 push ecx
    c.edx = c.esp + 0x88u;  // 00522931 lea edx, [esp+0x88]
    Push(c, c.edx);  // 00522938 push edx
    W32(c.esp + 0x70u, c.eax);  // 00522939 mov [esp+0x70], eax
    CallAt(c, R32(0x922AF0u), 0x00522943);  // 0052293D call [0x00922AF0]
    c.ecx = R32(c.eax);  // 00522943 mov ecx, [eax]
    W32(c.esp + 0x74u, c.ecx);  // 00522945 mov [esp+0x74], ecx
    c.edx = R32(c.eax + 0x4u);  // 00522949 mov edx, [eax+0x04]
    c.ecx = R32(0x921DBCu);  // 0052294C mov ecx, [0x00921DBC]
    W32(c.esp + 0x78u, c.edx);  // 00522952 mov [esp+0x78], edx
    c.eax = R32(c.eax + 0x8u);  // 00522956 mov eax, [eax+0x08]
    W32(c.esp + 0x7Cu, c.eax);  // 00522959 mov [esp+0x7C], eax
    c.eax = R32(c.ecx + 0x844u);  // 0052295D mov eax, [ecx+0x844]
    Push(c, c.eax);  // 00522963 push eax
    c.edx = c.esp + 0x6Cu;  // 00522964 lea edx, [esp+0x6C]
    Push(c, c.edx);  // 00522968 push edx
    c.eax = c.esp + 0x7Cu;  // 00522969 lea eax, [esp+0x7C]
    Push(c, c.eax);  // 0052296D push eax
    c.ecx = c.esp + 0x44u;  // 0052296E lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 00522972 push ecx
    c.edx = c.esp + 0x44u;  // 00522973 lea edx, [esp+0x44]
    Push(c, c.esi);  // 00522977 push esi
    Push(c, c.edx);  // 00522978 push edx
    CallAt(c, R32(0x9222FCu), 0x0052297F);  // 00522979 call [0x009222FC]
    c.esp = c.esp + 0x34u;  // 0052297F add esp, 0x34
    c.esi = c.eax;  // 00522982 mov esi, eax
    c.ecx = c.esp + 0x24u;  // 00522984 lea ecx, [esp+0x24]
    W32(c.esp + 0x2Cu, c.esi);  // 00522988 mov [esp+0x2C], esi
    W8(c.esp + 0x84u, uint8_t(0x5u));  // 0052298C mov byte ptr [esp+0x84], 0x05
    CallAt(c, 0x0011D640, 0x00522999);  // 00522994 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 00522999 lea ecx, [esp+0x18]
    W8(c.esp + 0x84u, uint8_t((c.ebx & 0xFF)));  // 0052299D mov byte ptr [esp+0x84], bl
    CallAt(c, 0x0011D640, 0x005229A9);  // 005229A4 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 005229A9 lea ecx, [esp+0x1C]
    W8(c.esp + 0x84u, uint8_t(0x1u));  // 005229AD mov byte ptr [esp+0x84], 0x01
    CallAt(c, 0x0011D640, 0x005229BA);  // 005229B5 call 0x0011D640
    Push(c, c.ecx);  // 005229BA push ecx
    c.eax = c.esp;  // 005229BB mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 005229BD mov [esp+0x34], esp
    W32(c.eax, c.esi);  // 005229C1 mov [eax], esi
    CallAt(c, 0x0012DA10, 0x005229C8);  // 005229C3 call 0x0012DA10
    Push(c, c.edi);  // 005229C8 push edi
    W32(c.eax, 0x1u);  // 005229C9 mov dword ptr [eax], 0x01
    c.eax = c.esp + 0x30u;  // 005229CF lea eax, [esp+0x30]
    Push(c, 0x82DFEBu);  // 005229D3 push 0x82DFEB
    Push(c, c.eax);  // 005229D8 push eax
    CallAt(c, 0x0011A7D0, 0x005229DE);  // 005229D9 call 0x0011A7D0
    c.esp = c.esp + 0xCu;  // 005229DE add esp, 0x0C
    c.ecx = c.esp;  // 005229E1 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 005229E3 mov [esp+0x34], esp
    Push(c, c.eax);  // 005229E7 push eax
    W8(c.esp + 0x8Cu, uint8_t(0x7u));  // 005229E8 mov byte ptr [esp+0x8C], 0x07
    CallAt(c, 0x0011D5E0, 0x005229F5);  // 005229F0 call 0x0011D5E0
    Push(c, c.esi);  // 005229F5 push esi
    CallAt(c, R32(0x922C2Cu), 0x005229FC);  // 005229F6 call [0x00922C2C]
    c.esp = c.esp + 0x8u;  // 005229FC add esp, 0x08
    c.ecx = c.esp + 0x28u;  // 005229FF lea ecx, [esp+0x28]
    W8(c.esp + 0x84u, uint8_t(0x1u));  // 00522A03 mov byte ptr [esp+0x84], 0x01
    CallAt(c, 0x0011D640, 0x00522A10);  // 00522A0B call 0x0011D640
    Push(c, 0x922E90u);  // 00522A10 push 0x922E90
    Push(c, c.ecx);  // 00522A15 push ecx
    c.eax = c.esp;  // 00522A16 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 00522A18 mov [esp+0x38], esp
    Push(c, 0x166FF0u);  // 00522A1C push 0x166FF0
    Push(c, c.ebp);  // 00522A21 push ebp
    Push(c, c.ebp);  // 00522A22 push ebp
    Push(c, c.ebp);  // 00522A23 push ebp
    Push(c, c.ebp);  // 00522A24 push ebp
    W32(c.eax, c.esi);  // 00522A25 mov [eax], esi
    CallAt(c, 0x0045A7C0, 0x00522A2C);  // 00522A27 call 0x0045A7C0
    Push(c, c.ebp);  // 00522A2C push ebp
    CallAt(c, 0x0011E4F0, 0x00522A32);  // 00522A2D call 0x0011E4F0
    Push(c, c.ebp);  // 00522A32 push ebp
    CallAt(c, 0x0011E4F0, 0x00522A38);  // 00522A33 call 0x0011E4F0
    Push(c, c.ebp);  // 00522A38 push ebp
    CallAt(c, 0x0011E4F0, 0x00522A3E);  // 00522A39 call 0x0011E4F0
    Push(c, c.ebp);  // 00522A3E push ebp
    CallAt(c, 0x0011E4F0, 0x00522A44);  // 00522A3F call 0x0011E4F0
    c.esp = c.esp + 0x28u;  // 00522A44 add esp, 0x28
    c.eax = c.esp;  // 00522A47 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 00522A49 mov [esp+0x34], esp
    W32(c.eax, c.esi);  // 00522A4D mov [eax], esi
    CallAt(c, 0x00134E60, 0x00522A54);  // 00522A4F call 0x00134E60
    Push(c, 0x10u);  // 00522A54 push 0x10
    CallAt(c, R32(0x922928u), 0x00522A5C);  // 00522A56 call [0x00922928]
    c.esp = c.esp + 0x8u;  // 00522A5C add esp, 0x08
    if (c.eax != c.ebp) {  // 00522A61 jz 0x00522A78
        W32(c.eax, 0x7F4A1Cu);  // 00522A63 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x50D8E0u);  // 00522A69 mov dword ptr [eax+0x04], 0x50D8E0
        W32(c.eax + 0x8u, c.esi);  // 00522A70 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ebx);  // 00522A73 mov [eax+0x0C], ebx
        goto loc_00522A7A;  // 00522A76 jmp 0x00522A7A
    }
    c.eax = 0u;  // 00522A78 xor eax, eax
loc_00522A7A:
    Push(c, c.ebp);  // 00522A7A push ebp
    Push(c, c.eax);  // 00522A7B push eax
    Push(c, c.esi);  // 00522A7C push esi
    Push(c, c.ebp);  // 00522A7D push ebp
    Push(c, c.ebp);  // 00522A7E push ebp
    Push(c, c.ebp);  // 00522A7F push ebp
    CallAt(c, R32(0x92216Cu), 0x00522A86);  // 00522A80 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00522A86 add esp, 0x18
    c.ecx = c.esp + 0x2Cu;  // 00522A89 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 00522A8D push ecx
    c.ecx = c.esp + 0x44u;  // 00522A8E lea ecx, [esp+0x44]
    CallAt(c, 0x00015B50, 0x00522A97);  // 00522A92 call 0x00015B50
    c.edi = c.edi + 1u;  // 00522A97 inc edi
    c.eax = 0u;  // 00522A98 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(0x3u)) ? 1u : 0u);  // 00522A9D setl al
    if (c.eax != c.ebp) goto loc_00522862;  // 00522AA2 jnz 0x00522862
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x90u)));  // 00522AA8 mov al, byte ptr [esp+0x90]
    if ((c.eax & 0xFF) != 0) goto loc_00522ADF;  // 00522AB1 jnz 0x00522ADF
    c.eax = R32(0x921DBCu);  // 00522AB3 mov eax, [0x00921DBC]
    if (c.eax != c.ebp) {  // 00522ABA jz 0x00522AC1
        c.eax = c.eax + 0x4u;  // 00522ABC add eax, 0x04
        goto loc_00522AC3;  // 00522ABF jmp 0x00522AC3
    }
    c.eax = 0u;  // 00522AC1 xor eax, eax
loc_00522AC3:
    c.edx = R32(c.eax);  // 00522AC3 mov edx, [eax]
    c.ecx = 0x9A88F337u;  // 00522AC5 mov ecx, 0x9A88F337
    Push(c, c.ecx);  // 00522ACA push ecx
    Push(c, c.ecx);  // 00522ACB push ecx
    c.ecx = c.esp;  // 00522ACC mov ecx, esp
    W32(c.esp + 0x98u, c.esp);  // 00522ACE mov [esp+0x98], esp
    W32(c.ecx, c.edx);  // 00522AD5 mov [ecx], edx
    CallAt(c, 0x0011E570, 0x00522ADC);  // 00522AD7 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00522ADC add esp, 0x08
loc_00522ADF:
    c.edx = R32(c.esp + 0x48u);  // 00522ADF mov edx, [esp+0x48]
    c.eax = 0u;  // 00522AE3 xor eax, eax
    c.ebx = 0u;  // 00522AE5 xor ebx, ebx
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.ebp)) ? 1u : 0u);  // 00522AE9 setnle al
    if (c.eax == c.ebp) goto loc_00522C9D;  // 00522AEE jz 0x00522C9D
loc_00522AF4:
    Push(c, 0x82DDA8u);  // 00522AF4 push 0x82DDA8
    c.ecx = c.esp + 0x94u;  // 00522AF9 lea ecx, [esp+0x94]
    CallAt(c, 0x0011EB50, 0x00522B05);  // 00522B00 call 0x0011EB50
    Push(c, c.ebx);  // 00522B05 push ebx
    c.eax = c.esp + 0x30u;  // 00522B06 lea eax, [esp+0x30]
    Push(c, 0x801F78u);  // 00522B0A push 0x801F78
    Push(c, c.eax);  // 00522B0F push eax
    W8(c.esp + 0x90u, uint8_t(0x8u));  // 00522B10 mov byte ptr [esp+0x90], 0x08
    CallAt(c, 0x0011A7D0, 0x00522B1D);  // 00522B18 call 0x0011A7D0
    Push(c, c.ebp);  // 00522B1D push ebp
    Push(c, c.ebp);  // 00522B1E push ebp
    c.ecx = c.esp + 0xA4u;  // 00522B1F lea ecx, [esp+0xA4]
    Push(c, c.ecx);  // 00522B26 push ecx
    Push(c, c.eax);  // 00522B27 push eax
    W8(c.esp + 0xA0u, uint8_t(0x9u));  // 00522B28 mov byte ptr [esp+0xA0], 0x09
    CallAt(c, R32(0x9221D0u), 0x00522B36);  // 00522B30 call [0x009221D0]
    c.esp = c.esp + 0x1Cu;  // 00522B36 add esp, 0x1C
    c.ecx = c.esp + 0x2Cu;  // 00522B39 lea ecx, [esp+0x2C]
    W32(c.esp + 0x10u, c.eax);  // 00522B3D mov [esp+0x10], eax
    W8(c.esp + 0x84u, uint8_t(0x8u));  // 00522B41 mov byte ptr [esp+0x84], 0x08
    CallAt(c, 0x0011D640, 0x00522B4E);  // 00522B49 call 0x0011D640
    c.ecx = c.esp + 0x90u;  // 00522B4E lea ecx, [esp+0x90]
    W8(c.esp + 0x84u, uint8_t(0x1u));  // 00522B55 mov byte ptr [esp+0x84], 0x01
    CallAt(c, 0x0011D640, 0x00522B62);  // 00522B5D call 0x0011D640
    if (c.ebx >= R32(c.esp + 0x48u)) {  // 00522B66 jb 0x00522B79
        c.eax = c.ebx + 0x4u;  // 00522B68 lea eax, [ebx+0x04]
        Push(c, c.eax);  // 00522B6B push eax
        c.ecx = c.ebx + 0x1u;  // 00522B6C lea ecx, [ebx+0x01]
        Push(c, c.ecx);  // 00522B6F push ecx
        c.ecx = c.esp + 0x48u;  // 00522B70 lea ecx, [esp+0x48]
        CallAt(c, 0x00015A90, 0x00522B79);  // 00522B74 call 0x00015A90
    }
    c.edx = R32(c.esp + 0x40u);  // 00522B79 mov edx, [esp+0x40]
    c.esi = R32(c.edx + c.ebx * 4);  // 00522B7D mov esi, [edx+ebx*4]
    c.eax = c.edx + c.ebx * 4;  // 00522B80 lea eax, [edx+ebx*4]
    c.eax = c.esp + 0x10u;  // 00522B83 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00522B87 push eax
    Push(c, c.esi);  // 00522B88 push esi
    CallAt(c, R32(0x92287Cu), 0x00522B8F);  // 00522B89 call [0x0092287C]
    Push(c, c.ebp);  // 00522B8F push ebp
    CallAt(c, 0x0011E4F0, 0x00522B95);  // 00522B90 call 0x0011E4F0
    Push(c, c.esi);  // 00522B95 push esi
    CallAt(c, R32(0x922880u), 0x00522B9C);  // 00522B96 call [0x00922880]
    Push(c, 0x2EEu);  // 00522B9C push 0x2EE
    CallAt(c, R32(0x92222Cu), 0x00522BA7);  // 00522BA1 call [0x0092222C]
    c.eax = c.eax + 0x1C2u;  // 00522BA7 add eax, 0x1C2
    Push(c, c.eax);  // 00522BAC push eax
    Push(c, c.esi);  // 00522BAD push esi
    CallAt(c, R32(0x922B94u), 0x00522BB4);  // 00522BAE call [0x00922B94]
    Push(c, c.esi);  // 00522BB4 push esi
    CallAt(c, 0x0011DB20, 0x00522BBA);  // 00522BB5 call 0x0011DB20
    c.edi = c.eax;  // 00522BBA mov edi, eax
    c.esp = c.esp + 0x20u;  // 00522BBC add esp, 0x20
    if (c.edi == c.ebp) {  // 00522BC1 jnz 0x00522BC8
        c.edi = 0x922E94u;  // 00522BC3 mov edi, 0x922E94
    }
    Push(c, 0xFD2768EAu);  // 00522BC8 push 0xFD2768EA
    c.ecx = c.edi;  // 00522BCD mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00522BD4);  // 00522BCF call 0x0011DB70
    if (c.eax == c.ebp) {  // 00522BD6 jnz 0x00522BE6
        Push(c, 0xFFFFFFFFu);  // 00522BD8 push 0xFFFFFFFF
        Push(c, 0xFD2768EAu);  // 00522BDA push 0xFD2768EA
        c.ecx = c.edi;  // 00522BDF mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00522BE6);  // 00522BE1 call 0x0011EA10
    }
    c.ecx = R32(c.esp + 0x10u);  // 00522BE6 mov ecx, [esp+0x10]
    Push(c, 0x10u);  // 00522BEA push 0x10
    W32(c.eax, c.ecx);  // 00522BEC mov [eax], ecx
    CallAt(c, R32(0x922928u), 0x00522BF4);  // 00522BEE call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00522BF4 add esp, 0x04
    if (c.eax != c.ebp) {  // 00522BF9 jz 0x00522C11
        W32(c.eax, 0x7F4ADCu);  // 00522BFB mov dword ptr [eax], 0x7F4ADC
        W32(c.eax + 0x4u, 0x5211B0u);  // 00522C01 mov dword ptr [eax+0x04], 0x5211B0
        W32(c.eax + 0x8u, c.esi);  // 00522C08 mov [eax+0x08], esi
        W8(c.eax + 0xCu, uint8_t(0x0u));  // 00522C0B mov byte ptr [eax+0x0C], 0x00
        goto loc_00522C13;  // 00522C0F jmp 0x00522C13
    }
    c.eax = 0u;  // 00522C11 xor eax, eax
loc_00522C13:
    Push(c, c.ebp);  // 00522C13 push ebp
    Push(c, c.eax);  // 00522C14 push eax
    Push(c, c.esi);  // 00522C15 push esi
    Push(c, c.ebp);  // 00522C16 push ebp
    Push(c, c.ebp);  // 00522C17 push ebp
    Push(c, c.ebp);  // 00522C18 push ebp
    CallAt(c, R32(0x92216Cu), 0x00522C1F);  // 00522C19 call [0x0092216C]
    Push(c, 0xCu);  // 00522C1F push 0x0C
    CallAt(c, R32(0x922928u), 0x00522C27);  // 00522C21 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 00522C27 add esp, 0x1C
    if (c.eax != c.ebp) {  // 00522C2C jz 0x00522C40
        W32(c.eax, 0x7F5BA0u);  // 00522C2E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4F1700u);  // 00522C34 mov dword ptr [eax+0x04], 0x4F1700
        W32(c.eax + 0x8u, c.esi);  // 00522C3B mov [eax+0x08], esi
        goto loc_00522C42;  // 00522C3E jmp 0x00522C42
    }
    c.eax = 0u;  // 00522C40 xor eax, eax
loc_00522C42:
    Push(c, c.ebp);  // 00522C42 push ebp
    Push(c, c.eax);  // 00522C43 push eax
    Push(c, c.esi);  // 00522C44 push esi
    Push(c, c.ebp);  // 00522C45 push ebp
    Push(c, c.ebp);  // 00522C46 push ebp
    Push(c, c.ebp);  // 00522C47 push ebp
    CallAt(c, R32(0x92216Cu), 0x00522C4E);  // 00522C48 call [0x0092216C]
    Push(c, 0x1u);  // 00522C4E push 0x01
    Push(c, c.esi);  // 00522C50 push esi
    CallAt(c, R32(0x9228C0u), 0x00522C57);  // 00522C51 call [0x009228C0]
    Push(c, 0xCu);  // 00522C57 push 0x0C
    CallAt(c, R32(0x922928u), 0x00522C5F);  // 00522C59 call [0x00922928]
    c.esp = c.esp + 0x24u;  // 00522C5F add esp, 0x24
    if (c.eax != c.ebp) {  // 00522C64 jz 0x00522C78
        W32(c.eax, 0x7F5BA0u);  // 00522C66 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4EDC10u);  // 00522C6C mov dword ptr [eax+0x04], 0x4EDC10
        W32(c.eax + 0x8u, c.esi);  // 00522C73 mov [eax+0x08], esi
        goto loc_00522C7A;  // 00522C76 jmp 0x00522C7A
    }
    c.eax = 0u;  // 00522C78 xor eax, eax
loc_00522C7A:
    Push(c, c.ebp);  // 00522C7A push ebp
    Push(c, c.eax);  // 00522C7B push eax
    Push(c, c.esi);  // 00522C7C push esi
    Push(c, c.ebp);  // 00522C7D push ebp
    Push(c, c.ebp);  // 00522C7E push ebp
    Push(c, c.ebp);  // 00522C7F push ebp
    CallAt(c, R32(0x92216Cu), 0x00522C86);  // 00522C80 call [0x0092216C]
    c.edx = R32(c.esp + 0x60u);  // 00522C86 mov edx, [esp+0x60]
    c.esp = c.esp + 0x18u;  // 00522C8A add esp, 0x18
    c.ebx = c.ebx + 1u;  // 00522C8D inc ebx
    c.eax = 0u;  // 00522C8E xor eax, eax
    SetLow8(c.eax, (int32_t(c.ebx) < int32_t(c.edx)) ? 1u : 0u);  // 00522C92 setl al
    if (c.eax != c.ebp) goto loc_00522AF4;  // 00522C97 jnz 0x00522AF4
loc_00522C9D:
    c.eax = R32(0x921DBCu);  // 00522C9D mov eax, [0x00921DBC]
    if (c.eax != c.ebp) {  // 00522CA4 jz 0x00522CAB
        c.eax = c.eax + 0x4u;  // 00522CA6 add eax, 0x04
        goto loc_00522CAD;  // 00522CA9 jmp 0x00522CAD
    }
    c.eax = 0u;  // 00522CAB xor eax, eax
loc_00522CAD:
    c.eax = R32(c.eax);  // 00522CAD mov eax, [eax]
    Push(c, 0x8E116B02u);  // 00522CAF push 0x8E116B02
    Push(c, c.eax);  // 00522CB4 push eax
    CallAt(c, R32(0x9221A4u), 0x00522CBB);  // 00522CB5 call [0x009221A4]
    c.eax = R32(c.esp + 0x48u);  // 00522CBB mov eax, [esp+0x48]
    c.esp = c.esp + 0x8u;  // 00522CBF add esp, 0x08
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x84u, uint8_t(0x0u));  // 00522CC4 mov byte ptr [esp+0x84], 0x00
    if (ua != ub) {  // 00522CCC jz 0x00522CD7
        Push(c, c.eax);  // 00522CCE push eax
        CallAt(c, 0x002F5E10, 0x00522CD4);  // 00522CCF call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00522CD4 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x34u);  // 00522CD7 mov eax, [esp+0x34]
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x84u, 0xFFFFFFFFu);  // 00522CDD mov dword ptr [esp+0x84], 0xFFFFFFFF
    if (ua != ub) {  // 00522CE8 jz 0x00522CF3
        Push(c, c.eax);  // 00522CEA push eax
        CallAt(c, 0x002F5E10, 0x00522CF0);  // 00522CEB call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00522CF0 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x7Cu);  // 00522CF3 mov ecx, [esp+0x7C]
    c.edi = Pop(c);  // 00522CF7 pop edi
    c.esi = Pop(c);  // 00522CF8 pop esi
    c.ebp = Pop(c);  // 00522CF9 pop ebp
    W32(c.fs_base, c.ecx);  // 00522CFA mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00522D01 pop ebx
    c.esp = c.esp + 0x78u;  // 00522D02 add esp, 0x78
    return Ret(c);  // 00522D05 ret
}

// BroLvl_kasserine_pass_Event9SdkCharge_WaitNotifyLoop_524110 (00524110): a piece of BroLvl_kasserine_pass_Event9SdkCharge (+0x2C0); the texts e5_skipto_playerstart, targetname, molloy1844, done_spawning_engineers; calls BroLvl_kasspass_LoadVehicleSets, ScriptString_FromText, ScriptString_Release, BroLvl_kasserine_pass_Wait_4EBAF0, ScrWait_NotifyName, ScrHandle_GetString2AA0, DynArray_Resize, Scr_WaitTill; the script interface's 0x922928, 0x92216C, 0x9221C4, 0x9221CC, 0x922AC0, 0x922AB8, 0x9226F8, 0x922688; a loop; an SEH frame
void BroLvl_kasserine_pass_Event9SdkCharge_WaitNotifyLoop_524110(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 00524110 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00524116 push 0xFFFFFFFF
    Push(c, 0x348BAEu);  // 00524118 push 0x348BAE
    Push(c, c.eax);  // 0052411D push eax
    W32(c.fs_base, c.esp);  // 0052411E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x48u;  // 00524125 sub esp, 0x48
    Push(c, c.ebx);  // 00524128 push ebx
    Push(c, c.ebp);  // 00524129 push ebp
    Push(c, c.esi);  // 0052412A push esi
    Push(c, c.edi);  // 0052412B push edi
    Push(c, 0xCu);  // 0052412C push 0x0C
    CallAt(c, R32(0x922928u), 0x00524134);  // 0052412E call [0x00922928]
    c.ebp = R32(c.esp + 0x6Cu);  // 00524134 mov ebp, [esp+0x6C]
    c.ebx = 0u;  // 00524138 xor ebx, ebx
    c.esp = c.esp + 0x4u;  // 0052413A add esp, 0x04
    if (c.eax != c.ebx) {  // 0052413F jz 0x00524153
        W32(c.eax, 0x7F5BA0u);  // 00524141 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4EB620u);  // 00524147 mov dword ptr [eax+0x04], 0x4EB620
        W32(c.eax + 0x8u, c.ebp);  // 0052414E mov [eax+0x08], ebp
        goto loc_00524155;  // 00524151 jmp 0x00524155
    }
    c.eax = 0u;  // 00524153 xor eax, eax
loc_00524155:
    Push(c, c.ebx);  // 00524155 push ebx
    Push(c, c.eax);  // 00524156 push eax
    Push(c, c.ebp);  // 00524157 push ebp
    Push(c, c.ebx);  // 00524158 push ebx
    Push(c, c.ebx);  // 00524159 push ebx
    Push(c, c.ebx);  // 0052415A push ebx
    CallAt(c, R32(0x92216Cu), 0x00524161);  // 0052415B call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00524161 add esp, 0x18
    W32(c.esp + 0x14u, c.ebx);  // 00524164 mov [esp+0x14], ebx
    CallAt(c, 0x004FB580, 0x0052416D);  // 00524168 call 0x004FB580
    c.eax = R32(0x921DBCu);  // 0052416D mov eax, [0x00921DBC]
    if (c.eax != c.ebx) {  // 00524174 jz 0x0052417B
        c.eax = c.eax + 0x4u;  // 00524176 add eax, 0x04
        goto loc_0052417D;  // 00524179 jmp 0x0052417D
    }
    c.eax = 0u;  // 0052417B xor eax, eax
loc_0052417D:
    c.esi = R32(c.eax);  // 0052417D mov esi, [eax]
    Push(c, 0xCu);  // 0052417F push 0x0C
    CallAt(c, R32(0x922928u), 0x00524187);  // 00524181 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00524187 add esp, 0x04
    if (c.eax != c.ebx) {  // 0052418C jz 0x005241A0
        W32(c.eax, 0x7F5BA0u);  // 0052418E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x502D80u);  // 00524194 mov dword ptr [eax+0x04], 0x502D80
        W32(c.eax + 0x8u, c.esi);  // 0052419B mov [eax+0x08], esi
        goto loc_005241A2;  // 0052419E jmp 0x005241A2
    }
    c.eax = 0u;  // 005241A0 xor eax, eax
loc_005241A2:
    Push(c, c.ebx);  // 005241A2 push ebx
    Push(c, c.eax);  // 005241A3 push eax
    Push(c, c.esi);  // 005241A4 push esi
    Push(c, c.ebx);  // 005241A5 push ebx
    Push(c, c.ebx);  // 005241A6 push ebx
    Push(c, c.ebx);  // 005241A7 push ebx
    CallAt(c, R32(0x92216Cu), 0x005241AE);  // 005241A8 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005241AE add esp, 0x18
    Push(c, 0x8014E4u);  // 005241B1 push 0x8014E4
    c.ecx = c.esp + 0x1Cu;  // 005241B6 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x005241BF);  // 005241BA call 0x0011EB50
    Push(c, c.ebx);  // 005241BF push ebx
    Push(c, c.ebx);  // 005241C0 push ebx
    Push(c, c.ebx);  // 005241C1 push ebx
    c.eax = c.esp + 0x24u;  // 005241C2 lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 005241C6 push 0xD786B4C
    Push(c, c.eax);  // 005241CB push eax
    W32(c.esp + 0x74u, c.ebx);  // 005241CC mov [esp+0x74], ebx
    CallAt(c, R32(0x9221C4u), 0x005241D6);  // 005241D0 call [0x009221C4]
    c.edi = c.edi | 0xFFFFFFFFu;  // 005241D6 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 005241D9 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 005241DC lea ecx, [esp+0x18]
    c.esi = c.eax;  // 005241E0 mov esi, eax
    W32(c.esp + 0x60u, c.edi);  // 005241E2 mov [esp+0x60], edi
    CallAt(c, 0x0011D640, 0x005241EB);  // 005241E6 call 0x0011D640
    Push(c, c.ecx);  // 005241EB push ecx
    c.eax = c.esp;  // 005241EC mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 005241EE mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 005241F2 mov [eax], esi
    CallAt(c, 0x004EBAF0, 0x005241F9);  // 005241F4 call 0x004EBAF0
    c.esp = c.esp + 0x4u;  // 005241F9 add esp, 0x04
    Push(c, 0x82DDA8u);  // 005241FC push 0x82DDA8
    c.ecx = c.esp + 0x20u;  // 00524201 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0052420A);  // 00524205 call 0x0011EB50
    Push(c, 0x8014D8u);  // 0052420A push 0x8014D8
    c.ecx = c.esp + 0x1Cu;  // 0052420F lea ecx, [esp+0x1C]
    W32(c.esp + 0x64u, 0x1u);  // 00524213 mov dword ptr [esp+0x64], 0x01
    CallAt(c, 0x0011EB50, 0x00524220);  // 0052421B call 0x0011EB50
    Push(c, c.ebx);  // 00524220 push ebx
    Push(c, c.ebx);  // 00524221 push ebx
    c.ecx = c.esp + 0x24u;  // 00524222 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00524226 push ecx
    c.edx = c.esp + 0x24u;  // 00524227 lea edx, [esp+0x24]
    Push(c, c.edx);  // 0052422B push edx
    W8(c.esp + 0x70u, uint8_t(0x2u));  // 0052422C mov byte ptr [esp+0x70], 0x02
    CallAt(c, R32(0x9221CCu), 0x00524237);  // 00524231 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00524237 add esp, 0x10
    if (c.eax == c.edi) c.eax = c.ebx;  // 0052423C cmovz eax, ebx (flags of 0052423A cmp eax, edi)
    c.ecx = c.esp + 0x18u;  // 0052423F lea ecx, [esp+0x18]
    W32(c.esp + 0x14u, c.eax);  // 00524243 mov [esp+0x14], eax
    W8(c.esp + 0x60u, uint8_t(0x1u));  // 00524247 mov byte ptr [esp+0x60], 0x01
    CallAt(c, 0x0011D640, 0x00524251);  // 0052424C call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 00524251 lea ecx, [esp+0x1C]
    W32(c.esp + 0x60u, c.edi);  // 00524255 mov [esp+0x60], edi
    CallAt(c, 0x0011D640, 0x0052425E);  // 00524259 call 0x0011D640
    c.eax = R32(c.esp + 0x14u);  // 0052425E mov eax, [esp+0x14]
    Push(c, c.eax);  // 00524262 push eax
    c.ecx = c.esp + 0x44u;  // 00524263 lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 00524267 push ecx
    CallAt(c, R32(0x922AC0u), 0x0052426E);  // 00524268 call [0x00922AC0]
    c.edx = R32(c.eax);  // 0052426E mov edx, [eax]
    W32(c.esp + 0x30u, c.edx);  // 00524270 mov [esp+0x30], edx
    c.ecx = R32(c.eax + 0x4u);  // 00524274 mov ecx, [eax+0x04]
    W32(c.esp + 0x34u, c.ecx);  // 00524277 mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x8u);  // 0052427B mov edx, [eax+0x08]
    c.eax = R32(c.esp + 0x1Cu);  // 0052427E mov eax, [esp+0x1C]
    Push(c, c.eax);  // 00524282 push eax
    c.ecx = c.esp + 0x58u;  // 00524283 lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 00524287 push ecx
    W32(c.esp + 0x40u, c.edx);  // 00524288 mov [esp+0x40], edx
    CallAt(c, R32(0x922AB8u), 0x00524292);  // 0052428C call [0x00922AB8]
    c.edx = R32(c.eax);  // 00524292 mov edx, [eax]
    W32(c.esp + 0x44u, c.edx);  // 00524294 mov [esp+0x44], edx
    c.ecx = R32(c.eax + 0x4u);  // 00524298 mov ecx, [eax+0x04]
    W32(c.esp + 0x48u, c.ecx);  // 0052429B mov [esp+0x48], ecx
    c.edx = R32(c.eax + 0x8u);  // 0052429F mov edx, [eax+0x08]
    W32(c.esp + 0x4Cu, c.edx);  // 005242A2 mov [esp+0x4C], edx
    c.eax = R32(0x921DBCu);  // 005242A6 mov eax, [0x00921DBC]
    c.eax = R32(c.eax + 0x974u);  // 005242AB mov eax, [eax+0x974]
    Push(c, 0x1u);  // 005242B1 push 0x01
    c.ecx = c.esp + 0x3Cu;  // 005242B3 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 005242B7 push ecx
    c.edx = c.esp + 0x4Cu;  // 005242B8 lea edx, [esp+0x4C]
    Push(c, c.edx);  // 005242BC push edx
    Push(c, c.eax);  // 005242BD push eax
    CallAt(c, R32(0x9226F8u), 0x005242C4);  // 005242BE call [0x009226F8]
    c.eax = R32(0x921DBCu);  // 005242C4 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x20u;  // 005242C9 add esp, 0x20
    if (c.eax != c.ebx) {  // 005242CE jz 0x005242D5
        c.eax = c.eax + 0x4u;  // 005242D0 add eax, 0x04
        goto loc_005242D7;  // 005242D3 jmp 0x005242D7
    }
    c.eax = 0u;  // 005242D5 xor eax, eax
loc_005242D7:
    c.esi = R32(c.eax);  // 005242D7 mov esi, [eax]
    Push(c, 0xCu);  // 005242D9 push 0x0C
    CallAt(c, R32(0x922928u), 0x005242E1);  // 005242DB call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005242E1 add esp, 0x04
    if (c.eax != c.ebx) {  // 005242E6 jz 0x005242FA
        W32(c.eax, 0x7F5BA0u);  // 005242E8 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x501DD0u);  // 005242EE mov dword ptr [eax+0x04], 0x501DD0
        W32(c.eax + 0x8u, c.esi);  // 005242F5 mov [eax+0x08], esi
        goto loc_005242FC;  // 005242F8 jmp 0x005242FC
    }
    c.eax = 0u;  // 005242FA xor eax, eax
loc_005242FC:
    Push(c, c.ebx);  // 005242FC push ebx
    Push(c, c.eax);  // 005242FD push eax
    Push(c, c.esi);  // 005242FE push esi
    Push(c, c.ebx);  // 005242FF push ebx
    Push(c, c.ebx);  // 00524300 push ebx
    Push(c, c.ebx);  // 00524301 push ebx
    CallAt(c, R32(0x92216Cu), 0x00524308);  // 00524302 call [0x0092216C]
    c.eax = R32(0x921DBCu);  // 00524308 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x18u;  // 0052430D add esp, 0x18
    if (c.eax != c.ebx) {  // 00524312 jz 0x00524319
        c.ecx = c.eax + 0x4u;  // 00524314 lea ecx, [eax+0x04]
        goto loc_0052431B;  // 00524317 jmp 0x0052431B
    }
    c.ecx = 0u;  // 00524319 xor ecx, ecx
loc_0052431B:
    Push(c, 0x800D74u);  // 0052431B push 0x800D74
    Push(c, c.ecx);  // 00524320 push ecx
    c.ecx = R32(c.ecx);  // 00524321 mov ecx, [ecx]
    c.eax = c.esp;  // 00524323 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00524325 mov [esp+0x2C], esp
    W32(c.eax, c.ecx);  // 00524329 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x00524330);  // 0052432B call 0x0011E750
    c.ecx = R32(0x921DBCu);  // 00524330 mov ecx, [0x00921DBC]
    c.eax = R32(c.ecx + 0x868u);  // 00524336 mov eax, [ecx+0x868]
    c.edx = 0u;  // 0052433C xor edx, edx
    c.esp = c.esp + 0x8u;  // 0052433E add esp, 0x08
    SetLow8(c.edx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 00524343 setnle dl
    c.eax = c.edx;  // 00524346 mov eax, edx
    if (c.eax == c.ebx) goto loc_005244D8;  // 0052434A jz 0x005244D8
    c.esi = 0x1u;  // 00524350 mov esi, 0x01
    goto loc_00524360;  // 00524355 jmp 0x00524360
loc_00524357:
    c.edi = c.edi | 0xFFFFFFFFu;  // 00524357 or edi, 0xFFFFFFFF
    c.ebx = c.ebx;  // 0052435A lea ebx, [ebx]
loc_00524360:
    c.eax = c.esp + 0x18u;  // 00524360 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00524364 push eax
    c.ecx = c.esp + 0x18u;  // 00524365 lea ecx, [esp+0x18]
    CallAt(c, 0x00119A80, 0x0052436E);  // 00524369 call 0x00119A80
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x18u;  // 00524371 lea ecx, [esp+0x18]
    W8(c.esp + 0x13u, uint8_t((ua != ub) ? 1u : 0u));  // 00524375 setnz byte ptr [esp+0x13]
    CallAt(c, 0x0011D640, 0x0052437F);  // 0052437A call 0x0011D640
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x13u)));  // 0052437F mov al, byte ptr [esp+0x13]
    if ((c.eax & 0xFF) != 0) {  // 00524385 jz 0x005243E8
        Push(c, 0x82DDA8u);  // 00524387 push 0x82DDA8
        c.ecx = c.esp + 0x20u;  // 0052438C lea ecx, [esp+0x20]
        CallAt(c, 0x0011EB50, 0x00524395);  // 00524390 call 0x0011EB50
        c.ecx = c.esp + 0x20u;  // 00524395 lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 00524399 push ecx
        c.ecx = c.esp + 0x18u;  // 0052439A lea ecx, [esp+0x18]
        W32(c.esp + 0x64u, 0x3u);  // 0052439E mov dword ptr [esp+0x64], 0x03
        CallAt(c, 0x00119A80, 0x005243AB);  // 005243A6 call 0x00119A80
        Push(c, 0x0u);  // 005243AB push 0x00
        Push(c, 0x0u);  // 005243AD push 0x00
        c.edx = c.esp + 0x24u;  // 005243AF lea edx, [esp+0x24]
        Push(c, c.edx);  // 005243B3 push edx
        Push(c, c.eax);  // 005243B4 push eax
        W8(c.esp + 0x70u, uint8_t(0x4u));  // 005243B5 mov byte ptr [esp+0x70], 0x04
        CallAt(c, R32(0x9221CCu), 0x005243C0);  // 005243BA call [0x009221CC]
        c.esp = c.esp + 0x10u;  // 005243C0 add esp, 0x10
        if (c.eax == c.edi) {  // 005243C5 jnz 0x005243C9
            c.eax = 0u;  // 005243C7 xor eax, eax
        }
        c.ecx = c.esp + 0x20u;  // 005243C9 lea ecx, [esp+0x20]
        W32(c.esp + 0x14u, c.eax);  // 005243CD mov [esp+0x14], eax
        W8(c.esp + 0x60u, uint8_t(0x3u));  // 005243D1 mov byte ptr [esp+0x60], 0x03
        CallAt(c, 0x0011D640, 0x005243DB);  // 005243D6 call 0x0011D640
        c.ecx = c.esp + 0x1Cu;  // 005243DB lea ecx, [esp+0x1C]
        W32(c.esp + 0x60u, c.edi);  // 005243DF mov [esp+0x60], edi
        CallAt(c, 0x0011D640, 0x005243E8);  // 005243E3 call 0x0011D640
    }
    c.eax = R32(c.esp + 0x14u);  // 005243E8 mov eax, [esp+0x14]
    Push(c, c.eax);  // 005243EC push eax
    c.ecx = c.esp + 0x50u;  // 005243ED lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 005243F1 push ecx
    CallAt(c, R32(0x922AC0u), 0x005243F8);  // 005243F2 call [0x00922AC0]
    c.edx = R32(c.eax);  // 005243F8 mov edx, [eax]
    W32(c.esp + 0x3Cu, c.edx);  // 005243FA mov [esp+0x3C], edx
    c.ecx = R32(c.eax + 0x4u);  // 005243FE mov ecx, [eax+0x04]
    W32(c.esp + 0x40u, c.ecx);  // 00524401 mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x8u);  // 00524405 mov edx, [eax+0x08]
    c.eax = R32(c.esp + 0x1Cu);  // 00524408 mov eax, [esp+0x1C]
    Push(c, c.eax);  // 0052440C push eax
    c.ecx = c.esp + 0x4Cu;  // 0052440D lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 00524411 push ecx
    W32(c.esp + 0x4Cu, c.edx);  // 00524412 mov [esp+0x4C], edx
    CallAt(c, R32(0x922AB8u), 0x0052441C);  // 00524416 call [0x00922AB8]
    c.edx = R32(c.eax);  // 0052441C mov edx, [eax]
    c.edi = R32(0x921DBCu);  // 0052441E mov edi, [0x00921DBC]
    W32(c.esp + 0x38u, c.edx);  // 00524424 mov [esp+0x38], edx
    c.ecx = R32(c.eax + 0x4u);  // 00524428 mov ecx, [eax+0x04]
    W32(c.esp + 0x3Cu, c.ecx);  // 0052442B mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x8u);  // 0052442F mov edx, [eax+0x08]
    c.edi = c.edi + 0x860u;  // 00524432 add edi, 0x860
    W32(c.esp + 0x40u, c.edx);  // 00524438 mov [esp+0x40], edx
    c.eax = R32(c.edi + 0x8u);  // 0052443C mov eax, [edi+0x08]
    c.ebp = c.esi - 0x1u;  // 0052443F lea ebp, [esi-0x01]
    c.esp = c.esp + 0x10u;  // 00524442 add esp, 0x10
    if (c.ebp >= c.eax) {  // 00524447 jb 0x00524455
        c.eax = c.esi + 0x3u;  // 00524449 lea eax, [esi+0x03]
        Push(c, c.eax);  // 0052444C push eax
        Push(c, c.esi);  // 0052444D push esi
        c.ecx = c.edi;  // 0052444E mov ecx, edi
        CallAt(c, 0x00015A90, 0x00524455);  // 00524450 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00524455 mov eax, [edi]
    Push(c, 0x1u);  // 00524457 push 0x01
    c.ecx = c.esp + 0x38u;  // 00524459 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 0052445D push ecx
    c.eax = c.eax + c.ebx;  // 0052445E add eax, ebx
    c.eax = R32(c.eax);  // 00524460 mov eax, [eax]
    c.edx = c.esp + 0x30u;  // 00524462 lea edx, [esp+0x30]
    Push(c, c.edx);  // 00524466 push edx
    Push(c, c.eax);  // 00524467 push eax
    CallAt(c, R32(0x9226F8u), 0x0052446E);  // 00524468 call [0x009226F8]
    c.edi = R32(0x921DBCu);  // 0052446E mov edi, [0x00921DBC]
    c.eax = R32(c.edi + 0x868u);  // 00524474 mov eax, [edi+0x868]
    c.edi = c.edi + 0x860u;  // 0052447A add edi, 0x860
    c.esp = c.esp + 0x10u;  // 00524480 add esp, 0x10
    if (c.ebp >= c.eax) {  // 00524485 jb 0x00524493
        c.eax = c.esi + 0x3u;  // 00524487 lea eax, [esi+0x03]
        Push(c, c.eax);  // 0052448A push eax
        Push(c, c.esi);  // 0052448B push esi
        c.ecx = c.edi;  // 0052448C mov ecx, edi
        CallAt(c, 0x00015A90, 0x00524493);  // 0052448E call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00524493 mov eax, [edi]
    c.eax = c.eax + c.ebx;  // 00524495 add eax, ebx
    c.eax = R32(c.eax);  // 00524497 mov eax, [eax]
    c.ecx = c.esp + 0x14u;  // 00524499 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0052449D push ecx
    Push(c, c.eax);  // 0052449E push eax
    CallAt(c, R32(0x922688u), 0x005244A5);  // 0052449F call [0x00922688]
    c.ecx = R32(0x921DBCu);  // 005244A5 mov ecx, [0x00921DBC]
    c.eax = R32(c.ecx + 0x868u);  // 005244AB mov eax, [ecx+0x868]
    c.esp = c.esp + 0x8u;  // 005244B1 add esp, 0x08
    c.esi = c.esi + 1u;  // 005244B4 inc esi
    W32(c.esp + 0x24u, c.ecx);  // 005244B5 mov [esp+0x24], ecx
    c.ecx = 0u;  // 005244B9 xor ecx, ecx
    c.ebx = c.ebx + 0x4u;  // 005244BB add ebx, 0x04
    c.edx = c.esi - 0x1u;  // 005244BE lea edx, [esi-0x01]
    SetLow8(c.ecx, (int32_t(c.edx) < int32_t(c.eax)) ? 1u : 0u);  // 005244C3 setl cl
    c.eax = c.ecx;  // 005244C6 mov eax, ecx
    ua = c.eax;
    c.ecx = R32(c.esp + 0x24u);  // 005244CA mov ecx, [esp+0x24]
    if (ua != 0) goto loc_00524357;  // 005244CE jnz 0x00524357
    c.ebp = R32(c.esp + 0x68u);  // 005244D4 mov ebp, [esp+0x68]
loc_005244D8:
    c.esi = R32(c.ecx + 0x4u);  // 005244D8 mov esi, [ecx+0x04]
    Push(c, 0x10u);  // 005244DB push 0x10
    CallAt(c, R32(0x922928u), 0x005244E3);  // 005244DD call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005244E3 add esp, 0x04
    if (c.eax != 0) {  // 005244E8 jz 0x00524500
        W32(c.eax, 0x7F4ADCu);  // 005244EA mov dword ptr [eax], 0x7F4ADC
        W32(c.eax + 0x4u, 0x522750u);  // 005244F0 mov dword ptr [eax+0x04], 0x522750
        W32(c.eax + 0x8u, c.esi);  // 005244F7 mov [eax+0x08], esi
        W8(c.eax + 0xCu, uint8_t(0x1u));  // 005244FA mov byte ptr [eax+0x0C], 0x01
        goto loc_00524502;  // 005244FE jmp 0x00524502
    }
    c.eax = 0u;  // 00524500 xor eax, eax
loc_00524502:
    Push(c, 0x0u);  // 00524502 push 0x00
    Push(c, c.eax);  // 00524504 push eax
    Push(c, c.esi);  // 00524505 push esi
    Push(c, 0x0u);  // 00524506 push 0x00
    Push(c, 0x0u);  // 00524508 push 0x00
    Push(c, 0x0u);  // 0052450A push 0x00
    CallAt(c, R32(0x92216Cu), 0x00524512);  // 0052450C call [0x0092216C]
    c.eax = R32(0x921DBCu);  // 00524512 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x18u;  // 00524517 add esp, 0x18
    if (c.eax != 0) {  // 0052451C jz 0x00524523
        c.ecx = c.eax + 0x4u;  // 0052451E lea ecx, [eax+0x04]
        goto loc_00524525;  // 00524521 jmp 0x00524525
    }
    c.ecx = 0u;  // 00524523 xor ecx, ecx
loc_00524525:
    c.eax = 0x8E116B02u;  // 00524525 mov eax, 0x8E116B02
    Push(c, c.eax);  // 0052452A push eax
    Push(c, c.ecx);  // 0052452B push ecx
    c.ecx = R32(c.ecx);  // 0052452C mov ecx, [ecx]
    c.eax = c.esp;  // 0052452E mov eax, esp
    W32(c.esp + 0x70u, c.esp);  // 00524530 mov [esp+0x70], esp
    W32(c.eax, c.ecx);  // 00524534 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0052453B);  // 00524536 call 0x0011E570
    Push(c, 0xCu);  // 0052453B push 0x0C
    CallAt(c, R32(0x922928u), 0x00524543);  // 0052453D call [0x00922928]
    c.esp = c.esp + 0xCu;  // 00524543 add esp, 0x0C
    if (c.eax != 0) {  // 00524548 jz 0x0052455C
        W32(c.eax, 0x7F5BA0u);  // 0052454A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x50E760u);  // 00524550 mov dword ptr [eax+0x04], 0x50E760
        W32(c.eax + 0x8u, c.ebp);  // 00524557 mov [eax+0x08], ebp
        goto loc_0052455E;  // 0052455A jmp 0x0052455E
    }
    c.eax = 0u;  // 0052455C xor eax, eax
loc_0052455E:
    Push(c, 0x0u);  // 0052455E push 0x00
    Push(c, c.eax);  // 00524560 push eax
    Push(c, c.ebp);  // 00524561 push ebp
    Push(c, 0x0u);  // 00524562 push 0x00
    Push(c, 0x0u);  // 00524564 push 0x00
    Push(c, 0x0u);  // 00524566 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0052456E);  // 00524568 call [0x0092216C]
    Push(c, 0xCu);  // 0052456E push 0x0C
    CallAt(c, R32(0x922928u), 0x00524576);  // 00524570 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 00524576 add esp, 0x1C
    if (c.eax != 0) {  // 0052457B jz 0x0052458F
        W32(c.eax, 0x7F5BA0u);  // 0052457D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4EDD90u);  // 00524583 mov dword ptr [eax+0x04], 0x4EDD90
        W32(c.eax + 0x8u, c.ebp);  // 0052458A mov [eax+0x08], ebp
        goto loc_00524591;  // 0052458D jmp 0x00524591
    }
    c.eax = 0u;  // 0052458F xor eax, eax
loc_00524591:
    Push(c, 0x0u);  // 00524591 push 0x00
    Push(c, c.eax);  // 00524593 push eax
    Push(c, c.ebp);  // 00524594 push ebp
    Push(c, 0x0u);  // 00524595 push 0x00
    Push(c, 0x0u);  // 00524597 push 0x00
    Push(c, 0x0u);  // 00524599 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005245A1);  // 0052459B call [0x0092216C]
    c.ecx = R32(c.esp + 0x70u);  // 005245A1 mov ecx, [esp+0x70]
    c.esp = c.esp + 0x18u;  // 005245A5 add esp, 0x18
    c.edi = Pop(c);  // 005245A8 pop edi
    c.esi = Pop(c);  // 005245A9 pop esi
    c.ebp = Pop(c);  // 005245AA pop ebp
    W32(c.fs_base, c.ecx);  // 005245AB mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005245B2 pop ebx
    c.esp = c.esp + 0x54u;  // 005245B3 add esp, 0x54
    return Ret(c);  // 005245B6 ret
}

// BroLvl_kasserine_pass_WaitNotifyLoop_526280 (00526280): a piece of FUN_00526090 (+0x1F0); the texts event8_skipto_playerstart, targetname, molloy1947, done_spawning_engineers, the_springfield, script_origin; calls BroLvl_kasspass_LoadVehicleSets, ScriptString_FromText, ScriptString_Release, BroLvl_kasserine_pass_Wait_4EBAF0, ScrWait_NotifyName, ScrHandle_GetString2AA0, DynArray_Resize, DynArray_ReserveString_PROLOGUE, Scr_WaitOnObject, Scr_Wait; the script interface's 0x922928, 0x92216C, 0x9221C4, 0x9221CC, 0x922AC0, 0x922AB8, 0x9226F8, 0x922688, 0x922564, 0x922494, 0x9224A4, 0x9222F0; a loop; an SEH frame
void BroLvl_kasserine_pass_WaitNotifyLoop_526280(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 00526280 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00526286 push 0xFFFFFFFF
    Push(c, 0x348D5Cu);  // 00526288 push 0x348D5C
    Push(c, c.eax);  // 0052628D push eax
    W32(c.fs_base, c.esp);  // 0052628E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x44u;  // 00526295 sub esp, 0x44
    Push(c, c.ebx);  // 00526298 push ebx
    Push(c, c.ebp);  // 00526299 push ebp
    Push(c, c.esi);  // 0052629A push esi
    Push(c, c.edi);  // 0052629B push edi
    Push(c, 0xCu);  // 0052629C push 0x0C
    CallAt(c, R32(0x922928u), 0x005262A4);  // 0052629E call [0x00922928]
    c.ebx = R32(c.esp + 0x68u);  // 005262A4 mov ebx, [esp+0x68]
    c.ebp = 0u;  // 005262A8 xor ebp, ebp
    c.esp = c.esp + 0x4u;  // 005262AA add esp, 0x04
    if (c.eax != c.ebp) {  // 005262AF jz 0x005262C3
        W32(c.eax, 0x7F5BA0u);  // 005262B1 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4EB890u);  // 005262B7 mov dword ptr [eax+0x04], 0x4EB890
        W32(c.eax + 0x8u, c.ebx);  // 005262BE mov [eax+0x08], ebx
        goto loc_005262C5;  // 005262C1 jmp 0x005262C5
    }
    c.eax = 0u;  // 005262C3 xor eax, eax
loc_005262C5:
    Push(c, c.ebp);  // 005262C5 push ebp
    Push(c, c.eax);  // 005262C6 push eax
    Push(c, c.ebx);  // 005262C7 push ebx
    Push(c, c.ebp);  // 005262C8 push ebp
    Push(c, c.ebp);  // 005262C9 push ebp
    Push(c, c.ebp);  // 005262CA push ebp
    CallAt(c, R32(0x92216Cu), 0x005262D1);  // 005262CB call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005262D1 add esp, 0x18
    W32(c.esp + 0x14u, c.ebp);  // 005262D4 mov [esp+0x14], ebp
    CallAt(c, 0x004FB580, 0x005262DD);  // 005262D8 call 0x004FB580
    Push(c, 0x801558u);  // 005262DD push 0x801558
    c.ecx = c.esp + 0x1Cu;  // 005262E2 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x005262EB);  // 005262E6 call 0x0011EB50
    Push(c, c.ebp);  // 005262EB push ebp
    Push(c, c.ebp);  // 005262EC push ebp
    Push(c, c.ebp);  // 005262ED push ebp
    c.eax = c.esp + 0x24u;  // 005262EE lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 005262F2 push 0xD786B4C
    Push(c, c.eax);  // 005262F7 push eax
    W32(c.esp + 0x70u, c.ebp);  // 005262F8 mov [esp+0x70], ebp
    CallAt(c, R32(0x9221C4u), 0x00526302);  // 005262FC call [0x009221C4]
    c.edi = c.edi | 0xFFFFFFFFu;  // 00526302 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 00526305 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 00526308 lea ecx, [esp+0x18]
    c.esi = c.eax;  // 0052630C mov esi, eax
    W32(c.esp + 0x5Cu, c.edi);  // 0052630E mov [esp+0x5C], edi
    CallAt(c, 0x0011D640, 0x00526317);  // 00526312 call 0x0011D640
    Push(c, c.ecx);  // 00526317 push ecx
    c.eax = c.esp;  // 00526318 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0052631A mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 0052631E mov [eax], esi
    CallAt(c, 0x004EBAF0, 0x00526325);  // 00526320 call 0x004EBAF0
    c.esp = c.esp + 0x4u;  // 00526325 add esp, 0x04
    Push(c, 0x82DDA8u);  // 00526328 push 0x82DDA8
    c.ecx = c.esp + 0x20u;  // 0052632D lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00526336);  // 00526331 call 0x0011EB50
    Push(c, 0x801E80u);  // 00526336 push 0x801E80
    c.ecx = c.esp + 0x1Cu;  // 0052633B lea ecx, [esp+0x1C]
    W32(c.esp + 0x60u, 0x1u);  // 0052633F mov dword ptr [esp+0x60], 0x01
    CallAt(c, 0x0011EB50, 0x0052634C);  // 00526347 call 0x0011EB50
    Push(c, c.ebp);  // 0052634C push ebp
    Push(c, c.ebp);  // 0052634D push ebp
    c.ecx = c.esp + 0x24u;  // 0052634E lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00526352 push ecx
    c.edx = c.esp + 0x24u;  // 00526353 lea edx, [esp+0x24]
    Push(c, c.edx);  // 00526357 push edx
    W8(c.esp + 0x6Cu, uint8_t(0x2u));  // 00526358 mov byte ptr [esp+0x6C], 0x02
    CallAt(c, R32(0x9221CCu), 0x00526363);  // 0052635D call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00526363 add esp, 0x10
    if (c.eax == c.edi) c.eax = c.ebp;  // 00526368 cmovz eax, ebp (flags of 00526366 cmp eax, edi)
    c.ecx = c.esp + 0x18u;  // 0052636B lea ecx, [esp+0x18]
    W32(c.esp + 0x14u, c.eax);  // 0052636F mov [esp+0x14], eax
    W8(c.esp + 0x5Cu, uint8_t(0x1u));  // 00526373 mov byte ptr [esp+0x5C], 0x01
    CallAt(c, 0x0011D640, 0x0052637D);  // 00526378 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 0052637D lea ecx, [esp+0x1C]
    W32(c.esp + 0x5Cu, c.edi);  // 00526381 mov [esp+0x5C], edi
    CallAt(c, 0x0011D640, 0x0052638A);  // 00526385 call 0x0011D640
    c.eax = R32(c.esp + 0x14u);  // 0052638A mov eax, [esp+0x14]
    Push(c, c.eax);  // 0052638E push eax
    c.ecx = c.esp + 0x40u;  // 0052638F lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 00526393 push ecx
    CallAt(c, R32(0x922AC0u), 0x0052639A);  // 00526394 call [0x00922AC0]
    c.edx = R32(c.eax);  // 0052639A mov edx, [eax]
    W32(c.esp + 0x2Cu, c.edx);  // 0052639C mov [esp+0x2C], edx
    c.ecx = R32(c.eax + 0x4u);  // 005263A0 mov ecx, [eax+0x04]
    W32(c.esp + 0x30u, c.ecx);  // 005263A3 mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x8u);  // 005263A7 mov edx, [eax+0x08]
    c.eax = R32(c.esp + 0x1Cu);  // 005263AA mov eax, [esp+0x1C]
    Push(c, c.eax);  // 005263AE push eax
    c.ecx = c.esp + 0x54u;  // 005263AF lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 005263B3 push ecx
    W32(c.esp + 0x3Cu, c.edx);  // 005263B4 mov [esp+0x3C], edx
    CallAt(c, R32(0x922AB8u), 0x005263BE);  // 005263B8 call [0x00922AB8]
    c.edx = R32(c.eax);  // 005263BE mov edx, [eax]
    W32(c.esp + 0x40u, c.edx);  // 005263C0 mov [esp+0x40], edx
    c.ecx = R32(c.eax + 0x4u);  // 005263C4 mov ecx, [eax+0x04]
    W32(c.esp + 0x44u, c.ecx);  // 005263C7 mov [esp+0x44], ecx
    c.edx = R32(c.eax + 0x8u);  // 005263CB mov edx, [eax+0x08]
    c.eax = R32(0x921DBCu);  // 005263CE mov eax, [0x00921DBC]
    Push(c, 0x1u);  // 005263D3 push 0x01
    W32(c.esp + 0x4Cu, c.edx);  // 005263D5 mov [esp+0x4C], edx
    c.eax = R32(c.eax + 0x974u);  // 005263D9 mov eax, [eax+0x974]
    c.ecx = c.esp + 0x38u;  // 005263DF lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 005263E3 push ecx
    c.edx = c.esp + 0x48u;  // 005263E4 lea edx, [esp+0x48]
    Push(c, c.edx);  // 005263E8 push edx
    Push(c, c.eax);  // 005263E9 push eax
    CallAt(c, R32(0x9226F8u), 0x005263F0);  // 005263EA call [0x009226F8]
    c.eax = R32(0x921DBCu);  // 005263F0 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x20u;  // 005263F5 add esp, 0x20
    if (c.eax != c.ebp) {  // 005263FA jz 0x00526401
        c.eax = c.eax + 0x4u;  // 005263FC add eax, 0x04
        goto loc_00526403;  // 005263FF jmp 0x00526403
    }
    c.eax = 0u;  // 00526401 xor eax, eax
loc_00526403:
    c.esi = R32(c.eax);  // 00526403 mov esi, [eax]
    Push(c, 0xCu);  // 00526405 push 0x0C
    CallAt(c, R32(0x922928u), 0x0052640D);  // 00526407 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0052640D add esp, 0x04
    if (c.eax != c.ebp) {  // 00526412 jz 0x00526426
        W32(c.eax, 0x7F5BA0u);  // 00526414 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x501DD0u);  // 0052641A mov dword ptr [eax+0x04], 0x501DD0
        W32(c.eax + 0x8u, c.esi);  // 00526421 mov [eax+0x08], esi
        goto loc_00526428;  // 00526424 jmp 0x00526428
    }
    c.eax = 0u;  // 00526426 xor eax, eax
loc_00526428:
    Push(c, c.ebp);  // 00526428 push ebp
    Push(c, c.eax);  // 00526429 push eax
    Push(c, c.esi);  // 0052642A push esi
    Push(c, c.ebp);  // 0052642B push ebp
    Push(c, c.ebp);  // 0052642C push ebp
    Push(c, c.ebp);  // 0052642D push ebp
    CallAt(c, R32(0x92216Cu), 0x00526434);  // 0052642E call [0x0092216C]
    c.eax = R32(0x921DBCu);  // 00526434 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x18u;  // 00526439 add esp, 0x18
    if (c.eax != c.ebp) {  // 0052643E jz 0x00526445
        c.ecx = c.eax + 0x4u;  // 00526440 lea ecx, [eax+0x04]
        goto loc_00526447;  // 00526443 jmp 0x00526447
    }
    c.ecx = 0u;  // 00526445 xor ecx, ecx
loc_00526447:
    Push(c, 0x800D74u);  // 00526447 push 0x800D74
    Push(c, c.ecx);  // 0052644C push ecx
    c.ecx = R32(c.ecx);  // 0052644D mov ecx, [ecx]
    c.eax = c.esp;  // 0052644F mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00526451 mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 00526455 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x0052645C);  // 00526457 call 0x0011E750
    c.edx = R32(0x921DBCu);  // 0052645C mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x868u);  // 00526462 mov eax, [edx+0x868]
    c.ecx = 0u;  // 00526468 xor ecx, ecx
    c.esp = c.esp + 0x8u;  // 0052646A add esp, 0x08
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebp)) ? 1u : 0u);  // 0052646F setnle cl
    c.eax = c.ecx;  // 00526472 mov eax, ecx
    if (c.eax == c.ebp) goto loc_005265F6;  // 00526476 jz 0x005265F6
    c.ebx = 0u;  // 0052647C xor ebx, ebx
    c.esi = 0x1u;  // 0052647E mov esi, 0x01
loc_00526483:
    c.edx = c.esp + 0x18u;  // 00526483 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00526487 push edx
    c.ecx = c.esp + 0x18u;  // 00526488 lea ecx, [esp+0x18]
    CallAt(c, 0x00119A80, 0x00526491);  // 0052648C call 0x00119A80
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x18u;  // 00526494 lea ecx, [esp+0x18]
    W8(c.esp + 0x13u, uint8_t((ua != ub) ? 1u : 0u));  // 00526498 setnz byte ptr [esp+0x13]
    CallAt(c, 0x0011D640, 0x005264A2);  // 0052649D call 0x0011D640
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x13u)));  // 005264A2 mov al, byte ptr [esp+0x13]
    if ((c.eax & 0xFF) != 0) {  // 005264A8 jz 0x0052650B
        Push(c, 0x82DDA8u);  // 005264AA push 0x82DDA8
        c.ecx = c.esp + 0x20u;  // 005264AF lea ecx, [esp+0x20]
        CallAt(c, 0x0011EB50, 0x005264B8);  // 005264B3 call 0x0011EB50
        c.eax = c.esp + 0x20u;  // 005264B8 lea eax, [esp+0x20]
        Push(c, c.eax);  // 005264BC push eax
        c.ecx = c.esp + 0x18u;  // 005264BD lea ecx, [esp+0x18]
        W32(c.esp + 0x60u, 0x3u);  // 005264C1 mov dword ptr [esp+0x60], 0x03
        CallAt(c, 0x00119A80, 0x005264CE);  // 005264C9 call 0x00119A80
        Push(c, 0x0u);  // 005264CE push 0x00
        Push(c, 0x0u);  // 005264D0 push 0x00
        c.ecx = c.esp + 0x24u;  // 005264D2 lea ecx, [esp+0x24]
        Push(c, c.ecx);  // 005264D6 push ecx
        Push(c, c.eax);  // 005264D7 push eax
        W8(c.esp + 0x6Cu, uint8_t(0x4u));  // 005264D8 mov byte ptr [esp+0x6C], 0x04
        CallAt(c, R32(0x9221CCu), 0x005264E3);  // 005264DD call [0x009221CC]
        c.esp = c.esp + 0x10u;  // 005264E3 add esp, 0x10
        if (c.eax == c.edi) {  // 005264E8 jnz 0x005264EC
            c.eax = 0u;  // 005264EA xor eax, eax
        }
        c.ecx = c.esp + 0x20u;  // 005264EC lea ecx, [esp+0x20]
        W32(c.esp + 0x14u, c.eax);  // 005264F0 mov [esp+0x14], eax
        W8(c.esp + 0x5Cu, uint8_t(0x3u));  // 005264F4 mov byte ptr [esp+0x5C], 0x03
        CallAt(c, 0x0011D640, 0x005264FE);  // 005264F9 call 0x0011D640
        c.ecx = c.esp + 0x1Cu;  // 005264FE lea ecx, [esp+0x1C]
        W32(c.esp + 0x5Cu, c.edi);  // 00526502 mov [esp+0x5C], edi
        CallAt(c, 0x0011D640, 0x0052650B);  // 00526506 call 0x0011D640
    }
    c.edx = R32(c.esp + 0x14u);  // 0052650B mov edx, [esp+0x14]
    Push(c, c.edx);  // 0052650F push edx
    c.eax = c.esp + 0x4Cu;  // 00526510 lea eax, [esp+0x4C]
    Push(c, c.eax);  // 00526514 push eax
    CallAt(c, R32(0x922AC0u), 0x0052651B);  // 00526515 call [0x00922AC0]
    c.ecx = R32(c.eax);  // 0052651B mov ecx, [eax]
    W32(c.esp + 0x38u, c.ecx);  // 0052651D mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x4u);  // 00526521 mov edx, [eax+0x04]
    c.ecx = R32(c.esp + 0x1Cu);  // 00526524 mov ecx, [esp+0x1C]
    W32(c.esp + 0x3Cu, c.edx);  // 00526528 mov [esp+0x3C], edx
    c.eax = R32(c.eax + 0x8u);  // 0052652C mov eax, [eax+0x08]
    Push(c, c.ecx);  // 0052652F push ecx
    c.edx = c.esp + 0x48u;  // 00526530 lea edx, [esp+0x48]
    Push(c, c.edx);  // 00526534 push edx
    W32(c.esp + 0x48u, c.eax);  // 00526535 mov [esp+0x48], eax
    CallAt(c, R32(0x922AB8u), 0x0052653F);  // 00526539 call [0x00922AB8]
    c.ecx = R32(c.eax);  // 0052653F mov ecx, [eax]
    c.edi = R32(0x921DBCu);  // 00526541 mov edi, [0x00921DBC]
    W32(c.esp + 0x34u, c.ecx);  // 00526547 mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x4u);  // 0052654B mov edx, [eax+0x04]
    W32(c.esp + 0x38u, c.edx);  // 0052654E mov [esp+0x38], edx
    c.eax = R32(c.eax + 0x8u);  // 00526552 mov eax, [eax+0x08]
    c.edi = c.edi + 0x860u;  // 00526555 add edi, 0x860
    W32(c.esp + 0x3Cu, c.eax);  // 0052655B mov [esp+0x3C], eax
    c.eax = R32(c.edi + 0x8u);  // 0052655F mov eax, [edi+0x08]
    c.ebp = c.esi - 0x1u;  // 00526562 lea ebp, [esi-0x01]
    c.esp = c.esp + 0x10u;  // 00526565 add esp, 0x10
    if (c.ebp >= c.eax) {  // 0052656A jb 0x00526578
        c.ecx = c.esi + 0x3u;  // 0052656C lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 0052656F push ecx
        Push(c, c.esi);  // 00526570 push esi
        c.ecx = c.edi;  // 00526571 mov ecx, edi
        CallAt(c, 0x00015A90, 0x00526578);  // 00526573 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00526578 mov eax, [edi]
    Push(c, 0x1u);  // 0052657A push 0x01
    c.edx = c.esp + 0x34u;  // 0052657C lea edx, [esp+0x34]
    Push(c, c.edx);  // 00526580 push edx
    c.eax = c.eax + c.ebx;  // 00526581 add eax, ebx
    c.eax = R32(c.eax);  // 00526583 mov eax, [eax]
    c.ecx = c.esp + 0x2Cu;  // 00526585 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 00526589 push ecx
    Push(c, c.eax);  // 0052658A push eax
    CallAt(c, R32(0x9226F8u), 0x00526591);  // 0052658B call [0x009226F8]
    c.edi = R32(0x921DBCu);  // 00526591 mov edi, [0x00921DBC]
    c.eax = R32(c.edi + 0x868u);  // 00526597 mov eax, [edi+0x868]
    c.edi = c.edi + 0x860u;  // 0052659D add edi, 0x860
    c.esp = c.esp + 0x10u;  // 005265A3 add esp, 0x10
    if (c.ebp >= c.eax) {  // 005265A8 jb 0x005265B6
        c.edx = c.esi + 0x3u;  // 005265AA lea edx, [esi+0x03]
        Push(c, c.edx);  // 005265AD push edx
        Push(c, c.esi);  // 005265AE push esi
        c.ecx = c.edi;  // 005265AF mov ecx, edi
        CallAt(c, 0x00015A90, 0x005265B6);  // 005265B1 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 005265B6 mov eax, [edi]
    c.eax = c.eax + c.ebx;  // 005265B8 add eax, ebx
    c.eax = R32(c.eax);  // 005265BA mov eax, [eax]
    c.ecx = c.esp + 0x14u;  // 005265BC lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 005265C0 push ecx
    Push(c, c.eax);  // 005265C1 push eax
    CallAt(c, R32(0x922688u), 0x005265C8);  // 005265C2 call [0x00922688]
    c.edx = R32(0x921DBCu);  // 005265C8 mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x868u);  // 005265CE mov eax, [edx+0x868]
    c.esp = c.esp + 0x8u;  // 005265D4 add esp, 0x08
    c.esi = c.esi + 1u;  // 005265D7 inc esi
    c.edx = 0u;  // 005265D8 xor edx, edx
    c.ebx = c.ebx + 0x4u;  // 005265DA add ebx, 0x04
    c.ecx = c.esi - 0x1u;  // 005265DD lea ecx, [esi-0x01]
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 005265E2 setl dl
    c.edi = c.edi | 0xFFFFFFFFu;  // 005265E5 or edi, 0xFFFFFFFF
    c.eax = c.edx;  // 005265E8 mov eax, edx
    if (c.eax != 0) goto loc_00526483;  // 005265EC jnz 0x00526483
    c.ebx = R32(c.esp + 0x64u);  // 005265F2 mov ebx, [esp+0x64]
loc_005265F6:
    Push(c, 0x8014C8u);  // 005265F6 push 0x8014C8
    c.ecx = c.esp + 0x68u;  // 005265FB lea ecx, [esp+0x68]
    CallAt(c, 0x0011EB50, 0x00526604);  // 005265FF call 0x0011EB50
    Push(c, 0x0u);  // 00526604 push 0x00
    Push(c, 0x0u);  // 00526606 push 0x00
    Push(c, 0x0u);  // 00526608 push 0x00
    c.eax = c.esp + 0x70u;  // 0052660A lea eax, [esp+0x70]
    Push(c, 0xD786B4Cu);  // 0052660E push 0xD786B4C
    Push(c, c.eax);  // 00526613 push eax
    W32(c.esp + 0x70u, 0x5u);  // 00526614 mov dword ptr [esp+0x70], 0x05
    CallAt(c, R32(0x9221C4u), 0x00526622);  // 0052661C call [0x009221C4]
    Push(c, c.eax);  // 00526622 push eax
    CallAt(c, R32(0x922564u), 0x00526629);  // 00526623 call [0x00922564]
    c.esp = c.esp + 0x18u;  // 00526629 add esp, 0x18
    c.ecx = c.esp + 0x64u;  // 0052662C lea ecx, [esp+0x64]
    W32(c.esp + 0x5Cu, c.edi);  // 00526630 mov [esp+0x5C], edi
    CallAt(c, 0x0011D640, 0x00526639);  // 00526634 call 0x0011D640
    c.esi = R32(0x921DBCu);  // 00526639 mov esi, [0x00921DBC]
    c.eax = R32(c.esi + 0x9B0u);  // 0052663F mov eax, [esi+0x9B0]
    c.esi = c.esi + 0x9A8u;  // 00526645 add esi, 0x9A8
    if (c.eax <= 0x2u) {  // 0052664E jnbe 0x0052665B
        Push(c, 0x6u);  // 00526650 push 0x06
        Push(c, 0x3u);  // 00526652 push 0x03
        c.ecx = c.esi;  // 00526654 mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x0052665B);  // 00526656 call 0x0045C2E0
    }
    c.eax = R32(c.esi);  // 0052665B mov eax, [esi]
    c.eax = c.eax + 0x8u;  // 0052665D add eax, 0x08
    Push(c, c.eax);  // 00526660 push eax
    CallAt(c, R32(0x922494u), 0x00526667);  // 00526661 call [0x00922494]
    c.esi = c.eax;  // 00526667 mov esi, eax
    Push(c, 0x0u);  // 00526669 push 0x00
    Push(c, c.esi);  // 0052666B push esi
    CallAt(c, R32(0x9224A4u), 0x00526672);  // 0052666C call [0x009224A4]
    Push(c, c.esi);  // 00526672 push esi
    CallAt(c, 0x0011E780, 0x00526678);  // 00526673 call 0x0011E780
    c.ecx = R32(0x921DBCu);  // 00526678 mov ecx, [0x00921DBC]
    Push(c, 0x0u);  // 0052667E push 0x00
    W32(c.ecx + 0x844u, c.esi);  // 00526680 mov [ecx+0x844], esi
    CallAt(c, 0x0011E4F0, 0x0052668B);  // 00526686 call 0x0011E4F0
    c.esp = c.esp + 0x14u;  // 0052668B add esp, 0x14
    Push(c, 0x83AB88u);  // 0052668E push 0x83AB88
    c.ecx = c.esp + 0x68u;  // 00526693 lea ecx, [esp+0x68]
    CallAt(c, 0x0011EB50, 0x0052669C);  // 00526697 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 0052669C xorps xmm0, xmm0
    Push(c, 0x0u);  // 0052669F push 0x00
    c.edx = c.esp + 0x34u;  // 005266A1 lea edx, [esp+0x34]
    Push(c, c.edx);  // 005266A5 push edx
    c.eax = c.esp + 0x6Cu;  // 005266A6 lea eax, [esp+0x6C]
    Push(c, c.eax);  // 005266AA push eax
    W32(c.esp + 0x68u, 0x6u);  // 005266AB mov dword ptr [esp+0x68], 0x06
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 005266B3 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 005266B9 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 005266BF movss [esp+0x44], xmm0
    CallAt(c, R32(0x9222F0u), 0x005266CB);  // 005266C5 call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 005266CB add esp, 0x0C
    c.ecx = c.esp + 0x64u;  // 005266CE lea ecx, [esp+0x64]
    c.esi = c.eax;  // 005266D2 mov esi, eax
    W32(c.esp + 0x5Cu, c.edi);  // 005266D4 mov [esp+0x5C], edi
    CallAt(c, 0x0011D640, 0x005266DD);  // 005266D8 call 0x0011D640
    Push(c, 0xCu);  // 005266DD push 0x0C
    CallAt(c, R32(0x922928u), 0x005266E5);  // 005266DF call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005266E5 add esp, 0x04
    if (c.eax != 0) {  // 005266EA jz 0x005266FE
        W32(c.eax, 0x7F5BA0u);  // 005266EC mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x503600u);  // 005266F2 mov dword ptr [eax+0x04], 0x503600
        W32(c.eax + 0x8u, c.esi);  // 005266F9 mov [eax+0x08], esi
        goto loc_00526700;  // 005266FC jmp 0x00526700
    }
    c.eax = 0u;  // 005266FE xor eax, eax
loc_00526700:
    Push(c, 0x0u);  // 00526700 push 0x00
    Push(c, c.eax);  // 00526702 push eax
    Push(c, c.esi);  // 00526703 push esi
    Push(c, 0x0u);  // 00526704 push 0x00
    Push(c, 0x0u);  // 00526706 push 0x00
    Push(c, 0x0u);  // 00526708 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00526710);  // 0052670A call [0x0092216C]
    Push(c, 0x0u);  // 00526710 push 0x00
    CallAt(c, 0x0011E4F0, 0x00526717);  // 00526712 call 0x0011E4F0
    c.eax = R32(0x921DBCu);  // 00526717 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x1Cu;  // 0052671C add esp, 0x1C
    if (c.eax != 0) {  // 00526721 jz 0x00526728
        c.eax = c.eax + 0x4u;  // 00526723 add eax, 0x04
        goto loc_0052672A;  // 00526726 jmp 0x0052672A
    }
    c.eax = 0u;  // 00526728 xor eax, eax
loc_0052672A:
    c.esi = R32(c.eax);  // 0052672A mov esi, [eax]
    Push(c, 0xCu);  // 0052672C push 0x0C
    CallAt(c, R32(0x922928u), 0x00526734);  // 0052672E call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00526734 add esp, 0x04
    if (c.eax != 0) {  // 00526739 jz 0x0052674D
        W32(c.eax, 0x7F5BA0u);  // 0052673B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x525910u);  // 00526741 mov dword ptr [eax+0x04], 0x525910
        W32(c.eax + 0x8u, c.esi);  // 00526748 mov [eax+0x08], esi
        goto loc_0052674F;  // 0052674B jmp 0x0052674F
    }
    c.eax = 0u;  // 0052674D xor eax, eax
loc_0052674F:
    Push(c, 0x0u);  // 0052674F push 0x00
    Push(c, c.eax);  // 00526751 push eax
    Push(c, c.esi);  // 00526752 push esi
    Push(c, 0x0u);  // 00526753 push 0x00
    Push(c, 0x0u);  // 00526755 push 0x00
    Push(c, 0x0u);  // 00526757 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0052675F);  // 00526759 call [0x0092216C]
    Push(c, 0xCu);  // 0052675F push 0x0C
    CallAt(c, R32(0x922928u), 0x00526767);  // 00526761 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 00526767 add esp, 0x1C
    if (c.eax != 0) {  // 0052676C jz 0x00526780
        W32(c.eax, 0x7F5BA0u);  // 0052676E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4EDD90u);  // 00526774 mov dword ptr [eax+0x04], 0x4EDD90
        W32(c.eax + 0x8u, c.ebx);  // 0052677B mov [eax+0x08], ebx
        goto loc_00526782;  // 0052677E jmp 0x00526782
    }
    c.eax = 0u;  // 00526780 xor eax, eax
loc_00526782:
    Push(c, 0x0u);  // 00526782 push 0x00
    Push(c, c.eax);  // 00526784 push eax
    Push(c, c.ebx);  // 00526785 push ebx
    Push(c, 0x0u);  // 00526786 push 0x00
    Push(c, 0x0u);  // 00526788 push 0x00
    Push(c, 0x0u);  // 0052678A push 0x00
    CallAt(c, R32(0x92216Cu), 0x00526792);  // 0052678C call [0x0092216C]
    c.eax = R32(0x921DBCu);  // 00526792 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x18u;  // 00526797 add esp, 0x18
    if (c.eax != 0) {  // 0052679C jz 0x005267A3
        c.eax = c.eax + 0x4u;  // 0052679E add eax, 0x04
        goto loc_005267A5;  // 005267A1 jmp 0x005267A5
    }
    c.eax = 0u;  // 005267A3 xor eax, eax
loc_005267A5:
    c.esi = R32(c.eax);  // 005267A5 mov esi, [eax]
    Push(c, 0xCu);  // 005267A7 push 0x0C
    CallAt(c, R32(0x922928u), 0x005267AF);  // 005267A9 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005267AF add esp, 0x04
    if (c.eax != 0) {  // 005267B4 jz 0x005267C8
        W32(c.eax, 0x7F5BA0u);  // 005267B6 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4F2240u);  // 005267BC mov dword ptr [eax+0x04], 0x4F2240
        W32(c.eax + 0x8u, c.esi);  // 005267C3 mov [eax+0x08], esi
        goto loc_005267CA;  // 005267C6 jmp 0x005267CA
    }
    c.eax = 0u;  // 005267C8 xor eax, eax
loc_005267CA:
    Push(c, 0x0u);  // 005267CA push 0x00
    Push(c, c.eax);  // 005267CC push eax
    Push(c, c.esi);  // 005267CD push esi
    Push(c, 0x0u);  // 005267CE push 0x00
    Push(c, 0x0u);  // 005267D0 push 0x00
    Push(c, 0x0u);  // 005267D2 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005267DA);  // 005267D4 call [0x0092216C]
    c.eax = R32(0x921DBCu);  // 005267DA mov eax, [0x00921DBC]
    c.esp = c.esp + 0x18u;  // 005267DF add esp, 0x18
    if (c.eax != 0) {  // 005267E4 jz 0x005267EB
        c.eax = c.eax + 0x4u;  // 005267E6 add eax, 0x04
        goto loc_005267ED;  // 005267E9 jmp 0x005267ED
    }
    c.eax = 0u;  // 005267EB xor eax, eax
loc_005267ED:
    c.esi = R32(c.eax);  // 005267ED mov esi, [eax]
    Push(c, 0xCu);  // 005267EF push 0x0C
    CallAt(c, R32(0x922928u), 0x005267F7);  // 005267F1 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005267F7 add esp, 0x04
    if (c.eax != 0) {  // 005267FC jz 0x00526810
        W32(c.eax, 0x7F5BA0u);  // 005267FE mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5044D0u);  // 00526804 mov dword ptr [eax+0x04], 0x5044D0
        W32(c.eax + 0x8u, c.esi);  // 0052680B mov [eax+0x08], esi
        goto loc_00526812;  // 0052680E jmp 0x00526812
    }
    c.eax = 0u;  // 00526810 xor eax, eax
loc_00526812:
    Push(c, 0x0u);  // 00526812 push 0x00
    Push(c, c.eax);  // 00526814 push eax
    Push(c, c.esi);  // 00526815 push esi
    Push(c, 0x0u);  // 00526816 push 0x00
    Push(c, 0x0u);  // 00526818 push 0x00
    Push(c, 0x0u);  // 0052681A push 0x00
    CallAt(c, R32(0x92216Cu), 0x00526822);  // 0052681C call [0x0092216C]
    c.ecx = R32(c.esp + 0x6Cu);  // 00526822 mov ecx, [esp+0x6C]
    c.esp = c.esp + 0x18u;  // 00526826 add esp, 0x18
    c.edi = Pop(c);  // 00526829 pop edi
    c.esi = Pop(c);  // 0052682A pop esi
    c.ebp = Pop(c);  // 0052682B pop ebp
    W32(c.fs_base, c.ecx);  // 0052682C mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00526833 pop ebx
    c.esp = c.esp + 0x50u;  // 00526834 add esp, 0x50
    return Ret(c);  // 00526837 ret
}

// BroLvl_kasserine_pass_SpringfieldPickup_WaitTillLoop_5291F0 (005291F0): the texts nophysics, tag_passenger, the_springfield, e6_sniper_kill_player, e7andbeyond_mission_fail; calls ScriptString_FromText, ScriptString_Release, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, Scr_WaitTill, ScrField_hasweapon, BroScr_PutGunInHand, BroLvl_kasserine_pass_SniperFire, BroScr_TriggerOn, Scr_GetArgStrings, DynArray_Resize, BroLvl_kasserine_pass_SaveEvent5Panzers, BroLvl_kasserine_pass_JeepSniped, Scr_Free; the script interface's 0x92250C, 0x92273C, 0x9221A0, 0x9224C8, 0x922A44, 0x9221EC, 0x922620, 0x92261C, 0x9224C0, 0x922A40, 0x922B20, 0x922334, 0x922BA0, 0x9221C4, 0x922564, 0x9221A4, 0x922928, 0x92216C, 0x922820; a loop; an SEH frame
void BroLvl_kasserine_pass_SpringfieldPickup_WaitTillLoop_5291F0(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 005291F0 push 0xFFFFFFFF
    Push(c, 0x348FC7u);  // 005291F2 push 0x348FC7
    c.eax = R32(c.fs_base);  // 005291F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005291FD push eax
    W32(c.fs_base, c.esp);  // 005291FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x3Cu;  // 00529205 sub esp, 0x3C
    Push(c, c.ebx);  // 00529208 push ebx
    Push(c, c.ebp);  // 00529209 push ebp
    Push(c, c.esi);  // 0052920A push esi
    c.esi = R32(c.esp + 0x58u);  // 0052920B mov esi, [esp+0x58]
    Push(c, c.edi);  // 0052920F push edi
    Push(c, c.esi);  // 00529210 push esi
    CallAt(c, R32(0x92250Cu), 0x00529217);  // 00529211 call [0x0092250C]
    c.esp = c.esp + 0x4u;  // 00529217 add esp, 0x04
    Push(c, 0x83A928u);  // 0052921A push 0x83A928
    c.ecx = c.esp + 0x60u;  // 0052921F lea ecx, [esp+0x60]
    CallAt(c, 0x0011EB50, 0x00529228);  // 00529223 call 0x0011EB50
    c.eax = c.esp + 0x5Cu;  // 00529228 lea eax, [esp+0x5C]
    Push(c, c.eax);  // 0052922C push eax
    Push(c, c.esi);  // 0052922D push esi
    W32(c.esp + 0x5Cu, 0x0u);  // 0052922E mov dword ptr [esp+0x5C], 0x00
    CallAt(c, R32(0x92273Cu), 0x0052923C);  // 00529236 call [0x0092273C]
    c.esp = c.esp + 0x8u;  // 0052923C add esp, 0x08
    c.ecx = c.esp + 0x5Cu;  // 0052923F lea ecx, [esp+0x5C]
    W32(c.esp + 0x54u, 0xFFFFFFFFu);  // 00529243 mov dword ptr [esp+0x54], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00529250);  // 0052924B call 0x0011D640
    c.ebp = R32(0x8C851Cu);  // 00529250 mov ebp, [0x008C851C]
    c.ebx = R32(0x8C8534u);  // 00529256 mov ebx, [0x008C8534]
    Push(c, c.esi);  // 0052925C push esi
    CallAt(c, 0x0011DB20, 0x00529262);  // 0052925D call 0x0011DB20
    c.edi = c.eax;  // 00529262 mov edi, eax
    c.esp = c.esp + 0x4u;  // 00529264 add esp, 0x04
    if (c.edi == 0) {  // 00529269 jnz 0x00529270
        c.edi = 0x922E94u;  // 0052926B mov edi, 0x922E94
    }
    Push(c, 0x991CE6DCu);  // 00529270 push 0x991CE6DC
    c.ecx = c.edi;  // 00529275 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0052927C);  // 00529277 call 0x0011DB70
    if (c.eax == 0) {  // 0052927E jnz 0x00529292
        c.eax = R32(0x922EC0u);  // 00529280 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00529285 push eax
        Push(c, 0x991CE6DCu);  // 00529286 push 0x991CE6DC
        c.ecx = c.edi;  // 0052928B mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00529292);  // 0052928D call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 00529292 mov eax, [eax]
    Push(c, c.eax);  // 00529294 push eax
    CallAt(c, R32(0x9221A0u), 0x0052929B);  // 00529295 call [0x009221A0]
    Push(c, c.esi);  // 0052929B push esi
    CallAt(c, R32(0x9224C8u), 0x005292A2);  // 0052929C call [0x009224C8]
    Push(c, c.esi);  // 005292A2 push esi
    CallAt(c, R32(0x922A44u), 0x005292A9);  // 005292A3 call [0x00922A44]
    c.ecx = R32(c.esp + 0x70u);  // 005292A9 mov ecx, [esp+0x70]
    Push(c, c.ecx);  // 005292AD push ecx
    CallAt(c, R32(0x9221ECu), 0x005292B4);  // 005292AE call [0x009221EC]
    c.edx = R32(c.esp + 0x78u);  // 005292B4 mov edx, [esp+0x78]
    Push(c, c.edx);  // 005292B8 push edx
    CallAt(c, R32(0x9221ECu), 0x005292BF);  // 005292B9 call [0x009221EC]
    c.esp = c.esp + 0x14u;  // 005292BF add esp, 0x14
    Push(c, 0x7F5C18u);  // 005292C2 push 0x7F5C18
    c.ecx = c.esp + 0x68u;  // 005292C7 lea ecx, [esp+0x68]
    CallAt(c, 0x0011EB50, 0x005292D0);  // 005292CB call 0x0011EB50
    Push(c, 0x7F5C18u);  // 005292D0 push 0x7F5C18
    c.ecx = c.esp + 0x60u;  // 005292D5 lea ecx, [esp+0x60]
    W32(c.esp + 0x58u, 0x1u);  // 005292D9 mov dword ptr [esp+0x58], 0x01
    CallAt(c, 0x0011EB50, 0x005292E6);  // 005292E1 call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 005292E6 movss xmm0, dword ptr [0x00922EB8]
    c.edi = R32(c.esp + 0x60u);  // 005292EE mov edi, [esp+0x60]
    c.eax = c.esp + 0x64u;  // 005292F2 lea eax, [esp+0x64]
    Push(c, c.eax);  // 005292F6 push eax
    c.ecx = c.esp + 0x20u;  // 005292F7 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 005292FB push ecx
    Push(c, c.edi);  // 005292FC push edi
    W8(c.esp + 0x60u, uint8_t(0x2u));  // 005292FD mov byte ptr [esp+0x60], 0x02
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00529302 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00529308 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0052930E movss [esp+0x30], xmm0
    CallAt(c, R32(0x922620u), 0x0052931A);  // 00529314 call [0x00922620]
    c.edx = R32(c.esp + 0x28u);  // 0052931A mov edx, [esp+0x28]
    c.eax = R32(c.esp + 0x2Cu);  // 0052931E mov eax, [esp+0x2C]
    LoadSS(c, 0, R32(0x922EB8u));  // 00529322 movss xmm0, dword ptr [0x00922EB8]
    c.ecx = R32(c.esp + 0x30u);  // 0052932A mov ecx, [esp+0x30]
    W32(c.esp + 0x40u, c.edx);  // 0052932E mov [esp+0x40], edx
    c.edx = c.esp + 0x68u;  // 00529332 lea edx, [esp+0x68]
    W32(c.esp + 0x44u, c.eax);  // 00529336 mov [esp+0x44], eax
    Push(c, c.edx);  // 0052933A push edx
    c.eax = c.esp + 0x38u;  // 0052933B lea eax, [esp+0x38]
    Push(c, c.eax);  // 0052933F push eax
    Push(c, c.edi);  // 00529340 push edi
    W32(c.esp + 0x54u, c.ecx);  // 00529341 mov [esp+0x54], ecx
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00529345 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0052934B movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00529351 movss [esp+0x48], xmm0
    CallAt(c, R32(0x92261Cu), 0x0052935D);  // 00529357 call [0x0092261C]
    c.ecx = R32(c.esp + 0x40u);  // 0052935D mov ecx, [esp+0x40]
    c.edx = R32(c.esp + 0x44u);  // 00529361 mov edx, [esp+0x44]
    c.eax = R32(c.esp + 0x48u);  // 00529365 mov eax, [esp+0x48]
    Push(c, c.ebp);  // 00529369 push ebp
    W32(c.esp + 0x5Cu, c.ecx);  // 0052936A mov [esp+0x5C], ecx
    c.ecx = c.esp + 0x50u;  // 0052936E lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 00529372 push ecx
    W32(c.esp + 0x64u, c.edx);  // 00529373 mov [esp+0x64], edx
    c.edx = c.esp + 0x60u;  // 00529377 lea edx, [esp+0x60]
    Push(c, c.edx);  // 0052937B push edx
    Push(c, 0x54E3B2B6u);  // 0052937C push 0x54E3B2B6
    Push(c, c.esi);  // 00529381 push esi
    W32(c.esp + 0x74u, c.eax);  // 00529382 mov [esp+0x74], eax
    CallAt(c, R32(0x9224C0u), 0x0052938C);  // 00529386 call [0x009224C0]
    c.esp = c.esp + 0x2Cu;  // 0052938C add esp, 0x2C
    c.ecx = c.esp + 0x5Cu;  // 0052938F lea ecx, [esp+0x5C]
    W8(c.esp + 0x54u, uint8_t(0x1u));  // 00529393 mov byte ptr [esp+0x54], 0x01
    CallAt(c, 0x0011D640, 0x0052939D);  // 00529398 call 0x0011D640
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 0052939D or ebp, 0xFFFFFFFF
    c.ecx = c.esp + 0x64u;  // 005293A0 lea ecx, [esp+0x64]
    W32(c.esp + 0x54u, c.ebp);  // 005293A4 mov [esp+0x54], ebp
    CallAt(c, 0x0011D640, 0x005293AD);  // 005293A8 call 0x0011D640
    c.eax = 0x54E3B2B6u;  // 005293AD mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 005293B2 push eax
    Push(c, c.ecx);  // 005293B3 push ecx
    c.eax = c.esp;  // 005293B4 mov eax, esp
    W32(c.esp + 0x64u, c.esp);  // 005293B6 mov [esp+0x64], esp
    W32(c.eax, c.esi);  // 005293BA mov [eax], esi
    CallAt(c, 0x0011E570, 0x005293C1);  // 005293BC call 0x0011E570
    c.esp = c.esp + 0x4u;  // 005293C1 add esp, 0x04
    c.eax = c.esp;  // 005293C4 mov eax, esp
    W32(c.esp + 0x60u, c.esp);  // 005293C6 mov [esp+0x60], esp
    W32(c.eax, c.esi);  // 005293CA mov [eax], esi
    CallAt(c, 0x001951F0, 0x005293D1);  // 005293CC call 0x001951F0
    W32(c.eax, 0x1u);  // 005293D1 mov dword ptr [eax], 0x01
    c.esp = c.esp + 0x4u;  // 005293D7 add esp, 0x04
    c.eax = 0x7151174u;  // 005293DA mov eax, 0x7151174
    Push(c, c.eax);  // 005293DF push eax
    Push(c, c.ecx);  // 005293E0 push ecx
    c.eax = c.esp;  // 005293E1 mov eax, esp
    W32(c.esp + 0x64u, c.esp);  // 005293E3 mov [esp+0x64], esp
    W32(c.eax, c.esi);  // 005293E7 mov [eax], esi
    CallAt(c, 0x001AD3F0, 0x005293EE);  // 005293E9 call 0x001AD3F0
    c.esp = c.esp + 0x8u;  // 005293EE add esp, 0x08
    Push(c, 0x7F5C18u);  // 005293F1 push 0x7F5C18
    c.ecx = c.esp + 0x68u;  // 005293F6 lea ecx, [esp+0x68]
    CallAt(c, 0x0011EB50, 0x005293FF);  // 005293FA call 0x0011EB50
    Push(c, 0x7F5C18u);  // 005293FF push 0x7F5C18
    c.ecx = c.esp + 0x60u;  // 00529404 lea ecx, [esp+0x60]
    W32(c.esp + 0x58u, 0x3u);  // 00529408 mov dword ptr [esp+0x58], 0x03
    CallAt(c, 0x0011EB50, 0x00529415);  // 00529410 call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 00529415 movss xmm0, dword ptr [0x00922EB8]
    c.eax = c.esp + 0x64u;  // 0052941D lea eax, [esp+0x64]
    Push(c, c.eax);  // 00529421 push eax
    c.ecx = c.esp + 0x2Cu;  // 00529422 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 00529426 push ecx
    Push(c, c.edi);  // 00529427 push edi
    W8(c.esp + 0x60u, uint8_t(0x4u));  // 00529428 mov byte ptr [esp+0x60], 0x04
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0052942D movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00529433 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00529439 movss [esp+0x3C], xmm0
    CallAt(c, R32(0x922620u), 0x00529445);  // 0052943F call [0x00922620]
    c.edx = R32(c.esp + 0x34u);  // 00529445 mov edx, [esp+0x34]
    c.eax = R32(c.esp + 0x38u);  // 00529449 mov eax, [esp+0x38]
    LoadSS(c, 0, R32(0x922EB8u));  // 0052944D movss xmm0, dword ptr [0x00922EB8]
    c.ecx = R32(c.esp + 0x3Cu);  // 00529455 mov ecx, [esp+0x3C]
    W32(c.esp + 0x4Cu, c.edx);  // 00529459 mov [esp+0x4C], edx
    c.edx = c.esp + 0x68u;  // 0052945D lea edx, [esp+0x68]
    W32(c.esp + 0x50u, c.eax);  // 00529461 mov [esp+0x50], eax
    Push(c, c.edx);  // 00529465 push edx
    c.eax = c.esp + 0x2Cu;  // 00529466 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 0052946A push eax
    Push(c, c.edi);  // 0052946B push edi
    W32(c.esp + 0x60u, c.ecx);  // 0052946C mov [esp+0x60], ecx
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00529470 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00529476 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0052947C movss [esp+0x3C], xmm0
    CallAt(c, R32(0x92261Cu), 0x00529488);  // 00529482 call [0x0092261C]
    c.ecx = R32(c.esp + 0x34u);  // 00529488 mov ecx, [esp+0x34]
    c.edx = R32(c.esp + 0x38u);  // 0052948C mov edx, [esp+0x38]
    c.eax = R32(c.esp + 0x3Cu);  // 00529490 mov eax, [esp+0x3C]
    Push(c, c.ebx);  // 00529494 push ebx
    W32(c.esp + 0x50u, c.ecx);  // 00529495 mov [esp+0x50], ecx
    c.ecx = c.esp + 0x5Cu;  // 00529499 lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 0052949D push ecx
    W32(c.esp + 0x58u, c.edx);  // 0052949E mov [esp+0x58], edx
    c.edx = c.esp + 0x54u;  // 005294A2 lea edx, [esp+0x54]
    Push(c, c.edx);  // 005294A6 push edx
    Push(c, 0x54E3B2B6u);  // 005294A7 push 0x54E3B2B6
    Push(c, c.esi);  // 005294AC push esi
    W32(c.esp + 0x68u, c.eax);  // 005294AD mov [esp+0x68], eax
    CallAt(c, R32(0x9224C0u), 0x005294B7);  // 005294B1 call [0x009224C0]
    c.esp = c.esp + 0x2Cu;  // 005294B7 add esp, 0x2C
    c.ecx = c.esp + 0x5Cu;  // 005294BA lea ecx, [esp+0x5C]
    W8(c.esp + 0x54u, uint8_t(0x3u));  // 005294BE mov byte ptr [esp+0x54], 0x03
    CallAt(c, 0x0011D640, 0x005294C8);  // 005294C3 call 0x0011D640
    c.ecx = c.esp + 0x64u;  // 005294C8 lea ecx, [esp+0x64]
    W32(c.esp + 0x54u, c.ebp);  // 005294CC mov [esp+0x54], ebp
    CallAt(c, 0x0011D640, 0x005294D5);  // 005294D0 call 0x0011D640
    Push(c, c.ecx);  // 005294D5 push ecx
    c.eax = c.esp;  // 005294D6 mov eax, esp
    W32(c.esp + 0x60u, c.esp);  // 005294D8 mov [esp+0x60], esp
    W32(c.eax, c.esi);  // 005294DC mov [eax], esi
    CallAt(c, 0x005037E0, 0x005294E3);  // 005294DE call 0x005037E0
    Push(c, c.esi);  // 005294E3 push esi
    CallAt(c, R32(0x922A40u), 0x005294EA);  // 005294E4 call [0x00922A40]
    Push(c, c.esi);  // 005294EA push esi
    c.eax = c.esp + 0x40u;  // 005294EB lea eax, [esp+0x40]
    Push(c, c.eax);  // 005294EF push eax
    CallAt(c, R32(0x922B20u), 0x005294F6);  // 005294F0 call [0x00922B20]
    c.ecx = R32(c.eax);  // 005294F6 mov ecx, [eax]
    W32(c.esp + 0x50u, c.ecx);  // 005294F8 mov [esp+0x50], ecx
    c.edx = R32(c.eax + 0x4u);  // 005294FC mov edx, [eax+0x04]
    c.ecx = c.esp + 0x50u;  // 005294FF lea ecx, [esp+0x50]
    W32(c.esp + 0x54u, c.edx);  // 00529503 mov [esp+0x54], edx
    c.eax = R32(c.eax + 0x8u);  // 00529507 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 0052950A push ecx
    Push(c, 0x1FBF77CEu);  // 0052950B push 0x1FBF77CE
    W32(c.esp + 0x60u, c.eax);  // 00529510 mov [esp+0x60], eax
    CallAt(c, R32(0x922334u), 0x0052951A);  // 00529514 call [0x00922334]
    c.edx = c.esp + 0x4Cu;  // 0052951A lea edx, [esp+0x4C]
    Push(c, c.esi);  // 0052951E push esi
    Push(c, c.edx);  // 0052951F push edx
    CallAt(c, R32(0x922BA0u), 0x00529526);  // 00529520 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 00529526 mov ecx, [eax]
    W32(c.esp + 0x60u, c.ecx);  // 00529528 mov [esp+0x60], ecx
    c.edx = R32(c.eax + 0x4u);  // 0052952C mov edx, [eax+0x04]
    c.ecx = c.esp + 0x60u;  // 0052952F lea ecx, [esp+0x60]
    W32(c.esp + 0x64u, c.edx);  // 00529533 mov [esp+0x64], edx
    c.eax = R32(c.eax + 0x8u);  // 00529537 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 0052953A push ecx
    Push(c, 0x2785A53u);  // 0052953B push 0x2785A53
    W32(c.esp + 0x70u, c.eax);  // 00529540 mov [esp+0x70], eax
    CallAt(c, R32(0x922334u), 0x0052954A);  // 00529544 call [0x00922334]
    c.esp = c.esp + 0x28u;  // 0052954A add esp, 0x28
    Push(c, 0x8014C8u);  // 0052954D push 0x8014C8
    c.ecx = c.esp + 0x60u;  // 00529552 lea ecx, [esp+0x60]
    CallAt(c, 0x0011EB50, 0x0052955B);  // 00529556 call 0x0011EB50
    c.ebx = 0u;  // 0052955B xor ebx, ebx
    Push(c, c.ebx);  // 0052955D push ebx
    Push(c, c.ebx);  // 0052955E push ebx
    Push(c, c.ebx);  // 0052955F push ebx
    c.edx = c.esp + 0x68u;  // 00529560 lea edx, [esp+0x68]
    Push(c, 0xD786B4Cu);  // 00529564 push 0xD786B4C
    Push(c, c.edx);  // 00529569 push edx
    W32(c.esp + 0x68u, 0x5u);  // 0052956A mov dword ptr [esp+0x68], 0x05
    CallAt(c, R32(0x9221C4u), 0x00529578);  // 00529572 call [0x009221C4]
    Push(c, c.eax);  // 00529578 push eax
    CallAt(c, R32(0x922564u), 0x0052957F);  // 00529579 call [0x00922564]
    c.esp = c.esp + 0x18u;  // 0052957F add esp, 0x18
    c.ecx = c.esp + 0x5Cu;  // 00529582 lea ecx, [esp+0x5C]
    W32(c.esp + 0x54u, c.ebp);  // 00529586 mov [esp+0x54], ebp
    CallAt(c, 0x0011D640, 0x0052958F);  // 0052958A call 0x0011D640
    c.eax = R32(0x921DBCu);  // 0052958F mov eax, [0x00921DBC]
    if (c.eax != c.ebx) {  // 00529596 jz 0x0052959D
        c.eax = c.eax + 0x4u;  // 00529598 add eax, 0x04
        goto loc_0052959F;  // 0052959B jmp 0x0052959F
    }
    c.eax = 0u;  // 0052959D xor eax, eax
loc_0052959F:
    c.eax = R32(c.eax);  // 0052959F mov eax, [eax]
    Push(c, 0xBBC5A2Bu);  // 005295A1 push 0xBBC5A2B
    Push(c, c.eax);  // 005295A6 push eax
    CallAt(c, R32(0x9221A4u), 0x005295AD);  // 005295A7 call [0x009221A4]
    c.eax = R32(0x921DBCu);  // 005295AD mov eax, [0x00921DBC]
    c.esp = c.esp + 0x8u;  // 005295B2 add esp, 0x08
    if (c.eax != c.ebx) {  // 005295B7 jz 0x005295BE
        c.eax = c.eax + 0x4u;  // 005295B9 add eax, 0x04
        goto loc_005295C0;  // 005295BC jmp 0x005295C0
    }
    c.eax = 0u;  // 005295BE xor eax, eax
loc_005295C0:
    c.edi = R32(c.eax);  // 005295C0 mov edi, [eax]
    Push(c, 0xCu);  // 005295C2 push 0x0C
    CallAt(c, R32(0x922928u), 0x005295CA);  // 005295C4 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005295CA add esp, 0x04
    if (c.eax != c.ebx) {  // 005295CF jz 0x005295E3
        W32(c.eax, 0x7F5BA0u);  // 005295D1 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x528E40u);  // 005295D7 mov dword ptr [eax+0x04], 0x528E40
        W32(c.eax + 0x8u, c.edi);  // 005295DE mov [eax+0x08], edi
        goto loc_005295E5;  // 005295E1 jmp 0x005295E5
    }
    c.eax = 0u;  // 005295E3 xor eax, eax
loc_005295E5:
    Push(c, c.ebx);  // 005295E5 push ebx
    Push(c, c.eax);  // 005295E6 push eax
    Push(c, c.edi);  // 005295E7 push edi
    Push(c, c.ebx);  // 005295E8 push ebx
    Push(c, c.ebx);  // 005295E9 push ebx
    Push(c, c.ebx);  // 005295EA push ebx
    CallAt(c, R32(0x92216Cu), 0x005295F1);  // 005295EB call [0x0092216C]
    c.eax = R32(0x921DBCu);  // 005295F1 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x18u;  // 005295F6 add esp, 0x18
    if (c.eax != c.ebx) {  // 005295FB jz 0x00529602
        c.eax = c.eax + 0x4u;  // 005295FD add eax, 0x04
        goto loc_00529604;  // 00529600 jmp 0x00529604
    }
    c.eax = 0u;  // 00529602 xor eax, eax
loc_00529604:
    LoadSS(c, 0, R32(0x83EC24u));  // 00529604 movss xmm0, dword ptr [0x0083EC24]
    c.edi = R32(c.eax);  // 0052960C mov edi, [eax]
    Push(c, 0x10u);  // 0052960E push 0x10
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 00529610 movss [esp+0x60], xmm0
    CallAt(c, R32(0x922928u), 0x0052961C);  // 00529616 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0052961C add esp, 0x04
    if (c.eax != c.ebx) {  // 00529621 jz 0x0052963C
        c.ecx = R32(c.esp + 0x5Cu);  // 00529623 mov ecx, [esp+0x5C]
        W32(c.eax, 0x7F4A70u);  // 00529627 mov dword ptr [eax], 0x7F4A70
        W32(c.eax + 0x4u, 0x4F41C0u);  // 0052962D mov dword ptr [eax+0x04], 0x4F41C0
        W32(c.eax + 0x8u, c.edi);  // 00529634 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.ecx);  // 00529637 mov [eax+0x0C], ecx
        goto loc_0052963E;  // 0052963A jmp 0x0052963E
    }
    c.eax = 0u;  // 0052963C xor eax, eax
loc_0052963E:
    Push(c, c.ebx);  // 0052963E push ebx
    Push(c, c.eax);  // 0052963F push eax
    Push(c, c.edi);  // 00529640 push edi
    Push(c, c.ebx);  // 00529641 push ebx
    Push(c, c.ebx);  // 00529642 push ebx
    Push(c, c.ebx);  // 00529643 push ebx
    CallAt(c, R32(0x92216Cu), 0x0052964A);  // 00529644 call [0x0092216C]
    c.ecx = R32(0x921DBCu);  // 0052964A mov ecx, [0x00921DBC]
    c.esp = c.esp + 0x18u;  // 00529650 add esp, 0x18
    if (c.ecx != c.ebx) {  // 00529655 jz 0x0052965C
        c.ecx = c.ecx + 0x4u;  // 00529657 add ecx, 0x04
        goto loc_0052965E;  // 0052965A jmp 0x0052965E
    }
    c.ecx = 0u;  // 0052965C xor ecx, ecx
loc_0052965E:
    c.edx = R32(c.ecx);  // 0052965E mov edx, [ecx]
    c.eax = 0x88C7E941u;  // 00529660 mov eax, 0x88C7E941
    Push(c, c.eax);  // 00529665 push eax
    Push(c, c.ecx);  // 00529666 push ecx
    c.eax = c.esp;  // 00529667 mov eax, esp
    W32(c.esp + 0x64u, c.esp);  // 00529669 mov [esp+0x64], esp
    W32(c.eax, c.edx);  // 0052966D mov [eax], edx
    CallAt(c, 0x0011E570, 0x00529674);  // 0052966F call 0x0011E570
    c.eax = R32(0x921DD0u);  // 00529674 mov eax, [0x00921DD0]
    Push(c, 0x1u);  // 00529679 push 0x01
    Push(c, c.eax);  // 0052967B push eax
    CallAt(c, R32(0x922820u), 0x00529682);  // 0052967C call [0x00922820]
    c.esp = c.esp + 0x10u;  // 00529682 add esp, 0x10
    Push(c, 0x800E80u);  // 00529685 push 0x800E80
    c.ecx = c.esp + 0x60u;  // 0052968A lea ecx, [esp+0x60]
    CallAt(c, 0x0011EB50, 0x00529693);  // 0052968E call 0x0011EB50
    Push(c, c.ebx);  // 00529693 push ebx
    Push(c, c.ebx);  // 00529694 push ebx
    Push(c, c.ebx);  // 00529695 push ebx
    c.ecx = c.esp + 0x68u;  // 00529696 lea ecx, [esp+0x68]
    Push(c, 0xD786B4Cu);  // 0052969A push 0xD786B4C
    Push(c, c.ecx);  // 0052969F push ecx
    W32(c.esp + 0x68u, 0x6u);  // 005296A0 mov dword ptr [esp+0x68], 0x06
    CallAt(c, R32(0x9221C4u), 0x005296AE);  // 005296A8 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005296AE add esp, 0x14
    c.ecx = c.esp + 0x5Cu;  // 005296B1 lea ecx, [esp+0x5C]
    c.edi = c.eax;  // 005296B5 mov edi, eax
    W32(c.esp + 0x54u, c.ebp);  // 005296B7 mov [esp+0x54], ebp
    CallAt(c, 0x0011D640, 0x005296C0);  // 005296BB call 0x0011D640
    Push(c, c.ecx);  // 005296C0 push ecx
    c.eax = c.esp;  // 005296C1 mov eax, esp
    W32(c.esp + 0x60u, c.esp);  // 005296C3 mov [esp+0x60], esp
    W32(c.eax, c.edi);  // 005296C7 mov [eax], edi
    CallAt(c, 0x0019B940, 0x005296CE);  // 005296C9 call 0x0019B940
    c.esp = c.esp + 0x4u;  // 005296CE add esp, 0x04
    W32(c.esp + 0x10u, c.ebx);  // 005296D1 mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 005296D5 mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.ebx);  // 005296D9 mov [esp+0x18], ebx
    c.ebx = 0x7u;  // 005296DD mov ebx, 0x07
    Push(c, 0x800E64u);  // 005296E2 push 0x800E64
    c.ecx = c.esp + 0x6Cu;  // 005296E7 lea ecx, [esp+0x6C]
    W32(c.esp + 0x58u, c.ebx);  // 005296EB mov [esp+0x58], ebx
    CallAt(c, 0x0011EB50, 0x005296F4);  // 005296EF call 0x0011EB50
    Push(c, 0x0u);  // 005296F4 push 0x00
    c.edx = c.esp + 0x14u;  // 005296F6 lea edx, [esp+0x14]
    Push(c, c.edx);  // 005296FA push edx
    c.eax = 0xD786B4Cu;  // 005296FB mov eax, 0xD786B4C
    Push(c, c.eax);  // 00529700 push eax
    c.eax = c.esp + 0x74u;  // 00529701 lea eax, [esp+0x74]
    Push(c, c.eax);  // 00529705 push eax
    W8(c.esp + 0x64u, uint8_t(0x8u));  // 00529706 mov byte ptr [esp+0x64], 0x08
    CallAt(c, 0x0011F5D0, 0x00529710);  // 0052970B call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00529710 add esp, 0x10
    c.ecx = c.esp + 0x68u;  // 00529713 lea ecx, [esp+0x68]
    W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 00529717 mov byte ptr [esp+0x54], bl
    CallAt(c, 0x0011D640, 0x00529720);  // 0052971B call 0x0011D640
    c.eax = R32(c.esp + 0x18u);  // 00529720 mov eax, [esp+0x18]
    c.ecx = 0u;  // 00529724 xor ecx, ecx
    c.edi = 0u;  // 00529726 xor edi, edi
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 0052972A setnle cl
    if (c.ecx == 0) goto loc_00529779;  // 0052972F jz 0x00529779
loc_00529731:
    if (c.edi < c.eax) {  // 00529733 jnb 0x0052973E
        c.ecx = R32(c.esp + 0x10u);  // 00529735 mov ecx, [esp+0x10]
        c.eax = c.ecx + c.edi * 4;  // 00529739 lea eax, [ecx+edi*4]
        goto loc_00529756;  // 0052973C jmp 0x00529756
    }
    c.eax = c.edi + 0x1u;  // 0052973E lea eax, [edi+0x01]
    c.edx = c.eax + 0x3u;  // 00529741 lea edx, [eax+0x03]
    Push(c, c.edx);  // 00529744 push edx
    Push(c, c.eax);  // 00529745 push eax
    c.ecx = c.esp + 0x18u;  // 00529746 lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x0052974F);  // 0052974A call 0x00015A90
    c.eax = R32(c.esp + 0x10u);  // 0052974F mov eax, [esp+0x10]
    c.eax = c.eax + c.edi * 4;  // 00529753 lea eax, [eax+edi*4]
loc_00529756:
    c.edx = R32(c.eax);  // 00529756 mov edx, [eax]
    Push(c, c.ecx);  // 00529758 push ecx
    c.ecx = c.esp;  // 00529759 mov ecx, esp
    W32(c.esp + 0x60u, c.esp);  // 0052975B mov [esp+0x60], esp
    W32(c.ecx, c.edx);  // 0052975F mov [ecx], edx
    CallAt(c, 0x0019B940, 0x00529766);  // 00529761 call 0x0019B940
    c.eax = R32(c.esp + 0x1Cu);  // 00529766 mov eax, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 0052976A add esp, 0x04
    c.edi = c.edi + 1u;  // 0052976D inc edi
    c.ecx = 0u;  // 0052976E xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.edi) < int32_t(c.eax)) ? 1u : 0u);  // 00529772 setl cl
    if (c.ecx != 0) goto loc_00529731;  // 00529777 jnz 0x00529731
loc_00529779:
    CallAt(c, 0x005039E0, 0x0052977E);  // 00529779 call 0x005039E0
    c.ecx = R32(0x921DBCu);  // 0052977E mov ecx, [0x00921DBC]
    if (c.ecx != 0) {  // 00529786 jz 0x0052978D
        c.ecx = c.ecx + 0x4u;  // 00529788 add ecx, 0x04
        goto loc_0052978F;  // 0052978B jmp 0x0052978F
    }
    c.ecx = 0u;  // 0052978D xor ecx, ecx
loc_0052978F:
    Push(c, c.ecx);  // 0052978F push ecx
    c.eax = c.esp;  // 00529790 mov eax, esp
    W32(c.esp + 0x60u, c.esp);  // 00529792 mov [esp+0x60], esp
    Push(c, c.ecx);  // 00529796 push ecx
    W32(c.eax, c.esi);  // 00529797 mov [eax], esi
    c.ecx = R32(c.ecx);  // 00529799 mov ecx, [ecx]
    c.eax = c.esp;  // 0052979B mov eax, esp
    W32(c.esp + 0x64u, c.esp);  // 0052979D mov [esp+0x64], esp
    W32(c.eax, c.ecx);  // 005297A1 mov [eax], ecx
    CallAt(c, 0x004F6620, 0x005297A8);  // 005297A3 call 0x004F6620
    c.eax = R32(c.esp + 0x18u);  // 005297A8 mov eax, [esp+0x18]
    c.esp = c.esp + 0x8u;  // 005297AC add esp, 0x08
    ua = c.eax;
    W32(c.esp + 0x54u, c.ebp);  // 005297B1 mov [esp+0x54], ebp
    if (ua != 0) {  // 005297B5 jz 0x005297C0
        Push(c, c.eax);  // 005297B7 push eax
        CallAt(c, 0x002F5E10, 0x005297BD);  // 005297B8 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005297BD add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x4Cu);  // 005297C0 mov ecx, [esp+0x4C]
    c.edi = Pop(c);  // 005297C4 pop edi
    c.esi = Pop(c);  // 005297C5 pop esi
    c.ebp = Pop(c);  // 005297C6 pop ebp
    W32(c.fs_base, c.ecx);  // 005297C7 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005297CE pop ebx
    c.esp = c.esp + 0x48u;  // 005297CF add esp, 0x48
    return Ret(c);  // 005297D2 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(004FCAD0) { decomp::BroLvl_kasserine_pass_SpawnEvent5Panzers_RunOnLoop_4FCAD0(ctx); }
DECOMP_FUNC(004FE710) { decomp::BroLvl_kasserine_pass_Event1To3Defenders_WaitNotifyLoop_4FE710(ctx); }
DECOMP_FUNC(00505A80) { decomp::BroLvl_kasserine_pass_Event9PanzerIV_WaitLoop_505A80(ctx); }
DECOMP_FUNC(00510CB0) { decomp::BroLvl_kasserine_pass_Event7Convoy_WaitLoop_510CB0(ctx); }
DECOMP_FUNC(005149D0) { decomp::BroLvl_kasserine_pass_WaitTillLoop_5149D0(ctx); }
DECOMP_FUNC(00517C30) { decomp::BroLvl_kasserine_pass_Event3TankCommander_WaitOnObject_517C30(ctx); }
DECOMP_FUNC(0051BEF0) { decomp::BroLvl_kasserine_pass_SetupEvent9Drones_WaitTillLoop_51BEF0(ctx); }
DECOMP_FUNC(0051D19D) { decomp::BroLvl_kasserine_pass_WaitTillLoop_51D19D(ctx); }
DECOMP_FUNC(0051D940) { decomp::BroLvl_kasserine_pass_TruckLoaders_Wait_51D940(ctx); }
DECOMP_FUNC(00522750) { decomp::BroLvl_kasserine_pass_SpawnEvent5GermanTanks_WaitOnObjectLoop_522750(ctx); }
DECOMP_FUNC(00524110) { decomp::BroLvl_kasserine_pass_Event9SdkCharge_WaitNotifyLoop_524110(ctx); }
DECOMP_FUNC(00526280) { decomp::BroLvl_kasserine_pass_WaitNotifyLoop_526280(ctx); }
DECOMP_FUNC(005291F0) { decomp::BroLvl_kasserine_pass_SpringfieldPickup_WaitTillLoop_5291F0(ctx); }
