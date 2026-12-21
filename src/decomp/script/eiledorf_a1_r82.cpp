// script / EILEDORF mission section, agent 1 round 82: eiledorf level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_eiledorf_FriendlyWaveStayDown_WaitTillLoop_747D70 (00747D70): the texts EIL_ADDL03_SMI_StaydownTh, pgm460, _spawned, friendly_wave, stop magic bullet shield; calls Scr_WaitTill, ScriptString_FromText, ScriptString_Release, Scr_GetArgStrings, DynArray_Resize, ScrHandle_GetString2B50, ScriptString_ConcatText, ScriptString_Copy, DynArray_PushBack, Scr_HashName, Scr_Wait, Scr_Free; the script interface's 0x92220C, 0x922520, 0x922214, 0x922B54, 0x922210, 0x922928, 0x92216C, 0x9221A4; a loop; an SEH frame
void BroLvl_eiledorf_FriendlyWaveStayDown_WaitTillLoop_747D70(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00747D70 push 0xFFFFFFFF
    Push(c, 0x36621Au);  // 00747D72 push 0x36621A
    c.eax = R32(c.fs_base);  // 00747D77 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00747D7D push eax
    W32(c.fs_base, c.esp);  // 00747D7E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 00747D85 sub esp, 0x28
    Push(c, c.ebx);  // 00747D88 push ebx
    Push(c, c.ebp);  // 00747D89 push ebp
    c.ebp = 0u;  // 00747D8A xor ebp, ebp
    Push(c, c.esi);  // 00747D8C push esi
    Push(c, c.edi);  // 00747D8D push edi
    W32(c.esp + 0x20u, c.ebp);  // 00747D8E mov [esp+0x20], ebp
    W32(c.esp + 0x24u, c.ebp);  // 00747D92 mov [esp+0x24], ebp
    W32(c.esp + 0x28u, c.ebp);  // 00747D96 mov [esp+0x28], ebp
    c.edi = 0u;  // 00747D9A xor edi, edi
    W32(c.esp + 0x40u, c.ebp);  // 00747D9C mov [esp+0x40], ebp
    W32(c.esp + 0x2Cu, c.ebp);  // 00747DA0 mov [esp+0x2C], ebp
    W32(c.esp + 0x30u, c.ebp);  // 00747DA4 mov [esp+0x30], ebp
    W32(c.esp + 0x34u, c.edi);  // 00747DA8 mov [esp+0x34], edi
    c.eax = R32(0x922030u);  // 00747DAC mov eax, [0x00922030]
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 00747DB3 mov byte ptr [esp+0x40], 0x01
    if (ua != ub) {  // 00747DB8 jz 0x00747DBF
        c.ecx = c.eax + 0x4u;  // 00747DBA lea ecx, [eax+0x04]
        goto loc_00747DC1;  // 00747DBD jmp 0x00747DC1
    }
    c.ecx = 0u;  // 00747DBF xor ecx, ecx
loc_00747DC1:
    c.eax = 0xC2070D89u;  // 00747DC1 mov eax, 0xC2070D89
    Push(c, c.eax);  // 00747DC6 push eax
    Push(c, c.ecx);  // 00747DC7 push ecx
    c.ecx = R32(c.ecx);  // 00747DC8 mov ecx, [ecx]
    c.eax = c.esp;  // 00747DCA mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00747DCC mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 00747DD0 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00747DD7);  // 00747DD2 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00747DD7 add esp, 0x08
    Push(c, 0x81EDA0u);  // 00747DDA push 0x81EDA0
    c.ecx = c.esp + 0x14u;  // 00747DDF lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00747DE8);  // 00747DE3 call 0x0011EB50
    c.edx = R32(0x922030u);  // 00747DE8 mov edx, [0x00922030]
    c.eax = R32(c.edx + 0x908u);  // 00747DEE mov eax, [edx+0x908]
    Push(c, c.ebp);  // 00747DF4 push ebp
    Push(c, 0xF7458E42u);  // 00747DF5 push 0xF7458E42
    c.ecx = c.esp + 0x18u;  // 00747DFA lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00747DFE push ecx
    Push(c, c.eax);  // 00747DFF push eax
    W8(c.esp + 0x50u, uint8_t(0x2u));  // 00747E00 mov byte ptr [esp+0x50], 0x02
    CallAt(c, R32(0x92220Cu), 0x00747E0B);  // 00747E05 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 00747E0B add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00747E0E lea ecx, [esp+0x10]
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 00747E12 mov byte ptr [esp+0x40], 0x01
    CallAt(c, 0x0011D640, 0x00747E1C);  // 00747E17 call 0x0011D640
    Push(c, 0x81ED98u);  // 00747E1C push 0x81ED98
    c.ecx = c.esp + 0x14u;  // 00747E21 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00747E2A);  // 00747E25 call 0x0011EB50
    Push(c, c.ebp);  // 00747E2A push ebp
    c.edx = c.esp + 0x24u;  // 00747E2B lea edx, [esp+0x24]
    Push(c, c.edx);  // 00747E2F push edx
    c.eax = 0xD786B4Cu;  // 00747E30 mov eax, 0xD786B4C
    Push(c, c.eax);  // 00747E35 push eax
    c.eax = c.esp + 0x1Cu;  // 00747E36 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00747E3A push eax
    W8(c.esp + 0x50u, uint8_t(0x3u));  // 00747E3B mov byte ptr [esp+0x50], 0x03
    CallAt(c, 0x0011F5D0, 0x00747E45);  // 00747E40 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00747E45 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00747E48 lea ecx, [esp+0x10]
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 00747E4C mov byte ptr [esp+0x40], 0x01
    CallAt(c, 0x0011D640, 0x00747E56);  // 00747E51 call 0x0011D640
    c.eax = R32(c.esp + 0x28u);  // 00747E56 mov eax, [esp+0x28]
    c.ecx = 0u;  // 00747E5A xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebp)) ? 1u : 0u);  // 00747E5E setnle cl
    if (c.ecx == c.ebp) goto loc_00747F61;  // 00747E63 jz 0x00747F61
    c.esi = 0x1u;  // 00747E69 mov esi, 0x01
    c.edi = c.edi;  // 00747E6E mov edi, edi
loc_00747E70:
    c.ebx = c.esi - 0x1u;  // 00747E70 lea ebx, [esi-0x01]
    if (c.ebx < c.eax) {  // 00747E75 jnb 0x00747E80
        c.ecx = R32(c.esp + 0x20u);  // 00747E77 mov ecx, [esp+0x20]
        c.eax = c.ecx + c.ebp * 1;  // 00747E7B lea eax, [ecx+ebp*1]
        goto loc_00747E94;  // 00747E7E jmp 0x00747E94
    }
    c.edx = c.esi + 0x3u;  // 00747E80 lea edx, [esi+0x03]
    Push(c, c.edx);  // 00747E83 push edx
    Push(c, c.esi);  // 00747E84 push esi
    c.ecx = c.esp + 0x28u;  // 00747E85 lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x00747E8E);  // 00747E89 call 0x00015A90
    c.eax = R32(c.esp + 0x20u);  // 00747E8E mov eax, [esp+0x20]
    c.eax = c.eax + c.ebp;  // 00747E92 add eax, ebp
loc_00747E94:
    c.eax = R32(c.eax);  // 00747E94 mov eax, [eax]
    Push(c, 0x0u);  // 00747E96 push 0x00
    Push(c, c.eax);  // 00747E98 push eax
    CallAt(c, R32(0x922520u), 0x00747E9F);  // 00747E99 call [0x00922520]
    c.edi = c.eax;  // 00747E9F mov edi, eax
    Push(c, c.edi);  // 00747EA1 push edi
    W32(c.esp + 0x24u, c.edi);  // 00747EA2 mov [esp+0x24], edi
    CallAt(c, R32(0x922214u), 0x00747EAC);  // 00747EA6 call [0x00922214]
    c.esp = c.esp + 0xCu;  // 00747EAC add esp, 0x0C
    if (c.eax == 0) goto loc_00747F41;  // 00747EB1 jz 0x00747F41
    if (c.ebx < R32(c.esp + 0x28u)) {  // 00747EBB jnb 0x00747EC5
        c.ecx = R32(c.esp + 0x20u);  // 00747EBD mov ecx, [esp+0x20]
        c.ecx = c.ecx + c.ebp;  // 00747EC1 add ecx, ebp
        goto loc_00747EDA;  // 00747EC3 jmp 0x00747EDA
    }
    c.edx = c.esi + 0x3u;  // 00747EC5 lea edx, [esi+0x03]
    Push(c, c.edx);  // 00747EC8 push edx
    Push(c, c.esi);  // 00747EC9 push esi
    c.ecx = c.esp + 0x28u;  // 00747ECA lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x00747ED3);  // 00747ECE call 0x00015A90
    c.eax = R32(c.esp + 0x20u);  // 00747ED3 mov eax, [esp+0x20]
    c.ecx = c.eax + c.ebp * 1;  // 00747ED7 lea ecx, [eax+ebp*1]
loc_00747EDA:
    c.edx = c.esp + 0x14u;  // 00747EDA lea edx, [esp+0x14]
    Push(c, c.edx);  // 00747EDE push edx
    CallAt(c, 0x00119EF0, 0x00747EE4);  // 00747EDF call 0x00119EF0
    Push(c, 0x814268u);  // 00747EE4 push 0x814268
    Push(c, c.eax);  // 00747EE9 push eax
    c.eax = c.esp + 0x18u;  // 00747EEA lea eax, [esp+0x18]
    Push(c, c.eax);  // 00747EEE push eax
    W8(c.esp + 0x4Cu, uint8_t(0x4u));  // 00747EEF mov byte ptr [esp+0x4C], 0x04
    CallAt(c, 0x0011EEC0, 0x00747EF9);  // 00747EF4 call 0x0011EEC0
    c.esp = c.esp + 0x8u;  // 00747EF9 add esp, 0x08
    c.ecx = c.esp;  // 00747EFC mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00747EFE mov [esp+0x20], esp
    Push(c, c.eax);  // 00747F02 push eax
    W8(c.esp + 0x48u, uint8_t(0x5u));  // 00747F03 mov byte ptr [esp+0x48], 0x05
    CallAt(c, 0x0011D5E0, 0x00747F0D);  // 00747F08 call 0x0011D5E0
    Push(c, c.edi);  // 00747F0D push edi
    CallAt(c, R32(0x922B54u), 0x00747F14);  // 00747F0E call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 00747F14 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00747F17 lea ecx, [esp+0x10]
    W8(c.esp + 0x40u, uint8_t(0x4u));  // 00747F1B mov byte ptr [esp+0x40], 0x04
    CallAt(c, 0x0011D640, 0x00747F25);  // 00747F20 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00747F25 lea ecx, [esp+0x14]
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 00747F29 mov byte ptr [esp+0x40], 0x01
    CallAt(c, 0x0011D640, 0x00747F33);  // 00747F2E call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 00747F33 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00747F37 push ecx
    c.ecx = c.esp + 0x30u;  // 00747F38 lea ecx, [esp+0x30]
    CallAt(c, 0x00015B50, 0x00747F41);  // 00747F3C call 0x00015B50
loc_00747F41:
    c.eax = R32(c.esp + 0x28u);  // 00747F41 mov eax, [esp+0x28]
    c.esi = c.esi + 1u;  // 00747F45 inc esi
    c.ecx = 0u;  // 00747F46 xor ecx, ecx
    c.ebp = c.ebp + 0x4u;  // 00747F48 add ebp, 0x04
    c.edx = c.esi - 0x1u;  // 00747F4B lea edx, [esi-0x01]
    SetLow8(c.ecx, (int32_t(c.edx) < int32_t(c.eax)) ? 1u : 0u);  // 00747F50 setl cl
    if (c.ecx != 0) goto loc_00747E70;  // 00747F55 jnz 0x00747E70
    c.edi = R32(c.esp + 0x34u);  // 00747F5B mov edi, [esp+0x34]
    c.ebp = 0u;  // 00747F5F xor ebp, ebp
loc_00747F61:
    c.eax = R32(0x922030u);  // 00747F61 mov eax, [0x00922030]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x978u)));  // 00747F66 mov cl, byte ptr [eax+0x978]
    if ((c.ecx & 0xFF) == 0) goto loc_0074817D;  // 00747F6E jz 0x0074817D
    Push(c, 0x81351Cu);  // 00747F74 push 0x81351C
    c.ecx = c.esp + 0x14u;  // 00747F79 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00747F82);  // 00747F7D call 0x0011EB50
    Push(c, c.ebp);  // 00747F82 push ebp
    c.ecx = c.esp + 0x24u;  // 00747F83 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00747F87 push ecx
    c.eax = 0x2D36ED4Eu;  // 00747F88 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 00747F8D push eax
    c.edx = c.esp + 0x1Cu;  // 00747F8E lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00747F92 push edx
    W8(c.esp + 0x50u, uint8_t(0x6u));  // 00747F93 mov byte ptr [esp+0x50], 0x06
    CallAt(c, 0x0011F5D0, 0x00747F9D);  // 00747F98 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00747F9D add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00747FA0 lea ecx, [esp+0x10]
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 00747FA4 mov byte ptr [esp+0x40], 0x01
    CallAt(c, 0x0011D640, 0x00747FAE);  // 00747FA9 call 0x0011D640
    c.ecx = R32(c.esp + 0x28u);  // 00747FAE mov ecx, [esp+0x28]
    c.eax = 0u;  // 00747FB2 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 00747FB6 setnle al
    if (c.eax == c.ebp) goto loc_0074807C;  // 00747FBB jz 0x0074807C
    c.edi = 0u;  // 00747FC1 xor edi, edi
    c.esi = 0x1u;  // 00747FC3 mov esi, 0x01
loc_00747FC8:
    c.ebx = c.esi - 0x1u;  // 00747FC8 lea ebx, [esi-0x01]
    if (c.ebx < c.ecx) {  // 00747FCD jnb 0x00747FD7
        c.eax = R32(c.esp + 0x20u);  // 00747FCF mov eax, [esp+0x20]
        c.eax = c.eax + c.edi;  // 00747FD3 add eax, edi
        goto loc_00747FEC;  // 00747FD5 jmp 0x00747FEC
    }
    c.ecx = c.esi + 0x3u;  // 00747FD7 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00747FDA push ecx
    Push(c, c.esi);  // 00747FDB push esi
    c.ecx = c.esp + 0x28u;  // 00747FDC lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x00747FE5);  // 00747FE0 call 0x00015A90
    c.edx = R32(c.esp + 0x20u);  // 00747FE5 mov edx, [esp+0x20]
    c.eax = c.edi + c.edx * 1;  // 00747FE9 lea eax, [edi+edx*1]
loc_00747FEC:
    c.eax = R32(c.eax);  // 00747FEC mov eax, [eax]
    Push(c, c.eax);  // 00747FEE push eax
    CallAt(c, R32(0x922214u), 0x00747FF5);  // 00747FEF call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00747FF5 add esp, 0x04
    if (c.eax == 0) goto loc_0074805C;  // 00747FFA jz 0x0074805C
    if (c.ebx < R32(c.esp + 0x28u)) {  // 00748000 jnb 0x0074800B
        c.ecx = R32(c.esp + 0x20u);  // 00748002 mov ecx, [esp+0x20]
        c.eax = c.edi + c.ecx * 1;  // 00748006 lea eax, [edi+ecx*1]
        goto loc_0074801F;  // 00748009 jmp 0x0074801F
    }
    c.edx = c.esi + 0x3u;  // 0074800B lea edx, [esi+0x03]
    Push(c, c.edx);  // 0074800E push edx
    Push(c, c.esi);  // 0074800F push esi
    c.ecx = c.esp + 0x28u;  // 00748010 lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x00748019);  // 00748014 call 0x00015A90
    c.eax = R32(c.esp + 0x20u);  // 00748019 mov eax, [esp+0x20]
    c.eax = c.eax + c.edi;  // 0074801D add eax, edi
loc_0074801F:
    c.eax = R32(c.eax);  // 0074801F mov eax, [eax]
    Push(c, c.eax);  // 00748021 push eax
    CallAt(c, R32(0x922210u), 0x00748028);  // 00748022 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00748028 add esp, 0x04
    if (c.eax == 0) goto loc_0074805C;  // 0074802D jz 0x0074805C
    if (c.ebx < R32(c.esp + 0x28u)) {  // 00748033 jnb 0x0074803E
        c.ecx = R32(c.esp + 0x20u);  // 00748035 mov ecx, [esp+0x20]
        c.eax = c.edi + c.ecx * 1;  // 00748039 lea eax, [edi+ecx*1]
        goto loc_00748052;  // 0074803C jmp 0x00748052
    }
    c.edx = c.esi + 0x3u;  // 0074803E lea edx, [esi+0x03]
    Push(c, c.edx);  // 00748041 push edx
    Push(c, c.esi);  // 00748042 push esi
    c.ecx = c.esp + 0x28u;  // 00748043 lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x0074804C);  // 00748047 call 0x00015A90
    c.eax = R32(c.esp + 0x20u);  // 0074804C mov eax, [esp+0x20]
    c.eax = c.eax + c.edi;  // 00748050 add eax, edi
loc_00748052:
    Push(c, c.eax);  // 00748052 push eax
    c.ecx = c.esp + 0x30u;  // 00748053 lea ecx, [esp+0x30]
    CallAt(c, 0x00015B50, 0x0074805C);  // 00748057 call 0x00015B50
loc_0074805C:
    c.ecx = R32(c.esp + 0x28u);  // 0074805C mov ecx, [esp+0x28]
    c.esi = c.esi + 1u;  // 00748060 inc esi
    c.eax = 0u;  // 00748061 xor eax, eax
    c.edi = c.edi + 0x4u;  // 00748063 add edi, 0x04
    c.edx = c.esi - 0x1u;  // 00748066 lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 0074806B setl al
    if (c.eax != 0) goto loc_00747FC8;  // 00748070 jnz 0x00747FC8
    c.edi = R32(c.esp + 0x34u);  // 00748076 mov edi, [esp+0x34]
    c.ebp = 0u;  // 0074807A xor ebp, ebp
loc_0074807C:
    c.eax = 0u;  // 0074807C xor eax, eax
    c.esi = 0u;  // 0074807E xor esi, esi
    SetLow8(c.eax, (int32_t(c.edi) > int32_t(c.ebp)) ? 1u : 0u);  // 00748082 setnle al
    if (c.eax == c.ebp) goto loc_007480FD;  // 00748087 jz 0x007480FD
    c.ebx = 0x1A95A0u;  // 00748089 mov ebx, 0x1A95A0
    c.edi = c.edi;  // 0074808E mov edi, edi
loc_00748090:
    if (c.esi < c.edi) {  // 00748092 jnb 0x0074809D
        c.eax = R32(c.esp + 0x2Cu);  // 00748094 mov eax, [esp+0x2C]
        c.eax = c.eax + c.esi * 4;  // 00748098 lea eax, [eax+esi*4]
        goto loc_007480B5;  // 0074809B jmp 0x007480B5
    }
    c.eax = c.esi + 0x1u;  // 0074809D lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 007480A0 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 007480A3 push ecx
    Push(c, c.eax);  // 007480A4 push eax
    c.ecx = c.esp + 0x34u;  // 007480A5 lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x007480AE);  // 007480A9 call 0x00015A90
    c.edx = R32(c.esp + 0x2Cu);  // 007480AE mov edx, [esp+0x2C]
    c.eax = c.edx + c.esi * 4;  // 007480B2 lea eax, [edx+esi*4]
loc_007480B5:
    c.edi = R32(c.eax);  // 007480B5 mov edi, [eax]
    Push(c, 0xCu);  // 007480B7 push 0x0C
    CallAt(c, R32(0x922928u), 0x007480BF);  // 007480B9 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007480BF add esp, 0x04
    if (c.eax != 0) {  // 007480C4 jz 0x007480D4
        W32(c.eax, 0x7F5BA0u);  // 007480C6 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.ebx);  // 007480CC mov [eax+0x04], ebx
        W32(c.eax + 0x8u, c.edi);  // 007480CF mov [eax+0x08], edi
        goto loc_007480D6;  // 007480D2 jmp 0x007480D6
    }
    c.eax = 0u;  // 007480D4 xor eax, eax
loc_007480D6:
    Push(c, 0x0u);  // 007480D6 push 0x00
    Push(c, c.eax);  // 007480D8 push eax
    Push(c, c.edi);  // 007480D9 push edi
    Push(c, 0x0u);  // 007480DA push 0x00
    Push(c, 0x0u);  // 007480DC push 0x00
    Push(c, 0x0u);  // 007480DE push 0x00
    CallAt(c, R32(0x92216Cu), 0x007480E6);  // 007480E0 call [0x0092216C]
    c.edx = R32(c.esp + 0x4Cu);  // 007480E6 mov edx, [esp+0x4C]
    c.esp = c.esp + 0x18u;  // 007480EA add esp, 0x18
    c.esi = c.esi + 1u;  // 007480ED inc esi
    c.eax = 0u;  // 007480EE xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edx)) ? 1u : 0u);  // 007480F2 setl al
    c.edi = c.edx;  // 007480F5 mov edi, edx
    if (c.eax != 0) goto loc_00748090;  // 007480F9 jnz 0x00748090
    c.ebp = 0u;  // 007480FB xor ebp, ebp
loc_007480FD:
    c.eax = R32(0x922030u);  // 007480FD mov eax, [0x00922030]
    if (c.eax != c.ebp) {  // 00748104 jz 0x0074810B
        c.ecx = c.eax + 0x4u;  // 00748106 lea ecx, [eax+0x04]
        goto loc_0074810D;  // 00748109 jmp 0x0074810D
    }
    c.ecx = 0u;  // 0074810B xor ecx, ecx
loc_0074810D:
    c.eax = 0xE855F446u;  // 0074810D mov eax, 0xE855F446
    Push(c, c.eax);  // 00748112 push eax
    Push(c, c.ecx);  // 00748113 push ecx
    c.ecx = R32(c.ecx);  // 00748114 mov ecx, [ecx]
    c.eax = c.esp;  // 00748116 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00748118 mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 0074811C mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00748123);  // 0074811E call 0x0011E570
    c.eax = 0u;  // 00748123 xor eax, eax
    c.esp = c.esp + 0x8u;  // 00748125 add esp, 0x08
    c.esi = 0u;  // 00748128 xor esi, esi
    SetLow8(c.eax, (int32_t(c.edi) > int32_t(c.ebp)) ? 1u : 0u);  // 0074812C setnle al
    if (c.eax == c.ebp) goto loc_0074817D;  // 00748131 jz 0x0074817D
loc_00748133:
    if (c.esi >= c.edi) {  // 00748135 jb 0x0074814C
        c.eax = c.esi + 0x1u;  // 00748137 lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 0074813A lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 0074813D push ecx
        Push(c, c.eax);  // 0074813E push eax
        c.ecx = c.esp + 0x34u;  // 0074813F lea ecx, [esp+0x34]
        CallAt(c, 0x00015A90, 0x00748148);  // 00748143 call 0x00015A90
        c.edi = R32(c.esp + 0x34u);  // 00748148 mov edi, [esp+0x34]
    }
    c.edx = R32(c.esp + 0x2Cu);  // 0074814C mov edx, [esp+0x2C]
    c.eax = c.esp + 0x1Cu;  // 00748150 lea eax, [esp+0x1C]
    Push(c, 0x7F64F4u);  // 00748154 push 0x7F64F4
    Push(c, c.eax);  // 00748159 push eax
    c.ebx = c.edx + c.esi * 4;  // 0074815A lea ebx, [edx+esi*4]
    CallAt(c, 0x0011D890, 0x00748162);  // 0074815D call 0x0011D890
    c.eax = R32(c.eax);  // 00748162 mov eax, [eax]
    c.ecx = R32(c.ebx);  // 00748164 mov ecx, [ebx]
    Push(c, c.eax);  // 00748166 push eax
    Push(c, c.ecx);  // 00748167 push ecx
    CallAt(c, R32(0x9221A4u), 0x0074816E);  // 00748168 call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 0074816E add esp, 0x10
    c.esi = c.esi + 1u;  // 00748171 inc esi
    c.eax = 0u;  // 00748172 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edi)) ? 1u : 0u);  // 00748176 setl al
    if (c.eax != c.ebp) goto loc_00748133;  // 0074817B jnz 0x00748133
loc_0074817D:
    Push(c, 0x3DCCCCCDu);  // 0074817D push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x00748187);  // 00748182 call 0x0011E4F0
    c.eax = R32(c.esp + 0x30u);  // 00748187 mov eax, [esp+0x30]
    c.esp = c.esp + 0x4u;  // 0074818B add esp, 0x04
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x40u, uint8_t(0x0u));  // 00748190 mov byte ptr [esp+0x40], 0x00
    if (ua != ub) {  // 00748195 jz 0x007481A0
        Push(c, c.eax);  // 00748197 push eax
        CallAt(c, 0x002F5E10, 0x0074819D);  // 00748198 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0074819D add esp, 0x04
    }
    c.eax = R32(c.esp + 0x20u);  // 007481A0 mov eax, [esp+0x20]
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 007481A6 mov dword ptr [esp+0x40], 0xFFFFFFFF
    if (ua != ub) {  // 007481AE jz 0x007481B9
        Push(c, c.eax);  // 007481B0 push eax
        CallAt(c, 0x002F5E10, 0x007481B6);  // 007481B1 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 007481B6 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x38u);  // 007481B9 mov ecx, [esp+0x38]
    c.edi = Pop(c);  // 007481BD pop edi
    c.esi = Pop(c);  // 007481BE pop esi
    c.ebp = Pop(c);  // 007481BF pop ebp
    W32(c.fs_base, c.ecx);  // 007481C0 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 007481C7 pop ebx
    c.esp = c.esp + 0x34u;  // 007481C8 add esp, 0x34
    return Ret(c);  // 007481CB ret
}

