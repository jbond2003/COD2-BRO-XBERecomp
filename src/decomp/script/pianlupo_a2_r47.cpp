// script / PIANLUPO mission section, agent 2 round 47: pianlupo level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_pianlupo_ScrIface_Jump9E8_ScriptKeyTable_Find_fire_ready (00643990): calls ScrIface_Jump9E8, ScriptKeyTable_Find, Scr_Wait, Scr_StartThread_ent_str_PROLOGUE ("fire_ready", "fire"), the script interface's GScr_GetCurrentZoneId, the script interface's ScrHudElem_Set_14, the script interface's ScrHudElem_Set_18, the script interface's ScrHudElem_SetFloat_0c, the script interface's ScrHudElem_SetAlpha, the script interface's ScrHudElem_Set_04, the script interface's ScrHudElem_Set_08, the script interface's ScrHudElem_SetColorByte0, the script interface's ScrHudElem_SetColorByte1, the script interface's ScrHudElem_SetColorByte2, the script interface's GScr_HudSetShader ("fieldglasses_reticle"); in an SEH frame, its script strings released
void BroLvl_pianlupo_ScrIface_Jump9E8_ScriptKeyTable_Find_fire_ready(X86Context& c) {
    c.eax = R32(c.fs_base);  // 00643990 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00643996 push 0xFFFFFFFF
    Push(c, 0x3572CBu);  // 00643998 push 0x3572CB
    Push(c, c.eax);  // 0064399D push eax
    c.eax = R32(0x921F04u);  // 0064399E mov eax, [0x00921F04]
    W32(c.fs_base, c.esp);  // 006439A3 mov fs:[0x00000000], esp
    c.ecx = R32(c.eax + 0x4u);  // 006439AA mov ecx, [eax+0x04]
    c.esp = c.esp - 0xCu;  // 006439AD sub esp, 0x0C
    Push(c, c.esi);  // 006439B0 push esi
    Push(c, c.ecx);  // 006439B1 push ecx
    CallAt(c, 0x0011DB20, 0x006439B7);  // 006439B2 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006439B7 add esp, 0x04
    if (c.eax == 0) {  // 006439BC jnz 0x006439C3
        c.eax = 0x922E94u;  // 006439BE mov eax, 0x922E94
    }
    Push(c, 0x11452C7u);  // 006439C3 push 0x11452C7
    c.ecx = c.eax;  // 006439C8 mov ecx, eax
    CallAt(c, 0x0011DB70, 0x006439CF);  // 006439CA call 0x0011DB70
    if (c.eax != 0) {  // 006439D1 jz 0x006439D7
        SetLow8(c.eax, uint32_t(R8(c.eax)));  // 006439D3 mov al, byte ptr [eax]
        goto loc_006439DC;  // 006439D5 jmp 0x006439DC
    }
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 006439D7 mov al, byte ptr [0x00922ED0]
loc_006439DC:
    if ((c.eax & 0xFF) == 0) {  // 006439DE jnz 0x006439ED
        Push(c, 0x3F000000u);  // 006439E0 push 0x3F000000
        CallAt(c, 0x0011E4F0, 0x006439EA);  // 006439E5 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 006439EA add esp, 0x04
    }
    c.ecx = R32(0x921F04u);  // 006439ED mov ecx, [0x00921F04]
    Push(c, 0x812428u);  // 006439F3 push 0x812428
    c.ecx = c.ecx + 0x88Cu;  // 006439F8 add ecx, 0x88C
    CallAt(c, 0x0011DD20, 0x00643A03);  // 006439FE call 0x0011DD20
    c.eax = R32(0x921F04u);  // 00643A03 mov eax, [0x00921F04]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x884u)));  // 00643A08 mov cl, byte ptr [eax+0x884]
    if ((c.ecx & 0xFF) == 0) goto loc_00643B99;  // 00643A10 jz 0x00643B99
    Push(c, 0x82C09Cu);  // 00643A16 push 0x82C09C
    c.ecx = c.esp + 0xCu;  // 00643A1B lea ecx, [esp+0x0C]
    c.esi = c.eax + 0x4u;  // 00643A1F lea esi, [eax+0x04]
    CallAt(c, 0x0011EB50, 0x00643A27);  // 00643A22 call 0x0011EB50
    c.edx = R32(c.esi);  // 00643A27 mov edx, [esi]
    Push(c, c.eax);  // 00643A29 push eax
    Push(c, c.ecx);  // 00643A2A push ecx
    c.eax = c.esp;  // 00643A2B mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00643A2D mov [esp+0x14], esp
    Push(c, 0x642B90u);  // 00643A31 push 0x642B90
    Push(c, 0x0u);  // 00643A36 push 0x00
    Push(c, 0x0u);  // 00643A38 push 0x00
    Push(c, 0x0u);  // 00643A3A push 0x00
    Push(c, 0x0u);  // 00643A3C push 0x00
    W32(c.esp + 0x34u, 0x0u);  // 00643A3E mov dword ptr [esp+0x34], 0x00
    W32(c.eax, c.edx);  // 00643A46 mov [eax], edx
    CallAt(c, 0x0045A7C0, 0x00643A4D);  // 00643A48 call 0x0045A7C0
    c.esi = c.esi | 0xFFFFFFFFu;  // 00643A4D or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x1Cu;  // 00643A50 add esp, 0x1C
    c.ecx = c.esp + 0x8u;  // 00643A53 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, c.esi);  // 00643A57 mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x00643A60);  // 00643A5B call 0x0011D640
    c.eax = R32(0x921F04u);  // 00643A60 mov eax, [0x00921F04]
    if (R32(c.eax + 0x9A4u) != c.esi) goto loc_00643B99;  // 00643A6B jnz 0x00643B99
    c.ecx = c.esp + 0xCu;  // 00643A71 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00643A75 push ecx
    CallAt(c, R32(0x92248Cu), 0x00643A7C);  // 00643A76 call [0x0092248C]
    c.eax = R32(c.eax);  // 00643A7C mov eax, [eax]
    c.edx = R32(0x921F04u);  // 00643A7E mov edx, [0x00921F04]
    W32(c.edx + 0x9A4u, c.eax);  // 00643A84 mov [edx+0x9A4], eax
    c.eax = R32(0x921F04u);  // 00643A8A mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x9A4u);  // 00643A8F mov ecx, [eax+0x9A4]
    Push(c, 0x1u);  // 00643A95 push 0x01
    Push(c, c.ecx);  // 00643A97 push ecx
    CallAt(c, R32(0x922A58u), 0x00643A9E);  // 00643A98 call [0x00922A58]
    c.edx = R32(0x921F04u);  // 00643A9E mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x9A4u);  // 00643AA4 mov eax, [edx+0x9A4]
    Push(c, 0x1u);  // 00643AAA push 0x01
    Push(c, c.eax);  // 00643AAC push eax
    CallAt(c, R32(0x922A60u), 0x00643AB3);  // 00643AAD call [0x00922A60]
    c.ecx = R32(0x921F04u);  // 00643AB3 mov ecx, [0x00921F04]
    c.edx = R32(c.ecx + 0x9A4u);  // 00643AB9 mov edx, [ecx+0x9A4]
    Push(c, 0x3F800000u);  // 00643ABF push 0x3F800000
    Push(c, c.edx);  // 00643AC4 push edx
    CallAt(c, R32(0x922A70u), 0x00643ACB);  // 00643AC5 call [0x00922A70]
    c.eax = R32(0x921F04u);  // 00643ACB mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x9A4u);  // 00643AD0 mov ecx, [eax+0x9A4]
    Push(c, 0xFFu);  // 00643AD6 push 0xFF
    Push(c, c.ecx);  // 00643ADB push ecx
    CallAt(c, R32(0x922A78u), 0x00643AE2);  // 00643ADC call [0x00922A78]
    c.edx = R32(0x921F04u);  // 00643AE2 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x9A4u);  // 00643AE8 mov eax, [edx+0x9A4]
    Push(c, 0x140u);  // 00643AEE push 0x140
    Push(c, c.eax);  // 00643AF3 push eax
    CallAt(c, R32(0x922A48u), 0x00643AFA);  // 00643AF4 call [0x00922A48]
    c.ecx = R32(0x921F04u);  // 00643AFA mov ecx, [0x00921F04]
    c.edx = R32(c.ecx + 0x9A4u);  // 00643B00 mov edx, [ecx+0x9A4]
    Push(c, 0xF0u);  // 00643B06 push 0xF0
    Push(c, c.edx);  // 00643B0B push edx
    CallAt(c, R32(0x922A50u), 0x00643B12);  // 00643B0C call [0x00922A50]
    c.eax = R32(0x921F04u);  // 00643B12 mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x9A4u);  // 00643B17 mov ecx, [eax+0x9A4]
    Push(c, 0xFFu);  // 00643B1D push 0xFF
    Push(c, c.ecx);  // 00643B22 push ecx
    CallAt(c, R32(0x922A80u), 0x00643B29);  // 00643B23 call [0x00922A80]
    c.edx = R32(0x921F04u);  // 00643B29 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x9A4u);  // 00643B2F mov eax, [edx+0x9A4]
    Push(c, 0x0u);  // 00643B35 push 0x00
    Push(c, c.eax);  // 00643B37 push eax
    CallAt(c, R32(0x922A88u), 0x00643B3E);  // 00643B38 call [0x00922A88]
    c.ecx = R32(0x921F04u);  // 00643B3E mov ecx, [0x00921F04]
    c.edx = R32(c.ecx + 0x9A4u);  // 00643B44 mov edx, [ecx+0x9A4]
    c.esp = c.esp + 0x44u;  // 00643B4A add esp, 0x44
    Push(c, 0x0u);  // 00643B4D push 0x00
    Push(c, c.edx);  // 00643B4F push edx
    CallAt(c, R32(0x922A90u), 0x00643B56);  // 00643B50 call [0x00922A90]
    c.esp = c.esp + 0x8u;  // 00643B56 add esp, 0x08
    Push(c, 0x812410u);  // 00643B59 push 0x812410
    c.ecx = c.esp + 0x8u;  // 00643B5E lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00643B67);  // 00643B62 call 0x0011EB50
    c.eax = R32(0x921F04u);  // 00643B67 mov eax, [0x00921F04]
    Push(c, 0x60u);  // 00643B6C push 0x60
    Push(c, 0x60u);  // 00643B6E push 0x60
    c.ecx = c.esp + 0xCu;  // 00643B70 lea ecx, [esp+0x0C]
    c.eax = c.eax + 0x9A4u;  // 00643B74 add eax, 0x9A4
    Push(c, c.ecx);  // 00643B79 push ecx
    Push(c, c.eax);  // 00643B7A push eax
    W32(c.esp + 0x28u, 0x1u);  // 00643B7B mov dword ptr [esp+0x28], 0x01
    CallAt(c, R32(0x9228ECu), 0x00643B89);  // 00643B83 call [0x009228EC]
    c.esp = c.esp + 0x10u;  // 00643B89 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 00643B8C lea ecx, [esp+0x04]
    W32(c.esp + 0x18u, c.esi);  // 00643B90 mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x00643B99);  // 00643B94 call 0x0011D640
loc_00643B99:
    c.ecx = R32(c.esp + 0x10u);  // 00643B99 mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 00643B9D mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00643BA4 pop esi
    c.esp = c.esp + 0x18u;  // 00643BA5 add esp, 0x18
    return Ret(c);  // 00643BA8 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00643990) { decomp::BroLvl_pianlupo_ScrIface_Jump9E8_ScriptKeyTable_Find_fire_ready(ctx); }
