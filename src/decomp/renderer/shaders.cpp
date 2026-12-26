// renderer / shaders: decompiled functions of this engine module, gathered from the batches they were done in
// (each part below keeps its batch's notes). Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine
// (GPL-2.0-or-later, used here under GPL-3.0); the code is rebuilt from the game's own code.
#include "decomp/regs.h"
#include "decomp/decomp.h"
#include <cmath>
#include <initializer_list>

// ---- from eng_small.cpp ----
// Small engine functions: the renderer's (ngl) materials, textures, fonts, vertex buffers and render lists, the
// animation library's (NAL) small methods, memory pools, and other helpers of the engine below the game.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction (each line has the instruction it comes from): every register the game's code
// sets is set the same way, pushes land where the game's do, calls are made with the game's return addresses, and the
// branches are the game's (ifs and loops where it jumps).
namespace decomp {
namespace {
using namespace regs;

// cdSimpleInstance_InitList: an instance list: two words kept, a block of 0xc000 bytes allocated (0x93950) (ret 8)
void cdSimpleInstance_InitList(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00046320 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00046324 push esi
    c.esi = c.ecx;  // 00046325 mov esi, ecx
    c.ecx = R32(c.esp + 0xCu);  // 00046327 mov ecx, [esp+0x0C]
    Push(c, 0x0u);  // 0004632B push 0x00
    Push(c, 0x10u);  // 0004632D push 0x10
    Push(c, 0xC000u);  // 0004632F push 0xC000
    W32(c.esi, c.eax);  // 00046334 mov [esi], eax
    W32(c.esi + 0x4u, c.ecx);  // 00046336 mov [esi+0x04], ecx
    W32(c.esi + 0x8u, 0x0u);  // 00046339 mov dword ptr [esi+0x08], 0x00
    CallAt(c, 0x00093950, 0x00046345);  // 00046340 call 0x00093950
    c.esp = c.esp + 0xCu;  // 00046345 add esp, 0x0C
    W32(c.esi + 0x10u, c.eax);  // 00046348 mov [esi+0x10], eax
    W32(c.esi + 0xCu, 0x0u);  // 0004634B mov dword ptr [esi+0x0C], 0x00
    c.esi = Pop(c);  // 00046352 pop esi
    return Ret(c, 0x8);  // 00046353 ret 0x08
}

// cdSimpleInstance_FreeList: the instance list's block (+0x10) freed
void cdSimpleInstance_FreeList(X86Context& c) {
    c.eax = R32(c.ecx + 0x10u);  // 00046360 mov eax, [ecx+0x10]
    Push(c, c.eax);  // 00046363 push eax
    CallAt(c, 0x000939B0, 0x00046369);  // 00046364 call 0x000939B0
    c.ecx = Pop(c);  // 00046369 pop ecx
    return Ret(c);  // 0004636A ret
}

// ShaderPCUV_Init: the PCUV shader object made (vtable 0x7b4160), put on the shader list (0x909904) and kept at 0x901ecc
void ShaderPCUV_Init(X86Context& c) {
    Push(c, 0xCu);  // 000472A0 push 0x0C
    CallAt(c, 0x00042C10, 0x000472A7);  // 000472A2 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 000472A7 add esp, 0x04
    // test eax, eax
    if (c.eax != 0) {  // 000472AC jz 0x000472CE
        W32(c.eax, 0x7B3EC0u);  // 000472AE mov dword ptr [eax], 0x7B3EC0
        c.ecx = R32(0x909904u);  // 000472B4 mov ecx, [0x00909904]
        W32(c.eax + 0x4u, c.ecx);  // 000472BA mov [eax+0x04], ecx
        W32(0x909904u, c.eax);  // 000472BD mov [0x00909904], eax
        W32(c.eax, 0x7B4160u);  // 000472C2 mov dword ptr [eax], 0x7B4160
        W32(0x901ECCu, c.eax);  // 000472C8 mov [0x00901ECC], eax
        return Ret(c);  // 000472CD ret
    }
    W32(0x901ECCu, 0x0u);  // 000472CE mov dword ptr [0x00901ECC], 0x00
    return Ret(c);  // 000472D8 ret
}

// cdGlass_Register: the glass shader's name registered, its settings and textures loaded and its constant set
void cdGlass_Register(X86Context& c) {
    c.eax = R32(0x9028ECu);  // 00048920 mov eax, [0x009028EC]
    c.esp = c.esp - 0x20u;  // 00048925 sub esp, 0x20
    Push(c, c.esi);  // 00048928 push esi
    c.esi = c.ecx;  // 00048929 mov esi, ecx
    W32(c.esi + 0x8u, c.eax);  // 0004892B mov [esi+0x08], eax
    c.edx = R32(0x9028ECu);  // 0004892E mov edx, [0x009028EC]
    c.edx = c.edx + 1u;  // 00048934 inc edx
    c.eax = c.esp + 0x4u;  // 00048935 lea eax, [esp+0x04]
    W32(0x9028ECu, c.edx);  // 00048939 mov [0x009028EC], edx
    c.edx = R32(c.esi);  // 0004893F mov edx, [esi]
    Push(c, c.eax);  // 00048941 push eax
    CallAt(c, R32(c.edx + 0x4u), 0x00048945);  // 00048942 call [edx+0x04]
    c.edx = R32(c.esi);  // 00048945 mov edx, [esi]
    Push(c, c.esi);  // 00048947 push esi
    c.eax = c.esp + 0x8u;  // 00048948 lea eax, [esp+0x08]
    Push(c, c.eax);  // 0004894C push eax
    c.ecx = c.esi;  // 0004894D mov ecx, esi
    CallAt(c, R32(c.edx + 0x4u), 0x00048952);  // 0004894F call [edx+0x04]
    Push(c, c.eax);  // 00048952 push eax
    c.ecx = 0x902AC0u;  // 00048953 mov ecx, 0x902AC0
    CallAt(c, 0x00093C70, 0x0004895D);  // 00048958 call 0x00093C70
    Push(c, 0x897FB0u);  // 0004895D push 0x897FB0
    CallAt(c, 0x00049060, 0x00048967);  // 00048962 call 0x00049060
    CallAt(c, 0x000490A0, 0x0004896C);  // 00048967 call 0x000490A0
    c.ecx = R32(0x89A9C8u);  // 0004896C mov ecx, [0x0089A9C8]
    Push(c, c.ecx);  // 00048972 push ecx
    Push(c, 0x901FF8u);  // 00048973 push 0x901FF8
    CallAt(c, 0x00076210, 0x0004897D);  // 00048978 call 0x00076210
    c.esp = c.esp + 0xCu;  // 0004897D add esp, 0x0C
    c.esi = Pop(c);  // 00048980 pop esi
    c.esp = c.esp + 0x20u;  // 00048981 add esp, 0x20
    return Ret(c);  // 00048984 ret
}

// cdSimpleAlpha_Register: the simple alpha shader's name registered and its settings loaded
void cdSimpleAlpha_Register(X86Context& c) {
    c.eax = R32(0x9028ECu);  // 00049B90 mov eax, [0x009028EC]
    c.esp = c.esp - 0x20u;  // 00049B95 sub esp, 0x20
    Push(c, c.esi);  // 00049B98 push esi
    c.esi = c.ecx;  // 00049B99 mov esi, ecx
    W32(c.esi + 0x8u, c.eax);  // 00049B9B mov [esi+0x08], eax
    c.edx = R32(0x9028ECu);  // 00049B9E mov edx, [0x009028EC]
    c.edx = c.edx + 1u;  // 00049BA4 inc edx
    c.eax = c.esp + 0x4u;  // 00049BA5 lea eax, [esp+0x04]
    W32(0x9028ECu, c.edx);  // 00049BA9 mov [0x009028EC], edx
    c.edx = R32(c.esi);  // 00049BAF mov edx, [esi]
    Push(c, c.eax);  // 00049BB1 push eax
    CallAt(c, R32(c.edx + 0x4u), 0x00049BB5);  // 00049BB2 call [edx+0x04]
    c.edx = R32(c.esi);  // 00049BB5 mov edx, [esi]
    Push(c, c.esi);  // 00049BB7 push esi
    c.eax = c.esp + 0x8u;  // 00049BB8 lea eax, [esp+0x08]
    Push(c, c.eax);  // 00049BBC push eax
    c.ecx = c.esi;  // 00049BBD mov ecx, esi
    CallAt(c, R32(c.edx + 0x4u), 0x00049BC2);  // 00049BBF call [edx+0x04]
    Push(c, c.eax);  // 00049BC2 push eax
    c.ecx = 0x902AC0u;  // 00049BC3 mov ecx, 0x902AC0
    CallAt(c, 0x00093C70, 0x00049BCD);  // 00049BC8 call 0x00093C70
    Push(c, 0x8980F0u);  // 00049BCD push 0x8980F0
    CallAt(c, 0x0004A8A0, 0x00049BD7);  // 00049BD2 call 0x0004A8A0
    c.esp = c.esp + 0x4u;  // 00049BD7 add esp, 0x04
    CallAt(c, 0x0004A8E0, 0x00049BDF);  // 00049BDA call 0x0004A8E0
    CallAt(c, 0x0004A910, 0x00049BE4);  // 00049BDF call 0x0004A910
    c.esi = Pop(c);  // 00049BE4 pop esi
    c.esp = c.esp + 0x20u;  // 00049BE5 add esp, 0x20
    return Ret(c);  // 00049BE8 ret
}

// nglMaterial_ReleaseTexture1C: the texture at +0x1c of the material (first argument) released (ret 4)
void nglMaterial_ReleaseTexture1C(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0004BFC0 mov eax, [esp+0x04]
    c.ecx = R32(c.eax + 0x1Cu);  // 0004BFC4 mov ecx, [eax+0x1C]
    Push(c, c.ecx);  // 0004BFC7 push ecx
    CallAt(c, 0x00063630, 0x0004BFCD);  // 0004BFC8 call 0x00063630
    c.ecx = Pop(c);  // 0004BFCD pop ecx
    return Ret(c, 0x4);  // 0004BFCE ret 0x04
}

// cdPrelit_Register: the prelit shader's name registered and its four constants set
void cdPrelit_Register(X86Context& c) {
    c.eax = R32(0x9028ECu);  // 0004C380 mov eax, [0x009028EC]
    c.esp = c.esp - 0x20u;  // 0004C385 sub esp, 0x20
    Push(c, c.esi);  // 0004C388 push esi
    c.esi = c.ecx;  // 0004C389 mov esi, ecx
    W32(c.esi + 0x8u, c.eax);  // 0004C38B mov [esi+0x08], eax
    c.edx = R32(0x9028ECu);  // 0004C38E mov edx, [0x009028EC]
    c.edx = c.edx + 1u;  // 0004C394 inc edx
    c.eax = c.esp + 0x4u;  // 0004C395 lea eax, [esp+0x04]
    W32(0x9028ECu, c.edx);  // 0004C399 mov [0x009028EC], edx
    c.edx = R32(c.esi);  // 0004C39F mov edx, [esi]
    Push(c, c.eax);  // 0004C3A1 push eax
    CallAt(c, R32(c.edx + 0x4u), 0x0004C3A5);  // 0004C3A2 call [edx+0x04]
    c.edx = R32(c.esi);  // 0004C3A5 mov edx, [esi]
    Push(c, c.esi);  // 0004C3A7 push esi
    c.eax = c.esp + 0x8u;  // 0004C3A8 lea eax, [esp+0x08]
    Push(c, c.eax);  // 0004C3AC push eax
    c.ecx = c.esi;  // 0004C3AD mov ecx, esi
    CallAt(c, R32(c.edx + 0x4u), 0x0004C3B2);  // 0004C3AF call [edx+0x04]
    Push(c, c.eax);  // 0004C3B2 push eax
    c.ecx = 0x902AC0u;  // 0004C3B3 mov ecx, 0x902AC0
    CallAt(c, 0x00093C70, 0x0004C3BD);  // 0004C3B8 call 0x00093C70
    c.ecx = R32(0x89BD94u);  // 0004C3BD mov ecx, [0x0089BD94]
    Push(c, c.ecx);  // 0004C3C3 push ecx
    Push(c, 0x8985F0u);  // 0004C3C4 push 0x8985F0
    Push(c, 0x902064u);  // 0004C3C9 push 0x902064
    CallAt(c, 0x000761F0, 0x0004C3D3);  // 0004C3CE call 0x000761F0
    c.edx = R32(0x89BE88u);  // 0004C3D3 mov edx, [0x0089BE88]
    Push(c, c.edx);  // 0004C3D9 push edx
    Push(c, 0x902060u);  // 0004C3DA push 0x902060
    CallAt(c, 0x00076210, 0x0004C3E4);  // 0004C3DF call 0x00076210
    c.eax = R32(0x89BF80u);  // 0004C3E4 mov eax, [0x0089BF80]
    Push(c, c.eax);  // 0004C3E9 push eax
    Push(c, 0x902070u);  // 0004C3EA push 0x902070
    CallAt(c, 0x00076210, 0x0004C3F4);  // 0004C3EF call 0x00076210
    c.ecx = R32(0x89C078u);  // 0004C3F4 mov ecx, [0x0089C078]
    Push(c, c.ecx);  // 0004C3FA push ecx
    Push(c, 0x90206Cu);  // 0004C3FB push 0x90206C
    CallAt(c, 0x00076210, 0x0004C405);  // 0004C400 call 0x00076210
    c.esp = c.esp + 0x24u;  // 0004C405 add esp, 0x24
    c.esi = Pop(c);  // 0004C408 pop esi
    c.esp = c.esp + 0x20u;  // 0004C409 add esp, 0x20
    return Ret(c);  // 0004C40C ret
}

// cdRiver_Register: the river shader's name registered, its settings loaded and its two constants set
void cdRiver_Register(X86Context& c) {
    c.eax = R32(0x9028ECu);  // 0004E8A0 mov eax, [0x009028EC]
    c.esp = c.esp - 0x20u;  // 0004E8A5 sub esp, 0x20
    Push(c, c.esi);  // 0004E8A8 push esi
    c.esi = c.ecx;  // 0004E8A9 mov esi, ecx
    W32(c.esi + 0x8u, c.eax);  // 0004E8AB mov [esi+0x08], eax
    c.edx = R32(0x9028ECu);  // 0004E8AE mov edx, [0x009028EC]
    c.edx = c.edx + 1u;  // 0004E8B4 inc edx
    c.eax = c.esp + 0x4u;  // 0004E8B5 lea eax, [esp+0x04]
    W32(0x9028ECu, c.edx);  // 0004E8B9 mov [0x009028EC], edx
    c.edx = R32(c.esi);  // 0004E8BF mov edx, [esi]
    Push(c, c.eax);  // 0004E8C1 push eax
    CallAt(c, R32(c.edx + 0x4u), 0x0004E8C5);  // 0004E8C2 call [edx+0x04]
    c.edx = R32(c.esi);  // 0004E8C5 mov edx, [esi]
    Push(c, c.esi);  // 0004E8C7 push esi
    c.eax = c.esp + 0x8u;  // 0004E8C8 lea eax, [esp+0x08]
    Push(c, c.eax);  // 0004E8CC push eax
    c.ecx = c.esi;  // 0004E8CD mov ecx, esi
    CallAt(c, R32(c.edx + 0x4u), 0x0004E8D2);  // 0004E8CF call [edx+0x04]
    Push(c, c.eax);  // 0004E8D2 push eax
    c.ecx = 0x902AC0u;  // 0004E8D3 mov ecx, 0x902AC0
    CallAt(c, 0x00093C70, 0x0004E8DD);  // 0004E8D8 call 0x00093C70
    c.ecx = R32(0x89D174u);  // 0004E8DD mov ecx, [0x0089D174]
    Push(c, c.ecx);  // 0004E8E3 push ecx
    Push(c, 0x898C30u);  // 0004E8E4 push 0x898C30
    Push(c, 0x9020E8u);  // 0004E8E9 push 0x9020E8
    CallAt(c, 0x000761F0, 0x0004E8F3);  // 0004E8EE call 0x000761F0
    CallAt(c, 0x0004E7C0, 0x0004E8F8);  // 0004E8F3 call 0x0004E7C0
    c.edx = R32(0x89DA08u);  // 0004E8F8 mov edx, [0x0089DA08]
    Push(c, c.edx);  // 0004E8FE push edx
    Push(c, 0x9020C4u);  // 0004E8FF push 0x9020C4
    CallAt(c, 0x00076210, 0x0004E909);  // 0004E904 call 0x00076210
    c.esp = c.esp + 0x14u;  // 0004E909 add esp, 0x14
    c.esi = Pop(c);  // 0004E90C pop esi
    c.esp = c.esp + 0x20u;  // 0004E90D add esp, 0x20
    return Ret(c);  // 0004E910 ret
}

// cdRiver_ConstantAddress: the address of entry (a*2+b)*2+c of the river constant table 0x9020c8 (ret 0xc)
void cdRiver_ConstantAddress(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 0004E940 mov eax, [esp+0x08]
    c.ecx = R32(c.esp + 0x4u);  // 0004E944 mov ecx, [esp+0x04]
    c.edx = c.eax + c.ecx * 2;  // 0004E948 lea edx, [eax+ecx*2]
    c.eax = R32(c.esp + 0xCu);  // 0004E94B mov eax, [esp+0x0C]
    c.eax = c.eax + c.edx * 2;  // 0004E94F lea eax, [eax+edx*2]
    c.eax = c.eax * 4 + 0x9020C8u;  // 0004E952 lea eax, [eax*4+0x9020C8]
    return Ret(c, 0xC);  // 0004E959 ret 0x0C
}

// cdRiver_Init: the river shader object made (vtable 0x7b6664), put on the shader list, two flags of 0x901e8d cleared and kept at 0x901f38
void cdRiver_Init(X86Context& c) {
    Push(c, 0xCu);  // 0004E980 push 0x0C
    CallAt(c, 0x00042C10, 0x0004E987);  // 0004E982 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 0004E987 add esp, 0x04
    // test eax, eax
    if (c.eax != 0) {  // 0004E98C jz 0x0004E9C2
        W32(c.eax, 0x7B3EC0u);  // 0004E98E mov dword ptr [eax], 0x7B3EC0
        c.ecx = R32(0x909904u);  // 0004E994 mov ecx, [0x00909904]
        W32(c.eax + 0x4u, c.ecx);  // 0004E99A mov [eax+0x04], ecx
        W32(0x909904u, c.eax);  // 0004E99D mov [0x00909904], eax
        W32(c.eax, 0x7B6638u);  // 0004E9A2 mov dword ptr [eax], 0x7B6638
        W8(0x901E8Du, uint8_t(uint32_t(R8(0x901E8Du)) & 0xFBu));  // 0004E9A8 and byte ptr [0x00901E8D], 0xFB
        W32(c.eax, 0x7B6664u);  // 0004E9AF mov dword ptr [eax], 0x7B6664
        W8(0x901E8Du, uint8_t(uint32_t(R8(0x901E8Du)) & 0xEFu));  // 0004E9B5 and byte ptr [0x00901E8D], 0xEF
        W32(0x901F38u, c.eax);  // 0004E9BC mov [0x00901F38], eax
        return Ret(c);  // 0004E9C1 ret
    }
    W32(0x901F38u, 0x0u);  // 0004E9C2 mov dword ptr [0x00901F38], 0x00
    return Ret(c);  // 0004E9CC ret
}

// cdOcean_GetNameThunk: its two arguments passed on to 0x4ea50 (ret 8)
void cdOcean_GetNameThunk(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 0004EA30 mov eax, [esp+0x08]
    c.ecx = R32(c.esp + 0x4u);  // 0004EA34 mov ecx, [esp+0x04]
    Push(c, c.eax);  // 0004EA38 push eax
    CallAt(c, 0x0004EA50, 0x0004EA3E);  // 0004EA39 call 0x0004EA50
    return Ret(c, 0x8);  // 0004EA3E ret 0x08
}

// cdOcean_Register: the ocean shader's name registered, its settings loaded and its two constants set
void cdOcean_Register(X86Context& c) {
    c.eax = R32(0x9028ECu);  // 0004F2A0 mov eax, [0x009028EC]
    c.esp = c.esp - 0x20u;  // 0004F2A5 sub esp, 0x20
    Push(c, c.esi);  // 0004F2A8 push esi
    c.esi = c.ecx;  // 0004F2A9 mov esi, ecx
    W32(c.esi + 0x8u, c.eax);  // 0004F2AB mov [esi+0x08], eax
    c.edx = R32(0x9028ECu);  // 0004F2AE mov edx, [0x009028EC]
    c.edx = c.edx + 1u;  // 0004F2B4 inc edx
    c.eax = c.esp + 0x4u;  // 0004F2B5 lea eax, [esp+0x04]
    W32(0x9028ECu, c.edx);  // 0004F2B9 mov [0x009028EC], edx
    c.edx = R32(c.esi);  // 0004F2BF mov edx, [esi]
    Push(c, c.eax);  // 0004F2C1 push eax
    CallAt(c, R32(c.edx + 0x4u), 0x0004F2C5);  // 0004F2C2 call [edx+0x04]
    c.edx = R32(c.esi);  // 0004F2C5 mov edx, [esi]
    Push(c, c.esi);  // 0004F2C7 push esi
    c.eax = c.esp + 0x8u;  // 0004F2C8 lea eax, [esp+0x08]
    Push(c, c.eax);  // 0004F2CC push eax
    c.ecx = c.esi;  // 0004F2CD mov ecx, esi
    CallAt(c, R32(c.edx + 0x4u), 0x0004F2D2);  // 0004F2CF call [edx+0x04]
    Push(c, c.eax);  // 0004F2D2 push eax
    c.ecx = 0x902AC0u;  // 0004F2D3 mov ecx, 0x902AC0
    CallAt(c, 0x00093C70, 0x0004F2DD);  // 0004F2D8 call 0x00093C70
    c.ecx = R32(0x89DE04u);  // 0004F2DD mov ecx, [0x0089DE04]
    Push(c, c.ecx);  // 0004F2E3 push ecx
    Push(c, 0x898D70u);  // 0004F2E4 push 0x898D70
    Push(c, 0x902118u);  // 0004F2E9 push 0x902118
    CallAt(c, 0x000761F0, 0x0004F2F3);  // 0004F2EE call 0x000761F0
    CallAt(c, 0x000508E0, 0x0004F2F8);  // 0004F2F3 call 0x000508E0
    c.edx = R32(0x89E698u);  // 0004F2F8 mov edx, [0x0089E698]
    Push(c, c.edx);  // 0004F2FE push edx
    Push(c, 0x902114u);  // 0004F2FF push 0x902114
    CallAt(c, 0x00076210, 0x0004F309);  // 0004F304 call 0x00076210
    c.esp = c.esp + 0x14u;  // 0004F309 add esp, 0x14
    c.esi = Pop(c);  // 0004F30C pop esi
    c.esp = c.esp + 0x20u;  // 0004F30D add esp, 0x20
    return Ret(c);  // 0004F310 ret
}

// cdWorldBlend_Register: the world blend shader's name registered, its settings and textures loaded and its constant set
void cdWorldBlend_Register(X86Context& c) {
    c.eax = R32(0x9028ECu);  // 00051890 mov eax, [0x009028EC]
    c.esp = c.esp - 0x20u;  // 00051895 sub esp, 0x20
    Push(c, c.esi);  // 00051898 push esi
    c.esi = c.ecx;  // 00051899 mov esi, ecx
    W32(c.esi + 0x8u, c.eax);  // 0005189B mov [esi+0x08], eax
    c.edx = R32(0x9028ECu);  // 0005189E mov edx, [0x009028EC]
    c.edx = c.edx + 1u;  // 000518A4 inc edx
    c.eax = c.esp + 0x4u;  // 000518A5 lea eax, [esp+0x04]
    W32(0x9028ECu, c.edx);  // 000518A9 mov [0x009028EC], edx
    c.edx = R32(c.esi);  // 000518AF mov edx, [esi]
    Push(c, c.eax);  // 000518B1 push eax
    CallAt(c, R32(c.edx + 0x4u), 0x000518B5);  // 000518B2 call [edx+0x04]
    c.edx = R32(c.esi);  // 000518B5 mov edx, [esi]
    Push(c, c.esi);  // 000518B7 push esi
    c.eax = c.esp + 0x8u;  // 000518B8 lea eax, [esp+0x08]
    Push(c, c.eax);  // 000518BC push eax
    c.ecx = c.esi;  // 000518BD mov ecx, esi
    CallAt(c, R32(c.edx + 0x4u), 0x000518C2);  // 000518BF call [edx+0x04]
    Push(c, c.eax);  // 000518C2 push eax
    c.ecx = 0x902AC0u;  // 000518C3 mov ecx, 0x902AC0
    CallAt(c, 0x00093C70, 0x000518CD);  // 000518C8 call 0x00093C70
    Push(c, 0x898FF0u);  // 000518CD push 0x898FF0
    CallAt(c, 0x00052600, 0x000518D7);  // 000518D2 call 0x00052600
    Push(c, 0x898FF0u);  // 000518D7 push 0x898FF0
    CallAt(c, 0x00052640, 0x000518E1);  // 000518DC call 0x00052640
    CallAt(c, 0x00052680, 0x000518E6);  // 000518E1 call 0x00052680
    CallAt(c, 0x000526B0, 0x000518EB);  // 000518E6 call 0x000526B0
    c.ecx = R32(0x89F738u);  // 000518EB mov ecx, [0x0089F738]
    Push(c, c.ecx);  // 000518F1 push ecx
    Push(c, 0x9021ECu);  // 000518F2 push 0x9021EC
    CallAt(c, 0x00076210, 0x000518FC);  // 000518F7 call 0x00076210
    c.esp = c.esp + 0x10u;  // 000518FC add esp, 0x10
    c.esi = Pop(c);  // 000518FF pop esi
    c.esp = c.esp + 0x20u;  // 00051900 add esp, 0x20
    return Ret(c);  // 00051903 ret
}

// cdWorldBlend_Relocate: the three name pointers of a material (+0x18, +0x20, +0x28) moved by the second argument where set (ret 8)
void cdWorldBlend_Relocate(X86Context& c) {
    uint32_t flags_a = 0;
    c.eax = R32(c.esp + 0x4u);  // 00052700 mov eax, [esp+0x04]
    c.ecx = R32(c.eax + 0x18u);  // 00052704 mov ecx, [eax+0x18]
    flags_a = c.ecx;  // 00052707 test ecx, ecx
    c.edx = R32(c.esp + 0x8u);  // 00052709 mov edx, [esp+0x08]
    if (flags_a != 0) {  // 0005270D jz 0x00052714
        c.ecx = c.ecx + c.edx;  // 0005270F add ecx, edx
        W32(c.eax + 0x18u, c.ecx);  // 00052711 mov [eax+0x18], ecx
    }
    c.ecx = R32(c.eax + 0x20u);  // 00052714 mov ecx, [eax+0x20]
    // test ecx, ecx
    if (c.ecx != 0) {  // 00052719 jz 0x00052720
        c.ecx = c.ecx + c.edx;  // 0005271B add ecx, edx
        W32(c.eax + 0x20u, c.ecx);  // 0005271D mov [eax+0x20], ecx
    }
    c.ecx = R32(c.eax + 0x28u);  // 00052720 mov ecx, [eax+0x28]
    // test ecx, ecx
    if (c.ecx != 0) {  // 00052725 jz 0x0005272C
        c.ecx = c.ecx + c.edx;  // 00052727 add ecx, edx
        W32(c.eax + 0x28u, c.ecx);  // 00052729 mov [eax+0x28], ecx
    }
    return Ret(c, 0x8);  // 0005272C ret 0x08
}

// cdWorld_Register: the world shader's name registered, its settings and textures loaded and its constant set
void cdWorld_Register(X86Context& c) {
    c.eax = R32(0x9028ECu);  // 000531C0 mov eax, [0x009028EC]
    c.esp = c.esp - 0x20u;  // 000531C5 sub esp, 0x20
    Push(c, c.esi);  // 000531C8 push esi
    c.esi = c.ecx;  // 000531C9 mov esi, ecx
    W32(c.esi + 0x8u, c.eax);  // 000531CB mov [esi+0x08], eax
    c.edx = R32(0x9028ECu);  // 000531CE mov edx, [0x009028EC]
    c.edx = c.edx + 1u;  // 000531D4 inc edx
    c.eax = c.esp + 0x4u;  // 000531D5 lea eax, [esp+0x04]
    W32(0x9028ECu, c.edx);  // 000531D9 mov [0x009028EC], edx
    c.edx = R32(c.esi);  // 000531DF mov edx, [esi]
    Push(c, c.eax);  // 000531E1 push eax
    CallAt(c, R32(c.edx + 0x4u), 0x000531E5);  // 000531E2 call [edx+0x04]
    c.edx = R32(c.esi);  // 000531E5 mov edx, [esi]
    Push(c, c.esi);  // 000531E7 push esi
    c.eax = c.esp + 0x8u;  // 000531E8 lea eax, [esp+0x08]
    Push(c, c.eax);  // 000531EC push eax
    c.ecx = c.esi;  // 000531ED mov ecx, esi
    CallAt(c, R32(c.edx + 0x4u), 0x000531F2);  // 000531EF call [edx+0x04]
    Push(c, c.eax);  // 000531F2 push eax
    c.ecx = 0x902AC0u;  // 000531F3 mov ecx, 0x902AC0
    CallAt(c, 0x00093C70, 0x000531FD);  // 000531F8 call 0x00093C70
    Push(c, 0x899270u);  // 000531FD push 0x899270
    CallAt(c, 0x00053F20, 0x00053207);  // 00053202 call 0x00053F20
    Push(c, 0x899270u);  // 00053207 push 0x899270
    CallAt(c, 0x00053F60, 0x00053211);  // 0005320C call 0x00053F60
    CallAt(c, 0x00053FA0, 0x00053216);  // 00053211 call 0x00053FA0
    CallAt(c, 0x00053FD0, 0x0005321B);  // 00053216 call 0x00053FD0
    c.ecx = R32(0x8A0748u);  // 0005321B mov ecx, [0x008A0748]
    Push(c, c.ecx);  // 00053221 push ecx
    Push(c, 0x902218u);  // 00053222 push 0x902218
    CallAt(c, 0x00076210, 0x0005322C);  // 00053227 call 0x00076210
    c.esp = c.esp + 0x10u;  // 0005322C add esp, 0x10
    c.esi = Pop(c);  // 0005322F pop esi
    c.esp = c.esp + 0x20u;  // 00053230 add esp, 0x20
    return Ret(c);  // 00053233 ret
}

// ShaderCache_Init: the shader cache's tables allocated and filled with -1 and its list made, when not made yet
void ShaderCache_Init(X86Context& c) {
    Push(c, c.esi);  // 00094070 push esi
    c.esi = c.ecx;  // 00094071 mov esi, ecx
    // cmp dword ptr [esi], 0x00
    if (R32(c.esi) == 0x0u) {  // 00094076 jnz 0x000940FB
        Push(c, 0x0u);  // 0009407C push 0x00
        Push(c, 0x4u);  // 0009407E push 0x04
        Push(c, 0x2Cu);  // 00094080 push 0x2C
        CallAt(c, 0x00093950, 0x00094087);  // 00094082 call 0x00093950
        W32(c.esi, c.eax);  // 00094087 mov [esi], eax
        c.ecx = c.ecx | 0xFFFFFFFFu;  // 00094089 or ecx, 0xFFFFFFFF
        W32(c.eax, c.ecx);  // 0009408C mov [eax], ecx
        W32(c.eax + 0x4u, c.ecx);  // 0009408E mov [eax+0x04], ecx
        W32(c.eax + 0x8u, c.ecx);  // 00094091 mov [eax+0x08], ecx
        W32(c.eax + 0xCu, c.ecx);  // 00094094 mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, c.ecx);  // 00094097 mov [eax+0x10], ecx
        W32(c.eax + 0x14u, c.ecx);  // 0009409A mov [eax+0x14], ecx
        W32(c.eax + 0x18u, c.ecx);  // 0009409D mov [eax+0x18], ecx
        W32(c.eax + 0x1Cu, c.ecx);  // 000940A0 mov [eax+0x1C], ecx
        CallAt(c, 0x001EFCC0, 0x000940A8);  // 000940A3 call 0x001EFCC0
        Push(c, 0x0u);  // 000940A8 push 0x00
        Push(c, 0x4u);  // 000940AA push 0x04
        Push(c, 0x6Cu);  // 000940AC push 0x6C
        W32(c.esi + 0xCu, c.eax);  // 000940AE mov [esi+0x0C], eax
        W32(c.esi + 0x8u, 0x7u);  // 000940B1 mov dword ptr [esi+0x08], 0x07
        W32(c.esi + 0x10u, 0x0u);  // 000940B8 mov dword ptr [esi+0x10], 0x00
        CallAt(c, 0x00093950, 0x000940C4);  // 000940BF call 0x00093950
        W32(c.esi + 0x4u, c.eax);  // 000940C4 mov [esi+0x04], eax
        c.esp = c.esp + 0x18u;  // 000940C7 add esp, 0x18
        c.eax = 0x2Cu;  // 000940CA mov eax, 0x2C
        // nop
        do {
            c.edx = R32(c.esi + 0x4u);  // 000940D0 mov edx, [esi+0x04]
            c.ecx = R32(c.esi);  // 000940D3 mov ecx, [esi]
            W32(c.eax + c.edx * 1 - 0x4u, c.ecx);  // 000940D5 mov [eax+edx*1-0x04], ecx
            c.edx = R32(c.esi + 0x4u);  // 000940D9 mov edx, [esi+0x04]
            c.ecx = R32(c.esi);  // 000940DC mov ecx, [esi]
            W32(c.eax + c.edx * 1, c.ecx);  // 000940DE mov [eax+edx*1], ecx
            c.edx = R32(c.esi + 0x4u);  // 000940E1 mov edx, [esi+0x04]
            c.ecx = R32(c.esi);  // 000940E4 mov ecx, [esi]
            W32(c.eax + c.edx * 1 + 0x4u, c.ecx);  // 000940E6 mov [eax+edx*1+0x04], ecx
            c.edx = R32(c.esi + 0x4u);  // 000940EA mov edx, [esi+0x04]
            c.ecx = R32(c.esi);  // 000940ED mov ecx, [esi]
            W32(c.eax + c.edx * 1 + 0x8u, c.ecx);  // 000940EF mov [eax+edx*1+0x08], ecx
            c.eax = c.eax + 0x10u;  // 000940F3 add eax, 0x10
            // cmp eax, 0x6C
        } while (int32_t(c.eax) < int32_t(0x6Cu));  // 000940F9 jl 0x000940D0
    }
    c.esi = Pop(c);  // 000940FB pop esi
    return Ret(c);  // 000940FC ret
}
}  // namespace
}  // namespace

using namespace decomp;
DECOMP_FUNC(00046320) { cdSimpleInstance_InitList(ctx); }
DECOMP_FUNC(00046360) { cdSimpleInstance_FreeList(ctx); }
DECOMP_FUNC(000472A0) { ShaderPCUV_Init(ctx); }
DECOMP_FUNC(00048920) { cdGlass_Register(ctx); }
DECOMP_FUNC(00049B90) { cdSimpleAlpha_Register(ctx); }
DECOMP_FUNC(0004BFC0) { nglMaterial_ReleaseTexture1C(ctx); }
DECOMP_FUNC(0004C380) { cdPrelit_Register(ctx); }
DECOMP_FUNC(0004E8A0) { cdRiver_Register(ctx); }
DECOMP_FUNC(0004E940) { cdRiver_ConstantAddress(ctx); }
DECOMP_FUNC(0004E980) { cdRiver_Init(ctx); }
DECOMP_FUNC(0004EA30) { cdOcean_GetNameThunk(ctx); }
DECOMP_FUNC(0004F2A0) { cdOcean_Register(ctx); }
DECOMP_FUNC(00051890) { cdWorldBlend_Register(ctx); }
DECOMP_FUNC(00052700) { cdWorldBlend_Relocate(ctx); }
DECOMP_FUNC(000531C0) { cdWorld_Register(ctx); }
DECOMP_FUNC(00094070) { ShaderCache_Init(ctx); }

// ---- from eng_small2.cpp ----
// Small engine functions, second batch: handle lookups, the heap, renderer resources (vertex buffers, textures,
// render targets, meshes, shader lists), resource release passes and effect pools.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction (each line has the instruction it comes from): every register the game's code
// sets is set the same way, pushes land where the game's do, calls are made with the game's return addresses, and the
// branches are the game's (a goto to the label of each instruction it jumps to).
namespace decomp {
namespace {
using namespace regs;

// nglInitShaders: the pixel and vertex shaders assembled (0x76120, 0x76220) and every material shader's set-up run in turn, the last one (the 0xc-byte shader object, vtable 0x7b3ecc) kept at 0x901ec4
void nglInitShaders(X86Context& c) {
    Push(c, 0x7B38C8u);  // 00045790 push 0x7B38C8
    Push(c, 0x901E70u);  // 00045795 push 0x901E70
    CallAt(c, 0x00076120, 0x0004579F);  // 0004579A call 0x00076120
    Push(c, 0x7B37B0u);  // 0004579F push 0x7B37B0
    Push(c, 0x901E74u);  // 000457A4 push 0x901E74
    CallAt(c, 0x00076120, 0x000457AE);  // 000457A9 call 0x00076120
    Push(c, 0x7B3760u);  // 000457AE push 0x7B3760
    Push(c, 0x901E78u);  // 000457B3 push 0x901E78
    CallAt(c, 0x00076120, 0x000457BD);  // 000457B8 call 0x00076120
    Push(c, 0x7B3710u);  // 000457BD push 0x7B3710
    Push(c, 0x1u);  // 000457C2 push 0x01
    Push(c, 0x901E84u);  // 000457C4 push 0x901E84
    Push(c, 0x8979A0u);  // 000457C9 push 0x8979A0
    CallAt(c, 0x00076220, 0x000457D3);  // 000457CE call 0x00076220
    c.esp = c.esp + 0x28u;  // 000457D3 add esp, 0x28
    CallAt(c, 0x00054A90, 0x000457DB);  // 000457D6 call 0x00054A90
    CallAt(c, 0x00054460, 0x000457E0);  // 000457DB call 0x00054460
    CallAt(c, 0x00053240, 0x000457E5);  // 000457E0 call 0x00053240
    CallAt(c, 0x00052C10, 0x000457EA);  // 000457E5 call 0x00052C10
    CallAt(c, 0x00051910, 0x000457EF);  // 000457EA call 0x00051910
    CallAt(c, 0x00051180, 0x000457F4);  // 000457EF call 0x00051180
    CallAt(c, 0x0004F320, 0x000457F9);  // 000457F4 call 0x0004F320
    CallAt(c, 0x0004E980, 0x000457FE);  // 000457F9 call 0x0004E980
    CallAt(c, 0x0004E410, 0x00045803);  // 000457FE call 0x0004E410
    CallAt(c, 0x0004DD10, 0x00045808);  // 00045803 call 0x0004DD10
    CallAt(c, 0x0004D520, 0x0004580D);  // 00045808 call 0x0004D520
    CallAt(c, 0x000462F0, 0x00045812);  // 0004580D call 0x000462F0
    CallAt(c, 0x000472A0, 0x00045817);  // 00045812 call 0x000472A0
    CallAt(c, 0x0004CB70, 0x0004581C);  // 00045817 call 0x0004CB70
    CallAt(c, 0x0004C410, 0x00045821);  // 0004581C call 0x0004C410
    CallAt(c, 0x0004BCC0, 0x00045826);  // 00045821 call 0x0004BCC0
    CallAt(c, 0x0004B520, 0x0004582B);  // 00045826 call 0x0004B520
    CallAt(c, 0x0004AD20, 0x00045830);  // 0004582B call 0x0004AD20
    CallAt(c, 0x00049BF0, 0x00045835);  // 00045830 call 0x00049BF0
    CallAt(c, 0x00048990, 0x0004583A);  // 00045835 call 0x00048990
    CallAt(c, 0x000482E0, 0x0004583F);  // 0004583A call 0x000482E0
    CallAt(c, 0x00047AD0, 0x00045844);  // 0004583F call 0x00047AD0
    goto loc_00046970;  // 00045844 jmp 0x00046970
loc_00046970:
    Push(c, 0xCu);  // 00046970 push 0x0C
    CallAt(c, 0x00042C10, 0x00046977);  // 00046972 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 00046977 add esp, 0x04
    if (c.eax != 0) {  // 0004697C jz 0x000469A5
        W32(c.eax, 0x7B3EC0u);  // 0004697E mov dword ptr [eax], 0x7B3EC0
        c.ecx = R32(0x909904u);  // 00046984 mov ecx, [0x00909904]
        W32(c.eax + 0x4u, c.ecx);  // 0004698A mov [eax+0x04], ecx
        W32(0x909904u, c.eax);  // 0004698D mov [0x00909904], eax
        W32(c.eax, 0x7B3ECCu);  // 00046992 mov dword ptr [eax], 0x7B3ECC
        W8(0x901E8Cu, uint8_t(uint32_t(R8(0x901E8Cu)) & 0xF7u));  // 00046998 and byte ptr [0x00901E8C], 0xF7
        W32(0x901EC4u, c.eax);  // 0004699F mov [0x00901EC4], eax
        return Ret(c);  // 000469A4 ret
    }
    W32(0x901EC4u, 0x0u);  // 000469A5 mov dword ptr [0x00901EC4], 0x00
    return Ret(c);  // 000469AF ret
}

// cdOcean_Init: the ocean shader object (0xc bytes, vtable 0x7b6638) made, linked on the shader list 0x909904 and kept at 0x901f40, its flag cleared, then the wave defaults set (0x44eb0)
void cdOcean_Init(X86Context& c) {
    Push(c, 0xCu);  // 0004F320 push 0x0C
    CallAt(c, 0x00042C10, 0x0004F327);  // 0004F322 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 0004F327 add esp, 0x04
    if (c.eax != 0) {  // 0004F32C jz 0x0004F359
        W32(c.eax, 0x7B3EC0u);  // 0004F32E mov dword ptr [eax], 0x7B3EC0
        c.ecx = R32(0x909904u);  // 0004F334 mov ecx, [0x00909904]
        W32(c.eax + 0x4u, c.ecx);  // 0004F33A mov [eax+0x04], ecx
        W32(0x909904u, c.eax);  // 0004F33D mov [0x00909904], eax
        W32(c.eax, 0x7B6638u);  // 0004F342 mov dword ptr [eax], 0x7B6638
        W8(0x901E8Du, uint8_t(uint32_t(R8(0x901E8Du)) & 0xFBu));  // 0004F348 and byte ptr [0x00901E8D], 0xFB
        W32(0x901F40u, c.eax);  // 0004F34F mov [0x00901F40], eax
        return Jump(c, 0x00044EB0);  // 0004F354 jmp 0x00044EB0
    }
    W32(0x901F40u, 0x0u);  // 0004F359 mov dword ptr [0x00901F40], 0x00
    return Jump(c, 0x00044EB0);  // 0004F363 jmp 0x00044EB0
}

// nglShaderList_InitAll: every shader object on the list at 0x909904 has its first virtual method (its set-up) run
void nglShaderList_InitAll(X86Context& c) {
    Push(c, c.esi);  // 00093BE0 push esi
    c.esi = R32(0x909904u);  // 00093BE1 mov esi, [0x00909904]
    if (c.esi == 0) goto loc_00093BFD;  // 00093BE9 jz 0x00093BFD
    goto loc_00093BF0;  // 00093BEB jmp 0x00093BF0
loc_00093BF0:
    c.eax = R32(c.esi);  // 00093BF0 mov eax, [esi]
    c.ecx = c.esi;  // 00093BF2 mov ecx, esi
    CallAt(c, R32(c.eax), 0x00093BF6);  // 00093BF4 call [eax]
    c.esi = R32(c.esi + 0x4u);  // 00093BF6 mov esi, [esi+0x04]
    if (c.esi != 0) goto loc_00093BF0;  // 00093BFB jnz 0x00093BF0
loc_00093BFD:
    c.esi = Pop(c);  // 00093BFD pop esi
    return Ret(c);  // 00093BFE ret
}
}  // namespace
}  // namespace

using namespace decomp;
DECOMP_FUNC(00045790) { nglInitShaders(ctx); }
DECOMP_FUNC(0004F320) { cdOcean_Init(ctx); }
DECOMP_FUNC(00093BE0) { nglShaderList_InitAll(ctx); }

// ---- from mixed_small6.cpp ----
// Small free functions of the engine (ngl matrices and lights, particle actions, bounds), game script builtins, hud
// components and the CRT qsort (a1).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction (each line has the instruction it comes from): every register the game's code
// sets is set the same way, pushes land where the game's do, calls are made with the game's return addresses, and the
// branches are the game's (a goto to the label of each instruction it jumps to).
namespace decomp {
namespace {
using namespace regs;

// nglNode_GetWorldViewRotation: a mesh draw's world matrix (at its start) times the scene's view matrix, in packed SSE, written to the output given and returned (ret 4)
void nglNode_GetWorldViewRotation(X86Context& c) {
    Push(c, c.ebp);  // 00049280 push ebp
    c.ebp = c.esp;  // 00049281 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00049283 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x64u;  // 00049286 sub esp, 0x64
    Push(c, c.ebx);  // 00049289 push ebx
    Push(c, c.esi);  // 0004928A push esi
    Push(c, c.edi);  // 0004928B push edi
    c.eax = c.ecx;  // 0004928C mov eax, ecx
    c.esi = R32(c.eax);  // 0004928E mov esi, [eax]
    W32(c.esp + 0x10u, c.esi);  // 00049290 mov [esp+0x10], esi
    c.esi = R32(c.eax + 0x4u);  // 00049294 mov esi, [eax+0x04]
    W32(c.esp + 0x14u, c.esi);  // 00049297 mov [esp+0x14], esi
    c.esi = R32(c.eax + 0x8u);  // 0004929B mov esi, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 0004929E mov eax, [eax+0x0C]
    W32(c.esp + 0x1Cu, c.eax);  // 000492A1 mov [esp+0x1C], eax
    c.edx = R32(0x90259Cu);  // 000492A5 mov edx, [0x0090259C]
    W32(c.esp + 0x18u, c.esi);  // 000492AB mov [esp+0x18], esi
    c.eax = c.ecx + 0x10u;  // 000492AF lea eax, [ecx+0x10]
    c.esi = R32(c.eax);  // 000492B2 mov esi, [eax]
    W32(c.esp + 0x50u, c.esi);  // 000492B4 mov [esp+0x50], esi
    c.esi = R32(c.eax + 0x4u);  // 000492B8 mov esi, [eax+0x04]
    W32(c.esp + 0x54u, c.esi);  // 000492BB mov [esp+0x54], esi
    c.esi = R32(c.eax + 0x8u);  // 000492BF mov esi, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 000492C2 mov eax, [eax+0x0C]
    W32(c.esp + 0x5Cu, c.eax);  // 000492C5 mov [esp+0x5C], eax
    W32(c.esp + 0x58u, c.esi);  // 000492C9 mov [esp+0x58], esi
    c.eax = c.ecx + 0x20u;  // 000492CD lea eax, [ecx+0x20]
    c.esi = R32(c.eax);  // 000492D0 mov esi, [eax]
    W32(c.esp + 0x60u, c.esi);  // 000492D2 mov [esp+0x60], esi
    c.esi = R32(c.eax + 0x4u);  // 000492D6 mov esi, [eax+0x04]
    W32(c.esp + 0x64u, c.esi);  // 000492D9 mov [esp+0x64], esi
    c.esi = R32(c.eax + 0x8u);  // 000492DD mov esi, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 000492E0 mov eax, [eax+0x0C]
    W32(c.esp + 0x6Cu, c.eax);  // 000492E3 mov [esp+0x6C], eax
    c.edx = c.edx + 0x150u;  // 000492E7 add edx, 0x150
    W32(c.esp + 0x68u, c.esi);  // 000492ED mov [esp+0x68], esi
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000492F1 movaps xmm0, [esp+0x10]
    c.eax = c.edx;  // 000492F6 mov eax, edx
    c.esi = R32(c.eax);  // 000492F8 mov esi, [eax]
    W32(c.esp + 0x40u, c.esi);  // 000492FA mov [esp+0x40], esi
    c.esi = R32(c.eax + 0x4u);  // 000492FE mov esi, [eax+0x04]
    W32(c.esp + 0x44u, c.esi);  // 00049301 mov [esp+0x44], esi
    c.esi = R32(c.eax + 0x8u);  // 00049305 mov esi, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 00049308 mov eax, [eax+0x0C]
    W32(c.esp + 0x4Cu, c.eax);  // 0004930B mov [esp+0x4C], eax
    W32(c.esp + 0x48u, c.esi);  // 0004930F mov [esp+0x48], esi
    c.esi = c.edx + 0x10u;  // 00049313 lea esi, [edx+0x10]
    c.eax = c.esi;  // 00049316 mov eax, esi
    c.edi = R32(c.eax);  // 00049318 mov edi, [eax]
    W32(c.esp + 0x30u, c.edi);  // 0004931A mov [esp+0x30], edi
    c.edi = R32(c.eax + 0x4u);  // 0004931E mov edi, [eax+0x04]
    W32(c.esp + 0x34u, c.edi);  // 00049321 mov [esp+0x34], edi
    c.edi = R32(c.eax + 0x8u);  // 00049325 mov edi, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 00049328 mov eax, [eax+0x0C]
    W32(c.esp + 0x3Cu, c.eax);  // 0004932B mov [esp+0x3C], eax
    W32(c.esp + 0x38u, c.edi);  // 0004932F mov [esp+0x38], edi
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 00049333 movaps xmm3, [esp+0x30]
    c.edi = c.edx + 0x20u;  // 00049338 lea edi, [edx+0x20]
    c.eax = c.edi;  // 0004933B mov eax, edi
    c.ebx = R32(c.eax);  // 0004933D mov ebx, [eax]
    W32(c.esp + 0x20u, c.ebx);  // 0004933F mov [esp+0x20], ebx
    c.ebx = R32(c.eax + 0x4u);  // 00049343 mov ebx, [eax+0x04]
    W32(c.esp + 0x24u, c.ebx);  // 00049346 mov [esp+0x24], ebx
    c.ebx = R32(c.eax + 0x8u);  // 0004934A mov ebx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 0004934D mov eax, [eax+0x0C]
    c.xmm[1] = c.xmm[0];  // 00049350 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 00049353 shufps xmm1, xmm0, 0xAA
    W32(c.esp + 0x2Cu, c.eax);  // 00049357 mov [esp+0x2C], eax
    W32(c.esp + 0x28u, c.ebx);  // 0004935B mov [esp+0x28], ebx
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 0004935F movaps xmm2, [esp+0x20]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 00049364 mulps xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 00049367 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[1]; c.xmm[1].u[2] = b.u[1]; c.xmm[1].u[3] = b.u[1]; }  // 0004936A shufps xmm1, xmm0, 0x55
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 0004936E mulps xmm3, xmm1
    c.xmm[1] = c.xmm[0];  // 00049371 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 00049374 shufps xmm1, xmm0, 0x00
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00049378 movaps xmm0, [esp+0x40]
    c.eax = c.edx;  // 0004937D mov eax, edx
    c.ebx = R32(c.eax);  // 0004937F mov ebx, [eax]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 00049381 mulps xmm0, xmm1
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 00049384 addps xmm0, xmm3
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 00049387 addps xmm0, xmm2
    W32(c.esp + 0x20u, c.ebx);  // 0004938A mov [esp+0x20], ebx
    c.ebx = R32(c.eax + 0x4u);  // 0004938E mov ebx, [eax+0x04]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00049391 movaps [esp+0x10], xmm0
    W32(c.esp + 0x24u, c.ebx);  // 00049396 mov [esp+0x24], ebx
    c.ebx = R32(c.eax + 0x8u);  // 0004939A mov ebx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 0004939D mov eax, [eax+0x0C]
    W32(c.esp + 0x2Cu, c.eax);  // 000493A0 mov [esp+0x2C], eax
    W32(c.esp + 0x28u, c.ebx);  // 000493A4 mov [esp+0x28], ebx
    c.eax = c.esi;  // 000493A8 mov eax, esi
    c.ebx = R32(c.eax);  // 000493AA mov ebx, [eax]
    W32(c.esp + 0x30u, c.ebx);  // 000493AC mov [esp+0x30], ebx
    c.ebx = R32(c.eax + 0x4u);  // 000493B0 mov ebx, [eax+0x04]
    W32(c.esp + 0x34u, c.ebx);  // 000493B3 mov [esp+0x34], ebx
    c.ebx = R32(c.eax + 0x8u);  // 000493B7 mov ebx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 000493BA mov eax, [eax+0x0C]
    W32(c.esp + 0x3Cu, c.eax);  // 000493BD mov [esp+0x3C], eax
    W32(c.esp + 0x38u, c.ebx);  // 000493C1 mov [esp+0x38], ebx
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 000493C5 movaps xmm3, [esp+0x30]
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000493CA movaps xmm0, [esp+0x50]
    c.eax = c.edi;  // 000493CF mov eax, edi
    c.ebx = R32(c.eax);  // 000493D1 mov ebx, [eax]
    W32(c.esp + 0x40u, c.ebx);  // 000493D3 mov [esp+0x40], ebx
    c.ebx = R32(c.eax + 0x4u);  // 000493D7 mov ebx, [eax+0x04]
    W32(c.esp + 0x44u, c.ebx);  // 000493DA mov [esp+0x44], ebx
    c.ebx = R32(c.eax + 0x8u);  // 000493DE mov ebx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 000493E1 mov eax, [eax+0x0C]
    W32(c.esp + 0x4Cu, c.eax);  // 000493E4 mov [esp+0x4C], eax
    W32(c.esp + 0x48u, c.ebx);  // 000493E8 mov [esp+0x48], ebx
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000493EC movaps xmm2, [esp+0x40]
    c.eax = c.edx;  // 000493F1 mov eax, edx
    c.ebx = R32(c.eax);  // 000493F3 mov ebx, [eax]
    W32(c.esp + 0x30u, c.ebx);  // 000493F5 mov [esp+0x30], ebx
    c.ebx = R32(c.eax + 0x4u);  // 000493F9 mov ebx, [eax+0x04]
    W32(c.esp + 0x34u, c.ebx);  // 000493FC mov [esp+0x34], ebx
    c.ebx = R32(c.eax + 0x8u);  // 00049400 mov ebx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 00049403 mov eax, [eax+0x0C]
    W32(c.esp + 0x3Cu, c.eax);  // 00049406 mov [esp+0x3C], eax
    W32(c.esp + 0x38u, c.ebx);  // 0004940A mov [esp+0x38], ebx
    c.eax = c.esi;  // 0004940E mov eax, esi
    c.ebx = R32(c.eax);  // 00049410 mov ebx, [eax]
    W32(c.esp + 0x40u, c.ebx);  // 00049412 mov [esp+0x40], ebx
    c.ebx = R32(c.eax + 0x4u);  // 00049416 mov ebx, [eax+0x04]
    c.xmm[1] = c.xmm[0];  // 00049419 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 0004941C shufps xmm1, xmm0, 0xAA
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 00049420 mulps xmm2, xmm1
    W32(c.esp + 0x44u, c.ebx);  // 00049423 mov [esp+0x44], ebx
    c.ebx = R32(c.eax + 0x8u);  // 00049427 mov ebx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 0004942A mov eax, [eax+0x0C]
    c.xmm[1] = c.xmm[0];  // 0004942D movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[1]; c.xmm[1].u[2] = b.u[1]; c.xmm[1].u[3] = b.u[1]; }  // 00049430 shufps xmm1, xmm0, 0x55
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 00049434 mulps xmm3, xmm1
    W32(c.esp + 0x4Cu, c.eax);  // 00049437 mov [esp+0x4C], eax
    c.xmm[1] = c.xmm[0];  // 0004943B movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 0004943E shufps xmm1, xmm0, 0x00
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00049442 movaps xmm0, [esp+0x20]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 00049447 mulps xmm0, xmm1
    W32(c.esp + 0x48u, c.ebx);  // 0004944A mov [esp+0x48], ebx
    c.eax = c.edi;  // 0004944E mov eax, edi
    c.ebx = R32(c.eax);  // 00049450 mov ebx, [eax]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 00049452 addps xmm0, xmm3
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 00049455 movaps xmm3, [esp+0x40]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 0004945A addps xmm0, xmm2
    W32(c.esp + 0x50u, c.ebx);  // 0004945D mov [esp+0x50], ebx
    c.ebx = R32(c.eax + 0x4u);  // 00049461 mov ebx, [eax+0x04]
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00049464 movaps [esp+0x20], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x60u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00049469 movaps xmm0, [esp+0x60]
    W32(c.esp + 0x54u, c.ebx);  // 0004946E mov [esp+0x54], ebx
    c.ebx = R32(c.eax + 0x8u);  // 00049472 mov ebx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 00049475 mov eax, [eax+0x0C]
    c.xmm[1] = c.xmm[0];  // 00049478 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 0004947B shufps xmm1, xmm0, 0xAA
    W32(c.esp + 0x58u, c.ebx);  // 0004947F mov [esp+0x58], ebx
    W32(c.esp + 0x5Cu, c.eax);  // 00049483 mov [esp+0x5C], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 00049487 movaps xmm2, [esp+0x50]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 0004948C mulps xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 0004948F movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[1]; c.xmm[1].u[2] = b.u[1]; c.xmm[1].u[3] = b.u[1]; }  // 00049492 shufps xmm1, xmm0, 0x55
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 00049496 mulps xmm3, xmm1
    c.xmm[1] = c.xmm[0];  // 00049499 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 0004949C shufps xmm1, xmm0, 0x00
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000494A0 movaps xmm0, [esp+0x30]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000494A5 mulps xmm0, xmm1
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 000494A8 addps xmm0, xmm3
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 000494AB addps xmm0, xmm2
    c.ebx = R32(c.esp + 0x10u);  // 000494AE mov ebx, [esp+0x10]
    c.eax = R32(c.ebp + 0x8u);  // 000494B2 mov eax, [ebp+0x08]
    W32(c.eax, c.ebx);  // 000494B5 mov [eax], ebx
    c.ebx = R32(c.esp + 0x14u);  // 000494B7 mov ebx, [esp+0x14]
    W32(c.eax + 0x4u, c.ebx);  // 000494BB mov [eax+0x04], ebx
    c.ebx = R32(c.esp + 0x18u);  // 000494BE mov ebx, [esp+0x18]
    W32(c.eax + 0x8u, c.ebx);  // 000494C2 mov [eax+0x08], ebx
    c.ebx = R32(c.esp + 0x1Cu);  // 000494C5 mov ebx, [esp+0x1C]
    W32(c.eax + 0xCu, c.ebx);  // 000494C9 mov [eax+0x0C], ebx
    c.ebx = R32(c.esp + 0x20u);  // 000494CC mov ebx, [esp+0x20]
    c.eax = c.eax + 0x10u;  // 000494D0 add eax, 0x10
    W32(c.eax, c.ebx);  // 000494D3 mov [eax], ebx
    c.ebx = R32(c.esp + 0x24u);  // 000494D5 mov ebx, [esp+0x24]
    W32(c.eax + 0x4u, c.ebx);  // 000494D9 mov [eax+0x04], ebx
    c.ebx = R32(c.esp + 0x28u);  // 000494DC mov ebx, [esp+0x28]
    W32(c.eax + 0x8u, c.ebx);  // 000494E0 mov [eax+0x08], ebx
    c.ebx = R32(c.esp + 0x2Cu);  // 000494E3 mov ebx, [esp+0x2C]
    W32(c.eax + 0xCu, c.ebx);  // 000494E7 mov [eax+0x0C], ebx
    c.eax = R32(c.ebp + 0x8u);  // 000494EA mov eax, [ebp+0x08]
    c.eax = c.eax + 0x20u;  // 000494ED add eax, 0x20
    { uint32_t ea = (uint32_t)(c.esp + 0x60u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000494F0 movaps [esp+0x60], xmm0
    c.ebx = R32(c.esp + 0x60u);  // 000494F5 mov ebx, [esp+0x60]
    W32(c.eax, c.ebx);  // 000494F9 mov [eax], ebx
    c.ebx = R32(c.esp + 0x64u);  // 000494FB mov ebx, [esp+0x64]
    W32(c.eax + 0x4u, c.ebx);  // 000494FF mov [eax+0x04], ebx
    c.ebx = R32(c.esp + 0x68u);  // 00049502 mov ebx, [esp+0x68]
    W32(c.eax + 0x8u, c.ebx);  // 00049506 mov [eax+0x08], ebx
    c.ebx = R32(c.esp + 0x6Cu);  // 00049509 mov ebx, [esp+0x6C]
    W32(c.eax + 0xCu, c.ebx);  // 0004950D mov [eax+0x0C], ebx
    c.eax = c.edx;  // 00049510 mov eax, edx
    c.ebx = R32(c.eax);  // 00049512 mov ebx, [eax]
    { uint32_t ea = (uint32_t)(c.ecx + 0x30u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00049514 movaps xmm0, [ecx+0x30]
    W32(c.esp + 0x40u, c.ebx);  // 00049518 mov [esp+0x40], ebx
    c.ebx = R32(c.eax + 0x4u);  // 0004951C mov ebx, [eax+0x04]
    W32(c.esp + 0x44u, c.ebx);  // 0004951F mov [esp+0x44], ebx
    c.ebx = R32(c.eax + 0x8u);  // 00049523 mov ebx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 00049526 mov eax, [eax+0x0C]
    W32(c.esp + 0x4Cu, c.eax);  // 00049529 mov [esp+0x4C], eax
    c.eax = R32(c.esi);  // 0004952D mov eax, [esi]
    W32(c.esp + 0x50u, c.eax);  // 0004952F mov [esp+0x50], eax
    c.eax = R32(c.esi + 0x4u);  // 00049533 mov eax, [esi+0x04]
    W32(c.esp + 0x54u, c.eax);  // 00049536 mov [esp+0x54], eax
    c.eax = R32(c.esi + 0x8u);  // 0004953A mov eax, [esi+0x08]
    W32(c.esp + 0x58u, c.eax);  // 0004953D mov [esp+0x58], eax
    c.eax = R32(c.esi + 0xCu);  // 00049541 mov eax, [esi+0x0C]
    W32(c.esp + 0x5Cu, c.eax);  // 00049544 mov [esp+0x5C], eax
    c.eax = R32(c.edi);  // 00049548 mov eax, [edi]
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 0004954A movaps xmm3, [esp+0x50]
    W32(c.esp + 0x60u, c.eax);  // 0004954F mov [esp+0x60], eax
    c.eax = R32(c.edi + 0x4u);  // 00049553 mov eax, [edi+0x04]
    W32(c.esp + 0x64u, c.eax);  // 00049556 mov [esp+0x64], eax
    c.eax = R32(c.edi + 0x8u);  // 0004955A mov eax, [edi+0x08]
    W32(c.esp + 0x68u, c.eax);  // 0004955D mov [esp+0x68], eax
    c.eax = R32(c.edi + 0xCu);  // 00049561 mov eax, [edi+0x0C]
    W32(c.esp + 0x6Cu, c.eax);  // 00049564 mov [esp+0x6C], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x60u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 00049568 movaps xmm2, [esp+0x60]
    c.edx = c.edx + 0x30u;  // 0004956D add edx, 0x30
    c.eax = R32(c.edx);  // 00049570 mov eax, [edx]
    W32(c.esp + 0x30u, c.eax);  // 00049572 mov [esp+0x30], eax
    c.eax = R32(c.edx + 0x4u);  // 00049576 mov eax, [edx+0x04]
    c.xmm[1] = c.xmm[0];  // 00049579 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 0004957C shufps xmm1, xmm0, 0xAA
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 00049580 mulps xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 00049583 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[1]; c.xmm[1].u[2] = b.u[1]; c.xmm[1].u[3] = b.u[1]; }  // 00049586 shufps xmm1, xmm0, 0x55
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 0004958A mulps xmm3, xmm1
    W32(c.esp + 0x34u, c.eax);  // 0004958D mov [esp+0x34], eax
    c.eax = R32(c.edx + 0x8u);  // 00049591 mov eax, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 00049594 mov edx, [edx+0x0C]
    c.xmm[1] = c.xmm[0];  // 00049597 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 0004959A shufps xmm1, xmm0, 0x00
    W32(c.esp + 0x48u, c.ebx);  // 0004959E mov [esp+0x48], ebx
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000495A2 movaps xmm0, [esp+0x40]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000495A7 mulps xmm0, xmm1
    W32(c.esp + 0x38u, c.eax);  // 000495AA mov [esp+0x38], eax
    c.eax = R32(c.ebp + 0x8u);  // 000495AE mov eax, [ebp+0x08]
    W32(c.esp + 0x3Cu, c.edx);  // 000495B1 mov [esp+0x3C], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000495B5 movaps xmm1, [esp+0x30]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 000495BA addps xmm1, xmm0
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 000495BD addps xmm1, xmm3
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 000495C0 addps xmm1, xmm2
    c.edi = Pop(c);  // 000495C3 pop edi
    c.esi = Pop(c);  // 000495C4 pop esi
    { uint32_t ea = (uint32_t)(c.eax + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000495C5 movups [eax+0x30], xmm1
    c.ebx = Pop(c);  // 000495C9 pop ebx
    c.esp = c.ebp;  // 000495CA mov esp, ebp
    c.ebp = Pop(c);  // 000495CC pop ebp
    return Ret(c, 0x4);  // 000495CD ret 0x04
}
}  // namespace
}  // namespace

using namespace decomp;
DECOMP_FUNC(00049280) { nglNode_GetWorldViewRotation(ctx); }

// ---- from ngl_lights.cpp ----
// NGL's lights and light sets: a projector added to the current light set, a mesh's light set chosen and its lights
// near the mesh gathered, a simple instance's record added, and a projector's six box planes built, decompiled.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// A light set (the current one at 0x00902e44) keeps eight lists, one per light group, each a list of lights linked
// through the light's own word for that group (+0 .. +0x1c) and ending at the set itself; +0x20 starts the list of the
// lights a mesh uses, linked through +0x20, and +0x30 .. +0x4c start the projector lists. A light has its kind at
// +0x28 (0 a point light, 1 a directional one) and its data at +0x2c (a point light's centre, +0x24 its radius).
namespace decomp {

// cdSimpleInstance_AddInstance: a record (0x80 bytes) put last on a simple instance list (ecx: +0xc the count, +0x10
// the records): the matrix's 16 words, its third row replaced by the cross product of the first two (the game's
// shuffled SSE form), +0x40 the scale, +0x50 the colour, +0x60 the frame's first row and +0x70 its last row plus its
// second and third rows times 0x83ec24
void cdSimpleInstance_AddInstance(uint32_t list, uint32_t m, float scale, uint32_t color, uint32_t frame) {
    const uint32_t rec = (at<uint32_t>(list, 0xC) << 7) + at<uint32_t>(list, 0x10);
    for (uint32_t i = 0; i < 16; i++) at<uint32_t>(rec, i * 4) = at<uint32_t>(m, i * 4);
    float a[4], b[4];
    for (uint32_t i = 0; i < 4; i++) a[i] = at<float>(m, i * 4), b[i] = at<float>(m, 0x10 + i * 4);
    static constexpr int kShuf[4] = {1, 2, 0, 3};  // shufps 0xc9
    float c[4];
    for (int i = 0; i < 4; i++) {
        const float p = a[kShuf[i]] * b[i];
        const float q = a[i] * b[kShuf[i]];
        c[i] = q - p;
    }
    for (int i = 0; i < 4; i++) at<float>(rec, 0x20 + i * 4) = c[kShuf[i]];
    at<float>(rec, 0x40) = scale;
    for (uint32_t i = 0; i < 4; i++) at<uint32_t>(rec, 0x50 + i * 4) = at<uint32_t>(color, i * 4);
    for (uint32_t i = 0; i < 4; i++) at<uint32_t>(rec, 0x60 + i * 4) = at<uint32_t>(frame, i * 4);
    for (uint32_t i = 0; i < 4; i++) at<uint32_t>(rec, 0x70 + i * 4) = at<uint32_t>(frame, 0x30 + i * 4);
    const float k = g(0x0083EC24);
    for (uint32_t i = 0; i < 4; i++) {
        const float t = at<float>(frame, 0x20 + i * 4) * k;
        at<float>(rec, 0x70 + i * 4) = at<float>(rec, 0x70 + i * 4) + t;
    }
    for (uint32_t i = 0; i < 4; i++) {
        const float t = at<float>(frame, 0x10 + i * 4) * k;
        at<float>(rec, 0x70 + i * 4) = at<float>(rec, 0x70 + i * 4) + t;
    }
    at<uint32_t>(list, 0xC) += 1;
}
}  // namespace

// cdSimpleInstance_AddInstance (ecx the list; matrix, scale, colour, frame; ret 0x10): eax the list
DECOMP_FUNC(000463C0) {
    decomp::cdSimpleInstance_AddInstance(ctx.ecx, decomp::Arg(ctx, 0), decomp::ArgF(ctx, 1), decomp::Arg(ctx, 2),
                                         decomp::Arg(ctx, 3));
    ctx.eax = ctx.ecx;
    ctx.esp += 4 + 0x10;
}

// ---- from ngl_shader_reg.cpp ----
// The material shaders' (cdGun, cdGlass, cdWorld, cdSky ...) small set-up functions, one copy for each shader class:
// the creator that puts the class's vtable in place, the start-up registration of the class's name with its creator
// in the shader factory map, the Init that makes the class's single instance, and the Register that gives the shader
// its id, its name in the shader map and its shader constants. The copies differ only in their class's vtable, name,
// globals and their own return addresses, so one function per kind takes those, and the DECOMP_FUNC lines at the
// bottom are the table of copies.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction: registers, pushes, the game's return addresses (each copy's start plus the
// same offsets) and its stack frames as in its code.
namespace decomp {
namespace {
using namespace regs;

constexpr uint32_t kShaderFactoryMap = 0x00902AD4;  // class name -> creator
constexpr uint32_t kShaderMap = 0x00902AC0;         // shader name -> shader
constexpr uint32_t kShaderList = 0x00909904;        // every shader instance, linked through +4
constexpr uint32_t kShaderBaseVtable = 0x007B3EC0;
constexpr uint32_t kShaderNextId = 0x009028EC;
constexpr uint32_t kMapInsert = 0x00093C70;       // thiscall (key, value), ret 8
constexpr uint32_t kNameCtor = 0x00011060;        // the name object made from a C string (thiscall, ret 4)
constexpr uint32_t kAlloc = 0x00042C10;           // the heap allocation (cdecl (size))
constexpr uint32_t kSetVertexConst = 0x000761F0;  // cdecl (slot, name, value)
constexpr uint32_t kSetPixelConst = 0x00076210;   // cdecl (slot, value)

// cdX creator (p): the class's vtable put at p when p is not null
void cd_Construct(X86Context& c, uint32_t, uint32_t vtable) {
    c.eax = R32(c.esp + 4);
    if (c.eax != 0) W32(c.eax, vtable);
    Ret(c);
}

// the class name registration run at start up: the name object made in a 0x20-byte stack frame, and (name, creator)
// put in the shader factory map
void cd_RegisterName(X86Context& c, uint32_t start, uint32_t name, uint32_t creator) {
    c.esp -= 0x20;
    Push(c, name);
    c.ecx = c.esp + 4;
    CallAt(c, kNameCtor, start + 0x11);
    Push(c, creator);
    c.eax = c.esp + 4;
    Push(c, c.eax);
    c.ecx = kShaderFactoryMap;
    CallAt(c, kMapInsert, start + 0x25);
    c.esp += 0x20;
    Ret(c);
}

// cdX_Init: the class's instance allocated (12 bytes), linked at the head of the shader list with the base vtable,
// then given its own, its bit cleared in the shader flags, and stored in its global (0 when the allocation fails)
void cd_Init(X86Context& c, uint32_t start, uint32_t vtable, uint32_t flags, uint32_t mask, uint32_t global) {
    Push(c, 0xC);
    CallAt(c, kAlloc, start + 7);
    c.esp += 4;
    if (c.eax == 0) {
        W32(global, 0);
        Ret(c);
        return;
    }
    W32(c.eax, kShaderBaseVtable);
    c.ecx = R32(kShaderList);
    W32(c.eax + 4, c.ecx);
    W32(kShaderList, c.eax);
    W32(c.eax, vtable);
    W8(flags, uint8_t(R8(flags) & mask));
    W32(global, c.eax);
    Ret(c);
}

// cdX_Register (this): its id (+8) the next shader id, its name (vtable +4, twice: into a 0x20-byte stack frame, then
// for the map) put in the shader map, then its shader constants set: one vertex constant (slot p[2], name p[1], value
// [p[0]]) and one or two pixel constants (slot p[4], value [p[3]]; slot p[6], value [p[5]])
void cd_Register(X86Context& c, uint32_t start, const uint32_t* p, bool three) {
    c.eax = R32(kShaderNextId);
    c.esp -= 0x20;
    Push(c, c.esi);
    c.esi = c.ecx;
    W32(c.esi + 8, c.eax);
    c.edx = R32(kShaderNextId);
    c.edx += 1;
    c.eax = c.esp + 4;
    W32(kShaderNextId, c.edx);
    c.edx = R32(c.esi);
    Push(c, c.eax);
    CallAt(c, R32(c.edx + 4), start + 0x25);
    c.edx = R32(c.esi);
    Push(c, c.esi);
    c.eax = c.esp + 8;
    Push(c, c.eax);
    c.ecx = c.esi;
    CallAt(c, R32(c.edx + 4), start + 0x32);
    Push(c, c.eax);
    c.ecx = kShaderMap;
    CallAt(c, kMapInsert, start + 0x3D);
    c.ecx = R32(p[0]);
    Push(c, c.ecx);
    Push(c, p[1]);
    Push(c, p[2]);
    CallAt(c, kSetVertexConst, start + 0x53);
    c.edx = R32(p[3]);
    Push(c, c.edx);
    Push(c, p[4]);
    CallAt(c, kSetPixelConst, start + 0x64);
    if (three) {
        c.eax = R32(p[5]);
        Push(c, c.eax);
        Push(c, p[6]);
        CallAt(c, kSetPixelConst, start + 0x74);
        c.esp += 0x1C;
    } else {
        c.esp += 0x14;
    }
    c.esi = Pop(c);
    c.esp += 0x20;
    Ret(c);
}
void cd_Register2(X86Context& c, uint32_t start, std::initializer_list<uint32_t> p) { cd_Register(c, start, p.begin(), false); }
void cd_Register3(X86Context& c, uint32_t start, std::initializer_list<uint32_t> p) { cd_Register(c, start, p.begin(), true); }
}  // namespace
}  // namespace

using namespace decomp;

// the copies: start, then the class's vtable, name, creator, globals and constants
DECOMP_FUNC(00046900) { cd_Register2(ctx, 0x00046900, {0x008996E4, 0x00897AD0, 0x00901F88, 0x008997D8, 0x00901F90}); }  // cdDebug_Register
DECOMP_FUNC(00047230) { cd_Register2(ctx, 0x00047230, {0x008998D4, 0x00897C00, 0x00901F98, 0x008999C8, 0x00901FA0}); }  // ShaderPCUV_Register
DECOMP_FUNC(00047A50) { cd_Register3(ctx, 0x00047A50, {0x00899B44, 0x00897D30, 0x00901FAC, 0x00899C38, 0x00901FB4, 0x00899D30, 0x00901FA8}); }  // cdGunSight_Register
DECOMP_FUNC(00047AD0) { cd_Init(ctx, 0x00047AD0, 0x007B43EC, 0x00901E8D, 0x000000FD, 0x00901ED4); }  // cdGunSight_Init
DECOMP_FUNC(00047D70) { cd_Construct(ctx, 0x00047D70, 0x007B441C); }  // cdGunSight_Draw
DECOMP_FUNC(00047D80) { cd_RegisterName(ctx, 0x00047D80, 0x007B4410, 0x00047D70); }  // cdGunSight_Draw
DECOMP_FUNC(00048260) { cd_Register3(ctx, 0x00048260, {0x00899EB4, 0x00897E70, 0x00901FC0, 0x00899FA8, 0x00901FBC, 0x0089A0A0, 0x00901FC8}); }  // cdGun_Register
DECOMP_FUNC(000482E0) { cd_Init(ctx, 0x000482E0, 0x007B46C8, 0x00901E8D, 0x000000FE, 0x00901EDC); }  // cdGun_Init
DECOMP_FUNC(00048590) { cd_RegisterName(ctx, 0x00048590, 0x007B46EC, 0x00048580); }  // cdGun_Draw
DECOMP_FUNC(00048990) { cd_Init(ctx, 0x00048990, 0x007B4990, 0x00901E8C, 0x000000BF, 0x00901EE4); }  // cdGlass_Init
DECOMP_FUNC(000489D0) { cd_Construct(ctx, 0x000489D0, 0x007B49C4); }  // cdGlass_Init
DECOMP_FUNC(000489E0) { cd_RegisterName(ctx, 0x000489E0, 0x007B49B4, 0x000489D0); }  // cdGlass_Init
DECOMP_FUNC(00049BF0) { cd_Init(ctx, 0x00049BF0, 0x007B4C78, 0x00901E8E, 0x000000FE, 0x00901EEC); }  // cdSimpleAlpha_Init
DECOMP_FUNC(0004A860) { cd_Construct(ctx, 0x0004A860, 0x007B4CAC); }  // cdSimpleAlpha_AddToList
DECOMP_FUNC(0004A870) { cd_RegisterName(ctx, 0x0004A870, 0x007B4C9C, 0x0004A860); }  // cdSimpleAlpha_AddToList
DECOMP_FUNC(0004ACA0) { cd_Register3(ctx, 0x0004ACA0, {0x0089B2A4, 0x00898230, 0x00902024, 0x0089B398, 0x00902030, 0x0089B490, 0x0090202C}); }  // cdPropeller_Register
DECOMP_FUNC(0004AD20) { cd_Init(ctx, 0x0004AD20, 0x007B4F58, 0x00901E8D, 0x000000BF, 0x00901EF4); }  // cdPropeller_Init
DECOMP_FUNC(0004B080) { cd_Construct(ctx, 0x0004B080, 0x007B4F88); }  // cdPropeller_AddToList
DECOMP_FUNC(0004B090) { cd_RegisterName(ctx, 0x0004B090, 0x007B4F7C, 0x0004B080); }  // cdPropeller_AddToList
DECOMP_FUNC(0004B4A0) { cd_Register3(ctx, 0x0004B4A0, {0x0089B594, 0x00898370, 0x00902040, 0x0089B688, 0x0090203C, 0x0089B780, 0x00902038}); }  // cdDecal_Register
DECOMP_FUNC(0004B520) { cd_Init(ctx, 0x0004B520, 0x007B5228, 0x00901E8C, 0x000000EF, 0x00901F00); }  // cdDecal_Init
DECOMP_FUNC(0004B840) { cd_Construct(ctx, 0x0004B840, 0x007B5254); }  // cdDecal_Draw
DECOMP_FUNC(0004B850) { cd_RegisterName(ctx, 0x0004B850, 0x007B524C, 0x0004B840); }  // cdDecal_Draw
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
static void Func_0004BC40(X86Context& c) {
    c.eax = R32(0x9028ECu);  // 0004BC40 mov eax, [0x009028EC]
    c.esp = c.esp - 0x20u;  // 0004BC45 sub esp, 0x20
    Push(c, c.esi);  // 0004BC48 push esi
    c.esi = c.ecx;  // 0004BC49 mov esi, ecx
    W32(c.esi + 0x8u, c.eax);  // 0004BC4B mov [esi+0x08], eax
    c.edx = R32(0x9028ECu);  // 0004BC4E mov edx, [0x009028EC]
    c.edx = c.edx + 1u;  // 0004BC54 inc edx
    c.eax = c.esp + 0x4u;  // 0004BC55 lea eax, [esp+0x04]
    W32(0x9028ECu, c.edx);  // 0004BC59 mov [0x009028EC], edx
    c.edx = R32(c.esi);  // 0004BC5F mov edx, [esi]
    Push(c, c.eax);  // 0004BC61 push eax
    CallAt(c, R32(c.edx + 0x4u), 0x0004BC65);  // 0004BC62 call [edx+0x04]
    c.edx = R32(c.esi);  // 0004BC65 mov edx, [esi]
    Push(c, c.esi);  // 0004BC67 push esi
    c.eax = c.esp + 0x8u;  // 0004BC68 lea eax, [esp+0x08]
    Push(c, c.eax);  // 0004BC6C push eax
    c.ecx = c.esi;  // 0004BC6D mov ecx, esi
    CallAt(c, R32(c.edx + 0x4u), 0x0004BC72);  // 0004BC6F call [edx+0x04]
    Push(c, c.eax);  // 0004BC72 push eax
    c.ecx = 0x902AC0u;  // 0004BC73 mov ecx, 0x902AC0
    CallAt(c, 0x00093C70, 0x0004BC7D);  // 0004BC78 call 0x00093C70
    c.ecx = R32(0x89BAA4u);  // 0004BC7D mov ecx, [0x0089BAA4]
    Push(c, c.ecx);  // 0004BC83 push ecx
    Push(c, 0x8984B0u);  // 0004BC84 push 0x8984B0
    Push(c, 0x902054u);  // 0004BC89 push 0x902054
    CallAt(c, 0x000761F0, 0x0004BC93);  // 0004BC8E call 0x000761F0
    c.edx = R32(0x89BB98u);  // 0004BC93 mov edx, [0x0089BB98]
    Push(c, c.edx);  // 0004BC99 push edx
    Push(c, 0x90204Cu);  // 0004BC9A push 0x90204C
    CallAt(c, 0x00076210, 0x0004BCA4);  // 0004BC9F call 0x00076210
    c.eax = R32(0x89BC90u);  // 0004BCA4 mov eax, [0x0089BC90]
    Push(c, c.eax);  // 0004BCA9 push eax
    Push(c, 0x902050u);  // 0004BCAA push 0x902050
    CallAt(c, 0x00076210, 0x0004BCB4);  // 0004BCAF call 0x00076210
    c.esp = c.esp + 0x1Cu;  // 0004BCB4 add esp, 0x1C
    c.esi = Pop(c);  // 0004BCB7 pop esi
    c.esp = c.esp + 0x20u;  // 0004BCB8 add esp, 0x20
    return Ret(c);  // 0004BCBB ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0004BC40) { decomp::exact::Func_0004BC40(ctx); }
namespace decomp::exact {
static void Func_0004BCC0(X86Context& c) {
    Push(c, 0xCu);  // 0004BCC0 push 0x0C
    CallAt(c, 0x00042C10, 0x0004BCC7);  // 0004BCC2 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 0004BCC7 add esp, 0x04
    if (c.eax != 0) {  // 0004BCCC jz 0x0004BCF5
        W32(c.eax, 0x7B3EC0u);  // 0004BCCE mov dword ptr [eax], 0x7B3EC0
        c.ecx = R32(0x909904u);  // 0004BCD4 mov ecx, [0x00909904]
        W32(c.eax + 0x4u, c.ecx);  // 0004BCDA mov [eax+0x04], ecx
        W32(0x909904u, c.eax);  // 0004BCDD mov [0x00909904], eax
        W32(c.eax, 0x7B54F8u);  // 0004BCE2 mov dword ptr [eax], 0x7B54F8
        W8(0x901E8Cu, uint8_t(uint32_t(R8(0x901E8Cu)) & 0xFBu));  // 0004BCE8 and byte ptr [0x00901E8C], 0xFB
        W32(0x901F08u, c.eax);  // 0004BCEF mov [0x00901F08], eax
        return Ret(c);  // 0004BCF4 ret
    }
    W32(0x901F08u, 0x0u);  // 0004BCF5 mov dword ptr [0x00901F08], 0x00
    return Ret(c);  // 0004BCFF ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0004BCC0) { decomp::exact::Func_0004BCC0(ctx); }
namespace decomp::exact {
static void Func_0004BF60(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0004BF60 mov eax, [esp+0x04]
    if (c.eax != 0) {  // 0004BF66 jz 0x0004BF6E
        W32(c.eax, 0x7B551Cu);  // 0004BF68 mov dword ptr [eax], 0x7B551C
    }
    return Ret(c);  // 0004BF6E ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0004BF60) { decomp::exact::Func_0004BF60(ctx); }
namespace decomp::exact {
static void Func_0004BF70(X86Context& c) {
    c.esp = c.esp - 0x20u;  // 0004BF70 sub esp, 0x20
    Push(c, 0x8329A0u);  // 0004BF73 push 0x8329A0
    c.ecx = c.esp + 0x4u;  // 0004BF78 lea ecx, [esp+0x04]
    CallAt(c, 0x00011060, 0x0004BF81);  // 0004BF7C call 0x00011060
    Push(c, 0x4BF60u);  // 0004BF81 push 0x4BF60
    c.eax = c.esp + 0x4u;  // 0004BF86 lea eax, [esp+0x04]
    Push(c, c.eax);  // 0004BF8A push eax
    c.ecx = 0x902AD4u;  // 0004BF8B mov ecx, 0x902AD4
    CallAt(c, 0x00093C70, 0x0004BF95);  // 0004BF90 call 0x00093C70
    c.esp = c.esp + 0x20u;  // 0004BF95 add esp, 0x20
    return Ret(c);  // 0004BF98 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0004BF70) { decomp::exact::Func_0004BF70(ctx); }
namespace decomp::exact {
static void Func_0004C410(X86Context& c) {
    Push(c, 0xCu);  // 0004C410 push 0x0C
    CallAt(c, 0x00042C10, 0x0004C417);  // 0004C412 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 0004C417 add esp, 0x04
    if (c.eax != 0) {  // 0004C41C jz 0x0004C445
        W32(c.eax, 0x7B3EC0u);  // 0004C41E mov dword ptr [eax], 0x7B3EC0
        c.ecx = R32(0x909904u);  // 0004C424 mov ecx, [0x00909904]
        W32(c.eax + 0x4u, c.ecx);  // 0004C42A mov [eax+0x04], ecx
        W32(0x909904u, c.eax);  // 0004C42D mov [0x00909904], eax
        W32(c.eax, 0x7B57C8u);  // 0004C432 mov dword ptr [eax], 0x7B57C8
        W8(0x901E8Du, uint8_t(uint32_t(R8(0x901E8Du)) & 0xDFu));  // 0004C438 and byte ptr [0x00901E8D], 0xDF
        W32(0x901F10u, c.eax);  // 0004C43F mov [0x00901F10], eax
        return Ret(c);  // 0004C444 ret
    }
    W32(0x901F10u, 0x0u);  // 0004C445 mov dword ptr [0x00901F10], 0x00
    return Ret(c);  // 0004C44F ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0004C410) { decomp::exact::Func_0004C410(ctx); }
namespace decomp::exact {
static void Func_0004C690(X86Context& c) {
    c.esp = c.esp - 0x20u;  // 0004C690 sub esp, 0x20
    Push(c, 0x7B57ECu);  // 0004C693 push 0x7B57EC
    c.ecx = c.esp + 0x4u;  // 0004C698 lea ecx, [esp+0x04]
    CallAt(c, 0x00011060, 0x0004C6A1);  // 0004C69C call 0x00011060
    Push(c, 0x4C680u);  // 0004C6A1 push 0x4C680
    c.eax = c.esp + 0x4u;  // 0004C6A6 lea eax, [esp+0x04]
    Push(c, c.eax);  // 0004C6AA push eax
    c.ecx = 0x902AD4u;  // 0004C6AB mov ecx, 0x902AD4
    CallAt(c, 0x00093C70, 0x0004C6B5);  // 0004C6B0 call 0x00093C70
    c.esp = c.esp + 0x20u;  // 0004C6B5 add esp, 0x20
    return Ret(c);  // 0004C6B8 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0004C690) { decomp::exact::Func_0004C690(ctx); }
namespace decomp::exact {
static void Func_0004CAF0(X86Context& c) {
    c.eax = R32(0x9028ECu);  // 0004CAF0 mov eax, [0x009028EC]
    c.esp = c.esp - 0x20u;  // 0004CAF5 sub esp, 0x20
    Push(c, c.esi);  // 0004CAF8 push esi
    c.esi = c.ecx;  // 0004CAF9 mov esi, ecx
    W32(c.esi + 0x8u, c.eax);  // 0004CAFB mov [esi+0x08], eax
    c.edx = R32(0x9028ECu);  // 0004CAFE mov edx, [0x009028EC]
    c.edx = c.edx + 1u;  // 0004CB04 inc edx
    c.eax = c.esp + 0x4u;  // 0004CB05 lea eax, [esp+0x04]
    W32(0x9028ECu, c.edx);  // 0004CB09 mov [0x009028EC], edx
    c.edx = R32(c.esi);  // 0004CB0F mov edx, [esi]
    Push(c, c.eax);  // 0004CB11 push eax
    CallAt(c, R32(c.edx + 0x4u), 0x0004CB15);  // 0004CB12 call [edx+0x04]
    c.edx = R32(c.esi);  // 0004CB15 mov edx, [esi]
    Push(c, c.esi);  // 0004CB17 push esi
    c.eax = c.esp + 0x8u;  // 0004CB18 lea eax, [esp+0x08]
    Push(c, c.eax);  // 0004CB1C push eax
    c.ecx = c.esi;  // 0004CB1D mov ecx, esi
    CallAt(c, R32(c.edx + 0x4u), 0x0004CB22);  // 0004CB1F call [edx+0x04]
    Push(c, c.eax);  // 0004CB22 push eax
    c.ecx = 0x902AC0u;  // 0004CB23 mov ecx, 0x902AC0
    CallAt(c, 0x00093C70, 0x0004CB2D);  // 0004CB28 call 0x00093C70
    c.ecx = R32(0x89C2A4u);  // 0004CB2D mov ecx, [0x0089C2A4]
    Push(c, c.ecx);  // 0004CB33 push ecx
    Push(c, 0x898730u);  // 0004CB34 push 0x898730
    Push(c, 0x902080u);  // 0004CB39 push 0x902080
    CallAt(c, 0x000761F0, 0x0004CB43);  // 0004CB3E call 0x000761F0
    c.edx = R32(0x89C398u);  // 0004CB43 mov edx, [0x0089C398]
    Push(c, c.edx);  // 0004CB49 push edx
    Push(c, 0x902078u);  // 0004CB4A push 0x902078
    CallAt(c, 0x00076210, 0x0004CB54);  // 0004CB4F call 0x00076210
    c.eax = R32(0x89C490u);  // 0004CB54 mov eax, [0x0089C490]
    Push(c, c.eax);  // 0004CB59 push eax
    Push(c, 0x90207Cu);  // 0004CB5A push 0x90207C
    CallAt(c, 0x00076210, 0x0004CB64);  // 0004CB5F call 0x00076210
    c.esp = c.esp + 0x1Cu;  // 0004CB64 add esp, 0x1C
    c.esi = Pop(c);  // 0004CB67 pop esi
    c.esp = c.esp + 0x20u;  // 0004CB68 add esp, 0x20
    return Ret(c);  // 0004CB6B ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0004CAF0) { decomp::exact::Func_0004CAF0(ctx); }
namespace decomp::exact {
static void Func_0004CB70(X86Context& c) {
    Push(c, 0xCu);  // 0004CB70 push 0x0C
    CallAt(c, 0x00042C10, 0x0004CB77);  // 0004CB72 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 0004CB77 add esp, 0x04
    if (c.eax != 0) {  // 0004CB7C jz 0x0004CBA5
        W32(c.eax, 0x7B3EC0u);  // 0004CB7E mov dword ptr [eax], 0x7B3EC0
        c.ecx = R32(0x909904u);  // 0004CB84 mov ecx, [0x00909904]
        W32(c.eax + 0x4u, c.ecx);  // 0004CB8A mov [eax+0x04], ecx
        W32(0x909904u, c.eax);  // 0004CB8D mov [0x00909904], eax
        W32(c.eax, 0x7B5A98u);  // 0004CB92 mov dword ptr [eax], 0x7B5A98
        W8(0x901E8Cu, uint8_t(uint32_t(R8(0x901E8Cu)) & 0xFEu));  // 0004CB98 and byte ptr [0x00901E8C], 0xFE
        W32(0x901F18u, c.eax);  // 0004CB9F mov [0x00901F18], eax
        return Ret(c);  // 0004CBA4 ret
    }
    W32(0x901F18u, 0x0u);  // 0004CBA5 mov dword ptr [0x00901F18], 0x00
    return Ret(c);  // 0004CBAF ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0004CB70) { decomp::exact::Func_0004CB70(ctx); }
namespace decomp::exact {
static void Func_0004CBC0(X86Context& c) {
    c.esp = c.esp - 0x20u;  // 0004CBC0 sub esp, 0x20
    Push(c, 0x7B5ABCu);  // 0004CBC3 push 0x7B5ABC
    c.ecx = c.esp + 0x4u;  // 0004CBC8 lea ecx, [esp+0x04]
    CallAt(c, 0x00011060, 0x0004CBD1);  // 0004CBCC call 0x00011060
    Push(c, 0x4CBB0u);  // 0004CBD1 push 0x4CBB0
    c.eax = c.esp + 0x4u;  // 0004CBD6 lea eax, [esp+0x04]
    Push(c, c.eax);  // 0004CBDA push eax
    c.ecx = 0x902AD4u;  // 0004CBDB mov ecx, 0x902AD4
    CallAt(c, 0x00093C70, 0x0004CBE5);  // 0004CBE0 call 0x00093C70
    c.esp = c.esp + 0x20u;  // 0004CBE5 add esp, 0x20
    return Ret(c);  // 0004CBE8 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0004CBC0) { decomp::exact::Func_0004CBC0(ctx); }
namespace decomp::exact {
static void Func_0004D400(X86Context& c) {
    c.eax = R32(0x9028ECu);  // 0004D400 mov eax, [0x009028EC]
    c.esp = c.esp - 0x20u;  // 0004D405 sub esp, 0x20
    Push(c, c.esi);  // 0004D408 push esi
    c.esi = c.ecx;  // 0004D409 mov esi, ecx
    W32(c.esi + 0x8u, c.eax);  // 0004D40B mov [esi+0x08], eax
    c.edx = R32(0x9028ECu);  // 0004D40E mov edx, [0x009028EC]
    c.edx = c.edx + 1u;  // 0004D414 inc edx
    c.eax = c.esp + 0x4u;  // 0004D415 lea eax, [esp+0x04]
    W32(0x9028ECu, c.edx);  // 0004D419 mov [0x009028EC], edx
    c.edx = R32(c.esi);  // 0004D41F mov edx, [esi]
    Push(c, c.eax);  // 0004D421 push eax
    CallAt(c, R32(c.edx + 0x4u), 0x0004D425);  // 0004D422 call [edx+0x04]
    c.edx = R32(c.esi);  // 0004D425 mov edx, [esi]
    Push(c, c.esi);  // 0004D427 push esi
    c.eax = c.esp + 0x8u;  // 0004D428 lea eax, [esp+0x08]
    Push(c, c.eax);  // 0004D42C push eax
    c.ecx = c.esi;  // 0004D42D mov ecx, esi
    CallAt(c, R32(c.edx + 0x4u), 0x0004D432);  // 0004D42F call [edx+0x04]
    Push(c, c.eax);  // 0004D432 push eax
    c.ecx = 0x902AC0u;  // 0004D433 mov ecx, 0x902AC0
    CallAt(c, 0x00093C70, 0x0004D43D);  // 0004D438 call 0x00093C70
    c.ecx = R32(0x89C624u);  // 0004D43D mov ecx, [0x0089C624]
    Push(c, c.ecx);  // 0004D443 push ecx
    Push(c, 0x898870u);  // 0004D444 push 0x898870
    Push(c, 0x902090u);  // 0004D449 push 0x902090
    CallAt(c, 0x000761F0, 0x0004D453);  // 0004D44E call 0x000761F0
    c.edx = R32(0x89C718u);  // 0004D453 mov edx, [0x0089C718]
    Push(c, c.edx);  // 0004D459 push edx
    Push(c, 0x90208Cu);  // 0004D45A push 0x90208C
    CallAt(c, 0x00076210, 0x0004D464);  // 0004D45F call 0x00076210
    c.eax = R32(0x89C810u);  // 0004D464 mov eax, [0x0089C810]
    Push(c, c.eax);  // 0004D469 push eax
    Push(c, 0x902098u);  // 0004D46A push 0x902098
    CallAt(c, 0x00076210, 0x0004D474);  // 0004D46F call 0x00076210
    c.esp = c.esp + 0x1Cu;  // 0004D474 add esp, 0x1C
    c.esi = Pop(c);  // 0004D477 pop esi
    c.esp = c.esp + 0x20u;  // 0004D478 add esp, 0x20
    return Ret(c);  // 0004D47B ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0004D400) { decomp::exact::Func_0004D400(ctx); }
namespace decomp::exact {
static void Func_0004D520(X86Context& c) {
    Push(c, 0xCu);  // 0004D520 push 0x0C
    CallAt(c, 0x00042C10, 0x0004D527);  // 0004D522 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 0004D527 add esp, 0x04
    if (c.eax != 0) {  // 0004D52C jz 0x0004D555
        W32(c.eax, 0x7B3EC0u);  // 0004D52E mov dword ptr [eax], 0x7B3EC0
        c.ecx = R32(0x909904u);  // 0004D534 mov ecx, [0x00909904]
        W32(c.eax + 0x4u, c.ecx);  // 0004D53A mov [eax+0x04], ecx
        W32(0x909904u, c.eax);  // 0004D53D mov [0x00909904], eax
        W32(c.eax, 0x7B5D78u);  // 0004D542 mov dword ptr [eax], 0x7B5D78
        W8(0x901E8Eu, uint8_t(uint32_t(R8(0x901E8Eu)) & 0xF7u));  // 0004D548 and byte ptr [0x00901E8E], 0xF7
        W32(0x901F20u, c.eax);  // 0004D54F mov [0x00901F20], eax
        return Ret(c);  // 0004D554 ret
    }
    W32(0x901F20u, 0x0u);  // 0004D555 mov dword ptr [0x00901F20], 0x00
    return Ret(c);  // 0004D55F ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0004D520) { decomp::exact::Func_0004D520(ctx); }
namespace decomp::exact {
static void Func_0004D880(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0004D880 mov eax, [esp+0x04]
    if (c.eax != 0) {  // 0004D886 jz 0x0004D88E
        W32(c.eax, 0x7B5DACu);  // 0004D888 mov dword ptr [eax], 0x7B5DAC
    }
    return Ret(c);  // 0004D88E ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0004D880) { decomp::exact::Func_0004D880(ctx); }
namespace decomp::exact {
static void Func_0004D890(X86Context& c) {
    c.esp = c.esp - 0x20u;  // 0004D890 sub esp, 0x20
    Push(c, 0x7B5D9Cu);  // 0004D893 push 0x7B5D9C
    c.ecx = c.esp + 0x4u;  // 0004D898 lea ecx, [esp+0x04]
    CallAt(c, 0x00011060, 0x0004D8A1);  // 0004D89C call 0x00011060
    Push(c, 0x4D880u);  // 0004D8A1 push 0x4D880
    c.eax = c.esp + 0x4u;  // 0004D8A6 lea eax, [esp+0x04]
    Push(c, c.eax);  // 0004D8AA push eax
    c.ecx = 0x902AD4u;  // 0004D8AB mov ecx, 0x902AD4
    CallAt(c, 0x00093C70, 0x0004D8B5);  // 0004D8B0 call 0x00093C70
    c.esp = c.esp + 0x20u;  // 0004D8B5 add esp, 0x20
    return Ret(c);  // 0004D8B8 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0004D890) { decomp::exact::Func_0004D890(ctx); }
namespace decomp::exact {
static void Func_0004DCA0(X86Context& c) {
    c.eax = R32(0x9028ECu);  // 0004DCA0 mov eax, [0x009028EC]
    c.esp = c.esp - 0x20u;  // 0004DCA5 sub esp, 0x20
    Push(c, c.esi);  // 0004DCA8 push esi
    c.esi = c.ecx;  // 0004DCA9 mov esi, ecx
    W32(c.esi + 0x8u, c.eax);  // 0004DCAB mov [esi+0x08], eax
    c.edx = R32(0x9028ECu);  // 0004DCAE mov edx, [0x009028EC]
    c.edx = c.edx + 1u;  // 0004DCB4 inc edx
    c.eax = c.esp + 0x4u;  // 0004DCB5 lea eax, [esp+0x04]
    W32(0x9028ECu, c.edx);  // 0004DCB9 mov [0x009028EC], edx
    c.edx = R32(c.esi);  // 0004DCBF mov edx, [esi]
    Push(c, c.eax);  // 0004DCC1 push eax
    CallAt(c, R32(c.edx + 0x4u), 0x0004DCC5);  // 0004DCC2 call [edx+0x04]
    c.edx = R32(c.esi);  // 0004DCC5 mov edx, [esi]
    Push(c, c.esi);  // 0004DCC7 push esi
    c.eax = c.esp + 0x8u;  // 0004DCC8 lea eax, [esp+0x08]
    Push(c, c.eax);  // 0004DCCC push eax
    c.ecx = c.esi;  // 0004DCCD mov ecx, esi
    CallAt(c, R32(c.edx + 0x4u), 0x0004DCD2);  // 0004DCCF call [edx+0x04]
    Push(c, c.eax);  // 0004DCD2 push eax
    c.ecx = 0x902AC0u;  // 0004DCD3 mov ecx, 0x902AC0
    CallAt(c, 0x00093C70, 0x0004DCDD);  // 0004DCD8 call 0x00093C70
    c.ecx = R32(0x89C914u);  // 0004DCDD mov ecx, [0x0089C914]
    Push(c, c.ecx);  // 0004DCE3 push ecx
    Push(c, 0x8989B0u);  // 0004DCE4 push 0x8989B0
    Push(c, 0x9020A4u);  // 0004DCE9 push 0x9020A4
    CallAt(c, 0x000761F0, 0x0004DCF3);  // 0004DCEE call 0x000761F0
    c.edx = R32(0x89CA08u);  // 0004DCF3 mov edx, [0x0089CA08]
    Push(c, c.edx);  // 0004DCF9 push edx
    Push(c, 0x9020A0u);  // 0004DCFA push 0x9020A0
    CallAt(c, 0x00076210, 0x0004DD04);  // 0004DCFF call 0x00076210
    c.esp = c.esp + 0x14u;  // 0004DD04 add esp, 0x14
    c.esi = Pop(c);  // 0004DD07 pop esi
    c.esp = c.esp + 0x20u;  // 0004DD08 add esp, 0x20
    return Ret(c);  // 0004DD0B ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0004DCA0) { decomp::exact::Func_0004DCA0(ctx); }
namespace decomp::exact {
static void Func_0004DD10(X86Context& c) {
    Push(c, 0xCu);  // 0004DD10 push 0x0C
    CallAt(c, 0x00042C10, 0x0004DD17);  // 0004DD12 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 0004DD17 add esp, 0x04
    if (c.eax != 0) {  // 0004DD1C jz 0x0004DD45
        W32(c.eax, 0x7B3EC0u);  // 0004DD1E mov dword ptr [eax], 0x7B3EC0
        c.ecx = R32(0x909904u);  // 0004DD24 mov ecx, [0x00909904]
        W32(c.eax + 0x4u, c.ecx);  // 0004DD2A mov [eax+0x04], ecx
        W32(0x909904u, c.eax);  // 0004DD2D mov [0x00909904], eax
        W32(c.eax, 0x7B6058u);  // 0004DD32 mov dword ptr [eax], 0x7B6058
        W8(0x901E8Eu, uint8_t(uint32_t(R8(0x901E8Eu)) & 0xFBu));  // 0004DD38 and byte ptr [0x00901E8E], 0xFB
        W32(0x901F28u, c.eax);  // 0004DD3F mov [0x00901F28], eax
        return Ret(c);  // 0004DD44 ret
    }
    W32(0x901F28u, 0x0u);  // 0004DD45 mov dword ptr [0x00901F28], 0x00
    return Ret(c);  // 0004DD4F ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0004DD10) { decomp::exact::Func_0004DD10(ctx); }
namespace decomp::exact {
static void Func_0004DF50(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0004DF50 mov eax, [esp+0x04]
    if (c.eax != 0) {  // 0004DF56 jz 0x0004DF5E
        W32(c.eax, 0x7B608Cu);  // 0004DF58 mov dword ptr [eax], 0x7B608C
    }
    return Ret(c);  // 0004DF5E ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0004DF50) { decomp::exact::Func_0004DF50(ctx); }
namespace decomp::exact {
static void Func_0004DF60(X86Context& c) {
    c.esp = c.esp - 0x20u;  // 0004DF60 sub esp, 0x20
    Push(c, 0x7B607Cu);  // 0004DF63 push 0x7B607C
    c.ecx = c.esp + 0x4u;  // 0004DF68 lea ecx, [esp+0x04]
    CallAt(c, 0x00011060, 0x0004DF71);  // 0004DF6C call 0x00011060
    Push(c, 0x4DF50u);  // 0004DF71 push 0x4DF50
    c.eax = c.esp + 0x4u;  // 0004DF76 lea eax, [esp+0x04]
    Push(c, c.eax);  // 0004DF7A push eax
    c.ecx = 0x902AD4u;  // 0004DF7B mov ecx, 0x902AD4
    CallAt(c, 0x00093C70, 0x0004DF85);  // 0004DF80 call 0x00093C70
    c.esp = c.esp + 0x20u;  // 0004DF85 add esp, 0x20
    return Ret(c);  // 0004DF88 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0004DF60) { decomp::exact::Func_0004DF60(ctx); }
namespace decomp::exact {
static void Func_0004E390(X86Context& c) {
    c.eax = R32(0x9028ECu);  // 0004E390 mov eax, [0x009028EC]
    c.esp = c.esp - 0x20u;  // 0004E395 sub esp, 0x20
    Push(c, c.esi);  // 0004E398 push esi
    c.esi = c.ecx;  // 0004E399 mov esi, ecx
    W32(c.esi + 0x8u, c.eax);  // 0004E39B mov [esi+0x08], eax
    c.edx = R32(0x9028ECu);  // 0004E39E mov edx, [0x009028EC]
    c.edx = c.edx + 1u;  // 0004E3A4 inc edx
    c.eax = c.esp + 0x4u;  // 0004E3A5 lea eax, [esp+0x04]
    W32(0x9028ECu, c.edx);  // 0004E3A9 mov [0x009028EC], edx
    c.edx = R32(c.esi);  // 0004E3AF mov edx, [esi]
    Push(c, c.eax);  // 0004E3B1 push eax
    CallAt(c, R32(c.edx + 0x4u), 0x0004E3B5);  // 0004E3B2 call [edx+0x04]
    c.edx = R32(c.esi);  // 0004E3B5 mov edx, [esi]
    Push(c, c.esi);  // 0004E3B7 push esi
    c.eax = c.esp + 0x8u;  // 0004E3B8 lea eax, [esp+0x08]
    Push(c, c.eax);  // 0004E3BC push eax
    c.ecx = c.esi;  // 0004E3BD mov ecx, esi
    CallAt(c, R32(c.edx + 0x4u), 0x0004E3C2);  // 0004E3BF call [edx+0x04]
    Push(c, c.eax);  // 0004E3C2 push eax
    c.ecx = 0x902AC0u;  // 0004E3C3 mov ecx, 0x902AC0
    CallAt(c, 0x00093C70, 0x0004E3CD);  // 0004E3C8 call 0x00093C70
    c.ecx = R32(0x89CB84u);  // 0004E3CD mov ecx, [0x0089CB84]
    Push(c, c.ecx);  // 0004E3D3 push ecx
    Push(c, 0x898AF0u);  // 0004E3D4 push 0x898AF0
    Push(c, 0x9020B8u);  // 0004E3D9 push 0x9020B8
    CallAt(c, 0x000761F0, 0x0004E3E3);  // 0004E3DE call 0x000761F0
    c.edx = R32(0x89CC78u);  // 0004E3E3 mov edx, [0x0089CC78]
    Push(c, c.edx);  // 0004E3E9 push edx
    Push(c, 0x9020B4u);  // 0004E3EA push 0x9020B4
    CallAt(c, 0x00076210, 0x0004E3F4);  // 0004E3EF call 0x00076210
    c.eax = R32(0x89CD70u);  // 0004E3F4 mov eax, [0x0089CD70]
    Push(c, c.eax);  // 0004E3F9 push eax
    Push(c, 0x9020B0u);  // 0004E3FA push 0x9020B0
    CallAt(c, 0x00076210, 0x0004E404);  // 0004E3FF call 0x00076210
    c.esp = c.esp + 0x1Cu;  // 0004E404 add esp, 0x1C
    c.esi = Pop(c);  // 0004E407 pop esi
    c.esp = c.esp + 0x20u;  // 0004E408 add esp, 0x20
    return Ret(c);  // 0004E40B ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0004E390) { decomp::exact::Func_0004E390(ctx); }
namespace decomp::exact {
static void Func_0004E410(X86Context& c) {
    Push(c, 0xCu);  // 0004E410 push 0x0C
    CallAt(c, 0x00042C10, 0x0004E417);  // 0004E412 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 0004E417 add esp, 0x04
    if (c.eax != 0) {  // 0004E41C jz 0x0004E445
        W32(c.eax, 0x7B3EC0u);  // 0004E41E mov dword ptr [eax], 0x7B3EC0
        c.ecx = R32(0x909904u);  // 0004E424 mov ecx, [0x00909904]
        W32(c.eax + 0x4u, c.ecx);  // 0004E42A mov [eax+0x04], ecx
        W32(0x909904u, c.eax);  // 0004E42D mov [0x00909904], eax
        W32(c.eax, 0x7B6338u);  // 0004E432 mov dword ptr [eax], 0x7B6338
        W8(0x901E8Du, uint8_t(uint32_t(R8(0x901E8Du)) & 0x7Fu));  // 0004E438 and byte ptr [0x00901E8D], 0x7F
        W32(0x901F30u, c.eax);  // 0004E43F mov [0x00901F30], eax
        return Ret(c);  // 0004E444 ret
    }
    W32(0x901F30u, 0x0u);  // 0004E445 mov dword ptr [0x00901F30], 0x00
    return Ret(c);  // 0004E44F ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0004E410) { decomp::exact::Func_0004E410(ctx); }
namespace decomp::exact {
static void Func_0004E6B0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0004E6B0 mov eax, [esp+0x04]
    if (c.eax != 0) {  // 0004E6B6 jz 0x0004E6BE
        W32(c.eax, 0x7B6368u);  // 0004E6B8 mov dword ptr [eax], 0x7B6368
    }
    return Ret(c);  // 0004E6BE ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0004E6B0) { decomp::exact::Func_0004E6B0(ctx); }
namespace decomp::exact {
static void Func_0004E6C0(X86Context& c) {
    c.esp = c.esp - 0x20u;  // 0004E6C0 sub esp, 0x20
    Push(c, 0x7B635Cu);  // 0004E6C3 push 0x7B635C
    c.ecx = c.esp + 0x4u;  // 0004E6C8 lea ecx, [esp+0x04]
    CallAt(c, 0x00011060, 0x0004E6D1);  // 0004E6CC call 0x00011060
    Push(c, 0x4E6B0u);  // 0004E6D1 push 0x4E6B0
    c.eax = c.esp + 0x4u;  // 0004E6D6 lea eax, [esp+0x04]
    Push(c, c.eax);  // 0004E6DA push eax
    c.ecx = 0x902AD4u;  // 0004E6DB mov ecx, 0x902AD4
    CallAt(c, 0x00093C70, 0x0004E6E5);  // 0004E6E0 call 0x00093C70
    c.esp = c.esp + 0x20u;  // 0004E6E5 add esp, 0x20
    return Ret(c);  // 0004E6E8 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0004E6C0) { decomp::exact::Func_0004E6C0(ctx); }
DECOMP_FUNC(0004E9D0) { cd_Construct(ctx, 0x0004E9D0, 0x007B6690); }  // cdRiver_Init
DECOMP_FUNC(0004E9E0) { cd_RegisterName(ctx, 0x0004E9E0, 0x007B6688, 0x0004E9D0); }  // cdRiver_Init
DECOMP_FUNC(00051100) { cd_Register3(ctx, 0x00051100, {0x0089E7F4, 0x00898EB0, 0x009021A4, 0x0089E8E8, 0x009021A0, 0x0089E9E0, 0x009021AC}); }  // cdWater_Register
DECOMP_FUNC(00051180) { cd_Init(ctx, 0x00051180, 0x007B6BD8, 0x00901E8E, 0x000000DF, 0x00901F48); }  // cdWater_Init
DECOMP_FUNC(000514C0) { cd_RegisterName(ctx, 0x000514C0, 0x007B6BFC, 0x000514B0); }  // cdWater_Draw
DECOMP_FUNC(00051910) { cd_Init(ctx, 0x00051910, 0x007B6EA8, 0x00901E8E, 0x000000BF, 0x00901F50); }  // cdWorldBlend_Init
DECOMP_FUNC(00051AD0) { cd_Construct(ctx, 0x00051AD0, 0x007B6EDC); }  // cdWorldBlend_AddToList
DECOMP_FUNC(00051AE0) { cd_RegisterName(ctx, 0x00051AE0, 0x007B6ECC, 0x00051AD0); }  // cdWorldBlend_AddToList
DECOMP_FUNC(00052B90) { cd_Register3(ctx, 0x00052B90, {0x0089F834, 0x00899130, 0x009021F8, 0x0089F928, 0x00902200, 0x0089FA20, 0x009021F4}); }  // cdWorldVertexLit_Register
DECOMP_FUNC(00052C10) { cd_Init(ctx, 0x00052C10, 0x007B7198, 0x00901E8F, 0x000000FE, 0x00901F60); }  // cdWorldVertexLit_Init
DECOMP_FUNC(00052E50) { cd_RegisterName(ctx, 0x00052E50, 0x007B71BC, 0x00052E40); }  // cdWorldVertexLit_Draw
DECOMP_FUNC(00053240) { cd_Init(ctx, 0x00053240, 0x007B7478, 0x00901E8E, 0x0000007F, 0x00901F68); }  // cdWorld_Init
DECOMP_FUNC(00053400) { cd_Construct(ctx, 0x00053400, 0x007B74A4); }  // cdWorld_AddToList
DECOMP_FUNC(00053410) { cd_RegisterName(ctx, 0x00053410, 0x007B749C, 0x00053400); }  // cdWorld_AddToList
DECOMP_FUNC(000543E0) { cd_Register3(ctx, 0x000543E0, {0x008A0844, 0x008993B0, 0x0090224C, 0x008A0938, 0x00902248, 0x008A0A30, 0x00902254}); }  // cdBackground_Register
DECOMP_FUNC(00054460) { cd_Init(ctx, 0x00054460, 0x007B7748, 0x00901E8C, 0x000000FD, 0x00901F78); }  // cdBackground_Init
DECOMP_FUNC(000546B0) { cd_RegisterName(ctx, 0x000546B0, 0x007B776C, 0x000546A0); }  // cdBackground_Draw
DECOMP_FUNC(00054A20) { cd_Register2(ctx, 0x00054A20, {0x008A0AE4, 0x008994F0, 0x0090225C, 0x008A0BD8, 0x00902264}); }  // cdSky_Register
DECOMP_FUNC(00054A90) { cd_Init(ctx, 0x00054A90, 0x007B7A20, 0x00901E8E, 0x000000EF, 0x00901F80); }  // cdSky_Init
DECOMP_FUNC(000552D0) { cd_Construct(ctx, 0x000552D0, 0x007B7A58); }  // cdSky_Draw
DECOMP_FUNC(000552E0) { cd_RegisterName(ctx, 0x000552E0, 0x007B7A48, 0x000552D0); }  // cdSky_Draw
DECOMP_FUNC(0007B600) { cd_Register2(ctx, 0x0007B600, {0x008BAEB4, 0x008BAFE0, 0x00903D68, 0x008BAFA8, 0x00903D64}); }  // nglSwizzleTextureLevels
DECOMP_FUNC(0007B920) { cd_RegisterName(ctx, 0x0007B920, 0x007C19E4, 0x0007B910); }  // a shader class at the end of the ngl code

// ---- from shaders.cpp ----
// The NGL shader classes' small methods: their names, their on/off switches, their draws onto the frame's draw lists,
// their vertex iterators, their shader tables, the ocean's wave tables and the debug view mode, decompiled.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Each shader class (cdSimple, cdWorld, cdGun, ...) has one bit in the four switch bytes at 0x00901e8c..0x00901e8f:
// set, the class draws nothing (its AddToList returns at once). A class's name is a hashed name (0x11060 builds it
// from text into a 32-byte string). The ocean keeps four wave sets of 0xd0 bytes at 0x00901b30: +0 the base height,
// +4 a pair, then from +0x70 six tables of four waves (direction, falloff, length, amplitude, phase, speed).
namespace decomp {

void nglPixelShader_Init(uint32_t shader, uint32_t program);                           // ngl.cpp
void nglVertexShader_Init(uint32_t shader, uint32_t declaration, uint32_t program);  // ngl.cpp
uint32_t nglSphereInFrustum(const float center[3], float radius, float& last);           // ngl.cpp
namespace {

constexpr uint32_t kMakeName = 0x00011060;  // a hashed name from text (ecx the name, the text on the stack; ret 4)

// the game's stack depth for the life of the scope (its pushes before a call)
struct StackDepth {
    uint32_t saved;
    explicit StackDepth(uint32_t bytes) : saved(t_ctx->esp) { t_ctx->esp -= bytes; }
    ~StackDepth() { t_ctx->esp = saved; }
};

// a register's low byte set, its upper bytes kept
void SetLowByte(uint32_t& reg, uint8_t value) { reg = (reg & ~0xFFu) | value; }
}  // namespace

// a shader class's name: `out` made the hashed name of the text. Returns `out`
uint32_t Shader_GetName(uint32_t out, uint32_t text) {
    StackDepth push_esi(4);
    CallRegs(kMakeName, {{&X86Context::ecx, out}, {&X86Context::esi, out}}, {text});
    return out;
}

// a shader class switched on or off: its bit of a switch byte flipped. Returns the new switch byte
uint8_t Shader_Toggle(uint32_t flags, uint8_t bit) {
    title_global<uint8_t>(flags) ^= bit;
    return title_global<uint8_t>(flags);
}

// the ocean's wave set `set`: its base height, its pair at +4, and one value of a wave (`table` one of the six wave
// tables, as an address)
constexpr uint32_t kWaveSets = 0x00901B30;
void cdOcean_SetBaseHeight(uint32_t set, uint32_t height) { at<uint32_t>(kWaveSets, set * 0xD0) = height; }
void cdOcean_SetWaveSetVec04(uint32_t set, uint32_t x, uint32_t y) {
    at<uint32_t>(kWaveSets + 4, set * 0xD0) = x;
    at<uint32_t>(kWaveSets + 8, set * 0xD0) = y;
}
void cdOcean_SetWaveValue(uint32_t table, uint32_t set, uint32_t wave, uint32_t value) {
    at<uint32_t>(table, (set * 0x34 + wave) * 4) = value;
}

// the renderer's debug view mode and texture mip level
void R_SetDebugViewMode(uint32_t mode) { title_global<uint32_t>(0x00901E94) = mode; }
uint32_t R_GetDebugViewMode() { return title_global<uint32_t>(0x00901E94); }
void R_SetTextureMip(uint32_t mip) { title_global<uint32_t>(0x00897964) = mip; }

// the frame's draw lists. A draw node (0x18 bytes, 0x60 for the UV-animated class) is taken from the frame's scene
// memory (0x009025a8, 16-aligned): +0 its vtable, +4 the next node, +8 its sort key, +0xc the mesh node, +0x10 the
// section, +0x14 the material. The game's code fills a node only when the aligned pointer is not 0 (it is never 0 in
// play)
constexpr uint32_t kScene = 0x0090259C;
constexpr uint32_t kSceneMemory = 0x009025A8;
uint32_t NewDrawNode(uint32_t vtable, uint32_t mesh_node, uint32_t section, uint32_t material, uint32_t size = 0x18) {
    const uint32_t node = (title_global<uint32_t>(kSceneMemory) + 0xF) & ~0xFu;
    title_global<uint32_t>(kSceneMemory) = node + size;
    if (node) {
        at<uint32_t>(node, 0xC) = mesh_node;
        at<uint32_t>(node, 0x10) = section;
        at<uint32_t>(node, 0) = vtable;
        at<uint32_t>(node, 0x14) = material;
    }
    return node;
}

// a node put at the head of the current scene's opaque list (+0x304, its count +0x30c) or translucent list (+0x308,
// its count +0x310). Returns the old head
uint32_t PushDrawNode(uint32_t node, uint32_t list, uint32_t count) {
    const uint32_t head = at<uint32_t>(title_global<uint32_t>(kScene), list);
    at<uint32_t>(node, 4) = head;
    at<uint32_t>(title_global<uint32_t>(kScene), list) = node;
    at<uint32_t>(title_global<uint32_t>(kScene), count) += 1;
    return head;
}
uint32_t PushOpaque(uint32_t node) { return PushDrawNode(node, 0x304, 0x30C); }
uint32_t PushTranslucent(uint32_t node) { return PushDrawNode(node, 0x308, 0x310); }

// a node's depth for the translucent sort (0x46df0, ecx the node: its center through the mesh node's matrix and the
// scene's view, left on the x87 stack), stored as a float in its key. The game's call is one push deeper
void SetDepthKey(uint32_t node) {
    X86Context& ctx = *t_ctx;
    StackDepth push_esi(4);
    CallRegs(0x00046DF0, {{&X86Context::ecx, node}, {&X86Context::esi, node}}, {});
    at<float>(node, 8) = float(X87_ST(0));
    x87_pop(ctx);
}

// a shader class's draw: unless the class is switched off (bit of a switch byte), a node of its vtable for the mesh
// node, section and material, sorted by the class's number (its class object's +8, with the top bit set for decals)
// on the opaque list
void Shader_AddOpaqueByClass(uint32_t flags, uint8_t bit, uint32_t vtable, uint32_t size, uint32_t klass, uint32_t key_bits,
                             uint32_t mesh_node, uint32_t section, uint32_t material) {
    if (title_global<uint8_t>(flags) & bit) return;
    const uint32_t node = NewDrawNode(vtable, mesh_node, section, material, size);
    at<uint32_t>(node, 8) = at<uint32_t>(title_global<uint32_t>(klass), 8) | key_bits;
    PushOpaque(node);
}

// the water classes: sorted by a fixed key (-2 the river and the ocean, -1 the water), drawn before every class
void Shader_AddOpaqueWater(uint32_t flags, uint8_t bit, uint32_t vtable, uint32_t key, uint32_t mesh_node, uint32_t section,
                           uint32_t material) {
    if (title_global<uint8_t>(flags) & bit) return;
    const uint32_t node = NewDrawNode(vtable, mesh_node, section, material);
    at<uint32_t>(node, 8) = key;
    PushOpaque(node);
}

// the blended classes (simple alpha, propeller): sorted by depth on the translucent list
void Shader_AddTranslucent(uint32_t flags, uint8_t bit, uint32_t vtable, uint32_t mesh_node, uint32_t section, uint32_t material) {
    if (title_global<uint8_t>(flags) & bit) return;
    const uint32_t node = NewDrawNode(vtable, mesh_node, section, material);
    SetDepthKey(node);
    PushTranslucent(node);
}

// a section of a mesh node in view: its bounding sphere (the center +0x10 through the node's matrix, the radius
// +0x20) inside the current scene's frustum
bool Section_InView(uint32_t mesh_node, uint32_t section) {
    float center[3];
    for (uint32_t i = 0; i < 3; i++) {
        float c = at<float>(mesh_node, 0x30 + i * 4);
        float t = at<float>(mesh_node, i * 4) * at<float>(section, 0x10);
        c = c + t;
        t = at<float>(mesh_node, 0x10 + i * 4) * at<float>(section, 0x14);
        c = c + t;
        t = at<float>(mesh_node, 0x20 + i * 4) * at<float>(section, 0x18);
        c = c + t;
        center[i] = c;
    }
    float last;
    return nglSphereInFrustum(center, at<float>(section, 0x20), last) == 6;
}

// the world classes: a section in view, on the opaque list by the class's number. The blended world's node is 0x18
// bytes, the world's 0x1c (+0x18 cleared)
void cdWorldBlend_AddToList(uint32_t mesh_node, uint32_t section, uint32_t material) {
    if (title_global<uint8_t>(0x00901E8E) & 0x40) return;
    if (!Section_InView(mesh_node, section)) return;
    const uint32_t node = NewDrawNode(0x007B6EA0, mesh_node, section, material);
    at<uint32_t>(node, 8) = at<uint32_t>(title_global<uint32_t>(0x00901F50), 8);
    PushOpaque(node);
}
void cdWorld_AddToList(uint32_t mesh_node, uint32_t section, uint32_t material) {
    if (title_global<uint8_t>(0x00901E8E) & 0x80) return;
    if (!Section_InView(mesh_node, section)) return;
    const uint32_t node = NewDrawNode(0x007B7470, mesh_node, section, material, 0x1C);
    at<uint32_t>(node, 0x18) = 0;
    at<uint32_t>(node, 8) = at<uint32_t>(title_global<uint32_t>(0x00901F68), 8);
    PushOpaque(node);
}

// glass: as the blended classes, but nothing while the scene draws into the glass's own target (0x0095f6c8)
void cdGlass_AddToList(uint32_t mesh_node, uint32_t section, uint32_t material) {
    if (at<uint32_t>(title_global<uint32_t>(kScene), 0x2F8) == title_global<uint32_t>(0x0095F6C8)) return;
    Shader_AddTranslucent(0x00901E8C, 0x40, 0x007B49BC, mesh_node, section, material);
}

// the sky: on the translucent list, its layers in order (the key 1 minus the material's layer, +0x30)
void cdSky_AddToList(uint32_t mesh_node, uint32_t section, uint32_t material) {
    if (title_global<uint8_t>(0x00901E8E) & 0x10) return;
    const uint32_t node = NewDrawNode(0x007B7A50, mesh_node, section, material);
    const float layer = float(at<int32_t>(material, 0x30));
    at<float>(node, 8) = g(0x0083EB9C) - layer;
    PushTranslucent(node);
}

// the position-color-UV class: a material blended (its blend mode +0x20 other than 0 and 1) sorted by depth on the
// translucent list, an opaque one by the class's number
void ShaderPCUV_AddToList(uint32_t mesh_node, uint32_t section, uint32_t material) {
    const uint32_t node = NewDrawNode(0x007B4154, mesh_node, section, material);
    const uint32_t blend = at<uint32_t>(material, 0x20);
    if (blend != 0 && blend != 1) {
        SetDepthKey(node);
        PushTranslucent(node);
        return;
    }
    at<uint32_t>(node, 8) = at<uint32_t>(title_global<uint32_t>(0x00901ECC), 8);
    PushOpaque(node);
}

// a node on the list its sort key asks for: the node's vtable +4 (ecx the node, ret 4) fills a pair (where, key) in
// the game's frame; where 1 the translucent list, else the opaque one; the key stored at +8. Called with the game's
// stack as at its entry
void nglListAddNode(uint32_t node) {
    const uint32_t pair = t_ctx->esp - 8;  // the game's sub esp, 8
    {
        StackDepth frame(0xC);  // and its push esi
        const uint32_t vtable = at<uint32_t>(node, 0);
        CallRegs(at<uint32_t>(vtable, 4), {{&X86Context::ecx, node}, {&X86Context::eax, vtable}, {&X86Context::esi, node}}, {pair});
    }
    const uint32_t where = at<uint32_t>(pair, 0);
    at<uint32_t>(node, 8) = at<uint32_t>(pair, 4);
    if (where == 1) PushTranslucent(node);
    else PushOpaque(node);
}

// the debug class: its nodes placed by nglListAddNode
void cdDebug_AddToList(uint32_t mesh_node, uint32_t section, uint32_t material) {
    if (title_global<uint8_t>(0x00901E8C) & 0x08) return;
    const uint32_t node = NewDrawNode(0x007B3EC4, mesh_node, section, material);
    StackDepth call(8);  // the game's push and call
    kernel::W32(t_ctx->esp + 4, node);
    nglListAddNode(node);
}

// a vertex iterator (12 bytes: its vtable, the mesh, a position) copied into new memory (`alloc`, the game's
// operator new, one push deeper): first its base class's vtable, then its own. Returns the copy, 0 when out of memory
uint32_t VertexIter_Clone(uint32_t iter, uint32_t alloc, uint32_t base_vtable, uint32_t vtable) {
    uint32_t copy;
    {
        StackDepth push_esi(4);
        copy = Call(alloc, {0xC});
    }
    if (!copy) return 0;
    at<uint32_t>(copy, 0) = base_vtable;
    at<uint32_t>(copy, 4) = at<uint32_t>(iter, 4);
    at<uint32_t>(copy, 8) = at<uint32_t>(iter, 8);
    at<uint32_t>(copy, 0) = vtable;
    return copy;
}

// a shader class's new vertex iterator over a mesh: an iterator (vtable, mesh, 0) built in the game's frame
// and copied by its vtable's +4 (Clone, ecx the iterator), the copy stored at `out`. Returns `out`. The position
// material's vertex writer has the two swapped (vtable, 0, mesh): `mesh_at` 8
uint32_t Shader_NewVertexIter(uint32_t out, uint32_t mesh, uint32_t vtable, uint32_t mesh_at = 4) {
    const uint32_t iter = t_ctx->esp - 0xC;  // the game's sub esp, 0xc
    at<uint32_t>(iter, mesh_at) = mesh;
    at<uint32_t>(iter, 12 - mesh_at) = 0;
    at<uint32_t>(iter, 0) = vtable;
    StackDepth frame(0xC);
    at<uint32_t>(out, 0) = CallRegs(title_global<uint32_t>(vtable + 4), {{&X86Context::ecx, iter}}, {});
    return out;
}

// a class's shaders made from its programs: `count` pixel shaders (4 bytes each), or vertex shaders (8 bytes each,
// with the vertex declaration)
void Shader_InitPixelShaders(uint32_t shaders, uint32_t programs, uint32_t count) {
    for (uint32_t i = 0; i < count; i++) nglPixelShader_Init(shaders + i * 4, at<uint32_t>(programs, i * 4));
}
void Shader_InitVertexShaders(uint32_t shaders, uint32_t programs, uint32_t count, uint32_t declaration) {
    for (uint32_t i = 0; i < count; i++) nglVertexShader_Init(shaders + i * 8, declaration, at<uint32_t>(programs, i * 4));
}
}  // namespace

// the simple instance shader's init: nothing on this build
DECOMP_FUNC(000462F0) { decomp::ReturnCdecl(ctx); }

// the debug view mode and mip level: cdecl; eax the value
DECOMP_FUNC(00045610) {
    ctx.eax = decomp::Arg(ctx, 0);
    decomp::R_SetDebugViewMode(ctx.eax);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00045620) {
    ctx.eax = decomp::R_GetDebugViewMode();
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00045630) {
    ctx.eax = decomp::Arg(ctx, 0);
    decomp::R_SetTextureMip(ctx.eax);
    decomp::ReturnCdecl(ctx);
}
namespace {
void Movss(X86Context& ctx, uint32_t value) { ctx.xmm[0].u[0] = value, ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0; }
void OceanWave(X86Context& ctx, uint32_t table) {
    ctx.ecx = decomp::Arg(ctx, 1);
    ctx.eax = decomp::Arg(ctx, 0) * 0x34 + ctx.ecx;
    Movss(ctx, decomp::Arg(ctx, 2));
    decomp::cdOcean_SetWaveValue(table, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
}
}  // namespace
DECOMP_FUNC(00044BC0) {
    ctx.eax = decomp::Arg(ctx, 0) * 0xD0;
    Movss(ctx, decomp::Arg(ctx, 1));
    decomp::cdOcean_SetBaseHeight(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00044BE0) {
    ctx.eax = decomp::Arg(ctx, 0) * 0xD0;
    Movss(ctx, decomp::Arg(ctx, 2));
    decomp::cdOcean_SetWaveSetVec04(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00044DF0) {  // cdOcean_SetWaveDirection
    OceanWave(ctx, 0x00901BA0);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00044E10) {  // cdOcean_SetWaveFalloff
    OceanWave(ctx, 0x00901BB0);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00044E30) {  // cdOcean_SetWaveLength
    OceanWave(ctx, 0x00901BC0);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00044E50) {  // cdOcean_SetWaveAmplitude
    OceanWave(ctx, 0x00901BD0);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00044E70) {  // cdOcean_SetWavePhase
    OceanWave(ctx, 0x00901BE0);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00044E90) {  // cdOcean_SetWaveSpeed
    OceanWave(ctx, 0x00901BF0);
    decomp::ReturnCdecl(ctx);
}

// the shader names: the string on the stack (ret 4) given its text; eax the string
DECOMP_FUNC(00046DD0) {  // cdDebug_GetName
    ctx.eax = decomp::Shader_GetName(decomp::Arg(ctx, 0), 0x007B3EF0);
    ctx.esp += 4 + 4;
}
DECOMP_FUNC(00047650) {  // ShaderPCUV_GetName
    ctx.eax = decomp::Shader_GetName(decomp::Arg(ctx, 0), 0x007B4188);
    ctx.esp += 4 + 4;
}
DECOMP_FUNC(00047E80) {  // cdGunSight_GetName
    ctx.eax = decomp::Shader_GetName(decomp::Arg(ctx, 0), 0x007B4410);
    ctx.esp += 4 + 4;
}
DECOMP_FUNC(000485C0) {  // cdGun_GetName
    ctx.eax = decomp::Shader_GetName(decomp::Arg(ctx, 0), 0x007B46EC);
    ctx.esp += 4 + 4;
}
DECOMP_FUNC(000490D0) {  // cdGlass_GetName
    ctx.eax = decomp::Shader_GetName(decomp::Arg(ctx, 0), 0x007B49B4);
    ctx.esp += 4 + 4;
}
DECOMP_FUNC(0004A940) {  // cdSimpleAlpha_GetName
    ctx.eax = decomp::Shader_GetName(decomp::Arg(ctx, 0), 0x007B4C9C);
    ctx.esp += 4 + 4;
}
DECOMP_FUNC(0004B0C0) {  // cdPropeller_GetName
    ctx.eax = decomp::Shader_GetName(decomp::Arg(ctx, 0), 0x007B4F7C);
    ctx.esp += 4 + 4;
}
DECOMP_FUNC(0004B880) {  // cdDecal_GetName
    ctx.eax = decomp::Shader_GetName(decomp::Arg(ctx, 0), 0x007B524C);
    ctx.esp += 4 + 4;
}
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
static void Shader_GetName(X86Context& c) {
    Push(c, c.esi);  // 0004BFA0 push esi
    c.esi = R32(c.esp + 0x8u);  // 0004BFA1 mov esi, [esp+0x08]
    Push(c, 0x8329A0u);  // 0004BFA5 push 0x8329A0
    c.ecx = c.esi;  // 0004BFAA mov ecx, esi
    CallAt(c, 0x00011060, 0x0004BFB1);  // 0004BFAC call 0x00011060
    c.eax = c.esi;  // 0004BFB1 mov eax, esi
    c.esi = Pop(c);  // 0004BFB3 pop esi
    return Ret(c, 0x4);  // 0004BFB4 ret 0x04
}
}  // namespace decomp::exact
DECOMP_FUNC(0004BFA0) { decomp::exact::Shader_GetName(ctx); }
namespace decomp::exact {
static void Shader_GetName_0004C6C0(X86Context& c) {
    Push(c, c.esi);  // 0004C6C0 push esi
    c.esi = R32(c.esp + 0x8u);  // 0004C6C1 mov esi, [esp+0x08]
    Push(c, 0x7B57ECu);  // 0004C6C5 push 0x7B57EC
    c.ecx = c.esi;  // 0004C6CA mov ecx, esi
    CallAt(c, 0x00011060, 0x0004C6D1);  // 0004C6CC call 0x00011060
    c.eax = c.esi;  // 0004C6D1 mov eax, esi
    c.esi = Pop(c);  // 0004C6D3 pop esi
    return Ret(c, 0x4);  // 0004C6D4 ret 0x04
}
}  // namespace decomp::exact
DECOMP_FUNC(0004C6C0) { decomp::exact::Shader_GetName_0004C6C0(ctx); }
namespace decomp::exact {
static void Shader_GetName_0004D090(X86Context& c) {
    Push(c, c.esi);  // 0004D090 push esi
    c.esi = R32(c.esp + 0x8u);  // 0004D091 mov esi, [esp+0x08]
    Push(c, 0x7B5ABCu);  // 0004D095 push 0x7B5ABC
    c.ecx = c.esi;  // 0004D09A mov ecx, esi
    CallAt(c, 0x00011060, 0x0004D0A1);  // 0004D09C call 0x00011060
    c.eax = c.esi;  // 0004D0A1 mov eax, esi
    c.esi = Pop(c);  // 0004D0A3 pop esi
    return Ret(c, 0x4);  // 0004D0A4 ret 0x04
}
}  // namespace decomp::exact
DECOMP_FUNC(0004D090) { decomp::exact::Shader_GetName_0004D090(ctx); }
DECOMP_FUNC(0004D8C0) {  // cdSimpleUVAnim_GetName
    ctx.eax = decomp::Shader_GetName(decomp::Arg(ctx, 0), 0x007B5D9C);
    ctx.esp += 4 + 4;
}
namespace decomp::exact {
static void Shader_GetName_0004DF90(X86Context& c) {
    Push(c, c.esi);  // 0004DF90 push esi
    c.esi = R32(c.esp + 0x8u);  // 0004DF91 mov esi, [esp+0x08]
    Push(c, 0x7B607Cu);  // 0004DF95 push 0x7B607C
    c.ecx = c.esi;  // 0004DF9A mov ecx, esi
    CallAt(c, 0x00011060, 0x0004DFA1);  // 0004DF9C call 0x00011060
    c.eax = c.esi;  // 0004DFA1 mov eax, esi
    c.esi = Pop(c);  // 0004DFA3 pop esi
    return Ret(c, 0x4);  // 0004DFA4 ret 0x04
}
}  // namespace decomp::exact
DECOMP_FUNC(0004DF90) { decomp::exact::Shader_GetName_0004DF90(ctx); }
namespace decomp::exact {
static void Shader_GetName_0004E6F0(X86Context& c) {
    Push(c, c.esi);  // 0004E6F0 push esi
    c.esi = R32(c.esp + 0x8u);  // 0004E6F1 mov esi, [esp+0x08]
    Push(c, 0x7B635Cu);  // 0004E6F5 push 0x7B635C
    c.ecx = c.esi;  // 0004E6FA mov ecx, esi
    CallAt(c, 0x00011060, 0x0004E701);  // 0004E6FC call 0x00011060
    c.eax = c.esi;  // 0004E701 mov eax, esi
    c.esi = Pop(c);  // 0004E703 pop esi
    return Ret(c, 0x4);  // 0004E704 ret 0x04
}
}  // namespace decomp::exact
DECOMP_FUNC(0004E6F0) { decomp::exact::Shader_GetName_0004E6F0(ctx); }
DECOMP_FUNC(0004EA10) {  // cdOcean_GetName
    ctx.eax = decomp::Shader_GetName(decomp::Arg(ctx, 0), 0x007B665C);
    ctx.esp += 4 + 4;
}
DECOMP_FUNC(0004EB60) {  // cdRiver_GetName
    ctx.eax = decomp::Shader_GetName(decomp::Arg(ctx, 0), 0x007B6688);
    ctx.esp += 4 + 4;
}
DECOMP_FUNC(000514F0) {  // cdWater_GetName
    ctx.eax = decomp::Shader_GetName(decomp::Arg(ctx, 0), 0x007B6BFC);
    ctx.esp += 4 + 4;
}
DECOMP_FUNC(000526E0) {  // cdWorldBlend_GetName
    ctx.eax = decomp::Shader_GetName(decomp::Arg(ctx, 0), 0x007B6ECC);
    ctx.esp += 4 + 4;
}
DECOMP_FUNC(00052E80) {  // cdWorldVertexLit_GetName
    ctx.eax = decomp::Shader_GetName(decomp::Arg(ctx, 0), 0x007B71BC);
    ctx.esp += 4 + 4;
}
DECOMP_FUNC(00054000) {  // cdWorld_GetName
    ctx.eax = decomp::Shader_GetName(decomp::Arg(ctx, 0), 0x007B749C);
    ctx.esp += 4 + 4;
}
DECOMP_FUNC(000546E0) {  // cdBackground_GetName
    ctx.eax = decomp::Shader_GetName(decomp::Arg(ctx, 0), 0x007B776C);
    ctx.esp += 4 + 4;
}
DECOMP_FUNC(00055310) {  // cdSky_GetName
    ctx.eax = decomp::Shader_GetName(decomp::Arg(ctx, 0), 0x007B7A48);
    ctx.esp += 4 + 4;
}
DECOMP_FUNC(0007B780) {  // nglDebugShader_GetName
    ctx.eax = decomp::Shader_GetName(decomp::Arg(ctx, 0), 0x007C19E4);
    ctx.esp += 4 + 4;
}

// the shaders' switches: al and cl as the game's code leaves them
DECOMP_FUNC(00046300) {  // cdSimpleInstance_Toggle
    decomp::SetLowByte(ctx.eax, decomp::Shader_Toggle(0x00901E8E, 0x02)), decomp::SetLowByte(ctx.ecx, 0x02);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00046890) {  // cdDebug_Toggle
    decomp::SetLowByte(ctx.eax, decomp::Shader_Toggle(0x00901E8C, 0x08)), decomp::SetLowByte(ctx.ecx, 0x08);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00047A30) {  // cdGunSight_Toggle
    decomp::SetLowByte(ctx.eax, decomp::Shader_Toggle(0x00901E8D, 0x02)), decomp::SetLowByte(ctx.ecx, 0x02);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00048240) {  // cdGun_Toggle
    decomp::SetLowByte(ctx.eax, decomp::Shader_Toggle(0x00901E8D, 0x01)), decomp::SetLowByte(ctx.ecx, 0x01);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00048900) {  // cdGlass_Toggle
    decomp::SetLowByte(ctx.eax, decomp::Shader_Toggle(0x00901E8C, 0x40)), decomp::SetLowByte(ctx.ecx, 0x40);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00049B70) {  // cdSimpleAlpha_Toggle
    decomp::SetLowByte(ctx.eax, decomp::Shader_Toggle(0x00901E8E, 0x01)), decomp::SetLowByte(ctx.ecx, 0x01);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(0004AC80) {  // cdPropeller_Toggle
    decomp::SetLowByte(ctx.eax, decomp::Shader_Toggle(0x00901E8D, 0x40)), decomp::SetLowByte(ctx.ecx, 0x40);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(0004B400) {  // cdDecal_Toggle
    decomp::SetLowByte(ctx.eax, decomp::Shader_Toggle(0x00901E8C, 0x10)), decomp::SetLowByte(ctx.ecx, 0x10);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(0004BBA0) {  // cdChar_Toggle
    decomp::SetLowByte(ctx.eax, decomp::Shader_Toggle(0x00901E8C, 0x04)), decomp::SetLowByte(ctx.ecx, 0x04);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(0004C2E0) {  // cdPrelit_Toggle
    decomp::SetLowByte(ctx.eax, decomp::Shader_Toggle(0x00901E8D, 0x20)), decomp::SetLowByte(ctx.ecx, 0x20);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(0004CA50) {  // cdAirplaneMetal_Toggle
    decomp::SetLowByte(ctx.eax, decomp::Shader_Toggle(0x00901E8C, 0x01)), decomp::SetLowByte(ctx.ecx, 0x01);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(0004D3E0) {  // cdSimpleUVAnim_Toggle
    decomp::SetLowByte(ctx.eax, decomp::Shader_Toggle(0x00901E8E, 0x08)), decomp::SetLowByte(ctx.ecx, 0x08);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(0004DC00) {  // cdSimplePrelit_Toggle
    decomp::SetLowByte(ctx.eax, decomp::Shader_Toggle(0x00901E8E, 0x04)), decomp::SetLowByte(ctx.ecx, 0x04);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(0004E2F0) {  // cdSimple_Toggle
    const uint8_t flags = decomp::Shader_Toggle(0x00901E8D, 0x80);  // al the old flags inverted, cl the new
    decomp::SetLowByte(ctx.eax, uint8_t(~(flags ^ 0x80))), decomp::SetLowByte(ctx.ecx, flags);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(0004E880) {  // cdRiver_Toggle
    decomp::SetLowByte(ctx.eax, decomp::Shader_Toggle(0x00901E8D, 0x10)), decomp::SetLowByte(ctx.ecx, 0x10);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(0004EF60) {  // cdOcean_Toggle
    decomp::SetLowByte(ctx.eax, decomp::Shader_Toggle(0x00901E8D, 0x04)), decomp::SetLowByte(ctx.ecx, 0x04);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(000510E0) {  // cdWater_Toggle
    decomp::SetLowByte(ctx.eax, decomp::Shader_Toggle(0x00901E8E, 0x20)), decomp::SetLowByte(ctx.ecx, 0x20);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00051870) {  // cdWorldBlend_Toggle
    decomp::SetLowByte(ctx.eax, decomp::Shader_Toggle(0x00901E8E, 0x40)), decomp::SetLowByte(ctx.ecx, 0x40);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00052AF0) {  // cdWorldVertexLit_Toggle
    decomp::SetLowByte(ctx.eax, decomp::Shader_Toggle(0x00901E8F, 0x01)), decomp::SetLowByte(ctx.ecx, 0x01);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(000531A0) {  // cdWorld_Toggle
    const uint8_t flags = decomp::Shader_Toggle(0x00901E8E, 0x80);  // al the old flags inverted, cl the new
    decomp::SetLowByte(ctx.eax, uint8_t(~(flags ^ 0x80))), decomp::SetLowByte(ctx.ecx, flags);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00054340) {  // cdBackground_Toggle
    decomp::SetLowByte(ctx.eax, decomp::Shader_Toggle(0x00901E8C, 0x02)), decomp::SetLowByte(ctx.ecx, 0x02);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00054A00) {  // cdSky_Toggle
    decomp::SetLowByte(ctx.eax, decomp::Shader_Toggle(0x00901E8E, 0x10)), decomp::SetLowByte(ctx.ecx, 0x10);
    decomp::ReturnCdecl(ctx);
}

// the shader classes' draws: the class in ecx (unused), (mesh node, section, material) on the stack (ret 0xc)
DECOMP_FUNC(000468B0) {  // cdDebug_AddToList
    decomp::cdDebug_AddToList(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    ctx.esp += 4 + 0xC;
}
DECOMP_FUNC(000474E0) {  // ShaderPCUV_AddToList
    decomp::ShaderPCUV_AddToList(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    ctx.esp += 4 + 0xC;
}
DECOMP_FUNC(000479B0) {  // cdGunSight_AddToList
    decomp::Shader_AddOpaqueByClass(0x00901E8D, 0x02, 0x007B43E4, 0x18, 0x00901ED4, 0, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    ctx.esp += 4 + 0xC;
}
DECOMP_FUNC(000481C0) {  // cdGun_AddToList
    decomp::Shader_AddOpaqueByClass(0x00901E8D, 0x01, 0x007B46C0, 0x18, 0x00901EDC, 0, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    ctx.esp += 4 + 0xC;
}
DECOMP_FUNC(00049150) {  // cdGlass_AddToList
    decomp::cdGlass_AddToList(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    ctx.esp += 4 + 0xC;
}
DECOMP_FUNC(0004A7E0) {  // cdSimpleAlpha_AddToList
    decomp::Shader_AddTranslucent(0x00901E8E, 0x01, 0x007B4C70, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    ctx.esp += 4 + 0xC;
}
DECOMP_FUNC(0004B000) {  // cdPropeller_AddToList
    decomp::Shader_AddTranslucent(0x00901E8D, 0x40, 0x007B4F50, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    ctx.esp += 4 + 0xC;
}
DECOMP_FUNC(0004B420) {  // cdDecal_AddToList
    decomp::Shader_AddOpaqueByClass(0x00901E8C, 0x10, 0x007B5220, 0x18, 0x00901F00, 0x80000000, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    ctx.esp += 4 + 0xC;
}
DECOMP_FUNC(0004BBC0) {  // cdChar_AddToList
    decomp::Shader_AddOpaqueByClass(0x00901E8C, 0x04, 0x007B54F0, 0x18, 0x00901F08, 0, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    ctx.esp += 4 + 0xC;
}
namespace decomp::exact {
}  // namespace decomp::exact
namespace decomp::exact {
static void Shader_AddOpaqueByClass(X86Context& c) {
    uint32_t ua = 0;
    if ((uint32_t(R8(0x901E8Du)) & 0x20u) != 0) goto loc_0004C370;  // 0004C307 jnz 0x0004C370
    c.eax = R32(0x9025A8u);  // 0004C309 mov eax, [0x009025A8]
    c.eax = c.eax + 0xFu;  // 0004C30E add eax, 0x0F
    c.eax = c.eax & 0xFFFFFFF0u;  // 0004C311 and eax, 0xFFFFFFF0
    ua = c.eax;
    c.ecx = c.eax + 0x18u;  // 0004C314 lea ecx, [eax+0x18]
    W32(0x9025A8u, c.ecx);  // 0004C317 mov [0x009025A8], ecx
    if (ua != 0) {  // 0004C31D jz 0x0004C33C
        c.edx = R32(c.esp + 0x4u);  // 0004C31F mov edx, [esp+0x04]
        c.ecx = R32(c.esp + 0x8u);  // 0004C323 mov ecx, [esp+0x08]
        W32(c.eax + 0xCu, c.edx);  // 0004C327 mov [eax+0x0C], edx
        c.edx = R32(c.esp + 0xCu);  // 0004C32A mov edx, [esp+0x0C]
        W32(c.eax + 0x10u, c.ecx);  // 0004C32E mov [eax+0x10], ecx
        W32(c.eax, 0x7B57C0u);  // 0004C331 mov dword ptr [eax], 0x7B57C0
        W32(c.eax + 0x14u, c.edx);  // 0004C337 mov [eax+0x14], edx
        goto loc_0004C33E;  // 0004C33A jmp 0x0004C33E
    }
    c.eax = 0u;  // 0004C33C xor eax, eax
loc_0004C33E:
    c.ecx = R32(0x901F10u);  // 0004C33E mov ecx, [0x00901F10]
    c.edx = R32(c.ecx + 0x8u);  // 0004C344 mov edx, [ecx+0x08]
    W32(c.eax + 0x8u, c.edx);  // 0004C347 mov [eax+0x08], edx
    c.ecx = R32(0x90259Cu);  // 0004C34A mov ecx, [0x0090259C]
    c.edx = R32(c.ecx + 0x304u);  // 0004C350 mov edx, [ecx+0x304]
    W32(c.eax + 0x4u, c.edx);  // 0004C356 mov [eax+0x04], edx
    c.ecx = R32(0x90259Cu);  // 0004C359 mov ecx, [0x0090259C]
    W32(c.ecx + 0x304u, c.eax);  // 0004C35F mov [ecx+0x304], eax
    c.eax = R32(0x90259Cu);  // 0004C365 mov eax, [0x0090259C]
    W32(c.eax + 0x30Cu, R32(c.eax + 0x30Cu) + 1u);  // 0004C36A inc [eax+0x30C]
loc_0004C370:
    return Ret(c, 0xC);  // 0004C370 ret 0x0C
}
}  // namespace decomp::exact
DECOMP_FUNC(0004C300) { decomp::exact::Shader_AddOpaqueByClass(ctx); }
namespace decomp::exact {
}  // namespace decomp::exact
namespace decomp::exact {
static void Shader_AddOpaqueByClass_0004CA70(X86Context& c) {
    uint32_t ua = 0;
    if ((uint32_t(R8(0x901E8Cu)) & 0x1u) != 0) goto loc_0004CAE0;  // 0004CA77 jnz 0x0004CAE0
    c.eax = R32(0x9025A8u);  // 0004CA79 mov eax, [0x009025A8]
    c.eax = c.eax + 0xFu;  // 0004CA7E add eax, 0x0F
    c.eax = c.eax & 0xFFFFFFF0u;  // 0004CA81 and eax, 0xFFFFFFF0
    ua = c.eax;
    c.ecx = c.eax + 0x18u;  // 0004CA84 lea ecx, [eax+0x18]
    W32(0x9025A8u, c.ecx);  // 0004CA87 mov [0x009025A8], ecx
    if (ua != 0) {  // 0004CA8D jz 0x0004CAAC
        c.edx = R32(c.esp + 0x4u);  // 0004CA8F mov edx, [esp+0x04]
        c.ecx = R32(c.esp + 0x8u);  // 0004CA93 mov ecx, [esp+0x08]
        W32(c.eax + 0xCu, c.edx);  // 0004CA97 mov [eax+0x0C], edx
        c.edx = R32(c.esp + 0xCu);  // 0004CA9A mov edx, [esp+0x0C]
        W32(c.eax + 0x10u, c.ecx);  // 0004CA9E mov [eax+0x10], ecx
        W32(c.eax, 0x7B5A90u);  // 0004CAA1 mov dword ptr [eax], 0x7B5A90
        W32(c.eax + 0x14u, c.edx);  // 0004CAA7 mov [eax+0x14], edx
        goto loc_0004CAAE;  // 0004CAAA jmp 0x0004CAAE
    }
    c.eax = 0u;  // 0004CAAC xor eax, eax
loc_0004CAAE:
    c.ecx = R32(0x901F18u);  // 0004CAAE mov ecx, [0x00901F18]
    c.edx = R32(c.ecx + 0x8u);  // 0004CAB4 mov edx, [ecx+0x08]
    W32(c.eax + 0x8u, c.edx);  // 0004CAB7 mov [eax+0x08], edx
    c.ecx = R32(0x90259Cu);  // 0004CABA mov ecx, [0x0090259C]
    c.edx = R32(c.ecx + 0x304u);  // 0004CAC0 mov edx, [ecx+0x304]
    W32(c.eax + 0x4u, c.edx);  // 0004CAC6 mov [eax+0x04], edx
    c.ecx = R32(0x90259Cu);  // 0004CAC9 mov ecx, [0x0090259C]
    W32(c.ecx + 0x304u, c.eax);  // 0004CACF mov [ecx+0x304], eax
    c.eax = R32(0x90259Cu);  // 0004CAD5 mov eax, [0x0090259C]
    W32(c.eax + 0x30Cu, R32(c.eax + 0x30Cu) + 1u);  // 0004CADA inc [eax+0x30C]
loc_0004CAE0:
    return Ret(c, 0xC);  // 0004CAE0 ret 0x0C
}
}  // namespace decomp::exact
DECOMP_FUNC(0004CA70) { decomp::exact::Shader_AddOpaqueByClass_0004CA70(ctx); }
namespace decomp::exact {
}  // namespace decomp::exact
namespace decomp::exact {
static void Shader_AddOpaqueByClass_0004D4A0(X86Context& c) {
    uint32_t ua = 0;
    if ((uint32_t(R8(0x901E8Eu)) & 0x8u) != 0) goto loc_0004D510;  // 0004D4A7 jnz 0x0004D510
    c.eax = R32(0x9025A8u);  // 0004D4A9 mov eax, [0x009025A8]
    c.eax = c.eax + 0xFu;  // 0004D4AE add eax, 0x0F
    c.eax = c.eax & 0xFFFFFFF0u;  // 0004D4B1 and eax, 0xFFFFFFF0
    ua = c.eax;
    c.ecx = c.eax + 0x60u;  // 0004D4B4 lea ecx, [eax+0x60]
    W32(0x9025A8u, c.ecx);  // 0004D4B7 mov [0x009025A8], ecx
    if (ua != 0) {  // 0004D4BD jz 0x0004D4DC
        c.edx = R32(c.esp + 0x4u);  // 0004D4BF mov edx, [esp+0x04]
        c.ecx = R32(c.esp + 0x8u);  // 0004D4C3 mov ecx, [esp+0x08]
        W32(c.eax + 0xCu, c.edx);  // 0004D4C7 mov [eax+0x0C], edx
        c.edx = R32(c.esp + 0xCu);  // 0004D4CA mov edx, [esp+0x0C]
        W32(c.eax + 0x10u, c.ecx);  // 0004D4CE mov [eax+0x10], ecx
        W32(c.eax, 0x7B5D70u);  // 0004D4D1 mov dword ptr [eax], 0x7B5D70
        W32(c.eax + 0x14u, c.edx);  // 0004D4D7 mov [eax+0x14], edx
        goto loc_0004D4DE;  // 0004D4DA jmp 0x0004D4DE
    }
    c.eax = 0u;  // 0004D4DC xor eax, eax
loc_0004D4DE:
    c.ecx = R32(0x901F20u);  // 0004D4DE mov ecx, [0x00901F20]
    c.edx = R32(c.ecx + 0x8u);  // 0004D4E4 mov edx, [ecx+0x08]
    W32(c.eax + 0x8u, c.edx);  // 0004D4E7 mov [eax+0x08], edx
    c.ecx = R32(0x90259Cu);  // 0004D4EA mov ecx, [0x0090259C]
    c.edx = R32(c.ecx + 0x304u);  // 0004D4F0 mov edx, [ecx+0x304]
    W32(c.eax + 0x4u, c.edx);  // 0004D4F6 mov [eax+0x04], edx
    c.ecx = R32(0x90259Cu);  // 0004D4F9 mov ecx, [0x0090259C]
    W32(c.ecx + 0x304u, c.eax);  // 0004D4FF mov [ecx+0x304], eax
    c.eax = R32(0x90259Cu);  // 0004D505 mov eax, [0x0090259C]
    W32(c.eax + 0x30Cu, R32(c.eax + 0x30Cu) + 1u);  // 0004D50A inc [eax+0x30C]
loc_0004D510:
    return Ret(c, 0xC);  // 0004D510 ret 0x0C
}
}  // namespace decomp::exact
DECOMP_FUNC(0004D4A0) { decomp::exact::Shader_AddOpaqueByClass_0004D4A0(ctx); }
namespace decomp::exact {
}  // namespace decomp::exact
namespace decomp::exact {
static void Shader_AddOpaqueByClass_0004DC20(X86Context& c) {
    uint32_t ua = 0;
    if ((uint32_t(R8(0x901E8Eu)) & 0x4u) != 0) goto loc_0004DC90;  // 0004DC27 jnz 0x0004DC90
    c.eax = R32(0x9025A8u);  // 0004DC29 mov eax, [0x009025A8]
    c.eax = c.eax + 0xFu;  // 0004DC2E add eax, 0x0F
    c.eax = c.eax & 0xFFFFFFF0u;  // 0004DC31 and eax, 0xFFFFFFF0
    ua = c.eax;
    c.ecx = c.eax + 0x18u;  // 0004DC34 lea ecx, [eax+0x18]
    W32(0x9025A8u, c.ecx);  // 0004DC37 mov [0x009025A8], ecx
    if (ua != 0) {  // 0004DC3D jz 0x0004DC5C
        c.edx = R32(c.esp + 0x4u);  // 0004DC3F mov edx, [esp+0x04]
        c.ecx = R32(c.esp + 0x8u);  // 0004DC43 mov ecx, [esp+0x08]
        W32(c.eax + 0xCu, c.edx);  // 0004DC47 mov [eax+0x0C], edx
        c.edx = R32(c.esp + 0xCu);  // 0004DC4A mov edx, [esp+0x0C]
        W32(c.eax + 0x10u, c.ecx);  // 0004DC4E mov [eax+0x10], ecx
        W32(c.eax, 0x7B6050u);  // 0004DC51 mov dword ptr [eax], 0x7B6050
        W32(c.eax + 0x14u, c.edx);  // 0004DC57 mov [eax+0x14], edx
        goto loc_0004DC5E;  // 0004DC5A jmp 0x0004DC5E
    }
    c.eax = 0u;  // 0004DC5C xor eax, eax
loc_0004DC5E:
    c.ecx = R32(0x901F28u);  // 0004DC5E mov ecx, [0x00901F28]
    c.edx = R32(c.ecx + 0x8u);  // 0004DC64 mov edx, [ecx+0x08]
    W32(c.eax + 0x8u, c.edx);  // 0004DC67 mov [eax+0x08], edx
    c.ecx = R32(0x90259Cu);  // 0004DC6A mov ecx, [0x0090259C]
    c.edx = R32(c.ecx + 0x304u);  // 0004DC70 mov edx, [ecx+0x304]
    W32(c.eax + 0x4u, c.edx);  // 0004DC76 mov [eax+0x04], edx
    c.ecx = R32(0x90259Cu);  // 0004DC79 mov ecx, [0x0090259C]
    W32(c.ecx + 0x304u, c.eax);  // 0004DC7F mov [ecx+0x304], eax
    c.eax = R32(0x90259Cu);  // 0004DC85 mov eax, [0x0090259C]
    W32(c.eax + 0x30Cu, R32(c.eax + 0x30Cu) + 1u);  // 0004DC8A inc [eax+0x30C]
loc_0004DC90:
    return Ret(c, 0xC);  // 0004DC90 ret 0x0C
}
}  // namespace decomp::exact
DECOMP_FUNC(0004DC20) { decomp::exact::Shader_AddOpaqueByClass_0004DC20(ctx); }
namespace decomp::exact {
static void Shader_AddOpaqueByClass_0004E310(X86Context& c) {
    uint32_t ua = 0;
    SetLow8(c.eax, uint32_t(R8(0x901E8Du)));  // 0004E310 mov al, byte ptr [0x00901E8D]
    if (int8_t((c.eax & 0xFF)) < 0) goto loc_0004E380;  // 0004E317 js 0x0004E380
    c.eax = R32(0x9025A8u);  // 0004E319 mov eax, [0x009025A8]
    c.eax = c.eax + 0xFu;  // 0004E31E add eax, 0x0F
    c.eax = c.eax & 0xFFFFFFF0u;  // 0004E321 and eax, 0xFFFFFFF0
    ua = c.eax;
    c.ecx = c.eax + 0x18u;  // 0004E324 lea ecx, [eax+0x18]
    W32(0x9025A8u, c.ecx);  // 0004E327 mov [0x009025A8], ecx
    if (ua != 0) {  // 0004E32D jz 0x0004E34C
        c.edx = R32(c.esp + 0x4u);  // 0004E32F mov edx, [esp+0x04]
        c.ecx = R32(c.esp + 0x8u);  // 0004E333 mov ecx, [esp+0x08]
        W32(c.eax + 0xCu, c.edx);  // 0004E337 mov [eax+0x0C], edx
        c.edx = R32(c.esp + 0xCu);  // 0004E33A mov edx, [esp+0x0C]
        W32(c.eax + 0x10u, c.ecx);  // 0004E33E mov [eax+0x10], ecx
        W32(c.eax, 0x7B6330u);  // 0004E341 mov dword ptr [eax], 0x7B6330
        W32(c.eax + 0x14u, c.edx);  // 0004E347 mov [eax+0x14], edx
        goto loc_0004E34E;  // 0004E34A jmp 0x0004E34E
    }
    c.eax = 0u;  // 0004E34C xor eax, eax
loc_0004E34E:
    c.ecx = R32(0x901F30u);  // 0004E34E mov ecx, [0x00901F30]
    c.edx = R32(c.ecx + 0x8u);  // 0004E354 mov edx, [ecx+0x08]
    W32(c.eax + 0x8u, c.edx);  // 0004E357 mov [eax+0x08], edx
    c.ecx = R32(0x90259Cu);  // 0004E35A mov ecx, [0x0090259C]
    c.edx = R32(c.ecx + 0x304u);  // 0004E360 mov edx, [ecx+0x304]
    W32(c.eax + 0x4u, c.edx);  // 0004E366 mov [eax+0x04], edx
    c.ecx = R32(0x90259Cu);  // 0004E369 mov ecx, [0x0090259C]
    W32(c.ecx + 0x304u, c.eax);  // 0004E36F mov [ecx+0x304], eax
    c.eax = R32(0x90259Cu);  // 0004E375 mov eax, [0x0090259C]
    W32(c.eax + 0x30Cu, R32(c.eax + 0x30Cu) + 1u);  // 0004E37A inc [eax+0x30C]
loc_0004E380:
    return Ret(c, 0xC);  // 0004E380 ret 0x0C
}
}  // namespace decomp::exact
DECOMP_FUNC(0004E310) { decomp::exact::Shader_AddOpaqueByClass_0004E310(ctx); }
namespace decomp::exact {
}  // namespace decomp::exact
namespace decomp::exact {
static void Shader_AddOpaqueWater(X86Context& c) {
    uint32_t ua = 0;
    if ((uint32_t(R8(0x901E8Du)) & 0x10u) != 0) goto loc_0004E87B;  // 0004E817 jnz 0x0004E87B
    c.eax = R32(0x9025A8u);  // 0004E819 mov eax, [0x009025A8]
    c.eax = c.eax + 0xFu;  // 0004E81E add eax, 0x0F
    c.eax = c.eax & 0xFFFFFFF0u;  // 0004E821 and eax, 0xFFFFFFF0
    ua = c.eax;
    c.ecx = c.eax + 0x18u;  // 0004E824 lea ecx, [eax+0x18]
    W32(0x9025A8u, c.ecx);  // 0004E827 mov [0x009025A8], ecx
    if (ua != 0) {  // 0004E82D jz 0x0004E84C
        c.edx = R32(c.esp + 0x4u);  // 0004E82F mov edx, [esp+0x04]
        c.ecx = R32(c.esp + 0x8u);  // 0004E833 mov ecx, [esp+0x08]
        W32(c.eax + 0xCu, c.edx);  // 0004E837 mov [eax+0x0C], edx
        c.edx = R32(c.esp + 0xCu);  // 0004E83A mov edx, [esp+0x0C]
        W32(c.eax + 0x10u, c.ecx);  // 0004E83E mov [eax+0x10], ecx
        W32(c.eax + 0x14u, c.edx);  // 0004E841 mov [eax+0x14], edx
        W32(c.eax, 0x7B661Cu);  // 0004E844 mov dword ptr [eax], 0x7B661C
        goto loc_0004E84E;  // 0004E84A jmp 0x0004E84E
    }
    c.eax = 0u;  // 0004E84C xor eax, eax
loc_0004E84E:
    W32(c.eax + 0x8u, 0xFFFFFFFEu);  // 0004E84E mov dword ptr [eax+0x08], 0xFFFFFFFE
    c.ecx = R32(0x90259Cu);  // 0004E855 mov ecx, [0x0090259C]
    c.edx = R32(c.ecx + 0x304u);  // 0004E85B mov edx, [ecx+0x304]
    W32(c.eax + 0x4u, c.edx);  // 0004E861 mov [eax+0x04], edx
    c.ecx = R32(0x90259Cu);  // 0004E864 mov ecx, [0x0090259C]
    W32(c.ecx + 0x304u, c.eax);  // 0004E86A mov [ecx+0x304], eax
    c.eax = R32(0x90259Cu);  // 0004E870 mov eax, [0x0090259C]
    W32(c.eax + 0x30Cu, R32(c.eax + 0x30Cu) + 1u);  // 0004E875 inc [eax+0x30C]
loc_0004E87B:
    return Ret(c, 0xC);  // 0004E87B ret 0x0C
}
}  // namespace decomp::exact
DECOMP_FUNC(0004E810) { decomp::exact::Shader_AddOpaqueWater(ctx); }
DECOMP_FUNC(0004EEF0) {  // cdOcean_AddToList
    decomp::Shader_AddOpaqueWater(0x00901E8D, 0x04, 0x007B6600, 0xFFFFFFFE, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    ctx.esp += 4 + 0xC;
}
DECOMP_FUNC(00051070) {  // cdWater_AddToList
    decomp::Shader_AddOpaqueWater(0x00901E8E, 0x20, 0x007B6BD0, 0xFFFFFFFF, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    ctx.esp += 4 + 0xC;
}
DECOMP_FUNC(00051970) {  // cdWorldBlend_AddToList
    decomp::cdWorldBlend_AddToList(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    ctx.esp += 4 + 0xC;
}
DECOMP_FUNC(000532A0) {  // cdWorld_AddToList
    decomp::cdWorld_AddToList(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    ctx.esp += 4 + 0xC;
}
DECOMP_FUNC(00052B10) {  // cdWorldVertexLit_AddToList
    decomp::Shader_AddOpaqueByClass(0x00901E8F, 0x01, 0x007B7190, 0x18, 0x00901F60, 0, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    ctx.esp += 4 + 0xC;
}
DECOMP_FUNC(00054360) {  // cdBackground_AddToList
    decomp::Shader_AddOpaqueByClass(0x00901E8C, 0x02, 0x007B7740, 0x18, 0x00901F78, 0, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    ctx.esp += 4 + 0xC;
}
DECOMP_FUNC(00055330) {  // cdSky_AddToList
    decomp::cdSky_AddToList(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    ctx.esp += 4 + 0xC;
}
DECOMP_FUNC(00047ED0) {  // cdGunSightVertexIter_Clone
    ctx.eax = decomp::VertexIter_Clone(ctx.ecx, 0x00042C10, 0x007B444C, 0x007B4430);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00048630) {  // cdGunVertexIter_Clone
    ctx.eax = decomp::VertexIter_Clone(ctx.ecx, 0x00042C10, 0x007B4724, 0x007B4708);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00049220) {  // cdGlassVertexIter_Clone
    ctx.eax = decomp::VertexIter_Clone(ctx.ecx, 0x00042C10, 0x007B49F4, 0x007B49D8);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(0004A990) {  // cdSimpleAlphaVertexIter_Clone
    ctx.eax = decomp::VertexIter_Clone(ctx.ecx, 0x00042C10, 0x007B4CDC, 0x007B4CC0);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(0004B110) {  // cdPropellerVertexIter_Clone
    ctx.eax = decomp::VertexIter_Clone(ctx.ecx, 0x00042C10, 0x007B4FB8, 0x007B4F9C);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(0004B8D0) {  // cdDecalVertexIter_Clone
    ctx.eax = decomp::VertexIter_Clone(ctx.ecx, 0x00042C10, 0x007B5284, 0x007B5268);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(0004C010) {  // cdCharVertexIter_Clone
    ctx.eax = decomp::VertexIter_Clone(ctx.ecx, 0x00042C10, 0x007B554C, 0x007B5530);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(0004C780) {  // cdPrelitVertexIter_Clone
    ctx.eax = decomp::VertexIter_Clone(ctx.ecx, 0x00042C10, 0x007B5828, 0x007B580C);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(0004D110) {  // cdAirplaneMetalVertexIter_Clone
    ctx.eax = decomp::VertexIter_Clone(ctx.ecx, 0x00042C10, 0x007B5AFC, 0x007B5AE0);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(0004D910) {  // cdSimpleUVAnimVertexIter_Clone
    ctx.eax = decomp::VertexIter_Clone(ctx.ecx, 0x00042C10, 0x007B5DDC, 0x007B5DC0);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(0004E000) {  // cdSimplePrelitVertexIter_Clone
    ctx.eax = decomp::VertexIter_Clone(ctx.ecx, 0x00042C10, 0x007B60BC, 0x007B60A0);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(0004E760) {  // cdSimpleVertexIter_Clone
    ctx.eax = decomp::VertexIter_Clone(ctx.ecx, 0x00042C10, 0x007B6398, 0x007B637C);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(0004EBB0) {  // cdRiverVertexIter_Clone
    ctx.eax = decomp::VertexIter_Clone(ctx.ecx, 0x00042C10, 0x007B66C0, 0x007B66A4);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00050D80) {  // cdOceanVertexIter_Clone
    ctx.eax = decomp::VertexIter_Clone(ctx.ecx, 0x00042C10, 0x007B6960, 0x007B6944);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(000515A0) {  // cdWaterVertexIter_Clone
    ctx.eax = decomp::VertexIter_Clone(ctx.ecx, 0x00042C10, 0x007B6C34, 0x007B6C18);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(000527E0) {  // cdWorldBlendVertexIter_Clone
    ctx.eax = decomp::VertexIter_Clone(ctx.ecx, 0x00042C10, 0x007B6F0C, 0x007B6EF0);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00052ED0) {  // cdWorldVertexLitVertexIter_Clone
    ctx.eax = decomp::VertexIter_Clone(ctx.ecx, 0x00042C10, 0x007B7200, 0x007B71E4);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00054050) {  // cdWorldVertexIter_Clone
    ctx.eax = decomp::VertexIter_Clone(ctx.ecx, 0x00042C10, 0x007B74D4, 0x007B74B8);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00054730) {  // cdBackgroundVertexIter_Clone
    ctx.eax = decomp::VertexIter_Clone(ctx.ecx, 0x00042C10, 0x007B77AC, 0x007B7790);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00055400) {  // cdSkyVertexIter_Clone
    ctx.eax = decomp::VertexIter_Clone(ctx.ecx, 0x00042C10, 0x007B7A88, 0x007B7A6C);
    decomp::ReturnCdecl(ctx);
}
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
static void VertexIter_Clone(X86Context& c) {
    Push(c, c.esi);  // 0006E920 push esi
    Push(c, 0xCu);  // 0006E921 push 0x0C
    c.esi = c.ecx;  // 0006E923 mov esi, ecx
    CallAt(c, 0x00011040, 0x0006E92A);  // 0006E925 call 0x00011040
    c.esp = c.esp + 0x4u;  // 0006E92A add esp, 0x04
    if (c.eax != 0) {  // 0006E92F jz 0x0006E94B
        W32(c.eax, 0x7BE7C0u);  // 0006E931 mov dword ptr [eax], 0x7BE7C0
        c.ecx = R32(c.esi + 0x4u);  // 0006E937 mov ecx, [esi+0x04]
        W32(c.eax + 0x4u, c.ecx);  // 0006E93A mov [eax+0x04], ecx
        c.edx = R32(c.esi + 0x8u);  // 0006E93D mov edx, [esi+0x08]
        W32(c.eax + 0x8u, c.edx);  // 0006E940 mov [eax+0x08], edx
        W32(c.eax, 0x7BE7D8u);  // 0006E943 mov dword ptr [eax], 0x7BE7D8
        c.esi = Pop(c);  // 0006E949 pop esi
        return Ret(c);  // 0006E94A ret
    }
    c.eax = 0u;  // 0006E94B xor eax, eax
    c.esi = Pop(c);  // 0006E94D pop esi
    return Ret(c);  // 0006E94E ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0006E920) { decomp::exact::VertexIter_Clone(ctx); }
DECOMP_FUNC(00047EA0) {  // cdGunSight_NewVertexIter
    ctx.eax = decomp::Shader_NewVertexIter(decomp::Arg(ctx, 0), ctx.ecx, 0x007B4430);
    ctx.esp += 4 + 4;
}
DECOMP_FUNC(00048600) {  // cdGun_NewVertexIter
    ctx.eax = decomp::Shader_NewVertexIter(decomp::Arg(ctx, 0), ctx.ecx, 0x007B4708);
    ctx.esp += 4 + 4;
}
DECOMP_FUNC(000491F0) {  // cdGlass_NewVertexIter
    ctx.eax = decomp::Shader_NewVertexIter(decomp::Arg(ctx, 0), ctx.ecx, 0x007B49D8);
    ctx.esp += 4 + 4;
}
DECOMP_FUNC(0004A960) {  // cdSimpleAlpha_NewVertexIter
    ctx.eax = decomp::Shader_NewVertexIter(decomp::Arg(ctx, 0), ctx.ecx, 0x007B4CC0);
    ctx.esp += 4 + 4;
}
DECOMP_FUNC(0004B0E0) {  // cdPropeller_NewVertexIter
    ctx.eax = decomp::Shader_NewVertexIter(decomp::Arg(ctx, 0), ctx.ecx, 0x007B4F9C);
    ctx.esp += 4 + 4;
}
DECOMP_FUNC(0004B8A0) {  // cdDecal_NewVertexIter
    ctx.eax = decomp::Shader_NewVertexIter(decomp::Arg(ctx, 0), ctx.ecx, 0x007B5268);
    ctx.esp += 4 + 4;
}
DECOMP_FUNC(0004BFE0) {  // cdChar_NewVertexIter
    ctx.eax = decomp::Shader_NewVertexIter(decomp::Arg(ctx, 0), ctx.ecx, 0x007B5530);
    ctx.esp += 4 + 4;
}
DECOMP_FUNC(0004C750) {  // cdPrelit_NewVertexIter
    ctx.eax = decomp::Shader_NewVertexIter(decomp::Arg(ctx, 0), ctx.ecx, 0x007B580C);
    ctx.esp += 4 + 4;
}
DECOMP_FUNC(0004D0E0) {  // cdAirplaneMetal_NewVertexIter
    ctx.eax = decomp::Shader_NewVertexIter(decomp::Arg(ctx, 0), ctx.ecx, 0x007B5AE0);
    ctx.esp += 4 + 4;
}
DECOMP_FUNC(0004D8E0) {  // cdSimpleUVAnim_NewVertexIter
    ctx.eax = decomp::Shader_NewVertexIter(decomp::Arg(ctx, 0), ctx.ecx, 0x007B5DC0);
    ctx.esp += 4 + 4;
}
DECOMP_FUNC(0004DFD0) {  // cdSimplePrelit_NewVertexIter
    ctx.eax = decomp::Shader_NewVertexIter(decomp::Arg(ctx, 0), ctx.ecx, 0x007B60A0);
    ctx.esp += 4 + 4;
}
DECOMP_FUNC(0004E730) {  // cdSimple_NewVertexIter
    ctx.eax = decomp::Shader_NewVertexIter(decomp::Arg(ctx, 0), ctx.ecx, 0x007B637C);
    ctx.esp += 4 + 4;
}
DECOMP_FUNC(0004EB80) {  // cdRiver_NewVertexIter
    ctx.eax = decomp::Shader_NewVertexIter(decomp::Arg(ctx, 0), ctx.ecx, 0x007B66A4);
    ctx.esp += 4 + 4;
}
DECOMP_FUNC(00051570) {  // cdWater_NewVertexIter
    ctx.eax = decomp::Shader_NewVertexIter(decomp::Arg(ctx, 0), ctx.ecx, 0x007B6C18);
    ctx.esp += 4 + 4;
}
DECOMP_FUNC(000527B0) {  // cdWorldBlend_NewVertexIter
    ctx.eax = decomp::Shader_NewVertexIter(decomp::Arg(ctx, 0), ctx.ecx, 0x007B6EF0);
    ctx.esp += 4 + 4;
}
DECOMP_FUNC(00052EA0) {  // cdWorldVertexLit_NewVertexIter
    ctx.eax = decomp::Shader_NewVertexIter(decomp::Arg(ctx, 0), ctx.ecx, 0x007B71E4);
    ctx.esp += 4 + 4;
}
DECOMP_FUNC(00054020) {  // cdWorld_NewVertexIter
    ctx.eax = decomp::Shader_NewVertexIter(decomp::Arg(ctx, 0), ctx.ecx, 0x007B74B8);
    ctx.esp += 4 + 4;
}
DECOMP_FUNC(00054700) {  // cdBackground_NewVertexIter
    ctx.eax = decomp::Shader_NewVertexIter(decomp::Arg(ctx, 0), ctx.ecx, 0x007B7790);
    ctx.esp += 4 + 4;
}

// the classes' shader tables filled from their program tables (cdecl; the vertex ones take the declaration);
// eax and ecx (and edx) as the last nglPixelShader_Init or nglVertexShader_Init leaves them
DECOMP_FUNC(00049060) {  // cdGlass_InitVertexShaders
    const uint32_t declaration = decomp::Arg(ctx, 0);
    decomp::Shader_InitVertexShaders(0x00901FD8, 0x0089A6DC, 4, declaration);
    ctx.eax = 0x00901FF0, ctx.ecx = decomp::title_global<uint32_t>(0x0089A6E8), ctx.edx = declaration;
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(000490A0) {  // cdGlass_InitPixelShaders
    decomp::Shader_InitPixelShaders(0x00901FD0, 0x0089A8D0, 2);
    ctx.eax = decomp::title_global<uint32_t>(0x0089A8D4), ctx.ecx = 0x00901FD4;
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(0004A8A0) {  // cdSimpleAlpha_InitVertexShaders
    const uint32_t declaration = decomp::Arg(ctx, 0);
    decomp::Shader_InitVertexShaders(0x00902000, 0x0089ABDC, 2, declaration);
    ctx.eax = 0x00902008, ctx.ecx = decomp::title_global<uint32_t>(0x0089ABE0), ctx.edx = declaration;
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(0004A8E0) {  // cdSimpleAlpha_InitPixelShaders
    decomp::Shader_InitPixelShaders(0x00902010, 0x0089ADC8, 2);
    ctx.eax = decomp::title_global<uint32_t>(0x0089ADCC), ctx.ecx = 0x00902014;
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(0004A910) {  // cdSimpleAlpha_InitPixelShaders2
    decomp::Shader_InitPixelShaders(0x00902018, 0x0089AFB0, 2);
    ctx.eax = decomp::title_global<uint32_t>(0x0089AFB4), ctx.ecx = 0x0090201C;
    decomp::ReturnCdecl(ctx);
}
namespace decomp::exact {
static void Shader_InitPixelShaders(X86Context& c) {
    Push(c, c.esi);  // 0004E7C0 push esi
    Push(c, c.edi);  // 0004E7C1 push edi
    c.esi = 0u;  // 0004E7C2 xor esi, esi
    c.edi = 0x8u;  // 0004E7C4 mov edi, 0x08
    c.esp = c.esp;  // 0004E7C9 lea esp, [esp]
loc_0004E7D0:
    c.eax = R32(c.esi + 0x89D8F8u);  // 0004E7D0 mov eax, [esi+0x89D8F8]
    Push(c, c.eax);  // 0004E7D6 push eax
    c.ecx = c.esi + 0x9020C8u;  // 0004E7D7 lea ecx, [esi+0x9020C8]
    Push(c, c.ecx);  // 0004E7DD push ecx
    CallAt(c, 0x00076210, 0x0004E7E3);  // 0004E7DE call 0x00076210
    c.esp = c.esp + 0x8u;  // 0004E7E3 add esp, 0x08
    c.esi = c.esi + 0x4u;  // 0004E7E6 add esi, 0x04
    c.edi = c.edi - 1u;  // 0004E7E9 dec edi
    if (c.edi != 0) goto loc_0004E7D0;  // 0004E7EA jnz 0x0004E7D0
    c.edi = Pop(c);  // 0004E7EC pop edi
    c.esi = Pop(c);  // 0004E7ED pop esi
    return Ret(c);  // 0004E7EE ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0004E7C0) { decomp::exact::Shader_InitPixelShaders(ctx); }
DECOMP_FUNC(000508E0) {  // cdOcean_InitPixelShaders
    decomp::Shader_InitPixelShaders(0x009020F4, 0x0089E588, 8);
    ctx.eax = decomp::title_global<uint32_t>(0x0089E5A4), ctx.ecx = 0x00902110;
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00052600) {  // cdWorldBlend_InitVertexShaders
    const uint32_t declaration = decomp::Arg(ctx, 0);
    decomp::Shader_InitVertexShaders(0x009021B4, 0x0089EC3C, 2, declaration);
    ctx.eax = 0x009021BC, ctx.ecx = decomp::title_global<uint32_t>(0x0089EC40), ctx.edx = declaration;
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00052640) {  // cdWorldBlend_InitVertexShaders2
    const uint32_t declaration = decomp::Arg(ctx, 0);
    decomp::Shader_InitVertexShaders(0x009021C4, 0x0089F084, 2, declaration);
    ctx.eax = 0x009021CC, ctx.ecx = decomp::title_global<uint32_t>(0x0089F088), ctx.edx = declaration;
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00052680) {  // cdWorldBlend_InitPixelShaders
    decomp::Shader_InitPixelShaders(0x009021D4, 0x0089F450, 4);
    ctx.eax = decomp::title_global<uint32_t>(0x0089F45C), ctx.ecx = 0x009021E0;
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(000526B0) {  // cdWorldBlend_InitPixelShaders2
    decomp::Shader_InitPixelShaders(0x009021E4, 0x0089F640, 2);
    ctx.eax = decomp::title_global<uint32_t>(0x0089F644), ctx.ecx = 0x009021E8;
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00053F20) {  // cdWorld_InitVertexShaders
    const uint32_t declaration = decomp::Arg(ctx, 0);
    decomp::Shader_InitVertexShaders(0x00902208, 0x0089FC4C, 2, declaration);
    ctx.eax = 0x00902210, ctx.ecx = decomp::title_global<uint32_t>(0x0089FC50), ctx.edx = declaration;
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00053F60) {  // cdWorld_InitVertexShaders2
    const uint32_t declaration = decomp::Arg(ctx, 0);
    decomp::Shader_InitVertexShaders(0x0090221C, 0x008A0094, 2, declaration);
    ctx.eax = 0x00902224, ctx.ecx = decomp::title_global<uint32_t>(0x008A0098), ctx.edx = declaration;
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00053FA0) {  // cdWorld_InitPixelShaders
    decomp::Shader_InitPixelShaders(0x0090222C, 0x008A0460, 4);
    ctx.eax = decomp::title_global<uint32_t>(0x008A046C), ctx.ecx = 0x00902238;
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00053FD0) {  // cdWorld_InitPixelShaders2
    decomp::Shader_InitPixelShaders(0x0090223C, 0x008A0650, 2);
    ctx.eax = decomp::title_global<uint32_t>(0x008A0654), ctx.ecx = 0x00902240;
    decomp::ReturnCdecl(ctx);
}
namespace decomp {

// an ocean wave set (ecx) given its defaults: +0 (0, c, c, 0) with c the constant at 0x0083eb24; the 4-float
// vectors at +0x10, +0x20, +0x50, +0x60, +0x70, +0xa0, +0xb0, +0xc0 the vector at 0x007b32d0; +0x80 and +0x90 the
// one at 0x007b3290; +0x30 and +0x40 four copies of the constant at 0x0083f194
void cdOcean_WaveSet_SetDefaults(uint32_t set) {
    const uint32_t c = title_global<uint32_t>(0x0083EB24);
    at<uint32_t>(set, 0) = 0;
    at<uint32_t>(set, 4) = c;
    at<uint32_t>(set, 8) = c;
    at<uint32_t>(set, 0xC) = 0;
    const uint32_t splat = title_global<uint32_t>(0x0083F194);
    const uint32_t from[12] = {0x007B32D0, 0x007B32D0, 0, 0, 0x007B32D0, 0x007B32D0, 0x007B32D0, 0x007B3290, 0x007B3290,
                               0x007B32D0, 0x007B32D0, 0x007B32D0};
    for (uint32_t v = 0; v < 12; v++) {
        for (uint32_t i = 0; i < 4; i++) at<uint32_t>(set, 0x10 + v * 0x10 + i * 4) = from[v] ? title_global<uint32_t>(from[v] + i * 4) : splat;
    }
}

// the ocean's four wave sets (0x00901b30, 0xd0 bytes each) given their defaults
void cdOcean_ResetWaveSets() {
    for (uint32_t set = kWaveSets; set < 0x00901E70; set += 0xD0) cdOcean_WaveSet_SetDefaults(set);
}

// a wave set's pair of floats at `base` + which * 8 (which 0..count-1; any other is ignored). Returns whether set
bool cdOcean_SetWaveSetPair(uint32_t base, uint32_t count, uint32_t set, uint32_t which, uint32_t x, uint32_t y) {
    if (which >= count) return false;
    at<uint32_t>(base + which * 8, set * 0xD0) = x;
    at<uint32_t>(base + which * 8 + 4, set * 0xD0) = y;
    return true;
}

// whether two strings with lengths match: lengths equal (or the second negative, unknown) and the first `len_a`
// bytes the same
bool Str_EqualN(uint32_t a, int32_t len_a, uint32_t b, int32_t len_b) {
    if (len_a != len_b && len_b >= 0) return false;
    for (uint32_t i = 0, n = uint32_t(len_a); n != 0; i++, n--) {
        if (at<uint8_t>(a, i) != at<uint8_t>(b, i)) return false;
    }
    return true;
}
}  // namespace

// cdOcean_WaveSet_SetDefaults (ecx the set): eax and edx the last two words of 0x007b32d0, ecx the set + 0xc0, xmm0
// four copies of 0x0083f194, xmm1 0x0083eb24
static void WaveSetDefaultsRegs(X86Context& ctx, uint32_t set) {
    ctx.eax = decomp::title_global<uint32_t>(0x007B32D8), ctx.edx = decomp::title_global<uint32_t>(0x007B32DC);
    ctx.ecx = set + 0xC0;
    for (int i = 0; i < 4; i++) ctx.xmm[0].u[i] = decomp::title_global<uint32_t>(0x0083F194);
    ctx.xmm[1].u[0] = decomp::title_global<uint32_t>(0x0083EB24), ctx.xmm[1].u[1] = ctx.xmm[1].u[2] = ctx.xmm[1].u[3] = 0;
}
DECOMP_FUNC(000449B0) {
    const uint32_t set = ctx.ecx;
    decomp::cdOcean_WaveSet_SetDefaults(set);
    WaveSetDefaultsRegs(ctx, set);
    decomp::ReturnCdecl(ctx);
}

// cdOcean_ResetWaveSets: the registers as the last set's defaults leave them
DECOMP_FUNC(00044EB0) {
    decomp::cdOcean_ResetWaveSets();
    WaveSetDefaultsRegs(ctx, 0x00901E70 - 0xD0);
    decomp::ReturnCdecl(ctx);
}

// the ocean's pair setters (set, which, x, y; cdecl): set, eax the set's offset and xmm0 y; ignored, eax which - 2
// (the three-way ones, as their switch leaves it) or which, xmm0 unchanged
static void OceanPair(X86Context& ctx, uint32_t base, uint32_t count) {
    const uint32_t set = decomp::Arg(ctx, 0), which = decomp::Arg(ctx, 1), y = decomp::Arg(ctx, 3);
    if (decomp::cdOcean_SetWaveSetPair(base, count, set, which, decomp::Arg(ctx, 2), y)) {
        ctx.eax = set * 0xD0;
        ctx.xmm[0].u[0] = y, ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    } else {
        ctx.eax = count == 3 ? which - 2 : which;
    }
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00044C10) { OceanPair(ctx, 0x00901B40, 3); }  // cdOcean_SetWaveSetVec10
DECOMP_FUNC(00044CA0) { OceanPair(ctx, 0x00901B60, 3); }  // cdOcean_SetWaveSetVec30
DECOMP_FUNC(00044D30) { OceanPair(ctx, 0x00901B80, 4); }  // cdOcean_SetWaveOrigin

// Str_EqualN (a, len_a, b, len_b; cdecl): al the answer; eax's upper bytes those of len_b (lengths differ) or of the
// pointer past the last byte compared, cl and dl the last bytes compared
DECOMP_FUNC(000442A0) {
    using decomp::Arg;
    const uint32_t a = Arg(ctx, 0), b = Arg(ctx, 2);
    const int32_t len_a = int32_t(Arg(ctx, 1)), len_b = int32_t(Arg(ctx, 3));
    const bool equal = decomp::Str_EqualN(a, len_a, b, len_b);
    if (len_a != len_b && len_b >= 0) {
        ctx.eax = uint32_t(len_b) & ~0xFFu;
    } else {
        uint32_t i = 0;
        if (len_a != 0) {
            // the bytes compared up to and with the first that differs (all of them when none does)
            do {
                ctx.ecx = (ctx.ecx & ~0xFFu) | decomp::at<uint8_t>(a, i);
                ctx.edx = (ctx.edx & ~0xFFu) | decomp::at<uint8_t>(b, i);
                i++;
            } while (uint8_t(ctx.ecx) == uint8_t(ctx.edx) && uint32_t(len_a) - i != 0);
        }
        ctx.eax = ((a + i) & ~0xFFu) | (equal ? 1 : 0);
    }
    decomp::ReturnCdecl(ctx);
}
namespace decomp {

uint32_t nglSkipList_RandomLevel(uint32_t bits, uint32_t left);  // ngl.cpp

// cdSimpleAlpha's debug pulse colour (four floats at 0x0089b020) each clamped to 0 .. the constant at 0x007b4c68
// (a NaN kept). Returns the four
void cdSimpleAlpha_ClampDebugPulse(float out[4]) {
    const float top = g(0x007B4C68);
    for (uint32_t i = 0; i < 4; i++) {
        float v = title_global<float>(0x0089B020 + i * 4);
        if (0.0f > v) v = 0.0f;
        else if (v > top) v = top;
        out[i] = v;
    }
    for (uint32_t i = 0; i < 4; i++) title_global<float>(0x0089B020 + i * 4) = out[i];
}
}  // namespace

// ShaderCache_RandomLevel (ecx the cache: pairs left +8, bits +0xc): eax the level
DECOMP_FUNC(00093C30) {
    ctx.eax = decomp::nglSkipList_RandomLevel(ctx.ecx + 0xC, ctx.ecx + 8);
    decomp::ReturnCdecl(ctx);
}

// cdSimpleAlpha_ClampDebugPulse: xmm0 the fourth, xmm1 0, xmm2 the first, xmm5 the second, xmm4 the third, xmm3 the
// fourth as it was
DECOMP_FUNC(00049C30) {
    const uint32_t fourth = decomp::title_global<uint32_t>(0x0089B02C);
    float v[4];
    decomp::cdSimpleAlpha_ClampDebugPulse(v);
    X86Xmm* const regs[4] = {&ctx.xmm[2], &ctx.xmm[5], &ctx.xmm[4], &ctx.xmm[0]};
    for (int i = 0; i < 4; i++) regs[i]->u[0] = decomp::Bits(v[i]), regs[i]->u[1] = regs[i]->u[2] = regs[i]->u[3] = 0;
    for (int i = 0; i < 4; i++) ctx.xmm[1].u[i] = 0;
    ctx.xmm[3].u[0] = fourth, ctx.xmm[3].u[1] = ctx.xmm[3].u[2] = ctx.xmm[3].u[3] = 0;
    decomp::ReturnCdecl(ctx);
}
namespace decomp {

// a cdDebug material: its shader (+4) the cdDebug shader (0x00901ec4), its other words (+0, +8 .. +0x14) 0
void cdDebug_InitMaterial(uint32_t material) {
    at<uint32_t>(material, 0) = 0;
    at<uint32_t>(material, 4) = title_global<uint32_t>(0x00901EC4);
    for (uint32_t off = 8; off <= 0x14; off += 4) at<uint32_t>(material, off) = 0;
}

// a ShaderPCUV material: its three parameters at +0x1c, +0x20, +0x24 and its shader (+4) ShaderPCUV's (0x00901ecc)
void ShaderPCUV_InitMaterial(uint32_t material, uint32_t a, uint32_t b, uint32_t c) {
    at<uint32_t>(material, 0x1C) = a;
    at<uint32_t>(material, 0x20) = b;
    at<uint32_t>(material, 0x24) = c;
    at<uint32_t>(material, 4) = title_global<uint32_t>(0x00901ECC);
}
}  // namespace

// cdDebug_InitMaterial (ecx the material): eax the material, ecx 0, edx the shader
DECOMP_FUNC(00046870) {
    const uint32_t material = ctx.ecx;
    decomp::cdDebug_InitMaterial(material);
    ctx.eax = material, ctx.ecx = 0, ctx.edx = decomp::at<uint32_t>(material, 4);
    decomp::ReturnCdecl(ctx);
}

// ShaderPCUV_InitMaterial (ecx the material; a, b, c; ret 0xc): eax the material, ecx c, edx the shader
DECOMP_FUNC(00047200) {
    const uint32_t material = ctx.ecx, c = decomp::Arg(ctx, 2);
    decomp::ShaderPCUV_InitMaterial(material, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), c);
    ctx.eax = material, ctx.ecx = c, ctx.edx = decomp::at<uint32_t>(material, 4);
    ctx.esp += 4 + 0xC;
}
namespace decomp {

// the texture frame (0x009026fc) of a shader's material (`self` +0xc; its frame set at +0x8c: a 64-bit mask of the
// frames it has, then the frames from +8): the one for the frame index at 0x00902918 when the mask has it (the
// index's bit as the game's code tests it: 1 << (index & 31) sign-extended to 64 bits), else the current scene's
// default texture (+0x3d4)
uint32_t nglSetTextureAnimFrame(uint32_t self) {
    const uint32_t set = at<uint32_t>(at<uint32_t>(self, 0xC), 0x8C);
    const uint32_t index = title_global<uint32_t>(0x00902918);
    const uint32_t lo = 1u << (index & 31), hi = int32_t(lo) < 0 ? 0xFFFFFFFFu : 0;
    uint32_t frame;
    if ((at<uint32_t>(set, 0) & lo) == lo && (at<uint32_t>(set, 4) & hi) == hi) {
        frame = at<uint32_t>(set, 8 + index * 4);
    } else {
        frame = at<uint32_t>(title_global<uint32_t>(0x0090259C), 0x3D4);
    }
    title_global<uint32_t>(0x009026FC) = frame;
    return frame;
}
}  // namespace

// nglSetTextureAnimFrame (ecx the shader): with the frame: eax the frame, ecx the index, edx the mask's high word;
// without: eax the mask's low word, ecx the scene, edx the texture
DECOMP_FUNC(000476B0) {
    const uint32_t index = decomp::title_global<uint32_t>(0x00902918);
    const uint32_t lo = 1u << (index & 31), hi = int32_t(lo) < 0 ? 0xFFFFFFFFu : 0;
    const uint32_t set = decomp::at<uint32_t>(decomp::at<uint32_t>(ctx.ecx, 0xC), 0x8C);
    const bool has = (decomp::at<uint32_t>(set, 0) & lo) == lo && (decomp::at<uint32_t>(set, 4) & hi) == hi;
    const uint32_t frame = decomp::nglSetTextureAnimFrame(ctx.ecx);
    if (has) ctx.eax = frame, ctx.ecx = index, ctx.edx = hi;
    else ctx.eax = lo, ctx.ecx = decomp::title_global<uint32_t>(0x0090259C), ctx.edx = frame;
    decomp::ReturnCdecl(ctx);
}
namespace decomp {
namespace {

// the parameter entry of a shader (`self`) for the current scene index; `found` whether its bit is set. (The game's
// second test, a repeat of the first, falls back to the shader itself.)
uint32_t SceneParam(uint32_t self, bool& found, uint32_t& lo, uint32_t& hi) {
    const uint32_t set = at<uint32_t>(at<uint32_t>(self, 0xC), 0x8C);
    const uint32_t index = title_global<uint32_t>(0x00902908);
    lo = 1u << (index & 31), hi = int32_t(lo) < 0 ? 0xFFFFFFFFu : 0;
    found = (at<uint32_t>(set, 0) & lo) == lo && (at<uint32_t>(set, 4) & hi) == hi;
    return found ? at<uint32_t>(set, 8 + index * 4) : 0;
}
}  // namespace

// cdDebug_GetSortInfo: how a debug-shaded node sorts (out: +0 translucent, +4 the key): its colour (the entry's four
// floats, white without one) opaque (alpha 1): the opaque list's key (0x00901ec4 +8); else translucent at its view
// depth (nglNode_ViewDepth 0x46df0). eax, ecx and edx as the game leaves them on the opaque path
void cdDebug_GetSortInfo(uint32_t self, uint32_t out, uint32_t& eax, uint32_t& ecx, uint32_t& edx) {
    X86Context& ctx = *t_ctx;
    bool found;
    uint32_t lo, hi;
    const uint32_t entry = SceneParam(self, found, lo, hi);
    const float alpha = found ? at<float>(entry, 0xC) : g(0x0083EB20);
    if (alpha == g(0x0083EB20)) {
        at<uint32_t>(out, 0) = 0;
        ecx = title_global<uint32_t>(0x00901EC4);
        edx = at<uint32_t>(ecx, 8);
        at<uint32_t>(out, 4) = edx;
        eax = out;
    } else {
        at<uint32_t>(out, 0) = 1;
        CallReg(&X86Context::ecx, self, 0x00046DF0, {});
        at<float>(out, 4) = float(ctx.st[ctx.top & 7]);
        x87_pop(ctx);
    }
}

// cdSimpleAlpha_PulseColor: a colour (ecx) pulsed by a sine (the time in xmm1, times the rate and 0x0083edac, through
// the game's SSE sine polynomial): p = (sin + 1) / 2; the rgb blended toward white by 1 - v (v from `rgb_lo` to
// `rgb_hi` by p, clamped to 0..1) and the alpha scaled by w (from `a_lo` to `a_hi`, clamped), into `out` (eax)
void cdSimpleAlpha_PulseColor(uint32_t out, uint32_t color, float time, float rgb_lo, float rgb_hi, float a_lo,
                              float a_hi, float rate) {
    auto c = [](uint32_t a) { return title_global<float>(a); };
    auto bits = [](uint32_t a) { return title_global<uint32_t>(a); };
    float x = time * rate;
    x = x * c(0x0083EDAC);
    // the sine polynomial, lane 0
    const uint32_t mask = bits(0x007B4A10);
    float y = std::bit_cast<float>(mask ^ (Bits(x) & ~mask));
    y = y * c(0x007B4B40);
    float r = y - c(0x00898220);
    r = r + c(0x00898220);
    r = r - y;
    r = r - c(0x007B4B50);
    float t = std::bit_cast<float>(Bits(r) & ~mask);
    t = t - c(0x007B4B60);
    const float t2 = t * t;
    const float t4 = t2 * t2;
    const float t3 = t * t2;
    const float t5 = t * t4;
    float s = t5 * t4;
    s = s * c(0x007B4BB0);
    float u = t3 * t4;
    u = u * c(0x007B4BA0);
    s = s + u;
    u = t5 * c(0x007B4B90);
    s = s + u;
    u = t3 * c(0x007B4B80);
    s = s + u;
    u = t * c(0x007B4B70);
    s = s + u;
    const float one = c(0x007B4C68);
    float p = s + one;
    p = p * c(0x0083EB24);
    auto blend = [&](float lo, float hi) {
        float v = hi - lo;
        v = v * p;
        v = v + lo;
        if (0.0f > v) v = 0.0f;
        else if (v > one) v = one;
        return v;
    };
    const float v = blend(rgb_lo, rgb_hi);
    const float inv = one - v;
    float rgb[3];
    for (int i = 0; i < 3; i++) {
        const float m = v * at<float>(color, i * 4);
        rgb[i] = m + inv;
    }
    const float w = blend(a_lo, a_hi);
    const float a = w * at<float>(color, 0xC);
    for (int i = 0; i < 3; i++) at<float>(out, i * 4) = rgb[i];
    at<float>(out, 0xC) = a;
}

// cdOcean_LoadWaveSet: the wave set (eax, 0xd0 bytes each from 0x901b30) copied into the ocean's live parameters:
// each word of the set to its own global (the game's table of 47 moves, in its order)
void cdOcean_LoadWaveSet(uint32_t index) {
    static constexpr uint32_t kMoves[47][2] = {
        {0x00, 0x00902134}, {0x04, 0x0089E6DC}, {0x08, 0x0089E6E0}, {0x10, 0x00902138}, {0x14, 0x0090213C},
        {0x18, 0x00902140}, {0x1C, 0x00902144}, {0x20, 0x00902148}, {0x24, 0x0090214C}, {0x30, 0x0089E6E4},
        {0x34, 0x0089E6E8}, {0x38, 0x0089E6EC}, {0x3C, 0x0089E6F0}, {0x40, 0x0089E6F4}, {0x44, 0x0089E6F8},
        {0x50, 0x00902150}, {0x54, 0x00902154}, {0x58, 0x00902158}, {0x5C, 0x0090215C}, {0x60, 0x00902160},
        {0x64, 0x00902164}, {0x68, 0x00902168}, {0x6C, 0x0090216C}, {0x70, 0x00902170}, {0x74, 0x00902174},
        {0x78, 0x00902178}, {0x7C, 0x0090217C}, {0x80, 0x0089E6FC}, {0x84, 0x0089E700}, {0x88, 0x0089E704},
        {0x8C, 0x0089E708}, {0x90, 0x0089E70C}, {0x94, 0x0089E710}, {0x98, 0x0089E714}, {0x9C, 0x0089E718},
        {0xA0, 0x00902180}, {0xA4, 0x00902184}, {0xA8, 0x00902188}, {0xAC, 0x0090218C}, {0xB0, 0x00902190},
        {0xB4, 0x00902194}, {0xB8, 0x00902198}, {0xBC, 0x0090219C}, {0xC0, 0x0089E71C}, {0xC4, 0x0089E720},
        {0xC8, 0x0089E724}, {0xCC, 0x0089E728},
    };
    const uint32_t set = index * 0xD0 + 0x00901B30;
    for (const auto& m : kMoves) title_global<uint32_t>(m[1]) = at<uint32_t>(set, m[0]);
}
}  // namespace

// cdSimpleUVAnim_GetUVParams (ecx the shader, out; ret 4): eax the last word copied
namespace decomp::exact {
// cdSimpleUVAnim_GetUVParams: the UV animation's four parameters (the entry's +0x30) into `out`, the defaults at
// 0x007b5b80 without an entry. Returns the last word copied
static void cdSimpleUVAnim_GetUVParams(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 0004D560 push ebp
    c.ebp = c.esp;  // 0004D561 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0004D563 and esp, 0xFFFFFFF0
    Push(c, c.ecx);  // 0004D566 push ecx
    Push(c, c.ebx);  // 0004D567 push ebx
    c.ebx = R32(c.ecx + 0xCu);  // 0004D568 mov ebx, [ecx+0x0C]
    c.ecx = R32(0x902908u);  // 0004D56B mov ecx, [0x00902908]
    Push(c, c.esi);  // 0004D571 push esi
    c.eax = 0x1u;  // 0004D572 mov eax, 0x01
    Push(c, c.edi);  // 0004D577 push edi
    c.edi = R32(c.ebx + 0x8Cu);  // 0004D578 mov edi, [ebx+0x8C]
    c.esi = R32(c.edi);  // 0004D57E mov esi, [edi]
    c.edi = R32(c.edi + 0x4u);  // 0004D580 mov edi, [edi+0x04]
    c.eax = c.eax << (c.ecx & 31);  // 0004D583 shl eax, cl
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0004D585 cdq
    c.esi = c.esi & c.eax;  // 0004D586 and esi, eax
    c.edi = c.edi & c.edx;  // 0004D588 and edi, edx
    if (c.esi != c.eax) goto loc_0004D5DC;  // 0004D58C jnz 0x0004D5DC
    if (c.edi != c.edx) goto loc_0004D5DC;  // 0004D590 jnz 0x0004D5DC
    c.edi = R32(c.ebx + 0x8Cu);  // 0004D592 mov edi, [ebx+0x8C]
    c.esi = R32(c.edi);  // 0004D598 mov esi, [edi]
    c.ebx = R32(c.edi + 0x4u);  // 0004D59A mov ebx, [edi+0x04]
    c.esi = c.esi & c.eax;  // 0004D59D and esi, eax
    c.ebx = c.ebx & c.edx;  // 0004D59F and ebx, edx
    if (c.esi == c.eax) {  // 0004D5A3 jnz 0x0004D5AD
        ua = c.ebx; ub = c.edx;
        c.eax = c.edi + c.ecx * 4 + 0x8u;  // 0004D5A7 lea eax, [edi+ecx*4+0x08]
        if (ua == ub) goto loc_0004D5B1;  // 0004D5AB jz 0x0004D5B1
    }
    c.eax = c.esp + 0xCu;  // 0004D5AD lea eax, [esp+0x0C]
loc_0004D5B1:
    c.eax = R32(c.eax);  // 0004D5B1 mov eax, [eax]
    if (c.eax == 0) goto loc_0004D5DC;  // 0004D5B5 jz 0x0004D5DC
    c.ecx = R32(c.ebp + 0x8u);  // 0004D5B7 mov ecx, [ebp+0x08]
    c.eax = c.eax + 0x30u;  // 0004D5BA add eax, 0x30
    c.edx = R32(c.eax);  // 0004D5BD mov edx, [eax]
    W32(c.ecx, c.edx);  // 0004D5BF mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 0004D5C1 mov edx, [eax+0x04]
    W32(c.ecx + 0x4u, c.edx);  // 0004D5C4 mov [ecx+0x04], edx
    c.edx = R32(c.eax + 0x8u);  // 0004D5C7 mov edx, [eax+0x08]
    W32(c.ecx + 0x8u, c.edx);  // 0004D5CA mov [ecx+0x08], edx
    c.eax = R32(c.eax + 0xCu);  // 0004D5CD mov eax, [eax+0x0C]
    W32(c.ecx + 0xCu, c.eax);  // 0004D5D0 mov [ecx+0x0C], eax
    c.edi = Pop(c);  // 0004D5D3 pop edi
    c.esi = Pop(c);  // 0004D5D4 pop esi
    c.ebx = Pop(c);  // 0004D5D5 pop ebx
    c.esp = c.ebp;  // 0004D5D6 mov esp, ebp
    c.ebp = Pop(c);  // 0004D5D8 pop ebp
    return Ret(c, 0x4);  // 0004D5D9 ret 0x04
loc_0004D5DC:
    c.edx = R32(0x7B5B80u);  // 0004D5DC mov edx, [0x007B5B80]
    c.ecx = R32(c.ebp + 0x8u);  // 0004D5E2 mov ecx, [ebp+0x08]
    W32(c.ecx, c.edx);  // 0004D5E5 mov [ecx], edx
    c.eax = R32(0x7B5B84u);  // 0004D5E7 mov eax, [0x007B5B84]
    W32(c.ecx + 0x4u, c.eax);  // 0004D5EC mov [ecx+0x04], eax
    c.edx = R32(0x7B5B88u);  // 0004D5EF mov edx, [0x007B5B88]
    c.edi = Pop(c);  // 0004D5F5 pop edi
    W32(c.ecx + 0x8u, c.edx);  // 0004D5F6 mov [ecx+0x08], edx
    c.eax = R32(0x7B5B8Cu);  // 0004D5F9 mov eax, [0x007B5B8C]
    c.esi = Pop(c);  // 0004D5FE pop esi
    W32(c.ecx + 0xCu, c.eax);  // 0004D5FF mov [ecx+0x0C], eax
    c.ebx = Pop(c);  // 0004D602 pop ebx
    c.esp = c.ebp;  // 0004D603 mov esp, ebp
    c.ebp = Pop(c);  // 0004D605 pop ebp
    return Ret(c, 0x4);  // 0004D606 ret 0x04
}
}  // namespace decomp::exact
DECOMP_FUNC(0004D560) { decomp::exact::cdSimpleUVAnim_GetUVParams(ctx); }

// cdDebug_GetSortInfo (ecx the node, out; ret 4)
DECOMP_FUNC(00046BB0) {
    decomp::cdDebug_GetSortInfo(ctx.ecx, decomp::Arg(ctx, 0), ctx.eax, ctx.ecx, ctx.edx);
    ctx.esp += 4 + 4;
}

// cdSimpleAlpha_PulseColor (eax the out, ecx the colour, xmm1 the time; rgb_lo, rgb_hi, a_lo, a_hi, rate; cdecl)
DECOMP_FUNC(00049CD0) {
    using decomp::ArgF;
    decomp::cdSimpleAlpha_PulseColor(ctx.eax, ctx.ecx, ctx.xmm[1].f[0], ArgF(ctx, 0), ArgF(ctx, 1), ArgF(ctx, 2),
                                     ArgF(ctx, 3), ArgF(ctx, 4));
    decomp::ReturnCdecl(ctx);
}

// cdOcean_LoadWaveSet (eax the set): eax the set's address, xmm0 its last word
DECOMP_FUNC(0004EF90) {
    decomp::cdOcean_LoadWaveSet(ctx.eax);
    ctx.eax = ctx.eax * 0xD0 + 0x00901B30;
    ctx.xmm[0].u[0] = decomp::at<uint32_t>(ctx.eax, 0xCC), ctx.xmm[0].u[1] = 0, ctx.xmm[0].u[2] = 0, ctx.xmm[0].u[3] = 0;
    decomp::ReturnCdecl(ctx);
}

// ---- from water.cpp ----
// The ocean's height at a point: the sum of a wave set's four waves, worked out four lanes at a time as the game's
// packed SSE code does it (its own polynomial sine, reciprocals with one Newton step), decompiled.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// A wave set (0xd0 bytes at 0x00901b30, four of them): +0 the base height, +0x50 and +0x60 the four waves' origins
// (x, y pairs), then one float per wave: +0x70 direction (degrees), +0x80 falloff, +0x90 length, +0xa0 amplitude,
// +0xb0 phase, +0xc0 speed.
namespace decomp {
namespace {
constexpr uint32_t kWaveTime = 0x00901E90;  // the ocean's clock (seconds)
constexpr uint32_t kPi = 0x007B3390;        // pi
constexpr uint32_t k180 = 0x0083EB60;       // 180
constexpr uint32_t k3PiOver2 = 0x0083EFE0;  // 3 pi / 2: sin(a + 3 pi / 2) is -cos(a)
constexpr uint32_t kRound = 0x00897920;     // 4 x 1.5 * 2^23: (v + it) - it rounds v to an integer
constexpr uint32_t kSignMask = 0x007B3270;  // 4 x -0.0
constexpr uint32_t kInv2Pi = 0x007B33A0;    // 4 x 1 / (2 pi)
constexpr uint32_t kHalf = 0x007B33B0;      // 4 x 0.5
constexpr uint32_t kQuarter = 0x007B33C0;   // 4 x 0.25
constexpr uint32_t kSin1 = 0x007B33D0;      // the sine's odd polynomial in the turn fraction: x, x^3, ... x^9
constexpr uint32_t kSin3 = 0x007B33E0;
constexpr uint32_t kSin5 = 0x007B33F0;
constexpr uint32_t kSin7 = 0x007B3400;
constexpr uint32_t kSin9 = 0x007B3410;
constexpr uint32_t kOne = 0x0083EB20;   // 1
constexpr uint32_t kZero = 0x0083EAFC;  // 0
constexpr uint32_t kTwo = 0x0083EBA8;   // 2
constexpr uint32_t kTwos = 0x007B32A0;  // 4 x 2
constexpr uint32_t kOnes = 0x007B3290;  // 4 x 1

// the packed operations, lane by lane as the game's instructions do them (a is the destination operand)
X86Xmm Load(uint32_t va) { return kernel::G<X86Xmm>(va); }
X86Xmm Splat(float v) { return X86Xmm{.f = {v, v, v, v}}; }
X86Xmm Add(const X86Xmm& a, const X86Xmm& b) {
    X86Xmm r;
    for (int i = 0; i < 4; i++) r.f[i] = a.f[i] + b.f[i];
    return r;
}
X86Xmm Sub(const X86Xmm& a, const X86Xmm& b) {
    X86Xmm r;
    for (int i = 0; i < 4; i++) r.f[i] = a.f[i] - b.f[i];
    return r;
}
X86Xmm Mul(const X86Xmm& a, const X86Xmm& b) {
    X86Xmm r;
    for (int i = 0; i < 4; i++) r.f[i] = a.f[i] * b.f[i];
    return r;
}
X86Xmm Div(const X86Xmm& a, const X86Xmm& b) {
    X86Xmm r;
    for (int i = 0; i < 4; i++) r.f[i] = a.f[i] / b.f[i];
    return r;
}
X86Xmm Max(const X86Xmm& a, const X86Xmm& b) {
    X86Xmm r;
    for (int i = 0; i < 4; i++) r.f[i] = sse_max(a.f[i], b.f[i]);
    return r;
}
X86Xmm Min(const X86Xmm& a, const X86Xmm& b) {
    X86Xmm r;
    for (int i = 0; i < 4; i++) r.f[i] = sse_min(a.f[i], b.f[i]);
    return r;
}
// rcpps, as the recompiler gives it (an exact 1 / x)
X86Xmm Rcp(const X86Xmm& a) {
    X86Xmm r;
    for (int i = 0; i < 4; i++) r.f[i] = 1.0f / a.f[i];
    return r;
}
X86Xmm AndNot(const X86Xmm& a, const X86Xmm& b) {
    X86Xmm r;
    for (int i = 0; i < 4; i++) r.u[i] = ~a.u[i] & b.u[i];
    return r;
}
X86Xmm Xor(const X86Xmm& a, const X86Xmm& b) {
    X86Xmm r;
    for (int i = 0; i < 4; i++) r.u[i] = a.u[i] ^ b.u[i];
    return r;
}
// shufps a, b, imm: lanes 0 and 1 from a, 2 and 3 from b
X86Xmm Shuf(const X86Xmm& a, const X86Xmm& b, uint32_t imm) {
    X86Xmm r;
    r.u[0] = a.u[imm & 3];
    r.u[1] = a.u[(imm >> 2) & 3];
    r.u[2] = b.u[(imm >> 4) & 3];
    r.u[3] = b.u[(imm >> 6) & 3];
    return r;
}

// the game's packed sine: the angle folded to a quarter-turn fraction u in [-1/4, 1/4], then an odd polynomial in u,
// summed from the highest power down. The game leaves its registers as they are at the end; the caller picks them up.
struct Sine {
    X86Xmm u, u4, u3c, u7c, sum;  // sum is sin without its first term u * kSin1 (added last, by the caller's order)
};
Sine SinPoly(const X86Xmm& v, const X86Xmm& sign) {
    const X86Xmm turns = Mul(Xor(sign, AndNot(sign, v)), Load(kInv2Pi));  // -|v| / 2 pi
    X86Xmm w = Sub(turns, Load(kRound));
    w = Add(w, Load(kRound));
    w = Sub(w, turns);
    w = Sub(w, Load(kHalf));
    Sine s;
    s.u = Sub(AndNot(sign, w), Load(kQuarter));
    const X86Xmm u2 = Mul(s.u, s.u);
    s.u4 = Mul(u2, u2);
    const X86Xmm u3 = Mul(s.u, u2);
    const X86Xmm u5 = Mul(s.u, s.u4);
    const X86Xmm u9 = Mul(u5, s.u4);
    const X86Xmm u7 = Mul(u3, s.u4);
    s.u3c = Mul(u3, Load(kSin3));
    s.u7c = Mul(u7, Load(kSin7));
    s.sum = Add(Mul(u9, Load(kSin9)), s.u7c);
    s.sum = Add(s.sum, Mul(u5, Load(kSin5)));
    s.sum = Add(s.sum, s.u3c);
    return s;
}

// the aligned frame's 16-byte rows, as the game leaves them
struct Frame {
    X86Xmm amp, speed, dist, two, result, rcp_length, pi, rcp_falloff, time, length;
};
}  // namespace

// Water_GetHeight: the height of wave set `index`'s ocean at (x, y): its base height plus, for each of the four waves,
// amplitude (kept only where the amplitude rounds to 1 or more) * (1 - min(1, distance / max(1, falloff))) *
// sin(pi * 2 * (phase - (speed * time - round(speed)) + distance / max(1, length))), where distance is how far (x, y)
// lies from the wave's origin along its direction. Returns the set's address (the game's eax) and fills `frame` and
// `regs` with what the game's registers and aligned frame hold at its end.
float Water_GetHeight(uint32_t index, uint32_t x, uint32_t y, Frame& f, X86Xmm regs[8], uint32_t& set_out) {
    const uint32_t set = index * 0xD0u + kWaveSets;
    set_out = set;
    const X86Xmm sign = Load(kSignMask);
    f.time = Splat(g(kWaveTime));
    f.pi = Splat(g(kPi));
    const X86Xmm radians = Div(Mul(at<X86Xmm>(set, 0x70), f.pi), Splat(g(k180)));

    // the four directions' (sin(a + 3 pi / 2), sin(a)) pairs: waves 0 and 1, then 2 and 3
    const float c = g(k3PiOver2);
    const X86Xmm quarter = X86Xmm{.f = {c, 0.0f, c, 0.0f}};
    const X86Xmm r01 = Shuf(Shuf(radians, radians, 0x00), Shuf(radians, radians, 0x11), 0x88);
    const Sine sa = SinPoly(Add(r01, quarter), sign);
    const X86Xmm r23 = Shuf(Shuf(radians, radians, 0x22), Shuf(radians, radians, 0x33), 0x88);
    const Sine sb = SinPoly(Add(r23, quarter), sign);

    const X86Xmm one = Splat(g(kOne));
    f.length = Max(one, at<X86Xmm>(set, 0x90));
    const X86Xmm falloff_max = Max(one, at<X86Xmm>(set, 0x80));
    f.rcp_falloff = Rcp(falloff_max);
    f.rcp_length = Rcp(f.length);
    const X86Xmm zero = Splat(g(kZero));
    const X86Xmm amplitude = at<X86Xmm>(set, 0xA0);
    const X86Xmm amp_rounded = Sub(Add(amplitude, Load(kRound)), Load(kRound));
    f.amp = Mul(amplitude, Min(one, Max(zero, amp_rounded)));

    // distance along each direction: (x - ox) * sin(a + 3 pi / 2) + (y - oy) * sin(a)
    const X86Xmm xy = X86Xmm{.u = {x, y, x, y}};
    const X86Xmm dirs_a = Add(sa.sum, Mul(sa.u, Load(kSin1)));
    const X86Xmm dirs_b = Add(sb.sum, Mul(sb.u, Load(kSin1)));
    const X86Xmm pa = Mul(Sub(xy, at<X86Xmm>(set, 0x50)), dirs_a);
    const X86Xmm pb = Mul(Sub(xy, at<X86Xmm>(set, 0x60)), dirs_b);
    const X86Xmm pb3 = Add(pb, Shuf(pb, pb, 0xFF));
    const X86Xmm pb1 = Add(pb, Shuf(pb, pb, 0x55));
    const X86Xmm pa3 = Add(pa, Shuf(pa, pa, 0xFF));
    const X86Xmm pa1 = Add(pa, Shuf(pa, pa, 0x55));
    const X86Xmm db = Shuf(pb1, pb3, 0x20);
    const X86Xmm dist = Shuf(Shuf(pa1, pa3, 0x20), db, 0x88);  // a0 + a1, a2 + a3, b0 + b1, b2 + b3
    f.dist = AndNot(sign, dist);
    f.speed = at<X86Xmm>(set, 0xC0);
    f.two = Splat(g(kTwo));

    // 1 / max(1, length) with one Newton step, then the wave's phase
    const X86Xmm length_nr = Mul(f.rcp_length, f.length);
    const X86Xmm inv_length = Mul(Sub(Load(kTwos), length_nr), f.rcp_length);
    const X86Xmm along = Mul(f.dist, inv_length);
    const X86Xmm speed_rounded = Sub(Add(f.speed, Load(kRound)), Load(kRound));
    const X86Xmm cycles = Sub(Mul(f.speed, Shuf(f.time, f.time, 0x00)), speed_rounded);
    X86Xmm phase = Sub(at<X86Xmm>(set, 0xB0), cycles);
    phase = Add(phase, along);
    phase = Mul(phase, f.two);
    phase = Mul(phase, f.pi);
    const Sine sw = SinPoly(phase, sign);
    const X86Xmm sw_u1 = Mul(sw.u, Load(kSin1));
    const X86Xmm wave = Add(sw.sum, sw_u1);

    // the falloff: 1 - clamp(distance / max(1, falloff), 0, 1), with the same Newton step
    const X86Xmm falloff_nr = Mul(f.rcp_falloff, falloff_max);
    const X86Xmm inv_falloff = Mul(Sub(Load(kTwos), falloff_nr), f.rcp_falloff);
    const X86Xmm ratio = Min(one, Mul(f.dist, inv_falloff));
    const X86Xmm clamped = Max(zero, ratio);
    const X86Xmm scale = Mul(Sub(Load(kOnes), clamped), f.amp);
    const X86Xmm heights = Mul(wave, scale);

    // (h0 + h2) + (h1 + h3), then the base height
    X86Xmm sum = Add(heights, Shuf(heights, heights, 0x0E));
    const X86Xmm sum1 = Shuf(sum, sum, 0x01);
    sum.f[0] = sum.f[0] + sum1.f[0];
    const X86Xmm base = at<X86Xmm>(set, 0x00);
    sum.f[0] = sum.f[0] + base.f[0];
    f.result = sum;

    regs[0] = sum;
    regs[1] = base;
    regs[2] = scale;
    regs[3] = ratio;
    regs[4] = falloff_nr;
    regs[5] = wave;
    regs[6] = zero;
    regs[7] = sw.u7c;
    return sum.f[0];
}
}  // namespace

// (index, x, y) on the stack; the height on the x87 stack. The game's aligned frame below its saved ebp and its
// registers (eax the wave set, ecx and edx the amplitude row's last two words, xmm0-7) are left as it leaves them.
DECOMP_FUNC(00044EE0) {
    decomp::Frame f;
    X86Xmm regs[8];
    uint32_t set = 0;
    const float h = decomp::Water_GetHeight(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), f, regs, set);
    const uint32_t ebp = ctx.esp - 4;
    kernel::W32(ebp, ctx.ebp);
    const uint32_t frame = (ebp & 0xFFFFFFF0u) - 0xA0u;
    const X86Xmm* rows[10] = {&f.amp, &f.speed, &f.dist, &f.two, &f.result,
                              &f.rcp_length, &f.pi, &f.rcp_falloff, &f.time, &f.length};
    for (uint32_t i = 0; i < 10; i++) kernel::G<X86Xmm>(frame + i * 0x10) = *rows[i];
    for (int i = 0; i < 8; i++) ctx.xmm[i] = regs[i];
    ctx.eax = set;
    ctx.edx = decomp::at<uint32_t>(set, 0xA8);
    ctx.ecx = decomp::at<uint32_t>(set, 0xAC);
    x87_push(ctx, double(h));
    decomp::ReturnCdecl(ctx);
}

// ---- a3 round 1 ----
// Agent 3, round 1: small functions of 0x1E0000 and above: the at-exit clears of the shader cache maps.
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, globals).
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from) and reviewed against the generated listing: every register the game's code sets is set the same way, pushes
// land where the game's do, calls are made with the game's return addresses and the branches are the game's.
// Checked against the original in play where reached and with made-up cases (tools/decomp/tests/a3_r1.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// AtExit_ShaderCache_902ac0 (00379DA0): at exit: the shader cache map 0x902AC0 cleared (HashStrMap_Clear)
void AtExit_ShaderCache_902ac0(X86Context& c) {
    c.ecx = 0x902AC0u;  // 00379DA0 mov ecx, 0x902AC0
    return Jump(c, 0x00094010);  // 00379DA5 jmp 0x00094010
}

// AtExit_ShaderCache_902ad4 (00379DB0): at exit: the shader cache map 0x902AD4 cleared (HashStrMap_Clear)
void AtExit_ShaderCache_902ad4(X86Context& c) {
    c.ecx = 0x902AD4u;  // 00379DB0 mov ecx, 0x902AD4
    return Jump(c, 0x00094010);  // 00379DB5 jmp 0x00094010
}
}  // namespace decomp

DECOMP_FUNC(00379DA0) { decomp::AtExit_ShaderCache_902ac0(ctx); }
DECOMP_FUNC(00379DB0) { decomp::AtExit_ShaderCache_902ad4(ctx); }
// ---- a1 round 1 ----
// Agent 1, round 1: small functions of this module, drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes and
// return addresses as the game. Named by Ghidra where it names them, else from what the code does.
namespace decomp {
namespace {
using namespace regs;

// nglMaterial_LoadTextureRef (00047670): a material's texture (+0x1C) found by its name (+0x18) and referenced (nglFindTextureAddRef)
void nglMaterial_LoadTextureRef(X86Context& c) {
    Push(c, c.esi);  // 00047670 push esi
    c.esi = R32(c.esp + 0x8u);  // 00047671 mov esi, [esp+0x08]
    c.eax = R32(c.esi + 0x18u);  // 00047675 mov eax, [esi+0x18]
    Push(c, c.eax);  // 00047678 push eax
    CallAt(c, 0x00063570, 0x0004767E);  // 00047679 call 0x00063570
    c.esp = c.esp + 0x4u;  // 0004767E add esp, 0x04
    W32(c.esi + 0x1Cu, c.eax);  // 00047681 mov [esi+0x1C], eax
    c.esi = Pop(c);  // 00047684 pop esi
    return Ret(c, 0x4);  // 00047685 ret 0x04
}

// nglMaterial_LoadTwoTextures (00051510): a material's two textures (+0x1C, +0x24) found by their names (+0x18, +0x20) (nglMaterialFindTexture)
void nglMaterial_LoadTwoTextures(X86Context& c) {
    Push(c, c.esi);  // 00051510 push esi
    c.esi = R32(c.esp + 0x8u);  // 00051511 mov esi, [esp+0x08]
    c.eax = R32(c.esi + 0x18u);  // 00051515 mov eax, [esi+0x18]
    Push(c, c.eax);  // 00051518 push eax
    CallAt(c, 0x000456A0, 0x0005151E);  // 00051519 call 0x000456A0
    c.ecx = R32(c.esi + 0x20u);  // 0005151E mov ecx, [esi+0x20]
    Push(c, c.ecx);  // 00051521 push ecx
    W32(c.esi + 0x1Cu, c.eax);  // 00051522 mov [esi+0x1C], eax
    CallAt(c, 0x000456A0, 0x0005152A);  // 00051525 call 0x000456A0
    c.esp = c.esp + 0x8u;  // 0005152A add esp, 0x08
    W32(c.esi + 0x24u, c.eax);  // 0005152D mov [esi+0x24], eax
    c.esi = Pop(c);  // 00051530 pop esi
    return Ret(c, 0x4);  // 00051531 ret 0x04
}

// nglMaterial_ReleaseTwoTexturesClear (00051540): a material's two textures (+0x1C, +0x24) released (0x63630) and cleared
void nglMaterial_ReleaseTwoTexturesClear(X86Context& c) {
    Push(c, c.esi);  // 00051540 push esi
    c.esi = R32(c.esp + 0x8u);  // 00051541 mov esi, [esp+0x08]
    c.eax = R32(c.esi + 0x1Cu);  // 00051545 mov eax, [esi+0x1C]
    Push(c, c.eax);  // 00051548 push eax
    CallAt(c, 0x00063630, 0x0005154E);  // 00051549 call 0x00063630
    c.ecx = R32(c.esi + 0x24u);  // 0005154E mov ecx, [esi+0x24]
    Push(c, c.ecx);  // 00051551 push ecx
    W32(c.esi + 0x1Cu, 0x0u);  // 00051552 mov dword ptr [esi+0x1C], 0x00
    CallAt(c, 0x00063630, 0x0005155E);  // 00051559 call 0x00063630
    c.esp = c.esp + 0x8u;  // 0005155E add esp, 0x08
    W32(c.esi + 0x24u, 0x0u);  // 00051561 mov dword ptr [esi+0x24], 0x00
    c.esi = Pop(c);  // 00051568 pop esi
    return Ret(c, 0x4);  // 00051569 ret 0x04
}

}  // namespace
}  // namespace
DECOMP_FUNC(00047670) { decomp::nglMaterial_LoadTextureRef(ctx); }
DECOMP_FUNC(00051510) { decomp::nglMaterial_LoadTwoTextures(ctx); }
DECOMP_FUNC(00051540) { decomp::nglMaterial_ReleaseTwoTexturesClear(ctx); }

// ---- a1 round 5 ----
// Agent 1, round 5: small functions of this module, drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes and
// return addresses as the game. Named by Ghidra where it names them, else from what the code does.
namespace decomp {
namespace {
using namespace regs;

// cdSimpleInstance_ShrinkList (00046370): an instance list moved into a new aligned block of its used size (Mem_AlignedAlloc) and the old block freed
void cdSimpleInstance_ShrinkList(X86Context& c) {
    Push(c, c.ebx);  // 00046370 push ebx
    Push(c, c.ebp);  // 00046371 push ebp
    Push(c, c.esi);  // 00046372 push esi
    Push(c, c.edi);  // 00046373 push edi
    c.ebx = c.ecx;  // 00046374 mov ebx, ecx
    c.eax = R32(c.ebx + 0xCu);  // 00046376 mov eax, [ebx+0x0C]
    Push(c, 0x0u);  // 00046379 push 0x00
    c.eax = c.eax << 7u;  // 0004637B shl eax, 0x07
    Push(c, 0x10u);  // 0004637E push 0x10
    Push(c, c.eax);  // 00046380 push eax
    CallAt(c, 0x00093950, 0x00046386);  // 00046381 call 0x00093950
    c.ecx = R32(c.ebx + 0xCu);  // 00046386 mov ecx, [ebx+0x0C]
    c.esi = R32(c.ebx + 0x10u);  // 00046389 mov esi, [ebx+0x10]
    c.ecx = c.ecx << 7u;  // 0004638C shl ecx, 0x07
    c.edx = c.ecx;  // 0004638F mov edx, ecx
    c.ebp = c.eax;  // 00046391 mov ebp, eax
    c.ecx = c.ecx >> 2u;  // 00046393 shr ecx, 0x02
    c.edi = c.ebp;  // 00046396 mov edi, ebp
    x86_rep_movs(c, kernel::g_base, 4);  // 00046398 rep movsd
    c.ecx = c.edx;  // 0004639A mov ecx, edx
    c.ecx = c.ecx & 0x3u;  // 0004639C and ecx, 0x03
    x86_rep_movs(c, kernel::g_base, 1);  // 0004639F rep movsb
    c.eax = R32(c.ebx + 0x10u);  // 000463A1 mov eax, [ebx+0x10]
    Push(c, c.eax);  // 000463A4 push eax
    CallAt(c, 0x000939B0, 0x000463AA);  // 000463A5 call 0x000939B0
    c.esp = c.esp + 0x10u;  // 000463AA add esp, 0x10
    c.edi = Pop(c);  // 000463AD pop edi
    c.esi = Pop(c);  // 000463AE pop esi
    W32(c.ebx + 0x10u, c.ebp);  // 000463AF mov [ebx+0x10], ebp
    c.ebp = Pop(c);  // 000463B2 pop ebp
    c.ebx = Pop(c);  // 000463B3 pop ebx
    return Ret(c);  // 000463B4 ret
}

}  // namespace
}  // namespace
DECOMP_FUNC(00046370) { decomp::cdSimpleInstance_ShrinkList(ctx); }

// ---- a1 round 7 ----
// Agent 1, round 7: small functions of this module, drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes and
// return addresses as the game. Named by Ghidra where it names them, else from what the code does.
namespace decomp {
namespace {
using namespace regs;

// cdOcean_StoreWaveSet (0004F370): an ocean shader's wave set stored: the wave parameters from the arguments copied and their derived terms computed into the shader's constants
void cdOcean_StoreWaveSet(X86Context& c) {
    Push(c, c.ebp);  // 0004F370 push ebp
    c.ebp = c.esp;  // 0004F371 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0004F373 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x10u;  // 0004F376 sub esp, 0x10
    LoadSS(c, 1, R32(0x89E6E0u));  // 0004F379 movss xmm1, dword ptr [0x0089E6E0]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0xD0u));  // 0004F381 imul eax, eax, 0xD0
    c.xmm[0] = X86Xmm{};  // 0004F387 xorps xmm0, xmm0
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0004F38A movss [esp+0x0C], xmm0
    W32(c.esp + 0x8u, c.xmm[1].u[0]);  // 0004F390 movss [esp+0x08], xmm1
    LoadSS(c, 1, R32(0x89E6DCu));  // 0004F396 movss xmm1, dword ptr [0x0089E6DC]
    W32(c.esp + 0x4u, c.xmm[1].u[0]);  // 0004F39E movss [esp+0x04], xmm1
    LoadSS(c, 1, R32(0x902134u));  // 0004F3A4 movss xmm1, dword ptr [0x00902134]
    W32(c.esp, c.xmm[1].u[0]);  // 0004F3AC movss [esp], xmm1
    { uint32_t ea = (uint32_t)(c.esp); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0004F3B1 movaps xmm1, [esp]
    c.eax = c.eax + 0x901B30u;  // 0004F3B5 add eax, 0x901B30
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 0004F3BA movups [eax], xmm1
    LoadSS(c, 1, R32(0x902144u));  // 0004F3BD movss xmm1, dword ptr [0x00902144]
    W32(c.esp + 0xCu, c.xmm[1].u[0]);  // 0004F3C5 movss [esp+0x0C], xmm1
    LoadSS(c, 1, R32(0x902140u));  // 0004F3CB movss xmm1, dword ptr [0x00902140]
    W32(c.esp + 0x8u, c.xmm[1].u[0]);  // 0004F3D3 movss [esp+0x08], xmm1
    LoadSS(c, 1, R32(0x90213Cu));  // 0004F3D9 movss xmm1, dword ptr [0x0090213C]
    W32(c.esp + 0x4u, c.xmm[1].u[0]);  // 0004F3E1 movss [esp+0x04], xmm1
    LoadSS(c, 1, R32(0x902138u));  // 0004F3E7 movss xmm1, dword ptr [0x00902138]
    W32(c.esp, c.xmm[1].u[0]);  // 0004F3EF movss [esp], xmm1
    { uint32_t ea = (uint32_t)(c.esp); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0004F3F4 movaps xmm1, [esp]
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 0004F3F8 movaps [esp], xmm1
    c.edx = R32(c.esp);  // 0004F3FC mov edx, [esp]
    c.ecx = c.eax + 0x10u;  // 0004F3FF lea ecx, [eax+0x10]
    W32(c.ecx, c.edx);  // 0004F402 mov [ecx], edx
    c.edx = R32(c.esp + 0x4u);  // 0004F404 mov edx, [esp+0x04]
    W32(c.ecx + 0x4u, c.edx);  // 0004F408 mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0x8u);  // 0004F40B mov edx, [esp+0x08]
    W32(c.ecx + 0x8u, c.edx);  // 0004F40F mov [ecx+0x08], edx
    c.edx = R32(c.esp + 0xCu);  // 0004F412 mov edx, [esp+0x0C]
    W32(c.ecx + 0xCu, c.edx);  // 0004F416 mov [ecx+0x0C], edx
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0004F419 movss [esp+0x0C], xmm0
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 0004F41F movss [esp+0x08], xmm0
    LoadSS(c, 0, R32(0x90214Cu));  // 0004F425 movss xmm0, dword ptr [0x0090214C]
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 0004F42D movss [esp+0x04], xmm0
    LoadSS(c, 0, R32(0x902148u));  // 0004F433 movss xmm0, dword ptr [0x00902148]
    W32(c.esp, c.xmm[0].u[0]);  // 0004F43B movss [esp], xmm0
    { uint32_t ea = (uint32_t)(c.esp); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0004F440 movaps xmm0, [esp]
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0004F444 movaps [esp], xmm0
    c.edx = R32(c.esp);  // 0004F448 mov edx, [esp]
    LoadSS(c, 0, R32(0x89E6F0u));  // 0004F44B movss xmm0, dword ptr [0x0089E6F0]
    c.ecx = c.eax + 0x20u;  // 0004F453 lea ecx, [eax+0x20]
    W32(c.ecx, c.edx);  // 0004F456 mov [ecx], edx
    c.edx = R32(c.esp + 0x4u);  // 0004F458 mov edx, [esp+0x04]
    W32(c.ecx + 0x4u, c.edx);  // 0004F45C mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0x8u);  // 0004F45F mov edx, [esp+0x08]
    W32(c.ecx + 0x8u, c.edx);  // 0004F463 mov [ecx+0x08], edx
    c.edx = R32(c.esp + 0xCu);  // 0004F466 mov edx, [esp+0x0C]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0004F46A movss [esp+0x0C], xmm0
    LoadSS(c, 0, R32(0x89E6ECu));  // 0004F470 movss xmm0, dword ptr [0x0089E6EC]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 0004F478 movss [esp+0x08], xmm0
    LoadSS(c, 0, R32(0x89E6E8u));  // 0004F47E movss xmm0, dword ptr [0x0089E6E8]
    W32(c.ecx + 0xCu, c.edx);  // 0004F486 mov [ecx+0x0C], edx
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 0004F489 movss [esp+0x04], xmm0
    LoadSS(c, 0, R32(0x89E6E4u));  // 0004F48F movss xmm0, dword ptr [0x0089E6E4]
    W32(c.esp, c.xmm[0].u[0]);  // 0004F497 movss [esp], xmm0
    { uint32_t ea = (uint32_t)(c.esp); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0004F49C movaps xmm0, [esp]
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0004F4A0 movaps [esp], xmm0
    c.edx = R32(c.esp);  // 0004F4A4 mov edx, [esp]
    LoadSS(c, 0, R32(0x83EB20u));  // 0004F4A7 movss xmm0, dword ptr [0x0083EB20]
    c.ecx = c.eax + 0x30u;  // 0004F4AF lea ecx, [eax+0x30]
    W32(c.ecx, c.edx);  // 0004F4B2 mov [ecx], edx
    c.edx = R32(c.esp + 0x4u);  // 0004F4B4 mov edx, [esp+0x04]
    W32(c.ecx + 0x4u, c.edx);  // 0004F4B8 mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0x8u);  // 0004F4BB mov edx, [esp+0x08]
    W32(c.ecx + 0x8u, c.edx);  // 0004F4BF mov [ecx+0x08], edx
    c.edx = R32(c.esp + 0xCu);  // 0004F4C2 mov edx, [esp+0x0C]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0004F4C6 movss [esp+0x0C], xmm0
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 0004F4CC movss [esp+0x08], xmm0
    LoadSS(c, 0, R32(0x89E6F8u));  // 0004F4D2 movss xmm0, dword ptr [0x0089E6F8]
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 0004F4DA movss [esp+0x04], xmm0
    LoadSS(c, 0, R32(0x89E6F4u));  // 0004F4E0 movss xmm0, dword ptr [0x0089E6F4]
    W32(c.ecx + 0xCu, c.edx);  // 0004F4E8 mov [ecx+0x0C], edx
    W32(c.esp, c.xmm[0].u[0]);  // 0004F4EB movss [esp], xmm0
    { uint32_t ea = (uint32_t)(c.esp); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0004F4F0 movaps xmm0, [esp]
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0004F4F4 movaps [esp], xmm0
    c.edx = R32(c.esp);  // 0004F4F8 mov edx, [esp]
    c.ecx = c.eax + 0x40u;  // 0004F4FB lea ecx, [eax+0x40]
    W32(c.ecx, c.edx);  // 0004F4FE mov [ecx], edx
    c.edx = R32(c.esp + 0x4u);  // 0004F500 mov edx, [esp+0x04]
    W32(c.ecx + 0x4u, c.edx);  // 0004F504 mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0x8u);  // 0004F507 mov edx, [esp+0x08]
    W32(c.ecx + 0x8u, c.edx);  // 0004F50B mov [ecx+0x08], edx
    c.edx = R32(c.esp + 0xCu);  // 0004F50E mov edx, [esp+0x0C]
    LoadSS(c, 0, R32(0x90215Cu));  // 0004F512 movss xmm0, dword ptr [0x0090215C]
    W32(c.ecx + 0xCu, c.edx);  // 0004F51A mov [ecx+0x0C], edx
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0004F51D movss [esp+0x0C], xmm0
    LoadSS(c, 0, R32(0x902158u));  // 0004F523 movss xmm0, dword ptr [0x00902158]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 0004F52B movss [esp+0x08], xmm0
    LoadSS(c, 0, R32(0x902154u));  // 0004F531 movss xmm0, dword ptr [0x00902154]
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 0004F539 movss [esp+0x04], xmm0
    LoadSS(c, 0, R32(0x902150u));  // 0004F53F movss xmm0, dword ptr [0x00902150]
    W32(c.esp, c.xmm[0].u[0]);  // 0004F547 movss [esp], xmm0
    { uint32_t ea = (uint32_t)(c.esp); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0004F54C movaps xmm0, [esp]
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0004F550 movaps [esp], xmm0
    c.edx = R32(c.esp);  // 0004F554 mov edx, [esp]
    LoadSS(c, 0, R32(0x90216Cu));  // 0004F557 movss xmm0, dword ptr [0x0090216C]
    c.ecx = c.eax + 0x50u;  // 0004F55F lea ecx, [eax+0x50]
    W32(c.ecx, c.edx);  // 0004F562 mov [ecx], edx
    c.edx = R32(c.esp + 0x4u);  // 0004F564 mov edx, [esp+0x04]
    W32(c.ecx + 0x4u, c.edx);  // 0004F568 mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0x8u);  // 0004F56B mov edx, [esp+0x08]
    W32(c.ecx + 0x8u, c.edx);  // 0004F56F mov [ecx+0x08], edx
    c.edx = R32(c.esp + 0xCu);  // 0004F572 mov edx, [esp+0x0C]
    W32(c.ecx + 0xCu, c.edx);  // 0004F576 mov [ecx+0x0C], edx
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0004F579 movss [esp+0x0C], xmm0
    LoadSS(c, 0, R32(0x902168u));  // 0004F57F movss xmm0, dword ptr [0x00902168]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 0004F587 movss [esp+0x08], xmm0
    LoadSS(c, 0, R32(0x902164u));  // 0004F58D movss xmm0, dword ptr [0x00902164]
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 0004F595 movss [esp+0x04], xmm0
    LoadSS(c, 0, R32(0x902160u));  // 0004F59B movss xmm0, dword ptr [0x00902160]
    W32(c.esp, c.xmm[0].u[0]);  // 0004F5A3 movss [esp], xmm0
    { uint32_t ea = (uint32_t)(c.esp); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0004F5A8 movaps xmm0, [esp]
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0004F5AC movaps [esp], xmm0
    c.edx = R32(c.esp);  // 0004F5B0 mov edx, [esp]
    LoadSS(c, 0, R32(0x90217Cu));  // 0004F5B3 movss xmm0, dword ptr [0x0090217C]
    c.ecx = c.eax + 0x60u;  // 0004F5BB lea ecx, [eax+0x60]
    W32(c.ecx, c.edx);  // 0004F5BE mov [ecx], edx
    c.edx = R32(c.esp + 0x4u);  // 0004F5C0 mov edx, [esp+0x04]
    W32(c.ecx + 0x4u, c.edx);  // 0004F5C4 mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0x8u);  // 0004F5C7 mov edx, [esp+0x08]
    W32(c.ecx + 0x8u, c.edx);  // 0004F5CB mov [ecx+0x08], edx
    c.edx = R32(c.esp + 0xCu);  // 0004F5CE mov edx, [esp+0x0C]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0004F5D2 movss [esp+0x0C], xmm0
    LoadSS(c, 0, R32(0x902178u));  // 0004F5D8 movss xmm0, dword ptr [0x00902178]
    W32(c.ecx + 0xCu, c.edx);  // 0004F5E0 mov [ecx+0x0C], edx
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 0004F5E3 movss [esp+0x08], xmm0
    LoadSS(c, 0, R32(0x902174u));  // 0004F5E9 movss xmm0, dword ptr [0x00902174]
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 0004F5F1 movss [esp+0x04], xmm0
    LoadSS(c, 0, R32(0x902170u));  // 0004F5F7 movss xmm0, dword ptr [0x00902170]
    W32(c.esp, c.xmm[0].u[0]);  // 0004F5FF movss [esp], xmm0
    { uint32_t ea = (uint32_t)(c.esp); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0004F604 movaps xmm0, [esp]
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0004F608 movaps [esp], xmm0
    c.edx = R32(c.esp);  // 0004F60C mov edx, [esp]
    LoadSS(c, 0, R32(0x89E708u));  // 0004F60F movss xmm0, dword ptr [0x0089E708]
    c.ecx = c.eax + 0x70u;  // 0004F617 lea ecx, [eax+0x70]
    W32(c.ecx, c.edx);  // 0004F61A mov [ecx], edx
    c.edx = R32(c.esp + 0x4u);  // 0004F61C mov edx, [esp+0x04]
    W32(c.ecx + 0x4u, c.edx);  // 0004F620 mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0x8u);  // 0004F623 mov edx, [esp+0x08]
    W32(c.ecx + 0x8u, c.edx);  // 0004F627 mov [ecx+0x08], edx
    c.edx = R32(c.esp + 0xCu);  // 0004F62A mov edx, [esp+0x0C]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0004F62E movss [esp+0x0C], xmm0
    LoadSS(c, 0, R32(0x89E704u));  // 0004F634 movss xmm0, dword ptr [0x0089E704]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 0004F63C movss [esp+0x08], xmm0
    LoadSS(c, 0, R32(0x89E700u));  // 0004F642 movss xmm0, dword ptr [0x0089E700]
    W32(c.ecx + 0xCu, c.edx);  // 0004F64A mov [ecx+0x0C], edx
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 0004F64D movss [esp+0x04], xmm0
    LoadSS(c, 0, R32(0x89E6FCu));  // 0004F653 movss xmm0, dword ptr [0x0089E6FC]
    W32(c.esp, c.xmm[0].u[0]);  // 0004F65B movss [esp], xmm0
    { uint32_t ea = (uint32_t)(c.esp); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0004F660 movaps xmm0, [esp]
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0004F664 movaps [esp], xmm0
    c.edx = R32(c.esp);  // 0004F668 mov edx, [esp]
    LoadSS(c, 0, R32(0x89E718u));  // 0004F66B movss xmm0, dword ptr [0x0089E718]
    c.ecx = c.eax + 0x80u;  // 0004F673 lea ecx, [eax+0x80]
    W32(c.ecx, c.edx);  // 0004F679 mov [ecx], edx
    c.edx = R32(c.esp + 0x4u);  // 0004F67B mov edx, [esp+0x04]
    W32(c.ecx + 0x4u, c.edx);  // 0004F67F mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0x8u);  // 0004F682 mov edx, [esp+0x08]
    W32(c.ecx + 0x8u, c.edx);  // 0004F686 mov [ecx+0x08], edx
    c.edx = R32(c.esp + 0xCu);  // 0004F689 mov edx, [esp+0x0C]
    W32(c.ecx + 0xCu, c.edx);  // 0004F68D mov [ecx+0x0C], edx
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0004F690 movss [esp+0x0C], xmm0
    LoadSS(c, 0, R32(0x89E714u));  // 0004F696 movss xmm0, dword ptr [0x0089E714]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 0004F69E movss [esp+0x08], xmm0
    LoadSS(c, 0, R32(0x89E710u));  // 0004F6A4 movss xmm0, dword ptr [0x0089E710]
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 0004F6AC movss [esp+0x04], xmm0
    LoadSS(c, 0, R32(0x89E70Cu));  // 0004F6B2 movss xmm0, dword ptr [0x0089E70C]
    W32(c.esp, c.xmm[0].u[0]);  // 0004F6BA movss [esp], xmm0
    { uint32_t ea = (uint32_t)(c.esp); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0004F6BF movaps xmm0, [esp]
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0004F6C3 movaps [esp], xmm0
    c.edx = R32(c.esp);  // 0004F6C7 mov edx, [esp]
    LoadSS(c, 0, R32(0x90218Cu));  // 0004F6CA movss xmm0, dword ptr [0x0090218C]
    c.ecx = c.eax + 0x90u;  // 0004F6D2 lea ecx, [eax+0x90]
    W32(c.ecx, c.edx);  // 0004F6D8 mov [ecx], edx
    c.edx = R32(c.esp + 0x4u);  // 0004F6DA mov edx, [esp+0x04]
    W32(c.ecx + 0x4u, c.edx);  // 0004F6DE mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0x8u);  // 0004F6E1 mov edx, [esp+0x08]
    W32(c.ecx + 0x8u, c.edx);  // 0004F6E5 mov [ecx+0x08], edx
    c.edx = R32(c.esp + 0xCu);  // 0004F6E8 mov edx, [esp+0x0C]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0004F6EC movss [esp+0x0C], xmm0
    LoadSS(c, 0, R32(0x902188u));  // 0004F6F2 movss xmm0, dword ptr [0x00902188]
    W32(c.ecx + 0xCu, c.edx);  // 0004F6FA mov [ecx+0x0C], edx
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 0004F6FD movss [esp+0x08], xmm0
    LoadSS(c, 0, R32(0x902184u));  // 0004F703 movss xmm0, dword ptr [0x00902184]
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 0004F70B movss [esp+0x04], xmm0
    LoadSS(c, 0, R32(0x902180u));  // 0004F711 movss xmm0, dword ptr [0x00902180]
    W32(c.esp, c.xmm[0].u[0]);  // 0004F719 movss [esp], xmm0
    { uint32_t ea = (uint32_t)(c.esp); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0004F71E movaps xmm0, [esp]
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0004F722 movaps [esp], xmm0
    c.edx = R32(c.esp);  // 0004F726 mov edx, [esp]
    LoadSS(c, 0, R32(0x90219Cu));  // 0004F729 movss xmm0, dword ptr [0x0090219C]
    c.ecx = c.eax + 0xA0u;  // 0004F731 lea ecx, [eax+0xA0]
    W32(c.ecx, c.edx);  // 0004F737 mov [ecx], edx
    c.edx = R32(c.esp + 0x4u);  // 0004F739 mov edx, [esp+0x04]
    W32(c.ecx + 0x4u, c.edx);  // 0004F73D mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0x8u);  // 0004F740 mov edx, [esp+0x08]
    W32(c.ecx + 0x8u, c.edx);  // 0004F744 mov [ecx+0x08], edx
    c.edx = R32(c.esp + 0xCu);  // 0004F747 mov edx, [esp+0x0C]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0004F74B movss [esp+0x0C], xmm0
    LoadSS(c, 0, R32(0x902198u));  // 0004F751 movss xmm0, dword ptr [0x00902198]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 0004F759 movss [esp+0x08], xmm0
    LoadSS(c, 0, R32(0x902194u));  // 0004F75F movss xmm0, dword ptr [0x00902194]
    W32(c.ecx + 0xCu, c.edx);  // 0004F767 mov [ecx+0x0C], edx
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 0004F76A movss [esp+0x04], xmm0
    LoadSS(c, 0, R32(0x902190u));  // 0004F770 movss xmm0, dword ptr [0x00902190]
    W32(c.esp, c.xmm[0].u[0]);  // 0004F778 movss [esp], xmm0
    { uint32_t ea = (uint32_t)(c.esp); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0004F77D movaps xmm0, [esp]
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0004F781 movaps [esp], xmm0
    c.edx = R32(c.esp);  // 0004F785 mov edx, [esp]
    LoadSS(c, 0, R32(0x89E728u));  // 0004F788 movss xmm0, dword ptr [0x0089E728]
    c.ecx = c.eax + 0xB0u;  // 0004F790 lea ecx, [eax+0xB0]
    W32(c.ecx, c.edx);  // 0004F796 mov [ecx], edx
    c.edx = R32(c.esp + 0x4u);  // 0004F798 mov edx, [esp+0x04]
    W32(c.ecx + 0x4u, c.edx);  // 0004F79C mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0x8u);  // 0004F79F mov edx, [esp+0x08]
    W32(c.ecx + 0x8u, c.edx);  // 0004F7A3 mov [ecx+0x08], edx
    c.edx = R32(c.esp + 0xCu);  // 0004F7A6 mov edx, [esp+0x0C]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0004F7AA movss [esp+0x0C], xmm0
    LoadSS(c, 0, R32(0x89E724u));  // 0004F7B0 movss xmm0, dword ptr [0x0089E724]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 0004F7B8 movss [esp+0x08], xmm0
    LoadSS(c, 0, R32(0x89E720u));  // 0004F7BE movss xmm0, dword ptr [0x0089E720]
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 0004F7C6 movss [esp+0x04], xmm0
    LoadSS(c, 0, R32(0x89E71Cu));  // 0004F7CC movss xmm0, dword ptr [0x0089E71C]
    W32(c.ecx + 0xCu, c.edx);  // 0004F7D4 mov [ecx+0x0C], edx
    W32(c.esp, c.xmm[0].u[0]);  // 0004F7D7 movss [esp], xmm0
    { uint32_t ea = (uint32_t)(c.esp); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0004F7DC movaps xmm0, [esp]
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0004F7E0 movaps [esp], xmm0
    c.ecx = R32(c.esp);  // 0004F7E4 mov ecx, [esp]
    c.edx = R32(c.esp + 0x4u);  // 0004F7E7 mov edx, [esp+0x04]
    c.eax = c.eax + 0xC0u;  // 0004F7EB add eax, 0xC0
    W32(c.eax, c.ecx);  // 0004F7F0 mov [eax], ecx
    c.ecx = R32(c.esp + 0x8u);  // 0004F7F2 mov ecx, [esp+0x08]
    W32(c.eax + 0x4u, c.edx);  // 0004F7F6 mov [eax+0x04], edx
    c.edx = R32(c.esp + 0xCu);  // 0004F7F9 mov edx, [esp+0x0C]
    W32(c.eax + 0x8u, c.ecx);  // 0004F7FD mov [eax+0x08], ecx
    W32(c.eax + 0xCu, c.edx);  // 0004F800 mov [eax+0x0C], edx
    c.esp = c.ebp;  // 0004F803 mov esp, ebp
    c.ebp = Pop(c);  // 0004F805 pop ebp
    return Ret(c);  // 0004F806 ret
}

}  // namespace
}  // namespace
DECOMP_FUNC(0004F370) { decomp::cdOcean_StoreWaveSet(ctx); }

// ---- a2 round 11 ----
// agent 2, round 11: drafted by tools/decomp/draft.py and reviewed against the game's listing, written register
// for register (src/decomp/regs.h); checked with made-up cases (tools/decomp/tests/a2_r11.h), autotest.py and in
// play where reached.
namespace decomp {
namespace {

using namespace decomp::regs;

// nglDebugShader_Draw (0007B670): (ecx mesh section): the debug shader's draw: alpha test off, the texture stage reset (0x75AC0), the world matrix (from the bone set or identity) loaded as transform constants, the debug vertex and pixel shaders set and the section's batch drawn (0x78890)
void nglDebugShader_Draw(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 0007B670 push ebp
    c.ebp = c.esp;  // 0007B671 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0007B673 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x64u;  // 0007B676 sub esp, 0x64
    c.eax = R32(0x902FACu);  // 0007B679 mov eax, [0x00902FAC]
    ua = c.eax;
    Push(c, c.ebx);  // 0007B680 push ebx
    Push(c, c.esi);  // 0007B681 push esi
    c.esi = c.ecx;  // 0007B682 mov esi, ecx
    Push(c, c.edi);  // 0007B684 push edi
    W32(c.esp + 0xCu, c.esi);  // 0007B685 mov [esp+0x0C], esi
    if (ua != 0) {  // 0007B689 jz 0x0007B69C
        Push(c, 0x0u);  // 0007B68B push 0x00
        CallAt(c, 0x003E80F0, 0x0007B692);  // 0007B68D call 0x003E80F0
        W32(0x902FACu, 0x0u);  // 0007B692 mov dword ptr [0x00902FAC], 0x00
    }
    Push(c, 0x0u);  // 0007B69C push 0x00
    Push(c, 0x0u);  // 0007B69E push 0x00
    Push(c, 0x2u);  // 0007B6A0 push 0x02
    c.ecx = 0x902F08u;  // 0007B6A2 mov ecx, 0x902F08
    CallAt(c, 0x00075AC0, 0x0007B6AC);  // 0007B6A7 call 0x00075AC0
    c.eax = R32(c.esi + 0xCu);  // 0007B6AC mov eax, [esi+0x0C]
    c.ebx = R32(0x902908u);  // 0007B6AF mov ebx, [0x00902908]
    c.esi = c.eax + 0x40u;  // 0007B6B5 lea esi, [eax+0x40]
    c.ecx = 0x10u;  // 0007B6B8 mov ecx, 0x10
    c.edi = c.esp + 0x20u;  // 0007B6BD lea edi, [esp+0x20]
    x86_rep_movs(c, kernel::g_base, 4);  // 0007B6C1 rep movsd
    c.edi = R32(c.eax + 0x8Cu);  // 0007B6C3 mov edi, [eax+0x8C]
    c.ecx = c.ebx;  // 0007B6C9 mov ecx, ebx
    c.eax = 0x1u;  // 0007B6CB mov eax, 0x01
    c.eax = c.eax << (c.ecx & 31);  // 0007B6D0 shl eax, cl
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0007B6D2 cdq
    c.ecx = c.eax;  // 0007B6D3 mov ecx, eax
    c.eax = R32(c.edi);  // 0007B6D5 mov eax, [edi]
    c.esi = c.ecx;  // 0007B6D7 mov esi, ecx
    c.esi = c.esi & c.eax;  // 0007B6D9 and esi, eax
    c.eax = c.edx;  // 0007B6DB mov eax, edx
    c.eax = c.eax & R32(c.edi + 0x4u);  // 0007B6DD and eax, [edi+0x04]
    if (c.esi != c.ecx) goto loc_0007B6EE;  // 0007B6E2 jnz 0x0007B6EE
    if (c.eax != c.edx) goto loc_0007B6EE;  // 0007B6E6 jnz 0x0007B6EE
    c.edi = R32(c.edi + c.ebx * 4 + 0x8u);  // 0007B6E8 mov edi, [edi+ebx*4+0x08]
    goto loc_0007B71C;  // 0007B6EC jmp 0x0007B71C
loc_0007B6EE:
    LoadSS(c, 0, R32(0x83EB20u));  // 0007B6EE movss xmm0, dword ptr [0x0083EB20]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0007B6F6 movss [esp+0x1C], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0007B6FC movss [esp+0x18], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0007B702 movss [esp+0x14], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0007B708 movss [esp+0x10], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0007B70E movaps xmm0, [esp+0x10]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0007B713 movaps [esp+0x10], xmm0
    c.edi = c.esp + 0x10u;  // 0007B718 lea edi, [esp+0x10]
loc_0007B71C:
    c.eax = R32(c.edi);  // 0007B71C mov eax, [edi]
    W32(c.esp + 0x60u, c.eax);  // 0007B71E mov [esp+0x60], eax
    c.ecx = R32(c.edi + 0x4u);  // 0007B722 mov ecx, [edi+0x04]
    W32(c.esp + 0x64u, c.ecx);  // 0007B725 mov [esp+0x64], ecx
    c.edx = R32(c.edi + 0x8u);  // 0007B729 mov edx, [edi+0x08]
    W32(c.esp + 0x68u, c.edx);  // 0007B72C mov [esp+0x68], edx
    c.eax = R32(c.edi + 0xCu);  // 0007B730 mov eax, [edi+0x0C]
    Push(c, 0x14u);  // 0007B733 push 0x14
    c.edx = c.esp + 0x24u;  // 0007B735 lea edx, [esp+0x24]
    c.ecx = 0x6u;  // 0007B739 mov ecx, 0x06
    W32(c.esp + 0x70u, c.eax);  // 0007B73E mov [esp+0x70], eax
    CallAt(c, 0x003E7490, 0x0007B747);  // 0007B742 call 0x003E7490
    Push(c, 0x903D68u);  // 0007B747 push 0x903D68
    CallAt(c, 0x000760C0, 0x0007B751);  // 0007B74C call 0x000760C0
    Push(c, 0x903D64u);  // 0007B751 push 0x903D64
    CallAt(c, 0x000760A0, 0x0007B75B);  // 0007B756 call 0x000760A0
    c.ecx = R32(c.esp + 0x14u);  // 0007B75B mov ecx, [esp+0x14]
    c.edx = R32(c.ecx + 0x10u);  // 0007B75F mov edx, [ecx+0x10]
    Push(c, c.edx);  // 0007B762 push edx
    CallAt(c, 0x00078890, 0x0007B768);  // 0007B763 call 0x00078890
    c.esp = c.esp + 0xCu;  // 0007B768 add esp, 0x0C
    c.edi = Pop(c);  // 0007B76B pop edi
    c.esi = Pop(c);  // 0007B76C pop esi
    c.ebx = Pop(c);  // 0007B76D pop ebx
    c.esp = c.ebp;  // 0007B76E mov esp, ebp
    c.ebp = Pop(c);  // 0007B770 pop ebp
    return Ret(c);  // 0007B771 ret
}

}  // namespace
}  // namespace
DECOMP_FUNC(0007B670) { decomp::nglDebugShader_Draw(ctx); }

// ---- a1 round 9 ----
// Agent 1, round 9: small functions of this module, drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes and
// return addresses as the game. Named by Ghidra where it names them, else from what the code does.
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
// lahf after ucomiss a, b (or fucomip with st0 a, st(i) b): ah from the compare's flags (zf 0x40, pf 4, cf 1;
// bit 1 is always set, sf and af clear)
inline uint32_t LahfOf(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}
// the parity flag: set when the low byte of a result has an even number of bits set
inline bool EvenParity(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}
// cdDebug_Draw (000469B0): the debug shader's draw: render states set for its pass, the vertex shader constants loaded and the mesh section drawn
void cdDebug_Draw(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 000469B0 push ebp
    c.ebp = c.esp;  // 000469B1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000469B3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x24u;  // 000469B6 sub esp, 0x24
    Push(c, c.ebx);  // 000469B9 push ebx
    c.ebx = R32(c.ecx + 0xCu);  // 000469BA mov ebx, [ecx+0x0C]
    W32(c.esp + 0x4u, c.ecx);  // 000469BD mov [esp+0x04], ecx
    c.ecx = R32(0x902908u);  // 000469C1 mov ecx, [0x00902908]
    Push(c, c.esi);  // 000469C7 push esi
    c.eax = 0x1u;  // 000469C8 mov eax, 0x01
    Push(c, c.edi);  // 000469CD push edi
    c.edi = R32(c.ebx + 0x8Cu);  // 000469CE mov edi, [ebx+0x8C]
    c.esi = R32(c.edi);  // 000469D4 mov esi, [edi]
    c.edi = R32(c.edi + 0x4u);  // 000469D6 mov edi, [edi+0x04]
    c.eax = c.eax << (c.ecx & 31);  // 000469D9 shl eax, cl
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 000469DB cdq
    c.esi = c.esi & c.eax;  // 000469DC and esi, eax
    c.edi = c.edi & c.edx;  // 000469DE and edi, edx
    if (c.esi != c.eax) goto loc_00046A28;  // 000469E2 jnz 0x00046A28
    if (c.edi != c.edx) goto loc_00046A28;  // 000469E6 jnz 0x00046A28
    c.ebx = R32(c.ebx + 0x8Cu);  // 000469E8 mov ebx, [ebx+0x8C]
    c.edi = R32(c.ebx);  // 000469EE mov edi, [ebx]
    c.esi = c.eax;  // 000469F0 mov esi, eax
    c.esi = c.esi & c.edi;  // 000469F2 and esi, edi
    c.edi = c.edx;  // 000469F4 mov edi, edx
    c.edi = c.edi & R32(c.ebx + 0x4u);  // 000469F6 and edi, [ebx+0x04]
    if (c.esi == c.eax) {  // 000469FB jnz 0x00046A05
        ua = c.edi; ub = c.edx;
        c.eax = c.ebx + c.ecx * 4 + 0x8u;  // 000469FF lea eax, [ebx+ecx*4+0x08]
        if (ua == ub) goto loc_00046A09;  // 00046A03 jz 0x00046A09
    }
    c.eax = c.esp + 0xCu;  // 00046A05 lea eax, [esp+0x0C]
loc_00046A09:
    c.eax = R32(c.eax);  // 00046A09 mov eax, [eax]
    c.ecx = R32(c.eax);  // 00046A0B mov ecx, [eax]
    W32(c.esp + 0x10u, c.ecx);  // 00046A0D mov [esp+0x10], ecx
    c.edx = R32(c.eax + 0x4u);  // 00046A11 mov edx, [eax+0x04]
    W32(c.esp + 0x14u, c.edx);  // 00046A14 mov [esp+0x14], edx
    c.ecx = R32(c.eax + 0x8u);  // 00046A18 mov ecx, [eax+0x08]
    W32(c.esp + 0x18u, c.ecx);  // 00046A1B mov [esp+0x18], ecx
    c.edx = R32(c.eax + 0xCu);  // 00046A1F mov edx, [eax+0x0C]
    W32(c.esp + 0x1Cu, c.edx);  // 00046A22 mov [esp+0x1C], edx
    goto loc_00046A5A;  // 00046A26 jmp 0x00046A5A
loc_00046A28:
    LoadSS(c, 0, R32(0x83EB24u));  // 00046A28 movss xmm0, dword ptr [0x0083EB24]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00046A30 movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 00046A36 movss xmm0, dword ptr [0x0083EB20]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00046A3E movss [esp+0x18], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00046A44 movss [esp+0x14], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00046A4A movss [esp+0x10], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00046A50 movaps xmm0, [esp+0x10]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00046A55 movaps [esp+0x10], xmm0
loc_00046A5A:
    c.eax = R32(0x902FACu);  // 00046A5A mov eax, [0x00902FAC]
    c.ebx = 0u;  // 00046A5F xor ebx, ebx
    if (c.eax != c.ebx) {  // 00046A63 jz 0x00046A71
        Push(c, c.ebx);  // 00046A65 push ebx
        CallAt(c, 0x003E80F0, 0x00046A6B);  // 00046A66 call 0x003E80F0
        W32(0x902FACu, c.ebx);  // 00046A6B mov [0x00902FAC], ebx
    }
    Push(c, c.ebx);  // 00046A71 push ebx
    Push(c, c.ebx);  // 00046A72 push ebx
    Push(c, 0x2u);  // 00046A73 push 0x02
    c.ecx = 0x902F08u;  // 00046A75 mov ecx, 0x902F08
    CallAt(c, 0x00075AC0, 0x00046A7F);  // 00046A7A call 0x00075AC0
    if (uint32_t(R8(0x902F93u)) != (c.ebx & 0xFF)) {  // 00046A85 jz 0x00046A9D
        W32(0x3F8320u, R32(0x3F8320u) | 0x2000u);  // 00046A87 or dword ptr [0x003F8320], 0x2000
        W32(0x3F8498u, c.ebx);  // 00046A91 mov [0x003F8498], ebx
        W8(0x902F93u, uint8_t((c.ebx & 0xFF)));  // 00046A97 mov byte ptr [0x00902F93], bl
    }
    c.edi = R32(c.esp + 0xCu);  // 00046A9D mov edi, [esp+0x0C]
    c.edx = R32(c.edi + 0xCu);  // 00046AA1 mov edx, [edi+0x0C]
    c.edx = c.edx + 0x40u;  // 00046AA4 add edx, 0x40
    Push(c, 0x10u);  // 00046AA7 push 0x10
    c.ecx = 0x6u;  // 00046AA9 mov ecx, 0x06
    CallAt(c, 0x003E7490, 0x00046AB3);  // 00046AAE call 0x003E7490
    c.edx = c.esp + 0x10u;  // 00046AB3 lea edx, [esp+0x10]
    c.ecx = 0xCu;  // 00046AB7 mov ecx, 0x0C
    CallAt(c, 0x003E7440, 0x00046AC1);  // 00046ABC call 0x003E7440
    Push(c, 0x901F88u);  // 00046AC1 push 0x901F88
    CallAt(c, 0x000760C0, 0x00046ACB);  // 00046AC6 call 0x000760C0
    Push(c, 0x901F90u);  // 00046ACB push 0x901F90
    CallAt(c, 0x000760A0, 0x00046AD5);  // 00046AD0 call 0x000760A0
    c.eax = R32(0x90259Cu);  // 00046AD5 mov eax, [0x0090259C]
    c.ecx = R32(c.eax + 0x394u);  // 00046ADA mov ecx, [eax+0x394]
    c.edx = R32(c.eax + 0x390u);  // 00046AE0 mov edx, [eax+0x390]
    Push(c, c.ecx);  // 00046AE6 push ecx
    c.ecx = R32(c.eax + 0x38Cu);  // 00046AE7 mov ecx, [eax+0x38C]
    Push(c, c.edx);  // 00046AED push edx
    c.edx = R32(c.eax + 0x388u);  // 00046AEE mov edx, [eax+0x388]
    c.eax = R32(c.edi + 0xCu);  // 00046AF4 mov eax, [edi+0x0C]
    Push(c, c.ecx);  // 00046AF7 push ecx
    Push(c, c.edx);  // 00046AF8 push edx
    Push(c, c.eax);  // 00046AF9 push eax
    Push(c, 0xFFFFFFAAu);  // 00046AFA push 0xFFFFFFAA
    CallAt(c, 0x000776F0, 0x00046B01);  // 00046AFC call 0x000776F0
    c.ecx = R32(0x90259Cu);  // 00046B01 mov ecx, [0x0090259C]
    LoadSS(c, 0, R32(0x83EB8Cu));  // 00046B07 movss xmm0, dword ptr [0x0083EB8C]
    { uint32_t ea = (uint32_t)(c.ecx + 0x3A0u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 00046B0F movaps xmm1, [ecx+0x3A0]
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 00046B16 shufps xmm0, xmm0, 0x00
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 00046B1A mulps xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 00046B1D movaps [esp+0x40], xmm1
    x87_push(c, double(F(c.esp + 0x4Cu)));  // 00046B22 fld [esp+0x4C]
    c.esp = c.esp + 0x20u;  // 00046B26 add esp, 0x20
    CallAt(c, 0x001F0BF4, 0x00046B2E);  // 00046B29 call 0x001F0BF4
    x87_push(c, double(F(c.esp + 0x20u)));  // 00046B2E fld [esp+0x20]
    c.esi = c.eax;  // 00046B32 mov esi, eax
    c.esi = c.esi << 8u;  // 00046B34 shl esi, 0x08
    CallAt(c, 0x001F0BF4, 0x00046B3C);  // 00046B37 call 0x001F0BF4
    x87_push(c, double(F(c.esp + 0x24u)));  // 00046B3C fld [esp+0x24]
    c.esi = c.esi | c.eax;  // 00046B40 or esi, eax
    c.esi = c.esi << 8u;  // 00046B42 shl esi, 0x08
    CallAt(c, 0x001F0BF4, 0x00046B4A);  // 00046B45 call 0x001F0BF4
    x87_push(c, double(F(c.esp + 0x28u)));  // 00046B4A fld [esp+0x28]
    c.esi = c.esi | c.eax;  // 00046B4E or esi, eax
    c.esi = c.esi << 8u;  // 00046B50 shl esi, 0x08
    CallAt(c, 0x001F0BF4, 0x00046B58);  // 00046B53 call 0x001F0BF4
    c.esi = c.esi | c.eax;  // 00046B58 or esi, eax
    if (R32(0x902F94u) != c.esi) {  // 00046B60 jz 0x00046B6E
        Push(c, c.esi);  // 00046B62 push esi
        CallAt(c, 0x003E8090, 0x00046B68);  // 00046B63 call 0x003E8090
        W32(0x902F94u, c.esi);  // 00046B68 mov [0x00902F94], esi
    }
    if (uint32_t(R8(0x902F93u)) != 0x1u) {  // 00046B75 jz 0x00046B92
        W32(0x3F8320u, R32(0x3F8320u) | 0x2000u);  // 00046B77 or dword ptr [0x003F8320], 0x2000
        W32(0x3F8498u, 0x1u);  // 00046B81 mov dword ptr [0x003F8498], 0x01
        W8(0x902F93u, uint8_t(0x1u));  // 00046B8B mov byte ptr [0x00902F93], 0x01
    }
    c.edx = R32(c.edi + 0x10u);  // 00046B92 mov edx, [edi+0x10]
    Push(c, c.edx);  // 00046B95 push edx
    CallAt(c, 0x00078890, 0x00046B9B);  // 00046B96 call 0x00078890
    c.esp = c.esp + 0x4u;  // 00046B9B add esp, 0x04
    c.edi = Pop(c);  // 00046B9E pop edi
    c.esi = Pop(c);  // 00046B9F pop esi
    c.ebx = Pop(c);  // 00046BA0 pop ebx
    c.esp = c.ebp;  // 00046BA1 mov esp, ebp
    c.ebp = Pop(c);  // 00046BA3 pop ebp
    return Ret(c);  // 00046BA4 ret
}

// nglSetDecalZBias (00047590): the decal depth bias set from an integer: the slope and constant bias render states changed (0x3E89F0) only when they differ from the kept ones
void nglSetDecalZBias(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 00047590 push ecx
    c.eax = R32(c.esp + 0x8u);  // 00047591 mov eax, [esp+0x08]
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00047595 fild [esp+0x08]
    ua = c.eax;
    Push(c, c.esi);  // 0004759B push esi
    c.esi = c.ecx;  // 0004759C mov esi, ecx
    if (int32_t(ua) < 0) {  // 0004759E jnl 0x000475A6
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 000475A0 fadd [0x0083EB2C]
    }
    c.xmm[1] = X86Xmm{};  // 000475A6 xorps xmm1, xmm1
    FstpF(c, c.esp + 0x4u);  // 000475A9 fstp [esp+0x04]
    LoadSS(c, 0, R32(c.esp + 0x4u));  // 000475AD movss xmm0, dword ptr [esp+0x04]
    LoadSS(c, 2, R32(c.esi + 0x80u));  // 000475B3 movss xmm2, dword ptr [esi+0x80]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 000475BB subss xmm1, xmm0
    SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], c.xmm[1].f[0]));  // 000475C2 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.esp + 0xCu, c.xmm[1].u[0]);  // 000475C6 movss [esp+0x0C], xmm1
    if (EvenParity(ua & ub)) {  // 000475CC jnp 0x000475F0
        c.edx = R32(c.esp + 0xCu);  // 000475CE mov edx, [esp+0x0C]
        c.ecx = 0x40388u;  // 000475D2 mov ecx, 0x40388
        CallAt(c, 0x003E89F0, 0x000475DC);  // 000475D7 call 0x003E89F0
        LoadSS(c, 0, R32(c.esp + 0xCu));  // 000475DC movss xmm0, dword ptr [esp+0x0C]
        W32(c.esi + 0x80u, c.xmm[0].u[0]);  // 000475E2 movss [esi+0x80], xmm0
        LoadSS(c, 0, R32(c.esp + 0x4u));  // 000475EA movss xmm0, dword ptr [esp+0x04]
    }
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x7B4150u);  // 000475F0 mulss xmm0, [0x007B4150]
    LoadSS(c, 1, R32(c.esi + 0x84u));  // 000475F8 movss xmm1, dword ptr [esi+0x84]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00047603 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00047607 movss [esp+0x0C], xmm0
    if (EvenParity(ua & ub)) {  // 0004760D jnp 0x0004762B
        c.edx = R32(c.esp + 0xCu);  // 0004760F mov edx, [esp+0x0C]
        c.ecx = 0x40384u;  // 00047613 mov ecx, 0x40384
        CallAt(c, 0x003E89F0, 0x0004761D);  // 00047618 call 0x003E89F0
        LoadSS(c, 0, R32(c.esp + 0xCu));  // 0004761D movss xmm0, dword ptr [esp+0x0C]
        W32(c.esi + 0x84u, c.xmm[0].u[0]);  // 00047623 movss [esi+0x84], xmm0
    }
    c.esi = Pop(c);  // 0004762B pop esi
    c.ecx = Pop(c);  // 0004762C pop ecx
    return Ret(c, 0x4);  // 0004762D ret 0x04
}

// cdSimplePrelit_Draw (0004DD50): the simple prelit shader's draw: render states, textures and constants set for its pass and the section drawn
void cdSimplePrelit_Draw(X86Context& c) {
    Push(c, c.ebp);  // 0004DD50 push ebp
    c.ebp = c.esp;  // 0004DD51 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0004DD53 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x54u;  // 0004DD56 sub esp, 0x54
    Push(c, c.ebx);  // 0004DD59 push ebx
    c.ebx = c.ecx;  // 0004DD5A mov ebx, ecx
    c.eax = R32(c.ebx + 0x14u);  // 0004DD5C mov eax, [ebx+0x14]
    Push(c, c.esi);  // 0004DD5F push esi
    c.ecx = 0u;  // 0004DD60 xor ecx, ecx
    Push(c, c.edi);  // 0004DD62 push edi
    c.edi = R32(c.eax + 0x20u);  // 0004DD63 mov edi, [eax+0x20]
    c.eax = R32(0x902FACu);  // 0004DD66 mov eax, [0x00902FAC]
    SetLow8(c.ecx, (c.edi == 0x2u) ? 1u : 0u);  // 0004DD6E setz cl
    c.ecx = c.ecx - 1u;  // 0004DD71 dec ecx
    c.ecx = c.ecx & 0x900u;  // 0004DD72 and ecx, 0x900
    c.esi = c.ecx;  // 0004DD78 mov esi, ecx
    if (c.eax != c.esi) {  // 0004DD7C jz 0x0004DD8A
        Push(c, c.esi);  // 0004DD7E push esi
        CallAt(c, 0x003E80F0, 0x0004DD84);  // 0004DD7F call 0x003E80F0
        W32(0x902FACu, c.esi);  // 0004DD84 mov [0x00902FAC], esi
    }
    SetLow8(c.eax, uint32_t(R8(0x902F64u)));  // 0004DD8A mov al, byte ptr [0x00902F64]
    if ((c.eax & 0xFF) != 0) {  // 0004DD91 jz 0x0004DDA6
        c.edx = 0u;  // 0004DD93 xor edx, edx
        c.ecx = 0x40304u;  // 0004DD95 mov ecx, 0x40304
        CallAt(c, 0x003E89F0, 0x0004DD9F);  // 0004DD9A call 0x003E89F0
        W8(0x902F64u, uint8_t(0x0u));  // 0004DD9F mov byte ptr [0x00902F64], 0x00
    }
    if (uint32_t(R8(0x902F58u)) != 0x1u) {  // 0004DDAD jz 0x0004DDC5
        c.edx = 0x1u;  // 0004DDAF mov edx, 0x01
        c.ecx = 0x40300u;  // 0004DDB4 mov ecx, 0x40300
        CallAt(c, 0x003E89F0, 0x0004DDBE);  // 0004DDB9 call 0x003E89F0
        W8(0x902F58u, uint8_t(0x1u));  // 0004DDBE mov byte ptr [0x00902F58], 0x01
    }
    c.eax = R32(0x902F5Cu);  // 0004DDC5 mov eax, [0x00902F5C]
    c.esi = 0x204u;  // 0004DDCA mov esi, 0x204
    if (c.eax != c.esi) {  // 0004DDD1 jz 0x0004DDE5
        c.edx = c.esi;  // 0004DDD3 mov edx, esi
        c.ecx = 0x4033Cu;  // 0004DDD5 mov ecx, 0x4033C
        CallAt(c, 0x003E89F0, 0x0004DDDF);  // 0004DDDA call 0x003E89F0
        W32(0x902F5Cu, c.esi);  // 0004DDDF mov [0x00902F5C], esi
    }
    c.eax = R32(0x902F60u);  // 0004DDE5 mov eax, [0x00902F60]
    c.esi = 0x80u;  // 0004DDEA mov esi, 0x80
    if (c.eax != c.esi) {  // 0004DDF1 jz 0x0004DE05
        c.edx = c.esi;  // 0004DDF3 mov edx, esi
        c.ecx = 0x40340u;  // 0004DDF5 mov ecx, 0x40340
        CallAt(c, 0x003E89F0, 0x0004DDFF);  // 0004DDFA call 0x003E89F0
        W32(0x902F60u, c.esi);  // 0004DDFF mov [0x00902F60], esi
    }
    c.esi = R32(c.ebx + 0xCu);  // 0004DE05 mov esi, [ebx+0x0C]
    c.esi = c.esi + 0x40u;  // 0004DE08 add esi, 0x40
    c.ecx = 0x10u;  // 0004DE0B mov ecx, 0x10
    c.edi = c.esp + 0x20u;  // 0004DE10 lea edi, [esp+0x20]
    x86_rep_movs(c, kernel::g_base, 4);  // 0004DE14 rep movsd
    Push(c, 0x10u);  // 0004DE16 push 0x10
    c.edx = c.esp + 0x24u;  // 0004DE18 lea edx, [esp+0x24]
    c.ecx = 0x6u;  // 0004DE1C mov ecx, 0x06
    CallAt(c, 0x003E7490, 0x0004DE26);  // 0004DE21 call 0x003E7490
    Push(c, 0x9020A4u);  // 0004DE26 push 0x9020A4
    CallAt(c, 0x000760C0, 0x0004DE30);  // 0004DE2B call 0x000760C0
    c.edx = R32(c.ebx + 0x14u);  // 0004DE30 mov edx, [ebx+0x14]
    c.eax = R32(c.edx + 0x1Cu);  // 0004DE33 mov eax, [edx+0x1C]
    Push(c, 0x3u);  // 0004DE36 push 0x03
    Push(c, 0x2u);  // 0004DE38 push 0x02
    Push(c, c.eax);  // 0004DE3A push eax
    Push(c, 0x0u);  // 0004DE3B push 0x00
    CallAt(c, 0x0006A760, 0x0004DE42);  // 0004DE3D call 0x0006A760
    c.ecx = R32(0x3F8320u);  // 0004DE42 mov ecx, [0x003F8320]
    c.edi = 0x1u;  // 0004DE48 mov edi, 0x01
    c.ecx = c.ecx | c.edi;  // 0004DE4D or ecx, edi
    Push(c, 0x9020A0u);  // 0004DE4F push 0x9020A0
    W32(0x3F5C68u, c.edi);  // 0004DE54 mov [0x003F5C68], edi
    W32(0x3F8320u, c.ecx);  // 0004DE5A mov [0x003F8320], ecx
    W32(0x3F5C6Cu, c.edi);  // 0004DE60 mov [0x003F5C6C], edi
    CallAt(c, 0x000760A0, 0x0004DE6B);  // 0004DE66 call 0x000760A0
    c.eax = R32(0x90259Cu);  // 0004DE6B mov eax, [0x0090259C]
    c.ecx = R32(c.eax + 0x394u);  // 0004DE70 mov ecx, [eax+0x394]
    c.edx = R32(c.eax + 0x390u);  // 0004DE76 mov edx, [eax+0x390]
    Push(c, c.ecx);  // 0004DE7C push ecx
    c.ecx = R32(c.eax + 0x38Cu);  // 0004DE7D mov ecx, [eax+0x38C]
    Push(c, c.edx);  // 0004DE83 push edx
    c.edx = R32(c.eax + 0x388u);  // 0004DE84 mov edx, [eax+0x388]
    c.eax = R32(c.ebx + 0xCu);  // 0004DE8A mov eax, [ebx+0x0C]
    Push(c, c.ecx);  // 0004DE8D push ecx
    Push(c, c.edx);  // 0004DE8E push edx
    Push(c, c.eax);  // 0004DE8F push eax
    Push(c, 0xFFFFFFAAu);  // 0004DE90 push 0xFFFFFFAA
    CallAt(c, 0x000776F0, 0x0004DE97);  // 0004DE92 call 0x000776F0
    c.ecx = R32(0x90259Cu);  // 0004DE97 mov ecx, [0x0090259C]
    LoadSS(c, 0, R32(0x83EB8Cu));  // 0004DE9D movss xmm0, dword ptr [0x0083EB8C]
    { uint32_t ea = (uint32_t)(c.ecx + 0x3A0u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0004DEA5 movaps xmm1, [ecx+0x3A0]
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 0004DEAC shufps xmm0, xmm0, 0x00
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 0004DEB0 mulps xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 0004DEB3 movaps [esp+0x40], xmm1
    x87_push(c, double(F(c.esp + 0x4Cu)));  // 0004DEB8 fld [esp+0x4C]
    c.esp = c.esp + 0x30u;  // 0004DEBC add esp, 0x30
    CallAt(c, 0x001F0BF4, 0x0004DEC4);  // 0004DEBF call 0x001F0BF4
    x87_push(c, double(F(c.esp + 0x10u)));  // 0004DEC4 fld [esp+0x10]
    c.esi = c.eax;  // 0004DEC8 mov esi, eax
    c.esi = c.esi << 8u;  // 0004DECA shl esi, 0x08
    CallAt(c, 0x001F0BF4, 0x0004DED2);  // 0004DECD call 0x001F0BF4
    x87_push(c, double(F(c.esp + 0x14u)));  // 0004DED2 fld [esp+0x14]
    c.esi = c.esi | c.eax;  // 0004DED6 or esi, eax
    c.esi = c.esi << 8u;  // 0004DED8 shl esi, 0x08
    CallAt(c, 0x001F0BF4, 0x0004DEE0);  // 0004DEDB call 0x001F0BF4
    x87_push(c, double(F(c.esp + 0x18u)));  // 0004DEE0 fld [esp+0x18]
    c.esi = c.esi | c.eax;  // 0004DEE4 or esi, eax
    c.esi = c.esi << 8u;  // 0004DEE6 shl esi, 0x08
    CallAt(c, 0x001F0BF4, 0x0004DEEE);  // 0004DEE9 call 0x001F0BF4
    c.esi = c.esi | c.eax;  // 0004DEEE or esi, eax
    if (R32(0x902F94u) != c.esi) {  // 0004DEF6 jz 0x0004DF04
        Push(c, c.esi);  // 0004DEF8 push esi
        CallAt(c, 0x003E8090, 0x0004DEFE);  // 0004DEF9 call 0x003E8090
        W32(0x902F94u, c.esi);  // 0004DEFE mov [0x00902F94], esi
    }
    if (uint32_t(R8(0x902F93u)) != 0x1u) {  // 0004DF0B jz 0x0004DF24
        W32(0x3F8320u, R32(0x3F8320u) | 0x2000u);  // 0004DF0D or dword ptr [0x003F8320], 0x2000
        W32(0x3F8498u, c.edi);  // 0004DF17 mov [0x003F8498], edi
        W8(0x902F93u, uint8_t(0x1u));  // 0004DF1D mov byte ptr [0x00902F93], 0x01
    }
    c.edx = R32(c.ebx + 0x10u);  // 0004DF24 mov edx, [ebx+0x10]
    Push(c, c.edx);  // 0004DF27 push edx
    CallAt(c, 0x00078890, 0x0004DF2D);  // 0004DF28 call 0x00078890
    c.esp = c.esp + 0x4u;  // 0004DF2D add esp, 0x04
    c.edi = Pop(c);  // 0004DF30 pop edi
    c.eax = c.eax | 0xFFFFFFFFu;  // 0004DF31 or eax, 0xFFFFFFFF
    c.esi = Pop(c);  // 0004DF34 pop esi
    W32(0x902FF0u, 0x9u);  // 0004DF35 mov dword ptr [0x00902FF0], 0x09
    W32(0x902FF4u, c.eax);  // 0004DF3F mov [0x00902FF4], eax
    W32(0x902FF8u, c.eax);  // 0004DF44 mov [0x00902FF8], eax
    c.ebx = Pop(c);  // 0004DF49 pop ebx
    c.esp = c.ebp;  // 0004DF4A mov esp, ebp
    c.ebp = Pop(c);  // 0004DF4C pop ebp
    return Ret(c);  // 0004DF4D ret
}

// cdWorldVertexLit_Draw (00052C50): the vertex-lit world shader's draw: render states, textures and constants set for its pass and the section drawn
void cdWorldVertexLit_Draw(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 00052C50 push ebp
    c.ebp = c.esp;  // 00052C51 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00052C53 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x54u;  // 00052C56 sub esp, 0x54
    SetLow8(c.eax, uint32_t(R8(0x902F58u)));  // 00052C59 mov al, byte ptr [0x00902F58]
    ua = (c.eax & 0xFF);
    Push(c, c.ebx);  // 00052C60 push ebx
    Push(c, c.esi);  // 00052C61 push esi
    Push(c, c.edi);  // 00052C62 push edi
    c.ebx = c.ecx;  // 00052C63 mov ebx, ecx
    if (ua != 0) {  // 00052C65 jz 0x00052C7A
        c.edx = 0u;  // 00052C67 xor edx, edx
        c.ecx = 0x40300u;  // 00052C69 mov ecx, 0x40300
        CallAt(c, 0x003E89F0, 0x00052C73);  // 00052C6E call 0x003E89F0
        W8(0x902F58u, uint8_t(0x0u));  // 00052C73 mov byte ptr [0x00902F58], 0x00
    }
    c.eax = R32(0x902F60u);  // 00052C7A mov eax, [0x00902F60]
    c.edi = 0u;  // 00052C7F xor edi, edi
    if (c.eax != c.edi) {  // 00052C83 jz 0x00052C97
        c.edx = 0u;  // 00052C85 xor edx, edx
        c.ecx = 0x40340u;  // 00052C87 mov ecx, 0x40340
        CallAt(c, 0x003E89F0, 0x00052C91);  // 00052C8C call 0x003E89F0
        W32(0x902F60u, c.edi);  // 00052C91 mov [0x00902F60], edi
    }
    c.eax = R32(0x902F5Cu);  // 00052C97 mov eax, [0x00902F5C]
    c.esi = 0x206u;  // 00052C9C mov esi, 0x206
    if (c.eax != c.esi) {  // 00052CA3 jz 0x00052CB7
        c.edx = c.esi;  // 00052CA5 mov edx, esi
        c.ecx = 0x4033Cu;  // 00052CA7 mov ecx, 0x4033C
        CallAt(c, 0x003E89F0, 0x00052CB1);  // 00052CAC call 0x003E89F0
        W32(0x902F5Cu, c.esi);  // 00052CB1 mov [0x00902F5C], esi
    }
    if (R32(0x902FACu) != c.edi) {  // 00052CBD jz 0x00052CCB
        Push(c, c.edi);  // 00052CBF push edi
        CallAt(c, 0x003E80F0, 0x00052CC5);  // 00052CC0 call 0x003E80F0
        W32(0x902FACu, c.edi);  // 00052CC5 mov [0x00902FAC], edi
    }
    Push(c, c.edi);  // 00052CCB push edi
    Push(c, c.edi);  // 00052CCC push edi
    Push(c, 0x2u);  // 00052CCD push 0x02
    c.ecx = 0x902F08u;  // 00052CCF mov ecx, 0x902F08
    CallAt(c, 0x00075AC0, 0x00052CD9);  // 00052CD4 call 0x00075AC0
    c.eax = R32(0x90259Cu);  // 00052CD9 mov eax, [0x0090259C]
    c.ecx = R32(c.eax + 0x394u);  // 00052CDE mov ecx, [eax+0x394]
    c.edx = R32(c.eax + 0x390u);  // 00052CE4 mov edx, [eax+0x390]
    Push(c, c.ecx);  // 00052CEA push ecx
    c.ecx = R32(c.eax + 0x38Cu);  // 00052CEB mov ecx, [eax+0x38C]
    Push(c, c.edx);  // 00052CF1 push edx
    c.edx = R32(c.eax + 0x388u);  // 00052CF2 mov edx, [eax+0x388]
    c.eax = R32(c.ebx + 0xCu);  // 00052CF8 mov eax, [ebx+0x0C]
    Push(c, c.ecx);  // 00052CFB push ecx
    Push(c, c.edx);  // 00052CFC push edx
    Push(c, c.eax);  // 00052CFD push eax
    Push(c, 0xFFFFFFB2u);  // 00052CFE push 0xFFFFFFB2
    CallAt(c, 0x000776F0, 0x00052D05);  // 00052D00 call 0x000776F0
    c.ecx = R32(0x90259Cu);  // 00052D05 mov ecx, [0x0090259C]
    LoadSS(c, 0, R32(0x83EB8Cu));  // 00052D0B movss xmm0, dword ptr [0x0083EB8C]
    { uint32_t ea = (uint32_t)(c.ecx + 0x3A0u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 00052D13 movaps xmm1, [ecx+0x3A0]
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 00052D1A shufps xmm0, xmm0, 0x00
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 00052D1E mulps xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x28u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 00052D21 movaps [esp+0x28], xmm1
    x87_push(c, double(F(c.esp + 0x34u)));  // 00052D26 fld [esp+0x34]
    c.esp = c.esp + 0x18u;  // 00052D2A add esp, 0x18
    CallAt(c, 0x001F0BF4, 0x00052D32);  // 00052D2D call 0x001F0BF4
    x87_push(c, double(F(c.esp + 0x10u)));  // 00052D32 fld [esp+0x10]
    c.esi = c.eax;  // 00052D36 mov esi, eax
    c.esi = c.esi << 8u;  // 00052D38 shl esi, 0x08
    CallAt(c, 0x001F0BF4, 0x00052D40);  // 00052D3B call 0x001F0BF4
    x87_push(c, double(F(c.esp + 0x14u)));  // 00052D40 fld [esp+0x14]
    c.esi = c.esi | c.eax;  // 00052D44 or esi, eax
    c.esi = c.esi << 8u;  // 00052D46 shl esi, 0x08
    CallAt(c, 0x001F0BF4, 0x00052D4E);  // 00052D49 call 0x001F0BF4
    x87_push(c, double(F(c.esp + 0x18u)));  // 00052D4E fld [esp+0x18]
    c.esi = c.esi | c.eax;  // 00052D52 or esi, eax
    c.esi = c.esi << 8u;  // 00052D54 shl esi, 0x08
    CallAt(c, 0x001F0BF4, 0x00052D5C);  // 00052D57 call 0x001F0BF4
    c.esi = c.esi | c.eax;  // 00052D5C or esi, eax
    if (R32(0x902F94u) != c.esi) {  // 00052D64 jz 0x00052D72
        Push(c, c.esi);  // 00052D66 push esi
        CallAt(c, 0x003E8090, 0x00052D6C);  // 00052D67 call 0x003E8090
        W32(0x902F94u, c.esi);  // 00052D6C mov [0x00902F94], esi
    }
    if (uint32_t(R8(0x902F93u)) != 0x1u) {  // 00052D79 jz 0x00052D96
        W32(0x3F8320u, R32(0x3F8320u) | 0x2000u);  // 00052D7B or dword ptr [0x003F8320], 0x2000
        W32(0x3F8498u, 0x1u);  // 00052D85 mov dword ptr [0x003F8498], 0x01
        W8(0x902F93u, uint8_t(0x1u));  // 00052D8F mov byte ptr [0x00902F93], 0x01
    }
    c.esi = R32(c.ebx + 0xCu);  // 00052D96 mov esi, [ebx+0x0C]
    c.esi = c.esi + 0x40u;  // 00052D99 add esi, 0x40
    c.ecx = 0x10u;  // 00052D9C mov ecx, 0x10
    c.edi = c.esp + 0x20u;  // 00052DA1 lea edi, [esp+0x20]
    x86_rep_movs(c, kernel::g_base, 4);  // 00052DA5 rep movsd
    Push(c, 0x10u);  // 00052DA7 push 0x10
    c.edx = c.esp + 0x24u;  // 00052DA9 lea edx, [esp+0x24]
    c.ecx = 0x6u;  // 00052DAD mov ecx, 0x06
    CallAt(c, 0x003E7490, 0x00052DB7);  // 00052DB2 call 0x003E7490
    c.edx = R32(c.ebx + 0x14u);  // 00052DB7 mov edx, [ebx+0x14]
    c.eax = R32(c.edx + 0x1Cu);  // 00052DBA mov eax, [edx+0x1C]
    Push(c, 0x3u);  // 00052DBD push 0x03
    Push(c, 0x2u);  // 00052DBF push 0x02
    Push(c, c.eax);  // 00052DC1 push eax
    Push(c, 0x0u);  // 00052DC2 push 0x00
    CallAt(c, 0x0006A760, 0x00052DC9);  // 00052DC4 call 0x0006A760
    c.eax = R32(0x3F8320u);  // 00052DC9 mov eax, [0x003F8320]
    c.esi = 0x1u;  // 00052DCE mov esi, 0x01
    c.eax = c.eax | c.esi;  // 00052DD3 or eax, esi
    Push(c, 0x9021F8u);  // 00052DD5 push 0x9021F8
    W32(0x3F5C68u, c.esi);  // 00052DDA mov [0x003F5C68], esi
    W32(0x3F8320u, c.eax);  // 00052DE0 mov [0x003F8320], eax
    W32(0x3F5C6Cu, c.esi);  // 00052DE5 mov [0x003F5C6C], esi
    CallAt(c, 0x000760C0, 0x00052DF0);  // 00052DEB call 0x000760C0
    c.esp = c.esp + 0x14u;  // 00052DF0 add esp, 0x14
    CallAt(c, 0x00045620, 0x00052DF8);  // 00052DF3 call 0x00045620
    if (c.eax == c.esi) {  // 00052DFA jnz 0x00052E03
        Push(c, 0x9021F4u);  // 00052DFC push 0x9021F4
        goto loc_00052E08;  // 00052E01 jmp 0x00052E08
    }
    Push(c, 0x902200u);  // 00052E03 push 0x902200
loc_00052E08:
    CallAt(c, 0x000760A0, 0x00052E0D);  // 00052E08 call 0x000760A0
    c.ecx = R32(c.ebx + 0x10u);  // 00052E0D mov ecx, [ebx+0x10]
    c.esp = c.esp + 0x4u;  // 00052E10 add esp, 0x04
    Push(c, c.ecx);  // 00052E13 push ecx
    CallAt(c, 0x00078890, 0x00052E19);  // 00052E14 call 0x00078890
    c.esp = c.esp + 0x4u;  // 00052E19 add esp, 0x04
    c.edi = Pop(c);  // 00052E1C pop edi
    c.eax = c.eax | 0xFFFFFFFFu;  // 00052E1D or eax, 0xFFFFFFFF
    c.esi = Pop(c);  // 00052E20 pop esi
    W32(0x902FF0u, 0x9u);  // 00052E21 mov dword ptr [0x00902FF0], 0x09
    W32(0x902FF4u, c.eax);  // 00052E2B mov [0x00902FF4], eax
    W32(0x902FF8u, c.eax);  // 00052E30 mov [0x00902FF8], eax
    c.ebx = Pop(c);  // 00052E35 pop ebx
    c.esp = c.ebp;  // 00052E36 mov esp, ebp
    c.ebp = Pop(c);  // 00052E38 pop ebp
    return Ret(c);  // 00052E39 ret
}

// cdBackground_Draw (000544A0): the background shader's draw: render states, textures and constants set for its pass and the section drawn
void cdBackground_Draw(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 000544A0 push ebp
    c.ebp = c.esp;  // 000544A1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000544A3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x54u;  // 000544A6 sub esp, 0x54
    ua = uint32_t(R8(0x902F58u)); ub = 0x1u;
    Push(c, c.ebx);  // 000544B0 push ebx
    Push(c, c.esi);  // 000544B1 push esi
    Push(c, c.edi);  // 000544B2 push edi
    c.ebx = c.ecx;  // 000544B3 mov ebx, ecx
    if (ua != ub) {  // 000544B5 jz 0x000544CD
        c.edx = 0x1u;  // 000544B7 mov edx, 0x01
        c.ecx = 0x40300u;  // 000544BC mov ecx, 0x40300
        CallAt(c, 0x003E89F0, 0x000544C6);  // 000544C1 call 0x003E89F0
        W8(0x902F58u, uint8_t(0x1u));  // 000544C6 mov byte ptr [0x00902F58], 0x01
    }
    c.eax = R32(0x902F60u);  // 000544CD mov eax, [0x00902F60]
    c.esi = 0x80u;  // 000544D2 mov esi, 0x80
    if (c.eax != c.esi) {  // 000544D9 jz 0x000544ED
        c.edx = c.esi;  // 000544DB mov edx, esi
        c.ecx = 0x40340u;  // 000544DD mov ecx, 0x40340
        CallAt(c, 0x003E89F0, 0x000544E7);  // 000544E2 call 0x003E89F0
        W32(0x902F60u, c.esi);  // 000544E7 mov [0x00902F60], esi
    }
    c.eax = R32(0x902F5Cu);  // 000544ED mov eax, [0x00902F5C]
    c.esi = 0x206u;  // 000544F2 mov esi, 0x206
    if (c.eax != c.esi) {  // 000544F9 jz 0x0005450D
        c.edx = c.esi;  // 000544FB mov edx, esi
        c.ecx = 0x4033Cu;  // 000544FD mov ecx, 0x4033C
        CallAt(c, 0x003E89F0, 0x00054507);  // 00054502 call 0x003E89F0
        W32(0x902F5Cu, c.esi);  // 00054507 mov [0x00902F5C], esi
    }
    SetLow8(c.eax, uint32_t(R8(0x902F64u)));  // 0005450D mov al, byte ptr [0x00902F64]
    if ((c.eax & 0xFF) != 0) {  // 00054514 jz 0x00054529
        c.edx = 0u;  // 00054516 xor edx, edx
        c.ecx = 0x40304u;  // 00054518 mov ecx, 0x40304
        CallAt(c, 0x003E89F0, 0x00054522);  // 0005451D call 0x003E89F0
        W8(0x902F64u, uint8_t(0x0u));  // 00054522 mov byte ptr [0x00902F64], 0x00
    }
    c.eax = R32(0x902FACu);  // 00054529 mov eax, [0x00902FAC]
    if (c.eax != 0) {  // 00054530 jz 0x00054543
        Push(c, 0x0u);  // 00054532 push 0x00
        CallAt(c, 0x003E80F0, 0x00054539);  // 00054534 call 0x003E80F0
        W32(0x902FACu, 0x0u);  // 00054539 mov dword ptr [0x00902FAC], 0x00
    }
    c.esi = R32(c.ebx + 0xCu);  // 00054543 mov esi, [ebx+0x0C]
    c.esi = c.esi + 0x40u;  // 00054546 add esi, 0x40
    c.ecx = 0x10u;  // 00054549 mov ecx, 0x10
    c.edi = c.esp + 0x20u;  // 0005454E lea edi, [esp+0x20]
    x86_rep_movs(c, kernel::g_base, 4);  // 00054552 rep movsd
    Push(c, 0x10u);  // 00054554 push 0x10
    c.edx = c.esp + 0x24u;  // 00054556 lea edx, [esp+0x24]
    c.ecx = 0x6u;  // 0005455A mov ecx, 0x06
    CallAt(c, 0x003E7490, 0x00054564);  // 0005455F call 0x003E7490
    c.eax = R32(c.ebx + 0x14u);  // 00054564 mov eax, [ebx+0x14]
    c.ecx = R32(c.eax + 0x1Cu);  // 00054567 mov ecx, [eax+0x1C]
    Push(c, 0x3u);  // 0005456A push 0x03
    Push(c, 0x2u);  // 0005456C push 0x02
    Push(c, c.ecx);  // 0005456E push ecx
    Push(c, 0x0u);  // 0005456F push 0x00
    CallAt(c, 0x0006A760, 0x00054576);  // 00054571 call 0x0006A760
    c.eax = R32(0x3F8320u);  // 00054576 mov eax, [0x003F8320]
    c.edi = 0x1u;  // 0005457B mov edi, 0x01
    c.eax = c.eax | c.edi;  // 00054580 or eax, edi
    Push(c, 0x90224Cu);  // 00054582 push 0x90224C
    W32(0x3F5C68u, c.edi);  // 00054587 mov [0x003F5C68], edi
    W32(0x3F8320u, c.eax);  // 0005458D mov [0x003F8320], eax
    W32(0x3F5C6Cu, c.edi);  // 00054592 mov [0x003F5C6C], edi
    CallAt(c, 0x000760C0, 0x0005459D);  // 00054598 call 0x000760C0
    c.esp = c.esp + 0x14u;  // 0005459D add esp, 0x14
    CallAt(c, 0x00045620, 0x000545A5);  // 000545A0 call 0x00045620
    if (c.eax == c.edi) {  // 000545A7 jnz 0x000545B0
        Push(c, 0x902254u);  // 000545A9 push 0x902254
        goto loc_000545B5;  // 000545AE jmp 0x000545B5
    }
    Push(c, 0x902248u);  // 000545B0 push 0x902248
loc_000545B5:
    CallAt(c, 0x000760A0, 0x000545BA);  // 000545B5 call 0x000760A0
    c.eax = R32(0x90259Cu);  // 000545BA mov eax, [0x0090259C]
    c.edx = R32(c.eax + 0x394u);  // 000545BF mov edx, [eax+0x394]
    c.ecx = R32(c.eax + 0x390u);  // 000545C5 mov ecx, [eax+0x390]
    c.esp = c.esp + 0x4u;  // 000545CB add esp, 0x04
    Push(c, c.edx);  // 000545CE push edx
    c.edx = R32(c.eax + 0x38Cu);  // 000545CF mov edx, [eax+0x38C]
    c.eax = R32(c.eax + 0x388u);  // 000545D5 mov eax, [eax+0x388]
    Push(c, c.ecx);  // 000545DB push ecx
    c.ecx = R32(c.ebx + 0xCu);  // 000545DC mov ecx, [ebx+0x0C]
    Push(c, c.edx);  // 000545DF push edx
    Push(c, c.eax);  // 000545E0 push eax
    Push(c, c.ecx);  // 000545E1 push ecx
    Push(c, 0xFFFFFFB2u);  // 000545E2 push 0xFFFFFFB2
    CallAt(c, 0x000776F0, 0x000545E9);  // 000545E4 call 0x000776F0
    c.edx = R32(0x90259Cu);  // 000545E9 mov edx, [0x0090259C]
    LoadSS(c, 0, R32(0x83EB8Cu));  // 000545EF movss xmm0, dword ptr [0x0083EB8C]
    { uint32_t ea = (uint32_t)(c.edx + 0x3A0u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000545F7 movaps xmm1, [edx+0x3A0]
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 000545FE shufps xmm0, xmm0, 0x00
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 00054602 mulps xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x28u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 00054605 movaps [esp+0x28], xmm1
    x87_push(c, double(F(c.esp + 0x34u)));  // 0005460A fld [esp+0x34]
    c.esp = c.esp + 0x18u;  // 0005460E add esp, 0x18
    CallAt(c, 0x001F0BF4, 0x00054616);  // 00054611 call 0x001F0BF4
    x87_push(c, double(F(c.esp + 0x10u)));  // 00054616 fld [esp+0x10]
    c.esi = c.eax;  // 0005461A mov esi, eax
    c.esi = c.esi << 8u;  // 0005461C shl esi, 0x08
    CallAt(c, 0x001F0BF4, 0x00054624);  // 0005461F call 0x001F0BF4
    x87_push(c, double(F(c.esp + 0x14u)));  // 00054624 fld [esp+0x14]
    c.esi = c.esi | c.eax;  // 00054628 or esi, eax
    c.esi = c.esi << 8u;  // 0005462A shl esi, 0x08
    CallAt(c, 0x001F0BF4, 0x00054632);  // 0005462D call 0x001F0BF4
    x87_push(c, double(F(c.esp + 0x18u)));  // 00054632 fld [esp+0x18]
    c.esi = c.esi | c.eax;  // 00054636 or esi, eax
    c.esi = c.esi << 8u;  // 00054638 shl esi, 0x08
    CallAt(c, 0x001F0BF4, 0x00054640);  // 0005463B call 0x001F0BF4
    c.esi = c.esi | c.eax;  // 00054640 or esi, eax
    if (R32(0x902F94u) != c.esi) {  // 00054648 jz 0x00054656
        Push(c, c.esi);  // 0005464A push esi
        CallAt(c, 0x003E8090, 0x00054650);  // 0005464B call 0x003E8090
        W32(0x902F94u, c.esi);  // 00054650 mov [0x00902F94], esi
    }
    if (uint32_t(R8(0x902F93u)) != 0x1u) {  // 0005465D jz 0x00054676
        W32(0x3F8320u, R32(0x3F8320u) | 0x2000u);  // 0005465F or dword ptr [0x003F8320], 0x2000
        W32(0x3F8498u, c.edi);  // 00054669 mov [0x003F8498], edi
        W8(0x902F93u, uint8_t(0x1u));  // 0005466F mov byte ptr [0x00902F93], 0x01
    }
    c.eax = R32(c.ebx + 0x10u);  // 00054676 mov eax, [ebx+0x10]
    Push(c, c.eax);  // 00054679 push eax
    CallAt(c, 0x00078890, 0x0005467F);  // 0005467A call 0x00078890
    c.esp = c.esp + 0x4u;  // 0005467F add esp, 0x04
    c.edi = Pop(c);  // 00054682 pop edi
    c.eax = c.eax | 0xFFFFFFFFu;  // 00054683 or eax, 0xFFFFFFFF
    c.esi = Pop(c);  // 00054686 pop esi
    W32(0x902FF0u, 0x9u);  // 00054687 mov dword ptr [0x00902FF0], 0x09
    W32(0x902FF4u, c.eax);  // 00054691 mov [0x00902FF4], eax
    W32(0x902FF8u, c.eax);  // 00054696 mov [0x00902FF8], eax
    c.ebx = Pop(c);  // 0005469B pop ebx
    c.esp = c.ebp;  // 0005469C mov esp, ebp
    c.ebp = Pop(c);  // 0005469E pop ebp
    return Ret(c);  // 0005469F ret
}

}  // namespace
}  // namespace
DECOMP_FUNC(000469B0) { decomp::cdDebug_Draw(ctx); }
DECOMP_FUNC(00047590) { decomp::nglSetDecalZBias(ctx); }
DECOMP_FUNC(0004DD50) { decomp::cdSimplePrelit_Draw(ctx); }
DECOMP_FUNC(00052C50) { decomp::cdWorldVertexLit_Draw(ctx); }
DECOMP_FUNC(000544A0) { decomp::cdBackground_Draw(ctx); }
// ---- a2 round 12 ----
// agent 2, round 12: drafted by tools/decomp/draft.py and reviewed against the game's listing, written register
// for register (src/decomp/regs.h); checked with made-up cases (tools/decomp/tests/a2_r12.h), autotest.py and in
// play where reached.
namespace decomp {
namespace {

using namespace decomp::regs;

}  // namespace
}  // namespace

// ---- a3 round 11 ----
// Agent 3, round 11: ngl renderer functions: frames, scenes, fonts, text, meshes, skip lists, textures and debug draws.
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, strings,
// globals). Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction
// it comes from) and reviewed against the generated listing: registers, pushes, calls with the game's return
// addresses and branches as the game's. Checked against the original in play where reached and with made-up
// cases (tools/decomp/tests/a3_n11.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
inline double& ST_a3r11(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
inline void FstpF_a3r11(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST_a3r11(c, 0));
    x87_pop(c);
}
inline uint32_t LahfOf_a3r11(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}
inline bool EvenParity_a3r11(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return (v & 1) == 0;
}
}  // namespace

// nglCallTextureCallback (0006E950): calls the texture callback through a small functor
void nglCallTextureCallback(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 0006E950 sub esp, 0x0C
    W32(c.esp + 0x4u, c.ecx);  // 0006E953 mov [esp+0x04], ecx
    c.ecx = c.esp;  // 0006E957 lea ecx, [esp]
    W32(c.esp + 0x8u, 0x0u);  // 0006E95A mov dword ptr [esp+0x08], 0x00
    W32(c.esp, 0x7BE7D8u);  // 0006E962 mov dword ptr [esp], 0x7BE7D8
    CallAt(c, R32(0x7BE7DCu), 0x0006E96F);  // 0006E969 call [0x007BE7DC]
    c.ecx = R32(c.esp + 0x10u);  // 0006E96F mov ecx, [esp+0x10]
    W32(c.ecx, c.eax);  // 0006E973 mov [ecx], eax
    c.eax = c.ecx;  // 0006E975 mov eax, ecx
    c.esp = c.esp + 0xCu;  // 0006E977 add esp, 0x0C
    return Ret(c, 0x4);  // 0006E97A ret 0x04
}

// nglTextureCallback_New (0006E980): makes a texture callback object
void nglTextureCallback_New(X86Context& c) {
    Push(c, 0x0u);  // 0006E980 push 0x00
    Push(c, 0x4u);  // 0006E982 push 0x04
    Push(c, 0x8u);  // 0006E984 push 0x08
    CallAt(c, 0x00093950, 0x0006E98B);  // 0006E986 call 0x00093950
    c.esp = c.esp + 0xCu;  // 0006E98B add esp, 0x0C
    if (c.eax != 0) {  // 0006E990 jz 0x0006E9A2
        c.ecx = R32(c.esp + 0x4u);  // 0006E992 mov ecx, [esp+0x04]
        W32(c.eax, 0x7BE7F4u);  // 0006E996 mov dword ptr [eax], 0x7BE7F4
        W32(c.eax + 0x4u, c.ecx);  // 0006E99C mov [eax+0x04], ecx
        return Ret(c, 0x4);  // 0006E99F ret 0x04
    }
    c.edx = R32(c.esp + 0x4u);  // 0006E9A2 mov edx, [esp+0x04]
    W32(c.eax + 0x4u, c.edx);  // 0006E9A6 mov [eax+0x04], edx
    return Ret(c, 0x4);  // 0006E9A9 ret 0x04
}

// nglEmptyStub4 (0006E9B0): does nothing
void nglEmptyStub4(X86Context& c) {
    return Ret(c);  // 0006E9B0 ret
}

// nglInitFrameBuffers (0006E9C0): sets up the frame buffer textures
void nglInitFrameBuffers(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x8A2F40u);  // 0006E9C0 mov eax, [0x008A2F40]
    c.esp = c.esp - 0x3Cu;  // 0006E9C5 sub esp, 0x3C
    ua = c.eax;
    Push(c, c.esi);  // 0006E9CA push esi
    if (ua != 0) {  // 0006E9CB jz 0x0006EC0A
        Push(c, c.edi);  // 0006E9D1 push edi
        c.eax = 0u;  // 0006E9D2 xor eax, eax
        c.ecx = 0x1Du;  // 0006E9D4 mov ecx, 0x1D
        c.edi = 0x902CD8u;  // 0006E9D9 mov edi, 0x902CD8
        x86_rep_stos(c, kernel::g_base, 4);  // 0006E9DE rep stosd
        Push(c, c.eax);  // 0006E9E0 push eax
        c.ecx = 0x1Du;  // 0006E9E1 mov ecx, 0x1D
        c.edi = 0x902D50u;  // 0006E9E6 mov edi, 0x902D50
        x86_rep_stos(c, kernel::g_base, 4);  // 0006E9EB rep stosd
        Push(c, 0x4u);  // 0006E9ED push 0x04
        c.ecx = 0x1Du;  // 0006E9EF mov ecx, 0x1D
        c.edi = 0x902DC8u;  // 0006E9F4 mov edi, 0x902DC8
        Push(c, 0x4u);  // 0006E9F9 push 0x04
        x86_rep_stos(c, kernel::g_base, 4);  // 0006E9FB rep stosd
        CallAt(c, 0x00093950, 0x0006EA02);  // 0006E9FD call 0x00093950
        W32(0x902D0Cu, c.eax);  // 0006EA02 mov [0x00902D0C], eax
        c.eax = R32(0x902D00u);  // 0006EA07 mov eax, [0x00902D00]
        c.esp = c.esp + 0xCu;  // 0006EA0C add esp, 0x0C
        c.edi = 0x6u;  // 0006EA0F mov edi, 0x06
        c.eax = c.eax | c.edi;  // 0006EA14 or eax, edi
        Push(c, 0x7BEA80u);  // 0006EA16 push 0x7BEA80
        c.ecx = c.esp + 0x28u;  // 0006EA1B lea ecx, [esp+0x28]
        W32(0x902D00u, c.eax);  // 0006EA1F mov [0x00902D00], eax
        CallAt(c, 0x00011060, 0x0006EA29);  // 0006EA24 call 0x00011060
        c.ecx = R32(c.esp + 0x28u);  // 0006EA29 mov ecx, [esp+0x28]
        c.eax = R32(c.esp + 0x24u);  // 0006EA2D mov eax, [esp+0x24]
        c.edx = R32(c.esp + 0x2Cu);  // 0006EA31 mov edx, [esp+0x2C]
        W32(0x902D30u, c.ecx);  // 0006EA35 mov [0x00902D30], ecx
        c.ecx = R32(c.esp + 0x34u);  // 0006EA3B mov ecx, [esp+0x34]
        W32(0x902D2Cu, c.eax);  // 0006EA3F mov [0x00902D2C], eax
        c.eax = R32(c.esp + 0x30u);  // 0006EA44 mov eax, [esp+0x30]
        W32(0x902D34u, c.edx);  // 0006EA48 mov [0x00902D34], edx
        c.edx = R32(c.esp + 0x38u);  // 0006EA4E mov edx, [esp+0x38]
        W32(0x902D3Cu, c.ecx);  // 0006EA52 mov [0x00902D3C], ecx
        c.ecx = R32(c.esp + 0x40u);  // 0006EA58 mov ecx, [esp+0x40]
        W32(0x902D38u, c.eax);  // 0006EA5C mov [0x00902D38], eax
        c.eax = R32(c.esp + 0x3Cu);  // 0006EA61 mov eax, [esp+0x3C]
        W32(0x902D40u, c.edx);  // 0006EA65 mov [0x00902D40], edx
        c.edx = R32(0x902758u);  // 0006EA6B mov edx, [0x00902758]
        W32(0x902D48u, c.ecx);  // 0006EA71 mov [0x00902D48], ecx
        c.ecx = R32(0x9025F0u);  // 0006EA77 mov ecx, [0x009025F0]
        c.esi = 0x1u;  // 0006EA7D mov esi, 0x01
        W32(0x902D44u, c.eax);  // 0006EA82 mov [0x00902D44], eax
        W32(0x902CDCu, 0x201u);  // 0006EA87 mov dword ptr [0x00902CDC], 0x201
        W32(0x902CF0u, c.esi);  // 0006EA91 mov [0x00902CF0], esi
        W32(0x902CE0u, c.edx);  // 0006EA97 mov [0x00902CE0], edx
        W32(0x902D10u, 0x0u);  // 0006EA9D mov dword ptr [0x00902D10], 0x00
        c.eax = R32(c.ecx);  // 0006EAA7 mov eax, [ecx]
        Push(c, 0x902CD8u);  // 0006EAA9 push 0x902CD8
        CallAt(c, R32(c.eax + 0xCu), 0x0006EAB1);  // 0006EAAE call [eax+0x0C]
        Push(c, 0x0u);  // 0006EAB1 push 0x00
        Push(c, 0x4u);  // 0006EAB3 push 0x04
        Push(c, 0x4u);  // 0006EAB5 push 0x04
        CallAt(c, 0x00093950, 0x0006EABC);  // 0006EAB7 call 0x00093950
        c.edx = R32(0x902D78u);  // 0006EABC mov edx, [0x00902D78]
        c.esp = c.esp + 0xCu;  // 0006EAC2 add esp, 0x0C
        c.edx = c.edx | c.edi;  // 0006EAC5 or edx, edi
        Push(c, 0x7BEA70u);  // 0006EAC7 push 0x7BEA70
        c.ecx = c.esp + 0x28u;  // 0006EACC lea ecx, [esp+0x28]
        W32(0x902D84u, c.eax);  // 0006EAD0 mov [0x00902D84], eax
        W32(0x902D78u, c.edx);  // 0006EAD5 mov [0x00902D78], edx
        CallAt(c, 0x00011060, 0x0006EAE0);  // 0006EADB call 0x00011060
        c.ecx = R32(c.esp + 0x24u);  // 0006EAE0 mov ecx, [esp+0x24]
        c.edx = R32(c.esp + 0x28u);  // 0006EAE4 mov edx, [esp+0x28]
        c.eax = R32(c.esp + 0x2Cu);  // 0006EAE8 mov eax, [esp+0x2C]
        W32(0x902DA4u, c.ecx);  // 0006EAEC mov [0x00902DA4], ecx
        c.ecx = R32(c.esp + 0x30u);  // 0006EAF2 mov ecx, [esp+0x30]
        W32(0x902DA8u, c.edx);  // 0006EAF6 mov [0x00902DA8], edx
        c.edx = R32(c.esp + 0x34u);  // 0006EAFC mov edx, [esp+0x34]
        W32(0x902DACu, c.eax);  // 0006EB00 mov [0x00902DAC], eax
        c.eax = R32(c.esp + 0x38u);  // 0006EB05 mov eax, [esp+0x38]
        W32(0x902DB0u, c.ecx);  // 0006EB09 mov [0x00902DB0], ecx
        c.ecx = R32(c.esp + 0x3Cu);  // 0006EB0F mov ecx, [esp+0x3C]
        W32(0x902DB4u, c.edx);  // 0006EB13 mov [0x00902DB4], edx
        c.edx = R32(c.esp + 0x40u);  // 0006EB19 mov edx, [esp+0x40]
        W32(0x902DB8u, c.eax);  // 0006EB1D mov [0x00902DB8], eax
        c.eax = R32(0x902758u);  // 0006EB22 mov eax, [0x00902758]
        W32(0x902DBCu, c.ecx);  // 0006EB27 mov [0x00902DBC], ecx
        W32(0x902DC0u, c.edx);  // 0006EB2D mov [0x00902DC0], edx
        W32(0x902D54u, 0x5201u);  // 0006EB33 mov dword ptr [0x00902D54], 0x5201
        W32(0x902D68u, c.esi);  // 0006EB3D mov [0x00902D68], esi
        c.ecx = R32(0x9025F0u);  // 0006EB43 mov ecx, [0x009025F0]
        W32(0x902D58u, c.eax);  // 0006EB49 mov [0x00902D58], eax
        W32(0x902D88u, 0x902DC8u);  // 0006EB4E mov dword ptr [0x00902D88], 0x902DC8
        c.edx = R32(c.ecx);  // 0006EB58 mov edx, [ecx]
        Push(c, 0x902D50u);  // 0006EB5A push 0x902D50
        CallAt(c, R32(c.edx + 0xCu), 0x0006EB62);  // 0006EB5F call [edx+0x0C]
        c.eax = R32(0x902DF0u);  // 0006EB62 mov eax, [0x00902DF0]
        c.eax = c.eax | c.edi;  // 0006EB67 or eax, edi
        Push(c, 0x7BEA60u);  // 0006EB69 push 0x7BEA60
        c.ecx = c.esp + 0x28u;  // 0006EB6E lea ecx, [esp+0x28]
        W32(0x902DF0u, c.eax);  // 0006EB72 mov [0x00902DF0], eax
        CallAt(c, 0x00011060, 0x0006EB7C);  // 0006EB77 call 0x00011060
        c.ecx = R32(c.esp + 0x28u);  // 0006EB7C mov ecx, [esp+0x28]
        c.eax = R32(c.esp + 0x24u);  // 0006EB80 mov eax, [esp+0x24]
        c.edx = R32(c.esp + 0x2Cu);  // 0006EB84 mov edx, [esp+0x2C]
        W32(0x902E20u, c.ecx);  // 0006EB88 mov [0x00902E20], ecx
        c.ecx = R32(c.esp + 0x34u);  // 0006EB8E mov ecx, [esp+0x34]
        W32(0x902E1Cu, c.eax);  // 0006EB92 mov [0x00902E1C], eax
        c.eax = R32(c.esp + 0x30u);  // 0006EB97 mov eax, [esp+0x30]
        W32(0x902E24u, c.edx);  // 0006EB9B mov [0x00902E24], edx
        c.edx = R32(c.esp + 0x38u);  // 0006EBA1 mov edx, [esp+0x38]
        W32(0x902E2Cu, c.ecx);  // 0006EBA5 mov [0x00902E2C], ecx
        c.ecx = R32(c.esp + 0x40u);  // 0006EBAB mov ecx, [esp+0x40]
        W32(0x902E28u, c.eax);  // 0006EBAF mov [0x00902E28], eax
        c.eax = R32(c.esp + 0x3Cu);  // 0006EBB4 mov eax, [esp+0x3C]
        W32(0x902E30u, c.edx);  // 0006EBB8 mov [0x00902E30], edx
        c.edx = R32(0x902774u);  // 0006EBBE mov edx, [0x00902774]
        W32(0x902E38u, c.ecx);  // 0006EBC4 mov [0x00902E38], ecx
        c.ecx = R32(0x9025F0u);  // 0006EBCA mov ecx, [0x009025F0]
        W32(0x902E34u, c.eax);  // 0006EBD0 mov [0x00902E34], eax
        W32(0x902DCCu, 0x2201u);  // 0006EBD5 mov dword ptr [0x00902DCC], 0x2201
        W32(0x902DE0u, c.esi);  // 0006EBDF mov [0x00902DE0], esi
        W32(0x902DD0u, c.edx);  // 0006EBE5 mov [0x00902DD0], edx
        W32(0x902E00u, 0x0u);  // 0006EBEB mov dword ptr [0x00902E00], 0x00
        c.eax = R32(c.ecx);  // 0006EBF5 mov eax, [ecx]
        Push(c, 0x902DC8u);  // 0006EBF7 push 0x902DC8
        CallAt(c, R32(c.eax + 0xCu), 0x0006EBFF);  // 0006EBFC call [eax+0x0C]
        W32(0x8A2F40u, 0x0u);  // 0006EBFF mov dword ptr [0x008A2F40], 0x00
        c.edi = Pop(c);  // 0006EC09 pop edi
    }
    c.esi = R32(0x902D84u);  // 0006EC0A mov esi, [0x00902D84]
    Push(c, 0x0u);  // 0006EC10 push 0x00
    CallAt(c, 0x003E5720, 0x0006EC17);  // 0006EC12 call 0x003E5720
    W32(c.esi, c.eax);  // 0006EC17 mov [esi], eax
    CallAt(c, 0x003E5B70, 0x0006EC1E);  // 0006EC19 call 0x003E5B70
    c.ecx = R32(0x902894u);  // 0006EC1E mov ecx, [0x00902894]
    c.esi = R32(0x902D0Cu);  // 0006EC24 mov esi, [0x00902D0C]
    W32(0x902DFCu, c.eax);  // 0006EC2A mov [0x00902DFC], eax
    c.eax = R32(0x902890u);  // 0006EC2F mov eax, [0x00902890]
    W32(0x902D64u, c.ecx);  // 0006EC34 mov [0x00902D64], ecx
    W32(0x902DDCu, c.ecx);  // 0006EC3A mov [0x00902DDC], ecx
    c.ecx = R32(0x902D84u);  // 0006EC40 mov ecx, [0x00902D84]
    W32(0x902D60u, c.eax);  // 0006EC46 mov [0x00902D60], eax
    W32(0x902DD8u, c.eax);  // 0006EC4B mov [0x00902DD8], eax
    c.edx = R32(c.ecx);  // 0006EC50 mov edx, [ecx]
    Push(c, 0xFFFFFFFFu);  // 0006EC52 push 0xFFFFFFFF
    W32(0x902D80u, c.edx);  // 0006EC54 mov [0x00902D80], edx
    CallAt(c, 0x003E5720, 0x0006EC5F);  // 0006EC5A call 0x003E5720
    W32(c.esi, c.eax);  // 0006EC5F mov [esi], eax
    c.ecx = R32(0x902D0Cu);  // 0006EC61 mov ecx, [0x00902D0C]
    c.edx = R32(c.ecx);  // 0006EC67 mov edx, [ecx]
    c.eax = c.esp + 0x4u;  // 0006EC69 lea eax, [esp+0x04]
    Push(c, c.eax);  // 0006EC6D push eax
    Push(c, c.edx);  // 0006EC6E push edx
    CallAt(c, 0x003EBE30, 0x0006EC74);  // 0006EC6F call 0x003EBE30
    c.eax = R32(c.esp + 0x18u);  // 0006EC74 mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 0006EC78 mov ecx, [esp+0x1C]
    c.edx = R32(0x902D0Cu);  // 0006EC7C mov edx, [0x00902D0C]
    W32(0x902CE8u, c.eax);  // 0006EC82 mov [0x00902CE8], eax
    W32(0x902CECu, c.ecx);  // 0006EC87 mov [0x00902CEC], ecx
    c.eax = R32(c.edx);  // 0006EC8D mov eax, [edx]
    W32(0x902D08u, c.eax);  // 0006EC8F mov [0x00902D08], eax
    c.esi = Pop(c);  // 0006EC94 pop esi
    c.esp = c.esp + 0x3Cu;  // 0006EC95 add esp, 0x3C
    return Ret(c);  // 0006EC98 ret
}

// nglFreeTexture (0006ECE0): frees a texture
void nglFreeTexture(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0006ECE0 push esi
    Push(c, c.edi);  // 0006ECE1 push edi
    c.edi = R32(c.esp + 0xCu);  // 0006ECE2 mov edi, [esp+0x0C]
    c.esi = 0u;  // 0006ECE6 xor esi, esi
    if (c.edi == c.esi) goto loc_0006EE2F;  // 0006ECEA jz 0x0006EE2F
    if (uint32_t(R8(c.edi + 0x4u)) == 0x10u) goto loc_0006EE2F;  // 0006ECF4 jz 0x0006EE2F
    Push(c, c.edi);  // 0006ECFA push edi
    CallAt(c, 0x00063600, 0x0006ED00);  // 0006ECFB call 0x00063600
    c.esp = c.esp + 0x4u;  // 0006ED00 add esp, 0x04
    if ((c.eax & 0xFF) == 0) {  // 0006ED05 jnz 0x0006ED2B
        Push(c, c.esi);  // 0006ED07 push esi
        Push(c, c.esi);  // 0006ED08 push esi
        Push(c, c.esi);  // 0006ED09 push esi
        W32(0x903C88u, c.esi);  // 0006ED0A mov [0x00903C88], esi
        W32(0x903C8Cu, c.esi);  // 0006ED10 mov [0x00903C8C], esi
        W32(0x903C90u, c.esi);  // 0006ED16 mov [0x00903C90], esi
        CallAt(c, 0x003E75E0, 0x0006ED21);  // 0006ED1C call 0x003E75E0
        CallAt(c, 0x0006A6C0, 0x0006ED26);  // 0006ED21 call 0x0006A6C0
        CallAt(c, 0x003E6200, 0x0006ED2B);  // 0006ED26 call 0x003E6200
    }
    if (uint32_t(R8(c.edi + 0x4u)) != 0xFu) goto loc_0006ED62;  // 0006ED2F jnz 0x0006ED62
    if (R32(c.edi + 0x4Cu) <= c.esi) goto loc_0006ED4D;  // 0006ED34 jbe 0x0006ED4D
loc_0006ED36:
    c.eax = R32(c.edi + 0x50u);  // 0006ED36 mov eax, [edi+0x50]
    c.ecx = R32(c.eax + c.esi * 4);  // 0006ED39 mov ecx, [eax+esi*4]
    Push(c, c.ecx);  // 0006ED3C push ecx
    CallAt(c, 0x00063630, 0x0006ED42);  // 0006ED3D call 0x00063630
    c.eax = R32(c.edi + 0x4Cu);  // 0006ED42 mov eax, [edi+0x4C]
    c.esp = c.esp + 0x4u;  // 0006ED45 add esp, 0x04
    c.esi = c.esi + 1u;  // 0006ED48 inc esi
    if (c.esi < c.eax) goto loc_0006ED36;  // 0006ED4B jb 0x0006ED36
loc_0006ED4D:
    c.edx = R32(c.edi + 0x50u);  // 0006ED4D mov edx, [edi+0x50]
    Push(c, c.edx);  // 0006ED50 push edx
    CallAt(c, 0x000939B0, 0x0006ED56);  // 0006ED51 call 0x000939B0
    Push(c, c.edi);  // 0006ED56 push edi
    CallAt(c, 0x000939B0, 0x0006ED5C);  // 0006ED57 call 0x000939B0
    c.esp = c.esp + 0x8u;  // 0006ED5C add esp, 0x08
    c.edi = Pop(c);  // 0006ED5F pop edi
    c.esi = Pop(c);  // 0006ED60 pop esi
    return Ret(c);  // 0006ED61 ret
loc_0006ED62:
    c.eax = R32(c.edi + 0x4Cu);  // 0006ED62 mov eax, [edi+0x4C]
    ua = c.eax; ub = c.esi;
    Push(c, c.ebx);  // 0006ED67 push ebx
    if (ua == ub) goto loc_0006EDB2;  // 0006ED68 jz 0x0006EDB2
    Push(c, c.ebp);  // 0006ED6A push ebp
    c.ebp = 0u;  // 0006ED6B xor ebp, ebp
    if (c.eax <= c.esi) goto loc_0006EDA5;  // 0006ED6F jbe 0x0006EDA5
    c.ebx = 0u;  // 0006ED71 xor ebx, ebx
loc_0006ED73:
    c.esi = R32(c.edi + 0x50u);  // 0006ED73 mov esi, [edi+0x50]
    c.eax = R32(c.esi + c.ebx * 1 + 0x3Cu);  // 0006ED76 mov eax, [esi+ebx*1+0x3C]
    c.esi = c.esi + c.ebx;  // 0006ED7A add esi, ebx
    Push(c, c.eax);  // 0006ED7C push eax
    CallAt(c, 0x0007B130, 0x0006ED82);  // 0006ED7D call 0x0007B130
    W32(c.esi + 0x3Cu, 0x0u);  // 0006ED82 mov dword ptr [esi+0x3C], 0x00
    c.ecx = R32(0x9025F0u);  // 0006ED89 mov ecx, [0x009025F0]
    c.edx = R32(c.ecx);  // 0006ED8F mov edx, [ecx]
    c.esp = c.esp + 0x4u;  // 0006ED91 add esp, 0x04
    Push(c, c.esi);  // 0006ED94 push esi
    CallAt(c, R32(c.edx + 0x10u), 0x0006ED98);  // 0006ED95 call [edx+0x10]
    c.eax = R32(c.edi + 0x4Cu);  // 0006ED98 mov eax, [edi+0x4C]
    c.ebp = c.ebp + 1u;  // 0006ED9B inc ebp
    c.ebx = c.ebx + 0x74u;  // 0006ED9C add ebx, 0x74
    if (c.ebp < c.eax) goto loc_0006ED73;  // 0006EDA1 jb 0x0006ED73
    c.esi = 0u;  // 0006EDA3 xor esi, esi
loc_0006EDA5:
    c.eax = R32(c.edi + 0x50u);  // 0006EDA5 mov eax, [edi+0x50]
    Push(c, c.eax);  // 0006EDA8 push eax
    CallAt(c, 0x000939B0, 0x0006EDAE);  // 0006EDA9 call 0x000939B0
    c.esp = c.esp + 0x4u;  // 0006EDAE add esp, 0x04
    c.ebp = Pop(c);  // 0006EDB1 pop ebp
loc_0006EDB2:
    c.eax = R32(c.edi + 0x3Cu);  // 0006EDB2 mov eax, [edi+0x3C]
    if (c.eax != c.esi) {  // 0006EDB7 jz 0x0006EDC5
        Push(c, c.eax);  // 0006EDB9 push eax
        CallAt(c, 0x0007B130, 0x0006EDBF);  // 0006EDBA call 0x0007B130
        c.esp = c.esp + 0x4u;  // 0006EDBF add esp, 0x04
        W32(c.edi + 0x3Cu, c.esi);  // 0006EDC2 mov [edi+0x3C], esi
    }
    c.ebx = R32(c.edi + 0x4u);  // 0006EDC5 mov ebx, [edi+0x04]
    c.ebx = c.ebx >> 10u;  // 0006EDC8 shr ebx, 0x0A
    SetLow8(c.ebx, ~(c.ebx & 0xFF));  // 0006EDCB not bl
    SetLow8(c.ebx, (c.ebx & 0xFF) & 0x1u);  // 0006EDCD and bl, 0x01
    if ((c.ebx & 0xFF) != 0) {  // 0006EDD0 jz 0x0006EDD9
        c.ecx = c.edi;  // 0006EDD2 mov ecx, edi
        CallAt(c, 0x0006ABE0, 0x0006EDD9);  // 0006EDD4 call 0x0006ABE0
    }
    if ((uint32_t(R8(c.edi + 0xCu)) & 0x2u) != 0) {  // 0006EDDD jz 0x0006EDEB
        c.ecx = R32(c.edi + 0x30u);  // 0006EDDF mov ecx, [edi+0x30]
        Push(c, c.ecx);  // 0006EDE2 push ecx
        CallAt(c, 0x003E7EF0, 0x0006EDE8);  // 0006EDE3 call 0x003E7EF0
        W32(c.edi + 0x30u, c.esi);  // 0006EDE8 mov [edi+0x30], esi
    }
    if ((uint32_t(R8(c.edi + 0x28u)) & 0x1u) != 0) goto loc_0006EDFC;  // 0006EDEF jnz 0x0006EDFC
    if ((c.ebx & 0xFF) == 0) goto loc_0006EDFC;  // 0006EDF3 jz 0x0006EDFC
    c.ecx = c.edi;  // 0006EDF5 mov ecx, edi
    CallAt(c, 0x0006AB70, 0x0006EDFC);  // 0006EDF7 call 0x0006AB70
loc_0006EDFC:
    c.ecx = c.edi;  // 0006EDFC mov ecx, edi
    CallAt(c, 0x0006A520, 0x0006EE03);  // 0006EDFE call 0x0006A520
    c.eax = R32(c.edi + 0x38u);  // 0006EE03 mov eax, [edi+0x38]
    ua = c.eax; ub = c.esi;
    c.ebx = Pop(c);  // 0006EE08 pop ebx
    if (ua != ub) {  // 0006EE09 jz 0x0006EE26
        c.ecx = R32(0x9025F0u);  // 0006EE0B mov ecx, [0x009025F0]
        c.edx = R32(c.ecx);  // 0006EE11 mov edx, [ecx]
        Push(c, c.eax);  // 0006EE13 push eax
        CallAt(c, R32(c.edx + 0x10u), 0x0006EE17);  // 0006EE14 call [edx+0x10]
        c.eax = R32(c.edi + 0x38u);  // 0006EE17 mov eax, [edi+0x38]
        Push(c, c.eax);  // 0006EE1A push eax
        CallAt(c, 0x0006ECE0, 0x0006EE20);  // 0006EE1B call 0x0006ECE0
        c.esp = c.esp + 0x4u;  // 0006EE20 add esp, 0x04
        W32(c.edi + 0x38u, c.esi);  // 0006EE23 mov [edi+0x38], esi
    }
    Push(c, c.edi);  // 0006EE26 push edi
    CallAt(c, 0x000939B0, 0x0006EE2C);  // 0006EE27 call 0x000939B0
    c.esp = c.esp + 0x4u;  // 0006EE2C add esp, 0x04
loc_0006EE2F:
    c.edi = Pop(c);  // 0006EE2F pop edi
    c.esi = Pop(c);  // 0006EE30 pop esi
    return Ret(c);  // 0006EE31 ret
}

// nglGetPaletteA (0006EE40): a word of the table 0x8A2F48 by a byte index
void nglGetPaletteA(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0006EE40 mov eax, [esp+0x04]
    c.eax = c.eax & 0xFFu;  // 0006EE44 and eax, 0xFF
    c.eax = R32(c.eax * 4 + 0x8A2F48u);  // 0006EE49 mov eax, [eax*4+0x8A2F48]
    return Ret(c);  // 0006EE50 ret
}

// nglGetPaletteB (0006EE60): a word of the table 0x8A2F88 by a byte index
void nglGetPaletteB(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0006EE60 mov eax, [esp+0x04]
    c.eax = c.eax & 0xFFu;  // 0006EE64 and eax, 0xFF
    c.eax = R32(c.eax * 4 + 0x8A2F88u);  // 0006EE69 mov eax, [eax*4+0x8A2F88]
    return Ret(c);  // 0006EE70 ret
}

// nglFreeNormalCubeMap (0006EE80): frees the normal cube map texture
void nglFreeNormalCubeMap(X86Context& c) {
    c.eax = R32(0x902CC8u);  // 0006EE80 mov eax, [0x00902CC8]
    Push(c, c.eax);  // 0006EE85 push eax
    CallAt(c, 0x0006ECE0, 0x0006EE8B);  // 0006EE86 call 0x0006ECE0
    c.eax = 0u;  // 0006EE8B xor eax, eax
    c.esp = c.esp + 0x4u;  // 0006EE8D add esp, 0x04
    W32(0x902CC8u, c.eax);  // 0006EE90 mov [0x00902CC8], eax
    W32(0x902CCCu, c.eax);  // 0006EE95 mov [0x00902CCC], eax
    return Ret(c);  // 0006EE9A ret
}

// nglCreateTexture (0006EEA0): creates a texture
void nglCreateTexture(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0xA4u;  // 0006EEA0 sub esp, 0xA4
    Push(c, c.ebp);  // 0006EEA6 push ebp
    c.ebp = R32(c.esp + 0xB8u);  // 0006EEA7 mov ebp, [esp+0xB8]
    Push(c, c.esi);  // 0006EEAE push esi
    Push(c, 0x0u);  // 0006EEAF push 0x00
    Push(c, 0x4u);  // 0006EEB1 push 0x04
    Push(c, 0x74u);  // 0006EEB3 push 0x74
    c.ebp = c.ebp + 1u;  // 0006EEB5 inc ebp
    CallAt(c, 0x00093950, 0x0006EEBB);  // 0006EEB6 call 0x00093950
    c.esi = c.eax;  // 0006EEBB mov esi, eax
    c.esp = c.esp + 0xCu;  // 0006EEBD add esp, 0x0C
    c.eax = 0u;  // 0006EEC0 xor eax, eax
    if (c.esi == 0) goto loc_0006F06C;  // 0006EEC4 jz 0x0006F06C
    Push(c, c.ebx);  // 0006EECA push ebx
    Push(c, c.edi);  // 0006EECB push edi
    c.ecx = 0x1Du;  // 0006EECC mov ecx, 0x1D
    c.edi = c.esi;  // 0006EED1 mov edi, esi
    x86_rep_stos(c, kernel::g_base, 4);  // 0006EED3 rep stosd
    c.eax = R32(0x902E3Cu);  // 0006EED5 mov eax, [0x00902E3C]
    c.ecx = c.eax;  // 0006EEDA mov ecx, eax
    c.eax = c.eax + 1u;  // 0006EEDC inc eax
    Push(c, c.ecx);  // 0006EEDD push ecx
    W32(0x902E3Cu, c.eax);  // 0006EEDE mov [0x00902E3C], eax
    c.eax = c.esp + 0x38u;  // 0006EEE3 lea eax, [esp+0x38]
    Push(c, 0x7BEA90u);  // 0006EEE7 push 0x7BEA90
    Push(c, c.eax);  // 0006EEEC push eax
    CallAt(c, 0x001EE901, 0x0006EEF2);  // 0006EEED call 0x001EE901
    c.esp = c.esp + 0xCu;  // 0006EEF2 add esp, 0x0C
    c.ecx = c.esp + 0x34u;  // 0006EEF5 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 0006EEF9 push ecx
    c.ecx = c.esp + 0x18u;  // 0006EEFA lea ecx, [esp+0x18]
    W32(c.esi, 0x1u);  // 0006EEFE mov dword ptr [esi], 0x01
    CallAt(c, 0x00011060, 0x0006EF09);  // 0006EF04 call 0x00011060
    c.edx = R32(c.eax);  // 0006EF09 mov edx, [eax]
    c.ebx = R32(c.esp + 0xB8u);  // 0006EF0B mov ebx, [esp+0xB8]
    W32(c.esi + 0x54u, c.edx);  // 0006EF12 mov [esi+0x54], edx
    c.ecx = R32(c.eax + 0x4u);  // 0006EF15 mov ecx, [eax+0x04]
    W32(c.esi + 0x58u, c.ecx);  // 0006EF18 mov [esi+0x58], ecx
    c.edx = R32(c.eax + 0x8u);  // 0006EF1B mov edx, [eax+0x08]
    W32(c.esi + 0x5Cu, c.edx);  // 0006EF1E mov [esi+0x5C], edx
    c.ecx = R32(c.eax + 0xCu);  // 0006EF21 mov ecx, [eax+0x0C]
    W32(c.esi + 0x60u, c.ecx);  // 0006EF24 mov [esi+0x60], ecx
    c.edx = R32(c.eax + 0x10u);  // 0006EF27 mov edx, [eax+0x10]
    c.edi = R32(c.esp + 0xBCu);  // 0006EF2A mov edi, [esp+0xBC]
    W32(c.esi + 0x64u, c.edx);  // 0006EF31 mov [esi+0x64], edx
    c.ecx = R32(c.eax + 0x14u);  // 0006EF34 mov ecx, [eax+0x14]
    W32(c.esi + 0x68u, c.ecx);  // 0006EF37 mov [esi+0x68], ecx
    c.edx = R32(c.eax + 0x18u);  // 0006EF3A mov edx, [eax+0x18]
    c.ecx = R32(c.esp + 0xC0u);  // 0006EF3D mov ecx, [esp+0xC0]
    W32(c.esi + 0x6Cu, c.edx);  // 0006EF44 mov [esi+0x6C], edx
    c.eax = R32(c.eax + 0x1Cu);  // 0006EF47 mov eax, [eax+0x1C]
    W32(c.esi + 0x70u, c.eax);  // 0006EF4A mov [esi+0x70], eax
    c.eax = c.ebx;  // 0006EF4D mov eax, ebx
    c.eax = c.eax >> 12u;  // 0006EF4F shr eax, 0x0C
    SetLow8(c.eax, (c.eax & 0xFF) & 0x1u);  // 0006EF52 and al, 0x01
    W8(c.esp + 0x13u, uint8_t((c.eax & 0xFF)));  // 0006EF54 mov byte ptr [esp+0x13], al
    c.eax = c.ebx;  // 0006EF58 mov eax, ebx
    c.eax = c.eax >> 14u;  // 0006EF5A shr eax, 0x0E
    SetLow8(c.eax, (c.eax & 0xFF) & 0x1u);  // 0006EF5D and al, 0x01
    ua = ((c.ebx >> 8) & 0xFF); ub = 0x1u;
    W32(c.esi + 0x10u, c.edi);  // 0006EF62 mov [esi+0x10], edi
    W32(c.esi + 0x14u, c.ecx);  // 0006EF65 mov [esi+0x14], ecx
    W32(c.esi + 0x4u, c.ebx);  // 0006EF68 mov [esi+0x04], ebx
    W32(c.esi + 0x18u, c.ebp);  // 0006EF6B mov [esi+0x18], ebp
    W8(c.esp + 0x12u, uint8_t((c.eax & 0xFF)));  // 0006EF6E mov byte ptr [esp+0x12], al
    if ((ua & ub) != 0) {  // 0006EF72 jz 0x0006EF8F
        c.edx = c.ebx;  // 0006EF74 mov edx, ebx
        c.edx = c.edx | 0x100u;  // 0006EF76 or edx, 0x100
        c.eax = c.ebx;  // 0006EF7C mov eax, ebx
        c.eax = c.eax & 0xFFu;  // 0006EF7E and eax, 0xFF
        W32(c.esi + 0x4u, c.edx);  // 0006EF83 mov [esi+0x04], edx
        c.ecx = R32(c.eax * 4 + 0x8A2F88u);  // 0006EF86 mov ecx, [eax*4+0x8A2F88]
        goto loc_0006EFAD;  // 0006EF8D jmp 0x0006EFAD
    }
    if ((((c.ebx >> 8) & 0xFF) & 0x2u) == 0) goto loc_0006EFB0;  // 0006EF92 jz 0x0006EFB0
    c.edx = c.ebx;  // 0006EF94 mov edx, ebx
    c.edx = c.edx | 0x200u;  // 0006EF96 or edx, 0x200
    c.eax = c.ebx;  // 0006EF9C mov eax, ebx
    c.eax = c.eax & 0xFFu;  // 0006EF9E and eax, 0xFF
    W32(c.esi + 0x4u, c.edx);  // 0006EFA3 mov [esi+0x04], edx
    c.ecx = R32(c.eax * 4 + 0x8A2F48u);  // 0006EFA6 mov ecx, [eax*4+0x8A2F48]
loc_0006EFAD:
    W32(c.esi + 0x8u, c.ecx);  // 0006EFAD mov [esi+0x08], ecx
loc_0006EFB0:
    c.ecx = c.esi;  // 0006EFB0 mov ecx, esi
    CallAt(c, 0x0006A410, 0x0006EFB7);  // 0006EFB2 call 0x0006A410
    c.ebp = c.ebx;  // 0006EFB7 mov ebp, ebx
    c.ebp = c.ebp & 0x400u;  // 0006EFB9 and ebp, 0x400
    if (c.ebp == 0) {  // 0006EFBF jnz 0x0006EFE2
        c.eax = R32(c.esp + 0xC8u);  // 0006EFC1 mov eax, [esp+0xC8]
        if (c.eax == 0) {  // 0006EFCA jnz 0x0006EFD3
            c.ecx = c.esi;  // 0006EFCC mov ecx, esi
            CallAt(c, 0x0006A5C0, 0x0006EFD3);  // 0006EFCE call 0x0006A5C0
        }
        Push(c, c.eax);  // 0006EFD3 push eax
        c.ecx = c.esi;  // 0006EFD4 mov ecx, esi
        CallAt(c, 0x0006A560, 0x0006EFDB);  // 0006EFD6 call 0x0006A560
        c.ecx = c.esi;  // 0006EFDB mov ecx, esi
        CallAt(c, 0x0006A340, 0x0006EFE2);  // 0006EFDD call 0x0006A340
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x13u)));  // 0006EFE2 mov al, byte ptr [esp+0x13]
    if ((c.eax & 0xFF) == 0) goto loc_0006F023;  // 0006EFE8 jz 0x0006F023
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x12u)));  // 0006EFEA mov al, byte ptr [esp+0x12]
    if ((c.eax & 0xFF) == 0) goto loc_0006F023;  // 0006EFF0 jz 0x0006F023
    ua = c.ebp;
    Push(c, 0x0u);  // 0006EFF4 push 0x00
    Push(c, 0x0u);  // 0006EFF6 push 0x00
    if (ua != 0) {  // 0006EFF8 jz 0x0006F00A
        c.edx = R32(c.esp + 0xC8u);  // 0006EFFA mov edx, [esp+0xC8]
        Push(c, c.edx);  // 0006F001 push edx
        Push(c, c.edi);  // 0006F002 push edi
        Push(c, 0x260Du);  // 0006F003 push 0x260D
        goto loc_0006F018;  // 0006F008 jmp 0x0006F018
    }
    c.eax = R32(c.esp + 0xC8u);  // 0006F00A mov eax, [esp+0xC8]
    Push(c, c.eax);  // 0006F011 push eax
    Push(c, c.edi);  // 0006F012 push edi
    Push(c, 0x220Du);  // 0006F013 push 0x220D
loc_0006F018:
    CallAt(c, 0x0006EEA0, 0x0006F01D);  // 0006F018 call 0x0006EEA0
    c.esp = c.esp + 0x14u;  // 0006F01D add esp, 0x14
    W32(c.esi + 0x38u, c.eax);  // 0006F020 mov [esi+0x38], eax
loc_0006F023:
    if ((c.ebx & 0xFF) != 0x7u) goto loc_0006F061;  // 0006F026 jnz 0x0006F061
    Push(c, 0x0u);  // 0006F028 push 0x00
    Push(c, 0x100u);  // 0006F02A push 0x100
    Push(c, 0x0u);  // 0006F02F push 0x00
    CallAt(c, 0x0007AF70, 0x0006F036);  // 0006F031 call 0x0007AF70
    c.esp = c.esp + 0xCu;  // 0006F036 add esp, 0x0C
    c.ecx = c.eax;  // 0006F039 mov ecx, eax
    W32(c.esi + 0x3Cu, c.eax);  // 0006F03B mov [esi+0x3C], eax
    CallAt(c, 0x0007B180, 0x0006F043);  // 0006F03E call 0x0007B180
    c.edi = 0u;  // 0006F043 xor edi, edi
loc_0006F045:
    c.ecx = R32(c.esi + 0x3Cu);  // 0006F045 mov ecx, [esi+0x3C]
    Push(c, 0xFFFFFFFFu);  // 0006F048 push 0xFFFFFFFF
    Push(c, c.edi);  // 0006F04A push edi
    CallAt(c, 0x0007B1B0, 0x0006F050);  // 0006F04B call 0x0007B1B0
    c.edi = c.edi + 1u;  // 0006F050 inc edi
    if (c.edi < 0x100u) goto loc_0006F045;  // 0006F057 jb 0x0006F045
    c.ecx = R32(c.esi + 0x3Cu);  // 0006F059 mov ecx, [esi+0x3C]
    CallAt(c, 0x0007B1A0, 0x0006F061);  // 0006F05C call 0x0007B1A0
loc_0006F061:
    c.edi = Pop(c);  // 0006F061 pop edi
    W32(c.esi + 0x2Cu, 0xFFFFFFFFu);  // 0006F062 mov dword ptr [esi+0x2C], 0xFFFFFFFF
    c.eax = c.esi;  // 0006F069 mov eax, esi
    c.ebx = Pop(c);  // 0006F06B pop ebx
loc_0006F06C:
    c.esi = Pop(c);  // 0006F06C pop esi
    c.ebp = Pop(c);  // 0006F06D pop ebp
    c.esp = c.esp + 0xA4u;  // 0006F06E add esp, 0xA4
    return Ret(c);  // 0006F074 ret
}

// nglCreateNormalCubeMap (0006F080): creates the normal cube map texture
void nglCreateNormalCubeMap(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 0006F080 push ebp
    c.ebp = c.esp;  // 0006F081 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0006F083 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x124u;  // 0006F086 sub esp, 0x124
    c.eax = R32(0x902CCCu);  // 0006F08C mov eax, [0x00902CCC]
    Push(c, c.ebx);  // 0006F091 push ebx
    Push(c, c.esi);  // 0006F092 push esi
    Push(c, c.edi);  // 0006F093 push edi
    c.edi = R32(c.ebp + 0x8u);  // 0006F094 mov edi, [ebp+0x08]
    if (c.eax == c.edi) goto loc_0006F52F;  // 0006F099 jz 0x0006F52F
    c.eax = R32(0x902CC8u);  // 0006F09F mov eax, [0x00902CC8]
    c.ebx = 0u;  // 0006F0A4 xor ebx, ebx
    if (c.eax != c.ebx) {  // 0006F0A8 jz 0x0006F0BF
        Push(c, c.eax);  // 0006F0AA push eax
        CallAt(c, 0x0006ECE0, 0x0006F0B0);  // 0006F0AB call 0x0006ECE0
        c.esp = c.esp + 0x4u;  // 0006F0B0 add esp, 0x04
        W32(0x902CC8u, c.ebx);  // 0006F0B3 mov [0x00902CC8], ebx
        W32(0x902CCCu, c.ebx);  // 0006F0B9 mov [0x00902CCC], ebx
    }
    Push(c, c.ebx);  // 0006F0BF push ebx
    Push(c, c.ebx);  // 0006F0C0 push ebx
    Push(c, c.edi);  // 0006F0C1 push edi
    Push(c, c.edi);  // 0006F0C2 push edi
    Push(c, 0x10000101u);  // 0006F0C3 push 0x10000101
    CallAt(c, 0x0006EEA0, 0x0006F0CD);  // 0006F0C8 call 0x0006EEA0
    c.esp = c.esp + 0x14u;  // 0006F0CD add esp, 0x14
    c.esi = c.eax;  // 0006F0D0 mov esi, eax
    Push(c, 0x7BEAA8u);  // 0006F0D2 push 0x7BEAA8
    c.ecx = c.esp + 0x114u;  // 0006F0D7 lea ecx, [esp+0x114]
    W32(c.esp + 0x30u, c.esi);  // 0006F0DE mov [esp+0x30], esi
    CallAt(c, 0x00011060, 0x0006F0E7);  // 0006F0E2 call 0x00011060
    c.ecx = R32(c.eax);  // 0006F0E7 mov ecx, [eax]
    W32(c.esi + 0x54u, c.ecx);  // 0006F0E9 mov [esi+0x54], ecx
    c.edx = R32(c.eax + 0x4u);  // 0006F0EC mov edx, [eax+0x04]
    W32(c.esi + 0x58u, c.edx);  // 0006F0EF mov [esi+0x58], edx
    c.ecx = R32(c.eax + 0x8u);  // 0006F0F2 mov ecx, [eax+0x08]
    W32(c.esi + 0x5Cu, c.ecx);  // 0006F0F5 mov [esi+0x5C], ecx
    c.edx = R32(c.eax + 0xCu);  // 0006F0F8 mov edx, [eax+0x0C]
    W32(c.esi + 0x60u, c.edx);  // 0006F0FB mov [esi+0x60], edx
    c.ecx = R32(c.eax + 0x10u);  // 0006F0FE mov ecx, [eax+0x10]
    W32(c.esi + 0x64u, c.ecx);  // 0006F101 mov [esi+0x64], ecx
    c.edx = R32(c.eax + 0x14u);  // 0006F104 mov edx, [eax+0x14]
    W32(c.esi + 0x68u, c.edx);  // 0006F107 mov [esi+0x68], edx
    c.ecx = R32(c.eax + 0x18u);  // 0006F10A mov ecx, [eax+0x18]
    W32(c.esi + 0x6Cu, c.ecx);  // 0006F10D mov [esi+0x6C], ecx
    c.edx = R32(c.eax + 0x1Cu);  // 0006F110 mov edx, [eax+0x1C]
    c.eax = c.edi;  // 0006F113 mov eax, edi
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(c.edi));  // 0006F115 imul eax, edi
    Push(c, c.ebx);  // 0006F118 push ebx
    c.eax = c.eax << 2u;  // 0006F119 shl eax, 0x02
    Push(c, 0x4u);  // 0006F11C push 0x04
    Push(c, c.eax);  // 0006F11E push eax
    W32(c.esi + 0x70u, c.edx);  // 0006F11F mov [esi+0x70], edx
    CallAt(c, 0x00093950, 0x0006F127);  // 0006F122 call 0x00093950
    c.esp = c.esp + 0xCu;  // 0006F127 add esp, 0x0C
    W32(c.esp + 0x24u, c.eax);  // 0006F12A mov [esp+0x24], eax
    W32(c.esp + 0x1Cu, c.ebx);  // 0006F12E mov [esp+0x1C], ebx
loc_0006F132:
    c.ecx = R32(c.esp + 0x24u);  // 0006F132 mov ecx, [esp+0x24]
    c.eax = 0u;  // 0006F136 xor eax, eax
    ua = c.edi;
    W32(c.esp + 0x28u, c.ecx);  // 0006F13A mov [esp+0x28], ecx
    W32(c.esp + 0x20u, c.eax);  // 0006F13E mov [esp+0x20], eax
    if (int32_t(ua) == 0) goto loc_0006F4C0;  // 0006F142 jbe 0x0006F4C0
    c.edx = c.edi - 0x1u;  // 0006F148 lea edx, [edi-0x01]
    ua = c.edx;
    W32(c.esp + 0x14u, c.edx);  // 0006F14D mov [esp+0x14], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x14u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0006F151 fild [esp+0x14]
    if (int32_t(ua) < 0) {  // 0006F155 jnl 0x0006F15D
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST_a3r11(c, 0); ST_a3r11(c, 0) = x87_prec(c, (d + s)); }  // 0006F157 fadd [0x0083EB2C]
    }
    LoadSS(c, 0, R32(0x83EB20u));  // 0006F15D movss xmm0, dword ptr [0x0083EB20]
    LoadSS(c, 2, R32(0x7BEAA4u));  // 0006F165 movss xmm2, dword ptr [0x007BEAA4]
    { X86Xmm a = c.xmm[2], b = c.xmm[2]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[0]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[0]; }  // 0006F16D shufps xmm2, xmm2, 0x00
    c.xmm[1].u[0] = c.xmm[0].u[0];  // 0006F171 movss xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[1]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 0006F175 shufps xmm1, xmm1, 0x00
    { uint32_t ea = (uint32_t)(c.esp + 0x110u); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 0006F179 movaps [esp+0x110], xmm2
    c.xmm[2] = c.xmm[1];  // 0006F181 movaps xmm2, xmm1
    { X86Xmm a = c.xmm[2], b = c.xmm[1]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[0]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[0]; }  // 0006F184 shufps xmm2, xmm1, 0x00
    { uint32_t ea = (uint32_t)(c.esp + 0xF0u); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 0006F188 movaps [esp+0xF0], xmm2
    goto loc_0006F1A0;  // 0006F190 jmp 0x0006F1A0
loc_0006F192:
    LoadSS(c, 0, R32(0x83EB20u));  // 0006F192 movss xmm0, dword ptr [0x0083EB20]
    c.ebx = c.ebx;  // 0006F19A lea ebx, [ebx]
loc_0006F1A0:
    ua = c.eax;
    W32(c.esp + 0x14u, c.eax);  // 0006F1A2 mov [esp+0x14], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x14u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0006F1A6 fild [esp+0x14]
    if (int32_t(ua) < 0) {  // 0006F1AA jnl 0x0006F1B2
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST_a3r11(c, 0); ST_a3r11(c, 0) = x87_prec(c, (d + s)); }  // 0006F1AC fadd [0x0083EB2C]
    }
    { double s = ST_a3r11(c, 1); double d = ST_a3r11(c, 0); ST_a3r11(c, 0) = x87_prec(c, (d / s)); }  // 0006F1B2 fdiv st0, st1
    c.esi = 0u;  // 0006F1B4 xor esi, esi
    { double s = ST_a3r11(c, 0); double d = ST_a3r11(c, 0); ST_a3r11(c, 0) = x87_prec(c, (d + s)); }  // 0006F1B6 fadd st0, st0
    { uint32_t ea = (uint32_t)(0x83EB20u); double s = (double)kernel::G<float>(ea); double d = ST_a3r11(c, 0); ST_a3r11(c, 0) = x87_prec(c, (d - s)); }  // 0006F1B8 fsub [0x0083EB20]
    FstpF_a3r11(c, c.esp + 0x14u);  // 0006F1BE fstp [esp+0x14]
    goto loc_0006F1D0;  // 0006F1C2 jmp 0x0006F1D0
loc_0006F1C4:
    LoadSS(c, 0, R32(0x83EB20u));  // 0006F1C4 movss xmm0, dword ptr [0x0083EB20]
    c.esp = c.esp;  // 0006F1CC lea esp, [esp]
loc_0006F1D0:
    ua = c.esi;
    W32(c.esp + 0x18u, c.esi);  // 0006F1D2 mov [esp+0x18], esi
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0006F1D6 fild [esp+0x18]
    if (int32_t(ua) < 0) {  // 0006F1DA jnl 0x0006F1E2
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST_a3r11(c, 0); ST_a3r11(c, 0) = x87_prec(c, (d + s)); }  // 0006F1DC fadd [0x0083EB2C]
    }
    ua = c.ebx; ub = 0x5u;
    { double s = ST_a3r11(c, 1); double d = ST_a3r11(c, 0); ST_a3r11(c, 0) = x87_prec(c, (d / s)); }  // 0006F1E5 fdiv st0, st1
    { double s = ST_a3r11(c, 0); double d = ST_a3r11(c, 0); ST_a3r11(c, 0) = x87_prec(c, (d + s)); }  // 0006F1E7 fadd st0, st0
    { uint32_t ea = (uint32_t)(0x83EB20u); double s = (double)kernel::G<float>(ea); double d = ST_a3r11(c, 0); ST_a3r11(c, 0) = x87_prec(c, (d - s)); }  // 0006F1E9 fsub [0x0083EB20]
    FstpF_a3r11(c, c.esp + 0x18u);  // 0006F1EF fstp [esp+0x18]
    if (ua > ub) goto loc_0006F36B;  // 0006F1F3 jnbe 0x0006F36B
    switch (R32(c.ebx * 4 + 0x6F538u)) {  // 0006F1F9 jmp [ebx*4+0x6F538]
    case 0x6F200u: goto loc_0006F200;
    case 0x6F234u: goto loc_0006F234;
    case 0x6F26Du: goto loc_0006F26D;
    case 0x6F2AAu: goto loc_0006F2AA;
    case 0x6F2E3u: goto loc_0006F2E3;
    case 0x6F320u: goto loc_0006F320;
    default: return Jump(c, R32(c.ebx * 4 + 0x6F538u));
    }
loc_0006F200:
    c.xmm[1] = X86Xmm{};  // 0006F200 xorps xmm1, xmm1
    c.xmm[2] = c.xmm[1];  // 0006F203 movaps xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x18u);  // 0006F206 subss xmm2, [esp+0x18]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x14u);  // 0006F20C subss xmm1, [esp+0x14]
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 0006F212 movss [esp+0x6C], xmm0
    W32(c.esp + 0x68u, c.xmm[2].u[0]);  // 0006F218 movss [esp+0x68], xmm2
    W32(c.esp + 0x64u, c.xmm[1].u[0]);  // 0006F21E movss [esp+0x64], xmm1
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 0006F224 movss [esp+0x60], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x60u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0006F22A movaps xmm0, [esp+0x60]
    goto loc_0006F366;  // 0006F22F jmp 0x0006F366
loc_0006F234:
    LoadSS(c, 1, R32(c.esp + 0x18u));  // 0006F234 movss xmm1, dword ptr [esp+0x18]
    LoadSS(c, 0, R32(0x83EB34u));  // 0006F23A movss xmm0, dword ptr [0x0083EB34]
    W32(c.esp + 0x48u, c.xmm[1].u[0]);  // 0006F242 movss [esp+0x48], xmm1
    c.xmm[1] = X86Xmm{};  // 0006F248 xorps xmm1, xmm1
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x14u);  // 0006F24B subss xmm1, [esp+0x14]
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0006F251 movss [esp+0x4C], xmm0
    W32(c.esp + 0x44u, c.xmm[1].u[0]);  // 0006F257 movss [esp+0x44], xmm1
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0006F25D movss [esp+0x40], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0006F263 movaps xmm0, [esp+0x40]
    goto loc_0006F366;  // 0006F268 jmp 0x0006F366
loc_0006F26D:
    LoadSS(c, 1, R32(c.esp + 0x18u));  // 0006F26D movss xmm1, dword ptr [esp+0x18]
    LoadSS(c, 2, R32(c.esp + 0x14u));  // 0006F273 movss xmm2, dword ptr [esp+0x14]
    W32(c.esp + 0x9Cu, c.xmm[1].u[0]);  // 0006F279 movss [esp+0x9C], xmm1
    W32(c.esp + 0x98u, c.xmm[2].u[0]);  // 0006F282 movss [esp+0x98], xmm2
    W32(c.esp + 0x94u, c.xmm[0].u[0]);  // 0006F28B movss [esp+0x94], xmm0
    W32(c.esp + 0x90u, c.xmm[1].u[0]);  // 0006F294 movss [esp+0x90], xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x90u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0006F29D movaps xmm0, [esp+0x90]
    goto loc_0006F366;  // 0006F2A5 jmp 0x0006F366
loc_0006F2AA:
    c.xmm[1] = X86Xmm{};  // 0006F2AA xorps xmm1, xmm1
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x14u);  // 0006F2AD subss xmm1, [esp+0x14]
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 0006F2B3 movss xmm0, dword ptr [esp+0x18]
    W32(c.esp + 0x78u, c.xmm[1].u[0]);  // 0006F2B9 movss [esp+0x78], xmm1
    LoadSS(c, 1, R32(0x83EB34u));  // 0006F2BF movss xmm1, dword ptr [0x0083EB34]
    W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 0006F2C7 movss [esp+0x7C], xmm0
    W32(c.esp + 0x74u, c.xmm[1].u[0]);  // 0006F2CD movss [esp+0x74], xmm1
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 0006F2D3 movss [esp+0x70], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x70u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0006F2D9 movaps xmm0, [esp+0x70]
    goto loc_0006F366;  // 0006F2DE jmp 0x0006F366
loc_0006F2E3:
    LoadSS(c, 1, R32(c.esp + 0x18u));  // 0006F2E3 movss xmm1, dword ptr [esp+0x18]
    W32(c.esp + 0x88u, c.xmm[0].u[0]);  // 0006F2E9 movss [esp+0x88], xmm0
    c.xmm[0] = X86Xmm{};  // 0006F2F2 xorps xmm0, xmm0
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x14u);  // 0006F2F5 subss xmm0, [esp+0x14]
    W32(c.esp + 0x8Cu, c.xmm[1].u[0]);  // 0006F2FB movss [esp+0x8C], xmm1
    W32(c.esp + 0x84u, c.xmm[0].u[0]);  // 0006F304 movss [esp+0x84], xmm0
    W32(c.esp + 0x80u, c.xmm[1].u[0]);  // 0006F30D movss [esp+0x80], xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x80u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0006F316 movaps xmm0, [esp+0x80]
    goto loc_0006F366;  // 0006F31E jmp 0x0006F366
loc_0006F320:
    c.xmm[1] = X86Xmm{};  // 0006F320 xorps xmm1, xmm1
    LoadSS(c, 2, R32(0x83EB34u));  // 0006F323 movss xmm2, dword ptr [0x0083EB34]
    c.xmm[0] = c.xmm[1];  // 0006F32B movaps xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x18u);  // 0006F32E subss xmm0, [esp+0x18]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x14u);  // 0006F334 subss xmm1, [esp+0x14]
    W32(c.esp + 0xACu, c.xmm[0].u[0]);  // 0006F33A movss [esp+0xAC], xmm0
    W32(c.esp + 0xA8u, c.xmm[2].u[0]);  // 0006F343 movss [esp+0xA8], xmm2
    W32(c.esp + 0xA4u, c.xmm[1].u[0]);  // 0006F34C movss [esp+0xA4], xmm1
    W32(c.esp + 0xA0u, c.xmm[0].u[0]);  // 0006F355 movss [esp+0xA0], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0xA0u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0006F35E movaps xmm0, [esp+0xA0]
loc_0006F366:
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0006F366 movaps [esp+0x30], xmm0
loc_0006F36B:
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 0006F36B movaps xmm2, [esp+0x30]
    c.xmm[0] = c.xmm[2];  // 0006F370 movaps xmm0, xmm2
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 0006F373 mulps xmm0, xmm2
    c.xmm[1] = c.xmm[0];  // 0006F376 movaps xmm1, xmm0
    c.xmm[3] = c.xmm[0];  // 0006F379 movaps xmm3, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 0006F37C shufps xmm1, xmm0, 0xAA
    { X86Xmm a = c.xmm[3], b = c.xmm[0]; c.xmm[3].u[0] = a.u[1]; c.xmm[3].u[1] = a.u[1]; c.xmm[3].u[2] = b.u[1]; c.xmm[3].u[3] = b.u[1]; }  // 0006F380 shufps xmm3, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];  // 0006F384 addss xmm0, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 0006F388 addss xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0xE0u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0006F38C movaps [esp+0xE0], xmm0
    LoadSS(c, 1, R32(c.esp + 0xE0u));  // 0006F394 movss xmm1, dword ptr [esp+0xE0]
    SetHigh8(c.eax, LahfOf_a3r11(c.xmm[1].f[0], F(0x83EAFCu)));  // 0006F3A4 lahf
    if (EvenParity_a3r11(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0006F3A8 jnp 0x0006F407
        { uint32_t ea = (uint32_t)(0x7BE810u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0006F3AA movaps xmm1, [0x007BE810]
        { uint32_t ea = (uint32_t)(0x7BE860u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 0006F3B1 movaps xmm3, [0x007BE860]
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[1].u[i], b = v.u[i]; c.xmm[1].u[i] = ~a & b; } }  // 0006F3B8 andnps xmm1, xmm0
        { uint32_t ea = (uint32_t)(c.esp + 0xD0u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 0006F3BB movaps [esp+0xD0], xmm1
        { float a = c.xmm[0].f[0], b = c.xmm[1].f[0]; (void)a; c.xmm[0].f[0] = 1.0f / std::sqrt(b); }  // 0006F3C3 rsqrtss xmm0, xmm1
        W32(c.esp + 0xD0u, c.xmm[0].u[0]);  // 0006F3C7 movss [esp+0xD0], xmm0
        { uint32_t ea = (uint32_t)(c.esp + 0xD0u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0006F3D0 movaps xmm0, [esp+0xD0]
        c.xmm[4] = c.xmm[0];  // 0006F3D8 movaps xmm4, xmm0
        c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[0].f[0];  // 0006F3DB mulss xmm4, xmm0
        c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];  // 0006F3DF mulss xmm4, xmm1
        { uint32_t ea = (uint32_t)(0x7BE850u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0006F3E3 movaps xmm1, [0x007BE850]
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[4].f[0];  // 0006F3EA subss xmm1, xmm4
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 0006F3EE mulss xmm1, xmm0
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];  // 0006F3F2 mulss xmm1, xmm3
        { uint32_t ea = (uint32_t)(c.esp + 0x100u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 0006F3F6 movaps [esp+0x100], xmm1
        c.eax = c.esp + 0x100u;  // 0006F3FE lea eax, [esp+0x100]
        goto loc_0006F40C;  // 0006F405 jmp 0x0006F40C
    }
    c.eax = 0x7BE890u;  // 0006F407 mov eax, 0x7BE890
loc_0006F40C:
    c.ecx = R32(c.eax);  // 0006F40C mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0006F40E mov edx, [eax+0x04]
    W32(c.esp + 0x50u, c.ecx);  // 0006F411 mov [esp+0x50], ecx
    c.ecx = R32(c.eax + 0x8u);  // 0006F415 mov ecx, [eax+0x08]
    W32(c.esp + 0x54u, c.edx);  // 0006F418 mov [esp+0x54], edx
    c.edx = R32(c.eax + 0xCu);  // 0006F41C mov edx, [eax+0x0C]
    W32(c.esp + 0x58u, c.ecx);  // 0006F41F mov [esp+0x58], ecx
    W32(c.esp + 0x5Cu, c.edx);  // 0006F423 mov [esp+0x5C], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0006F427 movaps xmm0, [esp+0x50]
    c.xmm[1] = c.xmm[0];  // 0006F42C movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 0006F42F shufps xmm1, xmm0, 0x00
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 0006F433 mulps xmm2, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0xF0u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0006F436 movaps xmm1, [esp+0xF0]
    c.xmm[0] = c.xmm[2];  // 0006F43E movaps xmm0, xmm2
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 0006F441 addps xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x110u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 0006F444 mulps xmm1, [esp+0x110]
    { uint32_t ea = (uint32_t)(c.esp + 0xB0u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 0006F44C movaps [esp+0xB0], xmm1
    x87_push(c, double(F(c.esp + 0xB0u)));  // 0006F454 fld [esp+0xB0]
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0006F45B movaps [esp+0x30], xmm0
    CallAt(c, 0x001F0BF4, 0x0006F465);  // 0006F460 call 0x001F0BF4
    x87_push(c, double(F(c.esp + 0xB4u)));  // 0006F465 fld [esp+0xB4]
    c.ebx = c.eax;  // 0006F46C mov ebx, eax
    c.ebx = c.ebx | 0xFFFFFF00u;  // 0006F46E or ebx, 0xFFFFFF00
    c.ebx = c.ebx << 8u;  // 0006F474 shl ebx, 0x08
    CallAt(c, 0x001F0BF4, 0x0006F47C);  // 0006F477 call 0x001F0BF4
    x87_push(c, double(F(c.esp + 0xB8u)));  // 0006F47C fld [esp+0xB8]
    c.ebx = c.ebx | c.eax;  // 0006F483 or ebx, eax
    c.ebx = c.ebx << 8u;  // 0006F485 shl ebx, 0x08
    CallAt(c, 0x001F0BF4, 0x0006F48D);  // 0006F488 call 0x001F0BF4
    c.ebx = c.ebx | c.eax;  // 0006F48D or ebx, eax
    c.eax = R32(c.esp + 0x28u);  // 0006F48F mov eax, [esp+0x28]
    W32(c.eax, c.ebx);  // 0006F493 mov [eax], ebx
    c.ebx = R32(c.esp + 0x1Cu);  // 0006F495 mov ebx, [esp+0x1C]
    c.eax = c.eax + 0x4u;  // 0006F499 add eax, 0x04
    c.esi = c.esi + 1u;  // 0006F49C inc esi
    ua = c.esi; ub = c.edi;
    W32(c.esp + 0x28u, c.eax);  // 0006F49F mov [esp+0x28], eax
    if (ua < ub) goto loc_0006F1C4;  // 0006F4A3 jb 0x0006F1C4
    c.eax = R32(c.esp + 0x20u);  // 0006F4A9 mov eax, [esp+0x20]
    c.eax = c.eax + 1u;  // 0006F4AD inc eax
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x20u, c.eax);  // 0006F4B0 mov [esp+0x20], eax
    if (ua < ub) goto loc_0006F192;  // 0006F4B4 jb 0x0006F192
    c.esi = R32(c.esp + 0x2Cu);  // 0006F4BA mov esi, [esp+0x2C]
    { ST_a3r11(c, 0) = ST_a3r11(c, 0); x87_pop(c); }  // 0006F4BE fstp st0
loc_0006F4C0:
    c.eax = R32(c.esi + 0x30u);  // 0006F4C0 mov eax, [esi+0x30]
    Push(c, 0x0u);  // 0006F4C3 push 0x00
    Push(c, c.ebx);  // 0006F4C5 push ebx
    Push(c, c.eax);  // 0006F4C6 push eax
    CallAt(c, 0x003EBD70, 0x0006F4CC);  // 0006F4C7 call 0x003EBD70
    Push(c, 0x0u);  // 0006F4CC push 0x00
    Push(c, 0x0u);  // 0006F4CE push 0x00
    c.ecx = c.esp + 0xD0u;  // 0006F4D0 lea ecx, [esp+0xD0]
    Push(c, c.ecx);  // 0006F4D7 push ecx
    Push(c, c.eax);  // 0006F4D8 push eax
    W32(c.esp + 0x30u, c.eax);  // 0006F4D9 mov [esp+0x30], eax
    CallAt(c, 0x003EBE50, 0x0006F4E2);  // 0006F4DD call 0x003EBE50
    c.edx = R32(c.esp + 0xCCu);  // 0006F4E2 mov edx, [esp+0xCC]
    c.eax = R32(c.esp + 0x24u);  // 0006F4E9 mov eax, [esp+0x24]
    Push(c, 0x4u);  // 0006F4ED push 0x04
    Push(c, 0x0u);  // 0006F4EF push 0x00
    Push(c, c.edi);  // 0006F4F1 push edi
    Push(c, c.edi);  // 0006F4F2 push edi
    Push(c, c.edx);  // 0006F4F3 push edx
    Push(c, 0x0u);  // 0006F4F4 push 0x00
    Push(c, 0x0u);  // 0006F4F6 push 0x00
    Push(c, c.eax);  // 0006F4F8 push eax
    CallAt(c, 0x003FA203, 0x0006F4FE);  // 0006F4F9 call 0x003FA203
    c.ecx = R32(c.esp + 0x20u);  // 0006F4FE mov ecx, [esp+0x20]
    Push(c, c.ecx);  // 0006F502 push ecx
    CallAt(c, 0x003E7EF0, 0x0006F508);  // 0006F503 call 0x003E7EF0
    c.ebx = c.ebx + 1u;  // 0006F508 inc ebx
    ua = c.ebx; ub = 0x6u;
    W32(c.esp + 0x1Cu, c.ebx);  // 0006F50C mov [esp+0x1C], ebx
    if (ua < ub) goto loc_0006F132;  // 0006F510 jb 0x0006F132
    c.edx = R32(c.esp + 0x24u);  // 0006F516 mov edx, [esp+0x24]
    Push(c, c.edx);  // 0006F51A push edx
    CallAt(c, 0x000939B0, 0x0006F520);  // 0006F51B call 0x000939B0
    c.esp = c.esp + 0x4u;  // 0006F520 add esp, 0x04
    W32(0x902CC8u, c.esi);  // 0006F523 mov [0x00902CC8], esi
    W32(0x902CCCu, c.edi);  // 0006F529 mov [0x00902CCC], edi
loc_0006F52F:
    c.edi = Pop(c);  // 0006F52F pop edi
    c.esi = Pop(c);  // 0006F530 pop esi
    c.ebx = Pop(c);  // 0006F531 pop ebx
    c.esp = c.ebp;  // 0006F532 mov esp, ebp
    c.ebp = Pop(c);  // 0006F534 pop ebp
    return Ret(c);  // 0006F535 ret
}
}  // namespace decomp

DECOMP_FUNC(0006E950) { decomp::nglCallTextureCallback(ctx); }
DECOMP_FUNC(0006E980) { decomp::nglTextureCallback_New(ctx); }
DECOMP_FUNC(0006E9B0) { decomp::nglEmptyStub4(ctx); }
DECOMP_FUNC(0006E9C0) { decomp::nglInitFrameBuffers(ctx); }
DECOMP_FUNC(0006ECE0) { decomp::nglFreeTexture(ctx); }
DECOMP_FUNC(0006EE40) { decomp::nglGetPaletteA(ctx); }
DECOMP_FUNC(0006EE60) { decomp::nglGetPaletteB(ctx); }
DECOMP_FUNC(0006EE80) { decomp::nglFreeNormalCubeMap(ctx); }
DECOMP_FUNC(0006EEA0) { decomp::nglCreateTexture(ctx); }
DECOMP_FUNC(0006F080) { decomp::nglCreateNormalCubeMap(ctx); }
