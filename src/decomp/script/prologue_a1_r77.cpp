// script / PROLOGUE mission section, agent 1 round 77: prologue level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/fpu.h"
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}
inline uint32_t LahfOf(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}
inline bool EvenParity(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}

// BroLvl_prologue_WaitTill_41D360 (0041D360): calls ScrHandle_GetString2B48, ScriptString_Release, Scr_WaitTill, ScrField_script_fxid; the script interface's 0x9221C4, 0x922BA0, 0x922290, 0x922B20, 0x922444, 0x9221E0; an SEH frame
void BroLvl_prologue_WaitTill_41D360(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0041D360 push 0xFFFFFFFF
    Push(c, 0x33B258u);  // 0041D362 push 0x33B258
    c.eax = R32(c.fs_base);  // 0041D367 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0041D36D push eax
    W32(c.fs_base, c.esp);  // 0041D36E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x34u;  // 0041D375 sub esp, 0x34
    Push(c, c.esi);  // 0041D378 push esi
    c.eax = c.esp + 0x4u;  // 0041D379 lea eax, [esp+0x04]
    Push(c, c.eax);  // 0041D37D push eax
    c.ecx = c.esp + 0x4Cu;  // 0041D37E lea ecx, [esp+0x4C]
    CallAt(c, 0x00119E50, 0x0041D387);  // 0041D382 call 0x00119E50
    Push(c, 0x0u);  // 0041D387 push 0x00
    Push(c, 0x0u);  // 0041D389 push 0x00
    Push(c, 0x0u);  // 0041D38B push 0x00
    Push(c, 0xD786B4Cu);  // 0041D38D push 0xD786B4C
    Push(c, c.eax);  // 0041D392 push eax
    W32(c.esp + 0x54u, 0x0u);  // 0041D393 mov dword ptr [esp+0x54], 0x00
    CallAt(c, R32(0x9221C4u), 0x0041D3A1);  // 0041D39B call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0041D3A1 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 0041D3A4 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 0041D3A8 mov esi, eax
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 0041D3AA mov dword ptr [esp+0x40], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0041D3B7);  // 0041D3B2 call 0x0011D640
    c.eax = 0xE2A210CFu;  // 0041D3B7 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 0041D3BC push eax
    Push(c, c.ecx);  // 0041D3BD push ecx
    c.ecx = R32(c.esp + 0x50u);  // 0041D3BE mov ecx, [esp+0x50]
    c.eax = c.esp;  // 0041D3C2 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0041D3C4 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 0041D3C8 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0041D3CF);  // 0041D3CA call 0x0011E570
    c.edx = c.esp + 0x34u;  // 0041D3CF lea edx, [esp+0x34]
    Push(c, c.esi);  // 0041D3D3 push esi
    Push(c, c.edx);  // 0041D3D4 push edx
    CallAt(c, R32(0x922BA0u), 0x0041D3DB);  // 0041D3D5 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 0041D3DB mov ecx, [eax]
    LoadSS(c, 0, R32(0x922EB8u));  // 0041D3DD movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x24u, c.ecx);  // 0041D3E5 mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x4u);  // 0041D3E9 mov edx, [eax+0x04]
    W32(c.esp + 0x28u, c.edx);  // 0041D3EC mov [esp+0x28], edx
    c.eax = R32(c.eax + 0x8u);  // 0041D3F0 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x24u;  // 0041D3F3 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0041D3F7 push ecx
    c.edx = c.esp + 0x1Cu;  // 0041D3F8 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0041D3FC push edx
    W32(c.esp + 0x34u, c.eax);  // 0041D3FD mov [esp+0x34], eax
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0041D401 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0041D407 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0041D40D movss [esp+0x28], xmm0
    CallAt(c, R32(0x922290u), 0x0041D419);  // 0041D413 call [0x00922290]
    c.eax = c.esp + 0x44u;  // 0041D419 lea eax, [esp+0x44]
    Push(c, c.esi);  // 0041D41D push esi
    Push(c, c.eax);  // 0041D41E push eax
    CallAt(c, R32(0x922B20u), 0x0041D425);  // 0041D41F call [0x00922B20]
    c.ecx = R32(c.eax);  // 0041D425 mov ecx, [eax]
    W32(c.esp + 0x34u, c.ecx);  // 0041D427 mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x4u);  // 0041D42B mov edx, [eax+0x04]
    Push(c, 0x44FA0000u);  // 0041D42E push 0x44FA0000
    c.ecx = c.esp + 0x38u;  // 0041D433 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 0041D437 push ecx
    W32(c.esp + 0x40u, c.edx);  // 0041D438 mov [esp+0x40], edx
    c.eax = R32(c.eax + 0x8u);  // 0041D43C mov eax, [eax+0x08]
    Push(c, 0x40000000u);  // 0041D43F push 0x40000000
    Push(c, 0x3EB851ECu);  // 0041D444 push 0x3EB851EC
    W32(c.esp + 0x4Cu, c.eax);  // 0041D449 mov [esp+0x4C], eax
    CallAt(c, R32(0x922444u), 0x0041D453);  // 0041D44D call [0x00922444]
    c.esp = c.esp + 0x2Cu;  // 0041D453 add esp, 0x2C
    c.eax = c.esp;  // 0041D456 mov eax, esp
    W32(c.esp + 0x4Cu, c.esp);  // 0041D458 mov [esp+0x4C], esp
    W32(c.eax, c.esi);  // 0041D45C mov [eax], esi
    CallAt(c, 0x00197520, 0x0041D463);  // 0041D45E call 0x00197520
    c.ecx = R32(c.esp + 0x10u);  // 0041D463 mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0xCu);  // 0041D467 mov edx, [esp+0x0C]
    Push(c, 0x0u);  // 0041D46B push 0x00
    W32(c.esp + 0x2Cu, c.ecx);  // 0041D46D mov [esp+0x2C], ecx
    Push(c, 0x0u);  // 0041D471 push 0x00
    c.ecx = c.esp + 0x2Cu;  // 0041D473 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0041D477 push ecx
    W32(c.esp + 0x30u, c.edx);  // 0041D478 mov [esp+0x30], edx
    c.edx = R32(c.esp + 0x20u);  // 0041D47C mov edx, [esp+0x20]
    Push(c, c.eax);  // 0041D480 push eax
    Push(c, c.esi);  // 0041D481 push esi
    W32(c.esp + 0x40u, c.edx);  // 0041D482 mov [esp+0x40], edx
    CallAt(c, R32(0x9221E0u), 0x0041D48C);  // 0041D486 call [0x009221E0]
    c.ecx = R32(c.esp + 0x50u);  // 0041D48C mov ecx, [esp+0x50]
    c.esp = c.esp + 0x18u;  // 0041D490 add esp, 0x18
    W32(c.fs_base, c.ecx);  // 0041D493 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0041D49A pop esi
    c.esp = c.esp + 0x40u;  // 0041D49B add esp, 0x40
    return Ret(c);  // 0041D49E ret
}

// BroLvl_prologue_Event4TigerThroughWall_Wait_41DCF0 (0041DCF0): the texts event4_tiger_through_wall_left, event3_building1_exp2, wall_explo, event4_tiger_through_wall_right; calls ScriptString_FromText, ScriptString_Release, Scr_Wait; the script interface's 0x9221C4, 0x9221DC, 0x922230; an SEH frame
void BroLvl_prologue_Event4TigerThroughWall_Wait_41DCF0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0041DCF0 push 0xFFFFFFFF
    Push(c, 0x33B306u);  // 0041DCF2 push 0x33B306
    c.eax = R32(c.fs_base);  // 0041DCF7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0041DCFD push eax
    W32(c.fs_base, c.esp);  // 0041DCFE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0041DD05 sub esp, 0x08
    Push(c, c.esi);  // 0041DD08 push esi
    Push(c, c.edi);  // 0041DD09 push edi
    Push(c, 0x7F4F8Cu);  // 0041DD0A push 0x7F4F8C
    c.ecx = c.esp + 0xCu;  // 0041DD0F lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0041DD18);  // 0041DD13 call 0x0011EB50
    Push(c, 0x0u);  // 0041DD18 push 0x00
    Push(c, 0x0u);  // 0041DD1A push 0x00
    Push(c, 0x0u);  // 0041DD1C push 0x00
    c.eax = c.esp + 0x14u;  // 0041DD1E lea eax, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 0041DD22 push 0xD786B4C
    Push(c, c.eax);  // 0041DD27 push eax
    W32(c.esp + 0x2Cu, 0x0u);  // 0041DD28 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, R32(0x9221C4u), 0x0041DD36);  // 0041DD30 call [0x009221C4]
    c.edi = c.edi | 0xFFFFFFFFu;  // 0041DD36 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 0041DD39 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 0041DD3C lea ecx, [esp+0x08]
    c.esi = c.eax;  // 0041DD40 mov esi, eax
    W32(c.esp + 0x18u, c.edi);  // 0041DD42 mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x0041DD4B);  // 0041DD46 call 0x0011D640
    Push(c, 0x7F4F74u);  // 0041DD4B push 0x7F4F74
    c.ecx = c.esp + 0xCu;  // 0041DD50 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0041DD59);  // 0041DD54 call 0x0011EB50
    Push(c, 0x0u);  // 0041DD59 push 0x00
    Push(c, 0x0u);  // 0041DD5B push 0x00
    Push(c, 0x0u);  // 0041DD5D push 0x00
    c.ecx = c.esp + 0x14u;  // 0041DD5F lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0041DD63 push ecx
    Push(c, c.esi);  // 0041DD64 push esi
    W32(c.esp + 0x2Cu, 0x1u);  // 0041DD65 mov dword ptr [esp+0x2C], 0x01
    CallAt(c, R32(0x9221DCu), 0x0041DD73);  // 0041DD6D call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0041DD73 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 0041DD76 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, c.edi);  // 0041DD7A mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x0041DD83);  // 0041DD7E call 0x0011D640
    Push(c, 0x7F4F68u);  // 0041DD83 push 0x7F4F68
    c.ecx = c.esp + 0xCu;  // 0041DD88 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0041DD91);  // 0041DD8C call 0x0011EB50
    Push(c, 0x0u);  // 0041DD91 push 0x00
    Push(c, 0x0u);  // 0041DD93 push 0x00
    Push(c, 0x0u);  // 0041DD95 push 0x00
    c.edx = c.esp + 0x14u;  // 0041DD97 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0041DD9B push edx
    Push(c, c.esi);  // 0041DD9C push esi
    W32(c.esp + 0x2Cu, 0x2u);  // 0041DD9D mov dword ptr [esp+0x2C], 0x02
    CallAt(c, R32(0x9221DCu), 0x0041DDAB);  // 0041DDA5 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0041DDAB add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 0041DDAE lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, c.edi);  // 0041DDB2 mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x0041DDBB);  // 0041DDB6 call 0x0011D640
    Push(c, 0x3F800000u);  // 0041DDBB push 0x3F800000
    CallAt(c, R32(0x922230u), 0x0041DDC6);  // 0041DDC0 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EC8Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0041DDC6 fadd [0x0083EC8C]
    FstpF(c, c.esp);  // 0041DDCC fstp [esp]
    CallAt(c, 0x0011E4F0, 0x0041DDD4);  // 0041DDCF call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0041DDD4 add esp, 0x04
    Push(c, 0x7F4F48u);  // 0041DDD7 push 0x7F4F48
    c.ecx = c.esp + 0xCu;  // 0041DDDC lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0041DDE5);  // 0041DDE0 call 0x0011EB50
    Push(c, 0x0u);  // 0041DDE5 push 0x00
    Push(c, 0x0u);  // 0041DDE7 push 0x00
    Push(c, 0x0u);  // 0041DDE9 push 0x00
    c.eax = c.esp + 0x14u;  // 0041DDEB lea eax, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 0041DDEF push 0xD786B4C
    Push(c, c.eax);  // 0041DDF4 push eax
    W32(c.esp + 0x2Cu, 0x3u);  // 0041DDF5 mov dword ptr [esp+0x2C], 0x03
    CallAt(c, R32(0x9221C4u), 0x0041DE03);  // 0041DDFD call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0041DE03 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 0041DE06 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 0041DE0A mov esi, eax
    W32(c.esp + 0x18u, c.edi);  // 0041DE0C mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x0041DE15);  // 0041DE10 call 0x0011D640
    Push(c, 0x7F4F74u);  // 0041DE15 push 0x7F4F74
    c.ecx = c.esp + 0x10u;  // 0041DE1A lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0041DE23);  // 0041DE1E call 0x0011EB50
    W32(c.esp + 0x18u, 0x4u);  // 0041DE23 mov dword ptr [esp+0x18], 0x04
    Push(c, 0x0u);  // 0041DE2B push 0x00
    Push(c, 0x0u);  // 0041DE2D push 0x00
    Push(c, 0x0u);  // 0041DE2F push 0x00
    c.ecx = c.esp + 0x18u;  // 0041DE31 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0041DE35 push ecx
    Push(c, c.esi);  // 0041DE36 push esi
    CallAt(c, R32(0x9221DCu), 0x0041DE3D);  // 0041DE37 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0041DE3D add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0041DE40 lea ecx, [esp+0x0C]
    W32(c.esp + 0x18u, c.edi);  // 0041DE44 mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x0041DE4D);  // 0041DE48 call 0x0011D640
    Push(c, 0x40000000u);  // 0041DE4D push 0x40000000
    CallAt(c, 0x0011E4F0, 0x0041DE57);  // 0041DE52 call 0x0011E4F0
    c.ecx = R32(c.esp + 0x14u);  // 0041DE57 mov ecx, [esp+0x14]
    c.esp = c.esp + 0x4u;  // 0041DE5B add esp, 0x04
    c.edi = Pop(c);  // 0041DE5E pop edi
    c.esi = Pop(c);  // 0041DE5F pop esi
    W32(c.fs_base, c.ecx);  // 0041DE60 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 0041DE67 add esp, 0x14
    return Ret(c);  // 0041DE6A ret
}

