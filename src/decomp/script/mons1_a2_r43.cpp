// script / MONS1 mission section, agent 2 round 43: mons1 level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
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

// BroLvl_mons1_BridgeExplosions (006F09A0): calls the script interface's GScr_GetEntArray ("event6_bridge_explosion1"), the script interface's GScr_GetEntArray ("event6_bridge_explosion2"), DynArray_ReserveInt0_PROLOGUE (8 times), Scr_GetEntArray ("event6_bridgePieces"), the script interface's GScr_PlaySound ("event7_stonebridge_exp"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_Earthquake, DynArray_Resize, DynArray_ReserveInt0_PROLOGUE, DynArray_Resize, the script interface's Ent_ClearFlag400, DynArray_Resize ("mons1_worldanims"), the script interface's GScr_UseAnimTree, DynArray_Resize, ScrField_hce29c482, DynArray_ReserveInt0_PROLOGUE, DynArray_Resize, the script interface's ScrEnt_GetAngles, DynArray_Resize, the script interface's ScrEnt_GetOrigin, DynArray_Resize, the script interface's GScr_AnimScriptedNoNotify, Scr_Wait, BroScr_Exploder, Scr_Wait, the script interface's GScr_PlaySound ("event7_stonebridge_exp_2"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_Earthquake, Scr_Free (2 times); in an SEH frame, its script strings released
void BroLvl_mons1_BridgeExplosions(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006F09A0 push 0xFFFFFFFF
    Push(c, 0x361451u);  // 006F09A2 push 0x361451
    c.eax = R32(c.fs_base);  // 006F09A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006F09AD push eax
    W32(c.fs_base, c.esp);  // 006F09AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x54u;  // 006F09B5 sub esp, 0x54
    Push(c, c.ebx);  // 006F09B8 push ebx
    Push(c, c.ebp);  // 006F09B9 push ebp
    Push(c, c.esi);  // 006F09BA push esi
    Push(c, c.edi);  // 006F09BB push edi
    Push(c, 0x81B294u);  // 006F09BC push 0x81B294
    c.ecx = c.esp + 0x14u;  // 006F09C1 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006F09CA);  // 006F09C5 call 0x0011EB50
    c.ebp = 0u;  // 006F09CA xor ebp, ebp
    Push(c, c.ebp);  // 006F09CC push ebp
    Push(c, c.ebp);  // 006F09CD push ebp
    Push(c, c.ebp);  // 006F09CE push ebp
    c.eax = c.esp + 0x1Cu;  // 006F09CF lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006F09D3 push 0xD786B4C
    Push(c, c.eax);  // 006F09D8 push eax
    W32(c.esp + 0x80u, c.ebp);  // 006F09D9 mov [esp+0x80], ebp
    CallAt(c, R32(0x9221C4u), 0x006F09E6);  // 006F09E0 call [0x009221C4]
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 006F09E6 or ebx, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 006F09E9 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006F09EC lea ecx, [esp+0x10]
    c.esi = c.eax;  // 006F09F0 mov esi, eax
    W32(c.esp + 0x6Cu, c.ebx);  // 006F09F2 mov [esp+0x6C], ebx
    CallAt(c, 0x0011D640, 0x006F09FB);  // 006F09F6 call 0x0011D640
    Push(c, 0x81B278u);  // 006F09FB push 0x81B278
    c.ecx = c.esp + 0x14u;  // 006F0A00 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006F0A09);  // 006F0A04 call 0x0011EB50
    Push(c, c.ebp);  // 006F0A09 push ebp
    Push(c, c.ebp);  // 006F0A0A push ebp
    Push(c, c.ebp);  // 006F0A0B push ebp
    c.ecx = c.esp + 0x1Cu;  // 006F0A0C lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006F0A10 push 0xD786B4C
    Push(c, c.ecx);  // 006F0A15 push ecx
    W32(c.esp + 0x80u, 0x1u);  // 006F0A16 mov dword ptr [esp+0x80], 0x01
    CallAt(c, R32(0x9221C4u), 0x006F0A27);  // 006F0A21 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006F0A27 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006F0A2A lea ecx, [esp+0x10]
    W32(c.esp + 0x14u, c.eax);  // 006F0A2E mov [esp+0x14], eax
    W32(c.esp + 0x6Cu, c.ebx);  // 006F0A32 mov [esp+0x6C], ebx
    CallAt(c, 0x0011D640, 0x006F0A3B);  // 006F0A36 call 0x0011D640
    W32(c.esp + 0x1Cu, c.ebp);  // 006F0A3B mov [esp+0x1C], ebp
    W32(c.esp + 0x20u, c.ebp);  // 006F0A3F mov [esp+0x20], ebp
    W32(c.esp + 0x24u, c.ebp);  // 006F0A43 mov [esp+0x24], ebp
    W32(c.esp + 0x6Cu, 0x2u);  // 006F0A47 mov dword ptr [esp+0x6C], 0x02
    W32(c.esp + 0x28u, c.ebp);  // 006F0A4F mov [esp+0x28], ebp
    W32(c.esp + 0x2Cu, c.ebp);  // 006F0A53 mov [esp+0x2C], ebp
    W32(c.esp + 0x30u, c.ebp);  // 006F0A57 mov [esp+0x30], ebp
    Push(c, 0x4u);  // 006F0A5B push 0x04
    Push(c, 0x1u);  // 006F0A5D push 0x01
    c.ecx = c.esp + 0x24u;  // 006F0A5F lea ecx, [esp+0x24]
    W8(c.esp + 0x74u, uint8_t(0x3u));  // 006F0A63 mov byte ptr [esp+0x74], 0x03
    CallAt(c, 0x0045D480, 0x006F0A6D);  // 006F0A68 call 0x0045D480
    ua = R32(c.esp + 0x24u); ub = 0x1u;
    c.edx = R32(0x8CB774u);  // 006F0A72 mov edx, [0x008CB774]
    c.edi = R32(c.esp + 0x1Cu);  // 006F0A78 mov edi, [esp+0x1C]
    W32(c.edi, c.edx);  // 006F0A7C mov [edi], edx
    if (ua > ub) {  // 006F0A7E jbe 0x006F0A85
        c.eax = c.edi + 0x4u;  // 006F0A80 lea eax, [edi+0x04]
        goto loc_006F0A9D;  // 006F0A83 jmp 0x006F0A9D
    }
    Push(c, 0x5u);  // 006F0A85 push 0x05
    Push(c, 0x2u);  // 006F0A87 push 0x02
    c.ecx = c.esp + 0x24u;  // 006F0A89 lea ecx, [esp+0x24]
    CallAt(c, 0x0045D480, 0x006F0A92);  // 006F0A8D call 0x0045D480
    c.eax = R32(c.esp + 0x1Cu);  // 006F0A92 mov eax, [esp+0x1C]
    c.edi = R32(c.esp + 0x1Cu);  // 006F0A96 mov edi, [esp+0x1C]
    c.eax = c.eax + 0x4u;  // 006F0A9A add eax, 0x04
loc_006F0A9D:
    c.ecx = R32(0x8CB768u);  // 006F0A9D mov ecx, [0x008CB768]
    W32(c.eax, c.ecx);  // 006F0AA3 mov [eax], ecx
    if (R32(c.esp + 0x24u) > 0x2u) {  // 006F0AAA jbe 0x006F0AB1
        c.eax = c.edi + 0x8u;  // 006F0AAC lea eax, [edi+0x08]
        goto loc_006F0AC9;  // 006F0AAF jmp 0x006F0AC9
    }
    Push(c, 0x6u);  // 006F0AB1 push 0x06
    Push(c, 0x3u);  // 006F0AB3 push 0x03
    c.ecx = c.esp + 0x24u;  // 006F0AB5 lea ecx, [esp+0x24]
    CallAt(c, 0x0045D480, 0x006F0ABE);  // 006F0AB9 call 0x0045D480
    c.eax = R32(c.esp + 0x1Cu);  // 006F0ABE mov eax, [esp+0x1C]
    c.edi = R32(c.esp + 0x1Cu);  // 006F0AC2 mov edi, [esp+0x1C]
    c.eax = c.eax + 0x8u;  // 006F0AC6 add eax, 0x08
loc_006F0AC9:
    c.edx = R32(0x8CB750u);  // 006F0AC9 mov edx, [0x008CB750]
    W32(c.eax, c.edx);  // 006F0ACF mov [eax], edx
    if (R32(c.esp + 0x24u) > 0x3u) {  // 006F0AD6 jbe 0x006F0ADD
        c.eax = c.edi + 0xCu;  // 006F0AD8 lea eax, [edi+0x0C]
        goto loc_006F0AF5;  // 006F0ADB jmp 0x006F0AF5
    }
    Push(c, 0x7u);  // 006F0ADD push 0x07
    Push(c, 0x4u);  // 006F0ADF push 0x04
    c.ecx = c.esp + 0x24u;  // 006F0AE1 lea ecx, [esp+0x24]
    CallAt(c, 0x0045D480, 0x006F0AEA);  // 006F0AE5 call 0x0045D480
    c.eax = R32(c.esp + 0x1Cu);  // 006F0AEA mov eax, [esp+0x1C]
    c.edi = R32(c.esp + 0x1Cu);  // 006F0AEE mov edi, [esp+0x1C]
    c.eax = c.eax + 0xCu;  // 006F0AF2 add eax, 0x0C
loc_006F0AF5:
    c.ecx = R32(0x8CB75Cu);  // 006F0AF5 mov ecx, [0x008CB75C]
    W32(c.eax, c.ecx);  // 006F0AFB mov [eax], ecx
    if (R32(c.esp + 0x24u) > 0x4u) {  // 006F0B02 jbe 0x006F0B09
        c.eax = c.edi + 0x10u;  // 006F0B04 lea eax, [edi+0x10]
        goto loc_006F0B21;  // 006F0B07 jmp 0x006F0B21
    }
    Push(c, 0x8u);  // 006F0B09 push 0x08
    Push(c, 0x5u);  // 006F0B0B push 0x05
    c.ecx = c.esp + 0x24u;  // 006F0B0D lea ecx, [esp+0x24]
    CallAt(c, 0x0045D480, 0x006F0B16);  // 006F0B11 call 0x0045D480
    c.eax = R32(c.esp + 0x1Cu);  // 006F0B16 mov eax, [esp+0x1C]
    c.edi = R32(c.esp + 0x1Cu);  // 006F0B1A mov edi, [esp+0x1C]
    c.eax = c.eax + 0x10u;  // 006F0B1E add eax, 0x10
loc_006F0B21:
    c.edx = R32(0x8CB744u);  // 006F0B21 mov edx, [0x008CB744]
    W32(c.eax, c.edx);  // 006F0B27 mov [eax], edx
    if (R32(c.esp + 0x24u) > 0x5u) {  // 006F0B2E jbe 0x006F0B35
        c.eax = c.edi + 0x14u;  // 006F0B30 lea eax, [edi+0x14]
        goto loc_006F0B4D;  // 006F0B33 jmp 0x006F0B4D
    }
    Push(c, 0x9u);  // 006F0B35 push 0x09
    Push(c, 0x6u);  // 006F0B37 push 0x06
    c.ecx = c.esp + 0x24u;  // 006F0B39 lea ecx, [esp+0x24]
    CallAt(c, 0x0045D480, 0x006F0B42);  // 006F0B3D call 0x0045D480
    c.eax = R32(c.esp + 0x1Cu);  // 006F0B42 mov eax, [esp+0x1C]
    c.edi = R32(c.esp + 0x1Cu);  // 006F0B46 mov edi, [esp+0x1C]
    c.eax = c.eax + 0x14u;  // 006F0B4A add eax, 0x14
loc_006F0B4D:
    c.ecx = R32(0x8CB72Cu);  // 006F0B4D mov ecx, [0x008CB72C]
    W32(c.eax, c.ecx);  // 006F0B53 mov [eax], ecx
    if (R32(c.esp + 0x24u) > 0x6u) {  // 006F0B5A jbe 0x006F0B61
        c.eax = c.edi + 0x18u;  // 006F0B5C lea eax, [edi+0x18]
        goto loc_006F0B79;  // 006F0B5F jmp 0x006F0B79
    }
    Push(c, 0xAu);  // 006F0B61 push 0x0A
    Push(c, 0x7u);  // 006F0B63 push 0x07
    c.ecx = c.esp + 0x24u;  // 006F0B65 lea ecx, [esp+0x24]
    CallAt(c, 0x0045D480, 0x006F0B6E);  // 006F0B69 call 0x0045D480
    c.eax = R32(c.esp + 0x1Cu);  // 006F0B6E mov eax, [esp+0x1C]
    c.edi = R32(c.esp + 0x1Cu);  // 006F0B72 mov edi, [esp+0x1C]
    c.eax = c.eax + 0x18u;  // 006F0B76 add eax, 0x18
loc_006F0B79:
    c.edx = R32(0x8CB720u);  // 006F0B79 mov edx, [0x008CB720]
    W32(c.eax, c.edx);  // 006F0B7F mov [eax], edx
    if (R32(c.esp + 0x24u) > 0x7u) {  // 006F0B86 jbe 0x006F0B8D
        c.eax = c.edi + 0x1Cu;  // 006F0B88 lea eax, [edi+0x1C]
        goto loc_006F0BA5;  // 006F0B8B jmp 0x006F0BA5
    }
    Push(c, 0xBu);  // 006F0B8D push 0x0B
    Push(c, 0x8u);  // 006F0B8F push 0x08
    c.ecx = c.esp + 0x24u;  // 006F0B91 lea ecx, [esp+0x24]
    CallAt(c, 0x0045D480, 0x006F0B9A);  // 006F0B95 call 0x0045D480
    c.eax = R32(c.esp + 0x1Cu);  // 006F0B9A mov eax, [esp+0x1C]
    c.edi = R32(c.esp + 0x1Cu);  // 006F0B9E mov edi, [esp+0x1C]
    c.eax = c.eax + 0x1Cu;  // 006F0BA2 add eax, 0x1C
loc_006F0BA5:
    c.ecx = R32(0x8CB738u);  // 006F0BA5 mov ecx, [0x008CB738]
    W32(c.eax, c.ecx);  // 006F0BAB mov [eax], ecx
    Push(c, 0x81AE0Cu);  // 006F0BAD push 0x81AE0C
    c.ecx = c.esp + 0x14u;  // 006F0BB2 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006F0BBB);  // 006F0BB6 call 0x0011EB50
    Push(c, c.ebp);  // 006F0BBB push ebp
    c.edx = c.esp + 0x2Cu;  // 006F0BBC lea edx, [esp+0x2C]
    Push(c, c.edx);  // 006F0BC0 push edx
    c.eax = 0x2D36ED4Eu;  // 006F0BC1 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 006F0BC6 push eax
    c.eax = c.esp + 0x1Cu;  // 006F0BC7 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 006F0BCB push eax
    W8(c.esp + 0x7Cu, uint8_t(0x4u));  // 006F0BCC mov byte ptr [esp+0x7C], 0x04
    CallAt(c, 0x0011F5D0, 0x006F0BD6);  // 006F0BD1 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006F0BD6 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 006F0BD9 lea ecx, [esp+0x10]
    W8(c.esp + 0x6Cu, uint8_t(0x3u));  // 006F0BDD mov byte ptr [esp+0x6C], 0x03
    CallAt(c, 0x0011D640, 0x006F0BE7);  // 006F0BE2 call 0x0011D640
    Push(c, 0x81B260u);  // 006F0BE7 push 0x81B260
    c.ecx = c.esp + 0x14u;  // 006F0BEC lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006F0BF5);  // 006F0BF0 call 0x0011EB50
    Push(c, c.ebp);  // 006F0BF5 push ebp
    Push(c, c.ebp);  // 006F0BF6 push ebp
    Push(c, c.ebp);  // 006F0BF7 push ebp
    c.ecx = c.esp + 0x1Cu;  // 006F0BF8 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 006F0BFC push ecx
    Push(c, c.esi);  // 006F0BFD push esi
    W8(c.esp + 0x80u, uint8_t(0x5u));  // 006F0BFE mov byte ptr [esp+0x80], 0x05
    CallAt(c, R32(0x9221DCu), 0x006F0C0C);  // 006F0C06 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006F0C0C add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006F0C0F lea ecx, [esp+0x10]
    W8(c.esp + 0x6Cu, uint8_t(0x3u));  // 006F0C13 mov byte ptr [esp+0x6C], 0x03
    CallAt(c, 0x0011D640, 0x006F0C1D);  // 006F0C18 call 0x0011D640
    c.edx = R32(0x921FFCu);  // 006F0C1D mov edx, [0x00921FFC]
    Push(c, c.edx);  // 006F0C23 push edx
    c.eax = c.esp + 0x44u;  // 006F0C24 lea eax, [esp+0x44]
    Push(c, c.eax);  // 006F0C28 push eax
    CallAt(c, R32(0x922B20u), 0x006F0C2F);  // 006F0C29 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006F0C2F mov ecx, [eax]
    W32(c.esp + 0x3Cu, c.ecx);  // 006F0C31 mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x4u);  // 006F0C35 mov edx, [eax+0x04]
    Push(c, 0x44BB8000u);  // 006F0C38 push 0x44BB8000
    c.ecx = c.esp + 0x40u;  // 006F0C3D lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 006F0C41 push ecx
    W32(c.esp + 0x48u, c.edx);  // 006F0C42 mov [esp+0x48], edx
    c.eax = R32(c.eax + 0x8u);  // 006F0C46 mov eax, [eax+0x08]
    Push(c, 0x40200000u);  // 006F0C49 push 0x40200000
    Push(c, 0x3ECCCCCDu);  // 006F0C4E push 0x3ECCCCCD
    W32(c.esp + 0x54u, c.eax);  // 006F0C53 mov [esp+0x54], eax
    CallAt(c, R32(0x922444u), 0x006F0C5D);  // 006F0C57 call [0x00922444]
    c.eax = R32(c.esp + 0x48u);  // 006F0C5D mov eax, [esp+0x48]
    c.ecx = 0u;  // 006F0C61 xor ecx, ecx
    c.esp = c.esp + 0x18u;  // 006F0C63 add esp, 0x18
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebp)) ? 1u : 0u);  // 006F0C68 setnle cl
    if (c.ecx == c.ebp) goto loc_006F0EBB;  // 006F0C6D jz 0x006F0EBB
    c.edi = 0u;  // 006F0C73 xor edi, edi
    c.esi = 0x1u;  // 006F0C75 mov esi, 0x01
    c.ebx = c.ebx;  // 006F0C7A lea ebx, [ebx]
loc_006F0C80:
    c.ebx = c.esi - 0x1u;  // 006F0C80 lea ebx, [esi-0x01]
    if (c.ebx < c.eax) {  // 006F0C85 jnb 0x006F0C90
        c.edx = R32(c.esp + 0x28u);  // 006F0C87 mov edx, [esp+0x28]
        c.eax = c.edi + c.edx * 1;  // 006F0C8B lea eax, [edi+edx*1]
        goto loc_006F0CA5;  // 006F0C8E jmp 0x006F0CA5
    }
    c.eax = c.esi + 0x3u;  // 006F0C90 lea eax, [esi+0x03]
    Push(c, c.eax);  // 006F0C93 push eax
    Push(c, c.esi);  // 006F0C94 push esi
    c.ecx = c.esp + 0x30u;  // 006F0C95 lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x006F0C9E);  // 006F0C99 call 0x00015A90
    c.ecx = R32(c.esp + 0x28u);  // 006F0C9E mov ecx, [esp+0x28]
    c.eax = c.edi + c.ecx * 1;  // 006F0CA2 lea eax, [edi+ecx*1]
loc_006F0CA5:
    c.edx = R32(c.eax);  // 006F0CA5 mov edx, [eax]
    Push(c, c.edx);  // 006F0CA7 push edx
    CallAt(c, R32(0x922214u), 0x006F0CAE);  // 006F0CA8 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006F0CAE add esp, 0x04
    if (c.eax == 0) goto loc_006F0E98;  // 006F0CB3 jz 0x006F0E98
    if (c.ebx < R32(c.esp + 0x24u)) {  // 006F0CBD jnb 0x006F0CC7
        c.eax = R32(c.esp + 0x1Cu);  // 006F0CBF mov eax, [esp+0x1C]
        c.eax = c.eax + c.edi;  // 006F0CC3 add eax, edi
        goto loc_006F0CDC;  // 006F0CC5 jmp 0x006F0CDC
    }
    c.ecx = c.esi + 0x3u;  // 006F0CC7 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 006F0CCA push ecx
    Push(c, c.esi);  // 006F0CCB push esi
    c.ecx = c.esp + 0x24u;  // 006F0CCC lea ecx, [esp+0x24]
    CallAt(c, 0x0045D480, 0x006F0CD5);  // 006F0CD0 call 0x0045D480
    c.edx = R32(c.esp + 0x1Cu);  // 006F0CD5 mov edx, [esp+0x1C]
    c.eax = c.edi + c.edx * 1;  // 006F0CD9 lea eax, [edi+edx*1]
loc_006F0CDC:
    if (R32(c.eax) == c.ebp) goto loc_006F0E98;  // 006F0CDE jz 0x006F0E98
    if (c.ebx < R32(c.esp + 0x30u)) {  // 006F0CE8 jnb 0x006F0CF2
        c.eax = R32(c.esp + 0x28u);  // 006F0CEA mov eax, [esp+0x28]
        c.eax = c.eax + c.edi;  // 006F0CEE add eax, edi
        goto loc_006F0D07;  // 006F0CF0 jmp 0x006F0D07
    }
    c.ecx = c.esi + 0x3u;  // 006F0CF2 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 006F0CF5 push ecx
    Push(c, c.esi);  // 006F0CF6 push esi
    c.ecx = c.esp + 0x30u;  // 006F0CF7 lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x006F0D00);  // 006F0CFB call 0x00015A90
    c.edx = R32(c.esp + 0x28u);  // 006F0D00 mov edx, [esp+0x28]
    c.eax = c.edi + c.edx * 1;  // 006F0D04 lea eax, [edi+edx*1]
loc_006F0D07:
    c.eax = R32(c.eax);  // 006F0D07 mov eax, [eax]
    Push(c, c.eax);  // 006F0D09 push eax
    CallAt(c, R32(0x922564u), 0x006F0D10);  // 006F0D0A call [0x00922564]
    c.esp = c.esp + 0x4u;  // 006F0D10 add esp, 0x04
    Push(c, 0x81A270u);  // 006F0D13 push 0x81A270
    c.ecx = c.esp + 0x14u;  // 006F0D18 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006F0D21);  // 006F0D1C call 0x0011EB50
    ua = c.ebx; ub = R32(c.esp + 0x30u);
    W8(c.esp + 0x6Cu, uint8_t(0x6u));  // 006F0D25 mov byte ptr [esp+0x6C], 0x06
    if (ua < ub) {  // 006F0D2A jnb 0x006F0D34
        c.eax = R32(c.esp + 0x28u);  // 006F0D2C mov eax, [esp+0x28]
        c.eax = c.eax + c.edi;  // 006F0D30 add eax, edi
        goto loc_006F0D49;  // 006F0D32 jmp 0x006F0D49
    }
    c.ecx = c.esi + 0x3u;  // 006F0D34 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 006F0D37 push ecx
    Push(c, c.esi);  // 006F0D38 push esi
    c.ecx = c.esp + 0x30u;  // 006F0D39 lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x006F0D42);  // 006F0D3D call 0x00015A90
    c.edx = R32(c.esp + 0x28u);  // 006F0D42 mov edx, [esp+0x28]
    c.eax = c.edi + c.edx * 1;  // 006F0D46 lea eax, [edi+edx*1]
loc_006F0D49:
    c.eax = R32(c.eax);  // 006F0D49 mov eax, [eax]
    c.ecx = c.esp + 0x10u;  // 006F0D4B lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006F0D4F push ecx
    Push(c, c.eax);  // 006F0D50 push eax
    CallAt(c, R32(0x9225F0u), 0x006F0D57);  // 006F0D51 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 006F0D57 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 006F0D5A lea ecx, [esp+0x10]
    W8(c.esp + 0x6Cu, uint8_t(0x3u));  // 006F0D5E mov byte ptr [esp+0x6C], 0x03
    CallAt(c, 0x0011D640, 0x006F0D68);  // 006F0D63 call 0x0011D640
    if (c.ebx < R32(c.esp + 0x30u)) {  // 006F0D6C jnb 0x006F0D77
        c.edx = R32(c.esp + 0x28u);  // 006F0D6E mov edx, [esp+0x28]
        c.eax = c.edi + c.edx * 1;  // 006F0D72 lea eax, [edi+edx*1]
        goto loc_006F0D8C;  // 006F0D75 jmp 0x006F0D8C
    }
    c.eax = c.esi + 0x3u;  // 006F0D77 lea eax, [esi+0x03]
    Push(c, c.eax);  // 006F0D7A push eax
    Push(c, c.esi);  // 006F0D7B push esi
    c.ecx = c.esp + 0x30u;  // 006F0D7C lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x006F0D85);  // 006F0D80 call 0x00015A90
    c.ecx = R32(c.esp + 0x28u);  // 006F0D85 mov ecx, [esp+0x28]
    c.eax = c.edi + c.ecx * 1;  // 006F0D89 lea eax, [edi+ecx*1]
loc_006F0D8C:
    c.edx = R32(c.eax);  // 006F0D8C mov edx, [eax]
    Push(c, c.ecx);  // 006F0D8E push ecx
    c.ecx = c.esp;  // 006F0D8F mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006F0D91 mov [esp+0x1C], esp
    W32(c.ecx, c.edx);  // 006F0D95 mov [ecx], edx
    CallAt(c, 0x0018F890, 0x006F0D9C);  // 006F0D97 call 0x0018F890
    c.ebp = R32(c.eax);  // 006F0D9C mov ebp, [eax]
    c.eax = R32(c.esp + 0x28u);  // 006F0D9E mov eax, [esp+0x28]
    c.esp = c.esp + 0x4u;  // 006F0DA2 add esp, 0x04
    if (c.ebp >= c.eax) {  // 006F0DA7 jb 0x006F0DBA
        c.ecx = c.ebp + 0x4u;  // 006F0DA9 lea ecx, [ebp+0x04]
        Push(c, c.ecx);  // 006F0DAC push ecx
        c.edx = c.ebp + 0x1u;  // 006F0DAD lea edx, [ebp+0x01]
        Push(c, c.edx);  // 006F0DB0 push edx
        c.ecx = c.esp + 0x24u;  // 006F0DB1 lea ecx, [esp+0x24]
        CallAt(c, 0x0045D480, 0x006F0DBA);  // 006F0DB5 call 0x0045D480
    }
    c.eax = R32(c.esp + 0x1Cu);  // 006F0DBA mov eax, [esp+0x1C]
    c.eax = c.eax + c.ebp * 4;  // 006F0DBE lea eax, [eax+ebp*4]
    c.ebp = R32(c.eax);  // 006F0DC1 mov ebp, [eax]
    if (c.ebx < R32(c.esp + 0x30u)) {  // 006F0DC7 jnb 0x006F0DD2
        c.ecx = R32(c.esp + 0x28u);  // 006F0DC9 mov ecx, [esp+0x28]
        c.eax = c.edi + c.ecx * 1;  // 006F0DCD lea eax, [edi+ecx*1]
        goto loc_006F0DE6;  // 006F0DD0 jmp 0x006F0DE6
    }
    c.edx = c.esi + 0x3u;  // 006F0DD2 lea edx, [esi+0x03]
    Push(c, c.edx);  // 006F0DD5 push edx
    Push(c, c.esi);  // 006F0DD6 push esi
    c.ecx = c.esp + 0x30u;  // 006F0DD7 lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x006F0DE0);  // 006F0DDB call 0x00015A90
    c.eax = R32(c.esp + 0x28u);  // 006F0DE0 mov eax, [esp+0x28]
    c.eax = c.eax + c.edi;  // 006F0DE4 add eax, edi
loc_006F0DE6:
    c.ecx = R32(c.eax);  // 006F0DE6 mov ecx, [eax]
    Push(c, c.ecx);  // 006F0DE8 push ecx
    c.edx = c.esp + 0x50u;  // 006F0DE9 lea edx, [esp+0x50]
    Push(c, c.edx);  // 006F0DED push edx
    CallAt(c, R32(0x922BA0u), 0x006F0DF4);  // 006F0DEE call [0x00922BA0]
    c.ecx = R32(c.eax);  // 006F0DF4 mov ecx, [eax]
    W32(c.esp + 0x3Cu, c.ecx);  // 006F0DF6 mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x4u);  // 006F0DFA mov edx, [eax+0x04]
    W32(c.esp + 0x40u, c.edx);  // 006F0DFD mov [esp+0x40], edx
    c.eax = R32(c.eax + 0x8u);  // 006F0E01 mov eax, [eax+0x08]
    W32(c.esp + 0x44u, c.eax);  // 006F0E04 mov [esp+0x44], eax
    c.eax = R32(c.esp + 0x38u);  // 006F0E08 mov eax, [esp+0x38]
    c.esp = c.esp + 0x8u;  // 006F0E0C add esp, 0x08
    if (c.ebx < c.eax) {  // 006F0E11 jnb 0x006F0E1C
        c.ecx = R32(c.esp + 0x28u);  // 006F0E13 mov ecx, [esp+0x28]
        c.eax = c.edi + c.ecx * 1;  // 006F0E17 lea eax, [edi+ecx*1]
        goto loc_006F0E30;  // 006F0E1A jmp 0x006F0E30
    }
    c.edx = c.esi + 0x3u;  // 006F0E1C lea edx, [esi+0x03]
    Push(c, c.edx);  // 006F0E1F push edx
    Push(c, c.esi);  // 006F0E20 push esi
    c.ecx = c.esp + 0x30u;  // 006F0E21 lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x006F0E2A);  // 006F0E25 call 0x00015A90
    c.eax = R32(c.esp + 0x28u);  // 006F0E2A mov eax, [esp+0x28]
    c.eax = c.eax + c.edi;  // 006F0E2E add eax, edi
loc_006F0E30:
    c.ecx = R32(c.eax);  // 006F0E30 mov ecx, [eax]
    Push(c, c.ecx);  // 006F0E32 push ecx
    c.edx = c.esp + 0x5Cu;  // 006F0E33 lea edx, [esp+0x5C]
    Push(c, c.edx);  // 006F0E37 push edx
    CallAt(c, R32(0x922B20u), 0x006F0E3E);  // 006F0E38 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006F0E3E mov ecx, [eax]
    W32(c.esp + 0x48u, c.ecx);  // 006F0E40 mov [esp+0x48], ecx
    c.edx = R32(c.eax + 0x4u);  // 006F0E44 mov edx, [eax+0x04]
    W32(c.esp + 0x4Cu, c.edx);  // 006F0E47 mov [esp+0x4C], edx
    c.eax = R32(c.eax + 0x8u);  // 006F0E4B mov eax, [eax+0x08]
    W32(c.esp + 0x50u, c.eax);  // 006F0E4E mov [esp+0x50], eax
    c.eax = R32(c.esp + 0x38u);  // 006F0E52 mov eax, [esp+0x38]
    c.esp = c.esp + 0x8u;  // 006F0E56 add esp, 0x08
    if (c.ebx < c.eax) {  // 006F0E5B jnb 0x006F0E66
        c.ecx = R32(c.esp + 0x28u);  // 006F0E5D mov ecx, [esp+0x28]
        c.eax = c.edi + c.ecx * 1;  // 006F0E61 lea eax, [edi+ecx*1]
        goto loc_006F0E7A;  // 006F0E64 jmp 0x006F0E7A
    }
    c.edx = c.esi + 0x3u;  // 006F0E66 lea edx, [esi+0x03]
    Push(c, c.edx);  // 006F0E69 push edx
    Push(c, c.esi);  // 006F0E6A push esi
    c.ecx = c.esp + 0x30u;  // 006F0E6B lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x006F0E74);  // 006F0E6F call 0x00015A90
    c.eax = R32(c.esp + 0x28u);  // 006F0E74 mov eax, [esp+0x28]
    c.eax = c.eax + c.edi;  // 006F0E78 add eax, edi
loc_006F0E7A:
    c.eax = R32(c.eax);  // 006F0E7A mov eax, [eax]
    Push(c, c.ebp);  // 006F0E7C push ebp
    c.ecx = c.esp + 0x38u;  // 006F0E7D lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 006F0E81 push ecx
    c.edx = c.esp + 0x48u;  // 006F0E82 lea edx, [esp+0x48]
    Push(c, c.edx);  // 006F0E86 push edx
    Push(c, 0x54E3B2B6u);  // 006F0E87 push 0x54E3B2B6
    Push(c, c.eax);  // 006F0E8C push eax
    CallAt(c, R32(0x9224C0u), 0x006F0E93);  // 006F0E8D call [0x009224C0]
    c.esp = c.esp + 0x14u;  // 006F0E93 add esp, 0x14
    c.ebp = 0u;  // 006F0E96 xor ebp, ebp
loc_006F0E98:
    c.eax = R32(c.esp + 0x30u);  // 006F0E98 mov eax, [esp+0x30]
    c.esi = c.esi + 1u;  // 006F0E9C inc esi
    c.edx = 0u;  // 006F0E9D xor edx, edx
    c.ecx = c.esi - 0x1u;  // 006F0E9F lea ecx, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 006F0EA2 add edi, 0x04
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 006F0EA7 setl dl
    c.ecx = c.edx;  // 006F0EAA mov ecx, edx
    if (c.ecx != c.ebp) goto loc_006F0C80;  // 006F0EAE jnz 0x006F0C80
    c.edi = R32(c.esp + 0x1Cu);  // 006F0EB4 mov edi, [esp+0x1C]
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 006F0EB8 or ebx, 0xFFFFFFFF
loc_006F0EBB:
    Push(c, 0x3E800000u);  // 006F0EBB push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x006F0EC5);  // 006F0EC0 call 0x0011E4F0
    c.eax = R32(0x921FDCu);  // 006F0EC5 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x4u;  // 006F0ECA add esp, 0x04
    if (c.eax != c.ebp) {  // 006F0ECF jz 0x006F0ED6
        c.ecx = c.eax + 0x4u;  // 006F0ED1 lea ecx, [eax+0x04]
        goto loc_006F0ED8;  // 006F0ED4 jmp 0x006F0ED8
    }
    c.ecx = 0u;  // 006F0ED6 xor ecx, ecx
