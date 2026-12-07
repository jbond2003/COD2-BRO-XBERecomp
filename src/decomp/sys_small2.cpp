// Small system functions, second batch: collision world sizes, physics worlds, sound voices and the file system's
// requests and handles.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction (each line has the instruction it comes from): every register the game's code
// sets is set the same way, pushes land where the game's do, calls are made with the game's return addresses, and the
// branches are the game's (a goto to the label of each instruction it jumps to).
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// CM_AllocWorld: the collision world's memory: its size from the counts (0xbe2a0) kept at 0x90a880 with alignment 0x10 at 0x90a884, the block allocated and the world laid out in it (0xbeb00) and kept at 0x90a87c
void CM_AllocWorld(X86Context& c) {
    goto loc_000BEDD0;  // 000B4190 jmp 0x000BEDD0
loc_000BEDD0:
    c.esp = c.esp - 0xCu;  // 000BEDD0 sub esp, 0x0C
    Push(c, c.esi);  // 000BEDD3 push esi
    c.esi = R32(c.esp + 0x14u);  // 000BEDD4 mov esi, [esp+0x14]
    Push(c, c.esi);  // 000BEDD8 push esi
    CallAt(c, 0x000BE2A0, 0x000BEDDE);  // 000BEDD9 call 0x000BE2A0
    Push(c, 0x0u);  // 000BEDDE push 0x00
    Push(c, 0x10u);  // 000BEDE0 push 0x10
    Push(c, c.eax);  // 000BEDE2 push eax
    W32(0x90A880u, c.eax);  // 000BEDE3 mov [0x0090A880], eax
    W32(0x90A884u, 0x10u);  // 000BEDE8 mov dword ptr [0x0090A884], 0x10
    CallAt(c, 0x00093950, 0x000BEDF7);  // 000BEDF2 call 0x00093950
    c.ecx = R32(0x90A880u);  // 000BEDF7 mov ecx, [0x0090A880]
    c.edx = c.esp + 0x14u;  // 000BEDFD lea edx, [esp+0x14]
    Push(c, c.edx);  // 000BEE01 push edx
    c.ecx = c.ecx + c.eax;  // 000BEE02 add ecx, eax
    Push(c, c.esi);  // 000BEE04 push esi
    W32(c.esp + 0x1Cu, c.eax);  // 000BEE05 mov [esp+0x1C], eax
    W32(c.esp + 0x20u, c.ecx);  // 000BEE09 mov [esp+0x20], ecx
    W32(c.esp + 0x24u, c.eax);  // 000BEE0D mov [esp+0x24], eax
    CallAt(c, 0x000BEB00, 0x000BEE16);  // 000BEE11 call 0x000BEB00
    c.esp = c.esp + 0x18u;  // 000BEE16 add esp, 0x18
    W32(0x90A87Cu, c.eax);  // 000BEE19 mov [0x0090A87C], eax
    c.esi = Pop(c);  // 000BEE1E pop esi
    c.esp = c.esp + 0xCu;  // 000BEE1F add esp, 0x0C
    return Ret(c);  // 000BEE22 ret
}

