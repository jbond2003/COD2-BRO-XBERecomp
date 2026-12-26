// script / EILEDORF mission section, agent 2 round 43: eiledorf level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/fpu.h"
#include "decomp/decomp.h"
#include "decomp/regs.h"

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

// BroLvl_eilendorf_FlakvierlingFireTargets (00745920): calls Mission_Call157B40_Undef, Scr_Wait, the script interface's ScrEnt_GetOrigin ("script_origin"), the script interface's GScr_Spawn, the script interface's ScrEnt_SetTargetname ("fv_fire_target"), the script interface's GScr_GetEntArray ("vierling_1"), the script interface's GScr_GetEntArray ("vierling_2"), the script interface's GScr_GetEntArray ("vierling_3"), the script interface's GScr_IsAlive, ScrField_SetLevelNameAndD60FB3D, BroScr_SetFlakAutomated, Ent_ShowOrHide, DynArray_PushBack, ScrStringArray_PushBack ("fv1_target"), the script interface's GScr_IsAlive, ScrField_SetLevelNameAndD60FB3D, BroScr_SetFlakAutomated, Ent_ShowOrHide, DynArray_PushBack, ScrStringArray_PushBack ("fv2_target"), the script interface's GScr_IsAlive, ScrField_SetLevelNameAndD60FB3D, BroScr_SetFlakAutomated, Ent_ShowOrHide, DynArray_PushBack, ScrStringArray_PushBack ("fv3_target"), the script interface's Scr_RandomInt, DynArray_Resize (2 times), the script interface's GScr_IsAlive, DynArray_ReserveString_PROLOGUE, BroLvl_eiledorf_Wait_7457B0, DynArray_Resize, BroScr_SetFlakAutomated, the script interface's Scr_RandomFloatRange, Scr_Wait, DynArray_Resize, BroScr_SetFlakAutomated, the script interface's Scr_RandomFloatRange, Scr_Wait, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Free (2 times); sets to 1 the bytes +0x58, +0x58, +0x58, +0x58, +0x58, +0x58, +0x58, +0x58, +0x58 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_eilendorf_FlakvierlingFireTargets(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00745920 push 0xFFFFFFFF
    Push(c, 0x366008u);  // 00745922 push 0x366008
    c.eax = R32(c.fs_base);  // 00745927 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0074592D push eax
    W32(c.fs_base, c.esp);  // 0074592E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x40u;  // 00745935 sub esp, 0x40
    Push(c, c.ebx);  // 00745938 push ebx
    Push(c, c.ebp);  // 00745939 push ebp
    c.ebp = 0u;  // 0074593A xor ebp, ebp
    Push(c, c.esi);  // 0074593C push esi
    c.ebx = 0u;  // 0074593D xor ebx, ebx
    Push(c, c.edi);  // 0074593F push edi
    W32(c.esp + 0x20u, c.ebp);  // 00745940 mov [esp+0x20], ebp
    W32(c.esp + 0x24u, c.ebp);  // 00745944 mov [esp+0x24], ebp
    W32(c.esp + 0x28u, c.ebx);  // 00745948 mov [esp+0x28], ebx
    W32(c.esp + 0x58u, c.ebp);  // 0074594C mov [esp+0x58], ebp
    W32(c.esp + 0x2Cu, c.ebp);  // 00745950 mov [esp+0x2C], ebp
    W32(c.esp + 0x30u, c.ebp);  // 00745954 mov [esp+0x30], ebp
    W32(c.esp + 0x34u, c.ebp);  // 00745958 mov [esp+0x34], ebp
    W8(c.esp + 0x58u, uint8_t(0x1u));  // 0074595C mov byte ptr [esp+0x58], 0x01
    CallAt(c, 0x00159D20, 0x00745966);  // 00745961 call 0x00159D20
    LoadSS(c, 0, R32(0x83EC9Cu));  // 00745966 movss xmm0, dword ptr [0x0083EC9C]
    Push(c, 0x3F000000u);  // 0074596E push 0x3F000000
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00745973 movss [esp+0x14], xmm0
    CallAt(c, 0x0011E4F0, 0x0074597E);  // 00745979 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0074597E add esp, 0x04
    Push(c, 0x83AB88u);  // 00745981 push 0x83AB88
    c.ecx = c.esp + 0x18u;  // 00745986 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0074598F);  // 0074598A call 0x0011EB50
    c.eax = R32(0x922044u);  // 0074598F mov eax, [0x00922044]
    Push(c, c.eax);  // 00745994 push eax
    c.ecx = c.esp + 0x48u;  // 00745995 lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 00745999 push ecx
    W8(c.esp + 0x60u, uint8_t(0x2u));  // 0074599A mov byte ptr [esp+0x60], 0x02
    CallAt(c, R32(0x922B20u), 0x007459A5);  // 0074599F call [0x00922B20]
    c.edx = R32(c.eax);  // 007459A5 mov edx, [eax]
    W32(c.esp + 0x40u, c.edx);  // 007459A7 mov [esp+0x40], edx
    c.ecx = R32(c.eax + 0x4u);  // 007459AB mov ecx, [eax+0x04]
    W32(c.esp + 0x44u, c.ecx);  // 007459AE mov [esp+0x44], ecx
    c.edx = R32(c.eax + 0x8u);  // 007459B2 mov edx, [eax+0x08]
    Push(c, c.ebp);  // 007459B5 push ebp
    c.eax = c.esp + 0x44u;  // 007459B6 lea eax, [esp+0x44]
    Push(c, c.eax);  // 007459BA push eax
    c.ecx = c.esp + 0x24u;  // 007459BB lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 007459BF push ecx
    W32(c.esp + 0x54u, c.edx);  // 007459C0 mov [esp+0x54], edx
    CallAt(c, R32(0x9222F0u), 0x007459CA);  // 007459C4 call [0x009222F0]
    c.esi = c.eax;  // 007459CA mov esi, eax
    c.esp = c.esp + 0x14u;  // 007459CC add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 007459CF lea ecx, [esp+0x14]
    W32(c.esp + 0x18u, c.esi);  // 007459D3 mov [esp+0x18], esi
    W8(c.esp + 0x58u, uint8_t(0x1u));  // 007459D7 mov byte ptr [esp+0x58], 0x01
    CallAt(c, 0x0011D640, 0x007459E1);  // 007459DC call 0x0011D640
    Push(c, 0x81EC40u);  // 007459E1 push 0x81EC40
    c.ecx = c.esp + 0x18u;  // 007459E6 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x007459EF);  // 007459EA call 0x0011EB50
    Push(c, c.ecx);  // 007459EF push ecx
    c.edx = c.esp + 0x18u;  // 007459F0 lea edx, [esp+0x18]
    c.ecx = c.esp;  // 007459F4 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 007459F6 mov [esp+0x20], esp
    Push(c, c.edx);  // 007459FA push edx
    W8(c.esp + 0x60u, uint8_t(0x3u));  // 007459FB mov byte ptr [esp+0x60], 0x03
    CallAt(c, 0x0011D5E0, 0x00745A05);  // 00745A00 call 0x0011D5E0
    Push(c, c.esi);  // 00745A05 push esi
    CallAt(c, R32(0x922B54u), 0x00745A0C);  // 00745A06 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 00745A0C add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 00745A0F lea ecx, [esp+0x14]
    W8(c.esp + 0x58u, uint8_t(0x1u));  // 00745A13 mov byte ptr [esp+0x58], 0x01
    CallAt(c, 0x0011D640, 0x00745A1D);  // 00745A18 call 0x0011D640
    Push(c, 0x81EC34u);  // 00745A1D push 0x81EC34
    c.ecx = c.esp + 0x18u;  // 00745A22 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00745A2B);  // 00745A26 call 0x0011EB50
    Push(c, c.ebp);  // 00745A2B push ebp
    Push(c, c.ebp);  // 00745A2C push ebp
    Push(c, c.ebp);  // 00745A2D push ebp
    c.eax = c.esp + 0x20u;  // 00745A2E lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 00745A32 push 0xD786B4C
    Push(c, c.eax);  // 00745A37 push eax
    W8(c.esp + 0x6Cu, uint8_t(0x4u));  // 00745A38 mov byte ptr [esp+0x6C], 0x04
    CallAt(c, R32(0x9221C4u), 0x00745A43);  // 00745A3D call [0x009221C4]
    c.ecx = R32(0x922030u);  // 00745A43 mov ecx, [0x00922030]
    c.esp = c.esp + 0x14u;  // 00745A49 add esp, 0x14
    W32(c.ecx + 0x96Cu, c.eax);  // 00745A4C mov [ecx+0x96C], eax
    c.ecx = c.esp + 0x14u;  // 00745A52 lea ecx, [esp+0x14]
    W8(c.esp + 0x58u, uint8_t(0x1u));  // 00745A56 mov byte ptr [esp+0x58], 0x01
    CallAt(c, 0x0011D640, 0x00745A60);  // 00745A5B call 0x0011D640
    Push(c, 0x81EC28u);  // 00745A60 push 0x81EC28
    c.ecx = c.esp + 0x18u;  // 00745A65 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00745A6E);  // 00745A69 call 0x0011EB50
    Push(c, c.ebp);  // 00745A6E push ebp
    Push(c, c.ebp);  // 00745A6F push ebp
    Push(c, c.ebp);  // 00745A70 push ebp
    c.edx = c.esp + 0x20u;  // 00745A71 lea edx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 00745A75 push 0xD786B4C
    Push(c, c.edx);  // 00745A7A push edx
    W8(c.esp + 0x6Cu, uint8_t(0x5u));  // 00745A7B mov byte ptr [esp+0x6C], 0x05
    CallAt(c, R32(0x9221C4u), 0x00745A86);  // 00745A80 call [0x009221C4]
    c.ecx = R32(0x922030u);  // 00745A86 mov ecx, [0x00922030]
    W32(c.ecx + 0x844u, c.eax);  // 00745A8C mov [ecx+0x844], eax
    c.esp = c.esp + 0x14u;  // 00745A92 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 00745A95 lea ecx, [esp+0x14]
    W8(c.esp + 0x58u, uint8_t(0x1u));  // 00745A99 mov byte ptr [esp+0x58], 0x01
    CallAt(c, 0x0011D640, 0x00745AA3);  // 00745A9E call 0x0011D640
    Push(c, 0x81EC1Cu);  // 00745AA3 push 0x81EC1C
    c.ecx = c.esp + 0x18u;  // 00745AA8 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00745AB1);  // 00745AAC call 0x0011EB50
    Push(c, c.ebp);  // 00745AB1 push ebp
    Push(c, c.ebp);  // 00745AB2 push ebp
    Push(c, c.ebp);  // 00745AB3 push ebp
    c.edx = c.esp + 0x20u;  // 00745AB4 lea edx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 00745AB8 push 0xD786B4C
    Push(c, c.edx);  // 00745ABD push edx
    W8(c.esp + 0x6Cu, uint8_t(0x6u));  // 00745ABE mov byte ptr [esp+0x6C], 0x06
    CallAt(c, R32(0x9221C4u), 0x00745AC9);  // 00745AC3 call [0x009221C4]
    c.ecx = R32(0x922030u);  // 00745AC9 mov ecx, [0x00922030]
    W32(c.ecx + 0x98Cu, c.eax);  // 00745ACF mov [ecx+0x98C], eax
    c.esp = c.esp + 0x14u;  // 00745AD5 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 00745AD8 lea ecx, [esp+0x14]
    W8(c.esp + 0x58u, uint8_t(0x1u));  // 00745ADC mov byte ptr [esp+0x58], 0x01
    CallAt(c, 0x0011D640, 0x00745AE6);  // 00745AE1 call 0x0011D640
    c.edx = R32(0x922030u);  // 00745AE6 mov edx, [0x00922030]
    c.eax = R32(c.edx + 0x96Cu);  // 00745AEC mov eax, [edx+0x96C]
    Push(c, c.eax);  // 00745AF2 push eax
    CallAt(c, R32(0x922214u), 0x00745AF9);  // 00745AF3 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00745AF9 add esp, 0x04
    if (c.eax == 0) goto loc_00745BFB;  // 00745AFE jz 0x00745BFB
    c.ecx = R32(0x922030u);  // 00745B04 mov ecx, [0x00922030]
    c.eax = R32(c.ecx + 0x96Cu);  // 00745B0A mov eax, [ecx+0x96C]
    Push(c, c.eax);  // 00745B10 push eax
    CallAt(c, R32(0x922210u), 0x00745B17);  // 00745B11 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00745B17 add esp, 0x04
    if (c.eax == 0) goto loc_00745BFB;  // 00745B1C jz 0x00745BFB
    c.edx = R32(0x922030u);  // 00745B22 mov edx, [0x00922030]
    SetLow8(c.eax, uint32_t(R8(c.edx + 0x960u)));  // 00745B28 mov al, byte ptr [edx+0x960]
    if ((c.eax & 0xFF) != 0) goto loc_00745BFB;  // 00745B30 jnz 0x00745BFB
    Push(c, c.ecx);  // 00745B36 push ecx
    c.eax = c.esp;  // 00745B37 mov eax, esp
    W32(c.eax, c.esi);  // 00745B39 mov [eax], esi
    W32(c.esp + 0x20u, c.esp);  // 00745B3B mov [esp+0x20], esp
    Push(c, c.ecx);  // 00745B3F push ecx
    c.ecx = R32(0x922030u);  // 00745B40 mov ecx, [0x00922030]
    c.edx = R32(c.ecx + 0x96Cu);  // 00745B46 mov edx, [ecx+0x96C]
    c.eax = c.esp;  // 00745B4C mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00745B4E mov [esp+0x24], esp
    W32(c.eax, c.edx);  // 00745B52 mov [eax], edx
    CallAt(c, 0x0012FA00, 0x00745B59);  // 00745B54 call 0x0012FA00
    c.esp = c.esp + 0x4u;  // 00745B59 add esp, 0x04
    c.eax = c.esp;  // 00745B5C mov eax, esp
    W8(c.eax, uint8_t((c.ebx & 0xFF)));  // 00745B5E mov byte ptr [eax], bl
    W32(c.esp + 0x20u, c.esp);  // 00745B60 mov [esp+0x20], esp
    Push(c, c.ecx);  // 00745B64 push ecx
    c.ecx = R32(0x922030u);  // 00745B65 mov ecx, [0x00922030]
    c.edx = R32(c.ecx + 0x96Cu);  // 00745B6B mov edx, [ecx+0x96C]
    c.eax = c.esp;  // 00745B71 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00745B73 mov [esp+0x24], esp
    W32(c.eax, c.edx);  // 00745B77 mov [eax], edx
    CallAt(c, 0x0015AAE0, 0x00745B7E);  // 00745B79 call 0x0015AAE0
    c.esp = c.esp + 0x4u;  // 00745B7E add esp, 0x04
    c.eax = c.esp;  // 00745B81 mov eax, esp
    W8(c.eax, uint8_t((c.ebx & 0xFF)));  // 00745B83 mov byte ptr [eax], bl
    W32(c.esp + 0x20u, c.esp);  // 00745B85 mov [esp+0x20], esp
    Push(c, c.ecx);  // 00745B89 push ecx
    c.ecx = R32(0x922030u);  // 00745B8A mov ecx, [0x00922030]
    c.edx = R32(c.ecx + 0x96Cu);  // 00745B90 mov edx, [ecx+0x96C]
    c.eax = c.esp;  // 00745B96 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00745B98 mov [esp+0x24], esp
    W32(c.eax, c.edx);  // 00745B9C mov [eax], edx
    CallAt(c, 0x00120580, 0x00745BA3);  // 00745B9E call 0x00120580
    c.eax = R32(0x922030u);  // 00745BA3 mov eax, [0x00922030]
    c.esp = c.esp + 0x8u;  // 00745BA8 add esp, 0x08
    c.eax = c.eax + 0x96Cu;  // 00745BAB add eax, 0x96C
    Push(c, c.eax);  // 00745BB0 push eax
    c.ecx = c.esp + 0x24u;  // 00745BB1 lea ecx, [esp+0x24]
    CallAt(c, 0x00015B50, 0x00745BBA);  // 00745BB5 call 0x00015B50
    Push(c, 0x81EC10u);  // 00745BBA push 0x81EC10
    c.ecx = c.esp + 0x18u;  // 00745BBF lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00745BC8);  // 00745BC3 call 0x0011EB50
    c.eax = c.esp + 0x14u;  // 00745BC8 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00745BCC push eax
    c.ecx = c.esp + 0x30u;  // 00745BCD lea ecx, [esp+0x30]
    W8(c.esp + 0x5Cu, uint8_t(0x7u));  // 00745BD1 mov byte ptr [esp+0x5C], 0x07
    CallAt(c, 0x00015BE0, 0x00745BDB);  // 00745BD6 call 0x00015BE0
    c.ecx = c.esp + 0x14u;  // 00745BDB lea ecx, [esp+0x14]
    W8(c.esp + 0x58u, uint8_t(0x1u));  // 00745BDF mov byte ptr [esp+0x58], 0x01
    CallAt(c, 0x0011D640, 0x00745BE9);  // 00745BE4 call 0x0011D640
    LoadSS(c, 0, R32(0x83EBA8u));  // 00745BE9 movss xmm0, dword ptr [0x0083EBA8]
    c.ebx = R32(c.esp + 0x28u);  // 00745BF1 mov ebx, [esp+0x28]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00745BF5 movss [esp+0x10], xmm0
loc_00745BFB:
    c.ecx = R32(0x922030u);  // 00745BFB mov ecx, [0x00922030]
    c.edx = R32(c.ecx + 0x844u);  // 00745C01 mov edx, [ecx+0x844]
    Push(c, c.edx);  // 00745C07 push edx
    CallAt(c, R32(0x922214u), 0x00745C0E);  // 00745C08 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00745C0E add esp, 0x04
    if (c.eax == 0) goto loc_00745D17;  // 00745C13 jz 0x00745D17
    c.eax = R32(0x922030u);  // 00745C19 mov eax, [0x00922030]
    c.eax = R32(c.eax + 0x844u);  // 00745C1E mov eax, [eax+0x844]
    Push(c, c.eax);  // 00745C24 push eax
    CallAt(c, R32(0x922210u), 0x00745C2B);  // 00745C25 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00745C2B add esp, 0x04
    if (c.eax == 0) goto loc_00745D17;  // 00745C30 jz 0x00745D17
    c.ecx = R32(0x922030u);  // 00745C36 mov ecx, [0x00922030]
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x83Du)));  // 00745C3C mov al, byte ptr [ecx+0x83D]
    if ((c.eax & 0xFF) != 0) goto loc_00745D17;  // 00745C44 jnz 0x00745D17
    Push(c, c.ecx);  // 00745C4A push ecx
    c.eax = c.esp;  // 00745C4B mov eax, esp
    W32(c.eax, c.esi);  // 00745C4D mov [eax], esi
    c.edx = R32(0x922030u);  // 00745C4F mov edx, [0x00922030]
    W32(c.esp + 0x20u, c.esp);  // 00745C55 mov [esp+0x20], esp
    Push(c, c.ecx);  // 00745C59 push ecx
    c.ecx = R32(c.edx + 0x844u);  // 00745C5A mov ecx, [edx+0x844]
    c.eax = c.esp;  // 00745C60 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00745C62 mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 00745C66 mov [eax], ecx
    CallAt(c, 0x0012FA00, 0x00745C6D);  // 00745C68 call 0x0012FA00
    c.esp = c.esp + 0x4u;  // 00745C6D add esp, 0x04
    c.eax = c.esp;  // 00745C70 mov eax, esp
    W8(c.eax, uint8_t(0x0u));  // 00745C72 mov byte ptr [eax], 0x00
    c.edx = R32(0x922030u);  // 00745C75 mov edx, [0x00922030]
    W32(c.esp + 0x20u, c.esp);  // 00745C7B mov [esp+0x20], esp
    Push(c, c.ecx);  // 00745C7F push ecx
    c.ecx = R32(c.edx + 0x844u);  // 00745C80 mov ecx, [edx+0x844]
    c.eax = c.esp;  // 00745C86 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00745C88 mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 00745C8C mov [eax], ecx
    CallAt(c, 0x0015AAE0, 0x00745C93);  // 00745C8E call 0x0015AAE0
    c.esp = c.esp + 0x4u;  // 00745C93 add esp, 0x04
    c.eax = c.esp;  // 00745C96 mov eax, esp
    W8(c.eax, uint8_t(0x0u));  // 00745C98 mov byte ptr [eax], 0x00
    c.edx = R32(0x922030u);  // 00745C9B mov edx, [0x00922030]
    W32(c.esp + 0x20u, c.esp);  // 00745CA1 mov [esp+0x20], esp
    Push(c, c.ecx);  // 00745CA5 push ecx
    c.ecx = R32(c.edx + 0x844u);  // 00745CA6 mov ecx, [edx+0x844]
    c.eax = c.esp;  // 00745CAC mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00745CAE mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 00745CB2 mov [eax], ecx
    CallAt(c, 0x00120580, 0x00745CB9);  // 00745CB4 call 0x00120580
    c.eax = R32(0x922030u);  // 00745CB9 mov eax, [0x00922030]
    c.esp = c.esp + 0x8u;  // 00745CBE add esp, 0x08
    c.eax = c.eax + 0x844u;  // 00745CC1 add eax, 0x844
    Push(c, c.eax);  // 00745CC6 push eax
    c.ecx = c.esp + 0x24u;  // 00745CC7 lea ecx, [esp+0x24]
    CallAt(c, 0x00015B50, 0x00745CD0);  // 00745CCB call 0x00015B50
    Push(c, 0x81EC04u);  // 00745CD0 push 0x81EC04
    c.ecx = c.esp + 0x18u;  // 00745CD5 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00745CDE);  // 00745CD9 call 0x0011EB50
    c.edx = c.esp + 0x14u;  // 00745CDE lea edx, [esp+0x14]
    Push(c, c.edx);  // 00745CE2 push edx
    c.ecx = c.esp + 0x30u;  // 00745CE3 lea ecx, [esp+0x30]
    W8(c.esp + 0x5Cu, uint8_t(0x8u));  // 00745CE7 mov byte ptr [esp+0x5C], 0x08
    CallAt(c, 0x00015BE0, 0x00745CF1);  // 00745CEC call 0x00015BE0
    c.ecx = c.esp + 0x14u;  // 00745CF1 lea ecx, [esp+0x14]
    W8(c.esp + 0x58u, uint8_t(0x1u));  // 00745CF5 mov byte ptr [esp+0x58], 0x01
    CallAt(c, 0x0011D640, 0x00745CFF);  // 00745CFA call 0x0011D640
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 00745CFF movss xmm0, dword ptr [esp+0x10]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EB20u);  // 00745D05 subss xmm0, [0x0083EB20]
    c.ebx = R32(c.esp + 0x28u);  // 00745D0D mov ebx, [esp+0x28]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00745D11 movss [esp+0x10], xmm0
