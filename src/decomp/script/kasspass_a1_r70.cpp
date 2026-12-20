// script / KASSPASS mission section, agent 1 round 70: kasspass level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_kasserine_pass_P38Rockets (0050DC40): the texts script_model, p38_rocket, v_p-38_wrockets, tag_rocket_r, tag_rocket_l; calls ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, ScriptKeyTable_GetArray, DynArray_Resize, ScriptString_FromRep, ScriptString_FromText, ScriptKeyTable_SetArray, ScriptString_Release, ScriptString_SetText, ScrHandle_GetString2B28, ScriptString_Equals, ScrString_AppendInt, ScriptString_Assign; the script interface's 0x922B20, 0x9222F0, 0x922548, 0x92261C, 0x922B24, 0x922620, 0x922BA4, 0x922BA0, 0x9224FC, 0x922928, 0x92216C; a loop; an SEH frame
void BroLvl_kasserine_pass_P38Rockets(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0050DC40 push 0xFFFFFFFF
    Push(c, 0x347D15u);  // 0050DC42 push 0x347D15
    c.eax = R32(c.fs_base);  // 0050DC47 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0050DC4D push eax
    W32(c.fs_base, c.esp);  // 0050DC4E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x9Cu;  // 0050DC55 sub esp, 0x9C
    Push(c, c.ebx);  // 0050DC5B push ebx
    Push(c, c.ebp);  // 0050DC5C push ebp
    Push(c, c.esi);  // 0050DC5D push esi
    Push(c, c.edi);  // 0050DC5E push edi
    c.ebx = R32(c.esp + 0xBCu);  // 0050DC5F mov ebx, [esp+0xBC]
    c.edi = 0u;  // 0050DC66 xor edi, edi
    Push(c, c.ebx);  // 0050DC68 push ebx
    W32(c.esp + 0xB8u, c.edi);  // 0050DC69 mov [esp+0xB8], edi
    CallAt(c, 0x0011DB20, 0x0050DC75);  // 0050DC70 call 0x0011DB20
    c.esi = c.eax;  // 0050DC75 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0050DC77 add esp, 0x04
    if (c.esi == c.edi) {  // 0050DC7C jnz 0x0050DC83
        c.esi = 0x922E94u;  // 0050DC7E mov esi, 0x922E94
    }
    Push(c, 0x80B65181u);  // 0050DC83 push 0x80B65181
    c.ecx = c.esi;  // 0050DC88 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0050DC8F);  // 0050DC8A call 0x0011DB70
    if (c.eax == c.edi) {  // 0050DC91 jnz 0x0050DCA5
        c.eax = R32(0x922EC0u);  // 0050DC93 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0050DC98 push eax
        Push(c, 0x80B65181u);  // 0050DC99 push 0x80B65181
        c.ecx = c.esi;  // 0050DC9E mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0050DCA5);  // 0050DCA0 call 0x0011EA10
    }
    c.ecx = R32(c.esp + 0xC0u);  // 0050DCA5 mov ecx, [esp+0xC0]
    Push(c, c.ebx);  // 0050DCAC push ebx
    W32(c.eax, c.ecx);  // 0050DCAD mov [eax], ecx
    CallAt(c, 0x0011DB20, 0x0050DCB4);  // 0050DCAF call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0050DCB4 add esp, 0x04
    if (c.eax == c.edi) {  // 0050DCB9 jnz 0x0050DCC0
        c.eax = 0x922E94u;  // 0050DCBB mov eax, 0x922E94
    }
    Push(c, 0xE2C020D4u);  // 0050DCC0 push 0xE2C020D4
    c.ecx = c.eax;  // 0050DCC5 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0050DCCC);  // 0050DCC7 call 0x0045CD50
    Push(c, c.edi);  // 0050DCCC push edi
    Push(c, c.edi);  // 0050DCCD push edi
    c.ecx = c.eax;  // 0050DCCE mov ecx, eax
    CallAt(c, 0x00015A90, 0x0050DCD5);  // 0050DCD0 call 0x00015A90
    Push(c, c.edi);  // 0050DCD5 push edi
    c.ecx = c.esp + 0x40u;  // 0050DCD6 lea ecx, [esp+0x40]
    CallAt(c, 0x0011D5D0, 0x0050DCDF);  // 0050DCDA call 0x0011D5D0
    W32(c.esp + 0x10u, c.edi);  // 0050DCDF mov [esp+0x10], edi
    c.edi = 0x1u;  // 0050DCE3 mov edi, 0x01
    W8(c.esp + 0xB4u, uint8_t(0x1u));  // 0050DCE8 mov byte ptr [esp+0xB4], 0x01
    W32(c.esp + 0x14u, c.edi);  // 0050DCF0 mov [esp+0x14], edi
loc_0050DCF4:
    Push(c, c.ebx);  // 0050DCF4 push ebx
    CallAt(c, 0x0011DB20, 0x0050DCFA);  // 0050DCF5 call 0x0011DB20
    c.esi = c.eax;  // 0050DCFA mov esi, eax
    c.esp = c.esp + 0x4u;  // 0050DCFC add esp, 0x04
    if (c.esi == 0) {  // 0050DD01 jnz 0x0050DD08
        c.esi = 0x922E94u;  // 0050DD03 mov esi, 0x922E94
    }
    Push(c, 0x80B65181u);  // 0050DD08 push 0x80B65181
    c.ecx = c.esi;  // 0050DD0D mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0050DD14);  // 0050DD0F call 0x0011DB70
    if (c.eax == 0) {  // 0050DD16 jnz 0x0050DD2A
        c.eax = R32(0x922EC0u);  // 0050DD18 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0050DD1D push eax
        Push(c, 0x80B65181u);  // 0050DD1E push 0x80B65181
        c.ecx = c.esi;  // 0050DD23 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0050DD2A);  // 0050DD25 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 0050DD2A mov eax, [eax]
    c.edx = 0u;  // 0050DD2C xor edx, edx
    c.ecx = c.edi - 0x1u;  // 0050DD2E lea ecx, [edi-0x01]
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 0050DD33 setl dl
    W32(c.esp + 0x44u, c.ecx);  // 0050DD36 mov [esp+0x44], ecx
    c.eax = c.edx;  // 0050DD3A mov eax, edx
    if (c.eax == 0) goto loc_0050E36B;  // 0050DD3E jz 0x0050E36B
    Push(c, 0x83AB98u);  // 0050DD44 push 0x83AB98
    c.ecx = c.esp + 0x20u;  // 0050DD49 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0050DD52);  // 0050DD4D call 0x0011EB50
    c.eax = c.esp + 0x94u;  // 0050DD52 lea eax, [esp+0x94]
    Push(c, c.ebx);  // 0050DD59 push ebx
    Push(c, c.eax);  // 0050DD5A push eax
    W8(c.esp + 0xBCu, uint8_t(0x2u));  // 0050DD5B mov byte ptr [esp+0xBC], 0x02
    CallAt(c, R32(0x922B20u), 0x0050DD69);  // 0050DD63 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0050DD69 mov ecx, [eax]
    W32(c.esp + 0x54u, c.ecx);  // 0050DD6B mov [esp+0x54], ecx
    c.edx = R32(c.eax + 0x4u);  // 0050DD6F mov edx, [eax+0x04]
    W32(c.esp + 0x58u, c.edx);  // 0050DD72 mov [esp+0x58], edx
    c.eax = R32(c.eax + 0x8u);  // 0050DD76 mov eax, [eax+0x08]
    Push(c, 0x0u);  // 0050DD79 push 0x00
    c.ecx = c.esp + 0x58u;  // 0050DD7B lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 0050DD7F push ecx
    c.edx = c.esp + 0x2Cu;  // 0050DD80 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0050DD84 push edx
    W32(c.esp + 0x68u, c.eax);  // 0050DD85 mov [esp+0x68], eax
    CallAt(c, R32(0x9222F0u), 0x0050DD8F);  // 0050DD89 call [0x009222F0]
    Push(c, c.ebx);  // 0050DD8F push ebx
    c.ebp = c.eax;  // 0050DD90 mov ebp, eax
    CallAt(c, 0x0011DB20, 0x0050DD97);  // 0050DD92 call 0x0011DB20
    c.esi = c.eax;  // 0050DD97 mov esi, eax
    c.ebx = 0u;  // 0050DD99 xor ebx, ebx
    c.esp = c.esp + 0x18u;  // 0050DD9B add esp, 0x18
    if (c.esi == c.ebx) {  // 0050DDA0 jnz 0x0050DDA7
        c.esi = 0x922E94u;  // 0050DDA2 mov esi, 0x922E94
    }
    Push(c, 0xE2C020D4u);  // 0050DDA7 push 0xE2C020D4
    c.ecx = c.esi;  // 0050DDAC mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0050DDB3);  // 0050DDAE call 0x0011DB70
    if (c.eax == c.ebx) {  // 0050DDB5 jnz 0x0050DDE4
        W32(c.esp + 0x64u, c.ebx);  // 0050DDB7 mov [esp+0x64], ebx
        W32(c.esp + 0x68u, c.ebx);  // 0050DDBB mov [esp+0x68], ebx
        W32(c.esp + 0x6Cu, c.ebx);  // 0050DDBF mov [esp+0x6C], ebx
        c.eax = c.esp + 0x64u;  // 0050DDC3 lea eax, [esp+0x64]
        Push(c, c.eax);  // 0050DDC7 push eax
        Push(c, 0xE2C020D4u);  // 0050DDC8 push 0xE2C020D4
        c.ecx = c.esi;  // 0050DDCD mov ecx, esi
        W8(c.esp + 0xBCu, uint8_t(0x3u));  // 0050DDCF mov byte ptr [esp+0xBC], 0x03
        CallAt(c, 0x0045CC80, 0x0050DDDC);  // 0050DDD7 call 0x0045CC80
        W8(c.esp + 0xB4u, uint8_t(0x2u));  // 0050DDDC mov byte ptr [esp+0xB4], 0x02
    }
    c.esi = R32(c.eax);  // 0050DDE4 mov esi, [eax]
    c.eax = R32(c.esi + 0x8u);  // 0050DDE6 mov eax, [esi+0x08]
    c.ebx = c.edi - 0x1u;  // 0050DDE9 lea ebx, [edi-0x01]
    if (c.ebx >= c.eax) {  // 0050DDEE jb 0x0050DDFC
        c.ecx = c.edi + 0x3u;  // 0050DDF0 lea ecx, [edi+0x03]
        Push(c, c.ecx);  // 0050DDF3 push ecx
        Push(c, c.edi);  // 0050DDF4 push edi
        c.ecx = c.esi;  // 0050DDF5 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0050DDFC);  // 0050DDF7 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0050DDFC mov eax, [esi]
    c.eax = c.eax + R32(c.esp + 0x10u);  // 0050DDFE add eax, [esp+0x10]
    c.ecx = c.esp + 0x1Cu;  // 0050DE02 lea ecx, [esp+0x1C]
    W32(c.eax, c.ebp);  // 0050DE06 mov [eax], ebp
    W8(c.esp + 0xB4u, uint8_t(0x1u));  // 0050DE08 mov byte ptr [esp+0xB4], 0x01
    CallAt(c, 0x0011D640, 0x0050DE15);  // 0050DE10 call 0x0011D640
    c.eax = R32(c.esp + 0xC4u);  // 0050DE15 mov eax, [esp+0xC4]
    if (c.eax == 0) {  // 0050DE1E jnz 0x0050DE31
        Push(c, 0x8016E0u);  // 0050DE20 push 0x8016E0
        c.ecx = c.esp + 0xC8u;  // 0050DE25 lea ecx, [esp+0xC8]
        CallAt(c, 0x0011DD20, 0x0050DE31);  // 0050DE2C call 0x0011DD20
    }
    c.ebp = R32(c.esp + 0xC8u);  // 0050DE31 mov ebp, [esp+0xC8]
    if (c.ebp == 0) {  // 0050DE3A jnz 0x0050DE8F
        c.ebp = R32(c.esp + 0xBCu);  // 0050DE3C mov ebp, [esp+0xBC]
        Push(c, c.ebp);  // 0050DE43 push ebp
        CallAt(c, 0x0011DB20, 0x0050DE49);  // 0050DE44 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0050DE49 add esp, 0x04
        if (c.eax == 0) {  // 0050DE4E jnz 0x0050DE55
            c.eax = 0x922E94u;  // 0050DE50 mov eax, 0x922E94
        }
        Push(c, 0xE2C020D4u);  // 0050DE55 push 0xE2C020D4
        c.ecx = c.eax;  // 0050DE5A mov ecx, eax
        CallAt(c, 0x0045CD50, 0x0050DE61);  // 0050DE5C call 0x0045CD50
        c.esi = c.eax;  // 0050DE61 mov esi, eax
        if (c.ebx >= R32(c.esi + 0x8u)) {  // 0050DE66 jb 0x0050DE74
            c.edx = c.edi + 0x3u;  // 0050DE68 lea edx, [edi+0x03]
            Push(c, c.edx);  // 0050DE6B push edx
            Push(c, c.edi);  // 0050DE6C push edi
            c.ecx = c.esi;  // 0050DE6D mov ecx, esi
            CallAt(c, 0x00015A90, 0x0050DE74);  // 0050DE6F call 0x00015A90
        }
        c.eax = R32(c.esi);  // 0050DE74 mov eax, [esi]
        c.eax = c.eax + R32(c.esp + 0x10u);  // 0050DE76 add eax, [esp+0x10]
        c.eax = R32(c.eax);  // 0050DE7A mov eax, [eax]
        Push(c, 0x0u);  // 0050DE7C push 0x00
        c.ecx = c.esp + 0xC8u;  // 0050DE7E lea ecx, [esp+0xC8]
        Push(c, c.ecx);  // 0050DE85 push ecx
        Push(c, c.eax);  // 0050DE86 push eax
        CallAt(c, R32(0x922548u), 0x0050DE8D);  // 0050DE87 call [0x00922548]
        goto loc_0050DEE6;  // 0050DE8D jmp 0x0050DEE6
    }
    c.edx = R32(c.esp + 0xBCu);  // 0050DE8F mov edx, [esp+0xBC]
    Push(c, c.edx);  // 0050DE96 push edx
    CallAt(c, 0x0011DB20, 0x0050DE9C);  // 0050DE97 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0050DE9C add esp, 0x04
    if (c.eax == 0) {  // 0050DEA1 jnz 0x0050DEA8
        c.eax = 0x922E94u;  // 0050DEA3 mov eax, 0x922E94
    }
    Push(c, 0xE2C020D4u);  // 0050DEA8 push 0xE2C020D4
    c.ecx = c.eax;  // 0050DEAD mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0050DEB4);  // 0050DEAF call 0x0045CD50
    c.esi = c.eax;  // 0050DEB4 mov esi, eax
    if (c.ebx >= R32(c.esi + 0x8u)) {  // 0050DEB9 jb 0x0050DEC7
        c.eax = c.edi + 0x3u;  // 0050DEBB lea eax, [edi+0x03]
        Push(c, c.eax);  // 0050DEBE push eax
        Push(c, c.edi);  // 0050DEBF push edi
        c.ecx = c.esi;  // 0050DEC0 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0050DEC7);  // 0050DEC2 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0050DEC7 mov eax, [esi]
    c.eax = c.eax + R32(c.esp + 0x10u);  // 0050DEC9 add eax, [esp+0x10]
    c.eax = R32(c.eax);  // 0050DECD mov eax, [eax]
    Push(c, c.ebp);  // 0050DECF push ebp
    c.ecx = c.esp + 0xC8u;  // 0050DED0 lea ecx, [esp+0xC8]
    Push(c, c.ecx);  // 0050DED7 push ecx
    Push(c, c.eax);  // 0050DED8 push eax
    CallAt(c, R32(0x922548u), 0x0050DEDF);  // 0050DED9 call [0x00922548]
    c.ebp = R32(c.esp + 0xC8u);  // 0050DEDF mov ebp, [esp+0xC8]
loc_0050DEE6:
    c.esp = c.esp + 0xCu;  // 0050DEE6 add esp, 0x0C
    Push(c, 0x0u);  // 0050DEE9 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 0050DEEB lea ecx, [esp+0x1C]
    CallAt(c, 0x0011D5D0, 0x0050DEF4);  // 0050DEEF call 0x0011D5D0
    c.edx = c.esp + 0x40u;  // 0050DEF4 lea edx, [esp+0x40]
    Push(c, c.edx);  // 0050DEF8 push edx
    c.ecx = c.esp + 0xC0u;  // 0050DEF9 lea ecx, [esp+0xC0]
    W8(c.esp + 0xB8u, uint8_t(0x4u));  // 0050DF00 mov byte ptr [esp+0xB8], 0x04
    CallAt(c, 0x00119DE0, 0x0050DF0D);  // 0050DF08 call 0x00119DE0
    Push(c, 0x7FD130u);  // 0050DF0D push 0x7FD130
    Push(c, c.eax);  // 0050DF12 push eax
    W8(c.esp + 0xBCu, uint8_t(0x5u));  // 0050DF13 mov byte ptr [esp+0xBC], 0x05
    CallAt(c, 0x0011D7C0, 0x0050DF20);  // 0050DF1B call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0050DF20 add esp, 0x08
    c.ecx = c.esp + 0x40u;  // 0050DF23 lea ecx, [esp+0x40]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0050DF27 mov bl, al
    W8(c.esp + 0xB4u, uint8_t(0x4u));  // 0050DF29 mov byte ptr [esp+0xB4], 0x04
    CallAt(c, 0x0011D640, 0x0050DF36);  // 0050DF31 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_0050E102;  // 0050DF38 jz 0x0050E102
    c.eax = R32(c.esp + 0x44u);  // 0050DF3E mov eax, [esp+0x44]
    c.ecx = c.eax;  // 0050DF42 mov ecx, eax
    c.ecx = c.ecx & 0x80000001u;  // 0050DF44 and ecx, 0x80000001
    if (int32_t(c.ecx) < 0) {  // 0050DF4A jns 0x0050DF51
        c.ecx = c.ecx - 1u;  // 0050DF4C dec ecx
        c.ecx = c.ecx | 0xFFFFFFFEu;  // 0050DF4D or ecx, 0xFFFFFFFE
        c.ecx = c.ecx + 1u;  // 0050DF50 inc ecx
    }
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0050DF51 cdq
    if (c.ecx == 0) goto loc_0050DF84;  // 0050DF52 jz 0x0050DF84 (the zero flag of 0050DF44 and ecx or 0050DF50 inc ecx: ecx is 0)
    c.eax = c.eax - c.edx;  // 0050DF54 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 1u);  // 0050DF56 sar eax, 0x01
    c.eax = c.eax + 1u;  // 0050DF58 inc eax
    Push(c, c.eax);  // 0050DF59 push eax
    c.edx = c.esp + 0x4Cu;  // 0050DF5A lea edx, [esp+0x4C]
    Push(c, 0x8016D0u);  // 0050DF5E push 0x8016D0
    Push(c, c.edx);  // 0050DF63 push edx
    CallAt(c, 0x0011A7D0, 0x0050DF69);  // 0050DF64 call 0x0011A7D0
    c.esp = c.esp + 0xCu;  // 0050DF69 add esp, 0x0C
    Push(c, c.eax);  // 0050DF6C push eax
    c.ecx = c.esp + 0x1Cu;  // 0050DF6D lea ecx, [esp+0x1C]
    W8(c.esp + 0xB8u, uint8_t(0x6u));  // 0050DF71 mov byte ptr [esp+0xB8], 0x06
    CallAt(c, 0x0011D600, 0x0050DF7E);  // 0050DF79 call 0x0011D600
    c.ecx = c.esp + 0x48u;  // 0050DF7E lea ecx, [esp+0x48]
    goto loc_0050DFB2;  // 0050DF82 jmp 0x0050DFB2
loc_0050DF84:
    c.eax = c.eax - c.edx;  // 0050DF84 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 1u);  // 0050DF86 sar eax, 0x01
    c.eax = c.eax + 1u;  // 0050DF88 inc eax
    Push(c, c.eax);  // 0050DF89 push eax
    c.eax = c.esp + 0x3Cu;  // 0050DF8A lea eax, [esp+0x3C]
    Push(c, 0x8016C0u);  // 0050DF8E push 0x8016C0
    Push(c, c.eax);  // 0050DF93 push eax
    CallAt(c, 0x0011A7D0, 0x0050DF99);  // 0050DF94 call 0x0011A7D0
    c.esp = c.esp + 0xCu;  // 0050DF99 add esp, 0x0C
    Push(c, c.eax);  // 0050DF9C push eax
    c.ecx = c.esp + 0x1Cu;  // 0050DF9D lea ecx, [esp+0x1C]
    W8(c.esp + 0xB8u, uint8_t(0x7u));  // 0050DFA1 mov byte ptr [esp+0xB8], 0x07
    CallAt(c, 0x0011D600, 0x0050DFAE);  // 0050DFA9 call 0x0011D600
    c.ecx = c.esp + 0x38u;  // 0050DFAE lea ecx, [esp+0x38]
loc_0050DFB2:
    W8(c.esp + 0xB4u, uint8_t(0x4u));  // 0050DFB2 mov byte ptr [esp+0xB4], 0x04
    CallAt(c, 0x0011D640, 0x0050DFBF);  // 0050DFBA call 0x0011D640
    LoadSS(c, 0, R32(0x922EB8u));  // 0050DFBF movss xmm0, dword ptr [0x00922EB8]
    c.ecx = c.esp + 0x18u;  // 0050DFC7 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0050DFCB push ecx
    c.edx = c.esp + 0x24u;  // 0050DFCC lea edx, [esp+0x24]
    Push(c, c.edx);  // 0050DFD0 push edx
    Push(c, c.ebp);  // 0050DFD1 push ebp
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0050DFD2 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0050DFD8 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0050DFDE movss [esp+0x34], xmm0
    CallAt(c, R32(0x92261Cu), 0x0050DFEA);  // 0050DFE4 call [0x0092261C]
    c.eax = R32(c.esp + 0xC8u);  // 0050DFEA mov eax, [esp+0xC8]
    c.edi = R32(c.esp + 0x2Cu);  // 0050DFF1 mov edi, [esp+0x2C]
    c.ebx = R32(c.esp + 0x30u);  // 0050DFF5 mov ebx, [esp+0x30]
    c.ebp = R32(c.esp + 0x34u);  // 0050DFF9 mov ebp, [esp+0x34]
    Push(c, c.eax);  // 0050DFFD push eax
    CallAt(c, 0x0011DB20, 0x0050E003);  // 0050DFFE call 0x0011DB20
    c.esp = c.esp + 0x10u;  // 0050E003 add esp, 0x10
    if (c.eax == 0) {  // 0050E008 jnz 0x0050E00F
        c.eax = 0x922E94u;  // 0050E00A mov eax, 0x922E94
    }
    Push(c, 0xE2C020D4u);  // 0050E00F push 0xE2C020D4
    c.ecx = c.eax;  // 0050E014 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0050E01B);  // 0050E016 call 0x0045CD50
    c.esi = c.eax;  // 0050E01B mov esi, eax
    c.eax = R32(c.esp + 0x14u);  // 0050E01D mov eax, [esp+0x14]
    c.ecx = R32(c.esi + 0x8u);  // 0050E021 mov ecx, [esi+0x08]
    c.eax = c.eax - 1u;  // 0050E024 dec eax
    if (c.eax >= c.ecx) {  // 0050E027 jb 0x0050E039
        c.eax = R32(c.esp + 0x14u);  // 0050E029 mov eax, [esp+0x14]
        c.ecx = c.eax + 0x3u;  // 0050E02D lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 0050E030 push ecx
        Push(c, c.eax);  // 0050E031 push eax
        c.ecx = c.esi;  // 0050E032 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0050E039);  // 0050E034 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0050E039 mov eax, [esi]
    c.ecx = R32(c.esp + 0x10u);  // 0050E03B mov ecx, [esp+0x10]
    c.esp = c.esp - 0xCu;  // 0050E03F sub esp, 0x0C
    c.edx = c.esp;  // 0050E042 mov edx, esp
    c.eax = c.eax + c.ecx;  // 0050E044 add eax, ecx
    c.eax = R32(c.eax);  // 0050E046 mov eax, [eax]
    W32(c.edx, c.edi);  // 0050E048 mov [edx], edi
    W32(c.edx + 0x4u, c.ebx);  // 0050E04A mov [edx+0x04], ebx
    Push(c, c.eax);  // 0050E04D push eax
    W32(c.edx + 0x8u, c.ebp);  // 0050E04E mov [edx+0x08], ebp
    CallAt(c, R32(0x922B24u), 0x0050E057);  // 0050E051 call [0x00922B24]
    LoadSS(c, 0, R32(0x922EB8u));  // 0050E057 movss xmm0, dword ptr [0x00922EB8]
    c.esi = R32(c.esp + 0xCCu);  // 0050E05F mov esi, [esp+0xCC]
    c.ecx = c.esp + 0x28u;  // 0050E066 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0050E06A push ecx
    c.edx = c.esp + 0x40u;  // 0050E06B lea edx, [esp+0x40]
    Push(c, c.edx);  // 0050E06F push edx
    Push(c, c.esi);  // 0050E070 push esi
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0050E071 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0050E077 movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0050E07D movss [esp+0x50], xmm0
    CallAt(c, R32(0x922620u), 0x0050E089);  // 0050E083 call [0x00922620]
    c.eax = R32(c.esp + 0x50u);  // 0050E089 mov eax, [esp+0x50]
    c.ebx = R32(c.esp + 0x48u);  // 0050E08D mov ebx, [esp+0x48]
    c.ebp = R32(c.esp + 0x4Cu);  // 0050E091 mov ebp, [esp+0x4C]
    Push(c, c.esi);  // 0050E095 push esi
    W32(c.esp + 0xA4u, c.eax);  // 0050E096 mov [esp+0xA4], eax
    CallAt(c, 0x0011DB20, 0x0050E0A2);  // 0050E09D call 0x0011DB20
    c.esp = c.esp + 0x20u;  // 0050E0A2 add esp, 0x20
    if (c.eax == 0) {  // 0050E0A7 jnz 0x0050E0AE
        c.eax = 0x922E94u;  // 0050E0A9 mov eax, 0x922E94
    }
    Push(c, 0xE2C020D4u);  // 0050E0AE push 0xE2C020D4
    c.ecx = c.eax;  // 0050E0B3 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0050E0BA);  // 0050E0B5 call 0x0045CD50
    c.edi = R32(c.esp + 0x14u);  // 0050E0BA mov edi, [esp+0x14]
    c.esi = c.eax;  // 0050E0BE mov esi, eax
    c.eax = R32(c.esp + 0x14u);  // 0050E0C0 mov eax, [esp+0x14]
    c.ecx = R32(c.esi + 0x8u);  // 0050E0C4 mov ecx, [esi+0x08]
    c.eax = c.eax - 1u;  // 0050E0C7 dec eax
    if (c.eax >= c.ecx) {  // 0050E0CA jb 0x0050E0D8
        c.ecx = c.edi + 0x3u;  // 0050E0CC lea ecx, [edi+0x03]
        Push(c, c.ecx);  // 0050E0CF push ecx
        Push(c, c.edi);  // 0050E0D0 push edi
        c.ecx = c.esi;  // 0050E0D1 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0050E0D8);  // 0050E0D3 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0050E0D8 mov eax, [esi]
    c.ecx = R32(c.esp + 0x10u);  // 0050E0DA mov ecx, [esp+0x10]
    c.esp = c.esp - 0xCu;  // 0050E0DE sub esp, 0x0C
    c.edx = c.esp;  // 0050E0E1 mov edx, esp
    W32(c.edx, c.ebx);  // 0050E0E3 mov [edx], ebx
    c.eax = c.eax + c.ecx;  // 0050E0E5 add eax, ecx
    c.ecx = R32(c.esp + 0x90u);  // 0050E0E7 mov ecx, [esp+0x90]
    W32(c.edx + 0x4u, c.ebp);  // 0050E0EE mov [edx+0x04], ebp
    W32(c.edx + 0x8u, c.ecx);  // 0050E0F1 mov [edx+0x08], ecx
    c.edx = R32(c.eax);  // 0050E0F4 mov edx, [eax]
    Push(c, c.edx);  // 0050E0F6 push edx
    CallAt(c, R32(0x922BA4u), 0x0050E0FD);  // 0050E0F7 call [0x00922BA4]
    goto loc_0050E1F7;  // 0050E0FD jmp 0x0050E1F7
loc_0050E102:
    c.eax = c.esp + 0x88u;  // 0050E102 lea eax, [esp+0x88]
    Push(c, c.ebp);  // 0050E109 push ebp
    Push(c, c.eax);  // 0050E10A push eax
    CallAt(c, R32(0x922B20u), 0x0050E111);  // 0050E10B call [0x00922B20]
    c.ecx = R32(c.esp + 0xC4u);  // 0050E111 mov ecx, [esp+0xC4]
    c.edi = R32(c.eax);  // 0050E118 mov edi, [eax]
    c.ebx = R32(c.eax + 0x4u);  // 0050E11A mov ebx, [eax+0x04]
    c.ebp = R32(c.eax + 0x8u);  // 0050E11D mov ebp, [eax+0x08]
    Push(c, c.ecx);  // 0050E120 push ecx
    CallAt(c, 0x0011DB20, 0x0050E126);  // 0050E121 call 0x0011DB20
    c.esp = c.esp + 0xCu;  // 0050E126 add esp, 0x0C
    if (c.eax == 0) {  // 0050E12B jnz 0x0050E132
        c.eax = 0x922E94u;  // 0050E12D mov eax, 0x922E94
    }
    Push(c, 0xE2C020D4u);  // 0050E132 push 0xE2C020D4
    c.ecx = c.eax;  // 0050E137 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0050E13E);  // 0050E139 call 0x0045CD50
    c.esi = c.eax;  // 0050E13E mov esi, eax
    c.eax = R32(c.esp + 0x14u);  // 0050E140 mov eax, [esp+0x14]
    c.ecx = R32(c.esi + 0x8u);  // 0050E144 mov ecx, [esi+0x08]
    c.eax = c.eax - 1u;  // 0050E147 dec eax
    if (c.eax >= c.ecx) {  // 0050E14A jb 0x0050E15C
        c.eax = R32(c.esp + 0x14u);  // 0050E14C mov eax, [esp+0x14]
        c.edx = c.eax + 0x3u;  // 0050E150 lea edx, [eax+0x03]
        Push(c, c.edx);  // 0050E153 push edx
        Push(c, c.eax);  // 0050E154 push eax
        c.ecx = c.esi;  // 0050E155 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0050E15C);  // 0050E157 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0050E15C mov eax, [esi]
    c.ecx = R32(c.esp + 0x10u);  // 0050E15E mov ecx, [esp+0x10]
    c.edx = R32(c.eax + c.ecx * 1);  // 0050E162 mov edx, [eax+ecx*1]
    c.eax = c.eax + c.ecx;  // 0050E165 add eax, ecx
    c.esp = c.esp - 0xCu;  // 0050E167 sub esp, 0x0C
    c.ecx = c.esp;  // 0050E16A mov ecx, esp
    W32(c.ecx, c.edi);  // 0050E16C mov [ecx], edi
    W32(c.ecx + 0x4u, c.ebx);  // 0050E16E mov [ecx+0x04], ebx
    Push(c, c.edx);  // 0050E171 push edx
    W32(c.ecx + 0x8u, c.ebp);  // 0050E172 mov [ecx+0x08], ebp
    CallAt(c, R32(0x922B24u), 0x0050E17B);  // 0050E175 call [0x00922B24]
    c.esi = R32(c.esp + 0xCCu);  // 0050E17B mov esi, [esp+0xCC]
    c.eax = c.esp + 0xB0u;  // 0050E182 lea eax, [esp+0xB0]
    Push(c, c.esi);  // 0050E189 push esi
    Push(c, c.eax);  // 0050E18A push eax
    CallAt(c, R32(0x922BA0u), 0x0050E191);  // 0050E18B call [0x00922BA0]
    c.edi = R32(c.eax);  // 0050E191 mov edi, [eax]
    c.ebx = R32(c.eax + 0x4u);  // 0050E193 mov ebx, [eax+0x04]
    c.ebp = R32(c.eax + 0x8u);  // 0050E196 mov ebp, [eax+0x08]
    Push(c, c.esi);  // 0050E199 push esi
    CallAt(c, 0x0011DB20, 0x0050E19F);  // 0050E19A call 0x0011DB20
    c.esp = c.esp + 0x1Cu;  // 0050E19F add esp, 0x1C
    if (c.eax == 0) {  // 0050E1A4 jnz 0x0050E1AB
        c.eax = 0x922E94u;  // 0050E1A6 mov eax, 0x922E94
    }
    Push(c, 0xE2C020D4u);  // 0050E1AB push 0xE2C020D4
    c.ecx = c.eax;  // 0050E1B0 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0050E1B7);  // 0050E1B2 call 0x0045CD50
    c.esi = c.eax;  // 0050E1B7 mov esi, eax
    c.eax = R32(c.esp + 0x14u);  // 0050E1B9 mov eax, [esp+0x14]
    c.ecx = R32(c.esi + 0x8u);  // 0050E1BD mov ecx, [esi+0x08]
    c.eax = c.eax - 1u;  // 0050E1C0 dec eax
    if (c.eax >= c.ecx) {  // 0050E1C3 jb 0x0050E1D5
        c.eax = R32(c.esp + 0x14u);  // 0050E1C5 mov eax, [esp+0x14]
        c.ecx = c.eax + 0x3u;  // 0050E1C9 lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 0050E1CC push ecx
        Push(c, c.eax);  // 0050E1CD push eax
        c.ecx = c.esi;  // 0050E1CE mov ecx, esi
        CallAt(c, 0x00015A90, 0x0050E1D5);  // 0050E1D0 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0050E1D5 mov eax, [esi]
    c.ecx = R32(c.esp + 0x10u);  // 0050E1D7 mov ecx, [esp+0x10]
    c.esp = c.esp - 0xCu;  // 0050E1DB sub esp, 0x0C
    c.edx = c.esp;  // 0050E1DE mov edx, esp
    c.eax = c.eax + c.ecx;  // 0050E1E0 add eax, ecx
    c.eax = R32(c.eax);  // 0050E1E2 mov eax, [eax]
    W32(c.edx, c.edi);  // 0050E1E4 mov [edx], edi
    W32(c.edx + 0x4u, c.ebx);  // 0050E1E6 mov [edx+0x04], ebx
    Push(c, c.eax);  // 0050E1E9 push eax
    W32(c.edx + 0x8u, c.ebp);  // 0050E1EA mov [edx+0x08], ebp
    CallAt(c, R32(0x922BA4u), 0x0050E1F3);  // 0050E1ED call [0x00922BA4]
    c.edi = R32(c.esp + 0x24u);  // 0050E1F3 mov edi, [esp+0x24]
loc_0050E1F7:
    c.ecx = R32(c.esp + 0xCCu);  // 0050E1F7 mov ecx, [esp+0xCC]
    c.esp = c.esp + 0x10u;  // 0050E1FE add esp, 0x10
    Push(c, c.ecx);  // 0050E201 push ecx
    CallAt(c, 0x0011DB20, 0x0050E207);  // 0050E202 call 0x0011DB20
    c.esi = c.eax;  // 0050E207 mov esi, eax
    c.ebp = 0u;  // 0050E209 xor ebp, ebp
    c.esp = c.esp + 0x4u;  // 0050E20B add esp, 0x04
    if (c.esi == c.ebp) {  // 0050E210 jnz 0x0050E217
        c.esi = 0x922E94u;  // 0050E212 mov esi, 0x922E94
    }
    Push(c, 0xE2C020D4u);  // 0050E217 push 0xE2C020D4
    c.ecx = c.esi;  // 0050E21C mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0050E223);  // 0050E21E call 0x0011DB70
    if (c.eax == c.ebp) {  // 0050E225 jnz 0x0050E254
        W32(c.esp + 0x58u, c.ebp);  // 0050E227 mov [esp+0x58], ebp
        W32(c.esp + 0x5Cu, c.ebp);  // 0050E22B mov [esp+0x5C], ebp
        W32(c.esp + 0x60u, c.ebp);  // 0050E22F mov [esp+0x60], ebp
        c.edx = c.esp + 0x58u;  // 0050E233 lea edx, [esp+0x58]
        Push(c, c.edx);  // 0050E237 push edx
        Push(c, 0xE2C020D4u);  // 0050E238 push 0xE2C020D4
        c.ecx = c.esi;  // 0050E23D mov ecx, esi
        W8(c.esp + 0xBCu, uint8_t(0x8u));  // 0050E23F mov byte ptr [esp+0xBC], 0x08
        CallAt(c, 0x0045CC80, 0x0050E24C);  // 0050E247 call 0x0045CC80
        W8(c.esp + 0xB4u, uint8_t(0x4u));  // 0050E24C mov byte ptr [esp+0xB4], 0x04
    }
    c.esi = R32(c.eax);  // 0050E254 mov esi, [eax]
    c.ecx = R32(c.esi + 0x8u);  // 0050E256 mov ecx, [esi+0x08]
    c.eax = c.edi - 0x1u;  // 0050E259 lea eax, [edi-0x01]
    if (c.eax < c.ecx) {  // 0050E25E jnb 0x0050E26A
        c.eax = R32(c.esi);  // 0050E260 mov eax, [esi]
        c.ebx = R32(c.esp + 0x10u);  // 0050E262 mov ebx, [esp+0x10]
        c.eax = c.eax + c.ebx;  // 0050E266 add eax, ebx
        goto loc_0050E280;  // 0050E268 jmp 0x0050E280
    }
    c.eax = c.edi + 0x3u;  // 0050E26A lea eax, [edi+0x03]
    Push(c, c.eax);  // 0050E26D push eax
    Push(c, c.edi);  // 0050E26E push edi
    c.ecx = c.esi;  // 0050E26F mov ecx, esi
    CallAt(c, 0x00015A90, 0x0050E276);  // 0050E271 call 0x00015A90
    c.ecx = R32(c.esp + 0x10u);  // 0050E276 mov ecx, [esp+0x10]
    c.eax = R32(c.esi);  // 0050E27A mov eax, [esi]
    c.eax = c.eax + c.ecx;  // 0050E27C add eax, ecx
    c.ebx = c.ecx;  // 0050E27E mov ebx, ecx
loc_0050E280:
    c.eax = R32(c.eax);  // 0050E280 mov eax, [eax]
    Push(c, c.eax);  // 0050E282 push eax
    CallAt(c, 0x0011DB20, 0x0050E288);  // 0050E283 call 0x0011DB20
    c.esi = c.eax;  // 0050E288 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0050E28A add esp, 0x04
    if (c.esi == c.ebp) {  // 0050E28F jnz 0x0050E296
        c.esi = 0x922E94u;  // 0050E291 mov esi, 0x922E94
    }
    Push(c, 0x65544C4u);  // 0050E296 push 0x65544C4
    c.ecx = c.esi;  // 0050E29B mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0050E2A2);  // 0050E29D call 0x0011DB70
    if (c.eax == c.ebp) {  // 0050E2A4 jnz 0x0050E2B8
        c.eax = R32(0x922EC0u);  // 0050E2A6 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0050E2AB push eax
        Push(c, 0x65544C4u);  // 0050E2AC push 0x65544C4
        c.ecx = c.esi;  // 0050E2B1 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0050E2B8);  // 0050E2B3 call 0x0011EA10
    }
    c.ecx = R32(c.esp + 0xBCu);  // 0050E2B8 mov ecx, [esp+0xBC]
    Push(c, c.ecx);  // 0050E2BF push ecx
    W32(c.eax, c.ebp);  // 0050E2C0 mov [eax], ebp
    CallAt(c, 0x0011DB20, 0x0050E2C7);  // 0050E2C2 call 0x0011DB20
    c.esi = c.eax;  // 0050E2C7 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0050E2C9 add esp, 0x04
    if (c.esi == c.ebp) {  // 0050E2CE jnz 0x0050E2D5
        c.esi = 0x922E94u;  // 0050E2D0 mov esi, 0x922E94
    }
    Push(c, 0xE2C020D4u);  // 0050E2D5 push 0xE2C020D4
    c.ecx = c.esi;  // 0050E2DA mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0050E2E1);  // 0050E2DC call 0x0011DB70
    if (c.eax == c.ebp) {  // 0050E2E3 jnz 0x0050E312
        W32(c.esp + 0x70u, c.ebp);  // 0050E2E5 mov [esp+0x70], ebp
        W32(c.esp + 0x74u, c.ebp);  // 0050E2E9 mov [esp+0x74], ebp
        W32(c.esp + 0x78u, c.ebp);  // 0050E2ED mov [esp+0x78], ebp
        c.edx = c.esp + 0x70u;  // 0050E2F1 lea edx, [esp+0x70]
        Push(c, c.edx);  // 0050E2F5 push edx
        Push(c, 0xE2C020D4u);  // 0050E2F6 push 0xE2C020D4
        c.ecx = c.esi;  // 0050E2FB mov ecx, esi
        W8(c.esp + 0xBCu, uint8_t(0x9u));  // 0050E2FD mov byte ptr [esp+0xBC], 0x09
        CallAt(c, 0x0045CC80, 0x0050E30A);  // 0050E305 call 0x0045CC80
        W8(c.esp + 0xB4u, uint8_t(0x4u));  // 0050E30A mov byte ptr [esp+0xB4], 0x04
    }
    c.esi = R32(c.eax);  // 0050E312 mov esi, [eax]
    c.ecx = R32(c.esi + 0x8u);  // 0050E314 mov ecx, [esi+0x08]
    c.eax = c.edi - 0x1u;  // 0050E317 lea eax, [edi-0x01]
    if (c.eax >= c.ecx) {  // 0050E31C jb 0x0050E32A
        c.eax = c.edi + 0x3u;  // 0050E31E lea eax, [edi+0x03]
        Push(c, c.eax);  // 0050E321 push eax
        Push(c, c.edi);  // 0050E322 push edi
        c.ecx = c.esi;  // 0050E323 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0050E32A);  // 0050E325 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0050E32A mov eax, [esi]
    c.ecx = R32(c.esp + 0xBCu);  // 0050E32C mov ecx, [esp+0xBC]
    c.eax = c.eax + c.ebx;  // 0050E333 add eax, ebx
    c.eax = R32(c.eax);  // 0050E335 mov eax, [eax]
    Push(c, c.ecx);  // 0050E337 push ecx
    Push(c, c.eax);  // 0050E338 push eax
    CallAt(c, R32(0x9224FCu), 0x0050E33F);  // 0050E339 call [0x009224FC]
    c.esp = c.esp + 0x8u;  // 0050E33F add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 0050E342 lea ecx, [esp+0x18]
    W8(c.esp + 0xB4u, uint8_t(0x1u));  // 0050E346 mov byte ptr [esp+0xB4], 0x01
    CallAt(c, 0x0011D640, 0x0050E353);  // 0050E34E call 0x0011D640
    c.edi = c.edi + 1u;  // 0050E353 inc edi
    c.ebx = c.ebx + 0x4u;  // 0050E354 add ebx, 0x04
    W32(c.esp + 0x10u, c.ebx);  // 0050E357 mov [esp+0x10], ebx
    c.ebx = R32(c.esp + 0xBCu);  // 0050E35B mov ebx, [esp+0xBC]
    W32(c.esp + 0x14u, c.edi);  // 0050E362 mov [esp+0x14], edi
    goto loc_0050DCF4;  // 0050E366 jmp 0x0050DCF4
loc_0050E36B:
    Push(c, 0xCu);  // 0050E36B push 0x0C
    CallAt(c, R32(0x922928u), 0x0050E373);  // 0050E36D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0050E373 add esp, 0x04
    if (c.eax != 0) {  // 0050E378 jz 0x0050E38C
        W32(c.eax, 0x7F5BA0u);  // 0050E37A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x50B9C0u);  // 0050E380 mov dword ptr [eax+0x04], 0x50B9C0
        W32(c.eax + 0x8u, c.ebx);  // 0050E387 mov [eax+0x08], ebx
        goto loc_0050E38E;  // 0050E38A jmp 0x0050E38E
    }
    c.eax = 0u;  // 0050E38C xor eax, eax
loc_0050E38E:
    Push(c, 0x0u);  // 0050E38E push 0x00
    Push(c, c.eax);  // 0050E390 push eax
    Push(c, c.ebx);  // 0050E391 push ebx
    Push(c, 0x0u);  // 0050E392 push 0x00
    Push(c, 0x0u);  // 0050E394 push 0x00
    Push(c, 0x0u);  // 0050E396 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0050E39E);  // 0050E398 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0050E39E add esp, 0x18
    c.ecx = c.esp + 0x3Cu;  // 0050E3A1 lea ecx, [esp+0x3C]
    W8(c.esp + 0xB4u, uint8_t(0x0u));  // 0050E3A5 mov byte ptr [esp+0xB4], 0x00
    CallAt(c, 0x0011D640, 0x0050E3B2);  // 0050E3AD call 0x0011D640
    c.ecx = c.esp + 0xC4u;  // 0050E3B2 lea ecx, [esp+0xC4]
    W32(c.esp + 0xB4u, 0xFFFFFFFFu);  // 0050E3B9 mov dword ptr [esp+0xB4], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0050E3C9);  // 0050E3C4 call 0x0011D640
    c.ecx = R32(c.esp + 0xACu);  // 0050E3C9 mov ecx, [esp+0xAC]
    c.edi = Pop(c);  // 0050E3D0 pop edi
    c.esi = Pop(c);  // 0050E3D1 pop esi
    c.ebp = Pop(c);  // 0050E3D2 pop ebp
    W32(c.fs_base, c.ecx);  // 0050E3D3 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0050E3DA pop ebx
    c.esp = c.esp + 0xA8u;  // 0050E3DB add esp, 0xA8
    return Ret(c);  // 0050E3E1 ret
}

// BroLvl_kasserine_pass_SetupEvent9Drones (0051B7B0): the texts kasspass_e9_drones, c_1stinfafr_lod1_multi_4, worldmodel_m1, c_afrikakorps_Multi_4_01, worldmodel_mp40; calls StringMap_Index_PROLOGUE_461120, ScriptString_SetText, HashMap_Index_PROLOGUE_4642B0, StringMap_Index_PROLOGUE_461230, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_464380, EntArrayMap_Index_PROLOGUE, DynArray_ReserveInt0_PROLOGUE
void BroLvl_kasserine_pass_SetupEvent9Drones(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x10u;  // 0051B7B0 sub esp, 0x10
    c.ecx = R32(0x921DBCu);  // 0051B7B3 mov ecx, [0x00921DBC]
    Push(c, c.ebx);  // 0051B7B9 push ebx
    Push(c, c.esi);  // 0051B7BA push esi
    Push(c, c.edi);  // 0051B7BB push edi
    Push(c, 0x7FFAB8u);  // 0051B7BC push 0x7FFAB8
    c.eax = c.esp + 0x10u;  // 0051B7C1 lea eax, [esp+0x10]
    c.edi = 0xD5FA9710u;  // 0051B7C5 mov edi, 0xD5FA9710
    Push(c, c.eax);  // 0051B7CA push eax
    c.ecx = c.ecx + 0x238u;  // 0051B7CB add ecx, 0x238
    W32(c.esp + 0x14u, c.edi);  // 0051B7D1 mov [esp+0x14], edi
    CallAt(c, 0x00461120, 0x0051B7DA);  // 0051B7D5 call 0x00461120
    c.ecx = c.eax;  // 0051B7DA mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0051B7E1);  // 0051B7DC call 0x0011DD20
    Push(c, 0x801BACu);  // 0051B7E1 push 0x801BAC
    c.ecx = c.esp + 0x10u;  // 0051B7E6 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0051B7EA push ecx
    c.ecx = R32(0x921DBCu);  // 0051B7EB mov ecx, [0x00921DBC]
    c.edx = c.esp + 0x1Cu;  // 0051B7F1 lea edx, [esp+0x1C]
    c.ebx = 0u;  // 0051B7F5 xor ebx, ebx
    Push(c, c.edx);  // 0051B7F7 push edx
    c.ecx = c.ecx + 0x814u;  // 0051B7F8 add ecx, 0x814
    W32(c.esp + 0x18u, c.ebx);  // 0051B7FE mov [esp+0x18], ebx
    W32(c.esp + 0x20u, c.edi);  // 0051B802 mov [esp+0x20], edi
    CallAt(c, 0x004642B0, 0x0051B80B);  // 0051B806 call 0x004642B0
    c.ecx = c.eax;  // 0051B80B mov ecx, eax
    CallAt(c, 0x00461230, 0x0051B812);  // 0051B80D call 0x00461230
    c.ecx = c.eax;  // 0051B812 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0051B819);  // 0051B814 call 0x0011DD20
    Push(c, 0x7F8584u);  // 0051B819 push 0x7F8584
    c.eax = c.esp + 0x18u;  // 0051B81E lea eax, [esp+0x18]
    Push(c, c.eax);  // 0051B822 push eax
    c.ecx = c.esp + 0x14u;  // 0051B823 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0051B827 push ecx
    c.ecx = R32(0x921DBCu);  // 0051B828 mov ecx, [0x00921DBC]
    c.ecx = c.ecx + 0x274u;  // 0051B82E add ecx, 0x274
    W32(c.esp + 0x20u, c.ebx);  // 0051B834 mov [esp+0x20], ebx
    W32(c.esp + 0x18u, c.edi);  // 0051B838 mov [esp+0x18], edi
    CallAt(c, 0x004642B0, 0x0051B841);  // 0051B83C call 0x004642B0
    c.ecx = c.eax;  // 0051B841 mov ecx, eax
    CallAt(c, 0x00461230, 0x0051B848);  // 0051B843 call 0x00461230
    c.ecx = c.eax;  // 0051B848 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0051B84F);  // 0051B84A call 0x0011DD20
    c.esi = R32(0x921DBCu);  // 0051B84F mov esi, [0x00921DBC]
    c.edx = c.esp + 0x14u;  // 0051B855 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0051B859 push edx
    c.eax = c.esp + 0x10u;  // 0051B85A lea eax, [esp+0x10]
    c.esi = c.esi + 0x7C8u;  // 0051B85E add esi, 0x7C8
    Push(c, c.eax);  // 0051B864 push eax
    c.ecx = c.esi;  // 0051B865 mov ecx, esi
    W32(c.esp + 0x1Cu, c.edi);  // 0051B867 mov [esp+0x1C], edi
    CallAt(c, 0x0045E6D0, 0x0051B870);  // 0051B86B call 0x0045E6D0
    c.eax = R32(c.esp + 0xCu);  // 0051B870 mov eax, [esp+0x0C]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0051B877 jnz 0x0051B89A
        c.ecx = R32(0x922EC0u);  // 0051B879 mov ecx, [0x00922EC0]
        c.edx = c.esp + 0x14u;  // 0051B87F lea edx, [esp+0x14]
        Push(c, c.edx);  // 0051B883 push edx
        c.eax = c.esp + 0x10u;  // 0051B884 lea eax, [esp+0x10]
        W32(c.esp + 0x1Cu, c.ecx);  // 0051B888 mov [esp+0x1C], ecx
        Push(c, c.eax);  // 0051B88C push eax
        c.ecx = c.esi;  // 0051B88D mov ecx, esi
        W32(c.esp + 0x1Cu, c.edi);  // 0051B88F mov [esp+0x1C], edi
        CallAt(c, 0x004608A0, 0x0051B898);  // 0051B893 call 0x004608A0
        c.eax = R32(c.eax);  // 0051B898 mov eax, [eax]
    }
    c.ecx = R32(0x8C86D8u);  // 0051B89A mov ecx, [0x008C86D8]
    Push(c, c.ebp);  // 0051B8A0 push ebp
    W32(c.eax + 0xCu, c.ecx);  // 0051B8A1 mov [eax+0x0C], ecx
    c.ecx = R32(0x921DBCu);  // 0051B8A4 mov ecx, [0x00921DBC]
    c.edx = c.esp + 0x18u;  // 0051B8AA lea edx, [esp+0x18]
    Push(c, c.edx);  // 0051B8AE push edx
    c.eax = c.esp + 0x14u;  // 0051B8AF lea eax, [esp+0x14]
    c.ebp = 0x6E28ADC5u;  // 0051B8B3 mov ebp, 0x6E28ADC5
    Push(c, c.eax);  // 0051B8B8 push eax
    c.ecx = c.ecx + 0x744u;  // 0051B8B9 add ecx, 0x744
    W32(c.esp + 0x20u, c.ebp);  // 0051B8BF mov [esp+0x20], ebp
    W32(c.esp + 0x18u, c.edi);  // 0051B8C3 mov [esp+0x18], edi
    CallAt(c, 0x00464380, 0x0051B8CC);  // 0051B8C7 call 0x00464380
    c.ecx = c.eax;  // 0051B8CC mov ecx, eax
    CallAt(c, 0x004612F0, 0x0051B8D3);  // 0051B8CE call 0x004612F0
    c.esi = c.eax;  // 0051B8D3 mov esi, eax
    if (R32(c.esi + 0x8u) <= c.ebx) {  // 0051B8D8 jnbe 0x0051B8E5
        Push(c, 0x4u);  // 0051B8DA push 0x04
        Push(c, 0x1u);  // 0051B8DC push 0x01
        c.ecx = c.esi;  // 0051B8DE mov ecx, esi
        CallAt(c, 0x0045D480, 0x0051B8E5);  // 0051B8E0 call 0x0045D480
    }
    c.ecx = R32(0x8C866Cu);  // 0051B8E5 mov ecx, [0x008C866C]
    c.esi = R32(c.esi);  // 0051B8EB mov esi, [esi]
    W32(c.esi, c.ecx);  // 0051B8ED mov [esi], ecx
    c.ecx = R32(0x921DBCu);  // 0051B8EF mov ecx, [0x00921DBC]
    c.edx = c.esp + 0x18u;  // 0051B8F5 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0051B8F9 push edx
    c.eax = c.esp + 0x14u;  // 0051B8FA lea eax, [esp+0x14]
    Push(c, c.eax);  // 0051B8FE push eax
    c.ecx = c.ecx + 0x744u;  // 0051B8FF add ecx, 0x744
    W32(c.esp + 0x20u, c.ebp);  // 0051B905 mov [esp+0x20], ebp
    W32(c.esp + 0x18u, c.edi);  // 0051B909 mov [esp+0x18], edi
    CallAt(c, 0x00464380, 0x0051B912);  // 0051B90D call 0x00464380
    c.ecx = c.eax;  // 0051B912 mov ecx, eax
    CallAt(c, 0x004612F0, 0x0051B919);  // 0051B914 call 0x004612F0
    c.esi = c.eax;  // 0051B919 mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x1u) {  // 0051B91F jnbe 0x0051B92C
        Push(c, 0x5u);  // 0051B921 push 0x05
        Push(c, 0x2u);  // 0051B923 push 0x02
        c.ecx = c.esi;  // 0051B925 mov ecx, esi
        CallAt(c, 0x0045D480, 0x0051B92C);  // 0051B927 call 0x0045D480
    }
    c.eax = R32(c.esi);  // 0051B92C mov eax, [esi]
    c.ecx = R32(0x8C8678u);  // 0051B92E mov ecx, [0x008C8678]
    c.eax = c.eax + 0x4u;  // 0051B934 add eax, 0x04
    W32(c.eax, c.ecx);  // 0051B937 mov [eax], ecx
    c.ecx = R32(0x921DBCu);  // 0051B939 mov ecx, [0x00921DBC]
    c.edx = c.esp + 0x18u;  // 0051B93F lea edx, [esp+0x18]
    Push(c, c.edx);  // 0051B943 push edx
    c.eax = c.esp + 0x14u;  // 0051B944 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0051B948 push eax
    c.ecx = c.ecx + 0x744u;  // 0051B949 add ecx, 0x744
    W32(c.esp + 0x20u, c.ebp);  // 0051B94F mov [esp+0x20], ebp
    W32(c.esp + 0x18u, c.edi);  // 0051B953 mov [esp+0x18], edi
    CallAt(c, 0x00464380, 0x0051B95C);  // 0051B957 call 0x00464380
    c.ecx = c.eax;  // 0051B95C mov ecx, eax
    CallAt(c, 0x004612F0, 0x0051B963);  // 0051B95E call 0x004612F0
    c.esi = c.eax;  // 0051B963 mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x2u) {  // 0051B969 jnbe 0x0051B976
        Push(c, 0x6u);  // 0051B96B push 0x06
        Push(c, 0x3u);  // 0051B96D push 0x03
        c.ecx = c.esi;  // 0051B96F mov ecx, esi
        CallAt(c, 0x0045D480, 0x0051B976);  // 0051B971 call 0x0045D480
    }
    c.eax = R32(c.esi);  // 0051B976 mov eax, [esi]
    c.ecx = R32(0x8C86CCu);  // 0051B978 mov ecx, [0x008C86CC]
    c.eax = c.eax + 0x8u;  // 0051B97E add eax, 0x08
    W32(c.eax, c.ecx);  // 0051B981 mov [eax], ecx
    c.ecx = R32(0x921DBCu);  // 0051B983 mov ecx, [0x00921DBC]
    c.edx = c.esp + 0x18u;  // 0051B989 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0051B98D push edx
    c.eax = c.esp + 0x14u;  // 0051B98E lea eax, [esp+0x14]
    Push(c, c.eax);  // 0051B992 push eax
    c.ecx = c.ecx + 0x744u;  // 0051B993 add ecx, 0x744
    W32(c.esp + 0x20u, 0xD5CDD358u);  // 0051B999 mov dword ptr [esp+0x20], 0xD5CDD358
    W32(c.esp + 0x18u, c.edi);  // 0051B9A1 mov [esp+0x18], edi
    CallAt(c, 0x00464380, 0x0051B9AA);  // 0051B9A5 call 0x00464380
    c.ecx = c.eax;  // 0051B9AA mov ecx, eax
    CallAt(c, 0x004612F0, 0x0051B9B1);  // 0051B9AC call 0x004612F0
    c.esi = c.eax;  // 0051B9B1 mov esi, eax
    if (R32(c.esi + 0x8u) <= c.ebx) {  // 0051B9B6 jnbe 0x0051B9C3
        Push(c, 0x4u);  // 0051B9B8 push 0x04
        Push(c, 0x1u);  // 0051B9BA push 0x01
        c.ecx = c.esi;  // 0051B9BC mov ecx, esi
        CallAt(c, 0x0045D480, 0x0051B9C3);  // 0051B9BE call 0x0045D480
    }
    c.ecx = R32(0x8C86C0u);  // 0051B9C3 mov ecx, [0x008C86C0]
    c.esi = R32(c.esi);  // 0051B9C9 mov esi, [esi]
    W32(c.esi, c.ecx);  // 0051B9CB mov [esi], ecx
    c.ecx = R32(0x921DBCu);  // 0051B9CD mov ecx, [0x00921DBC]
    c.edx = c.esp + 0x18u;  // 0051B9D3 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0051B9D7 push edx
    c.eax = c.esp + 0x14u;  // 0051B9D8 lea eax, [esp+0x14]
    c.ebx = 0xFC1193Cu;  // 0051B9DC mov ebx, 0xFC1193C
    Push(c, c.eax);  // 0051B9E1 push eax
    c.ecx = c.ecx + 0x744u;  // 0051B9E2 add ecx, 0x744
    W32(c.esp + 0x20u, c.ebx);  // 0051B9E8 mov [esp+0x20], ebx
    W32(c.esp + 0x18u, c.edi);  // 0051B9EC mov [esp+0x18], edi
    CallAt(c, 0x00464380, 0x0051B9F5);  // 0051B9F0 call 0x00464380
    c.ecx = c.eax;  // 0051B9F5 mov ecx, eax
    CallAt(c, 0x004612F0, 0x0051B9FC);  // 0051B9F7 call 0x004612F0
    c.esi = c.eax;  // 0051B9FC mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 0051B9FE mov eax, [esi+0x08]
    if (int32_t(c.eax) == 0) {  // 0051BA03 jnbe 0x0051BA10
        Push(c, 0x4u);  // 0051BA05 push 0x04
        Push(c, 0x1u);  // 0051BA07 push 0x01
        c.ecx = c.esi;  // 0051BA09 mov ecx, esi
        CallAt(c, 0x0045D480, 0x0051BA10);  // 0051BA0B call 0x0045D480
    }
    c.ecx = R32(0x8C86B4u);  // 0051BA10 mov ecx, [0x008C86B4]
    c.esi = R32(c.esi);  // 0051BA16 mov esi, [esi]
    W32(c.esi, c.ecx);  // 0051BA18 mov [esi], ecx
    c.ecx = R32(0x921DBCu);  // 0051BA1A mov ecx, [0x00921DBC]
    c.edx = c.esp + 0x18u;  // 0051BA20 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0051BA24 push edx
    c.eax = c.esp + 0x14u;  // 0051BA25 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0051BA29 push eax
    c.ecx = c.ecx + 0x744u;  // 0051BA2A add ecx, 0x744
    W32(c.esp + 0x20u, c.ebx);  // 0051BA30 mov [esp+0x20], ebx
    W32(c.esp + 0x18u, c.edi);  // 0051BA34 mov [esp+0x18], edi
    CallAt(c, 0x00464380, 0x0051BA3D);  // 0051BA38 call 0x00464380
    c.ecx = c.eax;  // 0051BA3D mov ecx, eax
    CallAt(c, 0x004612F0, 0x0051BA44);  // 0051BA3F call 0x004612F0
    c.esi = c.eax;  // 0051BA44 mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x1u) {  // 0051BA4A jnbe 0x0051BA57
        Push(c, 0x5u);  // 0051BA4C push 0x05
        Push(c, 0x2u);  // 0051BA4E push 0x02
        c.ecx = c.esi;  // 0051BA50 mov ecx, esi
        CallAt(c, 0x0045D480, 0x0051BA57);  // 0051BA52 call 0x0045D480
    }
    c.eax = R32(c.esi);  // 0051BA57 mov eax, [esi]
    c.ecx = R32(0x8C8684u);  // 0051BA59 mov ecx, [0x008C8684]
    c.eax = c.eax + 0x4u;  // 0051BA5F add eax, 0x04
    W32(c.eax, c.ecx);  // 0051BA62 mov [eax], ecx
    c.ecx = R32(0x921DBCu);  // 0051BA64 mov ecx, [0x00921DBC]
    c.edx = c.esp + 0x18u;  // 0051BA6A lea edx, [esp+0x18]
    Push(c, c.edx);  // 0051BA6E push edx
    c.eax = c.esp + 0x14u;  // 0051BA6F lea eax, [esp+0x14]
    Push(c, c.eax);  // 0051BA73 push eax
    c.ecx = c.ecx + 0x744u;  // 0051BA74 add ecx, 0x744
    W32(c.esp + 0x20u, c.ebx);  // 0051BA7A mov [esp+0x20], ebx
    W32(c.esp + 0x18u, c.edi);  // 0051BA7E mov [esp+0x18], edi
    CallAt(c, 0x00464380, 0x0051BA87);  // 0051BA82 call 0x00464380
    c.ecx = c.eax;  // 0051BA87 mov ecx, eax
    CallAt(c, 0x004612F0, 0x0051BA8E);  // 0051BA89 call 0x004612F0
    c.esi = c.eax;  // 0051BA8E mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x2u) {  // 0051BA94 jnbe 0x0051BAA1
        Push(c, 0x6u);  // 0051BA96 push 0x06
        Push(c, 0x3u);  // 0051BA98 push 0x03
        c.ecx = c.esi;  // 0051BA9A mov ecx, esi
        CallAt(c, 0x0045D480, 0x0051BAA1);  // 0051BA9C call 0x0045D480
    }
    c.eax = R32(c.esi);  // 0051BAA1 mov eax, [esi]
    c.ecx = R32(0x8C8690u);  // 0051BAA3 mov ecx, [0x008C8690]
    c.eax = c.eax + 0x8u;  // 0051BAA9 add eax, 0x08
    W32(c.eax, c.ecx);  // 0051BAAC mov [eax], ecx
    c.ecx = R32(0x921DBCu);  // 0051BAAE mov ecx, [0x00921DBC]
    c.edx = c.esp + 0x18u;  // 0051BAB4 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0051BAB8 push edx
    c.eax = c.esp + 0x14u;  // 0051BAB9 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0051BABD push eax
    c.ecx = c.ecx + 0x744u;  // 0051BABE add ecx, 0x744
    W32(c.esp + 0x20u, c.ebx);  // 0051BAC4 mov [esp+0x20], ebx
    W32(c.esp + 0x18u, c.edi);  // 0051BAC8 mov [esp+0x18], edi
    CallAt(c, 0x00464380, 0x0051BAD1);  // 0051BACC call 0x00464380
    c.ecx = c.eax;  // 0051BAD1 mov ecx, eax
    CallAt(c, 0x004612F0, 0x0051BAD8);  // 0051BAD3 call 0x004612F0
    c.esi = c.eax;  // 0051BAD8 mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x3u) {  // 0051BADE jnbe 0x0051BAEB
        Push(c, 0x7u);  // 0051BAE0 push 0x07
        Push(c, 0x4u);  // 0051BAE2 push 0x04
        c.ecx = c.esi;  // 0051BAE4 mov ecx, esi
        CallAt(c, 0x0045D480, 0x0051BAEB);  // 0051BAE6 call 0x0045D480
    }
    c.eax = R32(c.esi);  // 0051BAEB mov eax, [esi]
    c.ecx = R32(0x8C869Cu);  // 0051BAED mov ecx, [0x008C869C]
    c.eax = c.eax + 0xCu;  // 0051BAF3 add eax, 0x0C
    W32(c.eax, c.ecx);  // 0051BAF6 mov [eax], ecx
    c.ecx = R32(0x921DBCu);  // 0051BAF8 mov ecx, [0x00921DBC]
    c.edx = c.esp + 0x18u;  // 0051BAFE lea edx, [esp+0x18]
    Push(c, c.edx);  // 0051BB02 push edx
    c.eax = c.esp + 0x14u;  // 0051BB03 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0051BB07 push eax
    c.ecx = c.ecx + 0x744u;  // 0051BB08 add ecx, 0x744
    W32(c.esp + 0x20u, c.ebx);  // 0051BB0E mov [esp+0x20], ebx
    W32(c.esp + 0x18u, c.edi);  // 0051BB12 mov [esp+0x18], edi
    CallAt(c, 0x00464380, 0x0051BB1B);  // 0051BB16 call 0x00464380
    c.ecx = c.eax;  // 0051BB1B mov ecx, eax
    CallAt(c, 0x004612F0, 0x0051BB22);  // 0051BB1D call 0x004612F0
    c.esi = c.eax;  // 0051BB22 mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x4u) {  // 0051BB28 jnbe 0x0051BB35
        Push(c, 0x8u);  // 0051BB2A push 0x08
        Push(c, 0x5u);  // 0051BB2C push 0x05
        c.ecx = c.esi;  // 0051BB2E mov ecx, esi
        CallAt(c, 0x0045D480, 0x0051BB35);  // 0051BB30 call 0x0045D480
    }
    c.eax = R32(c.esi);  // 0051BB35 mov eax, [esi]
    c.ecx = R32(0x8C86A8u);  // 0051BB37 mov ecx, [0x008C86A8]
    c.eax = c.eax + 0x10u;  // 0051BB3D add eax, 0x10
    W32(c.eax, c.ecx);  // 0051BB40 mov [eax], ecx
    c.ecx = R32(0x921DBCu);  // 0051BB42 mov ecx, [0x00921DBC]
    Push(c, 0x7FFAB8u);  // 0051BB48 push 0x7FFAB8
    c.edx = c.esp + 0x1Cu;  // 0051BB4D lea edx, [esp+0x1C]
    c.edi = 0x189E587Fu;  // 0051BB51 mov edi, 0x189E587F
    Push(c, c.edx);  // 0051BB56 push edx
    c.ecx = c.ecx + 0x238u;  // 0051BB57 add ecx, 0x238
    W32(c.esp + 0x20u, c.edi);  // 0051BB5D mov [esp+0x20], edi
    CallAt(c, 0x00461120, 0x0051BB66);  // 0051BB61 call 0x00461120
    c.ecx = c.eax;  // 0051BB66 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0051BB6D);  // 0051BB68 call 0x0011DD20
    Push(c, 0x801BD8u);  // 0051BB6D push 0x801BD8
    c.eax = c.esp + 0x1Cu;  // 0051BB72 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0051BB76 push eax
    c.ecx = c.esp + 0x18u;  // 0051BB77 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0051BB7B push ecx
    c.ecx = R32(0x921DBCu);  // 0051BB7C mov ecx, [0x00921DBC]
    c.esi = 0u;  // 0051BB82 xor esi, esi
    c.ecx = c.ecx + 0x814u;  // 0051BB84 add ecx, 0x814
    W32(c.esp + 0x24u, c.esi);  // 0051BB8A mov [esp+0x24], esi
    W32(c.esp + 0x1Cu, c.edi);  // 0051BB8E mov [esp+0x1C], edi
    CallAt(c, 0x004642B0, 0x0051BB97);  // 0051BB92 call 0x004642B0
    c.ecx = c.eax;  // 0051BB97 mov ecx, eax
    CallAt(c, 0x00461230, 0x0051BB9E);  // 0051BB99 call 0x00461230
    c.ecx = c.eax;  // 0051BB9E mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0051BBA5);  // 0051BBA0 call 0x0011DD20
    c.ecx = R32(0x921DBCu);  // 0051BBA5 mov ecx, [0x00921DBC]
    Push(c, 0x801BC8u);  // 0051BBAB push 0x801BC8
    c.edx = c.esp + 0x1Cu;  // 0051BBB0 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0051BBB4 push edx
    c.eax = c.esp + 0x18u;  // 0051BBB5 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0051BBB9 push eax
    c.ecx = c.ecx + 0x274u;  // 0051BBBA add ecx, 0x274
    W32(c.esp + 0x24u, c.esi);  // 0051BBC0 mov [esp+0x24], esi
    W32(c.esp + 0x1Cu, c.edi);  // 0051BBC4 mov [esp+0x1C], edi
    CallAt(c, 0x004642B0, 0x0051BBCD);  // 0051BBC8 call 0x004642B0
    c.ecx = c.eax;  // 0051BBCD mov ecx, eax
    CallAt(c, 0x00461230, 0x0051BBD4);  // 0051BBCF call 0x00461230
    c.ecx = c.eax;  // 0051BBD4 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0051BBDB);  // 0051BBD6 call 0x0011DD20
    c.esi = R32(0x921DBCu);  // 0051BBDB mov esi, [0x00921DBC]
    c.ecx = c.esp + 0x18u;  // 0051BBE1 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0051BBE5 push ecx
    c.edx = c.esp + 0x14u;  // 0051BBE6 lea edx, [esp+0x14]
    c.esi = c.esi + 0x7C8u;  // 0051BBEA add esi, 0x7C8
    Push(c, c.edx);  // 0051BBF0 push edx
    c.ecx = c.esi;  // 0051BBF1 mov ecx, esi
    W32(c.esp + 0x20u, c.edi);  // 0051BBF3 mov [esp+0x20], edi
    CallAt(c, 0x0045E6D0, 0x0051BBFC);  // 0051BBF7 call 0x0045E6D0
    c.eax = R32(c.esp + 0x10u);  // 0051BBFC mov eax, [esp+0x10]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0051BC03 jnz 0x0051BC25
        c.eax = R32(0x922EC0u);  // 0051BC05 mov eax, [0x00922EC0]
        c.ecx = c.esp + 0x18u;  // 0051BC0A lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 0051BC0E push ecx
        c.edx = c.esp + 0x14u;  // 0051BC0F lea edx, [esp+0x14]
        Push(c, c.edx);  // 0051BC13 push edx
        c.ecx = c.esi;  // 0051BC14 mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 0051BC16 mov [esp+0x20], edi
        W32(c.esp + 0x24u, c.eax);  // 0051BC1A mov [esp+0x24], eax
        CallAt(c, 0x004608A0, 0x0051BC23);  // 0051BC1E call 0x004608A0
        c.eax = R32(c.eax);  // 0051BC23 mov eax, [eax]
    }
    c.ecx = R32(0x8C86D8u);  // 0051BC25 mov ecx, [0x008C86D8]
    W32(c.eax + 0xCu, c.ecx);  // 0051BC2B mov [eax+0x0C], ecx
    c.ecx = R32(0x921DBCu);  // 0051BC2E mov ecx, [0x00921DBC]
    c.edx = c.esp + 0x18u;  // 0051BC34 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0051BC38 push edx
    c.eax = c.esp + 0x14u;  // 0051BC39 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0051BC3D push eax
    c.ecx = c.ecx + 0x744u;  // 0051BC3E add ecx, 0x744
    W32(c.esp + 0x20u, c.ebp);  // 0051BC44 mov [esp+0x20], ebp
    W32(c.esp + 0x18u, c.edi);  // 0051BC48 mov [esp+0x18], edi
    CallAt(c, 0x00464380, 0x0051BC51);  // 0051BC4C call 0x00464380
    c.ecx = c.eax;  // 0051BC51 mov ecx, eax
    CallAt(c, 0x004612F0, 0x0051BC58);  // 0051BC53 call 0x004612F0
    c.esi = c.eax;  // 0051BC58 mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 0051BC5A mov eax, [esi+0x08]
    if (int32_t(c.eax) == 0) {  // 0051BC5F jnbe 0x0051BC6C
        Push(c, 0x4u);  // 0051BC61 push 0x04
        Push(c, 0x1u);  // 0051BC63 push 0x01
        c.ecx = c.esi;  // 0051BC65 mov ecx, esi
        CallAt(c, 0x0045D480, 0x0051BC6C);  // 0051BC67 call 0x0045D480
    }
    c.ecx = R32(0x8C866Cu);  // 0051BC6C mov ecx, [0x008C866C]
    c.esi = R32(c.esi);  // 0051BC72 mov esi, [esi]
    W32(c.esi, c.ecx);  // 0051BC74 mov [esi], ecx
    c.ecx = R32(0x921DBCu);  // 0051BC76 mov ecx, [0x00921DBC]
    c.edx = c.esp + 0x18u;  // 0051BC7C lea edx, [esp+0x18]
    Push(c, c.edx);  // 0051BC80 push edx
    c.eax = c.esp + 0x14u;  // 0051BC81 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0051BC85 push eax
    c.ecx = c.ecx + 0x744u;  // 0051BC86 add ecx, 0x744
    W32(c.esp + 0x20u, c.ebp);  // 0051BC8C mov [esp+0x20], ebp
    W32(c.esp + 0x18u, c.edi);  // 0051BC90 mov [esp+0x18], edi
    CallAt(c, 0x00464380, 0x0051BC99);  // 0051BC94 call 0x00464380
    c.ecx = c.eax;  // 0051BC99 mov ecx, eax
    CallAt(c, 0x004612F0, 0x0051BCA0);  // 0051BC9B call 0x004612F0
    c.esi = c.eax;  // 0051BCA0 mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x1u) {  // 0051BCA6 jnbe 0x0051BCB3
        Push(c, 0x5u);  // 0051BCA8 push 0x05
        Push(c, 0x2u);  // 0051BCAA push 0x02
        c.ecx = c.esi;  // 0051BCAC mov ecx, esi
        CallAt(c, 0x0045D480, 0x0051BCB3);  // 0051BCAE call 0x0045D480
    }
    c.eax = R32(c.esi);  // 0051BCB3 mov eax, [esi]
    c.ecx = R32(0x8C8678u);  // 0051BCB5 mov ecx, [0x008C8678]
    c.eax = c.eax + 0x4u;  // 0051BCBB add eax, 0x04
    W32(c.eax, c.ecx);  // 0051BCBE mov [eax], ecx
    c.ecx = R32(0x921DBCu);  // 0051BCC0 mov ecx, [0x00921DBC]
    c.edx = c.esp + 0x18u;  // 0051BCC6 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0051BCCA push edx
    c.eax = c.esp + 0x14u;  // 0051BCCB lea eax, [esp+0x14]
    Push(c, c.eax);  // 0051BCCF push eax
    c.ecx = c.ecx + 0x744u;  // 0051BCD0 add ecx, 0x744
    W32(c.esp + 0x20u, c.ebp);  // 0051BCD6 mov [esp+0x20], ebp
    W32(c.esp + 0x18u, c.edi);  // 0051BCDA mov [esp+0x18], edi
    CallAt(c, 0x00464380, 0x0051BCE3);  // 0051BCDE call 0x00464380
    c.ecx = c.eax;  // 0051BCE3 mov ecx, eax
    CallAt(c, 0x004612F0, 0x0051BCEA);  // 0051BCE5 call 0x004612F0
    c.esi = c.eax;  // 0051BCEA mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 0051BCEC mov eax, [esi+0x08]
    c.ebp = 0x2u;  // 0051BCEF mov ebp, 0x02
    if (c.eax <= c.ebp) {  // 0051BCF6 jnbe 0x0051BD03
        Push(c, 0x6u);  // 0051BCF8 push 0x06
        Push(c, 0x3u);  // 0051BCFA push 0x03
        c.ecx = c.esi;  // 0051BCFC mov ecx, esi
        CallAt(c, 0x0045D480, 0x0051BD03);  // 0051BCFE call 0x0045D480
    }
    c.eax = R32(c.esi);  // 0051BD03 mov eax, [esi]
    c.ecx = R32(0x8C86CCu);  // 0051BD05 mov ecx, [0x008C86CC]
    c.eax = c.eax + 0x8u;  // 0051BD0B add eax, 0x08
    W32(c.eax, c.ecx);  // 0051BD0E mov [eax], ecx
    c.ecx = R32(0x921DBCu);  // 0051BD10 mov ecx, [0x00921DBC]
    c.edx = c.esp + 0x18u;  // 0051BD16 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0051BD1A push edx
    c.eax = c.esp + 0x14u;  // 0051BD1B lea eax, [esp+0x14]
    Push(c, c.eax);  // 0051BD1F push eax
    c.ecx = c.ecx + 0x744u;  // 0051BD20 add ecx, 0x744
    W32(c.esp + 0x20u, 0xD5CDD358u);  // 0051BD26 mov dword ptr [esp+0x20], 0xD5CDD358
    W32(c.esp + 0x18u, c.edi);  // 0051BD2E mov [esp+0x18], edi
    CallAt(c, 0x00464380, 0x0051BD37);  // 0051BD32 call 0x00464380
    c.ecx = c.eax;  // 0051BD37 mov ecx, eax
    CallAt(c, 0x004612F0, 0x0051BD3E);  // 0051BD39 call 0x004612F0
    c.esi = c.eax;  // 0051BD3E mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 0051BD40 mov eax, [esi+0x08]
    if (int32_t(c.eax) == 0) {  // 0051BD45 jnbe 0x0051BD52
        Push(c, 0x4u);  // 0051BD47 push 0x04
        Push(c, 0x1u);  // 0051BD49 push 0x01
        c.ecx = c.esi;  // 0051BD4B mov ecx, esi
        CallAt(c, 0x0045D480, 0x0051BD52);  // 0051BD4D call 0x0045D480
    }
    c.ecx = R32(0x8C86C0u);  // 0051BD52 mov ecx, [0x008C86C0]
    c.esi = R32(c.esi);  // 0051BD58 mov esi, [esi]
    W32(c.esi, c.ecx);  // 0051BD5A mov [esi], ecx
    c.ecx = R32(0x921DBCu);  // 0051BD5C mov ecx, [0x00921DBC]
    c.edx = c.esp + 0x18u;  // 0051BD62 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0051BD66 push edx
    c.eax = c.esp + 0x14u;  // 0051BD67 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0051BD6B push eax
    c.ecx = c.ecx + 0x744u;  // 0051BD6C add ecx, 0x744
    W32(c.esp + 0x20u, c.ebx);  // 0051BD72 mov [esp+0x20], ebx
    W32(c.esp + 0x18u, c.edi);  // 0051BD76 mov [esp+0x18], edi
    CallAt(c, 0x00464380, 0x0051BD7F);  // 0051BD7A call 0x00464380
    c.ecx = c.eax;  // 0051BD7F mov ecx, eax
    CallAt(c, 0x004612F0, 0x0051BD86);  // 0051BD81 call 0x004612F0
    c.esi = c.eax;  // 0051BD86 mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 0051BD88 mov eax, [esi+0x08]
    if (int32_t(c.eax) == 0) {  // 0051BD8D jnbe 0x0051BD9A
        Push(c, 0x4u);  // 0051BD8F push 0x04
        Push(c, 0x1u);  // 0051BD91 push 0x01
        c.ecx = c.esi;  // 0051BD93 mov ecx, esi
        CallAt(c, 0x0045D480, 0x0051BD9A);  // 0051BD95 call 0x0045D480
    }
    c.ecx = R32(0x8C86B4u);  // 0051BD9A mov ecx, [0x008C86B4]
    c.esi = R32(c.esi);  // 0051BDA0 mov esi, [esi]
    W32(c.esi, c.ecx);  // 0051BDA2 mov [esi], ecx
    c.ecx = R32(0x921DBCu);  // 0051BDA4 mov ecx, [0x00921DBC]
    c.edx = c.esp + 0x18u;  // 0051BDAA lea edx, [esp+0x18]
    Push(c, c.edx);  // 0051BDAE push edx
    c.eax = c.esp + 0x14u;  // 0051BDAF lea eax, [esp+0x14]
    Push(c, c.eax);  // 0051BDB3 push eax
    c.ecx = c.ecx + 0x744u;  // 0051BDB4 add ecx, 0x744
    W32(c.esp + 0x20u, c.ebx);  // 0051BDBA mov [esp+0x20], ebx
    W32(c.esp + 0x18u, c.edi);  // 0051BDBE mov [esp+0x18], edi
    CallAt(c, 0x00464380, 0x0051BDC7);  // 0051BDC2 call 0x00464380
    c.ecx = c.eax;  // 0051BDC7 mov ecx, eax
    CallAt(c, 0x004612F0, 0x0051BDCE);  // 0051BDC9 call 0x004612F0
    c.esi = c.eax;  // 0051BDCE mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x1u) {  // 0051BDD4 jnbe 0x0051BDE0
        Push(c, 0x5u);  // 0051BDD6 push 0x05
        Push(c, c.ebp);  // 0051BDD8 push ebp
        c.ecx = c.esi;  // 0051BDD9 mov ecx, esi
        CallAt(c, 0x0045D480, 0x0051BDE0);  // 0051BDDB call 0x0045D480
    }
    c.eax = R32(c.esi);  // 0051BDE0 mov eax, [esi]
    c.ecx = R32(0x8C8684u);  // 0051BDE2 mov ecx, [0x008C8684]
    c.eax = c.eax + 0x4u;  // 0051BDE8 add eax, 0x04
    W32(c.eax, c.ecx);  // 0051BDEB mov [eax], ecx
    c.ecx = R32(0x921DBCu);  // 0051BDED mov ecx, [0x00921DBC]
    c.edx = c.esp + 0x18u;  // 0051BDF3 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0051BDF7 push edx
    c.eax = c.esp + 0x14u;  // 0051BDF8 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0051BDFC push eax
    c.ecx = c.ecx + 0x744u;  // 0051BDFD add ecx, 0x744
    W32(c.esp + 0x20u, c.ebx);  // 0051BE03 mov [esp+0x20], ebx
    W32(c.esp + 0x18u, c.edi);  // 0051BE07 mov [esp+0x18], edi
    CallAt(c, 0x00464380, 0x0051BE10);  // 0051BE0B call 0x00464380
    c.ecx = c.eax;  // 0051BE10 mov ecx, eax
    CallAt(c, 0x004612F0, 0x0051BE17);  // 0051BE12 call 0x004612F0
    c.esi = c.eax;  // 0051BE17 mov esi, eax
    ua = R32(c.esi + 0x8u); ub = c.ebp;
    c.ebp = Pop(c);  // 0051BE1C pop ebp
    if (ua <= ub) {  // 0051BE1D jnbe 0x0051BE2A
        Push(c, 0x6u);  // 0051BE1F push 0x06
        Push(c, 0x3u);  // 0051BE21 push 0x03
        c.ecx = c.esi;  // 0051BE23 mov ecx, esi
        CallAt(c, 0x0045D480, 0x0051BE2A);  // 0051BE25 call 0x0045D480
    }
    c.eax = R32(c.esi);  // 0051BE2A mov eax, [esi]
    c.ecx = R32(0x8C8690u);  // 0051BE2C mov ecx, [0x008C8690]
    c.eax = c.eax + 0x8u;  // 0051BE32 add eax, 0x08
    W32(c.eax, c.ecx);  // 0051BE35 mov [eax], ecx
    c.ecx = R32(0x921DBCu);  // 0051BE37 mov ecx, [0x00921DBC]
    c.edx = c.esp + 0x14u;  // 0051BE3D lea edx, [esp+0x14]
    Push(c, c.edx);  // 0051BE41 push edx
    c.eax = c.esp + 0x10u;  // 0051BE42 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0051BE46 push eax
    c.ecx = c.ecx + 0x744u;  // 0051BE47 add ecx, 0x744
    W32(c.esp + 0x1Cu, c.ebx);  // 0051BE4D mov [esp+0x1C], ebx
    W32(c.esp + 0x14u, c.edi);  // 0051BE51 mov [esp+0x14], edi
    CallAt(c, 0x00464380, 0x0051BE5A);  // 0051BE55 call 0x00464380
    c.ecx = c.eax;  // 0051BE5A mov ecx, eax
    CallAt(c, 0x004612F0, 0x0051BE61);  // 0051BE5C call 0x004612F0
    c.esi = c.eax;  // 0051BE61 mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x3u) {  // 0051BE67 jnbe 0x0051BE74
        Push(c, 0x7u);  // 0051BE69 push 0x07
        Push(c, 0x4u);  // 0051BE6B push 0x04
        c.ecx = c.esi;  // 0051BE6D mov ecx, esi
        CallAt(c, 0x0045D480, 0x0051BE74);  // 0051BE6F call 0x0045D480
    }
    c.eax = R32(c.esi);  // 0051BE74 mov eax, [esi]
    c.ecx = R32(0x8C869Cu);  // 0051BE76 mov ecx, [0x008C869C]
    c.eax = c.eax + 0xCu;  // 0051BE7C add eax, 0x0C
    W32(c.eax, c.ecx);  // 0051BE7F mov [eax], ecx
    c.ecx = R32(0x921DBCu);  // 0051BE81 mov ecx, [0x00921DBC]
    c.edx = c.esp + 0x14u;  // 0051BE87 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0051BE8B push edx
    c.eax = c.esp + 0x10u;  // 0051BE8C lea eax, [esp+0x10]
    Push(c, c.eax);  // 0051BE90 push eax
    c.ecx = c.ecx + 0x744u;  // 0051BE91 add ecx, 0x744
    W32(c.esp + 0x1Cu, c.ebx);  // 0051BE97 mov [esp+0x1C], ebx
    W32(c.esp + 0x14u, c.edi);  // 0051BE9B mov [esp+0x14], edi
    CallAt(c, 0x00464380, 0x0051BEA4);  // 0051BE9F call 0x00464380
    c.ecx = c.eax;  // 0051BEA4 mov ecx, eax
    CallAt(c, 0x004612F0, 0x0051BEAB);  // 0051BEA6 call 0x004612F0
    c.esi = c.eax;  // 0051BEAB mov esi, eax
    if (R32(c.esi + 0x8u) > 0x4u) {  // 0051BEB1 jbe 0x0051BEC7
        c.esi = R32(c.esi);  // 0051BEB3 mov esi, [esi]
        c.ecx = R32(0x8C86A8u);  // 0051BEB5 mov ecx, [0x008C86A8]
        c.esi = c.esi + 0x10u;  // 0051BEBB add esi, 0x10
        c.edi = Pop(c);  // 0051BEBE pop edi
        W32(c.esi, c.ecx);  // 0051BEBF mov [esi], ecx
        c.esi = Pop(c);  // 0051BEC1 pop esi
        c.ebx = Pop(c);  // 0051BEC2 pop ebx
        c.esp = c.esp + 0x10u;  // 0051BEC3 add esp, 0x10
        return Ret(c);  // 0051BEC6 ret
    }
    Push(c, 0x8u);  // 0051BEC7 push 0x08
    Push(c, 0x5u);  // 0051BEC9 push 0x05
    c.ecx = c.esi;  // 0051BECB mov ecx, esi
    CallAt(c, 0x0045D480, 0x0051BED2);  // 0051BECD call 0x0045D480
    c.esi = R32(c.esi);  // 0051BED2 mov esi, [esi]
    c.edx = R32(0x8C86A8u);  // 0051BED4 mov edx, [0x008C86A8]
    c.esi = c.esi + 0x10u;  // 0051BEDA add esi, 0x10
    c.edi = Pop(c);  // 0051BEDD pop edi
    W32(c.esi, c.edx);  // 0051BEDE mov [esi], edx
    c.esi = Pop(c);  // 0051BEE0 pop esi
    c.ebx = Pop(c);  // 0051BEE1 pop ebx
    c.esp = c.esp + 0x10u;  // 0051BEE2 add esp, 0x10
    return Ret(c);  // 0051BEE5 ret
}