loc_006F0ED8:
    Push(c, c.ecx);  // 006F0ED8 push ecx
    c.eax = c.esp;  // 006F0ED9 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006F0EDB mov [esp+0x1C], esp
    Push(c, c.ecx);  // 006F0EDF push ecx
    W32(c.eax, c.ebp);  // 006F0EE0 mov [eax], ebp
    c.ecx = R32(c.ecx);  // 006F0EE2 mov ecx, [ecx]
    c.eax = c.esp;  // 006F0EE4 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 006F0EE6 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 006F0EEA mov [eax], ecx
    CallAt(c, 0x001A9BF0, 0x006F0EF1);  // 006F0EEC call 0x001A9BF0
    Push(c, 0x3F400000u);  // 006F0EF1 push 0x3F400000
    CallAt(c, 0x0011E4F0, 0x006F0EFB);  // 006F0EF6 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 006F0EFB add esp, 0x0C
    Push(c, 0x819FCCu);  // 006F0EFE push 0x819FCC
    c.ecx = c.esp + 0x14u;  // 006F0F03 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006F0F0C);  // 006F0F07 call 0x0011EB50
    c.eax = R32(c.esp + 0x14u);  // 006F0F0C mov eax, [esp+0x14]
    Push(c, c.ebp);  // 006F0F10 push ebp
    Push(c, c.ebp);  // 006F0F11 push ebp
    Push(c, c.ebp);  // 006F0F12 push ebp
    c.edx = c.esp + 0x1Cu;  // 006F0F13 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006F0F17 push edx
    Push(c, c.eax);  // 006F0F18 push eax
    W8(c.esp + 0x80u, uint8_t(0x7u));  // 006F0F19 mov byte ptr [esp+0x80], 0x07
    CallAt(c, R32(0x9221DCu), 0x006F0F27);  // 006F0F21 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006F0F27 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006F0F2A lea ecx, [esp+0x10]
    W8(c.esp + 0x6Cu, uint8_t(0x3u));  // 006F0F2E mov byte ptr [esp+0x6C], 0x03
    CallAt(c, 0x0011D640, 0x006F0F38);  // 006F0F33 call 0x0011D640
    c.ecx = R32(0x921FFCu);  // 006F0F38 mov ecx, [0x00921FFC]
    Push(c, c.ecx);  // 006F0F3E push ecx
    c.edx = c.esp + 0x5Cu;  // 006F0F3F lea edx, [esp+0x5C]
    Push(c, c.edx);  // 006F0F43 push edx
    CallAt(c, R32(0x922B20u), 0x006F0F4A);  // 006F0F44 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006F0F4A mov ecx, [eax]
    W32(c.esp + 0x48u, c.ecx);  // 006F0F4C mov [esp+0x48], ecx
    c.edx = R32(c.eax + 0x4u);  // 006F0F50 mov edx, [eax+0x04]
    Push(c, 0x44BB8000u);  // 006F0F53 push 0x44BB8000
    c.ecx = c.esp + 0x4Cu;  // 006F0F58 lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 006F0F5C push ecx
    W32(c.esp + 0x54u, c.edx);  // 006F0F5D mov [esp+0x54], edx
    c.eax = R32(c.eax + 0x8u);  // 006F0F61 mov eax, [eax+0x08]
    Push(c, 0x3F800000u);  // 006F0F64 push 0x3F800000
    Push(c, 0x3E99999Au);  // 006F0F69 push 0x3E99999A
    W32(c.esp + 0x60u, c.eax);  // 006F0F6E mov [esp+0x60], eax
    CallAt(c, R32(0x922444u), 0x006F0F78);  // 006F0F72 call [0x00922444]
    c.eax = R32(c.esp + 0x40u);  // 006F0F78 mov eax, [esp+0x40]
    c.esp = c.esp + 0x18u;  // 006F0F7C add esp, 0x18
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x6Cu, uint8_t(0x2u));  // 006F0F81 mov byte ptr [esp+0x6C], 0x02
    if (ua != ub) {  // 006F0F86 jz 0x006F0F91
        Push(c, c.eax);  // 006F0F88 push eax
        CallAt(c, 0x002F5E10, 0x006F0F8E);  // 006F0F89 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006F0F8E add esp, 0x04
    }
    ua = c.edi; ub = c.ebp;
    W32(c.esp + 0x6Cu, c.ebx);  // 006F0F93 mov [esp+0x6C], ebx
    if (ua != ub) {  // 006F0F97 jz 0x006F0FA2
        Push(c, c.edi);  // 006F0F99 push edi
        CallAt(c, 0x002F5E10, 0x006F0F9F);  // 006F0F9A call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006F0F9F add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x64u);  // 006F0FA2 mov ecx, [esp+0x64]
    c.edi = Pop(c);  // 006F0FA6 pop edi
    c.esi = Pop(c);  // 006F0FA7 pop esi
    c.ebp = Pop(c);  // 006F0FA8 pop ebp
    W32(c.fs_base, c.ecx);  // 006F0FA9 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006F0FB0 pop ebx
    c.esp = c.esp + 0x60u;  // 006F0FB1 add esp, 0x60
    return Ret(c);  // 006F0FB4 ret
}

// BroLvl_mons1_Event11BarnDoors (006F8580): calls the script interface's GScr_GetEntArray ("event11_barnDoor_left"), the script interface's GScr_GetEntArray ("event11_barnDoor_right"), the script interface's ScrEnt_GetOrigin, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's ScrEnt_GetAngles, the script interface's Ent_SetSightFlags (2 times), the script interface's GScr_GetNode ("targetname", "event11_doorOpenSpot_left"), the script interface's GScr_GetNode ("targetname", "event11_doorOpenSpot_right"), ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's ScrSentient_SetInt_30 (2 times), the script interface's ScrSentient_SetFloat_18 (2 times), BroLvl_mons1_RunWithOneEntryArray ("MON_Barn_Doors_L", "MON_Barn_Doors_R"), the script interface's GScr_SetGoalPosFromNode, BroLvl_mons1_RunWithOneEntryArray_6F3080, BroLvl_mons1_RunWithOneEntryArray, the script interface's GScr_SetGoalPosFromNode, BroLvl_mons1_RunWithOneEntryArray_6F3080, the script interface's GScr_PlayLoopSound, Scr_WaitTill, the script interface's GScr_PlayLoopSound, Scr_WaitTill, the script interface's G_CreateCodNote ("barndoor"), Scr_WaitTill, the script interface's ScrEnt_SetAnimname ("kelly"), the script interface's ScrEnt_SetAnimname ("bloomfield"), the script interface's ScrEnt_SetAnimname ("sbm66"), the script interface's ScrEnt_SetAnimname ("sbm65"), the script interface's GScr_ConnectPaths (2 times), the script interface's G_StartCodNote, the script interface's GScr_StopSound (2 times), Scr_WaitTill, the script interface's ScrEnt_GetOrigin, the script interface's GScr_SetGoalPos, the script interface's ScrEnt_GetOrigin, the script interface's GScr_SetGoalPos, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's ScrSentient_SetInt_30 (2 times), the script interface's Scr_QueueNotify (notify hashes 0xFFFFFFFF, 0x4C202FDE, 0x40800000, 0x771308E0, 0x3FC00000, 0x3F800000, 0xF91F45AA, 0x9CF7732F, 0x75B6B8EF); in an SEH frame, its script strings released
void BroLvl_mons1_Event11BarnDoors(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006F8580 push 0xFFFFFFFF
    Push(c, 0x361CBDu);  // 006F8582 push 0x361CBD
    c.eax = R32(c.fs_base);  // 006F8587 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006F858D push eax
    W32(c.fs_base, c.esp);  // 006F858E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x3Cu;  // 006F8595 sub esp, 0x3C
    Push(c, c.ebx);  // 006F8598 push ebx
    Push(c, c.ebp);  // 006F8599 push ebp
    Push(c, c.esi);  // 006F859A push esi
    Push(c, c.edi);  // 006F859B push edi
    Push(c, 0x819EC8u);  // 006F859C push 0x819EC8
    c.ecx = c.esp + 0x14u;  // 006F85A1 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006F85AA);  // 006F85A5 call 0x0011EB50
    Push(c, 0x0u);  // 006F85AA push 0x00
    Push(c, 0x0u);  // 006F85AC push 0x00
    Push(c, 0x0u);  // 006F85AE push 0x00
    c.eax = c.esp + 0x1Cu;  // 006F85B0 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006F85B4 push 0xD786B4C
    Push(c, c.eax);  // 006F85B9 push eax
    W32(c.esp + 0x68u, 0x0u);  // 006F85BA mov dword ptr [esp+0x68], 0x00
    CallAt(c, R32(0x9221C4u), 0x006F85C8);  // 006F85C2 call [0x009221C4]
    c.esi = c.esi | 0xFFFFFFFFu;  // 006F85C8 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 006F85CB add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006F85CE lea ecx, [esp+0x10]
    c.ebp = c.eax;  // 006F85D2 mov ebp, eax
    W32(c.esp + 0x54u, c.esi);  // 006F85D4 mov [esp+0x54], esi
    CallAt(c, 0x0011D640, 0x006F85DD);  // 006F85D8 call 0x0011D640
    Push(c, 0x819EB0u);  // 006F85DD push 0x819EB0
    c.ecx = c.esp + 0x14u;  // 006F85E2 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006F85EB);  // 006F85E6 call 0x0011EB50
    Push(c, 0x0u);  // 006F85EB push 0x00
    Push(c, 0x0u);  // 006F85ED push 0x00
    Push(c, 0x0u);  // 006F85EF push 0x00
    c.ecx = c.esp + 0x1Cu;  // 006F85F1 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006F85F5 push 0xD786B4C
    Push(c, c.ecx);  // 006F85FA push ecx
    W32(c.esp + 0x68u, 0x1u);  // 006F85FB mov dword ptr [esp+0x68], 0x01
    CallAt(c, R32(0x9221C4u), 0x006F8609);  // 006F8603 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006F8609 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006F860C lea ecx, [esp+0x10]
    c.ebx = c.eax;  // 006F8610 mov ebx, eax
    W32(c.esp + 0x54u, c.esi);  // 006F8612 mov [esp+0x54], esi
    CallAt(c, 0x0011D640, 0x006F861B);  // 006F8616 call 0x0011D640
    c.edx = c.esp + 0x34u;  // 006F861B lea edx, [esp+0x34]
    Push(c, c.ebp);  // 006F861F push ebp
    Push(c, c.edx);  // 006F8620 push edx
    CallAt(c, R32(0x922B20u), 0x006F8627);  // 006F8621 call [0x00922B20]
    c.ecx = R32(0x921FDCu);  // 006F8627 mov ecx, [0x00921FDC]
    c.edx = R32(c.eax);  // 006F862D mov edx, [eax]
    c.ecx = c.ecx + 0xA04u;  // 006F862F add ecx, 0xA04
    W32(c.ecx, c.edx);  // 006F8635 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 006F8637 mov edx, [eax+0x04]
    W32(c.ecx + 0x4u, c.edx);  // 006F863A mov [ecx+0x04], edx
    c.eax = R32(c.eax + 0x8u);  // 006F863D mov eax, [eax+0x08]
    W32(c.ecx + 0x8u, c.eax);  // 006F8640 mov [ecx+0x08], eax
    c.ecx = c.esp + 0x3Cu;  // 006F8643 lea ecx, [esp+0x3C]
    Push(c, c.ebp);  // 006F8647 push ebp
    Push(c, c.ecx);  // 006F8648 push ecx
    CallAt(c, R32(0x922BA0u), 0x006F864F);  // 006F8649 call [0x00922BA0]
    c.edx = R32(0x921FDCu);  // 006F864F mov edx, [0x00921FDC]
    c.ecx = R32(c.eax);  // 006F8655 mov ecx, [eax]
    c.edx = c.edx + 0x9D8u;  // 006F8657 add edx, 0x9D8
    W32(c.edx, c.ecx);  // 006F865D mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 006F865F mov ecx, [eax+0x04]
    W32(c.edx + 0x4u, c.ecx);  // 006F8662 mov [edx+0x04], ecx
    c.eax = R32(c.eax + 0x8u);  // 006F8665 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x44u;  // 006F8668 lea ecx, [esp+0x44]
    Push(c, c.ebx);  // 006F866C push ebx
    Push(c, c.ecx);  // 006F866D push ecx
    W32(c.edx + 0x8u, c.eax);  // 006F866E mov [edx+0x08], eax
    CallAt(c, R32(0x922B20u), 0x006F8677);  // 006F8671 call [0x00922B20]
    c.edx = R32(0x921FDCu);  // 006F8677 mov edx, [0x00921FDC]
    c.ecx = R32(c.eax);  // 006F867D mov ecx, [eax]
    c.edx = c.edx + 0x890u;  // 006F867F add edx, 0x890
    W32(c.edx, c.ecx);  // 006F8685 mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 006F8687 mov ecx, [eax+0x04]
    W32(c.edx + 0x4u, c.ecx);  // 006F868A mov [edx+0x04], ecx
    c.eax = R32(c.eax + 0x8u);  // 006F868D mov eax, [eax+0x08]
    c.ecx = c.esp + 0x4Cu;  // 006F8690 lea ecx, [esp+0x4C]
    Push(c, c.ebx);  // 006F8694 push ebx
    Push(c, c.ecx);  // 006F8695 push ecx
    W32(c.edx + 0x8u, c.eax);  // 006F8696 mov [edx+0x08], eax
    CallAt(c, R32(0x922BA0u), 0x006F869F);  // 006F8699 call [0x00922BA0]
    c.edx = R32(0x921FDCu);  // 006F869F mov edx, [0x00921FDC]
    c.edx = c.edx + 0xAA4u;  // 006F86A5 add edx, 0xAA4
    c.ecx = R32(c.eax);  // 006F86AB mov ecx, [eax]
    W32(c.edx, c.ecx);  // 006F86AD mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 006F86AF mov ecx, [eax+0x04]
    W32(c.edx + 0x4u, c.ecx);  // 006F86B2 mov [edx+0x04], ecx
    c.eax = R32(c.eax + 0x8u);  // 006F86B5 mov eax, [eax+0x08]
    W32(c.edx + 0x8u, c.eax);  // 006F86B8 mov [edx+0x08], eax
    c.eax = R32(0x921FDCu);  // 006F86BB mov eax, [0x00921FDC]
    c.esi = R32(c.eax + 0x858u);  // 006F86C0 mov esi, [eax+0x858]
    c.edi = R32(c.eax + 0x9FCu);  // 006F86C6 mov edi, [eax+0x9FC]
    Push(c, 0x0u);  // 006F86CC push 0x00
    Push(c, 0x1u);  // 006F86CE push 0x01
    Push(c, 0x1u);  // 006F86D0 push 0x01
    Push(c, c.esi);  // 006F86D2 push esi
    CallAt(c, R32(0x9223A0u), 0x006F86D9);  // 006F86D3 call [0x009223A0]
    Push(c, 0x0u);  // 006F86D9 push 0x00
    Push(c, 0x1u);  // 006F86DB push 0x01
    Push(c, 0x1u);  // 006F86DD push 0x01
    Push(c, c.edi);  // 006F86DF push edi
    CallAt(c, R32(0x9223A0u), 0x006F86E6);  // 006F86E0 call [0x009223A0]
    c.esp = c.esp + 0x40u;  // 006F86E6 add esp, 0x40
    Push(c, 0x82DDA8u);  // 006F86E9 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 006F86EE lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006F86F7);  // 006F86F2 call 0x0011EB50
    Push(c, 0x81BA14u);  // 006F86F7 push 0x81BA14
    c.ecx = c.esp + 0x14u;  // 006F86FC lea ecx, [esp+0x14]
    W32(c.esp + 0x58u, 0x2u);  // 006F8700 mov dword ptr [esp+0x58], 0x02
    CallAt(c, 0x0011EB50, 0x006F870D);  // 006F8708 call 0x0011EB50
    Push(c, 0x0u);  // 006F870D push 0x00
    Push(c, 0x0u);  // 006F870F push 0x00
    c.ecx = c.esp + 0x1Cu;  // 006F8711 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 006F8715 push ecx
    c.edx = c.esp + 0x1Cu;  // 006F8716 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006F871A push edx
    W8(c.esp + 0x64u, uint8_t(0x3u));  // 006F871B mov byte ptr [esp+0x64], 0x03
    CallAt(c, R32(0x9221CCu), 0x006F8726);  // 006F8720 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 006F8726 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x18u, c.eax);  // 006F872C mov [esp+0x18], eax
    if (ua == ub) {  // 006F8730 jnz 0x006F873A
        W32(c.esp + 0x18u, 0x0u);  // 006F8732 mov dword ptr [esp+0x18], 0x00
    }
    c.ecx = c.esp + 0x10u;  // 006F873A lea ecx, [esp+0x10]
    W8(c.esp + 0x54u, uint8_t(0x2u));  // 006F873E mov byte ptr [esp+0x54], 0x02
    CallAt(c, 0x0011D640, 0x006F8748);  // 006F8743 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 006F8748 lea ecx, [esp+0x14]
    W32(c.esp + 0x54u, 0xFFFFFFFFu);  // 006F874C mov dword ptr [esp+0x54], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006F8759);  // 006F8754 call 0x0011D640
    Push(c, 0x82DDA8u);  // 006F8759 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 006F875E lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006F8767);  // 006F8762 call 0x0011EB50
    Push(c, 0x81B9F8u);  // 006F8767 push 0x81B9F8
    c.ecx = c.esp + 0x18u;  // 006F876C lea ecx, [esp+0x18]
    W32(c.esp + 0x58u, 0x4u);  // 006F8770 mov dword ptr [esp+0x58], 0x04
    CallAt(c, 0x0011EB50, 0x006F877D);  // 006F8778 call 0x0011EB50
    Push(c, 0x0u);  // 006F877D push 0x00
    Push(c, 0x0u);  // 006F877F push 0x00
    c.eax = c.esp + 0x18u;  // 006F8781 lea eax, [esp+0x18]
    Push(c, c.eax);  // 006F8785 push eax
    c.ecx = c.esp + 0x20u;  // 006F8786 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 006F878A push ecx
    W8(c.esp + 0x64u, uint8_t(0x5u));  // 006F878B mov byte ptr [esp+0x64], 0x05
    CallAt(c, R32(0x9221CCu), 0x006F8796);  // 006F8790 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 006F8796 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x1Cu, c.eax);  // 006F879C mov [esp+0x1C], eax
    if (ua == ub) {  // 006F87A0 jnz 0x006F87AA
        W32(c.esp + 0x1Cu, 0x0u);  // 006F87A2 mov dword ptr [esp+0x1C], 0x00
    }
    c.ecx = c.esp + 0x14u;  // 006F87AA lea ecx, [esp+0x14]
    W8(c.esp + 0x54u, uint8_t(0x4u));  // 006F87AE mov byte ptr [esp+0x54], 0x04
    CallAt(c, 0x0011D640, 0x006F87B8);  // 006F87B3 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 006F87B8 lea ecx, [esp+0x10]
    W32(c.esp + 0x54u, 0xFFFFFFFFu);  // 006F87BC mov dword ptr [esp+0x54], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006F87C9);  // 006F87C4 call 0x0011D640
    Push(c, c.esi);  // 006F87C9 push esi
    CallAt(c, 0x0011DB20, 0x006F87CF);  // 006F87CA call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006F87CF add esp, 0x04
    ua = c.eax;
    W32(c.esp + 0x10u, c.eax);  // 006F87D4 mov [esp+0x10], eax
    if (ua == 0) {  // 006F87D8 jnz 0x006F87E6
        W32(c.esp + 0x10u, 0x922E94u);  // 006F87DA mov dword ptr [esp+0x10], 0x922E94
        c.eax = R32(c.esp + 0x10u);  // 006F87E2 mov eax, [esp+0x10]
    }
    Push(c, 0x4C202FDEu);  // 006F87E6 push 0x4C202FDE
    c.ecx = c.eax;  // 006F87EB mov ecx, eax
    CallAt(c, 0x0011DB70, 0x006F87F2);  // 006F87ED call 0x0011DB70
    if (c.eax == 0) {  // 006F87F4 jnz 0x006F8813
        SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 006F87F6 mov dl, byte ptr [0x00922ED0]
        c.ecx = R32(c.esp + 0x10u);  // 006F87FC mov ecx, [esp+0x10]
        W8(c.esp + 0x14u, uint8_t((c.edx & 0xFF)));  // 006F8800 mov byte ptr [esp+0x14], dl
        c.eax = R32(c.esp + 0x14u);  // 006F8804 mov eax, [esp+0x14]
        Push(c, c.eax);  // 006F8808 push eax
        Push(c, 0x4C202FDEu);  // 006F8809 push 0x4C202FDE
        CallAt(c, 0x0011EA10, 0x006F8813);  // 006F880E call 0x0011EA10
    }
    Push(c, c.edi);  // 006F8813 push edi
    W8(c.eax, uint8_t(0x1u));  // 006F8814 mov byte ptr [eax], 0x01
    CallAt(c, 0x0011DB20, 0x006F881C);  // 006F8817 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006F881C add esp, 0x04
    ua = c.eax;
    W32(c.esp + 0x10u, c.eax);  // 006F8821 mov [esp+0x10], eax
    if (ua == 0) {  // 006F8825 jnz 0x006F8833
        W32(c.esp + 0x10u, 0x922E94u);  // 006F8827 mov dword ptr [esp+0x10], 0x922E94
        c.eax = R32(c.esp + 0x10u);  // 006F882F mov eax, [esp+0x10]
    }
    Push(c, 0x4C202FDEu);  // 006F8833 push 0x4C202FDE
    c.ecx = c.eax;  // 006F8838 mov ecx, eax
    CallAt(c, 0x0011DB70, 0x006F883F);  // 006F883A call 0x0011DB70
    if (c.eax == 0) {  // 006F8841 jnz 0x006F8860
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 006F8843 mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x14u, uint8_t((c.ecx & 0xFF)));  // 006F8849 mov byte ptr [esp+0x14], cl
        c.edx = R32(c.esp + 0x14u);  // 006F884D mov edx, [esp+0x14]
        c.ecx = R32(c.esp + 0x10u);  // 006F8851 mov ecx, [esp+0x10]
        Push(c, c.edx);  // 006F8855 push edx
        Push(c, 0x4C202FDEu);  // 006F8856 push 0x4C202FDE
        CallAt(c, 0x0011EA10, 0x006F8860);  // 006F885B call 0x0011EA10
    }
    Push(c, 0x1u);  // 006F8860 push 0x01
    Push(c, c.esi);  // 006F8862 push esi
    W8(c.eax, uint8_t(0x1u));  // 006F8863 mov byte ptr [eax], 0x01
    CallAt(c, R32(0x922E0Cu), 0x006F886C);  // 006F8866 call [0x00922E0C]
    Push(c, 0x1u);  // 006F886C push 0x01
    Push(c, c.edi);  // 006F886E push edi
    CallAt(c, R32(0x922E0Cu), 0x006F8875);  // 006F886F call [0x00922E0C]
    Push(c, 0x40800000u);  // 006F8875 push 0x40800000
    Push(c, c.esi);  // 006F887A push esi
    CallAt(c, R32(0x922DF4u), 0x006F8881);  // 006F887B call [0x00922DF4]
    Push(c, 0x40800000u);  // 006F8881 push 0x40800000
    Push(c, c.edi);  // 006F8886 push edi
    CallAt(c, R32(0x922DF4u), 0x006F888D);  // 006F8887 call [0x00922DF4]
    c.esp = c.esp + 0x20u;  // 006F888D add esp, 0x20
    Push(c, 0x81B9E4u);  // 006F8890 push 0x81B9E4
    c.ecx = c.esp + 0x28u;  // 006F8895 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x006F889E);  // 006F8899 call 0x0011EB50
    Push(c, 0x81B9D0u);  // 006F889E push 0x81B9D0
    c.ecx = c.esp + 0x24u;  // 006F88A3 lea ecx, [esp+0x24]
    W32(c.esp + 0x58u, 0x6u);  // 006F88A7 mov dword ptr [esp+0x58], 0x06
    CallAt(c, 0x0011EB50, 0x006F88B4);  // 006F88AF call 0x0011EB50
    Push(c, c.ecx);  // 006F88B4 push ecx
    c.eax = c.esp;  // 006F88B5 mov eax, esp
    W8(c.esp + 0x58u, uint8_t(0x7u));  // 006F88B7 mov byte ptr [esp+0x58], 0x07
    W32(c.esp + 0x30u, c.esp);  // 006F88BC mov [esp+0x30], esp
    W32(c.eax, c.esi);  // 006F88C0 mov [eax], esi
    CallAt(c, 0x006F2FF0, 0x006F88C7);  // 006F88C2 call 0x006F2FF0
    c.eax = c.esp + 0x1Cu;  // 006F88C7 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 006F88CB push eax
    Push(c, c.esi);  // 006F88CC push esi
    CallAt(c, R32(0x922688u), 0x006F88D3);  // 006F88CD call [0x00922688]
    c.esp = c.esp + 0x8u;  // 006F88D3 add esp, 0x08
    c.eax = c.esp;  // 006F88D6 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 006F88D8 mov [esp+0x30], esp
    W32(c.eax, c.esi);  // 006F88DC mov [eax], esi
    CallAt(c, 0x006F3080, 0x006F88E3);  // 006F88DE call 0x006F3080
    c.eax = c.esp;  // 006F88E3 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 006F88E5 mov [esp+0x30], esp
    W32(c.eax, c.edi);  // 006F88E9 mov [eax], edi
    CallAt(c, 0x006F2FF0, 0x006F88F0);  // 006F88EB call 0x006F2FF0
    c.ecx = c.esp + 0x20u;  // 006F88F0 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 006F88F4 push ecx
    Push(c, c.edi);  // 006F88F5 push edi
    CallAt(c, R32(0x922688u), 0x006F88FC);  // 006F88F6 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 006F88FC add esp, 0x08
    c.eax = c.esp;  // 006F88FF mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 006F8901 mov [esp+0x30], esp
    W32(c.eax, c.edi);  // 006F8905 mov [eax], edi
    CallAt(c, 0x006F3080, 0x006F890C);  // 006F8907 call 0x006F3080
    Push(c, 0x0u);  // 006F890C push 0x00
    Push(c, 0x0u);  // 006F890E push 0x00
    Push(c, 0x771308E0u);  // 006F8910 push 0x771308E0
    c.edx = c.esp + 0x34u;  // 006F8915 lea edx, [esp+0x34]
    Push(c, c.edx);  // 006F8919 push edx
    Push(c, c.ebp);  // 006F891A push ebp
    CallAt(c, R32(0x9221E4u), 0x006F8921);  // 006F891B call [0x009221E4]
    W32(c.esp + 0x40u, c.eax);  // 006F8921 mov [esp+0x40], eax
    c.esp = c.esp + 0x18u;  // 006F8925 add esp, 0x18
    c.eax = 0x771308E0u;  // 006F8928 mov eax, 0x771308E0
    Push(c, c.eax);  // 006F892D push eax
    Push(c, c.ecx);  // 006F892E push ecx
    c.eax = c.esp;  // 006F892F mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 006F8931 mov [esp+0x34], esp
    W32(c.eax, c.ebp);  // 006F8935 mov [eax], ebp
    CallAt(c, 0x0011E570, 0x006F893C);  // 006F8937 call 0x0011E570
    Push(c, 0x0u);  // 006F893C push 0x00
    Push(c, 0x0u);  // 006F893E push 0x00
    Push(c, 0x771308E0u);  // 006F8940 push 0x771308E0
    c.eax = c.esp + 0x34u;  // 006F8945 lea eax, [esp+0x34]
    Push(c, c.eax);  // 006F8949 push eax
    Push(c, c.ebx);  // 006F894A push ebx
    CallAt(c, R32(0x9221E4u), 0x006F8951);  // 006F894B call [0x009221E4]
    W32(c.esp + 0x48u, c.eax);  // 006F8951 mov [esp+0x48], eax
    c.esp = c.esp + 0x1Cu;  // 006F8955 add esp, 0x1C
    c.eax = 0x771308E0u;  // 006F8958 mov eax, 0x771308E0
    Push(c, c.eax);  // 006F895D push eax
    Push(c, c.ecx);  // 006F895E push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 006F895F mov [esp+0x1C], esp
    c.eax = c.esp;  // 006F8963 mov eax, esp
    W32(c.eax, c.ebx);  // 006F8965 mov [eax], ebx
    CallAt(c, 0x0011E570, 0x006F896C);  // 006F8967 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006F896C add esp, 0x08
    Push(c, 0x81B9C4u);  // 006F896F push 0x81B9C4
    c.ecx = c.esp + 0x18u;  // 006F8974 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006F897D);  // 006F8978 call 0x0011EB50
    c.eax = R32(c.esp + 0x14u);  // 006F897D mov eax, [esp+0x14]
    ua = c.eax;
    W8(c.esp + 0x54u, uint8_t(0x8u));  // 006F8983 mov byte ptr [esp+0x54], 0x08
    if (ua != 0) {  // 006F8988 jz 0x006F898F
        c.eax = c.eax + 0x6u;  // 006F898A add eax, 0x06
        goto loc_006F8991;  // 006F898D jmp 0x006F8991
    }
    c.eax = 0u;  // 006F898F xor eax, eax
loc_006F8991:
    Push(c, 0x1u);  // 006F8991 push 0x01
    Push(c, 0x3FC00000u);  // 006F8993 push 0x3FC00000
    Push(c, 0x3F800000u);  // 006F8998 push 0x3F800000
    Push(c, 0xF91F45AAu);  // 006F899D push 0xF91F45AA
    Push(c, c.eax);  // 006F89A2 push eax
    CallAt(c, R32(0x922A30u), 0x006F89A9);  // 006F89A3 call [0x00922A30]
    c.esp = c.esp + 0x14u;  // 006F89A9 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 006F89AC lea ecx, [esp+0x14]
    W32(c.esp + 0x10u, c.eax);  // 006F89B0 mov [esp+0x10], eax
    W8(c.esp + 0x54u, uint8_t(0x7u));  // 006F89B4 mov byte ptr [esp+0x54], 0x07
    CallAt(c, 0x0011D640, 0x006F89BE);  // 006F89B9 call 0x0011D640
    c.eax = R32(0x921FDCu);  // 006F89BE mov eax, [0x00921FDC]
    if (c.eax != 0) {  // 006F89C5 jz 0x006F89CC
        c.ecx = c.eax + 0x4u;  // 006F89C7 lea ecx, [eax+0x04]
        goto loc_006F89CE;  // 006F89CA jmp 0x006F89CE
    }
    c.ecx = 0u;  // 006F89CC xor ecx, ecx
loc_006F89CE:
    c.eax = 0xF91F45AAu;  // 006F89CE mov eax, 0xF91F45AA
    Push(c, c.eax);  // 006F89D3 push eax
    Push(c, c.ecx);  // 006F89D4 push ecx
    c.ecx = R32(c.ecx);  // 006F89D5 mov ecx, [ecx]
    c.eax = c.esp;  // 006F89D7 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006F89D9 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 006F89DD mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006F89E4);  // 006F89DF call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006F89E4 add esp, 0x08
    Push(c, 0x7F6024u);  // 006F89E7 push 0x7F6024
    c.ecx = c.esp + 0x18u;  // 006F89EC lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006F89F5);  // 006F89F0 call 0x0011EB50
    Push(c, c.ecx);  // 006F89F5 push ecx
    c.edx = c.esp + 0x18u;  // 006F89F6 lea edx, [esp+0x18]
    c.ecx = c.esp;  // 006F89FA mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 006F89FC mov [esp+0x34], esp
    Push(c, c.edx);  // 006F8A00 push edx
    W8(c.esp + 0x5Cu, uint8_t(0x9u));  // 006F8A01 mov byte ptr [esp+0x5C], 0x09
    CallAt(c, 0x0011D5E0, 0x006F8A0B);  // 006F8A06 call 0x0011D5E0
    Push(c, c.esi);  // 006F8A0B push esi
    CallAt(c, R32(0x922C44u), 0x006F8A12);  // 006F8A0C call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 006F8A12 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 006F8A15 lea ecx, [esp+0x14]
    W8(c.esp + 0x54u, uint8_t(0x7u));  // 006F8A19 mov byte ptr [esp+0x54], 0x07
    CallAt(c, 0x0011D640, 0x006F8A23);  // 006F8A1E call 0x0011D640
    Push(c, 0x7F602Cu);  // 006F8A23 push 0x7F602C
    c.ecx = c.esp + 0x18u;  // 006F8A28 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006F8A31);  // 006F8A2C call 0x0011EB50
    Push(c, c.ecx);  // 006F8A31 push ecx
    c.eax = c.esp + 0x18u;  // 006F8A32 lea eax, [esp+0x18]
    c.ecx = c.esp;  // 006F8A36 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 006F8A38 mov [esp+0x34], esp
    Push(c, c.eax);  // 006F8A3C push eax
    W8(c.esp + 0x5Cu, uint8_t(0xAu));  // 006F8A3D mov byte ptr [esp+0x5C], 0x0A
    CallAt(c, 0x0011D5E0, 0x006F8A47);  // 006F8A42 call 0x0011D5E0
    Push(c, c.edi);  // 006F8A47 push edi
    CallAt(c, R32(0x922C44u), 0x006F8A4E);  // 006F8A48 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 006F8A4E add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 006F8A51 lea ecx, [esp+0x14]
    W8(c.esp + 0x54u, uint8_t(0x7u));  // 006F8A55 mov byte ptr [esp+0x54], 0x07
    CallAt(c, 0x0011D640, 0x006F8A5F);  // 006F8A5A call 0x0011D640
    Push(c, 0x81B9BCu);  // 006F8A5F push 0x81B9BC
    c.ecx = c.esp + 0x18u;  // 006F8A64 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006F8A6D);  // 006F8A68 call 0x0011EB50
    Push(c, c.ecx);  // 006F8A6D push ecx
    c.edx = c.esp + 0x18u;  // 006F8A6E lea edx, [esp+0x18]
    c.ecx = c.esp;  // 006F8A72 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 006F8A74 mov [esp+0x34], esp
    Push(c, c.edx);  // 006F8A78 push edx
    W8(c.esp + 0x5Cu, uint8_t(0xBu));  // 006F8A79 mov byte ptr [esp+0x5C], 0x0B
    CallAt(c, 0x0011D5E0, 0x006F8A83);  // 006F8A7E call 0x0011D5E0
    Push(c, c.ebp);  // 006F8A83 push ebp
    CallAt(c, R32(0x922C44u), 0x006F8A8A);  // 006F8A84 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 006F8A8A add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 006F8A8D lea ecx, [esp+0x14]
    W8(c.esp + 0x54u, uint8_t(0x7u));  // 006F8A91 mov byte ptr [esp+0x54], 0x07
    CallAt(c, 0x0011D640, 0x006F8A9B);  // 006F8A96 call 0x0011D640
    Push(c, 0x81B9B4u);  // 006F8A9B push 0x81B9B4
    c.ecx = c.esp + 0x18u;  // 006F8AA0 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006F8AA9);  // 006F8AA4 call 0x0011EB50
    Push(c, c.ecx);  // 006F8AA9 push ecx
    c.eax = c.esp + 0x18u;  // 006F8AAA lea eax, [esp+0x18]
    c.ecx = c.esp;  // 006F8AAE mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 006F8AB0 mov [esp+0x34], esp
    Push(c, c.eax);  // 006F8AB4 push eax
    W8(c.esp + 0x5Cu, uint8_t(0xCu));  // 006F8AB5 mov byte ptr [esp+0x5C], 0x0C
    CallAt(c, 0x0011D5E0, 0x006F8ABF);  // 006F8ABA call 0x0011D5E0
    Push(c, c.ebx);  // 006F8ABF push ebx
    CallAt(c, R32(0x922C44u), 0x006F8AC6);  // 006F8AC0 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 006F8AC6 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 006F8AC9 lea ecx, [esp+0x14]
    W8(c.esp + 0x54u, uint8_t(0x7u));  // 006F8ACD mov byte ptr [esp+0x54], 0x07
    CallAt(c, 0x0011D640, 0x006F8AD7);  // 006F8AD2 call 0x0011D640
    Push(c, c.ebp);  // 006F8AD7 push ebp
    CallAt(c, R32(0x922574u), 0x006F8ADE);  // 006F8AD8 call [0x00922574]
    Push(c, c.ebx);  // 006F8ADE push ebx
    CallAt(c, R32(0x922574u), 0x006F8AE5);  // 006F8ADF call [0x00922574]
    c.ecx = R32(c.esp + 0x18u);  // 006F8AE5 mov ecx, [esp+0x18]
    Push(c, 0x0u);  // 006F8AE9 push 0x00
    Push(c, 0x9CF7732Fu);  // 006F8AEB push 0x9CF7732F
    Push(c, c.ecx);  // 006F8AF0 push ecx
    CallAt(c, R32(0x922A34u), 0x006F8AF7);  // 006F8AF1 call [0x00922A34]
    c.edx = R32(c.esp + 0x3Cu);  // 006F8AF7 mov edx, [esp+0x3C]
    Push(c, c.edx);  // 006F8AFB push edx
    CallAt(c, R32(0x9221ECu), 0x006F8B02);  // 006F8AFC call [0x009221EC]
    c.eax = R32(c.esp + 0x44u);  // 006F8B02 mov eax, [esp+0x44]
    Push(c, c.eax);  // 006F8B06 push eax
    CallAt(c, R32(0x9221ECu), 0x006F8B0D);  // 006F8B07 call [0x009221EC]
    c.eax = R32(0x921FDCu);  // 006F8B0D mov eax, [0x00921FDC]
    c.esp = c.esp + 0x1Cu;  // 006F8B12 add esp, 0x1C
    if (c.eax != 0) {  // 006F8B17 jz 0x006F8B1E
        c.ecx = c.eax + 0x4u;  // 006F8B19 lea ecx, [eax+0x04]
        goto loc_006F8B20;  // 006F8B1C jmp 0x006F8B20
    }
    c.ecx = 0u;  // 006F8B1E xor ecx, ecx