loc_00745D17:
    c.eax = R32(0x922030u);  // 00745D17 mov eax, [0x00922030]
    c.ecx = R32(c.eax + 0x98Cu);  // 00745D1C mov ecx, [eax+0x98C]
    Push(c, c.ecx);  // 00745D22 push ecx
    CallAt(c, R32(0x922214u), 0x00745D29);  // 00745D23 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00745D29 add esp, 0x04
    if (c.eax == 0) goto loc_00745E32;  // 00745D2E jz 0x00745E32
    c.edx = R32(0x922030u);  // 00745D34 mov edx, [0x00922030]
    c.eax = R32(c.edx + 0x98Cu);  // 00745D3A mov eax, [edx+0x98C]
    Push(c, c.eax);  // 00745D40 push eax
    CallAt(c, R32(0x922210u), 0x00745D47);  // 00745D41 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00745D47 add esp, 0x04
    if (c.eax == 0) goto loc_00745E32;  // 00745D4C jz 0x00745E32
    c.eax = R32(0x922030u);  // 00745D52 mov eax, [0x00922030]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x93Eu)));  // 00745D57 mov cl, byte ptr [eax+0x93E]
    if ((c.ecx & 0xFF) != 0) goto loc_00745E32;  // 00745D5F jnz 0x00745E32
    Push(c, c.ecx);  // 00745D65 push ecx
    c.eax = c.esp;  // 00745D66 mov eax, esp
    W32(c.eax, c.esi);  // 00745D68 mov [eax], esi
    W32(c.esp + 0x20u, c.esp);  // 00745D6A mov [esp+0x20], esp
    Push(c, c.ecx);  // 00745D6E push ecx
    c.ecx = R32(0x922030u);  // 00745D6F mov ecx, [0x00922030]
    c.edx = R32(c.ecx + 0x98Cu);  // 00745D75 mov edx, [ecx+0x98C]
    c.eax = c.esp;  // 00745D7B mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00745D7D mov [esp+0x24], esp
    W32(c.eax, c.edx);  // 00745D81 mov [eax], edx
    CallAt(c, 0x0012FA00, 0x00745D88);  // 00745D83 call 0x0012FA00
    c.esp = c.esp + 0x4u;  // 00745D88 add esp, 0x04
    c.eax = c.esp;  // 00745D8B mov eax, esp
    W8(c.eax, uint8_t(0x0u));  // 00745D8D mov byte ptr [eax], 0x00
    W32(c.esp + 0x20u, c.esp);  // 00745D90 mov [esp+0x20], esp
    Push(c, c.ecx);  // 00745D94 push ecx
    c.ecx = R32(0x922030u);  // 00745D95 mov ecx, [0x00922030]
    c.edx = R32(c.ecx + 0x98Cu);  // 00745D9B mov edx, [ecx+0x98C]
    c.eax = c.esp;  // 00745DA1 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00745DA3 mov [esp+0x24], esp
    W32(c.eax, c.edx);  // 00745DA7 mov [eax], edx
    CallAt(c, 0x0015AAE0, 0x00745DAE);  // 00745DA9 call 0x0015AAE0
    c.esp = c.esp + 0x4u;  // 00745DAE add esp, 0x04
    c.eax = c.esp;  // 00745DB1 mov eax, esp
    W8(c.eax, uint8_t(0x0u));  // 00745DB3 mov byte ptr [eax], 0x00
    W32(c.esp + 0x20u, c.esp);  // 00745DB6 mov [esp+0x20], esp
    Push(c, c.ecx);  // 00745DBA push ecx
    c.ecx = R32(0x922030u);  // 00745DBB mov ecx, [0x00922030]
    c.edx = R32(c.ecx + 0x98Cu);  // 00745DC1 mov edx, [ecx+0x98C]
    c.eax = c.esp;  // 00745DC7 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00745DC9 mov [esp+0x24], esp
    W32(c.eax, c.edx);  // 00745DCD mov [eax], edx
    CallAt(c, 0x00120580, 0x00745DD4);  // 00745DCF call 0x00120580
    c.eax = R32(0x922030u);  // 00745DD4 mov eax, [0x00922030]
    c.esp = c.esp + 0x8u;  // 00745DD9 add esp, 0x08
    c.eax = c.eax + 0x98Cu;  // 00745DDC add eax, 0x98C
    Push(c, c.eax);  // 00745DE1 push eax
    c.ecx = c.esp + 0x24u;  // 00745DE2 lea ecx, [esp+0x24]
    CallAt(c, 0x00015B50, 0x00745DEB);  // 00745DE6 call 0x00015B50
    Push(c, 0x81EBF8u);  // 00745DEB push 0x81EBF8
    c.ecx = c.esp + 0x18u;  // 00745DF0 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00745DF9);  // 00745DF4 call 0x0011EB50
    c.eax = c.esp + 0x14u;  // 00745DF9 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00745DFD push eax
    c.ecx = c.esp + 0x30u;  // 00745DFE lea ecx, [esp+0x30]
    W8(c.esp + 0x5Cu, uint8_t(0x9u));  // 00745E02 mov byte ptr [esp+0x5C], 0x09
    CallAt(c, 0x00015BE0, 0x00745E0C);  // 00745E07 call 0x00015BE0
    c.ecx = c.esp + 0x14u;  // 00745E0C lea ecx, [esp+0x14]
    W8(c.esp + 0x58u, uint8_t(0x1u));  // 00745E10 mov byte ptr [esp+0x58], 0x01
    CallAt(c, 0x0011D640, 0x00745E1A);  // 00745E15 call 0x0011D640
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 00745E1A movss xmm0, dword ptr [esp+0x10]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EB20u);  // 00745E20 subss xmm0, [0x0083EB20]
    c.ebx = R32(c.esp + 0x28u);  // 00745E28 mov ebx, [esp+0x28]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00745E2C movss [esp+0x10], xmm0
loc_00745E32:
    if (int32_t(c.ebx) <= int32_t(c.ebp)) goto loc_0074601B;  // 00745E34 jle 0x0074601B
    c.ebx = c.ebx;  // 00745E3A lea ebx, [ebx]
loc_00745E40:
    c.ecx = R32(0x922030u);  // 00745E40 mov ecx, [0x00922030]
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x897u)));  // 00745E46 mov al, byte ptr [ecx+0x897]
    if ((c.eax & 0xFF) != 0) goto loc_0074601B;  // 00745E4E jnz 0x0074601B
    Push(c, c.ebx);  // 00745E54 push ebx
    CallAt(c, R32(0x92222Cu), 0x00745E5B);  // 00745E55 call [0x0092222C]
    c.esi = c.eax;  // 00745E5B mov esi, eax
    c.esp = c.esp + 0x4u;  // 00745E5D add esp, 0x04
    if (c.esi >= c.ebx) {  // 00745E62 jb 0x00745E79
        c.eax = c.esi + 0x4u;  // 00745E64 lea eax, [esi+0x04]
        Push(c, c.eax);  // 00745E67 push eax
        c.ecx = c.esi + 0x1u;  // 00745E68 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 00745E6B push ecx
        c.ecx = c.esp + 0x28u;  // 00745E6C lea ecx, [esp+0x28]
        CallAt(c, 0x00015A90, 0x00745E75);  // 00745E70 call 0x00015A90
        c.ebx = R32(c.esp + 0x28u);  // 00745E75 mov ebx, [esp+0x28]
    }
    c.edx = R32(c.esp + 0x20u);  // 00745E79 mov edx, [esp+0x20]
    c.ebp = c.esi * 4;  // 00745E7D lea ebp, [esi*4]
    c.edi = c.edx + c.ebp * 1;  // 00745E84 lea edi, [edx+ebp*1]
    c.eax = c.edi;  // 00745E87 mov eax, edi
    c.eax = R32(c.eax);  // 00745E89 mov eax, [eax]
    Push(c, c.eax);  // 00745E8B push eax
    CallAt(c, R32(0x922214u), 0x00745E92);  // 00745E8C call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00745E92 add esp, 0x04
    if (c.eax == 0) goto loc_00745FD4;  // 00745E97 jz 0x00745FD4
    if (c.esi >= c.ebx) {  // 00745E9F jb 0x00745EBD
        c.ecx = c.esi + 0x4u;  // 00745EA1 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 00745EA4 push ecx
        c.edx = c.esi + 0x1u;  // 00745EA5 lea edx, [esi+0x01]
        Push(c, c.edx);  // 00745EA8 push edx
        c.ecx = c.esp + 0x28u;  // 00745EA9 lea ecx, [esp+0x28]
        CallAt(c, 0x00015A90, 0x00745EB2);  // 00745EAD call 0x00015A90
        c.eax = R32(c.esp + 0x20u);  // 00745EB2 mov eax, [esp+0x20]
        c.ebx = R32(c.esp + 0x28u);  // 00745EB6 mov ebx, [esp+0x28]
        c.edi = c.eax + c.ebp * 1;  // 00745EBA lea edi, [eax+ebp*1]
    }
    c.eax = c.edi;  // 00745EBD mov eax, edi
    c.eax = R32(c.eax);  // 00745EBF mov eax, [eax]
    Push(c, c.eax);  // 00745EC1 push eax
    CallAt(c, R32(0x922210u), 0x00745EC8);  // 00745EC2 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00745EC8 add esp, 0x04
    if (c.eax == 0) goto loc_00745FD4;  // 00745ECD jz 0x00745FD4
    if (c.esi >= R32(c.esp + 0x34u)) {  // 00745ED7 jb 0x00745EEA
        c.edx = c.esi + 0x4u;  // 00745ED9 lea edx, [esi+0x04]
        Push(c, c.edx);  // 00745EDC push edx
        c.eax = c.esi + 0x1u;  // 00745EDD lea eax, [esi+0x01]
        Push(c, c.eax);  // 00745EE0 push eax
        c.ecx = c.esp + 0x34u;  // 00745EE1 lea ecx, [esp+0x34]
        CallAt(c, 0x0045C2E0, 0x00745EEA);  // 00745EE5 call 0x0045C2E0
    }
    c.ecx = R32(c.esp + 0x2Cu);  // 00745EEA mov ecx, [esp+0x2C]
    Push(c, c.ecx);  // 00745EEE push ecx
    c.eax = c.ecx + c.ebp * 1;  // 00745EEF lea eax, [ecx+ebp*1]
    c.ecx = c.esp;  // 00745EF2 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00745EF4 mov [esp+0x18], esp
    Push(c, c.eax);  // 00745EF8 push eax
    CallAt(c, 0x0011D5E0, 0x00745EFE);  // 00745EF9 call 0x0011D5E0
    c.edx = R32(c.esp + 0x1Cu);  // 00745EFE mov edx, [esp+0x1C]
    Push(c, c.ecx);  // 00745F02 push ecx
    c.eax = c.esp;  // 00745F03 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00745F05 mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 00745F09 mov [eax], edx
    CallAt(c, 0x007457B0, 0x00745F10);  // 00745F0B call 0x007457B0
    c.esp = c.esp + 0x4u;  // 00745F10 add esp, 0x04
    ua = c.esi; ub = c.ebx;
    c.eax = c.esp;  // 00745F15 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00745F17 mov [esp+0x18], esp
    W8(c.eax, uint8_t(0x1u));  // 00745F1B mov byte ptr [eax], 0x01
    if (ua >= ub) {  // 00745F1E jb 0x00745F3C
        c.eax = c.esi + 0x4u;  // 00745F20 lea eax, [esi+0x04]
        Push(c, c.eax);  // 00745F23 push eax
        c.ecx = c.esi + 0x1u;  // 00745F24 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 00745F27 push ecx
        c.ecx = c.esp + 0x2Cu;  // 00745F28 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x00745F31);  // 00745F2C call 0x00015A90
        c.edx = R32(c.esp + 0x24u);  // 00745F31 mov edx, [esp+0x24]
        c.ebx = R32(c.esp + 0x2Cu);  // 00745F35 mov ebx, [esp+0x2C]
        c.edi = c.edx + c.ebp * 1;  // 00745F39 lea edi, [edx+ebp*1]
    }
    c.ecx = c.edi;  // 00745F3C mov ecx, edi
    Push(c, c.ecx);  // 00745F3E push ecx
    c.ecx = R32(c.ecx);  // 00745F3F mov ecx, [ecx]
    c.eax = c.esp;  // 00745F41 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00745F43 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 00745F47 mov [eax], ecx
    CallAt(c, 0x0015AAE0, 0x00745F4E);  // 00745F49 call 0x0015AAE0
    Push(c, 0x40800000u);  // 00745F4E push 0x40800000
    Push(c, 0x40000000u);  // 00745F53 push 0x40000000
    CallAt(c, R32(0x922238u), 0x00745F5E);  // 00745F58 call [0x00922238]
    FstpF(c, c.esp + 0xCu);  // 00745F5E fstp [esp+0x0C]
    c.esp = c.esp + 0xCu;  // 00745F62 add esp, 0x0C
    CallAt(c, 0x0011E4F0, 0x00745F6A);  // 00745F65 call 0x0011E4F0
    ua = c.esi; ub = c.ebx;
    c.eax = c.esp;  // 00745F6C mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00745F6E mov [esp+0x18], esp
    W8(c.eax, uint8_t(0x0u));  // 00745F72 mov byte ptr [eax], 0x00
    if (ua >= ub) {  // 00745F75 jb 0x00745F91
        c.edx = c.esi + 0x4u;  // 00745F77 lea edx, [esi+0x04]
        Push(c, c.edx);  // 00745F7A push edx
        c.esi = c.esi + 1u;  // 00745F7B inc esi
        Push(c, c.esi);  // 00745F7C push esi
        c.ecx = c.esp + 0x2Cu;  // 00745F7D lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x00745F86);  // 00745F81 call 0x00015A90
        c.eax = R32(c.esp + 0x24u);  // 00745F86 mov eax, [esp+0x24]
        c.ebx = R32(c.esp + 0x2Cu);  // 00745F8A mov ebx, [esp+0x2C]
        c.edi = c.eax + c.ebp * 1;  // 00745F8E lea edi, [eax+ebp*1]
    }
    Push(c, c.ecx);  // 00745F91 push ecx
    c.ecx = R32(c.edi);  // 00745F92 mov ecx, [edi]
    c.eax = c.esp;  // 00745F94 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00745F96 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 00745F9A mov [eax], ecx
    CallAt(c, 0x0015AAE0, 0x00745FA1);  // 00745F9C call 0x0015AAE0
    Push(c, 0x3FB33333u);  // 00745FA1 push 0x3FB33333
    Push(c, 0x3ECCCCCDu);  // 00745FA6 push 0x3ECCCCCD
    CallAt(c, R32(0x922238u), 0x00745FB1);  // 00745FAB call [0x00922238]
    c.edx = R32(c.esp + 0x20u);  // 00745FB1 mov edx, [esp+0x20]
    W32(c.esp + 0x24u, c.edx);  // 00745FB5 mov [esp+0x24], edx
    x87_push(c, double(F(c.esp + 0x24u)));  // 00745FB9 fld [esp+0x24]
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s)); }  // 00745FBD fadd st0, st1
    FstpF(c, c.esp + 0x2Cu);  // 00745FBF fstp [esp+0x2C]
    c.eax = R32(c.esp + 0x2Cu);  // 00745FC3 mov eax, [esp+0x2C]
    Push(c, c.eax);  // 00745FC7 push eax
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00745FC8 fstp st0
    CallAt(c, 0x0011E4F0, 0x00745FCF);  // 00745FCA call 0x0011E4F0
    c.esp = c.esp + 0x14u;  // 00745FCF add esp, 0x14
    goto loc_00746011;  // 00745FD2 jmp 0x00746011
loc_00745FD4:
    ua = c.esi; ub = c.ebx;
    c.edx = c.esi;  // 00745FD6 mov edx, esi
    if (ua >= ub) goto loc_00746011;  // 00745FD8 jnb 0x00746011
    c.eax = R32(c.esp + 0x20u);  // 00745FDA mov eax, [esp+0x20]
    c.ecx = c.eax + c.ebx * 4;  // 00745FDE lea ecx, [eax+ebx*4]
    if (c.eax == c.ecx) goto loc_00746011;  // 00745FE3 jz 0x00746011
loc_00745FE5:
    if (c.edx != 0) {  // 00745FE7 jz 0x00745FF3
        c.eax = c.eax + 0x4u;  // 00745FE9 add eax, 0x04
        c.edx = c.edx - 1u;  // 00745FEC dec edx
        if (c.eax != c.ecx) goto loc_00745FE5;  // 00745FEF jnz 0x00745FE5
        goto loc_00746011;  // 00745FF1 jmp 0x00746011
    }
    if (c.eax == c.ecx) goto loc_00746011;  // 00745FF5 jz 0x00746011
    c.ecx = c.ecx + 0xFFFFFFFCu;  // 00745FF7 add ecx, 0xFFFFFFFC
    if (c.eax == c.ecx) goto loc_0074600C;  // 00745FFC jz 0x0074600C
    c.edi = c.edi;  // 00745FFE mov edi, edi
loc_00746000:
    c.edx = R32(c.eax + 0x4u);  // 00746000 mov edx, [eax+0x04]
    W32(c.eax, c.edx);  // 00746003 mov [eax], edx
    c.eax = c.eax + 0x4u;  // 00746005 add eax, 0x04
    if (c.eax != c.ecx) goto loc_00746000;  // 0074600A jnz 0x00746000
loc_0074600C:
    c.ebx = c.ebx - 1u;  // 0074600C dec ebx
    W32(c.esp + 0x28u, c.ebx);  // 0074600D mov [esp+0x28], ebx
loc_00746011:
    c.ebp = 0u;  // 00746011 xor ebp, ebp
    if (int32_t(c.ebx) > 0) goto loc_00745E40;  // 00746015 jnle 0x00745E40
loc_0074601B:
    c.eax = R32(0x922030u);  // 0074601B mov eax, [0x00922030]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x897u)));  // 00746020 mov cl, byte ptr [eax+0x897]
    if ((c.ecx & 0xFF) == 0) goto loc_00746075;  // 00746028 jz 0x00746075
    W8(c.eax + 0x897u, uint8_t(0x0u));  // 0074602A mov byte ptr [eax+0x897], 0x00
    c.eax = R32(0x922030u);  // 00746031 mov eax, [0x00922030]
    if (c.eax != c.ebp) {  // 00746038 jz 0x0074603F
        c.eax = c.eax + 0x4u;  // 0074603A add eax, 0x04
        goto loc_00746041;  // 0074603D jmp 0x00746041
    }
    c.eax = 0u;  // 0074603F xor eax, eax
loc_00746041:
    c.esi = R32(c.eax);  // 00746041 mov esi, [eax]
    Push(c, 0xCu);  // 00746043 push 0x0C
    CallAt(c, R32(0x922928u), 0x0074604B);  // 00746045 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0074604B add esp, 0x04
    if (c.eax != c.ebp) {  // 00746050 jz 0x00746064
        W32(c.eax, 0x7F5BA0u);  // 00746052 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x745920u);  // 00746058 mov dword ptr [eax+0x04], 0x745920
        W32(c.eax + 0x8u, c.esi);  // 0074605F mov [eax+0x08], esi
        goto loc_00746066;  // 00746062 jmp 0x00746066
    }
    c.eax = 0u;  // 00746064 xor eax, eax
loc_00746066:
    Push(c, c.ebp);  // 00746066 push ebp
    Push(c, c.eax);  // 00746067 push eax
    Push(c, c.esi);  // 00746068 push esi
    Push(c, c.ebp);  // 00746069 push ebp
    Push(c, c.ebp);  // 0074606A push ebp
    Push(c, c.ebp);  // 0074606B push ebp
    CallAt(c, R32(0x92216Cu), 0x00746072);  // 0074606C call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00746072 add esp, 0x18
loc_00746075:
    c.ebx = R32(c.esp + 0x2Cu);  // 00746075 mov ebx, [esp+0x2C]
    ua = c.ebx; ub = c.ebp;
    W8(c.esp + 0x58u, uint8_t(0x0u));  // 0074607B mov byte ptr [esp+0x58], 0x00
    if (ua == ub) goto loc_007460A7;  // 00746080 jz 0x007460A7
    c.eax = R32(c.esp + 0x34u);  // 00746082 mov eax, [esp+0x34]
    c.edi = c.ebx + c.eax * 4;  // 00746086 lea edi, [ebx+eax*4]
    ua = c.ebx; ub = c.edi;
    c.esi = c.ebx;  // 0074608B mov esi, ebx
    if (ua == ub) goto loc_0074609E;  // 0074608D jz 0x0074609E
loc_00746090:
    c.ecx = c.esi;  // 00746090 mov ecx, esi
    CallAt(c, 0x0011D640, 0x00746097);  // 00746092 call 0x0011D640
    c.esi = c.esi + 0x4u;  // 00746097 add esi, 0x04
    if (c.esi != c.edi) goto loc_00746090;  // 0074609C jnz 0x00746090
loc_0074609E:
    Push(c, c.ebx);  // 0074609E push ebx
    CallAt(c, 0x002F5E10, 0x007460A4);  // 0074609F call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 007460A4 add esp, 0x04
loc_007460A7:
    c.eax = R32(c.esp + 0x20u);  // 007460A7 mov eax, [esp+0x20]
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x58u, 0xFFFFFFFFu);  // 007460AD mov dword ptr [esp+0x58], 0xFFFFFFFF
    if (ua != ub) {  // 007460B5 jz 0x007460C0
        Push(c, c.eax);  // 007460B7 push eax
        CallAt(c, 0x002F5E10, 0x007460BD);  // 007460B8 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 007460BD add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x50u);  // 007460C0 mov ecx, [esp+0x50]
    c.edi = Pop(c);  // 007460C4 pop edi
    c.esi = Pop(c);  // 007460C5 pop esi
    c.ebp = Pop(c);  // 007460C6 pop ebp
    W32(c.fs_base, c.ecx);  // 007460C7 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 007460CE pop ebx
    c.esp = c.esp + 0x4Cu;  // 007460CF add esp, 0x4C
    return Ret(c);  // 007460D2 ret
}

