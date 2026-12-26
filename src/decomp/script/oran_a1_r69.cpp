// script / ORAN mission section, agent 1 round 69: oran level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/fpu.h"
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_oran_PlaneTurretFire (00467690): the texts tag_gunleft, turret_shoot_left, tag_gunright, turret_shoot_right, v_spitfire_flying, spitfire_fire, stuka_flying, stuka_fire; calls ScriptString_FromText, ScriptString_Release, ScrHandle_GetString2B28, ScriptString_Equals; the script interface's 0x922B90, 0x922620, 0x922290, 0x9221E0, 0x92261C, 0x922454, 0x9221DC; an SEH frame
void BroLvl_oran_PlaneTurretFire(X86Context& c) {
    c.eax = R32(c.fs_base);  // 00467690 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00467696 push 0xFFFFFFFF
    Push(c, 0x33F3B3u);  // 00467698 push 0x33F3B3
    Push(c, c.eax);  // 0046769D push eax
    W32(c.fs_base, c.esp);  // 0046769E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x78u;  // 004676A5 sub esp, 0x78
    Push(c, c.esi);  // 004676A8 push esi
    c.esi = R32(c.esp + 0x8Cu);  // 004676A9 mov esi, [esp+0x8C]
    Push(c, c.esi);  // 004676B0 push esi
    CallAt(c, R32(0x922B90u), 0x004676B7);  // 004676B1 call [0x00922B90]
    c.edx = R32(0x8C62A0u);  // 004676B7 mov edx, [0x008C62A0]
    c.ecx = 0u;  // 004676BD xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 004676BF add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.edx)) ? 1u : 0u);  // 004676C4 setnle cl
    c.eax = c.ecx;  // 004676C7 mov eax, ecx
    if (c.eax == 0) goto loc_00467DEF;  // 004676CB jz 0x00467DEF
    Push(c, c.ebx);  // 004676D1 push ebx
    Push(c, c.edi);  // 004676D2 push edi
    Push(c, 0x7F8E50u);  // 004676D3 push 0x7F8E50
    c.ecx = c.esp + 0x14u;  // 004676D8 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004676E1);  // 004676DC call 0x0011EB50
    Push(c, 0x7F8E3Cu);  // 004676E1 push 0x7F8E3C
    c.ecx = c.esp + 0x10u;  // 004676E6 lea ecx, [esp+0x10]
    W32(c.esp + 0x90u, 0x0u);  // 004676EA mov dword ptr [esp+0x90], 0x00
    CallAt(c, 0x0011EB50, 0x004676FA);  // 004676F5 call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 004676FA movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x10u;  // 00467702 lea edx, [esp+0x10]
    Push(c, c.edx);  // 00467706 push edx
    c.eax = c.esp + 0x28u;  // 00467707 lea eax, [esp+0x28]
    Push(c, c.eax);  // 0046770B push eax
    Push(c, c.esi);  // 0046770C push esi
    W8(c.esp + 0x98u, uint8_t(0x1u));  // 0046770D mov byte ptr [esp+0x98], 0x01
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00467715 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0046771B movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00467721 movss [esp+0x38], xmm0
    CallAt(c, R32(0x922620u), 0x0046772D);  // 00467727 call [0x00922620]
    c.ecx = R32(c.esp + 0x30u);  // 0046772D mov ecx, [esp+0x30]
    c.edx = R32(c.esp + 0x34u);  // 00467731 mov edx, [esp+0x34]
    LoadSS(c, 0, R32(0x922EB8u));  // 00467735 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0x38u);  // 0046773D mov eax, [esp+0x38]
    W32(c.esp + 0x54u, c.ecx);  // 00467741 mov [esp+0x54], ecx
    c.ecx = c.esp + 0x54u;  // 00467745 lea ecx, [esp+0x54]
    W32(c.esp + 0x58u, c.edx);  // 00467749 mov [esp+0x58], edx
    Push(c, c.ecx);  // 0046774D push ecx
    c.edx = c.esp + 0x40u;  // 0046774E lea edx, [esp+0x40]
    Push(c, c.edx);  // 00467752 push edx
    W32(c.esp + 0x64u, c.eax);  // 00467753 mov [esp+0x64], eax
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00467757 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0046775D movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 00467763 movss [esp+0x4C], xmm0
    CallAt(c, R32(0x922290u), 0x0046776F);  // 00467769 call [0x00922290]
    c.eax = R32(c.esp + 0x44u);  // 0046776F mov eax, [esp+0x44]
    c.ecx = R32(c.esp + 0x48u);  // 00467773 mov ecx, [esp+0x48]
    c.edx = R32(c.esp + 0x4Cu);  // 00467777 mov edx, [esp+0x4C]
    Push(c, 0x0u);  // 0046777B push 0x00
    W32(c.esp + 0x54u, c.eax);  // 0046777D mov [esp+0x54], eax
    Push(c, 0x0u);  // 00467781 push 0x00
    c.eax = c.esp + 0x58u;  // 00467783 lea eax, [esp+0x58]
    W32(c.esp + 0x5Cu, c.ecx);  // 00467787 mov [esp+0x5C], ecx
    Push(c, c.eax);  // 0046778B push eax
    c.ecx = c.esp + 0x2Cu;  // 0046778C lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 00467790 push ecx
    Push(c, c.esi);  // 00467791 push esi
    W32(c.esp + 0x6Cu, c.edx);  // 00467792 mov [esp+0x6C], edx
    CallAt(c, R32(0x9221E0u), 0x0046779C);  // 00467796 call [0x009221E0]
    c.esp = c.esp + 0x28u;  // 0046779C add esp, 0x28
    c.ecx = c.esp + 0xCu;  // 0046779F lea ecx, [esp+0x0C]
    W8(c.esp + 0x8Cu, uint8_t(0x0u));  // 004677A3 mov byte ptr [esp+0x8C], 0x00
    CallAt(c, 0x0011D640, 0x004677B0);  // 004677AB call 0x0011D640
    c.edi = c.edi | 0xFFFFFFFFu;  // 004677B0 or edi, 0xFFFFFFFF
    c.ecx = c.esp + 0x10u;  // 004677B3 lea ecx, [esp+0x10]
    W32(c.esp + 0x8Cu, c.edi);  // 004677B7 mov [esp+0x8C], edi
    CallAt(c, 0x0011D640, 0x004677C3);  // 004677BE call 0x0011D640
    Push(c, 0x7F8E50u);  // 004677C3 push 0x7F8E50
    c.ecx = c.esp + 0x18u;  // 004677C8 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004677D1);  // 004677CC call 0x0011EB50
    Push(c, 0x7F8E50u);  // 004677D1 push 0x7F8E50
    c.ecx = c.esp + 0x10u;  // 004677D6 lea ecx, [esp+0x10]
    W32(c.esp + 0x90u, 0x2u);  // 004677DA mov dword ptr [esp+0x90], 0x02
    CallAt(c, 0x0011EB50, 0x004677EA);  // 004677E5 call 0x0011EB50
    SetLow8(c.ebx, 0x3u);  // 004677EA mov bl, 0x03
    Push(c, 0x7F8E50u);  // 004677EC push 0x7F8E50
    c.ecx = c.esp + 0x14u;  // 004677F1 lea ecx, [esp+0x14]
    W8(c.esp + 0x90u, uint8_t((c.ebx & 0xFF)));  // 004677F5 mov byte ptr [esp+0x90], bl
    CallAt(c, 0x0011EB50, 0x00467801);  // 004677FC call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 00467801 movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x14u;  // 00467809 lea edx, [esp+0x14]
    W8(c.esp + 0x8Cu, uint8_t(0x4u));  // 0046780D mov byte ptr [esp+0x8C], 0x04
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00467815 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0046781B movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00467821 movss [esp+0x38], xmm0
    Push(c, c.edx);  // 00467827 push edx
    c.eax = c.esp + 0x34u;  // 00467828 lea eax, [esp+0x34]
    Push(c, c.eax);  // 0046782C push eax
    Push(c, c.esi);  // 0046782D push esi
    CallAt(c, R32(0x922620u), 0x00467834);  // 0046782E call [0x00922620]
    c.ecx = R32(c.esp + 0x3Cu);  // 00467834 mov ecx, [esp+0x3C]
    c.edx = R32(c.esp + 0x40u);  // 00467838 mov edx, [esp+0x40]
    LoadSS(c, 0, R32(0x922EB8u));  // 0046783C movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0x44u);  // 00467844 mov eax, [esp+0x44]
    W32(c.esp + 0x60u, c.ecx);  // 00467848 mov [esp+0x60], ecx
    c.ecx = c.esp + 0x60u;  // 0046784C lea ecx, [esp+0x60]
    W32(c.esp + 0x64u, c.edx);  // 00467850 mov [esp+0x64], edx
    Push(c, c.ecx);  // 00467854 push ecx
    c.edx = c.esp + 0x34u;  // 00467855 lea edx, [esp+0x34]
    Push(c, c.edx);  // 00467859 push edx
    W32(c.esp + 0x70u, c.eax);  // 0046785A mov [esp+0x70], eax
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0046785E movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00467864 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0046786A movss [esp+0x40], xmm0
    CallAt(c, R32(0x922290u), 0x00467876);  // 00467870 call [0x00922290]
    c.edx = R32(c.esp + 0x40u);  // 00467876 mov edx, [esp+0x40]
    LoadSS(c, 0, R32(0x7C4DA0u));  // 0046787A movss xmm0, dword ptr [0x007C4DA0]
    c.eax = R32(c.esp + 0x38u);  // 00467882 mov eax, [esp+0x38]
    c.ecx = R32(c.esp + 0x3Cu);  // 00467886 mov ecx, [esp+0x3C]
    W32(c.esp + 0x64u, c.edx);  // 0046788A mov [esp+0x64], edx
    LoadSS(c, 1, R32(c.esp + 0x64u));  // 0046788E movss xmm1, dword ptr [esp+0x64]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00467894 mulss xmm1, xmm0
    W32(c.esp + 0x30u, c.xmm[1].u[0]);  // 00467898 movss [esp+0x30], xmm1
    W32(c.esp + 0x5Cu, c.eax);  // 0046789E mov [esp+0x5C], eax
    W32(c.esp + 0x60u, c.ecx);  // 004678A2 mov [esp+0x60], ecx
    LoadSS(c, 1, R32(c.esp + 0x60u));  // 004678A6 movss xmm1, dword ptr [esp+0x60]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 004678AC mulss xmm1, xmm0
    c.eax = c.esp + 0x20u;  // 004678B0 lea eax, [esp+0x20]
    Push(c, c.eax);  // 004678B4 push eax
    W32(c.esp + 0x38u, c.xmm[1].u[0]);  // 004678B5 movss [esp+0x38], xmm1
    LoadSS(c, 1, R32(c.esp + 0x60u));  // 004678BB movss xmm1, dword ptr [esp+0x60]
    c.ecx = c.esp + 0x54u;  // 004678C1 lea ecx, [esp+0x54]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 004678C5 mulss xmm1, xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 004678C9 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.ecx);  // 004678D1 push ecx
    Push(c, c.esi);  // 004678D2 push esi
    W32(c.esp + 0x98u, c.xmm[1].u[0]);  // 004678D3 movss [esp+0x98], xmm1
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 004678DC movss [esp+0x5C], xmm0
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 004678E2 movss [esp+0x60], xmm0
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 004678E8 movss [esp+0x64], xmm0
    CallAt(c, R32(0x92261Cu), 0x004678F4);  // 004678EE call [0x0092261C]
    c.edx = R32(c.esp + 0x5Cu);  // 004678F4 mov edx, [esp+0x5C]
    c.eax = R32(c.esp + 0x60u);  // 004678F8 mov eax, [esp+0x60]
    c.ecx = R32(c.esp + 0x64u);  // 004678FC mov ecx, [esp+0x64]
    W32(c.esp + 0x68u, c.edx);  // 00467900 mov [esp+0x68], edx
    LoadSS(c, 2, R32(c.esp + 0x68u));  // 00467904 movss xmm2, dword ptr [esp+0x68]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0x98u));  // 0046790A addss xmm2, [esp+0x98]
    W32(c.esp + 0x6Cu, c.eax);  // 00467913 mov [esp+0x6C], eax
    LoadSS(c, 1, R32(c.esp + 0x6Cu));  // 00467917 movss xmm1, dword ptr [esp+0x6C]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x40u));  // 0046791D addss xmm1, [esp+0x40]
    c.edx = c.esp + 0x30u;  // 00467923 lea edx, [esp+0x30]
    W32(c.esp + 0x70u, c.ecx);  // 00467927 mov [esp+0x70], ecx
    LoadSS(c, 0, R32(c.esp + 0x70u));  // 0046792B movss xmm0, dword ptr [esp+0x70]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x3Cu));  // 00467931 addss xmm0, [esp+0x3C]
    Push(c, c.edx);  // 00467937 push edx
    c.eax = c.esp + 0x6Cu;  // 00467938 lea eax, [esp+0x6C]
    Push(c, c.eax);  // 0046793C push eax
    W32(c.esp + 0x90u, c.xmm[0].u[0]);  // 0046793D movss [esp+0x90], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 00467946 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.esi);  // 0046794E push esi
    W32(c.esp + 0x8Cu, c.xmm[2].u[0]);  // 0046794F movss [esp+0x8C], xmm2
    W32(c.esp + 0x90u, c.xmm[1].u[0]);  // 00467958 movss [esp+0x90], xmm1
    W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 00467961 movss [esp+0x74], xmm0
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 00467967 movss [esp+0x78], xmm0
    W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 0046796D movss [esp+0x7C], xmm0
    CallAt(c, R32(0x92261Cu), 0x00467979);  // 00467973 call [0x0092261C]
    c.ecx = R32(c.esp + 0x74u);  // 00467979 mov ecx, [esp+0x74]
    c.edx = R32(c.esp + 0x78u);  // 0046797D mov edx, [esp+0x78]
    c.eax = R32(c.esp + 0x7Cu);  // 00467981 mov eax, [esp+0x7C]
    W32(c.esp + 0x98u, c.ecx);  // 00467985 mov [esp+0x98], ecx
    c.ecx = c.esp + 0x8Cu;  // 0046798C lea ecx, [esp+0x8C]
    W32(c.esp + 0x9Cu, c.edx);  // 00467993 mov [esp+0x9C], edx
    Push(c, c.ecx);  // 0046799A push ecx
    c.edx = c.esp + 0x9Cu;  // 0046799B lea edx, [esp+0x9C]
    Push(c, c.edx);  // 004679A2 push edx
    W32(c.esp + 0xA8u, c.eax);  // 004679A3 mov [esp+0xA8], eax
    CallAt(c, R32(0x922454u), 0x004679B0);  // 004679AA call [0x00922454]
    c.esp = c.esp + 0x34u;  // 004679B0 add esp, 0x34
    c.ecx = c.esp + 0x10u;  // 004679B3 lea ecx, [esp+0x10]
    W8(c.esp + 0x8Cu, uint8_t((c.ebx & 0xFF)));  // 004679B7 mov byte ptr [esp+0x8C], bl
    CallAt(c, 0x0011D640, 0x004679C3);  // 004679BE call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 004679C3 lea ecx, [esp+0x0C]
    W8(c.esp + 0x8Cu, uint8_t(0x2u));  // 004679C7 mov byte ptr [esp+0x8C], 0x02
    CallAt(c, 0x0011D640, 0x004679D4);  // 004679CF call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 004679D4 lea ecx, [esp+0x14]
    W32(c.esp + 0x8Cu, c.edi);  // 004679D8 mov [esp+0x8C], edi
    CallAt(c, 0x0011D640, 0x004679E4);  // 004679DF call 0x0011D640
    Push(c, 0x7F8E2Cu);  // 004679E4 push 0x7F8E2C
    c.ecx = c.esp + 0x14u;  // 004679E9 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004679F2);  // 004679ED call 0x0011EB50
    c.ebx = 0x5u;  // 004679F2 mov ebx, 0x05
    Push(c, 0x7F8E18u);  // 004679F7 push 0x7F8E18
    c.ecx = c.esp + 0x18u;  // 004679FC lea ecx, [esp+0x18]
    W32(c.esp + 0x90u, c.ebx);  // 00467A00 mov [esp+0x90], ebx
    CallAt(c, 0x0011EB50, 0x00467A0C);  // 00467A07 call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 00467A0C movss xmm0, dword ptr [0x00922EB8]
    c.eax = c.esp + 0x10u;  // 00467A14 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00467A18 push eax
    c.ecx = c.esp + 0x4Cu;  // 00467A19 lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 00467A1D push ecx
    Push(c, c.esi);  // 00467A1E push esi
    W8(c.esp + 0x98u, uint8_t(0x6u));  // 00467A1F mov byte ptr [esp+0x98], 0x06
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 00467A27 movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 00467A2D movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 00467A33 movss [esp+0x5C], xmm0
    CallAt(c, R32(0x922620u), 0x00467A3F);  // 00467A39 call [0x00922620]
    c.edx = R32(c.esp + 0x54u);  // 00467A3F mov edx, [esp+0x54]
    c.eax = R32(c.esp + 0x58u);  // 00467A43 mov eax, [esp+0x58]
    LoadSS(c, 0, R32(0x922EB8u));  // 00467A47 movss xmm0, dword ptr [0x00922EB8]
    c.ecx = R32(c.esp + 0x5Cu);  // 00467A4F mov ecx, [esp+0x5C]
    W32(c.esp + 0x78u, c.edx);  // 00467A53 mov [esp+0x78], edx
    c.edx = c.esp + 0x78u;  // 00467A57 lea edx, [esp+0x78]
    W32(c.esp + 0x7Cu, c.eax);  // 00467A5B mov [esp+0x7C], eax
    Push(c, c.edx);  // 00467A5F push edx
    c.eax = c.esp + 0x4Cu;  // 00467A60 lea eax, [esp+0x4C]
    Push(c, c.eax);  // 00467A64 push eax
    W32(c.esp + 0x88u, c.ecx);  // 00467A65 mov [esp+0x88], ecx
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 00467A6C movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 00467A72 movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 00467A78 movss [esp+0x58], xmm0
    CallAt(c, R32(0x922290u), 0x00467A84);  // 00467A7E call [0x00922290]
    c.ecx = R32(c.esp + 0x50u);  // 00467A84 mov ecx, [esp+0x50]
    c.edx = R32(c.esp + 0x54u);  // 00467A88 mov edx, [esp+0x54]
    c.eax = R32(c.esp + 0x58u);  // 00467A8C mov eax, [esp+0x58]
    Push(c, 0x0u);  // 00467A90 push 0x00
    W32(c.esp + 0x78u, c.ecx);  // 00467A92 mov [esp+0x78], ecx
    Push(c, 0x0u);  // 00467A96 push 0x00
    c.ecx = c.esp + 0x7Cu;  // 00467A98 lea ecx, [esp+0x7C]
    W32(c.esp + 0x80u, c.edx);  // 00467A9C mov [esp+0x80], edx
    Push(c, c.ecx);  // 00467AA3 push ecx
    c.edx = c.esp + 0x34u;  // 00467AA4 lea edx, [esp+0x34]
    Push(c, c.edx);  // 00467AA8 push edx
    Push(c, c.esi);  // 00467AA9 push esi
    W32(c.esp + 0x90u, c.eax);  // 00467AAA mov [esp+0x90], eax
    CallAt(c, R32(0x9221E0u), 0x00467AB7);  // 00467AB1 call [0x009221E0]
    c.esp = c.esp + 0x28u;  // 00467AB7 add esp, 0x28
    c.ecx = c.esp + 0x14u;  // 00467ABA lea ecx, [esp+0x14]
    W8(c.esp + 0x8Cu, uint8_t((c.ebx & 0xFF)));  // 00467ABE mov byte ptr [esp+0x8C], bl
    CallAt(c, 0x0011D640, 0x00467ACA);  // 00467AC5 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00467ACA lea ecx, [esp+0x10]
    W32(c.esp + 0x8Cu, c.edi);  // 00467ACE mov [esp+0x8C], edi
    CallAt(c, 0x0011D640, 0x00467ADA);  // 00467AD5 call 0x0011D640
    Push(c, 0x7F8E2Cu);  // 00467ADA push 0x7F8E2C
    c.ecx = c.esp + 0x10u;  // 00467ADF lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00467AE8);  // 00467AE3 call 0x0011EB50
    Push(c, 0x7F8E2Cu);  // 00467AE8 push 0x7F8E2C
    c.ecx = c.esp + 0x14u;  // 00467AED lea ecx, [esp+0x14]
    W32(c.esp + 0x90u, 0x7u);  // 00467AF1 mov dword ptr [esp+0x90], 0x07
    CallAt(c, 0x0011EB50, 0x00467B01);  // 00467AFC call 0x0011EB50
    SetLow8(c.ebx, 0x8u);  // 00467B01 mov bl, 0x08
    Push(c, 0x7F8E2Cu);  // 00467B03 push 0x7F8E2C
    c.ecx = c.esp + 0x18u;  // 00467B08 lea ecx, [esp+0x18]
    W8(c.esp + 0x90u, uint8_t((c.ebx & 0xFF)));  // 00467B0C mov byte ptr [esp+0x90], bl
    CallAt(c, 0x0011EB50, 0x00467B18);  // 00467B13 call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 00467B18 movss xmm0, dword ptr [0x00922EB8]
    c.eax = c.esp + 0xCu;  // 00467B20 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 00467B24 push eax
    c.ecx = c.esp + 0x4Cu;  // 00467B25 lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 00467B29 push ecx
    Push(c, c.esi);  // 00467B2A push esi
    W8(c.esp + 0x98u, uint8_t(0x9u));  // 00467B2B mov byte ptr [esp+0x98], 0x09
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 00467B33 movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 00467B39 movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 00467B3F movss [esp+0x5C], xmm0
    CallAt(c, R32(0x922620u), 0x00467B4B);  // 00467B45 call [0x00922620]
    c.edx = R32(c.esp + 0x54u);  // 00467B4B mov edx, [esp+0x54]
    c.eax = R32(c.esp + 0x58u);  // 00467B4F mov eax, [esp+0x58]
    LoadSS(c, 0, R32(0x922EB8u));  // 00467B53 movss xmm0, dword ptr [0x00922EB8]
    c.ecx = R32(c.esp + 0x5Cu);  // 00467B5B mov ecx, [esp+0x5C]
    W32(c.esp + 0x78u, c.edx);  // 00467B5F mov [esp+0x78], edx
    c.edx = c.esp + 0x78u;  // 00467B63 lea edx, [esp+0x78]
    W32(c.esp + 0x7Cu, c.eax);  // 00467B67 mov [esp+0x7C], eax
    Push(c, c.edx);  // 00467B6B push edx
    c.eax = c.esp + 0x4Cu;  // 00467B6C lea eax, [esp+0x4C]
    Push(c, c.eax);  // 00467B70 push eax
    W32(c.esp + 0x88u, c.ecx);  // 00467B71 mov [esp+0x88], ecx
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 00467B78 movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 00467B7E movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 00467B84 movss [esp+0x58], xmm0
    CallAt(c, R32(0x922290u), 0x00467B90);  // 00467B8A call [0x00922290]
    c.eax = R32(c.esp + 0x58u);  // 00467B90 mov eax, [esp+0x58]
    LoadSS(c, 0, R32(0x7C4DA0u));  // 00467B94 movss xmm0, dword ptr [0x007C4DA0]
    c.ecx = R32(c.esp + 0x50u);  // 00467B9C mov ecx, [esp+0x50]
    c.edx = R32(c.esp + 0x54u);  // 00467BA0 mov edx, [esp+0x54]
    W32(c.esp + 0x4Cu, c.eax);  // 00467BA4 mov [esp+0x4C], eax
    LoadSS(c, 1, R32(c.esp + 0x4Cu));  // 00467BA8 movss xmm1, dword ptr [esp+0x4C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00467BAE mulss xmm1, xmm0
    W32(c.esp + 0x44u, c.ecx);  // 00467BB2 mov [esp+0x44], ecx
    W32(c.esp + 0x34u, c.xmm[1].u[0]);  // 00467BB6 movss [esp+0x34], xmm1
    W32(c.esp + 0x48u, c.edx);  // 00467BBC mov [esp+0x48], edx
    LoadSS(c, 1, R32(c.esp + 0x48u));  // 00467BC0 movss xmm1, dword ptr [esp+0x48]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00467BC6 mulss xmm1, xmm0
    c.ecx = c.esp + 0x24u;  // 00467BCA lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00467BCE push ecx
    W32(c.esp + 0x34u, c.xmm[1].u[0]);  // 00467BCF movss [esp+0x34], xmm1
    LoadSS(c, 1, R32(c.esp + 0x48u));  // 00467BD5 movss xmm1, dword ptr [esp+0x48]
    c.edx = c.esp + 0x48u;  // 00467BDB lea edx, [esp+0x48]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00467BDF mulss xmm1, xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 00467BE3 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.edx);  // 00467BEB push edx
    Push(c, c.esi);  // 00467BEC push esi
    W32(c.esp + 0x98u, c.xmm[1].u[0]);  // 00467BED movss [esp+0x98], xmm1
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 00467BF6 movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 00467BFC movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 00467C02 movss [esp+0x58], xmm0
    CallAt(c, R32(0x92261Cu), 0x00467C0E);  // 00467C08 call [0x0092261C]
    c.eax = R32(c.esp + 0x50u);  // 00467C0E mov eax, [esp+0x50]
    c.ecx = R32(c.esp + 0x54u);  // 00467C12 mov ecx, [esp+0x54]
    c.edx = R32(c.esp + 0x58u);  // 00467C16 mov edx, [esp+0x58]
    W32(c.esp + 0x44u, c.eax);  // 00467C1A mov [esp+0x44], eax
    LoadSS(c, 2, R32(c.esp + 0x44u));  // 00467C1E movss xmm2, dword ptr [esp+0x44]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0x98u));  // 00467C24 addss xmm2, [esp+0x98]
    W32(c.esp + 0x48u, c.ecx);  // 00467C2D mov [esp+0x48], ecx
    LoadSS(c, 1, R32(c.esp + 0x48u));  // 00467C31 movss xmm1, dword ptr [esp+0x48]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x3Cu));  // 00467C37 addss xmm1, [esp+0x3C]
    c.eax = c.esp + 0x34u;  // 00467C3D lea eax, [esp+0x34]
    W32(c.esp + 0x4Cu, c.edx);  // 00467C41 mov [esp+0x4C], edx
    LoadSS(c, 0, R32(c.esp + 0x4Cu));  // 00467C45 movss xmm0, dword ptr [esp+0x4C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x40u));  // 00467C4B addss xmm0, [esp+0x40]
    Push(c, c.eax);  // 00467C51 push eax
    c.ecx = c.esp + 0x48u;  // 00467C52 lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 00467C56 push ecx
    W32(c.esp + 0x90u, c.xmm[0].u[0]);  // 00467C57 movss [esp+0x90], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 00467C60 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.esi);  // 00467C68 push esi
    W32(c.esp + 0x8Cu, c.xmm[2].u[0]);  // 00467C69 movss [esp+0x8C], xmm2
    W32(c.esp + 0x90u, c.xmm[1].u[0]);  // 00467C72 movss [esp+0x90], xmm1
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 00467C7B movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 00467C81 movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 00467C87 movss [esp+0x58], xmm0
    CallAt(c, R32(0x92261Cu), 0x00467C93);  // 00467C8D call [0x0092261C]
    c.edx = R32(c.esp + 0x50u);  // 00467C93 mov edx, [esp+0x50]
    c.eax = R32(c.esp + 0x54u);  // 00467C97 mov eax, [esp+0x54]
    W32(c.esp + 0x80u, c.edx);  // 00467C9B mov [esp+0x80], edx
    c.ecx = R32(c.esp + 0x58u);  // 00467CA2 mov ecx, [esp+0x58]
    c.edx = c.esp + 0x8Cu;  // 00467CA6 lea edx, [esp+0x8C]
    W32(c.esp + 0x84u, c.eax);  // 00467CAD mov [esp+0x84], eax
    Push(c, c.edx);  // 00467CB4 push edx
    c.eax = c.esp + 0x84u;  // 00467CB5 lea eax, [esp+0x84]
    Push(c, c.eax);  // 00467CBC push eax
    W32(c.esp + 0x90u, c.ecx);  // 00467CBD mov [esp+0x90], ecx
    CallAt(c, R32(0x922454u), 0x00467CCA);  // 00467CC4 call [0x00922454]
    c.esp = c.esp + 0x34u;  // 00467CCA add esp, 0x34
    c.ecx = c.esp + 0x14u;  // 00467CCD lea ecx, [esp+0x14]
    W8(c.esp + 0x8Cu, uint8_t((c.ebx & 0xFF)));  // 00467CD1 mov byte ptr [esp+0x8C], bl
    CallAt(c, 0x0011D640, 0x00467CDD);  // 00467CD8 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00467CDD lea ecx, [esp+0x10]
    W8(c.esp + 0x8Cu, uint8_t(0x7u));  // 00467CE1 mov byte ptr [esp+0x8C], 0x07
    CallAt(c, 0x0011D640, 0x00467CEE);  // 00467CE9 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 00467CEE lea ecx, [esp+0x0C]
    W32(c.esp + 0x8Cu, c.edi);  // 00467CF2 mov [esp+0x8C], edi
    CallAt(c, 0x0011D640, 0x00467CFE);  // 00467CF9 call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 00467CFE lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00467D02 push ecx
    c.ecx = c.esp + 0x98u;  // 00467D03 lea ecx, [esp+0x98]
    CallAt(c, 0x00119DE0, 0x00467D0F);  // 00467D0A call 0x00119DE0
    Push(c, 0x7F8D80u);  // 00467D0F push 0x7F8D80
    Push(c, c.eax);  // 00467D14 push eax
    W32(c.esp + 0x94u, 0xAu);  // 00467D15 mov dword ptr [esp+0x94], 0x0A
    CallAt(c, 0x0011D7C0, 0x00467D25);  // 00467D20 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00467D25 add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 00467D28 lea ecx, [esp+0x20]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00467D2C mov bl, al
    W32(c.esp + 0x8Cu, c.edi);  // 00467D2E mov [esp+0x8C], edi
    CallAt(c, 0x0011D640, 0x00467D3A);  // 00467D35 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 00467D3C jz 0x00467D6F
        Push(c, 0x7F8E08u);  // 00467D3E push 0x7F8E08
        c.ecx = c.esp + 0x18u;  // 00467D43 lea ecx, [esp+0x18]
        CallAt(c, 0x0011EB50, 0x00467D4C);  // 00467D47 call 0x0011EB50
        Push(c, 0x0u);  // 00467D4C push 0x00
        Push(c, 0x0u);  // 00467D4E push 0x00
        Push(c, 0x0u);  // 00467D50 push 0x00
        c.edx = c.esp + 0x20u;  // 00467D52 lea edx, [esp+0x20]
        Push(c, c.edx);  // 00467D56 push edx
        Push(c, c.esi);  // 00467D57 push esi
        W32(c.esp + 0xA0u, 0xBu);  // 00467D58 mov dword ptr [esp+0xA0], 0x0B
        CallAt(c, R32(0x9221DCu), 0x00467D69);  // 00467D63 call [0x009221DC]
        c.ecx = c.esp + 0x28u;  // 00467D69 lea ecx, [esp+0x28]
        goto loc_00467DDE;  // 00467D6D jmp 0x00467DDE
    }
    c.eax = c.esp + 0x20u;  // 00467D6F lea eax, [esp+0x20]
    Push(c, c.eax);  // 00467D73 push eax
    c.ecx = c.esp + 0x98u;  // 00467D74 lea ecx, [esp+0x98]
    CallAt(c, 0x00119DE0, 0x00467D80);  // 00467D7B call 0x00119DE0
    Push(c, 0x7F8DB8u);  // 00467D80 push 0x7F8DB8
    Push(c, c.eax);  // 00467D85 push eax
    W32(c.esp + 0x94u, 0xCu);  // 00467D86 mov dword ptr [esp+0x94], 0x0C
    CallAt(c, 0x0011D7C0, 0x00467D96);  // 00467D91 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00467D96 add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 00467D99 lea ecx, [esp+0x20]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00467D9D mov bl, al
    W32(c.esp + 0x8Cu, c.edi);  // 00467D9F mov [esp+0x8C], edi
    CallAt(c, 0x0011D640, 0x00467DAB);  // 00467DA6 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_00467DED;  // 00467DAD jz 0x00467DED
    Push(c, 0x7F8DFCu);  // 00467DAF push 0x7F8DFC
    c.ecx = c.esp + 0x1Cu;  // 00467DB4 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00467DBD);  // 00467DB8 call 0x0011EB50
    Push(c, 0x0u);  // 00467DBD push 0x00
    Push(c, 0x0u);  // 00467DBF push 0x00
    Push(c, 0x0u);  // 00467DC1 push 0x00
    c.ecx = c.esp + 0x24u;  // 00467DC3 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00467DC7 push ecx
    Push(c, c.esi);  // 00467DC8 push esi
    W32(c.esp + 0xA0u, 0xDu);  // 00467DC9 mov dword ptr [esp+0xA0], 0x0D
    CallAt(c, R32(0x9221DCu), 0x00467DDA);  // 00467DD4 call [0x009221DC]
    c.ecx = c.esp + 0x2Cu;  // 00467DDA lea ecx, [esp+0x2C]