// BroLvl_prologue_WaitTill_41E740 (0041E740): a piece of FUN_0041e6a0 (+0xA0); the texts targetname, event4_ambient_vehicle_path1, event4_ambient_vehicle_path2; calls ScriptString_FromText, ScriptString_Release, Scr_WaitTill; the script interface's 0x92222C, 0x9221D0, 0x92287C, 0x922B94, 0x922880, 0x922890, 0x922540; an SEH frame
void BroLvl_prologue_WaitTill_41E740(X86Context& c) {
    c.eax = R32(c.fs_base);  // 0041E740 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0041E746 push 0xFFFFFFFF
    Push(c, 0x33B3F0u);  // 0041E748 push 0x33B3F0
    Push(c, c.eax);  // 0041E74D push eax
    W32(c.fs_base, c.esp);  // 0041E74E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 0041E755 sub esp, 0x14
    Push(c, c.esi);  // 0041E758 push esi
    Push(c, 0x2u);  // 0041E759 push 0x02
    CallAt(c, R32(0x92222Cu), 0x0041E761);  // 0041E75B call [0x0092222C]
    c.esi = R32(c.esp + 0x2Cu);  // 0041E761 mov esi, [esp+0x2C]
    c.esp = c.esp + 0x4u;  // 0041E765 add esp, 0x04
    if (c.eax == 0) {  // 0041E76A jnz 0x0041E7D5
        Push(c, 0x82DDA8u);  // 0041E76C push 0x82DDA8
        c.ecx = c.esp + 0x8u;  // 0041E771 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x0041E77A);  // 0041E775 call 0x0011EB50
        Push(c, 0x7F50ACu);  // 0041E77A push 0x7F50AC
        c.ecx = c.esp + 0x2Cu;  // 0041E77F lea ecx, [esp+0x2C]
        W32(c.esp + 0x24u, 0x0u);  // 0041E783 mov dword ptr [esp+0x24], 0x00
        CallAt(c, 0x0011EB50, 0x0041E790);  // 0041E78B call 0x0011EB50
        Push(c, 0x0u);  // 0041E790 push 0x00
        Push(c, 0x0u);  // 0041E792 push 0x00
        c.eax = c.esp + 0xCu;  // 0041E794 lea eax, [esp+0x0C]
        Push(c, c.eax);  // 0041E798 push eax
        c.ecx = c.esp + 0x34u;  // 0041E799 lea ecx, [esp+0x34]
        Push(c, c.ecx);  // 0041E79D push ecx
        W8(c.esp + 0x30u, uint8_t(0x1u));  // 0041E79E mov byte ptr [esp+0x30], 0x01
        CallAt(c, R32(0x9221D0u), 0x0041E7A9);  // 0041E7A3 call [0x009221D0]
        c.esp = c.esp + 0x10u;  // 0041E7A9 add esp, 0x10
        c.ecx = c.esp + 0x28u;  // 0041E7AC lea ecx, [esp+0x28]
        W32(c.esp + 0x10u, c.eax);  // 0041E7B0 mov [esp+0x10], eax
        W8(c.esp + 0x20u, uint8_t(0x0u));  // 0041E7B4 mov byte ptr [esp+0x20], 0x00
        CallAt(c, 0x0011D640, 0x0041E7BE);  // 0041E7B9 call 0x0011D640
        c.ecx = c.esp + 0x4u;  // 0041E7BE lea ecx, [esp+0x04]
        W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 0041E7C2 mov dword ptr [esp+0x20], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x0041E7CF);  // 0041E7CA call 0x0011D640
        c.edx = c.esp + 0x10u;  // 0041E7CF lea edx, [esp+0x10]
        goto loc_0041E841;  // 0041E7D3 jmp 0x0041E841
    }
    if (c.eax != 0x1u) goto loc_0041E84C;  // 0041E7D8 jnz 0x0041E84C
    Push(c, 0x82DDA8u);  // 0041E7DA push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 0041E7DF lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0041E7E8);  // 0041E7E3 call 0x0011EB50
    Push(c, 0x7F508Cu);  // 0041E7E8 push 0x7F508C
    c.ecx = c.esp + 0xCu;  // 0041E7ED lea ecx, [esp+0x0C]
    W32(c.esp + 0x24u, 0x2u);  // 0041E7F1 mov dword ptr [esp+0x24], 0x02
    CallAt(c, 0x0011EB50, 0x0041E7FE);  // 0041E7F9 call 0x0011EB50
    Push(c, 0x0u);  // 0041E7FE push 0x00
    Push(c, 0x0u);  // 0041E800 push 0x00
    c.eax = c.esp + 0x14u;  // 0041E802 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0041E806 push eax
    c.ecx = c.esp + 0x14u;  // 0041E807 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0041E80B push ecx
    W8(c.esp + 0x30u, uint8_t(0x3u));  // 0041E80C mov byte ptr [esp+0x30], 0x03
    CallAt(c, R32(0x9221D0u), 0x0041E817);  // 0041E811 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 0041E817 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 0041E81A lea ecx, [esp+0x08]
    W32(c.esp + 0x14u, c.eax);  // 0041E81E mov [esp+0x14], eax
    W8(c.esp + 0x20u, uint8_t(0x2u));  // 0041E822 mov byte ptr [esp+0x20], 0x02
    CallAt(c, 0x0011D640, 0x0041E82C);  // 0041E827 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 0041E82C lea ecx, [esp+0x0C]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 0041E830 mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0041E83D);  // 0041E838 call 0x0011D640
    c.edx = c.esp + 0x14u;  // 0041E83D lea edx, [esp+0x14]
loc_0041E841:
    Push(c, c.edx);  // 0041E841 push edx
    Push(c, c.esi);  // 0041E842 push esi
    CallAt(c, R32(0x92287Cu), 0x0041E849);  // 0041E843 call [0x0092287C]
    c.esp = c.esp + 0x8u;  // 0041E849 add esp, 0x08
loc_0041E84C:
    Push(c, 0xBB8u);  // 0041E84C push 0xBB8
    Push(c, c.esi);  // 0041E851 push esi
    CallAt(c, R32(0x922B94u), 0x0041E858);  // 0041E852 call [0x00922B94]
    Push(c, c.esi);  // 0041E858 push esi
    CallAt(c, R32(0x922880u), 0x0041E85F);  // 0041E859 call [0x00922880]
    Push(c, 0x461C4000u);  // 0041E85F push 0x461C4000
    Push(c, 0x41C00000u);  // 0041E864 push 0x41C00000
    Push(c, c.esi);  // 0041E869 push esi
    CallAt(c, R32(0x922890u), 0x0041E870);  // 0041E86A call [0x00922890]
    c.esp = c.esp + 0x18u;  // 0041E870 add esp, 0x18
    c.eax = 0x485DE552u;  // 0041E873 mov eax, 0x485DE552
    Push(c, c.eax);  // 0041E878 push eax
    Push(c, c.ecx);  // 0041E879 push ecx
    c.eax = c.esp;  // 0041E87A mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 0041E87C mov [esp+0x30], esp
    W32(c.eax, c.esi);  // 0041E880 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0041E887);  // 0041E882 call 0x0011E570
    Push(c, c.esi);  // 0041E887 push esi
    CallAt(c, R32(0x922540u), 0x0041E88E);  // 0041E888 call [0x00922540]
    c.ecx = R32(c.esp + 0x24u);  // 0041E88E mov ecx, [esp+0x24]
    c.esp = c.esp + 0xCu;  // 0041E892 add esp, 0x0C
    W32(c.fs_base, c.ecx);  // 0041E895 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0041E89C pop esi
    c.esp = c.esp + 0x20u;  // 0041E89D add esp, 0x20
    return Ret(c);  // 0041E8A0 ret
}