// BroLvl_eiledorf_Wait_GetEntArray_PtrVector_Assign_PROLOGUE_45C270_7497F0_cemetary_germans3 (0074AE00): calls Scr_Wait, BroLvl_eiledorf_GetEntArray_PtrVector_Assign_PROLOGUE_45C270_7497F0 ("cemetary_germans3"), the script interface's GScr_GetNode ("targetname", "kelly_event6_spot"), the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetNode ("targetname", "smith_event6_spot"), the script interface's GScr_SetGoalPosFromNode, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetNode ("targetname", "cemetery_wall_chain"), the script interface's GScr_SetGoalNode, the script interface's GScr_GetEntArray ("cemetery_wall_obj_spot"), the script interface's ScrEnt_GetOrigin, the script interface's Objective_SetOrigin, Scr_Wait, BroLvl_eiledorf_GetEntArray_PtrVector_Assign_PROLOGUE_45C270_7497F0 ("cemetary_germans4"), Scr_Wait, BroLvl_eiledorf_GetEntArray_PtrVector_Assign_PROLOGUE_45C270_749A00 ("cemetary_germans4"), the script interface's GScr_GetNode ("targetname", "last_cemetery_chain"), the script interface's GScr_SetGoalNode, the script interface's GScr_GetEntArray ("cemetery_last_obj_spot"), the script interface's ScrEnt_GetOrigin, the script interface's Objective_SetOrigin, BroLvl_eiledorf_GetEntArray_PtrVector_Assign_PROLOGUE_45C270_749A00 ("cemetary_germans4"), the script interface's GScr_SetGoalEntity (2 times), the script interface's GScr_GetNode ("targetname", "first_trench_chain1"), the script interface's GScr_SetGoalNode, Scr_WaitTill, Scr_Wait, BroLvl_eiledorf_GetEntArray_PtrVector_Assign_PROLOGUE_45C270_7497F0 ("trench1_germans"), the script interface's GScr_GetNode ("targetname", "first_trench_chain2"), the script interface's GScr_SetGoalNode, the script interface's GScr_PlaySoundWithNotify ("EIL_ADDL04_SMI_Aflakvierl"); sets to 1 the byte +0x50 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_eiledorf_Wait_GetEntArray_PtrVector_Assign_PROLOGUE_45C270_7497F0_cemetary_germans3(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 0074AE00 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0074AE06 push 0xFFFFFFFF
    Push(c, 0x36662Eu);  // 0074AE08 push 0x36662E
    Push(c, c.eax);  // 0074AE0D push eax
    W32(c.fs_base, c.esp);  // 0074AE0E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 0074AE15 sub esp, 0x28
    Push(c, c.ebx);  // 0074AE18 push ebx
    Push(c, c.ebp);  // 0074AE19 push ebp
    Push(c, c.esi);  // 0074AE1A push esi
    Push(c, c.edi);  // 0074AE1B push edi
    Push(c, 0x3F000000u);  // 0074AE1C push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x0074AE26);  // 0074AE21 call 0x0011E4F0
    c.esi = R32(0x922030u);  // 0074AE26 mov esi, [0x00922030]
    c.ebp = 0u;  // 0074AE2C xor ebp, ebp
    c.esp = c.esp + 0x4u;  // 0074AE2E add esp, 0x04
    if (c.esi != c.ebp) {  // 0074AE33 jz 0x0074AE3A
        c.esi = c.esi + 0x4u;  // 0074AE35 add esi, 0x04
        goto loc_0074AE3C;  // 0074AE38 jmp 0x0074AE3C
    }
    c.esi = 0u;  // 0074AE3A xor esi, esi
loc_0074AE3C:
    c.eax = 0x68CDEE5u;  // 0074AE3C mov eax, 0x68CDEE5
    Push(c, c.eax);  // 0074AE41 push eax
    Push(c, c.ecx);  // 0074AE42 push ecx
    W32(c.esp + 0x20u, c.esp);  // 0074AE43 mov [esp+0x20], esp
    c.eax = c.esp;  // 0074AE47 mov eax, esp
    Push(c, c.ecx);  // 0074AE49 push ecx
    c.ecx = c.esp;  // 0074AE4A mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 0074AE4C mov [esp+0x24], esp
    Push(c, 0x81F010u);  // 0074AE50 push 0x81F010
    W32(c.eax, 0x2u);  // 0074AE55 mov dword ptr [eax], 0x02
    CallAt(c, 0x0011EB50, 0x0074AE60);  // 0074AE5B call 0x0011EB50
    Push(c, c.ecx);  // 0074AE60 push ecx
    c.ecx = R32(c.esi);  // 0074AE61 mov ecx, [esi]
    c.eax = c.esp;  // 0074AE63 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0074AE65 mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 0074AE69 mov [eax], ecx
    CallAt(c, 0x007497F0, 0x0074AE70);  // 0074AE6B call 0x007497F0
    c.esp = c.esp + 0x10u;  // 0074AE70 add esp, 0x10
    Push(c, 0x82DDA8u);  // 0074AE73 push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 0074AE78 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0074AE81);  // 0074AE7C call 0x0011EB50
    Push(c, 0x81EFFCu);  // 0074AE81 push 0x81EFFC
    c.ecx = c.esp + 0x18u;  // 0074AE86 lea ecx, [esp+0x18]
    W32(c.esp + 0x44u, c.ebp);  // 0074AE8A mov [esp+0x44], ebp
    CallAt(c, 0x0011EB50, 0x0074AE93);  // 0074AE8E call 0x0011EB50
    Push(c, c.ebp);  // 0074AE93 push ebp
    Push(c, c.ebp);  // 0074AE94 push ebp
    c.edx = c.esp + 0x20u;  // 0074AE95 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0074AE99 push edx
    c.eax = c.esp + 0x20u;  // 0074AE9A lea eax, [esp+0x20]
    Push(c, c.eax);  // 0074AE9E push eax
    W8(c.esp + 0x50u, uint8_t(0x1u));  // 0074AE9F mov byte ptr [esp+0x50], 0x01
    CallAt(c, R32(0x9221CCu), 0x0074AEAA);  // 0074AEA4 call [0x009221CC]
    c.edi = c.edi | 0xFFFFFFFFu;  // 0074AEAA or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 0074AEAD add esp, 0x10
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x10u, c.eax);  // 0074AEB2 mov [esp+0x10], eax
    if (ua == ub) {  // 0074AEB6 jnz 0x0074AEBC
        W32(c.esp + 0x10u, c.ebp);  // 0074AEB8 mov [esp+0x10], ebp
    }
    c.ecx = R32(0x922030u);  // 0074AEBC mov ecx, [0x00922030]
    c.eax = R32(c.ecx + 0x848u);  // 0074AEC2 mov eax, [ecx+0x848]
    c.edx = c.esp + 0x10u;  // 0074AEC8 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0074AECC push edx
    Push(c, c.eax);  // 0074AECD push eax
    CallAt(c, R32(0x922688u), 0x0074AED4);  // 0074AECE call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0074AED4 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0074AED7 lea ecx, [esp+0x14]
    W8(c.esp + 0x40u, uint8_t(0x0u));  // 0074AEDB mov byte ptr [esp+0x40], 0x00
    CallAt(c, 0x0011D640, 0x0074AEE5);  // 0074AEE0 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 0074AEE5 lea ecx, [esp+0x18]
    W32(c.esp + 0x40u, c.edi);  // 0074AEE9 mov [esp+0x40], edi
    CallAt(c, 0x0011D640, 0x0074AEF2);  // 0074AEED call 0x0011D640
    Push(c, 0x82DDA8u);  // 0074AEF2 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0074AEF7 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0074AF00);  // 0074AEFB call 0x0011EB50
    Push(c, 0x81EFE8u);  // 0074AF00 push 0x81EFE8
    c.ecx = c.esp + 0x18u;  // 0074AF05 lea ecx, [esp+0x18]
    W32(c.esp + 0x44u, 0x2u);  // 0074AF09 mov dword ptr [esp+0x44], 0x02
    CallAt(c, 0x0011EB50, 0x0074AF16);  // 0074AF11 call 0x0011EB50
    Push(c, c.ebp);  // 0074AF16 push ebp
    Push(c, c.ebp);  // 0074AF17 push ebp
    c.eax = c.esp + 0x18u;  // 0074AF18 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0074AF1C push eax
    c.ecx = c.esp + 0x20u;  // 0074AF1D lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0074AF21 push ecx
    W8(c.esp + 0x50u, uint8_t(0x3u));  // 0074AF22 mov byte ptr [esp+0x50], 0x03
    CallAt(c, R32(0x9221CCu), 0x0074AF2D);  // 0074AF27 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0074AF2D add esp, 0x10
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x18u, c.eax);  // 0074AF32 mov [esp+0x18], eax
    if (ua == ub) {  // 0074AF36 jnz 0x0074AF3C
        W32(c.esp + 0x18u, c.ebp);  // 0074AF38 mov [esp+0x18], ebp
    }
    c.edx = R32(0x922030u);  // 0074AF3C mov edx, [0x00922030]
    c.eax = R32(c.edx + 0x908u);  // 0074AF42 mov eax, [edx+0x908]
    c.ecx = c.esp + 0x18u;  // 0074AF48 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0074AF4C push ecx
    Push(c, c.eax);  // 0074AF4D push eax
    CallAt(c, R32(0x922688u), 0x0074AF54);  // 0074AF4E call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0074AF54 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0074AF57 lea ecx, [esp+0x14]
    W8(c.esp + 0x40u, uint8_t(0x2u));  // 0074AF5B mov byte ptr [esp+0x40], 0x02
    CallAt(c, 0x0011D640, 0x0074AF65);  // 0074AF60 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0074AF65 lea ecx, [esp+0x10]
    W32(c.esp + 0x40u, c.edi);  // 0074AF69 mov [esp+0x40], edi
    CallAt(c, 0x0011D640, 0x0074AF72);  // 0074AF6D call 0x0011D640
    c.eax = R32(0x922030u);  // 0074AF72 mov eax, [0x00922030]
    if (c.eax != c.ebp) {  // 0074AF79 jz 0x0074AF80
        c.eax = c.eax + 0x4u;  // 0074AF7B add eax, 0x04
        goto loc_0074AF82;  // 0074AF7E jmp 0x0074AF82
    }
    c.eax = 0u;  // 0074AF80 xor eax, eax
loc_0074AF82:
    c.esi = R32(c.eax);  // 0074AF82 mov esi, [eax]
    Push(c, 0xCu);  // 0074AF84 push 0x0C
    CallAt(c, R32(0x922928u), 0x0074AF8C);  // 0074AF86 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0074AF8C add esp, 0x04
    if (c.eax != c.ebp) {  // 0074AF91 jz 0x0074AFA5
        W32(c.eax, 0x7F5BA0u);  // 0074AF93 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x73EDF0u);  // 0074AF99 mov dword ptr [eax+0x04], 0x73EDF0
        W32(c.eax + 0x8u, c.esi);  // 0074AFA0 mov [eax+0x08], esi
        goto loc_0074AFA7;  // 0074AFA3 jmp 0x0074AFA7
    }
    c.eax = 0u;  // 0074AFA5 xor eax, eax
loc_0074AFA7:
    Push(c, c.ebp);  // 0074AFA7 push ebp
    Push(c, c.eax);  // 0074AFA8 push eax
    Push(c, c.esi);  // 0074AFA9 push esi
    Push(c, c.ebp);  // 0074AFAA push ebp
    Push(c, c.ebp);  // 0074AFAB push ebp
    Push(c, c.ebp);  // 0074AFAC push ebp
    CallAt(c, R32(0x92216Cu), 0x0074AFB3);  // 0074AFAD call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0074AFB3 add esp, 0x18
    Push(c, 0x82DDA8u);  // 0074AFB6 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0074AFBB lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0074AFC4);  // 0074AFBF call 0x0011EB50
    c.ebx = 0x4u;  // 0074AFC4 mov ebx, 0x04
    Push(c, 0x81EFD4u);  // 0074AFC9 push 0x81EFD4
    c.ecx = c.esp + 0x18u;  // 0074AFCE lea ecx, [esp+0x18]
    W32(c.esp + 0x44u, c.ebx);  // 0074AFD2 mov [esp+0x44], ebx
    CallAt(c, 0x0011EB50, 0x0074AFDB);  // 0074AFD6 call 0x0011EB50
    Push(c, c.ebp);  // 0074AFDB push ebp
    Push(c, c.ebp);  // 0074AFDC push ebp
    c.edx = c.esp + 0x18u;  // 0074AFDD lea edx, [esp+0x18]
    Push(c, c.edx);  // 0074AFE1 push edx
    c.eax = c.esp + 0x20u;  // 0074AFE2 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0074AFE6 push eax
    W8(c.esp + 0x50u, uint8_t(0x5u));  // 0074AFE7 mov byte ptr [esp+0x50], 0x05
    CallAt(c, R32(0x9221CCu), 0x0074AFF2);  // 0074AFEC call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0074AFF2 add esp, 0x10
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x18u, c.eax);  // 0074AFF7 mov [esp+0x18], eax
    if (ua == ub) {  // 0074AFFB jnz 0x0074B001
        W32(c.esp + 0x18u, c.ebp);  // 0074AFFD mov [esp+0x18], ebp
    }
    c.edx = R32(0x922044u);  // 0074B001 mov edx, [0x00922044]
    c.ecx = c.esp + 0x18u;  // 0074B007 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0074B00B push ecx
    Push(c, c.edx);  // 0074B00C push edx
    CallAt(c, R32(0x922618u), 0x0074B013);  // 0074B00D call [0x00922618]
    c.esp = c.esp + 0x8u;  // 0074B013 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0074B016 lea ecx, [esp+0x14]
    W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 0074B01A mov byte ptr [esp+0x40], bl
    CallAt(c, 0x0011D640, 0x0074B023);  // 0074B01E call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0074B023 lea ecx, [esp+0x10]
    W32(c.esp + 0x40u, c.edi);  // 0074B027 mov [esp+0x40], edi
    CallAt(c, 0x0011D640, 0x0074B030);  // 0074B02B call 0x0011D640
    Push(c, 0x81EFBCu);  // 0074B030 push 0x81EFBC
    c.ecx = c.esp + 0x1Cu;  // 0074B035 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0074B03E);  // 0074B039 call 0x0011EB50
    Push(c, c.ebp);  // 0074B03E push ebp
    Push(c, c.ebp);  // 0074B03F push ebp
    Push(c, c.ebp);  // 0074B040 push ebp
    c.eax = c.esp + 0x24u;  // 0074B041 lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 0074B045 push 0xD786B4C
    Push(c, c.eax);  // 0074B04A push eax
    W32(c.esp + 0x54u, 0x6u);  // 0074B04B mov dword ptr [esp+0x54], 0x06
    CallAt(c, R32(0x9221C4u), 0x0074B059);  // 0074B053 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0074B059 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 0074B05C lea ecx, [esp+0x18]
    c.esi = c.eax;  // 0074B060 mov esi, eax
    W32(c.esp + 0x40u, c.edi);  // 0074B062 mov [esp+0x40], edi
    CallAt(c, 0x0011D640, 0x0074B06B);  // 0074B066 call 0x0011D640
    c.ecx = c.esp + 0x2Cu;  // 0074B06B lea ecx, [esp+0x2C]
    Push(c, c.esi);  // 0074B06F push esi
    Push(c, c.ecx);  // 0074B070 push ecx
    CallAt(c, R32(0x922B20u), 0x0074B077);  // 0074B071 call [0x00922B20]
    c.edx = R32(c.eax);  // 0074B077 mov edx, [eax]
    W32(c.esp + 0x28u, c.edx);  // 0074B079 mov [esp+0x28], edx
    c.ecx = R32(c.eax + 0x4u);  // 0074B07D mov ecx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.ecx);  // 0074B080 mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x8u);  // 0074B084 mov edx, [eax+0x08]
    c.eax = c.esp + 0x28u;  // 0074B087 lea eax, [esp+0x28]
    Push(c, c.eax);  // 0074B08B push eax
    Push(c, 0x2u);  // 0074B08C push 0x02
    W32(c.esp + 0x38u, c.edx);  // 0074B08E mov [esp+0x38], edx
    CallAt(c, R32(0x9222CCu), 0x0074B098);  // 0074B092 call [0x009222CC]
    Push(c, 0x3F000000u);  // 0074B098 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x0074B0A2);  // 0074B09D call 0x0011E4F0
    c.eax = R32(0x922030u);  // 0074B0A2 mov eax, [0x00922030]
    c.esp = c.esp + 0x14u;  // 0074B0A7 add esp, 0x14
    if (c.eax != c.ebp) {  // 0074B0AC jz 0x0074B0B3
        c.esi = c.eax + 0x4u;  // 0074B0AE lea esi, [eax+0x04]
        goto loc_0074B0B5;  // 0074B0B1 jmp 0x0074B0B5
    }
    c.esi = 0u;  // 0074B0B3 xor esi, esi
loc_0074B0B5:
    c.eax = 0x48CDEE5u;  // 0074B0B5 mov eax, 0x48CDEE5
    Push(c, c.eax);  // 0074B0BA push eax
    Push(c, c.ecx);  // 0074B0BB push ecx
    W32(c.esp + 0x20u, c.esp);  // 0074B0BC mov [esp+0x20], esp
    c.eax = c.esp;  // 0074B0C0 mov eax, esp
    Push(c, c.ecx);  // 0074B0C2 push ecx
    c.ecx = c.esp;  // 0074B0C3 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 0074B0C5 mov [esp+0x24], esp
    Push(c, 0x81EFA8u);  // 0074B0C9 push 0x81EFA8
    W32(c.eax, 0x2u);  // 0074B0CE mov dword ptr [eax], 0x02
    CallAt(c, 0x0011EB50, 0x0074B0D9);  // 0074B0D4 call 0x0011EB50
    Push(c, c.ecx);  // 0074B0D9 push ecx
    c.ecx = R32(c.esi);  // 0074B0DA mov ecx, [esi]
    c.eax = c.esp;  // 0074B0DC mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0074B0DE mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 0074B0E2 mov [eax], ecx
    CallAt(c, 0x007497F0, 0x0074B0E9);  // 0074B0E4 call 0x007497F0
    Push(c, 0x3F800000u);  // 0074B0E9 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0074B0F3);  // 0074B0EE call 0x0011E4F0
    c.eax = R32(0x922030u);  // 0074B0F3 mov eax, [0x00922030]
    c.esp = c.esp + 0x14u;  // 0074B0F8 add esp, 0x14
    if (c.eax != c.ebp) {  // 0074B0FD jz 0x0074B104
        c.esi = c.eax + 0x4u;  // 0074B0FF lea esi, [eax+0x04]
        goto loc_0074B106;  // 0074B102 jmp 0x0074B106
    }
    c.esi = 0u;  // 0074B104 xor esi, esi
loc_0074B106:
    Push(c, c.ecx);  // 0074B106 push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 0074B107 mov [esp+0x1C], esp
    c.eax = c.esp;  // 0074B10B mov eax, esp
    Push(c, c.ecx);  // 0074B10D push ecx
    c.ecx = c.esp;  // 0074B10E mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0074B110 mov [esp+0x20], esp
    Push(c, 0x81EFA8u);  // 0074B114 push 0x81EFA8
    W32(c.eax, c.ebx);  // 0074B119 mov [eax], ebx
    CallAt(c, 0x0011EB50, 0x0074B120);  // 0074B11B call 0x0011EB50
    c.edx = R32(c.esi);  // 0074B120 mov edx, [esi]
    Push(c, c.ecx);  // 0074B122 push ecx
    c.eax = c.esp;  // 0074B123 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0074B125 mov [esp+0x24], esp
    W32(c.eax, c.edx);  // 0074B129 mov [eax], edx
    CallAt(c, 0x00749A00, 0x0074B130);  // 0074B12B call 0x00749A00
    c.esp = c.esp + 0xCu;  // 0074B130 add esp, 0x0C
    Push(c, 0x82DDA8u);  // 0074B133 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0074B138 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0074B141);  // 0074B13C call 0x0011EB50
    c.ebx = 0x7u;  // 0074B141 mov ebx, 0x07
    Push(c, 0x81EF94u);  // 0074B146 push 0x81EF94
    c.ecx = c.esp + 0x18u;  // 0074B14B lea ecx, [esp+0x18]
    W32(c.esp + 0x44u, c.ebx);  // 0074B14F mov [esp+0x44], ebx
    CallAt(c, 0x0011EB50, 0x0074B158);  // 0074B153 call 0x0011EB50
    Push(c, c.ebp);  // 0074B158 push ebp
    Push(c, c.ebp);  // 0074B159 push ebp
    c.eax = c.esp + 0x18u;  // 0074B15A lea eax, [esp+0x18]
    Push(c, c.eax);  // 0074B15E push eax
    c.ecx = c.esp + 0x20u;  // 0074B15F lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0074B163 push ecx
    W8(c.esp + 0x50u, uint8_t(0x8u));  // 0074B164 mov byte ptr [esp+0x50], 0x08
    CallAt(c, R32(0x9221CCu), 0x0074B16F);  // 0074B169 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0074B16F add esp, 0x10
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x18u, c.eax);  // 0074B174 mov [esp+0x18], eax
    if (ua == ub) {  // 0074B178 jnz 0x0074B17E
        W32(c.esp + 0x18u, c.ebp);  // 0074B17A mov [esp+0x18], ebp
    }
    c.eax = R32(0x922044u);  // 0074B17E mov eax, [0x00922044]
    c.edx = c.esp + 0x18u;  // 0074B183 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0074B187 push edx
    Push(c, c.eax);  // 0074B188 push eax
    CallAt(c, R32(0x922618u), 0x0074B18F);  // 0074B189 call [0x00922618]
    c.esp = c.esp + 0x8u;  // 0074B18F add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0074B192 lea ecx, [esp+0x14]
    W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 0074B196 mov byte ptr [esp+0x40], bl
    CallAt(c, 0x0011D640, 0x0074B19F);  // 0074B19A call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0074B19F lea ecx, [esp+0x10]
    W32(c.esp + 0x40u, c.edi);  // 0074B1A3 mov [esp+0x40], edi
    CallAt(c, 0x0011D640, 0x0074B1AC);  // 0074B1A7 call 0x0011D640
    Push(c, 0x81EF7Cu);  // 0074B1AC push 0x81EF7C
    c.ecx = c.esp + 0x1Cu;  // 0074B1B1 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0074B1BA);  // 0074B1B5 call 0x0011EB50
    Push(c, c.ebp);  // 0074B1BA push ebp
    Push(c, c.ebp);  // 0074B1BB push ebp
    Push(c, c.ebp);  // 0074B1BC push ebp
    c.ecx = c.esp + 0x24u;  // 0074B1BD lea ecx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 0074B1C1 push 0xD786B4C
    Push(c, c.ecx);  // 0074B1C6 push ecx
    W32(c.esp + 0x54u, 0x9u);  // 0074B1C7 mov dword ptr [esp+0x54], 0x09
    CallAt(c, R32(0x9221C4u), 0x0074B1D5);  // 0074B1CF call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0074B1D5 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 0074B1D8 lea ecx, [esp+0x18]
    c.esi = c.eax;  // 0074B1DC mov esi, eax
    W32(c.esp + 0x40u, c.edi);  // 0074B1DE mov [esp+0x40], edi
    CallAt(c, 0x0011D640, 0x0074B1E7);  // 0074B1E2 call 0x0011D640
    c.edx = c.esp + 0x2Cu;  // 0074B1E7 lea edx, [esp+0x2C]
    Push(c, c.esi);  // 0074B1EB push esi
    Push(c, c.edx);  // 0074B1EC push edx
    CallAt(c, R32(0x922B20u), 0x0074B1F3);  // 0074B1ED call [0x00922B20]
    c.ecx = R32(c.eax);  // 0074B1F3 mov ecx, [eax]
    W32(c.esp + 0x28u, c.ecx);  // 0074B1F5 mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x4u);  // 0074B1F9 mov edx, [eax+0x04]
    c.ecx = c.esp + 0x28u;  // 0074B1FC lea ecx, [esp+0x28]
    W32(c.esp + 0x2Cu, c.edx);  // 0074B200 mov [esp+0x2C], edx
    c.eax = R32(c.eax + 0x8u);  // 0074B204 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 0074B207 push ecx
    Push(c, 0x2u);  // 0074B208 push 0x02
    W32(c.esp + 0x38u, c.eax);  // 0074B20A mov [esp+0x38], eax
    CallAt(c, R32(0x9222CCu), 0x0074B214);  // 0074B20E call [0x009222CC]
    c.eax = R32(0x922030u);  // 0074B214 mov eax, [0x00922030]
    c.esp = c.esp + 0x10u;  // 0074B219 add esp, 0x10
    if (c.eax != c.ebp) {  // 0074B21E jz 0x0074B225
        c.esi = c.eax + 0x4u;  // 0074B220 lea esi, [eax+0x04]
        goto loc_0074B227;  // 0074B223 jmp 0x0074B227
    }
    c.esi = 0u;  // 0074B225 xor esi, esi
