// agent 2, round 23: mission script waits, noclip anims and planes shot down, drafted by tools/decomp/draft.py and
// reviewed against the game's listing, register for register (src/decomp/regs.h); checked with made-up cases
// (tools/decomp/tests/a2_r23.h) and autotest.py.
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp {
namespace {

using namespace decomp::regs;

// BroScr_WaitForever (001315A0): (): forever: 0x11e540 run with 0 (a script wait)
void BroScr_WaitForever(X86Context& c) {
loc_001315A0:
    Push(c, 0x0u);  // 001315A0 push 0x00
    CallAt(c, 0x0011E540, 0x001315A7);  // 001315A2 call 0x0011E540
    c.esp = c.esp + 0x4u;  // 001315A7 add esp, 0x04
    goto loc_001315A0;  // 001315AA jmp 0x001315A0
}

// BroScr_NoclipAnim1AF0A0 (001AF0A0): (ent): field 0x8cb5047a set to 0xc1165808 and the anim pose applied (0x1a2260);
// fields 0xccee5c1 and 0x764918ae saved in 0xca29c7f and 0x7bc62f6e; 0x922188 run with 0x7b4e7f7; "nogravity" and
// "noclip" given in turn (0x922738), the anim [0x8ce814] played (0x9225e4: 0xaa613677, [0x8cd7dc], 1, 0.1, 1, 1) and
// waited for (0x1ada20, with 0x922e90), "gravity" given; the saved fields put back; the anim of field 0x682ea6e9
// played (0x9225c8) and thread 0x183f50 started (0x4b08e0, 0x19791439)
void BroScr_NoclipAnim1AF0A0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 001AF0A0 push 0xFFFFFFFF
    Push(c, 0x370AB6u);  // 001AF0A2 push 0x370AB6
    c.eax = R32(c.fs_base);  // 001AF0A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001AF0AD push eax
    W32(c.fs_base, c.esp);  // 001AF0AE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 001AF0B5 push ecx
    Push(c, c.ebx);  // 001AF0B6 push ebx
    Push(c, c.esi);  // 001AF0B7 push esi
    c.esi = R32(c.esp + 0x1Cu);  // 001AF0B8 mov esi, [esp+0x1C]
    Push(c, c.edi);  // 001AF0BC push edi
    Push(c, c.esi);  // 001AF0BD push esi
    CallAt(c, 0x0011DB20, 0x001AF0C3);  // 001AF0BE call 0x0011DB20
    c.edi = c.eax;  // 001AF0C3 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001AF0C5 add esp, 0x04
    if (c.edi == 0) {  // 001AF0CA jnz 0x001AF0D1
        c.edi = 0x922E94u;  // 001AF0CC mov edi, 0x922E94
    }
    Push(c, 0x8CB5047Au);  // 001AF0D1 push 0x8CB5047A
    c.ecx = c.edi;  // 001AF0D6 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001AF0DD);  // 001AF0D8 call 0x0011DB70
    if (c.eax == 0) {  // 001AF0DF jnz 0x001AF0F3
        c.eax = R32(0x922EB4u);  // 001AF0E1 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001AF0E6 push eax
        Push(c, 0x8CB5047Au);  // 001AF0E7 push 0x8CB5047A
        c.ecx = c.edi;  // 001AF0EC mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001AF0F3);  // 001AF0EE call 0x0011EA10
    }
    Push(c, c.ecx);  // 001AF0F3 push ecx
    W32(c.eax, 0xC1165808u);  // 001AF0F4 mov dword ptr [eax], 0xC1165808
    c.eax = c.esp;  // 001AF0FA mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 001AF0FC mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 001AF100 mov [eax], esi
    CallAt(c, 0x001A2260, 0x001AF107);  // 001AF102 call 0x001A2260
    Push(c, c.esi);  // 001AF107 push esi
    CallAt(c, 0x0011DB20, 0x001AF10D);  // 001AF108 call 0x0011DB20
    c.edi = c.eax;  // 001AF10D mov edi, eax
    c.esp = c.esp + 0x8u;  // 001AF10F add esp, 0x08
    if (c.edi == 0) {  // 001AF114 jnz 0x001AF11B
        c.edi = 0x922E94u;  // 001AF116 mov edi, 0x922E94
    }
    Push(c, 0xCCEE5C1u);  // 001AF11B push 0xCCEE5C1
    c.ecx = c.edi;  // 001AF120 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001AF127);  // 001AF122 call 0x0011DB70
    c.ebx = c.eax;  // 001AF127 mov ebx, eax
    if (c.ebx == 0) {  // 001AF12B jnz 0x001AF141
        c.eax = R32(0x922EB4u);  // 001AF12D mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001AF132 push eax
        Push(c, 0xCCEE5C1u);  // 001AF133 push 0xCCEE5C1
        c.ecx = c.edi;  // 001AF138 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001AF13F);  // 001AF13A call 0x0011EA10
        c.ebx = c.eax;  // 001AF13F mov ebx, eax
    }
    Push(c, c.esi);  // 001AF141 push esi
    CallAt(c, 0x0011DB20, 0x001AF147);  // 001AF142 call 0x0011DB20
    c.edi = c.eax;  // 001AF147 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001AF149 add esp, 0x04
    if (c.edi == 0) {  // 001AF14E jnz 0x001AF155
        c.edi = 0x922E94u;  // 001AF150 mov edi, 0x922E94
    }
    Push(c, 0xCA29C7Fu);  // 001AF155 push 0xCA29C7F
    c.ecx = c.edi;  // 001AF15A mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001AF161);  // 001AF15C call 0x0011DB70
    if (c.eax == 0) {  // 001AF163 jnz 0x001AF177
        c.eax = R32(0x922EB4u);  // 001AF165 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001AF16A push eax
        Push(c, 0xCA29C7Fu);  // 001AF16B push 0xCA29C7F
        c.ecx = c.edi;  // 001AF170 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001AF177);  // 001AF172 call 0x0011EA10
    }
    c.ecx = R32(c.ebx);  // 001AF177 mov ecx, [ebx]
    Push(c, c.esi);  // 001AF179 push esi
    W32(c.eax, c.ecx);  // 001AF17A mov [eax], ecx
    CallAt(c, 0x0011DB20, 0x001AF181);  // 001AF17C call 0x0011DB20
    c.edi = c.eax;  // 001AF181 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001AF183 add esp, 0x04
    if (c.edi == 0) {  // 001AF188 jnz 0x001AF18F
        c.edi = 0x922E94u;  // 001AF18A mov edi, 0x922E94
    }
    Push(c, 0x764918AEu);  // 001AF18F push 0x764918AE
    c.ecx = c.edi;  // 001AF194 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001AF19B);  // 001AF196 call 0x0011DB70
    c.ebx = c.eax;  // 001AF19B mov ebx, eax
    if (c.ebx == 0) {  // 001AF19F jnz 0x001AF1B5
        c.eax = R32(0x922EB4u);  // 001AF1A1 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001AF1A6 push eax
        Push(c, 0x764918AEu);  // 001AF1A7 push 0x764918AE
        c.ecx = c.edi;  // 001AF1AC mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001AF1B3);  // 001AF1AE call 0x0011EA10
        c.ebx = c.eax;  // 001AF1B3 mov ebx, eax
    }
    Push(c, c.esi);  // 001AF1B5 push esi
    CallAt(c, 0x0011DB20, 0x001AF1BB);  // 001AF1B6 call 0x0011DB20
    c.edi = c.eax;  // 001AF1BB mov edi, eax
    c.esp = c.esp + 0x4u;  // 001AF1BD add esp, 0x04
    if (c.edi == 0) {  // 001AF1C2 jnz 0x001AF1C9
        c.edi = 0x922E94u;  // 001AF1C4 mov edi, 0x922E94
    }
    Push(c, 0x7BC62F6Eu);  // 001AF1C9 push 0x7BC62F6E
    c.ecx = c.edi;  // 001AF1CE mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001AF1D5);  // 001AF1D0 call 0x0011DB70
    if (c.eax == 0) {  // 001AF1D7 jnz 0x001AF1EB
        c.eax = R32(0x922EB4u);  // 001AF1D9 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001AF1DE push eax
        Push(c, 0x7BC62F6Eu);  // 001AF1DF push 0x7BC62F6E
        c.ecx = c.edi;  // 001AF1E4 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001AF1EB);  // 001AF1E6 call 0x0011EA10
    }
    c.edx = R32(c.ebx);  // 001AF1EB mov edx, [ebx]
    Push(c, 0x7B4E7F7u);  // 001AF1ED push 0x7B4E7F7
    Push(c, c.esi);  // 001AF1F2 push esi
    W32(c.eax, c.edx);  // 001AF1F3 mov [eax], edx
    CallAt(c, R32(0x922188u), 0x001AF1FB);  // 001AF1F5 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 001AF1FB add esp, 0x08
    Push(c, 0x83AC50u);  // 001AF1FE push 0x83AC50
    c.ecx = c.esp + 0x24u;  // 001AF203 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x001AF20C);  // 001AF207 call 0x0011EB50
    c.eax = c.esp + 0x20u;  // 001AF20C lea eax, [esp+0x20]
    Push(c, c.eax);  // 001AF210 push eax
    Push(c, c.esi);  // 001AF211 push esi
    W32(c.esp + 0x20u, 0x0u);  // 001AF212 mov dword ptr [esp+0x20], 0x00
    CallAt(c, R32(0x922738u), 0x001AF220);  // 001AF21A call [0x00922738]
    c.edi = c.edi | 0xFFFFFFFFu;  // 001AF220 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 001AF223 add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 001AF226 lea ecx, [esp+0x20]
    W32(c.esp + 0x18u, c.edi);  // 001AF22A mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x001AF233);  // 001AF22E call 0x0011D640
    Push(c, 0x83BB08u);  // 001AF233 push 0x83BB08
    c.ecx = c.esp + 0x24u;  // 001AF238 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x001AF241);  // 001AF23C call 0x0011EB50
    c.ecx = c.esp + 0x20u;  // 001AF241 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 001AF245 push ecx
    Push(c, c.esi);  // 001AF246 push esi
    W32(c.esp + 0x20u, 0x1u);  // 001AF247 mov dword ptr [esp+0x20], 0x01
    CallAt(c, R32(0x922738u), 0x001AF255);  // 001AF24F call [0x00922738]
    c.esp = c.esp + 0x8u;  // 001AF255 add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 001AF258 lea ecx, [esp+0x20]
    W32(c.esp + 0x18u, c.edi);  // 001AF25C mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x001AF265);  // 001AF260 call 0x0011D640
    c.edx = R32(0x8CD7DCu);  // 001AF265 mov edx, [0x008CD7DC]
    c.eax = R32(0x8CE814u);  // 001AF26B mov eax, [0x008CE814]
    Push(c, 0x1u);  // 001AF270 push 0x01
    Push(c, 0x3F800000u);  // 001AF272 push 0x3F800000
    Push(c, 0x3DCCCCCDu);  // 001AF277 push 0x3DCCCCCD
    Push(c, 0x3F800000u);  // 001AF27C push 0x3F800000
    Push(c, c.edx);  // 001AF281 push edx
    Push(c, c.eax);  // 001AF282 push eax
    Push(c, 0xAA613677u);  // 001AF283 push 0xAA613677
    Push(c, c.esi);  // 001AF288 push esi
    CallAt(c, R32(0x9225E4u), 0x001AF28F);  // 001AF289 call [0x009225E4]
    c.esp = c.esp + 0x1Cu;  // 001AF28F add esp, 0x1C
    c.ecx = c.esp;  // 001AF292 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 001AF294 mov [esp+0x24], esp
    Push(c, 0x922E90u);  // 001AF298 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x001AF2A2);  // 001AF29D call 0x0011D5E0
    Push(c, 0x0u);  // 001AF2A2 push 0x00
    c.eax = 0xAA613677u;  // 001AF2A4 mov eax, 0xAA613677
    Push(c, c.eax);  // 001AF2A9 push eax
    Push(c, c.ecx);  // 001AF2AA push ecx
    c.eax = c.esp;  // 001AF2AB mov eax, esp
    c.ecx = c.esp + 0x30u;  // 001AF2AD lea ecx, [esp+0x30]
    W32(c.esp + 0x1Cu, c.esp);  // 001AF2B1 mov [esp+0x1C], esp
    Push(c, c.ecx);  // 001AF2B5 push ecx
    W32(c.eax, c.esi);  // 001AF2B6 mov [eax], esi
    CallAt(c, 0x001ADA20, 0x001AF2BD);  // 001AF2B8 call 0x001ADA20
    c.esp = c.esp + 0x14u;  // 001AF2BD add esp, 0x14
    c.ecx = c.esp + 0x20u;  // 001AF2C0 lea ecx, [esp+0x20]
    CallAt(c, 0x0011D640, 0x001AF2C9);  // 001AF2C4 call 0x0011D640
    Push(c, 0x83AD10u);  // 001AF2C9 push 0x83AD10
    c.ecx = c.esp + 0x24u;  // 001AF2CE lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x001AF2D7);  // 001AF2D2 call 0x0011EB50
    c.edx = c.esp + 0x20u;  // 001AF2D7 lea edx, [esp+0x20]
    Push(c, c.edx);  // 001AF2DB push edx
    Push(c, c.esi);  // 001AF2DC push esi
    W32(c.esp + 0x20u, 0x2u);  // 001AF2DD mov dword ptr [esp+0x20], 0x02
    CallAt(c, R32(0x922738u), 0x001AF2EB);  // 001AF2E5 call [0x00922738]
    c.esp = c.esp + 0x8u;  // 001AF2EB add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 001AF2EE lea ecx, [esp+0x20]
    W32(c.esp + 0x18u, c.edi);  // 001AF2F2 mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x001AF2FB);  // 001AF2F6 call 0x0011D640
    Push(c, c.esi);  // 001AF2FB push esi
    CallAt(c, 0x0011DB20, 0x001AF301);  // 001AF2FC call 0x0011DB20
    c.edi = c.eax;  // 001AF301 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001AF303 add esp, 0x04
    if (c.edi == 0) {  // 001AF308 jnz 0x001AF30F
        c.edi = 0x922E94u;  // 001AF30A mov edi, 0x922E94
    }
    Push(c, 0xCA29C7Fu);  // 001AF30F push 0xCA29C7F
    c.ecx = c.edi;  // 001AF314 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001AF31B);  // 001AF316 call 0x0011DB70
    c.ebx = c.eax;  // 001AF31B mov ebx, eax
    if (c.ebx == 0) {  // 001AF31F jnz 0x001AF335
        c.eax = R32(0x922EB4u);  // 001AF321 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001AF326 push eax
        Push(c, 0xCA29C7Fu);  // 001AF327 push 0xCA29C7F
        c.ecx = c.edi;  // 001AF32C mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001AF333);  // 001AF32E call 0x0011EA10
        c.ebx = c.eax;  // 001AF333 mov ebx, eax
    }
    Push(c, c.esi);  // 001AF335 push esi
    CallAt(c, 0x0011DB20, 0x001AF33B);  // 001AF336 call 0x0011DB20
    c.edi = c.eax;  // 001AF33B mov edi, eax
    c.esp = c.esp + 0x4u;  // 001AF33D add esp, 0x04
    if (c.edi == 0) {  // 001AF342 jnz 0x001AF349
        c.edi = 0x922E94u;  // 001AF344 mov edi, 0x922E94
    }
    Push(c, 0xCCEE5C1u);  // 001AF349 push 0xCCEE5C1
    c.ecx = c.edi;  // 001AF34E mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001AF355);  // 001AF350 call 0x0011DB70
    if (c.eax == 0) {  // 001AF357 jnz 0x001AF36B
        c.eax = R32(0x922EB4u);  // 001AF359 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001AF35E push eax
        Push(c, 0xCCEE5C1u);  // 001AF35F push 0xCCEE5C1
        c.ecx = c.edi;  // 001AF364 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001AF36B);  // 001AF366 call 0x0011EA10
    }
    c.ecx = R32(c.ebx);  // 001AF36B mov ecx, [ebx]
    Push(c, c.esi);  // 001AF36D push esi
    W32(c.eax, c.ecx);  // 001AF36E mov [eax], ecx
    CallAt(c, 0x0011DB20, 0x001AF375);  // 001AF370 call 0x0011DB20
    c.edi = c.eax;  // 001AF375 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001AF377 add esp, 0x04
    if (c.edi == 0) {  // 001AF37C jnz 0x001AF383
        c.edi = 0x922E94u;  // 001AF37E mov edi, 0x922E94
    }
    Push(c, 0x7BC62F6Eu);  // 001AF383 push 0x7BC62F6E
    c.ecx = c.edi;  // 001AF388 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001AF38F);  // 001AF38A call 0x0011DB70
    c.ebx = c.eax;  // 001AF38F mov ebx, eax
    if (c.ebx == 0) {  // 001AF393 jnz 0x001AF3A9
        c.eax = R32(0x922EB4u);  // 001AF395 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001AF39A push eax
        Push(c, 0x7BC62F6Eu);  // 001AF39B push 0x7BC62F6E
        c.ecx = c.edi;  // 001AF3A0 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001AF3A7);  // 001AF3A2 call 0x0011EA10
        c.ebx = c.eax;  // 001AF3A7 mov ebx, eax
    }
    Push(c, c.esi);  // 001AF3A9 push esi
    CallAt(c, 0x0011DB20, 0x001AF3AF);  // 001AF3AA call 0x0011DB20
    c.edi = c.eax;  // 001AF3AF mov edi, eax
    c.esp = c.esp + 0x4u;  // 001AF3B1 add esp, 0x04
    if (c.edi == 0) {  // 001AF3B6 jnz 0x001AF3BD
        c.edi = 0x922E94u;  // 001AF3B8 mov edi, 0x922E94
    }
    Push(c, 0x764918AEu);  // 001AF3BD push 0x764918AE
    c.ecx = c.edi;  // 001AF3C2 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001AF3C9);  // 001AF3C4 call 0x0011DB70
    if (c.eax == 0) {  // 001AF3CB jnz 0x001AF3DF
        c.eax = R32(0x922EB4u);  // 001AF3CD mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001AF3D2 push eax
        Push(c, 0x764918AEu);  // 001AF3D3 push 0x764918AE
        c.ecx = c.edi;  // 001AF3D8 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001AF3DF);  // 001AF3DA call 0x0011EA10
    }
    c.edx = R32(c.ebx);  // 001AF3DF mov edx, [ebx]
    Push(c, c.esi);  // 001AF3E1 push esi
    W32(c.eax, c.edx);  // 001AF3E2 mov [eax], edx
    CallAt(c, 0x0011DB20, 0x001AF3E9);  // 001AF3E4 call 0x0011DB20
    c.edi = c.eax;  // 001AF3E9 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001AF3EB add esp, 0x04
    if (c.edi == 0) {  // 001AF3F0 jnz 0x001AF3F7
        c.edi = 0x922E94u;  // 001AF3F2 mov edi, 0x922E94
    }
    Push(c, 0x682EA6E9u);  // 001AF3F7 push 0x682EA6E9
    c.ecx = c.edi;  // 001AF3FC mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001AF403);  // 001AF3FE call 0x0011DB70
    if (c.eax == 0) {  // 001AF405 jnz 0x001AF414
        Push(c, c.eax);  // 001AF407 push eax
        Push(c, 0x682EA6E9u);  // 001AF408 push 0x682EA6E9
        c.ecx = c.edi;  // 001AF40D mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001AF414);  // 001AF40F call 0x0011EA10
    }
    c.ecx = R32(0x8CD7DCu);  // 001AF414 mov ecx, [0x008CD7DC]
    c.eax = R32(c.eax);  // 001AF41A mov eax, [eax]
    Push(c, 0x1u);  // 001AF41C push 0x01
    Push(c, 0x3F800000u);  // 001AF41E push 0x3F800000
    Push(c, 0x3DCCCCCDu);  // 001AF423 push 0x3DCCCCCD
    Push(c, 0x3F800000u);  // 001AF428 push 0x3F800000
    Push(c, c.ecx);  // 001AF42D push ecx
    Push(c, c.eax);  // 001AF42E push eax
    Push(c, c.esi);  // 001AF42F push esi
    CallAt(c, R32(0x9225C8u), 0x001AF436);  // 001AF430 call [0x009225C8]
    c.esp = c.esp + 0x1Cu;  // 001AF436 add esp, 0x1C
    c.edx = c.esp + 0x20u;  // 001AF439 lea edx, [esp+0x20]
    Push(c, c.edx);  // 001AF43D push edx
    Push(c, c.ecx);  // 001AF43E push ecx
    c.eax = c.esp;  // 001AF43F mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 001AF441 mov [esp+0x14], esp
    Push(c, 0x183F50u);  // 001AF445 push 0x183F50
    Push(c, 0x0u);  // 001AF44A push 0x00
    Push(c, 0x0u);  // 001AF44C push 0x00
    Push(c, 0x0u);  // 001AF44E push 0x00
    Push(c, 0x0u);  // 001AF450 push 0x00
    W32(c.esp + 0x3Cu, 0x19791439u);  // 001AF452 mov dword ptr [esp+0x3C], 0x19791439
    W32(c.eax, c.esi);  // 001AF45A mov [eax], esi
    CallAt(c, 0x004B08E0, 0x001AF461);  // 001AF45C call 0x004B08E0
    c.ecx = R32(c.esp + 0x2Cu);  // 001AF461 mov ecx, [esp+0x2C]
    c.esp = c.esp + 0x1Cu;  // 001AF465 add esp, 0x1C
    c.edi = Pop(c);  // 001AF468 pop edi
    c.esi = Pop(c);  // 001AF469 pop esi
    W32(c.fs_base, c.ecx);  // 001AF46A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 001AF471 pop ebx
    c.esp = c.esp + 0x10u;  // 001AF472 add esp, 0x10
    return Ret(c);  // 001AF475 ret
}

// BroScr_NoclipAnim1AF480 (001AF480): (ent): field 0x8cb5047a set to 0xc1165808 and the anim pose applied (0x1a2260);
// fields 0xccee5c1 and 0x764918ae saved in 0xca29c7f and 0x7bc62f6e; 0x922188 run with 0x7b4e7f7; "nogravity" and
// "noclip" given in turn (0x922738), the anim [0x8ce814] played (0x9225e4: 0xaa613677, [0x8cd7dc], 1, 0.1, 1, 1) and
// waited for (0x1ada20, with 0x922e90), "gravity" given; the saved fields put back; the anim of field 0x682ea6e9
// played (0x9225c8) and thread 0x183f50 started (0x4b08e0, 0x19791439)
void BroScr_NoclipAnim1AF480(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 001AF480 push 0xFFFFFFFF
    Push(c, 0x370AD8u);  // 001AF482 push 0x370AD8
    c.eax = R32(c.fs_base);  // 001AF487 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001AF48D push eax
    W32(c.fs_base, c.esp);  // 001AF48E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 001AF495 push ecx
    Push(c, c.ebx);  // 001AF496 push ebx
    Push(c, c.esi);  // 001AF497 push esi
    c.esi = R32(c.esp + 0x1Cu);  // 001AF498 mov esi, [esp+0x1C]
    Push(c, c.edi);  // 001AF49C push edi
    Push(c, c.esi);  // 001AF49D push esi
    CallAt(c, 0x0011DB20, 0x001AF4A3);  // 001AF49E call 0x0011DB20
    c.edi = c.eax;  // 001AF4A3 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001AF4A5 add esp, 0x04
    if (c.edi == 0) {  // 001AF4AA jnz 0x001AF4B1
        c.edi = 0x922E94u;  // 001AF4AC mov edi, 0x922E94
    }
    Push(c, 0x8CB5047Au);  // 001AF4B1 push 0x8CB5047A
    c.ecx = c.edi;  // 001AF4B6 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001AF4BD);  // 001AF4B8 call 0x0011DB70
    if (c.eax == 0) {  // 001AF4BF jnz 0x001AF4D3
        c.eax = R32(0x922EB4u);  // 001AF4C1 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001AF4C6 push eax
        Push(c, 0x8CB5047Au);  // 001AF4C7 push 0x8CB5047A
        c.ecx = c.edi;  // 001AF4CC mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001AF4D3);  // 001AF4CE call 0x0011EA10
    }
    Push(c, c.ecx);  // 001AF4D3 push ecx
    W32(c.eax, 0xC1165808u);  // 001AF4D4 mov dword ptr [eax], 0xC1165808
    c.eax = c.esp;  // 001AF4DA mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 001AF4DC mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 001AF4E0 mov [eax], esi
    CallAt(c, 0x001A2260, 0x001AF4E7);  // 001AF4E2 call 0x001A2260
    Push(c, c.esi);  // 001AF4E7 push esi
    CallAt(c, 0x0011DB20, 0x001AF4ED);  // 001AF4E8 call 0x0011DB20
    c.edi = c.eax;  // 001AF4ED mov edi, eax
    c.esp = c.esp + 0x8u;  // 001AF4EF add esp, 0x08
    if (c.edi == 0) {  // 001AF4F4 jnz 0x001AF4FB
        c.edi = 0x922E94u;  // 001AF4F6 mov edi, 0x922E94
    }
    Push(c, 0xCCEE5C1u);  // 001AF4FB push 0xCCEE5C1
    c.ecx = c.edi;  // 001AF500 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001AF507);  // 001AF502 call 0x0011DB70
    c.ebx = c.eax;  // 001AF507 mov ebx, eax
    if (c.ebx == 0) {  // 001AF50B jnz 0x001AF521
        c.eax = R32(0x922EB4u);  // 001AF50D mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001AF512 push eax
        Push(c, 0xCCEE5C1u);  // 001AF513 push 0xCCEE5C1
        c.ecx = c.edi;  // 001AF518 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001AF51F);  // 001AF51A call 0x0011EA10
        c.ebx = c.eax;  // 001AF51F mov ebx, eax
    }
    Push(c, c.esi);  // 001AF521 push esi
    CallAt(c, 0x0011DB20, 0x001AF527);  // 001AF522 call 0x0011DB20
    c.edi = c.eax;  // 001AF527 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001AF529 add esp, 0x04
    if (c.edi == 0) {  // 001AF52E jnz 0x001AF535
        c.edi = 0x922E94u;  // 001AF530 mov edi, 0x922E94
    }
    Push(c, 0xCA29C7Fu);  // 001AF535 push 0xCA29C7F
    c.ecx = c.edi;  // 001AF53A mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001AF541);  // 001AF53C call 0x0011DB70
    if (c.eax == 0) {  // 001AF543 jnz 0x001AF557
        c.eax = R32(0x922EB4u);  // 001AF545 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001AF54A push eax
        Push(c, 0xCA29C7Fu);  // 001AF54B push 0xCA29C7F
        c.ecx = c.edi;  // 001AF550 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001AF557);  // 001AF552 call 0x0011EA10
    }
    c.ecx = R32(c.ebx);  // 001AF557 mov ecx, [ebx]
    Push(c, c.esi);  // 001AF559 push esi
    W32(c.eax, c.ecx);  // 001AF55A mov [eax], ecx
    CallAt(c, 0x0011DB20, 0x001AF561);  // 001AF55C call 0x0011DB20
    c.edi = c.eax;  // 001AF561 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001AF563 add esp, 0x04
    if (c.edi == 0) {  // 001AF568 jnz 0x001AF56F
        c.edi = 0x922E94u;  // 001AF56A mov edi, 0x922E94
    }
    Push(c, 0x764918AEu);  // 001AF56F push 0x764918AE
    c.ecx = c.edi;  // 001AF574 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001AF57B);  // 001AF576 call 0x0011DB70
    c.ebx = c.eax;  // 001AF57B mov ebx, eax
    if (c.ebx == 0) {  // 001AF57F jnz 0x001AF595
        c.eax = R32(0x922EB4u);  // 001AF581 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001AF586 push eax
        Push(c, 0x764918AEu);  // 001AF587 push 0x764918AE
        c.ecx = c.edi;  // 001AF58C mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001AF593);  // 001AF58E call 0x0011EA10
        c.ebx = c.eax;  // 001AF593 mov ebx, eax
    }
    Push(c, c.esi);  // 001AF595 push esi
    CallAt(c, 0x0011DB20, 0x001AF59B);  // 001AF596 call 0x0011DB20
    c.edi = c.eax;  // 001AF59B mov edi, eax
    c.esp = c.esp + 0x4u;  // 001AF59D add esp, 0x04
    if (c.edi == 0) {  // 001AF5A2 jnz 0x001AF5A9
        c.edi = 0x922E94u;  // 001AF5A4 mov edi, 0x922E94
    }
    Push(c, 0x7BC62F6Eu);  // 001AF5A9 push 0x7BC62F6E
    c.ecx = c.edi;  // 001AF5AE mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001AF5B5);  // 001AF5B0 call 0x0011DB70
    if (c.eax == 0) {  // 001AF5B7 jnz 0x001AF5CB
        c.eax = R32(0x922EB4u);  // 001AF5B9 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001AF5BE push eax
        Push(c, 0x7BC62F6Eu);  // 001AF5BF push 0x7BC62F6E
        c.ecx = c.edi;  // 001AF5C4 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001AF5CB);  // 001AF5C6 call 0x0011EA10
    }
    c.edx = R32(c.ebx);  // 001AF5CB mov edx, [ebx]
    Push(c, 0x7B4E7F7u);  // 001AF5CD push 0x7B4E7F7
    Push(c, c.esi);  // 001AF5D2 push esi
    W32(c.eax, c.edx);  // 001AF5D3 mov [eax], edx
    CallAt(c, R32(0x922188u), 0x001AF5DB);  // 001AF5D5 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 001AF5DB add esp, 0x08
    Push(c, 0x83AC50u);  // 001AF5DE push 0x83AC50
    c.ecx = c.esp + 0x24u;  // 001AF5E3 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x001AF5EC);  // 001AF5E7 call 0x0011EB50
    c.eax = c.esp + 0x20u;  // 001AF5EC lea eax, [esp+0x20]
    Push(c, c.eax);  // 001AF5F0 push eax
    Push(c, c.esi);  // 001AF5F1 push esi
    W32(c.esp + 0x20u, 0x0u);  // 001AF5F2 mov dword ptr [esp+0x20], 0x00
    CallAt(c, R32(0x922738u), 0x001AF600);  // 001AF5FA call [0x00922738]
    c.edi = c.edi | 0xFFFFFFFFu;  // 001AF600 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 001AF603 add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 001AF606 lea ecx, [esp+0x20]
    W32(c.esp + 0x18u, c.edi);  // 001AF60A mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x001AF613);  // 001AF60E call 0x0011D640
    Push(c, 0x83BB08u);  // 001AF613 push 0x83BB08
    c.ecx = c.esp + 0x24u;  // 001AF618 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x001AF621);  // 001AF61C call 0x0011EB50
    c.ecx = c.esp + 0x20u;  // 001AF621 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 001AF625 push ecx
    Push(c, c.esi);  // 001AF626 push esi
    W32(c.esp + 0x20u, 0x1u);  // 001AF627 mov dword ptr [esp+0x20], 0x01
    CallAt(c, R32(0x922738u), 0x001AF635);  // 001AF62F call [0x00922738]
    c.esp = c.esp + 0x8u;  // 001AF635 add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 001AF638 lea ecx, [esp+0x20]
    W32(c.esp + 0x18u, c.edi);  // 001AF63C mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x001AF645);  // 001AF640 call 0x0011D640
    c.edx = R32(0x8CD7DCu);  // 001AF645 mov edx, [0x008CD7DC]
    c.eax = R32(0x8CE814u);  // 001AF64B mov eax, [0x008CE814]
    Push(c, 0x1u);  // 001AF650 push 0x01
    Push(c, 0x3F800000u);  // 001AF652 push 0x3F800000
    Push(c, 0x3DCCCCCDu);  // 001AF657 push 0x3DCCCCCD
    Push(c, 0x3F800000u);  // 001AF65C push 0x3F800000
    Push(c, c.edx);  // 001AF661 push edx
    Push(c, c.eax);  // 001AF662 push eax
    Push(c, 0xAA613677u);  // 001AF663 push 0xAA613677
    Push(c, c.esi);  // 001AF668 push esi
    CallAt(c, R32(0x9225E4u), 0x001AF66F);  // 001AF669 call [0x009225E4]
    c.esp = c.esp + 0x1Cu;  // 001AF66F add esp, 0x1C
    c.ecx = c.esp;  // 001AF672 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 001AF674 mov [esp+0x24], esp
    Push(c, 0x922E90u);  // 001AF678 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x001AF682);  // 001AF67D call 0x0011D5E0
    Push(c, 0x0u);  // 001AF682 push 0x00
    c.eax = 0xAA613677u;  // 001AF684 mov eax, 0xAA613677
    Push(c, c.eax);  // 001AF689 push eax
    Push(c, c.ecx);  // 001AF68A push ecx
    c.eax = c.esp;  // 001AF68B mov eax, esp
    c.ecx = c.esp + 0x30u;  // 001AF68D lea ecx, [esp+0x30]
    W32(c.esp + 0x1Cu, c.esp);  // 001AF691 mov [esp+0x1C], esp
    Push(c, c.ecx);  // 001AF695 push ecx
    W32(c.eax, c.esi);  // 001AF696 mov [eax], esi
    CallAt(c, 0x001ADA20, 0x001AF69D);  // 001AF698 call 0x001ADA20
    c.esp = c.esp + 0x14u;  // 001AF69D add esp, 0x14
    c.ecx = c.esp + 0x20u;  // 001AF6A0 lea ecx, [esp+0x20]
    CallAt(c, 0x0011D640, 0x001AF6A9);  // 001AF6A4 call 0x0011D640
    Push(c, 0x83AD10u);  // 001AF6A9 push 0x83AD10
    c.ecx = c.esp + 0x24u;  // 001AF6AE lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x001AF6B7);  // 001AF6B2 call 0x0011EB50
    c.edx = c.esp + 0x20u;  // 001AF6B7 lea edx, [esp+0x20]
    Push(c, c.edx);  // 001AF6BB push edx
    Push(c, c.esi);  // 001AF6BC push esi
    W32(c.esp + 0x20u, 0x2u);  // 001AF6BD mov dword ptr [esp+0x20], 0x02
    CallAt(c, R32(0x922738u), 0x001AF6CB);  // 001AF6C5 call [0x00922738]
    c.esp = c.esp + 0x8u;  // 001AF6CB add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 001AF6CE lea ecx, [esp+0x20]
    W32(c.esp + 0x18u, c.edi);  // 001AF6D2 mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x001AF6DB);  // 001AF6D6 call 0x0011D640
    Push(c, c.esi);  // 001AF6DB push esi
    CallAt(c, 0x0011DB20, 0x001AF6E1);  // 001AF6DC call 0x0011DB20
    c.edi = c.eax;  // 001AF6E1 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001AF6E3 add esp, 0x04
    if (c.edi == 0) {  // 001AF6E8 jnz 0x001AF6EF
        c.edi = 0x922E94u;  // 001AF6EA mov edi, 0x922E94
    }
    Push(c, 0xCA29C7Fu);  // 001AF6EF push 0xCA29C7F
    c.ecx = c.edi;  // 001AF6F4 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001AF6FB);  // 001AF6F6 call 0x0011DB70
    c.ebx = c.eax;  // 001AF6FB mov ebx, eax
    if (c.ebx == 0) {  // 001AF6FF jnz 0x001AF715
        c.eax = R32(0x922EB4u);  // 001AF701 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001AF706 push eax
        Push(c, 0xCA29C7Fu);  // 001AF707 push 0xCA29C7F
        c.ecx = c.edi;  // 001AF70C mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001AF713);  // 001AF70E call 0x0011EA10
        c.ebx = c.eax;  // 001AF713 mov ebx, eax
    }
    Push(c, c.esi);  // 001AF715 push esi
    CallAt(c, 0x0011DB20, 0x001AF71B);  // 001AF716 call 0x0011DB20
    c.edi = c.eax;  // 001AF71B mov edi, eax
    c.esp = c.esp + 0x4u;  // 001AF71D add esp, 0x04
    if (c.edi == 0) {  // 001AF722 jnz 0x001AF729
        c.edi = 0x922E94u;  // 001AF724 mov edi, 0x922E94
    }
    Push(c, 0xCCEE5C1u);  // 001AF729 push 0xCCEE5C1
    c.ecx = c.edi;  // 001AF72E mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001AF735);  // 001AF730 call 0x0011DB70
    if (c.eax == 0) {  // 001AF737 jnz 0x001AF74B
        c.eax = R32(0x922EB4u);  // 001AF739 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001AF73E push eax
        Push(c, 0xCCEE5C1u);  // 001AF73F push 0xCCEE5C1
        c.ecx = c.edi;  // 001AF744 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001AF74B);  // 001AF746 call 0x0011EA10
    }
    c.ecx = R32(c.ebx);  // 001AF74B mov ecx, [ebx]
    Push(c, c.esi);  // 001AF74D push esi
    W32(c.eax, c.ecx);  // 001AF74E mov [eax], ecx
    CallAt(c, 0x0011DB20, 0x001AF755);  // 001AF750 call 0x0011DB20
    c.edi = c.eax;  // 001AF755 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001AF757 add esp, 0x04
    if (c.edi == 0) {  // 001AF75C jnz 0x001AF763
        c.edi = 0x922E94u;  // 001AF75E mov edi, 0x922E94
    }
    Push(c, 0x7BC62F6Eu);  // 001AF763 push 0x7BC62F6E
    c.ecx = c.edi;  // 001AF768 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001AF76F);  // 001AF76A call 0x0011DB70
    c.ebx = c.eax;  // 001AF76F mov ebx, eax
    if (c.ebx == 0) {  // 001AF773 jnz 0x001AF789
        c.eax = R32(0x922EB4u);  // 001AF775 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001AF77A push eax
        Push(c, 0x7BC62F6Eu);  // 001AF77B push 0x7BC62F6E
        c.ecx = c.edi;  // 001AF780 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001AF787);  // 001AF782 call 0x0011EA10
        c.ebx = c.eax;  // 001AF787 mov ebx, eax
    }
    Push(c, c.esi);  // 001AF789 push esi
    CallAt(c, 0x0011DB20, 0x001AF78F);  // 001AF78A call 0x0011DB20
    c.edi = c.eax;  // 001AF78F mov edi, eax
    c.esp = c.esp + 0x4u;  // 001AF791 add esp, 0x04
    if (c.edi == 0) {  // 001AF796 jnz 0x001AF79D
        c.edi = 0x922E94u;  // 001AF798 mov edi, 0x922E94
    }
    Push(c, 0x764918AEu);  // 001AF79D push 0x764918AE
    c.ecx = c.edi;  // 001AF7A2 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001AF7A9);  // 001AF7A4 call 0x0011DB70
    if (c.eax == 0) {  // 001AF7AB jnz 0x001AF7BF
        c.eax = R32(0x922EB4u);  // 001AF7AD mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001AF7B2 push eax
        Push(c, 0x764918AEu);  // 001AF7B3 push 0x764918AE
        c.ecx = c.edi;  // 001AF7B8 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001AF7BF);  // 001AF7BA call 0x0011EA10
    }
    c.edx = R32(c.ebx);  // 001AF7BF mov edx, [ebx]
    Push(c, c.esi);  // 001AF7C1 push esi
    W32(c.eax, c.edx);  // 001AF7C2 mov [eax], edx
    CallAt(c, 0x0011DB20, 0x001AF7C9);  // 001AF7C4 call 0x0011DB20
    c.edi = c.eax;  // 001AF7C9 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001AF7CB add esp, 0x04
    if (c.edi == 0) {  // 001AF7D0 jnz 0x001AF7D7
        c.edi = 0x922E94u;  // 001AF7D2 mov edi, 0x922E94
    }
    Push(c, 0x682EA6E9u);  // 001AF7D7 push 0x682EA6E9
    c.ecx = c.edi;  // 001AF7DC mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001AF7E3);  // 001AF7DE call 0x0011DB70
    if (c.eax == 0) {  // 001AF7E5 jnz 0x001AF7F4
        Push(c, c.eax);  // 001AF7E7 push eax
        Push(c, 0x682EA6E9u);  // 001AF7E8 push 0x682EA6E9
        c.ecx = c.edi;  // 001AF7ED mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001AF7F4);  // 001AF7EF call 0x0011EA10
    }
    c.ecx = R32(0x8CD7DCu);  // 001AF7F4 mov ecx, [0x008CD7DC]
    c.eax = R32(c.eax);  // 001AF7FA mov eax, [eax]
    Push(c, 0x1u);  // 001AF7FC push 0x01
    Push(c, 0x3F800000u);  // 001AF7FE push 0x3F800000
    Push(c, 0x3DCCCCCDu);  // 001AF803 push 0x3DCCCCCD
    Push(c, 0x3F800000u);  // 001AF808 push 0x3F800000
    Push(c, c.ecx);  // 001AF80D push ecx
    Push(c, c.eax);  // 001AF80E push eax
    Push(c, c.esi);  // 001AF80F push esi
    CallAt(c, R32(0x9225C8u), 0x001AF816);  // 001AF810 call [0x009225C8]
    c.esp = c.esp + 0x1Cu;  // 001AF816 add esp, 0x1C
    c.edx = c.esp + 0x20u;  // 001AF819 lea edx, [esp+0x20]
    Push(c, c.edx);  // 001AF81D push edx
    Push(c, c.ecx);  // 001AF81E push ecx
    c.eax = c.esp;  // 001AF81F mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 001AF821 mov [esp+0x14], esp
    Push(c, 0x183F50u);  // 001AF825 push 0x183F50
    Push(c, 0x0u);  // 001AF82A push 0x00
    Push(c, 0x0u);  // 001AF82C push 0x00
    Push(c, 0x0u);  // 001AF82E push 0x00
    Push(c, 0x0u);  // 001AF830 push 0x00
    W32(c.esp + 0x3Cu, 0x19791439u);  // 001AF832 mov dword ptr [esp+0x3C], 0x19791439
    W32(c.eax, c.esi);  // 001AF83A mov [eax], esi
    CallAt(c, 0x004B08E0, 0x001AF841);  // 001AF83C call 0x004B08E0
    c.ecx = R32(c.esp + 0x2Cu);  // 001AF841 mov ecx, [esp+0x2C]
    c.esp = c.esp + 0x1Cu;  // 001AF845 add esp, 0x1C
    c.edi = Pop(c);  // 001AF848 pop edi
    c.esi = Pop(c);  // 001AF849 pop esi
    W32(c.fs_base, c.ecx);  // 001AF84A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 001AF851 pop ebx
    c.esp = c.esp + 0x10u;  // 001AF852 add esp, 0x10
    return Ret(c);  // 001AF855 ret
}

// BroScr_NoclipAnim1AF860 (001AF860): (ent): field 0x8cb5047a set to 0xc1165808 and the anim pose applied (0x1a2260);
// fields 0xccee5c1 and 0x764918ae saved in 0xca29c7f and 0x7bc62f6e; 0x922188 run with 0x7b4e7f7; "nogravity" and
// "noclip" given in turn (0x922738), the anim [0x8cda34] played (0x9225e4: 0xaa613677, [0x8cd7dc], 1, 0.1, 1, 1) and
// waited for (0x1ada20, with 0x922e90), "gravity" given; the saved fields put back; the anim of field 0x682ea6e9
// played (0x9225c8) and thread 0x183f50 started (0x4b08e0, 0x19791439)
void BroScr_NoclipAnim1AF860(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 001AF860 push 0xFFFFFFFF
    Push(c, 0x370AFAu);  // 001AF862 push 0x370AFA
    c.eax = R32(c.fs_base);  // 001AF867 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001AF86D push eax
    W32(c.fs_base, c.esp);  // 001AF86E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 001AF875 push ecx
    Push(c, c.ebx);  // 001AF876 push ebx
    Push(c, c.esi);  // 001AF877 push esi
    c.esi = R32(c.esp + 0x1Cu);  // 001AF878 mov esi, [esp+0x1C]
    Push(c, c.edi);  // 001AF87C push edi
    Push(c, c.esi);  // 001AF87D push esi
    CallAt(c, 0x0011DB20, 0x001AF883);  // 001AF87E call 0x0011DB20
    c.edi = c.eax;  // 001AF883 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001AF885 add esp, 0x04
    if (c.edi == 0) {  // 001AF88A jnz 0x001AF891
        c.edi = 0x922E94u;  // 001AF88C mov edi, 0x922E94
    }
    Push(c, 0x8CB5047Au);  // 001AF891 push 0x8CB5047A
    c.ecx = c.edi;  // 001AF896 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001AF89D);  // 001AF898 call 0x0011DB70
    if (c.eax == 0) {  // 001AF89F jnz 0x001AF8B3
        c.eax = R32(0x922EB4u);  // 001AF8A1 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001AF8A6 push eax
        Push(c, 0x8CB5047Au);  // 001AF8A7 push 0x8CB5047A
        c.ecx = c.edi;  // 001AF8AC mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001AF8B3);  // 001AF8AE call 0x0011EA10
    }
    Push(c, c.ecx);  // 001AF8B3 push ecx
    W32(c.eax, 0xC1165808u);  // 001AF8B4 mov dword ptr [eax], 0xC1165808
    c.eax = c.esp;  // 001AF8BA mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 001AF8BC mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 001AF8C0 mov [eax], esi
    CallAt(c, 0x001A2260, 0x001AF8C7);  // 001AF8C2 call 0x001A2260
    Push(c, c.esi);  // 001AF8C7 push esi
    CallAt(c, 0x0011DB20, 0x001AF8CD);  // 001AF8C8 call 0x0011DB20
    c.edi = c.eax;  // 001AF8CD mov edi, eax
    c.esp = c.esp + 0x8u;  // 001AF8CF add esp, 0x08
    if (c.edi == 0) {  // 001AF8D4 jnz 0x001AF8DB
        c.edi = 0x922E94u;  // 001AF8D6 mov edi, 0x922E94
    }
    Push(c, 0xCCEE5C1u);  // 001AF8DB push 0xCCEE5C1
    c.ecx = c.edi;  // 001AF8E0 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001AF8E7);  // 001AF8E2 call 0x0011DB70
    c.ebx = c.eax;  // 001AF8E7 mov ebx, eax
    if (c.ebx == 0) {  // 001AF8EB jnz 0x001AF901
        c.eax = R32(0x922EB4u);  // 001AF8ED mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001AF8F2 push eax
        Push(c, 0xCCEE5C1u);  // 001AF8F3 push 0xCCEE5C1
        c.ecx = c.edi;  // 001AF8F8 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001AF8FF);  // 001AF8FA call 0x0011EA10
        c.ebx = c.eax;  // 001AF8FF mov ebx, eax
    }
    Push(c, c.esi);  // 001AF901 push esi
    CallAt(c, 0x0011DB20, 0x001AF907);  // 001AF902 call 0x0011DB20
    c.edi = c.eax;  // 001AF907 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001AF909 add esp, 0x04
    if (c.edi == 0) {  // 001AF90E jnz 0x001AF915
        c.edi = 0x922E94u;  // 001AF910 mov edi, 0x922E94
    }
    Push(c, 0xCA29C7Fu);  // 001AF915 push 0xCA29C7F
    c.ecx = c.edi;  // 001AF91A mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001AF921);  // 001AF91C call 0x0011DB70
    if (c.eax == 0) {  // 001AF923 jnz 0x001AF937
        c.eax = R32(0x922EB4u);  // 001AF925 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001AF92A push eax
        Push(c, 0xCA29C7Fu);  // 001AF92B push 0xCA29C7F
        c.ecx = c.edi;  // 001AF930 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001AF937);  // 001AF932 call 0x0011EA10
    }
    c.ecx = R32(c.ebx);  // 001AF937 mov ecx, [ebx]
    Push(c, c.esi);  // 001AF939 push esi
    W32(c.eax, c.ecx);  // 001AF93A mov [eax], ecx
    CallAt(c, 0x0011DB20, 0x001AF941);  // 001AF93C call 0x0011DB20
    c.edi = c.eax;  // 001AF941 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001AF943 add esp, 0x04
    if (c.edi == 0) {  // 001AF948 jnz 0x001AF94F
        c.edi = 0x922E94u;  // 001AF94A mov edi, 0x922E94
    }
    Push(c, 0x764918AEu);  // 001AF94F push 0x764918AE
    c.ecx = c.edi;  // 001AF954 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001AF95B);  // 001AF956 call 0x0011DB70
    c.ebx = c.eax;  // 001AF95B mov ebx, eax
    if (c.ebx == 0) {  // 001AF95F jnz 0x001AF975
        c.eax = R32(0x922EB4u);  // 001AF961 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001AF966 push eax
        Push(c, 0x764918AEu);  // 001AF967 push 0x764918AE
        c.ecx = c.edi;  // 001AF96C mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001AF973);  // 001AF96E call 0x0011EA10
        c.ebx = c.eax;  // 001AF973 mov ebx, eax
    }
    Push(c, c.esi);  // 001AF975 push esi
    CallAt(c, 0x0011DB20, 0x001AF97B);  // 001AF976 call 0x0011DB20
    c.edi = c.eax;  // 001AF97B mov edi, eax
    c.esp = c.esp + 0x4u;  // 001AF97D add esp, 0x04
    if (c.edi == 0) {  // 001AF982 jnz 0x001AF989
        c.edi = 0x922E94u;  // 001AF984 mov edi, 0x922E94
    }
    Push(c, 0x7BC62F6Eu);  // 001AF989 push 0x7BC62F6E
    c.ecx = c.edi;  // 001AF98E mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001AF995);  // 001AF990 call 0x0011DB70
    if (c.eax == 0) {  // 001AF997 jnz 0x001AF9AB
        c.eax = R32(0x922EB4u);  // 001AF999 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001AF99E push eax
        Push(c, 0x7BC62F6Eu);  // 001AF99F push 0x7BC62F6E
        c.ecx = c.edi;  // 001AF9A4 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001AF9AB);  // 001AF9A6 call 0x0011EA10
    }
    c.edx = R32(c.ebx);  // 001AF9AB mov edx, [ebx]
    Push(c, 0x7B4E7F7u);  // 001AF9AD push 0x7B4E7F7
    Push(c, c.esi);  // 001AF9B2 push esi
    W32(c.eax, c.edx);  // 001AF9B3 mov [eax], edx
    CallAt(c, R32(0x922188u), 0x001AF9BB);  // 001AF9B5 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 001AF9BB add esp, 0x08
    Push(c, 0x83AC50u);  // 001AF9BE push 0x83AC50
    c.ecx = c.esp + 0x24u;  // 001AF9C3 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x001AF9CC);  // 001AF9C7 call 0x0011EB50
    c.eax = c.esp + 0x20u;  // 001AF9CC lea eax, [esp+0x20]
    Push(c, c.eax);  // 001AF9D0 push eax
    Push(c, c.esi);  // 001AF9D1 push esi
    W32(c.esp + 0x20u, 0x0u);  // 001AF9D2 mov dword ptr [esp+0x20], 0x00
    CallAt(c, R32(0x922738u), 0x001AF9E0);  // 001AF9DA call [0x00922738]
    c.edi = c.edi | 0xFFFFFFFFu;  // 001AF9E0 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 001AF9E3 add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 001AF9E6 lea ecx, [esp+0x20]
    W32(c.esp + 0x18u, c.edi);  // 001AF9EA mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x001AF9F3);  // 001AF9EE call 0x0011D640
    Push(c, 0x83BB08u);  // 001AF9F3 push 0x83BB08
    c.ecx = c.esp + 0x24u;  // 001AF9F8 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x001AFA01);  // 001AF9FC call 0x0011EB50
    c.ecx = c.esp + 0x20u;  // 001AFA01 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 001AFA05 push ecx
    Push(c, c.esi);  // 001AFA06 push esi
    W32(c.esp + 0x20u, 0x1u);  // 001AFA07 mov dword ptr [esp+0x20], 0x01
    CallAt(c, R32(0x922738u), 0x001AFA15);  // 001AFA0F call [0x00922738]
    c.esp = c.esp + 0x8u;  // 001AFA15 add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 001AFA18 lea ecx, [esp+0x20]
    W32(c.esp + 0x18u, c.edi);  // 001AFA1C mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x001AFA25);  // 001AFA20 call 0x0011D640
    c.edx = R32(0x8CD7DCu);  // 001AFA25 mov edx, [0x008CD7DC]
    c.eax = R32(0x8CDA34u);  // 001AFA2B mov eax, [0x008CDA34]
    Push(c, 0x1u);  // 001AFA30 push 0x01
    Push(c, 0x3F800000u);  // 001AFA32 push 0x3F800000
    Push(c, 0x3DCCCCCDu);  // 001AFA37 push 0x3DCCCCCD
    Push(c, 0x3F800000u);  // 001AFA3C push 0x3F800000
    Push(c, c.edx);  // 001AFA41 push edx
    Push(c, c.eax);  // 001AFA42 push eax
    Push(c, 0xAA613677u);  // 001AFA43 push 0xAA613677
    Push(c, c.esi);  // 001AFA48 push esi
    CallAt(c, R32(0x9225E4u), 0x001AFA4F);  // 001AFA49 call [0x009225E4]
    c.esp = c.esp + 0x1Cu;  // 001AFA4F add esp, 0x1C
    c.ecx = c.esp;  // 001AFA52 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 001AFA54 mov [esp+0x24], esp
    Push(c, 0x922E90u);  // 001AFA58 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x001AFA62);  // 001AFA5D call 0x0011D5E0
    Push(c, 0x0u);  // 001AFA62 push 0x00
    c.eax = 0xAA613677u;  // 001AFA64 mov eax, 0xAA613677
    Push(c, c.eax);  // 001AFA69 push eax
    Push(c, c.ecx);  // 001AFA6A push ecx
    c.eax = c.esp;  // 001AFA6B mov eax, esp
    c.ecx = c.esp + 0x30u;  // 001AFA6D lea ecx, [esp+0x30]
    W32(c.esp + 0x1Cu, c.esp);  // 001AFA71 mov [esp+0x1C], esp
    Push(c, c.ecx);  // 001AFA75 push ecx
    W32(c.eax, c.esi);  // 001AFA76 mov [eax], esi
    CallAt(c, 0x001ADA20, 0x001AFA7D);  // 001AFA78 call 0x001ADA20
    c.esp = c.esp + 0x14u;  // 001AFA7D add esp, 0x14
    c.ecx = c.esp + 0x20u;  // 001AFA80 lea ecx, [esp+0x20]
    CallAt(c, 0x0011D640, 0x001AFA89);  // 001AFA84 call 0x0011D640
    Push(c, 0x83AD10u);  // 001AFA89 push 0x83AD10
    c.ecx = c.esp + 0x24u;  // 001AFA8E lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x001AFA97);  // 001AFA92 call 0x0011EB50
    c.edx = c.esp + 0x20u;  // 001AFA97 lea edx, [esp+0x20]
    Push(c, c.edx);  // 001AFA9B push edx
    Push(c, c.esi);  // 001AFA9C push esi
    W32(c.esp + 0x20u, 0x2u);  // 001AFA9D mov dword ptr [esp+0x20], 0x02
    CallAt(c, R32(0x922738u), 0x001AFAAB);  // 001AFAA5 call [0x00922738]
    c.esp = c.esp + 0x8u;  // 001AFAAB add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 001AFAAE lea ecx, [esp+0x20]
    W32(c.esp + 0x18u, c.edi);  // 001AFAB2 mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x001AFABB);  // 001AFAB6 call 0x0011D640
    Push(c, c.esi);  // 001AFABB push esi
    CallAt(c, 0x0011DB20, 0x001AFAC1);  // 001AFABC call 0x0011DB20
    c.edi = c.eax;  // 001AFAC1 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001AFAC3 add esp, 0x04
    if (c.edi == 0) {  // 001AFAC8 jnz 0x001AFACF
        c.edi = 0x922E94u;  // 001AFACA mov edi, 0x922E94
    }
    Push(c, 0xCA29C7Fu);  // 001AFACF push 0xCA29C7F
    c.ecx = c.edi;  // 001AFAD4 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001AFADB);  // 001AFAD6 call 0x0011DB70
    c.ebx = c.eax;  // 001AFADB mov ebx, eax
    if (c.ebx == 0) {  // 001AFADF jnz 0x001AFAF5
        c.eax = R32(0x922EB4u);  // 001AFAE1 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001AFAE6 push eax
        Push(c, 0xCA29C7Fu);  // 001AFAE7 push 0xCA29C7F
        c.ecx = c.edi;  // 001AFAEC mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001AFAF3);  // 001AFAEE call 0x0011EA10
        c.ebx = c.eax;  // 001AFAF3 mov ebx, eax
    }
    Push(c, c.esi);  // 001AFAF5 push esi
    CallAt(c, 0x0011DB20, 0x001AFAFB);  // 001AFAF6 call 0x0011DB20
    c.edi = c.eax;  // 001AFAFB mov edi, eax
    c.esp = c.esp + 0x4u;  // 001AFAFD add esp, 0x04
    if (c.edi == 0) {  // 001AFB02 jnz 0x001AFB09
        c.edi = 0x922E94u;  // 001AFB04 mov edi, 0x922E94
    }
    Push(c, 0xCCEE5C1u);  // 001AFB09 push 0xCCEE5C1
    c.ecx = c.edi;  // 001AFB0E mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001AFB15);  // 001AFB10 call 0x0011DB70
    if (c.eax == 0) {  // 001AFB17 jnz 0x001AFB2B
        c.eax = R32(0x922EB4u);  // 001AFB19 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001AFB1E push eax
        Push(c, 0xCCEE5C1u);  // 001AFB1F push 0xCCEE5C1
        c.ecx = c.edi;  // 001AFB24 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001AFB2B);  // 001AFB26 call 0x0011EA10
    }
    c.ecx = R32(c.ebx);  // 001AFB2B mov ecx, [ebx]
    Push(c, c.esi);  // 001AFB2D push esi
    W32(c.eax, c.ecx);  // 001AFB2E mov [eax], ecx
    CallAt(c, 0x0011DB20, 0x001AFB35);  // 001AFB30 call 0x0011DB20
    c.edi = c.eax;  // 001AFB35 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001AFB37 add esp, 0x04
    if (c.edi == 0) {  // 001AFB3C jnz 0x001AFB43
        c.edi = 0x922E94u;  // 001AFB3E mov edi, 0x922E94
    }
    Push(c, 0x7BC62F6Eu);  // 001AFB43 push 0x7BC62F6E
    c.ecx = c.edi;  // 001AFB48 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001AFB4F);  // 001AFB4A call 0x0011DB70
    c.ebx = c.eax;  // 001AFB4F mov ebx, eax
    if (c.ebx == 0) {  // 001AFB53 jnz 0x001AFB69
        c.eax = R32(0x922EB4u);  // 001AFB55 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001AFB5A push eax
        Push(c, 0x7BC62F6Eu);  // 001AFB5B push 0x7BC62F6E
        c.ecx = c.edi;  // 001AFB60 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001AFB67);  // 001AFB62 call 0x0011EA10
        c.ebx = c.eax;  // 001AFB67 mov ebx, eax
    }
    Push(c, c.esi);  // 001AFB69 push esi
    CallAt(c, 0x0011DB20, 0x001AFB6F);  // 001AFB6A call 0x0011DB20
    c.edi = c.eax;  // 001AFB6F mov edi, eax
    c.esp = c.esp + 0x4u;  // 001AFB71 add esp, 0x04
    if (c.edi == 0) {  // 001AFB76 jnz 0x001AFB7D
        c.edi = 0x922E94u;  // 001AFB78 mov edi, 0x922E94
    }
    Push(c, 0x764918AEu);  // 001AFB7D push 0x764918AE
    c.ecx = c.edi;  // 001AFB82 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001AFB89);  // 001AFB84 call 0x0011DB70
    if (c.eax == 0) {  // 001AFB8B jnz 0x001AFB9F
        c.eax = R32(0x922EB4u);  // 001AFB8D mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001AFB92 push eax
        Push(c, 0x764918AEu);  // 001AFB93 push 0x764918AE
        c.ecx = c.edi;  // 001AFB98 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001AFB9F);  // 001AFB9A call 0x0011EA10
    }
    c.edx = R32(c.ebx);  // 001AFB9F mov edx, [ebx]
    Push(c, c.esi);  // 001AFBA1 push esi
    W32(c.eax, c.edx);  // 001AFBA2 mov [eax], edx
    CallAt(c, 0x0011DB20, 0x001AFBA9);  // 001AFBA4 call 0x0011DB20
    c.edi = c.eax;  // 001AFBA9 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001AFBAB add esp, 0x04
    if (c.edi == 0) {  // 001AFBB0 jnz 0x001AFBB7
        c.edi = 0x922E94u;  // 001AFBB2 mov edi, 0x922E94
    }
    Push(c, 0x682EA6E9u);  // 001AFBB7 push 0x682EA6E9
    c.ecx = c.edi;  // 001AFBBC mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001AFBC3);  // 001AFBBE call 0x0011DB70
    if (c.eax == 0) {  // 001AFBC5 jnz 0x001AFBD4
        Push(c, c.eax);  // 001AFBC7 push eax
        Push(c, 0x682EA6E9u);  // 001AFBC8 push 0x682EA6E9
        c.ecx = c.edi;  // 001AFBCD mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001AFBD4);  // 001AFBCF call 0x0011EA10
    }
    c.ecx = R32(0x8CD7DCu);  // 001AFBD4 mov ecx, [0x008CD7DC]
    c.eax = R32(c.eax);  // 001AFBDA mov eax, [eax]
    Push(c, 0x1u);  // 001AFBDC push 0x01
    Push(c, 0x3F800000u);  // 001AFBDE push 0x3F800000
    Push(c, 0x3DCCCCCDu);  // 001AFBE3 push 0x3DCCCCCD
    Push(c, 0x3F800000u);  // 001AFBE8 push 0x3F800000
    Push(c, c.ecx);  // 001AFBED push ecx
    Push(c, c.eax);  // 001AFBEE push eax
    Push(c, c.esi);  // 001AFBEF push esi
    CallAt(c, R32(0x9225C8u), 0x001AFBF6);  // 001AFBF0 call [0x009225C8]
    c.esp = c.esp + 0x1Cu;  // 001AFBF6 add esp, 0x1C
    c.edx = c.esp + 0x20u;  // 001AFBF9 lea edx, [esp+0x20]
    Push(c, c.edx);  // 001AFBFD push edx
    Push(c, c.ecx);  // 001AFBFE push ecx
    c.eax = c.esp;  // 001AFBFF mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 001AFC01 mov [esp+0x14], esp
    Push(c, 0x183F50u);  // 001AFC05 push 0x183F50
    Push(c, 0x0u);  // 001AFC0A push 0x00
    Push(c, 0x0u);  // 001AFC0C push 0x00
    Push(c, 0x0u);  // 001AFC0E push 0x00
    Push(c, 0x0u);  // 001AFC10 push 0x00
    W32(c.esp + 0x3Cu, 0x19791439u);  // 001AFC12 mov dword ptr [esp+0x3C], 0x19791439
    W32(c.eax, c.esi);  // 001AFC1A mov [eax], esi
    CallAt(c, 0x004B08E0, 0x001AFC21);  // 001AFC1C call 0x004B08E0
    c.ecx = R32(c.esp + 0x2Cu);  // 001AFC21 mov ecx, [esp+0x2C]
    c.esp = c.esp + 0x1Cu;  // 001AFC25 add esp, 0x1C
    c.edi = Pop(c);  // 001AFC28 pop edi
    c.esi = Pop(c);  // 001AFC29 pop esi
    W32(c.fs_base, c.ecx);  // 001AFC2A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 001AFC31 pop ebx
    c.esp = c.esp + 0x10u;  // 001AFC32 add esp, 0x10
    return Ret(c);  // 001AFC35 ret
}

// BroScr_NoclipAnim1B12C0 (001B12C0): (ent): field 0x8cb5047a set to 0xc1165808 and the anim pose applied (0x1a2260);
// fields 0xccee5c1 and 0x764918ae saved in 0xca29c7f and 0x7bc62f6e; 0x922188 run with 0x7b4e7f7; "nogravity" and
// "noclip" given in turn (0x922738), the anim [0x8cda70] played (0x9225e4: 0xaa613677, [0x8cd7dc], 1, 0.1, 1, 1) and
// waited for (0x1ada20, with 0x922e90), "gravity" given; the saved fields put back; the anim of field 0x682ea6e9
// played (0x9225c8) and thread 0x183f50 started (0x4b08e0, 0x19791439)
void BroScr_NoclipAnim1B12C0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 001B12C0 push 0xFFFFFFFF
    Push(c, 0x370C1Cu);  // 001B12C2 push 0x370C1C
    c.eax = R32(c.fs_base);  // 001B12C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001B12CD push eax
    W32(c.fs_base, c.esp);  // 001B12CE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 001B12D5 push ecx
    Push(c, c.ebx);  // 001B12D6 push ebx
    Push(c, c.esi);  // 001B12D7 push esi
    c.esi = R32(c.esp + 0x1Cu);  // 001B12D8 mov esi, [esp+0x1C]
    Push(c, c.edi);  // 001B12DC push edi
    Push(c, c.esi);  // 001B12DD push esi
    CallAt(c, 0x0011DB20, 0x001B12E3);  // 001B12DE call 0x0011DB20
    c.edi = c.eax;  // 001B12E3 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001B12E5 add esp, 0x04
    if (c.edi == 0) {  // 001B12EA jnz 0x001B12F1
        c.edi = 0x922E94u;  // 001B12EC mov edi, 0x922E94
    }
    Push(c, 0x8CB5047Au);  // 001B12F1 push 0x8CB5047A
    c.ecx = c.edi;  // 001B12F6 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001B12FD);  // 001B12F8 call 0x0011DB70
    if (c.eax == 0) {  // 001B12FF jnz 0x001B1313
        c.eax = R32(0x922EB4u);  // 001B1301 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001B1306 push eax
        Push(c, 0x8CB5047Au);  // 001B1307 push 0x8CB5047A
        c.ecx = c.edi;  // 001B130C mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001B1313);  // 001B130E call 0x0011EA10
    }
    Push(c, c.ecx);  // 001B1313 push ecx
    W32(c.eax, 0xC1165808u);  // 001B1314 mov dword ptr [eax], 0xC1165808
    c.eax = c.esp;  // 001B131A mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 001B131C mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 001B1320 mov [eax], esi
    CallAt(c, 0x001A2260, 0x001B1327);  // 001B1322 call 0x001A2260
    Push(c, c.esi);  // 001B1327 push esi
    CallAt(c, 0x0011DB20, 0x001B132D);  // 001B1328 call 0x0011DB20
    c.edi = c.eax;  // 001B132D mov edi, eax
    c.esp = c.esp + 0x8u;  // 001B132F add esp, 0x08
    if (c.edi == 0) {  // 001B1334 jnz 0x001B133B
        c.edi = 0x922E94u;  // 001B1336 mov edi, 0x922E94
    }
    Push(c, 0xCCEE5C1u);  // 001B133B push 0xCCEE5C1
    c.ecx = c.edi;  // 001B1340 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001B1347);  // 001B1342 call 0x0011DB70
    c.ebx = c.eax;  // 001B1347 mov ebx, eax
    if (c.ebx == 0) {  // 001B134B jnz 0x001B1361
        c.eax = R32(0x922EB4u);  // 001B134D mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001B1352 push eax
        Push(c, 0xCCEE5C1u);  // 001B1353 push 0xCCEE5C1
        c.ecx = c.edi;  // 001B1358 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001B135F);  // 001B135A call 0x0011EA10
        c.ebx = c.eax;  // 001B135F mov ebx, eax
    }
    Push(c, c.esi);  // 001B1361 push esi
    CallAt(c, 0x0011DB20, 0x001B1367);  // 001B1362 call 0x0011DB20
    c.edi = c.eax;  // 001B1367 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001B1369 add esp, 0x04
    if (c.edi == 0) {  // 001B136E jnz 0x001B1375
        c.edi = 0x922E94u;  // 001B1370 mov edi, 0x922E94
    }
    Push(c, 0xCA29C7Fu);  // 001B1375 push 0xCA29C7F
    c.ecx = c.edi;  // 001B137A mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001B1381);  // 001B137C call 0x0011DB70
    if (c.eax == 0) {  // 001B1383 jnz 0x001B1397
        c.eax = R32(0x922EB4u);  // 001B1385 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001B138A push eax
        Push(c, 0xCA29C7Fu);  // 001B138B push 0xCA29C7F
        c.ecx = c.edi;  // 001B1390 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001B1397);  // 001B1392 call 0x0011EA10
    }
    c.ecx = R32(c.ebx);  // 001B1397 mov ecx, [ebx]
    Push(c, c.esi);  // 001B1399 push esi
    W32(c.eax, c.ecx);  // 001B139A mov [eax], ecx
    CallAt(c, 0x0011DB20, 0x001B13A1);  // 001B139C call 0x0011DB20
    c.edi = c.eax;  // 001B13A1 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001B13A3 add esp, 0x04
    if (c.edi == 0) {  // 001B13A8 jnz 0x001B13AF
        c.edi = 0x922E94u;  // 001B13AA mov edi, 0x922E94
    }
    Push(c, 0x764918AEu);  // 001B13AF push 0x764918AE
    c.ecx = c.edi;  // 001B13B4 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001B13BB);  // 001B13B6 call 0x0011DB70
    c.ebx = c.eax;  // 001B13BB mov ebx, eax
    if (c.ebx == 0) {  // 001B13BF jnz 0x001B13D5
        c.eax = R32(0x922EB4u);  // 001B13C1 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001B13C6 push eax
        Push(c, 0x764918AEu);  // 001B13C7 push 0x764918AE
        c.ecx = c.edi;  // 001B13CC mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001B13D3);  // 001B13CE call 0x0011EA10
        c.ebx = c.eax;  // 001B13D3 mov ebx, eax
    }
    Push(c, c.esi);  // 001B13D5 push esi
    CallAt(c, 0x0011DB20, 0x001B13DB);  // 001B13D6 call 0x0011DB20
    c.edi = c.eax;  // 001B13DB mov edi, eax
    c.esp = c.esp + 0x4u;  // 001B13DD add esp, 0x04
    if (c.edi == 0) {  // 001B13E2 jnz 0x001B13E9
        c.edi = 0x922E94u;  // 001B13E4 mov edi, 0x922E94
    }
    Push(c, 0x7BC62F6Eu);  // 001B13E9 push 0x7BC62F6E
    c.ecx = c.edi;  // 001B13EE mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001B13F5);  // 001B13F0 call 0x0011DB70
    if (c.eax == 0) {  // 001B13F7 jnz 0x001B140B
        c.eax = R32(0x922EB4u);  // 001B13F9 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001B13FE push eax
        Push(c, 0x7BC62F6Eu);  // 001B13FF push 0x7BC62F6E
        c.ecx = c.edi;  // 001B1404 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001B140B);  // 001B1406 call 0x0011EA10
    }
    c.edx = R32(c.ebx);  // 001B140B mov edx, [ebx]
    Push(c, 0x7B4E7F7u);  // 001B140D push 0x7B4E7F7
    Push(c, c.esi);  // 001B1412 push esi
    W32(c.eax, c.edx);  // 001B1413 mov [eax], edx
    CallAt(c, R32(0x922188u), 0x001B141B);  // 001B1415 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 001B141B add esp, 0x08
    Push(c, 0x83AC50u);  // 001B141E push 0x83AC50
    c.ecx = c.esp + 0x24u;  // 001B1423 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x001B142C);  // 001B1427 call 0x0011EB50
    c.eax = c.esp + 0x20u;  // 001B142C lea eax, [esp+0x20]
    Push(c, c.eax);  // 001B1430 push eax
    Push(c, c.esi);  // 001B1431 push esi
    W32(c.esp + 0x20u, 0x0u);  // 001B1432 mov dword ptr [esp+0x20], 0x00
    CallAt(c, R32(0x922738u), 0x001B1440);  // 001B143A call [0x00922738]
    c.edi = c.edi | 0xFFFFFFFFu;  // 001B1440 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 001B1443 add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 001B1446 lea ecx, [esp+0x20]
    W32(c.esp + 0x18u, c.edi);  // 001B144A mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x001B1453);  // 001B144E call 0x0011D640
    Push(c, 0x83BB08u);  // 001B1453 push 0x83BB08
    c.ecx = c.esp + 0x24u;  // 001B1458 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x001B1461);  // 001B145C call 0x0011EB50
    c.ecx = c.esp + 0x20u;  // 001B1461 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 001B1465 push ecx
    Push(c, c.esi);  // 001B1466 push esi
    W32(c.esp + 0x20u, 0x1u);  // 001B1467 mov dword ptr [esp+0x20], 0x01
    CallAt(c, R32(0x922738u), 0x001B1475);  // 001B146F call [0x00922738]
    c.esp = c.esp + 0x8u;  // 001B1475 add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 001B1478 lea ecx, [esp+0x20]
    W32(c.esp + 0x18u, c.edi);  // 001B147C mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x001B1485);  // 001B1480 call 0x0011D640
    c.edx = R32(0x8CD7DCu);  // 001B1485 mov edx, [0x008CD7DC]
    c.eax = R32(0x8CDA70u);  // 001B148B mov eax, [0x008CDA70]
    Push(c, 0x1u);  // 001B1490 push 0x01
    Push(c, 0x3F800000u);  // 001B1492 push 0x3F800000
    Push(c, 0x3DCCCCCDu);  // 001B1497 push 0x3DCCCCCD
    Push(c, 0x3F800000u);  // 001B149C push 0x3F800000
    Push(c, c.edx);  // 001B14A1 push edx
    Push(c, c.eax);  // 001B14A2 push eax
    Push(c, 0xAA613677u);  // 001B14A3 push 0xAA613677
    Push(c, c.esi);  // 001B14A8 push esi
    CallAt(c, R32(0x9225E4u), 0x001B14AF);  // 001B14A9 call [0x009225E4]
    c.esp = c.esp + 0x1Cu;  // 001B14AF add esp, 0x1C
    c.ecx = c.esp;  // 001B14B2 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 001B14B4 mov [esp+0x24], esp
    Push(c, 0x922E90u);  // 001B14B8 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x001B14C2);  // 001B14BD call 0x0011D5E0
    Push(c, 0x0u);  // 001B14C2 push 0x00
    c.eax = 0xAA613677u;  // 001B14C4 mov eax, 0xAA613677
    Push(c, c.eax);  // 001B14C9 push eax
    Push(c, c.ecx);  // 001B14CA push ecx
    c.eax = c.esp;  // 001B14CB mov eax, esp
    c.ecx = c.esp + 0x30u;  // 001B14CD lea ecx, [esp+0x30]
    W32(c.esp + 0x1Cu, c.esp);  // 001B14D1 mov [esp+0x1C], esp
    Push(c, c.ecx);  // 001B14D5 push ecx
    W32(c.eax, c.esi);  // 001B14D6 mov [eax], esi
    CallAt(c, 0x001ADA20, 0x001B14DD);  // 001B14D8 call 0x001ADA20
    c.esp = c.esp + 0x14u;  // 001B14DD add esp, 0x14
    c.ecx = c.esp + 0x20u;  // 001B14E0 lea ecx, [esp+0x20]
    CallAt(c, 0x0011D640, 0x001B14E9);  // 001B14E4 call 0x0011D640
    Push(c, 0x83AD10u);  // 001B14E9 push 0x83AD10
    c.ecx = c.esp + 0x24u;  // 001B14EE lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x001B14F7);  // 001B14F2 call 0x0011EB50
    c.edx = c.esp + 0x20u;  // 001B14F7 lea edx, [esp+0x20]
    Push(c, c.edx);  // 001B14FB push edx
    Push(c, c.esi);  // 001B14FC push esi
    W32(c.esp + 0x20u, 0x2u);  // 001B14FD mov dword ptr [esp+0x20], 0x02
    CallAt(c, R32(0x922738u), 0x001B150B);  // 001B1505 call [0x00922738]
    c.esp = c.esp + 0x8u;  // 001B150B add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 001B150E lea ecx, [esp+0x20]
    W32(c.esp + 0x18u, c.edi);  // 001B1512 mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x001B151B);  // 001B1516 call 0x0011D640
    Push(c, c.esi);  // 001B151B push esi
    CallAt(c, 0x0011DB20, 0x001B1521);  // 001B151C call 0x0011DB20
    c.edi = c.eax;  // 001B1521 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001B1523 add esp, 0x04
    if (c.edi == 0) {  // 001B1528 jnz 0x001B152F
        c.edi = 0x922E94u;  // 001B152A mov edi, 0x922E94
    }
    Push(c, 0xCA29C7Fu);  // 001B152F push 0xCA29C7F
    c.ecx = c.edi;  // 001B1534 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001B153B);  // 001B1536 call 0x0011DB70
    c.ebx = c.eax;  // 001B153B mov ebx, eax
    if (c.ebx == 0) {  // 001B153F jnz 0x001B1555
        c.eax = R32(0x922EB4u);  // 001B1541 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001B1546 push eax
        Push(c, 0xCA29C7Fu);  // 001B1547 push 0xCA29C7F
        c.ecx = c.edi;  // 001B154C mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001B1553);  // 001B154E call 0x0011EA10
        c.ebx = c.eax;  // 001B1553 mov ebx, eax
    }
    Push(c, c.esi);  // 001B1555 push esi
    CallAt(c, 0x0011DB20, 0x001B155B);  // 001B1556 call 0x0011DB20
    c.edi = c.eax;  // 001B155B mov edi, eax
    c.esp = c.esp + 0x4u;  // 001B155D add esp, 0x04
    if (c.edi == 0) {  // 001B1562 jnz 0x001B1569
        c.edi = 0x922E94u;  // 001B1564 mov edi, 0x922E94
    }
    Push(c, 0xCCEE5C1u);  // 001B1569 push 0xCCEE5C1
    c.ecx = c.edi;  // 001B156E mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001B1575);  // 001B1570 call 0x0011DB70
    if (c.eax == 0) {  // 001B1577 jnz 0x001B158B
        c.eax = R32(0x922EB4u);  // 001B1579 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001B157E push eax
        Push(c, 0xCCEE5C1u);  // 001B157F push 0xCCEE5C1
        c.ecx = c.edi;  // 001B1584 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001B158B);  // 001B1586 call 0x0011EA10
    }
    c.ecx = R32(c.ebx);  // 001B158B mov ecx, [ebx]
    Push(c, c.esi);  // 001B158D push esi
    W32(c.eax, c.ecx);  // 001B158E mov [eax], ecx
    CallAt(c, 0x0011DB20, 0x001B1595);  // 001B1590 call 0x0011DB20
    c.edi = c.eax;  // 001B1595 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001B1597 add esp, 0x04
    if (c.edi == 0) {  // 001B159C jnz 0x001B15A3
        c.edi = 0x922E94u;  // 001B159E mov edi, 0x922E94
    }
    Push(c, 0x7BC62F6Eu);  // 001B15A3 push 0x7BC62F6E
    c.ecx = c.edi;  // 001B15A8 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001B15AF);  // 001B15AA call 0x0011DB70
    c.ebx = c.eax;  // 001B15AF mov ebx, eax
    if (c.ebx == 0) {  // 001B15B3 jnz 0x001B15C9
        c.eax = R32(0x922EB4u);  // 001B15B5 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001B15BA push eax
        Push(c, 0x7BC62F6Eu);  // 001B15BB push 0x7BC62F6E
        c.ecx = c.edi;  // 001B15C0 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001B15C7);  // 001B15C2 call 0x0011EA10
        c.ebx = c.eax;  // 001B15C7 mov ebx, eax
    }
    Push(c, c.esi);  // 001B15C9 push esi
    CallAt(c, 0x0011DB20, 0x001B15CF);  // 001B15CA call 0x0011DB20
    c.edi = c.eax;  // 001B15CF mov edi, eax
    c.esp = c.esp + 0x4u;  // 001B15D1 add esp, 0x04
    if (c.edi == 0) {  // 001B15D6 jnz 0x001B15DD
        c.edi = 0x922E94u;  // 001B15D8 mov edi, 0x922E94
    }
    Push(c, 0x764918AEu);  // 001B15DD push 0x764918AE
    c.ecx = c.edi;  // 001B15E2 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001B15E9);  // 001B15E4 call 0x0011DB70
    if (c.eax == 0) {  // 001B15EB jnz 0x001B15FF
        c.eax = R32(0x922EB4u);  // 001B15ED mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001B15F2 push eax
        Push(c, 0x764918AEu);  // 001B15F3 push 0x764918AE
        c.ecx = c.edi;  // 001B15F8 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001B15FF);  // 001B15FA call 0x0011EA10
    }
    c.edx = R32(c.ebx);  // 001B15FF mov edx, [ebx]
    Push(c, c.esi);  // 001B1601 push esi
    W32(c.eax, c.edx);  // 001B1602 mov [eax], edx
    CallAt(c, 0x0011DB20, 0x001B1609);  // 001B1604 call 0x0011DB20
    c.edi = c.eax;  // 001B1609 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001B160B add esp, 0x04
    if (c.edi == 0) {  // 001B1610 jnz 0x001B1617
        c.edi = 0x922E94u;  // 001B1612 mov edi, 0x922E94
    }
    Push(c, 0x682EA6E9u);  // 001B1617 push 0x682EA6E9
    c.ecx = c.edi;  // 001B161C mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001B1623);  // 001B161E call 0x0011DB70
    if (c.eax == 0) {  // 001B1625 jnz 0x001B1634
        Push(c, c.eax);  // 001B1627 push eax
        Push(c, 0x682EA6E9u);  // 001B1628 push 0x682EA6E9
        c.ecx = c.edi;  // 001B162D mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001B1634);  // 001B162F call 0x0011EA10
    }
    c.ecx = R32(0x8CD7DCu);  // 001B1634 mov ecx, [0x008CD7DC]
    c.eax = R32(c.eax);  // 001B163A mov eax, [eax]
    Push(c, 0x1u);  // 001B163C push 0x01
    Push(c, 0x3F800000u);  // 001B163E push 0x3F800000
    Push(c, 0x3DCCCCCDu);  // 001B1643 push 0x3DCCCCCD
    Push(c, 0x3F800000u);  // 001B1648 push 0x3F800000
    Push(c, c.ecx);  // 001B164D push ecx
    Push(c, c.eax);  // 001B164E push eax
    Push(c, c.esi);  // 001B164F push esi
    CallAt(c, R32(0x9225C8u), 0x001B1656);  // 001B1650 call [0x009225C8]
    c.esp = c.esp + 0x1Cu;  // 001B1656 add esp, 0x1C
    c.edx = c.esp + 0x20u;  // 001B1659 lea edx, [esp+0x20]
    Push(c, c.edx);  // 001B165D push edx
    Push(c, c.ecx);  // 001B165E push ecx
    c.eax = c.esp;  // 001B165F mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 001B1661 mov [esp+0x14], esp
    Push(c, 0x183F50u);  // 001B1665 push 0x183F50
    Push(c, 0x0u);  // 001B166A push 0x00
    Push(c, 0x0u);  // 001B166C push 0x00
    Push(c, 0x0u);  // 001B166E push 0x00
    Push(c, 0x0u);  // 001B1670 push 0x00
    W32(c.esp + 0x3Cu, 0x19791439u);  // 001B1672 mov dword ptr [esp+0x3C], 0x19791439
    W32(c.eax, c.esi);  // 001B167A mov [eax], esi
    CallAt(c, 0x004B08E0, 0x001B1681);  // 001B167C call 0x004B08E0
    c.ecx = R32(c.esp + 0x2Cu);  // 001B1681 mov ecx, [esp+0x2C]
    c.esp = c.esp + 0x1Cu;  // 001B1685 add esp, 0x1C
    c.edi = Pop(c);  // 001B1688 pop edi
    c.esi = Pop(c);  // 001B1689 pop esi
    W32(c.fs_base, c.ecx);  // 001B168A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 001B1691 pop ebx
    c.esp = c.esp + 0x10u;  // 001B1692 add esp, 0x10
    return Ret(c);  // 001B1695 ret
}