// BroLvl_prologue_WaitTill_420BC0 (00420BC0): the texts event3_sherman1; calls Scr_WaitTill, ScrHandle_GetString2B50, ScriptString_Equals, ScriptString_Release, Scr_Wait; the script interface's 0x922890, 0x9221A4, 0x922570, 0x922894, 0x922574; an SEH frame
void BroLvl_prologue_WaitTill_420BC0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00420BC0 push 0xFFFFFFFF
    Push(c, 0x33B5A4u);  // 00420BC2 push 0x33B5A4
    c.eax = R32(c.fs_base);  // 00420BC7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00420BCD push eax
    W32(c.fs_base, c.esp);  // 00420BCE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00420BD5 push ecx
    Push(c, c.ebx);  // 00420BD6 push ebx
    Push(c, c.esi);  // 00420BD7 push esi
    Push(c, c.edi);  // 00420BD8 push edi
    c.edi = R32(c.esp + 0x20u);  // 00420BD9 mov edi, [esp+0x20]
    Push(c, 0x40A00000u);  // 00420BDD push 0x40A00000
    Push(c, 0x0u);  // 00420BE2 push 0x00
    Push(c, c.edi);  // 00420BE4 push edi
    CallAt(c, R32(0x922890u), 0x00420BEB);  // 00420BE5 call [0x00922890]
    Push(c, 0x946D4A3Cu);  // 00420BEB push 0x946D4A3C
    Push(c, c.edi);  // 00420BF0 push edi
    CallAt(c, R32(0x9221A4u), 0x00420BF7);  // 00420BF1 call [0x009221A4]
    Push(c, c.edi);  // 00420BF7 push edi
    CallAt(c, R32(0x922570u), 0x00420BFE);  // 00420BF8 call [0x00922570]
    c.esi = R32(c.esp + 0x3Cu);  // 00420BFE mov esi, [esp+0x3C]
    c.eax = R32(0x922EB4u);  // 00420C02 mov eax, [0x00922EB4]
    c.esp = c.esp + 0x18u;  // 00420C07 add esp, 0x18
    if (c.esi == c.eax) goto loc_00420C88;  // 00420C0C jz 0x00420C88
    if (int32_t(c.esi) == 0) goto loc_00420C88;  // 00420C10 jbe 0x00420C88
    c.eax = R32(0x921CBCu);  // 00420C12 mov eax, [0x00921CBC]
    if (c.eax != 0) {  // 00420C19 jz 0x00420C20
        c.eax = c.eax + 0x4u;  // 00420C1B add eax, 0x04
        goto loc_00420C22;  // 00420C1E jmp 0x00420C22
    }
    c.eax = 0u;  // 00420C20 xor eax, eax
loc_00420C22:
    c.eax = R32(c.eax);  // 00420C22 mov eax, [eax]
    Push(c, c.esi);  // 00420C24 push esi
    Push(c, c.ecx);  // 00420C25 push ecx
    c.ecx = c.esp;  // 00420C26 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 00420C28 mov [esp+0x14], esp
    W32(c.ecx, c.eax);  // 00420C2C mov [ecx], eax
    CallAt(c, 0x0011E570, 0x00420C33);  // 00420C2E call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00420C33 add esp, 0x08
    if (c.esi != 0x4E7DAD4Eu) goto loc_00420CB1;  // 00420C3C jnz 0x00420CB1
    c.ecx = c.esp + 0x24u;  // 00420C3E lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00420C42 push ecx
    c.ecx = c.esp + 0x24u;  // 00420C43 lea ecx, [esp+0x24]
    CallAt(c, 0x00119EF0, 0x00420C4C);  // 00420C47 call 0x00119EF0
    Push(c, 0x7F51E8u);  // 00420C4C push 0x7F51E8
    Push(c, c.eax);  // 00420C51 push eax
    W32(c.esp + 0x20u, 0x0u);  // 00420C52 mov dword ptr [esp+0x20], 0x00
    CallAt(c, 0x0011D7C0, 0x00420C5F);  // 00420C5A call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00420C5F add esp, 0x08
    c.ecx = c.esp + 0x24u;  // 00420C62 lea ecx, [esp+0x24]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00420C66 mov bl, al
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 00420C68 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00420C75);  // 00420C70 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_00420CB1;  // 00420C77 jz 0x00420CB1
    Push(c, 0x3F800000u);  // 00420C79 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00420C83);  // 00420C7E call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00420C83 add esp, 0x04
    goto loc_00420CB1;  // 00420C86 jmp 0x00420CB1
loc_00420C88:
    c.eax = R32(0x921CBCu);  // 00420C88 mov eax, [0x00921CBC]
    if (c.eax != 0) {  // 00420C8F jz 0x00420C96
        c.eax = c.eax + 0x4u;  // 00420C91 add eax, 0x04
        goto loc_00420C98;  // 00420C94 jmp 0x00420C98
    }
    c.eax = 0u;  // 00420C96 xor eax, eax
loc_00420C98:
    c.edx = R32(c.eax);  // 00420C98 mov edx, [eax]
    c.ecx = 0x80FD56D5u;  // 00420C9A mov ecx, 0x80FD56D5
    Push(c, c.ecx);  // 00420C9F push ecx
    Push(c, c.ecx);  // 00420CA0 push ecx
    c.ecx = c.esp;  // 00420CA1 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 00420CA3 mov [esp+0x14], esp
    W32(c.ecx, c.edx);  // 00420CA7 mov [ecx], edx
    CallAt(c, 0x0011E570, 0x00420CAE);  // 00420CA9 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00420CAE add esp, 0x08
loc_00420CB1:
    c.ecx = R32(c.esp + 0x28u);  // 00420CB1 mov ecx, [esp+0x28]
    W32(c.esp + 0x28u, c.ecx);  // 00420CB5 mov [esp+0x28], ecx
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 00420CB9 movss xmm0, dword ptr [esp+0x28]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 00420CC6 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00420CCA jnp 0x00420CD5
        Push(c, c.ecx);  // 00420CCC push ecx
        CallAt(c, 0x0011E4F0, 0x00420CD2);  // 00420CCD call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 00420CD2 add esp, 0x04
    }
    Push(c, 0x41200000u);  // 00420CD5 push 0x41200000
    Push(c, c.edi);  // 00420CDA push edi
    CallAt(c, R32(0x922894u), 0x00420CE1);  // 00420CDB call [0x00922894]
    Push(c, c.edi);  // 00420CE1 push edi
    CallAt(c, R32(0x922574u), 0x00420CE8);  // 00420CE2 call [0x00922574]
    c.ecx = R32(c.esp + 0x1Cu);  // 00420CE8 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0xCu;  // 00420CEC add esp, 0x0C
    c.edi = Pop(c);  // 00420CEF pop edi
    c.esi = Pop(c);  // 00420CF0 pop esi
    W32(c.fs_base, c.ecx);  // 00420CF1 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00420CF8 pop ebx
    c.esp = c.esp + 0x10u;  // 00420CF9 add esp, 0x10
    return Ret(c);  // 00420CFC ret
}

// BroLvl_prologue_RunOnLoop_4240F0 (004240F0): a piece of FUN_00423f80 (+0x170); calls ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, ScriptString_Copy, BroScr_HandleNoteTracks, ScriptString_Release; the script interface's 0x922188, 0x9225E4; a loop; no return of its own (runs on or jumps on)
void BroLvl_prologue_RunOnLoop_4240F0(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 004240F0 push ecx
    c.eax = R32(0x921CBCu);  // 004240F1 mov eax, [0x00921CBC]
    ua = c.eax;
    Push(c, c.ebx);  // 004240F8 push ebx
    Push(c, c.ebp);  // 004240F9 push ebp
    Push(c, c.esi);  // 004240FA push esi
    Push(c, c.edi);  // 004240FB push edi
    if (ua != 0) {  // 004240FC jz 0x00424103
        c.eax = c.eax + 0x4u;  // 004240FE add eax, 0x04
        goto loc_00424105;  // 00424101 jmp 0x00424105
    }
    c.eax = 0u;  // 00424103 xor eax, eax
loc_00424105:
    c.eax = R32(c.eax);  // 00424105 mov eax, [eax]
    Push(c, 0x88BCBB2Du);  // 00424107 push 0x88BCBB2D
    Push(c, c.eax);  // 0042410C push eax
    CallAt(c, R32(0x922188u), 0x00424113);  // 0042410D call [0x00922188]
    c.eax = R32(c.esp + 0x28u);  // 00424113 mov eax, [esp+0x28]
    c.esp = c.esp + 0x8u;  // 00424117 add esp, 0x08
    if (c.eax == 0x1u) {  // 0042411D jnz 0x00424130
        c.eax = R32(0x8C5AE8u);  // 0042411F mov eax, [0x008C5AE8]
        c.ebp = R32(0x8C5ADCu);  // 00424124 mov ebp, [0x008C5ADC]
        W32(c.esp + 0x20u, c.eax);  // 0042412A mov [esp+0x20], eax
        goto loc_00424140;  // 0042412E jmp 0x00424140
    }
    c.ecx = R32(0x8C5B00u);  // 00424130 mov ecx, [0x008C5B00]
    c.ebp = R32(0x8C5AF4u);  // 00424136 mov ebp, [0x008C5AF4]
    W32(c.esp + 0x20u, c.ecx);  // 0042413C mov [esp+0x20], ecx
loc_00424140:
    c.esi = R32(c.esp + 0x18u);  // 00424140 mov esi, [esp+0x18]
    Push(c, c.esi);  // 00424144 push esi
    CallAt(c, 0x0011DB20, 0x0042414A);  // 00424145 call 0x0011DB20
    c.edi = c.eax;  // 0042414A mov edi, eax
    c.esp = c.esp + 0x4u;  // 0042414C add esp, 0x04
    if (c.edi == 0) {  // 00424151 jnz 0x00424158
        c.edi = 0x922E94u;  // 00424153 mov edi, 0x922E94
    }
    Push(c, 0x408E5187u);  // 00424158 push 0x408E5187
    c.ecx = c.edi;  // 0042415D mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00424164);  // 0042415F call 0x0011DB70
    if (c.eax == 0) {  // 00424166 jnz 0x0042417A
        c.eax = R32(0x922EC0u);  // 00424168 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0042416D push eax
        Push(c, 0x408E5187u);  // 0042416E push 0x408E5187
        c.ecx = c.edi;  // 00424173 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0042417A);  // 00424175 call 0x0011EA10
    }
    c.ebx = R32(c.esp + 0x1Cu);  // 0042417A mov ebx, [esp+0x1C]
    W32(c.eax, 0x0u);  // 0042417E mov dword ptr [eax], 0x00
    c.edi = 0xB7F3F874u;  // 00424184 mov edi, 0xB7F3F874
    c.esp = c.esp;  // 00424189 lea esp, [esp]
loc_00424190:
    c.edx = R32(0x8C5B3Cu);  // 00424190 mov edx, [0x008C5B3C]
    Push(c, 0x1u);  // 00424196 push 0x01
    Push(c, 0x3F800000u);  // 00424198 push 0x3F800000
    Push(c, 0x3E4CCCCDu);  // 0042419D push 0x3E4CCCCD
    Push(c, 0x3F800000u);  // 004241A2 push 0x3F800000
    Push(c, c.edx);  // 004241A7 push edx
    Push(c, c.ebp);  // 004241A8 push ebp
    Push(c, 0xB7F3F874u);  // 004241A9 push 0xB7F3F874
    Push(c, c.ebx);  // 004241AE push ebx
    CallAt(c, R32(0x9225E4u), 0x004241B5);  // 004241AF call [0x009225E4]
    c.eax = R32(0x8C5B3Cu);  // 004241B5 mov eax, [0x008C5B3C]
    c.ecx = R32(c.esp + 0x40u);  // 004241BA mov ecx, [esp+0x40]
    Push(c, 0x1u);  // 004241BE push 0x01
    Push(c, 0x3F800000u);  // 004241C0 push 0x3F800000
    Push(c, 0x3E4CCCCDu);  // 004241C5 push 0x3E4CCCCD
    Push(c, 0x3F800000u);  // 004241CA push 0x3F800000
    Push(c, c.eax);  // 004241CF push eax
    Push(c, c.ecx);  // 004241D0 push ecx
    Push(c, 0xB7F3F874u);  // 004241D1 push 0xB7F3F874
    Push(c, c.esi);  // 004241D6 push esi
    CallAt(c, R32(0x9225E4u), 0x004241DD);  // 004241D7 call [0x009225E4]
    c.esp = c.esp + 0x3Cu;  // 004241DD add esp, 0x3C
    c.ecx = c.esp;  // 004241E0 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 004241E2 mov [esp+0x14], esp
    Push(c, 0x922E90u);  // 004241E6 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x004241F0);  // 004241EB call 0x0011D5E0
    Push(c, 0x0u);  // 004241F0 push 0x00
    Push(c, c.edi);  // 004241F2 push edi
    Push(c, c.ecx);  // 004241F3 push ecx
    c.eax = c.esp;  // 004241F4 mov eax, esp
    c.edx = c.esp + 0x28u;  // 004241F6 lea edx, [esp+0x28]
    W32(c.esp + 0x20u, c.esp);  // 004241FA mov [esp+0x20], esp
    Push(c, c.edx);  // 004241FE push edx
    W32(c.eax, c.esi);  // 004241FF mov [eax], esi
    CallAt(c, 0x001ADA20, 0x00424206);  // 00424201 call 0x001ADA20
    c.esp = c.esp + 0x14u;  // 00424206 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 00424209 lea ecx, [esp+0x18]
    CallAt(c, 0x0011D640, 0x00424212);  // 0042420D call 0x0011D640
    goto loc_00424190;  // 00424212 jmp 0x00424190
}

