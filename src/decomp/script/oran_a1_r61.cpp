// script / ORAN mission section, agent 1 round 61: oran level script functions (one per code shape; the functions of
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

// BroLvl_oran_DoorKick (00466570): (ent) random checks (0x922188, 0x92222C), the entity's script_health applied when defined (ScrField_script_health, 0x922558), and the fx Door_Kick_wood played (0x9221DC)
void BroLvl_oran_DoorKick(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00466570 push 0xFFFFFFFF
    Push(c, 0x33F20Eu);  // 00466572 push 0x33F20E
    c.eax = R32(c.fs_base);  // 00466577 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0046657D push eax
    W32(c.fs_base, c.esp);  // 0046657E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 00466585 sub esp, 0x10
    Push(c, c.esi);  // 00466588 push esi
    c.esi = R32(c.esp + 0x24u);  // 00466589 mov esi, [esp+0x24]
    Push(c, 0x6730AE8u);  // 0046658D push 0x6730AE8
    Push(c, c.esi);  // 00466592 push esi
    CallAt(c, R32(0x922188u), 0x00466599);  // 00466593 call [0x00922188]
    Push(c, 0x32u);  // 00466599 push 0x32
    CallAt(c, R32(0x92222Cu), 0x004665A1);  // 0046659B call [0x0092222C]
    Push(c, 0x32u);  // 004665A1 push 0x32
    CallAt(c, R32(0x92222Cu), 0x004665A9);  // 004665A3 call [0x0092222C]
    c.esp = c.esp + 0xCu;  // 004665A9 add esp, 0x0C
    c.eax = c.esp;  // 004665AC mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 004665AE mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 004665B2 mov [eax], esi
    c.eax = c.esp + 0x28u;  // 004665B4 lea eax, [esp+0x28]
    Push(c, c.eax);  // 004665B8 push eax
    CallAt(c, 0x00196780, 0x004665BE);  // 004665B9 call 0x00196780
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 004665BE mov al, byte ptr [eax]
    LoadSS(c, 2, R32(c.esp + 0x40u));  // 004665C0 movss xmm2, dword ptr [esp+0x40]
    LoadSS(c, 1, R32(c.esp + 0x44u));  // 004665C6 movss xmm1, dword ptr [esp+0x44]
    LoadSS(c, 0, R32(c.esp + 0x48u));  // 004665CC movss xmm0, dword ptr [esp+0x48]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0x34u));  // 004665D2 addss xmm2, [esp+0x34]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x38u));  // 004665D8 addss xmm1, [esp+0x38]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x3Cu));  // 004665DE addss xmm0, [esp+0x3C]
    c.esp = c.esp + 0x8u;  // 004665E4 add esp, 0x08
    ua = (c.eax & 0xFF);
    W32(c.esp + 0x8u, c.xmm[2].u[0]);  // 004665E9 movss [esp+0x08], xmm2
    W32(c.esp + 0xCu, c.xmm[1].u[0]);  // 004665EF movss [esp+0x0C], xmm1
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 004665F5 movss [esp+0x10], xmm0
    if (ua != 0) {  // 004665FB jz 0x00466632
        Push(c, c.ecx);  // 004665FD push ecx
        c.eax = c.esp;  // 004665FE mov eax, esp
        W32(c.esp + 0x28u, c.esp);  // 00466600 mov [esp+0x28], esp
        W32(c.eax, c.esi);  // 00466604 mov [eax], esi
        CallAt(c, 0x00196740, 0x0046660B);  // 00466606 call 0x00196740
        c.eax = R32(c.eax);  // 0046660B mov eax, [eax]
        c.eax = c.eax + 0x64u;  // 0046660D add eax, 0x64
        W32(c.esp + 0x28u, c.eax);  // 00466610 mov [esp+0x28], eax
        { uint32_t ea = (uint32_t)(c.esp + 0x28u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00466614 fild [esp+0x28]
        c.ecx = c.esp + 0xCu;  // 00466618 lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 0046661C push ecx
        FstpF(c, c.esp + 0x2Cu);  // 0046661D fstp [esp+0x2C]
        c.edx = R32(c.esp + 0x2Cu);  // 00466621 mov edx, [esp+0x2C]
        Push(c, c.edx);  // 00466625 push edx
        Push(c, c.esi);  // 00466626 push esi
        CallAt(c, R32(0x922558u), 0x0046662D);  // 00466627 call [0x00922558]
        c.esp = c.esp + 0x10u;  // 0046662D add esp, 0x10
        goto loc_00466646;  // 00466630 jmp 0x00466646
    }
    c.eax = c.esp + 0x8u;  // 00466632 lea eax, [esp+0x08]
    Push(c, c.eax);  // 00466636 push eax
    Push(c, 0x42C80000u);  // 00466637 push 0x42C80000
    Push(c, c.esi);  // 0046663C push esi
    CallAt(c, R32(0x922558u), 0x00466643);  // 0046663D call [0x00922558]
    c.esp = c.esp + 0xCu;  // 00466643 add esp, 0x0C
loc_00466646:
    Push(c, 0x7F62BCu);  // 00466646 push 0x7F62BC
    c.ecx = c.esp + 0x8u;  // 0046664B lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00466654);  // 0046664F call 0x0011EB50
    Push(c, 0x0u);  // 00466654 push 0x00
    Push(c, 0x0u);  // 00466656 push 0x00
    Push(c, 0x0u);  // 00466658 push 0x00
    c.ecx = c.esp + 0x10u;  // 0046665A lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0046665E push ecx
    Push(c, c.esi);  // 0046665F push esi
    W32(c.esp + 0x30u, 0x0u);  // 00466660 mov dword ptr [esp+0x30], 0x00
    CallAt(c, R32(0x9221DCu), 0x0046666E);  // 00466668 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0046666E add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 00466671 lea ecx, [esp+0x04]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 00466675 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00466682);  // 0046667D call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 00466682 mov ecx, [esp+0x14]
    W32(c.fs_base, c.ecx);  // 00466686 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0046668D pop esi
    c.esp = c.esp + 0x1Cu;  // 0046668E add esp, 0x1C
    return Ret(c);  // 00466691 ret
}

// BroLvl_oran_TurnAnims (00466A20): (ent) the entity's anim name (ScrField_Default_EDC6DDD3, ScrHandle_GetString2B10) compared with turn_right_start, turn_left_start, turn_left_end and turn_right_end and the turn field 0x59CB9DD1 set by it
void BroLvl_oran_TurnAnims(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00466A20 push 0xFFFFFFFF
    Push(c, 0x33F26Au);  // 00466A22 push 0x33F26A
    c.eax = R32(c.fs_base);  // 00466A27 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00466A2D push eax
    W32(c.fs_base, c.esp);  // 00466A2E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00466A35 sub esp, 0x08
    Push(c, c.ebx);  // 00466A38 push ebx
    Push(c, c.esi);  // 00466A39 push esi
    c.esi = R32(c.esp + 0x20u);  // 00466A3A mov esi, [esp+0x20]
    c.eax = c.esp + 0x8u;  // 00466A3E lea eax, [esp+0x08]
    Push(c, c.eax);  // 00466A42 push eax
    Push(c, c.ecx);  // 00466A43 push ecx
    c.eax = c.esp;  // 00466A44 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 00466A46 mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 00466A4A mov [eax], esi
    CallAt(c, 0x0012C270, 0x00466A51);  // 00466A4C call 0x0012C270
    c.esp = c.esp + 0x4u;  // 00466A51 add esp, 0x04
    c.ecx = c.eax;  // 00466A54 mov ecx, eax
    CallAt(c, 0x00119C90, 0x00466A5B);  // 00466A56 call 0x00119C90
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x8u;  // 00466A5E lea ecx, [esp+0x08]
    SetLow8(c.ebx, (ua == ub) ? 1u : 0u);  // 00466A62 setz bl
    CallAt(c, 0x0011D640, 0x00466A6A);  // 00466A65 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) goto loc_00466B43;  // 00466A6C jnz 0x00466B43
    c.ecx = c.esp + 0x20u;  // 00466A72 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00466A76 push ecx
    Push(c, c.ecx);  // 00466A77 push ecx
    c.eax = c.esp;  // 00466A78 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00466A7A mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 00466A7E mov [eax], esi
    CallAt(c, 0x0012C270, 0x00466A85);  // 00466A80 call 0x0012C270
    c.esp = c.esp + 0x4u;  // 00466A85 add esp, 0x04
    c.ecx = c.eax;  // 00466A88 mov ecx, eax
    CallAt(c, 0x00119C90, 0x00466A8F);  // 00466A8A call 0x00119C90
    c.edx = c.esp + 0x20u;  // 00466A8F lea edx, [esp+0x20]
    Push(c, 0x7F8D68u);  // 00466A93 push 0x7F8D68
    Push(c, c.edx);  // 00466A98 push edx
    W32(c.esp + 0x20u, 0x0u);  // 00466A99 mov dword ptr [esp+0x20], 0x00
    CallAt(c, 0x0011D7C0, 0x00466AA6);  // 00466AA1 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00466AA6 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 00466AAB jz 0x00466AC3
        Push(c, c.ecx);  // 00466AAD push ecx
        c.eax = c.esp;  // 00466AAE mov eax, esp
        W32(c.esp + 0x10u, c.esp);  // 00466AB0 mov [esp+0x10], esp
        W32(c.eax, c.esi);  // 00466AB4 mov [eax], esi
        CallAt(c, 0x00129400, 0x00466ABB);  // 00466AB6 call 0x00129400
        W32(c.eax, 0x7151174u);  // 00466ABB mov dword ptr [eax], 0x7151174
        goto loc_00466B2F;  // 00466AC1 jmp 0x00466B2F
    }
    c.eax = c.esp + 0x20u;  // 00466AC3 lea eax, [esp+0x20]
    Push(c, 0x7F8D58u);  // 00466AC7 push 0x7F8D58
    Push(c, c.eax);  // 00466ACC push eax
    CallAt(c, 0x0011D7C0, 0x00466AD2);  // 00466ACD call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00466AD2 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 00466AD7 jz 0x00466AEF
        Push(c, c.ecx);  // 00466AD9 push ecx
        c.eax = c.esp;  // 00466ADA mov eax, esp
        W32(c.esp + 0x10u, c.esp);  // 00466ADC mov [esp+0x10], esp
        W32(c.eax, c.esi);  // 00466AE0 mov [eax], esi
        CallAt(c, 0x00129400, 0x00466AE7);  // 00466AE2 call 0x00129400
        W32(c.eax, 0x3798B4u);  // 00466AE7 mov dword ptr [eax], 0x3798B4
        goto loc_00466B2F;  // 00466AED jmp 0x00466B2F
    }
    c.ecx = c.esp + 0x20u;  // 00466AEF lea ecx, [esp+0x20]
    Push(c, 0x7F8D48u);  // 00466AF3 push 0x7F8D48
    Push(c, c.ecx);  // 00466AF8 push ecx
    CallAt(c, 0x0011D7C0, 0x00466AFE);  // 00466AF9 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00466AFE add esp, 0x08
    if ((c.eax & 0xFF) == 0) {  // 00466B03 jnz 0x00466B1B
        c.edx = c.esp + 0x20u;  // 00466B05 lea edx, [esp+0x20]
        Push(c, 0x7F8D38u);  // 00466B09 push 0x7F8D38
        Push(c, c.edx);  // 00466B0E push edx
        CallAt(c, 0x0011D7C0, 0x00466B14);  // 00466B0F call 0x0011D7C0
        c.esp = c.esp + 0x8u;  // 00466B14 add esp, 0x08
        if ((c.eax & 0xFF) == 0) goto loc_00466B32;  // 00466B19 jz 0x00466B32
    }
    Push(c, c.ecx);  // 00466B1B push ecx
    c.eax = c.esp;  // 00466B1C mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 00466B1E mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 00466B22 mov [eax], esi
    CallAt(c, 0x00129400, 0x00466B29);  // 00466B24 call 0x00129400
    W32(c.eax, 0xE22512F1u);  // 00466B29 mov dword ptr [eax], 0xE22512F1
loc_00466B2F:
    c.esp = c.esp + 0x4u;  // 00466B2F add esp, 0x04
loc_00466B32:
    c.ecx = c.esp + 0x20u;  // 00466B32 lea ecx, [esp+0x20]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 00466B36 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00466B43);  // 00466B3E call 0x0011D640
loc_00466B43:
    c.ecx = R32(c.esp + 0x10u);  // 00466B43 mov ecx, [esp+0x10]
    c.esi = Pop(c);  // 00466B47 pop esi
    W32(c.fs_base, c.ecx);  // 00466B48 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00466B4F pop ebx
    c.esp = c.esp + 0x14u;  // 00466B50 add esp, 0x14
    return Ret(c);  // 00466B53 ret
}

// BroLvl_oran_FacePoint (00466C40): (ent, ...) positions of the entity and its target read (0x922B20), angles between them (0x922280) and the result applied (0x92227C)
void BroLvl_oran_FacePoint(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    Push(c, 0xFFFFFFFFu);  // 00466C40 push 0xFFFFFFFF
    Push(c, 0x33F27Cu);  // 00466C42 push 0x33F27C
    c.eax = R32(c.fs_base);  // 00466C47 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00466C4D push eax
    W32(c.fs_base, c.esp);  // 00466C4E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x78u;  // 00466C55 sub esp, 0x78
    LoadSS(c, 0, R32(0x922EB8u));  // 00466C58 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.esi);  // 00466C60 push esi
    Push(c, 0x0u);  // 00466C61 push 0x00
    c.ecx = c.esp + 0x7Cu;  // 00466C63 lea ecx, [esp+0x7C]
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 00466C67 movss [esp+0x60], xmm0
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 00466C6D movss [esp+0x64], xmm0
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 00466C73 movss [esp+0x68], xmm0
    W32(c.esp + 0x6Cu, 0x0u);  // 00466C79 mov dword ptr [esp+0x6C], 0x00
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 00466C81 movss [esp+0x70], xmm0
    W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 00466C87 movss [esp+0x74], xmm0
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 00466C8D movss [esp+0x78], xmm0
    CallAt(c, 0x0011D5D0, 0x00466C98);  // 00466C93 call 0x0011D5D0
    c.esi = R32(c.esp + 0x90u);  // 00466C98 mov esi, [esp+0x90]
    c.eax = c.esp + 0x40u;  // 00466C9F lea eax, [esp+0x40]
    Push(c, c.esi);  // 00466CA3 push esi
    Push(c, c.eax);  // 00466CA4 push eax
    W32(c.esp + 0x8Cu, 0x0u);  // 00466CA5 mov dword ptr [esp+0x8C], 0x00
    CallAt(c, R32(0x922B20u), 0x00466CB6);  // 00466CB0 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00466CB6 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00466CB8 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00466CBB mov eax, [eax+0x08]
    W32(c.esp + 0x18u, c.ecx);  // 00466CBE mov [esp+0x18], ecx
    c.ecx = R32(c.esp + 0x9Cu);  // 00466CC2 mov ecx, [esp+0x9C]
    W32(c.esp + 0x1Cu, c.edx);  // 00466CC9 mov [esp+0x1C], edx
    Push(c, c.ecx);  // 00466CCD push ecx
    c.edx = c.esp + 0x58u;  // 00466CCE lea edx, [esp+0x58]
    Push(c, c.edx);  // 00466CD2 push edx
    W32(c.esp + 0x28u, c.eax);  // 00466CD3 mov [esp+0x28], eax
    CallAt(c, R32(0x922B20u), 0x00466CDD);  // 00466CD7 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00466CDD mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00466CDF mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00466CE2 mov eax, [eax+0x08]
    W32(c.esp + 0x14u, c.ecx);  // 00466CE5 mov [esp+0x14], ecx
    LoadSS(c, 2, R32(c.esp + 0x14u));  // 00466CE9 movss xmm2, dword ptr [esp+0x14]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x20u);  // 00466CEF subss xmm2, [esp+0x20]
    W32(c.esp + 0x18u, c.edx);  // 00466CF5 mov [esp+0x18], edx
    LoadSS(c, 1, R32(c.esp + 0x18u));  // 00466CF9 movss xmm1, dword ptr [esp+0x18]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x24u);  // 00466CFF subss xmm1, [esp+0x24]
    W32(c.esp + 0x1Cu, c.eax);  // 00466D05 mov [esp+0x1C], eax
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 00466D09 movss xmm0, dword ptr [esp+0x1C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x28u);  // 00466D0F subss xmm0, [esp+0x28]
    c.ecx = c.esp + 0x2Cu;  // 00466D15 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 00466D19 push ecx
    c.edx = c.esp + 0x18u;  // 00466D1A lea edx, [esp+0x18]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00466D1E movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 00466D24 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.edx);  // 00466D2C push edx
    W32(c.esp + 0x34u, c.xmm[2].u[0]);  // 00466D2D movss [esp+0x34], xmm2
    W32(c.esp + 0x38u, c.xmm[1].u[0]);  // 00466D33 movss [esp+0x38], xmm1
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00466D39 movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00466D3F movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00466D45 movss [esp+0x24], xmm0
    CallAt(c, R32(0x922280u), 0x00466D51);  // 00466D4B call [0x00922280]
    c.eax = R32(c.esp + 0x1Cu);  // 00466D51 mov eax, [esp+0x1C]
    c.ecx = R32(c.esp + 0x20u);  // 00466D55 mov ecx, [esp+0x20]
    c.edx = R32(c.esp + 0x24u);  // 00466D59 mov edx, [esp+0x24]
    W32(c.esp + 0x4Cu, c.eax);  // 00466D5D mov [esp+0x4C], eax
    c.eax = c.esp + 0x64u;  // 00466D61 lea eax, [esp+0x64]
    Push(c, c.esi);  // 00466D65 push esi
    Push(c, c.eax);  // 00466D66 push eax
    W32(c.esp + 0x58u, c.ecx);  // 00466D67 mov [esp+0x58], ecx
    W32(c.esp + 0x5Cu, c.edx);  // 00466D6B mov [esp+0x5C], edx
    CallAt(c, R32(0x922B20u), 0x00466D75);  // 00466D6F call [0x00922B20]
    c.ecx = R32(c.eax);  // 00466D75 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00466D77 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00466D7A mov eax, [eax+0x08]
    W32(c.esp + 0x24u, c.ecx);  // 00466D7D mov [esp+0x24], ecx
    c.ecx = R32(0x921D04u);  // 00466D81 mov ecx, [0x00921D04]
    W32(c.esp + 0x28u, c.edx);  // 00466D87 mov [esp+0x28], edx
    c.edx = R32(c.ecx + 0x7F8u);  // 00466D8B mov edx, [ecx+0x7F8]
    W32(c.esp + 0x2Cu, c.eax);  // 00466D91 mov [esp+0x2C], eax
    Push(c, c.edx);  // 00466D95 push edx
    c.eax = c.esp + 0x64u;  // 00466D96 lea eax, [esp+0x64]
    Push(c, c.eax);  // 00466D9A push eax
    CallAt(c, R32(0x922B20u), 0x00466DA1);  // 00466D9B call [0x00922B20]
    c.ecx = R32(c.eax);  // 00466DA1 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00466DA3 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00466DA6 mov eax, [eax+0x08]
    W32(c.esp + 0x38u, c.ecx);  // 00466DA9 mov [esp+0x38], ecx
    W32(c.esp + 0x3Cu, c.edx);  // 00466DAD mov [esp+0x3C], edx
    LoadSS(c, 1, R32(c.esp + 0x3Cu));  // 00466DB1 movss xmm1, dword ptr [esp+0x3C]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x30u);  // 00466DB7 subss xmm1, [esp+0x30]
    LoadSS(c, 2, R32(c.esp + 0x38u));  // 00466DBD movss xmm2, dword ptr [esp+0x38]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x2Cu);  // 00466DC3 subss xmm2, [esp+0x2C]
    W32(c.esp + 0x40u, c.eax);  // 00466DC9 mov [esp+0x40], eax
    LoadSS(c, 0, R32(c.esp + 0x40u));  // 00466DCD movss xmm0, dword ptr [esp+0x40]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x34u);  // 00466DD3 subss xmm0, [esp+0x34]
    c.ecx = c.esp + 0x44u;  // 00466DD9 lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 00466DDD push ecx
    c.edx = c.esp + 0x30u;  // 00466DDE lea edx, [esp+0x30]
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 00466DE2 movss [esp+0x50], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 00466DE8 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.edx);  // 00466DF0 push edx
    W32(c.esp + 0x4Cu, c.xmm[2].u[0]);  // 00466DF1 movss [esp+0x4C], xmm2
    W32(c.esp + 0x50u, c.xmm[1].u[0]);  // 00466DF7 movss [esp+0x50], xmm1
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00466DFD movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00466E03 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00466E09 movss [esp+0x3C], xmm0
    CallAt(c, R32(0x922280u), 0x00466E15);  // 00466E0F call [0x00922280]
    c.eax = R32(c.esp + 0x34u);  // 00466E15 mov eax, [esp+0x34]
    c.ecx = R32(c.esp + 0x38u);  // 00466E19 mov ecx, [esp+0x38]
    c.edx = R32(c.esp + 0x3Cu);  // 00466E1D mov edx, [esp+0x3C]
    W32(c.esp + 0x58u, c.eax);  // 00466E21 mov [esp+0x58], eax
    c.eax = c.esp + 0x58u;  // 00466E25 lea eax, [esp+0x58]
    W32(c.esp + 0x5Cu, c.ecx);  // 00466E29 mov [esp+0x5C], ecx
    Push(c, c.eax);  // 00466E2D push eax
    c.ecx = c.esp + 0x68u;  // 00466E2E lea ecx, [esp+0x68]
    Push(c, c.ecx);  // 00466E32 push ecx
    W32(c.esp + 0x68u, c.edx);  // 00466E33 mov [esp+0x68], edx
    CallAt(c, R32(0x92227Cu), 0x00466E3D);  // 00466E37 call [0x0092227C]
    x87_push(c, double(F(0x7F8D7Cu)));  // 00466E3D fld [0x007F8D7C]
    c.esp = c.esp + 0x38u;  // 00466E43 add esp, 0x38
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00466E46 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00466E48 fstp st0
    if (da > db) {  // 00466E4A jbe 0x00466E53
        c.eax = 0x1u;  // 00466E4C mov eax, 0x01
        goto loc_00466E55;  // 00466E51 jmp 0x00466E55
    }
    c.eax = 0u;  // 00466E53 xor eax, eax
loc_00466E55:
    c.esi = R32(c.esp + 0x8Cu);  // 00466E55 mov esi, [esp+0x8C]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00466E5C cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 00466E67 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    c.ecx = c.esp + 0x78u;  // 00466E6B lea ecx, [esp+0x78]
    W32(c.esp + 0x84u, 0xFFFFFFFFu);  // 00466E6F mov dword ptr [esp+0x84], 0xFFFFFFFF
    if (EvenParity(ua & ub)) {  // 00466E7A jnp 0x00466E81
        W8(c.esi, uint8_t(0x0u));  // 00466E7C mov byte ptr [esi], 0x00
        goto loc_00466E84;  // 00466E7F jmp 0x00466E84
    }
    W8(c.esi, uint8_t(0x1u));  // 00466E81 mov byte ptr [esi], 0x01
loc_00466E84:
    CallAt(c, 0x0011D640, 0x00466E89);  // 00466E84 call 0x0011D640
    c.ecx = R32(c.esp + 0x7Cu);  // 00466E89 mov ecx, [esp+0x7C]
    c.eax = c.esi;  // 00466E8D mov eax, esi
    c.esi = Pop(c);  // 00466E8F pop esi
    W32(c.fs_base, c.ecx);  // 00466E90 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x84u;  // 00466E97 add esp, 0x84
    return Ret(c);  // 00466E9D ret
}

// BroLvl_oran_StukaFireTrail (004670D0): (ent) the script interface's 0x922290, 0x9227A4 and 0x9227B8 on the entity, then the fx fire_trail_stuka_l2 played on it (0x9221DC)
void BroLvl_oran_StukaFireTrail(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004670D0 push 0xFFFFFFFF
    Push(c, 0x33F2E2u);  // 004670D2 push 0x33F2E2
    c.eax = R32(c.fs_base);  // 004670D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004670DD push eax
    W32(c.fs_base, c.esp);  // 004670DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 004670E5 sub esp, 0x24
    LoadSS(c, 0, R32(0x922EB8u));  // 004670E8 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.esi);  // 004670F0 push esi
    c.eax = c.esp + 0x3Cu;  // 004670F1 lea eax, [esp+0x3C]
    Push(c, c.eax);  // 004670F5 push eax
    c.ecx = c.esp + 0x8u;  // 004670F6 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 004670FA push ecx
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 004670FB movss [esp+0x0C], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00467101 movss [esp+0x10], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00467107 movss [esp+0x14], xmm0
    CallAt(c, R32(0x922290u), 0x00467113);  // 0046710D call [0x00922290]
    c.edx = R32(c.esp + 0xCu);  // 00467113 mov edx, [esp+0x0C]
    c.eax = R32(c.esp + 0x10u);  // 00467117 mov eax, [esp+0x10]
    c.ecx = R32(c.esp + 0x14u);  // 0046711B mov ecx, [esp+0x14]
    LoadSS(c, 2, R32(c.esp + 0x50u));  // 0046711F movss xmm2, dword ptr [esp+0x50]
    c.esi = R32(c.esp + 0x40u);  // 00467125 mov esi, [esp+0x40]
    W32(c.esp + 0x18u, c.edx);  // 00467129 mov [esp+0x18], edx
    LoadSS(c, 3, R32(c.esp + 0x18u));  // 0046712D movss xmm3, dword ptr [esp+0x18]
    Push(c, 0x40A00000u);  // 00467133 push 0x40A00000
    c.edx = c.esp + 0x28u;  // 00467138 lea edx, [esp+0x28]
    W32(c.esp + 0x20u, c.eax);  // 0046713C mov [esp+0x20], eax
    LoadSS(c, 1, R32(c.esp + 0x20u));  // 00467140 movss xmm1, dword ptr [esp+0x20]
    W32(c.esp + 0x24u, c.ecx);  // 00467146 mov [esp+0x24], ecx
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 0046714A movss xmm0, dword ptr [esp+0x24]
    Push(c, c.edx);  // 00467150 push edx
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 00467151 mulss xmm0, xmm2
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 00467155 mulss xmm1, xmm2
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 00467159 mulss xmm3, xmm2
    Push(c, c.esi);  // 0046715D push esi
    W32(c.esp + 0x30u, c.xmm[3].u[0]);  // 0046715E movss [esp+0x30], xmm3
    W32(c.esp + 0x34u, c.xmm[1].u[0]);  // 00467164 movss [esp+0x34], xmm1
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0046716A movss [esp+0x38], xmm0
    CallAt(c, R32(0x9227A4u), 0x00467176);  // 00467170 call [0x009227A4]
    Push(c, 0x0u);  // 00467176 push 0x00
    Push(c, 0x0u);  // 00467178 push 0x00
    Push(c, 0x40A00000u);  // 0046717A push 0x40A00000
    c.eax = c.esp + 0x6Cu;  // 0046717F lea eax, [esp+0x6C]
    Push(c, c.eax);  // 00467183 push eax
    Push(c, c.esi);  // 00467184 push esi
    CallAt(c, R32(0x9227B8u), 0x0046718B);  // 00467185 call [0x009227B8]
    c.esp = c.esp + 0x28u;  // 0046718B add esp, 0x28
    Push(c, 0x7F8DD8u);  // 0046718E push 0x7F8DD8
    c.ecx = c.esp + 0x4Cu;  // 00467193 lea ecx, [esp+0x4C]
    CallAt(c, 0x0011EB50, 0x0046719C);  // 00467197 call 0x0011EB50
    Push(c, 0x0u);  // 0046719C push 0x00
    Push(c, 0x0u);  // 0046719E push 0x00
    Push(c, 0x0u);  // 004671A0 push 0x00
    c.ecx = c.esp + 0x54u;  // 004671A2 lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 004671A6 push ecx
    Push(c, c.esi);  // 004671A7 push esi
    W32(c.esp + 0x44u, 0x0u);  // 004671A8 mov dword ptr [esp+0x44], 0x00
    CallAt(c, R32(0x9221DCu), 0x004671B6);  // 004671B0 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 004671B6 add esp, 0x14
    c.ecx = c.esp + 0x48u;  // 004671B9 lea ecx, [esp+0x48]
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 004671BD mov dword ptr [esp+0x30], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004671CA);  // 004671C5 call 0x0011D640
    c.ecx = R32(c.esp + 0x28u);  // 004671CA mov ecx, [esp+0x28]
    c.esi = Pop(c);  // 004671CE pop esi
    W32(c.fs_base, c.ecx);  // 004671CF mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x30u;  // 004671D6 add esp, 0x30
    return Ret(c);  // 004671D9 ret
}

// LevelScript_oran_AnimHandles_oran_halftrack_driver (00469BB0): (key in ecx, out* in eax, value in edx) the oran_halftrack_driver anim handle table: by the hashed anim name a static handle word read into *out, or set from edx when out is 0
void LevelScript_oran_AnimHandles_oran_halftrack_driver(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    if (c.ecx <= 0x7CD31C15u) {  // 00469BB6 jnbe 0x00469CBA
        if (c.ecx != 0x7CD31C15u) {  // 00469BBC jz 0x00469C9F
            if (c.ecx <= 0x505BD938u) {  // 00469BC8 jnbe 0x00469C55
                if (c.ecx != 0x505BD938u) {  // 00469BCE jz 0x00469C3A
                    ua = c.ecx; ub = 0x2926FF84u;
                    c.ecx = c.ecx - 0x2926FF84u;  // 00469BD0 sub ecx, 0x2926FF84
                    if (ua != ub) {  // 00469BD6 jz 0x00469C1F
                        ua = c.ecx; ub = 0x2704171Cu;
                        c.ecx = c.ecx - 0x2704171Cu;  // 00469BD8 sub ecx, 0x2704171C
                        if (ua != ub) {  // 00469BDE jz 0x00469C04
                            ua = c.ecx; ub = 0x1Eu;
                            c.ecx = c.ecx - 0x1Eu;  // 00469BE0 sub ecx, 0x1E
                            if (ua != ub) goto loc_00469D35;  // 00469BE3 jnz 0x00469D35
                            if (c.eax != 0) {  // 00469BEB jz 0x00469BFB
                                c.ecx = R32(0x8C6C58u);  // 00469BED mov ecx, [0x008C6C58]
                                W32(c.eax, c.ecx);  // 00469BF3 mov [eax], ecx
                                c.eax = R32(0x8C6C58u);  // 00469BF5 mov eax, [0x008C6C58]
                                return Ret(c);  // 00469BFA ret
                            }
                            W32(0x8C6C58u, c.edx);  // 00469BFB mov [0x008C6C58], edx
                            c.eax = c.edx;  // 00469C01 mov eax, edx
                            return Ret(c);  // 00469C03 ret
                        }
                        if (c.eax != 0) {  // 00469C06 jz 0x00469C16
                            c.edx = R32(0x8C6C34u);  // 00469C08 mov edx, [0x008C6C34]
                            W32(c.eax, c.edx);  // 00469C0E mov [eax], edx
                            c.eax = R32(0x8C6C34u);  // 00469C10 mov eax, [0x008C6C34]
                            return Ret(c);  // 00469C15 ret
                        }
                        W32(0x8C6C34u, c.edx);  // 00469C16 mov [0x008C6C34], edx
                        c.eax = c.edx;  // 00469C1C mov eax, edx
                        return Ret(c);  // 00469C1E ret
                    }
                    if (c.eax != 0) {  // 00469C21 jz 0x00469C31
                        c.ecx = R32(0x8C6C28u);  // 00469C23 mov ecx, [0x008C6C28]
                        W32(c.eax, c.ecx);  // 00469C29 mov [eax], ecx
                        c.eax = R32(0x8C6C28u);  // 00469C2B mov eax, [0x008C6C28]
                        return Ret(c);  // 00469C30 ret
                    }
                    W32(0x8C6C28u, c.edx);  // 00469C31 mov [0x008C6C28], edx
                    c.eax = c.edx;  // 00469C37 mov eax, edx
                    return Ret(c);  // 00469C39 ret
                }
                if (c.eax != 0) {  // 00469C3C jz 0x00469C4C
                    c.edx = R32(0x8C6C04u);  // 00469C3E mov edx, [0x008C6C04]
                    W32(c.eax, c.edx);  // 00469C44 mov [eax], edx
                    c.eax = R32(0x8C6C04u);  // 00469C46 mov eax, [0x008C6C04]
                    return Ret(c);  // 00469C4B ret
                }
                W32(0x8C6C04u, c.edx);  // 00469C4C mov [0x008C6C04], edx
                c.eax = c.edx;  // 00469C52 mov eax, edx
                return Ret(c);  // 00469C54 ret
            }
            if (c.ecx != 0x51F3EFCDu) {  // 00469C5B jz 0x00469C84
                if (c.ecx != 0x6282DF08u) goto loc_00469D35;  // 00469C63 jnz 0x00469D35
                if (c.eax != 0) {  // 00469C6B jz 0x00469C7B
                    c.ecx = R32(0x8C6C10u);  // 00469C6D mov ecx, [0x008C6C10]
                    W32(c.eax, c.ecx);  // 00469C73 mov [eax], ecx
                    c.eax = R32(0x8C6C10u);  // 00469C75 mov eax, [0x008C6C10]
                    return Ret(c);  // 00469C7A ret
                }
                W32(0x8C6C10u, c.edx);  // 00469C7B mov [0x008C6C10], edx
                c.eax = c.edx;  // 00469C81 mov eax, edx
                return Ret(c);  // 00469C83 ret
            }
            if (c.eax != 0) {  // 00469C86 jz 0x00469C96
                c.edx = R32(0x8C6BF8u);  // 00469C88 mov edx, [0x008C6BF8]
                W32(c.eax, c.edx);  // 00469C8E mov [eax], edx
                c.eax = R32(0x8C6BF8u);  // 00469C90 mov eax, [0x008C6BF8]
                return Ret(c);  // 00469C95 ret
            }
            W32(0x8C6BF8u, c.edx);  // 00469C96 mov [0x008C6BF8], edx
            c.eax = c.edx;  // 00469C9C mov eax, edx
            return Ret(c);  // 00469C9E ret
        }
        if (c.eax != 0) {  // 00469CA1 jz 0x00469CB1
            c.ecx = R32(0x8C6BECu);  // 00469CA3 mov ecx, [0x008C6BEC]
            W32(c.eax, c.ecx);  // 00469CA9 mov [eax], ecx
            c.eax = R32(0x8C6BECu);  // 00469CAB mov eax, [0x008C6BEC]
            return Ret(c);  // 00469CB0 ret
        }
        W32(0x8C6BECu, c.edx);  // 00469CB1 mov [0x008C6BEC], edx
        c.eax = c.edx;  // 00469CB7 mov eax, edx
        return Ret(c);  // 00469CB9 ret
    }
    if (c.ecx <= 0x916D6A88u) {  // 00469CC0 jnbe 0x00469D25
        if (c.ecx != 0x916D6A88u) {  // 00469CC2 jz 0x00469D0A
            if (c.ecx != 0x8B519AC1u) {  // 00469CCA jz 0x00469CEF
                if (c.ecx != 0x8B5E9AC1u) goto loc_00469D35;  // 00469CD2 jnz 0x00469D35
                if (c.eax != 0) {  // 00469CD6 jz 0x00469CE6
                    c.edx = R32(0x8C6C70u);  // 00469CD8 mov edx, [0x008C6C70]
                    W32(c.eax, c.edx);  // 00469CDE mov [eax], edx
                    c.eax = R32(0x8C6C70u);  // 00469CE0 mov eax, [0x008C6C70]
                    return Ret(c);  // 00469CE5 ret
                }
                W32(0x8C6C70u, c.edx);  // 00469CE6 mov [0x008C6C70], edx
                c.eax = c.edx;  // 00469CEC mov eax, edx
                return Ret(c);  // 00469CEE ret
            }
            if (c.eax != 0) {  // 00469CF1 jz 0x00469D01
                c.ecx = R32(0x8C6C4Cu);  // 00469CF3 mov ecx, [0x008C6C4C]
                W32(c.eax, c.ecx);  // 00469CF9 mov [eax], ecx
                c.eax = R32(0x8C6C4Cu);  // 00469CFB mov eax, [0x008C6C4C]
                return Ret(c);  // 00469D00 ret
            }
            W32(0x8C6C4Cu, c.edx);  // 00469D01 mov [0x008C6C4C], edx
            c.eax = c.edx;  // 00469D07 mov eax, edx
            return Ret(c);  // 00469D09 ret
        }
        if (c.eax != 0) {  // 00469D0C jz 0x00469D1C
            c.edx = R32(0x8C6C1Cu);  // 00469D0E mov edx, [0x008C6C1C]
            W32(c.eax, c.edx);  // 00469D14 mov [eax], edx
            c.eax = R32(0x8C6C1Cu);  // 00469D16 mov eax, [0x008C6C1C]
            return Ret(c);  // 00469D1B ret
        }
        W32(0x8C6C1Cu, c.edx);  // 00469D1C mov [0x008C6C1C], edx
        c.eax = c.edx;  // 00469D22 mov eax, edx
        return Ret(c);  // 00469D24 ret
    }
    if (c.ecx == 0xAC5A8C0Eu) goto loc_00469D53;  // 00469D2B jz 0x00469D53
    if (c.ecx == 0xAC5AF40Eu) goto loc_00469D38;  // 00469D33 jz 0x00469D38
loc_00469D35:
    c.eax = 0u;  // 00469D35 xor eax, eax
    return Ret(c);  // 00469D37 ret
loc_00469D38:
    if (c.eax != 0) {  // 00469D3A jz 0x00469D4A
        c.ecx = R32(0x8C6C64u);  // 00469D3C mov ecx, [0x008C6C64]
        W32(c.eax, c.ecx);  // 00469D42 mov [eax], ecx
        c.eax = R32(0x8C6C64u);  // 00469D44 mov eax, [0x008C6C64]
        return Ret(c);  // 00469D49 ret
    }
    W32(0x8C6C64u, c.edx);  // 00469D4A mov [0x008C6C64], edx
    c.eax = c.edx;  // 00469D50 mov eax, edx
    return Ret(c);  // 00469D52 ret
loc_00469D53:
    if (c.eax != 0) {  // 00469D55 jz 0x00469D65
        c.edx = R32(0x8C6C40u);  // 00469D57 mov edx, [0x008C6C40]
        W32(c.eax, c.edx);  // 00469D5D mov [eax], edx
        c.eax = R32(0x8C6C40u);  // 00469D5F mov eax, [0x008C6C40]
        return Ret(c);  // 00469D64 ret
    }
    W32(0x8C6C40u, c.edx);  // 00469D65 mov [0x008C6C40], edx
    c.eax = c.edx;  // 00469D6B mov eax, edx
    return Ret(c);  // 00469D6D ret
}

// LevelScript_oran_AnimHandle_GetSet (00469FC0): (key, name, ...) the oran anim handle lookup: the dispatcher (Scr_Dispatch18B090) first, then the anim table picked by key
void LevelScript_oran_AnimHandle_GetSet(X86Context& c) {
    Push(c, c.ebx);  // 00469FC0 push ebx
    c.ebx = R32(c.esp + 0xCu);  // 00469FC1 mov ebx, [esp+0x0C]
    Push(c, c.ebp);  // 00469FC5 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 00469FC6 mov ebp, [esp+0x0C]
    Push(c, c.esi);  // 00469FCA push esi
    c.esi = R32(c.esp + 0x1Cu);  // 00469FCB mov esi, [esp+0x1C]
    Push(c, c.edi);  // 00469FCF push edi
    c.edi = R32(c.esp + 0x1Cu);  // 00469FD0 mov edi, [esp+0x1C]
    Push(c, c.esi);  // 00469FD4 push esi
    Push(c, c.edi);  // 00469FD5 push edi
    Push(c, c.ebx);  // 00469FD6 push ebx
    Push(c, c.ebp);  // 00469FD7 push ebp
    CallAt(c, 0x00124AB0, 0x00469FDD);  // 00469FD8 call 0x00124AB0
    c.esp = c.esp + 0x10u;  // 00469FDD add esp, 0x10
    if (c.eax != 0) {  // 00469FE2 jz 0x00469FEE
        c.edi = Pop(c);  // 00469FE4 pop edi
        c.esi = Pop(c);  // 00469FE5 pop esi
        c.ebp = Pop(c);  // 00469FE6 pop ebp
        c.eax = 0x1u;  // 00469FE7 mov eax, 0x01
        c.ebx = Pop(c);  // 00469FEC pop ebx
        return Ret(c);  // 00469FED ret
    }
    if (c.ebp <= 0xED4D5D71u) {  // 00469FF4 jnbe 0x0046A065
        if (c.ebp != 0xED4D5D71u) {  // 00469FF6 jz 0x0046A056
            if (c.ebp <= 0xDD4D4ACBu) {  // 00469FFE jnbe 0x0046A03F
                if (c.ebp != 0xDD4D4ACBu) {  // 0046A000 jz 0x0046A030
                    if (c.ebp != 0x3B8FE918u) {  // 0046A008 jz 0x0046A021
                        if (c.ebp != 0xDB3EAACBu) goto loc_0046A07D;  // 0046A010 jnz 0x0046A07D
                        c.eax = c.edi;  // 0046A012 mov eax, edi
                        c.edi = Pop(c);  // 0046A014 pop edi
                        c.edx = c.esi;  // 0046A015 mov edx, esi
                        c.esi = Pop(c);  // 0046A017 pop esi
                        c.ebp = Pop(c);  // 0046A018 pop ebp
                        c.ecx = c.ebx;  // 0046A019 mov ecx, ebx
                        c.ebx = Pop(c);  // 0046A01B pop ebx
                        return Jump(c, 0x00468580);  // 0046A01C jmp 0x00468580
                    }
                    c.eax = c.edi;  // 0046A021 mov eax, edi
                    c.edi = Pop(c);  // 0046A023 pop edi
                    c.edx = c.esi;  // 0046A024 mov edx, esi
                    c.esi = Pop(c);  // 0046A026 pop esi
                    c.ebp = Pop(c);  // 0046A027 pop ebp
                    c.ecx = c.ebx;  // 0046A028 mov ecx, ebx
                    c.ebx = Pop(c);  // 0046A02A pop ebx
                    return Jump(c, 0x00468620);  // 0046A02B jmp 0x00468620
                }
                c.eax = c.edi;  // 0046A030 mov eax, edi
                c.edi = Pop(c);  // 0046A032 pop edi
                c.edx = c.esi;  // 0046A033 mov edx, esi
                c.esi = Pop(c);  // 0046A035 pop esi
                c.ebp = Pop(c);  // 0046A036 pop ebp
                c.ecx = c.ebx;  // 0046A037 mov ecx, ebx
                c.ebx = Pop(c);  // 0046A039 pop ebx
                return Jump(c, 0x00469BB0);  // 0046A03A jmp 0x00469BB0
            }
            if (c.ebp != 0xED4D5D70u) goto loc_0046A07D;  // 0046A045 jnz 0x0046A07D
            c.eax = c.edi;  // 0046A047 mov eax, edi
            c.edi = Pop(c);  // 0046A049 pop edi
            c.edx = c.esi;  // 0046A04A mov edx, esi
            c.esi = Pop(c);  // 0046A04C pop esi
            c.ebp = Pop(c);  // 0046A04D pop ebp
            c.ecx = c.ebx;  // 0046A04E mov ecx, ebx
            c.ebx = Pop(c);  // 0046A050 pop ebx
            return Jump(c, 0x004682F0);  // 0046A051 jmp 0x004682F0
        }
        c.eax = c.edi;  // 0046A056 mov eax, edi
        c.edi = Pop(c);  // 0046A058 pop edi
        c.edx = c.esi;  // 0046A059 mov edx, esi
        c.esi = Pop(c);  // 0046A05B pop esi
        c.ebp = Pop(c);  // 0046A05C pop ebp
        c.ecx = c.ebx;  // 0046A05D mov ecx, ebx
        c.ebx = Pop(c);  // 0046A05F pop ebx
        return Jump(c, 0x00468060);  // 0046A060 jmp 0x00468060
    }
    if (c.ebp == 0xED4D5D74u) goto loc_0046A0A2;  // 0046A06B jz 0x0046A0A2
    if (c.ebp == 0xED4D5D76u) goto loc_0046A093;  // 0046A073 jz 0x0046A093
    if (c.ebp == 0xED4D5D77u) goto loc_0046A084;  // 0046A07B jz 0x0046A084
loc_0046A07D:
    c.edi = Pop(c);  // 0046A07D pop edi
    c.esi = Pop(c);  // 0046A07E pop esi
    c.ebp = Pop(c);  // 0046A07F pop ebp
    c.eax = 0u;  // 0046A080 xor eax, eax
    c.ebx = Pop(c);  // 0046A082 pop ebx
    return Ret(c);  // 0046A083 ret
loc_0046A084:
    c.eax = c.edi;  // 0046A084 mov eax, edi
    c.edi = Pop(c);  // 0046A086 pop edi
    c.edx = c.esi;  // 0046A087 mov edx, esi
    c.esi = Pop(c);  // 0046A089 pop esi
    c.ebp = Pop(c);  // 0046A08A pop ebp
    c.ecx = c.ebx;  // 0046A08B mov ecx, ebx
    c.ebx = Pop(c);  // 0046A08D pop ebx
    return Jump(c, 0x00467E20);  // 0046A08E jmp 0x00467E20
loc_0046A093:
    c.eax = c.edi;  // 0046A093 mov eax, edi
    c.edi = Pop(c);  // 0046A095 pop edi
    c.edx = c.esi;  // 0046A096 mov edx, esi
    c.esi = Pop(c);  // 0046A098 pop esi
    c.ebp = Pop(c);  // 0046A099 pop ebp
    c.ecx = c.ebx;  // 0046A09A mov ecx, ebx
    c.ebx = Pop(c);  // 0046A09C pop ebx
    return Jump(c, 0x00469D70);  // 0046A09D jmp 0x00469D70
loc_0046A0A2:
    c.eax = c.edi;  // 0046A0A2 mov eax, edi
    c.edi = Pop(c);  // 0046A0A4 pop edi
    c.edx = c.esi;  // 0046A0A5 mov edx, esi
    c.esi = Pop(c);  // 0046A0A7 pop esi
    c.ebp = Pop(c);  // 0046A0A8 pop ebp
    c.ecx = c.ebx;  // 0046A0A9 mov ecx, ebx
    c.ebx = Pop(c);  // 0046A0AB pop ebx
    return Jump(c, 0x00469920);  // 0046A0AC jmp 0x00469920
}

// LevelScript_oran_AnimHandle_GetSet_Lookup (0046A0E0): the second half of LevelScript_oran_AnimHandle_GetSet: (key, name) unless BroScr_AnimHandle_Lookup finds it, the anim table picked by key (0xDB3EAACB generic human, 0x3B8FE918 halftrack driver, 0xED4D5D70-0xED4D5D77 the halftrack passengers) asked for name
void LevelScript_oran_AnimHandle_GetSet_Lookup(X86Context& c) {
    Push(c, c.ecx);  // 0046A0E0 push ecx
    Push(c, c.esi);  // 0046A0E1 push esi
    c.esi = R32(c.esp + 0xCu);  // 0046A0E2 mov esi, [esp+0x0C]
    Push(c, c.edi);  // 0046A0E6 push edi
    c.edi = R32(c.esp + 0x14u);  // 0046A0E7 mov edi, [esp+0x14]
    Push(c, c.edi);  // 0046A0EB push edi
    Push(c, c.esi);  // 0046A0EC push esi
    CallAt(c, 0x00124BE0, 0x0046A0F2);  // 0046A0ED call 0x00124BE0
    c.esp = c.esp + 0x8u;  // 0046A0F2 add esp, 0x08
    if (c.eax != 0) goto loc_0046A1CB;  // 0046A0F7 jnz 0x0046A1CB
    if (c.esi <= 0xED4D5D71u) {  // 0046A103 jnbe 0x0046A17E
        if (c.esi != 0xED4D5D71u) {  // 0046A105 jz 0x0046A16D
            if (c.esi <= 0xDD4D4ACBu) {  // 0046A10D jnbe 0x0046A154
                if (c.esi != 0xDD4D4ACBu) {  // 0046A10F jz 0x0046A143
                    if (c.esi != 0x3B8FE918u) {  // 0046A117 jz 0x0046A132
                        if (c.esi != 0xDB3EAACBu) goto loc_0046A196;  // 0046A11F jnz 0x0046A196
                        c.edx = 0u;  // 0046A121 xor edx, edx
                        c.eax = c.esp + 0x8u;  // 0046A123 lea eax, [esp+0x08]
                        c.ecx = c.edi;  // 0046A127 mov ecx, edi
                        CallAt(c, 0x00468580, 0x0046A12E);  // 0046A129 call 0x00468580
                        c.edi = Pop(c);  // 0046A12E pop edi
                        c.esi = Pop(c);  // 0046A12F pop esi
                        c.ecx = Pop(c);  // 0046A130 pop ecx
                        return Ret(c);  // 0046A131 ret
                    }
                    c.edx = 0u;  // 0046A132 xor edx, edx
                    c.eax = c.esp + 0x8u;  // 0046A134 lea eax, [esp+0x08]
                    c.ecx = c.edi;  // 0046A138 mov ecx, edi
                    CallAt(c, 0x00468620, 0x0046A13F);  // 0046A13A call 0x00468620
                    c.edi = Pop(c);  // 0046A13F pop edi
                    c.esi = Pop(c);  // 0046A140 pop esi
                    c.ecx = Pop(c);  // 0046A141 pop ecx
                    return Ret(c);  // 0046A142 ret
                }
                c.edx = 0u;  // 0046A143 xor edx, edx
                c.eax = c.esp + 0x8u;  // 0046A145 lea eax, [esp+0x08]
                c.ecx = c.edi;  // 0046A149 mov ecx, edi
                CallAt(c, 0x00469BB0, 0x0046A150);  // 0046A14B call 0x00469BB0
                c.edi = Pop(c);  // 0046A150 pop edi
                c.esi = Pop(c);  // 0046A151 pop esi
                c.ecx = Pop(c);  // 0046A152 pop ecx
                return Ret(c);  // 0046A153 ret
            }
            if (c.esi != 0xED4D5D70u) goto loc_0046A196;  // 0046A15A jnz 0x0046A196
            c.edx = 0u;  // 0046A15C xor edx, edx
            c.eax = c.esp + 0x8u;  // 0046A15E lea eax, [esp+0x08]
            c.ecx = c.edi;  // 0046A162 mov ecx, edi
            CallAt(c, 0x004682F0, 0x0046A169);  // 0046A164 call 0x004682F0
            c.edi = Pop(c);  // 0046A169 pop edi
            c.esi = Pop(c);  // 0046A16A pop esi
            c.ecx = Pop(c);  // 0046A16B pop ecx
            return Ret(c);  // 0046A16C ret
        }
        c.edx = 0u;  // 0046A16D xor edx, edx
        c.eax = c.esp + 0x8u;  // 0046A16F lea eax, [esp+0x08]
        c.ecx = c.edi;  // 0046A173 mov ecx, edi
        CallAt(c, 0x00468060, 0x0046A17A);  // 0046A175 call 0x00468060
        c.edi = Pop(c);  // 0046A17A pop edi
        c.esi = Pop(c);  // 0046A17B pop esi
        c.ecx = Pop(c);  // 0046A17C pop ecx
        return Ret(c);  // 0046A17D ret
    }
    if (c.esi == 0xED4D5D74u) goto loc_0046A1BE;  // 0046A184 jz 0x0046A1BE
    if (c.esi == 0xED4D5D76u) goto loc_0046A1AD;  // 0046A18C jz 0x0046A1AD
    if (c.esi == 0xED4D5D77u) goto loc_0046A19C;  // 0046A194 jz 0x0046A19C
loc_0046A196:
    c.edi = Pop(c);  // 0046A196 pop edi
    c.eax = 0u;  // 0046A197 xor eax, eax
    c.esi = Pop(c);  // 0046A199 pop esi
    c.ecx = Pop(c);  // 0046A19A pop ecx
    return Ret(c);  // 0046A19B ret
loc_0046A19C:
    c.edx = 0u;  // 0046A19C xor edx, edx
    c.eax = c.esp + 0x8u;  // 0046A19E lea eax, [esp+0x08]
    c.ecx = c.edi;  // 0046A1A2 mov ecx, edi
    CallAt(c, 0x00467E20, 0x0046A1A9);  // 0046A1A4 call 0x00467E20
    c.edi = Pop(c);  // 0046A1A9 pop edi
    c.esi = Pop(c);  // 0046A1AA pop esi
    c.ecx = Pop(c);  // 0046A1AB pop ecx
    return Ret(c);  // 0046A1AC ret
loc_0046A1AD:
    c.edx = 0u;  // 0046A1AD xor edx, edx
    c.eax = c.esp + 0x8u;  // 0046A1AF lea eax, [esp+0x08]
    c.ecx = c.edi;  // 0046A1B3 mov ecx, edi
    CallAt(c, 0x00469D70, 0x0046A1BA);  // 0046A1B5 call 0x00469D70
    c.edi = Pop(c);  // 0046A1BA pop edi
    c.esi = Pop(c);  // 0046A1BB pop esi
    c.ecx = Pop(c);  // 0046A1BC pop ecx
    return Ret(c);  // 0046A1BD ret
loc_0046A1BE:
    c.edx = 0u;  // 0046A1BE xor edx, edx
    c.eax = c.esp + 0x8u;  // 0046A1C0 lea eax, [esp+0x08]
    c.ecx = c.edi;  // 0046A1C4 mov ecx, edi
    CallAt(c, 0x00469920, 0x0046A1CB);  // 0046A1C6 call 0x00469920
loc_0046A1CB:
    c.edi = Pop(c);  // 0046A1CB pop edi
    c.esi = Pop(c);  // 0046A1CC pop esi
    c.ecx = Pop(c);  // 0046A1CD pop ecx
    return Ret(c);  // 0046A1CE ret
}

// BroLvl_oran_InitLevelSettings (0046A6A0): the level settings: the r_zfar dvar (0x9222EC), 0x922A14 to 0x922A20 set, the fx artillery_dirt stored, the spawner_start entity found (0x9221C4) and the vehicle sets oran_Vehicles_d1 and oran_Vehicles_d2 loaded (0x922494)
void BroLvl_oran_InitLevelSettings(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0046A6A0 push 0xFFFFFFFF
    Push(c, 0x33F44Bu);  // 0046A6A2 push 0x33F44B
    c.eax = R32(c.fs_base);  // 0046A6A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0046A6AD push eax
    W32(c.fs_base, c.esp);  // 0046A6AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0046A6B5 sub esp, 0x08
    Push(c, 0x46700000u);  // 0046A6B8 push 0x46700000
    Push(c, 0x83C34Cu);  // 0046A6BD push 0x83C34C
    CallAt(c, R32(0x9222ECu), 0x0046A6C8);  // 0046A6C2 call [0x009222EC]
    Push(c, 0x3F19999Au);  // 0046A6C8 push 0x3F19999A
    CallAt(c, R32(0x922A14u), 0x0046A6D3);  // 0046A6CD call [0x00922A14]
    Push(c, 0x3F59999Au);  // 0046A6D3 push 0x3F59999A
    CallAt(c, R32(0x922A18u), 0x0046A6DE);  // 0046A6D8 call [0x00922A18]
    Push(c, 0x3F8CCCCDu);  // 0046A6DE push 0x3F8CCCCD
    CallAt(c, R32(0x922A1Cu), 0x0046A6E9);  // 0046A6E3 call [0x00922A1C]
    Push(c, 0x6u);  // 0046A6E9 push 0x06
    CallAt(c, R32(0x922A20u), 0x0046A6F1);  // 0046A6EB call [0x00922A20]
    c.ecx = R32(0x921D04u);  // 0046A6F1 mov ecx, [0x00921D04]
    c.esp = c.esp + 0x18u;  // 0046A6F7 add esp, 0x18
    Push(c, 0x7F7C7Cu);  // 0046A6FA push 0x7F7C7C
    c.ecx = c.ecx + 0x264u;  // 0046A6FF add ecx, 0x264
    CallAt(c, 0x0011DD20, 0x0046A70A);  // 0046A705 call 0x0011DD20
    c.eax = R32(0x921D04u);  // 0046A70A mov eax, [0x00921D04]
    LoadSS(c, 0, R32(0x83EDB0u));  // 0046A70F movss xmm0, dword ptr [0x0083EDB0]
    W32(c.eax + 0x2A0u, c.xmm[0].u[0]);  // 0046A717 movss [eax+0x2A0], xmm0
    c.ecx = R32(0x921D04u);  // 0046A71F mov ecx, [0x00921D04]
    W32(c.ecx + 0x980u, 0x4u);  // 0046A725 mov dword ptr [ecx+0x980], 0x04
    Push(c, 0x7F9080u);  // 0046A72F push 0x7F9080
    c.ecx = c.esp + 0x4u;  // 0046A734 lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x0046A73D);  // 0046A738 call 0x0011EB50
    Push(c, 0x0u);  // 0046A73D push 0x00
    Push(c, 0x0u);  // 0046A73F push 0x00
    Push(c, 0x0u);  // 0046A741 push 0x00
    c.edx = c.esp + 0xCu;  // 0046A743 lea edx, [esp+0x0C]
    Push(c, 0xD786B4Cu);  // 0046A747 push 0xD786B4C
    Push(c, c.edx);  // 0046A74C push edx
    W32(c.esp + 0x24u, 0x0u);  // 0046A74D mov dword ptr [esp+0x24], 0x00
    CallAt(c, R32(0x9221C4u), 0x0046A75B);  // 0046A755 call [0x009221C4]
    c.ecx = R32(0x921D04u);  // 0046A75B mov ecx, [0x00921D04]
    W32(c.ecx + 0x94Cu, c.eax);  // 0046A761 mov [ecx+0x94C], eax
    c.esp = c.esp + 0x14u;  // 0046A767 add esp, 0x14
    c.ecx = c.esp;  // 0046A76A lea ecx, [esp]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0046A76D mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0046A77A);  // 0046A775 call 0x0011D640
    Push(c, 0x7F906Cu);  // 0046A77A push 0x7F906C
    c.ecx = c.esp + 0x4u;  // 0046A77F lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x0046A788);  // 0046A783 call 0x0011EB50
    c.edx = c.esp;  // 0046A788 lea edx, [esp]
    Push(c, c.edx);  // 0046A78B push edx
    W32(c.esp + 0x14u, 0x1u);  // 0046A78C mov dword ptr [esp+0x14], 0x01
    CallAt(c, R32(0x922494u), 0x0046A79A);  // 0046A794 call [0x00922494]
    c.ecx = R32(0x921D04u);  // 0046A79A mov ecx, [0x00921D04]
    W32(c.ecx + 0x988u, c.eax);  // 0046A7A0 mov [ecx+0x988], eax
    c.esp = c.esp + 0x4u;  // 0046A7A6 add esp, 0x04
    c.ecx = c.esp;  // 0046A7A9 lea ecx, [esp]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0046A7AC mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0046A7B9);  // 0046A7B4 call 0x0011D640
    Push(c, 0x7F9058u);  // 0046A7B9 push 0x7F9058
    c.ecx = c.esp + 0x8u;  // 0046A7BE lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0046A7C7);  // 0046A7C2 call 0x0011EB50
    c.edx = c.esp + 0x4u;  // 0046A7C7 lea edx, [esp+0x04]
    Push(c, c.edx);  // 0046A7CB push edx
    W32(c.esp + 0x14u, 0x2u);  // 0046A7CC mov dword ptr [esp+0x14], 0x02
    CallAt(c, R32(0x922494u), 0x0046A7DA);  // 0046A7D4 call [0x00922494]
    c.ecx = R32(0x921D04u);  // 0046A7DA mov ecx, [0x00921D04]
    W32(c.ecx + 0x954u, c.eax);  // 0046A7E0 mov [ecx+0x954], eax
    c.esp = c.esp + 0x4u;  // 0046A7E6 add esp, 0x04
    c.ecx = c.esp + 0x4u;  // 0046A7E9 lea ecx, [esp+0x04]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0046A7ED mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0046A7FA);  // 0046A7F5 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0046A7FA mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 0046A7FE mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 0046A805 add esp, 0x14
    return Ret(c);  // 0046A808 ret
}

// BroLvl_oran_CheckEntityAgainstPlayer (0046B350): from FUN_0046b200: when the entity is not the level object's +0x7F8 entity and its name is not the text at 0x83208C, its 0x191190 flag and further checks decide a call on it; in an SEH frame
void BroLvl_oran_CheckEntityAgainstPlayer(X86Context& c) {
    c.eax = R32(c.fs_base);  // 0046B350 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0046B356 push 0xFFFFFFFF
    Push(c, 0x33F51Bu);  // 0046B358 push 0x33F51B
    Push(c, c.eax);  // 0046B35D push eax
    c.eax = R32(0x921D04u);  // 0046B35E mov eax, [0x00921D04]
    W32(c.fs_base, c.esp);  // 0046B363 mov fs:[0x00000000], esp
    c.eax = R32(c.eax + 0x7F8u);  // 0046B36A mov eax, [eax+0x7F8]
    c.esp = c.esp - 0x8u;  // 0046B370 sub esp, 0x08
    Push(c, c.ebx);  // 0046B373 push ebx
    Push(c, c.esi);  // 0046B374 push esi
    Push(c, c.edi);  // 0046B375 push edi
    c.edi = R32(c.esp + 0x28u);  // 0046B376 mov edi, [esp+0x28]
    if (c.edi == c.eax) goto loc_0046B452;  // 0046B37C jz 0x0046B452
    c.ecx = c.esp + 0x10u;  // 0046B382 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0046B386 push ecx
    c.ecx = c.esp + 0x2Cu;  // 0046B387 lea ecx, [esp+0x2C]
    CallAt(c, 0x0011B2D0, 0x0046B390);  // 0046B38B call 0x0011B2D0
    Push(c, 0x83208Cu);  // 0046B390 push 0x83208C
    Push(c, c.eax);  // 0046B395 push eax
    W32(c.esp + 0x24u, 0x0u);  // 0046B396 mov dword ptr [esp+0x24], 0x00
    CallAt(c, 0x0011D7C0, 0x0046B3A3);  // 0046B39E call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0046B3A3 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0046B3A6 lea ecx, [esp+0x10]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0046B3AA mov bl, al
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 0046B3AC mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0046B3B9);  // 0046B3B4 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) goto loc_0046B452;  // 0046B3BB jnz 0x0046B452
    c.ebx = R32(c.esp + 0x24u);  // 0046B3C1 mov ebx, [esp+0x24]
    Push(c, c.ecx);  // 0046B3C5 push ecx
    W32(c.esp + 0x2Cu, c.esp);  // 0046B3C6 mov [esp+0x2C], esp
    c.eax = c.esp;  // 0046B3CA mov eax, esp
    c.edx = c.esp + 0x2Cu;  // 0046B3CC lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0046B3D0 push edx
    W32(c.eax, c.ebx);  // 0046B3D1 mov [eax], ebx
    CallAt(c, 0x00191190, 0x0046B3D8);  // 0046B3D3 call 0x00191190
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0046B3D8 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 0046B3DA add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_0046B452;  // 0046B3DF jz 0x0046B452
    Push(c, c.ecx);  // 0046B3E1 push ecx
    c.eax = c.esp;  // 0046B3E2 mov eax, esp
    W32(c.eax, c.edi);  // 0046B3E4 mov [eax], edi
    c.eax = c.esp + 0x13u;  // 0046B3E6 lea eax, [esp+0x13]
    W32(c.esp + 0x2Cu, c.esp);  // 0046B3EA mov [esp+0x2C], esp
    Push(c, c.eax);  // 0046B3EE push eax
    CallAt(c, 0x00191190, 0x0046B3F4);  // 0046B3EF call 0x00191190
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0046B3F4 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 0046B3F6 add esp, 0x08
    if ((c.ecx & 0xFF) != 0) {  // 0046B3FB jz 0x0046B42E
        Push(c, c.ecx);  // 0046B3FD push ecx
        c.eax = c.esp;  // 0046B3FE mov eax, esp
        W32(c.esp + 0x2Cu, c.esp);  // 0046B400 mov [esp+0x2C], esp
        W32(c.eax, c.ebx);  // 0046B404 mov [eax], ebx
        CallAt(c, 0x00191150, 0x0046B40B);  // 0046B406 call 0x00191150
        c.esi = c.eax;  // 0046B40B mov esi, eax
        c.eax = c.esp;  // 0046B40D mov eax, esp
        W32(c.esp + 0x2Cu, c.esp);  // 0046B40F mov [esp+0x2C], esp
        W32(c.eax, c.edi);  // 0046B413 mov [eax], edi
        CallAt(c, 0x00191150, 0x0046B41A);  // 0046B415 call 0x00191150
        c.eax = R32(c.eax);  // 0046B41A mov eax, [eax]
        c.esi = R32(c.esi);  // 0046B41C mov esi, [esi]
        c.ecx = 0u;  // 0046B41E xor ecx, ecx
        c.esp = c.esp + 0x4u;  // 0046B420 add esp, 0x04
        SetLow8(c.ecx, (int32_t(c.eax) < int32_t(c.esi)) ? 1u : 0u);  // 0046B425 setl cl
        c.eax = c.ecx;  // 0046B428 mov eax, ecx
        if (c.eax == 0) goto loc_0046B452;  // 0046B42C jz 0x0046B452
    }
    Push(c, c.ecx);  // 0046B42E push ecx
    c.eax = c.esp;  // 0046B42F mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0046B431 mov [esp+0x2C], esp
    W32(c.eax, c.ebx);  // 0046B435 mov [eax], ebx
    CallAt(c, 0x00191150, 0x0046B43C);  // 0046B437 call 0x00191150
    c.esi = c.eax;  // 0046B43C mov esi, eax
    c.eax = c.esp;  // 0046B43E mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0046B440 mov [esp+0x2C], esp
    W32(c.eax, c.edi);  // 0046B444 mov [eax], edi
    CallAt(c, 0x00191150, 0x0046B44B);  // 0046B446 call 0x00191150
    c.edx = R32(c.esi);  // 0046B44B mov edx, [esi]
    c.esp = c.esp + 0x4u;  // 0046B44D add esp, 0x04
    W32(c.eax, c.edx);  // 0046B450 mov [eax], edx
loc_0046B452:
    c.ecx = R32(c.esp + 0x14u);  // 0046B452 mov ecx, [esp+0x14]
    c.edi = Pop(c);  // 0046B456 pop edi
    c.esi = Pop(c);  // 0046B457 pop esi
    W32(c.fs_base, c.ecx);  // 0046B458 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0046B45F pop ebx
    c.esp = c.esp + 0x14u;  // 0046B460 add esp, 0x14
    return Ret(c);  // 0046B463 ret
}

// BroLvl_oran_SetAxisField6067ECE3 (0046B470): (ent) when the entity's team (ScrHandle_GetString2DC8) is "axis" and its field 0x6067ECE3 is defined, the field read and set again
void BroLvl_oran_SetAxisField6067ECE3(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0046B470 push 0xFFFFFFFF
    Push(c, 0x33F52Du);  // 0046B472 push 0x33F52D
    c.eax = R32(c.fs_base);  // 0046B477 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0046B47D push eax
    W32(c.fs_base, c.esp);  // 0046B47E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0046B485 push ecx
    c.eax = R32(0x921D04u);  // 0046B486 mov eax, [0x00921D04]
    c.eax = R32(c.eax + 0x7F8u);  // 0046B48B mov eax, [eax+0x7F8]
    Push(c, c.ebx);  // 0046B491 push ebx
    Push(c, c.esi);  // 0046B492 push esi
    Push(c, c.edi);  // 0046B493 push edi
    c.edi = R32(c.esp + 0x24u);  // 0046B494 mov edi, [esp+0x24]
    if (c.edi == c.eax) goto loc_0046B51B;  // 0046B49A jz 0x0046B51B
    c.ecx = c.esp + 0xCu;  // 0046B49C lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0046B4A0 push ecx
    c.ecx = c.esp + 0x28u;  // 0046B4A1 lea ecx, [esp+0x28]
    CallAt(c, 0x0011B2D0, 0x0046B4AA);  // 0046B4A5 call 0x0011B2D0
    Push(c, 0x83208Cu);  // 0046B4AA push 0x83208C
    Push(c, c.eax);  // 0046B4AF push eax
    W32(c.esp + 0x20u, 0x0u);  // 0046B4B0 mov dword ptr [esp+0x20], 0x00
    CallAt(c, 0x0011D7C0, 0x0046B4BD);  // 0046B4B8 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0046B4BD add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 0046B4C0 lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0046B4C4 mov bl, al
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0046B4C6 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0046B4D3);  // 0046B4CE call 0x0011D640
    if ((c.ebx & 0xFF) != 0) goto loc_0046B51B;  // 0046B4D5 jnz 0x0046B51B
    c.esi = R32(c.esp + 0x20u);  // 0046B4D7 mov esi, [esp+0x20]
    Push(c, c.ecx);  // 0046B4DB push ecx
    W32(c.esp + 0x28u, c.esp);  // 0046B4DC mov [esp+0x28], esp
    c.eax = c.esp;  // 0046B4E0 mov eax, esp
    c.edx = c.esp + 0x28u;  // 0046B4E2 lea edx, [esp+0x28]
    Push(c, c.edx);  // 0046B4E6 push edx
    W32(c.eax, c.esi);  // 0046B4E7 mov [eax], esi
    CallAt(c, 0x00191190, 0x0046B4EE);  // 0046B4E9 call 0x00191190
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0046B4EE mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 0046B4F0 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_0046B51B;  // 0046B4F5 jz 0x0046B51B
    Push(c, c.ecx);  // 0046B4F7 push ecx
    c.eax = c.esp;  // 0046B4F8 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0046B4FA mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 0046B4FE mov [eax], esi
    CallAt(c, 0x00191150, 0x0046B505);  // 0046B500 call 0x00191150
    c.esi = c.eax;  // 0046B505 mov esi, eax
    c.eax = c.esp;  // 0046B507 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0046B509 mov [esp+0x10], esp
    W32(c.eax, c.edi);  // 0046B50D mov [eax], edi
    CallAt(c, 0x00191150, 0x0046B514);  // 0046B50F call 0x00191150
    c.ecx = R32(c.esi);  // 0046B514 mov ecx, [esi]
    c.esp = c.esp + 0x4u;  // 0046B516 add esp, 0x04
    W32(c.eax, c.ecx);  // 0046B519 mov [eax], ecx
loc_0046B51B:
    c.ecx = R32(c.esp + 0x10u);  // 0046B51B mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 0046B51F pop edi
    c.esi = Pop(c);  // 0046B520 pop esi
    W32(c.fs_base, c.ecx);  // 0046B521 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0046B528 pop ebx
    c.esp = c.esp + 0x10u;  // 0046B529 add esp, 0x10
    return Ret(c);  // 0046B52C ret
}

// BroLvl_oran_BrushShieldTouchA (0046B530): (ent, other) when other's name (0x922568, ScrHandle_GetString2B50) is event5_brush_shield, the distance (0x922B20, 0x922794) checked and 0x922574 called
void BroLvl_oran_BrushShieldTouchA(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0046B530 push 0xFFFFFFFF
    Push(c, 0x33F53Fu);  // 0046B532 push 0x33F53F
    c.eax = R32(c.fs_base);  // 0046B537 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0046B53D push eax
    W32(c.fs_base, c.esp);  // 0046B53E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 0046B545 sub esp, 0x28
    Push(c, c.ebx);  // 0046B548 push ebx
    Push(c, c.esi);  // 0046B549 push esi
    c.esi = R32(c.esp + 0x40u);  // 0046B54A mov esi, [esp+0x40]
    Push(c, c.esi);  // 0046B54E push esi
    CallAt(c, R32(0x922568u), 0x0046B555);  // 0046B54F call [0x00922568]
    c.esp = c.esp + 0x4u;  // 0046B555 add esp, 0x04
    c.eax = c.esp + 0x8u;  // 0046B558 lea eax, [esp+0x08]
    Push(c, c.eax);  // 0046B55C push eax
    c.ecx = c.esp + 0x44u;  // 0046B55D lea ecx, [esp+0x44]
    CallAt(c, 0x00119EF0, 0x0046B566);  // 0046B561 call 0x00119EF0
    Push(c, 0x7F90FCu);  // 0046B566 push 0x7F90FC
    Push(c, c.eax);  // 0046B56B push eax
    W32(c.esp + 0x40u, 0x0u);  // 0046B56C mov dword ptr [esp+0x40], 0x00
    CallAt(c, 0x0011D7C0, 0x0046B579);  // 0046B574 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0046B579 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 0046B57C lea ecx, [esp+0x08]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0046B580 mov bl, al
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 0046B582 mov dword ptr [esp+0x38], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0046B58F);  // 0046B58A call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 0046B591 jz 0x0046B5FE
        c.ecx = c.esp + 0x24u;  // 0046B593 lea ecx, [esp+0x24]
        Push(c, c.esi);  // 0046B597 push esi
        Push(c, c.ecx);  // 0046B598 push ecx
        CallAt(c, R32(0x922B20u), 0x0046B59F);  // 0046B599 call [0x00922B20]
        c.edx = R32(c.eax);  // 0046B59F mov edx, [eax]
        c.ecx = R32(c.eax + 0x4u);  // 0046B5A1 mov ecx, [eax+0x04]
        Push(c, 0x0u);  // 0046B5A4 push 0x00
        W32(c.esp + 0x18u, c.edx);  // 0046B5A6 mov [esp+0x18], edx
        c.edx = R32(c.eax + 0x8u);  // 0046B5AA mov edx, [eax+0x08]
        LoadSS(c, 0, R32(c.esp + 0x18u));  // 0046B5AD movss xmm0, dword ptr [esp+0x18]
        Push(c, 0x0u);  // 0046B5B3 push 0x00
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0046B5B5 movss [esp+0x28], xmm0
        W32(c.esp + 0x20u, c.ecx);  // 0046B5BB mov [esp+0x20], ecx
        LoadSS(c, 0, R32(c.esp + 0x20u));  // 0046B5BF movss xmm0, dword ptr [esp+0x20]
        Push(c, 0x3DCCCCCDu);  // 0046B5C5 push 0x3DCCCCCD
        c.eax = c.esp + 0x2Cu;  // 0046B5CA lea eax, [esp+0x2C]
        W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0046B5CE movss [esp+0x30], xmm0
        W32(c.esp + 0x28u, c.edx);  // 0046B5D4 mov [esp+0x28], edx
        LoadSS(c, 0, R32(c.esp + 0x28u));  // 0046B5D8 movss xmm0, dword ptr [esp+0x28]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EC28u));  // 0046B5DE addss xmm0, [0x0083EC28]
        Push(c, c.eax);  // 0046B5E6 push eax
        Push(c, c.esi);  // 0046B5E7 push esi
        W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0046B5E8 movss [esp+0x3C], xmm0
        CallAt(c, R32(0x922794u), 0x0046B5F4);  // 0046B5EE call [0x00922794]
        Push(c, c.esi);  // 0046B5F4 push esi
        CallAt(c, R32(0x922574u), 0x0046B5FB);  // 0046B5F5 call [0x00922574]
        c.esp = c.esp + 0x20u;  // 0046B5FB add esp, 0x20
    }
    c.ecx = R32(c.esp + 0x30u);  // 0046B5FE mov ecx, [esp+0x30]
    c.esi = Pop(c);  // 0046B602 pop esi
    c.ebx = Pop(c);  // 0046B603 pop ebx
    W32(c.fs_base, c.ecx);  // 0046B604 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x34u;  // 0046B60B add esp, 0x34
    return Ret(c);  // 0046B60E ret
}

// BroLvl_oran_BrushShieldTouchB (0046B610): (ent, other) when other's name (0x922564, ScrHandle_GetString2B50) is event5_brush_shield, the distance (0x922B20, 0x922794) checked and 0x922570 called
void BroLvl_oran_BrushShieldTouchB(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0046B610 push 0xFFFFFFFF
    Push(c, 0x33F551u);  // 0046B612 push 0x33F551
    c.eax = R32(c.fs_base);  // 0046B617 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0046B61D push eax
    W32(c.fs_base, c.esp);  // 0046B61E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 0046B625 sub esp, 0x28
    Push(c, c.ebx);  // 0046B628 push ebx
    Push(c, c.esi);  // 0046B629 push esi
    c.esi = R32(c.esp + 0x40u);  // 0046B62A mov esi, [esp+0x40]
    Push(c, c.esi);  // 0046B62E push esi
    CallAt(c, R32(0x922564u), 0x0046B635);  // 0046B62F call [0x00922564]
    c.esp = c.esp + 0x4u;  // 0046B635 add esp, 0x04
    c.eax = c.esp + 0x8u;  // 0046B638 lea eax, [esp+0x08]
    Push(c, c.eax);  // 0046B63C push eax
    c.ecx = c.esp + 0x44u;  // 0046B63D lea ecx, [esp+0x44]
    CallAt(c, 0x00119EF0, 0x0046B646);  // 0046B641 call 0x00119EF0
    Push(c, 0x7F90FCu);  // 0046B646 push 0x7F90FC
    Push(c, c.eax);  // 0046B64B push eax
    W32(c.esp + 0x40u, 0x0u);  // 0046B64C mov dword ptr [esp+0x40], 0x00
    CallAt(c, 0x0011D7C0, 0x0046B659);  // 0046B654 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0046B659 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 0046B65C lea ecx, [esp+0x08]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0046B660 mov bl, al
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 0046B662 mov dword ptr [esp+0x38], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0046B66F);  // 0046B66A call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 0046B671 jz 0x0046B6DE
        c.ecx = c.esp + 0x24u;  // 0046B673 lea ecx, [esp+0x24]
        Push(c, c.esi);  // 0046B677 push esi
        Push(c, c.ecx);  // 0046B678 push ecx
        CallAt(c, R32(0x922B20u), 0x0046B67F);  // 0046B679 call [0x00922B20]
        c.edx = R32(c.eax);  // 0046B67F mov edx, [eax]
        c.ecx = R32(c.eax + 0x4u);  // 0046B681 mov ecx, [eax+0x04]
        Push(c, 0x0u);  // 0046B684 push 0x00
        W32(c.esp + 0x18u, c.edx);  // 0046B686 mov [esp+0x18], edx
        c.edx = R32(c.eax + 0x8u);  // 0046B68A mov edx, [eax+0x08]
        LoadSS(c, 0, R32(c.esp + 0x18u));  // 0046B68D movss xmm0, dword ptr [esp+0x18]
        Push(c, 0x0u);  // 0046B693 push 0x00
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0046B695 movss [esp+0x28], xmm0
        W32(c.esp + 0x20u, c.ecx);  // 0046B69B mov [esp+0x20], ecx
        LoadSS(c, 0, R32(c.esp + 0x20u));  // 0046B69F movss xmm0, dword ptr [esp+0x20]
        Push(c, 0x3DCCCCCDu);  // 0046B6A5 push 0x3DCCCCCD
        c.eax = c.esp + 0x2Cu;  // 0046B6AA lea eax, [esp+0x2C]
        W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0046B6AE movss [esp+0x30], xmm0
        W32(c.esp + 0x28u, c.edx);  // 0046B6B4 mov [esp+0x28], edx
        LoadSS(c, 0, R32(c.esp + 0x28u));  // 0046B6B8 movss xmm0, dword ptr [esp+0x28]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EC28u);  // 0046B6BE subss xmm0, [0x0083EC28]
        Push(c, c.eax);  // 0046B6C6 push eax
        Push(c, c.esi);  // 0046B6C7 push esi
        W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0046B6C8 movss [esp+0x3C], xmm0
        CallAt(c, R32(0x922794u), 0x0046B6D4);  // 0046B6CE call [0x00922794]
        Push(c, c.esi);  // 0046B6D4 push esi
        CallAt(c, R32(0x922570u), 0x0046B6DB);  // 0046B6D5 call [0x00922570]
        c.esp = c.esp + 0x20u;  // 0046B6DB add esp, 0x20
    }
    c.ecx = R32(c.esp + 0x30u);  // 0046B6DE mov ecx, [esp+0x30]
    c.esi = Pop(c);  // 0046B6E2 pop esi
    c.ebx = Pop(c);  // 0046B6E3 pop ebx
    W32(c.fs_base, c.ecx);  // 0046B6E4 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x34u;  // 0046B6EB add esp, 0x34
    return Ret(c);  // 0046B6EE ret
}

// BroLvl_oran_ManualTargetSetup (0046B740): 0x9221A4 on the level object (0x921D04) with 0x1BDC5C5B; two entities found by name under the key 0xD786B4C (0x9221C4) and the first's manual_target field set to the second (ScrField_manual_target); in an SEH frame
void BroLvl_oran_ManualTargetSetup(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0046B740 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0046B746 push 0xFFFFFFFF
    Push(c, 0x33F56Bu);  // 0046B748 push 0x33F56B
    Push(c, c.eax);  // 0046B74D push eax
    c.eax = R32(0x921D04u);  // 0046B74E mov eax, [0x00921D04]
    W32(c.fs_base, c.esp);  // 0046B753 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0046B75A sub esp, 0x0C
    ua = c.eax;
    Push(c, c.esi);  // 0046B75F push esi
    Push(c, c.edi);  // 0046B760 push edi
    if (ua != 0) {  // 0046B761 jz 0x0046B768
        c.eax = c.eax + 0x4u;  // 0046B763 add eax, 0x04
        goto loc_0046B76A;  // 0046B766 jmp 0x0046B76A
    }
    c.eax = 0u;  // 0046B768 xor eax, eax
loc_0046B76A:
    c.eax = R32(c.eax);  // 0046B76A mov eax, [eax]
    Push(c, 0x1BDC5C5Bu);  // 0046B76C push 0x1BDC5C5B
    Push(c, c.eax);  // 0046B771 push eax
    CallAt(c, R32(0x9221A4u), 0x0046B778);  // 0046B772 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 0046B778 add esp, 0x08
    c.eax = c.esp + 0x8u;  // 0046B77B lea eax, [esp+0x08]
    Push(c, c.eax);  // 0046B77F push eax
    c.ecx = c.esp + 0x28u;  // 0046B780 lea ecx, [esp+0x28]
    CallAt(c, 0x00119E50, 0x0046B789);  // 0046B784 call 0x00119E50
    Push(c, 0x0u);  // 0046B789 push 0x00
    Push(c, 0x0u);  // 0046B78B push 0x00
    Push(c, 0x0u);  // 0046B78D push 0x00
    Push(c, 0xD786B4Cu);  // 0046B78F push 0xD786B4C
    Push(c, c.eax);  // 0046B794 push eax
    W32(c.esp + 0x30u, 0x0u);  // 0046B795 mov dword ptr [esp+0x30], 0x00
    CallAt(c, R32(0x9221C4u), 0x0046B7A3);  // 0046B79D call [0x009221C4]
    c.esi = c.eax;  // 0046B7A3 mov esi, eax
    c.esp = c.esp + 0x14u;  // 0046B7A5 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 0046B7A8 lea ecx, [esp+0x08]
    W32(c.esp + 0xCu, c.esi);  // 0046B7AC mov [esp+0x0C], esi
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 0046B7B0 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0046B7BD);  // 0046B7B8 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0046B7BD lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0046B7C1 push ecx
    c.ecx = c.esp + 0x10u;  // 0046B7C2 lea ecx, [esp+0x10]
    CallAt(c, 0x00119E50, 0x0046B7CB);  // 0046B7C6 call 0x00119E50
    Push(c, 0x0u);  // 0046B7CB push 0x00
    Push(c, 0x0u);  // 0046B7CD push 0x00
    Push(c, 0x0u);  // 0046B7CF push 0x00
    Push(c, 0xD786B4Cu);  // 0046B7D1 push 0xD786B4C
    Push(c, c.eax);  // 0046B7D6 push eax
    W32(c.esp + 0x30u, 0x1u);  // 0046B7D7 mov dword ptr [esp+0x30], 0x01
    CallAt(c, R32(0x9221C4u), 0x0046B7E5);  // 0046B7DF call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0046B7E5 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0046B7E8 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 0046B7EC mov edi, eax
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 0046B7EE mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0046B7FB);  // 0046B7F6 call 0x0011D640
    Push(c, c.ecx);  // 0046B7FB push ecx
    c.eax = c.esp;  // 0046B7FC mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0046B7FE mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 0046B802 mov [eax], esi
    CallAt(c, 0x00195E70, 0x0046B809);  // 0046B804 call 0x00195E70
    c.ecx = R32(c.esp + 0x18u);  // 0046B809 mov ecx, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 0046B80D add esp, 0x04
    W32(c.eax, c.edi);  // 0046B810 mov [eax], edi
    c.edi = Pop(c);  // 0046B812 pop edi
    W32(c.fs_base, c.ecx);  // 0046B813 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0046B81A pop esi
    c.esp = c.esp + 0x18u;  // 0046B81B add esp, 0x18
    return Ret(c);  // 0046B81E ret
}

// BroLvl_oran_CallOnFlakvierlings (0046B820): the entities named flakvierling_0 and flakvierling_1 passed in turn to Mission_NamedEntCall12FF00
void BroLvl_oran_CallOnFlakvierlings(X86Context& c) {
    Push(c, c.ecx);  // 0046B820 push ecx
    Push(c, c.ecx);  // 0046B821 push ecx
    c.ecx = c.esp;  // 0046B822 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 0046B824 mov [esp+0x04], esp
    Push(c, 0x7F90CCu);  // 0046B828 push 0x7F90CC
    CallAt(c, 0x0011EB50, 0x0046B832);  // 0046B82D call 0x0011EB50
    c.eax = c.esp + 0x4u;  // 0046B832 lea eax, [esp+0x04]
    Push(c, c.eax);  // 0046B836 push eax
    CallAt(c, 0x00136C00, 0x0046B83C);  // 0046B837 call 0x00136C00
    c.ecx = R32(c.eax);  // 0046B83C mov ecx, [eax]
    c.xmm[0].f[0] = float(int32_t(R32(0x8C6238u)));  // 0046B83E cvtsi2ss xmm0, [0x008C6238]
    W32(c.esp + 0x8u, c.ecx);  // 0046B846 mov [esp+0x08], ecx
    LoadSS(c, 1, R32(c.esp + 0x8u));  // 0046B84A movss xmm1, dword ptr [esp+0x08]
    c.esp = c.esp + 0x8u;  // 0046B850 add esp, 0x08
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 0046B856 jbe 0x0046B85F
        c.eax = 0x1u;  // 0046B858 mov eax, 0x01
        goto loc_0046B861;  // 0046B85D jmp 0x0046B861
    }
    c.eax = 0u;  // 0046B85F xor eax, eax
loc_0046B861:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0046B861 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0046B86C lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0046B8CC;  // 0046B870 jnp 0x0046B8CC
    Push(c, c.ecx);  // 0046B872 push ecx
    c.ecx = c.esp;  // 0046B873 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 0046B875 mov [esp+0x04], esp
    Push(c, 0x7F8CB8u);  // 0046B879 push 0x7F8CB8
    CallAt(c, 0x0011EB50, 0x0046B883);  // 0046B87E call 0x0011EB50
    c.edx = c.esp + 0x4u;  // 0046B883 lea edx, [esp+0x04]
    Push(c, c.edx);  // 0046B887 push edx
    CallAt(c, 0x00136C00, 0x0046B88D);  // 0046B888 call 0x00136C00
    c.eax = R32(c.eax);  // 0046B88D mov eax, [eax]
    c.xmm[0].f[0] = float(int32_t(R32(0x8C6238u)));  // 0046B88F cvtsi2ss xmm0, [0x008C6238]
    W32(c.esp + 0x8u, c.eax);  // 0046B897 mov [esp+0x08], eax
    LoadSS(c, 1, R32(c.esp + 0x8u));  // 0046B89B movss xmm1, dword ptr [esp+0x08]
    c.esp = c.esp + 0x8u;  // 0046B8A1 add esp, 0x08
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 0046B8A7 jbe 0x0046B8B0
        c.eax = 0x1u;  // 0046B8A9 mov eax, 0x01
        goto loc_0046B8B2;  // 0046B8AE jmp 0x0046B8B2
    }
    c.eax = 0u;  // 0046B8B0 xor eax, eax
loc_0046B8B2:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0046B8B2 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0046B8BD lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0046B8CC;  // 0046B8C1 jnp 0x0046B8CC
    c.eax = R32(c.esp + 0x8u);  // 0046B8C3 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x1u));  // 0046B8C7 mov byte ptr [eax], 0x01
    c.ecx = Pop(c);  // 0046B8CA pop ecx
    return Ret(c);  // 0046B8CB ret
loc_0046B8CC:
    c.eax = R32(c.esp + 0x8u);  // 0046B8CC mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0046B8D0 mov byte ptr [eax], 0x00
    c.ecx = Pop(c);  // 0046B8D3 pop ecx
    return Ret(c);  // 0046B8D4 ret
}

// BroLvl_oran_FindTargetByName (0046B8E0): (ent) the entity's target string (ScrHandle_GetString2AE8) looked up by targetname (0x9221D0); with no target a random one (0x92222C) picked
void BroLvl_oran_FindTargetByName(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0046B8E0 push 0xFFFFFFFF
    Push(c, 0x33F595u);  // 0046B8E2 push 0x33F595
    c.eax = R32(c.fs_base);  // 0046B8E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0046B8ED push eax
    W32(c.fs_base, c.esp);  // 0046B8EE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 0046B8F5 sub esp, 0x1C
    Push(c, c.ebx);  // 0046B8F8 push ebx
    Push(c, c.esi);  // 0046B8F9 push esi
    Push(c, c.edi);  // 0046B8FA push edi
    c.edi = 0u;  // 0046B8FB xor edi, edi
    c.esi = c.esi | 0xFFFFFFFFu;  // 0046B8FD or esi, 0xFFFFFFFF
    W32(c.esp + 0x10u, 0x0u);  // 0046B900 mov dword ptr [esp+0x10], 0x00
    W32(c.esp + 0xCu, c.esi);  // 0046B908 mov [esp+0x0C], esi
    c.esp = c.esp;  // 0046B90C lea esp, [esp]
loc_0046B910:
    if (c.esi == 0xFFFFFFFFu) goto loc_0046B938;  // 0046B913 jz 0x0046B938
    c.eax = c.esp + 0x1Cu;  // 0046B915 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0046B919 push eax
    c.ecx = c.esp + 0x10u;  // 0046B91A lea ecx, [esp+0x10]
    CallAt(c, 0x00119BE0, 0x0046B923);  // 0046B91E call 0x00119BE0
    c.edx = R32(c.esp + 0x10u);  // 0046B923 mov edx, [esp+0x10]
    c.ecx = R32(c.eax);  // 0046B927 mov ecx, [eax]
    c.edx = c.edx | 0x1u;  // 0046B929 or edx, 0x01
    ua = c.ecx;
    W32(c.esp + 0x10u, c.edx);  // 0046B92E mov [esp+0x10], edx
    if (ua == 0) goto loc_0046B938;  // 0046B932 jz 0x0046B938
    SetLow8(c.ebx, 0x1u);  // 0046B934 mov bl, 0x01
    goto loc_0046B93A;  // 0046B936 jmp 0x0046B93A
loc_0046B938:
    SetLow8(c.ebx, 0u);  // 0046B938 xor bl, bl
loc_0046B93A:
    if ((uint32_t(R8(c.esp + 0x10u)) & 0x1u) != 0) {  // 0046B93F jz 0x0046B955
        c.eax = R32(c.esp + 0x10u);  // 0046B941 mov eax, [esp+0x10]
        c.eax = c.eax & 0xFFFFFFFEu;  // 0046B945 and eax, 0xFFFFFFFE
        c.ecx = c.esp + 0x1Cu;  // 0046B948 lea ecx, [esp+0x1C]
        W32(c.esp + 0x10u, c.eax);  // 0046B94C mov [esp+0x10], eax
        CallAt(c, 0x0011D640, 0x0046B955);  // 0046B950 call 0x0011D640
    }
    if ((c.ebx & 0xFF) != 0) {  // 0046B957 jz 0x0046B9C0
        Push(c, 0x82DDA8u);  // 0046B959 push 0x82DDA8
        c.ecx = c.esp + 0x18u;  // 0046B95E lea ecx, [esp+0x18]
        CallAt(c, 0x0011EB50, 0x0046B967);  // 0046B962 call 0x0011EB50
        c.ecx = c.esp + 0x20u;  // 0046B967 lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 0046B96B push ecx
        c.ecx = c.esp + 0x10u;  // 0046B96C lea ecx, [esp+0x10]
        W32(c.esp + 0x34u, 0x0u);  // 0046B970 mov dword ptr [esp+0x34], 0x00
        CallAt(c, 0x00119BE0, 0x0046B97D);  // 0046B978 call 0x00119BE0
        Push(c, 0x0u);  // 0046B97D push 0x00
        Push(c, 0x0u);  // 0046B97F push 0x00
        c.edx = c.esp + 0x1Cu;  // 0046B981 lea edx, [esp+0x1C]
        Push(c, c.edx);  // 0046B985 push edx
        Push(c, c.eax);  // 0046B986 push eax
        W8(c.esp + 0x40u, uint8_t(0x1u));  // 0046B987 mov byte ptr [esp+0x40], 0x01
        CallAt(c, R32(0x9221D0u), 0x0046B992);  // 0046B98C call [0x009221D0]
        c.esi = c.eax;  // 0046B992 mov esi, eax
        c.esp = c.esp + 0x10u;  // 0046B994 add esp, 0x10
        c.ecx = c.esp + 0x20u;  // 0046B997 lea ecx, [esp+0x20]
        W32(c.esp + 0xCu, c.esi);  // 0046B99B mov [esp+0x0C], esi
        W8(c.esp + 0x30u, uint8_t(0x0u));  // 0046B99F mov byte ptr [esp+0x30], 0x00
        CallAt(c, 0x0011D640, 0x0046B9A9);  // 0046B9A4 call 0x0011D640
        c.ecx = c.esp + 0x14u;  // 0046B9A9 lea ecx, [esp+0x14]
        W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 0046B9AD mov dword ptr [esp+0x30], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x0046B9BA);  // 0046B9B5 call 0x0011D640
        c.edi = c.edi + 1u;  // 0046B9BA inc edi
        goto loc_0046B910;  // 0046B9BB jmp 0x0046B910
    }
    c.eax = 0u;  // 0046B9C0 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(0x3u)) ? 1u : 0u);  // 0046B9C5 setl al
    if (c.eax != 0) {  // 0046B9CA jz 0x0046B9E8
        c.eax = R32(c.esp + 0x38u);  // 0046B9CC mov eax, [esp+0x38]
        c.ecx = R32(c.esp + 0x3Cu);  // 0046B9D0 mov ecx, [esp+0x3C]
        c.edi = Pop(c);  // 0046B9D4 pop edi
        c.esi = Pop(c);  // 0046B9D5 pop esi
        W32(c.eax, c.ecx);  // 0046B9D6 mov [eax], ecx
        c.ebx = Pop(c);  // 0046B9D8 pop ebx
        c.ecx = R32(c.esp + 0x1Cu);  // 0046B9D9 mov ecx, [esp+0x1C]
        W32(c.fs_base, c.ecx);  // 0046B9DD mov fs:[0x00000000], ecx
        c.esp = c.esp + 0x28u;  // 0046B9E4 add esp, 0x28
        return Ret(c);  // 0046B9E7 ret
    }
    c.eax = c.edi - 0x1u;  // 0046B9E8 lea eax, [edi-0x01]
    Push(c, c.eax);  // 0046B9EB push eax
    CallAt(c, R32(0x92222Cu), 0x0046B9F2);  // 0046B9EC call [0x0092222C]
    c.esi = R32(c.esp + 0x40u);  // 0046B9F2 mov esi, [esp+0x40]
    c.ecx = 0u;  // 0046B9F6 xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 0046B9F8 add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 0046B9FD setnle cl
    W32(c.esp + 0xCu, c.esi);  // 0046BA00 mov [esp+0x0C], esi
    if (c.ecx == 0) goto loc_0046BA6F;  // 0046BA06 jz 0x0046BA6F
    c.edi = c.eax;  // 0046BA08 mov edi, eax
    c.ebx = 0x2u;  // 0046BA0A mov ebx, 0x02
loc_0046BA10:
    Push(c, 0x82DDA8u);  // 0046BA10 push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 0046BA15 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0046BA1E);  // 0046BA19 call 0x0011EB50
    c.edx = c.esp + 0x24u;  // 0046BA1E lea edx, [esp+0x24]
    Push(c, c.edx);  // 0046BA22 push edx
    c.ecx = c.esp + 0x10u;  // 0046BA23 lea ecx, [esp+0x10]
    W32(c.esp + 0x34u, c.ebx);  // 0046BA27 mov [esp+0x34], ebx
    CallAt(c, 0x00119BE0, 0x0046BA30);  // 0046BA2B call 0x00119BE0
    Push(c, 0x0u);  // 0046BA30 push 0x00
    Push(c, 0x0u);  // 0046BA32 push 0x00
    c.ecx = c.esp + 0x20u;  // 0046BA34 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0046BA38 push ecx
    Push(c, c.eax);  // 0046BA39 push eax
    W8(c.esp + 0x40u, uint8_t(0x3u));  // 0046BA3A mov byte ptr [esp+0x40], 0x03
    CallAt(c, R32(0x9221D0u), 0x0046BA45);  // 0046BA3F call [0x009221D0]
    c.esi = c.eax;  // 0046BA45 mov esi, eax
    c.esp = c.esp + 0x10u;  // 0046BA47 add esp, 0x10
    c.ecx = c.esp + 0x24u;  // 0046BA4A lea ecx, [esp+0x24]
    W32(c.esp + 0xCu, c.esi);  // 0046BA4E mov [esp+0x0C], esi
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 0046BA52 mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x0046BA5B);  // 0046BA56 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 0046BA5B lea ecx, [esp+0x18]
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 0046BA5F mov dword ptr [esp+0x30], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0046BA6C);  // 0046BA67 call 0x0011D640
    c.edi = c.edi - 1u;  // 0046BA6C dec edi
    if (c.edi != 0) goto loc_0046BA10;  // 0046BA6D jnz 0x0046BA10
loc_0046BA6F:
    c.eax = R32(c.esp + 0x38u);  // 0046BA6F mov eax, [esp+0x38]
    c.ecx = R32(c.esp + 0x28u);  // 0046BA73 mov ecx, [esp+0x28]
    c.edi = Pop(c);  // 0046BA77 pop edi
    W32(c.eax, c.esi);  // 0046BA78 mov [eax], esi
    c.esi = Pop(c);  // 0046BA7A pop esi
    c.ebx = Pop(c);  // 0046BA7B pop ebx
    W32(c.fs_base, c.ecx);  // 0046BA7C mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 0046BA83 add esp, 0x28
    return Ret(c);  // 0046BA86 ret
}

// BroLvl_oran_SpitfireLandingGear (0046BE50): (plane) a script_model spawned (0x9222F0) with the model v_spitfire_landing_gear (0x922548), named fakeplane and spitfire (0x922B54, 0x922C44) and linked to the plane (0x922560)
void BroLvl_oran_SpitfireLandingGear(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0046BE50 push 0xFFFFFFFF
    Push(c, 0x33F605u);  // 0046BE52 push 0x33F605
    c.eax = R32(c.fs_base);  // 0046BE57 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0046BE5D push eax
    W32(c.fs_base, c.esp);  // 0046BE5E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 0046BE65 sub esp, 0x18
    Push(c, c.esi);  // 0046BE68 push esi
    Push(c, c.edi);  // 0046BE69 push edi
    Push(c, 0x83AB98u);  // 0046BE6A push 0x83AB98
    c.ecx = c.esp + 0xCu;  // 0046BE6F lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0046BE78);  // 0046BE73 call 0x0011EB50
    LoadSS(c, 0, R32(0x7F918Cu));  // 0046BE78 movss xmm0, dword ptr [0x007F918C]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0046BE80 movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(0x7F9188u));  // 0046BE86 movss xmm0, dword ptr [0x007F9188]
    Push(c, 0x0u);  // 0046BE8E push 0x00
    c.eax = c.esp + 0x18u;  // 0046BE90 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0046BE94 push eax
    c.ecx = c.esp + 0x10u;  // 0046BE95 lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0046BE99 movss [esp+0x20], xmm0
    c.xmm[0] = X86Xmm{};  // 0046BE9F xorps xmm0, xmm0
    Push(c, c.ecx);  // 0046BEA2 push ecx
    W32(c.esp + 0x34u, 0x0u);  // 0046BEA3 mov dword ptr [esp+0x34], 0x00
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0046BEAB movss [esp+0x28], xmm0
    CallAt(c, R32(0x9222F0u), 0x0046BEB7);  // 0046BEB1 call [0x009222F0]
    c.edi = c.edi | 0xFFFFFFFFu;  // 0046BEB7 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0xCu;  // 0046BEBA add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 0046BEBD lea ecx, [esp+0x08]
    c.esi = c.eax;  // 0046BEC1 mov esi, eax
    W32(c.esp + 0x28u, c.edi);  // 0046BEC3 mov [esp+0x28], edi
    CallAt(c, 0x0011D640, 0x0046BECC);  // 0046BEC7 call 0x0011D640
    Push(c, 0x7F9170u);  // 0046BECC push 0x7F9170
    c.ecx = c.esp + 0xCu;  // 0046BED1 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0046BEDA);  // 0046BED5 call 0x0011EB50
    c.edx = R32(0x921D04u);  // 0046BEDA mov edx, [0x00921D04]
    c.eax = R32(c.edx + 0x954u);  // 0046BEE0 mov eax, [edx+0x954]
    Push(c, c.eax);  // 0046BEE6 push eax
    c.eax = c.esp + 0xCu;  // 0046BEE7 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0046BEEB push eax
    Push(c, c.esi);  // 0046BEEC push esi
    W32(c.esp + 0x34u, 0x1u);  // 0046BEED mov dword ptr [esp+0x34], 0x01
    CallAt(c, R32(0x922548u), 0x0046BEFB);  // 0046BEF5 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 0046BEFB add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 0046BEFE lea ecx, [esp+0x08]
    W32(c.esp + 0x28u, c.edi);  // 0046BF02 mov [esp+0x28], edi
    CallAt(c, 0x0011D640, 0x0046BF0B);  // 0046BF06 call 0x0011D640
    Push(c, 0x7F9164u);  // 0046BF0B push 0x7F9164
    c.ecx = c.esp + 0xCu;  // 0046BF10 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0046BF19);  // 0046BF14 call 0x0011EB50
    Push(c, c.ecx);  // 0046BF19 push ecx
    c.edx = c.esp + 0xCu;  // 0046BF1A lea edx, [esp+0x0C]
    c.ecx = c.esp;  // 0046BF1E mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0046BF20 mov [esp+0x14], esp
    Push(c, c.edx);  // 0046BF24 push edx
    W32(c.esp + 0x30u, 0x2u);  // 0046BF25 mov dword ptr [esp+0x30], 0x02
    CallAt(c, 0x0011D5E0, 0x0046BF32);  // 0046BF2D call 0x0011D5E0
    Push(c, c.esi);  // 0046BF32 push esi
    CallAt(c, R32(0x922B54u), 0x0046BF39);  // 0046BF33 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 0046BF39 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 0046BF3C lea ecx, [esp+0x08]
    W32(c.esp + 0x28u, c.edi);  // 0046BF40 mov [esp+0x28], edi
    CallAt(c, 0x0011D640, 0x0046BF49);  // 0046BF44 call 0x0011D640
    Push(c, 0x7F9158u);  // 0046BF49 push 0x7F9158
    c.ecx = c.esp + 0x10u;  // 0046BF4E lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0046BF57);  // 0046BF52 call 0x0011EB50
    Push(c, c.ecx);  // 0046BF57 push ecx
    c.eax = c.esp + 0x10u;  // 0046BF58 lea eax, [esp+0x10]
    c.ecx = c.esp;  // 0046BF5C mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0046BF5E mov [esp+0x14], esp
    Push(c, c.eax);  // 0046BF62 push eax
    W32(c.esp + 0x30u, 0x3u);  // 0046BF63 mov dword ptr [esp+0x30], 0x03
    CallAt(c, 0x0011D5E0, 0x0046BF70);  // 0046BF6B call 0x0011D5E0
    Push(c, c.esi);  // 0046BF70 push esi
    CallAt(c, R32(0x922C44u), 0x0046BF77);  // 0046BF71 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0046BF77 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 0046BF7A lea ecx, [esp+0x0C]
    W32(c.esp + 0x28u, c.edi);  // 0046BF7E mov [esp+0x28], edi
    CallAt(c, 0x0011D640, 0x0046BF87);  // 0046BF82 call 0x0011D640
    Push(c, 0x1u);  // 0046BF87 push 0x01
    Push(c, c.esi);  // 0046BF89 push esi
    CallAt(c, R32(0x922560u), 0x0046BF90);  // 0046BF8A call [0x00922560]
    c.ecx = R32(c.esp + 0x28u);  // 0046BF90 mov ecx, [esp+0x28]
    c.esp = c.esp + 0x8u;  // 0046BF94 add esp, 0x08
    W32(c.fs_base, c.ecx);  // 0046BF97 mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 0046BF9E pop edi
    c.esi = Pop(c);  // 0046BF9F pop esi
    c.esp = c.esp + 0x24u;  // 0046BFA0 add esp, 0x24
    return Ret(c);  // 0046BFA3 ret
}

// BroLvl_oran_StukaSpitFlybys (00471170): the flybys: by a random pick (0x92222C) threads started for the planes Oran_Stuka_1-4 and Spit_By_1 (Scr_StartThread_ent_str_f_PROLOGUE)
void BroLvl_oran_StukaSpitFlybys(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 00471170 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(0x8C6268u)));  // 00471176 mov cl, byte ptr [0x008C6268]
    Push(c, 0xFFFFFFFFu);  // 0047117C push 0xFFFFFFFF
    Push(c, 0x33FCBDu);  // 0047117E push 0x33FCBD
    Push(c, c.eax);  // 00471183 push eax
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x14u)));  // 00471184 mov al, byte ptr [esp+0x14]
    W32(c.fs_base, c.esp);  // 00471188 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 0047118F sub esp, 0x18
    if ((c.eax & 0xFF) == (c.ecx & 0xFF)) {  // 00471194 jnz 0x004712FD
        Push(c, 0x3u);  // 0047119A push 0x03
        CallAt(c, R32(0x92222Cu), 0x004711A2);  // 0047119C call [0x0092222C]
        c.esp = c.esp + 0x4u;  // 004711A2 add esp, 0x04
        ua = c.eax; ub = 0x0u;
        c.eax = c.eax - 0x0u;  // 004711A5 sub eax, 0x00
        if (ua != ub) {  // 004711A8 jz 0x004712AE
            c.eax = c.eax - 1u;  // 004711AE dec eax
            if (c.eax != 0) {  // 004711AF jz 0x0047125C
                c.eax = c.eax - 1u;  // 004711B5 dec eax
                if (c.eax != 0) {  // 004711B6 jz 0x0047120A
                    Push(c, 0x7F9770u);  // 004711B8 push 0x7F9770
                    c.ecx = c.esp + 0x4u;  // 004711BD lea ecx, [esp+0x04]
                    CallAt(c, 0x0011EB50, 0x004711C6);  // 004711C1 call 0x0011EB50
                    c.edx = R32(c.esp + 0x28u);  // 004711C6 mov edx, [esp+0x28]
                    LoadSS(c, 0, R32(0x83EB20u));  // 004711CA movss xmm0, dword ptr [0x0083EB20]
                    c.ecx = c.esp + 0x2Cu;  // 004711D2 lea ecx, [esp+0x2C]
                    Push(c, c.ecx);  // 004711D6 push ecx
                    Push(c, c.eax);  // 004711D7 push eax
                    Push(c, c.ecx);  // 004711D8 push ecx
                    c.eax = c.esp;  // 004711D9 mov eax, esp
                    W32(c.esp + 0x20u, c.esp);  // 004711DB mov [esp+0x20], esp
                    Push(c, 0x46BC10u);  // 004711DF push 0x46BC10
                    Push(c, 0x0u);  // 004711E4 push 0x00
                    Push(c, 0x0u);  // 004711E6 push 0x00
                    Push(c, 0x0u);  // 004711E8 push 0x00
                    Push(c, 0x0u);  // 004711EA push 0x00
                    W32(c.esp + 0x40u, 0x3u);  // 004711EC mov dword ptr [esp+0x40], 0x03
                    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 004711F4 movss [esp+0x4C], xmm0
                    W32(c.eax, c.edx);  // 004711FA mov [eax], edx
                    CallAt(c, 0x0045AC20, 0x00471201);  // 004711FC call 0x0045AC20
                    c.ecx = c.esp + 0x20u;  // 00471201 lea ecx, [esp+0x20]
                    goto loc_0047134A;  // 00471205 jmp 0x0047134A
                }
                Push(c, 0x7F9760u);  // 0047120A push 0x7F9760
                c.ecx = c.esp + 0x8u;  // 0047120F lea ecx, [esp+0x08]
                CallAt(c, 0x0011EB50, 0x00471218);  // 00471213 call 0x0011EB50
                c.edx = R32(c.esp + 0x28u);  // 00471218 mov edx, [esp+0x28]
                LoadSS(c, 0, R32(0x7E5A64u));  // 0047121C movss xmm0, dword ptr [0x007E5A64]
                c.ecx = c.esp + 0x2Cu;  // 00471224 lea ecx, [esp+0x2C]
                Push(c, c.ecx);  // 00471228 push ecx
                Push(c, c.eax);  // 00471229 push eax
                Push(c, c.ecx);  // 0047122A push ecx
                c.eax = c.esp;  // 0047122B mov eax, esp
                W32(c.esp + 0x20u, c.esp);  // 0047122D mov [esp+0x20], esp
                Push(c, 0x46BC10u);  // 00471231 push 0x46BC10
                Push(c, 0x0u);  // 00471236 push 0x00
                Push(c, 0x0u);  // 00471238 push 0x00
                Push(c, 0x0u);  // 0047123A push 0x00
                Push(c, 0x0u);  // 0047123C push 0x00
                W32(c.esp + 0x40u, 0x2u);  // 0047123E mov dword ptr [esp+0x40], 0x02
                W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 00471246 movss [esp+0x4C], xmm0
                W32(c.eax, c.edx);  // 0047124C mov [eax], edx
                CallAt(c, 0x0045AC20, 0x00471253);  // 0047124E call 0x0045AC20
                c.ecx = c.esp + 0x24u;  // 00471253 lea ecx, [esp+0x24]
                goto loc_0047134A;  // 00471257 jmp 0x0047134A
            }
            Push(c, 0x7F9750u);  // 0047125C push 0x7F9750
            c.ecx = c.esp + 0xCu;  // 00471261 lea ecx, [esp+0x0C]
            CallAt(c, 0x0011EB50, 0x0047126A);  // 00471265 call 0x0011EB50
            c.edx = R32(c.esp + 0x28u);  // 0047126A mov edx, [esp+0x28]
            LoadSS(c, 0, R32(0x83EB20u));  // 0047126E movss xmm0, dword ptr [0x0083EB20]
            c.ecx = c.esp + 0x2Cu;  // 00471276 lea ecx, [esp+0x2C]
            Push(c, c.ecx);  // 0047127A push ecx
            Push(c, c.eax);  // 0047127B push eax
            Push(c, c.ecx);  // 0047127C push ecx
            c.eax = c.esp;  // 0047127D mov eax, esp
            W32(c.esp + 0x20u, c.esp);  // 0047127F mov [esp+0x20], esp
            Push(c, 0x46BC10u);  // 00471283 push 0x46BC10
            Push(c, 0x0u);  // 00471288 push 0x00
            Push(c, 0x0u);  // 0047128A push 0x00
            Push(c, 0x0u);  // 0047128C push 0x00
            Push(c, 0x0u);  // 0047128E push 0x00
            W32(c.esp + 0x40u, 0x1u);  // 00471290 mov dword ptr [esp+0x40], 0x01
            W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 00471298 movss [esp+0x4C], xmm0
            W32(c.eax, c.edx);  // 0047129E mov [eax], edx
            CallAt(c, 0x0045AC20, 0x004712A5);  // 004712A0 call 0x0045AC20
            c.ecx = c.esp + 0x28u;  // 004712A5 lea ecx, [esp+0x28]
            goto loc_0047134A;  // 004712A9 jmp 0x0047134A
        }
        Push(c, 0x7F9740u);  // 004712AE push 0x7F9740
        c.ecx = c.esp + 0x10u;  // 004712B3 lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x004712BC);  // 004712B7 call 0x0011EB50
        c.edx = R32(c.esp + 0x28u);  // 004712BC mov edx, [esp+0x28]
        LoadSS(c, 0, R32(0x83F0E8u));  // 004712C0 movss xmm0, dword ptr [0x0083F0E8]
        c.ecx = c.esp + 0x2Cu;  // 004712C8 lea ecx, [esp+0x2C]
        Push(c, c.ecx);  // 004712CC push ecx
        Push(c, c.eax);  // 004712CD push eax
        Push(c, c.ecx);  // 004712CE push ecx
        c.eax = c.esp;  // 004712CF mov eax, esp
        W32(c.esp + 0x20u, c.esp);  // 004712D1 mov [esp+0x20], esp
        Push(c, 0x46BC10u);  // 004712D5 push 0x46BC10
        Push(c, 0x0u);  // 004712DA push 0x00
        Push(c, 0x0u);  // 004712DC push 0x00
        Push(c, 0x0u);  // 004712DE push 0x00
        Push(c, 0x0u);  // 004712E0 push 0x00
        W32(c.esp + 0x40u, 0x0u);  // 004712E2 mov dword ptr [esp+0x40], 0x00
        W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 004712EA movss [esp+0x4C], xmm0
        W32(c.eax, c.edx);  // 004712F0 mov [eax], edx
        CallAt(c, 0x0045AC20, 0x004712F7);  // 004712F2 call 0x0045AC20
        c.ecx = c.esp + 0x2Cu;  // 004712F7 lea ecx, [esp+0x2C]
        goto loc_0047134A;  // 004712FB jmp 0x0047134A
    }
    Push(c, 0x7F913Cu);  // 004712FD push 0x7F913C
    c.ecx = c.esp + 0x14u;  // 00471302 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0047130B);  // 00471306 call 0x0011EB50
    c.edx = R32(c.esp + 0x28u);  // 0047130B mov edx, [esp+0x28]
    LoadSS(c, 0, R32(0x7BD0C8u));  // 0047130F movss xmm0, dword ptr [0x007BD0C8]
    c.ecx = c.esp + 0x2Cu;  // 00471317 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0047131B push ecx
    Push(c, c.eax);  // 0047131C push eax
    Push(c, c.ecx);  // 0047131D push ecx
    c.eax = c.esp;  // 0047131E mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00471320 mov [esp+0x20], esp
    Push(c, 0x46BC10u);  // 00471324 push 0x46BC10
    Push(c, 0x0u);  // 00471329 push 0x00
    Push(c, 0x0u);  // 0047132B push 0x00
    Push(c, 0x0u);  // 0047132D push 0x00
    Push(c, 0x0u);  // 0047132F push 0x00
    W32(c.esp + 0x40u, 0x4u);  // 00471331 mov dword ptr [esp+0x40], 0x04
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 00471339 movss [esp+0x4C], xmm0
    W32(c.eax, c.edx);  // 0047133F mov [eax], edx
    CallAt(c, 0x0045AC20, 0x00471346);  // 00471341 call 0x0045AC20
    c.ecx = c.esp + 0x30u;  // 00471346 lea ecx, [esp+0x30]
loc_0047134A:
    c.esp = c.esp + 0x20u;  // 0047134A add esp, 0x20
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 0047134D mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0047135A);  // 00471355 call 0x0011D640
    c.ecx = R32(c.esp + 0x18u);  // 0047135A mov ecx, [esp+0x18]
    W32(c.fs_base, c.ecx);  // 0047135E mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x24u;  // 00471365 add esp, 0x24
    return Ret(c);  // 00471368 ret
}

// BroLvl_oran_Event2GateExplode (00471CF0): event 2's gate: event2_gate_left and event2_gate_right found (0x9221C4), the fx Halftrack_Fence and fence_explode played (0x9221DC), an earthquake at the gate (0x922B20, 0x922444) and both gates moved (0x9227A8)
void BroLvl_oran_Event2GateExplode(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00471CF0 push 0xFFFFFFFF
    Push(c, 0x33FDA9u);  // 00471CF2 push 0x33FDA9
    c.eax = R32(c.fs_base);  // 00471CF7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00471CFD push eax
    W32(c.fs_base, c.esp);  // 00471CFE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 00471D05 sub esp, 0x28
    Push(c, c.ebx);  // 00471D08 push ebx
    Push(c, c.esi);  // 00471D09 push esi
    Push(c, c.edi);  // 00471D0A push edi
    Push(c, 0x7F98ACu);  // 00471D0B push 0x7F98AC
    c.ecx = c.esp + 0x10u;  // 00471D10 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00471D19);  // 00471D14 call 0x0011EB50
    Push(c, 0x0u);  // 00471D19 push 0x00
    Push(c, 0x0u);  // 00471D1B push 0x00
    Push(c, 0x0u);  // 00471D1D push 0x00
    c.eax = c.esp + 0x18u;  // 00471D1F lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 00471D23 push 0xD786B4C
    Push(c, c.eax);  // 00471D28 push eax
    W32(c.esp + 0x50u, 0x0u);  // 00471D29 mov dword ptr [esp+0x50], 0x00
    CallAt(c, R32(0x9221C4u), 0x00471D37);  // 00471D31 call [0x009221C4]
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 00471D37 or ebx, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 00471D3A add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00471D3D lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 00471D41 mov esi, eax
    W32(c.esp + 0x3Cu, c.ebx);  // 00471D43 mov [esp+0x3C], ebx
    CallAt(c, 0x0011D640, 0x00471D4C);  // 00471D47 call 0x0011D640
    Push(c, 0x7F9208u);  // 00471D4C push 0x7F9208
    c.ecx = c.esp + 0x10u;  // 00471D51 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00471D5A);  // 00471D55 call 0x0011EB50
    Push(c, 0x0u);  // 00471D5A push 0x00
    Push(c, 0x0u);  // 00471D5C push 0x00
    Push(c, 0x0u);  // 00471D5E push 0x00
    c.ecx = c.esp + 0x18u;  // 00471D60 lea ecx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 00471D64 push 0xD786B4C
    Push(c, c.ecx);  // 00471D69 push ecx
    W32(c.esp + 0x50u, 0x1u);  // 00471D6A mov dword ptr [esp+0x50], 0x01
    CallAt(c, R32(0x9221C4u), 0x00471D78);  // 00471D72 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00471D78 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00471D7B lea ecx, [esp+0x0C]
    c.edi = c.eax;  // 00471D7F mov edi, eax
    W32(c.esp + 0x3Cu, c.ebx);  // 00471D81 mov [esp+0x3C], ebx
    CallAt(c, 0x0011D640, 0x00471D8A);  // 00471D85 call 0x0011D640
    Push(c, 0x7F989Cu);  // 00471D8A push 0x7F989C
    c.ecx = c.esp + 0x10u;  // 00471D8F lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00471D98);  // 00471D93 call 0x0011EB50
    c.eax = R32(0x921D1Cu);  // 00471D98 mov eax, [0x00921D1C]
    Push(c, 0x0u);  // 00471D9D push 0x00
    Push(c, 0x0u);  // 00471D9F push 0x00
    Push(c, 0x0u);  // 00471DA1 push 0x00
    c.edx = c.esp + 0x18u;  // 00471DA3 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00471DA7 push edx
    Push(c, c.eax);  // 00471DA8 push eax
    W32(c.esp + 0x50u, 0x2u);  // 00471DA9 mov dword ptr [esp+0x50], 0x02
    CallAt(c, R32(0x9221DCu), 0x00471DB7);  // 00471DB1 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00471DB7 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00471DBA lea ecx, [esp+0x0C]
    W32(c.esp + 0x3Cu, c.ebx);  // 00471DBE mov [esp+0x3C], ebx
    CallAt(c, 0x0011D640, 0x00471DC7);  // 00471DC2 call 0x0011D640
    Push(c, 0x7F988Cu);  // 00471DC7 push 0x7F988C
    c.ecx = c.esp + 0x10u;  // 00471DCC lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00471DD5);  // 00471DD0 call 0x0011EB50
    Push(c, 0x0u);  // 00471DD5 push 0x00
    Push(c, 0x0u);  // 00471DD7 push 0x00
    Push(c, 0x0u);  // 00471DD9 push 0x00
    c.ecx = c.esp + 0x18u;  // 00471DDB lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00471DDF push ecx
    Push(c, c.esi);  // 00471DE0 push esi
    W32(c.esp + 0x50u, 0x3u);  // 00471DE1 mov dword ptr [esp+0x50], 0x03
    CallAt(c, R32(0x9221DCu), 0x00471DEF);  // 00471DE9 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00471DEF add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00471DF2 lea ecx, [esp+0x0C]
    W32(c.esp + 0x3Cu, c.ebx);  // 00471DF6 mov [esp+0x3C], ebx
    CallAt(c, 0x0011D640, 0x00471DFF);  // 00471DFA call 0x0011D640
    c.edx = R32(0x921D1Cu);  // 00471DFF mov edx, [0x00921D1C]
    Push(c, c.edx);  // 00471E05 push edx
    c.eax = c.esp + 0x2Cu;  // 00471E06 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 00471E0A push eax
    CallAt(c, R32(0x922B20u), 0x00471E11);  // 00471E0B call [0x00922B20]
    c.ecx = R32(c.eax);  // 00471E11 mov ecx, [eax]
    W32(c.esp + 0x18u, c.ecx);  // 00471E13 mov [esp+0x18], ecx
    c.edx = R32(c.eax + 0x4u);  // 00471E17 mov edx, [eax+0x04]
    W32(c.esp + 0x1Cu, c.edx);  // 00471E1A mov [esp+0x1C], edx
    c.eax = R32(c.eax + 0x8u);  // 00471E1E mov eax, [eax+0x08]
    Push(c, 0x44000000u);  // 00471E21 push 0x44000000
    c.ecx = c.esp + 0x1Cu;  // 00471E26 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00471E2A push ecx
    Push(c, 0x3F000000u);  // 00471E2B push 0x3F000000
    Push(c, 0x3F800000u);  // 00471E30 push 0x3F800000
    W32(c.esp + 0x30u, c.eax);  // 00471E35 mov [esp+0x30], eax
    CallAt(c, R32(0x922444u), 0x00471E3F);  // 00471E39 call [0x00922444]
    CallAt(c, 0x0046CC60, 0x00471E44);  // 00471E3F call 0x0046CC60
    c.xmm[0] = X86Xmm{};  // 00471E44 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EF28u));  // 00471E47 movss xmm1, dword ptr [0x0083EF28]
    Push(c, 0x0u);  // 00471E4F push 0x00
    Push(c, 0x3F000000u);  // 00471E51 push 0x3F000000
    Push(c, 0x3F800000u);  // 00471E56 push 0x3F800000
    c.edx = c.esp + 0x34u;  // 00471E5B lea edx, [esp+0x34]
    Push(c, c.edx);  // 00471E5F push edx
    Push(c, c.esi);  // 00471E60 push esi
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00471E61 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[1].u[0]);  // 00471E67 movss [esp+0x40], xmm1
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00471E6D movss [esp+0x44], xmm0
    CallAt(c, R32(0x9227A8u), 0x00471E79);  // 00471E73 call [0x009227A8]
    c.xmm[0] = X86Xmm{};  // 00471E79 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x7F9888u));  // 00471E7C movss xmm1, dword ptr [0x007F9888]
    Push(c, 0x0u);  // 00471E84 push 0x00
    Push(c, 0x3F000000u);  // 00471E86 push 0x3F000000
    Push(c, 0x3F800000u);  // 00471E8B push 0x3F800000
    c.eax = c.esp + 0x54u;  // 00471E90 lea eax, [esp+0x54]
    Push(c, c.eax);  // 00471E94 push eax
    Push(c, c.edi);  // 00471E95 push edi
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 00471E96 movss [esp+0x5C], xmm0
    W32(c.esp + 0x60u, c.xmm[1].u[0]);  // 00471E9C movss [esp+0x60], xmm1
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 00471EA2 movss [esp+0x64], xmm0
    CallAt(c, R32(0x9227A8u), 0x00471EAE);  // 00471EA8 call [0x009227A8]
    c.ecx = R32(c.esp + 0x74u);  // 00471EAE mov ecx, [esp+0x74]
    c.esp = c.esp + 0x40u;  // 00471EB2 add esp, 0x40
    c.edi = Pop(c);  // 00471EB5 pop edi
    c.esi = Pop(c);  // 00471EB6 pop esi
    c.ebx = Pop(c);  // 00471EB7 pop ebx
    W32(c.fs_base, c.ecx);  // 00471EB8 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x34u;  // 00471EBF add esp, 0x34
    return Ret(c);  // 00471EC2 ret
}

// BroLvl_oran_DeleteGarbage (00472CA0): the entities named "garbage" read (Scr_GetArgStrings) and each deleted (0x922540), then the array freed
void BroLvl_oran_DeleteGarbage(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00472CA0 push 0xFFFFFFFF
    Push(c, 0x33FE41u);  // 00472CA2 push 0x33FE41
    c.eax = R32(c.fs_base);  // 00472CA7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00472CAD push eax
    W32(c.fs_base, c.esp);  // 00472CAE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 00472CB5 sub esp, 0x10
    Push(c, c.ebx);  // 00472CB8 push ebx
    c.ebx = 0u;  // 00472CB9 xor ebx, ebx
    Push(c, c.esi);  // 00472CBB push esi
    W32(c.esp + 0xCu, c.ebx);  // 00472CBC mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 00472CC0 mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 00472CC4 mov [esp+0x14], ebx
    Push(c, 0x7F8AD4u);  // 00472CC8 push 0x7F8AD4
    c.ecx = c.esp + 0xCu;  // 00472CCD lea ecx, [esp+0x0C]
    W32(c.esp + 0x24u, c.ebx);  // 00472CD1 mov [esp+0x24], ebx
    CallAt(c, 0x0011EB50, 0x00472CDA);  // 00472CD5 call 0x0011EB50
    Push(c, c.ebx);  // 00472CDA push ebx
    c.ecx = c.esp + 0x10u;  // 00472CDB lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00472CDF push ecx
    c.eax = 0xD786B4Cu;  // 00472CE0 mov eax, 0xD786B4C
    Push(c, c.eax);  // 00472CE5 push eax
    c.edx = c.esp + 0x14u;  // 00472CE6 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00472CEA push edx
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 00472CEB mov byte ptr [esp+0x30], 0x01
    CallAt(c, 0x0011F5D0, 0x00472CF5);  // 00472CF0 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00472CF5 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 00472CF8 lea ecx, [esp+0x08]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 00472CFC mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x00472D05);  // 00472D00 call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 00472D05 mov ecx, [esp+0x14]
    c.eax = 0u;  // 00472D09 xor eax, eax
    c.esi = 0u;  // 00472D0B xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 00472D0F setnle al
    if (c.eax == c.ebx) goto loc_00472D57;  // 00472D14 jz 0x00472D57
loc_00472D16:
    if (c.esi < c.ecx) {  // 00472D18 jnb 0x00472D23
        c.eax = R32(c.esp + 0xCu);  // 00472D1A mov eax, [esp+0x0C]
        c.eax = c.eax + c.esi * 4;  // 00472D1E lea eax, [eax+esi*4]
        goto loc_00472D3B;  // 00472D21 jmp 0x00472D3B
    }
    c.eax = c.esi + 0x1u;  // 00472D23 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 00472D26 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 00472D29 push ecx
    Push(c, c.eax);  // 00472D2A push eax
    c.ecx = c.esp + 0x14u;  // 00472D2B lea ecx, [esp+0x14]
    CallAt(c, 0x00015A90, 0x00472D34);  // 00472D2F call 0x00015A90
    c.edx = R32(c.esp + 0xCu);  // 00472D34 mov edx, [esp+0x0C]
    c.eax = c.edx + c.esi * 4;  // 00472D38 lea eax, [edx+esi*4]
loc_00472D3B:
    c.eax = R32(c.eax);  // 00472D3B mov eax, [eax]
    Push(c, c.eax);  // 00472D3D push eax
    CallAt(c, R32(0x922540u), 0x00472D44);  // 00472D3E call [0x00922540]
    c.ecx = R32(c.esp + 0x18u);  // 00472D44 mov ecx, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 00472D48 add esp, 0x04
    c.esi = c.esi + 1u;  // 00472D4B inc esi
    c.eax = 0u;  // 00472D4C xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 00472D50 setl al
    if (c.eax != c.ebx) goto loc_00472D16;  // 00472D55 jnz 0x00472D16
loc_00472D57:
    c.eax = R32(c.esp + 0xCu);  // 00472D57 mov eax, [esp+0x0C]
    c.esi = Pop(c);  // 00472D5B pop esi
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 00472D5E mov dword ptr [esp+0x1C], 0xFFFFFFFF
    c.ebx = Pop(c);  // 00472D66 pop ebx
    if (ua != ub) {  // 00472D67 jz 0x00472D72
        Push(c, c.eax);  // 00472D69 push eax
        CallAt(c, 0x002F5E10, 0x00472D6F);  // 00472D6A call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00472D6F add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x10u);  // 00472D72 mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 00472D76 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 00472D7D add esp, 0x1C
    return Ret(c);  // 00472D80 ret
}

// BroLvl_oran_RunWithOneEntryArray (00473870): a one-entry array made (DynArray_Resize) holding the argument, copied (PtrVector_Assign_PROLOGUE_45C270) and passed to Array_SetFlag1, then freed; in an SEH frame
void BroLvl_oran_RunWithOneEntryArray(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00473870 push 0xFFFFFFFF
    Push(c, 0x33FF1Cu);  // 00473872 push 0x33FF1C
    c.eax = R32(c.fs_base);  // 00473877 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0047387D push eax
    W32(c.fs_base, c.esp);  // 0047387E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00473885 sub esp, 0x0C
    Push(c, c.esi);  // 00473888 push esi
    c.esi = 0u;  // 00473889 xor esi, esi
    Push(c, c.edi);  // 0047388B push edi
    W32(c.esp + 0x8u, c.esi);  // 0047388C mov [esp+0x08], esi
    W32(c.esp + 0xCu, c.esi);  // 00473890 mov [esp+0x0C], esi
    W32(c.esp + 0x10u, c.esi);  // 00473894 mov [esp+0x10], esi
    Push(c, 0x4u);  // 00473898 push 0x04
    Push(c, 0x1u);  // 0047389A push 0x01
    c.ecx = c.esp + 0x10u;  // 0047389C lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, c.esi);  // 004738A0 mov [esp+0x24], esi
    CallAt(c, 0x00015A90, 0x004738A9);  // 004738A4 call 0x00015A90
    c.eax = R32(c.esp + 0x24u);  // 004738A9 mov eax, [esp+0x24]
    c.edi = R32(c.esp + 0x8u);  // 004738AD mov edi, [esp+0x08]
    c.esp = c.esp - 0xCu;  // 004738B1 sub esp, 0x0C
    c.ecx = c.esp;  // 004738B4 mov ecx, esp
    W32(c.edi, c.eax);  // 004738B6 mov [edi], eax
    c.edx = c.esp + 0x14u;  // 004738B8 lea edx, [esp+0x14]
    W32(c.esp + 0x30u, c.esp);  // 004738BC mov [esp+0x30], esp
    Push(c, c.edx);  // 004738C0 push edx
    W32(c.ecx, c.esi);  // 004738C1 mov [ecx], esi
    W32(c.ecx + 0x4u, c.esi);  // 004738C3 mov [ecx+0x04], esi
    W32(c.ecx + 0x8u, c.esi);  // 004738C6 mov [ecx+0x08], esi
    CallAt(c, 0x0045C270, 0x004738CE);  // 004738C9 call 0x0045C270
    CallAt(c, 0x00135590, 0x004738D3);  // 004738CE call 0x00135590
    Push(c, c.edi);  // 004738D3 push edi
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 004738D4 mov dword ptr [esp+0x2C], 0xFFFFFFFF
    CallAt(c, 0x002F5E10, 0x004738E1);  // 004738DC call 0x002F5E10
    c.ecx = R32(c.esp + 0x24u);  // 004738E1 mov ecx, [esp+0x24]
    c.esp = c.esp + 0x10u;  // 004738E5 add esp, 0x10
    c.edi = Pop(c);  // 004738E8 pop edi
    W32(c.fs_base, c.ecx);  // 004738E9 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004738F0 pop esi
    c.esp = c.esp + 0x18u;  // 004738F1 add esp, 0x18
    return Ret(c);  // 004738F4 ret
}

// BroLvl_oran_ApplyField02D62A20Args (00474980): for each argument entity with the field 0x02D62A20 defined, its value passed to 0x922520 and 0x922518
void BroLvl_oran_ApplyField02D62A20Args(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00474980 push 0xFFFFFFFF
    Push(c, 0x340072u);  // 00474982 push 0x340072
    c.eax = R32(c.fs_base);  // 00474987 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0047498D push eax
    W32(c.fs_base, c.esp);  // 0047498E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 00474995 sub esp, 0x14
    Push(c, c.ebx);  // 00474998 push ebx
    Push(c, c.ebp);  // 00474999 push ebp
    Push(c, c.esi);  // 0047499A push esi
    Push(c, c.edi);  // 0047499B push edi
    c.ebx = 0u;  // 0047499C xor ebx, ebx
    W32(c.esp + 0x2Cu, c.ebx);  // 0047499E mov [esp+0x2C], ebx
    W32(c.esp + 0x18u, c.ebx);  // 004749A2 mov [esp+0x18], ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 004749A6 mov [esp+0x1C], ebx
    W32(c.esp + 0x20u, c.ebx);  // 004749AA mov [esp+0x20], ebx
    c.ecx = R32(c.esp + 0x38u);  // 004749AE mov ecx, [esp+0x38]
    Push(c, c.ebx);  // 004749B2 push ebx
    c.eax = c.esp + 0x1Cu;  // 004749B3 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 004749B7 push eax
    Push(c, c.ecx);  // 004749B8 push ecx
    c.edx = c.esp + 0x40u;  // 004749B9 lea edx, [esp+0x40]
    Push(c, c.edx);  // 004749BD push edx
    W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 004749BE mov byte ptr [esp+0x3C], 0x01
    CallAt(c, 0x0011F5D0, 0x004749C8);  // 004749C3 call 0x0011F5D0
    c.ecx = R32(c.esp + 0x30u);  // 004749C8 mov ecx, [esp+0x30]
    c.eax = 0u;  // 004749CC xor eax, eax
    c.esp = c.esp + 0x10u;  // 004749CE add esp, 0x10
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 004749D3 setnle al
    if (c.eax == c.ebx) goto loc_00474AE9;  // 004749D8 jz 0x00474AE9
    c.edi = 0u;  // 004749DE xor edi, edi
    c.esi = 0x1u;  // 004749E0 mov esi, 0x01
loc_004749E5:
    c.ebp = c.esi - 0x1u;  // 004749E5 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 004749EA jnb 0x004749F4
        c.eax = R32(c.esp + 0x18u);  // 004749EC mov eax, [esp+0x18]
        c.eax = c.eax + c.edi;  // 004749F0 add eax, edi
        goto loc_00474A09;  // 004749F2 jmp 0x00474A09
    }
    c.ecx = c.esi + 0x3u;  // 004749F4 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 004749F7 push ecx
    Push(c, c.esi);  // 004749F8 push esi
    c.ecx = c.esp + 0x20u;  // 004749F9 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x00474A02);  // 004749FD call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 00474A02 mov edx, [esp+0x18]
    c.eax = c.edi + c.edx * 1;  // 00474A06 lea eax, [edi+edx*1]
loc_00474A09:
    c.eax = R32(c.eax);  // 00474A09 mov eax, [eax]
    Push(c, c.ecx);  // 00474A0B push ecx
    c.ecx = c.esp;  // 00474A0C mov ecx, esp
    W32(c.ecx, c.eax);  // 00474A0E mov [ecx], eax
    c.ecx = c.esp + 0x17u;  // 00474A10 lea ecx, [esp+0x17]
    W32(c.esp + 0x18u, c.esp);  // 00474A14 mov [esp+0x18], esp
    Push(c, c.ecx);  // 00474A18 push ecx
    CallAt(c, 0x00191380, 0x00474A1E);  // 00474A19 call 0x00191380
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00474A1E mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 00474A20 add esp, 0x08
    if ((c.ecx & 0xFF) == (c.ebx & 0xFF)) goto loc_00474A9D;  // 00474A25 jz 0x00474A9D
    if (c.ebp < R32(c.esp + 0x20u)) {  // 00474A2B jnb 0x00474A36
        c.edx = R32(c.esp + 0x18u);  // 00474A2D mov edx, [esp+0x18]
        c.eax = c.edi + c.edx * 1;  // 00474A31 lea eax, [edi+edx*1]
        goto loc_00474A4B;  // 00474A34 jmp 0x00474A4B
    }
    c.eax = c.esi + 0x3u;  // 00474A36 lea eax, [esi+0x03]
    Push(c, c.eax);  // 00474A39 push eax
    Push(c, c.esi);  // 00474A3A push esi
    c.ecx = c.esp + 0x20u;  // 00474A3B lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x00474A44);  // 00474A3F call 0x00015A90
    c.ecx = R32(c.esp + 0x18u);  // 00474A44 mov ecx, [esp+0x18]
    c.eax = c.edi + c.ecx * 1;  // 00474A48 lea eax, [edi+ecx*1]
loc_00474A4B:
    c.edx = R32(c.eax);  // 00474A4B mov edx, [eax]
    Push(c, c.ecx);  // 00474A4D push ecx
    c.ecx = c.esp;  // 00474A4E mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00474A50 mov [esp+0x18], esp
    W32(c.ecx, c.edx);  // 00474A54 mov [ecx], edx
    CallAt(c, 0x00191340, 0x00474A5B);  // 00474A56 call 0x00191340
    c.ecx = R32(c.eax);  // 00474A5B mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 00474A5D add esp, 0x04
    if (c.ecx == c.ebx) goto loc_00474A9D;  // 00474A62 jz 0x00474A9D
    if (c.ebp < R32(c.esp + 0x20u)) {  // 00474A68 jnb 0x00474A7C
        c.eax = R32(c.esp + 0x18u);  // 00474A6A mov eax, [esp+0x18]
        c.eax = c.eax + c.edi;  // 00474A6E add eax, edi
        c.eax = R32(c.eax);  // 00474A70 mov eax, [eax]
        Push(c, c.ebx);  // 00474A72 push ebx
        Push(c, c.eax);  // 00474A73 push eax
        CallAt(c, R32(0x922520u), 0x00474A7A);  // 00474A74 call [0x00922520]
        goto loc_00474ACA;  // 00474A7A jmp 0x00474ACA
    }
    c.ecx = c.esi + 0x3u;  // 00474A7C lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00474A7F push ecx
    Push(c, c.esi);  // 00474A80 push esi
    c.ecx = c.esp + 0x20u;  // 00474A81 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x00474A8A);  // 00474A85 call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 00474A8A mov edx, [esp+0x18]
    c.eax = c.edi + c.edx * 1;  // 00474A8E lea eax, [edi+edx*1]
    c.eax = R32(c.eax);  // 00474A91 mov eax, [eax]
    Push(c, c.ebx);  // 00474A93 push ebx
    Push(c, c.eax);  // 00474A94 push eax
    CallAt(c, R32(0x922520u), 0x00474A9B);  // 00474A95 call [0x00922520]
    goto loc_00474ACA;  // 00474A9B jmp 0x00474ACA
loc_00474A9D:
    if (c.ebp < R32(c.esp + 0x20u)) {  // 00474AA1 jnb 0x00474AAB
        c.eax = R32(c.esp + 0x18u);  // 00474AA3 mov eax, [esp+0x18]
        c.eax = c.eax + c.edi;  // 00474AA7 add eax, edi
        goto loc_00474AC0;  // 00474AA9 jmp 0x00474AC0
    }
    c.ecx = c.esi + 0x3u;  // 00474AAB lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00474AAE push ecx
    Push(c, c.esi);  // 00474AAF push esi
    c.ecx = c.esp + 0x20u;  // 00474AB0 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x00474AB9);  // 00474AB4 call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 00474AB9 mov edx, [esp+0x18]
    c.eax = c.edi + c.edx * 1;  // 00474ABD lea eax, [edi+edx*1]
loc_00474AC0:
    c.eax = R32(c.eax);  // 00474AC0 mov eax, [eax]
    Push(c, c.ebx);  // 00474AC2 push ebx
    Push(c, c.eax);  // 00474AC3 push eax
    CallAt(c, R32(0x922518u), 0x00474ACA);  // 00474AC4 call [0x00922518]
loc_00474ACA:
    c.ecx = R32(c.esp + 0x28u);  // 00474ACA mov ecx, [esp+0x28]
    c.esp = c.esp + 0x8u;  // 00474ACE add esp, 0x08
    c.esi = c.esi + 1u;  // 00474AD1 inc esi
    c.edx = 0u;  // 00474AD2 xor edx, edx
    c.eax = c.esi - 0x1u;  // 00474AD4 lea eax, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 00474AD7 add edi, 0x04
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 00474ADC setl dl
    c.eax = c.edx;  // 00474ADF mov eax, edx
    if (c.eax != c.ebx) goto loc_004749E5;  // 00474AE3 jnz 0x004749E5
loc_00474AE9:
    c.eax = R32(c.esp + 0x18u);  // 00474AE9 mov eax, [esp+0x18]
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 00474AEF mov byte ptr [esp+0x2C], bl
    if (ua != ub) {  // 00474AF3 jz 0x00474AFE
        Push(c, c.eax);  // 00474AF5 push eax
        CallAt(c, 0x002F5E10, 0x00474AFB);  // 00474AF6 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00474AFB add esp, 0x04
    }
    c.ecx = c.esp + 0x34u;  // 00474AFE lea ecx, [esp+0x34]
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 00474B02 mov dword ptr [esp+0x2C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00474B0F);  // 00474B0A call 0x0011D640
    c.ecx = R32(c.esp + 0x24u);  // 00474B0F mov ecx, [esp+0x24]
    c.edi = Pop(c);  // 00474B13 pop edi
    c.esi = Pop(c);  // 00474B14 pop esi
    c.ebp = Pop(c);  // 00474B15 pop ebp
    W32(c.fs_base, c.ecx);  // 00474B16 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00474B1D pop ebx
    c.esp = c.esp + 0x20u;  // 00474B1E add esp, 0x20
    return Ret(c);  // 00474B21 ret
}

// BroLvl_oran_SpawnArgEntities (00474E50): the argument entities read (Scr_GetArgStrings), each checked (0x922220) and spawned (0x922210); failed ones deleted (0x922540)
void BroLvl_oran_SpawnArgEntities(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00474E50 push 0xFFFFFFFF
    Push(c, 0x3400B6u);  // 00474E52 push 0x3400B6
    c.eax = R32(c.fs_base);  // 00474E57 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00474E5D push eax
    W32(c.fs_base, c.esp);  // 00474E5E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00474E65 sub esp, 0x0C
    Push(c, c.ebx);  // 00474E68 push ebx
    c.ebx = 0u;  // 00474E69 xor ebx, ebx
    W32(c.esp + 0x18u, c.ebx);  // 00474E6B mov [esp+0x18], ebx
    W32(c.esp + 0x4u, c.ebx);  // 00474E6F mov [esp+0x04], ebx
    W32(c.esp + 0x8u, c.ebx);  // 00474E73 mov [esp+0x08], ebx
    W32(c.esp + 0xCu, c.ebx);  // 00474E77 mov [esp+0x0C], ebx
    c.ecx = R32(c.esp + 0x24u);  // 00474E7B mov ecx, [esp+0x24]
    Push(c, c.ebx);  // 00474E7F push ebx
    c.eax = c.esp + 0x8u;  // 00474E80 lea eax, [esp+0x08]
    Push(c, c.eax);  // 00474E84 push eax
    Push(c, c.ecx);  // 00474E85 push ecx
    c.edx = c.esp + 0x2Cu;  // 00474E86 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 00474E8A push edx
    W8(c.esp + 0x28u, uint8_t(0x1u));  // 00474E8B mov byte ptr [esp+0x28], 0x01
    CallAt(c, 0x0011F5D0, 0x00474E95);  // 00474E90 call 0x0011F5D0
    c.ecx = R32(c.esp + 0x1Cu);  // 00474E95 mov ecx, [esp+0x1C]
    c.eax = 0u;  // 00474E99 xor eax, eax
    c.esp = c.esp + 0x10u;  // 00474E9B add esp, 0x10
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 00474EA0 setnle al
    if (c.eax == c.ebx) goto loc_00474F6A;  // 00474EA5 jz 0x00474F6A
    Push(c, c.ebp);  // 00474EAB push ebp
    Push(c, c.esi);  // 00474EAC push esi
    Push(c, c.edi);  // 00474EAD push edi
    c.edi = 0u;  // 00474EAE xor edi, edi
    c.esi = 0x1u;  // 00474EB0 mov esi, 0x01
loc_00474EB5:
    c.ebp = c.esi - 0x1u;  // 00474EB5 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 00474EBA jnb 0x00474EC4
        c.eax = R32(c.esp + 0x10u);  // 00474EBC mov eax, [esp+0x10]
        c.eax = c.eax + c.edi;  // 00474EC0 add eax, edi
        goto loc_00474ED9;  // 00474EC2 jmp 0x00474ED9
    }
    c.ecx = c.esi + 0x3u;  // 00474EC4 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00474EC7 push ecx
    Push(c, c.esi);  // 00474EC8 push esi
    c.ecx = c.esp + 0x18u;  // 00474EC9 lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x00474ED2);  // 00474ECD call 0x00015A90
    c.edx = R32(c.esp + 0x10u);  // 00474ED2 mov edx, [esp+0x10]
    c.eax = c.edi + c.edx * 1;  // 00474ED6 lea eax, [edi+edx*1]
loc_00474ED9:
    c.eax = R32(c.eax);  // 00474ED9 mov eax, [eax]
    Push(c, c.eax);  // 00474EDB push eax
    CallAt(c, R32(0x922220u), 0x00474EE2);  // 00474EDC call [0x00922220]
    c.esp = c.esp + 0x4u;  // 00474EE2 add esp, 0x04
    if (c.eax == 0) goto loc_00474F1C;  // 00474EE7 jz 0x00474F1C
    if (c.ebp < R32(c.esp + 0x18u)) {  // 00474EED jnb 0x00474EF7
        c.eax = R32(c.esp + 0x10u);  // 00474EEF mov eax, [esp+0x10]
        c.eax = c.eax + c.edi;  // 00474EF3 add eax, edi
        goto loc_00474F0C;  // 00474EF5 jmp 0x00474F0C
    }
    c.ecx = c.esi + 0x3u;  // 00474EF7 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00474EFA push ecx
    Push(c, c.esi);  // 00474EFB push esi
    c.ecx = c.esp + 0x18u;  // 00474EFC lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x00474F05);  // 00474F00 call 0x00015A90
    c.edx = R32(c.esp + 0x10u);  // 00474F05 mov edx, [esp+0x10]
    c.eax = c.edi + c.edx * 1;  // 00474F09 lea eax, [edi+edx*1]
loc_00474F0C:
    c.eax = R32(c.eax);  // 00474F0C mov eax, [eax]
    Push(c, c.eax);  // 00474F0E push eax
    CallAt(c, R32(0x922210u), 0x00474F15);  // 00474F0F call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00474F15 add esp, 0x04
    if (c.eax != 0) goto loc_00474F4B;  // 00474F1A jnz 0x00474F4B
loc_00474F1C:
    if (c.ebp < R32(c.esp + 0x18u)) {  // 00474F20 jnb 0x00474F2A
        c.eax = R32(c.esp + 0x10u);  // 00474F22 mov eax, [esp+0x10]
        c.eax = c.eax + c.edi;  // 00474F26 add eax, edi
        goto loc_00474F3F;  // 00474F28 jmp 0x00474F3F
    }
    c.ecx = c.esi + 0x3u;  // 00474F2A lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00474F2D push ecx
    Push(c, c.esi);  // 00474F2E push esi
    c.ecx = c.esp + 0x18u;  // 00474F2F lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x00474F38);  // 00474F33 call 0x00015A90
    c.edx = R32(c.esp + 0x10u);  // 00474F38 mov edx, [esp+0x10]
    c.eax = c.edi + c.edx * 1;  // 00474F3C lea eax, [edi+edx*1]
loc_00474F3F:
    c.eax = R32(c.eax);  // 00474F3F mov eax, [eax]
    Push(c, c.eax);  // 00474F41 push eax
    CallAt(c, R32(0x922540u), 0x00474F48);  // 00474F42 call [0x00922540]
    c.esp = c.esp + 0x4u;  // 00474F48 add esp, 0x04
loc_00474F4B:
    c.ecx = R32(c.esp + 0x18u);  // 00474F4B mov ecx, [esp+0x18]
    c.esi = c.esi + 1u;  // 00474F4F inc esi
    c.edx = 0u;  // 00474F50 xor edx, edx
    c.eax = c.esi - 0x1u;  // 00474F52 lea eax, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 00474F55 add edi, 0x04
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 00474F5A setl dl
    c.eax = c.edx;  // 00474F5D mov eax, edx
    if (c.eax != c.ebx) goto loc_00474EB5;  // 00474F61 jnz 0x00474EB5
    c.edi = Pop(c);  // 00474F67 pop edi
    c.esi = Pop(c);  // 00474F68 pop esi
    c.ebp = Pop(c);  // 00474F69 pop ebp
loc_00474F6A:
    c.eax = R32(c.esp + 0x4u);  // 00474F6A mov eax, [esp+0x04]
    W8(c.esp + 0x18u, uint8_t((c.ebx & 0xFF)));  // 00474F6E mov byte ptr [esp+0x18], bl
    ua = c.eax; ub = c.ebx;
    c.ebx = Pop(c);  // 00474F74 pop ebx
    if (ua != ub) {  // 00474F75 jz 0x00474F80
        Push(c, c.eax);  // 00474F77 push eax
        CallAt(c, 0x002F5E10, 0x00474F7D);  // 00474F78 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00474F7D add esp, 0x04
    }
    c.ecx = c.esp + 0x1Cu;  // 00474F80 lea ecx, [esp+0x1C]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 00474F84 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00474F91);  // 00474F8C call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 00474F91 mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 00474F95 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x18u;  // 00474F9C add esp, 0x18
    return Ret(c);  // 00474F9F ret
}

// BroLvl_oran_StartFieldThread (00475010): a piece of FUN_00474fa0: when the argument's field (0x11A0D0) is set its value read (0x11D8B0), and a script functor (vtable 0x7F4B00) started on it (0x922928, 0x92216C); in an SEH frame
void BroLvl_oran_StartFieldThread(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 00475010 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00475016 push 0xFFFFFFFF
    Push(c, 0x3400DAu);  // 00475018 push 0x3400DA
    Push(c, c.eax);  // 0047501D push eax
    W32(c.fs_base, c.esp);  // 0047501E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00475025 sub esp, 0x08
    Push(c, c.ebx);  // 00475028 push ebx
    Push(c, c.esi);  // 00475029 push esi
    c.esi = R32(0x922EB4u);  // 0047502A mov esi, [0x00922EB4]
    c.eax = c.esp + 0x8u;  // 00475030 lea eax, [esp+0x08]
    Push(c, c.eax);  // 00475034 push eax
    c.ecx = c.esp + 0x24u;  // 00475035 lea ecx, [esp+0x24]
    CallAt(c, 0x0011A0D0, 0x0047503E);  // 00475039 call 0x0011A0D0
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x8u;  // 00475041 lea ecx, [esp+0x08]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 00475045 setnz bl
    CallAt(c, 0x0011D640, 0x0047504D);  // 00475048 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 0047504F jz 0x00475088
        c.ecx = c.esp + 0x8u;  // 00475051 lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 00475055 push ecx
        c.ecx = c.esp + 0x24u;  // 00475056 lea ecx, [esp+0x24]
        CallAt(c, 0x0011A0D0, 0x0047505F);  // 0047505A call 0x0011A0D0
        Push(c, c.eax);  // 0047505F push eax
        c.edx = c.esp + 0x10u;  // 00475060 lea edx, [esp+0x10]
        Push(c, c.edx);  // 00475064 push edx
        W32(c.esp + 0x20u, 0x0u);  // 00475065 mov dword ptr [esp+0x20], 0x00
        CallAt(c, 0x0011D8B0, 0x00475072);  // 0047506D call 0x0011D8B0
        c.esi = R32(c.eax);  // 00475072 mov esi, [eax]
        c.esp = c.esp + 0x8u;  // 00475074 add esp, 0x08
        c.ecx = c.esp + 0x8u;  // 00475077 lea ecx, [esp+0x08]
        W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0047507B mov dword ptr [esp+0x18], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x00475088);  // 00475083 call 0x0011D640
    }
    Push(c, 0x10u);  // 00475088 push 0x10
    CallAt(c, R32(0x922928u), 0x00475090);  // 0047508A call [0x00922928]
    c.ecx = R32(c.esp + 0x24u);  // 00475090 mov ecx, [esp+0x24]
    c.esp = c.esp + 0x4u;  // 00475094 add esp, 0x04
    if (c.eax != 0) {  // 00475099 jz 0x004750B0
        W32(c.eax, 0x7F4B00u);  // 0047509B mov dword ptr [eax], 0x7F4B00
        W32(c.eax + 0x4u, 0x471060u);  // 004750A1 mov dword ptr [eax+0x04], 0x471060
        W32(c.eax + 0x8u, c.ecx);  // 004750A8 mov [eax+0x08], ecx
        W32(c.eax + 0xCu, c.esi);  // 004750AB mov [eax+0x0C], esi
        goto loc_004750B2;  // 004750AE jmp 0x004750B2
    }
    c.eax = 0u;  // 004750B0 xor eax, eax
loc_004750B2:
    Push(c, 0x0u);  // 004750B2 push 0x00
    Push(c, c.eax);  // 004750B4 push eax
    Push(c, c.ecx);  // 004750B5 push ecx
    Push(c, 0x0u);  // 004750B6 push 0x00
    Push(c, 0x0u);  // 004750B8 push 0x00
    Push(c, 0x0u);  // 004750BA push 0x00
    CallAt(c, R32(0x92216Cu), 0x004750C2);  // 004750BC call [0x0092216C]
    c.ecx = R32(c.esp + 0x28u);  // 004750C2 mov ecx, [esp+0x28]
    c.esp = c.esp + 0x18u;  // 004750C6 add esp, 0x18
    c.esi = Pop(c);  // 004750C9 pop esi
    W32(c.fs_base, c.ecx);  // 004750CA mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004750D1 pop ebx
    c.esp = c.esp + 0x14u;  // 004750D2 add esp, 0x14
    return Ret(c);  // 004750D5 ret
}

// BroLvl_oran_SetupPathEntity (004750E0): from FUN_00474fa0: 0x9221C0 on the argument with 0xE2A210CF and the text at 0x7F9AD4; when its field is not set it is deleted (0x922540), otherwise the field's entities gathered and passed on; in an SEH frame
void BroLvl_oran_SetupPathEntity(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 004750E0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 004750E6 push 0xFFFFFFFF
    Push(c, 0x3400F4u);  // 004750E8 push 0x3400F4
    Push(c, c.eax);  // 004750ED push eax
    W32(c.fs_base, c.esp);  // 004750EE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 004750F5 sub esp, 0x14
    Push(c, c.ebx);  // 004750F8 push ebx
    Push(c, c.ebp);  // 004750F9 push ebp
    Push(c, c.edi);  // 004750FA push edi
    c.eax = c.esp + 0xCu;  // 004750FB lea eax, [esp+0x0C]
    Push(c, 0x7F9AD4u);  // 004750FF push 0x7F9AD4
    Push(c, c.eax);  // 00475104 push eax
    CallAt(c, 0x0011D890, 0x0047510A);  // 00475105 call 0x0011D890
    c.eax = R32(c.eax);  // 0047510A mov eax, [eax]
    c.ebp = R32(c.esp + 0x38u);  // 0047510C mov ebp, [esp+0x38]
    Push(c, c.eax);  // 00475110 push eax
    Push(c, 0xE2A210CFu);  // 00475111 push 0xE2A210CF
    Push(c, c.ebp);  // 00475116 push ebp
    CallAt(c, R32(0x9221C0u), 0x0047511D);  // 00475117 call [0x009221C0]
    c.esp = c.esp + 0x14u;  // 0047511D add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00475120 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00475124 push ecx
    c.ecx = c.esp + 0x34u;  // 00475125 lea ecx, [esp+0x34]
    CallAt(c, 0x0011A0D0, 0x0047512E);  // 00475129 call 0x0011A0D0
    c.ecx = R32(c.eax);  // 0047512E mov ecx, [eax]
    c.edi = 0u;  // 00475130 xor edi, edi
    ua = c.ecx; ub = c.edi;
    c.ecx = c.esp + 0xCu;  // 00475134 lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (ua == ub) ? 1u : 0u);  // 00475138 setz bl
    CallAt(c, 0x0011D640, 0x00475140);  // 0047513B call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 00475142 jz 0x00475160
        Push(c, c.ebp);  // 00475144 push ebp
        CallAt(c, R32(0x922540u), 0x0047514B);  // 00475145 call [0x00922540]
        c.esp = c.esp + 0x4u;  // 0047514B add esp, 0x04
        c.edi = Pop(c);  // 0047514E pop edi
        c.ebp = Pop(c);  // 0047514F pop ebp
        c.ebx = Pop(c);  // 00475150 pop ebx
        c.ecx = R32(c.esp + 0x14u);  // 00475151 mov ecx, [esp+0x14]
        W32(c.fs_base, c.ecx);  // 00475155 mov fs:[0x00000000], ecx
        c.esp = c.esp + 0x20u;  // 0047515C add esp, 0x20
        return Ret(c);  // 0047515F ret
    }
    Push(c, c.esi);  // 00475160 push esi
    W32(c.esp + 0x18u, c.edi);  // 00475161 mov [esp+0x18], edi
    W32(c.esp + 0x1Cu, c.edi);  // 00475165 mov [esp+0x1C], edi
    W32(c.esp + 0x20u, c.edi);  // 00475169 mov [esp+0x20], edi
    c.edx = c.esp + 0x14u;  // 0047516D lea edx, [esp+0x14]
    Push(c, c.edx);  // 00475171 push edx
    c.ecx = c.esp + 0x38u;  // 00475172 lea ecx, [esp+0x38]
    W32(c.esp + 0x30u, c.edi);  // 00475176 mov [esp+0x30], edi
    CallAt(c, 0x0011A0D0, 0x0047517F);  // 0047517A call 0x0011A0D0
    Push(c, c.edi);  // 0047517F push edi
    c.edx = c.esp + 0x1Cu;  // 00475180 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00475184 push edx
    c.ecx = 0x2D36ED4Eu;  // 00475185 mov ecx, 0x2D36ED4E
    Push(c, c.ecx);  // 0047518A push ecx
    Push(c, c.eax);  // 0047518B push eax
    W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 0047518C mov byte ptr [esp+0x3C], 0x01
    CallAt(c, 0x0011F5D0, 0x00475196);  // 00475191 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00475196 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 00475199 lea ecx, [esp+0x14]
    W8(c.esp + 0x2Cu, uint8_t(0x0u));  // 0047519D mov byte ptr [esp+0x2C], 0x00
    CallAt(c, 0x0011D640, 0x004751A7);  // 004751A2 call 0x0011D640
    c.ecx = R32(c.esp + 0x20u);  // 004751A7 mov ecx, [esp+0x20]
    c.eax = 0u;  // 004751AB xor eax, eax
    c.esi = 0u;  // 004751AD xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.edi)) ? 1u : 0u);  // 004751B1 setnle al
    if (c.eax == c.edi) goto loc_004751F9;  // 004751B6 jz 0x004751F9
loc_004751B8:
    if (c.esi < c.ecx) {  // 004751BA jnb 0x004751C5
        c.eax = R32(c.esp + 0x18u);  // 004751BC mov eax, [esp+0x18]
        c.eax = c.eax + c.esi * 4;  // 004751C0 lea eax, [eax+esi*4]
        goto loc_004751DD;  // 004751C3 jmp 0x004751DD
    }
    c.eax = c.esi + 0x1u;  // 004751C5 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 004751C8 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 004751CB push ecx
    Push(c, c.eax);  // 004751CC push eax
    c.ecx = c.esp + 0x20u;  // 004751CD lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x004751D6);  // 004751D1 call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 004751D6 mov edx, [esp+0x18]
    c.eax = c.edx + c.esi * 4;  // 004751DA lea eax, [edx+esi*4]
loc_004751DD:
    c.eax = R32(c.eax);  // 004751DD mov eax, [eax]
    Push(c, c.eax);  // 004751DF push eax
    CallAt(c, R32(0x922540u), 0x004751E6);  // 004751E0 call [0x00922540]
    c.ecx = R32(c.esp + 0x24u);  // 004751E6 mov ecx, [esp+0x24]
    c.esp = c.esp + 0x4u;  // 004751EA add esp, 0x04
    c.esi = c.esi + 1u;  // 004751ED inc esi
    c.eax = 0u;  // 004751EE xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 004751F2 setl al
    if (c.eax != c.edi) goto loc_004751B8;  // 004751F7 jnz 0x004751B8
loc_004751F9:
    Push(c, c.ebp);  // 004751F9 push ebp
    CallAt(c, R32(0x922540u), 0x00475200);  // 004751FA call [0x00922540]
    c.eax = R32(c.esp + 0x1Cu);  // 00475200 mov eax, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 00475204 add esp, 0x04
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 00475209 mov dword ptr [esp+0x2C], 0xFFFFFFFF
    c.esi = Pop(c);  // 00475211 pop esi
    if (ua != ub) {  // 00475212 jz 0x0047521D
        Push(c, c.eax);  // 00475214 push eax
        CallAt(c, 0x002F5E10, 0x0047521A);  // 00475215 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0047521A add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x20u);  // 0047521D mov ecx, [esp+0x20]
    c.edi = Pop(c);  // 00475221 pop edi
    c.ebp = Pop(c);  // 00475222 pop ebp
    c.ebx = Pop(c);  // 00475223 pop ebx
    W32(c.fs_base, c.ecx);  // 00475224 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x20u;  // 0047522B add esp, 0x20
    return Ret(c);  // 0047522E ret
}

// BroLvl_oran_AmbientPlanePaths (00475640): the path nodes targetnamed ambient_plane_path gathered (ScrArray_AppendList) and an entry of the level object's array (+0x9C0) filled for each, with a random flag (0x92222C)
void BroLvl_oran_AmbientPlanePaths(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00475640 push 0xFFFFFFFF
    Push(c, 0x340128u);  // 00475642 push 0x340128
    c.eax = R32(c.fs_base);  // 00475647 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0047564D push eax
    W32(c.fs_base, c.esp);  // 0047564E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 00475655 sub esp, 0x20
    Push(c, c.ebx);  // 00475658 push ebx
    Push(c, c.edi);  // 00475659 push edi
    c.edi = 0u;  // 0047565A xor edi, edi
    W32(c.esp + 0x1Cu, c.edi);  // 0047565C mov [esp+0x1C], edi
    W32(c.esp + 0x20u, c.edi);  // 00475660 mov [esp+0x20], edi
    W32(c.esp + 0x24u, c.edi);  // 00475664 mov [esp+0x24], edi
    Push(c, 0x82DDA8u);  // 00475668 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 0047566D lea ecx, [esp+0x18]
    W32(c.esp + 0x34u, c.edi);  // 00475671 mov [esp+0x34], edi
    CallAt(c, 0x0011EB50, 0x0047567A);  // 00475675 call 0x0011EB50
    c.ebx = 0x1u;  // 0047567A mov ebx, 0x01
    Push(c, 0x7F9AECu);  // 0047567F push 0x7F9AEC
    c.ecx = c.esp + 0x14u;  // 00475684 lea ecx, [esp+0x14]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 00475688 mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011EB50, 0x00475691);  // 0047568C call 0x0011EB50
    c.eax = c.esp + 0x1Cu;  // 00475691 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00475695 push eax
    c.ecx = c.esp + 0x18u;  // 00475696 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0047569A push ecx
    c.edx = c.esp + 0x18u;  // 0047569B lea edx, [esp+0x18]
    Push(c, c.edx);  // 0047569F push edx
    W8(c.esp + 0x3Cu, uint8_t(0x2u));  // 004756A0 mov byte ptr [esp+0x3C], 0x02
    CallAt(c, 0x0011F320, 0x004756AA);  // 004756A5 call 0x0011F320
    c.esp = c.esp + 0xCu;  // 004756AA add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 004756AD lea ecx, [esp+0x10]
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 004756B1 mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x004756BA);  // 004756B5 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 004756BA lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t(0x0u));  // 004756BE mov byte ptr [esp+0x30], 0x00
    CallAt(c, 0x0011D640, 0x004756C8);  // 004756C3 call 0x0011D640
    c.ecx = R32(c.esp + 0x24u);  // 004756C8 mov ecx, [esp+0x24]
    c.eax = 0u;  // 004756CC xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.edi)) ? 1u : 0u);  // 004756D0 setnle al
    if (c.eax == c.edi) goto loc_004757DC;  // 004756D5 jz 0x004757DC
    Push(c, c.ebp);  // 004756DB push ebp
    Push(c, c.esi);  // 004756DC push esi
    c.ebp = 0u;  // 004756DD xor ebp, ebp
    c.esi = c.ebx;  // 004756DF mov esi, ebx
    W32(c.esp + 0x14u, c.edi);  // 004756E1 mov [esp+0x14], edi
    goto loc_004756F0;  // 004756E5 jmp 0x004756F0
loc_004756E7:
    c.edi = R32(c.esp + 0x14u);  // 004756E7 mov edi, [esp+0x14]
    goto loc_004756F0;  // 004756EB jmp 0x004756F0
loc_004756F0:
    c.ebx = c.esi - 0x1u;  // 004756F0 lea ebx, [esi-0x01]
    if (c.ebx < c.ecx) {  // 004756F5 jnb 0x004756FF
        c.eax = R32(c.esp + 0x24u);  // 004756F7 mov eax, [esp+0x24]
        c.edi = c.edi + c.eax;  // 004756FB add edi, eax
        goto loc_00475713;  // 004756FD jmp 0x00475713
    }
    c.ecx = c.esi + 0x3u;  // 004756FF lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00475702 push ecx
    Push(c, c.esi);  // 00475703 push esi
    c.ecx = c.esp + 0x2Cu;  // 00475704 lea ecx, [esp+0x2C]
    CallAt(c, 0x0045C4A0, 0x0047570D);  // 00475708 call 0x0045C4A0
    c.edx = R32(c.esp + 0x24u);  // 0047570D mov edx, [esp+0x24]
    c.edi = c.edi + c.edx;  // 00475711 add edi, edx
loc_00475713:
    W32(c.esp + 0x20u, c.edi);  // 00475713 mov [esp+0x20], edi
    c.edi = R32(0x921D04u);  // 00475717 mov edi, [0x00921D04]
    c.eax = R32(c.edi + 0x9C8u);  // 0047571D mov eax, [edi+0x9C8]
    c.edi = c.edi + 0x9C0u;  // 00475723 add edi, 0x9C0
    if (c.ebx >= c.eax) {  // 0047572B jb 0x00475739
        c.eax = c.esi + 0x3u;  // 0047572D lea eax, [esi+0x03]
        Push(c, c.eax);  // 00475730 push eax
        Push(c, c.esi);  // 00475731 push esi
        c.ecx = c.edi;  // 00475732 mov ecx, edi
        CallAt(c, 0x004B0F70, 0x00475739);  // 00475734 call 0x004B0F70
    }
    c.eax = R32(c.edi);  // 00475739 mov eax, [edi]
    c.ecx = R32(c.esp + 0x20u);  // 0047573B mov ecx, [esp+0x20]
    c.edx = R32(c.ecx);  // 0047573F mov edx, [ecx]
    c.eax = c.eax + c.ebp;  // 00475741 add eax, ebp
    Push(c, 0x2u);  // 00475743 push 0x02
    W32(c.eax, c.edx);  // 00475745 mov [eax], edx
    CallAt(c, R32(0x92222Cu), 0x0047574D);  // 00475747 call [0x0092222C]
    c.edi = R32(0x921D04u);  // 0047574D mov edi, [0x00921D04]
    c.esp = c.esp + 0x4u;  // 00475753 add esp, 0x04
    ua = c.eax;
    c.eax = R32(c.edi + 0x9C8u);  // 00475758 mov eax, [edi+0x9C8]
    W8(c.esp + 0x13u, uint8_t((ua != 0) ? 1u : 0u));  // 0047575E setnz byte ptr [esp+0x13]
    c.edi = c.edi + 0x9C0u;  // 00475763 add edi, 0x9C0
    if (c.ebx >= c.eax) {  // 0047576B jb 0x00475779
        c.eax = c.esi + 0x3u;  // 0047576D lea eax, [esi+0x03]
        Push(c, c.eax);  // 00475770 push eax
        Push(c, c.esi);  // 00475771 push esi
        c.ecx = c.edi;  // 00475772 mov ecx, edi
        CallAt(c, 0x004B0F70, 0x00475779);  // 00475774 call 0x004B0F70
    }
    c.edi = R32(c.edi);  // 00475779 mov edi, [edi]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x13u)));  // 0047577B mov cl, byte ptr [esp+0x13]
    c.edi = c.edi + c.ebp;  // 0047577F add edi, ebp
    W8(c.edi + 0x4u, uint8_t((c.ecx & 0xFF)));  // 00475781 mov byte ptr [edi+0x04], cl
    c.edi = R32(0x921D04u);  // 00475784 mov edi, [0x00921D04]
    c.eax = R32(c.edi + 0x9C8u);  // 0047578A mov eax, [edi+0x9C8]
    c.edi = c.edi + 0x9C0u;  // 00475790 add edi, 0x9C0
    if (c.ebx >= c.eax) {  // 00475798 jb 0x004757A6
        c.edx = c.esi + 0x3u;  // 0047579A lea edx, [esi+0x03]
        Push(c, c.edx);  // 0047579D push edx
        Push(c, c.esi);  // 0047579E push esi
        c.ecx = c.edi;  // 0047579F mov ecx, edi
        CallAt(c, 0x004B0F70, 0x004757A6);  // 004757A1 call 0x004B0F70
    }
    c.eax = R32(c.edi);  // 004757A6 mov eax, [edi]
    c.ecx = R32(c.esp + 0x14u);  // 004757A8 mov ecx, [esp+0x14]
    c.eax = c.eax + c.ebp;  // 004757AC add eax, ebp
    c.ecx = c.ecx + 0x4u;  // 004757AE add ecx, 0x04
    c.esi = c.esi + 1u;  // 004757B1 inc esi
    W32(c.eax + 0x8u, 0x0u);  // 004757B2 mov dword ptr [eax+0x08], 0x00
    c.edx = 0u;  // 004757B9 xor edx, edx
    W32(c.esp + 0x14u, c.ecx);  // 004757BB mov [esp+0x14], ecx
    c.ecx = R32(c.esp + 0x2Cu);  // 004757BF mov ecx, [esp+0x2C]
    c.eax = c.esi - 0x1u;  // 004757C3 lea eax, [esi-0x01]
    c.ebp = c.ebp + 0x10u;  // 004757C6 add ebp, 0x10
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 004757CB setl dl
    c.eax = c.edx;  // 004757CE mov eax, edx
    if (c.eax != 0) goto loc_004756E7;  // 004757D2 jnz 0x004756E7
    c.esi = Pop(c);  // 004757D8 pop esi
    c.edi = 0u;  // 004757D9 xor edi, edi
    c.ebp = Pop(c);  // 004757DB pop ebp
loc_004757DC:
    c.eax = R32(c.esp + 0x1Cu);  // 004757DC mov eax, [esp+0x1C]
    ua = c.eax; ub = c.edi;
    c.edi = Pop(c);  // 004757E2 pop edi
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 004757E3 mov dword ptr [esp+0x2C], 0xFFFFFFFF
    c.ebx = Pop(c);  // 004757EB pop ebx
    if (ua != ub) {  // 004757EC jz 0x004757F7
        Push(c, c.eax);  // 004757EE push eax
        CallAt(c, 0x002F5E10, 0x004757F4);  // 004757EF call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004757F4 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x20u);  // 004757F7 mov ecx, [esp+0x20]
    W32(c.fs_base, c.ecx);  // 004757FB mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x2Cu;  // 00475802 add esp, 0x2C
    return Ret(c);  // 00475805 ret
}

// BroLvl_oran_AmbientPlanePaths_Loop (004756ED): the loop of FUN_00475640: for each path an entry of the level object's array (+0x9C0, BroLvl_oran_ReserveEntries16) filled and a random flag (0x92222C) set
void BroLvl_oran_AmbientPlanePaths_Loop(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    goto loc_004756ED;
loc_004756E7:
    c.edi = R32(c.esp + 0x14u);  // 004756E7 mov edi, [esp+0x14]
    goto loc_004756F0;  // 004756EB jmp 0x004756F0
loc_004756ED:
    c.ecx = c.ecx;  // 004756ED lea ecx, [ecx]
loc_004756F0:
    c.ebx = c.esi - 0x1u;  // 004756F0 lea ebx, [esi-0x01]
    if (c.ebx < c.ecx) {  // 004756F5 jnb 0x004756FF
        c.eax = R32(c.esp + 0x24u);  // 004756F7 mov eax, [esp+0x24]
        c.edi = c.edi + c.eax;  // 004756FB add edi, eax
        goto loc_00475713;  // 004756FD jmp 0x00475713
    }
    c.ecx = c.esi + 0x3u;  // 004756FF lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00475702 push ecx
    Push(c, c.esi);  // 00475703 push esi
    c.ecx = c.esp + 0x2Cu;  // 00475704 lea ecx, [esp+0x2C]
    CallAt(c, 0x0045C4A0, 0x0047570D);  // 00475708 call 0x0045C4A0
    c.edx = R32(c.esp + 0x24u);  // 0047570D mov edx, [esp+0x24]
    c.edi = c.edi + c.edx;  // 00475711 add edi, edx
loc_00475713:
    W32(c.esp + 0x20u, c.edi);  // 00475713 mov [esp+0x20], edi
    c.edi = R32(0x921D04u);  // 00475717 mov edi, [0x00921D04]
    c.eax = R32(c.edi + 0x9C8u);  // 0047571D mov eax, [edi+0x9C8]
    c.edi = c.edi + 0x9C0u;  // 00475723 add edi, 0x9C0
    if (c.ebx >= c.eax) {  // 0047572B jb 0x00475739
        c.eax = c.esi + 0x3u;  // 0047572D lea eax, [esi+0x03]
        Push(c, c.eax);  // 00475730 push eax
        Push(c, c.esi);  // 00475731 push esi
        c.ecx = c.edi;  // 00475732 mov ecx, edi
        CallAt(c, 0x004B0F70, 0x00475739);  // 00475734 call 0x004B0F70
    }
    c.eax = R32(c.edi);  // 00475739 mov eax, [edi]
    c.ecx = R32(c.esp + 0x20u);  // 0047573B mov ecx, [esp+0x20]
    c.edx = R32(c.ecx);  // 0047573F mov edx, [ecx]
    c.eax = c.eax + c.ebp;  // 00475741 add eax, ebp
    Push(c, 0x2u);  // 00475743 push 0x02
    W32(c.eax, c.edx);  // 00475745 mov [eax], edx
    CallAt(c, R32(0x92222Cu), 0x0047574D);  // 00475747 call [0x0092222C]
    c.edi = R32(0x921D04u);  // 0047574D mov edi, [0x00921D04]
    c.esp = c.esp + 0x4u;  // 00475753 add esp, 0x04
    ua = c.eax;
    c.eax = R32(c.edi + 0x9C8u);  // 00475758 mov eax, [edi+0x9C8]
    W8(c.esp + 0x13u, uint8_t((ua != 0) ? 1u : 0u));  // 0047575E setnz byte ptr [esp+0x13]
    c.edi = c.edi + 0x9C0u;  // 00475763 add edi, 0x9C0
    if (c.ebx >= c.eax) {  // 0047576B jb 0x00475779
        c.eax = c.esi + 0x3u;  // 0047576D lea eax, [esi+0x03]
        Push(c, c.eax);  // 00475770 push eax
        Push(c, c.esi);  // 00475771 push esi
        c.ecx = c.edi;  // 00475772 mov ecx, edi
        CallAt(c, 0x004B0F70, 0x00475779);  // 00475774 call 0x004B0F70
    }
    c.edi = R32(c.edi);  // 00475779 mov edi, [edi]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x13u)));  // 0047577B mov cl, byte ptr [esp+0x13]
    c.edi = c.edi + c.ebp;  // 0047577F add edi, ebp
    W8(c.edi + 0x4u, uint8_t((c.ecx & 0xFF)));  // 00475781 mov byte ptr [edi+0x04], cl
    c.edi = R32(0x921D04u);  // 00475784 mov edi, [0x00921D04]
    c.eax = R32(c.edi + 0x9C8u);  // 0047578A mov eax, [edi+0x9C8]
    c.edi = c.edi + 0x9C0u;  // 00475790 add edi, 0x9C0
    if (c.ebx >= c.eax) {  // 00475798 jb 0x004757A6
        c.edx = c.esi + 0x3u;  // 0047579A lea edx, [esi+0x03]
        Push(c, c.edx);  // 0047579D push edx
        Push(c, c.esi);  // 0047579E push esi
        c.ecx = c.edi;  // 0047579F mov ecx, edi
        CallAt(c, 0x004B0F70, 0x004757A6);  // 004757A1 call 0x004B0F70
    }
    c.eax = R32(c.edi);  // 004757A6 mov eax, [edi]
    c.ecx = R32(c.esp + 0x14u);  // 004757A8 mov ecx, [esp+0x14]
    c.eax = c.eax + c.ebp;  // 004757AC add eax, ebp
    c.ecx = c.ecx + 0x4u;  // 004757AE add ecx, 0x04
    c.esi = c.esi + 1u;  // 004757B1 inc esi
    W32(c.eax + 0x8u, 0x0u);  // 004757B2 mov dword ptr [eax+0x08], 0x00
    c.edx = 0u;  // 004757B9 xor edx, edx
    W32(c.esp + 0x14u, c.ecx);  // 004757BB mov [esp+0x14], ecx
    c.ecx = R32(c.esp + 0x2Cu);  // 004757BF mov ecx, [esp+0x2C]
    c.eax = c.esi - 0x1u;  // 004757C3 lea eax, [esi-0x01]
    c.ebp = c.ebp + 0x10u;  // 004757C6 add ebp, 0x10
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 004757CB setl dl
    c.eax = c.edx;  // 004757CE mov eax, edx
    if (c.eax != 0) goto loc_004756E7;  // 004757D2 jnz 0x004756E7
    c.esi = Pop(c);  // 004757D8 pop esi
    c.edi = 0u;  // 004757D9 xor edi, edi
    c.ebp = Pop(c);  // 004757DB pop ebp
    c.eax = R32(c.esp + 0x1Cu);  // 004757DC mov eax, [esp+0x1C]
    ua = c.eax; ub = c.edi;
    c.edi = Pop(c);  // 004757E2 pop edi
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 004757E3 mov dword ptr [esp+0x2C], 0xFFFFFFFF
    c.ebx = Pop(c);  // 004757EB pop ebx
    if (ua != ub) {  // 004757EC jz 0x004757F7
        Push(c, c.eax);  // 004757EE push eax
        CallAt(c, 0x002F5E10, 0x004757F4);  // 004757EF call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004757F4 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x20u);  // 004757F7 mov ecx, [esp+0x20]
    W32(c.fs_base, c.ecx);  // 004757FB mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x2Cu;  // 00475802 add esp, 0x2C
    return Ret(c);  // 00475805 ret
}

// BroLvl_oran_FlybyPlanePaths (00475810): the path nodes targetnamed flyby_plane_path gathered (ScrArray_AppendList) and an entry of the level object's array filled for each, with a random flag (0x92222C)
void BroLvl_oran_FlybyPlanePaths(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00475810 push 0xFFFFFFFF
    Push(c, 0x34014Au);  // 00475812 push 0x34014A
    c.eax = R32(c.fs_base);  // 00475817 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0047581D push eax
    W32(c.fs_base, c.esp);  // 0047581E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 00475825 sub esp, 0x20
    Push(c, c.ebx);  // 00475828 push ebx
    Push(c, c.edi);  // 00475829 push edi
    c.edi = 0u;  // 0047582A xor edi, edi
    W32(c.esp + 0x1Cu, c.edi);  // 0047582C mov [esp+0x1C], edi
    W32(c.esp + 0x20u, c.edi);  // 00475830 mov [esp+0x20], edi
    W32(c.esp + 0x24u, c.edi);  // 00475834 mov [esp+0x24], edi
    Push(c, 0x82DDA8u);  // 00475838 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 0047583D lea ecx, [esp+0x18]
    W32(c.esp + 0x34u, c.edi);  // 00475841 mov [esp+0x34], edi
    CallAt(c, 0x0011EB50, 0x0047584A);  // 00475845 call 0x0011EB50
    c.ebx = 0x1u;  // 0047584A mov ebx, 0x01
    Push(c, 0x7F9B00u);  // 0047584F push 0x7F9B00
    c.ecx = c.esp + 0x14u;  // 00475854 lea ecx, [esp+0x14]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 00475858 mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011EB50, 0x00475861);  // 0047585C call 0x0011EB50
    c.eax = c.esp + 0x1Cu;  // 00475861 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00475865 push eax
    c.ecx = c.esp + 0x18u;  // 00475866 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0047586A push ecx
    c.edx = c.esp + 0x18u;  // 0047586B lea edx, [esp+0x18]
    Push(c, c.edx);  // 0047586F push edx
    W8(c.esp + 0x3Cu, uint8_t(0x2u));  // 00475870 mov byte ptr [esp+0x3C], 0x02
    CallAt(c, 0x0011F320, 0x0047587A);  // 00475875 call 0x0011F320
    c.esp = c.esp + 0xCu;  // 0047587A add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 0047587D lea ecx, [esp+0x10]
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 00475881 mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x0047588A);  // 00475885 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0047588A lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t(0x0u));  // 0047588E mov byte ptr [esp+0x30], 0x00
    CallAt(c, 0x0011D640, 0x00475898);  // 00475893 call 0x0011D640
    c.ecx = R32(c.esp + 0x24u);  // 00475898 mov ecx, [esp+0x24]
    c.eax = 0u;  // 0047589C xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.edi)) ? 1u : 0u);  // 004758A0 setnle al
    if (c.eax == c.edi) goto loc_004759AC;  // 004758A5 jz 0x004759AC
    Push(c, c.ebp);  // 004758AB push ebp
    Push(c, c.esi);  // 004758AC push esi
    c.ebp = 0u;  // 004758AD xor ebp, ebp
    c.esi = c.ebx;  // 004758AF mov esi, ebx
    W32(c.esp + 0x14u, c.edi);  // 004758B1 mov [esp+0x14], edi
    goto loc_004758C0;  // 004758B5 jmp 0x004758C0
loc_004758B7:
    c.edi = R32(c.esp + 0x14u);  // 004758B7 mov edi, [esp+0x14]
    goto loc_004758C0;  // 004758BB jmp 0x004758C0
loc_004758C0:
    c.ebx = c.esi - 0x1u;  // 004758C0 lea ebx, [esi-0x01]
    if (c.ebx < c.ecx) {  // 004758C5 jnb 0x004758CF
        c.eax = R32(c.esp + 0x24u);  // 004758C7 mov eax, [esp+0x24]
        c.edi = c.edi + c.eax;  // 004758CB add edi, eax
        goto loc_004758E3;  // 004758CD jmp 0x004758E3
    }
    c.ecx = c.esi + 0x3u;  // 004758CF lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 004758D2 push ecx
    Push(c, c.esi);  // 004758D3 push esi
    c.ecx = c.esp + 0x2Cu;  // 004758D4 lea ecx, [esp+0x2C]
    CallAt(c, 0x0045C4A0, 0x004758DD);  // 004758D8 call 0x0045C4A0
    c.edx = R32(c.esp + 0x24u);  // 004758DD mov edx, [esp+0x24]
    c.edi = c.edi + c.edx;  // 004758E1 add edi, edx
loc_004758E3:
    W32(c.esp + 0x20u, c.edi);  // 004758E3 mov [esp+0x20], edi
    c.edi = R32(0x921D04u);  // 004758E7 mov edi, [0x00921D04]
    c.eax = R32(c.edi + 0x9A4u);  // 004758ED mov eax, [edi+0x9A4]
    c.edi = c.edi + 0x99Cu;  // 004758F3 add edi, 0x99C
    if (c.ebx >= c.eax) {  // 004758FB jb 0x00475909
        c.eax = c.esi + 0x3u;  // 004758FD lea eax, [esi+0x03]
        Push(c, c.eax);  // 00475900 push eax
        Push(c, c.esi);  // 00475901 push esi
        c.ecx = c.edi;  // 00475902 mov ecx, edi
        CallAt(c, 0x004B0F70, 0x00475909);  // 00475904 call 0x004B0F70
    }
    c.eax = R32(c.edi);  // 00475909 mov eax, [edi]
    c.ecx = R32(c.esp + 0x20u);  // 0047590B mov ecx, [esp+0x20]
    c.edx = R32(c.ecx);  // 0047590F mov edx, [ecx]
    c.eax = c.eax + c.ebp;  // 00475911 add eax, ebp
    Push(c, 0x2u);  // 00475913 push 0x02
    W32(c.eax, c.edx);  // 00475915 mov [eax], edx
    CallAt(c, R32(0x92222Cu), 0x0047591D);  // 00475917 call [0x0092222C]
    c.edi = R32(0x921D04u);  // 0047591D mov edi, [0x00921D04]
    c.esp = c.esp + 0x4u;  // 00475923 add esp, 0x04
    ua = c.eax;
    c.eax = R32(c.edi + 0x9A4u);  // 00475928 mov eax, [edi+0x9A4]
    W8(c.esp + 0x13u, uint8_t((ua != 0) ? 1u : 0u));  // 0047592E setnz byte ptr [esp+0x13]
    c.edi = c.edi + 0x99Cu;  // 00475933 add edi, 0x99C
    if (c.ebx >= c.eax) {  // 0047593B jb 0x00475949
        c.eax = c.esi + 0x3u;  // 0047593D lea eax, [esi+0x03]
        Push(c, c.eax);  // 00475940 push eax
        Push(c, c.esi);  // 00475941 push esi
        c.ecx = c.edi;  // 00475942 mov ecx, edi
        CallAt(c, 0x004B0F70, 0x00475949);  // 00475944 call 0x004B0F70
    }
    c.edi = R32(c.edi);  // 00475949 mov edi, [edi]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x13u)));  // 0047594B mov cl, byte ptr [esp+0x13]
    c.edi = c.edi + c.ebp;  // 0047594F add edi, ebp
    W8(c.edi + 0x4u, uint8_t((c.ecx & 0xFF)));  // 00475951 mov byte ptr [edi+0x04], cl
    c.edi = R32(0x921D04u);  // 00475954 mov edi, [0x00921D04]
    c.eax = R32(c.edi + 0x9A4u);  // 0047595A mov eax, [edi+0x9A4]
    c.edi = c.edi + 0x99Cu;  // 00475960 add edi, 0x99C
    if (c.ebx >= c.eax) {  // 00475968 jb 0x00475976
        c.edx = c.esi + 0x3u;  // 0047596A lea edx, [esi+0x03]
        Push(c, c.edx);  // 0047596D push edx
        Push(c, c.esi);  // 0047596E push esi
        c.ecx = c.edi;  // 0047596F mov ecx, edi
        CallAt(c, 0x004B0F70, 0x00475976);  // 00475971 call 0x004B0F70
    }
    c.eax = R32(c.edi);  // 00475976 mov eax, [edi]
    c.ecx = R32(c.esp + 0x14u);  // 00475978 mov ecx, [esp+0x14]
    c.eax = c.eax + c.ebp;  // 0047597C add eax, ebp
    c.ecx = c.ecx + 0x4u;  // 0047597E add ecx, 0x04
    c.esi = c.esi + 1u;  // 00475981 inc esi
    W32(c.eax + 0x8u, 0x0u);  // 00475982 mov dword ptr [eax+0x08], 0x00
    c.edx = 0u;  // 00475989 xor edx, edx
    W32(c.esp + 0x14u, c.ecx);  // 0047598B mov [esp+0x14], ecx
    c.ecx = R32(c.esp + 0x2Cu);  // 0047598F mov ecx, [esp+0x2C]
    c.eax = c.esi - 0x1u;  // 00475993 lea eax, [esi-0x01]
    c.ebp = c.ebp + 0x10u;  // 00475996 add ebp, 0x10
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 0047599B setl dl
    c.eax = c.edx;  // 0047599E mov eax, edx
    if (c.eax != 0) goto loc_004758B7;  // 004759A2 jnz 0x004758B7
    c.esi = Pop(c);  // 004759A8 pop esi
    c.edi = 0u;  // 004759A9 xor edi, edi
    c.ebp = Pop(c);  // 004759AB pop ebp
loc_004759AC:
    c.eax = R32(c.esp + 0x1Cu);  // 004759AC mov eax, [esp+0x1C]
    ua = c.eax; ub = c.edi;
    c.edi = Pop(c);  // 004759B2 pop edi
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 004759B3 mov dword ptr [esp+0x2C], 0xFFFFFFFF
    c.ebx = Pop(c);  // 004759BB pop ebx
    if (ua != ub) {  // 004759BC jz 0x004759C7
        Push(c, c.eax);  // 004759BE push eax
        CallAt(c, 0x002F5E10, 0x004759C4);  // 004759BF call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004759C4 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x20u);  // 004759C7 mov ecx, [esp+0x20]
    W32(c.fs_base, c.ecx);  // 004759CB mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x2Cu;  // 004759D2 add esp, 0x2C
    return Ret(c);  // 004759D5 ret
}

// BroLvl_oran_FlybyPlanePaths_Loop (004758BD): the loop of FUN_00475810: for each path an entry of the level object's array filled and a random flag (0x92222C) set
void BroLvl_oran_FlybyPlanePaths_Loop(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    goto loc_004758BD;
loc_004758B7:
    c.edi = R32(c.esp + 0x14u);  // 004758B7 mov edi, [esp+0x14]
    goto loc_004758C0;  // 004758BB jmp 0x004758C0
loc_004758BD:
    c.ecx = c.ecx;  // 004758BD lea ecx, [ecx]
loc_004758C0:
    c.ebx = c.esi - 0x1u;  // 004758C0 lea ebx, [esi-0x01]
    if (c.ebx < c.ecx) {  // 004758C5 jnb 0x004758CF
        c.eax = R32(c.esp + 0x24u);  // 004758C7 mov eax, [esp+0x24]
        c.edi = c.edi + c.eax;  // 004758CB add edi, eax
        goto loc_004758E3;  // 004758CD jmp 0x004758E3
    }
    c.ecx = c.esi + 0x3u;  // 004758CF lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 004758D2 push ecx
    Push(c, c.esi);  // 004758D3 push esi
    c.ecx = c.esp + 0x2Cu;  // 004758D4 lea ecx, [esp+0x2C]
    CallAt(c, 0x0045C4A0, 0x004758DD);  // 004758D8 call 0x0045C4A0
    c.edx = R32(c.esp + 0x24u);  // 004758DD mov edx, [esp+0x24]
    c.edi = c.edi + c.edx;  // 004758E1 add edi, edx
loc_004758E3:
    W32(c.esp + 0x20u, c.edi);  // 004758E3 mov [esp+0x20], edi
    c.edi = R32(0x921D04u);  // 004758E7 mov edi, [0x00921D04]
    c.eax = R32(c.edi + 0x9A4u);  // 004758ED mov eax, [edi+0x9A4]
    c.edi = c.edi + 0x99Cu;  // 004758F3 add edi, 0x99C
    if (c.ebx >= c.eax) {  // 004758FB jb 0x00475909
        c.eax = c.esi + 0x3u;  // 004758FD lea eax, [esi+0x03]
        Push(c, c.eax);  // 00475900 push eax
        Push(c, c.esi);  // 00475901 push esi
        c.ecx = c.edi;  // 00475902 mov ecx, edi
        CallAt(c, 0x004B0F70, 0x00475909);  // 00475904 call 0x004B0F70
    }
    c.eax = R32(c.edi);  // 00475909 mov eax, [edi]
    c.ecx = R32(c.esp + 0x20u);  // 0047590B mov ecx, [esp+0x20]
    c.edx = R32(c.ecx);  // 0047590F mov edx, [ecx]
    c.eax = c.eax + c.ebp;  // 00475911 add eax, ebp
    Push(c, 0x2u);  // 00475913 push 0x02
    W32(c.eax, c.edx);  // 00475915 mov [eax], edx
    CallAt(c, R32(0x92222Cu), 0x0047591D);  // 00475917 call [0x0092222C]
    c.edi = R32(0x921D04u);  // 0047591D mov edi, [0x00921D04]
    c.esp = c.esp + 0x4u;  // 00475923 add esp, 0x04
    ua = c.eax;
    c.eax = R32(c.edi + 0x9A4u);  // 00475928 mov eax, [edi+0x9A4]
    W8(c.esp + 0x13u, uint8_t((ua != 0) ? 1u : 0u));  // 0047592E setnz byte ptr [esp+0x13]
    c.edi = c.edi + 0x99Cu;  // 00475933 add edi, 0x99C
    if (c.ebx >= c.eax) {  // 0047593B jb 0x00475949
        c.eax = c.esi + 0x3u;  // 0047593D lea eax, [esi+0x03]
        Push(c, c.eax);  // 00475940 push eax
        Push(c, c.esi);  // 00475941 push esi
        c.ecx = c.edi;  // 00475942 mov ecx, edi
        CallAt(c, 0x004B0F70, 0x00475949);  // 00475944 call 0x004B0F70
    }
    c.edi = R32(c.edi);  // 00475949 mov edi, [edi]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x13u)));  // 0047594B mov cl, byte ptr [esp+0x13]
    c.edi = c.edi + c.ebp;  // 0047594F add edi, ebp
    W8(c.edi + 0x4u, uint8_t((c.ecx & 0xFF)));  // 00475951 mov byte ptr [edi+0x04], cl
    c.edi = R32(0x921D04u);  // 00475954 mov edi, [0x00921D04]
    c.eax = R32(c.edi + 0x9A4u);  // 0047595A mov eax, [edi+0x9A4]
    c.edi = c.edi + 0x99Cu;  // 00475960 add edi, 0x99C
    if (c.ebx >= c.eax) {  // 00475968 jb 0x00475976
        c.edx = c.esi + 0x3u;  // 0047596A lea edx, [esi+0x03]
        Push(c, c.edx);  // 0047596D push edx
        Push(c, c.esi);  // 0047596E push esi
        c.ecx = c.edi;  // 0047596F mov ecx, edi
        CallAt(c, 0x004B0F70, 0x00475976);  // 00475971 call 0x004B0F70
    }
    c.eax = R32(c.edi);  // 00475976 mov eax, [edi]
    c.ecx = R32(c.esp + 0x14u);  // 00475978 mov ecx, [esp+0x14]
    c.eax = c.eax + c.ebp;  // 0047597C add eax, ebp
    c.ecx = c.ecx + 0x4u;  // 0047597E add ecx, 0x04
    c.esi = c.esi + 1u;  // 00475981 inc esi
    W32(c.eax + 0x8u, 0x0u);  // 00475982 mov dword ptr [eax+0x08], 0x00
    c.edx = 0u;  // 00475989 xor edx, edx
    W32(c.esp + 0x14u, c.ecx);  // 0047598B mov [esp+0x14], ecx
    c.ecx = R32(c.esp + 0x2Cu);  // 0047598F mov ecx, [esp+0x2C]
    c.eax = c.esi - 0x1u;  // 00475993 lea eax, [esi-0x01]
    c.ebp = c.ebp + 0x10u;  // 00475996 add ebp, 0x10
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 0047599B setl dl
    c.eax = c.edx;  // 0047599E mov eax, edx
    if (c.eax != 0) goto loc_004758B7;  // 004759A2 jnz 0x004758B7
    c.esi = Pop(c);  // 004759A8 pop esi
    c.edi = 0u;  // 004759A9 xor edi, edi
    c.ebp = Pop(c);  // 004759AB pop ebp
    c.eax = R32(c.esp + 0x1Cu);  // 004759AC mov eax, [esp+0x1C]
    ua = c.eax; ub = c.edi;
    c.edi = Pop(c);  // 004759B2 pop edi
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 004759B3 mov dword ptr [esp+0x2C], 0xFFFFFFFF
    c.ebx = Pop(c);  // 004759BB pop ebx
    if (ua != ub) {  // 004759BC jz 0x004759C7
        Push(c, c.eax);  // 004759BE push eax
        CallAt(c, 0x002F5E10, 0x004759C4);  // 004759BF call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004759C4 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x20u);  // 004759C7 mov ecx, [esp+0x20]
    W32(c.fs_base, c.ecx);  // 004759CB mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x2Cu;  // 004759D2 add esp, 0x2C
    return Ret(c);  // 004759D5 ret
}

// BroLvl_oran_Skip5Checkpoint_Loop (00475A88): the loop of BroLvl_oran_Skip5Checkpoint: the flag (0x12EF10) of each entity of the level object's array (+0x9AC) set to 1, then the skipto value compared with the texts at 0x7F4CCC and 0x7F9B14
void BroLvl_oran_Skip5Checkpoint_Loop(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp;  // 00475A88 lea esp, [esp]
loc_00475A90:
    c.edi = c.eax + 0x9ACu;  // 00475A90 lea edi, [eax+0x9AC]
    if (c.esi < R32(c.edi + 0x8u)) {  // 00475A99 jnb 0x00475AA2
        c.eax = R32(c.edi);  // 00475A9B mov eax, [edi]
        c.eax = c.eax + c.esi * 4;  // 00475A9D lea eax, [eax+esi*4]
        goto loc_00475AB6;  // 00475AA0 jmp 0x00475AB6
    }
    c.eax = c.esi + 0x1u;  // 00475AA2 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 00475AA5 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 00475AA8 push ecx
    Push(c, c.eax);  // 00475AA9 push eax
    c.ecx = c.edi;  // 00475AAA mov ecx, edi
    CallAt(c, 0x00015A90, 0x00475AB1);  // 00475AAC call 0x00015A90
    c.edx = R32(c.edi);  // 00475AB1 mov edx, [edi]
    c.eax = c.edx + c.esi * 4;  // 00475AB3 lea eax, [edx+esi*4]
loc_00475AB6:
    c.eax = R32(c.eax);  // 00475AB6 mov eax, [eax]
    Push(c, c.ecx);  // 00475AB8 push ecx
    c.ecx = c.esp;  // 00475AB9 mov ecx, esp
    W32(c.ecx, c.eax);  // 00475ABB mov [ecx], eax
    CallAt(c, 0x0012EF10, 0x00475AC2);  // 00475ABD call 0x0012EF10
    W8(c.eax, uint8_t(0x1u));  // 00475AC2 mov byte ptr [eax], 0x01
    c.eax = R32(0x921D04u);  // 00475AC5 mov eax, [0x00921D04]
    c.ecx = R32(c.eax + 0x9B4u);  // 00475ACA mov ecx, [eax+0x9B4]
    c.esp = c.esp + 0x4u;  // 00475AD0 add esp, 0x04
    c.edx = 0u;  // 00475AD3 xor edx, edx
    c.esi = c.esi + 1u;  // 00475AD5 inc esi
    SetLow8(c.edx, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 00475AD8 setl dl
    c.ecx = c.edx;  // 00475ADB mov ecx, edx
    if (c.ecx != 0) goto loc_00475A90;  // 00475ADF jnz 0x00475A90
    c.eax = c.esp + 0x18u;  // 00475AE1 lea eax, [esp+0x18]
    Push(c, 0x7F4CCCu);  // 00475AE5 push 0x7F4CCC
    Push(c, c.eax);  // 00475AEA push eax
    CallAt(c, 0x0011A6B0, 0x00475AF0);  // 00475AEB call 0x0011A6B0
    Push(c, 0x7F9B14u);  // 00475AF0 push 0x7F9B14
    c.ebx = 0x1u;  // 00475AF5 mov ebx, 0x01
    Push(c, c.eax);  // 00475AFA push eax
    W32(c.esp + 0x34u, 0x0u);  // 00475AFB mov dword ptr [esp+0x34], 0x00
    W32(c.esp + 0x20u, c.ebx);  // 00475B03 mov [esp+0x20], ebx
    CallAt(c, 0x0011D7C0, 0x00475B0C);  // 00475B07 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 00475B0C add esp, 0x10
    if ((c.eax & 0xFF) == 0) {  // 00475B11 jnz 0x00475B46
        c.ecx = c.esp + 0x14u;  // 00475B13 lea ecx, [esp+0x14]
        Push(c, 0x8353B8u);  // 00475B17 push 0x8353B8
        Push(c, c.ecx);  // 00475B1C push ecx
        CallAt(c, 0x0011A6B0, 0x00475B22);  // 00475B1D call 0x0011A6B0
        W32(c.esp + 0x2Cu, c.ebx);  // 00475B22 mov [esp+0x2C], ebx
        Push(c, 0x7F49C4u);  // 00475B26 push 0x7F49C4
        c.ebx = 0x3u;  // 00475B2B mov ebx, 0x03
        Push(c, c.eax);  // 00475B30 push eax
        W32(c.esp + 0x20u, c.ebx);  // 00475B31 mov [esp+0x20], ebx
        CallAt(c, 0x0011D7C0, 0x00475B3A);  // 00475B35 call 0x0011D7C0
        c.esp = c.esp + 0x10u;  // 00475B3A add esp, 0x10
        ua = (c.eax & 0xFF);
        W8(c.esp + 0xFu, uint8_t(0x0u));  // 00475B3F mov byte ptr [esp+0x0F], 0x00
        if (ua == 0) goto loc_00475B4B;  // 00475B44 jz 0x00475B4B
    }
    W8(c.esp + 0xFu, uint8_t(0x1u));  // 00475B46 mov byte ptr [esp+0x0F], 0x01
loc_00475B4B:
    ua = (c.ebx & 0xFF); ub = 0x2u;
    W32(c.esp + 0x24u, 0x0u);  // 00475B4E mov dword ptr [esp+0x24], 0x00
    if ((ua & ub) != 0) {  // 00475B56 jz 0x00475B68
        c.ebx = c.ebx & 0xFFFFFFFDu;  // 00475B58 and ebx, 0xFFFFFFFD
        c.ecx = c.esp + 0x14u;  // 00475B5B lea ecx, [esp+0x14]
        W32(c.esp + 0x10u, c.ebx);  // 00475B5F mov [esp+0x10], ebx
        CallAt(c, 0x0011D640, 0x00475B68);  // 00475B63 call 0x0011D640
    }
    ua = (c.ebx & 0xFF); ub = 0x1u;
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 00475B6B mov dword ptr [esp+0x24], 0xFFFFFFFF
    if ((ua & ub) != 0) {  // 00475B73 jz 0x00475B7E
        c.ecx = c.esp + 0x18u;  // 00475B75 lea ecx, [esp+0x18]
        CallAt(c, 0x0011D640, 0x00475B7E);  // 00475B79 call 0x0011D640
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xFu)));  // 00475B7E mov al, byte ptr [esp+0x0F]
    if ((c.eax & 0xFF) != 0) {  // 00475B84 jz 0x00475BAF
        c.edx = R32(0x921D04u);  // 00475B86 mov edx, [0x00921D04]
        c.eax = R32(0x8C6224u);  // 00475B8C mov eax, [0x008C6224]
        W32(c.edx + 0x8C4u, c.eax);  // 00475B91 mov [edx+0x8C4], eax
        c.ecx = R32(0x921D04u);  // 00475B97 mov ecx, [0x00921D04]
        c.edx = R32(c.ecx + 0x4u);  // 00475B9D mov edx, [ecx+0x04]
        Push(c, 0xE8021F8u);  // 00475BA0 push 0xE8021F8
        Push(c, c.edx);  // 00475BA5 push edx
        CallAt(c, R32(0x9221A4u), 0x00475BAC);  // 00475BA6 call [0x009221A4]
        c.esp = c.esp + 0x8u;  // 00475BAC add esp, 0x08
    }
    c.ecx = R32(c.esp + 0x1Cu);  // 00475BAF mov ecx, [esp+0x1C]
    c.edi = Pop(c);  // 00475BB3 pop edi
    c.esi = Pop(c);  // 00475BB4 pop esi
    W32(c.fs_base, c.ecx);  // 00475BB5 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00475BBC pop ebx
    c.esp = c.esp + 0x1Cu;  // 00475BBD add esp, 0x1C
    return Ret(c);  // 00475BC0 ret
}

// BroLvl_oran_SpawnLevelArray (00475DB0): from FUN_00475bd0: for each entity of the level object's array (+0x9AC) the checks and spawns of its loop at 0x475DCA
void BroLvl_oran_SpawnLevelArray(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x8C622Cu);  // 00475DB0 mov eax, [0x008C622C]
    ua = c.eax;
    Push(c, c.ebx);  // 00475DB7 push ebx
    Push(c, c.ebp);  // 00475DB8 push ebp
    Push(c, c.esi);  // 00475DB9 push esi
    Push(c, c.edi);  // 00475DBA push edi
    if (int32_t(ua) <= 0) goto loc_00475E93;  // 00475DBB jle 0x00475E93
    c.ebx = 0u;  // 00475DC1 xor ebx, ebx
    c.esi = 0x1u;  // 00475DC3 mov esi, 0x01
    goto loc_00475DD0;  // 00475DC8 jmp 0x00475DD0
loc_00475DD0:
    c.edi = R32(0x921D04u);  // 00475DD0 mov edi, [0x00921D04]
    c.eax = R32(c.edi + 0x9B4u);  // 00475DD6 mov eax, [edi+0x9B4]
    c.edi = c.edi + 0x9ACu;  // 00475DDC add edi, 0x9AC
    c.ebp = c.esi - 0x1u;  // 00475DE2 lea ebp, [esi-0x01]
    if (c.ebp >= c.eax) {  // 00475DE7 jb 0x00475DF5
        c.eax = c.esi + 0x3u;  // 00475DE9 lea eax, [esi+0x03]
        Push(c, c.eax);  // 00475DEC push eax
        Push(c, c.esi);  // 00475DED push esi
        c.ecx = c.edi;  // 00475DEE mov ecx, edi
        CallAt(c, 0x00015A90, 0x00475DF5);  // 00475DF0 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00475DF5 mov eax, [edi]
    c.ecx = R32(c.eax + c.ebx * 1);  // 00475DF7 mov ecx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 00475DFA add eax, ebx
    Push(c, c.ecx);  // 00475DFC push ecx
    CallAt(c, R32(0x922214u), 0x00475E03);  // 00475DFD call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00475E03 add esp, 0x04
    if (c.eax == 0) goto loc_00475E7F;  // 00475E08 jz 0x00475E7F
    c.edi = R32(0x921D04u);  // 00475E0A mov edi, [0x00921D04]
    c.eax = R32(c.edi + 0x9B4u);  // 00475E10 mov eax, [edi+0x9B4]
    c.edi = c.edi + 0x9ACu;  // 00475E16 add edi, 0x9AC
    if (c.ebp >= c.eax) {  // 00475E1E jb 0x00475E2C
        c.edx = c.esi + 0x3u;  // 00475E20 lea edx, [esi+0x03]
        Push(c, c.edx);  // 00475E23 push edx
        Push(c, c.esi);  // 00475E24 push esi
        c.ecx = c.edi;  // 00475E25 mov ecx, edi
        CallAt(c, 0x00015A90, 0x00475E2C);  // 00475E27 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00475E2C mov eax, [edi]
    c.eax = c.eax + c.ebx;  // 00475E2E add eax, ebx
    c.eax = R32(c.eax);  // 00475E30 mov eax, [eax]
    Push(c, c.eax);  // 00475E32 push eax
    CallAt(c, R32(0x922210u), 0x00475E39);  // 00475E33 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00475E39 add esp, 0x04
    if (c.eax == 0) goto loc_00475E7F;  // 00475E3E jz 0x00475E7F
    c.edi = R32(0x921D04u);  // 00475E40 mov edi, [0x00921D04]
    c.eax = R32(c.edi + 0x9B4u);  // 00475E46 mov eax, [edi+0x9B4]
    c.edi = c.edi + 0x9ACu;  // 00475E4C add edi, 0x9AC
    if (c.ebp >= c.eax) {  // 00475E54 jb 0x00475E62
        c.eax = c.esi + 0x3u;  // 00475E56 lea eax, [esi+0x03]
        Push(c, c.eax);  // 00475E59 push eax
        Push(c, c.esi);  // 00475E5A push esi
        c.ecx = c.edi;  // 00475E5B mov ecx, edi
        CallAt(c, 0x00015A90, 0x00475E62);  // 00475E5D call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00475E62 mov eax, [edi]
    c.ecx = R32(0x8C62A0u);  // 00475E64 mov ecx, [0x008C62A0]
    c.eax = c.eax + c.ebx;  // 00475E6A add eax, ebx
    c.eax = R32(c.eax);  // 00475E6C mov eax, [eax]
    c.ecx = c.ecx + 0x320u;  // 00475E6E add ecx, 0x320
    Push(c, c.ecx);  // 00475E74 push ecx
    Push(c, c.eax);  // 00475E75 push eax
    CallAt(c, R32(0x922B94u), 0x00475E7C);  // 00475E76 call [0x00922B94]
    c.esp = c.esp + 0x8u;  // 00475E7C add esp, 0x08
loc_00475E7F:
    c.eax = R32(0x8C622Cu);  // 00475E7F mov eax, [0x008C622C]
    c.esi = c.esi + 1u;  // 00475E84 inc esi
    c.edx = c.esi - 0x1u;  // 00475E85 lea edx, [esi-0x01]
    c.ebx = c.ebx + 0x4u;  // 00475E88 add ebx, 0x04
    if (int32_t(c.edx) < int32_t(c.eax)) goto loc_00475DD0;  // 00475E8D jl 0x00475DD0
loc_00475E93:
    c.edi = Pop(c);  // 00475E93 pop edi
    c.esi = Pop(c);  // 00475E94 pop esi
    c.ebp = Pop(c);  // 00475E95 pop ebp
    c.ebx = Pop(c);  // 00475E96 pop ebx
    return Ret(c);  // 00475E97 ret
}

// BroLvl_oran_SpawnLevelArray_Loop (00475DCA): the loop of FUN_00475bd0: each entity of the level object's array (+0x9AC) checked (0x922214), spawned (0x922210) and 0x922B94 called on it
void BroLvl_oran_SpawnLevelArray_Loop(X86Context& c) {
    c.ebx = c.ebx;  // 00475DCA lea ebx, [ebx]
loc_00475DD0:
    c.edi = R32(0x921D04u);  // 00475DD0 mov edi, [0x00921D04]
    c.eax = R32(c.edi + 0x9B4u);  // 00475DD6 mov eax, [edi+0x9B4]
    c.edi = c.edi + 0x9ACu;  // 00475DDC add edi, 0x9AC
    c.ebp = c.esi - 0x1u;  // 00475DE2 lea ebp, [esi-0x01]
    if (c.ebp >= c.eax) {  // 00475DE7 jb 0x00475DF5
        c.eax = c.esi + 0x3u;  // 00475DE9 lea eax, [esi+0x03]
        Push(c, c.eax);  // 00475DEC push eax
        Push(c, c.esi);  // 00475DED push esi
        c.ecx = c.edi;  // 00475DEE mov ecx, edi
        CallAt(c, 0x00015A90, 0x00475DF5);  // 00475DF0 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00475DF5 mov eax, [edi]
    c.ecx = R32(c.eax + c.ebx * 1);  // 00475DF7 mov ecx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 00475DFA add eax, ebx
    Push(c, c.ecx);  // 00475DFC push ecx
    CallAt(c, R32(0x922214u), 0x00475E03);  // 00475DFD call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00475E03 add esp, 0x04
    if (c.eax == 0) goto loc_00475E7F;  // 00475E08 jz 0x00475E7F
    c.edi = R32(0x921D04u);  // 00475E0A mov edi, [0x00921D04]
    c.eax = R32(c.edi + 0x9B4u);  // 00475E10 mov eax, [edi+0x9B4]
    c.edi = c.edi + 0x9ACu;  // 00475E16 add edi, 0x9AC
    if (c.ebp >= c.eax) {  // 00475E1E jb 0x00475E2C
        c.edx = c.esi + 0x3u;  // 00475E20 lea edx, [esi+0x03]
        Push(c, c.edx);  // 00475E23 push edx
        Push(c, c.esi);  // 00475E24 push esi
        c.ecx = c.edi;  // 00475E25 mov ecx, edi
        CallAt(c, 0x00015A90, 0x00475E2C);  // 00475E27 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00475E2C mov eax, [edi]
    c.eax = c.eax + c.ebx;  // 00475E2E add eax, ebx
    c.eax = R32(c.eax);  // 00475E30 mov eax, [eax]
    Push(c, c.eax);  // 00475E32 push eax
    CallAt(c, R32(0x922210u), 0x00475E39);  // 00475E33 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00475E39 add esp, 0x04
    if (c.eax == 0) goto loc_00475E7F;  // 00475E3E jz 0x00475E7F
    c.edi = R32(0x921D04u);  // 00475E40 mov edi, [0x00921D04]
    c.eax = R32(c.edi + 0x9B4u);  // 00475E46 mov eax, [edi+0x9B4]
    c.edi = c.edi + 0x9ACu;  // 00475E4C add edi, 0x9AC
    if (c.ebp >= c.eax) {  // 00475E54 jb 0x00475E62
        c.eax = c.esi + 0x3u;  // 00475E56 lea eax, [esi+0x03]
        Push(c, c.eax);  // 00475E59 push eax
        Push(c, c.esi);  // 00475E5A push esi
        c.ecx = c.edi;  // 00475E5B mov ecx, edi
        CallAt(c, 0x00015A90, 0x00475E62);  // 00475E5D call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00475E62 mov eax, [edi]
    c.ecx = R32(0x8C62A0u);  // 00475E64 mov ecx, [0x008C62A0]
    c.eax = c.eax + c.ebx;  // 00475E6A add eax, ebx
    c.eax = R32(c.eax);  // 00475E6C mov eax, [eax]
    c.ecx = c.ecx + 0x320u;  // 00475E6E add ecx, 0x320
    Push(c, c.ecx);  // 00475E74 push ecx
    Push(c, c.eax);  // 00475E75 push eax
    CallAt(c, R32(0x922B94u), 0x00475E7C);  // 00475E76 call [0x00922B94]
    c.esp = c.esp + 0x8u;  // 00475E7C add esp, 0x08
loc_00475E7F:
    c.eax = R32(0x8C622Cu);  // 00475E7F mov eax, [0x008C622C]
    c.esi = c.esi + 1u;  // 00475E84 inc esi
    c.edx = c.esi - 0x1u;  // 00475E85 lea edx, [esi-0x01]
    c.ebx = c.ebx + 0x4u;  // 00475E88 add ebx, 0x04
    if (int32_t(c.edx) < int32_t(c.eax)) goto loc_00475DD0;  // 00475E8D jl 0x00475DD0
    c.edi = Pop(c);  // 00475E93 pop edi
    c.esi = Pop(c);  // 00475E94 pop esi
    c.ebp = Pop(c);  // 00475E95 pop ebp
    c.ebx = Pop(c);  // 00475E96 pop ebx
    return Ret(c);  // 00475E97 ret
}

// Bro_oran_event3__Cleanup_Window_Shooters (00478440): ends on "oran_event3::Cleanup_Window_Shooters" (0x9221C0); the event3_window_shooters entities read and each deleted (0x922540)
void Bro_oran_event3__Cleanup_Window_Shooters(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00478440 push 0xFFFFFFFF
    Push(c, 0x340416u);  // 00478442 push 0x340416
    c.eax = R32(c.fs_base);  // 00478447 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0047844D push eax
    W32(c.fs_base, c.esp);  // 0047844E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 00478455 sub esp, 0x14
    Push(c, c.ebx);  // 00478458 push ebx
    Push(c, c.esi);  // 00478459 push esi
    c.eax = c.esp + 0xCu;  // 0047845A lea eax, [esp+0x0C]
    Push(c, 0x7F9E94u);  // 0047845E push 0x7F9E94
    Push(c, c.eax);  // 00478463 push eax
    CallAt(c, 0x0011D890, 0x00478469);  // 00478464 call 0x0011D890
    c.eax = R32(c.eax);  // 00478469 mov eax, [eax]
    c.ecx = R32(c.esp + 0x34u);  // 0047846B mov ecx, [esp+0x34]
    Push(c, c.eax);  // 0047846F push eax
    Push(c, 0xE2A210CFu);  // 00478470 push 0xE2A210CF
    Push(c, c.ecx);  // 00478475 push ecx
    CallAt(c, R32(0x9221C0u), 0x0047847C);  // 00478476 call [0x009221C0]
    c.ebx = 0u;  // 0047847C xor ebx, ebx
    c.esp = c.esp + 0x14u;  // 0047847E add esp, 0x14
    W32(c.esp + 0x10u, c.ebx);  // 00478481 mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 00478485 mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.ebx);  // 00478489 mov [esp+0x18], ebx
    Push(c, 0x7F9DACu);  // 0047848D push 0x7F9DAC
    c.ecx = c.esp + 0xCu;  // 00478492 lea ecx, [esp+0x0C]
    W32(c.esp + 0x28u, c.ebx);  // 00478496 mov [esp+0x28], ebx
    CallAt(c, 0x0011EB50, 0x0047849F);  // 0047849A call 0x0011EB50
    Push(c, c.ebx);  // 0047849F push ebx
    c.edx = c.esp + 0x14u;  // 004784A0 lea edx, [esp+0x14]
    Push(c, c.edx);  // 004784A4 push edx
    c.eax = 0xD786B4Cu;  // 004784A5 mov eax, 0xD786B4C
    Push(c, c.eax);  // 004784AA push eax
    c.eax = c.esp + 0x14u;  // 004784AB lea eax, [esp+0x14]
    Push(c, c.eax);  // 004784AF push eax
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 004784B0 mov byte ptr [esp+0x34], 0x01
    CallAt(c, 0x0011F5D0, 0x004784BA);  // 004784B5 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 004784BA add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 004784BD lea ecx, [esp+0x08]
    W8(c.esp + 0x24u, uint8_t((c.ebx & 0xFF)));  // 004784C1 mov byte ptr [esp+0x24], bl
    CallAt(c, 0x0011D640, 0x004784CA);  // 004784C5 call 0x0011D640
    c.ecx = R32(c.esp + 0x18u);  // 004784CA mov ecx, [esp+0x18]
    c.eax = 0u;  // 004784CE xor eax, eax
    c.esi = 0u;  // 004784D0 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 004784D4 setnle al
    if (c.eax == c.ebx) goto loc_00478521;  // 004784D9 jz 0x00478521
    goto loc_004784E0;  // 004784DB jmp 0x004784E0
loc_004784E0:
    if (c.esi < c.ecx) {  // 004784E2 jnb 0x004784ED
        c.ecx = R32(c.esp + 0x10u);  // 004784E4 mov ecx, [esp+0x10]
        c.eax = c.ecx + c.esi * 4;  // 004784E8 lea eax, [ecx+esi*4]
        goto loc_00478505;  // 004784EB jmp 0x00478505
    }
    c.eax = c.esi + 0x1u;  // 004784ED lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 004784F0 lea edx, [eax+0x03]
    Push(c, c.edx);  // 004784F3 push edx
    Push(c, c.eax);  // 004784F4 push eax
    c.ecx = c.esp + 0x18u;  // 004784F5 lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x004784FE);  // 004784F9 call 0x00015A90
    c.eax = R32(c.esp + 0x10u);  // 004784FE mov eax, [esp+0x10]
    c.eax = c.eax + c.esi * 4;  // 00478502 lea eax, [eax+esi*4]
loc_00478505:
    c.eax = R32(c.eax);  // 00478505 mov eax, [eax]
    Push(c, c.eax);  // 00478507 push eax
    CallAt(c, R32(0x922540u), 0x0047850E);  // 00478508 call [0x00922540]
    c.ecx = R32(c.esp + 0x1Cu);  // 0047850E mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 00478512 add esp, 0x04
    c.esi = c.esi + 1u;  // 00478515 inc esi
    c.eax = 0u;  // 00478516 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 0047851A setl al
    if (c.eax != c.ebx) goto loc_004784E0;  // 0047851F jnz 0x004784E0
loc_00478521:
    c.eax = R32(c.esp + 0x10u);  // 00478521 mov eax, [esp+0x10]
    c.esi = Pop(c);  // 00478525 pop esi
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 00478528 mov dword ptr [esp+0x20], 0xFFFFFFFF
    c.ebx = Pop(c);  // 00478530 pop ebx
    if (ua != ub) {  // 00478531 jz 0x0047853C
        Push(c, c.eax);  // 00478533 push eax
        CallAt(c, 0x002F5E10, 0x00478539);  // 00478534 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00478539 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x14u);  // 0047853C mov ecx, [esp+0x14]
    W32(c.fs_base, c.ecx);  // 00478540 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x20u;  // 00478547 add esp, 0x20
    return Ret(c);  // 0047854A ret
}

// BroLvl_oran_CleanupWindowShooters_DeleteLoop (004784DD): the loop of Bro_oran_event3__Cleanup_Window_Shooters: each entity of its array deleted (0x922540), then the array freed (Scr_Free) and the SEH frame closed
void BroLvl_oran_CleanupWindowShooters_DeleteLoop(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = c.ecx;  // 004784DD lea ecx, [ecx]
loc_004784E0:
    if (c.esi < c.ecx) {  // 004784E2 jnb 0x004784ED
        c.ecx = R32(c.esp + 0x10u);  // 004784E4 mov ecx, [esp+0x10]
        c.eax = c.ecx + c.esi * 4;  // 004784E8 lea eax, [ecx+esi*4]
        goto loc_00478505;  // 004784EB jmp 0x00478505
    }
    c.eax = c.esi + 0x1u;  // 004784ED lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 004784F0 lea edx, [eax+0x03]
    Push(c, c.edx);  // 004784F3 push edx
    Push(c, c.eax);  // 004784F4 push eax
    c.ecx = c.esp + 0x18u;  // 004784F5 lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x004784FE);  // 004784F9 call 0x00015A90
    c.eax = R32(c.esp + 0x10u);  // 004784FE mov eax, [esp+0x10]
    c.eax = c.eax + c.esi * 4;  // 00478502 lea eax, [eax+esi*4]
loc_00478505:
    c.eax = R32(c.eax);  // 00478505 mov eax, [eax]
    Push(c, c.eax);  // 00478507 push eax
    CallAt(c, R32(0x922540u), 0x0047850E);  // 00478508 call [0x00922540]
    c.ecx = R32(c.esp + 0x1Cu);  // 0047850E mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 00478512 add esp, 0x04
    c.esi = c.esi + 1u;  // 00478515 inc esi
    c.eax = 0u;  // 00478516 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 0047851A setl al
    if (c.eax != c.ebx) goto loc_004784E0;  // 0047851F jnz 0x004784E0
    c.eax = R32(c.esp + 0x10u);  // 00478521 mov eax, [esp+0x10]
    c.esi = Pop(c);  // 00478525 pop esi
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 00478528 mov dword ptr [esp+0x20], 0xFFFFFFFF
    c.ebx = Pop(c);  // 00478530 pop ebx
    if (ua != ub) {  // 00478531 jz 0x0047853C
        Push(c, c.eax);  // 00478533 push eax
        CallAt(c, 0x002F5E10, 0x00478539);  // 00478534 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00478539 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x14u);  // 0047853C mov ecx, [esp+0x14]
    W32(c.fs_base, c.ecx);  // 00478540 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x20u;  // 00478547 add esp, 0x20
    return Ret(c);  // 0047854A ret
}

// BroLvl_oran_Hanger3EntranceGuys (00478A50): the hanger3_entrance_guys spawners read, each spawned (0x922210), its goal set (0x922B90) and its health set (0x922558)
void BroLvl_oran_Hanger3EntranceGuys(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00478A50 push 0xFFFFFFFF
    Push(c, 0x340486u);  // 00478A52 push 0x340486
    c.eax = R32(c.fs_base);  // 00478A57 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00478A5D push eax
    W32(c.fs_base, c.esp);  // 00478A5E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 00478A65 sub esp, 0x1C
    Push(c, c.ebx);  // 00478A68 push ebx
    c.ebx = 0u;  // 00478A69 xor ebx, ebx
    W32(c.esp + 0x8u, c.ebx);  // 00478A6B mov [esp+0x08], ebx
    W32(c.esp + 0xCu, c.ebx);  // 00478A6F mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 00478A73 mov [esp+0x10], ebx
    Push(c, 0x7F9F48u);  // 00478A77 push 0x7F9F48
    c.ecx = c.esp + 0x8u;  // 00478A7C lea ecx, [esp+0x08]
    W32(c.esp + 0x2Cu, c.ebx);  // 00478A80 mov [esp+0x2C], ebx
    CallAt(c, 0x0011EB50, 0x00478A89);  // 00478A84 call 0x0011EB50
    Push(c, c.ebx);  // 00478A89 push ebx
    c.ecx = c.esp + 0xCu;  // 00478A8A lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00478A8E push ecx
    c.eax = 0x2D36ED4Eu;  // 00478A8F mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 00478A94 push eax
    c.edx = c.esp + 0x10u;  // 00478A95 lea edx, [esp+0x10]
    Push(c, c.edx);  // 00478A99 push edx
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 00478A9A mov byte ptr [esp+0x38], 0x01
    CallAt(c, 0x0011F5D0, 0x00478AA4);  // 00478A9F call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00478AA4 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 00478AA7 lea ecx, [esp+0x04]
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 00478AAB mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x00478AB4);  // 00478AAF call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 00478AB4 mov ecx, [esp+0x10]
    c.eax = 0u;  // 00478AB8 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 00478ABC setnle al
    if (c.eax == c.ebx) goto loc_00478BB6;  // 00478AC1 jz 0x00478BB6
    Push(c, c.ebp);  // 00478AC7 push ebp
    Push(c, c.esi);  // 00478AC8 push esi
    Push(c, c.edi);  // 00478AC9 push edi
    c.edi = 0u;  // 00478ACA xor edi, edi
    c.esi = 0x1u;  // 00478ACC mov esi, 0x01
loc_00478AD1:
    c.ebp = c.esi - 0x1u;  // 00478AD1 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 00478AD6 jnb 0x00478AE0
        c.eax = R32(c.esp + 0x14u);  // 00478AD8 mov eax, [esp+0x14]
        c.eax = c.eax + c.edi;  // 00478ADC add eax, edi
        goto loc_00478AF5;  // 00478ADE jmp 0x00478AF5
    }
    c.ecx = c.esi + 0x3u;  // 00478AE0 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00478AE3 push ecx
    Push(c, c.esi);  // 00478AE4 push esi
    c.ecx = c.esp + 0x1Cu;  // 00478AE5 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x00478AEE);  // 00478AE9 call 0x00015A90
    c.edx = R32(c.esp + 0x14u);  // 00478AEE mov edx, [esp+0x14]
    c.eax = c.edi + c.edx * 1;  // 00478AF2 lea eax, [edi+edx*1]
loc_00478AF5:
    c.eax = R32(c.eax);  // 00478AF5 mov eax, [eax]
    Push(c, c.eax);  // 00478AF7 push eax
    CallAt(c, R32(0x922210u), 0x00478AFE);  // 00478AF8 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00478AFE add esp, 0x04
    if (c.eax == 0) goto loc_00478B97;  // 00478B03 jz 0x00478B97
    c.xmm[0] = X86Xmm{};  // 00478B09 xorps xmm0, xmm0
    ua = c.ebp; ub = R32(c.esp + 0x1Cu);
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00478B10 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00478B16 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00478B1C movss [esp+0x28], xmm0
    if (ua < ub) {  // 00478B22 jnb 0x00478B2C
        c.eax = R32(c.esp + 0x14u);  // 00478B24 mov eax, [esp+0x14]
        c.eax = c.eax + c.edi;  // 00478B28 add eax, edi
        goto loc_00478B41;  // 00478B2A jmp 0x00478B41
    }
    c.ecx = c.esi + 0x3u;  // 00478B2C lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00478B2F push ecx
    Push(c, c.esi);  // 00478B30 push esi
    c.ecx = c.esp + 0x1Cu;  // 00478B31 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x00478B3A);  // 00478B35 call 0x00015A90
    c.edx = R32(c.esp + 0x14u);  // 00478B3A mov edx, [esp+0x14]
    c.eax = c.edi + c.edx * 1;  // 00478B3E lea eax, [edi+edx*1]
loc_00478B41:
    c.eax = R32(c.eax);  // 00478B41 mov eax, [eax]
    Push(c, c.eax);  // 00478B43 push eax
    CallAt(c, R32(0x922B90u), 0x00478B4A);  // 00478B44 call [0x00922B90]
    c.eax = c.eax + 0x64u;  // 00478B4A add eax, 0x64
    W32(c.esp + 0x14u, c.eax);  // 00478B4D mov [esp+0x14], eax
    c.eax = R32(c.esp + 0x20u);  // 00478B51 mov eax, [esp+0x20]
    c.esp = c.esp + 0x4u;  // 00478B55 add esp, 0x04
    if (c.ebp < c.eax) {  // 00478B5A jnb 0x00478B65
        c.ecx = R32(c.esp + 0x14u);  // 00478B5C mov ecx, [esp+0x14]
        c.eax = c.edi + c.ecx * 1;  // 00478B60 lea eax, [edi+ecx*1]
        goto loc_00478B79;  // 00478B63 jmp 0x00478B79
    }
    c.edx = c.esi + 0x3u;  // 00478B65 lea edx, [esi+0x03]
    Push(c, c.edx);  // 00478B68 push edx
    Push(c, c.esi);  // 00478B69 push esi
    c.ecx = c.esp + 0x1Cu;  // 00478B6A lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x00478B73);  // 00478B6E call 0x00015A90
    c.eax = R32(c.esp + 0x14u);  // 00478B73 mov eax, [esp+0x14]
    c.eax = c.eax + c.edi;  // 00478B77 add eax, edi
loc_00478B79:
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00478B79 fild [esp+0x10]
    c.eax = R32(c.eax);  // 00478B7D mov eax, [eax]
    c.ecx = c.esp + 0x20u;  // 00478B7F lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00478B83 push ecx
    FstpF(c, c.esp + 0x14u);  // 00478B84 fstp [esp+0x14]
    c.edx = R32(c.esp + 0x14u);  // 00478B88 mov edx, [esp+0x14]
    Push(c, c.edx);  // 00478B8C push edx
    Push(c, c.eax);  // 00478B8D push eax
    CallAt(c, R32(0x922558u), 0x00478B94);  // 00478B8E call [0x00922558]
    c.esp = c.esp + 0xCu;  // 00478B94 add esp, 0x0C
loc_00478B97:
    c.ecx = R32(c.esp + 0x1Cu);  // 00478B97 mov ecx, [esp+0x1C]
    c.esi = c.esi + 1u;  // 00478B9B inc esi
    c.edx = 0u;  // 00478B9C xor edx, edx
    c.eax = c.esi - 0x1u;  // 00478B9E lea eax, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 00478BA1 add edi, 0x04
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 00478BA6 setl dl
    c.eax = c.edx;  // 00478BA9 mov eax, edx
    if (c.eax != c.ebx) goto loc_00478AD1;  // 00478BAD jnz 0x00478AD1
    c.edi = Pop(c);  // 00478BB3 pop edi
    c.esi = Pop(c);  // 00478BB4 pop esi
    c.ebp = Pop(c);  // 00478BB5 pop ebp
loc_00478BB6:
    c.eax = R32(c.esp + 0x8u);  // 00478BB6 mov eax, [esp+0x08]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 00478BBC mov dword ptr [esp+0x28], 0xFFFFFFFF
    c.ebx = Pop(c);  // 00478BC4 pop ebx
    if (ua != ub) {  // 00478BC5 jz 0x00478BD0
        Push(c, c.eax);  // 00478BC7 push eax
        CallAt(c, 0x002F5E10, 0x00478BCD);  // 00478BC8 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00478BCD add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x1Cu);  // 00478BD0 mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 00478BD4 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 00478BDB add esp, 0x28
    return Ret(c);  // 00478BDE ret
}

// BroLvl_oran_DeleteHangarEntities (00479410): (n) the entities named event4_hanger<n>_entities read (ScrString_AppendInt, ScriptString_ConcatText) and each deleted (0x922540)
void BroLvl_oran_DeleteHangarEntities(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00479410 push 0xFFFFFFFF
    Push(c, 0x340546u);  // 00479412 push 0x340546
    c.eax = R32(c.fs_base);  // 00479417 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0047941D push eax
    W32(c.fs_base, c.esp);  // 0047941E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 00479425 sub esp, 0x14
    Push(c, c.ebx);  // 00479428 push ebx
    c.ebx = 0u;  // 00479429 xor ebx, ebx
    Push(c, c.esi);  // 0047942B push esi
    W32(c.esp + 0x10u, c.ebx);  // 0047942C mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 00479430 mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.ebx);  // 00479434 mov [esp+0x18], ebx
    c.eax = R32(c.esp + 0x2Cu);  // 00479438 mov eax, [esp+0x2C]
    Push(c, c.eax);  // 0047943C push eax
    c.ecx = c.esp + 0x10u;  // 0047943D lea ecx, [esp+0x10]
    Push(c, 0x7FA154u);  // 00479441 push 0x7FA154
    Push(c, c.ecx);  // 00479446 push ecx
    W32(c.esp + 0x30u, c.ebx);  // 00479447 mov [esp+0x30], ebx
    CallAt(c, 0x0011A7D0, 0x00479450);  // 0047944B call 0x0011A7D0
    Push(c, 0x7FA148u);  // 00479450 push 0x7FA148
    Push(c, c.eax);  // 00479455 push eax
    c.edx = c.esp + 0x1Cu;  // 00479456 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0047945A push edx
    W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 0047945B mov byte ptr [esp+0x3C], 0x01
    CallAt(c, 0x0011EEC0, 0x00479465);  // 00479460 call 0x0011EEC0
    Push(c, c.ebx);  // 00479465 push ebx
    c.edx = c.esp + 0x2Cu;  // 00479466 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0047946A push edx
    c.ecx = 0x2D36ED4Eu;  // 0047946B mov ecx, 0x2D36ED4E
    Push(c, c.ecx);  // 00479470 push ecx
    Push(c, c.eax);  // 00479471 push eax
    W8(c.esp + 0x4Cu, uint8_t(0x2u));  // 00479472 mov byte ptr [esp+0x4C], 0x02
    CallAt(c, 0x0011F5D0, 0x0047947C);  // 00479477 call 0x0011F5D0
    c.esp = c.esp + 0x28u;  // 0047947C add esp, 0x28
    c.ecx = c.esp + 0x8u;  // 0047947F lea ecx, [esp+0x08]
    W8(c.esp + 0x24u, uint8_t(0x1u));  // 00479483 mov byte ptr [esp+0x24], 0x01
    CallAt(c, 0x0011D640, 0x0047948D);  // 00479488 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 0047948D lea ecx, [esp+0x0C]
    W8(c.esp + 0x24u, uint8_t((c.ebx & 0xFF)));  // 00479491 mov byte ptr [esp+0x24], bl
    CallAt(c, 0x0011D640, 0x0047949A);  // 00479495 call 0x0011D640
    c.eax = R32(c.esp + 0x18u);  // 0047949A mov eax, [esp+0x18]
    c.ecx = 0u;  // 0047949E xor ecx, ecx
    c.esi = 0u;  // 004794A0 xor esi, esi
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 004794A4 setnle cl
    if (c.ecx == c.ebx) goto loc_004794F1;  // 004794A9 jz 0x004794F1
    goto loc_004794B0;  // 004794AB jmp 0x004794B0
loc_004794B0:
    if (c.esi < c.eax) {  // 004794B2 jnb 0x004794BD
        c.eax = R32(c.esp + 0x10u);  // 004794B4 mov eax, [esp+0x10]
        c.eax = c.eax + c.esi * 4;  // 004794B8 lea eax, [eax+esi*4]
        goto loc_004794D5;  // 004794BB jmp 0x004794D5
    }
    c.eax = c.esi + 0x1u;  // 004794BD lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 004794C0 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 004794C3 push ecx
    Push(c, c.eax);  // 004794C4 push eax
    c.ecx = c.esp + 0x18u;  // 004794C5 lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x004794CE);  // 004794C9 call 0x00015A90
    c.edx = R32(c.esp + 0x10u);  // 004794CE mov edx, [esp+0x10]
    c.eax = c.edx + c.esi * 4;  // 004794D2 lea eax, [edx+esi*4]
loc_004794D5:
    c.eax = R32(c.eax);  // 004794D5 mov eax, [eax]
    Push(c, c.eax);  // 004794D7 push eax
    CallAt(c, R32(0x922540u), 0x004794DE);  // 004794D8 call [0x00922540]
    c.eax = R32(c.esp + 0x1Cu);  // 004794DE mov eax, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 004794E2 add esp, 0x04
    c.esi = c.esi + 1u;  // 004794E5 inc esi
    c.ecx = 0u;  // 004794E6 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 004794EA setl cl
    if (c.ecx != c.ebx) goto loc_004794B0;  // 004794EF jnz 0x004794B0
loc_004794F1:
    c.eax = R32(c.esp + 0x10u);  // 004794F1 mov eax, [esp+0x10]
    c.esi = Pop(c);  // 004794F5 pop esi
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 004794F8 mov dword ptr [esp+0x20], 0xFFFFFFFF
    c.ebx = Pop(c);  // 00479500 pop ebx
    if (ua != ub) {  // 00479501 jz 0x0047950C
        Push(c, c.eax);  // 00479503 push eax
        CallAt(c, 0x002F5E10, 0x00479509);  // 00479504 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00479509 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x14u);  // 0047950C mov ecx, [esp+0x14]
    W32(c.fs_base, c.ecx);  // 00479510 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x20u;  // 00479517 add esp, 0x20
    return Ret(c);  // 0047951A ret
}

// BroLvl_oran_DeleteHangarEntities_DeleteLoop (004794AD): the loop of BroLvl_oran_DeleteHangarEntities: each entity of its array deleted (0x922540), then the array freed and the SEH frame closed
void BroLvl_oran_DeleteHangarEntities_DeleteLoop(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = c.ecx;  // 004794AD lea ecx, [ecx]
loc_004794B0:
    if (c.esi < c.eax) {  // 004794B2 jnb 0x004794BD
        c.eax = R32(c.esp + 0x10u);  // 004794B4 mov eax, [esp+0x10]
        c.eax = c.eax + c.esi * 4;  // 004794B8 lea eax, [eax+esi*4]
        goto loc_004794D5;  // 004794BB jmp 0x004794D5
    }
    c.eax = c.esi + 0x1u;  // 004794BD lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 004794C0 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 004794C3 push ecx
    Push(c, c.eax);  // 004794C4 push eax
    c.ecx = c.esp + 0x18u;  // 004794C5 lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x004794CE);  // 004794C9 call 0x00015A90
    c.edx = R32(c.esp + 0x10u);  // 004794CE mov edx, [esp+0x10]
    c.eax = c.edx + c.esi * 4;  // 004794D2 lea eax, [edx+esi*4]
loc_004794D5:
    c.eax = R32(c.eax);  // 004794D5 mov eax, [eax]
    Push(c, c.eax);  // 004794D7 push eax
    CallAt(c, R32(0x922540u), 0x004794DE);  // 004794D8 call [0x00922540]
    c.eax = R32(c.esp + 0x1Cu);  // 004794DE mov eax, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 004794E2 add esp, 0x04
    c.esi = c.esi + 1u;  // 004794E5 inc esi
    c.ecx = 0u;  // 004794E6 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 004794EA setl cl
    if (c.ecx != c.ebx) goto loc_004794B0;  // 004794EF jnz 0x004794B0
    c.eax = R32(c.esp + 0x10u);  // 004794F1 mov eax, [esp+0x10]
    c.esi = Pop(c);  // 004794F5 pop esi
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 004794F8 mov dword ptr [esp+0x20], 0xFFFFFFFF
    c.ebx = Pop(c);  // 00479500 pop ebx
    if (ua != ub) {  // 00479501 jz 0x0047950C
        Push(c, c.eax);  // 00479503 push eax
        CallAt(c, 0x002F5E10, 0x00479509);  // 00479504 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00479509 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x14u);  // 0047950C mov ecx, [esp+0x14]
    W32(c.fs_base, c.ecx);  // 00479510 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x20u;  // 00479517 add esp, 0x20
    return Ret(c);  // 0047951A ret
}

// BroLvl_oran_DeleteArgEntities (004796D0): the argument entities read (Scr_GetArgStrings) and each deleted (0x922540), then the array freed
void BroLvl_oran_DeleteArgEntities(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 004796D0 push 0xFFFFFFFF
    Push(c, 0x340582u);  // 004796D2 push 0x340582
    c.eax = R32(c.fs_base);  // 004796D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004796DD push eax
    W32(c.fs_base, c.esp);  // 004796DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 004796E5 sub esp, 0x0C
    Push(c, c.ebx);  // 004796E8 push ebx
    Push(c, c.esi);  // 004796E9 push esi
    c.ebx = 0u;  // 004796EA xor ebx, ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 004796EC mov [esp+0x1C], ebx
    W32(c.esp + 0x8u, c.ebx);  // 004796F0 mov [esp+0x08], ebx
    W32(c.esp + 0xCu, c.ebx);  // 004796F4 mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 004796F8 mov [esp+0x10], ebx
    Push(c, c.ebx);  // 004796FC push ebx
    c.ecx = c.esp + 0xCu;  // 004796FD lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00479701 push ecx
    c.eax = 0x2D36ED4Eu;  // 00479702 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 00479707 push eax
    c.edx = c.esp + 0x30u;  // 00479708 lea edx, [esp+0x30]
    Push(c, c.edx);  // 0047970C push edx
    W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 0047970D mov byte ptr [esp+0x2C], 0x01
    CallAt(c, 0x0011F5D0, 0x00479717);  // 00479712 call 0x0011F5D0
    c.ecx = R32(c.esp + 0x20u);  // 00479717 mov ecx, [esp+0x20]
    c.eax = 0u;  // 0047971B xor eax, eax
    c.esp = c.esp + 0x10u;  // 0047971D add esp, 0x10
    c.esi = 0u;  // 00479720 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 00479724 setnle al
    if (c.eax == c.ebx) goto loc_00479771;  // 00479729 jz 0x00479771
    goto loc_00479730;  // 0047972B jmp 0x00479730
loc_00479730:
    if (c.esi < c.ecx) {  // 00479732 jnb 0x0047973D
        c.eax = R32(c.esp + 0x8u);  // 00479734 mov eax, [esp+0x08]
        c.eax = c.eax + c.esi * 4;  // 00479738 lea eax, [eax+esi*4]
        goto loc_00479755;  // 0047973B jmp 0x00479755
    }
    c.eax = c.esi + 0x1u;  // 0047973D lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 00479740 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 00479743 push ecx
    Push(c, c.eax);  // 00479744 push eax
    c.ecx = c.esp + 0x10u;  // 00479745 lea ecx, [esp+0x10]
    CallAt(c, 0x00015A90, 0x0047974E);  // 00479749 call 0x00015A90
    c.edx = R32(c.esp + 0x8u);  // 0047974E mov edx, [esp+0x08]
    c.eax = c.edx + c.esi * 4;  // 00479752 lea eax, [edx+esi*4]
loc_00479755:
    c.eax = R32(c.eax);  // 00479755 mov eax, [eax]
    Push(c, c.eax);  // 00479757 push eax
    CallAt(c, R32(0x922540u), 0x0047975E);  // 00479758 call [0x00922540]
    c.ecx = R32(c.esp + 0x14u);  // 0047975E mov ecx, [esp+0x14]
    c.esp = c.esp + 0x4u;  // 00479762 add esp, 0x04
    c.esi = c.esi + 1u;  // 00479765 inc esi
    c.eax = 0u;  // 00479766 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 0047976A setl al
    if (c.eax != c.ebx) goto loc_00479730;  // 0047976F jnz 0x00479730
loc_00479771:
    c.eax = R32(c.esp + 0x8u);  // 00479771 mov eax, [esp+0x08]
    c.esi = Pop(c);  // 00479775 pop esi
    W8(c.esp + 0x18u, uint8_t((c.ebx & 0xFF)));  // 00479776 mov byte ptr [esp+0x18], bl
    ua = c.eax; ub = c.ebx;
    c.ebx = Pop(c);  // 0047977C pop ebx
    if (ua != ub) {  // 0047977D jz 0x00479788
        Push(c, c.eax);  // 0047977F push eax
        CallAt(c, 0x002F5E10, 0x00479785);  // 00479780 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00479785 add esp, 0x04
    }
    c.ecx = c.esp + 0x1Cu;  // 00479788 lea ecx, [esp+0x1C]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0047978C mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00479799);  // 00479794 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 00479799 mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 0047979D mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x18u;  // 004797A4 add esp, 0x18
    return Ret(c);  // 004797A7 ret
}

// BroLvl_oran_DeleteArgEntities_Loop (0047972D): the loop of FUN_004796d0: each entity of its array deleted (0x922540), then the array freed and its string released
void BroLvl_oran_DeleteArgEntities_Loop(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = c.ecx;  // 0047972D lea ecx, [ecx]
loc_00479730:
    if (c.esi < c.ecx) {  // 00479732 jnb 0x0047973D
        c.eax = R32(c.esp + 0x8u);  // 00479734 mov eax, [esp+0x08]
        c.eax = c.eax + c.esi * 4;  // 00479738 lea eax, [eax+esi*4]
        goto loc_00479755;  // 0047973B jmp 0x00479755
    }
    c.eax = c.esi + 0x1u;  // 0047973D lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 00479740 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 00479743 push ecx
    Push(c, c.eax);  // 00479744 push eax
    c.ecx = c.esp + 0x10u;  // 00479745 lea ecx, [esp+0x10]
    CallAt(c, 0x00015A90, 0x0047974E);  // 00479749 call 0x00015A90
    c.edx = R32(c.esp + 0x8u);  // 0047974E mov edx, [esp+0x08]
    c.eax = c.edx + c.esi * 4;  // 00479752 lea eax, [edx+esi*4]
loc_00479755:
    c.eax = R32(c.eax);  // 00479755 mov eax, [eax]
    Push(c, c.eax);  // 00479757 push eax
    CallAt(c, R32(0x922540u), 0x0047975E);  // 00479758 call [0x00922540]
    c.ecx = R32(c.esp + 0x14u);  // 0047975E mov ecx, [esp+0x14]
    c.esp = c.esp + 0x4u;  // 00479762 add esp, 0x04
    c.esi = c.esi + 1u;  // 00479765 inc esi
    c.eax = 0u;  // 00479766 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 0047976A setl al
    if (c.eax != c.ebx) goto loc_00479730;  // 0047976F jnz 0x00479730
    c.eax = R32(c.esp + 0x8u);  // 00479771 mov eax, [esp+0x08]
    c.esi = Pop(c);  // 00479775 pop esi
    W8(c.esp + 0x18u, uint8_t((c.ebx & 0xFF)));  // 00479776 mov byte ptr [esp+0x18], bl
    ua = c.eax; ub = c.ebx;
    c.ebx = Pop(c);  // 0047977C pop ebx
    if (ua != ub) {  // 0047977D jz 0x00479788
        Push(c, c.eax);  // 0047977F push eax
        CallAt(c, 0x002F5E10, 0x00479785);  // 00479780 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00479785 add esp, 0x04
    }
    c.ecx = c.esp + 0x1Cu;  // 00479788 lea ecx, [esp+0x1C]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0047978C mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00479799);  // 00479794 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 00479799 mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 0047979D mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x18u;  // 004797A4 add esp, 0x18
    return Ret(c);  // 004797A7 ret
}

// Scr_StartThread_ent_pathnode_ORAN (0047A150): the path node node_event6_bloomfield_mg found by targetname (0x9221CC) and a thread started on the entity with it (0x922928, 0x92216C)
void Scr_StartThread_ent_pathnode_ORAN(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0047A150 push 0xFFFFFFFF
    Push(c, 0x34061Du);  // 0047A152 push 0x34061D
    c.eax = R32(c.fs_base);  // 0047A157 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0047A15D push eax
    W32(c.fs_base, c.esp);  // 0047A15E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0047A165 sub esp, 0x08
    Push(c, c.esi);  // 0047A168 push esi
    Push(c, c.edi);  // 0047A169 push edi
    Push(c, 0x82DDA8u);  // 0047A16A push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 0047A16F lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0047A178);  // 0047A173 call 0x0011EB50
    Push(c, 0x7FA1FCu);  // 0047A178 push 0x7FA1FC
    c.ecx = c.esp + 0xCu;  // 0047A17D lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, 0x0u);  // 0047A181 mov dword ptr [esp+0x1C], 0x00
    CallAt(c, 0x0011EB50, 0x0047A18E);  // 0047A189 call 0x0011EB50
    Push(c, 0x0u);  // 0047A18E push 0x00
    Push(c, 0x0u);  // 0047A190 push 0x00
    c.eax = c.esp + 0x14u;  // 0047A192 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0047A196 push eax
    c.ecx = c.esp + 0x14u;  // 0047A197 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0047A19B push ecx
    W8(c.esp + 0x28u, uint8_t(0x1u));  // 0047A19C mov byte ptr [esp+0x28], 0x01
    CallAt(c, R32(0x9221CCu), 0x0047A1A7);  // 0047A1A1 call [0x009221CC]
    c.edi = c.eax;  // 0047A1A7 mov edi, eax
    c.esp = c.esp + 0x10u;  // 0047A1A9 add esp, 0x10
    if (c.edi == 0xFFFFFFFFu) {  // 0047A1AF jnz 0x0047A1B3
        c.edi = 0u;  // 0047A1B1 xor edi, edi
    }
    c.esi = R32(0x921D04u);  // 0047A1B3 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 0047A1B9 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 0047A1BF add esi, 0x8C8
    if (int32_t(c.eax) == 0) {  // 0047A1C7 jnbe 0x0047A1D4
        Push(c, 0x4u);  // 0047A1C9 push 0x04
        Push(c, 0x1u);  // 0047A1CB push 0x01
        c.ecx = c.esi;  // 0047A1CD mov ecx, esi
        CallAt(c, 0x00015A90, 0x0047A1D4);  // 0047A1CF call 0x00015A90
    }
    c.esi = R32(c.esi);  // 0047A1D4 mov esi, [esi]
    c.esi = R32(c.esi);  // 0047A1D6 mov esi, [esi]
    Push(c, 0x10u);  // 0047A1D8 push 0x10
    CallAt(c, R32(0x922928u), 0x0047A1E0);  // 0047A1DA call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0047A1E0 add esp, 0x04
    if (c.eax != 0) {  // 0047A1E5 jz 0x0047A1FC
        W32(c.eax, 0x7F4AACu);  // 0047A1E7 mov dword ptr [eax], 0x7F4AAC
        W32(c.eax + 0x4u, 0x4725D0u);  // 0047A1ED mov dword ptr [eax+0x04], 0x4725D0
        W32(c.eax + 0x8u, c.esi);  // 0047A1F4 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 0047A1F7 mov [eax+0x0C], edi
        goto loc_0047A1FE;  // 0047A1FA jmp 0x0047A1FE
    }
    c.eax = 0u;  // 0047A1FC xor eax, eax
loc_0047A1FE:
    Push(c, 0x0u);  // 0047A1FE push 0x00
    Push(c, c.eax);  // 0047A200 push eax
    Push(c, c.esi);  // 0047A201 push esi
    Push(c, 0x0u);  // 0047A202 push 0x00
    Push(c, 0x0u);  // 0047A204 push 0x00
    Push(c, 0x0u);  // 0047A206 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0047A20E);  // 0047A208 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0047A20E add esp, 0x18
    c.ecx = c.esp + 0x8u;  // 0047A211 lea ecx, [esp+0x08]
    W8(c.esp + 0x18u, uint8_t(0x0u));  // 0047A215 mov byte ptr [esp+0x18], 0x00
    CallAt(c, 0x0011D640, 0x0047A21F);  // 0047A21A call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 0047A21F lea ecx, [esp+0x0C]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0047A223 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0047A230);  // 0047A22B call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 0047A230 mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 0047A234 pop edi
    W32(c.fs_base, c.ecx);  // 0047A235 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0047A23C pop esi
    c.esp = c.esp + 0x14u;  // 0047A23D add esp, 0x14
    return Ret(c);  // 0047A240 ret
}

// BroLvl_oran_FlakvierlingGuys_Loop (0047A550): the loop of BroLvl_oran_FlakvierlingGuys_2: each entity of the array checked (0x922214), DeleteSelfAtEndN threads ("oran_airshow::DeleteSelfAtEndN", 0x9221BC) set up on the valid ones
void BroLvl_oran_FlakvierlingGuys_Loop(X86Context& c) {
    Push(c, c.ecx);  // 0047A550 push ecx
    c.eax = R32(0x921D04u);  // 0047A551 mov eax, [0x00921D04]
    c.ecx = R32(c.eax + 0x944u);  // 0047A556 mov ecx, [eax+0x944]
    if (int32_t(c.ecx) <= 0) goto loc_0047A608;  // 0047A55E jle 0x0047A608
    Push(c, c.ebx);  // 0047A564 push ebx
    Push(c, c.ebp);  // 0047A565 push ebp
    Push(c, c.esi);  // 0047A566 push esi
    Push(c, c.edi);  // 0047A567 push edi
    c.ebx = 0u;  // 0047A568 xor ebx, ebx
    c.edi = 0x1u;  // 0047A56A mov edi, 0x01
loc_0047A570:
    c.esi = c.eax + 0x93Cu;  // 0047A570 lea esi, [eax+0x93C]
    c.eax = R32(c.esi + 0x8u);  // 0047A576 mov eax, [esi+0x08]
    c.ebp = c.edi - 0x1u;  // 0047A579 lea ebp, [edi-0x01]
    if (c.ebp >= c.eax) {  // 0047A57E jb 0x0047A58C
        c.eax = c.edi + 0x3u;  // 0047A580 lea eax, [edi+0x03]
        Push(c, c.eax);  // 0047A583 push eax
        Push(c, c.edi);  // 0047A584 push edi
        c.ecx = c.esi;  // 0047A585 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0047A58C);  // 0047A587 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0047A58C mov eax, [esi]
    c.ecx = R32(c.eax + c.ebx * 1);  // 0047A58E mov ecx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 0047A591 add eax, ebx
    Push(c, c.ecx);  // 0047A593 push ecx
    CallAt(c, R32(0x922214u), 0x0047A59A);  // 0047A594 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0047A59A add esp, 0x04
    if (c.eax != 0) {  // 0047A59F jz 0x0047A5EA
        c.esi = R32(0x921D04u);  // 0047A5A1 mov esi, [0x00921D04]
        c.eax = R32(c.esi + 0x944u);  // 0047A5A7 mov eax, [esi+0x944]
        c.esi = c.esi + 0x93Cu;  // 0047A5AD add esi, 0x93C
        if (c.ebp >= c.eax) {  // 0047A5B5 jb 0x0047A5C3
            c.edx = c.edi + 0x3u;  // 0047A5B7 lea edx, [edi+0x03]
            Push(c, c.edx);  // 0047A5BA push edx
            Push(c, c.edi);  // 0047A5BB push edi
            c.ecx = c.esi;  // 0047A5BC mov ecx, esi
            CallAt(c, 0x00015A90, 0x0047A5C3);  // 0047A5BE call 0x00015A90
        }
        c.esi = R32(c.esi);  // 0047A5C3 mov esi, [esi]
        c.eax = c.esp + 0x10u;  // 0047A5C5 lea eax, [esp+0x10]
        Push(c, 0x7FA240u);  // 0047A5C9 push 0x7FA240
        Push(c, c.eax);  // 0047A5CE push eax
        c.esi = c.esi + c.ebx;  // 0047A5CF add esi, ebx
        CallAt(c, 0x0011D890, 0x0047A5D6);  // 0047A5D1 call 0x0011D890
        c.eax = R32(c.eax);  // 0047A5D6 mov eax, [eax]
        c.ecx = R32(c.esi);  // 0047A5D8 mov ecx, [esi]
        Push(c, c.eax);  // 0047A5DA push eax
        Push(c, 0x710AFFEFu);  // 0047A5DB push 0x710AFFEF
        Push(c, c.ecx);  // 0047A5E0 push ecx
        CallAt(c, R32(0x9221BCu), 0x0047A5E7);  // 0047A5E1 call [0x009221BC]
        c.esp = c.esp + 0x14u;  // 0047A5E7 add esp, 0x14
    }
    c.eax = R32(0x921D04u);  // 0047A5EA mov eax, [0x00921D04]
    c.ecx = R32(c.eax + 0x944u);  // 0047A5EF mov ecx, [eax+0x944]
    c.edi = c.edi + 1u;  // 0047A5F5 inc edi
    c.edx = c.edi - 0x1u;  // 0047A5F6 lea edx, [edi-0x01]
    c.ebx = c.ebx + 0x4u;  // 0047A5F9 add ebx, 0x04
    if (int32_t(c.edx) < int32_t(c.ecx)) goto loc_0047A570;  // 0047A5FE jl 0x0047A570
    c.edi = Pop(c);  // 0047A604 pop edi
    c.esi = Pop(c);  // 0047A605 pop esi
    c.ebp = Pop(c);  // 0047A606 pop ebp
    c.ebx = Pop(c);  // 0047A607 pop ebx
loc_0047A608:
    c.ecx = Pop(c);  // 0047A608 pop ecx
    return Ret(c);  // 0047A609 ret
}

// BroLvl_oran_UnloadPassenger (0047ACE0): (vehicle, seat) the passenger at tag_passenger<seat> of the vehicle's slot array 0xE2A39A33 found (ScrField_Slot_D91E5C5B), unlinked (0x9221A4) and erased from the array (PtrArray_EraseAt_ORAN)
void BroLvl_oran_UnloadPassenger(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0047ACE0 push 0xFFFFFFFF
    Push(c, 0x3406B6u);  // 0047ACE2 push 0x3406B6
    c.eax = R32(c.fs_base);  // 0047ACE7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0047ACED push eax
    W32(c.fs_base, c.esp);  // 0047ACEE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 0047ACF5 sub esp, 0x10
    Push(c, c.ebx);  // 0047ACF8 push ebx
    Push(c, c.ebp);  // 0047ACF9 push ebp
    Push(c, c.esi);  // 0047ACFA push esi
    Push(c, c.edi);  // 0047ACFB push edi
    c.esi = 0u;  // 0047ACFC xor esi, esi
    W32(c.esp + 0x14u, 0x1u);  // 0047ACFE mov dword ptr [esp+0x14], 0x01
    W32(c.esp + 0x10u, 0x4u);  // 0047AD06 mov dword ptr [esp+0x10], 0x04
    c.edi = c.edi;  // 0047AD0E mov edi, edi
loc_0047AD10:
    c.edi = R32(c.esp + 0x30u);  // 0047AD10 mov edi, [esp+0x30]
    Push(c, c.ecx);  // 0047AD14 push ecx
    c.eax = c.esp;  // 0047AD15 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0047AD17 mov [esp+0x20], esp
    W32(c.eax, c.edi);  // 0047AD1B mov [eax], edi
    CallAt(c, 0x00146C40, 0x0047AD22);  // 0047AD1D call 0x00146C40
    c.eax = R32(c.eax + 0x8u);  // 0047AD22 mov eax, [eax+0x08]
    c.ecx = 0u;  // 0047AD25 xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 0047AD27 add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 0047AD2C setl cl
    c.eax = c.ecx;  // 0047AD2F mov eax, ecx
    if (c.eax == 0) goto loc_0047AE75;  // 0047AD33 jz 0x0047AE75
    c.edx = R32(c.esp + 0x34u);  // 0047AD39 mov edx, [esp+0x34]
    Push(c, c.edx);  // 0047AD3D push edx
    c.eax = c.esp + 0x1Cu;  // 0047AD3E lea eax, [esp+0x1C]
    Push(c, 0x7F5C18u);  // 0047AD42 push 0x7F5C18
    Push(c, c.eax);  // 0047AD47 push eax
    CallAt(c, 0x0011A7D0, 0x0047AD4D);  // 0047AD48 call 0x0011A7D0
    c.esp = c.esp + 0xCu;  // 0047AD4D add esp, 0x0C
    Push(c, c.eax);  // 0047AD50 push eax
    Push(c, c.ecx);  // 0047AD51 push ecx
    c.eax = c.esp;  // 0047AD52 mov eax, esp
    W32(c.esp + 0x30u, 0x0u);  // 0047AD54 mov dword ptr [esp+0x30], 0x00
    W32(c.esp + 0x24u, c.esp);  // 0047AD5C mov [esp+0x24], esp
    W32(c.eax, c.edi);  // 0047AD60 mov [eax], edi
    CallAt(c, 0x00146C40, 0x0047AD67);  // 0047AD62 call 0x00146C40
    c.edi = c.eax;  // 0047AD67 mov edi, eax
    c.eax = R32(c.edi + 0x8u);  // 0047AD69 mov eax, [edi+0x08]
    c.esp = c.esp + 0x4u;  // 0047AD6C add esp, 0x04
    if (c.esi >= c.eax) {  // 0047AD71 jb 0x0047AD84
        c.ecx = R32(c.esp + 0x14u);  // 0047AD73 mov ecx, [esp+0x14]
        c.edx = R32(c.esp + 0x18u);  // 0047AD77 mov edx, [esp+0x18]
        Push(c, c.ecx);  // 0047AD7B push ecx
        Push(c, c.edx);  // 0047AD7C push edx
        c.ecx = c.edi;  // 0047AD7D mov ecx, edi
        CallAt(c, 0x00015A90, 0x0047AD84);  // 0047AD7F call 0x00015A90
    }
    c.eax = R32(c.edi);  // 0047AD84 mov eax, [edi]
    c.ebp = c.esi * 4;  // 0047AD86 lea ebp, [esi*4]
    Push(c, c.ecx);  // 0047AD8D push ecx
    c.eax = c.eax + c.ebp;  // 0047AD8E add eax, ebp
    c.eax = R32(c.eax);  // 0047AD90 mov eax, [eax]
    c.ecx = c.esp;  // 0047AD92 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 0047AD94 mov [esp+0x24], esp
    W32(c.ecx, c.eax);  // 0047AD98 mov [ecx], eax
    CallAt(c, 0x0012CBB0, 0x0047AD9F);  // 0047AD9A call 0x0012CBB0
    c.esp = c.esp + 0x4u;  // 0047AD9F add esp, 0x04
    Push(c, c.eax);  // 0047ADA2 push eax
    CallAt(c, 0x0011D820, 0x0047ADA8);  // 0047ADA3 call 0x0011D820
    c.esp = c.esp + 0x8u;  // 0047ADA8 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 0047ADAB lea ecx, [esp+0x18]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0047ADAF mov bl, al
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 0047ADB1 mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0047ADBE);  // 0047ADB9 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_0047AE5D;  // 0047ADC0 jz 0x0047AE5D
    c.ebx = R32(c.esp + 0x30u);  // 0047ADC6 mov ebx, [esp+0x30]
    Push(c, c.ecx);  // 0047ADCA push ecx
    c.eax = c.esp;  // 0047ADCB mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0047ADCD mov [esp+0x20], esp
    W32(c.eax, c.ebx);  // 0047ADD1 mov [eax], ebx
    CallAt(c, 0x00146C40, 0x0047ADD8);  // 0047ADD3 call 0x00146C40
    c.edi = c.eax;  // 0047ADD8 mov edi, eax
    c.eax = R32(c.edi + 0x8u);  // 0047ADDA mov eax, [edi+0x08]
    c.esp = c.esp + 0x4u;  // 0047ADDD add esp, 0x04
    if (c.esi >= c.eax) {  // 0047ADE2 jb 0x0047ADF5
        c.ecx = R32(c.esp + 0x10u);  // 0047ADE4 mov ecx, [esp+0x10]
        c.edx = R32(c.esp + 0x14u);  // 0047ADE8 mov edx, [esp+0x14]
        Push(c, c.ecx);  // 0047ADEC push ecx
        Push(c, c.edx);  // 0047ADED push edx
        c.ecx = c.edi;  // 0047ADEE mov ecx, edi
        CallAt(c, 0x00015A90, 0x0047ADF5);  // 0047ADF0 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 0047ADF5 mov eax, [edi]
    c.eax = c.eax + c.ebp;  // 0047ADF7 add eax, ebp
    c.eax = R32(c.eax);  // 0047ADF9 mov eax, [eax]
    Push(c, 0xD6E32CDu);  // 0047ADFB push 0xD6E32CD
    Push(c, c.eax);  // 0047AE00 push eax
    CallAt(c, R32(0x9221A4u), 0x0047AE07);  // 0047AE01 call [0x009221A4]
    c.esp = c.esp + 0x4u;  // 0047AE07 add esp, 0x04
    c.eax = c.esp;  // 0047AE0A mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0047AE0C mov [esp+0x20], esp
    W32(c.eax, c.ebx);  // 0047AE10 mov [eax], ebx
    CallAt(c, 0x00146C40, 0x0047AE17);  // 0047AE12 call 0x00146C40
    c.edi = R32(c.eax + 0x8u);  // 0047AE17 mov edi, [eax+0x08]
    c.esp = c.esp + 0x4u;  // 0047AE1A add esp, 0x04
    ua = c.esi; ub = c.edi;
    c.ebp = c.esi;  // 0047AE1F mov ebp, esi
    if (ua >= ub) goto loc_0047AE4A;  // 0047AE21 jnb 0x0047AE4A
    c.edx = R32(c.eax);  // 0047AE23 mov edx, [eax]
    c.edi = c.edx + c.edi * 4;  // 0047AE25 lea edi, [edx+edi*4]
    if (c.edx == c.edi) goto loc_0047AE4A;  // 0047AE2A jz 0x0047AE4A
    c.esp = c.esp;  // 0047AE2C lea esp, [esp]
loc_0047AE30:
    if (c.ebp != 0) {  // 0047AE32 jz 0x0047AE3E
        c.edx = c.edx + 0x4u;  // 0047AE34 add edx, 0x04
        c.ebp = c.ebp - 1u;  // 0047AE37 dec ebp
        if (c.edx != c.edi) goto loc_0047AE30;  // 0047AE3A jnz 0x0047AE30
        goto loc_0047AE4A;  // 0047AE3C jmp 0x0047AE4A
    }
    if (c.edx == c.edi) goto loc_0047AE4A;  // 0047AE40 jz 0x0047AE4A
    Push(c, c.edx);  // 0047AE42 push edx
    c.ecx = c.eax;  // 0047AE43 mov ecx, eax
    CallAt(c, 0x004AFB70, 0x0047AE4A);  // 0047AE45 call 0x004AFB70
loc_0047AE4A:
    c.ecx = R32(c.esp + 0x10u);  // 0047AE4A mov ecx, [esp+0x10]
    c.eax = R32(c.esp + 0x14u);  // 0047AE4E mov eax, [esp+0x14]
    c.esi = c.esi - 1u;  // 0047AE52 dec esi
    c.ecx = c.ecx - 1u;  // 0047AE53 dec ecx
    c.eax = c.eax - 1u;  // 0047AE54 dec eax
    W32(c.esp + 0x10u, c.ecx);  // 0047AE55 mov [esp+0x10], ecx
    W32(c.esp + 0x14u, c.eax);  // 0047AE59 mov [esp+0x14], eax
loc_0047AE5D:
    c.ecx = R32(c.esp + 0x10u);  // 0047AE5D mov ecx, [esp+0x10]
    c.eax = R32(c.esp + 0x14u);  // 0047AE61 mov eax, [esp+0x14]
    c.esi = c.esi + 1u;  // 0047AE65 inc esi
    c.ecx = c.ecx + 1u;  // 0047AE66 inc ecx
    c.eax = c.eax + 1u;  // 0047AE67 inc eax
    W32(c.esp + 0x10u, c.ecx);  // 0047AE68 mov [esp+0x10], ecx
    W32(c.esp + 0x14u, c.eax);  // 0047AE6C mov [esp+0x14], eax
    goto loc_0047AD10;  // 0047AE70 jmp 0x0047AD10
loc_0047AE75:
    c.ecx = R32(c.esp + 0x20u);  // 0047AE75 mov ecx, [esp+0x20]
    c.edi = Pop(c);  // 0047AE79 pop edi
    c.esi = Pop(c);  // 0047AE7A pop esi
    c.ebp = Pop(c);  // 0047AE7B pop ebp
    W32(c.fs_base, c.ecx);  // 0047AE7C mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0047AE83 pop ebx
    c.esp = c.esp + 0x1Cu;  // 0047AE84 add esp, 0x1C
    return Ret(c);  // 0047AE87 ret
}

// BroLvl_oran_FindVehicleByTargetname (0047CCC0): (out, name) the level object's vehicle array (+0x790) searched for the vehicle whose targetname is name; *out = it, or the default word 0x922E84
void BroLvl_oran_FindVehicleByTargetname(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0047CCC0 push 0xFFFFFFFF
    Push(c, 0x340848u);  // 0047CCC2 push 0x340848
    c.eax = R32(c.fs_base);  // 0047CCC7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0047CCCD push eax
    W32(c.fs_base, c.esp);  // 0047CCCE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0047CCD5 push ecx
    Push(c, c.ebx);  // 0047CCD6 push ebx
    Push(c, c.esi);  // 0047CCD7 push esi
    Push(c, c.edi);  // 0047CCD8 push edi
    c.eax = R32(0x921D04u);  // 0047CCD9 mov eax, [0x00921D04]
    c.ecx = R32(c.eax + 0x798u);  // 0047CCDE mov ecx, [eax+0x798]
    c.edx = 0u;  // 0047CCE4 xor edx, edx
    c.esi = 0u;  // 0047CCE6 xor esi, esi
    SetLow8(c.edx, (int32_t(c.ecx) > 0) ? 1u : 0u);  // 0047CCEA setnle dl
    W32(c.esp + 0x18u, 0x0u);  // 0047CCED mov dword ptr [esp+0x18], 0x00
    c.ecx = c.edx;  // 0047CCF5 mov ecx, edx
    if (c.ecx == 0) goto loc_0047CD70;  // 0047CCF9 jz 0x0047CD70
    goto loc_0047CD00;  // 0047CCFB jmp 0x0047CD00
loc_0047CD00:
    c.edi = c.eax + 0x790u;  // 0047CD00 lea edi, [eax+0x790]
    if (c.esi < R32(c.edi + 0x8u)) {  // 0047CD09 jnb 0x0047CD12
        c.eax = R32(c.edi);  // 0047CD0B mov eax, [edi]
        c.ecx = c.eax + c.esi * 4;  // 0047CD0D lea ecx, [eax+esi*4]
        goto loc_0047CD26;  // 0047CD10 jmp 0x0047CD26
    }
    c.eax = c.esi + 0x1u;  // 0047CD12 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 0047CD15 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 0047CD18 push ecx
    Push(c, c.eax);  // 0047CD19 push eax
    c.ecx = c.edi;  // 0047CD1A mov ecx, edi
    CallAt(c, 0x00015A90, 0x0047CD21);  // 0047CD1C call 0x00015A90
    c.edx = R32(c.edi);  // 0047CD21 mov edx, [edi]
    c.ecx = c.edx + c.esi * 4;  // 0047CD23 lea ecx, [edx+esi*4]
loc_0047CD26:
    c.eax = c.esp + 0xCu;  // 0047CD26 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0047CD2A push eax
    CallAt(c, 0x00119EF0, 0x0047CD30);  // 0047CD2B call 0x00119EF0
    c.ecx = c.esp + 0x24u;  // 0047CD30 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0047CD34 push ecx
    Push(c, c.eax);  // 0047CD35 push eax
    W8(c.esp + 0x20u, uint8_t(0x1u));  // 0047CD36 mov byte ptr [esp+0x20], 0x01
    CallAt(c, 0x0011D820, 0x0047CD40);  // 0047CD3B call 0x0011D820
    c.esp = c.esp + 0x8u;  // 0047CD40 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 0047CD43 lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0047CD47 mov bl, al
    W8(c.esp + 0x18u, uint8_t(0x0u));  // 0047CD49 mov byte ptr [esp+0x18], 0x00
    CallAt(c, 0x0011D640, 0x0047CD53);  // 0047CD4E call 0x0011D640
    if ((c.ebx & 0xFF) != 0) goto loc_0047CDA1;  // 0047CD55 jnz 0x0047CDA1
    c.eax = R32(0x921D04u);  // 0047CD57 mov eax, [0x00921D04]
    c.ecx = R32(c.eax + 0x798u);  // 0047CD5C mov ecx, [eax+0x798]
    c.edx = 0u;  // 0047CD62 xor edx, edx
    c.esi = c.esi + 1u;  // 0047CD64 inc esi
    SetLow8(c.edx, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 0047CD67 setl dl
    c.ecx = c.edx;  // 0047CD6A mov ecx, edx
    if (c.ecx != 0) goto loc_0047CD00;  // 0047CD6E jnz 0x0047CD00
loc_0047CD70:
    c.esi = R32(c.esp + 0x20u);  // 0047CD70 mov esi, [esp+0x20]
    c.edx = R32(0x922E84u);  // 0047CD74 mov edx, [0x00922E84]
    W32(c.esi, c.edx);  // 0047CD7A mov [esi], edx
loc_0047CD7C:
    c.ecx = c.esp + 0x24u;  // 0047CD7C lea ecx, [esp+0x24]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0047CD80 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0047CD8D);  // 0047CD88 call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 0047CD8D mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 0047CD91 pop edi
    c.eax = c.esi;  // 0047CD92 mov eax, esi
    c.esi = Pop(c);  // 0047CD94 pop esi
    c.ebx = Pop(c);  // 0047CD95 pop ebx
    W32(c.fs_base, c.ecx);  // 0047CD96 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0047CD9D add esp, 0x10
    return Ret(c);  // 0047CDA0 ret
loc_0047CDA1:
    c.edi = R32(0x921D04u);  // 0047CDA1 mov edi, [0x00921D04]
    c.eax = R32(c.edi + 0x798u);  // 0047CDA7 mov eax, [edi+0x798]
    c.edi = c.edi + 0x790u;  // 0047CDAD add edi, 0x790
    if (c.esi >= c.eax) {  // 0047CDB5 jb 0x0047CDC6
        c.ecx = c.esi + 0x4u;  // 0047CDB7 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 0047CDBA push ecx
        c.edx = c.esi + 0x1u;  // 0047CDBB lea edx, [esi+0x01]
        Push(c, c.edx);  // 0047CDBE push edx
        c.ecx = c.edi;  // 0047CDBF mov ecx, edi
        CallAt(c, 0x00015A90, 0x0047CDC6);  // 0047CDC1 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 0047CDC6 mov eax, [edi]
    c.ecx = R32(c.eax + c.esi * 4);  // 0047CDC8 mov ecx, [eax+esi*4]
    c.eax = c.eax + c.esi * 4;  // 0047CDCB lea eax, [eax+esi*4]
    c.esi = R32(c.esp + 0x20u);  // 0047CDCE mov esi, [esp+0x20]
    W32(c.esi, c.ecx);  // 0047CDD2 mov [esi], ecx
    goto loc_0047CD7C;  // 0047CDD4 jmp 0x0047CD7C
}

// BroLvl_oran_FindVehicleByTargetname_Loop (0047CCFD): the loop of BroLvl_oran_FindVehicleByTargetname: the level object's vehicle array (+0x790) searched for the one whose targetname equals the argument (ScriptString_EqualsString); the default word 0x922E84 when none
void BroLvl_oran_FindVehicleByTargetname_Loop(X86Context& c) {
    c.ecx = c.ecx;  // 0047CCFD lea ecx, [ecx]
loc_0047CD00:
    c.edi = c.eax + 0x790u;  // 0047CD00 lea edi, [eax+0x790]
    if (c.esi < R32(c.edi + 0x8u)) {  // 0047CD09 jnb 0x0047CD12
        c.eax = R32(c.edi);  // 0047CD0B mov eax, [edi]
        c.ecx = c.eax + c.esi * 4;  // 0047CD0D lea ecx, [eax+esi*4]
        goto loc_0047CD26;  // 0047CD10 jmp 0x0047CD26
    }
    c.eax = c.esi + 0x1u;  // 0047CD12 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 0047CD15 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 0047CD18 push ecx
    Push(c, c.eax);  // 0047CD19 push eax
    c.ecx = c.edi;  // 0047CD1A mov ecx, edi
    CallAt(c, 0x00015A90, 0x0047CD21);  // 0047CD1C call 0x00015A90
    c.edx = R32(c.edi);  // 0047CD21 mov edx, [edi]
    c.ecx = c.edx + c.esi * 4;  // 0047CD23 lea ecx, [edx+esi*4]
loc_0047CD26:
    c.eax = c.esp + 0xCu;  // 0047CD26 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0047CD2A push eax
    CallAt(c, 0x00119EF0, 0x0047CD30);  // 0047CD2B call 0x00119EF0
    c.ecx = c.esp + 0x24u;  // 0047CD30 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0047CD34 push ecx
    Push(c, c.eax);  // 0047CD35 push eax
    W8(c.esp + 0x20u, uint8_t(0x1u));  // 0047CD36 mov byte ptr [esp+0x20], 0x01
    CallAt(c, 0x0011D820, 0x0047CD40);  // 0047CD3B call 0x0011D820
    c.esp = c.esp + 0x8u;  // 0047CD40 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 0047CD43 lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0047CD47 mov bl, al
    W8(c.esp + 0x18u, uint8_t(0x0u));  // 0047CD49 mov byte ptr [esp+0x18], 0x00
    CallAt(c, 0x0011D640, 0x0047CD53);  // 0047CD4E call 0x0011D640
    if ((c.ebx & 0xFF) != 0) goto loc_0047CDA1;  // 0047CD55 jnz 0x0047CDA1
    c.eax = R32(0x921D04u);  // 0047CD57 mov eax, [0x00921D04]
    c.ecx = R32(c.eax + 0x798u);  // 0047CD5C mov ecx, [eax+0x798]
    c.edx = 0u;  // 0047CD62 xor edx, edx
    c.esi = c.esi + 1u;  // 0047CD64 inc esi
    SetLow8(c.edx, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 0047CD67 setl dl
    c.ecx = c.edx;  // 0047CD6A mov ecx, edx
    if (c.ecx != 0) goto loc_0047CD00;  // 0047CD6E jnz 0x0047CD00
    c.esi = R32(c.esp + 0x20u);  // 0047CD70 mov esi, [esp+0x20]
    c.edx = R32(0x922E84u);  // 0047CD74 mov edx, [0x00922E84]
    W32(c.esi, c.edx);  // 0047CD7A mov [esi], edx
loc_0047CD7C:
    c.ecx = c.esp + 0x24u;  // 0047CD7C lea ecx, [esp+0x24]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0047CD80 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0047CD8D);  // 0047CD88 call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 0047CD8D mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 0047CD91 pop edi
    c.eax = c.esi;  // 0047CD92 mov eax, esi
    c.esi = Pop(c);  // 0047CD94 pop esi
    c.ebx = Pop(c);  // 0047CD95 pop ebx
    W32(c.fs_base, c.ecx);  // 0047CD96 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0047CD9D add esp, 0x10
    return Ret(c);  // 0047CDA0 ret
loc_0047CDA1:
    c.edi = R32(0x921D04u);  // 0047CDA1 mov edi, [0x00921D04]
    c.eax = R32(c.edi + 0x798u);  // 0047CDA7 mov eax, [edi+0x798]
    c.edi = c.edi + 0x790u;  // 0047CDAD add edi, 0x790
    if (c.esi >= c.eax) {  // 0047CDB5 jb 0x0047CDC6
        c.ecx = c.esi + 0x4u;  // 0047CDB7 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 0047CDBA push ecx
        c.edx = c.esi + 0x1u;  // 0047CDBB lea edx, [esi+0x01]
        Push(c, c.edx);  // 0047CDBE push edx
        c.ecx = c.edi;  // 0047CDBF mov ecx, edi
        CallAt(c, 0x00015A90, 0x0047CDC6);  // 0047CDC1 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 0047CDC6 mov eax, [edi]
    c.ecx = R32(c.eax + c.esi * 4);  // 0047CDC8 mov ecx, [eax+esi*4]
    c.eax = c.eax + c.esi * 4;  // 0047CDCB lea eax, [eax+esi*4]
    c.esi = R32(c.esp + 0x20u);  // 0047CDCE mov esi, [esp+0x20]
    W32(c.esi, c.ecx);  // 0047CDD2 mov [esi], ecx
    goto loc_0047CD7C;  // 0047CDD4 jmp 0x0047CD7C
}

// BroLvl_oran_HalftrackByModel (0047CDE0): (name) the vehicle found by targetname (BroLvl_oran_FindVehicleByTargetname), checked (0x922214, 0x92287C), and by its model (v_m3a1_halftrack_troop_desert or v_m3a1_halftrack_75mm) a thread started on it (0x922928, 0x92216C)
void BroLvl_oran_HalftrackByModel(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0047CDE0 push 0xFFFFFFFF
    Push(c, 0x34088Cu);  // 0047CDE2 push 0x34088C
    c.eax = R32(c.fs_base);  // 0047CDE7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0047CDED push eax
    W32(c.fs_base, c.esp);  // 0047CDEE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 0047CDF5 sub esp, 0x14
    Push(c, c.ebx);  // 0047CDF8 push ebx
    Push(c, c.esi);  // 0047CDF9 push esi
    Push(c, c.edi);  // 0047CDFA push edi
    W32(c.esp + 0x14u, 0x0u);  // 0047CDFB mov dword ptr [esp+0x14], 0x00
    Push(c, c.ecx);  // 0047CE03 push ecx
    c.eax = c.esp + 0x34u;  // 0047CE04 lea eax, [esp+0x34]
    c.ecx = c.esp;  // 0047CE08 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0047CE0A mov [esp+0x20], esp
    Push(c, c.eax);  // 0047CE0E push eax
    W32(c.esp + 0x30u, 0x0u);  // 0047CE0F mov dword ptr [esp+0x30], 0x00
    CallAt(c, 0x0011D5E0, 0x0047CE1C);  // 0047CE17 call 0x0011D5E0
    c.ecx = c.esp + 0x14u;  // 0047CE1C lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0047CE20 push ecx
    CallAt(c, 0x0047CCC0, 0x0047CE26);  // 0047CE21 call 0x0047CCC0
    c.esi = R32(c.esp + 0x18u);  // 0047CE26 mov esi, [esp+0x18]
    Push(c, c.esi);  // 0047CE2A push esi
    CallAt(c, R32(0x922214u), 0x0047CE31);  // 0047CE2B call [0x00922214]
    c.esp = c.esp + 0xCu;  // 0047CE31 add esp, 0x0C
    if (c.eax == 0) goto loc_0047CF3A;  // 0047CE36 jz 0x0047CF3A
    c.edx = c.esp + 0x34u;  // 0047CE3C lea edx, [esp+0x34]
    Push(c, c.edx);  // 0047CE40 push edx
    Push(c, c.esi);  // 0047CE41 push esi
    CallAt(c, R32(0x92287Cu), 0x0047CE48);  // 0047CE42 call [0x0092287C]
    c.esp = c.esp + 0x8u;  // 0047CE48 add esp, 0x08
    c.eax = c.esp + 0x1Cu;  // 0047CE4B lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0047CE4F push eax
    c.ecx = c.esp + 0x14u;  // 0047CE50 lea ecx, [esp+0x14]
    CallAt(c, 0x00119DE0, 0x0047CE59);  // 0047CE54 call 0x00119DE0
    Push(c, 0x7FA2C4u);  // 0047CE59 push 0x7FA2C4
    c.ebx = 0x1u;  // 0047CE5E mov ebx, 0x01
    Push(c, c.eax);  // 0047CE63 push eax
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 0047CE64 mov byte ptr [esp+0x30], 0x01
    W32(c.esp + 0x1Cu, c.ebx);  // 0047CE69 mov [esp+0x1C], ebx
    CallAt(c, 0x0011D7C0, 0x0047CE72);  // 0047CE6D call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0047CE72 add esp, 0x08
    if ((c.eax & 0xFF) == 0) {  // 0047CE77 jnz 0x0047CEAF
        c.ecx = c.esp + 0x18u;  // 0047CE79 lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 0047CE7D push ecx
        c.ecx = c.esp + 0x14u;  // 0047CE7E lea ecx, [esp+0x14]
        CallAt(c, 0x00119DE0, 0x0047CE87);  // 0047CE82 call 0x00119DE0
        Push(c, 0x7FA288u);  // 0047CE87 push 0x7FA288
        c.ebx = 0x3u;  // 0047CE8C mov ebx, 0x03
        Push(c, c.eax);  // 0047CE91 push eax
        W32(c.esp + 0x30u, 0x2u);  // 0047CE92 mov dword ptr [esp+0x30], 0x02
        W32(c.esp + 0x1Cu, c.ebx);  // 0047CE9A mov [esp+0x1C], ebx
        CallAt(c, 0x0011D7C0, 0x0047CEA3);  // 0047CE9E call 0x0011D7C0
        c.esp = c.esp + 0x8u;  // 0047CEA3 add esp, 0x08
        ua = (c.eax & 0xFF);
        W8(c.esp + 0xFu, uint8_t(0x0u));  // 0047CEA8 mov byte ptr [esp+0x0F], 0x00
        if (ua == 0) goto loc_0047CEB4;  // 0047CEAD jz 0x0047CEB4
    }
    W8(c.esp + 0xFu, uint8_t(0x1u));  // 0047CEAF mov byte ptr [esp+0x0F], 0x01
loc_0047CEB4:
    ua = (c.ebx & 0xFF); ub = 0x2u;
    W32(c.esp + 0x28u, 0x1u);  // 0047CEB7 mov dword ptr [esp+0x28], 0x01
    if ((ua & ub) != 0) {  // 0047CEBF jz 0x0047CED1
        c.ebx = c.ebx & 0xFFFFFFFDu;  // 0047CEC1 and ebx, 0xFFFFFFFD
        c.ecx = c.esp + 0x18u;  // 0047CEC4 lea ecx, [esp+0x18]
        W32(c.esp + 0x14u, c.ebx);  // 0047CEC8 mov [esp+0x14], ebx
        CallAt(c, 0x0011D640, 0x0047CED1);  // 0047CECC call 0x0011D640
    }
    ua = (c.ebx & 0xFF); ub = 0x1u;
    W32(c.esp + 0x28u, 0x0u);  // 0047CED4 mov dword ptr [esp+0x28], 0x00
    if ((ua & ub) != 0) {  // 0047CEDC jz 0x0047CEE7
        c.ecx = c.esp + 0x1Cu;  // 0047CEDE lea ecx, [esp+0x1C]
        CallAt(c, 0x0011D640, 0x0047CEE7);  // 0047CEE2 call 0x0011D640
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xFu)));  // 0047CEE7 mov al, byte ptr [esp+0x0F]
    if ((c.eax & 0xFF) == 0) goto loc_0047CF3A;  // 0047CEED jz 0x0047CF3A
    c.edi = R32(c.esp + 0x34u);  // 0047CEEF mov edi, [esp+0x34]
    if (c.edi == 0xFFFFFFFFu) goto loc_0047CF3A;  // 0047CEF6 jz 0x0047CF3A
    Push(c, c.ecx);  // 0047CEF8 push ecx
    c.eax = c.esp;  // 0047CEF9 mov eax, esp
    W32(c.eax, c.esi);  // 0047CEFB mov [eax], esi
    CallAt(c, 0x0012C270, 0x0047CF02);  // 0047CEFD call 0x0012C270
    Push(c, 0xCu);  // 0047CF02 push 0x0C
    W32(c.eax, c.edi);  // 0047CF04 mov [eax], edi
    CallAt(c, R32(0x922928u), 0x0047CF0C);  // 0047CF06 call [0x00922928]
    c.esp = c.esp + 0x8u;  // 0047CF0C add esp, 0x08
    if (c.eax != 0) {  // 0047CF11 jz 0x0047CF25
        W32(c.eax, 0x7F5BA0u);  // 0047CF13 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x46E850u);  // 0047CF19 mov dword ptr [eax+0x04], 0x46E850
        W32(c.eax + 0x8u, c.esi);  // 0047CF20 mov [eax+0x08], esi
        goto loc_0047CF27;  // 0047CF23 jmp 0x0047CF27
    }
    c.eax = 0u;  // 0047CF25 xor eax, eax
loc_0047CF27:
    Push(c, 0x0u);  // 0047CF27 push 0x00
    Push(c, c.eax);  // 0047CF29 push eax
    Push(c, c.esi);  // 0047CF2A push esi
    Push(c, 0x0u);  // 0047CF2B push 0x00
    Push(c, 0x0u);  // 0047CF2D push 0x00
    Push(c, 0x0u);  // 0047CF2F push 0x00
    CallAt(c, R32(0x92216Cu), 0x0047CF37);  // 0047CF31 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0047CF37 add esp, 0x18
loc_0047CF3A:
    c.ecx = c.esp + 0x30u;  // 0047CF3A lea ecx, [esp+0x30]
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 0047CF3E mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0047CF4B);  // 0047CF46 call 0x0011D640
    c.ecx = R32(c.esp + 0x20u);  // 0047CF4B mov ecx, [esp+0x20]
    c.edi = Pop(c);  // 0047CF4F pop edi
    c.esi = Pop(c);  // 0047CF50 pop esi
    W32(c.fs_base, c.ecx);  // 0047CF51 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0047CF58 pop ebx
    c.esp = c.esp + 0x20u;  // 0047CF59 add esp, 0x20
    return Ret(c);  // 0047CF5C ret
}

// BroLvl_oran_SquadMoveup (0047DC90): ends on "oran::Squad_Moveup" (0x9221C0); the entity's strings and its field 0xCE29C482 read and a move thread started (BroLvl_oran_StartThread4742A0); entities deleted (0x922540)
void BroLvl_oran_SquadMoveup(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0047DC90 push 0xFFFFFFFF
    Push(c, 0x3409A2u);  // 0047DC92 push 0x3409A2
    c.eax = R32(c.fs_base);  // 0047DC97 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0047DC9D push eax
    W32(c.fs_base, c.esp);  // 0047DC9E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0047DCA5 sub esp, 0x0C
    Push(c, c.ebx);  // 0047DCA8 push ebx
    Push(c, c.esi);  // 0047DCA9 push esi
    c.eax = c.esp + 0x10u;  // 0047DCAA lea eax, [esp+0x10]
    Push(c, 0x7FA414u);  // 0047DCAE push 0x7FA414
    Push(c, c.eax);  // 0047DCB3 push eax
    CallAt(c, 0x0011D890, 0x0047DCB9);  // 0047DCB4 call 0x0011D890
    c.eax = R32(c.eax);  // 0047DCB9 mov eax, [eax]
    c.esi = R32(c.esp + 0x2Cu);  // 0047DCBB mov esi, [esp+0x2C]
    Push(c, c.eax);  // 0047DCBF push eax
    Push(c, 0xE2A210CFu);  // 0047DCC0 push 0xE2A210CF
    Push(c, c.esi);  // 0047DCC5 push esi
    CallAt(c, R32(0x9221C0u), 0x0047DCCC);  // 0047DCC6 call [0x009221C0]
    c.esp = c.esp + 0x14u;  // 0047DCCC add esp, 0x14
    Push(c, 0x0u);  // 0047DCCF push 0x00
    c.ecx = c.esp + 0x10u;  // 0047DCD1 lea ecx, [esp+0x10]
    CallAt(c, 0x0011D5D0, 0x0047DCDA);  // 0047DCD5 call 0x0011D5D0
    c.ecx = c.esp + 0x10u;  // 0047DCDA lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0047DCDE push ecx
    c.ecx = c.esp + 0x28u;  // 0047DCDF lea ecx, [esp+0x28]
    W32(c.esp + 0x20u, 0x0u);  // 0047DCE3 mov dword ptr [esp+0x20], 0x00
    CallAt(c, 0x0011A0D0, 0x0047DCF0);  // 0047DCEB call 0x0011A0D0
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x10u;  // 0047DCF3 lea ecx, [esp+0x10]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 0047DCF7 setnz bl
    CallAt(c, 0x0011D640, 0x0047DCFF);  // 0047DCFA call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 0047DD01 jz 0x0047DD94
        c.edx = c.esp + 0x10u;  // 0047DD07 lea edx, [esp+0x10]
        Push(c, c.edx);  // 0047DD0B push edx
        c.ecx = c.esp + 0x28u;  // 0047DD0C lea ecx, [esp+0x28]
        CallAt(c, 0x0011A0D0, 0x0047DD15);  // 0047DD10 call 0x0011A0D0
        Push(c, c.eax);  // 0047DD15 push eax
        c.ecx = c.esp + 0x10u;  // 0047DD16 lea ecx, [esp+0x10]
        W8(c.esp + 0x20u, uint8_t(0x1u));  // 0047DD1A mov byte ptr [esp+0x20], 0x01
        CallAt(c, 0x0011D600, 0x0047DD24);  // 0047DD1F call 0x0011D600
        c.ecx = c.esp + 0x10u;  // 0047DD24 lea ecx, [esp+0x10]
        W8(c.esp + 0x1Cu, uint8_t(0x0u));  // 0047DD28 mov byte ptr [esp+0x1C], 0x00
        CallAt(c, 0x0011D640, 0x0047DD32);  // 0047DD2D call 0x0011D640
        Push(c, c.ecx);  // 0047DD32 push ecx
        c.eax = c.esp;  // 0047DD33 mov eax, esp
        W32(c.eax, c.esi);  // 0047DD35 mov [eax], esi
        c.eax = c.esp + 0xFu;  // 0047DD37 lea eax, [esp+0x0F]
        W32(c.esp + 0x14u, c.esp);  // 0047DD3B mov [esp+0x14], esp
        Push(c, c.eax);  // 0047DD3F push eax
        CallAt(c, 0x0018F8D0, 0x0047DD45);  // 0047DD40 call 0x0018F8D0
        SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0047DD45 mov cl, byte ptr [eax]
        c.esp = c.esp + 0x8u;  // 0047DD47 add esp, 0x08
        if ((c.ecx & 0xFF) != 0) {  // 0047DD4C jz 0x0047DD5F
            Push(c, c.ecx);  // 0047DD4E push ecx
            c.eax = c.esp;  // 0047DD4F mov eax, esp
            W32(c.esp + 0x14u, c.esp);  // 0047DD51 mov [esp+0x14], esp
            W32(c.eax, c.esi);  // 0047DD55 mov [eax], esi
            CallAt(c, 0x0018F890, 0x0047DD5C);  // 0047DD57 call 0x0018F890
            c.esp = c.esp + 0x4u;  // 0047DD5C add esp, 0x04
        }
        LoadSS(c, 0, R32(0x83EB58u));  // 0047DD5F movss xmm0, dword ptr [0x0083EB58]
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0047DD67 movss [esp+0x10], xmm0
        c.ecx = R32(c.esp + 0x10u);  // 0047DD6D mov ecx, [esp+0x10]
        Push(c, c.ecx);  // 0047DD71 push ecx
        Push(c, c.ecx);  // 0047DD72 push ecx
        c.edx = c.esp + 0x14u;  // 0047DD73 lea edx, [esp+0x14]
        c.ecx = c.esp;  // 0047DD77 mov ecx, esp
        W32(c.esp + 0x18u, c.esp);  // 0047DD79 mov [esp+0x18], esp
        Push(c, c.edx);  // 0047DD7D push edx
        CallAt(c, 0x0011D5E0, 0x0047DD83);  // 0047DD7E call 0x0011D5E0
        CallAt(c, 0x0047D7A0, 0x0047DD88);  // 0047DD83 call 0x0047D7A0
        Push(c, c.esi);  // 0047DD88 push esi
        CallAt(c, R32(0x922540u), 0x0047DD8F);  // 0047DD89 call [0x00922540]
        c.esp = c.esp + 0xCu;  // 0047DD8F add esp, 0x0C
        goto loc_0047DD9E;  // 0047DD92 jmp 0x0047DD9E
    }
    Push(c, c.esi);  // 0047DD94 push esi
    CallAt(c, R32(0x922540u), 0x0047DD9B);  // 0047DD95 call [0x00922540]
    c.esp = c.esp + 0x4u;  // 0047DD9B add esp, 0x04
loc_0047DD9E:
    c.ecx = c.esp + 0xCu;  // 0047DD9E lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 0047DDA2 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0047DDAF);  // 0047DDAA call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 0047DDAF mov ecx, [esp+0x14]
    c.esi = Pop(c);  // 0047DDB3 pop esi
    W32(c.fs_base, c.ecx);  // 0047DDB4 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0047DDBB pop ebx
    c.esp = c.esp + 0x18u;  // 0047DDBC add esp, 0x18
    return Ret(c);  // 0047DDBF ret
}

// Bro_oran_airshow__Enemy_Death_Monitor (0047DDC0): ends on "oran_airshow::Enemy_Death_Monitor" (0x9221C0), the enemy arrays of the level object read (0x9221A4) and a thread watching them started (Scr_StartThread_ent_ptrvec_ORAN, Scr_AddThreadImport)
void Bro_oran_airshow__Enemy_Death_Monitor(X86Context& c) {
    Push(c, c.ecx);  // 0047DDC0 push ecx
    c.eax = c.esp;  // 0047DDC1 lea eax, [esp]
    Push(c, 0x7FA428u);  // 0047DDC4 push 0x7FA428
    Push(c, c.eax);  // 0047DDC9 push eax
    CallAt(c, 0x0011D890, 0x0047DDCF);  // 0047DDCA call 0x0011D890
    c.eax = R32(c.eax);  // 0047DDCF mov eax, [eax]
    c.ecx = R32(c.esp + 0x10u);  // 0047DDD1 mov ecx, [esp+0x10]
    Push(c, c.eax);  // 0047DDD5 push eax
    Push(c, 0x6730AE8u);  // 0047DDD6 push 0x6730AE8
    Push(c, c.ecx);  // 0047DDDB push ecx
    CallAt(c, R32(0x9221C0u), 0x0047DDE2);  // 0047DDDC call [0x009221C0]
    c.eax = R32(0x921D04u);  // 0047DDE2 mov eax, [0x00921D04]
    c.ecx = R32(c.eax + 0x8BCu);  // 0047DDE7 mov ecx, [eax+0x8BC]
    c.esp = c.esp + 0x14u;  // 0047DDED add esp, 0x14
    if (c.ecx == 0x6u) goto loc_0047DEC5;  // 0047DDF3 jz 0x0047DEC5
    W32(c.eax + 0x990u, R32(c.eax + 0x990u) + 1u);  // 0047DDF9 inc [eax+0x990]
    c.eax = R32(0x921D04u);  // 0047DDFF mov eax, [0x00921D04]
    if (c.eax != 0) {  // 0047DE06 jz 0x0047DE0D
        c.eax = c.eax + 0x4u;  // 0047DE08 add eax, 0x04
        goto loc_0047DE0F;  // 0047DE0B jmp 0x0047DE0F
    }
    c.eax = 0u;  // 0047DE0D xor eax, eax
loc_0047DE0F:
    c.eax = R32(c.eax);  // 0047DE0F mov eax, [eax]
    Push(c, 0x2393721Bu);  // 0047DE11 push 0x2393721B
    Push(c, c.eax);  // 0047DE16 push eax
    CallAt(c, R32(0x9221A4u), 0x0047DE1D);  // 0047DE17 call [0x009221A4]
    c.eax = R32(0x921D04u);  // 0047DE1D mov eax, [0x00921D04]
    c.edx = R32(c.eax + 0x990u);  // 0047DE22 mov edx, [eax+0x990]
    c.ecx = R32(0x8C6230u);  // 0047DE28 mov ecx, [0x008C6230]
    c.esp = c.esp + 0x8u;  // 0047DE2E add esp, 0x08
    if (c.edx != c.ecx) goto loc_0047DEC5;  // 0047DE33 jnz 0x0047DEC5
    c.eax = R32(c.eax + 0x4u);  // 0047DE39 mov eax, [eax+0x04]
    Push(c, 0xA46596A2u);  // 0047DE3C push 0xA46596A2
    Push(c, c.eax);  // 0047DE41 push eax
    CallAt(c, R32(0x9221A4u), 0x0047DE48);  // 0047DE42 call [0x009221A4]
    c.eax = R32(0x921D04u);  // 0047DE48 mov eax, [0x00921D04]
    W8(c.eax + 0x98Cu, uint8_t(0x1u));  // 0047DE4D mov byte ptr [eax+0x98C], 0x01
    c.ecx = R32(0x921D04u);  // 0047DE54 mov ecx, [0x00921D04]
    W32(c.ecx + 0x9CCu, 0x2u);  // 0047DE5A mov dword ptr [ecx+0x9CC], 0x02
    c.eax = R32(0x921D04u);  // 0047DE64 mov eax, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 0047DE69 add esp, 0x08
    if (c.eax != 0) {  // 0047DE6E jz 0x0047DE75
        c.ecx = c.eax + 0x4u;  // 0047DE70 lea ecx, [eax+0x04]
        goto loc_0047DE77;  // 0047DE73 jmp 0x0047DE77
    }
    c.ecx = 0u;  // 0047DE75 xor ecx, ecx
loc_0047DE77:
    c.edx = R32(c.ecx);  // 0047DE77 mov edx, [ecx]
    c.eax = c.eax + 0x9ACu;  // 0047DE79 add eax, 0x9AC
    Push(c, c.eax);  // 0047DE7E push eax
    Push(c, c.ecx);  // 0047DE7F push ecx
    c.eax = c.esp;  // 0047DE80 mov eax, esp
    Push(c, 0x476040u);  // 0047DE82 push 0x476040
    Push(c, 0x0u);  // 0047DE87 push 0x00
    Push(c, 0x0u);  // 0047DE89 push 0x00
    Push(c, 0x0u);  // 0047DE8B push 0x00
    Push(c, 0x0u);  // 0047DE8D push 0x00
    W32(c.eax, c.edx);  // 0047DE8F mov [eax], edx
    CallAt(c, 0x004B1850, 0x0047DE96);  // 0047DE91 call 0x004B1850
    c.eax = R32(0x921D04u);  // 0047DE96 mov eax, [0x00921D04]
    c.esp = c.esp + 0x1Cu;  // 0047DE9B add esp, 0x1C
    if (c.eax != 0) {  // 0047DEA0 jz 0x0047DEA7
        c.eax = c.eax + 0x4u;  // 0047DEA2 add eax, 0x04
        goto loc_0047DEA9;  // 0047DEA5 jmp 0x0047DEA9
    }
    c.eax = 0u;  // 0047DEA7 xor eax, eax
loc_0047DEA9:
    c.eax = R32(c.eax);  // 0047DEA9 mov eax, [eax]
    Push(c, c.ecx);  // 0047DEAB push ecx
    c.ecx = c.esp;  // 0047DEAC mov ecx, esp
    Push(c, 0x46BDE0u);  // 0047DEAE push 0x46BDE0
    Push(c, 0x0u);  // 0047DEB3 push 0x00
    Push(c, 0x0u);  // 0047DEB5 push 0x00
    Push(c, 0x0u);  // 0047DEB7 push 0x00
    Push(c, 0x0u);  // 0047DEB9 push 0x00
    W32(c.ecx, c.eax);  // 0047DEBB mov [ecx], eax
    CallAt(c, 0x0011A910, 0x0047DEC2);  // 0047DEBD call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0047DEC2 add esp, 0x18
loc_0047DEC5:
    c.ecx = Pop(c);  // 0047DEC5 pop ecx
    return Ret(c);  // 0047DEC6 ret
}

// BroLvl_oran_StartDelayedThreads (004806C0): the argument entities read and for each a script functor (vtable 0x7F8FA0, function 0x4775B0) started with an accumulated delay (0x922230, 0x922928, 0x92216C)
void BroLvl_oran_StartDelayedThreads(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 004806C0 push 0xFFFFFFFF
    Push(c, 0x340B6Au);  // 004806C2 push 0x340B6A
    c.eax = R32(c.fs_base);  // 004806C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004806CD push eax
    W32(c.fs_base, c.esp);  // 004806CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 004806D5 sub esp, 0x18
    Push(c, c.ebx);  // 004806D8 push ebx
    Push(c, c.esi);  // 004806D9 push esi
    Push(c, c.edi);  // 004806DA push edi
    c.esi = 0u;  // 004806DB xor esi, esi
    W32(c.esp + 0x2Cu, c.esi);  // 004806DD mov [esp+0x2C], esi
    W32(c.esp + 0x18u, c.esi);  // 004806E1 mov [esp+0x18], esi
    W32(c.esp + 0x1Cu, c.esi);  // 004806E5 mov [esp+0x1C], esi
    W32(c.esp + 0x20u, c.esi);  // 004806E9 mov [esp+0x20], esi
    ua = R32(c.esp + 0x38u); ub = c.esi;
    c.ecx = c.esp + 0x18u;  // 004806F1 lea ecx, [esp+0x18]
    Push(c, c.esi);  // 004806F5 push esi
    W8(c.esp + 0x30u, uint8_t(0x2u));  // 004806F6 mov byte ptr [esp+0x30], 0x02
    Push(c, c.ecx);  // 004806FB push ecx
    if (ua != ub) {  // 004806FC jz 0x00480709
        c.eax = 0xD786B4Cu;  // 004806FE mov eax, 0xD786B4C
        c.edx = c.esp + 0x40u;  // 00480703 lea edx, [esp+0x40]
        goto loc_00480712;  // 00480707 jmp 0x00480712
    }
    c.eax = 0x2D36ED4Eu;  // 00480709 mov eax, 0x2D36ED4E
    c.edx = c.esp + 0x44u;  // 0048070E lea edx, [esp+0x44]
loc_00480712:
    Push(c, c.eax);  // 00480712 push eax
    Push(c, c.edx);  // 00480713 push edx
    CallAt(c, 0x0011F5D0, 0x00480719);  // 00480714 call 0x0011F5D0
    c.eax = R32(c.esp + 0x30u);  // 00480719 mov eax, [esp+0x30]
    c.ebx = 0x1u;  // 0048071D mov ebx, 0x01
    c.esp = c.esp + 0x10u;  // 00480722 add esp, 0x10
    if (int32_t(c.eax) < int32_t(c.ebx)) goto loc_004807FB;  // 00480727 jl 0x004807FB
    c.ecx = 0u;  // 0048072D xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.esi)) ? 1u : 0u);  // 00480731 setnle cl
    c.eax = c.ecx;  // 00480734 mov eax, ecx
    if (c.eax == c.esi) goto loc_004807FB;  // 00480738 jz 0x004807FB
    LoadSS(c, 0, R32(c.esp + 0x44u));  // 0048073E movss xmm0, dword ptr [esp+0x44]
    c.edx = R32(c.esp + 0x40u);  // 00480744 mov edx, [esp+0x40]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x40u);  // 00480748 subss xmm0, [esp+0x40]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0048074E movss [esp+0x0C], xmm0
    W32(c.esp + 0x10u, c.edx);  // 00480754 mov [esp+0x10], edx
    goto loc_00480760;  // 00480758 jmp 0x00480760
loc_00480760:
    c.eax = R32(c.esp + 0xCu);  // 00480760 mov eax, [esp+0x0C]
    Push(c, c.eax);  // 00480764 push eax
    CallAt(c, R32(0x922230u), 0x0048076B);  // 00480765 call [0x00922230]
    x87_push(c, double(F(c.esp + 0x14u)));  // 0048076B fld [esp+0x14]
    c.eax = R32(c.esp + 0x24u);  // 0048076F mov eax, [esp+0x24]
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s)); }  // 00480773 fadd st0, st1
    c.esp = c.esp + 0x4u;  // 00480775 add esp, 0x04
    ua = c.esi; ub = c.eax;
    FstpF(c, c.esp + 0x14u);  // 0048077A fstp [esp+0x14]
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0048077E fstp st0
    if (ua < ub) {  // 00480780 jnb 0x0048078B
        c.ecx = R32(c.esp + 0x18u);  // 00480782 mov ecx, [esp+0x18]
        c.eax = c.ecx + c.esi * 4;  // 00480786 lea eax, [ecx+esi*4]
        goto loc_004807A3;  // 00480789 jmp 0x004807A3
    }
    c.eax = c.esi + 0x1u;  // 0048078B lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 0048078E lea edx, [eax+0x03]
    Push(c, c.edx);  // 00480791 push edx
    Push(c, c.eax);  // 00480792 push eax
    c.ecx = c.esp + 0x20u;  // 00480793 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x0048079C);  // 00480797 call 0x00015A90
    c.eax = R32(c.esp + 0x18u);  // 0048079C mov eax, [esp+0x18]
    c.eax = c.eax + c.esi * 4;  // 004807A0 lea eax, [eax+esi*4]
loc_004807A3:
    c.edi = R32(c.eax);  // 004807A3 mov edi, [eax]
    Push(c, 0x14u);  // 004807A5 push 0x14
    CallAt(c, R32(0x922928u), 0x004807AD);  // 004807A7 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004807AD add esp, 0x04
    if (c.eax != 0) {  // 004807B2 jz 0x004807D0
        c.ecx = R32(c.esp + 0x14u);  // 004807B4 mov ecx, [esp+0x14]
        W32(c.eax, 0x7F8FA0u);  // 004807B8 mov dword ptr [eax], 0x7F8FA0
        W32(c.eax + 0x4u, 0x4775B0u);  // 004807BE mov dword ptr [eax+0x04], 0x4775B0
        W32(c.eax + 0x8u, c.edi);  // 004807C5 mov [eax+0x08], edi
        W8(c.eax + 0xCu, uint8_t((c.ebx & 0xFF)));  // 004807C8 mov byte ptr [eax+0x0C], bl
        W32(c.eax + 0x10u, c.ecx);  // 004807CB mov [eax+0x10], ecx
        goto loc_004807D2;  // 004807CE jmp 0x004807D2
    }
    c.eax = 0u;  // 004807D0 xor eax, eax
loc_004807D2:
    Push(c, 0x0u);  // 004807D2 push 0x00
    Push(c, c.eax);  // 004807D4 push eax
    Push(c, c.edi);  // 004807D5 push edi
    Push(c, 0x0u);  // 004807D6 push 0x00
    Push(c, 0x0u);  // 004807D8 push 0x00
    Push(c, 0x0u);  // 004807DA push 0x00
    CallAt(c, R32(0x92216Cu), 0x004807E2);  // 004807DC call [0x0092216C]
    c.edx = R32(c.esp + 0x38u);  // 004807E2 mov edx, [esp+0x38]
    c.esp = c.esp + 0x18u;  // 004807E6 add esp, 0x18
    c.esi = c.esi + 1u;  // 004807E9 inc esi
    c.eax = 0u;  // 004807EA xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edx)) ? 1u : 0u);  // 004807EE setl al
    if (c.eax != 0) goto loc_00480760;  // 004807F3 jnz 0x00480760
    c.esi = 0u;  // 004807F9 xor esi, esi
loc_004807FB:
    c.eax = R32(c.esp + 0x18u);  // 004807FB mov eax, [esp+0x18]
    ua = c.eax; ub = c.esi;
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 00480801 mov byte ptr [esp+0x2C], bl
    if (ua != ub) {  // 00480805 jz 0x00480810
        Push(c, c.eax);  // 00480807 push eax
        CallAt(c, 0x002F5E10, 0x0048080D);  // 00480808 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0048080D add esp, 0x04
    }
    c.ecx = c.esp + 0x38u;  // 00480810 lea ecx, [esp+0x38]
    W8(c.esp + 0x2Cu, uint8_t(0x0u));  // 00480814 mov byte ptr [esp+0x2C], 0x00
    CallAt(c, 0x0011D640, 0x0048081E);  // 00480819 call 0x0011D640
    c.ecx = c.esp + 0x3Cu;  // 0048081E lea ecx, [esp+0x3C]
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 00480822 mov dword ptr [esp+0x2C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0048082F);  // 0048082A call 0x0011D640
    c.ecx = R32(c.esp + 0x24u);  // 0048082F mov ecx, [esp+0x24]
    c.edi = Pop(c);  // 00480833 pop edi
    c.esi = Pop(c);  // 00480834 pop esi
    W32(c.fs_base, c.ecx);  // 00480835 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0048083C pop ebx
    c.esp = c.esp + 0x24u;  // 0048083D add esp, 0x24
    return Ret(c);  // 00480840 ret
}

// BroLvl_oran_StartDelayedThreads_Loop (0048075A): the loop of FUN_004806c0: a delay accumulated from 0x922230, and for each entity a script functor (vtable 0x7F8FA0, function 0x4775B0) started with it and the delay (0x922928, 0x92216C)
void BroLvl_oran_StartDelayedThreads_Loop(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ebx = c.ebx;  // 0048075A lea ebx, [ebx]
loc_00480760:
    c.eax = R32(c.esp + 0xCu);  // 00480760 mov eax, [esp+0x0C]
    Push(c, c.eax);  // 00480764 push eax
    CallAt(c, R32(0x922230u), 0x0048076B);  // 00480765 call [0x00922230]
    x87_push(c, double(F(c.esp + 0x14u)));  // 0048076B fld [esp+0x14]
    c.eax = R32(c.esp + 0x24u);  // 0048076F mov eax, [esp+0x24]
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s)); }  // 00480773 fadd st0, st1
    c.esp = c.esp + 0x4u;  // 00480775 add esp, 0x04
    ua = c.esi; ub = c.eax;
    FstpF(c, c.esp + 0x14u);  // 0048077A fstp [esp+0x14]
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0048077E fstp st0
    if (ua < ub) {  // 00480780 jnb 0x0048078B
        c.ecx = R32(c.esp + 0x18u);  // 00480782 mov ecx, [esp+0x18]
        c.eax = c.ecx + c.esi * 4;  // 00480786 lea eax, [ecx+esi*4]
        goto loc_004807A3;  // 00480789 jmp 0x004807A3
    }
    c.eax = c.esi + 0x1u;  // 0048078B lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 0048078E lea edx, [eax+0x03]
    Push(c, c.edx);  // 00480791 push edx
    Push(c, c.eax);  // 00480792 push eax
    c.ecx = c.esp + 0x20u;  // 00480793 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x0048079C);  // 00480797 call 0x00015A90
    c.eax = R32(c.esp + 0x18u);  // 0048079C mov eax, [esp+0x18]
    c.eax = c.eax + c.esi * 4;  // 004807A0 lea eax, [eax+esi*4]
loc_004807A3:
    c.edi = R32(c.eax);  // 004807A3 mov edi, [eax]
    Push(c, 0x14u);  // 004807A5 push 0x14
    CallAt(c, R32(0x922928u), 0x004807AD);  // 004807A7 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004807AD add esp, 0x04
    if (c.eax != 0) {  // 004807B2 jz 0x004807D0
        c.ecx = R32(c.esp + 0x14u);  // 004807B4 mov ecx, [esp+0x14]
        W32(c.eax, 0x7F8FA0u);  // 004807B8 mov dword ptr [eax], 0x7F8FA0
        W32(c.eax + 0x4u, 0x4775B0u);  // 004807BE mov dword ptr [eax+0x04], 0x4775B0
        W32(c.eax + 0x8u, c.edi);  // 004807C5 mov [eax+0x08], edi
        W8(c.eax + 0xCu, uint8_t((c.ebx & 0xFF)));  // 004807C8 mov byte ptr [eax+0x0C], bl
        W32(c.eax + 0x10u, c.ecx);  // 004807CB mov [eax+0x10], ecx
        goto loc_004807D2;  // 004807CE jmp 0x004807D2
    }
    c.eax = 0u;  // 004807D0 xor eax, eax
loc_004807D2:
    Push(c, 0x0u);  // 004807D2 push 0x00
    Push(c, c.eax);  // 004807D4 push eax
    Push(c, c.edi);  // 004807D5 push edi
    Push(c, 0x0u);  // 004807D6 push 0x00
    Push(c, 0x0u);  // 004807D8 push 0x00
    Push(c, 0x0u);  // 004807DA push 0x00
    CallAt(c, R32(0x92216Cu), 0x004807E2);  // 004807DC call [0x0092216C]
    c.edx = R32(c.esp + 0x38u);  // 004807E2 mov edx, [esp+0x38]
    c.esp = c.esp + 0x18u;  // 004807E6 add esp, 0x18
    c.esi = c.esi + 1u;  // 004807E9 inc esi
    c.eax = 0u;  // 004807EA xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edx)) ? 1u : 0u);  // 004807EE setl al
    if (c.eax != 0) goto loc_00480760;  // 004807F3 jnz 0x00480760
    c.esi = 0u;  // 004807F9 xor esi, esi
    c.eax = R32(c.esp + 0x18u);  // 004807FB mov eax, [esp+0x18]
    ua = c.eax; ub = c.esi;
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 00480801 mov byte ptr [esp+0x2C], bl
    if (ua != ub) {  // 00480805 jz 0x00480810
        Push(c, c.eax);  // 00480807 push eax
        CallAt(c, 0x002F5E10, 0x0048080D);  // 00480808 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0048080D add esp, 0x04
    }
    c.ecx = c.esp + 0x38u;  // 00480810 lea ecx, [esp+0x38]
    W8(c.esp + 0x2Cu, uint8_t(0x0u));  // 00480814 mov byte ptr [esp+0x2C], 0x00
    CallAt(c, 0x0011D640, 0x0048081E);  // 00480819 call 0x0011D640
    c.ecx = c.esp + 0x3Cu;  // 0048081E lea ecx, [esp+0x3C]
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 00480822 mov dword ptr [esp+0x2C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0048082F);  // 0048082A call 0x0011D640
    c.ecx = R32(c.esp + 0x24u);  // 0048082F mov ecx, [esp+0x24]
    c.edi = Pop(c);  // 00480833 pop edi
    c.esi = Pop(c);  // 00480834 pop esi
    W32(c.fs_base, c.ecx);  // 00480835 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0048083C pop ebx
    c.esp = c.esp + 0x24u;  // 0048083D add esp, 0x24
    return Ret(c);  // 00480840 ret
}

// BroLvl_oran_Event4StukaTaxiCrash (004809A0): event 4's taxiing Stuka: the start node event4_stuka_taxi_start found (0x9221D0), the vehicle stuka_noturret / vehicle_hanger2_stuka made (0x922AF8, 0x922AF0, 0x922494, 0x9222FC) and sent along hanger2_crash_path
void BroLvl_oran_Event4StukaTaxiCrash(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004809A0 push 0xFFFFFFFF
    Push(c, 0x340BA4u);  // 004809A2 push 0x340BA4
    c.eax = R32(c.fs_base);  // 004809A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004809AD push eax
    W32(c.fs_base, c.esp);  // 004809AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x4Cu;  // 004809B5 sub esp, 0x4C
    Push(c, c.esi);  // 004809B8 push esi
    Push(c, 0x82DDA8u);  // 004809B9 push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 004809BE lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x004809C7);  // 004809C2 call 0x0011EB50
    Push(c, 0x7FA5D0u);  // 004809C7 push 0x7FA5D0
    c.ecx = c.esp + 0xCu;  // 004809CC lea ecx, [esp+0x0C]
    W32(c.esp + 0x5Cu, 0x0u);  // 004809D0 mov dword ptr [esp+0x5C], 0x00
    CallAt(c, 0x0011EB50, 0x004809DD);  // 004809D8 call 0x0011EB50
    Push(c, 0x0u);  // 004809DD push 0x00
    Push(c, 0x0u);  // 004809DF push 0x00
    c.eax = c.esp + 0x14u;  // 004809E1 lea eax, [esp+0x14]
    Push(c, c.eax);  // 004809E5 push eax
    c.ecx = c.esp + 0x14u;  // 004809E6 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 004809EA push ecx
    W8(c.esp + 0x68u, uint8_t(0x1u));  // 004809EB mov byte ptr [esp+0x68], 0x01
    CallAt(c, R32(0x9221D0u), 0x004809F6);  // 004809F0 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 004809F6 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 004809F9 lea ecx, [esp+0x08]
    W32(c.esp + 0x4u, c.eax);  // 004809FD mov [esp+0x04], eax
    W8(c.esp + 0x58u, uint8_t(0x0u));  // 00480A01 mov byte ptr [esp+0x58], 0x00
    CallAt(c, 0x0011D640, 0x00480A0B);  // 00480A06 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 00480A0B lea ecx, [esp+0x0C]
    W32(c.esp + 0x58u, 0xFFFFFFFFu);  // 00480A0F mov dword ptr [esp+0x58], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00480A1C);  // 00480A17 call 0x0011D640
    Push(c, 0x7F8DA8u);  // 00480A1C push 0x7F8DA8
    c.ecx = c.esp + 0x20u;  // 00480A21 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00480A2A);  // 00480A25 call 0x0011EB50
    Push(c, 0x7F8DC8u);  // 00480A2A push 0x7F8DC8
    c.ecx = c.esp + 0x1Cu;  // 00480A2F lea ecx, [esp+0x1C]
    W32(c.esp + 0x5Cu, 0x2u);  // 00480A33 mov dword ptr [esp+0x5C], 0x02
    CallAt(c, 0x0011EB50, 0x00480A40);  // 00480A3B call 0x0011EB50
    Push(c, 0x7FA5B8u);  // 00480A40 push 0x7FA5B8
    c.ecx = c.esp + 0x18u;  // 00480A45 lea ecx, [esp+0x18]
    W8(c.esp + 0x5Cu, uint8_t(0x3u));  // 00480A49 mov byte ptr [esp+0x5C], 0x03
    CallAt(c, 0x0011EB50, 0x00480A53);  // 00480A4E call 0x0011EB50
    Push(c, 0x7F4970u);  // 00480A53 push 0x7F4970
    c.ecx = c.esp + 0x14u;  // 00480A58 lea ecx, [esp+0x14]
    W8(c.esp + 0x5Cu, uint8_t(0x4u));  // 00480A5C mov byte ptr [esp+0x5C], 0x04
    CallAt(c, 0x0011EB50, 0x00480A66);  // 00480A61 call 0x0011EB50
    c.edx = R32(c.esp + 0x4u);  // 00480A66 mov edx, [esp+0x04]
    Push(c, c.edx);  // 00480A6A push edx
    c.eax = c.esp + 0x3Cu;  // 00480A6B lea eax, [esp+0x3C]
    Push(c, c.eax);  // 00480A6F push eax
    W8(c.esp + 0x60u, uint8_t(0x5u));  // 00480A70 mov byte ptr [esp+0x60], 0x05
    CallAt(c, R32(0x922AF8u), 0x00480A7B);  // 00480A75 call [0x00922AF8]
    c.ecx = R32(c.eax);  // 00480A7B mov ecx, [eax]
    W32(c.esp + 0x28u, c.ecx);  // 00480A7D mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x4u);  // 00480A81 mov edx, [eax+0x04]
    c.ecx = R32(c.esp + 0xCu);  // 00480A84 mov ecx, [esp+0x0C]
    W32(c.esp + 0x2Cu, c.edx);  // 00480A88 mov [esp+0x2C], edx
    c.eax = R32(c.eax + 0x8u);  // 00480A8C mov eax, [eax+0x08]
    Push(c, c.ecx);  // 00480A8F push ecx
    c.edx = c.esp + 0x50u;  // 00480A90 lea edx, [esp+0x50]
    Push(c, c.edx);  // 00480A94 push edx
    W32(c.esp + 0x38u, c.eax);  // 00480A95 mov [esp+0x38], eax
    CallAt(c, R32(0x922AF0u), 0x00480A9F);  // 00480A99 call [0x00922AF0]
    c.ecx = R32(c.eax);  // 00480A9F mov ecx, [eax]
    W32(c.esp + 0x3Cu, c.ecx);  // 00480AA1 mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x4u);  // 00480AA5 mov edx, [eax+0x04]
    W32(c.esp + 0x40u, c.edx);  // 00480AA8 mov [esp+0x40], edx
    c.eax = R32(c.eax + 0x8u);  // 00480AAC mov eax, [eax+0x08]
    c.ecx = c.esp + 0x2Cu;  // 00480AAF lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 00480AB3 push ecx
    W32(c.esp + 0x48u, c.eax);  // 00480AB4 mov [esp+0x48], eax
    CallAt(c, R32(0x922494u), 0x00480ABE);  // 00480AB8 call [0x00922494]
    Push(c, c.eax);  // 00480ABE push eax
    c.edx = c.esp + 0x38u;  // 00480ABF lea edx, [esp+0x38]
    Push(c, c.edx);  // 00480AC3 push edx
    c.eax = c.esp + 0x48u;  // 00480AC4 lea eax, [esp+0x48]
    Push(c, c.eax);  // 00480AC8 push eax
    c.ecx = c.esp + 0x38u;  // 00480AC9 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 00480ACD push ecx
    c.edx = c.esp + 0x38u;  // 00480ACE lea edx, [esp+0x38]
    Push(c, c.edx);  // 00480AD2 push edx
    c.eax = c.esp + 0x38u;  // 00480AD3 lea eax, [esp+0x38]
    Push(c, c.eax);  // 00480AD7 push eax
    CallAt(c, R32(0x9222FCu), 0x00480ADE);  // 00480AD8 call [0x009222FC]
    c.esp = c.esp + 0x2Cu;  // 00480ADE add esp, 0x2C
    c.ecx = c.esp + 0x10u;  // 00480AE1 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 00480AE5 mov esi, eax
    W8(c.esp + 0x58u, uint8_t(0x4u));  // 00480AE7 mov byte ptr [esp+0x58], 0x04
    CallAt(c, 0x0011D640, 0x00480AF1);  // 00480AEC call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00480AF1 lea ecx, [esp+0x14]
    W8(c.esp + 0x58u, uint8_t(0x3u));  // 00480AF5 mov byte ptr [esp+0x58], 0x03
    CallAt(c, 0x0011D640, 0x00480AFF);  // 00480AFA call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 00480AFF lea ecx, [esp+0x18]
    W8(c.esp + 0x58u, uint8_t(0x2u));  // 00480B03 mov byte ptr [esp+0x58], 0x02
    CallAt(c, 0x0011D640, 0x00480B0D);  // 00480B08 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 00480B0D lea ecx, [esp+0x1C]
    W32(c.esp + 0x58u, 0xFFFFFFFFu);  // 00480B11 mov dword ptr [esp+0x58], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00480B1E);  // 00480B19 call 0x0011D640
    LoadSS(c, 0, R32(0x83ECF4u));  // 00480B1E movss xmm0, dword ptr [0x0083ECF4]
    Push(c, c.ecx);  // 00480B26 push ecx
    W32(c.esp + 0x10u, c.esp);  // 00480B27 mov [esp+0x10], esp
    c.eax = c.esp;  // 00480B2B mov eax, esp
    Push(c, c.ecx);  // 00480B2D push ecx
    c.ecx = c.esp;  // 00480B2E mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 00480B30 mov [esp+0x14], esp
    Push(c, 0x7FA5A4u);  // 00480B34 push 0x7FA5A4
    W32(c.eax, c.xmm[0].u[0]);  // 00480B39 movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x00480B42);  // 00480B3D call 0x0011EB50
    c.ecx = R32(c.esp + 0xCu);  // 00480B42 mov ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00480B46 push ecx
    CallAt(c, 0x0047C050, 0x00480B4C);  // 00480B47 call 0x0047C050
    c.esp = c.esp + 0x8u;  // 00480B4C add esp, 0x08
    c.eax = c.esp;  // 00480B4F mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 00480B51 mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 00480B55 mov [eax], esi
    CallAt(c, 0x0012EF10, 0x00480B5C);  // 00480B57 call 0x0012EF10
    Push(c, 0x1388u);  // 00480B5C push 0x1388
    Push(c, c.esi);  // 00480B61 push esi
    W8(c.eax, uint8_t(0x1u));  // 00480B62 mov byte ptr [eax], 0x01
    CallAt(c, R32(0x922B94u), 0x00480B6B);  // 00480B65 call [0x00922B94]
    c.edx = c.esp + 0x10u;  // 00480B6B lea edx, [esp+0x10]
    Push(c, c.edx);  // 00480B6F push edx
    Push(c, c.esi);  // 00480B70 push esi
    CallAt(c, R32(0x92287Cu), 0x00480B77);  // 00480B71 call [0x0092287C]
    c.ecx = R32(c.esp + 0x64u);  // 00480B77 mov ecx, [esp+0x64]
    c.esp = c.esp + 0x14u;  // 00480B7B add esp, 0x14
    W32(c.fs_base, c.ecx);  // 00480B7E mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00480B85 pop esi
    c.esp = c.esp + 0x58u;  // 00480B86 add esp, 0x58
    return Ret(c);  // 00480B89 ret
}

// BroLvl_oran_FlakGunners_UnloadLoop (00481B5D): the loop of BroLvl_oran_FlakGunners: BroLvl_oran_UnloadPassenger on the vehicle (edi) for seats esi to 5
void BroLvl_oran_FlakGunners_UnloadLoop(X86Context& c) {
    c.ecx = c.ecx;  // 00481B5D lea ecx, [ecx]
loc_00481B60:
    Push(c, c.esi);  // 00481B60 push esi
    Push(c, c.ecx);  // 00481B61 push ecx
    c.eax = c.esp;  // 00481B62 mov eax, esp
    W32(c.eax, c.edi);  // 00481B64 mov [eax], edi
    CallAt(c, 0x0047ACE0, 0x00481B6B);  // 00481B66 call 0x0047ACE0
    c.esp = c.esp + 0x8u;  // 00481B6B add esp, 0x08
    c.esi = c.esi + 1u;  // 00481B6E inc esi
    if (int32_t(c.esi) <= int32_t(0x5u)) goto loc_00481B60;  // 00481B72 jle 0x00481B60
    c.edi = Pop(c);  // 00481B74 pop edi
    c.esi = Pop(c);  // 00481B75 pop esi
    return Ret(c);  // 00481B76 ret
}

// BroLvl_oran_StartHalftrackThreads (00484F90): 0x922B94 on the entity and a thread started on it (0x922928, 0x92216C); when its model (ScrHandle_GetString2B28) is v_m3a1_halftrack_troop_desert a second thread
void BroLvl_oran_StartHalftrackThreads(X86Context& c) {
    c.eax = R32(c.fs_base);  // 00484F90 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00484F96 push 0xFFFFFFFF
    Push(c, 0x340FECu);  // 00484F98 push 0x340FEC
    Push(c, c.eax);  // 00484F9D push eax
    W32(c.fs_base, c.esp);  // 00484F9E mov fs:[0x00000000], esp
    Push(c, c.ebx);  // 00484FA5 push ebx
    Push(c, c.esi);  // 00484FA6 push esi
    c.esi = R32(c.esp + 0x18u);  // 00484FA7 mov esi, [esp+0x18]
    Push(c, 0xF4240u);  // 00484FAB push 0xF4240
    Push(c, c.esi);  // 00484FB0 push esi
    CallAt(c, R32(0x922B94u), 0x00484FB7);  // 00484FB1 call [0x00922B94]
    Push(c, 0xCu);  // 00484FB7 push 0x0C
    CallAt(c, R32(0x922928u), 0x00484FBF);  // 00484FB9 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 00484FBF add esp, 0x0C
    if (c.eax != 0) {  // 00484FC4 jz 0x00484FD8
        W32(c.eax, 0x7F5BA0u);  // 00484FC6 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x47A610u);  // 00484FCC mov dword ptr [eax+0x04], 0x47A610
        W32(c.eax + 0x8u, c.esi);  // 00484FD3 mov [eax+0x08], esi
        goto loc_00484FDA;  // 00484FD6 jmp 0x00484FDA
    }
    c.eax = 0u;  // 00484FD8 xor eax, eax
loc_00484FDA:
    Push(c, 0x0u);  // 00484FDA push 0x00
    Push(c, c.eax);  // 00484FDC push eax
    Push(c, c.esi);  // 00484FDD push esi
    Push(c, 0x0u);  // 00484FDE push 0x00
    Push(c, 0x0u);  // 00484FE0 push 0x00
    Push(c, 0x0u);  // 00484FE2 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00484FEA);  // 00484FE4 call [0x0092216C]
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x34u)));  // 00484FEA mov al, byte ptr [esp+0x34]
    c.esp = c.esp + 0x18u;  // 00484FEE add esp, 0x18
    if ((c.eax & 0xFF) == 0) goto loc_00485066;  // 00484FF3 jz 0x00485066
    c.eax = c.esp + 0x1Cu;  // 00484FF5 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00484FF9 push eax
    c.ecx = c.esp + 0x1Cu;  // 00484FFA lea ecx, [esp+0x1C]
    CallAt(c, 0x00119DE0, 0x00485003);  // 00484FFE call 0x00119DE0
    Push(c, 0x7FA2C4u);  // 00485003 push 0x7FA2C4
    Push(c, c.eax);  // 00485008 push eax
    W32(c.esp + 0x18u, 0x0u);  // 00485009 mov dword ptr [esp+0x18], 0x00
    CallAt(c, 0x0011D7C0, 0x00485016);  // 00485011 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00485016 add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 00485019 lea ecx, [esp+0x1C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0048501D mov bl, al
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0048501F mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0048502C);  // 00485027 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_00485066;  // 0048502E jz 0x00485066
    Push(c, 0xCu);  // 00485030 push 0x0C
    CallAt(c, R32(0x922928u), 0x00485038);  // 00485032 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00485038 add esp, 0x04
    if (c.eax != 0) {  // 0048503D jz 0x00485051
        W32(c.eax, 0x7F5BA0u);  // 0048503F mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x481880u);  // 00485045 mov dword ptr [eax+0x04], 0x481880
        W32(c.eax + 0x8u, c.esi);  // 0048504C mov [eax+0x08], esi
        goto loc_00485053;  // 0048504F jmp 0x00485053
    }
    c.eax = 0u;  // 00485051 xor eax, eax
loc_00485053:
    Push(c, 0x0u);  // 00485053 push 0x00
    Push(c, c.eax);  // 00485055 push eax
    Push(c, c.esi);  // 00485056 push esi
    Push(c, 0x0u);  // 00485057 push 0x00
    Push(c, 0x0u);  // 00485059 push 0x00
    Push(c, 0x0u);  // 0048505B push 0x00
    CallAt(c, R32(0x92216Cu), 0x00485063);  // 0048505D call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00485063 add esp, 0x18
loc_00485066:
    c.ecx = R32(c.esp + 0x8u);  // 00485066 mov ecx, [esp+0x08]
    c.esi = Pop(c);  // 0048506A pop esi
    W32(c.fs_base, c.ecx);  // 0048506B mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00485072 pop ebx
    c.esp = c.esp + 0xCu;  // 00485073 add esp, 0x0C
    return Ret(c);  // 00485076 ret
}

// BroLvl_oran_UnloadSlotEntities (00485080): for each entity of the vehicle's slot field array 0xE2A39A33 (ScrField_Slot_E2A39A33) 0x9221A4 with 0x78DBE561 and the entity deleted (0x922540)
void BroLvl_oran_UnloadSlotEntities(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 00485080 push ebx
    Push(c, c.ebp);  // 00485081 push ebp
    Push(c, c.esi);  // 00485082 push esi
    Push(c, c.edi);  // 00485083 push edi
    c.ebp = 0u;  // 00485084 xor ebp, ebp
    c.esi = 0x1u;  // 00485086 mov esi, 0x01
    goto loc_00485090;  // 0048508B jmp 0x00485090
loc_00485090:
    c.edi = R32(c.esp + 0x14u);  // 00485090 mov edi, [esp+0x14]
    Push(c, c.ecx);  // 00485094 push ecx
    c.eax = c.esp;  // 00485095 mov eax, esp
    W32(c.eax, c.edi);  // 00485097 mov [eax], edi
    CallAt(c, 0x00146C40, 0x0048509E);  // 00485099 call 0x00146C40
    c.edx = R32(c.eax + 0x8u);  // 0048509E mov edx, [eax+0x08]
    c.esp = c.esp + 0x4u;  // 004850A1 add esp, 0x04
    c.ecx = c.esi - 0x1u;  // 004850A4 lea ecx, [esi-0x01]
    ua = c.ecx; ub = c.edx;
    Push(c, c.ecx);  // 004850A9 push ecx
    c.eax = c.esp;  // 004850AA mov eax, esp
    W32(c.eax, c.edi);  // 004850AC mov [eax], edi
    if (int32_t(ua) < int32_t(ub)) {  // 004850AE jnl 0x00485123
        CallAt(c, 0x00146C40, 0x004850B5);  // 004850B0 call 0x00146C40
        c.edi = c.eax;  // 004850B5 mov edi, eax
        c.eax = R32(c.edi + 0x8u);  // 004850B7 mov eax, [edi+0x08]
        c.ebx = c.esi - 0x1u;  // 004850BA lea ebx, [esi-0x01]
        c.esp = c.esp + 0x4u;  // 004850BD add esp, 0x04
        if (c.ebx >= c.eax) {  // 004850C2 jb 0x004850D0
            c.edx = c.esi + 0x3u;  // 004850C4 lea edx, [esi+0x03]
            Push(c, c.edx);  // 004850C7 push edx
            Push(c, c.esi);  // 004850C8 push esi
            c.ecx = c.edi;  // 004850C9 mov ecx, edi
            CallAt(c, 0x00015A90, 0x004850D0);  // 004850CB call 0x00015A90
        }
        c.eax = R32(c.edi);  // 004850D0 mov eax, [edi]
        c.eax = c.eax + c.ebp;  // 004850D2 add eax, ebp
        c.eax = R32(c.eax);  // 004850D4 mov eax, [eax]
        Push(c, 0x78DBE561u);  // 004850D6 push 0x78DBE561
        Push(c, c.eax);  // 004850DB push eax
        CallAt(c, R32(0x9221A4u), 0x004850E2);  // 004850DC call [0x009221A4]
        c.ecx = R32(c.esp + 0x1Cu);  // 004850E2 mov ecx, [esp+0x1C]
        c.esp = c.esp + 0x4u;  // 004850E6 add esp, 0x04
        c.eax = c.esp;  // 004850E9 mov eax, esp
        W32(c.eax, c.ecx);  // 004850EB mov [eax], ecx
        CallAt(c, 0x00146C40, 0x004850F2);  // 004850ED call 0x00146C40
        c.edi = c.eax;  // 004850F2 mov edi, eax
        c.eax = R32(c.edi + 0x8u);  // 004850F4 mov eax, [edi+0x08]
        c.esp = c.esp + 0x4u;  // 004850F7 add esp, 0x04
        if (c.ebx >= c.eax) {  // 004850FC jb 0x0048510A
            c.edx = c.esi + 0x3u;  // 004850FE lea edx, [esi+0x03]
            Push(c, c.edx);  // 00485101 push edx
            Push(c, c.esi);  // 00485102 push esi
            c.ecx = c.edi;  // 00485103 mov ecx, edi
            CallAt(c, 0x00015A90, 0x0048510A);  // 00485105 call 0x00015A90
        }
        c.eax = R32(c.edi);  // 0048510A mov eax, [edi]
        c.eax = c.eax + c.ebp;  // 0048510C add eax, ebp
        c.eax = R32(c.eax);  // 0048510E mov eax, [eax]
        Push(c, c.eax);  // 00485110 push eax
        CallAt(c, R32(0x922540u), 0x00485117);  // 00485111 call [0x00922540]
        c.esp = c.esp + 0x4u;  // 00485117 add esp, 0x04
        c.esi = c.esi + 1u;  // 0048511A inc esi
        c.ebp = c.ebp + 0x4u;  // 0048511B add ebp, 0x04
        goto loc_00485090;  // 0048511E jmp 0x00485090
    }
    CallAt(c, 0x00146C40, 0x00485128);  // 00485123 call 0x00146C40
    c.esp = c.esp + 0x4u;  // 00485128 add esp, 0x04
    Push(c, 0x0u);  // 0048512B push 0x00
    Push(c, 0x0u);  // 0048512D push 0x00
    c.ecx = c.eax;  // 0048512F mov ecx, eax
    CallAt(c, 0x00015A90, 0x00485136);  // 00485131 call 0x00015A90
    c.edi = Pop(c);  // 00485136 pop edi
    c.esi = Pop(c);  // 00485137 pop esi
    c.ebp = Pop(c);  // 00485138 pop ebp
    c.ebx = Pop(c);  // 00485139 pop ebx
    return Ret(c);  // 0048513A ret
}

// BroLvl_oran_UnloadSlotEntities_Loop (0048508D): the loop of FUN_00485080: for each entity of the vehicle's slot array 0xE2A39A33 0x9221A4 with 0x78DBE561 and the entity deleted (0x922540)
void BroLvl_oran_UnloadSlotEntities_Loop(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = c.ecx;  // 0048508D lea ecx, [ecx]
loc_00485090:
    c.edi = R32(c.esp + 0x14u);  // 00485090 mov edi, [esp+0x14]
    Push(c, c.ecx);  // 00485094 push ecx
    c.eax = c.esp;  // 00485095 mov eax, esp
    W32(c.eax, c.edi);  // 00485097 mov [eax], edi
    CallAt(c, 0x00146C40, 0x0048509E);  // 00485099 call 0x00146C40
    c.edx = R32(c.eax + 0x8u);  // 0048509E mov edx, [eax+0x08]
    c.esp = c.esp + 0x4u;  // 004850A1 add esp, 0x04
    c.ecx = c.esi - 0x1u;  // 004850A4 lea ecx, [esi-0x01]
    ua = c.ecx; ub = c.edx;
    Push(c, c.ecx);  // 004850A9 push ecx
    c.eax = c.esp;  // 004850AA mov eax, esp
    W32(c.eax, c.edi);  // 004850AC mov [eax], edi
    if (int32_t(ua) < int32_t(ub)) {  // 004850AE jnl 0x00485123
        CallAt(c, 0x00146C40, 0x004850B5);  // 004850B0 call 0x00146C40
        c.edi = c.eax;  // 004850B5 mov edi, eax
        c.eax = R32(c.edi + 0x8u);  // 004850B7 mov eax, [edi+0x08]
        c.ebx = c.esi - 0x1u;  // 004850BA lea ebx, [esi-0x01]
        c.esp = c.esp + 0x4u;  // 004850BD add esp, 0x04
        if (c.ebx >= c.eax) {  // 004850C2 jb 0x004850D0
            c.edx = c.esi + 0x3u;  // 004850C4 lea edx, [esi+0x03]
            Push(c, c.edx);  // 004850C7 push edx
            Push(c, c.esi);  // 004850C8 push esi
            c.ecx = c.edi;  // 004850C9 mov ecx, edi
            CallAt(c, 0x00015A90, 0x004850D0);  // 004850CB call 0x00015A90
        }
        c.eax = R32(c.edi);  // 004850D0 mov eax, [edi]
        c.eax = c.eax + c.ebp;  // 004850D2 add eax, ebp
        c.eax = R32(c.eax);  // 004850D4 mov eax, [eax]
        Push(c, 0x78DBE561u);  // 004850D6 push 0x78DBE561
        Push(c, c.eax);  // 004850DB push eax
        CallAt(c, R32(0x9221A4u), 0x004850E2);  // 004850DC call [0x009221A4]
        c.ecx = R32(c.esp + 0x1Cu);  // 004850E2 mov ecx, [esp+0x1C]
        c.esp = c.esp + 0x4u;  // 004850E6 add esp, 0x04
        c.eax = c.esp;  // 004850E9 mov eax, esp
        W32(c.eax, c.ecx);  // 004850EB mov [eax], ecx
        CallAt(c, 0x00146C40, 0x004850F2);  // 004850ED call 0x00146C40
        c.edi = c.eax;  // 004850F2 mov edi, eax
        c.eax = R32(c.edi + 0x8u);  // 004850F4 mov eax, [edi+0x08]
        c.esp = c.esp + 0x4u;  // 004850F7 add esp, 0x04
        if (c.ebx >= c.eax) {  // 004850FC jb 0x0048510A
            c.edx = c.esi + 0x3u;  // 004850FE lea edx, [esi+0x03]
            Push(c, c.edx);  // 00485101 push edx
            Push(c, c.esi);  // 00485102 push esi
            c.ecx = c.edi;  // 00485103 mov ecx, edi
            CallAt(c, 0x00015A90, 0x0048510A);  // 00485105 call 0x00015A90
        }
        c.eax = R32(c.edi);  // 0048510A mov eax, [edi]
        c.eax = c.eax + c.ebp;  // 0048510C add eax, ebp
        c.eax = R32(c.eax);  // 0048510E mov eax, [eax]
        Push(c, c.eax);  // 00485110 push eax
        CallAt(c, R32(0x922540u), 0x00485117);  // 00485111 call [0x00922540]
        c.esp = c.esp + 0x4u;  // 00485117 add esp, 0x04
        c.esi = c.esi + 1u;  // 0048511A inc esi
        c.ebp = c.ebp + 0x4u;  // 0048511B add ebp, 0x04
        goto loc_00485090;  // 0048511E jmp 0x00485090
    }
    CallAt(c, 0x00146C40, 0x00485128);  // 00485123 call 0x00146C40
    c.esp = c.esp + 0x4u;  // 00485128 add esp, 0x04
    Push(c, 0x0u);  // 0048512B push 0x00
    Push(c, 0x0u);  // 0048512D push 0x00
    c.ecx = c.eax;  // 0048512F mov ecx, eax
    CallAt(c, 0x00015A90, 0x00485136);  // 00485131 call 0x00015A90
    c.edi = Pop(c);  // 00485136 pop edi
    c.esi = Pop(c);  // 00485137 pop esi
    c.ebp = Pop(c);  // 00485138 pop ebp
    c.ebx = Pop(c);  // 00485139 pop ebx
    return Ret(c);  // 0048513A ret
}

// BroLvl_oran_SpawnSpitfire_2 (00485140): a Spitfire spawned: oran_Vehicles, Spitfire_noturret and v_spitfire_flying made strings, the vehicle made (0x922494, 0x9222FC) and set up (BroLvl_oran_EntSetup47B350)
void BroLvl_oran_SpawnSpitfire_2(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00485140 push 0xFFFFFFFF
    Push(c, 0x341016u);  // 00485142 push 0x341016
    c.eax = R32(c.fs_base);  // 00485147 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0048514D push eax
    W32(c.fs_base, c.esp);  // 0048514E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00485155 sub esp, 0x0C
    Push(c, c.esi);  // 00485158 push esi
    Push(c, c.edi);  // 00485159 push edi
    Push(c, 0x7F8DA8u);  // 0048515A push 0x7F8DA8
    c.ecx = c.esp + 0x14u;  // 0048515F lea ecx, [esp+0x14]
    W32(c.esp + 0x20u, 0x0u);  // 00485163 mov dword ptr [esp+0x20], 0x00
    CallAt(c, 0x0011EB50, 0x00485170);  // 0048516B call 0x0011EB50
    Push(c, 0x7F8D94u);  // 00485170 push 0x7F8D94
    c.ecx = c.esp + 0x10u;  // 00485175 lea ecx, [esp+0x10]
    W8(c.esp + 0x20u, uint8_t(0x1u));  // 00485179 mov byte ptr [esp+0x20], 0x01
    CallAt(c, 0x0011EB50, 0x00485183);  // 0048517E call 0x0011EB50
    Push(c, 0x7F8D80u);  // 00485183 push 0x7F8D80
    c.ecx = c.esp + 0xCu;  // 00485188 lea ecx, [esp+0x0C]
    W8(c.esp + 0x20u, uint8_t(0x2u));  // 0048518C mov byte ptr [esp+0x20], 0x02
    CallAt(c, 0x0011EB50, 0x00485196);  // 00485191 call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 00485196 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0048519A push eax
    W8(c.esp + 0x20u, uint8_t(0x3u));  // 0048519B mov byte ptr [esp+0x20], 0x03
    CallAt(c, R32(0x922494u), 0x004851A6);  // 004851A0 call [0x00922494]
    Push(c, c.eax);  // 004851A6 push eax
    c.ecx = c.esp + 0x44u;  // 004851A7 lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 004851AB push ecx
    c.edx = c.esp + 0x38u;  // 004851AC lea edx, [esp+0x38]
    Push(c, c.edx);  // 004851B0 push edx
    c.eax = c.esp + 0x1Cu;  // 004851B1 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 004851B5 push eax
    c.ecx = c.esp + 0x3Cu;  // 004851B6 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 004851BA push ecx
    c.edx = c.esp + 0x20u;  // 004851BB lea edx, [esp+0x20]
    Push(c, c.edx);  // 004851BF push edx
    CallAt(c, R32(0x9222FCu), 0x004851C6);  // 004851C0 call [0x009222FC]
    c.esp = c.esp + 0x1Cu;  // 004851C6 add esp, 0x1C
    c.ecx = c.esp + 0x8u;  // 004851C9 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 004851CD mov esi, eax
    W8(c.esp + 0x1Cu, uint8_t(0x2u));  // 004851CF mov byte ptr [esp+0x1C], 0x02
    CallAt(c, 0x0011D640, 0x004851D9);  // 004851D4 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 004851D9 lea ecx, [esp+0x0C]
    W8(c.esp + 0x1Cu, uint8_t(0x1u));  // 004851DD mov byte ptr [esp+0x1C], 0x01
    CallAt(c, 0x0011D640, 0x004851E7);  // 004851E2 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 004851E7 lea ecx, [esp+0x10]
    W8(c.esp + 0x1Cu, uint8_t(0x0u));  // 004851EB mov byte ptr [esp+0x1C], 0x00
    CallAt(c, 0x0011D640, 0x004851F5);  // 004851F0 call 0x0011D640
    c.eax = R32(c.esp + 0x48u);  // 004851F5 mov eax, [esp+0x48]
    c.ecx = R32(c.esp + 0x38u);  // 004851F9 mov ecx, [esp+0x38]
    Push(c, c.eax);  // 004851FD push eax
    Push(c, c.ecx);  // 004851FE push ecx
    Push(c, c.ecx);  // 004851FF push ecx
    c.eax = c.esp;  // 00485200 mov eax, esp
    W32(c.esp + 0x54u, c.esp);  // 00485202 mov [esp+0x54], esp
    W32(c.eax, c.esi);  // 00485206 mov [eax], esi
    CallAt(c, 0x00481B80, 0x0048520D);  // 00485208 call 0x00481B80
    c.edi = R32(c.esp + 0x30u);  // 0048520D mov edi, [esp+0x30]
    c.esp = c.esp + 0xCu;  // 00485211 add esp, 0x0C
    c.ecx = c.esp + 0x28u;  // 00485214 lea ecx, [esp+0x28]
    W32(c.edi, c.esi);  // 00485218 mov [edi], esi
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 0048521A mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00485227);  // 00485222 call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 00485227 mov ecx, [esp+0x14]
    c.eax = c.edi;  // 0048522B mov eax, edi
    c.edi = Pop(c);  // 0048522D pop edi
    W32(c.fs_base, c.ecx);  // 0048522E mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00485235 pop esi
    c.esp = c.esp + 0x18u;  // 00485236 add esp, 0x18
    return Ret(c);  // 00485239 ret
}

// Scr_StartThread_ent_ORAN (00489100): a thread started on the entity (BroLvl_oran_Fn484F90 functor, 0x922928, 0x92216C) and its default fields 0x8473DD9D, 0xB5B3A1F8, 0x59CB9DD1 and 0xB8826C68 set (ScrField_Default_*)
void Scr_StartThread_ent_ORAN(X86Context& c) {
    c.eax = R32(c.fs_base);  // 00489100 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00489106 push 0xFFFFFFFF
    Push(c, 0x3412DCu);  // 00489108 push 0x3412DC
    Push(c, c.eax);  // 0048910D push eax
    c.eax = R32(c.esp + 0x14u);  // 0048910E mov eax, [esp+0x14]
    W32(c.fs_base, c.esp);  // 00489112 mov fs:[0x00000000], esp
    Push(c, c.esi);  // 00489119 push esi
    c.esi = R32(c.esp + 0x14u);  // 0048911A mov esi, [esp+0x14]
    Push(c, c.eax);  // 0048911E push eax
    Push(c, c.ecx);  // 0048911F push ecx
    c.eax = c.esp;  // 00489120 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00489122 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 00489126 mov [eax], esi
    CallAt(c, 0x00484F90, 0x0048912D);  // 00489128 call 0x00484F90
    Push(c, 0xCu);  // 0048912D push 0x0C
    CallAt(c, R32(0x922928u), 0x00489135);  // 0048912F call [0x00922928]
    c.esp = c.esp + 0xCu;  // 00489135 add esp, 0x0C
    if (c.eax != 0) {  // 0048913A jz 0x0048914E
        W32(c.eax, 0x7F5BA0u);  // 0048913C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x466BD0u);  // 00489142 mov dword ptr [eax+0x04], 0x466BD0
        W32(c.eax + 0x8u, c.esi);  // 00489149 mov [eax+0x08], esi
        goto loc_00489150;  // 0048914C jmp 0x00489150
    }
    c.eax = 0u;  // 0048914E xor eax, eax
loc_00489150:
    Push(c, 0x0u);  // 00489150 push 0x00
    Push(c, c.eax);  // 00489152 push eax
    Push(c, c.esi);  // 00489153 push esi
    Push(c, 0x0u);  // 00489154 push 0x00
    Push(c, 0x0u);  // 00489156 push 0x00
    Push(c, 0x0u);  // 00489158 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00489160);  // 0048915A call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 00489160 add esp, 0x14
    c.eax = c.esp;  // 00489163 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00489165 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 00489169 mov [eax], esi
    CallAt(c, 0x0012B830, 0x00489170);  // 0048916B call 0x0012B830
    W32(c.eax, 0x10u);  // 00489170 mov dword ptr [eax], 0x10
    c.eax = c.esp;  // 00489176 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00489178 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 0048917C mov [eax], esi
    CallAt(c, 0x00129B20, 0x00489183);  // 0048917E call 0x00129B20
    W32(c.eax, 0xFAu);  // 00489183 mov dword ptr [eax], 0xFA
    c.eax = c.esp;  // 00489189 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0048918B mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 0048918F mov [eax], esi
    CallAt(c, 0x00129400, 0x00489196);  // 00489191 call 0x00129400
    W32(c.eax, 0xE22512F1u);  // 00489196 mov dword ptr [eax], 0xE22512F1
    c.eax = c.esp;  // 0048919C mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0048919E mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 004891A2 mov [eax], esi
    CallAt(c, 0x0012B8D0, 0x004891A9);  // 004891A4 call 0x0012B8D0
    c.ecx = R32(0x921D20u);  // 004891A9 mov ecx, [0x00921D20]
    W32(c.eax, c.ecx);  // 004891AF mov [eax], ecx
    c.ecx = R32(c.esp + 0x8u);  // 004891B1 mov ecx, [esp+0x08]
    c.esp = c.esp + 0x4u;  // 004891B5 add esp, 0x04
    W32(c.fs_base, c.ecx);  // 004891B8 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004891BF pop esi
    c.esp = c.esp + 0xCu;  // 004891C0 add esp, 0x0C
    return Ret(c);  // 004891C3 ret
}

// BroLvl_oran_SpawnSpitfireCopy (004891D0): (name, ...) the name copied (ScriptString_Copy) and passed to BroLvl_oran_SpawnSpitfire_2, then released
void BroLvl_oran_SpawnSpitfireCopy(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004891D0 push 0xFFFFFFFF
    Push(c, 0x3412EEu);  // 004891D2 push 0x3412EE
    c.eax = R32(c.fs_base);  // 004891D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004891DD push eax
    W32(c.fs_base, c.esp);  // 004891DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 004891E5 sub esp, 0x10
    Push(c, c.esi);  // 004891E8 push esi
    c.xmm[0] = X86Xmm{};  // 004891E9 xorps xmm0, xmm0
    Push(c, c.ecx);  // 004891EC push ecx
    c.eax = c.esp;  // 004891ED mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 004891EF mov [esp+0x08], esp
    W8(c.eax, uint8_t(0x0u));  // 004891F3 mov byte ptr [eax], 0x00
    c.esp = c.esp - 0xCu;  // 004891F6 sub esp, 0x0C
    c.eax = c.esp;  // 004891F9 mov eax, esp
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 004891FB movss [esp+0x18], xmm0
    c.ecx = R32(c.esp + 0x18u);  // 00489201 mov ecx, [esp+0x18]
    W32(c.eax, c.ecx);  // 00489205 mov [eax], ecx
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00489207 movss [esp+0x1C], xmm0
    c.edx = R32(c.esp + 0x1Cu);  // 0048920D mov edx, [esp+0x1C]
    W32(c.eax + 0x4u, c.edx);  // 00489211 mov [eax+0x04], edx
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00489214 movss [esp+0x20], xmm0
    c.ecx = R32(c.esp + 0x20u);  // 0048921A mov ecx, [esp+0x20]
    W32(c.eax + 0x8u, c.ecx);  // 0048921E mov [eax+0x08], ecx
    Push(c, c.ecx);  // 00489221 push ecx
    c.eax = c.esp;  // 00489222 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00489224 mov [esp+0x18], esp
    c.esp = c.esp - 0xCu;  // 00489228 sub esp, 0x0C
    W32(c.eax, 0x0u);  // 0048922B mov dword ptr [eax], 0x00
    c.edx = c.esp;  // 00489231 mov edx, esp
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00489233 movss [esp+0x28], xmm0
    c.eax = R32(c.esp + 0x28u);  // 00489239 mov eax, [esp+0x28]
    W32(c.edx, c.eax);  // 0048923D mov [edx], eax
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0048923F movss [esp+0x2C], xmm0
    c.ecx = R32(c.esp + 0x2Cu);  // 00489245 mov ecx, [esp+0x2C]
    W32(c.edx + 0x4u, c.ecx);  // 00489249 mov [edx+0x04], ecx
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0048924C movss [esp+0x30], xmm0
    c.eax = R32(c.esp + 0x30u);  // 00489252 mov eax, [esp+0x30]
    Push(c, c.ecx);  // 00489256 push ecx
    W32(c.edx + 0x8u, c.eax);  // 00489257 mov [edx+0x08], eax
    c.edx = c.esp + 0x4Cu;  // 0048925A lea edx, [esp+0x4C]
    c.ecx = c.esp;  // 0048925E mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 00489260 mov [esp+0x28], esp
    Push(c, c.edx);  // 00489264 push edx
    W32(c.esp + 0x44u, 0x0u);  // 00489265 mov dword ptr [esp+0x44], 0x00
    CallAt(c, 0x0011D5E0, 0x00489272);  // 0048926D call 0x0011D5E0
    c.esi = R32(c.esp + 0x48u);  // 00489272 mov esi, [esp+0x48]
    Push(c, c.esi);  // 00489276 push esi
    CallAt(c, 0x00485140, 0x0048927C);  // 00489277 call 0x00485140
    c.esp = c.esp + 0x28u;  // 0048927C add esp, 0x28
    c.ecx = c.esp + 0x28u;  // 0048927F lea ecx, [esp+0x28]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 00489283 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00489290);  // 0048928B call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 00489290 mov ecx, [esp+0x14]
    c.eax = c.esi;  // 00489294 mov eax, esi
    W32(c.fs_base, c.ecx);  // 00489296 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0048929D pop esi
    c.esp = c.esp + 0x1Cu;  // 0048929E add esp, 0x1C
    return Ret(c);  // 004892A1 ret
}

// BroLvl_oran_SpawnConvoyVehicleCopyA (0048AB10): (a, b, ...) both strings copied and passed to BroLvl_oran_SpawnConvoyVehicle, then released (the other argument order of 0x48AC00)
void BroLvl_oran_SpawnConvoyVehicleCopyA(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0048AB10 push 0xFFFFFFFF
    Push(c, 0x341462u);  // 0048AB12 push 0x341462
    c.eax = R32(c.fs_base);  // 0048AB17 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0048AB1D push eax
    W32(c.fs_base, c.esp);  // 0048AB1E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 0048AB25 sub esp, 0x14
    Push(c, c.esi);  // 0048AB28 push esi
    c.xmm[0] = X86Xmm{};  // 0048AB29 xorps xmm0, xmm0
    Push(c, c.ecx);  // 0048AB2C push ecx
    c.eax = c.esp;  // 0048AB2D mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 0048AB2F mov [esp+0x08], esp
    W8(c.eax, uint8_t(0x0u));  // 0048AB33 mov byte ptr [eax], 0x00
    c.esp = c.esp - 0xCu;  // 0048AB36 sub esp, 0x0C
    c.eax = c.esp;  // 0048AB39 mov eax, esp
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0048AB3B movss [esp+0x1C], xmm0
    c.ecx = R32(c.esp + 0x1Cu);  // 0048AB41 mov ecx, [esp+0x1C]
    W32(c.eax, c.ecx);  // 0048AB45 mov [eax], ecx
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0048AB47 movss [esp+0x20], xmm0
    c.edx = R32(c.esp + 0x20u);  // 0048AB4D mov edx, [esp+0x20]
    W32(c.eax + 0x4u, c.edx);  // 0048AB51 mov [eax+0x04], edx
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0048AB54 movss [esp+0x24], xmm0
    c.ecx = R32(c.esp + 0x24u);  // 0048AB5A mov ecx, [esp+0x24]
    W32(c.eax + 0x8u, c.ecx);  // 0048AB5E mov [eax+0x08], ecx
    c.esp = c.esp - 0xCu;  // 0048AB61 sub esp, 0x0C
    c.edx = c.esp;  // 0048AB64 mov edx, esp
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0048AB66 movss [esp+0x28], xmm0
    c.eax = R32(c.esp + 0x28u);  // 0048AB6C mov eax, [esp+0x28]
    W32(c.edx, c.eax);  // 0048AB70 mov [edx], eax
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0048AB72 movss [esp+0x2C], xmm0
    c.ecx = R32(c.esp + 0x2Cu);  // 0048AB78 mov ecx, [esp+0x2C]
    W32(c.edx + 0x4u, c.ecx);  // 0048AB7C mov [edx+0x04], ecx
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0048AB7F movss [esp+0x30], xmm0
    c.eax = R32(c.esp + 0x30u);  // 0048AB85 mov eax, [esp+0x30]
    Push(c, c.ecx);  // 0048AB89 push ecx
    W32(c.edx + 0x8u, c.eax);  // 0048AB8A mov [edx+0x08], eax
    c.edx = c.esp + 0x50u;  // 0048AB8D lea edx, [esp+0x50]
    c.ecx = c.esp;  // 0048AB91 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 0048AB93 mov [esp+0x24], esp
    Push(c, c.edx);  // 0048AB97 push edx
    W32(c.esp + 0x44u, 0x1u);  // 0048AB98 mov dword ptr [esp+0x44], 0x01
    CallAt(c, 0x0011D5E0, 0x0048ABA5);  // 0048ABA0 call 0x0011D5E0
    Push(c, c.ecx);  // 0048ABA5 push ecx
    c.eax = c.esp + 0x50u;  // 0048ABA6 lea eax, [esp+0x50]
    c.ecx = c.esp;  // 0048ABAA mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0048ABAC mov [esp+0x2C], esp
    Push(c, c.eax);  // 0048ABB0 push eax
    W8(c.esp + 0x48u, uint8_t(0x2u));  // 0048ABB1 mov byte ptr [esp+0x48], 0x02
    CallAt(c, 0x0011D5E0, 0x0048ABBB);  // 0048ABB6 call 0x0011D5E0
    c.esi = R32(c.esp + 0x4Cu);  // 0048ABBB mov esi, [esp+0x4C]
    Push(c, c.esi);  // 0048ABBF push esi
    W8(c.esp + 0x48u, uint8_t(0x1u));  // 0048ABC0 mov byte ptr [esp+0x48], 0x01
    CallAt(c, 0x00489910, 0x0048ABCA);  // 0048ABC5 call 0x00489910
    c.esp = c.esp + 0x28u;  // 0048ABCA add esp, 0x28
    c.ecx = c.esp + 0x2Cu;  // 0048ABCD lea ecx, [esp+0x2C]
    W8(c.esp + 0x20u, uint8_t(0x0u));  // 0048ABD1 mov byte ptr [esp+0x20], 0x00
    CallAt(c, 0x0011D640, 0x0048ABDB);  // 0048ABD6 call 0x0011D640
    c.ecx = c.esp + 0x30u;  // 0048ABDB lea ecx, [esp+0x30]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 0048ABDF mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0048ABEC);  // 0048ABE7 call 0x0011D640
    c.ecx = R32(c.esp + 0x18u);  // 0048ABEC mov ecx, [esp+0x18]
    c.eax = c.esi;  // 0048ABF0 mov eax, esi
    W32(c.fs_base, c.ecx);  // 0048ABF2 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0048ABF9 pop esi
    c.esp = c.esp + 0x20u;  // 0048ABFA add esp, 0x20
    return Ret(c);  // 0048ABFD ret
}

// BroLvl_oran_SpawnConvoyVehicleCopyB (0048AC00): (a, b, ...) both strings copied and passed to BroLvl_oran_SpawnConvoyVehicle, then released
void BroLvl_oran_SpawnConvoyVehicleCopyB(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0048AC00 push 0xFFFFFFFF
    Push(c, 0x341484u);  // 0048AC02 push 0x341484
    c.eax = R32(c.fs_base);  // 0048AC07 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0048AC0D push eax
    W32(c.fs_base, c.esp);  // 0048AC0E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 0048AC15 sub esp, 0x10
    Push(c, c.esi);  // 0048AC18 push esi
    c.xmm[0] = X86Xmm{};  // 0048AC19 xorps xmm0, xmm0
    Push(c, c.ecx);  // 0048AC1C push ecx
    c.eax = c.esp;  // 0048AC1D mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 0048AC1F mov [esp+0x08], esp
    W8(c.eax, uint8_t(0x0u));  // 0048AC23 mov byte ptr [eax], 0x00
    c.esp = c.esp - 0xCu;  // 0048AC26 sub esp, 0x0C
    c.eax = c.esp;  // 0048AC29 mov eax, esp
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0048AC2B movss [esp+0x18], xmm0
    c.ecx = R32(c.esp + 0x18u);  // 0048AC31 mov ecx, [esp+0x18]
    W32(c.eax, c.ecx);  // 0048AC35 mov [eax], ecx
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0048AC37 movss [esp+0x1C], xmm0
    c.edx = R32(c.esp + 0x1Cu);  // 0048AC3D mov edx, [esp+0x1C]
    W32(c.eax + 0x4u, c.edx);  // 0048AC41 mov [eax+0x04], edx
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0048AC44 movss [esp+0x20], xmm0
    c.ecx = R32(c.esp + 0x20u);  // 0048AC4A mov ecx, [esp+0x20]
    W32(c.eax + 0x8u, c.ecx);  // 0048AC4E mov [eax+0x08], ecx
    c.eax = R32(c.esp + 0x40u);  // 0048AC51 mov eax, [esp+0x40]
    c.ecx = R32(c.esp + 0x44u);  // 0048AC55 mov ecx, [esp+0x44]
    c.esp = c.esp - 0xCu;  // 0048AC59 sub esp, 0x0C
    c.edx = c.esp;  // 0048AC5C mov edx, esp
    W32(c.edx, c.eax);  // 0048AC5E mov [edx], eax
    c.eax = R32(c.esp + 0x54u);  // 0048AC60 mov eax, [esp+0x54]
    W32(c.edx + 0x4u, c.ecx);  // 0048AC64 mov [edx+0x04], ecx
    Push(c, c.ecx);  // 0048AC67 push ecx
    W32(c.edx + 0x8u, c.eax);  // 0048AC68 mov [edx+0x08], eax
    c.edx = c.esp + 0x4Cu;  // 0048AC6B lea edx, [esp+0x4C]
    c.ecx = c.esp;  // 0048AC6F mov ecx, esp
    W32(c.esp + 0x50u, c.esp);  // 0048AC71 mov [esp+0x50], esp
    Push(c, c.edx);  // 0048AC75 push edx
    W32(c.esp + 0x40u, 0x1u);  // 0048AC76 mov dword ptr [esp+0x40], 0x01
    CallAt(c, 0x0011D5E0, 0x0048AC83);  // 0048AC7E call 0x0011D5E0
    Push(c, c.ecx);  // 0048AC83 push ecx
    c.eax = c.esp + 0x4Cu;  // 0048AC84 lea eax, [esp+0x4C]
    c.ecx = c.esp;  // 0048AC88 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0048AC8A mov [esp+0x28], esp
    Push(c, c.eax);  // 0048AC8E push eax
    W8(c.esp + 0x44u, uint8_t(0x2u));  // 0048AC8F mov byte ptr [esp+0x44], 0x02
    CallAt(c, 0x0011D5E0, 0x0048AC99);  // 0048AC94 call 0x0011D5E0
    c.esi = R32(c.esp + 0x48u);  // 0048AC99 mov esi, [esp+0x48]
    Push(c, c.esi);  // 0048AC9D push esi
    W8(c.esp + 0x44u, uint8_t(0x1u));  // 0048AC9E mov byte ptr [esp+0x44], 0x01
    CallAt(c, 0x00489910, 0x0048ACA8);  // 0048ACA3 call 0x00489910
    c.esp = c.esp + 0x28u;  // 0048ACA8 add esp, 0x28
    c.ecx = c.esp + 0x28u;  // 0048ACAB lea ecx, [esp+0x28]
    W8(c.esp + 0x1Cu, uint8_t(0x0u));  // 0048ACAF mov byte ptr [esp+0x1C], 0x00
    CallAt(c, 0x0011D640, 0x0048ACB9);  // 0048ACB4 call 0x0011D640
    c.ecx = c.esp + 0x2Cu;  // 0048ACB9 lea ecx, [esp+0x2C]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 0048ACBD mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0048ACCA);  // 0048ACC5 call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 0048ACCA mov ecx, [esp+0x14]
    c.eax = c.esi;  // 0048ACCE mov eax, esi
    W32(c.fs_base, c.ecx);  // 0048ACD0 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0048ACD7 pop esi
    c.esp = c.esp + 0x1Cu;  // 0048ACD8 add esp, 0x1C
    return Ret(c);  // 0048ACDB ret
}

// BroLvl_oran_RunTwoArrayCalls_A (0048E100): two arrays copied (PtrVector_Assign_PROLOGUE_45C270) and passed to FUN_0048b280 and FUN_0048b5f0, then DeleteSelfAtEndN threads ("oran_airshow::DeleteSelfAtEndN", 0x9221BC) set up and entities deleted (0x922540)
void BroLvl_oran_RunTwoArrayCalls_A(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0048E100 push 0xFFFFFFFF
    Push(c, 0x34163Bu);  // 0048E102 push 0x34163B
    c.eax = R32(c.fs_base);  // 0048E107 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0048E10D push eax
    W32(c.fs_base, c.esp);  // 0048E10E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0048E115 sub esp, 0x08
    Push(c, c.ebx);  // 0048E118 push ebx
    Push(c, c.esi);  // 0048E119 push esi
    c.esp = c.esp - 0xCu;  // 0048E11A sub esp, 0x0C
    c.ecx = c.esp;  // 0048E11D mov ecx, esp
    c.ebx = 0u;  // 0048E11F xor ebx, ebx
    c.eax = c.esp + 0x34u;  // 0048E121 lea eax, [esp+0x34]
    W32(c.esp + 0x18u, c.esp);  // 0048E125 mov [esp+0x18], esp
    Push(c, c.eax);  // 0048E129 push eax
    W32(c.esp + 0x28u, c.ebx);  // 0048E12A mov [esp+0x28], ebx
    W32(c.ecx, c.ebx);  // 0048E12E mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 0048E130 mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 0048E133 mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x0048E13B);  // 0048E136 call 0x0045C270
    c.esi = R32(c.esp + 0x30u);  // 0048E13B mov esi, [esp+0x30]
    Push(c, c.ecx);  // 0048E13F push ecx
    c.eax = c.esp;  // 0048E140 mov eax, esp
    c.ecx = c.esp + 0x1Bu;  // 0048E142 lea ecx, [esp+0x1B]
    W32(c.esp + 0x1Cu, c.esp);  // 0048E146 mov [esp+0x1C], esp
    Push(c, c.ecx);  // 0048E14A push ecx
    W32(c.eax, c.esi);  // 0048E14B mov [eax], esi
    CallAt(c, 0x0048B280, 0x0048E152);  // 0048E14D call 0x0048B280
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0048E152 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x14u;  // 0048E154 add esp, 0x14
    if ((c.ecx & 0xFF) != (c.ebx & 0xFF)) goto loc_0048E1F7;  // 0048E159 jnz 0x0048E1F7
    c.edx = R32(0x921D04u);  // 0048E15F mov edx, [0x00921D04]
    c.eax = R32(c.edx + 0x9CCu);  // 0048E165 mov eax, [edx+0x9CC]
    c.ecx = 0u;  // 0048E16B xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 0048E16F setnle cl
    c.eax = c.ecx;  // 0048E172 mov eax, ecx
    if (c.eax == c.ebx) goto loc_0048E1ED;  // 0048E176 jz 0x0048E1ED
    Push(c, c.ecx);  // 0048E178 push ecx
    W32(c.esp + 0x28u, c.esp);  // 0048E179 mov [esp+0x28], esp
    c.eax = c.esp;  // 0048E17D mov eax, esp
    c.esp = c.esp - 0xCu;  // 0048E17F sub esp, 0x0C
    c.ecx = c.esp;  // 0048E182 mov ecx, esp
    W32(c.eax, c.ebx);  // 0048E184 mov [eax], ebx
    c.edx = c.esp + 0x38u;  // 0048E186 lea edx, [esp+0x38]
    W32(c.esp + 0x1Cu, c.esp);  // 0048E18A mov [esp+0x1C], esp
    Push(c, c.edx);  // 0048E18E push edx
    W32(c.ecx, c.ebx);  // 0048E18F mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 0048E191 mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 0048E194 mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x0048E19C);  // 0048E197 call 0x0045C270
    Push(c, c.ecx);  // 0048E19C push ecx
    c.eax = c.esp;  // 0048E19D mov eax, esp
    W32(c.eax, c.esi);  // 0048E19F mov [eax], esi
    c.eax = c.esp + 0x38u;  // 0048E1A1 lea eax, [esp+0x38]
    W32(c.esp + 0x20u, c.esp);  // 0048E1A5 mov [esp+0x20], esp
    Push(c, c.eax);  // 0048E1A9 push eax
    CallAt(c, 0x0048B5F0, 0x0048E1AF);  // 0048E1AA call 0x0048B5F0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0048E1AF mov cl, byte ptr [eax]
    c.esp = c.esp + 0x18u;  // 0048E1B1 add esp, 0x18
    if ((c.ecx & 0xFF) == (c.ebx & 0xFF)) goto loc_0048E1ED;  // 0048E1B6 jz 0x0048E1ED
    c.ecx = c.esp + 0x24u;  // 0048E1B8 lea ecx, [esp+0x24]
    Push(c, 0x7FA240u);  // 0048E1BC push 0x7FA240
    Push(c, c.ecx);  // 0048E1C1 push ecx
    CallAt(c, 0x0011D890, 0x0048E1C7);  // 0048E1C2 call 0x0011D890
    c.eax = R32(c.eax);  // 0048E1C7 mov eax, [eax]
    Push(c, c.eax);  // 0048E1C9 push eax
    Push(c, 0x710AFFEFu);  // 0048E1CA push 0x710AFFEF
    Push(c, c.esi);  // 0048E1CF push esi
    CallAt(c, R32(0x9221BCu), 0x0048E1D6);  // 0048E1D0 call [0x009221BC]
    c.eax = R32(0x921D04u);  // 0048E1D6 mov eax, [0x00921D04]
    c.ecx = R32(c.eax + 0x9CCu);  // 0048E1DB mov ecx, [eax+0x9CC]
    c.esp = c.esp + 0x14u;  // 0048E1E1 add esp, 0x14
    c.ecx = c.ecx - 1u;  // 0048E1E4 dec ecx
    W32(c.eax + 0x9CCu, c.ecx);  // 0048E1E5 mov [eax+0x9CC], ecx
    goto loc_0048E1F7;  // 0048E1EB jmp 0x0048E1F7
loc_0048E1ED:
    Push(c, c.esi);  // 0048E1ED push esi
    CallAt(c, R32(0x922540u), 0x0048E1F4);  // 0048E1EE call [0x00922540]
    c.esp = c.esp + 0x4u;  // 0048E1F4 add esp, 0x04
loc_0048E1F7:
    c.eax = R32(c.esp + 0x28u);  // 0048E1F7 mov eax, [esp+0x28]
    ua = c.eax; ub = c.ebx;
    c.esi = R32(c.esp + 0x20u);  // 0048E1FD mov esi, [esp+0x20]
    W8(c.esi, uint8_t(0x1u));  // 0048E201 mov byte ptr [esi], 0x01
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0048E204 mov dword ptr [esp+0x18], 0xFFFFFFFF
    if (ua != ub) {  // 0048E20C jz 0x0048E217
        Push(c, c.eax);  // 0048E20E push eax
        CallAt(c, 0x002F5E10, 0x0048E214);  // 0048E20F call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0048E214 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x10u);  // 0048E217 mov ecx, [esp+0x10]
    c.eax = c.esi;  // 0048E21B mov eax, esi
    c.esi = Pop(c);  // 0048E21D pop esi
    W32(c.fs_base, c.ecx);  // 0048E21E mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0048E225 pop ebx
    c.esp = c.esp + 0x14u;  // 0048E226 add esp, 0x14
    return Ret(c);  // 0048E229 ret
}

// BroLvl_oran_RunTwoArrayCalls_B (0048E230): two arrays copied (PtrVector_Assign_PROLOGUE_45C270) and passed to FUN_0048bbb0 and FUN_0048c570, then freed
void BroLvl_oran_RunTwoArrayCalls_B(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0048E230 push 0xFFFFFFFF
    Push(c, 0x34164Du);  // 0048E232 push 0x34164D
    c.eax = R32(c.fs_base);  // 0048E237 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0048E23D push eax
    W32(c.fs_base, c.esp);  // 0048E23E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0048E245 push ecx
    Push(c, c.ebx);  // 0048E246 push ebx
    Push(c, c.esi);  // 0048E247 push esi
    c.eax = R32(0x921D04u);  // 0048E248 mov eax, [0x00921D04]
    c.eax = R32(c.eax + 0x8BCu);  // 0048E24D mov eax, [eax+0x8BC]
    c.ebx = 0u;  // 0048E253 xor ebx, ebx
    ua = c.eax; ub = 0x6u;
    W32(c.esp + 0x14u, c.ebx);  // 0048E258 mov [esp+0x14], ebx
    if (ua == ub) {  // 0048E25C jnz 0x0048E29F
        c.ecx = R32(c.esp + 0x34u);  // 0048E25E mov ecx, [esp+0x34]
        c.edx = R32(c.esp + 0x30u);  // 0048E262 mov edx, [esp+0x30]
        Push(c, c.ecx);  // 0048E266 push ecx
        Push(c, c.edx);  // 0048E267 push edx
        c.esp = c.esp - 0xCu;  // 0048E268 sub esp, 0x0C
        c.ecx = c.esp;  // 0048E26B mov ecx, esp
        c.eax = c.esp + 0x38u;  // 0048E26D lea eax, [esp+0x38]
        W32(c.esp + 0x1Cu, c.esp);  // 0048E271 mov [esp+0x1C], esp
        Push(c, c.eax);  // 0048E275 push eax
        W32(c.ecx, c.ebx);  // 0048E276 mov [ecx], ebx
        W32(c.ecx + 0x4u, c.ebx);  // 0048E278 mov [ecx+0x04], ebx
        W32(c.ecx + 0x8u, c.ebx);  // 0048E27B mov [ecx+0x08], ebx
        CallAt(c, 0x0045C270, 0x0048E283);  // 0048E27E call 0x0045C270
        c.esi = R32(c.esp + 0x30u);  // 0048E283 mov esi, [esp+0x30]
        Push(c, c.ecx);  // 0048E287 push ecx
        c.ecx = R32(c.esp + 0x38u);  // 0048E288 mov ecx, [esp+0x38]
        c.eax = c.esp;  // 0048E28C mov eax, esp
        W32(c.esp + 0x20u, c.esp);  // 0048E28E mov [esp+0x20], esp
        Push(c, c.esi);  // 0048E292 push esi
        W32(c.eax, c.ecx);  // 0048E293 mov [eax], ecx
        CallAt(c, 0x0048BBB0, 0x0048E29A);  // 0048E295 call 0x0048BBB0
        c.esp = c.esp + 0x1Cu;  // 0048E29A add esp, 0x1C
        goto loc_0048E2EB;  // 0048E29D jmp 0x0048E2EB
    }
    if (c.eax == 0x7u) {  // 0048E2A2 jnz 0x0048E2E5
        c.edx = R32(c.esp + 0x34u);  // 0048E2A4 mov edx, [esp+0x34]
        c.eax = R32(c.esp + 0x30u);  // 0048E2A8 mov eax, [esp+0x30]
        Push(c, c.edx);  // 0048E2AC push edx
        Push(c, c.eax);  // 0048E2AD push eax
        c.esp = c.esp - 0xCu;  // 0048E2AE sub esp, 0x0C
        c.ecx = c.esp;  // 0048E2B1 mov ecx, esp
        c.edx = c.esp + 0x38u;  // 0048E2B3 lea edx, [esp+0x38]
        W32(c.esp + 0x1Cu, c.esp);  // 0048E2B7 mov [esp+0x1C], esp
        Push(c, c.edx);  // 0048E2BB push edx
        W32(c.ecx, c.ebx);  // 0048E2BC mov [ecx], ebx
        W32(c.ecx + 0x4u, c.ebx);  // 0048E2BE mov [ecx+0x04], ebx
        W32(c.ecx + 0x8u, c.ebx);  // 0048E2C1 mov [ecx+0x08], ebx
        CallAt(c, 0x0045C270, 0x0048E2C9);  // 0048E2C4 call 0x0045C270
        c.esi = R32(c.esp + 0x30u);  // 0048E2C9 mov esi, [esp+0x30]
        Push(c, c.ecx);  // 0048E2CD push ecx
        c.ecx = R32(c.esp + 0x38u);  // 0048E2CE mov ecx, [esp+0x38]
        c.eax = c.esp;  // 0048E2D2 mov eax, esp
        W32(c.esp + 0x20u, c.esp);  // 0048E2D4 mov [esp+0x20], esp
        Push(c, c.esi);  // 0048E2D8 push esi
        W32(c.eax, c.ecx);  // 0048E2D9 mov [eax], ecx
        CallAt(c, 0x0048C570, 0x0048E2E0);  // 0048E2DB call 0x0048C570
        c.esp = c.esp + 0x1Cu;  // 0048E2E0 add esp, 0x1C
        goto loc_0048E2EB;  // 0048E2E3 jmp 0x0048E2EB
    }
    c.esi = R32(c.esp + 0x1Cu);  // 0048E2E5 mov esi, [esp+0x1C]
    W8(c.esi, uint8_t((c.ebx & 0xFF)));  // 0048E2E9 mov byte ptr [esi], bl
loc_0048E2EB:
    c.eax = R32(c.esp + 0x24u);  // 0048E2EB mov eax, [esp+0x24]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0048E2F1 mov dword ptr [esp+0x14], 0xFFFFFFFF
    if (ua != ub) {  // 0048E2F9 jz 0x0048E304
        Push(c, c.eax);  // 0048E2FB push eax
        CallAt(c, 0x002F5E10, 0x0048E301);  // 0048E2FC call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0048E301 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0xCu);  // 0048E304 mov ecx, [esp+0x0C]
    c.eax = c.esi;  // 0048E308 mov eax, esi
    c.esi = Pop(c);  // 0048E30A pop esi
    W32(c.fs_base, c.ecx);  // 0048E30B mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0048E312 pop ebx
    c.esp = c.esp + 0x10u;  // 0048E313 add esp, 0x10
    return Ret(c);  // 0048E316 ret
}

// BroLvl_oran_RegisterFourKeys (00495F10): four keys of the level's map (HashMap_Index_PROLOGUE_4641E0) each found or inserted (HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2)
void BroLvl_oran_RegisterFourKeys(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 00495F10 sub esp, 0x10
    c.ecx = R32(0x921D04u);  // 00495F13 mov ecx, [0x00921D04]
    Push(c, c.ebx);  // 00495F19 push ebx
    Push(c, c.ebp);  // 00495F1A push ebp
    Push(c, c.esi);  // 00495F1B push esi
    Push(c, c.edi);  // 00495F1C push edi
    c.eax = c.esp + 0x10u;  // 00495F1D lea eax, [esp+0x10]
    c.edi = 0xA2FB0086u;  // 00495F21 mov edi, 0xA2FB0086
    c.ebx = 0xC54429A9u;  // 00495F26 mov ebx, 0xC54429A9
    Push(c, c.eax);  // 00495F2B push eax
    c.ecx = c.ecx + 0x19Cu;  // 00495F2C add ecx, 0x19C
    W32(c.esp + 0x1Cu, c.edi);  // 00495F32 mov [esp+0x1C], edi
    W32(c.esp + 0x14u, c.ebx);  // 00495F36 mov [esp+0x14], ebx
    CallAt(c, 0x004641E0, 0x00495F3F);  // 00495F3A call 0x004641E0
    c.ecx = c.esp + 0x18u;  // 00495F3F lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00495F43 push ecx
    c.esi = c.eax;  // 00495F44 mov esi, eax
    c.edx = c.esp + 0x14u;  // 00495F46 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00495F4A push edx
    c.ecx = c.esi;  // 00495F4B mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00495F52);  // 00495F4D call 0x0045E6D0
    c.eax = R32(c.esp + 0x10u);  // 00495F52 mov eax, [esp+0x10]
    c.ecx = R32(c.esi + 0x8u);  // 00495F56 mov ecx, [esi+0x08]
    c.ebp = 0u;  // 00495F59 xor ebp, ebp
    if (c.eax == c.ecx) {  // 00495F5D jnz 0x00495F7A
        c.eax = c.esp + 0x18u;  // 00495F5F lea eax, [esp+0x18]
        Push(c, c.eax);  // 00495F63 push eax
        c.ecx = c.esp + 0x14u;  // 00495F64 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00495F68 push ecx
        c.ecx = c.esi;  // 00495F69 mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 00495F6B mov [esp+0x20], edi
        W32(c.esp + 0x24u, c.ebp);  // 00495F6F mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00495F78);  // 00495F73 call 0x004608A0
        c.eax = R32(c.eax);  // 00495F78 mov eax, [eax]
    }
    c.edx = R32(0x8C69D0u);  // 00495F7A mov edx, [0x008C69D0]
    W32(c.eax + 0xCu, c.edx);  // 00495F80 mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 00495F83 mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 00495F89 lea eax, [esp+0x18]
    c.edi = 0xB18C7645u;  // 00495F8D mov edi, 0xB18C7645
    Push(c, c.eax);  // 00495F92 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00495F93 add ecx, 0x19C
    W32(c.esp + 0x14u, c.edi);  // 00495F99 mov [esp+0x14], edi
    W32(c.esp + 0x1Cu, c.ebx);  // 00495F9D mov [esp+0x1C], ebx
    CallAt(c, 0x004641E0, 0x00495FA6);  // 00495FA1 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00495FA6 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00495FAA push ecx
    c.esi = c.eax;  // 00495FAB mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00495FAD lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00495FB1 push edx
    c.ecx = c.esi;  // 00495FB2 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00495FB9);  // 00495FB4 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00495FB9 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00495FC0 jnz 0x00495FDD
        c.eax = c.esp + 0x18u;  // 00495FC2 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00495FC6 push eax
        c.ecx = c.esp + 0x14u;  // 00495FC7 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00495FCB push ecx
        c.ecx = c.esi;  // 00495FCC mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 00495FCE mov [esp+0x20], edi
        W32(c.esp + 0x24u, c.ebp);  // 00495FD2 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00495FDB);  // 00495FD6 call 0x004608A0
        c.eax = R32(c.eax);  // 00495FDB mov eax, [eax]
    }
    c.edx = R32(0x8C69B8u);  // 00495FDD mov edx, [0x008C69B8]
    W32(c.eax + 0xCu, c.edx);  // 00495FE3 mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 00495FE6 mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 00495FEC lea eax, [esp+0x18]
    c.edi = 0x9C58F8DAu;  // 00495FF0 mov edi, 0x9C58F8DA
    Push(c, c.eax);  // 00495FF5 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00495FF6 add ecx, 0x19C
    W32(c.esp + 0x14u, c.edi);  // 00495FFC mov [esp+0x14], edi
    W32(c.esp + 0x1Cu, c.ebx);  // 00496000 mov [esp+0x1C], ebx
    CallAt(c, 0x004641E0, 0x00496009);  // 00496004 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00496009 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0049600D push ecx
    c.esi = c.eax;  // 0049600E mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00496010 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00496014 push edx
    c.ecx = c.esi;  // 00496015 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0049601C);  // 00496017 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0049601C mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00496023 jnz 0x00496040
        c.eax = c.esp + 0x18u;  // 00496025 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00496029 push eax
        c.ecx = c.esp + 0x14u;  // 0049602A lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0049602E push ecx
        c.ecx = c.esi;  // 0049602F mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 00496031 mov [esp+0x20], edi
        W32(c.esp + 0x24u, c.ebp);  // 00496035 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0049603E);  // 00496039 call 0x004608A0
        c.eax = R32(c.eax);  // 0049603E mov eax, [eax]
    }
    c.edx = R32(0x8C69C4u);  // 00496040 mov edx, [0x008C69C4]
    W32(c.eax + 0xCu, c.edx);  // 00496046 mov [eax+0x0C], edx
    c.ecx = R32(0x921D04u);  // 00496049 mov ecx, [0x00921D04]
    c.eax = c.esp + 0x18u;  // 0049604F lea eax, [esp+0x18]
    c.edi = 0x5BCA272Cu;  // 00496053 mov edi, 0x5BCA272C
    Push(c, c.eax);  // 00496058 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00496059 add ecx, 0x19C
    W32(c.esp + 0x14u, c.edi);  // 0049605F mov [esp+0x14], edi
    W32(c.esp + 0x1Cu, c.ebx);  // 00496063 mov [esp+0x1C], ebx
    CallAt(c, 0x004641E0, 0x0049606C);  // 00496067 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0049606C lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00496070 push ecx
    c.esi = c.eax;  // 00496071 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00496073 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00496077 push edx
    c.ecx = c.esi;  // 00496078 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0049607F);  // 0049607A call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0049607F mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00496086 jnz 0x004960B4
        c.eax = c.esp + 0x18u;  // 00496088 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0049608C push eax
        c.ecx = c.esp + 0x14u;  // 0049608D lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00496091 push ecx
        c.ecx = c.esi;  // 00496092 mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 00496094 mov [esp+0x20], edi
        W32(c.esp + 0x24u, c.ebp);  // 00496098 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004960A1);  // 0049609C call 0x004608A0
        c.eax = R32(c.eax);  // 004960A1 mov eax, [eax]
        c.edx = R32(0x8C69A0u);  // 004960A3 mov edx, [0x008C69A0]
        c.edi = Pop(c);  // 004960A9 pop edi
        c.esi = Pop(c);  // 004960AA pop esi
        c.ebp = Pop(c);  // 004960AB pop ebp
        W32(c.eax + 0xCu, c.edx);  // 004960AC mov [eax+0x0C], edx
        c.ebx = Pop(c);  // 004960AF pop ebx
        c.esp = c.esp + 0x10u;  // 004960B0 add esp, 0x10
        return Ret(c);  // 004960B3 ret
    }
    c.ecx = R32(0x8C69A0u);  // 004960B4 mov ecx, [0x008C69A0]
    c.edi = Pop(c);  // 004960BA pop edi
    c.esi = Pop(c);  // 004960BB pop esi
    c.ebp = Pop(c);  // 004960BC pop ebp
    W32(c.eax + 0xCu, c.ecx);  // 004960BD mov [eax+0x0C], ecx
    c.ebx = Pop(c);  // 004960C0 pop ebx
    c.esp = c.esp + 0x10u;  // 004960C1 add esp, 0x10
    return Ret(c);  // 004960C4 ret
}

// BroLvl_oran_RegisterKey496290 (00496290): one key of the level's map (HashMap_Index_PROLOGUE_4641E0) found or inserted (HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2)
void BroLvl_oran_RegisterKey496290(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 00496290 sub esp, 0x10
    c.ecx = R32(0x921D04u);  // 00496293 mov ecx, [0x00921D04]
    Push(c, c.esi);  // 00496299 push esi
    c.eax = c.esp + 0x4u;  // 0049629A lea eax, [esp+0x04]
    Push(c, c.eax);  // 0049629E push eax
    c.ecx = c.ecx + 0x19Cu;  // 0049629F add ecx, 0x19C
    W32(c.esp + 0x10u, 0x5BCA272Cu);  // 004962A5 mov dword ptr [esp+0x10], 0x5BCA272C
    W32(c.esp + 0x8u, 0x6833DF9u);  // 004962AD mov dword ptr [esp+0x08], 0x6833DF9
    CallAt(c, 0x004641E0, 0x004962BA);  // 004962B5 call 0x004641E0
    c.ecx = c.esp + 0xCu;  // 004962BA lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 004962BE push ecx
    c.esi = c.eax;  // 004962BF mov esi, eax
    c.edx = c.esp + 0x8u;  // 004962C1 lea edx, [esp+0x08]
    Push(c, c.edx);  // 004962C5 push edx
    c.ecx = c.esi;  // 004962C6 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004962CD);  // 004962C8 call 0x0045E6D0
    c.eax = R32(c.esp + 0x4u);  // 004962CD mov eax, [esp+0x04]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004962D4 jnz 0x00496307
        c.eax = c.esp + 0xCu;  // 004962D6 lea eax, [esp+0x0C]
        Push(c, c.eax);  // 004962DA push eax
        c.ecx = c.esp + 0x8u;  // 004962DB lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 004962DF push ecx
        c.ecx = c.esi;  // 004962E0 mov ecx, esi
        W32(c.esp + 0x14u, 0x5BCA272Cu);  // 004962E2 mov dword ptr [esp+0x14], 0x5BCA272C
        W32(c.esp + 0x18u, 0x0u);  // 004962EA mov dword ptr [esp+0x18], 0x00
        CallAt(c, 0x004608A0, 0x004962F7);  // 004962F2 call 0x004608A0
        c.eax = R32(c.eax);  // 004962F7 mov eax, [eax]
        c.edx = R32(0x8C69ACu);  // 004962F9 mov edx, [0x008C69AC]
        W32(c.eax + 0xCu, c.edx);  // 004962FF mov [eax+0x0C], edx
        c.esi = Pop(c);  // 00496302 pop esi
        c.esp = c.esp + 0x10u;  // 00496303 add esp, 0x10
        return Ret(c);  // 00496306 ret
    }
    c.ecx = R32(0x8C69ACu);  // 00496307 mov ecx, [0x008C69AC]
    W32(c.eax + 0xCu, c.ecx);  // 0049630D mov [eax+0x0C], ecx
    c.esi = Pop(c);  // 00496310 pop esi
    c.esp = c.esp + 0x10u;  // 00496311 add esp, 0x10
    return Ret(c);  // 00496314 ret
}

// BroLvl_oran_StartThreadOnSlotEntities (004A3050): for each entity of the argument's slot field array 0xE2A39A33 (ScrField_Slot_E2A39A33) a thread started with the argument (Scr_StartThread_ent_ent_PROLOGUE)
void BroLvl_oran_StartThreadOnSlotEntities(X86Context& c) {
    Push(c, c.ebx);  // 004A3050 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 004A3051 mov ebx, [esp+0x08]
    Push(c, c.esi);  // 004A3055 push esi
    Push(c, c.edi);  // 004A3056 push edi
    c.esi = 0u;  // 004A3057 xor esi, esi
    c.esp = c.esp;  // 004A3059 lea esp, [esp]
loc_004A3060:
    Push(c, c.ecx);  // 004A3060 push ecx
    c.eax = c.esp;  // 004A3061 mov eax, esp
    W32(c.eax, c.ebx);  // 004A3063 mov [eax], ebx
    CallAt(c, 0x00146C40, 0x004A306A);  // 004A3065 call 0x00146C40
    c.eax = R32(c.eax + 0x8u);  // 004A306A mov eax, [eax+0x08]
    c.ecx = 0u;  // 004A306D xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 004A306F add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 004A3074 setl cl
    c.eax = c.ecx;  // 004A3077 mov eax, ecx
    if (c.eax != 0) {  // 004A307B jz 0x004A30C5
        Push(c, c.ecx);  // 004A307D push ecx
        c.eax = c.esp;  // 004A307E mov eax, esp
        W32(c.eax, c.ebx);  // 004A3080 mov [eax], ebx
        CallAt(c, 0x00146C40, 0x004A3087);  // 004A3082 call 0x00146C40
        c.edi = c.eax;  // 004A3087 mov edi, eax
        c.eax = R32(c.edi + 0x8u);  // 004A3089 mov eax, [edi+0x08]
        c.esp = c.esp + 0x4u;  // 004A308C add esp, 0x04
        if (c.esi >= c.eax) {  // 004A3091 jb 0x004A30A2
            c.eax = c.esi + 0x1u;  // 004A3093 lea eax, [esi+0x01]
            c.ecx = c.eax + 0x3u;  // 004A3096 lea ecx, [eax+0x03]
            Push(c, c.ecx);  // 004A3099 push ecx
            Push(c, c.eax);  // 004A309A push eax
            c.ecx = c.edi;  // 004A309B mov ecx, edi
            CallAt(c, 0x00015A90, 0x004A30A2);  // 004A309D call 0x00015A90
        }
        c.edx = R32(c.edi);  // 004A30A2 mov edx, [edi]
        c.eax = c.edx + c.esi * 4;  // 004A30A4 lea eax, [edx+esi*4]
        Push(c, c.eax);  // 004A30A7 push eax
        Push(c, c.ecx);  // 004A30A8 push ecx
        c.eax = c.esp;  // 004A30A9 mov eax, esp
        Push(c, 0x49D730u);  // 004A30AB push 0x49D730
        Push(c, 0x0u);  // 004A30B0 push 0x00
        Push(c, 0x0u);  // 004A30B2 push 0x00
        Push(c, 0x0u);  // 004A30B4 push 0x00
        Push(c, 0x0u);  // 004A30B6 push 0x00
        W32(c.eax, c.ebx);  // 004A30B8 mov [eax], ebx
        CallAt(c, 0x0045A6D0, 0x004A30BF);  // 004A30BA call 0x0045A6D0
        c.esp = c.esp + 0x1Cu;  // 004A30BF add esp, 0x1C
        c.esi = c.esi + 1u;  // 004A30C2 inc esi
        goto loc_004A3060;  // 004A30C3 jmp 0x004A3060
    }
    c.edi = Pop(c);  // 004A30C5 pop edi
    c.esi = Pop(c);  // 004A30C6 pop esi
    c.ebx = Pop(c);  // 004A30C7 pop ebx
    return Ret(c);  // 004A30C8 ret
}

// BroLvl_oran_CheckpointControlTower_Tail (004A92CD): the tail of BroLvl_oran_CheckpointControlTower: each entity of its array deleted (0x922540), the script interface's 0x922A14 (0.8), 0x922A18 (0.6), 0x922A1C (1.0) and 0x922A20 (6) set, 0x9221A4 on the level object with 0xCE41EFA8, the array freed
void BroLvl_oran_CheckpointControlTower_Tail(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = c.ecx;  // 004A92CD lea ecx, [ecx]
loc_004A92D0:
    if (c.esi < c.ecx) {  // 004A92D2 jnb 0x004A92DD
        c.eax = R32(c.esp + 0x20u);  // 004A92D4 mov eax, [esp+0x20]
        c.eax = c.eax + c.esi * 4;  // 004A92D8 lea eax, [eax+esi*4]
        goto loc_004A92F5;  // 004A92DB jmp 0x004A92F5
    }
    c.eax = c.esi + 0x1u;  // 004A92DD lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 004A92E0 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 004A92E3 push ecx
    Push(c, c.eax);  // 004A92E4 push eax
    c.ecx = c.esp + 0x28u;  // 004A92E5 lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x004A92EE);  // 004A92E9 call 0x00015A90
    c.edx = R32(c.esp + 0x20u);  // 004A92EE mov edx, [esp+0x20]
    c.eax = c.edx + c.esi * 4;  // 004A92F2 lea eax, [edx+esi*4]
loc_004A92F5:
    c.eax = R32(c.eax);  // 004A92F5 mov eax, [eax]
    Push(c, c.eax);  // 004A92F7 push eax
    CallAt(c, R32(0x922540u), 0x004A92FE);  // 004A92F8 call [0x00922540]
    c.ecx = R32(c.esp + 0x2Cu);  // 004A92FE mov ecx, [esp+0x2C]
    c.esp = c.esp + 0x4u;  // 004A9302 add esp, 0x04
    c.esi = c.esi + 1u;  // 004A9305 inc esi
    c.eax = 0u;  // 004A9306 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 004A930A setl al
    if (c.eax != c.edi) goto loc_004A92D0;  // 004A930F jnz 0x004A92D0
    Push(c, 0x3F4CCCCDu);  // 004A9311 push 0x3F4CCCCD
    CallAt(c, R32(0x922A14u), 0x004A931C);  // 004A9316 call [0x00922A14]
    Push(c, 0x3F19999Au);  // 004A931C push 0x3F19999A
    CallAt(c, R32(0x922A18u), 0x004A9327);  // 004A9321 call [0x00922A18]
    Push(c, 0x3F800000u);  // 004A9327 push 0x3F800000
    CallAt(c, R32(0x922A1Cu), 0x004A9332);  // 004A932C call [0x00922A1C]
    Push(c, 0x6u);  // 004A9332 push 0x06
    CallAt(c, R32(0x922A20u), 0x004A933A);  // 004A9334 call [0x00922A20]
    c.eax = R32(0x921D04u);  // 004A933A mov eax, [0x00921D04]
    c.esp = c.esp + 0x10u;  // 004A933F add esp, 0x10
    if (c.eax != c.edi) {  // 004A9344 jz 0x004A934B
        c.eax = c.eax + 0x4u;  // 004A9346 add eax, 0x04
        goto loc_004A934D;  // 004A9349 jmp 0x004A934D
    }
    c.eax = 0u;  // 004A934B xor eax, eax
loc_004A934D:
    c.eax = R32(c.eax);  // 004A934D mov eax, [eax]
    Push(c, 0xCE41EFA8u);  // 004A934F push 0xCE41EFA8
    Push(c, c.eax);  // 004A9354 push eax
    CallAt(c, R32(0x9221A4u), 0x004A935B);  // 004A9355 call [0x009221A4]
    c.eax = R32(c.esp + 0x28u);  // 004A935B mov eax, [esp+0x28]
    c.esp = c.esp + 0x8u;  // 004A935F add esp, 0x08
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x40u, c.ebp);  // 004A9364 mov [esp+0x40], ebp
    if (ua != ub) {  // 004A9368 jz 0x004A9373
        Push(c, c.eax);  // 004A936A push eax
        CallAt(c, 0x002F5E10, 0x004A9370);  // 004A936B call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004A9370 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x38u);  // 004A9373 mov ecx, [esp+0x38]
    c.edi = Pop(c);  // 004A9377 pop edi
    c.esi = Pop(c);  // 004A9378 pop esi
    c.ebp = Pop(c);  // 004A9379 pop ebp
    W32(c.fs_base, c.ecx);  // 004A937A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004A9381 pop ebx
    c.esp = c.esp + 0x34u;  // 004A9382 add esp, 0x34
    return Ret(c);  // 004A9385 ret
}

// LevelScript_oran_Main (004AF640): the oran level script's main: the level object allocated and built (FUN_004b3950), the anim wad built (anim_wad_Anim_Ctor_PROLOGUE), 0x9229EC and 0x9229F0 set and the InternalMain thread started (0x922928, 0x92216C)
void LevelScript_oran_Main(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 004AF640 push 0xFFFFFFFF
    Push(c, 0x34309Cu);  // 004AF642 push 0x34309C
    c.eax = R32(c.fs_base);  // 004AF647 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004AF64D push eax
    W32(c.fs_base, c.esp);  // 004AF64E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004AF655 push ecx
    Push(c, 0x4u);  // 004AF656 push 0x04
    Push(c, 0x9E8u);  // 004AF658 push 0x9E8
    CallAt(c, 0x002FB3D0, 0x004AF662);  // 004AF65D call 0x002FB3D0
    c.esp = c.esp + 0x8u;  // 004AF662 add esp, 0x08
    W32(c.esp, c.eax);  // 004AF665 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 004AF66A mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 004AF672 jz 0x004AF67D
        c.ecx = c.eax;  // 004AF674 mov ecx, eax
        CallAt(c, 0x004B3950, 0x004AF67B);  // 004AF676 call 0x004B3950
        goto loc_004AF67F;  // 004AF67B jmp 0x004AF67F
    }
    c.eax = 0u;  // 004AF67D xor eax, eax
loc_004AF67F:
    Push(c, c.esi);  // 004AF67F push esi
    Push(c, 0x4u);  // 004AF680 push 0x04
    Push(c, 0x19Cu);  // 004AF682 push 0x19C
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 004AF687 mov dword ptr [esp+0x18], 0xFFFFFFFF
    W32(0x921D0Cu, c.eax);  // 004AF68F mov [0x00921D0C], eax
    W32(0x921D04u, c.eax);  // 004AF694 mov [0x00921D04], eax
    W32(0x922EF8u, c.eax);  // 004AF699 mov [0x00922EF8], eax
    W32(0x922EE0u, c.eax);  // 004AF69E mov [0x00922EE0], eax
    CallAt(c, 0x002FB3D0, 0x004AF6A8);  // 004AF6A3 call 0x002FB3D0
    c.esi = c.eax;  // 004AF6A8 mov esi, eax
    c.esp = c.esp + 0x8u;  // 004AF6AA add esp, 0x08
    W32(c.esp + 0x4u, c.esi);  // 004AF6AD mov [esp+0x04], esi
    ua = c.esi;
    W32(c.esp + 0x10u, 0x1u);  // 004AF6B3 mov dword ptr [esp+0x10], 0x01
    if (ua != 0) {  // 004AF6BB jz 0x004AF6CE
        c.ecx = c.esi;  // 004AF6BD mov ecx, esi
        CallAt(c, 0x0045D710, 0x004AF6C4);  // 004AF6BF call 0x0045D710
        W32(c.esi, 0x7FAB14u);  // 004AF6C4 mov dword ptr [esi], 0x7FAB14
        c.eax = c.esi;  // 004AF6CA mov eax, esi
        goto loc_004AF6D0;  // 004AF6CC jmp 0x004AF6D0
    }
    c.eax = 0u;  // 004AF6CE xor eax, eax
loc_004AF6D0:
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 004AF6D0 mov dword ptr [esp+0x10], 0xFFFFFFFF
    W32(0x921D10u, c.eax);  // 004AF6D8 mov [0x00921D10], eax
    W32(0x921D08u, c.eax);  // 004AF6DD mov [0x00921D08], eax
    W32(0x922EFCu, c.eax);  // 004AF6E2 mov [0x00922EFC], eax
    W32(0x922EE4u, c.eax);  // 004AF6E7 mov [0x00922EE4], eax
    CallAt(c, R32(0x9229ECu), 0x004AF6F2);  // 004AF6EC call [0x009229EC]
    c.ecx = R32(0x921D0Cu);  // 004AF6F2 mov ecx, [0x00921D0C]
    W32(c.ecx + 0x4u, c.eax);  // 004AF6F8 mov [ecx+0x04], eax
    CallAt(c, R32(0x9229F0u), 0x004AF701);  // 004AF6FB call [0x009229F0]
    Push(c, 0xCu);  // 004AF701 push 0x0C
    W32(0x922EECu, c.eax);  // 004AF703 mov [0x00922EEC], eax
    W32(0x9236DCu, c.eax);  // 004AF708 mov [0x009236DC], eax
    W32(0x921D1Cu, c.eax);  // 004AF70D mov [0x00921D1C], eax
    CallAt(c, R32(0x922928u), 0x004AF718);  // 004AF712 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004AF718 add esp, 0x04
    ua = c.eax;
    c.esi = Pop(c);  // 004AF71D pop esi
    if (ua == 0) goto loc_004AF745;  // 004AF71E jz 0x004AF745
    c.ecx = R32(0x921D0Cu);  // 004AF720 mov ecx, [0x00921D0C]
    if (c.ecx != 0) {  // 004AF728 jz 0x004AF72F
        c.ecx = c.ecx + 0x4u;  // 004AF72A add ecx, 0x04
        goto loc_004AF731;  // 004AF72D jmp 0x004AF731
    }
    c.ecx = 0u;  // 004AF72F xor ecx, ecx
loc_004AF731:
    W32(c.eax, 0x7F5BA0u);  // 004AF731 mov dword ptr [eax], 0x7F5BA0
    W32(c.eax + 0x4u, 0x4AF630u);  // 004AF737 mov dword ptr [eax+0x04], 0x4AF630
    c.edx = R32(c.ecx);  // 004AF73E mov edx, [ecx]
    W32(c.eax + 0x8u, c.edx);  // 004AF740 mov [eax+0x08], edx
    goto loc_004AF747;  // 004AF743 jmp 0x004AF747
loc_004AF745:
    c.eax = 0u;  // 004AF745 xor eax, eax
loc_004AF747:
    c.ecx = R32(0x921D0Cu);  // 004AF747 mov ecx, [0x00921D0C]
    c.ecx = R32(c.ecx + 0x4u);  // 004AF74D mov ecx, [ecx+0x04]
    Push(c, 0x1u);  // 004AF750 push 0x01
    Push(c, c.eax);  // 004AF752 push eax
    Push(c, c.ecx);  // 004AF753 push ecx
    Push(c, 0x7F8B1Cu);  // 004AF754 push 0x7F8B1C
    Push(c, 0x0u);  // 004AF759 push 0x00
    Push(c, 0x7F8B0Cu);  // 004AF75B push 0x7F8B0C
    CallAt(c, R32(0x92216Cu), 0x004AF766);  // 004AF760 call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 004AF766 mov ecx, [esp+0x1C]
    W32(0x9229D8u, c.eax);  // 004AF76A mov [0x009229D8], eax
    W32(c.fs_base, c.ecx);  // 004AF76F mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 004AF776 add esp, 0x28
    return Ret(c);  // 004AF779 ret
}

// BroLvl_oran_NewEntries36 (004B0410): (n) a block of n 36-byte entries allocated (Scr_Alloc) and each built: its floats from the default at 0x922EB8, words 0 and a string (ScriptString_FromRep); in an SEH frame; ret 4
void BroLvl_oran_NewEntries36(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 004B0410 push 0xFFFFFFFF
    Push(c, 0x343181u);  // 004B0412 push 0x343181
    c.eax = R32(c.fs_base);  // 004B0417 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004B041D push eax
    W32(c.fs_base, c.esp);  // 004B041E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004B0425 push ecx
    c.eax = R32(c.esp + 0x14u);  // 004B0426 mov eax, [esp+0x14]
    Push(c, c.ebx);  // 004B042A push ebx
    Push(c, c.esi);  // 004B042B push esi
    Push(c, c.edi);  // 004B042C push edi
    c.edi = c.eax + c.eax * 8;  // 004B042D lea edi, [eax+eax*8]
    c.edi = c.edi << 2u;  // 004B0430 shl edi, 0x02
    Push(c, 0x4u);  // 004B0433 push 0x04
    Push(c, c.edi);  // 004B0435 push edi
    CallAt(c, 0x002FB3D0, 0x004B043B);  // 004B0436 call 0x002FB3D0
    c.ebx = c.eax;  // 004B043B mov ebx, eax
    c.edi = c.edi + c.ebx;  // 004B043D add edi, ebx
    c.esp = c.esp + 0x8u;  // 004B043F add esp, 0x08
    ua = c.ebx; ub = c.edi;
    c.esi = c.ebx;  // 004B0444 mov esi, ebx
    W32(c.esp + 0x20u, c.esi);  // 004B0446 mov [esp+0x20], esi
    if (ua == ub) goto loc_004B04CB;  // 004B044A jz 0x004B04CB
    c.esp = c.esp;  // 004B044C lea esp, [esp]
loc_004B0450:
    W32(c.esp + 0xCu, c.esi);  // 004B0450 mov [esp+0x0C], esi
    c.eax = 0u;  // 004B0454 xor eax, eax
    ua = c.esi; ub = c.eax;
    W32(c.esp + 0x18u, c.eax);  // 004B0458 mov [esp+0x18], eax
    if (ua != ub) {  // 004B045C jz 0x004B04B8
        LoadSS(c, 0, R32(0x922EB8u));  // 004B045E movss xmm0, dword ptr [0x00922EB8]
        W32(c.esi + 0x4u, c.xmm[0].u[0]);  // 004B0466 movss [esi+0x04], xmm0
        LoadSS(c, 0, R32(0x922EB8u));  // 004B046B movss xmm0, dword ptr [0x00922EB8]
        W32(c.esi + 0x8u, c.xmm[0].u[0]);  // 004B0473 movss [esi+0x08], xmm0
        LoadSS(c, 0, R32(0x922EB8u));  // 004B0478 movss xmm0, dword ptr [0x00922EB8]
        W32(c.esi + 0xCu, c.xmm[0].u[0]);  // 004B0480 movss [esi+0x0C], xmm0
        W32(c.esi + 0x10u, c.eax);  // 004B0485 mov [esi+0x10], eax
        LoadSS(c, 0, R32(0x922EB8u));  // 004B0488 movss xmm0, dword ptr [0x00922EB8]
        W32(c.esi + 0x14u, c.xmm[0].u[0]);  // 004B0490 movss [esi+0x14], xmm0
        LoadSS(c, 0, R32(0x922EB8u));  // 004B0495 movss xmm0, dword ptr [0x00922EB8]
        W32(c.esi + 0x18u, c.xmm[0].u[0]);  // 004B049D movss [esi+0x18], xmm0
        LoadSS(c, 0, R32(0x922EB8u));  // 004B04A2 movss xmm0, dword ptr [0x00922EB8]
        Push(c, c.eax);  // 004B04AA push eax
        c.ecx = c.esi + 0x20u;  // 004B04AB lea ecx, [esi+0x20]
        W32(c.esi + 0x1Cu, c.xmm[0].u[0]);  // 004B04AE movss [esi+0x1C], xmm0
        CallAt(c, 0x0011D5D0, 0x004B04B8);  // 004B04B3 call 0x0011D5D0
    }
    c.esi = c.esi + 0x24u;  // 004B04B8 add esi, 0x24
    ua = c.esi; ub = c.edi;
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 004B04BD mov dword ptr [esp+0x18], 0xFFFFFFFF
    W32(c.esp + 0x20u, c.esi);  // 004B04C5 mov [esp+0x20], esi
    if (ua != ub) goto loc_004B0450;  // 004B04C9 jnz 0x004B0450
loc_004B04CB:
    c.ecx = R32(c.esp + 0x10u);  // 004B04CB mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 004B04CF pop edi
    c.esi = Pop(c);  // 004B04D0 pop esi
    c.eax = c.ebx;  // 004B04D1 mov eax, ebx
    c.ebx = Pop(c);  // 004B04D3 pop ebx
    W32(c.fs_base, c.ecx);  // 004B04D4 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 004B04DB add esp, 0x10
    return Ret(c, 0x4);  // 004B04DE ret 0x04
}

// BroLvl_oran_ReserveEntries16 (004B0F70): (ecx array of 16-byte entries, n, capacity) the count set to n with new entries {-1, the byte at 0x922ED0, 0, 0}, the block regrown (Entries16_New_ORAN) when n passes the capacity; ret 8
void BroLvl_oran_ReserveEntries16(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 004B0F70 push ebp
    c.ebp = R32(c.esp + 0x8u);  // 004B0F71 mov ebp, [esp+0x08]
    Push(c, c.esi);  // 004B0F75 push esi
    c.esi = c.ecx;  // 004B0F76 mov esi, ecx
    ua = c.ebp; ub = R32(c.esi + 0x4u);
    Push(c, c.edi);  // 004B0F7B push edi
    if (ua > ub) goto loc_004B0FCA;  // 004B0F7C jnbe 0x004B0FCA
    c.eax = R32(c.esi + 0x8u);  // 004B0F7E mov eax, [esi+0x08]
    if (c.ebp <= c.eax) goto loc_004B102C;  // 004B0F83 jbe 0x004B102C
    c.edx = R32(c.esi);  // 004B0F89 mov edx, [esi]
    c.ecx = c.ebp;  // 004B0F8B mov ecx, ebp
    c.eax = c.eax << 4u;  // 004B0F8D shl eax, 0x04
    c.ecx = c.ecx << 4u;  // 004B0F90 shl ecx, 0x04
    c.eax = c.eax + c.edx;  // 004B0F93 add eax, edx
    c.ecx = c.ecx + c.edx;  // 004B0F95 add ecx, edx
    if (c.eax == c.ecx) goto loc_004B102C;  // 004B0F99 jz 0x004B102C
    c.edi = 0u;  // 004B0F9F xor edi, edi
loc_004B0FA1:
    if (c.eax != c.edi) {  // 004B0FA3 jz 0x004B0FBA
        W32(c.eax, 0xFFFFFFFFu);  // 004B0FA5 mov dword ptr [eax], 0xFFFFFFFF
        SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 004B0FAB mov dl, byte ptr [0x00922ED0]
        W8(c.eax + 0x4u, uint8_t((c.edx & 0xFF)));  // 004B0FB1 mov byte ptr [eax+0x04], dl
        W32(c.eax + 0x8u, c.edi);  // 004B0FB4 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.edi);  // 004B0FB7 mov [eax+0x0C], edi
    }
    c.eax = c.eax + 0x10u;  // 004B0FBA add eax, 0x10
    if (c.eax != c.ecx) goto loc_004B0FA1;  // 004B0FBF jnz 0x004B0FA1
    c.edi = Pop(c);  // 004B0FC1 pop edi
    W32(c.esi + 0x8u, c.ebp);  // 004B0FC2 mov [esi+0x08], ebp
    c.esi = Pop(c);  // 004B0FC5 pop esi
    c.ebp = Pop(c);  // 004B0FC6 pop ebp
    return Ret(c, 0x8);  // 004B0FC7 ret 0x08
loc_004B0FCA:
    c.eax = R32(c.esp + 0x14u);  // 004B0FCA mov eax, [esp+0x14]
    Push(c, c.eax);  // 004B0FCE push eax
    c.ecx = c.esi;  // 004B0FCF mov ecx, esi
    CallAt(c, 0x004B03C0, 0x004B0FD6);  // 004B0FD1 call 0x004B03C0
    c.edi = c.eax;  // 004B0FD6 mov edi, eax
    c.edx = 0u;  // 004B0FD8 xor edx, edx
    c.eax = 0u;  // 004B0FDA xor eax, eax
    Push(c, c.ebx);  // 004B0FDC push ebx
    c.ecx = c.ecx;  // 004B0FDD lea ecx, [ecx]
loc_004B0FE0:
    c.ecx = R32(c.esi + 0x8u);  // 004B0FE0 mov ecx, [esi+0x08]
    if (c.ecx >= c.ebp) c.ecx = c.ebp;  // 004B0FE5 cmovnb ecx, ebp (flags of 004B0FE3 cmp ecx, ebp)
    if (c.edx < c.ecx) {  // 004B0FEA jnb 0x004B1013
        c.ecx = R32(c.esi);  // 004B0FEC mov ecx, [esi]
        c.ecx = c.ecx + c.eax;  // 004B0FEE add ecx, eax
        c.ebp = R32(c.ecx);  // 004B0FF0 mov ebp, [ecx]
        c.ebx = c.eax + c.edi * 1;  // 004B0FF2 lea ebx, [eax+edi*1]
        W32(c.ebx, c.ebp);  // 004B0FF5 mov [ebx], ebp
        c.ebp = R32(c.ecx + 0x4u);  // 004B0FF7 mov ebp, [ecx+0x04]
        W32(c.ebx + 0x4u, c.ebp);  // 004B0FFA mov [ebx+0x04], ebp
        c.ebp = R32(c.ecx + 0x8u);  // 004B0FFD mov ebp, [ecx+0x08]
        W32(c.ebx + 0x8u, c.ebp);  // 004B1000 mov [ebx+0x08], ebp
        c.ecx = R32(c.ecx + 0xCu);  // 004B1003 mov ecx, [ecx+0x0C]
        c.ebp = R32(c.esp + 0x14u);  // 004B1006 mov ebp, [esp+0x14]
        c.edx = c.edx + 1u;  // 004B100A inc edx
        W32(c.ebx + 0xCu, c.ecx);  // 004B100B mov [ebx+0x0C], ecx
        c.eax = c.eax + 0x10u;  // 004B100E add eax, 0x10
        goto loc_004B0FE0;  // 004B1011 jmp 0x004B0FE0
    }
    c.eax = R32(c.esi);  // 004B1013 mov eax, [esi]
    ua = c.eax;
    c.ebx = Pop(c);  // 004B1017 pop ebx
    if (ua != 0) {  // 004B1018 jz 0x004B1023
        Push(c, c.eax);  // 004B101A push eax
        CallAt(c, 0x002F5E10, 0x004B1020);  // 004B101B call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004B1020 add esp, 0x04
    }
    c.edx = R32(c.esp + 0x14u);  // 004B1023 mov edx, [esp+0x14]
    W32(c.esi, c.edi);  // 004B1027 mov [esi], edi
    W32(c.esi + 0x4u, c.edx);  // 004B1029 mov [esi+0x04], edx
loc_004B102C:
    c.edi = Pop(c);  // 004B102C pop edi
    W32(c.esi + 0x8u, c.ebp);  // 004B102D mov [esi+0x08], ebp
    c.esi = Pop(c);  // 004B1030 pop esi
    c.ebp = Pop(c);  // 004B1031 pop ebp
    return Ret(c, 0x8);  // 004B1032 ret 0x08
}

// BroLvl_oran_ReserveEntries36 (004B1040): (ecx array of 36-byte entries, n, capacity) the count set to n with new entries (floats from 0x922EB8, words 0, a string), the block regrown (BroLvl_oran_NewEntries36, ScriptString_Assign) when n passes the capacity; in an SEH frame; ret 8
void BroLvl_oran_ReserveEntries36(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 004B1040 push 0xFFFFFFFF
    c.eax = R32(c.fs_base);  // 004B1042 mov eax, fs:[0x00000000]
    Push(c, 0x3431C1u);  // 004B1048 push 0x3431C1
    Push(c, c.eax);  // 004B104D push eax
    W32(c.fs_base, c.esp);  // 004B104E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 004B1055 sub esp, 0x08
    Push(c, c.ebx);  // 004B1058 push ebx
    Push(c, c.ebp);  // 004B1059 push ebp
    c.ebp = R32(c.esp + 0x20u);  // 004B105A mov ebp, [esp+0x20]
    Push(c, c.esi);  // 004B105E push esi
    Push(c, c.edi);  // 004B105F push edi
    c.edi = c.ecx;  // 004B1060 mov edi, ecx
    if (c.ebp > R32(c.edi + 0x4u)) goto loc_004B1144;  // 004B1065 jnbe 0x004B1144
    c.eax = R32(c.edi + 0x8u);  // 004B106B mov eax, [edi+0x08]
    if (c.ebp <= c.eax) goto loc_004B1111;  // 004B1070 jbe 0x004B1111
    c.ecx = R32(c.edi);  // 004B1076 mov ecx, [edi]
    c.eax = c.eax + c.eax * 8;  // 004B1078 lea eax, [eax+eax*8]
    c.edx = c.ebp + c.ebp * 8;  // 004B107B lea edx, [ebp+ebp*8]
    c.esi = c.ecx + c.eax * 4;  // 004B107F lea esi, [ecx+eax*4]
    c.ebx = c.ecx + c.edx * 4;  // 004B1082 lea ebx, [ecx+edx*4]
    ua = c.esi; ub = c.ebx;
    W32(c.esp + 0x28u, c.esi);  // 004B1087 mov [esp+0x28], esi
    if (ua == ub) goto loc_004B120C;  // 004B108B jz 0x004B120C
loc_004B1091:
    W32(c.esp + 0x2Cu, c.esi);  // 004B1091 mov [esp+0x2C], esi
    c.eax = 0u;  // 004B1095 xor eax, eax
    ua = c.esi; ub = c.eax;
    W32(c.esp + 0x20u, c.eax);  // 004B1099 mov [esp+0x20], eax
    if (ua != ub) {  // 004B109D jz 0x004B10F9
        LoadSS(c, 0, R32(0x922EB8u));  // 004B109F movss xmm0, dword ptr [0x00922EB8]
        W32(c.esi + 0x4u, c.xmm[0].u[0]);  // 004B10A7 movss [esi+0x04], xmm0
        LoadSS(c, 0, R32(0x922EB8u));  // 004B10AC movss xmm0, dword ptr [0x00922EB8]
        W32(c.esi + 0x8u, c.xmm[0].u[0]);  // 004B10B4 movss [esi+0x08], xmm0
        LoadSS(c, 0, R32(0x922EB8u));  // 004B10B9 movss xmm0, dword ptr [0x00922EB8]
        W32(c.esi + 0xCu, c.xmm[0].u[0]);  // 004B10C1 movss [esi+0x0C], xmm0
        W32(c.esi + 0x10u, c.eax);  // 004B10C6 mov [esi+0x10], eax
        LoadSS(c, 0, R32(0x922EB8u));  // 004B10C9 movss xmm0, dword ptr [0x00922EB8]
        W32(c.esi + 0x14u, c.xmm[0].u[0]);  // 004B10D1 movss [esi+0x14], xmm0
        LoadSS(c, 0, R32(0x922EB8u));  // 004B10D6 movss xmm0, dword ptr [0x00922EB8]
        W32(c.esi + 0x18u, c.xmm[0].u[0]);  // 004B10DE movss [esi+0x18], xmm0
        LoadSS(c, 0, R32(0x922EB8u));  // 004B10E3 movss xmm0, dword ptr [0x00922EB8]
        Push(c, c.eax);  // 004B10EB push eax
        c.ecx = c.esi + 0x20u;  // 004B10EC lea ecx, [esi+0x20]
        W32(c.esi + 0x1Cu, c.xmm[0].u[0]);  // 004B10EF movss [esi+0x1C], xmm0
        CallAt(c, 0x0011D5D0, 0x004B10F9);  // 004B10F4 call 0x0011D5D0
    }
    c.esi = c.esi + 0x24u;  // 004B10F9 add esi, 0x24
    ua = c.esi; ub = c.ebx;
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 004B10FE mov dword ptr [esp+0x20], 0xFFFFFFFF
    W32(c.esp + 0x28u, c.esi);  // 004B1106 mov [esp+0x28], esi
    if (ua != ub) goto loc_004B1091;  // 004B110A jnz 0x004B1091
    goto loc_004B120C;  // 004B110C jmp 0x004B120C
loc_004B1111:
    if (c.ebp >= c.eax) goto loc_004B120C;  // 004B1111 jnb 0x004B120C (reached only from 004B1070 jbe 0x004B1111 after cmp ebp, eax)
    c.ecx = R32(c.edi);  // 004B1117 mov ecx, [edi]
    c.edx = c.ebp + c.ebp * 8;  // 004B1119 lea edx, [ebp+ebp*8]
    c.eax = c.eax + c.eax * 8;  // 004B111D lea eax, [eax+eax*8]
    c.esi = c.ecx + c.edx * 4;  // 004B1120 lea esi, [ecx+edx*4]
    c.ebx = c.ecx + c.eax * 4;  // 004B1123 lea ebx, [ecx+eax*4]
    if (c.esi == c.ebx) goto loc_004B120C;  // 004B1128 jz 0x004B120C
    c.edi = c.edi;  // 004B112E mov edi, edi
loc_004B1130:
    c.ecx = c.esi + 0x20u;  // 004B1130 lea ecx, [esi+0x20]
    CallAt(c, 0x0011D640, 0x004B1138);  // 004B1133 call 0x0011D640
    c.esi = c.esi + 0x24u;  // 004B1138 add esi, 0x24
    if (c.esi != c.ebx) goto loc_004B1130;  // 004B113D jnz 0x004B1130
    goto loc_004B120C;  // 004B113F jmp 0x004B120C
loc_004B1144:
    c.ecx = R32(c.esp + 0x2Cu);  // 004B1144 mov ecx, [esp+0x2C]
    Push(c, c.ecx);  // 004B1148 push ecx
    c.ecx = c.edi;  // 004B1149 mov ecx, edi
    CallAt(c, 0x004B0410, 0x004B1150);  // 004B114B call 0x004B0410
    c.ebx = 0xFFFFFFF0u;  // 004B1150 mov ebx, 0xFFFFFFF0
    W32(c.esp + 0x14u, c.eax);  // 004B1155 mov [esp+0x14], eax
    W32(c.esp + 0x10u, 0x0u);  // 004B1159 mov dword ptr [esp+0x10], 0x00
    c.esi = c.eax + 0x10u;  // 004B1161 lea esi, [eax+0x10]
    c.ebx = c.ebx - c.eax;  // 004B1164 sub ebx, eax
loc_004B1166:
    c.eax = R32(c.edi + 0x8u);  // 004B1166 mov eax, [edi+0x08]
    c.ecx = R32(c.esp + 0x10u);  // 004B1169 mov ecx, [esp+0x10]
    if (c.eax >= c.ebp) c.eax = c.ebp;  // 004B116F cmovnb eax, ebp (flags of 004B116D cmp eax, ebp)
    if (c.ecx < c.eax) {  // 004B1174 jnb 0x004B11D2
        c.ebp = R32(c.edi);  // 004B1176 mov ebp, [edi]
        c.eax = c.ebx + c.esi * 1;  // 004B1178 lea eax, [ebx+esi*1]
        c.edx = R32(c.eax + c.ebp * 1);  // 004B117B mov edx, [eax+ebp*1]
        c.eax = c.eax + c.ebp;  // 004B117E add eax, ebp
        W32(c.esi - 0x10u, c.edx);  // 004B1180 mov [esi-0x10], edx
        c.ecx = c.eax + 0x4u;  // 004B1183 lea ecx, [eax+0x04]
        c.ebp = R32(c.ecx);  // 004B1186 mov ebp, [ecx]
        c.edx = c.esi - 0xCu;  // 004B1188 lea edx, [esi-0x0C]
        W32(c.edx, c.ebp);  // 004B118B mov [edx], ebp
        c.ebp = R32(c.ecx + 0x4u);  // 004B118D mov ebp, [ecx+0x04]
        W32(c.edx + 0x4u, c.ebp);  // 004B1190 mov [edx+0x04], ebp
        c.ecx = R32(c.ecx + 0x8u);  // 004B1193 mov ecx, [ecx+0x08]
        W32(c.edx + 0x8u, c.ecx);  // 004B1196 mov [edx+0x08], ecx
        c.edx = R32(c.eax + 0x10u);  // 004B1199 mov edx, [eax+0x10]
        W32(c.esi, c.edx);  // 004B119C mov [esi], edx
        c.ecx = c.eax + 0x14u;  // 004B119E lea ecx, [eax+0x14]
        c.ebp = R32(c.ecx);  // 004B11A1 mov ebp, [ecx]
        c.edx = c.esi + 0x4u;  // 004B11A3 lea edx, [esi+0x04]
        W32(c.edx, c.ebp);  // 004B11A6 mov [edx], ebp
        c.ebp = R32(c.ecx + 0x4u);  // 004B11A8 mov ebp, [ecx+0x04]
        W32(c.edx + 0x4u, c.ebp);  // 004B11AB mov [edx+0x04], ebp
        c.ecx = R32(c.ecx + 0x8u);  // 004B11AE mov ecx, [ecx+0x08]
        c.eax = c.eax + 0x20u;  // 004B11B1 add eax, 0x20
        W32(c.edx + 0x8u, c.ecx);  // 004B11B4 mov [edx+0x08], ecx
        Push(c, c.eax);  // 004B11B7 push eax
        c.ecx = c.esi + 0x10u;  // 004B11B8 lea ecx, [esi+0x10]
        CallAt(c, 0x0011D600, 0x004B11C0);  // 004B11BB call 0x0011D600
        c.ecx = R32(c.esp + 0x10u);  // 004B11C0 mov ecx, [esp+0x10]
        c.ebp = R32(c.esp + 0x28u);  // 004B11C4 mov ebp, [esp+0x28]
        c.ecx = c.ecx + 1u;  // 004B11C8 inc ecx
        W32(c.esp + 0x10u, c.ecx);  // 004B11C9 mov [esp+0x10], ecx
        c.esi = c.esi + 0x24u;  // 004B11CD add esi, 0x24
        goto loc_004B1166;  // 004B11D0 jmp 0x004B1166
    }
    c.esi = R32(c.edi);  // 004B11D2 mov esi, [edi]
    if (c.esi == 0) goto loc_004B11FF;  // 004B11D6 jz 0x004B11FF
    c.eax = R32(c.edi + 0x8u);  // 004B11D8 mov eax, [edi+0x08]
    c.edx = c.eax + c.eax * 8;  // 004B11DB lea edx, [eax+eax*8]
    c.ebx = c.esi + c.edx * 4;  // 004B11DE lea ebx, [esi+edx*4]
    if (c.esi == c.ebx) goto loc_004B11F4;  // 004B11E3 jz 0x004B11F4
loc_004B11E5:
    c.ecx = c.esi + 0x20u;  // 004B11E5 lea ecx, [esi+0x20]
    CallAt(c, 0x0011D640, 0x004B11ED);  // 004B11E8 call 0x0011D640
    c.esi = c.esi + 0x24u;  // 004B11ED add esi, 0x24
    if (c.esi != c.ebx) goto loc_004B11E5;  // 004B11F2 jnz 0x004B11E5
loc_004B11F4:
    c.eax = R32(c.edi);  // 004B11F4 mov eax, [edi]
    Push(c, c.eax);  // 004B11F6 push eax
    CallAt(c, 0x002F5E10, 0x004B11FC);  // 004B11F7 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 004B11FC add esp, 0x04
loc_004B11FF:
    c.ecx = R32(c.esp + 0x14u);  // 004B11FF mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x2Cu);  // 004B1203 mov edx, [esp+0x2C]
    W32(c.edi, c.ecx);  // 004B1207 mov [edi], ecx
    W32(c.edi + 0x4u, c.edx);  // 004B1209 mov [edi+0x04], edx
loc_004B120C:
    c.ecx = R32(c.esp + 0x18u);  // 004B120C mov ecx, [esp+0x18]
    W32(c.edi + 0x8u, c.ebp);  // 004B1210 mov [edi+0x08], ebp
    c.edi = Pop(c);  // 004B1213 pop edi
    c.esi = Pop(c);  // 004B1214 pop esi
    c.ebp = Pop(c);  // 004B1215 pop ebp
    c.ebx = Pop(c);  // 004B1216 pop ebx
    W32(c.fs_base, c.ecx);  // 004B1217 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 004B121E add esp, 0x14
    return Ret(c, 0x8);  // 004B1221 ret 0x08
}

// BroLvl_oran_ReservePairs (004B13E0): (ecx array of 8-byte pairs, n, capacity) the count set to n with new pairs {0, 0}, the block regrown (PtrPairs_NewZeroed1_ORAN, the old pairs copied) when n passes the capacity; ret 8
void BroLvl_oran_ReservePairs(X86Context& c) {
    Push(c, c.ebx);  // 004B13E0 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 004B13E1 mov ebx, [esp+0x08]
    Push(c, c.esi);  // 004B13E5 push esi
    c.esi = c.ecx;  // 004B13E6 mov esi, ecx
    if (c.ebx > R32(c.esi + 0x4u)) goto loc_004B141A;  // 004B13EB jnbe 0x004B141A
    c.eax = R32(c.esi + 0x8u);  // 004B13ED mov eax, [esi+0x08]
    if (c.ebx <= c.eax) goto loc_004B1465;  // 004B13F2 jbe 0x004B1465
    c.ecx = R32(c.esi);  // 004B13F4 mov ecx, [esi]
    c.eax = c.ecx + c.eax * 8;  // 004B13F6 lea eax, [ecx+eax*8]
    c.ecx = c.ecx + c.ebx * 8;  // 004B13F9 lea ecx, [ecx+ebx*8]
    if (c.eax == c.ecx) goto loc_004B1465;  // 004B13FE jz 0x004B1465
    c.edx = 0u;  // 004B1400 xor edx, edx
loc_004B1402:
    if (c.eax != c.edx) {  // 004B1404 jz 0x004B140B
        W32(c.eax, c.edx);  // 004B1406 mov [eax], edx
        W32(c.eax + 0x4u, c.edx);  // 004B1408 mov [eax+0x04], edx
    }
    c.eax = c.eax + 0x8u;  // 004B140B add eax, 0x08
    if (c.eax != c.ecx) goto loc_004B1402;  // 004B1410 jnz 0x004B1402
    W32(c.esi + 0x8u, c.ebx);  // 004B1412 mov [esi+0x08], ebx
    c.esi = Pop(c);  // 004B1415 pop esi
    c.ebx = Pop(c);  // 004B1416 pop ebx
    return Ret(c, 0x8);  // 004B1417 ret 0x08
loc_004B141A:
    Push(c, c.ebp);  // 004B141A push ebp
    c.ebp = R32(c.esp + 0x14u);  // 004B141B mov ebp, [esp+0x14]
    Push(c, c.edi);  // 004B141F push edi
    Push(c, c.ebp);  // 004B1420 push ebp
    c.ecx = c.esi;  // 004B1421 mov ecx, esi
    CallAt(c, 0x004B0380, 0x004B1428);  // 004B1423 call 0x004B0380
    c.edi = c.eax;  // 004B1428 mov edi, eax
    c.eax = 0u;  // 004B142A xor eax, eax
    c.esp = c.esp;  // 004B142C lea esp, [esp]
loc_004B1430:
    c.ecx = R32(c.esi + 0x8u);  // 004B1430 mov ecx, [esi+0x08]
    if (c.ecx >= c.ebx) c.ecx = c.ebx;  // 004B1435 cmovnb ecx, ebx (flags of 004B1433 cmp ecx, ebx)
    if (c.eax < c.ecx) {  // 004B143A jnb 0x004B144F
        c.ecx = R32(c.esi);  // 004B143C mov ecx, [esi]
        c.edx = R32(c.ecx + c.eax * 8);  // 004B143E mov edx, [ecx+eax*8]
        W32(c.edi + c.eax * 8, c.edx);  // 004B1441 mov [edi+eax*8], edx
        c.ecx = R32(c.ecx + c.eax * 8 + 0x4u);  // 004B1444 mov ecx, [ecx+eax*8+0x04]
        W32(c.edi + c.eax * 8 + 0x4u, c.ecx);  // 004B1448 mov [edi+eax*8+0x04], ecx
        c.eax = c.eax + 1u;  // 004B144C inc eax
        goto loc_004B1430;  // 004B144D jmp 0x004B1430
    }
    c.eax = R32(c.esi);  // 004B144F mov eax, [esi]
    if (c.eax != 0) {  // 004B1453 jz 0x004B145E
        Push(c, c.eax);  // 004B1455 push eax
        CallAt(c, 0x002F5E10, 0x004B145B);  // 004B1456 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004B145B add esp, 0x04
    }
    W32(c.esi, c.edi);  // 004B145E mov [esi], edi
    c.edi = Pop(c);  // 004B1460 pop edi
    W32(c.esi + 0x4u, c.ebp);  // 004B1461 mov [esi+0x04], ebp
    c.ebp = Pop(c);  // 004B1464 pop ebp
loc_004B1465:
    W32(c.esi + 0x8u, c.ebx);  // 004B1465 mov [esi+0x08], ebx
    c.esi = Pop(c);  // 004B1468 pop esi
    c.ebx = Pop(c);  // 004B1469 pop ebx
    return Ret(c, 0x8);  // 004B146A ret 0x08
}

// BroLvl_oran_ReserveEntries24 (004B1AD0): (ecx array of 24-byte entries, n, capacity) the count set to n with new entries {0, 0, 0, the byte at 0x922ED0, 0, 0}, the block regrown (Entries24_New_ORAN, PtrVector_Assign_PROLOGUE_45C5B0) when n passes the capacity; ret 8
void BroLvl_oran_ReserveEntries24(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8u;  // 004B1AD0 sub esp, 0x08
    Push(c, c.ebx);  // 004B1AD3 push ebx
    Push(c, c.ebp);  // 004B1AD4 push ebp
    Push(c, c.esi);  // 004B1AD5 push esi
    c.esi = R32(c.esp + 0x18u);  // 004B1AD6 mov esi, [esp+0x18]
    c.ebx = c.ecx;  // 004B1ADA mov ebx, ecx
    ua = c.esi; ub = R32(c.ebx + 0x4u);
    Push(c, c.edi);  // 004B1ADF push edi
    if (ua > ub) goto loc_004B1B77;  // 004B1AE0 jnbe 0x004B1B77
    c.eax = R32(c.ebx + 0x8u);  // 004B1AE6 mov eax, [ebx+0x08]
    if (c.esi <= c.eax) goto loc_004B1B34;  // 004B1AEB jbe 0x004B1B34
    c.ecx = R32(c.ebx);  // 004B1AED mov ecx, [ebx]
    c.eax = c.eax + c.eax * 2;  // 004B1AEF lea eax, [eax+eax*2]
    c.edx = c.esi + c.esi * 2;  // 004B1AF2 lea edx, [esi+esi*2]
    c.eax = c.ecx + c.eax * 8;  // 004B1AF5 lea eax, [ecx+eax*8]
    c.edi = c.ecx + c.edx * 8;  // 004B1AF8 lea edi, [ecx+edx*8]
    if (c.eax == c.edi) goto loc_004B1C25;  // 004B1AFD jz 0x004B1C25
loc_004B1B03:
    c.ebp = 0u;  // 004B1B03 xor ebp, ebp
    if (c.eax != c.ebp) {  // 004B1B07 jz 0x004B1B20
        W32(c.eax, c.ebp);  // 004B1B09 mov [eax], ebp
        W32(c.eax + 0x4u, c.ebp);  // 004B1B0B mov [eax+0x04], ebp
        W32(c.eax + 0x8u, c.ebp);  // 004B1B0E mov [eax+0x08], ebp
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 004B1B11 mov cl, byte ptr [0x00922ED0]
        W8(c.eax + 0xCu, uint8_t((c.ecx & 0xFF)));  // 004B1B17 mov byte ptr [eax+0x0C], cl
        W32(c.eax + 0x10u, c.ebp);  // 004B1B1A mov [eax+0x10], ebp
        W32(c.eax + 0x14u, c.ebp);  // 004B1B1D mov [eax+0x14], ebp
    }
    c.eax = c.eax + 0x18u;  // 004B1B20 add eax, 0x18
    if (c.eax != c.edi) goto loc_004B1B03;  // 004B1B25 jnz 0x004B1B03
    c.edi = Pop(c);  // 004B1B27 pop edi
    W32(c.ebx + 0x8u, c.esi);  // 004B1B28 mov [ebx+0x08], esi
    c.esi = Pop(c);  // 004B1B2B pop esi
    c.ebp = Pop(c);  // 004B1B2C pop ebp
    c.ebx = Pop(c);  // 004B1B2D pop ebx
    c.esp = c.esp + 0x8u;  // 004B1B2E add esp, 0x08
    return Ret(c, 0x8);  // 004B1B31 ret 0x08
loc_004B1B34:
    if (c.esi >= c.eax) goto loc_004B1C25;  // 004B1B34 jnb 0x004B1C25 (reached only from 004B1AEB jbe 0x004B1B34 after cmp esi, eax)
    c.ecx = R32(c.ebx);  // 004B1B3A mov ecx, [ebx]
    c.edx = c.esi + c.esi * 2;  // 004B1B3C lea edx, [esi+esi*2]
    c.eax = c.eax + c.eax * 2;  // 004B1B3F lea eax, [eax+eax*2]
    c.esi = c.ecx + c.edx * 8;  // 004B1B42 lea esi, [ecx+edx*8]
    c.edi = c.ecx + c.eax * 8;  // 004B1B45 lea edi, [ecx+eax*8]
    if (c.esi == c.edi) goto loc_004B1B66;  // 004B1B4A jz 0x004B1B66
    c.esp = c.esp;  // 004B1B4C lea esp, [esp]
loc_004B1B50:
    c.eax = R32(c.esi);  // 004B1B50 mov eax, [esi]
    if (c.eax != 0) {  // 004B1B54 jz 0x004B1B5F
        Push(c, c.eax);  // 004B1B56 push eax
        CallAt(c, 0x002F5E10, 0x004B1B5C);  // 004B1B57 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004B1B5C add esp, 0x04
    }
    c.esi = c.esi + 0x18u;  // 004B1B5F add esi, 0x18
    if (c.esi != c.edi) goto loc_004B1B50;  // 004B1B64 jnz 0x004B1B50
loc_004B1B66:
    c.esi = R32(c.esp + 0x1Cu);  // 004B1B66 mov esi, [esp+0x1C]
    c.edi = Pop(c);  // 004B1B6A pop edi
    W32(c.ebx + 0x8u, c.esi);  // 004B1B6B mov [ebx+0x08], esi
    c.esi = Pop(c);  // 004B1B6E pop esi
    c.ebp = Pop(c);  // 004B1B6F pop ebp
    c.ebx = Pop(c);  // 004B1B70 pop ebx
    c.esp = c.esp + 0x8u;  // 004B1B71 add esp, 0x08
    return Ret(c, 0x8);  // 004B1B74 ret 0x08
loc_004B1B77:
    c.ecx = R32(c.esp + 0x20u);  // 004B1B77 mov ecx, [esp+0x20]
    Push(c, c.ecx);  // 004B1B7B push ecx
    c.ecx = c.ebx;  // 004B1B7C mov ecx, ebx
    CallAt(c, 0x004B1780, 0x004B1B83);  // 004B1B7E call 0x004B1780
    c.ebp = 0xFFFFFFF0u;  // 004B1B83 mov ebp, 0xFFFFFFF0
    W32(c.esp + 0x14u, c.eax);  // 004B1B88 mov [esp+0x14], eax
    W32(c.esp + 0x10u, 0x0u);  // 004B1B8C mov dword ptr [esp+0x10], 0x00
    c.edi = c.eax + 0x10u;  // 004B1B94 lea edi, [eax+0x10]
    c.ebp = c.ebp - c.eax;  // 004B1B97 sub ebp, eax
    c.esp = c.esp;  // 004B1B99 lea esp, [esp]
loc_004B1BA0:
    c.eax = R32(c.ebx + 0x8u);  // 004B1BA0 mov eax, [ebx+0x08]
    c.ecx = R32(c.esp + 0x10u);  // 004B1BA3 mov ecx, [esp+0x10]
    if (c.eax >= c.esi) c.eax = c.esi;  // 004B1BA9 cmovnb eax, esi (flags of 004B1BA7 cmp eax, esi)
    if (c.ecx < c.eax) {  // 004B1BAE jnb 0x004B1BDE
        c.eax = R32(c.ebx);  // 004B1BB0 mov eax, [ebx]
        c.esi = c.edi + c.ebp * 1;  // 004B1BB2 lea esi, [edi+ebp*1]
        c.esi = c.esi + c.eax;  // 004B1BB5 add esi, eax
        Push(c, c.esi);  // 004B1BB7 push esi
        c.ecx = c.edi - 0x10u;  // 004B1BB8 lea ecx, [edi-0x10]
        CallAt(c, 0x0045C5B0, 0x004B1BC0);  // 004B1BBB call 0x0045C5B0
        SetLow8(c.edx, uint32_t(R8(c.esi + 0xCu)));  // 004B1BC0 mov dl, byte ptr [esi+0x0C]
        W8(c.edi - 0x4u, uint8_t((c.edx & 0xFF)));  // 004B1BC3 mov byte ptr [edi-0x04], dl
        c.eax = R32(c.esi + 0x10u);  // 004B1BC6 mov eax, [esi+0x10]
        W32(c.edi, c.eax);  // 004B1BC9 mov [edi], eax
        c.ecx = R32(c.esi + 0x14u);  // 004B1BCB mov ecx, [esi+0x14]
        c.esi = R32(c.esp + 0x1Cu);  // 004B1BCE mov esi, [esp+0x1C]
        W32(c.edi + 0x4u, c.ecx);  // 004B1BD2 mov [edi+0x04], ecx
        W32(c.esp + 0x10u, R32(c.esp + 0x10u) + 1u);  // 004B1BD5 inc [esp+0x10]
        c.edi = c.edi + 0x18u;  // 004B1BD9 add edi, 0x18
        goto loc_004B1BA0;  // 004B1BDC jmp 0x004B1BA0
    }
    c.eax = R32(c.ebx);  // 004B1BDE mov eax, [ebx]
    if (c.eax == 0) goto loc_004B1C18;  // 004B1BE2 jz 0x004B1C18
    c.esi = c.eax;  // 004B1BE4 mov esi, eax
    c.eax = R32(c.ebx + 0x8u);  // 004B1BE6 mov eax, [ebx+0x08]
    c.edx = c.eax + c.eax * 2;  // 004B1BE9 lea edx, [eax+eax*2]
    c.edi = c.esi + c.edx * 8;  // 004B1BEC lea edi, [esi+edx*8]
    if (c.esi == c.edi) goto loc_004B1C09;  // 004B1BF1 jz 0x004B1C09
loc_004B1BF3:
    c.eax = R32(c.esi);  // 004B1BF3 mov eax, [esi]
    if (c.eax != 0) {  // 004B1BF7 jz 0x004B1C02
        Push(c, c.eax);  // 004B1BF9 push eax
        CallAt(c, 0x002F5E10, 0x004B1BFF);  // 004B1BFA call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004B1BFF add esp, 0x04
    }
    c.esi = c.esi + 0x18u;  // 004B1C02 add esi, 0x18
    if (c.esi != c.edi) goto loc_004B1BF3;  // 004B1C07 jnz 0x004B1BF3
loc_004B1C09:
    c.eax = R32(c.ebx);  // 004B1C09 mov eax, [ebx]
    Push(c, c.eax);  // 004B1C0B push eax
    CallAt(c, 0x002F5E10, 0x004B1C11);  // 004B1C0C call 0x002F5E10
    c.esi = R32(c.esp + 0x20u);  // 004B1C11 mov esi, [esp+0x20]
    c.esp = c.esp + 0x4u;  // 004B1C15 add esp, 0x04
loc_004B1C18:
    c.ecx = R32(c.esp + 0x14u);  // 004B1C18 mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x20u);  // 004B1C1C mov edx, [esp+0x20]
    W32(c.ebx, c.ecx);  // 004B1C20 mov [ebx], ecx
    W32(c.ebx + 0x4u, c.edx);  // 004B1C22 mov [ebx+0x04], edx
loc_004B1C25:
    c.edi = Pop(c);  // 004B1C25 pop edi
    W32(c.ebx + 0x8u, c.esi);  // 004B1C26 mov [ebx+0x08], esi
    c.esi = Pop(c);  // 004B1C29 pop esi
    c.ebp = Pop(c);  // 004B1C2A pop ebp
    c.ebx = Pop(c);  // 004B1C2B pop ebx
    c.esp = c.esp + 0x8u;  // 004B1C2C add esp, 0x08
    return Ret(c, 0x8);  // 004B1C2F ret 0x08
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00466570) { decomp::BroLvl_oran_DoorKick(ctx); }
DECOMP_FUNC(00466A20) { decomp::BroLvl_oran_TurnAnims(ctx); }
DECOMP_FUNC(00466C40) { decomp::BroLvl_oran_FacePoint(ctx); }
DECOMP_FUNC(004670D0) { decomp::BroLvl_oran_StukaFireTrail(ctx); }
DECOMP_FUNC(00469BB0) { decomp::LevelScript_oran_AnimHandles_oran_halftrack_driver(ctx); }
DECOMP_FUNC(00469FC0) { decomp::LevelScript_oran_AnimHandle_GetSet(ctx); }
DECOMP_FUNC(0046A0E0) { decomp::LevelScript_oran_AnimHandle_GetSet_Lookup(ctx); }
DECOMP_FUNC(0046A6A0) { decomp::BroLvl_oran_InitLevelSettings(ctx); }
DECOMP_FUNC(0046B350) { decomp::BroLvl_oran_CheckEntityAgainstPlayer(ctx); }
DECOMP_FUNC(0046B470) { decomp::BroLvl_oran_SetAxisField6067ECE3(ctx); }
DECOMP_FUNC(0046B530) { decomp::BroLvl_oran_BrushShieldTouchA(ctx); }
DECOMP_FUNC(0046B610) { decomp::BroLvl_oran_BrushShieldTouchB(ctx); }
DECOMP_FUNC(0046B740) { decomp::BroLvl_oran_ManualTargetSetup(ctx); }
DECOMP_FUNC(0046B820) { decomp::BroLvl_oran_CallOnFlakvierlings(ctx); }
DECOMP_FUNC(0046B8E0) { decomp::BroLvl_oran_FindTargetByName(ctx); }
DECOMP_FUNC(0046BE50) { decomp::BroLvl_oran_SpitfireLandingGear(ctx); }
DECOMP_FUNC(00471170) { decomp::BroLvl_oran_StukaSpitFlybys(ctx); }
DECOMP_FUNC(00471CF0) { decomp::BroLvl_oran_Event2GateExplode(ctx); }
DECOMP_FUNC(00472CA0) { decomp::BroLvl_oran_DeleteGarbage(ctx); }
DECOMP_FUNC(00473870) { decomp::BroLvl_oran_RunWithOneEntryArray(ctx); }
DECOMP_FUNC(00474980) { decomp::BroLvl_oran_ApplyField02D62A20Args(ctx); }
DECOMP_FUNC(00474E50) { decomp::BroLvl_oran_SpawnArgEntities(ctx); }
DECOMP_FUNC(00475010) { decomp::BroLvl_oran_StartFieldThread(ctx); }
DECOMP_FUNC(004750E0) { decomp::BroLvl_oran_SetupPathEntity(ctx); }
DECOMP_FUNC(00475640) { decomp::BroLvl_oran_AmbientPlanePaths(ctx); }
DECOMP_FUNC(004756ED) { decomp::BroLvl_oran_AmbientPlanePaths_Loop(ctx); }
DECOMP_FUNC(00475810) { decomp::BroLvl_oran_FlybyPlanePaths(ctx); }
DECOMP_FUNC(004758BD) { decomp::BroLvl_oran_FlybyPlanePaths_Loop(ctx); }
DECOMP_FUNC(00475A88) { decomp::BroLvl_oran_Skip5Checkpoint_Loop(ctx); }
DECOMP_FUNC(00475DB0) { decomp::BroLvl_oran_SpawnLevelArray(ctx); }
DECOMP_FUNC(00475DCA) { decomp::BroLvl_oran_SpawnLevelArray_Loop(ctx); }
DECOMP_FUNC(00478440) { decomp::Bro_oran_event3__Cleanup_Window_Shooters(ctx); }
DECOMP_FUNC(004784DD) { decomp::BroLvl_oran_CleanupWindowShooters_DeleteLoop(ctx); }
DECOMP_FUNC(00478A50) { decomp::BroLvl_oran_Hanger3EntranceGuys(ctx); }
DECOMP_FUNC(00479410) { decomp::BroLvl_oran_DeleteHangarEntities(ctx); }
DECOMP_FUNC(004794AD) { decomp::BroLvl_oran_DeleteHangarEntities_DeleteLoop(ctx); }
DECOMP_FUNC(004796D0) { decomp::BroLvl_oran_DeleteArgEntities(ctx); }
DECOMP_FUNC(0047972D) { decomp::BroLvl_oran_DeleteArgEntities_Loop(ctx); }
DECOMP_FUNC(0047A150) { decomp::Scr_StartThread_ent_pathnode_ORAN(ctx); }
DECOMP_FUNC(0047A550) { decomp::BroLvl_oran_FlakvierlingGuys_Loop(ctx); }
DECOMP_FUNC(0047ACE0) { decomp::BroLvl_oran_UnloadPassenger(ctx); }
DECOMP_FUNC(0047CCC0) { decomp::BroLvl_oran_FindVehicleByTargetname(ctx); }
DECOMP_FUNC(0047CCFD) { decomp::BroLvl_oran_FindVehicleByTargetname_Loop(ctx); }
DECOMP_FUNC(0047CDE0) { decomp::BroLvl_oran_HalftrackByModel(ctx); }
DECOMP_FUNC(0047DC90) { decomp::BroLvl_oran_SquadMoveup(ctx); }
DECOMP_FUNC(0047DDC0) { decomp::Bro_oran_airshow__Enemy_Death_Monitor(ctx); }
DECOMP_FUNC(004806C0) { decomp::BroLvl_oran_StartDelayedThreads(ctx); }
DECOMP_FUNC(0048075A) { decomp::BroLvl_oran_StartDelayedThreads_Loop(ctx); }
DECOMP_FUNC(004809A0) { decomp::BroLvl_oran_Event4StukaTaxiCrash(ctx); }
DECOMP_FUNC(00481B5D) { decomp::BroLvl_oran_FlakGunners_UnloadLoop(ctx); }
DECOMP_FUNC(00484F90) { decomp::BroLvl_oran_StartHalftrackThreads(ctx); }
DECOMP_FUNC(00485080) { decomp::BroLvl_oran_UnloadSlotEntities(ctx); }
DECOMP_FUNC(0048508D) { decomp::BroLvl_oran_UnloadSlotEntities_Loop(ctx); }
DECOMP_FUNC(00485140) { decomp::BroLvl_oran_SpawnSpitfire_2(ctx); }
DECOMP_FUNC(00489100) { decomp::Scr_StartThread_ent_ORAN(ctx); }
DECOMP_FUNC(004891D0) { decomp::BroLvl_oran_SpawnSpitfireCopy(ctx); }
DECOMP_FUNC(0048AB10) { decomp::BroLvl_oran_SpawnConvoyVehicleCopyA(ctx); }
DECOMP_FUNC(0048AC00) { decomp::BroLvl_oran_SpawnConvoyVehicleCopyB(ctx); }
DECOMP_FUNC(0048E100) { decomp::BroLvl_oran_RunTwoArrayCalls_A(ctx); }
DECOMP_FUNC(0048E230) { decomp::BroLvl_oran_RunTwoArrayCalls_B(ctx); }
DECOMP_FUNC(00495F10) { decomp::BroLvl_oran_RegisterFourKeys(ctx); }
DECOMP_FUNC(00496290) { decomp::BroLvl_oran_RegisterKey496290(ctx); }
DECOMP_FUNC(004A3050) { decomp::BroLvl_oran_StartThreadOnSlotEntities(ctx); }
DECOMP_FUNC(004A92CD) { decomp::BroLvl_oran_CheckpointControlTower_Tail(ctx); }
DECOMP_FUNC(004AF640) { decomp::LevelScript_oran_Main(ctx); }
DECOMP_FUNC(004B0410) { decomp::BroLvl_oran_NewEntries36(ctx); }
DECOMP_FUNC(004B0F70) { decomp::BroLvl_oran_ReserveEntries16(ctx); }
DECOMP_FUNC(004B1040) { decomp::BroLvl_oran_ReserveEntries36(ctx); }
DECOMP_FUNC(004B13E0) { decomp::BroLvl_oran_ReservePairs(ctx); }
DECOMP_FUNC(004B1AD0) { decomp::BroLvl_oran_ReserveEntries24(ctx); }