// BroScr_StukaShotDown (00143020): (ent): its fx fields set (0x458da0, ScriptString_SetText 0x11dd20): 0x22282ca0
// plane_explode_ground_a, 0x1cc418a4 smk_trail_thick_lg_black_a, 0xe6f61fa7 plane_damaged_a, 0xe6f61fa4
// fire_trail_thick_lg_black_a, and its model field 0xd6eafad9 xmodel/vehicle_plane_stuka_shot; 0x4b1590 and 0x131ad0
// run, explo_metal_rand played (0x9221dc), thread 0x13a680 started (an AeThreadFunctor1 0x7f5ba0 from 0x922928,
// 0x92216c); a script_origin spawned (0x922444) at the entity's position (0x922b20) and kept in field 0x5553515d; the
// fx linked to tag_engine_left (0x9224f4) with that origin, thread 0x131720 started; then the model
// xmodel/vehicle_plane_stuka_d given (0x922548) when the int field 0xc6c08c3f is unset (0x18f790) or is 4 or 5
// (0x18f750), else the model of field 0xd6eafad9; a wait of 0.7 (0x11e4f0)
void BroScr_StukaShotDown(X86Context& c) {
    c.eax = R32(c.fs_base);  // 00143020 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00143026 push 0xFFFFFFFF
    Push(c, 0x36C69Eu);  // 00143028 push 0x36C69E
    Push(c, c.eax);  // 0014302D push eax
    W32(c.fs_base, c.esp);  // 0014302E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 00143035 sub esp, 0x1C
    Push(c, c.ebp);  // 00143038 push ebp
    Push(c, c.esi);  // 00143039 push esi
    c.esi = R32(c.esp + 0x34u);  // 0014303A mov esi, [esp+0x34]
    Push(c, c.edi);  // 0014303E push edi
    Push(c, 0x7F5DF4u);  // 0014303F push 0x7F5DF4
    Push(c, c.esi);  // 00143044 push esi
    CallAt(c, 0x0011DB20, 0x0014304A);  // 00143045 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0014304A add esp, 0x04
    if (c.eax == 0) {  // 0014304F jnz 0x00143056
        c.eax = 0x922E94u;  // 00143051 mov eax, 0x922E94
    }
    Push(c, 0x22282CA0u);  // 00143056 push 0x22282CA0
    c.ecx = c.eax;  // 0014305B mov ecx, eax
    CallAt(c, 0x00458DA0, 0x00143062);  // 0014305D call 0x00458DA0
    c.ecx = c.eax;  // 00143062 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00143069);  // 00143064 call 0x0011DD20
    Push(c, 0x7FCF04u);  // 00143069 push 0x7FCF04
    Push(c, c.esi);  // 0014306E push esi
    CallAt(c, 0x0011DB20, 0x00143074);  // 0014306F call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00143074 add esp, 0x04
    if (c.eax == 0) {  // 00143079 jnz 0x00143080
        c.eax = 0x922E94u;  // 0014307B mov eax, 0x922E94
    }
    Push(c, 0x1CC418A4u);  // 00143080 push 0x1CC418A4
    c.ecx = c.eax;  // 00143085 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x0014308C);  // 00143087 call 0x00458DA0
    c.ecx = c.eax;  // 0014308C mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00143093);  // 0014308E call 0x0011DD20
    Push(c, 0x824A28u);  // 00143093 push 0x824A28
    Push(c, c.esi);  // 00143098 push esi
    CallAt(c, 0x0011DB20, 0x0014309E);  // 00143099 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0014309E add esp, 0x04
    if (c.eax == 0) {  // 001430A3 jnz 0x001430AA
        c.eax = 0x922E94u;  // 001430A5 mov eax, 0x922E94
    }
    Push(c, 0xE6F61FA7u);  // 001430AA push 0xE6F61FA7
    c.ecx = c.eax;  // 001430AF mov ecx, eax
    CallAt(c, 0x00458DA0, 0x001430B6);  // 001430B1 call 0x00458DA0
    c.ecx = c.eax;  // 001430B6 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x001430BD);  // 001430B8 call 0x0011DD20
    Push(c, 0x824A0Cu);  // 001430BD push 0x824A0C
    Push(c, c.esi);  // 001430C2 push esi
    CallAt(c, 0x0011DB20, 0x001430C8);  // 001430C3 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001430C8 add esp, 0x04
    if (c.eax == 0) {  // 001430CD jnz 0x001430D4
        c.eax = 0x922E94u;  // 001430CF mov eax, 0x922E94
    }
    Push(c, 0xE6F61FA4u);  // 001430D4 push 0xE6F61FA4
    c.ecx = c.eax;  // 001430D9 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x001430E0);  // 001430DB call 0x00458DA0
    c.ecx = c.eax;  // 001430E0 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x001430E7);  // 001430E2 call 0x0011DD20
    Push(c, 0x8249ECu);  // 001430E7 push 0x8249EC
    Push(c, c.esi);  // 001430EC push esi
    W32(c.esp + 0x40u, 0x0u);  // 001430ED mov dword ptr [esp+0x40], 0x00
    CallAt(c, 0x0011DB20, 0x001430FA);  // 001430F5 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001430FA add esp, 0x04
    if (c.eax == 0) {  // 001430FF jnz 0x00143106
        c.eax = 0x922E94u;  // 00143101 mov eax, 0x922E94
    }
    Push(c, 0xD6EAFAD9u);  // 00143106 push 0xD6EAFAD9
    c.ecx = c.eax;  // 0014310B mov ecx, eax
    CallAt(c, 0x00458DA0, 0x00143112);  // 0014310D call 0x00458DA0
    c.ecx = c.eax;  // 00143112 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00143119);  // 00143114 call 0x0011DD20
    c.ecx = c.esp + 0x38u;  // 00143119 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 0014311D push ecx
    c.eax = 0x6730AE8u;  // 0014311E mov eax, 0x6730AE8
    Push(c, c.eax);  // 00143123 push eax
    Push(c, c.ecx);  // 00143124 push ecx
    c.eax = c.esp;  // 00143125 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00143127 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 0014312B mov [eax], esi
    CallAt(c, 0x004B1590, 0x00143132);  // 0014312D call 0x004B1590
    c.esp = c.esp + 0x8u;  // 00143132 add esp, 0x08
    c.eax = c.esp;  // 00143135 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 00143137 mov [esp+0x3C], esp
    W32(c.eax, c.esi);  // 0014313B mov [eax], esi
    CallAt(c, 0x00131AD0, 0x00143142);  // 0014313D call 0x00131AD0
    c.esp = c.esp + 0x4u;  // 00143142 add esp, 0x04
    Push(c, 0x8007A8u);  // 00143145 push 0x8007A8
    c.ecx = c.esp + 0x3Cu;  // 0014314A lea ecx, [esp+0x3C]
    CallAt(c, 0x0011EB50, 0x00143153);  // 0014314E call 0x0011EB50
    Push(c, 0x0u);  // 00143153 push 0x00
    Push(c, 0x0u);  // 00143155 push 0x00
    Push(c, 0x0u);  // 00143157 push 0x00
    c.edx = c.esp + 0x44u;  // 00143159 lea edx, [esp+0x44]
    Push(c, c.edx);  // 0014315D push edx
    Push(c, c.esi);  // 0014315E push esi
    W32(c.esp + 0x44u, 0x0u);  // 0014315F mov dword ptr [esp+0x44], 0x00
    CallAt(c, R32(0x9221DCu), 0x0014316D);  // 00143167 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0014316D add esp, 0x14
    c.ecx = c.esp + 0x38u;  // 00143170 lea ecx, [esp+0x38]
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 00143174 mov dword ptr [esp+0x30], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00143181);  // 0014317C call 0x0011D640
    Push(c, 0xCu);  // 00143181 push 0x0C
    CallAt(c, R32(0x922928u), 0x00143189);  // 00143183 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00143189 add esp, 0x04
    if (c.eax != 0) {  // 0014318E jz 0x001431A2
        W32(c.eax, 0x7F5BA0u);  // 00143190 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x13A680u);  // 00143196 mov dword ptr [eax+0x04], 0x13A680
        W32(c.eax + 0x8u, c.esi);  // 0014319D mov [eax+0x08], esi
        goto loc_001431A4;  // 001431A0 jmp 0x001431A4
    }
    c.eax = 0u;  // 001431A2 xor eax, eax