// BroLvl_prologue_Wait_4248A0 (004248A0): calls ScrHandle_GetString2B48, ScriptString_Release, Scr_Wait; the script interface's 0x9227C0, 0x922574, 0x9221C4, 0x922B20, 0x9227B8, 0x9227A4, 0x922214, 0x922540; an SEH frame
void BroLvl_prologue_Wait_4248A0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004248A0 push 0xFFFFFFFF
    Push(c, 0x33B745u);  // 004248A2 push 0x33B745
    c.eax = R32(c.fs_base);  // 004248A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004248AD push eax
    W32(c.fs_base, c.esp);  // 004248AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x40u;  // 004248B5 sub esp, 0x40
    Push(c, c.esi);  // 004248B8 push esi
    c.esi = R32(c.esp + 0x54u);  // 004248B9 mov esi, [esp+0x54]
    Push(c, c.edi);  // 004248BD push edi
    Push(c, c.esi);  // 004248BE push esi
    CallAt(c, R32(0x9227C0u), 0x004248C5);  // 004248BF call [0x009227C0]
    Push(c, c.esi);  // 004248C5 push esi
    CallAt(c, R32(0x922574u), 0x004248CC);  // 004248C6 call [0x00922574]
    c.esp = c.esp + 0x8u;  // 004248CC add esp, 0x08
    c.eax = c.esp + 0x8u;  // 004248CF lea eax, [esp+0x08]
    Push(c, c.eax);  // 004248D3 push eax
    c.ecx = c.esp + 0x5Cu;  // 004248D4 lea ecx, [esp+0x5C]
    CallAt(c, 0x00119E50, 0x004248DD);  // 004248D8 call 0x00119E50
    Push(c, 0x0u);  // 004248DD push 0x00
    Push(c, 0x0u);  // 004248DF push 0x00
    Push(c, 0x0u);  // 004248E1 push 0x00
    Push(c, 0xD786B4Cu);  // 004248E3 push 0xD786B4C
    Push(c, c.eax);  // 004248E8 push eax
    W32(c.esp + 0x64u, 0x0u);  // 004248E9 mov dword ptr [esp+0x64], 0x00
    CallAt(c, R32(0x9221C4u), 0x004248F7);  // 004248F1 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004248F7 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 004248FA lea ecx, [esp+0x08]
    c.edi = c.eax;  // 004248FE mov edi, eax
    W32(c.esp + 0x50u, 0xFFFFFFFFu);  // 00424900 mov dword ptr [esp+0x50], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0042490D);  // 00424908 call 0x0011D640
    c.ecx = c.esp + 0x24u;  // 0042490D lea ecx, [esp+0x24]
    Push(c, c.edi);  // 00424911 push edi
    Push(c, c.ecx);  // 00424912 push ecx
    CallAt(c, R32(0x922B20u), 0x00424919);  // 00424913 call [0x00922B20]
    c.edx = R32(c.eax);  // 00424919 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0042491B mov ecx, [eax+0x04]
    W32(c.esp + 0x14u, c.edx);  // 0042491E mov [esp+0x14], edx
    c.edx = R32(c.eax + 0x8u);  // 00424922 mov edx, [eax+0x08]
    c.eax = c.esp + 0x44u;  // 00424925 lea eax, [esp+0x44]
    Push(c, c.esi);  // 00424929 push esi
    Push(c, c.eax);  // 0042492A push eax
    W32(c.esp + 0x20u, c.ecx);  // 0042492B mov [esp+0x20], ecx
    W32(c.esp + 0x24u, c.edx);  // 0042492F mov [esp+0x24], edx
    CallAt(c, R32(0x922B20u), 0x00424939);  // 00424933 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00424939 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0042493B mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0042493E mov eax, [eax+0x08]
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 00424941 movss xmm0, dword ptr [esp+0x1C]
    W32(c.esp + 0x28u, c.ecx);  // 00424947 mov [esp+0x28], ecx
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x28u);  // 0042494B subss xmm0, [esp+0x28]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00424951 movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 00424957 movss xmm0, dword ptr [esp+0x20]
    c.ecx = R32(c.esp + 0x34u);  // 0042495D mov ecx, [esp+0x34]
    Push(c, 0x0u);  // 00424961 push 0x00
    W32(c.esp + 0x30u, c.edx);  // 00424963 mov [esp+0x30], edx
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x30u);  // 00424967 subss xmm0, [esp+0x30]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0042496D movss [esp+0x3C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 00424973 movss xmm0, dword ptr [esp+0x28]
    c.edx = R32(c.esp + 0x3Cu);  // 00424979 mov edx, [esp+0x3C]
    Push(c, 0x0u);  // 0042497D push 0x00
    W32(c.esp + 0x38u, c.eax);  // 0042497F mov [esp+0x38], eax
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x38u);  // 00424983 subss xmm0, [esp+0x38]
    W32(c.esp + 0x48u, c.ecx);  // 00424989 mov [esp+0x48], ecx
    Push(c, 0x41400000u);  // 0042498D push 0x41400000
    c.ecx = c.esp + 0x4Cu;  // 00424992 lea ecx, [esp+0x4C]
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00424996 movss [esp+0x48], xmm0
    c.eax = R32(c.esp + 0x48u);  // 0042499C mov eax, [esp+0x48]
    Push(c, c.ecx);  // 004249A0 push ecx
    Push(c, c.esi);  // 004249A1 push esi
    W32(c.esp + 0x58u, c.edx);  // 004249A2 mov [esp+0x58], edx
    W32(c.esp + 0x5Cu, c.eax);  // 004249A6 mov [esp+0x5C], eax
    CallAt(c, R32(0x9227B8u), 0x004249B0);  // 004249AA call [0x009227B8]
    Push(c, 0x41400000u);  // 004249B0 push 0x41400000
    c.edx = c.esp + 0x58u;  // 004249B5 lea edx, [esp+0x58]
    Push(c, c.edx);  // 004249B9 push edx
    Push(c, c.esi);  // 004249BA push esi
    CallAt(c, R32(0x9227A4u), 0x004249C1);  // 004249BB call [0x009227A4]
    Push(c, 0x40C00000u);  // 004249C1 push 0x40C00000
    CallAt(c, 0x0011E4F0, 0x004249CB);  // 004249C6 call 0x0011E4F0
    Push(c, c.edi);  // 004249CB push edi
    CallAt(c, R32(0x922214u), 0x004249D2);  // 004249CC call [0x00922214]
    c.esp = c.esp + 0x38u;  // 004249D2 add esp, 0x38
    if (c.eax != 0) {  // 004249D7 jz 0x004249E3
        Push(c, c.edi);  // 004249D9 push edi
        CallAt(c, R32(0x922540u), 0x004249E0);  // 004249DA call [0x00922540]
        c.esp = c.esp + 0x4u;  // 004249E0 add esp, 0x04
    }
    Push(c, c.esi);  // 004249E3 push esi
    CallAt(c, R32(0x922540u), 0x004249EA);  // 004249E4 call [0x00922540]
    c.ecx = R32(c.esp + 0x4Cu);  // 004249EA mov ecx, [esp+0x4C]
    c.esp = c.esp + 0x4u;  // 004249EE add esp, 0x04
    c.edi = Pop(c);  // 004249F1 pop edi
    c.esi = Pop(c);  // 004249F2 pop esi
    W32(c.fs_base, c.ecx);  // 004249F3 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x4Cu;  // 004249FA add esp, 0x4C
    return Ret(c);  // 004249FD ret
}

