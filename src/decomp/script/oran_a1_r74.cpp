// script / ORAN mission section, agent 1 round 74: oran level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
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

// BroLvl_oran_WaitFramesLoop_4666A0 (004666A0): the texts flakvierling_1; calls ScriptString_FromText, BroScr_FindLevelVehicleByTargetname, Scr_WaitFrames, Mission_NamedEntShow; the script interface's 0x9228A8, 0x9221A4; a loop
void BroLvl_oran_WaitFramesLoop_4666A0(X86Context& c) {
    c.esp = c.esp - 0x8u;  // 004666A0 sub esp, 0x08
loc_004666A3:
    Push(c, c.ecx);  // 004666A3 push ecx
    c.ecx = c.esp;  // 004666A4 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 004666A6 mov [esp+0x04], esp
    Push(c, 0x7F8CB8u);  // 004666AA push 0x7F8CB8
    CallAt(c, 0x0011EB50, 0x004666B4);  // 004666AF call 0x0011EB50
    c.eax = c.esp + 0x8u;  // 004666B4 lea eax, [esp+0x08]
    Push(c, c.eax);  // 004666B8 push eax
    CallAt(c, 0x001366B0, 0x004666BE);  // 004666B9 call 0x001366B0
    c.eax = R32(c.eax);  // 004666BE mov eax, [eax]
    Push(c, c.eax);  // 004666C0 push eax
    CallAt(c, R32(0x9228A8u), 0x004666C7);  // 004666C1 call [0x009228A8]
    c.ecx = R32(0x921D04u);  // 004666C7 mov ecx, [0x00921D04]
    c.edx = R32(c.ecx + 0x7F8u);  // 004666CD mov edx, [ecx+0x7F8]
    c.esp = c.esp + 0xCu;  // 004666D3 add esp, 0x0C
    if (c.eax == c.edx) {  // 004666D8 jnz 0x004666E6
        Push(c, 0x0u);  // 004666DA push 0x00
        CallAt(c, 0x0011E540, 0x004666E1);  // 004666DC call 0x0011E540
        c.esp = c.esp + 0x4u;  // 004666E1 add esp, 0x04
        goto loc_004666A3;  // 004666E4 jmp 0x004666A3
    }
    c.ecx = R32(c.ecx + 0x7F8u);  // 004666E6 mov ecx, [ecx+0x7F8]
    Push(c, 0xD811B462u);  // 004666EC push 0xD811B462
    Push(c, c.ecx);  // 004666F1 push ecx
    CallAt(c, R32(0x9221A4u), 0x004666F8);  // 004666F2 call [0x009221A4]
    c.esp = c.esp + 0x4u;  // 004666F8 add esp, 0x04
    W32(c.esp + 0x8u, c.esp);  // 004666FB mov [esp+0x08], esp
    c.eax = c.esp;  // 004666FF mov eax, esp
    Push(c, c.ecx);  // 00466701 push ecx
    c.ecx = c.esp;  // 00466702 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 00466704 mov [esp+0x0C], esp
    Push(c, 0x7F8CB8u);  // 00466708 push 0x7F8CB8
    W8(c.eax, uint8_t(0x0u));  // 0046670D mov byte ptr [eax], 0x00
    CallAt(c, 0x0011EB50, 0x00466715);  // 00466710 call 0x0011EB50
    CallAt(c, 0x00136990, 0x0046671A);  // 00466715 call 0x00136990
    c.esp = c.esp + 0x10u;  // 0046671A add esp, 0x10
    return Ret(c);  // 0046671D ret
}

// BroLvl_oran_WaitTillLoop_466BD0 (00466BD0): calls Scr_WaitTill; the script interface's 0x922188, 0x922B90, 0x9228D4; a loop
void BroLvl_oran_WaitTillLoop_466BD0(X86Context& c) {
    Push(c, c.esi);  // 00466BD0 push esi
    c.esi = R32(c.esp + 0x8u);  // 00466BD1 mov esi, [esp+0x08]
    Push(c, c.edi);  // 00466BD5 push edi
    Push(c, 0x6730AE8u);  // 00466BD6 push 0x6730AE8
    Push(c, c.esi);  // 00466BDB push esi
    CallAt(c, R32(0x922188u), 0x00466BE2);  // 00466BDC call [0x00922188]
    Push(c, c.esi);  // 00466BE2 push esi
    CallAt(c, R32(0x922B90u), 0x00466BE9);  // 00466BE3 call [0x00922B90]
    c.ecx = 0u;  // 00466BE9 xor ecx, ecx
    c.esp = c.esp + 0xCu;  // 00466BEB add esp, 0x0C
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 00466BF0 setnle cl
    c.eax = c.ecx;  // 00466BF3 mov eax, ecx
    if (c.eax == 0) goto loc_00466C31;  // 00466BF7 jz 0x00466C31
    c.edi = 0xAC1C7BACu;  // 00466BF9 mov edi, 0xAC1C7BAC
    c.edi = c.edi;  // 00466BFE mov edi, edi
loc_00466C00:
    Push(c, c.edi);  // 00466C00 push edi
    Push(c, c.ecx);  // 00466C01 push ecx
    c.eax = c.esp;  // 00466C02 mov eax, esp
    W32(c.eax, c.esi);  // 00466C04 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00466C0B);  // 00466C06 call 0x0011E570
    Push(c, c.esi);  // 00466C0B push esi
    CallAt(c, R32(0x922B90u), 0x00466C12);  // 00466C0C call [0x00922B90]
    c.esp = c.esp + 0xCu;  // 00466C12 add esp, 0x0C
    if (int32_t(c.eax) > 0) {  // 00466C17 jle 0x00466C23
        Push(c, c.esi);  // 00466C19 push esi
        CallAt(c, R32(0x9228D4u), 0x00466C20);  // 00466C1A call [0x009228D4]
        c.esp = c.esp + 0x4u;  // 00466C20 add esp, 0x04
    }
    Push(c, c.esi);  // 00466C23 push esi
    CallAt(c, R32(0x922B90u), 0x00466C2A);  // 00466C24 call [0x00922B90]
    c.esp = c.esp + 0x4u;  // 00466C2A add esp, 0x04
    if (int32_t(c.eax) > 0) goto loc_00466C00;  // 00466C2F jnle 0x00466C00
loc_00466C31:
    c.edi = Pop(c);  // 00466C31 pop edi
    c.esi = Pop(c);  // 00466C32 pop esi
    return Ret(c);  // 00466C33 ret
}

