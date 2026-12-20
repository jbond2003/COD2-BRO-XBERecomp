// script / PIANLUPO mission section, agent 1 round 74: pianlupo level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;
inline uint32_t LahfOf(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}
inline bool EvenParity(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}

// BroLvl_piano_lupo_WaitExact_603D20 (00603D20): a piece of FUN_00603ba0 (+0x180); the texts BG_MX_PIA_RailStart, BG_Piano_Ext_1; calls ScriptString_FromText, BroScr_MusicStopThenPlay, ScriptString_Release, Scr_WaitExact; an SEH frame
void BroLvl_piano_lupo_WaitExact_603D20(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00603D20 push 0xFFFFFFFF
    Push(c, 0x353070u);  // 00603D22 push 0x353070
    c.eax = R32(c.fs_base);  // 00603D27 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00603D2D push eax
    W32(c.fs_base, c.esp);  // 00603D2E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00603D35 sub esp, 0x08
    Push(c, 0x80DE0Cu);  // 00603D38 push 0x80DE0C
    c.ecx = c.esp + 0x4u;  // 00603D3D lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x00603D46);  // 00603D41 call 0x0011EB50
    c.eax = c.esp;  // 00603D46 lea eax, [esp]
    Push(c, c.eax);  // 00603D49 push eax
    W32(c.esp + 0x14u, 0x0u);  // 00603D4A mov dword ptr [esp+0x14], 0x00
    CallAt(c, 0x00182650, 0x00603D57);  // 00603D52 call 0x00182650
    c.esp = c.esp + 0x4u;  // 00603D57 add esp, 0x04
    c.ecx = c.esp;  // 00603D5A lea ecx, [esp]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 00603D5D mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00603D6A);  // 00603D65 call 0x0011D640
    Push(c, 0x42500000u);  // 00603D6A push 0x42500000
    CallAt(c, 0x0011E4B0, 0x00603D74);  // 00603D6F call 0x0011E4B0
    c.esp = c.esp + 0x4u;  // 00603D74 add esp, 0x04
    Push(c, 0x80DDFCu);  // 00603D77 push 0x80DDFC
    c.ecx = c.esp + 0x8u;  // 00603D7C lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00603D85);  // 00603D80 call 0x0011EB50
    c.ecx = c.esp + 0x4u;  // 00603D85 lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 00603D89 push ecx
    W32(c.esp + 0x14u, 0x1u);  // 00603D8A mov dword ptr [esp+0x14], 0x01
    CallAt(c, 0x00182650, 0x00603D97);  // 00603D92 call 0x00182650
    c.esp = c.esp + 0x4u;  // 00603D97 add esp, 0x04
    c.ecx = c.esp + 0x4u;  // 00603D9A lea ecx, [esp+0x04]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 00603D9E mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00603DAB);  // 00603DA6 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 00603DAB mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 00603DAF mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 00603DB6 add esp, 0x14
    return Ret(c);  // 00603DB9 ret
}

// BroLvl_piano_lupo__event4_wall_up_WaitLoop_60D6AA (0060D6AA): a piece of Bro_piano_lupo__event4_wall_up (+0x1BA); calls Scr_Wait; the script interface's 0x922B20, 0x9224A4, 0x9224A8; a loop; no return of its own (runs on or jumps on)
void BroLvl_piano_lupo__event4_wall_up_WaitLoop_60D6AA(X86Context& c) {
    float fa = 0, fb = 0;
    c.ebx = c.ebx;  // 0060D6AA lea ebx, [ebx]
loc_0060D6B0:
    c.eax = R32(0x921F18u);  // 0060D6B0 mov eax, [0x00921F18]
    Push(c, c.eax);  // 0060D6B5 push eax
    c.ecx = c.esp + 0x24u;  // 0060D6B6 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0060D6BA push ecx
    CallAt(c, R32(0x922B20u), 0x0060D6C1);  // 0060D6BB call [0x00922B20]
    c.edx = R32(c.eax);  // 0060D6C1 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0060D6C3 mov ecx, [eax+0x04]
    LoadSS(c, 0, R32(0x83F240u));  // 0060D6C6 movss xmm0, dword ptr [0x0083F240]
    W32(c.esp + 0x10u, c.edx);  // 0060D6CE mov [esp+0x10], edx
    c.edx = R32(c.eax + 0x8u);  // 0060D6D2 mov edx, [eax+0x08]
    c.esp = c.esp + 0x8u;  // 0060D6D5 add esp, 0x08
    fa = c.xmm[0].f[0]; fb = F(c.esp + 0x8u);
    W32(c.esp + 0xCu, c.ecx);  // 0060D6DD mov [esp+0x0C], ecx
    W32(c.esp + 0x10u, c.edx);  // 0060D6E1 mov [esp+0x10], edx
    if (!(fa > fb)) goto loc_0060D73F;  // 0060D6E5 jbe 0x0060D73F
    c.eax = R32(0x921F18u);  // 0060D6E7 mov eax, [0x00921F18]
    Push(c, c.eax);  // 0060D6EC push eax
    c.ecx = c.esp + 0x30u;  // 0060D6ED lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0060D6F1 push ecx
    CallAt(c, R32(0x922B20u), 0x0060D6F8);  // 0060D6F2 call [0x00922B20]
    c.edx = R32(c.eax);  // 0060D6F8 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0060D6FA mov ecx, [eax+0x04]
    W32(c.esp + 0x1Cu, c.edx);  // 0060D6FD mov [esp+0x1C], edx
    c.edx = R32(c.eax + 0x8u);  // 0060D701 mov edx, [eax+0x08]
    W32(c.esp + 0x20u, c.ecx);  // 0060D704 mov [esp+0x20], ecx
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 0060D708 movss xmm0, dword ptr [esp+0x20]
    c.esp = c.esp + 0x8u;  // 0060D70E add esp, 0x08
    fa = c.xmm[0].f[0]; fb = F(0x80EA54u);
    W32(c.esp + 0x1Cu, c.edx);  // 0060D718 mov [esp+0x1C], edx
    if (!(fa > fb)) goto loc_0060D73F;  // 0060D71C jbe 0x0060D73F
    Push(c, 0xBF800000u);  // 0060D71E push 0xBF800000
    Push(c, c.esi);  // 0060D723 push esi
    CallAt(c, R32(0x9224A4u), 0x0060D72A);  // 0060D724 call [0x009224A4]
    c.esp = c.esp + 0x8u;  // 0060D72A add esp, 0x08
    Push(c, 0x3E800000u);  // 0060D72D push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x0060D737);  // 0060D732 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0060D737 add esp, 0x04
    goto loc_0060D6B0;  // 0060D73A jmp 0x0060D6B0
loc_0060D73F:
    Push(c, c.esi);  // 0060D73F push esi
    CallAt(c, R32(0x9224A8u), 0x0060D746);  // 0060D740 call [0x009224A8]
    c.esp = c.esp + 0x4u;  // 0060D746 add esp, 0x04
    Push(c, 0x3E800000u);  // 0060D749 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x0060D753);  // 0060D74E call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0060D753 add esp, 0x04
    goto loc_0060D6B0;  // 0060D756 jmp 0x0060D6B0
}