// BroLvl_prologue_WaitNotifyLoop_425019 (00425019): a piece of FUN_00424fc0 (+0x59); the texts rotatedone; calls BroLvl_prologue_UpdatePitchField, ScrField_pitch, ScrWait_NotifyName; the script interface's 0x922230, 0x9227A8; a loop; no return of its own (runs on or jumps on)
void BroLvl_prologue_WaitNotifyLoop_425019(X86Context& c) {
    c.esp = c.esp;  // 00425019 lea esp, [esp]
loc_00425020:
    Push(c, 0x41A00000u);  // 00425020 push 0x41A00000
    CallAt(c, R32(0x922230u), 0x0042502B);  // 00425025 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EB98u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0042502B fadd [0x0083EB98]
    Push(c, 0x40400000u);  // 00425031 push 0x40400000
    FstpF(c, c.esp + 0x50u);  // 00425036 fstp [esp+0x50]
    CallAt(c, R32(0x922230u), 0x00425040);  // 0042503A call [0x00922230]
    { uint32_t ea = (uint32_t)(0x7BD0C8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00425040 fadd [0x007BD0C8]
    Push(c, 0x3F000000u);  // 00425046 push 0x3F000000
    FstpF(c, c.esp + 0x24u);  // 0042504B fstp [esp+0x24]
    CallAt(c, R32(0x922230u), 0x00425055);  // 0042504F call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00425055 fadd [0x0083EB24]
    c.esp = c.esp + 0xCu;  // 0042505B add esp, 0x0C
    FstpF(c, c.esp + 0x10u);  // 0042505E fstp [esp+0x10]
    c.edi = R32(c.esp + 0x10u);  // 00425062 mov edi, [esp+0x10]
    W32(c.esp + 0x14u, c.edi);  // 00425066 mov [esp+0x14], edi
    x87_push(c, double(F(c.esp + 0x14u)));  // 0042506A fld [esp+0x14]
    { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0042506E fmul [0x0083EB24]
    Push(c, c.edi);  // 00425074 push edi
    Push(c, c.ecx);  // 00425075 push ecx
    c.eax = c.esp;  // 00425076 mov eax, esp
    FstpF(c, c.esp + 0x24u);  // 00425078 fstp [esp+0x24]
    W32(c.eax, c.esi);  // 0042507C mov [eax], esi
    CallAt(c, 0x0041EAC0, 0x00425083);  // 0042507E call 0x0041EAC0
    c.esp = c.esp + 0x4u;  // 00425083 add esp, 0x04
    c.eax = c.esp;  // 00425086 mov eax, esp
    W32(c.eax, c.esi);  // 00425088 mov [eax], esi
    CallAt(c, 0x0012BB80, 0x0042508F);  // 0042508A call 0x0012BB80
    LoadSS(c, 0, R32(c.eax));  // 0042508F movss xmm0, dword ptr [eax]
    c.ebx = R32(c.esp + 0x20u);  // 00425093 mov ebx, [esp+0x20]
    c.ebp = R32(c.esp + 0x1Cu);  // 00425097 mov ebp, [esp+0x1C]
    LoadSS(c, 1, R32(0x83EC5Cu));  // 0042509B movss xmm1, dword ptr [0x0083EC5C]
    c.ecx = R32(c.esp + 0x4Cu);  // 004250A3 mov ecx, [esp+0x4C]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 004250A7 movss [esp+0x24], xmm0
    Push(c, c.ebx);  // 004250AD push ebx
    Push(c, c.ebx);  // 004250AE push ebx
    W32(c.esp + 0x20u, c.ebp);  // 004250AF mov [esp+0x20], ebp
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 004250B3 movss xmm0, dword ptr [esp+0x20]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 004250B9 mulss xmm0, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x3Cu));  // 004250BD addss xmm0, [esp+0x3C]
    Push(c, c.edi);  // 004250C3 push edi
    c.edx = c.esp + 0x30u;  // 004250C4 lea edx, [esp+0x30]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 004250C8 movss [esp+0x34], xmm0
    W32(c.esp + 0x24u, c.ecx);  // 004250CE mov [esp+0x24], ecx
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 004250D2 movss xmm0, dword ptr [esp+0x24]
    Push(c, c.edx);  // 004250D8 push edx
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 004250D9 mulss xmm0, xmm1
    Push(c, c.esi);  // 004250DD push esi
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 004250DE movss [esp+0x40], xmm0
    CallAt(c, R32(0x9227A8u), 0x004250EA);  // 004250E4 call [0x009227A8]
    c.esp = c.esp + 0x18u;  // 004250EA add esp, 0x18
    Push(c, 0x83ABC8u);  // 004250ED push 0x83ABC8
    Push(c, c.ecx);  // 004250F2 push ecx
    c.eax = c.esp;  // 004250F3 mov eax, esp
    W32(c.eax, c.esi);  // 004250F5 mov [eax], esi
    CallAt(c, 0x0011E750, 0x004250FC);  // 004250F7 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 004250FC add esp, 0x08
    Push(c, c.edi);  // 004250FF push edi
    Push(c, c.ecx);  // 00425100 push ecx
    c.eax = c.esp;  // 00425101 mov eax, esp
    W32(c.eax, c.esi);  // 00425103 mov [eax], esi
    CallAt(c, 0x0041EAC0, 0x0042510A);  // 00425105 call 0x0041EAC0
    LoadSS(c, 1, R32(0x83EBA8u));  // 0042510A movss xmm1, dword ptr [0x0083EBA8]
    c.eax = R32(c.esp + 0x50u);  // 00425112 mov eax, [esp+0x50]
    W32(c.esp + 0x1Cu, c.ebp);  // 00425116 mov [esp+0x1C], ebp
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 0042511A movss xmm0, dword ptr [esp+0x1C]
    Push(c, c.ebx);  // 00425120 push ebx
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00425121 mulss xmm0, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x3Cu));  // 00425125 addss xmm0, [esp+0x3C]
    Push(c, c.ebx);  // 0042512B push ebx
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0042512C movss [esp+0x34], xmm0
    W32(c.esp + 0x24u, c.eax);  // 00425132 mov [esp+0x24], eax
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 00425136 movss xmm0, dword ptr [esp+0x24]
    Push(c, c.edi);  // 0042513C push edi
    c.ecx = c.esp + 0x34u;  // 0042513D lea ecx, [esp+0x34]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00425141 mulss xmm0, xmm1
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00425145 movss [esp+0x3C], xmm0
    Push(c, c.ecx);  // 0042514B push ecx
    Push(c, c.esi);  // 0042514C push esi
    CallAt(c, R32(0x9227A8u), 0x00425153);  // 0042514D call [0x009227A8]
    c.esp = c.esp + 0x1Cu;  // 00425153 add esp, 0x1C
    Push(c, 0x83ABC8u);  // 00425156 push 0x83ABC8
    Push(c, c.ecx);  // 0042515B push ecx
    c.eax = c.esp;  // 0042515C mov eax, esp
    W32(c.eax, c.esi);  // 0042515E mov [eax], esi
    CallAt(c, 0x0011E750, 0x00425165);  // 00425160 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 00425165 add esp, 0x08
    goto loc_00425020;  // 00425168 jmp 0x00425020
}

// BroLvl_prologue_WaitFramesLoop_42C5B0 (0042C5B0): the texts event3_lookat_explosion; calls ScriptString_FromText, Scr_GetArgStrings, ScriptString_Release, DynArray_Resize, Scr_WaitFrames, Scr_Free; the script interface's 0x922928, 0x92216C; a loop; an SEH frame
void BroLvl_prologue_WaitFramesLoop_42C5B0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0042C5B0 push 0xFFFFFFFF
    Push(c, 0x33BD51u);  // 0042C5B2 push 0x33BD51
    c.eax = R32(c.fs_base);  // 0042C5B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0042C5BD push eax
    W32(c.fs_base, c.esp);  // 0042C5BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 0042C5C5 sub esp, 0x10
    Push(c, c.ebx);  // 0042C5C8 push ebx
    c.ebx = 0u;  // 0042C5C9 xor ebx, ebx
    Push(c, c.esi);  // 0042C5CB push esi
    W32(c.esp + 0xCu, c.ebx);  // 0042C5CC mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 0042C5D0 mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 0042C5D4 mov [esp+0x14], ebx
    Push(c, 0x7F6238u);  // 0042C5D8 push 0x7F6238
    c.ecx = c.esp + 0xCu;  // 0042C5DD lea ecx, [esp+0x0C]
    W32(c.esp + 0x24u, c.ebx);  // 0042C5E1 mov [esp+0x24], ebx
    CallAt(c, 0x0011EB50, 0x0042C5EA);  // 0042C5E5 call 0x0011EB50
    Push(c, c.ebx);  // 0042C5EA push ebx
    c.ecx = c.esp + 0x10u;  // 0042C5EB lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0042C5EF push ecx
    c.eax = 0xD786B4Cu;  // 0042C5F0 mov eax, 0xD786B4C
    Push(c, c.eax);  // 0042C5F5 push eax
    c.edx = c.esp + 0x14u;  // 0042C5F6 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0042C5FA push edx
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 0042C5FB mov byte ptr [esp+0x30], 0x01
    CallAt(c, 0x0011F5D0, 0x0042C605);  // 0042C600 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0042C605 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 0042C608 lea ecx, [esp+0x08]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 0042C60C mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x0042C615);  // 0042C610 call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 0042C615 mov ecx, [esp+0x14]
    c.eax = 0u;  // 0042C619 xor eax, eax
    c.esi = 0u;  // 0042C61B xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 0042C61F setnle al
    if (c.eax == c.ebx) goto loc_0042C697;  // 0042C624 jz 0x0042C697
    Push(c, c.edi);  // 0042C626 push edi
loc_0042C627:
    if (c.esi < c.ecx) {  // 0042C629 jnb 0x0042C634
        c.eax = R32(c.esp + 0x10u);  // 0042C62B mov eax, [esp+0x10]
        c.eax = c.eax + c.esi * 4;  // 0042C62F lea eax, [eax+esi*4]
        goto loc_0042C64C;  // 0042C632 jmp 0x0042C64C
    }
    c.eax = c.esi + 0x1u;  // 0042C634 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 0042C637 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 0042C63A push ecx
    Push(c, c.eax);  // 0042C63B push eax
    c.ecx = c.esp + 0x18u;  // 0042C63C lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x0042C645);  // 0042C640 call 0x00015A90
    c.edx = R32(c.esp + 0x10u);  // 0042C645 mov edx, [esp+0x10]
    c.eax = c.edx + c.esi * 4;  // 0042C649 lea eax, [edx+esi*4]
loc_0042C64C:
    c.edi = R32(c.eax);  // 0042C64C mov edi, [eax]
    Push(c, 0xCu);  // 0042C64E push 0x0C
    CallAt(c, R32(0x922928u), 0x0042C656);  // 0042C650 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0042C656 add esp, 0x04
    if (c.eax != c.ebx) {  // 0042C65B jz 0x0042C66F
        W32(c.eax, 0x7F5BA0u);  // 0042C65D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x41D360u);  // 0042C663 mov dword ptr [eax+0x04], 0x41D360
        W32(c.eax + 0x8u, c.edi);  // 0042C66A mov [eax+0x08], edi
        goto loc_0042C671;  // 0042C66D jmp 0x0042C671
    }
    c.eax = 0u;  // 0042C66F xor eax, eax
loc_0042C671:
    Push(c, c.ebx);  // 0042C671 push ebx
    Push(c, c.eax);  // 0042C672 push eax
    Push(c, c.edi);  // 0042C673 push edi
    Push(c, c.ebx);  // 0042C674 push ebx
    Push(c, c.ebx);  // 0042C675 push ebx
    Push(c, c.ebx);  // 0042C676 push ebx
    CallAt(c, R32(0x92216Cu), 0x0042C67D);  // 0042C677 call [0x0092216C]
    Push(c, c.ebx);  // 0042C67D push ebx
    CallAt(c, 0x0011E540, 0x0042C683);  // 0042C67E call 0x0011E540
    c.ecx = R32(c.esp + 0x34u);  // 0042C683 mov ecx, [esp+0x34]
    c.esp = c.esp + 0x1Cu;  // 0042C687 add esp, 0x1C
    c.esi = c.esi + 1u;  // 0042C68A inc esi
    c.eax = 0u;  // 0042C68B xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 0042C68F setl al
    if (c.eax != c.ebx) goto loc_0042C627;  // 0042C694 jnz 0x0042C627
    c.edi = Pop(c);  // 0042C696 pop edi
loc_0042C697:
    c.eax = R32(c.esp + 0xCu);  // 0042C697 mov eax, [esp+0x0C]
    c.esi = Pop(c);  // 0042C69B pop esi
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 0042C69E mov dword ptr [esp+0x1C], 0xFFFFFFFF
    c.ebx = Pop(c);  // 0042C6A6 pop ebx
    if (ua != ub) {  // 0042C6A7 jz 0x0042C6B2
        Push(c, c.eax);  // 0042C6A9 push eax
        CallAt(c, 0x002F5E10, 0x0042C6AF);  // 0042C6AA call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0042C6AF add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x10u);  // 0042C6B2 mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 0042C6B6 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 0042C6BD add esp, 0x1C
    return Ret(c);  // 0042C6C0 ret
}