loc_0074B227:
    Push(c, c.ecx);  // 0074B227 push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 0074B228 mov [esp+0x1C], esp
    c.eax = c.esp;  // 0074B22C mov eax, esp
    Push(c, c.ecx);  // 0074B22E push ecx
    c.ecx = c.esp;  // 0074B22F mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0074B231 mov [esp+0x20], esp
    Push(c, 0x81EFA8u);  // 0074B235 push 0x81EFA8
    W32(c.eax, 0x3u);  // 0074B23A mov dword ptr [eax], 0x03
    CallAt(c, 0x0011EB50, 0x0074B245);  // 0074B240 call 0x0011EB50
    c.edx = R32(c.esi);  // 0074B245 mov edx, [esi]
    Push(c, c.ecx);  // 0074B247 push ecx
    c.eax = c.esp;  // 0074B248 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0074B24A mov [esp+0x24], esp
    W32(c.eax, c.edx);  // 0074B24E mov [eax], edx
    CallAt(c, 0x00749A00, 0x0074B255);  // 0074B250 call 0x00749A00
    c.eax = R32(0x922030u);  // 0074B255 mov eax, [0x00922030]
    c.ecx = R32(0x922044u);  // 0074B25A mov ecx, [0x00922044]
    c.eax = R32(c.eax + 0x908u);  // 0074B260 mov eax, [eax+0x908]
    Push(c, c.ecx);  // 0074B266 push ecx
    Push(c, c.eax);  // 0074B267 push eax
    CallAt(c, R32(0x92268Cu), 0x0074B26E);  // 0074B268 call [0x0092268C]
    c.edx = R32(0x922030u);  // 0074B26E mov edx, [0x00922030]
    c.ecx = R32(0x922044u);  // 0074B274 mov ecx, [0x00922044]
    c.eax = R32(c.edx + 0x848u);  // 0074B27A mov eax, [edx+0x848]
    Push(c, c.ecx);  // 0074B280 push ecx
    Push(c, c.eax);  // 0074B281 push eax
    CallAt(c, R32(0x92268Cu), 0x0074B288);  // 0074B282 call [0x0092268C]
    c.esp = c.esp + 0x1Cu;  // 0074B288 add esp, 0x1C
    Push(c, 0x82DDA8u);  // 0074B28B push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0074B290 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0074B299);  // 0074B294 call 0x0011EB50
    c.ebx = 0xAu;  // 0074B299 mov ebx, 0x0A
    Push(c, 0x81EF68u);  // 0074B29E push 0x81EF68
    c.ecx = c.esp + 0x18u;  // 0074B2A3 lea ecx, [esp+0x18]
    W32(c.esp + 0x44u, c.ebx);  // 0074B2A7 mov [esp+0x44], ebx
    CallAt(c, 0x0011EB50, 0x0074B2B0);  // 0074B2AB call 0x0011EB50
    Push(c, c.ebp);  // 0074B2B0 push ebp
    Push(c, c.ebp);  // 0074B2B1 push ebp
    c.edx = c.esp + 0x18u;  // 0074B2B2 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0074B2B6 push edx
    c.eax = c.esp + 0x20u;  // 0074B2B7 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0074B2BB push eax
    W8(c.esp + 0x50u, uint8_t(0xBu));  // 0074B2BC mov byte ptr [esp+0x50], 0x0B
    CallAt(c, R32(0x9221CCu), 0x0074B2C7);  // 0074B2C1 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0074B2C7 add esp, 0x10
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x18u, c.eax);  // 0074B2CC mov [esp+0x18], eax
    if (ua == ub) {  // 0074B2D0 jnz 0x0074B2D6
        W32(c.esp + 0x18u, c.ebp);  // 0074B2D2 mov [esp+0x18], ebp
    }
    c.edx = R32(0x922044u);  // 0074B2D6 mov edx, [0x00922044]
    c.ecx = c.esp + 0x18u;  // 0074B2DC lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0074B2E0 push ecx
    Push(c, c.edx);  // 0074B2E1 push edx
    CallAt(c, R32(0x922618u), 0x0074B2E8);  // 0074B2E2 call [0x00922618]
    c.esp = c.esp + 0x8u;  // 0074B2E8 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0074B2EB lea ecx, [esp+0x14]
    W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 0074B2EF mov byte ptr [esp+0x40], bl
    CallAt(c, 0x0011D640, 0x0074B2F8);  // 0074B2F3 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0074B2F8 lea ecx, [esp+0x10]
    W32(c.esp + 0x40u, c.edi);  // 0074B2FC mov [esp+0x40], edi
    CallAt(c, 0x0011D640, 0x0074B305);  // 0074B300 call 0x0011D640
    c.eax = R32(0x922030u);  // 0074B305 mov eax, [0x00922030]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x9A9u)));  // 0074B30A mov cl, byte ptr [eax+0x9A9]
    if ((c.ecx & 0xFF) == 0) {  // 0074B312 jnz 0x0074B32E
        c.eax = R32(c.eax + 0x4u);  // 0074B314 mov eax, [eax+0x04]
        c.ecx = 0xA2158348u;  // 0074B317 mov ecx, 0xA2158348
        Push(c, c.ecx);  // 0074B31C push ecx
        Push(c, c.ecx);  // 0074B31D push ecx
        c.ecx = c.esp;  // 0074B31E mov ecx, esp
        W32(c.esp + 0x20u, c.esp);  // 0074B320 mov [esp+0x20], esp
        W32(c.ecx, c.eax);  // 0074B324 mov [ecx], eax
        CallAt(c, 0x0011E570, 0x0074B32B);  // 0074B326 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 0074B32B add esp, 0x08
    }
    Push(c, 0x3E4CCCCDu);  // 0074B32E push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x0074B338);  // 0074B333 call 0x0011E4F0
    c.esi = R32(0x922030u);  // 0074B338 mov esi, [0x00922030]
    c.esp = c.esp + 0x4u;  // 0074B33E add esp, 0x04
    if (c.esi != c.ebp) {  // 0074B343 jz 0x0074B34A
        c.esi = c.esi + 0x4u;  // 0074B345 add esi, 0x04
        goto loc_0074B34C;  // 0074B348 jmp 0x0074B34C
    }
    c.esi = 0u;  // 0074B34A xor esi, esi
loc_0074B34C:
    c.eax = 0xEF063DC6u;  // 0074B34C mov eax, 0xEF063DC6
    Push(c, c.eax);  // 0074B351 push eax
    Push(c, c.ecx);  // 0074B352 push ecx
    W32(c.esp + 0x20u, c.esp);  // 0074B353 mov [esp+0x20], esp
    c.eax = c.esp;  // 0074B357 mov eax, esp
    Push(c, c.ecx);  // 0074B359 push ecx
    c.ecx = c.esp;  // 0074B35A mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 0074B35C mov [esp+0x24], esp
    Push(c, 0x81EF58u);  // 0074B360 push 0x81EF58
    W32(c.eax, 0x2u);  // 0074B365 mov dword ptr [eax], 0x02
    CallAt(c, 0x0011EB50, 0x0074B370);  // 0074B36B call 0x0011EB50
    Push(c, c.ecx);  // 0074B370 push ecx
    c.ecx = R32(c.esi);  // 0074B371 mov ecx, [esi]
    c.eax = c.esp;  // 0074B373 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0074B375 mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 0074B379 mov [eax], ecx
    CallAt(c, 0x007497F0, 0x0074B380);  // 0074B37B call 0x007497F0
    c.esp = c.esp + 0x10u;  // 0074B380 add esp, 0x10
    Push(c, 0x82DDA8u);  // 0074B383 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0074B388 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0074B391);  // 0074B38C call 0x0011EB50
    Push(c, 0x81EF44u);  // 0074B391 push 0x81EF44
    c.ecx = c.esp + 0x18u;  // 0074B396 lea ecx, [esp+0x18]
    W32(c.esp + 0x44u, 0xCu);  // 0074B39A mov dword ptr [esp+0x44], 0x0C
    CallAt(c, 0x0011EB50, 0x0074B3A7);  // 0074B3A2 call 0x0011EB50
    Push(c, c.ebp);  // 0074B3A7 push ebp
    Push(c, c.ebp);  // 0074B3A8 push ebp
    c.edx = c.esp + 0x18u;  // 0074B3A9 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0074B3AD push edx
    c.eax = c.esp + 0x20u;  // 0074B3AE lea eax, [esp+0x20]
    Push(c, c.eax);  // 0074B3B2 push eax
    W8(c.esp + 0x50u, uint8_t(0xDu));  // 0074B3B3 mov byte ptr [esp+0x50], 0x0D
    CallAt(c, R32(0x9221CCu), 0x0074B3BE);  // 0074B3B8 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0074B3BE add esp, 0x10
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x18u, c.eax);  // 0074B3C3 mov [esp+0x18], eax
    if (ua == ub) {  // 0074B3C7 jnz 0x0074B3CD
        W32(c.esp + 0x18u, c.ebp);  // 0074B3C9 mov [esp+0x18], ebp
    }
    c.edx = R32(0x922044u);  // 0074B3CD mov edx, [0x00922044]
    c.ecx = c.esp + 0x18u;  // 0074B3D3 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0074B3D7 push ecx
    Push(c, c.edx);  // 0074B3D8 push edx
    CallAt(c, R32(0x922618u), 0x0074B3DF);  // 0074B3D9 call [0x00922618]
    c.esp = c.esp + 0x8u;  // 0074B3DF add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0074B3E2 lea ecx, [esp+0x14]
    W8(c.esp + 0x40u, uint8_t(0xCu));  // 0074B3E6 mov byte ptr [esp+0x40], 0x0C
    CallAt(c, 0x0011D640, 0x0074B3F0);  // 0074B3EB call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0074B3F0 lea ecx, [esp+0x10]
    W32(c.esp + 0x40u, c.edi);  // 0074B3F4 mov [esp+0x40], edi
    CallAt(c, 0x0011D640, 0x0074B3FD);  // 0074B3F8 call 0x0011D640
    Push(c, 0x81EF28u);  // 0074B3FD push 0x81EF28
    c.ecx = c.esp + 0x20u;  // 0074B402 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0074B40B);  // 0074B406 call 0x0011EB50
    c.eax = R32(0x922030u);  // 0074B40B mov eax, [0x00922030]
    c.eax = R32(c.eax + 0x908u);  // 0074B410 mov eax, [eax+0x908]
    Push(c, c.ebp);  // 0074B416 push ebp
    Push(c, c.ebp);  // 0074B417 push ebp
    c.ecx = c.esp + 0x24u;  // 0074B418 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0074B41C push ecx
    Push(c, c.eax);  // 0074B41D push eax
    W32(c.esp + 0x50u, 0xEu);  // 0074B41E mov dword ptr [esp+0x50], 0x0E
    CallAt(c, R32(0x92220Cu), 0x0074B42C);  // 0074B426 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0074B42C add esp, 0x10
    c.ecx = c.esp + 0x1Cu;  // 0074B42F lea ecx, [esp+0x1C]
    W32(c.esp + 0x40u, c.edi);  // 0074B433 mov [esp+0x40], edi
    CallAt(c, 0x0011D640, 0x0074B43C);  // 0074B437 call 0x0011D640
    c.ecx = R32(c.esp + 0x38u);  // 0074B43C mov ecx, [esp+0x38]
    c.edi = Pop(c);  // 0074B440 pop edi
    c.esi = Pop(c);  // 0074B441 pop esi
    c.ebp = Pop(c);  // 0074B442 pop ebp
    W32(c.fs_base, c.ecx);  // 0074B443 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0074B44A pop ebx
    c.esp = c.esp + 0x34u;  // 0074B44B add esp, 0x34
    return Ret(c);  // 0074B44E ret
}

// BroLvl_eilendorf_Trench1Bunker1 (0074B450): calls Scr_WaitTill, Scr_StartThread_ent_str_PROLOGUE ("nb_walk1"), BroLvl_eiledorf_DamageAliveInArray ("cemetary_germans3"), Scr_GetEntArray ("trench1_spawner2"), DynArray_Resize, the script interface's GScr_ForceSpawn, the script interface's ScrEnt_SetTargetname ("trench1_spawner2_guy"), Scr_Wait, Scr_GetEntArray ("bunker1_mg"), DynArray_Resize (2 times), the script interface's GScr_IsAlive, DynArray_Resize, the script interface's Scr_ActorStopUseTurret, DynArray_Resize ("trench1_mg"), the script interface's ScrEnt_SetTargetname, DynArray_Resize ("bunker1_germans"), the script interface's ScrEnt_SetGroupname, DynArray_Resize, the script interface's ScrSentient_SetFloat_18, the script interface's GScr_GetNode ("targetname", "trench1_mg_cover_spot"), DynArray_Resize, the script interface's GScr_SetGoalPosFromNode, Scr_Wait, BroLvl_eiledorf_GetEntArray_PtrVector_Assign_PROLOGUE_45C270_7497F0 ("trench1_germans"), BroLvl_eiledorf_GetEntArray_PtrVector_Assign_PROLOGUE_45C270_7497F0 ("bunker1_germans"), Scr_HashName ("bunker1_clear"), the script interface's Scr_QueueNotify, Scr_Free (notify hashes 0xFFFFFFFF, 0x3DCCCCCD, 0x43000000); sets to 1 the bytes +0x58, +0x941 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_eilendorf_Trench1Bunker1(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0074B450 push 0xFFFFFFFF
    Push(c, 0x366680u);  // 0074B452 push 0x366680
    c.eax = R32(c.fs_base);  // 0074B457 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0074B45D push eax
    W32(c.fs_base, c.esp);  // 0074B45E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 0074B465 sub esp, 0x24
    Push(c, c.ebx);  // 0074B468 push ebx
    Push(c, c.ebp);  // 0074B469 push ebp
    c.ebp = 0u;  // 0074B46A xor ebp, ebp
    Push(c, c.esi);  // 0074B46C push esi
    Push(c, c.edi);  // 0074B46D push edi
    W32(c.esp + 0x28u, c.ebp);  // 0074B46E mov [esp+0x28], ebp
    W32(c.esp + 0x2Cu, c.ebp);  // 0074B472 mov [esp+0x2C], ebp
    W32(c.esp + 0x30u, c.ebp);  // 0074B476 mov [esp+0x30], ebp
    c.eax = R32(0x922030u);  // 0074B47A mov eax, [0x00922030]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x942u)));  // 0074B47F mov cl, byte ptr [eax+0x942]
    ua = (c.ecx & 0xFF);
    W32(c.esp + 0x3Cu, c.ebp);  // 0074B487 mov [esp+0x3C], ebp
    if (ua == 0) {  // 0074B48B jnz 0x0074B4AC
        c.eax = R32(c.eax + 0x4u);  // 0074B48D mov eax, [eax+0x04]
        c.ecx = 0x3B395827u;  // 0074B490 mov ecx, 0x3B395827
        Push(c, c.ecx);  // 0074B495 push ecx
        Push(c, c.ecx);  // 0074B496 push ecx
        c.ecx = c.esp;  // 0074B497 mov ecx, esp
        W32(c.esp + 0x28u, c.esp);  // 0074B499 mov [esp+0x28], esp
        W32(c.ecx, c.eax);  // 0074B49D mov [ecx], eax
        CallAt(c, 0x0011E570, 0x0074B4A4);  // 0074B49F call 0x0011E570
        c.eax = R32(0x922030u);  // 0074B4A4 mov eax, [0x00922030]
        c.esp = c.esp + 0x8u;  // 0074B4A9 add esp, 0x08
    }
    LoadSS(c, 0, R32(0x83ECD0u));  // 0074B4AC movss xmm0, dword ptr [0x0083ECD0]
    W32(c.eax + 0x99Cu, c.xmm[0].u[0]);  // 0074B4B4 movss [eax+0x99C], xmm0
    c.ecx = R32(0x922030u);  // 0074B4BC mov ecx, [0x00922030]
    LoadSS(c, 0, R32(0x83EB98u));  // 0074B4C2 movss xmm0, dword ptr [0x0083EB98]
    W32(c.ecx + 0x888u, c.xmm[0].u[0]);  // 0074B4CA movss [ecx+0x888], xmm0
    c.edx = R32(0x922030u);  // 0074B4D2 mov edx, [0x00922030]
    LoadSS(c, 0, R32(0x8137B0u));  // 0074B4D8 movss xmm0, dword ptr [0x008137B0]
    W32(c.edx + 0x97Cu, c.xmm[0].u[0]);  // 0074B4E0 movss [edx+0x97C], xmm0
    c.eax = R32(0x922030u);  // 0074B4E8 mov eax, [0x00922030]
    if (c.eax != c.ebp) {  // 0074B4EF jz 0x0074B4F6
        c.esi = c.eax + 0x4u;  // 0074B4F1 lea esi, [eax+0x04]
        goto loc_0074B4F8;  // 0074B4F4 jmp 0x0074B4F8
    }
    c.esi = 0u;  // 0074B4F6 xor esi, esi
loc_0074B4F8:
    Push(c, 0x81F090u);  // 0074B4F8 push 0x81F090
    c.ecx = c.esp + 0x24u;  // 0074B4FD lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x0074B506);  // 0074B501 call 0x0011EB50
    Push(c, c.eax);  // 0074B506 push eax
    Push(c, c.ecx);  // 0074B507 push ecx
    c.ecx = R32(c.esi);  // 0074B508 mov ecx, [esi]
    c.eax = c.esp;  // 0074B50A mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0074B50C mov [esp+0x24], esp
    Push(c, 0x74A330u);  // 0074B510 push 0x74A330
    Push(c, c.ebp);  // 0074B515 push ebp
    Push(c, c.ebp);  // 0074B516 push ebp
    Push(c, c.ebp);  // 0074B517 push ebp
    Push(c, c.ebp);  // 0074B518 push ebp
    W8(c.esp + 0x58u, uint8_t(0x1u));  // 0074B519 mov byte ptr [esp+0x58], 0x01
    W32(c.eax, c.ecx);  // 0074B51E mov [eax], ecx
    CallAt(c, 0x0045A7C0, 0x0074B525);  // 0074B520 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 0074B525 add esp, 0x1C
    c.ecx = c.esp + 0x20u;  // 0074B528 lea ecx, [esp+0x20]
    W8(c.esp + 0x3Cu, uint8_t(0x0u));  // 0074B52C mov byte ptr [esp+0x3C], 0x00
    CallAt(c, 0x0011D640, 0x0074B536);  // 0074B531 call 0x0011D640
    Push(c, c.ecx);  // 0074B536 push ecx
    c.ecx = c.esp;  // 0074B537 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 0074B539 mov [esp+0x24], esp
    Push(c, 0x81F010u);  // 0074B53D push 0x81F010
    CallAt(c, 0x0011EB50, 0x0074B547);  // 0074B542 call 0x0011EB50
    CallAt(c, 0x00749AE0, 0x0074B54C);  // 0074B547 call 0x00749AE0
    c.esp = c.esp + 0x4u;  // 0074B54C add esp, 0x04
    Push(c, 0x81F07Cu);  // 0074B54F push 0x81F07C
    c.ecx = c.esp + 0x14u;  // 0074B554 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0074B55D);  // 0074B558 call 0x0011EB50
    Push(c, c.ebp);  // 0074B55D push ebp
    c.edx = c.esp + 0x2Cu;  // 0074B55E lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0074B562 push edx
    c.eax = 0xD786B4Cu;  // 0074B563 mov eax, 0xD786B4C
    Push(c, c.eax);  // 0074B568 push eax
    c.eax = c.esp + 0x1Cu;  // 0074B569 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0074B56D push eax
    W8(c.esp + 0x4Cu, uint8_t(0x2u));  // 0074B56E mov byte ptr [esp+0x4C], 0x02
    CallAt(c, 0x0011F5D0, 0x0074B578);  // 0074B573 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0074B578 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 0074B57B lea ecx, [esp+0x10]
    W8(c.esp + 0x3Cu, uint8_t(0x0u));  // 0074B57F mov byte ptr [esp+0x3C], 0x00
    CallAt(c, 0x0011D640, 0x0074B589);  // 0074B584 call 0x0011D640
    c.ecx = R32(c.esp + 0x30u);  // 0074B589 mov ecx, [esp+0x30]
    c.eax = 0u;  // 0074B58D xor eax, eax
    c.esi = 0u;  // 0074B58F xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 0074B593 setnle al
    if (c.eax == c.ebp) goto loc_0074B61F;  // 0074B598 jz 0x0074B61F
    SetLow8(c.ebx, 0x3u);  // 0074B59E mov bl, 0x03
loc_0074B5A0:
    if (c.esi < c.ecx) {  // 0074B5A2 jnb 0x0074B5AD
        c.ecx = R32(c.esp + 0x28u);  // 0074B5A4 mov ecx, [esp+0x28]
        c.eax = c.ecx + c.esi * 4;  // 0074B5A8 lea eax, [ecx+esi*4]
        goto loc_0074B5C5;  // 0074B5AB jmp 0x0074B5C5
    }
    c.eax = c.esi + 0x1u;  // 0074B5AD lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 0074B5B0 lea edx, [eax+0x03]
    Push(c, c.edx);  // 0074B5B3 push edx
    Push(c, c.eax);  // 0074B5B4 push eax
    c.ecx = c.esp + 0x30u;  // 0074B5B5 lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x0074B5BE);  // 0074B5B9 call 0x00015A90
    c.eax = R32(c.esp + 0x28u);  // 0074B5BE mov eax, [esp+0x28]
    c.eax = c.eax + c.esi * 4;  // 0074B5C2 lea eax, [eax+esi*4]
