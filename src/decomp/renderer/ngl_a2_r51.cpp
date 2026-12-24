// renderer / ngl, agent 2 round 51: device reset, frame memory, palettes, texture swizzling and the quad batch material
// (functions dropped in earlier rounds because they drive the host's sound, device, files or memory; checked with every
// such call stood in). Drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line
// keeps the instruction it comes from): the same registers, pushes and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// nglCheckResult (000642C0): (a D3D result) 0: error word 0 (Xapi_SetLastError) and al 0; anything else: its text (D3DXGetErrorStringA, 0x3ABF60, 512 bytes on the stack, not used after), error word 0 and al 1
void nglCheckResult(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000642C0 mov eax, [esp+0x04]
    c.esp = c.esp - 0x200u;  // 000642C4 sub esp, 0x200
    if (c.eax == 0) {  // 000642CC jnz 0x000642DD
        Push(c, c.eax);  // 000642CE push eax
        CallAt(c, 0x001E7CAC, 0x000642D4);  // 000642CF call 0x001E7CAC
        SetLow8(c.eax, 0u);  // 000642D4 xor al, al
        c.esp = c.esp + 0x200u;  // 000642D6 add esp, 0x200
        return Ret(c);  // 000642DC ret
    }
    Push(c, 0x200u);  // 000642DD push 0x200
    c.ecx = c.esp + 0x4u;  // 000642E2 lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 000642E6 push ecx
    Push(c, c.eax);  // 000642E7 push eax
    CallAt(c, 0x003ABF60, 0x000642ED);  // 000642E8 call 0x003ABF60
    Push(c, 0x0u);  // 000642ED push 0x00
    CallAt(c, 0x001E7CAC, 0x000642F4);  // 000642EF call 0x001E7CAC
    SetLow8(c.eax, 0x1u);  // 000642F4 mov al, 0x01
    c.esp = c.esp + 0x200u;  // 000642F6 add esp, 0x200
    return Ret(c);  // 000642FC ret
}

// nglResetDevice (00064300): waits for the last picture to stay up (D3DDevice_PersistDisplay), resets the device with the present parameters 0x902750 (D3DDevice_Reset), then the back buffer's size (D3DSurface_GetDesc of the back buffer texture 0x902D84) goes to 0x902D60/64 and 0x902DD8/DC and the depth texture view is made again (nglInitDepthTextureView)
void nglResetDevice(X86Context& c) {
    CallAt(c, 0x003E6720, 0x00064305);  // 00064300 call 0x003E6720
    Push(c, 0x902750u);  // 00064305 push 0x902750
    CallAt(c, 0x003E51F0, 0x0006430F);  // 0006430A call 0x003E51F0
    c.ecx = R32(0x902D84u);  // 0006ECA0 mov ecx, [0x00902D84]
    c.edx = R32(c.ecx);  // 0006ECA6 mov edx, [ecx]
    c.esp = c.esp - 0x1Cu;  // 0006ECA8 sub esp, 0x1C
    c.eax = c.esp;  // 0006ECAB lea eax, [esp]
    Push(c, c.eax);  // 0006ECAE push eax
    Push(c, c.edx);  // 0006ECAF push edx
    CallAt(c, 0x003EBE30, 0x0006ECB5);  // 0006ECB0 call 0x003EBE30
    c.eax = R32(c.esp + 0x14u);  // 0006ECB5 mov eax, [esp+0x14]
    c.ecx = R32(c.esp + 0x18u);  // 0006ECB9 mov ecx, [esp+0x18]
    W32(0x902D60u, c.eax);  // 0006ECBD mov [0x00902D60], eax
    W32(0x902D64u, c.ecx);  // 0006ECC2 mov [0x00902D64], ecx
    W32(0x902DD8u, c.eax);  // 0006ECC8 mov [0x00902DD8], eax
    W32(0x902DDCu, c.ecx);  // 0006ECCD mov [0x00902DDC], ecx
    CallAt(c, 0x00072BA0, 0x0006ECD8);  // 0006ECD3 call 0x00072BA0
    c.esp = c.esp + 0x1Cu;  // 0006ECD8 add esp, 0x1C
    return Ret(c);  // 0006ECDB ret
}

// nglSetBackBufferFormat (00064470): (the format) kept in the present parameters (0x902758); with a device made (0x902874) the device is reset as nglResetDevice does
void nglSetBackBufferFormat(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00064470 mov eax, [esp+0x04]
    W32(0x902758u, c.eax);  // 00064474 mov [0x00902758], eax
    c.eax = R32(0x902874u);  // 00064479 mov eax, [0x00902874]
    if (c.eax != 0) {  // 00064480 jz 0x00064496
        CallAt(c, 0x003E6720, 0x00064487);  // 00064482 call 0x003E6720
        Push(c, 0x902750u);  // 00064487 push 0x902750
        CallAt(c, 0x003E51F0, 0x00064491);  // 0006448C call 0x003E51F0
        goto loc_0006ECA0;  // 00064491 jmp 0x0006ECA0
    }
    return Ret(c);  // 00064496 ret
loc_0006ECA0:
    c.ecx = R32(0x902D84u);  // 0006ECA0 mov ecx, [0x00902D84]
    c.edx = R32(c.ecx);  // 0006ECA6 mov edx, [ecx]
    c.esp = c.esp - 0x1Cu;  // 0006ECA8 sub esp, 0x1C
    c.eax = c.esp;  // 0006ECAB lea eax, [esp]
    Push(c, c.eax);  // 0006ECAE push eax
    Push(c, c.edx);  // 0006ECAF push edx
    CallAt(c, 0x003EBE30, 0x0006ECB5);  // 0006ECB0 call 0x003EBE30
    c.eax = R32(c.esp + 0x14u);  // 0006ECB5 mov eax, [esp+0x14]
    c.ecx = R32(c.esp + 0x18u);  // 0006ECB9 mov ecx, [esp+0x18]
    W32(0x902D60u, c.eax);  // 0006ECBD mov [0x00902D60], eax
    W32(0x902D64u, c.ecx);  // 0006ECC2 mov [0x00902D64], ecx
    W32(0x902DD8u, c.eax);  // 0006ECC8 mov [0x00902DD8], eax
    W32(0x902DDCu, c.ecx);  // 0006ECCD mov [0x00902DDC], ecx
    CallAt(c, 0x00072BA0, 0x0006ECD8);  // 0006ECD3 call 0x00072BA0
    c.esp = c.esp + 0x1Cu;  // 0006ECD8 add esp, 0x1C
    return Ret(c);  // 0006ECDB ret
}