// BroLvl_eiledorf_Event3RallyArea_WaitTill_74A830 (0074A830): the texts event2_rally_area, tanks_passed_corner, event3_mortar_spots, targetname, kelly_event3_spot, smith_event3_spot, event3_rally_area, EIL_E01L09_KEL_WeHaveToFi; calls ScriptString_FromText, ScriptString_Release, Scr_WaitTill, ScrWait_NotifyName, Scr_StartThread_ent_str_PROLOGUE, Scr_Wait; the script interface's 0x9221C4, 0x922214, 0x922928, 0x92216C, 0x9221A4, 0x922DF4, 0x9221CC, 0x922688, 0x92220C; an SEH frame
void BroLvl_eiledorf_Event3RallyArea_WaitTill_74A830(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0074A830 push 0xFFFFFFFF
    Push(c, 0x3665ACu);  // 0074A832 push 0x3665AC
    c.eax = R32(c.fs_base);  // 0074A837 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0074A83D push eax
    W32(c.fs_base, c.esp);  // 0074A83E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0074A845 sub esp, 0x0C
    Push(c, c.ebp);  // 0074A848 push ebp
    Push(c, c.esi);  // 0074A849 push esi
    Push(c, 0x81E608u);  // 0074A84A push 0x81E608
    c.ecx = c.esp + 0xCu;  // 0074A84F lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0074A858);  // 0074A853 call 0x0011EB50
    Push(c, 0x1u);  // 0074A858 push 0x01
    Push(c, 0x0u);  // 0074A85A push 0x00
    Push(c, 0x0u);  // 0074A85C push 0x00
    c.eax = c.esp + 0x14u;  // 0074A85E lea eax, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 0074A862 push 0xD786B4C
    Push(c, c.eax);  // 0074A867 push eax
    W32(c.esp + 0x30u, 0x0u);  // 0074A868 mov dword ptr [esp+0x30], 0x00
    CallAt(c, R32(0x9221C4u), 0x0074A876);  // 0074A870 call [0x009221C4]
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 0074A876 or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 0074A879 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 0074A87C lea ecx, [esp+0x08]
    c.esi = c.eax;  // 0074A880 mov esi, eax
    W32(c.esp + 0x1Cu, c.ebp);  // 0074A882 mov [esp+0x1C], ebp
    CallAt(c, 0x0011D640, 0x0074A88B);  // 0074A886 call 0x0011D640
    Push(c, c.esi);  // 0074A88B push esi
    CallAt(c, R32(0x922214u), 0x0074A892);  // 0074A88C call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0074A892 add esp, 0x04
    if (c.eax != 0) {  // 0074A897 jz 0x0074A8B0
        c.eax = 0xE2A210CFu;  // 0074A899 mov eax, 0xE2A210CF
        Push(c, c.eax);  // 0074A89E push eax
        Push(c, c.ecx);  // 0074A89F push ecx
        c.eax = c.esp;  // 0074A8A0 mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 0074A8A2 mov [esp+0x18], esp
        W32(c.eax, c.esi);  // 0074A8A6 mov [eax], esi
        CallAt(c, 0x0011E570, 0x0074A8AD);  // 0074A8A8 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 0074A8AD add esp, 0x08
    }
    c.eax = R32(0x922030u);  // 0074A8B0 mov eax, [0x00922030]
    if (c.eax != 0) {  // 0074A8B7 jz 0x0074A8BE
        c.eax = c.eax + 0x4u;  // 0074A8B9 add eax, 0x04
        goto loc_0074A8C0;  // 0074A8BC jmp 0x0074A8C0
    }
    c.eax = 0u;  // 0074A8BE xor eax, eax
loc_0074A8C0:
    c.esi = R32(c.eax);  // 0074A8C0 mov esi, [eax]
    Push(c, 0xCu);  // 0074A8C2 push 0x0C
    CallAt(c, R32(0x922928u), 0x0074A8CA);  // 0074A8C4 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0074A8CA add esp, 0x04
    if (c.eax != 0) {  // 0074A8CF jz 0x0074A8E3
        W32(c.eax, 0x7F5BA0u);  // 0074A8D1 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x746600u);  // 0074A8D7 mov dword ptr [eax+0x04], 0x746600
        W32(c.eax + 0x8u, c.esi);  // 0074A8DE mov [eax+0x08], esi
        goto loc_0074A8E5;  // 0074A8E1 jmp 0x0074A8E5
    }
    c.eax = 0u;  // 0074A8E3 xor eax, eax
loc_0074A8E5:
    Push(c, 0x0u);  // 0074A8E5 push 0x00
    Push(c, c.eax);  // 0074A8E7 push eax
    Push(c, c.esi);  // 0074A8E8 push esi
    Push(c, 0x0u);  // 0074A8E9 push 0x00
    Push(c, 0x0u);  // 0074A8EB push 0x00
    Push(c, 0x0u);  // 0074A8ED push 0x00
    CallAt(c, R32(0x92216Cu), 0x0074A8F5);  // 0074A8EF call [0x0092216C]
    c.eax = R32(0x922030u);  // 0074A8F5 mov eax, [0x00922030]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x970u)));  // 0074A8FA mov cl, byte ptr [eax+0x970]
    c.esp = c.esp + 0x18u;  // 0074A900 add esp, 0x18
    if ((c.ecx & 0xFF) == 0) {  // 0074A905 jnz 0x0074A925
        c.edx = R32(c.eax + 0x4u);  // 0074A907 mov edx, [eax+0x04]
        Push(c, 0x81E018u);  // 0074A90A push 0x81E018
        Push(c, c.ecx);  // 0074A90F push ecx
        c.ecx = c.esp;  // 0074A910 mov ecx, esp
        W32(c.esp + 0x18u, c.esp);  // 0074A912 mov [esp+0x18], esp
        W32(c.ecx, c.edx);  // 0074A916 mov [ecx], edx
        CallAt(c, 0x0011E750, 0x0074A91D);  // 0074A918 call 0x0011E750
        c.eax = R32(0x922030u);  // 0074A91D mov eax, [0x00922030]
        c.esp = c.esp + 0x8u;  // 0074A922 add esp, 0x08
    }
    LoadSS(c, 0, R32(0x7BD0C8u));  // 0074A925 movss xmm0, dword ptr [0x007BD0C8]
    W32(c.eax + 0x99Cu, c.xmm[0].u[0]);  // 0074A92D movss [eax+0x99C], xmm0
    c.eax = R32(0x922030u);  // 0074A935 mov eax, [0x00922030]
    LoadSS(c, 0, R32(0x83ECD0u));  // 0074A93A movss xmm0, dword ptr [0x0083ECD0]
    W32(c.eax + 0x888u, c.xmm[0].u[0]);  // 0074A942 movss [eax+0x888], xmm0
    c.ecx = R32(0x922030u);  // 0074A94A mov ecx, [0x00922030]
    LoadSS(c, 0, R32(0x83ED18u));  // 0074A950 movss xmm0, dword ptr [0x0083ED18]
    W32(c.ecx + 0x97Cu, c.xmm[0].u[0]);  // 0074A958 movss [ecx+0x97C], xmm0
    c.esi = R32(0x922030u);  // 0074A960 mov esi, [0x00922030]
    if (c.esi != 0) {  // 0074A968 jz 0x0074A96F
        c.esi = c.esi + 0x4u;  // 0074A96A add esi, 0x04
        goto loc_0074A971;  // 0074A96D jmp 0x0074A971
    }
    c.esi = 0u;  // 0074A96F xor esi, esi
loc_0074A971:
    Push(c, 0x81EEB0u);  // 0074A971 push 0x81EEB0
    c.ecx = c.esp + 0x14u;  // 0074A976 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0074A97F);  // 0074A97A call 0x0011EB50
    c.edx = R32(c.esi);  // 0074A97F mov edx, [esi]
    Push(c, c.eax);  // 0074A981 push eax
    Push(c, c.ecx);  // 0074A982 push ecx
    c.eax = c.esp;  // 0074A983 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0074A985 mov [esp+0x14], esp
    Push(c, 0x74A330u);  // 0074A989 push 0x74A330
    Push(c, 0x0u);  // 0074A98E push 0x00
    Push(c, 0x0u);  // 0074A990 push 0x00
    Push(c, 0x0u);  // 0074A992 push 0x00
    Push(c, 0x0u);  // 0074A994 push 0x00
    W32(c.esp + 0x38u, 0x1u);  // 0074A996 mov dword ptr [esp+0x38], 0x01
    W32(c.eax, c.edx);  // 0074A99E mov [eax], edx
    CallAt(c, 0x0045A7C0, 0x0074A9A5);  // 0074A9A0 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 0074A9A5 add esp, 0x1C
    c.ecx = c.esp + 0x10u;  // 0074A9A8 lea ecx, [esp+0x10]
    W32(c.esp + 0x1Cu, c.ebp);  // 0074A9AC mov [esp+0x1C], ebp
    CallAt(c, 0x0011D640, 0x0074A9B5);  // 0074A9B0 call 0x0011D640
    c.eax = R32(0x922030u);  // 0074A9B5 mov eax, [0x00922030]
    if (c.eax != 0) {  // 0074A9BC jz 0x0074A9C3
        c.eax = c.eax + 0x4u;  // 0074A9BE add eax, 0x04
        goto loc_0074A9C5;  // 0074A9C1 jmp 0x0074A9C5
    }
    c.eax = 0u;  // 0074A9C3 xor eax, eax
loc_0074A9C5:
    c.eax = R32(c.eax);  // 0074A9C5 mov eax, [eax]
    Push(c, 0x42F9BDEDu);  // 0074A9C7 push 0x42F9BDED
    Push(c, c.eax);  // 0074A9CC push eax
    CallAt(c, R32(0x9221A4u), 0x0074A9D3);  // 0074A9CD call [0x009221A4]
    c.eax = R32(0x922030u);  // 0074A9D3 mov eax, [0x00922030]
    c.ecx = R32(c.eax + 0x848u);  // 0074A9D8 mov ecx, [eax+0x848]
    Push(c, 0x42800000u);  // 0074A9DE push 0x42800000
    Push(c, c.ecx);  // 0074A9E3 push ecx
    CallAt(c, R32(0x922DF4u), 0x0074A9EA);  // 0074A9E4 call [0x00922DF4]
    c.edx = R32(0x922030u);  // 0074A9EA mov edx, [0x00922030]
    c.eax = R32(c.edx + 0x908u);  // 0074A9F0 mov eax, [edx+0x908]
    Push(c, 0x42800000u);  // 0074A9F6 push 0x42800000
    Push(c, c.eax);  // 0074A9FB push eax
    CallAt(c, R32(0x922DF4u), 0x0074AA02);  // 0074A9FC call [0x00922DF4]
    c.esp = c.esp + 0x18u;  // 0074AA02 add esp, 0x18
    Push(c, 0x82DDA8u);  // 0074AA05 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0074AA0A lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0074AA13);  // 0074AA0E call 0x0011EB50
    Push(c, 0x81EE9Cu);  // 0074AA13 push 0x81EE9C
    c.ecx = c.esp + 0x10u;  // 0074AA18 lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, 0x2u);  // 0074AA1C mov dword ptr [esp+0x20], 0x02
    CallAt(c, 0x0011EB50, 0x0074AA29);  // 0074AA24 call 0x0011EB50
    Push(c, 0x0u);  // 0074AA29 push 0x00
    Push(c, 0x0u);  // 0074AA2B push 0x00
    c.ecx = c.esp + 0x18u;  // 0074AA2D lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0074AA31 push ecx
    c.edx = c.esp + 0x18u;  // 0074AA32 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0074AA36 push edx
    W8(c.esp + 0x2Cu, uint8_t(0x3u));  // 0074AA37 mov byte ptr [esp+0x2C], 0x03
    CallAt(c, R32(0x9221CCu), 0x0074AA42);  // 0074AA3C call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0074AA42 add esp, 0x10
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x8u, c.eax);  // 0074AA47 mov [esp+0x08], eax
    if (ua == ub) {  // 0074AA4B jnz 0x0074AA55
        W32(c.esp + 0x8u, 0x0u);  // 0074AA4D mov dword ptr [esp+0x08], 0x00
    }
    c.eax = R32(0x922030u);  // 0074AA55 mov eax, [0x00922030]
    c.eax = R32(c.eax + 0x848u);  // 0074AA5A mov eax, [eax+0x848]
    c.ecx = c.esp + 0x8u;  // 0074AA60 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0074AA64 push ecx
    Push(c, c.eax);  // 0074AA65 push eax
    CallAt(c, R32(0x922688u), 0x0074AA6C);  // 0074AA66 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0074AA6C add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 0074AA6F lea ecx, [esp+0x0C]
    W8(c.esp + 0x1Cu, uint8_t(0x2u));  // 0074AA73 mov byte ptr [esp+0x1C], 0x02
    CallAt(c, 0x0011D640, 0x0074AA7D);  // 0074AA78 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0074AA7D lea ecx, [esp+0x10]
    W32(c.esp + 0x1Cu, c.ebp);  // 0074AA81 mov [esp+0x1C], ebp
    CallAt(c, 0x0011D640, 0x0074AA8A);  // 0074AA85 call 0x0011D640
    Push(c, 0x3F800000u);  // 0074AA8A push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0074AA94);  // 0074AA8F call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0074AA94 add esp, 0x04
    Push(c, 0x82DDA8u);  // 0074AA97 push 0x82DDA8
    c.ecx = c.esp + 0xCu;  // 0074AA9C lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0074AAA5);  // 0074AAA0 call 0x0011EB50
    Push(c, 0x81EE88u);  // 0074AAA5 push 0x81EE88
    c.ecx = c.esp + 0x10u;  // 0074AAAA lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, 0x4u);  // 0074AAAE mov dword ptr [esp+0x20], 0x04
    CallAt(c, 0x0011EB50, 0x0074AABB);  // 0074AAB6 call 0x0011EB50
    Push(c, 0x0u);  // 0074AABB push 0x00
    Push(c, 0x0u);  // 0074AABD push 0x00
    c.edx = c.esp + 0x10u;  // 0074AABF lea edx, [esp+0x10]
    Push(c, c.edx);  // 0074AAC3 push edx
    c.eax = c.esp + 0x18u;  // 0074AAC4 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0074AAC8 push eax
    W8(c.esp + 0x2Cu, uint8_t(0x5u));  // 0074AAC9 mov byte ptr [esp+0x2C], 0x05
    CallAt(c, R32(0x9221CCu), 0x0074AAD4);  // 0074AACE call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0074AAD4 add esp, 0x10
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x10u, c.eax);  // 0074AAD9 mov [esp+0x10], eax
    if (ua == ub) {  // 0074AADD jnz 0x0074AAE7
        W32(c.esp + 0x10u, 0x0u);  // 0074AADF mov dword ptr [esp+0x10], 0x00
    }
    c.ecx = R32(0x922030u);  // 0074AAE7 mov ecx, [0x00922030]
    c.eax = R32(c.ecx + 0x908u);  // 0074AAED mov eax, [ecx+0x908]
    c.edx = c.esp + 0x10u;  // 0074AAF3 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0074AAF7 push edx
    Push(c, c.eax);  // 0074AAF8 push eax
    CallAt(c, R32(0x922688u), 0x0074AAFF);  // 0074AAF9 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0074AAFF add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 0074AB02 lea ecx, [esp+0x0C]
    W8(c.esp + 0x1Cu, uint8_t(0x4u));  // 0074AB06 mov byte ptr [esp+0x1C], 0x04
    CallAt(c, 0x0011D640, 0x0074AB10);  // 0074AB0B call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 0074AB10 lea ecx, [esp+0x08]
    W32(c.esp + 0x1Cu, c.ebp);  // 0074AB14 mov [esp+0x1C], ebp
    CallAt(c, 0x0011D640, 0x0074AB1D);  // 0074AB18 call 0x0011D640
    c.eax = R32(0x922030u);  // 0074AB1D mov eax, [0x00922030]
    if (c.eax != 0) {  // 0074AB24 jz 0x0074AB2B
        c.eax = c.eax + 0x4u;  // 0074AB26 add eax, 0x04
        goto loc_0074AB2D;  // 0074AB29 jmp 0x0074AB2D
    }
    c.eax = 0u;  // 0074AB2B xor eax, eax
loc_0074AB2D:
    c.esi = R32(c.eax);  // 0074AB2D mov esi, [eax]
    Push(c, 0xCu);  // 0074AB2F push 0x0C
    CallAt(c, R32(0x922928u), 0x0074AB37);  // 0074AB31 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0074AB37 add esp, 0x04
    if (c.eax != 0) {  // 0074AB3C jz 0x0074AB50
        W32(c.eax, 0x7F5BA0u);  // 0074AB3E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x73E6A0u);  // 0074AB44 mov dword ptr [eax+0x04], 0x73E6A0
        W32(c.eax + 0x8u, c.esi);  // 0074AB4B mov [eax+0x08], esi
        goto loc_0074AB52;  // 0074AB4E jmp 0x0074AB52
    }
    c.eax = 0u;  // 0074AB50 xor eax, eax
loc_0074AB52:
    Push(c, 0x0u);  // 0074AB52 push 0x00
    Push(c, c.eax);  // 0074AB54 push eax
    Push(c, c.esi);  // 0074AB55 push esi
    Push(c, 0x0u);  // 0074AB56 push 0x00
    Push(c, 0x0u);  // 0074AB58 push 0x00
    Push(c, 0x0u);  // 0074AB5A push 0x00
    CallAt(c, R32(0x92216Cu), 0x0074AB62);  // 0074AB5C call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0074AB62 add esp, 0x18
    c.eax = 0x32304Cu;  // 0074AB65 mov eax, 0x32304C
    Push(c, c.eax);  // 0074AB6A push eax
    Push(c, c.ecx);  // 0074AB6B push ecx
    c.ecx = R32(0x922030u);  // 0074AB6C mov ecx, [0x00922030]
    c.edx = R32(c.ecx + 0x848u);  // 0074AB72 mov edx, [ecx+0x848]
    c.eax = c.esp;  // 0074AB78 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0074AB7A mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 0074AB7E mov [eax], edx
    CallAt(c, 0x0011E570, 0x0074AB85);  // 0074AB80 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0074AB85 add esp, 0x08
    Push(c, 0x81E5E0u);  // 0074AB88 push 0x81E5E0
    c.ecx = c.esp + 0x14u;  // 0074AB8D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0074AB96);  // 0074AB91 call 0x0011EB50
    Push(c, 0x1u);  // 0074AB96 push 0x01
    Push(c, 0x0u);  // 0074AB98 push 0x00
    Push(c, 0x0u);  // 0074AB9A push 0x00
    c.eax = c.esp + 0x1Cu;  // 0074AB9C lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0074ABA0 push 0xD786B4C
    Push(c, c.eax);  // 0074ABA5 push eax
    W32(c.esp + 0x30u, 0x6u);  // 0074ABA6 mov dword ptr [esp+0x30], 0x06
    CallAt(c, R32(0x9221C4u), 0x0074ABB4);  // 0074ABAE call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0074ABB4 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0074ABB7 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 0074ABBB mov esi, eax
    W32(c.esp + 0x1Cu, c.ebp);  // 0074ABBD mov [esp+0x1C], ebp
    CallAt(c, 0x0011D640, 0x0074ABC6);  // 0074ABC1 call 0x0011D640
    Push(c, c.esi);  // 0074ABC6 push esi
    CallAt(c, R32(0x922214u), 0x0074ABCD);  // 0074ABC7 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0074ABCD add esp, 0x04
    if (c.eax != 0) {  // 0074ABD2 jz 0x0074ABEB
        c.eax = 0xE2A210CFu;  // 0074ABD4 mov eax, 0xE2A210CF
        Push(c, c.eax);  // 0074ABD9 push eax
        Push(c, c.ecx);  // 0074ABDA push ecx
        c.eax = c.esp;  // 0074ABDB mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 0074ABDD mov [esp+0x18], esp
        W32(c.eax, c.esi);  // 0074ABE1 mov [eax], esi
        CallAt(c, 0x0011E570, 0x0074ABE8);  // 0074ABE3 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 0074ABE8 add esp, 0x08
    }
    c.eax = R32(0x922030u);  // 0074ABEB mov eax, [0x00922030]
    if (c.eax != 0) {  // 0074ABF2 jz 0x0074ABF9
        c.eax = c.eax + 0x4u;  // 0074ABF4 add eax, 0x04
        goto loc_0074ABFB;  // 0074ABF7 jmp 0x0074ABFB
    }
    c.eax = 0u;  // 0074ABF9 xor eax, eax
loc_0074ABFB:
    c.eax = R32(c.eax);  // 0074ABFB mov eax, [eax]
    Push(c, 0x42F9BDE5u);  // 0074ABFD push 0x42F9BDE5
    Push(c, c.eax);  // 0074AC02 push eax
    CallAt(c, R32(0x9221A4u), 0x0074AC09);  // 0074AC03 call [0x009221A4]
    c.eax = R32(0x922030u);  // 0074AC09 mov eax, [0x00922030]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x958u)));  // 0074AC0E mov cl, byte ptr [eax+0x958]
    c.esp = c.esp + 0x8u;  // 0074AC14 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) {  // 0074AC19 jnz 0x0074AC3A
        c.edx = R32(c.eax + 0x4u);  // 0074AC1B mov edx, [eax+0x04]
        c.ecx = 0x99535DCFu;  // 0074AC1E mov ecx, 0x99535DCF
        Push(c, c.ecx);  // 0074AC23 push ecx
        Push(c, c.ecx);  // 0074AC24 push ecx
        c.ecx = c.esp;  // 0074AC25 mov ecx, esp
        W32(c.esp + 0x18u, c.esp);  // 0074AC27 mov [esp+0x18], esp
        W32(c.ecx, c.edx);  // 0074AC2B mov [ecx], edx
        CallAt(c, 0x0011E570, 0x0074AC32);  // 0074AC2D call 0x0011E570
        c.eax = R32(0x922030u);  // 0074AC32 mov eax, [0x00922030]
        c.esp = c.esp + 0x8u;  // 0074AC37 add esp, 0x08
    }
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x90Cu)));  // 0074AC3A mov cl, byte ptr [eax+0x90C]
    if ((c.ecx & 0xFF) == 0) {  // 0074AC42 jnz 0x0074AC8A
        Push(c, 0x81EE6Cu);  // 0074AC44 push 0x81EE6C
        c.ecx = c.esp + 0x14u;  // 0074AC49 lea ecx, [esp+0x14]
        CallAt(c, 0x0011EB50, 0x0074AC52);  // 0074AC4D call 0x0011EB50
        c.eax = R32(0x922030u);  // 0074AC52 mov eax, [0x00922030]
        c.eax = R32(c.eax + 0x848u);  // 0074AC57 mov eax, [eax+0x848]
        Push(c, 0x0u);  // 0074AC5D push 0x00
        Push(c, 0x0u);  // 0074AC5F push 0x00
        c.ecx = c.esp + 0x18u;  // 0074AC61 lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 0074AC65 push ecx
        Push(c, c.eax);  // 0074AC66 push eax
        W32(c.esp + 0x2Cu, 0x7u);  // 0074AC67 mov dword ptr [esp+0x2C], 0x07
        CallAt(c, R32(0x92220Cu), 0x0074AC75);  // 0074AC6F call [0x0092220C]
        c.esp = c.esp + 0x10u;  // 0074AC75 add esp, 0x10
        c.ecx = c.esp + 0x10u;  // 0074AC78 lea ecx, [esp+0x10]
        W32(c.esp + 0x1Cu, c.ebp);  // 0074AC7C mov [esp+0x1C], ebp
        CallAt(c, 0x0011D640, 0x0074AC85);  // 0074AC80 call 0x0011D640
        c.eax = R32(0x922030u);  // 0074AC85 mov eax, [0x00922030]
    }
    if (c.eax != 0) {  // 0074AC8C jz 0x0074AC93
        c.eax = c.eax + 0x4u;  // 0074AC8E add eax, 0x04
        goto loc_0074AC95;  // 0074AC91 jmp 0x0074AC95
    }
    c.eax = 0u;  // 0074AC93 xor eax, eax
loc_0074AC95:
    c.esi = R32(c.eax);  // 0074AC95 mov esi, [eax]
    Push(c, 0xCu);  // 0074AC97 push 0x0C
    CallAt(c, R32(0x922928u), 0x0074AC9F);  // 0074AC99 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0074AC9F add esp, 0x04
    if (c.eax != 0) {  // 0074ACA4 jz 0x0074ACB8
        W32(c.eax, 0x7F5BA0u);  // 0074ACA6 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x743610u);  // 0074ACAC mov dword ptr [eax+0x04], 0x743610
        W32(c.eax + 0x8u, c.esi);  // 0074ACB3 mov [eax+0x08], esi
        goto loc_0074ACBA;  // 0074ACB6 jmp 0x0074ACBA
    }
    c.eax = 0u;  // 0074ACB8 xor eax, eax
loc_0074ACBA:
    Push(c, 0x0u);  // 0074ACBA push 0x00
    Push(c, c.eax);  // 0074ACBC push eax
    Push(c, c.esi);  // 0074ACBD push esi
    Push(c, 0x0u);  // 0074ACBE push 0x00
    Push(c, 0x0u);  // 0074ACC0 push 0x00
    Push(c, 0x0u);  // 0074ACC2 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0074ACCA);  // 0074ACC4 call [0x0092216C]
    c.ecx = R32(c.esp + 0x2Cu);  // 0074ACCA mov ecx, [esp+0x2C]
    c.esp = c.esp + 0x18u;  // 0074ACCE add esp, 0x18
    c.esi = Pop(c);  // 0074ACD1 pop esi
    W32(c.fs_base, c.ecx);  // 0074ACD2 mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 0074ACD9 pop ebp
    c.esp = c.esp + 0x18u;  // 0074ACDA add esp, 0x18
    return Ret(c);  // 0074ACDD ret
}

// BroLvl_eiledorf__right_nb_approach_WaitTill_74CEB0 (0074CEB0): a piece of Bro_eilendorf__right_nb_approach (+0x80); the texts left_nb_effect, lb_down_germans2, targetname, nb_left_chain1, pgm589, pgm453, nb_left_germans1, nb_left_chain2; calls ScriptString_FromText, Scr_StartThread_ent_str_f_ORAN, ScriptString_Release, Scr_WaitTill, BroLvl_eiledorf_DamageAliveInArray, BroLvl_eiledorf_GetEntArray_PtrVector_Assign_PROLOGUE_45C270_7497F0; the script interface's 0x9221CC, 0x922618, 0x922688, 0x9221A4; an SEH frame
void BroLvl_eiledorf__right_nb_approach_WaitTill_74CEB0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 0074CEB0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0074CEB6 push 0xFFFFFFFF
    Push(c, 0x3667F4u);  // 0074CEB8 push 0x3667F4
    Push(c, c.eax);  // 0074CEBD push eax
    W32(c.fs_base, c.esp);  // 0074CEBE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 0074CEC5 sub esp, 0x18
    Push(c, c.ebx);  // 0074CEC8 push ebx
    Push(c, c.ebp);  // 0074CEC9 push ebp
    Push(c, c.esi);  // 0074CECA push esi
    c.esi = R32(0x922030u);  // 0074CECB mov esi, [0x00922030]
    c.ebp = 0u;  // 0074CED1 xor ebp, ebp
    ua = c.esi; ub = c.ebp;
    Push(c, c.edi);  // 0074CED5 push edi
    if (ua != ub) {  // 0074CED6 jz 0x0074CEDD
        c.esi = c.esi + 0x4u;  // 0074CED8 add esi, 0x04
        goto loc_0074CEDF;  // 0074CEDB jmp 0x0074CEDF
    }
    c.esi = 0u;  // 0074CEDD xor esi, esi
