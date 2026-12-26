// script / PROLOGUE mission section, agent 2 round 50: prologue level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/fpu.h"
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;
// st(i) of the x87 stack
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
// fstp dword [a]: st0 stored as a float and popped
inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}

// BroLvl_prologue_Event5Bombers (00444FC0): calls Scr_GetEntArray ("event5_building"), DynArray_Resize, the script interface's GScr_MoverNotSolid, the script interface's GScr_Spawn ("script_origin"), ScrIface_Jump9E8 ("Bombers_Main"), ScriptKeyTable_Find, BroLvl_prologue_KeyTable_SetArrayCopy, DynArray_Resize4_PROLOGUE, the script interface's GScr_PlayLoopSound, Scr_WaitTill, ScrIface_Jump9E8 ("Bombers_Detail"), ScriptKeyTable_Find, BroLvl_prologue_KeyTable_SetArrayCopy, DynArray_Resize4_PROLOGUE, the script interface's GScr_PlayLoopSound, Scr_WaitTill, ScrIface_Jump9E8 ("Bombers_Bombs"), ScriptKeyTable_Find, BroLvl_prologue_KeyTable_SetArrayCopy, DynArray_Resize4_PROLOGUE, the script interface's GScr_PlayLoopSound, Scr_WaitTill, the script interface's Scr_RandomInt (8 times), the script interface's GScr_Spawn ("script_model"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread (2 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_SetModel ("v_a20"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, ScrField_hce29c482, ScrIface_Jump9E8 ("Bomber_Dive"), ScriptKeyTable_Find, BroLvl_prologue_KeyTable_SetArrayCopy, DynArray_Resize4_PROLOGUE, the script interface's GScr_PlayLoopSound, Scr_Wait, DynArray_Resize, ScrField_hce29c482, DynArray_Resize, Scr_Alloc, Scr_Free, Scr_WaitTill, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's Scr_RandomFloat, Scr_Wait, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Free (2 times); sets to 1 the byte +0xA8 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_prologue_Event5Bombers(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00444FC0 push 0xFFFFFFFF
    Push(c, 0x33CE7Au);  // 00444FC2 push 0x33CE7A
    c.eax = R32(c.fs_base);  // 00444FC7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00444FCD push eax
    W32(c.fs_base, c.esp);  // 00444FCE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x80u;  // 00444FD5 sub esp, 0x80
    Push(c, c.ebx);  // 00444FDB push ebx
    Push(c, c.ebp);  // 00444FDC push ebp
    c.ebp = 0u;  // 00444FDD xor ebp, ebp
    Push(c, c.esi);  // 00444FDF push esi
    Push(c, c.edi);  // 00444FE0 push edi
    W32(c.esp + 0x30u, c.ebp);  // 00444FE1 mov [esp+0x30], ebp
    W32(c.esp + 0x34u, c.ebp);  // 00444FE5 mov [esp+0x34], ebp
    W32(c.esp + 0x38u, c.ebp);  // 00444FE9 mov [esp+0x38], ebp
    Push(c, 0x7F7C38u);  // 00444FED push 0x7F7C38
    c.ecx = c.esp + 0x1Cu;  // 00444FF2 lea ecx, [esp+0x1C]
    W32(c.esp + 0x9Cu, c.ebp);  // 00444FF6 mov [esp+0x9C], ebp
    CallAt(c, 0x0011EB50, 0x00445002);  // 00444FFD call 0x0011EB50
    Push(c, c.ebp);  // 00445002 push ebp
    c.ecx = c.esp + 0x34u;  // 00445003 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 00445007 push ecx
    c.eax = 0xD786B4Cu;  // 00445008 mov eax, 0xD786B4C
    Push(c, c.eax);  // 0044500D push eax
    c.edx = c.esp + 0x24u;  // 0044500E lea edx, [esp+0x24]
    Push(c, c.edx);  // 00445012 push edx
    W8(c.esp + 0xA8u, uint8_t(0x1u));  // 00445013 mov byte ptr [esp+0xA8], 0x01
    CallAt(c, 0x0011F5D0, 0x00445020);  // 0044501B call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00445020 add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 00445023 lea ecx, [esp+0x18]
    W8(c.esp + 0x98u, uint8_t(0x0u));  // 00445027 mov byte ptr [esp+0x98], 0x00
    CallAt(c, 0x0011D640, 0x00445034);  // 0044502F call 0x0011D640
    c.ecx = R32(c.esp + 0x38u);  // 00445034 mov ecx, [esp+0x38]
    c.eax = 0u;  // 00445038 xor eax, eax
    c.esi = 0u;  // 0044503A xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 0044503E setnle al
    if (c.eax == c.ebp) goto loc_00445086;  // 00445043 jz 0x00445086
loc_00445045:
    if (c.esi < c.ecx) {  // 00445047 jnb 0x00445052
        c.eax = R32(c.esp + 0x30u);  // 00445049 mov eax, [esp+0x30]
        c.eax = c.eax + c.esi * 4;  // 0044504D lea eax, [eax+esi*4]
        goto loc_0044506A;  // 00445050 jmp 0x0044506A
    }
    c.eax = c.esi + 0x1u;  // 00445052 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 00445055 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 00445058 push ecx
    Push(c, c.eax);  // 00445059 push eax
    c.ecx = c.esp + 0x38u;  // 0044505A lea ecx, [esp+0x38]
    CallAt(c, 0x00015A90, 0x00445063);  // 0044505E call 0x00015A90
    c.edx = R32(c.esp + 0x30u);  // 00445063 mov edx, [esp+0x30]
    c.eax = c.edx + c.esi * 4;  // 00445067 lea eax, [edx+esi*4]
loc_0044506A:
    c.eax = R32(c.eax);  // 0044506A mov eax, [eax]
    Push(c, c.eax);  // 0044506C push eax
    CallAt(c, R32(0x9227C0u), 0x00445073);  // 0044506D call [0x009227C0]
    c.ecx = R32(c.esp + 0x3Cu);  // 00445073 mov ecx, [esp+0x3C]
    c.esp = c.esp + 0x4u;  // 00445077 add esp, 0x04
    c.esi = c.esi + 1u;  // 0044507A inc esi
    c.eax = 0u;  // 0044507B xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 0044507F setl al
    if (c.eax != c.ebp) goto loc_00445045;  // 00445084 jnz 0x00445045
loc_00445086:
    Push(c, 0x83AB88u);  // 00445086 push 0x83AB88
    c.ecx = c.esp + 0x1Cu;  // 0044508B lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00445094);  // 0044508F call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 00445094 xorps xmm0, xmm0
    Push(c, c.ebp);  // 00445097 push ebp
    c.eax = c.esp + 0x88u;  // 00445098 lea eax, [esp+0x88]
    Push(c, c.eax);  // 0044509F push eax
    c.ecx = c.esp + 0x20u;  // 004450A0 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 004450A4 push ecx
    W8(c.esp + 0xA4u, uint8_t(0x2u));  // 004450A5 mov byte ptr [esp+0xA4], 0x02
    W32(c.esp + 0x90u, c.xmm[0].u[0]);  // 004450AD movss [esp+0x90], xmm0
    W32(c.esp + 0x94u, c.xmm[0].u[0]);  // 004450B6 movss [esp+0x94], xmm0
    W32(c.esp + 0x98u, c.xmm[0].u[0]);  // 004450BF movss [esp+0x98], xmm0
    CallAt(c, R32(0x9222F0u), 0x004450CE);  // 004450C8 call [0x009222F0]
    c.edi = c.eax;  // 004450CE mov edi, eax
    c.esp = c.esp + 0xCu;  // 004450D0 add esp, 0x0C
    c.ecx = c.esp + 0x18u;  // 004450D3 lea ecx, [esp+0x18]
    W32(c.esp + 0x14u, c.edi);  // 004450D7 mov [esp+0x14], edi
    W8(c.esp + 0x98u, uint8_t(0x0u));  // 004450DB mov byte ptr [esp+0x98], 0x00
    CallAt(c, 0x0011D640, 0x004450E8);  // 004450E3 call 0x0011D640
    Push(c, 0x7F7C28u);  // 004450E8 push 0x7F7C28
    c.ecx = c.esp + 0x1Cu;  // 004450ED lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004450F6);  // 004450F1 call 0x0011EB50
    Push(c, c.edi);  // 004450F6 push edi
    W8(c.esp + 0x9Cu, uint8_t(0x3u));  // 004450F7 mov byte ptr [esp+0x9C], 0x03
    CallAt(c, 0x0011DB20, 0x00445104);  // 004450FF call 0x0011DB20
    c.esi = c.eax;  // 00445104 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00445106 add esp, 0x04
    if (c.esi == c.ebp) {  // 0044510B jnz 0x00445112
        c.esi = 0x922E94u;  // 0044510D mov esi, 0x922E94
    }
    Push(c, 0x78250ED9u);  // 00445112 push 0x78250ED9
    c.ecx = c.esi;  // 00445117 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0044511E);  // 00445119 call 0x0011DB70
    if (c.eax != c.ebp) goto loc_00445160;  // 00445120 jnz 0x00445160
    W32(c.esp + 0x84u, c.ebp);  // 00445122 mov [esp+0x84], ebp
    W32(c.esp + 0x88u, c.ebp);  // 00445129 mov [esp+0x88], ebp
    W32(c.esp + 0x8Cu, c.ebp);  // 00445130 mov [esp+0x8C], ebp
    c.edx = c.esp + 0x84u;  // 00445137 lea edx, [esp+0x84]
    Push(c, c.edx);  // 0044513E push edx
    Push(c, 0x78250ED9u);  // 0044513F push 0x78250ED9
    c.ecx = c.esi;  // 00445144 mov ecx, esi
    W8(c.esp + 0xA0u, uint8_t(0x4u));  // 00445146 mov byte ptr [esp+0xA0], 0x04
    CallAt(c, 0x0045CBA0, 0x00445153);  // 0044514E call 0x0045CBA0
    W8(c.esp + 0x98u, uint8_t(0x3u));  // 00445153 mov byte ptr [esp+0x98], 0x03
    goto loc_00445160;  // 0044515B jmp 0x00445160