loc_00467DDE:
    c.esp = c.esp + 0x14u;  // 00467DDE add esp, 0x14
    W32(c.esp + 0x8Cu, c.edi);  // 00467DE1 mov [esp+0x8C], edi
    CallAt(c, 0x0011D640, 0x00467DED);  // 00467DE8 call 0x0011D640
loc_00467DED:
    c.edi = Pop(c);  // 00467DED pop edi
    c.ebx = Pop(c);  // 00467DEE pop ebx
loc_00467DEF:
    c.ecx = R32(c.esp + 0x7Cu);  // 00467DEF mov ecx, [esp+0x7C]
    c.esi = Pop(c);  // 00467DF3 pop esi
    W32(c.fs_base, c.ecx);  // 00467DF4 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x84u;  // 00467DFB add esp, 0x84
    return Ret(c);  // 00467E01 ret
}

// BroLvl_oran_SpawnEnemyFighter (0048A280): the texts enemy_plane_, event6_enemy_fighters, oran_airshow::Enemy_Death_Monitor, oran_airshow::Air_Show_Commentary; calls ScrString_AppendInt, BroLvl_oran_Call485240_C, DynArray_Resize, ScriptString_FromText, ScriptString_Copy, ScriptString_Release, ScrField_Default_E29137E5, Scr_HashName, ScrIface_Jump9E8, KeyTable_Set; the script interface's 0x922C1C, 0x922B94, 0x9221BC; an SEH frame
void BroLvl_oran_SpawnEnemyFighter(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0048A280 push 0xFFFFFFFF
    Push(c, 0x34142Eu);  // 0048A282 push 0x34142E
    c.eax = R32(c.fs_base);  // 0048A287 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0048A28D push eax
    W32(c.fs_base, c.esp);  // 0048A28E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 0048A295 sub esp, 0x10
    LoadSS(c, 0, R32(0x7FAC34u));  // 0048A298 movss xmm0, dword ptr [0x007FAC34]
    Push(c, c.ebx);  // 0048A2A0 push ebx
    Push(c, c.ebp);  // 0048A2A1 push ebp
    Push(c, c.esi);  // 0048A2A2 push esi
    c.esi = R32(c.esp + 0x2Cu);  // 0048A2A3 mov esi, [esp+0x2C]
    Push(c, c.edi);  // 0048A2A7 push edi
    c.esp = c.esp - 0xCu;  // 0048A2A8 sub esp, 0x0C
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0048A2AB movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(0x7FAC30u));  // 0048A2B1 movss xmm0, dword ptr [0x007FAC30]
    c.ecx = R32(c.esp + 0x20u);  // 0048A2B9 mov ecx, [esp+0x20]
    c.eax = c.esp;  // 0048A2BD mov eax, esp
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0048A2BF movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(0x7FAC2Cu));  // 0048A2C5 movss xmm0, dword ptr [0x007FAC2C]
    c.edx = R32(c.esp + 0x24u);  // 0048A2CD mov edx, [esp+0x24]
    W32(c.eax, c.ecx);  // 0048A2D1 mov [eax], ecx
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0048A2D3 movss [esp+0x28], xmm0
    c.ecx = R32(c.esp + 0x28u);  // 0048A2D9 mov ecx, [esp+0x28]
    Push(c, c.ecx);  // 0048A2DD push ecx
    W32(c.eax + 0x4u, c.edx);  // 0048A2DE mov [eax+0x04], edx
    c.edx = c.esp;  // 0048A2E1 mov edx, esp
    W32(c.esp + 0x20u, c.esp);  // 0048A2E3 mov [esp+0x20], esp
    Push(c, c.esi);  // 0048A2E7 push esi
    Push(c, 0x7FAC50u);  // 0048A2E8 push 0x7FAC50
    Push(c, c.edx);  // 0048A2ED push edx
    W32(c.eax + 0x8u, c.ecx);  // 0048A2EE mov [eax+0x08], ecx
    CallAt(c, 0x0011A7D0, 0x0048A2F6);  // 0048A2F1 call 0x0011A7D0
    c.eax = c.esp + 0x4Cu;  // 0048A2F6 lea eax, [esp+0x4C]
    c.esp = c.esp + 0xCu;  // 0048A2FA add esp, 0x0C
    Push(c, c.eax);  // 0048A2FD push eax
    CallAt(c, 0x004895C0, 0x0048A303);  // 0048A2FE call 0x004895C0
    c.ebx = R32(0x921D04u);  // 0048A303 mov ebx, [0x00921D04]
    c.ebx = c.ebx + 0x9ACu;  // 0048A309 add ebx, 0x9AC
    c.ebp = c.eax;  // 0048A30F mov ebp, eax
    c.eax = R32(c.ebx + 0x8u);  // 0048A311 mov eax, [ebx+0x08]
    c.esp = c.esp + 0x14u;  // 0048A314 add esp, 0x14
    if (c.esi >= c.eax) {  // 0048A319 jb 0x0048A32A
        c.ecx = c.esi + 0x4u;  // 0048A31B lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 0048A31E push ecx
        c.edx = c.esi + 0x1u;  // 0048A31F lea edx, [esi+0x01]
        Push(c, c.edx);  // 0048A322 push edx
        c.ecx = c.ebx;  // 0048A323 mov ecx, ebx
        CallAt(c, 0x00015A90, 0x0048A32A);  // 0048A325 call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 0048A32A mov eax, [ebx]
    c.ecx = R32(c.ebp);  // 0048A32C mov ecx, [ebp]
    c.edi = c.esi * 4;  // 0048A32F lea edi, [esi*4]
    c.eax = c.eax + c.edi;  // 0048A336 add eax, edi
    W32(c.eax, c.ecx);  // 0048A338 mov [eax], ecx
    Push(c, 0x7FAC38u);  // 0048A33A push 0x7FAC38
    c.ecx = c.esp + 0x34u;  // 0048A33F lea ecx, [esp+0x34]
    CallAt(c, 0x0011EB50, 0x0048A348);  // 0048A343 call 0x0011EB50
    c.ebp = R32(0x921D04u);  // 0048A348 mov ebp, [0x00921D04]
    c.eax = R32(c.ebp + 0x9B4u);  // 0048A34E mov eax, [ebp+0x9B4]
    c.ebp = c.ebp + 0x9ACu;  // 0048A354 add ebp, 0x9AC
    c.ebx = 0u;  // 0048A35A xor ebx, ebx
    ua = c.esi; ub = c.eax;
    W32(c.esp + 0x28u, c.ebx);  // 0048A35E mov [esp+0x28], ebx
    if (ua >= ub) {  // 0048A362 jb 0x0048A373
        c.edx = c.esi + 0x4u;  // 0048A364 lea edx, [esi+0x04]
        Push(c, c.edx);  // 0048A367 push edx
        c.eax = c.esi + 0x1u;  // 0048A368 lea eax, [esi+0x01]
        Push(c, c.eax);  // 0048A36B push eax
        c.ecx = c.ebp;  // 0048A36C mov ecx, ebp
        CallAt(c, 0x00015A90, 0x0048A373);  // 0048A36E call 0x00015A90
    }
    c.ebp = R32(c.ebp);  // 0048A373 mov ebp, [ebp]
    Push(c, c.ecx);  // 0048A376 push ecx
    c.edx = c.esp + 0x34u;  // 0048A377 lea edx, [esp+0x34]
    c.ecx = c.esp;  // 0048A37B mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0048A37D mov [esp+0x14], esp
    Push(c, c.edx);  // 0048A381 push edx
    c.ebp = c.ebp + c.edi;  // 0048A382 add ebp, edi
    CallAt(c, 0x0011D5E0, 0x0048A389);  // 0048A384 call 0x0011D5E0
    c.eax = R32(c.ebp);  // 0048A389 mov eax, [ebp]
    Push(c, c.eax);  // 0048A38C push eax
    CallAt(c, R32(0x922C1Cu), 0x0048A393);  // 0048A38D call [0x00922C1C]
    c.esp = c.esp + 0x8u;  // 0048A393 add esp, 0x08
    c.ecx = c.esp + 0x30u;  // 0048A396 lea ecx, [esp+0x30]
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 0048A39A mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0048A3A7);  // 0048A3A2 call 0x0011D640
    c.ebp = R32(0x921D04u);  // 0048A3A7 mov ebp, [0x00921D04]
    c.eax = R32(c.ebp + 0x9B4u);  // 0048A3AD mov eax, [ebp+0x9B4]
    c.ebp = c.ebp + 0x9ACu;  // 0048A3B3 add ebp, 0x9AC
    if (c.esi >= c.eax) {  // 0048A3BB jb 0x0048A3CC
        c.ecx = c.esi + 0x4u;  // 0048A3BD lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 0048A3C0 push ecx
        c.edx = c.esi + 0x1u;  // 0048A3C1 lea edx, [esi+0x01]
        Push(c, c.edx);  // 0048A3C4 push edx
        c.ecx = c.ebp;  // 0048A3C5 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x0048A3CC);  // 0048A3C7 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 0048A3CC mov eax, [ebp]
    c.ecx = R32(0x8C62A0u);  // 0048A3CF mov ecx, [0x008C62A0]
    c.eax = c.eax + c.edi;  // 0048A3D5 add eax, edi
    c.eax = R32(c.eax);  // 0048A3D7 mov eax, [eax]
    c.ecx = c.ecx + 0x320u;  // 0048A3D9 add ecx, 0x320
    Push(c, c.ecx);  // 0048A3DF push ecx
    Push(c, c.eax);  // 0048A3E0 push eax
    CallAt(c, R32(0x922B94u), 0x0048A3E7);  // 0048A3E1 call [0x00922B94]
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x3Cu)));  // 0048A3E7 mov al, byte ptr [esp+0x3C]
    c.ebp = R32(0x921D04u);  // 0048A3EB mov ebp, [0x00921D04]
    c.ebp = c.ebp + 0x9ACu;  // 0048A3F1 add ebp, 0x9AC
    c.esp = c.esp + 0x8u;  // 0048A3F7 add esp, 0x08
    ua = (c.eax & 0xFF); ub = (c.ebx & 0xFF);
    c.eax = R32(c.ebp + 0x8u);  // 0048A3FC mov eax, [ebp+0x08]
    if (ua != ub) {  // 0048A3FF jz 0x0048A42A
        if (c.esi >= c.eax) {  // 0048A403 jb 0x0048A414
            c.edx = c.esi + 0x4u;  // 0048A405 lea edx, [esi+0x04]
            Push(c, c.edx);  // 0048A408 push edx
            c.eax = c.esi + 0x1u;  // 0048A409 lea eax, [esi+0x01]
            Push(c, c.eax);  // 0048A40C push eax
            c.ecx = c.ebp;  // 0048A40D mov ecx, ebp
            CallAt(c, 0x00015A90, 0x0048A414);  // 0048A40F call 0x00015A90
        }
        c.eax = R32(c.ebp);  // 0048A414 mov eax, [ebp]
        c.eax = c.eax + c.edi;  // 0048A417 add eax, edi
        c.eax = R32(c.eax);  // 0048A419 mov eax, [eax]
        Push(c, c.ecx);  // 0048A41B push ecx
        c.ecx = c.esp;  // 0048A41C mov ecx, esp
        W32(c.ecx, c.eax);  // 0048A41E mov [ecx], eax
        CallAt(c, 0x0012EF10, 0x0048A425);  // 0048A420 call 0x0012EF10
        W8(c.eax, uint8_t(0x1u));  // 0048A425 mov byte ptr [eax], 0x01
        goto loc_0048A450;  // 0048A428 jmp 0x0048A450
    }
    if (c.esi >= c.eax) {  // 0048A42C jb 0x0048A43D
        c.ecx = c.esi + 0x4u;  // 0048A42E lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 0048A431 push ecx
        c.edx = c.esi + 0x1u;  // 0048A432 lea edx, [esi+0x01]
        Push(c, c.edx);  // 0048A435 push edx
        c.ecx = c.ebp;  // 0048A436 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x0048A43D);  // 0048A438 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 0048A43D mov eax, [ebp]
    c.eax = c.eax + c.edi;  // 0048A440 add eax, edi
    c.eax = R32(c.eax);  // 0048A442 mov eax, [eax]
    Push(c, c.ecx);  // 0048A444 push ecx
    c.ecx = c.esp;  // 0048A445 mov ecx, esp
    W32(c.ecx, c.eax);  // 0048A447 mov [ecx], eax
    CallAt(c, 0x0012EF10, 0x0048A44E);  // 0048A449 call 0x0012EF10
    W8(c.eax, uint8_t((c.ebx & 0xFF)));  // 0048A44E mov byte ptr [eax], bl
loc_0048A450:
    c.ebp = R32(0x921D04u);  // 0048A450 mov ebp, [0x00921D04]
    c.eax = R32(c.ebp + 0x9B4u);  // 0048A456 mov eax, [ebp+0x9B4]
    c.ebp = c.ebp + 0x9ACu;  // 0048A45C add ebp, 0x9AC
    c.esp = c.esp + 0x4u;  // 0048A462 add esp, 0x04
    if (c.esi >= c.eax) {  // 0048A467 jb 0x0048A478
        c.eax = c.esi + 0x4u;  // 0048A469 lea eax, [esi+0x04]
        Push(c, c.eax);  // 0048A46C push eax
        c.ecx = c.esi + 0x1u;  // 0048A46D lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 0048A470 push ecx
        c.ecx = c.ebp;  // 0048A471 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x0048A478);  // 0048A473 call 0x00015A90
    }
    c.ebp = R32(c.ebp);  // 0048A478 mov ebp, [ebp]
    c.edx = c.esp + 0x30u;  // 0048A47B lea edx, [esp+0x30]
    Push(c, 0x7FA428u);  // 0048A47F push 0x7FA428
    Push(c, c.edx);  // 0048A484 push edx
    c.ebp = c.ebp + c.edi;  // 0048A485 add ebp, edi
    CallAt(c, 0x0011D890, 0x0048A48C);  // 0048A487 call 0x0011D890
    c.eax = R32(c.eax);  // 0048A48C mov eax, [eax]
    Push(c, c.eax);  // 0048A48E push eax
    c.eax = R32(c.ebp);  // 0048A48F mov eax, [ebp]
    Push(c, 0x6730AE8u);  // 0048A492 push 0x6730AE8
    Push(c, c.eax);  // 0048A497 push eax
    CallAt(c, R32(0x9221BCu), 0x0048A49E);  // 0048A498 call [0x009221BC]
    c.ebp = R32(0x921D04u);  // 0048A49E mov ebp, [0x00921D04]
    c.eax = R32(c.ebp + 0x9B4u);  // 0048A4A4 mov eax, [ebp+0x9B4]
    c.ebp = c.ebp + 0x9ACu;  // 0048A4AA add ebp, 0x9AC
    c.esp = c.esp + 0x14u;  // 0048A4B0 add esp, 0x14
    if (c.esi >= c.eax) {  // 0048A4B5 jb 0x0048A4C6
        c.ecx = c.esi + 0x4u;  // 0048A4B7 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 0048A4BA push ecx
        c.edx = c.esi + 0x1u;  // 0048A4BB lea edx, [esi+0x01]
        Push(c, c.edx);  // 0048A4BE push edx
        c.ecx = c.ebp;  // 0048A4BF mov ecx, ebp
        CallAt(c, 0x00015A90, 0x0048A4C6);  // 0048A4C1 call 0x00015A90
    }
    c.ebp = R32(c.ebp);  // 0048A4C6 mov ebp, [ebp]
    c.eax = c.esp + 0x30u;  // 0048A4C9 lea eax, [esp+0x30]
    Push(c, 0x7F9BA4u);  // 0048A4CD push 0x7F9BA4
    Push(c, c.eax);  // 0048A4D2 push eax
    c.ebp = c.ebp + c.edi;  // 0048A4D3 add ebp, edi
    CallAt(c, 0x0011D890, 0x0048A4DA);  // 0048A4D5 call 0x0011D890
    c.eax = R32(c.eax);  // 0048A4DA mov eax, [eax]
    c.ecx = R32(c.ebp);  // 0048A4DC mov ecx, [ebp]
    Push(c, c.eax);  // 0048A4DF push eax
    Push(c, 0x6730AE8u);  // 0048A4E0 push 0x6730AE8
    Push(c, c.ecx);  // 0048A4E5 push ecx
    CallAt(c, R32(0x9221BCu), 0x0048A4EC);  // 0048A4E6 call [0x009221BC]
    c.ebp = R32(0x921D04u);  // 0048A4EC mov ebp, [0x00921D04]
    c.eax = R32(c.ebp + 0x9B4u);  // 0048A4F2 mov eax, [ebp+0x9B4]
    c.ebp = c.ebp + 0x9ACu;  // 0048A4F8 add ebp, 0x9AC
    c.esp = c.esp + 0x14u;  // 0048A4FE add esp, 0x14
    if (c.esi >= c.eax) {  // 0048A503 jb 0x0048A514
        c.edx = c.esi + 0x4u;  // 0048A505 lea edx, [esi+0x04]
        Push(c, c.edx);  // 0048A508 push edx
        c.eax = c.esi + 0x1u;  // 0048A509 lea eax, [esi+0x01]
        Push(c, c.eax);  // 0048A50C push eax
        c.ecx = c.ebp;  // 0048A50D mov ecx, ebp
        CallAt(c, 0x00015A90, 0x0048A514);  // 0048A50F call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 0048A514 mov eax, [ebp]
    c.ecx = R32(c.eax + c.edi * 1);  // 0048A517 mov ecx, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 0048A51A add eax, edi
    Push(c, c.ecx);  // 0048A51C push ecx
    CallAt(c, 0x0011DB20, 0x0048A522);  // 0048A51D call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0048A522 add esp, 0x04
    if (c.eax == c.ebx) {  // 0048A527 jnz 0x0048A52E
        c.eax = 0x922E94u;  // 0048A529 mov eax, 0x922E94
    }
    Push(c, c.esi);  // 0048A52E push esi
    Push(c, 0x1B6CDu);  // 0048A52F push 0x1B6CD
    c.ecx = c.eax;  // 0048A534 mov ecx, eax
    CallAt(c, 0x0011EA10, 0x0048A53B);  // 0048A536 call 0x0011EA10
    c.ebp = R32(0x921D04u);  // 0048A53B mov ebp, [0x00921D04]
    c.eax = R32(c.ebp + 0x9B4u);  // 0048A541 mov eax, [ebp+0x9B4]
    c.ebp = c.ebp + 0x9ACu;  // 0048A547 add ebp, 0x9AC
    if (c.esi >= c.eax) {  // 0048A54F jb 0x0048A560
        c.edx = c.esi + 0x4u;  // 0048A551 lea edx, [esi+0x04]
        Push(c, c.edx);  // 0048A554 push edx
        c.eax = c.esi + 0x1u;  // 0048A555 lea eax, [esi+0x01]
        Push(c, c.eax);  // 0048A558 push eax
        c.ecx = c.ebp;  // 0048A559 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x0048A560);  // 0048A55B call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 0048A560 mov eax, [ebp]
    c.ecx = R32(c.eax + c.edi * 1);  // 0048A563 mov ecx, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 0048A566 add eax, edi
    Push(c, c.ecx);  // 0048A568 push ecx
    CallAt(c, 0x0011DB20, 0x0048A56E);  // 0048A569 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0048A56E add esp, 0x04
    if (c.eax == c.ebx) {  // 0048A573 jnz 0x0048A57A
        c.eax = 0x922E94u;  // 0048A575 mov eax, 0x922E94
    }
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 0048A57A mov byte ptr [esp+0x30], bl
    c.edx = R32(c.esp + 0x30u);  // 0048A57E mov edx, [esp+0x30]
    Push(c, c.edx);  // 0048A582 push edx
    Push(c, 0x19C98AF3u);  // 0048A583 push 0x19C98AF3
    c.ecx = c.eax;  // 0048A588 mov ecx, eax
    CallAt(c, 0x0011EA10, 0x0048A58F);  // 0048A58A call 0x0011EA10
    c.ebp = R32(0x921D04u);  // 0048A58F mov ebp, [0x00921D04]
    c.eax = R32(c.ebp + 0x9B4u);  // 0048A595 mov eax, [ebp+0x9B4]
    c.ebp = c.ebp + 0x9ACu;  // 0048A59B add ebp, 0x9AC
    if (c.esi >= c.eax) {  // 0048A5A3 jb 0x0048A5B4
        c.eax = c.esi + 0x4u;  // 0048A5A5 lea eax, [esi+0x04]
        Push(c, c.eax);  // 0048A5A8 push eax
        c.ecx = c.esi + 0x1u;  // 0048A5A9 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 0048A5AC push ecx
        c.ecx = c.ebp;  // 0048A5AD mov ecx, ebp
        CallAt(c, 0x00015A90, 0x0048A5B4);  // 0048A5AF call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 0048A5B4 mov eax, [ebp]
    c.edx = R32(c.eax + c.edi * 1);  // 0048A5B7 mov edx, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 0048A5BA add eax, edi
    Push(c, c.edx);  // 0048A5BC push edx
    CallAt(c, 0x0011DB20, 0x0048A5C2);  // 0048A5BD call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0048A5C2 add esp, 0x04
    if (c.eax == c.ebx) {  // 0048A5C7 jnz 0x0048A5CE
        c.eax = 0x922E94u;  // 0048A5C9 mov eax, 0x922E94
    }
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 0048A5CE mov byte ptr [esp+0x30], bl
    c.ecx = R32(c.esp + 0x30u);  // 0048A5D2 mov ecx, [esp+0x30]
    Push(c, c.ecx);  // 0048A5D6 push ecx
    Push(c, 0xC4DEF844u);  // 0048A5D7 push 0xC4DEF844
    c.ecx = c.eax;  // 0048A5DC mov ecx, eax
    CallAt(c, 0x0011EA10, 0x0048A5E3);  // 0048A5DE call 0x0011EA10
    c.ebp = R32(0x921D04u);  // 0048A5E3 mov ebp, [0x00921D04]
    c.eax = R32(c.ebp + 0x9B4u);  // 0048A5E9 mov eax, [ebp+0x9B4]
    c.ebp = c.ebp + 0x9ACu;  // 0048A5EF add ebp, 0x9AC
    if (c.esi >= c.eax) {  // 0048A5F7 jb 0x0048A606
        c.edx = c.esi + 0x4u;  // 0048A5F9 lea edx, [esi+0x04]
        Push(c, c.edx);  // 0048A5FC push edx
        c.esi = c.esi + 1u;  // 0048A5FD inc esi
        Push(c, c.esi);  // 0048A5FE push esi
        c.ecx = c.ebp;  // 0048A5FF mov ecx, ebp
        CallAt(c, 0x00015A90, 0x0048A606);  // 0048A601 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 0048A606 mov eax, [ebp]
    c.eax = c.eax + c.edi;  // 0048A609 add eax, edi
    c.eax = R32(c.eax);  // 0048A60B mov eax, [eax]
    Push(c, c.eax);  // 0048A60D push eax
    CallAt(c, 0x0011DB20, 0x0048A613);  // 0048A60E call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0048A613 add esp, 0x04
    if (c.eax == c.ebx) {  // 0048A618 jnz 0x0048A61F
        c.eax = 0x922E94u;  // 0048A61A mov eax, 0x922E94
    }
    SetLow8(c.ecx, uint32_t(R8(0x8C6268u)));  // 0048A61F mov cl, byte ptr [0x008C6268]
    W8(c.esp + 0x30u, uint8_t((c.ecx & 0xFF)));  // 0048A625 mov byte ptr [esp+0x30], cl
    c.edx = R32(c.esp + 0x30u);  // 0048A629 mov edx, [esp+0x30]
    Push(c, c.edx);  // 0048A62D push edx
    Push(c, 0x3BEA65u);  // 0048A62E push 0x3BEA65
    c.ecx = c.eax;  // 0048A633 mov ecx, eax
    CallAt(c, 0x0011EA10, 0x0048A63A);  // 0048A635 call 0x0011EA10
    c.ecx = R32(c.esp + 0x20u);  // 0048A63A mov ecx, [esp+0x20]
    c.edi = Pop(c);  // 0048A63E pop edi
    c.esi = Pop(c);  // 0048A63F pop esi
    c.ebp = Pop(c);  // 0048A640 pop ebp
    W32(c.fs_base, c.ecx);  // 0048A641 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0048A648 pop ebx
    c.esp = c.esp + 0x1Cu;  // 0048A649 add esp, 0x1C
    return Ret(c);  // 0048A64C ret
}

// BroLvl_oran_SpawnFlybyPlanes (0048A650): the texts flyby_plane_, flyby_planes; calls ScrString_AppendInt, BroLvl_oran_Call485240_C, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, BroLvl_oran_Call485140_C, ScrField_Default_E29137E5, ScriptString_FromText, ScriptString_Copy, ScriptString_Release; the script interface's 0x92222C, 0x922C1C; a loop; an SEH frame
void BroLvl_oran_SpawnFlybyPlanes(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 0048A650 mov eax, fs:[0x00000000]
    c.edx = R32(0x8C6234u);  // 0048A656 mov edx, [0x008C6234]
    Push(c, 0xFFFFFFFFu);  // 0048A65C push 0xFFFFFFFF
    Push(c, 0x341440u);  // 0048A65E push 0x341440
    Push(c, c.eax);  // 0048A663 push eax
    W32(c.fs_base, c.esp);  // 0048A664 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x38u;  // 0048A66B sub esp, 0x38
    Push(c, c.ebx);  // 0048A66E push ebx
    Push(c, c.ebp);  // 0048A66F push ebp
    Push(c, c.esi);  // 0048A670 push esi
    c.eax = 0u;  // 0048A671 xor eax, eax
    c.esi = 0u;  // 0048A673 xor esi, esi
    SetLow8(c.eax, (int32_t(c.edx) > 0) ? 1u : 0u);  // 0048A677 setnle al
    Push(c, c.edi);  // 0048A67A push edi
    if (c.eax == 0) goto loc_0048AAA0;  // 0048A67D jz 0x0048AAA0
loc_0048A683:
    Push(c, 0x2u);  // 0048A683 push 0x02
    CallAt(c, R32(0x92222Cu), 0x0048A68B);  // 0048A685 call [0x0092222C]
    LoadSS(c, 0, R32(0x7FAC34u));  // 0048A68B movss xmm0, dword ptr [0x007FAC34]
    c.esp = c.esp + 0x4u;  // 0048A693 add esp, 0x04
    c.esp = c.esp - 0xCu;  // 0048A696 sub esp, 0x0C
    if (c.eax != 0) {  // 0048A69B jz 0x0048A7A6
        W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0048A6A1 movss [esp+0x3C], xmm0
        LoadSS(c, 0, R32(0x7FAC30u));  // 0048A6A7 movss xmm0, dword ptr [0x007FAC30]
        c.ecx = R32(c.esp + 0x3Cu);  // 0048A6AF mov ecx, [esp+0x3C]
        c.eax = c.esp;  // 0048A6B3 mov eax, esp
        W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0048A6B5 movss [esp+0x40], xmm0
        LoadSS(c, 0, R32(0x7FAC2Cu));  // 0048A6BB movss xmm0, dword ptr [0x007FAC2C]
        c.edx = R32(c.esp + 0x40u);  // 0048A6C3 mov edx, [esp+0x40]
        W32(c.eax, c.ecx);  // 0048A6C7 mov [eax], ecx
        W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0048A6C9 movss [esp+0x44], xmm0
        c.ecx = R32(c.esp + 0x44u);  // 0048A6CF mov ecx, [esp+0x44]
        Push(c, c.ecx);  // 0048A6D3 push ecx
        W32(c.eax + 0x4u, c.edx);  // 0048A6D4 mov [eax+0x04], edx
        c.edx = c.esp;  // 0048A6D7 mov edx, esp
        W32(c.esp + 0x34u, c.esp);  // 0048A6D9 mov [esp+0x34], esp
        Push(c, c.esi);  // 0048A6DD push esi
        Push(c, 0x7FAC60u);  // 0048A6DE push 0x7FAC60
        Push(c, c.edx);  // 0048A6E3 push edx
        W32(c.eax + 0x8u, c.ecx);  // 0048A6E4 mov [eax+0x08], ecx
        CallAt(c, 0x0011A7D0, 0x0048A6EC);  // 0048A6E7 call 0x0011A7D0
        c.eax = c.esp + 0x44u;  // 0048A6EC lea eax, [esp+0x44]
        c.esp = c.esp + 0xCu;  // 0048A6F0 add esp, 0x0C
        Push(c, c.eax);  // 0048A6F3 push eax
        CallAt(c, 0x004895C0, 0x0048A6F9);  // 0048A6F4 call 0x004895C0
        c.ebp = R32(0x921D04u);  // 0048A6F9 mov ebp, [0x00921D04]
        c.ebp = c.ebp + 0x9D8u;  // 0048A6FF add ebp, 0x9D8
        c.ebx = c.eax;  // 0048A705 mov ebx, eax
        c.eax = R32(c.ebp + 0x8u);  // 0048A707 mov eax, [ebp+0x08]
        c.esp = c.esp + 0x14u;  // 0048A70A add esp, 0x14
        if (c.esi >= c.eax) {  // 0048A70F jb 0x0048A720
            c.ecx = c.esi + 0x4u;  // 0048A711 lea ecx, [esi+0x04]
            Push(c, c.ecx);  // 0048A714 push ecx
            c.edx = c.esi + 0x1u;  // 0048A715 lea edx, [esi+0x01]
            Push(c, c.edx);  // 0048A718 push edx
            c.ecx = c.ebp;  // 0048A719 mov ecx, ebp
            CallAt(c, 0x00015A90, 0x0048A720);  // 0048A71B call 0x00015A90
        }
        c.eax = R32(c.ebp);  // 0048A720 mov eax, [ebp]
        c.ecx = R32(c.ebx);  // 0048A723 mov ecx, [ebx]
        c.edi = c.esi * 4;  // 0048A725 lea edi, [esi*4]
        c.eax = c.eax + c.edi;  // 0048A72C add eax, edi
        W32(c.eax, c.ecx);  // 0048A72E mov [eax], ecx
        c.ebp = R32(0x921D04u);  // 0048A730 mov ebp, [0x00921D04]
        c.eax = R32(c.ebp + 0x9E0u);  // 0048A736 mov eax, [ebp+0x9E0]
        c.ebp = c.ebp + 0x9D8u;  // 0048A73C add ebp, 0x9D8
        if (c.esi >= c.eax) {  // 0048A744 jb 0x0048A755
            c.edx = c.esi + 0x4u;  // 0048A746 lea edx, [esi+0x04]
            Push(c, c.edx);  // 0048A749 push edx
            c.eax = c.esi + 0x1u;  // 0048A74A lea eax, [esi+0x01]
            Push(c, c.eax);  // 0048A74D push eax
            c.ecx = c.ebp;  // 0048A74E mov ecx, ebp
            CallAt(c, 0x00015A90, 0x0048A755);  // 0048A750 call 0x00015A90
        }
        c.eax = R32(c.ebp);  // 0048A755 mov eax, [ebp]
        c.eax = c.eax + c.edi;  // 0048A758 add eax, edi
        c.eax = R32(c.eax);  // 0048A75A mov eax, [eax]
        Push(c, c.eax);  // 0048A75C push eax
        CallAt(c, 0x0011DB20, 0x0048A762);  // 0048A75D call 0x0011DB20
        c.ebp = c.eax;  // 0048A762 mov ebp, eax
        c.esp = c.esp + 0x4u;  // 0048A764 add esp, 0x04
        if (c.ebp == 0) {  // 0048A769 jnz 0x0048A770
            c.ebp = 0x922E94u;  // 0048A76B mov ebp, 0x922E94
        }
        Push(c, 0x3BEA65u);  // 0048A770 push 0x3BEA65
        c.ecx = c.ebp;  // 0048A775 mov ecx, ebp
        CallAt(c, 0x0011DB70, 0x0048A77C);  // 0048A777 call 0x0011DB70
        if (c.eax == 0) {  // 0048A77E jnz 0x0048A79B
            SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0048A780 mov cl, byte ptr [0x00922ED0]
            W8(c.esp + 0x14u, uint8_t((c.ecx & 0xFF)));  // 0048A786 mov byte ptr [esp+0x14], cl
            c.edx = R32(c.esp + 0x14u);  // 0048A78A mov edx, [esp+0x14]
            Push(c, c.edx);  // 0048A78E push edx
            Push(c, 0x3BEA65u);  // 0048A78F push 0x3BEA65
            c.ecx = c.ebp;  // 0048A794 mov ecx, ebp
            CallAt(c, 0x0011EA10, 0x0048A79B);  // 0048A796 call 0x0011EA10
        }
        SetLow8(c.ecx, uint32_t(R8(0x8C6268u)));  // 0048A79B mov cl, byte ptr [0x008C6268]
        goto loc_0048A8A6;  // 0048A7A1 jmp 0x0048A8A6
    }
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0048A7A6 movss [esp+0x48], xmm0
    LoadSS(c, 0, R32(0x7FAC30u));  // 0048A7AC movss xmm0, dword ptr [0x007FAC30]
    c.eax = R32(c.esp + 0x48u);  // 0048A7B4 mov eax, [esp+0x48]
    c.edx = c.esp;  // 0048A7B8 mov edx, esp
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0048A7BA movss [esp+0x4C], xmm0
    c.ecx = R32(c.esp + 0x4Cu);  // 0048A7C0 mov ecx, [esp+0x4C]
    LoadSS(c, 0, R32(0x7FAC2Cu));  // 0048A7C4 movss xmm0, dword ptr [0x007FAC2C]
    Push(c, c.ecx);  // 0048A7CC push ecx
    W32(c.edx, c.eax);  // 0048A7CD mov [edx], eax
    W32(c.edx + 0x4u, c.ecx);  // 0048A7CF mov [edx+0x04], ecx
    c.ecx = c.esp;  // 0048A7D2 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 0048A7D4 mov [esp+0x34], esp
    Push(c, c.esi);  // 0048A7D8 push esi
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 0048A7D9 movss [esp+0x58], xmm0
    c.eax = R32(c.esp + 0x58u);  // 0048A7DF mov eax, [esp+0x58]
    Push(c, 0x7FAC60u);  // 0048A7E3 push 0x7FAC60
    Push(c, c.ecx);  // 0048A7E8 push ecx
    W32(c.edx + 0x8u, c.eax);  // 0048A7E9 mov [edx+0x08], eax
    CallAt(c, 0x0011A7D0, 0x0048A7F1);  // 0048A7EC call 0x0011A7D0
    c.edx = c.esp + 0x48u;  // 0048A7F1 lea edx, [esp+0x48]
    c.esp = c.esp + 0xCu;  // 0048A7F5 add esp, 0x0C
    Push(c, c.edx);  // 0048A7F8 push edx
    CallAt(c, 0x004892B0, 0x0048A7FE);  // 0048A7F9 call 0x004892B0
    c.ebp = R32(0x921D04u);  // 0048A7FE mov ebp, [0x00921D04]
    c.ebp = c.ebp + 0x9D8u;  // 0048A804 add ebp, 0x9D8
    c.ebx = c.eax;  // 0048A80A mov ebx, eax
    c.eax = R32(c.ebp + 0x8u);  // 0048A80C mov eax, [ebp+0x08]
    c.esp = c.esp + 0x14u;  // 0048A80F add esp, 0x14
    if (c.esi >= c.eax) {  // 0048A814 jb 0x0048A825
        c.eax = c.esi + 0x4u;  // 0048A816 lea eax, [esi+0x04]
        Push(c, c.eax);  // 0048A819 push eax
        c.ecx = c.esi + 0x1u;  // 0048A81A lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 0048A81D push ecx
        c.ecx = c.ebp;  // 0048A81E mov ecx, ebp
        CallAt(c, 0x00015A90, 0x0048A825);  // 0048A820 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 0048A825 mov eax, [ebp]
    c.edx = R32(c.ebx);  // 0048A828 mov edx, [ebx]
    c.edi = c.esi * 4;  // 0048A82A lea edi, [esi*4]
    c.eax = c.eax + c.edi;  // 0048A831 add eax, edi
    W32(c.eax, c.edx);  // 0048A833 mov [eax], edx
    c.ebp = R32(0x921D04u);  // 0048A835 mov ebp, [0x00921D04]
    c.eax = R32(c.ebp + 0x9E0u);  // 0048A83B mov eax, [ebp+0x9E0]
    c.ebp = c.ebp + 0x9D8u;  // 0048A841 add ebp, 0x9D8
    if (c.esi >= c.eax) {  // 0048A849 jb 0x0048A85A
        c.eax = c.esi + 0x4u;  // 0048A84B lea eax, [esi+0x04]
        Push(c, c.eax);  // 0048A84E push eax
        c.ecx = c.esi + 0x1u;  // 0048A84F lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 0048A852 push ecx
        c.ecx = c.ebp;  // 0048A853 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x0048A85A);  // 0048A855 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 0048A85A mov eax, [ebp]
    c.eax = c.eax + c.edi;  // 0048A85D add eax, edi
    c.eax = R32(c.eax);  // 0048A85F mov eax, [eax]
    Push(c, c.eax);  // 0048A861 push eax
    CallAt(c, 0x0011DB20, 0x0048A867);  // 0048A862 call 0x0011DB20
    c.ebp = c.eax;  // 0048A867 mov ebp, eax
    c.esp = c.esp + 0x4u;  // 0048A869 add esp, 0x04
    if (c.ebp == 0) {  // 0048A86E jnz 0x0048A875
        c.ebp = 0x922E94u;  // 0048A870 mov ebp, 0x922E94
    }
    Push(c, 0x3BEA65u);  // 0048A875 push 0x3BEA65
    c.ecx = c.ebp;  // 0048A87A mov ecx, ebp
    CallAt(c, 0x0011DB70, 0x0048A881);  // 0048A87C call 0x0011DB70
    if (c.eax == 0) {  // 0048A883 jnz 0x0048A8A0
        SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 0048A885 mov dl, byte ptr [0x00922ED0]
        W8(c.esp + 0x18u, uint8_t((c.edx & 0xFF)));  // 0048A88B mov byte ptr [esp+0x18], dl
        c.eax = R32(c.esp + 0x18u);  // 0048A88F mov eax, [esp+0x18]
        Push(c, c.eax);  // 0048A893 push eax
        Push(c, 0x3BEA65u);  // 0048A894 push 0x3BEA65
        c.ecx = c.ebp;  // 0048A899 mov ecx, ebp
        CallAt(c, 0x0011EA10, 0x0048A8A0);  // 0048A89B call 0x0011EA10
    }
    SetLow8(c.ecx, uint32_t(R8(0x921D18u)));  // 0048A8A0 mov cl, byte ptr [0x00921D18]
loc_0048A8A6:
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0048A8A6 mov byte ptr [eax], cl
    c.ebp = R32(0x921D04u);  // 0048A8A8 mov ebp, [0x00921D04]
    c.eax = R32(c.ebp + 0x9E0u);  // 0048A8AE mov eax, [ebp+0x9E0]
    c.ebp = c.ebp + 0x9D8u;  // 0048A8B4 add ebp, 0x9D8
    if (c.esi >= c.eax) {  // 0048A8BC jb 0x0048A8CD
        c.edx = c.esi + 0x4u;  // 0048A8BE lea edx, [esi+0x04]
        Push(c, c.edx);  // 0048A8C1 push edx
        c.eax = c.esi + 0x1u;  // 0048A8C2 lea eax, [esi+0x01]
        Push(c, c.eax);  // 0048A8C5 push eax
        c.ecx = c.ebp;  // 0048A8C6 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x0048A8CD);  // 0048A8C8 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 0048A8CD mov eax, [ebp]
    c.eax = c.eax + c.edi;  // 0048A8D0 add eax, edi
    c.eax = R32(c.eax);  // 0048A8D2 mov eax, [eax]
    Push(c, c.ecx);  // 0048A8D4 push ecx
    c.ecx = c.esp;  // 0048A8D5 mov ecx, esp
    W32(c.ecx, c.eax);  // 0048A8D7 mov [ecx], eax
    CallAt(c, 0x0012EF10, 0x0048A8DE);  // 0048A8D9 call 0x0012EF10
    c.esp = c.esp + 0x4u;  // 0048A8DE add esp, 0x04
    Push(c, 0x7FA8A8u);  // 0048A8E1 push 0x7FA8A8
    c.ecx = c.esp + 0x14u;  // 0048A8E6 lea ecx, [esp+0x14]
    W8(c.eax, uint8_t(0x0u));  // 0048A8EA mov byte ptr [eax], 0x00
    CallAt(c, 0x0011EB50, 0x0048A8F2);  // 0048A8ED call 0x0011EB50
    c.ebp = R32(0x921D04u);  // 0048A8F2 mov ebp, [0x00921D04]
    c.eax = R32(c.ebp + 0x9E0u);  // 0048A8F8 mov eax, [ebp+0x9E0]
    c.ebp = c.ebp + 0x9D8u;  // 0048A8FE add ebp, 0x9D8
    ua = c.esi; ub = c.eax;
    W32(c.esp + 0x50u, 0x0u);  // 0048A906 mov dword ptr [esp+0x50], 0x00
    if (ua >= ub) {  // 0048A90E jb 0x0048A91F
        c.ecx = c.esi + 0x4u;  // 0048A910 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 0048A913 push ecx
        c.edx = c.esi + 0x1u;  // 0048A914 lea edx, [esi+0x01]
        Push(c, c.edx);  // 0048A917 push edx
        c.ecx = c.ebp;  // 0048A918 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x0048A91F);  // 0048A91A call 0x00015A90
    }
    c.ebp = R32(c.ebp);  // 0048A91F mov ebp, [ebp]
    Push(c, c.ecx);  // 0048A922 push ecx
    c.eax = c.esp + 0x14u;  // 0048A923 lea eax, [esp+0x14]
    c.ecx = c.esp;  // 0048A927 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0048A929 mov [esp+0x28], esp
    Push(c, c.eax);  // 0048A92D push eax
    c.ebp = c.ebp + c.edi;  // 0048A92E add ebp, edi
    CallAt(c, 0x0011D5E0, 0x0048A935);  // 0048A930 call 0x0011D5E0
    c.ecx = R32(c.ebp);  // 0048A935 mov ecx, [ebp]
    Push(c, c.ecx);  // 0048A938 push ecx
    CallAt(c, R32(0x922C1Cu), 0x0048A93F);  // 0048A939 call [0x00922C1C]
    c.esp = c.esp + 0x8u;  // 0048A93F add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0048A942 lea ecx, [esp+0x10]
    W32(c.esp + 0x50u, 0xFFFFFFFFu);  // 0048A946 mov dword ptr [esp+0x50], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0048A953);  // 0048A94E call 0x0011D640
    c.ebp = R32(0x921D04u);  // 0048A953 mov ebp, [0x00921D04]
    c.eax = R32(c.ebp + 0x9E0u);  // 0048A959 mov eax, [ebp+0x9E0]
    c.ebp = c.ebp + 0x9D8u;  // 0048A95F add ebp, 0x9D8
    if (c.esi >= c.eax) {  // 0048A967 jb 0x0048A978
        c.edx = c.esi + 0x4u;  // 0048A969 lea edx, [esi+0x04]
        Push(c, c.edx);  // 0048A96C push edx
        c.eax = c.esi + 0x1u;  // 0048A96D lea eax, [esi+0x01]
        Push(c, c.eax);  // 0048A970 push eax
        c.ecx = c.ebp;  // 0048A971 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x0048A978);  // 0048A973 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 0048A978 mov eax, [ebp]
    c.eax = c.eax + c.edi;  // 0048A97B add eax, edi
    c.eax = R32(c.eax);  // 0048A97D mov eax, [eax]
    Push(c, c.eax);  // 0048A97F push eax
    CallAt(c, 0x0011DB20, 0x0048A985);  // 0048A980 call 0x0011DB20
    c.ebp = c.eax;  // 0048A985 mov ebp, eax
    c.esp = c.esp + 0x4u;  // 0048A987 add esp, 0x04
    if (c.ebp == 0) {  // 0048A98C jnz 0x0048A993
        c.ebp = 0x922E94u;  // 0048A98E mov ebp, 0x922E94
    }
    Push(c, 0x1B6CDu);  // 0048A993 push 0x1B6CD
    c.ecx = c.ebp;  // 0048A998 mov ecx, ebp
    CallAt(c, 0x0011DB70, 0x0048A99F);  // 0048A99A call 0x0011DB70
    if (c.eax == 0) {  // 0048A9A1 jnz 0x0048A9B5
        c.eax = R32(0x922EC0u);  // 0048A9A3 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0048A9A8 push eax
        Push(c, 0x1B6CDu);  // 0048A9A9 push 0x1B6CD
        c.ecx = c.ebp;  // 0048A9AE mov ecx, ebp
        CallAt(c, 0x0011EA10, 0x0048A9B5);  // 0048A9B0 call 0x0011EA10
    }
    W32(c.eax, c.esi);  // 0048A9B5 mov [eax], esi
    c.ebp = R32(0x921D04u);  // 0048A9B7 mov ebp, [0x00921D04]
    c.eax = R32(c.ebp + 0x9E0u);  // 0048A9BD mov eax, [ebp+0x9E0]
    c.ebp = c.ebp + 0x9D8u;  // 0048A9C3 add ebp, 0x9D8
    if (c.esi >= c.eax) {  // 0048A9CB jb 0x0048A9DC
        c.ecx = c.esi + 0x4u;  // 0048A9CD lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 0048A9D0 push ecx
        c.edx = c.esi + 0x1u;  // 0048A9D1 lea edx, [esi+0x01]
        Push(c, c.edx);  // 0048A9D4 push edx
        c.ecx = c.ebp;  // 0048A9D5 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x0048A9DC);  // 0048A9D7 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 0048A9DC mov eax, [ebp]
    c.eax = c.eax + c.edi;  // 0048A9DF add eax, edi
    c.eax = R32(c.eax);  // 0048A9E1 mov eax, [eax]
    Push(c, c.eax);  // 0048A9E3 push eax
    CallAt(c, 0x0011DB20, 0x0048A9E9);  // 0048A9E4 call 0x0011DB20
    c.ebp = c.eax;  // 0048A9E9 mov ebp, eax
    c.esp = c.esp + 0x4u;  // 0048A9EB add esp, 0x04
    if (c.ebp == 0) {  // 0048A9F0 jnz 0x0048A9F7
        c.ebp = 0x922E94u;  // 0048A9F2 mov ebp, 0x922E94
    }
    Push(c, 0x19C98AF3u);  // 0048A9F7 push 0x19C98AF3
    c.ecx = c.ebp;  // 0048A9FC mov ecx, ebp
    CallAt(c, 0x0011DB70, 0x0048AA03);  // 0048A9FE call 0x0011DB70
    if (c.eax == 0) {  // 0048AA05 jnz 0x0048AA21
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0048AA07 mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x1Cu, uint8_t((c.eax & 0xFF)));  // 0048AA0C mov byte ptr [esp+0x1C], al
        c.ecx = R32(c.esp + 0x1Cu);  // 0048AA10 mov ecx, [esp+0x1C]
        Push(c, c.ecx);  // 0048AA14 push ecx
        Push(c, 0x19C98AF3u);  // 0048AA15 push 0x19C98AF3
        c.ecx = c.ebp;  // 0048AA1A mov ecx, ebp
        CallAt(c, 0x0011EA10, 0x0048AA21);  // 0048AA1C call 0x0011EA10
    }
    W8(c.eax, uint8_t(0x0u));  // 0048AA21 mov byte ptr [eax], 0x00
    c.ebp = R32(0x921D04u);  // 0048AA24 mov ebp, [0x00921D04]
    c.eax = R32(c.ebp + 0x9E0u);  // 0048AA2A mov eax, [ebp+0x9E0]
    c.ebp = c.ebp + 0x9D8u;  // 0048AA30 add ebp, 0x9D8
    if (c.esi >= c.eax) {  // 0048AA38 jb 0x0048AA49
        c.edx = c.esi + 0x4u;  // 0048AA3A lea edx, [esi+0x04]
        Push(c, c.edx);  // 0048AA3D push edx
        c.eax = c.esi + 0x1u;  // 0048AA3E lea eax, [esi+0x01]
        Push(c, c.eax);  // 0048AA41 push eax
        c.ecx = c.ebp;  // 0048AA42 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x0048AA49);  // 0048AA44 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 0048AA49 mov eax, [ebp]
    c.eax = c.eax + c.edi;  // 0048AA4C add eax, edi
    c.eax = R32(c.eax);  // 0048AA4E mov eax, [eax]
    Push(c, c.eax);  // 0048AA50 push eax
    CallAt(c, 0x0011DB20, 0x0048AA56);  // 0048AA51 call 0x0011DB20
    c.edi = c.eax;  // 0048AA56 mov edi, eax
    c.esp = c.esp + 0x4u;  // 0048AA58 add esp, 0x04
    if (c.edi == 0) {  // 0048AA5D jnz 0x0048AA64
        c.edi = 0x922E94u;  // 0048AA5F mov edi, 0x922E94
    }
    Push(c, 0xC4DEF844u);  // 0048AA64 push 0xC4DEF844
    c.ecx = c.edi;  // 0048AA69 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0048AA70);  // 0048AA6B call 0x0011DB70
    if (c.eax == 0) {  // 0048AA72 jnz 0x0048AA8F
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0048AA74 mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x20u, uint8_t((c.ecx & 0xFF)));  // 0048AA7A mov byte ptr [esp+0x20], cl
        c.edx = R32(c.esp + 0x20u);  // 0048AA7E mov edx, [esp+0x20]
        Push(c, c.edx);  // 0048AA82 push edx
        Push(c, 0xC4DEF844u);  // 0048AA83 push 0xC4DEF844
        c.ecx = c.edi;  // 0048AA88 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0048AA8F);  // 0048AA8A call 0x0011EA10
    }
    W8(c.eax, uint8_t(0x0u));  // 0048AA8F mov byte ptr [eax], 0x00
    c.eax = R32(0x8C6234u);  // 0048AA92 mov eax, [0x008C6234]
    c.esi = c.esi + 1u;  // 0048AA97 inc esi
    if (int32_t(c.esi) < int32_t(c.eax)) goto loc_0048A683;  // 0048AA9A jl 0x0048A683
loc_0048AAA0:
    c.ecx = R32(c.esp + 0x48u);  // 0048AAA0 mov ecx, [esp+0x48]
    c.edi = Pop(c);  // 0048AAA4 pop edi
    c.esi = Pop(c);  // 0048AAA5 pop esi
    c.ebp = Pop(c);  // 0048AAA6 pop ebp
    W32(c.fs_base, c.ecx);  // 0048AAA7 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0048AAAE pop ebx
    c.esp = c.esp + 0x44u;  // 0048AAAF add esp, 0x44
    return Ret(c);  // 0048AAB2 ret
}

// BroLvl_oran_Event7FlakSetup (0048B5F0): the texts trigger_event7_on_flak; calls ScriptString_FromText, ScriptString_Release, ScrField_19C98AF3_ORAN, BroLvl_oran_ReserveEntries24, Vector24_At_ORAN, DynArray_ReserveIntNeg1_PROLOGUE, BroLvl_oran_StartThread489870_Default, ScrField_16257847_ORAN, ScrField_E3889522_ORAN, ScrString_AppendInt, ScrIface_Jump9E8, ScriptKeyTable_GetString, ScriptString_Assign, BroLvl_oran_StukaSpitFlybys, DynArray_Resize, BroLvl_prologue_DynArray_At_Resize, ScrField_C4DEF844_ORAN, BroLvl_prologue_DynArrayIntNeg1_At, BroLvl_oran_GetEntKeyD5C6FAD0, Scr_AddThreadImport, Scr_Free; the script interface's 0x9223C4, 0x9221C4, 0x922530, 0x92222C, 0x922928, 0x92216C, 0x922214, 0x922210; a loop; an SEH frame
void BroLvl_oran_Event7FlakSetup(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0048B5F0 push 0xFFFFFFFF
    Push(c, 0x3414DDu);  // 0048B5F2 push 0x3414DD
    c.eax = R32(c.fs_base);  // 0048B5F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0048B5FD push eax
    W32(c.fs_base, c.esp);  // 0048B5FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x4Cu;  // 0048B605 sub esp, 0x4C
    Push(c, c.ebx);  // 0048B608 push ebx
    Push(c, c.ebp);  // 0048B609 push ebp
    Push(c, c.esi);  // 0048B60A push esi
    Push(c, c.edi);  // 0048B60B push edi
    c.ebp = 0u;  // 0048B60C xor ebp, ebp
    W32(c.esp + 0x64u, c.ebp);  // 0048B60E mov [esp+0x64], ebp
    CallAt(c, R32(0x9223C4u), 0x0048B618);  // 0048B612 call [0x009223C4]
    W32(c.esp + 0x14u, c.eax);  // 0048B618 mov [esp+0x14], eax
    c.eax = c.esp + 0x1Cu;  // 0048B61C lea eax, [esp+0x1C]
    c.ecx = 0x10u;  // 0048B620 mov ecx, 0x10
loc_0048B625:
    c.edx = R32(0x922EC0u);  // 0048B625 mov edx, [0x00922EC0]
    W32(c.eax, c.edx);  // 0048B62B mov [eax], edx
    c.eax = c.eax + 0x4u;  // 0048B62D add eax, 0x04
    c.ecx = c.ecx - 1u;  // 0048B630 dec ecx
    if (c.ecx != 0) goto loc_0048B625;  // 0048B631 jnz 0x0048B625
    Push(c, 0x7FAC74u);  // 0048B633 push 0x7FAC74
    c.ecx = c.esp + 0x1Cu;  // 0048B638 lea ecx, [esp+0x1C]
    W32(c.esp + 0x14u, c.ebp);  // 0048B63C mov [esp+0x14], ebp
    CallAt(c, 0x0011EB50, 0x0048B645);  // 0048B640 call 0x0011EB50
    Push(c, c.ebp);  // 0048B645 push ebp
    Push(c, c.ebp);  // 0048B646 push ebp
    Push(c, c.ebp);  // 0048B647 push ebp
    c.eax = c.esp + 0x24u;  // 0048B648 lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 0048B64C push 0xD786B4C
    Push(c, c.eax);  // 0048B651 push eax
    W8(c.esp + 0x78u, uint8_t(0x1u));  // 0048B652 mov byte ptr [esp+0x78], 0x01
    CallAt(c, R32(0x9221C4u), 0x0048B65D);  // 0048B657 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0048B65D add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 0048B660 lea ecx, [esp+0x18]
    c.esi = c.eax;  // 0048B664 mov esi, eax
    W8(c.esp + 0x64u, uint8_t(0x0u));  // 0048B666 mov byte ptr [esp+0x64], 0x00
    CallAt(c, 0x0011D640, 0x0048B670);  // 0048B66B call 0x0011D640
    c.ecx = R32(0x921D04u);  // 0048B670 mov ecx, [0x00921D04]
    c.eax = R32(c.ecx + 0x7F8u);  // 0048B676 mov eax, [ecx+0x7F8]
    Push(c, c.eax);  // 0048B67C push eax
    Push(c, c.esi);  // 0048B67D push esi
    CallAt(c, R32(0x922530u), 0x0048B684);  // 0048B67E call [0x00922530]
    c.esp = c.esp + 0x8u;  // 0048B684 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_0048BB6D;  // 0048B689 jz 0x0048BB6D
    c.esi = R32(c.esp + 0x70u);  // 0048B68F mov esi, [esp+0x70]
    Push(c, c.ecx);  // 0048B693 push ecx
    c.eax = c.esp;  // 0048B694 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0048B696 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 0048B69A mov [eax], esi
    CallAt(c, 0x004702E0, 0x0048B6A1);  // 0048B69C call 0x004702E0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0048B6A1 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0048B6A3 add esp, 0x04
    if ((c.ecx & 0xFF) == 0x1u) goto loc_0048BB6D;  // 0048B6A9 jz 0x0048BB6D
    c.ecx = R32(0x921D04u);  // 0048B6AF mov ecx, [0x00921D04]
    c.edi = R32(c.ecx + 0x8ECu);  // 0048B6B5 mov edi, [ecx+0x8EC]
    c.eax = 0u;  // 0048B6BB xor eax, eax
    c.ebx = 0u;  // 0048B6BD xor ebx, ebx
    SetLow8(c.eax, (int32_t(c.edi) > int32_t(c.ebp)) ? 1u : 0u);  // 0048B6C1 setnle al
    if (c.eax == c.ebp) goto loc_0048B741;  // 0048B6C6 jz 0x0048B741
    goto loc_0048B6D0;  // 0048B6C8 jmp 0x0048B6D0
loc_0048B6D0:
    c.eax = R32(c.ecx + 0x8ECu);  // 0048B6D0 mov eax, [ecx+0x8EC]
    ua = c.ebx; ub = c.eax;
    c.edi = c.ecx + 0x8E4u;  // 0048B6D8 lea edi, [ecx+0x8E4]
    if (ua >= ub) {  // 0048B6DE jb 0x0048B6F5
        c.eax = c.ebx + 0x1u;  // 0048B6E0 lea eax, [ebx+0x01]
        c.edx = c.eax + 0x3u;  // 0048B6E3 lea edx, [eax+0x03]
        Push(c, c.edx);  // 0048B6E6 push edx
        Push(c, c.eax);  // 0048B6E7 push eax
        c.ecx = c.edi;  // 0048B6E8 mov ecx, edi
        CallAt(c, 0x004B1AD0, 0x0048B6EF);  // 0048B6EA call 0x004B1AD0
        c.ecx = R32(0x921D04u);  // 0048B6EF mov ecx, [0x00921D04]
    }
    c.eax = R32(c.edi);  // 0048B6F5 mov eax, [edi]
    c.edx = R32(0x8C6248u);  // 0048B6F7 mov edx, [0x008C6248]
    c.edi = R32(c.esp + 0x14u);  // 0048B6FD mov edi, [esp+0x14]
    c.eax = c.eax + c.ebp;  // 0048B701 add eax, ebp
    c.eax = R32(c.eax + 0x10u);  // 0048B703 mov eax, [eax+0x10]
    c.eax = c.eax + c.edx;  // 0048B706 add eax, edx
    c.edx = 0u;  // 0048B708 xor edx, edx
    SetLow8(c.edx, (int32_t(c.edi) > int32_t(c.eax)) ? 1u : 0u);  // 0048B70C setnle dl
    c.eax = c.edx;  // 0048B70F mov eax, edx
    if (c.eax != 0) {  // 0048B713 jz 0x0048B722
        c.eax = R32(c.esp + 0x10u);  // 0048B715 mov eax, [esp+0x10]
        W32(c.esp + c.eax * 4 + 0x1Cu, c.ebx);  // 0048B719 mov [esp+eax*4+0x1C], ebx
        c.eax = c.eax + 1u;  // 0048B71D inc eax
        W32(c.esp + 0x10u, c.eax);  // 0048B71E mov [esp+0x10], eax
    }
    c.eax = R32(c.ecx + 0x8ECu);  // 0048B722 mov eax, [ecx+0x8EC]
    c.edx = 0u;  // 0048B728 xor edx, edx
    c.ebx = c.ebx + 1u;  // 0048B72A inc ebx
    c.ebp = c.ebp + 0x18u;  // 0048B72B add ebp, 0x18
    SetLow8(c.edx, (int32_t(c.ebx) < int32_t(c.eax)) ? 1u : 0u);  // 0048B730 setl dl
    c.eax = c.edx;  // 0048B733 mov eax, edx
    if (c.eax != 0) goto loc_0048B6D0;  // 0048B737 jnz 0x0048B6D0
    c.eax = R32(c.esp + 0x10u);  // 0048B739 mov eax, [esp+0x10]
    if (c.eax != 0) goto loc_0048B74C;  // 0048B73F jnz 0x0048B74C
loc_0048B741:
    c.eax = R32(c.esp + 0x74u);  // 0048B741 mov eax, [esp+0x74]
    ua = c.eax; ub = 0;  // 0048B745 test eax, eax
    goto loc_0048BB73;  // 0048B747 jmp 0x0048BB73
loc_0048B74C:
    Push(c, c.eax);  // 0048B74C push eax
    CallAt(c, R32(0x92222Cu), 0x0048B753);  // 0048B74D call [0x0092222C]
    c.ebx = R32(0x921D04u);  // 0048B753 mov ebx, [0x00921D04]
    c.edi = R32(c.esp + c.eax * 4 + 0x20u);  // 0048B759 mov edi, [esp+eax*4+0x20]
    c.eax = R32(c.ebx + 0x8ECu);  // 0048B75D mov eax, [ebx+0x8EC]
    c.ebx = c.ebx + 0x8E4u;  // 0048B763 add ebx, 0x8E4
    c.esp = c.esp + 0x4u;  // 0048B769 add esp, 0x04
    if (c.edi < c.eax) {  // 0048B76E jnb 0x0048B77A
        c.ecx = R32(c.ebx);  // 0048B770 mov ecx, [ebx]
        c.eax = c.edi + c.edi * 2;  // 0048B772 lea eax, [edi+edi*2]
        c.eax = c.ecx + c.eax * 8;  // 0048B775 lea eax, [ecx+eax*8]
        goto loc_0048B791;  // 0048B778 jmp 0x0048B791
    }
    c.edx = c.edi + 0x4u;  // 0048B77A lea edx, [edi+0x04]
    Push(c, c.edx);  // 0048B77D push edx
    c.eax = c.edi + 0x1u;  // 0048B77E lea eax, [edi+0x01]
    Push(c, c.eax);  // 0048B781 push eax
    c.ecx = c.ebx;  // 0048B782 mov ecx, ebx
    CallAt(c, 0x004B1AD0, 0x0048B789);  // 0048B784 call 0x004B1AD0
    c.edx = R32(c.ebx);  // 0048B789 mov edx, [ebx]
    c.ecx = c.edi + c.edi * 2;  // 0048B78B lea ecx, [edi+edi*2]
    c.eax = c.edx + c.ecx * 8;  // 0048B78E lea eax, [edx+ecx*8]
loc_0048B791:
    c.eax = R32(c.eax + 0x10u);  // 0048B791 mov eax, [eax+0x10]
    c.ecx = R32(0x8C6248u);  // 0048B794 mov ecx, [0x008C6248]
    c.ebp = R32(c.esp + 0x14u);  // 0048B79A mov ebp, [esp+0x14]
    c.eax = c.eax + c.ecx;  // 0048B79E add eax, ecx
    c.edx = 0u;  // 0048B7A0 xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ebp)) ? 1u : 0u);  // 0048B7A4 setl dl
    c.eax = c.edx;  // 0048B7A7 mov eax, edx
    if (c.eax == 0) goto loc_0048B741;  // 0048B7AB jz 0x0048B741
    c.ecx = R32(0x921D04u);  // 0048B7AD mov ecx, [0x00921D04]
    Push(c, c.edi);  // 0048B7B3 push edi
    c.ecx = c.ecx + 0x8E4u;  // 0048B7B4 add ecx, 0x8E4
    CallAt(c, 0x004B1CF0, 0x0048B7BF);  // 0048B7BA call 0x004B1CF0
    c.ebx = c.eax;  // 0048B7BF mov ebx, eax
    c.eax = R32(c.ebx + 0x8u);  // 0048B7C1 mov eax, [ebx+0x08]
    if (int32_t(c.eax) == 0) {  // 0048B7C6 jnbe 0x0048B7D3
        Push(c, 0x4u);  // 0048B7C8 push 0x04
        Push(c, 0x1u);  // 0048B7CA push 0x01
        c.ecx = c.ebx;  // 0048B7CC mov ecx, ebx
        CallAt(c, 0x0045C4A0, 0x0048B7D3);  // 0048B7CE call 0x0045C4A0
    }
    c.eax = R32(c.ebx);  // 0048B7D3 mov eax, [ebx]
    c.eax = R32(c.eax);  // 0048B7D5 mov eax, [eax]
    Push(c, c.eax);  // 0048B7D7 push eax
    Push(c, c.ecx);  // 0048B7D8 push ecx
    c.eax = c.esp;  // 0048B7D9 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0048B7DB mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 0048B7DF mov [eax], esi
    CallAt(c, 0x0048AD20, 0x0048B7E6);  // 0048B7E1 call 0x0048AD20
    c.esp = c.esp + 0x4u;  // 0048B7E6 add esp, 0x04
    c.eax = c.esp;  // 0048B7E9 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0048B7EB mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 0048B7EF mov [eax], esi
    CallAt(c, 0x004702E0, 0x0048B7F6);  // 0048B7F1 call 0x004702E0
    W8(c.eax, uint8_t(0x1u));  // 0048B7F6 mov byte ptr [eax], 0x01
    c.eax = c.esp;  // 0048B7F9 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0048B7FB mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 0048B7FF mov [eax], esi
    CallAt(c, 0x00470610, 0x0048B806);  // 0048B801 call 0x00470610
    W8(c.eax, uint8_t(0x1u));  // 0048B806 mov byte ptr [eax], 0x01
    c.eax = c.esp;  // 0048B809 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0048B80B mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 0048B80F mov [eax], esi
    CallAt(c, 0x00470420, 0x0048B816);  // 0048B811 call 0x00470420
    Push(c, c.edi);  // 0048B816 push edi
    c.ecx = c.esp + 0x20u;  // 0048B817 lea ecx, [esp+0x20]
    Push(c, 0x7FAC70u);  // 0048B81B push 0x7FAC70
    Push(c, c.ecx);  // 0048B820 push ecx
    W8(c.eax, uint8_t(0x1u));  // 0048B821 mov byte ptr [eax], 0x01
    CallAt(c, 0x0011A7D0, 0x0048B829);  // 0048B824 call 0x0011A7D0
    c.esp = c.esp + 0x10u;  // 0048B829 add esp, 0x10
    Push(c, c.eax);  // 0048B82C push eax
    Push(c, c.esi);  // 0048B82D push esi
    W8(c.esp + 0x6Cu, uint8_t(0x2u));  // 0048B82E mov byte ptr [esp+0x6C], 0x02
    CallAt(c, 0x0011DB20, 0x0048B838);  // 0048B833 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0048B838 add esp, 0x04
    if (c.eax == 0) {  // 0048B83D jnz 0x0048B844
        c.eax = 0x922E94u;  // 0048B83F mov eax, 0x922E94
    }
    Push(c, 0xD5C6FAD0u);  // 0048B844 push 0xD5C6FAD0
    c.ecx = c.eax;  // 0048B849 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x0048B850);  // 0048B84B call 0x00458DA0
    c.ecx = c.eax;  // 0048B850 mov ecx, eax
    CallAt(c, 0x0011D600, 0x0048B857);  // 0048B852 call 0x0011D600
    c.ecx = c.esp + 0x18u;  // 0048B857 lea ecx, [esp+0x18]
    W8(c.esp + 0x64u, uint8_t(0x0u));  // 0048B85B mov byte ptr [esp+0x64], 0x00
    CallAt(c, 0x0011D640, 0x0048B865);  // 0048B860 call 0x0011D640
    c.edx = 0u;  // 0048B865 xor edx, edx
    SetLow8(c.edx, uint32_t(R8(0x8C6268u)));  // 0048B867 mov dl, byte ptr [0x008C6268]
    Push(c, c.edx);  // 0048B86D push edx
    Push(c, c.ecx);  // 0048B86E push ecx
    c.eax = c.esp;  // 0048B86F mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0048B871 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 0048B875 mov [eax], esi
    CallAt(c, 0x00471170, 0x0048B87C);  // 0048B877 call 0x00471170
    Push(c, 0xCu);  // 0048B87C push 0x0C
    CallAt(c, R32(0x922928u), 0x0048B884);  // 0048B87E call [0x00922928]
    c.esp = c.esp + 0xCu;  // 0048B884 add esp, 0x0C
    if (c.eax != 0) {  // 0048B889 jz 0x0048B89D
        W32(c.eax, 0x7F5BA0u);  // 0048B88B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x471370u);  // 0048B891 mov dword ptr [eax+0x04], 0x471370
        W32(c.eax + 0x8u, c.esi);  // 0048B898 mov [eax+0x08], esi
        goto loc_0048B89F;  // 0048B89B jmp 0x0048B89F
    }
    c.eax = 0u;  // 0048B89D xor eax, eax
loc_0048B89F:
    Push(c, 0x0u);  // 0048B89F push 0x00
    Push(c, c.eax);  // 0048B8A1 push eax
    Push(c, c.esi);  // 0048B8A2 push esi
    Push(c, 0x0u);  // 0048B8A3 push 0x00
    Push(c, 0x0u);  // 0048B8A5 push 0x00
    Push(c, 0x0u);  // 0048B8A7 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0048B8AF);  // 0048B8A9 call [0x0092216C]
    c.ecx = R32(0x921D04u);  // 0048B8AF mov ecx, [0x00921D04]
    c.esp = c.esp + 0x18u;  // 0048B8B5 add esp, 0x18
    Push(c, c.edi);  // 0048B8B8 push edi
    c.ecx = c.ecx + 0x8E4u;  // 0048B8B9 add ecx, 0x8E4
    CallAt(c, 0x004B1CF0, 0x0048B8C4);  // 0048B8BF call 0x004B1CF0
    W32(c.eax + 0x14u, c.esi);  // 0048B8C4 mov [eax+0x14], esi
    c.ecx = R32(0x921D04u);  // 0048B8C7 mov ecx, [0x00921D04]
    Push(c, c.edi);  // 0048B8CD push edi
    c.ecx = c.ecx + 0x8E4u;  // 0048B8CE add ecx, 0x8E4
    CallAt(c, 0x004B1CF0, 0x0048B8D9);  // 0048B8D4 call 0x004B1CF0
    SetLow8(c.ecx, uint32_t(R8(0x8C6268u)));  // 0048B8D9 mov cl, byte ptr [0x008C6268]
    W8(c.eax + 0xCu, uint8_t((c.ecx & 0xFF)));  // 0048B8DF mov byte ptr [eax+0x0C], cl
    c.ecx = R32(0x921D04u);  // 0048B8E2 mov ecx, [0x00921D04]
    Push(c, c.edi);  // 0048B8E8 push edi
    c.ecx = c.ecx + 0x8E4u;  // 0048B8E9 add ecx, 0x8E4
    CallAt(c, 0x004B1CF0, 0x0048B8F4);  // 0048B8EF call 0x004B1CF0
    c.esi = R32(c.esp + 0x80u);  // 0048B8F4 mov esi, [esp+0x80]
    c.edx = R32(c.esp + 0x7Cu);  // 0048B8FB mov edx, [esp+0x7C]
    W32(c.eax + 0x10u, c.ebp);  // 0048B8FF mov [eax+0x10], ebp
    c.esi = c.esi + 1u;  // 0048B902 inc esi
    c.eax = 0u;  // 0048B903 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edx)) ? 1u : 0u);  // 0048B907 setl al
    if (c.eax == 0) goto loc_0048BB5E;  // 0048B90C jz 0x0048BB5E
    c.ebx = c.esi + 0x1u;  // 0048B912 lea ebx, [esi+0x01]
loc_0048B915:
    if (c.esi < R32(c.esp + 0x7Cu)) {  // 0048B919 jnb 0x0048B924
        c.edx = R32(c.esp + 0x74u);  // 0048B91B mov edx, [esp+0x74]
        c.ebp = c.edx + c.esi * 4;  // 0048B91F lea ebp, [edx+esi*4]
        goto loc_0048B939;  // 0048B922 jmp 0x0048B939
    }
    c.eax = c.ebx + 0x3u;  // 0048B924 lea eax, [ebx+0x03]
    Push(c, c.eax);  // 0048B927 push eax
    Push(c, c.ebx);  // 0048B928 push ebx
    c.ecx = c.esp + 0x7Cu;  // 0048B929 lea ecx, [esp+0x7C]
    CallAt(c, 0x00015A90, 0x0048B932);  // 0048B92D call 0x00015A90
    c.ecx = R32(c.esp + 0x74u);  // 0048B932 mov ecx, [esp+0x74]
    c.ebp = c.ecx + c.esi * 4;  // 0048B936 lea ebp, [ecx+esi*4]
loc_0048B939:
    c.eax = c.ebp;  // 0048B939 mov eax, ebp
    c.edx = R32(c.eax);  // 0048B93B mov edx, [eax]
    Push(c, c.edx);  // 0048B93D push edx
    CallAt(c, R32(0x922214u), 0x0048B944);  // 0048B93E call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0048B944 add esp, 0x04
    if (c.eax == 0) goto loc_0048B9D4;  // 0048B949 jz 0x0048B9D4
    if (c.esi >= R32(c.esp + 0x7Cu)) {  // 0048B953 jb 0x0048B96A
        c.eax = c.ebx + 0x3u;  // 0048B955 lea eax, [ebx+0x03]
        Push(c, c.eax);  // 0048B958 push eax
        Push(c, c.ebx);  // 0048B959 push ebx
        c.ecx = c.esp + 0x7Cu;  // 0048B95A lea ecx, [esp+0x7C]
        CallAt(c, 0x00015A90, 0x0048B963);  // 0048B95E call 0x00015A90
        c.ecx = R32(c.esp + 0x74u);  // 0048B963 mov ecx, [esp+0x74]
        c.ebp = c.ecx + c.esi * 4;  // 0048B967 lea ebp, [ecx+esi*4]
    }
    c.eax = c.ebp;  // 0048B96A mov eax, ebp
    c.eax = R32(c.eax);  // 0048B96C mov eax, [eax]
    Push(c, c.eax);  // 0048B96E push eax
    CallAt(c, R32(0x922210u), 0x0048B975);  // 0048B96F call [0x00922210]
    c.esp = c.esp + 0x4u;  // 0048B975 add esp, 0x04
    if (c.eax == 0) goto loc_0048B9D4;  // 0048B97A jz 0x0048B9D4
    if (c.esi >= R32(c.esp + 0x7Cu)) {  // 0048B980 jb 0x0048B997
        c.edx = c.ebx + 0x3u;  // 0048B982 lea edx, [ebx+0x03]
        Push(c, c.edx);  // 0048B985 push edx
        Push(c, c.ebx);  // 0048B986 push ebx
        c.ecx = c.esp + 0x7Cu;  // 0048B987 lea ecx, [esp+0x7C]
        CallAt(c, 0x00015A90, 0x0048B990);  // 0048B98B call 0x00015A90
        c.eax = R32(c.esp + 0x74u);  // 0048B990 mov eax, [esp+0x74]
        c.ebp = c.eax + c.esi * 4;  // 0048B994 lea ebp, [eax+esi*4]
    }
    Push(c, c.ecx);  // 0048B997 push ecx
    c.ecx = R32(c.ebp);  // 0048B998 mov ecx, [ebp]
    c.eax = c.esp;  // 0048B99B mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0048B99D mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 0048B9A1 mov [eax], ecx
    CallAt(c, 0x004702E0, 0x0048B9A8);  // 0048B9A3 call 0x004702E0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0048B9A8 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0048B9AA add esp, 0x04
    if ((c.ecx & 0xFF) != 0) goto loc_0048B9D4;  // 0048B9AF jnz 0x0048B9D4
    Push(c, c.esi);  // 0048B9B1 push esi
    c.ecx = c.esp + 0x78u;  // 0048B9B2 lea ecx, [esp+0x78]
    CallAt(c, 0x0045CB70, 0x0048B9BB);  // 0048B9B6 call 0x0045CB70
    c.edx = R32(c.eax);  // 0048B9BB mov edx, [eax]
    Push(c, c.ecx);  // 0048B9BD push ecx
    c.ecx = c.esp;  // 0048B9BE mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0048B9C0 mov [esp+0x1C], esp
    W32(c.ecx, c.edx);  // 0048B9C4 mov [ecx], edx
    CallAt(c, 0x00470660, 0x0048B9CB);  // 0048B9C6 call 0x00470660
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0048B9CB mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0048B9CD add esp, 0x04
    if ((c.ecx & 0xFF) == 0) goto loc_0048B9FB;  // 0048B9D2 jz 0x0048B9FB
loc_0048B9D4:
    c.edx = R32(c.esp + 0x7Cu);  // 0048B9D4 mov edx, [esp+0x7C]
    c.esi = c.esi + 1u;  // 0048B9D8 inc esi
    c.eax = 0u;  // 0048B9D9 xor eax, eax
    c.ebx = c.ebx + 1u;  // 0048B9DB inc ebx
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edx)) ? 1u : 0u);  // 0048B9DE setl al
    if (c.eax != 0) goto loc_0048B915;  // 0048B9E3 jnz 0x0048B915
    c.esi = R32(c.esp + 0x6Cu);  // 0048B9E9 mov esi, [esp+0x6C]
    c.eax = R32(c.esp + 0x74u);  // 0048B9ED mov eax, [esp+0x74]
    W8(c.esi, uint8_t(0x1u));  // 0048B9F1 mov byte ptr [esi], 0x01
    ua = c.eax; ub = 0;  // 0048B9F4 test eax, eax
    goto loc_0048BB7A;  // 0048B9F6 jmp 0x0048BB7A
loc_0048B9FB:
    c.ecx = R32(0x921D04u);  // 0048B9FB mov ecx, [0x00921D04]
    Push(c, 0x1u);  // 0048BA01 push 0x01
    Push(c, c.edi);  // 0048BA03 push edi
    c.ecx = c.ecx + 0x8E4u;  // 0048BA04 add ecx, 0x8E4
    CallAt(c, 0x004B1CF0, 0x0048BA0F);  // 0048BA0A call 0x004B1CF0
    c.ecx = c.eax;  // 0048BA0F mov ecx, eax
    CallAt(c, 0x0045CEE0, 0x0048BA16);  // 0048BA11 call 0x0045CEE0
    c.eax = R32(c.eax);  // 0048BA16 mov eax, [eax]
    Push(c, c.eax);  // 0048BA18 push eax
    Push(c, c.esi);  // 0048BA19 push esi
    c.ecx = c.esp + 0x7Cu;  // 0048BA1A lea ecx, [esp+0x7C]
    CallAt(c, 0x0045CB70, 0x0048BA23);  // 0048BA1E call 0x0045CB70
    c.edx = R32(c.eax);  // 0048BA23 mov edx, [eax]
    Push(c, c.ecx);  // 0048BA25 push ecx
    c.ecx = c.esp;  // 0048BA26 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0048BA28 mov [esp+0x20], esp
    W32(c.ecx, c.edx);  // 0048BA2C mov [ecx], edx
    CallAt(c, 0x0048AD20, 0x0048BA33);  // 0048BA2E call 0x0048AD20
    c.esp = c.esp + 0x8u;  // 0048BA33 add esp, 0x08
    Push(c, c.esi);  // 0048BA36 push esi
    c.ecx = c.esp + 0x78u;  // 0048BA37 lea ecx, [esp+0x78]
    CallAt(c, 0x0045CB70, 0x0048BA40);  // 0048BA3B call 0x0045CB70
    c.eax = R32(c.eax);  // 0048BA40 mov eax, [eax]
    Push(c, c.ecx);  // 0048BA42 push ecx
    c.ecx = c.esp;  // 0048BA43 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0048BA45 mov [esp+0x1C], esp
    W32(c.ecx, c.eax);  // 0048BA49 mov [ecx], eax
    CallAt(c, 0x004702E0, 0x0048BA50);  // 0048BA4B call 0x004702E0
    c.esp = c.esp + 0x4u;  // 0048BA50 add esp, 0x04
    Push(c, c.esi);  // 0048BA53 push esi
    c.ecx = c.esp + 0x78u;  // 0048BA54 lea ecx, [esp+0x78]
    W8(c.eax, uint8_t(0x1u));  // 0048BA58 mov byte ptr [eax], 0x01
    CallAt(c, 0x0045CB70, 0x0048BA60);  // 0048BA5B call 0x0045CB70
    c.edx = R32(c.eax);  // 0048BA60 mov edx, [eax]
    Push(c, c.ecx);  // 0048BA62 push ecx
    c.ecx = c.esp;  // 0048BA63 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0048BA65 mov [esp+0x1C], esp
    W32(c.ecx, c.edx);  // 0048BA69 mov [ecx], edx
    CallAt(c, 0x00470610, 0x0048BA70);  // 0048BA6B call 0x00470610
    c.esp = c.esp + 0x4u;  // 0048BA70 add esp, 0x04
    Push(c, c.esi);  // 0048BA73 push esi
    c.ecx = c.esp + 0x78u;  // 0048BA74 lea ecx, [esp+0x78]
    W8(c.eax, uint8_t(0x1u));  // 0048BA78 mov byte ptr [eax], 0x01
    CallAt(c, 0x0045CB70, 0x0048BA80);  // 0048BA7B call 0x0045CB70
    c.eax = R32(c.eax);  // 0048BA80 mov eax, [eax]
    Push(c, c.ecx);  // 0048BA82 push ecx
    c.ecx = c.esp;  // 0048BA83 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0048BA85 mov [esp+0x1C], esp
    W32(c.ecx, c.eax);  // 0048BA89 mov [ecx], eax
    CallAt(c, 0x00470420, 0x0048BA90);  // 0048BA8B call 0x00470420
    Push(c, c.edi);  // 0048BA90 push edi
    c.ecx = c.esp + 0x20u;  // 0048BA91 lea ecx, [esp+0x20]
    Push(c, 0x7FAC70u);  // 0048BA95 push 0x7FAC70
    Push(c, c.ecx);  // 0048BA9A push ecx
    W8(c.eax, uint8_t(0x1u));  // 0048BA9B mov byte ptr [eax], 0x01
    CallAt(c, 0x0011A7D0, 0x0048BAA3);  // 0048BA9E call 0x0011A7D0
    c.esp = c.esp + 0x10u;  // 0048BAA3 add esp, 0x10
    Push(c, c.eax);  // 0048BAA6 push eax
    Push(c, c.esi);  // 0048BAA7 push esi
    c.ecx = c.esp + 0x7Cu;  // 0048BAA8 lea ecx, [esp+0x7C]
    W8(c.esp + 0x6Cu, uint8_t(0x3u));  // 0048BAAC mov byte ptr [esp+0x6C], 0x03
    CallAt(c, 0x0045CB70, 0x0048BAB6);  // 0048BAB1 call 0x0045CB70
    c.edx = R32(c.eax);  // 0048BAB6 mov edx, [eax]
    Push(c, c.ecx);  // 0048BAB8 push ecx
    c.ecx = c.esp;  // 0048BAB9 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0048BABB mov [esp+0x18], esp
    W32(c.ecx, c.edx);  // 0048BABF mov [ecx], edx
    CallAt(c, 0x0046FFE0, 0x0048BAC6);  // 0048BAC1 call 0x0046FFE0
    c.esp = c.esp + 0x4u;  // 0048BAC6 add esp, 0x04
    c.ecx = c.eax;  // 0048BAC9 mov ecx, eax
    CallAt(c, 0x0011D600, 0x0048BAD0);  // 0048BACB call 0x0011D600
    c.ecx = c.esp + 0x18u;  // 0048BAD0 lea ecx, [esp+0x18]
    W8(c.esp + 0x64u, uint8_t(0x0u));  // 0048BAD4 mov byte ptr [esp+0x64], 0x00
    CallAt(c, 0x0011D640, 0x0048BADE);  // 0048BAD9 call 0x0011D640
    c.eax = 0u;  // 0048BADE xor eax, eax
    SetLow8(c.eax, uint32_t(R8(0x8C6268u)));  // 0048BAE0 mov al, byte ptr [0x008C6268]
    c.ecx = c.esp + 0x74u;  // 0048BAE5 lea ecx, [esp+0x74]
    Push(c, c.eax);  // 0048BAE9 push eax
    Push(c, c.esi);  // 0048BAEA push esi
    CallAt(c, 0x0045CB70, 0x0048BAF0);  // 0048BAEB call 0x0045CB70
    c.edx = R32(c.eax);  // 0048BAF0 mov edx, [eax]
    Push(c, c.ecx);  // 0048BAF2 push ecx
    c.ecx = c.esp;  // 0048BAF3 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0048BAF5 mov [esp+0x18], esp
    W32(c.ecx, c.edx);  // 0048BAF9 mov [ecx], edx
    CallAt(c, 0x00471170, 0x0048BB00);  // 0048BAFB call 0x00471170
    c.ecx = R32(c.esp + 0x78u);  // 0048BB00 mov ecx, [esp+0x78]
    c.esp = c.esp + 0x4u;  // 0048BB04 add esp, 0x04
    c.eax = c.esp;  // 0048BB07 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0048BB09 mov [esp+0x14], esp
    Push(c, 0x471370u);  // 0048BB0D push 0x471370
    Push(c, 0x0u);  // 0048BB12 push 0x00
    Push(c, 0x0u);  // 0048BB14 push 0x00
    Push(c, 0x0u);  // 0048BB16 push 0x00
    Push(c, 0x0u);  // 0048BB18 push 0x00
    W32(c.eax, c.ecx);  // 0048BB1A mov [eax], ecx
    CallAt(c, 0x0011A910, 0x0048BB21);  // 0048BB1C call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0048BB21 add esp, 0x18
    Push(c, c.esi);  // 0048BB24 push esi
    c.ecx = c.esp + 0x78u;  // 0048BB25 lea ecx, [esp+0x78]
    CallAt(c, 0x0045CB70, 0x0048BB2E);  // 0048BB29 call 0x0045CB70
    c.ecx = R32(0x921D04u);  // 0048BB2E mov ecx, [0x00921D04]
    c.esi = R32(c.eax);  // 0048BB34 mov esi, [eax]
    Push(c, c.edi);  // 0048BB36 push edi
    c.ecx = c.ecx + 0x8E4u;  // 0048BB37 add ecx, 0x8E4
    CallAt(c, 0x004B1CF0, 0x0048BB42);  // 0048BB3D call 0x004B1CF0
    W32(c.eax + 0x14u, c.esi);  // 0048BB42 mov [eax+0x14], esi
    c.ecx = R32(0x921D04u);  // 0048BB45 mov ecx, [0x00921D04]
    Push(c, c.edi);  // 0048BB4B push edi
    c.ecx = c.ecx + 0x8E4u;  // 0048BB4C add ecx, 0x8E4
    CallAt(c, 0x004B1CF0, 0x0048BB57);  // 0048BB52 call 0x004B1CF0
    c.edx = R32(c.esp + 0x14u);  // 0048BB57 mov edx, [esp+0x14]
    W32(c.eax + 0x10u, c.edx);  // 0048BB5B mov [eax+0x10], edx
loc_0048BB5E:
    c.esi = R32(c.esp + 0x6Cu);  // 0048BB5E mov esi, [esp+0x6C]
    c.eax = R32(c.esp + 0x74u);  // 0048BB62 mov eax, [esp+0x74]
    W8(c.esi, uint8_t(0x1u));  // 0048BB66 mov byte ptr [esi], 0x01
    ua = c.eax; ub = 0;  // 0048BB69 test eax, eax
    goto loc_0048BB7A;  // 0048BB6B jmp 0x0048BB7A
loc_0048BB6D:
    c.eax = R32(c.esp + 0x74u);  // 0048BB6D mov eax, [esp+0x74]
    ua = c.eax; ub = c.ebp;  // 0048BB71 cmp eax, ebp
loc_0048BB73:
    c.esi = R32(c.esp + 0x6Cu);  // 0048BB73 mov esi, [esp+0x6C]
    W8(c.esi, uint8_t(0x0u));  // 0048BB77 mov byte ptr [esi], 0x00
loc_0048BB7A:
    W32(c.esp + 0x64u, 0xFFFFFFFFu);  // 0048BB7A mov dword ptr [esp+0x64], 0xFFFFFFFF
    if (ua == ub) goto loc_0048BB8D;  // 0048BB82 jz 0x0048BB8D (flags of the test or cmp of eax before each way in)
    Push(c, c.eax);  // 0048BB84 push eax
    CallAt(c, 0x002F5E10, 0x0048BB8A);  // 0048BB85 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0048BB8A add esp, 0x04
loc_0048BB8D:
    c.ecx = R32(c.esp + 0x5Cu);  // 0048BB8D mov ecx, [esp+0x5C]
    c.edi = Pop(c);  // 0048BB91 pop edi
    c.eax = c.esi;  // 0048BB92 mov eax, esi
    c.esi = Pop(c);  // 0048BB94 pop esi
    c.ebp = Pop(c);  // 0048BB95 pop ebp
    W32(c.fs_base, c.ecx);  // 0048BB96 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0048BB9D pop ebx
    c.esp = c.esp + 0x58u;  // 0048BB9E add esp, 0x58
    return Ret(c);  // 0048BBA1 ret
}

// BroLvl_oran_FlakEntriesSetupA (0048CF30): reads the flak entries' fields into 16-byte entries; calls BroLvl_oran_ReserveEntries16, ScrField_16257847_ORAN, ScrField_19C98AF3_ORAN, ScrString_AppendInt, ScrIface_Jump9E8, ScriptKeyTable_GetString, ScriptString_Assign, ScriptString_Release; the script interface's 0x9223C4, 0x92222C, 0x922928, 0x92216C; a loop; an SEH frame
void BroLvl_oran_FlakEntriesSetupA(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0048CF30 push 0xFFFFFFFF
    Push(c, 0x34155Bu);  // 0048CF32 push 0x34155B
    c.eax = R32(c.fs_base);  // 0048CF37 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0048CF3D push eax
    W32(c.fs_base, c.esp);  // 0048CF3E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0048CF45 sub esp, 0x0C
    Push(c, c.ebx);  // 0048CF48 push ebx
    Push(c, c.ebp);  // 0048CF49 push ebp
    Push(c, c.esi);  // 0048CF4A push esi
    Push(c, c.edi);  // 0048CF4B push edi
    CallAt(c, R32(0x9223C4u), 0x0048CF52);  // 0048CF4C call [0x009223C4]
    c.ecx = R32(0x921D04u);  // 0048CF52 mov ecx, [0x00921D04]
    c.ebx = c.eax;  // 0048CF58 mov ebx, eax
    W32(c.esp + 0x14u, c.ebx);  // 0048CF5A mov [esp+0x14], ebx
    W32(c.esp + 0x10u, 0x0u);  // 0048CF5E mov dword ptr [esp+0x10], 0x00
    goto loc_0048CF70;  // 0048CF66 jmp 0x0048CF70
loc_0048CF70:
    c.eax = R32(c.ecx + 0x9C8u);  // 0048CF70 mov eax, [ecx+0x9C8]
    Push(c, c.eax);  // 0048CF76 push eax
    CallAt(c, R32(0x92222Cu), 0x0048CF7D);  // 0048CF77 call [0x0092222C]
    c.ecx = R32(0x921D04u);  // 0048CF7D mov ecx, [0x00921D04]
    c.esi = c.eax;  // 0048CF83 mov esi, eax
    c.eax = R32(c.ecx + 0x9C8u);  // 0048CF85 mov eax, [ecx+0x9C8]
    c.ebp = c.ecx + 0x9C0u;  // 0048CF8B lea ebp, [ecx+0x9C0]
    c.esp = c.esp + 0x4u;  // 0048CF91 add esp, 0x04
    if (c.esi >= c.eax) {  // 0048CF96 jb 0x0048CFAD
        c.eax = c.esi + 0x4u;  // 0048CF98 lea eax, [esi+0x04]
        Push(c, c.eax);  // 0048CF9B push eax
        c.ecx = c.esi + 0x1u;  // 0048CF9C lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 0048CF9F push ecx
        c.ecx = c.ebp;  // 0048CFA0 mov ecx, ebp
        CallAt(c, 0x004B0F70, 0x0048CFA7);  // 0048CFA2 call 0x004B0F70
        c.ecx = R32(0x921D04u);  // 0048CFA7 mov ecx, [0x00921D04]
    }
    c.eax = R32(c.ebp);  // 0048CFAD mov eax, [ebp]
    c.edx = R32(0x8C6240u);  // 0048CFB0 mov edx, [0x008C6240]
    c.edi = c.esi;  // 0048CFB6 mov edi, esi
    c.edi = c.edi << 4u;  // 0048CFB8 shl edi, 0x04
    c.eax = c.eax + c.edi;  // 0048CFBB add eax, edi
    c.eax = R32(c.eax + 0x8u);  // 0048CFBD mov eax, [eax+0x08]
    c.eax = c.eax + c.edx;  // 0048CFC0 add eax, edx
    c.edx = 0u;  // 0048CFC2 xor edx, edx
    SetLow8(c.edx, (int32_t(c.ebx) < int32_t(c.eax)) ? 1u : 0u);  // 0048CFC6 setl dl
    c.eax = c.edx;  // 0048CFC9 mov eax, edx
    if (c.eax == 0) {  // 0048CFCD jnz 0x0048D08E
        c.eax = R32(c.ecx + 0x9C8u);  // 0048CFD3 mov eax, [ecx+0x9C8]
        ua = c.esi; ub = c.eax;
        c.ebp = c.ecx + 0x9C0u;  // 0048CFDB lea ebp, [ecx+0x9C0]
        if (ua >= ub) {  // 0048CFE1 jb 0x0048CFF8
            c.eax = c.esi + 0x4u;  // 0048CFE3 lea eax, [esi+0x04]
            Push(c, c.eax);  // 0048CFE6 push eax
            c.ecx = c.esi + 0x1u;  // 0048CFE7 lea ecx, [esi+0x01]
            Push(c, c.ecx);  // 0048CFEA push ecx
            c.ecx = c.ebp;  // 0048CFEB mov ecx, ebp
            CallAt(c, 0x004B0F70, 0x0048CFF2);  // 0048CFED call 0x004B0F70
            c.ecx = R32(0x921D04u);  // 0048CFF2 mov ecx, [0x00921D04]
        }
        c.eax = R32(c.ebp);  // 0048CFF8 mov eax, [ebp]
        SetLow8(c.edx, uint32_t(R8(c.esp + 0x34u)));  // 0048CFFB mov dl, byte ptr [esp+0x34]
        c.eax = c.eax + c.edi;  // 0048CFFF add eax, edi
        if (uint32_t(R8(c.eax + 0x4u)) != (c.edx & 0xFF)) {  // 0048D004 jz 0x0048D048
            c.eax = R32(c.ecx + 0x9C8u);  // 0048D006 mov eax, [ecx+0x9C8]
            ua = c.esi; ub = c.eax;
            c.ebp = c.ecx + 0x9C0u;  // 0048D00E lea ebp, [ecx+0x9C0]
            if (ua >= ub) {  // 0048D014 jb 0x0048D02B
                c.eax = c.esi + 0x4u;  // 0048D016 lea eax, [esi+0x04]
                Push(c, c.eax);  // 0048D019 push eax
                c.ecx = c.esi + 0x1u;  // 0048D01A lea ecx, [esi+0x01]
                Push(c, c.ecx);  // 0048D01D push ecx
                c.ecx = c.ebp;  // 0048D01E mov ecx, ebp
                CallAt(c, 0x004B0F70, 0x0048D025);  // 0048D020 call 0x004B0F70
                c.ecx = R32(0x921D04u);  // 0048D025 mov ecx, [0x00921D04]
            }
            c.eax = R32(c.ebp);  // 0048D02B mov eax, [ebp]
            c.edx = R32(0x8C6244u);  // 0048D02E mov edx, [0x008C6244]
            c.eax = c.eax + c.edi;  // 0048D034 add eax, edi
            c.eax = R32(c.eax + 0x8u);  // 0048D036 mov eax, [eax+0x08]
            c.eax = c.eax + c.edx;  // 0048D039 add eax, edx
            c.edx = 0u;  // 0048D03B xor edx, edx
            SetLow8(c.edx, (int32_t(c.ebx) < int32_t(c.eax)) ? 1u : 0u);  // 0048D03F setl dl
            c.eax = c.edx;  // 0048D042 mov eax, edx
            if (c.eax != 0) goto loc_0048D0BA;  // 0048D046 jnz 0x0048D0BA
        }
        c.eax = R32(c.ecx + 0x9C8u);  // 0048D048 mov eax, [ecx+0x9C8]
        ua = c.esi; ub = c.eax;
        c.ebp = c.ecx + 0x9C0u;  // 0048D050 lea ebp, [ecx+0x9C0]
        if (ua >= ub) {  // 0048D056 jb 0x0048D06D
            c.eax = c.esi + 0x4u;  // 0048D058 lea eax, [esi+0x04]
            Push(c, c.eax);  // 0048D05B push eax
            c.ecx = c.esi + 0x1u;  // 0048D05C lea ecx, [esi+0x01]
            Push(c, c.ecx);  // 0048D05F push ecx
            c.ecx = c.ebp;  // 0048D060 mov ecx, ebp
            CallAt(c, 0x004B0F70, 0x0048D067);  // 0048D062 call 0x004B0F70
            c.ecx = R32(0x921D04u);  // 0048D067 mov ecx, [0x00921D04]
        }
        c.eax = R32(c.ebp);  // 0048D06D mov eax, [ebp]
        c.edx = R32(0x8C6248u);  // 0048D070 mov edx, [0x008C6248]
        c.eax = c.eax + c.edi;  // 0048D076 add eax, edi
        c.eax = R32(c.eax + 0x8u);  // 0048D078 mov eax, [eax+0x08]
        c.eax = c.eax + c.edx;  // 0048D07B add eax, edx
        c.edx = 0u;  // 0048D07D xor edx, edx
        SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ebx)) ? 1u : 0u);  // 0048D081 setl dl
        c.eax = c.edx;  // 0048D084 mov eax, edx
        if (c.eax != 0) goto loc_0048D255;  // 0048D088 jnz 0x0048D255
    }
    c.eax = R32(c.esp + 0x10u);  // 0048D08E mov eax, [esp+0x10]
    c.eax = c.eax + 1u;  // 0048D092 inc eax
    ua = c.eax; ub = 0xAu;
    W32(c.esp + 0x10u, c.eax);  // 0048D096 mov [esp+0x10], eax
    if (int32_t(ua) < int32_t(ub)) goto loc_0048CF70;  // 0048D09A jl 0x0048CF70
    c.eax = R32(c.esp + 0x2Cu);  // 0048D0A0 mov eax, [esp+0x2C]
    W8(c.eax, uint8_t(0x0u));  // 0048D0A4 mov byte ptr [eax], 0x00
    c.ecx = R32(c.esp + 0x1Cu);  // 0048D0A7 mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 0048D0AB mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 0048D0B2 pop edi
    c.esi = Pop(c);  // 0048D0B3 pop esi
    c.ebp = Pop(c);  // 0048D0B4 pop ebp
    c.ebx = Pop(c);  // 0048D0B5 pop ebx
    c.esp = c.esp + 0x18u;  // 0048D0B6 add esp, 0x18
    return Ret(c);  // 0048D0B9 ret
loc_0048D0BA:
    c.eax = R32(c.ecx + 0x9C8u);  // 0048D0BA mov eax, [ecx+0x9C8]
    ua = c.esi; ub = c.eax;
    c.edi = c.ecx + 0x9C0u;  // 0048D0C2 lea edi, [ecx+0x9C0]
    if (ua >= ub) {  // 0048D0C8 jb 0x0048D0D9
        c.eax = c.esi + 0x4u;  // 0048D0CA lea eax, [esi+0x04]
        Push(c, c.eax);  // 0048D0CD push eax
        c.ecx = c.esi + 0x1u;  // 0048D0CE lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 0048D0D1 push ecx
        c.ecx = c.edi;  // 0048D0D2 mov ecx, edi
        CallAt(c, 0x004B0F70, 0x0048D0D9);  // 0048D0D4 call 0x004B0F70
    }
    c.eax = R32(c.edi);  // 0048D0D9 mov eax, [edi]
    LoadSS(c, 0, R32(0x922EACu));  // 0048D0DB movss xmm0, dword ptr [0x00922EAC]
    c.ebp = c.esi;  // 0048D0E3 mov ebp, esi
    c.ebp = c.ebp << 4u;  // 0048D0E5 shl ebp, 0x04
    c.ebx = R32(c.eax + c.ebp * 1);  // 0048D0E8 mov ebx, [eax+ebp*1]
    c.eax = c.eax + c.ebp;  // 0048D0EB add eax, ebp
    Push(c, 0x14u);  // 0048D0ED push 0x14
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0048D0EF movss [esp+0x1C], xmm0
    CallAt(c, R32(0x922928u), 0x0048D0FB);  // 0048D0F5 call [0x00922928]
    c.edi = R32(c.esp + 0x34u);  // 0048D0FB mov edi, [esp+0x34]
    c.esp = c.esp + 0x4u;  // 0048D0FF add esp, 0x04
    if (c.eax != 0) {  // 0048D104 jz 0x0048D122
        c.edx = R32(c.esp + 0x18u);  // 0048D106 mov edx, [esp+0x18]
        W32(c.eax, 0x7F8FE8u);  // 0048D10A mov dword ptr [eax], 0x7F8FE8
        W32(c.eax + 0x4u, 0x489870u);  // 0048D110 mov dword ptr [eax+0x04], 0x489870
        W32(c.eax + 0x8u, c.edi);  // 0048D117 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.ebx);  // 0048D11A mov [eax+0x0C], ebx
        W32(c.eax + 0x10u, c.edx);  // 0048D11D mov [eax+0x10], edx
        goto loc_0048D124;  // 0048D120 jmp 0x0048D124
    }
    c.eax = 0u;  // 0048D122 xor eax, eax
loc_0048D124:
    Push(c, 0x0u);  // 0048D124 push 0x00
    Push(c, c.eax);  // 0048D126 push eax
    Push(c, c.edi);  // 0048D127 push edi
    Push(c, 0x0u);  // 0048D128 push 0x00
    Push(c, 0x0u);  // 0048D12A push 0x00
    Push(c, 0x0u);  // 0048D12C push 0x00
    CallAt(c, R32(0x92216Cu), 0x0048D134);  // 0048D12E call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 0048D134 add esp, 0x14
    c.eax = c.esp;  // 0048D137 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0048D139 mov [esp+0x1C], esp
    W32(c.eax, c.edi);  // 0048D13D mov [eax], edi
    CallAt(c, 0x00470610, 0x0048D144);  // 0048D13F call 0x00470610
    W8(c.eax, uint8_t(0x1u));  // 0048D144 mov byte ptr [eax], 0x01
    c.eax = c.esp;  // 0048D147 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0048D149 mov [esp+0x1C], esp
    W32(c.eax, c.edi);  // 0048D14D mov [eax], edi
    CallAt(c, 0x004702E0, 0x0048D154);  // 0048D14F call 0x004702E0
    W8(c.eax, uint8_t(0x1u));  // 0048D154 mov byte ptr [eax], 0x01
    c.eax = R32(c.esp + 0x14u);  // 0048D157 mov eax, [esp+0x14]
    Push(c, c.eax);  // 0048D15B push eax
    c.ecx = c.esp + 0x20u;  // 0048D15C lea ecx, [esp+0x20]
    Push(c, 0x82C008u);  // 0048D160 push 0x82C008
    Push(c, c.ecx);  // 0048D165 push ecx
    CallAt(c, 0x0011A7D0, 0x0048D16B);  // 0048D166 call 0x0011A7D0
    c.esp = c.esp + 0x10u;  // 0048D16B add esp, 0x10
    Push(c, c.eax);  // 0048D16E push eax
    Push(c, c.edi);  // 0048D16F push edi
    W32(c.esp + 0x2Cu, 0x0u);  // 0048D170 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, 0x0011DB20, 0x0048D17D);  // 0048D178 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0048D17D add esp, 0x04
    if (c.eax == 0) {  // 0048D182 jnz 0x0048D189
        c.eax = 0x922E94u;  // 0048D184 mov eax, 0x922E94
    }
    Push(c, 0xD5C6FAD0u);  // 0048D189 push 0xD5C6FAD0
    c.ecx = c.eax;  // 0048D18E mov ecx, eax
    CallAt(c, 0x00458DA0, 0x0048D195);  // 0048D190 call 0x00458DA0
    c.ecx = c.eax;  // 0048D195 mov ecx, eax
    CallAt(c, 0x0011D600, 0x0048D19C);  // 0048D197 call 0x0011D600
    c.ecx = c.esp + 0x18u;  // 0048D19C lea ecx, [esp+0x18]
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0048D1A0 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0048D1AD);  // 0048D1A8 call 0x0011D640
    c.ebx = R32(0x921D04u);  // 0048D1AD mov ebx, [0x00921D04]
    c.eax = R32(c.ebx + 0x9C8u);  // 0048D1B3 mov eax, [ebx+0x9C8]
    c.ebx = c.ebx + 0x9C0u;  // 0048D1B9 add ebx, 0x9C0
    if (c.esi >= c.eax) {  // 0048D1C1 jb 0x0048D1D2
        c.edx = c.esi + 0x4u;  // 0048D1C3 lea edx, [esi+0x04]
        Push(c, c.edx);  // 0048D1C6 push edx
        c.eax = c.esi + 0x1u;  // 0048D1C7 lea eax, [esi+0x01]
        Push(c, c.eax);  // 0048D1CA push eax
        c.ecx = c.ebx;  // 0048D1CB mov ecx, ebx
        CallAt(c, 0x004B0F70, 0x0048D1D2);  // 0048D1CD call 0x004B0F70
    }
    c.eax = R32(c.ebx);  // 0048D1D2 mov eax, [ebx]
    c.eax = c.eax + c.ebp;  // 0048D1D4 add eax, ebp
    W32(c.eax + 0xCu, c.edi);  // 0048D1D6 mov [eax+0x0C], edi
    c.edi = R32(0x921D04u);  // 0048D1D9 mov edi, [0x00921D04]
    c.eax = R32(c.edi + 0x9C8u);  // 0048D1DF mov eax, [edi+0x9C8]
    c.edi = c.edi + 0x9C0u;  // 0048D1E5 add edi, 0x9C0
    if (c.esi >= c.eax) {  // 0048D1ED jb 0x0048D1FE
        c.ecx = c.esi + 0x4u;  // 0048D1EF lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 0048D1F2 push ecx
        c.edx = c.esi + 0x1u;  // 0048D1F3 lea edx, [esi+0x01]
        Push(c, c.edx);  // 0048D1F6 push edx
        c.ecx = c.edi;  // 0048D1F7 mov ecx, edi
        CallAt(c, 0x004B0F70, 0x0048D1FE);  // 0048D1F9 call 0x004B0F70
    }
    c.eax = R32(c.edi);  // 0048D1FE mov eax, [edi]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x34u)));  // 0048D200 mov cl, byte ptr [esp+0x34]
    c.eax = c.eax + c.ebp;  // 0048D204 add eax, ebp
    W8(c.eax + 0x4u, uint8_t((c.ecx & 0xFF)));  // 0048D206 mov byte ptr [eax+0x04], cl
    c.eax = R32(c.esp + 0x14u);  // 0048D209 mov eax, [esp+0x14]
    c.edi = R32(0x921D04u);  // 0048D20D mov edi, [0x00921D04]
    c.edx = R32(0x8C6244u);  // 0048D213 mov edx, [0x008C6244]
    c.edi = c.edi + 0x9C0u;  // 0048D219 add edi, 0x9C0
    c.ebx = c.eax + c.edx * 2;  // 0048D21F lea ebx, [eax+edx*2]
    if (c.esi >= R32(c.edi + 0x8u)) {  // 0048D225 jb 0x0048D234
        c.ecx = c.esi + 0x4u;  // 0048D227 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 0048D22A push ecx
        c.esi = c.esi + 1u;  // 0048D22B inc esi
        Push(c, c.esi);  // 0048D22C push esi
        c.ecx = c.edi;  // 0048D22D mov ecx, edi
        CallAt(c, 0x004B0F70, 0x0048D234);  // 0048D22F call 0x004B0F70
    }
    c.edi = R32(c.edi);  // 0048D234 mov edi, [edi]
    c.eax = R32(c.esp + 0x2Cu);  // 0048D236 mov eax, [esp+0x2C]
    c.edi = c.edi + c.ebp;  // 0048D23A add edi, ebp
    W32(c.edi + 0x8u, c.ebx);  // 0048D23C mov [edi+0x08], ebx
    W8(c.eax, uint8_t(0x1u));  // 0048D23F mov byte ptr [eax], 0x01
    c.ecx = R32(c.esp + 0x1Cu);  // 0048D242 mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 0048D246 mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 0048D24D pop edi
    c.esi = Pop(c);  // 0048D24E pop esi
    c.ebp = Pop(c);  // 0048D24F pop ebp
    c.ebx = Pop(c);  // 0048D250 pop ebx
    c.esp = c.esp + 0x18u;  // 0048D251 add esp, 0x18
    return Ret(c);  // 0048D254 ret
loc_0048D255:
    c.eax = R32(c.ecx + 0x9C8u);  // 0048D255 mov eax, [ecx+0x9C8]
    ua = c.esi; ub = c.eax;
    c.ebp = c.ecx + 0x9C0u;  // 0048D25D lea ebp, [ecx+0x9C0]
    if (ua >= ub) {  // 0048D263 jb 0x0048D274
        c.edx = c.esi + 0x4u;  // 0048D265 lea edx, [esi+0x04]
        Push(c, c.edx);  // 0048D268 push edx
        c.eax = c.esi + 0x1u;  // 0048D269 lea eax, [esi+0x01]
        Push(c, c.eax);  // 0048D26C push eax
        c.ecx = c.ebp;  // 0048D26D mov ecx, ebp
        CallAt(c, 0x004B0F70, 0x0048D274);  // 0048D26F call 0x004B0F70
    }
    c.eax = R32(c.ebp);  // 0048D274 mov eax, [ebp]
    LoadSS(c, 0, R32(0x922EACu));  // 0048D277 movss xmm0, dword ptr [0x00922EAC]
    c.edi = c.esi;  // 0048D27F mov edi, esi
    c.edi = c.edi << 4u;  // 0048D281 shl edi, 0x04
    c.ebx = R32(c.eax + c.edi * 1);  // 0048D284 mov ebx, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 0048D287 add eax, edi
    Push(c, 0x14u);  // 0048D289 push 0x14
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0048D28B movss [esp+0x1C], xmm0
    CallAt(c, R32(0x922928u), 0x0048D297);  // 0048D291 call [0x00922928]
    c.ebp = R32(c.esp + 0x34u);  // 0048D297 mov ebp, [esp+0x34]
    c.esp = c.esp + 0x4u;  // 0048D29B add esp, 0x04
    if (c.eax != 0) {  // 0048D2A0 jz 0x0048D2BE
        c.ecx = R32(c.esp + 0x18u);  // 0048D2A2 mov ecx, [esp+0x18]
        W32(c.eax, 0x7F8FE8u);  // 0048D2A6 mov dword ptr [eax], 0x7F8FE8
        W32(c.eax + 0x4u, 0x489870u);  // 0048D2AC mov dword ptr [eax+0x04], 0x489870
        W32(c.eax + 0x8u, c.ebp);  // 0048D2B3 mov [eax+0x08], ebp
        W32(c.eax + 0xCu, c.ebx);  // 0048D2B6 mov [eax+0x0C], ebx
        W32(c.eax + 0x10u, c.ecx);  // 0048D2B9 mov [eax+0x10], ecx
        goto loc_0048D2C0;  // 0048D2BC jmp 0x0048D2C0
    }
    c.eax = 0u;  // 0048D2BE xor eax, eax
loc_0048D2C0:
    Push(c, 0x0u);  // 0048D2C0 push 0x00
    Push(c, c.eax);  // 0048D2C2 push eax
    Push(c, c.ebp);  // 0048D2C3 push ebp
    Push(c, 0x0u);  // 0048D2C4 push 0x00
    Push(c, 0x0u);  // 0048D2C6 push 0x00
    Push(c, 0x0u);  // 0048D2C8 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0048D2D0);  // 0048D2CA call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 0048D2D0 add esp, 0x14
    c.eax = c.esp;  // 0048D2D3 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0048D2D5 mov [esp+0x1C], esp
    W32(c.eax, c.ebp);  // 0048D2D9 mov [eax], ebp
    CallAt(c, 0x004702E0, 0x0048D2E0);  // 0048D2DB call 0x004702E0
    c.edx = R32(c.esp + 0x14u);  // 0048D2E0 mov edx, [esp+0x14]
    Push(c, c.edx);  // 0048D2E4 push edx
    W8(c.eax, uint8_t(0x1u));  // 0048D2E5 mov byte ptr [eax], 0x01
    c.eax = c.esp + 0x18u;  // 0048D2E8 lea eax, [esp+0x18]
    Push(c, 0x82C008u);  // 0048D2EC push 0x82C008
    Push(c, c.eax);  // 0048D2F1 push eax
    CallAt(c, 0x0011A7D0, 0x0048D2F7);  // 0048D2F2 call 0x0011A7D0
    c.esp = c.esp + 0x10u;  // 0048D2F7 add esp, 0x10
    Push(c, c.eax);  // 0048D2FA push eax
    Push(c, c.ebp);  // 0048D2FB push ebp
    W32(c.esp + 0x2Cu, 0x1u);  // 0048D2FC mov dword ptr [esp+0x2C], 0x01
    CallAt(c, 0x0011DB20, 0x0048D309);  // 0048D304 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0048D309 add esp, 0x04
    if (c.eax == 0) {  // 0048D30E jnz 0x0048D315
        c.eax = 0x922E94u;  // 0048D310 mov eax, 0x922E94
    }
    Push(c, 0xD5C6FAD0u);  // 0048D315 push 0xD5C6FAD0
    c.ecx = c.eax;  // 0048D31A mov ecx, eax
    CallAt(c, 0x00458DA0, 0x0048D321);  // 0048D31C call 0x00458DA0
    c.ecx = c.eax;  // 0048D321 mov ecx, eax
    CallAt(c, 0x0011D600, 0x0048D328);  // 0048D323 call 0x0011D600
    c.ecx = c.esp + 0x10u;  // 0048D328 lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0048D32C mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0048D339);  // 0048D334 call 0x0011D640
    c.ebx = R32(0x921D04u);  // 0048D339 mov ebx, [0x00921D04]
    c.eax = R32(c.ebx + 0x9C8u);  // 0048D33F mov eax, [ebx+0x9C8]
    c.ebx = c.ebx + 0x9C0u;  // 0048D345 add ebx, 0x9C0
    if (c.esi >= c.eax) {  // 0048D34D jb 0x0048D35E
        c.ecx = c.esi + 0x4u;  // 0048D34F lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 0048D352 push ecx
        c.edx = c.esi + 0x1u;  // 0048D353 lea edx, [esi+0x01]
        Push(c, c.edx);  // 0048D356 push edx
        c.ecx = c.ebx;  // 0048D357 mov ecx, ebx
        CallAt(c, 0x004B0F70, 0x0048D35E);  // 0048D359 call 0x004B0F70
    }
    c.eax = R32(c.ebx);  // 0048D35E mov eax, [ebx]
    c.eax = c.eax + c.edi;  // 0048D360 add eax, edi
    W32(c.eax + 0xCu, c.ebp);  // 0048D362 mov [eax+0x0C], ebp
    c.ebp = R32(0x921D04u);  // 0048D365 mov ebp, [0x00921D04]
    c.eax = R32(c.ebp + 0x9C8u);  // 0048D36B mov eax, [ebp+0x9C8]
    c.ebp = c.ebp + 0x9C0u;  // 0048D371 add ebp, 0x9C0
    if (c.esi >= c.eax) {  // 0048D379 jb 0x0048D38A
        c.eax = c.esi + 0x4u;  // 0048D37B lea eax, [esi+0x04]
        Push(c, c.eax);  // 0048D37E push eax
        c.ecx = c.esi + 0x1u;  // 0048D37F lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 0048D382 push ecx
        c.ecx = c.ebp;  // 0048D383 mov ecx, ebp
        CallAt(c, 0x004B0F70, 0x0048D38A);  // 0048D385 call 0x004B0F70
    }
    c.eax = R32(c.ebp);  // 0048D38A mov eax, [ebp]
    SetLow8(c.edx, uint32_t(R8(c.esp + 0x34u)));  // 0048D38D mov dl, byte ptr [esp+0x34]
    c.eax = c.eax + c.edi;  // 0048D391 add eax, edi
    W8(c.eax + 0x4u, uint8_t((c.edx & 0xFF)));  // 0048D393 mov byte ptr [eax+0x04], dl
    c.ebp = R32(0x921D04u);  // 0048D396 mov ebp, [0x00921D04]
    c.eax = R32(c.ebp + 0x9C8u);  // 0048D39C mov eax, [ebp+0x9C8]
    c.ebp = c.ebp + 0x9C0u;  // 0048D3A2 add ebp, 0x9C0
    if (c.esi >= c.eax) {  // 0048D3AA jb 0x0048D3B9
        c.eax = c.esi + 0x4u;  // 0048D3AC lea eax, [esi+0x04]
        Push(c, c.eax);  // 0048D3AF push eax
        c.esi = c.esi + 1u;  // 0048D3B0 inc esi
        Push(c, c.esi);  // 0048D3B1 push esi
        c.ecx = c.ebp;  // 0048D3B2 mov ecx, ebp
        CallAt(c, 0x004B0F70, 0x0048D3B9);  // 0048D3B4 call 0x004B0F70
    }
    c.eax = R32(c.ebp);  // 0048D3B9 mov eax, [ebp]
    c.ecx = R32(c.esp + 0x14u);  // 0048D3BC mov ecx, [esp+0x14]
    c.eax = c.eax + c.edi;  // 0048D3C0 add eax, edi
    c.edi = Pop(c);  // 0048D3C2 pop edi
    W32(c.eax + 0x8u, c.ecx);  // 0048D3C3 mov [eax+0x08], ecx
    c.eax = R32(c.esp + 0x28u);  // 0048D3C6 mov eax, [esp+0x28]
    c.ecx = R32(c.esp + 0x18u);  // 0048D3CA mov ecx, [esp+0x18]
    c.esi = Pop(c);  // 0048D3CE pop esi
    c.ebp = Pop(c);  // 0048D3CF pop ebp
    W8(c.eax, uint8_t(0x1u));  // 0048D3D0 mov byte ptr [eax], 0x01
    W32(c.fs_base, c.ecx);  // 0048D3D3 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0048D3DA pop ebx
    c.esp = c.esp + 0x18u;  // 0048D3DB add esp, 0x18
    return Ret(c);  // 0048D3DE ret
}

// BroLvl_oran_FlakEntriesSetupB (0048D3E0): reads the flak entries' fields into 16-byte entries; calls BroLvl_oran_ReserveEntries16, ScrField_16257847_ORAN, ScrField_19C98AF3_ORAN, ScrString_AppendInt, ScrIface_Jump9E8, ScriptKeyTable_GetString, ScriptString_Assign, ScriptString_Release; the script interface's 0x9223C4, 0x922928, 0x92216C; a loop; an SEH frame
void BroLvl_oran_FlakEntriesSetupB(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0048D3E0 push 0xFFFFFFFF
    Push(c, 0x341575u);  // 0048D3E2 push 0x341575
    c.eax = R32(c.fs_base);  // 0048D3E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0048D3ED push eax
    W32(c.fs_base, c.esp);  // 0048D3EE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0048D3F5 sub esp, 0x0C
    Push(c, c.ebx);  // 0048D3F8 push ebx
    Push(c, c.ebp);  // 0048D3F9 push ebp
    Push(c, c.esi);  // 0048D3FA push esi
    Push(c, c.edi);  // 0048D3FB push edi
    CallAt(c, R32(0x9223C4u), 0x0048D402);  // 0048D3FC call [0x009223C4]
    c.ecx = R32(0x921D04u);  // 0048D402 mov ecx, [0x00921D04]
    W32(c.esp + 0x10u, c.eax);  // 0048D408 mov [esp+0x10], eax
    c.eax = R32(c.ecx + 0x9C8u);  // 0048D40C mov eax, [ecx+0x9C8]
    c.edx = 0u;  // 0048D412 xor edx, edx
    c.esi = 0u;  // 0048D414 xor esi, esi
    SetLow8(c.edx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 0048D418 setnle dl
    c.eax = c.edx;  // 0048D41B mov eax, edx
    if (c.eax == 0) goto loc_0048D84F;  // 0048D41F jz 0x0048D84F
    c.ebp = 0u;  // 0048D425 xor ebp, ebp
    c.edi = 0x1u;  // 0048D427 mov edi, 0x01
    c.esp = c.esp;  // 0048D42C lea esp, [esp]
loc_0048D430:
    c.eax = R32(c.ecx + 0x9C8u);  // 0048D430 mov eax, [ecx+0x9C8]
    ua = c.esi; ub = c.eax;
    c.ebx = c.ecx + 0x9C0u;  // 0048D438 lea ebx, [ecx+0x9C0]
    if (ua >= ub) {  // 0048D43E jb 0x0048D452
        c.eax = c.edi + 0x3u;  // 0048D440 lea eax, [edi+0x03]
        Push(c, c.eax);  // 0048D443 push eax
        Push(c, c.edi);  // 0048D444 push edi
        c.ecx = c.ebx;  // 0048D445 mov ecx, ebx
        CallAt(c, 0x004B0F70, 0x0048D44C);  // 0048D447 call 0x004B0F70
        c.ecx = R32(0x921D04u);  // 0048D44C mov ecx, [0x00921D04]
    }
    c.eax = R32(c.ebx);  // 0048D452 mov eax, [ebx]
    c.edx = R32(0x8C6240u);  // 0048D454 mov edx, [0x008C6240]
    c.ebx = R32(c.esp + 0x10u);  // 0048D45A mov ebx, [esp+0x10]
    c.eax = c.eax + c.ebp;  // 0048D45E add eax, ebp
    c.eax = R32(c.eax + 0x8u);  // 0048D460 mov eax, [eax+0x08]
    c.eax = c.eax + c.edx;  // 0048D463 add eax, edx
    c.edx = 0u;  // 0048D465 xor edx, edx
    SetLow8(c.edx, (int32_t(c.ebx) < int32_t(c.eax)) ? 1u : 0u);  // 0048D469 setl dl
    c.eax = c.edx;  // 0048D46C mov eax, edx
    if (c.eax == 0) {  // 0048D470 jnz 0x0048D530
        c.eax = R32(c.ecx + 0x9C8u);  // 0048D476 mov eax, [ecx+0x9C8]
        ua = c.esi; ub = c.eax;
        c.ebx = c.ecx + 0x9C0u;  // 0048D47E lea ebx, [ecx+0x9C0]
        if (ua >= ub) {  // 0048D484 jb 0x0048D498
            c.eax = c.edi + 0x3u;  // 0048D486 lea eax, [edi+0x03]
            Push(c, c.eax);  // 0048D489 push eax
            Push(c, c.edi);  // 0048D48A push edi
            c.ecx = c.ebx;  // 0048D48B mov ecx, ebx
            CallAt(c, 0x004B0F70, 0x0048D492);  // 0048D48D call 0x004B0F70
            c.ecx = R32(0x921D04u);  // 0048D492 mov ecx, [0x00921D04]
        }
        c.eax = R32(c.ebx);  // 0048D498 mov eax, [ebx]
        SetLow8(c.edx, uint32_t(R8(c.esp + 0x30u)));  // 0048D49A mov dl, byte ptr [esp+0x30]
        SetLow8(c.ebx, uint32_t(R8(c.eax + c.ebp * 1 + 0x4u)));  // 0048D49E mov bl, byte ptr [eax+ebp*1+0x04]
        c.eax = c.eax + c.ebp;  // 0048D4A2 add eax, ebp
        if ((c.ebx & 0xFF) != (c.edx & 0xFF)) {  // 0048D4A6 jz 0x0048D4EA
            c.eax = R32(c.ecx + 0x9C8u);  // 0048D4A8 mov eax, [ecx+0x9C8]
            ua = c.esi; ub = c.eax;
            c.ebx = c.ecx + 0x9C0u;  // 0048D4B0 lea ebx, [ecx+0x9C0]
            if (ua >= ub) {  // 0048D4B6 jb 0x0048D4CA
                c.eax = c.edi + 0x3u;  // 0048D4B8 lea eax, [edi+0x03]
                Push(c, c.eax);  // 0048D4BB push eax
                Push(c, c.edi);  // 0048D4BC push edi
                c.ecx = c.ebx;  // 0048D4BD mov ecx, ebx
                CallAt(c, 0x004B0F70, 0x0048D4C4);  // 0048D4BF call 0x004B0F70
                c.ecx = R32(0x921D04u);  // 0048D4C4 mov ecx, [0x00921D04]
            }
            c.eax = R32(c.ebx);  // 0048D4CA mov eax, [ebx]
            c.edx = R32(0x8C6244u);  // 0048D4CC mov edx, [0x008C6244]
            c.ebx = R32(c.esp + 0x10u);  // 0048D4D2 mov ebx, [esp+0x10]
            c.eax = c.eax + c.ebp;  // 0048D4D6 add eax, ebp
            c.eax = R32(c.eax + 0x8u);  // 0048D4D8 mov eax, [eax+0x08]
            c.eax = c.eax + c.edx;  // 0048D4DB add eax, edx
            c.edx = 0u;  // 0048D4DD xor edx, edx
            SetLow8(c.edx, (int32_t(c.ebx) < int32_t(c.eax)) ? 1u : 0u);  // 0048D4E1 setl dl
            c.eax = c.edx;  // 0048D4E4 mov eax, edx
            if (c.eax != 0) goto loc_0048D556;  // 0048D4E8 jnz 0x0048D556
        }
        c.eax = R32(c.ecx + 0x9C8u);  // 0048D4EA mov eax, [ecx+0x9C8]
        ua = c.esi; ub = c.eax;
        c.ebx = c.ecx + 0x9C0u;  // 0048D4F2 lea ebx, [ecx+0x9C0]
        if (ua >= ub) {  // 0048D4F8 jb 0x0048D50C
            c.eax = c.edi + 0x3u;  // 0048D4FA lea eax, [edi+0x03]
            Push(c, c.eax);  // 0048D4FD push eax
            Push(c, c.edi);  // 0048D4FE push edi
            c.ecx = c.ebx;  // 0048D4FF mov ecx, ebx
            CallAt(c, 0x004B0F70, 0x0048D506);  // 0048D501 call 0x004B0F70
            c.ecx = R32(0x921D04u);  // 0048D506 mov ecx, [0x00921D04]
        }
        c.eax = R32(c.ebx);  // 0048D50C mov eax, [ebx]
        c.edx = R32(0x8C6248u);  // 0048D50E mov edx, [0x008C6248]
        c.ebx = R32(c.esp + 0x10u);  // 0048D514 mov ebx, [esp+0x10]
        c.eax = c.eax + c.ebp;  // 0048D518 add eax, ebp
        c.eax = R32(c.eax + 0x8u);  // 0048D51A mov eax, [eax+0x08]
        c.eax = c.eax + c.edx;  // 0048D51D add eax, edx
        c.edx = 0u;  // 0048D51F xor edx, edx
        SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ebx)) ? 1u : 0u);  // 0048D523 setl dl
        c.eax = c.edx;  // 0048D526 mov eax, edx
        if (c.eax != 0) goto loc_0048D6E5;  // 0048D52A jnz 0x0048D6E5
    }
    c.eax = R32(c.ecx + 0x9C8u);  // 0048D530 mov eax, [ecx+0x9C8]
    c.esi = c.esi + 1u;  // 0048D536 inc esi
    c.edi = c.edi + 1u;  // 0048D537 inc edi
    c.ebp = c.ebp + 0x10u;  // 0048D538 add ebp, 0x10
    if (int32_t(c.esi) < int32_t(c.eax)) goto loc_0048D430;  // 0048D53D jl 0x0048D430
    c.ecx = R32(c.esp + 0x1Cu);  // 0048D543 mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 0048D547 mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 0048D54E pop edi
    c.esi = Pop(c);  // 0048D54F pop esi
    c.ebp = Pop(c);  // 0048D550 pop ebp
    c.ebx = Pop(c);  // 0048D551 pop ebx
    c.esp = c.esp + 0x18u;  // 0048D552 add esp, 0x18
    return Ret(c);  // 0048D555 ret