// BroLvl_oran_WaitLoop_4673A0 (004673A0): calls Scr_Wait, Scr_WaitFrames; the script interface's 0x922188, 0x922B38, 0x9221A4; a loop
void BroLvl_oran_WaitLoop_4673A0(X86Context& c) {
    double da = 0, db = 0;
    Push(c, c.esi);  // 004673A0 push esi
    c.esi = R32(c.esp + 0x8u);  // 004673A1 mov esi, [esp+0x08]
    Push(c, 0x8AB1D0Cu);  // 004673A5 push 0x8AB1D0C
    Push(c, c.esi);  // 004673AA push esi
    CallAt(c, R32(0x922188u), 0x004673B1);  // 004673AB call [0x00922188]
    Push(c, 0x3F800000u);  // 004673B1 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x004673BB);  // 004673B6 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 004673BB add esp, 0x0C
    c.edi = c.edi;  // 004673BE mov edi, edi
loc_004673C0:
    Push(c, c.esi);  // 004673C0 push esi
    CallAt(c, R32(0x922B38u), 0x004673C7);  // 004673C1 call [0x00922B38]
    x87_push(c, double(F(0x83EB24u)));  // 004673C7 fld [0x0083EB24]
    c.esp = c.esp + 0x4u;  // 004673CD add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 004673D0 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 004673D2 fstp st0
    if (da > db) {  // 004673D4 jbe 0x004673DD
        c.eax = 0x1u;  // 004673D6 mov eax, 0x01
        goto loc_004673DF;  // 004673DB jmp 0x004673DF
    }
    c.eax = 0u;  // 004673DD xor eax, eax
loc_004673DF:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004673DF cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 004673EA lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 004673EE jp 0x004673FC
        Push(c, 0x0u);  // 004673F0 push 0x00
        CallAt(c, 0x0011E540, 0x004673F7);  // 004673F2 call 0x0011E540
        c.esp = c.esp + 0x4u;  // 004673F7 add esp, 0x04
        goto loc_004673C0;  // 004673FA jmp 0x004673C0
    }
    Push(c, 0x8AB1D0Cu);  // 004673FC push 0x8AB1D0C
    Push(c, c.esi);  // 00467401 push esi
    CallAt(c, R32(0x9221A4u), 0x00467408);  // 00467402 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 00467408 add esp, 0x08
    c.esi = Pop(c);  // 0046740B pop esi
    return Ret(c);  // 0046740C ret
}

// BroLvl_oran_Wait_467410 (00467410): the texts script_origin, plane_explode_ground_a; calls ScriptString_FromText, ScriptString_Release, Scr_Wait; the script interface's 0x9222F0, 0x9221DC, 0x922540; an SEH frame
void BroLvl_oran_Wait_467410(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00467410 push 0xFFFFFFFF
    Push(c, 0x33F316u);  // 00467412 push 0x33F316
    c.eax = R32(c.fs_base);  // 00467417 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0046741D push eax
    W32(c.fs_base, c.esp);  // 0046741E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00467425 sub esp, 0x08
    Push(c, c.esi);  // 00467428 push esi
    Push(c, 0x83AB88u);  // 00467429 push 0x83AB88
    c.ecx = c.esp + 0x8u;  // 0046742E lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00467437);  // 00467432 call 0x0011EB50
    Push(c, 0x0u);  // 00467437 push 0x00
    c.eax = c.esp + 0x24u;  // 00467439 lea eax, [esp+0x24]
    Push(c, c.eax);  // 0046743D push eax
    c.ecx = c.esp + 0xCu;  // 0046743E lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00467442 push ecx
    W32(c.esp + 0x20u, 0x0u);  // 00467443 mov dword ptr [esp+0x20], 0x00
    CallAt(c, R32(0x9222F0u), 0x00467451);  // 0046744B call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 00467451 add esp, 0x0C
    c.ecx = c.esp + 0x4u;  // 00467454 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 00467458 mov esi, eax
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0046745A mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00467467);  // 00467462 call 0x0011D640
    Push(c, 0x7F5DF4u);  // 00467467 push 0x7F5DF4
    c.ecx = c.esp + 0xCu;  // 0046746C lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00467475);  // 00467470 call 0x0011EB50
    Push(c, 0x0u);  // 00467475 push 0x00
    Push(c, 0x0u);  // 00467477 push 0x00
    Push(c, 0x0u);  // 00467479 push 0x00
    c.edx = c.esp + 0x14u;  // 0046747B lea edx, [esp+0x14]
    Push(c, c.edx);  // 0046747F push edx
    Push(c, c.esi);  // 00467480 push esi
    W32(c.esp + 0x28u, 0x1u);  // 00467481 mov dword ptr [esp+0x28], 0x01
    CallAt(c, R32(0x9221DCu), 0x0046748F);  // 00467489 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0046748F add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 00467492 lea ecx, [esp+0x08]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 00467496 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004674A3);  // 0046749E call 0x0011D640
    Push(c, 0x40A00000u);  // 004674A3 push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x004674AD);  // 004674A8 call 0x0011E4F0
    Push(c, c.esi);  // 004674AD push esi
    CallAt(c, R32(0x922540u), 0x004674B4);  // 004674AE call [0x00922540]
    c.ecx = R32(c.esp + 0x14u);  // 004674B4 mov ecx, [esp+0x14]
    c.esp = c.esp + 0x8u;  // 004674B8 add esp, 0x08
    c.esi = Pop(c);  // 004674BB pop esi
    W32(c.fs_base, c.ecx);  // 004674BC mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 004674C3 add esp, 0x14
    return Ret(c);  // 004674C6 ret
}

// BroLvl_oran_Wait_46B170 (0046B170): calls Scr_Wait, ScriptString_Release; the script interface's 0x92220C; an SEH frame
void BroLvl_oran_Wait_46B170(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 0046B170 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0046B176 push 0xFFFFFFFF
    Push(c, 0x33F4E5u);  // 0046B178 push 0x33F4E5
    Push(c, c.eax);  // 0046B17D push eax
    W32(c.fs_base, c.esp);  // 0046B17E mov fs:[0x00000000], esp
    c.ecx = R32(c.esp + 0x1Cu);  // 0046B185 mov ecx, [esp+0x1C]
    W32(c.esp + 0x1Cu, c.ecx);  // 0046B189 mov [esp+0x1C], ecx
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 0046B18D movss xmm0, dword ptr [esp+0x1C]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 0046B19A lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.esp + 0x8u, 0x0u);  // 0046B19E mov dword ptr [esp+0x08], 0x00
    if (EvenParity(ua & ub)) {  // 0046B1A6 jnp 0x0046B1B1
        Push(c, c.ecx);  // 0046B1A8 push ecx
        CallAt(c, 0x0011E4F0, 0x0046B1AE);  // 0046B1A9 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 0046B1AE add esp, 0x04
    }
    c.eax = R32(c.esp + 0x18u);  // 0046B1B1 mov eax, [esp+0x18]
    ua = c.eax; ub = R32(0x922EB4u);
    Push(c, 0x0u);  // 0046B1BB push 0x00
    if (ua != ub) {  // 0046B1BD jz 0x0046B1CC
        c.ecx = R32(c.esp + 0x14u);  // 0046B1BF mov ecx, [esp+0x14]
        Push(c, c.eax);  // 0046B1C3 push eax
        c.eax = c.esp + 0x1Cu;  // 0046B1C4 lea eax, [esp+0x1C]
        Push(c, c.eax);  // 0046B1C8 push eax
        Push(c, c.ecx);  // 0046B1C9 push ecx
        goto loc_0046B1D8;  // 0046B1CA jmp 0x0046B1D8
    }
    c.eax = R32(c.esp + 0x14u);  // 0046B1CC mov eax, [esp+0x14]
    Push(c, 0x0u);  // 0046B1D0 push 0x00
    c.edx = c.esp + 0x1Cu;  // 0046B1D2 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0046B1D6 push edx
    Push(c, c.eax);  // 0046B1D7 push eax