// nglSetFrameMemorySize (000778B0): (which 0-4, size, reallocate byte) the size (plus its low two bits) kept for the scene arena (0), a second arena (1), the index buffers (2), the vertex buffers (3) or the last one (4), the bound streams and textures let go first and the old buffers cleared; then the main memory block (0x903C38: arena + 2 * (indices + second arena)) and the physical one (0x903C20: 2 * vertices + the last) are freed and allocated again when their total changed and reallocate is set, or made when there is none, and split up
void nglSetFrameMemorySize(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 000778B0 push ebx
    Push(c, c.ebp);  // 000778B1 push ebp
    c.ebp = R32(c.esp + 0x10u);  // 000778B2 mov ebp, [esp+0x10]
    c.eax = c.ebp;  // 000778B6 mov eax, ebp
    c.eax = c.eax & 0x3u;  // 000778B8 and eax, 0x03
    Push(c, c.esi);  // 000778BB push esi
    c.ebp = c.ebp + c.eax;  // 000778BC add ebp, eax
    c.eax = R32(0x902874u);  // 000778BE mov eax, [0x00902874]
    c.esi = 0u;  // 000778C3 xor esi, esi
    ua = c.eax; ub = c.esi;
    Push(c, c.edi);  // 000778C7 push edi
    if (ua != ub) {  // 000778C8 jz 0x000778EE
        Push(c, c.esi);  // 000778CA push esi
        Push(c, c.esi);  // 000778CB push esi
        Push(c, c.esi);  // 000778CC push esi
        W32(0x903C88u, c.esi);  // 000778CD mov [0x00903C88], esi
        W32(0x903C8Cu, c.esi);  // 000778D3 mov [0x00903C8C], esi
        W32(0x903C90u, c.esi);  // 000778D9 mov [0x00903C90], esi
        CallAt(c, 0x003E75E0, 0x000778E4);  // 000778DF call 0x003E75E0
        CallAt(c, 0x0006A6C0, 0x000778E9);  // 000778E4 call 0x0006A6C0
        CallAt(c, 0x003E6200, 0x000778EE);  // 000778E9 call 0x003E6200
    }
    c.eax = R32(c.esp + 0x14u);  // 000778EE mov eax, [esp+0x14]
    if (c.eax > 0x4u) goto loc_0007795E;  // 000778F5 jnbe 0x0007795E
    switch (R32(c.eax * 4 + 0x77AC0u)) {  // 000778F7 jmp [eax*4+0x77AC0]
    case 0x778FEu: goto loc_000778FE;
    case 0x77906u: goto loc_00077906;
    case 0x7793Cu: goto loc_0007793C;
    case 0x77916u: goto loc_00077916;
    case 0x7790Eu: goto loc_0007790E;
    default: return Jump(c, R32(c.eax * 4 + 0x77AC0u));
    }
loc_000778FE:
    W32(0x9025ACu, c.ebp);  // 000778FE mov [0x009025AC], ebp
    goto loc_0007795E;  // 00077904 jmp 0x0007795E
loc_00077906:
    W32(0x903C44u, c.ebp);  // 00077906 mov [0x00903C44], ebp
    goto loc_0007795E;  // 0007790C jmp 0x0007795E
loc_0007790E:
    W32(0x903C2Cu, c.ebp);  // 0007790E mov [0x00903C2C], ebp
    goto loc_0007795E;  // 00077914 jmp 0x0007795E
loc_00077916:
    if (R32(0x903C1Cu) != c.esi) {  // 0007791C jz 0x00077934
        Push(c, c.esi);  // 0007791E push esi
        c.ecx = 0x902938u;  // 0007791F mov ecx, 0x902938
        CallAt(c, 0x000669A0, 0x00077929);  // 00077924 call 0x000669A0
        Push(c, c.esi);  // 00077929 push esi
        c.ecx = 0x902944u;  // 0007792A mov ecx, 0x902944
        CallAt(c, 0x000669A0, 0x00077934);  // 0007792F call 0x000669A0
    }
    W32(0x903C1Cu, c.ebp);  // 00077934 mov [0x00903C1C], ebp
    goto loc_0007795E;  // 0007793A jmp 0x0007795E
loc_0007793C:
    if (R32(0x903C14u) != c.esi) {  // 00077942 jz 0x00077958
        c.ecx = 0x902950u;  // 00077944 mov ecx, 0x902950
        CallAt(c, 0x0007A3F0, 0x0007794E);  // 00077949 call 0x0007A3F0
        c.ecx = 0x902954u;  // 0007794E mov ecx, 0x902954
        CallAt(c, 0x0007A3F0, 0x00077958);  // 00077953 call 0x0007A3F0
    }
    W32(0x903C14u, c.ebp);  // 00077958 mov [0x00903C14], ebp
loc_0007795E:
    c.ecx = R32(0x903C14u);  // 0007795E mov ecx, [0x00903C14]
    c.edx = R32(0x903C44u);  // 00077964 mov edx, [0x00903C44]
    c.eax = R32(0x9025ACu);  // 0007796A mov eax, [0x009025AC]
    SetLow8(c.ebx, uint32_t(R8(c.esp + 0x1Cu)));  // 0007796F mov bl, byte ptr [esp+0x1C]
    c.ecx = c.ecx + c.edx;  // 00077973 add ecx, edx
    c.eax = c.eax + c.ecx * 2;  // 00077975 lea eax, [eax+ecx*2]
    c.ecx = R32(0x903C38u);  // 00077978 mov ecx, [0x00903C38]
    ua = c.ecx; ub = c.esi;
    W32(0x903C40u, c.eax);  // 00077980 mov [0x00903C40], eax
    if (ua != ub) {  // 00077985 jz 0x000779AF
        if (c.eax == R32(0x903C3Cu)) goto loc_00077A20;  // 0007798D jz 0x00077A20
        if ((c.ebx & 0xFF) == 0) goto loc_00077A20;  // 00077995 jz 0x00077A20
        Push(c, c.ecx);  // 0007799B push ecx
        CallAt(c, 0x000939B0, 0x000779A1);  // 0007799C call 0x000939B0
        c.eax = R32(0x903C40u);  // 000779A1 mov eax, [0x00903C40]
        c.esp = c.esp + 0x4u;  // 000779A6 add esp, 0x04
        W32(0x903C38u, c.esi);  // 000779A9 mov [0x00903C38], esi
    }
    if (c.eax == c.esi) goto loc_00077A20;  // 000779B1 jz 0x00077A20
    if (c.ebp == c.esi) goto loc_00077A20;  // 000779B5 jz 0x00077A20
    Push(c, c.esi);  // 000779B7 push esi
    Push(c, 0x4u);  // 000779B8 push 0x04
    Push(c, c.eax);  // 000779BA push eax
    W32(0x903C3Cu, c.eax);  // 000779BB mov [0x00903C3C], eax
    CallAt(c, 0x00093950, 0x000779C5);  // 000779C0 call 0x00093950
    c.esi = R32(0x9025ACu);  // 000779C5 mov esi, [0x009025AC]
    c.ecx = R32(0x903C44u);  // 000779CB mov ecx, [0x00903C44]
    c.edi = R32(0x903C14u);  // 000779D1 mov edi, [0x00903C14]
    W32(0x903C38u, c.eax);  // 000779D7 mov [0x00903C38], eax
    W32(0x9025A4u, c.eax);  // 000779DC mov [0x009025A4], eax
    c.eax = c.eax + c.esi;  // 000779E1 add eax, esi
    c.esp = c.esp + 0xCu;  // 000779E3 add esp, 0x0C
    W32(0x903C48u, c.eax);  // 000779E6 mov [0x00903C48], eax
    c.eax = c.eax + c.ecx;  // 000779EB add eax, ecx
    c.esi = c.ecx + c.eax * 1;  // 000779ED lea esi, [ecx+eax*1]
    Push(c, c.edi);  // 000779F0 push edi
    Push(c, c.esi);  // 000779F1 push esi
    c.ecx = 0x902950u;  // 000779F2 mov ecx, 0x902950
    W32(0x903C4Cu, c.eax);  // 000779F7 mov [0x00903C4C], eax
    CallAt(c, 0x0007A3C0, 0x00077A01);  // 000779FC call 0x0007A3C0
    Push(c, c.edi);  // 00077A01 push edi
    c.edi = c.edi + c.esi;  // 00077A02 add edi, esi
    Push(c, c.edi);  // 00077A04 push edi
    c.ecx = 0x902954u;  // 00077A05 mov ecx, 0x902954
    CallAt(c, 0x0007A3C0, 0x00077A0F);  // 00077A0A call 0x0007A3C0
    c.eax = R32(0x903C48u);  // 00077A0F mov eax, [0x00903C48]
    W32(0x903C54u, c.eax);  // 00077A14 mov [0x00903C54], eax
    W32(0x903C50u, c.eax);  // 00077A19 mov [0x00903C50], eax
    c.esi = 0u;  // 00077A1E xor esi, esi
loc_00077A20:
    c.ecx = R32(0x903C2Cu);  // 00077A20 mov ecx, [0x00903C2C]
    c.edx = R32(0x903C1Cu);  // 00077A26 mov edx, [0x00903C1C]
    c.eax = c.ecx + c.edx * 2;  // 00077A2C lea eax, [ecx+edx*2]
    c.ecx = R32(0x903C20u);  // 00077A2F mov ecx, [0x00903C20]
    ua = c.ecx; ub = c.esi;
    W32(0x903C28u, c.eax);  // 00077A37 mov [0x00903C28], eax
    if (ua != ub) {  // 00077A3C jz 0x00077A5E
        if (c.eax == R32(0x903C24u)) goto loc_00077AB9;  // 00077A44 jz 0x00077AB9
        if ((c.ebx & 0xFF) == 0) goto loc_00077AB9;  // 00077A48 jz 0x00077AB9
        Push(c, c.ecx);  // 00077A4A push ecx
        CallAt(c, 0x000939B0, 0x00077A50);  // 00077A4B call 0x000939B0
        c.eax = R32(0x903C28u);  // 00077A50 mov eax, [0x00903C28]
        c.esp = c.esp + 0x4u;  // 00077A55 add esp, 0x04
        W32(0x903C20u, c.esi);  // 00077A58 mov [0x00903C20], esi
    }
    if (c.eax == c.esi) goto loc_00077AB9;  // 00077A60 jz 0x00077AB9
    if (c.ebp == c.esi) goto loc_00077AB9;  // 00077A64 jz 0x00077AB9
    Push(c, 0x30000u);  // 00077A66 push 0x30000
    Push(c, 0x80u);  // 00077A6B push 0x80
    Push(c, c.eax);  // 00077A70 push eax
    W32(0x903C24u, c.eax);  // 00077A71 mov [0x00903C24], eax
    CallAt(c, 0x00093950, 0x00077A7B);  // 00077A76 call 0x00093950
    c.ecx = R32(0x903C1Cu);  // 00077A7B mov ecx, [0x00903C1C]
    c.esp = c.esp + 0xCu;  // 00077A81 add esp, 0x0C
    Push(c, 0x0u);  // 00077A84 push 0x00
    Push(c, c.ecx);  // 00077A86 push ecx
    c.edi = c.eax + c.ecx * 2;  // 00077A87 lea edi, [eax+ecx*2]
    c.esi = c.ecx;  // 00077A8A mov esi, ecx
    Push(c, c.eax);  // 00077A8C push eax
    c.ecx = 0x902938u;  // 00077A8D mov ecx, 0x902938
    W32(0x903C20u, c.eax);  // 00077A92 mov [0x00903C20], eax
    W32(0x903C18u, c.eax);  // 00077A97 mov [0x00903C18], eax
    c.ebp = c.eax;  // 00077A9C mov ebp, eax
    CallAt(c, 0x000668D0, 0x00077AA3);  // 00077A9E call 0x000668D0
    Push(c, 0x0u);  // 00077AA3 push 0x00
    Push(c, c.esi);  // 00077AA5 push esi
    c.ebp = c.ebp + c.esi;  // 00077AA6 add ebp, esi
    Push(c, c.ebp);  // 00077AA8 push ebp
    c.ecx = 0x902944u;  // 00077AA9 mov ecx, 0x902944
    CallAt(c, 0x000668D0, 0x00077AB3);  // 00077AAE call 0x000668D0
    W32(0x903C30u, c.edi);  // 00077AB3 mov [0x00903C30], edi
loc_00077AB9:
    c.edi = Pop(c);  // 00077AB9 pop edi
    c.esi = Pop(c);  // 00077ABA pop esi
    c.ebp = Pop(c);  // 00077ABB pop ebp
    c.ebx = Pop(c);  // 00077ABC pop ebx
    return Ret(c);  // 00077ABD ret
}

