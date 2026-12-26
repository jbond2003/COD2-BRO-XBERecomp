// script / TROINA mission section, agent 1 round 79: troina level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/fpu.h"
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_troina_Wait_66C130 (0066C130): the texts jl25, jl682, jl67, jl66; calls ScriptString_FromText, Scr_StartThread_ent_str_str_PROLOGUE, ScriptString_Release, Scr_Wait; the script interface's 0x922210; an SEH frame
void BroLvl_troina_Wait_66C130(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0066C130 push 0xFFFFFFFF
    Push(c, 0x359428u);  // 0066C132 push 0x359428
    c.eax = R32(c.fs_base);  // 0066C137 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0066C13D push eax
    W32(c.fs_base, c.esp);  // 0066C13E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 0066C145 sub esp, 0x14
    Push(c, c.ebx);  // 0066C148 push ebx
    Push(c, c.esi);  // 0066C149 push esi
    Push(c, c.edi);  // 0066C14A push edi
    Push(c, 0x813E24u);  // 0066C14B push 0x813E24
    c.ecx = c.esp + 0x14u;  // 0066C150 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0066C159);  // 0066C154 call 0x0011EB50
    c.esi = c.eax;  // 0066C159 mov esi, eax
    Push(c, 0x813E1Cu);  // 0066C15B push 0x813E1C
    c.ecx = c.esp + 0x10u;  // 0066C160 lea ecx, [esp+0x10]
    W32(c.esp + 0x2Cu, 0x0u);  // 0066C164 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, 0x0011EB50, 0x0066C171);  // 0066C16C call 0x0011EB50
    Push(c, c.esi);  // 0066C171 push esi
    Push(c, c.eax);  // 0066C172 push eax
    Push(c, c.ecx);  // 0066C173 push ecx
    c.ecx = R32(0x921F4Cu);  // 0066C174 mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x8E8u);  // 0066C17A mov edx, [ecx+0x8E8]
    c.eax = c.esp;  // 0066C180 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0066C182 mov [esp+0x28], esp
    Push(c, 0x665420u);  // 0066C186 push 0x665420
    Push(c, 0x0u);  // 0066C18B push 0x00
    Push(c, 0x0u);  // 0066C18D push 0x00
    Push(c, 0x0u);  // 0066C18F push 0x00
    Push(c, 0x0u);  // 0066C191 push 0x00
    W8(c.esp + 0x48u, uint8_t(0x1u));  // 0066C193 mov byte ptr [esp+0x48], 0x01
    W32(c.eax, c.edx);  // 0066C198 mov [eax], edx
    CallAt(c, 0x0045AFF0, 0x0066C19F);  // 0066C19A call 0x0045AFF0
    c.esp = c.esp + 0x20u;  // 0066C19F add esp, 0x20
    c.ecx = c.esp + 0xCu;  // 0066C1A2 lea ecx, [esp+0x0C]
    W8(c.esp + 0x28u, uint8_t(0x0u));  // 0066C1A6 mov byte ptr [esp+0x28], 0x00
    CallAt(c, 0x0011D640, 0x0066C1B0);  // 0066C1AB call 0x0011D640
    c.edi = c.edi | 0xFFFFFFFFu;  // 0066C1B0 or edi, 0xFFFFFFFF
    c.ecx = c.esp + 0x10u;  // 0066C1B3 lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.edi);  // 0066C1B7 mov [esp+0x28], edi
    CallAt(c, 0x0011D640, 0x0066C1C0);  // 0066C1BB call 0x0011D640
    Push(c, 0x3F800000u);  // 0066C1C0 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0066C1CA);  // 0066C1C5 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0066C1CA add esp, 0x04
    Push(c, 0x813E14u);  // 0066C1CD push 0x813E14
    c.ecx = c.esp + 0x10u;  // 0066C1D2 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0066C1DB);  // 0066C1D6 call 0x0011EB50
    c.esi = c.eax;  // 0066C1DB mov esi, eax
    c.ebx = 0x2u;  // 0066C1DD mov ebx, 0x02
    Push(c, 0x813E1Cu);  // 0066C1E2 push 0x813E1C
    c.ecx = c.esp + 0x14u;  // 0066C1E7 lea ecx, [esp+0x14]
    W32(c.esp + 0x2Cu, c.ebx);  // 0066C1EB mov [esp+0x2C], ebx
    CallAt(c, 0x0011EB50, 0x0066C1F4);  // 0066C1EF call 0x0011EB50
    Push(c, c.esi);  // 0066C1F4 push esi
    Push(c, c.eax);  // 0066C1F5 push eax
    Push(c, c.ecx);  // 0066C1F6 push ecx
    c.ecx = R32(0x921F4Cu);  // 0066C1F7 mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x854u);  // 0066C1FD mov edx, [ecx+0x854]
    c.eax = c.esp;  // 0066C203 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0066C205 mov [esp+0x28], esp
    Push(c, 0x665420u);  // 0066C209 push 0x665420
    Push(c, 0x0u);  // 0066C20E push 0x00
    Push(c, 0x0u);  // 0066C210 push 0x00
    Push(c, 0x0u);  // 0066C212 push 0x00
    Push(c, 0x0u);  // 0066C214 push 0x00
    W8(c.esp + 0x48u, uint8_t(0x3u));  // 0066C216 mov byte ptr [esp+0x48], 0x03
    W32(c.eax, c.edx);  // 0066C21B mov [eax], edx
    CallAt(c, 0x0045AFF0, 0x0066C222);  // 0066C21D call 0x0045AFF0
    c.esp = c.esp + 0x20u;  // 0066C222 add esp, 0x20
    c.ecx = c.esp + 0x10u;  // 0066C225 lea ecx, [esp+0x10]
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 0066C229 mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x0066C232);  // 0066C22D call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 0066C232 lea ecx, [esp+0x0C]
    W32(c.esp + 0x28u, c.edi);  // 0066C236 mov [esp+0x28], edi
    CallAt(c, 0x0011D640, 0x0066C23F);  // 0066C23A call 0x0011D640
    Push(c, 0x3F800000u);  // 0066C23F push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0066C249);  // 0066C244 call 0x0011E4F0
    c.eax = R32(0x921F4Cu);  // 0066C249 mov eax, [0x00921F4C]
    c.eax = R32(c.eax + 0x900u);  // 0066C24E mov eax, [eax+0x900]
    Push(c, c.eax);  // 0066C254 push eax
    CallAt(c, R32(0x922210u), 0x0066C25B);  // 0066C255 call [0x00922210]
    c.esp = c.esp + 0x8u;  // 0066C25B add esp, 0x08
    if (c.eax != 0) {  // 0066C260 jz 0x0066C2E1
        Push(c, 0x813E0Cu);  // 0066C262 push 0x813E0C
        c.ecx = c.esp + 0x10u;  // 0066C267 lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x0066C270);  // 0066C26B call 0x0011EB50
        c.esi = c.eax;  // 0066C270 mov esi, eax
        c.ebx = 0x4u;  // 0066C272 mov ebx, 0x04
        Push(c, 0x813E1Cu);  // 0066C277 push 0x813E1C
        c.ecx = c.esp + 0x14u;  // 0066C27C lea ecx, [esp+0x14]
        W32(c.esp + 0x2Cu, c.ebx);  // 0066C280 mov [esp+0x2C], ebx
        CallAt(c, 0x0011EB50, 0x0066C289);  // 0066C284 call 0x0011EB50
        Push(c, c.esi);  // 0066C289 push esi
        Push(c, c.eax);  // 0066C28A push eax
        Push(c, c.ecx);  // 0066C28B push ecx
        c.ecx = R32(0x921F4Cu);  // 0066C28C mov ecx, [0x00921F4C]
        c.edx = R32(c.ecx + 0x900u);  // 0066C292 mov edx, [ecx+0x900]
        c.eax = c.esp;  // 0066C298 mov eax, esp
        W32(c.esp + 0x28u, c.esp);  // 0066C29A mov [esp+0x28], esp
        Push(c, 0x665420u);  // 0066C29E push 0x665420
        Push(c, 0x0u);  // 0066C2A3 push 0x00
        Push(c, 0x0u);  // 0066C2A5 push 0x00
        Push(c, 0x0u);  // 0066C2A7 push 0x00
        Push(c, 0x0u);  // 0066C2A9 push 0x00
        W8(c.esp + 0x48u, uint8_t(0x5u));  // 0066C2AB mov byte ptr [esp+0x48], 0x05
        W32(c.eax, c.edx);  // 0066C2B0 mov [eax], edx
        CallAt(c, 0x0045AFF0, 0x0066C2B7);  // 0066C2B2 call 0x0045AFF0
        c.esp = c.esp + 0x20u;  // 0066C2B7 add esp, 0x20
        c.ecx = c.esp + 0x10u;  // 0066C2BA lea ecx, [esp+0x10]
        W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 0066C2BE mov byte ptr [esp+0x28], bl
        CallAt(c, 0x0011D640, 0x0066C2C7);  // 0066C2C2 call 0x0011D640
        c.ecx = c.esp + 0xCu;  // 0066C2C7 lea ecx, [esp+0x0C]
        W32(c.esp + 0x28u, c.edi);  // 0066C2CB mov [esp+0x28], edi
        CallAt(c, 0x0011D640, 0x0066C2D4);  // 0066C2CF call 0x0011D640
        Push(c, 0x3F800000u);  // 0066C2D4 push 0x3F800000
        CallAt(c, 0x0011E4F0, 0x0066C2DE);  // 0066C2D9 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 0066C2DE add esp, 0x04
    }
    c.eax = R32(0x921F4Cu);  // 0066C2E1 mov eax, [0x00921F4C]
    c.ecx = R32(c.eax + 0x864u);  // 0066C2E6 mov ecx, [eax+0x864]
    if (c.ecx == 0) {  // 0066C2EE jnz 0x0066C36F
        Push(c, 0x813E0Cu);  // 0066C2F0 push 0x813E0C
        c.ecx = c.esp + 0x1Cu;  // 0066C2F5 lea ecx, [esp+0x1C]
        CallAt(c, 0x0011EB50, 0x0066C2FE);  // 0066C2F9 call 0x0011EB50
        c.esi = c.eax;  // 0066C2FE mov esi, eax
        c.ebx = 0x6u;  // 0066C300 mov ebx, 0x06
        Push(c, 0x813E1Cu);  // 0066C305 push 0x813E1C
        c.ecx = c.esp + 0x18u;  // 0066C30A lea ecx, [esp+0x18]
        W32(c.esp + 0x2Cu, c.ebx);  // 0066C30E mov [esp+0x2C], ebx
        CallAt(c, 0x0011EB50, 0x0066C317);  // 0066C312 call 0x0011EB50
        Push(c, c.esi);  // 0066C317 push esi
        Push(c, c.eax);  // 0066C318 push eax
        Push(c, c.ecx);  // 0066C319 push ecx
        c.ecx = R32(0x921F4Cu);  // 0066C31A mov ecx, [0x00921F4C]
        c.edx = R32(c.ecx + 0x898u);  // 0066C320 mov edx, [ecx+0x898]
        c.eax = c.esp;  // 0066C326 mov eax, esp
        W32(c.esp + 0x28u, c.esp);  // 0066C328 mov [esp+0x28], esp
        Push(c, 0x665420u);  // 0066C32C push 0x665420
        Push(c, 0x0u);  // 0066C331 push 0x00
        Push(c, 0x0u);  // 0066C333 push 0x00
        Push(c, 0x0u);  // 0066C335 push 0x00
        Push(c, 0x0u);  // 0066C337 push 0x00
        W8(c.esp + 0x48u, uint8_t(0x7u));  // 0066C339 mov byte ptr [esp+0x48], 0x07
        W32(c.eax, c.edx);  // 0066C33E mov [eax], edx
        CallAt(c, 0x0045AFF0, 0x0066C345);  // 0066C340 call 0x0045AFF0
        c.esp = c.esp + 0x20u;  // 0066C345 add esp, 0x20
        c.ecx = c.esp + 0x14u;  // 0066C348 lea ecx, [esp+0x14]
        W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 0066C34C mov byte ptr [esp+0x28], bl
        CallAt(c, 0x0011D640, 0x0066C355);  // 0066C350 call 0x0011D640
        c.ecx = c.esp + 0x18u;  // 0066C355 lea ecx, [esp+0x18]
        W32(c.esp + 0x28u, c.edi);  // 0066C359 mov [esp+0x28], edi
        CallAt(c, 0x0011D640, 0x0066C362);  // 0066C35D call 0x0011D640
        Push(c, 0x3F800000u);  // 0066C362 push 0x3F800000
        CallAt(c, 0x0011E4F0, 0x0066C36C);  // 0066C367 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 0066C36C add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x20u);  // 0066C36F mov ecx, [esp+0x20]
    c.edi = Pop(c);  // 0066C373 pop edi
    c.esi = Pop(c);  // 0066C374 pop esi
    W32(c.fs_base, c.ecx);  // 0066C375 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0066C37C pop ebx
    c.esp = c.esp + 0x20u;  // 0066C37D add esp, 0x20
    return Ret(c);  // 0066C380 ret
}