loc_0046B1D8:
    CallAt(c, R32(0x92220Cu), 0x0046B1DE);  // 0046B1D8 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0046B1DE add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 0046B1E1 lea ecx, [esp+0x14]
    W32(c.esp + 0x8u, 0xFFFFFFFFu);  // 0046B1E5 mov dword ptr [esp+0x08], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0046B1F2);  // 0046B1ED call 0x0011D640
    c.ecx = R32(c.esp);  // 0046B1F2 mov ecx, [esp]
    W32(c.fs_base, c.ecx);  // 0046B1F5 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0xCu;  // 0046B1FC add esp, 0x0C
    return Ret(c);  // 0046B1FF ret
}

// BroLvl_oran_WaitTill_46B200 (0046B200): calls Scr_WaitTill, Scr_Wait, ScriptString_Release; the script interface's 0x92220C; an SEH frame
void BroLvl_oran_WaitTill_46B200(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0046B200 push 0xFFFFFFFF
    Push(c, 0x33F4F7u);  // 0046B202 push 0x33F4F7
    c.eax = R32(c.fs_base);  // 0046B207 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0046B20D push eax
    W32(c.fs_base, c.esp);  // 0046B20E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0046B215 push ecx
    Push(c, c.esi);  // 0046B216 push esi
    c.eax = R32(c.esp + 0x20u);  // 0046B217 mov eax, [esp+0x20]
    W32(c.esp + 0x4u, c.eax);  // 0046B21B mov [esp+0x04], eax
    LoadSS(c, 0, R32(c.esp + 0x4u));  // 0046B21F movss xmm0, dword ptr [esp+0x04]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 0046B22C lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.esp + 0x10u, 0x0u);  // 0046B230 mov dword ptr [esp+0x10], 0x00
    if (!EvenParity(ua & ub)) {  // 0046B238 jp 0x0046B243
        c.xmm[0] = X86Xmm{};  // 0046B23A xorps xmm0, xmm0
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0046B23D movss [esp+0x20], xmm0
    }
    c.esi = R32(c.esp + 0x18u);  // 0046B243 mov esi, [esp+0x18]
    Push(c, 0x0u);  // 0046B247 push 0x00
    Push(c, 0xF7458E42u);  // 0046B249 push 0xF7458E42
    c.ecx = c.esp + 0x24u;  // 0046B24E lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0046B252 push ecx
    Push(c, c.esi);  // 0046B253 push esi
    CallAt(c, R32(0x92220Cu), 0x0046B25A);  // 0046B254 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0046B25A add esp, 0x10
    c.eax = 0xF7458E42u;  // 0046B25D mov eax, 0xF7458E42
    Push(c, c.eax);  // 0046B262 push eax
    Push(c, c.ecx);  // 0046B263 push ecx
    c.eax = c.esp;  // 0046B264 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0046B266 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 0046B26A mov [eax], esi
    CallAt(c, 0x0011E570, 0x0046B271);  // 0046B26C call 0x0011E570
    c.edx = R32(c.esp + 0x28u);  // 0046B271 mov edx, [esp+0x28]
    Push(c, c.edx);  // 0046B275 push edx
    CallAt(c, 0x0011E4F0, 0x0046B27B);  // 0046B276 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 0046B27B add esp, 0x0C
    c.ecx = c.esp + 0x1Cu;  // 0046B27E lea ecx, [esp+0x1C]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0046B282 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0046B28F);  // 0046B28A call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0046B28F mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 0046B293 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0046B29A pop esi
    c.esp = c.esp + 0x10u;  // 0046B29B add esp, 0x10
    return Ret(c);  // 0046B29E ret
}

// BroLvl_oran_airshow_DeleteSelfAtEndNode_RunOn_46BD70 (0046BD70): a piece of Bro_oran_airshow__DeleteSelfAtEndNode (+0x2E0); calls Scr_WaitTillArgsNoFlag; the script interface's 0x9221A4, 0x9222B8, 0x922354
void BroLvl_oran_airshow_DeleteSelfAtEndNode_RunOn_46BD70(X86Context& c) {
    Push(c, c.esi);  // 0046BD70 push esi
    Push(c, c.ecx);  // 0046BD71 push ecx
    c.eax = c.esp;  // 0046BD72 mov eax, esp
    Push(c, c.ecx);  // 0046BD74 push ecx
    W32(c.eax, 0x0u);  // 0046BD75 mov dword ptr [eax], 0x00
    c.eax = c.esp;  // 0046BD7B mov eax, esp
    W32(c.eax, 0x0u);  // 0046BD7D mov dword ptr [eax], 0x00
    c.eax = 0x6730AE8u;  // 0046BD83 mov eax, 0x6730AE8
    Push(c, c.eax);  // 0046BD88 push eax
    c.ecx = 0x710AFFEFu;  // 0046BD89 mov ecx, 0x710AFFEF
    Push(c, c.ecx);  // 0046BD8E push ecx
    Push(c, c.ecx);  // 0046BD8F push ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 0046BD90 mov ecx, [esp+0x1C]
    c.eax = c.esp;  // 0046BD94 mov eax, esp
    W32(c.eax, c.ecx);  // 0046BD96 mov [eax], ecx
    CallAt(c, 0x0011E6D0, 0x0046BD9D);  // 0046BD98 call 0x0011E6D0
    c.eax = R32(0x921D04u);  // 0046BD9D mov eax, [0x00921D04]
    c.esp = c.esp + 0x14u;  // 0046BDA2 add esp, 0x14
    if (c.eax != 0) {  // 0046BDA7 jz 0x0046BDAE
        c.eax = c.eax + 0x4u;  // 0046BDA9 add eax, 0x04
        goto loc_0046BDB0;  // 0046BDAC jmp 0x0046BDB0
    }
    c.eax = 0u;  // 0046BDAE xor eax, eax
loc_0046BDB0:
    c.edx = R32(c.eax);  // 0046BDB0 mov edx, [eax]
    Push(c, 0xC237AC9u);  // 0046BDB2 push 0xC237AC9
    Push(c, c.edx);  // 0046BDB7 push edx
    CallAt(c, R32(0x9221A4u), 0x0046BDBE);  // 0046BDB8 call [0x009221A4]
    c.esi = R32(c.esp + 0x14u);  // 0046BDBE mov esi, [esp+0x14]
    Push(c, c.esi);  // 0046BDC2 push esi
    CallAt(c, R32(0x9222B8u), 0x0046BDC9);  // 0046BDC3 call [0x009222B8]
    Push(c, c.esi);  // 0046BDC9 push esi
    Push(c, 0x0u);  // 0046BDCA push 0x00
    CallAt(c, R32(0x922354u), 0x0046BDD2);  // 0046BDCC call [0x00922354]
    c.esp = c.esp + 0x14u;  // 0046BDD2 add esp, 0x14
    c.esi = Pop(c);  // 0046BDD5 pop esi
    return Ret(c);  // 0046BDD6 ret
}