loc_0048D556:
    c.eax = R32(c.ecx + 0x9C8u);  // 0048D556 mov eax, [ecx+0x9C8]
    ua = c.esi; ub = c.eax;
    c.edi = c.ecx + 0x9C0u;  // 0048D55E lea edi, [ecx+0x9C0]
    if (ua >= ub) {  // 0048D564 jb 0x0048D575
        c.eax = c.esi + 0x4u;  // 0048D566 lea eax, [esi+0x04]
        Push(c, c.eax);  // 0048D569 push eax
        c.ecx = c.esi + 0x1u;  // 0048D56A lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 0048D56D push ecx
        c.ecx = c.edi;  // 0048D56E mov ecx, edi
        CallAt(c, 0x004B0F70, 0x0048D575);  // 0048D570 call 0x004B0F70
    }
    c.eax = R32(c.edi);  // 0048D575 mov eax, [edi]
    LoadSS(c, 0, R32(0x922EACu));  // 0048D577 movss xmm0, dword ptr [0x00922EAC]
    c.ebp = c.esi;  // 0048D57F mov ebp, esi
    c.ebp = c.ebp << 4u;  // 0048D581 shl ebp, 0x04
    c.ebx = R32(c.eax + c.ebp * 1);  // 0048D584 mov ebx, [eax+ebp*1]
    c.eax = c.eax + c.ebp;  // 0048D587 add eax, ebp
    Push(c, 0x14u);  // 0048D589 push 0x14
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0048D58B movss [esp+0x18], xmm0
    CallAt(c, R32(0x922928u), 0x0048D597);  // 0048D591 call [0x00922928]
    c.edi = R32(c.esp + 0x30u);  // 0048D597 mov edi, [esp+0x30]
    c.esp = c.esp + 0x4u;  // 0048D59B add esp, 0x04
    if (c.eax != 0) {  // 0048D5A0 jz 0x0048D5BE
        c.edx = R32(c.esp + 0x14u);  // 0048D5A2 mov edx, [esp+0x14]
        W32(c.eax, 0x7F8FE8u);  // 0048D5A6 mov dword ptr [eax], 0x7F8FE8
        W32(c.eax + 0x4u, 0x489870u);  // 0048D5AC mov dword ptr [eax+0x04], 0x489870
        W32(c.eax + 0x8u, c.edi);  // 0048D5B3 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.ebx);  // 0048D5B6 mov [eax+0x0C], ebx
        W32(c.eax + 0x10u, c.edx);  // 0048D5B9 mov [eax+0x10], edx
        goto loc_0048D5C0;  // 0048D5BC jmp 0x0048D5C0
    }
    c.eax = 0u;  // 0048D5BE xor eax, eax