// nglCreatePalette (0007AF70): (unused, colour count, data) a 16-byte palette record: the D3D size for 32, 64, 128 or 256 colours, the colours given or allocated in physical memory (+8 says given), a D3D palette header made (XGSetPaletteHeader), registered (D3DResource_Register) and its common word set to 0x30001
void nglCreatePalette(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0007AF70 push esi
    Push(c, c.edi);  // 0007AF71 push edi
    Push(c, 0x0u);  // 0007AF72 push 0x00
    Push(c, 0x4u);  // 0007AF74 push 0x04
    Push(c, 0x10u);  // 0007AF76 push 0x10
    CallAt(c, 0x00093950, 0x0007AF7D);  // 0007AF78 call 0x00093950
    c.esi = c.eax;  // 0007AF7D mov esi, eax
    c.eax = 0u;  // 0007AF7F xor eax, eax
    c.ecx = c.esi;  // 0007AF81 mov ecx, esi
    W32(c.ecx, c.eax);  // 0007AF83 mov [ecx], eax
    W32(c.ecx + 0x4u, c.eax);  // 0007AF85 mov [ecx+0x04], eax
    W32(c.ecx + 0x8u, c.eax);  // 0007AF88 mov [ecx+0x08], eax
    W32(c.ecx + 0xCu, c.eax);  // 0007AF8B mov [ecx+0x0C], eax
    c.ecx = R32(c.esp + 0x1Cu);  // 0007AF8E mov ecx, [esp+0x1C]
    c.eax = c.ecx - 0x20u;  // 0007AF92 lea eax, [ecx-0x20]
    c.esp = c.esp + 0xCu;  // 0007AF95 add esp, 0x0C
    c.edi = 0u;  // 0007AF98 xor edi, edi
    ua = c.eax; ub = 0xE0u;
    W32(c.esi + 0x4u, c.ecx);  // 0007AF9F mov [esi+0x04], ecx
    if (ua > ub) goto loc_0007AFC9;  // 0007AFA2 jnbe 0x0007AFC9
    c.edx = uint32_t(R8(c.eax + 0x7B040u));  // 0007AFA4 movzx edx, byte ptr [eax+0x7B040]
    switch (R32(c.edx * 4 + 0x7B02Cu)) {  // 0007AFAB jmp [edx*4+0x7B02C]
    case 0x7AFC4u: goto loc_0007AFC4;
    case 0x7AFBDu: goto loc_0007AFBD;
    case 0x7AFB6u: goto loc_0007AFB6;
    case 0x7AFB2u: goto loc_0007AFB2;
    case 0x7AFC9u: goto loc_0007AFC9;
    default: return Jump(c, R32(c.edx * 4 + 0x7B02Cu));
    }
loc_0007AFB2:
    c.edi = 0u;  // 0007AFB2 xor edi, edi
    goto loc_0007AFC9;  // 0007AFB4 jmp 0x0007AFC9
loc_0007AFB6:
    c.edi = 0x1u;  // 0007AFB6 mov edi, 0x01
    goto loc_0007AFC9;  // 0007AFBB jmp 0x0007AFC9
loc_0007AFBD:
    c.edi = 0x2u;  // 0007AFBD mov edi, 0x02
    goto loc_0007AFC9;  // 0007AFC2 jmp 0x0007AFC9
loc_0007AFC4:
    c.edi = 0x3u;  // 0007AFC4 mov edi, 0x03
loc_0007AFC9:
    c.eax = R32(c.esp + 0x14u);  // 0007AFC9 mov eax, [esp+0x14]
    if (c.eax != 0) {  // 0007AFCF jz 0x0007AFD7
        W8(c.esi + 0x8u, uint8_t(0x1u));  // 0007AFD1 mov byte ptr [esi+0x08], 0x01
        goto loc_0007AFF2;  // 0007AFD5 jmp 0x0007AFF2
    }
    Push(c, 0x30000u);  // 0007AFD7 push 0x30000
    c.eax = c.ecx * 4;  // 0007AFDC lea eax, [ecx*4]
    Push(c, 0x40u);  // 0007AFE3 push 0x40
    Push(c, c.eax);  // 0007AFE5 push eax
    CallAt(c, 0x00093950, 0x0007AFEB);  // 0007AFE6 call 0x00093950
    c.esp = c.esp + 0xCu;  // 0007AFEB add esp, 0x0C
    W8(c.esi + 0x8u, uint8_t(0x0u));  // 0007AFEE mov byte ptr [esi+0x08], 0x00
loc_0007AFF2:
    Push(c, 0x0u);  // 0007AFF2 push 0x00
    Push(c, 0x4u);  // 0007AFF4 push 0x04
    Push(c, 0xCu);  // 0007AFF6 push 0x0C
    W32(c.esi, c.eax);  // 0007AFF8 mov [esi], eax
    CallAt(c, 0x00093950, 0x0007AFFF);  // 0007AFFA call 0x00093950
    c.esp = c.esp + 0xCu;  // 0007AFFF add esp, 0x0C
    Push(c, 0x0u);  // 0007B002 push 0x00
    c.ecx = c.eax;  // 0007B004 mov ecx, eax
    Push(c, c.ecx);  // 0007B006 push ecx
    Push(c, c.edi);  // 0007B007 push edi
    W32(c.esi + 0xCu, c.eax);  // 0007B008 mov [esi+0x0C], eax
    CallAt(c, 0x003F99FE, 0x0007B010);  // 0007B00B call 0x003F99FE
    c.edx = R32(c.esi);  // 0007B010 mov edx, [esi]
    c.eax = R32(c.esi + 0xCu);  // 0007B012 mov eax, [esi+0x0C]
    Push(c, c.edx);  // 0007B015 push edx
    Push(c, c.eax);  // 0007B016 push eax
    CallAt(c, 0x003E7FD0, 0x0007B01C);  // 0007B017 call 0x003E7FD0
    c.ecx = R32(c.esi + 0xCu);  // 0007B01C mov ecx, [esi+0x0C]
    c.edi = Pop(c);  // 0007B01F pop edi
    c.eax = c.esi;  // 0007B020 mov eax, esi
    W32(c.ecx, 0x30001u);  // 0007B022 mov dword ptr [ecx], 0x30001
    c.esi = Pop(c);  // 0007B028 pop esi
    return Ret(c);  // 0007B029 ret
}