// BroLvl_oran_Event4Supply_WaitTill_46E770 (0046E770): a piece of BroLvl_oran_Event4Supply (+0x450); calls Scr_WaitTill; the script interface's 0x922188, 0x9221A4
void BroLvl_oran_Event4Supply_WaitTill_46E770(X86Context& c) {
    c.eax = R32(0x921D04u);  // 0046E770 mov eax, [0x00921D04]
    if (c.eax != 0) {  // 0046E777 jz 0x0046E77E
        c.eax = c.eax + 0x4u;  // 0046E779 add eax, 0x04
        goto loc_0046E780;  // 0046E77C jmp 0x0046E780
    }
    c.eax = 0u;  // 0046E77E xor eax, eax
loc_0046E780:
    c.eax = R32(c.eax);  // 0046E780 mov eax, [eax]
    Push(c, 0xA338A980u);  // 0046E782 push 0xA338A980
    Push(c, c.eax);  // 0046E787 push eax
    CallAt(c, R32(0x922188u), 0x0046E78E);  // 0046E788 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 0046E78E add esp, 0x08
    c.eax = 0x32304Cu;  // 0046E791 mov eax, 0x32304C
    Push(c, c.eax);  // 0046E796 push eax
    Push(c, c.ecx);  // 0046E797 push ecx
    c.ecx = R32(c.esp + 0xCu);  // 0046E798 mov ecx, [esp+0x0C]
    c.eax = c.esp;  // 0046E79C mov eax, esp
    W32(c.eax, c.ecx);  // 0046E79E mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0046E7A5);  // 0046E7A0 call 0x0011E570
    c.eax = R32(0x921D04u);  // 0046E7A5 mov eax, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 0046E7AA add esp, 0x08
    if (c.eax != 0) {  // 0046E7AF jz 0x0046E7C7
        c.edx = R32(c.eax + 0x4u);  // 0046E7B1 mov edx, [eax+0x04]
        c.eax = c.eax + 0x4u;  // 0046E7B4 add eax, 0x04
        Push(c, 0xA338A980u);  // 0046E7B7 push 0xA338A980
        Push(c, c.edx);  // 0046E7BC push edx
        CallAt(c, R32(0x9221A4u), 0x0046E7C3);  // 0046E7BD call [0x009221A4]
        c.esp = c.esp + 0x8u;  // 0046E7C3 add esp, 0x08
        return Ret(c);  // 0046E7C6 ret
    }
    c.eax = 0u;  // 0046E7C7 xor eax, eax
    c.edx = R32(c.eax);  // 0046E7C9 mov edx, [eax]
    Push(c, 0xA338A980u);  // 0046E7CB push 0xA338A980
    Push(c, c.edx);  // 0046E7D0 push edx
    CallAt(c, R32(0x9221A4u), 0x0046E7D7);  // 0046E7D1 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 0046E7D7 add esp, 0x08
    return Ret(c);  // 0046E7DA ret
}

// BroLvl_oran_SpawnSquadMember_WaitTillLoop_470DC0 (00470DC0): a piece of BroLvl_oran_SpawnSquadMember (+0x710); calls Scr_StartThread_ent_pathnode_PROLOGUE, Scr_WaitTill; the script interface's 0x922188; a loop; no return of its own (runs on or jumps on)
void BroLvl_oran_SpawnSquadMember_WaitTillLoop_470DC0(X86Context& c) {
    Push(c, c.ebx);  // 00470DC0 push ebx
    Push(c, c.esi);  // 00470DC1 push esi
    c.esi = R32(c.esp + 0xCu);  // 00470DC2 mov esi, [esp+0x0C]
    Push(c, c.edi);  // 00470DC6 push edi
    Push(c, 0x6730AE8u);  // 00470DC7 push 0x6730AE8
    Push(c, c.esi);  // 00470DCC push esi
    CallAt(c, R32(0x922188u), 0x00470DD3);  // 00470DCD call [0x00922188]
    c.edi = 0x32304Cu;  // 00470DD3 mov edi, 0x32304C
    c.ebx = 0xCE270885u;  // 00470DD8 mov ebx, 0xCE270885
loc_00470DDD:
    c.esp = c.esp + 0x8u;  // 00470DDD add esp, 0x08
    c.eax = c.esp + 0x14u;  // 00470DE0 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00470DE4 push eax
    Push(c, c.ecx);  // 00470DE5 push ecx
    c.eax = c.esp;  // 00470DE6 mov eax, esp
    Push(c, 0x1B5280u);  // 00470DE8 push 0x1B5280
    Push(c, 0x0u);  // 00470DED push 0x00
    Push(c, 0x0u);  // 00470DEF push 0x00
    Push(c, 0x0u);  // 00470DF1 push 0x00
    Push(c, 0x0u);  // 00470DF3 push 0x00
    W32(c.eax, c.esi);  // 00470DF5 mov [eax], esi
    CallAt(c, 0x0045AAD0, 0x00470DFC);  // 00470DF7 call 0x0045AAD0
    c.esp = c.esp + 0x1Cu;  // 00470DFC add esp, 0x1C
    Push(c, c.edi);  // 00470DFF push edi
    Push(c, c.ecx);  // 00470E00 push ecx
    c.eax = c.esp;  // 00470E01 mov eax, esp
    W32(c.eax, c.esi);  // 00470E03 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00470E0A);  // 00470E05 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00470E0A add esp, 0x08
    Push(c, c.ebx);  // 00470E0D push ebx
    Push(c, c.ecx);  // 00470E0E push ecx
    c.eax = c.esp;  // 00470E0F mov eax, esp
    W32(c.eax, c.esi);  // 00470E11 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00470E18);  // 00470E13 call 0x0011E570
    goto loc_00470DDD;  // 00470E18 jmp 0x00470DDD
}