loc_00445160:
    c.esi = R32(c.eax);  // 00445160 mov esi, [eax]
    if (R32(c.esi + 0x8u) <= c.ebp) {  // 00445165 jnbe 0x00445172
        Push(c, 0x4u);  // 00445167 push 0x04
        Push(c, 0x1u);  // 00445169 push 0x01
        c.ecx = c.esi;  // 0044516B mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x00445172);  // 0044516D call 0x0045CAD0
    }
    c.esi = R32(c.esi);  // 00445172 mov esi, [esi]
    Push(c, c.ebp);  // 00445174 push ebp
    Push(c, c.ebp);  // 00445175 push ebp
    Push(c, 0xAC6B7235u);  // 00445176 push 0xAC6B7235
    c.eax = c.esp + 0x24u;  // 0044517B lea eax, [esp+0x24]
    Push(c, c.eax);  // 0044517F push eax
    Push(c, c.edi);  // 00445180 push edi
    CallAt(c, R32(0x9221E4u), 0x00445187);  // 00445181 call [0x009221E4]
    c.esp = c.esp + 0x14u;  // 00445187 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 0044518A lea ecx, [esp+0x18]
    W32(c.esi, c.eax);  // 0044518E mov [esi], eax
    W8(c.esp + 0x98u, uint8_t(0x0u));  // 00445190 mov byte ptr [esp+0x98], 0x00
    CallAt(c, 0x0011D640, 0x0044519D);  // 00445198 call 0x0011D640
    c.eax = 0xAC6B7235u;  // 0044519D mov eax, 0xAC6B7235
    Push(c, c.eax);  // 004451A2 push eax
    Push(c, c.ecx);  // 004451A3 push ecx
    c.eax = c.esp;  // 004451A4 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 004451A6 mov [esp+0x28], esp
    W32(c.eax, c.edi);  // 004451AA mov [eax], edi
    CallAt(c, 0x0011E570, 0x004451B1);  // 004451AC call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004451B1 add esp, 0x08
    Push(c, 0x7F7C18u);  // 004451B4 push 0x7F7C18
    c.ecx = c.esp + 0x1Cu;  // 004451B9 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004451C2);  // 004451BD call 0x0011EB50
    c.ebx = 0x5u;  // 004451C2 mov ebx, 0x05
    Push(c, c.edi);  // 004451C7 push edi
    W8(c.esp + 0x9Cu, uint8_t((c.ebx & 0xFF)));  // 004451C8 mov byte ptr [esp+0x9C], bl
    CallAt(c, 0x0011DB20, 0x004451D4);  // 004451CF call 0x0011DB20
    c.esi = c.eax;  // 004451D4 mov esi, eax
    c.esp = c.esp + 0x4u;  // 004451D6 add esp, 0x04
    if (c.esi == c.ebp) {  // 004451DB jnz 0x004451E2
        c.esi = 0x922E94u;  // 004451DD mov esi, 0x922E94
    }
    Push(c, 0x78250ED9u);  // 004451E2 push 0x78250ED9
    c.ecx = c.esi;  // 004451E7 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004451EE);  // 004451E9 call 0x0011DB70
    if (c.eax == c.ebp) {  // 004451F0 jnz 0x00445230
        W32(c.esp + 0x84u, c.ebp);  // 004451F2 mov [esp+0x84], ebp
        W32(c.esp + 0x88u, c.ebp);  // 004451F9 mov [esp+0x88], ebp
        W32(c.esp + 0x8Cu, c.ebp);  // 00445200 mov [esp+0x8C], ebp
        c.ecx = c.esp + 0x84u;  // 00445207 lea ecx, [esp+0x84]
        Push(c, c.ecx);  // 0044520E push ecx
        Push(c, 0x78250ED9u);  // 0044520F push 0x78250ED9
        c.ecx = c.esi;  // 00445214 mov ecx, esi
        W8(c.esp + 0xA0u, uint8_t(0x6u));  // 00445216 mov byte ptr [esp+0xA0], 0x06
        CallAt(c, 0x0045CBA0, 0x00445223);  // 0044521E call 0x0045CBA0
        W8(c.esp + 0x98u, uint8_t((c.ebx & 0xFF)));  // 00445223 mov byte ptr [esp+0x98], bl
        c.ebx = c.ebx;  // 0044522A lea ebx, [ebx]
    }
    c.esi = R32(c.eax);  // 00445230 mov esi, [eax]
    if (R32(c.esi + 0x8u) <= 0x1u) {  // 00445236 jnbe 0x00445242
        Push(c, c.ebx);  // 00445238 push ebx
        Push(c, 0x2u);  // 00445239 push 0x02
        c.ecx = c.esi;  // 0044523B mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x00445242);  // 0044523D call 0x0045CAD0
    }
    c.esi = R32(c.esi);  // 00445242 mov esi, [esi]
    Push(c, c.ebp);  // 00445244 push ebp
    Push(c, c.ebp);  // 00445245 push ebp
    Push(c, 0xAC6B7236u);  // 00445246 push 0xAC6B7236
    c.edx = c.esp + 0x24u;  // 0044524B lea edx, [esp+0x24]
    Push(c, c.edx);  // 0044524F push edx
    Push(c, c.edi);  // 00445250 push edi
    c.esi = c.esi + 0x4u;  // 00445251 add esi, 0x04
    CallAt(c, R32(0x9221E4u), 0x0044525A);  // 00445254 call [0x009221E4]
    c.esp = c.esp + 0x14u;  // 0044525A add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 0044525D lea ecx, [esp+0x18]
    W32(c.esi, c.eax);  // 00445261 mov [esi], eax
    W8(c.esp + 0x98u, uint8_t(0x0u));  // 00445263 mov byte ptr [esp+0x98], 0x00
    CallAt(c, 0x0011D640, 0x00445270);  // 0044526B call 0x0011D640
    c.eax = 0xAC6B7236u;  // 00445270 mov eax, 0xAC6B7236
    Push(c, c.eax);  // 00445275 push eax
    Push(c, c.ecx);  // 00445276 push ecx
    c.eax = c.esp;  // 00445277 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00445279 mov [esp+0x28], esp
    W32(c.eax, c.edi);  // 0044527D mov [eax], edi
    CallAt(c, 0x0011E570, 0x00445284);  // 0044527F call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00445284 add esp, 0x08
    Push(c, 0x7F7C08u);  // 00445287 push 0x7F7C08
    c.ecx = c.esp + 0x1Cu;  // 0044528C lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00445295);  // 00445290 call 0x0011EB50
    SetLow8(c.ebx, 0x7u);  // 00445295 mov bl, 0x07
    Push(c, c.edi);  // 00445297 push edi
    W8(c.esp + 0x9Cu, uint8_t((c.ebx & 0xFF)));  // 00445298 mov byte ptr [esp+0x9C], bl
    CallAt(c, 0x0011DB20, 0x004452A4);  // 0044529F call 0x0011DB20
    c.esi = c.eax;  // 004452A4 mov esi, eax
    c.esp = c.esp + 0x4u;  // 004452A6 add esp, 0x04
    if (c.esi == c.ebp) {  // 004452AB jnz 0x004452B2
        c.esi = 0x922E94u;  // 004452AD mov esi, 0x922E94
    }
    Push(c, 0x78250ED9u);  // 004452B2 push 0x78250ED9
    c.ecx = c.esi;  // 004452B7 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004452BE);  // 004452B9 call 0x0011DB70
    if (c.eax == c.ebp) {  // 004452C0 jnz 0x00445300
        W32(c.esp + 0x84u, c.ebp);  // 004452C2 mov [esp+0x84], ebp
        W32(c.esp + 0x88u, c.ebp);  // 004452C9 mov [esp+0x88], ebp
        W32(c.esp + 0x8Cu, c.ebp);  // 004452D0 mov [esp+0x8C], ebp
        c.eax = c.esp + 0x84u;  // 004452D7 lea eax, [esp+0x84]
        Push(c, c.eax);  // 004452DE push eax
        Push(c, 0x78250ED9u);  // 004452DF push 0x78250ED9
        c.ecx = c.esi;  // 004452E4 mov ecx, esi
        W8(c.esp + 0xA0u, uint8_t(0x8u));  // 004452E6 mov byte ptr [esp+0xA0], 0x08
        CallAt(c, 0x0045CBA0, 0x004452F3);  // 004452EE call 0x0045CBA0
        W8(c.esp + 0x98u, uint8_t((c.ebx & 0xFF)));  // 004452F3 mov byte ptr [esp+0x98], bl
        c.ebx = c.ebx;  // 004452FA lea ebx, [ebx]
    }
    c.esi = R32(c.eax);  // 00445300 mov esi, [eax]
    if (R32(c.esi + 0x8u) <= 0x2u) {  // 00445306 jnbe 0x00445313
        Push(c, 0x6u);  // 00445308 push 0x06
        Push(c, 0x3u);  // 0044530A push 0x03
        c.ecx = c.esi;  // 0044530C mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x00445313);  // 0044530E call 0x0045CAD0
    }
    c.esi = R32(c.esi);  // 00445313 mov esi, [esi]
    Push(c, c.ebp);  // 00445315 push ebp
    Push(c, c.ebp);  // 00445316 push ebp
    Push(c, 0xAC6B7237u);  // 00445317 push 0xAC6B7237
    c.ecx = c.esp + 0x24u;  // 0044531C lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00445320 push ecx
    Push(c, c.edi);  // 00445321 push edi
    c.esi = c.esi + 0x8u;  // 00445322 add esi, 0x08
    CallAt(c, R32(0x9221E4u), 0x0044532B);  // 00445325 call [0x009221E4]
    c.esp = c.esp + 0x14u;  // 0044532B add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 0044532E lea ecx, [esp+0x18]
    W32(c.esi, c.eax);  // 00445332 mov [esi], eax
    W8(c.esp + 0x98u, uint8_t(0x0u));  // 00445334 mov byte ptr [esp+0x98], 0x00
    CallAt(c, 0x0011D640, 0x00445341);  // 0044533C call 0x0011D640
    c.eax = 0xAC6B7237u;  // 00445341 mov eax, 0xAC6B7237
    Push(c, c.eax);  // 00445346 push eax
    Push(c, c.ecx);  // 00445347 push ecx
    c.eax = c.esp;  // 00445348 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0044534A mov [esp+0x28], esp
    W32(c.eax, c.edi);  // 0044534E mov [eax], edi
    CallAt(c, 0x0011E570, 0x00445355);  // 00445350 call 0x0011E570
    LoadSS(c, 0, R32(0x7F7C04u));  // 00445355 movss xmm0, dword ptr [0x007F7C04]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0044535D movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(0x7F7C00u));  // 00445363 movss xmm0, dword ptr [0x007F7C00]
    c.edx = R32(c.esp + 0x2Cu);  // 0044536B mov edx, [esp+0x2C]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0044536F movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(0x7F7BFCu));  // 00445375 movss xmm0, dword ptr [0x007F7BFC]
    c.eax = R32(c.esp + 0x30u);  // 0044537D mov eax, [esp+0x30]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00445381 movss [esp+0x34], xmm0
    c.ecx = R32(c.esp + 0x34u);  // 00445387 mov ecx, [esp+0x34]
    c.esp = c.esp + 0x8u;  // 0044538B add esp, 0x08
    W32(c.esp + 0x3Cu, c.edx);  // 0044538E mov [esp+0x3C], edx
    W32(c.esp + 0x40u, c.eax);  // 00445392 mov [esp+0x40], eax
    W32(c.esp + 0x44u, c.ecx);  // 00445396 mov [esp+0x44], ecx
    W32(c.esp + 0x18u, 0xFFFFD8F0u);  // 0044539A mov dword ptr [esp+0x18], 0xFFFFD8F0
    W32(c.esp + 0x10u, c.ebp);  // 004453A2 mov [esp+0x10], ebp