loc_0074B5C5:
    c.eax = R32(c.eax);  // 0074B5C5 mov eax, [eax]
    Push(c, c.ebp);  // 0074B5C7 push ebp
    Push(c, c.eax);  // 0074B5C8 push eax
    CallAt(c, R32(0x922520u), 0x0074B5CF);  // 0074B5C9 call [0x00922520]
    c.esp = c.esp + 0x8u;  // 0074B5CF add esp, 0x08
    Push(c, 0x81F064u);  // 0074B5D2 push 0x81F064
    c.ecx = c.esp + 0x14u;  // 0074B5D7 lea ecx, [esp+0x14]
    c.edi = c.eax;  // 0074B5DB mov edi, eax
    CallAt(c, 0x0011EB50, 0x0074B5E2);  // 0074B5DD call 0x0011EB50
    Push(c, c.ecx);  // 0074B5E2 push ecx
    c.edx = c.esp + 0x14u;  // 0074B5E3 lea edx, [esp+0x14]
    c.ecx = c.esp;  // 0074B5E7 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 0074B5E9 mov [esp+0x24], esp
    Push(c, c.edx);  // 0074B5ED push edx
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 0074B5EE mov byte ptr [esp+0x44], bl
    CallAt(c, 0x0011D5E0, 0x0074B5F7);  // 0074B5F2 call 0x0011D5E0
    Push(c, c.edi);  // 0074B5F7 push edi
    CallAt(c, R32(0x922B54u), 0x0074B5FE);  // 0074B5F8 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 0074B5FE add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0074B601 lea ecx, [esp+0x10]
    W8(c.esp + 0x3Cu, uint8_t(0x0u));  // 0074B605 mov byte ptr [esp+0x3C], 0x00
    CallAt(c, 0x0011D640, 0x0074B60F);  // 0074B60A call 0x0011D640
    c.ecx = R32(c.esp + 0x30u);  // 0074B60F mov ecx, [esp+0x30]
    c.esi = c.esi + 1u;  // 0074B613 inc esi
    c.eax = 0u;  // 0074B614 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 0074B618 setl al
    if (c.eax != c.ebp) goto loc_0074B5A0;  // 0074B61D jnz 0x0074B5A0
loc_0074B61F:
    Push(c, 0x3DCCCCCDu);  // 0074B61F push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x0074B629);  // 0074B624 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0074B629 add esp, 0x04
    Push(c, 0x81F058u);  // 0074B62C push 0x81F058
    c.ecx = c.esp + 0x14u;  // 0074B631 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0074B63A);  // 0074B635 call 0x0011EB50
    Push(c, c.ebp);  // 0074B63A push ebp
    c.ecx = c.esp + 0x2Cu;  // 0074B63B lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0074B63F push ecx
    c.eax = 0x2D36ED4Eu;  // 0074B640 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 0074B645 push eax
    c.edx = c.esp + 0x1Cu;  // 0074B646 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0074B64A push edx
    W8(c.esp + 0x4Cu, uint8_t(0x4u));  // 0074B64B mov byte ptr [esp+0x4C], 0x04
    CallAt(c, 0x0011F5D0, 0x0074B655);  // 0074B650 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0074B655 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 0074B658 lea ecx, [esp+0x10]
    W8(c.esp + 0x3Cu, uint8_t(0x0u));  // 0074B65C mov byte ptr [esp+0x3C], 0x00
    CallAt(c, 0x0011D640, 0x0074B666);  // 0074B661 call 0x0011D640
    c.ecx = R32(c.esp + 0x30u);  // 0074B666 mov ecx, [esp+0x30]
    c.eax = 0u;  // 0074B66A xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 0074B66E setnle al
    if (c.eax == c.ebp) goto loc_0074B8D2;  // 0074B673 jz 0x0074B8D2
    c.edi = 0u;  // 0074B679 xor edi, edi
    c.esi = 0x1u;  // 0074B67B mov esi, 0x01
loc_0074B680:
    c.ebx = c.esi - 0x1u;  // 0074B680 lea ebx, [esi-0x01]
    if (c.ebx < c.ecx) {  // 0074B685 jnb 0x0074B68F
        c.eax = R32(c.esp + 0x28u);  // 0074B687 mov eax, [esp+0x28]
        c.eax = c.eax + c.edi;  // 0074B68B add eax, edi
        goto loc_0074B6A4;  // 0074B68D jmp 0x0074B6A4
    }
    c.ecx = c.esi + 0x3u;  // 0074B68F lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0074B692 push ecx
    Push(c, c.esi);  // 0074B693 push esi
    c.ecx = c.esp + 0x30u;  // 0074B694 lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x0074B69D);  // 0074B698 call 0x00015A90
    c.edx = R32(c.esp + 0x28u);  // 0074B69D mov edx, [esp+0x28]
    c.eax = c.edi + c.edx * 1;  // 0074B6A1 lea eax, [edi+edx*1]
loc_0074B6A4:
    c.eax = R32(c.eax);  // 0074B6A4 mov eax, [eax]
    Push(c, c.eax);  // 0074B6A6 push eax
    CallAt(c, R32(0x922214u), 0x0074B6AD);  // 0074B6A7 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0074B6AD add esp, 0x04
    if (c.eax == 0) goto loc_0074B8B8;  // 0074B6B2 jz 0x0074B8B8
    if (c.ebx < R32(c.esp + 0x30u)) {  // 0074B6BC jnb 0x0074B6C7
        c.ecx = R32(c.esp + 0x28u);  // 0074B6BE mov ecx, [esp+0x28]
        c.eax = c.edi + c.ecx * 1;  // 0074B6C2 lea eax, [edi+ecx*1]
        goto loc_0074B6DB;  // 0074B6C5 jmp 0x0074B6DB
    }
    c.edx = c.esi + 0x3u;  // 0074B6C7 lea edx, [esi+0x03]
    Push(c, c.edx);  // 0074B6CA push edx
    Push(c, c.esi);  // 0074B6CB push esi
    c.ecx = c.esp + 0x30u;  // 0074B6CC lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x0074B6D5);  // 0074B6D0 call 0x00015A90
    c.eax = R32(c.esp + 0x28u);  // 0074B6D5 mov eax, [esp+0x28]
    c.eax = c.eax + c.edi;  // 0074B6D9 add eax, edi
loc_0074B6DB:
    c.eax = R32(c.eax);  // 0074B6DB mov eax, [eax]
    Push(c, c.eax);  // 0074B6DD push eax
    CallAt(c, R32(0x922210u), 0x0074B6E4);  // 0074B6DE call [0x00922210]
    c.esp = c.esp + 0x4u;  // 0074B6E4 add esp, 0x04
    if (c.eax == 0) goto loc_0074B8B8;  // 0074B6E9 jz 0x0074B8B8
    if (c.ebx < R32(c.esp + 0x30u)) {  // 0074B6F3 jnb 0x0074B6FE
        c.ecx = R32(c.esp + 0x28u);  // 0074B6F5 mov ecx, [esp+0x28]
        c.eax = c.edi + c.ecx * 1;  // 0074B6F9 lea eax, [edi+ecx*1]
        goto loc_0074B712;  // 0074B6FC jmp 0x0074B712
    }
    c.edx = c.esi + 0x3u;  // 0074B6FE lea edx, [esi+0x03]
    Push(c, c.edx);  // 0074B701 push edx
    Push(c, c.esi);  // 0074B702 push esi
    c.ecx = c.esp + 0x30u;  // 0074B703 lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x0074B70C);  // 0074B707 call 0x00015A90
    c.eax = R32(c.esp + 0x28u);  // 0074B70C mov eax, [esp+0x28]
    c.eax = c.eax + c.edi;  // 0074B710 add eax, edi
loc_0074B712:
    c.eax = R32(c.eax);  // 0074B712 mov eax, [eax]
    Push(c, c.eax);  // 0074B714 push eax
    CallAt(c, R32(0x922730u), 0x0074B71B);  // 0074B715 call [0x00922730]
    c.esp = c.esp + 0x4u;  // 0074B71B add esp, 0x04
    Push(c, 0x81F04Cu);  // 0074B71E push 0x81F04C
    c.ecx = c.esp + 0x14u;  // 0074B723 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0074B72C);  // 0074B727 call 0x0011EB50
    ua = c.ebx; ub = R32(c.esp + 0x30u);
    W8(c.esp + 0x3Cu, uint8_t(0x5u));  // 0074B730 mov byte ptr [esp+0x3C], 0x05
    if (ua < ub) {  // 0074B735 jnb 0x0074B740
        c.ecx = R32(c.esp + 0x28u);  // 0074B737 mov ecx, [esp+0x28]
        c.ebp = c.edi + c.ecx * 1;  // 0074B73B lea ebp, [edi+ecx*1]
        goto loc_0074B755;  // 0074B73E jmp 0x0074B755
    }
    c.edx = c.esi + 0x3u;  // 0074B740 lea edx, [esi+0x03]
    Push(c, c.edx);  // 0074B743 push edx
    Push(c, c.esi);  // 0074B744 push esi
    c.ecx = c.esp + 0x30u;  // 0074B745 lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x0074B74E);  // 0074B749 call 0x00015A90
    c.eax = R32(c.esp + 0x28u);  // 0074B74E mov eax, [esp+0x28]
    c.ebp = c.edi + c.eax * 1;  // 0074B752 lea ebp, [edi+eax*1]
loc_0074B755:
    Push(c, c.ecx);  // 0074B755 push ecx
    c.edx = c.esp + 0x14u;  // 0074B756 lea edx, [esp+0x14]
    c.ecx = c.esp;  // 0074B75A mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0074B75C mov [esp+0x28], esp
    Push(c, c.edx);  // 0074B760 push edx
    CallAt(c, 0x0011D5E0, 0x0074B766);  // 0074B761 call 0x0011D5E0
    c.eax = R32(c.ebp);  // 0074B766 mov eax, [ebp]
    Push(c, c.eax);  // 0074B769 push eax
    CallAt(c, R32(0x922B54u), 0x0074B770);  // 0074B76A call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 0074B770 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0074B773 lea ecx, [esp+0x10]
    W8(c.esp + 0x3Cu, uint8_t(0x0u));  // 0074B777 mov byte ptr [esp+0x3C], 0x00
    CallAt(c, 0x0011D640, 0x0074B781);  // 0074B77C call 0x0011D640
    Push(c, 0x81F03Cu);  // 0074B781 push 0x81F03C
    c.ecx = c.esp + 0x18u;  // 0074B786 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0074B78F);  // 0074B78A call 0x0011EB50
    ua = c.ebx; ub = R32(c.esp + 0x30u);
    W8(c.esp + 0x3Cu, uint8_t(0x6u));  // 0074B793 mov byte ptr [esp+0x3C], 0x06
    if (ua < ub) {  // 0074B798 jnb 0x0074B7A3
        c.ecx = R32(c.esp + 0x28u);  // 0074B79A mov ecx, [esp+0x28]
        c.ebp = c.edi + c.ecx * 1;  // 0074B79E lea ebp, [edi+ecx*1]
        goto loc_0074B7B8;  // 0074B7A1 jmp 0x0074B7B8
    }
    c.edx = c.esi + 0x3u;  // 0074B7A3 lea edx, [esi+0x03]
    Push(c, c.edx);  // 0074B7A6 push edx
    Push(c, c.esi);  // 0074B7A7 push esi
    c.ecx = c.esp + 0x30u;  // 0074B7A8 lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x0074B7B1);  // 0074B7AC call 0x00015A90
    c.eax = R32(c.esp + 0x28u);  // 0074B7B1 mov eax, [esp+0x28]
    c.ebp = c.edi + c.eax * 1;  // 0074B7B5 lea ebp, [edi+eax*1]
loc_0074B7B8:
    Push(c, c.ecx);  // 0074B7B8 push ecx
    c.edx = c.esp + 0x18u;  // 0074B7B9 lea edx, [esp+0x18]
    c.ecx = c.esp;  // 0074B7BD mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0074B7BF mov [esp+0x28], esp
    Push(c, c.edx);  // 0074B7C3 push edx
    CallAt(c, 0x0011D5E0, 0x0074B7C9);  // 0074B7C4 call 0x0011D5E0
    c.eax = R32(c.ebp);  // 0074B7C9 mov eax, [ebp]
    Push(c, c.eax);  // 0074B7CC push eax
    CallAt(c, R32(0x922C1Cu), 0x0074B7D3);  // 0074B7CD call [0x00922C1C]
    c.esp = c.esp + 0x8u;  // 0074B7D3 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0074B7D6 lea ecx, [esp+0x14]
    W8(c.esp + 0x3Cu, uint8_t(0x0u));  // 0074B7DA mov byte ptr [esp+0x3C], 0x00
    CallAt(c, 0x0011D640, 0x0074B7E4);  // 0074B7DF call 0x0011D640
    if (c.ebx < R32(c.esp + 0x30u)) {  // 0074B7E8 jnb 0x0074B7F3
        c.ecx = R32(c.esp + 0x28u);  // 0074B7EA mov ecx, [esp+0x28]
        c.eax = c.edi + c.ecx * 1;  // 0074B7EE lea eax, [edi+ecx*1]
        goto loc_0074B807;  // 0074B7F1 jmp 0x0074B807
    }
    c.edx = c.esi + 0x3u;  // 0074B7F3 lea edx, [esi+0x03]
    Push(c, c.edx);  // 0074B7F6 push edx
    Push(c, c.esi);  // 0074B7F7 push esi
    c.ecx = c.esp + 0x30u;  // 0074B7F8 lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x0074B801);  // 0074B7FC call 0x00015A90
    c.eax = R32(c.esp + 0x28u);  // 0074B801 mov eax, [esp+0x28]
    c.eax = c.eax + c.edi;  // 0074B805 add eax, edi
loc_0074B807:
    c.ecx = R32(c.eax);  // 0074B807 mov ecx, [eax]
    Push(c, 0x43000000u);  // 0074B809 push 0x43000000
    Push(c, c.ecx);  // 0074B80E push ecx
    CallAt(c, R32(0x922DF4u), 0x0074B815);  // 0074B80F call [0x00922DF4]
    c.esp = c.esp + 0x8u;  // 0074B815 add esp, 0x08
    Push(c, 0x82DDA8u);  // 0074B818 push 0x82DDA8
    c.ecx = c.esp + 0x24u;  // 0074B81D lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x0074B826);  // 0074B821 call 0x0011EB50
    Push(c, 0x81F024u);  // 0074B826 push 0x81F024
    c.ecx = c.esp + 0x20u;  // 0074B82B lea ecx, [esp+0x20]
    W8(c.esp + 0x40u, uint8_t(0x7u));  // 0074B82F mov byte ptr [esp+0x40], 0x07
    CallAt(c, 0x0011EB50, 0x0074B839);  // 0074B834 call 0x0011EB50
    Push(c, 0x0u);  // 0074B839 push 0x00
    Push(c, 0x0u);  // 0074B83B push 0x00
    c.edx = c.esp + 0x28u;  // 0074B83D lea edx, [esp+0x28]
    Push(c, c.edx);  // 0074B841 push edx
    c.eax = c.esp + 0x28u;  // 0074B842 lea eax, [esp+0x28]
    Push(c, c.eax);  // 0074B846 push eax
    W8(c.esp + 0x4Cu, uint8_t(0x8u));  // 0074B847 mov byte ptr [esp+0x4C], 0x08
    CallAt(c, R32(0x9221CCu), 0x0074B852);  // 0074B84C call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0074B852 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x18u, c.eax);  // 0074B858 mov [esp+0x18], eax
    if (ua == ub) {  // 0074B85C jnz 0x0074B866
        W32(c.esp + 0x18u, 0x0u);  // 0074B85E mov dword ptr [esp+0x18], 0x00
    }
    if (c.ebx < R32(c.esp + 0x30u)) {  // 0074B86A jnb 0x0074B875
        c.ecx = R32(c.esp + 0x28u);  // 0074B86C mov ecx, [esp+0x28]
        c.eax = c.edi + c.ecx * 1;  // 0074B870 lea eax, [edi+ecx*1]
        goto loc_0074B889;  // 0074B873 jmp 0x0074B889
    }
    c.edx = c.esi + 0x3u;  // 0074B875 lea edx, [esi+0x03]
    Push(c, c.edx);  // 0074B878 push edx
    Push(c, c.esi);  // 0074B879 push esi
    c.ecx = c.esp + 0x30u;  // 0074B87A lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x0074B883);  // 0074B87E call 0x00015A90
    c.eax = R32(c.esp + 0x28u);  // 0074B883 mov eax, [esp+0x28]
    c.eax = c.eax + c.edi;  // 0074B887 add eax, edi
loc_0074B889:
    c.eax = R32(c.eax);  // 0074B889 mov eax, [eax]
    c.ecx = c.esp + 0x18u;  // 0074B88B lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0074B88F push ecx
    Push(c, c.eax);  // 0074B890 push eax
    CallAt(c, R32(0x922688u), 0x0074B897);  // 0074B891 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0074B897 add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 0074B89A lea ecx, [esp+0x1C]
    W8(c.esp + 0x3Cu, uint8_t(0x7u));  // 0074B89E mov byte ptr [esp+0x3C], 0x07
    CallAt(c, 0x0011D640, 0x0074B8A8);  // 0074B8A3 call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 0074B8A8 lea ecx, [esp+0x20]
    W8(c.esp + 0x3Cu, uint8_t(0x0u));  // 0074B8AC mov byte ptr [esp+0x3C], 0x00
    CallAt(c, 0x0011D640, 0x0074B8B6);  // 0074B8B1 call 0x0011D640
    c.ebp = 0u;  // 0074B8B6 xor ebp, ebp
loc_0074B8B8:
    c.ecx = R32(c.esp + 0x30u);  // 0074B8B8 mov ecx, [esp+0x30]
    c.esi = c.esi + 1u;  // 0074B8BC inc esi
    c.eax = 0u;  // 0074B8BD xor eax, eax
    c.edi = c.edi + 0x4u;  // 0074B8BF add edi, 0x04
    c.edx = c.esi - 0x1u;  // 0074B8C2 lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 0074B8C7 setl al
    if (c.eax != c.ebp) goto loc_0074B680;  // 0074B8CC jnz 0x0074B680
loc_0074B8D2:
    Push(c, 0x3DCCCCCDu);  // 0074B8D2 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x0074B8DC);  // 0074B8D7 call 0x0011E4F0
    c.eax = R32(0x922030u);  // 0074B8DC mov eax, [0x00922030]
    c.esp = c.esp + 0x4u;  // 0074B8E1 add esp, 0x04
    if (c.eax != c.ebp) {  // 0074B8E6 jz 0x0074B8ED
        c.esi = c.eax + 0x4u;  // 0074B8E8 lea esi, [eax+0x04]
        goto loc_0074B8EF;  // 0074B8EB jmp 0x0074B8EF
    }
    c.esi = 0u;  // 0074B8ED xor esi, esi
loc_0074B8EF:
    c.eax = 0x4DC1648Bu;  // 0074B8EF mov eax, 0x4DC1648B
    Push(c, c.eax);  // 0074B8F4 push eax
    Push(c, c.ecx);  // 0074B8F5 push ecx
    W32(c.esp + 0x2Cu, c.esp);  // 0074B8F6 mov [esp+0x2C], esp
    c.eax = c.esp;  // 0074B8FA mov eax, esp
    Push(c, c.ecx);  // 0074B8FC push ecx
    c.ecx = c.esp;  // 0074B8FD mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0074B8FF mov [esp+0x30], esp
    Push(c, 0x81EF58u);  // 0074B903 push 0x81EF58
    W32(c.eax, 0x2u);  // 0074B908 mov dword ptr [eax], 0x02
    CallAt(c, 0x0011EB50, 0x0074B913);  // 0074B90E call 0x0011EB50
    Push(c, c.ecx);  // 0074B913 push ecx
    c.ecx = R32(c.esi);  // 0074B914 mov ecx, [esi]
    c.eax = c.esp;  // 0074B916 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0074B918 mov [esp+0x34], esp
    W32(c.eax, c.ecx);  // 0074B91C mov [eax], ecx
    CallAt(c, 0x007497F0, 0x0074B923);  // 0074B91E call 0x007497F0
    c.eax = R32(0x922030u);  // 0074B923 mov eax, [0x00922030]
    c.esp = c.esp + 0x10u;  // 0074B928 add esp, 0x10
    if (c.eax != c.ebp) {  // 0074B92D jz 0x0074B934
        c.esi = c.eax + 0x4u;  // 0074B92F lea esi, [eax+0x04]
        goto loc_0074B936;  // 0074B932 jmp 0x0074B936
    }
    c.esi = 0u;  // 0074B934 xor esi, esi
loc_0074B936:
    c.eax = 0x4DC1648Bu;  // 0074B936 mov eax, 0x4DC1648B
    Push(c, c.eax);  // 0074B93B push eax
    Push(c, c.ecx);  // 0074B93C push ecx
    W32(c.esp + 0x2Cu, c.esp);  // 0074B93D mov [esp+0x2C], esp
    c.eax = c.esp;  // 0074B941 mov eax, esp
    Push(c, c.ecx);  // 0074B943 push ecx
    c.ecx = c.esp;  // 0074B944 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0074B946 mov [esp+0x30], esp
    Push(c, 0x81F03Cu);  // 0074B94A push 0x81F03C
    W32(c.eax, 0x2u);  // 0074B94F mov dword ptr [eax], 0x02
    CallAt(c, 0x0011EB50, 0x0074B95A);  // 0074B955 call 0x0011EB50
    c.edx = R32(c.esi);  // 0074B95A mov edx, [esi]
    Push(c, c.ecx);  // 0074B95C push ecx
    c.eax = c.esp;  // 0074B95D mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0074B95F mov [esp+0x34], esp
    W32(c.eax, c.edx);  // 0074B963 mov [eax], edx
    CallAt(c, 0x007497F0, 0x0074B96A);  // 0074B965 call 0x007497F0
    c.eax = R32(0x922030u);  // 0074B96A mov eax, [0x00922030]
    W8(c.eax + 0x941u, uint8_t(0x1u));  // 0074B96F mov byte ptr [eax+0x941], 0x01
    c.eax = R32(0x922030u);  // 0074B976 mov eax, [0x00922030]
    c.esp = c.esp + 0x10u;  // 0074B97B add esp, 0x10
    if (c.eax != c.ebp) {  // 0074B980 jz 0x0074B987
        c.esi = c.eax + 0x4u;  // 0074B982 lea esi, [eax+0x04]
        goto loc_0074B989;  // 0074B985 jmp 0x0074B989
    }
    c.esi = 0u;  // 0074B987 xor esi, esi
loc_0074B989:
    c.ecx = c.esp + 0x24u;  // 0074B989 lea ecx, [esp+0x24]
    Push(c, 0x81E28Cu);  // 0074B98D push 0x81E28C
    Push(c, c.ecx);  // 0074B992 push ecx
    CallAt(c, 0x0011D890, 0x0074B998);  // 0074B993 call 0x0011D890
    c.eax = R32(c.eax);  // 0074B998 mov eax, [eax]
    c.ecx = R32(c.esi);  // 0074B99A mov ecx, [esi]
    Push(c, c.eax);  // 0074B99C push eax
    Push(c, c.ecx);  // 0074B99D push ecx
    CallAt(c, R32(0x9221A4u), 0x0074B9A4);  // 0074B99E call [0x009221A4]
    c.eax = R32(c.esp + 0x38u);  // 0074B9A4 mov eax, [esp+0x38]
    c.esp = c.esp + 0x10u;  // 0074B9A8 add esp, 0x10
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 0074B9AD mov dword ptr [esp+0x3C], 0xFFFFFFFF
    if (ua != ub) {  // 0074B9B5 jz 0x0074B9C0
        Push(c, c.eax);  // 0074B9B7 push eax
        CallAt(c, 0x002F5E10, 0x0074B9BD);  // 0074B9B8 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0074B9BD add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x34u);  // 0074B9C0 mov ecx, [esp+0x34]
    c.edi = Pop(c);  // 0074B9C4 pop edi
    c.esi = Pop(c);  // 0074B9C5 pop esi
    c.ebp = Pop(c);  // 0074B9C6 pop ebp
    W32(c.fs_base, c.ecx);  // 0074B9C7 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0074B9CE pop ebx
    c.esp = c.esp + 0x30u;  // 0074B9CF add esp, 0x30
    return Ret(c);  // 0074B9D2 ret
}