// BroLvl_piano_lupo_Wait_60F230 (0060F230): calls Scr_Wait; the script interface's 0x922188, 0x922CC4, 0x922CBC, 0x922DF4, 0x922D0C, 0x922D24, 0x922D14, 0x9223A0
void BroLvl_piano_lupo_Wait_60F230(X86Context& c) {
    Push(c, c.esi);  // 0060F230 push esi
    c.esi = R32(c.esp + 0x8u);  // 0060F231 mov esi, [esp+0x08]
    Push(c, 0x6730AE8u);  // 0060F235 push 0x6730AE8
    Push(c, c.esi);  // 0060F23A push esi
    CallAt(c, R32(0x922188u), 0x0060F241);  // 0060F23B call [0x00922188]
    Push(c, 0x40800000u);  // 0060F241 push 0x40800000
    Push(c, c.esi);  // 0060F246 push esi
    CallAt(c, R32(0x922CC4u), 0x0060F24D);  // 0060F247 call [0x00922CC4]
    Push(c, 0x40800000u);  // 0060F24D push 0x40800000
    Push(c, c.esi);  // 0060F252 push esi
    CallAt(c, R32(0x922CBCu), 0x0060F259);  // 0060F253 call [0x00922CBC]
    Push(c, 0x40800000u);  // 0060F259 push 0x40800000
    Push(c, c.esi);  // 0060F25E push esi
    CallAt(c, R32(0x922DF4u), 0x0060F265);  // 0060F25F call [0x00922DF4]
    Push(c, 0x47C35000u);  // 0060F265 push 0x47C35000
    Push(c, c.esi);  // 0060F26A push esi
    CallAt(c, R32(0x922D0Cu), 0x0060F271);  // 0060F26B call [0x00922D0C]
    Push(c, 0x0u);  // 0060F271 push 0x00
    Push(c, c.esi);  // 0060F273 push esi
    CallAt(c, R32(0x922D24u), 0x0060F27A);  // 0060F274 call [0x00922D24]
    Push(c, 0x1u);  // 0060F27A push 0x01
    Push(c, c.esi);  // 0060F27C push esi
    CallAt(c, R32(0x922D14u), 0x0060F283);  // 0060F27D call [0x00922D14]
    Push(c, 0x0u);  // 0060F283 push 0x00
    Push(c, 0x0u);  // 0060F285 push 0x00
    Push(c, 0x1u);  // 0060F287 push 0x01
    Push(c, c.esi);  // 0060F289 push esi
    CallAt(c, R32(0x9223A0u), 0x0060F290);  // 0060F28A call [0x009223A0]
    c.esp = c.esp + 0x48u;  // 0060F290 add esp, 0x48
    Push(c, 0x41C80000u);  // 0060F293 push 0x41C80000
    CallAt(c, 0x0011E4F0, 0x0060F29D);  // 0060F298 call 0x0011E4F0
    Push(c, 0x0u);  // 0060F29D push 0x00
    Push(c, 0x0u);  // 0060F29F push 0x00
    Push(c, 0x0u);  // 0060F2A1 push 0x00
    Push(c, c.esi);  // 0060F2A3 push esi
    CallAt(c, R32(0x9223A0u), 0x0060F2AA);  // 0060F2A4 call [0x009223A0]
    Push(c, 0x40800000u);  // 0060F2AA push 0x40800000
    Push(c, c.esi);  // 0060F2AF push esi
    CallAt(c, R32(0x922DF4u), 0x0060F2B6);  // 0060F2B0 call [0x00922DF4]
    Push(c, 0x0u);  // 0060F2B6 push 0x00
    Push(c, c.esi);  // 0060F2B8 push esi
    CallAt(c, R32(0x922D14u), 0x0060F2BF);  // 0060F2B9 call [0x00922D14]
    c.esp = c.esp + 0x24u;  // 0060F2BF add esp, 0x24
    c.esi = Pop(c);  // 0060F2C2 pop esi
    return Ret(c);  // 0060F2C3 ret
}

// BroLvl_piano_lupo_Wait_611270 (00611270): the texts SQD_DEN_SIT_04_Halftrack, SQD_HAW_SIT_04_Halftrack; calls Scr_Wait, ScriptString_FromText, ScriptString_Release; the script interface's 0x92220C; an SEH frame
void BroLvl_piano_lupo_Wait_611270(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00611270 push 0xFFFFFFFF
    Push(c, 0x353F2Au);  // 00611272 push 0x353F2A
    c.eax = R32(c.fs_base);  // 00611277 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0061127D push eax
    W32(c.fs_base, c.esp);  // 0061127E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00611285 push ecx
    Push(c, 0x3FC00000u);  // 00611286 push 0x3FC00000
    CallAt(c, 0x0011E4F0, 0x00611290);  // 0061128B call 0x0011E4F0
    c.eax = R32(c.esp + 0x1Cu);  // 00611290 mov eax, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 00611294 add esp, 0x04
    if (c.eax == 0x1u) {  // 0061129A jnz 0x006112D3
        Push(c, 0x80EF78u);  // 0061129C push 0x80EF78
        c.ecx = c.esp + 0x1Cu;  // 006112A1 lea ecx, [esp+0x1C]
        CallAt(c, 0x0011EB50, 0x006112AA);  // 006112A5 call 0x0011EB50
        c.eax = R32(0x921F04u);  // 006112AA mov eax, [0x00921F04]
        c.eax = R32(c.eax + 0x960u);  // 006112AF mov eax, [eax+0x960]
        Push(c, 0x0u);  // 006112B5 push 0x00
        Push(c, 0x0u);  // 006112B7 push 0x00
        c.ecx = c.esp + 0x20u;  // 006112B9 lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 006112BD push ecx
        Push(c, c.eax);  // 006112BE push eax
        W32(c.esp + 0x1Cu, 0x0u);  // 006112BF mov dword ptr [esp+0x1C], 0x00
        CallAt(c, R32(0x92220Cu), 0x006112CD);  // 006112C7 call [0x0092220C]
        c.ecx = c.esp + 0x28u;  // 006112CD lea ecx, [esp+0x28]
        goto loc_00611309;  // 006112D1 jmp 0x00611309
    }
    Push(c, 0x808818u);  // 006112D3 push 0x808818
    c.ecx = c.esp + 0x4u;  // 006112D8 lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x006112E1);  // 006112DC call 0x0011EB50
    c.edx = R32(0x921F04u);  // 006112E1 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x880u);  // 006112E7 mov eax, [edx+0x880]
    Push(c, 0x0u);  // 006112ED push 0x00
    Push(c, 0x0u);  // 006112EF push 0x00
    c.ecx = c.esp + 0x8u;  // 006112F1 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 006112F5 push ecx
    Push(c, c.eax);  // 006112F6 push eax
    W32(c.esp + 0x1Cu, 0x1u);  // 006112F7 mov dword ptr [esp+0x1C], 0x01
    CallAt(c, R32(0x92220Cu), 0x00611305);  // 006112FF call [0x0092220C]
    c.ecx = c.esp + 0x10u;  // 00611305 lea ecx, [esp+0x10]
loc_00611309:
    c.esp = c.esp + 0x10u;  // 00611309 add esp, 0x10
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 0061130C mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00611319);  // 00611314 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 00611319 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0061131D mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00611324 add esp, 0x10
    return Ret(c);  // 00611327 ret
}