// CM_WorldSize: the size in bytes of a collision world from its counts (the argument's twelve words): each table's entries times their size, each rounded up to 4 or 16 bytes
void CM_WorldSize(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000BE2A0 mov eax, [esp+0x04]
    c.ecx = R32(c.eax + 0xCu);  // 000BE2A4 mov ecx, [eax+0x0C]
    Push(c, c.esi);  // 000BE2A7 push esi
    c.edx = R32(c.eax);  // 000BE2A8 mov edx, [eax]
    c.esi = c.ecx + c.ecx * 2 + 0x60u;  // 000BE2AA lea esi, [ecx+ecx*2+0x60]
    c.ecx = uint32_t(int32_t(c.ecx) * int32_t(0x38u));  // 000BE2AE imul ecx, ecx, 0x38
    c.esi = c.esi << 3u;  // 000BE2B1 shl esi, 0x03
    Push(c, c.edi);  // 000BE2B4 push edi
    c.edi = c.esi + 0x3u;  // 000BE2B5 lea edi, [esi+0x03]
    c.esi = c.edx;  // 000BE2B8 mov esi, edx
    c.esi = uint32_t(int32_t(c.esi) * int32_t(0x3Cu));  // 000BE2BA imul esi, esi, 0x3C
    c.edi = c.edi & 0xFFFFFFFCu;  // 000BE2BD and edi, 0xFFFFFFFC
    c.edi = c.edi + c.esi;  // 000BE2C0 add edi, esi
    c.esi = R32(c.eax + 0x4u);  // 000BE2C2 mov esi, [eax+0x04]
    c.esi = uint32_t(int32_t(c.esi) * int32_t(0x1C8u));  // 000BE2C5 imul esi, esi, 0x1C8
    c.edi = c.edi + 0xFu;  // 000BE2CB add edi, 0x0F
    c.edi = c.edi & 0xFFFFFFF0u;  // 000BE2CE and edi, 0xFFFFFFF0
    c.esi = c.esi + c.edi;  // 000BE2D1 add esi, edi
    c.esi = c.esi + 0xFu;  // 000BE2D3 add esi, 0x0F
    c.esi = c.esi & 0xFFFFFFF0u;  // 000BE2D6 and esi, 0xFFFFFFF0
    c.edi = c.edx;  // 000BE2D9 mov edi, edx
    c.edi = uint32_t(int32_t(c.edi) * int32_t(0x178u));  // 000BE2DB imul edi, edi, 0x178
    c.esi = c.esi + c.edi;  // 000BE2E1 add esi, edi
    c.esi = c.esi + 0x3u;  // 000BE2E3 add esi, 0x03
    c.esi = c.esi & 0xFFFFFFFCu;  // 000BE2E6 and esi, 0xFFFFFFFC
    c.esi = c.esi + c.ecx;  // 000BE2E9 add esi, ecx
    c.ecx = R32(c.eax + 0x8u);  // 000BE2EB mov ecx, [eax+0x08]
    c.esi = c.esi + 0xFu;  // 000BE2EE add esi, 0x0F
    c.ecx = c.ecx << 7u;  // 000BE2F1 shl ecx, 0x07
    c.esi = c.esi & 0xFFFFFFF0u;  // 000BE2F4 and esi, 0xFFFFFFF0
    c.esi = c.esi + c.ecx;  // 000BE2F7 add esi, ecx
    c.esi = c.esi + 0xFu;  // 000BE2F9 add esi, 0x0F
    c.esi = c.esi & 0xFFFFFFF0u;  // 000BE2FC and esi, 0xFFFFFFF0
    c.esi = c.esi + c.ecx;  // 000BE2FF add esi, ecx
    c.ecx = R32(c.eax + 0x10u);  // 000BE301 mov ecx, [eax+0x10]
    c.ecx = uint32_t(int32_t(c.ecx) * int32_t(0x58u));  // 000BE304 imul ecx, ecx, 0x58
    c.esi = c.esi + 0xFu;  // 000BE307 add esi, 0x0F
    c.esi = c.esi & 0xFFFFFFF0u;  // 000BE30A and esi, 0xFFFFFFF0
    c.ecx = c.ecx + c.esi;  // 000BE30D add ecx, esi
    c.esi = R32(c.eax + 0x14u);  // 000BE30F mov esi, [eax+0x14]
    c.esi = uint32_t(int32_t(c.esi) * int32_t(0xF8u));  // 000BE312 imul esi, esi, 0xF8
    c.ecx = c.ecx + 0xFu;  // 000BE318 add ecx, 0x0F
    c.ecx = c.ecx & 0xFFFFFFF0u;  // 000BE31B and ecx, 0xFFFFFFF0
    c.esi = c.esi + c.ecx;  // 000BE31E add esi, ecx
    c.ecx = R32(c.eax + 0x18u);  // 000BE320 mov ecx, [eax+0x18]
    c.ecx = uint32_t(int32_t(c.ecx) * int32_t(0x68u));  // 000BE323 imul ecx, ecx, 0x68
    c.esi = c.esi + 0xFu;  // 000BE326 add esi, 0x0F
    c.esi = c.esi & 0xFFFFFFF0u;  // 000BE329 and esi, 0xFFFFFFF0
    c.ecx = c.ecx + c.esi;  // 000BE32C add ecx, esi
    c.esi = R32(c.eax + 0x1Cu);  // 000BE32E mov esi, [eax+0x1C]
    c.ecx = c.ecx + 0x3u;  // 000BE331 add ecx, 0x03
    c.ecx = c.ecx & 0xFFFFFFFCu;  // 000BE334 and ecx, 0xFFFFFFFC
    c.esi = c.esi + c.esi * 2;  // 000BE337 lea esi, [esi+esi*2]
    c.esi = c.ecx + c.esi * 8;  // 000BE33A lea esi, [ecx+esi*8]
    c.ecx = R32(c.eax + 0x20u);  // 000BE33D mov ecx, [eax+0x20]
    c.ecx = uint32_t(int32_t(c.ecx) * int32_t(0x1B8u));  // 000BE340 imul ecx, ecx, 0x1B8
    c.esi = c.esi + 0xFu;  // 000BE346 add esi, 0x0F
    c.esi = c.esi & 0xFFFFFFF0u;  // 000BE349 and esi, 0xFFFFFFF0
    c.ecx = c.ecx + c.esi;  // 000BE34C add ecx, esi
    c.esi = R32(c.eax + 0x24u);  // 000BE34E mov esi, [eax+0x24]
    c.esi = uint32_t(int32_t(c.esi) * int32_t(0xE8u));  // 000BE351 imul esi, esi, 0xE8
    c.ecx = c.ecx + 0xFu;  // 000BE357 add ecx, 0x0F
    c.ecx = c.ecx & 0xFFFFFFF0u;  // 000BE35A and ecx, 0xFFFFFFF0
    c.esi = c.esi + c.ecx;  // 000BE35D add esi, ecx
    c.ecx = R32(c.eax + 0x28u);  // 000BE35F mov ecx, [eax+0x28]
    c.eax = R32(c.eax + 0x2Cu);  // 000BE362 mov eax, [eax+0x2C]
    c.ecx = uint32_t(int32_t(c.ecx) * int32_t(0xD8u));  // 000BE365 imul ecx, ecx, 0xD8
    c.esi = c.esi + 0xFu;  // 000BE36B add esi, 0x0F
    c.esi = c.esi & 0xFFFFFFF0u;  // 000BE36E and esi, 0xFFFFFFF0
    c.ecx = c.ecx + c.esi;  // 000BE371 add ecx, esi
    c.eax = c.eax + c.eax * 4 + 0x5u;  // 000BE373 lea eax, [eax+eax*4+0x05]
    c.eax = c.eax << 5u;  // 000BE377 shl eax, 0x05
    c.ecx = c.ecx + 0xFu;  // 000BE37A add ecx, 0x0F
    c.ecx = c.ecx & 0xFFFFFFF0u;  // 000BE37D and ecx, 0xFFFFFFF0
    c.eax = c.eax + c.ecx;  // 000BE380 add eax, ecx
    c.edx = c.edx << 6u;  // 000BE382 shl edx, 0x06
    c.eax = c.eax + c.edx;  // 000BE385 add eax, edx
    c.eax = c.eax + 0xFu;  // 000BE387 add eax, 0x0F
    c.edi = Pop(c);  // 000BE38A pop edi
    c.eax = c.eax & 0xFFFFFFF0u;  // 000BE38B and eax, 0xFFFFFFF0
    c.esi = Pop(c);  // 000BE38E pop esi
    return Ret(c);  // 000BE38F ret
}