loc_0048D5C0:
    Push(c, 0x0u);  // 0048D5C0 push 0x00
    Push(c, c.eax);  // 0048D5C2 push eax
    Push(c, c.edi);  // 0048D5C3 push edi
    Push(c, 0x0u);  // 0048D5C4 push 0x00
    Push(c, 0x0u);  // 0048D5C6 push 0x00
    Push(c, 0x0u);  // 0048D5C8 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0048D5D0);  // 0048D5CA call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 0048D5D0 add esp, 0x14
    c.eax = c.esp;  // 0048D5D3 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0048D5D5 mov [esp+0x18], esp
    W32(c.eax, c.edi);  // 0048D5D9 mov [eax], edi
    CallAt(c, 0x00470610, 0x0048D5E0);  // 0048D5DB call 0x00470610
    W8(c.eax, uint8_t(0x1u));  // 0048D5E0 mov byte ptr [eax], 0x01
    c.eax = c.esp;  // 0048D5E3 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0048D5E5 mov [esp+0x18], esp
    W32(c.eax, c.edi);  // 0048D5E9 mov [eax], edi
    CallAt(c, 0x004702E0, 0x0048D5F0);  // 0048D5EB call 0x004702E0
    Push(c, c.esi);  // 0048D5F0 push esi
    W8(c.eax, uint8_t(0x1u));  // 0048D5F1 mov byte ptr [eax], 0x01
    c.eax = c.esp + 0x1Cu;  // 0048D5F4 lea eax, [esp+0x1C]
    Push(c, 0x7FAC94u);  // 0048D5F8 push 0x7FAC94
    Push(c, c.eax);  // 0048D5FD push eax
    CallAt(c, 0x0011A7D0, 0x0048D603);  // 0048D5FE call 0x0011A7D0
    c.esp = c.esp + 0x10u;  // 0048D603 add esp, 0x10
    Push(c, c.eax);  // 0048D606 push eax
    Push(c, c.edi);  // 0048D607 push edi
    W32(c.esp + 0x2Cu, 0x0u);  // 0048D608 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, 0x0011DB20, 0x0048D615);  // 0048D610 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0048D615 add esp, 0x04
    if (c.eax == 0) {  // 0048D61A jnz 0x0048D621
        c.eax = 0x922E94u;  // 0048D61C mov eax, 0x922E94
    }
    Push(c, 0xD5C6FAD0u);  // 0048D621 push 0xD5C6FAD0
    c.ecx = c.eax;  // 0048D626 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x0048D62D);  // 0048D628 call 0x00458DA0
    c.ecx = c.eax;  // 0048D62D mov ecx, eax
    CallAt(c, 0x0011D600, 0x0048D634);  // 0048D62F call 0x0011D600
    c.ecx = c.esp + 0x14u;  // 0048D634 lea ecx, [esp+0x14]
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0048D638 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0048D645);  // 0048D640 call 0x0011D640
    c.ebx = R32(0x921D04u);  // 0048D645 mov ebx, [0x00921D04]
    c.eax = R32(c.ebx + 0x9C8u);  // 0048D64B mov eax, [ebx+0x9C8]
    c.ebx = c.ebx + 0x9C0u;  // 0048D651 add ebx, 0x9C0
    if (c.esi >= c.eax) {  // 0048D659 jb 0x0048D66A
        c.ecx = c.esi + 0x4u;  // 0048D65B lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 0048D65E push ecx
        c.edx = c.esi + 0x1u;  // 0048D65F lea edx, [esi+0x01]
        Push(c, c.edx);  // 0048D662 push edx
        c.ecx = c.ebx;  // 0048D663 mov ecx, ebx
        CallAt(c, 0x004B0F70, 0x0048D66A);  // 0048D665 call 0x004B0F70
    }
    c.eax = R32(c.ebx);  // 0048D66A mov eax, [ebx]
    c.eax = c.eax + c.ebp;  // 0048D66C add eax, ebp
    W32(c.eax + 0xCu, c.edi);  // 0048D66E mov [eax+0x0C], edi
    c.edi = R32(0x921D04u);  // 0048D671 mov edi, [0x00921D04]
    c.eax = R32(c.edi + 0x9C8u);  // 0048D677 mov eax, [edi+0x9C8]
    c.edi = c.edi + 0x9C0u;  // 0048D67D add edi, 0x9C0
    if (c.esi >= c.eax) {  // 0048D685 jb 0x0048D696
        c.eax = c.esi + 0x4u;  // 0048D687 lea eax, [esi+0x04]
        Push(c, c.eax);  // 0048D68A push eax
        c.ecx = c.esi + 0x1u;  // 0048D68B lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 0048D68E push ecx
        c.ecx = c.edi;  // 0048D68F mov ecx, edi
        CallAt(c, 0x004B0F70, 0x0048D696);  // 0048D691 call 0x004B0F70
    }
    c.eax = R32(c.edi);  // 0048D696 mov eax, [edi]
    SetLow8(c.edx, uint32_t(R8(c.esp + 0x30u)));  // 0048D698 mov dl, byte ptr [esp+0x30]
    c.ecx = R32(c.esp + 0x10u);  // 0048D69C mov ecx, [esp+0x10]
    c.eax = c.eax + c.ebp;  // 0048D6A0 add eax, ebp
    W8(c.eax + 0x4u, uint8_t((c.edx & 0xFF)));  // 0048D6A2 mov byte ptr [eax+0x04], dl
    c.eax = R32(0x8C6244u);  // 0048D6A5 mov eax, [0x008C6244]
    c.edi = R32(0x921D04u);  // 0048D6AA mov edi, [0x00921D04]
    c.edi = c.edi + 0x9C0u;  // 0048D6B0 add edi, 0x9C0
    c.ebx = c.ecx + c.eax * 2;  // 0048D6B6 lea ebx, [ecx+eax*2]
    if (c.esi >= R32(c.edi + 0x8u)) {  // 0048D6BC jb 0x0048D6CB
        c.edx = c.esi + 0x4u;  // 0048D6BE lea edx, [esi+0x04]
        Push(c, c.edx);  // 0048D6C1 push edx
        c.esi = c.esi + 1u;  // 0048D6C2 inc esi
        Push(c, c.esi);  // 0048D6C3 push esi
        c.ecx = c.edi;  // 0048D6C4 mov ecx, edi
        CallAt(c, 0x004B0F70, 0x0048D6CB);  // 0048D6C6 call 0x004B0F70
    }
    c.edi = R32(c.edi);  // 0048D6CB mov edi, [edi]
    c.edi = c.edi + c.ebp;  // 0048D6CD add edi, ebp
    W32(c.edi + 0x8u, c.ebx);  // 0048D6CF mov [edi+0x08], ebx
    c.ecx = R32(c.esp + 0x1Cu);  // 0048D6D2 mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 0048D6D6 mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 0048D6DD pop edi
    c.esi = Pop(c);  // 0048D6DE pop esi
    c.ebp = Pop(c);  // 0048D6DF pop ebp
    c.ebx = Pop(c);  // 0048D6E0 pop ebx
    c.esp = c.esp + 0x18u;  // 0048D6E1 add esp, 0x18
    return Ret(c);  // 0048D6E4 ret