// BroLvl_piano_lupo_Wait_612030 (00612030): a piece of FUN_00611f10 (+0x120); calls Scr_Wait; the script interface's 0x922210, 0x922D10, 0x922D14
void BroLvl_piano_lupo_Wait_612030(X86Context& c) {
    c.ecx = R32(c.esp + 0xCu);  // 00612030 mov ecx, [esp+0x0C]
    W32(c.esp + 0xCu, c.ecx);  // 00612034 mov [esp+0x0C], ecx
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 00612038 movss xmm0, dword ptr [esp+0x0C]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 00612045 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00612049 jnp 0x00612054
        Push(c, c.ecx);  // 0061204B push ecx
        CallAt(c, 0x0011E4F0, 0x00612051);  // 0061204C call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 00612051 add esp, 0x04
    }
    Push(c, c.esi);  // 00612054 push esi
    c.esi = R32(c.esp + 0x8u);  // 00612055 mov esi, [esp+0x08]
    Push(c, c.esi);  // 00612059 push esi
    CallAt(c, R32(0x922210u), 0x00612060);  // 0061205A call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00612060 add esp, 0x04
    if (c.eax == 0) goto loc_006120AA;  // 00612065 jz 0x006120AA
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xCu)));  // 00612067 mov al, byte ptr [esp+0x0C]
    if ((c.eax & 0xFF) == 0x1u) {  // 0061206D jnz 0x0061208C
        Push(c, c.esi);  // 0061206F push esi
        CallAt(c, R32(0x922D10u), 0x00612076);  // 00612070 call [0x00922D10]
        c.esp = c.esp + 0x4u;  // 00612076 add esp, 0x04
        if (c.eax == 0x1u) goto loc_006120AA;  // 0061207C jz 0x006120AA
        Push(c, 0x1u);  // 0061207E push 0x01
        Push(c, c.esi);  // 00612080 push esi
        CallAt(c, R32(0x922D14u), 0x00612087);  // 00612081 call [0x00922D14]
        c.esp = c.esp + 0x8u;  // 00612087 add esp, 0x08
        c.esi = Pop(c);  // 0061208A pop esi
        return Ret(c);  // 0061208B ret
    }
    if ((c.eax & 0xFF) != 0) goto loc_006120AA;  // 0061208E jnz 0x006120AA
    Push(c, c.esi);  // 00612090 push esi
    CallAt(c, R32(0x922D10u), 0x00612097);  // 00612091 call [0x00922D10]
    c.esp = c.esp + 0x4u;  // 00612097 add esp, 0x04
    if (c.eax == 0) goto loc_006120AA;  // 0061209C jz 0x006120AA
    Push(c, 0x0u);  // 0061209E push 0x00
    Push(c, c.esi);  // 006120A0 push esi
    CallAt(c, R32(0x922D14u), 0x006120A7);  // 006120A1 call [0x00922D14]
    c.esp = c.esp + 0x8u;  // 006120A7 add esp, 0x08
loc_006120AA:
    c.esi = Pop(c);  // 006120AA pop esi
    return Ret(c);  // 006120AB ret
}

// BroLvl_piano_lupo__event5_bazooka_guy_RunOn_61FEF0 (0061FEF0): a piece of Bro_piano_lupo__event5_bazooka_guy (+0x3A0); calls Scr_WaitTillOutput2_PROLOGUE; the script interface's 0x922188, 0x922B90, 0x922B94
void BroLvl_piano_lupo__event5_bazooka_guy_RunOn_61FEF0(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 0061FEF0 push ecx
    c.eax = R32(0x921F04u);  // 0061FEF1 mov eax, [0x00921F04]
    ua = c.eax;
    Push(c, c.esi);  // 0061FEF8 push esi
    Push(c, c.edi);  // 0061FEF9 push edi
    if (ua != 0) {  // 0061FEFA jz 0x0061FF01
        c.eax = c.eax + 0x4u;  // 0061FEFC add eax, 0x04
        goto loc_0061FF03;  // 0061FEFF jmp 0x0061FF03
    }
    c.eax = 0u;  // 0061FF01 xor eax, eax
loc_0061FF03:
    c.eax = R32(c.eax);  // 0061FF03 mov eax, [eax]
    Push(c, 0xDFC7F884u);  // 0061FF05 push 0xDFC7F884
    Push(c, c.eax);  // 0061FF0A push eax
    CallAt(c, R32(0x922188u), 0x0061FF11);  // 0061FF0B call [0x00922188]
    c.esi = R32(c.esp + 0x18u);  // 0061FF11 mov esi, [esp+0x18]
    Push(c, c.esi);  // 0061FF15 push esi
    CallAt(c, R32(0x922B90u), 0x0061FF1C);  // 0061FF16 call [0x00922B90]
    c.esp = c.esp + 0xCu;  // 0061FF1C add esp, 0x0C
    c.edi = c.eax;  // 0061FF1F mov edi, eax
    c.eax = R32(0x922EC0u);  // 0061FF21 mov eax, [0x00922EC0]
    c.ecx = c.esp + 0x10u;  // 0061FF26 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0061FF2A push ecx
    W32(c.esp + 0xCu, c.eax);  // 0061FF2B mov [esp+0x0C], eax
    c.edx = c.esp + 0xCu;  // 0061FF2F lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0061FF33 push edx
    c.eax = 0xCE270885u;  // 0061FF34 mov eax, 0xCE270885
    Push(c, c.eax);  // 0061FF39 push eax
    Push(c, c.ecx);  // 0061FF3A push ecx
    c.eax = c.esp;  // 0061FF3B mov eax, esp
    W32(c.esp + 0x20u, 0x0u);  // 0061FF3D mov dword ptr [esp+0x20], 0x00
    W32(c.eax, c.esi);  // 0061FF45 mov [eax], esi
    CallAt(c, 0x0045CF40, 0x0061FF4C);  // 0061FF47 call 0x0045CF40
    c.ecx = R32(0x921F04u);  // 0061FF4C mov ecx, [0x00921F04]
    c.eax = R32(c.esp + 0x20u);  // 0061FF52 mov eax, [esp+0x20]
    c.edx = R32(c.ecx + 0x7F8u);  // 0061FF56 mov edx, [ecx+0x7F8]
    c.esp = c.esp + 0x10u;  // 0061FF5C add esp, 0x10
    if (c.eax != c.edx) {  // 0061FF61 jz 0x0061FF6E
        Push(c, c.edi);  // 0061FF63 push edi
        Push(c, c.esi);  // 0061FF64 push esi
        CallAt(c, R32(0x922B94u), 0x0061FF6B);  // 0061FF65 call [0x00922B94]
        c.esp = c.esp + 0x8u;  // 0061FF6B add esp, 0x08
    }
    c.edi = Pop(c);  // 0061FF6E pop edi
    c.esi = Pop(c);  // 0061FF6F pop esi
    c.ecx = Pop(c);  // 0061FF70 pop ecx
    return Ret(c);  // 0061FF71 ret
}