// BroLvl_eilendorf_EnteringFv1 (00758330): calls the script interface's Player_Teleport, the script interface's Player_Call24EBF0, Scr_WaitOnObject (2 times), the script interface's Player_Teleport, the script interface's GScr_GetNode ("targetname", "entering_fv1"), the script interface's ScrPathNode_GetOrigin, the script interface's GScr_ActorTryTeleport, the script interface's GScr_GetNode ("targetname", "pgm169"), the script interface's ScrPathNode_GetOrigin, the script interface's GScr_ActorTryTeleport, BroLvl_eilendorf_CemeteryGates, the script interface's Scr_SetStringByName ("done") (2 times), the script interface's GScr_GetEntArray, the script interface's Scr_QueueNotify, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_StartThread_ent_str_PROLOGUE ("nb_walk3"), the script interface's GScr_GetNode ("targetname", "entering_fv1"), the script interface's GScr_SetGoalNode, the script interface's GScr_GetEntArray ("pgm109"), Scr_Wait, the script interface's GScr_SetGoalEntity (2 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread (notify hashes 0xFFFFFFFF, 0x5C578BA7, 0x5C578BA5, 0xEE2890D4, 0xE2A210CF, 0x3DCCCCCD); sets to 1 the bytes +0x88C, +0x50 of an object it holds (the level object for a notify); threads of BroLvl_eilendorf_VierlingsKilledObjective, BroLvl_eilendorf_FlakvierlingFireTargets, BroLvl_eilendorf_SetupFv1; in an SEH frame, its script strings released
void BroLvl_eilendorf_EnteringFv1(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 00758330 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00758336 push 0xFFFFFFFF
    Push(c, 0x367308u);  // 00758338 push 0x367308
    Push(c, c.eax);  // 0075833D push eax
    c.eax = R32(0x922030u);  // 0075833E mov eax, [0x00922030]
    W32(c.fs_base, c.esp);  // 00758343 mov fs:[0x00000000], esp
    SetLow8(c.eax, uint32_t(R8(c.eax + 0x84Cu)));  // 0075834A mov al, byte ptr [eax+0x84C]
    c.esp = c.esp - 0x30u;  // 00758350 sub esp, 0x30
    ua = (c.eax & 0xFF);
    Push(c, c.esi);  // 00758355 push esi
    Push(c, c.edi);  // 00758356 push edi
    if (ua == 0) {  // 00758357 jnz 0x007583BF
        LoadSS(c, 0, R32(0x8200B8u));  // 00758359 movss xmm0, dword ptr [0x008200B8]
        c.edx = R32(0x922044u);  // 00758361 mov edx, [0x00922044]
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00758367 movss [esp+0x14], xmm0
        LoadSS(c, 0, R32(0x8200B4u));  // 0075836D movss xmm0, dword ptr [0x008200B4]
        c.ecx = c.esp + 0x14u;  // 00758375 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00758379 push ecx
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0075837A movss [esp+0x1C], xmm0
        LoadSS(c, 0, R32(0x83F27Cu));  // 00758380 movss xmm0, dword ptr [0x0083F27C]
        Push(c, c.edx);  // 00758388 push edx
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00758389 movss [esp+0x24], xmm0
        CallAt(c, R32(0x9227F4u), 0x00758395);  // 0075838F call [0x009227F4]
        c.xmm[0] = X86Xmm{};  // 00758395 xorps xmm0, xmm0
        c.ecx = R32(0x922044u);  // 00758398 mov ecx, [0x00922044]
        c.eax = c.esp + 0x1Cu;  // 0075839E lea eax, [esp+0x1C]
        Push(c, c.eax);  // 007583A2 push eax
        Push(c, c.ecx);  // 007583A3 push ecx
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 007583A4 movss [esp+0x24], xmm0
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 007583AA movss [esp+0x28], xmm0
        W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 007583B0 movss [esp+0x2C], xmm0
        CallAt(c, R32(0x9227FCu), 0x007583BC);  // 007583B6 call [0x009227FC]
        c.esp = c.esp + 0x10u;  // 007583BC add esp, 0x10
    }
    c.edx = R32(0x922030u);  // 007583BF mov edx, [0x00922030]
    W8(c.edx + 0x88Cu, uint8_t(0x1u));  // 007583C5 mov byte ptr [edx+0x88C], 0x01
    c.eax = R32(0x922030u);  // 007583CC mov eax, [0x00922030]
    c.ecx = R32(c.eax + 0x900u);  // 007583D1 mov ecx, [eax+0x900]
    Push(c, c.ecx);  // 007583D7 push ecx
    CallAt(c, 0x0011E780, 0x007583DD);  // 007583D8 call 0x0011E780
    c.edx = R32(0x922030u);  // 007583DD mov edx, [0x00922030]
    c.eax = R32(c.edx + 0x990u);  // 007583E3 mov eax, [edx+0x990]
    Push(c, c.eax);  // 007583E9 push eax
    CallAt(c, 0x0011E780, 0x007583EF);  // 007583EA call 0x0011E780
    c.ecx = R32(0x922030u);  // 007583EF mov ecx, [0x00922030]
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x84Cu)));  // 007583F5 mov al, byte ptr [ecx+0x84C]
    c.esp = c.esp + 0x8u;  // 007583FB add esp, 0x08
    c.edi = c.edi | 0xFFFFFFFFu;  // 007583FE or edi, 0xFFFFFFFF
    if ((c.eax & 0xFF) == 0) {  // 00758403 jnz 0x007585BD
        LoadSS(c, 0, R32(0x8200B8u));  // 00758409 movss xmm0, dword ptr [0x008200B8]
        c.edx = R32(0x922044u);  // 00758411 mov edx, [0x00922044]
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00758417 movss [esp+0x14], xmm0
        LoadSS(c, 0, R32(0x8200B4u));  // 0075841D movss xmm0, dword ptr [0x008200B4]
        c.ecx = c.esp + 0x14u;  // 00758425 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00758429 push ecx
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0075842A movss [esp+0x1C], xmm0
        LoadSS(c, 0, R32(0x83F27Cu));  // 00758430 movss xmm0, dword ptr [0x0083F27C]
        Push(c, c.edx);  // 00758438 push edx
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00758439 movss [esp+0x24], xmm0
        CallAt(c, R32(0x9227F4u), 0x00758445);  // 0075843F call [0x009227F4]
        c.esp = c.esp + 0x8u;  // 00758445 add esp, 0x08
        Push(c, 0x82DDA8u);  // 00758448 push 0x82DDA8
        c.ecx = c.esp + 0x10u;  // 0075844D lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x00758456);  // 00758451 call 0x0011EB50
        Push(c, 0x8200A4u);  // 00758456 push 0x8200A4
        c.ecx = c.esp + 0xCu;  // 0075845B lea ecx, [esp+0x0C]
        W32(c.esp + 0x44u, 0x0u);  // 0075845F mov dword ptr [esp+0x44], 0x00
        CallAt(c, 0x0011EB50, 0x0075846C);  // 00758467 call 0x0011EB50
        c.xmm[0] = X86Xmm{};  // 0075846C xorps xmm0, xmm0
        Push(c, 0x0u);  // 0075846F push 0x00
        Push(c, 0x0u);  // 00758471 push 0x00
        c.eax = c.esp + 0x14u;  // 00758473 lea eax, [esp+0x14]
        Push(c, c.eax);  // 00758477 push eax
        c.ecx = c.esp + 0x14u;  // 00758478 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0075847C push ecx
        W8(c.esp + 0x50u, uint8_t(0x1u));  // 0075847D mov byte ptr [esp+0x50], 0x01
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00758482 movss [esp+0x24], xmm0
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00758488 movss [esp+0x28], xmm0
        W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0075848E movss [esp+0x2C], xmm0
        CallAt(c, R32(0x9221CCu), 0x0075849A);  // 00758494 call [0x009221CC]
        c.esp = c.esp + 0x10u;  // 0075849A add esp, 0x10
        if (c.eax == c.edi) {  // 0075849F jnz 0x007584A3
            c.eax = 0u;  // 007584A1 xor eax, eax
        }
        Push(c, c.eax);  // 007584A3 push eax
        c.edx = c.esp + 0x30u;  // 007584A4 lea edx, [esp+0x30]
        Push(c, c.edx);  // 007584A8 push edx
        CallAt(c, R32(0x922AB8u), 0x007584AF);  // 007584A9 call [0x00922AB8]
        c.ecx = R32(c.eax);  // 007584AF mov ecx, [eax]
        W32(c.esp + 0x28u, c.ecx);  // 007584B1 mov [esp+0x28], ecx
        c.edx = R32(c.eax + 0x4u);  // 007584B5 mov edx, [eax+0x04]
        c.ecx = R32(0x922030u);  // 007584B8 mov ecx, [0x00922030]
        W32(c.esp + 0x2Cu, c.edx);  // 007584BE mov [esp+0x2C], edx
        c.eax = R32(c.eax + 0x8u);  // 007584C2 mov eax, [eax+0x08]
        Push(c, 0x1u);  // 007584C5 push 0x01
        W32(c.esp + 0x34u, c.eax);  // 007584C7 mov [esp+0x34], eax
        c.eax = R32(c.ecx + 0x848u);  // 007584CB mov eax, [ecx+0x848]
        c.edx = c.esp + 0x20u;  // 007584D1 lea edx, [esp+0x20]
        Push(c, c.edx);  // 007584D5 push edx
        c.ecx = c.esp + 0x30u;  // 007584D6 lea ecx, [esp+0x30]
        Push(c, c.ecx);  // 007584DA push ecx
        Push(c, c.eax);  // 007584DB push eax
        CallAt(c, R32(0x9226F8u), 0x007584E2);  // 007584DC call [0x009226F8]
        c.esp = c.esp + 0x18u;  // 007584E2 add esp, 0x18
        c.ecx = c.esp + 0x8u;  // 007584E5 lea ecx, [esp+0x08]
        W8(c.esp + 0x40u, uint8_t(0x0u));  // 007584E9 mov byte ptr [esp+0x40], 0x00
        CallAt(c, 0x0011D640, 0x007584F3);  // 007584EE call 0x0011D640
        c.ecx = c.esp + 0xCu;  // 007584F3 lea ecx, [esp+0x0C]
        W32(c.esp + 0x40u, c.edi);  // 007584F7 mov [esp+0x40], edi
        CallAt(c, 0x0011D640, 0x00758500);  // 007584FB call 0x0011D640
        Push(c, 0x82DDA8u);  // 00758500 push 0x82DDA8
        c.ecx = c.esp + 0xCu;  // 00758505 lea ecx, [esp+0x0C]
        CallAt(c, 0x0011EB50, 0x0075850E);  // 00758509 call 0x0011EB50
        Push(c, 0x82009Cu);  // 0075850E push 0x82009C
        c.ecx = c.esp + 0x10u;  // 00758513 lea ecx, [esp+0x10]
        W32(c.esp + 0x44u, 0x2u);  // 00758517 mov dword ptr [esp+0x44], 0x02
        CallAt(c, 0x0011EB50, 0x00758524);  // 0075851F call 0x0011EB50
        c.xmm[0] = X86Xmm{};  // 00758524 xorps xmm0, xmm0
        Push(c, 0x0u);  // 00758527 push 0x00
        Push(c, 0x0u);  // 00758529 push 0x00
        c.edx = c.esp + 0x10u;  // 0075852B lea edx, [esp+0x10]
        Push(c, c.edx);  // 0075852F push edx
        c.eax = c.esp + 0x18u;  // 00758530 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00758534 push eax
        W8(c.esp + 0x50u, uint8_t(0x3u));  // 00758535 mov byte ptr [esp+0x50], 0x03
        W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0075853A movss [esp+0x30], xmm0
        W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00758540 movss [esp+0x34], xmm0
        W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00758546 movss [esp+0x38], xmm0
        CallAt(c, R32(0x9221CCu), 0x00758552);  // 0075854C call [0x009221CC]
        c.esp = c.esp + 0x10u;  // 00758552 add esp, 0x10
        if (c.eax == c.edi) {  // 00758557 jnz 0x0075855B
            c.eax = 0u;  // 00758559 xor eax, eax
        }
        Push(c, c.eax);  // 0075855B push eax
        c.ecx = c.esp + 0x30u;  // 0075855C lea ecx, [esp+0x30]
        Push(c, c.ecx);  // 00758560 push ecx
        CallAt(c, R32(0x922AB8u), 0x00758567);  // 00758561 call [0x00922AB8]
        c.edx = R32(c.eax);  // 00758567 mov edx, [eax]
        W32(c.esp + 0x1Cu, c.edx);  // 00758569 mov [esp+0x1C], edx
        c.ecx = R32(c.eax + 0x4u);  // 0075856D mov ecx, [eax+0x04]
        W32(c.esp + 0x20u, c.ecx);  // 00758570 mov [esp+0x20], ecx
        c.edx = R32(c.eax + 0x8u);  // 00758574 mov edx, [eax+0x08]
        c.eax = R32(0x922030u);  // 00758577 mov eax, [0x00922030]
        Push(c, 0x1u);  // 0075857C push 0x01
        W32(c.esp + 0x28u, c.edx);  // 0075857E mov [esp+0x28], edx
        c.eax = R32(c.eax + 0x908u);  // 00758582 mov eax, [eax+0x908]
        c.ecx = c.esp + 0x2Cu;  // 00758588 lea ecx, [esp+0x2C]
        Push(c, c.ecx);  // 0075858C push ecx
        c.edx = c.esp + 0x24u;  // 0075858D lea edx, [esp+0x24]
        Push(c, c.edx);  // 00758591 push edx
        Push(c, c.eax);  // 00758592 push eax
        CallAt(c, R32(0x9226F8u), 0x00758599);  // 00758593 call [0x009226F8]
        c.esp = c.esp + 0x18u;  // 00758599 add esp, 0x18
        c.ecx = c.esp + 0xCu;  // 0075859C lea ecx, [esp+0x0C]
        W8(c.esp + 0x40u, uint8_t(0x2u));  // 007585A0 mov byte ptr [esp+0x40], 0x02
        CallAt(c, 0x0011D640, 0x007585AA);  // 007585A5 call 0x0011D640
        c.ecx = c.esp + 0x8u;  // 007585AA lea ecx, [esp+0x08]
        W32(c.esp + 0x40u, c.edi);  // 007585AE mov [esp+0x40], edi
        CallAt(c, 0x0011D640, 0x007585B7);  // 007585B2 call 0x0011D640
        c.ecx = R32(0x922030u);  // 007585B7 mov ecx, [0x00922030]
    }
    if (c.ecx != 0) {  // 007585BF jz 0x007585C6
        c.ecx = c.ecx + 0x4u;  // 007585C1 add ecx, 0x04
        goto loc_007585C8;  // 007585C4 jmp 0x007585C8
    }
    c.ecx = 0u;  // 007585C6 xor ecx, ecx
loc_007585C8:
    Push(c, c.ecx);  // 007585C8 push ecx
    c.ecx = R32(c.ecx);  // 007585C9 mov ecx, [ecx]
    c.eax = c.esp;  // 007585CB mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 007585CD mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 007585D1 mov [eax], ecx
    CallAt(c, 0x0073EF00, 0x007585D8);  // 007585D3 call 0x0073EF00
    c.esp = c.esp + 0x4u;  // 007585D8 add esp, 0x04
    Push(c, 0x83AE34u);  // 007585DB push 0x83AE34
    c.ecx = c.esp + 0x10u;  // 007585E0 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x007585E9);  // 007585E4 call 0x0011EB50
    Push(c, 0x5C578BA7u);  // 007585E9 push 0x5C578BA7
    c.edx = c.esp + 0x10u;  // 007585EE lea edx, [esp+0x10]
    Push(c, c.edx);  // 007585F2 push edx
    Push(c, 0x1u);  // 007585F3 push 0x01
    W32(c.esp + 0x4Cu, 0x4u);  // 007585F5 mov dword ptr [esp+0x4C], 0x04
    CallAt(c, R32(0x9222B0u), 0x00758603);  // 007585FD call [0x009222B0]
    c.esp = c.esp + 0xCu;  // 00758603 add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 00758606 lea ecx, [esp+0x0C]
    W32(c.esp + 0x40u, c.edi);  // 0075860A mov [esp+0x40], edi
    CallAt(c, 0x0011D640, 0x00758613);  // 0075860E call 0x0011D640
    Push(c, 0x83AE34u);  // 00758613 push 0x83AE34
    c.ecx = c.esp + 0x10u;  // 00758618 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00758621);  // 0075861C call 0x0011EB50
    Push(c, 0x5C578BA5u);  // 00758621 push 0x5C578BA5
    c.eax = c.esp + 0x10u;  // 00758626 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0075862A push eax
    Push(c, 0x2u);  // 0075862B push 0x02
    W32(c.esp + 0x4Cu, 0x5u);  // 0075862D mov dword ptr [esp+0x4C], 0x05
    CallAt(c, R32(0x9222B0u), 0x0075863B);  // 00758635 call [0x009222B0]
    c.esp = c.esp + 0xCu;  // 0075863B add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 0075863E lea ecx, [esp+0x0C]
    W32(c.esp + 0x40u, c.edi);  // 00758642 mov [esp+0x40], edi
    CallAt(c, 0x0011D640, 0x0075864B);  // 00758646 call 0x0011D640
    Push(c, 0x81E6A4u);  // 0075864B push 0x81E6A4
    c.ecx = c.esp + 0x10u;  // 00758650 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00758659);  // 00758654 call 0x0011EB50
    Push(c, 0x1u);  // 00758659 push 0x01
    Push(c, 0x0u);  // 0075865B push 0x00
    Push(c, 0x0u);  // 0075865D push 0x00
    c.ecx = c.esp + 0x18u;  // 0075865F lea ecx, [esp+0x18]
    Push(c, 0xEE2890D4u);  // 00758663 push 0xEE2890D4
    Push(c, c.ecx);  // 00758668 push ecx
    W32(c.esp + 0x54u, 0x6u);  // 00758669 mov dword ptr [esp+0x54], 0x06
    CallAt(c, R32(0x9221C4u), 0x00758677);  // 00758671 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00758677 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0075867A lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 0075867E mov esi, eax
    W32(c.esp + 0x40u, c.edi);  // 00758680 mov [esp+0x40], edi
    CallAt(c, 0x0011D640, 0x00758689);  // 00758684 call 0x0011D640
    Push(c, c.esi);  // 00758689 push esi
    CallAt(c, R32(0x922214u), 0x00758690);  // 0075868A call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00758690 add esp, 0x04
    if (c.eax != 0) {  // 00758695 jz 0x007586A6
        Push(c, 0xE2A210CFu);  // 00758697 push 0xE2A210CF
        Push(c, c.esi);  // 0075869C push esi
        CallAt(c, R32(0x9221A4u), 0x007586A3);  // 0075869D call [0x009221A4]
        c.esp = c.esp + 0x8u;  // 007586A3 add esp, 0x08
    }
    c.eax = R32(0x922030u);  // 007586A6 mov eax, [0x00922030]
    if (c.eax != 0) {  // 007586AD jz 0x007586B4
        c.eax = c.eax + 0x4u;  // 007586AF add eax, 0x04
        goto loc_007586B6;  // 007586B2 jmp 0x007586B6
    }
    c.eax = 0u;  // 007586B4 xor eax, eax
loc_007586B6:
    c.esi = R32(c.eax);  // 007586B6 mov esi, [eax]
    Push(c, 0xCu);  // 007586B8 push 0x0C
    CallAt(c, R32(0x922928u), 0x007586C0);  // 007586BA call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007586C0 add esp, 0x04
    if (c.eax != 0) {  // 007586C5 jz 0x007586D9
        W32(c.eax, 0x7F5BA0u);  // 007586C7 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x752F40u);  // 007586CD mov dword ptr [eax+0x04], 0x752F40
        W32(c.eax + 0x8u, c.esi);  // 007586D4 mov [eax+0x08], esi
        goto loc_007586DB;  // 007586D7 jmp 0x007586DB
    }
    c.eax = 0u;  // 007586D9 xor eax, eax
loc_007586DB:
    Push(c, 0x0u);  // 007586DB push 0x00
    Push(c, c.eax);  // 007586DD push eax
    Push(c, c.esi);  // 007586DE push esi
    Push(c, 0x0u);  // 007586DF push 0x00
    Push(c, 0x0u);  // 007586E1 push 0x00
    Push(c, 0x0u);  // 007586E3 push 0x00
    CallAt(c, R32(0x92216Cu), 0x007586EB);  // 007586E5 call [0x0092216C]
    c.eax = R32(0x922030u);  // 007586EB mov eax, [0x00922030]
    c.esp = c.esp + 0x18u;  // 007586F0 add esp, 0x18
    if (c.eax != 0) {  // 007586F5 jz 0x007586FC
        c.eax = c.eax + 0x4u;  // 007586F7 add eax, 0x04
        goto loc_007586FE;  // 007586FA jmp 0x007586FE
    }
    c.eax = 0u;  // 007586FC xor eax, eax
loc_007586FE:
    c.esi = R32(c.eax);  // 007586FE mov esi, [eax]
    Push(c, 0xCu);  // 00758700 push 0x0C
    CallAt(c, R32(0x922928u), 0x00758708);  // 00758702 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00758708 add esp, 0x04
    if (c.eax != 0) {  // 0075870D jz 0x00758721
        W32(c.eax, 0x7F5BA0u);  // 0075870F mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x745920u);  // 00758715 mov dword ptr [eax+0x04], 0x745920
        W32(c.eax + 0x8u, c.esi);  // 0075871C mov [eax+0x08], esi
        goto loc_00758723;  // 0075871F jmp 0x00758723
    }
    c.eax = 0u;  // 00758721 xor eax, eax
loc_00758723:
    Push(c, 0x0u);  // 00758723 push 0x00
    Push(c, c.eax);  // 00758725 push eax
    Push(c, c.esi);  // 00758726 push esi
    Push(c, 0x0u);  // 00758727 push 0x00
    Push(c, 0x0u);  // 00758729 push 0x00
    Push(c, 0x0u);  // 0075872B push 0x00
    CallAt(c, R32(0x92216Cu), 0x00758733);  // 0075872D call [0x0092216C]
    c.esi = R32(0x922030u);  // 00758733 mov esi, [0x00922030]
    c.esp = c.esp + 0x18u;  // 00758739 add esp, 0x18
    if (c.esi != 0) {  // 0075873E jz 0x00758745
        c.esi = c.esi + 0x4u;  // 00758740 add esi, 0x04
        goto loc_00758747;  // 00758743 jmp 0x00758747
    }
    c.esi = 0u;  // 00758745 xor esi, esi