loc_006F8B20:
    c.eax = 0x9CF7732Fu;  // 006F8B20 mov eax, 0x9CF7732F
    Push(c, c.eax);  // 006F8B25 push eax
    Push(c, c.ecx);  // 006F8B26 push ecx
    c.ecx = R32(c.ecx);  // 006F8B27 mov ecx, [ecx]
    c.eax = c.esp;  // 006F8B29 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 006F8B2B mov [esp+0x38], esp
    W32(c.eax, c.ecx);  // 006F8B2F mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006F8B36);  // 006F8B31 call 0x0011E570
    c.edx = c.esp + 0x48u;  // 006F8B36 lea edx, [esp+0x48]
    Push(c, c.esi);  // 006F8B3A push esi
    Push(c, c.edx);  // 006F8B3B push edx
    CallAt(c, R32(0x922B20u), 0x006F8B42);  // 006F8B3C call [0x00922B20]
    c.ecx = R32(c.eax);  // 006F8B42 mov ecx, [eax]
    W32(c.esp + 0x44u, c.ecx);  // 006F8B44 mov [esp+0x44], ecx
    c.edx = R32(c.eax + 0x4u);  // 006F8B48 mov edx, [eax+0x04]
    c.ecx = c.esp + 0x44u;  // 006F8B4B lea ecx, [esp+0x44]
    W32(c.esp + 0x48u, c.edx);  // 006F8B4F mov [esp+0x48], edx
    c.eax = R32(c.eax + 0x8u);  // 006F8B53 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 006F8B56 push ecx
    Push(c, c.esi);  // 006F8B57 push esi
    W32(c.esp + 0x54u, c.eax);  // 006F8B58 mov [esp+0x54], eax
    CallAt(c, R32(0x922684u), 0x006F8B62);  // 006F8B5C call [0x00922684]
    c.edx = c.esp + 0x58u;  // 006F8B62 lea edx, [esp+0x58]
    Push(c, c.edi);  // 006F8B66 push edi
    Push(c, c.edx);  // 006F8B67 push edx
    CallAt(c, R32(0x922B20u), 0x006F8B6E);  // 006F8B68 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006F8B6E mov ecx, [eax]
    W32(c.esp + 0x54u, c.ecx);  // 006F8B70 mov [esp+0x54], ecx
    c.edx = R32(c.eax + 0x4u);  // 006F8B74 mov edx, [eax+0x04]
    c.ecx = c.esp + 0x54u;  // 006F8B77 lea ecx, [esp+0x54]
    W32(c.esp + 0x58u, c.edx);  // 006F8B7B mov [esp+0x58], edx
    c.eax = R32(c.eax + 0x8u);  // 006F8B7F mov eax, [eax+0x08]
    Push(c, c.ecx);  // 006F8B82 push ecx
    Push(c, c.edi);  // 006F8B83 push edi
    W32(c.esp + 0x64u, c.eax);  // 006F8B84 mov [esp+0x64], eax
    CallAt(c, R32(0x922684u), 0x006F8B8E);  // 006F8B88 call [0x00922684]
    Push(c, c.esi);  // 006F8B8E push esi
    CallAt(c, 0x0011DB20, 0x006F8B94);  // 006F8B8F call 0x0011DB20
    c.ebx = c.eax;  // 006F8B94 mov ebx, eax
    c.esp = c.esp + 0x2Cu;  // 006F8B96 add esp, 0x2C
    if (c.ebx == 0) {  // 006F8B9B jnz 0x006F8BA2
        c.ebx = 0x922E94u;  // 006F8B9D mov ebx, 0x922E94
    }
    Push(c, 0x4C202FDEu);  // 006F8BA2 push 0x4C202FDE
    c.ecx = c.ebx;  // 006F8BA7 mov ecx, ebx
    CallAt(c, 0x0011DB70, 0x006F8BAE);  // 006F8BA9 call 0x0011DB70
    if (c.eax == 0) {  // 006F8BB0 jnz 0x006F8BCD
        SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 006F8BB2 mov dl, byte ptr [0x00922ED0]
        W8(c.esp + 0x2Cu, uint8_t((c.edx & 0xFF)));  // 006F8BB8 mov byte ptr [esp+0x2C], dl
        c.eax = R32(c.esp + 0x2Cu);  // 006F8BBC mov eax, [esp+0x2C]
        Push(c, c.eax);  // 006F8BC0 push eax
        Push(c, 0x4C202FDEu);  // 006F8BC1 push 0x4C202FDE
        c.ecx = c.ebx;  // 006F8BC6 mov ecx, ebx
        CallAt(c, 0x0011EA10, 0x006F8BCD);  // 006F8BC8 call 0x0011EA10
    }
    Push(c, c.edi);  // 006F8BCD push edi
    W8(c.eax, uint8_t(0x0u));  // 006F8BCE mov byte ptr [eax], 0x00
    CallAt(c, 0x0011DB20, 0x006F8BD6);  // 006F8BD1 call 0x0011DB20
    c.ebx = c.eax;  // 006F8BD6 mov ebx, eax
    c.esp = c.esp + 0x4u;  // 006F8BD8 add esp, 0x04
    if (c.ebx == 0) {  // 006F8BDD jnz 0x006F8BE4
        c.ebx = 0x922E94u;  // 006F8BDF mov ebx, 0x922E94
    }
    Push(c, 0x4C202FDEu);  // 006F8BE4 push 0x4C202FDE
    c.ecx = c.ebx;  // 006F8BE9 mov ecx, ebx
    CallAt(c, 0x0011DB70, 0x006F8BF0);  // 006F8BEB call 0x0011DB70
    if (c.eax == 0) {  // 006F8BF2 jnz 0x006F8C0F
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 006F8BF4 mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x2Cu, uint8_t((c.ecx & 0xFF)));  // 006F8BFA mov byte ptr [esp+0x2C], cl
        c.edx = R32(c.esp + 0x2Cu);  // 006F8BFE mov edx, [esp+0x2C]
        Push(c, c.edx);  // 006F8C02 push edx
        Push(c, 0x4C202FDEu);  // 006F8C03 push 0x4C202FDE
        c.ecx = c.ebx;  // 006F8C08 mov ecx, ebx
        CallAt(c, 0x0011EA10, 0x006F8C0F);  // 006F8C0A call 0x0011EA10
    }
    Push(c, 0x0u);  // 006F8C0F push 0x00
    Push(c, c.esi);  // 006F8C11 push esi
    W8(c.eax, uint8_t(0x0u));  // 006F8C12 mov byte ptr [eax], 0x00
    CallAt(c, R32(0x922E0Cu), 0x006F8C1B);  // 006F8C15 call [0x00922E0C]
    Push(c, 0x0u);  // 006F8C1B push 0x00
    Push(c, c.edi);  // 006F8C1D push edi
    CallAt(c, R32(0x922E0Cu), 0x006F8C24);  // 006F8C1E call [0x00922E0C]
    c.eax = R32(0x921FDCu);  // 006F8C24 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x10u;  // 006F8C29 add esp, 0x10
    if (c.eax != 0) {  // 006F8C2E jz 0x006F8C35
        c.eax = c.eax + 0x4u;  // 006F8C30 add eax, 0x04
        goto loc_006F8C37;  // 006F8C33 jmp 0x006F8C37
    }
    c.eax = 0u;  // 006F8C35 xor eax, eax
loc_006F8C37:
    c.eax = R32(c.eax);  // 006F8C37 mov eax, [eax]
    Push(c, 0x75B6B8EFu);  // 006F8C39 push 0x75B6B8EF
    Push(c, c.eax);  // 006F8C3E push eax
    CallAt(c, R32(0x9221A4u), 0x006F8C45);  // 006F8C3F call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 006F8C45 add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 006F8C48 lea ecx, [esp+0x20]
    W8(c.esp + 0x54u, uint8_t(0x6u));  // 006F8C4C mov byte ptr [esp+0x54], 0x06
    CallAt(c, 0x0011D640, 0x006F8C56);  // 006F8C51 call 0x0011D640
    c.ecx = c.esp + 0x24u;  // 006F8C56 lea ecx, [esp+0x24]
    W32(c.esp + 0x54u, 0xFFFFFFFFu);  // 006F8C5A mov dword ptr [esp+0x54], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006F8C67);  // 006F8C62 call 0x0011D640
    c.ecx = R32(c.esp + 0x4Cu);  // 006F8C67 mov ecx, [esp+0x4C]
    c.edi = Pop(c);  // 006F8C6B pop edi
    c.esi = Pop(c);  // 006F8C6C pop esi
    c.ebp = Pop(c);  // 006F8C6D pop ebp
    W32(c.fs_base, c.ecx);  // 006F8C6E mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006F8C75 pop ebx
    c.esp = c.esp + 0x48u;  // 006F8C76 add esp, 0x48
    return Ret(c);  // 006F8C79 ret
}

// BroLvl_mons1_Event5MortarWalk (006FCCF0): calls StringMap_Index_PROLOGUE_461120, StringMap_Index_PROLOGUE_461120 ("artillery_water"), StringMap_Index_PROLOGUE_461120, StringMap_Index_PROLOGUE_461120 ("artillery_dirt"), Scr_Wait, the script interface's GScr_GetEntArray ("event5_mortarFX"), DynArray_ReserveString_PROLOGUE, DynArray_ReserveString_PROLOGUE ("event5_mortarWalk_0"), DynArray_ReserveString_PROLOGUE ("event5_mortarWalk_1"), DynArray_ReserveString_PROLOGUE ("event5_mortarWalk_2"), DynArray_ReserveString_PROLOGUE ("event5_mortarWalk_3"), DynArray_ReserveString_PROLOGUE ("event5_mortarWalk_4"), DynArray_ReserveString_PROLOGUE ("event5_mortarWalk_5"), the script interface's GScr_GetEntArray, ScrCall_ScrEnt_GetScriptNoteworthy (2 times), the script interface's Scr_RandomFloatRange ("water"), the script interface's Scr_RandomFloatRange, the script interface's ScrEnt_GetOrigin, the script interface's GScr_Spawn ("script_origin"), DynArray_PushBack, the script interface's ScrEnt_GetAngles ("mf_20_mortar_w.effect"), the script interface's Ent_PlaySoundWithNotify, the script interface's GScr_PlaySound ("Mortar_fire"), Scr_Wait, Mission_Call15C390Then16FA40, Scr_Wait, the script interface's ScrEnt_GetAngles ("mf_20_mortar_w.effect"), the script interface's Ent_PlaySoundWithNotify, Scr_Wait, Mission_Call15C390Then16FA40, Scr_Wait (2 times), DynArray_Resize, the script interface's GScr_Delete, Scr_Free (2 times); sets to 1 the bytes +0xA4, +0xA0, +0x44, +0xA0, +0xA0, +0xA0, +0xA0 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_mons1_Event5MortarWalk(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006FCCF0 push 0xFFFFFFFF
    Push(c, 0x36206Au);  // 006FCCF2 push 0x36206A
    c.eax = R32(c.fs_base);  // 006FCCF7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006FCCFD push eax
    W32(c.fs_base, c.esp);  // 006FCCFE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x88u;  // 006FCD05 sub esp, 0x88
    Push(c, c.ebx);  // 006FCD0B push ebx
    Push(c, c.ebp);  // 006FCD0C push ebp
    Push(c, c.esi);  // 006FCD0D push esi
    Push(c, c.edi);  // 006FCD0E push edi
    c.edi = 0u;  // 006FCD0F xor edi, edi
    W32(c.esp + 0x24u, c.edi);  // 006FCD11 mov [esp+0x24], edi
    W32(c.esp + 0x18u, c.edi);  // 006FCD15 mov [esp+0x18], edi
    W32(c.esp + 0x1Cu, c.edi);  // 006FCD19 mov [esp+0x1C], edi
    W32(c.esp + 0x20u, c.edi);  // 006FCD1D mov [esp+0x20], edi
    LoadSS(c, 0, R32(0x922EB8u));  // 006FCD21 movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0xA0u, c.edi);  // 006FCD29 mov [esp+0xA0], edi
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 006FCD30 movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 006FCD36 movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 006FCD3C movss [esp+0x5C], xmm0
    W32(c.esp + 0x30u, c.edi);  // 006FCD42 mov [esp+0x30], edi
    W32(c.esp + 0x34u, c.edi);  // 006FCD46 mov [esp+0x34], edi
    W32(c.esp + 0x38u, c.edi);  // 006FCD4A mov [esp+0x38], edi
    c.ecx = R32(0x921FDCu);  // 006FCD4E mov ecx, [0x00921FDC]
    c.eax = c.esp + 0x10u;  // 006FCD54 lea eax, [esp+0x10]
    c.esi = 0x8C7CA2FFu;  // 006FCD58 mov esi, 0x8C7CA2FF
    Push(c, c.eax);  // 006FCD5D push eax
    c.ecx = c.ecx + 0x488u;  // 006FCD5E add ecx, 0x488
    W8(c.esp + 0xA4u, uint8_t(0x1u));  // 006FCD64 mov byte ptr [esp+0xA4], 0x01
    W8(c.esp + 0x48u, uint8_t(0x0u));  // 006FCD6C mov byte ptr [esp+0x48], 0x00
    W32(c.esp + 0x14u, c.esi);  // 006FCD71 mov [esp+0x14], esi
    CallAt(c, 0x00461120, 0x006FCD7A);  // 006FCD75 call 0x00461120
    if (R32(c.eax) == c.edi) {  // 006FCD7C jnz 0x006FCDA4
        Push(c, 0x7F7ABCu);  // 006FCD7E push 0x7F7ABC
        c.ecx = c.esp + 0x14u;  // 006FCD83 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 006FCD87 push ecx
        c.ecx = R32(0x921FDCu);  // 006FCD88 mov ecx, [0x00921FDC]
        c.ecx = c.ecx + 0x488u;  // 006FCD8E add ecx, 0x488
        W32(c.esp + 0x18u, c.esi);  // 006FCD94 mov [esp+0x18], esi
        CallAt(c, 0x00461120, 0x006FCD9D);  // 006FCD98 call 0x00461120
        c.ecx = c.eax;  // 006FCD9D mov ecx, eax
        CallAt(c, 0x0011DD20, 0x006FCDA4);  // 006FCD9F call 0x0011DD20
    }
    c.ecx = R32(0x921FDCu);  // 006FCDA4 mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x10u;  // 006FCDAA lea edx, [esp+0x10]
    c.esi = 0xD4F7F8B4u;  // 006FCDAE mov esi, 0xD4F7F8B4
    Push(c, c.edx);  // 006FCDB3 push edx
    c.ecx = c.ecx + 0x488u;  // 006FCDB4 add ecx, 0x488
    W32(c.esp + 0x14u, c.esi);  // 006FCDBA mov [esp+0x14], esi
    CallAt(c, 0x00461120, 0x006FCDC3);  // 006FCDBE call 0x00461120
    if (R32(c.eax) == c.edi) {  // 006FCDC5 jnz 0x006FCDED
        c.ecx = R32(0x921FDCu);  // 006FCDC7 mov ecx, [0x00921FDC]
        Push(c, 0x7F7C7Cu);  // 006FCDCD push 0x7F7C7C
        c.eax = c.esp + 0x14u;  // 006FCDD2 lea eax, [esp+0x14]
        Push(c, c.eax);  // 006FCDD6 push eax
        c.ecx = c.ecx + 0x488u;  // 006FCDD7 add ecx, 0x488
        W32(c.esp + 0x18u, c.esi);  // 006FCDDD mov [esp+0x18], esi
        CallAt(c, 0x00461120, 0x006FCDE6);  // 006FCDE1 call 0x00461120
        c.ecx = c.eax;  // 006FCDE6 mov ecx, eax
        CallAt(c, 0x0011DD20, 0x006FCDED);  // 006FCDE8 call 0x0011DD20
    }
    c.ecx = R32(0x921FDCu);  // 006FCDED mov ecx, [0x00921FDC]
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x93Cu)));  // 006FCDF3 mov al, byte ptr [ecx+0x93C]
    if ((c.eax & 0xFF) != 0) goto loc_006FCE1D;  // 006FCDFB jnz 0x006FCE1D
    c.ecx = c.ecx;  // 006FCDFD lea ecx, [ecx]
loc_006FCE00:
    Push(c, 0x3DCCCCCDu);  // 006FCE00 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x006FCE0A);  // 006FCE05 call 0x0011E4F0
    c.edx = R32(0x921FDCu);  // 006FCE0A mov edx, [0x00921FDC]
    SetLow8(c.eax, uint32_t(R8(c.edx + 0x93Cu)));  // 006FCE10 mov al, byte ptr [edx+0x93C]
    c.esp = c.esp + 0x4u;  // 006FCE16 add esp, 0x04
    if ((c.eax & 0xFF) == 0) goto loc_006FCE00;  // 006FCE1B jz 0x006FCE00
loc_006FCE1D:
    Push(c, 0x81BDA0u);  // 006FCE1D push 0x81BDA0
    c.ecx = c.esp + 0x30u;  // 006FCE22 lea ecx, [esp+0x30]
    CallAt(c, 0x0011EB50, 0x006FCE2B);  // 006FCE26 call 0x0011EB50
    Push(c, c.edi);  // 006FCE2B push edi
    Push(c, c.edi);  // 006FCE2C push edi
    Push(c, c.edi);  // 006FCE2D push edi
    c.eax = c.esp + 0x38u;  // 006FCE2E lea eax, [esp+0x38]
    Push(c, 0xD786B4Cu);  // 006FCE32 push 0xD786B4C
    Push(c, c.eax);  // 006FCE37 push eax
    W8(c.esp + 0xB4u, uint8_t(0x2u));  // 006FCE38 mov byte ptr [esp+0xB4], 0x02
    CallAt(c, R32(0x9221C4u), 0x006FCE46);  // 006FCE40 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006FCE46 add esp, 0x14
    c.ecx = c.esp + 0x2Cu;  // 006FCE49 lea ecx, [esp+0x2C]
    c.edi = c.eax;  // 006FCE4D mov edi, eax
    W8(c.esp + 0xA0u, uint8_t(0x1u));  // 006FCE4F mov byte ptr [esp+0xA0], 0x01
    CallAt(c, 0x0011D640, 0x006FCE5C);  // 006FCE57 call 0x0011D640
    Push(c, 0x4u);  // 006FCE5C push 0x04
    Push(c, 0x1u);  // 006FCE5E push 0x01
    c.ecx = c.esp + 0x20u;  // 006FCE60 lea ecx, [esp+0x20]
    CallAt(c, 0x0045C2E0, 0x006FCE69);  // 006FCE64 call 0x0045C2E0
    c.ebp = R32(c.esp + 0x18u);  // 006FCE69 mov ebp, [esp+0x18]
    Push(c, 0x81BD8Cu);  // 006FCE6D push 0x81BD8C
    c.ecx = c.ebp;  // 006FCE72 mov ecx, ebp
    CallAt(c, 0x0011DD20, 0x006FCE79);  // 006FCE74 call 0x0011DD20
    c.ebx = R32(c.esp + 0x20u);  // 006FCE79 mov ebx, [esp+0x20]
    if (c.ebx > 0x1u) {  // 006FCE80 jbe 0x006FCE87
        c.ecx = c.ebp + 0x4u;  // 006FCE82 lea ecx, [ebp+0x04]
        goto loc_006FCEA3;  // 006FCE85 jmp 0x006FCEA3
    }
    Push(c, 0x5u);  // 006FCE87 push 0x05
    Push(c, 0x2u);  // 006FCE89 push 0x02
    c.ecx = c.esp + 0x20u;  // 006FCE8B lea ecx, [esp+0x20]
    CallAt(c, 0x0045C2E0, 0x006FCE94);  // 006FCE8F call 0x0045C2E0
    c.ecx = R32(c.esp + 0x18u);  // 006FCE94 mov ecx, [esp+0x18]
    c.ebx = R32(c.esp + 0x20u);  // 006FCE98 mov ebx, [esp+0x20]
    c.ebp = R32(c.esp + 0x18u);  // 006FCE9C mov ebp, [esp+0x18]
    c.ecx = c.ecx + 0x4u;  // 006FCEA0 add ecx, 0x04
loc_006FCEA3:
    Push(c, 0x81BD78u);  // 006FCEA3 push 0x81BD78
    CallAt(c, 0x0011DD20, 0x006FCEAD);  // 006FCEA8 call 0x0011DD20
    if (c.ebx > 0x2u) {  // 006FCEB0 jbe 0x006FCEB7
        c.ecx = c.ebp + 0x8u;  // 006FCEB2 lea ecx, [ebp+0x08]
        goto loc_006FCED3;  // 006FCEB5 jmp 0x006FCED3
    }
    Push(c, 0x6u);  // 006FCEB7 push 0x06
    Push(c, 0x3u);  // 006FCEB9 push 0x03
    c.ecx = c.esp + 0x20u;  // 006FCEBB lea ecx, [esp+0x20]
    CallAt(c, 0x0045C2E0, 0x006FCEC4);  // 006FCEBF call 0x0045C2E0
    c.ecx = R32(c.esp + 0x18u);  // 006FCEC4 mov ecx, [esp+0x18]
    c.ebx = R32(c.esp + 0x20u);  // 006FCEC8 mov ebx, [esp+0x20]
    c.ebp = R32(c.esp + 0x18u);  // 006FCECC mov ebp, [esp+0x18]
    c.ecx = c.ecx + 0x8u;  // 006FCED0 add ecx, 0x08
loc_006FCED3:
    Push(c, 0x81BD64u);  // 006FCED3 push 0x81BD64
    CallAt(c, 0x0011DD20, 0x006FCEDD);  // 006FCED8 call 0x0011DD20
    if (c.ebx > 0x3u) {  // 006FCEE0 jbe 0x006FCEE7
        c.ecx = c.ebp + 0xCu;  // 006FCEE2 lea ecx, [ebp+0x0C]
        goto loc_006FCF03;  // 006FCEE5 jmp 0x006FCF03
    }
    Push(c, 0x7u);  // 006FCEE7 push 0x07
    Push(c, 0x4u);  // 006FCEE9 push 0x04
    c.ecx = c.esp + 0x20u;  // 006FCEEB lea ecx, [esp+0x20]
    CallAt(c, 0x0045C2E0, 0x006FCEF4);  // 006FCEEF call 0x0045C2E0
    c.ecx = R32(c.esp + 0x18u);  // 006FCEF4 mov ecx, [esp+0x18]
    c.ebx = R32(c.esp + 0x20u);  // 006FCEF8 mov ebx, [esp+0x20]
    c.ebp = R32(c.esp + 0x18u);  // 006FCEFC mov ebp, [esp+0x18]
    c.ecx = c.ecx + 0xCu;  // 006FCF00 add ecx, 0x0C
loc_006FCF03:
    Push(c, 0x81BD50u);  // 006FCF03 push 0x81BD50
    CallAt(c, 0x0011DD20, 0x006FCF0D);  // 006FCF08 call 0x0011DD20
    if (c.ebx > 0x4u) {  // 006FCF10 jbe 0x006FCF17
        c.ecx = c.ebp + 0x10u;  // 006FCF12 lea ecx, [ebp+0x10]
        goto loc_006FCF33;  // 006FCF15 jmp 0x006FCF33
    }
    Push(c, 0x8u);  // 006FCF17 push 0x08
    Push(c, 0x5u);  // 006FCF19 push 0x05
    c.ecx = c.esp + 0x20u;  // 006FCF1B lea ecx, [esp+0x20]
    CallAt(c, 0x0045C2E0, 0x006FCF24);  // 006FCF1F call 0x0045C2E0
    c.ecx = R32(c.esp + 0x18u);  // 006FCF24 mov ecx, [esp+0x18]
    c.ebx = R32(c.esp + 0x20u);  // 006FCF28 mov ebx, [esp+0x20]
    c.ebp = R32(c.esp + 0x18u);  // 006FCF2C mov ebp, [esp+0x18]
    c.ecx = c.ecx + 0x10u;  // 006FCF30 add ecx, 0x10
loc_006FCF33:
    Push(c, 0x81BD3Cu);  // 006FCF33 push 0x81BD3C
    CallAt(c, 0x0011DD20, 0x006FCF3D);  // 006FCF38 call 0x0011DD20
    if (c.ebx > 0x5u) {  // 006FCF40 jbe 0x006FCF47
        c.ecx = c.ebp + 0x14u;  // 006FCF42 lea ecx, [ebp+0x14]
        goto loc_006FCF63;  // 006FCF45 jmp 0x006FCF63
    }
    Push(c, 0x9u);  // 006FCF47 push 0x09
    Push(c, 0x6u);  // 006FCF49 push 0x06
    c.ecx = c.esp + 0x20u;  // 006FCF4B lea ecx, [esp+0x20]
    CallAt(c, 0x0045C2E0, 0x006FCF54);  // 006FCF4F call 0x0045C2E0
    c.ecx = R32(c.esp + 0x18u);  // 006FCF54 mov ecx, [esp+0x18]
    c.ebx = R32(c.esp + 0x20u);  // 006FCF58 mov ebx, [esp+0x20]
    c.ebp = R32(c.esp + 0x18u);  // 006FCF5C mov ebp, [esp+0x18]
    c.ecx = c.ecx + 0x14u;  // 006FCF60 add ecx, 0x14
loc_006FCF63:
    Push(c, 0x81BD28u);  // 006FCF63 push 0x81BD28
    CallAt(c, 0x0011DD20, 0x006FCF6D);  // 006FCF68 call 0x0011DD20
    c.esi = 0u;  // 006FCF6D xor esi, esi
    c.eax = 0u;  // 006FCF6F xor eax, eax
    SetLow8(c.eax, (int32_t(c.ebx) > 0) ? 1u : 0u);  // 006FCF73 setnle al
    W32(c.esp + 0x2Cu, c.esi);  // 006FCF76 mov [esp+0x2C], esi
    if (c.eax == 0) goto loc_006FD481;  // 006FCF7C jz 0x006FD481
loc_006FCF82:
    c.ecx = R32(0x921FDCu);  // 006FCF82 mov ecx, [0x00921FDC]
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x92Cu)));  // 006FCF88 mov al, byte ptr [ecx+0x92C]
    if ((c.eax & 0xFF) != 0) goto loc_006FD2E5;  // 006FCF90 jnz 0x006FD2E5
    ua = c.esi; ub = c.ebx;
    c.ebp = 0xD4F7F8B4u;  // 006FCF98 mov ebp, 0xD4F7F8B4
    if (ua >= ub) {  // 006FCF9D jb 0x006FCFB0
        c.eax = c.esi + 0x1u;  // 006FCF9F lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 006FCFA2 lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 006FCFA5 push ecx
        Push(c, c.eax);  // 006FCFA6 push eax
        c.ecx = c.esp + 0x20u;  // 006FCFA7 lea ecx, [esp+0x20]
        CallAt(c, 0x0045C2E0, 0x006FCFB0);  // 006FCFAB call 0x0045C2E0
    }
    c.edx = R32(c.esp + 0x18u);  // 006FCFB0 mov edx, [esp+0x18]
    Push(c, 0x0u);  // 006FCFB4 push 0x00
    Push(c, 0x0u);  // 006FCFB6 push 0x00
    Push(c, 0x0u);  // 006FCFB8 push 0x00
    c.eax = c.edx + c.esi * 4;  // 006FCFBA lea eax, [edx+esi*4]
    Push(c, 0xD786B4Cu);  // 006FCFBD push 0xD786B4C
    Push(c, c.eax);  // 006FCFC2 push eax
    CallAt(c, R32(0x9221C4u), 0x006FCFC9);  // 006FCFC3 call [0x009221C4]
    c.esi = c.eax;  // 006FCFC9 mov esi, eax
    c.esp = c.esp + 0x14u;  // 006FCFCB add esp, 0x14
    c.eax = c.esp + 0x60u;  // 006FCFCE lea eax, [esp+0x60]
    Push(c, c.eax);  // 006FCFD2 push eax
    c.ecx = c.esp + 0x18u;  // 006FCFD3 lea ecx, [esp+0x18]
    W32(c.esp + 0x18u, c.esi);  // 006FCFD7 mov [esp+0x18], esi
    CallAt(c, 0x0011A0D0, 0x006FCFE0);  // 006FCFDB call 0x0011A0D0
    c.edx = R32(c.esp + 0x24u);  // 006FCFE0 mov edx, [esp+0x24]
    c.ecx = R32(c.eax);  // 006FCFE4 mov ecx, [eax]
    c.edx = c.edx | 0x1u;  // 006FCFE6 or edx, 0x01
    ua = c.ecx;
    W8(c.esp + 0xA0u, uint8_t(0x3u));  // 006FCFEB mov byte ptr [esp+0xA0], 0x03
    W32(c.esp + 0x24u, c.edx);  // 006FCFF3 mov [esp+0x24], edx
    if (ua == 0) goto loc_006FD033;  // 006FCFF7 jz 0x006FD033
    c.ecx = c.esp + 0x64u;  // 006FCFF9 lea ecx, [esp+0x64]
    Push(c, c.ecx);  // 006FCFFD push ecx
    c.ecx = c.esp + 0x18u;  // 006FCFFE lea ecx, [esp+0x18]
    CallAt(c, 0x0011A0D0, 0x006FD007);  // 006FD002 call 0x0011A0D0
    c.edx = R32(c.esp + 0x24u);  // 006FD007 mov edx, [esp+0x24]
    c.edx = c.edx | 0x2u;  // 006FD00B or edx, 0x02
    Push(c, 0x833FB8u);  // 006FD00E push 0x833FB8
    Push(c, c.eax);  // 006FD013 push eax
    W32(c.esp + 0xA8u, 0x4u);  // 006FD014 mov dword ptr [esp+0xA8], 0x04
    W32(c.esp + 0x2Cu, c.edx);  // 006FD01F mov [esp+0x2C], edx
    CallAt(c, 0x0011D7C0, 0x006FD028);  // 006FD023 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 006FD028 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_006FD033;  // 006FD02D jz 0x006FD033
    SetLow8(c.ebx, 0x1u);  // 006FD02F mov bl, 0x01
    goto loc_006FD035;  // 006FD031 jmp 0x006FD035
loc_006FD033:
    SetLow8(c.ebx, 0u);  // 006FD033 xor bl, bl