// BroLvl_piano_lupo_WaitLoop_620D20 (00620D20): calls Scr_AddThreadImport, Scr_Wait; the script interface's 0x922188, 0x922D0C, 0x922DF4, 0x922710; a loop; no return of its own (runs on or jumps on)
void BroLvl_piano_lupo_WaitLoop_620D20(X86Context& c) {
    Push(c, c.esi);  // 00620D20 push esi
    c.esi = R32(c.esp + 0x8u);  // 00620D21 mov esi, [esp+0x08]
    Push(c, 0x6730AE8u);  // 00620D25 push 0x6730AE8
    Push(c, c.esi);  // 00620D2A push esi
    CallAt(c, R32(0x922188u), 0x00620D31);  // 00620D2B call [0x00922188]
    c.esp = c.esp + 0x4u;  // 00620D31 add esp, 0x04
    c.eax = c.esp;  // 00620D34 mov eax, esp
    Push(c, 0x60F230u);  // 00620D36 push 0x60F230
    Push(c, 0x0u);  // 00620D3B push 0x00
    Push(c, 0x0u);  // 00620D3D push 0x00
    Push(c, 0x0u);  // 00620D3F push 0x00
    Push(c, 0x0u);  // 00620D41 push 0x00
    W32(c.eax, c.esi);  // 00620D43 mov [eax], esi
    CallAt(c, 0x0011A910, 0x00620D4A);  // 00620D45 call 0x0011A910
    Push(c, 0x461C4000u);  // 00620D4A push 0x461C4000
    Push(c, c.esi);  // 00620D4F push esi
    CallAt(c, R32(0x922D0Cu), 0x00620D56);  // 00620D50 call [0x00922D0C]
    Push(c, 0x40800000u);  // 00620D56 push 0x40800000
    Push(c, c.esi);  // 00620D5B push esi
    CallAt(c, R32(0x922DF4u), 0x00620D62);  // 00620D5C call [0x00922DF4]
    Push(c, 0xC1165808u);  // 00620D62 push 0xC1165808
    Push(c, 0xC1165808u);  // 00620D67 push 0xC1165808
    Push(c, 0x70B89A4u);  // 00620D6C push 0x70B89A4
    Push(c, c.esi);  // 00620D71 push esi
    CallAt(c, R32(0x922710u), 0x00620D78);  // 00620D72 call [0x00922710]
    c.esp = c.esp + 0x38u;  // 00620D78 add esp, 0x38
    goto loc_00620D80;  // 00620D7B jmp 0x00620D80
loc_00620D80:
    Push(c, 0x40800000u);  // 00620D80 push 0x40800000
    Push(c, c.esi);  // 00620D85 push esi
    CallAt(c, R32(0x922DF4u), 0x00620D8C);  // 00620D86 call [0x00922DF4]
    Push(c, 0x3F000000u);  // 00620D8C push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x00620D96);  // 00620D91 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 00620D96 add esp, 0x0C
    goto loc_00620D80;  // 00620D99 jmp 0x00620D80
}