// PhysWorld_Init: a physics world (ecx) cleared (+0x1b0..+0x2f8), its body reset (0xbc0e0) and its settings set from the constants (0x7ce304, 0x83edd0, 0x83ec24, 0x7ce300) and counts 4, 4, 4, 8; ecx returned
void PhysWorld_Init(X86Context& c) {
    Push(c, c.ebx);  // 000BE8A0 push ebx
    Push(c, c.ebp);  // 000BE8A1 push ebp
    Push(c, c.esi);  // 000BE8A2 push esi
    c.esi = c.ecx;  // 000BE8A3 mov esi, ecx
    Push(c, c.edi);  // 000BE8A5 push edi
    c.edi = 0u;  // 000BE8A6 xor edi, edi
    W32(c.esi + 0x1B0u, c.edi);  // 000BE8A8 mov [esi+0x1B0], edi
    W32(c.esi + 0x1B4u, c.edi);  // 000BE8AE mov [esi+0x1B4], edi
    W32(c.esi + 0x1BCu, c.edi);  // 000BE8B4 mov [esi+0x1BC], edi
    W32(c.esi + 0x1B8u, c.edi);  // 000BE8BA mov [esi+0x1B8], edi
    W32(c.esi + 0x1C8u, c.edi);  // 000BE8C0 mov [esi+0x1C8], edi
    W32(c.esi + 0x1CCu, c.edi);  // 000BE8C6 mov [esi+0x1CC], edi
    W32(c.esi + 0x1D0u, c.edi);  // 000BE8CC mov [esi+0x1D0], edi
    W32(c.esi + 0x1D4u, c.edi);  // 000BE8D2 mov [esi+0x1D4], edi
    W32(c.esi + 0x1D8u, c.edi);  // 000BE8D8 mov [esi+0x1D8], edi
    W32(c.esi + 0x1DCu, c.edi);  // 000BE8DE mov [esi+0x1DC], edi
    W32(c.esi + 0x1E0u, c.edi);  // 000BE8E4 mov [esi+0x1E0], edi
    W32(c.esi + 0x1E4u, c.edi);  // 000BE8EA mov [esi+0x1E4], edi
    W32(c.esi + 0x1E8u, c.edi);  // 000BE8F0 mov [esi+0x1E8], edi
    W32(c.esi + 0x1ECu, c.edi);  // 000BE8F6 mov [esi+0x1EC], edi
    W32(c.esi + 0x1F0u, c.edi);  // 000BE8FC mov [esi+0x1F0], edi
    W32(c.esi + 0x1F4u, c.edi);  // 000BE902 mov [esi+0x1F4], edi
    W32(c.esi + 0x1F8u, c.edi);  // 000BE908 mov [esi+0x1F8], edi
    W32(c.esi + 0x1FCu, c.edi);  // 000BE90E mov [esi+0x1FC], edi
    W32(c.esi + 0x200u, c.edi);  // 000BE914 mov [esi+0x200], edi
    W32(c.esi + 0x204u, c.edi);  // 000BE91A mov [esi+0x204], edi
    W32(c.esi + 0x208u, c.edi);  // 000BE920 mov [esi+0x208], edi
    W32(c.esi + 0x20Cu, c.edi);  // 000BE926 mov [esi+0x20C], edi
    W32(c.esi + 0x210u, c.edi);  // 000BE92C mov [esi+0x210], edi
    W32(c.esi + 0x214u, c.edi);  // 000BE932 mov [esi+0x214], edi
    W32(c.esi + 0x218u, c.edi);  // 000BE938 mov [esi+0x218], edi
    W32(c.esi + 0x21Cu, c.edi);  // 000BE93E mov [esi+0x21C], edi
    W32(c.esi + 0x220u, c.edi);  // 000BE944 mov [esi+0x220], edi
    W32(c.esi + 0x224u, c.edi);  // 000BE94A mov [esi+0x224], edi
    W32(c.esi + 0x228u, c.edi);  // 000BE950 mov [esi+0x228], edi
    W32(c.esi + 0x22Cu, c.edi);  // 000BE956 mov [esi+0x22C], edi
    W32(c.esi + 0x230u, c.edi);  // 000BE95C mov [esi+0x230], edi
    W32(c.esi + 0x234u, c.edi);  // 000BE962 mov [esi+0x234], edi
    W32(c.esi + 0x238u, c.edi);  // 000BE968 mov [esi+0x238], edi
    W32(c.esi + 0x23Cu, c.edi);  // 000BE96E mov [esi+0x23C], edi
    W32(c.esi + 0x240u, c.edi);  // 000BE974 mov [esi+0x240], edi
    W32(c.esi + 0x244u, c.edi);  // 000BE97A mov [esi+0x244], edi
    W32(c.esi + 0x248u, c.edi);  // 000BE980 mov [esi+0x248], edi
    W32(c.esi + 0x24Cu, c.edi);  // 000BE986 mov [esi+0x24C], edi
    W32(c.esi + 0x250u, c.edi);  // 000BE98C mov [esi+0x250], edi
    W32(c.esi + 0x254u, c.edi);  // 000BE992 mov [esi+0x254], edi
    W32(c.esi + 0x258u, c.edi);  // 000BE998 mov [esi+0x258], edi
    W32(c.esi + 0x25Cu, c.edi);  // 000BE99E mov [esi+0x25C], edi
    W32(c.esi + 0x260u, c.edi);  // 000BE9A4 mov [esi+0x260], edi
    W32(c.esi + 0x264u, c.edi);  // 000BE9AA mov [esi+0x264], edi
    W32(c.esi + 0x268u, c.edi);  // 000BE9B0 mov [esi+0x268], edi
    W32(c.esi + 0x26Cu, c.edi);  // 000BE9B6 mov [esi+0x26C], edi
    W32(c.esi + 0x270u, c.edi);  // 000BE9BC mov [esi+0x270], edi
    W32(c.esi + 0x274u, c.edi);  // 000BE9C2 mov [esi+0x274], edi
    W32(c.esi + 0x278u, c.edi);  // 000BE9C8 mov [esi+0x278], edi
    W32(c.esi + 0x27Cu, c.edi);  // 000BE9CE mov [esi+0x27C], edi
    W32(c.esi + 0x280u, c.edi);  // 000BE9D4 mov [esi+0x280], edi
    W32(c.esi + 0x284u, c.edi);  // 000BE9DA mov [esi+0x284], edi
    W32(c.esi + 0x288u, c.edi);  // 000BE9E0 mov [esi+0x288], edi
    W32(c.esi + 0x28Cu, c.edi);  // 000BE9E6 mov [esi+0x28C], edi
    W32(c.esi + 0x290u, c.edi);  // 000BE9EC mov [esi+0x290], edi
    W32(c.esi + 0x294u, c.edi);  // 000BE9F2 mov [esi+0x294], edi
    W32(c.esi + 0x298u, c.edi);  // 000BE9F8 mov [esi+0x298], edi
    W32(c.esi + 0x29Cu, c.edi);  // 000BE9FE mov [esi+0x29C], edi
    c.ebx = c.esi + 0x210u;  // 000BEA04 lea ebx, [esi+0x210]
    c.ebp = c.esi + 0x21Cu;  // 000BEA0A lea ebp, [esi+0x21C]
    W32(c.esi + 0x2A0u, c.edi);  // 000BEA10 mov [esi+0x2A0], edi
    W32(c.esi + 0x2A4u, c.edi);  // 000BEA16 mov [esi+0x2A4], edi
    W32(c.esi + 0x2A8u, c.edi);  // 000BEA1C mov [esi+0x2A8], edi
    W32(c.esi + 0x2ACu, c.edi);  // 000BEA22 mov [esi+0x2AC], edi
    W32(c.esi + 0x2B0u, c.edi);  // 000BEA28 mov [esi+0x2B0], edi
    W32(c.esi + 0x2B4u, c.edi);  // 000BEA2E mov [esi+0x2B4], edi
    W32(c.esi + 0x2B8u, c.edi);  // 000BEA34 mov [esi+0x2B8], edi
    W32(c.esi + 0x2BCu, c.edi);  // 000BEA3A mov [esi+0x2BC], edi
    W32(c.esi + 0x2C0u, c.edi);  // 000BEA40 mov [esi+0x2C0], edi
    W32(c.esi + 0x2C4u, c.edi);  // 000BEA46 mov [esi+0x2C4], edi
    W32(c.esi + 0x2C8u, c.edi);  // 000BEA4C mov [esi+0x2C8], edi
    W32(c.esi + 0x2CCu, c.edi);  // 000BEA52 mov [esi+0x2CC], edi
    W32(c.esi + 0x2D0u, c.edi);  // 000BEA58 mov [esi+0x2D0], edi
    W32(c.esi + 0x2D4u, c.edi);  // 000BEA5E mov [esi+0x2D4], edi
    W32(c.esi + 0x2D8u, c.edi);  // 000BEA64 mov [esi+0x2D8], edi
    W32(c.esi + 0x2DCu, c.edi);  // 000BEA6A mov [esi+0x2DC], edi
    W32(c.esi + 0x2E0u, c.edi);  // 000BEA70 mov [esi+0x2E0], edi
    W32(c.esi + 0x2E4u, c.edi);  // 000BEA76 mov [esi+0x2E4], edi
    W32(c.esi + 0x2E8u, c.edi);  // 000BEA7C mov [esi+0x2E8], edi
    W32(c.esi + 0x2ECu, c.edi);  // 000BEA82 mov [esi+0x2EC], edi
    c.ecx = c.esi + 0x40u;  // 000BEA88 lea ecx, [esi+0x40]
    W32(c.esi + 0x2F0u, c.edi);  // 000BEA8B mov [esi+0x2F0], edi
    W32(c.esi + 0x2F4u, c.edi);  // 000BEA91 mov [esi+0x2F4], edi
    W32(c.esi + 0x2F8u, c.edi);  // 000BEA97 mov [esi+0x2F8], edi
    CallAt(c, 0x000BC0E0, 0x000BEAA2);  // 000BEA9D call 0x000BC0E0
    LoadSS(c, 0, R32(0x7CE304u));  // 000BEAA2 movss xmm0, dword ptr [0x007CE304]
    W32(c.esi + 0x10u, c.xmm[0].u[0]);  // 000BEAAA movss [esi+0x10], xmm0
    LoadSS(c, 0, R32(0x83EDD0u));  // 000BEAAF movss xmm0, dword ptr [0x0083EDD0]
    c.eax = 0x4u;  // 000BEAB7 mov eax, 0x04
    W32(c.esi + 0x1Cu, c.xmm[0].u[0]);  // 000BEABC movss [esi+0x1C], xmm0
    LoadSS(c, 0, R32(0x83EC24u));  // 000BEAC1 movss xmm0, dword ptr [0x0083EC24]
    W32(c.esi + 0x8u, c.edi);  // 000BEAC9 mov [esi+0x08], edi
    W32(c.esi + 0xCu, c.edi);  // 000BEACC mov [esi+0x0C], edi
    W32(c.esi + 0x28u, c.xmm[0].u[0]);  // 000BEACF movss [esi+0x28], xmm0
    LoadSS(c, 0, R32(0x7CE300u));  // 000BEAD4 movss xmm0, dword ptr [0x007CE300]
    c.edi = Pop(c);  // 000BEADC pop edi
    W32(c.esi + 0x14u, c.eax);  // 000BEADD mov [esi+0x14], eax
    W32(c.esi + 0x18u, c.eax);  // 000BEAE0 mov [esi+0x18], eax
    W32(c.esi + 0x20u, c.eax);  // 000BEAE3 mov [esi+0x20], eax
    W32(c.esi + 0x30u, c.ebx);  // 000BEAE6 mov [esi+0x30], ebx
    W32(c.esi + 0x34u, c.ebp);  // 000BEAE9 mov [esi+0x34], ebp
    W32(c.esi + 0x24u, 0x8u);  // 000BEAEC mov dword ptr [esi+0x24], 0x08
    W32(c.esi + 0x2Cu, c.xmm[0].u[0]);  // 000BEAF3 movss [esi+0x2C], xmm0
    c.eax = c.esi;  // 000BEAF8 mov eax, esi
    c.esi = Pop(c);  // 000BEAFA pop esi
    c.ebp = Pop(c);  // 000BEAFB pop ebp
    c.ebx = Pop(c);  // 000BEAFC pop ebx
    return Ret(c);  // 000BEAFD ret
}