loc_001431A4:
    Push(c, 0x0u);  // 001431A4 push 0x00
    Push(c, c.eax);  // 001431A6 push eax
    Push(c, c.esi);  // 001431A7 push esi
    Push(c, 0x0u);  // 001431A8 push 0x00
    Push(c, 0x0u);  // 001431AA push 0x00
    Push(c, 0x0u);  // 001431AC push 0x00
    CallAt(c, R32(0x92216Cu), 0x001431B4);  // 001431AE call [0x0092216C]
    c.eax = c.esp + 0x34u;  // 001431B4 lea eax, [esp+0x34]
    Push(c, c.esi);  // 001431B8 push esi
    Push(c, c.eax);  // 001431B9 push eax
    CallAt(c, R32(0x922B20u), 0x001431C0);  // 001431BA call [0x00922B20]
    c.ecx = R32(c.eax);  // 001431C0 mov ecx, [eax]
    W32(c.esp + 0x30u, c.ecx);  // 001431C2 mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x4u);  // 001431C6 mov edx, [eax+0x04]
    Push(c, 0x44834000u);  // 001431C9 push 0x44834000
    c.ecx = c.esp + 0x34u;  // 001431CE lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 001431D2 push ecx
    W32(c.esp + 0x3Cu, c.edx);  // 001431D3 mov [esp+0x3C], edx
    c.eax = R32(c.eax + 0x8u);  // 001431D7 mov eax, [eax+0x08]
    Push(c, 0x40400000u);  // 001431DA push 0x40400000
    Push(c, 0x3E800000u);  // 001431DF push 0x3E800000
    W32(c.esp + 0x48u, c.eax);  // 001431E4 mov [esp+0x48], eax
    CallAt(c, R32(0x922444u), 0x001431EE);  // 001431E8 call [0x00922444]
    c.esp = c.esp + 0x30u;  // 001431EE add esp, 0x30
    Push(c, 0x83AB88u);  // 001431F1 push 0x83AB88
    c.ecx = c.esp + 0x3Cu;  // 001431F6 lea ecx, [esp+0x3C]
    CallAt(c, 0x0011EB50, 0x001431FF);  // 001431FA call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 001431FF xorps xmm0, xmm0
    Push(c, 0x0u);  // 00143202 push 0x00
    c.edx = c.esp + 0x14u;  // 00143204 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00143208 push edx
    c.eax = c.esp + 0x40u;  // 00143209 lea eax, [esp+0x40]
    Push(c, c.eax);  // 0014320D push eax
    W32(c.esp + 0x3Cu, 0x1u);  // 0014320E mov dword ptr [esp+0x3C], 0x01
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00143216 movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0014321C movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00143222 movss [esp+0x24], xmm0
    CallAt(c, R32(0x9222F0u), 0x0014322E);  // 00143228 call [0x009222F0]
    Push(c, c.esi);  // 0014322E push esi
    c.ebp = c.eax;  // 0014322F mov ebp, eax
    CallAt(c, 0x0011DB20, 0x00143236);  // 00143231 call 0x0011DB20
    c.edi = c.eax;  // 00143236 mov edi, eax
    c.esp = c.esp + 0x10u;  // 00143238 add esp, 0x10
    if (c.edi == 0) {  // 0014323D jnz 0x00143244
        c.edi = 0x922E94u;  // 0014323F mov edi, 0x922E94
    }
    Push(c, 0x5553515Du);  // 00143244 push 0x5553515D
    c.ecx = c.edi;  // 00143249 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00143250);  // 0014324B call 0x0011DB70
    if (c.eax == 0) {  // 00143252 jnz 0x00143261
        Push(c, c.eax);  // 00143254 push eax
        Push(c, 0x5553515Du);  // 00143255 push 0x5553515D
        c.ecx = c.edi;  // 0014325A mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00143261);  // 0014325C call 0x0011EA10
    }
    W32(c.eax, c.ebp);  // 00143261 mov [eax], ebp
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 00143263 or ebp, 0xFFFFFFFF
    c.ecx = c.esp + 0x38u;  // 00143266 lea ecx, [esp+0x38]
    W32(c.esp + 0x30u, c.ebp);  // 0014326A mov [esp+0x30], ebp
    CallAt(c, 0x0011D640, 0x00143273);  // 0014326E call 0x0011D640
    Push(c, 0x8249DCu);  // 00143273 push 0x8249DC
    c.ecx = c.esp + 0x3Cu;  // 00143278 lea ecx, [esp+0x3C]
    CallAt(c, 0x0011EB50, 0x00143281);  // 0014327C call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 00143281 xorps xmm0, xmm0
    Push(c, c.esi);  // 00143284 push esi
    W32(c.esp + 0x34u, 0x2u);  // 00143285 mov dword ptr [esp+0x34], 0x02
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0014328D movss [esp+0x14], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00143293 movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00143299 movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0014329F movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 001432A5 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 001432AB movss [esp+0x28], xmm0
    CallAt(c, 0x0011DB20, 0x001432B6);  // 001432B1 call 0x0011DB20
    c.edi = c.eax;  // 001432B6 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001432B8 add esp, 0x04
    if (c.edi == 0) {  // 001432BD jnz 0x001432C4
        c.edi = 0x922E94u;  // 001432BF mov edi, 0x922E94
    }
    Push(c, 0x5553515Du);  // 001432C4 push 0x5553515D
    c.ecx = c.edi;  // 001432C9 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001432D0);  // 001432CB call 0x0011DB70
    if (c.eax == 0) {  // 001432D2 jnz 0x001432E1
        Push(c, c.eax);  // 001432D4 push eax
        Push(c, 0x5553515Du);  // 001432D5 push 0x5553515D
        c.ecx = c.edi;  // 001432DA mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001432E1);  // 001432DC call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 001432E1 mov eax, [eax]
    Push(c, 0x0u);  // 001432E3 push 0x00
    c.ecx = c.esp + 0x14u;  // 001432E5 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 001432E9 push ecx
    c.edx = c.esp + 0x24u;  // 001432EA lea edx, [esp+0x24]
    Push(c, c.edx);  // 001432EE push edx
    c.ecx = c.esp + 0x44u;  // 001432EF lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 001432F3 push ecx
    Push(c, c.esi);  // 001432F4 push esi
    Push(c, c.eax);  // 001432F5 push eax
    CallAt(c, R32(0x9224F4u), 0x001432FC);  // 001432F6 call [0x009224F4]
    c.esp = c.esp + 0x18u;  // 001432FC add esp, 0x18
    c.ecx = c.esp + 0x38u;  // 001432FF lea ecx, [esp+0x38]
    W32(c.esp + 0x30u, c.ebp);  // 00143303 mov [esp+0x30], ebp
    CallAt(c, 0x0011D640, 0x0014330C);  // 00143307 call 0x0011D640
    Push(c, 0xCu);  // 0014330C push 0x0C
    CallAt(c, R32(0x922928u), 0x00143314);  // 0014330E call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00143314 add esp, 0x04
    if (c.eax != 0) {  // 00143319 jz 0x0014332D
        W32(c.eax, 0x7F5BA0u);  // 0014331B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x131720u);  // 00143321 mov dword ptr [eax+0x04], 0x131720
        W32(c.eax + 0x8u, c.esi);  // 00143328 mov [eax+0x08], esi
        goto loc_0014332F;  // 0014332B jmp 0x0014332F
    }
    c.eax = 0u;  // 0014332D xor eax, eax
loc_0014332F:
    Push(c, 0x0u);  // 0014332F push 0x00
    Push(c, c.eax);  // 00143331 push eax
    Push(c, c.esi);  // 00143332 push esi
    Push(c, 0x0u);  // 00143333 push 0x00
    Push(c, 0x0u);  // 00143335 push 0x00
    Push(c, 0x0u);  // 00143337 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0014333F);  // 00143339 call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 0014333F add esp, 0x14
    W32(c.esp + 0x3Cu, c.esp);  // 00143342 mov [esp+0x3C], esp
    c.eax = c.esp;  // 00143346 mov eax, esp
    c.edx = c.esp + 0x3Cu;  // 00143348 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 0014334C push edx
    W32(c.eax, c.esi);  // 0014334D mov [eax], esi
    CallAt(c, 0x0018F790, 0x00143354);  // 0014334F call 0x0018F790
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00143354 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 00143356 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) {  // 0014335B jnz 0x0014337C
        Push(c, 0x8249BCu);  // 0014335D push 0x8249BC
        c.ecx = c.esp + 0x3Cu;  // 00143362 lea ecx, [esp+0x3C]
        CallAt(c, 0x0011EB50, 0x0014336B);  // 00143366 call 0x0011EB50
        Push(c, 0x0u);  // 0014336B push 0x00
        c.eax = c.esp + 0x3Cu;  // 0014336D lea eax, [esp+0x3C]
        W32(c.esp + 0x34u, 0x3u);  // 00143371 mov dword ptr [esp+0x34], 0x03
        Push(c, c.eax);  // 00143379 push eax
        goto loc_001433F6;  // 0014337A jmp 0x001433F6
    }
    Push(c, c.ecx);  // 0014337C push ecx
    c.eax = c.esp;  // 0014337D mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 0014337F mov [esp+0x3C], esp
    W32(c.eax, c.esi);  // 00143383 mov [eax], esi
    CallAt(c, 0x0018F750, 0x0014338A);  // 00143385 call 0x0018F750
    c.ecx = R32(c.eax);  // 0014338A mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 0014338C add esp, 0x04
    if (c.ecx == 0x4u) goto loc_001433D9;  // 00143392 jz 0x001433D9
    Push(c, c.ecx);  // 00143394 push ecx
    c.eax = c.esp;  // 00143395 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 00143397 mov [esp+0x3C], esp
    W32(c.eax, c.esi);  // 0014339B mov [eax], esi
    CallAt(c, 0x0018F750, 0x001433A2);  // 0014339D call 0x0018F750
    c.ecx = R32(c.eax);  // 001433A2 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 001433A4 add esp, 0x04
    if (c.ecx == 0x5u) goto loc_001433D9;  // 001433AA jz 0x001433D9
    Push(c, c.esi);  // 001433AC push esi
    CallAt(c, 0x0011DB20, 0x001433B2);  // 001433AD call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001433B2 add esp, 0x04
    if (c.eax == 0) {  // 001433B7 jnz 0x001433BE
        c.eax = 0x922E94u;  // 001433B9 mov eax, 0x922E94
    }
    Push(c, 0xD6EAFAD9u);  // 001433BE push 0xD6EAFAD9
    c.ecx = c.eax;  // 001433C3 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x001433CA);  // 001433C5 call 0x00458DA0
    Push(c, 0x0u);  // 001433CA push 0x00
    Push(c, c.eax);  // 001433CC push eax
    Push(c, c.esi);  // 001433CD push esi
    CallAt(c, R32(0x922548u), 0x001433D4);  // 001433CE call [0x00922548]
    c.esp = c.esp + 0xCu;  // 001433D4 add esp, 0x0C
    goto loc_0014340D;  // 001433D7 jmp 0x0014340D