loc_004453A6:
    c.edx = R32(c.esp + 0x10u);  // 004453A6 mov edx, [esp+0x10]
    c.eax = 0u;  // 004453AA xor eax, eax
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.ebp)) ? 1u : 0u);  // 004453AE setnle al
    if (c.eax != c.ebp) {  // 004453B3 jz 0x00445453
        Push(c, 0x1F4u);  // 004453B9 push 0x1F4
        CallAt(c, R32(0x92222Cu), 0x004453C4);  // 004453BE call [0x0092222C]
        Push(c, 0x1F4u);  // 004453C4 push 0x1F4
        c.esi = c.eax;  // 004453C9 mov esi, eax
        CallAt(c, R32(0x92222Cu), 0x004453D1);  // 004453CB call [0x0092222C]
        Push(c, 0x1F4u);  // 004453D1 push 0x1F4
        c.edi = c.eax;  // 004453D6 mov edi, eax
        CallAt(c, R32(0x92222Cu), 0x004453DE);  // 004453D8 call [0x0092222C]
        LoadSS(c, 2, R32(c.esp + 0x38u));  // 004453DE movss xmm2, dword ptr [esp+0x38]
        c.edx = 0x1F4u;  // 004453E4 mov edx, 0x1F4
        c.edx = c.edx - c.eax;  // 004453E9 sub edx, eax
        c.ecx = 0x1F4u;  // 004453EB mov ecx, 0x1F4
        c.ecx = c.ecx - c.esi;  // 004453F0 sub ecx, esi
        c.eax = 0xFFFFED40u;  // 004453F2 mov eax, 0xFFFFED40
        c.eax = c.eax - c.edi;  // 004453F7 sub eax, edi
        c.edi = R32(c.esp + 0x20u);  // 004453F9 mov edi, [esp+0x20]
        c.xmm[0].f[0] = float(int32_t(c.eax));  // 004453FD cvtsi2ss xmm0, eax
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x30u));  // 00445401 addss xmm0, [esp+0x30]
        c.xmm[1].f[0] = float(int32_t(c.ecx));  // 00445407 cvtsi2ss xmm1, ecx
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x34u));  // 0044540B addss xmm1, [esp+0x34]
        W32(c.esp + 0x58u, c.xmm[1].u[0]);  // 00445411 movss [esp+0x58], xmm1
        c.eax = R32(c.esp + 0x58u);  // 00445417 mov eax, [esp+0x58]
        c.xmm[3].f[0] = float(int32_t(c.edx));  // 0044541B cvtsi2ss xmm3, edx
        W32(c.esp + 0x34u, c.eax);  // 0044541F mov [esp+0x34], eax
        c.eax = R32(c.esp + 0x24u);  // 00445423 mov eax, [esp+0x24]
        c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 00445427 addss xmm2, xmm3
        c.esp = c.esp + 0xCu;  // 0044542B add esp, 0x0C
        W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0044542E movss [esp+0x48], xmm0
        c.edx = R32(c.esp + 0x48u);  // 00445434 mov edx, [esp+0x48]
        W32(c.esp + 0x50u, c.xmm[2].u[0]);  // 00445438 movss [esp+0x50], xmm2
        c.ecx = R32(c.esp + 0x50u);  // 0044543E mov ecx, [esp+0x50]
        c.eax = c.eax + 0xC8u;  // 00445442 add eax, 0xC8
        W32(c.esp + 0x24u, c.edx);  // 00445447 mov [esp+0x24], edx
        W32(c.esp + 0x2Cu, c.ecx);  // 0044544B mov [esp+0x2C], ecx
        W32(c.esp + 0x18u, c.eax);  // 0044544F mov [esp+0x18], eax
    }
    c.ebx = 0u;  // 00445453 xor ebx, ebx