loc_0048D6E5:
    c.eax = R32(c.ecx + 0x9C8u);  // 0048D6E5 mov eax, [ecx+0x9C8]
    ua = c.esi; ub = c.eax;
    c.ebx = c.ecx + 0x9C0u;  // 0048D6ED lea ebx, [ecx+0x9C0]
    if (ua >= ub) {  // 0048D6F3 jb 0x0048D704
        c.eax = c.esi + 0x4u;  // 0048D6F5 lea eax, [esi+0x04]
        Push(c, c.eax);  // 0048D6F8 push eax
        c.ecx = c.esi + 0x1u;  // 0048D6F9 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 0048D6FC push ecx
        c.ecx = c.ebx;  // 0048D6FD mov ecx, ebx
        CallAt(c, 0x004B0F70, 0x0048D704);  // 0048D6FF call 0x004B0F70
    }
    c.eax = R32(c.ebx);  // 0048D704 mov eax, [ebx]
    LoadSS(c, 0, R32(0x922EACu));  // 0048D706 movss xmm0, dword ptr [0x00922EAC]
    c.edi = c.esi;  // 0048D70E mov edi, esi
    c.edi = c.edi << 4u;  // 0048D710 shl edi, 0x04
    c.ebp = R32(c.eax + c.edi * 1);  // 0048D713 mov ebp, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 0048D716 add eax, edi
    Push(c, 0x14u);  // 0048D718 push 0x14
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0048D71A movss [esp+0x18], xmm0
    CallAt(c, R32(0x922928u), 0x0048D726);  // 0048D720 call [0x00922928]
    c.ebx = R32(c.esp + 0x30u);  // 0048D726 mov ebx, [esp+0x30]
    c.esp = c.esp + 0x4u;  // 0048D72A add esp, 0x04
    if (c.eax != 0) {  // 0048D72F jz 0x0048D74D
        c.edx = R32(c.esp + 0x14u);  // 0048D731 mov edx, [esp+0x14]
        W32(c.eax, 0x7F8FE8u);  // 0048D735 mov dword ptr [eax], 0x7F8FE8
        W32(c.eax + 0x4u, 0x489870u);  // 0048D73B mov dword ptr [eax+0x04], 0x489870
        W32(c.eax + 0x8u, c.ebx);  // 0048D742 mov [eax+0x08], ebx
        W32(c.eax + 0xCu, c.ebp);  // 0048D745 mov [eax+0x0C], ebp
        W32(c.eax + 0x10u, c.edx);  // 0048D748 mov [eax+0x10], edx
        goto loc_0048D74F;  // 0048D74B jmp 0x0048D74F
    }
    c.eax = 0u;  // 0048D74D xor eax, eax
