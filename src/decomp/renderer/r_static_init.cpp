// renderer / r_static_init: decompiled functions of this engine module, gathered from the batches they were done in
// (each part below keeps its batch's notes). Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine
// (GPL-2.0-or-later, used here under GPL-3.0); the code is rebuilt from the game's own code.
#include "decomp/decomp.h"
#include "decomp/regs.h"

// ---- from r_static_init.cpp ----
// The renderer's static initializers (run once at start): a few constant vectors and a config pointer, decompiled.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {

// a vector of four 32-bit lanes stored at `va`, and left in an xmm register as the game's code leaves it
void SetVec4(uint32_t va, const uint32_t (&lanes)[4]) {
    for (uint32_t i = 0; i < 4; i++) title_global<uint32_t>(va + i * 4) = lanes[i];
}
void SetXmm(X86Xmm& x, const uint32_t (&lanes)[4]) {
    for (uint32_t i = 0; i < 4; i++) x.u[i] = lanes[i];
}
}  // namespace

// the NAL config's pointer (0x008bb124) set to its defaults (0x0083760c)
void StaticInit_NalConfig() { title_global<uint32_t>(0x008BB124) = 0x0083760C; }
}  // namespace

DECOMP_FUNC(00379DE0) {
    decomp::StaticInit_NalConfig();
    decomp::ReturnCdecl(ctx);
}

// the down vector (0, 0, the constant at 0x0083eb34, 0) at 0x009717e0; xmm0 the vector, xmm1 the constant
DECOMP_FUNC(003769E0) {
    const uint32_t c = decomp::title_global<uint32_t>(0x0083EB34);
    const uint32_t v[4] = {0, 0, c, 0};
    decomp::SetVec4(0x009717E0, v);
    decomp::SetXmm(ctx.xmm[0], v);
    decomp::SetXmm(ctx.xmm[1], {c, 0, 0, 0});
    decomp::ReturnCdecl(ctx);
}

// the multisample scale (the constant at 0x0083eb20 twice, then 0, 0) at 0x00903c70; xmm0 the vector
DECOMP_FUNC(003785E0) {
    const uint32_t c = decomp::title_global<uint32_t>(0x0083EB20);
    const uint32_t v[4] = {c, c, 0, 0};
    decomp::SetVec4(0x00903C70, v);
    decomp::SetXmm(ctx.xmm[0], v);
    decomp::ReturnCdecl(ctx);
}

// the particle bounds: the constant at 0x007c5000 in all four lanes at 0x00909ee0, and the same with the sign mask
// at 0x007c52d0 applied at 0x00909ef0; xmm0 and xmm1 the two
DECOMP_FUNC(00378D40) {
    const uint32_t c = decomp::title_global<uint32_t>(0x007C5000);
    const uint32_t v[4] = {c, c, c, c};
    uint32_t w[4];
    for (uint32_t i = 0; i < 4; i++) w[i] = c ^ decomp::title_global<uint32_t>(0x007C52D0 + i * 4);
    decomp::SetVec4(0x00909EE0, v);
    decomp::SetVec4(0x00909EF0, w);
    decomp::SetXmm(ctx.xmm[0], v);
    decomp::SetXmm(ctx.xmm[1], w);
    decomp::ReturnCdecl(ctx);
}

// ---- a3 round 1 ----
// Agent 3, round 1: small functions of 0x1E0000 and above: a static initializer.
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

// StaticInit_Byte_901b20 (00377E00): static init: the byte 0x901B20 set from 0x9028DC
void StaticInit_Byte_901b20(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x9028DCu)));  // 00377E00 mov al, byte ptr [0x009028DC]
    W8(0x901B20u, uint8_t((c.eax & 0xFF)));  // 00377E05 mov byte ptr [0x00901B20], al
    return Ret(c);  // 00377E0A ret
}
}  // namespace decomp

DECOMP_FUNC(00377E00) { decomp::StaticInit_Byte_901b20(ctx); }