// BroLvl_oran_WaitTillLoop_4725D0 (004725D0): a piece of FUN_004724c0 (+0x110); the texts EVENT6_CLEAR; calls Scr_EndOnString, Scr_StartThread_ent_pathnode_PROLOGUE, Scr_WaitTill; a loop; no return of its own (runs on or jumps on)
void BroLvl_oran_WaitTillLoop_4725D0(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x921D04u);  // 004725D0 mov eax, [0x00921D04]
    ua = c.eax;
    Push(c, c.ebx);  // 004725D7 push ebx
    Push(c, c.esi);  // 004725D8 push esi
    Push(c, c.edi);  // 004725D9 push edi
    if (ua != 0) {  // 004725DA jz 0x004725E1
        c.ecx = c.eax + 0x4u;  // 004725DC lea ecx, [eax+0x04]
        goto loc_004725E3;  // 004725DF jmp 0x004725E3
    }
    c.ecx = 0u;  // 004725E1 xor ecx, ecx
loc_004725E3:
    Push(c, 0x7F9A2Cu);  // 004725E3 push 0x7F9A2C
    Push(c, c.ecx);  // 004725E8 push ecx
    c.ecx = R32(c.ecx);  // 004725E9 mov ecx, [ecx]
    c.eax = c.esp;  // 004725EB mov eax, esp
    W32(c.eax, c.ecx);  // 004725ED mov [eax], ecx
    CallAt(c, 0x0011D930, 0x004725F4);  // 004725EF call 0x0011D930
    c.esi = R32(c.esp + 0x18u);  // 004725F4 mov esi, [esp+0x18]
    c.edi = 0x32304Cu;  // 004725F8 mov edi, 0x32304C
    c.ebx = 0xCE270885u;  // 004725FD mov ebx, 0xCE270885
loc_00472602:
    c.esp = c.esp + 0x8u;  // 00472602 add esp, 0x08
    c.edx = c.esp + 0x14u;  // 00472605 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00472609 push edx
    Push(c, c.ecx);  // 0047260A push ecx
    c.eax = c.esp;  // 0047260B mov eax, esp
    Push(c, 0x1B5280u);  // 0047260D push 0x1B5280
    Push(c, 0x0u);  // 00472612 push 0x00
    Push(c, 0x0u);  // 00472614 push 0x00
    Push(c, 0x0u);  // 00472616 push 0x00
    Push(c, 0x0u);  // 00472618 push 0x00
    W32(c.eax, c.esi);  // 0047261A mov [eax], esi
    CallAt(c, 0x0045AAD0, 0x00472621);  // 0047261C call 0x0045AAD0
    c.esp = c.esp + 0x1Cu;  // 00472621 add esp, 0x1C
    Push(c, c.edi);  // 00472624 push edi
    Push(c, c.ecx);  // 00472625 push ecx
    c.eax = c.esp;  // 00472626 mov eax, esp
    W32(c.eax, c.esi);  // 00472628 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0047262F);  // 0047262A call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0047262F add esp, 0x08
    Push(c, c.ebx);  // 00472632 push ebx
    Push(c, c.ecx);  // 00472633 push ecx
    c.eax = c.esp;  // 00472634 mov eax, esp
    W32(c.eax, c.esi);  // 00472636 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0047263D);  // 00472638 call 0x0011E570
    goto loc_00472602;  // 0047263D jmp 0x00472602
}

// BroLvl_oran_RunOn_47DAC0 (0047DAC0): calls ScriptString_FromRep, ScriptString_Copy, FUN_004745d0, ScriptString_Release; an SEH frame
void BroLvl_oran_RunOn_47DAC0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0047DAC0 push 0xFFFFFFFF
    Push(c, 0x34095Cu);  // 0047DAC2 push 0x34095C
    c.eax = R32(c.fs_base);  // 0047DAC7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0047DACD push eax
    W32(c.fs_base, c.esp);  // 0047DACE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0047DAD5 sub esp, 0x08
    Push(c, c.ecx);  // 0047DAD8 push ecx
    W32(c.esp + 0x4u, c.esp);  // 0047DAD9 mov [esp+0x04], esp
    c.eax = c.esp;  // 0047DADD mov eax, esp
    Push(c, c.ecx);  // 0047DADF push ecx
    c.ecx = c.esp;  // 0047DAE0 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0047DAE2 mov [esp+0x08], esp
    Push(c, 0x0u);  // 0047DAE6 push 0x00
    W32(c.esp + 0x1Cu, 0x0u);  // 0047DAE8 mov dword ptr [esp+0x1C], 0x00
    W8(c.eax, uint8_t(0x0u));  // 0047DAF0 mov byte ptr [eax], 0x00
    CallAt(c, 0x0011D5D0, 0x0047DAF8);  // 0047DAF3 call 0x0011D5D0
    Push(c, c.ecx);  // 0047DAF8 push ecx
    c.eax = c.esp + 0x28u;  // 0047DAF9 lea eax, [esp+0x28]
    c.ecx = c.esp;  // 0047DAFD mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 0047DAFF mov [esp+0x10], esp
    Push(c, c.eax);  // 0047DB03 push eax
    W8(c.esp + 0x20u, uint8_t(0x1u));  // 0047DB04 mov byte ptr [esp+0x20], 0x01
    CallAt(c, 0x0011D5E0, 0x0047DB0E);  // 0047DB09 call 0x0011D5E0
    Push(c, c.ecx);  // 0047DB0E push ecx
    c.ecx = R32(c.esp + 0x28u);  // 0047DB0F mov ecx, [esp+0x28]
    c.eax = c.esp;  // 0047DB13 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0047DB15 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 0047DB19 mov [eax], ecx
    W8(c.esp + 0x20u, uint8_t(0x0u));  // 0047DB1B mov byte ptr [esp+0x20], 0x00
    CallAt(c, 0x004745D0, 0x0047DB25);  // 0047DB20 call 0x004745D0
    c.esp = c.esp + 0x10u;  // 0047DB25 add esp, 0x10
    c.ecx = c.esp + 0x1Cu;  // 0047DB28 lea ecx, [esp+0x1C]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0047DB2C mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0047DB39);  // 0047DB34 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0047DB39 mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 0047DB3D mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 0047DB44 add esp, 0x14
    return Ret(c);  // 0047DB47 ret
}