loc_0074CEDF:
    Push(c, 0x81F538u);  // 0074CEDF push 0x81F538
    c.ecx = c.esp + 0x18u;  // 0074CEE4 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0074CEED);  // 0074CEE8 call 0x0011EB50
    c.edx = R32(c.esi);  // 0074CEED mov edx, [esi]
    c.ecx = c.esp + 0x18u;  // 0074CEEF lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0074CEF3 push ecx
    Push(c, c.eax);  // 0074CEF4 push eax
    Push(c, c.ecx);  // 0074CEF5 push ecx
    c.eax = c.esp;  // 0074CEF6 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0074CEF8 mov [esp+0x1C], esp
    Push(c, 0x749CD0u);  // 0074CEFC push 0x749CD0
    Push(c, c.ebp);  // 0074CF01 push ebp
    Push(c, c.ebp);  // 0074CF02 push ebp
    Push(c, c.ebp);  // 0074CF03 push ebp
    Push(c, c.ebp);  // 0074CF04 push ebp
    W32(c.esp + 0x50u, c.ebp);  // 0074CF05 mov [esp+0x50], ebp
    W32(c.esp + 0x38u, 0x862AA7E3u);  // 0074CF09 mov dword ptr [esp+0x38], 0x862AA7E3
    W32(c.eax, c.edx);  // 0074CF11 mov [eax], edx
    CallAt(c, 0x004B0850, 0x0074CF18);  // 0074CF13 call 0x004B0850
    c.edi = c.edi | 0xFFFFFFFFu;  // 0074CF18 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x20u;  // 0074CF1B add esp, 0x20
    c.ecx = c.esp + 0x14u;  // 0074CF1E lea ecx, [esp+0x14]
    W32(c.esp + 0x30u, c.edi);  // 0074CF22 mov [esp+0x30], edi
    CallAt(c, 0x0011D640, 0x0074CF2B);  // 0074CF26 call 0x0011D640
    c.eax = R32(0x922030u);  // 0074CF2B mov eax, [0x00922030]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x961u)));  // 0074CF30 mov cl, byte ptr [eax+0x961]
    if ((c.ecx & 0xFF) == 0) {  // 0074CF38 jnz 0x0074CF54
        c.eax = R32(c.eax + 0x4u);  // 0074CF3A mov eax, [eax+0x04]
        c.ecx = 0x89216D97u;  // 0074CF3D mov ecx, 0x89216D97
        Push(c, c.ecx);  // 0074CF42 push ecx
        Push(c, c.ecx);  // 0074CF43 push ecx
        c.ecx = c.esp;  // 0074CF44 mov ecx, esp
        W32(c.esp + 0x20u, c.esp);  // 0074CF46 mov [esp+0x20], esp
        W32(c.ecx, c.eax);  // 0074CF4A mov [ecx], eax
        CallAt(c, 0x0011E570, 0x0074CF51);  // 0074CF4C call 0x0011E570
        c.esp = c.esp + 0x8u;  // 0074CF51 add esp, 0x08
    }
    Push(c, c.ecx);  // 0074CF54 push ecx
    c.ecx = c.esp;  // 0074CF55 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0074CF57 mov [esp+0x1C], esp
    Push(c, 0x81F524u);  // 0074CF5B push 0x81F524
    CallAt(c, 0x0011EB50, 0x0074CF65);  // 0074CF60 call 0x0011EB50
    CallAt(c, 0x00749AE0, 0x0074CF6A);  // 0074CF65 call 0x00749AE0
    c.eax = R32(0x922030u);  // 0074CF6A mov eax, [0x00922030]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x84Du)));  // 0074CF6F mov cl, byte ptr [eax+0x84D]
    c.esp = c.esp + 0x4u;  // 0074CF75 add esp, 0x04
    if ((c.ecx & 0xFF) != 0) {  // 0074CF7A jz 0x0074CF9B
        c.edx = R32(c.eax + 0x4u);  // 0074CF7C mov edx, [eax+0x04]
        c.ecx = 0x52DF95E0u;  // 0074CF7F mov ecx, 0x52DF95E0
        Push(c, c.ecx);  // 0074CF84 push ecx
        Push(c, c.ecx);  // 0074CF85 push ecx
        c.ecx = c.esp;  // 0074CF86 mov ecx, esp
        W32(c.esp + 0x20u, c.esp);  // 0074CF88 mov [esp+0x20], esp
        W32(c.ecx, c.edx);  // 0074CF8C mov [ecx], edx
        CallAt(c, 0x0011E570, 0x0074CF93);  // 0074CF8E call 0x0011E570
        c.eax = R32(0x922030u);  // 0074CF93 mov eax, [0x00922030]
        c.esp = c.esp + 0x8u;  // 0074CF98 add esp, 0x08
    }
    Push(c, 0x82DDA8u);  // 0074CF9B push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 0074CFA0 lea ecx, [esp+0x1C]
    W8(c.eax + 0x84Du, uint8_t(0x1u));  // 0074CFA4 mov byte ptr [eax+0x84D], 0x01
    CallAt(c, 0x0011EB50, 0x0074CFB0);  // 0074CFAB call 0x0011EB50
    Push(c, 0x81F514u);  // 0074CFB0 push 0x81F514
    c.ecx = c.esp + 0x18u;  // 0074CFB5 lea ecx, [esp+0x18]
    W32(c.esp + 0x34u, 0x1u);  // 0074CFB9 mov dword ptr [esp+0x34], 0x01
    CallAt(c, 0x0011EB50, 0x0074CFC6);  // 0074CFC1 call 0x0011EB50
    Push(c, c.ebp);  // 0074CFC6 push ebp
    Push(c, c.ebp);  // 0074CFC7 push ebp
    c.eax = c.esp + 0x20u;  // 0074CFC8 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0074CFCC push eax
    c.ecx = c.esp + 0x20u;  // 0074CFCD lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0074CFD1 push ecx
    W8(c.esp + 0x40u, uint8_t(0x2u));  // 0074CFD2 mov byte ptr [esp+0x40], 0x02
    CallAt(c, R32(0x9221CCu), 0x0074CFDD);  // 0074CFD7 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0074CFDD add esp, 0x10
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x10u, c.eax);  // 0074CFE2 mov [esp+0x10], eax
    if (ua == ub) {  // 0074CFE6 jnz 0x0074CFEC
        W32(c.esp + 0x10u, c.ebp);  // 0074CFE8 mov [esp+0x10], ebp
    }
    c.eax = R32(0x922044u);  // 0074CFEC mov eax, [0x00922044]
    c.edx = c.esp + 0x10u;  // 0074CFF1 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0074CFF5 push edx
    Push(c, c.eax);  // 0074CFF6 push eax
    CallAt(c, R32(0x922618u), 0x0074CFFD);  // 0074CFF7 call [0x00922618]
    c.esp = c.esp + 0x8u;  // 0074CFFD add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0074D000 lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 0074D004 mov byte ptr [esp+0x30], 0x01
    CallAt(c, 0x0011D640, 0x0074D00E);  // 0074D009 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 0074D00E lea ecx, [esp+0x18]
    W32(c.esp + 0x30u, c.edi);  // 0074D012 mov [esp+0x30], edi
    CallAt(c, 0x0011D640, 0x0074D01B);  // 0074D016 call 0x0011D640
    Push(c, 0x82DDA8u);  // 0074D01B push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0074D020 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0074D029);  // 0074D024 call 0x0011EB50
    c.ebx = 0x3u;  // 0074D029 mov ebx, 0x03
    Push(c, 0x81F50Cu);  // 0074D02E push 0x81F50C
    c.ecx = c.esp + 0x18u;  // 0074D033 lea ecx, [esp+0x18]
    W32(c.esp + 0x34u, c.ebx);  // 0074D037 mov [esp+0x34], ebx
    CallAt(c, 0x0011EB50, 0x0074D040);  // 0074D03B call 0x0011EB50
    Push(c, c.ebp);  // 0074D040 push ebp
    Push(c, c.ebp);  // 0074D041 push ebp
    c.ecx = c.esp + 0x18u;  // 0074D042 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0074D046 push ecx
    c.edx = c.esp + 0x20u;  // 0074D047 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0074D04B push edx
    W8(c.esp + 0x40u, uint8_t(0x4u));  // 0074D04C mov byte ptr [esp+0x40], 0x04
    CallAt(c, R32(0x9221CCu), 0x0074D057);  // 0074D051 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0074D057 add esp, 0x10
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x18u, c.eax);  // 0074D05C mov [esp+0x18], eax
    if (ua == ub) {  // 0074D060 jnz 0x0074D066
        W32(c.esp + 0x18u, c.ebp);  // 0074D062 mov [esp+0x18], ebp
    }
    c.eax = R32(0x922030u);  // 0074D066 mov eax, [0x00922030]
    c.eax = R32(c.eax + 0x848u);  // 0074D06B mov eax, [eax+0x848]
    c.ecx = c.esp + 0x18u;  // 0074D071 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0074D075 push ecx
    Push(c, c.eax);  // 0074D076 push eax
    CallAt(c, R32(0x922688u), 0x0074D07D);  // 0074D077 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0074D07D add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0074D080 lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 0074D084 mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x0074D08D);  // 0074D088 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0074D08D lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, c.edi);  // 0074D091 mov [esp+0x30], edi
    CallAt(c, 0x0011D640, 0x0074D09A);  // 0074D095 call 0x0011D640
    Push(c, 0x82DDA8u);  // 0074D09A push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0074D09F lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0074D0A8);  // 0074D0A3 call 0x0011EB50
    c.ebx = 0x5u;  // 0074D0A8 mov ebx, 0x05
    Push(c, 0x81F504u);  // 0074D0AD push 0x81F504
    c.ecx = c.esp + 0x18u;  // 0074D0B2 lea ecx, [esp+0x18]
    W32(c.esp + 0x34u, c.ebx);  // 0074D0B6 mov [esp+0x34], ebx
    CallAt(c, 0x0011EB50, 0x0074D0BF);  // 0074D0BA call 0x0011EB50
    Push(c, c.ebp);  // 0074D0BF push ebp
    Push(c, c.ebp);  // 0074D0C0 push ebp
    c.edx = c.esp + 0x18u;  // 0074D0C1 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0074D0C5 push edx
    c.eax = c.esp + 0x20u;  // 0074D0C6 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0074D0CA push eax
    W8(c.esp + 0x40u, uint8_t(0x6u));  // 0074D0CB mov byte ptr [esp+0x40], 0x06
    CallAt(c, R32(0x9221CCu), 0x0074D0D6);  // 0074D0D0 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0074D0D6 add esp, 0x10
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x18u, c.eax);  // 0074D0DB mov [esp+0x18], eax
    if (ua == ub) {  // 0074D0DF jnz 0x0074D0E5
        W32(c.esp + 0x18u, c.ebp);  // 0074D0E1 mov [esp+0x18], ebp
    }
    c.ecx = R32(0x922030u);  // 0074D0E5 mov ecx, [0x00922030]
    c.eax = R32(c.ecx + 0x908u);  // 0074D0EB mov eax, [ecx+0x908]
    c.edx = c.esp + 0x18u;  // 0074D0F1 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0074D0F5 push edx
    Push(c, c.eax);  // 0074D0F6 push eax
    CallAt(c, R32(0x922688u), 0x0074D0FD);  // 0074D0F7 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0074D0FD add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0074D100 lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 0074D104 mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x0074D10D);  // 0074D108 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0074D10D lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, c.edi);  // 0074D111 mov [esp+0x30], edi
    CallAt(c, 0x0011D640, 0x0074D11A);  // 0074D115 call 0x0011D640
    c.eax = R32(0x922030u);  // 0074D11A mov eax, [0x00922030]
    if (c.eax != c.ebp) {  // 0074D121 jz 0x0074D128
        c.esi = c.eax + 0x4u;  // 0074D123 lea esi, [eax+0x04]
        goto loc_0074D12A;  // 0074D126 jmp 0x0074D12A
    }
    c.esi = 0u;  // 0074D128 xor esi, esi
loc_0074D12A:
    c.eax = 0x51F48248u;  // 0074D12A mov eax, 0x51F48248
    Push(c, c.eax);  // 0074D12F push eax
    Push(c, c.ecx);  // 0074D130 push ecx
    W32(c.esp + 0x20u, c.esp);  // 0074D131 mov [esp+0x20], esp
    c.eax = c.esp;  // 0074D135 mov eax, esp
    Push(c, c.ecx);  // 0074D137 push ecx
    c.ecx = c.esp;  // 0074D138 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 0074D13A mov [esp+0x24], esp
    Push(c, 0x81F4F0u);  // 0074D13E push 0x81F4F0
    W32(c.eax, 0x2u);  // 0074D143 mov dword ptr [eax], 0x02
    CallAt(c, 0x0011EB50, 0x0074D14E);  // 0074D149 call 0x0011EB50
    Push(c, c.ecx);  // 0074D14E push ecx
    c.ecx = R32(c.esi);  // 0074D14F mov ecx, [esi]
    c.eax = c.esp;  // 0074D151 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0074D153 mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 0074D157 mov [eax], ecx
    CallAt(c, 0x007497F0, 0x0074D15E);  // 0074D159 call 0x007497F0
    c.edx = R32(0x922030u);  // 0074D15E mov edx, [0x00922030]
    W8(c.edx + 0x84Du, uint8_t(0x0u));  // 0074D164 mov byte ptr [edx+0x84D], 0x00
    c.eax = R32(0x922030u);  // 0074D16B mov eax, [0x00922030]
    c.esp = c.esp + 0x10u;  // 0074D170 add esp, 0x10
    if (c.eax != c.ebp) {  // 0074D175 jz 0x0074D17C
        c.eax = c.eax + 0x4u;  // 0074D177 add eax, 0x04
        goto loc_0074D17E;  // 0074D17A jmp 0x0074D17E
    }
    c.eax = 0u;  // 0074D17C xor eax, eax
loc_0074D17E:
    c.eax = R32(c.eax);  // 0074D17E mov eax, [eax]
    Push(c, 0x52DF95E0u);  // 0074D180 push 0x52DF95E0
    Push(c, c.eax);  // 0074D185 push eax
    CallAt(c, R32(0x9221A4u), 0x0074D18C);  // 0074D186 call [0x009221A4]
    c.eax = R32(0x922030u);  // 0074D18C mov eax, [0x00922030]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x8FCu)));  // 0074D191 mov cl, byte ptr [eax+0x8FC]
    c.esp = c.esp + 0x8u;  // 0074D197 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) {  // 0074D19C jnz 0x0074D1BD
        c.eax = R32(c.eax + 0x4u);  // 0074D19E mov eax, [eax+0x04]
        c.ecx = 0x242DB2C3u;  // 0074D1A1 mov ecx, 0x242DB2C3
        Push(c, c.ecx);  // 0074D1A6 push ecx
        Push(c, c.ecx);  // 0074D1A7 push ecx
        c.ecx = c.esp;  // 0074D1A8 mov ecx, esp
        W32(c.esp + 0x20u, c.esp);  // 0074D1AA mov [esp+0x20], esp
        W32(c.ecx, c.eax);  // 0074D1AE mov [ecx], eax
        CallAt(c, 0x0011E570, 0x0074D1B5);  // 0074D1B0 call 0x0011E570
        c.eax = R32(0x922030u);  // 0074D1B5 mov eax, [0x00922030]
        c.esp = c.esp + 0x8u;  // 0074D1BA add esp, 0x08
    }
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x84Du)));  // 0074D1BD mov cl, byte ptr [eax+0x84D]
    if ((c.ecx & 0xFF) != 0) {  // 0074D1C5 jz 0x0074D1E6
        c.edx = R32(c.eax + 0x4u);  // 0074D1C7 mov edx, [eax+0x04]
        c.ecx = 0x52DF95E0u;  // 0074D1CA mov ecx, 0x52DF95E0
        Push(c, c.ecx);  // 0074D1CF push ecx
        Push(c, c.ecx);  // 0074D1D0 push ecx
        c.ecx = c.esp;  // 0074D1D1 mov ecx, esp
        W32(c.esp + 0x20u, c.esp);  // 0074D1D3 mov [esp+0x20], esp
        W32(c.ecx, c.edx);  // 0074D1D7 mov [ecx], edx
        CallAt(c, 0x0011E570, 0x0074D1DE);  // 0074D1D9 call 0x0011E570
        c.eax = R32(0x922030u);  // 0074D1DE mov eax, [0x00922030]
        c.esp = c.esp + 0x8u;  // 0074D1E3 add esp, 0x08
    }
    Push(c, 0x82DDA8u);  // 0074D1E6 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0074D1EB lea ecx, [esp+0x14]
    W8(c.eax + 0x84Du, uint8_t(0x1u));  // 0074D1EF mov byte ptr [eax+0x84D], 0x01
    CallAt(c, 0x0011EB50, 0x0074D1FB);  // 0074D1F6 call 0x0011EB50
    c.ebx = 0x7u;  // 0074D1FB mov ebx, 0x07
    Push(c, 0x81F4E0u);  // 0074D200 push 0x81F4E0
    c.ecx = c.esp + 0x18u;  // 0074D205 lea ecx, [esp+0x18]
    W32(c.esp + 0x34u, c.ebx);  // 0074D209 mov [esp+0x34], ebx
    CallAt(c, 0x0011EB50, 0x0074D212);  // 0074D20D call 0x0011EB50
    Push(c, c.ebp);  // 0074D212 push ebp
    Push(c, c.ebp);  // 0074D213 push ebp
    c.eax = c.esp + 0x18u;  // 0074D214 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0074D218 push eax
    c.ecx = c.esp + 0x20u;  // 0074D219 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0074D21D push ecx
    W8(c.esp + 0x40u, uint8_t(0x8u));  // 0074D21E mov byte ptr [esp+0x40], 0x08
    CallAt(c, R32(0x9221CCu), 0x0074D229);  // 0074D223 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0074D229 add esp, 0x10
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x18u, c.eax);  // 0074D22E mov [esp+0x18], eax
    if (ua == ub) {  // 0074D232 jnz 0x0074D238
        W32(c.esp + 0x18u, c.ebp);  // 0074D234 mov [esp+0x18], ebp
    }
    c.eax = R32(0x922044u);  // 0074D238 mov eax, [0x00922044]
    c.edx = c.esp + 0x18u;  // 0074D23D lea edx, [esp+0x18]
    Push(c, c.edx);  // 0074D241 push edx
    Push(c, c.eax);  // 0074D242 push eax
    CallAt(c, R32(0x922618u), 0x0074D249);  // 0074D243 call [0x00922618]
    c.esp = c.esp + 0x8u;  // 0074D249 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0074D24C lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 0074D250 mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x0074D259);  // 0074D254 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0074D259 lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, c.edi);  // 0074D25D mov [esp+0x30], edi
    CallAt(c, 0x0011D640, 0x0074D266);  // 0074D261 call 0x0011D640
    Push(c, 0x82DDA8u);  // 0074D266 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0074D26B lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0074D274);  // 0074D26F call 0x0011EB50
    c.ebx = 0x9u;  // 0074D274 mov ebx, 0x09
    Push(c, 0x81F50Cu);  // 0074D279 push 0x81F50C
    c.ecx = c.esp + 0x18u;  // 0074D27E lea ecx, [esp+0x18]
    W32(c.esp + 0x34u, c.ebx);  // 0074D282 mov [esp+0x34], ebx
    CallAt(c, 0x0011EB50, 0x0074D28B);  // 0074D286 call 0x0011EB50
    Push(c, c.ebp);  // 0074D28B push ebp
    Push(c, c.ebp);  // 0074D28C push ebp
    c.ecx = c.esp + 0x18u;  // 0074D28D lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0074D291 push ecx
    c.edx = c.esp + 0x20u;  // 0074D292 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0074D296 push edx
    W8(c.esp + 0x40u, uint8_t(0xAu));  // 0074D297 mov byte ptr [esp+0x40], 0x0A
    CallAt(c, R32(0x9221CCu), 0x0074D2A2);  // 0074D29C call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0074D2A2 add esp, 0x10
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x18u, c.eax);  // 0074D2A7 mov [esp+0x18], eax
    if (ua == ub) {  // 0074D2AB jnz 0x0074D2B1
        W32(c.esp + 0x18u, c.ebp);  // 0074D2AD mov [esp+0x18], ebp
    }
    c.eax = R32(0x922030u);  // 0074D2B1 mov eax, [0x00922030]
    c.eax = R32(c.eax + 0x848u);  // 0074D2B6 mov eax, [eax+0x848]
    c.ecx = c.esp + 0x18u;  // 0074D2BC lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0074D2C0 push ecx
    Push(c, c.eax);  // 0074D2C1 push eax
    CallAt(c, R32(0x922688u), 0x0074D2C8);  // 0074D2C2 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0074D2C8 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0074D2CB lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 0074D2CF mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x0074D2D8);  // 0074D2D3 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0074D2D8 lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, c.edi);  // 0074D2DC mov [esp+0x30], edi
    CallAt(c, 0x0011D640, 0x0074D2E5);  // 0074D2E0 call 0x0011D640
    Push(c, 0x82DDA8u);  // 0074D2E5 push 0x82DDA8
    c.ecx = c.esp + 0x28u;  // 0074D2EA lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x0074D2F3);  // 0074D2EE call 0x0011EB50
    c.ebx = 0xBu;  // 0074D2F3 mov ebx, 0x0B
    Push(c, 0x81F504u);  // 0074D2F8 push 0x81F504
    c.ecx = c.esp + 0x24u;  // 0074D2FD lea ecx, [esp+0x24]
    W32(c.esp + 0x34u, c.ebx);  // 0074D301 mov [esp+0x34], ebx
    CallAt(c, 0x0011EB50, 0x0074D30A);  // 0074D305 call 0x0011EB50
    Push(c, c.ebp);  // 0074D30A push ebp
    Push(c, c.ebp);  // 0074D30B push ebp
    c.edx = c.esp + 0x2Cu;  // 0074D30C lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0074D310 push edx
    c.eax = c.esp + 0x2Cu;  // 0074D311 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 0074D315 push eax
    W8(c.esp + 0x40u, uint8_t(0xCu));  // 0074D316 mov byte ptr [esp+0x40], 0x0C
    CallAt(c, R32(0x9221CCu), 0x0074D321);  // 0074D31B call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0074D321 add esp, 0x10
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x1Cu, c.eax);  // 0074D326 mov [esp+0x1C], eax
    if (ua == ub) {  // 0074D32A jnz 0x0074D330
        W32(c.esp + 0x1Cu, c.ebp);  // 0074D32C mov [esp+0x1C], ebp
    }
    c.ecx = R32(0x922030u);  // 0074D330 mov ecx, [0x00922030]
    c.eax = R32(c.ecx + 0x908u);  // 0074D336 mov eax, [ecx+0x908]
    c.edx = c.esp + 0x1Cu;  // 0074D33C lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0074D340 push edx
    Push(c, c.eax);  // 0074D341 push eax
    CallAt(c, R32(0x922688u), 0x0074D348);  // 0074D342 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0074D348 add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 0074D34B lea ecx, [esp+0x20]
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 0074D34F mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x0074D358);  // 0074D353 call 0x0011D640
    c.ecx = c.esp + 0x24u;  // 0074D358 lea ecx, [esp+0x24]
    W32(c.esp + 0x30u, c.edi);  // 0074D35C mov [esp+0x30], edi
    CallAt(c, 0x0011D640, 0x0074D365);  // 0074D360 call 0x0011D640
    c.eax = R32(0x922030u);  // 0074D365 mov eax, [0x00922030]
    if (c.eax != c.ebp) {  // 0074D36C jz 0x0074D373
        c.esi = c.eax + 0x4u;  // 0074D36E lea esi, [eax+0x04]
        goto loc_0074D375;  // 0074D371 jmp 0x0074D375
    }
    c.esi = 0u;  // 0074D373 xor esi, esi
loc_0074D375:
    c.eax = 0x51F48248u;  // 0074D375 mov eax, 0x51F48248
    Push(c, c.eax);  // 0074D37A push eax
    Push(c, c.ecx);  // 0074D37B push ecx
    W32(c.esp + 0x20u, c.esp);  // 0074D37C mov [esp+0x20], esp
    c.eax = c.esp;  // 0074D380 mov eax, esp
    Push(c, c.ecx);  // 0074D382 push ecx
    c.ecx = c.esp;  // 0074D383 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 0074D385 mov [esp+0x24], esp
    Push(c, 0x81F4F0u);  // 0074D389 push 0x81F4F0
    W32(c.eax, 0x2u);  // 0074D38E mov dword ptr [eax], 0x02
    CallAt(c, 0x0011EB50, 0x0074D399);  // 0074D394 call 0x0011EB50
    Push(c, c.ecx);  // 0074D399 push ecx
    c.ecx = R32(c.esi);  // 0074D39A mov ecx, [esi]
    c.eax = c.esp;  // 0074D39C mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0074D39E mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 0074D3A2 mov [eax], ecx
    CallAt(c, 0x007497F0, 0x0074D3A9);  // 0074D3A4 call 0x007497F0
    c.edx = R32(0x922030u);  // 0074D3A9 mov edx, [0x00922030]
    W8(c.edx + 0x84Du, uint8_t(0x0u));  // 0074D3AF mov byte ptr [edx+0x84D], 0x00
    c.eax = R32(0x922030u);  // 0074D3B6 mov eax, [0x00922030]
    c.ecx = R32(c.eax + 0x4u);  // 0074D3BB mov ecx, [eax+0x04]
    Push(c, 0x52DF95E0u);  // 0074D3BE push 0x52DF95E0
    Push(c, c.ecx);  // 0074D3C3 push ecx
    CallAt(c, R32(0x9221A4u), 0x0074D3CA);  // 0074D3C4 call [0x009221A4]
    c.ecx = R32(c.esp + 0x40u);  // 0074D3CA mov ecx, [esp+0x40]
    c.esp = c.esp + 0x18u;  // 0074D3CE add esp, 0x18
    c.edi = Pop(c);  // 0074D3D1 pop edi
    c.esi = Pop(c);  // 0074D3D2 pop esi
    c.ebp = Pop(c);  // 0074D3D3 pop ebp
    W32(c.fs_base, c.ecx);  // 0074D3D4 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0074D3DB pop ebx
    c.esp = c.esp + 0x24u;  // 0074D3DC add esp, 0x24
    return Ret(c);  // 0074D3DF ret
}

// BroLvl_eiledorf_Outro_WaitTill_74E870 (0074E870): the texts script_origin, outro_stand_spot, outro_left_speaker, outro_right_speaker, EIL_E20_L, EIL_E20_R, eil_end, FADEOUT; calls ScriptString_FromText, ScriptString_Release, Scr_WaitTill, Scr_AddThreadImport, BroLvl_eiledorf_AxisDamageAll, ScrVec_Call22B20, BroLvl_eilendorf_SetLod0Characters_2, Scr_StartThread_ent_f_b_b_TROINA, Scr_Wait, ScrWait_NotifyName, BroLvl_eiledorf_WaitFrames_7429F0; the script interface's 0x922B20, 0x9222F0, 0x9224FC, 0x922828, 0x922824, 0x922820, 0x922928, 0x92216C, 0x922214, 0x9221C4, 0x922794, 0x9227D0, 0x922E0C, 0x9221E4, 0x922A30, 0x9221EC, 0x922A34, 0x9221A4; an SEH frame
void BroLvl_eiledorf_Outro_WaitTill_74E870(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0074E870 push 0xFFFFFFFF
    Push(c, 0x366972u);  // 0074E872 push 0x366972
    c.eax = R32(c.fs_base);  // 0074E877 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0074E87D push eax
    W32(c.fs_base, c.esp);  // 0074E87E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 0074E885 sub esp, 0x28
    Push(c, c.ebx);  // 0074E888 push ebx
    Push(c, c.ebp);  // 0074E889 push ebp
    Push(c, c.esi);  // 0074E88A push esi
    Push(c, c.edi);  // 0074E88B push edi
    Push(c, 0x83AB88u);  // 0074E88C push 0x83AB88
    c.ecx = c.esp + 0x18u;  // 0074E891 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0074E89A);  // 0074E895 call 0x0011EB50
    c.eax = R32(0x922044u);  // 0074E89A mov eax, [0x00922044]
    Push(c, c.eax);  // 0074E89F push eax
    c.ecx = c.esp + 0x30u;  // 0074E8A0 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0074E8A4 push ecx
    W32(c.esp + 0x48u, 0x0u);  // 0074E8A5 mov dword ptr [esp+0x48], 0x00
    CallAt(c, R32(0x922B20u), 0x0074E8B3);  // 0074E8AD call [0x00922B20]
    c.edx = R32(c.eax);  // 0074E8B3 mov edx, [eax]
    W32(c.esp + 0x28u, c.edx);  // 0074E8B5 mov [esp+0x28], edx
    c.ecx = R32(c.eax + 0x4u);  // 0074E8B9 mov ecx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.ecx);  // 0074E8BC mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x8u);  // 0074E8C0 mov edx, [eax+0x08]
    Push(c, 0x0u);  // 0074E8C3 push 0x00
    c.eax = c.esp + 0x2Cu;  // 0074E8C5 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 0074E8C9 push eax
    c.ecx = c.esp + 0x24u;  // 0074E8CA lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0074E8CE push ecx
    W32(c.esp + 0x3Cu, c.edx);  // 0074E8CF mov [esp+0x3C], edx
    CallAt(c, R32(0x9222F0u), 0x0074E8D9);  // 0074E8D3 call [0x009222F0]
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 0074E8D9 or ebx, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 0074E8DC add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0074E8DF lea ecx, [esp+0x14]
    c.edi = c.eax;  // 0074E8E3 mov edi, eax
    W32(c.esp + 0x40u, c.ebx);  // 0074E8E5 mov [esp+0x40], ebx
    CallAt(c, 0x0011D640, 0x0074E8EE);  // 0074E8E9 call 0x0011D640
    c.edx = R32(0x922044u);  // 0074E8EE mov edx, [0x00922044]
    Push(c, c.edi);  // 0074E8F4 push edi
    Push(c, c.edx);  // 0074E8F5 push edx
    CallAt(c, R32(0x9224FCu), 0x0074E8FC);  // 0074E8F6 call [0x009224FC]
    c.eax = R32(0x922044u);  // 0074E8FC mov eax, [0x00922044]
    Push(c, 0x0u);  // 0074E901 push 0x00
    Push(c, c.eax);  // 0074E903 push eax
    CallAt(c, R32(0x922828u), 0x0074E90A);  // 0074E904 call [0x00922828]
    c.ecx = R32(0x922044u);  // 0074E90A mov ecx, [0x00922044]
    Push(c, 0x0u);  // 0074E910 push 0x00
    Push(c, c.ecx);  // 0074E912 push ecx
    CallAt(c, R32(0x922824u), 0x0074E919);  // 0074E913 call [0x00922824]
    c.edx = R32(0x922044u);  // 0074E919 mov edx, [0x00922044]
    Push(c, 0x1u);  // 0074E91F push 0x01
    Push(c, c.edx);  // 0074E921 push edx
    CallAt(c, R32(0x922820u), 0x0074E928);  // 0074E922 call [0x00922820]
    c.eax = R32(0x922030u);  // 0074E928 mov eax, [0x00922030]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x996u)));  // 0074E92D mov cl, byte ptr [eax+0x996]
    c.esp = c.esp + 0x20u;  // 0074E933 add esp, 0x20
    if ((c.ecx & 0xFF) != 0) goto loc_0074E9A1;  // 0074E938 jnz 0x0074E9A1
    c.esi = R32(c.eax + 0x4u);  // 0074E93A mov esi, [eax+0x04]
    Push(c, 0xCu);  // 0074E93D push 0x0C
    CallAt(c, R32(0x922928u), 0x0074E945);  // 0074E93F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0074E945 add esp, 0x04
    if (c.eax != 0) {  // 0074E94A jz 0x0074E95E
        W32(c.eax, 0x7F5BA0u);  // 0074E94C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x742970u);  // 0074E952 mov dword ptr [eax+0x04], 0x742970
        W32(c.eax + 0x8u, c.esi);  // 0074E959 mov [eax+0x08], esi
        goto loc_0074E960;  // 0074E95C jmp 0x0074E960
    }
    c.eax = 0u;  // 0074E95E xor eax, eax
loc_0074E960:
    Push(c, 0x0u);  // 0074E960 push 0x00
    Push(c, c.eax);  // 0074E962 push eax
    Push(c, c.esi);  // 0074E963 push esi
    Push(c, 0x0u);  // 0074E964 push 0x00
    Push(c, 0x0u);  // 0074E966 push 0x00
    Push(c, 0x0u);  // 0074E968 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0074E970);  // 0074E96A call [0x0092216C]
    c.eax = R32(0x922030u);  // 0074E970 mov eax, [0x00922030]
    c.esp = c.esp + 0x18u;  // 0074E975 add esp, 0x18
    if (c.eax != 0) {  // 0074E97A jz 0x0074E981
        c.ecx = c.eax + 0x4u;  // 0074E97C lea ecx, [eax+0x04]
        goto loc_0074E983;  // 0074E97F jmp 0x0074E983
    }
    c.ecx = 0u;  // 0074E981 xor ecx, ecx
loc_0074E983:
    c.eax = 0xB47B1A32u;  // 0074E983 mov eax, 0xB47B1A32
    Push(c, c.eax);  // 0074E988 push eax
    Push(c, c.ecx);  // 0074E989 push ecx
    c.ecx = R32(c.ecx);  // 0074E98A mov ecx, [ecx]
    c.eax = c.esp;  // 0074E98C mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0074E98E mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 0074E992 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0074E999);  // 0074E994 call 0x0011E570
    c.eax = R32(0x922030u);  // 0074E999 mov eax, [0x00922030]
    c.esp = c.esp + 0x8u;  // 0074E99E add esp, 0x08
loc_0074E9A1:
    c.edx = R32(c.eax + 0x974u);  // 0074E9A1 mov edx, [eax+0x974]
    Push(c, c.edx);  // 0074E9A7 push edx
    CallAt(c, R32(0x922214u), 0x0074E9AE);  // 0074E9A8 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0074E9AE add esp, 0x04
    if (c.eax == 0) goto loc_0074EDB3;  // 0074E9B3 jz 0x0074EDB3
    c.eax = R32(0x922030u);  // 0074E9B9 mov eax, [0x00922030]
    c.ecx = R32(c.eax + 0x848u);  // 0074E9BE mov ecx, [eax+0x848]
    Push(c, c.ecx);  // 0074E9C4 push ecx
    CallAt(c, R32(0x922214u), 0x0074E9CB);  // 0074E9C5 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0074E9CB add esp, 0x04
    if (c.eax == 0) goto loc_0074EDB3;  // 0074E9D0 jz 0x0074EDB3
    c.edx = R32(0x922030u);  // 0074E9D6 mov edx, [0x00922030]
    c.eax = R32(c.edx + 0x908u);  // 0074E9DC mov eax, [edx+0x908]
    Push(c, c.eax);  // 0074E9E2 push eax
    CallAt(c, R32(0x922214u), 0x0074E9E9);  // 0074E9E3 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0074E9E9 add esp, 0x04
    if (c.eax == 0) goto loc_0074EDB3;  // 0074E9EE jz 0x0074EDB3
    c.ecx = R32(0x922030u);  // 0074E9F4 mov ecx, [0x00922030]
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x854u)));  // 0074E9FA mov al, byte ptr [ecx+0x854]
    if ((c.eax & 0xFF) != 0) goto loc_0074EA54;  // 0074EA02 jnz 0x0074EA54
    Push(c, c.ecx);  // 0074EA04 push ecx
    c.ecx = R32(c.ecx + 0x4u);  // 0074EA05 mov ecx, [ecx+0x04]
    c.eax = c.esp;  // 0074EA08 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0074EA0A mov [esp+0x20], esp
    Push(c, 0x7429B0u);  // 0074EA0E push 0x7429B0
    Push(c, 0x0u);  // 0074EA13 push 0x00
    Push(c, 0x0u);  // 0074EA15 push 0x00
    Push(c, 0x0u);  // 0074EA17 push 0x00
    Push(c, 0x0u);  // 0074EA19 push 0x00
    W32(c.eax, c.ecx);  // 0074EA1B mov [eax], ecx
    CallAt(c, 0x0011A910, 0x0074EA22);  // 0074EA1D call 0x0011A910
    c.eax = R32(0x922030u);  // 0074EA22 mov eax, [0x00922030]
    c.esp = c.esp + 0x18u;  // 0074EA27 add esp, 0x18
    if (c.eax != 0) {  // 0074EA2C jz 0x0074EA33
        c.ecx = c.eax + 0x4u;  // 0074EA2E lea ecx, [eax+0x04]
        goto loc_0074EA35;  // 0074EA31 jmp 0x0074EA35
    }
    c.ecx = 0u;  // 0074EA33 xor ecx, ecx