loc_006FD035:
    ua = uint32_t(R8(c.esp + 0x24u)); ub = 0x2u;
    W32(c.esp + 0xA0u, 0x3u);  // 006FD03A mov dword ptr [esp+0xA0], 0x03
    if ((ua & ub) != 0) {  // 006FD045 jz 0x006FD05B
        c.eax = R32(c.esp + 0x24u);  // 006FD047 mov eax, [esp+0x24]
        c.eax = c.eax & 0xFFFFFFFDu;  // 006FD04B and eax, 0xFFFFFFFD
        c.ecx = c.esp + 0x64u;  // 006FD04E lea ecx, [esp+0x64]
        W32(c.esp + 0x24u, c.eax);  // 006FD052 mov [esp+0x24], eax
        CallAt(c, 0x0011D640, 0x006FD05B);  // 006FD056 call 0x0011D640
    }
    ua = uint32_t(R8(c.esp + 0x24u)); ub = 0x1u;
    W32(c.esp + 0xA0u, 0x1u);  // 006FD060 mov dword ptr [esp+0xA0], 0x01
    if ((ua & ub) != 0) {  // 006FD06B jz 0x006FD081
        c.eax = R32(c.esp + 0x24u);  // 006FD06D mov eax, [esp+0x24]
        c.eax = c.eax & 0xFFFFFFFEu;  // 006FD071 and eax, 0xFFFFFFFE
        c.ecx = c.esp + 0x60u;  // 006FD074 lea ecx, [esp+0x60]
        W32(c.esp + 0x24u, c.eax);  // 006FD078 mov [esp+0x24], eax
        CallAt(c, 0x0011D640, 0x006FD081);  // 006FD07C call 0x0011D640
    }
    if ((c.ebx & 0xFF) != 0) {  // 006FD083 jz 0x006FD08A
        c.ebp = 0x8C7CA2FFu;  // 006FD085 mov ebp, 0x8C7CA2FF
    }
    c.edx = R32(c.esp + 0x20u);  // 006FD08A mov edx, [esp+0x20]
    c.eax = R32(c.esp + 0x2Cu);  // 006FD08E mov eax, [esp+0x2C]
    c.edx = c.edx - 1u;  // 006FD092 dec edx
    if (c.eax == c.edx) {  // 006FD095 jnz 0x006FD09C
        W8(c.esp + 0x44u, uint8_t(0x1u));  // 006FD097 mov byte ptr [esp+0x44], 0x01
    }
    Push(c, 0x43000000u);  // 006FD09C push 0x43000000
    Push(c, 0xC3000000u);  // 006FD0A1 push 0xC3000000
    CallAt(c, R32(0x922238u), 0x006FD0AC);  // 006FD0A6 call [0x00922238]
    Push(c, 0x43000000u);  // 006FD0AC push 0x43000000
    FstpF(c, c.esp + 0x34u);  // 006FD0B1 fstp [esp+0x34]
    Push(c, 0xC3000000u);  // 006FD0B5 push 0xC3000000
    CallAt(c, R32(0x922238u), 0x006FD0C0);  // 006FD0BA call [0x00922238]
    c.eax = c.esp + 0x9Cu;  // 006FD0C0 lea eax, [esp+0x9C]
    Push(c, c.esi);  // 006FD0C7 push esi
    FstpF(c, c.esp + 0x28u);  // 006FD0C8 fstp [esp+0x28]
    Push(c, c.eax);  // 006FD0CC push eax
    CallAt(c, R32(0x922B20u), 0x006FD0D3);  // 006FD0CD call [0x00922B20]
    c.ecx = R32(c.eax);  // 006FD0D3 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 006FD0D5 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006FD0D8 mov eax, [eax+0x08]
    W32(c.esp + 0x80u, c.ecx);  // 006FD0DB mov [esp+0x80], ecx
    x87_push(c, double(F(c.esp + 0x80u)));  // 006FD0E2 fld [esp+0x80]
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 006FD0E9 fadd [esp+0x40]
    W32(c.esp + 0x84u, c.edx);  // 006FD0ED mov [esp+0x84], edx
    LoadSS(c, 0, R32(c.esp + 0x84u));  // 006FD0F4 movss xmm0, dword ptr [esp+0x84]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x2Cu));  // 006FD0FD addss xmm0, [esp+0x2C]
    W32(c.esp + 0x88u, c.eax);  // 006FD103 mov [esp+0x88], eax
    FstpF(c, c.esp + 0x8Cu);  // 006FD10A fstp [esp+0x8C]
    LoadSS(c, 1, R32(c.esp + 0x88u));  // 006FD111 movss xmm1, dword ptr [esp+0x88]
    c.ecx = R32(c.esp + 0x8Cu);  // 006FD11A mov ecx, [esp+0x8C]
    c.esp = c.esp + 0x18u;  // 006FD121 add esp, 0x18
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 006FD124 movss [esp+0x78], xmm0
    c.edx = R32(c.esp + 0x78u);  // 006FD12A mov edx, [esp+0x78]
    W32(c.esp + 0x7Cu, c.xmm[1].u[0]);  // 006FD12E movss [esp+0x7C], xmm1
    c.eax = R32(c.esp + 0x7Cu);  // 006FD134 mov eax, [esp+0x7C]
    W32(c.esp + 0x54u, c.ecx);  // 006FD138 mov [esp+0x54], ecx
    Push(c, 0x83AB88u);  // 006FD13C push 0x83AB88
    c.ecx = c.esp + 0x44u;  // 006FD141 lea ecx, [esp+0x44]
    W32(c.esp + 0x5Cu, c.edx);  // 006FD145 mov [esp+0x5C], edx
    W32(c.esp + 0x60u, c.eax);  // 006FD149 mov [esp+0x60], eax
    CallAt(c, 0x0011EB50, 0x006FD152);  // 006FD14D call 0x0011EB50
    Push(c, 0x0u);  // 006FD152 push 0x00
    c.ecx = c.esp + 0x58u;  // 006FD154 lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 006FD158 push ecx
    c.edx = c.esp + 0x48u;  // 006FD159 lea edx, [esp+0x48]
    Push(c, c.edx);  // 006FD15D push edx
    W8(c.esp + 0xACu, uint8_t(0x5u));  // 006FD15E mov byte ptr [esp+0xAC], 0x05
    CallAt(c, R32(0x9222F0u), 0x006FD16C);  // 006FD166 call [0x009222F0]
    c.esi = c.eax;  // 006FD16C mov esi, eax
    c.esp = c.esp + 0xCu;  // 006FD16E add esp, 0x0C
    c.ecx = c.esp + 0x40u;  // 006FD171 lea ecx, [esp+0x40]
    W32(c.esp + 0x14u, c.esi);  // 006FD175 mov [esp+0x14], esi
    W8(c.esp + 0xA0u, uint8_t(0x1u));  // 006FD179 mov byte ptr [esp+0xA0], 0x01
    CallAt(c, 0x0011D640, 0x006FD186);  // 006FD181 call 0x0011D640
    c.eax = c.esp + 0x14u;  // 006FD186 lea eax, [esp+0x14]
    Push(c, c.eax);  // 006FD18A push eax
    c.ecx = c.esp + 0x34u;  // 006FD18B lea ecx, [esp+0x34]
    CallAt(c, 0x00015B50, 0x006FD194);  // 006FD18F call 0x00015B50
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x44u)));  // 006FD194 mov al, byte ptr [esp+0x44]
    if ((c.eax & 0xFF) != 0) goto loc_006FD2FE;  // 006FD19A jnz 0x006FD2FE
    Push(c, 0x81BD10u);  // 006FD1A0 push 0x81BD10
    c.ecx = c.esp + 0x40u;  // 006FD1A5 lea ecx, [esp+0x40]
    CallAt(c, 0x0011EB50, 0x006FD1AE);  // 006FD1A9 call 0x0011EB50
    c.ecx = c.esp + 0x80u;  // 006FD1AE lea ecx, [esp+0x80]
    Push(c, c.edi);  // 006FD1B5 push edi
    Push(c, c.ecx);  // 006FD1B6 push ecx
    W8(c.esp + 0xA8u, uint8_t(0x6u));  // 006FD1B7 mov byte ptr [esp+0xA8], 0x06
    CallAt(c, R32(0x922BA0u), 0x006FD1C5);  // 006FD1BF call [0x00922BA0]
    c.edx = R32(c.eax);  // 006FD1C5 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 006FD1C7 mov ecx, [eax+0x04]
    Push(c, 0x0u);  // 006FD1CA push 0x00
    W32(c.esp + 0x54u, c.edx);  // 006FD1CC mov [esp+0x54], edx
    c.edx = R32(c.eax + 0x8u);  // 006FD1D0 mov edx, [eax+0x08]
    Push(c, 0x0u);  // 006FD1D3 push 0x00
    c.eax = c.esp + 0x58u;  // 006FD1D5 lea eax, [esp+0x58]
    W32(c.esp + 0x5Cu, c.ecx);  // 006FD1D9 mov [esp+0x5C], ecx
    Push(c, c.eax);  // 006FD1DD push eax
    c.ecx = c.esp + 0x50u;  // 006FD1DE lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 006FD1E2 push ecx
    Push(c, c.edi);  // 006FD1E3 push edi
    W32(c.esp + 0x6Cu, c.edx);  // 006FD1E4 mov [esp+0x6C], edx
    CallAt(c, R32(0x9221E0u), 0x006FD1EE);  // 006FD1E8 call [0x009221E0]
    c.esp = c.esp + 0x1Cu;  // 006FD1EE add esp, 0x1C
    c.ecx = c.esp + 0x3Cu;  // 006FD1F1 lea ecx, [esp+0x3C]
    W8(c.esp + 0xA0u, uint8_t(0x1u));  // 006FD1F5 mov byte ptr [esp+0xA0], 0x01
    CallAt(c, 0x0011D640, 0x006FD202);  // 006FD1FD call 0x0011D640
    Push(c, 0x81BD04u);  // 006FD202 push 0x81BD04
    c.ecx = c.esp + 0x14u;  // 006FD207 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006FD210);  // 006FD20B call 0x0011EB50
    Push(c, 0x0u);  // 006FD210 push 0x00
    Push(c, 0x0u);  // 006FD212 push 0x00
    Push(c, 0x0u);  // 006FD214 push 0x00
    c.edx = c.esp + 0x1Cu;  // 006FD216 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006FD21A push edx
    Push(c, c.edi);  // 006FD21B push edi
    W8(c.esp + 0xB4u, uint8_t(0x7u));  // 006FD21C mov byte ptr [esp+0xB4], 0x07
    CallAt(c, R32(0x9221DCu), 0x006FD22A);  // 006FD224 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006FD22A add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006FD22D lea ecx, [esp+0x10]
    W8(c.esp + 0xA0u, uint8_t(0x1u));  // 006FD231 mov byte ptr [esp+0xA0], 0x01
    CallAt(c, 0x0011D640, 0x006FD23E);  // 006FD239 call 0x0011D640
    Push(c, 0x3E800000u);  // 006FD23E push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x006FD248);  // 006FD243 call 0x0011E4F0
    LoadSS(c, 0, R32(0x83EBF4u));  // 006FD248 movss xmm0, dword ptr [0x0083EBF4]
    c.esp = c.esp + 0x4u;  // 006FD250 add esp, 0x04
    Push(c, c.ebp);  // 006FD253 push ebp
    Push(c, c.ecx);  // 006FD254 push ecx
    c.eax = c.esp;  // 006FD255 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 006FD257 movss [eax], xmm0
    LoadSS(c, 0, R32(0x83EBA8u));  // 006FD25B movss xmm0, dword ptr [0x0083EBA8]
    W32(c.esp + 0x1Cu, c.esp);  // 006FD263 mov [esp+0x1C], esp
    Push(c, c.ecx);  // 006FD267 push ecx
    c.eax = c.esp;  // 006FD268 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 006FD26A movss [eax], xmm0
    LoadSS(c, 0, R32(0x83EB24u));  // 006FD26E movss xmm0, dword ptr [0x0083EB24]
    W32(c.esp + 0x20u, c.esp);  // 006FD276 mov [esp+0x20], esp
    Push(c, c.ecx);  // 006FD27A push ecx
    c.eax = c.esp;  // 006FD27B mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 006FD27D movss [eax], xmm0
    LoadSS(c, 0, R32(0x83EB98u));  // 006FD281 movss xmm0, dword ptr [0x0083EB98]
    W32(c.esp + 0x24u, c.esp);  // 006FD289 mov [esp+0x24], esp
    Push(c, c.ecx);  // 006FD28D push ecx
    c.eax = c.esp;  // 006FD28E mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 006FD290 movss [eax], xmm0
    LoadSS(c, 0, R32(0x83EF10u));  // 006FD294 movss xmm0, dword ptr [0x0083EF10]
    W32(c.esp + 0x28u, c.esp);  // 006FD29C mov [esp+0x28], esp
    Push(c, c.ecx);  // 006FD2A0 push ecx
    c.eax = c.esp;  // 006FD2A1 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006FD2A3 mov [esp+0x2C], esp
    W32(c.eax, c.xmm[0].u[0]);  // 006FD2A7 movss [eax], xmm0
    LoadSS(c, 0, R32(0x83ECF4u));  // 006FD2AB movss xmm0, dword ptr [0x0083ECF4]
    Push(c, c.ecx);  // 006FD2B3 push ecx
    c.eax = c.esp;  // 006FD2B4 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 006FD2B6 mov [esp+0x30], esp
    Push(c, c.ecx);  // 006FD2BA push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 006FD2BB movss [eax], xmm0
    c.eax = c.esp;  // 006FD2BF mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 006FD2C1 mov [esp+0x34], esp
    W32(c.eax, c.esi);  // 006FD2C5 mov [eax], esi
    CallAt(c, 0x001705A0, 0x006FD2CC);  // 006FD2C7 call 0x001705A0
    Push(c, 0x3F000000u);  // 006FD2CC push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x006FD2D6);  // 006FD2D1 call 0x0011E4F0
    c.esi = R32(c.esp + 0x50u);  // 006FD2D6 mov esi, [esp+0x50]
    c.ebx = R32(c.esp + 0x44u);  // 006FD2DA mov ebx, [esp+0x44]
    c.ebp = R32(c.esp + 0x3Cu);  // 006FD2DE mov ebp, [esp+0x3C]
    c.esp = c.esp + 0x24u;  // 006FD2E2 add esp, 0x24
loc_006FD2E5:
    c.esi = c.esi + 1u;  // 006FD2E5 inc esi
    c.eax = 0u;  // 006FD2E6 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ebx)) ? 1u : 0u);  // 006FD2EA setl al
    W32(c.esp + 0x2Cu, c.esi);  // 006FD2ED mov [esp+0x2C], esi
    if (c.eax != 0) goto loc_006FCF82;  // 006FD2F3 jnz 0x006FCF82
    goto loc_006FD419;  // 006FD2F9 jmp 0x006FD419
loc_006FD2FE:
    c.ebx = 0x5u;  // 006FD2FE mov ebx, 0x05
    goto loc_006FD310;  // 006FD303 jmp 0x006FD310
loc_006FD310:
    Push(c, 0x81BD10u);  // 006FD310 push 0x81BD10
    c.ecx = c.esp + 0x14u;  // 006FD315 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006FD31E);  // 006FD319 call 0x0011EB50
    c.eax = c.esp + 0x80u;  // 006FD31E lea eax, [esp+0x80]
    Push(c, c.edi);  // 006FD325 push edi
    Push(c, c.eax);  // 006FD326 push eax
    W8(c.esp + 0xA8u, uint8_t(0x8u));  // 006FD327 mov byte ptr [esp+0xA8], 0x08
    CallAt(c, R32(0x922BA0u), 0x006FD335);  // 006FD32F call [0x00922BA0]
    c.ecx = R32(c.eax);  // 006FD335 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 006FD337 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006FD33A mov eax, [eax+0x08]
    Push(c, 0x0u);  // 006FD33D push 0x00
    W32(c.esp + 0x54u, c.ecx);  // 006FD33F mov [esp+0x54], ecx
    Push(c, 0x0u);  // 006FD343 push 0x00
    c.ecx = c.esp + 0x58u;  // 006FD345 lea ecx, [esp+0x58]
    W32(c.esp + 0x5Cu, c.edx);  // 006FD349 mov [esp+0x5C], edx
    Push(c, c.ecx);  // 006FD34D push ecx
    c.edx = c.esp + 0x24u;  // 006FD34E lea edx, [esp+0x24]
    Push(c, c.edx);  // 006FD352 push edx
    Push(c, c.edi);  // 006FD353 push edi
    W32(c.esp + 0x6Cu, c.eax);  // 006FD354 mov [esp+0x6C], eax
    CallAt(c, R32(0x9221E0u), 0x006FD35E);  // 006FD358 call [0x009221E0]
    c.esp = c.esp + 0x1Cu;  // 006FD35E add esp, 0x1C
    c.ecx = c.esp + 0x10u;  // 006FD361 lea ecx, [esp+0x10]
    W8(c.esp + 0xA0u, uint8_t(0x1u));  // 006FD365 mov byte ptr [esp+0xA0], 0x01
    CallAt(c, 0x0011D640, 0x006FD372);  // 006FD36D call 0x0011D640
    Push(c, 0x3E800000u);  // 006FD372 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x006FD37C);  // 006FD377 call 0x0011E4F0
    LoadSS(c, 0, R32(0x83EBF4u));  // 006FD37C movss xmm0, dword ptr [0x0083EBF4]
    c.esp = c.esp + 0x4u;  // 006FD384 add esp, 0x04
    Push(c, c.ebp);  // 006FD387 push ebp
    Push(c, c.ecx);  // 006FD388 push ecx
    c.eax = c.esp;  // 006FD389 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 006FD38B movss [eax], xmm0
    LoadSS(c, 0, R32(0x83EBA8u));  // 006FD38F movss xmm0, dword ptr [0x0083EBA8]
    W32(c.esp + 0x30u, c.esp);  // 006FD397 mov [esp+0x30], esp
    Push(c, c.ecx);  // 006FD39B push ecx
    c.eax = c.esp;  // 006FD39C mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 006FD39E movss [eax], xmm0
    LoadSS(c, 0, R32(0x83EB24u));  // 006FD3A2 movss xmm0, dword ptr [0x0083EB24]
    W32(c.esp + 0x34u, c.esp);  // 006FD3AA mov [esp+0x34], esp
    Push(c, c.ecx);  // 006FD3AE push ecx
    c.eax = c.esp;  // 006FD3AF mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 006FD3B1 movss [eax], xmm0
    LoadSS(c, 0, R32(0x83EBC4u));  // 006FD3B5 movss xmm0, dword ptr [0x0083EBC4]
    W32(c.esp + 0x38u, c.esp);  // 006FD3BD mov [esp+0x38], esp
    Push(c, c.ecx);  // 006FD3C1 push ecx
    c.eax = c.esp;  // 006FD3C2 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 006FD3C4 movss [eax], xmm0
    LoadSS(c, 0, R32(0x83EE38u));  // 006FD3C8 movss xmm0, dword ptr [0x0083EE38]
    W32(c.esp + 0x3Cu, c.esp);  // 006FD3D0 mov [esp+0x3C], esp
    Push(c, c.ecx);  // 006FD3D4 push ecx
    c.eax = c.esp;  // 006FD3D5 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 006FD3D7 movss [eax], xmm0
    LoadSS(c, 0, R32(0x83ECF4u));  // 006FD3DB movss xmm0, dword ptr [0x0083ECF4]
    W32(c.esp + 0x40u, c.esp);  // 006FD3E3 mov [esp+0x40], esp
    Push(c, c.ecx);  // 006FD3E7 push ecx
    c.eax = c.esp;  // 006FD3E8 mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 006FD3EA mov [esp+0x44], esp
    Push(c, c.ecx);  // 006FD3EE push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 006FD3EF movss [eax], xmm0
    c.eax = c.esp;  // 006FD3F3 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 006FD3F5 mov [esp+0x48], esp
    W32(c.eax, c.esi);  // 006FD3F9 mov [eax], esi
    CallAt(c, 0x001705A0, 0x006FD400);  // 006FD3FB call 0x001705A0
    Push(c, 0x0u);  // 006FD400 push 0x00
    CallAt(c, 0x0011E4F0, 0x006FD407);  // 006FD402 call 0x0011E4F0
    c.esp = c.esp + 0x24u;  // 006FD407 add esp, 0x24
    c.ebx = c.ebx - 1u;  // 006FD40A dec ebx
    if (c.ebx != 0) goto loc_006FD310;  // 006FD40B jnz 0x006FD310
    c.ebx = R32(c.esp + 0x20u);  // 006FD411 mov ebx, [esp+0x20]
    c.ebp = R32(c.esp + 0x18u);  // 006FD415 mov ebp, [esp+0x18]
loc_006FD419:
    c.edi = R32(c.esp + 0x38u);  // 006FD419 mov edi, [esp+0x38]
    if (int32_t(c.edi) <= 0) goto loc_006FD481;  // 006FD41F jle 0x006FD481
    Push(c, 0x40000000u);  // 006FD421 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x006FD42B);  // 006FD426 call 0x0011E4F0
    c.eax = 0u;  // 006FD42B xor eax, eax
    c.esp = c.esp + 0x4u;  // 006FD42D add esp, 0x04
    c.esi = 0u;  // 006FD430 xor esi, esi
    SetLow8(c.eax, (int32_t(c.edi) > 0) ? 1u : 0u);  // 006FD434 setnle al
    if (c.eax == 0) goto loc_006FD481;  // 006FD439 jz 0x006FD481
    goto loc_006FD440;  // 006FD43B jmp 0x006FD440
loc_006FD440:
    if (c.esi < c.edi) {  // 006FD442 jnb 0x006FD44D
        c.eax = R32(c.esp + 0x30u);  // 006FD444 mov eax, [esp+0x30]
        c.eax = c.eax + c.esi * 4;  // 006FD448 lea eax, [eax+esi*4]
        goto loc_006FD469;  // 006FD44B jmp 0x006FD469
    }
    c.eax = c.esi + 0x1u;  // 006FD44D lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 006FD450 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 006FD453 push ecx
    Push(c, c.eax);  // 006FD454 push eax
    c.ecx = c.esp + 0x38u;  // 006FD455 lea ecx, [esp+0x38]
    CallAt(c, 0x00015A90, 0x006FD45E);  // 006FD459 call 0x00015A90
    c.edx = R32(c.esp + 0x30u);  // 006FD45E mov edx, [esp+0x30]
    c.edi = R32(c.esp + 0x38u);  // 006FD462 mov edi, [esp+0x38]
    c.eax = c.edx + c.esi * 4;  // 006FD466 lea eax, [edx+esi*4]
loc_006FD469:
    c.eax = R32(c.eax);  // 006FD469 mov eax, [eax]
    Push(c, c.eax);  // 006FD46B push eax
    CallAt(c, R32(0x922540u), 0x006FD472);  // 006FD46C call [0x00922540]
    c.esp = c.esp + 0x4u;  // 006FD472 add esp, 0x04
    c.esi = c.esi + 1u;  // 006FD475 inc esi
    c.eax = 0u;  // 006FD476 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edi)) ? 1u : 0u);  // 006FD47A setl al
    if (c.eax != 0) goto loc_006FD440;  // 006FD47F jnz 0x006FD440
loc_006FD481:
    c.eax = R32(c.esp + 0x30u);  // 006FD481 mov eax, [esp+0x30]
    ua = c.eax;
    W8(c.esp + 0xA0u, uint8_t(0x0u));  // 006FD487 mov byte ptr [esp+0xA0], 0x00
    if (ua != 0) {  // 006FD48F jz 0x006FD49A
        Push(c, c.eax);  // 006FD491 push eax
        CallAt(c, 0x002F5E10, 0x006FD497);  // 006FD492 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006FD497 add esp, 0x04
    }
    ua = c.ebp;
    W32(c.esp + 0xA0u, 0xFFFFFFFFu);  // 006FD49C mov dword ptr [esp+0xA0], 0xFFFFFFFF
    if (ua == 0) goto loc_006FD4CA;  // 006FD4A7 jz 0x006FD4CA
    c.edi = c.ebp + c.ebx * 4;  // 006FD4A9 lea edi, [ebp+ebx*4]
    ua = c.ebp; ub = c.edi;
    c.esi = c.ebp;  // 006FD4AF mov esi, ebp
    if (ua == ub) goto loc_006FD4C1;  // 006FD4B1 jz 0x006FD4C1
loc_006FD4B3:
    c.ecx = c.esi;  // 006FD4B3 mov ecx, esi
    CallAt(c, 0x0011D640, 0x006FD4BA);  // 006FD4B5 call 0x0011D640
    c.esi = c.esi + 0x4u;  // 006FD4BA add esi, 0x04
    if (c.esi != c.edi) goto loc_006FD4B3;  // 006FD4BF jnz 0x006FD4B3
loc_006FD4C1:
    Push(c, c.ebp);  // 006FD4C1 push ebp
    CallAt(c, 0x002F5E10, 0x006FD4C7);  // 006FD4C2 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 006FD4C7 add esp, 0x04
loc_006FD4CA:
    c.ecx = R32(c.esp + 0x98u);  // 006FD4CA mov ecx, [esp+0x98]
    c.edi = Pop(c);  // 006FD4D1 pop edi
    c.esi = Pop(c);  // 006FD4D2 pop esi
    c.ebp = Pop(c);  // 006FD4D3 pop ebp
    W32(c.fs_base, c.ecx);  // 006FD4D4 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006FD4DB pop ebx
    c.esp = c.esp + 0x94u;  // 006FD4DC add esp, 0x94
    return Ret(c);  // 006FD4E2 ret
}

// BroLvl_mons1_Event9Field (00726FC0): calls ScrCall_GScr_GetCvar ("quick_mill"), the script interface's GScr_GetEntArray ("event11_crashsite_spawnGuys"), Scr_WaitTill, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_StartThread_ent_str_PROLOGUE ("event9_axis_group2"), the script interface's GScr_GetTime, the script interface's GScr_GetEntArray ("event9_enteredField"), Scr_WaitTill, the script interface's GScr_GetTime, Scr_Wait, the script interface's GScr_GetTime, Mission_Call13BE00_Level ("event9_axis_group2"), 0x6F5BD0 ("event9_axis_group2"), Scr_Wait, Scr_HashName ("objective 9 complete"), the script interface's Scr_QueueNotify, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, BroLvl_mons1_SetGoalNodeByTargetname ("event9_chain6"), BroLvl_mons1_AliveSetGoalEntityLoop, PtrVector_Assign_PROLOGUE_45C270, BroLvl_mons1_WaitLoop_6ED030, PtrVector_Assign_PROLOGUE_45C270, BroLvl_mons1_CopyEntArrayLoop, Scr_WaitFrames, PtrVector_Assign_PROLOGUE_45C270, BroLvl_mons1_AliveLoopA, the script interface's Ent_SetSightFlags, the script interface's GScr_PlaySoundWithNotify ("MON_E11LAA_HAW_Somebodyge"), Scr_WaitTill, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, BroLvl_mons1_SetGoalNodeByTargetname ("event11_transitionchain1"), BroLvl_mons1_AliveSetGoalEntityLoop, Scr_Wait, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_StartThread_ent_ptrvec_ORAN, the script interface's GScr_GetEntArray ("event10_reachedHedgerows"), Scr_WaitTill, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread (notify hashes 0xFFFFFFFF, 0x3F000000, 0x3F800000, 0x3F400000, 0xDFB0A493); sets to 1 the byte +0x8DC of an object it holds (the level object for a notify); threads of BroLvl_mons1_Event9Lines, BroScr_SpawnerGroupManagerCall, BroLvl_mons1_DelaneySpot, BroLvl_mons1_Event9KickBoards, Scr_StartThread_ent_MONS1; in an SEH frame, its script strings released
void BroLvl_mons1_Event9Field(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00726FC0 push 0xFFFFFFFF
    Push(c, 0x36411Fu);  // 00726FC2 push 0x36411F
    c.eax = R32(c.fs_base);  // 00726FC7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00726FCD push eax
    W32(c.fs_base, c.esp);  // 00726FCE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00726FD5 sub esp, 0x0C
    Push(c, c.ebx);  // 00726FD8 push ebx
    Push(c, c.ebp);  // 00726FD9 push ebp
    Push(c, c.esi);  // 00726FDA push esi
    Push(c, c.edi);  // 00726FDB push edi
    c.eax = c.esp + 0x14u;  // 00726FDC lea eax, [esp+0x14]
    Push(c, 0x81D03Cu);  // 00726FE0 push 0x81D03C
    Push(c, c.eax);  // 00726FE5 push eax
    CallAt(c, 0x0011A6B0, 0x00726FEB);  // 00726FE6 call 0x0011A6B0
    Push(c, 0x82E058u);  // 00726FEB push 0x82E058
    c.ebp = 0u;  // 00726FF0 xor ebp, ebp
    Push(c, c.eax);  // 00726FF2 push eax
    W32(c.esp + 0x34u, c.ebp);  // 00726FF3 mov [esp+0x34], ebp
    CallAt(c, 0x0011D7C0, 0x00726FFC);  // 00726FF7 call 0x0011D7C0
    c.edi = c.edi | 0xFFFFFFFFu;  // 00726FFC or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 00726FFF add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 00727002 lea ecx, [esp+0x14]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00727006 mov bl, al
    W32(c.esp + 0x24u, c.edi);  // 00727008 mov [esp+0x24], edi
    CallAt(c, 0x0011D640, 0x00727011);  // 0072700C call 0x0011D640
    SetLow8(c.ebx, 0u - (c.ebx & 0xFF));  // 00727011 neg bl
    ua = (c.ebx & 0xFF);
    Push(c, 0x81D020u);  // 00727013 push 0x81D020
    c.ecx = c.esp + 0x18u;  // 00727018 lea ecx, [esp+0x18]
    c.ebx = (c.ebx & 0xFF) != 0 ? 0xFFFFFFFFu : 0u;  // 0072701C sbb ebx, ebx (the carry of 00727011 neg bl: bl was not 0)
    c.ebx = c.ebx & 0xFFFFC568u;  // 0072701E and ebx, 0xFFFFC568
    c.ebx = c.ebx + 0x4E20u;  // 00727024 add ebx, 0x4E20
    CallAt(c, 0x0011EB50, 0x0072702F);  // 0072702A call 0x0011EB50
    Push(c, c.ebp);  // 0072702F push ebp
    Push(c, c.ebp);  // 00727030 push ebp
    Push(c, c.ebp);  // 00727031 push ebp
    c.ecx = c.esp + 0x20u;  // 00727032 lea ecx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 00727036 push 0xD786B4C
    Push(c, c.ecx);  // 0072703B push ecx
    W32(c.esp + 0x38u, 0x1u);  // 0072703C mov dword ptr [esp+0x38], 0x01
    CallAt(c, R32(0x9221C4u), 0x0072704A);  // 00727044 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0072704A add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0072704D lea ecx, [esp+0x14]
    c.esi = c.eax;  // 00727051 mov esi, eax
    W32(c.esp + 0x24u, c.edi);  // 00727053 mov [esp+0x24], edi
    CallAt(c, 0x0011D640, 0x0072705C);  // 00727057 call 0x0011D640
    c.eax = 0xE2A210CFu;  // 0072705C mov eax, 0xE2A210CF
    Push(c, c.eax);  // 00727061 push eax
    Push(c, c.ecx);  // 00727062 push ecx
    c.eax = c.esp;  // 00727063 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00727065 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 00727069 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00727070);  // 0072706B call 0x0011E570
    c.edx = R32(0x921FDCu);  // 00727070 mov edx, [0x00921FDC]
    W8(c.edx + 0x8DCu, uint8_t(0x0u));  // 00727076 mov byte ptr [edx+0x8DC], 0x00
    c.eax = R32(0x921FDCu);  // 0072707D mov eax, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 00727082 add esp, 0x08
    if (c.eax != c.ebp) {  // 00727087 jz 0x0072708E
        c.eax = c.eax + 0x4u;  // 00727089 add eax, 0x04
        goto loc_00727090;  // 0072708C jmp 0x00727090
    }
    c.eax = 0u;  // 0072708E xor eax, eax
loc_00727090:
    c.esi = R32(c.eax);  // 00727090 mov esi, [eax]
    Push(c, 0xCu);  // 00727092 push 0x0C
    CallAt(c, R32(0x922928u), 0x0072709A);  // 00727094 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0072709A add esp, 0x04
    if (c.eax != c.ebp) {  // 0072709F jz 0x007270B3
        W32(c.eax, 0x7F5BA0u);  // 007270A1 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6D60A0u);  // 007270A7 mov dword ptr [eax+0x04], 0x6D60A0
        W32(c.eax + 0x8u, c.esi);  // 007270AE mov [eax+0x08], esi
        goto loc_007270B5;  // 007270B1 jmp 0x007270B5
    }
    c.eax = 0u;  // 007270B3 xor eax, eax
loc_007270B5:
    Push(c, c.ebp);  // 007270B5 push ebp
    Push(c, c.eax);  // 007270B6 push eax
    Push(c, c.esi);  // 007270B7 push esi
    Push(c, c.ebp);  // 007270B8 push ebp
    Push(c, c.ebp);  // 007270B9 push ebp
    Push(c, c.ebp);  // 007270BA push ebp
    CallAt(c, R32(0x92216Cu), 0x007270C1);  // 007270BB call [0x0092216C]
    c.esi = R32(0x921FDCu);  // 007270C1 mov esi, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 007270C7 add esp, 0x18
    if (c.esi != c.ebp) {  // 007270CC jz 0x007270D3
        c.esi = c.esi + 0x4u;  // 007270CE add esi, 0x04
        goto loc_007270D5;  // 007270D1 jmp 0x007270D5
    }
    c.esi = 0u;  // 007270D3 xor esi, esi
loc_007270D5:
    Push(c, 0x81D00Cu);  // 007270D5 push 0x81D00C
    c.ecx = c.esp + 0x18u;  // 007270DA lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x007270E3);  // 007270DE call 0x0011EB50
    Push(c, c.eax);  // 007270E3 push eax
    Push(c, c.ecx);  // 007270E4 push ecx
    c.ecx = R32(c.esi);  // 007270E5 mov ecx, [esi]
    c.eax = c.esp;  // 007270E7 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 007270E9 mov [esp+0x20], esp
    Push(c, 0x1592D0u);  // 007270ED push 0x1592D0
    Push(c, c.ebp);  // 007270F2 push ebp
    Push(c, c.ebp);  // 007270F3 push ebp
    Push(c, c.ebp);  // 007270F4 push ebp
    Push(c, c.ebp);  // 007270F5 push ebp
    W32(c.esp + 0x40u, 0x2u);  // 007270F6 mov dword ptr [esp+0x40], 0x02
    W32(c.eax, c.ecx);  // 007270FE mov [eax], ecx
    CallAt(c, 0x0045A7C0, 0x00727105);  // 00727100 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 00727105 add esp, 0x1C
    c.ecx = c.esp + 0x14u;  // 00727108 lea ecx, [esp+0x14]
    W32(c.esp + 0x24u, c.edi);  // 0072710C mov [esp+0x24], edi
    CallAt(c, 0x0011D640, 0x00727115);  // 00727110 call 0x0011D640
    CallAt(c, R32(0x9223C4u), 0x0072711B);  // 00727115 call [0x009223C4]
    Push(c, 0x81CFF8u);  // 0072711B push 0x81CFF8
    c.ecx = c.esp + 0x18u;  // 00727120 lea ecx, [esp+0x18]
    c.esi = c.eax;  // 00727124 mov esi, eax
    CallAt(c, 0x0011EB50, 0x0072712B);  // 00727126 call 0x0011EB50
    Push(c, c.ebp);  // 0072712B push ebp
    Push(c, c.ebp);  // 0072712C push ebp
    Push(c, c.ebp);  // 0072712D push ebp
    c.edx = c.esp + 0x20u;  // 0072712E lea edx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 00727132 push 0xD786B4C
    Push(c, c.edx);  // 00727137 push edx
    W32(c.esp + 0x38u, 0x3u);  // 00727138 mov dword ptr [esp+0x38], 0x03
    CallAt(c, R32(0x9221C4u), 0x00727146);  // 00727140 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00727146 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 00727149 lea ecx, [esp+0x14]
    c.edi = c.eax;  // 0072714D mov edi, eax
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0072714F mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0072715C);  // 00727157 call 0x0011D640
    c.eax = 0xE2A210CFu;  // 0072715C mov eax, 0xE2A210CF
    Push(c, c.eax);  // 00727161 push eax
    Push(c, c.ecx);  // 00727162 push ecx
    c.eax = c.esp;  // 00727163 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00727165 mov [esp+0x20], esp
    W32(c.eax, c.edi);  // 00727169 mov [eax], edi
    CallAt(c, 0x0011E570, 0x00727170);  // 0072716B call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00727170 add esp, 0x08
    CallAt(c, R32(0x9223C4u), 0x00727179);  // 00727173 call [0x009223C4]
    c.eax = c.eax - c.esi;  // 00727179 sub eax, esi
    c.ecx = 0u;  // 0072717B xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(c.ebx)) ? 1u : 0u);  // 0072717F setl cl
    c.eax = c.ecx;  // 00727182 mov eax, ecx
    if (c.eax == c.ebp) goto loc_007271B2;  // 00727186 jz 0x007271B2
    goto loc_00727190;  // 00727188 jmp 0x00727190