loc_00445455:
    if (c.ebx == 0x1u) {  // 00445458 jnz 0x004454F0
        Push(c, 0x12Cu);  // 0044545E push 0x12C
        CallAt(c, R32(0x92222Cu), 0x00445469);  // 00445463 call [0x0092222C]
        Push(c, 0x1F4u);  // 00445469 push 0x1F4
        c.esi = c.eax;  // 0044546E mov esi, eax
        CallAt(c, R32(0x92222Cu), 0x00445476);  // 00445470 call [0x0092222C]
        Push(c, 0xC8u);  // 00445476 push 0xC8
        c.edi = c.eax;  // 0044547B mov edi, eax
        CallAt(c, R32(0x92222Cu), 0x00445483);  // 0044547D call [0x0092222C]
        LoadSS(c, 2, R32(c.esp + 0x38u));  // 00445483 movss xmm2, dword ptr [esp+0x38]
        c.edx = 0xC8u;  // 00445489 mov edx, 0xC8
        c.edx = c.edx - c.eax;  // 0044548E sub edx, eax
        c.eax = 0xFFFFFC50u;  // 00445490 mov eax, 0xFFFFFC50
        c.eax = c.eax - c.edi;  // 00445495 sub eax, edi
        c.edi = R32(c.esp + 0x20u);  // 00445497 mov edi, [esp+0x20]
        c.ecx = 0xFFFFFC0Cu;  // 0044549B mov ecx, 0xFFFFFC0C
        c.esp = c.esp + 0xCu;  // 004454A0 add esp, 0x0C
        c.ecx = c.ecx - c.esi;  // 004454A3 sub ecx, esi
        c.xmm[3].f[0] = float(int32_t(c.edx));  // 004454A5 cvtsi2ss xmm3, edx
        c.xmm[0].f[0] = float(int32_t(c.eax));  // 004454A9 cvtsi2ss xmm0, eax
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x24u));  // 004454AD addss xmm0, [esp+0x24]
        c.xmm[1].f[0] = float(int32_t(c.ecx));  // 004454B3 cvtsi2ss xmm1, ecx
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x28u));  // 004454B7 addss xmm1, [esp+0x28]
        c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 004454BD addss xmm2, xmm3
        W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 004454C1 movss [esp+0x54], xmm0
        c.edx = R32(c.esp + 0x54u);  // 004454C7 mov edx, [esp+0x54]
        W32(c.esp + 0x58u, c.xmm[1].u[0]);  // 004454CB movss [esp+0x58], xmm1
        c.eax = R32(c.esp + 0x58u);  // 004454D1 mov eax, [esp+0x58]
        W32(c.esp + 0x5Cu, c.xmm[2].u[0]);  // 004454D5 movss [esp+0x5C], xmm2
        c.ecx = R32(c.esp + 0x5Cu);  // 004454DB mov ecx, [esp+0x5C]
        W32(c.esp + 0x3Cu, c.edx);  // 004454DF mov [esp+0x3C], edx
        W32(c.esp + 0x40u, c.eax);  // 004454E3 mov [esp+0x40], eax
        W32(c.esp + 0x44u, c.ecx);  // 004454E7 mov [esp+0x44], ecx
        goto loc_0044557C;  // 004454EB jmp 0x0044557C
    }
    if (c.ebx == 0x2u) {  // 004454F3 jnz 0x00445564
        Push(c, 0x12Cu);  // 004454F5 push 0x12C
        CallAt(c, R32(0x92222Cu), 0x00445500);  // 004454FA call [0x0092222C]
        Push(c, 0xC8u);  // 00445500 push 0xC8
        c.esi = c.eax;  // 00445505 mov esi, eax
        CallAt(c, R32(0x92222Cu), 0x0044550D);  // 00445507 call [0x0092222C]
        LoadSS(c, 1, R32(c.esp + 0x34u));  // 0044550D movss xmm1, dword ptr [esp+0x34]
        c.edx = 0xC8u;  // 00445513 mov edx, 0xC8
        c.edx = c.edx - c.eax;  // 00445518 sub edx, eax
        c.xmm[2].f[0] = float(int32_t(c.edx));  // 0044551A cvtsi2ss xmm2, edx
        c.eax = 0x3A4u;  // 0044551E mov eax, 0x3A4
        c.esp = c.esp + 0x8u;  // 00445523 add esp, 0x08
        c.eax = c.eax - c.esi;  // 00445526 sub eax, esi
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 00445528 addss xmm1, xmm2
        LoadSS(c, 2, R32(c.esp + 0x24u));  // 0044552C movss xmm2, dword ptr [esp+0x24]
        c.xmm[2].f[0] = c.xmm[2].f[0] - F(0x7F7BF8u);  // 00445532 subss xmm2, [0x007F7BF8]
        c.xmm[0].f[0] = float(int32_t(c.eax));  // 0044553A cvtsi2ss xmm0, eax
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x28u));  // 0044553E addss xmm0, [esp+0x28]
        W32(c.esp + 0x60u, c.xmm[2].u[0]);  // 00445544 movss [esp+0x60], xmm2
        c.ecx = R32(c.esp + 0x60u);  // 0044554A mov ecx, [esp+0x60]
        W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 0044554E movss [esp+0x64], xmm0
        c.edx = R32(c.esp + 0x64u);  // 00445554 mov edx, [esp+0x64]
        W32(c.esp + 0x68u, c.xmm[1].u[0]);  // 00445558 movss [esp+0x68], xmm1
        c.eax = R32(c.esp + 0x68u);  // 0044555E mov eax, [esp+0x68]
        goto loc_00445570;  // 00445562 jmp 0x00445570
    }
    c.ecx = R32(c.esp + 0x24u);  // 00445564 mov ecx, [esp+0x24]
    c.edx = R32(c.esp + 0x28u);  // 00445568 mov edx, [esp+0x28]
    c.eax = R32(c.esp + 0x2Cu);  // 0044556C mov eax, [esp+0x2C]
loc_00445570:
    W32(c.esp + 0x3Cu, c.ecx);  // 00445570 mov [esp+0x3C], ecx
    W32(c.esp + 0x40u, c.edx);  // 00445574 mov [esp+0x40], edx
    W32(c.esp + 0x44u, c.eax);  // 00445578 mov [esp+0x44], eax
loc_0044557C:
    Push(c, 0x83AB98u);  // 0044557C push 0x83AB98
    c.ecx = c.esp + 0x20u;  // 00445581 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0044558A);  // 00445585 call 0x0011EB50
    Push(c, c.ebp);  // 0044558A push ebp
    c.ecx = c.esp + 0x40u;  // 0044558B lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 0044558F push ecx
    c.edx = c.esp + 0x24u;  // 00445590 lea edx, [esp+0x24]
    Push(c, c.edx);  // 00445594 push edx
    W8(c.esp + 0xA4u, uint8_t(0x9u));  // 00445595 mov byte ptr [esp+0xA4], 0x09
    CallAt(c, R32(0x9222F0u), 0x004455A3);  // 0044559D call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 004455A3 add esp, 0x0C
    c.ecx = c.esp + 0x1Cu;  // 004455A6 lea ecx, [esp+0x1C]
    c.esi = c.eax;  // 004455AA mov esi, eax
    W8(c.esp + 0x98u, uint8_t(0x0u));  // 004455AC mov byte ptr [esp+0x98], 0x00
    CallAt(c, 0x0011D640, 0x004455B9);  // 004455B4 call 0x0011D640
    if (R32(c.esp + 0x10u) != c.ebp) goto loc_004457A3;  // 004455BD jnz 0x004457A3
    if (c.ebx != c.ebp) goto loc_004457E3;  // 004455C5 jnz 0x004457E3
    c.eax = R32(0x921CBCu);  // 004455CB mov eax, [0x00921CBC]
    if (c.eax != c.ebp) {  // 004455D2 jz 0x004455D9
        c.eax = c.eax + 0x4u;  // 004455D4 add eax, 0x04
        goto loc_004455DB;  // 004455D7 jmp 0x004455DB
    }
    c.eax = 0u;  // 004455D9 xor eax, eax
loc_004455DB:
    LoadSS(c, 0, R32(0x7F7BF4u));  // 004455DB movss xmm0, dword ptr [0x007F7BF4]
    c.edi = R32(c.eax);  // 004455E3 mov edi, [eax]
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 004455E5 movss [esp+0x6C], xmm0
    LoadSS(c, 0, R32(0x7F7BF0u));  // 004455EB movss xmm0, dword ptr [0x007F7BF0]
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 004455F3 movss [esp+0x70], xmm0
    LoadSS(c, 0, R32(0x83EC64u));  // 004455F9 movss xmm0, dword ptr [0x0083EC64]
    Push(c, 0x20u);  // 00445601 push 0x20
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 00445603 movss [esp+0x78], xmm0
    CallAt(c, R32(0x922928u), 0x0044560F);  // 00445609 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0044560F add esp, 0x04
    if (c.eax != c.ebp) {  // 00445614 jz 0x00445649
        c.edx = R32(c.esp + 0x6Cu);  // 00445616 mov edx, [esp+0x6C]
        W32(c.eax, 0x7F4BB4u);  // 0044561A mov dword ptr [eax], 0x7F4BB4
        W32(c.eax + 0x4u, 0x431AD0u);  // 00445620 mov dword ptr [eax+0x04], 0x431AD0
        W32(c.eax + 0x8u, c.edi);  // 00445627 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 0044562A mov [eax+0x0C], esi
        c.ecx = c.eax + 0x10u;  // 0044562D lea ecx, [eax+0x10]
        W32(c.ecx, c.edx);  // 00445630 mov [ecx], edx
        c.edx = R32(c.esp + 0x70u);  // 00445632 mov edx, [esp+0x70]
        W32(c.ecx + 0x4u, c.edx);  // 00445636 mov [ecx+0x04], edx
        c.edx = R32(c.esp + 0x74u);  // 00445639 mov edx, [esp+0x74]
        W32(c.ecx + 0x8u, c.edx);  // 0044563D mov [ecx+0x08], edx
        W32(c.eax + 0x1Cu, 0x31C1F88Bu);  // 00445640 mov dword ptr [eax+0x1C], 0x31C1F88B
        goto loc_0044564B;  // 00445647 jmp 0x0044564B
    }
    c.eax = 0u;  // 00445649 xor eax, eax