loc_0074EA35:
    c.edx = R32(c.ecx);  // 0074EA35 mov edx, [ecx]
    c.eax = 0x6AC4AFB5u;  // 0074EA37 mov eax, 0x6AC4AFB5
    Push(c, c.eax);  // 0074EA3C push eax
    Push(c, c.ecx);  // 0074EA3D push ecx
    c.eax = c.esp;  // 0074EA3E mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0074EA40 mov [esp+0x24], esp
    W32(c.eax, c.edx);  // 0074EA44 mov [eax], edx
    CallAt(c, 0x0011E570, 0x0074EA4B);  // 0074EA46 call 0x0011E570
    c.ecx = R32(0x922030u);  // 0074EA4B mov ecx, [0x00922030]
    c.esp = c.esp + 0x8u;  // 0074EA51 add esp, 0x08
loc_0074EA54:
    if (c.ecx != 0) {  // 0074EA56 jz 0x0074EA5D
        c.ecx = c.ecx + 0x4u;  // 0074EA58 add ecx, 0x04
        goto loc_0074EA5F;  // 0074EA5B jmp 0x0074EA5F
    }
    c.ecx = 0u;  // 0074EA5D xor ecx, ecx
loc_0074EA5F:
    Push(c, c.ecx);  // 0074EA5F push ecx
    c.ecx = R32(c.ecx);  // 0074EA60 mov ecx, [ecx]
    c.eax = c.esp;  // 0074EA62 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0074EA64 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 0074EA68 mov [eax], ecx
    CallAt(c, 0x00749480, 0x0074EA6F);  // 0074EA6A call 0x00749480
    c.esp = c.esp + 0x4u;  // 0074EA6F add esp, 0x04
    Push(c, 0x81F6C8u);  // 0074EA72 push 0x81F6C8
    c.ecx = c.esp + 0x18u;  // 0074EA77 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0074EA80);  // 0074EA7B call 0x0011EB50
    Push(c, 0x0u);  // 0074EA80 push 0x00
    Push(c, 0x0u);  // 0074EA82 push 0x00
    Push(c, 0x0u);  // 0074EA84 push 0x00
    c.edx = c.esp + 0x20u;  // 0074EA86 lea edx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 0074EA8A push 0xD786B4C
    Push(c, c.edx);  // 0074EA8F push edx
    W32(c.esp + 0x54u, 0x1u);  // 0074EA90 mov dword ptr [esp+0x54], 0x01
    CallAt(c, R32(0x9221C4u), 0x0074EA9E);  // 0074EA98 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0074EA9E add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0074EAA1 lea ecx, [esp+0x14]
    W32(c.esp + 0x1Cu, c.eax);  // 0074EAA5 mov [esp+0x1C], eax
    W32(c.esp + 0x40u, c.ebx);  // 0074EAA9 mov [esp+0x40], ebx
    CallAt(c, 0x0011D640, 0x0074EAB2);  // 0074EAAD call 0x0011D640
    c.eax = c.esp + 0x2Cu;  // 0074EAB2 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 0074EAB6 push eax
    c.ecx = c.esp + 0x20u;  // 0074EAB7 lea ecx, [esp+0x20]
    CallAt(c, 0x00119DA0, 0x0074EAC0);  // 0074EABB call 0x00119DA0
    Push(c, 0x0u);  // 0074EAC0 push 0x00
    Push(c, 0x0u);  // 0074EAC2 push 0x00
    Push(c, 0x3F000000u);  // 0074EAC4 push 0x3F000000
    Push(c, c.eax);  // 0074EAC9 push eax
    Push(c, c.edi);  // 0074EACA push edi
    CallAt(c, R32(0x922794u), 0x0074EAD1);  // 0074EACB call [0x00922794]
    c.ecx = R32(0x922044u);  // 0074EAD1 mov ecx, [0x00922044]
    Push(c, c.ecx);  // 0074EAD7 push ecx
    CallAt(c, R32(0x9227D0u), 0x0074EADE);  // 0074EAD8 call [0x009227D0]
    c.eax = R32(0x922030u);  // 0074EADE mov eax, [0x00922030]
    c.esp = c.esp + 0x18u;  // 0074EAE3 add esp, 0x18
    if (c.eax != 0) {  // 0074EAE8 jz 0x0074EAEF
        c.eax = c.eax + 0x4u;  // 0074EAEA add eax, 0x04
        goto loc_0074EAF1;  // 0074EAED jmp 0x0074EAF1
    }
    c.eax = 0u;  // 0074EAEF xor eax, eax
loc_0074EAF1:
    c.edx = R32(c.eax);  // 0074EAF1 mov edx, [eax]
    Push(c, c.ecx);  // 0074EAF3 push ecx
    c.ecx = c.esp;  // 0074EAF4 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0074EAF6 mov [esp+0x20], esp
    W32(c.ecx, c.edx);  // 0074EAFA mov [ecx], edx
    CallAt(c, 0x007427C0, 0x0074EB01);  // 0074EAFC call 0x007427C0
    c.eax = R32(0x922030u);  // 0074EB01 mov eax, [0x00922030]
    c.esp = c.esp + 0x4u;  // 0074EB06 add esp, 0x04
    if (c.eax != 0) {  // 0074EB0B jz 0x0074EB12
        c.ecx = c.eax + 0x4u;  // 0074EB0D lea ecx, [eax+0x04]
        goto loc_0074EB14;  // 0074EB10 jmp 0x0074EB14
    }
    c.ecx = 0u;  // 0074EB12 xor ecx, ecx
loc_0074EB14:
    Push(c, c.ecx);  // 0074EB14 push ecx
    c.ecx = R32(c.ecx);  // 0074EB15 mov ecx, [ecx]
    c.eax = c.esp;  // 0074EB17 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0074EB19 mov [esp+0x20], esp
    Push(c, 0x7428F0u);  // 0074EB1D push 0x7428F0
    Push(c, 0x0u);  // 0074EB22 push 0x00
    Push(c, 0x0u);  // 0074EB24 push 0x00
    Push(c, 0x0u);  // 0074EB26 push 0x00
    Push(c, 0x0u);  // 0074EB28 push 0x00
    W32(c.eax, c.ecx);  // 0074EB2A mov [eax], ecx
    CallAt(c, 0x0011A910, 0x0074EB31);  // 0074EB2C call 0x0011A910
    c.ecx = R32(0x922030u);  // 0074EB31 mov ecx, [0x00922030]
    c.esp = c.esp + 0x18u;  // 0074EB37 add esp, 0x18
    if (c.ecx != 0) {  // 0074EB3C jz 0x0074EB43
        c.ecx = c.ecx + 0x4u;  // 0074EB3E add ecx, 0x04
        goto loc_0074EB45;  // 0074EB41 jmp 0x0074EB45
    }
    c.ecx = 0u;  // 0074EB43 xor ecx, ecx
loc_0074EB45:
    LoadSS(c, 0, R32(0x83EC24u));  // 0074EB45 movss xmm0, dword ptr [0x0083EC24]
    c.edx = c.esp + 0x12u;  // 0074EB4D lea edx, [esp+0x12]
    Push(c, c.edx);  // 0074EB51 push edx
    c.eax = c.esp + 0x17u;  // 0074EB52 lea eax, [esp+0x17]
    Push(c, c.eax);  // 0074EB56 push eax
    c.edx = c.esp + 0x24u;  // 0074EB57 lea edx, [esp+0x24]
    Push(c, c.edx);  // 0074EB5B push edx
    Push(c, c.ecx);  // 0074EB5C push ecx
    c.ecx = R32(c.ecx);  // 0074EB5D mov ecx, [ecx]
    c.eax = c.esp;  // 0074EB5F mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0074EB61 mov [esp+0x24], esp
    Push(c, 0x141890u);  // 0074EB65 push 0x141890
    Push(c, 0x0u);  // 0074EB6A push 0x00
    Push(c, 0x0u);  // 0074EB6C push 0x00
    Push(c, 0x0u);  // 0074EB6E push 0x00
    Push(c, 0x0u);  // 0074EB70 push 0x00
    W8(c.esp + 0x36u, uint8_t(0x0u));  // 0074EB72 mov byte ptr [esp+0x36], 0x00
    W8(c.esp + 0x37u, uint8_t(0x1u));  // 0074EB77 mov byte ptr [esp+0x37], 0x01
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0074EB7C movss [esp+0x40], xmm0
    W32(c.eax, c.ecx);  // 0074EB82 mov [eax], ecx
    CallAt(c, 0x00690C20, 0x0074EB89);  // 0074EB84 call 0x00690C20
    Push(c, 0x3F800000u);  // 0074EB89 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0074EB93);  // 0074EB8E call 0x0011E4F0
    c.edx = R32(0x922044u);  // 0074EB93 mov edx, [0x00922044]
    Push(c, 0x1u);  // 0074EB99 push 0x01
    Push(c, c.edx);  // 0074EB9B push edx
    CallAt(c, R32(0x922E0Cu), 0x0074EBA2);  // 0074EB9C call [0x00922E0C]
    c.esp = c.esp + 0x30u;  // 0074EBA2 add esp, 0x30
    Push(c, 0x81F6B4u);  // 0074EBA5 push 0x81F6B4
    c.ecx = c.esp + 0x18u;  // 0074EBAA lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0074EBB3);  // 0074EBAE call 0x0011EB50
    Push(c, 0x0u);  // 0074EBB3 push 0x00
    Push(c, 0x0u);  // 0074EBB5 push 0x00
    Push(c, 0x0u);  // 0074EBB7 push 0x00
    c.eax = c.esp + 0x20u;  // 0074EBB9 lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 0074EBBD push 0xD786B4C
    Push(c, c.eax);  // 0074EBC2 push eax
    W32(c.esp + 0x54u, 0x2u);  // 0074EBC3 mov dword ptr [esp+0x54], 0x02
    CallAt(c, R32(0x9221C4u), 0x0074EBD1);  // 0074EBCB call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0074EBD1 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0074EBD4 lea ecx, [esp+0x14]
    c.esi = c.eax;  // 0074EBD8 mov esi, eax
    W32(c.esp + 0x40u, c.ebx);  // 0074EBDA mov [esp+0x40], ebx
    CallAt(c, 0x0011D640, 0x0074EBE3);  // 0074EBDE call 0x0011D640
    Push(c, 0x81F6A0u);  // 0074EBE3 push 0x81F6A0
    c.ecx = c.esp + 0x18u;  // 0074EBE8 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0074EBF1);  // 0074EBEC call 0x0011EB50
    Push(c, 0x0u);  // 0074EBF1 push 0x00
    Push(c, 0x0u);  // 0074EBF3 push 0x00
    Push(c, 0x0u);  // 0074EBF5 push 0x00
    c.ecx = c.esp + 0x20u;  // 0074EBF7 lea ecx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 0074EBFB push 0xD786B4C
    Push(c, c.ecx);  // 0074EC00 push ecx
    W32(c.esp + 0x54u, 0x3u);  // 0074EC01 mov dword ptr [esp+0x54], 0x03
    CallAt(c, R32(0x9221C4u), 0x0074EC0F);  // 0074EC09 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0074EC0F add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0074EC12 lea ecx, [esp+0x14]
    c.edi = c.eax;  // 0074EC16 mov edi, eax
    W32(c.esp + 0x40u, c.ebx);  // 0074EC18 mov [esp+0x40], ebx
    CallAt(c, 0x0011D640, 0x0074EC21);  // 0074EC1C call 0x0011D640
    Push(c, 0x81F694u);  // 0074EC21 push 0x81F694
    c.ecx = c.esp + 0x18u;  // 0074EC26 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0074EC2F);  // 0074EC2A call 0x0011EB50
    Push(c, 0x0u);  // 0074EC2F push 0x00
    Push(c, 0x0u);  // 0074EC31 push 0x00
    Push(c, 0xAC6B7235u);  // 0074EC33 push 0xAC6B7235
    c.edx = c.esp + 0x20u;  // 0074EC38 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0074EC3C push edx
    Push(c, c.esi);  // 0074EC3D push esi
    W32(c.esp + 0x54u, 0x4u);  // 0074EC3E mov dword ptr [esp+0x54], 0x04
    CallAt(c, R32(0x9221E4u), 0x0074EC4C);  // 0074EC46 call [0x009221E4]
    c.esp = c.esp + 0x14u;  // 0074EC4C add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0074EC4F lea ecx, [esp+0x14]
    c.ebp = c.eax;  // 0074EC53 mov ebp, eax
    W32(c.esp + 0x40u, c.ebx);  // 0074EC55 mov [esp+0x40], ebx
    CallAt(c, 0x0011D640, 0x0074EC5E);  // 0074EC59 call 0x0011D640
    c.eax = 0xAC6B7235u;  // 0074EC5E mov eax, 0xAC6B7235
    Push(c, c.eax);  // 0074EC63 push eax
    Push(c, c.ecx);  // 0074EC64 push ecx
    c.eax = c.esp;  // 0074EC65 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0074EC67 mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 0074EC6B mov [eax], esi
    CallAt(c, 0x0011E570, 0x0074EC72);  // 0074EC6D call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0074EC72 add esp, 0x08
    Push(c, 0x81F688u);  // 0074EC75 push 0x81F688
    c.ecx = c.esp + 0x18u;  // 0074EC7A lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0074EC83);  // 0074EC7E call 0x0011EB50
    Push(c, 0x0u);  // 0074EC83 push 0x00
    Push(c, 0x0u);  // 0074EC85 push 0x00
    Push(c, 0xAC6B7236u);  // 0074EC87 push 0xAC6B7236
    c.eax = c.esp + 0x20u;  // 0074EC8C lea eax, [esp+0x20]
    Push(c, c.eax);  // 0074EC90 push eax
    Push(c, c.edi);  // 0074EC91 push edi
    W32(c.esp + 0x54u, 0x5u);  // 0074EC92 mov dword ptr [esp+0x54], 0x05
    CallAt(c, R32(0x9221E4u), 0x0074ECA0);  // 0074EC9A call [0x009221E4]
    c.esp = c.esp + 0x14u;  // 0074ECA0 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0074ECA3 lea ecx, [esp+0x14]
    c.esi = c.eax;  // 0074ECA7 mov esi, eax
    W32(c.esp + 0x40u, c.ebx);  // 0074ECA9 mov [esp+0x40], ebx
    CallAt(c, 0x0011D640, 0x0074ECB2);  // 0074ECAD call 0x0011D640
    c.eax = 0xAC6B7236u;  // 0074ECB2 mov eax, 0xAC6B7236
    Push(c, c.eax);  // 0074ECB7 push eax
    Push(c, c.ecx);  // 0074ECB8 push ecx
    c.eax = c.esp;  // 0074ECB9 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0074ECBB mov [esp+0x24], esp
    W32(c.eax, c.edi);  // 0074ECBF mov [eax], edi
    CallAt(c, 0x0011E570, 0x0074ECC6);  // 0074ECC1 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0074ECC6 add esp, 0x08
    Push(c, 0x81F680u);  // 0074ECC9 push 0x81F680
    c.ecx = c.esp + 0x1Cu;  // 0074ECCE lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0074ECD7);  // 0074ECD2 call 0x0011EB50
    c.eax = R32(c.esp + 0x18u);  // 0074ECD7 mov eax, [esp+0x18]
    ua = c.eax;
    W32(c.esp + 0x40u, 0x6u);  // 0074ECDD mov dword ptr [esp+0x40], 0x06
    if (ua != 0) {  // 0074ECE5 jz 0x0074ECEC
        c.eax = c.eax + 0x6u;  // 0074ECE7 add eax, 0x06
        goto loc_0074ECEE;  // 0074ECEA jmp 0x0074ECEE
    }
    c.eax = 0u;  // 0074ECEC xor eax, eax
loc_0074ECEE:
    Push(c, 0x1u);  // 0074ECEE push 0x01
    Push(c, 0x0u);  // 0074ECF0 push 0x00
    Push(c, 0x3F000000u);  // 0074ECF2 push 0x3F000000
    Push(c, 0x5B1AF321u);  // 0074ECF7 push 0x5B1AF321
    Push(c, c.eax);  // 0074ECFC push eax
    CallAt(c, R32(0x922A30u), 0x0074ED03);  // 0074ECFD call [0x00922A30]
    c.esp = c.esp + 0x14u;  // 0074ED03 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 0074ED06 lea ecx, [esp+0x18]
    c.edi = c.eax;  // 0074ED0A mov edi, eax
    W32(c.esp + 0x40u, c.ebx);  // 0074ED0C mov [esp+0x40], ebx
    CallAt(c, 0x0011D640, 0x0074ED15);  // 0074ED10 call 0x0011D640
    c.ecx = R32(0x922030u);  // 0074ED15 mov ecx, [0x00922030]
    if (c.ecx != 0) {  // 0074ED1D jz 0x0074ED24
        c.ecx = c.ecx + 0x4u;  // 0074ED1F add ecx, 0x04
        goto loc_0074ED26;  // 0074ED22 jmp 0x0074ED26
    }
    c.ecx = 0u;  // 0074ED24 xor ecx, ecx
loc_0074ED26:
    c.eax = 0x5B1AF321u;  // 0074ED26 mov eax, 0x5B1AF321
    Push(c, c.eax);  // 0074ED2B push eax
    Push(c, c.ecx);  // 0074ED2C push ecx
    c.ecx = R32(c.ecx);  // 0074ED2D mov ecx, [ecx]
    c.eax = c.esp;  // 0074ED2F mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0074ED31 mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 0074ED35 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0074ED3C);  // 0074ED37 call 0x0011E570
    Push(c, c.ebp);  // 0074ED3C push ebp
    CallAt(c, R32(0x9221ECu), 0x0074ED43);  // 0074ED3D call [0x009221EC]
    Push(c, c.esi);  // 0074ED43 push esi
    CallAt(c, R32(0x9221ECu), 0x0074ED4A);  // 0074ED44 call [0x009221EC]
    Push(c, 0x0u);  // 0074ED4A push 0x00
    Push(c, 0xF95C2FCFu);  // 0074ED4C push 0xF95C2FCF
    Push(c, c.edi);  // 0074ED51 push edi
    CallAt(c, R32(0x922A34u), 0x0074ED58);  // 0074ED52 call [0x00922A34]
    c.edx = R32(0x922030u);  // 0074ED58 mov edx, [0x00922030]
    c.esp = c.esp + 0x1Cu;  // 0074ED5E add esp, 0x1C
    Push(c, 0x81F678u);  // 0074ED61 push 0x81F678
    Push(c, c.ecx);  // 0074ED66 push ecx
    c.ecx = R32(c.edx + 0x848u);  // 0074ED67 mov ecx, [edx+0x848]
    c.eax = c.esp;  // 0074ED6D mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0074ED6F mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 0074ED73 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x0074ED7A);  // 0074ED75 call 0x0011E750
    c.eax = R32(0x922030u);  // 0074ED7A mov eax, [0x00922030]
    c.esp = c.esp + 0x8u;  // 0074ED7F add esp, 0x08
    if (c.eax != 0) {  // 0074ED84 jz 0x0074ED8B
        c.eax = c.eax + 0x4u;  // 0074ED86 add eax, 0x04
        goto loc_0074ED8D;  // 0074ED89 jmp 0x0074ED8D
    }
    c.eax = 0u;  // 0074ED8B xor eax, eax
loc_0074ED8D:
    c.edx = R32(c.eax);  // 0074ED8D mov edx, [eax]
    Push(c, c.ecx);  // 0074ED8F push ecx
    c.ecx = c.esp;  // 0074ED90 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0074ED92 mov [esp+0x20], esp
    W32(c.ecx, c.edx);  // 0074ED96 mov [ecx], edx
    CallAt(c, 0x007429F0, 0x0074ED9D);  // 0074ED98 call 0x007429F0
    c.esp = c.esp + 0x4u;  // 0074ED9D add esp, 0x04
    c.ecx = R32(c.esp + 0x38u);  // 0074EDA0 mov ecx, [esp+0x38]
    W32(c.fs_base, c.ecx);  // 0074EDA4 mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 0074EDAB pop edi
    c.esi = Pop(c);  // 0074EDAC pop esi
    c.ebp = Pop(c);  // 0074EDAD pop ebp
    c.ebx = Pop(c);  // 0074EDAE pop ebx
    c.esp = c.esp + 0x34u;  // 0074EDAF add esp, 0x34
    return Ret(c);  // 0074EDB2 ret
loc_0074EDB3:
    c.eax = R32(0x922030u);  // 0074EDB3 mov eax, [0x00922030]
    if (c.eax != 0) {  // 0074EDBA jz 0x0074EDC1
        c.eax = c.eax + 0x4u;  // 0074EDBC add eax, 0x04
        goto loc_0074EDC3;  // 0074EDBF jmp 0x0074EDC3
    }
    c.eax = 0u;  // 0074EDC1 xor eax, eax
loc_0074EDC3:
    c.eax = R32(c.eax);  // 0074EDC3 mov eax, [eax]
    Push(c, 0x81AFD3EEu);  // 0074EDC5 push 0x81AFD3EE
    Push(c, c.eax);  // 0074EDCA push eax
    CallAt(c, R32(0x9221A4u), 0x0074EDD1);  // 0074EDCB call [0x009221A4]
    c.ecx = R32(c.esp + 0x40u);  // 0074EDD1 mov ecx, [esp+0x40]
    c.esp = c.esp + 0x8u;  // 0074EDD5 add esp, 0x08
    c.edi = Pop(c);  // 0074EDD8 pop edi
    c.esi = Pop(c);  // 0074EDD9 pop esi
    c.ebp = Pop(c);  // 0074EDDA pop ebp
    W32(c.fs_base, c.ecx);  // 0074EDDB mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0074EDE2 pop ebx
    c.esp = c.esp + 0x34u;  // 0074EDE3 add esp, 0x34
    return Ret(c);  // 0074EDE6 ret
}