loc_00727190:
    Push(c, 0x3F000000u);  // 00727190 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x0072719A);  // 00727195 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0072719A add esp, 0x04
    CallAt(c, R32(0x9223C4u), 0x007271A3);  // 0072719D call [0x009223C4]
    c.eax = c.eax - c.esi;  // 007271A3 sub eax, esi
    c.edx = 0u;  // 007271A5 xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ebx)) ? 1u : 0u);  // 007271A9 setl dl
    c.eax = c.edx;  // 007271AC mov eax, edx
    if (c.eax != c.ebp) goto loc_00727190;  // 007271B0 jnz 0x00727190
loc_007271B2:
    Push(c, c.ecx);  // 007271B2 push ecx
    c.ecx = c.esp;  // 007271B3 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 007271B5 mov [esp+0x1C], esp
    Push(c, 0x81D00Cu);  // 007271B9 push 0x81D00C
    CallAt(c, 0x0011EB50, 0x007271C3);  // 007271BE call 0x0011EB50
    CallAt(c, 0x0013BFC0, 0x007271C8);  // 007271C3 call 0x0013BFC0
    c.eax = R32(0x921FDCu);  // 007271C8 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x4u;  // 007271CD add esp, 0x04
    if (c.eax != c.ebp) {  // 007271D2 jz 0x007271D9
        c.esi = c.eax + 0x4u;  // 007271D4 lea esi, [eax+0x04]
        goto loc_007271DB;  // 007271D7 jmp 0x007271DB
    }
    c.esi = 0u;  // 007271D9 xor esi, esi
loc_007271DB:
    LoadSS(c, 0, R32(0x83EF1Cu));  // 007271DB movss xmm0, dword ptr [0x0083EF1C]
    Push(c, c.ecx);  // 007271E3 push ecx
    c.eax = c.esp;  // 007271E4 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 007271E6 mov [esp+0x1C], esp
    Push(c, c.ecx);  // 007271EA push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 007271EB movss [eax], xmm0
    c.eax = c.esp;  // 007271EF mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 007271F1 mov [esp+0x20], esp
    W8(c.eax, uint8_t(0x0u));  // 007271F5 mov byte ptr [eax], 0x00
    c.eax = R32(0x922EBCu);  // 007271F8 mov eax, [0x00922EBC]
    Push(c, c.eax);  // 007271FD push eax
    Push(c, c.ecx);  // 007271FE push ecx
    c.ecx = c.esp;  // 007271FF mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 00727201 mov [esp+0x28], esp
    Push(c, 0x81D00Cu);  // 00727205 push 0x81D00C
    CallAt(c, 0x0011EB50, 0x0072720F);  // 0072720A call 0x0011EB50
    Push(c, c.ecx);  // 0072720F push ecx
    c.ecx = c.esp;  // 00727210 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 00727212 mov [esp+0x28], esp
    Push(c, 0x922E90u);  // 00727216 push 0x922E90
    W32(c.esp + 0x3Cu, 0x4u);  // 0072721B mov dword ptr [esp+0x3C], 0x04
    CallAt(c, 0x0011D5E0, 0x00727228);  // 00727223 call 0x0011D5E0
    Push(c, c.ecx);  // 00727228 push ecx
    c.ecx = R32(c.esi);  // 00727229 mov ecx, [esi]
    c.eax = c.esp;  // 0072722B mov eax, esp
    c.edi = c.edi | 0xFFFFFFFFu;  // 0072722D or edi, 0xFFFFFFFF
    W32(c.esp + 0x30u, c.esp);  // 00727230 mov [esp+0x30], esp
    W32(c.eax, c.ecx);  // 00727234 mov [eax], ecx
    W32(c.esp + 0x3Cu, c.edi);  // 00727236 mov [esp+0x3C], edi
    CallAt(c, 0x006F5BD0, 0x0072723F);  // 0072723A call 0x006F5BD0
    c.edx = R32(0x921FDCu);  // 0072723F mov edx, [0x00921FDC]
    Push(c, 0x3F800000u);  // 00727245 push 0x3F800000
    W8(c.edx + 0x8DCu, uint8_t(0x1u));  // 0072724A mov byte ptr [edx+0x8DC], 0x01
    CallAt(c, 0x0011E4F0, 0x00727256);  // 00727251 call 0x0011E4F0
    c.eax = R32(0x921FDCu);  // 00727256 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x1Cu;  // 0072725B add esp, 0x1C
    if (c.eax != c.ebp) {  // 00727260 jz 0x00727267
        c.esi = c.eax + 0x4u;  // 00727262 lea esi, [eax+0x04]
        goto loc_00727269;  // 00727265 jmp 0x00727269
    }
    c.esi = 0u;  // 00727267 xor esi, esi
loc_00727269:
    c.eax = c.esp + 0x18u;  // 00727269 lea eax, [esp+0x18]
    Push(c, 0x812928u);  // 0072726D push 0x812928
    Push(c, c.eax);  // 00727272 push eax
    CallAt(c, 0x0011D890, 0x00727278);  // 00727273 call 0x0011D890
    c.eax = R32(c.eax);  // 00727278 mov eax, [eax]
    c.ecx = R32(c.esi);  // 0072727A mov ecx, [esi]
    Push(c, c.eax);  // 0072727C push eax
    Push(c, c.ecx);  // 0072727D push ecx
    CallAt(c, R32(0x9221A4u), 0x00727284);  // 0072727E call [0x009221A4]
    c.eax = R32(0x921FDCu);  // 00727284 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x10u;  // 00727289 add esp, 0x10
    if (c.eax != c.ebp) {  // 0072728E jz 0x00727295
        c.eax = c.eax + 0x4u;  // 00727290 add eax, 0x04
        goto loc_00727297;  // 00727293 jmp 0x00727297
    }
    c.eax = 0u;  // 00727295 xor eax, eax
loc_00727297:
    c.esi = R32(c.eax);  // 00727297 mov esi, [eax]
    Push(c, 0x14u);  // 00727299 push 0x14
    CallAt(c, R32(0x922928u), 0x007272A1);  // 0072729B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007272A1 add esp, 0x04
    ua = c.eax; ub = c.ebp;
    c.ebx = 0x6F5910u;  // 007272A6 mov ebx, 0x6F5910
    if (ua != ub) {  // 007272AB jz 0x007272C8
        W32(c.eax, 0x8023C8u);  // 007272AD mov dword ptr [eax], 0x8023C8
        W32(c.eax + 0x4u, c.ebx);  // 007272B3 mov [eax+0x04], ebx
        W32(c.eax + 0x8u, c.esi);  // 007272B6 mov [eax+0x08], esi
        c.ecx = R32(0x922EBCu);  // 007272B9 mov ecx, [0x00922EBC]
        W32(c.eax + 0xCu, c.ecx);  // 007272BF mov [eax+0x0C], ecx
        W8(c.eax + 0x10u, uint8_t(0x0u));  // 007272C2 mov byte ptr [eax+0x10], 0x00
        goto loc_007272CA;  // 007272C6 jmp 0x007272CA
    }
    c.eax = 0u;  // 007272C8 xor eax, eax
loc_007272CA:
    Push(c, c.ebp);  // 007272CA push ebp
    Push(c, c.eax);  // 007272CB push eax
    Push(c, c.esi);  // 007272CC push esi
    Push(c, c.ebp);  // 007272CD push ebp
    Push(c, c.ebp);  // 007272CE push ebp
    Push(c, c.ebp);  // 007272CF push ebp
    CallAt(c, R32(0x92216Cu), 0x007272D6);  // 007272D0 call [0x0092216C]
    Push(c, 0x3F400000u);  // 007272D6 push 0x3F400000
    CallAt(c, 0x0011E4F0, 0x007272E0);  // 007272DB call 0x0011E4F0
    c.esp = c.esp + 0x18u;  // 007272E0 add esp, 0x18
    c.ecx = c.esp;  // 007272E3 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 007272E5 mov [esp+0x1C], esp
    Push(c, 0x81CFE8u);  // 007272E9 push 0x81CFE8
    CallAt(c, 0x0011EB50, 0x007272F3);  // 007272EE call 0x0011EB50
    CallAt(c, 0x006D6580, 0x007272F8);  // 007272F3 call 0x006D6580
    c.edx = R32(0x921FFCu);  // 007272F8 mov edx, [0x00921FFC]
    c.eax = c.esp;  // 007272FE mov eax, esp
    W32(c.eax, c.edx);  // 00727300 mov [eax], edx
    c.eax = R32(0x921FDCu);  // 00727302 mov eax, [0x00921FDC]
    c.eax = c.eax + 0xA64u;  // 00727307 add eax, 0xA64
    W32(c.esp + 0x1Cu, c.esp);  // 0072730C mov [esp+0x1C], esp
    Push(c, c.eax);  // 00727310 push eax
    CallAt(c, 0x006ECEF0, 0x00727316);  // 00727311 call 0x006ECEF0
    c.ecx = R32(0x921FDCu);  // 00727316 mov ecx, [0x00921FDC]
    c.edx = R32(c.ecx + 0xA78u);  // 0072731C mov edx, [ecx+0xA78]
    c.esp = c.esp + 0x4u;  // 00727322 add esp, 0x04
    c.eax = c.esp;  // 00727325 mov eax, esp
    W32(c.eax, c.edx);  // 00727327 mov [eax], edx
    c.eax = R32(0x921FDCu);  // 00727329 mov eax, [0x00921FDC]
    W32(c.esp + 0x1Cu, c.esp);  // 0072732E mov [esp+0x1C], esp
    c.esp = c.esp - 0xCu;  // 00727332 sub esp, 0x0C
    c.ecx = c.esp;  // 00727335 mov ecx, esp
    c.eax = c.eax + 0xA64u;  // 00727337 add eax, 0xA64
    W32(c.esp + 0x28u, c.esp);  // 0072733C mov [esp+0x28], esp
    Push(c, c.eax);  // 00727340 push eax
    W32(c.ecx, c.ebp);  // 00727341 mov [ecx], ebp
    W32(c.ecx + 0x4u, c.ebp);  // 00727343 mov [ecx+0x04], ebp
    W32(c.ecx + 0x8u, c.ebp);  // 00727346 mov [ecx+0x08], ebp
    CallAt(c, 0x0045C270, 0x0072734E);  // 00727349 call 0x0045C270
    CallAt(c, 0x006ED030, 0x00727353);  // 0072734E call 0x006ED030
    c.esp = c.esp + 0x10u;  // 00727353 add esp, 0x10
    goto loc_00727360;  // 00727356 jmp 0x00727360
loc_00727360:
    LoadSS(c, 0, R32(0x83ECF4u));  // 00727360 movss xmm0, dword ptr [0x0083ECF4]
    Push(c, c.ecx);  // 00727368 push ecx
    c.eax = c.esp;  // 00727369 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 0072736B movss [eax], xmm0
    c.eax = R32(0x921FDCu);  // 0072736F mov eax, [0x00921FDC]
    W32(c.esp + 0x1Cu, c.esp);  // 00727374 mov [esp+0x1C], esp
    c.esp = c.esp - 0xCu;  // 00727378 sub esp, 0x0C
    c.ecx = c.esp;  // 0072737B mov ecx, esp
    c.eax = c.eax + 0xA64u;  // 0072737D add eax, 0xA64
    W32(c.esp + 0x28u, c.esp);  // 00727382 mov [esp+0x28], esp
    Push(c, c.eax);  // 00727386 push eax
    W32(c.ecx, c.ebp);  // 00727387 mov [ecx], ebp
    W32(c.ecx + 0x4u, c.ebp);  // 00727389 mov [ecx+0x04], ebp
    W32(c.ecx + 0x8u, c.ebp);  // 0072738C mov [ecx+0x08], ebp
    CallAt(c, 0x0045C270, 0x00727394);  // 0072738F call 0x0045C270
    c.eax = c.esp + 0x23u;  // 00727394 lea eax, [esp+0x23]
    Push(c, c.eax);  // 00727398 push eax
    CallAt(c, 0x006EB0D0, 0x0072739E);  // 00727399 call 0x006EB0D0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0072739E mov cl, byte ptr [eax]
    c.esp = c.esp + 0x14u;  // 007273A0 add esp, 0x14
    if ((c.ecx & 0xFF) == 0) {  // 007273A5 jnz 0x007273B2
        Push(c, c.ebp);  // 007273A7 push ebp
        CallAt(c, 0x0011E540, 0x007273AD);  // 007273A8 call 0x0011E540
        c.esp = c.esp + 0x4u;  // 007273AD add esp, 0x04
        goto loc_00727360;  // 007273B0 jmp 0x00727360
    }
    c.esi = R32(0x921FDCu);  // 007273B2 mov esi, [0x00921FDC]
    if (c.esi != c.ebp) {  // 007273BA jz 0x007273C1
        c.esi = c.esi + 0x4u;  // 007273BC add esi, 0x04
        goto loc_007273C3;  // 007273BF jmp 0x007273C3
    }
    c.esi = 0u;  // 007273C1 xor esi, esi
loc_007273C3:
    Push(c, c.ecx);  // 007273C3 push ecx
    c.eax = c.esp;  // 007273C4 mov eax, esp
    W8(c.eax, uint8_t(0x1u));  // 007273C6 mov byte ptr [eax], 0x01
    c.eax = R32(0x921FDCu);  // 007273C9 mov eax, [0x00921FDC]
    W32(c.esp + 0x1Cu, c.esp);  // 007273CE mov [esp+0x1C], esp
    c.esp = c.esp - 0xCu;  // 007273D2 sub esp, 0x0C
    c.ecx = c.esp;  // 007273D5 mov ecx, esp
    c.eax = c.eax + 0xA64u;  // 007273D7 add eax, 0xA64
    W32(c.esp + 0x28u, c.esp);  // 007273DC mov [esp+0x28], esp
    Push(c, c.eax);  // 007273E0 push eax
    W32(c.ecx, c.ebp);  // 007273E1 mov [ecx], ebp
    W32(c.ecx + 0x4u, c.ebp);  // 007273E3 mov [ecx+0x04], ebp
    W32(c.ecx + 0x8u, c.ebp);  // 007273E6 mov [ecx+0x08], ebp
    CallAt(c, 0x0045C270, 0x007273EE);  // 007273E9 call 0x0045C270
    Push(c, c.ecx);  // 007273EE push ecx
    c.ecx = R32(c.esi);  // 007273EF mov ecx, [esi]
    c.eax = c.esp;  // 007273F1 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 007273F3 mov [esp+0x2C], esp
    W32(c.eax, c.ecx);  // 007273F7 mov [eax], ecx
    CallAt(c, 0x006EE120, 0x007273FE);  // 007273F9 call 0x006EE120
    c.edx = R32(0x921FDCu);  // 007273FE mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0xA78u);  // 00727404 mov eax, [edx+0xA78]
    Push(c, c.ebp);  // 0072740A push ebp
    Push(c, 0x1u);  // 0072740B push 0x01
    Push(c, 0x1u);  // 0072740D push 0x01
    Push(c, c.eax);  // 0072740F push eax
    CallAt(c, R32(0x9223A0u), 0x00727416);  // 00727410 call [0x009223A0]
    c.esp = c.esp + 0x24u;  // 00727416 add esp, 0x24
    Push(c, 0x81CFCCu);  // 00727419 push 0x81CFCC
    c.ecx = c.esp + 0x18u;  // 0072741E lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00727427);  // 00727422 call 0x0011EB50
    c.eax = R32(0x921FDCu);  // 00727427 mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0xA78u);  // 0072742C mov eax, [eax+0xA78]
    Push(c, c.ebp);  // 00727432 push ebp
    Push(c, 0xDFB0A493u);  // 00727433 push 0xDFB0A493
    c.ecx = c.esp + 0x1Cu;  // 00727438 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0072743C push ecx
    Push(c, c.eax);  // 0072743D push eax
    W32(c.esp + 0x34u, 0x5u);  // 0072743E mov dword ptr [esp+0x34], 0x05
    CallAt(c, R32(0x92220Cu), 0x0072744C);  // 00727446 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0072744C add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 0072744F lea ecx, [esp+0x14]
    W32(c.esp + 0x24u, c.edi);  // 00727453 mov [esp+0x24], edi
    CallAt(c, 0x0011D640, 0x0072745C);  // 00727457 call 0x0011D640
    c.edx = R32(0x921FDCu);  // 0072745C mov edx, [0x00921FDC]
    c.eax = 0xDFB0A493u;  // 00727462 mov eax, 0xDFB0A493
    Push(c, c.eax);  // 00727467 push eax
    Push(c, c.ecx);  // 00727468 push ecx
    c.ecx = R32(c.edx + 0xA78u);  // 00727469 mov ecx, [edx+0xA78]
    c.eax = c.esp;  // 0072746F mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00727471 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 00727475 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0072747C);  // 00727477 call 0x0011E570
    c.edx = R32(0x921FDCu);  // 0072747C mov edx, [0x00921FDC]
    c.esi = R32(c.edx + 0x938u);  // 00727482 mov esi, [edx+0x938]
    Push(c, 0xCu);  // 00727488 push 0x0C
    CallAt(c, R32(0x922928u), 0x00727490);  // 0072748A call [0x00922928]
    c.esp = c.esp + 0xCu;  // 00727490 add esp, 0x0C
    if (c.eax != c.ebp) {  // 00727495 jz 0x007274A9
        W32(c.eax, 0x7F5BA0u);  // 00727497 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6F9320u);  // 0072749D mov dword ptr [eax+0x04], 0x6F9320
        W32(c.eax + 0x8u, c.esi);  // 007274A4 mov [eax+0x08], esi
        goto loc_007274AB;  // 007274A7 jmp 0x007274AB
    }
    c.eax = 0u;  // 007274A9 xor eax, eax
loc_007274AB:
    Push(c, c.ebp);  // 007274AB push ebp
    Push(c, c.eax);  // 007274AC push eax
    Push(c, c.esi);  // 007274AD push esi
    Push(c, c.ebp);  // 007274AE push ebp
    Push(c, c.ebp);  // 007274AF push ebp
    Push(c, c.ebp);  // 007274B0 push ebp
    CallAt(c, R32(0x92216Cu), 0x007274B7);  // 007274B1 call [0x0092216C]
    c.eax = R32(0x921FDCu);  // 007274B7 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 007274BC add esp, 0x18
    if (c.eax != c.ebp) {  // 007274C1 jz 0x007274C8
        c.ecx = c.eax + 0x4u;  // 007274C3 lea ecx, [eax+0x04]
        goto loc_007274CA;  // 007274C6 jmp 0x007274CA
    }
    c.ecx = 0u;  // 007274C8 xor ecx, ecx
loc_007274CA:
    c.eax = 0x6AA074Du;  // 007274CA mov eax, 0x6AA074D
    Push(c, c.eax);  // 007274CF push eax
    Push(c, c.ecx);  // 007274D0 push ecx
    c.ecx = R32(c.ecx);  // 007274D1 mov ecx, [ecx]
    c.eax = c.esp;  // 007274D3 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 007274D5 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 007274D9 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x007274E0);  // 007274DB call 0x0011E570
    c.esp = c.esp + 0x4u;  // 007274E0 add esp, 0x04
    c.ecx = c.esp;  // 007274E3 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 007274E5 mov [esp+0x1C], esp
    Push(c, 0x81CFB0u);  // 007274E9 push 0x81CFB0
    CallAt(c, 0x0011EB50, 0x007274F3);  // 007274EE call 0x0011EB50
    CallAt(c, 0x006D6580, 0x007274F8);  // 007274F3 call 0x006D6580
    c.edx = R32(0x921FFCu);  // 007274F8 mov edx, [0x00921FFC]
    c.eax = c.esp;  // 007274FE mov eax, esp
    W32(c.eax, c.edx);  // 00727500 mov [eax], edx
    c.eax = R32(0x921FDCu);  // 00727502 mov eax, [0x00921FDC]
    c.eax = c.eax + 0xA64u;  // 00727507 add eax, 0xA64
    W32(c.esp + 0x1Cu, c.esp);  // 0072750C mov [esp+0x1C], esp
    Push(c, c.eax);  // 00727510 push eax
    CallAt(c, 0x006ECEF0, 0x00727516);  // 00727511 call 0x006ECEF0
    Push(c, 0x3F000000u);  // 00727516 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x00727520);  // 0072751B call 0x0011E4F0
    c.eax = R32(0x921FDCu);  // 00727520 mov eax, [0x00921FDC]
    c.esp = c.esp + 0xCu;  // 00727525 add esp, 0x0C
    if (c.eax != c.ebp) {  // 0072752A jz 0x00727531
        c.eax = c.eax + 0x4u;  // 0072752C add eax, 0x04
        goto loc_00727533;  // 0072752F jmp 0x00727533
    }
    c.eax = 0u;  // 00727531 xor eax, eax
loc_00727533:
    c.esi = R32(c.eax);  // 00727533 mov esi, [eax]
    Push(c, 0x14u);  // 00727535 push 0x14
    CallAt(c, R32(0x922928u), 0x0072753D);  // 00727537 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0072753D add esp, 0x04
    if (c.eax != c.ebp) {  // 00727542 jz 0x0072755F
        W32(c.eax, 0x8023C8u);  // 00727544 mov dword ptr [eax], 0x8023C8
        W32(c.eax + 0x4u, c.ebx);  // 0072754A mov [eax+0x04], ebx
        W32(c.eax + 0x8u, c.esi);  // 0072754D mov [eax+0x08], esi
        c.ecx = R32(0x922EBCu);  // 00727550 mov ecx, [0x00922EBC]
        W32(c.eax + 0xCu, c.ecx);  // 00727556 mov [eax+0x0C], ecx
        W8(c.eax + 0x10u, uint8_t(0x0u));  // 00727559 mov byte ptr [eax+0x10], 0x00
        goto loc_00727561;  // 0072755D jmp 0x00727561
    }
    c.eax = 0u;  // 0072755F xor eax, eax
loc_00727561:
    Push(c, c.ebp);  // 00727561 push ebp
    Push(c, c.eax);  // 00727562 push eax
    Push(c, c.esi);  // 00727563 push esi
    Push(c, c.ebp);  // 00727564 push ebp
    Push(c, c.ebp);  // 00727565 push ebp
    Push(c, c.ebp);  // 00727566 push ebp
    CallAt(c, R32(0x92216Cu), 0x0072756D);  // 00727567 call [0x0092216C]
    c.eax = R32(0x921FDCu);  // 0072756D mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 00727572 add esp, 0x18
    if (c.eax != c.ebp) {  // 00727577 jz 0x0072757E
        c.ecx = c.eax + 0x4u;  // 00727579 lea ecx, [eax+0x04]
        goto loc_00727580;  // 0072757C jmp 0x00727580
    }
    c.ecx = 0u;  // 0072757E xor ecx, ecx
loc_00727580:
    c.edx = R32(c.ecx);  // 00727580 mov edx, [ecx]
    c.eax = c.eax + 0xA64u;  // 00727582 add eax, 0xA64
    Push(c, c.eax);  // 00727587 push eax
    Push(c, c.ecx);  // 00727588 push ecx
    c.eax = c.esp;  // 00727589 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0072758B mov [esp+0x20], esp
    Push(c, 0x6ECF70u);  // 0072758F push 0x6ECF70
    Push(c, c.ebp);  // 00727594 push ebp
    Push(c, c.ebp);  // 00727595 push ebp
    Push(c, c.ebp);  // 00727596 push ebp
    Push(c, c.ebp);  // 00727597 push ebp
    W32(c.eax, c.edx);  // 00727598 mov [eax], edx
    CallAt(c, 0x004B1850, 0x0072759F);  // 0072759A call 0x004B1850
    c.esp = c.esp + 0x1Cu;  // 0072759F add esp, 0x1C
    Push(c, 0x81CF94u);  // 007275A2 push 0x81CF94
    c.ecx = c.esp + 0x18u;  // 007275A7 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x007275B0);  // 007275AB call 0x0011EB50
    Push(c, c.ebp);  // 007275B0 push ebp
    Push(c, c.ebp);  // 007275B1 push ebp
    Push(c, c.ebp);  // 007275B2 push ebp
    c.eax = c.esp + 0x20u;  // 007275B3 lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 007275B7 push 0xD786B4C
    Push(c, c.eax);  // 007275BC push eax
    W32(c.esp + 0x38u, 0x6u);  // 007275BD mov dword ptr [esp+0x38], 0x06
    CallAt(c, R32(0x9221C4u), 0x007275CB);  // 007275C5 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 007275CB add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 007275CE lea ecx, [esp+0x14]
    c.esi = c.eax;  // 007275D2 mov esi, eax
    W32(c.esp + 0x24u, c.edi);  // 007275D4 mov [esp+0x24], edi
    CallAt(c, 0x0011D640, 0x007275DD);  // 007275D8 call 0x0011D640
    c.eax = 0xE2A210CFu;  // 007275DD mov eax, 0xE2A210CF
    Push(c, c.eax);  // 007275E2 push eax
    Push(c, c.ecx);  // 007275E3 push ecx
    c.eax = c.esp;  // 007275E4 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 007275E6 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 007275EA mov [eax], esi
    CallAt(c, 0x0011E570, 0x007275F1);  // 007275EC call 0x0011E570
    c.eax = R32(0x921FDCu);  // 007275F1 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 007275F6 add esp, 0x08
    if (c.eax != c.ebp) {  // 007275FB jz 0x00727602
        c.eax = c.eax + 0x4u;  // 007275FD add eax, 0x04
        goto loc_00727604;  // 00727600 jmp 0x00727604
    }
    c.eax = 0u;  // 00727602 xor eax, eax
loc_00727604:
    c.esi = R32(c.eax);  // 00727604 mov esi, [eax]
    Push(c, 0xCu);  // 00727606 push 0x0C
    CallAt(c, R32(0x922928u), 0x0072760E);  // 00727608 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0072760E add esp, 0x04
    if (c.eax != c.ebp) {  // 00727613 jz 0x00727627
        W32(c.eax, 0x7F5BA0u);  // 00727615 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x726E00u);  // 0072761B mov dword ptr [eax+0x04], 0x726E00
        W32(c.eax + 0x8u, c.esi);  // 00727622 mov [eax+0x08], esi
        goto loc_00727629;  // 00727625 jmp 0x00727629
    }
    c.eax = 0u;  // 00727627 xor eax, eax
loc_00727629:
    Push(c, c.ebp);  // 00727629 push ebp
    Push(c, c.eax);  // 0072762A push eax
    Push(c, c.esi);  // 0072762B push esi
    Push(c, c.ebp);  // 0072762C push ebp
    Push(c, c.ebp);  // 0072762D push ebp
    Push(c, c.ebp);  // 0072762E push ebp
    CallAt(c, R32(0x92216Cu), 0x00727635);  // 0072762F call [0x0092216C]
    c.ecx = R32(c.esp + 0x34u);  // 00727635 mov ecx, [esp+0x34]
    c.esp = c.esp + 0x18u;  // 00727639 add esp, 0x18
    c.edi = Pop(c);  // 0072763C pop edi
    c.esi = Pop(c);  // 0072763D pop esi
    c.ebp = Pop(c);  // 0072763E pop ebp
    W32(c.fs_base, c.ecx);  // 0072763F mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00727646 pop ebx
    c.esp = c.esp + 0x18u;  // 00727647 add esp, 0x18
    return Ret(c);  // 0072764A ret
}