// BroLvl_prologue_RunOnLoop_431E90 (00431E90): calls DynArray_Resize, FUN_00427bd0; the script interface's 0x922B20, 0x92226C; a loop
void BroLvl_prologue_RunOnLoop_431E90(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    c.esp = c.esp - 0x34u;  // 00431E90 sub esp, 0x34
    c.ecx = R32(0x921CBCu);  // 00431E93 mov ecx, [0x00921CBC]
    c.eax = R32(c.ecx + 0x888u);  // 00431E99 mov eax, [ecx+0x888]
    LoadSS(c, 0, R32(0x83EE84u));  // 00431E9F movss xmm0, dword ptr [0x0083EE84]
    Push(c, c.ebp);  // 00431EA7 push ebp
    c.ebp = R32(0x922EC0u);  // 00431EA8 mov ebp, [0x00922EC0]
    c.edx = 0u;  // 00431EAE xor edx, edx
    Push(c, c.esi);  // 00431EB0 push esi
    c.esi = 0u;  // 00431EB1 xor esi, esi
    SetLow8(c.edx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 00431EB5 setnle dl
    Push(c, c.edi);  // 00431EB8 push edi
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00431EB9 movss [esp+0x0C], xmm0
    c.eax = c.edx;  // 00431EBF mov eax, edx
    if (c.eax == 0) goto loc_00431FA0;  // 00431EC3 jz 0x00431FA0
    c.eax = R32(c.esp + 0xCu);  // 00431EC9 mov eax, [esp+0x0C]
    W32(c.esp + 0xCu, c.eax);  // 00431ECD mov [esp+0x0C], eax
loc_00431ED1:
    c.ecx = R32(0x921CD0u);  // 00431ED1 mov ecx, [0x00921CD0]
    Push(c, c.ecx);  // 00431ED7 push ecx
    c.edx = c.esp + 0x2Cu;  // 00431ED8 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 00431EDC push edx
    CallAt(c, R32(0x922B20u), 0x00431EE3);  // 00431EDD call [0x00922B20]
    c.ecx = R32(c.eax);  // 00431EE3 mov ecx, [eax]
    c.edi = R32(0x921CBCu);  // 00431EE5 mov edi, [0x00921CBC]
    W32(c.esp + 0x18u, c.ecx);  // 00431EEB mov [esp+0x18], ecx
    c.edx = R32(c.eax + 0x4u);  // 00431EEF mov edx, [eax+0x04]
    W32(c.esp + 0x1Cu, c.edx);  // 00431EF2 mov [esp+0x1C], edx
    c.eax = R32(c.eax + 0x8u);  // 00431EF6 mov eax, [eax+0x08]
    c.edi = c.edi + 0x880u;  // 00431EF9 add edi, 0x880
    W32(c.esp + 0x20u, c.eax);  // 00431EFF mov [esp+0x20], eax
    c.eax = R32(c.edi + 0x8u);  // 00431F03 mov eax, [edi+0x08]
    c.esp = c.esp + 0x8u;  // 00431F06 add esp, 0x08
    if (c.esi < c.eax) {  // 00431F0B jnb 0x00431F14
        c.ecx = R32(c.edi);  // 00431F0D mov ecx, [edi]
        c.eax = c.ecx + c.esi * 4;  // 00431F0F lea eax, [ecx+esi*4]
        goto loc_00431F28;  // 00431F12 jmp 0x00431F28
    }
    c.eax = c.esi + 0x1u;  // 00431F14 lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 00431F17 lea edx, [eax+0x03]
    Push(c, c.edx);  // 00431F1A push edx
    Push(c, c.eax);  // 00431F1B push eax
    c.ecx = c.edi;  // 00431F1C mov ecx, edi
    CallAt(c, 0x00015A90, 0x00431F23);  // 00431F1E call 0x00015A90
    c.eax = R32(c.edi);  // 00431F23 mov eax, [edi]
    c.eax = c.eax + c.esi * 4;  // 00431F25 lea eax, [eax+esi*4]
loc_00431F28:
    c.ecx = R32(c.eax);  // 00431F28 mov ecx, [eax]
    Push(c, c.ecx);  // 00431F2A push ecx
    c.edx = c.esp + 0x38u;  // 00431F2B lea edx, [esp+0x38]
    Push(c, c.edx);  // 00431F2F push edx
    CallAt(c, R32(0x922B20u), 0x00431F36);  // 00431F30 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00431F36 mov ecx, [eax]
    W32(c.esp + 0x24u, c.ecx);  // 00431F38 mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x4u);  // 00431F3C mov edx, [eax+0x04]
    W32(c.esp + 0x28u, c.edx);  // 00431F3F mov [esp+0x28], edx
    c.eax = R32(c.eax + 0x8u);  // 00431F43 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x18u;  // 00431F46 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00431F4A push ecx
    c.edx = c.esp + 0x28u;  // 00431F4B lea edx, [esp+0x28]
    Push(c, c.edx);  // 00431F4F push edx
    W32(c.esp + 0x34u, c.eax);  // 00431F50 mov [esp+0x34], eax
    CallAt(c, R32(0x92226Cu), 0x00431F5A);  // 00431F54 call [0x0092226C]
    x87_push(c, double(F(c.esp + 0x1Cu)));  // 00431F5A fld [esp+0x1C]
    c.esp = c.esp + 0x10u;  // 00431F5E add esp, 0x10
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00431F61 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00431F63 fstp st0
    if (da > db) {  // 00431F65 jbe 0x00431F6E
        c.eax = 0x1u;  // 00431F67 mov eax, 0x01
        goto loc_00431F70;  // 00431F6C jmp 0x00431F70
    }
    c.eax = 0u;  // 00431F6E xor eax, eax
loc_00431F70:
    c.ecx = R32(0x921CBCu);  // 00431F70 mov ecx, [0x00921CBC]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00431F76 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 00431F81 lahf
    ua = EvenParity((c.eax >> 8) & 0x44u) ? 1u : 0u;  // 00431F82 test ah, 0x44 (parity kept for the cmovp)
    c.eax = R32(c.ecx + 0x888u);  // 00431F85 mov eax, [ecx+0x888]
    if (ua) c.ebp = c.esi;  // 00431F8B cmovp ebp, esi
    c.edx = 0u;  // 00431F8E xor edx, edx
    c.esi = c.esi + 1u;  // 00431F90 inc esi
    SetLow8(c.edx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 00431F93 setl dl
    c.eax = c.edx;  // 00431F96 mov eax, edx
    if (c.eax != 0) goto loc_00431ED1;  // 00431F9A jnz 0x00431ED1
loc_00431FA0:
    c.eax = R32(c.ecx + 0x888u);  // 00431FA0 mov eax, [ecx+0x888]
    ua = c.ebp; ub = c.eax;
    c.esi = c.ecx + 0x880u;  // 00431FA8 lea esi, [ecx+0x880]
    if (ua >= ub) {  // 00431FAE jb 0x00431FBF
        c.ecx = c.ebp + 0x4u;  // 00431FB0 lea ecx, [ebp+0x04]
        Push(c, c.ecx);  // 00431FB3 push ecx
        c.edx = c.ebp + 0x1u;  // 00431FB4 lea edx, [ebp+0x01]
        Push(c, c.edx);  // 00431FB7 push edx
        c.ecx = c.esi;  // 00431FB8 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00431FBF);  // 00431FBA call 0x00015A90
    }
    c.ecx = R32(c.esp + 0x4Cu);  // 00431FBF mov ecx, [esp+0x4C]
    c.edx = R32(c.esp + 0x48u);  // 00431FC3 mov edx, [esp+0x48]
    c.eax = R32(c.esi);  // 00431FC7 mov eax, [esi]
    Push(c, c.ecx);  // 00431FC9 push ecx
    Push(c, c.edx);  // 00431FCA push edx
    c.eax = c.eax + c.ebp * 4;  // 00431FCB lea eax, [eax+ebp*4]
    c.eax = R32(c.eax);  // 00431FCE mov eax, [eax]
    Push(c, c.ecx);  // 00431FD0 push ecx
    c.ecx = c.esp;  // 00431FD1 mov ecx, esp
    W32(c.ecx, c.eax);  // 00431FD3 mov [ecx], eax
    CallAt(c, 0x00427BD0, 0x00431FDA);  // 00431FD5 call 0x00427BD0
    c.esp = c.esp + 0xCu;  // 00431FDA add esp, 0x0C
    c.edi = Pop(c);  // 00431FDD pop edi
    c.esi = Pop(c);  // 00431FDE pop esi
    c.ebp = Pop(c);  // 00431FDF pop ebp
    c.esp = c.esp + 0x34u;  // 00431FE0 add esp, 0x34
    return Ret(c);  // 00431FE3 ret
}

// BroLvl_prologue_Event4BazookaTeam_WaitNotifyLoop_435ACD (00435ACD): a piece of BroLvl_prologue_Event4BazookaTeam (+0x7D); the texts finished spawning, PRO_E04L03_BLO_GetOuttaTh; calls DynArray_Resize, ScrWait_NotifyName, Scr_Wait, ScriptString_FromText, Scr_StartThread_ent_str_PROLOGUE, ScriptString_Release, Scr_WaitTill, Scr_Free; the script interface's 0x922520, 0x922DF4, 0x922D14, 0x922E0C, 0x92255C, 0x922928, 0x92216C; a loop
void BroLvl_prologue_Event4BazookaTeam_WaitNotifyLoop_435ACD(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = c.ecx;  // 00435ACD lea ecx, [ecx]
loc_00435AD0:
    if (c.edi < c.ecx) {  // 00435AD2 jnb 0x00435ADD
        c.eax = R32(c.esp + 0x14u);  // 00435AD4 mov eax, [esp+0x14]
        c.eax = c.eax + c.edi * 4;  // 00435AD8 lea eax, [eax+edi*4]
        goto loc_00435AF5;  // 00435ADB jmp 0x00435AF5
    }
    c.eax = c.edi + 0x1u;  // 00435ADD lea eax, [edi+0x01]
    c.ecx = c.eax + 0x3u;  // 00435AE0 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 00435AE3 push ecx
    Push(c, c.eax);  // 00435AE4 push eax
    c.ecx = c.esp + 0x1Cu;  // 00435AE5 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x00435AEE);  // 00435AE9 call 0x00015A90
    c.edx = R32(c.esp + 0x14u);  // 00435AEE mov edx, [esp+0x14]
    c.eax = c.edx + c.edi * 4;  // 00435AF2 lea eax, [edx+edi*4]
loc_00435AF5:
    c.eax = R32(c.eax);  // 00435AF5 mov eax, [eax]
    Push(c, c.ebx);  // 00435AF7 push ebx
    Push(c, c.eax);  // 00435AF8 push eax
    CallAt(c, R32(0x922520u), 0x00435AFF);  // 00435AF9 call [0x00922520]
    c.esp = c.esp + 0x8u;  // 00435AFF add esp, 0x08
    Push(c, 0x7F6000u);  // 00435B02 push 0x7F6000
    Push(c, c.ecx);  // 00435B07 push ecx
    c.esi = c.eax;  // 00435B08 mov esi, eax
    c.eax = c.esp;  // 00435B0A mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00435B0C mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 00435B10 mov [eax], esi
    CallAt(c, 0x0011E750, 0x00435B17);  // 00435B12 call 0x0011E750
    Push(c, 0x41A00000u);  // 00435B17 push 0x41A00000
    Push(c, c.esi);  // 00435B1C push esi
    CallAt(c, R32(0x922DF4u), 0x00435B23);  // 00435B1D call [0x00922DF4]
    Push(c, 0x1u);  // 00435B23 push 0x01
    Push(c, c.esi);  // 00435B25 push esi
    CallAt(c, R32(0x922D14u), 0x00435B2C);  // 00435B26 call [0x00922D14]
    Push(c, 0x1u);  // 00435B2C push 0x01
    Push(c, c.esi);  // 00435B2E push esi
    CallAt(c, R32(0x922E0Cu), 0x00435B35);  // 00435B2F call [0x00922E0C]
    Push(c, c.ebx);  // 00435B35 push ebx
    Push(c, c.esi);  // 00435B36 push esi
    CallAt(c, R32(0x92255Cu), 0x00435B3D);  // 00435B37 call [0x0092255C]
    Push(c, 0xCu);  // 00435B3D push 0x0C
    CallAt(c, R32(0x922928u), 0x00435B45);  // 00435B3F call [0x00922928]
    c.esp = c.esp + 0x2Cu;  // 00435B45 add esp, 0x2C
    if (c.eax != c.ebx) {  // 00435B4A jz 0x00435B5E
        W32(c.eax, 0x7F5BA0u);  // 00435B4C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x42DD40u);  // 00435B52 mov dword ptr [eax+0x04], 0x42DD40
        W32(c.eax + 0x8u, c.esi);  // 00435B59 mov [eax+0x08], esi
        goto loc_00435B60;  // 00435B5C jmp 0x00435B60
    }
    c.eax = 0u;  // 00435B5E xor eax, eax
loc_00435B60:
    Push(c, c.ebx);  // 00435B60 push ebx
    Push(c, c.eax);  // 00435B61 push eax
    Push(c, c.esi);  // 00435B62 push esi
    Push(c, c.ebx);  // 00435B63 push ebx
    Push(c, c.ebx);  // 00435B64 push ebx
    Push(c, c.ebx);  // 00435B65 push ebx
    CallAt(c, R32(0x92216Cu), 0x00435B6C);  // 00435B66 call [0x0092216C]
    c.ecx = R32(c.esp + 0x34u);  // 00435B6C mov ecx, [esp+0x34]
    c.esp = c.esp + 0x18u;  // 00435B70 add esp, 0x18
    c.edi = c.edi + 1u;  // 00435B73 inc edi
    c.eax = 0u;  // 00435B74 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(c.ecx)) ? 1u : 0u);  // 00435B78 setl al
    if (c.eax != c.ebx) goto loc_00435AD0;  // 00435B7D jnz 0x00435AD0
    Push(c, 0x40800000u);  // 00435B83 push 0x40800000
    CallAt(c, 0x0011E4F0, 0x00435B8D);  // 00435B88 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00435B8D add esp, 0x04
    Push(c, 0x7F696Cu);  // 00435B90 push 0x7F696C
    c.ecx = c.esp + 0x10u;  // 00435B95 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00435B9E);  // 00435B99 call 0x0011EB50
    Push(c, c.eax);  // 00435B9E push eax
    Push(c, c.ecx);  // 00435B9F push ecx
    c.ecx = R32(0x921CBCu);  // 00435BA0 mov ecx, [0x00921CBC]
    c.edx = R32(c.ecx + 0x848u);  // 00435BA6 mov edx, [ecx+0x848]
    c.eax = c.esp;  // 00435BAC mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00435BAE mov [esp+0x18], esp
    Push(c, 0x425640u);  // 00435BB2 push 0x425640
    Push(c, c.ebx);  // 00435BB7 push ebx
    Push(c, c.ebx);  // 00435BB8 push ebx
    Push(c, c.ebx);  // 00435BB9 push ebx
    Push(c, c.ebx);  // 00435BBA push ebx
    W8(c.esp + 0x44u, uint8_t(0x2u));  // 00435BBB mov byte ptr [esp+0x44], 0x02
    W32(c.eax, c.edx);  // 00435BC0 mov [eax], edx
    CallAt(c, 0x0045A7C0, 0x00435BC7);  // 00435BC2 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 00435BC7 add esp, 0x1C
    c.ecx = c.esp + 0xCu;  // 00435BCA lea ecx, [esp+0x0C]
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 00435BCE mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x00435BD7);  // 00435BD2 call 0x0011D640
    c.eax = 0xFACA5D86u;  // 00435BD7 mov eax, 0xFACA5D86
    Push(c, c.eax);  // 00435BDC push eax
    Push(c, c.ecx);  // 00435BDD push ecx
    c.ecx = R32(0x921CBCu);  // 00435BDE mov ecx, [0x00921CBC]
    c.edx = R32(c.ecx + 0x848u);  // 00435BE4 mov edx, [ecx+0x848]
    c.eax = c.esp;  // 00435BEA mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00435BEC mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 00435BF0 mov [eax], edx
    CallAt(c, 0x0011E570, 0x00435BF7);  // 00435BF2 call 0x0011E570
    c.eax = R32(c.esp + 0x1Cu);  // 00435BF7 mov eax, [esp+0x1C]
    c.esp = c.esp + 0x8u;  // 00435BFB add esp, 0x08
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 00435C00 mov dword ptr [esp+0x28], 0xFFFFFFFF
    if (ua != ub) {  // 00435C08 jz 0x00435C13
        Push(c, c.eax);  // 00435C0A push eax
        CallAt(c, 0x002F5E10, 0x00435C10);  // 00435C0B call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00435C10 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x20u);  // 00435C13 mov ecx, [esp+0x20]
    c.edi = Pop(c);  // 00435C17 pop edi
    c.esi = Pop(c);  // 00435C18 pop esi
    W32(c.fs_base, c.ecx);  // 00435C19 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00435C20 pop ebx
    c.esp = c.esp + 0x20u;  // 00435C21 add esp, 0x20
    return Ret(c);  // 00435C24 ret
}

// BroLvl_prologue_WaitLoop_447C80 (00447C80): the texts script_origin; calls ScriptString_FromText, ScriptString_Release, Scr_Wait, StringMap_Index_PROLOGUE_461120; the script interface's 0x9222F0, 0x922234, 0x922B24, 0x922230, 0x9221DC, 0x922540; a loop; an SEH frame
void BroLvl_prologue_WaitLoop_447C80(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00447C80 push 0xFFFFFFFF
    Push(c, 0x33CFC4u);  // 00447C82 push 0x33CFC4
    c.eax = R32(c.fs_base);  // 00447C87 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00447C8D push eax
    W32(c.fs_base, c.esp);  // 00447C8E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 00447C95 sub esp, 0x10
    Push(c, c.ebx);  // 00447C98 push ebx
    Push(c, c.ebp);  // 00447C99 push ebp
    Push(c, c.esi);  // 00447C9A push esi
    Push(c, c.edi);  // 00447C9B push edi
    Push(c, 0x83AB88u);  // 00447C9C push 0x83AB88
    c.ecx = c.esp + 0x14u;  // 00447CA1 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00447CAA);  // 00447CA5 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 00447CAA xorps xmm0, xmm0
    Push(c, 0x0u);  // 00447CAD push 0x00
    c.eax = c.esp + 0x18u;  // 00447CAF lea eax, [esp+0x18]
    Push(c, c.eax);  // 00447CB3 push eax
    c.ecx = c.esp + 0x18u;  // 00447CB4 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00447CB8 push ecx
    W32(c.esp + 0x34u, 0x0u);  // 00447CB9 mov dword ptr [esp+0x34], 0x00
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00447CC1 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00447CC7 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00447CCD movss [esp+0x28], xmm0
    CallAt(c, R32(0x9222F0u), 0x00447CD9);  // 00447CD3 call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 00447CD9 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 00447CDC lea ecx, [esp+0x10]
    c.esi = c.eax;  // 00447CE0 mov esi, eax
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 00447CE2 mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00447CEF);  // 00447CEA call 0x0011D640
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x54u)));  // 00447CEF mov al, byte ptr [esp+0x54]
    ua = (c.eax & 0xFF);
    c.edi = uint32_t(sse_cvtt(F(c.esp + 0x38u)));  // 00447CF5 cvttss2si edi, [esp+0x38]
    c.ebx = uint32_t(sse_cvtt(F(c.esp + 0x44u)));  // 00447CFB cvttss2si ebx, [esp+0x44]
    c.ebp = uint32_t(sse_cvtt(F(c.esp + 0x40u)));  // 00447D01 cvttss2si ebp, [esp+0x40]
    if (ua == 0) goto loc_00447DB8;  // 00447D07 jz 0x00447DB8
    c.edx = R32(c.esp + 0x58u);  // 00447D0D mov edx, [esp+0x58]
    c.xmm[0].f[0] = float(int32_t(R32(c.esp + 0x50u)));  // 00447D11 cvtsi2ss xmm0, [esp+0x50]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00447D17 movss [esp+0x18], xmm0
    W32(c.esp + 0x54u, c.edx);  // 00447D1D mov [esp+0x54], edx