// BroLvl_eiledorf_PreCommChain_WaitOnObject_7555D0 (007555D0): the texts targetname, pgm292, comm_door_node, pre_comm_chain, pgm475, nb_walk3, done; calls Scr_WaitOnObject, ScriptString_FromText, ScriptString_Release, Scr_Wait, Scr_StartThread_ent_str_PROLOGUE, BroLvl_eilendorf_CemeteryGates; the script interface's 0x9227F4, 0x9227FC, 0x9221CC, 0x922AB8, 0x9226F8, 0x922618, 0x9221C4, 0x9222B0, 0x92268C, 0x922928, 0x92216C; an SEH frame
void BroLvl_eiledorf_PreCommChain_WaitOnObject_7555D0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 007555D0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 007555D6 push 0xFFFFFFFF
    Push(c, 0x366F2Eu);  // 007555D8 push 0x366F2E
    Push(c, c.eax);  // 007555DD push eax
    c.eax = R32(0x922030u);  // 007555DE mov eax, [0x00922030]
    W32(c.fs_base, c.esp);  // 007555E3 mov fs:[0x00000000], esp
    SetLow8(c.eax, uint32_t(R8(c.eax + 0x84Cu)));  // 007555EA mov al, byte ptr [eax+0x84C]
    c.esp = c.esp - 0x30u;  // 007555F0 sub esp, 0x30
    ua = (c.eax & 0xFF);
    Push(c, c.ebx);  // 007555F5 push ebx
    Push(c, c.esi);  // 007555F6 push esi
    Push(c, c.edi);  // 007555F7 push edi
    if (ua == 0) {  // 007555F8 jnz 0x00755668
        LoadSS(c, 0, R32(0x81FD38u));  // 007555FA movss xmm0, dword ptr [0x0081FD38]
        c.edx = R32(0x922044u);  // 00755602 mov edx, [0x00922044]
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00755608 movss [esp+0x18], xmm0
        LoadSS(c, 0, R32(0x81FD34u));  // 0075560E movss xmm0, dword ptr [0x0081FD34]
        c.ecx = c.esp + 0x18u;  // 00755616 lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 0075561A push ecx
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0075561B movss [esp+0x20], xmm0
        LoadSS(c, 0, R32(0x81FD30u));  // 00755621 movss xmm0, dword ptr [0x0081FD30]
        Push(c, c.edx);  // 00755629 push edx
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0075562A movss [esp+0x28], xmm0
        CallAt(c, R32(0x9227F4u), 0x00755636);  // 00755630 call [0x009227F4]
        c.ecx = R32(0x922044u);  // 00755636 mov ecx, [0x00922044]
        c.xmm[0] = X86Xmm{};  // 0075563C xorps xmm0, xmm0
        LoadSS(c, 1, R32(0x83EB60u));  // 0075563F movss xmm1, dword ptr [0x0083EB60]
        c.eax = c.esp + 0x20u;  // 00755647 lea eax, [esp+0x20]
        Push(c, c.eax);  // 0075564B push eax
        Push(c, c.ecx);  // 0075564C push ecx
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0075564D movss [esp+0x28], xmm0
        W32(c.esp + 0x2Cu, c.xmm[1].u[0]);  // 00755653 movss [esp+0x2C], xmm1
        W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00755659 movss [esp+0x30], xmm0
        CallAt(c, R32(0x9227FCu), 0x00755665);  // 0075565F call [0x009227FC]
        c.esp = c.esp + 0x10u;  // 00755665 add esp, 0x10
    }
    c.edx = R32(0x922030u);  // 00755668 mov edx, [0x00922030]
    c.ebx = 0x1u;  // 0075566E mov ebx, 0x01
    W8(c.edx + 0x88Cu, uint8_t((c.ebx & 0xFF)));  // 00755673 mov byte ptr [edx+0x88C], bl
    c.eax = R32(0x922030u);  // 00755679 mov eax, [0x00922030]
    c.ecx = R32(c.eax + 0x990u);  // 0075567E mov ecx, [eax+0x990]
    Push(c, c.ecx);  // 00755684 push ecx
    CallAt(c, 0x0011E780, 0x0075568A);  // 00755685 call 0x0011E780
    c.edx = R32(0x922030u);  // 0075568A mov edx, [0x00922030]
    SetLow8(c.eax, uint32_t(R8(c.edx + 0x84Cu)));  // 00755690 mov al, byte ptr [edx+0x84C]
    c.esp = c.esp + 0x4u;  // 00755696 add esp, 0x04
    c.esi = c.esi | 0xFFFFFFFFu;  // 00755699 or esi, 0xFFFFFFFF
    if ((c.eax & 0xFF) == 0) {  // 0075569E jnz 0x00755820
        Push(c, 0x82DDA8u);  // 007556A4 push 0x82DDA8
        c.ecx = c.esp + 0x14u;  // 007556A9 lea ecx, [esp+0x14]
        CallAt(c, 0x0011EB50, 0x007556B2);  // 007556AD call 0x0011EB50
        Push(c, 0x81FD28u);  // 007556B2 push 0x81FD28
        c.ecx = c.esp + 0x10u;  // 007556B7 lea ecx, [esp+0x10]
        W32(c.esp + 0x48u, 0x0u);  // 007556BB mov dword ptr [esp+0x48], 0x00
        CallAt(c, 0x0011EB50, 0x007556C8);  // 007556C3 call 0x0011EB50
        c.xmm[0] = X86Xmm{};  // 007556C8 xorps xmm0, xmm0
        LoadSS(c, 1, R32(0x83EB64u));  // 007556CB movss xmm1, dword ptr [0x0083EB64]
        Push(c, 0x0u);  // 007556D3 push 0x00
        Push(c, 0x0u);  // 007556D5 push 0x00
        c.eax = c.esp + 0x18u;  // 007556D7 lea eax, [esp+0x18]
        Push(c, c.eax);  // 007556DB push eax
        c.ecx = c.esp + 0x18u;  // 007556DC lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 007556E0 push ecx
        W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 007556E1 mov byte ptr [esp+0x54], bl
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 007556E5 movss [esp+0x28], xmm0
        W32(c.esp + 0x2Cu, c.xmm[1].u[0]);  // 007556EB movss [esp+0x2C], xmm1
        W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 007556F1 movss [esp+0x30], xmm0
        CallAt(c, R32(0x9221CCu), 0x007556FD);  // 007556F7 call [0x009221CC]
        c.esp = c.esp + 0x10u;  // 007556FD add esp, 0x10
        if (c.eax == c.esi) {  // 00755702 jnz 0x00755706
            c.eax = 0u;  // 00755704 xor eax, eax
        }
        Push(c, c.eax);  // 00755706 push eax
        c.edx = c.esp + 0x34u;  // 00755707 lea edx, [esp+0x34]
        Push(c, c.edx);  // 0075570B push edx
        CallAt(c, R32(0x922AB8u), 0x00755712);  // 0075570C call [0x00922AB8]
        c.ecx = R32(c.eax);  // 00755712 mov ecx, [eax]
        W32(c.esp + 0x2Cu, c.ecx);  // 00755714 mov [esp+0x2C], ecx
        c.edx = R32(c.eax + 0x4u);  // 00755718 mov edx, [eax+0x04]
        c.ecx = R32(0x922030u);  // 0075571B mov ecx, [0x00922030]
        W32(c.esp + 0x30u, c.edx);  // 00755721 mov [esp+0x30], edx
        c.eax = R32(c.eax + 0x8u);  // 00755725 mov eax, [eax+0x08]
        Push(c, c.ebx);  // 00755728 push ebx
        W32(c.esp + 0x38u, c.eax);  // 00755729 mov [esp+0x38], eax
        c.eax = R32(c.ecx + 0x848u);  // 0075572D mov eax, [ecx+0x848]
        c.edx = c.esp + 0x24u;  // 00755733 lea edx, [esp+0x24]
        Push(c, c.edx);  // 00755737 push edx
        c.ecx = c.esp + 0x34u;  // 00755738 lea ecx, [esp+0x34]
        Push(c, c.ecx);  // 0075573C push ecx
        Push(c, c.eax);  // 0075573D push eax
        CallAt(c, R32(0x9226F8u), 0x00755744);  // 0075573E call [0x009226F8]
        c.esp = c.esp + 0x18u;  // 00755744 add esp, 0x18
        c.ecx = c.esp + 0xCu;  // 00755747 lea ecx, [esp+0x0C]
        W8(c.esp + 0x44u, uint8_t(0x0u));  // 0075574B mov byte ptr [esp+0x44], 0x00
        CallAt(c, 0x0011D640, 0x00755755);  // 00755750 call 0x0011D640
        c.ecx = c.esp + 0x10u;  // 00755755 lea ecx, [esp+0x10]
        W32(c.esp + 0x44u, c.esi);  // 00755759 mov [esp+0x44], esi
        CallAt(c, 0x0011D640, 0x00755762);  // 0075575D call 0x0011D640
        Push(c, 0x82DDA8u);  // 00755762 push 0x82DDA8
        c.ecx = c.esp + 0x10u;  // 00755767 lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x00755770);  // 0075576B call 0x0011EB50
        Push(c, 0x81FCF4u);  // 00755770 push 0x81FCF4
        c.ecx = c.esp + 0x14u;  // 00755775 lea ecx, [esp+0x14]
        W32(c.esp + 0x48u, 0x2u);  // 00755779 mov dword ptr [esp+0x48], 0x02
        CallAt(c, 0x0011EB50, 0x00755786);  // 00755781 call 0x0011EB50
        c.xmm[0] = X86Xmm{};  // 00755786 xorps xmm0, xmm0
        LoadSS(c, 1, R32(0x83EB60u));  // 00755789 movss xmm1, dword ptr [0x0083EB60]
        Push(c, 0x0u);  // 00755791 push 0x00
        Push(c, 0x0u);  // 00755793 push 0x00
        c.edx = c.esp + 0x14u;  // 00755795 lea edx, [esp+0x14]
        Push(c, c.edx);  // 00755799 push edx
        c.eax = c.esp + 0x1Cu;  // 0075579A lea eax, [esp+0x1C]
        Push(c, c.eax);  // 0075579E push eax
        W8(c.esp + 0x54u, uint8_t(0x3u));  // 0075579F mov byte ptr [esp+0x54], 0x03
        W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 007557A4 movss [esp+0x34], xmm0
        W32(c.esp + 0x38u, c.xmm[1].u[0]);  // 007557AA movss [esp+0x38], xmm1
        W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 007557B0 movss [esp+0x3C], xmm0
        CallAt(c, R32(0x9221CCu), 0x007557BC);  // 007557B6 call [0x009221CC]
        c.esp = c.esp + 0x10u;  // 007557BC add esp, 0x10
        if (c.eax == c.esi) {  // 007557C1 jnz 0x007557C5
            c.eax = 0u;  // 007557C3 xor eax, eax
        }
        Push(c, c.eax);  // 007557C5 push eax
        c.ecx = c.esp + 0x34u;  // 007557C6 lea ecx, [esp+0x34]
        Push(c, c.ecx);  // 007557CA push ecx
        CallAt(c, R32(0x922AB8u), 0x007557D1);  // 007557CB call [0x00922AB8]
        c.edx = R32(c.eax);  // 007557D1 mov edx, [eax]
        W32(c.esp + 0x20u, c.edx);  // 007557D3 mov [esp+0x20], edx
        c.ecx = R32(c.eax + 0x4u);  // 007557D7 mov ecx, [eax+0x04]
        W32(c.esp + 0x24u, c.ecx);  // 007557DA mov [esp+0x24], ecx
        c.edx = R32(c.eax + 0x8u);  // 007557DE mov edx, [eax+0x08]
        c.eax = R32(0x922030u);  // 007557E1 mov eax, [0x00922030]
        Push(c, c.ebx);  // 007557E6 push ebx
        W32(c.esp + 0x2Cu, c.edx);  // 007557E7 mov [esp+0x2C], edx
        c.eax = R32(c.eax + 0x908u);  // 007557EB mov eax, [eax+0x908]
        c.ecx = c.esp + 0x30u;  // 007557F1 lea ecx, [esp+0x30]
        Push(c, c.ecx);  // 007557F5 push ecx
        c.edx = c.esp + 0x28u;  // 007557F6 lea edx, [esp+0x28]
        Push(c, c.edx);  // 007557FA push edx
        Push(c, c.eax);  // 007557FB push eax
        CallAt(c, R32(0x9226F8u), 0x00755802);  // 007557FC call [0x009226F8]
        c.esp = c.esp + 0x18u;  // 00755802 add esp, 0x18
        c.ecx = c.esp + 0x10u;  // 00755805 lea ecx, [esp+0x10]
        W8(c.esp + 0x44u, uint8_t(0x2u));  // 00755809 mov byte ptr [esp+0x44], 0x02
        CallAt(c, 0x0011D640, 0x00755813);  // 0075580E call 0x0011D640
        c.ecx = c.esp + 0xCu;  // 00755813 lea ecx, [esp+0x0C]
        W32(c.esp + 0x44u, c.esi);  // 00755817 mov [esp+0x44], esi
        CallAt(c, 0x0011D640, 0x00755820);  // 0075581B call 0x0011D640
    }
    Push(c, 0x82DDA8u);  // 00755820 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 00755825 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0075582E);  // 00755829 call 0x0011EB50
    Push(c, 0x81FD18u);  // 0075582E push 0x81FD18
    c.ecx = c.esp + 0x10u;  // 00755833 lea ecx, [esp+0x10]
    W32(c.esp + 0x48u, 0x4u);  // 00755837 mov dword ptr [esp+0x48], 0x04
    CallAt(c, 0x0011EB50, 0x00755844);  // 0075583F call 0x0011EB50
    Push(c, 0x0u);  // 00755844 push 0x00
    Push(c, 0x0u);  // 00755846 push 0x00
    c.eax = c.esp + 0x1Cu;  // 00755848 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0075584C push eax
    c.ecx = c.esp + 0x18u;  // 0075584D lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00755851 push ecx
    W8(c.esp + 0x54u, uint8_t(0x5u));  // 00755852 mov byte ptr [esp+0x54], 0x05
    CallAt(c, R32(0x9221CCu), 0x0075585D);  // 00755857 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0075585D add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x10u, c.eax);  // 00755862 mov [esp+0x10], eax
    if (ua == ub) {  // 00755866 jnz 0x00755870
        W32(c.esp + 0x10u, 0x0u);  // 00755868 mov dword ptr [esp+0x10], 0x00
    }
    c.eax = R32(0x922044u);  // 00755870 mov eax, [0x00922044]
    c.edx = c.esp + 0x10u;  // 00755875 lea edx, [esp+0x10]
    Push(c, c.edx);  // 00755879 push edx
    Push(c, c.eax);  // 0075587A push eax
    CallAt(c, R32(0x922618u), 0x00755881);  // 0075587B call [0x00922618]
    c.esp = c.esp + 0x8u;  // 00755881 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 00755884 lea ecx, [esp+0x0C]
    W8(c.esp + 0x44u, uint8_t(0x4u));  // 00755888 mov byte ptr [esp+0x44], 0x04
    CallAt(c, 0x0011D640, 0x00755892);  // 0075588D call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00755892 lea ecx, [esp+0x14]
    W32(c.esp + 0x44u, c.esi);  // 00755896 mov [esp+0x44], esi
    CallAt(c, 0x0011D640, 0x0075589F);  // 0075589A call 0x0011D640
    Push(c, 0x81FD10u);  // 0075589F push 0x81FD10
    c.ecx = c.esp + 0x18u;  // 007558A4 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x007558AD);  // 007558A8 call 0x0011EB50
    Push(c, 0x0u);  // 007558AD push 0x00
    Push(c, 0x0u);  // 007558AF push 0x00
    Push(c, 0x0u);  // 007558B1 push 0x00
    c.ecx = c.esp + 0x20u;  // 007558B3 lea ecx, [esp+0x20]
    Push(c, 0xEE2890D4u);  // 007558B7 push 0xEE2890D4
    Push(c, c.ecx);  // 007558BC push ecx
    W32(c.esp + 0x58u, 0x6u);  // 007558BD mov dword ptr [esp+0x58], 0x06
    CallAt(c, R32(0x9221C4u), 0x007558CB);  // 007558C5 call [0x009221C4]
    c.edx = R32(0x922030u);  // 007558CB mov edx, [0x00922030]
    c.esp = c.esp + 0x14u;  // 007558D1 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 007558D4 lea ecx, [esp+0x14]
    W32(c.edx + 0x1D0u, c.eax);  // 007558D8 mov [edx+0x1D0], eax
    W32(c.esp + 0x44u, c.esi);  // 007558DE mov [esp+0x44], esi
    CallAt(c, 0x0011D640, 0x007558E7);  // 007558E2 call 0x0011D640
    Push(c, 0x3DCCCCCDu);  // 007558E7 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x007558F1);  // 007558EC call 0x0011E4F0
    c.eax = R32(0x922030u);  // 007558F1 mov eax, [0x00922030]
    c.esp = c.esp + 0x4u;  // 007558F6 add esp, 0x04
    if (c.eax != 0) {  // 007558FB jz 0x00755902
        c.edi = c.eax + 0x4u;  // 007558FD lea edi, [eax+0x04]
        goto loc_00755904;  // 00755900 jmp 0x00755904
    }
    c.edi = 0u;  // 00755902 xor edi, edi
loc_00755904:
    Push(c, 0x81FD04u);  // 00755904 push 0x81FD04
    c.ecx = c.esp + 0x18u;  // 00755909 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00755912);  // 0075590D call 0x0011EB50
    Push(c, c.eax);  // 00755912 push eax
    Push(c, c.ecx);  // 00755913 push ecx
    c.ecx = R32(c.edi);  // 00755914 mov ecx, [edi]
    c.eax = c.esp;  // 00755916 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00755918 mov [esp+0x18], esp
    Push(c, 0x74A330u);  // 0075591C push 0x74A330
    Push(c, 0x0u);  // 00755921 push 0x00
    Push(c, 0x0u);  // 00755923 push 0x00
    Push(c, 0x0u);  // 00755925 push 0x00
    Push(c, 0x0u);  // 00755927 push 0x00
    W32(c.esp + 0x60u, 0x7u);  // 00755929 mov dword ptr [esp+0x60], 0x07
    W32(c.eax, c.ecx);  // 00755931 mov [eax], ecx
    CallAt(c, 0x0045A7C0, 0x00755938);  // 00755933 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 00755938 add esp, 0x1C
    c.ecx = c.esp + 0x14u;  // 0075593B lea ecx, [esp+0x14]
    W32(c.esp + 0x44u, c.esi);  // 0075593F mov [esp+0x44], esi
    CallAt(c, 0x0011D640, 0x00755948);  // 00755943 call 0x0011D640
    c.eax = R32(0x922030u);  // 00755948 mov eax, [0x00922030]
    if (c.eax != 0) {  // 0075594F jz 0x00755956
        c.ecx = c.eax + 0x4u;  // 00755951 lea ecx, [eax+0x04]
        goto loc_00755958;  // 00755954 jmp 0x00755958
    }
    c.ecx = 0u;  // 00755956 xor ecx, ecx
loc_00755958:
    c.edx = R32(c.ecx);  // 00755958 mov edx, [ecx]
    Push(c, c.ecx);  // 0075595A push ecx
    c.eax = c.esp;  // 0075595B mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0075595D mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 00755961 mov [eax], edx
    CallAt(c, 0x0073EF00, 0x00755968);  // 00755963 call 0x0073EF00
    c.esp = c.esp + 0x4u;  // 00755968 add esp, 0x04
    Push(c, 0x83AE34u);  // 0075596B push 0x83AE34
    c.ecx = c.esp + 0x18u;  // 00755970 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00755979);  // 00755974 call 0x0011EB50
    Push(c, 0x5C578BA7u);  // 00755979 push 0x5C578BA7
    c.eax = c.esp + 0x18u;  // 0075597E lea eax, [esp+0x18]
    Push(c, c.eax);  // 00755982 push eax
    Push(c, c.ebx);  // 00755983 push ebx
    W32(c.esp + 0x50u, 0x8u);  // 00755984 mov dword ptr [esp+0x50], 0x08
    CallAt(c, R32(0x9222B0u), 0x00755992);  // 0075598C call [0x009222B0]
    c.esp = c.esp + 0xCu;  // 00755992 add esp, 0x0C
    c.ecx = c.esp + 0x14u;  // 00755995 lea ecx, [esp+0x14]
    W32(c.esp + 0x44u, c.esi);  // 00755999 mov [esp+0x44], esi
    CallAt(c, 0x0011D640, 0x007559A2);  // 0075599D call 0x0011D640
    Push(c, 0x83AE34u);  // 007559A2 push 0x83AE34
    c.ecx = c.esp + 0x18u;  // 007559A7 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x007559B0);  // 007559AB call 0x0011EB50
    Push(c, 0x5C578BA5u);  // 007559B0 push 0x5C578BA5
    c.ecx = c.esp + 0x18u;  // 007559B5 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 007559B9 push ecx
    Push(c, 0x2u);  // 007559BA push 0x02
    W32(c.esp + 0x50u, 0x9u);  // 007559BC mov dword ptr [esp+0x50], 0x09
    CallAt(c, R32(0x9222B0u), 0x007559CA);  // 007559C4 call [0x009222B0]
    c.esp = c.esp + 0xCu;  // 007559CA add esp, 0x0C
    c.ecx = c.esp + 0x14u;  // 007559CD lea ecx, [esp+0x14]
    W32(c.esp + 0x44u, c.esi);  // 007559D1 mov [esp+0x44], esi
    CallAt(c, 0x0011D640, 0x007559DA);  // 007559D5 call 0x0011D640
    Push(c, 0x83AE34u);  // 007559DA push 0x83AE34
    c.ecx = c.esp + 0x18u;  // 007559DF lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x007559E8);  // 007559E3 call 0x0011EB50
    Push(c, 0x8AF174EAu);  // 007559E8 push 0x8AF174EA
    c.edx = c.esp + 0x18u;  // 007559ED lea edx, [esp+0x18]
    Push(c, c.edx);  // 007559F1 push edx
    Push(c, 0x3u);  // 007559F2 push 0x03
    W32(c.esp + 0x50u, 0xAu);  // 007559F4 mov dword ptr [esp+0x50], 0x0A
    CallAt(c, R32(0x9222B0u), 0x00755A02);  // 007559FC call [0x009222B0]
    c.esp = c.esp + 0xCu;  // 00755A02 add esp, 0x0C
    c.ecx = c.esp + 0x14u;  // 00755A05 lea ecx, [esp+0x14]
    W32(c.esp + 0x44u, c.esi);  // 00755A09 mov [esp+0x44], esi
    CallAt(c, 0x0011D640, 0x00755A12);  // 00755A0D call 0x0011D640
    c.eax = R32(0x922044u);  // 00755A12 mov eax, [0x00922044]
    c.ecx = R32(0x922030u);  // 00755A17 mov ecx, [0x00922030]
    c.edx = R32(c.ecx + 0x908u);  // 00755A1D mov edx, [ecx+0x908]
    Push(c, c.eax);  // 00755A23 push eax
    Push(c, c.edx);  // 00755A24 push edx
    CallAt(c, R32(0x92268Cu), 0x00755A2B);  // 00755A25 call [0x0092268C]
    c.eax = R32(0x922030u);  // 00755A2B mov eax, [0x00922030]
    W8(c.eax + 0x997u, uint8_t((c.ebx & 0xFF)));  // 00755A30 mov byte ptr [eax+0x997], bl
    c.ecx = R32(0x922030u);  // 00755A36 mov ecx, [0x00922030]
    W8(c.ecx + 0x894u, uint8_t((c.ebx & 0xFF)));  // 00755A3C mov byte ptr [ecx+0x894], bl
    c.edx = R32(0x922030u);  // 00755A42 mov edx, [0x00922030]
    c.esi = R32(c.edx + 0x4u);  // 00755A48 mov esi, [edx+0x04]
    Push(c, 0xCu);  // 00755A4B push 0x0C
    CallAt(c, R32(0x922928u), 0x00755A53);  // 00755A4D call [0x00922928]
    c.esp = c.esp + 0xCu;  // 00755A53 add esp, 0x0C
    if (c.eax != 0) {  // 00755A58 jz 0x00755A6C
        W32(c.eax, 0x7F5BA0u);  // 00755A5A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x754B70u);  // 00755A60 mov dword ptr [eax+0x04], 0x754B70
        W32(c.eax + 0x8u, c.esi);  // 00755A67 mov [eax+0x08], esi
        goto loc_00755A6E;  // 00755A6A jmp 0x00755A6E
    }
    c.eax = 0u;  // 00755A6C xor eax, eax
loc_00755A6E:
    Push(c, 0x0u);  // 00755A6E push 0x00
    Push(c, c.eax);  // 00755A70 push eax
    Push(c, c.esi);  // 00755A71 push esi
    Push(c, 0x0u);  // 00755A72 push 0x00
    Push(c, 0x0u);  // 00755A74 push 0x00
    Push(c, 0x0u);  // 00755A76 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00755A7E);  // 00755A78 call [0x0092216C]
    c.eax = R32(0x922030u);  // 00755A7E mov eax, [0x00922030]
    c.esp = c.esp + 0x18u;  // 00755A83 add esp, 0x18
    if (c.eax != 0) {  // 00755A88 jz 0x00755A8F
        c.eax = c.eax + 0x4u;  // 00755A8A add eax, 0x04
        goto loc_00755A91;  // 00755A8D jmp 0x00755A91
    }
    c.eax = 0u;  // 00755A8F xor eax, eax
loc_00755A91:
    c.esi = R32(c.eax);  // 00755A91 mov esi, [eax]
    Push(c, 0xCu);  // 00755A93 push 0x0C
    CallAt(c, R32(0x922928u), 0x00755A9B);  // 00755A95 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00755A9B add esp, 0x04
    if (c.eax != 0) {  // 00755AA0 jz 0x00755AB4
        W32(c.eax, 0x7F5BA0u);  // 00755AA2 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x751EF0u);  // 00755AA8 mov dword ptr [eax+0x04], 0x751EF0
        W32(c.eax + 0x8u, c.esi);  // 00755AAF mov [eax+0x08], esi
        goto loc_00755AB6;  // 00755AB2 jmp 0x00755AB6
    }
    c.eax = 0u;  // 00755AB4 xor eax, eax
loc_00755AB6:
    Push(c, 0x0u);  // 00755AB6 push 0x00
    Push(c, c.eax);  // 00755AB8 push eax
    Push(c, c.esi);  // 00755AB9 push esi
    Push(c, 0x0u);  // 00755ABA push 0x00
    Push(c, 0x0u);  // 00755ABC push 0x00
    Push(c, 0x0u);  // 00755ABE push 0x00
    CallAt(c, R32(0x92216Cu), 0x00755AC6);  // 00755AC0 call [0x0092216C]
    c.ecx = R32(c.esp + 0x54u);  // 00755AC6 mov ecx, [esp+0x54]
    c.esp = c.esp + 0x18u;  // 00755ACA add esp, 0x18
    c.edi = Pop(c);  // 00755ACD pop edi
    c.esi = Pop(c);  // 00755ACE pop esi
    W32(c.fs_base, c.ecx);  // 00755ACF mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00755AD6 pop ebx
    c.esp = c.esp + 0x3Cu;  // 00755AD7 add esp, 0x3C
    return Ret(c);  // 00755ADA ret
}