loc_001433D9:
    Push(c, 0x8249BCu);  // 001433D9 push 0x8249BC
    c.ecx = c.esp + 0x3Cu;  // 001433DE lea ecx, [esp+0x3C]
    CallAt(c, 0x0011EB50, 0x001433E7);  // 001433E2 call 0x0011EB50
    Push(c, 0x0u);  // 001433E7 push 0x00
    c.ecx = c.esp + 0x3Cu;  // 001433E9 lea ecx, [esp+0x3C]
    W32(c.esp + 0x34u, 0x4u);  // 001433ED mov dword ptr [esp+0x34], 0x04
    Push(c, c.ecx);  // 001433F5 push ecx
loc_001433F6:
    Push(c, c.esi);  // 001433F6 push esi
    CallAt(c, R32(0x922548u), 0x001433FD);  // 001433F7 call [0x00922548]
    c.ecx = c.esp + 0x44u;  // 001433FD lea ecx, [esp+0x44]
    c.esp = c.esp + 0xCu;  // 00143401 add esp, 0x0C
    W32(c.esp + 0x30u, c.ebp);  // 00143404 mov [esp+0x30], ebp
    CallAt(c, 0x0011D640, 0x0014340D);  // 00143408 call 0x0011D640
loc_0014340D:
    Push(c, 0x3F333333u);  // 0014340D push 0x3F333333
    CallAt(c, 0x0011E4F0, 0x00143417);  // 00143412 call 0x0011E4F0
    c.ecx = R32(c.esp + 0x2Cu);  // 00143417 mov ecx, [esp+0x2C]
    c.esp = c.esp + 0x4u;  // 0014341B add esp, 0x04
    c.edi = Pop(c);  // 0014341E pop edi
    c.esi = Pop(c);  // 0014341F pop esi
    W32(c.fs_base, c.ecx);  // 00143420 mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 00143427 pop ebp
    c.esp = c.esp + 0x28u;  // 00143428 add esp, 0x28
    return Ret(c);  // 0014342B ret
}