// BroLvl_troina_WaitLoop_670370 (00670370): the texts event3_mg42_target; calls ScriptString_FromText, ScriptString_Release, BroLvl_troina_SetMgBurstTimesA, Scr_Wait; the script interface's 0x922188, 0x9221C4, 0x9224FC, 0x922B90, 0x922928, 0x92216C, 0x922B20, 0x922284, 0x922558; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_troina_WaitLoop_670370(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00670370 push 0xFFFFFFFF
    Push(c, 0x359912u);  // 00670372 push 0x359912
    c.eax = R32(c.fs_base);  // 00670377 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0067037D push eax
    W32(c.fs_base, c.esp);  // 0067037E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x70u;  // 00670385 sub esp, 0x70
    LoadSS(c, 0, R32(0x922EB8u));  // 00670388 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(0x921F4Cu);  // 00670390 mov eax, [0x00921F4C]
    Push(c, c.esi);  // 00670395 push esi
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 00670396 movss [esp+0x08], xmm0
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0067039C movss [esp+0x0C], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 006703A2 movss [esp+0x10], xmm0
    c.eax = R32(c.eax + 0x7F8u);  // 006703A8 mov eax, [eax+0x7F8]
    Push(c, 0x6730AE8u);  // 006703AE push 0x6730AE8
    Push(c, c.eax);  // 006703B3 push eax
    CallAt(c, R32(0x922188u), 0x006703BA);  // 006703B4 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 006703BA add esp, 0x08
    Push(c, 0x814240u);  // 006703BD push 0x814240
    c.ecx = c.esp + 0x8u;  // 006703C2 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x006703CB);  // 006703C6 call 0x0011EB50
    Push(c, 0x0u);  // 006703CB push 0x00
    Push(c, 0x0u);  // 006703CD push 0x00
    Push(c, 0x0u);  // 006703CF push 0x00
    c.ecx = c.esp + 0x10u;  // 006703D1 lea ecx, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 006703D5 push 0xD786B4C
    Push(c, c.ecx);  // 006703DA push ecx
    W32(c.esp + 0x90u, 0x0u);  // 006703DB mov dword ptr [esp+0x90], 0x00
    CallAt(c, R32(0x9221C4u), 0x006703EC);  // 006703E6 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006703EC add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 006703EF lea ecx, [esp+0x04]
    c.esi = c.eax;  // 006703F3 mov esi, eax
    W32(c.esp + 0x7Cu, 0xFFFFFFFFu);  // 006703F5 mov dword ptr [esp+0x7C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00670402);  // 006703FD call 0x0011D640
    c.edx = R32(0x921F4Cu);  // 00670402 mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x7F8u);  // 00670408 mov eax, [edx+0x7F8]
    Push(c, c.eax);  // 0067040E push eax
    Push(c, c.esi);  // 0067040F push esi
    CallAt(c, R32(0x9224FCu), 0x00670416);  // 00670410 call [0x009224FC]
    c.eax = R32(0x921F4Cu);  // 00670416 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 0067041B add esp, 0x08
    if (c.eax != 0) {  // 00670420 jz 0x00670427
        c.ecx = c.eax + 0x4u;  // 00670422 lea ecx, [eax+0x04]
        goto loc_00670429;  // 00670425 jmp 0x00670429
    }
    c.ecx = 0u;  // 00670427 xor ecx, ecx