loc_00758747:
    Push(c, 0x81FD04u);  // 00758747 push 0x81FD04
    c.ecx = c.esp + 0x14u;  // 0075874C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00758755);  // 00758750 call 0x0011EB50
    c.edx = R32(c.esi);  // 00758755 mov edx, [esi]
    Push(c, c.eax);  // 00758757 push eax
    Push(c, c.ecx);  // 00758758 push ecx
    c.eax = c.esp;  // 00758759 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0075875B mov [esp+0x14], esp
    Push(c, 0x74A330u);  // 0075875F push 0x74A330
    Push(c, 0x0u);  // 00758764 push 0x00
    Push(c, 0x0u);  // 00758766 push 0x00
    Push(c, 0x0u);  // 00758768 push 0x00
    Push(c, 0x0u);  // 0075876A push 0x00
    W32(c.esp + 0x5Cu, 0x7u);  // 0075876C mov dword ptr [esp+0x5C], 0x07
    W32(c.eax, c.edx);  // 00758774 mov [eax], edx
    CallAt(c, 0x0045A7C0, 0x0075877B);  // 00758776 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 0075877B add esp, 0x1C
    c.ecx = c.esp + 0x10u;  // 0075877E lea ecx, [esp+0x10]
    W32(c.esp + 0x40u, c.edi);  // 00758782 mov [esp+0x40], edi
    CallAt(c, 0x0011D640, 0x0075878B);  // 00758786 call 0x0011D640
    Push(c, 0x82DDA8u);  // 0075878B push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 00758790 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00758799);  // 00758794 call 0x0011EB50
    Push(c, 0x8200A4u);  // 00758799 push 0x8200A4
    c.ecx = c.esp + 0xCu;  // 0075879E lea ecx, [esp+0x0C]
    W32(c.esp + 0x44u, 0x8u);  // 007587A2 mov dword ptr [esp+0x44], 0x08
    CallAt(c, 0x0011EB50, 0x007587AF);  // 007587AA call 0x0011EB50
    Push(c, 0x0u);  // 007587AF push 0x00
    Push(c, 0x0u);  // 007587B1 push 0x00
    c.eax = c.esp + 0x18u;  // 007587B3 lea eax, [esp+0x18]
    Push(c, c.eax);  // 007587B7 push eax
    c.ecx = c.esp + 0x14u;  // 007587B8 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 007587BC push ecx
    W8(c.esp + 0x50u, uint8_t(0x9u));  // 007587BD mov byte ptr [esp+0x50], 0x09
    CallAt(c, R32(0x9221CCu), 0x007587C8);  // 007587C2 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 007587C8 add esp, 0x10
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0xCu, c.eax);  // 007587CD mov [esp+0x0C], eax
    if (ua == ub) {  // 007587D1 jnz 0x007587DB
        W32(c.esp + 0xCu, 0x0u);  // 007587D3 mov dword ptr [esp+0x0C], 0x00
    }
    c.eax = R32(0x922044u);  // 007587DB mov eax, [0x00922044]
    c.edx = c.esp + 0xCu;  // 007587E0 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 007587E4 push edx
    Push(c, c.eax);  // 007587E5 push eax
    CallAt(c, R32(0x922618u), 0x007587EC);  // 007587E6 call [0x00922618]
    c.esp = c.esp + 0x8u;  // 007587EC add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 007587EF lea ecx, [esp+0x08]
    W8(c.esp + 0x40u, uint8_t(0x8u));  // 007587F3 mov byte ptr [esp+0x40], 0x08
    CallAt(c, 0x0011D640, 0x007587FD);  // 007587F8 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 007587FD lea ecx, [esp+0x10]
    W32(c.esp + 0x40u, c.edi);  // 00758801 mov [esp+0x40], edi
    CallAt(c, 0x0011D640, 0x0075880A);  // 00758805 call 0x0011D640
    Push(c, 0x820094u);  // 0075880A push 0x820094
    c.ecx = c.esp + 0x14u;  // 0075880F lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00758818);  // 00758813 call 0x0011EB50
    Push(c, 0x0u);  // 00758818 push 0x00
    Push(c, 0x0u);  // 0075881A push 0x00
    Push(c, 0x0u);  // 0075881C push 0x00
    c.ecx = c.esp + 0x1Cu;  // 0075881E lea ecx, [esp+0x1C]
    Push(c, 0xEE2890D4u);  // 00758822 push 0xEE2890D4
    Push(c, c.ecx);  // 00758827 push ecx
    W32(c.esp + 0x54u, 0xAu);  // 00758828 mov dword ptr [esp+0x54], 0x0A
    CallAt(c, R32(0x9221C4u), 0x00758836);  // 00758830 call [0x009221C4]
    c.edx = R32(0x922030u);  // 00758836 mov edx, [0x00922030]
    c.esp = c.esp + 0x14u;  // 0075883C add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0075883F lea ecx, [esp+0x10]
    W32(c.edx + 0x1D0u, c.eax);  // 00758843 mov [edx+0x1D0], eax
    W32(c.esp + 0x40u, c.edi);  // 00758849 mov [esp+0x40], edi
    CallAt(c, 0x0011D640, 0x00758852);  // 0075884D call 0x0011D640
    Push(c, 0x3DCCCCCDu);  // 00758852 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x0075885C);  // 00758857 call 0x0011E4F0
    c.eax = R32(0x922044u);  // 0075885C mov eax, [0x00922044]
    c.ecx = R32(0x922030u);  // 00758861 mov ecx, [0x00922030]
    c.edx = R32(c.ecx + 0x848u);  // 00758867 mov edx, [ecx+0x848]
    Push(c, c.eax);  // 0075886D push eax
    Push(c, c.edx);  // 0075886E push edx
    CallAt(c, R32(0x92268Cu), 0x00758875);  // 0075886F call [0x0092268C]
    c.eax = R32(0x922044u);  // 00758875 mov eax, [0x00922044]
    c.ecx = R32(0x922030u);  // 0075887A mov ecx, [0x00922030]
    c.edx = R32(c.ecx + 0x908u);  // 00758880 mov edx, [ecx+0x908]
    Push(c, c.eax);  // 00758886 push eax
    Push(c, c.edx);  // 00758887 push edx
    CallAt(c, R32(0x92268Cu), 0x0075888E);  // 00758888 call [0x0092268C]
    c.eax = R32(0x922030u);  // 0075888E mov eax, [0x00922030]
    c.esp = c.esp + 0x14u;  // 00758893 add esp, 0x14
    if (c.eax != 0) {  // 00758898 jz 0x0075889F
        c.eax = c.eax + 0x4u;  // 0075889A add eax, 0x04
        goto loc_007588A1;  // 0075889D jmp 0x007588A1
    }
    c.eax = 0u;  // 0075889F xor eax, eax
loc_007588A1:
    c.esi = R32(c.eax);  // 007588A1 mov esi, [eax]
    Push(c, 0xCu);  // 007588A3 push 0x0C
    CallAt(c, R32(0x922928u), 0x007588AB);  // 007588A5 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007588AB add esp, 0x04
    if (c.eax != 0) {  // 007588B0 jz 0x007588C4
        W32(c.eax, 0x7F5BA0u);  // 007588B2 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x7573D0u);  // 007588B8 mov dword ptr [eax+0x04], 0x7573D0
        W32(c.eax + 0x8u, c.esi);  // 007588BF mov [eax+0x08], esi
        goto loc_007588C6;  // 007588C2 jmp 0x007588C6
    }
    c.eax = 0u;  // 007588C4 xor eax, eax
loc_007588C6:
    Push(c, 0x0u);  // 007588C6 push 0x00
    Push(c, c.eax);  // 007588C8 push eax
    Push(c, c.esi);  // 007588C9 push esi
    Push(c, 0x0u);  // 007588CA push 0x00
    Push(c, 0x0u);  // 007588CC push 0x00
    Push(c, 0x0u);  // 007588CE push 0x00
    CallAt(c, R32(0x92216Cu), 0x007588D6);  // 007588D0 call [0x0092216C]
    c.eax = R32(0x922030u);  // 007588D6 mov eax, [0x00922030]
    c.esp = c.esp + 0x18u;  // 007588DB add esp, 0x18
    if (c.eax != 0) {  // 007588E0 jz 0x007588E7
        c.eax = c.eax + 0x4u;  // 007588E2 add eax, 0x04
        goto loc_007588E9;  // 007588E5 jmp 0x007588E9
    }
    c.eax = 0u;  // 007588E7 xor eax, eax
loc_007588E9:
    c.esi = R32(c.eax);  // 007588E9 mov esi, [eax]
    Push(c, 0xCu);  // 007588EB push 0x0C
    CallAt(c, R32(0x922928u), 0x007588F3);  // 007588ED call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007588F3 add esp, 0x04
    if (c.eax != 0) {  // 007588F8 jz 0x0075890C
        W32(c.eax, 0x7F5BA0u);  // 007588FA mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x752F40u);  // 00758900 mov dword ptr [eax+0x04], 0x752F40
        W32(c.eax + 0x8u, c.esi);  // 00758907 mov [eax+0x08], esi
        goto loc_0075890E;  // 0075890A jmp 0x0075890E
    }
    c.eax = 0u;  // 0075890C xor eax, eax
loc_0075890E:
    Push(c, 0x0u);  // 0075890E push 0x00
    Push(c, c.eax);  // 00758910 push eax
    Push(c, c.esi);  // 00758911 push esi
    Push(c, 0x0u);  // 00758912 push 0x00
    Push(c, 0x0u);  // 00758914 push 0x00
    Push(c, 0x0u);  // 00758916 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0075891E);  // 00758918 call [0x0092216C]
    c.ecx = R32(c.esp + 0x50u);  // 0075891E mov ecx, [esp+0x50]
    c.esp = c.esp + 0x18u;  // 00758922 add esp, 0x18
    c.edi = Pop(c);  // 00758925 pop edi
    W32(c.fs_base, c.ecx);  // 00758926 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0075892D pop esi
    c.esp = c.esp + 0x3Cu;  // 0075892E add esp, 0x3C
    return Ret(c);  // 00758931 ret
}

// BroLvl_eiledorf_Player_Teleport_Player_Call24EBF0_targetname (0075AC00): calls the script interface's Player_Teleport, the script interface's Player_Call24EBF0, BroLvl_eilendorf_CemeteryGates, Scr_WaitOnObject (2 times), the script interface's Player_Teleport, the script interface's Player_Call24EBF0, the script interface's GScr_GetNode ("targetname", "kelly_event6_spot"), the script interface's ScrPathNode_GetOrigin, the script interface's GScr_ActorTryTeleport, the script interface's GScr_GetNode ("targetname", "smith_event6_spot"), the script interface's ScrPathNode_GetOrigin, the script interface's GScr_ActorTryTeleport, the script interface's GScr_GetNode ("targetname", "kelly_event6_spot"), the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetNode ("targetname", "smith_event6_spot"), the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetNode ("targetname", "cemetery_wall_chain"), the script interface's GScr_SetGoalNode, the script interface's GScr_GetEntArray ("pgm74"), the script interface's Scr_SetStringByName ("done"), the script interface's GScr_GetEntArray ("cemetery_sw_obj_spot"), the script interface's ScrEnt_GetOrigin ("active"), the script interface's GScr_ObjectiveAddLocalizedWithPosition, the script interface's GScr_ObjectiveCurrent, BroLvl_eilendorf_SetTargetnamesFromOrigins ("cemetary4_mg_guy"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; sets to 1 the bytes +0x90C, +0x88C, +0x959, +0x58 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_eiledorf_Player_Teleport_Player_Call24EBF0_targetname(X86Context& c) {
    bool zf = false;  // the zero flag of the compares the jumps and moves marked zf read
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0075AC00 push 0xFFFFFFFF
    Push(c, 0x367614u);  // 0075AC02 push 0x367614
    c.eax = R32(c.fs_base);  // 0075AC07 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0075AC0D push eax
    W32(c.fs_base, c.esp);  // 0075AC0E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x30u;  // 0075AC15 sub esp, 0x30
    LoadSS(c, 0, R32(0x820360u));  // 0075AC18 movss xmm0, dword ptr [0x00820360]
    c.ecx = R32(0x922044u);  // 0075AC20 mov ecx, [0x00922044]
    Push(c, c.ebx);  // 0075AC26 push ebx
    Push(c, c.ebp);  // 0075AC27 push ebp
    Push(c, c.esi);  // 0075AC28 push esi
    Push(c, c.edi);  // 0075AC29 push edi
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0075AC2A movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(0x82035Cu));  // 0075AC30 movss xmm0, dword ptr [0x0082035C]
    c.eax = c.esp + 0x1Cu;  // 0075AC38 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0075AC3C push eax
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0075AC3D movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(0x820358u));  // 0075AC43 movss xmm0, dword ptr [0x00820358]
    Push(c, c.ecx);  // 0075AC4B push ecx
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0075AC4C movss [esp+0x2C], xmm0
    CallAt(c, R32(0x9227F4u), 0x0075AC58);  // 0075AC52 call [0x009227F4]
    c.eax = R32(0x922044u);  // 0075AC58 mov eax, [0x00922044]
    c.xmm[0] = X86Xmm{};  // 0075AC5D xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EB68u));  // 0075AC60 movss xmm1, dword ptr [0x0083EB68]
    c.edx = c.esp + 0x24u;  // 0075AC68 lea edx, [esp+0x24]
    Push(c, c.edx);  // 0075AC6C push edx
    Push(c, c.eax);  // 0075AC6D push eax
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0075AC6E movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[1].u[0]);  // 0075AC74 movss [esp+0x30], xmm1
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0075AC7A movss [esp+0x34], xmm0
    CallAt(c, R32(0x9227FCu), 0x0075AC86);  // 0075AC80 call [0x009227FC]
    c.ecx = R32(0x922030u);  // 0075AC86 mov ecx, [0x00922030]
    W8(c.ecx + 0x90Cu, uint8_t(0x1u));  // 0075AC8C mov byte ptr [ecx+0x90C], 0x01
    c.edx = R32(0x922030u);  // 0075AC93 mov edx, [0x00922030]
    W8(c.edx + 0x88Cu, uint8_t(0x1u));  // 0075AC99 mov byte ptr [edx+0x88C], 0x01
    c.eax = R32(0x922030u);  // 0075ACA0 mov eax, [0x00922030]
    W8(c.eax + 0x959u, uint8_t(0x1u));  // 0075ACA5 mov byte ptr [eax+0x959], 0x01
    c.ecx = R32(0x922030u);  // 0075ACAC mov ecx, [0x00922030]
    c.ebp = 0u;  // 0075ACB2 xor ebp, ebp
    c.esp = c.esp + 0x10u;  // 0075ACB4 add esp, 0x10
    if (c.ecx != c.ebp) {  // 0075ACB9 jz 0x0075ACC0
        c.ecx = c.ecx + 0x4u;  // 0075ACBB add ecx, 0x04
        goto loc_0075ACC2;  // 0075ACBE jmp 0x0075ACC2
    }
    c.ecx = 0u;  // 0075ACC0 xor ecx, ecx