loc_00447D21:
    Push(c, c.ebx);  // 00447D21 push ebx
    Push(c, c.edi);  // 00447D22 push edi
    CallAt(c, R32(0x922234u), 0x00447D29);  // 00447D23 call [0x00922234]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00447D29 cvtsi2ss xmm0, eax
    c.eax = uint32_t(sse_cvtt(F(c.esp + 0x54u)));  // 00447D2D cvttss2si eax, [esp+0x54]
    Push(c, c.eax);  // 00447D33 push eax
    Push(c, c.ebp);  // 00447D34 push ebp
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00447D35 movss [esp+0x24], xmm0
    CallAt(c, R32(0x922234u), 0x00447D41);  // 00447D3B call [0x00922234]
    c.ecx = R32(c.esp + 0x24u);  // 00447D41 mov ecx, [esp+0x24]
    c.edx = R32(c.esp + 0x28u);  // 00447D45 mov edx, [esp+0x28]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00447D49 cvtsi2ss xmm0, eax
    c.esp = c.esp + 0x4u;  // 00447D4D add esp, 0x04
    c.eax = c.esp;  // 00447D50 mov eax, esp
    W32(c.eax, c.ecx);  // 00447D52 mov [eax], ecx
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00447D54 movss [esp+0x28], xmm0
    c.ecx = R32(c.esp + 0x28u);  // 00447D5A mov ecx, [esp+0x28]
    W32(c.eax + 0x4u, c.edx);  // 00447D5E mov [eax+0x04], edx
    Push(c, c.esi);  // 00447D61 push esi
    W32(c.eax + 0x8u, c.ecx);  // 00447D62 mov [eax+0x08], ecx
    CallAt(c, R32(0x922B24u), 0x00447D6B);  // 00447D65 call [0x00922B24]
    c.edx = R32(c.esp + 0x6Cu);  // 00447D6B mov edx, [esp+0x6C]
    Push(c, c.edx);  // 00447D6F push edx
    CallAt(c, R32(0x922230u), 0x00447D76);  // 00447D70 call [0x00922230]
    x87_push(c, double(F(c.esp + 0x68u)));  // 00447D76 fld [esp+0x68]
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s)); }  // 00447D7A fadd st0, st1
    c.esp = c.esp + 0x10u;  // 00447D7C add esp, 0x10
    FstpF(c, c.esp);  // 00447D7F fstp [esp]
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00447D82 fstp st0
    CallAt(c, 0x0011E4F0, 0x00447D89);  // 00447D84 call 0x0011E4F0
    c.ecx = R32(0x921CBCu);  // 00447D89 mov ecx, [0x00921CBC]
    c.esp = c.esp + 0x4u;  // 00447D8F add esp, 0x04
    c.eax = c.esp + 0x34u;  // 00447D92 lea eax, [esp+0x34]
    Push(c, c.eax);  // 00447D96 push eax
    c.ecx = c.ecx + 0x57Cu;  // 00447D97 add ecx, 0x57C
    CallAt(c, 0x00461120, 0x00447DA2);  // 00447D9D call 0x00461120
    Push(c, 0x0u);  // 00447DA2 push 0x00
    Push(c, 0x0u);  // 00447DA4 push 0x00
    Push(c, 0x0u);  // 00447DA6 push 0x00
    Push(c, c.eax);  // 00447DA8 push eax
    Push(c, c.esi);  // 00447DA9 push esi
    CallAt(c, R32(0x9221DCu), 0x00447DB0);  // 00447DAA call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00447DB0 add esp, 0x14
    goto loc_00447D21;  // 00447DB3 jmp 0x00447D21