// BroLvl_oran_RunOn_47DB50 (0047DB50): calls ScriptString_FromRep, ScriptString_Copy, FUN_004745d0, ScriptString_Release; an SEH frame
void BroLvl_oran_RunOn_47DB50(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0047DB50 push 0xFFFFFFFF
    Push(c, 0x340976u);  // 0047DB52 push 0x340976
    c.eax = R32(c.fs_base);  // 0047DB57 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0047DB5D push eax
    W32(c.fs_base, c.esp);  // 0047DB5E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0047DB65 push ecx
    c.eax = R32(c.esp + 0x1Cu);  // 0047DB66 mov eax, [esp+0x1C]
    Push(c, c.eax);  // 0047DB6A push eax
    Push(c, c.ecx);  // 0047DB6B push ecx
    c.ecx = c.esp;  // 0047DB6C mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 0047DB6E mov [esp+0x24], esp
    Push(c, 0x0u);  // 0047DB72 push 0x00
    W32(c.esp + 0x18u, 0x0u);  // 0047DB74 mov dword ptr [esp+0x18], 0x00
    CallAt(c, 0x0011D5D0, 0x0047DB81);  // 0047DB7C call 0x0011D5D0
    Push(c, c.ecx);  // 0047DB81 push ecx
    c.edx = c.esp + 0x24u;  // 0047DB82 lea edx, [esp+0x24]
    c.ecx = c.esp;  // 0047DB86 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 0047DB88 mov [esp+0x0C], esp
    Push(c, c.edx);  // 0047DB8C push edx
    W8(c.esp + 0x1Cu, uint8_t(0x1u));  // 0047DB8D mov byte ptr [esp+0x1C], 0x01
    CallAt(c, 0x0011D5E0, 0x0047DB97);  // 0047DB92 call 0x0011D5E0
    Push(c, c.ecx);  // 0047DB97 push ecx
    c.ecx = R32(c.esp + 0x24u);  // 0047DB98 mov ecx, [esp+0x24]
    c.eax = c.esp;  // 0047DB9C mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0047DB9E mov [esp+0x2C], esp
    W32(c.eax, c.ecx);  // 0047DBA2 mov [eax], ecx
    W8(c.esp + 0x1Cu, uint8_t(0x0u));  // 0047DBA4 mov byte ptr [esp+0x1C], 0x00
    CallAt(c, 0x004745D0, 0x0047DBAE);  // 0047DBA9 call 0x004745D0
    c.esp = c.esp + 0x10u;  // 0047DBAE add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 0047DBB1 lea ecx, [esp+0x18]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 0047DBB5 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0047DBC2);  // 0047DBBD call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 0047DBC2 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0047DBC6 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0047DBCD add esp, 0x10
    return Ret(c);  // 0047DBD0 ret
}

// BroLvl_oran_Event1Axis_WaitLoop_47DFC0 (0047DFC0): a piece of BroLvl_oran_Event1Axis (+0xF0); the texts convoy1; calls ScriptString_FromText, BroLvl_oran_FindVehicleByTargetname, Scr_Wait; the script interface's 0x922188, 0x922B20, 0x9222CC; a loop; no return of its own (runs on or jumps on)
void BroLvl_oran_Event1Axis_WaitLoop_47DFC0(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x921D04u);  // 0047DFC0 mov eax, [0x00921D04]
    c.esp = c.esp - 0x1Cu;  // 0047DFC5 sub esp, 0x1C
    ua = c.eax;
    Push(c, c.esi);  // 0047DFCA push esi
    Push(c, c.edi);  // 0047DFCB push edi
    if (ua != 0) {  // 0047DFCC jz 0x0047DFD3
        c.eax = c.eax + 0x4u;  // 0047DFCE add eax, 0x04
        goto loc_0047DFD5;  // 0047DFD1 jmp 0x0047DFD5
    }
    c.eax = 0u;  // 0047DFD3 xor eax, eax
loc_0047DFD5:
    c.eax = R32(c.eax);  // 0047DFD5 mov eax, [eax]
    Push(c, 0x4BEBC305u);  // 0047DFD7 push 0x4BEBC305
    Push(c, c.eax);  // 0047DFDC push eax
    CallAt(c, R32(0x922188u), 0x0047DFE3);  // 0047DFDD call [0x00922188]
    c.esp = c.esp + 0x4u;  // 0047DFE3 add esp, 0x04
    c.ecx = c.esp;  // 0047DFE6 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 0047DFE8 mov [esp+0x0C], esp
    Push(c, 0x7FA470u);  // 0047DFEC push 0x7FA470
    CallAt(c, 0x0011EB50, 0x0047DFF6);  // 0047DFF1 call 0x0011EB50
    c.eax = c.esp + 0xCu;  // 0047DFF6 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0047DFFA push eax
    CallAt(c, 0x0047CCC0, 0x0047E000);  // 0047DFFB call 0x0047CCC0
    c.esi = R32(c.esp + 0x34u);  // 0047E000 mov esi, [esp+0x34]
    c.edi = R32(c.esp + 0x10u);  // 0047E004 mov edi, [esp+0x10]
    c.esp = c.esp + 0x8u;  // 0047E008 add esp, 0x08
    goto loc_0047E010;  // 0047E00B jmp 0x0047E010
loc_0047E010:
    c.ecx = c.esp + 0x18u;  // 0047E010 lea ecx, [esp+0x18]
    Push(c, c.edi);  // 0047E014 push edi
    Push(c, c.ecx);  // 0047E015 push ecx
    CallAt(c, R32(0x922B20u), 0x0047E01C);  // 0047E016 call [0x00922B20]
    c.edx = R32(c.eax);  // 0047E01C mov edx, [eax]
    W32(c.esp + 0x14u, c.edx);  // 0047E01E mov [esp+0x14], edx
    c.ecx = R32(c.eax + 0x4u);  // 0047E022 mov ecx, [eax+0x04]
    W32(c.esp + 0x18u, c.ecx);  // 0047E025 mov [esp+0x18], ecx
    c.edx = R32(c.eax + 0x8u);  // 0047E029 mov edx, [eax+0x08]
    c.eax = c.esp + 0x14u;  // 0047E02C lea eax, [esp+0x14]
    Push(c, c.eax);  // 0047E030 push eax
    Push(c, c.esi);  // 0047E031 push esi
    W32(c.esp + 0x24u, c.edx);  // 0047E032 mov [esp+0x24], edx
    CallAt(c, R32(0x9222CCu), 0x0047E03C);  // 0047E036 call [0x009222CC]
    Push(c, 0x3D4CCCCDu);  // 0047E03C push 0x3D4CCCCD
    CallAt(c, 0x0011E4F0, 0x0047E046);  // 0047E041 call 0x0011E4F0
    c.esp = c.esp + 0x14u;  // 0047E046 add esp, 0x14
    goto loc_0047E010;  // 0047E049 jmp 0x0047E010
}