// nglSwizzleTextureLevels (0007B2A0): (the DDS header record, pointer to the texel pointer, ..) for each mip level of an uncompressed texture (formats 0xC, 0xE and 0xF are left): the level's surface (D3DTexture_GetSurfaceLevel2 or D3DCubeTexture_GetCubeMapSurface2) and its size, the texels swizzled (XGSwizzleRect) into a 16-aligned temporary, copied back over the source, and the pointer moved on
void nglSwizzleTextureLevels(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.edx = R32(c.esp + 0x4u);  // 0007B2A0 mov edx, [esp+0x04]
    c.eax = R32(c.edx + 0x8u);  // 0007B2A4 mov eax, [edx+0x08]
    c.esp = c.esp - 0x2Cu;  // 0007B2A7 sub esp, 0x2C
    if (c.eax == 0xCu) goto loc_0007B3C5;  // 0007B2AD jz 0x0007B3C5
    if (c.eax == 0xEu) goto loc_0007B3C5;  // 0007B2B6 jz 0x0007B3C5
    if (c.eax == 0xFu) goto loc_0007B3C5;  // 0007B2BF jz 0x0007B3C5
    c.eax = R32(c.edx + 0x4u);  // 0007B2C5 mov eax, [edx+0x04]
    c.ecx = 0u;  // 0007B2C8 xor ecx, ecx
    c.eax = c.eax & 0x10000000u;  // 0007B2CA and eax, 0x10000000
    ua = c.eax;
    Push(c, c.esi);  // 0007B2CF push esi
    c.esi = R32(c.edx + 0x30u);  // 0007B2D0 mov esi, [edx+0x30]
    W32(c.esp + 0xCu, c.ecx);  // 0007B2D3 mov [esp+0x0C], ecx
    W32(c.esp + 0x8u, c.ecx);  // 0007B2D7 mov [esp+0x08], ecx
    W32(c.esp + 0x10u, c.eax);  // 0007B2DB mov [esp+0x10], eax
    if (ua != 0) {  // 0007B2DF jz 0x0007B2E7
        W32(c.esp + 0x8u, c.esi);  // 0007B2E1 mov [esp+0x08], esi
        goto loc_0007B2EB;  // 0007B2E5 jmp 0x0007B2EB
    }
    W32(c.esp + 0xCu, c.esi);  // 0007B2E7 mov [esp+0x0C], esi
loc_0007B2EB:
    ua = R32(c.edx + 0x18u); ub = c.ecx;
    W32(c.esp + 0x4u, c.ecx);  // 0007B2EE mov [esp+0x04], ecx
    if (ua <= ub) goto loc_0007B3C4;  // 0007B2F2 jbe 0x0007B3C4
    Push(c, c.ebx);  // 0007B2F8 push ebx
    c.ebx = R32(c.esp + 0x3Cu);  // 0007B2F9 mov ebx, [esp+0x3C]
    Push(c, c.ebp);  // 0007B2FD push ebp
    Push(c, c.edi);  // 0007B2FE push edi
    goto loc_0007B310;  // 0007B2FF jmp 0x0007B310
loc_0007B301:
    c.eax = R32(c.esp + 0x1Cu);  // 0007B301 mov eax, [esp+0x1C]
    c.ecx = R32(c.esp + 0x10u);  // 0007B305 mov ecx, [esp+0x10]
loc_0007B310:
    ua = c.eax;
    Push(c, c.ecx);  // 0007B312 push ecx
    if (ua != 0) {  // 0007B313 jz 0x0007B323
        c.eax = R32(c.esp + 0x18u);  // 0007B315 mov eax, [esp+0x18]
        Push(c, 0x0u);  // 0007B319 push 0x00
        Push(c, c.eax);  // 0007B31B push eax
        CallAt(c, 0x003EBD70, 0x0007B321);  // 0007B31C call 0x003EBD70
        goto loc_0007B32D;  // 0007B321 jmp 0x0007B32D
    }
    c.ecx = R32(c.esp + 0x1Cu);  // 0007B323 mov ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0007B327 push ecx
    CallAt(c, 0x003EBCF0, 0x0007B32D);  // 0007B328 call 0x003EBCF0
loc_0007B32D:
    c.edx = c.esp + 0x20u;  // 0007B32D lea edx, [esp+0x20]
    c.esi = c.eax;  // 0007B331 mov esi, eax
    Push(c, c.edx);  // 0007B333 push edx
    Push(c, c.esi);  // 0007B334 push esi
    CallAt(c, 0x003EBE30, 0x0007B33A);  // 0007B335 call 0x003EBE30
    c.eax = R32(c.esp + 0x20u);  // 0007B33A mov eax, [esp+0x20]
    Push(c, c.eax);  // 0007B33E push eax
    CallAt(c, 0x003FA187, 0x0007B344);  // 0007B33F call 0x003FA187
    Push(c, c.esi);  // 0007B344 push esi
    c.edi = c.eax;  // 0007B345 mov edi, eax
    CallAt(c, 0x003E7EF0, 0x0007B34C);  // 0007B347 call 0x003E7EF0
    c.ecx = R32(c.esp + 0x2Cu);  // 0007B34C mov ecx, [esp+0x2C]
    Push(c, 0x0u);  // 0007B350 push 0x00
    c.ecx = c.ecx + 0x10u;  // 0007B352 add ecx, 0x10
    Push(c, 0x4u);  // 0007B355 push 0x04
    Push(c, c.ecx);  // 0007B357 push ecx
    CallAt(c, 0x00093950, 0x0007B35D);  // 0007B358 call 0x00093950
    c.edx = R32(c.esp + 0x44u);  // 0007B35D mov edx, [esp+0x44]
    c.ecx = R32(c.ebx);  // 0007B361 mov ecx, [ebx]
    c.esp = c.esp + 0xCu;  // 0007B363 add esp, 0x0C
    Push(c, c.edi);  // 0007B366 push edi
    Push(c, 0x0u);  // 0007B367 push 0x00
    Push(c, c.edx);  // 0007B369 push edx
    c.ebp = c.eax;  // 0007B36A mov ebp, eax
    c.eax = R32(c.esp + 0x40u);  // 0007B36C mov eax, [esp+0x40]
    Push(c, c.eax);  // 0007B370 push eax
    c.esi = c.ebp + 0xFu;  // 0007B371 lea esi, [ebp+0x0F]
    c.esi = c.esi & 0xFFFFFFF0u;  // 0007B374 and esi, 0xFFFFFFF0
    Push(c, c.esi);  // 0007B377 push esi
    Push(c, 0x0u);  // 0007B378 push 0x00
    Push(c, 0x0u);  // 0007B37A push 0x00
    Push(c, c.ecx);  // 0007B37C push ecx
    CallAt(c, 0x003FA203, 0x0007B382);  // 0007B37D call 0x003FA203
    c.ecx = R32(c.esp + 0x2Cu);  // 0007B382 mov ecx, [esp+0x2C]
    c.edi = R32(c.ebx);  // 0007B386 mov edi, [ebx]
    c.edx = c.ecx;  // 0007B388 mov edx, ecx
    c.ecx = c.ecx >> 2u;  // 0007B38A shr ecx, 0x02
    x86_rep_movs(c, kernel::g_base, 4);  // 0007B38D rep movsd
    c.ecx = c.edx;  // 0007B38F mov ecx, edx
    c.ecx = c.ecx & 0x3u;  // 0007B391 and ecx, 0x03
    Push(c, c.ebp);  // 0007B394 push ebp
    x86_rep_movs(c, kernel::g_base, 1);  // 0007B395 rep movsb
    CallAt(c, 0x000939B0, 0x0007B39C);  // 0007B397 call 0x000939B0
    c.eax = R32(c.esp + 0x30u);  // 0007B39C mov eax, [esp+0x30]
    c.edi = R32(c.ebx);  // 0007B3A0 mov edi, [ebx]
    c.ecx = R32(c.esp + 0x44u);  // 0007B3A2 mov ecx, [esp+0x44]
    c.edi = c.edi + c.eax;  // 0007B3A6 add edi, eax
    c.eax = R32(c.esp + 0x14u);  // 0007B3A8 mov eax, [esp+0x14]
    c.esp = c.esp + 0x4u;  // 0007B3AC add esp, 0x04
    W32(c.ebx, c.edi);  // 0007B3AF mov [ebx], edi
    c.edx = R32(c.ecx + 0x18u);  // 0007B3B1 mov edx, [ecx+0x18]
    c.eax = c.eax + 1u;  // 0007B3B4 inc eax
    ua = c.eax; ub = c.edx;
    W32(c.esp + 0x10u, c.eax);  // 0007B3B7 mov [esp+0x10], eax
    if (ua < ub) goto loc_0007B301;  // 0007B3BB jb 0x0007B301
    c.edi = Pop(c);  // 0007B3C1 pop edi
    c.ebp = Pop(c);  // 0007B3C2 pop ebp
    c.ebx = Pop(c);  // 0007B3C3 pop ebx
loc_0007B3C4:
    c.esi = Pop(c);  // 0007B3C4 pop esi
loc_0007B3C5:
    c.esp = c.esp + 0x2Cu;  // 0007B3C5 add esp, 0x2C
    return Ret(c);  // 0007B3C8 ret
}