// BitMask64_Test: the first words of the two arguments' masks passed on to 0x1f1443
void BitMask64_Test(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 000C5790 mov eax, [esp+0x08]
    c.ecx = R32(c.eax);  // 000C5794 mov ecx, [eax]
    W32(c.esp + 0x8u, c.ecx);  // 000C5796 mov [esp+0x08], ecx
    c.edx = R32(c.esp + 0x4u);  // 000C579A mov edx, [esp+0x04]
    c.eax = R32(c.edx);  // 000C579E mov eax, [edx]
    W32(c.esp + 0x4u, c.eax);  // 000C57A0 mov [esp+0x04], eax
    return Jump(c, 0x001F1443);  // 000C57A4 jmp 0x001F1443
}

// File_ServiceRequests: every reader of the table at 0x8bfe7c/0x8bfe80 polled (0xca150), the requests started or failed (0xca250) and completed (0xca380); whether any is still busy (+0x40)
void File_ServiceRequests(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x110u;  // 000CA500 sub esp, 0x110
    Push(c, c.ebx);  // 000CA506 push ebx
    c.ebx = R32(0x8BFE7Cu);  // 000CA507 mov ebx, [0x008BFE7C]
    Push(c, c.ebp);  // 000CA50D push ebp
    c.ebp = R32(0x8BFE80u);  // 000CA50E mov ebp, [0x008BFE80]
    Push(c, c.esi);  // 000CA514 push esi
    Push(c, c.edi);  // 000CA515 push edi
    c.edi = 0u;  // 000CA516 xor edi, edi
    ua = c.ebx; ub = c.edi;
    W32(c.esp + 0x14u, c.edi);  // 000CA51A mov [esp+0x14], edi
    W32(c.esp + 0x10u, c.ebp);  // 000CA51E mov [esp+0x10], ebp
    if (int32_t(ua) <= int32_t(ub)) goto loc_000CA54A;  // 000CA522 jle 0x000CA54A
    c.eax = c.esp + 0x20u;  // 000CA524 lea eax, [esp+0x20]
    c.ebp = c.ebp - c.eax;  // 000CA528 sub ebp, eax
    c.ebx = c.ebx;  // 000CA52A lea ebx, [ebx]
loc_000CA530:
    c.ecx = c.ebp + c.edi * 4;  // 000CA530 lea ecx, [ebp+edi*4]
    c.esi = R32(c.esp + c.ecx * 1 + 0x20u);  // 000CA534 mov esi, [esp+ecx*1+0x20]
    CallAt(c, 0x000CA150, 0x000CA53D);  // 000CA538 call 0x000CA150
    W32(c.esp + c.edi * 4 + 0x20u, c.eax);  // 000CA53D mov [esp+edi*4+0x20], eax
    c.edi = c.edi + 1u;  // 000CA541 inc edi
    if (int32_t(c.edi) < int32_t(c.ebx)) goto loc_000CA530;  // 000CA544 jl 0x000CA530
    c.ebp = R32(c.esp + 0x10u);  // 000CA546 mov ebp, [esp+0x10]
loc_000CA54A:
    if (int32_t(c.ebx) <= 0) goto loc_000CA5B0;  // 000CA54C jle 0x000CA5B0
    c.ecx = c.esp + 0x20u;  // 000CA54E lea ecx, [esp+0x20]
    c.ecx = c.ecx - c.ebp;  // 000CA552 sub ecx, ebp
    c.edi = c.esp + 0xA0u;  // 000CA554 lea edi, [esp+0xA0]
    c.esi = c.ebp;  // 000CA55B mov esi, ebp
    W32(c.esp + 0x1Cu, c.ecx);  // 000CA55D mov [esp+0x1C], ecx
    c.edi = c.edi - c.ebp;  // 000CA561 sub edi, ebp
    W32(c.esp + 0x18u, c.ebx);  // 000CA563 mov [esp+0x18], ebx
loc_000CA567:
    if (R32(c.ecx + c.esi * 1) != 0x0u) {  // 000CA56B jz 0x000CA59C
        if (c.ebx == 0x1u) {  // 000CA570 jnz 0x000CA587
            c.eax = 0u;  // 000CA572 xor eax, eax
            Push(c, c.eax);  // 000CA574 push eax
            CallAt(c, 0x000CA250, 0x000CA57A);  // 000CA575 call 0x000CA250
            c.ebp = R32(c.esp + 0x14u);  // 000CA57A mov ebp, [esp+0x14]
            c.ecx = R32(c.esp + 0x20u);  // 000CA57E mov ecx, [esp+0x20]
            c.esp = c.esp + 0x4u;  // 000CA582 add esp, 0x04
            goto loc_000CA59F;  // 000CA585 jmp 0x000CA59F
        }
        c.eax = R32(c.esi);  // 000CA587 mov eax, [esi]
        Push(c, c.eax);  // 000CA589 push eax
        CallAt(c, 0x000CA250, 0x000CA58F);  // 000CA58A call 0x000CA250
        c.ebp = R32(c.esp + 0x14u);  // 000CA58F mov ebp, [esp+0x14]
        c.ecx = R32(c.esp + 0x20u);  // 000CA593 mov ecx, [esp+0x20]
        c.esp = c.esp + 0x4u;  // 000CA597 add esp, 0x04
        goto loc_000CA59F;  // 000CA59A jmp 0x000CA59F
    }
    c.eax = c.eax | 0xFFFFFFFFu;  // 000CA59C or eax, 0xFFFFFFFF
loc_000CA59F:
    W32(c.edi + c.esi * 1, c.eax);  // 000CA59F mov [edi+esi*1], eax
    c.eax = R32(c.esp + 0x18u);  // 000CA5A2 mov eax, [esp+0x18]
    c.esi = c.esi + 0x4u;  // 000CA5A6 add esi, 0x04
    c.eax = c.eax - 1u;  // 000CA5A9 dec eax
    ua = c.eax;
    W32(c.esp + 0x18u, c.eax);  // 000CA5AA mov [esp+0x18], eax
    if (ua != 0) goto loc_000CA567;  // 000CA5AE jnz 0x000CA567
loc_000CA5B0:
    c.esi = 0u;  // 000CA5B0 xor esi, esi
    if (int32_t(c.ebx) <= 0) goto loc_000CA5E9;  // 000CA5B4 jle 0x000CA5E9
    c.edi = c.ebp;  // 000CA5B6 mov edi, ebp
    c.edx = c.esp + 0xA0u;  // 000CA5B8 lea edx, [esp+0xA0]
    c.edi = c.edi - c.edx;  // 000CA5BF sub edi, edx
loc_000CA5C1:
    c.eax = R32(c.esp + c.esi * 4 + 0xA0u);  // 000CA5C1 mov eax, [esp+esi*4+0xA0]
    if (c.eax != 0xFFFFFFFFu) {  // 000CA5CB jz 0x000CA5E4
        c.ecx = c.edi + c.esi * 4;  // 000CA5CD lea ecx, [edi+esi*4]
        c.edx = R32(c.esp + c.ecx * 1 + 0xA0u);  // 000CA5D0 mov edx, [esp+ecx*1+0xA0]
        Push(c, c.edx);  // 000CA5D7 push edx
        CallAt(c, 0x000CA380, 0x000CA5DD);  // 000CA5D8 call 0x000CA380
        c.ebp = R32(c.esp + 0x14u);  // 000CA5DD mov ebp, [esp+0x14]
        c.esp = c.esp + 0x4u;  // 000CA5E1 add esp, 0x04
    }
    c.esi = c.esi + 1u;  // 000CA5E4 inc esi
    if (int32_t(c.esi) < int32_t(c.ebx)) goto loc_000CA5C1;  // 000CA5E7 jl 0x000CA5C1
loc_000CA5E9:
    c.eax = 0u;  // 000CA5E9 xor eax, eax
    if (int32_t(c.ebx) <= 0) goto loc_000CA608;  // 000CA5ED jle 0x000CA608
loc_000CA5F0:
    c.ecx = R32(c.ebp + c.eax * 4);  // 000CA5F0 mov ecx, [ebp+eax*4]
    c.edx = R32(c.ecx + 0x40u);  // 000CA5F4 mov edx, [ecx+0x40]
    if (c.edx != 0) {  // 000CA5F9 jz 0x000CA603
        W32(c.esp + 0x14u, 0x1u);  // 000CA5FB mov dword ptr [esp+0x14], 0x01
    }
    c.eax = c.eax + 1u;  // 000CA603 inc eax
    if (int32_t(c.eax) < int32_t(c.ebx)) goto loc_000CA5F0;  // 000CA606 jl 0x000CA5F0
loc_000CA608:
    c.eax = R32(c.esp + 0x14u);  // 000CA608 mov eax, [esp+0x14]
    c.edi = Pop(c);  // 000CA60C pop edi
    c.esi = Pop(c);  // 000CA60D pop esi
    c.ebp = Pop(c);  // 000CA60E pop ebp
    c.ebx = Pop(c);  // 000CA60F pop ebx
    c.esp = c.esp + 0x110u;  // 000CA610 add esp, 0x110
    return Ret(c);  // 000CA616 ret
}