// BroLvl_mons1_Event3AiTrig2 (007279A0): calls the script interface's GScr_GetEntArray ("event3_ai_trig2", "trigger"), ScrWait_NotifyName, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_GetEntArray ("event3_ai_2"), DynArray_Resize, the script interface's ScrEnt_GetOrigin, DynArray_Resize, the script interface's GScr_GetZoneAtPoint, the script interface's GScr_ForceSpawn, DynArray_Resize, Scr_Wait, DynArray_Resize, the script interface's ScrActor_SetFloat_7e4, DynArray_Resize, the script interface's ScrSentient_SetFloat_18, DynArray_Resize, the script interface's ScrActor_SetInt_1308, DynArray_Resize, ScrCall_ScrEnt_GetScriptNoteworthy, DynArray_Resize, ScrCall_ScrEnt_GetScriptNoteworthy, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_GetString, DynArray_Resize, the script interface's GScr_IsAlive, DynArray_Resize, ScrField_fire_sound_IsDefined_MONS1_6E0580, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("event3_ai_trig2_delete", "trigger"), ScrWait_NotifyName, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Resize, the script interface's GScr_IsAlive, DynArray_Resize, the script interface's GScr_Delete, Scr_Free (2 times); sets to 1 the bytes +0x5C, +0x58, +0x58, +0x58, +0x58 of an object it holds (the level object for a notify); threads of BroLvl_mons1_Sdk3, BroLvl_mons1_Event3AiTrig3; in an SEH frame, its script strings released
void BroLvl_mons1_Event3AiTrig2(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 007279A0 push 0xFFFFFFFF
    Push(c, 0x36417Bu);  // 007279A2 push 0x36417B
    c.eax = R32(c.fs_base);  // 007279A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 007279AD push eax
    W32(c.fs_base, c.esp);  // 007279AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x40u;  // 007279B5 sub esp, 0x40
    Push(c, c.ebx);  // 007279B8 push ebx
    Push(c, c.ebp);  // 007279B9 push ebp
    c.ebp = 0u;  // 007279BA xor ebp, ebp
    Push(c, c.esi);  // 007279BC push esi
    Push(c, c.edi);  // 007279BD push edi
    W32(c.esp + 0x20u, c.ebp);  // 007279BE mov [esp+0x20], ebp
    W32(c.esp + 0x24u, c.ebp);  // 007279C2 mov [esp+0x24], ebp
    W32(c.esp + 0x28u, c.ebp);  // 007279C6 mov [esp+0x28], ebp
    W32(c.esp + 0x58u, c.ebp);  // 007279CA mov [esp+0x58], ebp
    W32(c.esp + 0x2Cu, c.ebp);  // 007279CE mov [esp+0x2C], ebp
    W32(c.esp + 0x30u, c.ebp);  // 007279D2 mov [esp+0x30], ebp
    W32(c.esp + 0x34u, c.ebp);  // 007279D6 mov [esp+0x34], ebp
    Push(c, 0x81D080u);  // 007279DA push 0x81D080
    c.ecx = c.esp + 0x18u;  // 007279DF lea ecx, [esp+0x18]
    W8(c.esp + 0x5Cu, uint8_t(0x1u));  // 007279E3 mov byte ptr [esp+0x5C], 0x01
    CallAt(c, 0x0011EB50, 0x007279ED);  // 007279E8 call 0x0011EB50
    Push(c, 0x83AA58u);  // 007279ED push 0x83AA58
    Push(c, c.ecx);  // 007279F2 push ecx
    W32(c.esp + 0x24u, c.esp);  // 007279F3 mov [esp+0x24], esp
    c.esi = c.esp;  // 007279F7 mov esi, esp
    Push(c, c.ebp);  // 007279F9 push ebp
    Push(c, c.ebp);  // 007279FA push ebp
    Push(c, c.ebp);  // 007279FB push ebp
    c.eax = c.esp + 0x28u;  // 007279FC lea eax, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 00727A00 push 0xD786B4C
    Push(c, c.eax);  // 00727A05 push eax
    W8(c.esp + 0x74u, uint8_t(0x2u));  // 00727A06 mov byte ptr [esp+0x74], 0x02
    CallAt(c, R32(0x9221C4u), 0x00727A11);  // 00727A0B call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00727A11 add esp, 0x14
    W32(c.esi, c.eax);  // 00727A14 mov [esi], eax
    CallAt(c, 0x0011E750, 0x00727A1B);  // 00727A16 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 00727A1B add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 00727A1E lea ecx, [esp+0x14]
    W8(c.esp + 0x58u, uint8_t(0x1u));  // 00727A22 mov byte ptr [esp+0x58], 0x01
    CallAt(c, 0x0011D640, 0x00727A2C);  // 00727A27 call 0x0011D640
    c.eax = R32(0x921FDCu);  // 00727A2C mov eax, [0x00921FDC]
    if (c.eax != c.ebp) {  // 00727A33 jz 0x00727A3A
        c.eax = c.eax + 0x4u;  // 00727A35 add eax, 0x04
        goto loc_00727A3C;  // 00727A38 jmp 0x00727A3C
    }
    c.eax = 0u;  // 00727A3A xor eax, eax
loc_00727A3C:
    c.esi = R32(c.eax);  // 00727A3C mov esi, [eax]
    Push(c, 0xCu);  // 00727A3E push 0x0C
    CallAt(c, R32(0x922928u), 0x00727A46);  // 00727A40 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00727A46 add esp, 0x04
    if (c.eax != c.ebp) {  // 00727A4B jz 0x00727A5F
        W32(c.eax, 0x7F5BA0u);  // 00727A4D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x7202E0u);  // 00727A53 mov dword ptr [eax+0x04], 0x7202E0
        W32(c.eax + 0x8u, c.esi);  // 00727A5A mov [eax+0x08], esi
        goto loc_00727A61;  // 00727A5D jmp 0x00727A61
    }
    c.eax = 0u;  // 00727A5F xor eax, eax
loc_00727A61:
    Push(c, c.ebp);  // 00727A61 push ebp
    Push(c, c.eax);  // 00727A62 push eax
    Push(c, c.esi);  // 00727A63 push esi
    Push(c, c.ebp);  // 00727A64 push ebp
    Push(c, c.ebp);  // 00727A65 push ebp
    Push(c, c.ebp);  // 00727A66 push ebp
    CallAt(c, R32(0x92216Cu), 0x00727A6D);  // 00727A67 call [0x0092216C]
    c.eax = R32(0x921FDCu);  // 00727A6D mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 00727A72 add esp, 0x18
    if (c.eax != c.ebp) {  // 00727A77 jz 0x00727A7E
        c.eax = c.eax + 0x4u;  // 00727A79 add eax, 0x04
        goto loc_00727A80;  // 00727A7C jmp 0x00727A80
    }
    c.eax = 0u;  // 00727A7E xor eax, eax
loc_00727A80:
    c.esi = R32(c.eax);  // 00727A80 mov esi, [eax]
    Push(c, 0xCu);  // 00727A82 push 0x0C
    CallAt(c, R32(0x922928u), 0x00727A8A);  // 00727A84 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00727A8A add esp, 0x04
    if (c.eax != c.ebp) {  // 00727A8F jz 0x00727AA3
        W32(c.eax, 0x7F5BA0u);  // 00727A91 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x71FA10u);  // 00727A97 mov dword ptr [eax+0x04], 0x71FA10
        W32(c.eax + 0x8u, c.esi);  // 00727A9E mov [eax+0x08], esi
        goto loc_00727AA5;  // 00727AA1 jmp 0x00727AA5
    }
    c.eax = 0u;  // 00727AA3 xor eax, eax
loc_00727AA5:
    Push(c, c.ebp);  // 00727AA5 push ebp
    Push(c, c.eax);  // 00727AA6 push eax
    Push(c, c.esi);  // 00727AA7 push esi
    Push(c, c.ebp);  // 00727AA8 push ebp
    Push(c, c.ebp);  // 00727AA9 push ebp
    Push(c, c.ebp);  // 00727AAA push ebp
    CallAt(c, R32(0x92216Cu), 0x00727AB1);  // 00727AAB call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00727AB1 add esp, 0x18
    Push(c, 0x81D074u);  // 00727AB4 push 0x81D074
    c.ecx = c.esp + 0x18u;  // 00727AB9 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00727AC2);  // 00727ABD call 0x0011EB50
    Push(c, c.ebp);  // 00727AC2 push ebp
    c.ecx = c.esp + 0x30u;  // 00727AC3 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 00727AC7 push ecx
    c.eax = 0xD786B4Cu;  // 00727AC8 mov eax, 0xD786B4C
    Push(c, c.eax);  // 00727ACD push eax
    c.edx = c.esp + 0x20u;  // 00727ACE lea edx, [esp+0x20]
    Push(c, c.edx);  // 00727AD2 push edx
    W8(c.esp + 0x68u, uint8_t(0x3u));  // 00727AD3 mov byte ptr [esp+0x68], 0x03
    CallAt(c, 0x0011F5D0, 0x00727ADD);  // 00727AD8 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00727ADD add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 00727AE0 lea ecx, [esp+0x14]
    W8(c.esp + 0x58u, uint8_t(0x1u));  // 00727AE4 mov byte ptr [esp+0x58], 0x01
    CallAt(c, 0x0011D640, 0x00727AEE);  // 00727AE9 call 0x0011D640
    c.ecx = R32(c.esp + 0x34u);  // 00727AEE mov ecx, [esp+0x34]
    c.eax = 0u;  // 00727AF2 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 00727AF6 setnle al
    if (c.eax == c.ebp) goto loc_00727D4C;  // 00727AFB jz 0x00727D4C
    c.esi = 0x1u;  // 00727B01 mov esi, 0x01
loc_00727B06:
    c.edi = c.esi - 0x1u;  // 00727B06 lea edi, [esi-0x01]
    if (c.edi < c.ecx) {  // 00727B0B jnb 0x00727B15
        c.eax = R32(c.esp + 0x2Cu);  // 00727B0D mov eax, [esp+0x2C]
        c.eax = c.eax + c.ebp;  // 00727B11 add eax, ebp
        goto loc_00727B2A;  // 00727B13 jmp 0x00727B2A
    }
    c.ecx = c.esi + 0x3u;  // 00727B15 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00727B18 push ecx
    Push(c, c.esi);  // 00727B19 push esi
    c.ecx = c.esp + 0x34u;  // 00727B1A lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x00727B23);  // 00727B1E call 0x00015A90
    c.edx = R32(c.esp + 0x2Cu);  // 00727B23 mov edx, [esp+0x2C]
    c.eax = c.edx + c.ebp * 1;  // 00727B27 lea eax, [edx+ebp*1]
loc_00727B2A:
    c.eax = R32(c.eax);  // 00727B2A mov eax, [eax]
    Push(c, c.eax);  // 00727B2C push eax
    c.ecx = c.esp + 0x48u;  // 00727B2D lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 00727B31 push ecx
    CallAt(c, R32(0x922B20u), 0x00727B38);  // 00727B32 call [0x00922B20]
    c.edx = R32(c.eax + 0x4u);  // 00727B38 mov edx, [eax+0x04]
    c.ebx = R32(c.eax);  // 00727B3B mov ebx, [eax]
    c.eax = R32(c.eax + 0x8u);  // 00727B3D mov eax, [eax+0x08]
    W32(c.esp + 0x48u, c.eax);  // 00727B40 mov [esp+0x48], eax
    c.eax = R32(c.esp + 0x3Cu);  // 00727B44 mov eax, [esp+0x3C]
    c.esp = c.esp + 0x8u;  // 00727B48 add esp, 0x08
    ua = c.edi; ub = c.eax;
    W32(c.esp + 0x3Cu, c.edx);  // 00727B4D mov [esp+0x3C], edx
    if (ua < ub) {  // 00727B51 jnb 0x00727B5C
        c.ecx = R32(c.esp + 0x2Cu);  // 00727B53 mov ecx, [esp+0x2C]
        c.edi = c.ecx + c.ebp * 1;  // 00727B57 lea edi, [ecx+ebp*1]
        goto loc_00727B71;  // 00727B5A jmp 0x00727B71
    }
    c.edx = c.esi + 0x3u;  // 00727B5C lea edx, [esi+0x03]
    Push(c, c.edx);  // 00727B5F push edx
    Push(c, c.esi);  // 00727B60 push esi
    c.ecx = c.esp + 0x34u;  // 00727B61 lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x00727B6A);  // 00727B65 call 0x00015A90
    c.eax = R32(c.esp + 0x2Cu);  // 00727B6A mov eax, [esp+0x2C]
    c.edi = c.eax + c.ebp * 1;  // 00727B6E lea edi, [eax+ebp*1]
loc_00727B71:
    c.ecx = R32(c.esp + 0x40u);  // 00727B71 mov ecx, [esp+0x40]
    c.edx = R32(c.esp + 0x3Cu);  // 00727B75 mov edx, [esp+0x3C]
    Push(c, c.ecx);  // 00727B79 push ecx
    Push(c, c.edx);  // 00727B7A push edx
    Push(c, c.ebx);  // 00727B7B push ebx
    CallAt(c, R32(0x92249Cu), 0x00727B82);  // 00727B7C call [0x0092249C]
    c.ecx = R32(c.edi);  // 00727B82 mov ecx, [edi]
    Push(c, c.eax);  // 00727B84 push eax
    Push(c, c.ecx);  // 00727B85 push ecx
    CallAt(c, R32(0x922520u), 0x00727B8C);  // 00727B86 call [0x00922520]
    W32(c.esp + 0x28u, c.eax);  // 00727B8C mov [esp+0x28], eax
    c.eax = R32(c.esp + 0x3Cu);  // 00727B90 mov eax, [esp+0x3C]
    c.ebx = c.esi - 0x1u;  // 00727B94 lea ebx, [esi-0x01]
    c.esp = c.esp + 0x14u;  // 00727B97 add esp, 0x14
    if (c.ebx < c.eax) {  // 00727B9C jnb 0x00727BA7
        c.eax = R32(c.esp + 0x20u);  // 00727B9E mov eax, [esp+0x20]
        c.edi = c.eax + c.ebp * 1;  // 00727BA2 lea edi, [eax+ebp*1]
        goto loc_00727BBC;  // 00727BA5 jmp 0x00727BBC
    }
    c.ecx = c.esi + 0x3u;  // 00727BA7 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00727BAA push ecx
    Push(c, c.esi);  // 00727BAB push esi
    c.ecx = c.esp + 0x28u;  // 00727BAC lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x00727BB5);  // 00727BB0 call 0x00015A90
    c.edx = R32(c.esp + 0x20u);  // 00727BB5 mov edx, [esp+0x20]
    c.edi = c.edx + c.ebp * 1;  // 00727BB9 lea edi, [edx+ebp*1]
loc_00727BBC:
    c.ecx = R32(c.esp + 0x14u);  // 00727BBC mov ecx, [esp+0x14]
    c.eax = c.edi;  // 00727BC0 mov eax, edi
    Push(c, 0x3F000000u);  // 00727BC2 push 0x3F000000
    W32(c.eax, c.ecx);  // 00727BC7 mov [eax], ecx
    CallAt(c, 0x0011E4F0, 0x00727BCE);  // 00727BC9 call 0x0011E4F0
    c.eax = R32(c.esp + 0x2Cu);  // 00727BCE mov eax, [esp+0x2C]
    c.esp = c.esp + 0x4u;  // 00727BD2 add esp, 0x04
    if (c.ebx >= c.eax) {  // 00727BD7 jb 0x00727BEE
        c.edx = c.esi + 0x3u;  // 00727BD9 lea edx, [esi+0x03]
        Push(c, c.edx);  // 00727BDC push edx
        Push(c, c.esi);  // 00727BDD push esi
        c.ecx = c.esp + 0x28u;  // 00727BDE lea ecx, [esp+0x28]
        CallAt(c, 0x00015A90, 0x00727BE7);  // 00727BE2 call 0x00015A90
        c.eax = R32(c.esp + 0x20u);  // 00727BE7 mov eax, [esp+0x20]
        c.edi = c.eax + c.ebp * 1;  // 00727BEB lea edi, [eax+ebp*1]
    }
    c.ecx = R32(c.edi);  // 00727BEE mov ecx, [edi]
    Push(c, 0x47C35000u);  // 00727BF0 push 0x47C35000
    Push(c, c.ecx);  // 00727BF5 push ecx
    CallAt(c, R32(0x922D0Cu), 0x00727BFC);  // 00727BF6 call [0x00922D0C]
    c.eax = R32(c.esp + 0x30u);  // 00727BFC mov eax, [esp+0x30]
    c.esp = c.esp + 0x8u;  // 00727C00 add esp, 0x08
    if (c.ebx >= c.eax) {  // 00727C05 jb 0x00727C1C
        c.edx = c.esi + 0x3u;  // 00727C07 lea edx, [esi+0x03]
        Push(c, c.edx);  // 00727C0A push edx
        Push(c, c.esi);  // 00727C0B push esi
        c.ecx = c.esp + 0x28u;  // 00727C0C lea ecx, [esp+0x28]
        CallAt(c, 0x00015A90, 0x00727C15);  // 00727C10 call 0x00015A90
        c.eax = R32(c.esp + 0x20u);  // 00727C15 mov eax, [esp+0x20]
        c.edi = c.eax + c.ebp * 1;  // 00727C19 lea edi, [eax+ebp*1]
    }
    c.ecx = R32(c.edi);  // 00727C1C mov ecx, [edi]
    Push(c, 0x40800000u);  // 00727C1E push 0x40800000
    Push(c, c.ecx);  // 00727C23 push ecx
    CallAt(c, R32(0x922DF4u), 0x00727C2A);  // 00727C24 call [0x00922DF4]
    c.eax = R32(c.esp + 0x30u);  // 00727C2A mov eax, [esp+0x30]
    c.esp = c.esp + 0x8u;  // 00727C2E add esp, 0x08
    if (c.ebx >= c.eax) {  // 00727C33 jb 0x00727C4A
        c.edx = c.esi + 0x3u;  // 00727C35 lea edx, [esi+0x03]
        Push(c, c.edx);  // 00727C38 push edx
        Push(c, c.esi);  // 00727C39 push esi
        c.ecx = c.esp + 0x28u;  // 00727C3A lea ecx, [esp+0x28]
        CallAt(c, 0x00015A90, 0x00727C43);  // 00727C3E call 0x00015A90
        c.eax = R32(c.esp + 0x20u);  // 00727C43 mov eax, [esp+0x20]
        c.edi = c.eax + c.ebp * 1;  // 00727C47 lea edi, [eax+ebp*1]
    }
    c.ecx = R32(c.edi);  // 00727C4A mov ecx, [edi]
    Push(c, 0x0u);  // 00727C4C push 0x00
    Push(c, c.ecx);  // 00727C4E push ecx
    CallAt(c, R32(0x922D24u), 0x00727C55);  // 00727C4F call [0x00922D24]
    c.eax = R32(c.esp + 0x3Cu);  // 00727C55 mov eax, [esp+0x3C]
    c.esp = c.esp + 0x8u;  // 00727C59 add esp, 0x08
    if (c.ebx < c.eax) {  // 00727C5E jnb 0x00727C69
        c.edx = R32(c.esp + 0x2Cu);  // 00727C60 mov edx, [esp+0x2C]
        c.ecx = c.edx + c.ebp * 1;  // 00727C64 lea ecx, [edx+ebp*1]
        goto loc_00727C7D;  // 00727C67 jmp 0x00727C7D
    }
    c.eax = c.esi + 0x3u;  // 00727C69 lea eax, [esi+0x03]
    Push(c, c.eax);  // 00727C6C push eax
    Push(c, c.esi);  // 00727C6D push esi
    c.ecx = c.esp + 0x34u;  // 00727C6E lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x00727C77);  // 00727C72 call 0x00015A90
    c.ecx = R32(c.esp + 0x2Cu);  // 00727C77 mov ecx, [esp+0x2C]
    c.ecx = c.ecx + c.ebp;  // 00727C7B add ecx, ebp
loc_00727C7D:
    c.edx = c.esp + 0x18u;  // 00727C7D lea edx, [esp+0x18]
    Push(c, c.edx);  // 00727C81 push edx
    CallAt(c, 0x0011A0D0, 0x00727C87);  // 00727C82 call 0x0011A0D0
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x18u;  // 00727C8A lea ecx, [esp+0x18]
    W8(c.esp + 0x13u, uint8_t((ua != ub) ? 1u : 0u));  // 00727C8E setnz byte ptr [esp+0x13]
    CallAt(c, 0x0011D640, 0x00727C98);  // 00727C93 call 0x0011D640
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x13u)));  // 00727C98 mov al, byte ptr [esp+0x13]
    if ((c.eax & 0xFF) == 0) goto loc_00727D30;  // 00727C9E jz 0x00727D30
    if (c.ebx < R32(c.esp + 0x34u)) {  // 00727CA8 jnb 0x00727CB3
        c.eax = R32(c.esp + 0x2Cu);  // 00727CAA mov eax, [esp+0x2C]
        c.ecx = c.eax + c.ebp * 1;  // 00727CAE lea ecx, [eax+ebp*1]
        goto loc_00727CC8;  // 00727CB1 jmp 0x00727CC8
    }
    c.ecx = c.esi + 0x3u;  // 00727CB3 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00727CB6 push ecx
    Push(c, c.esi);  // 00727CB7 push esi
    c.ecx = c.esp + 0x34u;  // 00727CB8 lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x00727CC1);  // 00727CBC call 0x00015A90
    c.edx = R32(c.esp + 0x2Cu);  // 00727CC1 mov edx, [esp+0x2C]
    c.ecx = c.edx + c.ebp * 1;  // 00727CC5 lea ecx, [edx+ebp*1]
loc_00727CC8:
    c.eax = c.esp + 0x1Cu;  // 00727CC8 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00727CCC push eax
    CallAt(c, 0x0011A0D0, 0x00727CD2);  // 00727CCD call 0x0011A0D0
    W32(c.esp + 0x14u, c.eax);  // 00727CD2 mov [esp+0x14], eax
    ua = c.ebx; ub = R32(c.esp + 0x28u);
    W8(c.esp + 0x58u, uint8_t(0x4u));  // 00727CDA mov byte ptr [esp+0x58], 0x04
    if (ua >= ub) {  // 00727CDF jb 0x00727CF6
        c.ecx = c.esi + 0x3u;  // 00727CE1 lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 00727CE4 push ecx
        Push(c, c.esi);  // 00727CE5 push esi
        c.ecx = c.esp + 0x28u;  // 00727CE6 lea ecx, [esp+0x28]
        CallAt(c, 0x00015A90, 0x00727CEF);  // 00727CEA call 0x00015A90
        c.edx = R32(c.esp + 0x20u);  // 00727CEF mov edx, [esp+0x20]
        c.edi = c.edx + c.ebp * 1;  // 00727CF3 lea edi, [edx+ebp*1]
    }
    c.eax = R32(c.esp + 0x14u);  // 00727CF6 mov eax, [esp+0x14]
    c.edi = R32(c.edi);  // 00727CFA mov edi, [edi]
    Push(c, c.eax);  // 00727CFC push eax
    Push(c, c.edi);  // 00727CFD push edi
    CallAt(c, 0x0011DB20, 0x00727D03);  // 00727CFE call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00727D03 add esp, 0x04
    if (c.eax == 0) {  // 00727D08 jnz 0x00727D0F
        c.eax = 0x922E94u;  // 00727D0A mov eax, 0x922E94
    }
    Push(c, 0x4CDB7271u);  // 00727D0F push 0x4CDB7271
    c.ecx = c.eax;  // 00727D14 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x00727D1B);  // 00727D16 call 0x00458DA0
    c.ecx = c.eax;  // 00727D1B mov ecx, eax
    CallAt(c, 0x0011D600, 0x00727D22);  // 00727D1D call 0x0011D600
    c.ecx = c.esp + 0x1Cu;  // 00727D22 lea ecx, [esp+0x1C]
    W8(c.esp + 0x58u, uint8_t(0x1u));  // 00727D26 mov byte ptr [esp+0x58], 0x01
    CallAt(c, 0x0011D640, 0x00727D30);  // 00727D2B call 0x0011D640
loc_00727D30:
    c.ecx = R32(c.esp + 0x34u);  // 00727D30 mov ecx, [esp+0x34]
    c.esi = c.esi + 1u;  // 00727D34 inc esi
    c.eax = 0u;  // 00727D35 xor eax, eax
    c.ebp = c.ebp + 0x4u;  // 00727D37 add ebp, 0x04
    c.edx = c.esi - 0x1u;  // 00727D3A lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 00727D3F setl al
    if (c.eax != 0) goto loc_00727B06;  // 00727D44 jnz 0x00727B06
    c.ebp = 0u;  // 00727D4A xor ebp, ebp
loc_00727D4C:
    c.edx = R32(c.esp + 0x28u);  // 00727D4C mov edx, [esp+0x28]
    c.eax = 0u;  // 00727D50 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.ebp)) ? 1u : 0u);  // 00727D54 setnle al
    if (c.eax == c.ebp) goto loc_00727E53;  // 00727D59 jz 0x00727E53
    c.ebx = 0u;  // 00727D5F xor ebx, ebx
    c.edi = 0x1u;  // 00727D61 mov edi, 0x01
loc_00727D66:
    c.eax = R32(c.esp + 0x28u);  // 00727D66 mov eax, [esp+0x28]
    c.esi = c.edi - 0x1u;  // 00727D6A lea esi, [edi-0x01]
    if (c.esi < c.eax) {  // 00727D6F jnb 0x00727D7A
        c.eax = R32(c.esp + 0x20u);  // 00727D71 mov eax, [esp+0x20]
        c.ebp = c.ebx + c.eax * 1;  // 00727D75 lea ebp, [ebx+eax*1]
        goto loc_00727D8F;  // 00727D78 jmp 0x00727D8F
    }
    c.ecx = c.edi + 0x3u;  // 00727D7A lea ecx, [edi+0x03]
    Push(c, c.ecx);  // 00727D7D push ecx
    Push(c, c.edi);  // 00727D7E push edi
    c.ecx = c.esp + 0x28u;  // 00727D7F lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x00727D88);  // 00727D83 call 0x00015A90
    c.edx = R32(c.esp + 0x20u);  // 00727D88 mov edx, [esp+0x20]
    c.ebp = c.ebx + c.edx * 1;  // 00727D8C lea ebp, [ebx+edx*1]
loc_00727D8F:
    c.eax = R32(c.ebp);  // 00727D8F mov eax, [ebp]
    Push(c, c.eax);  // 00727D92 push eax
    CallAt(c, R32(0x922210u), 0x00727D99);  // 00727D93 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00727D99 add esp, 0x04
    if (c.eax == 0) goto loc_00727E37;  // 00727D9E jz 0x00727E37
    if (c.esi >= R32(c.esp + 0x28u)) {  // 00727DA8 jb 0x00727DBF
        c.eax = c.edi + 0x3u;  // 00727DAA lea eax, [edi+0x03]
        Push(c, c.eax);  // 00727DAD push eax
        Push(c, c.edi);  // 00727DAE push edi
        c.ecx = c.esp + 0x28u;  // 00727DAF lea ecx, [esp+0x28]
        CallAt(c, 0x00015A90, 0x00727DB8);  // 00727DB3 call 0x00015A90
        c.ecx = R32(c.esp + 0x20u);  // 00727DB8 mov ecx, [esp+0x20]
        c.ebp = c.ebx + c.ecx * 1;  // 00727DBC lea ebp, [ebx+ecx*1]
    }
    Push(c, c.ecx);  // 00727DBF push ecx
    c.eax = c.ebp;  // 00727DC0 mov eax, ebp
    c.edx = R32(c.eax);  // 00727DC2 mov edx, [eax]
    c.ecx = c.esp;  // 00727DC4 mov ecx, esp
    c.esi = c.esp + 0x17u;  // 00727DC6 lea esi, [esp+0x17]
    W32(c.esp + 0x20u, c.esp);  // 00727DCA mov [esp+0x20], esp
    W32(c.ecx, c.edx);  // 00727DCE mov [ecx], edx
    CallAt(c, 0x006E0580, 0x00727DD5);  // 00727DD0 call 0x006E0580
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00727DD5 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 00727DD7 add esp, 0x04
    if ((c.ecx & 0xFF) == 0) goto loc_00727E37;  // 00727DDC jz 0x00727E37
    c.ecx = R32(c.esp + 0x28u);  // 00727DDE mov ecx, [esp+0x28]
    c.eax = c.edi - 0x1u;  // 00727DE2 lea eax, [edi-0x01]
    if (c.eax >= c.ecx) {  // 00727DE7 jb 0x00727DFE
        c.eax = c.edi + 0x3u;  // 00727DE9 lea eax, [edi+0x03]
        Push(c, c.eax);  // 00727DEC push eax
        Push(c, c.edi);  // 00727DED push edi
        c.ecx = c.esp + 0x28u;  // 00727DEE lea ecx, [esp+0x28]
        CallAt(c, 0x00015A90, 0x00727DF7);  // 00727DF2 call 0x00015A90
        c.ecx = R32(c.esp + 0x20u);  // 00727DF7 mov ecx, [esp+0x20]
        c.ebp = c.ebx + c.ecx * 1;  // 00727DFB lea ebp, [ebx+ecx*1]
    }
    c.esi = R32(c.ebp);  // 00727DFE mov esi, [ebp]
    Push(c, 0xCu);  // 00727E01 push 0x0C
    CallAt(c, R32(0x922928u), 0x00727E09);  // 00727E03 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00727E09 add esp, 0x04
    if (c.eax != 0) {  // 00727E0E jz 0x00727E22
        W32(c.eax, 0x7F5BA0u);  // 00727E10 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6E51C0u);  // 00727E16 mov dword ptr [eax+0x04], 0x6E51C0
        W32(c.eax + 0x8u, c.esi);  // 00727E1D mov [eax+0x08], esi
        goto loc_00727E24;  // 00727E20 jmp 0x00727E24
    }
    c.eax = 0u;  // 00727E22 xor eax, eax
loc_00727E24:
    Push(c, 0x0u);  // 00727E24 push 0x00
    Push(c, c.eax);  // 00727E26 push eax
    Push(c, c.esi);  // 00727E27 push esi
    Push(c, 0x0u);  // 00727E28 push 0x00
    Push(c, 0x0u);  // 00727E2A push 0x00
    Push(c, 0x0u);  // 00727E2C push 0x00
    CallAt(c, R32(0x92216Cu), 0x00727E34);  // 00727E2E call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00727E34 add esp, 0x18
loc_00727E37:
    c.esi = R32(c.esp + 0x28u);  // 00727E37 mov esi, [esp+0x28]
    c.edi = c.edi + 1u;  // 00727E3B inc edi
    c.eax = 0u;  // 00727E3C xor eax, eax
    c.ebx = c.ebx + 0x4u;  // 00727E3E add ebx, 0x04
    c.edx = c.edi - 0x1u;  // 00727E41 lea edx, [edi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.esi)) ? 1u : 0u);  // 00727E46 setl al
    if (c.eax != 0) goto loc_00727D66;  // 00727E4B jnz 0x00727D66
    c.ebp = 0u;  // 00727E51 xor ebp, ebp
loc_00727E53:
    Push(c, 0x81D05Cu);  // 00727E53 push 0x81D05C
    c.ecx = c.esp + 0x18u;  // 00727E58 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00727E61);  // 00727E5C call 0x0011EB50
    Push(c, 0x83AA58u);  // 00727E61 push 0x83AA58
    Push(c, c.ecx);  // 00727E66 push ecx
    W32(c.esp + 0x24u, c.esp);  // 00727E67 mov [esp+0x24], esp
    c.esi = c.esp;  // 00727E6B mov esi, esp
    Push(c, c.ebp);  // 00727E6D push ebp
    Push(c, c.ebp);  // 00727E6E push ebp
    Push(c, c.ebp);  // 00727E6F push ebp
    c.eax = c.esp + 0x28u;  // 00727E70 lea eax, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 00727E74 push 0xD786B4C
    Push(c, c.eax);  // 00727E79 push eax
    W8(c.esp + 0x74u, uint8_t(0x5u));  // 00727E7A mov byte ptr [esp+0x74], 0x05
    CallAt(c, R32(0x9221C4u), 0x00727E85);  // 00727E7F call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00727E85 add esp, 0x14
    W32(c.esi, c.eax);  // 00727E88 mov [esi], eax
    CallAt(c, 0x0011E750, 0x00727E8F);  // 00727E8A call 0x0011E750
    c.esp = c.esp + 0x8u;  // 00727E8F add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 00727E92 lea ecx, [esp+0x14]
    W8(c.esp + 0x58u, uint8_t(0x1u));  // 00727E96 mov byte ptr [esp+0x58], 0x01
    CallAt(c, 0x0011D640, 0x00727EA0);  // 00727E9B call 0x0011D640
    c.eax = R32(0x921FDCu);  // 00727EA0 mov eax, [0x00921FDC]
    if (c.eax != c.ebp) {  // 00727EA7 jz 0x00727EAE
        c.eax = c.eax + 0x4u;  // 00727EA9 add eax, 0x04
        goto loc_00727EB0;  // 00727EAC jmp 0x00727EB0
    }
    c.eax = 0u;  // 00727EAE xor eax, eax
loc_00727EB0:
    c.esi = R32(c.eax);  // 00727EB0 mov esi, [eax]
    Push(c, 0xCu);  // 00727EB2 push 0x0C
    CallAt(c, R32(0x922928u), 0x00727EBA);  // 00727EB4 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00727EBA add esp, 0x04
    if (c.eax != c.ebp) {  // 00727EBF jz 0x00727ED3
        W32(c.eax, 0x7F5BA0u);  // 00727EC1 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x726A00u);  // 00727EC7 mov dword ptr [eax+0x04], 0x726A00
        W32(c.eax + 0x8u, c.esi);  // 00727ECE mov [eax+0x08], esi
        goto loc_00727ED5;  // 00727ED1 jmp 0x00727ED5
    }
    c.eax = 0u;  // 00727ED3 xor eax, eax
loc_00727ED5:
    Push(c, c.ebp);  // 00727ED5 push ebp
    Push(c, c.eax);  // 00727ED6 push eax
    Push(c, c.esi);  // 00727ED7 push esi
    Push(c, c.ebp);  // 00727ED8 push ebp
    Push(c, c.ebp);  // 00727ED9 push ebp
    Push(c, c.ebp);  // 00727EDA push ebp
    CallAt(c, R32(0x92216Cu), 0x00727EE1);  // 00727EDB call [0x0092216C]
    c.edx = R32(c.esp + 0x40u);  // 00727EE1 mov edx, [esp+0x40]
    c.eax = 0u;  // 00727EE5 xor eax, eax
    c.esp = c.esp + 0x18u;  // 00727EE7 add esp, 0x18
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.ebp)) ? 1u : 0u);  // 00727EEC setnle al
    if (c.eax == c.ebp) goto loc_00727F7A;  // 00727EF1 jz 0x00727F7A
    c.esi = 0x1u;  // 00727EF7 mov esi, 0x01
    c.esp = c.esp;  // 00727EFC lea esp, [esp]
loc_00727F00:
    c.eax = R32(c.esp + 0x28u);  // 00727F00 mov eax, [esp+0x28]
    c.ebx = c.esi - 0x1u;  // 00727F04 lea ebx, [esi-0x01]
    if (c.ebx < c.eax) {  // 00727F09 jnb 0x00727F14
        c.ecx = R32(c.esp + 0x20u);  // 00727F0B mov ecx, [esp+0x20]
        c.edi = c.ecx + c.ebp * 1;  // 00727F0F lea edi, [ecx+ebp*1]
        goto loc_00727F29;  // 00727F12 jmp 0x00727F29
    }
    c.edx = c.esi + 0x3u;  // 00727F14 lea edx, [esi+0x03]
    Push(c, c.edx);  // 00727F17 push edx
    Push(c, c.esi);  // 00727F18 push esi
    c.ecx = c.esp + 0x28u;  // 00727F19 lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x00727F22);  // 00727F1D call 0x00015A90
    c.eax = R32(c.esp + 0x20u);  // 00727F22 mov eax, [esp+0x20]
    c.edi = c.eax + c.ebp * 1;  // 00727F26 lea edi, [eax+ebp*1]
loc_00727F29:
    c.eax = R32(c.edi);  // 00727F29 mov eax, [edi]
    Push(c, c.eax);  // 00727F2B push eax
    CallAt(c, R32(0x922210u), 0x00727F32);  // 00727F2C call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00727F32 add esp, 0x04
    if (c.eax != 0) {  // 00727F37 jz 0x00727F60
        if (c.ebx >= R32(c.esp + 0x28u)) {  // 00727F3D jb 0x00727F54
            c.ecx = c.esi + 0x3u;  // 00727F3F lea ecx, [esi+0x03]
            Push(c, c.ecx);  // 00727F42 push ecx
            Push(c, c.esi);  // 00727F43 push esi
            c.ecx = c.esp + 0x28u;  // 00727F44 lea ecx, [esp+0x28]
            CallAt(c, 0x00015A90, 0x00727F4D);  // 00727F48 call 0x00015A90
            c.edx = R32(c.esp + 0x20u);  // 00727F4D mov edx, [esp+0x20]
            c.edi = c.edx + c.ebp * 1;  // 00727F51 lea edi, [edx+ebp*1]
        }
        c.edi = R32(c.edi);  // 00727F54 mov edi, [edi]
        Push(c, c.edi);  // 00727F56 push edi
        CallAt(c, R32(0x922540u), 0x00727F5D);  // 00727F57 call [0x00922540]
        c.esp = c.esp + 0x4u;  // 00727F5D add esp, 0x04
    }
    c.edx = R32(c.esp + 0x28u);  // 00727F60 mov edx, [esp+0x28]
    c.esi = c.esi + 1u;  // 00727F64 inc esi
    c.ecx = 0u;  // 00727F65 xor ecx, ecx
    c.eax = c.esi - 0x1u;  // 00727F67 lea eax, [esi-0x01]
    c.ebp = c.ebp + 0x4u;  // 00727F6A add ebp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(c.edx)) ? 1u : 0u);  // 00727F6F setl cl
    c.eax = c.ecx;  // 00727F72 mov eax, ecx
    if (c.eax != 0) goto loc_00727F00;  // 00727F76 jnz 0x00727F00
    c.ebp = 0u;  // 00727F78 xor ebp, ebp
loc_00727F7A:
    c.eax = R32(c.esp + 0x2Cu);  // 00727F7A mov eax, [esp+0x2C]
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x58u, uint8_t(0x0u));  // 00727F80 mov byte ptr [esp+0x58], 0x00
    if (ua != ub) {  // 00727F85 jz 0x00727F90
        Push(c, c.eax);  // 00727F87 push eax
        CallAt(c, 0x002F5E10, 0x00727F8D);  // 00727F88 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00727F8D add esp, 0x04
    }
    c.eax = R32(c.esp + 0x20u);  // 00727F90 mov eax, [esp+0x20]
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x58u, 0xFFFFFFFFu);  // 00727F96 mov dword ptr [esp+0x58], 0xFFFFFFFF
    if (ua != ub) {  // 00727F9E jz 0x00727FA9
        Push(c, c.eax);  // 00727FA0 push eax
        CallAt(c, 0x002F5E10, 0x00727FA6);  // 00727FA1 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00727FA6 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x50u);  // 00727FA9 mov ecx, [esp+0x50]
    c.edi = Pop(c);  // 00727FAD pop edi
    c.esi = Pop(c);  // 00727FAE pop esi
    c.ebp = Pop(c);  // 00727FAF pop ebp
    W32(c.fs_base, c.ecx);  // 00727FB0 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00727FB7 pop ebx
    c.esp = c.esp + 0x4Cu;  // 00727FB8 add esp, 0x4C
    return Ret(c);  // 00727FBB ret
}