loc_0044564B:
    Push(c, c.ebp);  // 0044564B push ebp
    Push(c, c.eax);  // 0044564C push eax
    Push(c, c.edi);  // 0044564D push edi
    Push(c, c.ebp);  // 0044564E push ebp
    Push(c, c.ebp);  // 0044564F push ebp
    Push(c, c.ebp);  // 00445650 push ebp
    CallAt(c, R32(0x92216Cu), 0x00445657);  // 00445651 call [0x0092216C]
    c.eax = R32(0x921CBCu);  // 00445657 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x18u;  // 0044565C add esp, 0x18
    if (c.eax != c.ebp) {  // 00445661 jz 0x00445668
        c.eax = c.eax + 0x4u;  // 00445663 add eax, 0x04
        goto loc_0044566A;  // 00445666 jmp 0x0044566A
    }
    c.eax = 0u;  // 00445668 xor eax, eax
loc_0044566A:
    LoadSS(c, 0, R32(0x7F7BECu));  // 0044566A movss xmm0, dword ptr [0x007F7BEC]
    c.edi = R32(c.eax);  // 00445672 mov edi, [eax]
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 00445674 movss [esp+0x78], xmm0
    LoadSS(c, 0, R32(0x7F7BE8u));  // 0044567A movss xmm0, dword ptr [0x007F7BE8]
    W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 00445682 movss [esp+0x7C], xmm0
    LoadSS(c, 0, R32(0x83EBECu));  // 00445688 movss xmm0, dword ptr [0x0083EBEC]
    Push(c, 0x20u);  // 00445690 push 0x20
    W32(c.esp + 0x84u, c.xmm[0].u[0]);  // 00445692 movss [esp+0x84], xmm0
    CallAt(c, R32(0x922928u), 0x004456A1);  // 0044569B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004456A1 add esp, 0x04
    if (c.eax != c.ebp) {  // 004456A6 jz 0x004456DE
        c.edx = R32(c.esp + 0x78u);  // 004456A8 mov edx, [esp+0x78]
        W32(c.eax, 0x7F4BB4u);  // 004456AC mov dword ptr [eax], 0x7F4BB4
        W32(c.eax + 0x4u, 0x431AD0u);  // 004456B2 mov dword ptr [eax+0x04], 0x431AD0
        W32(c.eax + 0x8u, c.edi);  // 004456B9 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 004456BC mov [eax+0x0C], esi
        c.ecx = c.eax + 0x10u;  // 004456BF lea ecx, [eax+0x10]
        W32(c.ecx, c.edx);  // 004456C2 mov [ecx], edx
        c.edx = R32(c.esp + 0x7Cu);  // 004456C4 mov edx, [esp+0x7C]
        W32(c.ecx + 0x4u, c.edx);  // 004456C8 mov [ecx+0x04], edx
        c.edx = R32(c.esp + 0x80u);  // 004456CB mov edx, [esp+0x80]
        W32(c.ecx + 0x8u, c.edx);  // 004456D2 mov [ecx+0x08], edx
        W32(c.eax + 0x1Cu, 0x31C1F88Bu);  // 004456D5 mov dword ptr [eax+0x1C], 0x31C1F88B
        goto loc_004456E0;  // 004456DC jmp 0x004456E0
    }
    c.eax = 0u;  // 004456DE xor eax, eax
loc_004456E0:
    Push(c, c.ebp);  // 004456E0 push ebp
    Push(c, c.eax);  // 004456E1 push eax
    Push(c, c.edi);  // 004456E2 push edi
    Push(c, c.ebp);  // 004456E3 push ebp
    Push(c, c.ebp);  // 004456E4 push ebp
    Push(c, c.ebp);  // 004456E5 push ebp
    CallAt(c, R32(0x92216Cu), 0x004456EC);  // 004456E6 call [0x0092216C]
    c.eax = R32(0x921CBCu);  // 004456EC mov eax, [0x00921CBC]
    c.esp = c.esp + 0x18u;  // 004456F1 add esp, 0x18
    if (c.eax != c.ebp) {  // 004456F6 jz 0x004456FD
        c.eax = c.eax + 0x4u;  // 004456F8 add eax, 0x04
        goto loc_004456FF;  // 004456FB jmp 0x004456FF
    }
    c.eax = 0u;  // 004456FD xor eax, eax
loc_004456FF:
    LoadSS(c, 0, R32(0x7F7BE4u));  // 004456FF movss xmm0, dword ptr [0x007F7BE4]
    c.edi = R32(c.eax);  // 00445707 mov edi, [eax]
    W32(c.esp + 0x84u, c.xmm[0].u[0]);  // 00445709 movss [esp+0x84], xmm0
    LoadSS(c, 0, R32(0x7F7BE0u));  // 00445712 movss xmm0, dword ptr [0x007F7BE0]
    W32(c.esp + 0x88u, c.xmm[0].u[0]);  // 0044571A movss [esp+0x88], xmm0
    LoadSS(c, 0, R32(0x7F7BDCu));  // 00445723 movss xmm0, dword ptr [0x007F7BDC]
    Push(c, 0x20u);  // 0044572B push 0x20
    W32(c.esp + 0x90u, c.xmm[0].u[0]);  // 0044572D movss [esp+0x90], xmm0
    CallAt(c, R32(0x922928u), 0x0044573C);  // 00445736 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0044573C add esp, 0x04
    if (c.eax != c.ebp) {  // 00445741 jz 0x0044578F
        c.edx = R32(c.esp + 0x84u);  // 00445743 mov edx, [esp+0x84]
        Push(c, c.ebp);  // 0044574A push ebp
        Push(c, c.eax);  // 0044574B push eax
        W32(c.eax, 0x7F4BB4u);  // 0044574C mov dword ptr [eax], 0x7F4BB4
        W32(c.eax + 0x4u, 0x431AD0u);  // 00445752 mov dword ptr [eax+0x04], 0x431AD0
        W32(c.eax + 0x8u, c.edi);  // 00445759 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 0044575C mov [eax+0x0C], esi
        c.ecx = c.eax + 0x10u;  // 0044575F lea ecx, [eax+0x10]
        W32(c.ecx, c.edx);  // 00445762 mov [ecx], edx
        c.edx = R32(c.esp + 0x90u);  // 00445764 mov edx, [esp+0x90]
        Push(c, c.edi);  // 0044576B push edi
        Push(c, c.ebp);  // 0044576C push ebp
        W32(c.ecx + 0x4u, c.edx);  // 0044576D mov [ecx+0x04], edx
        c.edx = R32(c.esp + 0x9Cu);  // 00445770 mov edx, [esp+0x9C]
        Push(c, c.ebp);  // 00445777 push ebp
        Push(c, c.ebp);  // 00445778 push ebp
        W32(c.ecx + 0x8u, c.edx);  // 00445779 mov [ecx+0x08], edx
        W32(c.eax + 0x1Cu, 0x31C1F88Bu);  // 0044577C mov dword ptr [eax+0x1C], 0x31C1F88B
        CallAt(c, R32(0x92216Cu), 0x00445789);  // 00445783 call [0x0092216C]
        c.edi = R32(c.esp + 0x2Cu);  // 00445789 mov edi, [esp+0x2C]
        goto loc_004457E0;  // 0044578D jmp 0x004457E0
    }
    Push(c, c.ebp);  // 0044578F push ebp
    c.eax = 0u;  // 00445790 xor eax, eax
    Push(c, c.eax);  // 00445792 push eax
    Push(c, c.edi);  // 00445793 push edi
    Push(c, c.ebp);  // 00445794 push ebp
    Push(c, c.ebp);  // 00445795 push ebp
    Push(c, c.ebp);  // 00445796 push ebp
    CallAt(c, R32(0x92216Cu), 0x0044579D);  // 00445797 call [0x0092216C]
    c.edi = R32(c.esp + 0x2Cu);  // 0044579D mov edi, [esp+0x2C]
    goto loc_004457E0;  // 004457A1 jmp 0x004457E0
loc_004457A3:
    if (R32(c.esp + 0x10u) != 0x1u) goto loc_004457E3;  // 004457A8 jnz 0x004457E3
    if (c.ebx != c.ebp) goto loc_004457E3;  // 004457AC jnz 0x004457E3
    Push(c, 0x10u);  // 004457AE push 0x10
    CallAt(c, R32(0x922928u), 0x004457B6);  // 004457B0 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004457B6 add esp, 0x04
    if (c.eax != c.ebp) {  // 004457BB jz 0x004457D2
        W32(c.eax, 0x7F4A28u);  // 004457BD mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x436520u);  // 004457C3 mov dword ptr [eax+0x04], 0x436520
        W32(c.eax + 0x8u, c.esi);  // 004457CA mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 004457CD mov [eax+0x0C], edi
        goto loc_004457D4;  // 004457D0 jmp 0x004457D4
    }
    c.eax = 0u;  // 004457D2 xor eax, eax
