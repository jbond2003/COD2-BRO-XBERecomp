// game / g_main, agent 2 round 57: large functions of docs/decomp/LARGE.md, instruction by instruction, drafted by
// tools/decomp/draft.py (each line keeps the instruction it comes from): the same registers, pushes and return addresses as
// the game. How each was checked is in its row of the batch table.
#include <cmath>

#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;


// Bro_ResolveAnimScripts (0024A070): the soldiers' anim script functions found by name (anim_main_*, anim_exit_*) through the level's function table and kept in the globals from 0x927098, a message for each main one not found
void Bro_ResolveAnimScripts(X86Context& c) {
    c.esp = c.esp - 0x80u;  // 0024A070 sub esp, 0x80
    c.edx = 0x83A884u;  // 0024A076 mov edx, 0x83A884
    CallAt(c, 0x00292FE0, 0x0024A080);  // 0024A07B call 0x00292FE0
    c.ecx = 0x927170u;  // 0024A080 mov ecx, 0x927170
    c.edx = 0u;  // 0024A085 xor edx, edx
loc_0024A087:
    if (c.eax == R32(c.ecx)) goto loc_0024AA3F;  // 0024A089 jz 0x0024AA3F
    c.edx = c.edx + 1u;  // 0024A08F inc edx
    c.ecx = c.ecx + 0x8u;  // 0024A090 add ecx, 0x08
    if (int32_t(c.edx) < int32_t(0x34u)) goto loc_0024A087;  // 0024A096 jl 0x0024A087
    Push(c, 0x83A884u);  // 0024A098 push 0x83A884
    c.eax = c.esp + 0x4u;  // 0024A09D lea eax, [esp+0x04]
    Push(c, 0x832320u);  // 0024A0A1 push 0x832320
    Push(c, c.eax);  // 0024A0A6 push eax
    CallAt(c, 0x001EE901, 0x0024A0AC);  // 0024A0A7 call 0x001EE901
    c.esp = c.esp + 0xCu;  // 0024A0AC add esp, 0x0C
    c.ecx = 0u;  // 0024A0AF xor ecx, ecx
loc_0024A0B1:
    c.edx = 0x83A870u;  // 0024A0B1 mov edx, 0x83A870
    W32(0x987B70u, c.ecx);  // 0024A0B6 mov [0x00987B70], ecx
    CallAt(c, 0x00292FE0, 0x0024A0C1);  // 0024A0BC call 0x00292FE0
    c.edx = 0x927170u;  // 0024A0C1 mov edx, 0x927170
    c.ecx = 0u;  // 0024A0C6 xor ecx, ecx
loc_0024A0C8:
    if (c.eax == R32(c.edx)) goto loc_0024AA47;  // 0024A0CA jz 0x0024AA47
    c.ecx = c.ecx + 1u;  // 0024A0D0 inc ecx
    c.edx = c.edx + 0x8u;  // 0024A0D1 add edx, 0x08
    if (int32_t(c.ecx) < int32_t(0x34u)) goto loc_0024A0C8;  // 0024A0D7 jl 0x0024A0C8
    Push(c, 0x83A870u);  // 0024A0D9 push 0x83A870
    c.ecx = c.esp + 0x4u;  // 0024A0DE lea ecx, [esp+0x04]
    Push(c, 0x832320u);  // 0024A0E2 push 0x832320
    Push(c, c.ecx);  // 0024A0E7 push ecx
    CallAt(c, 0x001EE901, 0x0024A0ED);  // 0024A0E8 call 0x001EE901
    c.esp = c.esp + 0xCu;  // 0024A0ED add esp, 0x0C
    c.edx = 0u;  // 0024A0F0 xor edx, edx
loc_0024A0F2:
    W32(0x987AA0u, c.edx);  // 0024A0F2 mov [0x00987AA0], edx
    c.edx = 0x83A850u;  // 0024A0F8 mov edx, 0x83A850
    CallAt(c, 0x00292FE0, 0x0024A102);  // 0024A0FD call 0x00292FE0
    c.edx = 0x927170u;  // 0024A102 mov edx, 0x927170
    c.ecx = 0u;  // 0024A107 xor ecx, ecx
    c.esp = c.esp;  // 0024A109 lea esp, [esp]
loc_0024A110:
    if (c.eax == R32(c.edx)) goto loc_0024AA4F;  // 0024A112 jz 0x0024AA4F
    c.ecx = c.ecx + 1u;  // 0024A118 inc ecx
    c.edx = c.edx + 0x8u;  // 0024A119 add edx, 0x08
    if (int32_t(c.ecx) < int32_t(0x34u)) goto loc_0024A110;  // 0024A11F jl 0x0024A110
    Push(c, 0x83A850u);  // 0024A121 push 0x83A850
    c.edx = c.esp + 0x4u;  // 0024A126 lea edx, [esp+0x04]
    Push(c, 0x832320u);  // 0024A12A push 0x832320
    Push(c, c.edx);  // 0024A12F push edx
    CallAt(c, 0x001EE901, 0x0024A135);  // 0024A130 call 0x001EE901
    c.esp = c.esp + 0xCu;  // 0024A135 add esp, 0x0C
    c.edx = 0u;  // 0024A138 xor edx, edx
loc_0024A13A:
    W32(0x987AB0u, c.edx);  // 0024A13A mov [0x00987AB0], edx
    c.edx = 0x83A834u;  // 0024A140 mov edx, 0x83A834
    CallAt(c, 0x00292FE0, 0x0024A14A);  // 0024A145 call 0x00292FE0
    c.edx = 0x927170u;  // 0024A14A mov edx, 0x927170
    c.ecx = 0u;  // 0024A14F xor ecx, ecx
loc_0024A151:
    if (c.eax == R32(c.edx)) goto loc_0024AA57;  // 0024A153 jz 0x0024AA57
    c.ecx = c.ecx + 1u;  // 0024A159 inc ecx
    c.edx = c.edx + 0x8u;  // 0024A15A add edx, 0x08
    if (int32_t(c.ecx) < int32_t(0x34u)) goto loc_0024A151;  // 0024A160 jl 0x0024A151
    Push(c, 0x83A834u);  // 0024A162 push 0x83A834
    c.eax = c.esp + 0x4u;  // 0024A167 lea eax, [esp+0x04]
    Push(c, 0x832320u);  // 0024A16B push 0x832320
    Push(c, c.eax);  // 0024A170 push eax
    CallAt(c, 0x001EE901, 0x0024A176);  // 0024A171 call 0x001EE901
    c.esp = c.esp + 0xCu;  // 0024A176 add esp, 0x0C
    c.edx = 0u;  // 0024A179 xor edx, edx
loc_0024A17B:
    W32(0x987AC0u, c.edx);  // 0024A17B mov [0x00987AC0], edx
    c.edx = 0x83A818u;  // 0024A181 mov edx, 0x83A818
    CallAt(c, 0x00292FE0, 0x0024A18B);  // 0024A186 call 0x00292FE0
    c.edx = 0x927170u;  // 0024A18B mov edx, 0x927170
    c.ecx = 0u;  // 0024A190 xor ecx, ecx
loc_0024A192:
    if (c.eax == R32(c.edx)) goto loc_0024AA5F;  // 0024A194 jz 0x0024AA5F
    c.ecx = c.ecx + 1u;  // 0024A19A inc ecx
    c.edx = c.edx + 0x8u;  // 0024A19B add edx, 0x08
    if (int32_t(c.ecx) < int32_t(0x34u)) goto loc_0024A192;  // 0024A1A1 jl 0x0024A192
    Push(c, 0x83A818u);  // 0024A1A3 push 0x83A818
    c.ecx = c.esp + 0x4u;  // 0024A1A8 lea ecx, [esp+0x04]
    Push(c, 0x832320u);  // 0024A1AC push 0x832320
    Push(c, c.ecx);  // 0024A1B1 push ecx
    CallAt(c, 0x001EE901, 0x0024A1B7);  // 0024A1B2 call 0x001EE901
    c.esp = c.esp + 0xCu;  // 0024A1B7 add esp, 0x0C
    c.edx = 0u;  // 0024A1BA xor edx, edx
loc_0024A1BC:
    W32(0x987AD0u, c.edx);  // 0024A1BC mov [0x00987AD0], edx
    c.edx = 0x83A800u;  // 0024A1C2 mov edx, 0x83A800
    CallAt(c, 0x00292FE0, 0x0024A1CC);  // 0024A1C7 call 0x00292FE0
    c.edx = 0x927170u;  // 0024A1CC mov edx, 0x927170
    c.ecx = 0u;  // 0024A1D1 xor ecx, ecx
loc_0024A1D3:
    if (c.eax == R32(c.edx)) goto loc_0024AA67;  // 0024A1D5 jz 0x0024AA67
    c.ecx = c.ecx + 1u;  // 0024A1DB inc ecx
    c.edx = c.edx + 0x8u;  // 0024A1DC add edx, 0x08
    if (int32_t(c.ecx) < int32_t(0x34u)) goto loc_0024A1D3;  // 0024A1E2 jl 0x0024A1D3
    Push(c, 0x83A800u);  // 0024A1E4 push 0x83A800
    c.edx = c.esp + 0x4u;  // 0024A1E9 lea edx, [esp+0x04]
    Push(c, 0x832320u);  // 0024A1ED push 0x832320
    Push(c, c.edx);  // 0024A1F2 push edx
    CallAt(c, 0x001EE901, 0x0024A1F8);  // 0024A1F3 call 0x001EE901
    c.esp = c.esp + 0xCu;  // 0024A1F8 add esp, 0x0C
    c.edx = 0u;  // 0024A1FB xor edx, edx
loc_0024A1FD:
    W32(0x987AE0u, c.edx);  // 0024A1FD mov [0x00987AE0], edx
    c.edx = 0x83A7E8u;  // 0024A203 mov edx, 0x83A7E8
    CallAt(c, 0x00292FE0, 0x0024A20D);  // 0024A208 call 0x00292FE0
    c.edx = 0x927170u;  // 0024A20D mov edx, 0x927170
    c.ecx = 0u;  // 0024A212 xor ecx, ecx
loc_0024A214:
    if (c.eax == R32(c.edx)) goto loc_0024AA6F;  // 0024A216 jz 0x0024AA6F
    c.ecx = c.ecx + 1u;  // 0024A21C inc ecx
    c.edx = c.edx + 0x8u;  // 0024A21D add edx, 0x08
    if (int32_t(c.ecx) < int32_t(0x34u)) goto loc_0024A214;  // 0024A223 jl 0x0024A214
    Push(c, 0x83A7E8u);  // 0024A225 push 0x83A7E8
    c.eax = c.esp + 0x4u;  // 0024A22A lea eax, [esp+0x04]
    Push(c, 0x832320u);  // 0024A22E push 0x832320
    Push(c, c.eax);  // 0024A233 push eax
    CallAt(c, 0x001EE901, 0x0024A239);  // 0024A234 call 0x001EE901
    c.esp = c.esp + 0xCu;  // 0024A239 add esp, 0x0C
    c.edx = 0u;  // 0024A23C xor edx, edx
loc_0024A23E:
    W32(0x987AF0u, c.edx);  // 0024A23E mov [0x00987AF0], edx
    c.edx = 0x83A7D0u;  // 0024A244 mov edx, 0x83A7D0
    CallAt(c, 0x00292FE0, 0x0024A24E);  // 0024A249 call 0x00292FE0
    c.edx = 0x927170u;  // 0024A24E mov edx, 0x927170
    c.ecx = 0u;  // 0024A253 xor ecx, ecx
loc_0024A255:
    if (c.eax == R32(c.edx)) goto loc_0024AA77;  // 0024A257 jz 0x0024AA77
    c.ecx = c.ecx + 1u;  // 0024A25D inc ecx
    c.edx = c.edx + 0x8u;  // 0024A25E add edx, 0x08
    if (int32_t(c.ecx) < int32_t(0x34u)) goto loc_0024A255;  // 0024A264 jl 0x0024A255
    Push(c, 0x83A7D0u);  // 0024A266 push 0x83A7D0
    c.ecx = c.esp + 0x4u;  // 0024A26B lea ecx, [esp+0x04]
    Push(c, 0x832320u);  // 0024A26F push 0x832320
    Push(c, c.ecx);  // 0024A274 push ecx
    CallAt(c, 0x001EE901, 0x0024A27A);  // 0024A275 call 0x001EE901
    c.esp = c.esp + 0xCu;  // 0024A27A add esp, 0x0C
    c.edx = 0u;  // 0024A27D xor edx, edx
loc_0024A27F:
    W32(0x987B00u, c.edx);  // 0024A27F mov [0x00987B00], edx
    c.edx = 0x83A7B8u;  // 0024A285 mov edx, 0x83A7B8
    CallAt(c, 0x00292FE0, 0x0024A28F);  // 0024A28A call 0x00292FE0
    c.edx = 0x927170u;  // 0024A28F mov edx, 0x927170
    c.ecx = 0u;  // 0024A294 xor ecx, ecx
loc_0024A296:
    if (c.eax == R32(c.edx)) goto loc_0024AA7F;  // 0024A298 jz 0x0024AA7F
    c.ecx = c.ecx + 1u;  // 0024A29E inc ecx
    c.edx = c.edx + 0x8u;  // 0024A29F add edx, 0x08
    if (int32_t(c.ecx) < int32_t(0x34u)) goto loc_0024A296;  // 0024A2A5 jl 0x0024A296
    Push(c, 0x83A7B8u);  // 0024A2A7 push 0x83A7B8
    c.edx = c.esp + 0x4u;  // 0024A2AC lea edx, [esp+0x04]
    Push(c, 0x832320u);  // 0024A2B0 push 0x832320
    Push(c, c.edx);  // 0024A2B5 push edx
    CallAt(c, 0x001EE901, 0x0024A2BB);  // 0024A2B6 call 0x001EE901
    c.esp = c.esp + 0xCu;  // 0024A2BB add esp, 0x0C
    c.edx = 0u;  // 0024A2BE xor edx, edx
loc_0024A2C0:
    W32(0x987B10u, c.edx);  // 0024A2C0 mov [0x00987B10], edx
    c.edx = 0x83A7A0u;  // 0024A2C6 mov edx, 0x83A7A0
    CallAt(c, 0x00292FE0, 0x0024A2D0);  // 0024A2CB call 0x00292FE0
    c.edx = 0x927170u;  // 0024A2D0 mov edx, 0x927170
    c.ecx = 0u;  // 0024A2D5 xor ecx, ecx
loc_0024A2D7:
    if (c.eax == R32(c.edx)) goto loc_0024AA87;  // 0024A2D9 jz 0x0024AA87
    c.ecx = c.ecx + 1u;  // 0024A2DF inc ecx
    c.edx = c.edx + 0x8u;  // 0024A2E0 add edx, 0x08
    if (int32_t(c.ecx) < int32_t(0x34u)) goto loc_0024A2D7;  // 0024A2E6 jl 0x0024A2D7
    Push(c, 0x83A7A0u);  // 0024A2E8 push 0x83A7A0
    c.eax = c.esp + 0x4u;  // 0024A2ED lea eax, [esp+0x04]
    Push(c, 0x832320u);  // 0024A2F1 push 0x832320
    Push(c, c.eax);  // 0024A2F6 push eax
    CallAt(c, 0x001EE901, 0x0024A2FC);  // 0024A2F7 call 0x001EE901
    c.esp = c.esp + 0xCu;  // 0024A2FC add esp, 0x0C
    c.edx = 0u;  // 0024A2FF xor edx, edx
loc_0024A301:
    W32(0x987B20u, c.edx);  // 0024A301 mov [0x00987B20], edx
    c.edx = 0x83A784u;  // 0024A307 mov edx, 0x83A784
    CallAt(c, 0x00292FE0, 0x0024A311);  // 0024A30C call 0x00292FE0
    c.edx = 0x927170u;  // 0024A311 mov edx, 0x927170
    c.ecx = 0u;  // 0024A316 xor ecx, ecx
loc_0024A318:
    if (c.eax == R32(c.edx)) goto loc_0024AA8F;  // 0024A31A jz 0x0024AA8F
    c.ecx = c.ecx + 1u;  // 0024A320 inc ecx
    c.edx = c.edx + 0x8u;  // 0024A321 add edx, 0x08
    if (int32_t(c.ecx) < int32_t(0x34u)) goto loc_0024A318;  // 0024A327 jl 0x0024A318
    Push(c, 0x83A784u);  // 0024A329 push 0x83A784
    c.ecx = c.esp + 0x4u;  // 0024A32E lea ecx, [esp+0x04]
    Push(c, 0x832320u);  // 0024A332 push 0x832320
    Push(c, c.ecx);  // 0024A337 push ecx
    CallAt(c, 0x001EE901, 0x0024A33D);  // 0024A338 call 0x001EE901
    c.esp = c.esp + 0xCu;  // 0024A33D add esp, 0x0C
    c.edx = 0u;  // 0024A340 xor edx, edx
loc_0024A342:
    W32(0x987B30u, c.edx);  // 0024A342 mov [0x00987B30], edx
    c.edx = 0x83A768u;  // 0024A348 mov edx, 0x83A768
    CallAt(c, 0x00292FE0, 0x0024A352);  // 0024A34D call 0x00292FE0
    c.edx = 0x927170u;  // 0024A352 mov edx, 0x927170
    c.ecx = 0u;  // 0024A357 xor ecx, ecx
    c.esp = c.esp;  // 0024A359 lea esp, [esp]
loc_0024A360:
    if (c.eax == R32(c.edx)) goto loc_0024AA97;  // 0024A362 jz 0x0024AA97
    c.ecx = c.ecx + 1u;  // 0024A368 inc ecx
    c.edx = c.edx + 0x8u;  // 0024A369 add edx, 0x08
    if (int32_t(c.ecx) < int32_t(0x34u)) goto loc_0024A360;  // 0024A36F jl 0x0024A360
    Push(c, 0x83A768u);  // 0024A371 push 0x83A768
    c.edx = c.esp + 0x4u;  // 0024A376 lea edx, [esp+0x04]
    Push(c, 0x832320u);  // 0024A37A push 0x832320
    Push(c, c.edx);  // 0024A37F push edx
    CallAt(c, 0x001EE901, 0x0024A385);  // 0024A380 call 0x001EE901
    c.esp = c.esp + 0xCu;  // 0024A385 add esp, 0x0C
    c.edx = 0u;  // 0024A388 xor edx, edx
loc_0024A38A:
    W32(0x987B40u, c.edx);  // 0024A38A mov [0x00987B40], edx
    c.edx = 0x83A758u;  // 0024A390 mov edx, 0x83A758
    CallAt(c, 0x00292FE0, 0x0024A39A);  // 0024A395 call 0x00292FE0
    c.edx = 0x927170u;  // 0024A39A mov edx, 0x927170
    c.ecx = 0u;  // 0024A39F xor ecx, ecx
loc_0024A3A1:
    if (c.eax == R32(c.edx)) goto loc_0024AA9F;  // 0024A3A3 jz 0x0024AA9F
    c.ecx = c.ecx + 1u;  // 0024A3A9 inc ecx
    c.edx = c.edx + 0x8u;  // 0024A3AA add edx, 0x08
    if (int32_t(c.ecx) < int32_t(0x34u)) goto loc_0024A3A1;  // 0024A3B0 jl 0x0024A3A1
    Push(c, 0x83A758u);  // 0024A3B2 push 0x83A758
    c.eax = c.esp + 0x4u;  // 0024A3B7 lea eax, [esp+0x04]
    Push(c, 0x832320u);  // 0024A3BB push 0x832320
    Push(c, c.eax);  // 0024A3C0 push eax
    CallAt(c, 0x001EE901, 0x0024A3C6);  // 0024A3C1 call 0x001EE901
    c.esp = c.esp + 0xCu;  // 0024A3C6 add esp, 0x0C
    c.edx = 0u;  // 0024A3C9 xor edx, edx
loc_0024A3CB:
    W32(0x987B50u, c.edx);  // 0024A3CB mov [0x00987B50], edx
    c.edx = 0x83A738u;  // 0024A3D1 mov edx, 0x83A738
    CallAt(c, 0x00292FE0, 0x0024A3DB);  // 0024A3D6 call 0x00292FE0
    c.edx = 0x927170u;  // 0024A3DB mov edx, 0x927170
    c.ecx = 0u;  // 0024A3E0 xor ecx, ecx
loc_0024A3E2:
    if (c.eax == R32(c.edx)) goto loc_0024AAA7;  // 0024A3E4 jz 0x0024AAA7
    c.ecx = c.ecx + 1u;  // 0024A3EA inc ecx
    c.edx = c.edx + 0x8u;  // 0024A3EB add edx, 0x08
    if (int32_t(c.ecx) < int32_t(0x34u)) goto loc_0024A3E2;  // 0024A3F1 jl 0x0024A3E2
    Push(c, 0x83A738u);  // 0024A3F3 push 0x83A738
    c.ecx = c.esp + 0x4u;  // 0024A3F8 lea ecx, [esp+0x04]
    Push(c, 0x832320u);  // 0024A3FC push 0x832320
    Push(c, c.ecx);  // 0024A401 push ecx
    CallAt(c, 0x001EE901, 0x0024A407);  // 0024A402 call 0x001EE901
    c.esp = c.esp + 0xCu;  // 0024A407 add esp, 0x0C
    c.edx = 0u;  // 0024A40A xor edx, edx
loc_0024A40C:
    W32(0x987B60u, c.edx);  // 0024A40C mov [0x00987B60], edx
    c.edx = 0x83A728u;  // 0024A412 mov edx, 0x83A728
    CallAt(c, 0x00292FE0, 0x0024A41C);  // 0024A417 call 0x00292FE0
    c.edx = 0x927170u;  // 0024A41C mov edx, 0x927170
    c.ecx = 0u;  // 0024A421 xor ecx, ecx
loc_0024A423:
    if (c.eax == R32(c.edx)) goto loc_0024AAAF;  // 0024A425 jz 0x0024AAAF
    c.ecx = c.ecx + 1u;  // 0024A42B inc ecx
    c.edx = c.edx + 0x8u;  // 0024A42C add edx, 0x08
    if (int32_t(c.ecx) < int32_t(0x34u)) goto loc_0024A423;  // 0024A432 jl 0x0024A423
    Push(c, 0x83A728u);  // 0024A434 push 0x83A728
    c.edx = c.esp + 0x4u;  // 0024A439 lea edx, [esp+0x04]
    Push(c, 0x832320u);  // 0024A43D push 0x832320
    Push(c, c.edx);  // 0024A442 push edx
    CallAt(c, 0x001EE901, 0x0024A448);  // 0024A443 call 0x001EE901
    c.esp = c.esp + 0xCu;  // 0024A448 add esp, 0x0C
    c.edx = 0u;  // 0024A44B xor edx, edx
loc_0024A44D:
    W32(0x987B80u, c.edx);  // 0024A44D mov [0x00987B80], edx
    c.edx = 0x83A714u;  // 0024A453 mov edx, 0x83A714
    CallAt(c, 0x00292FE0, 0x0024A45D);  // 0024A458 call 0x00292FE0
    c.edx = 0x927170u;  // 0024A45D mov edx, 0x927170
    c.ecx = 0u;  // 0024A462 xor ecx, ecx
loc_0024A464:
    if (c.eax == R32(c.edx)) goto loc_0024AAB7;  // 0024A466 jz 0x0024AAB7
    c.ecx = c.ecx + 1u;  // 0024A46C inc ecx
    c.edx = c.edx + 0x8u;  // 0024A46D add edx, 0x08
    if (int32_t(c.ecx) < int32_t(0x34u)) goto loc_0024A464;  // 0024A473 jl 0x0024A464
    Push(c, 0x83A714u);  // 0024A475 push 0x83A714
    c.eax = c.esp + 0x4u;  // 0024A47A lea eax, [esp+0x04]
    Push(c, 0x832320u);  // 0024A47E push 0x832320
    Push(c, c.eax);  // 0024A483 push eax
    CallAt(c, 0x001EE901, 0x0024A489);  // 0024A484 call 0x001EE901
    c.esp = c.esp + 0xCu;  // 0024A489 add esp, 0x0C
    c.edx = 0u;  // 0024A48C xor edx, edx
loc_0024A48E:
    W32(0x987B90u, c.edx);  // 0024A48E mov [0x00987B90], edx
    c.edx = 0x83A704u;  // 0024A494 mov edx, 0x83A704
    CallAt(c, 0x00292FE0, 0x0024A49E);  // 0024A499 call 0x00292FE0
    c.edx = 0x927170u;  // 0024A49E mov edx, 0x927170
    c.ecx = 0u;  // 0024A4A3 xor ecx, ecx
loc_0024A4A5:
    if (c.eax == R32(c.edx)) goto loc_0024AABF;  // 0024A4A7 jz 0x0024AABF
    c.ecx = c.ecx + 1u;  // 0024A4AD inc ecx
    c.edx = c.edx + 0x8u;  // 0024A4AE add edx, 0x08
    if (int32_t(c.ecx) < int32_t(0x34u)) goto loc_0024A4A5;  // 0024A4B4 jl 0x0024A4A5
    Push(c, 0x83A704u);  // 0024A4B6 push 0x83A704
    c.ecx = c.esp + 0x4u;  // 0024A4BB lea ecx, [esp+0x04]
    Push(c, 0x832320u);  // 0024A4BF push 0x832320
    Push(c, c.ecx);  // 0024A4C4 push ecx
    CallAt(c, 0x001EE901, 0x0024A4CA);  // 0024A4C5 call 0x001EE901
    c.esp = c.esp + 0xCu;  // 0024A4CA add esp, 0x0C
    c.edx = 0u;  // 0024A4CD xor edx, edx
loc_0024A4CF:
    W32(0x987BC0u, c.edx);  // 0024A4CF mov [0x00987BC0], edx
    c.edx = 0x83A6F4u;  // 0024A4D5 mov edx, 0x83A6F4
    CallAt(c, 0x00292FE0, 0x0024A4DF);  // 0024A4DA call 0x00292FE0
    c.edx = 0x927170u;  // 0024A4DF mov edx, 0x927170
    c.ecx = 0u;  // 0024A4E4 xor ecx, ecx
loc_0024A4E6:
    if (c.eax == R32(c.edx)) goto loc_0024AAC7;  // 0024A4E8 jz 0x0024AAC7
    c.ecx = c.ecx + 1u;  // 0024A4EE inc ecx
    c.edx = c.edx + 0x8u;  // 0024A4EF add edx, 0x08
    if (int32_t(c.ecx) < int32_t(0x34u)) goto loc_0024A4E6;  // 0024A4F5 jl 0x0024A4E6
    Push(c, 0x83A6F4u);  // 0024A4F7 push 0x83A6F4
    c.edx = c.esp + 0x4u;  // 0024A4FC lea edx, [esp+0x04]
    Push(c, 0x832320u);  // 0024A500 push 0x832320
    Push(c, c.edx);  // 0024A505 push edx
    CallAt(c, 0x001EE901, 0x0024A50B);  // 0024A506 call 0x001EE901
    c.esp = c.esp + 0xCu;  // 0024A50B add esp, 0x0C
    c.edx = 0u;  // 0024A50E xor edx, edx
loc_0024A510:
    W32(0x987BA0u, c.edx);  // 0024A510 mov [0x00987BA0], edx
    c.edx = 0x83A6E0u;  // 0024A516 mov edx, 0x83A6E0
    CallAt(c, 0x00292FE0, 0x0024A520);  // 0024A51B call 0x00292FE0
    c.edx = 0x927170u;  // 0024A520 mov edx, 0x927170
    c.ecx = 0u;  // 0024A525 xor ecx, ecx
loc_0024A527:
    if (c.eax == R32(c.edx)) goto loc_0024AACF;  // 0024A529 jz 0x0024AACF
    c.ecx = c.ecx + 1u;  // 0024A52F inc ecx
    c.edx = c.edx + 0x8u;  // 0024A530 add edx, 0x08
    if (int32_t(c.ecx) < int32_t(0x34u)) goto loc_0024A527;  // 0024A536 jl 0x0024A527
    Push(c, 0x83A6E0u);  // 0024A538 push 0x83A6E0
    c.eax = c.esp + 0x4u;  // 0024A53D lea eax, [esp+0x04]
    Push(c, 0x832320u);  // 0024A541 push 0x832320
    Push(c, c.eax);  // 0024A546 push eax
    CallAt(c, 0x001EE901, 0x0024A54C);  // 0024A547 call 0x001EE901
    c.esp = c.esp + 0xCu;  // 0024A54C add esp, 0x0C
    c.edx = 0u;  // 0024A54F xor edx, edx
loc_0024A551:
    W32(0x987BB0u, c.edx);  // 0024A551 mov [0x00987BB0], edx
    c.edx = 0x83A6C8u;  // 0024A557 mov edx, 0x83A6C8
    CallAt(c, 0x00292FE0, 0x0024A561);  // 0024A55C call 0x00292FE0
    c.edx = 0x927170u;  // 0024A561 mov edx, 0x927170
    c.ecx = 0u;  // 0024A566 xor ecx, ecx
loc_0024A568:
    if (c.eax == R32(c.edx)) goto loc_0024AAD7;  // 0024A56A jz 0x0024AAD7
    c.ecx = c.ecx + 1u;  // 0024A570 inc ecx
    c.edx = c.edx + 0x8u;  // 0024A571 add edx, 0x08
    if (int32_t(c.ecx) < int32_t(0x34u)) goto loc_0024A568;  // 0024A577 jl 0x0024A568
    Push(c, 0x83A6C8u);  // 0024A579 push 0x83A6C8
    c.ecx = c.esp + 0x4u;  // 0024A57E lea ecx, [esp+0x04]
    Push(c, 0x832320u);  // 0024A582 push 0x832320
    Push(c, c.ecx);  // 0024A587 push ecx
    CallAt(c, 0x001EE901, 0x0024A58D);  // 0024A588 call 0x001EE901
    c.esp = c.esp + 0xCu;  // 0024A58D add esp, 0x0C
    c.edx = 0u;  // 0024A590 xor edx, edx
loc_0024A592:
    W32(0x987BD0u, c.edx);  // 0024A592 mov [0x00987BD0], edx
    c.edx = 0x83A6ACu;  // 0024A598 mov edx, 0x83A6AC
    CallAt(c, 0x00292FE0, 0x0024A5A2);  // 0024A59D call 0x00292FE0
    c.edx = 0x927170u;  // 0024A5A2 mov edx, 0x927170
    c.ecx = 0u;  // 0024A5A7 xor ecx, ecx
    c.esp = c.esp;  // 0024A5A9 lea esp, [esp]
loc_0024A5B0:
    if (c.eax == R32(c.edx)) goto loc_0024AADF;  // 0024A5B2 jz 0x0024AADF
    c.ecx = c.ecx + 1u;  // 0024A5B8 inc ecx
    c.edx = c.edx + 0x8u;  // 0024A5B9 add edx, 0x08
    if (int32_t(c.ecx) < int32_t(0x34u)) goto loc_0024A5B0;  // 0024A5BF jl 0x0024A5B0
    Push(c, 0x83A6ACu);  // 0024A5C1 push 0x83A6AC
    c.edx = c.esp + 0x4u;  // 0024A5C6 lea edx, [esp+0x04]
    Push(c, 0x832320u);  // 0024A5CA push 0x832320
    Push(c, c.edx);  // 0024A5CF push edx
    CallAt(c, 0x001EE901, 0x0024A5D5);  // 0024A5D0 call 0x001EE901
    c.esp = c.esp + 0xCu;  // 0024A5D5 add esp, 0x0C
    c.edx = 0u;  // 0024A5D8 xor edx, edx
loc_0024A5DA:
    W32(0x987BE0u, c.edx);  // 0024A5DA mov [0x00987BE0], edx
    c.edx = 0x83A69Cu;  // 0024A5E0 mov edx, 0x83A69C
    CallAt(c, 0x00292FE0, 0x0024A5EA);  // 0024A5E5 call 0x00292FE0
    c.edx = 0x927170u;  // 0024A5EA mov edx, 0x927170
    c.ecx = 0u;  // 0024A5EF xor ecx, ecx
loc_0024A5F1:
    if (c.eax == R32(c.edx)) goto loc_0024AAE7;  // 0024A5F3 jz 0x0024AAE7
    c.ecx = c.ecx + 1u;  // 0024A5F9 inc ecx
    c.edx = c.edx + 0x8u;  // 0024A5FA add edx, 0x08
    if (int32_t(c.ecx) < int32_t(0x34u)) goto loc_0024A5F1;  // 0024A600 jl 0x0024A5F1
    Push(c, 0x83A69Cu);  // 0024A602 push 0x83A69C
    c.eax = c.esp + 0x4u;  // 0024A607 lea eax, [esp+0x04]
    Push(c, 0x832320u);  // 0024A60B push 0x832320
    Push(c, c.eax);  // 0024A610 push eax
    CallAt(c, 0x001EE901, 0x0024A616);  // 0024A611 call 0x001EE901
    c.esp = c.esp + 0xCu;  // 0024A616 add esp, 0x0C
    c.edx = 0u;  // 0024A619 xor edx, edx
loc_0024A61B:
    W32(0x987BF0u, c.edx);  // 0024A61B mov [0x00987BF0], edx
    c.edx = 0x83A68Cu;  // 0024A621 mov edx, 0x83A68C
    CallAt(c, 0x00292FE0, 0x0024A62B);  // 0024A626 call 0x00292FE0
    c.edx = 0x927170u;  // 0024A62B mov edx, 0x927170
    c.ecx = 0u;  // 0024A630 xor ecx, ecx
loc_0024A632:
    if (c.eax == R32(c.edx)) goto loc_0024AAEF;  // 0024A634 jz 0x0024AAEF
    c.ecx = c.ecx + 1u;  // 0024A63A inc ecx
    c.edx = c.edx + 0x8u;  // 0024A63B add edx, 0x08
    if (int32_t(c.ecx) < int32_t(0x34u)) goto loc_0024A632;  // 0024A641 jl 0x0024A632
    c.edx = 0u;  // 0024A643 xor edx, edx
loc_0024A645:
    W32(0x987B74u, c.edx);  // 0024A645 mov [0x00987B74], edx
    c.edx = 0x83A678u;  // 0024A64B mov edx, 0x83A678
    CallAt(c, 0x00292FE0, 0x0024A655);  // 0024A650 call 0x00292FE0
    c.edx = 0x927170u;  // 0024A655 mov edx, 0x927170
    c.ecx = 0u;  // 0024A65A xor ecx, ecx
    c.esp = c.esp;  // 0024A65C lea esp, [esp]
loc_0024A660:
    if (c.eax == R32(c.edx)) goto loc_0024AAF7;  // 0024A662 jz 0x0024AAF7
    c.ecx = c.ecx + 1u;  // 0024A668 inc ecx
    c.edx = c.edx + 0x8u;  // 0024A669 add edx, 0x08
    if (int32_t(c.ecx) < int32_t(0x34u)) goto loc_0024A660;  // 0024A66F jl 0x0024A660
    c.edx = 0u;  // 0024A671 xor edx, edx
loc_0024A673:
    W32(0x987AA4u, c.edx);  // 0024A673 mov [0x00987AA4], edx
    c.edx = 0x83A658u;  // 0024A679 mov edx, 0x83A658
    CallAt(c, 0x00292FE0, 0x0024A683);  // 0024A67E call 0x00292FE0
    c.edx = 0x927170u;  // 0024A683 mov edx, 0x927170
    c.ecx = 0u;  // 0024A688 xor ecx, ecx
    c.ebx = c.ebx;  // 0024A68A lea ebx, [ebx]
loc_0024A690:
    if (c.eax == R32(c.edx)) goto loc_0024AAFF;  // 0024A692 jz 0x0024AAFF
    c.ecx = c.ecx + 1u;  // 0024A698 inc ecx
    c.edx = c.edx + 0x8u;  // 0024A699 add edx, 0x08
    if (int32_t(c.ecx) < int32_t(0x34u)) goto loc_0024A690;  // 0024A69F jl 0x0024A690
    c.edx = 0u;  // 0024A6A1 xor edx, edx
loc_0024A6A3:
    W32(0x987AB4u, c.edx);  // 0024A6A3 mov [0x00987AB4], edx
    c.edx = 0x83A63Cu;  // 0024A6A9 mov edx, 0x83A63C
    CallAt(c, 0x00292FE0, 0x0024A6B3);  // 0024A6AE call 0x00292FE0
    c.edx = 0x927170u;  // 0024A6B3 mov edx, 0x927170
    c.ecx = 0u;  // 0024A6B8 xor ecx, ecx
    c.ebx = c.ebx;  // 0024A6BA lea ebx, [ebx]
loc_0024A6C0:
    if (c.eax == R32(c.edx)) goto loc_0024AB07;  // 0024A6C2 jz 0x0024AB07
    c.ecx = c.ecx + 1u;  // 0024A6C8 inc ecx
    c.edx = c.edx + 0x8u;  // 0024A6C9 add edx, 0x08
    if (int32_t(c.ecx) < int32_t(0x34u)) goto loc_0024A6C0;  // 0024A6CF jl 0x0024A6C0
    c.edx = 0u;  // 0024A6D1 xor edx, edx
loc_0024A6D3:
    W32(0x987AC4u, c.edx);  // 0024A6D3 mov [0x00987AC4], edx
    c.edx = 0x83A620u;  // 0024A6D9 mov edx, 0x83A620
    CallAt(c, 0x00292FE0, 0x0024A6E3);  // 0024A6DE call 0x00292FE0
    c.edx = 0x927170u;  // 0024A6E3 mov edx, 0x927170
    c.ecx = 0u;  // 0024A6E8 xor ecx, ecx
    c.ebx = c.ebx;  // 0024A6EA lea ebx, [ebx]
loc_0024A6F0:
    if (c.eax == R32(c.edx)) goto loc_0024AB0F;  // 0024A6F2 jz 0x0024AB0F
    c.ecx = c.ecx + 1u;  // 0024A6F8 inc ecx
    c.edx = c.edx + 0x8u;  // 0024A6F9 add edx, 0x08
    if (int32_t(c.ecx) < int32_t(0x34u)) goto loc_0024A6F0;  // 0024A6FF jl 0x0024A6F0
    c.edx = 0u;  // 0024A701 xor edx, edx
loc_0024A703:
    W32(0x987AD4u, c.edx);  // 0024A703 mov [0x00987AD4], edx
    c.edx = 0x83A608u;  // 0024A709 mov edx, 0x83A608
    CallAt(c, 0x00292FE0, 0x0024A713);  // 0024A70E call 0x00292FE0
    c.edx = 0x927170u;  // 0024A713 mov edx, 0x927170
    c.ecx = 0u;  // 0024A718 xor ecx, ecx
    c.ebx = c.ebx;  // 0024A71A lea ebx, [ebx]
loc_0024A720:
    if (c.eax == R32(c.edx)) goto loc_0024AB17;  // 0024A722 jz 0x0024AB17
    c.ecx = c.ecx + 1u;  // 0024A728 inc ecx
    c.edx = c.edx + 0x8u;  // 0024A729 add edx, 0x08
    if (int32_t(c.ecx) < int32_t(0x34u)) goto loc_0024A720;  // 0024A72F jl 0x0024A720
    c.edx = 0u;  // 0024A731 xor edx, edx
loc_0024A733:
    W32(0x987AE4u, c.edx);  // 0024A733 mov [0x00987AE4], edx
    c.edx = 0x83A5F0u;  // 0024A739 mov edx, 0x83A5F0
    CallAt(c, 0x00292FE0, 0x0024A743);  // 0024A73E call 0x00292FE0
    c.edx = 0x927170u;  // 0024A743 mov edx, 0x927170
    c.ecx = 0u;  // 0024A748 xor ecx, ecx
    c.ebx = c.ebx;  // 0024A74A lea ebx, [ebx]
loc_0024A750:
    if (c.eax == R32(c.edx)) goto loc_0024AB1F;  // 0024A752 jz 0x0024AB1F
    c.ecx = c.ecx + 1u;  // 0024A758 inc ecx
    c.edx = c.edx + 0x8u;  // 0024A759 add edx, 0x08
    if (int32_t(c.ecx) < int32_t(0x34u)) goto loc_0024A750;  // 0024A75F jl 0x0024A750
    c.edx = 0u;  // 0024A761 xor edx, edx
loc_0024A763:
    W32(0x987AF4u, c.edx);  // 0024A763 mov [0x00987AF4], edx
    c.edx = 0x83A5D8u;  // 0024A769 mov edx, 0x83A5D8
    CallAt(c, 0x00292FE0, 0x0024A773);  // 0024A76E call 0x00292FE0
    c.edx = 0x927170u;  // 0024A773 mov edx, 0x927170
    c.ecx = 0u;  // 0024A778 xor ecx, ecx
    c.ebx = c.ebx;  // 0024A77A lea ebx, [ebx]
loc_0024A780:
    if (c.eax == R32(c.edx)) goto loc_0024AB27;  // 0024A782 jz 0x0024AB27
    c.ecx = c.ecx + 1u;  // 0024A788 inc ecx
    c.edx = c.edx + 0x8u;  // 0024A789 add edx, 0x08
    if (int32_t(c.ecx) < int32_t(0x34u)) goto loc_0024A780;  // 0024A78F jl 0x0024A780
    c.edx = 0u;  // 0024A791 xor edx, edx
loc_0024A793:
    W32(0x987B04u, c.edx);  // 0024A793 mov [0x00987B04], edx
    c.edx = 0x83A5C0u;  // 0024A799 mov edx, 0x83A5C0
    CallAt(c, 0x00292FE0, 0x0024A7A3);  // 0024A79E call 0x00292FE0
    c.edx = 0x927170u;  // 0024A7A3 mov edx, 0x927170
    c.ecx = 0u;  // 0024A7A8 xor ecx, ecx
    c.ebx = c.ebx;  // 0024A7AA lea ebx, [ebx]
loc_0024A7B0:
    if (c.eax == R32(c.edx)) goto loc_0024AB2F;  // 0024A7B2 jz 0x0024AB2F
    c.ecx = c.ecx + 1u;  // 0024A7B8 inc ecx
    c.edx = c.edx + 0x8u;  // 0024A7B9 add edx, 0x08
    if (int32_t(c.ecx) < int32_t(0x34u)) goto loc_0024A7B0;  // 0024A7BF jl 0x0024A7B0
    c.edx = 0u;  // 0024A7C1 xor edx, edx
loc_0024A7C3:
    W32(0x987B14u, c.edx);  // 0024A7C3 mov [0x00987B14], edx
    c.edx = 0x83A5A8u;  // 0024A7C9 mov edx, 0x83A5A8
    CallAt(c, 0x00292FE0, 0x0024A7D3);  // 0024A7CE call 0x00292FE0
    c.edx = 0x927170u;  // 0024A7D3 mov edx, 0x927170
    c.ecx = 0u;  // 0024A7D8 xor ecx, ecx
    c.ebx = c.ebx;  // 0024A7DA lea ebx, [ebx]
loc_0024A7E0:
    if (c.eax == R32(c.edx)) goto loc_0024AB37;  // 0024A7E2 jz 0x0024AB37
    c.ecx = c.ecx + 1u;  // 0024A7E8 inc ecx
    c.edx = c.edx + 0x8u;  // 0024A7E9 add edx, 0x08
    if (int32_t(c.ecx) < int32_t(0x34u)) goto loc_0024A7E0;  // 0024A7EF jl 0x0024A7E0
    c.edx = 0u;  // 0024A7F1 xor edx, edx
loc_0024A7F3:
    W32(0x987B24u, c.edx);  // 0024A7F3 mov [0x00987B24], edx
    c.edx = 0x83A58Cu;  // 0024A7F9 mov edx, 0x83A58C
    CallAt(c, 0x00292FE0, 0x0024A803);  // 0024A7FE call 0x00292FE0
    c.edx = 0x927170u;  // 0024A803 mov edx, 0x927170
    c.ecx = 0u;  // 0024A808 xor ecx, ecx
    c.ebx = c.ebx;  // 0024A80A lea ebx, [ebx]
loc_0024A810:
    if (c.eax == R32(c.edx)) goto loc_0024AB3F;  // 0024A812 jz 0x0024AB3F
    c.ecx = c.ecx + 1u;  // 0024A818 inc ecx
    c.edx = c.edx + 0x8u;  // 0024A819 add edx, 0x08
    if (int32_t(c.ecx) < int32_t(0x34u)) goto loc_0024A810;  // 0024A81F jl 0x0024A810
    c.edx = 0u;  // 0024A821 xor edx, edx
loc_0024A823:
    W32(0x987B34u, c.edx);  // 0024A823 mov [0x00987B34], edx
    c.edx = 0x83A570u;  // 0024A829 mov edx, 0x83A570
    CallAt(c, 0x00292FE0, 0x0024A833);  // 0024A82E call 0x00292FE0
    c.edx = 0x927170u;  // 0024A833 mov edx, 0x927170
    c.ecx = 0u;  // 0024A838 xor ecx, ecx
    c.ebx = c.ebx;  // 0024A83A lea ebx, [ebx]
loc_0024A840:
    if (c.eax == R32(c.edx)) goto loc_0024AB47;  // 0024A842 jz 0x0024AB47
    c.ecx = c.ecx + 1u;  // 0024A848 inc ecx
    c.edx = c.edx + 0x8u;  // 0024A849 add edx, 0x08
    if (int32_t(c.ecx) < int32_t(0x34u)) goto loc_0024A840;  // 0024A84F jl 0x0024A840
    c.edx = 0u;  // 0024A851 xor edx, edx
loc_0024A853:
    W32(0x987B44u, c.edx);  // 0024A853 mov [0x00987B44], edx
    c.edx = 0x83A560u;  // 0024A859 mov edx, 0x83A560
    CallAt(c, 0x00292FE0, 0x0024A863);  // 0024A85E call 0x00292FE0
    c.edx = 0x927170u;  // 0024A863 mov edx, 0x927170
    c.ecx = 0u;  // 0024A868 xor ecx, ecx
    c.ebx = c.ebx;  // 0024A86A lea ebx, [ebx]
loc_0024A870:
    if (c.eax == R32(c.edx)) goto loc_0024AB4F;  // 0024A872 jz 0x0024AB4F
    c.ecx = c.ecx + 1u;  // 0024A878 inc ecx
    c.edx = c.edx + 0x8u;  // 0024A879 add edx, 0x08
    if (int32_t(c.ecx) < int32_t(0x34u)) goto loc_0024A870;  // 0024A87F jl 0x0024A870
    c.edx = 0u;  // 0024A881 xor edx, edx
loc_0024A883:
    W32(0x987B54u, c.edx);  // 0024A883 mov [0x00987B54], edx
    c.edx = 0x83A540u;  // 0024A889 mov edx, 0x83A540
    CallAt(c, 0x00292FE0, 0x0024A893);  // 0024A88E call 0x00292FE0
    c.edx = 0x927170u;  // 0024A893 mov edx, 0x927170
    c.ecx = 0u;  // 0024A898 xor ecx, ecx
    c.ebx = c.ebx;  // 0024A89A lea ebx, [ebx]
loc_0024A8A0:
    if (c.eax == R32(c.edx)) goto loc_0024AB57;  // 0024A8A2 jz 0x0024AB57
    c.ecx = c.ecx + 1u;  // 0024A8A8 inc ecx
    c.edx = c.edx + 0x8u;  // 0024A8A9 add edx, 0x08
    if (int32_t(c.ecx) < int32_t(0x34u)) goto loc_0024A8A0;  // 0024A8AF jl 0x0024A8A0
    c.edx = 0u;  // 0024A8B1 xor edx, edx
loc_0024A8B3:
    W32(0x987B64u, c.edx);  // 0024A8B3 mov [0x00987B64], edx
    c.edx = 0x83A530u;  // 0024A8B9 mov edx, 0x83A530
    CallAt(c, 0x00292FE0, 0x0024A8C3);  // 0024A8BE call 0x00292FE0
    c.edx = 0x927170u;  // 0024A8C3 mov edx, 0x927170
    c.ecx = 0u;  // 0024A8C8 xor ecx, ecx
    c.ebx = c.ebx;  // 0024A8CA lea ebx, [ebx]
loc_0024A8D0:
    if (c.eax == R32(c.edx)) goto loc_0024AB5F;  // 0024A8D2 jz 0x0024AB5F
    c.ecx = c.ecx + 1u;  // 0024A8D8 inc ecx
    c.edx = c.edx + 0x8u;  // 0024A8D9 add edx, 0x08
    if (int32_t(c.ecx) < int32_t(0x34u)) goto loc_0024A8D0;  // 0024A8DF jl 0x0024A8D0
    c.edx = 0u;  // 0024A8E1 xor edx, edx
loc_0024A8E3:
    W32(0x987B84u, c.edx);  // 0024A8E3 mov [0x00987B84], edx
    c.edx = 0x83A51Cu;  // 0024A8E9 mov edx, 0x83A51C
    CallAt(c, 0x00292FE0, 0x0024A8F3);  // 0024A8EE call 0x00292FE0
    c.edx = 0x927170u;  // 0024A8F3 mov edx, 0x927170
    c.ecx = 0u;  // 0024A8F8 xor ecx, ecx
    c.ebx = c.ebx;  // 0024A8FA lea ebx, [ebx]
loc_0024A900:
    if (c.eax == R32(c.edx)) goto loc_0024AB67;  // 0024A902 jz 0x0024AB67
    c.ecx = c.ecx + 1u;  // 0024A908 inc ecx
    c.edx = c.edx + 0x8u;  // 0024A909 add edx, 0x08
    if (int32_t(c.ecx) < int32_t(0x34u)) goto loc_0024A900;  // 0024A90F jl 0x0024A900
    c.edx = 0u;  // 0024A911 xor edx, edx
loc_0024A913:
    W32(0x987B94u, c.edx);  // 0024A913 mov [0x00987B94], edx
    c.edx = 0x83A50Cu;  // 0024A919 mov edx, 0x83A50C
    CallAt(c, 0x00292FE0, 0x0024A923);  // 0024A91E call 0x00292FE0
    c.edx = 0x927170u;  // 0024A923 mov edx, 0x927170
    c.ecx = 0u;  // 0024A928 xor ecx, ecx
    c.ebx = c.ebx;  // 0024A92A lea ebx, [ebx]
loc_0024A930:
    if (c.eax == R32(c.edx)) goto loc_0024AB6F;  // 0024A932 jz 0x0024AB6F
    c.ecx = c.ecx + 1u;  // 0024A938 inc ecx
    c.edx = c.edx + 0x8u;  // 0024A939 add edx, 0x08
    if (int32_t(c.ecx) < int32_t(0x34u)) goto loc_0024A930;  // 0024A93F jl 0x0024A930
    c.edx = 0u;  // 0024A941 xor edx, edx
loc_0024A943:
    W32(0x987BC4u, c.edx);  // 0024A943 mov [0x00987BC4], edx
    c.edx = 0x83A4FCu;  // 0024A949 mov edx, 0x83A4FC
    CallAt(c, 0x00292FE0, 0x0024A953);  // 0024A94E call 0x00292FE0
    c.edx = 0x927170u;  // 0024A953 mov edx, 0x927170
    c.ecx = 0u;  // 0024A958 xor ecx, ecx
    c.ebx = c.ebx;  // 0024A95A lea ebx, [ebx]
loc_0024A960:
    if (c.eax == R32(c.edx)) goto loc_0024AB77;  // 0024A962 jz 0x0024AB77
    c.ecx = c.ecx + 1u;  // 0024A968 inc ecx
    c.edx = c.edx + 0x8u;  // 0024A969 add edx, 0x08
    if (int32_t(c.ecx) < int32_t(0x34u)) goto loc_0024A960;  // 0024A96F jl 0x0024A960
    c.edx = 0u;  // 0024A971 xor edx, edx
loc_0024A973:
    W32(0x987BA4u, c.edx);  // 0024A973 mov [0x00987BA4], edx
    c.edx = 0x83A4E8u;  // 0024A979 mov edx, 0x83A4E8
    CallAt(c, 0x00292FE0, 0x0024A983);  // 0024A97E call 0x00292FE0
    c.edx = 0x927170u;  // 0024A983 mov edx, 0x927170
    c.ecx = 0u;  // 0024A988 xor ecx, ecx
    c.ebx = c.ebx;  // 0024A98A lea ebx, [ebx]
loc_0024A990:
    if (c.eax == R32(c.edx)) goto loc_0024AB7F;  // 0024A992 jz 0x0024AB7F
    c.ecx = c.ecx + 1u;  // 0024A998 inc ecx
    c.edx = c.edx + 0x8u;  // 0024A999 add edx, 0x08
    if (int32_t(c.ecx) < int32_t(0x34u)) goto loc_0024A990;  // 0024A99F jl 0x0024A990
    c.edx = 0u;  // 0024A9A1 xor edx, edx
loc_0024A9A3:
    W32(0x987BB4u, c.edx);  // 0024A9A3 mov [0x00987BB4], edx
    c.edx = 0x83A4D0u;  // 0024A9A9 mov edx, 0x83A4D0
    CallAt(c, 0x00292FE0, 0x0024A9B3);  // 0024A9AE call 0x00292FE0
    c.edx = 0x927170u;  // 0024A9B3 mov edx, 0x927170
    c.ecx = 0u;  // 0024A9B8 xor ecx, ecx
    c.ebx = c.ebx;  // 0024A9BA lea ebx, [ebx]
loc_0024A9C0:
    if (c.eax == R32(c.edx)) goto loc_0024AB87;  // 0024A9C2 jz 0x0024AB87
    c.ecx = c.ecx + 1u;  // 0024A9C8 inc ecx
    c.edx = c.edx + 0x8u;  // 0024A9C9 add edx, 0x08
    if (int32_t(c.ecx) < int32_t(0x34u)) goto loc_0024A9C0;  // 0024A9CF jl 0x0024A9C0
    c.edx = 0u;  // 0024A9D1 xor edx, edx
loc_0024A9D3:
    W32(0x987BD4u, c.edx);  // 0024A9D3 mov [0x00987BD4], edx
    c.edx = 0x83A4B4u;  // 0024A9D9 mov edx, 0x83A4B4
    CallAt(c, 0x00292FE0, 0x0024A9E3);  // 0024A9DE call 0x00292FE0
    c.edx = 0x927170u;  // 0024A9E3 mov edx, 0x927170
    c.ecx = 0u;  // 0024A9E8 xor ecx, ecx
    c.ebx = c.ebx;  // 0024A9EA lea ebx, [ebx]
loc_0024A9F0:
    if (c.eax == R32(c.edx)) goto loc_0024AB8F;  // 0024A9F2 jz 0x0024AB8F
    c.ecx = c.ecx + 1u;  // 0024A9F8 inc ecx
    c.edx = c.edx + 0x8u;  // 0024A9F9 add edx, 0x08
    if (int32_t(c.ecx) < int32_t(0x34u)) goto loc_0024A9F0;  // 0024A9FF jl 0x0024A9F0
    c.edx = 0u;  // 0024AA01 xor edx, edx
loc_0024AA03:
    W32(0x987BE4u, c.edx);  // 0024AA03 mov [0x00987BE4], edx
    c.edx = 0x83A4A4u;  // 0024AA09 mov edx, 0x83A4A4
    CallAt(c, 0x00292FE0, 0x0024AA13);  // 0024AA0E call 0x00292FE0
    c.edx = 0x927170u;  // 0024AA13 mov edx, 0x927170
    c.ecx = 0u;  // 0024AA18 xor ecx, ecx
    c.ebx = c.ebx;  // 0024AA1A lea ebx, [ebx]
loc_0024AA20:
    if (c.eax == R32(c.edx)) goto loc_0024AB97;  // 0024AA22 jz 0x0024AB97
    c.ecx = c.ecx + 1u;  // 0024AA28 inc ecx
    c.edx = c.edx + 0x8u;  // 0024AA29 add edx, 0x08
    if (int32_t(c.ecx) < int32_t(0x34u)) goto loc_0024AA20;  // 0024AA2F jl 0x0024AA20
    c.eax = 0u;  // 0024AA31 xor eax, eax
    W32(0x987BF4u, c.eax);  // 0024AA33 mov [0x00987BF4], eax
    c.esp = c.esp + 0x80u;  // 0024AA38 add esp, 0x80
    return Ret(c);  // 0024AA3E ret
loc_0024AA3F:
    c.ecx = R32(c.ecx + 0x4u);  // 0024AA3F mov ecx, [ecx+0x04]
    goto loc_0024A0B1;  // 0024AA42 jmp 0x0024A0B1
loc_0024AA47:
    c.edx = R32(c.edx + 0x4u);  // 0024AA47 mov edx, [edx+0x04]
    goto loc_0024A0F2;  // 0024AA4A jmp 0x0024A0F2
loc_0024AA4F:
    c.edx = R32(c.edx + 0x4u);  // 0024AA4F mov edx, [edx+0x04]
    goto loc_0024A13A;  // 0024AA52 jmp 0x0024A13A
loc_0024AA57:
    c.edx = R32(c.edx + 0x4u);  // 0024AA57 mov edx, [edx+0x04]
    goto loc_0024A17B;  // 0024AA5A jmp 0x0024A17B
loc_0024AA5F:
    c.edx = R32(c.edx + 0x4u);  // 0024AA5F mov edx, [edx+0x04]
    goto loc_0024A1BC;  // 0024AA62 jmp 0x0024A1BC
loc_0024AA67:
    c.edx = R32(c.edx + 0x4u);  // 0024AA67 mov edx, [edx+0x04]
    goto loc_0024A1FD;  // 0024AA6A jmp 0x0024A1FD
loc_0024AA6F:
    c.edx = R32(c.edx + 0x4u);  // 0024AA6F mov edx, [edx+0x04]
    goto loc_0024A23E;  // 0024AA72 jmp 0x0024A23E
loc_0024AA77:
    c.edx = R32(c.edx + 0x4u);  // 0024AA77 mov edx, [edx+0x04]
    goto loc_0024A27F;  // 0024AA7A jmp 0x0024A27F
loc_0024AA7F:
    c.edx = R32(c.edx + 0x4u);  // 0024AA7F mov edx, [edx+0x04]
    goto loc_0024A2C0;  // 0024AA82 jmp 0x0024A2C0
loc_0024AA87:
    c.edx = R32(c.edx + 0x4u);  // 0024AA87 mov edx, [edx+0x04]
    goto loc_0024A301;  // 0024AA8A jmp 0x0024A301
loc_0024AA8F:
    c.edx = R32(c.edx + 0x4u);  // 0024AA8F mov edx, [edx+0x04]
    goto loc_0024A342;  // 0024AA92 jmp 0x0024A342
loc_0024AA97:
    c.edx = R32(c.edx + 0x4u);  // 0024AA97 mov edx, [edx+0x04]
    goto loc_0024A38A;  // 0024AA9A jmp 0x0024A38A
loc_0024AA9F:
    c.edx = R32(c.edx + 0x4u);  // 0024AA9F mov edx, [edx+0x04]
    goto loc_0024A3CB;  // 0024AAA2 jmp 0x0024A3CB
loc_0024AAA7:
    c.edx = R32(c.edx + 0x4u);  // 0024AAA7 mov edx, [edx+0x04]
    goto loc_0024A40C;  // 0024AAAA jmp 0x0024A40C
loc_0024AAAF:
    c.edx = R32(c.edx + 0x4u);  // 0024AAAF mov edx, [edx+0x04]
    goto loc_0024A44D;  // 0024AAB2 jmp 0x0024A44D
loc_0024AAB7:
    c.edx = R32(c.edx + 0x4u);  // 0024AAB7 mov edx, [edx+0x04]
    goto loc_0024A48E;  // 0024AABA jmp 0x0024A48E
loc_0024AABF:
    c.edx = R32(c.edx + 0x4u);  // 0024AABF mov edx, [edx+0x04]
    goto loc_0024A4CF;  // 0024AAC2 jmp 0x0024A4CF
loc_0024AAC7:
    c.edx = R32(c.edx + 0x4u);  // 0024AAC7 mov edx, [edx+0x04]
    goto loc_0024A510;  // 0024AACA jmp 0x0024A510
loc_0024AACF:
    c.edx = R32(c.edx + 0x4u);  // 0024AACF mov edx, [edx+0x04]
    goto loc_0024A551;  // 0024AAD2 jmp 0x0024A551
loc_0024AAD7:
    c.edx = R32(c.edx + 0x4u);  // 0024AAD7 mov edx, [edx+0x04]
    goto loc_0024A592;  // 0024AADA jmp 0x0024A592
loc_0024AADF:
    c.edx = R32(c.edx + 0x4u);  // 0024AADF mov edx, [edx+0x04]
    goto loc_0024A5DA;  // 0024AAE2 jmp 0x0024A5DA
loc_0024AAE7:
    c.edx = R32(c.edx + 0x4u);  // 0024AAE7 mov edx, [edx+0x04]
    goto loc_0024A61B;  // 0024AAEA jmp 0x0024A61B
loc_0024AAEF:
    c.edx = R32(c.edx + 0x4u);  // 0024AAEF mov edx, [edx+0x04]
    goto loc_0024A645;  // 0024AAF2 jmp 0x0024A645
loc_0024AAF7:
    c.edx = R32(c.edx + 0x4u);  // 0024AAF7 mov edx, [edx+0x04]
    goto loc_0024A673;  // 0024AAFA jmp 0x0024A673
loc_0024AAFF:
    c.edx = R32(c.edx + 0x4u);  // 0024AAFF mov edx, [edx+0x04]
    goto loc_0024A6A3;  // 0024AB02 jmp 0x0024A6A3
loc_0024AB07:
    c.edx = R32(c.edx + 0x4u);  // 0024AB07 mov edx, [edx+0x04]
    goto loc_0024A6D3;  // 0024AB0A jmp 0x0024A6D3
loc_0024AB0F:
    c.edx = R32(c.edx + 0x4u);  // 0024AB0F mov edx, [edx+0x04]
    goto loc_0024A703;  // 0024AB12 jmp 0x0024A703
loc_0024AB17:
    c.edx = R32(c.edx + 0x4u);  // 0024AB17 mov edx, [edx+0x04]
    goto loc_0024A733;  // 0024AB1A jmp 0x0024A733
loc_0024AB1F:
    c.edx = R32(c.edx + 0x4u);  // 0024AB1F mov edx, [edx+0x04]
    goto loc_0024A763;  // 0024AB22 jmp 0x0024A763
loc_0024AB27:
    c.edx = R32(c.edx + 0x4u);  // 0024AB27 mov edx, [edx+0x04]
    goto loc_0024A793;  // 0024AB2A jmp 0x0024A793
loc_0024AB2F:
    c.edx = R32(c.edx + 0x4u);  // 0024AB2F mov edx, [edx+0x04]
    goto loc_0024A7C3;  // 0024AB32 jmp 0x0024A7C3
loc_0024AB37:
    c.edx = R32(c.edx + 0x4u);  // 0024AB37 mov edx, [edx+0x04]
    goto loc_0024A7F3;  // 0024AB3A jmp 0x0024A7F3
loc_0024AB3F:
    c.edx = R32(c.edx + 0x4u);  // 0024AB3F mov edx, [edx+0x04]
    goto loc_0024A823;  // 0024AB42 jmp 0x0024A823
loc_0024AB47:
    c.edx = R32(c.edx + 0x4u);  // 0024AB47 mov edx, [edx+0x04]
    goto loc_0024A853;  // 0024AB4A jmp 0x0024A853
loc_0024AB4F:
    c.edx = R32(c.edx + 0x4u);  // 0024AB4F mov edx, [edx+0x04]
    goto loc_0024A883;  // 0024AB52 jmp 0x0024A883
loc_0024AB57:
    c.edx = R32(c.edx + 0x4u);  // 0024AB57 mov edx, [edx+0x04]
    goto loc_0024A8B3;  // 0024AB5A jmp 0x0024A8B3
loc_0024AB5F:
    c.edx = R32(c.edx + 0x4u);  // 0024AB5F mov edx, [edx+0x04]
    goto loc_0024A8E3;  // 0024AB62 jmp 0x0024A8E3
loc_0024AB67:
    c.edx = R32(c.edx + 0x4u);  // 0024AB67 mov edx, [edx+0x04]
    goto loc_0024A913;  // 0024AB6A jmp 0x0024A913
loc_0024AB6F:
    c.edx = R32(c.edx + 0x4u);  // 0024AB6F mov edx, [edx+0x04]
    goto loc_0024A943;  // 0024AB72 jmp 0x0024A943
loc_0024AB77:
    c.edx = R32(c.edx + 0x4u);  // 0024AB77 mov edx, [edx+0x04]
    goto loc_0024A973;  // 0024AB7A jmp 0x0024A973
loc_0024AB7F:
    c.edx = R32(c.edx + 0x4u);  // 0024AB7F mov edx, [edx+0x04]
    goto loc_0024A9A3;  // 0024AB82 jmp 0x0024A9A3
loc_0024AB87:
    c.edx = R32(c.edx + 0x4u);  // 0024AB87 mov edx, [edx+0x04]
    goto loc_0024A9D3;  // 0024AB8A jmp 0x0024A9D3
loc_0024AB8F:
    c.edx = R32(c.edx + 0x4u);  // 0024AB8F mov edx, [edx+0x04]
    goto loc_0024AA03;  // 0024AB92 jmp 0x0024AA03
loc_0024AB97:
    c.edx = R32(c.edx + 0x4u);  // 0024AB97 mov edx, [edx+0x04]
    W32(0x987BF4u, c.edx);  // 0024AB9A mov [0x00987BF4], edx
    c.esp = c.esp + 0x80u;  // 0024ABA0 add esp, 0x80
    return Ret(c);  // 0024ABA6 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0024A070) { decomp::Bro_ResolveAnimScripts(ctx); }