// BroLvl_piano_lupo_WaitTill_620DA0 (00620DA0): a piece of FUN_00620d20 (+0x80); the texts ev5_mg end; calls Scr_EndOnString, Scr_WaitTill, Scr_AddThreadImport
void BroLvl_piano_lupo_WaitTill_620DA0(X86Context& c) {
    c.eax = R32(0x921F04u);  // 00620DA0 mov eax, [0x00921F04]
    if (c.eax != 0) {  // 00620DA7 jz 0x00620DAE
        c.ecx = c.eax + 0x4u;  // 00620DA9 lea ecx, [eax+0x04]
        goto loc_00620DB0;  // 00620DAC jmp 0x00620DB0
    }
    c.ecx = 0u;  // 00620DAE xor ecx, ecx
loc_00620DB0:
    Push(c, 0x80ED04u);  // 00620DB0 push 0x80ED04
    Push(c, c.ecx);  // 00620DB5 push ecx
    c.ecx = R32(c.ecx);  // 00620DB6 mov ecx, [ecx]
    c.eax = c.esp;  // 00620DB8 mov eax, esp
    W32(c.eax, c.ecx);  // 00620DBA mov [eax], ecx
    CallAt(c, 0x0011D930, 0x00620DC1);  // 00620DBC call 0x0011D930
    c.edx = R32(c.esp + 0xCu);  // 00620DC1 mov edx, [esp+0x0C]
    c.esp = c.esp + 0x8u;  // 00620DC5 add esp, 0x08
    c.eax = 0x6730AE8u;  // 00620DC8 mov eax, 0x6730AE8
    Push(c, c.eax);  // 00620DCD push eax
    Push(c, c.ecx);  // 00620DCE push ecx
    c.eax = c.esp;  // 00620DCF mov eax, esp
    W32(c.eax, c.edx);  // 00620DD1 mov [eax], edx
    CallAt(c, 0x0011E570, 0x00620DD8);  // 00620DD3 call 0x0011E570
    c.eax = R32(0x921F04u);  // 00620DD8 mov eax, [0x00921F04]
    W32(c.eax + 0x91Cu, 0x4u);  // 00620DDD mov dword ptr [eax+0x91C], 0x04
    c.ecx = R32(0x921F04u);  // 00620DE7 mov ecx, [0x00921F04]
    c.esp = c.esp + 0x4u;  // 00620DED add esp, 0x04
    c.eax = c.esp;  // 00620DF0 mov eax, esp
    Push(c, 0x62BCE0u);  // 00620DF2 push 0x62BCE0
    Push(c, 0x0u);  // 00620DF7 push 0x00
    W8(c.ecx + 0x994u, uint8_t(0x0u));  // 00620DF9 mov byte ptr [ecx+0x994], 0x00
    c.edx = R32(0x921F04u);  // 00620E00 mov edx, [0x00921F04]
    c.ecx = R32(c.edx + 0x4u);  // 00620E06 mov ecx, [edx+0x04]
    Push(c, 0x0u);  // 00620E09 push 0x00
    Push(c, 0x0u);  // 00620E0B push 0x00
    Push(c, 0x0u);  // 00620E0D push 0x00
    W32(c.eax, c.ecx);  // 00620E0F mov [eax], ecx
    CallAt(c, 0x0011A910, 0x00620E16);  // 00620E11 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 00620E16 add esp, 0x18
    return Ret(c);  // 00620E19 ret
}

// BroLvl_piano_lupo_WaitLoop_621897 (00621897): a piece of FUN_00621860 (+0x37); the texts axis; calls ScriptString_FromText, ScriptString_Release, Scr_Wait, Scr_Free; the script interface's 0x9223D0; a loop
void BroLvl_piano_lupo_WaitLoop_621897(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp;  // 00621897 lea esp, [esp]
    c.edi = c.edi;  // 0062189E mov edi, edi
loc_006218A0:
    Push(c, 0x83208Cu);  // 006218A0 push 0x83208C
    c.ecx = c.esp + 0x2Cu;  // 006218A5 lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x006218AE);  // 006218A9 call 0x0011EB50
    c.eax = c.esp + 0x28u;  // 006218AE lea eax, [esp+0x28]
    Push(c, c.eax);  // 006218B2 push eax
    c.ecx = c.esp + 0x10u;  // 006218B3 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006218B7 push ecx
    W8(c.esp + 0x28u, uint8_t(0x1u));  // 006218B8 mov byte ptr [esp+0x28], 0x01
    CallAt(c, R32(0x9223D0u), 0x006218C3);  // 006218BD call [0x009223D0]
    c.esp = c.esp + 0x8u;  // 006218C3 add esp, 0x08
    c.ecx = c.esp + 0x28u;  // 006218C6 lea ecx, [esp+0x28]
    W8(c.esp + 0x20u, uint8_t(0x0u));  // 006218CA mov byte ptr [esp+0x20], 0x00
    CallAt(c, 0x0011D640, 0x006218D4);  // 006218CF call 0x0011D640
    if (int32_t(R32(c.esp + 0x14u)) > int32_t(c.esi)) {  // 006218D8 jle 0x006218EE
        Push(c, c.ecx);  // 006218DA push ecx
        c.xmm[0].f[0] = float(int32_t(c.edi));  // 006218DB cvtsi2ss xmm0, edi
        W32(c.esp, c.xmm[0].u[0]);  // 006218DF movss [esp], xmm0
        CallAt(c, 0x0011E4F0, 0x006218E9);  // 006218E4 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 006218E9 add esp, 0x04
        goto loc_006218A0;  // 006218EC jmp 0x006218A0
    }
    c.eax = R32(c.esp + 0xCu);  // 006218EE mov eax, [esp+0x0C]
    c.edi = Pop(c);  // 006218F2 pop edi
    c.esi = Pop(c);  // 006218F3 pop esi
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 006218F6 mov dword ptr [esp+0x18], 0xFFFFFFFF
    c.ebp = Pop(c);  // 006218FE pop ebp
    if (ua != ub) {  // 006218FF jz 0x0062190A
        Push(c, c.eax);  // 00621901 push eax
        CallAt(c, 0x002F5E10, 0x00621907);  // 00621902 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00621907 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0xCu);  // 0062190A mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 0062190E mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x18u;  // 00621915 add esp, 0x18
    return Ret(c);  // 00621918 ret
}

// BroLvl_piano_lupo_RunOn_626EC0 (00626EC0): calls ScriptString_Copy, FUN_00626dd0, ScriptString_Release; an SEH frame
void BroLvl_piano_lupo_RunOn_626EC0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00626EC0 push 0xFFFFFFFF
    Push(c, 0x35542Bu);  // 00626EC2 push 0x35542B
    c.eax = R32(c.fs_base);  // 00626EC7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00626ECD push eax
    W32(c.fs_base, c.esp);  // 00626ECE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00626ED5 push ecx
    c.eax = R32(0x922EA4u);  // 00626ED6 mov eax, [0x00922EA4]
    c.edx = R32(c.esp + 0x20u);  // 00626EDB mov edx, [esp+0x20]
    Push(c, c.eax);  // 00626EDF push eax
    Push(c, c.ecx);  // 00626EE0 push ecx
    c.ecx = R32(c.esp + 0x2Cu);  // 00626EE1 mov ecx, [esp+0x2C]
    c.eax = c.esp;  // 00626EE5 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 00626EE7 mov [esp+0x08], esp
    Push(c, c.edx);  // 00626EEB push edx
    Push(c, c.ecx);  // 00626EEC push ecx
    W32(c.eax, c.ecx);  // 00626EED mov [eax], ecx
    c.eax = c.esp + 0x2Cu;  // 00626EEF lea eax, [esp+0x2C]
    c.ecx = c.esp;  // 00626EF3 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 00626EF5 mov [esp+0x34], esp
    Push(c, c.eax);  // 00626EF9 push eax
    W32(c.esp + 0x20u, 0x0u);  // 00626EFA mov dword ptr [esp+0x20], 0x00
    CallAt(c, 0x0011D5E0, 0x00626F07);  // 00626F02 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x28u);  // 00626F07 mov ecx, [esp+0x28]
    c.edx = R32(c.esp + 0x24u);  // 00626F0B mov edx, [esp+0x24]
    Push(c, c.ecx);  // 00626F0F push ecx
    Push(c, c.ecx);  // 00626F10 push ecx
    c.eax = c.esp;  // 00626F11 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 00626F13 mov [esp+0x3C], esp
    W32(c.eax, c.edx);  // 00626F17 mov [eax], edx
    CallAt(c, 0x00626DD0, 0x00626F1E);  // 00626F19 call 0x00626DD0
    c.esp = c.esp + 0x18u;  // 00626F1E add esp, 0x18
    c.ecx = c.esp + 0x1Cu;  // 00626F21 lea ecx, [esp+0x1C]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 00626F25 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00626F32);  // 00626F2D call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 00626F32 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 00626F36 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00626F3D add esp, 0x10
    return Ret(c);  // 00626F40 ret
}