loc_004457D4:
    Push(c, c.ebp);  // 004457D4 push ebp
    Push(c, c.eax);  // 004457D5 push eax
    Push(c, c.esi);  // 004457D6 push esi
    Push(c, c.ebp);  // 004457D7 push ebp
    Push(c, c.ebp);  // 004457D8 push ebp
    Push(c, c.ebp);  // 004457D9 push ebp
    CallAt(c, R32(0x92216Cu), 0x004457E0);  // 004457DA call [0x0092216C]
loc_004457E0:
    c.esp = c.esp + 0x18u;  // 004457E0 add esp, 0x18
loc_004457E3:
    Push(c, 0x7F7BD4u);  // 004457E3 push 0x7F7BD4
    c.ecx = c.esp + 0x24u;  // 004457E8 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x004457F1);  // 004457EC call 0x0011EB50
    c.eax = R32(0x921CBCu);  // 004457F1 mov eax, [0x00921CBC]
    c.eax = R32(c.eax + 0x864u);  // 004457F6 mov eax, [eax+0x864]
    Push(c, c.eax);  // 004457FC push eax
    c.ecx = c.esp + 0x24u;  // 004457FD lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00445801 push ecx
    Push(c, c.esi);  // 00445802 push esi
    W8(c.esp + 0xA4u, uint8_t(0xAu));  // 00445803 mov byte ptr [esp+0xA4], 0x0A
    CallAt(c, R32(0x922548u), 0x00445811);  // 0044580B call [0x00922548]
    c.esp = c.esp + 0xCu;  // 00445811 add esp, 0x0C
    c.ecx = c.esp + 0x20u;  // 00445814 lea ecx, [esp+0x20]
    W8(c.esp + 0x98u, uint8_t(0x0u));  // 00445818 mov byte ptr [esp+0x98], 0x00
    CallAt(c, 0x0011D640, 0x00445825);  // 00445820 call 0x0011D640
    Push(c, 0x10u);  // 00445825 push 0x10
    CallAt(c, R32(0x922928u), 0x0044582D);  // 00445827 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0044582D add esp, 0x04
    if (c.eax != c.ebp) {  // 00445832 jz 0x0044584D
        c.edx = R32(c.esp + 0x18u);  // 00445834 mov edx, [esp+0x18]
        W32(c.eax, 0x7F4A1Cu);  // 00445838 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x444050u);  // 0044583E mov dword ptr [eax+0x04], 0x444050
        W32(c.eax + 0x8u, c.esi);  // 00445845 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edx);  // 00445848 mov [eax+0x0C], edx
        goto loc_0044584F;  // 0044584B jmp 0x0044584F
    }
    c.eax = 0u;  // 0044584D xor eax, eax
loc_0044584F:
    Push(c, c.ebp);  // 0044584F push ebp
    Push(c, c.eax);  // 00445850 push eax
    Push(c, c.esi);  // 00445851 push esi
    Push(c, c.ebp);  // 00445852 push ebp
    Push(c, c.ebp);  // 00445853 push ebp
    Push(c, c.ebp);  // 00445854 push ebp
    CallAt(c, R32(0x92216Cu), 0x0044585B);  // 00445855 call [0x0092216C]
    Push(c, 0x3DCCCCCDu);  // 0044585B push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x00445865);  // 00445860 call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 00445865 add esp, 0x1C
    c.ebx = c.ebx + 1u;  // 00445868 inc ebx
    c.eax = 0u;  // 00445869 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ebx) < int32_t(0x3u)) ? 1u : 0u);  // 0044586E setl al
    if (c.eax != c.ebp) goto loc_00445455;  // 00445873 jnz 0x00445455
    c.eax = R32(c.esp + 0x10u);  // 00445879 mov eax, [esp+0x10]
    c.eax = c.eax + 1u;  // 0044587D inc eax
    c.ecx = 0u;  // 0044587E xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0x3u)) ? 1u : 0u);  // 00445883 setl cl
    W32(c.esp + 0x10u, c.eax);  // 00445886 mov [esp+0x10], eax
    c.eax = c.ecx;  // 0044588A mov eax, ecx
    if (c.eax != c.ebp) goto loc_004453A6;  // 0044588E jnz 0x004453A6
    Push(c, c.ecx);  // 00445894 push ecx
    c.eax = c.esp;  // 00445895 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00445897 mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 0044589B mov [eax], esi
    CallAt(c, 0x0018F890, 0x004458A2);  // 0044589D call 0x0018F890
    c.esp = c.esp + 0x4u;  // 004458A2 add esp, 0x04
    Push(c, 0x7F7BC8u);  // 004458A5 push 0x7F7BC8
    c.ecx = c.esp + 0x24u;  // 004458AA lea ecx, [esp+0x24]
    W32(c.eax, 0x10u);  // 004458AE mov dword ptr [eax], 0x10
    CallAt(c, 0x0011EB50, 0x004458B9);  // 004458B4 call 0x0011EB50
    SetLow8(c.ebx, 0xBu);  // 004458B9 mov bl, 0x0B
    Push(c, c.esi);  // 004458BB push esi
    W8(c.esp + 0x9Cu, uint8_t((c.ebx & 0xFF)));  // 004458BC mov byte ptr [esp+0x9C], bl
    CallAt(c, 0x0011DB20, 0x004458C8);  // 004458C3 call 0x0011DB20
    c.edi = c.eax;  // 004458C8 mov edi, eax
    c.esp = c.esp + 0x4u;  // 004458CA add esp, 0x04
    if (c.edi == c.ebp) {  // 004458CF jnz 0x004458D6
        c.edi = 0x922E94u;  // 004458D1 mov edi, 0x922E94
    }
    Push(c, 0x78250ED9u);  // 004458D6 push 0x78250ED9
    c.ecx = c.edi;  // 004458DB mov ecx, edi
    CallAt(c, 0x0011DB70, 0x004458E2);  // 004458DD call 0x0011DB70
    if (c.eax == c.ebp) {  // 004458E4 jnz 0x00445920
        W32(c.esp + 0x84u, c.ebp);  // 004458E6 mov [esp+0x84], ebp
        W32(c.esp + 0x88u, c.ebp);  // 004458ED mov [esp+0x88], ebp
        W32(c.esp + 0x8Cu, c.ebp);  // 004458F4 mov [esp+0x8C], ebp
        c.edx = c.esp + 0x84u;  // 004458FB lea edx, [esp+0x84]
        Push(c, c.edx);  // 00445902 push edx
        Push(c, 0x78250ED9u);  // 00445903 push 0x78250ED9
        c.ecx = c.edi;  // 00445908 mov ecx, edi
        W8(c.esp + 0xA0u, uint8_t(0xCu));  // 0044590A mov byte ptr [esp+0xA0], 0x0C
        CallAt(c, 0x0045CBA0, 0x00445917);  // 00445912 call 0x0045CBA0
        W8(c.esp + 0x98u, uint8_t((c.ebx & 0xFF)));  // 00445917 mov byte ptr [esp+0x98], bl
        c.edi = c.edi;  // 0044591E mov edi, edi
    }
    c.edi = R32(c.eax);  // 00445920 mov edi, [eax]
    if (R32(c.edi + 0x8u) <= c.ebp) {  // 00445925 jnbe 0x00445932
        Push(c, 0x4u);  // 00445927 push 0x04
        Push(c, 0x1u);  // 00445929 push 0x01
        c.ecx = c.edi;  // 0044592B mov ecx, edi
        CallAt(c, 0x0045CAD0, 0x00445932);  // 0044592D call 0x0045CAD0
    }
    c.edi = R32(c.edi);  // 00445932 mov edi, [edi]
    Push(c, c.ebp);  // 00445934 push ebp
    Push(c, c.ebp);  // 00445935 push ebp
    Push(c, c.ebp);  // 00445936 push ebp
    c.eax = c.esp + 0x2Cu;  // 00445937 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 0044593B push eax
    Push(c, c.esi);  // 0044593C push esi
    CallAt(c, R32(0x9221E4u), 0x00445943);  // 0044593D call [0x009221E4]
    c.esp = c.esp + 0x14u;  // 00445943 add esp, 0x14
    c.ecx = c.esp + 0x20u;  // 00445946 lea ecx, [esp+0x20]
    W32(c.edi, c.eax);  // 0044594A mov [edi], eax
    W8(c.esp + 0x98u, uint8_t(0x0u));  // 0044594C mov byte ptr [esp+0x98], 0x00
    CallAt(c, 0x0011D640, 0x00445959);  // 00445954 call 0x0011D640
    Push(c, 0x3DCCCCCDu);  // 00445959 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x00445963);  // 0044595E call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00445963 add esp, 0x04
    W32(c.esp + 0x24u, c.ebp);  // 00445966 mov [esp+0x24], ebp
    W32(c.esp + 0x28u, c.ebp);  // 0044596A mov [esp+0x28], ebp
    W32(c.esp + 0x2Cu, c.ebp);  // 0044596E mov [esp+0x2C], ebp
    c.eax = R32(c.esp + 0x38u);  // 00445972 mov eax, [esp+0x38]
    c.ebx = 0u;  // 00445976 xor ebx, ebx
    c.ecx = 0u;  // 00445978 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebp)) ? 1u : 0u);  // 0044597C setnle cl
    W8(c.esp + 0x98u, uint8_t(0xDu));  // 0044597F mov byte ptr [esp+0x98], 0x0D
    W32(c.esp + 0x18u, c.ebx);  // 00445987 mov [esp+0x18], ebx
    if (c.ecx == c.ebp) goto loc_00445ADB;  // 0044598D jz 0x00445ADB