// BroLvl_mons1_Event6MillFinaleP47 (0072B450): calls the script interface's Scr_QueueNotify, the script interface's GScr_GetVehicleNode ("artillery_generic", "mons1_dvehicle_mill", "mons1_dvehicle_mill", "targetname" ...), the script interface's GScr_GetVehicleNode ("targetname", "ss_642"), Scr_Wait, BroScr_StopManagerEnts ("event6_mill_wave3"), the script interface's ScrVehNode_GetAngles ("p47", "event6_millFinale_p47", "v_p47"), the script interface's ScrVehNode_GetOrigin, the script interface's GScr_SpawnVehicle, the script interface's GScr_Vehicle_AttachPath, the script interface's GScr_Vehicle_StartPath, BroScr_PlaneSpawnWingTurrets_P47, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_PlaySound ("P47_By_1"), the script interface's GScr_Vehicle_SetWaitNode, Scr_WaitTill, the script interface's GScr_PlaySoundWithNotify ("BAN_BLO_Thatsrightrunya"), Scr_StartThread_ent_i_f_f_i_i_i_PROLOGUE, Scr_Wait, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, Scr_HashName ("objective 5 complete"), the script interface's Scr_QueueNotify, the script interface's GScr_SaveCheckpoint ("chk_mill4"), the script interface's GScr_PlaySoundWithNotify ("MON_E11L06_HAW_LetsGoOnMe"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread (notify hashes 0xFFFFFFFF, 0x28EE9654, 0x3F800000, 0xF7458E42); sets to 1 the byte +0x70 of an object it holds (the level object for a notify); threads of BroScr_StukaDropBombsThread, BroScr_PlaneDropBombCall_2, BroLvl_mons1_Event6MillWave3Tank, BroLvl_mons1_MillTankDeath, BroLvl_mons1_BridgeExplosions, BroLvl_mons1_Event6Briefing; in an SEH frame, its script strings released
void BroLvl_mons1_Event6MillFinaleP47(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0072B450 push 0xFFFFFFFF
    Push(c, 0x364481u);  // 0072B452 push 0x364481
    c.eax = R32(c.fs_base);  // 0072B457 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0072B45D push eax
    W32(c.fs_base, c.esp);  // 0072B45E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x50u;  // 0072B465 sub esp, 0x50
    c.eax = R32(0x921FDCu);  // 0072B468 mov eax, [0x00921FDC]
    Push(c, c.ebp);  // 0072B46D push ebp
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 0072B46E or ebp, 0xFFFFFFFF
    ua = c.eax;
    Push(c, c.esi);  // 0072B473 push esi
    W32(c.esp + 0x8u, c.ebp);  // 0072B474 mov [esp+0x08], ebp
    W32(c.esp + 0x18u, c.ebp);  // 0072B478 mov [esp+0x18], ebp
    if (ua != 0) {  // 0072B47C jz 0x0072B483
        c.eax = c.eax + 0x4u;  // 0072B47E add eax, 0x04
        goto loc_0072B485;  // 0072B481 jmp 0x0072B485
    }
    c.eax = 0u;  // 0072B483 xor eax, eax
loc_0072B485:
    c.eax = R32(c.eax);  // 0072B485 mov eax, [eax]
    Push(c, 0x28EE9654u);  // 0072B487 push 0x28EE9654
    Push(c, c.eax);  // 0072B48C push eax
    CallAt(c, R32(0x9221A4u), 0x0072B493);  // 0072B48D call [0x009221A4]
    c.ecx = R32(0x921FDCu);  // 0072B493 mov ecx, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 0072B499 add esp, 0x08
    Push(c, 0x7F50F0u);  // 0072B49C push 0x7F50F0
    c.ecx = c.ecx + 0x264u;  // 0072B4A1 add ecx, 0x264
    CallAt(c, 0x0011DD20, 0x0072B4AC);  // 0072B4A7 call 0x0011DD20
    c.ecx = R32(0x921FDCu);  // 0072B4AC mov ecx, [0x00921FDC]
    Push(c, 0x81A20Cu);  // 0072B4B2 push 0x81A20C
    c.ecx = c.ecx + 0x358u;  // 0072B4B7 add ecx, 0x358
    CallAt(c, 0x0011DD20, 0x0072B4C2);  // 0072B4BD call 0x0011DD20
    c.ecx = R32(0x921FDCu);  // 0072B4C2 mov ecx, [0x00921FDC]
    Push(c, 0x81A20Cu);  // 0072B4C8 push 0x81A20C
    c.ecx = c.ecx + 0x480u;  // 0072B4CD add ecx, 0x480
    CallAt(c, 0x0011DD20, 0x0072B4D8);  // 0072B4D3 call 0x0011DD20
    Push(c, 0x82DDA8u);  // 0072B4D8 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0072B4DD lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0072B4E6);  // 0072B4E1 call 0x0011EB50
    Push(c, 0x81D370u);  // 0072B4E6 push 0x81D370
    c.ecx = c.esp + 0x10u;  // 0072B4EB lea ecx, [esp+0x10]
    W32(c.esp + 0x64u, 0x0u);  // 0072B4EF mov dword ptr [esp+0x64], 0x00
    CallAt(c, 0x0011EB50, 0x0072B4FC);  // 0072B4F7 call 0x0011EB50
    Push(c, 0x0u);  // 0072B4FC push 0x00
    Push(c, 0x0u);  // 0072B4FE push 0x00
    c.eax = c.esp + 0x18u;  // 0072B500 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0072B504 push eax
    c.ecx = c.esp + 0x18u;  // 0072B505 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0072B509 push ecx
    W8(c.esp + 0x70u, uint8_t(0x1u));  // 0072B50A mov byte ptr [esp+0x70], 0x01
    CallAt(c, R32(0x9221D0u), 0x0072B515);  // 0072B50F call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 0072B515 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 0072B518 lea ecx, [esp+0x0C]
    W32(c.esp + 0x8u, c.eax);  // 0072B51C mov [esp+0x08], eax
    W8(c.esp + 0x60u, uint8_t(0x0u));  // 0072B520 mov byte ptr [esp+0x60], 0x00
    CallAt(c, 0x0011D640, 0x0072B52A);  // 0072B525 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0072B52A lea ecx, [esp+0x10]
    W32(c.esp + 0x60u, c.ebp);  // 0072B52E mov [esp+0x60], ebp
    CallAt(c, 0x0011D640, 0x0072B537);  // 0072B532 call 0x0011D640
    Push(c, 0x82DDA8u);  // 0072B537 push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 0072B53C lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0072B545);  // 0072B540 call 0x0011EB50
    Push(c, 0x81D368u);  // 0072B545 push 0x81D368
    c.ecx = c.esp + 0x14u;  // 0072B54A lea ecx, [esp+0x14]
    W32(c.esp + 0x64u, 0x2u);  // 0072B54E mov dword ptr [esp+0x64], 0x02
    CallAt(c, 0x0011EB50, 0x0072B55B);  // 0072B556 call 0x0011EB50
    Push(c, 0x0u);  // 0072B55B push 0x00
    Push(c, 0x0u);  // 0072B55D push 0x00
    c.edx = c.esp + 0x14u;  // 0072B55F lea edx, [esp+0x14]
    Push(c, c.edx);  // 0072B563 push edx
    c.eax = c.esp + 0x1Cu;  // 0072B564 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0072B568 push eax
    W8(c.esp + 0x70u, uint8_t(0x3u));  // 0072B569 mov byte ptr [esp+0x70], 0x03
    CallAt(c, R32(0x9221D0u), 0x0072B574);  // 0072B56E call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 0072B574 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 0072B577 lea ecx, [esp+0x10]
    W32(c.esp + 0x18u, c.eax);  // 0072B57B mov [esp+0x18], eax
    W8(c.esp + 0x60u, uint8_t(0x2u));  // 0072B57F mov byte ptr [esp+0x60], 0x02
    CallAt(c, 0x0011D640, 0x0072B589);  // 0072B584 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 0072B589 lea ecx, [esp+0x0C]
    W32(c.esp + 0x60u, c.ebp);  // 0072B58D mov [esp+0x60], ebp
    CallAt(c, 0x0011D640, 0x0072B596);  // 0072B591 call 0x0011D640
    c.esi = 0x3u;  // 0072B596 mov esi, 0x03
    goto loc_0072B5A0;  // 0072B59B jmp 0x0072B5A0
loc_0072B5A0:
    Push(c, 0x3F800000u);  // 0072B5A0 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0072B5AA);  // 0072B5A5 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0072B5AA add esp, 0x04
    c.esi = c.esi - 1u;  // 0072B5AD dec esi
    c.eax = 0u;  // 0072B5AE xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) > 0) ? 1u : 0u);  // 0072B5B2 setnle al
    if (c.eax != 0) goto loc_0072B5A0;  // 0072B5B7 jnz 0x0072B5A0
    Push(c, c.ecx);  // 0072B5B9 push ecx
    c.ecx = c.esp;  // 0072B5BA mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 0072B5BC mov [esp+0x24], esp
    Push(c, 0x922E90u);  // 0072B5C0 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x0072B5CA);  // 0072B5C5 call 0x0011D5E0
    Push(c, c.ecx);  // 0072B5CA push ecx
    c.ecx = c.esp;  // 0072B5CB mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 0072B5CD mov [esp+0x24], esp
    Push(c, 0x81B24Cu);  // 0072B5D1 push 0x81B24C
    W32(c.esp + 0x6Cu, 0x4u);  // 0072B5D6 mov dword ptr [esp+0x6C], 0x04
    CallAt(c, 0x0011EB50, 0x0072B5E3);  // 0072B5DE call 0x0011EB50
    W32(c.esp + 0x68u, c.ebp);  // 0072B5E3 mov [esp+0x68], ebp
    CallAt(c, 0x0013BE00, 0x0072B5EC);  // 0072B5E7 call 0x0013BE00
    c.esp = c.esp + 0x8u;  // 0072B5EC add esp, 0x08
    Push(c, 0x7F82B4u);  // 0072B5EF push 0x7F82B4
    c.ecx = c.esp + 0x18u;  // 0072B5F4 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0072B5FD);  // 0072B5F8 call 0x0011EB50
    Push(c, 0x81D350u);  // 0072B5FD push 0x81D350
    c.ecx = c.esp + 0x10u;  // 0072B602 lea ecx, [esp+0x10]
    W32(c.esp + 0x64u, 0x5u);  // 0072B606 mov dword ptr [esp+0x64], 0x05
    CallAt(c, 0x0011EB50, 0x0072B613);  // 0072B60E call 0x0011EB50
    Push(c, 0x7F82ACu);  // 0072B613 push 0x7F82AC
    c.ecx = c.esp + 0x14u;  // 0072B618 lea ecx, [esp+0x14]
    W8(c.esp + 0x64u, uint8_t(0x6u));  // 0072B61C mov byte ptr [esp+0x64], 0x06
    CallAt(c, 0x0011EB50, 0x0072B626);  // 0072B621 call 0x0011EB50
    c.ecx = R32(c.esp + 0x8u);  // 0072B626 mov ecx, [esp+0x08]
    Push(c, c.ecx);  // 0072B62A push ecx
    c.edx = c.esp + 0x44u;  // 0072B62B lea edx, [esp+0x44]
    Push(c, c.edx);  // 0072B62F push edx
    W8(c.esp + 0x68u, uint8_t(0x7u));  // 0072B630 mov byte ptr [esp+0x68], 0x07
    CallAt(c, R32(0x922AF8u), 0x0072B63B);  // 0072B635 call [0x00922AF8]
    c.ecx = R32(c.eax);  // 0072B63B mov ecx, [eax]
    W32(c.esp + 0x30u, c.ecx);  // 0072B63D mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x4u);  // 0072B641 mov edx, [eax+0x04]
    c.ecx = R32(c.esp + 0x10u);  // 0072B644 mov ecx, [esp+0x10]
    W32(c.esp + 0x34u, c.edx);  // 0072B648 mov [esp+0x34], edx
    c.eax = R32(c.eax + 0x8u);  // 0072B64C mov eax, [eax+0x08]
    Push(c, c.ecx);  // 0072B64F push ecx
    c.edx = c.esp + 0x58u;  // 0072B650 lea edx, [esp+0x58]
    Push(c, c.edx);  // 0072B654 push edx
    W32(c.esp + 0x40u, c.eax);  // 0072B655 mov [esp+0x40], eax
    CallAt(c, R32(0x922AF0u), 0x0072B65F);  // 0072B659 call [0x00922AF0]
    c.ecx = R32(c.eax);  // 0072B65F mov ecx, [eax]
    W32(c.esp + 0x44u, c.ecx);  // 0072B661 mov [esp+0x44], ecx
    c.edx = R32(c.eax + 0x4u);  // 0072B665 mov edx, [eax+0x04]
    c.ecx = R32(0x921FDCu);  // 0072B668 mov ecx, [0x00921FDC]
    W32(c.esp + 0x48u, c.edx);  // 0072B66E mov [esp+0x48], edx
    c.eax = R32(c.eax + 0x8u);  // 0072B672 mov eax, [eax+0x08]
    W32(c.esp + 0x4Cu, c.eax);  // 0072B675 mov [esp+0x4C], eax
    c.eax = R32(c.ecx + 0xA54u);  // 0072B679 mov eax, [ecx+0xA54]
    Push(c, c.eax);  // 0072B67F push eax
    c.edx = c.esp + 0x3Cu;  // 0072B680 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 0072B684 push edx
    c.eax = c.esp + 0x4Cu;  // 0072B685 lea eax, [esp+0x4C]
    Push(c, c.eax);  // 0072B689 push eax
    c.ecx = c.esp + 0x30u;  // 0072B68A lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0072B68E push ecx
    c.edx = c.esp + 0x2Cu;  // 0072B68F lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0072B693 push edx
    c.eax = c.esp + 0x34u;  // 0072B694 lea eax, [esp+0x34]
    Push(c, c.eax);  // 0072B698 push eax
    CallAt(c, R32(0x9222FCu), 0x0072B69F);  // 0072B699 call [0x009222FC]
    c.esp = c.esp + 0x28u;  // 0072B69F add esp, 0x28
    c.ecx = c.esp + 0x10u;  // 0072B6A2 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 0072B6A6 mov esi, eax
    W8(c.esp + 0x60u, uint8_t(0x6u));  // 0072B6A8 mov byte ptr [esp+0x60], 0x06
    CallAt(c, 0x0011D640, 0x0072B6B2);  // 0072B6AD call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 0072B6B2 lea ecx, [esp+0x0C]
    W8(c.esp + 0x60u, uint8_t(0x5u));  // 0072B6B6 mov byte ptr [esp+0x60], 0x05
    CallAt(c, 0x0011D640, 0x0072B6C0);  // 0072B6BB call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0072B6C0 lea ecx, [esp+0x14]
    W32(c.esp + 0x60u, c.ebp);  // 0072B6C4 mov [esp+0x60], ebp
    CallAt(c, 0x0011D640, 0x0072B6CD);  // 0072B6C8 call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 0072B6CD lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0072B6D1 push ecx
    Push(c, c.esi);  // 0072B6D2 push esi
    CallAt(c, R32(0x92287Cu), 0x0072B6D9);  // 0072B6D3 call [0x0092287C]
    Push(c, c.esi);  // 0072B6D9 push esi
    CallAt(c, R32(0x922880u), 0x0072B6E0);  // 0072B6DA call [0x00922880]
    c.esp = c.esp + 0x8u;  // 0072B6E0 add esp, 0x08
    c.eax = c.esp;  // 0072B6E3 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0072B6E5 mov [esp+0x24], esp
    Push(c, c.ecx);  // 0072B6E9 push ecx
    W32(c.eax, 0x0u);  // 0072B6EA mov dword ptr [eax], 0x00
    c.eax = c.esp;  // 0072B6F0 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0072B6F2 mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 0072B6F6 mov [eax], esi
    CallAt(c, 0x00155E50, 0x0072B6FD);  // 0072B6F8 call 0x00155E50
    Push(c, 0xCu);  // 0072B6FD push 0x0C
    CallAt(c, R32(0x922928u), 0x0072B705);  // 0072B6FF call [0x00922928]
    c.esp = c.esp + 0xCu;  // 0072B705 add esp, 0x0C
    if (c.eax != 0) {  // 0072B70A jz 0x0072B71E
        W32(c.eax, 0x7F5BA0u);  // 0072B70C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6DF850u);  // 0072B712 mov dword ptr [eax+0x04], 0x6DF850
        W32(c.eax + 0x8u, c.esi);  // 0072B719 mov [eax+0x08], esi
        goto loc_0072B720;  // 0072B71C jmp 0x0072B720
    }
    c.eax = 0u;  // 0072B71E xor eax, eax
loc_0072B720:
    Push(c, 0x0u);  // 0072B720 push 0x00
    Push(c, c.eax);  // 0072B722 push eax
    Push(c, c.esi);  // 0072B723 push esi
    Push(c, 0x0u);  // 0072B724 push 0x00
    Push(c, 0x0u);  // 0072B726 push 0x00
    Push(c, 0x0u);  // 0072B728 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0072B730);  // 0072B72A call [0x0092216C]
    Push(c, 0x10u);  // 0072B730 push 0x10
    CallAt(c, R32(0x922928u), 0x0072B738);  // 0072B732 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 0072B738 add esp, 0x1C
    if (c.eax != 0) {  // 0072B73D jz 0x0072B758
        W32(c.eax, 0x7F4A1Cu);  // 0072B73F mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x1522E0u);  // 0072B745 mov dword ptr [eax+0x04], 0x1522E0
        W32(c.eax + 0x8u, c.esi);  // 0072B74C mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x2u);  // 0072B74F mov dword ptr [eax+0x0C], 0x02
        goto loc_0072B75A;  // 0072B756 jmp 0x0072B75A
    }
    c.eax = 0u;  // 0072B758 xor eax, eax
loc_0072B75A:
    Push(c, 0x0u);  // 0072B75A push 0x00
    Push(c, c.eax);  // 0072B75C push eax
    Push(c, c.esi);  // 0072B75D push esi
    Push(c, 0x0u);  // 0072B75E push 0x00
    Push(c, 0x0u);  // 0072B760 push 0x00
    Push(c, 0x0u);  // 0072B762 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0072B76A);  // 0072B764 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0072B76A add esp, 0x18
    Push(c, 0x8141C0u);  // 0072B76D push 0x8141C0
    c.ecx = c.esp + 0x18u;  // 0072B772 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0072B77B);  // 0072B776 call 0x0011EB50
    Push(c, 0x0u);  // 0072B77B push 0x00
    Push(c, 0x0u);  // 0072B77D push 0x00
    Push(c, 0x0u);  // 0072B77F push 0x00
    c.edx = c.esp + 0x20u;  // 0072B781 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0072B785 push edx
    Push(c, c.esi);  // 0072B786 push esi
    W32(c.esp + 0x74u, 0x8u);  // 0072B787 mov dword ptr [esp+0x74], 0x08
    CallAt(c, R32(0x9221DCu), 0x0072B795);  // 0072B78F call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0072B795 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0072B798 lea ecx, [esp+0x14]
    W32(c.esp + 0x60u, c.ebp);  // 0072B79C mov [esp+0x60], ebp
    CallAt(c, 0x0011D640, 0x0072B7A5);  // 0072B7A0 call 0x0011D640
    c.eax = c.esp + 0x18u;  // 0072B7A5 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0072B7A9 push eax
    Push(c, c.esi);  // 0072B7AA push esi
    CallAt(c, R32(0x922888u), 0x0072B7B1);  // 0072B7AB call [0x00922888]
    c.esp = c.esp + 0x8u;  // 0072B7B1 add esp, 0x08
    c.eax = 0x1EAC1477u;  // 0072B7B4 mov eax, 0x1EAC1477
    Push(c, c.eax);  // 0072B7B9 push eax
    Push(c, c.ecx);  // 0072B7BA push ecx
    c.eax = c.esp;  // 0072B7BB mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0072B7BD mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 0072B7C1 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0072B7C8);  // 0072B7C3 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0072B7C8 add esp, 0x08
    Push(c, 0x81D338u);  // 0072B7CB push 0x81D338
    c.ecx = c.esp + 0x18u;  // 0072B7D0 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0072B7D9);  // 0072B7D4 call 0x0011EB50
    c.ecx = R32(0x921FDCu);  // 0072B7D9 mov ecx, [0x00921FDC]
    c.eax = R32(c.ecx + 0x9FCu);  // 0072B7DF mov eax, [ecx+0x9FC]
    Push(c, 0x0u);  // 0072B7E5 push 0x00
    Push(c, 0x0u);  // 0072B7E7 push 0x00
    c.edx = c.esp + 0x1Cu;  // 0072B7E9 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0072B7ED push edx
    Push(c, c.eax);  // 0072B7EE push eax
    W32(c.esp + 0x70u, 0x9u);  // 0072B7EF mov dword ptr [esp+0x70], 0x09
    CallAt(c, R32(0x92220Cu), 0x0072B7FD);  // 0072B7F7 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0072B7FD add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 0072B800 lea ecx, [esp+0x14]
    W32(c.esp + 0x60u, c.ebp);  // 0072B804 mov [esp+0x60], ebp
    CallAt(c, 0x0011D640, 0x0072B80D);  // 0072B808 call 0x0011D640
    c.xmm[0] = X86Xmm{};  // 0072B80D xorps xmm0, xmm0
    c.eax = c.esp + 0x14u;  // 0072B810 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0072B814 push eax
    c.ecx = c.esp + 0x14u;  // 0072B815 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0072B819 push ecx
    c.edx = c.esp + 0x14u;  // 0072B81A lea edx, [esp+0x14]
    Push(c, c.edx);  // 0072B81E push edx
    c.eax = c.esp + 0x28u;  // 0072B81F lea eax, [esp+0x28]
    Push(c, c.eax);  // 0072B823 push eax
    c.ecx = c.esp + 0x30u;  // 0072B824 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0072B828 push ecx
    Push(c, 0x922EBCu);  // 0072B829 push 0x922EBC
    Push(c, c.ecx);  // 0072B82E push ecx
    c.eax = c.esp;  // 0072B82F mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 0072B831 mov [esp+0x40], esp
    Push(c, 0x171920u);  // 0072B835 push 0x171920
    Push(c, 0x0u);  // 0072B83A push 0x00
    Push(c, 0x0u);  // 0072B83C push 0x00
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0072B83E movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x83EC24u));  // 0072B844 movss xmm0, dword ptr [0x0083EC24]
    Push(c, 0x0u);  // 0072B84C push 0x00
    W32(c.esp + 0x40u, 0x32u);  // 0072B84E mov dword ptr [esp+0x40], 0x32
    W32(c.esp + 0x3Cu, 0x78u);  // 0072B856 mov dword ptr [esp+0x3C], 0x78
    W32(c.esp + 0x38u, 0x80u);  // 0072B85E mov dword ptr [esp+0x38], 0x80
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0072B866 movss [esp+0x4C], xmm0
    W32(c.eax, c.esi);  // 0072B86C mov [eax], esi
    Push(c, 0x0u);  // 0072B86E push 0x00
    CallAt(c, 0x0045B8F0, 0x0072B875);  // 0072B870 call 0x0045B8F0
    Push(c, 0x3F800000u);  // 0072B875 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0072B87F);  // 0072B87A call 0x0011E4F0
    c.eax = R32(0x921FDCu);  // 0072B87F mov eax, [0x00921FDC]
    c.esp = c.esp + 0x34u;  // 0072B884 add esp, 0x34
    if (c.eax != 0) {  // 0072B889 jz 0x0072B890
        c.eax = c.eax + 0x4u;  // 0072B88B add eax, 0x04
        goto loc_0072B892;  // 0072B88E jmp 0x0072B892
    }
    c.eax = 0u;  // 0072B890 xor eax, eax
loc_0072B892:
    c.esi = R32(c.eax);  // 0072B892 mov esi, [eax]
    Push(c, 0xCu);  // 0072B894 push 0x0C
    CallAt(c, R32(0x922928u), 0x0072B89C);  // 0072B896 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0072B89C add esp, 0x04
    if (c.eax != 0) {  // 0072B8A1 jz 0x0072B8B5
        W32(c.eax, 0x7F5BA0u);  // 0072B8A3 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6F05E0u);  // 0072B8A9 mov dword ptr [eax+0x04], 0x6F05E0
        W32(c.eax + 0x8u, c.esi);  // 0072B8B0 mov [eax+0x08], esi
        goto loc_0072B8B7;  // 0072B8B3 jmp 0x0072B8B7
    }
    c.eax = 0u;  // 0072B8B5 xor eax, eax
loc_0072B8B7:
    Push(c, 0x0u);  // 0072B8B7 push 0x00
    Push(c, c.eax);  // 0072B8B9 push eax
    Push(c, c.esi);  // 0072B8BA push esi
    Push(c, 0x0u);  // 0072B8BB push 0x00
    Push(c, 0x0u);  // 0072B8BD push 0x00
    Push(c, 0x0u);  // 0072B8BF push 0x00
    CallAt(c, R32(0x92216Cu), 0x0072B8C7);  // 0072B8C1 call [0x0092216C]
    c.eax = R32(0x921FDCu);  // 0072B8C7 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 0072B8CC add esp, 0x18
    if (c.eax != 0) {  // 0072B8D1 jz 0x0072B8D8
        c.eax = c.eax + 0x4u;  // 0072B8D3 add eax, 0x04
        goto loc_0072B8DA;  // 0072B8D6 jmp 0x0072B8DA
    }
    c.eax = 0u;  // 0072B8D8 xor eax, eax
loc_0072B8DA:
    c.esi = R32(c.eax);  // 0072B8DA mov esi, [eax]
    Push(c, 0xCu);  // 0072B8DC push 0x0C
    CallAt(c, R32(0x922928u), 0x0072B8E4);  // 0072B8DE call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0072B8E4 add esp, 0x04
    if (c.eax != 0) {  // 0072B8E9 jz 0x0072B8FD
        W32(c.eax, 0x7F5BA0u);  // 0072B8EB mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6E3690u);  // 0072B8F1 mov dword ptr [eax+0x04], 0x6E3690
        W32(c.eax + 0x8u, c.esi);  // 0072B8F8 mov [eax+0x08], esi
        goto loc_0072B8FF;  // 0072B8FB jmp 0x0072B8FF
    }
    c.eax = 0u;  // 0072B8FD xor eax, eax
loc_0072B8FF:
    Push(c, 0x0u);  // 0072B8FF push 0x00
    Push(c, c.eax);  // 0072B901 push eax
    Push(c, c.esi);  // 0072B902 push esi
    Push(c, 0x0u);  // 0072B903 push 0x00
    Push(c, 0x0u);  // 0072B905 push 0x00
    Push(c, 0x0u);  // 0072B907 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0072B90F);  // 0072B909 call [0x0092216C]
    c.eax = R32(0x921FDCu);  // 0072B90F mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 0072B914 add esp, 0x18
    if (c.eax != 0) {  // 0072B919 jz 0x0072B920
        c.eax = c.eax + 0x4u;  // 0072B91B add eax, 0x04
        goto loc_0072B922;  // 0072B91E jmp 0x0072B922
    }
    c.eax = 0u;  // 0072B920 xor eax, eax
loc_0072B922:
    c.esi = R32(c.eax);  // 0072B922 mov esi, [eax]
    Push(c, 0xCu);  // 0072B924 push 0x0C
    CallAt(c, R32(0x922928u), 0x0072B92C);  // 0072B926 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0072B92C add esp, 0x04
    if (c.eax != 0) {  // 0072B931 jz 0x0072B945
        W32(c.eax, 0x7F5BA0u);  // 0072B933 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6F09A0u);  // 0072B939 mov dword ptr [eax+0x04], 0x6F09A0
        W32(c.eax + 0x8u, c.esi);  // 0072B940 mov [eax+0x08], esi
        goto loc_0072B947;  // 0072B943 jmp 0x0072B947
    }
    c.eax = 0u;  // 0072B945 xor eax, eax
loc_0072B947:
    Push(c, 0x0u);  // 0072B947 push 0x00
    Push(c, c.eax);  // 0072B949 push eax
    Push(c, c.esi);  // 0072B94A push esi
    Push(c, 0x0u);  // 0072B94B push 0x00
    Push(c, 0x0u);  // 0072B94D push 0x00
    Push(c, 0x0u);  // 0072B94F push 0x00
    CallAt(c, R32(0x92216Cu), 0x0072B957);  // 0072B951 call [0x0092216C]
    c.eax = R32(0x921FDCu);  // 0072B957 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 0072B95C add esp, 0x18
    if (c.eax != 0) {  // 0072B961 jz 0x0072B968
        c.ecx = c.eax + 0x4u;  // 0072B963 lea ecx, [eax+0x04]
        goto loc_0072B96A;  // 0072B966 jmp 0x0072B96A
    }
    c.ecx = 0u;  // 0072B968 xor ecx, ecx
loc_0072B96A:
    c.edx = R32(c.ecx);  // 0072B96A mov edx, [ecx]
    c.eax = 0x8D03CFDDu;  // 0072B96C mov eax, 0x8D03CFDD
    Push(c, c.eax);  // 0072B971 push eax
    Push(c, c.ecx);  // 0072B972 push ecx
    c.eax = c.esp;  // 0072B973 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0072B975 mov [esp+0x2C], esp
    W32(c.eax, c.edx);  // 0072B979 mov [eax], edx
    CallAt(c, 0x0011E570, 0x0072B980);  // 0072B97B call 0x0011E570
    c.eax = R32(0x921FDCu);  // 0072B980 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 0072B985 add esp, 0x08
    if (c.eax != 0) {  // 0072B98A jz 0x0072B991
        c.esi = c.eax + 0x4u;  // 0072B98C lea esi, [eax+0x04]
        goto loc_0072B993;  // 0072B98F jmp 0x0072B993
    }
    c.esi = 0u;  // 0072B991 xor esi, esi
loc_0072B993:
    c.eax = c.esp + 0x24u;  // 0072B993 lea eax, [esp+0x24]
    Push(c, 0x813774u);  // 0072B997 push 0x813774
    Push(c, c.eax);  // 0072B99C push eax
    CallAt(c, 0x0011D890, 0x0072B9A2);  // 0072B99D call 0x0011D890
    c.eax = R32(c.eax);  // 0072B9A2 mov eax, [eax]
    c.ecx = R32(c.esi);  // 0072B9A4 mov ecx, [esi]
    Push(c, c.eax);  // 0072B9A6 push eax
    Push(c, c.ecx);  // 0072B9A7 push ecx
    CallAt(c, R32(0x9221A4u), 0x0072B9AE);  // 0072B9A8 call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 0072B9AE add esp, 0x10
    Push(c, 0x81D32Cu);  // 0072B9B1 push 0x81D32C
    c.ecx = c.esp + 0x18u;  // 0072B9B6 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0072B9BF);  // 0072B9BA call 0x0011EB50
    c.eax = R32(c.esp + 0x14u);  // 0072B9BF mov eax, [esp+0x14]
    ua = c.eax;
    W32(c.esp + 0x60u, 0xAu);  // 0072B9C5 mov dword ptr [esp+0x60], 0x0A
    if (ua != 0) {  // 0072B9CD jz 0x0072B9D4
        c.eax = c.eax + 0x6u;  // 0072B9CF add eax, 0x06
        goto loc_0072B9D6;  // 0072B9D2 jmp 0x0072B9D6
    }
    c.eax = 0u;  // 0072B9D4 xor eax, eax
loc_0072B9D6:
    Push(c, c.eax);  // 0072B9D6 push eax
    CallAt(c, R32(0x922320u), 0x0072B9DD);  // 0072B9D7 call [0x00922320]
    c.esp = c.esp + 0x4u;  // 0072B9DD add esp, 0x04
    c.ecx = c.esp + 0x14u;  // 0072B9E0 lea ecx, [esp+0x14]
    W32(c.esp + 0x60u, c.ebp);  // 0072B9E4 mov [esp+0x60], ebp
    CallAt(c, 0x0011D640, 0x0072B9ED);  // 0072B9E8 call 0x0011D640
    Push(c, 0x81AC98u);  // 0072B9ED push 0x81AC98
    c.ecx = c.esp + 0x18u;  // 0072B9F2 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0072B9FB);  // 0072B9F6 call 0x0011EB50
    c.ecx = R32(0x921FDCu);  // 0072B9FB mov ecx, [0x00921FDC]
    c.eax = R32(c.ecx + 0xA78u);  // 0072BA01 mov eax, [ecx+0xA78]
    Push(c, 0x0u);  // 0072BA07 push 0x00
    Push(c, 0xF7458E42u);  // 0072BA09 push 0xF7458E42
    c.edx = c.esp + 0x1Cu;  // 0072BA0E lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0072BA12 push edx
    Push(c, c.eax);  // 0072BA13 push eax
    W32(c.esp + 0x70u, 0xBu);  // 0072BA14 mov dword ptr [esp+0x70], 0x0B
    CallAt(c, R32(0x92220Cu), 0x0072BA22);  // 0072BA1C call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0072BA22 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 0072BA25 lea ecx, [esp+0x14]
    W32(c.esp + 0x60u, c.ebp);  // 0072BA29 mov [esp+0x60], ebp
    CallAt(c, 0x0011D640, 0x0072BA32);  // 0072BA2D call 0x0011D640
    c.eax = R32(0x921FDCu);  // 0072BA32 mov eax, [0x00921FDC]
    if (c.eax != 0) {  // 0072BA39 jz 0x0072BA40
        c.eax = c.eax + 0x4u;  // 0072BA3B add eax, 0x04
        goto loc_0072BA42;  // 0072BA3E jmp 0x0072BA42
    }
    c.eax = 0u;  // 0072BA40 xor eax, eax
loc_0072BA42:
    c.esi = R32(c.eax);  // 0072BA42 mov esi, [eax]
    Push(c, 0xCu);  // 0072BA44 push 0x0C
    CallAt(c, R32(0x922928u), 0x0072BA4C);  // 0072BA46 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0072BA4C add esp, 0x04
    if (c.eax != 0) {  // 0072BA51 jz 0x0072BA65
        W32(c.eax, 0x7F5BA0u);  // 0072BA53 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x72A020u);  // 0072BA59 mov dword ptr [eax+0x04], 0x72A020
        W32(c.eax + 0x8u, c.esi);  // 0072BA60 mov [eax+0x08], esi
        goto loc_0072BA67;  // 0072BA63 jmp 0x0072BA67
    }
    c.eax = 0u;  // 0072BA65 xor eax, eax
loc_0072BA67:
    Push(c, 0x0u);  // 0072BA67 push 0x00
    Push(c, c.eax);  // 0072BA69 push eax
    Push(c, c.esi);  // 0072BA6A push esi
    Push(c, 0x0u);  // 0072BA6B push 0x00
    Push(c, 0x0u);  // 0072BA6D push 0x00
    Push(c, 0x0u);  // 0072BA6F push 0x00
    CallAt(c, R32(0x92216Cu), 0x0072BA77);  // 0072BA71 call [0x0092216C]
    c.ecx = R32(c.esp + 0x70u);  // 0072BA77 mov ecx, [esp+0x70]
    c.esp = c.esp + 0x18u;  // 0072BA7B add esp, 0x18
    c.esi = Pop(c);  // 0072BA7E pop esi
    W32(c.fs_base, c.ecx);  // 0072BA7F mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 0072BA86 pop ebp
    c.esp = c.esp + 0x5Cu;  // 0072BA87 add esp, 0x5C
    return Ret(c);  // 0072BA8A ret
}