loc_00670429:
    LoadSS(c, 0, R32(0x83ECD0u));  // 00670429 movss xmm0, dword ptr [0x0083ECD0]
    Push(c, c.ecx);  // 00670431 push ecx
    c.eax = c.esp;  // 00670432 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 00670434 mov [esp+0x08], esp
    Push(c, c.ecx);  // 00670438 push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 00670439 movss [eax], xmm0
    c.ecx = R32(c.ecx);  // 0067043D mov ecx, [ecx]
    c.eax = c.esp;  // 0067043F mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 00670441 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 00670445 mov [eax], ecx
    CallAt(c, 0x006650B0, 0x0067044C);  // 00670447 call 0x006650B0
    c.edx = R32(0x921F4Cu);  // 0067044C mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x7F8u);  // 00670452 mov eax, [edx+0x7F8]
    Push(c, c.eax);  // 00670458 push eax
    CallAt(c, R32(0x922B90u), 0x0067045F);  // 00670459 call [0x00922B90]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0067045F cvtsi2ss xmm0, eax
    c.eax = R32(0x921F4Cu);  // 00670463 mov eax, [0x00921F4C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83ED74u));  // 00670468 mulss xmm0, [0x0083ED74]
    c.esp = c.esp + 0xCu;  // 00670470 add esp, 0x0C
    ua = c.eax;
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00670475 movss [esp+0x04], xmm0
    if (ua != 0) {  // 0067047B jz 0x00670482
        c.eax = c.eax + 0x4u;  // 0067047D add eax, 0x04
        goto loc_00670484;  // 00670480 jmp 0x00670484
    }
    c.eax = 0u;  // 00670482 xor eax, eax
loc_00670484:
    c.esi = R32(c.eax);  // 00670484 mov esi, [eax]
    Push(c, 0xCu);  // 00670486 push 0x0C
    CallAt(c, R32(0x922928u), 0x0067048E);  // 00670488 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0067048E add esp, 0x04
    if (c.eax != 0) {  // 00670493 jz 0x006704A7
        W32(c.eax, 0x7F5BA0u);  // 00670495 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x664FC0u);  // 0067049B mov dword ptr [eax+0x04], 0x664FC0
        W32(c.eax + 0x8u, c.esi);  // 006704A2 mov [eax+0x08], esi
        goto loc_006704A9;  // 006704A5 jmp 0x006704A9
    }
    c.eax = 0u;  // 006704A7 xor eax, eax