// BroLvl_eiledorf_Duckshoot_WaitTill_755AE0 (00755AE0): the texts targetname, duckshoot_smith_dest, duckshoot_kelly_dest, SQD_KEL_TAC_13_TheyreFlan, SQD_KEL_TAC_04_EstablishA, duckshoot_chain, duckshoot, SQD_KEL_SUP_03_KeepFiring, SQD_KEL_SUP_06_LetEmHaveI, duckshoot_germans, SQD_SMI_ALC_02_AllClearSe, SQD_KEL_MVT_04_LetsGo; calls ScriptString_FromText, ScriptString_Release, Scr_WaitTill, Scr_Wait, BroLvl_eilendorf_SetTargetnamesFromOrigins, BroScr_KillSpawners, BroLvl_eiledorf_GetEntArray_PtrVector_Assign_PROLOGUE_45C270_7497F0; the script interface's 0x9221CC, 0x922688, 0x92220C, 0x92268C, 0x922618, 0x922928, 0x92216C; an SEH frame
void BroLvl_eiledorf_Duckshoot_WaitTill_755AE0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00755AE0 push 0xFFFFFFFF
    Push(c, 0x366F98u);  // 00755AE2 push 0x366F98
    c.eax = R32(c.fs_base);  // 00755AE7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00755AED push eax
    W32(c.fs_base, c.esp);  // 00755AEE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00755AF5 sub esp, 0x0C
    Push(c, c.ebp);  // 00755AF8 push ebp
    Push(c, c.esi);  // 00755AF9 push esi
    Push(c, c.edi);  // 00755AFA push edi
    Push(c, 0x82DDA8u);  // 00755AFB push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 00755B00 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00755B09);  // 00755B04 call 0x0011EB50
    c.ebp = 0u;  // 00755B09 xor ebp, ebp
    Push(c, 0x81FDC4u);  // 00755B0B push 0x81FDC4
    c.ecx = c.esp + 0x14u;  // 00755B10 lea ecx, [esp+0x14]
    W32(c.esp + 0x24u, c.ebp);  // 00755B14 mov [esp+0x24], ebp
    CallAt(c, 0x0011EB50, 0x00755B1D);  // 00755B18 call 0x0011EB50
    Push(c, c.ebp);  // 00755B1D push ebp
    Push(c, c.ebp);  // 00755B1E push ebp
    c.eax = c.esp + 0x1Cu;  // 00755B1F lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00755B23 push eax
    c.ecx = c.esp + 0x1Cu;  // 00755B24 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00755B28 push ecx
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 00755B29 mov byte ptr [esp+0x30], 0x01
    CallAt(c, R32(0x9221CCu), 0x00755B34);  // 00755B2E call [0x009221CC]
    c.esi = c.esi | 0xFFFFFFFFu;  // 00755B34 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 00755B37 add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0xCu, c.eax);  // 00755B3C mov [esp+0x0C], eax
    if (ua == ub) {  // 00755B40 jnz 0x00755B46
        W32(c.esp + 0xCu, c.ebp);  // 00755B42 mov [esp+0x0C], ebp
    }
    c.edx = R32(0x922030u);  // 00755B46 mov edx, [0x00922030]
    c.eax = R32(c.edx + 0x908u);  // 00755B4C mov eax, [edx+0x908]
    c.ecx = c.esp + 0xCu;  // 00755B52 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00755B56 push ecx
    Push(c, c.eax);  // 00755B57 push eax
    CallAt(c, R32(0x922688u), 0x00755B5E);  // 00755B58 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00755B5E add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00755B61 lea ecx, [esp+0x10]
    W8(c.esp + 0x20u, uint8_t(0x0u));  // 00755B65 mov byte ptr [esp+0x20], 0x00
    CallAt(c, 0x0011D640, 0x00755B6F);  // 00755B6A call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00755B6F lea ecx, [esp+0x14]
    W32(c.esp + 0x20u, c.esi);  // 00755B73 mov [esp+0x20], esi
    CallAt(c, 0x0011D640, 0x00755B7C);  // 00755B77 call 0x0011D640
    Push(c, 0x82DDA8u);  // 00755B7C push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 00755B81 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00755B8A);  // 00755B85 call 0x0011EB50
    Push(c, 0x81FDACu);  // 00755B8A push 0x81FDAC
    c.ecx = c.esp + 0x14u;  // 00755B8F lea ecx, [esp+0x14]
    W32(c.esp + 0x24u, 0x2u);  // 00755B93 mov dword ptr [esp+0x24], 0x02
    CallAt(c, 0x0011EB50, 0x00755BA0);  // 00755B9B call 0x0011EB50
    Push(c, c.ebp);  // 00755BA0 push ebp
    Push(c, c.ebp);  // 00755BA1 push ebp
    c.edx = c.esp + 0x14u;  // 00755BA2 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00755BA6 push edx
    c.eax = c.esp + 0x1Cu;  // 00755BA7 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00755BAB push eax
    W8(c.esp + 0x30u, uint8_t(0x3u));  // 00755BAC mov byte ptr [esp+0x30], 0x03
    CallAt(c, R32(0x9221CCu), 0x00755BB7);  // 00755BB1 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00755BB7 add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x14u, c.eax);  // 00755BBC mov [esp+0x14], eax
    if (ua == ub) {  // 00755BC0 jnz 0x00755BC6
        W32(c.esp + 0x14u, c.ebp);  // 00755BC2 mov [esp+0x14], ebp
    }
    c.ecx = R32(0x922030u);  // 00755BC6 mov ecx, [0x00922030]
    c.eax = R32(c.ecx + 0x848u);  // 00755BCC mov eax, [ecx+0x848]
    c.edx = c.esp + 0x14u;  // 00755BD2 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00755BD6 push edx
    Push(c, c.eax);  // 00755BD7 push eax
    CallAt(c, R32(0x922688u), 0x00755BDE);  // 00755BD8 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00755BDE add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00755BE1 lea ecx, [esp+0x10]
    W8(c.esp + 0x20u, uint8_t(0x2u));  // 00755BE5 mov byte ptr [esp+0x20], 0x02
    CallAt(c, 0x0011D640, 0x00755BEF);  // 00755BEA call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 00755BEF lea ecx, [esp+0x0C]
    W32(c.esp + 0x20u, c.esi);  // 00755BF3 mov [esp+0x20], esi
    CallAt(c, 0x0011D640, 0x00755BFC);  // 00755BF7 call 0x0011D640
    c.eax = 0x32304Cu;  // 00755BFC mov eax, 0x32304C
    Push(c, c.eax);  // 00755C01 push eax
    Push(c, c.ecx);  // 00755C02 push ecx
    c.ecx = R32(0x922030u);  // 00755C03 mov ecx, [0x00922030]
    c.edx = R32(c.ecx + 0x848u);  // 00755C09 mov edx, [ecx+0x848]
    c.eax = c.esp;  // 00755C0F mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00755C11 mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 00755C15 mov [eax], edx
    CallAt(c, 0x0011E570, 0x00755C1C);  // 00755C17 call 0x0011E570
    Push(c, 0x3F800000u);  // 00755C1C push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00755C26);  // 00755C21 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 00755C26 add esp, 0x0C
    Push(c, 0x81FD90u);  // 00755C29 push 0x81FD90
    c.ecx = c.esp + 0x18u;  // 00755C2E lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00755C37);  // 00755C32 call 0x0011EB50
    c.eax = R32(0x922030u);  // 00755C37 mov eax, [0x00922030]
    c.eax = R32(c.eax + 0x848u);  // 00755C3C mov eax, [eax+0x848]
    Push(c, c.ebp);  // 00755C42 push ebp
    Push(c, 0xF7458E42u);  // 00755C43 push 0xF7458E42
    c.ecx = c.esp + 0x1Cu;  // 00755C48 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00755C4C push ecx
    Push(c, c.eax);  // 00755C4D push eax
    W32(c.esp + 0x30u, 0x4u);  // 00755C4E mov dword ptr [esp+0x30], 0x04
    CallAt(c, R32(0x92220Cu), 0x00755C5C);  // 00755C56 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 00755C5C add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 00755C5F lea ecx, [esp+0x14]
    W32(c.esp + 0x20u, c.esi);  // 00755C63 mov [esp+0x20], esi
    CallAt(c, 0x0011D640, 0x00755C6C);  // 00755C67 call 0x0011D640
    c.edx = R32(0x922030u);  // 00755C6C mov edx, [0x00922030]
    c.eax = 0xF7458E42u;  // 00755C72 mov eax, 0xF7458E42
    Push(c, c.eax);  // 00755C77 push eax
    Push(c, c.ecx);  // 00755C78 push ecx
    c.ecx = R32(c.edx + 0x848u);  // 00755C79 mov ecx, [edx+0x848]
    c.eax = c.esp;  // 00755C7F mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00755C81 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 00755C85 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00755C8C);  // 00755C87 call 0x0011E570
    Push(c, 0x3DCCCCCDu);  // 00755C8C push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x00755C96);  // 00755C91 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 00755C96 add esp, 0x0C
    Push(c, 0x81FD74u);  // 00755C99 push 0x81FD74
    c.ecx = c.esp + 0x18u;  // 00755C9E lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00755CA7);  // 00755CA2 call 0x0011EB50
    c.edx = R32(0x922030u);  // 00755CA7 mov edx, [0x00922030]
    c.eax = R32(c.edx + 0x848u);  // 00755CAD mov eax, [edx+0x848]
    Push(c, c.ebp);  // 00755CB3 push ebp
    Push(c, 0xF7458E42u);  // 00755CB4 push 0xF7458E42
    c.ecx = c.esp + 0x1Cu;  // 00755CB9 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00755CBD push ecx
    Push(c, c.eax);  // 00755CBE push eax
    W32(c.esp + 0x30u, 0x5u);  // 00755CBF mov dword ptr [esp+0x30], 0x05
    CallAt(c, R32(0x92220Cu), 0x00755CCD);  // 00755CC7 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 00755CCD add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 00755CD0 lea ecx, [esp+0x14]
    W32(c.esp + 0x20u, c.esi);  // 00755CD4 mov [esp+0x20], esi
    CallAt(c, 0x0011D640, 0x00755CDD);  // 00755CD8 call 0x0011D640
    Push(c, 0x3DCCCCCDu);  // 00755CDD push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x00755CE7);  // 00755CE2 call 0x0011E4F0
    c.edx = R32(0x922030u);  // 00755CE7 mov edx, [0x00922030]
    c.ecx = R32(0x922044u);  // 00755CED mov ecx, [0x00922044]
    c.eax = R32(c.edx + 0x908u);  // 00755CF3 mov eax, [edx+0x908]
    Push(c, c.ecx);  // 00755CF9 push ecx
    Push(c, c.eax);  // 00755CFA push eax
    CallAt(c, R32(0x92268Cu), 0x00755D01);  // 00755CFB call [0x0092268C]
    c.edx = R32(0x922030u);  // 00755D01 mov edx, [0x00922030]
    c.eax = R32(c.edx + 0x848u);  // 00755D07 mov eax, [edx+0x848]
    c.ecx = R32(0x922044u);  // 00755D0D mov ecx, [0x00922044]
    Push(c, c.ecx);  // 00755D13 push ecx
    Push(c, c.eax);  // 00755D14 push eax
    CallAt(c, R32(0x92268Cu), 0x00755D1B);  // 00755D15 call [0x0092268C]
    c.esp = c.esp + 0x14u;  // 00755D1B add esp, 0x14
    Push(c, 0x82DDA8u);  // 00755D1E push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 00755D23 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00755D2C);  // 00755D27 call 0x0011EB50
    Push(c, 0x81FD64u);  // 00755D2C push 0x81FD64
    c.ecx = c.esp + 0x14u;  // 00755D31 lea ecx, [esp+0x14]
    W32(c.esp + 0x24u, 0x6u);  // 00755D35 mov dword ptr [esp+0x24], 0x06
    CallAt(c, 0x0011EB50, 0x00755D42);  // 00755D3D call 0x0011EB50
    Push(c, c.ebp);  // 00755D42 push ebp
    Push(c, c.ebp);  // 00755D43 push ebp
    c.edx = c.esp + 0x14u;  // 00755D44 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00755D48 push edx
    c.eax = c.esp + 0x1Cu;  // 00755D49 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00755D4D push eax
    W8(c.esp + 0x30u, uint8_t(0x7u));  // 00755D4E mov byte ptr [esp+0x30], 0x07
    CallAt(c, R32(0x9221CCu), 0x00755D59);  // 00755D53 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00755D59 add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x14u, c.eax);  // 00755D5E mov [esp+0x14], eax
    if (ua == ub) {  // 00755D62 jnz 0x00755D68
        W32(c.esp + 0x14u, c.ebp);  // 00755D64 mov [esp+0x14], ebp
    }
    c.edx = R32(0x922044u);  // 00755D68 mov edx, [0x00922044]
    c.ecx = c.esp + 0x14u;  // 00755D6E lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00755D72 push ecx
    Push(c, c.edx);  // 00755D73 push edx
    CallAt(c, R32(0x922618u), 0x00755D7A);  // 00755D74 call [0x00922618]
    c.esp = c.esp + 0x8u;  // 00755D7A add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00755D7D lea ecx, [esp+0x10]
    W8(c.esp + 0x20u, uint8_t(0x6u));  // 00755D81 mov byte ptr [esp+0x20], 0x06
    CallAt(c, 0x0011D640, 0x00755D8B);  // 00755D86 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 00755D8B lea ecx, [esp+0x0C]
    W32(c.esp + 0x20u, c.esi);  // 00755D8F mov [esp+0x20], esi
    CallAt(c, 0x0011D640, 0x00755D98);  // 00755D93 call 0x0011D640
    Push(c, 0x3F000000u);  // 00755D98 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x00755DA2);  // 00755D9D call 0x0011E4F0
    c.ecx = c.esp;  // 00755DA2 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00755DA4 mov [esp+0x18], esp
    Push(c, 0x81FD58u);  // 00755DA8 push 0x81FD58
    CallAt(c, 0x0011EB50, 0x00755DB2);  // 00755DAD call 0x0011EB50
    CallAt(c, 0x0074A790, 0x00755DB7);  // 00755DB2 call 0x0074A790
    Push(c, 0x41700000u);  // 00755DB7 push 0x41700000
    CallAt(c, 0x0011E4F0, 0x00755DC1);  // 00755DBC call 0x0011E4F0
    c.esp = c.esp + 0x8u;  // 00755DC1 add esp, 0x08
    Push(c, 0x81FD3Cu);  // 00755DC4 push 0x81FD3C
    c.ecx = c.esp + 0x18u;  // 00755DC9 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00755DD2);  // 00755DCD call 0x0011EB50
    c.eax = R32(0x922030u);  // 00755DD2 mov eax, [0x00922030]
    c.eax = R32(c.eax + 0x848u);  // 00755DD7 mov eax, [eax+0x848]
    Push(c, c.ebp);  // 00755DDD push ebp
    Push(c, 0xF7458E42u);  // 00755DDE push 0xF7458E42
    c.ecx = c.esp + 0x1Cu;  // 00755DE3 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00755DE7 push ecx
    Push(c, c.eax);  // 00755DE8 push eax
    W32(c.esp + 0x30u, 0x8u);  // 00755DE9 mov dword ptr [esp+0x30], 0x08
    CallAt(c, R32(0x92220Cu), 0x00755DF7);  // 00755DF1 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 00755DF7 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 00755DFA lea ecx, [esp+0x14]
    W32(c.esp + 0x20u, c.esi);  // 00755DFE mov [esp+0x20], esi
    CallAt(c, 0x0011D640, 0x00755E07);  // 00755E02 call 0x0011D640
    Push(c, 0x41700000u);  // 00755E07 push 0x41700000
    CallAt(c, 0x0011E4F0, 0x00755E11);  // 00755E0C call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00755E11 add esp, 0x04
    Push(c, 0x80926Cu);  // 00755E14 push 0x80926C
    c.ecx = c.esp + 0x18u;  // 00755E19 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00755E22);  // 00755E1D call 0x0011EB50
    c.edx = R32(0x922030u);  // 00755E22 mov edx, [0x00922030]
    c.eax = R32(c.edx + 0x848u);  // 00755E28 mov eax, [edx+0x848]
    Push(c, c.ebp);  // 00755E2E push ebp
    Push(c, 0xF7458E42u);  // 00755E2F push 0xF7458E42
    c.ecx = c.esp + 0x1Cu;  // 00755E34 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00755E38 push ecx
    Push(c, c.eax);  // 00755E39 push eax
    W32(c.esp + 0x30u, 0x9u);  // 00755E3A mov dword ptr [esp+0x30], 0x09
    CallAt(c, R32(0x92220Cu), 0x00755E48);  // 00755E42 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 00755E48 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 00755E4B lea ecx, [esp+0x14]
    W32(c.esp + 0x20u, c.esi);  // 00755E4F mov [esp+0x20], esi
    CallAt(c, 0x0011D640, 0x00755E58);  // 00755E53 call 0x0011D640
    Push(c, 0x41700000u);  // 00755E58 push 0x41700000
    CallAt(c, 0x0011E4F0, 0x00755E62);  // 00755E5D call 0x0011E4F0
    c.eax = c.esp;  // 00755E62 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00755E64 mov [esp+0x18], esp
    W32(c.eax, 0x44Bu);  // 00755E68 mov dword ptr [eax], 0x44B
    CallAt(c, 0x001A61F0, 0x00755E73);  // 00755E6E call 0x001A61F0
    c.eax = R32(0x922030u);  // 00755E73 mov eax, [0x00922030]
    c.esp = c.esp + 0x4u;  // 00755E78 add esp, 0x04
    if (c.eax != c.ebp) {  // 00755E7D jz 0x00755E84
        c.eax = c.eax + 0x4u;  // 00755E7F add eax, 0x04
        goto loc_00755E86;  // 00755E82 jmp 0x00755E86
    }
    c.eax = 0u;  // 00755E84 xor eax, eax
loc_00755E86:
    c.edi = R32(c.eax);  // 00755E86 mov edi, [eax]
    Push(c, 0xCu);  // 00755E88 push 0x0C
    CallAt(c, R32(0x922928u), 0x00755E90);  // 00755E8A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00755E90 add esp, 0x04
    if (c.eax != c.ebp) {  // 00755E95 jz 0x00755EA9
        W32(c.eax, 0x7F5BA0u);  // 00755E97 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x74C7A0u);  // 00755E9D mov dword ptr [eax+0x04], 0x74C7A0
        W32(c.eax + 0x8u, c.edi);  // 00755EA4 mov [eax+0x08], edi
        goto loc_00755EAB;  // 00755EA7 jmp 0x00755EAB
    }
    c.eax = 0u;  // 00755EA9 xor eax, eax
loc_00755EAB:
    Push(c, c.ebp);  // 00755EAB push ebp
    Push(c, c.eax);  // 00755EAC push eax
    Push(c, c.edi);  // 00755EAD push edi
    Push(c, c.ebp);  // 00755EAE push ebp
    Push(c, c.ebp);  // 00755EAF push ebp
    Push(c, c.ebp);  // 00755EB0 push ebp
    CallAt(c, R32(0x92216Cu), 0x00755EB7);  // 00755EB1 call [0x0092216C]
    c.edi = R32(0x922030u);  // 00755EB7 mov edi, [0x00922030]
    c.esp = c.esp + 0x18u;  // 00755EBD add esp, 0x18
    if (c.edi != c.ebp) {  // 00755EC2 jz 0x00755EC9
        c.edi = c.edi + 0x4u;  // 00755EC4 add edi, 0x04
        goto loc_00755ECB;  // 00755EC7 jmp 0x00755ECB
    }
    c.edi = 0u;  // 00755EC9 xor edi, edi
loc_00755ECB:
    c.eax = 0x8C12F43u;  // 00755ECB mov eax, 0x8C12F43
    Push(c, c.eax);  // 00755ED0 push eax
    Push(c, c.ecx);  // 00755ED1 push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 00755ED2 mov [esp+0x1C], esp
    c.eax = c.esp;  // 00755ED6 mov eax, esp
    Push(c, c.ecx);  // 00755ED8 push ecx
    c.ecx = c.esp;  // 00755ED9 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00755EDB mov [esp+0x20], esp
    Push(c, 0x81F1E0u);  // 00755EDF push 0x81F1E0
    W32(c.eax, 0x1u);  // 00755EE4 mov dword ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x00755EEF);  // 00755EEA call 0x0011EB50
    c.edx = R32(c.edi);  // 00755EEF mov edx, [edi]
    Push(c, c.ecx);  // 00755EF1 push ecx
    c.eax = c.esp;  // 00755EF2 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00755EF4 mov [esp+0x24], esp
    W32(c.eax, c.edx);  // 00755EF8 mov [eax], edx
    CallAt(c, 0x007497F0, 0x00755EFF);  // 00755EFA call 0x007497F0
    c.esp = c.esp + 0x10u;  // 00755EFF add esp, 0x10
    Push(c, 0x81D3E4u);  // 00755F02 push 0x81D3E4
    c.ecx = c.esp + 0x18u;  // 00755F07 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00755F10);  // 00755F0B call 0x0011EB50
    c.eax = R32(0x922030u);  // 00755F10 mov eax, [0x00922030]
    c.eax = R32(c.eax + 0x908u);  // 00755F15 mov eax, [eax+0x908]
    Push(c, c.ebp);  // 00755F1B push ebp
    Push(c, 0xF7458E42u);  // 00755F1C push 0xF7458E42
    c.ecx = c.esp + 0x1Cu;  // 00755F21 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00755F25 push ecx
    Push(c, c.eax);  // 00755F26 push eax
    W32(c.esp + 0x30u, 0xAu);  // 00755F27 mov dword ptr [esp+0x30], 0x0A
    CallAt(c, R32(0x92220Cu), 0x00755F35);  // 00755F2F call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 00755F35 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 00755F38 lea ecx, [esp+0x14]
    W32(c.esp + 0x20u, c.esi);  // 00755F3C mov [esp+0x20], esi
    CallAt(c, 0x0011D640, 0x00755F45);  // 00755F40 call 0x0011D640
    c.edx = R32(0x922030u);  // 00755F45 mov edx, [0x00922030]
    c.eax = 0xF7458E42u;  // 00755F4B mov eax, 0xF7458E42
    Push(c, c.eax);  // 00755F50 push eax
    Push(c, c.ecx);  // 00755F51 push ecx
    c.ecx = R32(c.edx + 0x908u);  // 00755F52 mov ecx, [edx+0x908]
    c.eax = c.esp;  // 00755F58 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00755F5A mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 00755F5E mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00755F65);  // 00755F60 call 0x0011E570
    Push(c, 0x3F000000u);  // 00755F65 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x00755F6F);  // 00755F6A call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 00755F6F add esp, 0x0C
    Push(c, 0x815780u);  // 00755F72 push 0x815780
    c.ecx = c.esp + 0x18u;  // 00755F77 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00755F80);  // 00755F7B call 0x0011EB50
    c.edx = R32(0x922030u);  // 00755F80 mov edx, [0x00922030]
    c.eax = R32(c.edx + 0x848u);  // 00755F86 mov eax, [edx+0x848]
    Push(c, c.ebp);  // 00755F8C push ebp
    Push(c, 0xF7458E42u);  // 00755F8D push 0xF7458E42
    c.ecx = c.esp + 0x1Cu;  // 00755F92 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00755F96 push ecx
    Push(c, c.eax);  // 00755F97 push eax
    W32(c.esp + 0x30u, 0xBu);  // 00755F98 mov dword ptr [esp+0x30], 0x0B
    CallAt(c, R32(0x92220Cu), 0x00755FA6);  // 00755FA0 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 00755FA6 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 00755FA9 lea ecx, [esp+0x14]
    W32(c.esp + 0x20u, c.esi);  // 00755FAD mov [esp+0x20], esi
    CallAt(c, 0x0011D640, 0x00755FB6);  // 00755FB1 call 0x0011D640
    c.edx = R32(0x922030u);  // 00755FB6 mov edx, [0x00922030]
    c.eax = 0xF7458E42u;  // 00755FBC mov eax, 0xF7458E42
    Push(c, c.eax);  // 00755FC1 push eax
    Push(c, c.ecx);  // 00755FC2 push ecx
    c.ecx = R32(c.edx + 0x848u);  // 00755FC3 mov ecx, [edx+0x848]
    c.eax = c.esp;  // 00755FC9 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00755FCB mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 00755FCF mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00755FD6);  // 00755FD1 call 0x0011E570
    c.eax = R32(0x922030u);  // 00755FD6 mov eax, [0x00922030]
    c.esp = c.esp + 0x8u;  // 00755FDB add esp, 0x08
    if (c.eax != c.ebp) {  // 00755FE0 jz 0x00755FE7
        c.eax = c.eax + 0x4u;  // 00755FE2 add eax, 0x04
        goto loc_00755FE9;  // 00755FE5 jmp 0x00755FE9
    }
    c.eax = 0u;  // 00755FE7 xor eax, eax
loc_00755FE9:
    c.esi = R32(c.eax);  // 00755FE9 mov esi, [eax]
    Push(c, 0xCu);  // 00755FEB push 0x0C
    CallAt(c, R32(0x922928u), 0x00755FF3);  // 00755FED call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00755FF3 add esp, 0x04
    if (c.eax != c.ebp) {  // 00755FF8 jz 0x0075600C
        W32(c.eax, 0x7F5BA0u);  // 00755FFA mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x754B70u);  // 00756000 mov dword ptr [eax+0x04], 0x754B70
        W32(c.eax + 0x8u, c.esi);  // 00756007 mov [eax+0x08], esi
        goto loc_0075600E;  // 0075600A jmp 0x0075600E
    }
    c.eax = 0u;  // 0075600C xor eax, eax
loc_0075600E:
    Push(c, c.ebp);  // 0075600E push ebp
    Push(c, c.eax);  // 0075600F push eax
    Push(c, c.esi);  // 00756010 push esi
    Push(c, c.ebp);  // 00756011 push ebp
    Push(c, c.ebp);  // 00756012 push ebp
    Push(c, c.ebp);  // 00756013 push ebp
    CallAt(c, R32(0x92216Cu), 0x0075601A);  // 00756014 call [0x0092216C]
    c.ecx = R32(c.esp + 0x30u);  // 0075601A mov ecx, [esp+0x30]
    c.esp = c.esp + 0x18u;  // 0075601E add esp, 0x18
    c.edi = Pop(c);  // 00756021 pop edi
    c.esi = Pop(c);  // 00756022 pop esi
    W32(c.fs_base, c.ecx);  // 00756023 mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 0075602A pop ebp
    c.esp = c.esp + 0x18u;  // 0075602B add esp, 0x18
    return Ret(c);  // 0075602E ret
}

// BroLvl_eiledorf_Event1SquadSpots_WaitTill_75A020 (0075A020): a piece of BroLvl_eilendorf_Event1SquadSpots (+0x830); the texts trench_T_approach, EIL_ADDL05_SMI_Wegottatak, targetname, intersection_chain, cemetary_germans4, intersection_clear, intersection_germans, nb_walk2, trench3a_clear, trench3a_germans, south_trench_chain2, trench3b_germans, mg_german1, entering_fv1; calls ScriptString_FromText, ScriptString_Release, Scr_WaitTill, BroLvl_eiledorf_DamageAliveInArray, BroLvl_eiledorf_WaitLoop_7498F0, Scr_Wait, Scr_StartThread_ent_str_PROLOGUE, BroLvl_eiledorf_GetEntArray_PtrVector_Assign_PROLOGUE_45C270_749A00; the script interface's 0x922928, 0x92216C, 0x9221C4, 0x922214, 0x9221A4, 0x92220C, 0x9221CC, 0x922618; an SEH frame
void BroLvl_eiledorf_Event1SquadSpots_WaitTill_75A020(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 0075A020 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0075A026 push 0xFFFFFFFF
    Push(c, 0x36753Eu);  // 0075A028 push 0x36753E
    Push(c, c.eax);  // 0075A02D push eax
    c.eax = R32(0x922030u);  // 0075A02E mov eax, [0x00922030]
    W32(c.fs_base, c.esp);  // 0075A033 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 0075A03A sub esp, 0x18
    Push(c, c.ebx);  // 0075A03D push ebx
    Push(c, c.ebp);  // 0075A03E push ebp
    Push(c, c.esi);  // 0075A03F push esi
    Push(c, c.edi);  // 0075A040 push edi
    c.edi = 0u;  // 0075A041 xor edi, edi
    if (c.eax != c.edi) {  // 0075A045 jz 0x0075A04C
        c.eax = c.eax + 0x4u;  // 0075A047 add eax, 0x04
        goto loc_0075A04E;  // 0075A04A jmp 0x0075A04E
    }
    c.eax = 0u;  // 0075A04C xor eax, eax
loc_0075A04E:
    c.esi = R32(c.eax);  // 0075A04E mov esi, [eax]
    Push(c, 0xCu);  // 0075A050 push 0x0C
    CallAt(c, R32(0x922928u), 0x0075A058);  // 0075A052 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0075A058 add esp, 0x04
    if (c.eax != c.edi) {  // 0075A05D jz 0x0075A071
        W32(c.eax, 0x7F5BA0u);  // 0075A05F mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x74BB50u);  // 0075A065 mov dword ptr [eax+0x04], 0x74BB50
        W32(c.eax + 0x8u, c.esi);  // 0075A06C mov [eax+0x08], esi
        goto loc_0075A073;  // 0075A06F jmp 0x0075A073
    }
    c.eax = 0u;  // 0075A071 xor eax, eax
loc_0075A073:
    Push(c, c.edi);  // 0075A073 push edi
    Push(c, c.eax);  // 0075A074 push eax
    Push(c, c.esi);  // 0075A075 push esi
    Push(c, c.edi);  // 0075A076 push edi
    Push(c, c.edi);  // 0075A077 push edi
    Push(c, c.edi);  // 0075A078 push edi
    CallAt(c, R32(0x92216Cu), 0x0075A07F);  // 0075A079 call [0x0092216C]
    c.eax = R32(0x922030u);  // 0075A07F mov eax, [0x00922030]
    c.esp = c.esp + 0x18u;  // 0075A084 add esp, 0x18
    if (c.eax != c.edi) {  // 0075A089 jz 0x0075A090
        c.eax = c.eax + 0x4u;  // 0075A08B add eax, 0x04
        goto loc_0075A092;  // 0075A08E jmp 0x0075A092
    }
    c.eax = 0u;  // 0075A090 xor eax, eax
loc_0075A092:
    c.esi = R32(c.eax);  // 0075A092 mov esi, [eax]
    Push(c, 0xCu);  // 0075A094 push 0x0C
    CallAt(c, R32(0x922928u), 0x0075A09C);  // 0075A096 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0075A09C add esp, 0x04
    if (c.eax != c.edi) {  // 0075A0A1 jz 0x0075A0B5
        W32(c.eax, 0x7F5BA0u);  // 0075A0A3 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x73F4D0u);  // 0075A0A9 mov dword ptr [eax+0x04], 0x73F4D0
        W32(c.eax + 0x8u, c.esi);  // 0075A0B0 mov [eax+0x08], esi
        goto loc_0075A0B7;  // 0075A0B3 jmp 0x0075A0B7
    }
    c.eax = 0u;  // 0075A0B5 xor eax, eax
loc_0075A0B7:
    Push(c, c.edi);  // 0075A0B7 push edi
    Push(c, c.eax);  // 0075A0B8 push eax
    Push(c, c.esi);  // 0075A0B9 push esi
    Push(c, c.edi);  // 0075A0BA push edi
    Push(c, c.edi);  // 0075A0BB push edi
    Push(c, c.edi);  // 0075A0BC push edi
    CallAt(c, R32(0x92216Cu), 0x0075A0C3);  // 0075A0BD call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0075A0C3 add esp, 0x18
    Push(c, 0x81E6D8u);  // 0075A0C6 push 0x81E6D8
    c.ecx = c.esp + 0x14u;  // 0075A0CB lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0075A0D4);  // 0075A0CF call 0x0011EB50
    Push(c, 0x1u);  // 0075A0D4 push 0x01
    Push(c, c.edi);  // 0075A0D6 push edi
    Push(c, c.edi);  // 0075A0D7 push edi
    c.eax = c.esp + 0x1Cu;  // 0075A0D8 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0075A0DC push 0xD786B4C
    Push(c, c.eax);  // 0075A0E1 push eax
    W32(c.esp + 0x44u, c.edi);  // 0075A0E2 mov [esp+0x44], edi
    CallAt(c, R32(0x9221C4u), 0x0075A0EC);  // 0075A0E6 call [0x009221C4]
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 0075A0EC or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 0075A0EF add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0075A0F2 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 0075A0F6 mov esi, eax
    W32(c.esp + 0x30u, c.ebp);  // 0075A0F8 mov [esp+0x30], ebp
    CallAt(c, 0x0011D640, 0x0075A101);  // 0075A0FC call 0x0011D640
    Push(c, c.esi);  // 0075A101 push esi
    CallAt(c, R32(0x922214u), 0x0075A108);  // 0075A102 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0075A108 add esp, 0x04
    if (c.eax != 0) {  // 0075A10D jz 0x0075A126
        c.eax = 0xE2A210CFu;  // 0075A10F mov eax, 0xE2A210CF
        Push(c, c.eax);  // 0075A114 push eax
        Push(c, c.ecx);  // 0075A115 push ecx
        c.eax = c.esp;  // 0075A116 mov eax, esp
        W32(c.esp + 0x20u, c.esp);  // 0075A118 mov [esp+0x20], esp
        W32(c.eax, c.esi);  // 0075A11C mov [eax], esi
        CallAt(c, 0x0011E570, 0x0075A123);  // 0075A11E call 0x0011E570
        c.esp = c.esp + 0x8u;  // 0075A123 add esp, 0x08
    }
    c.eax = R32(0x922030u);  // 0075A126 mov eax, [0x00922030]
    if (c.eax != c.edi) {  // 0075A12D jz 0x0075A134
        c.eax = c.eax + 0x4u;  // 0075A12F add eax, 0x04
        goto loc_0075A136;  // 0075A132 jmp 0x0075A136
    }
    c.eax = 0u;  // 0075A134 xor eax, eax
loc_0075A136:
    c.eax = R32(c.eax);  // 0075A136 mov eax, [eax]
    Push(c, 0x653ADF3Au);  // 0075A138 push 0x653ADF3A
    Push(c, c.eax);  // 0075A13D push eax
    CallAt(c, R32(0x9221A4u), 0x0075A144);  // 0075A13E call [0x009221A4]
    c.eax = R32(0x922030u);  // 0075A144 mov eax, [0x00922030]
    c.esp = c.esp + 0x8u;  // 0075A149 add esp, 0x08
    if (c.eax != c.edi) {  // 0075A14E jz 0x0075A155
        c.eax = c.eax + 0x4u;  // 0075A150 add eax, 0x04
        goto loc_0075A157;  // 0075A153 jmp 0x0075A157
    }
    c.eax = 0u;  // 0075A155 xor eax, eax
loc_0075A157:
    c.esi = R32(c.eax);  // 0075A157 mov esi, [eax]
    Push(c, 0xCu);  // 0075A159 push 0x0C
    CallAt(c, R32(0x922928u), 0x0075A161);  // 0075A15B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0075A161 add esp, 0x04
    if (c.eax != c.edi) {  // 0075A166 jz 0x0075A17A
        W32(c.eax, 0x7F5BA0u);  // 0075A168 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x7573D0u);  // 0075A16E mov dword ptr [eax+0x04], 0x7573D0
        W32(c.eax + 0x8u, c.esi);  // 0075A175 mov [eax+0x08], esi
        goto loc_0075A17C;  // 0075A178 jmp 0x0075A17C
    }
    c.eax = 0u;  // 0075A17A xor eax, eax
loc_0075A17C:
    Push(c, c.edi);  // 0075A17C push edi
    Push(c, c.eax);  // 0075A17D push eax
    Push(c, c.esi);  // 0075A17E push esi
    Push(c, c.edi);  // 0075A17F push edi
    Push(c, c.edi);  // 0075A180 push edi
    Push(c, c.edi);  // 0075A181 push edi
    CallAt(c, R32(0x92216Cu), 0x0075A188);  // 0075A182 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0075A188 add esp, 0x18
    Push(c, 0x8202E0u);  // 0075A18B push 0x8202E0
    c.ecx = c.esp + 0x14u;  // 0075A190 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0075A199);  // 0075A194 call 0x0011EB50
    c.ecx = R32(0x922030u);  // 0075A199 mov ecx, [0x00922030]
    c.eax = R32(c.ecx + 0x908u);  // 0075A19F mov eax, [ecx+0x908]
    Push(c, c.edi);  // 0075A1A5 push edi
    Push(c, c.edi);  // 0075A1A6 push edi
    c.edx = c.esp + 0x18u;  // 0075A1A7 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0075A1AB push edx
    Push(c, c.eax);  // 0075A1AC push eax
    W32(c.esp + 0x40u, 0x1u);  // 0075A1AD mov dword ptr [esp+0x40], 0x01
    CallAt(c, R32(0x92220Cu), 0x0075A1BB);  // 0075A1B5 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0075A1BB add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 0075A1BE lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, c.ebp);  // 0075A1C2 mov [esp+0x30], ebp
    CallAt(c, 0x0011D640, 0x0075A1CB);  // 0075A1C6 call 0x0011D640
    Push(c, 0x82DDA8u);  // 0075A1CB push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 0075A1D0 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0075A1D9);  // 0075A1D4 call 0x0011EB50
    c.ebx = 0x2u;  // 0075A1D9 mov ebx, 0x02
    Push(c, 0x8202CCu);  // 0075A1DE push 0x8202CC
    c.ecx = c.esp + 0x18u;  // 0075A1E3 lea ecx, [esp+0x18]
    W32(c.esp + 0x34u, c.ebx);  // 0075A1E7 mov [esp+0x34], ebx
    CallAt(c, 0x0011EB50, 0x0075A1F0);  // 0075A1EB call 0x0011EB50
    Push(c, c.edi);  // 0075A1F0 push edi
    Push(c, c.edi);  // 0075A1F1 push edi
    c.eax = c.esp + 0x20u;  // 0075A1F2 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0075A1F6 push eax
    c.ecx = c.esp + 0x20u;  // 0075A1F7 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0075A1FB push ecx
    W8(c.esp + 0x40u, uint8_t(0x3u));  // 0075A1FC mov byte ptr [esp+0x40], 0x03
    CallAt(c, R32(0x9221CCu), 0x0075A207);  // 0075A201 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0075A207 add esp, 0x10
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x10u, c.eax);  // 0075A20C mov [esp+0x10], eax
    if (ua == ub) {  // 0075A210 jnz 0x0075A216
        W32(c.esp + 0x10u, c.edi);  // 0075A212 mov [esp+0x10], edi
    }
    c.eax = R32(0x922044u);  // 0075A216 mov eax, [0x00922044]
    c.edx = c.esp + 0x10u;  // 0075A21B lea edx, [esp+0x10]
    Push(c, c.edx);  // 0075A21F push edx
    Push(c, c.eax);  // 0075A220 push eax
    CallAt(c, R32(0x922618u), 0x0075A227);  // 0075A221 call [0x00922618]
    c.esp = c.esp + 0x8u;  // 0075A227 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0075A22A lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 0075A22E mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x0075A237);  // 0075A232 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 0075A237 lea ecx, [esp+0x18]
    W32(c.esp + 0x30u, c.ebp);  // 0075A23B mov [esp+0x30], ebp
    CallAt(c, 0x0011D640, 0x0075A244);  // 0075A23F call 0x0011D640
    Push(c, c.ecx);  // 0075A244 push ecx
    c.ecx = c.esp;  // 0075A245 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0075A247 mov [esp+0x1C], esp
    Push(c, 0x81EFA8u);  // 0075A24B push 0x81EFA8
    CallAt(c, 0x0011EB50, 0x0075A255);  // 0075A250 call 0x0011EB50
    CallAt(c, 0x00749AE0, 0x0075A25A);  // 0075A255 call 0x00749AE0
    c.eax = R32(0x922030u);  // 0075A25A mov eax, [0x00922030]
    c.esp = c.esp + 0x4u;  // 0075A25F add esp, 0x04
    if (c.eax != c.edi) {  // 0075A264 jz 0x0075A26B
        c.esi = c.eax + 0x4u;  // 0075A266 lea esi, [eax+0x04]
        goto loc_0075A26D;  // 0075A269 jmp 0x0075A26D
    }
    c.esi = 0u;  // 0075A26B xor esi, esi