loc_00447DB8:
    Push(c, c.esi);  // 00447DB8 push esi
    CallAt(c, R32(0x922540u), 0x00447DBF);  // 00447DB9 call [0x00922540]
    c.ecx = R32(c.esp + 0x24u);  // 00447DBF mov ecx, [esp+0x24]
    c.esp = c.esp + 0x4u;  // 00447DC3 add esp, 0x04
    c.edi = Pop(c);  // 00447DC6 pop edi
    c.esi = Pop(c);  // 00447DC7 pop esi
    c.ebp = Pop(c);  // 00447DC8 pop ebp
    W32(c.fs_base, c.ecx);  // 00447DC9 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00447DD0 pop ebx
    c.esp = c.esp + 0x1Cu;  // 00447DD1 add esp, 0x1C
    return Ret(c);  // 00447DD4 ret
}

// BroLvl_prologue_WaitLoop_447DE0 (00447DE0): the texts script_origin; calls ScriptString_FromText, ScriptString_Release, DynArray_Shuffle12_PROLOGUE, DynArray_Reserve12_PROLOGUE, Scr_Wait, StringMap_Index_PROLOGUE_461120; the script interface's 0x9222F0, 0x922B24, 0x922230, 0x9221DC, 0x922540; a loop; an SEH frame
void BroLvl_prologue_WaitLoop_447DE0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00447DE0 push 0xFFFFFFFF
    Push(c, 0x33CFD6u);  // 00447DE2 push 0x33CFD6
    c.eax = R32(c.fs_base);  // 00447DE7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00447DED push eax
    W32(c.fs_base, c.esp);  // 00447DEE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 00447DF5 sub esp, 0x10
    Push(c, c.ebx);  // 00447DF8 push ebx
    Push(c, c.ebp);  // 00447DF9 push ebp
    Push(c, c.esi);  // 00447DFA push esi
    Push(c, c.edi);  // 00447DFB push edi
    Push(c, 0x83AB88u);  // 00447DFC push 0x83AB88
    c.ecx = c.esp + 0x14u;  // 00447E01 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00447E0A);  // 00447E05 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 00447E0A xorps xmm0, xmm0
    Push(c, 0x0u);  // 00447E0D push 0x00
    c.eax = c.esp + 0x18u;  // 00447E0F lea eax, [esp+0x18]
    Push(c, c.eax);  // 00447E13 push eax
    c.ecx = c.esp + 0x18u;  // 00447E14 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00447E18 push ecx
    W32(c.esp + 0x34u, 0x0u);  // 00447E19 mov dword ptr [esp+0x34], 0x00
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00447E21 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00447E27 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00447E2D movss [esp+0x28], xmm0
    CallAt(c, R32(0x9222F0u), 0x00447E39);  // 00447E33 call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 00447E39 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 00447E3C lea ecx, [esp+0x10]
    c.ebp = c.eax;  // 00447E40 mov ebp, eax
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 00447E42 mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00447E4F);  // 00447E4A call 0x0011D640
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x3Cu)));  // 00447E4F mov al, byte ptr [esp+0x3C]
    if ((c.eax & 0xFF) == 0) goto loc_00447F0C;  // 00447E55 jz 0x00447F0C
    c.edi = R32(c.esp + 0x38u);  // 00447E5B mov edi, [esp+0x38]
loc_00447E60:
    Push(c, c.edi);  // 00447E60 push edi
    CallAt(c, 0x00431720, 0x00447E66);  // 00447E61 call 0x00431720
    c.eax = R32(c.edi + 0x8u);  // 00447E66 mov eax, [edi+0x08]
    c.esp = c.esp + 0x4u;  // 00447E69 add esp, 0x04
    c.esi = 0u;  // 00447E6C xor esi, esi
    if (int32_t(c.eax) <= 0) goto loc_00447E60;  // 00447E70 jle 0x00447E60
    c.edx = R32(c.esp + 0x40u);  // 00447E72 mov edx, [esp+0x40]
    c.ebx = 0u;  // 00447E76 xor ebx, ebx
    W32(c.esp + 0x3Cu, c.edx);  // 00447E78 mov [esp+0x3C], edx
loc_00447E7E:
    if (c.esi < c.eax) goto loc_00447E8F;  // 00447E7E jb 0x00447E8F (reached only from 00447F01 jl 0x00447E7E after cmp esi, eax)
    c.eax = c.esi + 0x1u;  // 00447E80 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 00447E83 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 00447E86 push ecx
    Push(c, c.eax);  // 00447E87 push eax
    c.ecx = c.edi;  // 00447E88 mov ecx, edi
    CallAt(c, 0x0045CDE0, 0x00447E8F);  // 00447E8A call 0x0045CDE0
loc_00447E8F:
    c.eax = R32(c.edi);  // 00447E8F mov eax, [edi]
    c.ecx = R32(c.eax + c.ebx * 1);  // 00447E91 mov ecx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 00447E94 add eax, ebx
    c.esp = c.esp - 0xCu;  // 00447E96 sub esp, 0x0C
    c.edx = c.esp;  // 00447E99 mov edx, esp
    W32(c.edx, c.ecx);  // 00447E9B mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 00447E9D mov ecx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00447EA0 mov eax, [eax+0x08]
    W32(c.edx + 0x4u, c.ecx);  // 00447EA3 mov [edx+0x04], ecx
    Push(c, c.ebp);  // 00447EA6 push ebp
    W32(c.edx + 0x8u, c.eax);  // 00447EA7 mov [edx+0x08], eax
    CallAt(c, R32(0x922B24u), 0x00447EB0);  // 00447EAA call [0x00922B24]
    c.ecx = R32(c.esp + 0x54u);  // 00447EB0 mov ecx, [esp+0x54]
    Push(c, c.ecx);  // 00447EB4 push ecx
    CallAt(c, R32(0x922230u), 0x00447EBB);  // 00447EB5 call [0x00922230]
    x87_push(c, double(F(c.esp + 0x50u)));  // 00447EBB fld [esp+0x50]
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s)); }  // 00447EBF fadd st0, st1
    c.esp = c.esp + 0x10u;  // 00447EC1 add esp, 0x10
    FstpF(c, c.esp);  // 00447EC4 fstp [esp]
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00447EC7 fstp st0
    CallAt(c, 0x0011E4F0, 0x00447ECE);  // 00447EC9 call 0x0011E4F0
    c.ecx = R32(0x921CBCu);  // 00447ECE mov ecx, [0x00921CBC]
    c.esp = c.esp + 0x4u;  // 00447ED4 add esp, 0x04
    c.edx = c.esp + 0x34u;  // 00447ED7 lea edx, [esp+0x34]
    Push(c, c.edx);  // 00447EDB push edx
    c.ecx = c.ecx + 0x57Cu;  // 00447EDC add ecx, 0x57C
    CallAt(c, 0x00461120, 0x00447EE7);  // 00447EE2 call 0x00461120
    Push(c, 0x0u);  // 00447EE7 push 0x00
    Push(c, 0x0u);  // 00447EE9 push 0x00
    Push(c, 0x0u);  // 00447EEB push 0x00
    Push(c, c.eax);  // 00447EED push eax
    Push(c, c.ebp);  // 00447EEE push ebp
    CallAt(c, R32(0x9221DCu), 0x00447EF5);  // 00447EEF call [0x009221DC]
    c.eax = R32(c.edi + 0x8u);  // 00447EF5 mov eax, [edi+0x08]
    c.esp = c.esp + 0x14u;  // 00447EF8 add esp, 0x14
    c.esi = c.esi + 1u;  // 00447EFB inc esi
    c.ebx = c.ebx + 0xCu;  // 00447EFC add ebx, 0x0C
    if (int32_t(c.esi) < int32_t(c.eax)) goto loc_00447E7E;  // 00447F01 jl 0x00447E7E
    goto loc_00447E60;  // 00447F07 jmp 0x00447E60
loc_00447F0C:
    Push(c, c.ebp);  // 00447F0C push ebp
    CallAt(c, R32(0x922540u), 0x00447F13);  // 00447F0D call [0x00922540]
    c.ecx = R32(c.esp + 0x24u);  // 00447F13 mov ecx, [esp+0x24]
    c.esp = c.esp + 0x4u;  // 00447F17 add esp, 0x04
    c.edi = Pop(c);  // 00447F1A pop edi
    c.esi = Pop(c);  // 00447F1B pop esi
    c.ebp = Pop(c);  // 00447F1C pop ebp
    W32(c.fs_base, c.ecx);  // 00447F1D mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00447F24 pop ebx
    c.esp = c.esp + 0x1Cu;  // 00447F25 add esp, 0x1C
    return Ret(c);  // 00447F28 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0041D360) { decomp::BroLvl_prologue_WaitTill_41D360(ctx); }
DECOMP_FUNC(0041DCF0) { decomp::BroLvl_prologue_Event4TigerThroughWall_Wait_41DCF0(ctx); }
DECOMP_FUNC(0041E740) { decomp::BroLvl_prologue_WaitTill_41E740(ctx); }
DECOMP_FUNC(00420BC0) { decomp::BroLvl_prologue_WaitTill_420BC0(ctx); }
DECOMP_FUNC(004240F0) { decomp::BroLvl_prologue_RunOnLoop_4240F0(ctx); }
DECOMP_FUNC(004248A0) { decomp::BroLvl_prologue_Wait_4248A0(ctx); }
DECOMP_FUNC(00425019) { decomp::BroLvl_prologue_WaitNotifyLoop_425019(ctx); }
DECOMP_FUNC(0042C5B0) { decomp::BroLvl_prologue_WaitFramesLoop_42C5B0(ctx); }
DECOMP_FUNC(00431E90) { decomp::BroLvl_prologue_RunOnLoop_431E90(ctx); }
DECOMP_FUNC(00435ACD) { decomp::BroLvl_prologue_Event4BazookaTeam_WaitNotifyLoop_435ACD(ctx); }
DECOMP_FUNC(00447C80) { decomp::BroLvl_prologue_WaitLoop_447C80(ctx); }
DECOMP_FUNC(00447DE0) { decomp::BroLvl_prologue_WaitLoop_447DE0(ctx); }