loc_0048D74F:
    Push(c, 0x0u);  // 0048D74F push 0x00
    Push(c, c.eax);  // 0048D751 push eax
    Push(c, c.ebx);  // 0048D752 push ebx
    Push(c, 0x0u);  // 0048D753 push 0x00
    Push(c, 0x0u);  // 0048D755 push 0x00
    Push(c, 0x0u);  // 0048D757 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0048D75F);  // 0048D759 call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 0048D75F add esp, 0x14
    c.eax = c.esp;  // 0048D762 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0048D764 mov [esp+0x18], esp
    W32(c.eax, c.ebx);  // 0048D768 mov [eax], ebx
    CallAt(c, 0x004702E0, 0x0048D76F);  // 0048D76A call 0x004702E0
    Push(c, c.esi);  // 0048D76F push esi
    W8(c.eax, uint8_t(0x1u));  // 0048D770 mov byte ptr [eax], 0x01
    c.eax = c.esp + 0x20u;  // 0048D773 lea eax, [esp+0x20]
    Push(c, 0x7FAC94u);  // 0048D777 push 0x7FAC94
    Push(c, c.eax);  // 0048D77C push eax
    CallAt(c, 0x0011A7D0, 0x0048D782);  // 0048D77D call 0x0011A7D0
    c.esp = c.esp + 0x10u;  // 0048D782 add esp, 0x10
    Push(c, c.eax);  // 0048D785 push eax
    Push(c, c.ebx);  // 0048D786 push ebx
    W32(c.esp + 0x2Cu, 0x1u);  // 0048D787 mov dword ptr [esp+0x2C], 0x01
    CallAt(c, 0x0011DB20, 0x0048D794);  // 0048D78F call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0048D794 add esp, 0x04
    if (c.eax == 0) {  // 0048D799 jnz 0x0048D7A0
        c.eax = 0x922E94u;  // 0048D79B mov eax, 0x922E94
    }
    Push(c, 0xD5C6FAD0u);  // 0048D7A0 push 0xD5C6FAD0
    c.ecx = c.eax;  // 0048D7A5 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x0048D7AC);  // 0048D7A7 call 0x00458DA0
    c.ecx = c.eax;  // 0048D7AC mov ecx, eax
    CallAt(c, 0x0011D600, 0x0048D7B3);  // 0048D7AE call 0x0011D600
    c.ecx = c.esp + 0x18u;  // 0048D7B3 lea ecx, [esp+0x18]
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0048D7B7 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0048D7C4);  // 0048D7BF call 0x0011D640
    c.ebp = R32(0x921D04u);  // 0048D7C4 mov ebp, [0x00921D04]
    c.eax = R32(c.ebp + 0x9C8u);  // 0048D7CA mov eax, [ebp+0x9C8]
    c.ebp = c.ebp + 0x9C0u;  // 0048D7D0 add ebp, 0x9C0
    if (c.esi >= c.eax) {  // 0048D7D8 jb 0x0048D7E9
        c.ecx = c.esi + 0x4u;  // 0048D7DA lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 0048D7DD push ecx
        c.edx = c.esi + 0x1u;  // 0048D7DE lea edx, [esi+0x01]
        Push(c, c.edx);  // 0048D7E1 push edx
        c.ecx = c.ebp;  // 0048D7E2 mov ecx, ebp
        CallAt(c, 0x004B0F70, 0x0048D7E9);  // 0048D7E4 call 0x004B0F70
    }
    c.eax = R32(c.ebp);  // 0048D7E9 mov eax, [ebp]
    c.eax = c.eax + c.edi;  // 0048D7EC add eax, edi
    W32(c.eax + 0xCu, c.ebx);  // 0048D7EE mov [eax+0x0C], ebx
    c.ebx = R32(0x921D04u);  // 0048D7F1 mov ebx, [0x00921D04]
    c.eax = R32(c.ebx + 0x9C8u);  // 0048D7F7 mov eax, [ebx+0x9C8]
    c.ebx = c.ebx + 0x9C0u;  // 0048D7FD add ebx, 0x9C0
    if (c.esi >= c.eax) {  // 0048D805 jb 0x0048D816
        c.eax = c.esi + 0x4u;  // 0048D807 lea eax, [esi+0x04]
        Push(c, c.eax);  // 0048D80A push eax
        c.ecx = c.esi + 0x1u;  // 0048D80B lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 0048D80E push ecx
        c.ecx = c.ebx;  // 0048D80F mov ecx, ebx
        CallAt(c, 0x004B0F70, 0x0048D816);  // 0048D811 call 0x004B0F70
    }
    c.eax = R32(c.ebx);  // 0048D816 mov eax, [ebx]
    SetLow8(c.edx, uint32_t(R8(c.esp + 0x30u)));  // 0048D818 mov dl, byte ptr [esp+0x30]
    c.eax = c.eax + c.edi;  // 0048D81C add eax, edi
    W8(c.eax + 0x4u, uint8_t((c.edx & 0xFF)));  // 0048D81E mov byte ptr [eax+0x04], dl
    c.ebx = R32(0x921D04u);  // 0048D821 mov ebx, [0x00921D04]
    c.eax = R32(c.ebx + 0x9C8u);  // 0048D827 mov eax, [ebx+0x9C8]
    c.ebx = c.ebx + 0x9C0u;  // 0048D82D add ebx, 0x9C0
    if (c.esi >= c.eax) {  // 0048D835 jb 0x0048D844
        c.eax = c.esi + 0x4u;  // 0048D837 lea eax, [esi+0x04]
        Push(c, c.eax);  // 0048D83A push eax
        c.esi = c.esi + 1u;  // 0048D83B inc esi
        Push(c, c.esi);  // 0048D83C push esi
        c.ecx = c.ebx;  // 0048D83D mov ecx, ebx
        CallAt(c, 0x004B0F70, 0x0048D844);  // 0048D83F call 0x004B0F70
    }
    c.eax = R32(c.ebx);  // 0048D844 mov eax, [ebx]
    c.ecx = R32(c.esp + 0x10u);  // 0048D846 mov ecx, [esp+0x10]
    c.eax = c.eax + c.edi;  // 0048D84A add eax, edi
    W32(c.eax + 0x8u, c.ecx);  // 0048D84C mov [eax+0x08], ecx