// BroLvl_oran_AttachHalftrackCrew_WaitNotifyLoop_4A67F0 (004A67F0): a piece of BroLvl_oran_AttachHalftrackCrew (+0x790); the texts finished spawning; calls ScrWait_NotifyName, FUN_004a30d0, BroLvl_oran_UnloadPassenger; the script interface's 0x922520, 0x922568; a loop
void BroLvl_oran_AttachHalftrackCrew_WaitNotifyLoop_4A67F0(X86Context& c) {
    Push(c, c.ebx);  // 004A67F0 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 004A67F1 mov ebx, [esp+0x08]
    Push(c, c.ebp);  // 004A67F5 push ebp
    c.ebp = R32(c.esp + 0x10u);  // 004A67F6 mov ebp, [esp+0x10]
    Push(c, c.esi);  // 004A67FA push esi
    Push(c, c.edi);  // 004A67FB push edi
    c.edi = 0x1u;  // 004A67FC mov edi, 0x01
loc_004A6801:
    Push(c, 0x0u);  // 004A6801 push 0x00
    Push(c, c.ebp);  // 004A6803 push ebp
    CallAt(c, R32(0x922520u), 0x004A680A);  // 004A6804 call [0x00922520]
    c.esi = c.eax;  // 004A680A mov esi, eax
    Push(c, c.esi);  // 004A680C push esi
    CallAt(c, R32(0x922568u), 0x004A6813);  // 004A680D call [0x00922568]
    c.esp = c.esp + 0xCu;  // 004A6813 add esp, 0x0C
    Push(c, 0x7F6000u);  // 004A6816 push 0x7F6000
    Push(c, c.ecx);  // 004A681B push ecx
    c.eax = c.esp;  // 004A681C mov eax, esp
    W32(c.eax, c.esi);  // 004A681E mov [eax], esi
    CallAt(c, 0x0011E750, 0x004A6825);  // 004A6820 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 004A6825 add esp, 0x08
    Push(c, c.edi);  // 004A6828 push edi
    Push(c, c.ecx);  // 004A6829 push ecx
    c.eax = c.esp;  // 004A682A mov eax, esp
    W32(c.eax, c.esi);  // 004A682C mov [eax], esi
    Push(c, c.ecx);  // 004A682E push ecx
    c.eax = c.esp;  // 004A682F mov eax, esp
    W32(c.eax, c.ebx);  // 004A6831 mov [eax], ebx
    CallAt(c, 0x004A30D0, 0x004A6838);  // 004A6833 call 0x004A30D0
    c.esp = c.esp + 0xCu;  // 004A6838 add esp, 0x0C
    c.edi = c.edi + 1u;  // 004A683B inc edi
    if (int32_t(c.edi) <= int32_t(0x5u)) goto loc_004A6801;  // 004A683F jle 0x004A6801
    c.esi = 0x1u;  // 004A6841 mov esi, 0x01
loc_004A6846:
    Push(c, c.esi);  // 004A6846 push esi
    Push(c, c.ecx);  // 004A6847 push ecx
    c.eax = c.esp;  // 004A6848 mov eax, esp
    W32(c.eax, c.ebx);  // 004A684A mov [eax], ebx
    CallAt(c, 0x0047ACE0, 0x004A6851);  // 004A684C call 0x0047ACE0
    c.esp = c.esp + 0x8u;  // 004A6851 add esp, 0x08
    c.esi = c.esi + 1u;  // 004A6854 inc esi
    if (int32_t(c.esi) <= int32_t(0x5u)) goto loc_004A6846;  // 004A6858 jle 0x004A6846
    c.edi = Pop(c);  // 004A685A pop edi
    c.esi = Pop(c);  // 004A685B pop esi
    c.ebp = Pop(c);  // 004A685C pop ebp
    c.ebx = Pop(c);  // 004A685D pop ebx
    return Ret(c);  // 004A685E ret
}

// BroLvl_oran_RunOn_4AB7E0 (004AB7E0): calls ScriptString_Copy, BroLvl_oran_FindVehicleByTargetname, BroLvl_oran_AttachHalftrackCrew, ScriptString_Release; an SEH frame
void BroLvl_oran_RunOn_4AB7E0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004AB7E0 push 0xFFFFFFFF
    Push(c, 0x342CABu);  // 004AB7E2 push 0x342CAB
    c.eax = R32(c.fs_base);  // 004AB7E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004AB7ED push eax
    W32(c.fs_base, c.esp);  // 004AB7EE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004AB7F5 push ecx
    Push(c, c.ecx);  // 004AB7F6 push ecx
    c.eax = c.esp + 0x18u;  // 004AB7F7 lea eax, [esp+0x18]
    c.ecx = c.esp;  // 004AB7FB mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 004AB7FD mov [esp+0x04], esp
    Push(c, c.eax);  // 004AB801 push eax
    W32(c.esp + 0x14u, 0x0u);  // 004AB802 mov dword ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D5E0, 0x004AB80F);  // 004AB80A call 0x0011D5E0
    c.ecx = c.esp + 0x4u;  // 004AB80F lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 004AB813 push ecx
    CallAt(c, 0x0047CCC0, 0x004AB819);  // 004AB814 call 0x0047CCC0
    c.edx = R32(c.esp + 0x2Cu);  // 004AB819 mov edx, [esp+0x2C]
    c.eax = R32(c.esp + 0x28u);  // 004AB81D mov eax, [esp+0x28]
    c.ecx = R32(c.esp + 0x24u);  // 004AB821 mov ecx, [esp+0x24]
    c.esp = c.esp + 0x8u;  // 004AB825 add esp, 0x08
    Push(c, c.edx);  // 004AB828 push edx
    c.edx = R32(c.esp + 0x1Cu);  // 004AB829 mov edx, [esp+0x1C]
    Push(c, c.eax);  // 004AB82D push eax
    Push(c, c.ecx);  // 004AB82E push ecx
    Push(c, c.edx);  // 004AB82F push edx
    Push(c, c.ecx);  // 004AB830 push ecx
    c.ecx = R32(c.esp + 0x14u);  // 004AB831 mov ecx, [esp+0x14]
    c.eax = c.esp;  // 004AB835 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 004AB837 mov [esp+0x38], esp
    W32(c.eax, c.ecx);  // 004AB83B mov [eax], ecx
    CallAt(c, 0x004A6060, 0x004AB842);  // 004AB83D call 0x004A6060
    c.esp = c.esp + 0x14u;  // 004AB842 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 004AB845 lea ecx, [esp+0x14]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 004AB849 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004AB856);  // 004AB851 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 004AB856 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 004AB85A mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 004AB861 add esp, 0x10
    return Ret(c);  // 004AB864 ret
}

