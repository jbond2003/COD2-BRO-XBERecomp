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

// StaticInit_ItemList (00373380): the static init of the empty item table 0x96bd44 (52-byte entries): each entry's name hash (Com_HashKeyNoCase of emptyitem_"w01", "w02", ...), its name, six empty strings and five zeros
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
    W32(0x96BDACu, c.eax);  // 00373450 mov [0x0096BDAC], eax
    W32(0x96BDB0u, 0x836924u);  // 00373455 mov dword ptr [0x0096BDB0], 0x836924
    W32(0x96BDB4u, c.esi);  // 0037345F mov [0x0096BDB4], esi
    W32(0x96BDB8u, c.esi);  // 00373465 mov [0x0096BDB8], esi
    W32(0x96BDBCu, c.esi);  // 0037346B mov [0x0096BDBC], esi
    W32(0x96BDC0u, c.esi);  // 00373471 mov [0x0096BDC0], esi
    W32(0x96BDC4u, c.esi);  // 00373477 mov [0x0096BDC4], esi
    W32(0x96BDC8u, c.esi);  // 0037347D mov [0x0096BDC8], esi
    W32(0x96BDCCu, c.edi);  // 00373483 mov [0x0096BDCC], edi
    W32(0x96BDD0u, c.edi);  // 00373489 mov [0x0096BDD0], edi
    W32(0x96BDD4u, c.edi);  // 0037348F mov [0x0096BDD4], edi
    W32(0x96BDD8u, c.edi);  // 00373495 mov [0x0096BDD8], edi
    W32(0x96BDDCu, c.edi);  // 0037349B mov [0x0096BDDC], edi
    CallAt(c, 0x00292FE0, 0x003734A6);  // 003734A1 call 0x00292FE0
    c.edx = 0x836944u;  // 003734A6 mov edx, 0x836944
    W32(0x96BDE0u, c.eax);  // 003734AB mov [0x0096BDE0], eax
    W32(0x96BDE4u, 0x836934u);  // 003734B0 mov dword ptr [0x0096BDE4], 0x836934
    W32(0x96BDE8u, c.esi);  // 003734BA mov [0x0096BDE8], esi
    W32(0x96BDECu, c.esi);  // 003734C0 mov [0x0096BDEC], esi
    W32(0x96BDF0u, c.esi);  // 003734C6 mov [0x0096BDF0], esi
    W32(0x96BDF4u, c.esi);  // 003734CC mov [0x0096BDF4], esi
    W32(0x96BDF8u, c.esi);  // 003734D2 mov [0x0096BDF8], esi
    W32(0x96BDFCu, c.esi);  // 003734D8 mov [0x0096BDFC], esi
    W32(0x96BE00u, c.edi);  // 003734DE mov [0x0096BE00], edi
    W32(0x96BE04u, c.edi);  // 003734E4 mov [0x0096BE04], edi
    W32(0x96BE08u, c.edi);  // 003734EA mov [0x0096BE08], edi
    W32(0x96BE0Cu, c.edi);  // 003734F0 mov [0x0096BE0C], edi
    W32(0x96BE10u, c.edi);  // 003734F6 mov [0x0096BE10], edi
    CallAt(c, 0x00292FE0, 0x00373501);  // 003734FC call 0x00292FE0
    W32(0x96BE14u, c.eax);  // 00373501 mov [0x0096BE14], eax
    W32(0x96BE18u, 0x836944u);  // 00373506 mov dword ptr [0x0096BE18], 0x836944
    W32(0x96BE1Cu, c.esi);  // 00373510 mov [0x0096BE1C], esi
    W32(0x96BE20u, c.esi);  // 00373516 mov [0x0096BE20], esi
    W32(0x96BE24u, c.esi);  // 0037351C mov [0x0096BE24], esi
    W32(0x96BE28u, c.esi);  // 00373522 mov [0x0096BE28], esi
    W32(0x96BE2Cu, c.esi);  // 00373528 mov [0x0096BE2C], esi
    W32(0x96BE30u, c.esi);  // 0037352E mov [0x0096BE30], esi
    W32(0x96BE34u, c.edi);  // 00373534 mov [0x0096BE34], edi
    W32(0x96BE38u, c.edi);  // 0037353A mov [0x0096BE38], edi
    W32(0x96BE3Cu, c.edi);  // 00373540 mov [0x0096BE3C], edi
    W32(0x96BE40u, c.edi);  // 00373546 mov [0x0096BE40], edi
    W32(0x96BE44u, c.edi);  // 0037354C mov [0x0096BE44], edi
    c.edx = 0x836954u;  // 00373552 mov edx, 0x836954
    CallAt(c, 0x00292FE0, 0x0037355C);  // 00373557 call 0x00292FE0
    c.edx = 0x836964u;  // 0037355C mov edx, 0x836964
    W32(0x96BE48u, c.eax);  // 00373561 mov [0x0096BE48], eax
    W32(0x96BE4Cu, 0x836954u);  // 00373566 mov dword ptr [0x0096BE4C], 0x836954
    W32(0x96BE50u, c.esi);  // 00373570 mov [0x0096BE50], esi
    W32(0x96BE54u, c.esi);  // 00373576 mov [0x0096BE54], esi
    W32(0x96BE58u, c.esi);  // 0037357C mov [0x0096BE58], esi
    W32(0x96BE5Cu, c.esi);  // 00373582 mov [0x0096BE5C], esi
    W32(0x96BE60u, c.esi);  // 00373588 mov [0x0096BE60], esi
    W32(0x96BE64u, c.esi);  // 0037358E mov [0x0096BE64], esi
    W32(0x96BE68u, c.edi);  // 00373594 mov [0x0096BE68], edi
    W32(0x96BE6Cu, c.edi);  // 0037359A mov [0x0096BE6C], edi
    W32(0x96BE70u, c.edi);  // 003735A0 mov [0x0096BE70], edi
    W32(0x96BE74u, c.edi);  // 003735A6 mov [0x0096BE74], edi
    W32(0x96BE78u, c.edi);  // 003735AC mov [0x0096BE78], edi
    CallAt(c, 0x00292FE0, 0x003735B7);  // 003735B2 call 0x00292FE0
    c.edx = 0x836974u;  // 003735B7 mov edx, 0x836974
    W32(0x96BE7Cu, c.eax);  // 003735BC mov [0x0096BE7C], eax
    W32(0x96BE80u, 0x836964u);  // 003735C1 mov dword ptr [0x0096BE80], 0x836964
    W32(0x96BE84u, c.esi);  // 003735CB mov [0x0096BE84], esi
    W32(0x96BE88u, c.esi);  // 003735D1 mov [0x0096BE88], esi
    W32(0x96BE8Cu, c.esi);  // 003735D7 mov [0x0096BE8C], esi
    W32(0x96BE90u, c.esi);  // 003735DD mov [0x0096BE90], esi
    W32(0x96BE94u, c.esi);  // 003735E3 mov [0x0096BE94], esi
    W32(0x96BE98u, c.esi);  // 003735E9 mov [0x0096BE98], esi
    W32(0x96BE9Cu, c.edi);  // 003735EF mov [0x0096BE9C], edi
    W32(0x96BEA0u, c.edi);  // 003735F5 mov [0x0096BEA0], edi
    W32(0x96BEA4u, c.edi);  // 003735FB mov [0x0096BEA4], edi
    W32(0x96BEA8u, c.edi);  // 00373601 mov [0x0096BEA8], edi
    W32(0x96BEACu, c.edi);  // 00373607 mov [0x0096BEAC], edi
    CallAt(c, 0x00292FE0, 0x00373612);  // 0037360D call 0x00292FE0
    c.edx = 0x836984u;  // 00373612 mov edx, 0x836984
    W32(0x96BEB0u, c.eax);  // 00373617 mov [0x0096BEB0], eax
    W32(0x96BEB4u, 0x836974u);  // 0037361C mov dword ptr [0x0096BEB4], 0x836974
    W32(0x96BEB8u, c.esi);  // 00373626 mov [0x0096BEB8], esi
    W32(0x96BEBCu, c.esi);  // 0037362C mov [0x0096BEBC], esi
    W32(0x96BEC0u, c.esi);  // 00373632 mov [0x0096BEC0], esi
    W32(0x96BEC4u, c.esi);  // 00373638 mov [0x0096BEC4], esi
    W32(0x96BEC8u, c.esi);  // 0037363E mov [0x0096BEC8], esi
    W32(0x96BECCu, c.esi);  // 00373644 mov [0x0096BECC], esi
    W32(0x96BED0u, c.edi);  // 0037364A mov [0x0096BED0], edi
    W32(0x96BED4u, c.edi);  // 00373650 mov [0x0096BED4], edi
    W32(0x96BED8u, c.edi);  // 00373656 mov [0x0096BED8], edi
    W32(0x96BEDCu, c.edi);  // 0037365C mov [0x0096BEDC], edi
    W32(0x96BEE0u, c.edi);  // 00373662 mov [0x0096BEE0], edi
    CallAt(c, 0x00292FE0, 0x0037366D);  // 00373668 call 0x00292FE0
    c.edx = 0x836994u;  // 0037366D mov edx, 0x836994
    W32(0x96BEE4u, c.eax);  // 00373672 mov [0x0096BEE4], eax
    W32(0x96BEE8u, 0x836984u);  // 00373677 mov dword ptr [0x0096BEE8], 0x836984
    W32(0x96BEECu, c.esi);  // 00373681 mov [0x0096BEEC], esi
    W32(0x96BEF0u, c.esi);  // 00373687 mov [0x0096BEF0], esi
    W32(0x96BEF4u, c.esi);  // 0037368D mov [0x0096BEF4], esi
    W32(0x96BEF8u, c.esi);  // 00373693 mov [0x0096BEF8], esi
    W32(0x96BEFCu, c.esi);  // 00373699 mov [0x0096BEFC], esi
    W32(0x96BF00u, c.esi);  // 0037369F mov [0x0096BF00], esi
    W32(0x96BF04u, c.edi);  // 003736A5 mov [0x0096BF04], edi
    W32(0x96BF08u, c.edi);  // 003736AB mov [0x0096BF08], edi
    W32(0x96BF0Cu, c.edi);  // 003736B1 mov [0x0096BF0C], edi
    W32(0x96BF10u, c.edi);  // 003736B7 mov [0x0096BF10], edi
    W32(0x96BF14u, c.edi);  // 003736BD mov [0x0096BF14], edi
    CallAt(c, 0x00292FE0, 0x003736C8);  // 003736C3 call 0x00292FE0
    c.edx = 0x8369A4u;  // 003736C8 mov edx, 0x8369A4
    W32(0x96BF18u, c.eax);  // 003736CD mov [0x0096BF18], eax
    W32(0x96BF1Cu, 0x836994u);  // 003736D2 mov dword ptr [0x0096BF1C], 0x836994
    W32(0x96BF20u, c.esi);  // 003736DC mov [0x0096BF20], esi
    W32(0x96BF24u, c.esi);  // 003736E2 mov [0x0096BF24], esi
    W32(0x96BF28u, c.esi);  // 003736E8 mov [0x0096BF28], esi
    W32(0x96BF2Cu, c.esi);  // 003736EE mov [0x0096BF2C], esi
    W32(0x96BF30u, c.esi);  // 003736F4 mov [0x0096BF30], esi
    W32(0x96BF34u, c.esi);  // 003736FA mov [0x0096BF34], esi
    W32(0x96BF38u, c.edi);  // 00373700 mov [0x0096BF38], edi
    W32(0x96BF3Cu, c.edi);  // 00373706 mov [0x0096BF3C], edi
    W32(0x96BF40u, c.edi);  // 0037370C mov [0x0096BF40], edi
    W32(0x96BF44u, c.edi);  // 00373712 mov [0x0096BF44], edi
    W32(0x96BF48u, c.edi);  // 00373718 mov [0x0096BF48], edi
    CallAt(c, 0x00292FE0, 0x00373723);  // 0037371E call 0x00292FE0
    W32(0x96BF4Cu, c.eax);  // 00373723 mov [0x0096BF4C], eax
    W32(0x96BF50u, 0x8369A4u);  // 00373728 mov dword ptr [0x0096BF50], 0x8369A4
    W32(0x96BF54u, c.esi);  // 00373732 mov [0x0096BF54], esi
    W32(0x96BF58u, c.esi);  // 00373738 mov [0x0096BF58], esi
    c.edx = 0x8369B4u;  // 0037373E mov edx, 0x8369B4
    W32(0x96BF5Cu, c.esi);  // 00373743 mov [0x0096BF5C], esi
    W32(0x96BF60u, c.esi);  // 00373749 mov [0x0096BF60], esi
    W32(0x96BF64u, c.esi);  // 0037374F mov [0x0096BF64], esi
    W32(0x96BF68u, c.esi);  // 00373755 mov [0x0096BF68], esi
    W32(0x96BF6Cu, c.edi);  // 0037375B mov [0x0096BF6C], edi
    W32(0x96BF70u, c.edi);  // 00373761 mov [0x0096BF70], edi
    W32(0x96BF74u, c.edi);  // 00373767 mov [0x0096BF74], edi
    W32(0x96BF78u, c.edi);  // 0037376D mov [0x0096BF78], edi
    W32(0x96BF7Cu, c.edi);  // 00373773 mov [0x0096BF7C], edi
    CallAt(c, 0x00292FE0, 0x0037377E);  // 00373779 call 0x00292FE0
    c.edx = 0x8369C4u;  // 0037377E mov edx, 0x8369C4
    W32(0x96BF80u, c.eax);  // 00373783 mov [0x0096BF80], eax
    W32(0x96BF84u, 0x8369B4u);  // 00373788 mov dword ptr [0x0096BF84], 0x8369B4
    W32(0x96BF88u, c.esi);  // 00373792 mov [0x0096BF88], esi
    W32(0x96BF8Cu, c.esi);  // 00373798 mov [0x0096BF8C], esi
    W32(0x96BF90u, c.esi);  // 0037379E mov [0x0096BF90], esi
    W32(0x96BF94u, c.esi);  // 003737A4 mov [0x0096BF94], esi
    W32(0x96BF98u, c.esi);  // 003737AA mov [0x0096BF98], esi
    W32(0x96BF9Cu, c.esi);  // 003737B0 mov [0x0096BF9C], esi
    W32(0x96BFA0u, c.edi);  // 003737B6 mov [0x0096BFA0], edi
    W32(0x96BFA4u, c.edi);  // 003737BC mov [0x0096BFA4], edi
    W32(0x96BFA8u, c.edi);  // 003737C2 mov [0x0096BFA8], edi
    W32(0x96BFACu, c.edi);  // 003737C8 mov [0x0096BFAC], edi
    W32(0x96BFB0u, c.edi);  // 003737CE mov [0x0096BFB0], edi
    CallAt(c, 0x00292FE0, 0x003737D9);  // 003737D4 call 0x00292FE0
    c.edx = 0x8369D4u;  // 003737D9 mov edx, 0x8369D4
    W32(0x96BFB4u, c.eax);  // 003737DE mov [0x0096BFB4], eax
    W32(0x96BFB8u, 0x8369C4u);  // 003737E3 mov dword ptr [0x0096BFB8], 0x8369C4
    W32(0x96BFBCu, c.esi);  // 003737ED mov [0x0096BFBC], esi
    W32(0x96BFC0u, c.esi);  // 003737F3 mov [0x0096BFC0], esi
    W32(0x96BFC4u, c.esi);  // 003737F9 mov [0x0096BFC4], esi
    W32(0x96BFC8u, c.esi);  // 003737FF mov [0x0096BFC8], esi
    W32(0x96BFCCu, c.esi);  // 00373805 mov [0x0096BFCC], esi
    W32(0x96BFD0u, c.esi);  // 0037380B mov [0x0096BFD0], esi
    W32(0x96BFD4u, c.edi);  // 00373811 mov [0x0096BFD4], edi
    W32(0x96BFD8u, c.edi);  // 00373817 mov [0x0096BFD8], edi
    W32(0x96BFDCu, c.edi);  // 0037381D mov [0x0096BFDC], edi
    W32(0x96BFE0u, c.edi);  // 00373823 mov [0x0096BFE0], edi
    W32(0x96BFE4u, c.edi);  // 00373829 mov [0x0096BFE4], edi
    CallAt(c, 0x00292FE0, 0x00373834);  // 0037382F call 0x00292FE0
    c.edx = 0x8369E4u;  // 00373834 mov edx, 0x8369E4
    W32(0x96BFE8u, c.eax);  // 00373839 mov [0x0096BFE8], eax
    W32(0x96BFECu, 0x8369D4u);  // 0037383E mov dword ptr [0x0096BFEC], 0x8369D4
    W32(0x96BFF0u, c.esi);  // 00373848 mov [0x0096BFF0], esi
    W32(0x96BFF4u, c.esi);  // 0037384E mov [0x0096BFF4], esi
    W32(0x96BFF8u, c.esi);  // 00373854 mov [0x0096BFF8], esi
    W32(0x96BFFCu, c.esi);  // 0037385A mov [0x0096BFFC], esi
    W32(0x96C000u, c.esi);  // 00373860 mov [0x0096C000], esi
    W32(0x96C004u, c.esi);  // 00373866 mov [0x0096C004], esi
    W32(0x96C008u, c.edi);  // 0037386C mov [0x0096C008], edi
    W32(0x96C00Cu, c.edi);  // 00373872 mov [0x0096C00C], edi
    W32(0x96C010u, c.edi);  // 00373878 mov [0x0096C010], edi
    W32(0x96C014u, c.edi);  // 0037387E mov [0x0096C014], edi
    W32(0x96C018u, c.edi);  // 00373884 mov [0x0096C018], edi
    CallAt(c, 0x00292FE0, 0x0037388F);  // 0037388A call 0x00292FE0
    c.edx = 0x8369F4u;  // 0037388F mov edx, 0x8369F4
    W32(0x96C01Cu, c.eax);  // 00373894 mov [0x0096C01C], eax
    W32(0x96C020u, 0x8369E4u);  // 00373899 mov dword ptr [0x0096C020], 0x8369E4
    W32(0x96C024u, c.esi);  // 003738A3 mov [0x0096C024], esi
    W32(0x96C028u, c.esi);  // 003738A9 mov [0x0096C028], esi
    W32(0x96C02Cu, c.esi);  // 003738AF mov [0x0096C02C], esi
    W32(0x96C030u, c.esi);  // 003738B5 mov [0x0096C030], esi
    W32(0x96C034u, c.esi);  // 003738BB mov [0x0096C034], esi
    W32(0x96C038u, c.esi);  // 003738C1 mov [0x0096C038], esi
    W32(0x96C03Cu, c.edi);  // 003738C7 mov [0x0096C03C], edi
    W32(0x96C040u, c.edi);  // 003738CD mov [0x0096C040], edi
    W32(0x96C044u, c.edi);  // 003738D3 mov [0x0096C044], edi
    W32(0x96C048u, c.edi);  // 003738D9 mov [0x0096C048], edi
    W32(0x96C04Cu, c.edi);  // 003738DF mov [0x0096C04C], edi
    CallAt(c, 0x00292FE0, 0x003738EA);  // 003738E5 call 0x00292FE0
    W32(0x96C050u, c.eax);  // 003738EA mov [0x0096C050], eax
    W32(0x96C054u, 0x8369F4u);  // 003738EF mov dword ptr [0x0096C054], 0x8369F4
    W32(0x96C058u, c.esi);  // 003738F9 mov [0x0096C058], esi
    W32(0x96C05Cu, c.esi);  // 003738FF mov [0x0096C05C], esi
    W32(0x96C060u, c.esi);  // 00373905 mov [0x0096C060], esi
    W32(0x96C064u, c.esi);  // 0037390B mov [0x0096C064], esi
    W32(0x96C068u, c.esi);  // 00373911 mov [0x0096C068], esi
    W32(0x96C06Cu, c.esi);  // 00373917 mov [0x0096C06C], esi
    W32(0x96C070u, c.edi);  // 0037391D mov [0x0096C070], edi
    W32(0x96C074u, c.edi);  // 00373923 mov [0x0096C074], edi
    c.edx = 0x836A04u;  // 00373929 mov edx, 0x836A04
    W32(0x96C078u, c.edi);  // 0037392E mov [0x0096C078], edi
    W32(0x96C07Cu, c.edi);  // 00373934 mov [0x0096C07C], edi
    W32(0x96C080u, c.edi);  // 0037393A mov [0x0096C080], edi
    CallAt(c, 0x00292FE0, 0x00373945);  // 00373940 call 0x00292FE0
    c.edx = 0x836A14u;  // 00373945 mov edx, 0x836A14
    W32(0x96C084u, c.eax);  // 0037394A mov [0x0096C084], eax
    W32(0x96C088u, 0x836A04u);  // 0037394F mov dword ptr [0x0096C088], 0x836A04
    W32(0x96C08Cu, c.esi);  // 00373959 mov [0x0096C08C], esi
    W32(0x96C090u, c.esi);  // 0037395F mov [0x0096C090], esi
    W32(0x96C094u, c.esi);  // 00373965 mov [0x0096C094], esi
    W32(0x96C098u, c.esi);  // 0037396B mov [0x0096C098], esi
    W32(0x96C09Cu, c.esi);  // 00373971 mov [0x0096C09C], esi
    W32(0x96C0A0u, c.esi);  // 00373977 mov [0x0096C0A0], esi
    W32(0x96C0A4u, c.edi);  // 0037397D mov [0x0096C0A4], edi
    W32(0x96C0A8u, c.edi);  // 00373983 mov [0x0096C0A8], edi
    W32(0x96C0ACu, c.edi);  // 00373989 mov [0x0096C0AC], edi
    W32(0x96C0B0u, c.edi);  // 0037398F mov [0x0096C0B0], edi
    W32(0x96C0B4u, c.edi);  // 00373995 mov [0x0096C0B4], edi
    CallAt(c, 0x00292FE0, 0x003739A0);  // 0037399B call 0x00292FE0
    c.edx = 0x836A24u;  // 003739A0 mov edx, 0x836A24
    W32(0x96C0B8u, c.eax);  // 003739A5 mov [0x0096C0B8], eax
    W32(0x96C0BCu, 0x836A14u);  // 003739AA mov dword ptr [0x0096C0BC], 0x836A14
    W32(0x96C0C0u, c.esi);  // 003739B4 mov [0x0096C0C0], esi
    W32(0x96C0C4u, c.esi);  // 003739BA mov [0x0096C0C4], esi
    W32(0x96C0C8u, c.esi);  // 003739C0 mov [0x0096C0C8], esi
    W32(0x96C0CCu, c.esi);  // 003739C6 mov [0x0096C0CC], esi
    W32(0x96C0D0u, c.esi);  // 003739CC mov [0x0096C0D0], esi
    W32(0x96C0D4u, c.esi);  // 003739D2 mov [0x0096C0D4], esi
    W32(0x96C0D8u, c.edi);  // 003739D8 mov [0x0096C0D8], edi
    W32(0x96C0DCu, c.edi);  // 003739DE mov [0x0096C0DC], edi
    W32(0x96C0E0u, c.edi);  // 003739E4 mov [0x0096C0E0], edi
    W32(0x96C0E4u, c.edi);  // 003739EA mov [0x0096C0E4], edi
    W32(0x96C0E8u, c.edi);  // 003739F0 mov [0x0096C0E8], edi
    CallAt(c, 0x00292FE0, 0x003739FB);  // 003739F6 call 0x00292FE0
    c.edx = 0x836A34u;  // 003739FB mov edx, 0x836A34
    W32(0x96C0ECu, c.eax);  // 00373A00 mov [0x0096C0EC], eax
    W32(0x96C0F0u, 0x836A24u);  // 00373A05 mov dword ptr [0x0096C0F0], 0x836A24
    W32(0x96C0F4u, c.esi);  // 00373A0F mov [0x0096C0F4], esi
    W32(0x96C0F8u, c.esi);  // 00373A15 mov [0x0096C0F8], esi
    W32(0x96C0FCu, c.esi);  // 00373A1B mov [0x0096C0FC], esi
    W32(0x96C100u, c.esi);  // 00373A21 mov [0x0096C100], esi
    W32(0x96C104u, c.esi);  // 00373A27 mov [0x0096C104], esi
    W32(0x96C108u, c.esi);  // 00373A2D mov [0x0096C108], esi
    W32(0x96C10Cu, c.edi);  // 00373A33 mov [0x0096C10C], edi
    W32(0x96C110u, c.edi);  // 00373A39 mov [0x0096C110], edi
    W32(0x96C114u, c.edi);  // 00373A3F mov [0x0096C114], edi
    W32(0x96C118u, c.edi);  // 00373A45 mov [0x0096C118], edi
    W32(0x96C11Cu, c.edi);  // 00373A4B mov [0x0096C11C], edi
    CallAt(c, 0x00292FE0, 0x00373A56);  // 00373A51 call 0x00292FE0
    c.edx = 0x836A44u;  // 00373A56 mov edx, 0x836A44
    W32(0x96C120u, c.eax);  // 00373A5B mov [0x0096C120], eax
    W32(0x96C124u, 0x836A34u);  // 00373A60 mov dword ptr [0x0096C124], 0x836A34
    W32(0x96C128u, c.esi);  // 00373A6A mov [0x0096C128], esi
    W32(0x96C12Cu, c.esi);  // 00373A70 mov [0x0096C12C], esi
    W32(0x96C130u, c.esi);  // 00373A76 mov [0x0096C130], esi
    W32(0x96C134u, c.esi);  // 00373A7C mov [0x0096C134], esi
    W32(0x96C138u, c.esi);  // 00373A82 mov [0x0096C138], esi
    W32(0x96C13Cu, c.esi);  // 00373A88 mov [0x0096C13C], esi
    W32(0x96C140u, c.edi);  // 00373A8E mov [0x0096C140], edi
    W32(0x96C144u, c.edi);  // 00373A94 mov [0x0096C144], edi
    W32(0x96C148u, c.edi);  // 00373A9A mov [0x0096C148], edi
    W32(0x96C14Cu, c.edi);  // 00373AA0 mov [0x0096C14C], edi
    W32(0x96C150u, c.edi);  // 00373AA6 mov [0x0096C150], edi
    CallAt(c, 0x00292FE0, 0x00373AB1);  // 00373AAC call 0x00292FE0
    c.edx = 0x836A54u;  // 00373AB1 mov edx, 0x836A54
    W32(0x96C154u, c.eax);  // 00373AB6 mov [0x0096C154], eax
    W32(0x96C158u, 0x836A44u);  // 00373ABB mov dword ptr [0x0096C158], 0x836A44
    W32(0x96C15Cu, c.esi);  // 00373AC5 mov [0x0096C15C], esi
    W32(0x96C160u, c.esi);  // 00373ACB mov [0x0096C160], esi
    W32(0x96C164u, c.esi);  // 00373AD1 mov [0x0096C164], esi
    W32(0x96C168u, c.esi);  // 00373AD7 mov [0x0096C168], esi
    W32(0x96C16Cu, c.esi);  // 00373ADD mov [0x0096C16C], esi
    W32(0x96C170u, c.esi);  // 00373AE3 mov [0x0096C170], esi
    W32(0x96C174u, c.edi);  // 00373AE9 mov [0x0096C174], edi
    W32(0x96C178u, c.edi);  // 00373AEF mov [0x0096C178], edi
    W32(0x96C17Cu, c.edi);  // 00373AF5 mov [0x0096C17C], edi
    W32(0x96C180u, c.edi);  // 00373AFB mov [0x0096C180], edi
    W32(0x96C184u, c.edi);  // 00373B01 mov [0x0096C184], edi
    CallAt(c, 0x00292FE0, 0x00373B0C);  // 00373B07 call 0x00292FE0
    W32(0x96C188u, c.eax);  // 00373B0C mov [0x0096C188], eax
    c.edx = 0x836A64u;  // 00373B11 mov edx, 0x836A64
    W32(0x96C18Cu, 0x836A54u);  // 00373B16 mov dword ptr [0x0096C18C], 0x836A54
    W32(0x96C190u, c.esi);  // 00373B20 mov [0x0096C190], esi
    W32(0x96C194u, c.esi);  // 00373B26 mov [0x0096C194], esi
    W32(0x96C198u, c.esi);  // 00373B2C mov [0x0096C198], esi
    W32(0x96C19Cu, c.esi);  // 00373B32 mov [0x0096C19C], esi
    W32(0x96C1A0u, c.esi);  // 00373B38 mov [0x0096C1A0], esi
    W32(0x96C1A4u, c.esi);  // 00373B3E mov [0x0096C1A4], esi
    W32(0x96C1A8u, c.edi);  // 00373B44 mov [0x0096C1A8], edi
    W32(0x96C1ACu, c.edi);  // 00373B4A mov [0x0096C1AC], edi
    W32(0x96C1B0u, c.edi);  // 00373B50 mov [0x0096C1B0], edi
    W32(0x96C1B4u, c.edi);  // 00373B56 mov [0x0096C1B4], edi
    W32(0x96C1B8u, c.edi);  // 00373B5C mov [0x0096C1B8], edi
    CallAt(c, 0x00292FE0, 0x00373B67);  // 00373B62 call 0x00292FE0
    c.edx = 0x836A74u;  // 00373B67 mov edx, 0x836A74
    W32(0x96C1BCu, c.eax);  // 00373B6C mov [0x0096C1BC], eax
    W32(0x96C1C0u, 0x836A64u);  // 00373B71 mov dword ptr [0x0096C1C0], 0x836A64
    W32(0x96C1C4u, c.esi);  // 00373B7B mov [0x0096C1C4], esi
    W32(0x96C1C8u, c.esi);  // 00373B81 mov [0x0096C1C8], esi
    W32(0x96C1CCu, c.esi);  // 00373B87 mov [0x0096C1CC], esi
    W32(0x96C1D0u, c.esi);  // 00373B8D mov [0x0096C1D0], esi
    W32(0x96C1D4u, c.esi);  // 00373B93 mov [0x0096C1D4], esi
    W32(0x96C1D8u, c.esi);  // 00373B99 mov [0x0096C1D8], esi
    W32(0x96C1DCu, c.edi);  // 00373B9F mov [0x0096C1DC], edi
    W32(0x96C1E0u, c.edi);  // 00373BA5 mov [0x0096C1E0], edi
    W32(0x96C1E4u, c.edi);  // 00373BAB mov [0x0096C1E4], edi
    W32(0x96C1E8u, c.edi);  // 00373BB1 mov [0x0096C1E8], edi
    W32(0x96C1ECu, c.edi);  // 00373BB7 mov [0x0096C1EC], edi
    CallAt(c, 0x00292FE0, 0x00373BC2);  // 00373BBD call 0x00292FE0
    c.edx = 0x836A84u;  // 00373BC2 mov edx, 0x836A84
    W32(0x96C1F0u, c.eax);  // 00373BC7 mov [0x0096C1F0], eax
    W32(0x96C1F4u, 0x836A74u);  // 00373BCC mov dword ptr [0x0096C1F4], 0x836A74
    W32(0x96C1F8u, c.esi);  // 00373BD6 mov [0x0096C1F8], esi
    W32(0x96C1FCu, c.esi);  // 00373BDC mov [0x0096C1FC], esi
    W32(0x96C200u, c.esi);  // 00373BE2 mov [0x0096C200], esi
    W32(0x96C204u, c.esi);  // 00373BE8 mov [0x0096C204], esi
    W32(0x96C208u, c.esi);  // 00373BEE mov [0x0096C208], esi
    W32(0x96C20Cu, c.esi);  // 00373BF4 mov [0x0096C20C], esi
    W32(0x96C210u, c.edi);  // 00373BFA mov [0x0096C210], edi
    W32(0x96C214u, c.edi);  // 00373C00 mov [0x0096C214], edi
    W32(0x96C218u, c.edi);  // 00373C06 mov [0x0096C218], edi
    W32(0x96C21Cu, c.edi);  // 00373C0C mov [0x0096C21C], edi
    W32(0x96C220u, c.edi);  // 00373C12 mov [0x0096C220], edi
    CallAt(c, 0x00292FE0, 0x00373C1D);  // 00373C18 call 0x00292FE0
    c.edx = 0x836A94u;  // 00373C1D mov edx, 0x836A94
    W32(0x96C224u, c.eax);  // 00373C22 mov [0x0096C224], eax
    W32(0x96C228u, 0x836A84u);  // 00373C27 mov dword ptr [0x0096C228], 0x836A84
    W32(0x96C22Cu, c.esi);  // 00373C31 mov [0x0096C22C], esi
    W32(0x96C230u, c.esi);  // 00373C37 mov [0x0096C230], esi
    W32(0x96C234u, c.esi);  // 00373C3D mov [0x0096C234], esi
    W32(0x96C238u, c.esi);  // 00373C43 mov [0x0096C238], esi
    W32(0x96C23Cu, c.esi);  // 00373C49 mov [0x0096C23C], esi
    W32(0x96C240u, c.esi);  // 00373C4F mov [0x0096C240], esi
    W32(0x96C244u, c.edi);  // 00373C55 mov [0x0096C244], edi
    W32(0x96C248u, c.edi);  // 00373C5B mov [0x0096C248], edi
    W32(0x96C24Cu, c.edi);  // 00373C61 mov [0x0096C24C], edi
    W32(0x96C250u, c.edi);  // 00373C67 mov [0x0096C250], edi
    W32(0x96C254u, c.edi);  // 00373C6D mov [0x0096C254], edi
    CallAt(c, 0x00292FE0, 0x00373C78);  // 00373C73 call 0x00292FE0
    c.edx = 0x836AA4u;  // 00373C78 mov edx, 0x836AA4
    W32(0x96C258u, c.eax);  // 00373C7D mov [0x0096C258], eax
    W32(0x96C25Cu, 0x836A94u);  // 00373C82 mov dword ptr [0x0096C25C], 0x836A94
    W32(0x96C260u, c.esi);  // 00373C8C mov [0x0096C260], esi
    W32(0x96C264u, c.esi);  // 00373C92 mov [0x0096C264], esi
    W32(0x96C268u, c.esi);  // 00373C98 mov [0x0096C268], esi
    W32(0x96C26Cu, c.esi);  // 00373C9E mov [0x0096C26C], esi
    W32(0x96C270u, c.esi);  // 00373CA4 mov [0x0096C270], esi
    W32(0x96C274u, c.esi);  // 00373CAA mov [0x0096C274], esi
    W32(0x96C278u, c.edi);  // 00373CB0 mov [0x0096C278], edi
    W32(0x96C27Cu, c.edi);  // 00373CB6 mov [0x0096C27C], edi
    W32(0x96C280u, c.edi);  // 00373CBC mov [0x0096C280], edi
    W32(0x96C284u, c.edi);  // 00373CC2 mov [0x0096C284], edi
    W32(0x96C288u, c.edi);  // 00373CC8 mov [0x0096C288], edi
    CallAt(c, 0x00292FE0, 0x00373CD3);  // 00373CCE call 0x00292FE0
    W32(0x96C28Cu, c.eax);  // 00373CD3 mov [0x0096C28C], eax
    W32(0x96C290u, 0x836AA4u);  // 00373CD8 mov dword ptr [0x0096C290], 0x836AA4
    W32(0x96C294u, c.esi);  // 00373CE2 mov [0x0096C294], esi
    W32(0x96C298u, c.esi);  // 00373CE8 mov [0x0096C298], esi
    W32(0x96C29Cu, c.esi);  // 00373CEE mov [0x0096C29C], esi
    W32(0x96C2A0u, c.esi);  // 00373CF4 mov [0x0096C2A0], esi
    W32(0x96C2A4u, c.esi);  // 00373CFA mov [0x0096C2A4], esi
    c.edx = 0x836AB4u;  // 00373D00 mov edx, 0x836AB4
    W32(0x96C2A8u, c.esi);  // 00373D05 mov [0x0096C2A8], esi
    W32(0x96C2ACu, c.edi);  // 00373D0B mov [0x0096C2AC], edi
    W32(0x96C2B0u, c.edi);  // 00373D11 mov [0x0096C2B0], edi
    W32(0x96C2B4u, c.edi);  // 00373D17 mov [0x0096C2B4], edi
    W32(0x96C2B8u, c.edi);  // 00373D1D mov [0x0096C2B8], edi
    W32(0x96C2BCu, c.edi);  // 00373D23 mov [0x0096C2BC], edi
    CallAt(c, 0x00292FE0, 0x00373D2E);  // 00373D29 call 0x00292FE0
    c.edx = 0x836AC4u;  // 00373D2E mov edx, 0x836AC4
    W32(0x96C2C0u, c.eax);  // 00373D33 mov [0x0096C2C0], eax
    W32(0x96C2C4u, 0x836AB4u);  // 00373D38 mov dword ptr [0x0096C2C4], 0x836AB4
    W32(0x96C2C8u, c.esi);  // 00373D42 mov [0x0096C2C8], esi
    W32(0x96C2CCu, c.esi);  // 00373D48 mov [0x0096C2CC], esi
    W32(0x96C2D0u, c.esi);  // 00373D4E mov [0x0096C2D0], esi
    W32(0x96C2D4u, c.esi);  // 00373D54 mov [0x0096C2D4], esi
    W32(0x96C2D8u, c.esi);  // 00373D5A mov [0x0096C2D8], esi
    W32(0x96C2DCu, c.esi);  // 00373D60 mov [0x0096C2DC], esi
    W32(0x96C2E0u, c.edi);  // 00373D66 mov [0x0096C2E0], edi
    W32(0x96C2E4u, c.edi);  // 00373D6C mov [0x0096C2E4], edi
    W32(0x96C2E8u, c.edi);  // 00373D72 mov [0x0096C2E8], edi
    W32(0x96C2ECu, c.edi);  // 00373D78 mov [0x0096C2EC], edi
    W32(0x96C2F0u, c.edi);  // 00373D7E mov [0x0096C2F0], edi
    CallAt(c, 0x00292FE0, 0x00373D89);  // 00373D84 call 0x00292FE0
    c.edx = 0x836AD4u;  // 00373D89 mov edx, 0x836AD4
    W32(0x96C2F4u, c.eax);  // 00373D8E mov [0x0096C2F4], eax
    W32(0x96C2F8u, 0x836AC4u);  // 00373D93 mov dword ptr [0x0096C2F8], 0x836AC4
    W32(0x96C2FCu, c.esi);  // 00373D9D mov [0x0096C2FC], esi
    W32(0x96C300u, c.esi);  // 00373DA3 mov [0x0096C300], esi
    W32(0x96C304u, c.esi);  // 00373DA9 mov [0x0096C304], esi
    W32(0x96C308u, c.esi);  // 00373DAF mov [0x0096C308], esi
    W32(0x96C30Cu, c.esi);  // 00373DB5 mov [0x0096C30C], esi
    W32(0x96C310u, c.esi);  // 00373DBB mov [0x0096C310], esi
    W32(0x96C314u, c.edi);  // 00373DC1 mov [0x0096C314], edi
    W32(0x96C318u, c.edi);  // 00373DC7 mov [0x0096C318], edi
    W32(0x96C31Cu, c.edi);  // 00373DCD mov [0x0096C31C], edi
    W32(0x96C320u, c.edi);  // 00373DD3 mov [0x0096C320], edi
    W32(0x96C324u, c.edi);  // 00373DD9 mov [0x0096C324], edi
    CallAt(c, 0x00292FE0, 0x00373DE4);  // 00373DDF call 0x00292FE0
    c.edx = 0x836AE4u;  // 00373DE4 mov edx, 0x836AE4
    W32(0x96C328u, c.eax);  // 00373DE9 mov [0x0096C328], eax
    W32(0x96C32Cu, 0x836AD4u);  // 00373DEE mov dword ptr [0x0096C32C], 0x836AD4
    W32(0x96C330u, c.esi);  // 00373DF8 mov [0x0096C330], esi
    W32(0x96C334u, c.esi);  // 00373DFE mov [0x0096C334], esi
    W32(0x96C338u, c.esi);  // 00373E04 mov [0x0096C338], esi
    W32(0x96C33Cu, c.esi);  // 00373E0A mov [0x0096C33C], esi
    W32(0x96C340u, c.esi);  // 00373E10 mov [0x0096C340], esi
    W32(0x96C344u, c.esi);  // 00373E16 mov [0x0096C344], esi
    W32(0x96C348u, c.edi);  // 00373E1C mov [0x0096C348], edi
    W32(0x96C34Cu, c.edi);  // 00373E22 mov [0x0096C34C], edi
    W32(0x96C350u, c.edi);  // 00373E28 mov [0x0096C350], edi
    W32(0x96C354u, c.edi);  // 00373E2E mov [0x0096C354], edi
    W32(0x96C358u, c.edi);  // 00373E34 mov [0x0096C358], edi
    CallAt(c, 0x00292FE0, 0x00373E3F);  // 00373E3A call 0x00292FE0
    c.edx = 0x836AF4u;  // 00373E3F mov edx, 0x836AF4
    W32(0x96C35Cu, c.eax);  // 00373E44 mov [0x0096C35C], eax
    W32(0x96C360u, 0x836AE4u);  // 00373E49 mov dword ptr [0x0096C360], 0x836AE4
    W32(0x96C364u, c.esi);  // 00373E53 mov [0x0096C364], esi
    W32(0x96C368u, c.esi);  // 00373E59 mov [0x0096C368], esi
    W32(0x96C36Cu, c.esi);  // 00373E5F mov [0x0096C36C], esi
    W32(0x96C370u, c.esi);  // 00373E65 mov [0x0096C370], esi
    W32(0x96C374u, c.esi);  // 00373E6B mov [0x0096C374], esi
    W32(0x96C378u, c.esi);  // 00373E71 mov [0x0096C378], esi
    W32(0x96C37Cu, c.edi);  // 00373E77 mov [0x0096C37C], edi
    W32(0x96C380u, c.edi);  // 00373E7D mov [0x0096C380], edi
    W32(0x96C384u, c.edi);  // 00373E83 mov [0x0096C384], edi
    W32(0x96C388u, c.edi);  // 00373E89 mov [0x0096C388], edi
    W32(0x96C38Cu, c.edi);  // 00373E8F mov [0x0096C38C], edi
    CallAt(c, 0x00292FE0, 0x00373E9A);  // 00373E95 call 0x00292FE0
    W32(0x96C390u, c.eax);  // 00373E9A mov [0x0096C390], eax
    W32(0x96C394u, 0x836AF4u);  // 00373E9F mov dword ptr [0x0096C394], 0x836AF4
    W32(0x96C398u, c.esi);  // 00373EA9 mov [0x0096C398], esi
    W32(0x96C39Cu, c.esi);  // 00373EAF mov [0x0096C39C], esi
    W32(0x96C3A0u, c.esi);  // 00373EB5 mov [0x0096C3A0], esi
    W32(0x96C3A4u, c.esi);  // 00373EBB mov [0x0096C3A4], esi
    W32(0x96C3A8u, c.esi);  // 00373EC1 mov [0x0096C3A8], esi
    W32(0x96C3ACu, c.esi);  // 00373EC7 mov [0x0096C3AC], esi
    W32(0x96C3B0u, c.edi);  // 00373ECD mov [0x0096C3B0], edi
    W32(0x96C3B4u, c.edi);  // 00373ED3 mov [0x0096C3B4], edi
    W32(0x96C3B8u, c.edi);  // 00373ED9 mov [0x0096C3B8], edi
    W32(0x96C3BCu, c.edi);  // 00373EDF mov [0x0096C3BC], edi
    W32(0x96C3C0u, c.edi);  // 00373EE5 mov [0x0096C3C0], edi
    c.edx = 0x836B04u;  // 00373EEB mov edx, 0x836B04
    CallAt(c, 0x00292FE0, 0x00373EF5);  // 00373EF0 call 0x00292FE0
    c.edx = 0x836B14u;  // 00373EF5 mov edx, 0x836B14
    W32(0x96C3C4u, c.eax);  // 00373EFA mov [0x0096C3C4], eax
    W32(0x96C3C8u, 0x836B04u);  // 00373EFF mov dword ptr [0x0096C3C8], 0x836B04
    W32(0x96C3CCu, c.esi);  // 00373F09 mov [0x0096C3CC], esi
    W32(0x96C3D0u, c.esi);  // 00373F0F mov [0x0096C3D0], esi
    W32(0x96C3D4u, c.esi);  // 00373F15 mov [0x0096C3D4], esi
    W32(0x96C3D8u, c.esi);  // 00373F1B mov [0x0096C3D8], esi
    W32(0x96C3DCu, c.esi);  // 00373F21 mov [0x0096C3DC], esi
    W32(0x96C3E0u, c.esi);  // 00373F27 mov [0x0096C3E0], esi
    W32(0x96C3E4u, c.edi);  // 00373F2D mov [0x0096C3E4], edi
    W32(0x96C3E8u, c.edi);  // 00373F33 mov [0x0096C3E8], edi
    W32(0x96C3ECu, c.edi);  // 00373F39 mov [0x0096C3EC], edi
    W32(0x96C3F0u, c.edi);  // 00373F3F mov [0x0096C3F0], edi
    W32(0x96C3F4u, c.edi);  // 00373F45 mov [0x0096C3F4], edi
    CallAt(c, 0x00292FE0, 0x00373F50);  // 00373F4B call 0x00292FE0
    c.edx = 0x836B24u;  // 00373F50 mov edx, 0x836B24
    W32(0x96C3F8u, c.eax);  // 00373F55 mov [0x0096C3F8], eax
    W32(0x96C3FCu, 0x836B14u);  // 00373F5A mov dword ptr [0x0096C3FC], 0x836B14
    W32(0x96C400u, c.esi);  // 00373F64 mov [0x0096C400], esi
    W32(0x96C404u, c.esi);  // 00373F6A mov [0x0096C404], esi
    W32(0x96C408u, c.esi);  // 00373F70 mov [0x0096C408], esi
    W32(0x96C40Cu, c.esi);  // 00373F76 mov [0x0096C40C], esi
    W32(0x96C410u, c.esi);  // 00373F7C mov [0x0096C410], esi
    W32(0x96C414u, c.esi);  // 00373F82 mov [0x0096C414], esi
    W32(0x96C418u, c.edi);  // 00373F88 mov [0x0096C418], edi
    W32(0x96C41Cu, c.edi);  // 00373F8E mov [0x0096C41C], edi
    W32(0x96C420u, c.edi);  // 00373F94 mov [0x0096C420], edi
    W32(0x96C424u, c.edi);  // 00373F9A mov [0x0096C424], edi
    W32(0x96C428u, c.edi);  // 00373FA0 mov [0x0096C428], edi
    CallAt(c, 0x00292FE0, 0x00373FAB);  // 00373FA6 call 0x00292FE0
    c.edx = 0x836B34u;  // 00373FAB mov edx, 0x836B34
    W32(0x96C42Cu, c.eax);  // 00373FB0 mov [0x0096C42C], eax
    W32(0x96C430u, 0x836B24u);  // 00373FB5 mov dword ptr [0x0096C430], 0x836B24
    W32(0x96C434u, c.esi);  // 00373FBF mov [0x0096C434], esi
    W32(0x96C438u, c.esi);  // 00373FC5 mov [0x0096C438], esi
    W32(0x96C43Cu, c.esi);  // 00373FCB mov [0x0096C43C], esi
    W32(0x96C440u, c.esi);  // 00373FD1 mov [0x0096C440], esi
    W32(0x96C444u, c.esi);  // 00373FD7 mov [0x0096C444], esi
    W32(0x96C448u, c.esi);  // 00373FDD mov [0x0096C448], esi
    W32(0x96C44Cu, c.edi);  // 00373FE3 mov [0x0096C44C], edi
    W32(0x96C450u, c.edi);  // 00373FE9 mov [0x0096C450], edi
    W32(0x96C454u, c.edi);  // 00373FEF mov [0x0096C454], edi
    W32(0x96C458u, c.edi);  // 00373FF5 mov [0x0096C458], edi
    W32(0x96C45Cu, c.edi);  // 00373FFB mov [0x0096C45C], edi
    CallAt(c, 0x00292FE0, 0x00374006);  // 00374001 call 0x00292FE0
    c.edx = 0x836B44u;  // 00374006 mov edx, 0x836B44
    W32(0x96C460u, c.eax);  // 0037400B mov [0x0096C460], eax
    W32(0x96C464u, 0x836B34u);  // 00374010 mov dword ptr [0x0096C464], 0x836B34
    W32(0x96C468u, c.esi);  // 0037401A mov [0x0096C468], esi
    W32(0x96C46Cu, c.esi);  // 00374020 mov [0x0096C46C], esi
    W32(0x96C470u, c.esi);  // 00374026 mov [0x0096C470], esi
    W32(0x96C474u, c.esi);  // 0037402C mov [0x0096C474], esi
    W32(0x96C478u, c.esi);  // 00374032 mov [0x0096C478], esi
    W32(0x96C47Cu, c.esi);  // 00374038 mov [0x0096C47C], esi
    W32(0x96C480u, c.edi);  // 0037403E mov [0x0096C480], edi
    W32(0x96C484u, c.edi);  // 00374044 mov [0x0096C484], edi
    W32(0x96C488u, c.edi);  // 0037404A mov [0x0096C488], edi
    W32(0x96C48Cu, c.edi);  // 00374050 mov [0x0096C48C], edi
    W32(0x96C490u, c.edi);  // 00374056 mov [0x0096C490], edi
    CallAt(c, 0x00292FE0, 0x00374061);  // 0037405C call 0x00292FE0
    c.edx = 0x836B54u;  // 00374061 mov edx, 0x836B54
    W32(0x96C494u, c.eax);  // 00374066 mov [0x0096C494], eax
    W32(0x96C498u, 0x836B44u);  // 0037406B mov dword ptr [0x0096C498], 0x836B44
    W32(0x96C49Cu, c.esi);  // 00374075 mov [0x0096C49C], esi
    W32(0x96C4A0u, c.esi);  // 0037407B mov [0x0096C4A0], esi
    W32(0x96C4A4u, c.esi);  // 00374081 mov [0x0096C4A4], esi
    W32(0x96C4A8u, c.esi);  // 00374087 mov [0x0096C4A8], esi
    W32(0x96C4ACu, c.esi);  // 0037408D mov [0x0096C4AC], esi
    W32(0x96C4B0u, c.esi);  // 00374093 mov [0x0096C4B0], esi
    W32(0x96C4B4u, c.edi);  // 00374099 mov [0x0096C4B4], edi
    W32(0x96C4B8u, c.edi);  // 0037409F mov [0x0096C4B8], edi
    W32(0x96C4BCu, c.edi);  // 003740A5 mov [0x0096C4BC], edi
    W32(0x96C4C0u, c.edi);  // 003740AB mov [0x0096C4C0], edi
    W32(0x96C4C4u, c.edi);  // 003740B1 mov [0x0096C4C4], edi
    CallAt(c, 0x00292FE0, 0x003740BC);  // 003740B7 call 0x00292FE0
    W32(0x96C4C8u, c.eax);  // 003740BC mov [0x0096C4C8], eax
    W32(0x96C4CCu, 0x836B54u);  // 003740C1 mov dword ptr [0x0096C4CC], 0x836B54
    W32(0x96C4D0u, c.esi);  // 003740CB mov [0x0096C4D0], esi
    W32(0x96C4D4u, c.esi);  // 003740D1 mov [0x0096C4D4], esi
    c.edx = 0x836B64u;  // 003740D7 mov edx, 0x836B64
    W32(0x96C4D8u, c.esi);  // 003740DC mov [0x0096C4D8], esi
    W32(0x96C4DCu, c.esi);  // 003740E2 mov [0x0096C4DC], esi
    W32(0x96C4E0u, c.esi);  // 003740E8 mov [0x0096C4E0], esi
    W32(0x96C4E4u, c.esi);  // 003740EE mov [0x0096C4E4], esi
    W32(0x96C4E8u, c.edi);  // 003740F4 mov [0x0096C4E8], edi
    W32(0x96C4ECu, c.edi);  // 003740FA mov [0x0096C4EC], edi
    W32(0x96C4F0u, c.edi);  // 00374100 mov [0x0096C4F0], edi
    W32(0x96C4F4u, c.edi);  // 00374106 mov [0x0096C4F4], edi
    W32(0x96C4F8u, c.edi);  // 0037410C mov [0x0096C4F8], edi
    CallAt(c, 0x00292FE0, 0x00374117);  // 00374112 call 0x00292FE0
    c.edx = 0x836B74u;  // 00374117 mov edx, 0x836B74
    W32(0x96C4FCu, c.eax);  // 0037411C mov [0x0096C4FC], eax
    W32(0x96C500u, 0x836B64u);  // 00374121 mov dword ptr [0x0096C500], 0x836B64
    W32(0x96C504u, c.esi);  // 0037412B mov [0x0096C504], esi
    W32(0x96C508u, c.esi);  // 00374131 mov [0x0096C508], esi
    W32(0x96C50Cu, c.esi);  // 00374137 mov [0x0096C50C], esi
    W32(0x96C510u, c.esi);  // 0037413D mov [0x0096C510], esi
    W32(0x96C514u, c.esi);  // 00374143 mov [0x0096C514], esi
    W32(0x96C518u, c.esi);  // 00374149 mov [0x0096C518], esi
    W32(0x96C51Cu, c.edi);  // 0037414F mov [0x0096C51C], edi
    W32(0x96C520u, c.edi);  // 00374155 mov [0x0096C520], edi
    W32(0x96C524u, c.edi);  // 0037415B mov [0x0096C524], edi
    W32(0x96C528u, c.edi);  // 00374161 mov [0x0096C528], edi
    W32(0x96C52Cu, c.edi);  // 00374167 mov [0x0096C52C], edi
    CallAt(c, 0x00292FE0, 0x00374172);  // 0037416D call 0x00292FE0
    c.edx = 0x836B84u;  // 00374172 mov edx, 0x836B84
    W32(0x96C530u, c.eax);  // 00374177 mov [0x0096C530], eax
    W32(0x96C534u, 0x836B74u);  // 0037417C mov dword ptr [0x0096C534], 0x836B74
    W32(0x96C538u, c.esi);  // 00374186 mov [0x0096C538], esi
    W32(0x96C53Cu, c.esi);  // 0037418C mov [0x0096C53C], esi
    W32(0x96C540u, c.esi);  // 00374192 mov [0x0096C540], esi
    W32(0x96C544u, c.esi);  // 00374198 mov [0x0096C544], esi
    W32(0x96C548u, c.esi);  // 0037419E mov [0x0096C548], esi
    W32(0x96C54Cu, c.esi);  // 003741A4 mov [0x0096C54C], esi
    W32(0x96C550u, c.edi);  // 003741AA mov [0x0096C550], edi
    W32(0x96C554u, c.edi);  // 003741B0 mov [0x0096C554], edi
    W32(0x96C558u, c.edi);  // 003741B6 mov [0x0096C558], edi
    W32(0x96C55Cu, c.edi);  // 003741BC mov [0x0096C55C], edi
    W32(0x96C560u, c.edi);  // 003741C2 mov [0x0096C560], edi
    CallAt(c, 0x00292FE0, 0x003741CD);  // 003741C8 call 0x00292FE0
    c.edx = 0x836B94u;  // 003741CD mov edx, 0x836B94
    W32(0x96C564u, c.eax);  // 003741D2 mov [0x0096C564], eax
    W32(0x96C568u, 0x836B84u);  // 003741D7 mov dword ptr [0x0096C568], 0x836B84
    W32(0x96C56Cu, c.esi);  // 003741E1 mov [0x0096C56C], esi
    W32(0x96C570u, c.esi);  // 003741E7 mov [0x0096C570], esi
    W32(0x96C574u, c.esi);  // 003741ED mov [0x0096C574], esi
    W32(0x96C578u, c.esi);  // 003741F3 mov [0x0096C578], esi
    W32(0x96C57Cu, c.esi);  // 003741F9 mov [0x0096C57C], esi
    W32(0x96C580u, c.esi);  // 003741FF mov [0x0096C580], esi
    W32(0x96C584u, c.edi);  // 00374205 mov [0x0096C584], edi
    W32(0x96C588u, c.edi);  // 0037420B mov [0x0096C588], edi
    W32(0x96C58Cu, c.edi);  // 00374211 mov [0x0096C58C], edi
    W32(0x96C590u, c.edi);  // 00374217 mov [0x0096C590], edi
    W32(0x96C594u, c.edi);  // 0037421D mov [0x0096C594], edi
    CallAt(c, 0x00292FE0, 0x00374228);  // 00374223 call 0x00292FE0
    c.edx = 0x836BA4u;  // 00374228 mov edx, 0x836BA4
    W32(0x96C598u, c.eax);  // 0037422D mov [0x0096C598], eax
    W32(0x96C59Cu, 0x836B94u);  // 00374232 mov dword ptr [0x0096C59C], 0x836B94
    W32(0x96C5A0u, c.esi);  // 0037423C mov [0x0096C5A0], esi
    W32(0x96C5A4u, c.esi);  // 00374242 mov [0x0096C5A4], esi
    W32(0x96C5A8u, c.esi);  // 00374248 mov [0x0096C5A8], esi
    W32(0x96C5ACu, c.esi);  // 0037424E mov [0x0096C5AC], esi
    W32(0x96C5B0u, c.esi);  // 00374254 mov [0x0096C5B0], esi
    W32(0x96C5B4u, c.esi);  // 0037425A mov [0x0096C5B4], esi
    W32(0x96C5B8u, c.edi);  // 00374260 mov [0x0096C5B8], edi
    W32(0x96C5BCu, c.edi);  // 00374266 mov [0x0096C5BC], edi
    W32(0x96C5C0u, c.edi);  // 0037426C mov [0x0096C5C0], edi
    W32(0x96C5C4u, c.edi);  // 00374272 mov [0x0096C5C4], edi
    W32(0x96C5C8u, c.edi);  // 00374278 mov [0x0096C5C8], edi
    CallAt(c, 0x00292FE0, 0x00374283);  // 0037427E call 0x00292FE0
    W32(0x96C5CCu, c.eax);  // 00374283 mov [0x0096C5CC], eax
    W32(0x96C5D0u, 0x836BA4u);  // 00374288 mov dword ptr [0x0096C5D0], 0x836BA4
    W32(0x96C5D4u, c.esi);  // 00374292 mov [0x0096C5D4], esi
    W32(0x96C5D8u, c.esi);  // 00374298 mov [0x0096C5D8], esi
    W32(0x96C5DCu, c.esi);  // 0037429E mov [0x0096C5DC], esi
    W32(0x96C5E0u, c.esi);  // 003742A4 mov [0x0096C5E0], esi
    W32(0x96C5E4u, c.esi);  // 003742AA mov [0x0096C5E4], esi
    W32(0x96C5E8u, c.esi);  // 003742B0 mov [0x0096C5E8], esi
    W32(0x96C5ECu, c.edi);  // 003742B6 mov [0x0096C5EC], edi
    W32(0x96C5F0u, c.edi);  // 003742BC mov [0x0096C5F0], edi
    c.edx = 0x836BB4u;  // 003742C2 mov edx, 0x836BB4
    W32(0x96C5F4u, c.edi);  // 003742C7 mov [0x0096C5F4], edi
    W32(0x96C5F8u, c.edi);  // 003742CD mov [0x0096C5F8], edi
    W32(0x96C5FCu, c.edi);  // 003742D3 mov [0x0096C5FC], edi
    CallAt(c, 0x00292FE0, 0x003742DE);  // 003742D9 call 0x00292FE0
    c.edx = 0x836BC4u;  // 003742DE mov edx, 0x836BC4
    W32(0x96C600u, c.eax);  // 003742E3 mov [0x0096C600], eax
    W32(0x96C604u, 0x836BB4u);  // 003742E8 mov dword ptr [0x0096C604], 0x836BB4
    W32(0x96C608u, c.esi);  // 003742F2 mov [0x0096C608], esi
    W32(0x96C60Cu, c.esi);  // 003742F8 mov [0x0096C60C], esi
    W32(0x96C610u, c.esi);  // 003742FE mov [0x0096C610], esi
    W32(0x96C614u, c.esi);  // 00374304 mov [0x0096C614], esi
    W32(0x96C618u, c.esi);  // 0037430A mov [0x0096C618], esi
    W32(0x96C61Cu, c.esi);  // 00374310 mov [0x0096C61C], esi
    W32(0x96C620u, c.edi);  // 00374316 mov [0x0096C620], edi
    W32(0x96C624u, c.edi);  // 0037431C mov [0x0096C624], edi
    W32(0x96C628u, c.edi);  // 00374322 mov [0x0096C628], edi
    W32(0x96C62Cu, c.edi);  // 00374328 mov [0x0096C62C], edi
    W32(0x96C630u, c.edi);  // 0037432E mov [0x0096C630], edi
    CallAt(c, 0x00292FE0, 0x00374339);  // 00374334 call 0x00292FE0
    c.edx = 0x836BD4u;  // 00374339 mov edx, 0x836BD4
    W32(0x96C634u, c.eax);  // 0037433E mov [0x0096C634], eax
    W32(0x96C638u, 0x836BC4u);  // 00374343 mov dword ptr [0x0096C638], 0x836BC4
    W32(0x96C63Cu, c.esi);  // 0037434D mov [0x0096C63C], esi
    W32(0x96C640u, c.esi);  // 00374353 mov [0x0096C640], esi
    W32(0x96C644u, c.esi);  // 00374359 mov [0x0096C644], esi
    W32(0x96C648u, c.esi);  // 0037435F mov [0x0096C648], esi
    W32(0x96C64Cu, c.esi);  // 00374365 mov [0x0096C64C], esi
    W32(0x96C650u, c.esi);  // 0037436B mov [0x0096C650], esi
    W32(0x96C654u, c.edi);  // 00374371 mov [0x0096C654], edi
    W32(0x96C658u, c.edi);  // 00374377 mov [0x0096C658], edi
    W32(0x96C65Cu, c.edi);  // 0037437D mov [0x0096C65C], edi
    W32(0x96C660u, c.edi);  // 00374383 mov [0x0096C660], edi
    W32(0x96C664u, c.edi);  // 00374389 mov [0x0096C664], edi
    CallAt(c, 0x00292FE0, 0x00374394);  // 0037438F call 0x00292FE0
    c.edx = 0x836BE4u;  // 00374394 mov edx, 0x836BE4
    W32(0x96C668u, c.eax);  // 00374399 mov [0x0096C668], eax
    W32(0x96C66Cu, 0x836BD4u);  // 0037439E mov dword ptr [0x0096C66C], 0x836BD4
    W32(0x96C670u, c.esi);  // 003743A8 mov [0x0096C670], esi
    W32(0x96C674u, c.esi);  // 003743AE mov [0x0096C674], esi
    W32(0x96C678u, c.esi);  // 003743B4 mov [0x0096C678], esi
    W32(0x96C67Cu, c.esi);  // 003743BA mov [0x0096C67C], esi
    W32(0x96C680u, c.esi);  // 003743C0 mov [0x0096C680], esi
    W32(0x96C684u, c.esi);  // 003743C6 mov [0x0096C684], esi
    W32(0x96C688u, c.edi);  // 003743CC mov [0x0096C688], edi
    W32(0x96C68Cu, c.edi);  // 003743D2 mov [0x0096C68C], edi
    W32(0x96C690u, c.edi);  // 003743D8 mov [0x0096C690], edi
    W32(0x96C694u, c.edi);  // 003743DE mov [0x0096C694], edi
    W32(0x96C698u, c.edi);  // 003743E4 mov [0x0096C698], edi
    CallAt(c, 0x00292FE0, 0x003743EF);  // 003743EA call 0x00292FE0
    c.edx = 0x836BF4u;  // 003743EF mov edx, 0x836BF4
    W32(0x96C69Cu, c.eax);  // 003743F4 mov [0x0096C69C], eax
    W32(0x96C6A0u, 0x836BE4u);  // 003743F9 mov dword ptr [0x0096C6A0], 0x836BE4
    W32(0x96C6A4u, c.esi);  // 00374403 mov [0x0096C6A4], esi
    W32(0x96C6A8u, c.esi);  // 00374409 mov [0x0096C6A8], esi
    W32(0x96C6ACu, c.esi);  // 0037440F mov [0x0096C6AC], esi
    W32(0x96C6B0u, c.esi);  // 00374415 mov [0x0096C6B0], esi
    W32(0x96C6B4u, c.esi);  // 0037441B mov [0x0096C6B4], esi
    W32(0x96C6B8u, c.esi);  // 00374421 mov [0x0096C6B8], esi
    W32(0x96C6BCu, c.edi);  // 00374427 mov [0x0096C6BC], edi
    W32(0x96C6C0u, c.edi);  // 0037442D mov [0x0096C6C0], edi
    W32(0x96C6C4u, c.edi);  // 00374433 mov [0x0096C6C4], edi
    W32(0x96C6C8u, c.edi);  // 00374439 mov [0x0096C6C8], edi
    W32(0x96C6CCu, c.edi);  // 0037443F mov [0x0096C6CC], edi
    CallAt(c, 0x00292FE0, 0x0037444A);  // 00374445 call 0x00292FE0
    c.edx = 0x836C04u;  // 0037444A mov edx, 0x836C04
    W32(0x96C6D0u, c.eax);  // 0037444F mov [0x0096C6D0], eax
    W32(0x96C6D4u, 0x836BF4u);  // 00374454 mov dword ptr [0x0096C6D4], 0x836BF4
    W32(0x96C6D8u, c.esi);  // 0037445E mov [0x0096C6D8], esi
    W32(0x96C6DCu, c.esi);  // 00374464 mov [0x0096C6DC], esi
    W32(0x96C6E0u, c.esi);  // 0037446A mov [0x0096C6E0], esi
    W32(0x96C6E4u, c.esi);  // 00374470 mov [0x0096C6E4], esi
    W32(0x96C6E8u, c.esi);  // 00374476 mov [0x0096C6E8], esi
    W32(0x96C6ECu, c.esi);  // 0037447C mov [0x0096C6EC], esi
    W32(0x96C6F0u, c.edi);  // 00374482 mov [0x0096C6F0], edi
    W32(0x96C6F4u, c.edi);  // 00374488 mov [0x0096C6F4], edi
    W32(0x96C6F8u, c.edi);  // 0037448E mov [0x0096C6F8], edi
    W32(0x96C6FCu, c.edi);  // 00374494 mov [0x0096C6FC], edi
    W32(0x96C700u, c.edi);  // 0037449A mov [0x0096C700], edi
    CallAt(c, 0x00292FE0, 0x003744A5);  // 003744A0 call 0x00292FE0
    W32(0x96C704u, c.eax);  // 003744A5 mov [0x0096C704], eax
    c.edx = 0x836C14u;  // 003744AA mov edx, 0x836C14
    W32(0x96C708u, 0x836C04u);  // 003744AF mov dword ptr [0x0096C708], 0x836C04
    W32(0x96C70Cu, c.esi);  // 003744B9 mov [0x0096C70C], esi
    W32(0x96C710u, c.esi);  // 003744BF mov [0x0096C710], esi
    W32(0x96C714u, c.esi);  // 003744C5 mov [0x0096C714], esi
    W32(0x96C718u, c.esi);  // 003744CB mov [0x0096C718], esi
    W32(0x96C71Cu, c.esi);  // 003744D1 mov [0x0096C71C], esi
    W32(0x96C720u, c.esi);  // 003744D7 mov [0x0096C720], esi
    W32(0x96C724u, c.edi);  // 003744DD mov [0x0096C724], edi
    W32(0x96C728u, c.edi);  // 003744E3 mov [0x0096C728], edi
    W32(0x96C72Cu, c.edi);  // 003744E9 mov [0x0096C72C], edi
    W32(0x96C730u, c.edi);  // 003744EF mov [0x0096C730], edi
    W32(0x96C734u, c.edi);  // 003744F5 mov [0x0096C734], edi
    CallAt(c, 0x00292FE0, 0x00374500);  // 003744FB call 0x00292FE0
    c.edx = 0x836C24u;  // 00374500 mov edx, 0x836C24
    W32(0x96C738u, c.eax);  // 00374505 mov [0x0096C738], eax
    W32(0x96C73Cu, 0x836C14u);  // 0037450A mov dword ptr [0x0096C73C], 0x836C14
    W32(0x96C740u, c.esi);  // 00374514 mov [0x0096C740], esi
    W32(0x96C744u, c.esi);  // 0037451A mov [0x0096C744], esi
    W32(0x96C748u, c.esi);  // 00374520 mov [0x0096C748], esi
    W32(0x96C74Cu, c.esi);  // 00374526 mov [0x0096C74C], esi
    W32(0x96C750u, c.esi);  // 0037452C mov [0x0096C750], esi
    W32(0x96C754u, c.esi);  // 00374532 mov [0x0096C754], esi
    W32(0x96C758u, c.edi);  // 00374538 mov [0x0096C758], edi
    W32(0x96C75Cu, c.edi);  // 0037453E mov [0x0096C75C], edi
    W32(0x96C760u, c.edi);  // 00374544 mov [0x0096C760], edi
    W32(0x96C764u, c.edi);  // 0037454A mov [0x0096C764], edi
    W32(0x96C768u, c.edi);  // 00374550 mov [0x0096C768], edi
    CallAt(c, 0x00292FE0, 0x0037455B);  // 00374556 call 0x00292FE0
    c.edx = 0x836C34u;  // 0037455B mov edx, 0x836C34
    W32(0x96C76Cu, c.eax);  // 00374560 mov [0x0096C76C], eax
    W32(0x96C770u, 0x836C24u);  // 00374565 mov dword ptr [0x0096C770], 0x836C24
    W32(0x96C774u, c.esi);  // 0037456F mov [0x0096C774], esi
    W32(0x96C778u, c.esi);  // 00374575 mov [0x0096C778], esi
    W32(0x96C77Cu, c.esi);  // 0037457B mov [0x0096C77C], esi
    W32(0x96C780u, c.esi);  // 00374581 mov [0x0096C780], esi
    W32(0x96C784u, c.esi);  // 00374587 mov [0x0096C784], esi
    W32(0x96C788u, c.esi);  // 0037458D mov [0x0096C788], esi
    W32(0x96C78Cu, c.edi);  // 00374593 mov [0x0096C78C], edi
    W32(0x96C790u, c.edi);  // 00374599 mov [0x0096C790], edi
    W32(0x96C794u, c.edi);  // 0037459F mov [0x0096C794], edi
    W32(0x96C798u, c.edi);  // 003745A5 mov [0x0096C798], edi
    W32(0x96C79Cu, c.edi);  // 003745AB mov [0x0096C79C], edi
    CallAt(c, 0x00292FE0, 0x003745B6);  // 003745B1 call 0x00292FE0
    c.edx = 0x836C44u;  // 003745B6 mov edx, 0x836C44
    W32(0x96C7A0u, c.eax);  // 003745BB mov [0x0096C7A0], eax
    W32(0x96C7A4u, 0x836C34u);  // 003745C0 mov dword ptr [0x0096C7A4], 0x836C34
    W32(0x96C7A8u, c.esi);  // 003745CA mov [0x0096C7A8], esi
    W32(0x96C7ACu, c.esi);  // 003745D0 mov [0x0096C7AC], esi
    W32(0x96C7B0u, c.esi);  // 003745D6 mov [0x0096C7B0], esi
    W32(0x96C7B4u, c.esi);  // 003745DC mov [0x0096C7B4], esi
    W32(0x96C7B8u, c.esi);  // 003745E2 mov [0x0096C7B8], esi
    W32(0x96C7BCu, c.esi);  // 003745E8 mov [0x0096C7BC], esi
    W32(0x96C7C0u, c.edi);  // 003745EE mov [0x0096C7C0], edi
    W32(0x96C7C4u, c.edi);  // 003745F4 mov [0x0096C7C4], edi
    W32(0x96C7C8u, c.edi);  // 003745FA mov [0x0096C7C8], edi
    W32(0x96C7CCu, c.edi);  // 00374600 mov [0x0096C7CC], edi
    W32(0x96C7D0u, c.edi);  // 00374606 mov [0x0096C7D0], edi
    CallAt(c, 0x00292FE0, 0x00374611);  // 0037460C call 0x00292FE0
    c.edx = 0x836C54u;  // 00374611 mov edx, 0x836C54
    W32(0x96C7D4u, c.eax);  // 00374616 mov [0x0096C7D4], eax
    W32(0x96C7D8u, 0x836C44u);  // 0037461B mov dword ptr [0x0096C7D8], 0x836C44
    W32(0x96C7DCu, c.esi);  // 00374625 mov [0x0096C7DC], esi
    W32(0x96C7E0u, c.esi);  // 0037462B mov [0x0096C7E0], esi
    W32(0x96C7E4u, c.esi);  // 00374631 mov [0x0096C7E4], esi
    W32(0x96C7E8u, c.esi);  // 00374637 mov [0x0096C7E8], esi
    W32(0x96C7ECu, c.esi);  // 0037463D mov [0x0096C7EC], esi
    W32(0x96C7F0u, c.esi);  // 00374643 mov [0x0096C7F0], esi
    W32(0x96C7F4u, c.edi);  // 00374649 mov [0x0096C7F4], edi
    W32(0x96C7F8u, c.edi);  // 0037464F mov [0x0096C7F8], edi
    W32(0x96C7FCu, c.edi);  // 00374655 mov [0x0096C7FC], edi
    W32(0x96C800u, c.edi);  // 0037465B mov [0x0096C800], edi
    W32(0x96C804u, c.edi);  // 00374661 mov [0x0096C804], edi
    CallAt(c, 0x00292FE0, 0x0037466C);  // 00374667 call 0x00292FE0
    W32(0x96C808u, c.eax);  // 0037466C mov [0x0096C808], eax
    W32(0x96C80Cu, 0x836C54u);  // 00374671 mov dword ptr [0x0096C80C], 0x836C54
    W32(0x96C810u, c.esi);  // 0037467B mov [0x0096C810], esi
    W32(0x96C814u, c.esi);  // 00374681 mov [0x0096C814], esi
    W32(0x96C818u, c.esi);  // 00374687 mov [0x0096C818], esi
    W32(0x96C81Cu, c.esi);  // 0037468D mov [0x0096C81C], esi
    W32(0x96C820u, c.esi);  // 00374693 mov [0x0096C820], esi
    c.edx = 0x836C64u;  // 00374699 mov edx, 0x836C64
    W32(0x96C824u, c.esi);  // 0037469E mov [0x0096C824], esi
    W32(0x96C828u, c.edi);  // 003746A4 mov [0x0096C828], edi
    W32(0x96C82Cu, c.edi);  // 003746AA mov [0x0096C82C], edi
    W32(0x96C830u, c.edi);  // 003746B0 mov [0x0096C830], edi
    W32(0x96C834u, c.edi);  // 003746B6 mov [0x0096C834], edi
    W32(0x96C838u, c.edi);  // 003746BC mov [0x0096C838], edi
    CallAt(c, 0x00292FE0, 0x003746C7);  // 003746C2 call 0x00292FE0
    c.edx = 0x836C74u;  // 003746C7 mov edx, 0x836C74
    W32(0x96C83Cu, c.eax);  // 003746CC mov [0x0096C83C], eax
    W32(0x96C840u, 0x836C64u);  // 003746D1 mov dword ptr [0x0096C840], 0x836C64
    W32(0x96C844u, c.esi);  // 003746DB mov [0x0096C844], esi
    W32(0x96C848u, c.esi);  // 003746E1 mov [0x0096C848], esi
    W32(0x96C84Cu, c.esi);  // 003746E7 mov [0x0096C84C], esi
    W32(0x96C850u, c.esi);  // 003746ED mov [0x0096C850], esi
    W32(0x96C854u, c.esi);  // 003746F3 mov [0x0096C854], esi
    W32(0x96C858u, c.esi);  // 003746F9 mov [0x0096C858], esi
    W32(0x96C85Cu, c.edi);  // 003746FF mov [0x0096C85C], edi
    W32(0x96C860u, c.edi);  // 00374705 mov [0x0096C860], edi
    W32(0x96C864u, c.edi);  // 0037470B mov [0x0096C864], edi
    W32(0x96C868u, c.edi);  // 00374711 mov [0x0096C868], edi
    W32(0x96C86Cu, c.edi);  // 00374717 mov [0x0096C86C], edi
    CallAt(c, 0x00292FE0, 0x00374722);  // 0037471D call 0x00292FE0
    c.edx = 0x836C84u;  // 00374722 mov edx, 0x836C84
    W32(0x96C870u, c.eax);  // 00374727 mov [0x0096C870], eax
    W32(0x96C874u, 0x836C74u);  // 0037472C mov dword ptr [0x0096C874], 0x836C74
    W32(0x96C878u, c.esi);  // 00374736 mov [0x0096C878], esi
    W32(0x96C87Cu, c.esi);  // 0037473C mov [0x0096C87C], esi
    W32(0x96C880u, c.esi);  // 00374742 mov [0x0096C880], esi
    W32(0x96C884u, c.esi);  // 00374748 mov [0x0096C884], esi
    W32(0x96C888u, c.esi);  // 0037474E mov [0x0096C888], esi
    W32(0x96C88Cu, c.esi);  // 00374754 mov [0x0096C88C], esi
    W32(0x96C890u, c.edi);  // 0037475A mov [0x0096C890], edi
    W32(0x96C894u, c.edi);  // 00374760 mov [0x0096C894], edi
    W32(0x96C898u, c.edi);  // 00374766 mov [0x0096C898], edi
    W32(0x96C89Cu, c.edi);  // 0037476C mov [0x0096C89C], edi
    W32(0x96C8A0u, c.edi);  // 00374772 mov [0x0096C8A0], edi
    CallAt(c, 0x00292FE0, 0x0037477D);  // 00374778 call 0x00292FE0
    c.edx = 0x836C94u;  // 0037477D mov edx, 0x836C94
    W32(0x96C8A4u, c.eax);  // 00374782 mov [0x0096C8A4], eax
    W32(0x96C8A8u, 0x836C84u);  // 00374787 mov dword ptr [0x0096C8A8], 0x836C84
    W32(0x96C8ACu, c.esi);  // 00374791 mov [0x0096C8AC], esi
    W32(0x96C8B0u, c.esi);  // 00374797 mov [0x0096C8B0], esi
    W32(0x96C8B4u, c.esi);  // 0037479D mov [0x0096C8B4], esi
    W32(0x96C8B8u, c.esi);  // 003747A3 mov [0x0096C8B8], esi
    W32(0x96C8BCu, c.esi);  // 003747A9 mov [0x0096C8BC], esi
    W32(0x96C8C0u, c.esi);  // 003747AF mov [0x0096C8C0], esi
    W32(0x96C8C4u, c.edi);  // 003747B5 mov [0x0096C8C4], edi
    W32(0x96C8C8u, c.edi);  // 003747BB mov [0x0096C8C8], edi
    W32(0x96C8CCu, c.edi);  // 003747C1 mov [0x0096C8CC], edi
    W32(0x96C8D0u, c.edi);  // 003747C7 mov [0x0096C8D0], edi
    W32(0x96C8D4u, c.edi);  // 003747CD mov [0x0096C8D4], edi
    CallAt(c, 0x00292FE0, 0x003747D8);  // 003747D3 call 0x00292FE0
    c.edx = 0x836CA4u;  // 003747D8 mov edx, 0x836CA4
    W32(0x96C8D8u, c.eax);  // 003747DD mov [0x0096C8D8], eax
    W32(0x96C8DCu, 0x836C94u);  // 003747E2 mov dword ptr [0x0096C8DC], 0x836C94
    W32(0x96C8E0u, c.esi);  // 003747EC mov [0x0096C8E0], esi
    W32(0x96C8E4u, c.esi);  // 003747F2 mov [0x0096C8E4], esi
    W32(0x96C8E8u, c.esi);  // 003747F8 mov [0x0096C8E8], esi
    W32(0x96C8ECu, c.esi);  // 003747FE mov [0x0096C8EC], esi
    W32(0x96C8F0u, c.esi);  // 00374804 mov [0x0096C8F0], esi
    W32(0x96C8F4u, c.esi);  // 0037480A mov [0x0096C8F4], esi
    W32(0x96C8F8u, c.edi);  // 00374810 mov [0x0096C8F8], edi
    W32(0x96C8FCu, c.edi);  // 00374816 mov [0x0096C8FC], edi
    W32(0x96C900u, c.edi);  // 0037481C mov [0x0096C900], edi
    W32(0x96C904u, c.edi);  // 00374822 mov [0x0096C904], edi
    W32(0x96C908u, c.edi);  // 00374828 mov [0x0096C908], edi
    CallAt(c, 0x00292FE0, 0x00374833);  // 0037482E call 0x00292FE0
    W32(0x96C90Cu, c.eax);  // 00374833 mov [0x0096C90C], eax
    W32(0x96C910u, 0x836CA4u);  // 00374838 mov dword ptr [0x0096C910], 0x836CA4
    W32(0x96C914u, c.esi);  // 00374842 mov [0x0096C914], esi
    W32(0x96C918u, c.esi);  // 00374848 mov [0x0096C918], esi
    W32(0x96C91Cu, c.esi);  // 0037484E mov [0x0096C91C], esi
    W32(0x96C920u, c.esi);  // 00374854 mov [0x0096C920], esi
    W32(0x96C924u, c.esi);  // 0037485A mov [0x0096C924], esi
    W32(0x96C928u, c.esi);  // 00374860 mov [0x0096C928], esi
    W32(0x96C92Cu, c.edi);  // 00374866 mov [0x0096C92C], edi
    W32(0x96C930u, c.edi);  // 0037486C mov [0x0096C930], edi
    W32(0x96C934u, c.edi);  // 00374872 mov [0x0096C934], edi
    W32(0x96C938u, c.edi);  // 00374878 mov [0x0096C938], edi
    W32(0x96C93Cu, c.edi);  // 0037487E mov [0x0096C93C], edi
    c.edx = 0x836CB4u;  // 00374884 mov edx, 0x836CB4
    CallAt(c, 0x00292FE0, 0x0037488E);  // 00374889 call 0x00292FE0
    c.edx = 0x836CC4u;  // 0037488E mov edx, 0x836CC4
    W32(0x96C940u, c.eax);  // 00374893 mov [0x0096C940], eax
    W32(0x96C944u, 0x836CB4u);  // 00374898 mov dword ptr [0x0096C944], 0x836CB4
    W32(0x96C948u, c.esi);  // 003748A2 mov [0x0096C948], esi
    W32(0x96C94Cu, c.esi);  // 003748A8 mov [0x0096C94C], esi
    W32(0x96C950u, c.esi);  // 003748AE mov [0x0096C950], esi
    W32(0x96C954u, c.esi);  // 003748B4 mov [0x0096C954], esi
    W32(0x96C958u, c.esi);  // 003748BA mov [0x0096C958], esi
    W32(0x96C95Cu, c.esi);  // 003748C0 mov [0x0096C95C], esi
    W32(0x96C960u, c.edi);  // 003748C6 mov [0x0096C960], edi
    W32(0x96C964u, c.edi);  // 003748CC mov [0x0096C964], edi
    W32(0x96C968u, c.edi);  // 003748D2 mov [0x0096C968], edi
    W32(0x96C96Cu, c.edi);  // 003748D8 mov [0x0096C96C], edi
    W32(0x96C970u, c.edi);  // 003748DE mov [0x0096C970], edi
    CallAt(c, 0x00292FE0, 0x003748E9);  // 003748E4 call 0x00292FE0
    c.edx = 0x836CD4u;  // 003748E9 mov edx, 0x836CD4
    W32(0x96C974u, c.eax);  // 003748EE mov [0x0096C974], eax
    W32(0x96C978u, 0x836CC4u);  // 003748F3 mov dword ptr [0x0096C978], 0x836CC4
    W32(0x96C97Cu, c.esi);  // 003748FD mov [0x0096C97C], esi
    W32(0x96C980u, c.esi);  // 00374903 mov [0x0096C980], esi
    W32(0x96C984u, c.esi);  // 00374909 mov [0x0096C984], esi
    W32(0x96C988u, c.esi);  // 0037490F mov [0x0096C988], esi
    W32(0x96C98Cu, c.esi);  // 00374915 mov [0x0096C98C], esi
    W32(0x96C990u, c.esi);  // 0037491B mov [0x0096C990], esi
    W32(0x96C994u, c.edi);  // 00374921 mov [0x0096C994], edi
    W32(0x96C998u, c.edi);  // 00374927 mov [0x0096C998], edi
    W32(0x96C99Cu, c.edi);  // 0037492D mov [0x0096C99C], edi
    W32(0x96C9A0u, c.edi);  // 00374933 mov [0x0096C9A0], edi
    W32(0x96C9A4u, c.edi);  // 00374939 mov [0x0096C9A4], edi
    CallAt(c, 0x00292FE0, 0x00374944);  // 0037493F call 0x00292FE0
    c.edx = 0x836CE4u;  // 00374944 mov edx, 0x836CE4
    W32(0x96C9A8u, c.eax);  // 00374949 mov [0x0096C9A8], eax
    W32(0x96C9ACu, 0x836CD4u);  // 0037494E mov dword ptr [0x0096C9AC], 0x836CD4
    W32(0x96C9B0u, c.esi);  // 00374958 mov [0x0096C9B0], esi
    W32(0x96C9B4u, c.esi);  // 0037495E mov [0x0096C9B4], esi
    W32(0x96C9B8u, c.esi);  // 00374964 mov [0x0096C9B8], esi
    W32(0x96C9BCu, c.esi);  // 0037496A mov [0x0096C9BC], esi
    W32(0x96C9C0u, c.esi);  // 00374970 mov [0x0096C9C0], esi
    W32(0x96C9C4u, c.esi);  // 00374976 mov [0x0096C9C4], esi
    W32(0x96C9C8u, c.edi);  // 0037497C mov [0x0096C9C8], edi
    W32(0x96C9CCu, c.edi);  // 00374982 mov [0x0096C9CC], edi
    W32(0x96C9D0u, c.edi);  // 00374988 mov [0x0096C9D0], edi
    W32(0x96C9D4u, c.edi);  // 0037498E mov [0x0096C9D4], edi
    W32(0x96C9D8u, c.edi);  // 00374994 mov [0x0096C9D8], edi
    CallAt(c, 0x00292FE0, 0x0037499F);  // 0037499A call 0x00292FE0
    c.edx = 0x836CF4u;  // 0037499F mov edx, 0x836CF4
    W32(0x96C9DCu, c.eax);  // 003749A4 mov [0x0096C9DC], eax
    W32(0x96C9E0u, 0x836CE4u);  // 003749A9 mov dword ptr [0x0096C9E0], 0x836CE4
    W32(0x96C9E4u, c.esi);  // 003749B3 mov [0x0096C9E4], esi
    W32(0x96C9E8u, c.esi);  // 003749B9 mov [0x0096C9E8], esi
    W32(0x96C9ECu, c.esi);  // 003749BF mov [0x0096C9EC], esi
    W32(0x96C9F0u, c.esi);  // 003749C5 mov [0x0096C9F0], esi
    W32(0x96C9F4u, c.esi);  // 003749CB mov [0x0096C9F4], esi
    W32(0x96C9F8u, c.esi);  // 003749D1 mov [0x0096C9F8], esi
    W32(0x96C9FCu, c.edi);  // 003749D7 mov [0x0096C9FC], edi
    W32(0x96CA00u, c.edi);  // 003749DD mov [0x0096CA00], edi
    W32(0x96CA04u, c.edi);  // 003749E3 mov [0x0096CA04], edi
    W32(0x96CA08u, c.edi);  // 003749E9 mov [0x0096CA08], edi
    W32(0x96CA0Cu, c.edi);  // 003749EF mov [0x0096CA0C], edi
    CallAt(c, 0x00292FE0, 0x003749FA);  // 003749F5 call 0x00292FE0
    c.edx = 0x836D04u;  // 003749FA mov edx, 0x836D04
    W32(0x96CA10u, c.eax);  // 003749FF mov [0x0096CA10], eax
    W32(0x96CA14u, 0x836CF4u);  // 00374A04 mov dword ptr [0x0096CA14], 0x836CF4
    W32(0x96CA18u, c.esi);  // 00374A0E mov [0x0096CA18], esi
    W32(0x96CA1Cu, c.esi);  // 00374A14 mov [0x0096CA1C], esi
    W32(0x96CA20u, c.esi);  // 00374A1A mov [0x0096CA20], esi
    W32(0x96CA24u, c.esi);  // 00374A20 mov [0x0096CA24], esi
    W32(0x96CA28u, c.esi);  // 00374A26 mov [0x0096CA28], esi
    W32(0x96CA2Cu, c.esi);  // 00374A2C mov [0x0096CA2C], esi
    W32(0x96CA30u, c.edi);  // 00374A32 mov [0x0096CA30], edi
    W32(0x96CA34u, c.edi);  // 00374A38 mov [0x0096CA34], edi
    W32(0x96CA38u, c.edi);  // 00374A3E mov [0x0096CA38], edi
    W32(0x96CA3Cu, c.edi);  // 00374A44 mov [0x0096CA3C], edi
    W32(0x96CA40u, c.edi);  // 00374A4A mov [0x0096CA40], edi
    CallAt(c, 0x00292FE0, 0x00374A55);  // 00374A50 call 0x00292FE0
    W32(0x96CA44u, c.eax);  // 00374A55 mov [0x0096CA44], eax
    W32(0x96CA48u, 0x836D04u);  // 00374A5A mov dword ptr [0x0096CA48], 0x836D04
    W32(0x96CA4Cu, c.esi);  // 00374A64 mov [0x0096CA4C], esi
    W32(0x96CA50u, c.esi);  // 00374A6A mov [0x0096CA50], esi
    c.edx = 0x836D14u;  // 00374A70 mov edx, 0x836D14
    W32(0x96CA54u, c.esi);  // 00374A75 mov [0x0096CA54], esi
    W32(0x96CA58u, c.esi);  // 00374A7B mov [0x0096CA58], esi
    W32(0x96CA5Cu, c.esi);  // 00374A81 mov [0x0096CA5C], esi
    W32(0x96CA60u, c.esi);  // 00374A87 mov [0x0096CA60], esi
    W32(0x96CA64u, c.edi);  // 00374A8D mov [0x0096CA64], edi
    W32(0x96CA68u, c.edi);  // 00374A93 mov [0x0096CA68], edi
    W32(0x96CA6Cu, c.edi);  // 00374A99 mov [0x0096CA6C], edi
    W32(0x96CA70u, c.edi);  // 00374A9F mov [0x0096CA70], edi
    W32(0x96CA74u, c.edi);  // 00374AA5 mov [0x0096CA74], edi
    CallAt(c, 0x00292FE0, 0x00374AB0);  // 00374AAB call 0x00292FE0
    c.edx = 0x836D24u;  // 00374AB0 mov edx, 0x836D24
    W32(0x96CA78u, c.eax);  // 00374AB5 mov [0x0096CA78], eax
    W32(0x96CA7Cu, 0x836D14u);  // 00374ABA mov dword ptr [0x0096CA7C], 0x836D14
    W32(0x96CA80u, c.esi);  // 00374AC4 mov [0x0096CA80], esi
    W32(0x96CA84u, c.esi);  // 00374ACA mov [0x0096CA84], esi
    W32(0x96CA88u, c.esi);  // 00374AD0 mov [0x0096CA88], esi
    W32(0x96CA8Cu, c.esi);  // 00374AD6 mov [0x0096CA8C], esi
    W32(0x96CA90u, c.esi);  // 00374ADC mov [0x0096CA90], esi
    W32(0x96CA94u, c.esi);  // 00374AE2 mov [0x0096CA94], esi
    W32(0x96CA98u, c.edi);  // 00374AE8 mov [0x0096CA98], edi
    W32(0x96CA9Cu, c.edi);  // 00374AEE mov [0x0096CA9C], edi
    W32(0x96CAA0u, c.edi);  // 00374AF4 mov [0x0096CAA0], edi
    W32(0x96CAA4u, c.edi);  // 00374AFA mov [0x0096CAA4], edi
    W32(0x96CAA8u, c.edi);  // 00374B00 mov [0x0096CAA8], edi
    CallAt(c, 0x00292FE0, 0x00374B0B);  // 00374B06 call 0x00292FE0
    c.edx = 0x836D34u;  // 00374B0B mov edx, 0x836D34
    W32(0x96CAACu, c.eax);  // 00374B10 mov [0x0096CAAC], eax
    W32(0x96CAB0u, 0x836D24u);  // 00374B15 mov dword ptr [0x0096CAB0], 0x836D24
    W32(0x96CAB4u, c.esi);  // 00374B1F mov [0x0096CAB4], esi
    W32(0x96CAB8u, c.esi);  // 00374B25 mov [0x0096CAB8], esi
    W32(0x96CABCu, c.esi);  // 00374B2B mov [0x0096CABC], esi
    W32(0x96CAC0u, c.esi);  // 00374B31 mov [0x0096CAC0], esi
    W32(0x96CAC4u, c.esi);  // 00374B37 mov [0x0096CAC4], esi
    W32(0x96CAC8u, c.esi);  // 00374B3D mov [0x0096CAC8], esi
    W32(0x96CACCu, c.edi);  // 00374B43 mov [0x0096CACC], edi
    W32(0x96CAD0u, c.edi);  // 00374B49 mov [0x0096CAD0], edi
    W32(0x96CAD4u, c.edi);  // 00374B4F mov [0x0096CAD4], edi
    W32(0x96CAD8u, c.edi);  // 00374B55 mov [0x0096CAD8], edi
    W32(0x96CADCu, c.edi);  // 00374B5B mov [0x0096CADC], edi
    CallAt(c, 0x00292FE0, 0x00374B66);  // 00374B61 call 0x00292FE0
    c.edx = 0x836D44u;  // 00374B66 mov edx, 0x836D44
    W32(0x96CAE0u, c.eax);  // 00374B6B mov [0x0096CAE0], eax
    W32(0x96CAE4u, 0x836D34u);  // 00374B70 mov dword ptr [0x0096CAE4], 0x836D34
    W32(0x96CAE8u, c.esi);  // 00374B7A mov [0x0096CAE8], esi
    W32(0x96CAECu, c.esi);  // 00374B80 mov [0x0096CAEC], esi
    W32(0x96CAF0u, c.esi);  // 00374B86 mov [0x0096CAF0], esi
    W32(0x96CAF4u, c.esi);  // 00374B8C mov [0x0096CAF4], esi
    W32(0x96CAF8u, c.esi);  // 00374B92 mov [0x0096CAF8], esi
    W32(0x96CAFCu, c.esi);  // 00374B98 mov [0x0096CAFC], esi
    W32(0x96CB00u, c.edi);  // 00374B9E mov [0x0096CB00], edi
    W32(0x96CB04u, c.edi);  // 00374BA4 mov [0x0096CB04], edi
    W32(0x96CB08u, c.edi);  // 00374BAA mov [0x0096CB08], edi
    W32(0x96CB0Cu, c.edi);  // 00374BB0 mov [0x0096CB0C], edi
    W32(0x96CB10u, c.edi);  // 00374BB6 mov [0x0096CB10], edi
    CallAt(c, 0x00292FE0, 0x00374BC1);  // 00374BBC call 0x00292FE0
    c.edx = 0x836D54u;  // 00374BC1 mov edx, 0x836D54
    W32(0x96CB14u, c.eax);  // 00374BC6 mov [0x0096CB14], eax
    W32(0x96CB18u, 0x836D44u);  // 00374BCB mov dword ptr [0x0096CB18], 0x836D44
    W32(0x96CB1Cu, c.esi);  // 00374BD5 mov [0x0096CB1C], esi
    W32(0x96CB20u, c.esi);  // 00374BDB mov [0x0096CB20], esi
    W32(0x96CB24u, c.esi);  // 00374BE1 mov [0x0096CB24], esi
    W32(0x96CB28u, c.esi);  // 00374BE7 mov [0x0096CB28], esi
    W32(0x96CB2Cu, c.esi);  // 00374BED mov [0x0096CB2C], esi
    W32(0x96CB30u, c.esi);  // 00374BF3 mov [0x0096CB30], esi
    W32(0x96CB34u, c.edi);  // 00374BF9 mov [0x0096CB34], edi
    W32(0x96CB38u, c.edi);  // 00374BFF mov [0x0096CB38], edi
    W32(0x96CB3Cu, c.edi);  // 00374C05 mov [0x0096CB3C], edi
    W32(0x96CB40u, c.edi);  // 00374C0B mov [0x0096CB40], edi
    W32(0x96CB44u, c.edi);  // 00374C11 mov [0x0096CB44], edi
    CallAt(c, 0x00292FE0, 0x00374C1C);  // 00374C17 call 0x00292FE0
    W32(0x96CB48u, c.eax);  // 00374C1C mov [0x0096CB48], eax
    W32(0x96CB4Cu, 0x836D54u);  // 00374C21 mov dword ptr [0x0096CB4C], 0x836D54
    W32(0x96CB50u, c.esi);  // 00374C2B mov [0x0096CB50], esi
    W32(0x96CB54u, c.esi);  // 00374C31 mov [0x0096CB54], esi
    W32(0x96CB58u, c.esi);  // 00374C37 mov [0x0096CB58], esi
    W32(0x96CB5Cu, c.esi);  // 00374C3D mov [0x0096CB5C], esi
    W32(0x96CB60u, c.esi);  // 00374C43 mov [0x0096CB60], esi
    W32(0x96CB64u, c.esi);  // 00374C49 mov [0x0096CB64], esi
    W32(0x96CB68u, c.edi);  // 00374C4F mov [0x0096CB68], edi
    W32(0x96CB6Cu, c.edi);  // 00374C55 mov [0x0096CB6C], edi
    c.edx = 0x836D64u;  // 00374C5B mov edx, 0x836D64
    W32(0x96CB70u, c.edi);  // 00374C60 mov [0x0096CB70], edi
    W32(0x96CB74u, c.edi);  // 00374C66 mov [0x0096CB74], edi
    W32(0x96CB78u, c.edi);  // 00374C6C mov [0x0096CB78], edi
    CallAt(c, 0x00292FE0, 0x00374C77);  // 00374C72 call 0x00292FE0
    c.edx = 0x836D74u;  // 00374C77 mov edx, 0x836D74
    W32(0x96CB7Cu, c.eax);  // 00374C7C mov [0x0096CB7C], eax
    W32(0x96CB80u, 0x836D64u);  // 00374C81 mov dword ptr [0x0096CB80], 0x836D64
    W32(0x96CB84u, c.esi);  // 00374C8B mov [0x0096CB84], esi
    W32(0x96CB88u, c.esi);  // 00374C91 mov [0x0096CB88], esi
    W32(0x96CB8Cu, c.esi);  // 00374C97 mov [0x0096CB8C], esi
    W32(0x96CB90u, c.esi);  // 00374C9D mov [0x0096CB90], esi
    W32(0x96CB94u, c.esi);  // 00374CA3 mov [0x0096CB94], esi
    W32(0x96CB98u, c.esi);  // 00374CA9 mov [0x0096CB98], esi
    W32(0x96CB9Cu, c.edi);  // 00374CAF mov [0x0096CB9C], edi
    W32(0x96CBA0u, c.edi);  // 00374CB5 mov [0x0096CBA0], edi
    W32(0x96CBA4u, c.edi);  // 00374CBB mov [0x0096CBA4], edi
    W32(0x96CBA8u, c.edi);  // 00374CC1 mov [0x0096CBA8], edi
    W32(0x96CBACu, c.edi);  // 00374CC7 mov [0x0096CBAC], edi
    CallAt(c, 0x00292FE0, 0x00374CD2);  // 00374CCD call 0x00292FE0
    c.edx = 0x836D84u;  // 00374CD2 mov edx, 0x836D84
    W32(0x96CBB0u, c.eax);  // 00374CD7 mov [0x0096CBB0], eax
    W32(0x96CBB4u, 0x836D74u);  // 00374CDC mov dword ptr [0x0096CBB4], 0x836D74
    W32(0x96CBB8u, c.esi);  // 00374CE6 mov [0x0096CBB8], esi
    W32(0x96CBBCu, c.esi);  // 00374CEC mov [0x0096CBBC], esi
    W32(0x96CBC0u, c.esi);  // 00374CF2 mov [0x0096CBC0], esi
    W32(0x96CBC4u, c.esi);  // 00374CF8 mov [0x0096CBC4], esi
    W32(0x96CBC8u, c.esi);  // 00374CFE mov [0x0096CBC8], esi
    W32(0x96CBCCu, c.esi);  // 00374D04 mov [0x0096CBCC], esi
    W32(0x96CBD0u, c.edi);  // 00374D0A mov [0x0096CBD0], edi
    W32(0x96CBD4u, c.edi);  // 00374D10 mov [0x0096CBD4], edi
    W32(0x96CBD8u, c.edi);  // 00374D16 mov [0x0096CBD8], edi
    W32(0x96CBDCu, c.edi);  // 00374D1C mov [0x0096CBDC], edi
    W32(0x96CBE0u, c.edi);  // 00374D22 mov [0x0096CBE0], edi
    CallAt(c, 0x00292FE0, 0x00374D2D);  // 00374D28 call 0x00292FE0
    c.edx = 0x836D94u;  // 00374D2D mov edx, 0x836D94
    W32(0x96CBE4u, c.eax);  // 00374D32 mov [0x0096CBE4], eax
    W32(0x96CBE8u, 0x836D84u);  // 00374D37 mov dword ptr [0x0096CBE8], 0x836D84
    W32(0x96CBECu, c.esi);  // 00374D41 mov [0x0096CBEC], esi
    W32(0x96CBF0u, c.esi);  // 00374D47 mov [0x0096CBF0], esi
    W32(0x96CBF4u, c.esi);  // 00374D4D mov [0x0096CBF4], esi
    W32(0x96CBF8u, c.esi);  // 00374D53 mov [0x0096CBF8], esi
    W32(0x96CBFCu, c.esi);  // 00374D59 mov [0x0096CBFC], esi
    W32(0x96CC00u, c.esi);  // 00374D5F mov [0x0096CC00], esi
    W32(0x96CC04u, c.edi);  // 00374D65 mov [0x0096CC04], edi
    W32(0x96CC08u, c.edi);  // 00374D6B mov [0x0096CC08], edi
    W32(0x96CC0Cu, c.edi);  // 00374D71 mov [0x0096CC0C], edi
    W32(0x96CC10u, c.edi);  // 00374D77 mov [0x0096CC10], edi
    W32(0x96CC14u, c.edi);  // 00374D7D mov [0x0096CC14], edi
    CallAt(c, 0x00292FE0, 0x00374D88);  // 00374D83 call 0x00292FE0
    c.edx = 0x836DA4u;  // 00374D88 mov edx, 0x836DA4
    W32(0x96CC18u, c.eax);  // 00374D8D mov [0x0096CC18], eax
    W32(0x96CC1Cu, 0x836D94u);  // 00374D92 mov dword ptr [0x0096CC1C], 0x836D94
    W32(0x96CC20u, c.esi);  // 00374D9C mov [0x0096CC20], esi
    W32(0x96CC24u, c.esi);  // 00374DA2 mov [0x0096CC24], esi
    W32(0x96CC28u, c.esi);  // 00374DA8 mov [0x0096CC28], esi
    W32(0x96CC2Cu, c.esi);  // 00374DAE mov [0x0096CC2C], esi
    W32(0x96CC30u, c.esi);  // 00374DB4 mov [0x0096CC30], esi
    W32(0x96CC34u, c.esi);  // 00374DBA mov [0x0096CC34], esi
    W32(0x96CC38u, c.edi);  // 00374DC0 mov [0x0096CC38], edi
    W32(0x96CC3Cu, c.edi);  // 00374DC6 mov [0x0096CC3C], edi
    W32(0x96CC40u, c.edi);  // 00374DCC mov [0x0096CC40], edi
    W32(0x96CC44u, c.edi);  // 00374DD2 mov [0x0096CC44], edi
    W32(0x96CC48u, c.edi);  // 00374DD8 mov [0x0096CC48], edi
    CallAt(c, 0x00292FE0, 0x00374DE3);  // 00374DDE call 0x00292FE0
    c.edx = 0x836DB4u;  // 00374DE3 mov edx, 0x836DB4
    W32(0x96CC4Cu, c.eax);  // 00374DE8 mov [0x0096CC4C], eax
    W32(0x96CC50u, 0x836DA4u);  // 00374DED mov dword ptr [0x0096CC50], 0x836DA4
    W32(0x96CC54u, c.esi);  // 00374DF7 mov [0x0096CC54], esi
    W32(0x96CC58u, c.esi);  // 00374DFD mov [0x0096CC58], esi
    W32(0x96CC5Cu, c.esi);  // 00374E03 mov [0x0096CC5C], esi
    W32(0x96CC60u, c.esi);  // 00374E09 mov [0x0096CC60], esi
    W32(0x96CC64u, c.esi);  // 00374E0F mov [0x0096CC64], esi
    W32(0x96CC68u, c.esi);  // 00374E15 mov [0x0096CC68], esi
    W32(0x96CC6Cu, c.edi);  // 00374E1B mov [0x0096CC6C], edi
    W32(0x96CC70u, c.edi);  // 00374E21 mov [0x0096CC70], edi
    W32(0x96CC74u, c.edi);  // 00374E27 mov [0x0096CC74], edi
    W32(0x96CC78u, c.edi);  // 00374E2D mov [0x0096CC78], edi
    W32(0x96CC7Cu, c.edi);  // 00374E33 mov [0x0096CC7C], edi
    CallAt(c, 0x00292FE0, 0x00374E3E);  // 00374E39 call 0x00292FE0
    W32(0x96CC80u, c.eax);  // 00374E3E mov [0x0096CC80], eax
    c.edx = 0x836DC4u;  // 00374E43 mov edx, 0x836DC4
    W32(0x96CC84u, 0x836DB4u);  // 00374E48 mov dword ptr [0x0096CC84], 0x836DB4
    W32(0x96CC88u, c.esi);  // 00374E52 mov [0x0096CC88], esi
    W32(0x96CC8Cu, c.esi);  // 00374E58 mov [0x0096CC8C], esi
    W32(0x96CC90u, c.esi);  // 00374E5E mov [0x0096CC90], esi
    W32(0x96CC94u, c.esi);  // 00374E64 mov [0x0096CC94], esi
    W32(0x96CC98u, c.esi);  // 00374E6A mov [0x0096CC98], esi
    W32(0x96CC9Cu, c.esi);  // 00374E70 mov [0x0096CC9C], esi
    W32(0x96CCA0u, c.edi);  // 00374E76 mov [0x0096CCA0], edi
    W32(0x96CCA4u, c.edi);  // 00374E7C mov [0x0096CCA4], edi
    W32(0x96CCA8u, c.edi);  // 00374E82 mov [0x0096CCA8], edi
    W32(0x96CCACu, c.edi);  // 00374E88 mov [0x0096CCAC], edi
    W32(0x96CCB0u, c.edi);  // 00374E8E mov [0x0096CCB0], edi
    CallAt(c, 0x00292FE0, 0x00374E99);  // 00374E94 call 0x00292FE0
    c.edx = 0x836DD4u;  // 00374E99 mov edx, 0x836DD4
    W32(0x96CCB4u, c.eax);  // 00374E9E mov [0x0096CCB4], eax
    W32(0x96CCB8u, 0x836DC4u);  // 00374EA3 mov dword ptr [0x0096CCB8], 0x836DC4
    W32(0x96CCBCu, c.esi);  // 00374EAD mov [0x0096CCBC], esi
    W32(0x96CCC0u, c.esi);  // 00374EB3 mov [0x0096CCC0], esi
    W32(0x96CCC4u, c.esi);  // 00374EB9 mov [0x0096CCC4], esi
    W32(0x96CCC8u, c.esi);  // 00374EBF mov [0x0096CCC8], esi
    W32(0x96CCCCu, c.esi);  // 00374EC5 mov [0x0096CCCC], esi
    W32(0x96CCD0u, c.esi);  // 00374ECB mov [0x0096CCD0], esi
    W32(0x96CCD4u, c.edi);  // 00374ED1 mov [0x0096CCD4], edi
    W32(0x96CCD8u, c.edi);  // 00374ED7 mov [0x0096CCD8], edi
    W32(0x96CCDCu, c.edi);  // 00374EDD mov [0x0096CCDC], edi
    W32(0x96CCE0u, c.edi);  // 00374EE3 mov [0x0096CCE0], edi
    W32(0x96CCE4u, c.edi);  // 00374EE9 mov [0x0096CCE4], edi
    CallAt(c, 0x00292FE0, 0x00374EF4);  // 00374EEF call 0x00292FE0
    c.edx = 0x836DE4u;  // 00374EF4 mov edx, 0x836DE4
    W32(0x96CCE8u, c.eax);  // 00374EF9 mov [0x0096CCE8], eax
    W32(0x96CCECu, 0x836DD4u);  // 00374EFE mov dword ptr [0x0096CCEC], 0x836DD4
    W32(0x96CCF0u, c.esi);  // 00374F08 mov [0x0096CCF0], esi
    W32(0x96CCF4u, c.esi);  // 00374F0E mov [0x0096CCF4], esi
    W32(0x96CCF8u, c.esi);  // 00374F14 mov [0x0096CCF8], esi
    W32(0x96CCFCu, c.esi);  // 00374F1A mov [0x0096CCFC], esi
    W32(0x96CD00u, c.esi);  // 00374F20 mov [0x0096CD00], esi
    W32(0x96CD04u, c.esi);  // 00374F26 mov [0x0096CD04], esi
    W32(0x96CD08u, c.edi);  // 00374F2C mov [0x0096CD08], edi
    W32(0x96CD0Cu, c.edi);  // 00374F32 mov [0x0096CD0C], edi
    W32(0x96CD10u, c.edi);  // 00374F38 mov [0x0096CD10], edi
    W32(0x96CD14u, c.edi);  // 00374F3E mov [0x0096CD14], edi
    W32(0x96CD18u, c.edi);  // 00374F44 mov [0x0096CD18], edi
    CallAt(c, 0x00292FE0, 0x00374F4F);  // 00374F4A call 0x00292FE0
    c.edx = 0x836DF4u;  // 00374F4F mov edx, 0x836DF4
    W32(0x96CD1Cu, c.eax);  // 00374F54 mov [0x0096CD1C], eax
    W32(0x96CD20u, 0x836DE4u);  // 00374F59 mov dword ptr [0x0096CD20], 0x836DE4
    W32(0x96CD24u, c.esi);  // 00374F63 mov [0x0096CD24], esi
    W32(0x96CD28u, c.esi);  // 00374F69 mov [0x0096CD28], esi
    W32(0x96CD2Cu, c.esi);  // 00374F6F mov [0x0096CD2C], esi
    W32(0x96CD30u, c.esi);  // 00374F75 mov [0x0096CD30], esi
    W32(0x96CD34u, c.esi);  // 00374F7B mov [0x0096CD34], esi
    W32(0x96CD38u, c.esi);  // 00374F81 mov [0x0096CD38], esi
    W32(0x96CD3Cu, c.edi);  // 00374F87 mov [0x0096CD3C], edi
    W32(0x96CD40u, c.edi);  // 00374F8D mov [0x0096CD40], edi
    W32(0x96CD44u, c.edi);  // 00374F93 mov [0x0096CD44], edi
    W32(0x96CD48u, c.edi);  // 00374F99 mov [0x0096CD48], edi
    W32(0x96CD4Cu, c.edi);  // 00374F9F mov [0x0096CD4C], edi
    CallAt(c, 0x00292FE0, 0x00374FAA);  // 00374FA5 call 0x00292FE0
    c.edx = 0x836E04u;  // 00374FAA mov edx, 0x836E04
    W32(0x96CD50u, c.eax);  // 00374FAF mov [0x0096CD50], eax
    W32(0x96CD54u, 0x836DF4u);  // 00374FB4 mov dword ptr [0x0096CD54], 0x836DF4
    W32(0x96CD58u, c.esi);  // 00374FBE mov [0x0096CD58], esi
    W32(0x96CD5Cu, c.esi);  // 00374FC4 mov [0x0096CD5C], esi
    W32(0x96CD60u, c.esi);  // 00374FCA mov [0x0096CD60], esi
    W32(0x96CD64u, c.esi);  // 00374FD0 mov [0x0096CD64], esi
    W32(0x96CD68u, c.esi);  // 00374FD6 mov [0x0096CD68], esi
    W32(0x96CD6Cu, c.esi);  // 00374FDC mov [0x0096CD6C], esi
    W32(0x96CD70u, c.edi);  // 00374FE2 mov [0x0096CD70], edi
    W32(0x96CD74u, c.edi);  // 00374FE8 mov [0x0096CD74], edi
    W32(0x96CD78u, c.edi);  // 00374FEE mov [0x0096CD78], edi
    W32(0x96CD7Cu, c.edi);  // 00374FF4 mov [0x0096CD7C], edi
    W32(0x96CD80u, c.edi);  // 00374FFA mov [0x0096CD80], edi
    CallAt(c, 0x00292FE0, 0x00375005);  // 00375000 call 0x00292FE0
    W32(0x96CD84u, c.eax);  // 00375005 mov [0x0096CD84], eax
    W32(0x96CD88u, 0x836E04u);  // 0037500A mov dword ptr [0x0096CD88], 0x836E04
    W32(0x96CD8Cu, c.esi);  // 00375014 mov [0x0096CD8C], esi
    W32(0x96CD90u, c.esi);  // 0037501A mov [0x0096CD90], esi
    W32(0x96CD94u, c.esi);  // 00375020 mov [0x0096CD94], esi
    W32(0x96CD98u, c.esi);  // 00375026 mov [0x0096CD98], esi
    W32(0x96CD9Cu, c.esi);  // 0037502C mov [0x0096CD9C], esi
    c.edx = 0x836E14u;  // 00375032 mov edx, 0x836E14
    W32(0x96CDA0u, c.esi);  // 00375037 mov [0x0096CDA0], esi
    W32(0x96CDA4u, c.edi);  // 0037503D mov [0x0096CDA4], edi
    W32(0x96CDA8u, c.edi);  // 00375043 mov [0x0096CDA8], edi
    W32(0x96CDACu, c.edi);  // 00375049 mov [0x0096CDAC], edi
    W32(0x96CDB0u, c.edi);  // 0037504F mov [0x0096CDB0], edi
    W32(0x96CDB4u, c.edi);  // 00375055 mov [0x0096CDB4], edi
    CallAt(c, 0x00292FE0, 0x00375060);  // 0037505B call 0x00292FE0
    c.edx = 0x836E24u;  // 00375060 mov edx, 0x836E24
    W32(0x96CDB8u, c.eax);  // 00375065 mov [0x0096CDB8], eax
    W32(0x96CDBCu, 0x836E14u);  // 0037506A mov dword ptr [0x0096CDBC], 0x836E14
    W32(0x96CDC0u, c.esi);  // 00375074 mov [0x0096CDC0], esi
    W32(0x96CDC4u, c.esi);  // 0037507A mov [0x0096CDC4], esi
    W32(0x96CDC8u, c.esi);  // 00375080 mov [0x0096CDC8], esi
    W32(0x96CDCCu, c.esi);  // 00375086 mov [0x0096CDCC], esi
    W32(0x96CDD0u, c.esi);  // 0037508C mov [0x0096CDD0], esi
    W32(0x96CDD4u, c.esi);  // 00375092 mov [0x0096CDD4], esi
    W32(0x96CDD8u, c.edi);  // 00375098 mov [0x0096CDD8], edi
    W32(0x96CDDCu, c.edi);  // 0037509E mov [0x0096CDDC], edi
    W32(0x96CDE0u, c.edi);  // 003750A4 mov [0x0096CDE0], edi
    W32(0x96CDE4u, c.edi);  // 003750AA mov [0x0096CDE4], edi
    W32(0x96CDE8u, c.edi);  // 003750B0 mov [0x0096CDE8], edi
    CallAt(c, 0x00292FE0, 0x003750BB);  // 003750B6 call 0x00292FE0
    c.edx = 0x836E34u;  // 003750BB mov edx, 0x836E34
    W32(0x96CDECu, c.eax);  // 003750C0 mov [0x0096CDEC], eax
    W32(0x96CDF0u, 0x836E24u);  // 003750C5 mov dword ptr [0x0096CDF0], 0x836E24
    W32(0x96CDF4u, c.esi);  // 003750CF mov [0x0096CDF4], esi
    W32(0x96CDF8u, c.esi);  // 003750D5 mov [0x0096CDF8], esi
    W32(0x96CDFCu, c.esi);  // 003750DB mov [0x0096CDFC], esi
    W32(0x96CE00u, c.esi);  // 003750E1 mov [0x0096CE00], esi
    W32(0x96CE04u, c.esi);  // 003750E7 mov [0x0096CE04], esi
    W32(0x96CE08u, c.esi);  // 003750ED mov [0x0096CE08], esi
    W32(0x96CE0Cu, c.edi);  // 003750F3 mov [0x0096CE0C], edi
    W32(0x96CE10u, c.edi);  // 003750F9 mov [0x0096CE10], edi
    W32(0x96CE14u, c.edi);  // 003750FF mov [0x0096CE14], edi
    W32(0x96CE18u, c.edi);  // 00375105 mov [0x0096CE18], edi
    W32(0x96CE1Cu, c.edi);  // 0037510B mov [0x0096CE1C], edi
    CallAt(c, 0x00292FE0, 0x00375116);  // 00375111 call 0x00292FE0
    c.edx = 0x836E44u;  // 00375116 mov edx, 0x836E44
    W32(0x96CE20u, c.eax);  // 0037511B mov [0x0096CE20], eax
    W32(0x96CE24u, 0x836E34u);  // 00375120 mov dword ptr [0x0096CE24], 0x836E34
    W32(0x96CE28u, c.esi);  // 0037512A mov [0x0096CE28], esi
    W32(0x96CE2Cu, c.esi);  // 00375130 mov [0x0096CE2C], esi
    W32(0x96CE30u, c.esi);  // 00375136 mov [0x0096CE30], esi
    W32(0x96CE34u, c.esi);  // 0037513C mov [0x0096CE34], esi
    W32(0x96CE38u, c.esi);  // 00375142 mov [0x0096CE38], esi
    W32(0x96CE3Cu, c.esi);  // 00375148 mov [0x0096CE3C], esi
    W32(0x96CE40u, c.edi);  // 0037514E mov [0x0096CE40], edi
    W32(0x96CE44u, c.edi);  // 00375154 mov [0x0096CE44], edi
    W32(0x96CE48u, c.edi);  // 0037515A mov [0x0096CE48], edi
    W32(0x96CE4Cu, c.edi);  // 00375160 mov [0x0096CE4C], edi
    W32(0x96CE50u, c.edi);  // 00375166 mov [0x0096CE50], edi
    CallAt(c, 0x00292FE0, 0x00375171);  // 0037516C call 0x00292FE0
    c.edx = 0x836E54u;  // 00375171 mov edx, 0x836E54
    W32(0x96CE54u, c.eax);  // 00375176 mov [0x0096CE54], eax
    W32(0x96CE58u, 0x836E44u);  // 0037517B mov dword ptr [0x0096CE58], 0x836E44
    W32(0x96CE5Cu, c.esi);  // 00375185 mov [0x0096CE5C], esi
    W32(0x96CE60u, c.esi);  // 0037518B mov [0x0096CE60], esi
    W32(0x96CE64u, c.esi);  // 00375191 mov [0x0096CE64], esi
    W32(0x96CE68u, c.esi);  // 00375197 mov [0x0096CE68], esi
    W32(0x96CE6Cu, c.esi);  // 0037519D mov [0x0096CE6C], esi
    W32(0x96CE70u, c.esi);  // 003751A3 mov [0x0096CE70], esi
    W32(0x96CE74u, c.edi);  // 003751A9 mov [0x0096CE74], edi
    W32(0x96CE78u, c.edi);  // 003751AF mov [0x0096CE78], edi
    W32(0x96CE7Cu, c.edi);  // 003751B5 mov [0x0096CE7C], edi
    W32(0x96CE80u, c.edi);  // 003751BB mov [0x0096CE80], edi
    W32(0x96CE84u, c.edi);  // 003751C1 mov [0x0096CE84], edi
    CallAt(c, 0x00292FE0, 0x003751CC);  // 003751C7 call 0x00292FE0
    W32(0x96CE88u, c.eax);  // 003751CC mov [0x0096CE88], eax
    W32(0x96CE8Cu, 0x836E54u);  // 003751D1 mov dword ptr [0x0096CE8C], 0x836E54
    W32(0x96CE90u, c.esi);  // 003751DB mov [0x0096CE90], esi
    W32(0x96CE94u, c.esi);  // 003751E1 mov [0x0096CE94], esi
    W32(0x96CE98u, c.esi);  // 003751E7 mov [0x0096CE98], esi
    W32(0x96CE9Cu, c.esi);  // 003751ED mov [0x0096CE9C], esi
    W32(0x96CEA0u, c.esi);  // 003751F3 mov [0x0096CEA0], esi
    W32(0x96CEA4u, c.esi);  // 003751F9 mov [0x0096CEA4], esi
    W32(0x96CEA8u, c.edi);  // 003751FF mov [0x0096CEA8], edi
    W32(0x96CEACu, c.edi);  // 00375205 mov [0x0096CEAC], edi
    W32(0x96CEB0u, c.edi);  // 0037520B mov [0x0096CEB0], edi
    W32(0x96CEB4u, c.edi);  // 00375211 mov [0x0096CEB4], edi
    W32(0x96CEB8u, c.edi);  // 00375217 mov [0x0096CEB8], edi
    c.edx = 0x836E64u;  // 0037521D mov edx, 0x836E64
    CallAt(c, 0x00292FE0, 0x00375227);  // 00375222 call 0x00292FE0
    c.edx = 0x836E74u;  // 00375227 mov edx, 0x836E74
    W32(0x96CEBCu, c.eax);  // 0037522C mov [0x0096CEBC], eax
    W32(0x96CEC0u, 0x836E64u);  // 00375231 mov dword ptr [0x0096CEC0], 0x836E64
    W32(0x96CEC4u, c.esi);  // 0037523B mov [0x0096CEC4], esi
    W32(0x96CEC8u, c.esi);  // 00375241 mov [0x0096CEC8], esi
    W32(0x96CECCu, c.esi);  // 00375247 mov [0x0096CECC], esi
    W32(0x96CED0u, c.esi);  // 0037524D mov [0x0096CED0], esi
    W32(0x96CED4u, c.esi);  // 00375253 mov [0x0096CED4], esi
    W32(0x96CED8u, c.esi);  // 00375259 mov [0x0096CED8], esi
    W32(0x96CEDCu, c.edi);  // 0037525F mov [0x0096CEDC], edi
    W32(0x96CEE0u, c.edi);  // 00375265 mov [0x0096CEE0], edi
    W32(0x96CEE4u, c.edi);  // 0037526B mov [0x0096CEE4], edi
    W32(0x96CEE8u, c.edi);  // 00375271 mov [0x0096CEE8], edi
    W32(0x96CEECu, c.edi);  // 00375277 mov [0x0096CEEC], edi
    CallAt(c, 0x00292FE0, 0x00375282);  // 0037527D call 0x00292FE0
    c.edx = 0x836E84u;  // 00375282 mov edx, 0x836E84
    W32(0x96CEF0u, c.eax);  // 00375287 mov [0x0096CEF0], eax
    W32(0x96CEF4u, 0x836E74u);  // 0037528C mov dword ptr [0x0096CEF4], 0x836E74
    W32(0x96CEF8u, c.esi);  // 00375296 mov [0x0096CEF8], esi
    W32(0x96CEFCu, c.esi);  // 0037529C mov [0x0096CEFC], esi
    W32(0x96CF00u, c.esi);  // 003752A2 mov [0x0096CF00], esi
    W32(0x96CF04u, c.esi);  // 003752A8 mov [0x0096CF04], esi
    W32(0x96CF08u, c.esi);  // 003752AE mov [0x0096CF08], esi
    W32(0x96CF0Cu, c.esi);  // 003752B4 mov [0x0096CF0C], esi
    W32(0x96CF10u, c.edi);  // 003752BA mov [0x0096CF10], edi
    W32(0x96CF14u, c.edi);  // 003752C0 mov [0x0096CF14], edi
    W32(0x96CF18u, c.edi);  // 003752C6 mov [0x0096CF18], edi
    W32(0x96CF1Cu, c.edi);  // 003752CC mov [0x0096CF1C], edi
    W32(0x96CF20u, c.edi);  // 003752D2 mov [0x0096CF20], edi
    CallAt(c, 0x00292FE0, 0x003752DD);  // 003752D8 call 0x00292FE0
    c.edx = 0x836E94u;  // 003752DD mov edx, 0x836E94
    W32(0x96CF24u, c.eax);  // 003752E2 mov [0x0096CF24], eax
    W32(0x96CF28u, 0x836E84u);  // 003752E7 mov dword ptr [0x0096CF28], 0x836E84
    W32(0x96CF2Cu, c.esi);  // 003752F1 mov [0x0096CF2C], esi
    W32(0x96CF30u, c.esi);  // 003752F7 mov [0x0096CF30], esi
    W32(0x96CF34u, c.esi);  // 003752FD mov [0x0096CF34], esi
    W32(0x96CF38u, c.esi);  // 00375303 mov [0x0096CF38], esi
    W32(0x96CF3Cu, c.esi);  // 00375309 mov [0x0096CF3C], esi
    W32(0x96CF40u, c.esi);  // 0037530F mov [0x0096CF40], esi
    W32(0x96CF44u, c.edi);  // 00375315 mov [0x0096CF44], edi
    W32(0x96CF48u, c.edi);  // 0037531B mov [0x0096CF48], edi
    W32(0x96CF4Cu, c.edi);  // 00375321 mov [0x0096CF4C], edi
    W32(0x96CF50u, c.edi);  // 00375327 mov [0x0096CF50], edi
    W32(0x96CF54u, c.edi);  // 0037532D mov [0x0096CF54], edi
    CallAt(c, 0x00292FE0, 0x00375338);  // 00375333 call 0x00292FE0
    c.edx = 0x836EA4u;  // 00375338 mov edx, 0x836EA4
    W32(0x96CF58u, c.eax);  // 0037533D mov [0x0096CF58], eax
    W32(0x96CF5Cu, 0x836E94u);  // 00375342 mov dword ptr [0x0096CF5C], 0x836E94
    W32(0x96CF60u, c.esi);  // 0037534C mov [0x0096CF60], esi
    W32(0x96CF64u, c.esi);  // 00375352 mov [0x0096CF64], esi
    W32(0x96CF68u, c.esi);  // 00375358 mov [0x0096CF68], esi
    W32(0x96CF6Cu, c.esi);  // 0037535E mov [0x0096CF6C], esi
    W32(0x96CF70u, c.esi);  // 00375364 mov [0x0096CF70], esi
    W32(0x96CF74u, c.esi);  // 0037536A mov [0x0096CF74], esi
    W32(0x96CF78u, c.edi);  // 00375370 mov [0x0096CF78], edi
    W32(0x96CF7Cu, c.edi);  // 00375376 mov [0x0096CF7C], edi
    W32(0x96CF80u, c.edi);  // 0037537C mov [0x0096CF80], edi
    W32(0x96CF84u, c.edi);  // 00375382 mov [0x0096CF84], edi
    W32(0x96CF88u, c.edi);  // 00375388 mov [0x0096CF88], edi
    CallAt(c, 0x00292FE0, 0x00375393);  // 0037538E call 0x00292FE0
    c.edx = 0x836EB4u;  // 00375393 mov edx, 0x836EB4
    W32(0x96CF8Cu, c.eax);  // 00375398 mov [0x0096CF8C], eax
    W32(0x96CF90u, 0x836EA4u);  // 0037539D mov dword ptr [0x0096CF90], 0x836EA4
    W32(0x96CF94u, c.esi);  // 003753A7 mov [0x0096CF94], esi
    W32(0x96CF98u, c.esi);  // 003753AD mov [0x0096CF98], esi
    W32(0x96CF9Cu, c.esi);  // 003753B3 mov [0x0096CF9C], esi
    W32(0x96CFA0u, c.esi);  // 003753B9 mov [0x0096CFA0], esi
    W32(0x96CFA4u, c.esi);  // 003753BF mov [0x0096CFA4], esi
    W32(0x96CFA8u, c.esi);  // 003753C5 mov [0x0096CFA8], esi
    W32(0x96CFACu, c.edi);  // 003753CB mov [0x0096CFAC], edi
    W32(0x96CFB0u, c.edi);  // 003753D1 mov [0x0096CFB0], edi
    W32(0x96CFB4u, c.edi);  // 003753D7 mov [0x0096CFB4], edi
    W32(0x96CFB8u, c.edi);  // 003753DD mov [0x0096CFB8], edi
    W32(0x96CFBCu, c.edi);  // 003753E3 mov [0x0096CFBC], edi
    CallAt(c, 0x00292FE0, 0x003753EE);  // 003753E9 call 0x00292FE0
    W32(0x96CFC0u, c.eax);  // 003753EE mov [0x0096CFC0], eax
    W32(0x96CFC4u, 0x836EB4u);  // 003753F3 mov dword ptr [0x0096CFC4], 0x836EB4
    W32(0x96CFC8u, c.esi);  // 003753FD mov [0x0096CFC8], esi
    W32(0x96CFCCu, c.esi);  // 00375403 mov [0x0096CFCC], esi
    c.edx = 0x836EC4u;  // 00375409 mov edx, 0x836EC4
    W32(0x96CFD0u, c.esi);  // 0037540E mov [0x0096CFD0], esi
    W32(0x96CFD4u, c.esi);  // 00375414 mov [0x0096CFD4], esi
    W32(0x96CFD8u, c.esi);  // 0037541A mov [0x0096CFD8], esi
    W32(0x96CFDCu, c.esi);  // 00375420 mov [0x0096CFDC], esi
    W32(0x96CFE0u, c.edi);  // 00375426 mov [0x0096CFE0], edi
    W32(0x96CFE4u, c.edi);  // 0037542C mov [0x0096CFE4], edi
    W32(0x96CFE8u, c.edi);  // 00375432 mov [0x0096CFE8], edi
    W32(0x96CFECu, c.edi);  // 00375438 mov [0x0096CFEC], edi
    W32(0x96CFF0u, c.edi);  // 0037543E mov [0x0096CFF0], edi
    CallAt(c, 0x00292FE0, 0x00375449);  // 00375444 call 0x00292FE0
    c.edx = 0x836ED4u;  // 00375449 mov edx, 0x836ED4
    W32(0x96CFF4u, c.eax);  // 0037544E mov [0x0096CFF4], eax
    W32(0x96CFF8u, 0x836EC4u);  // 00375453 mov dword ptr [0x0096CFF8], 0x836EC4
    W32(0x96CFFCu, c.esi);  // 0037545D mov [0x0096CFFC], esi
    W32(0x96D000u, c.esi);  // 00375463 mov [0x0096D000], esi
    W32(0x96D004u, c.esi);  // 00375469 mov [0x0096D004], esi
    W32(0x96D008u, c.esi);  // 0037546F mov [0x0096D008], esi
    W32(0x96D00Cu, c.esi);  // 00375475 mov [0x0096D00C], esi
    W32(0x96D010u, c.esi);  // 0037547B mov [0x0096D010], esi
    W32(0x96D014u, c.edi);  // 00375481 mov [0x0096D014], edi
    W32(0x96D018u, c.edi);  // 00375487 mov [0x0096D018], edi
    W32(0x96D01Cu, c.edi);  // 0037548D mov [0x0096D01C], edi
    W32(0x96D020u, c.edi);  // 00375493 mov [0x0096D020], edi
    W32(0x96D024u, c.edi);  // 00375499 mov [0x0096D024], edi
    CallAt(c, 0x00292FE0, 0x003754A4);  // 0037549F call 0x00292FE0
    c.edx = 0x836EE4u;  // 003754A4 mov edx, 0x836EE4
    W32(0x96D028u, c.eax);  // 003754A9 mov [0x0096D028], eax
    W32(0x96D02Cu, 0x836ED4u);  // 003754AE mov dword ptr [0x0096D02C], 0x836ED4
    W32(0x96D030u, c.esi);  // 003754B8 mov [0x0096D030], esi
    W32(0x96D034u, c.esi);  // 003754BE mov [0x0096D034], esi
    W32(0x96D038u, c.esi);  // 003754C4 mov [0x0096D038], esi
    W32(0x96D03Cu, c.esi);  // 003754CA mov [0x0096D03C], esi
    W32(0x96D040u, c.esi);  // 003754D0 mov [0x0096D040], esi
    W32(0x96D044u, c.esi);  // 003754D6 mov [0x0096D044], esi
    W32(0x96D048u, c.edi);  // 003754DC mov [0x0096D048], edi
    W32(0x96D04Cu, c.edi);  // 003754E2 mov [0x0096D04C], edi
    W32(0x96D050u, c.edi);  // 003754E8 mov [0x0096D050], edi
    W32(0x96D054u, c.edi);  // 003754EE mov [0x0096D054], edi
    W32(0x96D058u, c.edi);  // 003754F4 mov [0x0096D058], edi
    CallAt(c, 0x00292FE0, 0x003754FF);  // 003754FA call 0x00292FE0
    c.edx = 0x836EF4u;  // 003754FF mov edx, 0x836EF4
    W32(0x96D05Cu, c.eax);  // 00375504 mov [0x0096D05C], eax
    W32(0x96D060u, 0x836EE4u);  // 00375509 mov dword ptr [0x0096D060], 0x836EE4
    W32(0x96D064u, c.esi);  // 00375513 mov [0x0096D064], esi
    W32(0x96D068u, c.esi);  // 00375519 mov [0x0096D068], esi
    W32(0x96D06Cu, c.esi);  // 0037551F mov [0x0096D06C], esi
    W32(0x96D070u, c.esi);  // 00375525 mov [0x0096D070], esi
    W32(0x96D074u, c.esi);  // 0037552B mov [0x0096D074], esi
    W32(0x96D078u, c.esi);  // 00375531 mov [0x0096D078], esi
    W32(0x96D07Cu, c.edi);  // 00375537 mov [0x0096D07C], edi
    W32(0x96D080u, c.edi);  // 0037553D mov [0x0096D080], edi
    W32(0x96D084u, c.edi);  // 00375543 mov [0x0096D084], edi
    W32(0x96D088u, c.edi);  // 00375549 mov [0x0096D088], edi
    W32(0x96D08Cu, c.edi);  // 0037554F mov [0x0096D08C], edi
    CallAt(c, 0x00292FE0, 0x0037555A);  // 00375555 call 0x00292FE0
    c.edx = 0x836F04u;  // 0037555A mov edx, 0x836F04
    W32(0x96D090u, c.eax);  // 0037555F mov [0x0096D090], eax
    W32(0x96D094u, 0x836EF4u);  // 00375564 mov dword ptr [0x0096D094], 0x836EF4
    W32(0x96D098u, c.esi);  // 0037556E mov [0x0096D098], esi
    W32(0x96D09Cu, c.esi);  // 00375574 mov [0x0096D09C], esi
    W32(0x96D0A0u, c.esi);  // 0037557A mov [0x0096D0A0], esi
    W32(0x96D0A4u, c.esi);  // 00375580 mov [0x0096D0A4], esi
    W32(0x96D0A8u, c.esi);  // 00375586 mov [0x0096D0A8], esi
    W32(0x96D0ACu, c.esi);  // 0037558C mov [0x0096D0AC], esi
    W32(0x96D0B0u, c.edi);  // 00375592 mov [0x0096D0B0], edi
    W32(0x96D0B4u, c.edi);  // 00375598 mov [0x0096D0B4], edi
    W32(0x96D0B8u, c.edi);  // 0037559E mov [0x0096D0B8], edi
    W32(0x96D0BCu, c.edi);  // 003755A4 mov [0x0096D0BC], edi
    W32(0x96D0C0u, c.edi);  // 003755AA mov [0x0096D0C0], edi
    CallAt(c, 0x00292FE0, 0x003755B5);  // 003755B0 call 0x00292FE0
    W32(0x96D0C4u, c.eax);  // 003755B5 mov [0x0096D0C4], eax
    W32(0x96D0C8u, 0x836F04u);  // 003755BA mov dword ptr [0x0096D0C8], 0x836F04
    W32(0x96D0CCu, c.esi);  // 003755C4 mov [0x0096D0CC], esi
    W32(0x96D0D0u, c.esi);  // 003755CA mov [0x0096D0D0], esi
    W32(0x96D0D4u, c.esi);  // 003755D0 mov [0x0096D0D4], esi
    W32(0x96D0D8u, c.esi);  // 003755D6 mov [0x0096D0D8], esi
    W32(0x96D0DCu, c.esi);  // 003755DC mov [0x0096D0DC], esi
    W32(0x96D0E0u, c.esi);  // 003755E2 mov [0x0096D0E0], esi
    W32(0x96D0E4u, c.edi);  // 003755E8 mov [0x0096D0E4], edi
    W32(0x96D0E8u, c.edi);  // 003755EE mov [0x0096D0E8], edi
    c.edx = 0x836F14u;  // 003755F4 mov edx, 0x836F14
    W32(0x96D0ECu, c.edi);  // 003755F9 mov [0x0096D0EC], edi
    W32(0x96D0F0u, c.edi);  // 003755FF mov [0x0096D0F0], edi
    W32(0x96D0F4u, c.edi);  // 00375605 mov [0x0096D0F4], edi
    CallAt(c, 0x00292FE0, 0x00375610);  // 0037560B call 0x00292FE0
    c.edx = 0x836F24u;  // 00375610 mov edx, 0x836F24
    W32(0x96D0F8u, c.eax);  // 00375615 mov [0x0096D0F8], eax
    W32(0x96D0FCu, 0x836F14u);  // 0037561A mov dword ptr [0x0096D0FC], 0x836F14
    W32(0x96D100u, c.esi);  // 00375624 mov [0x0096D100], esi
    W32(0x96D104u, c.esi);  // 0037562A mov [0x0096D104], esi
    W32(0x96D108u, c.esi);  // 00375630 mov [0x0096D108], esi
    W32(0x96D10Cu, c.esi);  // 00375636 mov [0x0096D10C], esi
    W32(0x96D110u, c.esi);  // 0037563C mov [0x0096D110], esi
    W32(0x96D114u, c.esi);  // 00375642 mov [0x0096D114], esi
    W32(0x96D118u, c.edi);  // 00375648 mov [0x0096D118], edi
    W32(0x96D11Cu, c.edi);  // 0037564E mov [0x0096D11C], edi
    W32(0x96D120u, c.edi);  // 00375654 mov [0x0096D120], edi
    W32(0x96D124u, c.edi);  // 0037565A mov [0x0096D124], edi
    W32(0x96D128u, c.edi);  // 00375660 mov [0x0096D128], edi
    CallAt(c, 0x00292FE0, 0x0037566B);  // 00375666 call 0x00292FE0
    c.edx = 0x836F34u;  // 0037566B mov edx, 0x836F34
    W32(0x96D12Cu, c.eax);  // 00375670 mov [0x0096D12C], eax
    W32(0x96D130u, 0x836F24u);  // 00375675 mov dword ptr [0x0096D130], 0x836F24
    W32(0x96D134u, c.esi);  // 0037567F mov [0x0096D134], esi
    W32(0x96D138u, c.esi);  // 00375685 mov [0x0096D138], esi
    W32(0x96D13Cu, c.esi);  // 0037568B mov [0x0096D13C], esi
    W32(0x96D140u, c.esi);  // 00375691 mov [0x0096D140], esi
    W32(0x96D144u, c.esi);  // 00375697 mov [0x0096D144], esi
    W32(0x96D148u, c.esi);  // 0037569D mov [0x0096D148], esi
    W32(0x96D14Cu, c.edi);  // 003756A3 mov [0x0096D14C], edi
    W32(0x96D150u, c.edi);  // 003756A9 mov [0x0096D150], edi
    W32(0x96D154u, c.edi);  // 003756AF mov [0x0096D154], edi
    W32(0x96D158u, c.edi);  // 003756B5 mov [0x0096D158], edi
    W32(0x96D15Cu, c.edi);  // 003756BB mov [0x0096D15C], edi
    CallAt(c, 0x00292FE0, 0x003756C6);  // 003756C1 call 0x00292FE0
    c.edx = 0x836F48u;  // 003756C6 mov edx, 0x836F48
    W32(0x96D160u, c.eax);  // 003756CB mov [0x0096D160], eax
    W32(0x96D164u, 0x836F34u);  // 003756D0 mov dword ptr [0x0096D164], 0x836F34
    W32(0x96D168u, c.esi);  // 003756DA mov [0x0096D168], esi
    W32(0x96D16Cu, c.esi);  // 003756E0 mov [0x0096D16C], esi
    W32(0x96D170u, c.esi);  // 003756E6 mov [0x0096D170], esi
    W32(0x96D174u, c.esi);  // 003756EC mov [0x0096D174], esi
    W32(0x96D178u, c.esi);  // 003756F2 mov [0x0096D178], esi
    W32(0x96D17Cu, c.esi);  // 003756F8 mov [0x0096D17C], esi
    W32(0x96D180u, c.edi);  // 003756FE mov [0x0096D180], edi
    W32(0x96D184u, c.edi);  // 00375704 mov [0x0096D184], edi
    W32(0x96D188u, c.edi);  // 0037570A mov [0x0096D188], edi
    W32(0x96D18Cu, c.edi);  // 00375710 mov [0x0096D18C], edi
    W32(0x96D190u, c.edi);  // 00375716 mov [0x0096D190], edi
    CallAt(c, 0x00292FE0, 0x00375721);  // 0037571C call 0x00292FE0
    c.edx = 0x836F5Cu;  // 00375721 mov edx, 0x836F5C
    W32(0x96D194u, c.eax);  // 00375726 mov [0x0096D194], eax
    W32(0x96D198u, 0x836F48u);  // 0037572B mov dword ptr [0x0096D198], 0x836F48
    W32(0x96D19Cu, c.esi);  // 00375735 mov [0x0096D19C], esi
    W32(0x96D1A0u, c.esi);  // 0037573B mov [0x0096D1A0], esi
    W32(0x96D1A4u, c.esi);  // 00375741 mov [0x0096D1A4], esi
    W32(0x96D1A8u, c.esi);  // 00375747 mov [0x0096D1A8], esi
    W32(0x96D1ACu, c.esi);  // 0037574D mov [0x0096D1AC], esi
    W32(0x96D1B0u, c.esi);  // 00375753 mov [0x0096D1B0], esi
    W32(0x96D1B4u, c.edi);  // 00375759 mov [0x0096D1B4], edi
    W32(0x96D1B8u, c.edi);  // 0037575F mov [0x0096D1B8], edi
    W32(0x96D1BCu, c.edi);  // 00375765 mov [0x0096D1BC], edi
    W32(0x96D1C0u, c.edi);  // 0037576B mov [0x0096D1C0], edi
    W32(0x96D1C4u, c.edi);  // 00375771 mov [0x0096D1C4], edi
    CallAt(c, 0x00292FE0, 0x0037577C);  // 00375777 call 0x00292FE0
    c.edx = 0x836F70u;  // 0037577C mov edx, 0x836F70
    W32(0x96D1C8u, c.eax);  // 00375781 mov [0x0096D1C8], eax
    W32(0x96D1CCu, 0x836F5Cu);  // 00375786 mov dword ptr [0x0096D1CC], 0x836F5C
    W32(0x96D1D0u, c.esi);  // 00375790 mov [0x0096D1D0], esi
    W32(0x96D1D4u, c.esi);  // 00375796 mov [0x0096D1D4], esi
    W32(0x96D1D8u, c.esi);  // 0037579C mov [0x0096D1D8], esi
    W32(0x96D1DCu, c.esi);  // 003757A2 mov [0x0096D1DC], esi
    W32(0x96D1E0u, c.esi);  // 003757A8 mov [0x0096D1E0], esi
    W32(0x96D1E4u, c.esi);  // 003757AE mov [0x0096D1E4], esi
    W32(0x96D1E8u, c.edi);  // 003757B4 mov [0x0096D1E8], edi
    W32(0x96D1ECu, c.edi);  // 003757BA mov [0x0096D1EC], edi
    W32(0x96D1F0u, c.edi);  // 003757C0 mov [0x0096D1F0], edi
    W32(0x96D1F4u, c.edi);  // 003757C6 mov [0x0096D1F4], edi
    W32(0x96D1F8u, c.edi);  // 003757CC mov [0x0096D1F8], edi
    CallAt(c, 0x00292FE0, 0x003757D7);  // 003757D2 call 0x00292FE0
    W32(0x96D1FCu, c.eax);  // 003757D7 mov [0x0096D1FC], eax
    c.edx = 0x836F84u;  // 003757DC mov edx, 0x836F84
    W32(0x96D200u, 0x836F70u);  // 003757E1 mov dword ptr [0x0096D200], 0x836F70
    W32(0x96D204u, c.esi);  // 003757EB mov [0x0096D204], esi
    W32(0x96D208u, c.esi);  // 003757F1 mov [0x0096D208], esi
    W32(0x96D20Cu, c.esi);  // 003757F7 mov [0x0096D20C], esi
    W32(0x96D210u, c.esi);  // 003757FD mov [0x0096D210], esi
    W32(0x96D214u, c.esi);  // 00375803 mov [0x0096D214], esi
    W32(0x96D218u, c.esi);  // 00375809 mov [0x0096D218], esi
    W32(0x96D21Cu, c.edi);  // 0037580F mov [0x0096D21C], edi
    W32(0x96D220u, c.edi);  // 00375815 mov [0x0096D220], edi
    W32(0x96D224u, c.edi);  // 0037581B mov [0x0096D224], edi
    W32(0x96D228u, c.edi);  // 00375821 mov [0x0096D228], edi
    W32(0x96D22Cu, c.edi);  // 00375827 mov [0x0096D22C], edi
    CallAt(c, 0x00292FE0, 0x00375832);  // 0037582D call 0x00292FE0
    c.edx = 0x836F98u;  // 00375832 mov edx, 0x836F98
    W32(0x96D230u, c.eax);  // 00375837 mov [0x0096D230], eax
    W32(0x96D234u, 0x836F84u);  // 0037583C mov dword ptr [0x0096D234], 0x836F84
    W32(0x96D238u, c.esi);  // 00375846 mov [0x0096D238], esi
    W32(0x96D23Cu, c.esi);  // 0037584C mov [0x0096D23C], esi
    W32(0x96D240u, c.esi);  // 00375852 mov [0x0096D240], esi
    W32(0x96D244u, c.esi);  // 00375858 mov [0x0096D244], esi
    W32(0x96D248u, c.esi);  // 0037585E mov [0x0096D248], esi
    W32(0x96D24Cu, c.esi);  // 00375864 mov [0x0096D24C], esi
    W32(0x96D250u, c.edi);  // 0037586A mov [0x0096D250], edi
    W32(0x96D254u, c.edi);  // 00375870 mov [0x0096D254], edi
    W32(0x96D258u, c.edi);  // 00375876 mov [0x0096D258], edi
    W32(0x96D25Cu, c.edi);  // 0037587C mov [0x0096D25C], edi
    W32(0x96D260u, c.edi);  // 00375882 mov [0x0096D260], edi
    CallAt(c, 0x00292FE0, 0x0037588D);  // 00375888 call 0x00292FE0
    c.edx = 0x836FACu;  // 0037588D mov edx, 0x836FAC
    W32(0x96D264u, c.eax);  // 00375892 mov [0x0096D264], eax
    W32(0x96D268u, 0x836F98u);  // 00375897 mov dword ptr [0x0096D268], 0x836F98
    W32(0x96D26Cu, c.esi);  // 003758A1 mov [0x0096D26C], esi
    W32(0x96D270u, c.esi);  // 003758A7 mov [0x0096D270], esi
    W32(0x96D274u, c.esi);  // 003758AD mov [0x0096D274], esi
    W32(0x96D278u, c.esi);  // 003758B3 mov [0x0096D278], esi
    W32(0x96D27Cu, c.esi);  // 003758B9 mov [0x0096D27C], esi
    W32(0x96D280u, c.esi);  // 003758BF mov [0x0096D280], esi
    W32(0x96D284u, c.edi);  // 003758C5 mov [0x0096D284], edi
    W32(0x96D288u, c.edi);  // 003758CB mov [0x0096D288], edi
    W32(0x96D28Cu, c.edi);  // 003758D1 mov [0x0096D28C], edi
    W32(0x96D290u, c.edi);  // 003758D7 mov [0x0096D290], edi
    W32(0x96D294u, c.edi);  // 003758DD mov [0x0096D294], edi
    CallAt(c, 0x00292FE0, 0x003758E8);  // 003758E3 call 0x00292FE0
    c.edx = 0x836FC0u;  // 003758E8 mov edx, 0x836FC0
    W32(0x96D298u, c.eax);  // 003758ED mov [0x0096D298], eax
    W32(0x96D29Cu, 0x836FACu);  // 003758F2 mov dword ptr [0x0096D29C], 0x836FAC
    W32(0x96D2A0u, c.esi);  // 003758FC mov [0x0096D2A0], esi
    W32(0x96D2A4u, c.esi);  // 00375902 mov [0x0096D2A4], esi
    W32(0x96D2A8u, c.esi);  // 00375908 mov [0x0096D2A8], esi
    W32(0x96D2ACu, c.esi);  // 0037590E mov [0x0096D2AC], esi
    W32(0x96D2B0u, c.esi);  // 00375914 mov [0x0096D2B0], esi
    W32(0x96D2B4u, c.esi);  // 0037591A mov [0x0096D2B4], esi
    W32(0x96D2B8u, c.edi);  // 00375920 mov [0x0096D2B8], edi
    W32(0x96D2BCu, c.edi);  // 00375926 mov [0x0096D2BC], edi
    W32(0x96D2C0u, c.edi);  // 0037592C mov [0x0096D2C0], edi
    W32(0x96D2C4u, c.edi);  // 00375932 mov [0x0096D2C4], edi
    W32(0x96D2C8u, c.edi);  // 00375938 mov [0x0096D2C8], edi
    CallAt(c, 0x00292FE0, 0x00375943);  // 0037593E call 0x00292FE0
    c.edx = 0x836FD4u;  // 00375943 mov edx, 0x836FD4
    W32(0x96D2CCu, c.eax);  // 00375948 mov [0x0096D2CC], eax
    W32(0x96D2D0u, 0x836FC0u);  // 0037594D mov dword ptr [0x0096D2D0], 0x836FC0
    W32(0x96D2D4u, c.esi);  // 00375957 mov [0x0096D2D4], esi
    W32(0x96D2D8u, c.esi);  // 0037595D mov [0x0096D2D8], esi
    W32(0x96D2DCu, c.esi);  // 00375963 mov [0x0096D2DC], esi
    W32(0x96D2E0u, c.esi);  // 00375969 mov [0x0096D2E0], esi
    W32(0x96D2E4u, c.esi);  // 0037596F mov [0x0096D2E4], esi
    W32(0x96D2E8u, c.esi);  // 00375975 mov [0x0096D2E8], esi
    W32(0x96D2ECu, c.edi);  // 0037597B mov [0x0096D2EC], edi
    W32(0x96D2F0u, c.edi);  // 00375981 mov [0x0096D2F0], edi
    W32(0x96D2F4u, c.edi);  // 00375987 mov [0x0096D2F4], edi
    W32(0x96D2F8u, c.edi);  // 0037598D mov [0x0096D2F8], edi
    W32(0x96D2FCu, c.edi);  // 00375993 mov [0x0096D2FC], edi
    CallAt(c, 0x00292FE0, 0x0037599E);  // 00375999 call 0x00292FE0
    W32(0x96D300u, c.eax);  // 0037599E mov [0x0096D300], eax
    W32(0x96D304u, 0x836FD4u);  // 003759A3 mov dword ptr [0x0096D304], 0x836FD4
    W32(0x96D308u, c.esi);  // 003759AD mov [0x0096D308], esi
    W32(0x96D30Cu, c.esi);  // 003759B3 mov [0x0096D30C], esi
    W32(0x96D310u, c.esi);  // 003759B9 mov [0x0096D310], esi
    W32(0x96D314u, c.esi);  // 003759BF mov [0x0096D314], esi
    W32(0x96D318u, c.esi);  // 003759C5 mov [0x0096D318], esi
    c.edx = 0x836FE8u;  // 003759CB mov edx, 0x836FE8
    W32(0x96D31Cu, c.esi);  // 003759D0 mov [0x0096D31C], esi
    W32(0x96D320u, c.edi);  // 003759D6 mov [0x0096D320], edi
    W32(0x96D324u, c.edi);  // 003759DC mov [0x0096D324], edi
    W32(0x96D328u, c.edi);  // 003759E2 mov [0x0096D328], edi
    W32(0x96D32Cu, c.edi);  // 003759E8 mov [0x0096D32C], edi
    W32(0x96D330u, c.edi);  // 003759EE mov [0x0096D330], edi
    CallAt(c, 0x00292FE0, 0x003759F9);  // 003759F4 call 0x00292FE0
    c.edx = 0x836FFCu;  // 003759F9 mov edx, 0x836FFC
    W32(0x96D334u, c.eax);  // 003759FE mov [0x0096D334], eax
    W32(0x96D338u, 0x836FE8u);  // 00375A03 mov dword ptr [0x0096D338], 0x836FE8
    W32(0x96D33Cu, c.esi);  // 00375A0D mov [0x0096D33C], esi
    W32(0x96D340u, c.esi);  // 00375A13 mov [0x0096D340], esi
    W32(0x96D344u, c.esi);  // 00375A19 mov [0x0096D344], esi
    W32(0x96D348u, c.esi);  // 00375A1F mov [0x0096D348], esi
    W32(0x96D34Cu, c.esi);  // 00375A25 mov [0x0096D34C], esi
    W32(0x96D350u, c.esi);  // 00375A2B mov [0x0096D350], esi
    W32(0x96D354u, c.edi);  // 00375A31 mov [0x0096D354], edi
    W32(0x96D358u, c.edi);  // 00375A37 mov [0x0096D358], edi
    W32(0x96D35Cu, c.edi);  // 00375A3D mov [0x0096D35C], edi
    W32(0x96D360u, c.edi);  // 00375A43 mov [0x0096D360], edi
    W32(0x96D364u, c.edi);  // 00375A49 mov [0x0096D364], edi
    CallAt(c, 0x00292FE0, 0x00375A54);  // 00375A4F call 0x00292FE0
    c.edx = 0x837010u;  // 00375A54 mov edx, 0x837010
    W32(0x96D368u, c.eax);  // 00375A59 mov [0x0096D368], eax
    W32(0x96D36Cu, 0x836FFCu);  // 00375A5E mov dword ptr [0x0096D36C], 0x836FFC
    W32(0x96D370u, c.esi);  // 00375A68 mov [0x0096D370], esi
    W32(0x96D374u, c.esi);  // 00375A6E mov [0x0096D374], esi
    W32(0x96D378u, c.esi);  // 00375A74 mov [0x0096D378], esi
    W32(0x96D37Cu, c.esi);  // 00375A7A mov [0x0096D37C], esi
    W32(0x96D380u, c.esi);  // 00375A80 mov [0x0096D380], esi
    W32(0x96D384u, c.esi);  // 00375A86 mov [0x0096D384], esi
    W32(0x96D388u, c.edi);  // 00375A8C mov [0x0096D388], edi
    W32(0x96D38Cu, c.edi);  // 00375A92 mov [0x0096D38C], edi
    W32(0x96D390u, c.edi);  // 00375A98 mov [0x0096D390], edi
    W32(0x96D394u, c.edi);  // 00375A9E mov [0x0096D394], edi
    W32(0x96D398u, c.edi);  // 00375AA4 mov [0x0096D398], edi
    CallAt(c, 0x00292FE0, 0x00375AAF);  // 00375AAA call 0x00292FE0
    c.edx = 0x837024u;  // 00375AAF mov edx, 0x837024
    W32(0x96D39Cu, c.eax);  // 00375AB4 mov [0x0096D39C], eax
    W32(0x96D3A0u, 0x837010u);  // 00375AB9 mov dword ptr [0x0096D3A0], 0x837010
    W32(0x96D3A4u, c.esi);  // 00375AC3 mov [0x0096D3A4], esi
    W32(0x96D3A8u, c.esi);  // 00375AC9 mov [0x0096D3A8], esi
    W32(0x96D3ACu, c.esi);  // 00375ACF mov [0x0096D3AC], esi
    W32(0x96D3B0u, c.esi);  // 00375AD5 mov [0x0096D3B0], esi
    W32(0x96D3B4u, c.esi);  // 00375ADB mov [0x0096D3B4], esi
    W32(0x96D3B8u, c.esi);  // 00375AE1 mov [0x0096D3B8], esi
    W32(0x96D3BCu, c.edi);  // 00375AE7 mov [0x0096D3BC], edi
    W32(0x96D3C0u, c.edi);  // 00375AED mov [0x0096D3C0], edi
    W32(0x96D3C4u, c.edi);  // 00375AF3 mov [0x0096D3C4], edi
    W32(0x96D3C8u, c.edi);  // 00375AF9 mov [0x0096D3C8], edi
    W32(0x96D3CCu, c.edi);  // 00375AFF mov [0x0096D3CC], edi
    CallAt(c, 0x00292FE0, 0x00375B0A);  // 00375B05 call 0x00292FE0
    c.edx = 0x837038u;  // 00375B0A mov edx, 0x837038
    W32(0x96D3D0u, c.eax);  // 00375B0F mov [0x0096D3D0], eax
    W32(0x96D3D4u, 0x837024u);  // 00375B14 mov dword ptr [0x0096D3D4], 0x837024
    W32(0x96D3D8u, c.esi);  // 00375B1E mov [0x0096D3D8], esi
    W32(0x96D3DCu, c.esi);  // 00375B24 mov [0x0096D3DC], esi
    W32(0x96D3E0u, c.esi);  // 00375B2A mov [0x0096D3E0], esi
    W32(0x96D3E4u, c.esi);  // 00375B30 mov [0x0096D3E4], esi
    W32(0x96D3E8u, c.esi);  // 00375B36 mov [0x0096D3E8], esi
    W32(0x96D3ECu, c.esi);  // 00375B3C mov [0x0096D3EC], esi
    W32(0x96D3F0u, c.edi);  // 00375B42 mov [0x0096D3F0], edi
    W32(0x96D3F4u, c.edi);  // 00375B48 mov [0x0096D3F4], edi
    W32(0x96D3F8u, c.edi);  // 00375B4E mov [0x0096D3F8], edi
    W32(0x96D3FCu, c.edi);  // 00375B54 mov [0x0096D3FC], edi
    W32(0x96D400u, c.edi);  // 00375B5A mov [0x0096D400], edi
    CallAt(c, 0x00292FE0, 0x00375B65);  // 00375B60 call 0x00292FE0
    W32(0x96D404u, c.eax);  // 00375B65 mov [0x0096D404], eax
    W32(0x96D408u, 0x837038u);  // 00375B6A mov dword ptr [0x0096D408], 0x837038
    W32(0x96D40Cu, c.esi);  // 00375B74 mov [0x0096D40C], esi
    W32(0x96D410u, c.esi);  // 00375B7A mov [0x0096D410], esi
    W32(0x96D414u, c.esi);  // 00375B80 mov [0x0096D414], esi
    W32(0x96D418u, c.esi);  // 00375B86 mov [0x0096D418], esi
    W32(0x96D41Cu, c.esi);  // 00375B8C mov [0x0096D41C], esi
    W32(0x96D420u, c.esi);  // 00375B92 mov [0x0096D420], esi
    W32(0x96D424u, c.edi);  // 00375B98 mov [0x0096D424], edi
    W32(0x96D428u, c.edi);  // 00375B9E mov [0x0096D428], edi
    W32(0x96D42Cu, c.edi);  // 00375BA4 mov [0x0096D42C], edi
    W32(0x96D430u, c.edi);  // 00375BAA mov [0x0096D430], edi
    W32(0x96D434u, c.edi);  // 00375BB0 mov [0x0096D434], edi
    c.edx = 0x83704Cu;  // 00375BB6 mov edx, 0x83704C
    CallAt(c, 0x00292FE0, 0x00375BC0);  // 00375BBB call 0x00292FE0
    c.edx = 0x837060u;  // 00375BC0 mov edx, 0x837060
    W32(0x96D438u, c.eax);  // 00375BC5 mov [0x0096D438], eax
    W32(0x96D43Cu, 0x83704Cu);  // 00375BCA mov dword ptr [0x0096D43C], 0x83704C
    W32(0x96D440u, c.esi);  // 00375BD4 mov [0x0096D440], esi
    W32(0x96D444u, c.esi);  // 00375BDA mov [0x0096D444], esi
    W32(0x96D448u, c.esi);  // 00375BE0 mov [0x0096D448], esi
    W32(0x96D44Cu, c.esi);  // 00375BE6 mov [0x0096D44C], esi
    W32(0x96D450u, c.esi);  // 00375BEC mov [0x0096D450], esi
    W32(0x96D454u, c.esi);  // 00375BF2 mov [0x0096D454], esi
    W32(0x96D458u, c.edi);  // 00375BF8 mov [0x0096D458], edi
    W32(0x96D45Cu, c.edi);  // 00375BFE mov [0x0096D45C], edi
    W32(0x96D460u, c.edi);  // 00375C04 mov [0x0096D460], edi
    W32(0x96D464u, c.edi);  // 00375C0A mov [0x0096D464], edi
    W32(0x96D468u, c.edi);  // 00375C10 mov [0x0096D468], edi
    CallAt(c, 0x00292FE0, 0x00375C1B);  // 00375C16 call 0x00292FE0
    c.edx = 0x837074u;  // 00375C1B mov edx, 0x837074
    W32(0x96D46Cu, c.eax);  // 00375C20 mov [0x0096D46C], eax
    W32(0x96D470u, 0x837060u);  // 00375C25 mov dword ptr [0x0096D470], 0x837060
    W32(0x96D474u, c.esi);  // 00375C2F mov [0x0096D474], esi
    W32(0x96D478u, c.esi);  // 00375C35 mov [0x0096D478], esi
    W32(0x96D47Cu, c.esi);  // 00375C3B mov [0x0096D47C], esi
    W32(0x96D480u, c.esi);  // 00375C41 mov [0x0096D480], esi
    W32(0x96D484u, c.esi);  // 00375C47 mov [0x0096D484], esi
    W32(0x96D488u, c.esi);  // 00375C4D mov [0x0096D488], esi
    W32(0x96D48Cu, c.edi);  // 00375C53 mov [0x0096D48C], edi
    W32(0x96D490u, c.edi);  // 00375C59 mov [0x0096D490], edi
    W32(0x96D494u, c.edi);  // 00375C5F mov [0x0096D494], edi
    W32(0x96D498u, c.edi);  // 00375C65 mov [0x0096D498], edi
    W32(0x96D49Cu, c.edi);  // 00375C6B mov [0x0096D49C], edi
    CallAt(c, 0x00292FE0, 0x00375C76);  // 00375C71 call 0x00292FE0
    c.edx = 0x837088u;  // 00375C76 mov edx, 0x837088
    W32(0x96D4A0u, c.eax);  // 00375C7B mov [0x0096D4A0], eax
    W32(0x96D4A4u, 0x837074u);  // 00375C80 mov dword ptr [0x0096D4A4], 0x837074
    W32(0x96D4A8u, c.esi);  // 00375C8A mov [0x0096D4A8], esi
    W32(0x96D4ACu, c.esi);  // 00375C90 mov [0x0096D4AC], esi
    W32(0x96D4B0u, c.esi);  // 00375C96 mov [0x0096D4B0], esi
    W32(0x96D4B4u, c.esi);  // 00375C9C mov [0x0096D4B4], esi
    W32(0x96D4B8u, c.esi);  // 00375CA2 mov [0x0096D4B8], esi
    W32(0x96D4BCu, c.esi);  // 00375CA8 mov [0x0096D4BC], esi
    W32(0x96D4C0u, c.edi);  // 00375CAE mov [0x0096D4C0], edi
    W32(0x96D4C4u, c.edi);  // 00375CB4 mov [0x0096D4C4], edi
    W32(0x96D4C8u, c.edi);  // 00375CBA mov [0x0096D4C8], edi
    W32(0x96D4CCu, c.edi);  // 00375CC0 mov [0x0096D4CC], edi
    W32(0x96D4D0u, c.edi);  // 00375CC6 mov [0x0096D4D0], edi
    CallAt(c, 0x00292FE0, 0x00375CD1);  // 00375CCC call 0x00292FE0
    c.edx = 0x83709Cu;  // 00375CD1 mov edx, 0x83709C
    W32(0x96D4D4u, c.eax);  // 00375CD6 mov [0x0096D4D4], eax
    W32(0x96D4D8u, 0x837088u);  // 00375CDB mov dword ptr [0x0096D4D8], 0x837088
    W32(0x96D4DCu, c.esi);  // 00375CE5 mov [0x0096D4DC], esi
    W32(0x96D4E0u, c.esi);  // 00375CEB mov [0x0096D4E0], esi
    W32(0x96D4E4u, c.esi);  // 00375CF1 mov [0x0096D4E4], esi
    W32(0x96D4E8u, c.esi);  // 00375CF7 mov [0x0096D4E8], esi
    W32(0x96D4ECu, c.esi);  // 00375CFD mov [0x0096D4EC], esi
    W32(0x96D4F0u, c.esi);  // 00375D03 mov [0x0096D4F0], esi
    W32(0x96D4F4u, c.edi);  // 00375D09 mov [0x0096D4F4], edi
    W32(0x96D4F8u, c.edi);  // 00375D0F mov [0x0096D4F8], edi
    W32(0x96D4FCu, c.edi);  // 00375D15 mov [0x0096D4FC], edi
    W32(0x96D500u, c.edi);  // 00375D1B mov [0x0096D500], edi
    W32(0x96D504u, c.edi);  // 00375D21 mov [0x0096D504], edi
    CallAt(c, 0x00292FE0, 0x00375D2C);  // 00375D27 call 0x00292FE0
    c.edx = 0x8370B0u;  // 00375D2C mov edx, 0x8370B0
    W32(0x96D508u, c.eax);  // 00375D31 mov [0x0096D508], eax
    W32(0x96D50Cu, 0x83709Cu);  // 00375D36 mov dword ptr [0x0096D50C], 0x83709C
    W32(0x96D510u, c.esi);  // 00375D40 mov [0x0096D510], esi
    W32(0x96D514u, c.esi);  // 00375D46 mov [0x0096D514], esi
    W32(0x96D518u, c.esi);  // 00375D4C mov [0x0096D518], esi
    W32(0x96D51Cu, c.esi);  // 00375D52 mov [0x0096D51C], esi
    W32(0x96D520u, c.esi);  // 00375D58 mov [0x0096D520], esi
    W32(0x96D524u, c.esi);  // 00375D5E mov [0x0096D524], esi
    W32(0x96D528u, c.edi);  // 00375D64 mov [0x0096D528], edi
    W32(0x96D52Cu, c.edi);  // 00375D6A mov [0x0096D52C], edi
    W32(0x96D530u, c.edi);  // 00375D70 mov [0x0096D530], edi
    W32(0x96D534u, c.edi);  // 00375D76 mov [0x0096D534], edi
    W32(0x96D538u, c.edi);  // 00375D7C mov [0x0096D538], edi
    CallAt(c, 0x00292FE0, 0x00375D87);  // 00375D82 call 0x00292FE0
    W32(0x96D53Cu, c.eax);  // 00375D87 mov [0x0096D53C], eax
    W32(0x96D540u, 0x8370B0u);  // 00375D8C mov dword ptr [0x0096D540], 0x8370B0
    W32(0x96D544u, c.esi);  // 00375D96 mov [0x0096D544], esi
    W32(0x96D548u, c.esi);  // 00375D9C mov [0x0096D548], esi
    c.edx = 0x8370C4u;  // 00375DA2 mov edx, 0x8370C4
    W32(0x96D54Cu, c.esi);  // 00375DA7 mov [0x0096D54C], esi
    W32(0x96D550u, c.esi);  // 00375DAD mov [0x0096D550], esi
    W32(0x96D554u, c.esi);  // 00375DB3 mov [0x0096D554], esi
    W32(0x96D558u, c.esi);  // 00375DB9 mov [0x0096D558], esi
    W32(0x96D55Cu, c.edi);  // 00375DBF mov [0x0096D55C], edi
    W32(0x96D560u, c.edi);  // 00375DC5 mov [0x0096D560], edi
    W32(0x96D564u, c.edi);  // 00375DCB mov [0x0096D564], edi
    W32(0x96D568u, c.edi);  // 00375DD1 mov [0x0096D568], edi
    W32(0x96D56Cu, c.edi);  // 00375DD7 mov [0x0096D56C], edi
    CallAt(c, 0x00292FE0, 0x00375DE2);  // 00375DDD call 0x00292FE0
    c.edx = 0x8370D8u;  // 00375DE2 mov edx, 0x8370D8
    W32(0x96D570u, c.eax);  // 00375DE7 mov [0x0096D570], eax
    W32(0x96D574u, 0x8370C4u);  // 00375DEC mov dword ptr [0x0096D574], 0x8370C4
    W32(0x96D578u, c.esi);  // 00375DF6 mov [0x0096D578], esi
    W32(0x96D57Cu, c.esi);  // 00375DFC mov [0x0096D57C], esi
    W32(0x96D580u, c.esi);  // 00375E02 mov [0x0096D580], esi
    W32(0x96D584u, c.esi);  // 00375E08 mov [0x0096D584], esi
    W32(0x96D588u, c.esi);  // 00375E0E mov [0x0096D588], esi
    W32(0x96D58Cu, c.esi);  // 00375E14 mov [0x0096D58C], esi
    W32(0x96D590u, c.edi);  // 00375E1A mov [0x0096D590], edi
    W32(0x96D594u, c.edi);  // 00375E20 mov [0x0096D594], edi
    W32(0x96D598u, c.edi);  // 00375E26 mov [0x0096D598], edi
    W32(0x96D59Cu, c.edi);  // 00375E2C mov [0x0096D59C], edi
    W32(0x96D5A0u, c.edi);  // 00375E32 mov [0x0096D5A0], edi
    CallAt(c, 0x00292FE0, 0x00375E3D);  // 00375E38 call 0x00292FE0
    c.edx = 0x8370ECu;  // 00375E3D mov edx, 0x8370EC
    W32(0x96D5A4u, c.eax);  // 00375E42 mov [0x0096D5A4], eax
    W32(0x96D5A8u, 0x8370D8u);  // 00375E47 mov dword ptr [0x0096D5A8], 0x8370D8
    W32(0x96D5ACu, c.esi);  // 00375E51 mov [0x0096D5AC], esi
    W32(0x96D5B0u, c.esi);  // 00375E57 mov [0x0096D5B0], esi
    W32(0x96D5B4u, c.esi);  // 00375E5D mov [0x0096D5B4], esi
    W32(0x96D5B8u, c.esi);  // 00375E63 mov [0x0096D5B8], esi
    W32(0x96D5BCu, c.esi);  // 00375E69 mov [0x0096D5BC], esi
    W32(0x96D5C0u, c.esi);  // 00375E6F mov [0x0096D5C0], esi
    W32(0x96D5C4u, c.edi);  // 00375E75 mov [0x0096D5C4], edi
    W32(0x96D5C8u, c.edi);  // 00375E7B mov [0x0096D5C8], edi
    W32(0x96D5CCu, c.edi);  // 00375E81 mov [0x0096D5CC], edi
    W32(0x96D5D0u, c.edi);  // 00375E87 mov [0x0096D5D0], edi
    W32(0x96D5D4u, c.edi);  // 00375E8D mov [0x0096D5D4], edi
    CallAt(c, 0x00292FE0, 0x00375E98);  // 00375E93 call 0x00292FE0
    c.edx = 0x837100u;  // 00375E98 mov edx, 0x837100
    W32(0x96D5D8u, c.eax);  // 00375E9D mov [0x0096D5D8], eax
    W32(0x96D5DCu, 0x8370ECu);  // 00375EA2 mov dword ptr [0x0096D5DC], 0x8370EC
    W32(0x96D5E0u, c.esi);  // 00375EAC mov [0x0096D5E0], esi
    W32(0x96D5E4u, c.esi);  // 00375EB2 mov [0x0096D5E4], esi
    W32(0x96D5E8u, c.esi);  // 00375EB8 mov [0x0096D5E8], esi
    W32(0x96D5ECu, c.esi);  // 00375EBE mov [0x0096D5EC], esi
    W32(0x96D5F0u, c.esi);  // 00375EC4 mov [0x0096D5F0], esi
    W32(0x96D5F4u, c.esi);  // 00375ECA mov [0x0096D5F4], esi
    W32(0x96D5F8u, c.edi);  // 00375ED0 mov [0x0096D5F8], edi
    W32(0x96D5FCu, c.edi);  // 00375ED6 mov [0x0096D5FC], edi
    W32(0x96D600u, c.edi);  // 00375EDC mov [0x0096D600], edi
    W32(0x96D604u, c.edi);  // 00375EE2 mov [0x0096D604], edi
    W32(0x96D608u, c.edi);  // 00375EE8 mov [0x0096D608], edi
    CallAt(c, 0x00292FE0, 0x00375EF3);  // 00375EEE call 0x00292FE0
    c.edx = 0x837114u;  // 00375EF3 mov edx, 0x837114
    W32(0x96D60Cu, c.eax);  // 00375EF8 mov [0x0096D60C], eax
    W32(0x96D610u, 0x837100u);  // 00375EFD mov dword ptr [0x0096D610], 0x837100
    W32(0x96D614u, c.esi);  // 00375F07 mov [0x0096D614], esi
    W32(0x96D618u, c.esi);  // 00375F0D mov [0x0096D618], esi
    W32(0x96D61Cu, c.esi);  // 00375F13 mov [0x0096D61C], esi
    W32(0x96D620u, c.esi);  // 00375F19 mov [0x0096D620], esi
    W32(0x96D624u, c.esi);  // 00375F1F mov [0x0096D624], esi
    W32(0x96D628u, c.esi);  // 00375F25 mov [0x0096D628], esi
    W32(0x96D62Cu, c.edi);  // 00375F2B mov [0x0096D62C], edi
    W32(0x96D630u, c.edi);  // 00375F31 mov [0x0096D630], edi
    W32(0x96D634u, c.edi);  // 00375F37 mov [0x0096D634], edi
    W32(0x96D638u, c.edi);  // 00375F3D mov [0x0096D638], edi
    W32(0x96D63Cu, c.edi);  // 00375F43 mov [0x0096D63C], edi
    CallAt(c, 0x00292FE0, 0x00375F4E);  // 00375F49 call 0x00292FE0
    W32(0x96D640u, c.eax);  // 00375F4E mov [0x0096D640], eax
    W32(0x96D644u, 0x837114u);  // 00375F53 mov dword ptr [0x0096D644], 0x837114
    W32(0x96D648u, c.esi);  // 00375F5D mov [0x0096D648], esi
    W32(0x96D64Cu, c.esi);  // 00375F63 mov [0x0096D64C], esi
    W32(0x96D650u, c.esi);  // 00375F69 mov [0x0096D650], esi
    W32(0x96D654u, c.esi);  // 00375F6F mov [0x0096D654], esi
    W32(0x96D658u, c.esi);  // 00375F75 mov [0x0096D658], esi
    W32(0x96D65Cu, c.esi);  // 00375F7B mov [0x0096D65C], esi
    W32(0x96D660u, c.edi);  // 00375F81 mov [0x0096D660], edi
    W32(0x96D664u, c.edi);  // 00375F87 mov [0x0096D664], edi
    c.edx = 0x837128u;  // 00375F8D mov edx, 0x837128
    W32(0x96D668u, c.edi);  // 00375F92 mov [0x0096D668], edi
    W32(0x96D66Cu, c.edi);  // 00375F98 mov [0x0096D66C], edi
    W32(0x96D670u, c.edi);  // 00375F9E mov [0x0096D670], edi
    CallAt(c, 0x00292FE0, 0x00375FA9);  // 00375FA4 call 0x00292FE0
    c.edx = 0x83713Cu;  // 00375FA9 mov edx, 0x83713C
    W32(0x96D674u, c.eax);  // 00375FAE mov [0x0096D674], eax
    W32(0x96D678u, 0x837128u);  // 00375FB3 mov dword ptr [0x0096D678], 0x837128
    W32(0x96D67Cu, c.esi);  // 00375FBD mov [0x0096D67C], esi
    W32(0x96D680u, c.esi);  // 00375FC3 mov [0x0096D680], esi
    W32(0x96D684u, c.esi);  // 00375FC9 mov [0x0096D684], esi
    W32(0x96D688u, c.esi);  // 00375FCF mov [0x0096D688], esi
    W32(0x96D68Cu, c.esi);  // 00375FD5 mov [0x0096D68C], esi
    W32(0x96D690u, c.esi);  // 00375FDB mov [0x0096D690], esi
    W32(0x96D694u, c.edi);  // 00375FE1 mov [0x0096D694], edi
    W32(0x96D698u, c.edi);  // 00375FE7 mov [0x0096D698], edi
    W32(0x96D69Cu, c.edi);  // 00375FED mov [0x0096D69C], edi
    W32(0x96D6A0u, c.edi);  // 00375FF3 mov [0x0096D6A0], edi
    W32(0x96D6A4u, c.edi);  // 00375FF9 mov [0x0096D6A4], edi
    CallAt(c, 0x00292FE0, 0x00376004);  // 00375FFF call 0x00292FE0
    c.edx = 0x837150u;  // 00376004 mov edx, 0x837150
    W32(0x96D6A8u, c.eax);  // 00376009 mov [0x0096D6A8], eax
    W32(0x96D6ACu, 0x83713Cu);  // 0037600E mov dword ptr [0x0096D6AC], 0x83713C
    W32(0x96D6B0u, c.esi);  // 00376018 mov [0x0096D6B0], esi
    W32(0x96D6B4u, c.esi);  // 0037601E mov [0x0096D6B4], esi
    W32(0x96D6B8u, c.esi);  // 00376024 mov [0x0096D6B8], esi
    W32(0x96D6BCu, c.esi);  // 0037602A mov [0x0096D6BC], esi
    W32(0x96D6C0u, c.esi);  // 00376030 mov [0x0096D6C0], esi
    W32(0x96D6C4u, c.esi);  // 00376036 mov [0x0096D6C4], esi
    W32(0x96D6C8u, c.edi);  // 0037603C mov [0x0096D6C8], edi
    W32(0x96D6CCu, c.edi);  // 00376042 mov [0x0096D6CC], edi
    W32(0x96D6D0u, c.edi);  // 00376048 mov [0x0096D6D0], edi
    W32(0x96D6D4u, c.edi);  // 0037604E mov [0x0096D6D4], edi
    W32(0x96D6D8u, c.edi);  // 00376054 mov [0x0096D6D8], edi
    CallAt(c, 0x00292FE0, 0x0037605F);  // 0037605A call 0x00292FE0
    c.edx = 0x837164u;  // 0037605F mov edx, 0x837164
    W32(0x96D6DCu, c.eax);  // 00376064 mov [0x0096D6DC], eax
    W32(0x96D6E0u, 0x837150u);  // 00376069 mov dword ptr [0x0096D6E0], 0x837150
    W32(0x96D6E4u, c.esi);  // 00376073 mov [0x0096D6E4], esi
    W32(0x96D6E8u, c.esi);  // 00376079 mov [0x0096D6E8], esi
    W32(0x96D6ECu, c.esi);  // 0037607F mov [0x0096D6EC], esi
    W32(0x96D6F0u, c.esi);  // 00376085 mov [0x0096D6F0], esi
    W32(0x96D6F4u, c.esi);  // 0037608B mov [0x0096D6F4], esi
    W32(0x96D6F8u, c.esi);  // 00376091 mov [0x0096D6F8], esi
    W32(0x96D6FCu, c.edi);  // 00376097 mov [0x0096D6FC], edi
    W32(0x96D700u, c.edi);  // 0037609D mov [0x0096D700], edi
    W32(0x96D704u, c.edi);  // 003760A3 mov [0x0096D704], edi
    W32(0x96D708u, c.edi);  // 003760A9 mov [0x0096D708], edi
    W32(0x96D70Cu, c.edi);  // 003760AF mov [0x0096D70C], edi
    CallAt(c, 0x00292FE0, 0x003760BA);  // 003760B5 call 0x00292FE0
    c.edx = 0x837178u;  // 003760BA mov edx, 0x837178
    W32(0x96D710u, c.eax);  // 003760BF mov [0x0096D710], eax
    W32(0x96D714u, 0x837164u);  // 003760C4 mov dword ptr [0x0096D714], 0x837164
    W32(0x96D718u, c.esi);  // 003760CE mov [0x0096D718], esi
    W32(0x96D71Cu, c.esi);  // 003760D4 mov [0x0096D71C], esi
    W32(0x96D720u, c.esi);  // 003760DA mov [0x0096D720], esi
    W32(0x96D724u, c.esi);  // 003760E0 mov [0x0096D724], esi
    W32(0x96D728u, c.esi);  // 003760E6 mov [0x0096D728], esi
    W32(0x96D72Cu, c.esi);  // 003760EC mov [0x0096D72C], esi
    W32(0x96D730u, c.edi);  // 003760F2 mov [0x0096D730], edi
    W32(0x96D734u, c.edi);  // 003760F8 mov [0x0096D734], edi
    W32(0x96D738u, c.edi);  // 003760FE mov [0x0096D738], edi
    W32(0x96D73Cu, c.edi);  // 00376104 mov [0x0096D73C], edi
    W32(0x96D740u, c.edi);  // 0037610A mov [0x0096D740], edi
    CallAt(c, 0x00292FE0, 0x00376115);  // 00376110 call 0x00292FE0
    c.esi = c.esi | 0xFFFFFFFFu;  // 00376115 or esi, 0xFFFFFFFF
    c.ebx = 0x8371C8u;  // 00376118 mov ebx, 0x8371C8
    c.ebp = 0xAu;  // 0037611D mov ebp, 0x0A
    W32(0x96D744u, c.eax);  // 00376122 mov [0x0096D744], eax
    W32(0x96D748u, 0x837178u);  // 00376127 mov dword ptr [0x0096D748], 0x837178
    W32(0x96D74Cu, 0x837198u);  // 00376131 mov dword ptr [0x0096D74C], 0x837198
    W32(0x96D750u, 0x8371A8u);  // 0037613B mov dword ptr [0x0096D750], 0x8371A8
    W32(0x96D754u, c.edi);  // 00376145 mov [0x0096D754], edi
    W32(0x96D758u, c.ebx);  // 0037614B mov [0x0096D758], ebx
    W32(0x96D75Cu, c.ebx);  // 00376151 mov [0x0096D75C], ebx
    W32(0x96D760u, 0x8371E8u);  // 00376157 mov dword ptr [0x0096D760], 0x8371E8
    W32(0x96D764u, c.ebp);  // 00376161 mov [0x0096D764], ebp
    W32(0x96D768u, 0x2u);  // 00376167 mov dword ptr [0x0096D768], 0x02
    W32(0x96D76Cu, c.esi);  // 00376171 mov [0x0096D76C], esi
    W32(0x96D770u, c.esi);  // 00376177 mov [0x0096D770], esi
    W32(0x96D774u, c.esi);  // 0037617D mov [0x0096D774], esi
    c.edx = 0x837204u;  // 00376183 mov edx, 0x837204
    CallAt(c, 0x00292FE0, 0x0037618D);  // 00376188 call 0x00292FE0
    c.edx = 0x837268u;  // 0037618D mov edx, 0x837268
    W32(0x96D778u, c.eax);  // 00376192 mov [0x0096D778], eax
    W32(0x96D77Cu, 0x837204u);  // 00376197 mov dword ptr [0x0096D77C], 0x837204
    W32(0x96D780u, 0x837198u);  // 003761A1 mov dword ptr [0x0096D780], 0x837198
    W32(0x96D784u, 0x837228u);  // 003761AB mov dword ptr [0x0096D784], 0x837228
    W32(0x96D788u, c.edi);  // 003761B5 mov [0x0096D788], edi
    W32(0x96D78Cu, c.ebx);  // 003761BB mov [0x0096D78C], ebx
    W32(0x96D790u, c.ebx);  // 003761C1 mov [0x0096D790], ebx
    W32(0x96D794u, 0x837248u);  // 003761C7 mov dword ptr [0x0096D794], 0x837248
    W32(0x96D798u, c.ebp);  // 003761D1 mov [0x0096D798], ebp
    W32(0x96D79Cu, 0x2u);  // 003761D7 mov dword ptr [0x0096D79C], 0x02
    W32(0x96D7A0u, c.esi);  // 003761E1 mov [0x0096D7A0], esi
    W32(0x96D7A4u, c.esi);  // 003761E7 mov [0x0096D7A4], esi
    W32(0x96D7A8u, c.esi);  // 003761ED mov [0x0096D7A8], esi
    CallAt(c, 0x00292FE0, 0x003761F8);  // 003761F3 call 0x00292FE0
    W32(0x96D7CCu, c.ebp);  // 003761F8 mov [0x0096D7CC], ebp
    c.ebp = 0x3u;  // 003761FE mov ebp, 0x03
    c.edx = 0x8372E4u;  // 00376203 mov edx, 0x8372E4
    W32(0x96D7ACu, c.eax);  // 00376208 mov [0x0096D7AC], eax
    W32(0x96D7B0u, 0x837268u);  // 0037620D mov dword ptr [0x0096D7B0], 0x837268
    W32(0x96D7B4u, 0x83727Cu);  // 00376217 mov dword ptr [0x0096D7B4], 0x83727C
    W32(0x96D7B8u, 0x837290u);  // 00376221 mov dword ptr [0x0096D7B8], 0x837290
    W32(0x96D7BCu, c.edi);  // 0037622B mov [0x0096D7BC], edi
    W32(0x96D7C0u, 0x8372C0u);  // 00376231 mov dword ptr [0x0096D7C0], 0x8372C0
    W32(0x96D7C4u, c.edi);  // 0037623B mov [0x0096D7C4], edi
    W32(0x96D7C8u, 0x8372D4u);  // 00376241 mov dword ptr [0x0096D7C8], 0x8372D4
    W32(0x96D7D0u, c.ebp);  // 0037624B mov [0x0096D7D0], ebp
    W32(0x96D7D4u, c.edi);  // 00376251 mov [0x0096D7D4], edi
    W32(0x96D7D8u, c.edi);  // 00376257 mov [0x0096D7D8], edi
    W32(0x96D7DCu, c.edi);  // 0037625D mov [0x0096D7DC], edi
    CallAt(c, 0x00292FE0, 0x00376268);  // 00376263 call 0x00292FE0
    c.edx = 0x83735Cu;  // 00376268 mov edx, 0x83735C
    W32(0x96D7E0u, c.eax);  // 0037626D mov [0x0096D7E0], eax
    W32(0x96D7E4u, 0x8372E4u);  // 00376272 mov dword ptr [0x0096D7E4], 0x8372E4
    W32(0x96D7E8u, 0x8372F8u);  // 0037627C mov dword ptr [0x0096D7E8], 0x8372F8
    W32(0x96D7ECu, 0x837310u);  // 00376286 mov dword ptr [0x0096D7EC], 0x837310
    W32(0x96D7F0u, c.edi);  // 00376290 mov [0x0096D7F0], edi
    W32(0x96D7F4u, 0x837340u);  // 00376296 mov dword ptr [0x0096D7F4], 0x837340
    W32(0x96D7F8u, c.edi);  // 003762A0 mov [0x0096D7F8], edi
    W32(0x96D7FCu, 0x837350u);  // 003762A6 mov dword ptr [0x0096D7FC], 0x837350
    W32(0x96D800u, 0x19u);  // 003762B0 mov dword ptr [0x0096D800], 0x19
    W32(0x96D804u, c.ebp);  // 003762BA mov [0x0096D804], ebp
    W32(0x96D808u, c.edi);  // 003762C0 mov [0x0096D808], edi
    W32(0x96D80Cu, c.edi);  // 003762C6 mov [0x0096D80C], edi
    W32(0x96D810u, c.edi);  // 003762CC mov [0x0096D810], edi
    CallAt(c, 0x00292FE0, 0x003762D7);  // 003762D2 call 0x00292FE0
    c.ebx = 0x8373B4u;  // 003762D7 mov ebx, 0x8373B4
    c.edx = 0x8373D8u;  // 003762DC mov edx, 0x8373D8
    W32(0x96D814u, c.eax);  // 003762E1 mov [0x0096D814], eax
    W32(0x96D818u, 0x83735Cu);  // 003762E6 mov dword ptr [0x0096D818], 0x83735C
    W32(0x96D81Cu, 0x837370u);  // 003762F0 mov dword ptr [0x0096D81C], 0x837370
    W32(0x96D820u, 0x837384u);  // 003762FA mov dword ptr [0x0096D820], 0x837384
    W32(0x96D824u, c.edi);  // 00376304 mov [0x0096D824], edi
    W32(0x96D828u, c.ebx);  // 0037630A mov [0x0096D828], ebx
    W32(0x96D82Cu, c.edi);  // 00376310 mov [0x0096D82C], edi
    W32(0x96D830u, 0x8373C8u);  // 00376316 mov dword ptr [0x0096D830], 0x8373C8
    W32(0x96D834u, 0x32u);  // 00376320 mov dword ptr [0x0096D834], 0x32
    W32(0x96D838u, c.ebp);  // 0037632A mov [0x0096D838], ebp
    W32(0x96D83Cu, c.edi);  // 00376330 mov [0x0096D83C], edi
    W32(0x96D840u, c.edi);  // 00376336 mov [0x0096D840], edi
    W32(0x96D844u, c.edi);  // 0037633C mov [0x0096D844], edi
    CallAt(c, 0x00292FE0, 0x00376347);  // 00376342 call 0x00292FE0
    c.ebp = 0x3E7u;  // 00376347 mov ebp, 0x3E7
    c.edx = 0x83745Cu;  // 0037634C mov edx, 0x83745C
    W32(0x96D848u, c.eax);  // 00376351 mov [0x0096D848], eax
    W32(0x96D84Cu, 0x8373D8u);  // 00376356 mov dword ptr [0x0096D84C], 0x8373D8
    W32(0x96D850u, 0x8373ECu);  // 00376360 mov dword ptr [0x0096D850], 0x8373EC
    W32(0x96D854u, 0x837408u);  // 0037636A mov dword ptr [0x0096D854], 0x837408
    W32(0x96D858u, c.edi);  // 00376374 mov [0x0096D858], edi
    W32(0x96D85Cu, c.ebx);  // 0037637A mov [0x0096D85C], ebx
    W32(0x96D860u, c.edi);  // 00376380 mov [0x0096D860], edi
    W32(0x96D864u, 0x83744Cu);  // 00376386 mov dword ptr [0x0096D864], 0x83744C
    W32(0x96D868u, c.ebp);  // 00376390 mov [0x0096D868], ebp
    W32(0x96D86Cu, 0x5u);  // 00376396 mov dword ptr [0x0096D86C], 0x05
    W32(0x96D870u, c.edi);  // 003763A0 mov [0x0096D870], edi
    W32(0x96D874u, c.edi);  // 003763A6 mov [0x0096D874], edi
    W32(0x96D878u, c.edi);  // 003763AC mov [0x0096D878], edi
    CallAt(c, 0x00292FE0, 0x003763B7);  // 003763B2 call 0x00292FE0
    W32(0x96D87Cu, c.eax);  // 003763B7 mov [0x0096D87C], eax
    W32(0x96D88Cu, c.edi);  // 003763BC mov [0x0096D88C], edi
    W32(0x96D894u, c.edi);  // 003763C2 mov [0x0096D894], edi
    W32(0x96D8B0u, c.edi);  // 003763C8 mov [0x0096D8B0], edi
    W32(0x96D890u, c.ebx);  // 003763CE mov [0x0096D890], ebx
    W32(0x96D89Cu, c.ebp);  // 003763D4 mov [0x0096D89C], ebp
    W32(0x96D8A4u, c.esi);  // 003763DA mov [0x0096D8A4], esi
    W32(0x96D8A8u, c.esi);  // 003763E0 mov [0x0096D8A8], esi
    W32(0x96D8ACu, c.esi);  // 003763E6 mov [0x0096D8AC], esi
    c.ecx = 0xCu;  // 003763EC mov ecx, 0x0C
    c.eax = 0u;  // 003763F1 xor eax, eax
    c.edi = 0x96D8B4u;  // 003763F3 mov edi, 0x96D8B4
    W32(0x96D880u, 0x83745Cu);  // 003763F8 mov dword ptr [0x0096D880], 0x83745C
    W32(0x96D884u, 0x837470u);  // 00376402 mov dword ptr [0x0096D884], 0x837470
    W32(0x96D888u, 0x837488u);  // 0037640C mov dword ptr [0x0096D888], 0x837488
    W32(0x96D898u, 0x8374CCu);  // 00376416 mov dword ptr [0x0096D898], 0x8374CC
    W32(0x96D8A0u, 0x4u);  // 00376420 mov dword ptr [0x0096D8A0], 0x04
    x86_rep_stos(c, kernel::g_base, 4);  // 0037642A rep stosd
    c.edi = Pop(c);  // 0037642C pop edi
    c.esi = Pop(c);  // 0037642D pop esi
    c.ebp = Pop(c);  // 0037642E pop ebp
    c.ebx = Pop(c);  // 0037642F pop ebx
    return Ret(c);  // 00376430 ret
}
}  // namespace decomp

DECOMP_FUNC(00373380) { decomp::StaticInit_ItemList(ctx); }