loc_0075A26D:
    Push(c, c.ecx);  // 0075A26D push ecx
    c.ecx = c.esp;  // 0075A26E mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0075A270 mov [esp+0x1C], esp
    Push(c, 0x8202B8u);  // 0075A274 push 0x8202B8
    CallAt(c, 0x0011EB50, 0x0075A27E);  // 0075A279 call 0x0011EB50
    Push(c, c.ecx);  // 0075A27E push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 0075A27F mov [esp+0x1C], esp
    c.eax = c.esp;  // 0075A283 mov eax, esp
    Push(c, c.ecx);  // 0075A285 push ecx
    c.ecx = c.esp;  // 0075A286 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0075A288 mov [esp+0x20], esp
    Push(c, 0x81F100u);  // 0075A28C push 0x81F100
    W32(c.esp + 0x40u, 0x4u);  // 0075A291 mov dword ptr [esp+0x40], 0x04
    W32(c.eax, c.ebx);  // 0075A299 mov [eax], ebx
    CallAt(c, 0x0011EB50, 0x0075A2A0);  // 0075A29B call 0x0011EB50
    Push(c, c.ecx);  // 0075A2A0 push ecx
    c.ecx = R32(c.esi);  // 0075A2A1 mov ecx, [esi]
    c.eax = c.esp;  // 0075A2A3 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0075A2A5 mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 0075A2A9 mov [eax], ecx
    W32(c.esp + 0x40u, c.ebp);  // 0075A2AB mov [esp+0x40], ebp
    CallAt(c, 0x007498F0, 0x0075A2B4);  // 0075A2AF call 0x007498F0
    c.eax = R32(0x922030u);  // 0075A2B4 mov eax, [0x00922030]
    c.esp = c.esp + 0x10u;  // 0075A2B9 add esp, 0x10
    if (c.eax != c.edi) {  // 0075A2BE jz 0x0075A2C5
        c.eax = c.eax + 0x4u;  // 0075A2C0 add eax, 0x04
        goto loc_0075A2C7;  // 0075A2C3 jmp 0x0075A2C7
    }
    c.eax = 0u;  // 0075A2C5 xor eax, eax
loc_0075A2C7:
    c.eax = R32(c.eax);  // 0075A2C7 mov eax, [eax]
    Push(c, 0xA6158348u);  // 0075A2C9 push 0xA6158348
    Push(c, c.eax);  // 0075A2CE push eax
    CallAt(c, R32(0x9221A4u), 0x0075A2D5);  // 0075A2CF call [0x009221A4]
    Push(c, 0x3F800000u);  // 0075A2D5 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0075A2DF);  // 0075A2DA call 0x0011E4F0
    c.eax = R32(0x922030u);  // 0075A2DF mov eax, [0x00922030]
    c.esp = c.esp + 0xCu;  // 0075A2E4 add esp, 0x0C
    if (c.eax != c.edi) {  // 0075A2E9 jz 0x0075A2F0
        c.eax = c.eax + 0x4u;  // 0075A2EB add eax, 0x04
        goto loc_0075A2F2;  // 0075A2EE jmp 0x0075A2F2
    }
    c.eax = 0u;  // 0075A2F0 xor eax, eax
loc_0075A2F2:
    c.esi = R32(c.eax);  // 0075A2F2 mov esi, [eax]
    Push(c, 0xCu);  // 0075A2F4 push 0x0C
    CallAt(c, R32(0x922928u), 0x0075A2FC);  // 0075A2F6 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0075A2FC add esp, 0x04
    if (c.eax != c.edi) {  // 0075A301 jz 0x0075A315
        W32(c.eax, 0x7F5BA0u);  // 0075A303 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x74B9E0u);  // 0075A309 mov dword ptr [eax+0x04], 0x74B9E0
        W32(c.eax + 0x8u, c.esi);  // 0075A310 mov [eax+0x08], esi
        goto loc_0075A317;  // 0075A313 jmp 0x0075A317
    }
    c.eax = 0u;  // 0075A315 xor eax, eax
loc_0075A317:
    Push(c, c.edi);  // 0075A317 push edi
    Push(c, c.eax);  // 0075A318 push eax
    Push(c, c.esi);  // 0075A319 push esi
    Push(c, c.edi);  // 0075A31A push edi
    Push(c, c.edi);  // 0075A31B push edi
    Push(c, c.edi);  // 0075A31C push edi
    CallAt(c, R32(0x92216Cu), 0x0075A323);  // 0075A31D call [0x0092216C]
    c.edx = R32(0x922030u);  // 0075A323 mov edx, [0x00922030]
    LoadSS(c, 0, R32(0x83ECD0u));  // 0075A329 movss xmm0, dword ptr [0x0083ECD0]
    W32(c.edx + 0x99Cu, c.xmm[0].u[0]);  // 0075A331 movss [edx+0x99C], xmm0
    c.eax = R32(0x922030u);  // 0075A339 mov eax, [0x00922030]
    LoadSS(c, 0, R32(0x83EB98u));  // 0075A33E movss xmm0, dword ptr [0x0083EB98]
    W32(c.eax + 0x888u, c.xmm[0].u[0]);  // 0075A346 movss [eax+0x888], xmm0
    c.ecx = R32(0x922030u);  // 0075A34E mov ecx, [0x00922030]
    LoadSS(c, 0, R32(0x8137B0u));  // 0075A354 movss xmm0, dword ptr [0x008137B0]
    W32(c.ecx + 0x97Cu, c.xmm[0].u[0]);  // 0075A35C movss [ecx+0x97C], xmm0
    c.eax = R32(0x922030u);  // 0075A364 mov eax, [0x00922030]
    c.esp = c.esp + 0x18u;  // 0075A369 add esp, 0x18
    if (c.eax != c.edi) {  // 0075A36E jz 0x0075A375
        c.esi = c.eax + 0x4u;  // 0075A370 lea esi, [eax+0x04]
        goto loc_0075A377;  // 0075A373 jmp 0x0075A377
    }
    c.esi = 0u;  // 0075A375 xor esi, esi
loc_0075A377:
    Push(c, 0x8202ACu);  // 0075A377 push 0x8202AC
    c.ecx = c.esp + 0x1Cu;  // 0075A37C lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0075A385);  // 0075A380 call 0x0011EB50
    c.edx = R32(c.esi);  // 0075A385 mov edx, [esi]
    Push(c, c.eax);  // 0075A387 push eax
    Push(c, c.ecx);  // 0075A388 push ecx
    c.eax = c.esp;  // 0075A389 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0075A38B mov [esp+0x1C], esp
    Push(c, 0x74A330u);  // 0075A38F push 0x74A330
    Push(c, c.edi);  // 0075A394 push edi
    Push(c, c.edi);  // 0075A395 push edi
    Push(c, c.edi);  // 0075A396 push edi
    Push(c, c.edi);  // 0075A397 push edi
    W32(c.esp + 0x4Cu, 0x5u);  // 0075A398 mov dword ptr [esp+0x4C], 0x05
    W32(c.eax, c.edx);  // 0075A3A0 mov [eax], edx
    CallAt(c, 0x0045A7C0, 0x0075A3A7);  // 0075A3A2 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 0075A3A7 add esp, 0x1C
    c.ecx = c.esp + 0x18u;  // 0075A3AA lea ecx, [esp+0x18]
    W32(c.esp + 0x30u, c.ebp);  // 0075A3AE mov [esp+0x30], ebp
    CallAt(c, 0x0011D640, 0x0075A3B7);  // 0075A3B2 call 0x0011D640
    c.eax = R32(0x922030u);  // 0075A3B7 mov eax, [0x00922030]
    if (c.eax != c.edi) {  // 0075A3BE jz 0x0075A3C5
        c.esi = c.eax + 0x4u;  // 0075A3C0 lea esi, [eax+0x04]
        goto loc_0075A3C7;  // 0075A3C3 jmp 0x0075A3C7
    }
    c.esi = 0u;  // 0075A3C5 xor esi, esi
loc_0075A3C7:
    Push(c, c.ecx);  // 0075A3C7 push ecx
    c.ecx = c.esp;  // 0075A3C8 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0075A3CA mov [esp+0x1C], esp
    Push(c, 0x82029Cu);  // 0075A3CE push 0x82029C
    CallAt(c, 0x0011EB50, 0x0075A3D8);  // 0075A3D3 call 0x0011EB50
    Push(c, c.ecx);  // 0075A3D8 push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 0075A3D9 mov [esp+0x1C], esp
    c.eax = c.esp;  // 0075A3DD mov eax, esp
    Push(c, c.ecx);  // 0075A3DF push ecx
    c.ecx = c.esp;  // 0075A3E0 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0075A3E2 mov [esp+0x20], esp
    Push(c, 0x81F0ECu);  // 0075A3E6 push 0x81F0EC
    W32(c.esp + 0x40u, 0x6u);  // 0075A3EB mov dword ptr [esp+0x40], 0x06
    W32(c.eax, 0x1u);  // 0075A3F3 mov dword ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x0075A3FE);  // 0075A3F9 call 0x0011EB50
    Push(c, c.ecx);  // 0075A3FE push ecx
    c.ecx = R32(c.esi);  // 0075A3FF mov ecx, [esi]
    c.eax = c.esp;  // 0075A401 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0075A403 mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 0075A407 mov [eax], ecx
    W32(c.esp + 0x40u, c.ebp);  // 0075A409 mov [esp+0x40], ebp
    CallAt(c, 0x007498F0, 0x0075A412);  // 0075A40D call 0x007498F0
    c.edx = R32(0x922030u);  // 0075A412 mov edx, [0x00922030]
    W8(c.edx + 0x8D0u, uint8_t(0x1u));  // 0075A418 mov byte ptr [edx+0x8D0], 0x01
    c.eax = R32(0x922030u);  // 0075A41F mov eax, [0x00922030]
    c.esp = c.esp + 0x10u;  // 0075A424 add esp, 0x10
    if (c.eax != c.edi) {  // 0075A429 jz 0x0075A430
        c.eax = c.eax + 0x4u;  // 0075A42B add eax, 0x04
        goto loc_0075A432;  // 0075A42E jmp 0x0075A432
    }
    c.eax = 0u;  // 0075A430 xor eax, eax
loc_0075A432:
    c.eax = R32(c.eax);  // 0075A432 mov eax, [eax]
    Push(c, 0xDD32B51Eu);  // 0075A434 push 0xDD32B51E
    Push(c, c.eax);  // 0075A439 push eax
    CallAt(c, R32(0x9221A4u), 0x0075A440);  // 0075A43A call [0x009221A4]
    Push(c, 0x3F800000u);  // 0075A440 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0075A44A);  // 0075A445 call 0x0011E4F0
    c.eax = R32(0x922030u);  // 0075A44A mov eax, [0x00922030]
    c.esp = c.esp + 0xCu;  // 0075A44F add esp, 0x0C
    if (c.eax != c.edi) {  // 0075A454 jz 0x0075A45B
        c.eax = c.eax + 0x4u;  // 0075A456 add eax, 0x04
        goto loc_0075A45D;  // 0075A459 jmp 0x0075A45D
    }
    c.eax = 0u;  // 0075A45B xor eax, eax
loc_0075A45D:
    c.eax = R32(c.eax);  // 0075A45D mov eax, [eax]
    Push(c, 0xDB96A860u);  // 0075A45F push 0xDB96A860
    Push(c, c.eax);  // 0075A464 push eax
    CallAt(c, R32(0x9221A4u), 0x0075A46B);  // 0075A465 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 0075A46B add esp, 0x08
    Push(c, 0x82DDA8u);  // 0075A46E push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0075A473 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0075A47C);  // 0075A477 call 0x0011EB50
    c.ebx = 0x7u;  // 0075A47C mov ebx, 0x07
    Push(c, 0x820288u);  // 0075A481 push 0x820288
    c.ecx = c.esp + 0x18u;  // 0075A486 lea ecx, [esp+0x18]
    W32(c.esp + 0x34u, c.ebx);  // 0075A48A mov [esp+0x34], ebx
    CallAt(c, 0x0011EB50, 0x0075A493);  // 0075A48E call 0x0011EB50
    Push(c, c.edi);  // 0075A493 push edi
    Push(c, c.edi);  // 0075A494 push edi
    c.eax = c.esp + 0x18u;  // 0075A495 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0075A499 push eax
    c.ecx = c.esp + 0x20u;  // 0075A49A lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0075A49E push ecx
    W8(c.esp + 0x40u, uint8_t(0x8u));  // 0075A49F mov byte ptr [esp+0x40], 0x08
    CallAt(c, R32(0x9221CCu), 0x0075A4AA);  // 0075A4A4 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0075A4AA add esp, 0x10
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x18u, c.eax);  // 0075A4AF mov [esp+0x18], eax
    if (ua == ub) {  // 0075A4B3 jnz 0x0075A4B9
        W32(c.esp + 0x18u, c.edi);  // 0075A4B5 mov [esp+0x18], edi
    }
    c.eax = R32(0x922044u);  // 0075A4B9 mov eax, [0x00922044]
    c.edx = c.esp + 0x18u;  // 0075A4BE lea edx, [esp+0x18]
    Push(c, c.edx);  // 0075A4C2 push edx
    Push(c, c.eax);  // 0075A4C3 push eax
    CallAt(c, R32(0x922618u), 0x0075A4CA);  // 0075A4C4 call [0x00922618]
    c.esp = c.esp + 0x8u;  // 0075A4CA add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0075A4CD lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 0075A4D1 mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x0075A4DA);  // 0075A4D5 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0075A4DA lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, c.ebp);  // 0075A4DE mov [esp+0x30], ebp
    CallAt(c, 0x0011D640, 0x0075A4E7);  // 0075A4E2 call 0x0011D640
    c.eax = R32(0x922030u);  // 0075A4E7 mov eax, [0x00922030]
    if (c.eax != c.edi) {  // 0075A4EE jz 0x0075A4F5
        c.esi = c.eax + 0x4u;  // 0075A4F0 lea esi, [eax+0x04]
        goto loc_0075A4F7;  // 0075A4F3 jmp 0x0075A4F7
    }
    c.esi = 0u;  // 0075A4F5 xor esi, esi
loc_0075A4F7:
    Push(c, c.ecx);  // 0075A4F7 push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 0075A4F8 mov [esp+0x1C], esp
    c.eax = c.esp;  // 0075A4FC mov eax, esp
    Push(c, c.ecx);  // 0075A4FE push ecx
    c.ecx = c.esp;  // 0075A4FF mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0075A501 mov [esp+0x20], esp
    Push(c, 0x81F0D8u);  // 0075A505 push 0x81F0D8
    W32(c.eax, 0x1u);  // 0075A50A mov dword ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x0075A515);  // 0075A510 call 0x0011EB50
    Push(c, c.ecx);  // 0075A515 push ecx
    c.ecx = R32(c.esi);  // 0075A516 mov ecx, [esi]
    c.eax = c.esp;  // 0075A518 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0075A51A mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 0075A51E mov [eax], ecx
    CallAt(c, 0x00749A00, 0x0075A525);  // 0075A520 call 0x00749A00
    c.esp = c.esp + 0x8u;  // 0075A525 add esp, 0x08
    c.ecx = c.esp;  // 0075A528 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0075A52A mov [esp+0x1C], esp
    Push(c, 0x81F0CCu);  // 0075A52E push 0x81F0CC
    CallAt(c, 0x0011EB50, 0x0075A538);  // 0075A533 call 0x0011EB50
    CallAt(c, 0x00749AE0, 0x0075A53D);  // 0075A538 call 0x00749AE0
    c.esp = c.esp + 0x4u;  // 0075A53D add esp, 0x04
    Push(c, 0x82DDA8u);  // 0075A540 push 0x82DDA8
    c.ecx = c.esp + 0x28u;  // 0075A545 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x0075A54E);  // 0075A549 call 0x0011EB50
    c.ebx = 0x9u;  // 0075A54E mov ebx, 0x09
    Push(c, 0x8200A4u);  // 0075A553 push 0x8200A4
    c.ecx = c.esp + 0x24u;  // 0075A558 lea ecx, [esp+0x24]
    W32(c.esp + 0x34u, c.ebx);  // 0075A55C mov [esp+0x34], ebx
    CallAt(c, 0x0011EB50, 0x0075A565);  // 0075A560 call 0x0011EB50
    Push(c, c.edi);  // 0075A565 push edi
    Push(c, c.edi);  // 0075A566 push edi
    c.edx = c.esp + 0x2Cu;  // 0075A567 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0075A56B push edx
    c.eax = c.esp + 0x2Cu;  // 0075A56C lea eax, [esp+0x2C]
    Push(c, c.eax);  // 0075A570 push eax
    W8(c.esp + 0x40u, uint8_t(0xAu));  // 0075A571 mov byte ptr [esp+0x40], 0x0A
    CallAt(c, R32(0x9221CCu), 0x0075A57C);  // 0075A576 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0075A57C add esp, 0x10
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x1Cu, c.eax);  // 0075A581 mov [esp+0x1C], eax
    if (ua == ub) {  // 0075A585 jnz 0x0075A58B
        W32(c.esp + 0x1Cu, c.edi);  // 0075A587 mov [esp+0x1C], edi
    }
    c.edx = R32(0x922044u);  // 0075A58B mov edx, [0x00922044]
    c.ecx = c.esp + 0x1Cu;  // 0075A591 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0075A595 push ecx
    Push(c, c.edx);  // 0075A596 push edx
    CallAt(c, R32(0x922618u), 0x0075A59D);  // 0075A597 call [0x00922618]
    c.esp = c.esp + 0x8u;  // 0075A59D add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 0075A5A0 lea ecx, [esp+0x20]
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 0075A5A4 mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x0075A5AD);  // 0075A5A8 call 0x0011D640
    c.ecx = c.esp + 0x24u;  // 0075A5AD lea ecx, [esp+0x24]
    W32(c.esp + 0x30u, c.ebp);  // 0075A5B1 mov [esp+0x30], ebp
    CallAt(c, 0x0011D640, 0x0075A5BA);  // 0075A5B5 call 0x0011D640
    c.ecx = R32(c.esp + 0x28u);  // 0075A5BA mov ecx, [esp+0x28]
    c.edi = Pop(c);  // 0075A5BE pop edi
    c.esi = Pop(c);  // 0075A5BF pop esi
    c.ebp = Pop(c);  // 0075A5C0 pop ebp
    W32(c.fs_base, c.ecx);  // 0075A5C1 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0075A5C8 pop ebx
    c.esp = c.esp + 0x24u;  // 0075A5C9 add esp, 0x24
    return Ret(c);  // 0075A5CC ret
}

// BroLvl_eiledorf_RunOn_75CAC0 (0075CAC0): the texts checkpoint; calls ScrValue_GetString22D8, Scr_HashScriptString, BroLvl_eilendorf_IntroSquadSpots, BroLvl_eiledorf_ThreadImport7439A0, BroLvl_eilendorf_Event4SquadSpots, BroLvl_eiledorf_StartThreads7406C0, FUN_0075ac00, BroLvl_eiledorf_StartThreads740850, BroLvl_eilendorf_EnteringFv1, BroLvl_eiledorf_StartFv1TriggerThreads, BroLvl_eilendorf_PreCommChain, BroLvl_eiledorf_StartThreads7410C0, BroLvl_eilendorf_NorthTrenchChain8, ScriptString_Release; the script interface's 0x922928, 0x92216C, 0x922324; an SEH frame
void BroLvl_eiledorf_RunOn_75CAC0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0075CAC0 push 0xFFFFFFFF
    Push(c, 0x3677ACu);  // 0075CAC2 push 0x3677AC
    c.eax = R32(c.fs_base);  // 0075CAC7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0075CACD push eax
    W32(c.fs_base, c.esp);  // 0075CACE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0075CAD5 sub esp, 0x0C
    Push(c, c.ebx);  // 0075CAD8 push ebx
    Push(c, c.esi);  // 0075CAD9 push esi
    c.eax = c.esp + 0x8u;  // 0075CADA lea eax, [esp+0x08]
    Push(c, 0x8353B8u);  // 0075CADE push 0x8353B8
    Push(c, c.eax);  // 0075CAE3 push eax
    CallAt(c, 0x0011A6B0, 0x0075CAE9);  // 0075CAE4 call 0x0011A6B0
    c.esp = c.esp + 0x8u;  // 0075CAE9 add esp, 0x08
    c.ecx = R32(0x922030u);  // 0075CAEC mov ecx, [0x00922030]
    c.ebx = 0u;  // 0075CAF2 xor ebx, ebx
    W8(c.ecx + 0x84Cu, uint8_t((c.ebx & 0xFF)));  // 0075CAF4 mov byte ptr [ecx+0x84C], bl
    c.edx = R32(0x922030u);  // 0075CAFA mov edx, [0x00922030]
    W32(c.edx + 0x938u, c.ebx);  // 0075CB00 mov [edx+0x938], ebx
    ua = R32(c.esp + 0x8u); ub = c.ebx;
    W32(c.esp + 0x1Cu, c.ebx);  // 0075CB0A mov [esp+0x1C], ebx
    if (ua == ub) goto loc_0075CFB7;  // 0075CB0E jz 0x0075CFB7
    c.eax = c.esp + 0x8u;  // 0075CB14 lea eax, [esp+0x08]
    Push(c, c.eax);  // 0075CB18 push eax
    c.ecx = c.esp + 0x10u;  // 0075CB19 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0075CB1D push ecx
    CallAt(c, 0x0011D8B0, 0x0075CB23);  // 0075CB1E call 0x0011D8B0
    c.eax = R32(c.esp + 0x14u);  // 0075CB23 mov eax, [esp+0x14]
    c.esp = c.esp + 0x8u;  // 0075CB27 add esp, 0x08
    if (c.eax != 0x302D50u) goto loc_0075CBCA;  // 0075CB2F jnz 0x0075CBCA
    c.edx = R32(0x922030u);  // 0075CB35 mov edx, [0x00922030]
    W8(c.edx + 0x84Cu, uint8_t(0x1u));  // 0075CB3B mov byte ptr [edx+0x84C], 0x01
    c.eax = R32(0x922030u);  // 0075CB42 mov eax, [0x00922030]
    W32(c.eax + 0x938u, c.ebx);  // 0075CB47 mov [eax+0x938], ebx
    c.eax = R32(0x922030u);  // 0075CB4D mov eax, [0x00922030]
    if (c.eax != c.ebx) {  // 0075CB54 jz 0x0075CB5B
        c.eax = c.eax + 0x4u;  // 0075CB56 add eax, 0x04
        goto loc_0075CB5D;  // 0075CB59 jmp 0x0075CB5D
    }
    c.eax = 0u;  // 0075CB5B xor eax, eax