// nglQuadBatch_SetMaterial (0009D5B0): (texture, blend mode 0-3, a byte for the D3D state word 0x3F8498, alpha reference) the texture bound to stage 0 (nglSetTexture), then through the render state cache at 0x902F58: alpha blending and the alpha test (greater than the reference) on, or both off with 0x909F50 set, cull mode 0, and the blend equation and factors of the mode
void nglQuadBatch_SetMaterial(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x4u);  // 0009D5B0 mov eax, [esp+0x04]
    Push(c, c.ebx);  // 0009D5B4 push ebx
    Push(c, c.esi);  // 0009D5B5 push esi
    Push(c, 0x3u);  // 0009D5B6 push 0x03
    Push(c, 0x2u);  // 0009D5B8 push 0x02
    Push(c, c.eax);  // 0009D5BA push eax
    c.ebx = 0u;  // 0009D5BB xor ebx, ebx
    Push(c, c.ebx);  // 0009D5BD push ebx
    CallAt(c, 0x0006A760, 0x0009D5C3);  // 0009D5BE call 0x0006A760
    c.ecx = R32(0x3F8320u);  // 0009D5C3 mov ecx, [0x003F8320]
    c.eax = R32(0x909F50u);  // 0009D5C9 mov eax, [0x00909F50]
    c.ecx = c.ecx | 0x1u;  // 0009D5CE or ecx, 0x01
    c.esp = c.esp + 0x10u;  // 0009D5D1 add esp, 0x10
    ua = c.eax; ub = c.ebx;
    SetLow8(c.eax, uint32_t(R8(0x902F64u)));  // 0009D5D6 mov al, byte ptr [0x00902F64]
    W32(0x3F5C68u, 0x3u);  // 0009D5DB mov dword ptr [0x003F5C68], 0x03
    W32(0x3F8320u, c.ecx);  // 0009D5E5 mov [0x003F8320], ecx
    W32(0x3F5C6Cu, 0x3u);  // 0009D5EB mov dword ptr [0x003F5C6C], 0x03
    if (ua != ub) {  // 0009D5F5 jz 0x0009D62D
        if ((c.eax & 0xFF) != (c.ebx & 0xFF)) {  // 0009D5F9 jz 0x0009D60D
            c.edx = 0u;  // 0009D5FB xor edx, edx
            c.ecx = 0x40304u;  // 0009D5FD mov ecx, 0x40304
            CallAt(c, 0x003E89F0, 0x0009D607);  // 0009D602 call 0x003E89F0
            W8(0x902F64u, uint8_t((c.ebx & 0xFF)));  // 0009D607 mov byte ptr [0x00902F64], bl
        }
        if (uint32_t(R8(0x902F58u)) == (c.ebx & 0xFF)) goto loc_0009D6A4;  // 0009D613 jz 0x0009D6A4
        c.edx = 0u;  // 0009D619 xor edx, edx
        c.ecx = 0x40300u;  // 0009D61B mov ecx, 0x40300
        CallAt(c, 0x003E89F0, 0x0009D625);  // 0009D620 call 0x003E89F0
        W8(0x902F58u, uint8_t((c.ebx & 0xFF)));  // 0009D625 mov byte ptr [0x00902F58], bl
        goto loc_0009D6A4;  // 0009D62B jmp 0x0009D6A4
    }
    if ((c.eax & 0xFF) != 0x1u) {  // 0009D62F jz 0x0009D647
        c.edx = 0x1u;  // 0009D631 mov edx, 0x01
        c.ecx = 0x40304u;  // 0009D636 mov ecx, 0x40304
        CallAt(c, 0x003E89F0, 0x0009D640);  // 0009D63B call 0x003E89F0
        W8(0x902F64u, uint8_t(0x1u));  // 0009D640 mov byte ptr [0x00902F64], 0x01
    }
    if (uint32_t(R8(0x902F58u)) != 0x1u) {  // 0009D64E jz 0x0009D666
        c.edx = 0x1u;  // 0009D650 mov edx, 0x01
        c.ecx = 0x40300u;  // 0009D655 mov ecx, 0x40300
        CallAt(c, 0x003E89F0, 0x0009D65F);  // 0009D65A call 0x003E89F0
        W8(0x902F58u, uint8_t(0x1u));  // 0009D65F mov byte ptr [0x00902F58], 0x01
    }
    c.eax = R32(0x902F5Cu);  // 0009D666 mov eax, [0x00902F5C]
    c.esi = 0x204u;  // 0009D66B mov esi, 0x204
    if (c.eax != c.esi) {  // 0009D672 jz 0x0009D686
        c.edx = c.esi;  // 0009D674 mov edx, esi
        c.ecx = 0x4033Cu;  // 0009D676 mov ecx, 0x4033C
        CallAt(c, 0x003E89F0, 0x0009D680);  // 0009D67B call 0x003E89F0
        W32(0x902F5Cu, c.esi);  // 0009D680 mov [0x00902F5C], esi
    }
    c.esi = R32(c.esp + 0x18u);  // 0009D686 mov esi, [esp+0x18]
    if (R32(0x902F60u) == c.esi) goto loc_0009D6A4;  // 0009D690 jz 0x0009D6A4
    c.edx = c.esi;  // 0009D692 mov edx, esi
    c.ecx = 0x40340u;  // 0009D694 mov ecx, 0x40340
    CallAt(c, 0x003E89F0, 0x0009D69E);  // 0009D699 call 0x003E89F0
    W32(0x902F60u, c.esi);  // 0009D69E mov [0x00902F60], esi