// LevelScript_kasserine_pass_CallFunctionByHash (0052A470): calls Scr_AddThreadImport, Scr_StartThread_ent_ent_i_PROLOGUE, Scr_StartThread_ent_i_ent_PROLOGUE, Scr_StartThread_ent_ent_PROLOGUE
void LevelScript_kasserine_pass_CallFunctionByHash(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0052A470 mov eax, [esp+0x04]
    if (c.eax <= 0x7803136Cu) {  // 0052A479 jnbe 0x0052A93A
        if (c.eax != 0x7803136Cu) {  // 0052A47F jz 0x0052A928
            if (c.eax <= 0x4A4686A3u) {  // 0052A48A jnbe 0x0052A6FA
                if (c.eax != 0x4A4686A3u) {  // 0052A490 jz 0x0052A6D9
                    if (c.eax <= 0x172D901Fu) {  // 0052A49B jnbe 0x0052A5CC
                        if (c.eax != 0x172D901Fu) {  // 0052A4A1 jz 0x0052A5AB
                            if (c.eax <= 0xA0C1C58u) {  // 0052A4AC jnbe 0x0052A54D
                                if (c.eax != 0xA0C1C58u) {  // 0052A4B2 jz 0x0052A52C
                                    if (c.eax <= 0x3305D88u) {  // 0052A4B9 jnbe 0x0052A514
                                        if (c.eax != 0x3305D88u) {  // 0052A4BB jz 0x0052A502
                                            if (c.eax != 0x24380Au) {  // 0052A4C2 jz 0x0052A4F0
                                                if (c.eax != 0x177A054u) goto loc_0052AD91;  // 0052A4C9 jnz 0x0052AD91
                                                Push(c, c.ecx);  // 0052A4CF push ecx
                                                c.ecx = R32(c.esp + 0xCu);  // 0052A4D0 mov ecx, [esp+0x0C]
                                                c.eax = c.esp;  // 0052A4D4 mov eax, esp
                                                Push(c, 0x503FE0u);  // 0052A4D6 push 0x503FE0
                                                Push(c, 0x0u);  // 0052A4DB push 0x00
                                                Push(c, 0x0u);  // 0052A4DD push 0x00
                                                Push(c, 0x0u);  // 0052A4DF push 0x00
                                                Push(c, 0x0u);  // 0052A4E1 push 0x00
                                                W32(c.eax, c.ecx);  // 0052A4E3 mov [eax], ecx
                                                CallAt(c, 0x0011A910, 0x0052A4EA);  // 0052A4E5 call 0x0011A910
                                                c.esp = c.esp + 0x18u;  // 0052A4EA add esp, 0x18
                                                SetLow8(c.eax, 0x1u);  // 0052A4ED mov al, 0x01
                                                return Ret(c);  // 0052A4EF ret
                                            }
                                            c.edx = c.esp + 0xCu;  // 0052A4F0 lea edx, [esp+0x0C]
                                            Push(c, c.edx);  // 0052A4F4 push edx
                                            Push(c, c.ecx);  // 0052A4F5 push ecx
                                            c.eax = c.esp;  // 0052A4F6 mov eax, esp
                                            Push(c, 0x19B6B0u);  // 0052A4F8 push 0x19B6B0
                                            goto loc_0052AC38;  // 0052A4FD jmp 0x0052AC38
                                        }
                                        c.edx = c.esp + 0xCu;  // 0052A502 lea edx, [esp+0x0C]
                                        Push(c, c.edx);  // 0052A506 push edx
                                        Push(c, c.ecx);  // 0052A507 push ecx
                                        c.eax = c.esp;  // 0052A508 mov eax, esp
                                        Push(c, 0x1288E0u);  // 0052A50A push 0x1288E0
                                        goto loc_0052AC38;  // 0052A50F jmp 0x0052AC38
                                    }
                                    if (c.eax != 0x515C11Cu) goto loc_0052AD91;  // 0052A519 jnz 0x0052AD91
                                    Push(c, c.ecx);  // 0052A51F push ecx
                                    c.eax = c.esp;  // 0052A520 mov eax, esp
                                    Push(c, 0x14F560u);  // 0052A522 push 0x14F560
                                    goto loc_0052ADC7;  // 0052A527 jmp 0x0052ADC7
                                }
                                Push(c, c.ecx);  // 0052A52C push ecx
                                c.ecx = R32(c.esp + 0xCu);  // 0052A52D mov ecx, [esp+0x0C]
                                c.eax = c.esp;  // 0052A531 mov eax, esp
                                Push(c, 0x4FBE60u);  // 0052A533 push 0x4FBE60
                                Push(c, 0x0u);  // 0052A538 push 0x00
                                Push(c, 0x0u);  // 0052A53A push 0x00
                                Push(c, 0x0u);  // 0052A53C push 0x00
                                Push(c, 0x0u);  // 0052A53E push 0x00
                                W32(c.eax, c.ecx);  // 0052A540 mov [eax], ecx
                                CallAt(c, 0x0011A910, 0x0052A547);  // 0052A542 call 0x0011A910
                                c.esp = c.esp + 0x18u;  // 0052A547 add esp, 0x18
                                SetLow8(c.eax, 0x1u);  // 0052A54A mov al, 0x01
                                return Ret(c);  // 0052A54C ret
                            }
                            if (c.eax != 0xBC95135u) {  // 0052A552 jz 0x0052A594
                                if (c.eax != 0xDB0F76Au) {  // 0052A559 jz 0x0052A573
                                    if (c.eax != 0x11AC2B9Fu) goto loc_0052AD91;  // 0052A560 jnz 0x0052AD91
                                    Push(c, c.ecx);  // 0052A566 push ecx
                                    c.eax = c.esp;  // 0052A567 mov eax, esp
                                    Push(c, 0x5094C0u);  // 0052A569 push 0x5094C0
                                    goto loc_0052ADC7;  // 0052A56E jmp 0x0052ADC7
                                }
                                Push(c, c.ecx);  // 0052A573 push ecx
                                c.ecx = R32(c.esp + 0xCu);  // 0052A574 mov ecx, [esp+0x0C]
                                c.eax = c.esp;  // 0052A578 mov eax, esp
                                Push(c, 0x508890u);  // 0052A57A push 0x508890
                                Push(c, 0x0u);  // 0052A57F push 0x00
                                Push(c, 0x0u);  // 0052A581 push 0x00
                                Push(c, 0x0u);  // 0052A583 push 0x00
                                Push(c, 0x0u);  // 0052A585 push 0x00
                                W32(c.eax, c.ecx);  // 0052A587 mov [eax], ecx
                                CallAt(c, 0x0011A910, 0x0052A58E);  // 0052A589 call 0x0011A910
                                c.esp = c.esp + 0x18u;  // 0052A58E add esp, 0x18
                                SetLow8(c.eax, 0x1u);  // 0052A591 mov al, 0x01
                                return Ret(c);  // 0052A593 ret
                            }
                            c.eax = c.esp + 0xCu;  // 0052A594 lea eax, [esp+0x0C]
                            Push(c, c.eax);  // 0052A598 push eax
                            c.ecx = c.esp + 0x8u;  // 0052A599 lea ecx, [esp+0x08]
                            Push(c, c.ecx);  // 0052A59D push ecx
                            Push(c, c.ecx);  // 0052A59E push ecx
                            c.eax = c.esp;  // 0052A59F mov eax, esp
                            Push(c, 0x19B540u);  // 0052A5A1 push 0x19B540
                            goto loc_0052AAD4;  // 0052A5A6 jmp 0x0052AAD4
                        }
                        Push(c, c.ecx);  // 0052A5AB push ecx
                        c.ecx = R32(c.esp + 0xCu);  // 0052A5AC mov ecx, [esp+0x0C]
                        c.eax = c.esp;  // 0052A5B0 mov eax, esp
                        Push(c, 0x4F0F90u);  // 0052A5B2 push 0x4F0F90
                        Push(c, 0x0u);  // 0052A5B7 push 0x00
                        Push(c, 0x0u);  // 0052A5B9 push 0x00
                        Push(c, 0x0u);  // 0052A5BB push 0x00
                        Push(c, 0x0u);  // 0052A5BD push 0x00
                        W32(c.eax, c.ecx);  // 0052A5BF mov [eax], ecx
                        CallAt(c, 0x0011A910, 0x0052A5C6);  // 0052A5C1 call 0x0011A910
                        c.esp = c.esp + 0x18u;  // 0052A5C6 add esp, 0x18
                        SetLow8(c.eax, 0x1u);  // 0052A5C9 mov al, 0x01
                        return Ret(c);  // 0052A5CB ret
                    }
                    if (c.eax <= 0x37332270u) {  // 0052A5D1 jnbe 0x0052A680
                        if (c.eax != 0x37332270u) {  // 0052A5D7 jz 0x0052A673
                            if (c.eax <= 0x35E4117Du) {  // 0052A5E2 jnbe 0x0052A633
                                if (c.eax != 0x35E4117Du) {  // 0052A5E4 jz 0x0052A626
                                    if (c.eax != 0x1B808828u) {  // 0052A5EB jz 0x0052A605
                                        if (c.eax != 0x2A8F31C6u) goto loc_0052AD91;  // 0052A5F2 jnz 0x0052AD91
                                        Push(c, c.ecx);  // 0052A5F8 push ecx
                                        c.eax = c.esp;  // 0052A5F9 mov eax, esp
                                        Push(c, 0x527290u);  // 0052A5FB push 0x527290
                                        goto loc_0052ADC7;  // 0052A600 jmp 0x0052ADC7
                                    }
                                    Push(c, c.ecx);  // 0052A605 push ecx
                                    c.ecx = R32(c.esp + 0xCu);  // 0052A606 mov ecx, [esp+0x0C]
                                    c.eax = c.esp;  // 0052A60A mov eax, esp
                                    Push(c, 0x50A2E0u);  // 0052A60C push 0x50A2E0
                                    Push(c, 0x0u);  // 0052A611 push 0x00
                                    Push(c, 0x0u);  // 0052A613 push 0x00
                                    Push(c, 0x0u);  // 0052A615 push 0x00
                                    Push(c, 0x0u);  // 0052A617 push 0x00
                                    W32(c.eax, c.ecx);  // 0052A619 mov [eax], ecx
                                    CallAt(c, 0x0011A910, 0x0052A620);  // 0052A61B call 0x0011A910
                                    c.esp = c.esp + 0x18u;  // 0052A620 add esp, 0x18
                                    SetLow8(c.eax, 0x1u);  // 0052A623 mov al, 0x01
                                    return Ret(c);  // 0052A625 ret
                                }
                                Push(c, c.ecx);  // 0052A626 push ecx
                                c.eax = c.esp;  // 0052A627 mov eax, esp
                                Push(c, 0x50BEF0u);  // 0052A629 push 0x50BEF0
                                goto loc_0052ADC7;  // 0052A62E jmp 0x0052ADC7
                            }
                            if (c.eax != 0x3628E4EBu) goto loc_0052AD91;  // 0052A638 jnz 0x0052AD91
                            c.eax = uint32_t(sse_cvtt(F(c.esp + 0x14u)));  // 0052A63E cvttss2si eax, [esp+0x14]
                            c.ecx = c.esp + 0x4u;  // 0052A644 lea ecx, [esp+0x04]
                            Push(c, c.ecx);  // 0052A648 push ecx
                            c.edx = c.esp + 0x10u;  // 0052A649 lea edx, [esp+0x10]
                            Push(c, c.edx);  // 0052A64D push edx
                            Push(c, c.ecx);  // 0052A64E push ecx
                            c.ecx = R32(c.esp + 0x14u);  // 0052A64F mov ecx, [esp+0x14]
                            W32(c.esp + 0x10u, c.eax);  // 0052A653 mov [esp+0x10], eax
                            c.eax = c.esp;  // 0052A657 mov eax, esp
                            Push(c, 0x123C00u);  // 0052A659 push 0x123C00
                            Push(c, 0x0u);  // 0052A65E push 0x00
                            Push(c, 0x0u);  // 0052A660 push 0x00
                            Push(c, 0x0u);  // 0052A662 push 0x00
                            Push(c, 0x0u);  // 0052A664 push 0x00
                            W32(c.eax, c.ecx);  // 0052A666 mov [eax], ecx
                            CallAt(c, 0x0045AD90, 0x0052A66D);  // 0052A668 call 0x0045AD90
                            c.esp = c.esp + 0x20u;  // 0052A66D add esp, 0x20
                            SetLow8(c.eax, 0x1u);  // 0052A670 mov al, 0x01
                            return Ret(c);  // 0052A672 ret
                        }
                        Push(c, c.ecx);  // 0052A673 push ecx
                        c.eax = c.esp;  // 0052A674 mov eax, esp
                        Push(c, 0x128FF0u);  // 0052A676 push 0x128FF0
                        goto loc_0052ADC7;  // 0052A67B jmp 0x0052ADC7
                    }
                    if (c.eax != 0x3A161EE4u) {  // 0052A685 jz 0x0052A6CC
                        if (c.eax != 0x3A523A33u) {  // 0052A68C jz 0x0052A6BA
                            if (c.eax != 0x45B2F720u) goto loc_0052AD91;  // 0052A693 jnz 0x0052AD91
                            Push(c, c.ecx);  // 0052A699 push ecx
                            c.ecx = R32(c.esp + 0xCu);  // 0052A69A mov ecx, [esp+0x0C]
                            c.eax = c.esp;  // 0052A69E mov eax, esp
                            Push(c, 0x526000u);  // 0052A6A0 push 0x526000
                            Push(c, 0x0u);  // 0052A6A5 push 0x00
                            Push(c, 0x0u);  // 0052A6A7 push 0x00
                            Push(c, 0x0u);  // 0052A6A9 push 0x00
                            Push(c, 0x0u);  // 0052A6AB push 0x00
                            W32(c.eax, c.ecx);  // 0052A6AD mov [eax], ecx
                            CallAt(c, 0x0011A910, 0x0052A6B4);  // 0052A6AF call 0x0011A910
                            c.esp = c.esp + 0x18u;  // 0052A6B4 add esp, 0x18
                            SetLow8(c.eax, 0x1u);  // 0052A6B7 mov al, 0x01
                            return Ret(c);  // 0052A6B9 ret
                        }
                        c.edx = c.esp + 0xCu;  // 0052A6BA lea edx, [esp+0x0C]
                        Push(c, c.edx);  // 0052A6BE push edx
                        Push(c, c.ecx);  // 0052A6BF push ecx
                        c.eax = c.esp;  // 0052A6C0 mov eax, esp
                        Push(c, 0x19B440u);  // 0052A6C2 push 0x19B440
                        goto loc_0052AC38;  // 0052A6C7 jmp 0x0052AC38
                    }
                    Push(c, c.ecx);  // 0052A6CC push ecx
                    c.eax = c.esp;  // 0052A6CD mov eax, esp
                    Push(c, 0x52A440u);  // 0052A6CF push 0x52A440
                    goto loc_0052ADC7;  // 0052A6D4 jmp 0x0052ADC7
                }
                Push(c, c.ecx);  // 0052A6D9 push ecx
                c.ecx = R32(c.esp + 0xCu);  // 0052A6DA mov ecx, [esp+0x0C]
                c.eax = c.esp;  // 0052A6DE mov eax, esp
                Push(c, 0x5159D0u);  // 0052A6E0 push 0x5159D0
                Push(c, 0x0u);  // 0052A6E5 push 0x00
                Push(c, 0x0u);  // 0052A6E7 push 0x00
                Push(c, 0x0u);  // 0052A6E9 push 0x00
                Push(c, 0x0u);  // 0052A6EB push 0x00
                W32(c.eax, c.ecx);  // 0052A6ED mov [eax], ecx
                CallAt(c, 0x0011A910, 0x0052A6F4);  // 0052A6EF call 0x0011A910
                c.esp = c.esp + 0x18u;  // 0052A6F4 add esp, 0x18
                SetLow8(c.eax, 0x1u);  // 0052A6F7 mov al, 0x01
                return Ret(c);  // 0052A6F9 ret
            }
            if (c.eax <= 0x63DE9FA6u) {  // 0052A6FF jnbe 0x0052A820
                if (c.eax != 0x63DE9FA6u) {  // 0052A705 jz 0x0052A813
                    if (c.eax <= 0x571635D7u) {  // 0052A710 jnbe 0x0052A7AB
                        if (c.eax != 0x571635D7u) {  // 0052A716 jz 0x0052A79E
                            if (c.eax <= 0x55F68C0Fu) {  // 0052A721 jnbe 0x0052A772
                                if (c.eax != 0x55F68C0Fu) {  // 0052A723 jz 0x0052A765
                                    if (c.eax != 0x4D100B0Fu) {  // 0052A72A jz 0x0052A744
                                        if (c.eax != 0x526D4537u) goto loc_0052AD91;  // 0052A731 jnz 0x0052AD91
                                        Push(c, c.ecx);  // 0052A737 push ecx
                                        c.eax = c.esp;  // 0052A738 mov eax, esp
                                        Push(c, 0x18C190u);  // 0052A73A push 0x18C190
                                        goto loc_0052ADC7;  // 0052A73F jmp 0x0052ADC7
                                    }
                                    Push(c, c.ecx);  // 0052A744 push ecx
                                    c.ecx = R32(c.esp + 0xCu);  // 0052A745 mov ecx, [esp+0x0C]
                                    c.eax = c.esp;  // 0052A749 mov eax, esp
                                    Push(c, 0x130B50u);  // 0052A74B push 0x130B50
                                    Push(c, 0x0u);  // 0052A750 push 0x00
                                    Push(c, 0x0u);  // 0052A752 push 0x00
                                    Push(c, 0x0u);  // 0052A754 push 0x00
                                    Push(c, 0x0u);  // 0052A756 push 0x00
                                    W32(c.eax, c.ecx);  // 0052A758 mov [eax], ecx
                                    CallAt(c, 0x0011A910, 0x0052A75F);  // 0052A75A call 0x0011A910
                                    c.esp = c.esp + 0x18u;  // 0052A75F add esp, 0x18
                                    SetLow8(c.eax, 0x1u);  // 0052A762 mov al, 0x01
                                    return Ret(c);  // 0052A764 ret
                                }
                                Push(c, c.ecx);  // 0052A765 push ecx
                                c.eax = c.esp;  // 0052A766 mov eax, esp
                                Push(c, 0x4F25B0u);  // 0052A768 push 0x4F25B0
                                goto loc_0052ADC7;  // 0052A76D jmp 0x0052ADC7
                            }
                            if (c.eax != 0x55F71963u) goto loc_0052AD91;  // 0052A777 jnz 0x0052AD91
                            Push(c, c.ecx);  // 0052A77D push ecx
                            c.ecx = R32(c.esp + 0xCu);  // 0052A77E mov ecx, [esp+0x0C]
                            c.eax = c.esp;  // 0052A782 mov eax, esp
                            Push(c, 0x4FEB60u);  // 0052A784 push 0x4FEB60
                            Push(c, 0x0u);  // 0052A789 push 0x00
                            Push(c, 0x0u);  // 0052A78B push 0x00
                            Push(c, 0x0u);  // 0052A78D push 0x00
                            Push(c, 0x0u);  // 0052A78F push 0x00
                            W32(c.eax, c.ecx);  // 0052A791 mov [eax], ecx
                            CallAt(c, 0x0011A910, 0x0052A798);  // 0052A793 call 0x0011A910
                            c.esp = c.esp + 0x18u;  // 0052A798 add esp, 0x18
                            SetLow8(c.eax, 0x1u);  // 0052A79B mov al, 0x01
                            return Ret(c);  // 0052A79D ret
                        }
                        Push(c, c.ecx);  // 0052A79E push ecx
                        c.eax = c.esp;  // 0052A79F mov eax, esp
                        Push(c, 0x516070u);  // 0052A7A1 push 0x516070
                        goto loc_0052ADC7;  // 0052A7A6 jmp 0x0052ADC7
                    }
                    if (c.eax != 0x5C294075u) {  // 0052A7B0 jz 0x0052A7F2
                        if (c.eax != 0x5FBEA9F2u) {  // 0052A7B7 jz 0x0052A7E5
                            if (c.eax != 0x63B1DC5Cu) goto loc_0052AD91;  // 0052A7BE jnz 0x0052AD91
                            Push(c, c.ecx);  // 0052A7C4 push ecx
                            c.ecx = R32(c.esp + 0xCu);  // 0052A7C5 mov ecx, [esp+0x0C]
                            c.eax = c.esp;  // 0052A7C9 mov eax, esp
                            Push(c, 0x515930u);  // 0052A7CB push 0x515930
                            Push(c, 0x0u);  // 0052A7D0 push 0x00
                            Push(c, 0x0u);  // 0052A7D2 push 0x00
                            Push(c, 0x0u);  // 0052A7D4 push 0x00
                            Push(c, 0x0u);  // 0052A7D6 push 0x00
                            W32(c.eax, c.ecx);  // 0052A7D8 mov [eax], ecx
                            CallAt(c, 0x0011A910, 0x0052A7DF);  // 0052A7DA call 0x0011A910
                            c.esp = c.esp + 0x18u;  // 0052A7DF add esp, 0x18
                            SetLow8(c.eax, 0x1u);  // 0052A7E2 mov al, 0x01
                            return Ret(c);  // 0052A7E4 ret
                        }
                        Push(c, c.ecx);  // 0052A7E5 push ecx
                        c.eax = c.esp;  // 0052A7E6 mov eax, esp
                        Push(c, 0x501750u);  // 0052A7E8 push 0x501750
                        goto loc_0052ADC7;  // 0052A7ED jmp 0x0052ADC7
                    }
                    Push(c, c.ecx);  // 0052A7F2 push ecx
                    c.ecx = R32(c.esp + 0xCu);  // 0052A7F3 mov ecx, [esp+0x0C]
                    c.eax = c.esp;  // 0052A7F7 mov eax, esp
                    Push(c, 0x4F1F00u);  // 0052A7F9 push 0x4F1F00
                    Push(c, 0x0u);  // 0052A7FE push 0x00
                    Push(c, 0x0u);  // 0052A800 push 0x00
                    Push(c, 0x0u);  // 0052A802 push 0x00
                    Push(c, 0x0u);  // 0052A804 push 0x00
                    W32(c.eax, c.ecx);  // 0052A806 mov [eax], ecx
                    CallAt(c, 0x0011A910, 0x0052A80D);  // 0052A808 call 0x0011A910
                    c.esp = c.esp + 0x18u;  // 0052A80D add esp, 0x18
                    SetLow8(c.eax, 0x1u);  // 0052A810 mov al, 0x01
                    return Ret(c);  // 0052A812 ret
                }
                Push(c, c.ecx);  // 0052A813 push ecx
                c.eax = c.esp;  // 0052A814 mov eax, esp
                Push(c, 0x508800u);  // 0052A816 push 0x508800
                goto loc_0052ADC7;  // 0052A81B jmp 0x0052ADC7
            }
            if (c.eax <= 0x72C61B40u) {  // 0052A825 jnbe 0x0052A8D4
                if (c.eax != 0x72C61B40u) {  // 0052A82B jz 0x0052A8B3
                    if (c.eax <= 0x6BE9E4FDu) {  // 0052A836 jnbe 0x0052A89B
                        if (c.eax != 0x6BE9E4FDu) {  // 0052A838 jz 0x0052A87A
                            if (c.eax != 0x64193B71u) {  // 0052A83F jz 0x0052A86D
                                if (c.eax != 0x65315BDEu) goto loc_0052AD91;  // 0052A846 jnz 0x0052AD91
                                Push(c, c.ecx);  // 0052A84C push ecx
                                c.ecx = R32(c.esp + 0xCu);  // 0052A84D mov ecx, [esp+0x0C]
                                c.eax = c.esp;  // 0052A851 mov eax, esp
                                Push(c, 0x527D60u);  // 0052A853 push 0x527D60
                                Push(c, 0x0u);  // 0052A858 push 0x00
                                Push(c, 0x0u);  // 0052A85A push 0x00
                                Push(c, 0x0u);  // 0052A85C push 0x00
                                Push(c, 0x0u);  // 0052A85E push 0x00
                                W32(c.eax, c.ecx);  // 0052A860 mov [eax], ecx
                                CallAt(c, 0x0011A910, 0x0052A867);  // 0052A862 call 0x0011A910
                                c.esp = c.esp + 0x18u;  // 0052A867 add esp, 0x18
                                SetLow8(c.eax, 0x1u);  // 0052A86A mov al, 0x01
                                return Ret(c);  // 0052A86C ret
                            }
                            Push(c, c.ecx);  // 0052A86D push ecx
                            c.eax = c.esp;  // 0052A86E mov eax, esp
                            Push(c, 0x516A20u);  // 0052A870 push 0x516A20
                            goto loc_0052ADC7;  // 0052A875 jmp 0x0052ADC7
                        }
                        Push(c, c.ecx);  // 0052A87A push ecx
                        c.ecx = R32(c.esp + 0xCu);  // 0052A87B mov ecx, [esp+0x0C]
                        c.eax = c.esp;  // 0052A87F mov eax, esp
                        Push(c, 0x509EB0u);  // 0052A881 push 0x509EB0
                        Push(c, 0x0u);  // 0052A886 push 0x00
                        Push(c, 0x0u);  // 0052A888 push 0x00
                        Push(c, 0x0u);  // 0052A88A push 0x00
                        Push(c, 0x0u);  // 0052A88C push 0x00
                        W32(c.eax, c.ecx);  // 0052A88E mov [eax], ecx
                        CallAt(c, 0x0011A910, 0x0052A895);  // 0052A890 call 0x0011A910
                        c.esp = c.esp + 0x18u;  // 0052A895 add esp, 0x18
                        SetLow8(c.eax, 0x1u);  // 0052A898 mov al, 0x01
                        return Ret(c);  // 0052A89A ret
                    }
                    if (c.eax != 0x6E3830C1u) goto loc_0052AD91;  // 0052A8A0 jnz 0x0052AD91
                    Push(c, c.ecx);  // 0052A8A6 push ecx
                    c.eax = c.esp;  // 0052A8A7 mov eax, esp
                    Push(c, 0x154990u);  // 0052A8A9 push 0x154990
                    goto loc_0052ADC7;  // 0052A8AE jmp 0x0052ADC7
                }
                Push(c, c.ecx);  // 0052A8B3 push ecx
                c.ecx = R32(c.esp + 0xCu);  // 0052A8B4 mov ecx, [esp+0x0C]
                c.eax = c.esp;  // 0052A8B8 mov eax, esp
                Push(c, 0x502860u);  // 0052A8BA push 0x502860
                Push(c, 0x0u);  // 0052A8BF push 0x00
                Push(c, 0x0u);  // 0052A8C1 push 0x00
                Push(c, 0x0u);  // 0052A8C3 push 0x00
                Push(c, 0x0u);  // 0052A8C5 push 0x00
                W32(c.eax, c.ecx);  // 0052A8C7 mov [eax], ecx
                CallAt(c, 0x0011A910, 0x0052A8CE);  // 0052A8C9 call 0x0011A910
                c.esp = c.esp + 0x18u;  // 0052A8CE add esp, 0x18
                SetLow8(c.eax, 0x1u);  // 0052A8D1 mov al, 0x01
                return Ret(c);  // 0052A8D3 ret
            }
            if (c.eax != 0x73910938u) {  // 0052A8D9 jz 0x0052A91B
                if (c.eax != 0x73C648BFu) {  // 0052A8E0 jz 0x0052A8FA
                    if (c.eax != 0x75B21E35u) goto loc_0052AD91;  // 0052A8E7 jnz 0x0052AD91
                    Push(c, c.ecx);  // 0052A8ED push ecx
                    c.eax = c.esp;  // 0052A8EE mov eax, esp
                    Push(c, 0x137D60u);  // 0052A8F0 push 0x137D60
                    goto loc_0052ADC7;  // 0052A8F5 jmp 0x0052ADC7
                }
                Push(c, c.ecx);  // 0052A8FA push ecx
                c.ecx = R32(c.esp + 0xCu);  // 0052A8FB mov ecx, [esp+0x0C]
                c.eax = c.esp;  // 0052A8FF mov eax, esp
                Push(c, 0x50C3F0u);  // 0052A901 push 0x50C3F0
                Push(c, 0x0u);  // 0052A906 push 0x00
                Push(c, 0x0u);  // 0052A908 push 0x00
                Push(c, 0x0u);  // 0052A90A push 0x00
                Push(c, 0x0u);  // 0052A90C push 0x00
                W32(c.eax, c.ecx);  // 0052A90E mov [eax], ecx
                CallAt(c, 0x0011A910, 0x0052A915);  // 0052A910 call 0x0011A910
                c.esp = c.esp + 0x18u;  // 0052A915 add esp, 0x18
                SetLow8(c.eax, 0x1u);  // 0052A918 mov al, 0x01
                return Ret(c);  // 0052A91A ret
            }
            Push(c, c.ecx);  // 0052A91B push ecx
            c.eax = c.esp;  // 0052A91C mov eax, esp
            Push(c, 0x50E700u);  // 0052A91E push 0x50E700
            goto loc_0052ADC7;  // 0052A923 jmp 0x0052ADC7
        }
        c.eax = c.esp + 0xCu;  // 0052A928 lea eax, [esp+0x0C]
        Push(c, c.eax);  // 0052A92C push eax
        Push(c, c.ecx);  // 0052A92D push ecx
        c.eax = c.esp;  // 0052A92E mov eax, esp
        Push(c, 0x19B760u);  // 0052A930 push 0x19B760
        goto loc_0052AC38;  // 0052A935 jmp 0x0052AC38
    }
    if (c.eax > 0xB6FE9B2Au) goto loc_0052ABA8;  // 0052A93F jnbe 0x0052ABA8
    if (c.eax == 0xB6FE9B2Au) goto loc_0052AB87;  // 0052A945 jz 0x0052AB87
    if (c.eax <= 0x97633841u) {  // 0052A950 jnbe 0x0052AA71
        if (c.eax != 0x97633841u) {  // 0052A956 jz 0x0052AA64
            if (c.eax <= 0x9001CAACu) {  // 0052A961 jnbe 0x0052A9FC
                if (c.eax != 0x9001CAACu) {  // 0052A967 jz 0x0052A9EF
                    if (c.eax <= 0x80753D0Eu) {  // 0052A972 jnbe 0x0052A9C3
                        if (c.eax != 0x80753D0Eu) {  // 0052A974 jz 0x0052A9B6
                            if (c.eax != 0x7BDB8BFDu) {  // 0052A97B jz 0x0052A995
                                if (c.eax != 0x7F4B17BFu) goto loc_0052AD91;  // 0052A982 jnz 0x0052AD91
                                Push(c, c.ecx);  // 0052A988 push ecx
                                c.eax = c.esp;  // 0052A989 mov eax, esp
                                Push(c, 0x501420u);  // 0052A98B push 0x501420
                                goto loc_0052ADC7;  // 0052A990 jmp 0x0052ADC7
                            }
                            Push(c, c.ecx);  // 0052A995 push ecx
                            c.ecx = R32(c.esp + 0xCu);  // 0052A996 mov ecx, [esp+0x0C]
                            c.eax = c.esp;  // 0052A99A mov eax, esp
                            Push(c, 0x138BA0u);  // 0052A99C push 0x138BA0
                            Push(c, 0x0u);  // 0052A9A1 push 0x00
                            Push(c, 0x0u);  // 0052A9A3 push 0x00
                            Push(c, 0x0u);  // 0052A9A5 push 0x00
                            Push(c, 0x0u);  // 0052A9A7 push 0x00
                            W32(c.eax, c.ecx);  // 0052A9A9 mov [eax], ecx
                            CallAt(c, 0x0011A910, 0x0052A9B0);  // 0052A9AB call 0x0011A910
                            c.esp = c.esp + 0x18u;  // 0052A9B0 add esp, 0x18
                            SetLow8(c.eax, 0x1u);  // 0052A9B3 mov al, 0x01
                            return Ret(c);  // 0052A9B5 ret
                        }
                        Push(c, c.ecx);  // 0052A9B6 push ecx
                        c.eax = c.esp;  // 0052A9B7 mov eax, esp
                        Push(c, 0x50A280u);  // 0052A9B9 push 0x50A280
                        goto loc_0052ADC7;  // 0052A9BE jmp 0x0052ADC7
                    }
                    if (c.eax != 0x82A4A831u) goto loc_0052AD91;  // 0052A9C8 jnz 0x0052AD91
                    Push(c, c.ecx);  // 0052A9CE push ecx
                    c.ecx = R32(c.esp + 0xCu);  // 0052A9CF mov ecx, [esp+0x0C]
                    c.eax = c.esp;  // 0052A9D3 mov eax, esp
                    Push(c, 0x1BE170u);  // 0052A9D5 push 0x1BE170
                    Push(c, 0x0u);  // 0052A9DA push 0x00
                    Push(c, 0x0u);  // 0052A9DC push 0x00
                    Push(c, 0x0u);  // 0052A9DE push 0x00
                    Push(c, 0x0u);  // 0052A9E0 push 0x00
                    W32(c.eax, c.ecx);  // 0052A9E2 mov [eax], ecx
                    CallAt(c, 0x0011A910, 0x0052A9E9);  // 0052A9E4 call 0x0011A910
                    c.esp = c.esp + 0x18u;  // 0052A9E9 add esp, 0x18
                    SetLow8(c.eax, 0x1u);  // 0052A9EC mov al, 0x01
                    return Ret(c);  // 0052A9EE ret
                }
                Push(c, c.ecx);  // 0052A9EF push ecx
                c.eax = c.esp;  // 0052A9F0 mov eax, esp
                Push(c, 0x514300u);  // 0052A9F2 push 0x514300
                goto loc_0052ADC7;  // 0052A9F7 jmp 0x0052ADC7
            }
            if (c.eax != 0x9001FAACu) {  // 0052AA01 jz 0x0052AA43
                if (c.eax != 0x922B77ADu) {  // 0052AA08 jz 0x0052AA36
                    if (c.eax != 0x9537FF97u) goto loc_0052AD91;  // 0052AA0F jnz 0x0052AD91
                    Push(c, c.ecx);  // 0052AA15 push ecx
                    c.ecx = R32(c.esp + 0xCu);  // 0052AA16 mov ecx, [esp+0x0C]
                    c.eax = c.esp;  // 0052AA1A mov eax, esp
                    Push(c, 0x120E40u);  // 0052AA1C push 0x120E40
                    Push(c, 0x0u);  // 0052AA21 push 0x00
                    Push(c, 0x0u);  // 0052AA23 push 0x00
                    Push(c, 0x0u);  // 0052AA25 push 0x00
                    Push(c, 0x0u);  // 0052AA27 push 0x00
                    W32(c.eax, c.ecx);  // 0052AA29 mov [eax], ecx
                    CallAt(c, 0x0011A910, 0x0052AA30);  // 0052AA2B call 0x0011A910
                    c.esp = c.esp + 0x18u;  // 0052AA30 add esp, 0x18
                    SetLow8(c.eax, 0x1u);  // 0052AA33 mov al, 0x01
                    return Ret(c);  // 0052AA35 ret
                }
                Push(c, c.ecx);  // 0052AA36 push ecx
                c.eax = c.esp;  // 0052AA37 mov eax, esp
                Push(c, 0x4FC080u);  // 0052AA39 push 0x4FC080
                goto loc_0052ADC7;  // 0052AA3E jmp 0x0052ADC7
            }
            Push(c, c.ecx);  // 0052AA43 push ecx
            c.ecx = R32(c.esp + 0xCu);  // 0052AA44 mov ecx, [esp+0x0C]
            c.eax = c.esp;  // 0052AA48 mov eax, esp
            Push(c, 0x514330u);  // 0052AA4A push 0x514330
            Push(c, 0x0u);  // 0052AA4F push 0x00
            Push(c, 0x0u);  // 0052AA51 push 0x00
            Push(c, 0x0u);  // 0052AA53 push 0x00
            Push(c, 0x0u);  // 0052AA55 push 0x00
            W32(c.eax, c.ecx);  // 0052AA57 mov [eax], ecx
            CallAt(c, 0x0011A910, 0x0052AA5E);  // 0052AA59 call 0x0011A910
            c.esp = c.esp + 0x18u;  // 0052AA5E add esp, 0x18
            SetLow8(c.eax, 0x1u);  // 0052AA61 mov al, 0x01
            return Ret(c);  // 0052AA63 ret
        }
        Push(c, c.ecx);  // 0052AA64 push ecx
        c.eax = c.esp;  // 0052AA65 mov eax, esp
        Push(c, 0x504F90u);  // 0052AA67 push 0x504F90
        goto loc_0052ADC7;  // 0052AA6C jmp 0x0052ADC7
    }
    if (c.eax > 0xA4C9AB89u) goto loc_0052AB42;  // 0052AA76 jnbe 0x0052AB42
    if (c.eax == 0xA4C9AB89u) goto loc_0052AB30;  // 0052AA7C jz 0x0052AB30
    if (c.eax > 0x9BDDE9A6u) goto loc_0052AB18;  // 0052AA87 jnbe 0x0052AB18
    if (c.eax == 0x9BDDE9A6u) goto loc_0052AAF7;  // 0052AA8D jz 0x0052AAF7
    if (c.eax != 0x9AF90F54u) {  // 0052AA94 jz 0x0052AAC2
        if (c.eax != 0x9BD6C63Eu) goto loc_0052AD91;  // 0052AA9B jnz 0x0052AD91
        Push(c, c.ecx);  // 0052AAA1 push ecx
        c.ecx = R32(c.esp + 0xCu);  // 0052AAA2 mov ecx, [esp+0x0C]
        c.eax = c.esp;  // 0052AAA6 mov eax, esp
        Push(c, 0x5060B0u);  // 0052AAA8 push 0x5060B0
        Push(c, 0x0u);  // 0052AAAD push 0x00
        Push(c, 0x0u);  // 0052AAAF push 0x00
        Push(c, 0x0u);  // 0052AAB1 push 0x00
        Push(c, 0x0u);  // 0052AAB3 push 0x00
        W32(c.eax, c.ecx);  // 0052AAB5 mov [eax], ecx
        CallAt(c, 0x0011A910, 0x0052AABC);  // 0052AAB7 call 0x0011A910
        c.esp = c.esp + 0x18u;  // 0052AABC add esp, 0x18
        SetLow8(c.eax, 0x1u);  // 0052AABF mov al, 0x01
        return Ret(c);  // 0052AAC1 ret
    }
    c.eax = c.esp + 0xCu;  // 0052AAC2 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0052AAC6 push eax
    c.ecx = c.esp + 0x8u;  // 0052AAC7 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0052AACB push ecx
    Push(c, c.ecx);  // 0052AACC push ecx
    c.eax = c.esp;  // 0052AACD mov eax, esp
    Push(c, 0x19B390u);  // 0052AACF push 0x19B390
loc_0052AAD4:
    c.edx = uint32_t(sse_cvtt(F(c.esp + 0x24u)));  // 0052AAD4 cvttss2si edx, [esp+0x24]
    Push(c, 0x0u);  // 0052AADA push 0x00
    Push(c, 0x0u);  // 0052AADC push 0x00
    W32(c.esp + 0x1Cu, c.edx);  // 0052AADE mov [esp+0x1C], edx
    c.edx = R32(c.esp + 0x20u);  // 0052AAE2 mov edx, [esp+0x20]
    Push(c, 0x0u);  // 0052AAE6 push 0x00
    Push(c, 0x0u);  // 0052AAE8 push 0x00
    W32(c.eax, c.edx);  // 0052AAEA mov [eax], edx
    CallAt(c, 0x0045BBB0, 0x0052AAF1);  // 0052AAEC call 0x0045BBB0
    c.esp = c.esp + 0x20u;  // 0052AAF1 add esp, 0x20
    SetLow8(c.eax, 0x1u);  // 0052AAF4 mov al, 0x01
    return Ret(c);  // 0052AAF6 ret
loc_0052AAF7:
    Push(c, c.ecx);  // 0052AAF7 push ecx
    c.ecx = R32(c.esp + 0xCu);  // 0052AAF8 mov ecx, [esp+0x0C]
    c.eax = c.esp;  // 0052AAFC mov eax, esp
    Push(c, 0x508860u);  // 0052AAFE push 0x508860
    Push(c, 0x0u);  // 0052AB03 push 0x00
    Push(c, 0x0u);  // 0052AB05 push 0x00
    Push(c, 0x0u);  // 0052AB07 push 0x00
    Push(c, 0x0u);  // 0052AB09 push 0x00
    W32(c.eax, c.ecx);  // 0052AB0B mov [eax], ecx
    CallAt(c, 0x0011A910, 0x0052AB12);  // 0052AB0D call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0052AB12 add esp, 0x18
    SetLow8(c.eax, 0x1u);  // 0052AB15 mov al, 0x01
    return Ret(c);  // 0052AB17 ret
loc_0052AB18:
    if (c.eax != 0x9EECE3FEu) goto loc_0052AD91;  // 0052AB1D jnz 0x0052AD91
    Push(c, c.ecx);  // 0052AB23 push ecx
    c.eax = c.esp;  // 0052AB24 mov eax, esp
    Push(c, 0x14F000u);  // 0052AB26 push 0x14F000
    goto loc_0052ADC7;  // 0052AB2B jmp 0x0052ADC7
loc_0052AB30:
    c.eax = c.esp + 0xCu;  // 0052AB30 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0052AB34 push eax
    Push(c, c.ecx);  // 0052AB35 push ecx
    c.eax = c.esp;  // 0052AB36 mov eax, esp
    Push(c, 0x509B50u);  // 0052AB38 push 0x509B50
    goto loc_0052AC38;  // 0052AB3D jmp 0x0052AC38
loc_0052AB42:
    if (c.eax != 0xACB429FDu) {  // 0052AB47 jz 0x0052AB7A
        if (c.eax != 0xADBE0D94u) {  // 0052AB4E jz 0x0052AB68
            if (c.eax != 0xAE593857u) goto loc_0052AD91;  // 0052AB55 jnz 0x0052AD91
            Push(c, c.ecx);  // 0052AB5B push ecx
            c.eax = c.esp;  // 0052AB5C mov eax, esp
            Push(c, 0x4F6880u);  // 0052AB5E push 0x4F6880
            goto loc_0052ADC7;  // 0052AB63 jmp 0x0052ADC7
        }
        c.eax = c.esp + 0xCu;  // 0052AB68 lea eax, [esp+0x0C]
        Push(c, c.eax);  // 0052AB6C push eax
        Push(c, c.ecx);  // 0052AB6D push ecx
        c.eax = c.esp;  // 0052AB6E mov eax, esp
        Push(c, 0x181CF0u);  // 0052AB70 push 0x181CF0
        goto loc_0052AC38;  // 0052AB75 jmp 0x0052AC38
    }
    Push(c, c.ecx);  // 0052AB7A push ecx
    c.eax = c.esp;  // 0052AB7B mov eax, esp
    Push(c, 0x5051A0u);  // 0052AB7D push 0x5051A0
    goto loc_0052ADC7;  // 0052AB82 jmp 0x0052ADC7
loc_0052AB87:
    Push(c, c.ecx);  // 0052AB87 push ecx
    c.ecx = R32(c.esp + 0xCu);  // 0052AB88 mov ecx, [esp+0x0C]
    c.eax = c.esp;  // 0052AB8C mov eax, esp
    Push(c, 0x5087C0u);  // 0052AB8E push 0x5087C0
    Push(c, 0x0u);  // 0052AB93 push 0x00
    Push(c, 0x0u);  // 0052AB95 push 0x00
    Push(c, 0x0u);  // 0052AB97 push 0x00
    Push(c, 0x0u);  // 0052AB99 push 0x00
    W32(c.eax, c.ecx);  // 0052AB9B mov [eax], ecx
    CallAt(c, 0x0011A910, 0x0052ABA2);  // 0052AB9D call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0052ABA2 add esp, 0x18
    SetLow8(c.eax, 0x1u);  // 0052ABA5 mov al, 0x01
    return Ret(c);  // 0052ABA7 ret
loc_0052ABA8:
    if (c.eax > 0xE14F8453u) goto loc_0052ACD3;  // 0052ABAD jnbe 0x0052ACD3
    if (c.eax == 0xE14F8453u) goto loc_0052ACC6;  // 0052ABB3 jz 0x0052ACC6
    if (c.eax > 0xCD6AE544u) goto loc_0052AC5E;  // 0052ABBE jnbe 0x0052AC5E
    if (c.eax == 0xCD6AE544u) goto loc_0052AC51;  // 0052ABC4 jz 0x0052AC51
    if (c.eax <= 0xC2DBBE5Fu) {  // 0052ABCF jnbe 0x0052AC20
        if (c.eax != 0xC2DBBE5Fu) {  // 0052ABD1 jz 0x0052AC13
            if (c.eax != 0xC0A4BC9Fu) {  // 0052ABD8 jz 0x0052ABF2
                if (c.eax != 0xC19A5AD9u) goto loc_0052AD91;  // 0052ABDF jnz 0x0052AD91
                Push(c, c.ecx);  // 0052ABE5 push ecx
                c.eax = c.esp;  // 0052ABE6 mov eax, esp
                Push(c, 0x507F00u);  // 0052ABE8 push 0x507F00
                goto loc_0052ADC7;  // 0052ABED jmp 0x0052ADC7
            }
            Push(c, c.ecx);  // 0052ABF2 push ecx
            c.ecx = R32(c.esp + 0xCu);  // 0052ABF3 mov ecx, [esp+0x0C]
            c.eax = c.esp;  // 0052ABF7 mov eax, esp
            Push(c, 0x5098F0u);  // 0052ABF9 push 0x5098F0
            Push(c, 0x0u);  // 0052ABFE push 0x00
            Push(c, 0x0u);  // 0052AC00 push 0x00
            Push(c, 0x0u);  // 0052AC02 push 0x00
            Push(c, 0x0u);  // 0052AC04 push 0x00
            W32(c.eax, c.ecx);  // 0052AC06 mov [eax], ecx
            CallAt(c, 0x0011A910, 0x0052AC0D);  // 0052AC08 call 0x0011A910
            c.esp = c.esp + 0x18u;  // 0052AC0D add esp, 0x18
            SetLow8(c.eax, 0x1u);  // 0052AC10 mov al, 0x01
            return Ret(c);  // 0052AC12 ret
        }
        Push(c, c.ecx);  // 0052AC13 push ecx
        c.eax = c.esp;  // 0052AC14 mov eax, esp
        Push(c, 0x5258E0u);  // 0052AC16 push 0x5258E0
        goto loc_0052ADC7;  // 0052AC1B jmp 0x0052ADC7
    }
    if (c.eax != 0xC3A3968Au) goto loc_0052AD91;  // 0052AC25 jnz 0x0052AD91
    c.eax = c.esp + 0xCu;  // 0052AC2B lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0052AC2F push eax
    Push(c, c.ecx);  // 0052AC30 push ecx
    c.eax = c.esp;  // 0052AC31 mov eax, esp
    Push(c, 0x18C0B0u);  // 0052AC33 push 0x18C0B0
loc_0052AC38:
    c.ecx = R32(c.esp + 0x14u);  // 0052AC38 mov ecx, [esp+0x14]
    Push(c, 0x0u);  // 0052AC3C push 0x00
    Push(c, 0x0u);  // 0052AC3E push 0x00
    Push(c, 0x0u);  // 0052AC40 push 0x00
    Push(c, 0x0u);  // 0052AC42 push 0x00
    W32(c.eax, c.ecx);  // 0052AC44 mov [eax], ecx
    CallAt(c, 0x0045A6D0, 0x0052AC4B);  // 0052AC46 call 0x0045A6D0
    c.esp = c.esp + 0x1Cu;  // 0052AC4B add esp, 0x1C
    SetLow8(c.eax, 0x1u);  // 0052AC4E mov al, 0x01
    return Ret(c);  // 0052AC50 ret
loc_0052AC51:
    Push(c, c.ecx);  // 0052AC51 push ecx
    c.eax = c.esp;  // 0052AC52 mov eax, esp
    Push(c, 0x508830u);  // 0052AC54 push 0x508830
    goto loc_0052ADC7;  // 0052AC59 jmp 0x0052ADC7
loc_0052AC5E:
    if (c.eax != 0xD0FCFD8Fu) {  // 0052AC63 jz 0x0052ACA5
        if (c.eax != 0xD6CB5679u) {  // 0052AC6A jz 0x0052AC98
            if (c.eax != 0xD9AA3C50u) goto loc_0052AD91;  // 0052AC71 jnz 0x0052AD91
            Push(c, c.ecx);  // 0052AC77 push ecx
            c.ecx = R32(c.esp + 0xCu);  // 0052AC78 mov ecx, [esp+0x0C]
            c.eax = c.esp;  // 0052AC7C mov eax, esp
            Push(c, 0x509890u);  // 0052AC7E push 0x509890
            Push(c, 0x0u);  // 0052AC83 push 0x00
            Push(c, 0x0u);  // 0052AC85 push 0x00
            Push(c, 0x0u);  // 0052AC87 push 0x00
            Push(c, 0x0u);  // 0052AC89 push 0x00
            W32(c.eax, c.ecx);  // 0052AC8B mov [eax], ecx
            CallAt(c, 0x0011A910, 0x0052AC92);  // 0052AC8D call 0x0011A910
            c.esp = c.esp + 0x18u;  // 0052AC92 add esp, 0x18
            SetLow8(c.eax, 0x1u);  // 0052AC95 mov al, 0x01
            return Ret(c);  // 0052AC97 ret
        }
        Push(c, c.ecx);  // 0052AC98 push ecx
        c.eax = c.esp;  // 0052AC99 mov eax, esp
        Push(c, 0x4FBF30u);  // 0052AC9B push 0x4FBF30
        goto loc_0052ADC7;  // 0052ACA0 jmp 0x0052ADC7
    }
    Push(c, c.ecx);  // 0052ACA5 push ecx
    c.ecx = R32(c.esp + 0xCu);  // 0052ACA6 mov ecx, [esp+0x0C]
    c.eax = c.esp;  // 0052ACAA mov eax, esp
    Push(c, 0x4EDD90u);  // 0052ACAC push 0x4EDD90
    Push(c, 0x0u);  // 0052ACB1 push 0x00
    Push(c, 0x0u);  // 0052ACB3 push 0x00
    Push(c, 0x0u);  // 0052ACB5 push 0x00
    Push(c, 0x0u);  // 0052ACB7 push 0x00
    W32(c.eax, c.ecx);  // 0052ACB9 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x0052ACC0);  // 0052ACBB call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0052ACC0 add esp, 0x18
    SetLow8(c.eax, 0x1u);  // 0052ACC3 mov al, 0x01
    return Ret(c);  // 0052ACC5 ret
loc_0052ACC6:
    Push(c, c.ecx);  // 0052ACC6 push ecx
    c.eax = c.esp;  // 0052ACC7 mov eax, esp
    Push(c, 0x4FB550u);  // 0052ACC9 push 0x4FB550
    goto loc_0052ADC7;  // 0052ACCE jmp 0x0052ADC7
loc_0052ACD3:
    if (c.eax <= 0xFD6CF710u) {  // 0052ACD8 jnbe 0x0052AD7C
        if (c.eax != 0xFD6CF710u) {  // 0052ACDE jz 0x0052AD5B
            if (c.eax <= 0xF176F1BAu) {  // 0052ACE5 jnbe 0x0052AD4A
                if (c.eax != 0xF176F1BAu) {  // 0052ACE7 jz 0x0052AD29
                    if (c.eax != 0xE3E280C3u) {  // 0052ACEE jz 0x0052AD1C
                        if (c.eax != 0xEB796EEDu) goto loc_0052AD91;  // 0052ACF5 jnz 0x0052AD91
                        Push(c, c.ecx);  // 0052ACFB push ecx
                        c.ecx = R32(c.esp + 0xCu);  // 0052ACFC mov ecx, [esp+0x0C]
                        c.eax = c.esp;  // 0052AD00 mov eax, esp
                        Push(c, 0x4EE400u);  // 0052AD02 push 0x4EE400
                        Push(c, 0x0u);  // 0052AD07 push 0x00
                        Push(c, 0x0u);  // 0052AD09 push 0x00
                        Push(c, 0x0u);  // 0052AD0B push 0x00
                        Push(c, 0x0u);  // 0052AD0D push 0x00
                        W32(c.eax, c.ecx);  // 0052AD0F mov [eax], ecx
                        CallAt(c, 0x0011A910, 0x0052AD16);  // 0052AD11 call 0x0011A910
                        c.esp = c.esp + 0x18u;  // 0052AD16 add esp, 0x18
                        SetLow8(c.eax, 0x1u);  // 0052AD19 mov al, 0x01
                        return Ret(c);  // 0052AD1B ret
                    }
                    Push(c, c.ecx);  // 0052AD1C push ecx
                    c.eax = c.esp;  // 0052AD1D mov eax, esp
                    Push(c, 0x4EAD30u);  // 0052AD1F push 0x4EAD30
                    goto loc_0052ADC7;  // 0052AD24 jmp 0x0052ADC7
                }
                Push(c, c.ecx);  // 0052AD29 push ecx
                c.ecx = R32(c.esp + 0xCu);  // 0052AD2A mov ecx, [esp+0x0C]
                c.eax = c.esp;  // 0052AD2E mov eax, esp
                Push(c, 0x50A2B0u);  // 0052AD30 push 0x50A2B0
                Push(c, 0x0u);  // 0052AD35 push 0x00
                Push(c, 0x0u);  // 0052AD37 push 0x00
                Push(c, 0x0u);  // 0052AD39 push 0x00
                Push(c, 0x0u);  // 0052AD3B push 0x00
                W32(c.eax, c.ecx);  // 0052AD3D mov [eax], ecx
                CallAt(c, 0x0011A910, 0x0052AD44);  // 0052AD3F call 0x0011A910
                c.esp = c.esp + 0x18u;  // 0052AD44 add esp, 0x18
                SetLow8(c.eax, 0x1u);  // 0052AD47 mov al, 0x01
                return Ret(c);  // 0052AD49 ret
            }
            if (c.eax != 0xFC5CE5E0u) goto loc_0052AD91;  // 0052AD4F jnz 0x0052AD91
            Push(c, c.ecx);  // 0052AD51 push ecx
            c.eax = c.esp;  // 0052AD52 mov eax, esp
            Push(c, 0x4EE2E0u);  // 0052AD54 push 0x4EE2E0
            goto loc_0052ADC7;  // 0052AD59 jmp 0x0052ADC7
        }
        Push(c, c.ecx);  // 0052AD5B push ecx
        c.ecx = R32(c.esp + 0xCu);  // 0052AD5C mov ecx, [esp+0x0C]
        c.eax = c.esp;  // 0052AD60 mov eax, esp
        Push(c, 0x4EE340u);  // 0052AD62 push 0x4EE340
        Push(c, 0x0u);  // 0052AD67 push 0x00
        Push(c, 0x0u);  // 0052AD69 push 0x00
        Push(c, 0x0u);  // 0052AD6B push 0x00
        Push(c, 0x0u);  // 0052AD6D push 0x00
        W32(c.eax, c.ecx);  // 0052AD6F mov [eax], ecx
        CallAt(c, 0x0011A910, 0x0052AD76);  // 0052AD71 call 0x0011A910
        c.esp = c.esp + 0x18u;  // 0052AD76 add esp, 0x18
        SetLow8(c.eax, 0x1u);  // 0052AD79 mov al, 0x01
        return Ret(c);  // 0052AD7B ret
    }
    if (c.eax == 0xFEB3A855u) goto loc_0052ADBF;  // 0052AD81 jz 0x0052ADBF
    if (c.eax == 0xFEF6BA36u) goto loc_0052AD9E;  // 0052AD88 jz 0x0052AD9E
    if (c.eax == 0xFF04651Eu) goto loc_0052AD94;  // 0052AD8F jz 0x0052AD94
loc_0052AD91:
    SetLow8(c.eax, 0u);  // 0052AD91 xor al, al
    return Ret(c);  // 0052AD93 ret
loc_0052AD94:
    Push(c, c.ecx);  // 0052AD94 push ecx
    c.eax = c.esp;  // 0052AD95 mov eax, esp
    Push(c, 0x122CF0u);  // 0052AD97 push 0x122CF0
    goto loc_0052ADC7;  // 0052AD9C jmp 0x0052ADC7
loc_0052AD9E:
    Push(c, c.ecx);  // 0052AD9E push ecx
    c.ecx = R32(c.esp + 0xCu);  // 0052AD9F mov ecx, [esp+0x0C]
    c.eax = c.esp;  // 0052ADA3 mov eax, esp
    Push(c, 0x50E730u);  // 0052ADA5 push 0x50E730
    Push(c, 0x0u);  // 0052ADAA push 0x00
    Push(c, 0x0u);  // 0052ADAC push 0x00
    Push(c, 0x0u);  // 0052ADAE push 0x00
    Push(c, 0x0u);  // 0052ADB0 push 0x00
    W32(c.eax, c.ecx);  // 0052ADB2 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x0052ADB9);  // 0052ADB4 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0052ADB9 add esp, 0x18
    SetLow8(c.eax, 0x1u);  // 0052ADBC mov al, 0x01
    return Ret(c);  // 0052ADBE ret
loc_0052ADBF:
    Push(c, c.ecx);  // 0052ADBF push ecx
    c.eax = c.esp;  // 0052ADC0 mov eax, esp
    Push(c, 0x120B00u);  // 0052ADC2 push 0x120B00
loc_0052ADC7:
    c.edx = R32(c.esp + 0x10u);  // 0052ADC7 mov edx, [esp+0x10]
    Push(c, 0x0u);  // 0052ADCB push 0x00
    Push(c, 0x0u);  // 0052ADCD push 0x00
    Push(c, 0x0u);  // 0052ADCF push 0x00
    Push(c, 0x0u);  // 0052ADD1 push 0x00
    W32(c.eax, c.edx);  // 0052ADD3 mov [eax], edx
    CallAt(c, 0x0011A910, 0x0052ADDA);  // 0052ADD5 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0052ADDA add esp, 0x18
    SetLow8(c.eax, 0x1u);  // 0052ADDD mov al, 0x01
    return Ret(c);  // 0052ADDF ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0050DC40) { decomp::BroLvl_kasserine_pass_P38Rockets(ctx); }
DECOMP_FUNC(0051B7B0) { decomp::BroLvl_kasserine_pass_SetupEvent9Drones(ctx); }
DECOMP_FUNC(0052A470) { decomp::LevelScript_kasserine_pass_CallFunctionByHash(ctx); }