loc_006704A9:
    Push(c, 0x0u);  // 006704A9 push 0x00
    Push(c, c.eax);  // 006704AB push eax
    Push(c, c.esi);  // 006704AC push esi
    Push(c, 0x0u);  // 006704AD push 0x00
    Push(c, 0x0u);  // 006704AF push 0x00
    Push(c, 0x0u);  // 006704B1 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006704B9);  // 006704B3 call [0x0092216C]
    c.esi = R32(c.esp + 0x1Cu);  // 006704B9 mov esi, [esp+0x1C]
    c.esp = c.esp + 0x18u;  // 006704BD add esp, 0x18
loc_006704C0:
    c.ecx = R32(0x921F4Cu);  // 006704C0 mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x7F8u);  // 006704C6 mov edx, [ecx+0x7F8]
    Push(c, c.edx);  // 006704CC push edx
    c.eax = c.esp + 0x54u;  // 006704CD lea eax, [esp+0x54]
    Push(c, c.eax);  // 006704D1 push eax
    CallAt(c, R32(0x922B20u), 0x006704D8);  // 006704D2 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006704D8 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 006704DA mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006704DD mov eax, [eax+0x08]
    W32(c.esp + 0x34u, c.ecx);  // 006704E0 mov [esp+0x34], ecx
    c.ecx = R32(0x921F4Cu);  // 006704E4 mov ecx, [0x00921F4C]
    W32(c.esp + 0x38u, c.edx);  // 006704EA mov [esp+0x38], edx
    c.edx = R32(c.ecx + 0x8D0u);  // 006704EE mov edx, [ecx+0x8D0]
    W32(c.esp + 0x3Cu, c.eax);  // 006704F4 mov [esp+0x3C], eax
    Push(c, c.edx);  // 006704F8 push edx
    c.eax = c.esp + 0x68u;  // 006704F9 lea eax, [esp+0x68]
    Push(c, c.eax);  // 006704FD push eax
    CallAt(c, R32(0x922B20u), 0x00670504);  // 006704FE call [0x00922B20]
    c.ecx = R32(c.eax);  // 00670504 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00670506 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00670509 mov eax, [eax+0x08]
    W32(c.esp + 0x30u, c.ecx);  // 0067050C mov [esp+0x30], ecx
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 00670510 movss xmm0, dword ptr [esp+0x30]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x3Cu);  // 00670516 subss xmm0, [esp+0x3C]
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0067051C movss [esp+0x48], xmm0
    c.ecx = R32(c.esp + 0x48u);  // 00670522 mov ecx, [esp+0x48]
    W32(c.esp + 0x34u, c.edx);  // 00670526 mov [esp+0x34], edx
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 0067052A movss xmm0, dword ptr [esp+0x34]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x40u);  // 00670530 subss xmm0, [esp+0x40]
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 00670536 movss [esp+0x4C], xmm0
    c.edx = R32(c.esp + 0x4Cu);  // 0067053C mov edx, [esp+0x4C]
    W32(c.esp + 0x38u, c.eax);  // 00670540 mov [esp+0x38], eax
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 00670544 movss xmm0, dword ptr [esp+0x38]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x44u);  // 0067054A subss xmm0, [esp+0x44]
    W32(c.esp + 0x18u, c.ecx);  // 00670550 mov [esp+0x18], ecx
    c.ecx = c.esp + 0x18u;  // 00670554 lea ecx, [esp+0x18]
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 00670558 movss [esp+0x50], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 0067055E movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0x50u);  // 00670566 mov eax, [esp+0x50]
    W32(c.esp + 0x1Cu, c.edx);  // 0067056A mov [esp+0x1C], edx
    Push(c, c.ecx);  // 0067056E push ecx
    c.edx = c.esp + 0x28u;  // 0067056F lea edx, [esp+0x28]
    Push(c, c.edx);  // 00670573 push edx
    W32(c.esp + 0x28u, c.eax);  // 00670574 mov [esp+0x28], eax
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00670578 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0067057E movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00670584 movss [esp+0x34], xmm0
    CallAt(c, R32(0x922284u), 0x00670590);  // 0067058A call [0x00922284]
    c.eax = R32(c.esp + 0x2Cu);  // 00670590 mov eax, [esp+0x2C]
    c.ecx = R32(c.esp + 0x30u);  // 00670594 mov ecx, [esp+0x30]
    c.edx = R32(c.esp + 0x34u);  // 00670598 mov edx, [esp+0x34]
    W32(c.esp + 0x20u, c.eax);  // 0067059C mov [esp+0x20], eax
    c.eax = R32(0x921F4Cu);  // 006705A0 mov eax, [0x00921F4C]
    W32(c.esp + 0x28u, c.edx);  // 006705A5 mov [esp+0x28], edx
    W32(c.esp + 0x24u, c.ecx);  // 006705A9 mov [esp+0x24], ecx
    c.ecx = R32(c.eax + 0x8D0u);  // 006705AD mov ecx, [eax+0x8D0]
    Push(c, c.ecx);  // 006705B3 push ecx
    c.edx = c.esp + 0x84u;  // 006705B4 lea edx, [esp+0x84]
    Push(c, c.edx);  // 006705BB push edx
    CallAt(c, R32(0x922B20u), 0x006705C2);  // 006705BC call [0x00922B20]
    c.ecx = R32(c.eax);  // 006705C2 mov ecx, [eax]
    W32(c.esp + 0x64u, c.ecx);  // 006705C4 mov [esp+0x64], ecx
    c.edx = R32(c.eax + 0x4u);  // 006705C8 mov edx, [eax+0x04]
    W32(c.esp + 0x68u, c.edx);  // 006705CB mov [esp+0x68], edx
    c.eax = R32(c.eax + 0x8u);  // 006705CF mov eax, [eax+0x08]
    c.edx = R32(0x921F4Cu);  // 006705D2 mov edx, [0x00921F4C]
    c.ecx = c.esp + 0x64u;  // 006705D8 lea ecx, [esp+0x64]
    Push(c, c.ecx);  // 006705DC push ecx
    W32(c.esp + 0x70u, c.eax);  // 006705DD mov [esp+0x70], eax
    c.eax = R32(c.edx + 0x7F8u);  // 006705E1 mov eax, [edx+0x7F8]
    Push(c, c.esi);  // 006705E7 push esi
    Push(c, c.eax);  // 006705E8 push eax
    CallAt(c, R32(0x922558u), 0x006705EF);  // 006705E9 call [0x00922558]
    Push(c, 0x3E4CCCCDu);  // 006705EF push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x006705F9);  // 006705F4 call 0x0011E4F0
    c.esp = c.esp + 0x30u;  // 006705F9 add esp, 0x30
    goto loc_006704C0;  // 006705FC jmp 0x006704C0
}

