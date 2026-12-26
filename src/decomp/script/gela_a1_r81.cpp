// script / GELA mission section, agent 1 round 81: gela level script functions (one per code shape; the functions of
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

// BroLvl_gela_Event10WallBehind_WaitTill_5C18D0 (005C18D0): the texts e10_wall_behind_player, e10_wall_behind_mortar1, e10_wall_behind_mortar2, e10_wall_behind_trigger, BG_GELA_INT_2, artillery_generic, movedone, gela_zone15, gela_zone16, gela_dyn_vehicles2, gela_zone14, gela_zone19, gela_zone20; calls ScriptString_FromText, ScriptString_Release, Scr_WaitTill, ScrWait_NotifyName, Scr_Wait, BroLvl_gela_FindZone_GameApi_SetFloat34AndBump, BroLvl_gela_FindZoneAndWait_WaitOnObject_5BD800; the script interface's 0x9221C4, 0x922574, 0x922568, 0x922B20, 0x922794, 0x922308, 0x922444, 0x9221DC, 0x922564, 0x922570; an SEH frame
void BroLvl_gela_Event10WallBehind_WaitTill_5C18D0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005C18D0 push 0xFFFFFFFF
    Push(c, 0x34F411u);  // 005C18D2 push 0x34F411
    c.eax = R32(c.fs_base);  // 005C18D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005C18DD push eax
    W32(c.fs_base, c.esp);  // 005C18DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x30u;  // 005C18E5 sub esp, 0x30
    Push(c, c.ebx);  // 005C18E8 push ebx
    Push(c, c.ebp);  // 005C18E9 push ebp
    Push(c, c.esi);  // 005C18EA push esi
    Push(c, c.edi);  // 005C18EB push edi
    Push(c, 0x809320u);  // 005C18EC push 0x809320
    c.ecx = c.esp + 0x14u;  // 005C18F1 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005C18FA);  // 005C18F5 call 0x0011EB50
    Push(c, 0x0u);  // 005C18FA push 0x00
    Push(c, 0x0u);  // 005C18FC push 0x00
    Push(c, 0x0u);  // 005C18FE push 0x00
    c.eax = c.esp + 0x1Cu;  // 005C1900 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005C1904 push 0xD786B4C
    Push(c, c.eax);  // 005C1909 push eax
    W32(c.esp + 0x5Cu, 0x0u);  // 005C190A mov dword ptr [esp+0x5C], 0x00
    CallAt(c, R32(0x9221C4u), 0x005C1918);  // 005C1912 call [0x009221C4]
    c.edi = c.edi | 0xFFFFFFFFu;  // 005C1918 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 005C191B add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005C191E lea ecx, [esp+0x10]
    c.esi = c.eax;  // 005C1922 mov esi, eax
    W32(c.esp + 0x48u, c.edi);  // 005C1924 mov [esp+0x48], edi
    CallAt(c, 0x0011D640, 0x005C192D);  // 005C1928 call 0x0011D640
    Push(c, c.esi);  // 005C192D push esi
    CallAt(c, R32(0x922574u), 0x005C1934);  // 005C192E call [0x00922574]
    Push(c, c.esi);  // 005C1934 push esi
    CallAt(c, R32(0x922568u), 0x005C193B);  // 005C1935 call [0x00922568]
    c.ecx = c.esp + 0x3Cu;  // 005C193B lea ecx, [esp+0x3C]
    Push(c, c.esi);  // 005C193F push esi
    Push(c, c.ecx);  // 005C1940 push ecx
    CallAt(c, R32(0x922B20u), 0x005C1947);  // 005C1941 call [0x00922B20]
    c.edx = R32(c.eax);  // 005C1947 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 005C1949 mov ecx, [eax+0x04]
    Push(c, 0x0u);  // 005C194C push 0x00
    W32(c.esp + 0x30u, c.edx);  // 005C194E mov [esp+0x30], edx
    c.edx = R32(c.eax + 0x8u);  // 005C1952 mov edx, [eax+0x08]
    LoadSS(c, 2, R32(c.esp + 0x30u));  // 005C1955 movss xmm2, dword ptr [esp+0x30]
    Push(c, 0x0u);  // 005C195B push 0x00
    Push(c, 0x3DCCCCCDu);  // 005C195D push 0x3DCCCCCD
    c.eax = c.esp + 0x44u;  // 005C1962 lea eax, [esp+0x44]
    W32(c.esp + 0x40u, c.edx);  // 005C1966 mov [esp+0x40], edx
    LoadSS(c, 0, R32(c.esp + 0x40u));  // 005C196A movss xmm0, dword ptr [esp+0x40]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EB9Cu);  // 005C1970 subss xmm0, [0x0083EB9C]
    Push(c, c.eax);  // 005C1978 push eax
    W32(c.esp + 0x40u, c.ecx);  // 005C1979 mov [esp+0x40], ecx
    LoadSS(c, 1, R32(c.esp + 0x40u));  // 005C197D movss xmm1, dword ptr [esp+0x40]
    Push(c, c.esi);  // 005C1983 push esi
    W32(c.esp + 0x4Cu, c.xmm[2].u[0]);  // 005C1984 movss [esp+0x4C], xmm2
    W32(c.esp + 0x50u, c.xmm[1].u[0]);  // 005C198A movss [esp+0x50], xmm1
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 005C1990 movss [esp+0x54], xmm0
    CallAt(c, R32(0x922794u), 0x005C199C);  // 005C1996 call [0x00922794]
    c.esp = c.esp + 0x24u;  // 005C199C add esp, 0x24
    Push(c, 0x809308u);  // 005C199F push 0x809308
    c.ecx = c.esp + 0x14u;  // 005C19A4 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005C19AD);  // 005C19A8 call 0x0011EB50
    Push(c, 0x0u);  // 005C19AD push 0x00
    Push(c, 0x0u);  // 005C19AF push 0x00
    Push(c, 0x0u);  // 005C19B1 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 005C19B3 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005C19B7 push 0xD786B4C
    Push(c, c.ecx);  // 005C19BC push ecx
    W32(c.esp + 0x5Cu, 0x1u);  // 005C19BD mov dword ptr [esp+0x5C], 0x01
    CallAt(c, R32(0x9221C4u), 0x005C19CB);  // 005C19C5 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005C19CB add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005C19CE lea ecx, [esp+0x10]
    c.ebx = c.eax;  // 005C19D2 mov ebx, eax
    W32(c.esp + 0x48u, c.edi);  // 005C19D4 mov [esp+0x48], edi
    CallAt(c, 0x0011D640, 0x005C19DD);  // 005C19D8 call 0x0011D640
    Push(c, 0x8092F0u);  // 005C19DD push 0x8092F0
    c.ecx = c.esp + 0x14u;  // 005C19E2 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005C19EB);  // 005C19E6 call 0x0011EB50
    Push(c, 0x0u);  // 005C19EB push 0x00
    Push(c, 0x0u);  // 005C19ED push 0x00
    Push(c, 0x0u);  // 005C19EF push 0x00
    c.edx = c.esp + 0x1Cu;  // 005C19F1 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005C19F5 push 0xD786B4C
    Push(c, c.edx);  // 005C19FA push edx
    W32(c.esp + 0x5Cu, 0x2u);  // 005C19FB mov dword ptr [esp+0x5C], 0x02
    CallAt(c, R32(0x9221C4u), 0x005C1A09);  // 005C1A03 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005C1A09 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005C1A0C lea ecx, [esp+0x10]
    c.ebp = c.eax;  // 005C1A10 mov ebp, eax
    W32(c.esp + 0x48u, c.edi);  // 005C1A12 mov [esp+0x48], edi
    CallAt(c, 0x0011D640, 0x005C1A1B);  // 005C1A16 call 0x0011D640
    Push(c, 0x8092D8u);  // 005C1A1B push 0x8092D8
    c.ecx = c.esp + 0x14u;  // 005C1A20 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005C1A29);  // 005C1A24 call 0x0011EB50
    c.eax = 0xE2A210CFu;  // 005C1A29 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 005C1A2E push eax
    Push(c, c.ecx);  // 005C1A2F push ecx
    W32(c.esp + 0x20u, c.esp);  // 005C1A30 mov [esp+0x20], esp
    W32(c.esp + 0x20u, c.esp);  // 005C1A34 mov [esp+0x20], esp
    Push(c, 0x0u);  // 005C1A38 push 0x00
    Push(c, 0x0u);  // 005C1A3A push 0x00
    Push(c, 0x0u);  // 005C1A3C push 0x00
    c.eax = c.esp + 0x24u;  // 005C1A3E lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 005C1A42 push 0xD786B4C
    Push(c, c.eax);  // 005C1A47 push eax
    W32(c.esp + 0x64u, 0x3u);  // 005C1A48 mov dword ptr [esp+0x64], 0x03
    CallAt(c, R32(0x9221C4u), 0x005C1A56);  // 005C1A50 call [0x009221C4]
    c.ecx = R32(c.esp + 0x34u);  // 005C1A56 mov ecx, [esp+0x34]
    c.esp = c.esp + 0x14u;  // 005C1A5A add esp, 0x14
    W32(c.ecx, c.eax);  // 005C1A5D mov [ecx], eax
    CallAt(c, 0x0011E570, 0x005C1A64);  // 005C1A5F call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005C1A64 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 005C1A67 lea ecx, [esp+0x10]
    W32(c.esp + 0x48u, c.edi);  // 005C1A6B mov [esp+0x48], edi
    CallAt(c, 0x0011D640, 0x005C1A74);  // 005C1A6F call 0x0011D640
    Push(c, 0x8092C8u);  // 005C1A74 push 0x8092C8
    c.ecx = c.esp + 0x14u;  // 005C1A79 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005C1A82);  // 005C1A7D call 0x0011EB50
    c.edx = c.esp + 0x10u;  // 005C1A82 lea edx, [esp+0x10]
    Push(c, c.edx);  // 005C1A86 push edx
    W32(c.esp + 0x4Cu, 0x4u);  // 005C1A87 mov dword ptr [esp+0x4C], 0x04
    CallAt(c, R32(0x922308u), 0x005C1A95);  // 005C1A8F call [0x00922308]
    c.esp = c.esp + 0x4u;  // 005C1A95 add esp, 0x04
    c.ecx = c.esp + 0x10u;  // 005C1A98 lea ecx, [esp+0x10]
    W32(c.esp + 0x48u, c.edi);  // 005C1A9C mov [esp+0x48], edi
    CallAt(c, 0x0011D640, 0x005C1AA5);  // 005C1AA0 call 0x0011D640
    c.eax = R32(0x921ED0u);  // 005C1AA5 mov eax, [0x00921ED0]
    Push(c, c.eax);  // 005C1AAA push eax
    c.ecx = c.esp + 0x38u;  // 005C1AAB lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 005C1AAF push ecx
    CallAt(c, R32(0x922B20u), 0x005C1AB6);  // 005C1AB0 call [0x00922B20]
    c.edx = R32(c.eax);  // 005C1AB6 mov edx, [eax]
    W32(c.esp + 0x30u, c.edx);  // 005C1AB8 mov [esp+0x30], edx
    c.ecx = R32(c.eax + 0x4u);  // 005C1ABC mov ecx, [eax+0x04]
    W32(c.esp + 0x34u, c.ecx);  // 005C1ABF mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x8u);  // 005C1AC3 mov edx, [eax+0x08]
    Push(c, 0x450CA000u);  // 005C1AC6 push 0x450CA000
    c.eax = c.esp + 0x34u;  // 005C1ACB lea eax, [esp+0x34]
    Push(c, c.eax);  // 005C1ACF push eax
    Push(c, 0x40000000u);  // 005C1AD0 push 0x40000000
    Push(c, 0x3EB851ECu);  // 005C1AD5 push 0x3EB851EC
    W32(c.esp + 0x48u, c.edx);  // 005C1ADA mov [esp+0x48], edx
    CallAt(c, R32(0x922444u), 0x005C1AE4);  // 005C1ADE call [0x00922444]
    c.esp = c.esp + 0x18u;  // 005C1AE4 add esp, 0x18
    Push(c, 0x7F50F0u);  // 005C1AE7 push 0x7F50F0
    c.ecx = c.esp + 0x14u;  // 005C1AEC lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005C1AF5);  // 005C1AF0 call 0x0011EB50
    Push(c, 0x0u);  // 005C1AF5 push 0x00
    Push(c, 0x0u);  // 005C1AF7 push 0x00
    Push(c, 0x0u);  // 005C1AF9 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 005C1AFB lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005C1AFF push ecx
    Push(c, c.ebp);  // 005C1B00 push ebp
    W32(c.esp + 0x5Cu, 0x5u);  // 005C1B01 mov dword ptr [esp+0x5C], 0x05
    CallAt(c, R32(0x9221DCu), 0x005C1B0F);  // 005C1B09 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005C1B0F add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005C1B12 lea ecx, [esp+0x10]
    W32(c.esp + 0x48u, c.edi);  // 005C1B16 mov [esp+0x48], edi
    CallAt(c, 0x0011D640, 0x005C1B1F);  // 005C1B1A call 0x0011D640
    c.edx = c.esp + 0x34u;  // 005C1B1F lea edx, [esp+0x34]
    Push(c, c.esi);  // 005C1B23 push esi
    Push(c, c.edx);  // 005C1B24 push edx
    CallAt(c, R32(0x922B20u), 0x005C1B2B);  // 005C1B25 call [0x00922B20]
    c.ecx = R32(c.eax);  // 005C1B2B mov ecx, [eax]
    W32(c.esp + 0x24u, c.ecx);  // 005C1B2D mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x4u);  // 005C1B31 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 005C1B34 mov eax, [eax+0x08]
    LoadSS(c, 2, R32(c.esp + 0x24u));  // 005C1B37 movss xmm2, dword ptr [esp+0x24]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(0x83ECE8u);  // 005C1B3D subss xmm2, [0x0083ECE8]
    Push(c, 0x0u);  // 005C1B45 push 0x00
    Push(c, 0x0u);  // 005C1B47 push 0x00
    Push(c, 0x3DCCCCCDu);  // 005C1B49 push 0x3DCCCCCD
    c.ecx = c.esp + 0x3Cu;  // 005C1B4E lea ecx, [esp+0x3C]
    W32(c.esp + 0x38u, c.eax);  // 005C1B52 mov [esp+0x38], eax
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 005C1B56 movss xmm0, dword ptr [esp+0x38]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EB9Cu));  // 005C1B5C addss xmm0, [0x0083EB9C]
    Push(c, c.ecx);  // 005C1B64 push ecx
    W32(c.esp + 0x38u, c.edx);  // 005C1B65 mov [esp+0x38], edx
    LoadSS(c, 1, R32(c.esp + 0x38u));  // 005C1B69 movss xmm1, dword ptr [esp+0x38]
    Push(c, c.esi);  // 005C1B6F push esi
    W32(c.esp + 0x44u, c.xmm[2].u[0]);  // 005C1B70 movss [esp+0x44], xmm2
    W32(c.esp + 0x48u, c.xmm[1].u[0]);  // 005C1B76 movss [esp+0x48], xmm1
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 005C1B7C movss [esp+0x4C], xmm0
    CallAt(c, R32(0x922794u), 0x005C1B88);  // 005C1B82 call [0x00922794]
    c.esp = c.esp + 0x1Cu;  // 005C1B88 add esp, 0x1C
    Push(c, 0x83AC7Cu);  // 005C1B8B push 0x83AC7C
    Push(c, c.ecx);  // 005C1B90 push ecx
    c.eax = c.esp;  // 005C1B91 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 005C1B93 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 005C1B97 mov [eax], esi
    CallAt(c, 0x0011E750, 0x005C1B9E);  // 005C1B99 call 0x0011E750
    c.edx = c.esp + 0x3Cu;  // 005C1B9E lea edx, [esp+0x3C]
    Push(c, c.esi);  // 005C1BA2 push esi
    Push(c, c.edx);  // 005C1BA3 push edx
    CallAt(c, R32(0x922B20u), 0x005C1BAA);  // 005C1BA4 call [0x00922B20]
    c.ecx = R32(c.eax);  // 005C1BAA mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 005C1BAC mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 005C1BAF mov eax, [eax+0x08]
    Push(c, 0x0u);  // 005C1BB2 push 0x00
    Push(c, 0x0u);  // 005C1BB4 push 0x00
    W32(c.esp + 0x34u, c.ecx);  // 005C1BB6 mov [esp+0x34], ecx
    LoadSS(c, 2, R32(c.esp + 0x34u));  // 005C1BBA movss xmm2, dword ptr [esp+0x34]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(0x83ECE8u));  // 005C1BC0 addss xmm2, [0x0083ECE8]
    Push(c, 0x3DCCCCCDu);  // 005C1BC8 push 0x3DCCCCCD
    c.ecx = c.esp + 0x44u;  // 005C1BCD lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 005C1BD1 push ecx
    W32(c.esp + 0x40u, c.edx);  // 005C1BD2 mov [esp+0x40], edx
    LoadSS(c, 1, R32(c.esp + 0x40u));  // 005C1BD6 movss xmm1, dword ptr [esp+0x40]
    W32(c.esp + 0x44u, c.eax);  // 005C1BDC mov [esp+0x44], eax
    LoadSS(c, 0, R32(c.esp + 0x44u));  // 005C1BE0 movss xmm0, dword ptr [esp+0x44]
    Push(c, c.esi);  // 005C1BE6 push esi
    W32(c.esp + 0x4Cu, c.xmm[2].u[0]);  // 005C1BE7 movss [esp+0x4C], xmm2
    W32(c.esp + 0x50u, c.xmm[1].u[0]);  // 005C1BED movss [esp+0x50], xmm1
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 005C1BF3 movss [esp+0x54], xmm0
    CallAt(c, R32(0x922794u), 0x005C1BFF);  // 005C1BF9 call [0x00922794]
    Push(c, c.esi);  // 005C1BFF push esi
    CallAt(c, R32(0x922564u), 0x005C1C06);  // 005C1C00 call [0x00922564]
    Push(c, c.esi);  // 005C1C06 push esi
    CallAt(c, R32(0x922570u), 0x005C1C0D);  // 005C1C07 call [0x00922570]
    Push(c, 0x3E99999Au);  // 005C1C0D push 0x3E99999A
    CallAt(c, 0x0011E4F0, 0x005C1C17);  // 005C1C12 call 0x0011E4F0
    c.esp = c.esp + 0x30u;  // 005C1C17 add esp, 0x30
    Push(c, 0x7F50F0u);  // 005C1C1A push 0x7F50F0
    c.ecx = c.esp + 0x18u;  // 005C1C1F lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005C1C28);  // 005C1C23 call 0x0011EB50
    Push(c, 0x0u);  // 005C1C28 push 0x00
    Push(c, 0x0u);  // 005C1C2A push 0x00
    Push(c, 0x0u);  // 005C1C2C push 0x00
    c.edx = c.esp + 0x20u;  // 005C1C2E lea edx, [esp+0x20]
    Push(c, c.edx);  // 005C1C32 push edx
    Push(c, c.ebx);  // 005C1C33 push ebx
    W32(c.esp + 0x5Cu, 0x6u);  // 005C1C34 mov dword ptr [esp+0x5C], 0x06
    CallAt(c, R32(0x9221DCu), 0x005C1C42);  // 005C1C3C call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005C1C42 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 005C1C45 lea ecx, [esp+0x14]
    W32(c.esp + 0x48u, c.edi);  // 005C1C49 mov [esp+0x48], edi
    CallAt(c, 0x0011D640, 0x005C1C52);  // 005C1C4D call 0x0011D640
    Push(c, c.ecx);  // 005C1C52 push ecx
    c.ecx = c.esp;  // 005C1C53 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005C1C55 mov [esp+0x1C], esp
    Push(c, 0x809218u);  // 005C1C59 push 0x809218
    CallAt(c, 0x0011EB50, 0x005C1C63);  // 005C1C5E call 0x0011EB50
    CallAt(c, 0x005BD860, 0x005C1C68);  // 005C1C63 call 0x005BD860
    c.ecx = c.esp;  // 005C1C68 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005C1C6A mov [esp+0x1C], esp
    Push(c, 0x8091DCu);  // 005C1C6E push 0x8091DC
    CallAt(c, 0x0011EB50, 0x005C1C78);  // 005C1C73 call 0x0011EB50
    CallAt(c, 0x005BD860, 0x005C1C7D);  // 005C1C78 call 0x005BD860
    c.ecx = c.esp;  // 005C1C7D mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005C1C7F mov [esp+0x1C], esp
    Push(c, 0x808F34u);  // 005C1C83 push 0x808F34
    CallAt(c, 0x0011EB50, 0x005C1C8D);  // 005C1C88 call 0x0011EB50
    CallAt(c, 0x005BD860, 0x005C1C92);  // 005C1C8D call 0x005BD860
    c.ecx = c.esp;  // 005C1C92 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005C1C94 mov [esp+0x1C], esp
    Push(c, 0x8092BCu);  // 005C1C98 push 0x8092BC
    CallAt(c, 0x0011EB50, 0x005C1CA2);  // 005C1C9D call 0x0011EB50
    CallAt(c, 0x005BD800, 0x005C1CA7);  // 005C1CA2 call 0x005BD800
    c.ecx = c.esp;  // 005C1CA7 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005C1CA9 mov [esp+0x1C], esp
    Push(c, 0x8092B0u);  // 005C1CAD push 0x8092B0
    CallAt(c, 0x0011EB50, 0x005C1CB7);  // 005C1CB2 call 0x0011EB50
    CallAt(c, 0x005BD800, 0x005C1CBC);  // 005C1CB7 call 0x005BD800
    c.ecx = c.esp;  // 005C1CBC mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005C1CBE mov [esp+0x1C], esp
    Push(c, 0x808AB0u);  // 005C1CC2 push 0x808AB0
    CallAt(c, 0x0011EB50, 0x005C1CCC);  // 005C1CC7 call 0x0011EB50
    CallAt(c, 0x005BD800, 0x005C1CD1);  // 005C1CCC call 0x005BD800
    c.ecx = R32(c.esp + 0x44u);  // 005C1CD1 mov ecx, [esp+0x44]
    c.esp = c.esp + 0x4u;  // 005C1CD5 add esp, 0x04
    c.edi = Pop(c);  // 005C1CD8 pop edi
    c.esi = Pop(c);  // 005C1CD9 pop esi
    c.ebp = Pop(c);  // 005C1CDA pop ebp
    W32(c.fs_base, c.ecx);  // 005C1CDB mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005C1CE2 pop ebx
    c.esp = c.esp + 0x3Cu;  // 005C1CE3 add esp, 0x3C
    return Ret(c);  // 005C1CE6 ret
}

// BroLvl_gela_Event11Tillman_WaitFrames_5C5690 (005C5690): the texts tillman, Col.Young, tillman_friend2, event11_30cal_guy1, jl312, targetname, event11_t_chain1, event11_t_chain2; calls ScriptString_FromText, ScriptString_Release, Scr_WaitFrames, ScriptString_Copy, Scr_WaitTill; the script interface's 0x9221C4, 0x922520, 0x922D2C, 0x922928, 0x92216C, 0x92268C, 0x9221CC, 0x922618, 0x922688; an SEH frame
void BroLvl_gela_Event11Tillman_WaitFrames_5C5690(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005C5690 push 0xFFFFFFFF
    Push(c, 0x34F7C7u);  // 005C5692 push 0x34F7C7
    c.eax = R32(c.fs_base);  // 005C5697 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005C569D push eax
    W32(c.fs_base, c.esp);  // 005C569E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 005C56A5 sub esp, 0x18
    Push(c, c.ebx);  // 005C56A8 push ebx
    Push(c, c.esi);  // 005C56A9 push esi
    Push(c, c.edi);  // 005C56AA push edi
    Push(c, 0x80A108u);  // 005C56AB push 0x80A108
    c.ecx = c.esp + 0x18u;  // 005C56B0 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005C56B9);  // 005C56B4 call 0x0011EB50
    Push(c, 0x0u);  // 005C56B9 push 0x00
    Push(c, 0x0u);  // 005C56BB push 0x00
    Push(c, 0x0u);  // 005C56BD push 0x00
    c.eax = c.esp + 0x20u;  // 005C56BF lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 005C56C3 push 0xD786B4C
    Push(c, c.eax);  // 005C56C8 push eax
    W32(c.esp + 0x40u, 0x0u);  // 005C56C9 mov dword ptr [esp+0x40], 0x00
    CallAt(c, R32(0x9221C4u), 0x005C56D7);  // 005C56D1 call [0x009221C4]
    Push(c, 0x0u);  // 005C56D7 push 0x00
    Push(c, c.eax);  // 005C56D9 push eax
    CallAt(c, R32(0x922520u), 0x005C56E0);  // 005C56DA call [0x00922520]
    c.ecx = R32(0x921EBCu);  // 005C56E0 mov ecx, [0x00921EBC]
    W32(c.ecx + 0x844u, c.eax);  // 005C56E6 mov [ecx+0x844], eax
    c.esi = c.esi | 0xFFFFFFFFu;  // 005C56EC or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x1Cu;  // 005C56EF add esp, 0x1C
    c.ecx = c.esp + 0x14u;  // 005C56F2 lea ecx, [esp+0x14]
    W32(c.esp + 0x2Cu, c.esi);  // 005C56F6 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x005C56FF);  // 005C56FA call 0x0011D640
    Push(c, 0x3u);  // 005C56FF push 0x03
    CallAt(c, 0x0011E540, 0x005C5706);  // 005C5701 call 0x0011E540
    c.esp = c.esp + 0x4u;  // 005C5706 add esp, 0x04
    Push(c, 0x80A0FCu);  // 005C5709 push 0x80A0FC
    c.ecx = c.esp + 0x18u;  // 005C570E lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005C5717);  // 005C5712 call 0x0011EB50
    c.edi = R32(0x921EBCu);  // 005C5717 mov edi, [0x00921EBC]
    Push(c, c.ecx);  // 005C571D push ecx
    c.edx = c.esp + 0x18u;  // 005C571E lea edx, [esp+0x18]
    c.ecx = c.esp;  // 005C5722 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005C5724 mov [esp+0x1C], esp
    Push(c, c.edx);  // 005C5728 push edx
    W32(c.esp + 0x34u, 0x1u);  // 005C5729 mov dword ptr [esp+0x34], 0x01
    c.edi = c.edi + 0x844u;  // 005C5731 add edi, 0x844
    CallAt(c, 0x0011D5E0, 0x005C573C);  // 005C5737 call 0x0011D5E0
    c.eax = R32(c.edi);  // 005C573C mov eax, [edi]
    Push(c, c.eax);  // 005C573E push eax
    CallAt(c, R32(0x922D2Cu), 0x005C5745);  // 005C573F call [0x00922D2C]
    c.esp = c.esp + 0x8u;  // 005C5745 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 005C5748 lea ecx, [esp+0x14]
    W32(c.esp + 0x2Cu, c.esi);  // 005C574C mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x005C5755);  // 005C5750 call 0x0011D640
    c.ecx = R32(0x921EBCu);  // 005C5755 mov ecx, [0x00921EBC]
    c.edi = R32(c.ecx + 0x844u);  // 005C575B mov edi, [ecx+0x844]
    Push(c, 0xCu);  // 005C5761 push 0x0C
    CallAt(c, R32(0x922928u), 0x005C5769);  // 005C5763 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005C5769 add esp, 0x04
    if (c.eax != 0) {  // 005C576E jz 0x005C5782
        W32(c.eax, 0x7F5BA0u);  // 005C5770 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x1A95A0u);  // 005C5776 mov dword ptr [eax+0x04], 0x1A95A0
        W32(c.eax + 0x8u, c.edi);  // 005C577D mov [eax+0x08], edi
        goto loc_005C5784;  // 005C5780 jmp 0x005C5784
    }
    c.eax = 0u;  // 005C5782 xor eax, eax
loc_005C5784:
    Push(c, 0x0u);  // 005C5784 push 0x00
    Push(c, c.eax);  // 005C5786 push eax
    Push(c, c.edi);  // 005C5787 push edi
    Push(c, 0x0u);  // 005C5788 push 0x00
    Push(c, 0x0u);  // 005C578A push 0x00
    Push(c, 0x0u);  // 005C578C push 0x00
    CallAt(c, R32(0x92216Cu), 0x005C5794);  // 005C578E call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005C5794 add esp, 0x18
    Push(c, 0x80A0ECu);  // 005C5797 push 0x80A0EC
    c.ecx = c.esp + 0x18u;  // 005C579C lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005C57A5);  // 005C57A0 call 0x0011EB50
    Push(c, 0x0u);  // 005C57A5 push 0x00
    Push(c, 0x0u);  // 005C57A7 push 0x00
    Push(c, 0x0u);  // 005C57A9 push 0x00
    c.edx = c.esp + 0x20u;  // 005C57AB lea edx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 005C57AF push 0xD786B4C
    Push(c, c.edx);  // 005C57B4 push edx
    W32(c.esp + 0x40u, 0x2u);  // 005C57B5 mov dword ptr [esp+0x40], 0x02
    CallAt(c, R32(0x9221C4u), 0x005C57C3);  // 005C57BD call [0x009221C4]
    Push(c, 0x0u);  // 005C57C3 push 0x00
    Push(c, c.eax);  // 005C57C5 push eax
    CallAt(c, R32(0x922520u), 0x005C57CC);  // 005C57C6 call [0x00922520]
    c.ecx = R32(0x921EBCu);  // 005C57CC mov ecx, [0x00921EBC]
    W32(c.ecx + 0x8D8u, c.eax);  // 005C57D2 mov [ecx+0x8D8], eax
    c.esp = c.esp + 0x1Cu;  // 005C57D8 add esp, 0x1C
    c.ecx = c.esp + 0x14u;  // 005C57DB lea ecx, [esp+0x14]
    W32(c.esp + 0x2Cu, c.esi);  // 005C57DF mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x005C57E8);  // 005C57E3 call 0x0011D640
    c.eax = R32(0x921EBCu);  // 005C57E8 mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x844u);  // 005C57ED mov ecx, [eax+0x844]
    c.eax = R32(c.eax + 0x8D8u);  // 005C57F3 mov eax, [eax+0x8D8]
    Push(c, c.ecx);  // 005C57F9 push ecx
    Push(c, c.eax);  // 005C57FA push eax
    CallAt(c, R32(0x92268Cu), 0x005C5801);  // 005C57FB call [0x0092268C]
    c.esp = c.esp + 0x8u;  // 005C5801 add esp, 0x08
    Push(c, 0x80A0D8u);  // 005C5804 push 0x80A0D8
    c.ecx = c.esp + 0x18u;  // 005C5809 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005C5812);  // 005C580D call 0x0011EB50
    Push(c, 0x0u);  // 005C5812 push 0x00
    Push(c, 0x0u);  // 005C5814 push 0x00
    Push(c, 0x0u);  // 005C5816 push 0x00
    c.edx = c.esp + 0x20u;  // 005C5818 lea edx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 005C581C push 0xD786B4C
    Push(c, c.edx);  // 005C5821 push edx
    W32(c.esp + 0x40u, 0x3u);  // 005C5822 mov dword ptr [esp+0x40], 0x03
    CallAt(c, R32(0x9221C4u), 0x005C5830);  // 005C582A call [0x009221C4]
    Push(c, 0x0u);  // 005C5830 push 0x00
    Push(c, c.eax);  // 005C5832 push eax
    CallAt(c, R32(0x922520u), 0x005C5839);  // 005C5833 call [0x00922520]
    c.esp = c.esp + 0x1Cu;  // 005C5839 add esp, 0x1C
    c.ecx = c.esp + 0x14u;  // 005C583C lea ecx, [esp+0x14]
    c.edi = c.eax;  // 005C5840 mov edi, eax
    W32(c.esp + 0x2Cu, c.esi);  // 005C5842 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x005C584B);  // 005C5846 call 0x0011D640
    Push(c, 0x80A0D0u);  // 005C584B push 0x80A0D0
    c.ecx = c.esp + 0x18u;  // 005C5850 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005C5859);  // 005C5854 call 0x0011EB50
    Push(c, 0x0u);  // 005C5859 push 0x00
    Push(c, 0x0u);  // 005C585B push 0x00
    Push(c, 0x0u);  // 005C585D push 0x00
    c.eax = c.esp + 0x20u;  // 005C585F lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 005C5863 push 0xD786B4C
    Push(c, c.eax);  // 005C5868 push eax
    W32(c.esp + 0x40u, 0x4u);  // 005C5869 mov dword ptr [esp+0x40], 0x04
    CallAt(c, R32(0x9221C4u), 0x005C5877);  // 005C5871 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005C5877 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 005C587A lea ecx, [esp+0x14]
    c.ebx = c.eax;  // 005C587E mov ebx, eax
    W32(c.esp + 0x2Cu, c.esi);  // 005C5880 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x005C5889);  // 005C5884 call 0x0011D640
    Push(c, 0x10u);  // 005C5889 push 0x10
    CallAt(c, R32(0x922928u), 0x005C5891);  // 005C588B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005C5891 add esp, 0x04
    if (c.eax != 0) {  // 005C5896 jz 0x005C58AD
        W32(c.eax, 0x7F4A28u);  // 005C5898 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x5B8A40u);  // 005C589E mov dword ptr [eax+0x04], 0x5B8A40
        W32(c.eax + 0x8u, c.edi);  // 005C58A5 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.ebx);  // 005C58A8 mov [eax+0x0C], ebx
        goto loc_005C58AF;  // 005C58AB jmp 0x005C58AF
    }
    c.eax = 0u;  // 005C58AD xor eax, eax
loc_005C58AF:
    Push(c, 0x0u);  // 005C58AF push 0x00
    Push(c, c.eax);  // 005C58B1 push eax
    Push(c, c.edi);  // 005C58B2 push edi
    Push(c, 0x0u);  // 005C58B3 push 0x00
    Push(c, 0x0u);  // 005C58B5 push 0x00
    Push(c, 0x0u);  // 005C58B7 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005C58BF);  // 005C58B9 call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005C58BF mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005C58C4 add esp, 0x18
    if (c.eax != 0) {  // 005C58C9 jz 0x005C58D0
        c.ecx = c.eax + 0x4u;  // 005C58CB lea ecx, [eax+0x04]
        goto loc_005C58D2;  // 005C58CE jmp 0x005C58D2
    }
    c.ecx = 0u;  // 005C58D0 xor ecx, ecx
loc_005C58D2:
    c.eax = 0x1DA5DB7Fu;  // 005C58D2 mov eax, 0x1DA5DB7F
    Push(c, c.eax);  // 005C58D7 push eax
    Push(c, c.ecx);  // 005C58D8 push ecx
    c.ecx = R32(c.ecx);  // 005C58D9 mov ecx, [ecx]
    c.eax = c.esp;  // 005C58DB mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 005C58DD mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 005C58E1 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005C58E8);  // 005C58E3 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005C58E8 add esp, 0x08
    Push(c, 0x82DDA8u);  // 005C58EB push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 005C58F0 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x005C58F9);  // 005C58F4 call 0x0011EB50
    c.ebx = 0x5u;  // 005C58F9 mov ebx, 0x05
    Push(c, 0x80A0BCu);  // 005C58FE push 0x80A0BC
    c.ecx = c.esp + 0x18u;  // 005C5903 lea ecx, [esp+0x18]
    W32(c.esp + 0x30u, c.ebx);  // 005C5907 mov [esp+0x30], ebx
    CallAt(c, 0x0011EB50, 0x005C5910);  // 005C590B call 0x0011EB50
    Push(c, 0x0u);  // 005C5910 push 0x00
    Push(c, 0x0u);  // 005C5912 push 0x00
    c.edx = c.esp + 0x20u;  // 005C5914 lea edx, [esp+0x20]
    Push(c, c.edx);  // 005C5918 push edx
    c.eax = c.esp + 0x20u;  // 005C5919 lea eax, [esp+0x20]
    Push(c, c.eax);  // 005C591D push eax
    W8(c.esp + 0x3Cu, uint8_t(0x6u));  // 005C591E mov byte ptr [esp+0x3C], 0x06
    CallAt(c, R32(0x9221CCu), 0x005C5929);  // 005C5923 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 005C5929 add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0xCu, c.eax);  // 005C592E mov [esp+0x0C], eax
    if (ua == ub) {  // 005C5932 jnz 0x005C593C
        W32(c.esp + 0xCu, 0x0u);  // 005C5934 mov dword ptr [esp+0x0C], 0x00
    }
    c.ecx = c.esp + 0x14u;  // 005C593C lea ecx, [esp+0x14]
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 005C5940 mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x005C5949);  // 005C5944 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 005C5949 lea ecx, [esp+0x18]
    W32(c.esp + 0x2Cu, c.esi);  // 005C594D mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x005C5956);  // 005C5951 call 0x0011D640
    Push(c, 0x82DDA8u);  // 005C5956 push 0x82DDA8
    c.ecx = c.esp + 0x24u;  // 005C595B lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x005C5964);  // 005C595F call 0x0011EB50
    c.ebx = 0x7u;  // 005C5964 mov ebx, 0x07
    Push(c, 0x80A0A8u);  // 005C5969 push 0x80A0A8
    c.ecx = c.esp + 0x20u;  // 005C596E lea ecx, [esp+0x20]
    W32(c.esp + 0x30u, c.ebx);  // 005C5972 mov [esp+0x30], ebx
    CallAt(c, 0x0011EB50, 0x005C597B);  // 005C5976 call 0x0011EB50
    Push(c, 0x0u);  // 005C597B push 0x00
    Push(c, 0x0u);  // 005C597D push 0x00
    c.ecx = c.esp + 0x28u;  // 005C597F lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 005C5983 push ecx
    c.edx = c.esp + 0x28u;  // 005C5984 lea edx, [esp+0x28]
    Push(c, c.edx);  // 005C5988 push edx
    W8(c.esp + 0x3Cu, uint8_t(0x8u));  // 005C5989 mov byte ptr [esp+0x3C], 0x08
    CallAt(c, R32(0x9221CCu), 0x005C5994);  // 005C598E call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 005C5994 add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x10u, c.eax);  // 005C5999 mov [esp+0x10], eax
    if (ua == ub) {  // 005C599D jnz 0x005C59A7
        W32(c.esp + 0x10u, 0x0u);  // 005C599F mov dword ptr [esp+0x10], 0x00
    }
    c.ecx = c.esp + 0x1Cu;  // 005C59A7 lea ecx, [esp+0x1C]
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 005C59AB mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x005C59B4);  // 005C59AF call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 005C59B4 lea ecx, [esp+0x20]
    W32(c.esp + 0x2Cu, c.esi);  // 005C59B8 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x005C59C1);  // 005C59BC call 0x0011D640
    c.eax = R32(0x921EBCu);  // 005C59C1 mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x844u);  // 005C59C6 mov eax, [eax+0x844]
    c.ecx = c.esp + 0xCu;  // 005C59CC lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005C59D0 push ecx
    Push(c, c.eax);  // 005C59D1 push eax
    CallAt(c, R32(0x922618u), 0x005C59D8);  // 005C59D2 call [0x00922618]
    c.edx = R32(0x921EBCu);  // 005C59D8 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x844u);  // 005C59DE mov eax, [edx+0x844]
    c.ecx = c.esp + 0x14u;  // 005C59E4 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 005C59E8 push ecx
    Push(c, c.eax);  // 005C59E9 push eax
    CallAt(c, R32(0x922688u), 0x005C59F0);  // 005C59EA call [0x00922688]
    c.eax = R32(0x921EBCu);  // 005C59F0 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x10u;  // 005C59F5 add esp, 0x10
    if (c.eax != 0) {  // 005C59FA jz 0x005C5A01
        c.eax = c.eax + 0x4u;  // 005C59FC add eax, 0x04
        goto loc_005C5A03;  // 005C59FF jmp 0x005C5A03
    }
    c.eax = 0u;  // 005C5A01 xor eax, eax
loc_005C5A03:
    c.edx = R32(c.eax);  // 005C5A03 mov edx, [eax]
    c.ecx = 0x1DA5DB7Eu;  // 005C5A05 mov ecx, 0x1DA5DB7E
    Push(c, c.ecx);  // 005C5A0A push ecx
    Push(c, c.ecx);  // 005C5A0B push ecx
    c.ecx = c.esp;  // 005C5A0C mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 005C5A0E mov [esp+0x20], esp
    W32(c.ecx, c.edx);  // 005C5A12 mov [ecx], edx
    CallAt(c, 0x0011E570, 0x005C5A19);  // 005C5A14 call 0x0011E570
    c.ecx = R32(0x921EBCu);  // 005C5A19 mov ecx, [0x00921EBC]
    c.edx = R32(c.ecx + 0x844u);  // 005C5A1F mov edx, [ecx+0x844]
    c.eax = c.esp + 0x18u;  // 005C5A25 lea eax, [esp+0x18]
    Push(c, c.eax);  // 005C5A29 push eax
    Push(c, c.edx);  // 005C5A2A push edx
    CallAt(c, R32(0x922618u), 0x005C5A31);  // 005C5A2B call [0x00922618]
    c.ecx = R32(0x921EBCu);  // 005C5A31 mov ecx, [0x00921EBC]
    c.edx = R32(c.ecx + 0x844u);  // 005C5A37 mov edx, [ecx+0x844]
    c.eax = c.esp + 0x20u;  // 005C5A3D lea eax, [esp+0x20]
    Push(c, c.eax);  // 005C5A41 push eax
    Push(c, c.edx);  // 005C5A42 push edx
    CallAt(c, R32(0x922688u), 0x005C5A49);  // 005C5A43 call [0x00922688]
    c.ecx = R32(c.esp + 0x3Cu);  // 005C5A49 mov ecx, [esp+0x3C]
    c.esp = c.esp + 0x18u;  // 005C5A4D add esp, 0x18
    c.edi = Pop(c);  // 005C5A50 pop edi
    c.esi = Pop(c);  // 005C5A51 pop esi
    W32(c.fs_base, c.ecx);  // 005C5A52 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005C5A59 pop ebx
    c.esp = c.esp + 0x24u;  // 005C5A5A add esp, 0x24
    return Ret(c);  // 005C5A5D ret
}

// BroLvl_gela_Event10EndScene_Wait_5C5A60 (005C5A60): the texts event10_end_open_door, GEL_E11L02_HAW_AlrightLet, GEL_E11L01_KEL_ThereSarge, GEL_E11L08_KEL_CoveringFi, COL.TILLMAN Good to see you, Sergeant.,  What outfit you boys from? , SGT.HAWKINS 16th, sir.  Fox company., GEL_E11L04_HAW_16thSirFox, GEL_E11L12_HAW_ThatsItITh; calls ScriptString_FromText, BroLvl_gela_WaitTriggerOff, ScriptString_Release, Scr_Wait, Scr_WaitTill, ScrCall_SendGameMessageBoldCStr_GELA, ScrCall_SendGameMessageBoldCStr_LIBEATOR, Scr_WaitFrames; the script interface's 0x92220C, 0x9221A4, 0x922928, 0x92216C; an SEH frame
void BroLvl_gela_Event10EndScene_Wait_5C5A60(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005C5A60 push 0xFFFFFFFF
    Push(c, 0x34F7F9u);  // 005C5A62 push 0x34F7F9
    c.eax = R32(c.fs_base);  // 005C5A67 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005C5A6D push eax
    W32(c.fs_base, c.esp);  // 005C5A6E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 005C5A75 sub esp, 0x08
    Push(c, c.esi);  // 005C5A78 push esi
    Push(c, c.edi);  // 005C5A79 push edi
    Push(c, c.ecx);  // 005C5A7A push ecx
    c.ecx = c.esp;  // 005C5A7B mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 005C5A7D mov [esp+0x0C], esp
    Push(c, 0x80A20Cu);  // 005C5A81 push 0x80A20C
    CallAt(c, 0x0011EB50, 0x005C5A8B);  // 005C5A86 call 0x0011EB50
    CallAt(c, 0x005BD600, 0x005C5A90);  // 005C5A8B call 0x005BD600
    c.esp = c.esp + 0x4u;  // 005C5A90 add esp, 0x04
    Push(c, 0x80A1F0u);  // 005C5A93 push 0x80A1F0
    c.ecx = c.esp + 0xCu;  // 005C5A98 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005C5AA1);  // 005C5A9C call 0x0011EB50
    c.eax = R32(0x921EBCu);  // 005C5AA1 mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x864u);  // 005C5AA6 mov eax, [eax+0x864]
    Push(c, 0x0u);  // 005C5AAC push 0x00
    Push(c, 0x0u);  // 005C5AAE push 0x00
    c.ecx = c.esp + 0x10u;  // 005C5AB0 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005C5AB4 push ecx
    Push(c, c.eax);  // 005C5AB5 push eax
    W32(c.esp + 0x28u, 0x0u);  // 005C5AB6 mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x92220Cu), 0x005C5AC4);  // 005C5ABE call [0x0092220C]
    c.edi = c.edi | 0xFFFFFFFFu;  // 005C5AC4 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 005C5AC7 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 005C5ACA lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, c.edi);  // 005C5ACE mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x005C5AD7);  // 005C5AD2 call 0x0011D640
    Push(c, 0x40400000u);  // 005C5AD7 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x005C5AE1);  // 005C5ADC call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005C5AE1 add esp, 0x04
    Push(c, 0x80A1D4u);  // 005C5AE4 push 0x80A1D4
    c.ecx = c.esp + 0xCu;  // 005C5AE9 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005C5AF2);  // 005C5AED call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005C5AF2 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x840u);  // 005C5AF8 mov eax, [edx+0x840]
    Push(c, 0x0u);  // 005C5AFE push 0x00
    Push(c, 0x0u);  // 005C5B00 push 0x00
    c.ecx = c.esp + 0x10u;  // 005C5B02 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005C5B06 push ecx
    Push(c, c.eax);  // 005C5B07 push eax
    W32(c.esp + 0x28u, 0x1u);  // 005C5B08 mov dword ptr [esp+0x28], 0x01
    CallAt(c, R32(0x92220Cu), 0x005C5B16);  // 005C5B10 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005C5B16 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 005C5B19 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, c.edi);  // 005C5B1D mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x005C5B26);  // 005C5B21 call 0x0011D640
    Push(c, 0x40000000u);  // 005C5B26 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x005C5B30);  // 005C5B2B call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005C5B30 add esp, 0x04
    Push(c, 0x80A1B8u);  // 005C5B33 push 0x80A1B8
    c.ecx = c.esp + 0xCu;  // 005C5B38 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005C5B41);  // 005C5B3C call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005C5B41 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x840u);  // 005C5B47 mov eax, [edx+0x840]
    Push(c, 0x0u);  // 005C5B4D push 0x00
    Push(c, 0x0u);  // 005C5B4F push 0x00
    c.ecx = c.esp + 0x10u;  // 005C5B51 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005C5B55 push ecx
    Push(c, c.eax);  // 005C5B56 push eax
    W32(c.esp + 0x28u, 0x2u);  // 005C5B57 mov dword ptr [esp+0x28], 0x02
    CallAt(c, R32(0x92220Cu), 0x005C5B65);  // 005C5B5F call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005C5B65 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 005C5B68 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, c.edi);  // 005C5B6C mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x005C5B75);  // 005C5B70 call 0x0011D640
    c.eax = R32(0x921EBCu);  // 005C5B75 mov eax, [0x00921EBC]
    if (c.eax != 0) {  // 005C5B7C jz 0x005C5B83
        c.ecx = c.eax + 0x4u;  // 005C5B7E lea ecx, [eax+0x04]
        goto loc_005C5B85;  // 005C5B81 jmp 0x005C5B85
    }
    c.ecx = 0u;  // 005C5B83 xor ecx, ecx
loc_005C5B85:
    c.edx = R32(c.ecx);  // 005C5B85 mov edx, [ecx]
    c.eax = 0xA8BB9B45u;  // 005C5B87 mov eax, 0xA8BB9B45
    Push(c, c.eax);  // 005C5B8C push eax
    Push(c, c.ecx);  // 005C5B8D push ecx
    c.eax = c.esp;  // 005C5B8E mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 005C5B90 mov [esp+0x10], esp
    W32(c.eax, c.edx);  // 005C5B94 mov [eax], edx
    CallAt(c, 0x0011E570, 0x005C5B9B);  // 005C5B96 call 0x0011E570
    c.eax = R32(0x921EBCu);  // 005C5B9B mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005C5BA0 add esp, 0x08
    if (c.eax != 0) {  // 005C5BA5 jz 0x005C5BAC
        c.eax = c.eax + 0x4u;  // 005C5BA7 add eax, 0x04
        goto loc_005C5BAE;  // 005C5BAA jmp 0x005C5BAE
    }
    c.eax = 0u;  // 005C5BAC xor eax, eax
loc_005C5BAE:
    c.eax = R32(c.eax);  // 005C5BAE mov eax, [eax]
    Push(c, 0x733B761Cu);  // 005C5BB0 push 0x733B761C
    Push(c, c.eax);  // 005C5BB5 push eax
    CallAt(c, R32(0x9221A4u), 0x005C5BBC);  // 005C5BB6 call [0x009221A4]
    c.eax = R32(0x921EBCu);  // 005C5BBC mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005C5BC1 add esp, 0x08
    if (c.eax != 0) {  // 005C5BC6 jz 0x005C5BCD
        c.eax = c.eax + 0x4u;  // 005C5BC8 add eax, 0x04
        goto loc_005C5BCF;  // 005C5BCB jmp 0x005C5BCF
    }
    c.eax = 0u;  // 005C5BCD xor eax, eax
loc_005C5BCF:
    c.esi = R32(c.eax);  // 005C5BCF mov esi, [eax]
    Push(c, 0x10u);  // 005C5BD1 push 0x10
    CallAt(c, R32(0x922928u), 0x005C5BD9);  // 005C5BD3 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005C5BD9 add esp, 0x04
    if (c.eax != 0) {  // 005C5BDE jz 0x005C5BF9
        W32(c.eax, 0x7F4A1Cu);  // 005C5BE0 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x5BCA20u);  // 005C5BE6 mov dword ptr [eax+0x04], 0x5BCA20
        W32(c.eax + 0x8u, c.esi);  // 005C5BED mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0xEu);  // 005C5BF0 mov dword ptr [eax+0x0C], 0x0E
        goto loc_005C5BFB;  // 005C5BF7 jmp 0x005C5BFB
    }
    c.eax = 0u;  // 005C5BF9 xor eax, eax
loc_005C5BFB:
    Push(c, 0x0u);  // 005C5BFB push 0x00
    Push(c, c.eax);  // 005C5BFD push eax
    Push(c, c.esi);  // 005C5BFE push esi
    Push(c, 0x0u);  // 005C5BFF push 0x00
    Push(c, 0x0u);  // 005C5C01 push 0x00
    Push(c, 0x0u);  // 005C5C03 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005C5C0B);  // 005C5C05 call [0x0092216C]
    Push(c, 0x80A190u);  // 005C5C0B push 0x80A190
    CallAt(c, 0x006025B0, 0x005C5C15);  // 005C5C10 call 0x006025B0
    Push(c, 0x80A170u);  // 005C5C15 push 0x80A170
    CallAt(c, 0x005B45B0, 0x005C5C1F);  // 005C5C1A call 0x005B45B0
    Push(c, 0x40800000u);  // 005C5C1F push 0x40800000
    CallAt(c, 0x0011E4F0, 0x005C5C29);  // 005C5C24 call 0x0011E4F0
    Push(c, 0x80A148u);  // 005C5C29 push 0x80A148
    CallAt(c, 0x006025B0, 0x005C5C33);  // 005C5C2E call 0x006025B0
    c.esp = c.esp + 0x28u;  // 005C5C33 add esp, 0x28
    Push(c, 0x80A12Cu);  // 005C5C36 push 0x80A12C
    c.ecx = c.esp + 0xCu;  // 005C5C3B lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005C5C44);  // 005C5C3F call 0x0011EB50
    c.eax = R32(0x921EBCu);  // 005C5C44 mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x864u);  // 005C5C49 mov eax, [eax+0x864]
    Push(c, 0x0u);  // 005C5C4F push 0x00
    Push(c, 0x0u);  // 005C5C51 push 0x00
    c.ecx = c.esp + 0x10u;  // 005C5C53 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005C5C57 push ecx
    Push(c, c.eax);  // 005C5C58 push eax
    W32(c.esp + 0x28u, 0x3u);  // 005C5C59 mov dword ptr [esp+0x28], 0x03
    CallAt(c, R32(0x92220Cu), 0x005C5C67);  // 005C5C61 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005C5C67 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 005C5C6A lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, c.edi);  // 005C5C6E mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x005C5C77);  // 005C5C72 call 0x0011D640
    Push(c, 0x40200000u);  // 005C5C77 push 0x40200000
    CallAt(c, 0x0011E4F0, 0x005C5C81);  // 005C5C7C call 0x0011E4F0
    Push(c, 0x41400000u);  // 005C5C81 push 0x41400000
    CallAt(c, 0x0011E4F0, 0x005C5C8B);  // 005C5C86 call 0x0011E4F0
    Push(c, 0x2u);  // 005C5C8B push 0x02
    CallAt(c, 0x0011E540, 0x005C5C92);  // 005C5C8D call 0x0011E540
    c.eax = R32(0x921EBCu);  // 005C5C92 mov eax, [0x00921EBC]
    c.esp = c.esp + 0xCu;  // 005C5C97 add esp, 0x0C
    if (c.eax != 0) {  // 005C5C9C jz 0x005C5CA3
        c.eax = c.eax + 0x4u;  // 005C5C9E add eax, 0x04
        goto loc_005C5CA5;  // 005C5CA1 jmp 0x005C5CA5
    }
    c.eax = 0u;  // 005C5CA3 xor eax, eax
loc_005C5CA5:
    c.eax = R32(c.eax);  // 005C5CA5 mov eax, [eax]
    Push(c, 0x1DA5DB7Fu);  // 005C5CA7 push 0x1DA5DB7F
    Push(c, c.eax);  // 005C5CAC push eax
    CallAt(c, R32(0x9221A4u), 0x005C5CB3);  // 005C5CAD call [0x009221A4]
    c.eax = R32(0x921EBCu);  // 005C5CB3 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005C5CB8 add esp, 0x08
    if (c.eax != 0) {  // 005C5CBD jz 0x005C5CC4
        c.eax = c.eax + 0x4u;  // 005C5CBF add eax, 0x04
        goto loc_005C5CC6;  // 005C5CC2 jmp 0x005C5CC6
    }
    c.eax = 0u;  // 005C5CC4 xor eax, eax
loc_005C5CC6:
    c.esi = R32(c.eax);  // 005C5CC6 mov esi, [eax]
    Push(c, 0xCu);  // 005C5CC8 push 0x0C
    CallAt(c, R32(0x922928u), 0x005C5CD0);  // 005C5CCA call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005C5CD0 add esp, 0x04
    if (c.eax != 0) {  // 005C5CD5 jz 0x005C5CE9
        W32(c.eax, 0x7F5BA0u);  // 005C5CD7 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5B8A80u);  // 005C5CDD mov dword ptr [eax+0x04], 0x5B8A80
        W32(c.eax + 0x8u, c.esi);  // 005C5CE4 mov [eax+0x08], esi
        goto loc_005C5CEB;  // 005C5CE7 jmp 0x005C5CEB
    }
    c.eax = 0u;  // 005C5CE9 xor eax, eax
loc_005C5CEB:
    Push(c, 0x0u);  // 005C5CEB push 0x00
    Push(c, c.eax);  // 005C5CED push eax
    Push(c, c.esi);  // 005C5CEE push esi
    Push(c, 0x0u);  // 005C5CEF push 0x00
    Push(c, 0x0u);  // 005C5CF1 push 0x00
    Push(c, 0x0u);  // 005C5CF3 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005C5CFB);  // 005C5CF5 call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005C5CFB mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005C5D00 add esp, 0x18
    if (c.eax != 0) {  // 005C5D05 jz 0x005C5D0C
        c.ecx = c.eax + 0x4u;  // 005C5D07 lea ecx, [eax+0x04]
        goto loc_005C5D0E;  // 005C5D0A jmp 0x005C5D0E
    }
    c.ecx = 0u;  // 005C5D0C xor ecx, ecx
loc_005C5D0E:
    c.edx = R32(c.ecx);  // 005C5D0E mov edx, [ecx]
    c.eax = 0x1DA5DB7Eu;  // 005C5D10 mov eax, 0x1DA5DB7E
    Push(c, c.eax);  // 005C5D15 push eax
    Push(c, c.ecx);  // 005C5D16 push ecx
    c.eax = c.esp;  // 005C5D17 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 005C5D19 mov [esp+0x10], esp
    W32(c.eax, c.edx);  // 005C5D1D mov [eax], edx
    CallAt(c, 0x0011E570, 0x005C5D24);  // 005C5D1F call 0x0011E570
    c.eax = R32(0x921EBCu);  // 005C5D24 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005C5D29 add esp, 0x08
    if (c.eax != 0) {  // 005C5D2E jz 0x005C5D35
        c.eax = c.eax + 0x4u;  // 005C5D30 add eax, 0x04
        goto loc_005C5D37;  // 005C5D33 jmp 0x005C5D37
    }
    c.eax = 0u;  // 005C5D35 xor eax, eax
loc_005C5D37:
    c.esi = R32(c.eax);  // 005C5D37 mov esi, [eax]
    Push(c, 0xCu);  // 005C5D39 push 0x0C
    CallAt(c, R32(0x922928u), 0x005C5D41);  // 005C5D3B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005C5D41 add esp, 0x04
    if (c.eax != 0) {  // 005C5D46 jz 0x005C5D5A
        W32(c.eax, 0x7F5BA0u);  // 005C5D48 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5B8BC0u);  // 005C5D4E mov dword ptr [eax+0x04], 0x5B8BC0
        W32(c.eax + 0x8u, c.esi);  // 005C5D55 mov [eax+0x08], esi
        goto loc_005C5D5C;  // 005C5D58 jmp 0x005C5D5C
    }
    c.eax = 0u;  // 005C5D5A xor eax, eax
loc_005C5D5C:
    Push(c, 0x0u);  // 005C5D5C push 0x00
    Push(c, c.eax);  // 005C5D5E push eax
    Push(c, c.esi);  // 005C5D5F push esi
    Push(c, 0x0u);  // 005C5D60 push 0x00
    Push(c, 0x0u);  // 005C5D62 push 0x00
    Push(c, 0x0u);  // 005C5D64 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005C5D6C);  // 005C5D66 call [0x0092216C]
    Push(c, 0x40400000u);  // 005C5D6C push 0x40400000
    CallAt(c, 0x0011E4F0, 0x005C5D76);  // 005C5D71 call 0x0011E4F0
    c.eax = R32(0x921EBCu);  // 005C5D76 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x1Cu;  // 005C5D7B add esp, 0x1C
    if (c.eax != 0) {  // 005C5D80 jz 0x005C5D87
        c.ecx = c.eax + 0x4u;  // 005C5D82 lea ecx, [eax+0x04]
        goto loc_005C5D89;  // 005C5D85 jmp 0x005C5D89
    }
    c.ecx = 0u;  // 005C5D87 xor ecx, ecx
loc_005C5D89:
    c.eax = 0xE120B7B9u;  // 005C5D89 mov eax, 0xE120B7B9
    Push(c, c.eax);  // 005C5D8E push eax
    Push(c, c.ecx);  // 005C5D8F push ecx
    c.ecx = R32(c.ecx);  // 005C5D90 mov ecx, [ecx]
    c.eax = c.esp;  // 005C5D92 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 005C5D94 mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 005C5D98 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005C5D9F);  // 005C5D9A call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005C5D9F add esp, 0x08
    Push(c, 0x80A110u);  // 005C5DA2 push 0x80A110
    c.ecx = c.esp + 0x10u;  // 005C5DA7 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005C5DB0);  // 005C5DAB call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005C5DB0 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x864u);  // 005C5DB6 mov eax, [edx+0x864]
    Push(c, 0x0u);  // 005C5DBC push 0x00
    Push(c, 0x0u);  // 005C5DBE push 0x00
    c.ecx = c.esp + 0x14u;  // 005C5DC0 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 005C5DC4 push ecx
    Push(c, c.eax);  // 005C5DC5 push eax
    W32(c.esp + 0x28u, 0x4u);  // 005C5DC6 mov dword ptr [esp+0x28], 0x04
    CallAt(c, R32(0x92220Cu), 0x005C5DD4);  // 005C5DCE call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005C5DD4 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 005C5DD7 lea ecx, [esp+0x0C]
    W32(c.esp + 0x18u, c.edi);  // 005C5DDB mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x005C5DE4);  // 005C5DDF call 0x0011D640
    Push(c, 0x40800000u);  // 005C5DE4 push 0x40800000
    CallAt(c, 0x0011E4F0, 0x005C5DEE);  // 005C5DE9 call 0x0011E4F0
    c.ecx = R32(c.esp + 0x14u);  // 005C5DEE mov ecx, [esp+0x14]
    c.esp = c.esp + 0x4u;  // 005C5DF2 add esp, 0x04
    c.edi = Pop(c);  // 005C5DF5 pop edi
    W32(c.fs_base, c.ecx);  // 005C5DF6 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005C5DFD pop esi
    c.esp = c.esp + 0x14u;  // 005C5DFE add esp, 0x14
    return Ret(c);  // 005C5E01 ret
}

// BroLvl_gela_Event2MgNest2_WaitTillLoop_5CAC88 (005CAC88): a piece of BroLvl_gela_Event2MgNest2 (+0x68); the texts BAN_DEN_KEL_Icoulduses, event 2 mg C neutralized, npc_event02_mg_nest_2, targetname, nod_event02_mg_nest_2, trig_evnt02_kcheck220, done, obj 1 - mg nest cleared, 230, SQD_HAW_ALC_05_ClearUp, BAN_BLO_DEN_HaDidjasee, BAN_DEN_BLO_Nevermissa; calls DynArray_Resize, ScriptString_FromText, ScriptString_Release, Scr_HashName, Scr_GetArgStrings, ScrArray_AppendEntityList, DynArray_ReserveInt0_PROLOGUE, BroLvl_gela_DelayedTriggerOff_Wait_5C30F0, BroLvl_gela_SetFriendlyChain, Scr_WaitTill, Scr_Free; the script interface's 0x92268C, 0x92220C, 0x9221A4, 0x922220, 0x922688, 0x9222BC; a loop
void BroLvl_gela_Event2MgNest2_WaitTillLoop_5CAC88(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp;  // 005CAC88 lea esp, [esp]
loc_005CAC90:
    c.ecx = R32(c.eax + 0x878u);  // 005CAC90 mov ecx, [eax+0x878]
    ua = c.esi; ub = c.ecx;
    c.edi = c.eax + 0x870u;  // 005CAC98 lea edi, [eax+0x870]
    if (ua < ub) {  // 005CAC9E jnb 0x005CACA7
        c.ecx = R32(c.edi);  // 005CACA0 mov ecx, [edi]
        c.ecx = c.ecx + c.esi * 4;  // 005CACA2 lea ecx, [ecx+esi*4]
        goto loc_005CACC0;  // 005CACA5 jmp 0x005CACC0
    }
    c.eax = c.esi + 0x1u;  // 005CACA7 lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 005CACAA lea edx, [eax+0x03]
    Push(c, c.edx);  // 005CACAD push edx
    Push(c, c.eax);  // 005CACAE push eax
    c.ecx = c.edi;  // 005CACAF mov ecx, edi
    CallAt(c, 0x00015A90, 0x005CACB6);  // 005CACB1 call 0x00015A90
    c.eax = R32(c.edi);  // 005CACB6 mov eax, [edi]
    c.ecx = c.eax + c.esi * 4;  // 005CACB8 lea ecx, [eax+esi*4]
    c.eax = R32(0x921EBCu);  // 005CACBB mov eax, [0x00921EBC]
loc_005CACC0:
    c.eax = R32(c.eax + 0x7F8u);  // 005CACC0 mov eax, [eax+0x7F8]
    c.ecx = R32(c.ecx);  // 005CACC6 mov ecx, [ecx]
    Push(c, c.eax);  // 005CACC8 push eax
    Push(c, c.ecx);  // 005CACC9 push ecx
    CallAt(c, R32(0x92268Cu), 0x005CACD0);  // 005CACCA call [0x0092268C]
    c.eax = R32(0x921EBCu);  // 005CACD0 mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x878u);  // 005CACD5 mov ecx, [eax+0x878]
    c.esp = c.esp + 0x8u;  // 005CACDB add esp, 0x08
    c.edx = 0u;  // 005CACDE xor edx, edx
    c.esi = c.esi + 1u;  // 005CACE0 inc esi
    SetLow8(c.edx, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 005CACE3 setl dl
    c.ecx = c.edx;  // 005CACE6 mov ecx, edx
    if (c.ecx != c.ebp) goto loc_005CAC90;  // 005CACEA jnz 0x005CAC90
    Push(c, 0x80A768u);  // 005CACEC push 0x80A768
    c.ecx = c.esp + 0x14u;  // 005CACF1 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005CACFA);  // 005CACF5 call 0x0011EB50
    c.eax = R32(0x921EBCu);  // 005CACFA mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x8B8u);  // 005CACFF mov eax, [eax+0x8B8]
    Push(c, c.ebp);  // 005CAD05 push ebp
    Push(c, 0x9BCFE79Fu);  // 005CAD06 push 0x9BCFE79F
    c.ecx = c.esp + 0x18u;  // 005CAD0B lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005CAD0F push ecx
    Push(c, c.eax);  // 005CAD10 push eax
    W32(c.esp + 0x48u, c.ebp);  // 005CAD11 mov [esp+0x48], ebp
    CallAt(c, R32(0x92220Cu), 0x005CAD1B);  // 005CAD15 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005CAD1B add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005CAD1E lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 005CAD22 mov dword ptr [esp+0x38], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005CAD2F);  // 005CAD2A call 0x0011D640
    c.esi = R32(0x921EBCu);  // 005CAD2F mov esi, [0x00921EBC]
    if (c.esi != c.ebp) {  // 005CAD37 jz 0x005CAD3E
        c.esi = c.esi + 0x4u;  // 005CAD39 add esi, 0x04
        goto loc_005CAD40;  // 005CAD3C jmp 0x005CAD40
    }
    c.esi = 0u;  // 005CAD3E xor esi, esi
loc_005CAD40:
    c.edx = c.esp + 0x10u;  // 005CAD40 lea edx, [esp+0x10]
    Push(c, 0x80A63Cu);  // 005CAD44 push 0x80A63C
    Push(c, c.edx);  // 005CAD49 push edx
    CallAt(c, 0x0011D890, 0x005CAD4F);  // 005CAD4A call 0x0011D890
    c.eax = R32(c.eax);  // 005CAD4F mov eax, [eax]
    c.ecx = R32(c.esi);  // 005CAD51 mov ecx, [esi]
    Push(c, c.eax);  // 005CAD53 push eax
    Push(c, c.ecx);  // 005CAD54 push ecx
    CallAt(c, R32(0x9221A4u), 0x005CAD5B);  // 005CAD55 call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 005CAD5B add esp, 0x10
    W32(c.esp + 0x18u, c.ebp);  // 005CAD5E mov [esp+0x18], ebp
    W32(c.esp + 0x1Cu, c.ebp);  // 005CAD62 mov [esp+0x1C], ebp
    W32(c.esp + 0x20u, c.ebp);  // 005CAD66 mov [esp+0x20], ebp
    c.esi = 0x1u;  // 005CAD6A mov esi, 0x01
    W32(c.esp + 0x38u, c.esi);  // 005CAD6F mov [esp+0x38], esi
    W32(c.esp + 0x24u, c.ebp);  // 005CAD73 mov [esp+0x24], ebp
    W32(c.esp + 0x28u, c.ebp);  // 005CAD77 mov [esp+0x28], ebp
    W32(c.esp + 0x2Cu, c.ebp);  // 005CAD7B mov [esp+0x2C], ebp
    SetLow8(c.ebx, 0x2u);  // 005CAD7F mov bl, 0x02
    Push(c, 0x80A750u);  // 005CAD81 push 0x80A750
    c.ecx = c.esp + 0x14u;  // 005CAD86 lea ecx, [esp+0x14]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 005CAD8A mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011EB50, 0x005CAD93);  // 005CAD8E call 0x0011EB50
    Push(c, c.ebp);  // 005CAD93 push ebp
    c.ecx = c.esp + 0x1Cu;  // 005CAD94 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005CAD98 push ecx
    c.eax = 0x2D36ED4Eu;  // 005CAD99 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 005CAD9E push eax
    c.edx = c.esp + 0x1Cu;  // 005CAD9F lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005CADA3 push edx
    W8(c.esp + 0x48u, uint8_t(0x3u));  // 005CADA4 mov byte ptr [esp+0x48], 0x03
    CallAt(c, 0x0011F5D0, 0x005CADAE);  // 005CADA9 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005CADAE add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005CADB1 lea ecx, [esp+0x10]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 005CADB5 mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x005CADBE);  // 005CADB9 call 0x0011D640
    Push(c, 0x82DDA8u);  // 005CADBE push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 005CADC3 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005CADCC);  // 005CADC7 call 0x0011EB50
    Push(c, 0x80A738u);  // 005CADCC push 0x80A738
    c.ecx = c.esp + 0x14u;  // 005CADD1 lea ecx, [esp+0x14]
    W8(c.esp + 0x3Cu, uint8_t(0x4u));  // 005CADD5 mov byte ptr [esp+0x3C], 0x04
    CallAt(c, 0x0011EB50, 0x005CADDF);  // 005CADDA call 0x0011EB50
    c.eax = c.esp + 0x24u;  // 005CADDF lea eax, [esp+0x24]
    Push(c, c.eax);  // 005CADE3 push eax
    c.ecx = c.esp + 0x18u;  // 005CADE4 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005CADE8 push ecx
    c.edx = c.esp + 0x18u;  // 005CADE9 lea edx, [esp+0x18]
    Push(c, c.edx);  // 005CADED push edx
    W8(c.esp + 0x44u, uint8_t(0x5u));  // 005CADEE mov byte ptr [esp+0x44], 0x05
    CallAt(c, 0x0011F1B0, 0x005CADF8);  // 005CADF3 call 0x0011F1B0
    c.esp = c.esp + 0xCu;  // 005CADF8 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 005CADFB lea ecx, [esp+0x10]
    W8(c.esp + 0x38u, uint8_t(0x4u));  // 005CADFF mov byte ptr [esp+0x38], 0x04
    CallAt(c, 0x0011D640, 0x005CAE09);  // 005CAE04 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 005CAE09 lea ecx, [esp+0x14]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 005CAE0D mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x005CAE16);  // 005CAE11 call 0x0011D640
    c.eax = R32(c.esp + 0x20u);  // 005CAE16 mov eax, [esp+0x20]
    c.ecx = 0u;  // 005CAE1A xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebp)) ? 1u : 0u);  // 005CAE1E setnle cl
    if (c.ecx == c.ebp) goto loc_005CAEE0;  // 005CAE23 jz 0x005CAEE0
    c.edi = 0u;  // 005CAE29 xor edi, edi
    goto loc_005CAE30;  // 005CAE2B jmp 0x005CAE30
loc_005CAE30:
    c.ecx = c.esi - 0x1u;  // 005CAE30 lea ecx, [esi-0x01]
    if (c.ecx < c.eax) {  // 005CAE35 jnb 0x005CAE3F
        c.eax = R32(c.esp + 0x18u);  // 005CAE37 mov eax, [esp+0x18]
        c.eax = c.eax + c.edi;  // 005CAE3B add eax, edi
        goto loc_005CAE54;  // 005CAE3D jmp 0x005CAE54
    }
    c.ecx = c.esi + 0x3u;  // 005CAE3F lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 005CAE42 push ecx
    Push(c, c.esi);  // 005CAE43 push esi
    c.ecx = c.esp + 0x20u;  // 005CAE44 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x005CAE4D);  // 005CAE48 call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 005CAE4D mov edx, [esp+0x18]
    c.eax = c.edi + c.edx * 1;  // 005CAE51 lea eax, [edi+edx*1]
loc_005CAE54:
    c.eax = R32(c.eax);  // 005CAE54 mov eax, [eax]
    Push(c, c.eax);  // 005CAE56 push eax
    CallAt(c, R32(0x922220u), 0x005CAE5D);  // 005CAE57 call [0x00922220]
    c.esp = c.esp + 0x4u;  // 005CAE5D add esp, 0x04
    if (c.eax == 0) goto loc_005CAEC4;  // 005CAE62 jz 0x005CAEC4
    c.ecx = R32(c.esp + 0x2Cu);  // 005CAE64 mov ecx, [esp+0x2C]
    c.eax = c.esi - 0x1u;  // 005CAE68 lea eax, [esi-0x01]
    if (c.eax < c.ecx) {  // 005CAE6D jnb 0x005CAE78
        c.eax = R32(c.esp + 0x24u);  // 005CAE6F mov eax, [esp+0x24]
        c.ebp = c.edi + c.eax * 1;  // 005CAE73 lea ebp, [edi+eax*1]
        goto loc_005CAE8D;  // 005CAE76 jmp 0x005CAE8D
    }
    c.ecx = c.esi + 0x3u;  // 005CAE78 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 005CAE7B push ecx
    Push(c, c.esi);  // 005CAE7C push esi
    c.ecx = c.esp + 0x2Cu;  // 005CAE7D lea ecx, [esp+0x2C]
    CallAt(c, 0x0045D480, 0x005CAE86);  // 005CAE81 call 0x0045D480
    c.edx = R32(c.esp + 0x24u);  // 005CAE86 mov edx, [esp+0x24]
    c.ebp = c.edi + c.edx * 1;  // 005CAE8A lea ebp, [edi+edx*1]
loc_005CAE8D:
    c.ecx = R32(c.esp + 0x20u);  // 005CAE8D mov ecx, [esp+0x20]
    c.eax = c.esi - 0x1u;  // 005CAE91 lea eax, [esi-0x01]
    if (c.eax < c.ecx) {  // 005CAE96 jnb 0x005CAEA0
        c.eax = R32(c.esp + 0x18u);  // 005CAE98 mov eax, [esp+0x18]
        c.eax = c.eax + c.edi;  // 005CAE9C add eax, edi
        goto loc_005CAEB5;  // 005CAE9E jmp 0x005CAEB5
    }
    c.ecx = c.esi + 0x3u;  // 005CAEA0 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 005CAEA3 push ecx
    Push(c, c.esi);  // 005CAEA4 push esi
    c.ecx = c.esp + 0x20u;  // 005CAEA5 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x005CAEAE);  // 005CAEA9 call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 005CAEAE mov edx, [esp+0x18]
    c.eax = c.edi + c.edx * 1;  // 005CAEB2 lea eax, [edi+edx*1]
loc_005CAEB5:
    c.eax = R32(c.eax);  // 005CAEB5 mov eax, [eax]
    Push(c, c.ebp);  // 005CAEB7 push ebp
    Push(c, c.eax);  // 005CAEB8 push eax
    CallAt(c, R32(0x922688u), 0x005CAEBF);  // 005CAEB9 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 005CAEBF add esp, 0x08
    c.ebp = 0u;  // 005CAEC2 xor ebp, ebp
loc_005CAEC4:
    c.eax = R32(c.esp + 0x20u);  // 005CAEC4 mov eax, [esp+0x20]
    c.esi = c.esi + 1u;  // 005CAEC8 inc esi
    c.edx = 0u;  // 005CAEC9 xor edx, edx
    c.ecx = c.esi - 0x1u;  // 005CAECB lea ecx, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 005CAECE add edi, 0x04
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 005CAED3 setl dl
    c.ecx = c.edx;  // 005CAED6 mov ecx, edx
    if (c.ecx != c.ebp) goto loc_005CAE30;  // 005CAEDA jnz 0x005CAE30
loc_005CAEE0:
    Push(c, c.ecx);  // 005CAEE0 push ecx
    c.ecx = c.esp;  // 005CAEE1 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 005CAEE3 mov [esp+0x18], esp
    Push(c, 0x80A720u);  // 005CAEE7 push 0x80A720
    CallAt(c, 0x0011EB50, 0x005CAEF1);  // 005CAEEC call 0x0011EB50
    CallAt(c, 0x005C30F0, 0x005CAEF6);  // 005CAEF1 call 0x005C30F0
    c.esp = c.esp + 0x4u;  // 005CAEF6 add esp, 0x04
    Push(c, 0x83AE34u);  // 005CAEF9 push 0x83AE34
    c.ecx = c.esp + 0x18u;  // 005CAEFE lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005CAF07);  // 005CAF02 call 0x0011EB50
    c.eax = c.esp + 0x14u;  // 005CAF07 lea eax, [esp+0x14]
    Push(c, c.eax);  // 005CAF0B push eax
    Push(c, 0x4u);  // 005CAF0C push 0x04
    W8(c.esp + 0x40u, uint8_t(0x6u));  // 005CAF0E mov byte ptr [esp+0x40], 0x06
    CallAt(c, R32(0x9222BCu), 0x005CAF19);  // 005CAF13 call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 005CAF19 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 005CAF1C lea ecx, [esp+0x14]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 005CAF20 mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x005CAF29);  // 005CAF24 call 0x0011D640
    c.esi = R32(0x921EBCu);  // 005CAF29 mov esi, [0x00921EBC]
    if (c.esi != c.ebp) {  // 005CAF31 jz 0x005CAF38
        c.esi = c.esi + 0x4u;  // 005CAF33 add esi, 0x04
        goto loc_005CAF3A;  // 005CAF36 jmp 0x005CAF3A
    }
    c.esi = 0u;  // 005CAF38 xor esi, esi
loc_005CAF3A:
    c.ecx = c.esp + 0x14u;  // 005CAF3A lea ecx, [esp+0x14]
    Push(c, 0x808C88u);  // 005CAF3E push 0x808C88
    Push(c, c.ecx);  // 005CAF43 push ecx
    CallAt(c, 0x0011D890, 0x005CAF49);  // 005CAF44 call 0x0011D890
    c.eax = R32(c.eax);  // 005CAF49 mov eax, [eax]
    c.ecx = R32(c.esi);  // 005CAF4B mov ecx, [esi]
    Push(c, c.eax);  // 005CAF4D push eax
    Push(c, c.ecx);  // 005CAF4E push ecx
    CallAt(c, R32(0x9221A4u), 0x005CAF55);  // 005CAF4F call [0x009221A4]
    c.esp = c.esp + 0xCu;  // 005CAF55 add esp, 0x0C
    c.ecx = c.esp;  // 005CAF58 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 005CAF5A mov [esp+0x18], esp
    Push(c, 0x834B14u);  // 005CAF5E push 0x834B14
    CallAt(c, 0x0011EB50, 0x005CAF68);  // 005CAF63 call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005CAF6D);  // 005CAF68 call 0x005BD570
    c.esp = c.esp + 0x4u;  // 005CAF6D add esp, 0x04
    Push(c, 0x80A708u);  // 005CAF70 push 0x80A708
    c.ecx = c.esp + 0x18u;  // 005CAF75 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005CAF7E);  // 005CAF79 call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005CAF7E mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x864u);  // 005CAF84 mov eax, [edx+0x864]
    Push(c, c.ebp);  // 005CAF8A push ebp
    Push(c, 0x9BCFE79Fu);  // 005CAF8B push 0x9BCFE79F
    c.ecx = c.esp + 0x1Cu;  // 005CAF90 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005CAF94 push ecx
    Push(c, c.eax);  // 005CAF95 push eax
    W8(c.esp + 0x48u, uint8_t(0x7u));  // 005CAF96 mov byte ptr [esp+0x48], 0x07
    CallAt(c, R32(0x92220Cu), 0x005CAFA1);  // 005CAF9B call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005CAFA1 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 005CAFA4 lea ecx, [esp+0x14]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 005CAFA8 mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x005CAFB1);  // 005CAFAC call 0x0011D640
    c.edx = R32(0x921EBCu);  // 005CAFB1 mov edx, [0x00921EBC]
    c.eax = 0x9BCFE79Fu;  // 005CAFB7 mov eax, 0x9BCFE79F
    Push(c, c.eax);  // 005CAFBC push eax
    Push(c, c.ecx);  // 005CAFBD push ecx
    c.ecx = R32(c.edx + 0x864u);  // 005CAFBE mov ecx, [edx+0x864]
    c.eax = c.esp;  // 005CAFC4 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005CAFC6 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 005CAFCA mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005CAFD1);  // 005CAFCC call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005CAFD1 add esp, 0x08
    Push(c, 0x80A6F0u);  // 005CAFD4 push 0x80A6F0
    c.ecx = c.esp + 0x18u;  // 005CAFD9 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005CAFE2);  // 005CAFDD call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005CAFE2 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x848u);  // 005CAFE8 mov eax, [edx+0x848]
    Push(c, c.ebp);  // 005CAFEE push ebp
    Push(c, 0x9BCFE79Fu);  // 005CAFEF push 0x9BCFE79F
    c.ecx = c.esp + 0x1Cu;  // 005CAFF4 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005CAFF8 push ecx
    Push(c, c.eax);  // 005CAFF9 push eax
    W8(c.esp + 0x48u, uint8_t(0x8u));  // 005CAFFA mov byte ptr [esp+0x48], 0x08
    CallAt(c, R32(0x92220Cu), 0x005CB005);  // 005CAFFF call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005CB005 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 005CB008 lea ecx, [esp+0x14]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 005CB00C mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x005CB015);  // 005CB010 call 0x0011D640
    c.edx = R32(0x921EBCu);  // 005CB015 mov edx, [0x00921EBC]
    c.eax = 0x9BCFE79Fu;  // 005CB01B mov eax, 0x9BCFE79F
    Push(c, c.eax);  // 005CB020 push eax
    Push(c, c.ecx);  // 005CB021 push ecx
    c.ecx = R32(c.edx + 0x848u);  // 005CB022 mov ecx, [edx+0x848]
    c.eax = c.esp;  // 005CB028 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005CB02A mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 005CB02E mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005CB035);  // 005CB030 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005CB035 add esp, 0x08
    Push(c, 0x80A6D8u);  // 005CB038 push 0x80A6D8
    c.ecx = c.esp + 0x18u;  // 005CB03D lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005CB046);  // 005CB041 call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005CB046 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x8B8u);  // 005CB04C mov eax, [edx+0x8B8]
    Push(c, c.ebp);  // 005CB052 push ebp
    Push(c, 0x9BCFE79Fu);  // 005CB053 push 0x9BCFE79F
    c.ecx = c.esp + 0x1Cu;  // 005CB058 lea ecx, [esp+0x1C]
    W8(c.esp + 0x40u, uint8_t(0x9u));  // 005CB05C mov byte ptr [esp+0x40], 0x09
    Push(c, c.ecx);  // 005CB061 push ecx
    Push(c, c.eax);  // 005CB062 push eax
    CallAt(c, R32(0x92220Cu), 0x005CB069);  // 005CB063 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005CB069 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 005CB06C lea ecx, [esp+0x14]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 005CB070 mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x005CB079);  // 005CB074 call 0x0011D640
    c.eax = R32(c.esp + 0x24u);  // 005CB079 mov eax, [esp+0x24]
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 005CB07F mov byte ptr [esp+0x38], 0x01
    if (ua != ub) {  // 005CB084 jz 0x005CB08F
        Push(c, c.eax);  // 005CB086 push eax
        CallAt(c, 0x002F5E10, 0x005CB08C);  // 005CB087 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005CB08C add esp, 0x04
    }
    c.eax = R32(c.esp + 0x18u);  // 005CB08F mov eax, [esp+0x18]
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 005CB095 mov dword ptr [esp+0x38], 0xFFFFFFFF
    if (ua != ub) {  // 005CB09D jz 0x005CB0A8
        Push(c, c.eax);  // 005CB09F push eax
        CallAt(c, 0x002F5E10, 0x005CB0A5);  // 005CB0A0 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005CB0A5 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x30u);  // 005CB0A8 mov ecx, [esp+0x30]
    c.edi = Pop(c);  // 005CB0AC pop edi
    c.esi = Pop(c);  // 005CB0AD pop esi
    c.ebp = Pop(c);  // 005CB0AE pop ebp
    W32(c.fs_base, c.ecx);  // 005CB0AF mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005CB0B6 pop ebx
    c.esp = c.esp + 0x2Cu;  // 005CB0B7 add esp, 0x2C
    return Ret(c);  // 005CB0BA ret
}

// BroLvl_gela_Event4Smoke_WaitLoop_5CE690 (005CE690): the texts grenade_smk_white_lc, pos_event04_smoke, smoke_grenade, GEL_E04L07_HAW_AlrightGo, ent_event04_mg, 410, trig_evnt04_smoke_end, BAN_KEL_OhmanIcantdothi, BAN_HAW_KEL_Keepmoving, GEL_E05L01_HAW_IfYouGotGr; calls Scr_Wait, ScriptString_FromText, ScriptString_Release, Scr_WaitTill, Scr_GetArgStrings, DynArray_Resize, BroLvl_gela_SetFriendlyChain, BroLvl_gela_WaitTriggerOff, Scr_Free; the script interface's 0x9221C4, 0x9221DC, 0x92220C, 0x9225A4, 0x9221F4; a loop; an SEH frame
void BroLvl_gela_Event4Smoke_WaitLoop_5CE690(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005CE690 push 0xFFFFFFFF
    Push(c, 0x3500F7u);  // 005CE692 push 0x3500F7
    c.eax = R32(c.fs_base);  // 005CE697 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005CE69D push eax
    W32(c.fs_base, c.esp);  // 005CE69E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 005CE6A5 sub esp, 0x18
    Push(c, c.ebx);  // 005CE6A8 push ebx
    Push(c, c.ebp);  // 005CE6A9 push ebp
    Push(c, c.esi);  // 005CE6AA push esi
    Push(c, c.edi);  // 005CE6AB push edi
    Push(c, 0x40A00000u);  // 005CE6AC push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x005CE6B6);  // 005CE6B1 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005CE6B6 add esp, 0x04
    Push(c, 0x80AD9Cu);  // 005CE6B9 push 0x80AD9C
    c.ecx = c.esp + 0x18u;  // 005CE6BE lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005CE6C7);  // 005CE6C2 call 0x0011EB50
    c.ebx = 0u;  // 005CE6C7 xor ebx, ebx
    Push(c, 0x80AD88u);  // 005CE6C9 push 0x80AD88
    c.ecx = c.esp + 0x14u;  // 005CE6CE lea ecx, [esp+0x14]
    W32(c.esp + 0x34u, c.ebx);  // 005CE6D2 mov [esp+0x34], ebx
    CallAt(c, 0x0011EB50, 0x005CE6DB);  // 005CE6D6 call 0x0011EB50
    Push(c, c.ebx);  // 005CE6DB push ebx
    Push(c, c.ebx);  // 005CE6DC push ebx
    Push(c, c.ebx);  // 005CE6DD push ebx
    c.eax = c.esp + 0x1Cu;  // 005CE6DE lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005CE6E2 push 0xD786B4C
    Push(c, c.eax);  // 005CE6E7 push eax
    W8(c.esp + 0x44u, uint8_t(0x1u));  // 005CE6E8 mov byte ptr [esp+0x44], 0x01
    CallAt(c, R32(0x9221C4u), 0x005CE6F3);  // 005CE6ED call [0x009221C4]
    Push(c, c.ebx);  // 005CE6F3 push ebx
    Push(c, c.ebx);  // 005CE6F4 push ebx
    Push(c, c.ebx);  // 005CE6F5 push ebx
    c.ecx = c.esp + 0x34u;  // 005CE6F6 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 005CE6FA push ecx
    Push(c, c.eax);  // 005CE6FB push eax
    CallAt(c, R32(0x9221DCu), 0x005CE702);  // 005CE6FC call [0x009221DC]
    c.esp = c.esp + 0x28u;  // 005CE702 add esp, 0x28
    c.ecx = c.esp + 0x10u;  // 005CE705 lea ecx, [esp+0x10]
    c.ebp = c.eax;  // 005CE709 mov ebp, eax
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 005CE70B mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x005CE714);  // 005CE70F call 0x0011D640
    c.edi = c.edi | 0xFFFFFFFFu;  // 005CE714 or edi, 0xFFFFFFFF
    c.ecx = c.esp + 0x14u;  // 005CE717 lea ecx, [esp+0x14]
    W32(c.esp + 0x30u, c.edi);  // 005CE71B mov [esp+0x30], edi
    CallAt(c, 0x0011D640, 0x005CE724);  // 005CE71F call 0x0011D640
    Push(c, 0x80AD78u);  // 005CE724 push 0x80AD78
    c.ecx = c.esp + 0x14u;  // 005CE729 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005CE732);  // 005CE72D call 0x0011EB50
    Push(c, 0x80AD88u);  // 005CE732 push 0x80AD88
    c.ecx = c.esp + 0x18u;  // 005CE737 lea ecx, [esp+0x18]
    W32(c.esp + 0x34u, 0x2u);  // 005CE73B mov dword ptr [esp+0x34], 0x02
    CallAt(c, 0x0011EB50, 0x005CE748);  // 005CE743 call 0x0011EB50
    Push(c, c.ebx);  // 005CE748 push ebx
    Push(c, c.ebx);  // 005CE749 push ebx
    Push(c, c.ebx);  // 005CE74A push ebx
    c.edx = c.esp + 0x20u;  // 005CE74B lea edx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 005CE74F push 0xD786B4C
    Push(c, c.edx);  // 005CE754 push edx
    W8(c.esp + 0x44u, uint8_t(0x3u));  // 005CE755 mov byte ptr [esp+0x44], 0x03
    CallAt(c, R32(0x9221C4u), 0x005CE760);  // 005CE75A call [0x009221C4]
    Push(c, c.ebx);  // 005CE760 push ebx
    Push(c, c.ebx);  // 005CE761 push ebx
    Push(c, c.ebx);  // 005CE762 push ebx
    c.ecx = c.esp + 0x30u;  // 005CE763 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 005CE767 push ecx
    Push(c, c.eax);  // 005CE768 push eax
    CallAt(c, R32(0x9221DCu), 0x005CE76F);  // 005CE769 call [0x009221DC]
    c.esp = c.esp + 0x28u;  // 005CE76F add esp, 0x28
    c.ecx = c.esp + 0x14u;  // 005CE772 lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t(0x2u));  // 005CE776 mov byte ptr [esp+0x30], 0x02
    CallAt(c, 0x0011D640, 0x005CE780);  // 005CE77B call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 005CE780 lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, c.edi);  // 005CE784 mov [esp+0x30], edi
    CallAt(c, 0x0011D640, 0x005CE78D);  // 005CE788 call 0x0011D640
    Push(c, 0x40A00000u);  // 005CE78D push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x005CE797);  // 005CE792 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005CE797 add esp, 0x04
    Push(c, 0x80AD5Cu);  // 005CE79A push 0x80AD5C
    c.ecx = c.esp + 0x18u;  // 005CE79F lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005CE7A8);  // 005CE7A3 call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005CE7A8 mov edx, [0x00921EBC]
    W32(c.esp + 0x30u, 0x4u);  // 005CE7AE mov dword ptr [esp+0x30], 0x04
    c.eax = R32(c.edx + 0x864u);  // 005CE7B6 mov eax, [edx+0x864]
    Push(c, c.ebx);  // 005CE7BC push ebx
    Push(c, 0x9BCFE79Fu);  // 005CE7BD push 0x9BCFE79F
    c.ecx = c.esp + 0x1Cu;  // 005CE7C2 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005CE7C6 push ecx
    Push(c, c.eax);  // 005CE7C7 push eax
    CallAt(c, R32(0x92220Cu), 0x005CE7CE);  // 005CE7C8 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005CE7CE add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 005CE7D1 lea ecx, [esp+0x14]
    W32(c.esp + 0x30u, c.edi);  // 005CE7D5 mov [esp+0x30], edi
    CallAt(c, 0x0011D640, 0x005CE7DE);  // 005CE7D9 call 0x0011D640
    c.edx = R32(0x921EBCu);  // 005CE7DE mov edx, [0x00921EBC]
    c.eax = 0x9BCFE79Fu;  // 005CE7E4 mov eax, 0x9BCFE79F
    Push(c, c.eax);  // 005CE7E9 push eax
    Push(c, c.ecx);  // 005CE7EA push ecx
    c.ecx = R32(c.edx + 0x864u);  // 005CE7EB mov ecx, [edx+0x864]
    c.eax = c.esp;  // 005CE7F1 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005CE7F3 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 005CE7F7 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005CE7FE);  // 005CE7F9 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005CE7FE add esp, 0x08
    W32(c.esp + 0x1Cu, c.ebx);  // 005CE801 mov [esp+0x1C], ebx
    W32(c.esp + 0x20u, c.ebx);  // 005CE805 mov [esp+0x20], ebx
    W32(c.esp + 0x24u, c.ebx);  // 005CE809 mov [esp+0x24], ebx
    Push(c, 0x80AD4Cu);  // 005CE80D push 0x80AD4C
    c.ecx = c.esp + 0x18u;  // 005CE812 lea ecx, [esp+0x18]
    W32(c.esp + 0x34u, 0x5u);  // 005CE816 mov dword ptr [esp+0x34], 0x05
    CallAt(c, 0x0011EB50, 0x005CE823);  // 005CE81E call 0x0011EB50
    Push(c, c.ebx);  // 005CE823 push ebx
    c.edx = c.esp + 0x20u;  // 005CE824 lea edx, [esp+0x20]
    Push(c, c.edx);  // 005CE828 push edx
    c.eax = 0x2D36ED4Eu;  // 005CE829 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 005CE82E push eax
    c.eax = c.esp + 0x20u;  // 005CE82F lea eax, [esp+0x20]
    Push(c, c.eax);  // 005CE833 push eax
    W8(c.esp + 0x40u, uint8_t(0x6u));  // 005CE834 mov byte ptr [esp+0x40], 0x06
    CallAt(c, 0x0011F5D0, 0x005CE83E);  // 005CE839 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005CE83E add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 005CE841 lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t(0x5u));  // 005CE845 mov byte ptr [esp+0x30], 0x05
    CallAt(c, 0x0011D640, 0x005CE84F);  // 005CE84A call 0x0011D640
    c.ecx = R32(c.esp + 0x24u);  // 005CE84F mov ecx, [esp+0x24]
    c.eax = 0u;  // 005CE853 xor eax, eax
    c.esi = 0u;  // 005CE855 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 005CE859 setnle al
    if (c.eax == c.ebx) goto loc_005CE8A6;  // 005CE85E jz 0x005CE8A6
loc_005CE860:
    if (c.esi < c.ecx) {  // 005CE862 jnb 0x005CE86D
        c.ecx = R32(c.esp + 0x1Cu);  // 005CE864 mov ecx, [esp+0x1C]
        c.eax = c.ecx + c.esi * 4;  // 005CE868 lea eax, [ecx+esi*4]
        goto loc_005CE885;  // 005CE86B jmp 0x005CE885
    }
    c.eax = c.esi + 0x1u;  // 005CE86D lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 005CE870 lea edx, [eax+0x03]
    Push(c, c.edx);  // 005CE873 push edx
    Push(c, c.eax);  // 005CE874 push eax
    c.ecx = c.esp + 0x24u;  // 005CE875 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x005CE87E);  // 005CE879 call 0x00015A90
    c.eax = R32(c.esp + 0x1Cu);  // 005CE87E mov eax, [esp+0x1C]
    c.eax = c.eax + c.esi * 4;  // 005CE882 lea eax, [eax+esi*4]
loc_005CE885:
    c.eax = R32(c.eax);  // 005CE885 mov eax, [eax]
    Push(c, 0x3A83126Fu);  // 005CE887 push 0x3A83126F
    Push(c, c.eax);  // 005CE88C push eax
    CallAt(c, R32(0x9225A4u), 0x005CE893);  // 005CE88D call [0x009225A4]
    c.ecx = R32(c.esp + 0x2Cu);  // 005CE893 mov ecx, [esp+0x2C]
    c.esp = c.esp + 0x8u;  // 005CE897 add esp, 0x08
    c.esi = c.esi + 1u;  // 005CE89A inc esi
    c.eax = 0u;  // 005CE89B xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 005CE89F setl al
    if (c.eax != c.ebx) goto loc_005CE860;  // 005CE8A4 jnz 0x005CE860
loc_005CE8A6:
    Push(c, c.ecx);  // 005CE8A6 push ecx
    c.ecx = c.esp;  // 005CE8A7 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005CE8A9 mov [esp+0x1C], esp
    Push(c, 0x80938Cu);  // 005CE8AD push 0x80938C
    CallAt(c, 0x0011EB50, 0x005CE8B7);  // 005CE8B2 call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005CE8BC);  // 005CE8B7 call 0x005BD570
    c.ecx = c.esp;  // 005CE8BC mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005CE8BE mov [esp+0x1C], esp
    Push(c, 0x809034u);  // 005CE8C2 push 0x809034
    CallAt(c, 0x0011EB50, 0x005CE8CC);  // 005CE8C7 call 0x0011EB50
    CallAt(c, 0x005BD600, 0x005CE8D1);  // 005CE8CC call 0x005BD600
    Push(c, c.ebp);  // 005CE8D1 push ebp
    CallAt(c, R32(0x9221F4u), 0x005CE8D8);  // 005CE8D2 call [0x009221F4]
    Push(c, 0x3F800000u);  // 005CE8D8 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x005CE8E2);  // 005CE8DD call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 005CE8E2 add esp, 0x0C
    Push(c, 0x80AD34u);  // 005CE8E5 push 0x80AD34
    c.ecx = c.esp + 0x18u;  // 005CE8EA lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005CE8F3);  // 005CE8EE call 0x0011EB50
    c.ecx = R32(0x921EBCu);  // 005CE8F3 mov ecx, [0x00921EBC]
    c.eax = R32(c.ecx + 0x840u);  // 005CE8F9 mov eax, [ecx+0x840]
    Push(c, c.ebx);  // 005CE8FF push ebx
    Push(c, 0x9BCFE79Fu);  // 005CE900 push 0x9BCFE79F
    c.edx = c.esp + 0x1Cu;  // 005CE905 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005CE909 push edx
    Push(c, c.eax);  // 005CE90A push eax
    W8(c.esp + 0x40u, uint8_t(0x7u));  // 005CE90B mov byte ptr [esp+0x40], 0x07
    CallAt(c, R32(0x92220Cu), 0x005CE916);  // 005CE910 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005CE916 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 005CE919 lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t(0x5u));  // 005CE91D mov byte ptr [esp+0x30], 0x05
    CallAt(c, 0x0011D640, 0x005CE927);  // 005CE922 call 0x0011D640
    c.eax = 0x9BCFE79Fu;  // 005CE927 mov eax, 0x9BCFE79F
    Push(c, c.eax);  // 005CE92C push eax
    Push(c, c.ecx);  // 005CE92D push ecx
    c.ecx = R32(0x921EBCu);  // 005CE92E mov ecx, [0x00921EBC]
    c.edx = R32(c.ecx + 0x840u);  // 005CE934 mov edx, [ecx+0x840]
    c.eax = c.esp;  // 005CE93A mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 005CE93C mov [esp+0x20], esp
    W32(c.eax, c.edx);  // 005CE940 mov [eax], edx
    CallAt(c, 0x0011E570, 0x005CE947);  // 005CE942 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005CE947 add esp, 0x08
    Push(c, 0x809254u);  // 005CE94A push 0x809254
    c.ecx = c.esp + 0x18u;  // 005CE94F lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005CE958);  // 005CE953 call 0x0011EB50
    c.eax = R32(0x921EBCu);  // 005CE958 mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x864u);  // 005CE95D mov eax, [eax+0x864]
    Push(c, c.ebx);  // 005CE963 push ebx
    Push(c, 0x9BCFE79Fu);  // 005CE964 push 0x9BCFE79F
    c.ecx = c.esp + 0x1Cu;  // 005CE969 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005CE96D push ecx
    Push(c, c.eax);  // 005CE96E push eax
    W8(c.esp + 0x40u, uint8_t(0x8u));  // 005CE96F mov byte ptr [esp+0x40], 0x08
    CallAt(c, R32(0x92220Cu), 0x005CE97A);  // 005CE974 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005CE97A add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 005CE97D lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t(0x5u));  // 005CE981 mov byte ptr [esp+0x30], 0x05
    CallAt(c, 0x0011D640, 0x005CE98B);  // 005CE986 call 0x0011D640
    c.edx = R32(0x921EBCu);  // 005CE98B mov edx, [0x00921EBC]
    c.eax = 0x9BCFE79Fu;  // 005CE991 mov eax, 0x9BCFE79F
    Push(c, c.eax);  // 005CE996 push eax
    Push(c, c.ecx);  // 005CE997 push ecx
    c.ecx = R32(c.edx + 0x864u);  // 005CE998 mov ecx, [edx+0x864]
    c.eax = c.esp;  // 005CE99E mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 005CE9A0 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 005CE9A4 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005CE9AB);  // 005CE9A6 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005CE9AB add esp, 0x08
    Push(c, 0x80AD18u);  // 005CE9AE push 0x80AD18
    c.ecx = c.esp + 0x1Cu;  // 005CE9B3 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x005CE9BC);  // 005CE9B7 call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005CE9BC mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x864u);  // 005CE9C2 mov eax, [edx+0x864]
    Push(c, c.ebx);  // 005CE9C8 push ebx
    Push(c, 0x9BCFE79Fu);  // 005CE9C9 push 0x9BCFE79F
    c.ecx = c.esp + 0x20u;  // 005CE9CE lea ecx, [esp+0x20]
    W8(c.esp + 0x38u, uint8_t(0x9u));  // 005CE9D2 mov byte ptr [esp+0x38], 0x09
    Push(c, c.ecx);  // 005CE9D7 push ecx
    Push(c, c.eax);  // 005CE9D8 push eax
    CallAt(c, R32(0x92220Cu), 0x005CE9DF);  // 005CE9D9 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005CE9DF add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 005CE9E2 lea ecx, [esp+0x18]
    W8(c.esp + 0x30u, uint8_t(0x5u));  // 005CE9E6 mov byte ptr [esp+0x30], 0x05
    CallAt(c, 0x0011D640, 0x005CE9F0);  // 005CE9EB call 0x0011D640
    c.eax = R32(c.esp + 0x1Cu);  // 005CE9F0 mov eax, [esp+0x1C]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x30u, c.edi);  // 005CE9F6 mov [esp+0x30], edi
    if (ua != ub) {  // 005CE9FA jz 0x005CEA05
        Push(c, c.eax);  // 005CE9FC push eax
        CallAt(c, 0x002F5E10, 0x005CEA02);  // 005CE9FD call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005CEA02 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x28u);  // 005CEA05 mov ecx, [esp+0x28]
    c.edi = Pop(c);  // 005CEA09 pop edi
    c.esi = Pop(c);  // 005CEA0A pop esi
    c.ebp = Pop(c);  // 005CEA0B pop ebp
    W32(c.fs_base, c.ecx);  // 005CEA0C mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005CEA13 pop ebx
    c.esp = c.esp + 0x24u;  // 005CEA14 add esp, 0x24
    return Ret(c);  // 005CEA17 ret
}

// BroLvl_gela_TankMg34Turret_WaitTill_5D1BE0 (005D1BE0): the texts mg34_german_tank, misc_turret, gela_dyn_vehicles2, v_gunturret, tag_gunhull; calls ScriptString_FromText, ScrNative_GetField2F68C7A5, ScriptString_Release, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, ScrField_script_delay_min, ScrField_script_delay_max, ScrField_script_burst_min, ScrField_script_burst_max, ScrField_h629afc27_IsDefined, ScrField_h629afc27, Scr_WaitTill; the script interface's 0x922300, 0x9225A4, 0x922590, 0x9225A0, 0x922584, 0x922494, 0x922548, 0x9224F4, 0x922BA0, 0x922BA4, 0x922928, 0x92216C, 0x922540; an SEH frame
void BroLvl_gela_TankMg34Turret_WaitTill_5D1BE0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005D1BE0 push 0xFFFFFFFF
    Push(c, 0x3505B3u);  // 005D1BE2 push 0x3505B3
    c.eax = R32(c.fs_base);  // 005D1BE7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005D1BED push eax
    W32(c.fs_base, c.esp);  // 005D1BEE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 005D1BF5 sub esp, 0x24
    Push(c, c.ebx);  // 005D1BF8 push ebx
    Push(c, c.ebp);  // 005D1BF9 push ebp
    Push(c, c.esi);  // 005D1BFA push esi
    Push(c, c.edi);  // 005D1BFB push edi
    Push(c, 0x801670u);  // 005D1BFC push 0x801670
    c.ecx = c.esp + 0x18u;  // 005D1C01 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005D1C0A);  // 005D1C05 call 0x0011EB50
    Push(c, 0x839E8Cu);  // 005D1C0A push 0x839E8C
    c.ecx = c.esp + 0x14u;  // 005D1C0F lea ecx, [esp+0x14]
    W32(c.esp + 0x40u, 0x0u);  // 005D1C13 mov dword ptr [esp+0x40], 0x00
    CallAt(c, 0x0011EB50, 0x005D1C20);  // 005D1C1B call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 005D1C20 xorps xmm0, xmm0
    Push(c, 0x0u);  // 005D1C23 push 0x00
    c.eax = c.esp + 0x18u;  // 005D1C25 lea eax, [esp+0x18]
    Push(c, c.eax);  // 005D1C29 push eax
    c.ecx = c.esp + 0x24u;  // 005D1C2A lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 005D1C2E push ecx
    c.edx = c.esp + 0x1Cu;  // 005D1C2F lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005D1C33 push edx
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 005D1C34 mov byte ptr [esp+0x4C], 0x01
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 005D1C39 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005D1C3F movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 005D1C45 movss [esp+0x34], xmm0
    CallAt(c, R32(0x922300u), 0x005D1C51);  // 005D1C4B call [0x00922300]
    c.esi = R32(c.esp + 0x54u);  // 005D1C51 mov esi, [esp+0x54]
    c.esp = c.esp + 0xCu;  // 005D1C55 add esp, 0x0C
    c.edi = c.eax;  // 005D1C58 mov edi, eax
    c.eax = c.esp;  // 005D1C5A mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005D1C5C mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 005D1C60 mov [eax], esi
    CallAt(c, 0x0012D8B0, 0x005D1C67);  // 005D1C62 call 0x0012D8B0
    c.esp = c.esp + 0x4u;  // 005D1C67 add esp, 0x04
    c.ecx = c.esp + 0x10u;  // 005D1C6A lea ecx, [esp+0x10]
    W32(c.eax, c.edi);  // 005D1C6E mov [eax], edi
    W8(c.esp + 0x3Cu, uint8_t(0x0u));  // 005D1C70 mov byte ptr [esp+0x3C], 0x00
    CallAt(c, 0x0011D640, 0x005D1C7A);  // 005D1C75 call 0x0011D640
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 005D1C7A or ebx, 0xFFFFFFFF
    c.ecx = c.esp + 0x14u;  // 005D1C7D lea ecx, [esp+0x14]
    W32(c.esp + 0x3Cu, c.ebx);  // 005D1C81 mov [esp+0x3C], ebx
    CallAt(c, 0x0011D640, 0x005D1C8A);  // 005D1C85 call 0x0011D640
    Push(c, c.ecx);  // 005D1C8A push ecx
    c.eax = c.esp;  // 005D1C8B mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 005D1C8D mov [esp+0x48], esp
    W32(c.eax, c.esi);  // 005D1C91 mov [eax], esi
    CallAt(c, 0x0012D8B0, 0x005D1C98);  // 005D1C93 call 0x0012D8B0
    c.eax = R32(c.eax);  // 005D1C98 mov eax, [eax]
    Push(c, c.eax);  // 005D1C9A push eax
    CallAt(c, 0x0011DB20, 0x005D1CA0);  // 005D1C9B call 0x0011DB20
    c.edi = c.eax;  // 005D1CA0 mov edi, eax
    c.esp = c.esp + 0x8u;  // 005D1CA2 add esp, 0x08
    if (c.edi == 0) {  // 005D1CA7 jnz 0x005D1CAE
        c.edi = 0x922E94u;  // 005D1CA9 mov edi, 0x922E94
    }
    Push(c, 0x33227998u);  // 005D1CAE push 0x33227998
    c.ecx = c.edi;  // 005D1CB3 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x005D1CBA);  // 005D1CB5 call 0x0011DB70
    if (c.eax == 0) {  // 005D1CBC jnz 0x005D1CD8
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 005D1CBE mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x44u, uint8_t((c.eax & 0xFF)));  // 005D1CC3 mov byte ptr [esp+0x44], al
        c.ecx = R32(c.esp + 0x44u);  // 005D1CC7 mov ecx, [esp+0x44]
        Push(c, c.ecx);  // 005D1CCB push ecx
        Push(c, 0x33227998u);  // 005D1CCC push 0x33227998
        c.ecx = c.edi;  // 005D1CD1 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x005D1CD8);  // 005D1CD3 call 0x0011EA10
    }
    Push(c, c.ecx);  // 005D1CD8 push ecx
    W8(c.eax, uint8_t(0x0u));  // 005D1CD9 mov byte ptr [eax], 0x00
    c.eax = c.esp;  // 005D1CDC mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 005D1CDE mov [esp+0x48], esp
    W32(c.eax, c.esi);  // 005D1CE2 mov [eax], esi
    CallAt(c, 0x0012D8B0, 0x005D1CE9);  // 005D1CE4 call 0x0012D8B0
    c.edx = R32(c.eax);  // 005D1CE9 mov edx, [eax]
    c.ecx = c.esp;  // 005D1CEB mov ecx, esp
    W32(c.esp + 0x48u, c.esp);  // 005D1CED mov [esp+0x48], esp
    W32(c.ecx, c.edx);  // 005D1CF1 mov [ecx], edx
    CallAt(c, 0x001904F0, 0x005D1CF8);  // 005D1CF3 call 0x001904F0
    LoadSS(c, 0, R32(0x83EC9Cu));  // 005D1CF8 movss xmm0, dword ptr [0x0083EC9C]
    W32(c.eax, c.xmm[0].u[0]);  // 005D1D00 movss [eax], xmm0
    c.eax = c.esp;  // 005D1D04 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 005D1D06 mov [esp+0x48], esp
    W32(c.eax, c.esi);  // 005D1D0A mov [eax], esi
    CallAt(c, 0x0012D8B0, 0x005D1D11);  // 005D1D0C call 0x0012D8B0
    c.eax = R32(c.eax);  // 005D1D11 mov eax, [eax]
    c.ecx = c.esp;  // 005D1D13 mov ecx, esp
    W32(c.esp + 0x48u, c.esp);  // 005D1D15 mov [esp+0x48], esp
    W32(c.ecx, c.eax);  // 005D1D19 mov [ecx], eax
    CallAt(c, 0x0018FB10, 0x005D1D20);  // 005D1D1B call 0x0018FB10
    LoadSS(c, 0, R32(0x83ECD0u));  // 005D1D20 movss xmm0, dword ptr [0x0083ECD0]
    W32(c.eax, c.xmm[0].u[0]);  // 005D1D28 movss [eax], xmm0
    c.eax = c.esp;  // 005D1D2C mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 005D1D2E mov [esp+0x48], esp
    W32(c.eax, c.esi);  // 005D1D32 mov [eax], esi
    CallAt(c, 0x0012D8B0, 0x005D1D39);  // 005D1D34 call 0x0012D8B0
    c.edx = R32(c.eax);  // 005D1D39 mov edx, [eax]
    c.ecx = c.esp;  // 005D1D3B mov ecx, esp
    W32(c.esp + 0x48u, c.esp);  // 005D1D3D mov [esp+0x48], esp
    W32(c.ecx, c.edx);  // 005D1D41 mov [ecx], edx
    CallAt(c, 0x00194630, 0x005D1D48);  // 005D1D43 call 0x00194630
    LoadSS(c, 0, R32(0x83EB20u));  // 005D1D48 movss xmm0, dword ptr [0x0083EB20]
    W32(c.eax, c.xmm[0].u[0]);  // 005D1D50 movss [eax], xmm0
    c.eax = c.esp;  // 005D1D54 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 005D1D56 mov [esp+0x48], esp
    W32(c.eax, c.esi);  // 005D1D5A mov [eax], esi
    CallAt(c, 0x0012D8B0, 0x005D1D61);  // 005D1D5C call 0x0012D8B0
    c.eax = R32(c.eax);  // 005D1D61 mov eax, [eax]
    c.ecx = c.esp;  // 005D1D63 mov ecx, esp
    W32(c.esp + 0x48u, c.esp);  // 005D1D65 mov [esp+0x48], esp
    W32(c.ecx, c.eax);  // 005D1D69 mov [ecx], eax
    CallAt(c, 0x00193310, 0x005D1D70);  // 005D1D6B call 0x00193310
    LoadSS(c, 0, R32(0x83EC9Cu));  // 005D1D70 movss xmm0, dword ptr [0x0083EC9C]
    W32(c.eax, c.xmm[0].u[0]);  // 005D1D78 movss [eax], xmm0
    W32(c.esp + 0x48u, c.esp);  // 005D1D7C mov [esp+0x48], esp
    c.eax = c.esp;  // 005D1D80 mov eax, esp
    c.ecx = c.esp + 0x48u;  // 005D1D82 lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 005D1D86 push ecx
    W32(c.eax, c.esi);  // 005D1D87 mov [eax], esi
    CallAt(c, 0x00194530, 0x005D1D8E);  // 005D1D89 call 0x00194530
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 005D1D8E mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 005D1D90 add esp, 0x08
    if ((c.ecx & 0xFF) != 0) {  // 005D1D95 jz 0x005D1DC9
        Push(c, c.ecx);  // 005D1D97 push ecx
        c.eax = c.esp;  // 005D1D98 mov eax, esp
        W32(c.esp + 0x48u, c.esp);  // 005D1D9A mov [esp+0x48], esp
        W32(c.eax, c.esi);  // 005D1D9E mov [eax], esi
        CallAt(c, 0x001944F0, 0x005D1DA5);  // 005D1DA0 call 0x001944F0
        c.edi = R32(c.eax);  // 005D1DA5 mov edi, [eax]
        c.eax = c.esp;  // 005D1DA7 mov eax, esp
        W32(c.esp + 0x48u, c.esp);  // 005D1DA9 mov [esp+0x48], esp
        W32(c.eax, c.esi);  // 005D1DAD mov [eax], esi
        CallAt(c, 0x0012D8B0, 0x005D1DB4);  // 005D1DAF call 0x0012D8B0
        c.eax = R32(c.eax);  // 005D1DB4 mov eax, [eax]
        c.xmm[0].f[0] = float(int32_t(c.edi));  // 005D1DB6 cvtsi2ss xmm0, edi
        W32(c.esp, c.xmm[0].u[0]);  // 005D1DBA movss [esp], xmm0
        Push(c, c.eax);  // 005D1DBF push eax
        CallAt(c, R32(0x9225A4u), 0x005D1DC6);  // 005D1DC0 call [0x009225A4]
        c.esp = c.esp + 0x8u;  // 005D1DC6 add esp, 0x08
    }
    Push(c, c.ecx);  // 005D1DC9 push ecx
    c.eax = c.esp;  // 005D1DCA mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 005D1DCC mov [esp+0x48], esp
    W32(c.eax, c.esi);  // 005D1DD0 mov [eax], esi
    CallAt(c, 0x0012D8B0, 0x005D1DD7);  // 005D1DD2 call 0x0012D8B0
    c.edx = R32(c.esp + 0x4Cu);  // 005D1DD7 mov edx, [esp+0x4C]
    c.eax = R32(c.eax);  // 005D1DDB mov eax, [eax]
    Push(c, c.edx);  // 005D1DDD push edx
    Push(c, c.eax);  // 005D1DDE push eax
    CallAt(c, R32(0x922590u), 0x005D1DE5);  // 005D1DDF call [0x00922590]
    c.esp = c.esp + 0x8u;  // 005D1DE5 add esp, 0x08
    c.eax = c.esp;  // 005D1DE8 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 005D1DEA mov [esp+0x48], esp
    W32(c.eax, c.esi);  // 005D1DEE mov [eax], esi
    CallAt(c, 0x0012D8B0, 0x005D1DF5);  // 005D1DF0 call 0x0012D8B0
    c.eax = R32(c.eax);  // 005D1DF5 mov eax, [eax]
    Push(c, c.eax);  // 005D1DF7 push eax
    CallAt(c, R32(0x9225A0u), 0x005D1DFE);  // 005D1DF8 call [0x009225A0]
    c.esp = c.esp + 0x4u;  // 005D1DFE add esp, 0x04
    c.eax = c.esp;  // 005D1E01 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 005D1E03 mov [esp+0x48], esp
    W32(c.eax, c.esi);  // 005D1E07 mov [eax], esi
    CallAt(c, 0x0012D8B0, 0x005D1E0E);  // 005D1E09 call 0x0012D8B0
    c.eax = R32(c.eax);  // 005D1E0E mov eax, [eax]
    Push(c, 0x78DA62F2u);  // 005D1E10 push 0x78DA62F2
    Push(c, c.eax);  // 005D1E15 push eax
    CallAt(c, R32(0x922584u), 0x005D1E1C);  // 005D1E16 call [0x00922584]
    c.esp = c.esp + 0xCu;  // 005D1E1C add esp, 0x0C
    Push(c, 0x808F34u);  // 005D1E1F push 0x808F34
    c.ecx = c.esp + 0x48u;  // 005D1E24 lea ecx, [esp+0x48]
    CallAt(c, 0x0011EB50, 0x005D1E2D);  // 005D1E28 call 0x0011EB50
    c.eax = c.esp + 0x44u;  // 005D1E2D lea eax, [esp+0x44]
    Push(c, c.eax);  // 005D1E31 push eax
    W32(c.esp + 0x40u, 0x2u);  // 005D1E32 mov dword ptr [esp+0x40], 0x02
    CallAt(c, R32(0x922494u), 0x005D1E40);  // 005D1E3A call [0x00922494]
    c.esp = c.esp + 0x4u;  // 005D1E40 add esp, 0x04
    c.ecx = c.esp + 0x44u;  // 005D1E43 lea ecx, [esp+0x44]
    c.edi = c.eax;  // 005D1E47 mov edi, eax
    W32(c.esp + 0x3Cu, c.ebx);  // 005D1E49 mov [esp+0x3C], ebx
    CallAt(c, 0x0011D640, 0x005D1E52);  // 005D1E4D call 0x0011D640
    Push(c, 0x7F77E8u);  // 005D1E52 push 0x7F77E8
    c.ecx = c.esp + 0x48u;  // 005D1E57 lea ecx, [esp+0x48]
    CallAt(c, 0x0011EB50, 0x005D1E60);  // 005D1E5B call 0x0011EB50
    Push(c, c.ecx);  // 005D1E60 push ecx
    c.eax = c.esp;  // 005D1E61 mov eax, esp
    W32(c.esp + 0x40u, 0x3u);  // 005D1E63 mov dword ptr [esp+0x40], 0x03
    W32(c.esp + 0x4Cu, c.esp);  // 005D1E6B mov [esp+0x4C], esp
    W32(c.eax, c.esi);  // 005D1E6F mov [eax], esi
    CallAt(c, 0x0012D8B0, 0x005D1E76);  // 005D1E71 call 0x0012D8B0
    c.eax = R32(c.eax);  // 005D1E76 mov eax, [eax]
    Push(c, c.edi);  // 005D1E78 push edi
    c.ecx = c.esp + 0x4Cu;  // 005D1E79 lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 005D1E7D push ecx
    Push(c, c.eax);  // 005D1E7E push eax
    CallAt(c, R32(0x922548u), 0x005D1E85);  // 005D1E7F call [0x00922548]
    c.esp = c.esp + 0x10u;  // 005D1E85 add esp, 0x10
    c.ecx = c.esp + 0x44u;  // 005D1E88 lea ecx, [esp+0x44]
    W32(c.esp + 0x3Cu, c.ebx);  // 005D1E8C mov [esp+0x3C], ebx
    CallAt(c, 0x0011D640, 0x005D1E95);  // 005D1E90 call 0x0011D640
    Push(c, 0x7F77F4u);  // 005D1E95 push 0x7F77F4
    c.ecx = c.esp + 0x48u;  // 005D1E9A lea ecx, [esp+0x48]
    CallAt(c, 0x0011EB50, 0x005D1EA3);  // 005D1E9E call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 005D1EA3 xorps xmm0, xmm0
    Push(c, c.ecx);  // 005D1EA6 push ecx
    c.eax = c.esp;  // 005D1EA7 mov eax, esp
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 005D1EA9 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 005D1EAF movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 005D1EB5 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 005D1EBB movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005D1EC1 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 005D1EC7 movss [esp+0x34], xmm0
    W32(c.esp + 0x40u, 0x4u);  // 005D1ECD mov dword ptr [esp+0x40], 0x04
    W32(c.esp + 0x4Cu, c.esp);  // 005D1ED5 mov [esp+0x4C], esp
    W32(c.eax, c.esi);  // 005D1ED9 mov [eax], esi
    CallAt(c, 0x0012D8B0, 0x005D1EE0);  // 005D1EDB call 0x0012D8B0
    c.eax = R32(c.eax);  // 005D1EE0 mov eax, [eax]
    Push(c, 0x0u);  // 005D1EE2 push 0x00
    c.edx = c.esp + 0x24u;  // 005D1EE4 lea edx, [esp+0x24]
    Push(c, c.edx);  // 005D1EE8 push edx
    c.ecx = c.esp + 0x34u;  // 005D1EE9 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 005D1EED push ecx
    c.edx = c.esp + 0x54u;  // 005D1EEE lea edx, [esp+0x54]
    Push(c, c.edx);  // 005D1EF2 push edx
    Push(c, c.esi);  // 005D1EF3 push esi
    Push(c, c.eax);  // 005D1EF4 push eax
    CallAt(c, R32(0x9224F4u), 0x005D1EFB);  // 005D1EF5 call [0x009224F4]
    c.esp = c.esp + 0x1Cu;  // 005D1EFB add esp, 0x1C
    c.ecx = c.esp + 0x44u;  // 005D1EFE lea ecx, [esp+0x44]
    W32(c.esp + 0x3Cu, c.ebx);  // 005D1F02 mov [esp+0x3C], ebx
    CallAt(c, 0x0011D640, 0x005D1F0B);  // 005D1F06 call 0x0011D640
    c.eax = c.esp + 0x28u;  // 005D1F0B lea eax, [esp+0x28]
    Push(c, c.esi);  // 005D1F0F push esi
    Push(c, c.eax);  // 005D1F10 push eax
    CallAt(c, R32(0x922BA0u), 0x005D1F17);  // 005D1F11 call [0x00922BA0]
    c.edi = R32(c.eax);  // 005D1F17 mov edi, [eax]
    c.ebp = R32(c.eax + 0x4u);  // 005D1F19 mov ebp, [eax+0x04]
    c.ebx = R32(c.eax + 0x8u);  // 005D1F1C mov ebx, [eax+0x08]
    c.esp = c.esp + 0x4u;  // 005D1F1F add esp, 0x04
    c.eax = c.esp;  // 005D1F22 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 005D1F24 mov [esp+0x48], esp
    W32(c.eax, c.esi);  // 005D1F28 mov [eax], esi
    CallAt(c, 0x0012D8B0, 0x005D1F2F);  // 005D1F2A call 0x0012D8B0
    c.edx = R32(c.eax);  // 005D1F2F mov edx, [eax]
    c.esp = c.esp - 0x8u;  // 005D1F31 sub esp, 0x08
    c.ecx = c.esp;  // 005D1F34 mov ecx, esp
    W32(c.ecx, c.edi);  // 005D1F36 mov [ecx], edi
    W32(c.ecx + 0x4u, c.ebp);  // 005D1F38 mov [ecx+0x04], ebp
    Push(c, c.edx);  // 005D1F3B push edx
    W32(c.ecx + 0x8u, c.ebx);  // 005D1F3C mov [ecx+0x08], ebx
    CallAt(c, R32(0x922BA4u), 0x005D1F45);  // 005D1F3F call [0x00922BA4]
    c.esp = c.esp + 0xCu;  // 005D1F45 add esp, 0x0C
    c.eax = c.esp;  // 005D1F48 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 005D1F4A mov [esp+0x48], esp
    W32(c.eax, c.esi);  // 005D1F4E mov [eax], esi
    CallAt(c, 0x0012D8B0, 0x005D1F55);  // 005D1F50 call 0x0012D8B0
    c.edi = R32(c.eax);  // 005D1F55 mov edi, [eax]
    Push(c, 0x10u);  // 005D1F57 push 0x10
    CallAt(c, R32(0x922928u), 0x005D1F5F);  // 005D1F59 call [0x00922928]
    c.esp = c.esp + 0x8u;  // 005D1F5F add esp, 0x08
    if (c.eax != 0) {  // 005D1F64 jz 0x005D1F7B
        W32(c.eax, 0x7F4A28u);  // 005D1F66 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x5C4300u);  // 005D1F6C mov dword ptr [eax+0x04], 0x5C4300
        W32(c.eax + 0x8u, c.edi);  // 005D1F73 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 005D1F76 mov [eax+0x0C], esi
        goto loc_005D1F7D;  // 005D1F79 jmp 0x005D1F7D
    }
    c.eax = 0u;  // 005D1F7B xor eax, eax
loc_005D1F7D:
    Push(c, 0x0u);  // 005D1F7D push 0x00
    Push(c, c.eax);  // 005D1F7F push eax
    Push(c, c.edi);  // 005D1F80 push edi
    Push(c, 0x0u);  // 005D1F81 push 0x00
    Push(c, 0x0u);  // 005D1F83 push 0x00
    Push(c, 0x0u);  // 005D1F85 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005D1F8D);  // 005D1F87 call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 005D1F8D add esp, 0x14
    c.eax = c.esp;  // 005D1F90 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 005D1F92 mov [esp+0x48], esp
    W32(c.eax, c.esi);  // 005D1F96 mov [eax], esi
    CallAt(c, 0x0012D8B0, 0x005D1F9D);  // 005D1F98 call 0x0012D8B0
    c.edi = R32(c.eax);  // 005D1F9D mov edi, [eax]
    Push(c, 0xCu);  // 005D1F9F push 0x0C
    CallAt(c, R32(0x922928u), 0x005D1FA7);  // 005D1FA1 call [0x00922928]
    c.esp = c.esp + 0x8u;  // 005D1FA7 add esp, 0x08
    if (c.eax != 0) {  // 005D1FAC jz 0x005D1FC0
        W32(c.eax, 0x7F5BA0u);  // 005D1FAE mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5B8070u);  // 005D1FB4 mov dword ptr [eax+0x04], 0x5B8070
        W32(c.eax + 0x8u, c.edi);  // 005D1FBB mov [eax+0x08], edi
        goto loc_005D1FC2;  // 005D1FBE jmp 0x005D1FC2
    }
    c.eax = 0u;  // 005D1FC0 xor eax, eax
loc_005D1FC2:
    Push(c, 0x0u);  // 005D1FC2 push 0x00
    Push(c, c.eax);  // 005D1FC4 push eax
    Push(c, c.edi);  // 005D1FC5 push edi
    Push(c, 0x0u);  // 005D1FC6 push 0x00
    Push(c, 0x0u);  // 005D1FC8 push 0x00
    Push(c, 0x0u);  // 005D1FCA push 0x00
    CallAt(c, R32(0x92216Cu), 0x005D1FD2);  // 005D1FCC call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005D1FD2 add esp, 0x18
    c.eax = 0x6730AE8u;  // 005D1FD5 mov eax, 0x6730AE8
    Push(c, c.eax);  // 005D1FDA push eax
    Push(c, c.ecx);  // 005D1FDB push ecx
    c.eax = c.esp;  // 005D1FDC mov eax, esp
    W32(c.esp + 0x4Cu, c.esp);  // 005D1FDE mov [esp+0x4C], esp
    W32(c.eax, c.esi);  // 005D1FE2 mov [eax], esi
    CallAt(c, 0x0011E570, 0x005D1FE9);  // 005D1FE4 call 0x0011E570
    c.esp = c.esp + 0x4u;  // 005D1FE9 add esp, 0x04
    c.eax = c.esp;  // 005D1FEC mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 005D1FEE mov [esp+0x48], esp
    W32(c.eax, c.esi);  // 005D1FF2 mov [eax], esi
    CallAt(c, 0x0012D8B0, 0x005D1FF9);  // 005D1FF4 call 0x0012D8B0
    c.eax = R32(c.eax);  // 005D1FF9 mov eax, [eax]
    Push(c, c.eax);  // 005D1FFB push eax
    CallAt(c, R32(0x922540u), 0x005D2002);  // 005D1FFC call [0x00922540]
    c.ecx = R32(c.esp + 0x3Cu);  // 005D2002 mov ecx, [esp+0x3C]
    c.esp = c.esp + 0x8u;  // 005D2006 add esp, 0x08
    c.edi = Pop(c);  // 005D2009 pop edi
    c.esi = Pop(c);  // 005D200A pop esi
    c.ebp = Pop(c);  // 005D200B pop ebp
    W32(c.fs_base, c.ecx);  // 005D200C mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005D2013 pop ebx
    c.esp = c.esp + 0x30u;  // 005D2014 add esp, 0x30
    return Ret(c);  // 005D2017 ret
}

// BroLvl_gela_Event9FriendliesDoor2_WaitTillLoop_5D2340 (005D2340): the texts event9_second_friendlies_start, event9_friendly_door2, event9_friendlies_door2, targetname, event9_friendlies_door2_spot1; calls ScriptString_FromText, BroLvl_gela_WaitTriggerOff, ScriptString_Release, Scr_GetArgStrings, DynArray_Resize, Scr_WaitTill, Scr_Free; the script interface's 0x9221C4, 0x9227A8, 0x922520, 0x922DF4, 0x92221C, 0x9221CC, 0x922688, 0x922220, 0x922540; a loop; an SEH frame
void BroLvl_gela_Event9FriendliesDoor2_WaitTillLoop_5D2340(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005D2340 push 0xFFFFFFFF
    Push(c, 0x3505FFu);  // 005D2342 push 0x3505FF
    c.eax = R32(c.fs_base);  // 005D2347 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005D234D push eax
    W32(c.fs_base, c.esp);  // 005D234E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 005D2355 sub esp, 0x28
    Push(c, c.ebx);  // 005D2358 push ebx
    Push(c, c.ebp);  // 005D2359 push ebp
    Push(c, c.esi);  // 005D235A push esi
    Push(c, c.edi);  // 005D235B push edi
    Push(c, c.ecx);  // 005D235C push ecx
    c.ecx = c.esp;  // 005D235D mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005D235F mov [esp+0x14], esp
    Push(c, 0x80B38Cu);  // 005D2363 push 0x80B38C
    CallAt(c, 0x0011EB50, 0x005D236D);  // 005D2368 call 0x0011EB50
    CallAt(c, 0x005BD600, 0x005D2372);  // 005D236D call 0x005BD600
    c.esp = c.esp + 0x4u;  // 005D2372 add esp, 0x04
    Push(c, 0x80B374u);  // 005D2375 push 0x80B374
    c.ecx = c.esp + 0x14u;  // 005D237A lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005D2383);  // 005D237E call 0x0011EB50
    c.ebp = 0u;  // 005D2383 xor ebp, ebp
    Push(c, c.ebp);  // 005D2385 push ebp
    Push(c, c.ebp);  // 005D2386 push ebp
    Push(c, c.ebp);  // 005D2387 push ebp
    c.eax = c.esp + 0x1Cu;  // 005D2388 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005D238C push 0xD786B4C
    Push(c, c.eax);  // 005D2391 push eax
    W32(c.esp + 0x54u, c.ebp);  // 005D2392 mov [esp+0x54], ebp
    CallAt(c, R32(0x9221C4u), 0x005D239C);  // 005D2396 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005D239C add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005D239F lea ecx, [esp+0x10]
    c.esi = c.eax;  // 005D23A3 mov esi, eax
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 005D23A5 mov dword ptr [esp+0x40], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005D23B2);  // 005D23AD call 0x0011D640
    c.xmm[0] = X86Xmm{};  // 005D23B2 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EFC8u));  // 005D23B5 movss xmm1, dword ptr [0x0083EFC8]
    Push(c, 0x3F000000u);  // 005D23BD push 0x3F000000
    Push(c, 0x3E4CCCCDu);  // 005D23C2 push 0x3E4CCCCD
    Push(c, 0x40000000u);  // 005D23C7 push 0x40000000
    c.ecx = c.esp + 0x2Cu;  // 005D23CC lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 005D23D0 push ecx
    Push(c, c.esi);  // 005D23D1 push esi
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 005D23D2 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[1].u[0]);  // 005D23D8 movss [esp+0x38], xmm1
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 005D23DE movss [esp+0x3C], xmm0
    CallAt(c, R32(0x9227A8u), 0x005D23EA);  // 005D23E4 call [0x009227A8]
    c.esp = c.esp + 0x14u;  // 005D23EA add esp, 0x14
    W32(c.esp + 0x2Cu, c.ebp);  // 005D23ED mov [esp+0x2C], ebp
    W32(c.esp + 0x30u, c.ebp);  // 005D23F1 mov [esp+0x30], ebp
    W32(c.esp + 0x34u, c.ebp);  // 005D23F5 mov [esp+0x34], ebp
    c.esi = 0x1u;  // 005D23F9 mov esi, 0x01
    Push(c, 0x80B35Cu);  // 005D23FE push 0x80B35C
    c.ecx = c.esp + 0x14u;  // 005D2403 lea ecx, [esp+0x14]
    W32(c.esp + 0x44u, c.esi);  // 005D2407 mov [esp+0x44], esi
    CallAt(c, 0x0011EB50, 0x005D2410);  // 005D240B call 0x0011EB50
    Push(c, c.ebp);  // 005D2410 push ebp
    c.edx = c.esp + 0x30u;  // 005D2411 lea edx, [esp+0x30]
    Push(c, c.edx);  // 005D2415 push edx
    c.eax = 0x2D36ED4Eu;  // 005D2416 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 005D241B push eax
    c.eax = c.esp + 0x1Cu;  // 005D241C lea eax, [esp+0x1C]
    Push(c, c.eax);  // 005D2420 push eax
    W8(c.esp + 0x50u, uint8_t(0x2u));  // 005D2421 mov byte ptr [esp+0x50], 0x02
    CallAt(c, 0x0011F5D0, 0x005D242B);  // 005D2426 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005D242B add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005D242E lea ecx, [esp+0x10]
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 005D2432 mov byte ptr [esp+0x40], 0x01
    CallAt(c, 0x0011D640, 0x005D243C);  // 005D2437 call 0x0011D640
    c.ebx = 0u;  // 005D243C xor ebx, ebx
    W32(c.esp + 0x20u, c.ebx);  // 005D243E mov [esp+0x20], ebx
    W32(c.esp + 0x24u, c.ebp);  // 005D2442 mov [esp+0x24], ebp
    W32(c.esp + 0x28u, c.ebp);  // 005D2446 mov [esp+0x28], ebp
    c.eax = R32(c.esp + 0x34u);  // 005D244A mov eax, [esp+0x34]
    c.ecx = 0u;  // 005D244E xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebp)) ? 1u : 0u);  // 005D2452 setnle cl
    W8(c.esp + 0x40u, uint8_t(0x3u));  // 005D2455 mov byte ptr [esp+0x40], 0x03
    if (c.ecx == c.ebp) goto loc_005D25DF;  // 005D245C jz 0x005D25DF
loc_005D2462:
    c.edi = c.esi - 0x1u;  // 005D2462 lea edi, [esi-0x01]
    if (c.edi < c.eax) {  // 005D2467 jnb 0x005D2472
        c.ecx = R32(c.esp + 0x2Cu);  // 005D2469 mov ecx, [esp+0x2C]
        c.eax = c.ecx + c.ebp * 1;  // 005D246D lea eax, [ecx+ebp*1]
        goto loc_005D2486;  // 005D2470 jmp 0x005D2486
    }
    c.edx = c.esi + 0x3u;  // 005D2472 lea edx, [esi+0x03]
    Push(c, c.edx);  // 005D2475 push edx
    Push(c, c.esi);  // 005D2476 push esi
    c.ecx = c.esp + 0x34u;  // 005D2477 lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x005D2480);  // 005D247B call 0x00015A90
    c.eax = R32(c.esp + 0x2Cu);  // 005D2480 mov eax, [esp+0x2C]
    c.eax = c.eax + c.ebp;  // 005D2484 add eax, ebp
loc_005D2486:
    c.eax = R32(c.eax);  // 005D2486 mov eax, [eax]
    Push(c, 0x0u);  // 005D2488 push 0x00
    Push(c, c.eax);  // 005D248A push eax
    CallAt(c, R32(0x922520u), 0x005D2491);  // 005D248B call [0x00922520]
    W32(c.esp + 0x18u, c.eax);  // 005D2491 mov [esp+0x18], eax
    c.eax = R32(c.esp + 0x30u);  // 005D2495 mov eax, [esp+0x30]
    c.esp = c.esp + 0x8u;  // 005D2499 add esp, 0x08
    if (c.edi >= c.eax) {  // 005D249E jb 0x005D24B2
        c.ecx = c.esi + 0x3u;  // 005D24A0 lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 005D24A3 push ecx
        Push(c, c.esi);  // 005D24A4 push esi
        c.ecx = c.esp + 0x28u;  // 005D24A5 lea ecx, [esp+0x28]
        CallAt(c, 0x00015A90, 0x005D24AE);  // 005D24A9 call 0x00015A90
        c.ebx = R32(c.esp + 0x20u);  // 005D24AE mov ebx, [esp+0x20]
    }
    c.edx = R32(c.esp + 0x10u);  // 005D24B2 mov edx, [esp+0x10]
    c.ecx = R32(c.esp + 0x28u);  // 005D24B6 mov ecx, [esp+0x28]
    c.edi = c.ebx + c.ebp * 1;  // 005D24BA lea edi, [ebx+ebp*1]
    c.eax = c.edi;  // 005D24BD mov eax, edi
    W32(c.eax, c.edx);  // 005D24BF mov [eax], edx
    c.eax = c.esi - 0x1u;  // 005D24C1 lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 005D24C6 jb 0x005D24DD
        c.eax = c.esi + 0x3u;  // 005D24C8 lea eax, [esi+0x03]
        Push(c, c.eax);  // 005D24CB push eax
        Push(c, c.esi);  // 005D24CC push esi
        c.ecx = c.esp + 0x28u;  // 005D24CD lea ecx, [esp+0x28]
        CallAt(c, 0x00015A90, 0x005D24D6);  // 005D24D1 call 0x00015A90
        c.ebx = R32(c.esp + 0x20u);  // 005D24D6 mov ebx, [esp+0x20]
        c.edi = c.ebx + c.ebp * 1;  // 005D24DA lea edi, [ebx+ebp*1]
    }
    c.eax = c.edi;  // 005D24DD mov eax, edi
    c.ecx = R32(c.eax);  // 005D24DF mov ecx, [eax]
    Push(c, 0x40A00000u);  // 005D24E1 push 0x40A00000
    Push(c, c.ecx);  // 005D24E6 push ecx
    CallAt(c, R32(0x922DF4u), 0x005D24ED);  // 005D24E7 call [0x00922DF4]
    c.ecx = R32(c.esp + 0x30u);  // 005D24ED mov ecx, [esp+0x30]
    c.eax = c.esi - 0x1u;  // 005D24F1 lea eax, [esi-0x01]
    c.esp = c.esp + 0x8u;  // 005D24F4 add esp, 0x08
    if (c.eax >= c.ecx) {  // 005D24F9 jb 0x005D2510
        c.edx = c.esi + 0x3u;  // 005D24FB lea edx, [esi+0x03]
        Push(c, c.edx);  // 005D24FE push edx
        Push(c, c.esi);  // 005D24FF push esi
        c.ecx = c.esp + 0x28u;  // 005D2500 lea ecx, [esp+0x28]
        CallAt(c, 0x00015A90, 0x005D2509);  // 005D2504 call 0x00015A90
        c.ebx = R32(c.esp + 0x20u);  // 005D2509 mov ebx, [esp+0x20]
        c.edi = c.ebx + c.ebp * 1;  // 005D250D lea edi, [ebx+ebp*1]
    }
    c.eax = c.edi;  // 005D2510 mov eax, edi
    c.eax = R32(c.eax);  // 005D2512 mov eax, [eax]
    Push(c, c.eax);  // 005D2514 push eax
    CallAt(c, R32(0x92221Cu), 0x005D251B);  // 005D2515 call [0x0092221C]
    c.esp = c.esp + 0x4u;  // 005D251B add esp, 0x04
    if (c.eax != 0) {  // 005D2520 jz 0x005D25C1
        Push(c, 0x82DDA8u);  // 005D2526 push 0x82DDA8
        c.ecx = c.esp + 0x1Cu;  // 005D252B lea ecx, [esp+0x1C]
        CallAt(c, 0x0011EB50, 0x005D2534);  // 005D252F call 0x0011EB50
        Push(c, 0x80B33Cu);  // 005D2534 push 0x80B33C
        c.ecx = c.esp + 0x18u;  // 005D2539 lea ecx, [esp+0x18]
        W8(c.esp + 0x44u, uint8_t(0x4u));  // 005D253D mov byte ptr [esp+0x44], 0x04
        CallAt(c, 0x0011EB50, 0x005D2547);  // 005D2542 call 0x0011EB50
        Push(c, 0x0u);  // 005D2547 push 0x00
        Push(c, 0x0u);  // 005D2549 push 0x00
        c.eax = c.esp + 0x20u;  // 005D254B lea eax, [esp+0x20]
        Push(c, c.eax);  // 005D254F push eax
        c.ecx = c.esp + 0x20u;  // 005D2550 lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 005D2554 push ecx
        W8(c.esp + 0x50u, uint8_t(0x5u));  // 005D2555 mov byte ptr [esp+0x50], 0x05
        CallAt(c, R32(0x9221CCu), 0x005D2560);  // 005D255A call [0x009221CC]
        c.esp = c.esp + 0x10u;  // 005D2560 add esp, 0x10
        ua = c.eax; ub = 0xFFFFFFFFu;
        W32(c.esp + 0x1Cu, c.eax);  // 005D2566 mov [esp+0x1C], eax
        if (ua == ub) {  // 005D256A jnz 0x005D2574
            W32(c.esp + 0x1Cu, 0x0u);  // 005D256C mov dword ptr [esp+0x1C], 0x00
        }
        c.ecx = c.esp + 0x14u;  // 005D2574 lea ecx, [esp+0x14]
        W8(c.esp + 0x40u, uint8_t(0x4u));  // 005D2578 mov byte ptr [esp+0x40], 0x04
        CallAt(c, 0x0011D640, 0x005D2582);  // 005D257D call 0x0011D640
        c.ecx = c.esp + 0x18u;  // 005D2582 lea ecx, [esp+0x18]
        W8(c.esp + 0x40u, uint8_t(0x3u));  // 005D2586 mov byte ptr [esp+0x40], 0x03
        CallAt(c, 0x0011D640, 0x005D2590);  // 005D258B call 0x0011D640
        c.ecx = R32(c.esp + 0x28u);  // 005D2590 mov ecx, [esp+0x28]
        c.eax = c.esi - 0x1u;  // 005D2594 lea eax, [esi-0x01]
        if (c.eax >= c.ecx) {  // 005D2599 jb 0x005D25B0
            c.edx = c.esi + 0x3u;  // 005D259B lea edx, [esi+0x03]
            Push(c, c.edx);  // 005D259E push edx
            Push(c, c.esi);  // 005D259F push esi
            c.ecx = c.esp + 0x28u;  // 005D25A0 lea ecx, [esp+0x28]
            CallAt(c, 0x00015A90, 0x005D25A9);  // 005D25A4 call 0x00015A90
            c.ebx = R32(c.esp + 0x20u);  // 005D25A9 mov ebx, [esp+0x20]
            c.edi = c.ebx + c.ebp * 1;  // 005D25AD lea edi, [ebx+ebp*1]
        }
        c.edi = R32(c.edi);  // 005D25B0 mov edi, [edi]
        c.eax = c.esp + 0x1Cu;  // 005D25B2 lea eax, [esp+0x1C]
        Push(c, c.eax);  // 005D25B6 push eax
        Push(c, c.edi);  // 005D25B7 push edi
        CallAt(c, R32(0x922688u), 0x005D25BE);  // 005D25B8 call [0x00922688]
        c.esp = c.esp + 0x8u;  // 005D25BE add esp, 0x08
    }
    c.eax = R32(c.esp + 0x34u);  // 005D25C1 mov eax, [esp+0x34]
    c.esi = c.esi + 1u;  // 005D25C5 inc esi
    c.edx = 0u;  // 005D25C6 xor edx, edx
    c.ecx = c.esi - 0x1u;  // 005D25C8 lea ecx, [esi-0x01]
    c.ebp = c.ebp + 0x4u;  // 005D25CB add ebp, 0x04
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 005D25D0 setl dl
    c.ecx = c.edx;  // 005D25D3 mov ecx, edx
    if (c.ecx != 0) goto loc_005D2462;  // 005D25D7 jnz 0x005D2462
    c.ebp = 0u;  // 005D25DD xor ebp, ebp
loc_005D25DF:
    c.eax = R32(0x921EBCu);  // 005D25DF mov eax, [0x00921EBC]
    if (c.eax != c.ebp) {  // 005D25E6 jz 0x005D25ED
        c.ecx = c.eax + 0x4u;  // 005D25E8 lea ecx, [eax+0x04]
        goto loc_005D25EF;  // 005D25EB jmp 0x005D25EF
    }
    c.ecx = 0u;  // 005D25ED xor ecx, ecx
loc_005D25EF:
    c.eax = 0xDF841F99u;  // 005D25EF mov eax, 0xDF841F99
    Push(c, c.eax);  // 005D25F4 push eax
    Push(c, c.ecx);  // 005D25F5 push ecx
    c.ecx = R32(c.ecx);  // 005D25F6 mov ecx, [ecx]
    c.eax = c.esp;  // 005D25F8 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005D25FA mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 005D25FE mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005D2605);  // 005D2600 call 0x0011E570
    c.edx = R32(c.esp + 0x30u);  // 005D2605 mov edx, [esp+0x30]
    c.eax = 0u;  // 005D2609 xor eax, eax
    c.esp = c.esp + 0x8u;  // 005D260B add esp, 0x08
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.ebp)) ? 1u : 0u);  // 005D2610 setnle al
    if (c.eax == c.ebp) goto loc_005D2696;  // 005D2615 jz 0x005D2696
    c.esi = 0x1u;  // 005D2617 mov esi, 0x01
    c.esp = c.esp;  // 005D261C lea esp, [esp]
loc_005D2620:
    c.ecx = R32(c.esp + 0x28u);  // 005D2620 mov ecx, [esp+0x28]
    c.eax = c.esi - 0x1u;  // 005D2624 lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 005D2629 jb 0x005D263D
        c.edx = c.esi + 0x3u;  // 005D262B lea edx, [esi+0x03]
        Push(c, c.edx);  // 005D262E push edx
        Push(c, c.esi);  // 005D262F push esi
        c.ecx = c.esp + 0x28u;  // 005D2630 lea ecx, [esp+0x28]
        CallAt(c, 0x00015A90, 0x005D2639);  // 005D2634 call 0x00015A90
        c.ebx = R32(c.esp + 0x20u);  // 005D2639 mov ebx, [esp+0x20]
    }
    c.edi = c.ebx + c.ebp * 1;  // 005D263D lea edi, [ebx+ebp*1]
    c.eax = c.edi;  // 005D2640 mov eax, edi
    c.eax = R32(c.eax);  // 005D2642 mov eax, [eax]
    Push(c, c.eax);  // 005D2644 push eax
    CallAt(c, R32(0x922220u), 0x005D264B);  // 005D2645 call [0x00922220]
    c.esp = c.esp + 0x4u;  // 005D264B add esp, 0x04
    if (c.eax != 0) {  // 005D2650 jz 0x005D267E
        c.ecx = R32(c.esp + 0x28u);  // 005D2652 mov ecx, [esp+0x28]
        c.eax = c.esi - 0x1u;  // 005D2656 lea eax, [esi-0x01]
        if (c.eax >= c.ecx) {  // 005D265B jb 0x005D2672
            c.eax = c.esi + 0x3u;  // 005D265D lea eax, [esi+0x03]
            Push(c, c.eax);  // 005D2660 push eax
            Push(c, c.esi);  // 005D2661 push esi
            c.ecx = c.esp + 0x28u;  // 005D2662 lea ecx, [esp+0x28]
            CallAt(c, 0x00015A90, 0x005D266B);  // 005D2666 call 0x00015A90
            c.ebx = R32(c.esp + 0x20u);  // 005D266B mov ebx, [esp+0x20]
            c.edi = c.ebx + c.ebp * 1;  // 005D266F lea edi, [ebx+ebp*1]
        }
        c.edi = R32(c.edi);  // 005D2672 mov edi, [edi]
        Push(c, c.edi);  // 005D2674 push edi
        CallAt(c, R32(0x922540u), 0x005D267B);  // 005D2675 call [0x00922540]
        c.esp = c.esp + 0x4u;  // 005D267B add esp, 0x04
    }
    c.edx = R32(c.esp + 0x28u);  // 005D267E mov edx, [esp+0x28]
    c.esi = c.esi + 1u;  // 005D2682 inc esi
    c.eax = 0u;  // 005D2683 xor eax, eax
    c.ebp = c.ebp + 0x4u;  // 005D2685 add ebp, 0x04
    c.ecx = c.esi - 0x1u;  // 005D2688 lea ecx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.ecx) < int32_t(c.edx)) ? 1u : 0u);  // 005D268D setl al
    if (c.eax != 0) goto loc_005D2620;  // 005D2692 jnz 0x005D2620
    c.ebp = 0u;  // 005D2694 xor ebp, ebp
loc_005D2696:
    ua = c.ebx; ub = c.ebp;
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 005D2698 mov byte ptr [esp+0x40], 0x01
    if (ua != ub) {  // 005D269D jz 0x005D26A8
        Push(c, c.ebx);  // 005D269F push ebx
        CallAt(c, 0x002F5E10, 0x005D26A5);  // 005D26A0 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005D26A5 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x2Cu);  // 005D26A8 mov eax, [esp+0x2C]
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 005D26AE mov dword ptr [esp+0x40], 0xFFFFFFFF
    if (ua != ub) {  // 005D26B6 jz 0x005D26C1
        Push(c, c.eax);  // 005D26B8 push eax
        CallAt(c, 0x002F5E10, 0x005D26BE);  // 005D26B9 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005D26BE add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x38u);  // 005D26C1 mov ecx, [esp+0x38]
    c.edi = Pop(c);  // 005D26C5 pop edi
    c.esi = Pop(c);  // 005D26C6 pop esi
    c.ebp = Pop(c);  // 005D26C7 pop ebp
    W32(c.fs_base, c.ecx);  // 005D26C8 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005D26CF pop ebx
    c.esp = c.esp + 0x34u;  // 005D26D0 add esp, 0x34
    return Ret(c);  // 005D26D3 ret
}

// BroLvl_gela_Event9cScene_WaitLoop_5D38D0 (005D38D0): a piece of BroLvl_gela_Event9cScene (+0x890); the texts event10_huge_mortar_explode, event10_huge_mortar_top, event10_huge_mortar_bottom, event10_mortar_big_effect, artillery_generic, fire_fuel_plume_xlg_a, ent_event10_mortar_box; calls ScriptString_FromText, BroLvl_gela_WaitTriggerOff, ScriptString_Release, Scr_Wait, Scr_GetArgStrings, DynArray_Resize, ScriptString_Copy, Mission_StartThread13D650, Scr_Free; the script interface's 0x9221A4, 0x9221C4, 0x922B20, 0x922444, 0x9221DC, 0x922794, 0x922568, 0x922230, 0x922540; a loop; an SEH frame
void BroLvl_gela_Event9cScene_WaitLoop_5D38D0(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 005D38D0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 005D38D6 push 0xFFFFFFFF
    Push(c, 0x350749u);  // 005D38D8 push 0x350749
    Push(c, c.eax);  // 005D38DD push eax
    c.eax = R32(0x921EBCu);  // 005D38DE mov eax, [0x00921EBC]
    W32(c.fs_base, c.esp);  // 005D38E3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x38u;  // 005D38EA sub esp, 0x38
    ua = c.eax;
    Push(c, c.ebx);  // 005D38EF push ebx
    Push(c, c.ebp);  // 005D38F0 push ebp
    Push(c, c.esi);  // 005D38F1 push esi
    Push(c, c.edi);  // 005D38F2 push edi
    if (ua != 0) {  // 005D38F3 jz 0x005D38FA
        c.eax = c.eax + 0x4u;  // 005D38F5 add eax, 0x04
        goto loc_005D38FC;  // 005D38F8 jmp 0x005D38FC
    }
    c.eax = 0u;  // 005D38FA xor eax, eax
loc_005D38FC:
    c.eax = R32(c.eax);  // 005D38FC mov eax, [eax]
    Push(c, 0x1088685Eu);  // 005D38FE push 0x1088685E
    Push(c, c.eax);  // 005D3903 push eax
    CallAt(c, R32(0x9221A4u), 0x005D390A);  // 005D3904 call [0x009221A4]
    c.esp = c.esp + 0x4u;  // 005D390A add esp, 0x04
    c.ecx = c.esp;  // 005D390D mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005D390F mov [esp+0x14], esp
    Push(c, 0x80B520u);  // 005D3913 push 0x80B520
    CallAt(c, 0x0011EB50, 0x005D391D);  // 005D3918 call 0x0011EB50
    CallAt(c, 0x005BD600, 0x005D3922);  // 005D391D call 0x005BD600
    c.esp = c.esp + 0x4u;  // 005D3922 add esp, 0x04
    Push(c, 0x80B508u);  // 005D3925 push 0x80B508
    c.ecx = c.esp + 0x14u;  // 005D392A lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005D3933);  // 005D392E call 0x0011EB50
    Push(c, 0x0u);  // 005D3933 push 0x00
    Push(c, 0x0u);  // 005D3935 push 0x00
    Push(c, 0x0u);  // 005D3937 push 0x00
    c.eax = c.esp + 0x1Cu;  // 005D3939 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005D393D push 0xD786B4C
    Push(c, c.eax);  // 005D3942 push eax
    W32(c.esp + 0x64u, 0x0u);  // 005D3943 mov dword ptr [esp+0x64], 0x00
    CallAt(c, R32(0x9221C4u), 0x005D3951);  // 005D394B call [0x009221C4]
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 005D3951 or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 005D3954 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005D3957 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 005D395B mov esi, eax
    W32(c.esp + 0x50u, c.ebp);  // 005D395D mov [esp+0x50], ebp
    CallAt(c, 0x0011D640, 0x005D3966);  // 005D3961 call 0x0011D640
    Push(c, 0x80B4ECu);  // 005D3966 push 0x80B4EC
    c.ecx = c.esp + 0x14u;  // 005D396B lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005D3974);  // 005D396F call 0x0011EB50
    Push(c, 0x0u);  // 005D3974 push 0x00
    Push(c, 0x0u);  // 005D3976 push 0x00
    Push(c, 0x0u);  // 005D3978 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 005D397A lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005D397E push 0xD786B4C
    Push(c, c.ecx);  // 005D3983 push ecx
    W32(c.esp + 0x64u, 0x1u);  // 005D3984 mov dword ptr [esp+0x64], 0x01
    CallAt(c, R32(0x9221C4u), 0x005D3992);  // 005D398C call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005D3992 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005D3995 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 005D3999 mov edi, eax
    W32(c.esp + 0x50u, c.ebp);  // 005D399B mov [esp+0x50], ebp
    CallAt(c, 0x0011D640, 0x005D39A4);  // 005D399F call 0x0011D640
    Push(c, 0x80B4D0u);  // 005D39A4 push 0x80B4D0
    c.ecx = c.esp + 0x14u;  // 005D39A9 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005D39B2);  // 005D39AD call 0x0011EB50
    Push(c, 0x0u);  // 005D39B2 push 0x00
    Push(c, 0x0u);  // 005D39B4 push 0x00
    Push(c, 0x0u);  // 005D39B6 push 0x00
    c.edx = c.esp + 0x1Cu;  // 005D39B8 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005D39BC push 0xD786B4C
    Push(c, c.edx);  // 005D39C1 push edx
    W32(c.esp + 0x64u, 0x2u);  // 005D39C2 mov dword ptr [esp+0x64], 0x02
    CallAt(c, R32(0x9221C4u), 0x005D39D0);  // 005D39CA call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005D39D0 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005D39D3 lea ecx, [esp+0x10]
    c.ebx = c.eax;  // 005D39D7 mov ebx, eax
    W32(c.esp + 0x50u, c.ebp);  // 005D39D9 mov [esp+0x50], ebp
    CallAt(c, 0x0011D640, 0x005D39E2);  // 005D39DD call 0x0011D640
    c.eax = R32(0x921ED0u);  // 005D39E2 mov eax, [0x00921ED0]
    Push(c, c.eax);  // 005D39E7 push eax
    c.ecx = c.esp + 0x34u;  // 005D39E8 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 005D39EC push ecx
    CallAt(c, R32(0x922B20u), 0x005D39F3);  // 005D39ED call [0x00922B20]
    c.edx = R32(c.eax);  // 005D39F3 mov edx, [eax]
    W32(c.esp + 0x2Cu, c.edx);  // 005D39F5 mov [esp+0x2C], edx
    c.ecx = R32(c.eax + 0x4u);  // 005D39F9 mov ecx, [eax+0x04]
    W32(c.esp + 0x30u, c.ecx);  // 005D39FC mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x8u);  // 005D3A00 mov edx, [eax+0x08]
    Push(c, 0x450CA000u);  // 005D3A03 push 0x450CA000
    c.eax = c.esp + 0x30u;  // 005D3A08 lea eax, [esp+0x30]
    Push(c, c.eax);  // 005D3A0C push eax
    Push(c, 0x40000000u);  // 005D3A0D push 0x40000000
    Push(c, 0x3EB851ECu);  // 005D3A12 push 0x3EB851EC
    W32(c.esp + 0x44u, c.edx);  // 005D3A17 mov [esp+0x44], edx
    CallAt(c, R32(0x922444u), 0x005D3A21);  // 005D3A1B call [0x00922444]
    c.esp = c.esp + 0x18u;  // 005D3A21 add esp, 0x18
    Push(c, 0x7F50F0u);  // 005D3A24 push 0x7F50F0
    c.ecx = c.esp + 0x14u;  // 005D3A29 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005D3A32);  // 005D3A2D call 0x0011EB50
    Push(c, 0x0u);  // 005D3A32 push 0x00
    Push(c, 0x0u);  // 005D3A34 push 0x00
    Push(c, 0x0u);  // 005D3A36 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 005D3A38 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005D3A3C push ecx
    Push(c, c.esi);  // 005D3A3D push esi
    W32(c.esp + 0x64u, 0x3u);  // 005D3A3E mov dword ptr [esp+0x64], 0x03
    CallAt(c, R32(0x9221DCu), 0x005D3A4C);  // 005D3A46 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005D3A4C add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005D3A4F lea ecx, [esp+0x10]
    W32(c.esp + 0x50u, c.ebp);  // 005D3A53 mov [esp+0x50], ebp
    CallAt(c, 0x0011D640, 0x005D3A5C);  // 005D3A57 call 0x0011D640
    c.edx = c.esp + 0x3Cu;  // 005D3A5C lea edx, [esp+0x3C]
    Push(c, c.esi);  // 005D3A60 push esi
    Push(c, c.edx);  // 005D3A61 push edx
    CallAt(c, R32(0x922B20u), 0x005D3A68);  // 005D3A62 call [0x00922B20]
    c.ecx = R32(c.eax);  // 005D3A68 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 005D3A6A mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 005D3A6D mov eax, [eax+0x08]
    Push(c, 0x0u);  // 005D3A70 push 0x00
    Push(c, 0x0u);  // 005D3A72 push 0x00
    W32(c.esp + 0x34u, c.ecx);  // 005D3A74 mov [esp+0x34], ecx
    LoadSS(c, 2, R32(c.esp + 0x34u));  // 005D3A78 movss xmm2, dword ptr [esp+0x34]
    Push(c, 0x3DCCCCCDu);  // 005D3A7E push 0x3DCCCCCD
    c.ecx = c.esp + 0x44u;  // 005D3A83 lea ecx, [esp+0x44]
    W32(c.esp + 0x40u, c.eax);  // 005D3A87 mov [esp+0x40], eax
    LoadSS(c, 0, R32(c.esp + 0x40u));  // 005D3A8B movss xmm0, dword ptr [esp+0x40]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EC28u));  // 005D3A91 addss xmm0, [0x0083EC28]
    Push(c, c.ecx);  // 005D3A99 push ecx
    W32(c.esp + 0x40u, c.edx);  // 005D3A9A mov [esp+0x40], edx
    LoadSS(c, 1, R32(c.esp + 0x40u));  // 005D3A9E movss xmm1, dword ptr [esp+0x40]
    Push(c, c.esi);  // 005D3AA4 push esi
    W32(c.esp + 0x4Cu, c.xmm[2].u[0]);  // 005D3AA5 movss [esp+0x4C], xmm2
    W32(c.esp + 0x50u, c.xmm[1].u[0]);  // 005D3AAB movss [esp+0x50], xmm1
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 005D3AB1 movss [esp+0x54], xmm0
    CallAt(c, R32(0x922794u), 0x005D3ABD);  // 005D3AB7 call [0x00922794]
    Push(c, c.esi);  // 005D3ABD push esi
    CallAt(c, R32(0x922568u), 0x005D3AC4);  // 005D3ABE call [0x00922568]
    Push(c, 0x3E99999Au);  // 005D3AC4 push 0x3E99999A
    CallAt(c, R32(0x922230u), 0x005D3ACF);  // 005D3AC9 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EBF8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005D3ACF fadd [0x0083EBF8]
    c.esp = c.esp + 0x20u;  // 005D3AD5 add esp, 0x20
    FstpF(c, c.esp);  // 005D3AD8 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005D3AE0);  // 005D3ADB call 0x0011E4F0
    c.eax = R32(0x921EBCu);  // 005D3AE0 mov eax, [0x00921EBC]
    c.esi = 0u;  // 005D3AE5 xor esi, esi
    c.esp = c.esp + 0x4u;  // 005D3AE7 add esp, 0x04
    if (c.eax != c.esi) {  // 005D3AEC jz 0x005D3AF3
        c.eax = c.eax + 0x4u;  // 005D3AEE add eax, 0x04
        goto loc_005D3AF5;  // 005D3AF1 jmp 0x005D3AF5
    }
    c.eax = 0u;  // 005D3AF3 xor eax, eax
loc_005D3AF5:
    c.eax = R32(c.eax);  // 005D3AF5 mov eax, [eax]
    Push(c, 0x9CADB824u);  // 005D3AF7 push 0x9CADB824
    Push(c, c.eax);  // 005D3AFC push eax
    CallAt(c, R32(0x9221A4u), 0x005D3B03);  // 005D3AFD call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 005D3B03 add esp, 0x08
    Push(c, 0x7F50F0u);  // 005D3B06 push 0x7F50F0
    c.ecx = c.esp + 0x14u;  // 005D3B0B lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005D3B14);  // 005D3B0F call 0x0011EB50
    Push(c, c.esi);  // 005D3B14 push esi
    Push(c, c.esi);  // 005D3B15 push esi
    Push(c, c.esi);  // 005D3B16 push esi
    c.edx = c.esp + 0x1Cu;  // 005D3B17 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005D3B1B push edx
    Push(c, c.edi);  // 005D3B1C push edi
    W32(c.esp + 0x64u, 0x4u);  // 005D3B1D mov dword ptr [esp+0x64], 0x04
    CallAt(c, R32(0x9221DCu), 0x005D3B2B);  // 005D3B25 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005D3B2B add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005D3B2E lea ecx, [esp+0x10]
    W32(c.esp + 0x50u, c.ebp);  // 005D3B32 mov [esp+0x50], ebp
    CallAt(c, 0x0011D640, 0x005D3B3B);  // 005D3B36 call 0x0011D640
    Push(c, c.edi);  // 005D3B3B push edi
    CallAt(c, R32(0x922568u), 0x005D3B42);  // 005D3B3C call [0x00922568]
    c.esp = c.esp + 0x4u;  // 005D3B42 add esp, 0x04
    Push(c, 0x80B4B8u);  // 005D3B45 push 0x80B4B8
    c.ecx = c.esp + 0x14u;  // 005D3B4A lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005D3B53);  // 005D3B4E call 0x0011EB50
    Push(c, c.esi);  // 005D3B53 push esi
    Push(c, c.esi);  // 005D3B54 push esi
    Push(c, c.esi);  // 005D3B55 push esi
    c.eax = c.esp + 0x1Cu;  // 005D3B56 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 005D3B5A push eax
    Push(c, c.ebx);  // 005D3B5B push ebx
    W32(c.esp + 0x64u, 0x5u);  // 005D3B5C mov dword ptr [esp+0x64], 0x05
    CallAt(c, R32(0x9221DCu), 0x005D3B6A);  // 005D3B64 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005D3B6A add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005D3B6D lea ecx, [esp+0x10]
    W32(c.esp + 0x50u, c.ebp);  // 005D3B71 mov [esp+0x50], ebp
    CallAt(c, 0x0011D640, 0x005D3B7A);  // 005D3B75 call 0x0011D640
    W32(c.esp + 0x18u, c.esi);  // 005D3B7A mov [esp+0x18], esi
    W32(c.esp + 0x1Cu, c.esi);  // 005D3B7E mov [esp+0x1C], esi
    W32(c.esp + 0x20u, c.esi);  // 005D3B82 mov [esp+0x20], esi
    c.ebx = 0x6u;  // 005D3B86 mov ebx, 0x06
    Push(c, 0x80B4A0u);  // 005D3B8B push 0x80B4A0
    c.ecx = c.esp + 0x18u;  // 005D3B90 lea ecx, [esp+0x18]
    W32(c.esp + 0x54u, c.ebx);  // 005D3B94 mov [esp+0x54], ebx
    CallAt(c, 0x0011EB50, 0x005D3B9D);  // 005D3B98 call 0x0011EB50
    Push(c, c.esi);  // 005D3B9D push esi
    c.ecx = c.esp + 0x1Cu;  // 005D3B9E lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005D3BA2 push ecx
    c.eax = 0xD786B4Cu;  // 005D3BA3 mov eax, 0xD786B4C
    Push(c, c.eax);  // 005D3BA8 push eax
    c.edx = c.esp + 0x20u;  // 005D3BA9 lea edx, [esp+0x20]
    Push(c, c.edx);  // 005D3BAD push edx
    W8(c.esp + 0x60u, uint8_t(0x7u));  // 005D3BAE mov byte ptr [esp+0x60], 0x07
    CallAt(c, 0x0011F5D0, 0x005D3BB8);  // 005D3BB3 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005D3BB8 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 005D3BBB lea ecx, [esp+0x14]
    W8(c.esp + 0x50u, uint8_t((c.ebx & 0xFF)));  // 005D3BBF mov byte ptr [esp+0x50], bl
    CallAt(c, 0x0011D640, 0x005D3BC8);  // 005D3BC3 call 0x0011D640
    c.eax = R32(c.esp + 0x20u);  // 005D3BC8 mov eax, [esp+0x20]
    c.ecx = 0u;  // 005D3BCC xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 005D3BD0 setnle cl
    if (c.ecx == 0) goto loc_005D3C18;  // 005D3BD5 jz 0x005D3C18
loc_005D3BD7:
    if (c.esi < c.eax) {  // 005D3BD9 jnb 0x005D3BE4
        c.eax = R32(c.esp + 0x18u);  // 005D3BDB mov eax, [esp+0x18]
        c.eax = c.eax + c.esi * 4;  // 005D3BDF lea eax, [eax+esi*4]
        goto loc_005D3BFC;  // 005D3BE2 jmp 0x005D3BFC
    }
    c.eax = c.esi + 0x1u;  // 005D3BE4 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 005D3BE7 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 005D3BEA push ecx
    Push(c, c.eax);  // 005D3BEB push eax
    c.ecx = c.esp + 0x20u;  // 005D3BEC lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x005D3BF5);  // 005D3BF0 call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 005D3BF5 mov edx, [esp+0x18]
    c.eax = c.edx + c.esi * 4;  // 005D3BF9 lea eax, [edx+esi*4]
loc_005D3BFC:
    c.eax = R32(c.eax);  // 005D3BFC mov eax, [eax]
    Push(c, c.eax);  // 005D3BFE push eax
    CallAt(c, R32(0x922540u), 0x005D3C05);  // 005D3BFF call [0x00922540]
    c.eax = R32(c.esp + 0x24u);  // 005D3C05 mov eax, [esp+0x24]
    c.esp = c.esp + 0x4u;  // 005D3C09 add esp, 0x04
    c.esi = c.esi + 1u;  // 005D3C0C inc esi
    c.ecx = 0u;  // 005D3C0D xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 005D3C11 setl cl
    if (c.ecx != 0) goto loc_005D3BD7;  // 005D3C16 jnz 0x005D3BD7
loc_005D3C18:
    Push(c, c.ecx);  // 005D3C18 push ecx
    c.ecx = c.esp;  // 005D3C19 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005D3C1B mov [esp+0x14], esp
    Push(c, 0x922E90u);  // 005D3C1F push 0x922E90
    CallAt(c, 0x0011D5E0, 0x005D3C29);  // 005D3C24 call 0x0011D5E0
    Push(c, c.ecx);  // 005D3C29 push ecx
    c.eax = c.esp;  // 005D3C2A mov eax, esp
    W32(c.eax, 0x1u);  // 005D3C2C mov dword ptr [eax], 0x01
    W32(c.esp + 0x18u, c.esp);  // 005D3C32 mov [esp+0x18], esp
    Push(c, c.ecx);  // 005D3C36 push ecx
    c.eax = c.esp;  // 005D3C37 mov eax, esp
    W32(c.eax, 0x1u);  // 005D3C39 mov dword ptr [eax], 0x01
    W32(c.esp + 0x1Cu, c.esp);  // 005D3C3F mov [esp+0x1C], esp
    Push(c, c.ecx);  // 005D3C43 push ecx
    c.eax = c.esp;  // 005D3C44 mov eax, esp
    W32(c.eax, 0x2u);  // 005D3C46 mov dword ptr [eax], 0x02
    W32(c.esp + 0x20u, c.esp);  // 005D3C4C mov [esp+0x20], esp
    Push(c, c.ecx);  // 005D3C50 push ecx
    c.eax = c.esp;  // 005D3C51 mov eax, esp
    W32(c.eax, 0x1u);  // 005D3C53 mov dword ptr [eax], 0x01
    W32(c.esp + 0x24u, c.esp);  // 005D3C59 mov [esp+0x24], esp
    Push(c, c.ecx);  // 005D3C5D push ecx
    c.eax = c.esp;  // 005D3C5E mov eax, esp
    W32(c.eax, 0x5u);  // 005D3C60 mov dword ptr [eax], 0x05
    W32(c.esp + 0x28u, c.esp);  // 005D3C66 mov [esp+0x28], esp
    Push(c, c.ecx);  // 005D3C6A push ecx
    c.ecx = R32(0x921EBCu);  // 005D3C6B mov ecx, [0x00921EBC]
    c.edx = R32(c.ecx + 0x7F8u);  // 005D3C71 mov edx, [ecx+0x7F8]
    c.eax = c.esp;  // 005D3C77 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 005D3C79 mov [esp+0x2C], esp
    W32(c.eax, c.edx);  // 005D3C7D mov [eax], edx
    CallAt(c, 0x00145000, 0x005D3C84);  // 005D3C7F call 0x00145000
    c.eax = R32(c.esp + 0x34u);  // 005D3C84 mov eax, [esp+0x34]
    c.esp = c.esp + 0x1Cu;  // 005D3C88 add esp, 0x1C
    ua = c.eax;
    W32(c.esp + 0x50u, c.ebp);  // 005D3C8D mov [esp+0x50], ebp
    if (ua != 0) {  // 005D3C91 jz 0x005D3C9C
        Push(c, c.eax);  // 005D3C93 push eax
        CallAt(c, 0x002F5E10, 0x005D3C99);  // 005D3C94 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005D3C99 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x48u);  // 005D3C9C mov ecx, [esp+0x48]
    c.edi = Pop(c);  // 005D3CA0 pop edi
    c.esi = Pop(c);  // 005D3CA1 pop esi
    c.ebp = Pop(c);  // 005D3CA2 pop ebp
    W32(c.fs_base, c.ecx);  // 005D3CA3 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005D3CAA pop ebx
    c.esp = c.esp + 0x44u;  // 005D3CAB add esp, 0x44
    return Ret(c);  // 005D3CAE ret
}

// BroLvl_gela_RandomBoneHits_2_WaitLoop_5D50E0 (005D50E0): the texts death, Bip01 R Thigh, Bip01 Head, Bip01 L Thigh, Bip01 Pelvis, Bip01 R Forearm, Bip01 L Clavicle; calls Scr_EndOnString, ScrField_C8CE86D6_GELA, Scr_Wait, DynArray_ReserveString_PROLOGUE, ScriptString_SetText, Scr_StartThread_ent_vec_PROLOGUE, ScriptString_Release, Scr_Free; the script interface's 0x922220, 0x922210, 0x922230, 0x92222C, 0x92261C, 0x922B20, 0x922B90, 0x922558; a loop; an SEH frame
void BroLvl_gela_RandomBoneHits_2_WaitLoop_5D50E0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005D50E0 push 0xFFFFFFFF
    Push(c, 0x3508FDu);  // 005D50E2 push 0x3508FD
    c.eax = R32(c.fs_base);  // 005D50E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005D50ED push eax
    W32(c.fs_base, c.esp);  // 005D50EE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 005D50F5 sub esp, 0x28
    Push(c, c.ebx);  // 005D50F8 push ebx
    c.ebx = R32(c.esp + 0x3Cu);  // 005D50F9 mov ebx, [esp+0x3C]
    Push(c, c.ebp);  // 005D50FD push ebp
    Push(c, c.esi);  // 005D50FE push esi
    Push(c, c.edi);  // 005D50FF push edi
    Push(c, 0x831F60u);  // 005D5100 push 0x831F60
    Push(c, c.ecx);  // 005D5105 push ecx
    c.eax = c.esp;  // 005D5106 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005D5108 mov [esp+0x18], esp
    W32(c.eax, c.ebx);  // 005D510C mov [eax], ebx
    CallAt(c, 0x0011D930, 0x005D5113);  // 005D510E call 0x0011D930
    Push(c, c.ebx);  // 005D5113 push ebx
    CallAt(c, R32(0x922220u), 0x005D511A);  // 005D5114 call [0x00922220]
    c.esp = c.esp + 0xCu;  // 005D511A add esp, 0x0C
    if (c.eax == 0) goto loc_005D53EF;  // 005D511F jz 0x005D53EF
    Push(c, c.ebx);  // 005D5125 push ebx
    CallAt(c, R32(0x922210u), 0x005D512C);  // 005D5126 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 005D512C add esp, 0x04
    if (c.eax == 0) goto loc_005D53EF;  // 005D5131 jz 0x005D53EF
    Push(c, c.ecx);  // 005D5137 push ecx
    c.eax = c.esp;  // 005D5138 mov eax, esp
    W32(c.esp + 0x4Cu, c.esp);  // 005D513A mov [esp+0x4C], esp
    W32(c.eax, c.ebx);  // 005D513E mov [eax], ebx
    CallAt(c, 0x005C2760, 0x005D5145);  // 005D5140 call 0x005C2760
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 005D5145 mov al, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 005D5147 add esp, 0x04
    if ((c.eax & 0xFF) != 0) goto loc_005D53EF;  // 005D514C jnz 0x005D53EF
    Push(c, c.ecx);  // 005D5152 push ecx
    c.eax = c.esp;  // 005D5153 mov eax, esp
    W32(c.esp + 0x4Cu, c.esp);  // 005D5155 mov [esp+0x4C], esp
    W32(c.eax, c.ebx);  // 005D5159 mov [eax], ebx
    CallAt(c, 0x005C2760, 0x005D5160);  // 005D515B call 0x005C2760
    c.ecx = R32(c.esp + 0x54u);  // 005D5160 mov ecx, [esp+0x54]
    c.esp = c.esp + 0x4u;  // 005D5164 add esp, 0x04
    W8(c.eax, uint8_t(0x1u));  // 005D5167 mov byte ptr [eax], 0x01
    W32(c.esp + 0x48u, c.ecx);  // 005D516A mov [esp+0x48], ecx
    LoadSS(c, 0, R32(c.esp + 0x48u));  // 005D516E movss xmm0, dword ptr [esp+0x48]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 005D517B lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 005D517F jnp 0x005D5193
        Push(c, c.ecx);  // 005D5181 push ecx
        CallAt(c, R32(0x922230u), 0x005D5188);  // 005D5182 call [0x00922230]
        FstpF(c, c.esp);  // 005D5188 fstp [esp]
        CallAt(c, 0x0011E4F0, 0x005D5190);  // 005D518B call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 005D5190 add esp, 0x04
    }
    c.esi = 0u;  // 005D5193 xor esi, esi
    W32(c.esp + 0x14u, c.esi);  // 005D5195 mov [esp+0x14], esi
    W32(c.esp + 0x18u, c.esi);  // 005D5199 mov [esp+0x18], esi
    W32(c.esp + 0x1Cu, c.esi);  // 005D519D mov [esp+0x1C], esi
    Push(c, 0x4u);  // 005D51A1 push 0x04
    Push(c, 0x1u);  // 005D51A3 push 0x01
    c.ecx = c.esp + 0x1Cu;  // 005D51A5 lea ecx, [esp+0x1C]
    W32(c.esp + 0x48u, c.esi);  // 005D51A9 mov [esp+0x48], esi
    CallAt(c, 0x0045C2E0, 0x005D51B2);  // 005D51AD call 0x0045C2E0
    c.edi = R32(c.esp + 0x14u);  // 005D51B2 mov edi, [esp+0x14]
    Push(c, 0x83C69Cu);  // 005D51B6 push 0x83C69C
    c.ecx = c.edi;  // 005D51BB mov ecx, edi
    CallAt(c, 0x0011DD20, 0x005D51C2);  // 005D51BD call 0x0011DD20
    if (R32(c.esp + 0x1Cu) <= 0x1u) {  // 005D51C7 jnbe 0x005D51DA
        Push(c, 0x5u);  // 005D51C9 push 0x05
        Push(c, 0x2u);  // 005D51CB push 0x02
        c.ecx = c.esp + 0x1Cu;  // 005D51CD lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C2E0, 0x005D51D6);  // 005D51D1 call 0x0045C2E0
        c.edi = R32(c.esp + 0x14u);  // 005D51D6 mov edi, [esp+0x14]
    }
    c.ecx = c.edi + 0x4u;  // 005D51DA lea ecx, [edi+0x04]
    Push(c, 0x83C714u);  // 005D51DD push 0x83C714
    CallAt(c, 0x0011DD20, 0x005D51E7);  // 005D51E2 call 0x0011DD20
    if (R32(c.esp + 0x1Cu) <= 0x2u) {  // 005D51EC jnbe 0x005D51FF
        Push(c, 0x6u);  // 005D51EE push 0x06
        Push(c, 0x3u);  // 005D51F0 push 0x03
        c.ecx = c.esp + 0x1Cu;  // 005D51F2 lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C2E0, 0x005D51FB);  // 005D51F6 call 0x0045C2E0
        c.edi = R32(c.esp + 0x14u);  // 005D51FB mov edi, [esp+0x14]
    }
    c.ecx = c.edi + 0x8u;  // 005D51FF lea ecx, [edi+0x08]
    Push(c, 0x83C6BCu);  // 005D5202 push 0x83C6BC
    CallAt(c, 0x0011DD20, 0x005D520C);  // 005D5207 call 0x0011DD20
    if (R32(c.esp + 0x1Cu) <= 0x3u) {  // 005D5211 jnbe 0x005D5224
        Push(c, 0x7u);  // 005D5213 push 0x07
        Push(c, 0x4u);  // 005D5215 push 0x04
        c.ecx = c.esp + 0x1Cu;  // 005D5217 lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C2E0, 0x005D5220);  // 005D521B call 0x0045C2E0
        c.edi = R32(c.esp + 0x14u);  // 005D5220 mov edi, [esp+0x14]
    }
    c.ecx = c.edi + 0xCu;  // 005D5224 lea ecx, [edi+0x0C]
    Push(c, 0x832A30u);  // 005D5227 push 0x832A30
    CallAt(c, 0x0011DD20, 0x005D5231);  // 005D522C call 0x0011DD20
    if (R32(c.esp + 0x1Cu) <= 0x4u) {  // 005D5236 jnbe 0x005D5249
        Push(c, 0x8u);  // 005D5238 push 0x08
        Push(c, 0x5u);  // 005D523A push 0x05
        c.ecx = c.esp + 0x1Cu;  // 005D523C lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C2E0, 0x005D5245);  // 005D5240 call 0x0045C2E0
        c.edi = R32(c.esp + 0x14u);  // 005D5245 mov edi, [esp+0x14]
    }
    c.ecx = c.edi + 0x10u;  // 005D5249 lea ecx, [edi+0x10]
    Push(c, 0x83C6CCu);  // 005D524C push 0x83C6CC
    CallAt(c, 0x0011DD20, 0x005D5256);  // 005D5251 call 0x0011DD20
    if (R32(c.esp + 0x1Cu) <= 0x5u) {  // 005D525B jnbe 0x005D526E
        Push(c, 0x9u);  // 005D525D push 0x09
        Push(c, 0x6u);  // 005D525F push 0x06
        c.ecx = c.esp + 0x1Cu;  // 005D5261 lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C2E0, 0x005D526A);  // 005D5265 call 0x0045C2E0
        c.edi = R32(c.esp + 0x14u);  // 005D526A mov edi, [esp+0x14]
    }
    c.ecx = c.edi + 0x14u;  // 005D526E lea ecx, [edi+0x14]
    Push(c, 0x7F9D10u);  // 005D5271 push 0x7F9D10
    CallAt(c, 0x0011DD20, 0x005D527B);  // 005D5276 call 0x0011DD20
    Push(c, 0x5u);  // 005D527B push 0x05
    CallAt(c, R32(0x92222Cu), 0x005D5283);  // 005D527D call [0x0092222C]
    c.eax = c.eax + 0x3u;  // 005D5283 add eax, 0x03
    c.ecx = 0u;  // 005D5286 xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 005D5288 add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.esi)) ? 1u : 0u);  // 005D528D setnle cl
    c.eax = c.ecx;  // 005D5290 mov eax, ecx
    if (c.eax == c.esi) goto loc_005D536B;  // 005D5294 jz 0x005D536B
    c.ebx = c.ebx;  // 005D529A lea ebx, [ebx]
loc_005D52A0:
    c.edx = R32(c.esp + 0x1Cu);  // 005D52A0 mov edx, [esp+0x1C]
    Push(c, c.edx);  // 005D52A4 push edx
    CallAt(c, R32(0x92222Cu), 0x005D52AB);  // 005D52A5 call [0x0092222C]
    c.ebp = c.eax;  // 005D52AB mov ebp, eax
    c.eax = R32(c.esp + 0x20u);  // 005D52AD mov eax, [esp+0x20]
    c.esp = c.esp + 0x4u;  // 005D52B1 add esp, 0x04
    if (c.ebp >= c.eax) {  // 005D52B6 jb 0x005D52CD
        c.eax = c.ebp + 0x4u;  // 005D52B8 lea eax, [ebp+0x04]
        Push(c, c.eax);  // 005D52BB push eax
        c.ecx = c.ebp + 0x1u;  // 005D52BC lea ecx, [ebp+0x01]
        Push(c, c.ecx);  // 005D52BF push ecx
        c.ecx = c.esp + 0x1Cu;  // 005D52C0 lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C2E0, 0x005D52C9);  // 005D52C4 call 0x0045C2E0
        c.edi = R32(c.esp + 0x14u);  // 005D52C9 mov edi, [esp+0x14]
    }
    LoadSS(c, 0, R32(0x922EB8u));  // 005D52CD movss xmm0, dword ptr [0x00922EB8]
    c.eax = c.edi + c.ebp * 4;  // 005D52D5 lea eax, [edi+ebp*4]
    Push(c, c.eax);  // 005D52D8 push eax
    c.edx = c.esp + 0x24u;  // 005D52D9 lea edx, [esp+0x24]
    Push(c, c.edx);  // 005D52DD push edx
    Push(c, c.ebx);  // 005D52DE push ebx
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 005D52DF movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005D52E5 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 005D52EB movss [esp+0x34], xmm0
    CallAt(c, R32(0x92261Cu), 0x005D52F7);  // 005D52F1 call [0x0092261C]
    c.eax = R32(c.esp + 0x2Cu);  // 005D52F7 mov eax, [esp+0x2C]
    c.ecx = R32(c.esp + 0x30u);  // 005D52FB mov ecx, [esp+0x30]
    c.edx = R32(c.esp + 0x34u);  // 005D52FF mov edx, [esp+0x34]
    c.esp = c.esp + 0xCu;  // 005D5303 add esp, 0x0C
    W32(c.esp + 0x2Cu, c.eax);  // 005D5306 mov [esp+0x2C], eax
    c.eax = c.esp + 0x2Cu;  // 005D530A lea eax, [esp+0x2C]
    Push(c, c.eax);  // 005D530E push eax
    Push(c, c.ecx);  // 005D530F push ecx
    c.eax = c.esp;  // 005D5310 mov eax, esp
    W32(c.esp + 0x50u, c.esp);  // 005D5312 mov [esp+0x50], esp
    Push(c, 0x5BB530u);  // 005D5316 push 0x5BB530
    Push(c, 0x0u);  // 005D531B push 0x00
    Push(c, 0x0u);  // 005D531D push 0x00
    Push(c, 0x0u);  // 005D531F push 0x00
    Push(c, 0x0u);  // 005D5321 push 0x00
    W32(c.esp + 0x4Cu, c.ecx);  // 005D5323 mov [esp+0x4C], ecx
    W32(c.esp + 0x50u, c.edx);  // 005D5327 mov [esp+0x50], edx
    W32(c.eax, c.ebx);  // 005D532B mov [eax], ebx
    CallAt(c, 0x0045A540, 0x005D5332);  // 005D532D call 0x0045A540
    Push(c, 0x3E800000u);  // 005D5332 push 0x3E800000
    CallAt(c, R32(0x922230u), 0x005D533D);  // 005D5337 call [0x00922230]
    FstpF(c, c.esp + 0x1Cu);  // 005D533D fstp [esp+0x1C]
    c.esp = c.esp + 0x1Cu;  // 005D5341 add esp, 0x1C
    CallAt(c, 0x0011E4F0, 0x005D5349);  // 005D5344 call 0x0011E4F0
    Push(c, 0x5u);  // 005D5349 push 0x05
    c.esi = c.esi + 1u;  // 005D534B inc esi
    CallAt(c, R32(0x92222Cu), 0x005D5352);  // 005D534C call [0x0092222C]
    c.eax = c.eax + 0x3u;  // 005D5352 add eax, 0x03
    c.ecx = 0u;  // 005D5355 xor ecx, ecx
    c.esp = c.esp + 0x8u;  // 005D5357 add esp, 0x08
    SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 005D535C setl cl
    c.eax = c.ecx;  // 005D535F mov eax, ecx
    if (c.eax != 0) goto loc_005D52A0;  // 005D5363 jnz 0x005D52A0
    c.esi = 0u;  // 005D5369 xor esi, esi
loc_005D536B:
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x4Cu)));  // 005D536B mov al, byte ptr [esp+0x4C]
    if ((c.eax & 0xFF) != 0) {  // 005D5371 jz 0x005D53BF
        c.edx = c.esp + 0x20u;  // 005D5373 lea edx, [esp+0x20]
        Push(c, c.ebx);  // 005D5377 push ebx
        Push(c, c.edx);  // 005D5378 push edx
        CallAt(c, R32(0x922B20u), 0x005D537F);  // 005D5379 call [0x00922B20]
        c.ecx = R32(c.eax);  // 005D537F mov ecx, [eax]
        W32(c.esp + 0x34u, c.ecx);  // 005D5381 mov [esp+0x34], ecx
        c.edx = R32(c.eax + 0x4u);  // 005D5385 mov edx, [eax+0x04]
        W32(c.esp + 0x38u, c.edx);  // 005D5388 mov [esp+0x38], edx
        c.eax = R32(c.eax + 0x8u);  // 005D538C mov eax, [eax+0x08]
        Push(c, c.ebx);  // 005D538F push ebx
        W32(c.esp + 0x40u, c.eax);  // 005D5390 mov [esp+0x40], eax
        CallAt(c, R32(0x922B90u), 0x005D539A);  // 005D5394 call [0x00922B90]
        c.eax = c.eax + 0x41Au;  // 005D539A add eax, 0x41A
        W32(c.esp + 0x54u, c.eax);  // 005D539F mov [esp+0x54], eax
        { uint32_t ea = (uint32_t)(c.esp + 0x54u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 005D53A3 fild [esp+0x54]
        c.ecx = c.esp + 0x38u;  // 005D53A7 lea ecx, [esp+0x38]
        Push(c, c.ecx);  // 005D53AB push ecx
        FstpF(c, c.esp + 0x58u);  // 005D53AC fstp [esp+0x58]
        c.edx = R32(c.esp + 0x58u);  // 005D53B0 mov edx, [esp+0x58]
        Push(c, c.edx);  // 005D53B4 push edx
        Push(c, c.ebx);  // 005D53B5 push ebx
        CallAt(c, R32(0x922558u), 0x005D53BC);  // 005D53B6 call [0x00922558]
        c.esp = c.esp + 0x18u;  // 005D53BC add esp, 0x18
    }
    ua = c.edi; ub = c.esi;
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 005D53C1 mov dword ptr [esp+0x40], 0xFFFFFFFF
    if (ua == ub) goto loc_005D53EF;  // 005D53C9 jz 0x005D53EF
    c.eax = R32(c.esp + 0x1Cu);  // 005D53CB mov eax, [esp+0x1C]
    c.ebx = c.edi + c.eax * 4;  // 005D53CF lea ebx, [edi+eax*4]
    ua = c.edi; ub = c.ebx;
    c.esi = c.edi;  // 005D53D4 mov esi, edi
    if (ua == ub) goto loc_005D53E6;  // 005D53D6 jz 0x005D53E6
loc_005D53D8:
    c.ecx = c.esi;  // 005D53D8 mov ecx, esi
    CallAt(c, 0x0011D640, 0x005D53DF);  // 005D53DA call 0x0011D640
    c.esi = c.esi + 0x4u;  // 005D53DF add esi, 0x04
    if (c.esi != c.ebx) goto loc_005D53D8;  // 005D53E4 jnz 0x005D53D8
loc_005D53E6:
    Push(c, c.edi);  // 005D53E6 push edi
    CallAt(c, 0x002F5E10, 0x005D53EC);  // 005D53E7 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 005D53EC add esp, 0x04
loc_005D53EF:
    c.ecx = R32(c.esp + 0x38u);  // 005D53EF mov ecx, [esp+0x38]
    c.edi = Pop(c);  // 005D53F3 pop edi
    c.esi = Pop(c);  // 005D53F4 pop esi
    c.ebp = Pop(c);  // 005D53F5 pop ebp
    W32(c.fs_base, c.ecx);  // 005D53F6 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005D53FD pop ebx
    c.esp = c.esp + 0x34u;  // 005D53FE add esp, 0x34
    return Ret(c);  // 005D5401 ret
}

// BroLvl_gela_CheckpointBridgeCleared_WaitFramesLoop_5D6780 (005D6780): the texts r_zfar, pos_checkpoint_bridge_cleared, clear_squad_array, pvt_parker, ent_evnt03_bunkerB_pipes_wall, ent_evnt03_bunkerB_pipes_wall_d, ent_event03_bunkerB_bomb, trig_evnt05_trigs_before_bridge_clear; calls ScriptString_FromText, ScriptString_Release, Scr_WaitFrames, BroLvl_gela_PositionArray, Scr_GetArgStrings, DynArray_Resize, Scr_Free; the script interface's 0x9222E8, 0x9221C4, 0x922540, 0x922520, 0x922928, 0x92216C, 0x92268C, 0x922574, 0x922568, 0x922564; a loop; an SEH frame
void BroLvl_gela_CheckpointBridgeCleared_WaitFramesLoop_5D6780(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005D6780 push 0xFFFFFFFF
    Push(c, 0x350AEFu);  // 005D6782 push 0x350AEF
    c.eax = R32(c.fs_base);  // 005D6787 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005D678D push eax
    W32(c.fs_base, c.esp);  // 005D678E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 005D6795 sub esp, 0x18
    Push(c, c.ebp);  // 005D6798 push ebp
    Push(c, c.esi);  // 005D6799 push esi
    Push(c, c.edi);  // 005D679A push edi
    Push(c, 0x2000u);  // 005D679B push 0x2000
    Push(c, 0x83C34Cu);  // 005D67A0 push 0x83C34C
    CallAt(c, R32(0x9222E8u), 0x005D67AB);  // 005D67A5 call [0x009222E8]
    c.esp = c.esp + 0x8u;  // 005D67AB add esp, 0x08
    Push(c, 0x80B784u);  // 005D67AE push 0x80B784
    c.ecx = c.esp + 0x10u;  // 005D67B3 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005D67BC);  // 005D67B7 call 0x0011EB50
    Push(c, 0x0u);  // 005D67BC push 0x00
    Push(c, 0x0u);  // 005D67BE push 0x00
    Push(c, 0x0u);  // 005D67C0 push 0x00
    c.eax = c.esp + 0x18u;  // 005D67C2 lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 005D67C6 push 0xD786B4C
    Push(c, c.eax);  // 005D67CB push eax
    W32(c.esp + 0x40u, 0x0u);  // 005D67CC mov dword ptr [esp+0x40], 0x00
    CallAt(c, R32(0x9221C4u), 0x005D67DA);  // 005D67D4 call [0x009221C4]
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 005D67DA or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 005D67DD add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 005D67E0 lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 005D67E4 mov esi, eax
    W32(c.esp + 0x2Cu, c.ebp);  // 005D67E6 mov [esp+0x2C], ebp
    CallAt(c, 0x0011D640, 0x005D67EF);  // 005D67EA call 0x0011D640
    Push(c, 0x0u);  // 005D67EF push 0x00
    CallAt(c, 0x0011E540, 0x005D67F6);  // 005D67F1 call 0x0011E540
    LoadSS(c, 0, R32(0x922EACu));  // 005D67F6 movss xmm0, dword ptr [0x00922EAC]
    c.esp = c.esp + 0x4u;  // 005D67FE add esp, 0x04
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 005D6801 movss [esp+0x0C], xmm0
    c.ecx = R32(c.esp + 0xCu);  // 005D6807 mov ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005D680B push ecx
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 005D680C movss [esp+0x14], xmm0
    c.edx = R32(c.esp + 0x14u);  // 005D6812 mov edx, [esp+0x14]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 005D6816 movss [esp+0x18], xmm0
    c.eax = R32(c.esp + 0x18u);  // 005D681C mov eax, [esp+0x18]
    Push(c, c.edx);  // 005D6820 push edx
    Push(c, c.eax);  // 005D6821 push eax
    Push(c, c.ecx);  // 005D6822 push ecx
    c.eax = c.esp;  // 005D6823 mov eax, esp
    W32(c.eax, c.esi);  // 005D6825 mov [eax], esi
    CallAt(c, 0x005C7440, 0x005D682C);  // 005D6827 call 0x005C7440
    Push(c, 0x0u);  // 005D682C push 0x00
    CallAt(c, 0x0011E540, 0x005D6833);  // 005D682E call 0x0011E540
    c.ecx = R32(0x921EBCu);  // 005D6833 mov ecx, [0x00921EBC]
    c.eax = R32(c.ecx + 0x8B8u);  // 005D6839 mov eax, [ecx+0x8B8]
    Push(c, c.eax);  // 005D683F push eax
    CallAt(c, R32(0x922540u), 0x005D6846);  // 005D6840 call [0x00922540]
    c.edx = R32(0x921EBCu);  // 005D6846 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x8A4u);  // 005D684C mov eax, [edx+0x8A4]
    Push(c, c.eax);  // 005D6852 push eax
    CallAt(c, R32(0x922540u), 0x005D6859);  // 005D6853 call [0x00922540]
    Push(c, 0x0u);  // 005D6859 push 0x00
    CallAt(c, 0x0011E540, 0x005D6860);  // 005D685B call 0x0011E540
    c.esp = c.esp + 0x20u;  // 005D6860 add esp, 0x20
    Push(c, 0x80A2ECu);  // 005D6863 push 0x80A2EC
    c.ecx = c.esp + 0x10u;  // 005D6868 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005D6871);  // 005D686C call 0x0011EB50
    c.ecx = R32(0x921EBCu);  // 005D6871 mov ecx, [0x00921EBC]
    Push(c, 0x0u);  // 005D6877 push 0x00
    c.ecx = c.ecx + 0x8ACu;  // 005D6879 add ecx, 0x8AC
    Push(c, c.ecx);  // 005D687F push ecx
    c.eax = 0x2D36ED4Eu;  // 005D6880 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 005D6885 push eax
    c.edx = c.esp + 0x18u;  // 005D6886 lea edx, [esp+0x18]
    c.edi = 0x1u;  // 005D688A mov edi, 0x01
    Push(c, c.edx);  // 005D688F push edx
    W32(c.esp + 0x3Cu, c.edi);  // 005D6890 mov [esp+0x3C], edi
    CallAt(c, 0x0011F5D0, 0x005D6899);  // 005D6894 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005D6899 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 005D689C lea ecx, [esp+0x0C]
    W32(c.esp + 0x2Cu, c.ebp);  // 005D68A0 mov [esp+0x2C], ebp
    CallAt(c, 0x0011D640, 0x005D68A9);  // 005D68A4 call 0x0011D640
    Push(c, 0x0u);  // 005D68A9 push 0x00
    CallAt(c, 0x0011E540, 0x005D68B0);  // 005D68AB call 0x0011E540
    c.esi = R32(0x921EBCu);  // 005D68B0 mov esi, [0x00921EBC]
    c.eax = R32(c.esi + 0x8B4u);  // 005D68B6 mov eax, [esi+0x8B4]
    c.esi = c.esi + 0x8ACu;  // 005D68BC add esi, 0x8AC
    c.esp = c.esp + 0x4u;  // 005D68C2 add esp, 0x04
    if (int32_t(c.eax) == 0) {  // 005D68C7 jnbe 0x005D68D3
        Push(c, 0x4u);  // 005D68C9 push 0x04
        Push(c, c.edi);  // 005D68CB push edi
        c.ecx = c.esi;  // 005D68CC mov ecx, esi
        CallAt(c, 0x00015A90, 0x005D68D3);  // 005D68CE call 0x00015A90
    }
    c.eax = R32(0x921EBCu);  // 005D68D3 mov eax, [0x00921EBC]
    c.esi = R32(c.esi);  // 005D68D8 mov esi, [esi]
    c.ecx = R32(c.eax + 0x864u);  // 005D68DA mov ecx, [eax+0x864]
    W32(c.esi, c.ecx);  // 005D68E0 mov [esi], ecx
    c.esi = R32(0x921EBCu);  // 005D68E2 mov esi, [0x00921EBC]
    c.eax = R32(c.esi + 0x8B4u);  // 005D68E8 mov eax, [esi+0x8B4]
    c.esi = c.esi + 0x8ACu;  // 005D68EE add esi, 0x8AC
    if (c.eax <= c.edi) {  // 005D68F6 jnbe 0x005D6903
        Push(c, 0x5u);  // 005D68F8 push 0x05
        Push(c, 0x2u);  // 005D68FA push 0x02
        c.ecx = c.esi;  // 005D68FC mov ecx, esi
        CallAt(c, 0x00015A90, 0x005D6903);  // 005D68FE call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005D6903 mov eax, [esi]
    c.edx = R32(0x921EBCu);  // 005D6905 mov edx, [0x00921EBC]
    c.ecx = R32(c.edx + 0x848u);  // 005D690B mov ecx, [edx+0x848]
    c.eax = c.eax + 0x4u;  // 005D6911 add eax, 0x04
    W32(c.eax, c.ecx);  // 005D6914 mov [eax], ecx
    c.esi = R32(0x921EBCu);  // 005D6916 mov esi, [0x00921EBC]
    c.eax = R32(c.esi + 0x8B4u);  // 005D691C mov eax, [esi+0x8B4]
    c.esi = c.esi + 0x8ACu;  // 005D6922 add esi, 0x8AC
    c.edi = 0x2u;  // 005D6928 mov edi, 0x02
    if (c.eax <= c.edi) {  // 005D692F jnbe 0x005D693C
        Push(c, 0x6u);  // 005D6931 push 0x06
        Push(c, 0x3u);  // 005D6933 push 0x03
        c.ecx = c.esi;  // 005D6935 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005D693C);  // 005D6937 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005D693C mov eax, [esi]
    c.edx = R32(0x921EBCu);  // 005D693E mov edx, [0x00921EBC]
    c.ecx = R32(c.edx + 0x840u);  // 005D6944 mov ecx, [edx+0x840]
    c.eax = c.eax + 0x8u;  // 005D694A add eax, 0x08
    W32(c.eax, c.ecx);  // 005D694D mov [eax], ecx
    Push(c, 0x80B778u);  // 005D694F push 0x80B778
    c.ecx = c.esp + 0x10u;  // 005D6954 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005D695D);  // 005D6958 call 0x0011EB50
    Push(c, 0x0u);  // 005D695D push 0x00
    Push(c, 0x0u);  // 005D695F push 0x00
    Push(c, 0x0u);  // 005D6961 push 0x00
    c.edx = c.esp + 0x18u;  // 005D6963 lea edx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 005D6967 push 0xD786B4C
    Push(c, c.edx);  // 005D696C push edx
    W32(c.esp + 0x40u, c.edi);  // 005D696D mov [esp+0x40], edi
    CallAt(c, R32(0x9221C4u), 0x005D6977);  // 005D6971 call [0x009221C4]
    Push(c, 0x0u);  // 005D6977 push 0x00
    Push(c, c.eax);  // 005D6979 push eax
    CallAt(c, R32(0x922520u), 0x005D6980);  // 005D697A call [0x00922520]
    c.ecx = R32(0x921EBCu);  // 005D6980 mov ecx, [0x00921EBC]
    W32(c.ecx + 0x88Cu, c.eax);  // 005D6986 mov [ecx+0x88C], eax
    c.esp = c.esp + 0x1Cu;  // 005D698C add esp, 0x1C
    c.ecx = c.esp + 0xCu;  // 005D698F lea ecx, [esp+0x0C]
    W32(c.esp + 0x2Cu, c.ebp);  // 005D6993 mov [esp+0x2C], ebp
    CallAt(c, 0x0011D640, 0x005D699C);  // 005D6997 call 0x0011D640
    Push(c, 0x0u);  // 005D699C push 0x00
    CallAt(c, 0x0011E540, 0x005D69A3);  // 005D699E call 0x0011E540
    c.edx = R32(0x921EBCu);  // 005D69A3 mov edx, [0x00921EBC]
    c.esi = R32(c.edx + 0x88Cu);  // 005D69A9 mov esi, [edx+0x88C]
    Push(c, 0xCu);  // 005D69AF push 0x0C
    CallAt(c, R32(0x922928u), 0x005D69B7);  // 005D69B1 call [0x00922928]
    c.esp = c.esp + 0x8u;  // 005D69B7 add esp, 0x08
    if (c.eax != 0) {  // 005D69BC jz 0x005D69D0
        W32(c.eax, 0x7F5BA0u);  // 005D69BE mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x1A95A0u);  // 005D69C4 mov dword ptr [eax+0x04], 0x1A95A0
        W32(c.eax + 0x8u, c.esi);  // 005D69CB mov [eax+0x08], esi
        goto loc_005D69D2;  // 005D69CE jmp 0x005D69D2
    }
    c.eax = 0u;  // 005D69D0 xor eax, eax
loc_005D69D2:
    Push(c, 0x0u);  // 005D69D2 push 0x00
    Push(c, c.eax);  // 005D69D4 push eax
    Push(c, c.esi);  // 005D69D5 push esi
    Push(c, 0x0u);  // 005D69D6 push 0x00
    Push(c, 0x0u);  // 005D69D8 push 0x00
    Push(c, 0x0u);  // 005D69DA push 0x00
    CallAt(c, R32(0x92216Cu), 0x005D69E2);  // 005D69DC call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005D69E2 mov eax, [0x00921EBC]
    c.ecx = R32(0x921ED0u);  // 005D69E7 mov ecx, [0x00921ED0]
    c.eax = R32(c.eax + 0x88Cu);  // 005D69ED mov eax, [eax+0x88C]
    Push(c, c.ecx);  // 005D69F3 push ecx
    Push(c, c.eax);  // 005D69F4 push eax
    CallAt(c, R32(0x92268Cu), 0x005D69FB);  // 005D69F5 call [0x0092268C]
    c.esp = c.esp + 0x20u;  // 005D69FB add esp, 0x20
    Push(c, 0x80AB8Cu);  // 005D69FE push 0x80AB8C
    c.ecx = c.esp + 0x10u;  // 005D6A03 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005D6A0C);  // 005D6A07 call 0x0011EB50
    Push(c, 0x0u);  // 005D6A0C push 0x00
    Push(c, 0x0u);  // 005D6A0E push 0x00
    Push(c, 0x0u);  // 005D6A10 push 0x00
    c.edx = c.esp + 0x18u;  // 005D6A12 lea edx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 005D6A16 push 0xD786B4C
    Push(c, c.edx);  // 005D6A1B push edx
    W32(c.esp + 0x40u, 0x3u);  // 005D6A1C mov dword ptr [esp+0x40], 0x03
    CallAt(c, R32(0x9221C4u), 0x005D6A2A);  // 005D6A24 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005D6A2A add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 005D6A2D lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 005D6A31 mov esi, eax
    W32(c.esp + 0x2Cu, c.ebp);  // 005D6A33 mov [esp+0x2C], ebp
    CallAt(c, 0x0011D640, 0x005D6A3C);  // 005D6A37 call 0x0011D640
    Push(c, 0x80AB6Cu);  // 005D6A3C push 0x80AB6C
    c.ecx = c.esp + 0x10u;  // 005D6A41 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005D6A4A);  // 005D6A45 call 0x0011EB50
    Push(c, 0x0u);  // 005D6A4A push 0x00
    Push(c, 0x0u);  // 005D6A4C push 0x00
    Push(c, 0x0u);  // 005D6A4E push 0x00
    c.eax = c.esp + 0x18u;  // 005D6A50 lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 005D6A54 push 0xD786B4C
    Push(c, c.eax);  // 005D6A59 push eax
    W32(c.esp + 0x40u, 0x4u);  // 005D6A5A mov dword ptr [esp+0x40], 0x04
    CallAt(c, R32(0x9221C4u), 0x005D6A68);  // 005D6A62 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005D6A68 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 005D6A6B lea ecx, [esp+0x0C]
    c.edi = c.eax;  // 005D6A6F mov edi, eax
    W32(c.esp + 0x2Cu, c.ebp);  // 005D6A71 mov [esp+0x2C], ebp
    CallAt(c, 0x0011D640, 0x005D6A7A);  // 005D6A75 call 0x0011D640
    Push(c, 0x80AC74u);  // 005D6A7A push 0x80AC74
    c.ecx = c.esp + 0x10u;  // 005D6A7F lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005D6A88);  // 005D6A83 call 0x0011EB50
    Push(c, 0x0u);  // 005D6A88 push 0x00
    Push(c, 0x0u);  // 005D6A8A push 0x00
    Push(c, 0x0u);  // 005D6A8C push 0x00
    c.ecx = c.esp + 0x18u;  // 005D6A8E lea ecx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 005D6A92 push 0xD786B4C
    Push(c, c.ecx);  // 005D6A97 push ecx
    W32(c.esp + 0x40u, 0x5u);  // 005D6A98 mov dword ptr [esp+0x40], 0x05
    CallAt(c, R32(0x9221C4u), 0x005D6AA6);  // 005D6AA0 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005D6AA6 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 005D6AA9 lea ecx, [esp+0x0C]
    c.ebp = c.eax;  // 005D6AAD mov ebp, eax
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 005D6AAF mov dword ptr [esp+0x2C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005D6ABC);  // 005D6AB7 call 0x0011D640
    Push(c, c.esi);  // 005D6ABC push esi
    CallAt(c, R32(0x922574u), 0x005D6AC3);  // 005D6ABD call [0x00922574]
    Push(c, c.edi);  // 005D6AC3 push edi
    CallAt(c, R32(0x922574u), 0x005D6ACA);  // 005D6AC4 call [0x00922574]
    Push(c, 0x0u);  // 005D6ACA push 0x00
    CallAt(c, 0x0011E540, 0x005D6AD1);  // 005D6ACC call 0x0011E540
    Push(c, c.ebp);  // 005D6AD1 push ebp
    CallAt(c, R32(0x922568u), 0x005D6AD8);  // 005D6AD2 call [0x00922568]
    Push(c, c.edi);  // 005D6AD8 push edi
    CallAt(c, R32(0x922564u), 0x005D6ADF);  // 005D6AD9 call [0x00922564]
    Push(c, c.esi);  // 005D6ADF push esi
    CallAt(c, R32(0x922568u), 0x005D6AE6);  // 005D6AE0 call [0x00922568]
    c.esp = c.esp + 0x18u;  // 005D6AE6 add esp, 0x18
    c.edi = 0u;  // 005D6AE9 xor edi, edi
    W32(c.esp + 0x18u, c.edi);  // 005D6AEB mov [esp+0x18], edi
    W32(c.esp + 0x1Cu, c.edi);  // 005D6AEF mov [esp+0x1C], edi
    W32(c.esp + 0x20u, c.edi);  // 005D6AF3 mov [esp+0x20], edi
    Push(c, 0x80B750u);  // 005D6AF7 push 0x80B750
    c.ecx = c.esp + 0x10u;  // 005D6AFC lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, 0x6u);  // 005D6B00 mov dword ptr [esp+0x30], 0x06
    CallAt(c, 0x0011EB50, 0x005D6B0D);  // 005D6B08 call 0x0011EB50
    Push(c, c.edi);  // 005D6B0D push edi
    c.edx = c.esp + 0x1Cu;  // 005D6B0E lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005D6B12 push edx
    c.eax = 0x2D36ED4Eu;  // 005D6B13 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 005D6B18 push eax
    c.eax = c.esp + 0x18u;  // 005D6B19 lea eax, [esp+0x18]
    Push(c, c.eax);  // 005D6B1D push eax
    W8(c.esp + 0x3Cu, uint8_t(0x7u));  // 005D6B1E mov byte ptr [esp+0x3C], 0x07
    CallAt(c, 0x0011F5D0, 0x005D6B28);  // 005D6B23 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005D6B28 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 005D6B2B lea ecx, [esp+0x0C]
    W8(c.esp + 0x2Cu, uint8_t(0x6u));  // 005D6B2F mov byte ptr [esp+0x2C], 0x06
    CallAt(c, 0x0011D640, 0x005D6B39);  // 005D6B34 call 0x0011D640
    c.ecx = R32(c.esp + 0x20u);  // 005D6B39 mov ecx, [esp+0x20]
    c.eax = 0u;  // 005D6B3D xor eax, eax
    c.esi = 0u;  // 005D6B3F xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.edi)) ? 1u : 0u);  // 005D6B43 setnle al
    if (c.eax == c.edi) goto loc_005D6B91;  // 005D6B48 jz 0x005D6B91
    c.ebx = c.ebx;  // 005D6B4A lea ebx, [ebx]
loc_005D6B50:
    if (c.esi < c.ecx) {  // 005D6B52 jnb 0x005D6B5D
        c.ecx = R32(c.esp + 0x18u);  // 005D6B54 mov ecx, [esp+0x18]
        c.eax = c.ecx + c.esi * 4;  // 005D6B58 lea eax, [ecx+esi*4]
        goto loc_005D6B75;  // 005D6B5B jmp 0x005D6B75
    }
    c.eax = c.esi + 0x1u;  // 005D6B5D lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 005D6B60 lea edx, [eax+0x03]
    Push(c, c.edx);  // 005D6B63 push edx
    Push(c, c.eax);  // 005D6B64 push eax
    c.ecx = c.esp + 0x20u;  // 005D6B65 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x005D6B6E);  // 005D6B69 call 0x00015A90
    c.eax = R32(c.esp + 0x18u);  // 005D6B6E mov eax, [esp+0x18]
    c.eax = c.eax + c.esi * 4;  // 005D6B72 lea eax, [eax+esi*4]
loc_005D6B75:
    c.eax = R32(c.eax);  // 005D6B75 mov eax, [eax]
    Push(c, c.eax);  // 005D6B77 push eax
    CallAt(c, R32(0x922540u), 0x005D6B7E);  // 005D6B78 call [0x00922540]
    c.ecx = R32(c.esp + 0x24u);  // 005D6B7E mov ecx, [esp+0x24]
    c.esp = c.esp + 0x4u;  // 005D6B82 add esp, 0x04
    c.esi = c.esi + 1u;  // 005D6B85 inc esi
    c.eax = 0u;  // 005D6B86 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 005D6B8A setl al
    if (c.eax != c.edi) goto loc_005D6B50;  // 005D6B8F jnz 0x005D6B50
loc_005D6B91:
    c.eax = R32(0x921EBCu);  // 005D6B91 mov eax, [0x00921EBC]
    if (c.eax != c.edi) {  // 005D6B98 jz 0x005D6B9F
        c.eax = c.eax + 0x4u;  // 005D6B9A add eax, 0x04
        goto loc_005D6BA1;  // 005D6B9D jmp 0x005D6BA1
    }
    c.eax = 0u;  // 005D6B9F xor eax, eax
loc_005D6BA1:
    c.esi = R32(c.eax);  // 005D6BA1 mov esi, [eax]
    Push(c, 0xCu);  // 005D6BA3 push 0x0C
    CallAt(c, R32(0x922928u), 0x005D6BAB);  // 005D6BA5 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005D6BAB add esp, 0x04
    if (c.eax != c.edi) {  // 005D6BB0 jz 0x005D6BC4
        W32(c.eax, 0x7F5BA0u);  // 005D6BB2 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5BE1F0u);  // 005D6BB8 mov dword ptr [eax+0x04], 0x5BE1F0
        W32(c.eax + 0x8u, c.esi);  // 005D6BBF mov [eax+0x08], esi
        goto loc_005D6BC6;  // 005D6BC2 jmp 0x005D6BC6
    }
    c.eax = 0u;  // 005D6BC4 xor eax, eax
loc_005D6BC6:
    Push(c, c.edi);  // 005D6BC6 push edi
    Push(c, c.eax);  // 005D6BC7 push eax
    Push(c, c.esi);  // 005D6BC8 push esi
    Push(c, c.edi);  // 005D6BC9 push edi
    Push(c, c.edi);  // 005D6BCA push edi
    Push(c, c.edi);  // 005D6BCB push edi
    CallAt(c, R32(0x92216Cu), 0x005D6BD2);  // 005D6BCC call [0x0092216C]
    c.eax = R32(c.esp + 0x30u);  // 005D6BD2 mov eax, [esp+0x30]
    c.esp = c.esp + 0x18u;  // 005D6BD6 add esp, 0x18
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 005D6BDB mov dword ptr [esp+0x2C], 0xFFFFFFFF
    if (ua != ub) {  // 005D6BE3 jz 0x005D6BEE
        Push(c, c.eax);  // 005D6BE5 push eax
        CallAt(c, 0x002F5E10, 0x005D6BEB);  // 005D6BE6 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005D6BEB add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x24u);  // 005D6BEE mov ecx, [esp+0x24]
    c.edi = Pop(c);  // 005D6BF2 pop edi
    c.esi = Pop(c);  // 005D6BF3 pop esi
    W32(c.fs_base, c.ecx);  // 005D6BF4 mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 005D6BFB pop ebp
    c.esp = c.esp + 0x24u;  // 005D6BFC add esp, 0x24
    return Ret(c);  // 005D6BFF ret
}

// BroLvl_gela_Event4SmokePosCheck_WaitTill_5DADF0 (005DADF0): the texts trig_evnt04_smoke_pos_check, trig_evnt04_smoke, GEL_E04L04_BLO_MachineGun, GEL_E04L05_HAW_BrooklynPo, SQD_BLO_AVD_06_YouGotItMa, targetname, nod_event04_smoke_toss, pos_event04_smoke; calls ScriptString_FromText, BroLvl_gela_AnimGuysCall, BroLvl_gela_WaitTriggerOff, ScriptString_Release, Scr_WaitTill, BroLvl_gela_ObjectiveThread, Scr_WaitTillTimeout, Scr_Wait; the script interface's 0x92220C, 0x92255C, 0x9221CC, 0x922688, 0x9221C4, 0x922B20, 0x922928, 0x92216C, 0x92268C; an SEH frame
void BroLvl_gela_Event4SmokePosCheck_WaitTill_5DADF0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005DADF0 push 0xFFFFFFFF
    Push(c, 0x350F1Au);  // 005DADF2 push 0x350F1A
    c.eax = R32(c.fs_base);  // 005DADF7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005DADFD push eax
    W32(c.fs_base, c.esp);  // 005DADFE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 005DAE05 sub esp, 0x18
    Push(c, c.ebx);  // 005DAE08 push ebx
    Push(c, c.ebp);  // 005DAE09 push ebp
    Push(c, c.esi);  // 005DAE0A push esi
    Push(c, c.edi);  // 005DAE0B push edi
    Push(c, c.ecx);  // 005DAE0C push ecx
    c.ecx = c.esp;  // 005DAE0D mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005DAE0F mov [esp+0x1C], esp
    Push(c, 0x80BF88u);  // 005DAE13 push 0x80BF88
    CallAt(c, 0x0011EB50, 0x005DAE1D);  // 005DAE18 call 0x0011EB50
    CallAt(c, 0x005D5570, 0x005DAE22);  // 005DAE1D call 0x005D5570
    c.ecx = c.esp;  // 005DAE22 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 005DAE24 mov [esp+0x18], esp
    Push(c, 0x80BF74u);  // 005DAE28 push 0x80BF74
    CallAt(c, 0x0011EB50, 0x005DAE32);  // 005DAE2D call 0x0011EB50
    CallAt(c, 0x005BD600, 0x005DAE37);  // 005DAE32 call 0x005BD600
    c.esp = c.esp + 0x4u;  // 005DAE37 add esp, 0x04
    Push(c, 0x80BF58u);  // 005DAE3A push 0x80BF58
    c.ecx = c.esp + 0x14u;  // 005DAE3F lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005DAE48);  // 005DAE43 call 0x0011EB50
    c.eax = R32(0x921EBCu);  // 005DAE48 mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x848u);  // 005DAE4D mov eax, [eax+0x848]
    c.edi = 0u;  // 005DAE53 xor edi, edi
    Push(c, c.edi);  // 005DAE55 push edi
    Push(c, 0x9BCFE79Fu);  // 005DAE56 push 0x9BCFE79F
    c.ecx = c.esp + 0x18u;  // 005DAE5B lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005DAE5F push ecx
    Push(c, c.eax);  // 005DAE60 push eax
    W32(c.esp + 0x40u, c.edi);  // 005DAE61 mov [esp+0x40], edi
    CallAt(c, R32(0x92220Cu), 0x005DAE6B);  // 005DAE65 call [0x0092220C]
    c.esi = c.esi | 0xFFFFFFFFu;  // 005DAE6B or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 005DAE6E add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005DAE71 lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, c.esi);  // 005DAE75 mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x005DAE7E);  // 005DAE79 call 0x0011D640
    c.edx = R32(0x921EBCu);  // 005DAE7E mov edx, [0x00921EBC]
    c.eax = 0x9BCFE79Fu;  // 005DAE84 mov eax, 0x9BCFE79F
    Push(c, c.eax);  // 005DAE89 push eax
    Push(c, c.ecx);  // 005DAE8A push ecx
    c.ecx = R32(c.edx + 0x848u);  // 005DAE8B mov ecx, [edx+0x848]
    c.eax = c.esp;  // 005DAE91 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005DAE93 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 005DAE97 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005DAE9E);  // 005DAE99 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005DAE9E add esp, 0x08
    Push(c, 0x80BF3Cu);  // 005DAEA1 push 0x80BF3C
    c.ecx = c.esp + 0x14u;  // 005DAEA6 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005DAEAF);  // 005DAEAA call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005DAEAF mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x864u);  // 005DAEB5 mov eax, [edx+0x864]
    Push(c, c.edi);  // 005DAEBB push edi
    Push(c, 0x9BCFE79Fu);  // 005DAEBC push 0x9BCFE79F
    c.ecx = c.esp + 0x18u;  // 005DAEC1 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005DAEC5 push ecx
    Push(c, c.eax);  // 005DAEC6 push eax
    W32(c.esp + 0x40u, 0x1u);  // 005DAEC7 mov dword ptr [esp+0x40], 0x01
    CallAt(c, R32(0x92220Cu), 0x005DAED5);  // 005DAECF call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005DAED5 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005DAED8 lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, c.esi);  // 005DAEDC mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x005DAEE5);  // 005DAEE0 call 0x0011D640
    c.edx = R32(0x921EBCu);  // 005DAEE5 mov edx, [0x00921EBC]
    c.eax = 0x9BCFE79Fu;  // 005DAEEB mov eax, 0x9BCFE79F
    Push(c, c.eax);  // 005DAEF0 push eax
    Push(c, c.ecx);  // 005DAEF1 push ecx
    c.ecx = R32(c.edx + 0x864u);  // 005DAEF2 mov ecx, [edx+0x864]
    c.eax = c.esp;  // 005DAEF8 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005DAEFA mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 005DAEFE mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005DAF05);  // 005DAF00 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005DAF05 add esp, 0x08
    Push(c, 0x80BF20u);  // 005DAF08 push 0x80BF20
    c.ecx = c.esp + 0x14u;  // 005DAF0D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005DAF16);  // 005DAF11 call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005DAF16 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x848u);  // 005DAF1C mov eax, [edx+0x848]
    Push(c, c.edi);  // 005DAF22 push edi
    W32(c.esp + 0x34u, 0x2u);  // 005DAF23 mov dword ptr [esp+0x34], 0x02
    Push(c, 0x9BCFE79Fu);  // 005DAF2B push 0x9BCFE79F
    c.ecx = c.esp + 0x18u;  // 005DAF30 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005DAF34 push ecx
    Push(c, c.eax);  // 005DAF35 push eax
    CallAt(c, R32(0x92220Cu), 0x005DAF3C);  // 005DAF36 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005DAF3C add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005DAF3F lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, c.esi);  // 005DAF43 mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x005DAF4C);  // 005DAF47 call 0x0011D640
    c.edx = R32(0x921EBCu);  // 005DAF4C mov edx, [0x00921EBC]
    c.eax = 0x9BCFE79Fu;  // 005DAF52 mov eax, 0x9BCFE79F
    Push(c, c.eax);  // 005DAF57 push eax
    Push(c, c.ecx);  // 005DAF58 push ecx
    c.ecx = R32(c.edx + 0x848u);  // 005DAF59 mov ecx, [edx+0x848]
    c.eax = c.esp;  // 005DAF5F mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005DAF61 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 005DAF65 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005DAF6C);  // 005DAF67 call 0x0011E570
    c.eax = R32(0x921EBCu);  // 005DAF6C mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005DAF71 add esp, 0x08
    if (c.eax != c.edi) {  // 005DAF76 jz 0x005DAF7D
        c.ecx = c.eax + 0x4u;  // 005DAF78 lea ecx, [eax+0x04]
        goto loc_005DAF7F;  // 005DAF7B jmp 0x005DAF7F
    }
    c.ecx = 0u;  // 005DAF7D xor ecx, ecx
loc_005DAF7F:
    Push(c, c.ecx);  // 005DAF7F push ecx
    c.eax = c.esp;  // 005DAF80 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005DAF82 mov [esp+0x18], esp
    W32(c.eax, 0x7u);  // 005DAF86 mov dword ptr [eax], 0x07
    c.edx = R32(c.ecx);  // 005DAF8C mov edx, [ecx]
    Push(c, c.ecx);  // 005DAF8E push ecx
    c.eax = c.esp;  // 005DAF8F mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005DAF91 mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 005DAF95 mov [eax], edx
    CallAt(c, 0x005BCA20, 0x005DAF9C);  // 005DAF97 call 0x005BCA20
    c.eax = R32(0x921EBCu);  // 005DAF9C mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x848u);  // 005DAFA1 mov eax, [eax+0x848]
    Push(c, c.edi);  // 005DAFA7 push edi
    Push(c, c.eax);  // 005DAFA8 push eax
    CallAt(c, R32(0x92255Cu), 0x005DAFAF);  // 005DAFA9 call [0x0092255C]
    c.esp = c.esp + 0x10u;  // 005DAFAF add esp, 0x10
    Push(c, 0x82DDA8u);  // 005DAFB2 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 005DAFB7 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005DAFC0);  // 005DAFBB call 0x0011EB50
    c.ebx = 0x3u;  // 005DAFC0 mov ebx, 0x03
    Push(c, 0x80BF08u);  // 005DAFC5 push 0x80BF08
    c.ecx = c.esp + 0x14u;  // 005DAFCA lea ecx, [esp+0x14]
    W32(c.esp + 0x34u, c.ebx);  // 005DAFCE mov [esp+0x34], ebx
    CallAt(c, 0x0011EB50, 0x005DAFD7);  // 005DAFD2 call 0x0011EB50
    Push(c, c.edi);  // 005DAFD7 push edi
    Push(c, c.edi);  // 005DAFD8 push edi
    c.ecx = c.esp + 0x1Cu;  // 005DAFD9 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005DAFDD push ecx
    c.edx = c.esp + 0x1Cu;  // 005DAFDE lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005DAFE2 push edx
    W8(c.esp + 0x40u, uint8_t(0x4u));  // 005DAFE3 mov byte ptr [esp+0x40], 0x04
    CallAt(c, R32(0x9221CCu), 0x005DAFEE);  // 005DAFE8 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 005DAFEE add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x18u, c.eax);  // 005DAFF3 mov [esp+0x18], eax
    if (ua == ub) {  // 005DAFF7 jnz 0x005DAFFD
        W32(c.esp + 0x18u, c.edi);  // 005DAFF9 mov [esp+0x18], edi
    }
    c.ecx = c.esp + 0x10u;  // 005DAFFD lea ecx, [esp+0x10]
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 005DB001 mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x005DB00A);  // 005DB005 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 005DB00A lea ecx, [esp+0x14]
    W32(c.esp + 0x30u, c.esi);  // 005DB00E mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x005DB017);  // 005DB012 call 0x0011D640
    c.eax = R32(0x921EBCu);  // 005DB017 mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x848u);  // 005DB01C mov eax, [eax+0x848]
    c.ecx = c.esp + 0x18u;  // 005DB022 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005DB026 push ecx
    Push(c, c.eax);  // 005DB027 push eax
    CallAt(c, R32(0x922688u), 0x005DB02E);  // 005DB028 call [0x00922688]
    c.edx = R32(0x921EBCu);  // 005DB02E mov edx, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005DB034 add esp, 0x08
    c.eax = 0x32304Cu;  // 005DB037 mov eax, 0x32304C
    Push(c, 0x41200000u);  // 005DB03C push 0x41200000
    Push(c, c.eax);  // 005DB041 push eax
    Push(c, c.ecx);  // 005DB042 push ecx
    c.ecx = R32(c.edx + 0x848u);  // 005DB043 mov ecx, [edx+0x848]
    c.eax = c.esp;  // 005DB049 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 005DB04B mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 005DB04F mov [eax], ecx
    CallAt(c, 0x0011E5E0, 0x005DB056);  // 005DB051 call 0x0011E5E0
    Push(c, 0x3FC00000u);  // 005DB056 push 0x3FC00000
    CallAt(c, 0x0011E4F0, 0x005DB060);  // 005DB05B call 0x0011E4F0
    c.esp = c.esp + 0x10u;  // 005DB060 add esp, 0x10
    Push(c, 0x80AD88u);  // 005DB063 push 0x80AD88
    c.ecx = c.esp + 0x18u;  // 005DB068 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005DB071);  // 005DB06C call 0x0011EB50
    Push(c, c.edi);  // 005DB071 push edi
    Push(c, c.edi);  // 005DB072 push edi
    Push(c, c.edi);  // 005DB073 push edi
    c.edx = c.esp + 0x20u;  // 005DB074 lea edx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 005DB078 push 0xD786B4C
    Push(c, c.edx);  // 005DB07D push edx
    W32(c.esp + 0x44u, 0x5u);  // 005DB07E mov dword ptr [esp+0x44], 0x05
    CallAt(c, R32(0x9221C4u), 0x005DB08C);  // 005DB086 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005DB08C add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 005DB08F lea ecx, [esp+0x14]
    c.edi = c.eax;  // 005DB093 mov edi, eax
    W32(c.esp + 0x30u, c.esi);  // 005DB095 mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x005DB09E);  // 005DB099 call 0x0011D640
    c.eax = c.esp + 0x1Cu;  // 005DB09E lea eax, [esp+0x1C]
    Push(c, c.edi);  // 005DB0A2 push edi
    Push(c, c.eax);  // 005DB0A3 push eax
    CallAt(c, R32(0x922B20u), 0x005DB0AA);  // 005DB0A4 call [0x00922B20]
    c.ecx = R32(0x921EBCu);  // 005DB0AA mov ecx, [0x00921EBC]
    c.edi = R32(c.eax);  // 005DB0B0 mov edi, [eax]
    c.ebx = R32(c.eax + 0x4u);  // 005DB0B2 mov ebx, [eax+0x04]
    c.ebp = R32(c.eax + 0x8u);  // 005DB0B5 mov ebp, [eax+0x08]
    c.esi = R32(c.ecx + 0x848u);  // 005DB0B8 mov esi, [ecx+0x848]
    Push(c, 0x18u);  // 005DB0BE push 0x18
    CallAt(c, R32(0x922928u), 0x005DB0C6);  // 005DB0C0 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 005DB0C6 add esp, 0x0C
    if (c.eax != 0) {  // 005DB0CB jz 0x005DB0EA
        c.edx = c.eax + 0xCu;  // 005DB0CD lea edx, [eax+0x0C]
        W32(c.eax, 0x7F49E0u);  // 005DB0D0 mov dword ptr [eax], 0x7F49E0
        W32(c.eax + 0x4u, 0x148C90u);  // 005DB0D6 mov dword ptr [eax+0x04], 0x148C90
        W32(c.eax + 0x8u, c.esi);  // 005DB0DD mov [eax+0x08], esi
        W32(c.edx, c.edi);  // 005DB0E0 mov [edx], edi
        W32(c.edx + 0x4u, c.ebx);  // 005DB0E2 mov [edx+0x04], ebx
        W32(c.edx + 0x8u, c.ebp);  // 005DB0E5 mov [edx+0x08], ebp
        goto loc_005DB0EC;  // 005DB0E8 jmp 0x005DB0EC
    }
    c.eax = 0u;  // 005DB0EA xor eax, eax
loc_005DB0EC:
    Push(c, 0x0u);  // 005DB0EC push 0x00
    Push(c, c.eax);  // 005DB0EE push eax
    Push(c, c.esi);  // 005DB0EF push esi
    Push(c, 0x0u);  // 005DB0F0 push 0x00
    Push(c, 0x0u);  // 005DB0F2 push 0x00
    Push(c, 0x0u);  // 005DB0F4 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005DB0FC);  // 005DB0F6 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005DB0FC add esp, 0x18
    c.eax = 0x3D8CF578u;  // 005DB0FF mov eax, 0x3D8CF578
    Push(c, c.eax);  // 005DB104 push eax
    Push(c, c.ecx);  // 005DB105 push ecx
    c.ecx = R32(0x921EBCu);  // 005DB106 mov ecx, [0x00921EBC]
    c.edx = R32(c.ecx + 0x848u);  // 005DB10C mov edx, [ecx+0x848]
    c.eax = c.esp;  // 005DB112 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005DB114 mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 005DB118 mov [eax], edx
    CallAt(c, 0x0011E570, 0x005DB11F);  // 005DB11A call 0x0011E570
    Push(c, 0x3E800000u);  // 005DB11F push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x005DB129);  // 005DB124 call 0x0011E4F0
    c.eax = R32(0x921EBCu);  // 005DB129 mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x7F8u);  // 005DB12E mov ecx, [eax+0x7F8]
    c.edx = R32(c.eax + 0x848u);  // 005DB134 mov edx, [eax+0x848]
    Push(c, c.ecx);  // 005DB13A push ecx
    Push(c, c.edx);  // 005DB13B push edx
    CallAt(c, R32(0x92268Cu), 0x005DB142);  // 005DB13C call [0x0092268C]
    c.eax = R32(0x921EBCu);  // 005DB142 mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x848u);  // 005DB147 mov ecx, [eax+0x848]
    Push(c, 0x1u);  // 005DB14D push 0x01
    Push(c, c.ecx);  // 005DB14F push ecx
    CallAt(c, R32(0x92255Cu), 0x005DB156);  // 005DB150 call [0x0092255C]
    c.eax = R32(0x921EBCu);  // 005DB156 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x1Cu;  // 005DB15B add esp, 0x1C
    if (c.eax != 0) {  // 005DB160 jz 0x005DB167
        c.eax = c.eax + 0x4u;  // 005DB162 add eax, 0x04
        goto loc_005DB169;  // 005DB165 jmp 0x005DB169
    }
    c.eax = 0u;  // 005DB167 xor eax, eax
loc_005DB169:
    c.esi = R32(c.eax);  // 005DB169 mov esi, [eax]
    Push(c, 0xCu);  // 005DB16B push 0x0C
    CallAt(c, R32(0x922928u), 0x005DB173);  // 005DB16D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005DB173 add esp, 0x04
    if (c.eax != 0) {  // 005DB178 jz 0x005DB18C
        W32(c.eax, 0x7F5BA0u);  // 005DB17A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5BFCB0u);  // 005DB180 mov dword ptr [eax+0x04], 0x5BFCB0
        W32(c.eax + 0x8u, c.esi);  // 005DB187 mov [eax+0x08], esi
        goto loc_005DB18E;  // 005DB18A jmp 0x005DB18E
    }
    c.eax = 0u;  // 005DB18C xor eax, eax
loc_005DB18E:
    Push(c, 0x0u);  // 005DB18E push 0x00
    Push(c, c.eax);  // 005DB190 push eax
    Push(c, c.esi);  // 005DB191 push esi
    Push(c, 0x0u);  // 005DB192 push 0x00
    Push(c, 0x0u);  // 005DB194 push 0x00
    Push(c, 0x0u);  // 005DB196 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005DB19E);  // 005DB198 call [0x0092216C]
    c.ecx = R32(c.esp + 0x40u);  // 005DB19E mov ecx, [esp+0x40]
    c.esp = c.esp + 0x18u;  // 005DB1A2 add esp, 0x18
    c.edi = Pop(c);  // 005DB1A5 pop edi
    c.esi = Pop(c);  // 005DB1A6 pop esi
    c.ebp = Pop(c);  // 005DB1A7 pop ebp
    W32(c.fs_base, c.ecx);  // 005DB1A8 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005DB1AF pop ebx
    c.esp = c.esp + 0x24u;  // 005DB1B0 add esp, 0x24
    return Ret(c);  // 005DB1B3 ret
}

// BroLvl_gela_CheckpointBeachLanding_WaitFramesLoop_5DDD80 (005DDD80): the texts r_zfar, gela_zone02, gela_dyn_vehicles1, pos_checkpoint_beach_landing, 200, rutherford, Pvt. Rutherford, Saunders, Blackburn; calls ScriptString_FromText, BroLvl_gela_FindZoneAndWait_WaitOnObject_5BD800, ScriptString_Release, BroLvl_gela_PositionArray, Scr_WaitFrames, BroLvl_gela_SetFriendlyChain, DynArray_Resize, ScriptString_Copy, BroLvl_gela_Event00VehicleEndNodes_RunOn_5D6620, BroLvl_gela_Event3MgHideTrigger_5C9AF0, BroLvl_gela_Event3MgHideTrigger_5C9DA0; the script interface's 0x9222E8, 0x9221C4, 0x922520, 0x922D2C, 0x92268C, 0x922928, 0x92216C, 0x922D14; a loop; an SEH frame
void BroLvl_gela_CheckpointBeachLanding_WaitFramesLoop_5DDD80(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005DDD80 push 0xFFFFFFFF
    Push(c, 0x35125Cu);  // 005DDD82 push 0x35125C
    c.eax = R32(c.fs_base);  // 005DDD87 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005DDD8D push eax
    W32(c.fs_base, c.esp);  // 005DDD8E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 005DDD95 sub esp, 0x0C
    Push(c, c.ebx);  // 005DDD98 push ebx
    Push(c, c.ebp);  // 005DDD99 push ebp
    Push(c, c.esi);  // 005DDD9A push esi
    Push(c, c.edi);  // 005DDD9B push edi
    Push(c, 0x3A98u);  // 005DDD9C push 0x3A98
    Push(c, 0x83C34Cu);  // 005DDDA1 push 0x83C34C
    CallAt(c, R32(0x9222E8u), 0x005DDDAC);  // 005DDDA6 call [0x009222E8]
    c.esp = c.esp + 0x4u;  // 005DDDAC add esp, 0x04
    c.ecx = c.esp;  // 005DDDAF mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005DDDB1 mov [esp+0x1C], esp
    Push(c, 0x80B920u);  // 005DDDB5 push 0x80B920
    CallAt(c, 0x0011EB50, 0x005DDDBF);  // 005DDDBA call 0x0011EB50
    CallAt(c, 0x005BD800, 0x005DDDC4);  // 005DDDBF call 0x005BD800
    c.ecx = c.esp;  // 005DDDC4 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005DDDC6 mov [esp+0x1C], esp
    Push(c, 0x808F48u);  // 005DDDCA push 0x808F48
    CallAt(c, 0x0011EB50, 0x005DDDD4);  // 005DDDCF call 0x0011EB50
    CallAt(c, 0x005BD800, 0x005DDDD9);  // 005DDDD4 call 0x005BD800
    c.esp = c.esp + 0x4u;  // 005DDDD9 add esp, 0x04
    Push(c, 0x80C360u);  // 005DDDDC push 0x80C360
    c.ecx = c.esp + 0x14u;  // 005DDDE1 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005DDDEA);  // 005DDDE5 call 0x0011EB50
    Push(c, 0x0u);  // 005DDDEA push 0x00
    Push(c, 0x0u);  // 005DDDEC push 0x00
    Push(c, 0x0u);  // 005DDDEE push 0x00
    c.eax = c.esp + 0x1Cu;  // 005DDDF0 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005DDDF4 push 0xD786B4C
    Push(c, c.eax);  // 005DDDF9 push eax
    W32(c.esp + 0x38u, 0x0u);  // 005DDDFA mov dword ptr [esp+0x38], 0x00
    CallAt(c, R32(0x9221C4u), 0x005DDE08);  // 005DDE02 call [0x009221C4]
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 005DDE08 or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 005DDE0B add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005DDE0E lea ecx, [esp+0x10]
    c.esi = c.eax;  // 005DDE12 mov esi, eax
    W32(c.esp + 0x24u, c.ebp);  // 005DDE14 mov [esp+0x24], ebp
    CallAt(c, 0x0011D640, 0x005DDE1D);  // 005DDE18 call 0x0011D640
    LoadSS(c, 0, R32(0x922EACu));  // 005DDE1D movss xmm0, dword ptr [0x00922EAC]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 005DDE25 movss [esp+0x10], xmm0
    c.ecx = R32(c.esp + 0x10u);  // 005DDE2B mov ecx, [esp+0x10]
    Push(c, c.ecx);  // 005DDE2F push ecx
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 005DDE30 movss [esp+0x18], xmm0
    c.edx = R32(c.esp + 0x18u);  // 005DDE36 mov edx, [esp+0x18]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 005DDE3A movss [esp+0x1C], xmm0
    c.eax = R32(c.esp + 0x1Cu);  // 005DDE40 mov eax, [esp+0x1C]
    Push(c, c.edx);  // 005DDE44 push edx
    Push(c, c.eax);  // 005DDE45 push eax
    Push(c, c.ecx);  // 005DDE46 push ecx
    c.eax = c.esp;  // 005DDE47 mov eax, esp
    W32(c.eax, c.esi);  // 005DDE49 mov [eax], esi
    CallAt(c, 0x005C7440, 0x005DDE50);  // 005DDE4B call 0x005C7440
    Push(c, 0x0u);  // 005DDE50 push 0x00
    CallAt(c, 0x0011E540, 0x005DDE57);  // 005DDE52 call 0x0011E540
    c.esp = c.esp + 0x10u;  // 005DDE57 add esp, 0x10
    c.ecx = c.esp;  // 005DDE5A mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005DDE5C mov [esp+0x1C], esp
    Push(c, 0x990B00u);  // 005DDE60 push 0x990B00
    CallAt(c, 0x0011EB50, 0x005DDE6A);  // 005DDE65 call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005DDE6F);  // 005DDE6A call 0x005BD570
    c.esp = c.esp + 0x4u;  // 005DDE6F add esp, 0x04
    Push(c, 0x80C354u);  // 005DDE72 push 0x80C354
    c.ecx = c.esp + 0x14u;  // 005DDE77 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005DDE80);  // 005DDE7B call 0x0011EB50
    Push(c, 0x0u);  // 005DDE80 push 0x00
    Push(c, 0x0u);  // 005DDE82 push 0x00
    Push(c, 0x0u);  // 005DDE84 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 005DDE86 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005DDE8A push 0xD786B4C
    Push(c, c.ecx);  // 005DDE8F push ecx
    W32(c.esp + 0x38u, 0x1u);  // 005DDE90 mov dword ptr [esp+0x38], 0x01
    CallAt(c, R32(0x9221C4u), 0x005DDE9E);  // 005DDE98 call [0x009221C4]
    Push(c, 0x0u);  // 005DDE9E push 0x00
    Push(c, c.eax);  // 005DDEA0 push eax
    CallAt(c, R32(0x922520u), 0x005DDEA7);  // 005DDEA1 call [0x00922520]
    c.edx = R32(0x921EBCu);  // 005DDEA7 mov edx, [0x00921EBC]
    c.esp = c.esp + 0x1Cu;  // 005DDEAD add esp, 0x1C
    c.ecx = c.esp + 0x10u;  // 005DDEB0 lea ecx, [esp+0x10]
    W32(c.edx + 0x8A4u, c.eax);  // 005DDEB4 mov [edx+0x8A4], eax
    W32(c.esp + 0x24u, c.ebp);  // 005DDEBA mov [esp+0x24], ebp
    CallAt(c, 0x0011D640, 0x005DDEC3);  // 005DDEBE call 0x0011D640
    c.esi = R32(0x921EBCu);  // 005DDEC3 mov esi, [0x00921EBC]
    c.eax = R32(c.esi + 0x8B4u);  // 005DDEC9 mov eax, [esi+0x8B4]
    c.esi = c.esi + 0x8ACu;  // 005DDECF add esi, 0x8AC
    c.ebx = 0x4u;  // 005DDED5 mov ebx, 0x04
    if (c.eax <= c.ebx) {  // 005DDEDC jnbe 0x005DDEE9
        Push(c, 0x8u);  // 005DDEDE push 0x08
        Push(c, 0x5u);  // 005DDEE0 push 0x05
        c.ecx = c.esi;  // 005DDEE2 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005DDEE9);  // 005DDEE4 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005DDEE9 mov eax, [esi]
    c.ecx = R32(0x921EBCu);  // 005DDEEB mov ecx, [0x00921EBC]
    c.edx = R32(c.ecx + 0x8A4u);  // 005DDEF1 mov edx, [ecx+0x8A4]
    c.eax = c.eax + 0x10u;  // 005DDEF7 add eax, 0x10
    Push(c, 0x0u);  // 005DDEFA push 0x00
    W32(c.eax, c.edx);  // 005DDEFC mov [eax], edx
    CallAt(c, 0x0011E540, 0x005DDF03);  // 005DDEFE call 0x0011E540
    c.esp = c.esp + 0x4u;  // 005DDF03 add esp, 0x04
    Push(c, 0x80C344u);  // 005DDF06 push 0x80C344
    c.ecx = c.esp + 0x14u;  // 005DDF0B lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005DDF14);  // 005DDF0F call 0x0011EB50
    c.esi = R32(0x921EBCu);  // 005DDF14 mov esi, [0x00921EBC]
    Push(c, c.ecx);  // 005DDF1A push ecx
    c.eax = c.esp + 0x14u;  // 005DDF1B lea eax, [esp+0x14]
    c.ecx = c.esp;  // 005DDF1F mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005DDF21 mov [esp+0x1C], esp
    Push(c, c.eax);  // 005DDF25 push eax
    W32(c.esp + 0x2Cu, 0x2u);  // 005DDF26 mov dword ptr [esp+0x2C], 0x02
    c.esi = c.esi + 0x8A4u;  // 005DDF2E add esi, 0x8A4
    CallAt(c, 0x0011D5E0, 0x005DDF39);  // 005DDF34 call 0x0011D5E0
    c.ecx = R32(c.esi);  // 005DDF39 mov ecx, [esi]
    Push(c, c.ecx);  // 005DDF3B push ecx
    CallAt(c, R32(0x922D2Cu), 0x005DDF42);  // 005DDF3C call [0x00922D2C]
    c.esp = c.esp + 0x8u;  // 005DDF42 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 005DDF45 lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, c.ebp);  // 005DDF49 mov [esp+0x24], ebp
    CallAt(c, 0x0011D640, 0x005DDF52);  // 005DDF4D call 0x0011D640
    c.eax = R32(0x921EBCu);  // 005DDF52 mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x7F8u);  // 005DDF57 mov ecx, [eax+0x7F8]
    c.eax = R32(c.eax + 0x8A4u);  // 005DDF5D mov eax, [eax+0x8A4]
    Push(c, c.ecx);  // 005DDF63 push ecx
    Push(c, c.eax);  // 005DDF64 push eax
    CallAt(c, R32(0x92268Cu), 0x005DDF6B);  // 005DDF65 call [0x0092268C]
    c.edx = R32(0x921EBCu);  // 005DDF6B mov edx, [0x00921EBC]
    c.esi = R32(c.edx + 0x8A4u);  // 005DDF71 mov esi, [edx+0x8A4]
    Push(c, 0xCu);  // 005DDF77 push 0x0C
    CallAt(c, R32(0x922928u), 0x005DDF7F);  // 005DDF79 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 005DDF7F add esp, 0x0C
    if (c.eax != 0) {  // 005DDF84 jz 0x005DDF98
        W32(c.eax, 0x7F5BA0u);  // 005DDF86 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x1A95A0u);  // 005DDF8C mov dword ptr [eax+0x04], 0x1A95A0
        W32(c.eax + 0x8u, c.esi);  // 005DDF93 mov [eax+0x08], esi
        goto loc_005DDF9A;  // 005DDF96 jmp 0x005DDF9A
    }
    c.eax = 0u;  // 005DDF98 xor eax, eax
loc_005DDF9A:
    Push(c, 0x0u);  // 005DDF9A push 0x00
    Push(c, c.eax);  // 005DDF9C push eax
    Push(c, c.esi);  // 005DDF9D push esi
    Push(c, 0x0u);  // 005DDF9E push 0x00
    Push(c, 0x0u);  // 005DDFA0 push 0x00
    Push(c, 0x0u);  // 005DDFA2 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005DDFAA);  // 005DDFA4 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005DDFAA add esp, 0x18
    Push(c, 0x80A5C4u);  // 005DDFAD push 0x80A5C4
    c.ecx = c.esp + 0x14u;  // 005DDFB2 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005DDFBB);  // 005DDFB6 call 0x0011EB50
    Push(c, 0x0u);  // 005DDFBB push 0x00
    Push(c, 0x0u);  // 005DDFBD push 0x00
    Push(c, 0x0u);  // 005DDFBF push 0x00
    c.eax = c.esp + 0x1Cu;  // 005DDFC1 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005DDFC5 push 0xD786B4C
    Push(c, c.eax);  // 005DDFCA push eax
    W32(c.esp + 0x38u, 0x3u);  // 005DDFCB mov dword ptr [esp+0x38], 0x03
    CallAt(c, R32(0x9221C4u), 0x005DDFD9);  // 005DDFD3 call [0x009221C4]
    Push(c, 0x0u);  // 005DDFD9 push 0x00
    Push(c, c.eax);  // 005DDFDB push eax
    CallAt(c, R32(0x922520u), 0x005DDFE2);  // 005DDFDC call [0x00922520]
    c.esi = R32(0x921EBCu);  // 005DDFE2 mov esi, [0x00921EBC]
    c.esi = c.esi + 0x870u;  // 005DDFE8 add esi, 0x870
    c.edi = c.eax;  // 005DDFEE mov edi, eax
    c.eax = R32(c.esi + 0x8u);  // 005DDFF0 mov eax, [esi+0x08]
    c.esp = c.esp + 0x1Cu;  // 005DDFF3 add esp, 0x1C
    if (int32_t(c.eax) == 0) {  // 005DDFF8 jnbe 0x005DE004
        Push(c, c.ebx);  // 005DDFFA push ebx
        Push(c, 0x1u);  // 005DDFFB push 0x01
        c.ecx = c.esi;  // 005DDFFD mov ecx, esi
        CallAt(c, 0x00015A90, 0x005DE004);  // 005DDFFF call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005DE004 mov esi, [esi]
    c.ecx = c.esp + 0x10u;  // 005DE006 lea ecx, [esp+0x10]
    W32(c.esi, c.edi);  // 005DE00A mov [esi], edi
    W32(c.esp + 0x24u, c.ebp);  // 005DE00C mov [esp+0x24], ebp
    CallAt(c, 0x0011D640, 0x005DE015);  // 005DE010 call 0x0011D640
    Push(c, 0x80A5B8u);  // 005DE015 push 0x80A5B8
    c.ecx = c.esp + 0x14u;  // 005DE01A lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005DE023);  // 005DE01E call 0x0011EB50
    Push(c, 0x0u);  // 005DE023 push 0x00
    Push(c, 0x0u);  // 005DE025 push 0x00
    Push(c, 0x0u);  // 005DE027 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 005DE029 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005DE02D push 0xD786B4C
    Push(c, c.ecx);  // 005DE032 push ecx
    W32(c.esp + 0x38u, c.ebx);  // 005DE033 mov [esp+0x38], ebx
    CallAt(c, R32(0x9221C4u), 0x005DE03D);  // 005DE037 call [0x009221C4]
    Push(c, 0x0u);  // 005DE03D push 0x00
    Push(c, c.eax);  // 005DE03F push eax
    CallAt(c, R32(0x922520u), 0x005DE046);  // 005DE040 call [0x00922520]
    c.esi = R32(0x921EBCu);  // 005DE046 mov esi, [0x00921EBC]
    c.esi = c.esi + 0x870u;  // 005DE04C add esi, 0x870
    c.edi = c.eax;  // 005DE052 mov edi, eax
    c.eax = R32(c.esi + 0x8u);  // 005DE054 mov eax, [esi+0x08]
    c.esp = c.esp + 0x1Cu;  // 005DE057 add esp, 0x1C
    if (c.eax <= 0x1u) {  // 005DE05D jnbe 0x005DE06A
        Push(c, 0x5u);  // 005DE05F push 0x05
        Push(c, 0x2u);  // 005DE061 push 0x02
        c.ecx = c.esi;  // 005DE063 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005DE06A);  // 005DE065 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005DE06A mov esi, [esi]
    c.esi = c.esi + c.ebx;  // 005DE06C add esi, ebx
    c.ecx = c.esp + 0x10u;  // 005DE06E lea ecx, [esp+0x10]
    W32(c.esi, c.edi);  // 005DE072 mov [esi], edi
    W32(c.esp + 0x24u, c.ebp);  // 005DE074 mov [esp+0x24], ebp
    CallAt(c, 0x0011D640, 0x005DE07D);  // 005DE078 call 0x0011D640
    Push(c, 0x0u);  // 005DE07D push 0x00
    CallAt(c, 0x0011E540, 0x005DE084);  // 005DE07F call 0x0011E540
    c.eax = R32(0x921EBCu);  // 005DE084 mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x878u);  // 005DE089 mov ecx, [eax+0x878]
    c.esp = c.esp + 0x4u;  // 005DE08F add esp, 0x04
    if (int32_t(c.ecx) <= 0) goto loc_005DE149;  // 005DE094 jle 0x005DE149
    c.ebp = 0u;  // 005DE09A xor ebp, ebp
    c.edi = 0x1u;  // 005DE09C mov edi, 0x01
loc_005DE0A1:
    c.esi = c.eax + 0x870u;  // 005DE0A1 lea esi, [eax+0x870]
    c.eax = R32(c.esi + 0x8u);  // 005DE0A7 mov eax, [esi+0x08]
    c.ebx = c.edi - 0x1u;  // 005DE0AA lea ebx, [edi-0x01]
    if (c.ebx >= c.eax) {  // 005DE0AF jb 0x005DE0BD
        c.edx = c.edi + 0x3u;  // 005DE0B1 lea edx, [edi+0x03]
        Push(c, c.edx);  // 005DE0B4 push edx
        Push(c, c.edi);  // 005DE0B5 push edi
        c.ecx = c.esi;  // 005DE0B6 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005DE0BD);  // 005DE0B8 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005DE0BD mov eax, [esi]
    c.esi = R32(c.eax + c.ebp * 1);  // 005DE0BF mov esi, [eax+ebp*1]
    c.eax = c.eax + c.ebp;  // 005DE0C2 add eax, ebp
    Push(c, 0xCu);  // 005DE0C4 push 0x0C
    CallAt(c, R32(0x922928u), 0x005DE0CC);  // 005DE0C6 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005DE0CC add esp, 0x04
    if (c.eax != 0) {  // 005DE0D1 jz 0x005DE0E5
        W32(c.eax, 0x7F5BA0u);  // 005DE0D3 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x1A95A0u);  // 005DE0D9 mov dword ptr [eax+0x04], 0x1A95A0
        W32(c.eax + 0x8u, c.esi);  // 005DE0E0 mov [eax+0x08], esi
        goto loc_005DE0E7;  // 005DE0E3 jmp 0x005DE0E7
    }
    c.eax = 0u;  // 005DE0E5 xor eax, eax
loc_005DE0E7:
    Push(c, 0x0u);  // 005DE0E7 push 0x00
    Push(c, c.eax);  // 005DE0E9 push eax
    Push(c, c.esi);  // 005DE0EA push esi
    Push(c, 0x0u);  // 005DE0EB push 0x00
    Push(c, 0x0u);  // 005DE0ED push 0x00
    Push(c, 0x0u);  // 005DE0EF push 0x00
    CallAt(c, R32(0x92216Cu), 0x005DE0F7);  // 005DE0F1 call [0x0092216C]
    c.esi = R32(0x921EBCu);  // 005DE0F7 mov esi, [0x00921EBC]
    c.eax = R32(c.esi + 0x878u);  // 005DE0FD mov eax, [esi+0x878]
    c.esi = c.esi + 0x870u;  // 005DE103 add esi, 0x870
    c.esp = c.esp + 0x18u;  // 005DE109 add esp, 0x18
    if (c.ebx >= c.eax) {  // 005DE10E jb 0x005DE11C
        c.eax = c.edi + 0x3u;  // 005DE110 lea eax, [edi+0x03]
        Push(c, c.eax);  // 005DE113 push eax
        Push(c, c.edi);  // 005DE114 push edi
        c.ecx = c.esi;  // 005DE115 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005DE11C);  // 005DE117 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005DE11C mov eax, [esi]
    c.ecx = R32(c.eax + c.ebp * 1);  // 005DE11E mov ecx, [eax+ebp*1]
    c.eax = c.eax + c.ebp;  // 005DE121 add eax, ebp
    Push(c, 0x1u);  // 005DE123 push 0x01
    Push(c, c.ecx);  // 005DE125 push ecx
    CallAt(c, R32(0x922D14u), 0x005DE12C);  // 005DE126 call [0x00922D14]
    c.eax = R32(0x921EBCu);  // 005DE12C mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x878u);  // 005DE131 mov ecx, [eax+0x878]
    c.esp = c.esp + 0x8u;  // 005DE137 add esp, 0x08
    c.edi = c.edi + 1u;  // 005DE13A inc edi
    c.edx = c.edi - 0x1u;  // 005DE13B lea edx, [edi-0x01]
    c.ebp = c.ebp + 0x4u;  // 005DE13E add ebp, 0x04
    if (int32_t(c.edx) < int32_t(c.ecx)) goto loc_005DE0A1;  // 005DE143 jl 0x005DE0A1
loc_005DE149:
    CallAt(c, 0x005D6620, 0x005DE14E);  // 005DE149 call 0x005D6620
    CallAt(c, 0x005C9AF0, 0x005DE153);  // 005DE14E call 0x005C9AF0
    c.eax = R32(0x921EBCu);  // 005DE153 mov eax, [0x00921EBC]
    if (c.eax != 0) {  // 005DE15A jz 0x005DE161
        c.eax = c.eax + 0x4u;  // 005DE15C add eax, 0x04
        goto loc_005DE163;  // 005DE15F jmp 0x005DE163
    }
    c.eax = 0u;  // 005DE161 xor eax, eax
loc_005DE163:
    c.esi = R32(c.eax);  // 005DE163 mov esi, [eax]
    Push(c, 0xCu);  // 005DE165 push 0x0C
    CallAt(c, R32(0x922928u), 0x005DE16D);  // 005DE167 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005DE16D add esp, 0x04
    if (c.eax != 0) {  // 005DE172 jz 0x005DE186
        W32(c.eax, 0x7F5BA0u);  // 005DE174 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5D7610u);  // 005DE17A mov dword ptr [eax+0x04], 0x5D7610
        W32(c.eax + 0x8u, c.esi);  // 005DE181 mov [eax+0x08], esi
        goto loc_005DE188;  // 005DE184 jmp 0x005DE188
    }
    c.eax = 0u;  // 005DE186 xor eax, eax
loc_005DE188:
    Push(c, 0x0u);  // 005DE188 push 0x00
    Push(c, c.eax);  // 005DE18A push eax
    Push(c, c.esi);  // 005DE18B push esi
    Push(c, 0x0u);  // 005DE18C push 0x00
    Push(c, 0x0u);  // 005DE18E push 0x00
    Push(c, 0x0u);  // 005DE190 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005DE198);  // 005DE192 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005DE198 add esp, 0x18
    CallAt(c, 0x005C9DA0, 0x005DE1A0);  // 005DE19B call 0x005C9DA0
    c.eax = R32(0x921EBCu);  // 005DE1A0 mov eax, [0x00921EBC]
    c.ecx = R32(c.esp + 0x1Cu);  // 005DE1A5 mov ecx, [esp+0x1C]
    c.edi = Pop(c);  // 005DE1A9 pop edi
    c.esi = Pop(c);  // 005DE1AA pop esi
    c.ebp = Pop(c);  // 005DE1AB pop ebp
    W8(c.eax + 0x260u, uint8_t(0x0u));  // 005DE1AC mov byte ptr [eax+0x260], 0x00
    W32(c.fs_base, c.ecx);  // 005DE1B3 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005DE1BA pop ebx
    c.esp = c.esp + 0x18u;  // 005DE1BB add esp, 0x18
    return Ret(c);  // 005DE1BE ret
}

// BroLvl_gela_Event2IgcPlayer_WaitNotify_5DEDF0 (005DEDF0): the texts script_origin, pos_evnt02_igc_player, tag_player, pos_igc_tag_player, movedone, trig_evnt02_igc_hawkins, trig_evnt02_igc_denley, trig_evnt02_igc_saunders; calls ScriptString_FromText, ScriptString_Release, ScriptString_Copy, ScrWait_NotifyName, Scr_WaitFrames, BroLvl_gela_DynArray_Resize_PtrVector_Assign_PROLOGUE_45C270, DynArray_Resize, Scr_WaitTill; the script interface's 0x922B20, 0x9222F0, 0x9221C4, 0x9224FC, 0x922794, 0x922C44, 0x922B54, 0x922820, 0x922848, 0x92284C, 0x922928, 0x92216C; an SEH frame
void BroLvl_gela_Event2IgcPlayer_WaitNotify_5DEDF0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005DEDF0 push 0xFFFFFFFF
    Push(c, 0x35131Eu);  // 005DEDF2 push 0x35131E
    c.eax = R32(c.fs_base);  // 005DEDF7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005DEDFD push eax
    W32(c.fs_base, c.esp);  // 005DEDFE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 005DEE05 sub esp, 0x20
    Push(c, c.ebx);  // 005DEE08 push ebx
    Push(c, c.esi);  // 005DEE09 push esi
    Push(c, c.edi);  // 005DEE0A push edi
    Push(c, 0x83AB88u);  // 005DEE0B push 0x83AB88
    c.ecx = c.esp + 0x10u;  // 005DEE10 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005DEE19);  // 005DEE14 call 0x0011EB50
    c.eax = R32(0x921EBCu);  // 005DEE19 mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x7F8u);  // 005DEE1E mov ecx, [eax+0x7F8]
    Push(c, c.ecx);  // 005DEE24 push ecx
    c.edx = c.esp + 0x24u;  // 005DEE25 lea edx, [esp+0x24]
    Push(c, c.edx);  // 005DEE29 push edx
    W32(c.esp + 0x3Cu, 0x0u);  // 005DEE2A mov dword ptr [esp+0x3C], 0x00
    CallAt(c, R32(0x922B20u), 0x005DEE38);  // 005DEE32 call [0x00922B20]
    c.ecx = R32(c.eax);  // 005DEE38 mov ecx, [eax]
    W32(c.esp + 0x1Cu, c.ecx);  // 005DEE3A mov [esp+0x1C], ecx
    c.edx = R32(c.eax + 0x4u);  // 005DEE3E mov edx, [eax+0x04]
    W32(c.esp + 0x20u, c.edx);  // 005DEE41 mov [esp+0x20], edx
    c.eax = R32(c.eax + 0x8u);  // 005DEE45 mov eax, [eax+0x08]
    Push(c, 0x0u);  // 005DEE48 push 0x00
    c.ecx = c.esp + 0x20u;  // 005DEE4A lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 005DEE4E push ecx
    c.edx = c.esp + 0x1Cu;  // 005DEE4F lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005DEE53 push edx
    W32(c.esp + 0x30u, c.eax);  // 005DEE54 mov [esp+0x30], eax
    CallAt(c, R32(0x9222F0u), 0x005DEE5E);  // 005DEE58 call [0x009222F0]
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 005DEE5E or ebx, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 005DEE61 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 005DEE64 lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 005DEE68 mov esi, eax
    W32(c.esp + 0x34u, c.ebx);  // 005DEE6A mov [esp+0x34], ebx
    CallAt(c, 0x0011D640, 0x005DEE73);  // 005DEE6E call 0x0011D640
    Push(c, 0x80C494u);  // 005DEE73 push 0x80C494
    c.ecx = c.esp + 0x10u;  // 005DEE78 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005DEE81);  // 005DEE7C call 0x0011EB50
    Push(c, 0x0u);  // 005DEE81 push 0x00
    Push(c, 0x0u);  // 005DEE83 push 0x00
    Push(c, 0x0u);  // 005DEE85 push 0x00
    c.eax = c.esp + 0x18u;  // 005DEE87 lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 005DEE8B push 0xD786B4C
    Push(c, c.eax);  // 005DEE90 push eax
    W32(c.esp + 0x48u, 0x1u);  // 005DEE91 mov dword ptr [esp+0x48], 0x01
    CallAt(c, R32(0x9221C4u), 0x005DEE9F);  // 005DEE99 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005DEE9F add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 005DEEA2 lea ecx, [esp+0x0C]
    c.edi = c.eax;  // 005DEEA6 mov edi, eax
    W32(c.esp + 0x34u, c.ebx);  // 005DEEA8 mov [esp+0x34], ebx
    CallAt(c, 0x0011D640, 0x005DEEB1);  // 005DEEAC call 0x0011D640
    c.ecx = R32(0x921EBCu);  // 005DEEB1 mov ecx, [0x00921EBC]
    c.eax = R32(c.ecx + 0x7F8u);  // 005DEEB7 mov eax, [ecx+0x7F8]
    Push(c, c.esi);  // 005DEEBD push esi
    Push(c, c.eax);  // 005DEEBE push eax
    CallAt(c, R32(0x9224FCu), 0x005DEEC5);  // 005DEEBF call [0x009224FC]
    c.edx = c.esp + 0x28u;  // 005DEEC5 lea edx, [esp+0x28]
    Push(c, c.edi);  // 005DEEC9 push edi
    Push(c, c.edx);  // 005DEECA push edx
    CallAt(c, R32(0x922B20u), 0x005DEED1);  // 005DEECB call [0x00922B20]
    c.ecx = R32(c.eax);  // 005DEED1 mov ecx, [eax]
    Push(c, 0x0u);  // 005DEED3 push 0x00
    W32(c.esp + 0x28u, c.ecx);  // 005DEED5 mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x4u);  // 005DEED9 mov edx, [eax+0x04]
    Push(c, 0x0u);  // 005DEEDC push 0x00
    Push(c, 0x40000000u);  // 005DEEDE push 0x40000000
    c.ecx = c.esp + 0x30u;  // 005DEEE3 lea ecx, [esp+0x30]
    W32(c.esp + 0x34u, c.edx);  // 005DEEE7 mov [esp+0x34], edx
    c.eax = R32(c.eax + 0x8u);  // 005DEEEB mov eax, [eax+0x08]
    Push(c, c.ecx);  // 005DEEEE push ecx
    Push(c, c.esi);  // 005DEEEF push esi
    W32(c.esp + 0x40u, c.eax);  // 005DEEF0 mov [esp+0x40], eax
    CallAt(c, R32(0x922794u), 0x005DEEFA);  // 005DEEF4 call [0x00922794]
    c.esp = c.esp + 0x24u;  // 005DEEFA add esp, 0x24
    Push(c, 0x838A54u);  // 005DEEFD push 0x838A54
    c.ecx = c.esp + 0x10u;  // 005DEF02 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005DEF0B);  // 005DEF06 call 0x0011EB50
    Push(c, c.ecx);  // 005DEF0B push ecx
    c.ecx = c.esp;  // 005DEF0C mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005DEF0E mov [esp+0x14], esp
    W32(c.esp + 0x38u, 0x2u);  // 005DEF12 mov dword ptr [esp+0x38], 0x02
    Push(c, c.eax);  // 005DEF1A push eax
    CallAt(c, 0x0011D5E0, 0x005DEF20);  // 005DEF1B call 0x0011D5E0
    Push(c, c.esi);  // 005DEF20 push esi
    CallAt(c, R32(0x922C44u), 0x005DEF27);  // 005DEF21 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 005DEF27 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 005DEF2A lea ecx, [esp+0x0C]
    W32(c.esp + 0x34u, c.ebx);  // 005DEF2E mov [esp+0x34], ebx
    CallAt(c, 0x0011D640, 0x005DEF37);  // 005DEF32 call 0x0011D640
    Push(c, 0x80B9A0u);  // 005DEF37 push 0x80B9A0
    c.ecx = c.esp + 0x10u;  // 005DEF3C lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005DEF45);  // 005DEF40 call 0x0011EB50
    Push(c, c.ecx);  // 005DEF45 push ecx
    c.ecx = c.esp;  // 005DEF46 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005DEF48 mov [esp+0x14], esp
    Push(c, c.eax);  // 005DEF4C push eax
    W32(c.esp + 0x3Cu, 0x3u);  // 005DEF4D mov dword ptr [esp+0x3C], 0x03
    CallAt(c, 0x0011D5E0, 0x005DEF5A);  // 005DEF55 call 0x0011D5E0
    Push(c, c.esi);  // 005DEF5A push esi
    CallAt(c, R32(0x922B54u), 0x005DEF61);  // 005DEF5B call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 005DEF61 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 005DEF64 lea ecx, [esp+0x0C]
    W32(c.esp + 0x34u, c.ebx);  // 005DEF68 mov [esp+0x34], ebx
    CallAt(c, 0x0011D640, 0x005DEF71);  // 005DEF6C call 0x0011D640
    c.edx = R32(0x921EBCu);  // 005DEF71 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x7F8u);  // 005DEF77 mov eax, [edx+0x7F8]
    Push(c, 0x0u);  // 005DEF7D push 0x00
    Push(c, c.eax);  // 005DEF7F push eax
    CallAt(c, R32(0x922820u), 0x005DEF86);  // 005DEF80 call [0x00922820]
    c.esp = c.esp + 0x8u;  // 005DEF86 add esp, 0x08
    Push(c, 0x83AC7Cu);  // 005DEF89 push 0x83AC7C
    Push(c, c.ecx);  // 005DEF8E push ecx
    c.eax = c.esp;  // 005DEF8F mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005DEF91 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 005DEF95 mov [eax], esi
    CallAt(c, 0x0011E750, 0x005DEF9C);  // 005DEF97 call 0x0011E750
    Push(c, 0x0u);  // 005DEF9C push 0x00
    CallAt(c, 0x0011E540, 0x005DEFA3);  // 005DEF9E call 0x0011E540
    Push(c, 0x1u);  // 005DEFA3 push 0x01
    CallAt(c, R32(0x922848u), 0x005DEFAB);  // 005DEFA5 call [0x00922848]
    CallAt(c, R32(0x92284Cu), 0x005DEFB1);  // 005DEFAB call [0x0092284C]
    Push(c, 0x0u);  // 005DEFB1 push 0x00
    CallAt(c, 0x0011E540, 0x005DEFB8);  // 005DEFB3 call 0x0011E540
    c.ecx = R32(0x921EBCu);  // 005DEFB8 mov ecx, [0x00921EBC]
    c.edx = R32(c.ecx + 0x864u);  // 005DEFBE mov edx, [ecx+0x864]
    c.esp = c.esp + 0x10u;  // 005DEFC4 add esp, 0x10
    W32(c.esp + 0x14u, c.esp);  // 005DEFC7 mov [esp+0x14], esp
    c.eax = c.esp;  // 005DEFCB mov eax, esp
    Push(c, c.ecx);  // 005DEFCD push ecx
    c.ecx = c.esp;  // 005DEFCE mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 005DEFD0 mov [esp+0x18], esp
    Push(c, 0x80C47Cu);  // 005DEFD4 push 0x80C47C
    W32(c.eax, c.edx);  // 005DEFD9 mov [eax], edx
    CallAt(c, 0x0011EB50, 0x005DEFE0);  // 005DEFDB call 0x0011EB50
    CallAt(c, 0x005D5740, 0x005DEFE5);  // 005DEFE0 call 0x005D5740
    c.ecx = R32(0x921EBCu);  // 005DEFE5 mov ecx, [0x00921EBC]
    c.edx = R32(c.ecx + 0x8B8u);  // 005DEFEB mov edx, [ecx+0x8B8]
    c.esp = c.esp + 0x4u;  // 005DEFF1 add esp, 0x04
    W32(c.esp + 0x14u, c.esp);  // 005DEFF4 mov [esp+0x14], esp
    c.eax = c.esp;  // 005DEFF8 mov eax, esp
    Push(c, c.ecx);  // 005DEFFA push ecx
    c.ecx = c.esp;  // 005DEFFB mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 005DEFFD mov [esp+0x18], esp
    Push(c, 0x80C464u);  // 005DF001 push 0x80C464
    W32(c.eax, c.edx);  // 005DF006 mov [eax], edx
    CallAt(c, 0x0011EB50, 0x005DF00D);  // 005DF008 call 0x0011EB50
    CallAt(c, 0x005D5740, 0x005DF012);  // 005DF00D call 0x005D5740
    c.esi = R32(0x921EBCu);  // 005DF012 mov esi, [0x00921EBC]
    c.eax = R32(c.esi + 0x878u);  // 005DF018 mov eax, [esi+0x878]
    c.esi = c.esi + 0x870u;  // 005DF01E add esi, 0x870
    c.esp = c.esp + 0x8u;  // 005DF024 add esp, 0x08
    if (int32_t(c.eax) == 0) {  // 005DF029 jnbe 0x005DF036
        Push(c, 0x4u);  // 005DF02B push 0x04
        Push(c, 0x1u);  // 005DF02D push 0x01
        c.ecx = c.esi;  // 005DF02F mov ecx, esi
        CallAt(c, 0x00015A90, 0x005DF036);  // 005DF031 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005DF036 mov esi, [esi]
    Push(c, c.ecx);  // 005DF038 push ecx
    c.ecx = R32(c.esi);  // 005DF039 mov ecx, [esi]
    W32(c.esp + 0x14u, c.esp);  // 005DF03B mov [esp+0x14], esp
    c.eax = c.esp;  // 005DF03F mov eax, esp
    Push(c, c.ecx);  // 005DF041 push ecx
    W32(c.eax, c.ecx);  // 005DF042 mov [eax], ecx
    c.ecx = c.esp;  // 005DF044 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 005DF046 mov [esp+0x18], esp
    Push(c, 0x80C448u);  // 005DF04A push 0x80C448
    CallAt(c, 0x0011EB50, 0x005DF054);  // 005DF04F call 0x0011EB50
    CallAt(c, 0x005D5740, 0x005DF059);  // 005DF054 call 0x005D5740
    Push(c, 0x0u);  // 005DF059 push 0x00
    CallAt(c, 0x0011E540, 0x005DF060);  // 005DF05B call 0x0011E540
    CallAt(c, R32(0x92284Cu), 0x005DF066);  // 005DF060 call [0x0092284C]
    Push(c, 0x0u);  // 005DF066 push 0x00
    CallAt(c, R32(0x922848u), 0x005DF06E);  // 005DF068 call [0x00922848]
    Push(c, 0x0u);  // 005DF06E push 0x00
    CallAt(c, 0x0011E540, 0x005DF075);  // 005DF070 call 0x0011E540
    c.eax = R32(0x921EBCu);  // 005DF075 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x14u;  // 005DF07A add esp, 0x14
    if (c.eax != 0) {  // 005DF07F jz 0x005DF086
        c.eax = c.eax + 0x4u;  // 005DF081 add eax, 0x04
        goto loc_005DF088;  // 005DF084 jmp 0x005DF088
    }
    c.eax = 0u;  // 005DF086 xor eax, eax
loc_005DF088:
    c.esi = R32(c.eax);  // 005DF088 mov esi, [eax]
    Push(c, 0xCu);  // 005DF08A push 0x0C
    CallAt(c, R32(0x922928u), 0x005DF092);  // 005DF08C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005DF092 add esp, 0x04
    if (c.eax != 0) {  // 005DF097 jz 0x005DF0AB
        W32(c.eax, 0x7F5BA0u);  // 005DF099 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5D7E40u);  // 005DF09F mov dword ptr [eax+0x04], 0x5D7E40
        W32(c.eax + 0x8u, c.esi);  // 005DF0A6 mov [eax+0x08], esi
        goto loc_005DF0AD;  // 005DF0A9 jmp 0x005DF0AD
    }
    c.eax = 0u;  // 005DF0AB xor eax, eax
loc_005DF0AD:
    Push(c, 0x0u);  // 005DF0AD push 0x00
    Push(c, c.eax);  // 005DF0AF push eax
    Push(c, c.esi);  // 005DF0B0 push esi
    Push(c, 0x0u);  // 005DF0B1 push 0x00
    Push(c, 0x0u);  // 005DF0B3 push 0x00
    Push(c, 0x0u);  // 005DF0B5 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005DF0BD);  // 005DF0B7 call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005DF0BD mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005DF0C2 add esp, 0x18
    if (c.eax != 0) {  // 005DF0C7 jz 0x005DF0CE
        c.eax = c.eax + 0x4u;  // 005DF0C9 add eax, 0x04
        goto loc_005DF0D0;  // 005DF0CC jmp 0x005DF0D0
    }
    c.eax = 0u;  // 005DF0CE xor eax, eax
loc_005DF0D0:
    c.esi = R32(c.eax);  // 005DF0D0 mov esi, [eax]
    Push(c, 0xCu);  // 005DF0D2 push 0x0C
    CallAt(c, R32(0x922928u), 0x005DF0DA);  // 005DF0D4 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005DF0DA add esp, 0x04
    if (c.eax != 0) {  // 005DF0DF jz 0x005DF0F3
        W32(c.eax, 0x7F5BA0u);  // 005DF0E1 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5D82B0u);  // 005DF0E7 mov dword ptr [eax+0x04], 0x5D82B0
        W32(c.eax + 0x8u, c.esi);  // 005DF0EE mov [eax+0x08], esi
        goto loc_005DF0F5;  // 005DF0F1 jmp 0x005DF0F5
    }
    c.eax = 0u;  // 005DF0F3 xor eax, eax
loc_005DF0F5:
    Push(c, 0x0u);  // 005DF0F5 push 0x00
    Push(c, c.eax);  // 005DF0F7 push eax
    Push(c, c.esi);  // 005DF0F8 push esi
    Push(c, 0x0u);  // 005DF0F9 push 0x00
    Push(c, 0x0u);  // 005DF0FB push 0x00
    Push(c, 0x0u);  // 005DF0FD push 0x00
    CallAt(c, R32(0x92216Cu), 0x005DF105);  // 005DF0FF call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005DF105 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005DF10A add esp, 0x18
    if (c.eax != 0) {  // 005DF10F jz 0x005DF116
        c.eax = c.eax + 0x4u;  // 005DF111 add eax, 0x04
        goto loc_005DF118;  // 005DF114 jmp 0x005DF118
    }
    c.eax = 0u;  // 005DF116 xor eax, eax
loc_005DF118:
    c.esi = R32(c.eax);  // 005DF118 mov esi, [eax]
    Push(c, 0xCu);  // 005DF11A push 0x0C
    CallAt(c, R32(0x922928u), 0x005DF122);  // 005DF11C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005DF122 add esp, 0x04
    if (c.eax != 0) {  // 005DF127 jz 0x005DF13B
        W32(c.eax, 0x7F5BA0u);  // 005DF129 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5CB9F0u);  // 005DF12F mov dword ptr [eax+0x04], 0x5CB9F0
        W32(c.eax + 0x8u, c.esi);  // 005DF136 mov [eax+0x08], esi
        goto loc_005DF13D;  // 005DF139 jmp 0x005DF13D
    }
    c.eax = 0u;  // 005DF13B xor eax, eax
loc_005DF13D:
    Push(c, 0x0u);  // 005DF13D push 0x00
    Push(c, c.eax);  // 005DF13F push eax
    Push(c, c.esi);  // 005DF140 push esi
    Push(c, 0x0u);  // 005DF141 push 0x00
    Push(c, 0x0u);  // 005DF143 push 0x00
    Push(c, 0x0u);  // 005DF145 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005DF14D);  // 005DF147 call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005DF14D mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005DF152 add esp, 0x18
    if (c.eax != 0) {  // 005DF157 jz 0x005DF15E
        c.eax = c.eax + 0x4u;  // 005DF159 add eax, 0x04
        goto loc_005DF160;  // 005DF15C jmp 0x005DF160
    }
    c.eax = 0u;  // 005DF15E xor eax, eax
loc_005DF160:
    c.edx = R32(c.eax);  // 005DF160 mov edx, [eax]
    c.ecx = 0x8CEA0AB4u;  // 005DF162 mov ecx, 0x8CEA0AB4
    Push(c, c.ecx);  // 005DF167 push ecx
    Push(c, c.ecx);  // 005DF168 push ecx
    c.ecx = c.esp;  // 005DF169 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 005DF16B mov [esp+0x18], esp
    W32(c.ecx, c.edx);  // 005DF16F mov [ecx], edx
    CallAt(c, 0x0011E570, 0x005DF176);  // 005DF171 call 0x0011E570
    c.ecx = R32(c.esp + 0x34u);  // 005DF176 mov ecx, [esp+0x34]
    c.esp = c.esp + 0x8u;  // 005DF17A add esp, 0x08
    c.edi = Pop(c);  // 005DF17D pop edi
    c.esi = Pop(c);  // 005DF17E pop esi
    W32(c.fs_base, c.ecx);  // 005DF17F mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005DF186 pop ebx
    c.esp = c.esp + 0x2Cu;  // 005DF187 add esp, 0x2C
    return Ret(c);  // 005DF18A ret
}

// BroLvl_gela_Event3TrenchC_WaitFramesLoop_5DFA20 (005DFA20): the texts trig_evnt03_trenchC, 340, SQD_HAW_MVT_09_PrepareToM, nod_door_event03_4, door_event03_4, 345, stop mortar anim loop, ent_event03_mortar_team, trig_evnt03_kcheck345, SQD_KEL_ALC_03_AllClearSi, 347; calls ScriptString_FromText, BroLvl_gela_WaitTriggerOff, BroLvl_gela_SetFriendlyChain, Scr_WaitFrames, ScriptString_Release, BroLvl_gela_KickDoor, Scr_HashName, Scr_GetArgStrings, DynArray_Resize, BroScr_PutGunInHand, BroLvl_gela_DelayedTriggerOff_Wait_5C30F0, Scr_WaitTill, Scr_Free; the script interface's 0x92220C, 0x9222CC, 0x9222D4, 0x9221A4, 0x92221C, 0x922210, 0x92268C; a loop; an SEH frame
void BroLvl_gela_Event3TrenchC_WaitFramesLoop_5DFA20(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005DFA20 push 0xFFFFFFFF
    Push(c, 0x35139Eu);  // 005DFA22 push 0x35139E
    c.eax = R32(c.fs_base);  // 005DFA27 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005DFA2D push eax
    W32(c.fs_base, c.esp);  // 005DFA2E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 005DFA35 sub esp, 0x24
    Push(c, c.ebx);  // 005DFA38 push ebx
    Push(c, c.ebp);  // 005DFA39 push ebp
    Push(c, c.esi);  // 005DFA3A push esi
    Push(c, c.edi);  // 005DFA3B push edi
    Push(c, c.ecx);  // 005DFA3C push ecx
    c.ecx = c.esp;  // 005DFA3D mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005DFA3F mov [esp+0x14], esp
    Push(c, 0x80C618u);  // 005DFA43 push 0x80C618
    CallAt(c, 0x0011EB50, 0x005DFA4D);  // 005DFA48 call 0x0011EB50
    CallAt(c, 0x005BD600, 0x005DFA52);  // 005DFA4D call 0x005BD600
    c.ecx = c.esp;  // 005DFA52 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005DFA54 mov [esp+0x14], esp
    Push(c, 0x80C614u);  // 005DFA58 push 0x80C614
    CallAt(c, 0x0011EB50, 0x005DFA62);  // 005DFA5D call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005DFA67);  // 005DFA62 call 0x005BD570
    c.ebp = 0u;  // 005DFA67 xor ebp, ebp
    Push(c, c.ebp);  // 005DFA69 push ebp
    CallAt(c, 0x0011E540, 0x005DFA6F);  // 005DFA6A call 0x0011E540
    c.esp = c.esp + 0x8u;  // 005DFA6F add esp, 0x08
    Push(c, 0x80963Cu);  // 005DFA72 push 0x80963C
    c.ecx = c.esp + 0x14u;  // 005DFA77 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005DFA80);  // 005DFA7B call 0x0011EB50
    c.eax = R32(0x921EBCu);  // 005DFA80 mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x864u);  // 005DFA85 mov eax, [eax+0x864]
    Push(c, c.ebp);  // 005DFA8B push ebp
    Push(c, 0x9BCFE79Fu);  // 005DFA8C push 0x9BCFE79F
    c.ecx = c.esp + 0x18u;  // 005DFA91 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005DFA95 push ecx
    Push(c, c.eax);  // 005DFA96 push eax
    W32(c.esp + 0x4Cu, c.ebp);  // 005DFA97 mov [esp+0x4C], ebp
    CallAt(c, R32(0x92220Cu), 0x005DFAA1);  // 005DFA9B call [0x0092220C]
    c.edi = c.edi | 0xFFFFFFFFu;  // 005DFAA1 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 005DFAA4 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005DFAA7 lea ecx, [esp+0x10]
    W32(c.esp + 0x3Cu, c.edi);  // 005DFAAB mov [esp+0x3C], edi
    CallAt(c, 0x0011D640, 0x005DFAB4);  // 005DFAAF call 0x0011D640
    LoadSS(c, 0, R32(0x80C610u));  // 005DFAB4 movss xmm0, dword ptr [0x0080C610]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 005DFABC movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(0x80C60Cu));  // 005DFAC2 movss xmm0, dword ptr [0x0080C60C]
    c.edx = c.esp + 0x28u;  // 005DFACA lea edx, [esp+0x28]
    Push(c, c.edx);  // 005DFACE push edx
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005DFACF movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(0x80C608u));  // 005DFAD5 movss xmm0, dword ptr [0x0080C608]
    Push(c, 0x1u);  // 005DFADD push 0x01
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 005DFADF movss [esp+0x38], xmm0
    CallAt(c, R32(0x9222CCu), 0x005DFAEB);  // 005DFAE5 call [0x009222CC]
    Push(c, 0x1u);  // 005DFAEB push 0x01
    CallAt(c, R32(0x9222D4u), 0x005DFAF3);  // 005DFAED call [0x009222D4]
    c.xmm[0] = X86Xmm{};  // 005DFAF3 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EFCCu));  // 005DFAF6 movss xmm1, dword ptr [0x0083EFCC]
    c.esp = c.esp + 0xCu;  // 005DFAFE add esp, 0x0C
    c.eax = 0u;  // 005DFB01 xor eax, eax
    Push(c, c.eax);  // 005DFB03 push eax
    Push(c, c.ecx);  // 005DFB04 push ecx
    c.eax = c.esp;  // 005DFB05 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005DFB07 mov [esp+0x18], esp
    c.esp = c.esp - 0xCu;  // 005DFB0B sub esp, 0x0C
    W8(c.eax, uint8_t(0x1u));  // 005DFB0E mov byte ptr [eax], 0x01
    c.eax = c.esp;  // 005DFB11 mov eax, esp
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 005DFB13 movss [esp+0x3C], xmm0
    c.ecx = R32(c.esp + 0x3Cu);  // 005DFB19 mov ecx, [esp+0x3C]
    W32(c.eax, c.ecx);  // 005DFB1D mov [eax], ecx
    W32(c.esp + 0x40u, c.xmm[1].u[0]);  // 005DFB1F movss [esp+0x40], xmm1
    c.edx = R32(c.esp + 0x40u);  // 005DFB25 mov edx, [esp+0x40]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 005DFB29 movss [esp+0x44], xmm0
    c.ecx = R32(c.esp + 0x44u);  // 005DFB2F mov ecx, [esp+0x44]
    Push(c, c.ecx);  // 005DFB33 push ecx
    W32(c.eax + 0x4u, c.edx);  // 005DFB34 mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.ecx);  // 005DFB37 mov [eax+0x08], ecx
    c.ecx = c.esp;  // 005DFB3A mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 005DFB3C mov [esp+0x28], esp
    Push(c, 0x80C5F4u);  // 005DFB40 push 0x80C5F4
    CallAt(c, 0x0011EB50, 0x005DFB4A);  // 005DFB45 call 0x0011EB50
    Push(c, c.ecx);  // 005DFB4A push ecx
    c.ecx = c.esp;  // 005DFB4B mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 005DFB4D mov [esp+0x34], esp
    Push(c, 0x80C5E4u);  // 005DFB51 push 0x80C5E4
    W32(c.esp + 0x5Cu, 0x1u);  // 005DFB56 mov dword ptr [esp+0x5C], 0x01
    CallAt(c, 0x0011EB50, 0x005DFB63);  // 005DFB5E call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005DFB63 mov edx, [0x00921EBC]
    Push(c, c.ecx);  // 005DFB69 push ecx
    c.ecx = R32(c.edx + 0x864u);  // 005DFB6A mov ecx, [edx+0x864]
    c.eax = c.esp;  // 005DFB70 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 005DFB72 mov [esp+0x38], esp
    W32(c.eax, c.ecx);  // 005DFB76 mov [eax], ecx
    W32(c.esp + 0x5Cu, c.edi);  // 005DFB78 mov [esp+0x5C], edi
    CallAt(c, 0x005DDBD0, 0x005DFB81);  // 005DFB7C call 0x005DDBD0
    Push(c, c.ebp);  // 005DFB81 push ebp
    CallAt(c, 0x0011E540, 0x005DFB87);  // 005DFB82 call 0x0011E540
    c.esp = c.esp + 0x20u;  // 005DFB87 add esp, 0x20
    c.ecx = c.esp;  // 005DFB8A mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005DFB8C mov [esp+0x1C], esp
    Push(c, 0x80C5E0u);  // 005DFB90 push 0x80C5E0
    CallAt(c, 0x0011EB50, 0x005DFB9A);  // 005DFB95 call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005DFB9F);  // 005DFB9A call 0x005BD570
    c.eax = R32(0x921EBCu);  // 005DFB9F mov eax, [0x00921EBC]
    c.esp = c.esp + 0x4u;  // 005DFBA4 add esp, 0x04
    if (c.eax != c.ebp) {  // 005DFBA9 jz 0x005DFBB0
        c.eax = c.eax + 0x4u;  // 005DFBAB add eax, 0x04
        goto loc_005DFBB2;  // 005DFBAE jmp 0x005DFBB2
    }
    c.eax = 0u;  // 005DFBB0 xor eax, eax
loc_005DFBB2:
    c.eax = R32(c.eax);  // 005DFBB2 mov eax, [eax]
    Push(c, 0xE353854Bu);  // 005DFBB4 push 0xE353854B
    Push(c, c.eax);  // 005DFBB9 push eax
    CallAt(c, R32(0x9221A4u), 0x005DFBC0);  // 005DFBBA call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 005DFBC0 add esp, 0x08
    W32(c.esp + 0x1Cu, c.ebp);  // 005DFBC3 mov [esp+0x1C], ebp
    W32(c.esp + 0x20u, c.ebp);  // 005DFBC7 mov [esp+0x20], ebp
    W32(c.esp + 0x24u, c.ebp);  // 005DFBCB mov [esp+0x24], ebp
    c.eax = R32(0x921EBCu);  // 005DFBCF mov eax, [0x00921EBC]
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x3Cu, 0x2u);  // 005DFBD6 mov dword ptr [esp+0x3C], 0x02
    if (ua != ub) {  // 005DFBDE jz 0x005DFBE5
        c.esi = c.eax + 0x4u;  // 005DFBE0 lea esi, [eax+0x04]
        goto loc_005DFBE7;  // 005DFBE3 jmp 0x005DFBE7
    }
    c.esi = 0u;  // 005DFBE5 xor esi, esi
loc_005DFBE7:
    c.edx = c.esp + 0x18u;  // 005DFBE7 lea edx, [esp+0x18]
    Push(c, 0x80C5C8u);  // 005DFBEB push 0x80C5C8
    Push(c, c.edx);  // 005DFBF0 push edx
    CallAt(c, 0x0011D890, 0x005DFBF6);  // 005DFBF1 call 0x0011D890
    c.eax = R32(c.eax);  // 005DFBF6 mov eax, [eax]
    c.ecx = R32(c.esi);  // 005DFBF8 mov ecx, [esi]
    Push(c, c.eax);  // 005DFBFA push eax
    Push(c, c.ecx);  // 005DFBFB push ecx
    CallAt(c, R32(0x9221A4u), 0x005DFC02);  // 005DFBFC call [0x009221A4]
    Push(c, c.ebp);  // 005DFC02 push ebp
    CallAt(c, 0x0011E540, 0x005DFC08);  // 005DFC03 call 0x0011E540
    c.esp = c.esp + 0x14u;  // 005DFC08 add esp, 0x14
    Push(c, 0x80AA8Cu);  // 005DFC0B push 0x80AA8C
    c.ecx = c.esp + 0x14u;  // 005DFC10 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005DFC19);  // 005DFC14 call 0x0011EB50
    Push(c, c.ebp);  // 005DFC19 push ebp
    c.ecx = c.esp + 0x20u;  // 005DFC1A lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 005DFC1E push ecx
    c.eax = 0x2D36ED4Eu;  // 005DFC1F mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 005DFC24 push eax
    c.edx = c.esp + 0x1Cu;  // 005DFC25 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005DFC29 push edx
    W8(c.esp + 0x4Cu, uint8_t(0x3u));  // 005DFC2A mov byte ptr [esp+0x4C], 0x03
    CallAt(c, 0x0011F5D0, 0x005DFC34);  // 005DFC2F call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005DFC34 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005DFC37 lea ecx, [esp+0x10]
    W8(c.esp + 0x3Cu, uint8_t(0x2u));  // 005DFC3B mov byte ptr [esp+0x3C], 0x02
    CallAt(c, 0x0011D640, 0x005DFC45);  // 005DFC40 call 0x0011D640
    c.eax = R32(c.esp + 0x24u);  // 005DFC45 mov eax, [esp+0x24]
    c.ecx = 0u;  // 005DFC49 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebp)) ? 1u : 0u);  // 005DFC4D setnle cl
    if (c.ecx == c.ebp) goto loc_005DFD6A;  // 005DFC52 jz 0x005DFD6A
    c.edi = 0u;  // 005DFC58 xor edi, edi
    c.esi = 0x1u;  // 005DFC5A mov esi, 0x01
loc_005DFC60:
    c.ebx = c.esi - 0x1u;  // 005DFC60 lea ebx, [esi-0x01]
    if (c.ebx < c.eax) {  // 005DFC65 jnb 0x005DFC6F
        c.eax = R32(c.esp + 0x1Cu);  // 005DFC67 mov eax, [esp+0x1C]
        c.eax = c.eax + c.edi;  // 005DFC6B add eax, edi
        goto loc_005DFC84;  // 005DFC6D jmp 0x005DFC84
    }
    c.ecx = c.esi + 0x3u;  // 005DFC6F lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 005DFC72 push ecx
    Push(c, c.esi);  // 005DFC73 push esi
    c.ecx = c.esp + 0x24u;  // 005DFC74 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x005DFC7D);  // 005DFC78 call 0x00015A90
    c.edx = R32(c.esp + 0x1Cu);  // 005DFC7D mov edx, [esp+0x1C]
    c.eax = c.edi + c.edx * 1;  // 005DFC81 lea eax, [edi+edx*1]
loc_005DFC84:
    c.eax = R32(c.eax);  // 005DFC84 mov eax, [eax]
    Push(c, c.eax);  // 005DFC86 push eax
    CallAt(c, R32(0x92221Cu), 0x005DFC8D);  // 005DFC87 call [0x0092221C]
    c.esp = c.esp + 0x4u;  // 005DFC8D add esp, 0x04
    if (c.eax == 0) goto loc_005DFD4B;  // 005DFC92 jz 0x005DFD4B
    if (c.ebx < R32(c.esp + 0x24u)) {  // 005DFC9C jnb 0x005DFCA6
        c.eax = R32(c.esp + 0x1Cu);  // 005DFC9E mov eax, [esp+0x1C]
        c.eax = c.eax + c.edi;  // 005DFCA2 add eax, edi
        goto loc_005DFCBB;  // 005DFCA4 jmp 0x005DFCBB
    }
    c.ecx = c.esi + 0x3u;  // 005DFCA6 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 005DFCA9 push ecx
    Push(c, c.esi);  // 005DFCAA push esi
    c.ecx = c.esp + 0x24u;  // 005DFCAB lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x005DFCB4);  // 005DFCAF call 0x00015A90
    c.edx = R32(c.esp + 0x1Cu);  // 005DFCB4 mov edx, [esp+0x1C]
    c.eax = c.edi + c.edx * 1;  // 005DFCB8 lea eax, [edi+edx*1]
loc_005DFCBB:
    c.eax = R32(c.eax);  // 005DFCBB mov eax, [eax]
    Push(c, c.eax);  // 005DFCBD push eax
    CallAt(c, R32(0x922210u), 0x005DFCC4);  // 005DFCBE call [0x00922210]
    c.esp = c.esp + 0x4u;  // 005DFCC4 add esp, 0x04
    if (c.eax == 0) goto loc_005DFD4B;  // 005DFCC9 jz 0x005DFD4B
    if (c.ebx < R32(c.esp + 0x24u)) {  // 005DFCD3 jnb 0x005DFCDE
        c.eax = R32(c.esp + 0x1Cu);  // 005DFCD5 mov eax, [esp+0x1C]
        c.ecx = c.edi + c.eax * 1;  // 005DFCD9 lea ecx, [edi+eax*1]
        goto loc_005DFCF3;  // 005DFCDC jmp 0x005DFCF3
    }
    c.ecx = c.esi + 0x3u;  // 005DFCDE lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 005DFCE1 push ecx
    Push(c, c.esi);  // 005DFCE2 push esi
    c.ecx = c.esp + 0x24u;  // 005DFCE3 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x005DFCEC);  // 005DFCE7 call 0x00015A90
    c.edx = R32(c.esp + 0x1Cu);  // 005DFCEC mov edx, [esp+0x1C]
    c.ecx = c.edi + c.edx * 1;  // 005DFCF0 lea ecx, [edi+edx*1]
loc_005DFCF3:
    c.eax = R32(0x921EBCu);  // 005DFCF3 mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x7F8u);  // 005DFCF8 mov eax, [eax+0x7F8]
    c.ecx = R32(c.ecx);  // 005DFCFE mov ecx, [ecx]
    Push(c, c.eax);  // 005DFD00 push eax
    Push(c, c.ecx);  // 005DFD01 push ecx
    CallAt(c, R32(0x92268Cu), 0x005DFD08);  // 005DFD02 call [0x0092268C]
    c.eax = R32(c.esp + 0x2Cu);  // 005DFD08 mov eax, [esp+0x2C]
    c.esp = c.esp + 0x8u;  // 005DFD0C add esp, 0x08
    ua = c.ebx; ub = c.eax;
    c.ebp = 0x7151174u;  // 005DFD11 mov ebp, 0x7151174
    if (ua < ub) {  // 005DFD16 jnb 0x005DFD21
        c.ecx = R32(c.esp + 0x1Cu);  // 005DFD18 mov ecx, [esp+0x1C]
        c.eax = c.edi + c.ecx * 1;  // 005DFD1C lea eax, [edi+ecx*1]
        goto loc_005DFD35;  // 005DFD1F jmp 0x005DFD35
    }
    c.edx = c.esi + 0x3u;  // 005DFD21 lea edx, [esi+0x03]
    Push(c, c.edx);  // 005DFD24 push edx
    Push(c, c.esi);  // 005DFD25 push esi
    c.ecx = c.esp + 0x24u;  // 005DFD26 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x005DFD2F);  // 005DFD2A call 0x00015A90
    c.eax = R32(c.esp + 0x1Cu);  // 005DFD2F mov eax, [esp+0x1C]
    c.eax = c.eax + c.edi;  // 005DFD33 add eax, edi
loc_005DFD35:
    c.edx = R32(c.eax);  // 005DFD35 mov edx, [eax]
    Push(c, c.ebp);  // 005DFD37 push ebp
    Push(c, c.ecx);  // 005DFD38 push ecx
    c.ecx = c.esp;  // 005DFD39 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 005DFD3B mov [esp+0x20], esp
    W32(c.ecx, c.edx);  // 005DFD3F mov [ecx], edx
    CallAt(c, 0x001AD3F0, 0x005DFD46);  // 005DFD41 call 0x001AD3F0
    c.esp = c.esp + 0x8u;  // 005DFD46 add esp, 0x08
    c.ebp = 0u;  // 005DFD49 xor ebp, ebp
loc_005DFD4B:
    c.eax = R32(c.esp + 0x24u);  // 005DFD4B mov eax, [esp+0x24]
    c.esi = c.esi + 1u;  // 005DFD4F inc esi
    c.edx = 0u;  // 005DFD50 xor edx, edx
    c.ecx = c.esi - 0x1u;  // 005DFD52 lea ecx, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 005DFD55 add edi, 0x04
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 005DFD5A setl dl
    c.ecx = c.edx;  // 005DFD5D mov ecx, edx
    if (c.ecx != c.ebp) goto loc_005DFC60;  // 005DFD61 jnz 0x005DFC60
    c.edi = c.edi | 0xFFFFFFFFu;  // 005DFD67 or edi, 0xFFFFFFFF
loc_005DFD6A:
    Push(c, c.ecx);  // 005DFD6A push ecx
    c.ecx = c.esp;  // 005DFD6B mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005DFD6D mov [esp+0x1C], esp
    Push(c, 0x80C5B0u);  // 005DFD71 push 0x80C5B0
    CallAt(c, 0x0011EB50, 0x005DFD7B);  // 005DFD76 call 0x0011EB50
    CallAt(c, 0x005C30F0, 0x005DFD80);  // 005DFD7B call 0x005C30F0
    c.esp = c.esp + 0x4u;  // 005DFD80 add esp, 0x04
    Push(c, 0x7F5764u);  // 005DFD83 push 0x7F5764
    c.ecx = c.esp + 0x18u;  // 005DFD88 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005DFD91);  // 005DFD8C call 0x0011EB50
    c.eax = R32(0x921EBCu);  // 005DFD91 mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x840u);  // 005DFD96 mov eax, [eax+0x840]
    Push(c, c.ebp);  // 005DFD9C push ebp
    Push(c, 0x9BCFE79Fu);  // 005DFD9D push 0x9BCFE79F
    c.ecx = c.esp + 0x1Cu;  // 005DFDA2 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005DFDA6 push ecx
    Push(c, c.eax);  // 005DFDA7 push eax
    W8(c.esp + 0x4Cu, uint8_t(0x4u));  // 005DFDA8 mov byte ptr [esp+0x4C], 0x04
    CallAt(c, R32(0x92220Cu), 0x005DFDB3);  // 005DFDAD call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005DFDB3 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 005DFDB6 lea ecx, [esp+0x14]
    W8(c.esp + 0x3Cu, uint8_t(0x2u));  // 005DFDBA mov byte ptr [esp+0x3C], 0x02
    CallAt(c, 0x0011D640, 0x005DFDC4);  // 005DFDBF call 0x0011D640
    c.edx = R32(0x921EBCu);  // 005DFDC4 mov edx, [0x00921EBC]
    c.eax = 0x9BCFE79Fu;  // 005DFDCA mov eax, 0x9BCFE79F
    Push(c, c.eax);  // 005DFDCF push eax
    Push(c, c.ecx);  // 005DFDD0 push ecx
    c.ecx = R32(c.edx + 0x840u);  // 005DFDD1 mov ecx, [edx+0x840]
    c.eax = c.esp;  // 005DFDD7 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 005DFDD9 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 005DFDDD mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005DFDE4);  // 005DFDDF call 0x0011E570
    c.esp = c.esp + 0x4u;  // 005DFDE4 add esp, 0x04
    c.ecx = c.esp;  // 005DFDE7 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005DFDE9 mov [esp+0x1C], esp
    Push(c, 0x80C5ACu);  // 005DFDED push 0x80C5AC
    CallAt(c, 0x0011EB50, 0x005DFDF7);  // 005DFDF2 call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005DFDFC);  // 005DFDF7 call 0x005BD570
    c.eax = R32(c.esp + 0x20u);  // 005DFDFC mov eax, [esp+0x20]
    c.esp = c.esp + 0x4u;  // 005DFE00 add esp, 0x04
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x3Cu, c.edi);  // 005DFE05 mov [esp+0x3C], edi
    if (ua != ub) {  // 005DFE09 jz 0x005DFE14
        Push(c, c.eax);  // 005DFE0B push eax
        CallAt(c, 0x002F5E10, 0x005DFE11);  // 005DFE0C call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005DFE11 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x34u);  // 005DFE14 mov ecx, [esp+0x34]
    c.edi = Pop(c);  // 005DFE18 pop edi
    c.esi = Pop(c);  // 005DFE19 pop esi
    c.ebp = Pop(c);  // 005DFE1A pop ebp
    W32(c.fs_base, c.ecx);  // 005DFE1B mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005DFE22 pop ebx
    c.esp = c.esp + 0x30u;  // 005DFE23 add esp, 0x30
    return Ret(c);  // 005DFE26 ret
}

// BroLvl_gela_Event11ItalyTank_Wait_5E1620 (005E1620): the texts gela_dyn_vehicles3, m1340, event11_italy_tank1, v_m13, targetname, event11_tank_path1, event11_tank_intro_particle, building1_exp2, event11_tank_wall_over; calls ScriptString_FromText, BroLvl_gela_FindZoneAndWait_WaitOnObject_5BD800, ScriptString_Release, Scr_Wait, Scr_WaitTill, Scr_WaitFrames; the script interface's 0x9222FC, 0x922928, 0x92216C, 0x9221D0, 0x922B94, 0x9221C4, 0x9221DC, 0x922B20, 0x922444, 0x9221A4, 0x92287C, 0x922890, 0x922880, 0x922568; an SEH frame
void BroLvl_gela_Event11ItalyTank_Wait_5E1620(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005E1620 push 0xFFFFFFFF
    Push(c, 0x351595u);  // 005E1622 push 0x351595
    c.eax = R32(c.fs_base);  // 005E1627 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005E162D push eax
    W32(c.fs_base, c.esp);  // 005E162E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x2Cu;  // 005E1635 sub esp, 0x2C
    Push(c, c.ebp);  // 005E1638 push ebp
    Push(c, c.esi);  // 005E1639 push esi
    Push(c, c.edi);  // 005E163A push edi
    Push(c, c.ecx);  // 005E163B push ecx
    c.ecx = c.esp;  // 005E163C mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 005E163E mov [esp+0x20], esp
    Push(c, 0x80B56Cu);  // 005E1642 push 0x80B56C
    CallAt(c, 0x0011EB50, 0x005E164C);  // 005E1647 call 0x0011EB50
    CallAt(c, 0x005BD800, 0x005E1651);  // 005E164C call 0x005BD800
    c.esp = c.esp + 0x4u;  // 005E1651 add esp, 0x04
    Push(c, 0x7FECD8u);  // 005E1654 push 0x7FECD8
    c.ecx = c.esp + 0x18u;  // 005E1659 lea ecx, [esp+0x18]
    c.esi = c.eax;  // 005E165D mov esi, eax
    CallAt(c, 0x0011EB50, 0x005E1664);  // 005E165F call 0x0011EB50
    Push(c, 0x80C87Cu);  // 005E1664 push 0x80C87C
    c.ecx = c.esp + 0x14u;  // 005E1669 lea ecx, [esp+0x14]
    W32(c.esp + 0x44u, 0x0u);  // 005E166D mov dword ptr [esp+0x44], 0x00
    CallAt(c, 0x0011EB50, 0x005E167A);  // 005E1675 call 0x0011EB50
    Push(c, 0x7FECC0u);  // 005E167A push 0x7FECC0
    c.ecx = c.esp + 0x10u;  // 005E167F lea ecx, [esp+0x10]
    W8(c.esp + 0x44u, uint8_t(0x1u));  // 005E1683 mov byte ptr [esp+0x44], 0x01
    CallAt(c, 0x0011EB50, 0x005E168D);  // 005E1688 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 005E168D xorps xmm0, xmm0
    Push(c, c.esi);  // 005E1690 push esi
    c.eax = c.esp + 0x24u;  // 005E1691 lea eax, [esp+0x24]
    Push(c, c.eax);  // 005E1695 push eax
    c.ecx = c.esp + 0x34u;  // 005E1696 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 005E169A push ecx
    c.edx = c.esp + 0x20u;  // 005E169B lea edx, [esp+0x20]
    Push(c, c.edx);  // 005E169F push edx
    c.eax = c.esp + 0x20u;  // 005E16A0 lea eax, [esp+0x20]
    Push(c, c.eax);  // 005E16A4 push eax
    c.ecx = c.esp + 0x20u;  // 005E16A5 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 005E16A9 push ecx
    W8(c.esp + 0x58u, uint8_t(0x2u));  // 005E16AA mov byte ptr [esp+0x58], 0x02
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 005E16AF movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 005E16B5 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 005E16BB movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 005E16C1 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 005E16C7 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 005E16CD movss [esp+0x4C], xmm0
    CallAt(c, R32(0x9222FCu), 0x005E16D9);  // 005E16D3 call [0x009222FC]
    c.esp = c.esp + 0x18u;  // 005E16D9 add esp, 0x18
    c.ecx = c.esp + 0xCu;  // 005E16DC lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 005E16E0 mov esi, eax
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 005E16E2 mov byte ptr [esp+0x40], 0x01
    CallAt(c, 0x0011D640, 0x005E16EC);  // 005E16E7 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 005E16EC lea ecx, [esp+0x10]
    W8(c.esp + 0x40u, uint8_t(0x0u));  // 005E16F0 mov byte ptr [esp+0x40], 0x00
    CallAt(c, 0x0011D640, 0x005E16FA);  // 005E16F5 call 0x0011D640
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 005E16FA or ebp, 0xFFFFFFFF
    c.ecx = c.esp + 0x14u;  // 005E16FD lea ecx, [esp+0x14]
    W32(c.esp + 0x40u, c.ebp);  // 005E1701 mov [esp+0x40], ebp
    CallAt(c, 0x0011D640, 0x005E170A);  // 005E1705 call 0x0011D640
    Push(c, 0xCu);  // 005E170A push 0x0C
    CallAt(c, R32(0x922928u), 0x005E1712);  // 005E170C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005E1712 add esp, 0x04
    if (c.eax != 0) {  // 005E1717 jz 0x005E172B
        W32(c.eax, 0x7F5BA0u);  // 005E1719 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5E10B0u);  // 005E171F mov dword ptr [eax+0x04], 0x5E10B0
        W32(c.eax + 0x8u, c.esi);  // 005E1726 mov [eax+0x08], esi
        goto loc_005E172D;  // 005E1729 jmp 0x005E172D
    }
    c.eax = 0u;  // 005E172B xor eax, eax
loc_005E172D:
    Push(c, 0x0u);  // 005E172D push 0x00
    Push(c, c.eax);  // 005E172F push eax
    Push(c, c.esi);  // 005E1730 push esi
    Push(c, 0x0u);  // 005E1731 push 0x00
    Push(c, 0x0u);  // 005E1733 push 0x00
    Push(c, 0x0u);  // 005E1735 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005E173D);  // 005E1737 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005E173D add esp, 0x18
    Push(c, 0x82DDA8u);  // 005E1740 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 005E1745 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005E174E);  // 005E1749 call 0x0011EB50
    Push(c, 0x80C868u);  // 005E174E push 0x80C868
    c.ecx = c.esp + 0x18u;  // 005E1753 lea ecx, [esp+0x18]
    W32(c.esp + 0x44u, 0x3u);  // 005E1757 mov dword ptr [esp+0x44], 0x03
    CallAt(c, 0x0011EB50, 0x005E1764);  // 005E175F call 0x0011EB50
    Push(c, 0x0u);  // 005E1764 push 0x00
    Push(c, 0x0u);  // 005E1766 push 0x00
    c.edx = c.esp + 0x18u;  // 005E1768 lea edx, [esp+0x18]
    Push(c, c.edx);  // 005E176C push edx
    c.eax = c.esp + 0x20u;  // 005E176D lea eax, [esp+0x20]
    Push(c, c.eax);  // 005E1771 push eax
    W8(c.esp + 0x50u, uint8_t(0x4u));  // 005E1772 mov byte ptr [esp+0x50], 0x04
    CallAt(c, R32(0x9221D0u), 0x005E177D);  // 005E1777 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 005E177D add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 005E1780 lea ecx, [esp+0x14]
    W32(c.esp + 0x1Cu, c.eax);  // 005E1784 mov [esp+0x1C], eax
    W8(c.esp + 0x40u, uint8_t(0x3u));  // 005E1788 mov byte ptr [esp+0x40], 0x03
    CallAt(c, 0x0011D640, 0x005E1792);  // 005E178D call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 005E1792 lea ecx, [esp+0x10]
    W32(c.esp + 0x40u, c.ebp);  // 005E1796 mov [esp+0x40], ebp
    CallAt(c, 0x0011D640, 0x005E179F);  // 005E179A call 0x0011D640
    Push(c, 0xBB8u);  // 005E179F push 0xBB8
    Push(c, c.esi);  // 005E17A4 push esi
    CallAt(c, R32(0x922B94u), 0x005E17AB);  // 005E17A5 call [0x00922B94]
    c.esp = c.esp + 0x8u;  // 005E17AB add esp, 0x08
    Push(c, 0x80C84Cu);  // 005E17AE push 0x80C84C
    c.ecx = c.esp + 0x18u;  // 005E17B3 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005E17BC);  // 005E17B7 call 0x0011EB50
    Push(c, 0x0u);  // 005E17BC push 0x00
    Push(c, 0x0u);  // 005E17BE push 0x00
    Push(c, 0x0u);  // 005E17C0 push 0x00
    c.ecx = c.esp + 0x20u;  // 005E17C2 lea ecx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 005E17C6 push 0xD786B4C
    Push(c, c.ecx);  // 005E17CB push ecx
    W32(c.esp + 0x54u, 0x5u);  // 005E17CC mov dword ptr [esp+0x54], 0x05
    CallAt(c, R32(0x9221C4u), 0x005E17DA);  // 005E17D4 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005E17DA add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 005E17DD lea ecx, [esp+0x14]
    c.edi = c.eax;  // 005E17E1 mov edi, eax
    W32(c.esp + 0x40u, c.ebp);  // 005E17E3 mov [esp+0x40], ebp
    CallAt(c, 0x0011D640, 0x005E17EC);  // 005E17E7 call 0x0011D640
    Push(c, 0x808AE0u);  // 005E17EC push 0x808AE0
    c.ecx = c.esp + 0x18u;  // 005E17F1 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005E17FA);  // 005E17F5 call 0x0011EB50
    Push(c, 0x0u);  // 005E17FA push 0x00
    Push(c, 0x0u);  // 005E17FC push 0x00
    Push(c, 0x0u);  // 005E17FE push 0x00
    c.edx = c.esp + 0x20u;  // 005E1800 lea edx, [esp+0x20]
    Push(c, c.edx);  // 005E1804 push edx
    Push(c, c.edi);  // 005E1805 push edi
    W32(c.esp + 0x54u, 0x6u);  // 005E1806 mov dword ptr [esp+0x54], 0x06
    CallAt(c, R32(0x9221DCu), 0x005E1814);  // 005E180E call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005E1814 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 005E1817 lea ecx, [esp+0x14]
    W32(c.esp + 0x40u, c.ebp);  // 005E181B mov [esp+0x40], ebp
    CallAt(c, 0x0011D640, 0x005E1824);  // 005E181F call 0x0011D640
    c.eax = R32(0x921EBCu);  // 005E1824 mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x7F8u);  // 005E1829 mov ecx, [eax+0x7F8]
    Push(c, c.ecx);  // 005E182F push ecx
    c.edx = c.esp + 0x24u;  // 005E1830 lea edx, [esp+0x24]
    Push(c, c.edx);  // 005E1834 push edx
    CallAt(c, R32(0x922B20u), 0x005E183B);  // 005E1835 call [0x00922B20]
    c.ecx = R32(c.eax);  // 005E183B mov ecx, [eax]
    W32(c.esp + 0x34u, c.ecx);  // 005E183D mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x4u);  // 005E1841 mov edx, [eax+0x04]
    W32(c.esp + 0x38u, c.edx);  // 005E1844 mov [esp+0x38], edx
    c.eax = R32(c.eax + 0x8u);  // 005E1848 mov eax, [eax+0x08]
    Push(c, 0x42C80000u);  // 005E184B push 0x42C80000
    c.ecx = c.esp + 0x38u;  // 005E1850 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 005E1854 push ecx
    Push(c, 0x40000000u);  // 005E1855 push 0x40000000
    Push(c, 0x3F800000u);  // 005E185A push 0x3F800000
    W32(c.esp + 0x4Cu, c.eax);  // 005E185F mov [esp+0x4C], eax
    CallAt(c, R32(0x922444u), 0x005E1869);  // 005E1863 call [0x00922444]
    Push(c, 0x3F000000u);  // 005E1869 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x005E1873);  // 005E186E call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 005E1873 add esp, 0x1C
    Push(c, 0x808AE0u);  // 005E1876 push 0x808AE0
    c.ecx = c.esp + 0x18u;  // 005E187B lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005E1884);  // 005E187F call 0x0011EB50
    Push(c, 0x0u);  // 005E1884 push 0x00
    Push(c, 0x0u);  // 005E1886 push 0x00
    Push(c, 0x0u);  // 005E1888 push 0x00
    c.edx = c.esp + 0x20u;  // 005E188A lea edx, [esp+0x20]
    Push(c, c.edx);  // 005E188E push edx
    Push(c, c.edi);  // 005E188F push edi
    W32(c.esp + 0x54u, 0x7u);  // 005E1890 mov dword ptr [esp+0x54], 0x07
    CallAt(c, R32(0x9221DCu), 0x005E189E);  // 005E1898 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005E189E add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 005E18A1 lea ecx, [esp+0x14]
    W32(c.esp + 0x40u, c.ebp);  // 005E18A5 mov [esp+0x40], ebp
    CallAt(c, 0x0011D640, 0x005E18AE);  // 005E18A9 call 0x0011D640
    c.eax = R32(0x921EBCu);  // 005E18AE mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x7F8u);  // 005E18B3 mov ecx, [eax+0x7F8]
    Push(c, c.ecx);  // 005E18B9 push ecx
    c.edx = c.esp + 0x24u;  // 005E18BA lea edx, [esp+0x24]
    Push(c, c.edx);  // 005E18BE push edx
    CallAt(c, R32(0x922B20u), 0x005E18C5);  // 005E18BF call [0x00922B20]
    c.ecx = R32(c.eax);  // 005E18C5 mov ecx, [eax]
    W32(c.esp + 0x34u, c.ecx);  // 005E18C7 mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x4u);  // 005E18CB mov edx, [eax+0x04]
    Push(c, 0x42C80000u);  // 005E18CE push 0x42C80000
    c.ecx = c.esp + 0x38u;  // 005E18D3 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 005E18D7 push ecx
    W32(c.esp + 0x40u, c.edx);  // 005E18D8 mov [esp+0x40], edx
    c.eax = R32(c.eax + 0x8u);  // 005E18DC mov eax, [eax+0x08]
    Push(c, 0x40000000u);  // 005E18DF push 0x40000000
    Push(c, 0x3F800000u);  // 005E18E4 push 0x3F800000
    W32(c.esp + 0x4Cu, c.eax);  // 005E18E9 mov [esp+0x4C], eax
    CallAt(c, R32(0x922444u), 0x005E18F3);  // 005E18ED call [0x00922444]
    c.eax = R32(0x921EBCu);  // 005E18F3 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005E18F8 add esp, 0x18
    if (c.eax != 0) {  // 005E18FD jz 0x005E1904
        c.eax = c.eax + 0x4u;  // 005E18FF add eax, 0x04
        goto loc_005E1906;  // 005E1902 jmp 0x005E1906
    }
    c.eax = 0u;  // 005E1904 xor eax, eax
loc_005E1906:
    c.eax = R32(c.eax);  // 005E1906 mov eax, [eax]
    Push(c, 0xD413F967u);  // 005E1908 push 0xD413F967
    Push(c, c.eax);  // 005E190D push eax
    CallAt(c, R32(0x9221A4u), 0x005E1914);  // 005E190E call [0x009221A4]
    Push(c, 0xCu);  // 005E1914 push 0x0C
    CallAt(c, R32(0x922928u), 0x005E191C);  // 005E1916 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 005E191C add esp, 0x0C
    if (c.eax != 0) {  // 005E1921 jz 0x005E1935
        W32(c.eax, 0x7F5BA0u);  // 005E1923 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5BA3F0u);  // 005E1929 mov dword ptr [eax+0x04], 0x5BA3F0
        W32(c.eax + 0x8u, c.esi);  // 005E1930 mov [eax+0x08], esi
        goto loc_005E1937;  // 005E1933 jmp 0x005E1937
    }
    c.eax = 0u;  // 005E1935 xor eax, eax
loc_005E1937:
    Push(c, 0x0u);  // 005E1937 push 0x00
    Push(c, c.eax);  // 005E1939 push eax
    Push(c, c.esi);  // 005E193A push esi
    Push(c, 0x0u);  // 005E193B push 0x00
    Push(c, 0x0u);  // 005E193D push 0x00
    Push(c, 0x0u);  // 005E193F push 0x00
    CallAt(c, R32(0x92216Cu), 0x005E1947);  // 005E1941 call [0x0092216C]
    Push(c, 0xCu);  // 005E1947 push 0x0C
    CallAt(c, R32(0x922928u), 0x005E194F);  // 005E1949 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 005E194F add esp, 0x1C
    if (c.eax != 0) {  // 005E1954 jz 0x005E1968
        W32(c.eax, 0x7F5BA0u);  // 005E1956 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5D4100u);  // 005E195C mov dword ptr [eax+0x04], 0x5D4100
        W32(c.eax + 0x8u, c.esi);  // 005E1963 mov [eax+0x08], esi
        goto loc_005E196A;  // 005E1966 jmp 0x005E196A
    }
    c.eax = 0u;  // 005E1968 xor eax, eax
loc_005E196A:
    Push(c, 0x0u);  // 005E196A push 0x00
    Push(c, c.eax);  // 005E196C push eax
    Push(c, c.esi);  // 005E196D push esi
    Push(c, 0x0u);  // 005E196E push 0x00
    Push(c, 0x0u);  // 005E1970 push 0x00
    Push(c, 0x0u);  // 005E1972 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005E197A);  // 005E1974 call [0x0092216C]
    c.edx = c.esp + 0x34u;  // 005E197A lea edx, [esp+0x34]
    Push(c, c.edx);  // 005E197E push edx
    Push(c, c.esi);  // 005E197F push esi
    CallAt(c, R32(0x92287Cu), 0x005E1986);  // 005E1980 call [0x0092287C]
    Push(c, 0x461C4000u);  // 005E1986 push 0x461C4000
    Push(c, 0x40A00000u);  // 005E198B push 0x40A00000
    Push(c, c.esi);  // 005E1990 push esi
    CallAt(c, R32(0x922890u), 0x005E1997);  // 005E1991 call [0x00922890]
    Push(c, c.esi);  // 005E1997 push esi
    CallAt(c, R32(0x922880u), 0x005E199E);  // 005E1998 call [0x00922880]
    c.esp = c.esp + 0x30u;  // 005E199E add esp, 0x30
    c.eax = 0x485DE552u;  // 005E19A1 mov eax, 0x485DE552
    Push(c, c.eax);  // 005E19A6 push eax
    Push(c, c.ecx);  // 005E19A7 push ecx
    c.eax = c.esp;  // 005E19A8 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005E19AA mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 005E19AE mov [eax], esi
    CallAt(c, 0x0011E570, 0x005E19B5);  // 005E19B0 call 0x0011E570
    c.eax = R32(0x921EBCu);  // 005E19B5 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005E19BA add esp, 0x08
    if (c.eax != 0) {  // 005E19BF jz 0x005E19C6
        c.eax = c.eax + 0x4u;  // 005E19C1 add eax, 0x04
        goto loc_005E19C8;  // 005E19C4 jmp 0x005E19C8
    }
    c.eax = 0u;  // 005E19C6 xor eax, eax
loc_005E19C8:
    c.eax = R32(c.eax);  // 005E19C8 mov eax, [eax]
    Push(c, 0x390D0932u);  // 005E19CA push 0x390D0932
    Push(c, c.eax);  // 005E19CF push eax
    CallAt(c, R32(0x9221A4u), 0x005E19D6);  // 005E19D0 call [0x009221A4]
    c.eax = R32(0x921EBCu);  // 005E19D6 mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x7F8u);  // 005E19DB mov ecx, [eax+0x7F8]
    Push(c, c.ecx);  // 005E19E1 push ecx
    c.edx = c.esp + 0x2Cu;  // 005E19E2 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 005E19E6 push edx
    CallAt(c, R32(0x922B20u), 0x005E19ED);  // 005E19E7 call [0x00922B20]
    c.ecx = R32(c.eax);  // 005E19ED mov ecx, [eax]
    W32(c.esp + 0x3Cu, c.ecx);  // 005E19EF mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x4u);  // 005E19F3 mov edx, [eax+0x04]
    Push(c, 0x42C80000u);  // 005E19F6 push 0x42C80000
    c.ecx = c.esp + 0x40u;  // 005E19FB lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 005E19FF push ecx
    W32(c.esp + 0x48u, c.edx);  // 005E1A00 mov [esp+0x48], edx
    c.eax = R32(c.eax + 0x8u);  // 005E1A04 mov eax, [eax+0x08]
    Push(c, 0x40000000u);  // 005E1A07 push 0x40000000
    Push(c, 0x3F800000u);  // 005E1A0C push 0x3F800000
    W32(c.esp + 0x54u, c.eax);  // 005E1A11 mov [esp+0x54], eax
    CallAt(c, R32(0x922444u), 0x005E1A1B);  // 005E1A15 call [0x00922444]
    c.esp = c.esp + 0x20u;  // 005E1A1B add esp, 0x20
    Push(c, 0x80C834u);  // 005E1A1E push 0x80C834
    c.ecx = c.esp + 0x18u;  // 005E1A23 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005E1A2C);  // 005E1A27 call 0x0011EB50
    Push(c, 0x0u);  // 005E1A2C push 0x00
    Push(c, 0x0u);  // 005E1A2E push 0x00
    Push(c, 0x0u);  // 005E1A30 push 0x00
    c.edx = c.esp + 0x20u;  // 005E1A32 lea edx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 005E1A36 push 0xD786B4C
    Push(c, c.edx);  // 005E1A3B push edx
    W32(c.esp + 0x54u, 0x8u);  // 005E1A3C mov dword ptr [esp+0x54], 0x08
    CallAt(c, R32(0x9221C4u), 0x005E1A4A);  // 005E1A44 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005E1A4A add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 005E1A4D lea ecx, [esp+0x14]
    c.esi = c.eax;  // 005E1A51 mov esi, eax
    W32(c.esp + 0x40u, c.ebp);  // 005E1A53 mov [esp+0x40], ebp
    CallAt(c, 0x0011D640, 0x005E1A5C);  // 005E1A57 call 0x0011D640
    Push(c, 0x808AE0u);  // 005E1A5C push 0x808AE0
    c.ecx = c.esp + 0x1Cu;  // 005E1A61 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x005E1A6A);  // 005E1A65 call 0x0011EB50
    Push(c, 0x0u);  // 005E1A6A push 0x00
    Push(c, 0x0u);  // 005E1A6C push 0x00
    Push(c, 0x0u);  // 005E1A6E push 0x00
    c.eax = c.esp + 0x24u;  // 005E1A70 lea eax, [esp+0x24]
    Push(c, c.eax);  // 005E1A74 push eax
    Push(c, c.esi);  // 005E1A75 push esi
    W32(c.esp + 0x54u, 0x9u);  // 005E1A76 mov dword ptr [esp+0x54], 0x09
    CallAt(c, R32(0x9221DCu), 0x005E1A84);  // 005E1A7E call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005E1A84 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 005E1A87 lea ecx, [esp+0x18]
    W32(c.esp + 0x40u, c.ebp);  // 005E1A8B mov [esp+0x40], ebp
    CallAt(c, 0x0011D640, 0x005E1A94);  // 005E1A8F call 0x0011D640
    Push(c, c.esi);  // 005E1A94 push esi
    CallAt(c, R32(0x922568u), 0x005E1A9B);  // 005E1A95 call [0x00922568]
    Push(c, 0x1u);  // 005E1A9B push 0x01
    CallAt(c, 0x0011E540, 0x005E1AA2);  // 005E1A9D call 0x0011E540
    c.ecx = R32(c.esp + 0x40u);  // 005E1AA2 mov ecx, [esp+0x40]
    c.esp = c.esp + 0x8u;  // 005E1AA6 add esp, 0x08
    c.edi = Pop(c);  // 005E1AA9 pop edi
    c.esi = Pop(c);  // 005E1AAA pop esi
    W32(c.fs_base, c.ecx);  // 005E1AAB mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 005E1AB2 pop ebp
    c.esp = c.esp + 0x38u;  // 005E1AB3 add esp, 0x38
    return Ret(c);  // 005E1AB6 ret
}

// BroLvl_gela_Event8TankWayBack_WaitTill_5E6570 (005E6570): a piece of BroLvl_gela_Event8TankWayBack (+0x7E0); the texts sometimes, event11_wave2_infantry, quick11, start; calls Scr_WaitTill, ScriptString_FromText, Scr_StartThread_ent_str_str_i_str_str_PROLOGUE, ScriptString_Release, ScrValue_GetString22D8, ScriptString_Equals, Scr_Wait, BroLvl_gela_WaitTillLoop_5BAEC0, Scr_StartThread_ent_str_PROLOGUE; the script interface's 0x922230, 0x922928, 0x92216C, 0x9221A4; an SEH frame
void BroLvl_gela_Event8TankWayBack_WaitTill_5E6570(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 005E6570 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 005E6576 push 0xFFFFFFFF
    Push(c, 0x351988u);  // 005E6578 push 0x351988
    Push(c, c.eax);  // 005E657D push eax
    c.eax = R32(0x921EBCu);  // 005E657E mov eax, [0x00921EBC]
    W32(c.fs_base, c.esp);  // 005E6583 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 005E658A sub esp, 0x0C
    ua = c.eax;
    Push(c, c.ebx);  // 005E658F push ebx
    Push(c, c.esi);  // 005E6590 push esi
    Push(c, c.edi);  // 005E6591 push edi
    if (ua != 0) {  // 005E6592 jz 0x005E6599
        c.ecx = c.eax + 0x4u;  // 005E6594 lea ecx, [eax+0x04]
        goto loc_005E659B;  // 005E6597 jmp 0x005E659B
    }
    c.ecx = 0u;  // 005E6599 xor ecx, ecx
loc_005E659B:
    c.eax = 0x1DA5DB7Fu;  // 005E659B mov eax, 0x1DA5DB7F
    Push(c, c.eax);  // 005E65A0 push eax
    Push(c, c.ecx);  // 005E65A1 push ecx
    c.ecx = R32(c.ecx);  // 005E65A2 mov ecx, [ecx]
    c.eax = c.esp;  // 005E65A4 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005E65A6 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 005E65AA mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005E65B1);  // 005E65AC call 0x0011E570
    c.eax = R32(0x921EBCu);  // 005E65B1 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005E65B6 add esp, 0x08
    if (c.eax != 0) {  // 005E65BB jz 0x005E65C2
        c.edi = c.eax + 0x4u;  // 005E65BD lea edi, [eax+0x04]
        goto loc_005E65C4;  // 005E65C0 jmp 0x005E65C4
    }
    c.edi = 0u;  // 005E65C2 xor edi, edi
loc_005E65C4:
    Push(c, 0x7F5CD0u);  // 005E65C4 push 0x7F5CD0
    c.ecx = c.esp + 0x14u;  // 005E65C9 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005E65D2);  // 005E65CD call 0x0011EB50
    c.esi = c.eax;  // 005E65D2 mov esi, eax
    Push(c, 0x80CB58u);  // 005E65D4 push 0x80CB58
    c.ecx = c.esp + 0x10u;  // 005E65D9 lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, 0x0u);  // 005E65DD mov dword ptr [esp+0x24], 0x00
    CallAt(c, 0x0011EB50, 0x005E65EA);  // 005E65E5 call 0x0011EB50
    c.edx = R32(c.edi);  // 005E65EA mov edx, [edi]
    Push(c, c.esi);  // 005E65EC push esi
    Push(c, 0x922E90u);  // 005E65ED push 0x922E90
    Push(c, 0x922EBCu);  // 005E65F2 push 0x922EBC
    Push(c, 0x922E90u);  // 005E65F7 push 0x922E90
    Push(c, c.eax);  // 005E65FC push eax
    Push(c, c.ecx);  // 005E65FD push ecx
    c.eax = c.esp;  // 005E65FE mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 005E6600 mov [esp+0x2C], esp
    Push(c, 0x159530u);  // 005E6604 push 0x159530
    Push(c, 0x0u);  // 005E6609 push 0x00
    Push(c, 0x0u);  // 005E660B push 0x00
    Push(c, 0x0u);  // 005E660D push 0x00
    Push(c, 0x0u);  // 005E660F push 0x00
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 005E6611 mov byte ptr [esp+0x4C], 0x01
    W32(c.eax, c.edx);  // 005E6616 mov [eax], edx
    CallAt(c, 0x0045AF50, 0x005E661D);  // 005E6618 call 0x0045AF50
    c.esp = c.esp + 0x2Cu;  // 005E661D add esp, 0x2C
    c.ecx = c.esp + 0xCu;  // 005E6620 lea ecx, [esp+0x0C]
    W8(c.esp + 0x20u, uint8_t(0x0u));  // 005E6624 mov byte ptr [esp+0x20], 0x00
    CallAt(c, 0x0011D640, 0x005E662E);  // 005E6629 call 0x0011D640
    c.edi = c.edi | 0xFFFFFFFFu;  // 005E662E or edi, 0xFFFFFFFF
    c.ecx = c.esp + 0x10u;  // 005E6631 lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, c.edi);  // 005E6635 mov [esp+0x20], edi
    CallAt(c, 0x0011D640, 0x005E663E);  // 005E6639 call 0x0011D640
    c.eax = c.esp + 0x10u;  // 005E663E lea eax, [esp+0x10]
    Push(c, 0x80C7A0u);  // 005E6642 push 0x80C7A0
    Push(c, c.eax);  // 005E6647 push eax
    CallAt(c, 0x0011A6B0, 0x005E664D);  // 005E6648 call 0x0011A6B0
    Push(c, 0x82C0E0u);  // 005E664D push 0x82C0E0
    Push(c, c.eax);  // 005E6652 push eax
    W32(c.esp + 0x30u, 0x2u);  // 005E6653 mov dword ptr [esp+0x30], 0x02
    CallAt(c, 0x0011D7C0, 0x005E6660);  // 005E665B call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 005E6660 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005E6663 lea ecx, [esp+0x10]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 005E6667 mov bl, al
    W32(c.esp + 0x20u, c.edi);  // 005E6669 mov [esp+0x20], edi
    CallAt(c, 0x0011D640, 0x005E6672);  // 005E666D call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 005E6674 jz 0x005E6692
        Push(c, 0x411E6666u);  // 005E6676 push 0x411E6666
        CallAt(c, R32(0x922230u), 0x005E6681);  // 005E667B call [0x00922230]
        { uint32_t ea = (uint32_t)(0x83ECE8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005E6681 fadd [0x0083ECE8]
        FstpF(c, c.esp);  // 005E6687 fstp [esp]
        CallAt(c, 0x0011E4F0, 0x005E668F);  // 005E668A call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 005E668F add esp, 0x04
    }
    c.ecx = c.esp + 0x10u;  // 005E6692 lea ecx, [esp+0x10]
    Push(c, 0x80C7A0u);  // 005E6696 push 0x80C7A0
    Push(c, c.ecx);  // 005E669B push ecx
    CallAt(c, 0x0011A6B0, 0x005E66A1);  // 005E669C call 0x0011A6B0
    Push(c, 0x82E098u);  // 005E66A1 push 0x82E098
    Push(c, c.eax);  // 005E66A6 push eax
    W32(c.esp + 0x30u, 0x3u);  // 005E66A7 mov dword ptr [esp+0x30], 0x03
    CallAt(c, 0x0011D7C0, 0x005E66B4);  // 005E66AF call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 005E66B4 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005E66B7 lea ecx, [esp+0x10]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 005E66BB mov bl, al
    W32(c.esp + 0x20u, c.edi);  // 005E66BD mov [esp+0x20], edi
    CallAt(c, 0x0011D640, 0x005E66C6);  // 005E66C1 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 005E66C8 jz 0x005E66E6
        Push(c, 0x411E6666u);  // 005E66CA push 0x411E6666
        CallAt(c, R32(0x922230u), 0x005E66D5);  // 005E66CF call [0x00922230]
        { uint32_t ea = (uint32_t)(0x83EF10u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005E66D5 fadd [0x0083EF10]
        FstpF(c, c.esp);  // 005E66DB fstp [esp]
        CallAt(c, 0x0011E4F0, 0x005E66E3);  // 005E66DE call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 005E66E3 add esp, 0x04
    }
    c.eax = R32(0x921EBCu);  // 005E66E6 mov eax, [0x00921EBC]
    if (c.eax != 0) {  // 005E66ED jz 0x005E66F4
        c.eax = c.eax + 0x4u;  // 005E66EF add eax, 0x04
        goto loc_005E66F6;  // 005E66F2 jmp 0x005E66F6
    }
    c.eax = 0u;  // 005E66F4 xor eax, eax
loc_005E66F6:
    c.esi = R32(c.eax);  // 005E66F6 mov esi, [eax]
    Push(c, 0xCu);  // 005E66F8 push 0x0C
    CallAt(c, R32(0x922928u), 0x005E6700);  // 005E66FA call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005E6700 add esp, 0x04
    if (c.eax != 0) {  // 005E6705 jz 0x005E6719
        W32(c.eax, 0x7F5BA0u);  // 005E6707 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5E13F0u);  // 005E670D mov dword ptr [eax+0x04], 0x5E13F0
        W32(c.eax + 0x8u, c.esi);  // 005E6714 mov [eax+0x08], esi
        goto loc_005E671B;  // 005E6717 jmp 0x005E671B
    }
    c.eax = 0u;  // 005E6719 xor eax, eax
loc_005E671B:
    Push(c, 0x0u);  // 005E671B push 0x00
    Push(c, c.eax);  // 005E671D push eax
    Push(c, c.esi);  // 005E671E push esi
    Push(c, 0x0u);  // 005E671F push 0x00
    Push(c, 0x0u);  // 005E6721 push 0x00
    Push(c, 0x0u);  // 005E6723 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005E672B);  // 005E6725 call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005E672B mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005E6730 add esp, 0x18
    if (c.eax != 0) {  // 005E6735 jz 0x005E673C
        c.eax = c.eax + 0x4u;  // 005E6737 add eax, 0x04
        goto loc_005E673E;  // 005E673A jmp 0x005E673E
    }
    c.eax = 0u;  // 005E673C xor eax, eax
loc_005E673E:
    c.eax = R32(c.eax);  // 005E673E mov eax, [eax]
    Push(c, 0x53A2818Bu);  // 005E6740 push 0x53A2818B
    Push(c, c.eax);  // 005E6745 push eax
    CallAt(c, R32(0x9221A4u), 0x005E674C);  // 005E6746 call [0x009221A4]
    c.eax = R32(0x921EBCu);  // 005E674C mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005E6751 add esp, 0x08
    if (c.eax != 0) {  // 005E6756 jz 0x005E675D
        c.eax = c.eax + 0x4u;  // 005E6758 add eax, 0x04
        goto loc_005E675F;  // 005E675B jmp 0x005E675F
    }
    c.eax = 0u;  // 005E675D xor eax, eax
loc_005E675F:
    c.esi = R32(c.eax);  // 005E675F mov esi, [eax]
    Push(c, 0xCu);  // 005E6761 push 0x0C
    CallAt(c, R32(0x922928u), 0x005E6769);  // 005E6763 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005E6769 add esp, 0x04
    if (c.eax != 0) {  // 005E676E jz 0x005E6782
        W32(c.eax, 0x7F5BA0u);  // 005E6770 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5B9640u);  // 005E6776 mov dword ptr [eax+0x04], 0x5B9640
        W32(c.eax + 0x8u, c.esi);  // 005E677D mov [eax+0x08], esi
        goto loc_005E6784;  // 005E6780 jmp 0x005E6784
    }
    c.eax = 0u;  // 005E6782 xor eax, eax
loc_005E6784:
    Push(c, 0x0u);  // 005E6784 push 0x00
    Push(c, c.eax);  // 005E6786 push eax
    Push(c, c.esi);  // 005E6787 push esi
    Push(c, 0x0u);  // 005E6788 push 0x00
    Push(c, 0x0u);  // 005E678A push 0x00
    Push(c, 0x0u);  // 005E678C push 0x00
    CallAt(c, R32(0x92216Cu), 0x005E6794);  // 005E678E call [0x0092216C]
    c.edx = c.esp + 0x28u;  // 005E6794 lea edx, [esp+0x28]
    Push(c, 0x80C7A0u);  // 005E6798 push 0x80C7A0
    Push(c, c.edx);  // 005E679D push edx
    CallAt(c, 0x0011A6B0, 0x005E67A3);  // 005E679E call 0x0011A6B0
    Push(c, 0x82C0E0u);  // 005E67A3 push 0x82C0E0
    Push(c, c.eax);  // 005E67A8 push eax
    W32(c.esp + 0x48u, 0x4u);  // 005E67A9 mov dword ptr [esp+0x48], 0x04
    CallAt(c, 0x0011D7C0, 0x005E67B6);  // 005E67B1 call 0x0011D7C0
    c.esp = c.esp + 0x28u;  // 005E67B6 add esp, 0x28
    c.ecx = c.esp + 0x10u;  // 005E67B9 lea ecx, [esp+0x10]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 005E67BD mov bl, al
    W32(c.esp + 0x20u, c.edi);  // 005E67BF mov [esp+0x20], edi
    CallAt(c, 0x0011D640, 0x005E67C8);  // 005E67C3 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 005E67CA jz 0x005E67E8
        Push(c, 0x411E6666u);  // 005E67CC push 0x411E6666
        CallAt(c, R32(0x922230u), 0x005E67D7);  // 005E67D1 call [0x00922230]
        { uint32_t ea = (uint32_t)(0x83ECE8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005E67D7 fadd [0x0083ECE8]
        FstpF(c, c.esp);  // 005E67DD fstp [esp]
        CallAt(c, 0x0011E4F0, 0x005E67E5);  // 005E67E0 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 005E67E5 add esp, 0x04
    }
    c.eax = c.esp + 0x10u;  // 005E67E8 lea eax, [esp+0x10]
    Push(c, 0x80C7A0u);  // 005E67EC push 0x80C7A0
    Push(c, c.eax);  // 005E67F1 push eax
    CallAt(c, 0x0011A6B0, 0x005E67F7);  // 005E67F2 call 0x0011A6B0
    Push(c, 0x82E098u);  // 005E67F7 push 0x82E098
    Push(c, c.eax);  // 005E67FC push eax
    W32(c.esp + 0x30u, 0x5u);  // 005E67FD mov dword ptr [esp+0x30], 0x05
    CallAt(c, 0x0011D7C0, 0x005E680A);  // 005E6805 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 005E680A add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005E680D lea ecx, [esp+0x10]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 005E6811 mov bl, al
    W32(c.esp + 0x20u, c.edi);  // 005E6813 mov [esp+0x20], edi
    CallAt(c, 0x0011D640, 0x005E681C);  // 005E6817 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_005E686C;  // 005E681E jz 0x005E686C
    Push(c, 0x3FF33333u);  // 005E6820 push 0x3FF33333
    CallAt(c, R32(0x922230u), 0x005E682B);  // 005E6825 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83ECE8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005E682B fadd [0x0083ECE8]
    FstpF(c, c.esp);  // 005E6831 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005E6839);  // 005E6834 call 0x0011E4F0
    c.eax = R32(0x921EBCu);  // 005E6839 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x4u;  // 005E683E add esp, 0x04
    if (c.eax != 0) {  // 005E6843 jz 0x005E684A
        c.ecx = c.eax + 0x4u;  // 005E6845 lea ecx, [eax+0x04]
        goto loc_005E684C;  // 005E6848 jmp 0x005E684C
    }
    c.ecx = 0u;  // 005E684A xor ecx, ecx
loc_005E684C:
    Push(c, c.ecx);  // 005E684C push ecx
    c.eax = c.esp;  // 005E684D mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005E684F mov [esp+0x18], esp
    Push(c, c.ecx);  // 005E6853 push ecx
    W32(c.eax, 0x5u);  // 005E6854 mov dword ptr [eax], 0x05
    c.ecx = R32(c.ecx);  // 005E685A mov ecx, [ecx]
    c.eax = c.esp;  // 005E685C mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005E685E mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 005E6862 mov [eax], ecx
    CallAt(c, 0x005BAEC0, 0x005E6869);  // 005E6864 call 0x005BAEC0
    c.esp = c.esp + 0x8u;  // 005E6869 add esp, 0x08
loc_005E686C:
    c.eax = R32(0x921EBCu);  // 005E686C mov eax, [0x00921EBC]
    if (c.eax != 0) {  // 005E6873 jz 0x005E687A
        c.esi = c.eax + 0x4u;  // 005E6875 lea esi, [eax+0x04]
        goto loc_005E687C;  // 005E6878 jmp 0x005E687C
    }
    c.esi = 0u;  // 005E687A xor esi, esi
loc_005E687C:
    Push(c, 0x80CB58u);  // 005E687C push 0x80CB58
    c.ecx = c.esp + 0x14u;  // 005E6881 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005E688A);  // 005E6885 call 0x0011EB50
    c.edx = R32(c.esi);  // 005E688A mov edx, [esi]
    Push(c, c.eax);  // 005E688C push eax
    Push(c, c.ecx);  // 005E688D push ecx
    c.eax = c.esp;  // 005E688E mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005E6890 mov [esp+0x1C], esp
    Push(c, 0x13C0D0u);  // 005E6894 push 0x13C0D0
    Push(c, 0x0u);  // 005E6899 push 0x00
    Push(c, 0x0u);  // 005E689B push 0x00
    Push(c, 0x0u);  // 005E689D push 0x00
    Push(c, 0x0u);  // 005E689F push 0x00
    W32(c.esp + 0x3Cu, 0x6u);  // 005E68A1 mov dword ptr [esp+0x3C], 0x06
    W32(c.eax, c.edx);  // 005E68A9 mov [eax], edx
    CallAt(c, 0x0045A7C0, 0x005E68B0);  // 005E68AB call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 005E68B0 add esp, 0x1C
    c.ecx = c.esp + 0x10u;  // 005E68B3 lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, c.edi);  // 005E68B7 mov [esp+0x20], edi
    CallAt(c, 0x0011D640, 0x005E68C0);  // 005E68BB call 0x0011D640
    Push(c, 0x3F800000u);  // 005E68C0 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x005E68CA);  // 005E68C5 call 0x0011E4F0
    c.eax = R32(0x921EBCu);  // 005E68CA mov eax, [0x00921EBC]
    c.esp = c.esp + 0x4u;  // 005E68CF add esp, 0x04
    if (c.eax != 0) {  // 005E68D4 jz 0x005E68DB
        c.eax = c.eax + 0x4u;  // 005E68D6 add eax, 0x04
        goto loc_005E68DD;  // 005E68D9 jmp 0x005E68DD
    }
    c.eax = 0u;  // 005E68DB xor eax, eax
loc_005E68DD:
    c.esi = R32(c.eax);  // 005E68DD mov esi, [eax]
    Push(c, 0xCu);  // 005E68DF push 0x0C
    CallAt(c, R32(0x922928u), 0x005E68E7);  // 005E68E1 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005E68E7 add esp, 0x04
    if (c.eax != 0) {  // 005E68EC jz 0x005E6900
        W32(c.eax, 0x7F5BA0u);  // 005E68EE mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5DD1C0u);  // 005E68F4 mov dword ptr [eax+0x04], 0x5DD1C0
        W32(c.eax + 0x8u, c.esi);  // 005E68FB mov [eax+0x08], esi
        goto loc_005E6902;  // 005E68FE jmp 0x005E6902
    }
    c.eax = 0u;  // 005E6900 xor eax, eax
loc_005E6902:
    Push(c, 0x0u);  // 005E6902 push 0x00
    Push(c, c.eax);  // 005E6904 push eax
    Push(c, c.esi);  // 005E6905 push esi
    Push(c, 0x0u);  // 005E6906 push 0x00
    Push(c, 0x0u);  // 005E6908 push 0x00
    Push(c, 0x0u);  // 005E690A push 0x00
    CallAt(c, R32(0x92216Cu), 0x005E6912);  // 005E690C call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005E6912 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005E6917 add esp, 0x18
    if (c.eax != 0) {  // 005E691C jz 0x005E6923
        c.eax = c.eax + 0x4u;  // 005E691E add eax, 0x04
        goto loc_005E6925;  // 005E6921 jmp 0x005E6925
    }
    c.eax = 0u;  // 005E6923 xor eax, eax
loc_005E6925:
    c.eax = R32(c.eax);  // 005E6925 mov eax, [eax]
    Push(c, 0x24E40067u);  // 005E6927 push 0x24E40067
    Push(c, c.eax);  // 005E692C push eax
    CallAt(c, R32(0x9221A4u), 0x005E6933);  // 005E692D call [0x009221A4]
    c.ecx = R32(c.esp + 0x20u);  // 005E6933 mov ecx, [esp+0x20]
    c.esp = c.esp + 0x8u;  // 005E6937 add esp, 0x08
    c.edi = Pop(c);  // 005E693A pop edi
    c.esi = Pop(c);  // 005E693B pop esi
    W32(c.fs_base, c.ecx);  // 005E693C mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005E6943 pop ebx
    c.esp = c.esp + 0x18u;  // 005E6944 add esp, 0x18
    return Ret(c);  // 005E6947 ret
}

// BroLvl_gela_Event3BunkerBEntrance_WaitFramesLoop_5EA7D0 (005EA7D0): the texts nod_evnt03_bunkerB_entrance_cover, nod_door_event03_7, door_event03_7, nod_event03_ceiling_dust_B, trig_evnt03_kcheck360, SQD_HAW_SIT_07_Machinegun, 360, trig_evnt03_bunkerB_pos_check, trig_evnt03_bunkerB_seal, BG_GELA_INT_1, r_zfar, gela_zone01, gela_zone07, gela_zone08; calls ScriptString_FromText, BroLvl_gela_KickDoor, BroLvl_gela_CeilingDustCopy, Scr_WaitFrames, BroLvl_gela_DelayedTriggerOff_Wait_5C30F0, ScriptString_Release, BroLvl_gela_SetFriendlyChain, BroLvl_gela_AnimGuysCall, DynArray_Resize, BroLvl_gela_WaitTriggerOff, BroLvl_gela_GetEntArray_RotateTo_5BDE20, BroLvl_gela_ExitBeachCleanup, Scr_WaitOnObjectNoFlag, BroLvl_gela_FindZone_GameApi_SetFloat34AndBump; the script interface's 0x9222CC, 0x9222D4, 0x92220C, 0x92268C, 0x9223A0, 0x922310, 0x9222E8, 0x922494, 0x9224A4; a loop; an SEH frame
void BroLvl_gela_Event3BunkerBEntrance_WaitFramesLoop_5EA7D0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005EA7D0 push 0xFFFFFFFF
    Push(c, 0x351D49u);  // 005EA7D2 push 0x351D49
    c.eax = R32(c.fs_base);  // 005EA7D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005EA7DD push eax
    W32(c.fs_base, c.esp);  // 005EA7DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 005EA7E5 sub esp, 0x1C
    Push(c, c.ebp);  // 005EA7E8 push ebp
    Push(c, c.esi);  // 005EA7E9 push esi
    Push(c, c.edi);  // 005EA7EA push edi
    c.eax = 0u;  // 005EA7EB xor eax, eax
    Push(c, c.eax);  // 005EA7ED push eax
    Push(c, c.ecx);  // 005EA7EE push ecx
    c.ecx = c.esp;  // 005EA7EF mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005EA7F1 mov [esp+0x14], esp
    Push(c, 0x80CEE0u);  // 005EA7F5 push 0x80CEE0
    CallAt(c, 0x0011EB50, 0x005EA7FF);  // 005EA7FA call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 005EA7FF xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EFCCu));  // 005EA802 movss xmm1, dword ptr [0x0083EFCC]
    Push(c, c.ecx);  // 005EA80A push ecx
    c.eax = c.esp;  // 005EA80B mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 005EA80D mov [esp+0x20], esp
    c.esp = c.esp - 0xCu;  // 005EA811 sub esp, 0x0C
    W8(c.eax, uint8_t(0x0u));  // 005EA814 mov byte ptr [eax], 0x00
    c.eax = c.esp;  // 005EA817 mov eax, esp
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 005EA819 movss [esp+0x34], xmm0
    c.ecx = R32(c.esp + 0x34u);  // 005EA81F mov ecx, [esp+0x34]
    W32(c.eax, c.ecx);  // 005EA823 mov [eax], ecx
    W32(c.esp + 0x38u, c.xmm[1].u[0]);  // 005EA825 movss [esp+0x38], xmm1
    c.edx = R32(c.esp + 0x38u);  // 005EA82B mov edx, [esp+0x38]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 005EA82F movss [esp+0x3C], xmm0
    c.ecx = R32(c.esp + 0x3Cu);  // 005EA835 mov ecx, [esp+0x3C]
    Push(c, c.ecx);  // 005EA839 push ecx
    W32(c.eax + 0x4u, c.edx);  // 005EA83A mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.ecx);  // 005EA83D mov [eax+0x08], ecx
    c.ecx = c.esp;  // 005EA840 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 005EA842 mov [esp+0x30], esp
    Push(c, 0x80CECCu);  // 005EA846 push 0x80CECC
    W32(c.esp + 0x50u, 0x0u);  // 005EA84B mov dword ptr [esp+0x50], 0x00
    CallAt(c, 0x0011EB50, 0x005EA858);  // 005EA853 call 0x0011EB50
    Push(c, c.ecx);  // 005EA858 push ecx
    c.ecx = c.esp;  // 005EA859 mov ecx, esp
    W32(c.esp + 0x38u, c.esp);  // 005EA85B mov [esp+0x38], esp
    Push(c, 0x80CEBCu);  // 005EA85F push 0x80CEBC
    W8(c.esp + 0x54u, uint8_t(0x1u));  // 005EA864 mov byte ptr [esp+0x54], 0x01
    CallAt(c, 0x0011EB50, 0x005EA86E);  // 005EA869 call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005EA86E mov edx, [0x00921EBC]
    Push(c, c.ecx);  // 005EA874 push ecx
    c.ecx = R32(c.edx + 0x864u);  // 005EA875 mov ecx, [edx+0x864]
    c.eax = c.esp;  // 005EA87B mov eax, esp
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 005EA87D or ebp, 0xFFFFFFFF
    W32(c.esp + 0x3Cu, c.esp);  // 005EA880 mov [esp+0x3C], esp
    W32(c.eax, c.ecx);  // 005EA884 mov [eax], ecx
    W32(c.esp + 0x54u, c.ebp);  // 005EA886 mov [esp+0x54], ebp
    CallAt(c, 0x005D5F20, 0x005EA88F);  // 005EA88A call 0x005D5F20
    LoadSS(c, 0, R32(0x80C384u));  // 005EA88F movss xmm0, dword ptr [0x0080C384]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 005EA897 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x80C380u));  // 005EA89D movss xmm0, dword ptr [0x0080C380]
    c.edx = c.esp + 0x40u;  // 005EA8A5 lea edx, [esp+0x40]
    Push(c, c.edx);  // 005EA8A9 push edx
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 005EA8AA movss [esp+0x48], xmm0
    LoadSS(c, 0, R32(0x808C74u));  // 005EA8B0 movss xmm0, dword ptr [0x00808C74]
    Push(c, 0x1u);  // 005EA8B8 push 0x01
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 005EA8BA movss [esp+0x50], xmm0
    CallAt(c, R32(0x9222CCu), 0x005EA8C6);  // 005EA8C0 call [0x009222CC]
    Push(c, 0x1u);  // 005EA8C6 push 0x01
    CallAt(c, R32(0x9222D4u), 0x005EA8CE);  // 005EA8C8 call [0x009222D4]
    c.esp = c.esp + 0x2Cu;  // 005EA8CE add esp, 0x2C
    c.ecx = c.esp;  // 005EA8D1 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005EA8D3 mov [esp+0x1C], esp
    Push(c, 0x80CEA0u);  // 005EA8D7 push 0x80CEA0
    CallAt(c, 0x0011EB50, 0x005EA8E1);  // 005EA8DC call 0x0011EB50
    CallAt(c, 0x005E9C20, 0x005EA8E6);  // 005EA8E1 call 0x005E9C20
    Push(c, 0x0u);  // 005EA8E6 push 0x00
    CallAt(c, 0x0011E540, 0x005EA8ED);  // 005EA8E8 call 0x0011E540
    c.esp = c.esp + 0x4u;  // 005EA8ED add esp, 0x04
    c.ecx = c.esp;  // 005EA8F0 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005EA8F2 mov [esp+0x1C], esp
    Push(c, 0x80CE88u);  // 005EA8F6 push 0x80CE88
    CallAt(c, 0x0011EB50, 0x005EA900);  // 005EA8FB call 0x0011EB50
    CallAt(c, 0x005C30F0, 0x005EA905);  // 005EA900 call 0x005C30F0
    c.esp = c.esp + 0x4u;  // 005EA905 add esp, 0x04
    Push(c, 0x80CE6Cu);  // 005EA908 push 0x80CE6C
    c.ecx = c.esp + 0x10u;  // 005EA90D lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005EA916);  // 005EA911 call 0x0011EB50
    c.eax = R32(0x921EBCu);  // 005EA916 mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x864u);  // 005EA91B mov eax, [eax+0x864]
    Push(c, 0x0u);  // 005EA921 push 0x00
    Push(c, 0x9BCFE79Fu);  // 005EA923 push 0x9BCFE79F
    c.ecx = c.esp + 0x14u;  // 005EA928 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 005EA92C push ecx
    Push(c, c.eax);  // 005EA92D push eax
    W32(c.esp + 0x40u, 0x2u);  // 005EA92E mov dword ptr [esp+0x40], 0x02
    CallAt(c, R32(0x92220Cu), 0x005EA93C);  // 005EA936 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005EA93C add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 005EA93F lea ecx, [esp+0x0C]
    W32(c.esp + 0x30u, c.ebp);  // 005EA943 mov [esp+0x30], ebp
    CallAt(c, 0x0011D640, 0x005EA94C);  // 005EA947 call 0x0011D640
    Push(c, c.ecx);  // 005EA94C push ecx
    c.ecx = c.esp;  // 005EA94D mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005EA94F mov [esp+0x1C], esp
    Push(c, 0x80CE68u);  // 005EA953 push 0x80CE68
    CallAt(c, 0x0011EB50, 0x005EA95D);  // 005EA958 call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005EA962);  // 005EA95D call 0x005BD570
    c.eax = R32(0x921EBCu);  // 005EA962 mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x7F8u);  // 005EA967 mov ecx, [eax+0x7F8]
    c.eax = R32(c.eax + 0x864u);  // 005EA96D mov eax, [eax+0x864]
    Push(c, c.ecx);  // 005EA973 push ecx
    Push(c, c.eax);  // 005EA974 push eax
    CallAt(c, R32(0x92268Cu), 0x005EA97B);  // 005EA975 call [0x0092268C]
    c.esp = c.esp + 0x8u;  // 005EA97B add esp, 0x08
    c.ecx = c.esp;  // 005EA97E mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005EA980 mov [esp+0x1C], esp
    Push(c, 0x80CE48u);  // 005EA984 push 0x80CE48
    CallAt(c, 0x0011EB50, 0x005EA98E);  // 005EA989 call 0x0011EB50
    CallAt(c, 0x005D5570, 0x005EA993);  // 005EA98E call 0x005D5570
    c.eax = R32(0x921EBCu);  // 005EA993 mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x8B4u);  // 005EA998 mov ecx, [eax+0x8B4]
    c.edx = 0u;  // 005EA99E xor edx, edx
    c.esp = c.esp + 0x4u;  // 005EA9A0 add esp, 0x04
    c.esi = 0u;  // 005EA9A3 xor esi, esi
    SetLow8(c.edx, (int32_t(c.ecx) > 0) ? 1u : 0u);  // 005EA9A7 setnle dl
    c.ecx = c.edx;  // 005EA9AA mov ecx, edx
    if (c.ecx == 0) goto loc_005EAA01;  // 005EA9AE jz 0x005EAA01
loc_005EA9B0:
    c.edi = c.eax + 0x8ACu;  // 005EA9B0 lea edi, [eax+0x8AC]
    if (c.esi < R32(c.edi + 0x8u)) {  // 005EA9B9 jnb 0x005EA9C2
        c.eax = R32(c.edi);  // 005EA9BB mov eax, [edi]
        c.eax = c.eax + c.esi * 4;  // 005EA9BD lea eax, [eax+esi*4]
        goto loc_005EA9D6;  // 005EA9C0 jmp 0x005EA9D6
    }
    c.eax = c.esi + 0x1u;  // 005EA9C2 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 005EA9C5 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 005EA9C8 push ecx
    Push(c, c.eax);  // 005EA9C9 push eax
    c.ecx = c.edi;  // 005EA9CA mov ecx, edi
    CallAt(c, 0x00015A90, 0x005EA9D1);  // 005EA9CC call 0x00015A90
    c.edx = R32(c.edi);  // 005EA9D1 mov edx, [edi]
    c.eax = c.edx + c.esi * 4;  // 005EA9D3 lea eax, [edx+esi*4]
loc_005EA9D6:
    c.eax = R32(c.eax);  // 005EA9D6 mov eax, [eax]
    Push(c, 0x0u);  // 005EA9D8 push 0x00
    Push(c, 0x1u);  // 005EA9DA push 0x01
    Push(c, 0x0u);  // 005EA9DC push 0x00
    Push(c, c.eax);  // 005EA9DE push eax
    CallAt(c, R32(0x9223A0u), 0x005EA9E5);  // 005EA9DF call [0x009223A0]
    c.eax = R32(0x921EBCu);  // 005EA9E5 mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x8B4u);  // 005EA9EA mov ecx, [eax+0x8B4]
    c.esp = c.esp + 0x10u;  // 005EA9F0 add esp, 0x10
    c.edx = 0u;  // 005EA9F3 xor edx, edx
    c.esi = c.esi + 1u;  // 005EA9F5 inc esi
    SetLow8(c.edx, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 005EA9F8 setl dl
    c.ecx = c.edx;  // 005EA9FB mov ecx, edx
    if (c.ecx != 0) goto loc_005EA9B0;  // 005EA9FF jnz 0x005EA9B0
loc_005EAA01:
    Push(c, c.ecx);  // 005EAA01 push ecx
    c.ecx = c.esp;  // 005EAA02 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005EAA04 mov [esp+0x1C], esp
    Push(c, 0x80CE2Cu);  // 005EAA08 push 0x80CE2C
    CallAt(c, 0x0011EB50, 0x005EAA12);  // 005EAA0D call 0x0011EB50
    CallAt(c, 0x005BD600, 0x005EAA17);  // 005EAA12 call 0x005BD600
    c.eax = R32(0x921EBCu);  // 005EAA17 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x4u;  // 005EAA1C add esp, 0x04
    if (c.eax != 0) {  // 005EAA21 jz 0x005EAA28
        c.esi = c.eax + 0x4u;  // 005EAA23 lea esi, [eax+0x04]
        goto loc_005EAA2A;  // 005EAA26 jmp 0x005EAA2A
    }
    c.esi = 0u;  // 005EAA28 xor esi, esi
loc_005EAA2A:
    c.xmm[0] = X86Xmm{};  // 005EAA2A xorps xmm0, xmm0
    c.esp = c.esp - 0xCu;  // 005EAA2D sub esp, 0x0C
    c.eax = c.esp;  // 005EAA30 mov eax, esp
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 005EAA32 movss [esp+0x28], xmm0
    c.ecx = R32(c.esp + 0x28u);  // 005EAA38 mov ecx, [esp+0x28]
    W32(c.eax, c.ecx);  // 005EAA3C mov [eax], ecx
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 005EAA3E movss [esp+0x2C], xmm0
    c.edx = R32(c.esp + 0x2Cu);  // 005EAA44 mov edx, [esp+0x2C]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005EAA48 movss [esp+0x30], xmm0
    c.ecx = R32(c.esp + 0x30u);  // 005EAA4E mov ecx, [esp+0x30]
    Push(c, c.ecx);  // 005EAA52 push ecx
    W32(c.eax + 0x4u, c.edx);  // 005EAA53 mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.ecx);  // 005EAA56 mov [eax+0x08], ecx
    c.ecx = c.esp;  // 005EAA59 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 005EAA5B mov [esp+0x28], esp
    Push(c, 0x80CEBCu);  // 005EAA5F push 0x80CEBC
    CallAt(c, 0x0011EB50, 0x005EAA69);  // 005EAA64 call 0x0011EB50
    c.edx = R32(c.esi);  // 005EAA69 mov edx, [esi]
    Push(c, c.ecx);  // 005EAA6B push ecx
    c.eax = c.esp;  // 005EAA6C mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 005EAA6E mov [esp+0x2C], esp
    W32(c.eax, c.edx);  // 005EAA72 mov [eax], edx
    CallAt(c, 0x005BDE20, 0x005EAA79);  // 005EAA74 call 0x005BDE20
    c.ecx = R32(0x921EBCu);  // 005EAA79 mov ecx, [0x00921EBC]
    c.eax = R32(c.ecx + 0x8B4u);  // 005EAA7F mov eax, [ecx+0x8B4]
    c.edx = 0u;  // 005EAA85 xor edx, edx
    c.esp = c.esp + 0x14u;  // 005EAA87 add esp, 0x14
    c.esi = 0u;  // 005EAA8A xor esi, esi
    SetLow8(c.edx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 005EAA8E setnle dl
    c.eax = c.edx;  // 005EAA91 mov eax, edx
    if (c.eax == 0) goto loc_005EAAF7;  // 005EAA95 jz 0x005EAAF7
    goto loc_005EAAA0;  // 005EAA97 jmp 0x005EAAA0
loc_005EAAA0:
    c.eax = R32(c.ecx + 0x8B4u);  // 005EAAA0 mov eax, [ecx+0x8B4]
    ua = c.esi; ub = c.eax;
    c.edi = c.ecx + 0x8ACu;  // 005EAAA8 lea edi, [ecx+0x8AC]
    if (ua < ub) {  // 005EAAAE jnb 0x005EAAB7
        c.eax = R32(c.edi);  // 005EAAB0 mov eax, [edi]
        c.eax = c.eax + c.esi * 4;  // 005EAAB2 lea eax, [eax+esi*4]
        goto loc_005EAACB;  // 005EAAB5 jmp 0x005EAACB
    }
    c.eax = c.esi + 0x1u;  // 005EAAB7 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 005EAABA lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 005EAABD push ecx
    Push(c, c.eax);  // 005EAABE push eax
    c.ecx = c.edi;  // 005EAABF mov ecx, edi
    CallAt(c, 0x00015A90, 0x005EAAC6);  // 005EAAC1 call 0x00015A90
    c.edx = R32(c.edi);  // 005EAAC6 mov edx, [edi]
    c.eax = c.edx + c.esi * 4;  // 005EAAC8 lea eax, [edx+esi*4]
loc_005EAACB:
    c.eax = R32(c.eax);  // 005EAACB mov eax, [eax]
    Push(c, 0x0u);  // 005EAACD push 0x00
    Push(c, 0x1u);  // 005EAACF push 0x01
    Push(c, 0x0u);  // 005EAAD1 push 0x00
    Push(c, c.eax);  // 005EAAD3 push eax
    CallAt(c, R32(0x9223A0u), 0x005EAADA);  // 005EAAD4 call [0x009223A0]
    c.ecx = R32(0x921EBCu);  // 005EAADA mov ecx, [0x00921EBC]
    c.eax = R32(c.ecx + 0x8B4u);  // 005EAAE0 mov eax, [ecx+0x8B4]
    c.esp = c.esp + 0x10u;  // 005EAAE6 add esp, 0x10
    c.edx = 0u;  // 005EAAE9 xor edx, edx
    c.esi = c.esi + 1u;  // 005EAAEB inc esi
    SetLow8(c.edx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 005EAAEE setl dl
    c.eax = c.edx;  // 005EAAF1 mov eax, edx
    if (c.eax != 0) goto loc_005EAAA0;  // 005EAAF5 jnz 0x005EAAA0
loc_005EAAF7:
    Push(c, 0x80BB3Cu);  // 005EAAF7 push 0x80BB3C
    c.ecx = c.esp + 0x10u;  // 005EAAFC lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005EAB05);  // 005EAB00 call 0x0011EB50
    c.eax = c.esp + 0xCu;  // 005EAB05 lea eax, [esp+0x0C]
    Push(c, 0x3F800000u);  // 005EAB09 push 0x3F800000
    Push(c, c.eax);  // 005EAB0E push eax
    W32(c.esp + 0x38u, 0x3u);  // 005EAB0F mov dword ptr [esp+0x38], 0x03
    CallAt(c, R32(0x922310u), 0x005EAB1D);  // 005EAB17 call [0x00922310]
    c.esp = c.esp + 0x8u;  // 005EAB1D add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 005EAB20 lea ecx, [esp+0x0C]
    W32(c.esp + 0x30u, c.ebp);  // 005EAB24 mov [esp+0x30], ebp
    CallAt(c, 0x0011D640, 0x005EAB2D);  // 005EAB28 call 0x0011D640
    Push(c, 0x2000u);  // 005EAB2D push 0x2000
    Push(c, 0x83C34Cu);  // 005EAB32 push 0x83C34C
    CallAt(c, R32(0x9222E8u), 0x005EAB3D);  // 005EAB37 call [0x009222E8]
    c.esp = c.esp + 0x8u;  // 005EAB3D add esp, 0x08
    CallAt(c, 0x005BF920, 0x005EAB45);  // 005EAB40 call 0x005BF920
    Push(c, 0x80BBA0u);  // 005EAB45 push 0x80BBA0
    c.ecx = c.esp + 0x14u;  // 005EAB4A lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005EAB53);  // 005EAB4E call 0x0011EB50
    c.ecx = c.esp + 0x10u;  // 005EAB53 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005EAB57 push ecx
    W32(c.esp + 0x34u, 0x4u);  // 005EAB58 mov dword ptr [esp+0x34], 0x04
    CallAt(c, R32(0x922494u), 0x005EAB66);  // 005EAB60 call [0x00922494]
    c.esi = c.eax;  // 005EAB66 mov esi, eax
    Push(c, 0xBF800000u);  // 005EAB68 push 0xBF800000
    Push(c, c.esi);  // 005EAB6D push esi
    CallAt(c, R32(0x9224A4u), 0x005EAB74);  // 005EAB6E call [0x009224A4]
    Push(c, c.esi);  // 005EAB74 push esi
    CallAt(c, 0x0011E7C0, 0x005EAB7A);  // 005EAB75 call 0x0011E7C0
    c.esp = c.esp + 0x10u;  // 005EAB7A add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005EAB7D lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, c.ebp);  // 005EAB81 mov [esp+0x30], ebp
    CallAt(c, 0x0011D640, 0x005EAB8A);  // 005EAB85 call 0x0011D640
    Push(c, c.ecx);  // 005EAB8A push ecx
    c.ecx = c.esp;  // 005EAB8B mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005EAB8D mov [esp+0x1C], esp
    Push(c, 0x80BCD4u);  // 005EAB91 push 0x80BCD4
    CallAt(c, 0x0011EB50, 0x005EAB9B);  // 005EAB96 call 0x0011EB50
    Push(c, c.ecx);  // 005EAB9B push ecx
    c.ecx = c.esp;  // 005EAB9C mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005EAB9E mov [esp+0x1C], esp
    Push(c, 0x808FC4u);  // 005EABA2 push 0x808FC4
    W32(c.esp + 0x3Cu, 0x5u);  // 005EABA7 mov dword ptr [esp+0x3C], 0x05
    CallAt(c, 0x0011EB50, 0x005EABB4);  // 005EABAF call 0x0011EB50
    W32(c.esp + 0x38u, c.ebp);  // 005EABB4 mov [esp+0x38], ebp
    CallAt(c, 0x005BD8D0, 0x005EABBD);  // 005EABB8 call 0x005BD8D0
    c.ecx = R32(c.esp + 0x30u);  // 005EABBD mov ecx, [esp+0x30]
    c.esp = c.esp + 0x8u;  // 005EABC1 add esp, 0x08
    c.edi = Pop(c);  // 005EABC4 pop edi
    c.esi = Pop(c);  // 005EABC5 pop esi
    W32(c.fs_base, c.ecx);  // 005EABC6 mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 005EABCD pop ebp
    c.esp = c.esp + 0x28u;  // 005EABCE add esp, 0x28
    return Ret(c);  // 005EABD1 ret
}

// BroLvl_gela_Event1DukwSquad_WaitFramesLoop_5F16DD (005F16DD): a piece of BroLvl_gela_Event1DukwSquad (+0x6BD); the texts ^2Intro igc finished, skipto, gela_Characters, c_brooksic1_lod2, c_kellysic1_lod2, c_hawksic1_lod2, gela_zone02, c_vicsic1_lod2; calls DynArray_Resize, ScrCall_SendGameMessageBoldCStr_GELA, Scr_WaitFrames, ScriptString_FromText, Scr_WaitOnObject, ScriptString_Release; the script interface's 0x922A40, 0x9222E8, 0x9221A4, 0x922928, 0x922168, 0x92218C, 0x922494, 0x9224A4, 0x922548; a loop
void BroLvl_gela_Event1DukwSquad_WaitFramesLoop_5F16DD(X86Context& c) {
    c.ecx = c.ecx;  // 005F16DD lea ecx, [ecx]
loc_005F16E0:
    c.ebx = c.eax + 0x8ACu;  // 005F16E0 lea ebx, [eax+0x8AC]
    if (c.edi < R32(c.ebx + 0x8u)) {  // 005F16E9 jnb 0x005F16F2
        c.eax = R32(c.ebx);  // 005F16EB mov eax, [ebx]
        c.eax = c.eax + c.edi * 4;  // 005F16ED lea eax, [eax+edi*4]
        goto loc_005F1706;  // 005F16F0 jmp 0x005F1706
    }
    c.eax = c.edi + 0x1u;  // 005F16F2 lea eax, [edi+0x01]
    c.ecx = c.eax + 0x3u;  // 005F16F5 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 005F16F8 push ecx
    Push(c, c.eax);  // 005F16F9 push eax
    c.ecx = c.ebx;  // 005F16FA mov ecx, ebx
    CallAt(c, 0x00015A90, 0x005F1701);  // 005F16FC call 0x00015A90
    c.edx = R32(c.ebx);  // 005F1701 mov edx, [ebx]
    c.eax = c.edx + c.edi * 4;  // 005F1703 lea eax, [edx+edi*4]
loc_005F1706:
    c.eax = R32(c.eax);  // 005F1706 mov eax, [eax]
    Push(c, c.eax);  // 005F1708 push eax
    CallAt(c, R32(0x922A40u), 0x005F170F);  // 005F1709 call [0x00922A40]
    c.eax = R32(0x921EBCu);  // 005F170F mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x8B4u);  // 005F1714 mov ecx, [eax+0x8B4]
    c.esp = c.esp + 0x4u;  // 005F171A add esp, 0x04
    c.edx = 0u;  // 005F171D xor edx, edx
    c.edi = c.edi + 1u;  // 005F171F inc edi
    SetLow8(c.edx, (int32_t(c.edi) < int32_t(c.ecx)) ? 1u : 0u);  // 005F1722 setl dl
    c.ecx = c.edx;  // 005F1725 mov ecx, edx
    if (c.ecx != 0) goto loc_005F16E0;  // 005F1729 jnz 0x005F16E0
    Push(c, 0x80CFCCu);  // 005F172B push 0x80CFCC
    CallAt(c, 0x006025B0, 0x005F1735);  // 005F1730 call 0x006025B0
    Push(c, 0x1u);  // 005F1735 push 0x01
    Push(c, 0x7F4CCCu);  // 005F1737 push 0x7F4CCC
    CallAt(c, R32(0x9222E8u), 0x005F1742);  // 005F173C call [0x009222E8]
    c.eax = R32(0x921EBCu);  // 005F1742 mov eax, [0x00921EBC]
    c.esp = c.esp + 0xCu;  // 005F1747 add esp, 0x0C
    if (c.eax != 0) {  // 005F174C jz 0x005F1753
        c.eax = c.eax + 0x4u;  // 005F174E add eax, 0x04
        goto loc_005F1755;  // 005F1751 jmp 0x005F1755
    }
    c.eax = 0u;  // 005F1753 xor eax, eax
loc_005F1755:
    c.eax = R32(c.eax);  // 005F1755 mov eax, [eax]
    Push(c, 0x2EC03440u);  // 005F1757 push 0x2EC03440
    Push(c, c.eax);  // 005F175C push eax
    CallAt(c, R32(0x9221A4u), 0x005F1763);  // 005F175D call [0x009221A4]
    Push(c, 0xCu);  // 005F1763 push 0x0C
    CallAt(c, R32(0x922928u), 0x005F176B);  // 005F1765 call [0x00922928]
    c.edi = R32(c.esp + 0x20u);  // 005F176B mov edi, [esp+0x20]
    c.esp = c.esp + 0xCu;  // 005F176F add esp, 0x0C
    if (c.eax != 0) {  // 005F1774 jz 0x005F1788
        W32(c.eax, 0x7F5BA0u);  // 005F1776 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5ECD20u);  // 005F177C mov dword ptr [eax+0x04], 0x5ECD20
        W32(c.eax + 0x8u, c.edi);  // 005F1783 mov [eax+0x08], edi
        goto loc_005F178A;  // 005F1786 jmp 0x005F178A
    }
    c.eax = 0u;  // 005F1788 xor eax, eax
loc_005F178A:
    Push(c, 0x0u);  // 005F178A push 0x00
    Push(c, c.eax);  // 005F178C push eax
    Push(c, c.edi);  // 005F178D push edi
    Push(c, 0x0u);  // 005F178E push 0x00
    Push(c, 0x0u);  // 005F1790 push 0x00
    Push(c, 0x0u);  // 005F1792 push 0x00
    CallAt(c, R32(0x922168u), 0x005F179A);  // 005F1794 call [0x00922168]
    c.esp = c.esp + 0x18u;  // 005F179A add esp, 0x18
    CallAt(c, R32(0x92218Cu), 0x005F17A3);  // 005F179D call [0x0092218C]
    if ((c.eax & 0xFF) != 0) {  // 005F17A5 jz 0x005F17B1
        Push(c, 0x0u);  // 005F17A7 push 0x00
        CallAt(c, 0x0011E540, 0x005F17AE);  // 005F17A9 call 0x0011E540
        c.esp = c.esp + 0x4u;  // 005F17AE add esp, 0x04
    }
    Push(c, 0xCu);  // 005F17B1 push 0x0C
    CallAt(c, R32(0x922928u), 0x005F17B9);  // 005F17B3 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005F17B9 add esp, 0x04
    if (c.eax != 0) {  // 005F17BE jz 0x005F17D2
        W32(c.eax, 0x7F5BA0u);  // 005F17C0 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5ED310u);  // 005F17C6 mov dword ptr [eax+0x04], 0x5ED310
        W32(c.eax + 0x8u, c.edi);  // 005F17CD mov [eax+0x08], edi
        goto loc_005F17D4;  // 005F17D0 jmp 0x005F17D4
    }
    c.eax = 0u;  // 005F17D2 xor eax, eax
loc_005F17D4:
    Push(c, 0x0u);  // 005F17D4 push 0x00
    Push(c, c.eax);  // 005F17D6 push eax
    Push(c, c.edi);  // 005F17D7 push edi
    Push(c, 0x0u);  // 005F17D8 push 0x00
    Push(c, 0x0u);  // 005F17DA push 0x00
    Push(c, 0x0u);  // 005F17DC push 0x00
    CallAt(c, R32(0x922168u), 0x005F17E4);  // 005F17DE call [0x00922168]
    c.esp = c.esp + 0x18u;  // 005F17E4 add esp, 0x18
    CallAt(c, R32(0x92218Cu), 0x005F17ED);  // 005F17E7 call [0x0092218C]
    if ((c.eax & 0xFF) != 0) {  // 005F17EF jz 0x005F17FB
        Push(c, 0x0u);  // 005F17F1 push 0x00
        CallAt(c, 0x0011E540, 0x005F17F8);  // 005F17F3 call 0x0011E540
        c.esp = c.esp + 0x4u;  // 005F17F8 add esp, 0x04
    }
    Push(c, 0xCu);  // 005F17FB push 0x0C
    CallAt(c, R32(0x922928u), 0x005F1803);  // 005F17FD call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005F1803 add esp, 0x04
    if (c.eax != 0) {  // 005F1808 jz 0x005F181C
        W32(c.eax, 0x7F5BA0u);  // 005F180A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5ED520u);  // 005F1810 mov dword ptr [eax+0x04], 0x5ED520
        W32(c.eax + 0x8u, c.edi);  // 005F1817 mov [eax+0x08], edi
        goto loc_005F181E;  // 005F181A jmp 0x005F181E
    }
    c.eax = 0u;  // 005F181C xor eax, eax
loc_005F181E:
    Push(c, 0x0u);  // 005F181E push 0x00
    Push(c, c.eax);  // 005F1820 push eax
    Push(c, c.edi);  // 005F1821 push edi
    Push(c, 0x0u);  // 005F1822 push 0x00
    Push(c, 0x0u);  // 005F1824 push 0x00
    Push(c, 0x0u);  // 005F1826 push 0x00
    CallAt(c, R32(0x922168u), 0x005F182E);  // 005F1828 call [0x00922168]
    c.esp = c.esp + 0x18u;  // 005F182E add esp, 0x18
    CallAt(c, R32(0x92218Cu), 0x005F1837);  // 005F1831 call [0x0092218C]
    if ((c.eax & 0xFF) != 0) {  // 005F1839 jz 0x005F1845
        Push(c, 0x0u);  // 005F183B push 0x00
        CallAt(c, 0x0011E540, 0x005F1842);  // 005F183D call 0x0011E540
        c.esp = c.esp + 0x4u;  // 005F1842 add esp, 0x04
    }
    Push(c, 0xCu);  // 005F1845 push 0x0C
    CallAt(c, R32(0x922928u), 0x005F184D);  // 005F1847 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005F184D add esp, 0x04
    if (c.eax != 0) {  // 005F1852 jz 0x005F1866
        W32(c.eax, 0x7F5BA0u);  // 005F1854 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5ED700u);  // 005F185A mov dword ptr [eax+0x04], 0x5ED700
        W32(c.eax + 0x8u, c.edi);  // 005F1861 mov [eax+0x08], edi
        goto loc_005F1868;  // 005F1864 jmp 0x005F1868
    }
    c.eax = 0u;  // 005F1866 xor eax, eax
loc_005F1868:
    Push(c, 0x0u);  // 005F1868 push 0x00
    Push(c, c.eax);  // 005F186A push eax
    Push(c, c.edi);  // 005F186B push edi
    Push(c, 0x0u);  // 005F186C push 0x00
    Push(c, 0x0u);  // 005F186E push 0x00
    Push(c, 0x0u);  // 005F1870 push 0x00
    CallAt(c, R32(0x922168u), 0x005F1878);  // 005F1872 call [0x00922168]
    c.esp = c.esp + 0x18u;  // 005F1878 add esp, 0x18
    CallAt(c, R32(0x92218Cu), 0x005F1881);  // 005F187B call [0x0092218C]
    if ((c.eax & 0xFF) != 0) {  // 005F1883 jz 0x005F188F
        Push(c, 0x0u);  // 005F1885 push 0x00
        CallAt(c, 0x0011E540, 0x005F188C);  // 005F1887 call 0x0011E540
        c.esp = c.esp + 0x4u;  // 005F188C add esp, 0x04
    }
    Push(c, 0xCu);  // 005F188F push 0x0C
    CallAt(c, R32(0x922928u), 0x005F1897);  // 005F1891 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005F1897 add esp, 0x04
    if (c.eax != 0) {  // 005F189C jz 0x005F18B0
        W32(c.eax, 0x7F5BA0u);  // 005F189E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5ED8E0u);  // 005F18A4 mov dword ptr [eax+0x04], 0x5ED8E0
        W32(c.eax + 0x8u, c.edi);  // 005F18AB mov [eax+0x08], edi
        goto loc_005F18B2;  // 005F18AE jmp 0x005F18B2
    }
    c.eax = 0u;  // 005F18B0 xor eax, eax
loc_005F18B2:
    Push(c, 0x0u);  // 005F18B2 push 0x00
    Push(c, c.eax);  // 005F18B4 push eax
    Push(c, c.edi);  // 005F18B5 push edi
    Push(c, 0x0u);  // 005F18B6 push 0x00
    Push(c, 0x0u);  // 005F18B8 push 0x00
    Push(c, 0x0u);  // 005F18BA push 0x00
    CallAt(c, R32(0x922168u), 0x005F18C2);  // 005F18BC call [0x00922168]
    c.esp = c.esp + 0x18u;  // 005F18C2 add esp, 0x18
    CallAt(c, R32(0x92218Cu), 0x005F18CB);  // 005F18C5 call [0x0092218C]
    if ((c.eax & 0xFF) != 0) {  // 005F18CD jz 0x005F18D9
        Push(c, 0x0u);  // 005F18CF push 0x00
        CallAt(c, 0x0011E540, 0x005F18D6);  // 005F18D1 call 0x0011E540
        c.esp = c.esp + 0x4u;  // 005F18D6 add esp, 0x04
    }
    Push(c, 0xCu);  // 005F18D9 push 0x0C
    CallAt(c, R32(0x922928u), 0x005F18E1);  // 005F18DB call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005F18E1 add esp, 0x04
    if (c.eax != 0) {  // 005F18E6 jz 0x005F18FA
        W32(c.eax, 0x7F5BA0u);  // 005F18E8 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5EDAC0u);  // 005F18EE mov dword ptr [eax+0x04], 0x5EDAC0
        W32(c.eax + 0x8u, c.edi);  // 005F18F5 mov [eax+0x08], edi
        goto loc_005F18FC;  // 005F18F8 jmp 0x005F18FC
    }
    c.eax = 0u;  // 005F18FA xor eax, eax
loc_005F18FC:
    Push(c, 0x0u);  // 005F18FC push 0x00
    Push(c, c.eax);  // 005F18FE push eax
    Push(c, c.edi);  // 005F18FF push edi
    Push(c, 0x0u);  // 005F1900 push 0x00
    Push(c, 0x0u);  // 005F1902 push 0x00
    Push(c, 0x0u);  // 005F1904 push 0x00
    CallAt(c, R32(0x922168u), 0x005F190C);  // 005F1906 call [0x00922168]
    c.esp = c.esp + 0x18u;  // 005F190C add esp, 0x18
    CallAt(c, R32(0x92218Cu), 0x005F1915);  // 005F190F call [0x0092218C]
    if ((c.eax & 0xFF) != 0) {  // 005F1917 jz 0x005F1923
        Push(c, 0x0u);  // 005F1919 push 0x00
        CallAt(c, 0x0011E540, 0x005F1920);  // 005F191B call 0x0011E540
        c.esp = c.esp + 0x4u;  // 005F1920 add esp, 0x04
    }
    Push(c, 0x80B9C4u);  // 005F1923 push 0x80B9C4
    c.ecx = c.esp + 0x18u;  // 005F1928 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005F1931);  // 005F192C call 0x0011EB50
    c.eax = c.esp + 0x14u;  // 005F1931 lea eax, [esp+0x14]
    Push(c, c.eax);  // 005F1935 push eax
    W32(c.esp + 0x38u, 0x13u);  // 005F1936 mov dword ptr [esp+0x38], 0x13
    CallAt(c, R32(0x922494u), 0x005F1944);  // 005F193E call [0x00922494]
    c.edi = c.eax;  // 005F1944 mov edi, eax
    Push(c, 0x0u);  // 005F1946 push 0x00
    Push(c, c.edi);  // 005F1948 push edi
    CallAt(c, R32(0x9224A4u), 0x005F194F);  // 005F1949 call [0x009224A4]
    Push(c, c.edi);  // 005F194F push edi
    CallAt(c, 0x0011E780, 0x005F1955);  // 005F1950 call 0x0011E780
    c.esp = c.esp + 0x10u;  // 005F1955 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 005F1958 lea ecx, [esp+0x14]
    W32(c.esp + 0x34u, c.esi);  // 005F195C mov [esp+0x34], esi
    CallAt(c, 0x0011D640, 0x005F1965);  // 005F1960 call 0x0011D640
    Push(c, 0x80D018u);  // 005F1965 push 0x80D018
    c.ecx = c.esp + 0x18u;  // 005F196A lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005F1973);  // 005F196E call 0x0011EB50
    c.ecx = R32(0x921EBCu);  // 005F1973 mov ecx, [0x00921EBC]
    c.eax = R32(c.ecx + 0x848u);  // 005F1979 mov eax, [ecx+0x848]
    Push(c, c.edi);  // 005F197F push edi
    c.edx = c.esp + 0x18u;  // 005F1980 lea edx, [esp+0x18]
    Push(c, c.edx);  // 005F1984 push edx
    Push(c, c.eax);  // 005F1985 push eax
    W32(c.esp + 0x40u, 0x14u);  // 005F1986 mov dword ptr [esp+0x40], 0x14
    CallAt(c, R32(0x922548u), 0x005F1994);  // 005F198E call [0x00922548]
    c.esp = c.esp + 0xCu;  // 005F1994 add esp, 0x0C
    c.ecx = c.esp + 0x14u;  // 005F1997 lea ecx, [esp+0x14]
    W32(c.esp + 0x34u, c.esi);  // 005F199B mov [esp+0x34], esi
    CallAt(c, 0x0011D640, 0x005F19A4);  // 005F199F call 0x0011D640
    Push(c, 0x80D004u);  // 005F19A4 push 0x80D004
    c.ecx = c.esp + 0x18u;  // 005F19A9 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005F19B2);  // 005F19AD call 0x0011EB50
    c.eax = R32(0x921EBCu);  // 005F19B2 mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x840u);  // 005F19B7 mov eax, [eax+0x840]
    Push(c, c.edi);  // 005F19BD push edi
    c.ecx = c.esp + 0x18u;  // 005F19BE lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005F19C2 push ecx
    Push(c, c.eax);  // 005F19C3 push eax
    W32(c.esp + 0x40u, 0x15u);  // 005F19C4 mov dword ptr [esp+0x40], 0x15
    CallAt(c, R32(0x922548u), 0x005F19D2);  // 005F19CC call [0x00922548]
    c.esp = c.esp + 0xCu;  // 005F19D2 add esp, 0x0C
    c.ecx = c.esp + 0x14u;  // 005F19D5 lea ecx, [esp+0x14]
    W32(c.esp + 0x34u, c.esi);  // 005F19D9 mov [esp+0x34], esi
    CallAt(c, 0x0011D640, 0x005F19E2);  // 005F19DD call 0x0011D640
    Push(c, 0x80B9B4u);  // 005F19E2 push 0x80B9B4
    c.ecx = c.esp + 0x18u;  // 005F19E7 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005F19F0);  // 005F19EB call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005F19F0 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x864u);  // 005F19F6 mov eax, [edx+0x864]
    Push(c, c.edi);  // 005F19FC push edi
    c.ecx = c.esp + 0x18u;  // 005F19FD lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005F1A01 push ecx
    Push(c, c.eax);  // 005F1A02 push eax
    W32(c.esp + 0x40u, 0x16u);  // 005F1A03 mov dword ptr [esp+0x40], 0x16
    CallAt(c, R32(0x922548u), 0x005F1A11);  // 005F1A0B call [0x00922548]
    c.esp = c.esp + 0xCu;  // 005F1A11 add esp, 0x0C
    c.ecx = c.esp + 0x14u;  // 005F1A14 lea ecx, [esp+0x14]
    W32(c.esp + 0x34u, c.esi);  // 005F1A18 mov [esp+0x34], esi
    CallAt(c, 0x0011D640, 0x005F1A21);  // 005F1A1C call 0x0011D640
    Push(c, 0x80B920u);  // 005F1A21 push 0x80B920
    c.ecx = c.esp + 0x18u;  // 005F1A26 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005F1A2F);  // 005F1A2A call 0x0011EB50
    c.edx = c.esp + 0x14u;  // 005F1A2F lea edx, [esp+0x14]
    Push(c, c.edx);  // 005F1A33 push edx
    W32(c.esp + 0x38u, 0x17u);  // 005F1A34 mov dword ptr [esp+0x38], 0x17
    CallAt(c, R32(0x922494u), 0x005F1A42);  // 005F1A3C call [0x00922494]
    c.edi = c.eax;  // 005F1A42 mov edi, eax
    Push(c, 0x0u);  // 005F1A44 push 0x00
    Push(c, c.edi);  // 005F1A46 push edi
    CallAt(c, R32(0x9224A4u), 0x005F1A4D);  // 005F1A47 call [0x009224A4]
    Push(c, c.edi);  // 005F1A4D push edi
    CallAt(c, 0x0011E780, 0x005F1A53);  // 005F1A4E call 0x0011E780
    c.esp = c.esp + 0x10u;  // 005F1A53 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 005F1A56 lea ecx, [esp+0x14]
    W32(c.esp + 0x34u, c.esi);  // 005F1A5A mov [esp+0x34], esi
    CallAt(c, 0x0011D640, 0x005F1A63);  // 005F1A5E call 0x0011D640
    Push(c, 0x80B910u);  // 005F1A63 push 0x80B910
    c.ecx = c.esp + 0x1Cu;  // 005F1A68 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x005F1A71);  // 005F1A6C call 0x0011EB50
    c.eax = R32(0x921EBCu);  // 005F1A71 mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x8B8u);  // 005F1A76 mov eax, [eax+0x8B8]
    Push(c, c.edi);  // 005F1A7C push edi
    c.ecx = c.esp + 0x1Cu;  // 005F1A7D lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005F1A81 push ecx
    Push(c, c.eax);  // 005F1A82 push eax
    W32(c.esp + 0x40u, 0x18u);  // 005F1A83 mov dword ptr [esp+0x40], 0x18
    CallAt(c, R32(0x922548u), 0x005F1A91);  // 005F1A8B call [0x00922548]
    c.esp = c.esp + 0xCu;  // 005F1A91 add esp, 0x0C
    c.ecx = c.esp + 0x18u;  // 005F1A94 lea ecx, [esp+0x18]
    W32(c.esp + 0x34u, c.esi);  // 005F1A98 mov [esp+0x34], esi
    CallAt(c, 0x0011D640, 0x005F1AA1);  // 005F1A9C call 0x0011D640
    c.ecx = R32(c.esp + 0x2Cu);  // 005F1AA1 mov ecx, [esp+0x2C]
    c.edi = Pop(c);  // 005F1AA5 pop edi
    c.esi = Pop(c);  // 005F1AA6 pop esi
    c.ebp = Pop(c);  // 005F1AA7 pop ebp
    W32(c.fs_base, c.ecx);  // 005F1AA8 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005F1AAF pop ebx
    c.esp = c.esp + 0x28u;  // 005F1AB0 add esp, 0x28
    return Ret(c);  // 005F1AB3 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(005C18D0) { decomp::BroLvl_gela_Event10WallBehind_WaitTill_5C18D0(ctx); }
DECOMP_FUNC(005C5690) { decomp::BroLvl_gela_Event11Tillman_WaitFrames_5C5690(ctx); }
DECOMP_FUNC(005C5A60) { decomp::BroLvl_gela_Event10EndScene_Wait_5C5A60(ctx); }
DECOMP_FUNC(005CAC88) { decomp::BroLvl_gela_Event2MgNest2_WaitTillLoop_5CAC88(ctx); }
DECOMP_FUNC(005CE690) { decomp::BroLvl_gela_Event4Smoke_WaitLoop_5CE690(ctx); }
DECOMP_FUNC(005D1BE0) { decomp::BroLvl_gela_TankMg34Turret_WaitTill_5D1BE0(ctx); }
DECOMP_FUNC(005D2340) { decomp::BroLvl_gela_Event9FriendliesDoor2_WaitTillLoop_5D2340(ctx); }
DECOMP_FUNC(005D38D0) { decomp::BroLvl_gela_Event9cScene_WaitLoop_5D38D0(ctx); }
DECOMP_FUNC(005D50E0) { decomp::BroLvl_gela_RandomBoneHits_2_WaitLoop_5D50E0(ctx); }
DECOMP_FUNC(005D6780) { decomp::BroLvl_gela_CheckpointBridgeCleared_WaitFramesLoop_5D6780(ctx); }
DECOMP_FUNC(005DADF0) { decomp::BroLvl_gela_Event4SmokePosCheck_WaitTill_5DADF0(ctx); }
DECOMP_FUNC(005DDD80) { decomp::BroLvl_gela_CheckpointBeachLanding_WaitFramesLoop_5DDD80(ctx); }
DECOMP_FUNC(005DEDF0) { decomp::BroLvl_gela_Event2IgcPlayer_WaitNotify_5DEDF0(ctx); }
DECOMP_FUNC(005DFA20) { decomp::BroLvl_gela_Event3TrenchC_WaitFramesLoop_5DFA20(ctx); }
DECOMP_FUNC(005E1620) { decomp::BroLvl_gela_Event11ItalyTank_Wait_5E1620(ctx); }
DECOMP_FUNC(005E6570) { decomp::BroLvl_gela_Event8TankWayBack_WaitTill_5E6570(ctx); }
DECOMP_FUNC(005EA7D0) { decomp::BroLvl_gela_Event3BunkerBEntrance_WaitFramesLoop_5EA7D0(ctx); }
DECOMP_FUNC(005F16DD) { decomp::BroLvl_gela_Event1DukwSquad_WaitFramesLoop_5F16DD(ctx); }
