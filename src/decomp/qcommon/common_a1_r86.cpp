// qcommon / common, agent 1 round 86: the game's main function, drafted by tools/decomp/draft.py and reviewed line by line against the
// game's listing (each line keeps the instruction it comes from): the same registers, pushes and return addresses as the
// game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// Sys_Main (00224B60): never returns: the allocator hooks set, the Live manager built on the stack, the launch data read (Sys_ReadLaunchInfo), the packs, sound device, shaders and frame memory sizes set up, cg_widescreen set by the display (0x902899), nglInit, the loading icon drawn for the first time, effects, small block pools and the animation managers (a 1 MB heap of their own) made, Com_Init on the launch data's command line, the exception filter set, the Live manager started with its layout file, and the Live feature a relaunch asked for (0x8DD128: 2 or 1) started; then the main loop: the pads, the Live engine's input given before and after Live_Frame (0x95F538), R_ResetRenderStates queued as a render callback and Com_Frame
void Sys_Main(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = 0x4618u;  // 00224B60 mov eax, 0x4618
    CallAt(c, 0x001F0FB0, 0x00224B6A);  // 00224B65 call 0x001F0FB0
    Push(c, c.ebx);  // 00224B6A push ebx
    Push(c, c.esi);  // 00224B6B push esi
    c.eax = c.esp + 0x10u;  // 00224B6C lea eax, [esp+0x10]
    Push(c, c.edi);  // 00224B70 push edi
    Push(c, c.eax);  // 00224B71 push eax
    W32(c.esp + 0x18u, 0x293080u);  // 00224B72 mov dword ptr [esp+0x18], 0x293080
    W32(c.esp + 0x1Cu, 0x2968E0u);  // 00224B7A mov dword ptr [esp+0x1C], 0x2968E0
    W32(c.esp + 0x20u, 0x296760u);  // 00224B82 mov dword ptr [esp+0x20], 0x296760
    W32(c.esp + 0x24u, 0x296770u);  // 00224B8A mov dword ptr [esp+0x24], 0x296770
    W32(c.esp + 0x28u, 0x296820u);  // 00224B92 mov dword ptr [esp+0x28], 0x296820
    W32(c.esp + 0x2Cu, 0x296780u);  // 00224B9A mov dword ptr [esp+0x2C], 0x296780
    CallAt(c, 0x000938F0, 0x00224BA7);  // 00224BA2 call 0x000938F0
    c.esp = c.esp + 0x4u;  // 00224BA7 add esp, 0x04
    c.eax = c.esp + 0x12Cu;  // 00224BAA lea eax, [esp+0x12C]
    CallAt(c, 0x00224920, 0x00224BB6);  // 00224BB1 call 0x00224920
    c.ecx = c.esp + 0x2Cu;  // 00224BB6 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 00224BBA push ecx
    CallAt(c, 0x002221B0, 0x00224BC0);  // 00224BBB call 0x002221B0
    Push(c, 0x0u);  // 00224BC0 push 0x00
    CallAt(c, 0x00042AC0, 0x00224BC7);  // 00224BC2 call 0x00042AC0
    CallAt(c, 0x0028C490, 0x00224BCC);  // 00224BC7 call 0x0028C490
    CallAt(c, 0x000CE070, 0x00224BD1);  // 00224BCC call 0x000CE070
    CallAt(c, 0x002B1CA0, 0x00224BD6);  // 00224BD1 call 0x002B1CA0
    CallAt(c, 0x00094160, 0x00224BDB);  // 00224BD6 call 0x00094160
    CallAt(c, 0x00045790, 0x00224BE0);  // 00224BDB call 0x00045790
    Push(c, 0x1u);  // 00224BE0 push 0x01
    Push(c, 0xC0000u);  // 00224BE2 push 0xC0000
    Push(c, 0x0u);  // 00224BE7 push 0x00
    CallAt(c, 0x000778B0, 0x00224BEE);  // 00224BE9 call 0x000778B0
    Push(c, 0x1u);  // 00224BEE push 0x01
    Push(c, 0x8000u);  // 00224BF0 push 0x8000
    Push(c, 0x1u);  // 00224BF5 push 0x01
    CallAt(c, 0x000778B0, 0x00224BFC);  // 00224BF7 call 0x000778B0
    Push(c, 0x1u);  // 00224BFC push 0x01
    Push(c, 0x20000u);  // 00224BFE push 0x20000
    Push(c, 0x3u);  // 00224C03 push 0x03
    CallAt(c, 0x000778B0, 0x00224C0A);  // 00224C05 call 0x000778B0
    Push(c, 0x1u);  // 00224C0A push 0x01
    Push(c, 0x10000u);  // 00224C0C push 0x10000
    Push(c, 0x2u);  // 00224C11 push 0x02
    CallAt(c, 0x000778B0, 0x00224C18);  // 00224C13 call 0x000778B0
    Push(c, 0x1u);  // 00224C18 push 0x01
    Push(c, 0x80000u);  // 00224C1A push 0x80000
    Push(c, 0x4u);  // 00224C1F push 0x04
    CallAt(c, 0x000778B0, 0x00224C26);  // 00224C21 call 0x000778B0
    c.esp = c.esp + 0x44u;  // 00224C26 add esp, 0x44
    Push(c, 0x2u);  // 00224C29 push 0x02
    CallAt(c, 0x000645C0, 0x00224C30);  // 00224C2B call 0x000645C0
    c.edx = c.esp + 0x10u;  // 00224C30 lea edx, [esp+0x10]
    Push(c, 0x2u);  // 00224C34 push 0x02
    Push(c, c.edx);  // 00224C36 push edx
    W32(c.esp + 0x18u, 0x2u);  // 00224C37 mov dword ptr [esp+0x18], 0x02
    W32(c.esp + 0x1Cu, 0x0u);  // 00224C3F mov dword ptr [esp+0x1C], 0x00
    CallAt(c, 0x000649E0, 0x00224C4C);  // 00224C47 call 0x000649E0
    SetLow8(c.eax, uint32_t(R8(0x902899u)));  // 00224C4C mov al, byte ptr [0x00902899]
    c.esp = c.esp + 0xCu;  // 00224C51 add esp, 0x0C
    ua = (c.eax & 0xFF);
    Push(c, 0x1u);  // 00224C56 push 0x01
    if (ua != 0) {  // 00224C58 jz 0x00224C61
        Push(c, 0x82E058u);  // 00224C5A push 0x82E058
        goto loc_00224C66;  // 00224C5F jmp 0x00224C66
    }
    Push(c, 0x82E098u);  // 00224C61 push 0x82E098
loc_00224C66:
    Push(c, 0x839874u);  // 00224C66 push 0x839874
    CallAt(c, 0x0029C030, 0x00224C70);  // 00224C6B call 0x0029C030
    c.esp = c.esp + 0xCu;  // 00224C70 add esp, 0x0C
    CallAt(c, 0x00064BC0, 0x00224C78);  // 00224C73 call 0x00064BC0
    CallAt(c, 0x002982D0, 0x00224C7D);  // 00224C78 call 0x002982D0
    SetLow8(c.ebx, 0x1u);  // 00224C7D mov bl, 0x01
    CallAt(c, 0x00298170, 0x00224C84);  // 00224C7F call 0x00298170
    Push(c, 0xFA0u);  // 00224C84 push 0xFA0
    Push(c, 0x2000000u);  // 00224C89 push 0x2000000
    Push(c, 0x0u);  // 00224C8E push 0x00
    CallAt(c, 0x00094610, 0x00224C95);  // 00224C90 call 0x00094610
    SetLow8(c.ebx, 0u);  // 00224C95 xor bl, bl
    c.eax = 0x80000u;  // 00224C97 mov eax, 0x80000
    CallAt(c, 0x00236C80, 0x00224CA1);  // 00224C9C call 0x00236C80
    Push(c, 0x2u);  // 00224CA1 push 0x02
    CallAt(c, 0x000645C0, 0x00224CA8);  // 00224CA3 call 0x000645C0
    Push(c, 0x49Cu);  // 00224CA8 push 0x49C
    CallAt(c, 0x00042C10, 0x00224CB2);  // 00224CAD call 0x00042C10
    c.esi = c.eax;  // 00224CB2 mov esi, eax
    c.esp = c.esp + 0x14u;  // 00224CB4 add esp, 0x14
    if (c.esi != 0) {  // 00224CB9 jz 0x00224CE6
        Push(c, 0x100000u);  // 00224CBB push 0x100000
        W32(c.esi, 0x8376C4u);  // 00224CC0 mov dword ptr [esi], 0x8376C4
        CallAt(c, 0x00042C10, 0x00224CCB);  // 00224CC6 call 0x00042C10
        Push(c, 0x0u);  // 00224CCB push 0x00
        c.ecx = c.eax + 0x100000u;  // 00224CCD lea ecx, [eax+0x100000]
        Push(c, c.ecx);  // 00224CD3 push ecx
        Push(c, c.eax);  // 00224CD4 push eax
        c.edx = c.esi + 0x8u;  // 00224CD5 lea edx, [esi+0x08]
        Push(c, c.edx);  // 00224CD8 push edx
        W32(c.esi + 0x4u, c.eax);  // 00224CD9 mov [esi+0x04], eax
        CallAt(c, 0x00042470, 0x00224CE1);  // 00224CDC call 0x00042470
        c.esp = c.esp + 0x14u;  // 00224CE1 add esp, 0x14
        goto loc_00224CE8;  // 00224CE4 jmp 0x00224CE8
    }
    c.esi = 0u;  // 00224CE6 xor esi, esi
loc_00224CE8:
    Push(c, c.esi);  // 00224CE8 push esi
    CallAt(c, 0x0007BAC0, 0x00224CEE);  // 00224CE9 call 0x0007BAC0
    CallAt(c, 0x002FF3E0, 0x00224CF3);  // 00224CEE call 0x002FF3E0
    c.eax = c.esp + 0x30u;  // 00224CF3 lea eax, [esp+0x30]
    Push(c, c.eax);  // 00224CF7 push eax
    CallAt(c, 0x002A7490, 0x00224CFD);  // 00224CF8 call 0x002A7490
    c.esp = c.esp + 0x8u;  // 00224CFD add esp, 0x08
    Push(c, 0x223130u);  // 00224D00 push 0x223130
    CallAt(c, 0x001E7767, 0x00224D0A);  // 00224D05 call 0x001E7767
    c.edi = R32(0x902874u);  // 00224D0A mov edi, [0x00902874]
    Push(c, 0x8u);  // 00224D10 push 0x08
    CallAt(c, 0x00042C10, 0x00224D17);  // 00224D12 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 00224D17 add esp, 0x04
    if (c.eax != 0) {  // 00224D1C jz 0x00224D2F
        W32(c.eax, 0x83C720u);  // 00224D1E mov dword ptr [eax], 0x83C720
        W32(c.eax + 0x4u, 0x0u);  // 00224D24 mov dword ptr [eax+0x04], 0x00
        c.esi = c.eax;  // 00224D2B mov esi, eax
        goto loc_00224D31;  // 00224D2D jmp 0x00224D31
    }
    c.esi = 0u;  // 00224D2F xor esi, esi
loc_00224D31:
    c.ecx = c.esi + 0x4u;  // 00224D31 lea ecx, [esi+0x04]
    Push(c, c.ecx);  // 00224D34 push ecx
    Push(c, 0x10000u);  // 00224D35 push 0x10000
    Push(c, 0x83CC30u);  // 00224D3A push 0x83CC30
    CallAt(c, 0x0002C442, 0x00224D44);  // 00224D3F call 0x0002C442
    Push(c, c.esi);  // 00224D44 push esi
    Push(c, 0x83CC18u);  // 00224D45 push 0x83CC18
    Push(c, c.edi);  // 00224D4A push edi
    c.esi = c.esp + 0x138u;  // 00224D4B lea esi, [esp+0x138]
    CallAt(c, 0x00224A50, 0x00224D57);  // 00224D52 call 0x00224A50
    c.eax = R32(0x8DD128u);  // 00224D57 mov eax, [0x008DD128]
    ua = c.eax; ub = 0x2u;
    c.edx = R32(0x8DD124u);  // 00224D5F mov edx, [0x008DD124]
    W32(c.esp + 0x459Cu, c.edx);  // 00224D65 mov [esp+0x459C], edx
    if (ua == ub) {  // 00224D6C jnz 0x00224D99
        Push(c, 0x8DCF1Cu);  // 00224D6E push 0x8DCF1C
        c.eax = 0x40140u;  // 00224D73 mov eax, 0x40140
        c.ecx = c.esi;  // 00224D78 mov ecx, esi
        CallAt(c, 0x00222D20, 0x00224D7F);  // 00224D7A call 0x00222D20
        c.ecx = R32(0x8DCF18u);  // 00224D7F mov ecx, [0x008DCF18]
        c.eax = 0u;  // 00224D85 xor eax, eax
        SetLow8(c.eax, uint32_t(R8(0x8DD1CDu)));  // 00224D87 mov al, byte ptr [0x008DD1CD]
        c.ebx = 0x1u;  // 00224D8C mov ebx, 0x01
        Push(c, c.eax);  // 00224D91 push eax
        CallAt(c, 0x00221920, 0x00224D97);  // 00224D92 call 0x00221920
        goto loc_00224DE4;  // 00224D97 jmp 0x00224DE4
    }
    if (c.eax == 0x1u) {  // 00224D9C jnz 0x00224DD2
        SetLow8(c.eax, uint32_t(R8(0x8DD120u)));  // 00224D9E mov al, byte ptr [0x008DD120]
        if ((c.eax & 0xFF) != 0) {  // 00224DA5 jz 0x00224DBF
            Push(c, 0x8DCF1Cu);  // 00224DA7 push 0x8DCF1C
            c.eax = 0x40140u;  // 00224DAC mov eax, 0x40140
            c.ecx = c.esp + 0x130u;  // 00224DB1 lea ecx, [esp+0x130]
            CallAt(c, 0x00222D20, 0x00224DBD);  // 00224DB8 call 0x00222D20
            goto loc_00224DE4;  // 00224DBD jmp 0x00224DE4
        }
        c.ebx = 0x40140u;  // 00224DBF mov ebx, 0x40140
        c.esi = c.esp + 0x12Cu;  // 00224DC4 lea esi, [esp+0x12C]
        CallAt(c, 0x00221FC0, 0x00224DD0);  // 00224DCB call 0x00221FC0
        goto loc_00224DE4;  // 00224DD0 jmp 0x00224DE4
    }
    c.ecx = R32(0x8DD12Cu);  // 00224DD2 mov ecx, [0x008DD12C]
    c.edx = R32(0x95F6FCu);  // 00224DD8 mov edx, [0x0095F6FC]
    W32(c.edx + 0x446Cu, c.ecx);  // 00224DDE mov [edx+0x446C], ecx
loc_00224DE4:
    CallAt(c, 0x002BDF10, 0x00224DE9);  // 00224DE4 call 0x002BDF10
    SetLow8(c.ecx, uint32_t(R8(0x95F538u)));  // 00224DE9 mov cl, byte ptr [0x0095F538]
    ua = (c.ecx & 0xFF);
    c.eax = R32(c.esp + 0x45FCu);  // 00224DF1 mov eax, [esp+0x45FC]
    c.esi = c.eax;  // 00224DF8 mov esi, eax
    if (ua != 0) {  // 00224DFA jz 0x00224E19
        Push(c, 0x0u);  // 00224DFC push 0x00
        Push(c, c.eax);  // 00224DFE push eax
        c.eax = R32(c.esp + 0x148u);  // 00224DFF mov eax, [esp+0x148]
        Push(c, c.eax);  // 00224E06 push eax
        CallAt(c, 0x000D35A9, 0x00224E0C);  // 00224E07 call 0x000D35A9
        c.ecx = R32(c.esp + 0x140u);  // 00224E0C mov ecx, [esp+0x140]
        Push(c, c.ecx);  // 00224E13 push ecx
        CallAt(c, 0x000D35C2, 0x00224E19);  // 00224E14 call 0x000D35C2
    }
    c.ecx = c.esp + 0x12Cu;  // 00224E19 lea ecx, [esp+0x12C]
    CallAt(c, 0x00223730, 0x00224E25);  // 00224E20 call 0x00223730
    SetLow8(c.eax, uint32_t(R8(0x95F538u)));  // 00224E25 mov al, byte ptr [0x0095F538]
    if ((c.eax & 0xFF) != 0) {  // 00224E2C jz 0x00224E4B
        c.edx = R32(c.esp + 0x140u);  // 00224E2E mov edx, [esp+0x140]
        Push(c, 0x0u);  // 00224E35 push 0x00
        Push(c, c.esi);  // 00224E37 push esi
        Push(c, c.edx);  // 00224E38 push edx
        CallAt(c, 0x000D35A9, 0x00224E3E);  // 00224E39 call 0x000D35A9
        c.eax = R32(c.esp + 0x140u);  // 00224E3E mov eax, [esp+0x140]
        Push(c, c.eax);  // 00224E45 push eax
        CallAt(c, 0x000D35C2, 0x00224E4B);  // 00224E46 call 0x000D35C2
    }
    Push(c, 0x0u);  // 00224E4B push 0x00
    Push(c, 0x224970u);  // 00224E4D push 0x224970
    CallAt(c, 0x0005E650, 0x00224E57);  // 00224E52 call 0x0005E650
    c.esp = c.esp + 0x8u;  // 00224E57 add esp, 0x08
    CallAt(c, 0x002A70C0, 0x00224E5F);  // 00224E5A call 0x002A70C0
    goto loc_00224DE4;  // 00224E5F jmp 0x00224DE4
}
}  // namespace
}  // namespace decomp

DECOMP_FUNC(00224B60) { decomp::Sys_Main(ctx); }