// BroLvl_piano_lupo_RunOn_627130 (00627130): calls ScriptString_Copy, FUN_00627030, ScriptString_Release; an SEH frame
void BroLvl_piano_lupo_RunOn_627130(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00627130 push 0xFFFFFFFF
    Push(c, 0x355469u);  // 00627132 push 0x355469
    c.eax = R32(c.fs_base);  // 00627137 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0062713D push eax
    W32(c.fs_base, c.esp);  // 0062713E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00627145 push ecx
    c.eax = R32(0x922EA4u);  // 00627146 mov eax, [0x00922EA4]
    c.edx = R32(c.esp + 0x20u);  // 0062714B mov edx, [esp+0x20]
    Push(c, c.eax);  // 0062714F push eax
    Push(c, c.ecx);  // 00627150 push ecx
    c.ecx = R32(c.esp + 0x2Cu);  // 00627151 mov ecx, [esp+0x2C]
    c.eax = c.esp;  // 00627155 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 00627157 mov [esp+0x08], esp
    Push(c, c.ecx);  // 0062715B push ecx
    W32(c.eax, c.ecx);  // 0062715C mov [eax], ecx
    c.eax = c.esp;  // 0062715E mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 00627160 mov [esp+0x30], esp
    Push(c, c.ecx);  // 00627164 push ecx
    W32(c.eax, c.edx);  // 00627165 mov [eax], edx
    c.eax = c.esp + 0x2Cu;  // 00627167 lea eax, [esp+0x2C]
    c.ecx = c.esp;  // 0062716B mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 0062716D mov [esp+0x34], esp
    Push(c, c.eax);  // 00627171 push eax
    W32(c.esp + 0x20u, 0x0u);  // 00627172 mov dword ptr [esp+0x20], 0x00
    CallAt(c, 0x0011D5E0, 0x0062717F);  // 0062717A call 0x0011D5E0
    c.ecx = R32(c.esp + 0x28u);  // 0062717F mov ecx, [esp+0x28]
    c.edx = R32(c.esp + 0x24u);  // 00627183 mov edx, [esp+0x24]
    Push(c, c.ecx);  // 00627187 push ecx
    Push(c, c.ecx);  // 00627188 push ecx
    c.eax = c.esp;  // 00627189 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 0062718B mov [esp+0x3C], esp
    W32(c.eax, c.edx);  // 0062718F mov [eax], edx
    CallAt(c, 0x00627030, 0x00627196);  // 00627191 call 0x00627030
    c.esp = c.esp + 0x18u;  // 00627196 add esp, 0x18
    c.ecx = c.esp + 0x1Cu;  // 00627199 lea ecx, [esp+0x1C]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 0062719D mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006271AA);  // 006271A5 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 006271AA mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 006271AE mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 006271B5 add esp, 0x10
    return Ret(c);  // 006271B8 ret
}

// BroLvl_piano_lupo_SetupSquad_WaitTill_628040 (00628040): a piece of BroLvl_piano_lupo_SetupSquad (+0x4D0); calls FUN_00627ab0, Scr_WaitTill, Scr_WaitExact, Scr_AddThreadImport
void BroLvl_piano_lupo_SetupSquad_WaitTill_628040(X86Context& c) {
    Push(c, c.ecx);  // 00628040 push ecx
    c.eax = c.esp;  // 00628041 mov eax, esp
    W32(c.eax, 0x1u);  // 00628043 mov dword ptr [eax], 0x01
    CallAt(c, 0x00627AB0, 0x0062804E);  // 00628049 call 0x00627AB0
    c.eax = R32(0x921F04u);  // 0062804E mov eax, [0x00921F04]
    c.esp = c.esp + 0x4u;  // 00628053 add esp, 0x04
    if (c.eax != 0) {  // 00628058 jz 0x0062805F
        c.ecx = c.eax + 0x4u;  // 0062805A lea ecx, [eax+0x04]
        goto loc_00628061;  // 0062805D jmp 0x00628061
    }
    c.ecx = 0u;  // 0062805F xor ecx, ecx
loc_00628061:
    c.eax = 0x95AF6204u;  // 00628061 mov eax, 0x95AF6204
    Push(c, c.eax);  // 00628066 push eax
    Push(c, c.ecx);  // 00628067 push ecx
    c.ecx = R32(c.ecx);  // 00628068 mov ecx, [ecx]
    c.eax = c.esp;  // 0062806A mov eax, esp
    W32(c.eax, c.ecx);  // 0062806C mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00628073);  // 0062806E call 0x0011E570
    Push(c, 0x40A00000u);  // 00628073 push 0x40A00000
    CallAt(c, 0x0011E4B0, 0x0062807D);  // 00628078 call 0x0011E4B0
    c.eax = R32(0x921F04u);  // 0062807D mov eax, [0x00921F04]
    c.esp = c.esp + 0xCu;  // 00628082 add esp, 0x0C
    if (c.eax != 0) {  // 00628087 jz 0x0062808E
        c.eax = c.eax + 0x4u;  // 00628089 add eax, 0x04
        goto loc_00628090;  // 0062808C jmp 0x00628090
    }
    c.eax = 0u;  // 0062808E xor eax, eax
loc_00628090:
    c.edx = R32(c.eax);  // 00628090 mov edx, [eax]
    Push(c, c.ecx);  // 00628092 push ecx
    c.ecx = c.esp;  // 00628093 mov ecx, esp
    Push(c, 0x603D20u);  // 00628095 push 0x603D20
    Push(c, 0x0u);  // 0062809A push 0x00
    Push(c, 0x0u);  // 0062809C push 0x00
    Push(c, 0x0u);  // 0062809E push 0x00
    Push(c, 0x0u);  // 006280A0 push 0x00
    W32(c.ecx, c.edx);  // 006280A2 mov [ecx], edx
    CallAt(c, 0x0011A910, 0x006280A9);  // 006280A4 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 006280A9 add esp, 0x18
    return Ret(c);  // 006280AC ret
}