// BroLvl_oran_Scr_WaitTillOutputStr_ORAN_WaitTill_4B14F0 (004B14F0): calls ScriptString_Copy, Scr_WaitTill, ScriptString_Assign, ScriptString_Release; the script interface's 0x9221B8; an SEH frame
void BroLvl_oran_Scr_WaitTillOutputStr_ORAN_WaitTill_4B14F0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004B14F0 push 0xFFFFFFFF
    Push(c, 0x3431E8u);  // 004B14F2 push 0x3431E8
    c.eax = R32(c.fs_base);  // 004B14F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004B14FD push eax
    W32(c.fs_base, c.esp);  // 004B14FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 004B1505 sub esp, 0x10
    Push(c, c.ebx);  // 004B1508 push ebx
    Push(c, c.esi);  // 004B1509 push esi
    Push(c, c.edi);  // 004B150A push edi
    c.ebx = R32(c.esp + 0x34u);  // 004B150B mov ebx, [esp+0x34]
    Push(c, c.ebx);  // 004B150F push ebx
    c.ecx = c.esp + 0x1Cu;  // 004B1510 lea ecx, [esp+0x1C]
    W32(c.esp + 0x28u, 0x0u);  // 004B1514 mov dword ptr [esp+0x28], 0x00
    W32(c.esp + 0x10u, 0x7F963Cu);  // 004B151C mov dword ptr [esp+0x10], 0x7F963C
    CallAt(c, 0x0011D5E0, 0x004B1529);  // 004B1524 call 0x0011D5E0
    c.esi = R32(c.esp + 0x30u);  // 004B1529 mov esi, [esp+0x30]
    c.edi = R32(c.esp + 0x2Cu);  // 004B152D mov edi, [esp+0x2C]
    Push(c, c.esi);  // 004B1531 push esi
    Push(c, c.ecx);  // 004B1532 push ecx
    c.eax = c.esp;  // 004B1533 mov eax, esp
    W32(c.esp + 0x2Cu, 0x1u);  // 004B1535 mov dword ptr [esp+0x2C], 0x01
    W32(c.esp + 0x38u, c.esp);  // 004B153D mov [esp+0x38], esp
    W32(c.eax, c.edi);  // 004B1541 mov [eax], edi
    CallAt(c, 0x0011E570, 0x004B1548);  // 004B1543 call 0x0011E570
    c.eax = c.esp + 0x14u;  // 004B1548 lea eax, [esp+0x14]
    Push(c, c.eax);  // 004B154C push eax
    Push(c, c.esi);  // 004B154D push esi
    Push(c, c.edi);  // 004B154E push edi
    CallAt(c, R32(0x9221B8u), 0x004B1555);  // 004B154F call [0x009221B8]
    c.esp = c.esp + 0x14u;  // 004B1555 add esp, 0x14
    if ((c.eax & 0xFF) != 0) {  // 004B155A jz 0x004B1568
        c.ecx = c.esp + 0x18u;  // 004B155C lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 004B1560 push ecx
        c.ecx = c.ebx;  // 004B1561 mov ecx, ebx
        CallAt(c, 0x0011D600, 0x004B1568);  // 004B1563 call 0x0011D600
    }
    c.ecx = c.esp + 0x18u;  // 004B1568 lea ecx, [esp+0x18]
    W32(c.esp + 0x24u, 0x2u);  // 004B156C mov dword ptr [esp+0x24], 0x02
    CallAt(c, 0x0011D640, 0x004B1579);  // 004B1574 call 0x0011D640
    c.ecx = R32(c.esp + 0x1Cu);  // 004B1579 mov ecx, [esp+0x1C]
    c.edi = Pop(c);  // 004B157D pop edi
    c.esi = Pop(c);  // 004B157E pop esi
    W32(c.fs_base, c.ecx);  // 004B157F mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004B1586 pop ebx
    c.esp = c.esp + 0x1Cu;  // 004B1587 add esp, 0x1C
    return Ret(c);  // 004B158A ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(004666A0) { decomp::BroLvl_oran_WaitFramesLoop_4666A0(ctx); }
DECOMP_FUNC(00466BD0) { decomp::BroLvl_oran_WaitTillLoop_466BD0(ctx); }
DECOMP_FUNC(004673A0) { decomp::BroLvl_oran_WaitLoop_4673A0(ctx); }
DECOMP_FUNC(00467410) { decomp::BroLvl_oran_Wait_467410(ctx); }
DECOMP_FUNC(0046B170) { decomp::BroLvl_oran_Wait_46B170(ctx); }
DECOMP_FUNC(0046B200) { decomp::BroLvl_oran_WaitTill_46B200(ctx); }
DECOMP_FUNC(0046BD70) { decomp::BroLvl_oran_airshow_DeleteSelfAtEndNode_RunOn_46BD70(ctx); }
DECOMP_FUNC(0046E770) { decomp::BroLvl_oran_Event4Supply_WaitTill_46E770(ctx); }
DECOMP_FUNC(00470DC0) { decomp::BroLvl_oran_SpawnSquadMember_WaitTillLoop_470DC0(ctx); }
DECOMP_FUNC(004725D0) { decomp::BroLvl_oran_WaitTillLoop_4725D0(ctx); }
DECOMP_FUNC(0047DAC0) { decomp::BroLvl_oran_RunOn_47DAC0(ctx); }
DECOMP_FUNC(0047DB50) { decomp::BroLvl_oran_RunOn_47DB50(ctx); }
DECOMP_FUNC(0047DFC0) { decomp::BroLvl_oran_Event1Axis_WaitLoop_47DFC0(ctx); }
DECOMP_FUNC(004A67F0) { decomp::BroLvl_oran_AttachHalftrackCrew_WaitNotifyLoop_4A67F0(ctx); }
DECOMP_FUNC(004AB7E0) { decomp::BroLvl_oran_RunOn_4AB7E0(ctx); }
DECOMP_FUNC(004B14F0) { decomp::BroLvl_oran_Scr_WaitTillOutputStr_ORAN_WaitTill_4B14F0(ctx); }