loc_00445993:
    c.ecx = 0u;  // 00445993 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 00445997 setnle cl
    if (c.ecx == 0) goto loc_00445AC7;  // 0044599C jz 0x00445AC7
    c.esi = 0u;  // 004459A2 xor esi, esi
    W32(c.esp + 0x1Cu, c.esi);  // 004459A4 mov [esp+0x1C], esi
    c.ebp = 0x1u;  // 004459A8 mov ebp, 0x01
    c.ecx = c.ecx;  // 004459AD lea ecx, [ecx]
loc_004459B0:
    c.edi = c.ebp - 0x1u;  // 004459B0 lea edi, [ebp-0x01]
    if (c.edi < c.eax) {  // 004459B5 jnb 0x004459C0
        c.ecx = R32(c.esp + 0x30u);  // 004459B7 mov ecx, [esp+0x30]
        c.eax = c.esi + c.ecx * 1;  // 004459BB lea eax, [esi+ecx*1]
        goto loc_004459D4;  // 004459BE jmp 0x004459D4
    }
    c.edx = c.ebp + 0x3u;  // 004459C0 lea edx, [ebp+0x03]
    Push(c, c.edx);  // 004459C3 push edx
    Push(c, c.ebp);  // 004459C4 push ebp
    c.ecx = c.esp + 0x38u;  // 004459C5 lea ecx, [esp+0x38]
    CallAt(c, 0x00015A90, 0x004459CE);  // 004459C9 call 0x00015A90
    c.eax = R32(c.esp + 0x30u);  // 004459CE mov eax, [esp+0x30]
    c.eax = c.eax + c.esi;  // 004459D2 add eax, esi
loc_004459D4:
    c.edx = R32(c.eax);  // 004459D4 mov edx, [eax]
    Push(c, c.ecx);  // 004459D6 push ecx
    c.ecx = c.esp;  // 004459D7 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 004459D9 mov [esp+0x24], esp
    W32(c.ecx, c.edx);  // 004459DD mov [ecx], edx
    CallAt(c, 0x0018F890, 0x004459E4);  // 004459DF call 0x0018F890
    c.edx = R32(c.eax);  // 004459E4 mov edx, [eax]
    c.ecx = c.ebx + 0x1u;  // 004459E6 lea ecx, [ebx+0x01]
    c.esp = c.esp + 0x4u;  // 004459E9 add esp, 0x04
    if (c.edx != c.ecx) goto loc_00445AA3;  // 004459EE jnz 0x00445AA3
    if (c.edi >= R32(c.esp + 0x38u)) {  // 004459F8 jb 0x00445A08
        c.edx = c.ebp + 0x3u;  // 004459FA lea edx, [ebp+0x03]
        Push(c, c.edx);  // 004459FD push edx
        Push(c, c.ebp);  // 004459FE push ebp
        c.ecx = c.esp + 0x38u;  // 004459FF lea ecx, [esp+0x38]
        CallAt(c, 0x00015A90, 0x00445A08);  // 00445A03 call 0x00015A90
    }
    c.eax = R32(c.esp + 0x30u);  // 00445A08 mov eax, [esp+0x30]
    c.edx = R32(c.esp + 0x2Cu);  // 00445A0C mov edx, [esp+0x2C]
    c.ecx = c.esi + c.eax * 1;  // 00445A10 lea ecx, [esi+eax*1]
    ua = c.edx; ub = R32(c.esp + 0x28u);
    W32(c.esp + 0x20u, c.ecx);  // 00445A17 mov [esp+0x20], ecx
    if (ua < ub) goto loc_00445A8D;  // 00445A1B jb 0x00445A8D
    c.ebx = c.edx;  // 00445A1D mov ebx, edx
    c.ebx = c.ebx + 0x4u;  // 00445A1F add ebx, 0x04
    c.edi = c.ebx * 4;  // 00445A22 lea edi, [ebx*4]
    Push(c, 0x4u);  // 00445A29 push 0x04
    Push(c, c.edi);  // 00445A2B push edi
    CallAt(c, 0x002FB3D0, 0x00445A31);  // 00445A2C call 0x002FB3D0
    c.esi = c.eax;  // 00445A31 mov esi, eax
    c.ecx = c.edi + c.esi * 1;  // 00445A33 lea ecx, [edi+esi*1]
    c.esp = c.esp + 0x8u;  // 00445A36 add esp, 0x08
    if (c.esi == c.ecx) goto loc_00445A51;  // 00445A3B jz 0x00445A51
    c.ecx = c.ecx;  // 00445A3D lea ecx, [ecx]
loc_00445A40:
    if (c.eax != 0) {  // 00445A42 jz 0x00445A4A
        W32(c.eax, 0x0u);  // 00445A44 mov dword ptr [eax], 0x00
    }
    c.eax = c.eax + 0x4u;  // 00445A4A add eax, 0x04
    if (c.eax != c.ecx) goto loc_00445A40;  // 00445A4F jnz 0x00445A40
loc_00445A51:
    c.edx = R32(c.esp + 0x2Cu);  // 00445A51 mov edx, [esp+0x2C]
    if (int32_t(c.edx) == 0) goto loc_00445A6C;  // 00445A57 jbe 0x00445A6C
    c.ecx = R32(c.esp + 0x24u);  // 00445A59 mov ecx, [esp+0x24]
    c.eax = c.esi;  // 00445A5D mov eax, esi
    c.ecx = c.ecx - c.esi;  // 00445A5F sub ecx, esi
loc_00445A61:
    c.edi = R32(c.ecx + c.eax * 1);  // 00445A61 mov edi, [ecx+eax*1]
    W32(c.eax, c.edi);  // 00445A64 mov [eax], edi
    c.eax = c.eax + 0x4u;  // 00445A66 add eax, 0x04
    c.edx = c.edx - 1u;  // 00445A69 dec edx
    if (c.edx != 0) goto loc_00445A61;  // 00445A6A jnz 0x00445A61
loc_00445A6C:
    c.eax = R32(c.esp + 0x24u);  // 00445A6C mov eax, [esp+0x24]
    if (c.eax != 0) {  // 00445A72 jz 0x00445A7D
        Push(c, c.eax);  // 00445A74 push eax
        CallAt(c, 0x002F5E10, 0x00445A7A);  // 00445A75 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00445A7A add esp, 0x04
    }
    W32(c.esp + 0x24u, c.esi);  // 00445A7D mov [esp+0x24], esi
    c.esi = R32(c.esp + 0x1Cu);  // 00445A81 mov esi, [esp+0x1C]
    W32(c.esp + 0x28u, c.ebx);  // 00445A85 mov [esp+0x28], ebx
    c.ebx = R32(c.esp + 0x18u);  // 00445A89 mov ebx, [esp+0x18]
loc_00445A8D:
    c.eax = R32(c.esp + 0x20u);  // 00445A8D mov eax, [esp+0x20]
    c.ecx = R32(c.eax);  // 00445A91 mov ecx, [eax]
    c.eax = R32(c.esp + 0x2Cu);  // 00445A93 mov eax, [esp+0x2C]
    c.edx = R32(c.esp + 0x24u);  // 00445A97 mov edx, [esp+0x24]
    W32(c.edx + c.eax * 4, c.ecx);  // 00445A9B mov [edx+eax*4], ecx
    c.eax = c.eax + 1u;  // 00445A9E inc eax
    W32(c.esp + 0x2Cu, c.eax);  // 00445A9F mov [esp+0x2C], eax
loc_00445AA3:
    c.eax = R32(c.esp + 0x38u);  // 00445AA3 mov eax, [esp+0x38]
    c.ebp = c.ebp + 1u;  // 00445AA7 inc ebp
    c.edx = 0u;  // 00445AA8 xor edx, edx
    c.esi = c.esi + 0x4u;  // 00445AAA add esi, 0x04
    c.ecx = c.ebp - 0x1u;  // 00445AAD lea ecx, [ebp-0x01]
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 00445AB2 setl dl
    W32(c.esp + 0x1Cu, c.esi);  // 00445AB5 mov [esp+0x1C], esi
    c.ecx = c.edx;  // 00445AB9 mov ecx, edx
    if (c.ecx != 0) goto loc_004459B0;  // 00445ABD jnz 0x004459B0
    c.ebp = R32(c.esp + 0x2Cu);  // 00445AC3 mov ebp, [esp+0x2C]