// BroLvl_pianlupo_Wait_611760 (00611760): the texts death; calls Scr_EndOnString, Scr_Wait, ScriptString_Release; the script interface's 0x9221DC; an SEH frame (the same code as BroLvl_prologue_Wait_4207B0, 0x004207B0, of PROLOGUE)
void BroLvl_pianlupo_Wait_611760(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00611760 push 0xFFFFFFFF
    Push(c, 0x353F68u);  // 00611762 push 0x353F68
    c.eax = R32(c.fs_base);  // 00611767 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0061176D push eax
    W32(c.fs_base, c.esp);  // 0061176E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00611775 push ecx
    Push(c, c.esi);  // 00611776 push esi
    c.esi = R32(c.esp + 0x18u);  // 00611777 mov esi, [esp+0x18]
    Push(c, 0x831F60u);  // 0061177B push 0x831F60
    Push(c, c.ecx);  // 00611780 push ecx
    c.eax = c.esp;  // 00611781 mov eax, esp
    W32(c.esp + 0x18u, 0x0u);  // 00611783 mov dword ptr [esp+0x18], 0x00
    W32(c.esp + 0xCu, c.esp);  // 0061178B mov [esp+0x0C], esp
    W32(c.eax, c.esi);  // 0061178F mov [eax], esi
    CallAt(c, 0x0011D930, 0x00611796);  // 00611791 call 0x0011D930
    c.ecx = R32(c.esp + 0x28u);  // 00611796 mov ecx, [esp+0x28]
    c.esp = c.esp + 0x8u;  // 0061179A add esp, 0x08
    W32(c.esp + 0x18u, c.ecx);  // 0061179D mov [esp+0x18], ecx
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 006117A1 movss xmm0, dword ptr [esp+0x18]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 006117AE lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 006117B2 jnp 0x006117BD
        Push(c, c.ecx);  // 006117B4 push ecx
        CallAt(c, 0x0011E4F0, 0x006117BA);  // 006117B5 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 006117BA add esp, 0x04
    }
    Push(c, 0x0u);  // 006117BD push 0x00
    Push(c, 0x0u);  // 006117BF push 0x00
    Push(c, 0x0u);  // 006117C1 push 0x00
    c.eax = c.esp + 0x28u;  // 006117C3 lea eax, [esp+0x28]
    Push(c, c.eax);  // 006117C7 push eax
    Push(c, c.esi);  // 006117C8 push esi
    CallAt(c, R32(0x9221DCu), 0x006117CF);  // 006117C9 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006117CF add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 006117D2 lea ecx, [esp+0x1C]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 006117D6 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006117E3);  // 006117DE call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 006117E3 mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 006117E7 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006117EE pop esi
    c.esp = c.esp + 0x10u;  // 006117EF add esp, 0x10
    return Ret(c);  // 006117F2 ret
}

// BroLvl_pianlupo_RunOn_626C80 (00626C80): a piece of FUN_00430b00 (+0xA0); calls ScriptString_Copy, BroScr_AnimSingleAtNode, Scr_Free, ScriptString_Release; an SEH frame (the same code as BroLvl_prologue_RunOn_430BA0, 0x00430BA0, of PROLOGUE)
void BroLvl_pianlupo_RunOn_626C80(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00626C80 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00626C86 push 0xFFFFFFFF
    Push(c, 0x3553E5u);  // 00626C88 push 0x3553E5
    Push(c, c.eax);  // 00626C8D push eax
    W32(c.fs_base, c.esp);  // 00626C8E mov fs:[0x00000000], esp
    c.eax = R32(c.esp + 0x30u);  // 00626C95 mov eax, [esp+0x30]
    c.edx = R32(c.esp + 0x28u);  // 00626C99 mov edx, [esp+0x28]
    Push(c, c.eax);  // 00626C9D push eax
    Push(c, c.ecx);  // 00626C9E push ecx
    c.ecx = R32(c.esp + 0x34u);  // 00626C9F mov ecx, [esp+0x34]
    c.eax = c.esp;  // 00626CA3 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 00626CA5 mov [esp+0x38], esp
    Push(c, c.edx);  // 00626CA9 push edx
    Push(c, c.ecx);  // 00626CAA push ecx
    W32(c.eax, c.ecx);  // 00626CAB mov [eax], ecx
    c.eax = c.esp + 0x34u;  // 00626CAD lea eax, [esp+0x34]
    c.ecx = c.esp;  // 00626CB1 mov ecx, esp
    W32(c.esp + 0x40u, c.esp);  // 00626CB3 mov [esp+0x40], esp
    Push(c, c.eax);  // 00626CB7 push eax
    W32(c.esp + 0x1Cu, 0x1u);  // 00626CB8 mov dword ptr [esp+0x1C], 0x01
    CallAt(c, 0x0011D5E0, 0x00626CC5);  // 00626CC0 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x30u);  // 00626CC5 mov ecx, [esp+0x30]
    Push(c, c.ecx);  // 00626CC9 push ecx
    c.edx = c.esp + 0x28u;  // 00626CCA lea edx, [esp+0x28]
    Push(c, c.edx);  // 00626CCE push edx
    Push(c, c.ecx);  // 00626CCF push ecx
    c.ecx = R32(c.esp + 0x2Cu);  // 00626CD0 mov ecx, [esp+0x2C]
    c.eax = c.esp;  // 00626CD4 mov eax, esp
    W32(c.esp + 0x4Cu, c.esp);  // 00626CD6 mov [esp+0x4C], esp
    W32(c.eax, c.ecx);  // 00626CDA mov [eax], ecx
    CallAt(c, 0x001784C0, 0x00626CE1);  // 00626CDC call 0x001784C0
    c.eax = R32(c.esp + 0x30u);  // 00626CE1 mov eax, [esp+0x30]
    c.esp = c.esp + 0x1Cu;  // 00626CE5 add esp, 0x1C
    ua = c.eax;
    W8(c.esp + 0x8u, uint8_t(0x0u));  // 00626CEA mov byte ptr [esp+0x08], 0x00
    if (ua != 0) {  // 00626CEF jz 0x00626CFA
        Push(c, c.eax);  // 00626CF1 push eax
        CallAt(c, 0x002F5E10, 0x00626CF7);  // 00626CF2 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00626CF7 add esp, 0x04
    }
    c.ecx = c.esp + 0x24u;  // 00626CFA lea ecx, [esp+0x24]
    W32(c.esp + 0x8u, 0xFFFFFFFFu);  // 00626CFE mov dword ptr [esp+0x08], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00626D0B);  // 00626D06 call 0x0011D640
    c.ecx = R32(c.esp);  // 00626D0B mov ecx, [esp]
    W32(c.fs_base, c.ecx);  // 00626D0E mov fs:[0x00000000], ecx
    c.esp = c.esp + 0xCu;  // 00626D15 add esp, 0x0C
    return Ret(c);  // 00626D18 ret
}