loc_0075CB5D:
    c.esi = R32(c.eax);  // 0075CB5D mov esi, [eax]
    Push(c, 0xCu);  // 0075CB5F push 0x0C
    CallAt(c, R32(0x922928u), 0x0075CB67);  // 0075CB61 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0075CB67 add esp, 0x04
    if (c.eax != c.ebx) {  // 0075CB6C jz 0x0075CB80
        W32(c.eax, 0x7F5BA0u);  // 0075CB6E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x73FCF0u);  // 0075CB74 mov dword ptr [eax+0x04], 0x73FCF0
        W32(c.eax + 0x8u, c.esi);  // 0075CB7B mov [eax+0x08], esi
        goto loc_0075CB82;  // 0075CB7E jmp 0x0075CB82
    }
    c.eax = 0u;  // 0075CB80 xor eax, eax
loc_0075CB82:
    Push(c, c.ebx);  // 0075CB82 push ebx
    Push(c, c.eax);  // 0075CB83 push eax
    Push(c, c.esi);  // 0075CB84 push esi
    Push(c, c.ebx);  // 0075CB85 push ebx
    Push(c, c.ebx);  // 0075CB86 push ebx
    Push(c, c.ebx);  // 0075CB87 push ebx
    CallAt(c, R32(0x92216Cu), 0x0075CB8E);  // 0075CB88 call [0x0092216C]
    c.eax = R32(0x922030u);  // 0075CB8E mov eax, [0x00922030]
    c.esp = c.esp + 0x18u;  // 0075CB93 add esp, 0x18
    if (c.eax != c.ebx) {  // 0075CB98 jz 0x0075CBB3
        c.edx = R32(c.eax + 0x4u);  // 0075CB9A mov edx, [eax+0x04]
        Push(c, c.ecx);  // 0075CB9D push ecx
        c.eax = c.eax + 0x4u;  // 0075CB9E add eax, 0x04
        c.ecx = c.esp;  // 0075CBA1 mov ecx, esp
        W32(c.esp + 0x14u, c.esp);  // 0075CBA3 mov [esp+0x14], esp
        W32(c.ecx, c.edx);  // 0075CBA7 mov [ecx], edx
        CallAt(c, 0x0075A5D0, 0x0075CBAE);  // 0075CBA9 call 0x0075A5D0
        goto loc_0075CF9A;  // 0075CBAE jmp 0x0075CF9A
    }
    Push(c, c.ecx);  // 0075CBB3 push ecx
    c.eax = 0u;  // 0075CBB4 xor eax, eax
    c.edx = R32(c.eax);  // 0075CBB6 mov edx, [eax]
    c.ecx = c.esp;  // 0075CBB8 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0075CBBA mov [esp+0x14], esp
    W32(c.ecx, c.edx);  // 0075CBBE mov [ecx], edx
    CallAt(c, 0x0075A5D0, 0x0075CBC5);  // 0075CBC0 call 0x0075A5D0
    goto loc_0075CF9A;  // 0075CBC5 jmp 0x0075CF9A
loc_0075CBCA:
    if (c.eax != 0x302D51u) goto loc_0075CC48;  // 0075CBCF jnz 0x0075CC48
    c.eax = R32(0x922030u);  // 0075CBD1 mov eax, [0x00922030]
    W8(c.eax + 0x84Cu, uint8_t(0x1u));  // 0075CBD6 mov byte ptr [eax+0x84C], 0x01
    c.ecx = R32(0x922030u);  // 0075CBDD mov ecx, [0x00922030]
    W32(c.ecx + 0x938u, 0x4u);  // 0075CBE3 mov dword ptr [ecx+0x938], 0x04
    c.eax = R32(0x922030u);  // 0075CBED mov eax, [0x00922030]
    if (c.eax != c.ebx) {  // 0075CBF4 jz 0x0075CBFB
        c.ecx = c.eax + 0x4u;  // 0075CBF6 lea ecx, [eax+0x04]
        goto loc_0075CBFD;  // 0075CBF9 jmp 0x0075CBFD
    }
    c.ecx = 0u;  // 0075CBFB xor ecx, ecx
loc_0075CBFD:
    c.edx = R32(c.ecx);  // 0075CBFD mov edx, [ecx]
    Push(c, c.ecx);  // 0075CBFF push ecx
    c.eax = c.esp;  // 0075CC00 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0075CC02 mov [esp+0x14], esp
    W32(c.eax, c.edx);  // 0075CC06 mov [eax], edx
    CallAt(c, 0x007439A0, 0x0075CC0D);  // 0075CC08 call 0x007439A0
    c.eax = R32(0x922030u);  // 0075CC0D mov eax, [0x00922030]
    c.esp = c.esp + 0x4u;  // 0075CC12 add esp, 0x04
    if (c.eax != c.ebx) {  // 0075CC17 jz 0x0075CC31
        Push(c, c.ecx);  // 0075CC19 push ecx
        c.eax = c.eax + 0x4u;  // 0075CC1A add eax, 0x04
        c.eax = R32(c.eax);  // 0075CC1D mov eax, [eax]
        c.ecx = c.esp;  // 0075CC1F mov ecx, esp
        W32(c.esp + 0x14u, c.esp);  // 0075CC21 mov [esp+0x14], esp
        W32(c.ecx, c.eax);  // 0075CC25 mov [ecx], eax
        CallAt(c, 0x0075C680, 0x0075CC2C);  // 0075CC27 call 0x0075C680
        goto loc_0075CF9A;  // 0075CC2C jmp 0x0075CF9A
    }
    Push(c, c.ecx);  // 0075CC31 push ecx
    c.eax = 0u;  // 0075CC32 xor eax, eax
    c.eax = R32(c.eax);  // 0075CC34 mov eax, [eax]
    c.ecx = c.esp;  // 0075CC36 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0075CC38 mov [esp+0x14], esp
    W32(c.ecx, c.eax);  // 0075CC3C mov [ecx], eax
    CallAt(c, 0x0075C680, 0x0075CC43);  // 0075CC3E call 0x0075C680
    goto loc_0075CF9A;  // 0075CC43 jmp 0x0075CF9A
loc_0075CC48:
    if (c.eax != 0x302D52u) goto loc_0075CCEE;  // 0075CC4D jnz 0x0075CCEE
    c.ecx = R32(0x922030u);  // 0075CC53 mov ecx, [0x00922030]
    W8(c.ecx + 0x84Cu, uint8_t(0x1u));  // 0075CC59 mov byte ptr [ecx+0x84C], 0x01
    c.edx = R32(0x922030u);  // 0075CC60 mov edx, [0x00922030]
    W32(c.edx + 0x938u, 0x7u);  // 0075CC66 mov dword ptr [edx+0x938], 0x07
    c.eax = R32(0x922030u);  // 0075CC70 mov eax, [0x00922030]
    if (c.eax != c.ebx) {  // 0075CC77 jz 0x0075CC7E
        c.ecx = c.eax + 0x4u;  // 0075CC79 lea ecx, [eax+0x04]
        goto loc_0075CC80;  // 0075CC7C jmp 0x0075CC80
    }
    c.ecx = 0u;  // 0075CC7E xor ecx, ecx
loc_0075CC80:
    Push(c, c.ecx);  // 0075CC80 push ecx
    c.ecx = R32(c.ecx);  // 0075CC81 mov ecx, [ecx]
    c.eax = c.esp;  // 0075CC83 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0075CC85 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 0075CC89 mov [eax], ecx
    CallAt(c, 0x007439A0, 0x0075CC90);  // 0075CC8B call 0x007439A0
    c.eax = R32(0x922030u);  // 0075CC90 mov eax, [0x00922030]
    c.esp = c.esp + 0x4u;  // 0075CC95 add esp, 0x04
    if (c.eax != c.ebx) {  // 0075CC9A jz 0x0075CCA1
        c.ecx = c.eax + 0x4u;  // 0075CC9C lea ecx, [eax+0x04]
        goto loc_0075CCA3;  // 0075CC9F jmp 0x0075CCA3
    }
    c.ecx = 0u;  // 0075CCA1 xor ecx, ecx
loc_0075CCA3:
    c.edx = R32(c.ecx);  // 0075CCA3 mov edx, [ecx]
    Push(c, c.ecx);  // 0075CCA5 push ecx
    c.eax = c.esp;  // 0075CCA6 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0075CCA8 mov [esp+0x14], esp
    W32(c.eax, c.edx);  // 0075CCAC mov [eax], edx
    CallAt(c, 0x00743A30, 0x0075CCB3);  // 0075CCAE call 0x00743A30
    c.eax = R32(0x922030u);  // 0075CCB3 mov eax, [0x00922030]
    c.esp = c.esp + 0x4u;  // 0075CCB8 add esp, 0x04
    if (c.eax != c.ebx) {  // 0075CCBD jz 0x0075CCD7
        Push(c, c.ecx);  // 0075CCBF push ecx
        c.eax = c.eax + 0x4u;  // 0075CCC0 add eax, 0x04
        c.eax = R32(c.eax);  // 0075CCC3 mov eax, [eax]
        c.ecx = c.esp;  // 0075CCC5 mov ecx, esp
        W32(c.esp + 0x14u, c.esp);  // 0075CCC7 mov [esp+0x14], esp
        W32(c.ecx, c.eax);  // 0075CCCB mov [ecx], eax
        CallAt(c, 0x0075AC00, 0x0075CCD2);  // 0075CCCD call 0x0075AC00
        goto loc_0075CF9A;  // 0075CCD2 jmp 0x0075CF9A
    }
    Push(c, c.ecx);  // 0075CCD7 push ecx
    c.eax = 0u;  // 0075CCD8 xor eax, eax
    c.eax = R32(c.eax);  // 0075CCDA mov eax, [eax]
    c.ecx = c.esp;  // 0075CCDC mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0075CCDE mov [esp+0x14], esp
    W32(c.ecx, c.eax);  // 0075CCE2 mov [ecx], eax
    CallAt(c, 0x0075AC00, 0x0075CCE9);  // 0075CCE4 call 0x0075AC00
    goto loc_0075CF9A;  // 0075CCE9 jmp 0x0075CF9A
loc_0075CCEE:
    if (c.eax != 0x302D53u) goto loc_0075CDB8;  // 0075CCF3 jnz 0x0075CDB8
    c.ecx = R32(0x922030u);  // 0075CCF9 mov ecx, [0x00922030]
    W8(c.ecx + 0x84Cu, uint8_t(0x1u));  // 0075CCFF mov byte ptr [ecx+0x84C], 0x01
    c.edx = R32(0x922030u);  // 0075CD06 mov edx, [0x00922030]
    W32(c.edx + 0x938u, 0xAu);  // 0075CD0C mov dword ptr [edx+0x938], 0x0A
    c.eax = R32(0x922030u);  // 0075CD16 mov eax, [0x00922030]
    if (c.eax != c.ebx) {  // 0075CD1D jz 0x0075CD24
        c.ecx = c.eax + 0x4u;  // 0075CD1F lea ecx, [eax+0x04]
        goto loc_0075CD26;  // 0075CD22 jmp 0x0075CD26
    }
    c.ecx = 0u;  // 0075CD24 xor ecx, ecx
loc_0075CD26:
    Push(c, c.ecx);  // 0075CD26 push ecx
    c.ecx = R32(c.ecx);  // 0075CD27 mov ecx, [ecx]
    c.eax = c.esp;  // 0075CD29 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0075CD2B mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 0075CD2F mov [eax], ecx
    CallAt(c, 0x007439A0, 0x0075CD36);  // 0075CD31 call 0x007439A0
    c.eax = R32(0x922030u);  // 0075CD36 mov eax, [0x00922030]
    c.esp = c.esp + 0x4u;  // 0075CD3B add esp, 0x04
    if (c.eax != c.ebx) {  // 0075CD40 jz 0x0075CD47
        c.ecx = c.eax + 0x4u;  // 0075CD42 lea ecx, [eax+0x04]
        goto loc_0075CD49;  // 0075CD45 jmp 0x0075CD49
    }
    c.ecx = 0u;  // 0075CD47 xor ecx, ecx
loc_0075CD49:
    c.edx = R32(c.ecx);  // 0075CD49 mov edx, [ecx]
    Push(c, c.ecx);  // 0075CD4B push ecx
    c.eax = c.esp;  // 0075CD4C mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0075CD4E mov [esp+0x14], esp
    W32(c.eax, c.edx);  // 0075CD52 mov [eax], edx
    CallAt(c, 0x00743A30, 0x0075CD59);  // 0075CD54 call 0x00743A30
    c.eax = R32(0x922030u);  // 0075CD59 mov eax, [0x00922030]
    c.esp = c.esp + 0x4u;  // 0075CD5E add esp, 0x04
    if (c.eax != c.ebx) {  // 0075CD63 jz 0x0075CD6A
        c.ecx = c.eax + 0x4u;  // 0075CD65 lea ecx, [eax+0x04]
        goto loc_0075CD6C;  // 0075CD68 jmp 0x0075CD6C
    }
    c.ecx = 0u;  // 0075CD6A xor ecx, ecx
loc_0075CD6C:
    Push(c, c.ecx);  // 0075CD6C push ecx
    c.ecx = R32(c.ecx);  // 0075CD6D mov ecx, [ecx]
    c.eax = c.esp;  // 0075CD6F mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0075CD71 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 0075CD75 mov [eax], ecx
    CallAt(c, 0x00743A90, 0x0075CD7C);  // 0075CD77 call 0x00743A90
    c.eax = R32(0x922030u);  // 0075CD7C mov eax, [0x00922030]
    c.esp = c.esp + 0x4u;  // 0075CD81 add esp, 0x04
    if (c.eax != c.ebx) {  // 0075CD86 jz 0x0075CDA1
        c.edx = R32(c.eax + 0x4u);  // 0075CD88 mov edx, [eax+0x04]
        Push(c, c.ecx);  // 0075CD8B push ecx
        c.eax = c.eax + 0x4u;  // 0075CD8C add eax, 0x04
        c.ecx = c.esp;  // 0075CD8F mov ecx, esp
        W32(c.esp + 0x14u, c.esp);  // 0075CD91 mov [esp+0x14], esp
        W32(c.ecx, c.edx);  // 0075CD95 mov [ecx], edx
        CallAt(c, 0x00758330, 0x0075CD9C);  // 0075CD97 call 0x00758330
        goto loc_0075CF9A;  // 0075CD9C jmp 0x0075CF9A
    }
    Push(c, c.ecx);  // 0075CDA1 push ecx
    c.eax = 0u;  // 0075CDA2 xor eax, eax
    c.edx = R32(c.eax);  // 0075CDA4 mov edx, [eax]
    c.ecx = c.esp;  // 0075CDA6 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0075CDA8 mov [esp+0x14], esp
    W32(c.ecx, c.edx);  // 0075CDAC mov [ecx], edx
    CallAt(c, 0x00758330, 0x0075CDB3);  // 0075CDAE call 0x00758330
    goto loc_0075CF9A;  // 0075CDB3 jmp 0x0075CF9A
loc_0075CDB8:
    if (c.eax != 0x302D54u) goto loc_0075CEA4;  // 0075CDBD jnz 0x0075CEA4
    c.eax = R32(0x922030u);  // 0075CDC3 mov eax, [0x00922030]
    W8(c.eax + 0x84Cu, uint8_t(0x1u));  // 0075CDC8 mov byte ptr [eax+0x84C], 0x01
    c.ecx = R32(0x922030u);  // 0075CDCF mov ecx, [0x00922030]
    W32(c.ecx + 0x938u, 0xBu);  // 0075CDD5 mov dword ptr [ecx+0x938], 0x0B
    c.eax = R32(0x922030u);  // 0075CDDF mov eax, [0x00922030]
    if (c.eax != c.ebx) {  // 0075CDE6 jz 0x0075CDED
        c.ecx = c.eax + 0x4u;  // 0075CDE8 lea ecx, [eax+0x04]
        goto loc_0075CDEF;  // 0075CDEB jmp 0x0075CDEF
    }
    c.ecx = 0u;  // 0075CDED xor ecx, ecx
loc_0075CDEF:
    c.edx = R32(c.ecx);  // 0075CDEF mov edx, [ecx]
    Push(c, c.ecx);  // 0075CDF1 push ecx
    c.eax = c.esp;  // 0075CDF2 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0075CDF4 mov [esp+0x14], esp
    W32(c.eax, c.edx);  // 0075CDF8 mov [eax], edx
    CallAt(c, 0x007439A0, 0x0075CDFF);  // 0075CDFA call 0x007439A0
    c.eax = R32(0x922030u);  // 0075CDFF mov eax, [0x00922030]
    c.esp = c.esp + 0x4u;  // 0075CE04 add esp, 0x04
    if (c.eax != c.ebx) {  // 0075CE09 jz 0x0075CE10
        c.ecx = c.eax + 0x4u;  // 0075CE0B lea ecx, [eax+0x04]
        goto loc_0075CE12;  // 0075CE0E jmp 0x0075CE12
    }
    c.ecx = 0u;  // 0075CE10 xor ecx, ecx
loc_0075CE12:
    Push(c, c.ecx);  // 0075CE12 push ecx
    c.ecx = R32(c.ecx);  // 0075CE13 mov ecx, [ecx]
    c.eax = c.esp;  // 0075CE15 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0075CE17 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 0075CE1B mov [eax], ecx
    CallAt(c, 0x00743A30, 0x0075CE22);  // 0075CE1D call 0x00743A30
    c.eax = R32(0x922030u);  // 0075CE22 mov eax, [0x00922030]
    c.esp = c.esp + 0x4u;  // 0075CE27 add esp, 0x04
    if (c.eax != c.ebx) {  // 0075CE2C jz 0x0075CE33
        c.ecx = c.eax + 0x4u;  // 0075CE2E lea ecx, [eax+0x04]
        goto loc_0075CE35;  // 0075CE31 jmp 0x0075CE35
    }
    c.ecx = 0u;  // 0075CE33 xor ecx, ecx
loc_0075CE35:
    c.edx = R32(c.ecx);  // 0075CE35 mov edx, [ecx]
    Push(c, c.ecx);  // 0075CE37 push ecx
    c.eax = c.esp;  // 0075CE38 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0075CE3A mov [esp+0x14], esp
    W32(c.eax, c.edx);  // 0075CE3E mov [eax], edx
    CallAt(c, 0x00743A90, 0x0075CE45);  // 0075CE40 call 0x00743A90
    c.eax = R32(0x922030u);  // 0075CE45 mov eax, [0x00922030]
    c.esp = c.esp + 0x4u;  // 0075CE4A add esp, 0x04
    if (c.eax != c.ebx) {  // 0075CE4F jz 0x0075CE56
        c.ecx = c.eax + 0x4u;  // 0075CE51 lea ecx, [eax+0x04]
        goto loc_0075CE58;  // 0075CE54 jmp 0x0075CE58
    }
    c.ecx = 0u;  // 0075CE56 xor ecx, ecx
loc_0075CE58:
    Push(c, c.ecx);  // 0075CE58 push ecx
    c.ecx = R32(c.ecx);  // 0075CE59 mov ecx, [ecx]
    c.eax = c.esp;  // 0075CE5B mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0075CE5D mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 0075CE61 mov [eax], ecx
    CallAt(c, 0x00743AF0, 0x0075CE68);  // 0075CE63 call 0x00743AF0
    c.eax = R32(0x922030u);  // 0075CE68 mov eax, [0x00922030]
    c.esp = c.esp + 0x4u;  // 0075CE6D add esp, 0x04
    if (c.eax != c.ebx) {  // 0075CE72 jz 0x0075CE8D
        c.edx = R32(c.eax + 0x4u);  // 0075CE74 mov edx, [eax+0x04]
        Push(c, c.ecx);  // 0075CE77 push ecx
        c.eax = c.eax + 0x4u;  // 0075CE78 add eax, 0x04
        c.ecx = c.esp;  // 0075CE7B mov ecx, esp
        W32(c.esp + 0x14u, c.esp);  // 0075CE7D mov [esp+0x14], esp
        W32(c.ecx, c.edx);  // 0075CE81 mov [ecx], edx
        CallAt(c, 0x007555D0, 0x0075CE88);  // 0075CE83 call 0x007555D0
        goto loc_0075CF9A;  // 0075CE88 jmp 0x0075CF9A
    }
    Push(c, c.ecx);  // 0075CE8D push ecx
    c.eax = 0u;  // 0075CE8E xor eax, eax
    c.edx = R32(c.eax);  // 0075CE90 mov edx, [eax]
    c.ecx = c.esp;  // 0075CE92 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0075CE94 mov [esp+0x14], esp
    W32(c.ecx, c.edx);  // 0075CE98 mov [ecx], edx
    CallAt(c, 0x007555D0, 0x0075CE9F);  // 0075CE9A call 0x007555D0
    goto loc_0075CF9A;  // 0075CE9F jmp 0x0075CF9A
loc_0075CEA4:
    if (c.eax != 0x302D55u) goto loc_0075CFA3;  // 0075CEA9 jnz 0x0075CFA3
    c.eax = R32(0x922030u);  // 0075CEAF mov eax, [0x00922030]
    W8(c.eax + 0x84Cu, uint8_t(0x1u));  // 0075CEB4 mov byte ptr [eax+0x84C], 0x01
    c.ecx = R32(0x922030u);  // 0075CEBB mov ecx, [0x00922030]
    W32(c.ecx + 0x938u, 0xCu);  // 0075CEC1 mov dword ptr [ecx+0x938], 0x0C
    c.eax = R32(0x922030u);  // 0075CECB mov eax, [0x00922030]
    if (c.eax != c.ebx) {  // 0075CED2 jz 0x0075CED9
        c.ecx = c.eax + 0x4u;  // 0075CED4 lea ecx, [eax+0x04]
        goto loc_0075CEDB;  // 0075CED7 jmp 0x0075CEDB
    }
    c.ecx = 0u;  // 0075CED9 xor ecx, ecx
loc_0075CEDB:
    c.edx = R32(c.ecx);  // 0075CEDB mov edx, [ecx]
    Push(c, c.ecx);  // 0075CEDD push ecx
    c.eax = c.esp;  // 0075CEDE mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0075CEE0 mov [esp+0x14], esp
    W32(c.eax, c.edx);  // 0075CEE4 mov [eax], edx
    CallAt(c, 0x007439A0, 0x0075CEEB);  // 0075CEE6 call 0x007439A0
    c.eax = R32(0x922030u);  // 0075CEEB mov eax, [0x00922030]
    c.esp = c.esp + 0x4u;  // 0075CEF0 add esp, 0x04
    if (c.eax != c.ebx) {  // 0075CEF5 jz 0x0075CEFC
        c.ecx = c.eax + 0x4u;  // 0075CEF7 lea ecx, [eax+0x04]
        goto loc_0075CEFE;  // 0075CEFA jmp 0x0075CEFE
    }
    c.ecx = 0u;  // 0075CEFC xor ecx, ecx
loc_0075CEFE:
    Push(c, c.ecx);  // 0075CEFE push ecx
    c.ecx = R32(c.ecx);  // 0075CEFF mov ecx, [ecx]
    c.eax = c.esp;  // 0075CF01 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0075CF03 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 0075CF07 mov [eax], ecx
    CallAt(c, 0x00743A30, 0x0075CF0E);  // 0075CF09 call 0x00743A30
    c.eax = R32(0x922030u);  // 0075CF0E mov eax, [0x00922030]
    c.esp = c.esp + 0x4u;  // 0075CF13 add esp, 0x04
    if (c.eax != c.ebx) {  // 0075CF18 jz 0x0075CF1F
        c.ecx = c.eax + 0x4u;  // 0075CF1A lea ecx, [eax+0x04]
        goto loc_0075CF21;  // 0075CF1D jmp 0x0075CF21
    }
    c.ecx = 0u;  // 0075CF1F xor ecx, ecx
loc_0075CF21:
    c.edx = R32(c.ecx);  // 0075CF21 mov edx, [ecx]
    Push(c, c.ecx);  // 0075CF23 push ecx
    c.eax = c.esp;  // 0075CF24 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0075CF26 mov [esp+0x14], esp
    W32(c.eax, c.edx);  // 0075CF2A mov [eax], edx
    CallAt(c, 0x00743A90, 0x0075CF31);  // 0075CF2C call 0x00743A90
    c.eax = R32(0x922030u);  // 0075CF31 mov eax, [0x00922030]
    c.esp = c.esp + 0x4u;  // 0075CF36 add esp, 0x04
    if (c.eax != c.ebx) {  // 0075CF3B jz 0x0075CF42
        c.ecx = c.eax + 0x4u;  // 0075CF3D lea ecx, [eax+0x04]
        goto loc_0075CF44;  // 0075CF40 jmp 0x0075CF44
    }
    c.ecx = 0u;  // 0075CF42 xor ecx, ecx
loc_0075CF44:
    Push(c, c.ecx);  // 0075CF44 push ecx
    c.ecx = R32(c.ecx);  // 0075CF45 mov ecx, [ecx]
    c.eax = c.esp;  // 0075CF47 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0075CF49 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 0075CF4D mov [eax], ecx
    CallAt(c, 0x00743AF0, 0x0075CF54);  // 0075CF4F call 0x00743AF0
    c.eax = R32(0x922030u);  // 0075CF54 mov eax, [0x00922030]
    c.esp = c.esp + 0x4u;  // 0075CF59 add esp, 0x04
    if (c.eax != c.ebx) {  // 0075CF5E jz 0x0075CF65
        c.ecx = c.eax + 0x4u;  // 0075CF60 lea ecx, [eax+0x04]
        goto loc_0075CF67;  // 0075CF63 jmp 0x0075CF67
    }
    c.ecx = 0u;  // 0075CF65 xor ecx, ecx
loc_0075CF67:
    c.edx = R32(c.ecx);  // 0075CF67 mov edx, [ecx]
    Push(c, c.ecx);  // 0075CF69 push ecx
    c.eax = c.esp;  // 0075CF6A mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0075CF6C mov [esp+0x14], esp
    W32(c.eax, c.edx);  // 0075CF70 mov [eax], edx
    CallAt(c, 0x00743B70, 0x0075CF77);  // 0075CF72 call 0x00743B70
    c.eax = R32(0x922030u);  // 0075CF77 mov eax, [0x00922030]
    c.esp = c.esp + 0x4u;  // 0075CF7C add esp, 0x04
    if (c.eax != c.ebx) {  // 0075CF81 jz 0x0075CF88
        c.eax = c.eax + 0x4u;  // 0075CF83 add eax, 0x04
        goto loc_0075CF8A;  // 0075CF86 jmp 0x0075CF8A
    }
    c.eax = 0u;  // 0075CF88 xor eax, eax
loc_0075CF8A:
    c.eax = R32(c.eax);  // 0075CF8A mov eax, [eax]
    Push(c, c.ecx);  // 0075CF8C push ecx
    c.ecx = c.esp;  // 0075CF8D mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0075CF8F mov [esp+0x14], esp
    W32(c.ecx, c.eax);  // 0075CF93 mov [ecx], eax
    CallAt(c, 0x00753A50, 0x0075CF9A);  // 0075CF95 call 0x00753A50
loc_0075CF9A:
    c.esp = c.esp + 0x4u;  // 0075CF9A add esp, 0x04
    CallAt(c, R32(0x922324u), 0x0075CFA3);  // 0075CF9D call [0x00922324]
loc_0075CFA3:
    c.ecx = R32(0x922030u);  // 0075CFA3 mov ecx, [0x00922030]
    if (uint32_t(R8(c.ecx + 0x84Cu)) == (c.ebx & 0xFF)) goto loc_0075CFB7;  // 0075CFAF jz 0x0075CFB7
    CallAt(c, R32(0x922324u), 0x0075CFB7);  // 0075CFB1 call [0x00922324]
loc_0075CFB7:
    c.ecx = c.esp + 0x8u;  // 0075CFB7 lea ecx, [esp+0x08]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 0075CFBB mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0075CFC8);  // 0075CFC3 call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 0075CFC8 mov ecx, [esp+0x14]
    c.esi = Pop(c);  // 0075CFCC pop esi
    W32(c.fs_base, c.ecx);  // 0075CFCD mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0075CFD4 pop ebx
    c.esp = c.esp + 0x18u;  // 0075CFD5 add esp, 0x18
    return Ret(c);  // 0075CFD8 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00747D70) { decomp::BroLvl_eiledorf_FriendlyWaveStayDown_WaitTillLoop_747D70(ctx); }
DECOMP_FUNC(0074A830) { decomp::BroLvl_eiledorf_Event3RallyArea_WaitTill_74A830(ctx); }
DECOMP_FUNC(0074CEB0) { decomp::BroLvl_eiledorf__right_nb_approach_WaitTill_74CEB0(ctx); }
DECOMP_FUNC(0074E870) { decomp::BroLvl_eiledorf_Outro_WaitTill_74E870(ctx); }
DECOMP_FUNC(007555D0) { decomp::BroLvl_eiledorf_PreCommChain_WaitOnObject_7555D0(ctx); }
DECOMP_FUNC(00755AE0) { decomp::BroLvl_eiledorf_Duckshoot_WaitTill_755AE0(ctx); }
DECOMP_FUNC(0075A020) { decomp::BroLvl_eiledorf_Event1SquadSpots_WaitTill_75A020(ctx); }
DECOMP_FUNC(0075CAC0) { decomp::BroLvl_eiledorf_RunOn_75CAC0(ctx); }