loc_0048D84F:
    c.ecx = R32(c.esp + 0x1Cu);  // 0048D84F mov ecx, [esp+0x1C]
    c.edi = Pop(c);  // 0048D853 pop edi
    c.esi = Pop(c);  // 0048D854 pop esi
    c.ebp = Pop(c);  // 0048D855 pop ebp
    W32(c.fs_base, c.ecx);  // 0048D856 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0048D85D pop ebx
    c.esp = c.esp + 0x18u;  // 0048D85E add esp, 0x18
    return Ret(c);  // 0048D861 ret
}

// BroLvl_oran_AirshowSetup (0048E610): spawns the fighters and runs the flak setups; calls DynArray_Resize, BroLvl_oran_SpawnFriendlyFighters, BroLvl_oran_SpawnEnemyFighter, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, ScrField_C4DEF844_ORAN, BroLvl_prologue_DynArray_CopyCtor, BroLvl_prologue_DynArray_At_Resize, BroLvl_oran_RunTwoArrayCalls_A, FUN_0048cf30, FUN_0048b5f0, BroLvl_oran_RunTwoArrayCalls_B, FUN_0048d3e0, Scr_Free; the script interface's 0x922214, 0x922210, 0x922540, 0x92222C, 0x9223C4; a loop; an SEH frame
void BroLvl_oran_AirshowSetup(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0048E610 push 0xFFFFFFFF
    Push(c, 0x341699u);  // 0048E612 push 0x341699
    c.eax = R32(c.fs_base);  // 0048E617 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0048E61D push eax
    W32(c.fs_base, c.esp);  // 0048E61E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 0048E625 sub esp, 0x14
    Push(c, c.ebx);  // 0048E628 push ebx
    Push(c, c.ebp);  // 0048E629 push ebp
    Push(c, c.esi);  // 0048E62A push esi
    Push(c, c.edi);  // 0048E62B push edi
    ua = uint32_t(R8(0x921D38u)); ub = 0x1u;
    W32(c.esp + 0x2Cu, 0x0u);  // 0048E633 mov dword ptr [esp+0x2C], 0x00
    if ((ua & ub) == 0) {  // 0048E63B jnz 0x0048E64E
        W32(0x921D38u, R32(0x921D38u) | 0x1u);  // 0048E63D or dword ptr [0x00921D38], 0x01
        W32(0x921D34u, 0x0u);  // 0048E644 mov dword ptr [0x00921D34], 0x00
    }
    c.eax = R32(0x921D04u);  // 0048E64E mov eax, [0x00921D04]
    c.ecx = R32(c.eax + 0x8BCu);  // 0048E653 mov ecx, [eax+0x8BC]
    ua = c.ecx;
    W8(c.esp + 0x18u, uint8_t(0x0u));  // 0048E65B mov byte ptr [esp+0x18], 0x00
    if (ua == 0) {  // 0048E660 jnz 0x0048E667
        W8(c.esp + 0x18u, uint8_t(0x1u));  // 0048E662 mov byte ptr [esp+0x18], 0x01
    }
    c.ecx = R32(c.esp + 0x3Cu);  // 0048E667 mov ecx, [esp+0x3C]
    c.eax = 0u;  // 0048E66B xor eax, eax
    c.esi = 0u;  // 0048E66D xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > 0) ? 1u : 0u);  // 0048E671 setnle al
    if (c.eax == 0) goto loc_0048EA9F;  // 0048E676 jz 0x0048EA9F
    c.ebx = R32(c.esp + 0x40u);  // 0048E67C mov ebx, [esp+0x40]
loc_0048E680:
    if (c.esi >= c.ecx) {  // 0048E682 jb 0x0048E695
        c.edx = c.esi + 0x4u;  // 0048E684 lea edx, [esi+0x04]
        Push(c, c.edx);  // 0048E687 push edx
        c.eax = c.esi + 0x1u;  // 0048E688 lea eax, [esi+0x01]
        Push(c, c.eax);  // 0048E68B push eax
        c.ecx = c.esp + 0x3Cu;  // 0048E68C lea ecx, [esp+0x3C]
        CallAt(c, 0x00015A90, 0x0048E695);  // 0048E690 call 0x00015A90
    }
    c.ecx = R32(c.esp + 0x34u);  // 0048E695 mov ecx, [esp+0x34]
    c.edi = c.ecx + c.esi * 4;  // 0048E699 lea edi, [ecx+esi*4]
    c.eax = c.edi;  // 0048E69C mov eax, edi
    c.edx = R32(c.eax);  // 0048E69E mov edx, [eax]
    Push(c, c.edx);  // 0048E6A0 push edx
    CallAt(c, R32(0x922214u), 0x0048E6A7);  // 0048E6A1 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0048E6A7 add esp, 0x04
    if (c.eax != 0) goto loc_0048E704;  // 0048E6AC jnz 0x0048E704
    c.eax = R32(0x921D04u);  // 0048E6AE mov eax, [0x00921D04]
    c.eax = R32(c.eax + 0x8BCu);  // 0048E6B3 mov eax, [eax+0x8BC]
    if (c.eax != 0x6u) goto loc_0048EA8B;  // 0048E6BC jnz 0x0048EA8B
    if ((c.ebx & 0xFF) == uint32_t(R8(0x921D18u))) {  // 0048E6C8 jnz 0x0048E6DC
        Push(c, c.ecx);  // 0048E6CA push ecx
        c.eax = c.esp;  // 0048E6CB mov eax, esp
        W32(c.esp + 0x24u, c.esp);  // 0048E6CD mov [esp+0x24], esp
        Push(c, c.esi);  // 0048E6D1 push esi
        W8(c.eax, uint8_t(0x1u));  // 0048E6D2 mov byte ptr [eax], 0x01
        CallAt(c, 0x00489F40, 0x0048E6DA);  // 0048E6D5 call 0x00489F40
        goto loc_0048E701;  // 0048E6DA jmp 0x0048E701
    }
    if (c.eax != 0x6u) goto loc_0048EA8B;  // 0048E6DF jnz 0x0048EA8B
    if ((c.ebx & 0xFF) != uint32_t(R8(0x8C6268u))) goto loc_0048EA8B;  // 0048E6EB jnz 0x0048EA8B
    Push(c, c.ecx);  // 0048E6F1 push ecx
    c.eax = c.esp;  // 0048E6F2 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0048E6F4 mov [esp+0x24], esp
    Push(c, c.esi);  // 0048E6F8 push esi
    W8(c.eax, uint8_t(0x1u));  // 0048E6F9 mov byte ptr [eax], 0x01
    CallAt(c, 0x0048A280, 0x0048E701);  // 0048E6FC call 0x0048A280
loc_0048E701:
    c.esp = c.esp + 0x8u;  // 0048E701 add esp, 0x08
loc_0048E704:
    if (c.esi >= R32(c.esp + 0x3Cu)) {  // 0048E708 jb 0x0048E722
        c.ecx = c.esi + 0x4u;  // 0048E70A lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 0048E70D push ecx
        c.edx = c.esi + 0x1u;  // 0048E70E lea edx, [esi+0x01]
        Push(c, c.edx);  // 0048E711 push edx
        c.ecx = c.esp + 0x3Cu;  // 0048E712 lea ecx, [esp+0x3C]
        CallAt(c, 0x00015A90, 0x0048E71B);  // 0048E716 call 0x00015A90
        c.eax = R32(c.esp + 0x34u);  // 0048E71B mov eax, [esp+0x34]
        c.edi = c.eax + c.esi * 4;  // 0048E71F lea edi, [eax+esi*4]
    }
    c.eax = c.edi;  // 0048E722 mov eax, edi
    c.eax = R32(c.eax);  // 0048E724 mov eax, [eax]
    Push(c, c.eax);  // 0048E726 push eax
    CallAt(c, R32(0x922210u), 0x0048E72D);  // 0048E727 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 0048E72D add esp, 0x04
    if (c.eax == 0) goto loc_0048EA8B;  // 0048E732 jz 0x0048EA8B
    if (c.esi >= R32(c.esp + 0x3Cu)) {  // 0048E73C jb 0x0048E756
        c.ecx = c.esi + 0x4u;  // 0048E73E lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 0048E741 push ecx
        c.edx = c.esi + 0x1u;  // 0048E742 lea edx, [esi+0x01]
        Push(c, c.edx);  // 0048E745 push edx
        c.ecx = c.esp + 0x3Cu;  // 0048E746 lea ecx, [esp+0x3C]
        CallAt(c, 0x00015A90, 0x0048E74F);  // 0048E74A call 0x00015A90
        c.eax = R32(c.esp + 0x34u);  // 0048E74F mov eax, [esp+0x34]
        c.edi = c.eax + c.esi * 4;  // 0048E753 lea edi, [eax+esi*4]
    }
    c.eax = c.edi;  // 0048E756 mov eax, edi
    c.eax = R32(c.eax);  // 0048E758 mov eax, [eax]
    Push(c, c.eax);  // 0048E75A push eax
    CallAt(c, 0x0011DB20, 0x0048E760);  // 0048E75B call 0x0011DB20
    c.ebp = c.eax;  // 0048E760 mov ebp, eax
    c.esp = c.esp + 0x4u;  // 0048E762 add esp, 0x04
    if (c.ebp == 0) {  // 0048E767 jnz 0x0048E76E
        c.ebp = 0x922E94u;  // 0048E769 mov ebp, 0x922E94
    }
    Push(c, 0x19C98AF3u);  // 0048E76E push 0x19C98AF3
    c.ecx = c.ebp;  // 0048E773 mov ecx, ebp
    CallAt(c, 0x0011DB70, 0x0048E77A);  // 0048E775 call 0x0011DB70
    if (c.eax == 0) {  // 0048E77C jnz 0x0048E799
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0048E77E mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x1Cu, uint8_t((c.ecx & 0xFF)));  // 0048E784 mov byte ptr [esp+0x1C], cl
        c.edx = R32(c.esp + 0x1Cu);  // 0048E788 mov edx, [esp+0x1C]
        Push(c, c.edx);  // 0048E78C push edx
        Push(c, 0x19C98AF3u);  // 0048E78D push 0x19C98AF3
        c.ecx = c.ebp;  // 0048E792 mov ecx, ebp
        CallAt(c, 0x0011EA10, 0x0048E799);  // 0048E794 call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) != 0x0u) goto loc_0048EA8B;  // 0048E79C jnz 0x0048EA8B
    if (c.esi >= R32(c.esp + 0x3Cu)) {  // 0048E7A6 jb 0x0048E7C0
        c.eax = c.esi + 0x4u;  // 0048E7A8 lea eax, [esi+0x04]
        Push(c, c.eax);  // 0048E7AB push eax
        c.ecx = c.esi + 0x1u;  // 0048E7AC lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 0048E7AF push ecx
        c.ecx = c.esp + 0x3Cu;  // 0048E7B0 lea ecx, [esp+0x3C]
        CallAt(c, 0x00015A90, 0x0048E7B9);  // 0048E7B4 call 0x00015A90
        c.edx = R32(c.esp + 0x34u);  // 0048E7B9 mov edx, [esp+0x34]
        c.edi = c.edx + c.esi * 4;  // 0048E7BD lea edi, [edx+esi*4]
    }
    Push(c, c.ecx);  // 0048E7C0 push ecx
    c.eax = c.edi;  // 0048E7C1 mov eax, edi
    c.eax = R32(c.eax);  // 0048E7C3 mov eax, [eax]
    c.ecx = c.esp;  // 0048E7C5 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 0048E7C7 mov [esp+0x24], esp
    W32(c.ecx, c.eax);  // 0048E7CB mov [ecx], eax
    CallAt(c, 0x00470660, 0x0048E7D2);  // 0048E7CD call 0x00470660
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0048E7D2 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0048E7D4 add esp, 0x04
    if ((c.ecx & 0xFF) != 0) goto loc_0048EA8B;  // 0048E7D9 jnz 0x0048EA8B
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x18u)));  // 0048E7DF mov al, byte ptr [esp+0x18]
    if ((c.eax & 0xFF) != 0) {  // 0048E7E5 jz 0x0048E812
        if (c.esi >= R32(c.esp + 0x3Cu)) {  // 0048E7EB jb 0x0048E805
            c.ecx = c.esi + 0x4u;  // 0048E7ED lea ecx, [esi+0x04]
            Push(c, c.ecx);  // 0048E7F0 push ecx
            c.edx = c.esi + 0x1u;  // 0048E7F1 lea edx, [esi+0x01]
            Push(c, c.edx);  // 0048E7F4 push edx
            c.ecx = c.esp + 0x3Cu;  // 0048E7F5 lea ecx, [esp+0x3C]
            CallAt(c, 0x00015A90, 0x0048E7FE);  // 0048E7F9 call 0x00015A90
            c.eax = R32(c.esp + 0x34u);  // 0048E7FE mov eax, [esp+0x34]
            c.edi = c.eax + c.esi * 4;  // 0048E802 lea edi, [eax+esi*4]
        }
        Push(c, c.ebx);  // 0048E805 push ebx
        Push(c, c.ecx);  // 0048E806 push ecx
        c.ecx = R32(c.edi);  // 0048E807 mov ecx, [edi]
        c.eax = c.esp;  // 0048E809 mov eax, esp
        W32(c.eax, c.ecx);  // 0048E80B mov [eax], ecx
        goto loc_0048EA7F;  // 0048E80D jmp 0x0048EA7F
    }
    c.edx = R32(0x921D04u);  // 0048E812 mov edx, [0x00921D04]
    if (uint32_t(R8(c.edx + 0x98Cu)) != 0x1u) goto loc_0048E872;  // 0048E81F jnz 0x0048E872
    if ((c.ebx & 0xFF) != uint32_t(R8(0x8C6268u))) goto loc_0048E872;  // 0048E827 jnz 0x0048E872
    c.esp = c.esp - 0xCu;  // 0048E829 sub esp, 0x0C
    c.eax = c.esp + 0x40u;  // 0048E82C lea eax, [esp+0x40]
    c.ecx = c.esp;  // 0048E830 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0048E832 mov [esp+0x2C], esp
    Push(c, c.eax);  // 0048E836 push eax
    CallAt(c, 0x0045CB50, 0x0048E83C);  // 0048E837 call 0x0045CB50
    Push(c, c.esi);  // 0048E83C push esi
    c.ecx = c.esp + 0x44u;  // 0048E83D lea ecx, [esp+0x44]
    W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 0048E841 mov byte ptr [esp+0x3C], 0x01
    CallAt(c, 0x0045CB70, 0x0048E84B);  // 0048E846 call 0x0045CB70
    c.edx = R32(c.eax);  // 0048E84B mov edx, [eax]
    Push(c, c.ecx);  // 0048E84D push ecx
    c.ecx = c.esp;  // 0048E84E mov ecx, esp
    c.eax = c.esp + 0x22u;  // 0048E850 lea eax, [esp+0x22]
    W32(c.esp + 0x30u, c.esp);  // 0048E854 mov [esp+0x30], esp
    Push(c, c.eax);  // 0048E858 push eax
    W32(c.ecx, c.edx);  // 0048E859 mov [ecx], edx
    W8(c.esp + 0x40u, uint8_t(0x0u));  // 0048E85B mov byte ptr [esp+0x40], 0x00
    CallAt(c, 0x0048E100, 0x0048E865);  // 0048E860 call 0x0048E100
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0048E865 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x14u;  // 0048E867 add esp, 0x14
    if ((c.ecx & 0xFF) != 0) goto loc_0048EA8B;  // 0048E86C jnz 0x0048EA8B
loc_0048E872:
    c.ecx = R32(0x921D04u);  // 0048E872 mov ecx, [0x00921D04]
    if (uint32_t(R8(c.ecx + 0x98Cu)) != 0x1u) goto loc_0048E8A4;  // 0048E87F jnz 0x0048E8A4
    if ((c.ebx & 0xFF) != uint32_t(R8(0x921D18u))) goto loc_0048E8A4;  // 0048E887 jnz 0x0048E8A4
    Push(c, c.esi);  // 0048E889 push esi
    c.ecx = c.esp + 0x38u;  // 0048E88A lea ecx, [esp+0x38]
    CallAt(c, 0x0045CB70, 0x0048E893);  // 0048E88E call 0x0045CB70
    c.eax = R32(c.eax);  // 0048E893 mov eax, [eax]
    Push(c, c.eax);  // 0048E895 push eax
    CallAt(c, R32(0x922540u), 0x0048E89C);  // 0048E896 call [0x00922540]
    c.esp = c.esp + 0x4u;  // 0048E89C add esp, 0x04
    goto loc_0048EA8B;  // 0048E89F jmp 0x0048EA8B
loc_0048E8A4:
    Push(c, 0x64u);  // 0048E8A4 push 0x64
    CallAt(c, R32(0x92222Cu), 0x0048E8AC);  // 0048E8A6 call [0x0092222C]
    c.edi = R32(0x8C621Cu);  // 0048E8AC mov edi, [0x008C621C]
    c.edx = 0u;  // 0048E8B2 xor edx, edx
    c.esp = c.esp + 0x4u;  // 0048E8B4 add esp, 0x04
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.edi)) ? 1u : 0u);  // 0048E8B9 setl dl
    c.eax = c.edx;  // 0048E8BC mov eax, edx
    if (c.eax != 0) {  // 0048E8C0 jz 0x0048E8EF
        Push(c, c.ebx);  // 0048E8C2 push ebx
        Push(c, c.esi);  // 0048E8C3 push esi
        c.ecx = c.esp + 0x3Cu;  // 0048E8C4 lea ecx, [esp+0x3C]
        CallAt(c, 0x0045CB70, 0x0048E8CD);  // 0048E8C8 call 0x0045CB70
        c.eax = R32(c.eax);  // 0048E8CD mov eax, [eax]
        Push(c, c.ecx);  // 0048E8CF push ecx
        c.ecx = c.esp;  // 0048E8D0 mov ecx, esp
        W32(c.ecx, c.eax);  // 0048E8D2 mov [ecx], eax
        c.ecx = c.esp + 0x1Bu;  // 0048E8D4 lea ecx, [esp+0x1B]
        W32(c.esp + 0x28u, c.esp);  // 0048E8D8 mov [esp+0x28], esp
        Push(c, c.ecx);  // 0048E8DC push ecx
        CallAt(c, 0x0048CF30, 0x0048E8E2);  // 0048E8DD call 0x0048CF30
        SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0048E8E2 mov cl, byte ptr [eax]
        c.esp = c.esp + 0xCu;  // 0048E8E4 add esp, 0x0C
        if ((c.ecx & 0xFF) != 0) goto loc_0048EA8B;  // 0048E8E9 jnz 0x0048EA8B
    }
    c.eax = R32(0x921D04u);  // 0048E8EF mov eax, [0x00921D04]
    c.ecx = R32(c.eax + 0x8BCu);  // 0048E8F4 mov ecx, [eax+0x8BC]
    if (c.ecx != 0x7u) goto loc_0048EA16;  // 0048E8FD jnz 0x0048EA16
    c.ecx = R32(c.eax + 0x9CCu);  // 0048E903 mov ecx, [eax+0x9CC]
    c.edx = 0u;  // 0048E909 xor edx, edx
    SetLow8(c.edx, (int32_t(c.ecx) > 0) ? 1u : 0u);  // 0048E90D setnle dl
    c.ecx = c.edx;  // 0048E910 mov ecx, edx
    if (c.ecx == 0) goto loc_0048E9E5;  // 0048E914 jz 0x0048E9E5
    if ((c.ebx & 0xFF) != uint32_t(R8(0x8C6268u))) goto loc_0048E9E5;  // 0048E920 jnz 0x0048E9E5
    c.eax = R32(c.eax + 0x920u);  // 0048E926 mov eax, [eax+0x920]
    c.ecx = R32(0x8C624Cu);  // 0048E92C mov ecx, [0x008C624C]
    c.edi = c.eax + c.ecx * 1;  // 0048E932 lea edi, [eax+ecx*1]
    CallAt(c, R32(0x9223C4u), 0x0048E93B);  // 0048E935 call [0x009223C4]
    c.edx = 0u;  // 0048E93B xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) > int32_t(c.edi)) ? 1u : 0u);  // 0048E93F setnle dl
    c.eax = c.edx;  // 0048E942 mov eax, edx
    if (c.eax == 0) goto loc_0048E9E5;  // 0048E946 jz 0x0048E9E5
    Push(c, c.esi);  // 0048E94C push esi
    c.esp = c.esp - 0xCu;  // 0048E94D sub esp, 0x0C
    c.eax = c.esp + 0x44u;  // 0048E950 lea eax, [esp+0x44]
    c.ecx = c.esp;  // 0048E954 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0048E956 mov [esp+0x30], esp
    Push(c, c.eax);  // 0048E95A push eax
    CallAt(c, 0x0045CB50, 0x0048E960);  // 0048E95B call 0x0045CB50
    Push(c, c.esi);  // 0048E960 push esi
    c.ecx = c.esp + 0x48u;  // 0048E961 lea ecx, [esp+0x48]
    W8(c.esp + 0x40u, uint8_t(0x2u));  // 0048E965 mov byte ptr [esp+0x40], 0x02
    CallAt(c, 0x0045CB70, 0x0048E96F);  // 0048E96A call 0x0045CB70
    c.edx = R32(c.eax);  // 0048E96F mov edx, [eax]
    Push(c, c.ecx);  // 0048E971 push ecx
    c.ecx = c.esp;  // 0048E972 mov ecx, esp
    c.eax = c.esp + 0x28u;  // 0048E974 lea eax, [esp+0x28]
    W32(c.esp + 0x34u, c.esp);  // 0048E978 mov [esp+0x34], esp
    Push(c, c.eax);  // 0048E97C push eax
    W32(c.ecx, c.edx);  // 0048E97D mov [ecx], edx
    W8(c.esp + 0x44u, uint8_t(0x0u));  // 0048E97F mov byte ptr [esp+0x44], 0x00
    CallAt(c, 0x0048B5F0, 0x0048E989);  // 0048E984 call 0x0048B5F0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0048E989 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x18u;  // 0048E98B add esp, 0x18
    if ((c.ecx & 0xFF) != 0) {  // 0048E990 jz 0x0048E9B4
        CallAt(c, R32(0x9223C4u), 0x0048E998);  // 0048E992 call [0x009223C4]
        c.ecx = R32(0x921D04u);  // 0048E998 mov ecx, [0x00921D04]
        W32(c.ecx + 0x920u, c.eax);  // 0048E99E mov [ecx+0x920], eax
        c.eax = R32(0x921D04u);  // 0048E9A4 mov eax, [0x00921D04]
        W32(c.eax + 0x9CCu, R32(c.eax + 0x9CCu) - 1u);  // 0048E9A9 dec [eax+0x9CC]
        goto loc_0048EA8B;  // 0048E9AF jmp 0x0048EA8B
    }
    Push(c, c.ebx);  // 0048E9B4 push ebx
    Push(c, c.esi);  // 0048E9B5 push esi
    c.esp = c.esp - 0xCu;  // 0048E9B6 sub esp, 0x0C
    c.edx = c.esp + 0x48u;  // 0048E9B9 lea edx, [esp+0x48]
    c.ecx = c.esp;  // 0048E9BD mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 0048E9BF mov [esp+0x34], esp
    Push(c, c.edx);  // 0048E9C3 push edx
    CallAt(c, 0x0045CB50, 0x0048E9C9);  // 0048E9C4 call 0x0045CB50
    Push(c, c.esi);  // 0048E9C9 push esi
    c.ecx = c.esp + 0x4Cu;  // 0048E9CA lea ecx, [esp+0x4C]
    W8(c.esp + 0x44u, uint8_t(0x3u));  // 0048E9CE mov byte ptr [esp+0x44], 0x03
    CallAt(c, 0x0045CB70, 0x0048E9D8);  // 0048E9D3 call 0x0045CB70
    c.eax = R32(c.eax);  // 0048E9D8 mov eax, [eax]
    Push(c, c.ecx);  // 0048E9DA push ecx
    c.ecx = c.esp;  // 0048E9DB mov ecx, esp
    W32(c.ecx, c.eax);  // 0048E9DD mov [ecx], eax
    c.ecx = c.esp + 0x2Du;  // 0048E9DF lea ecx, [esp+0x2D]
    goto loc_0048EA4A;  // 0048E9E3 jmp 0x0048EA4A