// BroLvl_pianlupo_Scr_WaitTillOutput2_PIANLUPO_WaitTill_6609C0 (006609C0): calls Scr_WaitTill; the script interface's 0x9221B8; an SEH frame (the same code as BroLvl_prologue_Scr_WaitTillOutput2_PROLOGUE_WaitTill_45CF40, 0x0045CF40, of PROLOGUE)
void BroLvl_pianlupo_Scr_WaitTillOutput2_PIANLUPO_WaitTill_6609C0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006609C0 push 0xFFFFFFFF
    Push(c, 0x3587B8u);  // 006609C2 push 0x3587B8
    c.eax = R32(c.fs_base);  // 006609C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006609CD push eax
    W32(c.fs_base, c.esp);  // 006609CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 006609D5 sub esp, 0x14
    Push(c, c.ebx);  // 006609D8 push ebx
    c.ebx = R32(c.esp + 0x30u);  // 006609D9 mov ebx, [esp+0x30]
    c.eax = R32(c.ebx);  // 006609DD mov eax, [ebx]
    Push(c, c.ebp);  // 006609DF push ebp
    c.ebp = R32(c.esp + 0x38u);  // 006609E0 mov ebp, [esp+0x38]
    c.ecx = R32(c.ebp);  // 006609E4 mov ecx, [ebp]
    Push(c, c.esi);  // 006609E7 push esi
    Push(c, c.edi);  // 006609E8 push edi
    W32(c.esp + 0x10u, 0x80F00Cu);  // 006609E9 mov dword ptr [esp+0x10], 0x80F00C
    W32(c.esp + 0x1Cu, c.eax);  // 006609F1 mov [esp+0x1C], eax
    W32(c.esp + 0x20u, c.ecx);  // 006609F5 mov [esp+0x20], ecx
    c.esi = R32(c.esp + 0x38u);  // 006609F9 mov esi, [esp+0x38]
    c.edi = R32(c.esp + 0x34u);  // 006609FD mov edi, [esp+0x34]
    Push(c, c.esi);  // 00660A01 push esi
    Push(c, c.ecx);  // 00660A02 push ecx
    c.eax = c.esp;  // 00660A03 mov eax, esp
    W32(c.esp + 0x34u, 0x0u);  // 00660A05 mov dword ptr [esp+0x34], 0x00
    W32(c.esp + 0x44u, c.esp);  // 00660A0D mov [esp+0x44], esp
    W32(c.eax, c.edi);  // 00660A11 mov [eax], edi
    CallAt(c, 0x0011E570, 0x00660A18);  // 00660A13 call 0x0011E570
    c.edx = c.esp + 0x18u;  // 00660A18 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00660A1C push edx
    Push(c, c.esi);  // 00660A1D push esi
    Push(c, c.edi);  // 00660A1E push edi
    CallAt(c, R32(0x9221B8u), 0x00660A25);  // 00660A1F call [0x009221B8]
    c.esp = c.esp + 0x14u;  // 00660A25 add esp, 0x14
    if ((c.eax & 0xFF) != 0) {  // 00660A2A jz 0x00660A39
        c.eax = R32(c.esp + 0x1Cu);  // 00660A2C mov eax, [esp+0x1C]
        c.ecx = R32(c.esp + 0x20u);  // 00660A30 mov ecx, [esp+0x20]
        W32(c.ebx, c.eax);  // 00660A34 mov [ebx], eax
        W32(c.ebp, c.ecx);  // 00660A36 mov [ebp], ecx
    }
    c.ecx = R32(c.esp + 0x24u);  // 00660A39 mov ecx, [esp+0x24]
    c.edi = Pop(c);  // 00660A3D pop edi
    c.esi = Pop(c);  // 00660A3E pop esi
    c.ebp = Pop(c);  // 00660A3F pop ebp
    W32(c.fs_base, c.ecx);  // 00660A40 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00660A47 pop ebx
    c.esp = c.esp + 0x20u;  // 00660A48 add esp, 0x20
    return Ret(c);  // 00660A4B ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00603D20) { decomp::BroLvl_piano_lupo_WaitExact_603D20(ctx); }
DECOMP_FUNC(0060D6AA) { decomp::BroLvl_piano_lupo__event4_wall_up_WaitLoop_60D6AA(ctx); }
DECOMP_FUNC(0060F230) { decomp::BroLvl_piano_lupo_Wait_60F230(ctx); }
DECOMP_FUNC(00611270) { decomp::BroLvl_piano_lupo_Wait_611270(ctx); }
DECOMP_FUNC(00612030) { decomp::BroLvl_piano_lupo_Wait_612030(ctx); }
DECOMP_FUNC(0061FEF0) { decomp::BroLvl_piano_lupo__event5_bazooka_guy_RunOn_61FEF0(ctx); }
DECOMP_FUNC(00620D20) { decomp::BroLvl_piano_lupo_WaitLoop_620D20(ctx); }
DECOMP_FUNC(00620DA0) { decomp::BroLvl_piano_lupo_WaitTill_620DA0(ctx); }
DECOMP_FUNC(00621897) { decomp::BroLvl_piano_lupo_WaitLoop_621897(ctx); }
DECOMP_FUNC(00626EC0) { decomp::BroLvl_piano_lupo_RunOn_626EC0(ctx); }
DECOMP_FUNC(00627130) { decomp::BroLvl_piano_lupo_RunOn_627130(ctx); }
DECOMP_FUNC(00628040) { decomp::BroLvl_piano_lupo_SetupSquad_WaitTill_628040(ctx); }
DECOMP_FUNC(00611760) { decomp::BroLvl_pianlupo_Wait_611760(ctx); }
DECOMP_FUNC(00626C80) { decomp::BroLvl_pianlupo_RunOn_626C80(ctx); }
DECOMP_FUNC(006609C0) { decomp::BroLvl_pianlupo_Scr_WaitTillOutput2_PIANLUPO_WaitTill_6609C0(ctx); }