loc_0009D6A4:
    if (R32(0x902FACu) != c.ebx) {  // 0009D6AA jz 0x0009D6B8
        Push(c, c.ebx);  // 0009D6AC push ebx
        CallAt(c, 0x003E80F0, 0x0009D6B2);  // 0009D6AD call 0x003E80F0
        W32(0x902FACu, c.ebx);  // 0009D6B2 mov [0x00902FAC], ebx
    }
    SetLow8(c.ecx, uint32_t(R8(0x902F93u)));  // 0009D6B8 mov cl, byte ptr [0x00902F93]
    c.eax = c.eax | 0xFFFFFFFFu;  // 0009D6BE or eax, 0xFFFFFFFF
    W32(0x902FF4u, c.eax);  // 0009D6C1 mov [0x00902FF4], eax
    W32(0x902FF8u, c.eax);  // 0009D6C6 mov [0x00902FF8], eax
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x14u)));  // 0009D6CB mov al, byte ptr [esp+0x14]
    ua = (c.ecx & 0xFF); ub = (c.eax & 0xFF);
    W32(0x902FF0u, 0x9u);  // 0009D6D1 mov dword ptr [0x00902FF0], 0x09
    if (ua != ub) {  // 0009D6DB jz 0x0009D6F5
        W32(0x3F8320u, R32(0x3F8320u) | 0x2000u);  // 0009D6DD or dword ptr [0x003F8320], 0x2000
        c.ecx = (c.eax & 0xFF);  // 0009D6E7 movzx ecx, al
        W32(0x3F8498u, c.ecx);  // 0009D6EA mov [0x003F8498], ecx
        W8(0x902F93u, uint8_t((c.eax & 0xFF)));  // 0009D6F0 mov byte ptr [0x00902F93], al
    }
    c.eax = R32(c.esp + 0x10u);  // 0009D6F5 mov eax, [esp+0x10]
    if (c.eax > 0x3u) goto loc_0009D821;  // 0009D6FC jnbe 0x0009D821
    switch (R32(c.eax * 4 + 0x9D824u)) {  // 0009D702 jmp [eax*4+0x9D824]
    case 0x9D709u: goto loc_0009D709;
    case 0x9D770u: goto loc_0009D770;
    case 0x9D7D5u: goto loc_0009D7D5;
    default: return Jump(c, R32(c.eax * 4 + 0x9D824u));
    }