loc_0075ACC2:
    Push(c, c.ecx);  // 0075ACC2 push ecx
    c.ecx = R32(c.ecx);  // 0075ACC3 mov ecx, [ecx]
    c.eax = c.esp;  // 0075ACC5 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0075ACC7 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 0075ACCB mov [eax], ecx
    CallAt(c, 0x0073EF00, 0x0075ACD2);  // 0075ACCD call 0x0073EF00
    c.edx = R32(0x922030u);  // 0075ACD2 mov edx, [0x00922030]
    c.eax = R32(c.edx + 0x984u);  // 0075ACD8 mov eax, [edx+0x984]
    Push(c, c.eax);  // 0075ACDE push eax
    CallAt(c, 0x0011E780, 0x0075ACE4);  // 0075ACDF call 0x0011E780
    c.ecx = R32(0x922030u);  // 0075ACE4 mov ecx, [0x00922030]
    c.edx = R32(c.ecx + 0x900u);  // 0075ACEA mov edx, [ecx+0x900]
    Push(c, c.edx);  // 0075ACF0 push edx
    CallAt(c, 0x0011E780, 0x0075ACF6);  // 0075ACF1 call 0x0011E780
    LoadSS(c, 0, R32(0x820360u));  // 0075ACF6 movss xmm0, dword ptr [0x00820360]
    c.ecx = R32(0x922044u);  // 0075ACFE mov ecx, [0x00922044]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0075AD04 movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(0x82035Cu));  // 0075AD0A movss xmm0, dword ptr [0x0082035C]
    c.eax = c.esp + 0x28u;  // 0075AD12 lea eax, [esp+0x28]
    Push(c, c.eax);  // 0075AD16 push eax
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0075AD17 movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(0x820358u));  // 0075AD1D movss xmm0, dword ptr [0x00820358]
    Push(c, c.ecx);  // 0075AD25 push ecx
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0075AD26 movss [esp+0x38], xmm0
    CallAt(c, R32(0x9227F4u), 0x0075AD32);  // 0075AD2C call [0x009227F4]
    c.eax = R32(0x922044u);  // 0075AD32 mov eax, [0x00922044]
    c.xmm[0] = X86Xmm{};  // 0075AD37 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EB68u));  // 0075AD3A movss xmm1, dword ptr [0x0083EB68]
    c.edx = c.esp + 0x30u;  // 0075AD42 lea edx, [esp+0x30]
    Push(c, c.edx);  // 0075AD46 push edx
    Push(c, c.eax);  // 0075AD47 push eax
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0075AD48 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[1].u[0]);  // 0075AD4E movss [esp+0x3C], xmm1
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0075AD54 movss [esp+0x40], xmm0
    CallAt(c, R32(0x9227FCu), 0x0075AD60);  // 0075AD5A call [0x009227FC]
    c.esp = c.esp + 0x1Cu;  // 0075AD60 add esp, 0x1C
    Push(c, 0x82DDA8u);  // 0075AD63 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 0075AD68 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0075AD71);  // 0075AD6C call 0x0011EB50
    Push(c, 0x81EFFCu);  // 0075AD71 push 0x81EFFC
    c.ecx = c.esp + 0x14u;  // 0075AD76 lea ecx, [esp+0x14]
    W32(c.esp + 0x4Cu, c.ebp);  // 0075AD7A mov [esp+0x4C], ebp
    CallAt(c, 0x0011EB50, 0x0075AD83);  // 0075AD7E call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 0075AD83 xorps xmm0, xmm0
    Push(c, c.ebp);  // 0075AD86 push ebp
    Push(c, c.ebp);  // 0075AD87 push ebp
    c.ecx = c.esp + 0x1Cu;  // 0075AD88 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0075AD8C push ecx
    c.edx = c.esp + 0x1Cu;  // 0075AD8D lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0075AD91 push edx
    W8(c.esp + 0x58u, uint8_t(0x1u));  // 0075AD92 mov byte ptr [esp+0x58], 0x01
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0075AD97 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0075AD9D movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0075ADA3 movss [esp+0x34], xmm0
    CallAt(c, R32(0x9221CCu), 0x0075ADAF);  // 0075ADA9 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0075ADAF add esp, 0x10
    c.esi = c.esi | 0xFFFFFFFFu;  // 0075ADB2 or esi, 0xFFFFFFFF
    zf = c.eax == c.esi;  // 0075ADB5 cmp eax, esi
    if (zf) c.eax = c.ebp;  // 0075ADB7 cmovz eax, ebp
    Push(c, c.eax);  // 0075ADBA push eax
    c.eax = c.esp + 0x38u;  // 0075ADBB lea eax, [esp+0x38]
    Push(c, c.eax);  // 0075ADBF push eax
    CallAt(c, R32(0x922AB8u), 0x0075ADC6);  // 0075ADC0 call [0x00922AB8]
    c.ecx = R32(c.eax);  // 0075ADC6 mov ecx, [eax]
    W32(c.esp + 0x30u, c.ecx);  // 0075ADC8 mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x4u);  // 0075ADCC mov edx, [eax+0x04]
    c.ecx = R32(0x922030u);  // 0075ADCF mov ecx, [0x00922030]
    W32(c.esp + 0x34u, c.edx);  // 0075ADD5 mov [esp+0x34], edx
    c.eax = R32(c.eax + 0x8u);  // 0075ADD9 mov eax, [eax+0x08]
    Push(c, 0x1u);  // 0075ADDC push 0x01
    W32(c.esp + 0x3Cu, c.eax);  // 0075ADDE mov [esp+0x3C], eax
    c.eax = R32(c.ecx + 0x848u);  // 0075ADE2 mov eax, [ecx+0x848]
    c.edx = c.esp + 0x28u;  // 0075ADE8 lea edx, [esp+0x28]
    Push(c, c.edx);  // 0075ADEC push edx
    c.ecx = c.esp + 0x38u;  // 0075ADED lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 0075ADF1 push ecx
    Push(c, c.eax);  // 0075ADF2 push eax
    CallAt(c, R32(0x9226F8u), 0x0075ADF9);  // 0075ADF3 call [0x009226F8]
    c.esp = c.esp + 0x18u;  // 0075ADF9 add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 0075ADFC lea ecx, [esp+0x10]
    W8(c.esp + 0x48u, uint8_t(0x0u));  // 0075AE00 mov byte ptr [esp+0x48], 0x00
    CallAt(c, 0x0011D640, 0x0075AE0A);  // 0075AE05 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0075AE0A lea ecx, [esp+0x14]
    W32(c.esp + 0x48u, c.esi);  // 0075AE0E mov [esp+0x48], esi
    CallAt(c, 0x0011D640, 0x0075AE17);  // 0075AE12 call 0x0011D640
    Push(c, 0x82DDA8u);  // 0075AE17 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0075AE1C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0075AE25);  // 0075AE20 call 0x0011EB50
    Push(c, 0x81EFE8u);  // 0075AE25 push 0x81EFE8
    c.ecx = c.esp + 0x18u;  // 0075AE2A lea ecx, [esp+0x18]
    W32(c.esp + 0x4Cu, 0x2u);  // 0075AE2E mov dword ptr [esp+0x4C], 0x02
    CallAt(c, 0x0011EB50, 0x0075AE3B);  // 0075AE36 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 0075AE3B xorps xmm0, xmm0
    Push(c, c.ebp);  // 0075AE3E push ebp
    Push(c, c.ebp);  // 0075AE3F push ebp
    c.edx = c.esp + 0x18u;  // 0075AE40 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0075AE44 push edx
    c.eax = c.esp + 0x20u;  // 0075AE45 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0075AE49 push eax
    W8(c.esp + 0x58u, uint8_t(0x3u));  // 0075AE4A mov byte ptr [esp+0x58], 0x03
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0075AE4F movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0075AE55 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0075AE5B movss [esp+0x40], xmm0
    CallAt(c, R32(0x9221CCu), 0x0075AE67);  // 0075AE61 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0075AE67 add esp, 0x10
    zf = c.eax == c.esi;  // 0075AE6A cmp eax, esi
    if (zf) c.eax = c.ebp;  // 0075AE6C cmovz eax, ebp
    Push(c, c.eax);  // 0075AE6F push eax
    c.ecx = c.esp + 0x38u;  // 0075AE70 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 0075AE74 push ecx
    CallAt(c, R32(0x922AB8u), 0x0075AE7B);  // 0075AE75 call [0x00922AB8]
    c.edx = R32(c.eax);  // 0075AE7B mov edx, [eax]
    W32(c.esp + 0x24u, c.edx);  // 0075AE7D mov [esp+0x24], edx
    c.ecx = R32(c.eax + 0x4u);  // 0075AE81 mov ecx, [eax+0x04]
    W32(c.esp + 0x28u, c.ecx);  // 0075AE84 mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x8u);  // 0075AE88 mov edx, [eax+0x08]
    c.eax = R32(0x922030u);  // 0075AE8B mov eax, [0x00922030]
    Push(c, 0x1u);  // 0075AE90 push 0x01
    W32(c.esp + 0x30u, c.edx);  // 0075AE92 mov [esp+0x30], edx
    c.eax = R32(c.eax + 0x908u);  // 0075AE96 mov eax, [eax+0x908]
    c.ecx = c.esp + 0x34u;  // 0075AE9C lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 0075AEA0 push ecx
    c.edx = c.esp + 0x2Cu;  // 0075AEA1 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0075AEA5 push edx
    Push(c, c.eax);  // 0075AEA6 push eax
    CallAt(c, R32(0x9226F8u), 0x0075AEAD);  // 0075AEA7 call [0x009226F8]
    c.esp = c.esp + 0x18u;  // 0075AEAD add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 0075AEB0 lea ecx, [esp+0x14]
    W8(c.esp + 0x48u, uint8_t(0x2u));  // 0075AEB4 mov byte ptr [esp+0x48], 0x02
    CallAt(c, 0x0011D640, 0x0075AEBE);  // 0075AEB9 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0075AEBE lea ecx, [esp+0x10]
    W32(c.esp + 0x48u, c.esi);  // 0075AEC2 mov [esp+0x48], esi
    CallAt(c, 0x0011D640, 0x0075AECB);  // 0075AEC6 call 0x0011D640
    Push(c, 0x82DDA8u);  // 0075AECB push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 0075AED0 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0075AED9);  // 0075AED4 call 0x0011EB50
    c.ebx = 0x4u;  // 0075AED9 mov ebx, 0x04
    Push(c, 0x81EFFCu);  // 0075AEDE push 0x81EFFC
    c.ecx = c.esp + 0x14u;  // 0075AEE3 lea ecx, [esp+0x14]
    W32(c.esp + 0x4Cu, c.ebx);  // 0075AEE7 mov [esp+0x4C], ebx
    CallAt(c, 0x0011EB50, 0x0075AEF0);  // 0075AEEB call 0x0011EB50
    Push(c, c.ebp);  // 0075AEF0 push ebp
    Push(c, c.ebp);  // 0075AEF1 push ebp
    c.eax = c.esp + 0x20u;  // 0075AEF2 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0075AEF6 push eax
    c.ecx = c.esp + 0x1Cu;  // 0075AEF7 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0075AEFB push ecx
    W8(c.esp + 0x58u, uint8_t(0x5u));  // 0075AEFC mov byte ptr [esp+0x58], 0x05
    CallAt(c, R32(0x9221CCu), 0x0075AF07);  // 0075AF01 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0075AF07 add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x14u, c.eax);  // 0075AF0C mov [esp+0x14], eax
    if (ua == ub) {  // 0075AF10 jnz 0x0075AF16
        W32(c.esp + 0x14u, c.ebp);  // 0075AF12 mov [esp+0x14], ebp
    }
    c.edx = R32(0x922030u);  // 0075AF16 mov edx, [0x00922030]
    c.eax = R32(c.edx + 0x848u);  // 0075AF1C mov eax, [edx+0x848]
    c.ecx = c.esp + 0x14u;  // 0075AF22 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0075AF26 push ecx
    Push(c, c.eax);  // 0075AF27 push eax
    CallAt(c, R32(0x922688u), 0x0075AF2E);  // 0075AF28 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0075AF2E add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0075AF31 lea ecx, [esp+0x10]
    W8(c.esp + 0x48u, uint8_t((c.ebx & 0xFF)));  // 0075AF35 mov byte ptr [esp+0x48], bl
    CallAt(c, 0x0011D640, 0x0075AF3E);  // 0075AF39 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 0075AF3E lea ecx, [esp+0x18]
    W32(c.esp + 0x48u, c.esi);  // 0075AF42 mov [esp+0x48], esi
    CallAt(c, 0x0011D640, 0x0075AF4B);  // 0075AF46 call 0x0011D640
    Push(c, 0x82DDA8u);  // 0075AF4B push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0075AF50 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0075AF59);  // 0075AF54 call 0x0011EB50
    c.ebx = 0x6u;  // 0075AF59 mov ebx, 0x06
    Push(c, 0x81EFE8u);  // 0075AF5E push 0x81EFE8
    c.ecx = c.esp + 0x18u;  // 0075AF63 lea ecx, [esp+0x18]
    W32(c.esp + 0x4Cu, c.ebx);  // 0075AF67 mov [esp+0x4C], ebx
    CallAt(c, 0x0011EB50, 0x0075AF70);  // 0075AF6B call 0x0011EB50
    Push(c, c.ebp);  // 0075AF70 push ebp
    Push(c, c.ebp);  // 0075AF71 push ebp
    c.edx = c.esp + 0x18u;  // 0075AF72 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0075AF76 push edx
    c.eax = c.esp + 0x20u;  // 0075AF77 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0075AF7B push eax
    W8(c.esp + 0x58u, uint8_t(0x7u));  // 0075AF7C mov byte ptr [esp+0x58], 0x07
    CallAt(c, R32(0x9221CCu), 0x0075AF87);  // 0075AF81 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0075AF87 add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x18u, c.eax);  // 0075AF8C mov [esp+0x18], eax
    if (ua == ub) {  // 0075AF90 jnz 0x0075AF96
        W32(c.esp + 0x18u, c.ebp);  // 0075AF92 mov [esp+0x18], ebp
    }
    c.ecx = R32(0x922030u);  // 0075AF96 mov ecx, [0x00922030]
    c.eax = R32(c.ecx + 0x908u);  // 0075AF9C mov eax, [ecx+0x908]
    c.edx = c.esp + 0x18u;  // 0075AFA2 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0075AFA6 push edx
    Push(c, c.eax);  // 0075AFA7 push eax
    CallAt(c, R32(0x922688u), 0x0075AFAE);  // 0075AFA8 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0075AFAE add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0075AFB1 lea ecx, [esp+0x14]
    W8(c.esp + 0x48u, uint8_t((c.ebx & 0xFF)));  // 0075AFB5 mov byte ptr [esp+0x48], bl
    CallAt(c, 0x0011D640, 0x0075AFBE);  // 0075AFB9 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0075AFBE lea ecx, [esp+0x10]
    W32(c.esp + 0x48u, c.esi);  // 0075AFC2 mov [esp+0x48], esi
    CallAt(c, 0x0011D640, 0x0075AFCB);  // 0075AFC6 call 0x0011D640
    Push(c, 0x82DDA8u);  // 0075AFCB push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0075AFD0 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0075AFD9);  // 0075AFD4 call 0x0011EB50
    c.ebx = 0x8u;  // 0075AFD9 mov ebx, 0x08
    Push(c, 0x81EFD4u);  // 0075AFDE push 0x81EFD4
    c.ecx = c.esp + 0x18u;  // 0075AFE3 lea ecx, [esp+0x18]
    W32(c.esp + 0x4Cu, c.ebx);  // 0075AFE7 mov [esp+0x4C], ebx
    CallAt(c, 0x0011EB50, 0x0075AFF0);  // 0075AFEB call 0x0011EB50
    Push(c, c.ebp);  // 0075AFF0 push ebp
    Push(c, c.ebp);  // 0075AFF1 push ebp
    c.eax = c.esp + 0x18u;  // 0075AFF2 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0075AFF6 push eax
    c.ecx = c.esp + 0x20u;  // 0075AFF7 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0075AFFB push ecx
    W8(c.esp + 0x58u, uint8_t(0x9u));  // 0075AFFC mov byte ptr [esp+0x58], 0x09
    CallAt(c, R32(0x9221CCu), 0x0075B007);  // 0075B001 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0075B007 add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x18u, c.eax);  // 0075B00C mov [esp+0x18], eax
    if (ua == ub) {  // 0075B010 jnz 0x0075B016
        W32(c.esp + 0x18u, c.ebp);  // 0075B012 mov [esp+0x18], ebp
    }
    c.eax = R32(0x922044u);  // 0075B016 mov eax, [0x00922044]
    c.edx = c.esp + 0x18u;  // 0075B01B lea edx, [esp+0x18]
    Push(c, c.edx);  // 0075B01F push edx
    Push(c, c.eax);  // 0075B020 push eax
    CallAt(c, R32(0x922618u), 0x0075B027);  // 0075B021 call [0x00922618]
    c.esp = c.esp + 0x8u;  // 0075B027 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0075B02A lea ecx, [esp+0x14]
    W8(c.esp + 0x48u, uint8_t((c.ebx & 0xFF)));  // 0075B02E mov byte ptr [esp+0x48], bl
    CallAt(c, 0x0011D640, 0x0075B037);  // 0075B032 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0075B037 lea ecx, [esp+0x10]
    W32(c.esp + 0x48u, c.esi);  // 0075B03B mov [esp+0x48], esi
    CallAt(c, 0x0011D640, 0x0075B044);  // 0075B03F call 0x0011D640
    Push(c, 0x820350u);  // 0075B044 push 0x820350
    c.ecx = c.esp + 0x1Cu;  // 0075B049 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0075B052);  // 0075B04D call 0x0011EB50
    Push(c, c.ebp);  // 0075B052 push ebp
    Push(c, c.ebp);  // 0075B053 push ebp
    Push(c, c.ebp);  // 0075B054 push ebp
    c.ecx = c.esp + 0x24u;  // 0075B055 lea ecx, [esp+0x24]
    Push(c, 0xEE2890D4u);  // 0075B059 push 0xEE2890D4
    Push(c, c.ecx);  // 0075B05E push ecx
    W32(c.esp + 0x5Cu, 0xAu);  // 0075B05F mov dword ptr [esp+0x5C], 0x0A
    CallAt(c, R32(0x9221C4u), 0x0075B06D);  // 0075B067 call [0x009221C4]
    c.edx = R32(0x922030u);  // 0075B06D mov edx, [0x00922030]
    c.esp = c.esp + 0x14u;  // 0075B073 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 0075B076 lea ecx, [esp+0x18]
    W32(c.edx + 0x1D0u, c.eax);  // 0075B07A mov [edx+0x1D0], eax
    W32(c.esp + 0x48u, c.esi);  // 0075B080 mov [esp+0x48], esi
    CallAt(c, 0x0011D640, 0x0075B089);  // 0075B084 call 0x0011D640
    Push(c, 0x83AE34u);  // 0075B089 push 0x83AE34
    c.ecx = c.esp + 0x1Cu;  // 0075B08E lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0075B097);  // 0075B092 call 0x0011EB50
    Push(c, 0x5C578BA7u);  // 0075B097 push 0x5C578BA7
    c.eax = c.esp + 0x1Cu;  // 0075B09C lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0075B0A0 push eax
    Push(c, 0x1u);  // 0075B0A1 push 0x01
    W32(c.esp + 0x54u, 0xBu);  // 0075B0A3 mov dword ptr [esp+0x54], 0x0B
    CallAt(c, R32(0x9222B0u), 0x0075B0B1);  // 0075B0AB call [0x009222B0]
    c.esp = c.esp + 0xCu;  // 0075B0B1 add esp, 0x0C
    c.ecx = c.esp + 0x18u;  // 0075B0B4 lea ecx, [esp+0x18]
    W32(c.esp + 0x48u, c.esi);  // 0075B0B8 mov [esp+0x48], esi
    CallAt(c, 0x0011D640, 0x0075B0C1);  // 0075B0BC call 0x0011D640
    Push(c, 0x820338u);  // 0075B0C1 push 0x820338
    c.ecx = c.esp + 0x1Cu;  // 0075B0C6 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0075B0CF);  // 0075B0CA call 0x0011EB50
    Push(c, c.ebp);  // 0075B0CF push ebp
    Push(c, c.ebp);  // 0075B0D0 push ebp
    Push(c, c.ebp);  // 0075B0D1 push ebp
    c.ecx = c.esp + 0x24u;  // 0075B0D2 lea ecx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 0075B0D6 push 0xD786B4C
    Push(c, c.ecx);  // 0075B0DB push ecx
    W32(c.esp + 0x5Cu, 0xCu);  // 0075B0DC mov dword ptr [esp+0x5C], 0x0C
    CallAt(c, R32(0x9221C4u), 0x0075B0EA);  // 0075B0E4 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0075B0EA add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 0075B0ED lea ecx, [esp+0x18]
    c.edi = c.eax;  // 0075B0F1 mov edi, eax
    W32(c.esp + 0x48u, c.esi);  // 0075B0F3 mov [esp+0x48], esi
    CallAt(c, 0x0011D640, 0x0075B0FC);  // 0075B0F7 call 0x0011D640
    Push(c, 0x83AECCu);  // 0075B0FC push 0x83AECC
    c.ecx = c.esp + 0x1Cu;  // 0075B101 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0075B10A);  // 0075B105 call 0x0011EB50
    c.edx = c.esp + 0x34u;  // 0075B10A lea edx, [esp+0x34]
    Push(c, c.edi);  // 0075B10E push edi
    Push(c, c.edx);  // 0075B10F push edx
    W32(c.esp + 0x50u, 0xDu);  // 0075B110 mov dword ptr [esp+0x50], 0x0D
    CallAt(c, R32(0x922B20u), 0x0075B11E);  // 0075B118 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0075B11E mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0075B120 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0075B123 mov eax, [eax+0x08]
    W32(c.esp + 0x30u, c.ecx);  // 0075B126 mov [esp+0x30], ecx
    c.ecx = c.esp + 0x30u;  // 0075B12A lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0075B12E push ecx
    W32(c.esp + 0x38u, c.edx);  // 0075B12F mov [esp+0x38], edx
    Push(c, 0x5C578BA5u);  // 0075B133 push 0x5C578BA5
    c.edx = c.esp + 0x28u;  // 0075B138 lea edx, [esp+0x28]
    W32(c.esp + 0x40u, c.eax);  // 0075B13C mov [esp+0x40], eax
    Push(c, c.edx);  // 0075B140 push edx
    Push(c, 0x2u);  // 0075B141 push 0x02
    CallAt(c, R32(0x9222B4u), 0x0075B149);  // 0075B143 call [0x009222B4]
    c.esp = c.esp + 0x18u;  // 0075B149 add esp, 0x18
    c.ecx = c.esp + 0x18u;  // 0075B14C lea ecx, [esp+0x18]
    W32(c.esp + 0x48u, c.esi);  // 0075B150 mov [esp+0x48], esi
    CallAt(c, 0x0011D640, 0x0075B159);  // 0075B154 call 0x0011D640
    Push(c, 0x2u);  // 0075B159 push 0x02
    CallAt(c, R32(0x9222D0u), 0x0075B161);  // 0075B15B call [0x009222D0]
    c.eax = R32(0x922030u);  // 0075B161 mov eax, [0x00922030]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x84Cu)));  // 0075B166 mov cl, byte ptr [eax+0x84C]
    c.esp = c.esp + 0x4u;  // 0075B16C add esp, 0x04
    if ((c.ecx & 0xFF) != 0) {  // 0075B171 jz 0x0075B191
        Push(c, c.ecx);  // 0075B173 push ecx
        c.ecx = c.esp;  // 0075B174 mov ecx, esp
        W32(c.esp + 0x1Cu, c.esp);  // 0075B176 mov [esp+0x1C], esp
        Push(c, 0x81E690u);  // 0075B17A push 0x81E690
        CallAt(c, 0x0011EB50, 0x0075B184);  // 0075B17F call 0x0011EB50
        CallAt(c, 0x0074A790, 0x0075B189);  // 0075B184 call 0x0074A790
        c.eax = R32(0x922030u);  // 0075B189 mov eax, [0x00922030]
        c.esp = c.esp + 0x4u;  // 0075B18E add esp, 0x04
    }
    if (c.eax != c.ebp) {  // 0075B193 jz 0x0075B19A
        c.eax = c.eax + 0x4u;  // 0075B195 add eax, 0x04
        goto loc_0075B19C;  // 0075B198 jmp 0x0075B19C
    }
    c.eax = 0u;  // 0075B19A xor eax, eax
loc_0075B19C:
    c.esi = R32(c.eax);  // 0075B19C mov esi, [eax]
    Push(c, 0xCu);  // 0075B19E push 0x0C
    CallAt(c, R32(0x922928u), 0x0075B1A6);  // 0075B1A0 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0075B1A6 add esp, 0x04
    if (c.eax != c.ebp) {  // 0075B1AB jz 0x0075B1BF
        W32(c.eax, 0x7F5BA0u);  // 0075B1AD mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x75AB10u);  // 0075B1B3 mov dword ptr [eax+0x04], 0x75AB10
        W32(c.eax + 0x8u, c.esi);  // 0075B1BA mov [eax+0x08], esi
        goto loc_0075B1C1;  // 0075B1BD jmp 0x0075B1C1
    }
    c.eax = 0u;  // 0075B1BF xor eax, eax
loc_0075B1C1:
    Push(c, c.ebp);  // 0075B1C1 push ebp
    Push(c, c.eax);  // 0075B1C2 push eax
    Push(c, c.esi);  // 0075B1C3 push esi
    Push(c, c.ebp);  // 0075B1C4 push ebp
    Push(c, c.ebp);  // 0075B1C5 push ebp
    Push(c, c.ebp);  // 0075B1C6 push ebp
    CallAt(c, R32(0x92216Cu), 0x0075B1CD);  // 0075B1C7 call [0x0092216C]
    c.eax = R32(0x922030u);  // 0075B1CD mov eax, [0x00922030]
    c.esp = c.esp + 0x18u;  // 0075B1D2 add esp, 0x18
    if (c.eax != c.ebp) {  // 0075B1D7 jz 0x0075B1DE
        c.eax = c.eax + 0x4u;  // 0075B1D9 add eax, 0x04
        goto loc_0075B1E0;  // 0075B1DC jmp 0x0075B1E0
    }
    c.eax = 0u;  // 0075B1DE xor eax, eax
loc_0075B1E0:
    c.esi = R32(c.eax);  // 0075B1E0 mov esi, [eax]
    Push(c, 0xCu);  // 0075B1E2 push 0x0C
    CallAt(c, R32(0x922928u), 0x0075B1EA);  // 0075B1E4 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0075B1EA add esp, 0x04
    if (c.eax != c.ebp) {  // 0075B1EF jz 0x0075B203
        W32(c.eax, 0x7F5BA0u);  // 0075B1F1 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x74ACE0u);  // 0075B1F7 mov dword ptr [eax+0x04], 0x74ACE0
        W32(c.eax + 0x8u, c.esi);  // 0075B1FE mov [eax+0x08], esi
        goto loc_0075B205;  // 0075B201 jmp 0x0075B205
    }
    c.eax = 0u;  // 0075B203 xor eax, eax
loc_0075B205:
    Push(c, c.ebp);  // 0075B205 push ebp
    Push(c, c.eax);  // 0075B206 push eax
    Push(c, c.esi);  // 0075B207 push esi
    Push(c, c.ebp);  // 0075B208 push ebp
    Push(c, c.ebp);  // 0075B209 push ebp
    Push(c, c.ebp);  // 0075B20A push ebp
    CallAt(c, R32(0x92216Cu), 0x0075B211);  // 0075B20B call [0x0092216C]
    c.eax = R32(0x922030u);  // 0075B211 mov eax, [0x00922030]
    c.esp = c.esp + 0x18u;  // 0075B216 add esp, 0x18
    if (c.eax != c.ebp) {  // 0075B21B jz 0x0075B222
        c.eax = c.eax + 0x4u;  // 0075B21D add eax, 0x04
        goto loc_0075B224;  // 0075B220 jmp 0x0075B224
    }
    c.eax = 0u;  // 0075B222 xor eax, eax
loc_0075B224:
    c.esi = R32(c.eax);  // 0075B224 mov esi, [eax]
    Push(c, 0xCu);  // 0075B226 push 0x0C
    CallAt(c, R32(0x922928u), 0x0075B22E);  // 0075B228 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0075B22E add esp, 0x04
    if (c.eax != c.ebp) {  // 0075B233 jz 0x0075B247
        W32(c.eax, 0x7F5BA0u);  // 0075B235 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x74AE00u);  // 0075B23B mov dword ptr [eax+0x04], 0x74AE00
        W32(c.eax + 0x8u, c.esi);  // 0075B242 mov [eax+0x08], esi
        goto loc_0075B249;  // 0075B245 jmp 0x0075B249
    }
    c.eax = 0u;  // 0075B247 xor eax, eax
loc_0075B249:
    Push(c, c.ebp);  // 0075B249 push ebp
    Push(c, c.eax);  // 0075B24A push eax
    Push(c, c.esi);  // 0075B24B push esi
    Push(c, c.ebp);  // 0075B24C push ebp
    Push(c, c.ebp);  // 0075B24D push ebp
    Push(c, c.ebp);  // 0075B24E push ebp
    CallAt(c, R32(0x92216Cu), 0x0075B255);  // 0075B24F call [0x0092216C]
    c.ecx = R32(c.esp + 0x58u);  // 0075B255 mov ecx, [esp+0x58]
    c.esp = c.esp + 0x18u;  // 0075B259 add esp, 0x18
    c.edi = Pop(c);  // 0075B25C pop edi
    c.esi = Pop(c);  // 0075B25D pop esi
    c.ebp = Pop(c);  // 0075B25E pop ebp
    W32(c.fs_base, c.ecx);  // 0075B25F mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0075B266 pop ebx
    c.esp = c.esp + 0x3Cu;  // 0075B267 add esp, 0x3C
    return Ret(c);  // 0075B26A ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00745920) { decomp::BroLvl_eilendorf_FlakvierlingFireTargets(ctx); }
DECOMP_FUNC(0074AE00) { decomp::BroLvl_eiledorf_Wait_GetEntArray_PtrVector_Assign_PROLOGUE_45C270_7497F0_cemetary_germans3(ctx); }
DECOMP_FUNC(0074B450) { decomp::BroLvl_eilendorf_Trench1Bunker1(ctx); }
DECOMP_FUNC(00758330) { decomp::BroLvl_eilendorf_EnteringFv1(ctx); }
DECOMP_FUNC(0075AC00) { decomp::BroLvl_eiledorf_Player_Teleport_Player_Call24EBF0_targetname(ctx); }