loc_0048E9E5:
    Push(c, c.ebx);  // 0048E9E5 push ebx
    Push(c, c.esi);  // 0048E9E6 push esi
    c.esp = c.esp - 0xCu;  // 0048E9E7 sub esp, 0x0C
    c.edx = c.esp + 0x48u;  // 0048E9EA lea edx, [esp+0x48]
    c.ecx = c.esp;  // 0048E9EE mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 0048E9F0 mov [esp+0x34], esp
    Push(c, c.edx);  // 0048E9F4 push edx
    CallAt(c, 0x0045CB50, 0x0048E9FA);  // 0048E9F5 call 0x0045CB50
    Push(c, c.esi);  // 0048E9FA push esi
    c.ecx = c.esp + 0x4Cu;  // 0048E9FB lea ecx, [esp+0x4C]
    W8(c.esp + 0x44u, uint8_t(0x4u));  // 0048E9FF mov byte ptr [esp+0x44], 0x04
    CallAt(c, 0x0045CB70, 0x0048EA09);  // 0048EA04 call 0x0045CB70
    c.eax = R32(c.eax);  // 0048EA09 mov eax, [eax]
    Push(c, c.ecx);  // 0048EA0B push ecx
    c.ecx = c.esp;  // 0048EA0C mov ecx, esp
    W32(c.ecx, c.eax);  // 0048EA0E mov [ecx], eax
    c.ecx = c.esp + 0x2Eu;  // 0048EA10 lea ecx, [esp+0x2E]
    goto loc_0048EA4A;  // 0048EA14 jmp 0x0048EA4A
loc_0048EA16:
    if (c.ecx != 0x6u) goto loc_0048EA8B;  // 0048EA19 jnz 0x0048EA8B
    Push(c, c.ebx);  // 0048EA1B push ebx
    Push(c, c.esi);  // 0048EA1C push esi
    c.esp = c.esp - 0xCu;  // 0048EA1D sub esp, 0x0C
    c.edx = c.esp + 0x48u;  // 0048EA20 lea edx, [esp+0x48]
    c.ecx = c.esp;  // 0048EA24 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 0048EA26 mov [esp+0x34], esp
    Push(c, c.edx);  // 0048EA2A push edx
    CallAt(c, 0x0045CB50, 0x0048EA30);  // 0048EA2B call 0x0045CB50
    Push(c, c.esi);  // 0048EA30 push esi
    c.ecx = c.esp + 0x4Cu;  // 0048EA31 lea ecx, [esp+0x4C]
    W8(c.esp + 0x44u, uint8_t(0x5u));  // 0048EA35 mov byte ptr [esp+0x44], 0x05
    CallAt(c, 0x0045CB70, 0x0048EA3F);  // 0048EA3A call 0x0045CB70
    c.eax = R32(c.eax);  // 0048EA3F mov eax, [eax]
    Push(c, c.ecx);  // 0048EA41 push ecx
    c.ecx = c.esp;  // 0048EA42 mov ecx, esp
    W32(c.ecx, c.eax);  // 0048EA44 mov [ecx], eax
    c.ecx = c.esp + 0x2Fu;  // 0048EA46 lea ecx, [esp+0x2F]
loc_0048EA4A:
    W32(c.esp + 0x38u, c.esp);  // 0048EA4A mov [esp+0x38], esp
    Push(c, c.ecx);  // 0048EA4E push ecx
    W8(c.esp + 0x48u, uint8_t(0x0u));  // 0048EA4F mov byte ptr [esp+0x48], 0x00
    CallAt(c, 0x0048E230, 0x0048EA59);  // 0048EA54 call 0x0048E230
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0048EA59 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x1Cu;  // 0048EA5B add esp, 0x1C
    W8(c.esp + 0x18u, uint8_t(((c.ecx & 0xFF) == 0) ? 1u : 0u));  // 0048EA60 setz byte ptr [esp+0x18]
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x18u)));  // 0048EA65 mov al, byte ptr [esp+0x18]
    if ((c.eax & 0xFF) == 0) goto loc_0048EA8B;  // 0048EA6B jz 0x0048EA8B
    Push(c, c.ebx);  // 0048EA6D push ebx
    Push(c, c.esi);  // 0048EA6E push esi
    c.ecx = c.esp + 0x3Cu;  // 0048EA6F lea ecx, [esp+0x3C]
    CallAt(c, 0x0045CB70, 0x0048EA78);  // 0048EA73 call 0x0045CB70
    c.edx = R32(c.eax);  // 0048EA78 mov edx, [eax]
    Push(c, c.ecx);  // 0048EA7A push ecx
    c.ecx = c.esp;  // 0048EA7B mov ecx, esp
    W32(c.ecx, c.edx);  // 0048EA7D mov [ecx], edx
loc_0048EA7F:
    W32(c.esp + 0x28u, c.esp);  // 0048EA7F mov [esp+0x28], esp
    CallAt(c, 0x0048D3E0, 0x0048EA88);  // 0048EA83 call 0x0048D3E0
    c.esp = c.esp + 0x8u;  // 0048EA88 add esp, 0x08
loc_0048EA8B:
    c.ecx = R32(c.esp + 0x3Cu);  // 0048EA8B mov ecx, [esp+0x3C]
    c.esi = c.esi + 1u;  // 0048EA8F inc esi
    c.eax = 0u;  // 0048EA90 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 0048EA94 setl al
    if (c.eax != 0) goto loc_0048E680;  // 0048EA99 jnz 0x0048E680
loc_0048EA9F:
    c.eax = R32(c.esp + 0x34u);  // 0048EA9F mov eax, [esp+0x34]
    ua = c.eax;
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 0048EAA5 mov dword ptr [esp+0x2C], 0xFFFFFFFF
    if (ua != 0) {  // 0048EAAD jz 0x0048EAB8
        Push(c, c.eax);  // 0048EAAF push eax
        CallAt(c, 0x002F5E10, 0x0048EAB5);  // 0048EAB0 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0048EAB5 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x24u);  // 0048EAB8 mov ecx, [esp+0x24]
    c.edi = Pop(c);  // 0048EABC pop edi
    c.esi = Pop(c);  // 0048EABD pop esi
    c.ebp = Pop(c);  // 0048EABE pop ebp
    W32(c.fs_base, c.ecx);  // 0048EABF mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0048EAC6 pop ebx
    c.esp = c.esp + 0x20u;  // 0048EAC7 add esp, 0x20
    return Ret(c);  // 0048EACA ret
}

// BroLvl_oran_InitHalftrackDriverTable (00498390): fills the level object's hash map (hash to value), oran_halftrack_driver; the texts oran_halftrack_driver; calls StringMap_Index_PROLOGUE_461120, ScriptString_SetText, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE
void BroLvl_oran_InitHalftrackDriverTable(X86Context& c) {
    Push(c, c.ebp);  // 00498390 push ebp
    c.ebp = c.esp;  // 00498391 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF8u;  // 00498393 and esp, 0xFFFFFFF8
    c.esp = c.esp - 0x10u;  // 00498396 sub esp, 0x10
    c.ecx = R32(0x921D04u);  // 00498399 mov ecx, [0x00921D04]
    Push(c, c.ebx);  // 0049839F push ebx
    Push(c, c.ebp);  // 004983A0 push ebp
    Push(c, c.esi);  // 004983A1 push esi
    Push(c, c.edi);  // 004983A2 push edi
    Push(c, 0x7F8F00u);  // 004983A3 push 0x7F8F00
    c.eax = c.esp + 0x14u;  // 004983A8 lea eax, [esp+0x14]
    c.edi = 0x3CD0D9EDu;  // 004983AC mov edi, 0x3CD0D9ED
    Push(c, c.eax);  // 004983B1 push eax
    c.ecx = c.ecx + 0x238u;  // 004983B2 add ecx, 0x238
    W32(c.esp + 0x18u, c.edi);  // 004983B8 mov [esp+0x18], edi
    CallAt(c, 0x00461120, 0x004983C1);  // 004983BC call 0x00461120
    c.ecx = c.eax;  // 004983C1 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x004983C8);  // 004983C3 call 0x0011DD20
    c.ecx = c.esp + 0x10u;  // 004983C8 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004983CC push ecx
    c.ecx = R32(0x921D04u);  // 004983CD mov ecx, [0x00921D04]
    c.ebx = 0x8AA69263u;  // 004983D3 mov ebx, 0x8AA69263
    c.ecx = c.ecx + 0x19Cu;  // 004983D8 add ecx, 0x19C
    W32(c.esp + 0x1Cu, c.ebx);  // 004983DE mov [esp+0x1C], ebx
    W32(c.esp + 0x14u, c.edi);  // 004983E2 mov [esp+0x14], edi
    CallAt(c, 0x004641E0, 0x004983EB);  // 004983E6 call 0x004641E0
    c.esi = c.eax;  // 004983EB mov esi, eax
    c.edx = c.esp + 0x18u;  // 004983ED lea edx, [esp+0x18]
    Push(c, c.edx);  // 004983F1 push edx
    c.eax = c.esp + 0x14u;  // 004983F2 lea eax, [esp+0x14]
    Push(c, c.eax);  // 004983F6 push eax
    c.ecx = c.esi;  // 004983F7 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004983FE);  // 004983F9 call 0x0045E6D0
    c.eax = R32(c.esp + 0x10u);  // 004983FE mov eax, [esp+0x10]
    c.ecx = R32(c.esi + 0x8u);  // 00498402 mov ecx, [esi+0x08]
    c.ebp = 0u;  // 00498405 xor ebp, ebp
    if (c.eax == c.ecx) {  // 00498409 jnz 0x00498426
        c.ecx = c.esp + 0x18u;  // 0049840B lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 0049840F push ecx
        c.edx = c.esp + 0x14u;  // 00498410 lea edx, [esp+0x14]
        Push(c, c.edx);  // 00498414 push edx
        c.ecx = c.esi;  // 00498415 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00498417 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0049841B mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00498424);  // 0049841F call 0x004608A0
        c.eax = R32(c.eax);  // 00498424 mov eax, [eax]
    }
    c.ecx = R32(0x8C6BECu);  // 00498426 mov ecx, [0x008C6BEC]
    W32(c.eax + 0xCu, c.ecx);  // 0049842C mov [eax+0x0C], ecx
    c.ecx = R32(0x921D04u);  // 0049842F mov ecx, [0x00921D04]
    c.edx = c.esp + 0x18u;  // 00498435 lea edx, [esp+0x18]
    c.ebx = 0x3453EC23u;  // 00498439 mov ebx, 0x3453EC23
    Push(c, c.edx);  // 0049843E push edx
    c.ecx = c.ecx + 0x19Cu;  // 0049843F add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00498445 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00498449 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00498452);  // 0049844D call 0x004641E0
    c.esi = c.eax;  // 00498452 mov esi, eax
    c.eax = c.esp + 0x10u;  // 00498454 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00498458 push eax
    c.ecx = c.esp + 0x1Cu;  // 00498459 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0049845D push ecx
    c.ecx = c.esi;  // 0049845E mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00498465);  // 00498460 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00498465 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0049846C jnz 0x00498489
        c.edx = c.esp + 0x18u;  // 0049846E lea edx, [esp+0x18]
        Push(c, c.edx);  // 00498472 push edx
        c.eax = c.esp + 0x14u;  // 00498473 lea eax, [esp+0x14]
        Push(c, c.eax);  // 00498477 push eax
        c.ecx = c.esi;  // 00498478 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0049847A mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0049847E mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00498487);  // 00498482 call 0x004608A0
        c.eax = R32(c.eax);  // 00498487 mov eax, [eax]
    }
    c.ecx = R32(0x8C6BF8u);  // 00498489 mov ecx, [0x008C6BF8]
    W32(c.eax + 0xCu, c.ecx);  // 0049848F mov [eax+0x0C], ecx
    c.ecx = R32(0x921D04u);  // 00498492 mov ecx, [0x00921D04]
    c.edx = c.esp + 0x18u;  // 00498498 lea edx, [esp+0x18]
    c.ebx = 0x8BD5B2F2u;  // 0049849C mov ebx, 0x8BD5B2F2
    Push(c, c.edx);  // 004984A1 push edx
    c.ecx = c.ecx + 0x19Cu;  // 004984A2 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004984A8 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004984AC mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004984B5);  // 004984B0 call 0x004641E0
    c.esi = c.eax;  // 004984B5 mov esi, eax
    c.eax = c.esp + 0x10u;  // 004984B7 lea eax, [esp+0x10]
    Push(c, c.eax);  // 004984BB push eax
    c.ecx = c.esp + 0x1Cu;  // 004984BC lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004984C0 push ecx
    c.ecx = c.esi;  // 004984C1 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004984C8);  // 004984C3 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004984C8 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004984CF jnz 0x004984EC
        c.edx = c.esp + 0x18u;  // 004984D1 lea edx, [esp+0x18]
        Push(c, c.edx);  // 004984D5 push edx
        c.eax = c.esp + 0x14u;  // 004984D6 lea eax, [esp+0x14]
        Push(c, c.eax);  // 004984DA push eax
        c.ecx = c.esi;  // 004984DB mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004984DD mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004984E1 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004984EA);  // 004984E5 call 0x004608A0
        c.eax = R32(c.eax);  // 004984EA mov eax, [eax]
    }
    c.ecx = R32(0x8C6C04u);  // 004984EC mov ecx, [0x008C6C04]
    W32(c.eax + 0xCu, c.ecx);  // 004984F2 mov [eax+0x0C], ecx
    c.ecx = R32(0x921D04u);  // 004984F5 mov ecx, [0x00921D04]
    c.edx = c.esp + 0x18u;  // 004984FB lea edx, [esp+0x18]
    c.ebx = 0x345EAC56u;  // 004984FF mov ebx, 0x345EAC56
    Push(c, c.edx);  // 00498504 push edx
    c.ecx = c.ecx + 0x19Cu;  // 00498505 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0049850B mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0049850F mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00498518);  // 00498513 call 0x004641E0
    c.esi = c.eax;  // 00498518 mov esi, eax
    c.eax = c.esp + 0x10u;  // 0049851A lea eax, [esp+0x10]
    Push(c, c.eax);  // 0049851E push eax
    c.ecx = c.esp + 0x1Cu;  // 0049851F lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00498523 push ecx
    c.ecx = c.esi;  // 00498524 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0049852B);  // 00498526 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0049852B mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00498532 jnz 0x0049854F
        c.edx = c.esp + 0x18u;  // 00498534 lea edx, [esp+0x18]
        Push(c, c.edx);  // 00498538 push edx
        c.eax = c.esp + 0x14u;  // 00498539 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0049853D push eax
        c.ecx = c.esi;  // 0049853E mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00498540 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00498544 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0049854D);  // 00498548 call 0x004608A0
        c.eax = R32(c.eax);  // 0049854D mov eax, [eax]
    }
    c.ecx = R32(0x8C6C10u);  // 0049854F mov ecx, [0x008C6C10]
    W32(c.eax + 0xCu, c.ecx);  // 00498555 mov [eax+0x0C], ecx
    c.ecx = R32(0x921D04u);  // 00498558 mov ecx, [0x00921D04]
    c.edx = c.esp + 0x18u;  // 0049855E lea edx, [esp+0x18]
    c.ebx = 0x8BA57D6Au;  // 00498562 mov ebx, 0x8BA57D6A
    Push(c, c.edx);  // 00498567 push edx
    c.ecx = c.ecx + 0x19Cu;  // 00498568 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0049856E mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00498572 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0049857B);  // 00498576 call 0x004641E0
    c.esi = c.eax;  // 0049857B mov esi, eax
    c.eax = c.esp + 0x10u;  // 0049857D lea eax, [esp+0x10]
    Push(c, c.eax);  // 00498581 push eax
    c.ecx = c.esp + 0x1Cu;  // 00498582 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00498586 push ecx
    c.ecx = c.esi;  // 00498587 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0049858E);  // 00498589 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0049858E mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00498595 jnz 0x004985B2
        c.edx = c.esp + 0x18u;  // 00498597 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0049859B push edx
        c.eax = c.esp + 0x14u;  // 0049859C lea eax, [esp+0x14]
        Push(c, c.eax);  // 004985A0 push eax
        c.ecx = c.esi;  // 004985A1 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004985A3 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004985A7 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004985B0);  // 004985AB call 0x004608A0
        c.eax = R32(c.eax);  // 004985B0 mov eax, [eax]
    }
    c.ecx = R32(0x8C6C34u);  // 004985B2 mov ecx, [0x008C6C34]
    W32(c.eax + 0xCu, c.ecx);  // 004985B8 mov [eax+0x0C], ecx
    c.ecx = R32(0x921D04u);  // 004985BB mov ecx, [0x00921D04]
    c.edx = c.esp + 0x18u;  // 004985C1 lea edx, [esp+0x18]
    c.ebx = 0x95F5A760u;  // 004985C5 mov ebx, 0x95F5A760
    Push(c, c.edx);  // 004985CA push edx
    c.ecx = c.ecx + 0x19Cu;  // 004985CB add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004985D1 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004985D5 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004985DE);  // 004985D9 call 0x004641E0
    c.esi = c.eax;  // 004985DE mov esi, eax
    c.eax = c.esp + 0x10u;  // 004985E0 lea eax, [esp+0x10]
    Push(c, c.eax);  // 004985E4 push eax
    c.ecx = c.esp + 0x1Cu;  // 004985E5 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004985E9 push ecx
    c.ecx = c.esi;  // 004985EA mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004985F1);  // 004985EC call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004985F1 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004985F8 jnz 0x00498615
        c.edx = c.esp + 0x18u;  // 004985FA lea edx, [esp+0x18]
        Push(c, c.edx);  // 004985FE push edx
        c.eax = c.esp + 0x14u;  // 004985FF lea eax, [esp+0x14]
        Push(c, c.eax);  // 00498603 push eax
        c.ecx = c.esi;  // 00498604 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00498606 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0049860A mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00498613);  // 0049860E call 0x004608A0
        c.eax = R32(c.eax);  // 00498613 mov eax, [eax]
    }
    c.ecx = R32(0x8C6C40u);  // 00498615 mov ecx, [0x008C6C40]
    W32(c.eax + 0xCu, c.ecx);  // 0049861B mov [eax+0x0C], ecx
    c.ecx = R32(0x921D04u);  // 0049861E mov ecx, [0x00921D04]
    c.edx = c.esp + 0x18u;  // 00498624 lea edx, [esp+0x18]
    c.ebx = 0xBEB4F706u;  // 00498628 mov ebx, 0xBEB4F706
    Push(c, c.edx);  // 0049862D push edx
    c.ecx = c.ecx + 0x19Cu;  // 0049862E add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00498634 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00498638 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00498641);  // 0049863C call 0x004641E0
    c.esi = c.eax;  // 00498641 mov esi, eax
    c.eax = c.esp + 0x10u;  // 00498643 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00498647 push eax
    c.ecx = c.esp + 0x1Cu;  // 00498648 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0049864C push ecx
    c.ecx = c.esi;  // 0049864D mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00498654);  // 0049864F call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00498654 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0049865B jnz 0x00498678
        c.edx = c.esp + 0x18u;  // 0049865D lea edx, [esp+0x18]
        Push(c, c.edx);  // 00498661 push edx
        c.eax = c.esp + 0x14u;  // 00498662 lea eax, [esp+0x14]
        Push(c, c.eax);  // 00498666 push eax
        c.ecx = c.esi;  // 00498667 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00498669 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0049866D mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00498676);  // 00498671 call 0x004608A0
        c.eax = R32(c.eax);  // 00498676 mov eax, [eax]
    }
    c.ecx = R32(0x8C6C4Cu);  // 00498678 mov ecx, [0x008C6C4C]
    W32(c.eax + 0xCu, c.ecx);  // 0049867E mov [eax+0x0C], ecx
    c.ecx = R32(0x921D04u);  // 00498681 mov ecx, [0x00921D04]
    c.edx = c.esp + 0x18u;  // 00498687 lea edx, [esp+0x18]
    c.ebx = 0x8BA57D74u;  // 0049868B mov ebx, 0x8BA57D74
    Push(c, c.edx);  // 00498690 push edx
    c.ecx = c.ecx + 0x19Cu;  // 00498691 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00498697 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0049869B mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004986A4);  // 0049869F call 0x004641E0
    c.esi = c.eax;  // 004986A4 mov esi, eax
    c.eax = c.esp + 0x10u;  // 004986A6 lea eax, [esp+0x10]
    Push(c, c.eax);  // 004986AA push eax
    c.ecx = c.esp + 0x1Cu;  // 004986AB lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004986AF push ecx
    c.ecx = c.esi;  // 004986B0 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004986B7);  // 004986B2 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004986B7 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004986BE jnz 0x004986DB
        c.edx = c.esp + 0x18u;  // 004986C0 lea edx, [esp+0x18]
        Push(c, c.edx);  // 004986C4 push edx
        c.eax = c.esp + 0x14u;  // 004986C5 lea eax, [esp+0x14]
        Push(c, c.eax);  // 004986C9 push eax
        c.ecx = c.esi;  // 004986CA mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004986CC mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004986D0 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004986D9);  // 004986D4 call 0x004608A0
        c.eax = R32(c.eax);  // 004986D9 mov eax, [eax]
    }
    c.ecx = R32(0x8C6C58u);  // 004986DB mov ecx, [0x008C6C58]
    W32(c.eax + 0xCu, c.ecx);  // 004986E1 mov [eax+0x0C], ecx
    c.ecx = R32(0x921D04u);  // 004986E4 mov ecx, [0x00921D04]
    c.edx = c.esp + 0x18u;  // 004986EA lea edx, [esp+0x18]
    c.ebx = 0x95F5DF60u;  // 004986EE mov ebx, 0x95F5DF60
    Push(c, c.edx);  // 004986F3 push edx
    c.ecx = c.ecx + 0x19Cu;  // 004986F4 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004986FA mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004986FE mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00498707);  // 00498702 call 0x004641E0
    c.esi = c.eax;  // 00498707 mov esi, eax
    c.eax = c.esp + 0x10u;  // 00498709 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0049870D push eax
    c.ecx = c.esp + 0x1Cu;  // 0049870E lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00498712 push ecx
    c.ecx = c.esi;  // 00498713 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0049871A);  // 00498715 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0049871A mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00498721 jnz 0x0049873E
        c.edx = c.esp + 0x18u;  // 00498723 lea edx, [esp+0x18]
        Push(c, c.edx);  // 00498727 push edx
        c.eax = c.esp + 0x14u;  // 00498728 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0049872C push eax
        c.ecx = c.esi;  // 0049872D mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0049872F mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00498733 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0049873C);  // 00498737 call 0x004608A0
        c.eax = R32(c.eax);  // 0049873C mov eax, [eax]
    }
    c.ecx = R32(0x8C6C64u);  // 0049873E mov ecx, [0x008C6C64]
    W32(c.eax + 0xCu, c.ecx);  // 00498744 mov [eax+0x0C], ecx
    c.ecx = R32(0x921D04u);  // 00498747 mov ecx, [0x00921D04]
    c.edx = c.esp + 0x18u;  // 0049874D lea edx, [esp+0x18]
    c.ebx = 0xBEBBF706u;  // 00498751 mov ebx, 0xBEBBF706
    Push(c, c.edx);  // 00498756 push edx
    c.ecx = c.ecx + 0x19Cu;  // 00498757 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0049875D mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00498761 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0049876A);  // 00498765 call 0x004641E0
    c.esi = c.eax;  // 0049876A mov esi, eax
    c.eax = c.esp + 0x10u;  // 0049876C lea eax, [esp+0x10]
    Push(c, c.eax);  // 00498770 push eax
    c.ecx = c.esp + 0x1Cu;  // 00498771 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00498775 push ecx
    c.ecx = c.esi;  // 00498776 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0049877D);  // 00498778 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0049877D mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00498784 jnz 0x004987A1
        c.edx = c.esp + 0x18u;  // 00498786 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0049878A push edx
        c.eax = c.esp + 0x14u;  // 0049878B lea eax, [esp+0x14]
        Push(c, c.eax);  // 0049878F push eax
        c.ecx = c.esi;  // 00498790 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00498792 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00498796 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0049879F);  // 0049879A call 0x004608A0
        c.eax = R32(c.eax);  // 0049879F mov eax, [eax]
    }
    c.ecx = R32(0x8C6C70u);  // 004987A1 mov ecx, [0x008C6C70]
    W32(c.eax + 0xCu, c.ecx);  // 004987A7 mov [eax+0x0C], ecx
    c.ecx = R32(0x921D04u);  // 004987AA mov ecx, [0x00921D04]
    c.edx = c.esp + 0x18u;  // 004987B0 lea edx, [esp+0x18]
    c.ebx = 0x7ABF9074u;  // 004987B4 mov ebx, 0x7ABF9074
    Push(c, c.edx);  // 004987B9 push edx
    c.ecx = c.ecx + 0x19Cu;  // 004987BA add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004987C0 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004987C4 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004987CD);  // 004987C8 call 0x004641E0
    c.esi = c.eax;  // 004987CD mov esi, eax
    c.eax = c.esp + 0x10u;  // 004987CF lea eax, [esp+0x10]
    Push(c, c.eax);  // 004987D3 push eax
    c.ecx = c.esp + 0x1Cu;  // 004987D4 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004987D8 push ecx
    c.ecx = c.esi;  // 004987D9 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004987E0);  // 004987DB call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004987E0 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004987E7 jnz 0x00498804
        c.edx = c.esp + 0x18u;  // 004987E9 lea edx, [esp+0x18]
        Push(c, c.edx);  // 004987ED push edx
        c.eax = c.esp + 0x14u;  // 004987EE lea eax, [esp+0x14]
        Push(c, c.eax);  // 004987F2 push eax
        c.ecx = c.esi;  // 004987F3 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004987F5 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004987F9 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00498802);  // 004987FD call 0x004608A0
        c.eax = R32(c.eax);  // 00498802 mov eax, [eax]
    }
    c.ecx = R32(0x8C6C1Cu);  // 00498804 mov ecx, [0x008C6C1C]
    W32(c.eax + 0xCu, c.ecx);  // 0049880A mov [eax+0x0C], ecx
    c.ecx = R32(0x921D04u);  // 0049880D mov ecx, [0x00921D04]
    c.edx = c.esp + 0x18u;  // 00498813 lea edx, [esp+0x18]
    c.ebx = 0xED32CEB0u;  // 00498817 mov ebx, 0xED32CEB0
    Push(c, c.edx);  // 0049881C push edx
    c.ecx = c.ecx + 0x19Cu;  // 0049881D add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00498823 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00498827 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00498830);  // 0049882B call 0x004641E0
    c.esi = c.eax;  // 00498830 mov esi, eax
    c.eax = c.esp + 0x10u;  // 00498832 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00498836 push eax
    c.ecx = c.esp + 0x1Cu;  // 00498837 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0049883B push ecx
    c.ecx = c.esi;  // 0049883C mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00498843);  // 0049883E call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00498843 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0049884A jnz 0x00498878
        c.edx = c.esp + 0x18u;  // 0049884C lea edx, [esp+0x18]
        Push(c, c.edx);  // 00498850 push edx
        c.eax = c.esp + 0x14u;  // 00498851 lea eax, [esp+0x14]
        Push(c, c.eax);  // 00498855 push eax
        c.ecx = c.esi;  // 00498856 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00498858 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0049885C mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00498865);  // 00498860 call 0x004608A0
        c.eax = R32(c.eax);  // 00498865 mov eax, [eax]
        c.ecx = R32(0x8C6C28u);  // 00498867 mov ecx, [0x008C6C28]
        W32(c.eax + 0xCu, c.ecx);  // 0049886D mov [eax+0x0C], ecx
        c.edi = Pop(c);  // 00498870 pop edi
        c.esi = Pop(c);  // 00498871 pop esi
        c.ebp = Pop(c);  // 00498872 pop ebp
        c.ebx = Pop(c);  // 00498873 pop ebx
        c.esp = c.ebp;  // 00498874 mov esp, ebp
        c.ebp = Pop(c);  // 00498876 pop ebp
        return Ret(c);  // 00498877 ret
    }
    c.edx = R32(0x8C6C28u);  // 00498878 mov edx, [0x008C6C28]
    c.edi = Pop(c);  // 0049887E pop edi
    W32(c.eax + 0xCu, c.edx);  // 0049887F mov [eax+0x0C], edx
    c.esi = Pop(c);  // 00498882 pop esi
    c.ebp = Pop(c);  // 00498883 pop ebp
    c.ebx = Pop(c);  // 00498884 pop ebx
    c.esp = c.ebp;  // 00498885 mov esp, ebp
    c.ebp = Pop(c);  // 00498887 pop ebp
    return Ret(c);  // 00498888 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00467690) { decomp::BroLvl_oran_PlaneTurretFire(ctx); }
DECOMP_FUNC(0048A280) { decomp::BroLvl_oran_SpawnEnemyFighter(ctx); }
DECOMP_FUNC(0048A650) { decomp::BroLvl_oran_SpawnFlybyPlanes(ctx); }
DECOMP_FUNC(0048B5F0) { decomp::BroLvl_oran_Event7FlakSetup(ctx); }
DECOMP_FUNC(0048CF30) { decomp::BroLvl_oran_FlakEntriesSetupA(ctx); }
DECOMP_FUNC(0048D3E0) { decomp::BroLvl_oran_FlakEntriesSetupB(ctx); }
DECOMP_FUNC(0048E610) { decomp::BroLvl_oran_AirshowSetup(ctx); }
DECOMP_FUNC(00498390) { decomp::BroLvl_oran_InitHalftrackDriverTable(ctx); }