// BroLvl_troina_Event5Wave1a_Wait_678530 (00678530): the texts event5_wave1a_guys, script_origin; calls Scr_Wait, ScriptString_FromText, Scr_GetArgStrings, ScriptString_Release, PtrVector_Assign_PROLOGUE_45C270, FUN_00675750, Scr_WaitFrames, Scr_Free; the script interface's 0x9222F0, 0x922540; an SEH frame
void BroLvl_troina_Event5Wave1a_Wait_678530(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00678530 push 0xFFFFFFFF
    Push(c, 0x35A1C8u);  // 00678532 push 0x35A1C8
    c.eax = R32(c.fs_base);  // 00678537 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0067853D push eax
    W32(c.fs_base, c.esp);  // 0067853E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 00678545 sub esp, 0x20
    Push(c, c.ebx);  // 00678548 push ebx
    c.ebx = 0u;  // 00678549 xor ebx, ebx
    Push(c, c.esi);  // 0067854B push esi
    W32(c.esp + 0x10u, c.ebx);  // 0067854C mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 00678550 mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.ebx);  // 00678554 mov [esp+0x18], ebx
    c.eax = R32(c.esp + 0x3Cu);  // 00678558 mov eax, [esp+0x3C]
    Push(c, c.eax);  // 0067855C push eax
    W32(c.esp + 0x34u, c.ebx);  // 0067855D mov [esp+0x34], ebx
    CallAt(c, 0x0011E4F0, 0x00678566);  // 00678561 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00678566 add esp, 0x04
    Push(c, 0x8144F0u);  // 00678569 push 0x8144F0
    c.ecx = c.esp + 0xCu;  // 0067856E lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00678577);  // 00678572 call 0x0011EB50
    Push(c, c.ebx);  // 00678577 push ebx
    c.ecx = c.esp + 0x14u;  // 00678578 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0067857C push ecx
    c.eax = 0x2D36ED4Eu;  // 0067857D mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 00678582 push eax
    c.edx = c.esp + 0x14u;  // 00678583 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00678587 push edx
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 00678588 mov byte ptr [esp+0x40], 0x01
    CallAt(c, 0x0011F5D0, 0x00678592);  // 0067858D call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00678592 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 00678595 lea ecx, [esp+0x08]
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 00678599 mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x006785A2);  // 0067859D call 0x0011D640
    Push(c, 0x83AB88u);  // 006785A2 push 0x83AB88
    c.ecx = c.esp + 0xCu;  // 006785A7 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006785B0);  // 006785AB call 0x0011EB50
    LoadSS(c, 0, R32(0x814A2Cu));  // 006785B0 movss xmm0, dword ptr [0x00814A2C]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 006785B8 movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(0x814A28u));  // 006785BE movss xmm0, dword ptr [0x00814A28]
    Push(c, c.ebx);  // 006785C6 push ebx
    c.eax = c.esp + 0x20u;  // 006785C7 lea eax, [esp+0x20]
    Push(c, c.eax);  // 006785CB push eax
    c.ecx = c.esp + 0x10u;  // 006785CC lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 006785D0 movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(0x814A24u));  // 006785D6 movss xmm0, dword ptr [0x00814A24]
    Push(c, c.ecx);  // 006785DE push ecx
    W8(c.esp + 0x3Cu, uint8_t(0x2u));  // 006785DF mov byte ptr [esp+0x3C], 0x02
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 006785E4 movss [esp+0x30], xmm0
    CallAt(c, R32(0x9222F0u), 0x006785F0);  // 006785EA call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 006785F0 add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 006785F3 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 006785F7 mov esi, eax
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 006785F9 mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x00678602);  // 006785FD call 0x0011D640
    LoadSS(c, 0, R32(0x83EB98u));  // 00678602 movss xmm0, dword ptr [0x0083EB98]
    Push(c, c.ecx);  // 0067860A push ecx
    c.eax = c.esp;  // 0067860B mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 0067860D movss [eax], xmm0
    W32(c.esp + 0xCu, c.esp);  // 00678611 mov [esp+0x0C], esp
    Push(c, c.ecx);  // 00678615 push ecx
    c.eax = c.esp;  // 00678616 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 00678618 mov [esp+0x10], esp
    W32(c.eax, c.xmm[0].u[0]);  // 0067861C movss [eax], xmm0
    LoadSS(c, 0, R32(0x83EF08u));  // 00678620 movss xmm0, dword ptr [0x0083EF08]
    Push(c, c.ecx);  // 00678628 push ecx
    W32(c.esp + 0x14u, c.esp);  // 00678629 mov [esp+0x14], esp
    c.eax = c.esp;  // 0067862D mov eax, esp
    c.esp = c.esp - 0xCu;  // 0067862F sub esp, 0x0C
    c.ecx = c.esp;  // 00678632 mov ecx, esp
    W32(c.eax, c.xmm[0].u[0]);  // 00678634 movss [eax], xmm0
    c.edx = c.esp + 0x28u;  // 00678638 lea edx, [esp+0x28]
    W32(c.esp + 0x20u, c.esp);  // 0067863C mov [esp+0x20], esp
    Push(c, c.edx);  // 00678640 push edx
    W32(c.ecx, c.ebx);  // 00678641 mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 00678643 mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 00678646 mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x0067864E);  // 00678649 call 0x0045C270
    Push(c, c.ecx);  // 0067864E push ecx
    c.eax = c.esp;  // 0067864F mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00678651 mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 00678655 mov [eax], esi
    CallAt(c, 0x00675750, 0x0067865C);  // 00678657 call 0x00675750
    Push(c, c.ebx);  // 0067865C push ebx
    CallAt(c, 0x0011E540, 0x00678662);  // 0067865D call 0x0011E540
    Push(c, c.esi);  // 00678662 push esi
    CallAt(c, R32(0x922540u), 0x00678669);  // 00678663 call [0x00922540]
    c.esp = c.esp + 0x24u;  // 00678669 add esp, 0x24
    Push(c, 0x83AB88u);  // 0067866C push 0x83AB88
    c.ecx = c.esp + 0xCu;  // 00678671 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0067867A);  // 00678675 call 0x0011EB50
    LoadSS(c, 0, R32(0x814A20u));  // 0067867A movss xmm0, dword ptr [0x00814A20]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00678682 movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(0x814A1Cu));  // 00678688 movss xmm0, dword ptr [0x00814A1C]
    Push(c, c.ebx);  // 00678690 push ebx
    c.eax = c.esp + 0x20u;  // 00678691 lea eax, [esp+0x20]
    Push(c, c.eax);  // 00678695 push eax
    c.ecx = c.esp + 0x10u;  // 00678696 lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0067869A movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(0x814A18u));  // 006786A0 movss xmm0, dword ptr [0x00814A18]
    Push(c, c.ecx);  // 006786A8 push ecx
    W8(c.esp + 0x3Cu, uint8_t(0x3u));  // 006786A9 mov byte ptr [esp+0x3C], 0x03
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 006786AE movss [esp+0x30], xmm0
    CallAt(c, R32(0x9222F0u), 0x006786BA);  // 006786B4 call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 006786BA add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 006786BD lea ecx, [esp+0x08]
    c.esi = c.eax;  // 006786C1 mov esi, eax
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 006786C3 mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x006786CC);  // 006786C7 call 0x0011D640
    LoadSS(c, 0, R32(0x83EB98u));  // 006786CC movss xmm0, dword ptr [0x0083EB98]
    Push(c, c.ecx);  // 006786D4 push ecx
    c.eax = c.esp;  // 006786D5 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 006786D7 movss [eax], xmm0
    W32(c.esp + 0x10u, c.esp);  // 006786DB mov [esp+0x10], esp
    Push(c, c.ecx);  // 006786DF push ecx
    c.eax = c.esp;  // 006786E0 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 006786E2 mov [esp+0x14], esp
    W32(c.eax, c.xmm[0].u[0]);  // 006786E6 movss [eax], xmm0
    LoadSS(c, 0, R32(0x83EF08u));  // 006786EA movss xmm0, dword ptr [0x0083EF08]
    Push(c, c.ecx);  // 006786F2 push ecx
    W32(c.esp + 0x18u, c.esp);  // 006786F3 mov [esp+0x18], esp
    c.eax = c.esp;  // 006786F7 mov eax, esp
    c.esp = c.esp - 0xCu;  // 006786F9 sub esp, 0x0C
    c.ecx = c.esp;  // 006786FC mov ecx, esp
    W32(c.eax, c.xmm[0].u[0]);  // 006786FE movss [eax], xmm0
    c.edx = c.esp + 0x28u;  // 00678702 lea edx, [esp+0x28]
    W32(c.esp + 0x24u, c.esp);  // 00678706 mov [esp+0x24], esp
    Push(c, c.edx);  // 0067870A push edx
    W32(c.ecx, c.ebx);  // 0067870B mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 0067870D mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 00678710 mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x00678718);  // 00678713 call 0x0045C270
    Push(c, c.ecx);  // 00678718 push ecx
    c.eax = c.esp;  // 00678719 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0067871B mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 0067871F mov [eax], esi
    CallAt(c, 0x00675750, 0x00678726);  // 00678721 call 0x00675750
    Push(c, c.ebx);  // 00678726 push ebx
    CallAt(c, 0x0011E540, 0x0067872C);  // 00678727 call 0x0011E540
    Push(c, c.esi);  // 0067872C push esi
    CallAt(c, R32(0x922540u), 0x00678733);  // 0067872D call [0x00922540]
    c.eax = R32(c.esp + 0x34u);  // 00678733 mov eax, [esp+0x34]
    c.esp = c.esp + 0x24u;  // 00678737 add esp, 0x24
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 0067873C mov dword ptr [esp+0x30], 0xFFFFFFFF
    if (ua != ub) {  // 00678744 jz 0x0067874F
        Push(c, c.eax);  // 00678746 push eax
        CallAt(c, 0x002F5E10, 0x0067874C);  // 00678747 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0067874C add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x28u);  // 0067874F mov ecx, [esp+0x28]
    c.esi = Pop(c);  // 00678753 pop esi
    W32(c.fs_base, c.ecx);  // 00678754 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0067875B pop ebx
    c.esp = c.esp + 0x2Cu;  // 0067875C add esp, 0x2C
    return Ret(c);  // 0067875F ret
}