loc_00445AC7:
    c.ebx = c.ebx + 1u;  // 00445AC7 inc ebx
    c.ecx = 0u;  // 00445AC8 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.ebx) < int32_t(c.eax)) ? 1u : 0u);  // 00445ACC setl cl
    W32(c.esp + 0x18u, c.ebx);  // 00445ACF mov [esp+0x18], ebx
    if (c.ecx != 0) goto loc_00445993;  // 00445AD5 jnz 0x00445993
loc_00445ADB:
    c.esi = 0u;  // 00445ADB xor esi, esi
    c.edi = 0x7AD8C8F5u;  // 00445ADD mov edi, 0x7AD8C8F5
loc_00445AE2:
    c.eax = R32(0x921CBCu);  // 00445AE2 mov eax, [0x00921CBC]
    if (c.eax != 0) {  // 00445AE9 jz 0x00445AF0
        c.ecx = c.eax + 0x4u;  // 00445AEB lea ecx, [eax+0x04]
        goto loc_00445AF2;  // 00445AEE jmp 0x00445AF2
    }
    c.ecx = 0u;  // 00445AF0 xor ecx, ecx
loc_00445AF2:
    Push(c, c.edi);  // 00445AF2 push edi
    Push(c, c.ecx);  // 00445AF3 push ecx
    c.ecx = R32(c.ecx);  // 00445AF4 mov ecx, [ecx]
    c.eax = c.esp;  // 00445AF6 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00445AF8 mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 00445AFC mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00445B03);  // 00445AFE call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00445B03 add esp, 0x08
    c.esi = c.esi + 1u;  // 00445B06 inc esi
    c.eax = 0u;  // 00445B07 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(0xAu)) ? 1u : 0u);  // 00445B0C setl al
    if (c.eax != 0) goto loc_00445AE2;  // 00445B11 jnz 0x00445AE2
    c.esi = 0u;  // 00445B13 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ebp) > 0) ? 1u : 0u);  // 00445B17 setnle al
    if (c.eax == 0) goto loc_00445BC4;  // 00445B1C jz 0x00445BC4
    c.ebx = 0x425170u;  // 00445B22 mov ebx, 0x425170
loc_00445B27:
    c.eax = R32(0x921CBCu);  // 00445B27 mov eax, [0x00921CBC]
    if (c.eax != 0) {  // 00445B2E jz 0x00445B35
        c.edi = c.eax + 0x4u;  // 00445B30 lea edi, [eax+0x04]
        goto loc_00445B37;  // 00445B33 jmp 0x00445B37
    }
    c.edi = 0u;  // 00445B35 xor edi, edi
loc_00445B37:
    if (c.esi >= c.ebp) {  // 00445B39 jb 0x00445B50
        c.eax = c.esi + 0x1u;  // 00445B3B lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 00445B3E lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 00445B41 push ecx
        Push(c, c.eax);  // 00445B42 push eax
        c.ecx = c.esp + 0x2Cu;  // 00445B43 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x00445B4C);  // 00445B47 call 0x00015A90
        c.ebp = R32(c.esp + 0x2Cu);  // 00445B4C mov ebp, [esp+0x2C]
    }
    c.edx = R32(c.esp + 0x24u);  // 00445B50 mov edx, [esp+0x24]
    c.edi = R32(c.edi);  // 00445B54 mov edi, [edi]
    c.eax = c.edx + c.esi * 4;  // 00445B56 lea eax, [edx+esi*4]
    Push(c, 0x10u);  // 00445B59 push 0x10
    W32(c.esp + 0x24u, c.eax);  // 00445B5B mov [esp+0x24], eax
    CallAt(c, R32(0x922928u), 0x00445B65);  // 00445B5F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00445B65 add esp, 0x04
    if (c.eax != 0) {  // 00445B6A jz 0x00445B83
        c.ecx = R32(c.esp + 0x20u);  // 00445B6C mov ecx, [esp+0x20]
        W32(c.eax, 0x7F4A28u);  // 00445B70 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, c.ebx);  // 00445B76 mov [eax+0x04], ebx
        W32(c.eax + 0x8u, c.edi);  // 00445B79 mov [eax+0x08], edi
        c.edx = R32(c.ecx);  // 00445B7C mov edx, [ecx]
        W32(c.eax + 0xCu, c.edx);  // 00445B7E mov [eax+0x0C], edx
        goto loc_00445B85;  // 00445B81 jmp 0x00445B85
    }
    c.eax = 0u;  // 00445B83 xor eax, eax
loc_00445B85:
    Push(c, 0x0u);  // 00445B85 push 0x00
    Push(c, c.eax);  // 00445B87 push eax
    Push(c, c.edi);  // 00445B88 push edi
    Push(c, 0x0u);  // 00445B89 push 0x00
    Push(c, 0x0u);  // 00445B8B push 0x00
    Push(c, 0x0u);  // 00445B8D push 0x00
    CallAt(c, R32(0x92216Cu), 0x00445B95);  // 00445B8F call [0x0092216C]
    Push(c, 0x3F800000u);  // 00445B95 push 0x3F800000
    CallAt(c, R32(0x922230u), 0x00445BA0);  // 00445B9A call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EB20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00445BA0 fadd [0x0083EB20]
    c.esp = c.esp + 0x18u;  // 00445BA6 add esp, 0x18
    FstpF(c, c.esp);  // 00445BA9 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x00445BB1);  // 00445BAC call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00445BB1 add esp, 0x04
    c.esi = c.esi + 1u;  // 00445BB4 inc esi
    c.eax = 0u;  // 00445BB5 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ebp)) ? 1u : 0u);  // 00445BB9 setl al
    if (c.eax != 0) goto loc_00445B27;  // 00445BBE jnz 0x00445B27
loc_00445BC4:
    c.eax = R32(0x921CBCu);  // 00445BC4 mov eax, [0x00921CBC]
    if (c.eax != 0) {  // 00445BCB jz 0x00445BD2
        c.eax = c.eax + 0x4u;  // 00445BCD add eax, 0x04
        goto loc_00445BD4;  // 00445BD0 jmp 0x00445BD4
    }
    c.eax = 0u;  // 00445BD2 xor eax, eax
loc_00445BD4:
    c.esi = R32(c.eax);  // 00445BD4 mov esi, [eax]
    Push(c, 0xCu);  // 00445BD6 push 0x0C
    CallAt(c, R32(0x922928u), 0x00445BDE);  // 00445BD8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00445BDE add esp, 0x04
    if (c.eax != 0) {  // 00445BE3 jz 0x00445BF7
        W32(c.eax, 0x7F5BA0u);  // 00445BE5 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x42EA10u);  // 00445BEB mov dword ptr [eax+0x04], 0x42EA10
        W32(c.eax + 0x8u, c.esi);  // 00445BF2 mov [eax+0x08], esi
        goto loc_00445BF9;  // 00445BF5 jmp 0x00445BF9
    }
    c.eax = 0u;  // 00445BF7 xor eax, eax
loc_00445BF9:
    Push(c, 0x0u);  // 00445BF9 push 0x00
    Push(c, c.eax);  // 00445BFB push eax
    Push(c, c.esi);  // 00445BFC push esi
    Push(c, 0x0u);  // 00445BFD push 0x00
    Push(c, 0x0u);  // 00445BFF push 0x00
    Push(c, 0x0u);  // 00445C01 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00445C09);  // 00445C03 call [0x0092216C]
    c.eax = R32(c.esp + 0x3Cu);  // 00445C09 mov eax, [esp+0x3C]
    c.esp = c.esp + 0x18u;  // 00445C0D add esp, 0x18
    ua = c.eax;
    W8(c.esp + 0x98u, uint8_t(0x0u));  // 00445C12 mov byte ptr [esp+0x98], 0x00
    if (ua != 0) {  // 00445C1A jz 0x00445C25
        Push(c, c.eax);  // 00445C1C push eax
        CallAt(c, 0x002F5E10, 0x00445C22);  // 00445C1D call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00445C22 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x30u);  // 00445C25 mov eax, [esp+0x30]
    ua = c.eax;
    W32(c.esp + 0x98u, 0xFFFFFFFFu);  // 00445C2B mov dword ptr [esp+0x98], 0xFFFFFFFF
    if (ua != 0) {  // 00445C36 jz 0x00445C41
        Push(c, c.eax);  // 00445C38 push eax
        CallAt(c, 0x002F5E10, 0x00445C3E);  // 00445C39 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00445C3E add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x90u);  // 00445C41 mov ecx, [esp+0x90]
    c.edi = Pop(c);  // 00445C48 pop edi
    c.esi = Pop(c);  // 00445C49 pop esi
    c.ebp = Pop(c);  // 00445C4A pop ebp
    W32(c.fs_base, c.ecx);  // 00445C4B mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00445C52 pop ebx
    c.esp = c.esp + 0x8Cu;  // 00445C53 add esp, 0x8C
    return Ret(c);  // 00445C59 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00444FC0) { decomp::BroLvl_prologue_Event5Bombers(ctx); }