// BroScr_P47ShotDown (00143460): (ent): its fx fields set (0x458da0, ScriptString_SetText 0x11dd20): 0x22282ca0
// plane_explode_ground_a, 0x1cc418a4 smk_trail_thick_lg_black_a, 0xe6f61fa7 plane_damaged_a, 0xe6f61fa4
// fire_trail_thick_lg_black_a, and its model field 0xd6eafad9 v_p47_d1; 0x4b1590 and 0x132120 run, explo_metal_rand
// played (0x9221dc), thread 0x13a8f0 started (an AeThreadFunctor1 0x7f5ba0 from 0x922928, 0x92216c); a script_origin
// spawned (0x922444) at the entity's position (0x922b20) and kept in field 0x5553515d; the fx linked to
// tag_engine_left (0x9224f4) with that origin, thread 0x131d70 started; then the model v_p47_d1 given (0x922548) when
// the int field 0xc6c08c3f is unset (0x18f790) or is 4 or 5 (0x18f750), else the model of field 0xd6eafad9; a wait of
// 0.7 (0x11e4f0)
void BroScr_P47ShotDown(X86Context& c) {
    c.eax = R32(c.fs_base);  // 00143460 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00143466 push 0xFFFFFFFF
    Push(c, 0x36C6D0u);  // 00143468 push 0x36C6D0
    Push(c, c.eax);  // 0014346D push eax
    W32(c.fs_base, c.esp);  // 0014346E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 00143475 sub esp, 0x1C
    Push(c, c.ebp);  // 00143478 push ebp
    Push(c, c.esi);  // 00143479 push esi
    c.esi = R32(c.esp + 0x34u);  // 0014347A mov esi, [esp+0x34]
    Push(c, c.edi);  // 0014347E push edi
    Push(c, 0x7F5DF4u);  // 0014347F push 0x7F5DF4
    Push(c, c.esi);  // 00143484 push esi
    CallAt(c, 0x0011DB20, 0x0014348A);  // 00143485 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0014348A add esp, 0x04
    if (c.eax == 0) {  // 0014348F jnz 0x00143496
        c.eax = 0x922E94u;  // 00143491 mov eax, 0x922E94
    }
    Push(c, 0x22282CA0u);  // 00143496 push 0x22282CA0
    c.ecx = c.eax;  // 0014349B mov ecx, eax
    CallAt(c, 0x00458DA0, 0x001434A2);  // 0014349D call 0x00458DA0
    c.ecx = c.eax;  // 001434A2 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x001434A9);  // 001434A4 call 0x0011DD20
    Push(c, 0x7FCF04u);  // 001434A9 push 0x7FCF04
    Push(c, c.esi);  // 001434AE push esi
    CallAt(c, 0x0011DB20, 0x001434B4);  // 001434AF call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001434B4 add esp, 0x04
    if (c.eax == 0) {  // 001434B9 jnz 0x001434C0
        c.eax = 0x922E94u;  // 001434BB mov eax, 0x922E94
    }
    Push(c, 0x1CC418A4u);  // 001434C0 push 0x1CC418A4
    c.ecx = c.eax;  // 001434C5 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x001434CC);  // 001434C7 call 0x00458DA0
    c.ecx = c.eax;  // 001434CC mov ecx, eax
    CallAt(c, 0x0011DD20, 0x001434D3);  // 001434CE call 0x0011DD20
    Push(c, 0x824A28u);  // 001434D3 push 0x824A28
    Push(c, c.esi);  // 001434D8 push esi
    CallAt(c, 0x0011DB20, 0x001434DE);  // 001434D9 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001434DE add esp, 0x04
    if (c.eax == 0) {  // 001434E3 jnz 0x001434EA
        c.eax = 0x922E94u;  // 001434E5 mov eax, 0x922E94
    }
    Push(c, 0xE6F61FA7u);  // 001434EA push 0xE6F61FA7
    c.ecx = c.eax;  // 001434EF mov ecx, eax
    CallAt(c, 0x00458DA0, 0x001434F6);  // 001434F1 call 0x00458DA0
    c.ecx = c.eax;  // 001434F6 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x001434FD);  // 001434F8 call 0x0011DD20
    Push(c, 0x824A0Cu);  // 001434FD push 0x824A0C
    Push(c, c.esi);  // 00143502 push esi
    CallAt(c, 0x0011DB20, 0x00143508);  // 00143503 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00143508 add esp, 0x04
    if (c.eax == 0) {  // 0014350D jnz 0x00143514
        c.eax = 0x922E94u;  // 0014350F mov eax, 0x922E94
    }
    Push(c, 0xE6F61FA4u);  // 00143514 push 0xE6F61FA4
    c.ecx = c.eax;  // 00143519 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x00143520);  // 0014351B call 0x00458DA0
    c.ecx = c.eax;  // 00143520 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00143527);  // 00143522 call 0x0011DD20
    Push(c, 0x824A38u);  // 00143527 push 0x824A38
    Push(c, c.esi);  // 0014352C push esi
    W32(c.esp + 0x40u, 0x0u);  // 0014352D mov dword ptr [esp+0x40], 0x00
    CallAt(c, 0x0011DB20, 0x0014353A);  // 00143535 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0014353A add esp, 0x04
    if (c.eax == 0) {  // 0014353F jnz 0x00143546
        c.eax = 0x922E94u;  // 00143541 mov eax, 0x922E94
    }
    Push(c, 0xD6EAFAD9u);  // 00143546 push 0xD6EAFAD9
    c.ecx = c.eax;  // 0014354B mov ecx, eax
    CallAt(c, 0x00458DA0, 0x00143552);  // 0014354D call 0x00458DA0
    c.ecx = c.eax;  // 00143552 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00143559);  // 00143554 call 0x0011DD20
    c.ecx = c.esp + 0x38u;  // 00143559 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 0014355D push ecx
    c.eax = 0x6730AE8u;  // 0014355E mov eax, 0x6730AE8
    Push(c, c.eax);  // 00143563 push eax
    Push(c, c.ecx);  // 00143564 push ecx
    c.eax = c.esp;  // 00143565 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00143567 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 0014356B mov [eax], esi
    CallAt(c, 0x004B1590, 0x00143572);  // 0014356D call 0x004B1590
    c.esp = c.esp + 0x8u;  // 00143572 add esp, 0x08
    c.eax = c.esp;  // 00143575 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 00143577 mov [esp+0x3C], esp
    W32(c.eax, c.esi);  // 0014357B mov [eax], esi
    CallAt(c, 0x00132120, 0x00143582);  // 0014357D call 0x00132120
    c.esp = c.esp + 0x4u;  // 00143582 add esp, 0x04
    Push(c, 0x8007A8u);  // 00143585 push 0x8007A8
    c.ecx = c.esp + 0x3Cu;  // 0014358A lea ecx, [esp+0x3C]
    CallAt(c, 0x0011EB50, 0x00143593);  // 0014358E call 0x0011EB50
    Push(c, 0x0u);  // 00143593 push 0x00
    Push(c, 0x0u);  // 00143595 push 0x00
    Push(c, 0x0u);  // 00143597 push 0x00
    c.edx = c.esp + 0x44u;  // 00143599 lea edx, [esp+0x44]
    Push(c, c.edx);  // 0014359D push edx
    Push(c, c.esi);  // 0014359E push esi
    W32(c.esp + 0x44u, 0x0u);  // 0014359F mov dword ptr [esp+0x44], 0x00
    CallAt(c, R32(0x9221DCu), 0x001435AD);  // 001435A7 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 001435AD add esp, 0x14
    c.ecx = c.esp + 0x38u;  // 001435B0 lea ecx, [esp+0x38]
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 001435B4 mov dword ptr [esp+0x30], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x001435C1);  // 001435BC call 0x0011D640
    Push(c, 0xCu);  // 001435C1 push 0x0C
    CallAt(c, R32(0x922928u), 0x001435C9);  // 001435C3 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 001435C9 add esp, 0x04
    if (c.eax != 0) {  // 001435CE jz 0x001435E2
        W32(c.eax, 0x7F5BA0u);  // 001435D0 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x13A8F0u);  // 001435D6 mov dword ptr [eax+0x04], 0x13A8F0
        W32(c.eax + 0x8u, c.esi);  // 001435DD mov [eax+0x08], esi
        goto loc_001435E4;  // 001435E0 jmp 0x001435E4
    }
    c.eax = 0u;  // 001435E2 xor eax, eax