// BroLvl_troina_WaitTillLoop_683FB0 (00683FB0): calls ScrIface_Jump9E8, BroLvl_tunisia_GetHashMapKeyField, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, ScriptKeyTable_Find, KeyTable_Set, ScriptKeyTable_GetString, Scr_WaitTill; the script interface's 0x922188, 0x92222C, 0x922620, 0x92261C, 0x9224C0; a loop; no return of its own (runs on or jumps on) (the same code as BroLvl_tunisia_WaitTillLoop_4DBE60, 0x004DBE60, of TUNISIA)
void BroLvl_troina_WaitTillLoop_683FB0(X86Context& c) {
    c.esp = c.esp - 0x58u;  // 00683FB0 sub esp, 0x58
    Push(c, c.ebx);  // 00683FB3 push ebx
    Push(c, c.ebp);  // 00683FB4 push ebp
    Push(c, c.esi);  // 00683FB5 push esi
    c.esi = R32(c.esp + 0x68u);  // 00683FB6 mov esi, [esp+0x68]
    Push(c, c.edi);  // 00683FBA push edi
    Push(c, 0x6730AE8u);  // 00683FBB push 0x6730AE8
    Push(c, c.esi);  // 00683FC0 push esi
    CallAt(c, R32(0x922188u), 0x00683FC7);  // 00683FC1 call [0x00922188]
    c.eax = R32(c.esp + 0x78u);  // 00683FC7 mov eax, [esp+0x78]
    Push(c, 0xA79D83C5u);  // 00683FCB push 0xA79D83C5
    Push(c, c.eax);  // 00683FD0 push eax
    CallAt(c, R32(0x922188u), 0x00683FD7);  // 00683FD1 call [0x00922188]
    c.esp = c.esp + 0x10u;  // 00683FD7 add esp, 0x10
    c.ebx = c.ebx;  // 00683FDA lea ebx, [ebx]
loc_00683FE0:
    Push(c, 0x64u);  // 00683FE0 push 0x64
    CallAt(c, R32(0x92222Cu), 0x00683FE8);  // 00683FE2 call [0x0092222C]
    c.ecx = 0u;  // 00683FE8 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) <= int32_t(0x5Fu)) ? 1u : 0u);  // 00683FED setle cl
    Push(c, c.esi);  // 00683FF0 push esi
    c.ecx = c.ecx - 1u;  // 00683FF1 dec ecx
    c.ecx = c.ecx & 0xEF103E23u;  // 00683FF2 and ecx, 0xEF103E23
    c.ecx = c.ecx + 0x351DE5u;  // 00683FF8 add ecx, 0x351DE5
    c.ebp = c.ecx;  // 00683FFE mov ebp, ecx
    W32(c.esp + 0x18u, c.ebp);  // 00684000 mov [esp+0x18], ebp
    CallAt(c, 0x0011DB20, 0x00684009);  // 00684004 call 0x0011DB20
    c.esp = c.esp + 0x8u;  // 00684009 add esp, 0x08
    if (c.eax == 0) {  // 0068400E jnz 0x00684015
        c.eax = 0x922E94u;  // 00684010 mov eax, 0x922E94
    }
    Push(c, 0xCBA2ABE2u);  // 00684015 push 0xCBA2ABE2
    c.ecx = c.eax;  // 0068401A mov ecx, eax
    CallAt(c, 0x004E9B30, 0x00684021);  // 0068401C call 0x004E9B30
    c.edi = c.eax;  // 00684021 mov edi, eax
    c.edx = c.esp + 0x10u;  // 00684023 lea edx, [esp+0x10]
    Push(c, c.edx);  // 00684027 push edx
    c.eax = c.esp + 0x70u;  // 00684028 lea eax, [esp+0x70]
    Push(c, c.eax);  // 0068402C push eax
    c.ecx = c.edi;  // 0068402D mov ecx, edi
    CallAt(c, 0x0045E6D0, 0x00684034);  // 0068402F call 0x0045E6D0
    c.eax = R32(c.edi + 0x8u);  // 00684034 mov eax, [edi+0x08]
    c.ebx = R32(c.esp + 0x6Cu);  // 00684037 mov ebx, [esp+0x6C]
    if (c.ebx == c.eax) {  // 0068403D jnz 0x00684062
        c.ecx = c.esp + 0x18u;  // 0068403F lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 00684043 push ecx
        c.edx = c.esp + 0x2Cu;  // 00684044 lea edx, [esp+0x2C]
        Push(c, c.edx);  // 00684048 push edx
        c.ecx = c.edi;  // 00684049 mov ecx, edi
        W32(c.esp + 0x20u, c.ebp);  // 0068404B mov [esp+0x20], ebp
        W32(c.esp + 0x24u, 0x0u);  // 0068404F mov dword ptr [esp+0x24], 0x00
        CallAt(c, 0x004608A0, 0x0068405C);  // 00684057 call 0x004608A0
        c.ebx = R32(c.eax);  // 0068405C mov ebx, [eax]
        W32(c.esp + 0x6Cu, c.ebx);  // 0068405E mov [esp+0x6C], ebx
    }
    Push(c, c.esi);  // 00684062 push esi
    CallAt(c, 0x0011DB20, 0x00684068);  // 00684063 call 0x0011DB20
    c.edi = c.eax;  // 00684068 mov edi, eax
    c.esp = c.esp + 0x4u;  // 0068406A add esp, 0x04
    if (c.edi == 0) {  // 0068406F jnz 0x00684076
        c.edi = 0x922E94u;  // 00684071 mov edi, 0x922E94
    }
    Push(c, 0x9AF3E4C4u);  // 00684076 push 0x9AF3E4C4
    c.ecx = c.edi;  // 0068407B mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00684082);  // 0068407D call 0x0011DB70
    if (c.eax == 0) {  // 00684084 jnz 0x00684093
        Push(c, c.eax);  // 00684086 push eax
        Push(c, 0x9AF3E4C4u);  // 00684087 push 0x9AF3E4C4
        c.ecx = c.edi;  // 0068408C mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00684093);  // 0068408E call 0x0011EA10
    }
    c.ecx = R32(c.ebx + 0xCu);  // 00684093 mov ecx, [ebx+0x0C]
    Push(c, c.esi);  // 00684096 push esi
    W32(c.eax, c.ecx);  // 00684097 mov [eax], ecx
    CallAt(c, 0x0011DB20, 0x0068409E);  // 00684099 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0068409E add esp, 0x04
    if (c.eax == 0) {  // 006840A3 jnz 0x006840AA
        c.eax = 0x922E94u;  // 006840A5 mov eax, 0x922E94
    }
    Push(c, 0x1B231515u);  // 006840AA push 0x1B231515
    c.ecx = c.eax;  // 006840AF mov ecx, eax
    CallAt(c, 0x00458DA0, 0x006840B6);  // 006840B1 call 0x00458DA0
    LoadSS(c, 0, R32(0x922EB8u));  // 006840B6 movss xmm0, dword ptr [0x00922EB8]
    c.edi = R32(c.esp + 0x70u);  // 006840BE mov edi, [esp+0x70]
    Push(c, c.eax);  // 006840C2 push eax
    c.edx = c.esp + 0x3Cu;  // 006840C3 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 006840C7 push edx
    Push(c, c.edi);  // 006840C8 push edi
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 006840C9 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 006840CF movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 006840D5 movss [esp+0x4C], xmm0
    CallAt(c, R32(0x922620u), 0x006840E1);  // 006840DB call [0x00922620]
    c.eax = R32(c.esp + 0x44u);  // 006840E1 mov eax, [esp+0x44]
    c.ecx = R32(c.esp + 0x48u);  // 006840E5 mov ecx, [esp+0x48]
    c.edx = R32(c.esp + 0x4Cu);  // 006840E9 mov edx, [esp+0x4C]
    Push(c, c.esi);  // 006840ED push esi
    W32(c.esp + 0x60u, c.eax);  // 006840EE mov [esp+0x60], eax
    W32(c.esp + 0x64u, c.ecx);  // 006840F2 mov [esp+0x64], ecx
    W32(c.esp + 0x68u, c.edx);  // 006840F6 mov [esp+0x68], edx
    CallAt(c, 0x0011DB20, 0x006840FF);  // 006840FA call 0x0011DB20
    c.esp = c.esp + 0x10u;  // 006840FF add esp, 0x10
    if (c.eax == 0) {  // 00684104 jnz 0x0068410B
        c.eax = 0x922E94u;  // 00684106 mov eax, 0x922E94
    }
    Push(c, 0x1B231515u);  // 0068410B push 0x1B231515
    c.ecx = c.eax;  // 00684110 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x00684117);  // 00684112 call 0x00458DA0
    LoadSS(c, 0, R32(0x922EB8u));  // 00684117 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.eax);  // 0068411F push eax
    c.eax = c.esp + 0x48u;  // 00684120 lea eax, [esp+0x48]
    Push(c, c.eax);  // 00684124 push eax
    Push(c, c.edi);  // 00684125 push edi
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 00684126 movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 0068412C movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 00684132 movss [esp+0x58], xmm0
    CallAt(c, R32(0x92261Cu), 0x0068413E);  // 00684138 call [0x0092261C]
    c.ecx = R32(c.esp + 0x50u);  // 0068413E mov ecx, [esp+0x50]
    c.edx = R32(c.esp + 0x54u);  // 00684142 mov edx, [esp+0x54]
    c.eax = R32(c.esp + 0x58u);  // 00684146 mov eax, [esp+0x58]
    Push(c, c.esi);  // 0068414A push esi
    W32(c.esp + 0x6Cu, c.ecx);  // 0068414B mov [esp+0x6C], ecx
    W32(c.esp + 0x70u, c.edx);  // 0068414F mov [esp+0x70], edx
    W32(c.esp + 0x74u, c.eax);  // 00684153 mov [esp+0x74], eax
    CallAt(c, 0x0011DB20, 0x0068415C);  // 00684157 call 0x0011DB20
    c.esp = c.esp + 0x10u;  // 0068415C add esp, 0x10
    if (c.eax == 0) {  // 00684161 jnz 0x00684168
        c.eax = 0x922E94u;  // 00684163 mov eax, 0x922E94
    }
    Push(c, 0xCBA2ABE2u);  // 00684168 push 0xCBA2ABE2
    c.ecx = c.eax;  // 0068416D mov ecx, eax
    CallAt(c, 0x004E9B30, 0x00684174);  // 0068416F call 0x004E9B30
    c.ecx = c.esp + 0x10u;  // 00684174 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00684178 push ecx
    c.edi = c.eax;  // 00684179 mov edi, eax
    c.edx = c.esp + 0x18u;  // 0068417B lea edx, [esp+0x18]
    Push(c, c.edx);  // 0068417F push edx
    c.ecx = c.edi;  // 00684180 mov ecx, edi
    CallAt(c, 0x0045E6D0, 0x00684187);  // 00684182 call 0x0045E6D0
    c.ecx = R32(c.edi + 0x8u);  // 00684187 mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x14u);  // 0068418A mov eax, [esp+0x14]
    if (c.eax == c.ecx) {  // 00684190 jnz 0x006841B5
        c.eax = c.esp + 0x20u;  // 00684192 lea eax, [esp+0x20]
        Push(c, c.eax);  // 00684196 push eax
        c.ecx = c.esp + 0x34u;  // 00684197 lea ecx, [esp+0x34]
        Push(c, c.ecx);  // 0068419B push ecx
        c.ecx = c.edi;  // 0068419C mov ecx, edi
        W32(c.esp + 0x28u, c.ebp);  // 0068419E mov [esp+0x28], ebp
        W32(c.esp + 0x2Cu, 0x0u);  // 006841A2 mov dword ptr [esp+0x2C], 0x00
        CallAt(c, 0x004608A0, 0x006841AF);  // 006841AA call 0x004608A0
        c.eax = R32(c.eax);  // 006841AF mov eax, [eax]
        W32(c.esp + 0x14u, c.eax);  // 006841B1 mov [esp+0x14], eax
    }
    c.eax = R32(c.eax + 0xCu);  // 006841B5 mov eax, [eax+0x0C]
    Push(c, c.eax);  // 006841B8 push eax
    c.edx = c.esp + 0x54u;  // 006841B9 lea edx, [esp+0x54]
    Push(c, c.edx);  // 006841BD push edx
    c.eax = c.esp + 0x64u;  // 006841BE lea eax, [esp+0x64]
    Push(c, c.eax);  // 006841C2 push eax
    Push(c, 0x54E3B2B6u);  // 006841C3 push 0x54E3B2B6
    Push(c, c.esi);  // 006841C8 push esi
    CallAt(c, R32(0x9224C0u), 0x006841CF);  // 006841C9 call [0x009224C0]
    c.esp = c.esp + 0x14u;  // 006841CF add esp, 0x14
    c.eax = 0x54E3B2B6u;  // 006841D2 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 006841D7 push eax
    Push(c, c.ecx);  // 006841D8 push ecx
    c.eax = c.esp;  // 006841D9 mov eax, esp
    W32(c.eax, c.esi);  // 006841DB mov [eax], esi
    CallAt(c, 0x0011E570, 0x006841E2);  // 006841DD call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006841E2 add esp, 0x08
    goto loc_00683FE0;  // 006841E5 jmp 0x00683FE0
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0066C130) { decomp::BroLvl_troina_Wait_66C130(ctx); }
DECOMP_FUNC(00670370) { decomp::BroLvl_troina_WaitLoop_670370(ctx); }
DECOMP_FUNC(00678530) { decomp::BroLvl_troina_Event5Wave1a_Wait_678530(ctx); }
DECOMP_FUNC(00683FB0) { decomp::BroLvl_troina_WaitTillLoop_683FB0(ctx); }
