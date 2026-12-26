// renderer / r_init: decompiled functions of this engine module, gathered from the batches they were done in
// (each part below keeps its batch's notes). Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine
// (GPL-2.0-or-later, used here under GPL-3.0); the code is rebuilt from the game's own code.
#include "decomp/decomp.h"
#include <vector>
#include "decomp/regs.h"

// ---- from anim_script.cpp ----
// The AI's animation scripts: the per-script weight tables, the script objects and their teardown, the name hash,
// the clip channel lookups and the small containers around them, and the animscript event builder and starter.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {

constexpr uint32_t kFree = 0x000428D0;      // the game's operator delete (cdecl)
constexpr uint32_t kBaseDtor = 0x0028D7D0;  // the base class destructor (ecx this)

// the end of a deleting destructor: frees this when bit 0 of flags is set; this in eax
uint32_t DeleteIf(uint32_t self, uint32_t flags) {
    if (flags & 1) Call(kFree, {self});
    return self;
}
}  // namespace

}  // namespace

// ---- from r_init.cpp ----
// The renderer's setup: the refexport table handed to the client, and the resource manager built (put on the registry
// of managers, its sub-managers made current) or taken off that registry, decompiled.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {

}  // namespace

// ---- from eng_small6.cpp ----
// Small engine helpers (messages, parsing, keys, client, script, animation and text) in 0x2A0000-0x2F3FFF,
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/eng_small6.h, autotest.py) and in play.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h): callers and callees see eax, ecx, edx, the SSE registers and
// the guest stack as the game leaves them, pushes land where the game's do, and calls are made at the game's stack
// depth with its return addresses. Each function ends with the game's own ret (or its jump into the next function,
// which returns to the caller).
namespace decomp {
namespace {

using namespace decomp::regs;

}  // namespace
}  // namespace
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// SceneFX_Init (002C03E0): the scene effects resource (esi) registered, cleared and given its vtable (0x832634), its
// shutdown added (0x988780) and its commands added (Cmd_AddCommand) (in: ESI)
static void SceneFX_Init(X86Context& c) {
    W32(c.esi, 0x838220u);  // 002C03E0 mov dword ptr [esi], 0x838220
    c.eax = R32(0x9719F8u);  // 002C03E6 mov eax, [0x009719F8]
    if (int32_t(c.eax) < int32_t(0x14u)) {  // 002C03EE jnl 0x002C03FD
        W32(c.eax * 4 + 0x9719FCu, c.esi);  // 002C03F0 mov [eax*4+0x9719FC], esi
        W32(0x9719F8u, R32(0x9719F8u) + 1u);  // 002C03F7 inc [0x009719F8]
    }
    c.xmm[0] = X86Xmm{};  // 002C03FD xorps xmm0, xmm0
    c.eax = 0u;  // 002C0400 xor eax, eax
    W32(c.esi, 0x832634u);  // 002C0402 mov dword ptr [esi], 0x832634
    W32(c.esi + 0x190u, c.eax);  // 002C0408 mov [esi+0x190], eax
    W32(c.esi + 0x194u, c.eax);  // 002C040E mov [esi+0x194], eax
    W32(c.esi + 0x198u, c.eax);  // 002C0414 mov [esi+0x198], eax
    W32(c.esi + 0x19Cu, c.eax);  // 002C041A mov [esi+0x19C], eax
    W32(c.esi + 0x1A0u, c.xmm[0].u[0]);  // 002C0420 movss [esi+0x1A0], xmm0
    W8(c.esi + 0x1A4u, uint8_t((c.eax & 0xFF)));  // 002C0428 mov byte ptr [esi+0x1A4], al
    c.eax = R32(0x988780u);  // 002C042E mov eax, [0x00988780]
    if (int32_t(c.eax) < int32_t(0x20u)) {  // 002C0436 jnl 0x002C0449
        W32(c.eax * 4 + 0x988784u, 0x1B9A0u);  // 002C0438 mov dword ptr [eax*4+0x988784], 0x1B9A0
        W32(0x988780u, R32(0x988780u) + 1u);  // 002C0443 inc [0x00988780]
    }
    Push(c, c.edi);  // 002C0449 push edi
    Push(c, 0x2AFCB0u);  // 002C044A push 0x2AFCB0
    Push(c, 0x833680u);  // 002C044F push 0x833680
    CallAt(c, 0x002BA5C0, 0x002C0459);  // 002C0454 call 0x002BA5C0
    Push(c, 0x2AFC90u);  // 002C0459 push 0x2AFC90
    Push(c, 0x833674u);  // 002C045E push 0x833674
    CallAt(c, 0x002BA5C0, 0x002C0468);  // 002C0463 call 0x002BA5C0
    c.eax = 0u;  // 002C0468 xor eax, eax
    c.edi = c.esi + 0x4u;  // 002C046A lea edi, [esi+0x04]
    c.ecx = 0x63u;  // 002C046D mov ecx, 0x63
    c.esp = c.esp + 0x10u;  // 002C0472 add esp, 0x10
    x86_rep_stos(c, kernel::g_base, 4);  // 002C0475 rep stosd
    c.eax = c.esi;  // 002C0477 mov eax, esi
    c.edi = Pop(c);  // 002C0479 pop edi
    return Ret(c);  // 002C047A ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002C03E0) { decomp::exact::SceneFX_Init(ctx); }

// ---- a3 round 3 ----
// Agent 3, round 3: game functions of 0x1E0000 and above: the zone simple instances.
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, globals).
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from) and reviewed against the generated listing: every register the game's code sets is set the same way, pushes
// land where the game's do, calls are made with the game's return addresses and the branches are the game's.
// Checked against the original in play where reached and with made-up cases (tools/decomp/tests/a3_r3.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// Zone_FreeSimpleInstances (002C0310): frees a zone's simple instance lists in its memory context
void Zone_FreeSimpleInstances(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8u;  // 002C0310 sub esp, 0x08
    Push(c, c.ebx);  // 002C0313 push ebx
    Push(c, c.ebp);  // 002C0314 push ebp
    c.ebp = R32(c.esp + 0x18u);  // 002C0315 mov ebp, [esp+0x18]
    ua = c.ebp; ub = 0xFFFFFFFFu;
    Push(c, c.esi);  // 002C031C push esi
    Push(c, c.edi);  // 002C031D push edi
    if (ua != ub) {  // 002C031E jz 0x002C0344
        SetLow8(c.eax, uint32_t(R8(0x95F5D0u)));  // 002C0320 mov al, byte ptr [0x0095F5D0]
        c.esi = R32(0x95F638u);  // 002C0325 mov esi, [0x0095F638]
        c.edi = c.ebp;  // 002C032B mov edi, ebp
        W8(0x95F5D1u, uint8_t(0x0u));  // 002C032D mov byte ptr [0x0095F5D1], 0x00
        W8(0x95F5D0u, uint8_t(0x1u));  // 002C0334 mov byte ptr [0x0095F5D0], 0x01
        W8(c.esp + 0x14u, uint8_t((c.eax & 0xFF)));  // 002C033B mov byte ptr [esp+0x14], al
        CallAt(c, 0x0028F6C0, 0x002C0344);  // 002C033F call 0x0028F6C0
    }
    c.eax = R32(c.esp + 0x1Cu);  // 002C0344 mov eax, [esp+0x1C]
    c.edi = R32(c.eax + c.ebp * 4 + 0x4u);  // 002C0348 mov edi, [eax+ebp*4+0x04]
    c.eax = R32(c.edi + 0x20u);  // 002C034C mov eax, [edi+0x20]
    c.ebx = 0u;  // 002C034F xor ebx, ebx
    if (int32_t(c.eax) == 0) goto loc_002C03AC;  // 002C0353 jbe 0x002C03AC
loc_002C0355:
    ua = c.ebx; ub = R32(c.edi + 0x20u);
    c.eax = c.ebx;  // 002C0358 mov eax, ebx
    if (ua >= ub) {  // 002C035A jb 0x002C035E
        c.eax = 0u;  // 002C035C xor eax, eax
    }
    c.ecx = R32(c.edi + 0x24u);  // 002C035E mov ecx, [edi+0x24]
    c.eax = c.eax << 4u;  // 002C0361 shl eax, 0x04
    c.esi = R32(c.ecx + c.eax * 1 + 0x4u);  // 002C0364 mov esi, [ecx+eax*1+0x04]
    if (c.esi == 0) goto loc_002C038D;  // 002C036A jz 0x002C038D
    c.esp = c.esp;  // 002C036C lea esp, [esp]
loc_002C0370:
    c.ebp = R32(c.esi + 0x14u);  // 002C0370 mov ebp, [esi+0x14]
    c.ecx = c.esi;  // 002C0373 mov ecx, esi
    CallAt(c, 0x00046360, 0x002C037A);  // 002C0375 call 0x00046360
    Push(c, c.esi);  // 002C037A push esi
    CallAt(c, 0x000939B0, 0x002C0380);  // 002C037B call 0x000939B0
    c.esp = c.esp + 0x4u;  // 002C0380 add esp, 0x04
    ua = c.ebp;
    c.esi = c.ebp;  // 002C0385 mov esi, ebp
    if (ua != 0) goto loc_002C0370;  // 002C0387 jnz 0x002C0370
    c.ebp = R32(c.esp + 0x20u);  // 002C0389 mov ebp, [esp+0x20]
loc_002C038D:
    ua = c.ebx; ub = R32(c.edi + 0x20u);
    c.eax = c.ebx;  // 002C0390 mov eax, ebx
    if (ua >= ub) {  // 002C0392 jb 0x002C0396
        c.eax = 0u;  // 002C0394 xor eax, eax
    }
    c.edx = R32(c.edi + 0x24u);  // 002C0396 mov edx, [edi+0x24]
    c.eax = c.eax << 4u;  // 002C0399 shl eax, 0x04
    W32(c.edx + c.eax * 1 + 0x4u, 0x0u);  // 002C039C mov dword ptr [edx+eax*1+0x04], 0x00
    c.eax = R32(c.edi + 0x20u);  // 002C03A4 mov eax, [edi+0x20]
    c.ebx = c.ebx + 1u;  // 002C03A7 inc ebx
    if (c.ebx < c.eax) goto loc_002C0355;  // 002C03AA jb 0x002C0355
loc_002C03AC:
    c.edi = Pop(c);  // 002C03AC pop edi
    c.esi = Pop(c);  // 002C03AD pop esi
    ua = c.ebp; ub = 0xFFFFFFFFu;
    c.ebp = Pop(c);  // 002C03B1 pop ebp
    c.ebx = Pop(c);  // 002C03B2 pop ebx
    if (ua != ub) {  // 002C03B3 jz 0x002C03D0
        SetLow8(c.eax, uint32_t(R8(c.esp + 0x4u)));  // 002C03B5 mov al, byte ptr [esp+0x04]
        c.edx = R32(0x95F638u);  // 002C03B9 mov edx, [0x0095F638]
        W8(0x95F5D1u, uint8_t(0x0u));  // 002C03BF mov byte ptr [0x0095F5D1], 0x00
        W8(0x95F5D0u, uint8_t((c.eax & 0xFF)));  // 002C03C6 mov byte ptr [0x0095F5D0], al
        CallAt(c, 0x0028C690, 0x002C03D0);  // 002C03CB call 0x0028C690
    }
    c.esp = c.esp + 0x8u;  // 002C03D0 add esp, 0x08
    return Ret(c, 0x8);  // 002C03D3 ret 0x08
}
}  // namespace decomp

DECOMP_FUNC(002C0310) { decomp::Zone_FreeSimpleInstances(ctx); }