loc_001435E4:
    Push(c, 0x0u);  // 001435E4 push 0x00
    Push(c, c.eax);  // 001435E6 push eax
    Push(c, c.esi);  // 001435E7 push esi
    Push(c, 0x0u);  // 001435E8 push 0x00
    Push(c, 0x0u);  // 001435EA push 0x00
    Push(c, 0x0u);  // 001435EC push 0x00
    CallAt(c, R32(0x92216Cu), 0x001435F4);  // 001435EE call [0x0092216C]
    c.eax = c.esp + 0x34u;  // 001435F4 lea eax, [esp+0x34]
    Push(c, c.esi);  // 001435F8 push esi
    Push(c, c.eax);  // 001435F9 push eax
    CallAt(c, R32(0x922B20u), 0x00143600);  // 001435FA call [0x00922B20]
    c.ecx = R32(c.eax);  // 00143600 mov ecx, [eax]
    W32(c.esp + 0x30u, c.ecx);  // 00143602 mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x4u);  // 00143606 mov edx, [eax+0x04]
    Push(c, 0x44834000u);  // 00143609 push 0x44834000
    c.ecx = c.esp + 0x34u;  // 0014360E lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 00143612 push ecx
    W32(c.esp + 0x3Cu, c.edx);  // 00143613 mov [esp+0x3C], edx
    c.eax = R32(c.eax + 0x8u);  // 00143617 mov eax, [eax+0x08]
    Push(c, 0x40400000u);  // 0014361A push 0x40400000
    Push(c, 0x3E800000u);  // 0014361F push 0x3E800000
    W32(c.esp + 0x48u, c.eax);  // 00143624 mov [esp+0x48], eax
    CallAt(c, R32(0x922444u), 0x0014362E);  // 00143628 call [0x00922444]
    c.esp = c.esp + 0x30u;  // 0014362E add esp, 0x30
    Push(c, 0x83AB88u);  // 00143631 push 0x83AB88
    c.ecx = c.esp + 0x3Cu;  // 00143636 lea ecx, [esp+0x3C]
    CallAt(c, 0x0011EB50, 0x0014363F);  // 0014363A call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 0014363F xorps xmm0, xmm0
    Push(c, 0x0u);  // 00143642 push 0x00
    c.edx = c.esp + 0x14u;  // 00143644 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00143648 push edx
    c.eax = c.esp + 0x40u;  // 00143649 lea eax, [esp+0x40]
    Push(c, c.eax);  // 0014364D push eax
    W32(c.esp + 0x3Cu, 0x1u);  // 0014364E mov dword ptr [esp+0x3C], 0x01
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00143656 movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0014365C movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00143662 movss [esp+0x24], xmm0
    CallAt(c, R32(0x9222F0u), 0x0014366E);  // 00143668 call [0x009222F0]
    Push(c, c.esi);  // 0014366E push esi
    c.ebp = c.eax;  // 0014366F mov ebp, eax
    CallAt(c, 0x0011DB20, 0x00143676);  // 00143671 call 0x0011DB20
    c.edi = c.eax;  // 00143676 mov edi, eax
    c.esp = c.esp + 0x10u;  // 00143678 add esp, 0x10
    if (c.edi == 0) {  // 0014367D jnz 0x00143684
        c.edi = 0x922E94u;  // 0014367F mov edi, 0x922E94
    }
    Push(c, 0x5553515Du);  // 00143684 push 0x5553515D
    c.ecx = c.edi;  // 00143689 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00143690);  // 0014368B call 0x0011DB70
    if (c.eax == 0) {  // 00143692 jnz 0x001436A1
        Push(c, c.eax);  // 00143694 push eax
        Push(c, 0x5553515Du);  // 00143695 push 0x5553515D
        c.ecx = c.edi;  // 0014369A mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001436A1);  // 0014369C call 0x0011EA10
    }
    W32(c.eax, c.ebp);  // 001436A1 mov [eax], ebp
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 001436A3 or ebp, 0xFFFFFFFF
    c.ecx = c.esp + 0x38u;  // 001436A6 lea ecx, [esp+0x38]
    W32(c.esp + 0x30u, c.ebp);  // 001436AA mov [esp+0x30], ebp
    CallAt(c, 0x0011D640, 0x001436B3);  // 001436AE call 0x0011D640
    Push(c, 0x8249DCu);  // 001436B3 push 0x8249DC
    c.ecx = c.esp + 0x3Cu;  // 001436B8 lea ecx, [esp+0x3C]
    CallAt(c, 0x0011EB50, 0x001436C1);  // 001436BC call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 001436C1 xorps xmm0, xmm0
    Push(c, c.esi);  // 001436C4 push esi
    W32(c.esp + 0x34u, 0x2u);  // 001436C5 mov dword ptr [esp+0x34], 0x02
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 001436CD movss [esp+0x14], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 001436D3 movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 001436D9 movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 001436DF movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 001436E5 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 001436EB movss [esp+0x28], xmm0
    CallAt(c, 0x0011DB20, 0x001436F6);  // 001436F1 call 0x0011DB20
    c.edi = c.eax;  // 001436F6 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001436F8 add esp, 0x04
    if (c.edi == 0) {  // 001436FD jnz 0x00143704
        c.edi = 0x922E94u;  // 001436FF mov edi, 0x922E94
    }
    Push(c, 0x5553515Du);  // 00143704 push 0x5553515D
    c.ecx = c.edi;  // 00143709 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00143710);  // 0014370B call 0x0011DB70
    if (c.eax == 0) {  // 00143712 jnz 0x00143721
        Push(c, c.eax);  // 00143714 push eax
        Push(c, 0x5553515Du);  // 00143715 push 0x5553515D
        c.ecx = c.edi;  // 0014371A mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00143721);  // 0014371C call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 00143721 mov eax, [eax]
    Push(c, 0x0u);  // 00143723 push 0x00
    c.ecx = c.esp + 0x14u;  // 00143725 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00143729 push ecx
    c.edx = c.esp + 0x24u;  // 0014372A lea edx, [esp+0x24]
    Push(c, c.edx);  // 0014372E push edx
    c.ecx = c.esp + 0x44u;  // 0014372F lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 00143733 push ecx
    Push(c, c.esi);  // 00143734 push esi
    Push(c, c.eax);  // 00143735 push eax
    CallAt(c, R32(0x9224F4u), 0x0014373C);  // 00143736 call [0x009224F4]
    c.esp = c.esp + 0x18u;  // 0014373C add esp, 0x18
    c.ecx = c.esp + 0x38u;  // 0014373F lea ecx, [esp+0x38]
    W32(c.esp + 0x30u, c.ebp);  // 00143743 mov [esp+0x30], ebp
    CallAt(c, 0x0011D640, 0x0014374C);  // 00143747 call 0x0011D640
    Push(c, 0xCu);  // 0014374C push 0x0C
    CallAt(c, R32(0x922928u), 0x00143754);  // 0014374E call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00143754 add esp, 0x04
    if (c.eax != 0) {  // 00143759 jz 0x0014376D
        W32(c.eax, 0x7F5BA0u);  // 0014375B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x131D70u);  // 00143761 mov dword ptr [eax+0x04], 0x131D70
        W32(c.eax + 0x8u, c.esi);  // 00143768 mov [eax+0x08], esi
        goto loc_0014376F;  // 0014376B jmp 0x0014376F
    }
    c.eax = 0u;  // 0014376D xor eax, eax
loc_0014376F:
    Push(c, 0x0u);  // 0014376F push 0x00
    Push(c, c.eax);  // 00143771 push eax
    Push(c, c.esi);  // 00143772 push esi
    Push(c, 0x0u);  // 00143773 push 0x00
    Push(c, 0x0u);  // 00143775 push 0x00
    Push(c, 0x0u);  // 00143777 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0014377F);  // 00143779 call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 0014377F add esp, 0x14
    W32(c.esp + 0x3Cu, c.esp);  // 00143782 mov [esp+0x3C], esp
    c.eax = c.esp;  // 00143786 mov eax, esp
    c.edx = c.esp + 0x3Cu;  // 00143788 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 0014378C push edx
    W32(c.eax, c.esi);  // 0014378D mov [eax], esi
    CallAt(c, 0x0018F790, 0x00143794);  // 0014378F call 0x0018F790
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00143794 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 00143796 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) {  // 0014379B jnz 0x001437BC
        Push(c, 0x824A38u);  // 0014379D push 0x824A38
        c.ecx = c.esp + 0x3Cu;  // 001437A2 lea ecx, [esp+0x3C]
        CallAt(c, 0x0011EB50, 0x001437AB);  // 001437A6 call 0x0011EB50
        Push(c, 0x0u);  // 001437AB push 0x00
        c.eax = c.esp + 0x3Cu;  // 001437AD lea eax, [esp+0x3C]
        W32(c.esp + 0x34u, 0x3u);  // 001437B1 mov dword ptr [esp+0x34], 0x03
        Push(c, c.eax);  // 001437B9 push eax
        goto loc_00143836;  // 001437BA jmp 0x00143836
    }
    Push(c, c.ecx);  // 001437BC push ecx
    c.eax = c.esp;  // 001437BD mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 001437BF mov [esp+0x3C], esp
    W32(c.eax, c.esi);  // 001437C3 mov [eax], esi
    CallAt(c, 0x0018F750, 0x001437CA);  // 001437C5 call 0x0018F750
    c.ecx = R32(c.eax);  // 001437CA mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 001437CC add esp, 0x04
    if (c.ecx == 0x4u) goto loc_00143819;  // 001437D2 jz 0x00143819
    Push(c, c.ecx);  // 001437D4 push ecx
    c.eax = c.esp;  // 001437D5 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 001437D7 mov [esp+0x3C], esp
    W32(c.eax, c.esi);  // 001437DB mov [eax], esi
    CallAt(c, 0x0018F750, 0x001437E2);  // 001437DD call 0x0018F750
    c.ecx = R32(c.eax);  // 001437E2 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 001437E4 add esp, 0x04
    if (c.ecx == 0x5u) goto loc_00143819;  // 001437EA jz 0x00143819
    Push(c, c.esi);  // 001437EC push esi
    CallAt(c, 0x0011DB20, 0x001437F2);  // 001437ED call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001437F2 add esp, 0x04
    if (c.eax == 0) {  // 001437F7 jnz 0x001437FE
        c.eax = 0x922E94u;  // 001437F9 mov eax, 0x922E94
    }
    Push(c, 0xD6EAFAD9u);  // 001437FE push 0xD6EAFAD9
    c.ecx = c.eax;  // 00143803 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x0014380A);  // 00143805 call 0x00458DA0
    Push(c, 0x0u);  // 0014380A push 0x00
    Push(c, c.eax);  // 0014380C push eax
    Push(c, c.esi);  // 0014380D push esi
    CallAt(c, R32(0x922548u), 0x00143814);  // 0014380E call [0x00922548]
    c.esp = c.esp + 0xCu;  // 00143814 add esp, 0x0C
    goto loc_0014384D;  // 00143817 jmp 0x0014384D