// HandlePool_Init: a handle pool over a block of the count and item size given (power-of-two mask, a free and a used list), every item linked on the free list with its index; 0 for a bad count or size
void HandlePool_Init(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 000CB390 push esi
    Push(c, c.edi);  // 000CB391 push edi
    c.edi = R32(c.esp + 0x14u);  // 000CB392 mov edi, [esp+0x14]
    if (int32_t(c.edi) <= 0) goto loc_000CB435;  // 000CB398 jle 0x000CB435
    if (c.edi > 0xFFFFFu) goto loc_000CB435;  // 000CB3A4 jnbe 0x000CB435
    c.esi = R32(c.esp + 0x18u);  // 000CB3AA mov esi, [esp+0x18]
    if (c.esi < 0xCu) goto loc_000CB435;  // 000CB3B1 jb 0x000CB435
    c.ecx = 0u;  // 000CB3B7 xor ecx, ecx
    c.eax = c.edi;  // 000CB3B9 mov eax, edi
    goto loc_000CB3C0;  // 000CB3BB jmp 0x000CB3C0
loc_000CB3C0:
    c.eax = uint32_t(int32_t(c.eax) >> 1u);  // 000CB3C0 sar eax, 0x01
    c.ecx = c.ecx + 1u;  // 000CB3C2 inc ecx
    if (c.eax != 0) goto loc_000CB3C0;  // 000CB3C5 jnz 0x000CB3C0
    c.edx = R32(c.esp + 0xCu);  // 000CB3C7 mov edx, [esp+0x0C]
    c.eax = R32(c.esp + 0x10u);  // 000CB3CB mov eax, [esp+0x10]
    W32(c.edx, c.eax);  // 000CB3CF mov [edx], eax
    c.eax = 0x1u;  // 000CB3D1 mov eax, 0x01
    c.eax = c.eax << (c.ecx & 31);  // 000CB3D6 shl eax, cl
    W32(c.edx + 0x1Cu, c.esi);  // 000CB3D8 mov [edx+0x1C], esi
    W32(c.edx + 0x20u, c.edi);  // 000CB3DB mov [edx+0x20], edi
    c.esi = c.esi | 0xFFFFFFFFu;  // 000CB3DE or esi, 0xFFFFFFFF
    c.eax = c.eax - 1u;  // 000CB3E1 dec eax
    W32(c.edx + 0x24u, c.eax);  // 000CB3E2 mov [edx+0x24], eax
    c.ecx = c.edx + 0x4u;  // 000CB3E5 lea ecx, [edx+0x04]
    W32(c.ecx + 0x8u, c.esi);  // 000CB3E8 mov [ecx+0x08], esi
    c.eax = c.edx + 0x10u;  // 000CB3EB lea eax, [edx+0x10]
    W32(c.ecx, c.ecx);  // 000CB3EE mov [ecx], ecx
    W32(c.ecx + 0x4u, c.ecx);  // 000CB3F0 mov [ecx+0x04], ecx
    W32(c.eax + 0x8u, c.esi);  // 000CB3F3 mov [eax+0x08], esi
    c.esi = 0u;  // 000CB3F6 xor esi, esi
    ua = c.edi;
    W32(c.eax, c.eax);  // 000CB3FA mov [eax], eax
    W32(c.eax + 0x4u, c.eax);  // 000CB3FC mov [eax+0x04], eax
    if (int32_t(ua) <= 0) goto loc_000CB42D;  // 000CB3FF jle 0x000CB42D
    Push(c, c.ebx);  // 000CB401 push ebx
loc_000CB402:
    c.eax = R32(c.edx + 0x1Cu);  // 000CB402 mov eax, [edx+0x1C]
    c.ebx = R32(c.edx);  // 000CB405 mov ebx, [edx]
    c.eax = uint32_t(int32_t(c.eax) * int32_t(c.esi));  // 000CB407 imul eax, esi
    c.eax = c.eax + c.ebx;  // 000CB40A add eax, ebx
    c.ebx = c.esi;  // 000CB40C mov ebx, esi
    c.ebx = c.ebx | 0x80000000u;  // 000CB40E or ebx, 0x80000000
    W32(c.eax + 0x8u, c.ebx);  // 000CB414 mov [eax+0x08], ebx
    W32(c.eax, c.ecx);  // 000CB417 mov [eax], ecx
    c.ebx = R32(c.ecx + 0x4u);  // 000CB419 mov ebx, [ecx+0x04]
    W32(c.eax + 0x4u, c.ebx);  // 000CB41C mov [eax+0x04], ebx
    c.ebx = R32(c.ecx + 0x4u);  // 000CB41F mov ebx, [ecx+0x04]
    c.esi = c.esi + 1u;  // 000CB422 inc esi
    ua = c.esi; ub = c.edi;
    W32(c.ebx, c.eax);  // 000CB425 mov [ebx], eax
    W32(c.ecx + 0x4u, c.eax);  // 000CB427 mov [ecx+0x04], eax
    if (int32_t(ua) < int32_t(ub)) goto loc_000CB402;  // 000CB42A jl 0x000CB402
    c.ebx = Pop(c);  // 000CB42C pop ebx
loc_000CB42D:
    c.edi = Pop(c);  // 000CB42D pop edi
    c.eax = 0x1u;  // 000CB42E mov eax, 0x01
    c.esi = Pop(c);  // 000CB433 pop esi
    return Ret(c);  // 000CB434 ret
loc_000CB435:
    c.edi = Pop(c);  // 000CB435 pop edi
    c.eax = 0u;  // 000CB436 xor eax, eax
    c.esi = Pop(c);  // 000CB438 pop esi
    return Ret(c);  // 000CB439 ret
}

}  // namespace
}  // namespace decomp

using namespace decomp;

DECOMP_FUNC(000B4190) { CM_AllocWorld(ctx); }
DECOMP_FUNC(000BE2A0) { CM_WorldSize(ctx); }
DECOMP_FUNC(000BE8A0) { PhysWorld_Init(ctx); }
DECOMP_FUNC(000C5790) { BitMask64_Test(ctx); }
DECOMP_FUNC(000CA500) { File_ServiceRequests(ctx); }
DECOMP_FUNC(000CB390) { HandlePool_Init(ctx); }