loc_0009D709:
    c.eax = R32(0x902F78u);  // 0009D709 mov eax, [0x00902F78]
    c.esi = 0x8006u;  // 0009D70E mov esi, 0x8006
    if (c.eax != c.esi) {  // 0009D715 jz 0x0009D729
        c.edx = c.esi;  // 0009D717 mov edx, esi
        c.ecx = 0x40350u;  // 0009D719 mov ecx, 0x40350
        CallAt(c, 0x003E89F0, 0x0009D723);  // 0009D71E call 0x003E89F0
        W32(0x902F78u, c.esi);  // 0009D723 mov [0x00902F78], esi
    }
    c.eax = R32(0x902F68u);  // 0009D729 mov eax, [0x00902F68]
    c.esi = 0x302u;  // 0009D72E mov esi, 0x302
    if (c.eax != c.esi) {  // 0009D735 jz 0x0009D749
        c.edx = c.esi;  // 0009D737 mov edx, esi
        c.ecx = 0x40344u;  // 0009D739 mov ecx, 0x40344
        CallAt(c, 0x003E89F0, 0x0009D743);  // 0009D73E call 0x003E89F0
        W32(0x902F68u, c.esi);  // 0009D743 mov [0x00902F68], esi
    }
    c.eax = R32(0x902F6Cu);  // 0009D749 mov eax, [0x00902F6C]
    c.esi = 0x303u;  // 0009D74E mov esi, 0x303
    if (c.eax == c.esi) goto loc_0009D821;  // 0009D755 jz 0x0009D821
    c.edx = c.esi;  // 0009D75B mov edx, esi
    c.ecx = 0x40348u;  // 0009D75D mov ecx, 0x40348
    CallAt(c, 0x003E89F0, 0x0009D767);  // 0009D762 call 0x003E89F0
    W32(0x902F6Cu, c.esi);  // 0009D767 mov [0x00902F6C], esi
    c.esi = Pop(c);  // 0009D76D pop esi
    c.ebx = Pop(c);  // 0009D76E pop ebx
    return Ret(c);  // 0009D76F ret