loc_00143819:
    Push(c, 0x824A38u);  // 00143819 push 0x824A38
    c.ecx = c.esp + 0x3Cu;  // 0014381E lea ecx, [esp+0x3C]
    CallAt(c, 0x0011EB50, 0x00143827);  // 00143822 call 0x0011EB50
    Push(c, 0x0u);  // 00143827 push 0x00
    c.ecx = c.esp + 0x3Cu;  // 00143829 lea ecx, [esp+0x3C]
    W32(c.esp + 0x34u, 0x4u);  // 0014382D mov dword ptr [esp+0x34], 0x04
    Push(c, c.ecx);  // 00143835 push ecx
loc_00143836:
    Push(c, c.esi);  // 00143836 push esi
    CallAt(c, R32(0x922548u), 0x0014383D);  // 00143837 call [0x00922548]
    c.ecx = c.esp + 0x44u;  // 0014383D lea ecx, [esp+0x44]
    c.esp = c.esp + 0xCu;  // 00143841 add esp, 0x0C
    W32(c.esp + 0x30u, c.ebp);  // 00143844 mov [esp+0x30], ebp
    CallAt(c, 0x0011D640, 0x0014384D);  // 00143848 call 0x0011D640
loc_0014384D:
    Push(c, 0x3F333333u);  // 0014384D push 0x3F333333
    CallAt(c, 0x0011E4F0, 0x00143857);  // 00143852 call 0x0011E4F0
    c.ecx = R32(c.esp + 0x2Cu);  // 00143857 mov ecx, [esp+0x2C]
    c.esp = c.esp + 0x4u;  // 0014385B add esp, 0x04
    c.edi = Pop(c);  // 0014385E pop edi
    c.esi = Pop(c);  // 0014385F pop esi
    W32(c.fs_base, c.ecx);  // 00143860 mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 00143867 pop ebp
    c.esp = c.esp + 0x28u;  // 00143868 add esp, 0x28
    return Ret(c);  // 0014386B ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(001315A0) { decomp::BroScr_WaitForever(ctx); }
DECOMP_FUNC(001AF0A0) { decomp::BroScr_NoclipAnim1AF0A0(ctx); }
DECOMP_FUNC(001AF480) { decomp::BroScr_NoclipAnim1AF480(ctx); }
DECOMP_FUNC(001AF860) { decomp::BroScr_NoclipAnim1AF860(ctx); }
DECOMP_FUNC(001B12C0) { decomp::BroScr_NoclipAnim1B12C0(ctx); }
DECOMP_FUNC(00143020) { decomp::BroScr_StukaShotDown(ctx); }
DECOMP_FUNC(00143460) { decomp::BroScr_P47ShotDown(ctx); }