// BroLvl_mons1_StartThread_vt0081a360_MONS1_Wait_p47_start (00736080): calls Scr_StartThread_vt0081a360_MONS1 ("p47_start", "mons1_event1_p47_flyby_high", "event1_p47_path1", "p47"), Scr_StartThread_vt0081a360_MONS1 ("p47_start", "event1_p47_path2", "p47"), Scr_StartThread_vt0081a360_MONS1 ("p47_start", "event1_p47_path3", "p47"), Scr_Wait, Scr_StartThread_vt0081a360_MONS1 ("p47_start", "mons1_event1_p47_flyby_low", "event1_p47_path4", "p47"), Scr_StartThread_vt0081a360_MONS1 ("p47_start", "mons1_event1_p47_flyby_low", "event1_p47_path5", "p47"), Scr_Wait, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrEnt_GetOrigin ("script_origin"), the script interface's GScr_Spawn, the script interface's GScr_PlaySound ("mons1_event1_p47_flyby_low"), Scr_Wait, the script interface's ScrEnt_GetOrigin ("script_origin"), the script interface's GScr_Spawn, the script interface's GScr_PlaySound ("mons1_event1_p47_flyby_low"), Scr_WaitTill, Scr_Wait, the script interface's GScr_Delete (2 times); sets to 1 the bytes +0x54, +0x50 of an object it holds (the level object for a notify); threads of BroLvl_mons1_SpawnVehicleByType; in an SEH frame, its script strings released
void BroLvl_mons1_StartThread_vt0081a360_MONS1_Wait_p47_start(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00736080 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00736086 push 0xFFFFFFFF
    Push(c, 0x364EFFu);  // 00736088 push 0x364EFF
    Push(c, c.eax);  // 0073608D push eax
    W32(c.fs_base, c.esp);  // 0073608E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x38u;  // 00736095 sub esp, 0x38
    Push(c, c.ebx);  // 00736098 push ebx
    c.ebx = R32(0x921FDCu);  // 00736099 mov ebx, [0x00921FDC]
    ua = c.ebx;
    Push(c, c.ebp);  // 007360A1 push ebp
    Push(c, c.esi);  // 007360A2 push esi
    Push(c, c.edi);  // 007360A3 push edi
    if (ua != 0) {  // 007360A4 jz 0x007360AB
        c.ebx = c.ebx + 0x4u;  // 007360A6 add ebx, 0x04
        goto loc_007360AD;  // 007360A9 jmp 0x007360AD
    }
    c.ebx = 0u;  // 007360AB xor ebx, ebx
loc_007360AD:
    Push(c, 0x81CA20u);  // 007360AD push 0x81CA20
    c.ecx = c.esp + 0x28u;  // 007360B2 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x007360BB);  // 007360B6 call 0x0011EB50
    c.esi = c.eax;  // 007360BB mov esi, eax
    Push(c, 0x81DBDCu);  // 007360BD push 0x81DBDC
    c.ecx = c.esp + 0x24u;  // 007360C2 lea ecx, [esp+0x24]
    W32(c.esp + 0x54u, 0x0u);  // 007360C6 mov dword ptr [esp+0x54], 0x00
    CallAt(c, 0x0011EB50, 0x007360D3);  // 007360CE call 0x0011EB50
    c.edi = c.eax;  // 007360D3 mov edi, eax
    Push(c, 0x81DBC8u);  // 007360D5 push 0x81DBC8
    c.ecx = c.esp + 0x20u;  // 007360DA lea ecx, [esp+0x20]
    W8(c.esp + 0x54u, uint8_t(0x1u));  // 007360DE mov byte ptr [esp+0x54], 0x01
    CallAt(c, 0x0011EB50, 0x007360E8);  // 007360E3 call 0x0011EB50
    c.ebp = c.eax;  // 007360E8 mov ebp, eax
    Push(c, 0x7F82B4u);  // 007360EA push 0x7F82B4
    c.ecx = c.esp + 0x1Cu;  // 007360EF lea ecx, [esp+0x1C]
    W8(c.esp + 0x54u, uint8_t(0x2u));  // 007360F3 mov byte ptr [esp+0x54], 0x02
    CallAt(c, 0x0011EB50, 0x007360FD);  // 007360F8 call 0x0011EB50
    c.ecx = R32(0x921FDCu);  // 007360FD mov ecx, [0x00921FDC]
    c.ecx = c.ecx + 0x9F0u;  // 00736103 add ecx, 0x9F0
    Push(c, c.ecx);  // 00736109 push ecx
    Push(c, c.esi);  // 0073610A push esi
    Push(c, 0x922EBCu);  // 0073610B push 0x922EBC
    Push(c, 0x922EBCu);  // 00736110 push 0x922EBC
    Push(c, c.edi);  // 00736115 push edi
    c.edx = c.esp + 0x24u;  // 00736116 lea edx, [esp+0x24]
    Push(c, c.edx);  // 0073611A push edx
    Push(c, 0x922EA4u);  // 0073611B push 0x922EA4
    Push(c, c.ebp);  // 00736120 push ebp
    Push(c, c.eax);  // 00736121 push eax
    Push(c, c.ecx);  // 00736122 push ecx
    c.ecx = R32(c.ebx);  // 00736123 mov ecx, [ebx]
    c.eax = c.esp;  // 00736125 mov eax, esp
    W32(c.esp + 0x50u, c.esp);  // 00736127 mov [esp+0x50], esp
    Push(c, 0x735920u);  // 0073612B push 0x735920
    Push(c, 0x0u);  // 00736130 push 0x00
    Push(c, 0x0u);  // 00736132 push 0x00
    Push(c, 0x0u);  // 00736134 push 0x00
    Push(c, 0x0u);  // 00736136 push 0x00
    W8(c.esp + 0x8Cu, uint8_t(0x3u));  // 00736138 mov byte ptr [esp+0x8C], 0x03
    W32(c.esp + 0x4Cu, 0x2710u);  // 00736140 mov dword ptr [esp+0x4C], 0x2710
    W32(c.eax, c.ecx);  // 00736148 mov [eax], ecx
    CallAt(c, 0x0073AA70, 0x0073614F);  // 0073614A call 0x0073AA70
    c.esp = c.esp + 0x3Cu;  // 0073614F add esp, 0x3C
    c.ecx = c.esp + 0x18u;  // 00736152 lea ecx, [esp+0x18]
    W8(c.esp + 0x50u, uint8_t(0x2u));  // 00736156 mov byte ptr [esp+0x50], 0x02
    CallAt(c, 0x0011D640, 0x00736160);  // 0073615B call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 00736160 lea ecx, [esp+0x1C]
    W8(c.esp + 0x50u, uint8_t(0x1u));  // 00736164 mov byte ptr [esp+0x50], 0x01
    CallAt(c, 0x0011D640, 0x0073616E);  // 00736169 call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 0073616E lea ecx, [esp+0x20]
    W8(c.esp + 0x50u, uint8_t(0x0u));  // 00736172 mov byte ptr [esp+0x50], 0x00
    CallAt(c, 0x0011D640, 0x0073617C);  // 00736177 call 0x0011D640
    c.edi = c.edi | 0xFFFFFFFFu;  // 0073617C or edi, 0xFFFFFFFF
    c.ecx = c.esp + 0x24u;  // 0073617F lea ecx, [esp+0x24]
    W32(c.esp + 0x50u, c.edi);  // 00736183 mov [esp+0x50], edi
    CallAt(c, 0x0011D640, 0x0073618C);  // 00736187 call 0x0011D640
    c.eax = R32(0x921FDCu);  // 0073618C mov eax, [0x00921FDC]
    if (c.eax != 0) {  // 00736193 jz 0x0073619A
        c.ebx = c.eax + 0x4u;  // 00736195 lea ebx, [eax+0x04]
        goto loc_0073619C;  // 00736198 jmp 0x0073619C
    }
    c.ebx = 0u;  // 0073619A xor ebx, ebx
loc_0073619C:
    Push(c, 0x81CA20u);  // 0073619C push 0x81CA20
    c.ecx = c.esp + 0x1Cu;  // 007361A1 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x007361AA);  // 007361A5 call 0x0011EB50
    c.esi = c.eax;  // 007361AA mov esi, eax
    Push(c, 0x81DBB4u);  // 007361AC push 0x81DBB4
    c.ecx = c.esp + 0x20u;  // 007361B1 lea ecx, [esp+0x20]
    W32(c.esp + 0x54u, 0x4u);  // 007361B5 mov dword ptr [esp+0x54], 0x04
    CallAt(c, 0x0011EB50, 0x007361C2);  // 007361BD call 0x0011EB50
    c.ebp = c.eax;  // 007361C2 mov ebp, eax
    Push(c, 0x7F82B4u);  // 007361C4 push 0x7F82B4
    c.ecx = c.esp + 0x24u;  // 007361C9 lea ecx, [esp+0x24]
    W8(c.esp + 0x54u, uint8_t(0x5u));  // 007361CD mov byte ptr [esp+0x54], 0x05
    CallAt(c, 0x0011EB50, 0x007361D7);  // 007361D2 call 0x0011EB50
    c.edx = R32(0x921FDCu);  // 007361D7 mov edx, [0x00921FDC]
    c.edx = c.edx + 0x9F0u;  // 007361DD add edx, 0x9F0
    Push(c, c.edx);  // 007361E3 push edx
    Push(c, c.esi);  // 007361E4 push esi
    Push(c, 0x922EBCu);  // 007361E5 push 0x922EBC
    c.edx = R32(c.ebx);  // 007361EA mov edx, [ebx]
    Push(c, 0x922EBCu);  // 007361EC push 0x922EBC
    Push(c, 0x922E90u);  // 007361F1 push 0x922E90
    c.ecx = c.esp + 0x38u;  // 007361F6 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 007361FA push ecx
    Push(c, 0x922EA4u);  // 007361FB push 0x922EA4
    Push(c, c.ebp);  // 00736200 push ebp
    Push(c, c.eax);  // 00736201 push eax
    Push(c, c.ecx);  // 00736202 push ecx
    c.eax = c.esp;  // 00736203 mov eax, esp
    W32(c.esp + 0x50u, c.esp);  // 00736205 mov [esp+0x50], esp
    Push(c, 0x735920u);  // 00736209 push 0x735920
    Push(c, 0x0u);  // 0073620E push 0x00
    Push(c, 0x0u);  // 00736210 push 0x00
    Push(c, 0x0u);  // 00736212 push 0x00
    Push(c, 0x0u);  // 00736214 push 0x00
    W8(c.esp + 0x8Cu, uint8_t(0x6u));  // 00736216 mov byte ptr [esp+0x8C], 0x06
    W32(c.esp + 0x60u, 0x2710u);  // 0073621E mov dword ptr [esp+0x60], 0x2710
    W32(c.eax, c.edx);  // 00736226 mov [eax], edx
    CallAt(c, 0x0073AA70, 0x0073622D);  // 00736228 call 0x0073AA70
    c.esp = c.esp + 0x3Cu;  // 0073622D add esp, 0x3C
    c.ecx = c.esp + 0x20u;  // 00736230 lea ecx, [esp+0x20]
    W8(c.esp + 0x50u, uint8_t(0x5u));  // 00736234 mov byte ptr [esp+0x50], 0x05
    CallAt(c, 0x0011D640, 0x0073623E);  // 00736239 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 0073623E lea ecx, [esp+0x1C]
    W8(c.esp + 0x50u, uint8_t(0x4u));  // 00736242 mov byte ptr [esp+0x50], 0x04
    CallAt(c, 0x0011D640, 0x0073624C);  // 00736247 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 0073624C lea ecx, [esp+0x18]
    W32(c.esp + 0x50u, c.edi);  // 00736250 mov [esp+0x50], edi
    CallAt(c, 0x0011D640, 0x00736259);  // 00736254 call 0x0011D640
    c.eax = R32(0x921FDCu);  // 00736259 mov eax, [0x00921FDC]
    if (c.eax != 0) {  // 00736260 jz 0x00736267
        c.ebx = c.eax + 0x4u;  // 00736262 lea ebx, [eax+0x04]
        goto loc_00736269;  // 00736265 jmp 0x00736269
    }
    c.ebx = 0u;  // 00736267 xor ebx, ebx
loc_00736269:
    Push(c, 0x81CA20u);  // 00736269 push 0x81CA20
    c.ecx = c.esp + 0x1Cu;  // 0073626E lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00736277);  // 00736272 call 0x0011EB50
    c.esi = c.eax;  // 00736277 mov esi, eax
    Push(c, 0x81DBA0u);  // 00736279 push 0x81DBA0
    c.ecx = c.esp + 0x20u;  // 0073627E lea ecx, [esp+0x20]
    W32(c.esp + 0x54u, 0x7u);  // 00736282 mov dword ptr [esp+0x54], 0x07
    CallAt(c, 0x0011EB50, 0x0073628F);  // 0073628A call 0x0011EB50
    c.ebp = c.eax;  // 0073628F mov ebp, eax
    Push(c, 0x7F82B4u);  // 00736291 push 0x7F82B4
    c.ecx = c.esp + 0x24u;  // 00736296 lea ecx, [esp+0x24]
    W8(c.esp + 0x54u, uint8_t(0x8u));  // 0073629A mov byte ptr [esp+0x54], 0x08
    CallAt(c, 0x0011EB50, 0x007362A4);  // 0073629F call 0x0011EB50
    c.ecx = R32(0x921FDCu);  // 007362A4 mov ecx, [0x00921FDC]
    c.ecx = c.ecx + 0x9F0u;  // 007362AA add ecx, 0x9F0
    Push(c, c.ecx);  // 007362B0 push ecx
    Push(c, c.esi);  // 007362B1 push esi
    Push(c, 0x922EBCu);  // 007362B2 push 0x922EBC
    Push(c, 0x922EBCu);  // 007362B7 push 0x922EBC
    Push(c, 0x922E90u);  // 007362BC push 0x922E90
    c.edx = c.esp + 0x38u;  // 007362C1 lea edx, [esp+0x38]
    Push(c, c.edx);  // 007362C5 push edx
    Push(c, 0x922EA4u);  // 007362C6 push 0x922EA4
    Push(c, c.ebp);  // 007362CB push ebp
    Push(c, c.eax);  // 007362CC push eax
    Push(c, c.ecx);  // 007362CD push ecx
    c.ecx = R32(c.ebx);  // 007362CE mov ecx, [ebx]
    c.eax = c.esp;  // 007362D0 mov eax, esp
    W32(c.esp + 0x50u, c.esp);  // 007362D2 mov [esp+0x50], esp
    Push(c, 0x735920u);  // 007362D6 push 0x735920
    Push(c, 0x0u);  // 007362DB push 0x00
    Push(c, 0x0u);  // 007362DD push 0x00
    Push(c, 0x0u);  // 007362DF push 0x00
    Push(c, 0x0u);  // 007362E1 push 0x00
    W8(c.esp + 0x8Cu, uint8_t(0x9u));  // 007362E3 mov byte ptr [esp+0x8C], 0x09
    W32(c.esp + 0x60u, 0x2710u);  // 007362EB mov dword ptr [esp+0x60], 0x2710
    W32(c.eax, c.ecx);  // 007362F3 mov [eax], ecx
    CallAt(c, 0x0073AA70, 0x007362FA);  // 007362F5 call 0x0073AA70
    c.esp = c.esp + 0x3Cu;  // 007362FA add esp, 0x3C
    c.ecx = c.esp + 0x20u;  // 007362FD lea ecx, [esp+0x20]
    W8(c.esp + 0x50u, uint8_t(0x8u));  // 00736301 mov byte ptr [esp+0x50], 0x08
    CallAt(c, 0x0011D640, 0x0073630B);  // 00736306 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 0073630B lea ecx, [esp+0x1C]
    W8(c.esp + 0x50u, uint8_t(0x7u));  // 0073630F mov byte ptr [esp+0x50], 0x07
    CallAt(c, 0x0011D640, 0x00736319);  // 00736314 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 00736319 lea ecx, [esp+0x18]
    W32(c.esp + 0x50u, c.edi);  // 0073631D mov [esp+0x50], edi
    CallAt(c, 0x0011D640, 0x00736326);  // 00736321 call 0x0011D640
    Push(c, 0x40900000u);  // 00736326 push 0x40900000
    CallAt(c, 0x0011E4F0, 0x00736330);  // 0073632B call 0x0011E4F0
    c.eax = R32(0x921FDCu);  // 00736330 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x4u;  // 00736335 add esp, 0x04
    if (c.eax != 0) {  // 0073633A jz 0x00736345
        c.eax = c.eax + 0x4u;  // 0073633C add eax, 0x04
        W32(c.esp + 0x10u, c.eax);  // 0073633F mov [esp+0x10], eax
        goto loc_0073634D;  // 00736343 jmp 0x0073634D
    }
    W32(c.esp + 0x10u, 0x0u);  // 00736345 mov dword ptr [esp+0x10], 0x00
loc_0073634D:
    Push(c, 0x81CA20u);  // 0073634D push 0x81CA20
    c.ecx = c.esp + 0x2Cu;  // 00736352 lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x0073635B);  // 00736356 call 0x0011EB50
    c.esi = c.eax;  // 0073635B mov esi, eax
    Push(c, 0x81DB84u);  // 0073635D push 0x81DB84
    c.ecx = c.esp + 0x1Cu;  // 00736362 lea ecx, [esp+0x1C]
    W32(c.esp + 0x54u, 0xAu);  // 00736366 mov dword ptr [esp+0x54], 0x0A
    CallAt(c, 0x0011EB50, 0x00736373);  // 0073636E call 0x0011EB50
    c.ebp = c.eax;  // 00736373 mov ebp, eax
    Push(c, 0x81DB70u);  // 00736375 push 0x81DB70
    c.ecx = c.esp + 0x20u;  // 0073637A lea ecx, [esp+0x20]
    W8(c.esp + 0x54u, uint8_t(0xBu));  // 0073637E mov byte ptr [esp+0x54], 0x0B
    CallAt(c, 0x0011EB50, 0x00736388);  // 00736383 call 0x0011EB50
    c.ebx = c.eax;  // 00736388 mov ebx, eax
    Push(c, 0x7F82B4u);  // 0073638A push 0x7F82B4
    c.ecx = c.esp + 0x24u;  // 0073638F lea ecx, [esp+0x24]
    W8(c.esp + 0x54u, uint8_t(0xCu));  // 00736393 mov byte ptr [esp+0x54], 0x0C
    CallAt(c, 0x0011EB50, 0x0073639D);  // 00736398 call 0x0011EB50
    c.edx = R32(0x921FDCu);  // 0073639D mov edx, [0x00921FDC]
    c.edx = c.edx + 0x9F0u;  // 007363A3 add edx, 0x9F0
    Push(c, c.edx);  // 007363A9 push edx
    Push(c, c.esi);  // 007363AA push esi
    Push(c, 0x922EBCu);  // 007363AB push 0x922EBC
    c.edx = R32(c.esp + 0x1Cu);  // 007363B0 mov edx, [esp+0x1C]
    Push(c, 0x922EBCu);  // 007363B4 push 0x922EBC
    Push(c, c.ebp);  // 007363B9 push ebp
    c.ecx = c.esp + 0x38u;  // 007363BA lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 007363BE push ecx
    Push(c, 0x922EA4u);  // 007363BF push 0x922EA4
    Push(c, c.ebx);  // 007363C4 push ebx
    Push(c, c.eax);  // 007363C5 push eax
    Push(c, c.ecx);  // 007363C6 push ecx
    c.ecx = R32(c.edx);  // 007363C7 mov ecx, [edx]
    c.eax = c.esp;  // 007363C9 mov eax, esp
    W32(c.esp + 0x54u, c.esp);  // 007363CB mov [esp+0x54], esp
    Push(c, 0x735920u);  // 007363CF push 0x735920
    Push(c, 0x0u);  // 007363D4 push 0x00
    Push(c, 0x0u);  // 007363D6 push 0x00
    Push(c, 0x0u);  // 007363D8 push 0x00
    Push(c, 0x0u);  // 007363DA push 0x00
    W8(c.esp + 0x8Cu, uint8_t(0xDu));  // 007363DC mov byte ptr [esp+0x8C], 0x0D
    W32(c.esp + 0x60u, 0x2710u);  // 007363E4 mov dword ptr [esp+0x60], 0x2710
    W32(c.eax, c.ecx);  // 007363EC mov [eax], ecx
    CallAt(c, 0x0073AA70, 0x007363F3);  // 007363EE call 0x0073AA70
    c.esp = c.esp + 0x3Cu;  // 007363F3 add esp, 0x3C
    c.ecx = c.esp + 0x20u;  // 007363F6 lea ecx, [esp+0x20]
    W8(c.esp + 0x50u, uint8_t(0xCu));  // 007363FA mov byte ptr [esp+0x50], 0x0C
    CallAt(c, 0x0011D640, 0x00736404);  // 007363FF call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 00736404 lea ecx, [esp+0x1C]
    W8(c.esp + 0x50u, uint8_t(0xBu));  // 00736408 mov byte ptr [esp+0x50], 0x0B
    CallAt(c, 0x0011D640, 0x00736412);  // 0073640D call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 00736412 lea ecx, [esp+0x18]
    W8(c.esp + 0x50u, uint8_t(0xAu));  // 00736416 mov byte ptr [esp+0x50], 0x0A
    CallAt(c, 0x0011D640, 0x00736420);  // 0073641B call 0x0011D640
    c.ecx = c.esp + 0x28u;  // 00736420 lea ecx, [esp+0x28]
    W32(c.esp + 0x50u, c.edi);  // 00736424 mov [esp+0x50], edi
    CallAt(c, 0x0011D640, 0x0073642D);  // 00736428 call 0x0011D640
    c.eax = R32(0x921FDCu);  // 0073642D mov eax, [0x00921FDC]
    if (c.eax != 0) {  // 00736434 jz 0x0073643F
        c.eax = c.eax + 0x4u;  // 00736436 add eax, 0x04
        W32(c.esp + 0x10u, c.eax);  // 00736439 mov [esp+0x10], eax
        goto loc_00736447;  // 0073643D jmp 0x00736447
    }
    W32(c.esp + 0x10u, 0x0u);  // 0073643F mov dword ptr [esp+0x10], 0x00
loc_00736447:
    Push(c, 0x81CA20u);  // 00736447 push 0x81CA20
    c.ecx = c.esp + 0x1Cu;  // 0073644C lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00736455);  // 00736450 call 0x0011EB50
    c.esi = c.eax;  // 00736455 mov esi, eax
    Push(c, 0x81DB84u);  // 00736457 push 0x81DB84
    c.ecx = c.esp + 0x20u;  // 0073645C lea ecx, [esp+0x20]
    W32(c.esp + 0x54u, 0xEu);  // 00736460 mov dword ptr [esp+0x54], 0x0E
    CallAt(c, 0x0011EB50, 0x0073646D);  // 00736468 call 0x0011EB50
    c.ebp = c.eax;  // 0073646D mov ebp, eax
    Push(c, 0x81DB5Cu);  // 0073646F push 0x81DB5C
    c.ecx = c.esp + 0x24u;  // 00736474 lea ecx, [esp+0x24]
    W8(c.esp + 0x54u, uint8_t(0xFu));  // 00736478 mov byte ptr [esp+0x54], 0x0F
    CallAt(c, 0x0011EB50, 0x00736482);  // 0073647D call 0x0011EB50
    c.ebx = c.eax;  // 00736482 mov ebx, eax
    Push(c, 0x7F82B4u);  // 00736484 push 0x7F82B4
    c.ecx = c.esp + 0x28u;  // 00736489 lea ecx, [esp+0x28]
    W8(c.esp + 0x54u, uint8_t(0x10u));  // 0073648D mov byte ptr [esp+0x54], 0x10
    CallAt(c, 0x0011EB50, 0x00736497);  // 00736492 call 0x0011EB50
    c.edx = R32(0x921FDCu);  // 00736497 mov edx, [0x00921FDC]
    c.edx = c.edx + 0x9F0u;  // 0073649D add edx, 0x9F0
    Push(c, c.edx);  // 007364A3 push edx
    Push(c, c.esi);  // 007364A4 push esi
    Push(c, 0x922EBCu);  // 007364A5 push 0x922EBC
    c.edx = R32(c.esp + 0x1Cu);  // 007364AA mov edx, [esp+0x1C]
    Push(c, 0x922EBCu);  // 007364AE push 0x922EBC
    Push(c, c.ebp);  // 007364B3 push ebp
    c.ecx = c.esp + 0x3Cu;  // 007364B4 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 007364B8 push ecx
    Push(c, 0x922EA4u);  // 007364B9 push 0x922EA4
    Push(c, c.ebx);  // 007364BE push ebx
    Push(c, c.eax);  // 007364BF push eax
    Push(c, c.ecx);  // 007364C0 push ecx
    c.ecx = R32(c.edx);  // 007364C1 mov ecx, [edx]
    c.eax = c.esp;  // 007364C3 mov eax, esp
    W32(c.esp + 0x54u, c.esp);  // 007364C5 mov [esp+0x54], esp
    Push(c, 0x735920u);  // 007364C9 push 0x735920
    Push(c, 0x0u);  // 007364CE push 0x00
    Push(c, 0x0u);  // 007364D0 push 0x00
    Push(c, 0x0u);  // 007364D2 push 0x00
    Push(c, 0x0u);  // 007364D4 push 0x00
    W8(c.esp + 0x8Cu, uint8_t(0x11u));  // 007364D6 mov byte ptr [esp+0x8C], 0x11
    W32(c.esp + 0x64u, 0x2710u);  // 007364DE mov dword ptr [esp+0x64], 0x2710
    W32(c.eax, c.ecx);  // 007364E6 mov [eax], ecx
    CallAt(c, 0x0073AA70, 0x007364ED);  // 007364E8 call 0x0073AA70
    c.esp = c.esp + 0x3Cu;  // 007364ED add esp, 0x3C
    c.ecx = c.esp + 0x24u;  // 007364F0 lea ecx, [esp+0x24]
    W8(c.esp + 0x50u, uint8_t(0x10u));  // 007364F4 mov byte ptr [esp+0x50], 0x10
    CallAt(c, 0x0011D640, 0x007364FE);  // 007364F9 call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 007364FE lea ecx, [esp+0x20]
    W8(c.esp + 0x50u, uint8_t(0xFu));  // 00736502 mov byte ptr [esp+0x50], 0x0F
    CallAt(c, 0x0011D640, 0x0073650C);  // 00736507 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 0073650C lea ecx, [esp+0x1C]
    W8(c.esp + 0x50u, uint8_t(0xEu));  // 00736510 mov byte ptr [esp+0x50], 0x0E
    CallAt(c, 0x0011D640, 0x0073651A);  // 00736515 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 0073651A lea ecx, [esp+0x18]
    W32(c.esp + 0x50u, c.edi);  // 0073651E mov [esp+0x50], edi
    CallAt(c, 0x0011D640, 0x00736527);  // 00736522 call 0x0011D640
    Push(c, 0x40600000u);  // 00736527 push 0x40600000
    CallAt(c, 0x0011E4F0, 0x00736531);  // 0073652C call 0x0011E4F0
    c.eax = R32(0x921FDCu);  // 00736531 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x4u;  // 00736536 add esp, 0x04
    if (c.eax != 0) {  // 0073653B jz 0x00736542
        c.eax = c.eax + 0x4u;  // 0073653D add eax, 0x04
        goto loc_00736544;  // 00736540 jmp 0x00736544
    }
    c.eax = 0u;  // 00736542 xor eax, eax
loc_00736544:
    c.esi = R32(c.eax);  // 00736544 mov esi, [eax]
    Push(c, 0xCu);  // 00736546 push 0x0C
    CallAt(c, R32(0x922928u), 0x0073654E);  // 00736548 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0073654E add esp, 0x04
    if (c.eax != 0) {  // 00736553 jz 0x00736567
        W32(c.eax, 0x7F5BA0u);  // 00736555 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6DA980u);  // 0073655B mov dword ptr [eax+0x04], 0x6DA980
        W32(c.eax + 0x8u, c.esi);  // 00736562 mov [eax+0x08], esi
        goto loc_00736569;  // 00736565 jmp 0x00736569
    }
    c.eax = 0u;  // 00736567 xor eax, eax
loc_00736569:
    Push(c, 0x0u);  // 00736569 push 0x00
    Push(c, c.eax);  // 0073656B push eax
    Push(c, c.esi);  // 0073656C push esi
    Push(c, 0x0u);  // 0073656D push 0x00
    Push(c, 0x0u);  // 0073656F push 0x00
    Push(c, 0x0u);  // 00736571 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00736579);  // 00736573 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00736579 add esp, 0x18
    Push(c, 0x83AB88u);  // 0073657C push 0x83AB88
    c.ecx = c.esp + 0x14u;  // 00736581 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0073658A);  // 00736585 call 0x0011EB50
    c.edx = R32(0x921FDCu);  // 0073658A mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0x7F8u);  // 00736590 mov eax, [edx+0x7F8]
    Push(c, c.eax);  // 00736596 push eax
    c.ecx = c.esp + 0x40u;  // 00736597 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 0073659B push ecx
    W32(c.esp + 0x58u, 0x12u);  // 0073659C mov dword ptr [esp+0x58], 0x12
    CallAt(c, R32(0x922B20u), 0x007365AA);  // 007365A4 call [0x00922B20]
    c.edx = R32(c.eax);  // 007365AA mov edx, [eax]
    W32(c.esp + 0x38u, c.edx);  // 007365AC mov [esp+0x38], edx
    c.ecx = R32(c.eax + 0x4u);  // 007365B0 mov ecx, [eax+0x04]
    W32(c.esp + 0x3Cu, c.ecx);  // 007365B3 mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x8u);  // 007365B7 mov edx, [eax+0x08]
    Push(c, 0x0u);  // 007365BA push 0x00
    c.eax = c.esp + 0x3Cu;  // 007365BC lea eax, [esp+0x3C]
    Push(c, c.eax);  // 007365C0 push eax
    c.ecx = c.esp + 0x20u;  // 007365C1 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 007365C5 push ecx
    W32(c.esp + 0x4Cu, c.edx);  // 007365C6 mov [esp+0x4C], edx
    CallAt(c, R32(0x9222F0u), 0x007365D0);  // 007365CA call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 007365D0 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 007365D3 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 007365D7 mov esi, eax
    W32(c.esp + 0x50u, c.edi);  // 007365D9 mov [esp+0x50], edi
    CallAt(c, 0x0011D640, 0x007365E2);  // 007365DD call 0x0011D640
    Push(c, 0x81DB84u);  // 007365E2 push 0x81DB84
    c.ecx = c.esp + 0x14u;  // 007365E7 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x007365F0);  // 007365EB call 0x0011EB50
    Push(c, 0x0u);  // 007365F0 push 0x00
    Push(c, 0x0u);  // 007365F2 push 0x00
    Push(c, 0x4DCDBD16u);  // 007365F4 push 0x4DCDBD16
    c.edx = c.esp + 0x1Cu;  // 007365F9 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 007365FD push edx
    Push(c, c.esi);  // 007365FE push esi
    W32(c.esp + 0x64u, 0x13u);  // 007365FF mov dword ptr [esp+0x64], 0x13
    CallAt(c, R32(0x9221DCu), 0x0073660D);  // 00736607 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0073660D add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00736610 lea ecx, [esp+0x10]
    W32(c.esp + 0x50u, c.edi);  // 00736614 mov [esp+0x50], edi
    CallAt(c, 0x0011D640, 0x0073661D);  // 00736618 call 0x0011D640
    Push(c, 0x3F000000u);  // 0073661D push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x00736627);  // 00736622 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00736627 add esp, 0x04
    Push(c, 0x83AB88u);  // 0073662A push 0x83AB88
    c.ecx = c.esp + 0x14u;  // 0073662F lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00736638);  // 00736633 call 0x0011EB50
    c.eax = R32(0x921FDCu);  // 00736638 mov eax, [0x00921FDC]
    c.ecx = R32(c.eax + 0x7F8u);  // 0073663D mov ecx, [eax+0x7F8]
    Push(c, c.ecx);  // 00736643 push ecx
    c.edx = c.esp + 0x40u;  // 00736644 lea edx, [esp+0x40]
    Push(c, c.edx);  // 00736648 push edx
    W32(c.esp + 0x58u, 0x14u);  // 00736649 mov dword ptr [esp+0x58], 0x14
    CallAt(c, R32(0x922B20u), 0x00736657);  // 00736651 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00736657 mov ecx, [eax]
    W32(c.esp + 0x38u, c.ecx);  // 00736659 mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x4u);  // 0073665D mov edx, [eax+0x04]
    W32(c.esp + 0x3Cu, c.edx);  // 00736660 mov [esp+0x3C], edx
    c.eax = R32(c.eax + 0x8u);  // 00736664 mov eax, [eax+0x08]
    Push(c, 0x0u);  // 00736667 push 0x00
    c.ecx = c.esp + 0x3Cu;  // 00736669 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 0073666D push ecx
    c.edx = c.esp + 0x20u;  // 0073666E lea edx, [esp+0x20]
    Push(c, c.edx);  // 00736672 push edx
    W32(c.esp + 0x4Cu, c.eax);  // 00736673 mov [esp+0x4C], eax
    CallAt(c, R32(0x9222F0u), 0x0073667D);  // 00736677 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 0073667D add esp, 0x14
    c.ebp = c.eax;  // 00736680 mov ebp, eax
    W32(c.esp + 0x50u, c.edi);  // 00736682 mov [esp+0x50], edi
    c.ecx = c.esp + 0x10u;  // 00736686 lea ecx, [esp+0x10]
    CallAt(c, 0x0011D640, 0x0073668F);  // 0073668A call 0x0011D640
    Push(c, 0x81DB84u);  // 0073668F push 0x81DB84
    c.ecx = c.esp + 0x18u;  // 00736694 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0073669D);  // 00736698 call 0x0011EB50
    Push(c, 0x0u);  // 0073669D push 0x00
    Push(c, 0x0u);  // 0073669F push 0x00
    Push(c, 0x4DCDBD16u);  // 007366A1 push 0x4DCDBD16
    c.eax = c.esp + 0x20u;  // 007366A6 lea eax, [esp+0x20]
    Push(c, c.eax);  // 007366AA push eax
    Push(c, c.ebp);  // 007366AB push ebp
    W32(c.esp + 0x64u, 0x15u);  // 007366AC mov dword ptr [esp+0x64], 0x15
    CallAt(c, R32(0x9221DCu), 0x007366BA);  // 007366B4 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 007366BA add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 007366BD lea ecx, [esp+0x14]
    W32(c.esp + 0x50u, c.edi);  // 007366C1 mov [esp+0x50], edi
    CallAt(c, 0x0011D640, 0x007366CA);  // 007366C5 call 0x0011D640
    c.eax = 0x4DCDBD16u;  // 007366CA mov eax, 0x4DCDBD16
    Push(c, c.eax);  // 007366CF push eax
    Push(c, c.ecx);  // 007366D0 push ecx
    c.eax = c.esp;  // 007366D1 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 007366D3 mov [esp+0x34], esp
    W32(c.eax, c.esi);  // 007366D7 mov [eax], esi
    CallAt(c, 0x0011E570, 0x007366DE);  // 007366D9 call 0x0011E570
    Push(c, 0x3F000000u);  // 007366DE push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x007366E8);  // 007366E3 call 0x0011E4F0
    Push(c, c.esi);  // 007366E8 push esi
    CallAt(c, R32(0x922540u), 0x007366EF);  // 007366E9 call [0x00922540]
    Push(c, c.ebp);  // 007366EF push ebp
    CallAt(c, R32(0x922540u), 0x007366F6);  // 007366F0 call [0x00922540]
    c.ecx = R32(c.esp + 0x5Cu);  // 007366F6 mov ecx, [esp+0x5C]
    c.esp = c.esp + 0x14u;  // 007366FA add esp, 0x14
    c.edi = Pop(c);  // 007366FD pop edi
    c.esi = Pop(c);  // 007366FE pop esi
    c.ebp = Pop(c);  // 007366FF pop ebp
    W32(c.fs_base, c.ecx);  // 00736700 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00736707 pop ebx
    c.esp = c.esp + 0x44u;  // 00736708 add esp, 0x44
    return Ret(c);  // 0073670B ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(006F09A0) { decomp::BroLvl_mons1_BridgeExplosions(ctx); }
DECOMP_FUNC(006F8580) { decomp::BroLvl_mons1_Event11BarnDoors(ctx); }
DECOMP_FUNC(006FCCF0) { decomp::BroLvl_mons1_Event5MortarWalk(ctx); }
DECOMP_FUNC(00726FC0) { decomp::BroLvl_mons1_Event9Field(ctx); }
DECOMP_FUNC(007279A0) { decomp::BroLvl_mons1_Event3AiTrig2(ctx); }
DECOMP_FUNC(0072B450) { decomp::BroLvl_mons1_Event6MillFinaleP47(ctx); }
DECOMP_FUNC(00736080) { decomp::BroLvl_mons1_StartThread_vt0081a360_MONS1_Wait_p47_start(ctx); }