loc_0009D770:
    c.eax = R32(0x902F78u);  // 0009D770 mov eax, [0x00902F78]
    c.esi = 0x8006u;  // 0009D775 mov esi, 0x8006
    if (c.eax != c.esi) {  // 0009D77C jz 0x0009D790
        c.edx = c.esi;  // 0009D77E mov edx, esi
        c.ecx = 0x40350u;  // 0009D780 mov ecx, 0x40350
        CallAt(c, 0x003E89F0, 0x0009D78A);  // 0009D785 call 0x003E89F0
        W32(0x902F78u, c.esi);  // 0009D78A mov [0x00902F78], esi
    }
    c.eax = R32(0x902F68u);  // 0009D790 mov eax, [0x00902F68]
    c.esi = 0x302u;  // 0009D795 mov esi, 0x302
    if (c.eax != c.esi) {  // 0009D79C jz 0x0009D7B0
        c.edx = c.esi;  // 0009D79E mov edx, esi
        c.ecx = 0x40344u;  // 0009D7A0 mov ecx, 0x40344
        CallAt(c, 0x003E89F0, 0x0009D7AA);  // 0009D7A5 call 0x003E89F0
        W32(0x902F68u, c.esi);  // 0009D7AA mov [0x00902F68], esi
    }
    if (R32(0x902F6Cu) == 0x1u) goto loc_0009D821;  // 0009D7B7 jz 0x0009D821
    c.edx = 0x1u;  // 0009D7B9 mov edx, 0x01
    c.ecx = 0x40348u;  // 0009D7BE mov ecx, 0x40348
    CallAt(c, 0x003E89F0, 0x0009D7C8);  // 0009D7C3 call 0x003E89F0
    c.esi = Pop(c);  // 0009D7C8 pop esi
    W32(0x902F6Cu, 0x1u);  // 0009D7C9 mov dword ptr [0x00902F6C], 0x01
    c.ebx = Pop(c);  // 0009D7D3 pop ebx
    return Ret(c);  // 0009D7D4 ret
loc_0009D7D5:
    c.eax = R32(0x902F78u);  // 0009D7D5 mov eax, [0x00902F78]
    c.esi = 0x800Bu;  // 0009D7DA mov esi, 0x800B
    if (c.eax != c.esi) {  // 0009D7E1 jz 0x0009D7F5
        c.edx = c.esi;  // 0009D7E3 mov edx, esi
        c.ecx = 0x40350u;  // 0009D7E5 mov ecx, 0x40350
        CallAt(c, 0x003E89F0, 0x0009D7EF);  // 0009D7EA call 0x003E89F0
        W32(0x902F78u, c.esi);  // 0009D7EF mov [0x00902F78], esi
    }
    c.eax = R32(0x902F68u);  // 0009D7F5 mov eax, [0x00902F68]
    c.esi = 0x302u;  // 0009D7FA mov esi, 0x302
    if (c.eax != c.esi) {  // 0009D801 jz 0x0009D815
        c.edx = c.esi;  // 0009D803 mov edx, esi
        c.ecx = 0x40344u;  // 0009D805 mov ecx, 0x40344
        CallAt(c, 0x003E89F0, 0x0009D80F);  // 0009D80A call 0x003E89F0
        W32(0x902F68u, c.esi);  // 0009D80F mov [0x00902F68], esi
    }
    Push(c, 0x1u);  // 0009D815 push 0x01
    c.ecx = 0x902F08u;  // 0009D817 mov ecx, 0x902F08
    CallAt(c, 0x00049000, 0x0009D821);  // 0009D81C call 0x00049000
loc_0009D821:
    c.esi = Pop(c);  // 0009D821 pop esi
    c.ebx = Pop(c);  // 0009D822 pop ebx
    return Ret(c);  // 0009D823 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(000642C0) { decomp::nglCheckResult(ctx); }
DECOMP_FUNC(00064300) { decomp::nglResetDevice(ctx); }
DECOMP_FUNC(00064470) { decomp::nglSetBackBufferFormat(ctx); }
DECOMP_FUNC(000778B0) { decomp::nglSetFrameMemorySize(ctx); }
DECOMP_FUNC(0007AF70) { decomp::nglCreatePalette(ctx); }
DECOMP_FUNC(0007B2A0) { decomp::nglSwizzleTextureLevels(ctx); }
DECOMP_FUNC(0009D5B0) { decomp::nglQuadBatch_SetMaterial(ctx); }