// ---- a3 round 2 ----
// Agent 3, round 2: small functions of 0x1E0000 and above: static initializers of constant vectors.
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, globals).
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from) and reviewed against the generated listing: every register the game's code sets is set the same way, pushes
// land where the game's do, calls are made with the game's return addresses and the branches are the game's.
// Checked against the original in play where reached and with made-up cases (tools/decomp/tests/a3_r2.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// StaticInit_DownVec4_95fde0 (003732B0): static init: the vector (0, 0, the constant at 0x83EB34, 0) at 0x95FDE0; xmm0 the vector, xmm1 the constant
void StaticInit_DownVec4_95fde0(X86Context& c) {
    Push(c, c.ebp);  // 003732B0 push ebp
    c.ebp = c.esp;  // 003732B1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 003732B3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x10u;  // 003732B6 sub esp, 0x10
    c.xmm[0] = X86Xmm{};  // 003732B9 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EB34u));  // 003732BC movss xmm1, dword ptr [0x0083EB34]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 003732C4 movss [esp+0x0C], xmm0
    W32(c.esp + 0x8u, c.xmm[1].u[0]);  // 003732CA movss [esp+0x08], xmm1
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 003732D0 movss [esp+0x04], xmm0
    W32(c.esp, c.xmm[0].u[0]);  // 003732D6 movss [esp], xmm0
    { uint32_t ea = (uint32_t)(c.esp); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 003732DB movaps xmm0, [esp]
    { uint32_t ea = (uint32_t)(0x95FDE0u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 003732DF movaps [0x0095FDE0], xmm0
    c.esp = c.ebp;  // 003732E6 mov esp, ebp
    c.ebp = Pop(c);  // 003732E8 pop ebp
    return Ret(c);  // 003732E9 ret
}

// StaticInit_DownVec4_95ff20 (00376690): static init: the vector (0, 0, the constant at 0x83EB34, 0) at 0x95FF20
void StaticInit_DownVec4_95ff20(X86Context& c) {
    Push(c, c.ebp);  // 00376690 push ebp
    c.ebp = c.esp;  // 00376691 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00376693 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x10u;  // 00376696 sub esp, 0x10
    c.xmm[0] = X86Xmm{};  // 00376699 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EB34u));  // 0037669C movss xmm1, dword ptr [0x0083EB34]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 003766A4 movss [esp+0x0C], xmm0
    W32(c.esp + 0x8u, c.xmm[1].u[0]);  // 003766AA movss [esp+0x08], xmm1
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 003766B0 movss [esp+0x04], xmm0
    W32(c.esp, c.xmm[0].u[0]);  // 003766B6 movss [esp], xmm0
    { uint32_t ea = (uint32_t)(c.esp); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 003766BB movaps xmm0, [esp]
    { uint32_t ea = (uint32_t)(0x95FF20u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 003766BF movaps [0x0095FF20], xmm0
    c.esp = c.ebp;  // 003766C6 mov esp, ebp
    c.ebp = Pop(c);  // 003766C8 pop ebp
    return Ret(c);  // 003766C9 ret
}

// StaticInit_Vec4_960060 (003766D0): static init: the vector (a, a, b, a) from 0x83EF14 and 0x83EB00 at 0x960060
void StaticInit_Vec4_960060(X86Context& c) {
    Push(c, c.ebp);  // 003766D0 push ebp
    c.ebp = c.esp;  // 003766D1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 003766D3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x10u;  // 003766D6 sub esp, 0x10
    LoadSS(c, 0, R32(0x83EF14u));  // 003766D9 movss xmm0, dword ptr [0x0083EF14]
    LoadSS(c, 1, R32(0x83EB00u));  // 003766E1 movss xmm1, dword ptr [0x0083EB00]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 003766E9 movss [esp+0x0C], xmm0
    W32(c.esp + 0x8u, c.xmm[1].u[0]);  // 003766EF movss [esp+0x08], xmm1
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 003766F5 movss [esp+0x04], xmm0
    W32(c.esp, c.xmm[0].u[0]);  // 003766FB movss [esp], xmm0
    { uint32_t ea = (uint32_t)(c.esp); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00376700 movaps xmm0, [esp]
    { uint32_t ea = (uint32_t)(0x960060u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00376704 movaps [0x00960060], xmm0
    c.esp = c.ebp;  // 0037670B mov esp, ebp
    c.ebp = Pop(c);  // 0037670D pop ebp
    return Ret(c);  // 0037670E ret
}

// StaticInit_Vec4_95fe60 (00376710): static init: the vector (a, a, b, a) from 0x83EF10 and 0x83ECDC at 0x95FE60
void StaticInit_Vec4_95fe60(X86Context& c) {
    Push(c, c.ebp);  // 00376710 push ebp
    c.ebp = c.esp;  // 00376711 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00376713 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x10u;  // 00376716 sub esp, 0x10
    LoadSS(c, 0, R32(0x83EF10u));  // 00376719 movss xmm0, dword ptr [0x0083EF10]
    LoadSS(c, 1, R32(0x83ECDCu));  // 00376721 movss xmm1, dword ptr [0x0083ECDC]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00376729 movss [esp+0x0C], xmm0
    W32(c.esp + 0x8u, c.xmm[1].u[0]);  // 0037672F movss [esp+0x08], xmm1
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00376735 movss [esp+0x04], xmm0
    W32(c.esp, c.xmm[0].u[0]);  // 0037673B movss [esp], xmm0
    { uint32_t ea = (uint32_t)(c.esp); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00376740 movaps xmm0, [esp]
    { uint32_t ea = (uint32_t)(0x95FE60u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00376744 movaps [0x0095FE60], xmm0
    c.esp = c.ebp;  // 0037674B mov esp, ebp
    c.ebp = Pop(c);  // 0037674D pop ebp
    return Ret(c);  // 0037674E ret
}

// StaticInit_DownVec4_984ab0 (00376E40): static init: the vector (0, 0, the constant at 0x83EB34, 0) at 0x984AB0
void StaticInit_DownVec4_984ab0(X86Context& c) {
    Push(c, c.ebp);  // 00376E40 push ebp
    c.ebp = c.esp;  // 00376E41 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00376E43 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x10u;  // 00376E46 sub esp, 0x10
    c.xmm[0] = X86Xmm{};  // 00376E49 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EB34u));  // 00376E4C movss xmm1, dword ptr [0x0083EB34]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00376E54 movss [esp+0x0C], xmm0
    W32(c.esp + 0x8u, c.xmm[1].u[0]);  // 00376E5A movss [esp+0x08], xmm1
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00376E60 movss [esp+0x04], xmm0
    W32(c.esp, c.xmm[0].u[0]);  // 00376E66 movss [esp], xmm0
    { uint32_t ea = (uint32_t)(c.esp); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00376E6B movaps xmm0, [esp]
    { uint32_t ea = (uint32_t)(0x984AB0u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00376E6F movaps [0x00984AB0], xmm0
    c.esp = c.ebp;  // 00376E76 mov esp, ebp
    c.ebp = Pop(c);  // 00376E78 pop ebp
    return Ret(c);  // 00376E79 ret
}

// StaticInit_Vec4_97a8a0 (00376E80): static init: the vector (a, a, 0, a) from 0x83EF14 at 0x97A8A0
void StaticInit_Vec4_97a8a0(X86Context& c) {
    Push(c, c.ebp);  // 00376E80 push ebp
    c.ebp = c.esp;  // 00376E81 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00376E83 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x10u;  // 00376E86 sub esp, 0x10
    LoadSS(c, 0, R32(0x83EF14u));  // 00376E89 movss xmm0, dword ptr [0x0083EF14]
    c.xmm[1] = X86Xmm{};  // 00376E91 xorps xmm1, xmm1
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00376E94 movss [esp+0x0C], xmm0
    W32(c.esp + 0x8u, c.xmm[1].u[0]);  // 00376E9A movss [esp+0x08], xmm1
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00376EA0 movss [esp+0x04], xmm0
    W32(c.esp, c.xmm[0].u[0]);  // 00376EA6 movss [esp], xmm0
    { uint32_t ea = (uint32_t)(c.esp); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00376EAB movaps xmm0, [esp]
    { uint32_t ea = (uint32_t)(0x97A8A0u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00376EAF movaps [0x0097A8A0], xmm0
    c.esp = c.ebp;  // 00376EB6 mov esp, ebp
    c.ebp = Pop(c);  // 00376EB8 pop ebp
    return Ret(c);  // 00376EB9 ret
}

// StaticInit_Vec4_984d00 (00376EC0): static init: the vector (a, a, b, a) from 0x83EF10 and 0x83ECDC at 0x984D00
void StaticInit_Vec4_984d00(X86Context& c) {
    Push(c, c.ebp);  // 00376EC0 push ebp
    c.ebp = c.esp;  // 00376EC1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00376EC3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x10u;  // 00376EC6 sub esp, 0x10
    LoadSS(c, 0, R32(0x83EF10u));  // 00376EC9 movss xmm0, dword ptr [0x0083EF10]
    LoadSS(c, 1, R32(0x83ECDCu));  // 00376ED1 movss xmm1, dword ptr [0x0083ECDC]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00376ED9 movss [esp+0x0C], xmm0
    W32(c.esp + 0x8u, c.xmm[1].u[0]);  // 00376EDF movss [esp+0x08], xmm1
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00376EE5 movss [esp+0x04], xmm0
    W32(c.esp, c.xmm[0].u[0]);  // 00376EEB movss [esp], xmm0
    { uint32_t ea = (uint32_t)(c.esp); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00376EF0 movaps xmm0, [esp]
    { uint32_t ea = (uint32_t)(0x984D00u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00376EF4 movaps [0x00984D00], xmm0
    c.esp = c.ebp;  // 00376EFB mov esp, ebp
    c.ebp = Pop(c);  // 00376EFD pop ebp
    return Ret(c);  // 00376EFE ret
}

// StaticInit_Vec4_988390 (00377290): static init: the vector (a, a, 0, a) from 0x83F298 at 0x988390
void StaticInit_Vec4_988390(X86Context& c) {
    Push(c, c.ebp);  // 00377290 push ebp
    c.ebp = c.esp;  // 00377291 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00377293 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x10u;  // 00377296 sub esp, 0x10
    LoadSS(c, 0, R32(0x83F298u));  // 00377299 movss xmm0, dword ptr [0x0083F298]
    c.xmm[1] = X86Xmm{};  // 003772A1 xorps xmm1, xmm1
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 003772A4 movss [esp+0x0C], xmm0
    W32(c.esp + 0x8u, c.xmm[1].u[0]);  // 003772AA movss [esp+0x08], xmm1
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 003772B0 movss [esp+0x04], xmm0
    W32(c.esp, c.xmm[0].u[0]);  // 003772B6 movss [esp], xmm0
    { uint32_t ea = (uint32_t)(c.esp); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 003772BB movaps xmm0, [esp]
    { uint32_t ea = (uint32_t)(0x988390u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 003772BF movaps [0x00988390], xmm0
    c.esp = c.ebp;  // 003772C6 mov esp, ebp
    c.ebp = Pop(c);  // 003772C8 pop ebp
    return Ret(c);  // 003772C9 ret
}

// StaticInit_Vec4_985360 (003772D0): static init: the vector (a, a, b, a) from 0x83EF00 and 0x83EBF0 at 0x985360
void StaticInit_Vec4_985360(X86Context& c) {
    Push(c, c.ebp);  // 003772D0 push ebp
    c.ebp = c.esp;  // 003772D1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 003772D3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x10u;  // 003772D6 sub esp, 0x10
    LoadSS(c, 0, R32(0x83EF00u));  // 003772D9 movss xmm0, dword ptr [0x0083EF00]
    LoadSS(c, 1, R32(0x83EBF0u));  // 003772E1 movss xmm1, dword ptr [0x0083EBF0]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 003772E9 movss [esp+0x0C], xmm0
    W32(c.esp + 0x8u, c.xmm[1].u[0]);  // 003772EF movss [esp+0x08], xmm1
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 003772F5 movss [esp+0x04], xmm0
    W32(c.esp, c.xmm[0].u[0]);  // 003772FB movss [esp], xmm0
    { uint32_t ea = (uint32_t)(c.esp); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00377300 movaps xmm0, [esp]
    { uint32_t ea = (uint32_t)(0x985360u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00377304 movaps [0x00985360], xmm0
    c.esp = c.ebp;  // 0037730B mov esp, ebp
    c.ebp = Pop(c);  // 0037730D pop ebp
    return Ret(c);  // 0037730E ret
}

// StaticInit_Vec4_989230 (00377870): static init: the vector (0, 0, the constant at 0x83EB34, 0) at 0x989230
void StaticInit_Vec4_989230(X86Context& c) {
    Push(c, c.ebp);  // 00377870 push ebp
    c.ebp = c.esp;  // 00377871 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00377873 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x10u;  // 00377876 sub esp, 0x10
    c.xmm[0] = X86Xmm{};  // 00377879 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EB34u));  // 0037787C movss xmm1, dword ptr [0x0083EB34]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00377884 movss [esp+0x0C], xmm0
    W32(c.esp + 0x8u, c.xmm[1].u[0]);  // 0037788A movss [esp+0x08], xmm1
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00377890 movss [esp+0x04], xmm0
    W32(c.esp, c.xmm[0].u[0]);  // 00377896 movss [esp], xmm0
    { uint32_t ea = (uint32_t)(c.esp); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0037789B movaps xmm0, [esp]
    { uint32_t ea = (uint32_t)(0x989230u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0037789F movaps [0x00989230], xmm0
    c.esp = c.ebp;  // 003778A6 mov esp, ebp
    c.ebp = Pop(c);  // 003778A8 pop ebp
    return Ret(c);  // 003778A9 ret
}

// StaticInit_DownVec4_98aa80 (00377B80): static init: the vector (0, 0, the constant at 0x83EB34, 0) at 0x98AA80
void StaticInit_DownVec4_98aa80(X86Context& c) {
    Push(c, c.ebp);  // 00377B80 push ebp
    c.ebp = c.esp;  // 00377B81 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00377B83 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x10u;  // 00377B86 sub esp, 0x10
    c.xmm[0] = X86Xmm{};  // 00377B89 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EB34u));  // 00377B8C movss xmm1, dword ptr [0x0083EB34]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00377B94 movss [esp+0x0C], xmm0
    W32(c.esp + 0x8u, c.xmm[1].u[0]);  // 00377B9A movss [esp+0x08], xmm1
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00377BA0 movss [esp+0x04], xmm0
    W32(c.esp, c.xmm[0].u[0]);  // 00377BA6 movss [esp], xmm0
    { uint32_t ea = (uint32_t)(c.esp); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00377BAB movaps xmm0, [esp]
    { uint32_t ea = (uint32_t)(0x98AA80u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00377BAF movaps [0x0098AA80], xmm0
    c.esp = c.ebp;  // 00377BB6 mov esp, ebp
    c.ebp = Pop(c);  // 00377BB8 pop ebp
    return Ret(c);  // 00377BB9 ret
}
}  // namespace decomp

DECOMP_FUNC(003732B0) { decomp::StaticInit_DownVec4_95fde0(ctx); }
DECOMP_FUNC(00376690) { decomp::StaticInit_DownVec4_95ff20(ctx); }
DECOMP_FUNC(003766D0) { decomp::StaticInit_Vec4_960060(ctx); }
DECOMP_FUNC(00376710) { decomp::StaticInit_Vec4_95fe60(ctx); }
DECOMP_FUNC(00376E40) { decomp::StaticInit_DownVec4_984ab0(ctx); }
DECOMP_FUNC(00376E80) { decomp::StaticInit_Vec4_97a8a0(ctx); }
DECOMP_FUNC(00376EC0) { decomp::StaticInit_Vec4_984d00(ctx); }
DECOMP_FUNC(00377290) { decomp::StaticInit_Vec4_988390(ctx); }
DECOMP_FUNC(003772D0) { decomp::StaticInit_Vec4_985360(ctx); }
DECOMP_FUNC(00377870) { decomp::StaticInit_Vec4_989230(ctx); }
DECOMP_FUNC(00377B80) { decomp::StaticInit_DownVec4_98aa80(ctx); }

// ---- a3 round 7 ----
// Agent 3, round 7: game functions of 0x209000-0x373400 (Live and voice, streaming and file system, loading screens, menus, actors, doors, ragdolls, renderer and client init).
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, strings,
// globals). Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction
// it comes from) and reviewed against the generated listing: registers, pushes, calls with the game's return
// addresses and branches as the game's. Checked against the original in play where reached and with made-up
// cases (tools/decomp/tests/a3_n7.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// StaticInit_ItemList (00373380): the static init of the empty item table 0x96bd44 (52-byte entries): each entry's name hash (Com_HashKeyNoCase of emptyitem_"w01", "w02", ...), its name, six empty strings and five zeros; runs on into the rest (0x373450)
void StaticInit_ItemList(X86Context& c) {
    Push(c, c.ebx);  // 00373380 push ebx
    Push(c, c.ebp);  // 00373381 push ebp
    Push(c, c.esi);  // 00373382 push esi
    Push(c, c.edi);  // 00373383 push edi
    c.edx = 0x836904u;  // 00373384 mov edx, 0x836904
    CallAt(c, 0x00292FE0, 0x0037338E);  // 00373389 call 0x00292FE0
    c.esi = 0x82DFEBu;  // 0037338E mov esi, 0x82DFEB
    c.edi = 0u;  // 00373393 xor edi, edi
    c.edx = 0x836914u;  // 00373395 mov edx, 0x836914
    W32(0x96BD44u, c.eax);  // 0037339A mov [0x0096BD44], eax
    W32(0x96BD48u, 0x836904u);  // 0037339F mov dword ptr [0x0096BD48], 0x836904
    W32(0x96BD4Cu, c.esi);  // 003733A9 mov [0x0096BD4C], esi
    W32(0x96BD50u, c.esi);  // 003733AF mov [0x0096BD50], esi
    W32(0x96BD54u, c.esi);  // 003733B5 mov [0x0096BD54], esi
    W32(0x96BD58u, c.esi);  // 003733BB mov [0x0096BD58], esi
    W32(0x96BD5Cu, c.esi);  // 003733C1 mov [0x0096BD5C], esi
    W32(0x96BD60u, c.esi);  // 003733C7 mov [0x0096BD60], esi
    W32(0x96BD64u, c.edi);  // 003733CD mov [0x0096BD64], edi
    W32(0x96BD68u, c.edi);  // 003733D3 mov [0x0096BD68], edi
    W32(0x96BD6Cu, c.edi);  // 003733D9 mov [0x0096BD6C], edi
    W32(0x96BD70u, c.edi);  // 003733DF mov [0x0096BD70], edi
    W32(0x96BD74u, c.edi);  // 003733E5 mov [0x0096BD74], edi
    CallAt(c, 0x00292FE0, 0x003733F0);  // 003733EB call 0x00292FE0
    c.edx = 0x836924u;  // 003733F0 mov edx, 0x836924
    W32(0x96BD78u, c.eax);  // 003733F5 mov [0x0096BD78], eax
    W32(0x96BD7Cu, 0x836914u);  // 003733FA mov dword ptr [0x0096BD7C], 0x836914
    W32(0x96BD80u, c.esi);  // 00373404 mov [0x0096BD80], esi
    W32(0x96BD84u, c.esi);  // 0037340A mov [0x0096BD84], esi
    W32(0x96BD88u, c.esi);  // 00373410 mov [0x0096BD88], esi
    W32(0x96BD8Cu, c.esi);  // 00373416 mov [0x0096BD8C], esi
    W32(0x96BD90u, c.esi);  // 0037341C mov [0x0096BD90], esi
    W32(0x96BD94u, c.esi);  // 00373422 mov [0x0096BD94], esi
    W32(0x96BD98u, c.edi);  // 00373428 mov [0x0096BD98], edi
    W32(0x96BD9Cu, c.edi);  // 0037342E mov [0x0096BD9C], edi
    W32(0x96BDA0u, c.edi);  // 00373434 mov [0x0096BDA0], edi
    W32(0x96BDA4u, c.edi);  // 0037343A mov [0x0096BDA4], edi
    W32(0x96BDA8u, c.edi);  // 00373440 mov [0x0096BDA8], edi
    CallAt(c, 0x00292FE0, 0x0037344B);  // 00373446 call 0x00292FE0
    c.edx = 0x836934u;  // 0037344B mov edx, 0x836934
    return Jump(c, 0x00373450);  // 0037344B runs on into 00373450
}
}  // namespace decomp

DECOMP_FUNC(00373380) { decomp::StaticInit_ItemList(ctx); }
