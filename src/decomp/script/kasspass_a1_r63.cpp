// script / KASSPASS mission section, agent 1 round 63: kasspass level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/fpu.h"
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_kasspass_ReleaseStringEntry (004EAC20): a string entry released; calls ScriptString_Release; an SEH frame
void BroLvl_kasspass_ReleaseStringEntry(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004EAC20 push 0xFFFFFFFF
    Push(c, 0x345E28u);  // 004EAC22 push 0x345E28
    c.eax = R32(c.fs_base);  // 004EAC27 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004EAC2D push eax
    W32(c.fs_base, c.esp);  // 004EAC2E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004EAC35 push ecx
    Push(c, c.esi);  // 004EAC36 push esi
    c.esi = c.ecx;  // 004EAC37 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 004EAC39 mov [esp+0x04], esi
    c.ecx = c.esi + 0x4u;  // 004EAC3D lea ecx, [esi+0x04]
    W32(c.esp + 0x10u, 0x0u);  // 004EAC40 mov dword ptr [esp+0x10], 0x00
    CallAt(c, 0x0011D640, 0x004EAC4D);  // 004EAC48 call 0x0011D640
    c.ecx = c.esi;  // 004EAC4D mov ecx, esi
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 004EAC4F mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004EAC5C);  // 004EAC57 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 004EAC5C mov ecx, [esp+0x08]
    c.esi = Pop(c);  // 004EAC60 pop esi
    W32(c.fs_base, c.ecx);  // 004EAC61 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 004EAC68 add esp, 0x10
    return Ret(c);  // 004EAC6B ret
}

// BroLvl_kasspass_SeatPassenger2 (004EAFE0): the entity put at tag_passenger2 with the 0x922820-0x922828 settings; the texts tag_passenger2; calls ScriptString_FromText, ScriptString_Release; the script interface's 0x922820, 0x922824, 0x922828, 0x92255C, 0x9224F4; an SEH frame
void BroLvl_kasspass_SeatPassenger2(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004EAFE0 push 0xFFFFFFFF
    Push(c, 0x345EBCu);  // 004EAFE2 push 0x345EBC
    c.eax = R32(c.fs_base);  // 004EAFE7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004EAFED push eax
    W32(c.fs_base, c.esp);  // 004EAFEE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 004EAFF5 sub esp, 0x1C
    c.eax = R32(0x921DD0u);  // 004EAFF8 mov eax, [0x00921DD0]
    Push(c, 0x1u);  // 004EAFFD push 0x01
    Push(c, c.eax);  // 004EAFFF push eax
    CallAt(c, R32(0x922820u), 0x004EB006);  // 004EB000 call [0x00922820]
    c.ecx = R32(0x921DD0u);  // 004EB006 mov ecx, [0x00921DD0]
    Push(c, 0x0u);  // 004EB00C push 0x00
    Push(c, c.ecx);  // 004EB00E push ecx
    CallAt(c, R32(0x922824u), 0x004EB015);  // 004EB00F call [0x00922824]
    c.edx = R32(0x921DD0u);  // 004EB015 mov edx, [0x00921DD0]
    Push(c, 0x0u);  // 004EB01B push 0x00
    Push(c, c.edx);  // 004EB01D push edx
    CallAt(c, R32(0x922828u), 0x004EB024);  // 004EB01E call [0x00922828]
    c.eax = R32(0x921DD0u);  // 004EB024 mov eax, [0x00921DD0]
    Push(c, 0x0u);  // 004EB029 push 0x00
    Push(c, c.eax);  // 004EB02B push eax
    CallAt(c, R32(0x92255Cu), 0x004EB032);  // 004EB02C call [0x0092255C]
    c.esp = c.esp + 0x20u;  // 004EB032 add esp, 0x20
    Push(c, 0x7F5C08u);  // 004EB035 push 0x7F5C08
    c.ecx = c.esp + 0x4u;  // 004EB03A lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x004EB043);  // 004EB03E call 0x0011EB50
    LoadSS(c, 0, R32(0x7BD0C8u));  // 004EB043 movss xmm0, dword ptr [0x007BD0C8]
    Push(c, 0x1u);  // 004EB04B push 0x01
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 004EB04D movss [esp+0x08], xmm0
    LoadSS(c, 0, R32(0x83EC24u));  // 004EB053 movss xmm0, dword ptr [0x0083EC24]
    c.ecx = c.esp + 0x8u;  // 004EB05B lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 004EB05F push ecx
    c.ecx = R32(c.esp + 0x38u);  // 004EB060 mov ecx, [esp+0x38]
    c.edx = c.esp + 0x18u;  // 004EB064 lea edx, [esp+0x18]
    Push(c, c.edx);  // 004EB068 push edx
    c.edx = R32(0x921DD0u);  // 004EB069 mov edx, [0x00921DD0]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 004EB06F movss [esp+0x14], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 004EB075 movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(0x83ED10u));  // 004EB07B movss xmm0, dword ptr [0x0083ED10]
    c.eax = c.esp + 0xCu;  // 004EB083 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 004EB087 push eax
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 004EB088 movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(0x7FF7FCu));  // 004EB08E movss xmm0, dword ptr [0x007FF7FC]
    Push(c, c.ecx);  // 004EB096 push ecx
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 004EB097 movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(0x7FF7F8u));  // 004EB09D movss xmm0, dword ptr [0x007FF7F8]
    Push(c, c.edx);  // 004EB0A5 push edx
    W32(c.esp + 0x3Cu, 0x0u);  // 004EB0A6 mov dword ptr [esp+0x3C], 0x00
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 004EB0AE movss [esp+0x30], xmm0
    CallAt(c, R32(0x9224F4u), 0x004EB0BA);  // 004EB0B4 call [0x009224F4]
    c.esp = c.esp + 0x18u;  // 004EB0BA add esp, 0x18
    c.ecx = c.esp;  // 004EB0BD lea ecx, [esp]
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 004EB0C0 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004EB0CD);  // 004EB0C8 call 0x0011D640
    c.ecx = R32(c.esp + 0x1Cu);  // 004EB0CD mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 004EB0D1 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 004EB0D8 add esp, 0x28
    return Ret(c);  // 004EB0DB ret
}

// BroLvl_kasspass_CheckWeaponFlash (004EB0E0): the entity's hasweapon field checked and the tag calls 0x92261C, 0x922620 made; calls ScrField_hasweapon, ScriptString_Release; the script interface's 0x92261C, 0x922620, 0x9224F4, 0x9226F8; an SEH frame
void BroLvl_kasspass_CheckWeaponFlash(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004EB0E0 push 0xFFFFFFFF
    Push(c, 0x345ECEu);  // 004EB0E2 push 0x345ECE
    c.eax = R32(c.fs_base);  // 004EB0E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004EB0ED push eax
    W32(c.fs_base, c.esp);  // 004EB0EE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x34u;  // 004EB0F5 sub esp, 0x34
    Push(c, c.esi);  // 004EB0F8 push esi
    Push(c, c.edi);  // 004EB0F9 push edi
    c.esi = R32(c.esp + 0x4Cu);  // 004EB0FA mov esi, [esp+0x4C]
    Push(c, c.ecx);  // 004EB0FE push ecx
    c.eax = c.esp;  // 004EB0FF mov eax, esp
    W32(c.esp + 0x48u, 0x0u);  // 004EB101 mov dword ptr [esp+0x48], 0x00
    W32(c.esp + 0xCu, c.esp);  // 004EB109 mov [esp+0x0C], esp
    W32(c.eax, c.esi);  // 004EB10D mov [eax], esi
    CallAt(c, 0x001951F0, 0x004EB114);  // 004EB10F call 0x001951F0
    c.edi = R32(c.esp + 0x54u);  // 004EB114 mov edi, [esp+0x54]
    W32(c.eax, 0x0u);  // 004EB118 mov dword ptr [eax], 0x00
    LoadSS(c, 0, R32(0x922EB8u));  // 004EB11E movss xmm0, dword ptr [0x00922EB8]
    c.eax = c.esp + 0x58u;  // 004EB126 lea eax, [esp+0x58]
    Push(c, c.eax);  // 004EB12A push eax
    c.ecx = c.esp + 0x14u;  // 004EB12B lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 004EB12F push ecx
    Push(c, c.edi);  // 004EB130 push edi
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 004EB131 movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 004EB137 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 004EB13D movss [esp+0x24], xmm0
    CallAt(c, R32(0x92261Cu), 0x004EB149);  // 004EB143 call [0x0092261C]
    c.edx = R32(c.esp + 0x1Cu);  // 004EB149 mov edx, [esp+0x1C]
    c.eax = R32(c.esp + 0x20u);  // 004EB14D mov eax, [esp+0x20]
    c.ecx = R32(c.esp + 0x24u);  // 004EB151 mov ecx, [esp+0x24]
    LoadSS(c, 0, R32(0x922EB8u));  // 004EB155 movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x40u, c.edx);  // 004EB15D mov [esp+0x40], edx
    c.edx = c.esp + 0x64u;  // 004EB161 lea edx, [esp+0x64]
    W32(c.esp + 0x44u, c.eax);  // 004EB165 mov [esp+0x44], eax
    Push(c, c.edx);  // 004EB169 push edx
    c.eax = c.esp + 0x20u;  // 004EB16A lea eax, [esp+0x20]
    Push(c, c.eax);  // 004EB16E push eax
    Push(c, c.edi);  // 004EB16F push edi
    W32(c.esp + 0x54u, c.ecx);  // 004EB170 mov [esp+0x54], ecx
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 004EB174 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 004EB17A movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 004EB180 movss [esp+0x30], xmm0
    CallAt(c, R32(0x922620u), 0x004EB18C);  // 004EB186 call [0x00922620]
    c.ecx = R32(c.esp + 0x28u);  // 004EB18C mov ecx, [esp+0x28]
    c.edx = R32(c.esp + 0x2Cu);  // 004EB190 mov edx, [esp+0x2C]
    c.eax = R32(c.esp + 0x30u);  // 004EB194 mov eax, [esp+0x30]
    c.xmm[0] = X86Xmm{};  // 004EB198 xorps xmm0, xmm0
    Push(c, 0x0u);  // 004EB19B push 0x00
    W32(c.esp + 0x44u, c.ecx);  // 004EB19D mov [esp+0x44], ecx
    c.ecx = c.esp + 0x2Cu;  // 004EB1A1 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 004EB1A5 push ecx
    W32(c.esp + 0x4Cu, c.edx);  // 004EB1A6 mov [esp+0x4C], edx
    c.edx = c.esp + 0x3Cu;  // 004EB1AA lea edx, [esp+0x3C]
    Push(c, c.edx);  // 004EB1AE push edx
    W32(c.esp + 0x54u, c.eax);  // 004EB1AF mov [esp+0x54], eax
    c.eax = c.esp + 0x7Cu;  // 004EB1B3 lea eax, [esp+0x7C]
    Push(c, c.eax);  // 004EB1B7 push eax
    Push(c, c.edi);  // 004EB1B8 push edi
    Push(c, c.esi);  // 004EB1B9 push esi
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 004EB1BA movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 004EB1C0 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 004EB1C6 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 004EB1CC movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 004EB1D2 movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 004EB1D8 movss [esp+0x54], xmm0
    CallAt(c, R32(0x9224F4u), 0x004EB1E4);  // 004EB1DE call [0x009224F4]
    Push(c, 0x0u);  // 004EB1E4 push 0x00
    c.ecx = c.esp + 0x5Cu;  // 004EB1E6 lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 004EB1EA push ecx
    c.edx = c.esp + 0x6Cu;  // 004EB1EB lea edx, [esp+0x6C]
    Push(c, c.edx);  // 004EB1EF push edx
    Push(c, c.esi);  // 004EB1F0 push esi
    CallAt(c, R32(0x9226F8u), 0x004EB1F7);  // 004EB1F1 call [0x009226F8]
    c.esp = c.esp + 0x44u;  // 004EB1F7 add esp, 0x44
    c.ecx = c.esp + 0x54u;  // 004EB1FA lea ecx, [esp+0x54]
    W32(c.esp + 0x44u, 0xFFFFFFFFu);  // 004EB1FE mov dword ptr [esp+0x44], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004EB20B);  // 004EB206 call 0x0011D640
    c.ecx = R32(c.esp + 0x3Cu);  // 004EB20B mov ecx, [esp+0x3C]
    c.edi = Pop(c);  // 004EB20F pop edi
    W32(c.fs_base, c.ecx);  // 004EB210 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004EB217 pop esi
    c.esp = c.esp + 0x40u;  // 004EB218 add esp, 0x40
    return Ret(c);  // 004EB21B ret
}

// BroLvl_kasspass_E1PassengerOutOfJeep (004EB220): the e1_passenger_outofjeep entity found and moved out with the 0x922820-0x922828 settings; the texts e1_passenger_outofjeep; calls ScriptString_FromText, ScriptString_Release; the script interface's 0x9221C4, 0x922B20, 0x9227F4, 0x92250C, 0x922820, 0x922824, 0x922828, 0x92255C; an SEH frame
void BroLvl_kasspass_E1PassengerOutOfJeep(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004EB220 push 0xFFFFFFFF
    Push(c, 0x345EE0u);  // 004EB222 push 0x345EE0
    c.eax = R32(c.fs_base);  // 004EB227 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004EB22D push eax
    W32(c.fs_base, c.esp);  // 004EB22E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 004EB235 sub esp, 0x1C
    Push(c, c.esi);  // 004EB238 push esi
    Push(c, 0x7FF800u);  // 004EB239 push 0x7FF800
    c.ecx = c.esp + 0x8u;  // 004EB23E lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x004EB247);  // 004EB242 call 0x0011EB50
    Push(c, 0x0u);  // 004EB247 push 0x00
    Push(c, 0x0u);  // 004EB249 push 0x00
    Push(c, 0x0u);  // 004EB24B push 0x00
    c.eax = c.esp + 0x10u;  // 004EB24D lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 004EB251 push 0xD786B4C
    Push(c, c.eax);  // 004EB256 push eax
    W32(c.esp + 0x3Cu, 0x0u);  // 004EB257 mov dword ptr [esp+0x3C], 0x00
    CallAt(c, R32(0x9221C4u), 0x004EB265);  // 004EB25F call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004EB265 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 004EB268 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 004EB26C mov esi, eax
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 004EB26E mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004EB27B);  // 004EB276 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 004EB27B lea ecx, [esp+0x14]
    Push(c, c.esi);  // 004EB27F push esi
    Push(c, c.ecx);  // 004EB280 push ecx
    CallAt(c, R32(0x922B20u), 0x004EB287);  // 004EB281 call [0x00922B20]
    c.edx = R32(c.eax);  // 004EB287 mov edx, [eax]
    W32(c.esp + 0x10u, c.edx);  // 004EB289 mov [esp+0x10], edx
    c.ecx = R32(c.eax + 0x4u);  // 004EB28D mov ecx, [eax+0x04]
    W32(c.esp + 0x14u, c.ecx);  // 004EB290 mov [esp+0x14], ecx
    c.edx = R32(c.eax + 0x8u);  // 004EB294 mov edx, [eax+0x08]
    c.ecx = R32(0x921DD0u);  // 004EB297 mov ecx, [0x00921DD0]
    c.eax = c.esp + 0x10u;  // 004EB29D lea eax, [esp+0x10]
    Push(c, c.eax);  // 004EB2A1 push eax
    Push(c, c.ecx);  // 004EB2A2 push ecx
    W32(c.esp + 0x20u, c.edx);  // 004EB2A3 mov [esp+0x20], edx
    CallAt(c, R32(0x9227F4u), 0x004EB2AD);  // 004EB2A7 call [0x009227F4]
    c.edx = R32(0x921DD0u);  // 004EB2AD mov edx, [0x00921DD0]
    Push(c, c.edx);  // 004EB2B3 push edx
    CallAt(c, R32(0x92250Cu), 0x004EB2BA);  // 004EB2B4 call [0x0092250C]
    c.eax = R32(0x921DD0u);  // 004EB2BA mov eax, [0x00921DD0]
    Push(c, 0x1u);  // 004EB2BF push 0x01
    Push(c, c.eax);  // 004EB2C1 push eax
    CallAt(c, R32(0x922820u), 0x004EB2C8);  // 004EB2C2 call [0x00922820]
    c.ecx = R32(0x921DD0u);  // 004EB2C8 mov ecx, [0x00921DD0]
    Push(c, 0x1u);  // 004EB2CE push 0x01
    Push(c, c.ecx);  // 004EB2D0 push ecx
    CallAt(c, R32(0x922824u), 0x004EB2D7);  // 004EB2D1 call [0x00922824]
    c.edx = R32(0x921DD0u);  // 004EB2D7 mov edx, [0x00921DD0]
    Push(c, 0x1u);  // 004EB2DD push 0x01
    Push(c, c.edx);  // 004EB2DF push edx
    CallAt(c, R32(0x922828u), 0x004EB2E6);  // 004EB2E0 call [0x00922828]
    c.eax = R32(0x921DD0u);  // 004EB2E6 mov eax, [0x00921DD0]
    Push(c, 0x1u);  // 004EB2EB push 0x01
    Push(c, c.eax);  // 004EB2ED push eax
    CallAt(c, R32(0x92255Cu), 0x004EB2F4);  // 004EB2EE call [0x0092255C]
    c.ecx = R32(c.esp + 0x54u);  // 004EB2F4 mov ecx, [esp+0x54]
    c.esp = c.esp + 0x34u;  // 004EB2F8 add esp, 0x34
    c.esi = Pop(c);  // 004EB2FB pop esi
    W32(c.fs_base, c.ecx);  // 004EB2FC mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 004EB303 add esp, 0x28
    return Ret(c);  // 004EB306 ret
}

// BroLvl_kasspass_E1PassengerOutOfJeep_Tail (004EB310): a piece of FUN_004eb220 (+0xF0); 0x9225E4; the script interface's 0x9225E4
void BroLvl_kasspass_E1PassengerOutOfJeep_Tail(X86Context& c) {
    c.eax = R32(0x8C8774u);  // 004EB310 mov eax, [0x008C8774]
    c.ecx = R32(0x8C8780u);  // 004EB315 mov ecx, [0x008C8780]
    c.edx = R32(c.esp + 0x4u);  // 004EB31B mov edx, [esp+0x04]
    Push(c, 0x1u);  // 004EB31F push 0x01
    Push(c, 0x3F800000u);  // 004EB321 push 0x3F800000
    Push(c, 0x0u);  // 004EB326 push 0x00
    Push(c, 0x0u);  // 004EB328 push 0x00
    Push(c, c.eax);  // 004EB32A push eax
    Push(c, c.ecx);  // 004EB32B push ecx
    Push(c, 0x54E3B2B6u);  // 004EB32C push 0x54E3B2B6
    Push(c, c.edx);  // 004EB331 push edx
    CallAt(c, R32(0x9225E4u), 0x004EB338);  // 004EB332 call [0x009225E4]
    c.esp = c.esp + 0x20u;  // 004EB338 add esp, 0x20
    return Ret(c);  // 004EB33B ret
}

// BroLvl_kasspass_WalkTargetChain (004EBA00): the entity's targets followed by targetname (0x9221D0) along the chain; the texts targetname; calls ScrHandle_GetString2AE8, ScriptString_Release, ScriptString_FromText; the script interface's 0x9221D0; a loop; an SEH frame
void BroLvl_kasspass_WalkTargetChain(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 004EBA00 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 004EBA06 push 0xFFFFFFFF
    Push(c, 0x345F14u);  // 004EBA08 push 0x345F14
    Push(c, c.eax);  // 004EBA0D push eax
    W32(c.fs_base, c.esp);  // 004EBA0E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 004EBA15 sub esp, 0x10
    Push(c, c.ebx);  // 004EBA18 push ebx
    Push(c, c.ebp);  // 004EBA19 push ebp
    Push(c, c.esi);  // 004EBA1A push esi
    c.esi = R32(c.esp + 0x30u);  // 004EBA1B mov esi, [esp+0x30]
    ua = c.esi; ub = 0xFFFFFFFFu;
    c.ebp = c.esi;  // 004EBA22 mov ebp, esi
    if (ua == ub) goto loc_004EBAB7;  // 004EBA24 jz 0x004EBAB7
    c.ebx = 0u;  // 004EBA2A xor ebx, ebx
    c.esp = c.esp;  // 004EBA2C lea esp, [esp]
loc_004EBA30:
    c.eax = c.esp + 0x14u;  // 004EBA30 lea eax, [esp+0x14]
    Push(c, c.eax);  // 004EBA34 push eax
    c.ecx = c.esp + 0x34u;  // 004EBA35 lea ecx, [esp+0x34]
    CallAt(c, 0x00119BE0, 0x004EBA3E);  // 004EBA39 call 0x00119BE0
    ua = R32(c.eax); ub = c.ebx;
    c.ecx = c.esp + 0x14u;  // 004EBA40 lea ecx, [esp+0x14]
    W8(c.esp + 0xFu, uint8_t((ua != ub) ? 1u : 0u));  // 004EBA44 setnz byte ptr [esp+0x0F]
    CallAt(c, 0x0011D640, 0x004EBA4E);  // 004EBA49 call 0x0011D640
    if (uint32_t(R8(c.esp + 0xFu)) == (c.ebx & 0xFF)) goto loc_004EBACF;  // 004EBA52 jz 0x004EBACF
    Push(c, 0x82DDA8u);  // 004EBA54 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 004EBA59 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004EBA62);  // 004EBA5D call 0x0011EB50
    c.ecx = c.esp + 0x18u;  // 004EBA62 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 004EBA66 push ecx
    c.ecx = c.esp + 0x34u;  // 004EBA67 lea ecx, [esp+0x34]
    W32(c.esp + 0x28u, c.ebx);  // 004EBA6B mov [esp+0x28], ebx
    CallAt(c, 0x00119BE0, 0x004EBA74);  // 004EBA6F call 0x00119BE0
    Push(c, c.ebx);  // 004EBA74 push ebx
    Push(c, c.ebx);  // 004EBA75 push ebx
    c.edx = c.esp + 0x18u;  // 004EBA76 lea edx, [esp+0x18]
    Push(c, c.edx);  // 004EBA7A push edx
    Push(c, c.eax);  // 004EBA7B push eax
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 004EBA7C mov byte ptr [esp+0x34], 0x01
    CallAt(c, R32(0x9221D0u), 0x004EBA87);  // 004EBA81 call [0x009221D0]
    c.esi = c.eax;  // 004EBA87 mov esi, eax
    c.esp = c.esp + 0x10u;  // 004EBA89 add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 004EBA8C lea ecx, [esp+0x18]
    W32(c.esp + 0x30u, c.esi);  // 004EBA90 mov [esp+0x30], esi
    W8(c.esp + 0x24u, uint8_t((c.ebx & 0xFF)));  // 004EBA94 mov byte ptr [esp+0x24], bl
    CallAt(c, 0x0011D640, 0x004EBA9D);  // 004EBA98 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 004EBA9D lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 004EBAA1 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004EBAAE);  // 004EBAA9 call 0x0011D640
    if (c.esi != 0xFFFFFFFFu) goto loc_004EBA30;  // 004EBAB1 jnz 0x004EBA30
loc_004EBAB7:
    c.eax = R32(c.esp + 0x2Cu);  // 004EBAB7 mov eax, [esp+0x2C]
    c.esi = Pop(c);  // 004EBABB pop esi
    W32(c.eax, c.ebp);  // 004EBABC mov [eax], ebp
    c.ebp = Pop(c);  // 004EBABE pop ebp
    c.ebx = Pop(c);  // 004EBABF pop ebx
    c.ecx = R32(c.esp + 0x10u);  // 004EBAC0 mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 004EBAC4 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 004EBACB add esp, 0x1C
    return Ret(c);  // 004EBACE ret
loc_004EBACF:
    c.eax = R32(c.esp + 0x2Cu);  // 004EBACF mov eax, [esp+0x2C]
    c.ecx = R32(c.esp + 0x1Cu);  // 004EBAD3 mov ecx, [esp+0x1C]
    W32(c.eax, c.esi);  // 004EBAD7 mov [eax], esi
    c.esi = Pop(c);  // 004EBAD9 pop esi
    c.ebp = Pop(c);  // 004EBADA pop ebp
    c.ebx = Pop(c);  // 004EBADB pop ebx
    W32(c.fs_base, c.ecx);  // 004EBADC mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 004EBAE3 add esp, 0x1C
    return Ret(c);  // 004EBAE6 ret
}

// BroLvl_kasspass_EndOnDeathCalls (004EBF70): a piece of FUN_004ebf10 (+0x60); ends on "death"; 0x92266C and 0x922670; the texts death; calls Scr_EndOnString; the script interface's 0x92266C, 0x922670
void BroLvl_kasspass_EndOnDeathCalls(X86Context& c) {
    Push(c, c.esi);  // 004EBF70 push esi
    c.esi = R32(c.esp + 0x8u);  // 004EBF71 mov esi, [esp+0x08]
    Push(c, 0x831F60u);  // 004EBF75 push 0x831F60
    Push(c, c.ecx);  // 004EBF7A push ecx
    c.eax = c.esp;  // 004EBF7B mov eax, esp
    W32(c.eax, c.esi);  // 004EBF7D mov [eax], esi
    CallAt(c, 0x0011D930, 0x004EBF84);  // 004EBF7F call 0x0011D930
    Push(c, 0x0u);  // 004EBF84 push 0x00
    Push(c, c.esi);  // 004EBF86 push esi
    CallAt(c, R32(0x92266Cu), 0x004EBF8D);  // 004EBF87 call [0x0092266C]
    Push(c, 0x0u);  // 004EBF8D push 0x00
    Push(c, c.esi);  // 004EBF8F push esi
    CallAt(c, R32(0x922670u), 0x004EBF96);  // 004EBF90 call [0x00922670]
    c.esp = c.esp + 0x18u;  // 004EBF96 add esp, 0x18
    c.esi = Pop(c);  // 004EBF99 pop esi
    return Ret(c);  // 004EBF9A ret
}

// LevelScript_kasserine_pass_AnimHandles_kasspass_stuart_drones (004EC060): (key in ecx, out* in eax, value in edx) the kasspass_stuart_drones anim handle table
void LevelScript_kasserine_pass_AnimHandles_kasspass_stuart_drones(X86Context& c) {
    c.ecx = c.ecx + 0x7BCEEB0Fu;  // 004EC060 add ecx, 0x7BCEEB0F
    if (c.ecx > 0xEu) goto loc_004EC11F;  // 004EC069 jnbe 0x004EC11F
    c.ecx = uint32_t(R8(c.ecx + 0x4EC140u));  // 004EC06F movzx ecx, byte ptr [ecx+0x4EC140]
    switch (R32(c.ecx * 4 + 0x4EC124u)) {  // 004EC076 jmp [ecx*4+0x4EC124]
    case 0x4EC0B3u: goto loc_004EC0B3;
    case 0x4EC098u: goto loc_004EC098;
    case 0x4EC07Du: goto loc_004EC07D;
    case 0x4EC104u: goto loc_004EC104;
    case 0x4EC0E9u: goto loc_004EC0E9;
    case 0x4EC0CEu: goto loc_004EC0CE;
    case 0x4EC11Fu: goto loc_004EC11F;
    default: return Jump(c, R32(c.ecx * 4 + 0x4EC124u));
    }
loc_004EC07D:
    if (c.eax != 0) {  // 004EC07F jz 0x004EC08F
        c.edx = R32(0x8C8228u);  // 004EC081 mov edx, [0x008C8228]
        W32(c.eax, c.edx);  // 004EC087 mov [eax], edx
        c.eax = R32(0x8C8228u);  // 004EC089 mov eax, [0x008C8228]
        return Ret(c);  // 004EC08E ret
    }
    W32(0x8C8228u, c.edx);  // 004EC08F mov [0x008C8228], edx
    c.eax = c.edx;  // 004EC095 mov eax, edx
    return Ret(c);  // 004EC097 ret
loc_004EC098:
    if (c.eax != 0) {  // 004EC09A jz 0x004EC0AA
        c.ecx = R32(0x8C8234u);  // 004EC09C mov ecx, [0x008C8234]
        W32(c.eax, c.ecx);  // 004EC0A2 mov [eax], ecx
        c.eax = R32(0x8C8234u);  // 004EC0A4 mov eax, [0x008C8234]
        return Ret(c);  // 004EC0A9 ret
    }
    W32(0x8C8234u, c.edx);  // 004EC0AA mov [0x008C8234], edx
    c.eax = c.edx;  // 004EC0B0 mov eax, edx
    return Ret(c);  // 004EC0B2 ret
loc_004EC0B3:
    if (c.eax != 0) {  // 004EC0B5 jz 0x004EC0C5
        c.edx = R32(0x8C8240u);  // 004EC0B7 mov edx, [0x008C8240]
        W32(c.eax, c.edx);  // 004EC0BD mov [eax], edx
        c.eax = R32(0x8C8240u);  // 004EC0BF mov eax, [0x008C8240]
        return Ret(c);  // 004EC0C4 ret
    }
    W32(0x8C8240u, c.edx);  // 004EC0C5 mov [0x008C8240], edx
    c.eax = c.edx;  // 004EC0CB mov eax, edx
    return Ret(c);  // 004EC0CD ret
loc_004EC0CE:
    if (c.eax != 0) {  // 004EC0D0 jz 0x004EC0E0
        c.ecx = R32(0x8C824Cu);  // 004EC0D2 mov ecx, [0x008C824C]
        W32(c.eax, c.ecx);  // 004EC0D8 mov [eax], ecx
        c.eax = R32(0x8C824Cu);  // 004EC0DA mov eax, [0x008C824C]
        return Ret(c);  // 004EC0DF ret
    }
    W32(0x8C824Cu, c.edx);  // 004EC0E0 mov [0x008C824C], edx
    c.eax = c.edx;  // 004EC0E6 mov eax, edx
    return Ret(c);  // 004EC0E8 ret
loc_004EC0E9:
    if (c.eax != 0) {  // 004EC0EB jz 0x004EC0FB
        c.edx = R32(0x8C8258u);  // 004EC0ED mov edx, [0x008C8258]
        W32(c.eax, c.edx);  // 004EC0F3 mov [eax], edx
        c.eax = R32(0x8C8258u);  // 004EC0F5 mov eax, [0x008C8258]
        return Ret(c);  // 004EC0FA ret
    }
    W32(0x8C8258u, c.edx);  // 004EC0FB mov [0x008C8258], edx
    c.eax = c.edx;  // 004EC101 mov eax, edx
    return Ret(c);  // 004EC103 ret
loc_004EC104:
    if (c.eax != 0) {  // 004EC106 jz 0x004EC116
        c.ecx = R32(0x8C8264u);  // 004EC108 mov ecx, [0x008C8264]
        W32(c.eax, c.ecx);  // 004EC10E mov [eax], ecx
        c.eax = R32(0x8C8264u);  // 004EC110 mov eax, [0x008C8264]
        return Ret(c);  // 004EC115 ret
    }
    W32(0x8C8264u, c.edx);  // 004EC116 mov [0x008C8264], edx
    c.eax = c.edx;  // 004EC11C mov eax, edx
    return Ret(c);  // 004EC11E ret
loc_004EC11F:
    c.eax = 0u;  // 004EC11F xor eax, eax
    return Ret(c);  // 004EC121 ret
}

// LevelScript_kasserine_pass_AnimHandles_kasspass_truck_loaders (004EC150): (key in ecx, out* in eax, value in edx) the kasspass_truck_loaders anim handle table
void LevelScript_kasserine_pass_AnimHandles_kasspass_truck_loaders(X86Context& c) {
    if (c.ecx != 0x41980071u) {  // 004EC156 jz 0x004EC17E
        if (c.ecx != 0x6E82942Fu) {  // 004EC15E jz 0x004EC163
            c.eax = 0u;  // 004EC160 xor eax, eax
            return Ret(c);  // 004EC162 ret
        }
        if (c.eax != 0) {  // 004EC165 jz 0x004EC175
            c.ecx = R32(0x8C827Cu);  // 004EC167 mov ecx, [0x008C827C]
            W32(c.eax, c.ecx);  // 004EC16D mov [eax], ecx
            c.eax = R32(0x8C827Cu);  // 004EC16F mov eax, [0x008C827C]
            return Ret(c);  // 004EC174 ret
        }
        W32(0x8C827Cu, c.edx);  // 004EC175 mov [0x008C827C], edx
        c.eax = c.edx;  // 004EC17B mov eax, edx
        return Ret(c);  // 004EC17D ret
    }
    if (c.eax != 0) {  // 004EC180 jz 0x004EC190
        c.edx = R32(0x8C8270u);  // 004EC182 mov edx, [0x008C8270]
        W32(c.eax, c.edx);  // 004EC188 mov [eax], edx
        c.eax = R32(0x8C8270u);  // 004EC18A mov eax, [0x008C8270]
        return Ret(c);  // 004EC18F ret
    }
    W32(0x8C8270u, c.edx);  // 004EC190 mov [0x008C8270], edx
    c.eax = c.edx;  // 004EC196 mov eax, edx
    return Ret(c);  // 004EC198 ret
}

// LevelScript_kasserine_pass_AnimHandles_convoy_stuart_drones (004EC1A0): (key in ecx, out* in eax, value in edx) the convoy_stuart_drones anim handle table
void LevelScript_kasserine_pass_AnimHandles_convoy_stuart_drones(X86Context& c) {
    if (c.ecx <= 0x843114FBu) {  // 004EC1A6 jnbe 0x004EC236
        if (c.ecx != 0x843114FBu) {  // 004EC1AC jz 0x004EC21B
            if (c.ecx != 0x843114F1u) {  // 004EC1B4 jz 0x004EC200
                if (c.ecx != 0x843114F3u) {  // 004EC1BC jz 0x004EC1E5
                    if (c.ecx != 0x843114F5u) goto loc_004EC24E;  // 004EC1C4 jnz 0x004EC24E
                    if (c.eax != 0) {  // 004EC1CC jz 0x004EC1DC
                        c.ecx = R32(0x8C8294u);  // 004EC1CE mov ecx, [0x008C8294]
                        W32(c.eax, c.ecx);  // 004EC1D4 mov [eax], ecx
                        c.eax = R32(0x8C8294u);  // 004EC1D6 mov eax, [0x008C8294]
                        return Ret(c);  // 004EC1DB ret
                    }
                    W32(0x8C8294u, c.edx);  // 004EC1DC mov [0x008C8294], edx
                    c.eax = c.edx;  // 004EC1E2 mov eax, edx
                    return Ret(c);  // 004EC1E4 ret
                }
                if (c.eax != 0) {  // 004EC1E7 jz 0x004EC1F7
                    c.edx = R32(0x8C82A0u);  // 004EC1E9 mov edx, [0x008C82A0]
                    W32(c.eax, c.edx);  // 004EC1EF mov [eax], edx
                    c.eax = R32(0x8C82A0u);  // 004EC1F1 mov eax, [0x008C82A0]
                    return Ret(c);  // 004EC1F6 ret
                }
                W32(0x8C82A0u, c.edx);  // 004EC1F7 mov [0x008C82A0], edx
                c.eax = c.edx;  // 004EC1FD mov eax, edx
                return Ret(c);  // 004EC1FF ret
            }
            if (c.eax != 0) {  // 004EC202 jz 0x004EC212
                c.ecx = R32(0x8C82ACu);  // 004EC204 mov ecx, [0x008C82AC]
                W32(c.eax, c.ecx);  // 004EC20A mov [eax], ecx
                c.eax = R32(0x8C82ACu);  // 004EC20C mov eax, [0x008C82AC]
                return Ret(c);  // 004EC211 ret
            }
            W32(0x8C82ACu, c.edx);  // 004EC212 mov [0x008C82AC], edx
            c.eax = c.edx;  // 004EC218 mov eax, edx
            return Ret(c);  // 004EC21A ret
        }
        if (c.eax != 0) {  // 004EC21D jz 0x004EC22D
            c.edx = R32(0x8C82D0u);  // 004EC21F mov edx, [0x008C82D0]
            W32(c.eax, c.edx);  // 004EC225 mov [eax], edx
            c.eax = R32(0x8C82D0u);  // 004EC227 mov eax, [0x008C82D0]
            return Ret(c);  // 004EC22C ret
        }
        W32(0x8C82D0u, c.edx);  // 004EC22D mov [0x008C82D0], edx
        c.eax = c.edx;  // 004EC233 mov eax, edx
        return Ret(c);  // 004EC235 ret
    }
    if (c.ecx == 0x843114FDu) goto loc_004EC287;  // 004EC23C jz 0x004EC287
    if (c.ecx == 0x843114FFu) goto loc_004EC26C;  // 004EC244 jz 0x004EC26C
    if (c.ecx == 0xF9837A08u) goto loc_004EC251;  // 004EC24C jz 0x004EC251
loc_004EC24E:
    c.eax = 0u;  // 004EC24E xor eax, eax
    return Ret(c);  // 004EC250 ret
loc_004EC251:
    if (c.eax != 0) {  // 004EC253 jz 0x004EC263
        c.ecx = R32(0x8C8288u);  // 004EC255 mov ecx, [0x008C8288]
        W32(c.eax, c.ecx);  // 004EC25B mov [eax], ecx
        c.eax = R32(0x8C8288u);  // 004EC25D mov eax, [0x008C8288]
        return Ret(c);  // 004EC262 ret
    }
    W32(0x8C8288u, c.edx);  // 004EC263 mov [0x008C8288], edx
    c.eax = c.edx;  // 004EC269 mov eax, edx
    return Ret(c);  // 004EC26B ret
loc_004EC26C:
    if (c.eax != 0) {  // 004EC26E jz 0x004EC27E
        c.edx = R32(0x8C82B8u);  // 004EC270 mov edx, [0x008C82B8]
        W32(c.eax, c.edx);  // 004EC276 mov [eax], edx
        c.eax = R32(0x8C82B8u);  // 004EC278 mov eax, [0x008C82B8]
        return Ret(c);  // 004EC27D ret
    }
    W32(0x8C82B8u, c.edx);  // 004EC27E mov [0x008C82B8], edx
    c.eax = c.edx;  // 004EC284 mov eax, edx
    return Ret(c);  // 004EC286 ret
loc_004EC287:
    if (c.eax != 0) {  // 004EC289 jz 0x004EC299
        c.ecx = R32(0x8C82C4u);  // 004EC28B mov ecx, [0x008C82C4]
        W32(c.eax, c.ecx);  // 004EC291 mov [eax], ecx
        c.eax = R32(0x8C82C4u);  // 004EC293 mov eax, [0x008C82C4]
        return Ret(c);  // 004EC298 ret
    }
    W32(0x8C82C4u, c.edx);  // 004EC299 mov [0x008C82C4], edx
    c.eax = c.edx;  // 004EC29F mov eax, edx
    return Ret(c);  // 004EC2A1 ret
}

// LevelScript_kasserine_pass_AnimHandles_kasspass_walk_drones (004ECF40): (key in ecx, out* in eax, value in edx) the kasspass_walk_drones anim handle table
void LevelScript_kasserine_pass_AnimHandles_kasspass_walk_drones(X86Context& c) {
    if (c.ecx <= 0x7DE0D586u) {  // 004ECF46 jnbe 0x004ECFAB
        if (c.ecx != 0x7DE0D586u) {  // 004ECF48 jz 0x004ECF90
            if (c.ecx != 0x38B194u) {  // 004ECF50 jz 0x004ECF75
                if (c.ecx != 0x6F485E11u) goto loc_004ECFBB;  // 004ECF58 jnz 0x004ECFBB
                if (c.eax != 0) {  // 004ECF5C jz 0x004ECF6C
                    c.ecx = R32(0x8C86FCu);  // 004ECF5E mov ecx, [0x008C86FC]
                    W32(c.eax, c.ecx);  // 004ECF64 mov [eax], ecx
                    c.eax = R32(0x8C86FCu);  // 004ECF66 mov eax, [0x008C86FC]
                    return Ret(c);  // 004ECF6B ret
                }
                W32(0x8C86FCu, c.edx);  // 004ECF6C mov [0x008C86FC], edx
                c.eax = c.edx;  // 004ECF72 mov eax, edx
                return Ret(c);  // 004ECF74 ret
            }
            if (c.eax != 0) {  // 004ECF77 jz 0x004ECF87
                c.edx = R32(0x8C8714u);  // 004ECF79 mov edx, [0x008C8714]
                W32(c.eax, c.edx);  // 004ECF7F mov [eax], edx
                c.eax = R32(0x8C8714u);  // 004ECF81 mov eax, [0x008C8714]
                return Ret(c);  // 004ECF86 ret
            }
            W32(0x8C8714u, c.edx);  // 004ECF87 mov [0x008C8714], edx
            c.eax = c.edx;  // 004ECF8D mov eax, edx
            return Ret(c);  // 004ECF8F ret
        }
        if (c.eax != 0) {  // 004ECF92 jz 0x004ECFA2
            c.ecx = R32(0x8C8708u);  // 004ECF94 mov ecx, [0x008C8708]
            W32(c.eax, c.ecx);  // 004ECF9A mov [eax], ecx
            c.eax = R32(0x8C8708u);  // 004ECF9C mov eax, [0x008C8708]
            return Ret(c);  // 004ECFA1 ret
        }
        W32(0x8C8708u, c.edx);  // 004ECFA2 mov [0x008C8708], edx
        c.eax = c.edx;  // 004ECFA8 mov eax, edx
        return Ret(c);  // 004ECFAA ret
    }
    if (c.ecx == 0xC5686EA8u) goto loc_004ECFD9;  // 004ECFB1 jz 0x004ECFD9
    if (c.ecx == 0xDC49456Eu) goto loc_004ECFBE;  // 004ECFB9 jz 0x004ECFBE
loc_004ECFBB:
    c.eax = 0u;  // 004ECFBB xor eax, eax
    return Ret(c);  // 004ECFBD ret
loc_004ECFBE:
    if (c.eax != 0) {  // 004ECFC0 jz 0x004ECFD0
        c.edx = R32(0x8C86F0u);  // 004ECFC2 mov edx, [0x008C86F0]
        W32(c.eax, c.edx);  // 004ECFC8 mov [eax], edx
        c.eax = R32(0x8C86F0u);  // 004ECFCA mov eax, [0x008C86F0]
        return Ret(c);  // 004ECFCF ret
    }
    W32(0x8C86F0u, c.edx);  // 004ECFD0 mov [0x008C86F0], edx
    c.eax = c.edx;  // 004ECFD6 mov eax, edx
    return Ret(c);  // 004ECFD8 ret
loc_004ECFD9:
    if (c.eax != 0) {  // 004ECFDB jz 0x004ECFEB
        c.ecx = R32(0x8C86E4u);  // 004ECFDD mov ecx, [0x008C86E4]
        W32(c.eax, c.ecx);  // 004ECFE3 mov [eax], ecx
        c.eax = R32(0x8C86E4u);  // 004ECFE5 mov eax, [0x008C86E4]
        return Ret(c);  // 004ECFEA ret
    }
    W32(0x8C86E4u, c.edx);  // 004ECFEB mov [0x008C86E4], edx
    c.eax = c.edx;  // 004ECFF1 mov eax, edx
    return Ret(c);  // 004ECFF3 ret
}

// LevelScript_kasserine_pass_AnimHandles_howitzer_m2a1 (004ED000): (key in ecx, out* in eax, value in edx) the howitzer_m2a1 anim handle table
void LevelScript_kasserine_pass_AnimHandles_howitzer_m2a1(X86Context& c) {
    if (c.ecx != 0xADE89651u) {  // 004ED006 jz 0x004ED00B
        c.eax = 0u;  // 004ED008 xor eax, eax
        return Ret(c);  // 004ED00A ret
    }
    if (c.eax != 0) {  // 004ED00D jz 0x004ED01D
        c.ecx = R32(0x8C8720u);  // 004ED00F mov ecx, [0x008C8720]
        W32(c.eax, c.ecx);  // 004ED015 mov [eax], ecx
        c.eax = R32(0x8C8720u);  // 004ED017 mov eax, [0x008C8720]
        return Ret(c);  // 004ED01C ret
    }
    W32(0x8C8720u, c.edx);  // 004ED01D mov [0x008C8720], edx
    c.eax = c.edx;  // 004ED023 mov eax, edx
    return Ret(c);  // 004ED025 ret
}

// LevelScript_kasserine_pass_AnimHandles_kasspass_wounded (004ED200): (key in ecx, out* in eax, value in edx) the kasspass_wounded anim handle table
void LevelScript_kasserine_pass_AnimHandles_kasspass_wounded(X86Context& c) {
    if (c.eax <= 0x4D9C5D07u) {  // 004ED205 jnbe 0x004ED2BB
        if (c.eax != 0x4D9C5D07u) {  // 004ED20B jz 0x004ED2A1
            if (c.eax <= 0x3D4DB5C1u) {  // 004ED216 jnbe 0x004ED27B
                if (c.eax != 0x3D4DB5C1u) {  // 004ED218 jz 0x004ED261
                    if (c.eax != 0x38B194u) {  // 004ED21F jz 0x004ED246
                        if (c.eax != 0xD360D04u) goto loc_004ED329;  // 004ED226 jnz 0x004ED329
                        if (c.ecx != 0) {  // 004ED22E jz 0x004ED23D
                            c.eax = R32(0x8C87BCu);  // 004ED230 mov eax, [0x008C87BC]
                            W32(c.ecx, c.eax);  // 004ED235 mov [ecx], eax
                            c.eax = R32(0x8C87BCu);  // 004ED237 mov eax, [0x008C87BC]
                            return Ret(c);  // 004ED23C ret
                        }
                        W32(0x8C87BCu, c.edx);  // 004ED23D mov [0x008C87BC], edx
                        c.eax = c.edx;  // 004ED243 mov eax, edx
                        return Ret(c);  // 004ED245 ret
                    }
                    if (c.ecx != 0) {  // 004ED248 jz 0x004ED258
                        c.edx = R32(0x8C881Cu);  // 004ED24A mov edx, [0x008C881C]
                        W32(c.ecx, c.edx);  // 004ED250 mov [ecx], edx
                        c.eax = R32(0x8C881Cu);  // 004ED252 mov eax, [0x008C881C]
                        return Ret(c);  // 004ED257 ret
                    }
                    W32(0x8C881Cu, c.edx);  // 004ED258 mov [0x008C881C], edx
                    c.eax = c.edx;  // 004ED25E mov eax, edx
                    return Ret(c);  // 004ED260 ret
                }
                if (c.ecx != 0) {  // 004ED263 jz 0x004ED272
                    c.eax = R32(0x8C87D4u);  // 004ED265 mov eax, [0x008C87D4]
                    W32(c.ecx, c.eax);  // 004ED26A mov [ecx], eax
                    c.eax = R32(0x8C87D4u);  // 004ED26C mov eax, [0x008C87D4]
                    return Ret(c);  // 004ED271 ret
                }
                W32(0x8C87D4u, c.edx);  // 004ED272 mov [0x008C87D4], edx
                c.eax = c.edx;  // 004ED278 mov eax, edx
                return Ret(c);  // 004ED27A ret
            }
            if (c.eax != 0x4D9C5D04u) goto loc_004ED329;  // 004ED280 jnz 0x004ED329
            if (c.ecx != 0) {  // 004ED288 jz 0x004ED298
                c.edx = R32(0x8C8804u);  // 004ED28A mov edx, [0x008C8804]
                W32(c.ecx, c.edx);  // 004ED290 mov [ecx], edx
                c.eax = R32(0x8C8804u);  // 004ED292 mov eax, [0x008C8804]
                return Ret(c);  // 004ED297 ret
            }
            W32(0x8C8804u, c.edx);  // 004ED298 mov [0x008C8804], edx
            c.eax = c.edx;  // 004ED29E mov eax, edx
            return Ret(c);  // 004ED2A0 ret
        }
        if (c.ecx != 0) {  // 004ED2A3 jz 0x004ED2B2
            c.eax = R32(0x8C8810u);  // 004ED2A5 mov eax, [0x008C8810]
            W32(c.ecx, c.eax);  // 004ED2AA mov [ecx], eax
            c.eax = R32(0x8C8810u);  // 004ED2AC mov eax, [0x008C8810]
            return Ret(c);  // 004ED2B1 ret
        }
        W32(0x8C8810u, c.edx);  // 004ED2B2 mov [0x008C8810], edx
        c.eax = c.edx;  // 004ED2B8 mov eax, edx
        return Ret(c);  // 004ED2BA ret
    }
    if (c.eax <= 0xA251A038u) {  // 004ED2C0 jnbe 0x004ED322
        if (c.eax != 0xA251A038u) {  // 004ED2C2 jz 0x004ED307
            if (c.eax != 0x563B2CE0u) {  // 004ED2C9 jz 0x004ED2ED
                if (c.eax != 0xA251A020u) goto loc_004ED329;  // 004ED2D0 jnz 0x004ED329
                if (c.ecx != 0) {  // 004ED2D4 jz 0x004ED2E4
                    c.edx = R32(0x8C87E0u);  // 004ED2D6 mov edx, [0x008C87E0]
                    W32(c.ecx, c.edx);  // 004ED2DC mov [ecx], edx
                    c.eax = R32(0x8C87E0u);  // 004ED2DE mov eax, [0x008C87E0]
                    return Ret(c);  // 004ED2E3 ret
                }
                W32(0x8C87E0u, c.edx);  // 004ED2E4 mov [0x008C87E0], edx
                c.eax = c.edx;  // 004ED2EA mov eax, edx
                return Ret(c);  // 004ED2EC ret
            }
            if (c.ecx != 0) {  // 004ED2EF jz 0x004ED2FE
                c.eax = R32(0x8C87ECu);  // 004ED2F1 mov eax, [0x008C87EC]
                W32(c.ecx, c.eax);  // 004ED2F6 mov [ecx], eax
                c.eax = R32(0x8C87ECu);  // 004ED2F8 mov eax, [0x008C87EC]
                return Ret(c);  // 004ED2FD ret
            }
            W32(0x8C87ECu, c.edx);  // 004ED2FE mov [0x008C87EC], edx
            c.eax = c.edx;  // 004ED304 mov eax, edx
            return Ret(c);  // 004ED306 ret
        }
        if (c.ecx != 0) {  // 004ED309 jz 0x004ED319
            c.edx = R32(0x8C87C8u);  // 004ED30B mov edx, [0x008C87C8]
            W32(c.ecx, c.edx);  // 004ED311 mov [ecx], edx
            c.eax = R32(0x8C87C8u);  // 004ED313 mov eax, [0x008C87C8]
            return Ret(c);  // 004ED318 ret
        }
        W32(0x8C87C8u, c.edx);  // 004ED319 mov [0x008C87C8], edx
        c.eax = c.edx;  // 004ED31F mov eax, edx
        return Ret(c);  // 004ED321 ret
    }
    if (c.eax == 0xD7814950u) goto loc_004ED32C;  // 004ED327 jz 0x004ED32C
loc_004ED329:
    c.eax = 0u;  // 004ED329 xor eax, eax
    return Ret(c);  // 004ED32B ret
loc_004ED32C:
    if (c.ecx != 0) {  // 004ED32E jz 0x004ED33D
        c.eax = R32(0x8C87F8u);  // 004ED330 mov eax, [0x008C87F8]
        W32(c.ecx, c.eax);  // 004ED335 mov [ecx], eax
        c.eax = R32(0x8C87F8u);  // 004ED337 mov eax, [0x008C87F8]
        return Ret(c);  // 004ED33C ret
    }
    W32(0x8C87F8u, c.edx);  // 004ED33D mov [0x008C87F8], edx
    c.eax = c.edx;  // 004ED343 mov eax, edx
    return Ret(c);  // 004ED345 ret
}

// BroLvl_kasspass_AnimSetNames (004ED680): the names of the level's anim sets (Howitzer_m2a1, convoy_*, flak88, generic_human, kasspass_*); the texts Howitzer_m2a1, convoy_jeep_drones, convoy_stuart_drones, flak88, flakvierling, flakvierling_base, generic_human, kasspass_e9_drones, kasspass_jeep_drones, kasspass_jeep_sniped, kasspass_stuart_drones, kasspass_truck_loaders, kasspass_walk_drones, kasspass_willyjeep_sniper, kasspass_wounded, mg42, panzerIV, stuka, tankdeadguys, treeburst, willyjeep; the script interface's 0x922160
void BroLvl_kasspass_AnimSetNames(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x54u;  // 004ED680 sub esp, 0x54
    c.eax = R32(c.esp + 0x58u);  // 004ED683 mov eax, [esp+0x58]
    ua = c.eax; ub = 0x15u;
    W32(c.esp, 0x7FFAF8u);  // 004ED68A mov dword ptr [esp], 0x7FFAF8
    W32(c.esp + 0x4u, 0x7FFAE4u);  // 004ED691 mov dword ptr [esp+0x04], 0x7FFAE4
    W32(c.esp + 0x8u, 0x7FFACCu);  // 004ED699 mov dword ptr [esp+0x08], 0x7FFACC
    W32(c.esp + 0xCu, 0x7F49D4u);  // 004ED6A1 mov dword ptr [esp+0x0C], 0x7F49D4
    W32(c.esp + 0x10u, 0x7F49C4u);  // 004ED6A9 mov dword ptr [esp+0x10], 0x7F49C4
    W32(c.esp + 0x14u, 0x7F49B0u);  // 004ED6B1 mov dword ptr [esp+0x14], 0x7F49B0
    W32(c.esp + 0x18u, 0x83A894u);  // 004ED6B9 mov dword ptr [esp+0x18], 0x83A894
    W32(c.esp + 0x1Cu, 0x7FFAB8u);  // 004ED6C1 mov dword ptr [esp+0x1C], 0x7FFAB8
    W32(c.esp + 0x20u, 0x7FFAA0u);  // 004ED6C9 mov dword ptr [esp+0x20], 0x7FFAA0
    W32(c.esp + 0x24u, 0x7FFA88u);  // 004ED6D1 mov dword ptr [esp+0x24], 0x7FFA88
    W32(c.esp + 0x28u, 0x7FFA70u);  // 004ED6D9 mov dword ptr [esp+0x28], 0x7FFA70
    W32(c.esp + 0x2Cu, 0x7FFA58u);  // 004ED6E1 mov dword ptr [esp+0x2C], 0x7FFA58
    W32(c.esp + 0x30u, 0x7FFA40u);  // 004ED6E9 mov dword ptr [esp+0x30], 0x7FFA40
    W32(c.esp + 0x34u, 0x7FFA24u);  // 004ED6F1 mov dword ptr [esp+0x34], 0x7FFA24
    W32(c.esp + 0x38u, 0x7FFA10u);  // 004ED6F9 mov dword ptr [esp+0x38], 0x7FFA10
    W32(c.esp + 0x3Cu, 0x7F49A8u);  // 004ED701 mov dword ptr [esp+0x3C], 0x7F49A8
    W32(c.esp + 0x40u, 0x7F499Cu);  // 004ED709 mov dword ptr [esp+0x40], 0x7F499C
    W32(c.esp + 0x44u, 0x7F4970u);  // 004ED711 mov dword ptr [esp+0x44], 0x7F4970
    W32(c.esp + 0x48u, 0x7F4960u);  // 004ED719 mov dword ptr [esp+0x48], 0x7F4960
    W32(c.esp + 0x4Cu, 0x7F4954u);  // 004ED721 mov dword ptr [esp+0x4C], 0x7F4954
    W32(c.esp + 0x50u, 0x7F4948u);  // 004ED729 mov dword ptr [esp+0x50], 0x7F4948
    if (int32_t(ua) < int32_t(ub)) {  // 004ED731 jnl 0x004ED753
        c.ecx = R32(c.esp + 0x60u);  // 004ED733 mov ecx, [esp+0x60]
        c.edx = R32(c.esp + c.eax * 4);  // 004ED737 mov edx, [esp+eax*4]
        c.eax = R32(c.esp + 0x5Cu);  // 004ED73A mov eax, [esp+0x5C]
        Push(c, c.ecx);  // 004ED73E push ecx
        Push(c, c.edx);  // 004ED73F push edx
        Push(c, c.eax);  // 004ED740 push eax
        CallAt(c, R32(0x922160u), 0x004ED747);  // 004ED741 call [0x00922160]
        c.esp = c.esp + 0xCu;  // 004ED747 add esp, 0x0C
        SetLow8(c.eax, (c.eax != 0) ? 1u : 0u);  // 004ED74C setnz al
        c.esp = c.esp + 0x54u;  // 004ED74F add esp, 0x54
        return Ret(c);  // 004ED752 ret
    }
    SetLow8(c.eax, 0u);  // 004ED753 xor al, al
    c.esp = c.esp + 0x54u;  // 004ED755 add esp, 0x54
    return Ret(c);  // 004ED758 ret
}

// BroLvl_kasspass_SetGoalAndCall9228D4 (004ED830): 0x922B90 and 0x9228D4 on the entity; the script interface's 0x922B90, 0x9228D4
void BroLvl_kasspass_SetGoalAndCall9228D4(X86Context& c) {
    Push(c, c.esi);  // 004ED830 push esi
    c.esi = R32(c.esp + 0x8u);  // 004ED831 mov esi, [esp+0x08]
    Push(c, c.esi);  // 004ED835 push esi
    CallAt(c, R32(0x922B90u), 0x004ED83C);  // 004ED836 call [0x00922B90]
    c.esp = c.esp + 0x4u;  // 004ED83C add esp, 0x04
    if (int32_t(c.eax) > 0) {  // 004ED841 jle 0x004ED84D
        Push(c, c.esi);  // 004ED843 push esi
        CallAt(c, R32(0x9228D4u), 0x004ED84A);  // 004ED844 call [0x009228D4]
        c.esp = c.esp + 0x4u;  // 004ED84A add esp, 0x04
    }
    c.esi = Pop(c);  // 004ED84D pop esi
    return Ret(c);  // 004ED84E ret
}

// BroLvl_kasspass_SetGoalFromDefaults (004EDB40): a piece of FUN_004ed830 (+0x310); the entity's fields 0x56AED3DA and 0xCC045C84 passed to 0x922B8C and 0x922B24; calls ScrField_Default_56AED3DA, ScrField_Default_CC045C84; the script interface's 0x922B8C, 0x922B24
void BroLvl_kasspass_SetGoalFromDefaults(X86Context& c) {
    Push(c, c.esi);  // 004EDB40 push esi
    c.esi = R32(c.esp + 0x8u);  // 004EDB41 mov esi, [esp+0x08]
    Push(c, c.ecx);  // 004EDB45 push ecx
    c.eax = c.esp;  // 004EDB46 mov eax, esp
    W32(c.eax, c.esi);  // 004EDB48 mov [eax], esi
    CallAt(c, 0x00129E30, 0x004EDB4F);  // 004EDB4A call 0x00129E30
    c.eax = R32(c.eax);  // 004EDB4F mov eax, [eax]
    Push(c, c.eax);  // 004EDB51 push eax
    Push(c, c.esi);  // 004EDB52 push esi
    CallAt(c, R32(0x922B8Cu), 0x004EDB59);  // 004EDB53 call [0x00922B8C]
    c.esp = c.esp + 0x8u;  // 004EDB59 add esp, 0x08
    c.eax = c.esp;  // 004EDB5C mov eax, esp
    W32(c.eax, c.esi);  // 004EDB5E mov [eax], esi
    CallAt(c, 0x0012A2C0, 0x004EDB65);  // 004EDB60 call 0x0012A2C0
    c.edx = R32(c.eax);  // 004EDB65 mov edx, [eax]
    c.esp = c.esp - 0x8u;  // 004EDB67 sub esp, 0x08
    c.ecx = c.esp;  // 004EDB6A mov ecx, esp
    W32(c.ecx, c.edx);  // 004EDB6C mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 004EDB6E mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004EDB71 mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 004EDB74 mov [ecx+0x04], edx
    Push(c, c.esi);  // 004EDB77 push esi
    W32(c.ecx + 0x8u, c.eax);  // 004EDB78 mov [ecx+0x08], eax
    CallAt(c, R32(0x922B24u), 0x004EDB81);  // 004EDB7B call [0x00922B24]
    c.esp = c.esp + 0x10u;  // 004EDB81 add esp, 0x10
    c.esi = Pop(c);  // 004EDB84 pop esi
    return Ret(c);  // 004EDB85 ret
}

// BroLvl_kasspass_CallSlot9224A4 (004EDC40): a piece of FUN_004edc10 (+0x30); 0x9224A4; the script interface's 0x9224A4
void BroLvl_kasspass_CallSlot9224A4(X86Context& c) {
    c.eax = R32(0x921DBCu);  // 004EDC40 mov eax, [0x00921DBC]
    c.eax = R32(c.eax + 0x844u);  // 004EDC45 mov eax, [eax+0x844]
    if (c.eax != 0) {  // 004EDC4D jz 0x004EDC5E
        Push(c, 0xBF800000u);  // 004EDC4F push 0xBF800000
        Push(c, c.eax);  // 004EDC54 push eax
        CallAt(c, R32(0x9224A4u), 0x004EDC5B);  // 004EDC55 call [0x009224A4]
        c.esp = c.esp + 0x8u;  // 004EDC5B add esp, 0x08
    }
    return Ret(c);  // 004EDC5E ret
}

// BroLvl_kasspass_SetSunSettings (004EDC60): the script interface's 0x922A14, 0x922A18, 0x922A1C, 0x922A20, 0x922A08 and 0x922A10 set with constants; the script interface's 0x922A14, 0x922A18, 0x922A1C, 0x922A20, 0x922A08, 0x922A10
void BroLvl_kasspass_SetSunSettings(X86Context& c) {
    Push(c, 0x3F4CCCCDu);  // 004EDC60 push 0x3F4CCCCD
    CallAt(c, R32(0x922A14u), 0x004EDC6B);  // 004EDC65 call [0x00922A14]
    Push(c, 0x3F666666u);  // 004EDC6B push 0x3F666666
    CallAt(c, R32(0x922A18u), 0x004EDC76);  // 004EDC70 call [0x00922A18]
    Push(c, 0x3F866666u);  // 004EDC76 push 0x3F866666
    CallAt(c, R32(0x922A1Cu), 0x004EDC81);  // 004EDC7B call [0x00922A1C]
    Push(c, 0x6u);  // 004EDC81 push 0x06
    CallAt(c, R32(0x922A20u), 0x004EDC89);  // 004EDC83 call [0x00922A20]
    Push(c, 0x457A0000u);  // 004EDC89 push 0x457A0000
    Push(c, 0x43480000u);  // 004EDC8E push 0x43480000
    CallAt(c, R32(0x922A08u), 0x004EDC99);  // 004EDC93 call [0x00922A08]
    Push(c, 0x3EA0C49Cu);  // 004EDC99 push 0x3EA0C49C
    Push(c, 0x3EBAE148u);  // 004EDC9E push 0x3EBAE148
    Push(c, 0x3ED70A3Du);  // 004EDCA3 push 0x3ED70A3D
    CallAt(c, R32(0x922A10u), 0x004EDCAE);  // 004EDCA8 call [0x00922A10]
    c.esp = c.esp + 0x24u;  // 004EDCAE add esp, 0x24
    return Ret(c);  // 004EDCB1 ret
}

// BroLvl_kasspass_SetAmbientTrack (004EDD30): the ambient BG_KPASS_EXT set (0x922308); the texts BG_KPASS_EXT; calls ScriptString_FromText, ScriptString_Release; the script interface's 0x922308; an SEH frame
void BroLvl_kasspass_SetAmbientTrack(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004EDD30 push 0xFFFFFFFF
    Push(c, 0x345F7Au);  // 004EDD32 push 0x345F7A
    c.eax = R32(c.fs_base);  // 004EDD37 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004EDD3D push eax
    W32(c.fs_base, c.esp);  // 004EDD3E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004EDD45 push ecx
    Push(c, 0x7FFC1Cu);  // 004EDD46 push 0x7FFC1C
    c.ecx = c.esp + 0x4u;  // 004EDD4B lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x004EDD54);  // 004EDD4F call 0x0011EB50
    c.eax = c.esp;  // 004EDD54 lea eax, [esp]
    Push(c, c.eax);  // 004EDD57 push eax
    W32(c.esp + 0x10u, 0x0u);  // 004EDD58 mov dword ptr [esp+0x10], 0x00
    CallAt(c, R32(0x922308u), 0x004EDD66);  // 004EDD60 call [0x00922308]
    c.esp = c.esp + 0x4u;  // 004EDD66 add esp, 0x04
    c.ecx = c.esp;  // 004EDD69 lea ecx, [esp]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 004EDD6C mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004EDD79);  // 004EDD74 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 004EDD79 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 004EDD7D mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 004EDD84 add esp, 0x10
    return Ret(c);  // 004EDD87 ret
}

// BroLvl_kasspass_DuststormFx (004EDD90): the fx duststorm_heavy_lc played (0x9221DC); the texts duststorm_heavy_lc; calls ScriptString_FromText, ScriptString_Release; the script interface's 0x9221DC; an SEH frame
void BroLvl_kasspass_DuststormFx(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004EDD90 push 0xFFFFFFFF
    Push(c, 0x345F8Cu);  // 004EDD92 push 0x345F8C
    c.eax = R32(c.fs_base);  // 004EDD97 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004EDD9D push eax
    W32(c.fs_base, c.esp);  // 004EDD9E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004EDDA5 push ecx
    c.ecx = R32(0x921DBCu);  // 004EDDA6 mov ecx, [0x00921DBC]
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x96Cu)));  // 004EDDAC mov al, byte ptr [ecx+0x96C]
    if ((c.eax & 0xFF) == 0) {  // 004EDDB4 jnz 0x004EDE26
        Push(c, 0x7FCF50u);  // 004EDDB6 push 0x7FCF50
        c.ecx = c.esp + 0x4u;  // 004EDDBB lea ecx, [esp+0x04]
        CallAt(c, 0x0011EB50, 0x004EDDC4);  // 004EDDBF call 0x0011EB50
        c.eax = R32(0x921DBCu);  // 004EDDC4 mov eax, [0x00921DBC]
        c.eax = R32(c.eax + 0x8ACu);  // 004EDDC9 mov eax, [eax+0x8AC]
        Push(c, 0x0u);  // 004EDDCF push 0x00
        Push(c, 0x1u);  // 004EDDD1 push 0x01
        Push(c, 0x85A7CF7u);  // 004EDDD3 push 0x85A7CF7
        c.ecx = c.esp + 0xCu;  // 004EDDD8 lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 004EDDDC push ecx
        Push(c, c.eax);  // 004EDDDD push eax
        W32(c.esp + 0x20u, 0x0u);  // 004EDDDE mov dword ptr [esp+0x20], 0x00
        CallAt(c, R32(0x9221DCu), 0x004EDDEC);  // 004EDDE6 call [0x009221DC]
        c.edx = R32(0x921DBCu);  // 004EDDEC mov edx, [0x00921DBC]
        c.esp = c.esp + 0x14u;  // 004EDDF2 add esp, 0x14
        c.ecx = c.esp;  // 004EDDF5 lea ecx, [esp]
        W32(c.edx + 0x8C0u, c.eax);  // 004EDDF8 mov [edx+0x8C0], eax
        W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 004EDDFE mov dword ptr [esp+0x0C], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x004EDE0B);  // 004EDE06 call 0x0011D640
        c.eax = R32(0x921DBCu);  // 004EDE0B mov eax, [0x00921DBC]
        W8(c.eax + 0x96Cu, uint8_t(0x1u));  // 004EDE10 mov byte ptr [eax+0x96C], 0x01
        c.ecx = R32(c.esp + 0x4u);  // 004EDE17 mov ecx, [esp+0x04]
        W32(c.fs_base, c.ecx);  // 004EDE1B mov fs:[0x00000000], ecx
        c.esp = c.esp + 0x10u;  // 004EDE22 add esp, 0x10
        return Ret(c);  // 004EDE25 ret
    }
    W8(c.ecx + 0x96Cu, uint8_t(0x1u));  // 004EDE26 mov byte ptr [ecx+0x96C], 0x01
    c.ecx = R32(c.esp + 0x4u);  // 004EDE2D mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 004EDE31 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 004EDE38 add esp, 0x10
    return Ret(c);  // 004EDE3B ret
}

// BroLvl_kasspass_UnlinkAndDelete (004EDF00): 0x922570 and the entity deleted (0x922540); the script interface's 0x922570, 0x922540
void BroLvl_kasspass_UnlinkAndDelete(X86Context& c) {
    Push(c, c.esi);  // 004EDF00 push esi
    c.esi = R32(c.esp + 0x8u);  // 004EDF01 mov esi, [esp+0x08]
    Push(c, c.esi);  // 004EDF05 push esi
    CallAt(c, R32(0x922570u), 0x004EDF0C);  // 004EDF06 call [0x00922570]
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x10u)));  // 004EDF0C mov al, byte ptr [esp+0x10]
    c.esp = c.esp + 0x4u;  // 004EDF10 add esp, 0x04
    if ((c.eax & 0xFF) != 0) {  // 004EDF15 jz 0x004EDF21
        Push(c, c.esi);  // 004EDF17 push esi
        CallAt(c, R32(0x922540u), 0x004EDF1E);  // 004EDF18 call [0x00922540]
        c.esp = c.esp + 0x4u;  // 004EDF1E add esp, 0x04
    }
    c.esi = Pop(c);  // 004EDF21 pop esi
    return Ret(c);  // 004EDF22 ret
}

// BroLvl_kasspass_RandomGoalHealth (004EE340): a random pick (0x92222C), the position (0x922B20), goal (0x922B90) and health (0x922558) set; the script interface's 0x92222C, 0x922B20, 0x922B90, 0x922558
void BroLvl_kasspass_RandomGoalHealth(X86Context& c) {
    c.esp = c.esp - 0x30u;  // 004EE340 sub esp, 0x30
    Push(c, 0x5u);  // 004EE343 push 0x05
    CallAt(c, R32(0x92222Cu), 0x004EE34B);  // 004EE345 call [0x0092222C]
    c.eax = c.eax + 0xFFFFFFF6u;  // 004EE34B add eax, 0xFFFFFFF6
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004EE34E cvtsi2ss xmm0, eax
    Push(c, 0x5u);  // 004EE352 push 0x05
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 004EE354 movss [esp+0x14], xmm0
    CallAt(c, R32(0x92222Cu), 0x004EE360);  // 004EE35A call [0x0092222C]
    c.eax = c.eax - 0xAu;  // 004EE360 sub eax, 0x0A
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004EE363 cvtsi2ss xmm0, eax
    c.eax = R32(0x921DD0u);  // 004EE367 mov eax, [0x00921DD0]
    Push(c, c.eax);  // 004EE36C push eax
    c.ecx = c.esp + 0x30u;  // 004EE36D lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 004EE371 push ecx
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 004EE372 movss [esp+0x20], xmm0
    CallAt(c, R32(0x922B20u), 0x004EE37E);  // 004EE378 call [0x00922B20]
    c.edx = R32(c.eax);  // 004EE37E mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 004EE380 mov ecx, [eax+0x04]
    W32(c.esp + 0x10u, c.edx);  // 004EE383 mov [esp+0x10], edx
    c.edx = R32(c.eax + 0x8u);  // 004EE387 mov edx, [eax+0x08]
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 004EE38A movss xmm0, dword ptr [esp+0x10]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x1Cu));  // 004EE390 addss xmm0, [esp+0x1C]
    c.eax = R32(0x921DD0u);  // 004EE396 mov eax, [0x00921DD0]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 004EE39B movss [esp+0x28], xmm0
    W32(c.esp + 0x14u, c.ecx);  // 004EE3A1 mov [esp+0x14], ecx
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 004EE3A5 movss xmm0, dword ptr [esp+0x14]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x20u));  // 004EE3AB addss xmm0, [esp+0x20]
    W32(c.esp + 0x18u, c.edx);  // 004EE3B1 mov [esp+0x18], edx
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 004EE3B5 movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 004EE3BB movss xmm0, dword ptr [esp+0x18]
    Push(c, c.eax);  // 004EE3C1 push eax
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 004EE3C2 movss [esp+0x34], xmm0
    CallAt(c, R32(0x922B90u), 0x004EE3CE);  // 004EE3C8 call [0x00922B90]
    c.edx = R32(0x921DD0u);  // 004EE3CE mov edx, [0x00921DD0]
    c.esp = c.esp + 0x14u;  // 004EE3D4 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 004EE3D7 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 004EE3DB push ecx
    c.eax = c.eax + 0x64u;  // 004EE3DC add eax, 0x64
    Push(c, c.ecx);  // 004EE3DF push ecx
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004EE3E0 cvtsi2ss xmm0, eax
    W32(c.esp, c.xmm[0].u[0]);  // 004EE3E4 movss [esp], xmm0
    Push(c, c.edx);  // 004EE3E9 push edx
    CallAt(c, R32(0x922558u), 0x004EE3F0);  // 004EE3EA call [0x00922558]
    c.esp = c.esp + 0x3Cu;  // 004EE3F0 add esp, 0x3C
    return Ret(c);  // 004EE3F3 ret
}

// Bro_kasserine_pass__MissionFail (004EE400): the texts kasserine_pass::MissionFail, KASSERINE_PASS_LEAVING_COMBAT_FAILURE; calls Scr_HashName, ScriptString_FromText, ScriptString_Release; the script interface's 0x9221C0, 0x922438; an SEH frame
void Bro_kasserine_pass__MissionFail(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004EE400 push 0xFFFFFFFF
    Push(c, 0x345FE2u);  // 004EE402 push 0x345FE2
    c.eax = R32(c.fs_base);  // 004EE407 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004EE40D push eax
    W32(c.fs_base, c.esp);  // 004EE40E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 004EE415 sub esp, 0x08
    c.eax = c.esp + 0x4u;  // 004EE418 lea eax, [esp+0x04]
    Push(c, 0x7FFC8Cu);  // 004EE41C push 0x7FFC8C
    Push(c, c.eax);  // 004EE421 push eax
    CallAt(c, 0x0011D890, 0x004EE427);  // 004EE422 call 0x0011D890
    c.eax = R32(c.eax);  // 004EE427 mov eax, [eax]
    c.ecx = R32(c.esp + 0x20u);  // 004EE429 mov ecx, [esp+0x20]
    Push(c, c.eax);  // 004EE42D push eax
    Push(c, 0xE2A210CFu);  // 004EE42E push 0xE2A210CF
    Push(c, c.ecx);  // 004EE433 push ecx
    CallAt(c, R32(0x9221C0u), 0x004EE43A);  // 004EE434 call [0x009221C0]
    c.esp = c.esp + 0x14u;  // 004EE43A add esp, 0x14
    Push(c, 0x7FFC64u);  // 004EE43D push 0x7FFC64
    c.ecx = c.esp + 0x4u;  // 004EE442 lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x004EE44B);  // 004EE446 call 0x0011EB50
    c.edx = c.esp;  // 004EE44B lea edx, [esp]
    Push(c, c.edx);  // 004EE44E push edx
    W32(c.esp + 0x14u, 0x0u);  // 004EE44F mov dword ptr [esp+0x14], 0x00
    CallAt(c, R32(0x922438u), 0x004EE45D);  // 004EE457 call [0x00922438]
    c.esp = c.esp + 0x4u;  // 004EE45D add esp, 0x04
    c.ecx = c.esp;  // 004EE460 lea ecx, [esp]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 004EE463 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004EE470);  // 004EE46B call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 004EE470 mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 004EE474 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 004EE47B add esp, 0x14
    return Ret(c);  // 004EE47E ret
}

// BroLvl_kasserine_pass_SaveJeepPosition (004EEE60): the texts level_jeep_origin, level_jeep_angles; calls Scr_HashName; the script interface's 0x922B20, 0x922334, 0x922BA0
void BroLvl_kasserine_pass_SaveJeepPosition(X86Context& c) {
    c.esp = c.esp - 0x1Cu;  // 004EEE60 sub esp, 0x1C
    c.eax = R32(0x921DBCu);  // 004EEE63 mov eax, [0x00921DBC]
    c.ecx = R32(c.eax + 0x898u);  // 004EEE68 mov ecx, [eax+0x898]
    Push(c, c.ecx);  // 004EEE6E push ecx
    c.edx = c.esp + 0x14u;  // 004EEE6F lea edx, [esp+0x14]
    Push(c, c.edx);  // 004EEE73 push edx
    CallAt(c, R32(0x922B20u), 0x004EEE7A);  // 004EEE74 call [0x00922B20]
    c.ecx = R32(c.eax);  // 004EEE7A mov ecx, [eax]
    W32(c.esp + 0xCu, c.ecx);  // 004EEE7C mov [esp+0x0C], ecx
    c.edx = R32(c.eax + 0x4u);  // 004EEE80 mov edx, [eax+0x04]
    W32(c.esp + 0x10u, c.edx);  // 004EEE83 mov [esp+0x10], edx
    c.eax = R32(c.eax + 0x8u);  // 004EEE87 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x8u;  // 004EEE8A lea ecx, [esp+0x08]
    Push(c, 0x7FFE3Cu);  // 004EEE8E push 0x7FFE3C
    Push(c, c.ecx);  // 004EEE93 push ecx
    W32(c.esp + 0x1Cu, c.eax);  // 004EEE94 mov [esp+0x1C], eax
    CallAt(c, 0x0011D890, 0x004EEE9D);  // 004EEE98 call 0x0011D890
    c.eax = R32(c.eax);  // 004EEE9D mov eax, [eax]
    c.edx = c.esp + 0x14u;  // 004EEE9F lea edx, [esp+0x14]
    Push(c, c.edx);  // 004EEEA3 push edx
    Push(c, c.eax);  // 004EEEA4 push eax
    CallAt(c, R32(0x922334u), 0x004EEEAB);  // 004EEEA5 call [0x00922334]
    c.eax = R32(0x921DBCu);  // 004EEEAB mov eax, [0x00921DBC]
    c.ecx = R32(c.eax + 0x898u);  // 004EEEB0 mov ecx, [eax+0x898]
    Push(c, c.ecx);  // 004EEEB6 push ecx
    c.edx = c.esp + 0x2Cu;  // 004EEEB7 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 004EEEBB push edx
    CallAt(c, R32(0x922BA0u), 0x004EEEC2);  // 004EEEBC call [0x00922BA0]
    c.ecx = R32(c.eax);  // 004EEEC2 mov ecx, [eax]
    W32(c.esp + 0x24u, c.ecx);  // 004EEEC4 mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x4u);  // 004EEEC8 mov edx, [eax+0x04]
    W32(c.esp + 0x28u, c.edx);  // 004EEECB mov [esp+0x28], edx
    c.eax = R32(c.eax + 0x8u);  // 004EEECF mov eax, [eax+0x08]
    c.ecx = c.esp + 0x20u;  // 004EEED2 lea ecx, [esp+0x20]
    Push(c, 0x7FFE28u);  // 004EEED6 push 0x7FFE28
    Push(c, c.ecx);  // 004EEEDB push ecx
    W32(c.esp + 0x34u, c.eax);  // 004EEEDC mov [esp+0x34], eax
    CallAt(c, 0x0011D890, 0x004EEEE5);  // 004EEEE0 call 0x0011D890
    c.eax = R32(c.eax);  // 004EEEE5 mov eax, [eax]
    c.edx = c.esp + 0x2Cu;  // 004EEEE7 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 004EEEEB push edx
    Push(c, c.eax);  // 004EEEEC push eax
    CallAt(c, R32(0x922334u), 0x004EEEF3);  // 004EEEED call [0x00922334]
    c.esp = c.esp + 0x4Cu;  // 004EEEF3 add esp, 0x4C
    return Ret(c);  // 004EEEF6 ret
}

// BroLvl_kasspass_RestoreJeepPosition (004EF0A0): the jeep's goal and position restored (0x922B90, 0x922338, 0x922B20, 0x922334, 0x922BA0); the script interface's 0x922B90, 0x922338, 0x922B20, 0x922334, 0x922BA0
void BroLvl_kasspass_RestoreJeepPosition(X86Context& c) {
    c.esp = c.esp - 0x18u;  // 004EF0A0 sub esp, 0x18
    c.eax = R32(0x921DBCu);  // 004EF0A3 mov eax, [0x00921DBC]
    c.ecx = R32(c.eax + 0x840u);  // 004EF0A8 mov ecx, [eax+0x840]
    Push(c, c.ecx);  // 004EF0AE push ecx
    CallAt(c, R32(0x922B90u), 0x004EF0B5);  // 004EF0AF call [0x00922B90]
    Push(c, c.eax);  // 004EF0B5 push eax
    Push(c, 0x2278D137u);  // 004EF0B6 push 0x2278D137
    CallAt(c, R32(0x922338u), 0x004EF0C1);  // 004EF0BB call [0x00922338]
    c.edx = R32(0x921DBCu);  // 004EF0C1 mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x840u);  // 004EF0C7 mov eax, [edx+0x840]
    Push(c, c.eax);  // 004EF0CD push eax
    c.ecx = c.esp + 0x1Cu;  // 004EF0CE lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004EF0D2 push ecx
    CallAt(c, R32(0x922B20u), 0x004EF0D9);  // 004EF0D3 call [0x00922B20]
    c.edx = R32(c.eax);  // 004EF0D9 mov edx, [eax]
    W32(c.esp + 0x14u, c.edx);  // 004EF0DB mov [esp+0x14], edx
    c.ecx = R32(c.eax + 0x4u);  // 004EF0DF mov ecx, [eax+0x04]
    W32(c.esp + 0x18u, c.ecx);  // 004EF0E2 mov [esp+0x18], ecx
    c.edx = R32(c.eax + 0x8u);  // 004EF0E6 mov edx, [eax+0x08]
    c.eax = c.esp + 0x14u;  // 004EF0E9 lea eax, [esp+0x14]
    Push(c, c.eax);  // 004EF0ED push eax
    Push(c, 0x2D0CFE91u);  // 004EF0EE push 0x2D0CFE91
    W32(c.esp + 0x24u, c.edx);  // 004EF0F3 mov [esp+0x24], edx
    CallAt(c, R32(0x922334u), 0x004EF0FD);  // 004EF0F7 call [0x00922334]
    c.ecx = R32(0x921DBCu);  // 004EF0FD mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x840u);  // 004EF103 mov edx, [ecx+0x840]
    Push(c, c.edx);  // 004EF109 push edx
    c.eax = c.esp + 0x2Cu;  // 004EF10A lea eax, [esp+0x2C]
    Push(c, c.eax);  // 004EF10E push eax
    CallAt(c, R32(0x922BA0u), 0x004EF115);  // 004EF10F call [0x00922BA0]
    c.ecx = R32(c.eax);  // 004EF115 mov ecx, [eax]
    W32(c.esp + 0x24u, c.ecx);  // 004EF117 mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x4u);  // 004EF11B mov edx, [eax+0x04]
    c.ecx = c.esp + 0x24u;  // 004EF11E lea ecx, [esp+0x24]
    W32(c.esp + 0x28u, c.edx);  // 004EF122 mov [esp+0x28], edx
    c.eax = R32(c.eax + 0x8u);  // 004EF126 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 004EF129 push ecx
    Push(c, 0x30CBD30Cu);  // 004EF12A push 0x30CBD30C
    W32(c.esp + 0x34u, c.eax);  // 004EF12F mov [esp+0x34], eax
    CallAt(c, R32(0x922334u), 0x004EF139);  // 004EF133 call [0x00922334]
    c.edx = R32(0x921DBCu);  // 004EF139 mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x9E8u);  // 004EF13F mov eax, [edx+0x9E8]
    Push(c, c.eax);  // 004EF145 push eax
    CallAt(c, R32(0x922B90u), 0x004EF14C);  // 004EF146 call [0x00922B90]
    Push(c, c.eax);  // 004EF14C push eax
    Push(c, 0xE897387u);  // 004EF14D push 0xE897387
    CallAt(c, R32(0x922338u), 0x004EF158);  // 004EF152 call [0x00922338]
    c.ecx = R32(0x921DBCu);  // 004EF158 mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x9E8u);  // 004EF15E mov edx, [ecx+0x9E8]
    Push(c, c.edx);  // 004EF164 push edx
    c.eax = c.esp + 0x48u;  // 004EF165 lea eax, [esp+0x48]
    Push(c, c.eax);  // 004EF169 push eax
    CallAt(c, R32(0x922B20u), 0x004EF170);  // 004EF16A call [0x00922B20]
    c.ecx = R32(c.eax);  // 004EF170 mov ecx, [eax]
    W32(c.esp + 0x40u, c.ecx);  // 004EF172 mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x4u);  // 004EF176 mov edx, [eax+0x04]
    c.esp = c.esp + 0x40u;  // 004EF179 add esp, 0x40
    c.ecx = c.esp;  // 004EF17C lea ecx, [esp]
    W32(c.esp + 0x4u, c.edx);  // 004EF17F mov [esp+0x04], edx
    c.eax = R32(c.eax + 0x8u);  // 004EF183 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 004EF186 push ecx
    Push(c, 0x1FD5C21u);  // 004EF187 push 0x1FD5C21
    W32(c.esp + 0x10u, c.eax);  // 004EF18C mov [esp+0x10], eax
    CallAt(c, R32(0x922334u), 0x004EF196);  // 004EF190 call [0x00922334]
    c.edx = R32(0x921DBCu);  // 004EF196 mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x9E8u);  // 004EF19C mov eax, [edx+0x9E8]
    Push(c, c.eax);  // 004EF1A2 push eax
    c.ecx = c.esp + 0x18u;  // 004EF1A3 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 004EF1A7 push ecx
    CallAt(c, R32(0x922BA0u), 0x004EF1AE);  // 004EF1A8 call [0x00922BA0]
    c.edx = R32(c.eax);  // 004EF1AE mov edx, [eax]
    W32(c.esp + 0x10u, c.edx);  // 004EF1B0 mov [esp+0x10], edx
    c.ecx = R32(c.eax + 0x4u);  // 004EF1B4 mov ecx, [eax+0x04]
    W32(c.esp + 0x14u, c.ecx);  // 004EF1B7 mov [esp+0x14], ecx
    c.edx = R32(c.eax + 0x8u);  // 004EF1BB mov edx, [eax+0x08]
    c.eax = c.esp + 0x10u;  // 004EF1BE lea eax, [esp+0x10]
    Push(c, c.eax);  // 004EF1C2 push eax
    Push(c, 0x1C3A71BCu);  // 004EF1C3 push 0x1C3A71BC
    W32(c.esp + 0x20u, c.edx);  // 004EF1C8 mov [esp+0x20], edx
    CallAt(c, R32(0x922334u), 0x004EF1D2);  // 004EF1CC call [0x00922334]
    c.esp = c.esp + 0x30u;  // 004EF1D2 add esp, 0x30
    return Ret(c);  // 004EF1D5 ret
}

// BroLvl_kasspass_TankCommClipOn (004EFDA0): the trigger stupid_tank_comm_clip found and turned on (BroScr_TriggerOn); the texts stupid_tank_comm_clip; calls ScriptString_FromText, ScriptString_Release, BroScr_TriggerOn; the script interface's 0x9221C4; an SEH frame
void BroLvl_kasspass_TankCommClipOn(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004EFDA0 push 0xFFFFFFFF
    Push(c, 0x3461DAu);  // 004EFDA2 push 0x3461DA
    c.eax = R32(c.fs_base);  // 004EFDA7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004EFDAD push eax
    W32(c.fs_base, c.esp);  // 004EFDAE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 004EFDB5 sub esp, 0x08
    Push(c, c.esi);  // 004EFDB8 push esi
    Push(c, 0x7FFE50u);  // 004EFDB9 push 0x7FFE50
    c.ecx = c.esp + 0x8u;  // 004EFDBE lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x004EFDC7);  // 004EFDC2 call 0x0011EB50
    Push(c, 0x0u);  // 004EFDC7 push 0x00
    Push(c, 0x0u);  // 004EFDC9 push 0x00
    Push(c, 0x0u);  // 004EFDCB push 0x00
    c.eax = c.esp + 0x10u;  // 004EFDCD lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 004EFDD1 push 0xD786B4C
    Push(c, c.eax);  // 004EFDD6 push eax
    W32(c.esp + 0x28u, 0x0u);  // 004EFDD7 mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x9221C4u), 0x004EFDE5);  // 004EFDDF call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004EFDE5 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 004EFDE8 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 004EFDEC mov esi, eax
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 004EFDEE mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004EFDFB);  // 004EFDF6 call 0x0011D640
    Push(c, c.ecx);  // 004EFDFB push ecx
    c.eax = c.esp;  // 004EFDFC mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 004EFDFE mov [esp+0x0C], esp
    W32(c.eax, c.esi);  // 004EFE02 mov [eax], esi
    CallAt(c, 0x0019B940, 0x004EFE09);  // 004EFE04 call 0x0019B940
    c.ecx = R32(c.esp + 0x10u);  // 004EFE09 mov ecx, [esp+0x10]
    c.esp = c.esp + 0x4u;  // 004EFE0D add esp, 0x04
    W32(c.fs_base, c.ecx);  // 004EFE10 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004EFE17 pop esi
    c.esp = c.esp + 0x14u;  // 004EFE18 add esp, 0x14
    return Ret(c);  // 004EFE1B ret
}

// BroLvl_kasserine_pass_FrontGateWarn (004F03E0): the texts e4_frontgate, e4_frontgate_warn; calls ScriptString_FromText, ScriptString_Release, BroScr_TriggerOn; the script interface's 0x9221A4, 0x9221C4; an SEH frame
void BroLvl_kasserine_pass_FrontGateWarn(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 004F03E0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 004F03E6 push 0xFFFFFFFF
    Push(c, 0x34625Eu);  // 004F03E8 push 0x34625E
    Push(c, c.eax);  // 004F03ED push eax
    c.eax = R32(0x921DBCu);  // 004F03EE mov eax, [0x00921DBC]
    W32(c.fs_base, c.esp);  // 004F03F3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 004F03FA sub esp, 0x08
    ua = c.eax;
    Push(c, c.esi);  // 004F03FF push esi
    if (ua != 0) {  // 004F0400 jz 0x004F0407
        c.eax = c.eax + 0x4u;  // 004F0402 add eax, 0x04
        goto loc_004F0409;  // 004F0405 jmp 0x004F0409
    }
    c.eax = 0u;  // 004F0407 xor eax, eax
loc_004F0409:
    c.eax = R32(c.eax);  // 004F0409 mov eax, [eax]
    Push(c, 0xA4B2A7A8u);  // 004F040B push 0xA4B2A7A8
    Push(c, c.eax);  // 004F0410 push eax
    CallAt(c, R32(0x9221A4u), 0x004F0417);  // 004F0411 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 004F0417 add esp, 0x08
    Push(c, 0x7FFE90u);  // 004F041A push 0x7FFE90
    c.ecx = c.esp + 0x8u;  // 004F041F lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x004F0428);  // 004F0423 call 0x0011EB50
    Push(c, 0x0u);  // 004F0428 push 0x00
    Push(c, 0x0u);  // 004F042A push 0x00
    Push(c, 0x0u);  // 004F042C push 0x00
    c.eax = c.esp + 0x10u;  // 004F042E lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 004F0432 push 0xD786B4C
    Push(c, c.eax);  // 004F0437 push eax
    W32(c.esp + 0x28u, 0x0u);  // 004F0438 mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x9221C4u), 0x004F0446);  // 004F0440 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004F0446 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 004F0449 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 004F044D mov esi, eax
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 004F044F mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004F045C);  // 004F0457 call 0x0011D640
    Push(c, c.ecx);  // 004F045C push ecx
    c.eax = c.esp;  // 004F045D mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 004F045F mov [esp+0x08], esp
    W32(c.eax, c.esi);  // 004F0463 mov [eax], esi
    CallAt(c, 0x0019B940, 0x004F046A);  // 004F0465 call 0x0019B940
    c.esp = c.esp + 0x4u;  // 004F046A add esp, 0x04
    Push(c, 0x7FFE7Cu);  // 004F046D push 0x7FFE7C
    c.ecx = c.esp + 0xCu;  // 004F0472 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004F047B);  // 004F0476 call 0x0011EB50
    Push(c, 0x0u);  // 004F047B push 0x00
    Push(c, 0x0u);  // 004F047D push 0x00
    Push(c, 0x0u);  // 004F047F push 0x00
    c.ecx = c.esp + 0x14u;  // 004F0481 lea ecx, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 004F0485 push 0xD786B4C
    Push(c, c.ecx);  // 004F048A push ecx
    W32(c.esp + 0x28u, 0x1u);  // 004F048B mov dword ptr [esp+0x28], 0x01
    CallAt(c, R32(0x9221C4u), 0x004F0499);  // 004F0493 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004F0499 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 004F049C lea ecx, [esp+0x08]
    c.esi = c.eax;  // 004F04A0 mov esi, eax
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 004F04A2 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004F04AF);  // 004F04AA call 0x0011D640
    Push(c, c.ecx);  // 004F04AF push ecx
    c.eax = c.esp;  // 004F04B0 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 004F04B2 mov [esp+0x08], esp
    W32(c.eax, c.esi);  // 004F04B6 mov [eax], esi
    CallAt(c, 0x0019B940, 0x004F04BD);  // 004F04B8 call 0x0019B940
    c.ecx = R32(c.esp + 0x10u);  // 004F04BD mov ecx, [esp+0x10]
    c.esp = c.esp + 0x4u;  // 004F04C1 add esp, 0x04
    W32(c.fs_base, c.ecx);  // 004F04C4 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004F04CB pop esi
    c.esp = c.esp + 0x14u;  // 004F04CC add esp, 0x14
    return Ret(c);  // 004F04CF ret
}

// BroLvl_kasserine_pass_Event5Fences_3 (004F15B0): the texts fence_middle, e5_fence_middle, e5_fence_left, e5_fence_right; calls ScriptString_FromText, ScriptString_Release; the script interface's 0x9221C4, 0x922540; an SEH frame
void BroLvl_kasserine_pass_Event5Fences_3(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004F15B0 push 0xFFFFFFFF
    Push(c, 0x34633Eu);  // 004F15B2 push 0x34633E
    c.eax = R32(c.fs_base);  // 004F15B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004F15BD push eax
    W32(c.fs_base, c.esp);  // 004F15BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 004F15C5 sub esp, 0x08
    Push(c, c.esi);  // 004F15C8 push esi
    Push(c, c.edi);  // 004F15C9 push edi
    Push(c, 0x800000u);  // 004F15CA push 0x800000
    c.ecx = c.esp + 0xCu;  // 004F15CF lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004F15D8);  // 004F15D3 call 0x0011EB50
    Push(c, 0x0u);  // 004F15D8 push 0x00
    Push(c, 0x0u);  // 004F15DA push 0x00
    Push(c, 0x0u);  // 004F15DC push 0x00
    c.eax = c.esp + 0x14u;  // 004F15DE lea eax, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 004F15E2 push 0xD786B4C
    Push(c, c.eax);  // 004F15E7 push eax
    W32(c.esp + 0x2Cu, 0x0u);  // 004F15E8 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, R32(0x9221C4u), 0x004F15F6);  // 004F15F0 call [0x009221C4]
    c.edi = c.edi | 0xFFFFFFFFu;  // 004F15F6 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 004F15F9 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 004F15FC lea ecx, [esp+0x08]
    c.esi = c.eax;  // 004F1600 mov esi, eax
    W32(c.esp + 0x18u, c.edi);  // 004F1602 mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x004F160B);  // 004F1606 call 0x0011D640
    Push(c, c.esi);  // 004F160B push esi
    CallAt(c, R32(0x922540u), 0x004F1612);  // 004F160C call [0x00922540]
    c.esp = c.esp + 0x4u;  // 004F1612 add esp, 0x04
    Push(c, 0x7FFFF0u);  // 004F1615 push 0x7FFFF0
    c.ecx = c.esp + 0xCu;  // 004F161A lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004F1623);  // 004F161E call 0x0011EB50
    Push(c, 0x0u);  // 004F1623 push 0x00
    Push(c, 0x0u);  // 004F1625 push 0x00
    Push(c, 0x0u);  // 004F1627 push 0x00
    c.ecx = c.esp + 0x14u;  // 004F1629 lea ecx, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 004F162D push 0xD786B4C
    Push(c, c.ecx);  // 004F1632 push ecx
    W32(c.esp + 0x2Cu, 0x1u);  // 004F1633 mov dword ptr [esp+0x2C], 0x01
    CallAt(c, R32(0x9221C4u), 0x004F1641);  // 004F163B call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004F1641 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 004F1644 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 004F1648 mov esi, eax
    W32(c.esp + 0x18u, c.edi);  // 004F164A mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x004F1653);  // 004F164E call 0x0011D640
    Push(c, c.esi);  // 004F1653 push esi
    CallAt(c, R32(0x922540u), 0x004F165A);  // 004F1654 call [0x00922540]
    c.esp = c.esp + 0x4u;  // 004F165A add esp, 0x04
    Push(c, 0x7FFFE0u);  // 004F165D push 0x7FFFE0
    c.ecx = c.esp + 0xCu;  // 004F1662 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004F166B);  // 004F1666 call 0x0011EB50
    Push(c, 0x0u);  // 004F166B push 0x00
    Push(c, 0x0u);  // 004F166D push 0x00
    Push(c, 0x0u);  // 004F166F push 0x00
    c.edx = c.esp + 0x14u;  // 004F1671 lea edx, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 004F1675 push 0xD786B4C
    Push(c, c.edx);  // 004F167A push edx
    W32(c.esp + 0x2Cu, 0x2u);  // 004F167B mov dword ptr [esp+0x2C], 0x02
    CallAt(c, R32(0x9221C4u), 0x004F1689);  // 004F1683 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004F1689 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 004F168C lea ecx, [esp+0x08]
    c.esi = c.eax;  // 004F1690 mov esi, eax
    W32(c.esp + 0x18u, c.edi);  // 004F1692 mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x004F169B);  // 004F1696 call 0x0011D640
    Push(c, c.esi);  // 004F169B push esi
    CallAt(c, R32(0x922540u), 0x004F16A2);  // 004F169C call [0x00922540]
    c.esp = c.esp + 0x4u;  // 004F16A2 add esp, 0x04
    Push(c, 0x7FFFD0u);  // 004F16A5 push 0x7FFFD0
    c.ecx = c.esp + 0x10u;  // 004F16AA lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x004F16B3);  // 004F16AE call 0x0011EB50
    Push(c, 0x0u);  // 004F16B3 push 0x00
    Push(c, 0x0u);  // 004F16B5 push 0x00
    Push(c, 0x0u);  // 004F16B7 push 0x00
    c.eax = c.esp + 0x18u;  // 004F16B9 lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 004F16BD push 0xD786B4C
    Push(c, c.eax);  // 004F16C2 push eax
    W32(c.esp + 0x2Cu, 0x3u);  // 004F16C3 mov dword ptr [esp+0x2C], 0x03
    CallAt(c, R32(0x9221C4u), 0x004F16D1);  // 004F16CB call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004F16D1 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 004F16D4 lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 004F16D8 mov esi, eax
    W32(c.esp + 0x18u, c.edi);  // 004F16DA mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x004F16E3);  // 004F16DE call 0x0011D640
    Push(c, c.esi);  // 004F16E3 push esi
    CallAt(c, R32(0x922540u), 0x004F16EA);  // 004F16E4 call [0x00922540]
    c.ecx = R32(c.esp + 0x14u);  // 004F16EA mov ecx, [esp+0x14]
    c.esp = c.esp + 0x4u;  // 004F16EE add esp, 0x04
    c.edi = Pop(c);  // 004F16F1 pop edi
    c.esi = Pop(c);  // 004F16F2 pop esi
    W32(c.fs_base, c.ecx);  // 004F16F3 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 004F16FA add esp, 0x14
    return Ret(c);  // 004F16FD ret
}

// BroLvl_kasspass_E7DenleyCover (004F20C0): the node e7_denley_cover found (0x9221CC) and passed to 0x922DF4 and 0x922688; the texts targetname, e7_denley_cover; calls ScriptString_FromText, ScriptString_Release; the script interface's 0x9221CC, 0x922DF4, 0x922688; an SEH frame
void BroLvl_kasspass_E7DenleyCover(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 004F20C0 push 0xFFFFFFFF
    Push(c, 0x346402u);  // 004F20C2 push 0x346402
    c.eax = R32(c.fs_base);  // 004F20C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004F20CD push eax
    W32(c.fs_base, c.esp);  // 004F20CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 004F20D5 sub esp, 0x0C
    Push(c, 0x82DDA8u);  // 004F20D8 push 0x82DDA8
    c.ecx = c.esp + 0x8u;  // 004F20DD lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x004F20E6);  // 004F20E1 call 0x0011EB50
    Push(c, 0x800058u);  // 004F20E6 push 0x800058
    c.ecx = c.esp + 0x4u;  // 004F20EB lea ecx, [esp+0x04]
    W32(c.esp + 0x18u, 0x0u);  // 004F20EF mov dword ptr [esp+0x18], 0x00
    CallAt(c, 0x0011EB50, 0x004F20FC);  // 004F20F7 call 0x0011EB50
    Push(c, 0x0u);  // 004F20FC push 0x00
    Push(c, 0x0u);  // 004F20FE push 0x00
    c.eax = c.esp + 0xCu;  // 004F2100 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 004F2104 push eax
    c.ecx = c.esp + 0xCu;  // 004F2105 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 004F2109 push ecx
    W8(c.esp + 0x24u, uint8_t(0x1u));  // 004F210A mov byte ptr [esp+0x24], 0x01
    CallAt(c, R32(0x9221CCu), 0x004F2115);  // 004F210F call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 004F2115 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x8u, c.eax);  // 004F211B mov [esp+0x08], eax
    if (ua == ub) {  // 004F211F jnz 0x004F2129
        W32(c.esp + 0x8u, 0x0u);  // 004F2121 mov dword ptr [esp+0x08], 0x00
    }
    c.ecx = c.esp;  // 004F2129 lea ecx, [esp]
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 004F212C mov byte ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D640, 0x004F2136);  // 004F2131 call 0x0011D640
    c.ecx = c.esp + 0x4u;  // 004F2136 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 004F213A mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004F2147);  // 004F2142 call 0x0011D640
    c.edx = R32(0x921DBCu);  // 004F2147 mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x974u);  // 004F214D mov eax, [edx+0x974]
    Push(c, 0x3F800000u);  // 004F2153 push 0x3F800000
    Push(c, c.eax);  // 004F2158 push eax
    CallAt(c, R32(0x922DF4u), 0x004F215F);  // 004F2159 call [0x00922DF4]
    c.edx = R32(0x921DBCu);  // 004F215F mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x974u);  // 004F2165 mov eax, [edx+0x974]
    c.ecx = c.esp + 0x10u;  // 004F216B lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004F216F push ecx
    Push(c, c.eax);  // 004F2170 push eax
    CallAt(c, R32(0x922688u), 0x004F2177);  // 004F2171 call [0x00922688]
    c.ecx = R32(c.esp + 0x1Cu);  // 004F2177 mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 004F217B mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 004F2182 add esp, 0x28
    return Ret(c);  // 004F2185 ret
}

// BroLvl_kasspass_VehicleExplode (004F2370): the fx vehicle_explode played (0x9221DC) and 0x9228B0; the texts vehicle_explode; calls ScriptString_FromText, ScriptString_Release; the script interface's 0x9221DC, 0x9228B0; an SEH frame
void BroLvl_kasspass_VehicleExplode(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004F2370 push 0xFFFFFFFF
    Push(c, 0x34642Eu);  // 004F2372 push 0x34642E
    c.eax = R32(c.fs_base);  // 004F2377 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004F237D push eax
    W32(c.fs_base, c.esp);  // 004F237E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004F2385 push ecx
    Push(c, c.esi);  // 004F2386 push esi
    Push(c, 0x7F4E40u);  // 004F2387 push 0x7F4E40
    c.ecx = c.esp + 0x8u;  // 004F238C lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x004F2395);  // 004F2390 call 0x0011EB50
    c.esi = R32(c.esp + 0x18u);  // 004F2395 mov esi, [esp+0x18]
    Push(c, 0x0u);  // 004F2399 push 0x00
    Push(c, 0x0u);  // 004F239B push 0x00
    Push(c, 0x0u);  // 004F239D push 0x00
    c.eax = c.esp + 0x10u;  // 004F239F lea eax, [esp+0x10]
    Push(c, c.eax);  // 004F23A3 push eax
    Push(c, c.esi);  // 004F23A4 push esi
    W32(c.esp + 0x24u, 0x0u);  // 004F23A5 mov dword ptr [esp+0x24], 0x00
    CallAt(c, R32(0x9221DCu), 0x004F23B3);  // 004F23AD call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 004F23B3 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 004F23B6 lea ecx, [esp+0x04]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 004F23BA mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004F23C7);  // 004F23C2 call 0x0011D640
    Push(c, c.esi);  // 004F23C7 push esi
    CallAt(c, R32(0x9228B0u), 0x004F23CE);  // 004F23C8 call [0x009228B0]
    c.ecx = R32(c.esp + 0xCu);  // 004F23CE mov ecx, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 004F23D2 add esp, 0x04
    c.esi = Pop(c);  // 004F23D5 pop esi
    W32(c.fs_base, c.ecx);  // 004F23D6 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 004F23DD add esp, 0x10
    return Ret(c);  // 004F23E0 ret
}

// BroLvl_kasspass_NotifyByNameHash (004F25B0): a piece of FUN_004f2540 (+0x70); the entity's name hashed and 0x9221A4 called with it; calls ScrHandle_GetString2C28, Scr_HashScriptString, ScriptString_Release; the script interface's 0x9221A4; an SEH frame
void BroLvl_kasspass_NotifyByNameHash(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 004F25B0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 004F25B6 push 0xFFFFFFFF
    Push(c, 0x346452u);  // 004F25B8 push 0x346452
    Push(c, c.eax);  // 004F25BD push eax
    c.eax = R32(0x921DBCu);  // 004F25BE mov eax, [0x00921DBC]
    W32(c.fs_base, c.esp);  // 004F25C3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 004F25CA sub esp, 0x08
    ua = c.eax;
    Push(c, c.esi);  // 004F25CF push esi
    if (ua != 0) {  // 004F25D0 jz 0x004F25D7
        c.esi = c.eax + 0x4u;  // 004F25D2 lea esi, [eax+0x04]
        goto loc_004F25D9;  // 004F25D5 jmp 0x004F25D9
    }
    c.esi = 0u;  // 004F25D7 xor esi, esi
loc_004F25D9:
    c.eax = c.esp + 0x4u;  // 004F25D9 lea eax, [esp+0x04]
    Push(c, c.eax);  // 004F25DD push eax
    c.ecx = c.esp + 0x20u;  // 004F25DE lea ecx, [esp+0x20]
    CallAt(c, 0x0011A0D0, 0x004F25E7);  // 004F25E2 call 0x0011A0D0
    Push(c, c.eax);  // 004F25E7 push eax
    c.ecx = c.esp + 0xCu;  // 004F25E8 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 004F25EC push ecx
    W32(c.esp + 0x1Cu, 0x0u);  // 004F25ED mov dword ptr [esp+0x1C], 0x00
    CallAt(c, 0x0011D8B0, 0x004F25FA);  // 004F25F5 call 0x0011D8B0
    c.eax = R32(c.eax);  // 004F25FA mov eax, [eax]
    c.ecx = R32(c.esi);  // 004F25FC mov ecx, [esi]
    Push(c, c.eax);  // 004F25FE push eax
    Push(c, c.ecx);  // 004F25FF push ecx
    CallAt(c, R32(0x9221A4u), 0x004F2606);  // 004F2600 call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 004F2606 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 004F2609 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 004F260D mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004F261A);  // 004F2615 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 004F261A mov ecx, [esp+0x0C]
    c.esi = Pop(c);  // 004F261E pop esi
    W32(c.fs_base, c.ecx);  // 004F261F mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 004F2626 add esp, 0x14
    return Ret(c);  // 004F2629 ret
}

// BroLvl_kasspass_CallSlot922414 (004F2C10): a string made and 0x922414 called with it; calls ScriptString_FromRep, ScriptString_Release; the script interface's 0x922414; an SEH frame
void BroLvl_kasspass_CallSlot922414(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004F2C10 push 0xFFFFFFFF
    Push(c, 0x346490u);  // 004F2C12 push 0x346490
    c.eax = R32(c.fs_base);  // 004F2C17 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004F2C1D push eax
    W32(c.fs_base, c.esp);  // 004F2C1E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x30u;  // 004F2C25 sub esp, 0x30
    LoadSS(c, 0, R32(c.esp + 0x4Cu));  // 004F2C28 movss xmm0, dword ptr [esp+0x4C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EEACu));  // 004F2C2E addss xmm0, [0x0083EEAC]
    LoadSS(c, 1, R32(c.esp + 0x44u));  // 004F2C36 movss xmm1, dword ptr [esp+0x44]
    LoadSS(c, 2, R32(c.esp + 0x48u));  // 004F2C3C movss xmm2, dword ptr [esp+0x48]
    Push(c, c.esi);  // 004F2C42 push esi
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 004F2C43 movss [esp+0x50], xmm0
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EBECu);  // 004F2C49 subss xmm0, [0x0083EBEC]
    Push(c, c.edi);  // 004F2C51 push edi
    c.esi = 0u;  // 004F2C52 xor esi, esi
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 004F2C54 movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 004F2C5A movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.esi);  // 004F2C62 push esi
    c.ecx = c.esp + 0x38u;  // 004F2C63 lea ecx, [esp+0x38]
    W32(c.esp + 0x50u, c.xmm[1].u[0]);  // 004F2C67 movss [esp+0x50], xmm1
    W32(c.esp + 0x54u, c.xmm[2].u[0]);  // 004F2C6D movss [esp+0x54], xmm2
    W32(c.esp + 0xCu, c.xmm[1].u[0]);  // 004F2C73 movss [esp+0x0C], xmm1
    W32(c.esp + 0x10u, c.xmm[2].u[0]);  // 004F2C79 movss [esp+0x10], xmm2
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 004F2C7F movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 004F2C85 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 004F2C8B movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.esi);  // 004F2C91 mov [esp+0x28], esi
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 004F2C95 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 004F2C9B movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 004F2CA1 movss [esp+0x34], xmm0
    CallAt(c, 0x0011D5D0, 0x004F2CAC);  // 004F2CA7 call 0x0011D5D0
    c.eax = R32(0x922E84u);  // 004F2CAC mov eax, [0x00922E84]
    Push(c, c.eax);  // 004F2CB1 push eax
    Push(c, c.esi);  // 004F2CB2 push esi
    c.ecx = c.esp + 0x10u;  // 004F2CB3 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004F2CB7 push ecx
    c.edx = c.esp + 0x58u;  // 004F2CB8 lea edx, [esp+0x58]
    Push(c, c.edx);  // 004F2CBC push edx
    c.eax = c.esp + 0x24u;  // 004F2CBD lea eax, [esp+0x24]
    Push(c, c.eax);  // 004F2CC1 push eax
    W32(c.esp + 0x54u, c.esi);  // 004F2CC2 mov [esp+0x54], esi
    CallAt(c, R32(0x922414u), 0x004F2CCC);  // 004F2CC6 call [0x00922414]
    c.eax = R32(c.esp + 0x2Cu);  // 004F2CCC mov eax, [esp+0x2C]
    c.esi = R32(c.esp + 0x5Cu);  // 004F2CD0 mov esi, [esp+0x5C]
    c.ecx = R32(c.esp + 0x30u);  // 004F2CD4 mov ecx, [esp+0x30]
    c.edx = R32(c.esp + 0x34u);  // 004F2CD8 mov edx, [esp+0x34]
    c.edi = c.esi;  // 004F2CDC mov edi, esi
    W32(c.edi, c.eax);  // 004F2CDE mov [edi], eax
    W32(c.edi + 0x4u, c.ecx);  // 004F2CE0 mov [edi+0x04], ecx
    W32(c.esp + 0x64u, c.ecx);  // 004F2CE3 mov [esp+0x64], ecx
    c.esp = c.esp + 0x14u;  // 004F2CE7 add esp, 0x14
    c.ecx = c.esp + 0x34u;  // 004F2CEA lea ecx, [esp+0x34]
    W32(c.esp + 0x4Cu, c.eax);  // 004F2CEE mov [esp+0x4C], eax
    W32(c.esp + 0x54u, c.edx);  // 004F2CF2 mov [esp+0x54], edx
    W32(c.edi + 0x8u, c.edx);  // 004F2CF6 mov [edi+0x08], edx
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 004F2CF9 mov dword ptr [esp+0x40], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004F2D06);  // 004F2D01 call 0x0011D640
    c.ecx = R32(c.esp + 0x38u);  // 004F2D06 mov ecx, [esp+0x38]
    c.edi = Pop(c);  // 004F2D0A pop edi
    c.eax = c.esi;  // 004F2D0B mov eax, esi
    c.esi = Pop(c);  // 004F2D0D pop esi
    W32(c.fs_base, c.ecx);  // 004F2D0E mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x3Cu;  // 004F2D15 add esp, 0x3C
    return Ret(c);  // 004F2D18 ret
}

// ScrField_fire_sound_IsDefined_KASSPASS (004F31B0): calls ScrIface_Jump9E8, ScriptKeyTable_GetStringCopy, ScriptString_Release; the script interface's 0x922214
void ScrField_fire_sound_IsDefined_KASSPASS(X86Context& c) {
    Push(c, c.ecx);  // 004F31B0 push ecx
    Push(c, c.edi);  // 004F31B1 push edi
    c.edi = R32(c.esp + 0xCu);  // 004F31B2 mov edi, [esp+0x0C]
    Push(c, c.edi);  // 004F31B6 push edi
    CallAt(c, R32(0x922214u), 0x004F31BD);  // 004F31B7 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004F31BD add esp, 0x04
    if (c.eax != 0) {  // 004F31C2 jz 0x004F31D1
        Push(c, c.edi);  // 004F31C4 push edi
        CallAt(c, 0x0011DB20, 0x004F31CA);  // 004F31C5 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 004F31CA add esp, 0x04
        if (c.eax != 0) goto loc_004F31D9;  // 004F31CF jnz 0x004F31D9
    }
    W8(c.esi, uint8_t(0x0u));  // 004F31D1 mov byte ptr [esi], 0x00
    c.eax = c.esi;  // 004F31D4 mov eax, esi
    c.edi = Pop(c);  // 004F31D6 pop edi
    c.ecx = Pop(c);  // 004F31D7 pop ecx
    return Ret(c);  // 004F31D8 ret
loc_004F31D9:
    Push(c, 0xF90AF32Du);  // 004F31D9 push 0xF90AF32D
    c.ecx = c.esp + 0x8u;  // 004F31DE lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 004F31E2 push ecx
    c.ecx = c.eax;  // 004F31E3 mov ecx, eax
    CallAt(c, 0x0052BD10, 0x004F31EA);  // 004F31E5 call 0x0052BD10
    SetLow8(c.edx, (R32(c.eax) != 0x0u) ? 1u : 0u);  // 004F31ED setnz dl
    c.ecx = c.esp + 0x4u;  // 004F31F0 lea ecx, [esp+0x04]
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 004F31F4 mov byte ptr [esi], dl
    CallAt(c, 0x0011D640, 0x004F31FB);  // 004F31F6 call 0x0011D640
    c.eax = c.esi;  // 004F31FB mov eax, esi
    c.edi = Pop(c);  // 004F31FD pop edi
    c.ecx = Pop(c);  // 004F31FE pop ecx
    return Ret(c);  // 004F31FF ret
}

// BroLvl_kasspass_Call922414Loop (004F39E0): 0x922414 called in a loop while the entity is valid (0x922214); calls ScriptString_FromRep, ScriptString_Release; the script interface's 0x922414, 0x922214; a loop; an SEH frame
void BroLvl_kasspass_Call922414Loop(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004F39E0 push 0xFFFFFFFF
    Push(c, 0x3464BCu);  // 004F39E2 push 0x3464BC
    c.eax = R32(c.fs_base);  // 004F39E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004F39ED push eax
    W32(c.fs_base, c.esp);  // 004F39EE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x30u;  // 004F39F5 sub esp, 0x30
    LoadSS(c, 0, R32(0x922EB8u));  // 004F39F8 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.esi);  // 004F3A00 push esi
    Push(c, c.edi);  // 004F3A01 push edi
    Push(c, 0x0u);  // 004F3A02 push 0x00
    c.ecx = c.esp + 0x38u;  // 004F3A04 lea ecx, [esp+0x38]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 004F3A08 movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 004F3A0E movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 004F3A14 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, 0x0u);  // 004F3A1A mov dword ptr [esp+0x28], 0x00
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 004F3A22 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 004F3A28 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 004F3A2E movss [esp+0x34], xmm0
    CallAt(c, 0x0011D5D0, 0x004F3A39);  // 004F3A34 call 0x0011D5D0
    c.esi = R32(c.esp + 0x48u);  // 004F3A39 mov esi, [esp+0x48]
    c.edi = R32(c.esp + 0x58u);  // 004F3A3D mov edi, [esp+0x58]
    Push(c, c.esi);  // 004F3A41 push esi
    Push(c, 0x0u);  // 004F3A42 push 0x00
    Push(c, c.edi);  // 004F3A44 push edi
    c.eax = c.esp + 0x58u;  // 004F3A45 lea eax, [esp+0x58]
    Push(c, c.eax);  // 004F3A49 push eax
    c.ecx = c.esp + 0x24u;  // 004F3A4A lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 004F3A4E push ecx
    W32(c.esp + 0x54u, 0x0u);  // 004F3A4F mov dword ptr [esp+0x54], 0x00
    CallAt(c, R32(0x922414u), 0x004F3A5D);  // 004F3A57 call [0x00922414]
    c.edx = R32(c.esp + 0x38u);  // 004F3A5D mov edx, [esp+0x38]
    Push(c, c.edx);  // 004F3A61 push edx
    CallAt(c, R32(0x922214u), 0x004F3A68);  // 004F3A62 call [0x00922214]
    c.esp = c.esp + 0x18u;  // 004F3A68 add esp, 0x18
    if (c.eax == 0) goto loc_004F3AC8;  // 004F3A6D jz 0x004F3AC8
loc_004F3A70:
    if (R32(c.esp + 0x24u) != c.esi) goto loc_004F3AC8;  // 004F3A74 jnz 0x004F3AC8
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 004F3A76 movss xmm0, dword ptr [esp+0x20]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EB98u);  // 004F3A7C subss xmm0, [0x0083EB98]
    LoadSS(c, 1, R32(c.esp + 0x1Cu));  // 004F3A84 movss xmm1, dword ptr [esp+0x1C]
    LoadSS(c, 2, R32(c.esp + 0x18u));  // 004F3A8A movss xmm2, dword ptr [esp+0x18]
    Push(c, c.esi);  // 004F3A90 push esi
    Push(c, 0x0u);  // 004F3A91 push 0x00
    Push(c, c.edi);  // 004F3A93 push edi
    c.eax = c.esp + 0x14u;  // 004F3A94 lea eax, [esp+0x14]
    Push(c, c.eax);  // 004F3A98 push eax
    c.ecx = c.esp + 0x24u;  // 004F3A99 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 004F3A9D push ecx
    W32(c.esp + 0x1Cu, c.xmm[2].u[0]);  // 004F3A9E movss [esp+0x1C], xmm2
    W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 004F3AA4 movss [esp+0x20], xmm1
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 004F3AAA movss [esp+0x24], xmm0
    CallAt(c, R32(0x922414u), 0x004F3AB6);  // 004F3AB0 call [0x00922414]
    c.edx = R32(c.esp + 0x38u);  // 004F3AB6 mov edx, [esp+0x38]
    Push(c, c.edx);  // 004F3ABA push edx
    CallAt(c, R32(0x922214u), 0x004F3AC1);  // 004F3ABB call [0x00922214]
    c.esp = c.esp + 0x18u;  // 004F3AC1 add esp, 0x18
    if (c.eax != 0) goto loc_004F3A70;  // 004F3AC6 jnz 0x004F3A70
loc_004F3AC8:
    c.eax = R32(c.esp + 0x18u);  // 004F3AC8 mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 004F3ACC mov ecx, [esp+0x1C]
    c.edx = R32(c.esp + 0x20u);  // 004F3AD0 mov edx, [esp+0x20]
    W32(c.edi, c.eax);  // 004F3AD4 mov [edi], eax
    W32(c.edi + 0x4u, c.ecx);  // 004F3AD6 mov [edi+0x04], ecx
    c.ecx = c.esp + 0x34u;  // 004F3AD9 lea ecx, [esp+0x34]
    W32(c.edi + 0x8u, c.edx);  // 004F3ADD mov [edi+0x08], edx
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 004F3AE0 mov dword ptr [esp+0x40], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004F3AED);  // 004F3AE8 call 0x0011D640
    c.ecx = R32(c.esp + 0x38u);  // 004F3AED mov ecx, [esp+0x38]
    c.edi = Pop(c);  // 004F3AF1 pop edi
    c.esi = Pop(c);  // 004F3AF2 pop esi
    W32(c.fs_base, c.ecx);  // 004F3AF3 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x3Cu;  // 004F3AFA add esp, 0x3C
    return Ret(c);  // 004F3AFD ret
}

// BroLvl_kasspass_SpawnScriptOriginThread (004F4090): a script_origin spawned at the position (0x922B20, 0x9222F0), set up (0x9224FC, 0x92282C, 0x922830) and a thread started; the texts script_origin; calls ScriptString_FromText, ScriptString_Release; the script interface's 0x922B20, 0x9222F0, 0x9224FC, 0x92282C, 0x922830, 0x922928, 0x92216C; an SEH frame
void BroLvl_kasspass_SpawnScriptOriginThread(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004F4090 push 0xFFFFFFFF
    Push(c, 0x346512u);  // 004F4092 push 0x346512
    c.eax = R32(c.fs_base);  // 004F4097 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004F409D push eax
    W32(c.fs_base, c.esp);  // 004F409E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 004F40A5 sub esp, 0x1C
    Push(c, c.esi);  // 004F40A8 push esi
    Push(c, 0x83AB88u);  // 004F40A9 push 0x83AB88
    c.ecx = c.esp + 0x8u;  // 004F40AE lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x004F40B7);  // 004F40B2 call 0x0011EB50
    c.eax = R32(0x921DD0u);  // 004F40B7 mov eax, [0x00921DD0]
    Push(c, c.eax);  // 004F40BC push eax
    c.ecx = c.esp + 0x18u;  // 004F40BD lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 004F40C1 push ecx
    W32(c.esp + 0x30u, 0x0u);  // 004F40C2 mov dword ptr [esp+0x30], 0x00
    CallAt(c, R32(0x922B20u), 0x004F40D0);  // 004F40CA call [0x00922B20]
    c.edx = R32(c.eax);  // 004F40D0 mov edx, [eax]
    W32(c.esp + 0x10u, c.edx);  // 004F40D2 mov [esp+0x10], edx
    c.ecx = R32(c.eax + 0x4u);  // 004F40D6 mov ecx, [eax+0x04]
    W32(c.esp + 0x14u, c.ecx);  // 004F40D9 mov [esp+0x14], ecx
    c.edx = R32(c.eax + 0x8u);  // 004F40DD mov edx, [eax+0x08]
    Push(c, 0x0u);  // 004F40E0 push 0x00
    c.eax = c.esp + 0x14u;  // 004F40E2 lea eax, [esp+0x14]
    Push(c, c.eax);  // 004F40E6 push eax
    c.ecx = c.esp + 0x14u;  // 004F40E7 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 004F40EB push ecx
    W32(c.esp + 0x24u, c.edx);  // 004F40EC mov [esp+0x24], edx
    CallAt(c, R32(0x9222F0u), 0x004F40F6);  // 004F40F0 call [0x009222F0]
    c.edx = R32(0x921DBCu);  // 004F40F6 mov edx, [0x00921DBC]
    c.esp = c.esp + 0x14u;  // 004F40FC add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 004F40FF lea ecx, [esp+0x04]
    W32(c.edx + 0x9C4u, c.eax);  // 004F4103 mov [edx+0x9C4], eax
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 004F4109 mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004F4116);  // 004F4111 call 0x0011D640
    c.eax = R32(0x921DBCu);  // 004F4116 mov eax, [0x00921DBC]
    c.ecx = R32(c.eax + 0x9C4u);  // 004F411B mov ecx, [eax+0x9C4]
    c.edx = R32(0x921DD0u);  // 004F4121 mov edx, [0x00921DD0]
    Push(c, c.ecx);  // 004F4127 push ecx
    Push(c, c.edx);  // 004F4128 push edx
    CallAt(c, R32(0x9224FCu), 0x004F412F);  // 004F4129 call [0x009224FC]
    c.eax = R32(0x921DD0u);  // 004F412F mov eax, [0x00921DD0]
    Push(c, 0x0u);  // 004F4134 push 0x00
    Push(c, c.eax);  // 004F4136 push eax
    CallAt(c, R32(0x92282Cu), 0x004F413D);  // 004F4137 call [0x0092282C]
    c.ecx = R32(0x921DD0u);  // 004F413D mov ecx, [0x00921DD0]
    Push(c, 0x0u);  // 004F4143 push 0x00
    Push(c, c.ecx);  // 004F4145 push ecx
    CallAt(c, R32(0x922830u), 0x004F414C);  // 004F4146 call [0x00922830]
    c.eax = R32(0x921DBCu);  // 004F414C mov eax, [0x00921DBC]
    c.esp = c.esp + 0x18u;  // 004F4151 add esp, 0x18
    if (c.eax != 0) {  // 004F4156 jz 0x004F415D
        c.eax = c.eax + 0x4u;  // 004F4158 add eax, 0x04
        goto loc_004F415F;  // 004F415B jmp 0x004F415F
    }
    c.eax = 0u;  // 004F415D xor eax, eax
loc_004F415F:
    c.esi = R32(c.eax);  // 004F415F mov esi, [eax]
    Push(c, 0x14u);  // 004F4161 push 0x14
    CallAt(c, R32(0x922928u), 0x004F4169);  // 004F4163 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004F4169 add esp, 0x04
    if (c.eax != 0) {  // 004F416E jz 0x004F418D
        c.edx = R32(c.esp + 0x34u);  // 004F4170 mov edx, [esp+0x34]
        W32(c.eax, 0x7F4BE4u);  // 004F4174 mov dword ptr [eax], 0x7F4BE4
        W32(c.eax + 0x4u, 0x148CE0u);  // 004F417A mov dword ptr [eax+0x04], 0x148CE0
        W32(c.eax + 0x8u, c.esi);  // 004F4181 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edx);  // 004F4184 mov [eax+0x0C], edx
        W8(c.eax + 0x10u, uint8_t(0x1u));  // 004F4187 mov byte ptr [eax+0x10], 0x01
        goto loc_004F418F;  // 004F418B jmp 0x004F418F
    }
    c.eax = 0u;  // 004F418D xor eax, eax
loc_004F418F:
    Push(c, 0x0u);  // 004F418F push 0x00
    Push(c, c.eax);  // 004F4191 push eax
    Push(c, c.esi);  // 004F4192 push esi
    Push(c, 0x0u);  // 004F4193 push 0x00
    Push(c, 0x0u);  // 004F4195 push 0x00
    Push(c, 0x0u);  // 004F4197 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004F419F);  // 004F4199 call [0x0092216C]
    c.ecx = R32(c.esp + 0x38u);  // 004F419F mov ecx, [esp+0x38]
    c.esp = c.esp + 0x18u;  // 004F41A3 add esp, 0x18
    W32(c.fs_base, c.ecx);  // 004F41A6 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004F41AD pop esi
    c.esp = c.esp + 0x28u;  // 004F41AE add esp, 0x28
    return Ret(c);  // 004F41B1 ret
}

// BroLvl_kasspass_E3BigBattleSpawners (004F5170): a piece of FUN_004f5090 (+0xE0); ends on end_e3_big_battle; a thread on e3_bigbattle_spawners; the texts end_e3_big_battle, e3_bigbattle_spawners; calls Scr_EndOnString, ScriptString_FromText, Scr_StartThread_ent_str_PROLOGUE, ScriptString_Release; an SEH frame
void BroLvl_kasspass_E3BigBattleSpawners(X86Context& c) {
    c.eax = R32(c.fs_base);  // 004F5170 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 004F5176 push 0xFFFFFFFF
    Push(c, 0x3465E0u);  // 004F5178 push 0x3465E0
    Push(c, c.eax);  // 004F517D push eax
    c.eax = R32(0x921DBCu);  // 004F517E mov eax, [0x00921DBC]
    W32(c.fs_base, c.esp);  // 004F5183 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 004F518A sub esp, 0x08
    if (c.eax != 0) {  // 004F518F jz 0x004F5196
        c.ecx = c.eax + 0x4u;  // 004F5191 lea ecx, [eax+0x04]
        goto loc_004F5198;  // 004F5194 jmp 0x004F5198
    }
    c.ecx = 0u;  // 004F5196 xor ecx, ecx
loc_004F5198:
    Push(c, 0x8001A0u);  // 004F5198 push 0x8001A0
    Push(c, c.ecx);  // 004F519D push ecx
    c.ecx = R32(c.ecx);  // 004F519E mov ecx, [ecx]
    c.eax = c.esp;  // 004F51A0 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 004F51A2 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 004F51A6 mov [eax], ecx
    CallAt(c, 0x0011D930, 0x004F51AD);  // 004F51A8 call 0x0011D930
    c.esp = c.esp + 0x8u;  // 004F51AD add esp, 0x08
    Push(c, 0x8001B4u);  // 004F51B0 push 0x8001B4
    c.ecx = c.esp + 0x4u;  // 004F51B5 lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x004F51BE);  // 004F51B9 call 0x0011EB50
    c.edx = R32(c.esp + 0x18u);  // 004F51BE mov edx, [esp+0x18]
    Push(c, c.eax);  // 004F51C2 push eax
    Push(c, c.ecx);  // 004F51C3 push ecx
    c.eax = c.esp;  // 004F51C4 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 004F51C6 mov [esp+0x0C], esp
    Push(c, 0x1592D0u);  // 004F51CA push 0x1592D0
    Push(c, 0x0u);  // 004F51CF push 0x00
    Push(c, 0x0u);  // 004F51D1 push 0x00
    Push(c, 0x0u);  // 004F51D3 push 0x00
    Push(c, 0x0u);  // 004F51D5 push 0x00
    W32(c.esp + 0x2Cu, 0x0u);  // 004F51D7 mov dword ptr [esp+0x2C], 0x00
    W32(c.eax, c.edx);  // 004F51DF mov [eax], edx
    CallAt(c, 0x0045A7C0, 0x004F51E6);  // 004F51E1 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 004F51E6 add esp, 0x1C
    c.ecx = c.esp;  // 004F51E9 lea ecx, [esp]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 004F51EC mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004F51F9);  // 004F51F4 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 004F51F9 mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 004F51FD mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 004F5204 add esp, 0x14
    return Ret(c);  // 004F5207 ret
}

// BroLvl_kasspass_TigerBattlePals (004F5380): the tiger_battle_pals respawner thread started; the texts tiger_battle_pals; calls BroScr_SpawnerGroupParams_Init, ScriptString_FromText, Scr_StartThread_ent_str_RespawnerAttributes_KASSPASS, ScriptString_Release, FUN_0052b970; the script interface's 0x922E0C; an SEH frame
void BroLvl_kasspass_TigerBattlePals(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004F5380 push 0xFFFFFFFF
    Push(c, 0x346600u);  // 004F5382 push 0x346600
    c.eax = R32(c.fs_base);  // 004F5387 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004F538D push eax
    W32(c.fs_base, c.esp);  // 004F538E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xE8u;  // 004F5395 sub esp, 0xE8
    c.ecx = c.esp + 0x8u;  // 004F539B lea ecx, [esp+0x08]
    CallAt(c, 0x0011BAC0, 0x004F53A4);  // 004F539F call 0x0011BAC0
    LoadSS(c, 0, R32(0x83EBF8u));  // 004F53A4 movss xmm0, dword ptr [0x0083EBF8]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 004F53AC movss [esp+0x08], xmm0
    LoadSS(c, 0, R32(0x83F0DCu));  // 004F53B2 movss xmm0, dword ptr [0x0083F0DC]
    Push(c, 0x800258u);  // 004F53BA push 0x800258
    c.ecx = c.esp + 0x4u;  // 004F53BF lea ecx, [esp+0x04]
    W32(c.esp + 0xF4u, 0x0u);  // 004F53C3 mov dword ptr [esp+0xF4], 0x00
    W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 004F53CE movss [esp+0x80], xmm0
    CallAt(c, 0x0011EB50, 0x004F53DC);  // 004F53D7 call 0x0011EB50
    c.edx = R32(c.esp + 0xF8u);  // 004F53DC mov edx, [esp+0xF8]
    c.ecx = c.esp + 0x8u;  // 004F53E3 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 004F53E7 push ecx
    Push(c, c.eax);  // 004F53E8 push eax
    Push(c, c.ecx);  // 004F53E9 push ecx
    c.eax = c.esp;  // 004F53EA mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 004F53EC mov [esp+0x10], esp
    Push(c, 0x1596A0u);  // 004F53F0 push 0x1596A0
    Push(c, 0x0u);  // 004F53F5 push 0x00
    Push(c, 0x0u);  // 004F53F7 push 0x00
    Push(c, 0x0u);  // 004F53F9 push 0x00
    Push(c, 0x0u);  // 004F53FB push 0x00
    W8(c.esp + 0x110u, uint8_t(0x1u));  // 004F53FD mov byte ptr [esp+0x110], 0x01
    W32(c.eax, c.edx);  // 004F5405 mov [eax], edx
    CallAt(c, 0x0052CAD0, 0x004F540C);  // 004F5407 call 0x0052CAD0
    c.esp = c.esp + 0x20u;  // 004F540C add esp, 0x20
    c.ecx = c.esp;  // 004F540F lea ecx, [esp]
    W8(c.esp + 0xF0u, uint8_t(0x0u));  // 004F5412 mov byte ptr [esp+0xF0], 0x00
    CallAt(c, 0x0011D640, 0x004F541F);  // 004F541A call 0x0011D640
    c.eax = R32(0x921DD0u);  // 004F541F mov eax, [0x00921DD0]
    Push(c, 0x0u);  // 004F5424 push 0x00
    Push(c, c.eax);  // 004F5426 push eax
    CallAt(c, R32(0x922E0Cu), 0x004F542D);  // 004F5427 call [0x00922E0C]
    c.esp = c.esp + 0x8u;  // 004F542D add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 004F5430 lea ecx, [esp+0x08]
    W32(c.esp + 0xF0u, 0xFFFFFFFFu);  // 004F5434 mov dword ptr [esp+0xF0], 0xFFFFFFFF
    CallAt(c, 0x0052B970, 0x004F5444);  // 004F543F call 0x0052B970
    c.ecx = R32(c.esp + 0xE8u);  // 004F5444 mov ecx, [esp+0xE8]
    W32(c.fs_base, c.ecx);  // 004F544B mov fs:[0x00000000], ecx
    c.esp = c.esp + 0xF4u;  // 004F5452 add esp, 0xF4
    return Ret(c);  // 004F5458 ret
}

// BroLvl_kasspass_E3TigerBattleSpawners (004F5460): the e3_foxhole_guard_crap and e3_tigerbattle_spawners respawner threads started; the texts e3_foxhole_guard_crap, e3_tigerbattle_spawners; calls ScriptString_FromText, ScriptString_Release, BroScr_SpawnerGroupParams_Init, Scr_StartThread_ent_str_RespawnerAttributes_KASSPASS, FUN_0052b970; the script interface's 0x9221C4, 0x922570; an SEH frame
void BroLvl_kasspass_E3TigerBattleSpawners(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004F5460 push 0xFFFFFFFF
    Push(c, 0x34662Bu);  // 004F5462 push 0x34662B
    c.eax = R32(c.fs_base);  // 004F5467 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004F546D push eax
    W32(c.fs_base, c.esp);  // 004F546E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xE8u;  // 004F5475 sub esp, 0xE8
    Push(c, c.esi);  // 004F547B push esi
    Push(c, 0x800284u);  // 004F547C push 0x800284
    c.ecx = c.esp + 0x8u;  // 004F5481 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x004F548A);  // 004F5485 call 0x0011EB50
    Push(c, 0x0u);  // 004F548A push 0x00
    Push(c, 0x0u);  // 004F548C push 0x00
    Push(c, 0x0u);  // 004F548E push 0x00
    c.eax = c.esp + 0x10u;  // 004F5490 lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 004F5494 push 0xD786B4C
    Push(c, c.eax);  // 004F5499 push eax
    W32(c.esp + 0x108u, 0x0u);  // 004F549A mov dword ptr [esp+0x108], 0x00
    CallAt(c, R32(0x9221C4u), 0x004F54AB);  // 004F54A5 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004F54AB add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 004F54AE lea ecx, [esp+0x04]
    c.esi = c.eax;  // 004F54B2 mov esi, eax
    W32(c.esp + 0xF4u, 0xFFFFFFFFu);  // 004F54B4 mov dword ptr [esp+0xF4], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004F54C4);  // 004F54BF call 0x0011D640
    Push(c, c.esi);  // 004F54C4 push esi
    CallAt(c, R32(0x922570u), 0x004F54CB);  // 004F54C5 call [0x00922570]
    c.esp = c.esp + 0x4u;  // 004F54CB add esp, 0x04
    c.ecx = c.esp + 0xCu;  // 004F54CE lea ecx, [esp+0x0C]
    CallAt(c, 0x0011BAC0, 0x004F54D7);  // 004F54D2 call 0x0011BAC0
    LoadSS(c, 0, R32(0x83EB20u));  // 004F54D7 movss xmm0, dword ptr [0x0083EB20]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 004F54DF movss [esp+0x0C], xmm0
    LoadSS(c, 0, R32(0x83F0DCu));  // 004F54E5 movss xmm0, dword ptr [0x0083F0DC]
    Push(c, 0x80026Cu);  // 004F54ED push 0x80026C
    c.ecx = c.esp + 0xCu;  // 004F54F2 lea ecx, [esp+0x0C]
    W32(c.esp + 0xF8u, 0x1u);  // 004F54F6 mov dword ptr [esp+0xF8], 0x01
    W32(c.esp + 0x84u, c.xmm[0].u[0]);  // 004F5501 movss [esp+0x84], xmm0
    W32(c.esp + 0xE0u, 0x7Du);  // 004F550A mov dword ptr [esp+0xE0], 0x7D
    CallAt(c, 0x0011EB50, 0x004F551A);  // 004F5515 call 0x0011EB50
    c.edx = R32(c.esp + 0xFCu);  // 004F551A mov edx, [esp+0xFC]
    c.ecx = c.esp + 0xCu;  // 004F5521 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 004F5525 push ecx
    Push(c, c.eax);  // 004F5526 push eax
    Push(c, c.ecx);  // 004F5527 push ecx
    c.eax = c.esp;  // 004F5528 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 004F552A mov [esp+0x10], esp
    Push(c, 0x1596A0u);  // 004F552E push 0x1596A0
    Push(c, 0x0u);  // 004F5533 push 0x00
    Push(c, 0x0u);  // 004F5535 push 0x00
    Push(c, 0x0u);  // 004F5537 push 0x00
    Push(c, 0x0u);  // 004F5539 push 0x00
    W8(c.esp + 0x114u, uint8_t(0x2u));  // 004F553B mov byte ptr [esp+0x114], 0x02
    W32(c.eax, c.edx);  // 004F5543 mov [eax], edx
    CallAt(c, 0x0052CAD0, 0x004F554A);  // 004F5545 call 0x0052CAD0
    c.esp = c.esp + 0x20u;  // 004F554A add esp, 0x20
    c.ecx = c.esp + 0x8u;  // 004F554D lea ecx, [esp+0x08]
    W8(c.esp + 0xF4u, uint8_t(0x1u));  // 004F5551 mov byte ptr [esp+0xF4], 0x01
    CallAt(c, 0x0011D640, 0x004F555E);  // 004F5559 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 004F555E lea ecx, [esp+0x0C]
    W32(c.esp + 0xF4u, 0xFFFFFFFFu);  // 004F5562 mov dword ptr [esp+0xF4], 0xFFFFFFFF
    CallAt(c, 0x0052B970, 0x004F5572);  // 004F556D call 0x0052B970
    c.ecx = R32(c.esp + 0xECu);  // 004F5572 mov ecx, [esp+0xEC]
    W32(c.fs_base, c.ecx);  // 004F5579 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004F5580 pop esi
    c.esp = c.esp + 0xF4u;  // 004F5581 add esp, 0xF4
    return Ret(c);  // 004F5587 ret
}

// BroLvl_kasserine_pass_JeepSniped (004F6620): the texts dead_sniper, kasspass_jeep_sniped; calls ScriptString_FromText, BroScr_SpawnDrone, ScriptString_Release; the script interface's 0x922214, 0x922540, 0x922328, 0x922BA4, 0x9225F0, 0x9224E0, 0x9224C0; an SEH frame
void BroLvl_kasserine_pass_JeepSniped(X86Context& c) {
    c.eax = R32(c.fs_base);  // 004F6620 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 004F6626 push 0xFFFFFFFF
    Push(c, 0x34673Au);  // 004F6628 push 0x34673A
    Push(c, c.eax);  // 004F662D push eax
    W32(c.fs_base, c.esp);  // 004F662E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x30u;  // 004F6635 sub esp, 0x30
    Push(c, c.esi);  // 004F6638 push esi
    c.esi = R32(c.esp + 0x48u);  // 004F6639 mov esi, [esp+0x48]
    Push(c, c.esi);  // 004F663D push esi
    CallAt(c, R32(0x922214u), 0x004F6644);  // 004F663E call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004F6644 add esp, 0x04
    if (c.eax != 0) {  // 004F6649 jz 0x004F6655
        Push(c, c.esi);  // 004F664B push esi
        CallAt(c, R32(0x922540u), 0x004F6652);  // 004F664C call [0x00922540]
        c.esp = c.esp + 0x4u;  // 004F6652 add esp, 0x04
    }
    c.esi = R32(0x8C821Cu);  // 004F6655 mov esi, [0x008C821C]
    c.eax = c.esp + 0x28u;  // 004F665B lea eax, [esp+0x28]
    Push(c, 0x1FBF77CEu);  // 004F665F push 0x1FBF77CE
    Push(c, c.eax);  // 004F6664 push eax
    CallAt(c, R32(0x922328u), 0x004F666B);  // 004F6665 call [0x00922328]
    c.ecx = R32(c.eax);  // 004F666B mov ecx, [eax]
    W32(c.esp + 0x24u, c.ecx);  // 004F666D mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x4u);  // 004F6671 mov edx, [eax+0x04]
    W32(c.esp + 0x28u, c.edx);  // 004F6674 mov [esp+0x28], edx
    c.eax = R32(c.eax + 0x8u);  // 004F6678 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x30u;  // 004F667B lea ecx, [esp+0x30]
    Push(c, 0x2785A53u);  // 004F667F push 0x2785A53
    Push(c, c.ecx);  // 004F6684 push ecx
    W32(c.esp + 0x34u, c.eax);  // 004F6685 mov [esp+0x34], eax
    CallAt(c, R32(0x922328u), 0x004F668F);  // 004F6689 call [0x00922328]
    c.edx = R32(c.eax);  // 004F668F mov edx, [eax]
    W32(c.esp + 0x20u, c.edx);  // 004F6691 mov [esp+0x20], edx
    c.ecx = R32(c.eax + 0x4u);  // 004F6695 mov ecx, [eax+0x04]
    W32(c.esp + 0x24u, c.ecx);  // 004F6698 mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x8u);  // 004F669C mov edx, [eax+0x08]
    c.eax = R32(0x922EC0u);  // 004F669F mov eax, [0x00922EC0]
    c.esp = c.esp + 0x10u;  // 004F66A4 add esp, 0x10
    Push(c, c.eax);  // 004F66A7 push eax
    Push(c, c.ecx);  // 004F66A8 push ecx
    c.ecx = c.esp;  // 004F66A9 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 004F66AB mov [esp+0x14], esp
    Push(c, 0x800498u);  // 004F66AF push 0x800498
    W32(c.esp + 0x24u, c.edx);  // 004F66B4 mov [esp+0x24], edx
    CallAt(c, 0x0011EB50, 0x004F66BD);  // 004F66B8 call 0x0011EB50
    c.edx = R32(c.esp + 0x24u);  // 004F66BD mov edx, [esp+0x24]
    c.eax = R32(c.esp + 0x28u);  // 004F66C1 mov eax, [esp+0x28]
    c.esp = c.esp - 0xCu;  // 004F66C5 sub esp, 0x0C
    c.ecx = c.esp;  // 004F66C8 mov ecx, esp
    W32(c.ecx, c.edx);  // 004F66CA mov [ecx], edx
    c.edx = R32(c.esp + 0x38u);  // 004F66CC mov edx, [esp+0x38]
    W32(c.ecx + 0x4u, c.eax);  // 004F66D0 mov [ecx+0x04], eax
    c.eax = c.esp + 0x18u;  // 004F66D3 lea eax, [esp+0x18]
    Push(c, c.eax);  // 004F66D7 push eax
    W32(c.ecx + 0x8u, c.edx);  // 004F66D8 mov [ecx+0x08], edx
    CallAt(c, 0x00169810, 0x004F66E0);  // 004F66DB call 0x00169810
    c.edx = R32(c.esp + 0x28u);  // 004F66E0 mov edx, [esp+0x28]
    c.eax = R32(c.esp + 0x2Cu);  // 004F66E4 mov eax, [esp+0x2C]
    c.esp = c.esp + 0xCu;  // 004F66E8 add esp, 0x0C
    c.ecx = c.esp;  // 004F66EB mov ecx, esp
    W32(c.ecx, c.edx);  // 004F66ED mov [ecx], edx
    c.edx = R32(c.esp + 0x24u);  // 004F66EF mov edx, [esp+0x24]
    W32(c.ecx + 0x4u, c.eax);  // 004F66F3 mov [ecx+0x04], eax
    c.eax = R32(c.esp + 0x10u);  // 004F66F6 mov eax, [esp+0x10]
    Push(c, c.eax);  // 004F66FA push eax
    W32(c.ecx + 0x8u, c.edx);  // 004F66FB mov [ecx+0x08], edx
    CallAt(c, R32(0x922BA4u), 0x004F6704);  // 004F66FE call [0x00922BA4]
    c.esp = c.esp + 0x10u;  // 004F6704 add esp, 0x10
    Push(c, 0x7FFA88u);  // 004F6707 push 0x7FFA88
    c.ecx = c.esp + 0xCu;  // 004F670C lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004F6715);  // 004F6710 call 0x0011EB50
    c.edx = R32(c.esp + 0x4u);  // 004F6715 mov edx, [esp+0x04]
    c.ecx = c.esp + 0x8u;  // 004F6719 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 004F671D push ecx
    Push(c, c.edx);  // 004F671E push edx
    W32(c.esp + 0x44u, 0x0u);  // 004F671F mov dword ptr [esp+0x44], 0x00
    CallAt(c, R32(0x9225F0u), 0x004F672D);  // 004F6727 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 004F672D add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 004F6730 lea ecx, [esp+0x08]
    W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 004F6734 mov dword ptr [esp+0x3C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004F6741);  // 004F673C call 0x0011D640
    c.eax = R32(c.esp + 0x4u);  // 004F6741 mov eax, [esp+0x04]
    Push(c, c.eax);  // 004F6745 push eax
    CallAt(c, R32(0x9224E0u), 0x004F674C);  // 004F6746 call [0x009224E0]
    c.eax = R32(c.esp + 0x8u);  // 004F674C mov eax, [esp+0x08]
    Push(c, c.esi);  // 004F6750 push esi
    c.ecx = c.esp + 0x18u;  // 004F6751 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 004F6755 push ecx
    c.edx = c.esp + 0x28u;  // 004F6756 lea edx, [esp+0x28]
    Push(c, c.edx);  // 004F675A push edx
    Push(c, 0x54E3B2B6u);  // 004F675B push 0x54E3B2B6
    Push(c, c.eax);  // 004F6760 push eax
    CallAt(c, R32(0x9224C0u), 0x004F6767);  // 004F6761 call [0x009224C0]
    c.ecx = R32(c.esp + 0x4Cu);  // 004F6767 mov ecx, [esp+0x4C]
    c.esp = c.esp + 0x18u;  // 004F676B add esp, 0x18
    W32(c.fs_base, c.ecx);  // 004F676E mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004F6775 pop esi
    c.esp = c.esp + 0x3Cu;  // 004F6776 add esp, 0x3C
    return Ret(c);  // 004F6779 ret
}

// BroLvl_kasspass_DenleyLookItsHawkins (004F6880): the line KPA_E08L01_DEN_LookItsHaw started on a thread; the texts KPA_E08L01_DEN_LookItsHaw; calls ScriptString_FromText, Scr_StartThread_ent_str_f_KASSPASS, ScriptString_Release; an SEH frame
void BroLvl_kasspass_DenleyLookItsHawkins(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004F6880 push 0xFFFFFFFF
    Push(c, 0x34674Cu);  // 004F6882 push 0x34674C
    c.eax = R32(c.fs_base);  // 004F6887 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004F688D push eax
    W32(c.fs_base, c.esp);  // 004F688E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 004F6895 sub esp, 0x0C
    Push(c, 0x8004DCu);  // 004F6898 push 0x8004DC
    c.ecx = c.esp + 0x8u;  // 004F689D lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x004F68A6);  // 004F68A1 call 0x0011EB50
    c.ecx = 0u;  // 004F68A6 xor ecx, ecx
    c.edx = c.esp + 0x3u;  // 004F68A8 lea edx, [esp+0x03]
    Push(c, c.edx);  // 004F68AC push edx
    c.edx = R32(0x921DBCu);  // 004F68AD mov edx, [0x00921DBC]
    c.edx = R32(c.edx + 0x974u);  // 004F68B3 mov edx, [edx+0x974]
    Push(c, c.eax);  // 004F68B9 push eax
    Push(c, c.ecx);  // 004F68BA push ecx
    c.eax = c.esp;  // 004F68BB mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004F68BD mov [esp+0x14], esp
    Push(c, 0x4F4900u);  // 004F68C1 push 0x4F4900
    Push(c, c.ecx);  // 004F68C6 push ecx
    Push(c, c.ecx);  // 004F68C7 push ecx
    Push(c, c.ecx);  // 004F68C8 push ecx
    Push(c, c.ecx);  // 004F68C9 push ecx
    W32(c.esp + 0x34u, c.ecx);  // 004F68CA mov [esp+0x34], ecx
    W8(c.esp + 0x23u, uint8_t((c.ecx & 0xFF)));  // 004F68CE mov byte ptr [esp+0x23], cl
    W32(c.eax, c.edx);  // 004F68D2 mov [eax], edx
    CallAt(c, 0x0052CDC0, 0x004F68D9);  // 004F68D4 call 0x0052CDC0
    c.esp = c.esp + 0x20u;  // 004F68D9 add esp, 0x20
    c.ecx = c.esp + 0x4u;  // 004F68DC lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 004F68E0 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004F68ED);  // 004F68E8 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 004F68ED mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 004F68F1 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x18u;  // 004F68F8 add esp, 0x18
    return Ret(c);  // 004F68FB ret
}

// BroLvl_kasspass_ClearPassObjective (004F6B70): a piece of FUN_004f6880 (+0x2F0); the CO's message "head up this pass..." sent and objective 12 activated; the texts CO: Alright, head up this pass and clear it out, then recapture our artillery, activate objective 12; calls ScrCall_SendGameMessageBoldCStr_KASSPASS, Scr_HashName; the script interface's 0x9221A4
void BroLvl_kasspass_ClearPassObjective(X86Context& c) {
    Push(c, c.ecx);  // 004F6B70 push ecx
    Push(c, c.esi);  // 004F6B71 push esi
    Push(c, 0x800568u);  // 004F6B72 push 0x800568
    CallAt(c, 0x0052CD50, 0x004F6B7C);  // 004F6B77 call 0x0052CD50
    c.eax = R32(0x921DBCu);  // 004F6B7C mov eax, [0x00921DBC]
    c.esp = c.esp + 0x4u;  // 004F6B81 add esp, 0x04
    if (c.eax != 0) {  // 004F6B86 jz 0x004F6B8D
        c.esi = c.eax + 0x4u;  // 004F6B88 lea esi, [eax+0x04]
        goto loc_004F6B8F;  // 004F6B8B jmp 0x004F6B8F
    }
    c.esi = 0u;  // 004F6B8D xor esi, esi
loc_004F6B8F:
    c.eax = c.esp + 0x4u;  // 004F6B8F lea eax, [esp+0x04]
    Push(c, 0x80054Cu);  // 004F6B93 push 0x80054C
    Push(c, c.eax);  // 004F6B98 push eax
    CallAt(c, 0x0011D890, 0x004F6B9E);  // 004F6B99 call 0x0011D890
    c.ecx = R32(c.eax);  // 004F6B9E mov ecx, [eax]
    c.edx = R32(c.esi);  // 004F6BA0 mov edx, [esi]
    Push(c, c.ecx);  // 004F6BA2 push ecx
    Push(c, c.edx);  // 004F6BA3 push edx
    CallAt(c, R32(0x9221A4u), 0x004F6BAA);  // 004F6BA4 call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 004F6BAA add esp, 0x10
    c.esi = Pop(c);  // 004F6BAD pop esi
    c.ecx = Pop(c);  // 004F6BAE pop ecx
    return Ret(c);  // 004F6BAF ret
}

// BroLvl_kasspass_SetKeyFieldNotify (004F6C70): an entity found (0x9221C4), a key table field set and 0x9221A4 called; calls ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, ScriptString_Release; the script interface's 0x9221C4, 0x9221A4; an SEH frame
void BroLvl_kasspass_SetKeyFieldNotify(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004F6C70 push 0xFFFFFFFF
    Push(c, 0x34675Eu);  // 004F6C72 push 0x34675E
    c.eax = R32(c.fs_base);  // 004F6C77 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004F6C7D push eax
    W32(c.fs_base, c.esp);  // 004F6C7E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004F6C85 push ecx
    Push(c, c.esi);  // 004F6C86 push esi
    Push(c, c.edi);  // 004F6C87 push edi
    Push(c, 0x0u);  // 004F6C88 push 0x00
    Push(c, 0x0u);  // 004F6C8A push 0x00
    Push(c, 0x0u);  // 004F6C8C push 0x00
    c.eax = c.esp + 0x2Cu;  // 004F6C8E lea eax, [esp+0x2C]
    Push(c, 0xD786B4Cu);  // 004F6C92 push 0xD786B4C
    Push(c, c.eax);  // 004F6C97 push eax
    W32(c.esp + 0x28u, 0x0u);  // 004F6C98 mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x9221C4u), 0x004F6CA6);  // 004F6CA0 call [0x009221C4]
    c.edi = c.eax;  // 004F6CA6 mov edi, eax
    Push(c, c.edi);  // 004F6CA8 push edi
    CallAt(c, 0x0011DB20, 0x004F6CAE);  // 004F6CA9 call 0x0011DB20
    c.esi = c.eax;  // 004F6CAE mov esi, eax
    c.esp = c.esp + 0x18u;  // 004F6CB0 add esp, 0x18
    if (c.esi == 0) {  // 004F6CB5 jnz 0x004F6CBC
        c.esi = 0x922E94u;  // 004F6CB7 mov esi, 0x922E94
    }
    Push(c, 0xB086F30u);  // 004F6CBC push 0xB086F30
    c.ecx = c.esi;  // 004F6CC1 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004F6CC8);  // 004F6CC3 call 0x0011DB70
    if (c.eax == 0) {  // 004F6CCA jnz 0x004F6CE7
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 004F6CCC mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x8u, uint8_t((c.ecx & 0xFF)));  // 004F6CD2 mov byte ptr [esp+0x08], cl
        c.edx = R32(c.esp + 0x8u);  // 004F6CD6 mov edx, [esp+0x08]
        Push(c, c.edx);  // 004F6CDA push edx
        Push(c, 0xB086F30u);  // 004F6CDB push 0xB086F30
        c.ecx = c.esi;  // 004F6CE0 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x004F6CE7);  // 004F6CE2 call 0x0011EA10
    }
    Push(c, 0xB660FB48u);  // 004F6CE7 push 0xB660FB48
    Push(c, c.edi);  // 004F6CEC push edi
    W8(c.eax, uint8_t(0x0u));  // 004F6CED mov byte ptr [eax], 0x00
    CallAt(c, R32(0x9221A4u), 0x004F6CF6);  // 004F6CF0 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 004F6CF6 add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 004F6CF9 lea ecx, [esp+0x20]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 004F6CFD mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004F6D0A);  // 004F6D05 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 004F6D0A mov ecx, [esp+0x0C]
    c.edi = Pop(c);  // 004F6D0E pop edi
    W32(c.fs_base, c.ecx);  // 004F6D0F mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004F6D16 pop esi
    c.esp = c.esp + 0x10u;  // 004F6D17 add esp, 0x10
    return Ret(c);  // 004F6D1A ret
}

// BroScr_SetHealthByDifficulty_KASSPASS (004FA680): the texts easy, medium, hard, gimp; calls ScriptString_FromRep, ScriptString_Equals, ScrVec_Call22B94, ScriptString_Release; the script interface's 0x9223CC, 0x922B94, 0x922928, 0x92216C; an SEH frame
void BroScr_SetHealthByDifficulty_KASSPASS(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004FA680 push 0xFFFFFFFF
    Push(c, 0x346A13u);  // 004FA682 push 0x346A13
    c.eax = R32(c.fs_base);  // 004FA687 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004FA68D push eax
    W32(c.fs_base, c.esp);  // 004FA68E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 004FA695 sub esp, 0x08
    Push(c, c.esi);  // 004FA698 push esi
    Push(c, 0x0u);  // 004FA699 push 0x00
    c.ecx = c.esp + 0x8u;  // 004FA69B lea ecx, [esp+0x08]
    CallAt(c, 0x0011D5D0, 0x004FA6A4);  // 004FA69F call 0x0011D5D0
    c.eax = c.esp + 0x4u;  // 004FA6A4 lea eax, [esp+0x04]
    Push(c, c.eax);  // 004FA6A8 push eax
    W32(c.esp + 0x18u, 0x0u);  // 004FA6A9 mov dword ptr [esp+0x18], 0x00
    CallAt(c, R32(0x9223CCu), 0x004FA6B7);  // 004FA6B1 call [0x009223CC]
    c.ecx = c.esp + 0x8u;  // 004FA6B7 lea ecx, [esp+0x08]
    Push(c, 0x82B244u);  // 004FA6BB push 0x82B244
    Push(c, c.ecx);  // 004FA6C0 push ecx
    CallAt(c, 0x0011D7C0, 0x004FA6C6);  // 004FA6C1 call 0x0011D7C0
    c.esi = R32(c.esp + 0x28u);  // 004FA6C6 mov esi, [esp+0x28]
    c.esp = c.esp + 0xCu;  // 004FA6CA add esp, 0x0C
    if ((c.eax & 0xFF) != 0) {  // 004FA6CF jz 0x004FA6E5
        Push(c, 0x1964u);  // 004FA6D1 push 0x1964
        Push(c, c.esi);  // 004FA6D6 push esi
        CallAt(c, R32(0x922B94u), 0x004FA6DD);  // 004FA6D7 call [0x00922B94]
        c.esp = c.esp + 0x8u;  // 004FA6DD add esp, 0x08
        goto loc_004FA798;  // 004FA6E0 jmp 0x004FA798
    }
    c.edx = c.esp + 0x4u;  // 004FA6E5 lea edx, [esp+0x04]
    Push(c, 0x82B23Cu);  // 004FA6E9 push 0x82B23C
    Push(c, c.edx);  // 004FA6EE push edx
    CallAt(c, 0x0011D7C0, 0x004FA6F4);  // 004FA6EF call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004FA6F4 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 004FA6F9 jz 0x004FA70F
        Push(c, 0x157Cu);  // 004FA6FB push 0x157C
        Push(c, c.esi);  // 004FA700 push esi
        CallAt(c, R32(0x922B94u), 0x004FA707);  // 004FA701 call [0x00922B94]
        c.esp = c.esp + 0x8u;  // 004FA707 add esp, 0x08
        goto loc_004FA798;  // 004FA70A jmp 0x004FA798
    }
    c.eax = c.esp + 0x4u;  // 004FA70F lea eax, [esp+0x04]
    Push(c, 0x82B234u);  // 004FA713 push 0x82B234
    Push(c, c.eax);  // 004FA718 push eax
    CallAt(c, 0x0011D7C0, 0x004FA71E);  // 004FA719 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004FA71E add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 004FA723 jz 0x004FA736
        Push(c, 0x1388u);  // 004FA725 push 0x1388
        Push(c, c.esi);  // 004FA72A push esi
        CallAt(c, R32(0x922B94u), 0x004FA731);  // 004FA72B call [0x00922B94]
        c.esp = c.esp + 0x8u;  // 004FA731 add esp, 0x08
        goto loc_004FA798;  // 004FA734 jmp 0x004FA798
    }
    c.ecx = c.esp + 0x4u;  // 004FA736 lea ecx, [esp+0x04]
    Push(c, 0x832594u);  // 004FA73A push 0x832594
    Push(c, c.ecx);  // 004FA73F push ecx
    CallAt(c, 0x0011D7C0, 0x004FA745);  // 004FA740 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004FA745 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 004FA74A jz 0x004FA75D
        Push(c, 0xDACu);  // 004FA74C push 0xDAC
        Push(c, c.esi);  // 004FA751 push esi
        CallAt(c, R32(0x922B94u), 0x004FA758);  // 004FA752 call [0x00922B94]
        c.esp = c.esp + 0x8u;  // 004FA758 add esp, 0x08
        goto loc_004FA798;  // 004FA75B jmp 0x004FA798
    }
    c.edx = c.esp + 0x4u;  // 004FA75D lea edx, [esp+0x04]
    Push(c, 0x8007A0u);  // 004FA761 push 0x8007A0
    Push(c, c.edx);  // 004FA766 push edx
    CallAt(c, 0x0011D7C0, 0x004FA76C);  // 004FA767 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004FA76C add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 004FA771 jz 0x004FA782
        c.eax = c.esp + 0x8u;  // 004FA773 lea eax, [esp+0x08]
        W32(c.esp + 0x8u, 0x1D4Cu);  // 004FA777 mov dword ptr [esp+0x08], 0x1D4C
        Push(c, c.eax);  // 004FA77F push eax
        goto loc_004FA78F;  // 004FA780 jmp 0x004FA78F
    }
    c.ecx = c.esp + 0x8u;  // 004FA782 lea ecx, [esp+0x08]
    W32(c.esp + 0x8u, 0x1388u);  // 004FA786 mov dword ptr [esp+0x08], 0x1388
    Push(c, c.ecx);  // 004FA78E push ecx
loc_004FA78F:
    c.ecx = c.esp + 0x20u;  // 004FA78F lea ecx, [esp+0x20]
    CallAt(c, 0x00119F80, 0x004FA798);  // 004FA793 call 0x00119F80
loc_004FA798:
    Push(c, 0xCu);  // 004FA798 push 0x0C
    CallAt(c, R32(0x922928u), 0x004FA7A0);  // 004FA79A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004FA7A0 add esp, 0x04
    if (c.eax != 0) {  // 004FA7A5 jz 0x004FA7B9
        W32(c.eax, 0x7F5BA0u);  // 004FA7A7 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x14D0A0u);  // 004FA7AD mov dword ptr [eax+0x04], 0x14D0A0
        W32(c.eax + 0x8u, c.esi);  // 004FA7B4 mov [eax+0x08], esi
        goto loc_004FA7BB;  // 004FA7B7 jmp 0x004FA7BB
    }
    c.eax = 0u;  // 004FA7B9 xor eax, eax
loc_004FA7BB:
    Push(c, 0x0u);  // 004FA7BB push 0x00
    Push(c, c.eax);  // 004FA7BD push eax
    Push(c, c.esi);  // 004FA7BE push esi
    Push(c, 0x0u);  // 004FA7BF push 0x00
    Push(c, 0x0u);  // 004FA7C1 push 0x00
    Push(c, 0x0u);  // 004FA7C3 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004FA7CB);  // 004FA7C5 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004FA7CB add esp, 0x18
    c.ecx = c.esp + 0x4u;  // 004FA7CE lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 004FA7D2 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004FA7DF);  // 004FA7DA call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 004FA7DF mov ecx, [esp+0x0C]
    c.esi = Pop(c);  // 004FA7E3 pop esi
    W32(c.fs_base, c.ecx);  // 004FA7E4 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 004FA7EB add esp, 0x14
    return Ret(c);  // 004FA7EE ret
}

// BroScr_SetHealthByDifficulty_KASSPASS_Tail (004FA7F0): a piece of BroScr_SetHealthByDifficulty_KASSPASS (+0x170); a random pick (0x92222C) and 0x922B94, then a thread import; calls Scr_AddThreadImport; the script interface's 0x92222C, 0x922B94
void BroScr_SetHealthByDifficulty_KASSPASS_Tail(X86Context& c) {
    Push(c, c.esi);  // 004FA7F0 push esi
    Push(c, 0x3E8u);  // 004FA7F1 push 0x3E8
    CallAt(c, R32(0x92222Cu), 0x004FA7FC);  // 004FA7F6 call [0x0092222C]
    c.esi = R32(c.esp + 0xCu);  // 004FA7FC mov esi, [esp+0x0C]
    c.eax = c.eax + 0x1F4u;  // 004FA800 add eax, 0x1F4
    Push(c, c.eax);  // 004FA805 push eax
    Push(c, c.esi);  // 004FA806 push esi
    CallAt(c, R32(0x922B94u), 0x004FA80D);  // 004FA807 call [0x00922B94]
    c.esp = c.esp + 0x8u;  // 004FA80D add esp, 0x08
    c.eax = c.esp;  // 004FA810 mov eax, esp
    Push(c, 0x14D0A0u);  // 004FA812 push 0x14D0A0
    Push(c, 0x0u);  // 004FA817 push 0x00
    Push(c, 0x0u);  // 004FA819 push 0x00
    Push(c, 0x0u);  // 004FA81B push 0x00
    Push(c, 0x0u);  // 004FA81D push 0x00
    W32(c.eax, c.esi);  // 004FA81F mov [eax], esi
    CallAt(c, 0x0011A910, 0x004FA826);  // 004FA821 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 004FA826 add esp, 0x18
    c.esi = Pop(c);  // 004FA829 pop esi
    return Ret(c);  // 004FA82A ret
}

// BroLvl_kasspass_AxisDefaultsGoal (004FAA40): the axis team's entities given goals from their fields 0x56AED3DA and 0xCC045C84; the texts axis; calls ScriptString_FromText, ScriptString_Release, DynArray_Resize, ScrField_Default_56AED3DA, ScrField_Default_CC045C84, Scr_Free; the script interface's 0x9223DC, 0x922B88, 0x922B20, 0x922B8C; an SEH frame
void BroLvl_kasspass_AxisDefaultsGoal(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 004FAA40 push 0xFFFFFFFF
    Push(c, 0x346A3Fu);  // 004FAA42 push 0x346A3F
    c.eax = R32(c.fs_base);  // 004FAA47 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004FAA4D push eax
    W32(c.fs_base, c.esp);  // 004FAA4E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 004FAA55 sub esp, 0x1C
    Push(c, c.ebx);  // 004FAA58 push ebx
    Push(c, c.ebp);  // 004FAA59 push ebp
    c.eax = 0u;  // 004FAA5A xor eax, eax
    Push(c, c.esi);  // 004FAA5C push esi
    Push(c, c.edi);  // 004FAA5D push edi
    W32(c.esp + 0x14u, c.eax);  // 004FAA5E mov [esp+0x14], eax
    W32(c.esp + 0x18u, c.eax);  // 004FAA62 mov [esp+0x18], eax
    W32(c.esp + 0x1Cu, c.eax);  // 004FAA66 mov [esp+0x1C], eax
    Push(c, 0x83208Cu);  // 004FAA6A push 0x83208C
    c.ecx = c.esp + 0x14u;  // 004FAA6F lea ecx, [esp+0x14]
    W32(c.esp + 0x38u, c.eax);  // 004FAA73 mov [esp+0x38], eax
    CallAt(c, 0x0011EB50, 0x004FAA7C);  // 004FAA77 call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 004FAA7C lea eax, [esp+0x10]
    Push(c, c.eax);  // 004FAA80 push eax
    c.ecx = c.esp + 0x18u;  // 004FAA81 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 004FAA85 push ecx
    W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 004FAA86 mov byte ptr [esp+0x3C], 0x01
    CallAt(c, R32(0x9223DCu), 0x004FAA91);  // 004FAA8B call [0x009223DC]
    c.esp = c.esp + 0x8u;  // 004FAA91 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 004FAA94 lea ecx, [esp+0x10]
    W8(c.esp + 0x34u, uint8_t(0x0u));  // 004FAA98 mov byte ptr [esp+0x34], 0x00
    CallAt(c, 0x0011D640, 0x004FAAA2);  // 004FAA9D call 0x0011D640
    c.edx = R32(0x921DBCu);  // 004FAAA2 mov edx, [0x00921DBC]
    c.esi = R32(c.edx + 0x324u);  // 004FAAA8 mov esi, [edx+0x324]
    if (c.esi >= R32(c.esp + 0x1Cu)) {  // 004FAAB2 jb 0x004FAAC5
        c.ecx = c.esi + 0x4u;  // 004FAAB4 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 004FAAB7 push ecx
        c.edx = c.esi + 0x1u;  // 004FAAB8 lea edx, [esi+0x01]
        Push(c, c.edx);  // 004FAABB push edx
        c.ecx = c.esp + 0x1Cu;  // 004FAABC lea ecx, [esp+0x1C]
        CallAt(c, 0x00015A90, 0x004FAAC5);  // 004FAAC0 call 0x00015A90
    }
    c.eax = R32(c.esp + 0x14u);  // 004FAAC5 mov eax, [esp+0x14]
    c.eax = c.eax + c.esi * 4;  // 004FAAC9 lea eax, [eax+esi*4]
    c.esi = R32(c.eax);  // 004FAACC mov esi, [eax]
    Push(c, c.esi);  // 004FAACE push esi
    CallAt(c, R32(0x922B88u), 0x004FAAD5);  // 004FAACF call [0x00922B88]
    c.edi = c.eax;  // 004FAAD5 mov edi, eax
    c.eax = c.esp;  // 004FAAD7 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004FAAD9 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 004FAADD mov [eax], esi
    CallAt(c, 0x00129E30, 0x004FAAE4);  // 004FAADF call 0x00129E30
    c.ecx = c.esp + 0x24u;  // 004FAAE4 lea ecx, [esp+0x24]
    Push(c, c.esi);  // 004FAAE8 push esi
    Push(c, c.ecx);  // 004FAAE9 push ecx
    W32(c.eax, c.edi);  // 004FAAEA mov [eax], edi
    CallAt(c, R32(0x922B20u), 0x004FAAF2);  // 004FAAEC call [0x00922B20]
    c.edi = R32(c.eax);  // 004FAAF2 mov edi, [eax]
    c.ebp = R32(c.eax + 0x4u);  // 004FAAF4 mov ebp, [eax+0x04]
    c.ebx = R32(c.eax + 0x8u);  // 004FAAF7 mov ebx, [eax+0x08]
    c.esp = c.esp + 0x8u;  // 004FAAFA add esp, 0x08
    c.eax = c.esp;  // 004FAAFD mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004FAAFF mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 004FAB03 mov [eax], esi
    CallAt(c, 0x0012A2C0, 0x004FAB0A);  // 004FAB05 call 0x0012A2C0
    W32(c.eax, c.edi);  // 004FAB0A mov [eax], edi
    Push(c, 0x1u);  // 004FAB0C push 0x01
    W32(c.eax + 0x4u, c.ebp);  // 004FAB0E mov [eax+0x04], ebp
    Push(c, c.esi);  // 004FAB11 push esi
    W32(c.eax + 0x8u, c.ebx);  // 004FAB12 mov [eax+0x08], ebx
    CallAt(c, R32(0x922B8Cu), 0x004FAB1B);  // 004FAB15 call [0x00922B8C]
    c.eax = R32(c.esp + 0x20u);  // 004FAB1B mov eax, [esp+0x20]
    c.edi = R32(c.esp + 0x48u);  // 004FAB1F mov edi, [esp+0x48]
    c.esp = c.esp + 0xCu;  // 004FAB23 add esp, 0x0C
    ua = c.eax;
    W32(c.edi, c.esi);  // 004FAB28 mov [edi], esi
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 004FAB2A mov dword ptr [esp+0x34], 0xFFFFFFFF
    if (ua != 0) {  // 004FAB32 jz 0x004FAB3D
        Push(c, c.eax);  // 004FAB34 push eax
        CallAt(c, 0x002F5E10, 0x004FAB3A);  // 004FAB35 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004FAB3A add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x2Cu);  // 004FAB3D mov ecx, [esp+0x2C]
    c.eax = c.edi;  // 004FAB41 mov eax, edi
    c.edi = Pop(c);  // 004FAB43 pop edi
    c.esi = Pop(c);  // 004FAB44 pop esi
    c.ebp = Pop(c);  // 004FAB45 pop ebp
    W32(c.fs_base, c.ecx);  // 004FAB46 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004FAB4D pop ebx
    c.esp = c.esp + 0x28u;  // 004FAB4E add esp, 0x28
    return Ret(c);  // 004FAB51 ret
}

// BroLvl_kasspass_TankHatchSpawner_Tail (004FB070): a piece of BroLvl_kasserine_pass_TankHatchSpawner (+0x510); 0x922B94 and a thread import; calls Scr_AddThreadImport; the script interface's 0x922B94
void BroLvl_kasspass_TankHatchSpawner_Tail(X86Context& c) {
    Push(c, c.esi);  // 004FB070 push esi
    c.esi = R32(c.esp + 0x8u);  // 004FB071 mov esi, [esp+0x08]
    Push(c, 0x9C4u);  // 004FB075 push 0x9C4
    Push(c, c.esi);  // 004FB07A push esi
    CallAt(c, R32(0x922B94u), 0x004FB081);  // 004FB07B call [0x00922B94]
    c.esp = c.esp + 0x4u;  // 004FB081 add esp, 0x04
    c.eax = c.esp;  // 004FB084 mov eax, esp
    Push(c, 0x14D0A0u);  // 004FB086 push 0x14D0A0
    Push(c, 0x0u);  // 004FB08B push 0x00
    Push(c, 0x0u);  // 004FB08D push 0x00
    Push(c, 0x0u);  // 004FB08F push 0x00
    Push(c, 0x0u);  // 004FB091 push 0x00
    W32(c.eax, c.esi);  // 004FB093 mov [eax], esi
    CallAt(c, 0x0011A910, 0x004FB09A);  // 004FB095 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 004FB09A add esp, 0x18
    c.esi = Pop(c);  // 004FB09D pop esi
    return Ret(c);  // 004FB09E ret
}

// BroLvl_kasspass_LoadVehicleSets (004FB580): vehicle sets loaded (0x922494, 0x9224A0, 0x9224A4) in a loop; calls DynArray_ReserveString_PROLOGUE; the script interface's 0x922494, 0x9224A0, 0x9224A4; a loop
void BroLvl_kasspass_LoadVehicleSets(X86Context& c) {
    c.eax = R32(0x921DBCu);  // 004FB580 mov eax, [0x00921DBC]
    c.ecx = R32(c.eax + 0x9B0u);  // 004FB585 mov ecx, [eax+0x9B0]
    Push(c, c.esi);  // 004FB58B push esi
    c.esi = 0x1u;  // 004FB58C mov esi, 0x01
    if (int32_t(c.ecx) <= int32_t(c.esi)) goto loc_004FB5FD;  // 004FB593 jle 0x004FB5FD
    Push(c, c.edi);  // 004FB595 push edi
    goto loc_004FB5A0;  // 004FB596 jmp 0x004FB5A0
loc_004FB5A0:
    c.edi = c.eax + 0x9A8u;  // 004FB5A0 lea edi, [eax+0x9A8]
    if (c.esi < R32(c.edi + 0x8u)) {  // 004FB5A9 jnb 0x004FB5B2
        c.eax = R32(c.edi);  // 004FB5AB mov eax, [edi]
        c.eax = c.eax + c.esi * 4;  // 004FB5AD lea eax, [eax+esi*4]
        goto loc_004FB5C6;  // 004FB5B0 jmp 0x004FB5C6
    }
    c.eax = c.esi + 0x1u;  // 004FB5B2 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 004FB5B5 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 004FB5B8 push ecx
    Push(c, c.eax);  // 004FB5B9 push eax
    c.ecx = c.edi;  // 004FB5BA mov ecx, edi
    CallAt(c, 0x0045C2E0, 0x004FB5C1);  // 004FB5BC call 0x0045C2E0
    c.edx = R32(c.edi);  // 004FB5C1 mov edx, [edi]
    c.eax = c.edx + c.esi * 4;  // 004FB5C3 lea eax, [edx+esi*4]
loc_004FB5C6:
    Push(c, c.eax);  // 004FB5C6 push eax
    CallAt(c, R32(0x922494u), 0x004FB5CD);  // 004FB5C7 call [0x00922494]
    c.edi = c.eax;  // 004FB5CD mov edi, eax
    Push(c, c.edi);  // 004FB5CF push edi
    CallAt(c, R32(0x9224A0u), 0x004FB5D6);  // 004FB5D0 call [0x009224A0]
    c.esp = c.esp + 0x8u;  // 004FB5D6 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 004FB5DB jz 0x004FB5EC
        Push(c, 0xBF800000u);  // 004FB5DD push 0xBF800000
        Push(c, c.edi);  // 004FB5E2 push edi
        CallAt(c, R32(0x9224A4u), 0x004FB5E9);  // 004FB5E3 call [0x009224A4]
        c.esp = c.esp + 0x8u;  // 004FB5E9 add esp, 0x08
    }
    c.eax = R32(0x921DBCu);  // 004FB5EC mov eax, [0x00921DBC]
    c.ecx = R32(c.eax + 0x9B0u);  // 004FB5F1 mov ecx, [eax+0x9B0]
    c.esi = c.esi + 1u;  // 004FB5F7 inc esi
    if (int32_t(c.esi) < int32_t(c.ecx)) goto loc_004FB5A0;  // 004FB5FA jl 0x004FB5A0
    c.edi = Pop(c);  // 004FB5FC pop edi
loc_004FB5FD:
    c.esi = Pop(c);  // 004FB5FD pop esi
    return Ret(c);  // 004FB5FE ret
}

// BroLvl_kasspass_LoadVehicleSets_Loop (004FB598): a piece of FUN_004fb580 (+0x18); the loop of BroLvl_kasspass_LoadVehicleSets; calls DynArray_ReserveString_PROLOGUE; the script interface's 0x922494, 0x9224A0, 0x9224A4; a loop
void BroLvl_kasspass_LoadVehicleSets_Loop(X86Context& c) {
    c.esp = c.esp;  // 004FB598 lea esp, [esp]
loc_004FB5A0:
    c.edi = c.eax + 0x9A8u;  // 004FB5A0 lea edi, [eax+0x9A8]
    if (c.esi < R32(c.edi + 0x8u)) {  // 004FB5A9 jnb 0x004FB5B2
        c.eax = R32(c.edi);  // 004FB5AB mov eax, [edi]
        c.eax = c.eax + c.esi * 4;  // 004FB5AD lea eax, [eax+esi*4]
        goto loc_004FB5C6;  // 004FB5B0 jmp 0x004FB5C6
    }
    c.eax = c.esi + 0x1u;  // 004FB5B2 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 004FB5B5 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 004FB5B8 push ecx
    Push(c, c.eax);  // 004FB5B9 push eax
    c.ecx = c.edi;  // 004FB5BA mov ecx, edi
    CallAt(c, 0x0045C2E0, 0x004FB5C1);  // 004FB5BC call 0x0045C2E0
    c.edx = R32(c.edi);  // 004FB5C1 mov edx, [edi]
    c.eax = c.edx + c.esi * 4;  // 004FB5C3 lea eax, [edx+esi*4]
loc_004FB5C6:
    Push(c, c.eax);  // 004FB5C6 push eax
    CallAt(c, R32(0x922494u), 0x004FB5CD);  // 004FB5C7 call [0x00922494]
    c.edi = c.eax;  // 004FB5CD mov edi, eax
    Push(c, c.edi);  // 004FB5CF push edi
    CallAt(c, R32(0x9224A0u), 0x004FB5D6);  // 004FB5D0 call [0x009224A0]
    c.esp = c.esp + 0x8u;  // 004FB5D6 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 004FB5DB jz 0x004FB5EC
        Push(c, 0xBF800000u);  // 004FB5DD push 0xBF800000
        Push(c, c.edi);  // 004FB5E2 push edi
        CallAt(c, R32(0x9224A4u), 0x004FB5E9);  // 004FB5E3 call [0x009224A4]
        c.esp = c.esp + 0x8u;  // 004FB5E9 add esp, 0x08
    }
    c.eax = R32(0x921DBCu);  // 004FB5EC mov eax, [0x00921DBC]
    c.ecx = R32(c.eax + 0x9B0u);  // 004FB5F1 mov ecx, [eax+0x9B0]
    c.esi = c.esi + 1u;  // 004FB5F7 inc esi
    if (int32_t(c.esi) < int32_t(c.ecx)) goto loc_004FB5A0;  // 004FB5FA jl 0x004FB5A0
    c.edi = Pop(c);  // 004FB5FC pop edi
    c.esi = Pop(c);  // 004FB5FD pop esi
    return Ret(c);  // 004FB5FE ret
}

// BroLvl_kasspass_FriendlyChainTriggersOff (004FBC80): the trigger_friendlychain triggers read and turned off; the texts trigger_friendlychain; calls ScriptString_FromText, Scr_GetArgStrings, ScriptString_Release, DynArray_Resize, BroScr_TriggerOff, Scr_Free; a loop; an SEH frame
void BroLvl_kasspass_FriendlyChainTriggersOff(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 004FBC80 push 0xFFFFFFFF
    Push(c, 0x346B2Eu);  // 004FBC82 push 0x346B2E
    c.eax = R32(c.fs_base);  // 004FBC87 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004FBC8D push eax
    W32(c.fs_base, c.esp);  // 004FBC8E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 004FBC95 sub esp, 0x14
    Push(c, c.ebx);  // 004FBC98 push ebx
    c.ebx = 0u;  // 004FBC99 xor ebx, ebx
    Push(c, c.esi);  // 004FBC9B push esi
    W32(c.esp + 0x10u, c.ebx);  // 004FBC9C mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 004FBCA0 mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.ebx);  // 004FBCA4 mov [esp+0x18], ebx
    Push(c, 0x839E3Cu);  // 004FBCA8 push 0x839E3C
    c.ecx = c.esp + 0xCu;  // 004FBCAD lea ecx, [esp+0x0C]
    W32(c.esp + 0x28u, c.ebx);  // 004FBCB1 mov [esp+0x28], ebx
    CallAt(c, 0x0011EB50, 0x004FBCBA);  // 004FBCB5 call 0x0011EB50
    Push(c, c.ebx);  // 004FBCBA push ebx
    c.ecx = c.esp + 0x14u;  // 004FBCBB lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 004FBCBF push ecx
    c.eax = 0xA106E9BDu;  // 004FBCC0 mov eax, 0xA106E9BD
    Push(c, c.eax);  // 004FBCC5 push eax
    c.edx = c.esp + 0x14u;  // 004FBCC6 lea edx, [esp+0x14]
    Push(c, c.edx);  // 004FBCCA push edx
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 004FBCCB mov byte ptr [esp+0x34], 0x01
    CallAt(c, 0x0011F5D0, 0x004FBCD5);  // 004FBCD0 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 004FBCD5 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 004FBCD8 lea ecx, [esp+0x08]
    W8(c.esp + 0x24u, uint8_t((c.ebx & 0xFF)));  // 004FBCDC mov byte ptr [esp+0x24], bl
    CallAt(c, 0x0011D640, 0x004FBCE5);  // 004FBCE0 call 0x0011D640
    c.ecx = R32(c.esp + 0x18u);  // 004FBCE5 mov ecx, [esp+0x18]
    c.eax = 0u;  // 004FBCE9 xor eax, eax
    c.esi = 0u;  // 004FBCEB xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 004FBCEF setnle al
    if (c.eax == c.ebx) goto loc_004FBD3E;  // 004FBCF4 jz 0x004FBD3E
loc_004FBCF6:
    if (c.esi < c.ecx) {  // 004FBCF8 jnb 0x004FBD03
        c.eax = R32(c.esp + 0x10u);  // 004FBCFA mov eax, [esp+0x10]
        c.eax = c.eax + c.esi * 4;  // 004FBCFE lea eax, [eax+esi*4]
        goto loc_004FBD1B;  // 004FBD01 jmp 0x004FBD1B
    }
    c.eax = c.esi + 0x1u;  // 004FBD03 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 004FBD06 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 004FBD09 push ecx
    Push(c, c.eax);  // 004FBD0A push eax
    c.ecx = c.esp + 0x18u;  // 004FBD0B lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x004FBD14);  // 004FBD0F call 0x00015A90
    c.edx = R32(c.esp + 0x10u);  // 004FBD14 mov edx, [esp+0x10]
    c.eax = c.edx + c.esi * 4;  // 004FBD18 lea eax, [edx+esi*4]
loc_004FBD1B:
    c.eax = R32(c.eax);  // 004FBD1B mov eax, [eax]
    Push(c, c.ecx);  // 004FBD1D push ecx
    c.ecx = c.esp;  // 004FBD1E mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 004FBD20 mov [esp+0x10], esp
    W32(c.ecx, c.eax);  // 004FBD24 mov [ecx], eax
    CallAt(c, 0x0019B830, 0x004FBD2B);  // 004FBD26 call 0x0019B830
    c.ecx = R32(c.esp + 0x1Cu);  // 004FBD2B mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 004FBD2F add esp, 0x04
    c.esi = c.esi + 1u;  // 004FBD32 inc esi
    c.eax = 0u;  // 004FBD33 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 004FBD37 setl al
    if (c.eax != c.ebx) goto loc_004FBCF6;  // 004FBD3C jnz 0x004FBCF6
loc_004FBD3E:
    c.eax = R32(c.esp + 0x10u);  // 004FBD3E mov eax, [esp+0x10]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 004FBD44 mov dword ptr [esp+0x24], 0xFFFFFFFF
    if (ua != ub) {  // 004FBD4C jz 0x004FBD57
        Push(c, c.eax);  // 004FBD4E push eax
        CallAt(c, 0x002F5E10, 0x004FBD54);  // 004FBD4F call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004FBD54 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x1Cu);  // 004FBD57 mov ecx, [esp+0x1C]
    c.esi = Pop(c);  // 004FBD5B pop esi
    W32(c.fs_base, c.ecx);  // 004FBD5C mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004FBD63 pop ebx
    c.esp = c.esp + 0x20u;  // 004FBD64 add esp, 0x20
    return Ret(c);  // 004FBD67 ret
}

// BroLvl_kasspass_Checkpoint7 (004FE380): checkpoint chk7: the jeep's position restored, the redshirts saved and 0x922320 called; the texts chk7; calls FUN_004ef0a0, BroLvl_kasserine_pass_SaveRedshirts, ScriptString_FromText, ScriptString_Release; the script interface's 0x922320; an SEH frame
void BroLvl_kasspass_Checkpoint7(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 004FE380 push 0xFFFFFFFF
    Push(c, 0x346EB4u);  // 004FE382 push 0x346EB4
    c.eax = R32(c.fs_base);  // 004FE387 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004FE38D push eax
    W32(c.fs_base, c.esp);  // 004FE38E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004FE395 push ecx
    CallAt(c, 0x004EF0A0, 0x004FE39B);  // 004FE396 call 0x004EF0A0
    CallAt(c, 0x004FDCB0, 0x004FE3A0);  // 004FE39B call 0x004FDCB0
    Push(c, 0x800A0Cu);  // 004FE3A0 push 0x800A0C
    c.ecx = c.esp + 0x4u;  // 004FE3A5 lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x004FE3AE);  // 004FE3A9 call 0x0011EB50
    c.eax = R32(c.esp);  // 004FE3AE mov eax, [esp]
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 004FE3B3 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 004FE3BB jz 0x004FE3C2
        c.eax = c.eax + 0x6u;  // 004FE3BD add eax, 0x06
        goto loc_004FE3C4;  // 004FE3C0 jmp 0x004FE3C4
    }
    c.eax = 0u;  // 004FE3C2 xor eax, eax
loc_004FE3C4:
    Push(c, c.eax);  // 004FE3C4 push eax
    CallAt(c, R32(0x922320u), 0x004FE3CB);  // 004FE3C5 call [0x00922320]
    c.esp = c.esp + 0x4u;  // 004FE3CB add esp, 0x04
    c.ecx = c.esp;  // 004FE3CE lea ecx, [esp]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 004FE3D1 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004FE3DE);  // 004FE3D9 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 004FE3DE mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 004FE3E2 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 004FE3E9 add esp, 0x10
    return Ret(c);  // 004FE3EC ret
}

// BroLvl_kasspass_Event1WalkingDrones (004FE650): the walking drones event1_drones_walking / event1_drones3 started on a thread; the texts event1_drones_walking, event1_drones3; calls ScriptString_FromText, Scr_StartThread_ent_str_str_PROLOGUE, ScriptString_Release; an SEH frame
void BroLvl_kasspass_Event1WalkingDrones(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 004FE650 push 0xFFFFFFFF
    Push(c, 0x346F08u);  // 004FE652 push 0x346F08
    c.eax = R32(c.fs_base);  // 004FE657 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004FE65D push eax
    W32(c.fs_base, c.esp);  // 004FE65E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 004FE665 sub esp, 0x18
    Push(c, c.ebp);  // 004FE668 push ebp
    c.ebp = 0u;  // 004FE669 xor ebp, ebp
    Push(c, c.esi);  // 004FE66B push esi
    Push(c, c.edi);  // 004FE66C push edi
    W32(c.esp + 0x18u, c.ebp);  // 004FE66D mov [esp+0x18], ebp
    W32(c.esp + 0x1Cu, c.ebp);  // 004FE671 mov [esp+0x1C], ebp
    W32(c.esp + 0x20u, c.ebp);  // 004FE675 mov [esp+0x20], ebp
    c.edi = R32(0x921DBCu);  // 004FE679 mov edi, [0x00921DBC]
    ua = c.edi; ub = c.ebp;
    W32(c.esp + 0x2Cu, c.ebp);  // 004FE681 mov [esp+0x2C], ebp
    if (ua != ub) {  // 004FE685 jz 0x004FE68C
        c.edi = c.edi + 0x4u;  // 004FE687 add edi, 0x04
        goto loc_004FE68E;  // 004FE68A jmp 0x004FE68E
    }
    c.edi = 0u;  // 004FE68C xor edi, edi
loc_004FE68E:
    Push(c, 0x800A50u);  // 004FE68E push 0x800A50
    c.ecx = c.esp + 0x14u;  // 004FE693 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004FE69C);  // 004FE697 call 0x0011EB50
    c.esi = c.eax;  // 004FE69C mov esi, eax
    Push(c, 0x7F751Cu);  // 004FE69E push 0x7F751C
    c.ecx = c.esp + 0x10u;  // 004FE6A3 lea ecx, [esp+0x10]
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 004FE6A7 mov byte ptr [esp+0x30], 0x01
    CallAt(c, 0x0011EB50, 0x004FE6B1);  // 004FE6AC call 0x0011EB50
    Push(c, c.esi);  // 004FE6B1 push esi
    Push(c, c.eax);  // 004FE6B2 push eax
    Push(c, c.ecx);  // 004FE6B3 push ecx
    c.ecx = R32(c.edi);  // 004FE6B4 mov ecx, [edi]
    c.eax = c.esp;  // 004FE6B6 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 004FE6B8 mov [esp+0x20], esp
    Push(c, 0x4FB600u);  // 004FE6BC push 0x4FB600
    Push(c, c.ebp);  // 004FE6C1 push ebp
    Push(c, c.ebp);  // 004FE6C2 push ebp
    Push(c, c.ebp);  // 004FE6C3 push ebp
    Push(c, c.ebp);  // 004FE6C4 push ebp
    W8(c.esp + 0x4Cu, uint8_t(0x2u));  // 004FE6C5 mov byte ptr [esp+0x4C], 0x02
    W32(c.eax, c.ecx);  // 004FE6CA mov [eax], ecx
    CallAt(c, 0x0045AFF0, 0x004FE6D1);  // 004FE6CC call 0x0045AFF0
    c.esp = c.esp + 0x20u;  // 004FE6D1 add esp, 0x20
    c.ecx = c.esp + 0xCu;  // 004FE6D4 lea ecx, [esp+0x0C]
    W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 004FE6D8 mov byte ptr [esp+0x2C], 0x01
    CallAt(c, 0x0011D640, 0x004FE6E2);  // 004FE6DD call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 004FE6E2 lea ecx, [esp+0x10]
    W8(c.esp + 0x2Cu, uint8_t(0x0u));  // 004FE6E6 mov byte ptr [esp+0x2C], 0x00
    CallAt(c, 0x0011D640, 0x004FE6F0);  // 004FE6EB call 0x0011D640
    c.ecx = R32(c.esp + 0x24u);  // 004FE6F0 mov ecx, [esp+0x24]
    c.edi = Pop(c);  // 004FE6F4 pop edi
    c.esi = Pop(c);  // 004FE6F5 pop esi
    W32(c.fs_base, c.ecx);  // 004FE6F6 mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 004FE6FD pop ebp
    c.esp = c.esp + 0x24u;  // 004FE6FE add esp, 0x24
    return Ret(c);  // 004FE701 ret
}

// BroLvl_kasspass_Event1To3Defenders_Tail (004FEB90): a piece of BroLvl_kasserine_pass_Event1To3Defenders (+0x480); 0x9228D4 and a thread import; calls DynArray_Resize, Scr_AddThreadImport; the script interface's 0x9228D4
void BroLvl_kasspass_Event1To3Defenders_Tail(X86Context& c) {
    Push(c, c.esi);  // 004FEB90 push esi
    c.esi = R32(0x921DBCu);  // 004FEB91 mov esi, [0x00921DBC]
    c.eax = R32(c.esi + 0x890u);  // 004FEB97 mov eax, [esi+0x890]
    c.esi = c.esi + 0x888u;  // 004FEB9D add esi, 0x888
    if (c.eax <= 0x1u) {  // 004FEBA6 jnbe 0x004FEBB3
        Push(c, 0x5u);  // 004FEBA8 push 0x05
        Push(c, 0x2u);  // 004FEBAA push 0x02
        c.ecx = c.esi;  // 004FEBAC mov ecx, esi
        CallAt(c, 0x00015A90, 0x004FEBB3);  // 004FEBAE call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004FEBB3 mov eax, [esi]
    c.eax = c.eax + 0x4u;  // 004FEBB5 add eax, 0x04
    c.eax = R32(c.eax);  // 004FEBB8 mov eax, [eax]
    Push(c, c.eax);  // 004FEBBA push eax
    CallAt(c, R32(0x9228D4u), 0x004FEBC1);  // 004FEBBB call [0x009228D4]
    c.eax = R32(0x921DBCu);  // 004FEBC1 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x4u;  // 004FEBC6 add esp, 0x04
    if (c.eax != 0) {  // 004FEBCB jz 0x004FEBD2
        c.eax = c.eax + 0x4u;  // 004FEBCD add eax, 0x04
        goto loc_004FEBD4;  // 004FEBD0 jmp 0x004FEBD4
    }
    c.eax = 0u;  // 004FEBD2 xor eax, eax
loc_004FEBD4:
    c.edx = R32(c.eax);  // 004FEBD4 mov edx, [eax]
    Push(c, c.ecx);  // 004FEBD6 push ecx
    c.ecx = c.esp;  // 004FEBD7 mov ecx, esp
    Push(c, 0x4FE3F0u);  // 004FEBD9 push 0x4FE3F0
    Push(c, 0x0u);  // 004FEBDE push 0x00
    Push(c, 0x0u);  // 004FEBE0 push 0x00
    Push(c, 0x0u);  // 004FEBE2 push 0x00
    Push(c, 0x0u);  // 004FEBE4 push 0x00
    W32(c.ecx, c.edx);  // 004FEBE6 mov [ecx], edx
    CallAt(c, 0x0011A910, 0x004FEBED);  // 004FEBE8 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 004FEBED add esp, 0x18
    c.esi = Pop(c);  // 004FEBF0 pop esi
    return Ret(c);  // 004FEBF1 ret
}

// Bro_kasserine_pass_ev3__KillEmplacedStuart (00501420): the texts kasserine_pass_ev3::KillEmplacedStuart, destroyme_stuart; calls Scr_HashName, ScriptString_FromText, ScriptString_Release; the script interface's 0x9221C0, 0x9221A4, 0x9221C4, 0x922928, 0x92216C; an SEH frame
void Bro_kasserine_pass_ev3__KillEmplacedStuart(X86Context& c) {
    c.eax = R32(c.fs_base);  // 00501420 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00501426 push 0xFFFFFFFF
    Push(c, 0x3471BAu);  // 00501428 push 0x3471BA
    Push(c, c.eax);  // 0050142D push eax
    W32(c.fs_base, c.esp);  // 0050142E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00501435 sub esp, 0x08
    Push(c, c.esi);  // 00501438 push esi
    Push(c, c.edi);  // 00501439 push edi
    c.eax = c.esp + 0xCu;  // 0050143A lea eax, [esp+0x0C]
    Push(c, 0x800C70u);  // 0050143E push 0x800C70
    Push(c, c.eax);  // 00501443 push eax
    CallAt(c, 0x0011D890, 0x00501449);  // 00501444 call 0x0011D890
    c.eax = R32(c.eax);  // 00501449 mov eax, [eax]
    c.ecx = R32(c.esp + 0x28u);  // 0050144B mov ecx, [esp+0x28]
    Push(c, c.eax);  // 0050144F push eax
    Push(c, 0xE2A210CFu);  // 00501450 push 0xE2A210CF
    Push(c, c.ecx);  // 00501455 push ecx
    CallAt(c, R32(0x9221C0u), 0x0050145C);  // 00501456 call [0x009221C0]
    c.eax = R32(0x921DBCu);  // 0050145C mov eax, [0x00921DBC]
    c.esp = c.esp + 0x14u;  // 00501461 add esp, 0x14
    if (c.eax != 0) {  // 00501466 jz 0x0050146D
        c.eax = c.eax + 0x4u;  // 00501468 add eax, 0x04
        goto loc_0050146F;  // 0050146B jmp 0x0050146F
    }
    c.eax = 0u;  // 0050146D xor eax, eax
loc_0050146F:
    c.eax = R32(c.eax);  // 0050146F mov eax, [eax]
    Push(c, 0x870A18C0u);  // 00501471 push 0x870A18C0
    Push(c, c.eax);  // 00501476 push eax
    CallAt(c, R32(0x9221A4u), 0x0050147D);  // 00501477 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 0050147D add esp, 0x08
    Push(c, 0x800120u);  // 00501480 push 0x800120
    c.ecx = c.esp + 0xCu;  // 00501485 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0050148E);  // 00501489 call 0x0011EB50
    Push(c, 0x0u);  // 0050148E push 0x00
    Push(c, 0x0u);  // 00501490 push 0x00
    Push(c, 0x0u);  // 00501492 push 0x00
    c.edx = c.esp + 0x14u;  // 00501494 lea edx, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 00501498 push 0xD786B4C
    Push(c, c.edx);  // 0050149D push edx
    W32(c.esp + 0x2Cu, 0x0u);  // 0050149E mov dword ptr [esp+0x2C], 0x00
    CallAt(c, R32(0x9221C4u), 0x005014AC);  // 005014A6 call [0x009221C4]
    c.edi = c.eax;  // 005014AC mov edi, eax
    c.eax = R32(0x921DBCu);  // 005014AE mov eax, [0x00921DBC]
    c.esi = R32(c.eax + 0x9B4u);  // 005014B3 mov esi, [eax+0x9B4]
    Push(c, 0x10u);  // 005014B9 push 0x10
    CallAt(c, R32(0x922928u), 0x005014C1);  // 005014BB call [0x00922928]
    c.esp = c.esp + 0x18u;  // 005014C1 add esp, 0x18
    if (c.eax != 0) {  // 005014C6 jz 0x005014DD
        W32(c.eax, 0x7F4A28u);  // 005014C8 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x4FFC20u);  // 005014CE mov dword ptr [eax+0x04], 0x4FFC20
        W32(c.eax + 0x8u, c.esi);  // 005014D5 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 005014D8 mov [eax+0x0C], edi
        goto loc_005014DF;  // 005014DB jmp 0x005014DF
    }
    c.eax = 0u;  // 005014DD xor eax, eax
loc_005014DF:
    Push(c, 0x0u);  // 005014DF push 0x00
    Push(c, c.eax);  // 005014E1 push eax
    Push(c, c.esi);  // 005014E2 push esi
    Push(c, 0x0u);  // 005014E3 push 0x00
    Push(c, 0x0u);  // 005014E5 push 0x00
    Push(c, 0x0u);  // 005014E7 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005014EF);  // 005014E9 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005014EF add esp, 0x18
    c.ecx = c.esp + 0x8u;  // 005014F2 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 005014F6 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00501503);  // 005014FE call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 00501503 mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 00501507 pop edi
    W32(c.fs_base, c.ecx);  // 00501508 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0050150F pop esi
    c.esp = c.esp + 0x14u;  // 00501510 add esp, 0x14
    return Ret(c);  // 00501513 ret
}

// BroLvl_kasspass_E4Nest1Mg42 (00502750): a piece of BroLvl_kasserine_pass_Event4SpawnEngineers (+0x980); the e4_nest_1_mg42 gunner found and set up (0x922590) with a thread; the texts e4_nest_1_mg42; calls ScriptString_FromText, ScriptString_Release, ScrHandle_GetString2B48; the script interface's 0x9221A4, 0x9221C4, 0x922590, 0x922928, 0x92216C; an SEH frame
void BroLvl_kasspass_E4Nest1Mg42(X86Context& c) {
    c.eax = R32(c.fs_base);  // 00502750 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00502756 push 0xFFFFFFFF
    Push(c, 0x3472E6u);  // 00502758 push 0x3472E6
    Push(c, c.eax);  // 0050275D push eax
    c.eax = R32(0x921DBCu);  // 0050275E mov eax, [0x00921DBC]
    W32(c.fs_base, c.esp);  // 00502763 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0050276A sub esp, 0x08
    if (c.eax != 0) {  // 0050276F jz 0x00502776
        c.eax = c.eax + 0x4u;  // 00502771 add eax, 0x04
        goto loc_00502778;  // 00502774 jmp 0x00502778
    }
    c.eax = 0u;  // 00502776 xor eax, eax
loc_00502778:
    c.eax = R32(c.eax);  // 00502778 mov eax, [eax]
    Push(c, c.esi);  // 0050277A push esi
    Push(c, 0x8F1A2BA3u);  // 0050277B push 0x8F1A2BA3
    Push(c, c.eax);  // 00502780 push eax
    CallAt(c, R32(0x9221A4u), 0x00502787);  // 00502781 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 00502787 add esp, 0x08
    Push(c, 0x800DD0u);  // 0050278A push 0x800DD0
    c.ecx = c.esp + 0x8u;  // 0050278F lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00502798);  // 00502793 call 0x0011EB50
    Push(c, 0x0u);  // 00502798 push 0x00
    Push(c, 0x0u);  // 0050279A push 0x00
    Push(c, 0x0u);  // 0050279C push 0x00
    c.eax = c.esp + 0x10u;  // 0050279E lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 005027A2 push 0xD786B4C
    Push(c, c.eax);  // 005027A7 push eax
    W32(c.esp + 0x28u, 0x0u);  // 005027A8 mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x9221C4u), 0x005027B6);  // 005027B0 call [0x009221C4]
    c.esi = c.eax;  // 005027B6 mov esi, eax
    c.esp = c.esp + 0x14u;  // 005027B8 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 005027BB lea ecx, [esp+0x04]
    W32(c.esp + 0x8u, c.esi);  // 005027BF mov [esp+0x08], esi
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 005027C3 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005027D0);  // 005027CB call 0x0011D640
    c.ecx = c.esp + 0x4u;  // 005027D0 lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 005027D4 push ecx
    c.ecx = c.esp + 0xCu;  // 005027D5 lea ecx, [esp+0x0C]
    CallAt(c, 0x00119E50, 0x005027DE);  // 005027D9 call 0x00119E50
    Push(c, 0x0u);  // 005027DE push 0x00
    Push(c, 0x0u);  // 005027E0 push 0x00
    Push(c, 0x0u);  // 005027E2 push 0x00
    Push(c, 0xD786B4Cu);  // 005027E4 push 0xD786B4C
    Push(c, c.eax);  // 005027E9 push eax
    W32(c.esp + 0x28u, 0x1u);  // 005027EA mov dword ptr [esp+0x28], 0x01
    CallAt(c, R32(0x9221C4u), 0x005027F8);  // 005027F2 call [0x009221C4]
    Push(c, c.eax);  // 005027F8 push eax
    Push(c, c.esi);  // 005027F9 push esi
    CallAt(c, R32(0x922590u), 0x00502800);  // 005027FA call [0x00922590]
    c.esp = c.esp + 0x1Cu;  // 00502800 add esp, 0x1C
    c.ecx = c.esp + 0x4u;  // 00502803 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 00502807 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00502814);  // 0050280F call 0x0011D640
    Push(c, 0xCu);  // 00502814 push 0x0C
    CallAt(c, R32(0x922928u), 0x0050281C);  // 00502816 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0050281C add esp, 0x04
    if (c.eax != 0) {  // 00502821 jz 0x00502835
        W32(c.eax, 0x7F5BA0u);  // 00502823 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4FB930u);  // 00502829 mov dword ptr [eax+0x04], 0x4FB930
        W32(c.eax + 0x8u, c.esi);  // 00502830 mov [eax+0x08], esi
        goto loc_00502837;  // 00502833 jmp 0x00502837
    }
    c.eax = 0u;  // 00502835 xor eax, eax
loc_00502837:
    Push(c, 0x0u);  // 00502837 push 0x00
    Push(c, c.eax);  // 00502839 push eax
    Push(c, c.esi);  // 0050283A push esi
    Push(c, 0x0u);  // 0050283B push 0x00
    Push(c, 0x0u);  // 0050283D push 0x00
    Push(c, 0x0u);  // 0050283F push 0x00
    CallAt(c, R32(0x92216Cu), 0x00502847);  // 00502841 call [0x0092216C]
    c.ecx = R32(c.esp + 0x24u);  // 00502847 mov ecx, [esp+0x24]
    c.esp = c.esp + 0x18u;  // 0050284B add esp, 0x18
    c.esi = Pop(c);  // 0050284E pop esi
    W32(c.fs_base, c.ecx);  // 0050284F mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 00502856 add esp, 0x14
    return Ret(c);  // 00502859 ret
}

// BroLvl_kasspass_Checkpoint4 (005029F0): checkpoint chk4: the engineers saved and 0x922320 called; the texts chk4; calls BroLvl_kasserine_pass_SaveEngineers, ScriptString_FromText, ScriptString_Release; the script interface's 0x922320; an SEH frame
void BroLvl_kasspass_Checkpoint4(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 005029F0 push 0xFFFFFFFF
    Push(c, 0x347322u);  // 005029F2 push 0x347322
    c.eax = R32(c.fs_base);  // 005029F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005029FD push eax
    W32(c.fs_base, c.esp);  // 005029FE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00502A05 push ecx
    CallAt(c, 0x004FD4A0, 0x00502A0B);  // 00502A06 call 0x004FD4A0
    Push(c, 0x800E54u);  // 00502A0B push 0x800E54
    c.ecx = c.esp + 0x4u;  // 00502A10 lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x00502A19);  // 00502A14 call 0x0011EB50
    c.eax = R32(c.esp);  // 00502A19 mov eax, [esp]
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 00502A1E mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 00502A26 jz 0x00502A2D
        c.eax = c.eax + 0x6u;  // 00502A28 add eax, 0x06
        goto loc_00502A2F;  // 00502A2B jmp 0x00502A2F
    }
    c.eax = 0u;  // 00502A2D xor eax, eax
loc_00502A2F:
    Push(c, c.eax);  // 00502A2F push eax
    CallAt(c, R32(0x922320u), 0x00502A36);  // 00502A30 call [0x00922320]
    c.esp = c.esp + 0x4u;  // 00502A36 add esp, 0x04
    c.ecx = c.esp;  // 00502A39 lea ecx, [esp]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 00502A3C mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00502A49);  // 00502A44 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 00502A49 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 00502A4D mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00502A54 add esp, 0x10
    return Ret(c);  // 00502A57 ret
}

// BroLvl_kasspass_RandomThreadImport (00502F30): a random check (0x922188), then a thread import; calls Scr_AddThreadImport; the script interface's 0x922188
void BroLvl_kasspass_RandomThreadImport(X86Context& c) {
    Push(c, c.esi);  // 00502F30 push esi
    c.esi = R32(c.esp + 0x8u);  // 00502F31 mov esi, [esp+0x08]
    Push(c, 0x6730AE8u);  // 00502F35 push 0x6730AE8
    Push(c, c.esi);  // 00502F3A push esi
    CallAt(c, R32(0x922188u), 0x00502F41);  // 00502F3B call [0x00922188]
    c.esp = c.esp + 0x4u;  // 00502F41 add esp, 0x04
    c.eax = c.esp;  // 00502F44 mov eax, esp
    Push(c, 0x4F1160u);  // 00502F46 push 0x4F1160
    Push(c, 0x0u);  // 00502F4B push 0x00
    Push(c, 0x0u);  // 00502F4D push 0x00
    Push(c, 0x0u);  // 00502F4F push 0x00
    Push(c, 0x0u);  // 00502F51 push 0x00
    W32(c.eax, c.esi);  // 00502F53 mov [eax], esi
    CallAt(c, 0x0011A910, 0x00502F5A);  // 00502F55 call 0x0011A910
    c.esp = c.esp + 0x14u;  // 00502F5A add esp, 0x14
    c.eax = c.esp;  // 00502F5D mov eax, esp
    Push(c, 0x4F12D0u);  // 00502F5F push 0x4F12D0
    Push(c, 0x0u);  // 00502F64 push 0x00
    Push(c, 0x0u);  // 00502F66 push 0x00
    Push(c, 0x0u);  // 00502F68 push 0x00
    Push(c, 0x0u);  // 00502F6A push 0x00
    W32(c.eax, c.esi);  // 00502F6C mov [eax], esi
    CallAt(c, 0x0011A910, 0x00502F73);  // 00502F6E call 0x0011A910
    c.esp = c.esp + 0x18u;  // 00502F73 add esp, 0x18
    c.esi = Pop(c);  // 00502F76 pop esi
    return Ret(c);  // 00502F77 ret
}

// BroLvl_kasspass_StartThreadsLoop (005030FD): a piece of FUN_00503080 (+0x7D); a thread started for each entity of the array (0x922D14, 0x922E0C, 0x922928, 0x92216C); calls DynArray_Resize, Scr_Free; the script interface's 0x922D14, 0x922E0C, 0x922928, 0x92216C; a loop
void BroLvl_kasspass_StartThreadsLoop(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = c.ecx;  // 005030FD lea ecx, [ecx]
loc_00503100:
    c.ebp = c.esi - 0x1u;  // 00503100 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 00503105 jnb 0x00503110
        c.edx = R32(c.esp + 0x14u);  // 00503107 mov edx, [esp+0x14]
        c.eax = c.edi + c.edx * 1;  // 0050310B lea eax, [edi+edx*1]
        goto loc_00503125;  // 0050310E jmp 0x00503125
    }
    c.eax = c.esi + 0x3u;  // 00503110 lea eax, [esi+0x03]
    Push(c, c.eax);  // 00503113 push eax
    Push(c, c.esi);  // 00503114 push esi
    c.ecx = c.esp + 0x1Cu;  // 00503115 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x0050311E);  // 00503119 call 0x00015A90
    c.ecx = R32(c.esp + 0x14u);  // 0050311E mov ecx, [esp+0x14]
    c.eax = c.edi + c.ecx * 1;  // 00503122 lea eax, [edi+ecx*1]
loc_00503125:
    c.edx = R32(c.eax);  // 00503125 mov edx, [eax]
    Push(c, 0x1u);  // 00503127 push 0x01
    Push(c, c.edx);  // 00503129 push edx
    CallAt(c, R32(0x922D14u), 0x00503130);  // 0050312A call [0x00922D14]
    c.eax = R32(c.esp + 0x24u);  // 00503130 mov eax, [esp+0x24]
    c.esp = c.esp + 0x8u;  // 00503134 add esp, 0x08
    if (c.ebp < c.eax) {  // 00503139 jnb 0x00503143
        c.eax = R32(c.esp + 0x14u);  // 0050313B mov eax, [esp+0x14]
        c.eax = c.eax + c.edi;  // 0050313F add eax, edi
        goto loc_00503158;  // 00503141 jmp 0x00503158
    }
    c.ecx = c.esi + 0x3u;  // 00503143 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00503146 push ecx
    Push(c, c.esi);  // 00503147 push esi
    c.ecx = c.esp + 0x1Cu;  // 00503148 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x00503151);  // 0050314C call 0x00015A90
    c.edx = R32(c.esp + 0x14u);  // 00503151 mov edx, [esp+0x14]
    c.eax = c.edi + c.edx * 1;  // 00503155 lea eax, [edi+edx*1]
loc_00503158:
    c.eax = R32(c.eax);  // 00503158 mov eax, [eax]
    Push(c, 0x1u);  // 0050315A push 0x01
    Push(c, c.eax);  // 0050315C push eax
    CallAt(c, R32(0x922E0Cu), 0x00503163);  // 0050315D call [0x00922E0C]
    c.eax = R32(c.esp + 0x24u);  // 00503163 mov eax, [esp+0x24]
    c.esp = c.esp + 0x8u;  // 00503167 add esp, 0x08
    if (c.ebp < c.eax) {  // 0050316C jnb 0x00503177
        c.ecx = R32(c.esp + 0x14u);  // 0050316E mov ecx, [esp+0x14]
        c.eax = c.edi + c.ecx * 1;  // 00503172 lea eax, [edi+ecx*1]
        goto loc_0050318B;  // 00503175 jmp 0x0050318B
    }
    c.edx = c.esi + 0x3u;  // 00503177 lea edx, [esi+0x03]
    Push(c, c.edx);  // 0050317A push edx
    Push(c, c.esi);  // 0050317B push esi
    c.ecx = c.esp + 0x1Cu;  // 0050317C lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x00503185);  // 00503180 call 0x00015A90
    c.eax = R32(c.esp + 0x14u);  // 00503185 mov eax, [esp+0x14]
    c.eax = c.eax + c.edi;  // 00503189 add eax, edi
loc_0050318B:
    c.ebp = R32(c.eax);  // 0050318B mov ebp, [eax]
    Push(c, 0xCu);  // 0050318D push 0x0C
    CallAt(c, R32(0x922928u), 0x00503195);  // 0050318F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00503195 add esp, 0x04
    if (c.eax != c.ebx) {  // 0050319A jz 0x005031AE
        W32(c.eax, 0x7F5BA0u);  // 0050319C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4EDE40u);  // 005031A2 mov dword ptr [eax+0x04], 0x4EDE40
        W32(c.eax + 0x8u, c.ebp);  // 005031A9 mov [eax+0x08], ebp
        goto loc_005031B0;  // 005031AC jmp 0x005031B0
    }
    c.eax = 0u;  // 005031AE xor eax, eax
loc_005031B0:
    Push(c, c.ebx);  // 005031B0 push ebx
    Push(c, c.eax);  // 005031B1 push eax
    Push(c, c.ebp);  // 005031B2 push ebp
    Push(c, c.ebx);  // 005031B3 push ebx
    Push(c, c.ebx);  // 005031B4 push ebx
    Push(c, c.ebx);  // 005031B5 push ebx
    CallAt(c, R32(0x92216Cu), 0x005031BC);  // 005031B6 call [0x0092216C]
    c.ecx = R32(c.esp + 0x34u);  // 005031BC mov ecx, [esp+0x34]
    c.esp = c.esp + 0x18u;  // 005031C0 add esp, 0x18
    c.esi = c.esi + 1u;  // 005031C3 inc esi
    c.eax = 0u;  // 005031C4 xor eax, eax
    c.edi = c.edi + 0x4u;  // 005031C6 add edi, 0x04
    c.edx = c.esi - 0x1u;  // 005031C9 lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 005031CE setl al
    if (c.eax != c.ebx) goto loc_00503100;  // 005031D3 jnz 0x00503100
    c.edi = Pop(c);  // 005031D9 pop edi
    c.esi = Pop(c);  // 005031DA pop esi
    c.ebp = Pop(c);  // 005031DB pop ebp
    c.eax = R32(c.esp + 0x8u);  // 005031DC mov eax, [esp+0x08]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 005031E2 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    c.ebx = Pop(c);  // 005031EA pop ebx
    if (ua != ub) {  // 005031EB jz 0x005031F6
        Push(c, c.eax);  // 005031ED push eax
        CallAt(c, 0x002F5E10, 0x005031F3);  // 005031EE call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005031F3 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x10u);  // 005031F6 mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 005031FA mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 00503201 add esp, 0x1C
    return Ret(c);  // 00503204 ret
}

// BroLvl_kasspass_AxisCall922D14 (00503210): 0x922D14 on each of the axis team's entities; the texts axis; calls ScriptString_FromText, ScriptString_Release, DynArray_Resize, Scr_Free; the script interface's 0x9223D0, 0x922D14; a loop; an SEH frame
void BroLvl_kasspass_AxisCall922D14(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00503210 push 0xFFFFFFFF
    Push(c, 0x3473B2u);  // 00503212 push 0x3473B2
    c.eax = R32(c.fs_base);  // 00503217 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0050321D push eax
    W32(c.fs_base, c.esp);  // 0050321E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 00503225 sub esp, 0x10
    Push(c, c.ebx);  // 00503228 push ebx
    c.ebx = 0u;  // 00503229 xor ebx, ebx
    Push(c, c.esi);  // 0050322B push esi
    W32(c.esp + 0xCu, c.ebx);  // 0050322C mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 00503230 mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 00503234 mov [esp+0x14], ebx
    Push(c, 0x83208Cu);  // 00503238 push 0x83208C
    c.ecx = c.esp + 0xCu;  // 0050323D lea ecx, [esp+0x0C]
    W32(c.esp + 0x24u, c.ebx);  // 00503241 mov [esp+0x24], ebx
    CallAt(c, 0x0011EB50, 0x0050324A);  // 00503245 call 0x0011EB50
    c.eax = c.esp + 0x8u;  // 0050324A lea eax, [esp+0x08]
    Push(c, c.eax);  // 0050324E push eax
    c.ecx = c.esp + 0x10u;  // 0050324F lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00503253 push ecx
    W8(c.esp + 0x28u, uint8_t(0x1u));  // 00503254 mov byte ptr [esp+0x28], 0x01
    CallAt(c, R32(0x9223D0u), 0x0050325F);  // 00503259 call [0x009223D0]
    c.esp = c.esp + 0x8u;  // 0050325F add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 00503262 lea ecx, [esp+0x08]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 00503266 mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x0050326F);  // 0050326A call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 0050326F mov ecx, [esp+0x14]
    c.eax = 0u;  // 00503273 xor eax, eax
    c.esi = 0u;  // 00503275 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 00503279 setnle al
    if (c.eax == c.ebx) goto loc_005032B9;  // 0050327E jz 0x005032B9
loc_00503280:
    if (c.esi >= c.ecx) {  // 00503282 jb 0x00503295
        c.eax = c.esi + 0x1u;  // 00503284 lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 00503287 lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 0050328A push ecx
        Push(c, c.eax);  // 0050328B push eax
        c.ecx = c.esp + 0x14u;  // 0050328C lea ecx, [esp+0x14]
        CallAt(c, 0x00015A90, 0x00503295);  // 00503290 call 0x00015A90
    }
    c.edx = R32(c.esp + 0xCu);  // 00503295 mov edx, [esp+0x0C]
    c.eax = c.edx + c.esi * 4;  // 00503299 lea eax, [edx+esi*4]
    c.eax = R32(c.eax);  // 0050329C mov eax, [eax]
    Push(c, c.ebx);  // 0050329E push ebx
    Push(c, c.eax);  // 0050329F push eax
    CallAt(c, R32(0x922D14u), 0x005032A6);  // 005032A0 call [0x00922D14]
    c.ecx = R32(c.esp + 0x1Cu);  // 005032A6 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x8u;  // 005032AA add esp, 0x08
    c.esi = c.esi + 1u;  // 005032AD inc esi
    c.eax = 0u;  // 005032AE xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 005032B2 setl al
    if (c.eax != c.ebx) goto loc_00503280;  // 005032B7 jnz 0x00503280
loc_005032B9:
    c.eax = R32(c.esp + 0xCu);  // 005032B9 mov eax, [esp+0x0C]
    c.esi = Pop(c);  // 005032BD pop esi
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 005032C0 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    c.ebx = Pop(c);  // 005032C8 pop ebx
    if (ua != ub) {  // 005032C9 jz 0x005032D4
        Push(c, c.eax);  // 005032CB push eax
        CallAt(c, 0x002F5E10, 0x005032D1);  // 005032CC call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005032D1 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x10u);  // 005032D4 mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 005032D8 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 005032DF add esp, 0x1C
    return Ret(c);  // 005032E2 ret
}

// BroLvl_kasspass_RandomArrayPick (00503470): a random entry of an array picked (0x92222C); calls DynArray_Resize; the script interface's 0x92222C; a loop
void BroLvl_kasspass_RandomArrayPick(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x10u;  // 00503470 sub esp, 0x10
    Push(c, c.ebx);  // 00503473 push ebx
    Push(c, c.esi);  // 00503474 push esi
    Push(c, 0xAu);  // 00503475 push 0x0A
    CallAt(c, R32(0x92222Cu), 0x0050347D);  // 00503477 call [0x0092222C]
    c.esi = R32(c.esp + 0x20u);  // 0050347D mov esi, [esp+0x20]
    c.ebx = R32(c.esi + 0x8u);  // 00503481 mov ebx, [esi+0x08]
    c.eax = c.eax + 0x3u;  // 00503484 add eax, 0x03
    c.esp = c.esp + 0x4u;  // 00503487 add esp, 0x04
    ua = c.eax;
    W32(c.esp + 0x10u, c.ebx);  // 0050348C mov [esp+0x10], ebx
    if (int32_t(ua) <= 0) goto loc_0050354C;  // 00503490 jle 0x0050354C
    Push(c, c.ebp);  // 00503496 push ebp
    Push(c, c.edi);  // 00503497 push edi
    W32(c.esp + 0x14u, c.eax);  // 00503498 mov [esp+0x14], eax
    goto loc_005034A2;  // 0050349C jmp 0x005034A2
loc_0050349E:
    c.ebx = R32(c.esp + 0x18u);  // 0050349E mov ebx, [esp+0x18]
loc_005034A2:
    Push(c, c.ebx);  // 005034A2 push ebx
    CallAt(c, R32(0x92222Cu), 0x005034A9);  // 005034A3 call [0x0092222C]
    Push(c, c.ebx);  // 005034A9 push ebx
    c.edi = c.eax;  // 005034AA mov edi, eax
    CallAt(c, R32(0x92222Cu), 0x005034B2);  // 005034AC call [0x0092222C]
    c.ebx = c.eax;  // 005034B2 mov ebx, eax
    c.eax = R32(c.esi + 0x8u);  // 005034B4 mov eax, [esi+0x08]
    c.esp = c.esp + 0x8u;  // 005034B7 add esp, 0x08
    if (c.edi >= c.eax) {  // 005034BC jb 0x005034CD
        c.eax = c.edi + 0x4u;  // 005034BE lea eax, [edi+0x04]
        Push(c, c.eax);  // 005034C1 push eax
        c.ecx = c.edi + 0x1u;  // 005034C2 lea ecx, [edi+0x01]
        Push(c, c.ecx);  // 005034C5 push ecx
        c.ecx = c.esi;  // 005034C6 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005034CD);  // 005034C8 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005034CD mov eax, [esi]
    ua = c.ebx; ub = R32(c.esi + 0x8u);
    c.edx = R32(c.eax + c.edi * 4);  // 005034D2 mov edx, [eax+edi*4]
    c.ebp = c.edi * 4;  // 005034D5 lea ebp, [edi*4]
    W32(c.esp + 0x1Cu, c.edx);  // 005034DC mov [esp+0x1C], edx
    if (ua >= ub) {  // 005034E0 jb 0x005034F3
        c.eax = c.ebx + 0x4u;  // 005034E2 lea eax, [ebx+0x04]
        Push(c, c.eax);  // 005034E5 push eax
        c.ecx = c.ebx + 0x1u;  // 005034E6 lea ecx, [ebx+0x01]
        Push(c, c.ecx);  // 005034E9 push ecx
        c.ecx = c.esi;  // 005034EA mov ecx, esi
        CallAt(c, 0x00015A90, 0x005034F1);  // 005034EC call 0x00015A90
        c.eax = R32(c.esi);  // 005034F1 mov eax, [esi]
    }
    c.ecx = c.ebx * 4;  // 005034F3 lea ecx, [ebx*4]
    W32(c.esp + 0x24u, c.ecx);  // 005034FA mov [esp+0x24], ecx
    c.ecx = c.ecx + c.eax;  // 005034FE add ecx, eax
    W32(c.esp + 0x10u, c.ecx);  // 00503500 mov [esp+0x10], ecx
    if (c.edi >= R32(c.esi + 0x8u)) {  // 00503507 jb 0x00503518
        c.edx = c.edi + 0x4u;  // 00503509 lea edx, [edi+0x04]
        Push(c, c.edx);  // 0050350C push edx
        c.edi = c.edi + 1u;  // 0050350D inc edi
        Push(c, c.edi);  // 0050350E push edi
        c.ecx = c.esi;  // 0050350F mov ecx, esi
        CallAt(c, 0x00015A90, 0x00503516);  // 00503511 call 0x00015A90
        c.eax = R32(c.esi);  // 00503516 mov eax, [esi]
    }
    c.ecx = R32(c.esp + 0x10u);  // 00503518 mov ecx, [esp+0x10]
    c.edx = R32(c.ecx);  // 0050351C mov edx, [ecx]
    c.eax = c.eax + c.ebp;  // 0050351E add eax, ebp
    W32(c.eax, c.edx);  // 00503520 mov [eax], edx
    if (c.ebx >= R32(c.esi + 0x8u)) {  // 00503525 jb 0x00503534
        c.eax = c.ebx + 0x4u;  // 00503527 lea eax, [ebx+0x04]
        Push(c, c.eax);  // 0050352A push eax
        c.ebx = c.ebx + 1u;  // 0050352B inc ebx
        Push(c, c.ebx);  // 0050352C push ebx
        c.ecx = c.esi;  // 0050352D mov ecx, esi
        CallAt(c, 0x00015A90, 0x00503534);  // 0050352F call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00503534 mov eax, [esi]
    c.eax = c.eax + R32(c.esp + 0x24u);  // 00503536 add eax, [esp+0x24]
    c.ecx = R32(c.esp + 0x1Cu);  // 0050353A mov ecx, [esp+0x1C]
    W32(c.eax, c.ecx);  // 0050353E mov [eax], ecx
    W32(c.esp + 0x14u, R32(c.esp + 0x14u) - 1u);  // 00503540 dec [esp+0x14]
    if (R32(c.esp + 0x14u) != 0) goto loc_0050349E;  // 00503544 jnz 0x0050349E
    c.edi = Pop(c);  // 0050354A pop edi
    c.ebp = Pop(c);  // 0050354B pop ebp
loc_0050354C:
    c.esi = Pop(c);  // 0050354C pop esi
    c.ebx = Pop(c);  // 0050354D pop ebx
    c.esp = c.esp + 0x10u;  // 0050354E add esp, 0x10
    return Ret(c);  // 00503551 ret
}

// BroLvl_kasspass_Event9PanzerIV_Thread (005060B0): a piece of BroLvl_kasserine_pass_Event9PanzerIV (+0x630); a thread started with the entity's name; calls ScrHandle_GetString2B48, Scr_StartThread_ent_str_PROLOGUE, ScriptString_Release; an SEH frame
void BroLvl_kasspass_Event9PanzerIV_Thread(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 005060B0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 005060B6 push 0xFFFFFFFF
    Push(c, 0x3476BFu);  // 005060B8 push 0x3476BF
    Push(c, c.eax);  // 005060BD push eax
    c.eax = R32(0x921DBCu);  // 005060BE mov eax, [0x00921DBC]
    W32(c.fs_base, c.esp);  // 005060C3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 005060CA sub esp, 0x08
    ua = c.eax;
    Push(c, c.esi);  // 005060CF push esi
    if (ua != 0) {  // 005060D0 jz 0x005060D7
        c.esi = c.eax + 0x4u;  // 005060D2 lea esi, [eax+0x04]
        goto loc_005060D9;  // 005060D5 jmp 0x005060D9
    }
    c.esi = 0u;  // 005060D7 xor esi, esi
loc_005060D9:
    c.eax = c.esp + 0x4u;  // 005060D9 lea eax, [esp+0x04]
    Push(c, c.eax);  // 005060DD push eax
    c.ecx = c.esp + 0x20u;  // 005060DE lea ecx, [esp+0x20]
    CallAt(c, 0x00119E50, 0x005060E7);  // 005060E2 call 0x00119E50
    Push(c, c.eax);  // 005060E7 push eax
    Push(c, c.ecx);  // 005060E8 push ecx
    c.ecx = R32(c.esi);  // 005060E9 mov ecx, [esi]
    c.eax = c.esp;  // 005060EB mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 005060ED mov [esp+0x10], esp
    Push(c, 0x4F6C70u);  // 005060F1 push 0x4F6C70
    Push(c, 0x0u);  // 005060F6 push 0x00
    Push(c, 0x0u);  // 005060F8 push 0x00
    Push(c, 0x0u);  // 005060FA push 0x00
    Push(c, 0x0u);  // 005060FC push 0x00
    W32(c.esp + 0x30u, 0x0u);  // 005060FE mov dword ptr [esp+0x30], 0x00
    W32(c.eax, c.ecx);  // 00506106 mov [eax], ecx
    CallAt(c, 0x0045A7C0, 0x0050610D);  // 00506108 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 0050610D add esp, 0x1C
    c.ecx = c.esp + 0x4u;  // 00506110 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 00506114 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00506121);  // 0050611C call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 00506121 mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 00506125 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0050612C pop esi
    c.esp = c.esp + 0x14u;  // 0050612D add esp, 0x14
    return Ret(c);  // 00506130 ret
}

// BroLvl_kasspass_Molloy1761Engineers_Tail (00507810): a piece of BroLvl_kasserine_pass_Molloy1761Engineers (+0x7A0); a random pick, 0x922B94 and threads; calls Scr_AddThreadImport, Scr_StartThread_ent_i_PROLOGUE; the script interface's 0x92222C, 0x922B94
void BroLvl_kasspass_Molloy1761Engineers_Tail(X86Context& c) {
    Push(c, c.esi);  // 00507810 push esi
    Push(c, 0x3E8u);  // 00507811 push 0x3E8
    CallAt(c, R32(0x92222Cu), 0x0050781C);  // 00507816 call [0x0092222C]
    c.esi = R32(c.esp + 0xCu);  // 0050781C mov esi, [esp+0x0C]
    c.eax = c.eax + 0x1F4u;  // 00507820 add eax, 0x1F4
    Push(c, c.eax);  // 00507825 push eax
    Push(c, c.esi);  // 00507826 push esi
    CallAt(c, R32(0x922B94u), 0x0050782D);  // 00507827 call [0x00922B94]
    c.esp = c.esp + 0x8u;  // 0050782D add esp, 0x08
    c.eax = c.esp;  // 00507830 mov eax, esp
    Push(c, 0x14D0A0u);  // 00507832 push 0x14D0A0
    Push(c, 0x0u);  // 00507837 push 0x00
    Push(c, 0x0u);  // 00507839 push 0x00
    Push(c, 0x0u);  // 0050783B push 0x00
    Push(c, 0x0u);  // 0050783D push 0x00
    W32(c.eax, c.esi);  // 0050783F mov [eax], esi
    CallAt(c, 0x0011A910, 0x00507846);  // 00507841 call 0x0011A910
    c.esp = c.esp + 0x14u;  // 00507846 add esp, 0x14
    c.eax = c.esp;  // 00507849 mov eax, esp
    Push(c, 0x4FA950u);  // 0050784B push 0x4FA950
    Push(c, 0x0u);  // 00507850 push 0x00
    Push(c, 0x0u);  // 00507852 push 0x00
    Push(c, 0x0u);  // 00507854 push 0x00
    Push(c, 0x0u);  // 00507856 push 0x00
    W32(c.eax, c.esi);  // 00507858 mov [eax], esi
    CallAt(c, 0x0011A910, 0x0050785F);  // 0050785A call 0x0011A910
    c.esp = c.esp + 0x14u;  // 0050785F add esp, 0x14
    c.eax = c.esp;  // 00507862 mov eax, esp
    Push(c, 0x4F3380u);  // 00507864 push 0x4F3380
    Push(c, 0x0u);  // 00507869 push 0x00
    Push(c, 0x0u);  // 0050786B push 0x00
    Push(c, 0x0u);  // 0050786D push 0x00
    Push(c, 0x0u);  // 0050786F push 0x00
    W32(c.eax, c.esi);  // 00507871 mov [eax], esi
    CallAt(c, 0x0011A910, 0x00507878);  // 00507873 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 00507878 add esp, 0x18
    c.eax = c.esp + 0x8u;  // 0050787B lea eax, [esp+0x08]
    Push(c, c.eax);  // 0050787F push eax
    Push(c, c.ecx);  // 00507880 push ecx
    c.eax = c.esp;  // 00507881 mov eax, esp
    Push(c, 0x134A90u);  // 00507883 push 0x134A90
    Push(c, 0x0u);  // 00507888 push 0x00
    Push(c, 0x0u);  // 0050788A push 0x00
    Push(c, 0x0u);  // 0050788C push 0x00
    Push(c, 0x0u);  // 0050788E push 0x00
    W32(c.esp + 0x24u, 0x1u);  // 00507890 mov dword ptr [esp+0x24], 0x01
    W32(c.eax, c.esi);  // 00507898 mov [eax], esi
    CallAt(c, 0x0045A680, 0x0050789F);  // 0050789A call 0x0045A680
    c.esp = c.esp + 0x1Cu;  // 0050789F add esp, 0x1C
    c.esi = Pop(c);  // 005078A2 pop esi
    return Ret(c);  // 005078A3 ret
}

// BroLvl_kasspass_SetHealthThread (005078B0): BroScr_SetHealthByDifficulty_KASSPASS, then a thread import; calls BroScr_SetHealthByDifficulty_KASSPASS, Scr_AddThreadImport
void BroLvl_kasspass_SetHealthThread(X86Context& c) {
    Push(c, c.esi);  // 005078B0 push esi
    c.esi = R32(c.esp + 0x8u);  // 005078B1 mov esi, [esp+0x08]
    Push(c, c.ecx);  // 005078B5 push ecx
    c.eax = c.esp;  // 005078B6 mov eax, esp
    W32(c.eax, c.esi);  // 005078B8 mov [eax], esi
    CallAt(c, 0x004FA680, 0x005078BF);  // 005078BA call 0x004FA680
    c.eax = c.esp;  // 005078BF mov eax, esp
    Push(c, 0x4FA830u);  // 005078C1 push 0x4FA830
    Push(c, 0x0u);  // 005078C6 push 0x00
    Push(c, 0x0u);  // 005078C8 push 0x00
    Push(c, 0x0u);  // 005078CA push 0x00
    Push(c, 0x0u);  // 005078CC push 0x00
    W32(c.eax, c.esi);  // 005078CE mov [eax], esi
    CallAt(c, 0x0011A910, 0x005078D5);  // 005078D0 call 0x0011A910
    c.esp = c.esp + 0x14u;  // 005078D5 add esp, 0x14
    c.eax = c.esp;  // 005078D8 mov eax, esp
    Push(c, 0x4F33E0u);  // 005078DA push 0x4F33E0
    Push(c, 0x0u);  // 005078DF push 0x00
    Push(c, 0x0u);  // 005078E1 push 0x00
    Push(c, 0x0u);  // 005078E3 push 0x00
    Push(c, 0x0u);  // 005078E5 push 0x00
    W32(c.eax, c.esi);  // 005078E7 mov [eax], esi
    CallAt(c, 0x0011A910, 0x005078EE);  // 005078E9 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 005078EE add esp, 0x18
    c.esi = Pop(c);  // 005078F1 pop esi
    return Ret(c);  // 005078F2 ret
}

// BroLvl_kasspass_DeleteAndThread (005087C0): a piece of FUN_005085a0 (+0x220); a thread import and the entity deleted (0x922540); calls Scr_AddThreadImport; the script interface's 0x922540; no return of its own (runs on or jumps on)
void BroLvl_kasspass_DeleteAndThread(X86Context& c) {
    c.eax = R32(0x921DBCu);  // 005087C0 mov eax, [0x00921DBC]
    if (c.eax != 0) {  // 005087C7 jz 0x005087CE
        c.eax = c.eax + 0x4u;  // 005087C9 add eax, 0x04
        goto loc_005087D0;  // 005087CC jmp 0x005087D0
    }
    c.eax = 0u;  // 005087CE xor eax, eax
loc_005087D0:
    c.eax = R32(c.eax);  // 005087D0 mov eax, [eax]
    Push(c, c.ecx);  // 005087D2 push ecx
    c.ecx = c.esp;  // 005087D3 mov ecx, esp
    Push(c, 0x4FE380u);  // 005087D5 push 0x4FE380
    Push(c, 0x0u);  // 005087DA push 0x00
    Push(c, 0x0u);  // 005087DC push 0x00
    Push(c, 0x0u);  // 005087DE push 0x00
    Push(c, 0x0u);  // 005087E0 push 0x00
    W32(c.ecx, c.eax);  // 005087E2 mov [ecx], eax
    CallAt(c, 0x0011A910, 0x005087E9);  // 005087E4 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 005087E9 add esp, 0x18
    return Jump(c, R32(0x922540u));  // 005087EC jmp [0x00922540]
}

// BroLvl_kasspass_SpawnPlanesEnd (00508890): a piece of FUN_005085a0 (+0x2F0); ends on kasserine_pass_ev1::SpawnPlanes (0x9221C0) and a thread import; the texts kasserine_pass_ev1::SpawnPlanes; calls Scr_HashName, Scr_AddThreadImport; the script interface's 0x9221C0
void BroLvl_kasspass_SpawnPlanesEnd(X86Context& c) {
    Push(c, c.ecx);  // 00508890 push ecx
    c.eax = c.esp;  // 00508891 lea eax, [esp]
    Push(c, 0x801368u);  // 00508894 push 0x801368
    Push(c, c.eax);  // 00508899 push eax
    CallAt(c, 0x0011D890, 0x0050889F);  // 0050889A call 0x0011D890
    c.eax = R32(c.eax);  // 0050889F mov eax, [eax]
    c.ecx = R32(c.esp + 0x10u);  // 005088A1 mov ecx, [esp+0x10]
    Push(c, c.eax);  // 005088A5 push eax
    Push(c, 0xE2A210CFu);  // 005088A6 push 0xE2A210CF
    Push(c, c.ecx);  // 005088AB push ecx
    CallAt(c, R32(0x9221C0u), 0x005088B2);  // 005088AC call [0x009221C0]
    c.eax = R32(0x921DBCu);  // 005088B2 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x14u;  // 005088B7 add esp, 0x14
    if (c.eax != 0) {  // 005088BC jz 0x005088C3
        c.eax = c.eax + 0x4u;  // 005088BE add eax, 0x04
        goto loc_005088C5;  // 005088C1 jmp 0x005088C5
    }
    c.eax = 0u;  // 005088C3 xor eax, eax
loc_005088C5:
    c.edx = R32(c.eax);  // 005088C5 mov edx, [eax]
    Push(c, c.ecx);  // 005088C7 push ecx
    c.ecx = c.esp;  // 005088C8 mov ecx, esp
    Push(c, 0x4FEC00u);  // 005088CA push 0x4FEC00
    Push(c, 0x0u);  // 005088CF push 0x00
    Push(c, 0x0u);  // 005088D1 push 0x00
    Push(c, 0x0u);  // 005088D3 push 0x00
    Push(c, 0x0u);  // 005088D5 push 0x00
    W32(c.ecx, c.edx);  // 005088D7 mov [ecx], edx
    CallAt(c, 0x0011A910, 0x005088DE);  // 005088D9 call 0x0011A910
    c.esp = c.esp + 0x1Cu;  // 005088DE add esp, 0x1C
    return Ret(c);  // 005088E1 ret
}

// Bro_kasserine_pass_ev5__TrigCantDoAnythingWithThatArmor (00509B50): the texts kasserine_pass_ev5::TrigCantDoAnythingWithThatArmor; calls Scr_HashName, Scr_AddThreadImport; the script interface's 0x9221C0
void Bro_kasserine_pass_ev5__TrigCantDoAnythingWithThatArmor(X86Context& c) {
    c.ecx = R32(0x921DBCu);  // 00509B50 mov ecx, [0x00921DBC]
    c.eax = R32(c.esp + 0x8u);  // 00509B56 mov eax, [esp+0x08]
    if (c.eax != R32(c.ecx + 0x848u)) goto loc_00509BB3;  // 00509B60 jnz 0x00509BB3
    c.edx = c.esp + 0x8u;  // 00509B62 lea edx, [esp+0x08]
    Push(c, 0x801448u);  // 00509B66 push 0x801448
    Push(c, c.edx);  // 00509B6B push edx
    CallAt(c, 0x0011D890, 0x00509B71);  // 00509B6C call 0x0011D890
    c.eax = R32(c.eax);  // 00509B71 mov eax, [eax]
    Push(c, c.eax);  // 00509B73 push eax
    c.eax = R32(c.esp + 0x10u);  // 00509B74 mov eax, [esp+0x10]
    Push(c, 0xE2A210CFu);  // 00509B78 push 0xE2A210CF
    Push(c, c.eax);  // 00509B7D push eax
    CallAt(c, R32(0x9221C0u), 0x00509B84);  // 00509B7E call [0x009221C0]
    c.eax = R32(0x921DBCu);  // 00509B84 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x14u;  // 00509B89 add esp, 0x14
    if (c.eax != 0) {  // 00509B8E jz 0x00509B95
        c.eax = c.eax + 0x4u;  // 00509B90 add eax, 0x04
        goto loc_00509B97;  // 00509B93 jmp 0x00509B97
    }
    c.eax = 0u;  // 00509B95 xor eax, eax
loc_00509B97:
    c.edx = R32(c.eax);  // 00509B97 mov edx, [eax]
    Push(c, c.ecx);  // 00509B99 push ecx
    c.ecx = c.esp;  // 00509B9A mov ecx, esp
    Push(c, 0x503000u);  // 00509B9C push 0x503000
    Push(c, 0x0u);  // 00509BA1 push 0x00
    Push(c, 0x0u);  // 00509BA3 push 0x00
    Push(c, 0x0u);  // 00509BA5 push 0x00
    Push(c, 0x0u);  // 00509BA7 push 0x00
    W32(c.ecx, c.edx);  // 00509BA9 mov [ecx], edx
    CallAt(c, 0x0011A910, 0x00509BB0);  // 00509BAB call 0x0011A910
    c.esp = c.esp + 0x18u;  // 00509BB0 add esp, 0x18
loc_00509BB3:
    return Ret(c);  // 00509BB3 ret
}

// Scr_StartThread_ent_KASSPASS_2 (00509EE0): calls Scr_GetArgStrings, DynArray_Resize, Scr_Free, ScriptString_Release; the script interface's 0x922928, 0x92216C; a loop; an SEH frame
void Scr_StartThread_ent_KASSPASS_2(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00509EE0 push 0xFFFFFFFF
    Push(c, 0x3479E7u);  // 00509EE2 push 0x3479E7
    c.eax = R32(c.fs_base);  // 00509EE7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00509EED push eax
    W32(c.fs_base, c.esp);  // 00509EEE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00509EF5 sub esp, 0x0C
    Push(c, c.ebx);  // 00509EF8 push ebx
    Push(c, c.esi);  // 00509EF9 push esi
    c.ebx = 0u;  // 00509EFA xor ebx, ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 00509EFC mov [esp+0x1C], ebx
    W32(c.esp + 0x8u, c.ebx);  // 00509F00 mov [esp+0x08], ebx
    W32(c.esp + 0xCu, c.ebx);  // 00509F04 mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 00509F08 mov [esp+0x10], ebx
    Push(c, c.ebx);  // 00509F0C push ebx
    c.ecx = c.esp + 0xCu;  // 00509F0D lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00509F11 push ecx
    c.eax = 0x2D36ED4Eu;  // 00509F12 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 00509F17 push eax
    c.edx = c.esp + 0x30u;  // 00509F18 lea edx, [esp+0x30]
    Push(c, c.edx);  // 00509F1C push edx
    W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 00509F1D mov byte ptr [esp+0x2C], 0x01
    CallAt(c, 0x0011F5D0, 0x00509F27);  // 00509F22 call 0x0011F5D0
    c.ecx = R32(c.esp + 0x20u);  // 00509F27 mov ecx, [esp+0x20]
    c.eax = 0u;  // 00509F2B xor eax, eax
    c.esp = c.esp + 0x10u;  // 00509F2D add esp, 0x10
    c.esi = 0u;  // 00509F30 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 00509F34 setnle al
    if (c.eax == c.ebx) goto loc_00509FAA;  // 00509F39 jz 0x00509FAA
    Push(c, c.edi);  // 00509F3B push edi
    c.esp = c.esp;  // 00509F3C lea esp, [esp]
loc_00509F40:
    if (c.esi < c.ecx) {  // 00509F42 jnb 0x00509F4D
        c.eax = R32(c.esp + 0xCu);  // 00509F44 mov eax, [esp+0x0C]
        c.eax = c.eax + c.esi * 4;  // 00509F48 lea eax, [eax+esi*4]
        goto loc_00509F65;  // 00509F4B jmp 0x00509F65
    }
    c.eax = c.esi + 0x1u;  // 00509F4D lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 00509F50 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 00509F53 push ecx
    Push(c, c.eax);  // 00509F54 push eax
    c.ecx = c.esp + 0x14u;  // 00509F55 lea ecx, [esp+0x14]
    CallAt(c, 0x00015A90, 0x00509F5E);  // 00509F59 call 0x00015A90
    c.edx = R32(c.esp + 0xCu);  // 00509F5E mov edx, [esp+0x0C]
    c.eax = c.edx + c.esi * 4;  // 00509F62 lea eax, [edx+esi*4]
loc_00509F65:
    c.edi = R32(c.eax);  // 00509F65 mov edi, [eax]
    Push(c, 0xCu);  // 00509F67 push 0x0C
    CallAt(c, R32(0x922928u), 0x00509F6F);  // 00509F69 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00509F6F add esp, 0x04
    if (c.eax != c.ebx) {  // 00509F74 jz 0x00509F88
        W32(c.eax, 0x7F5BA0u);  // 00509F76 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x503DC0u);  // 00509F7C mov dword ptr [eax+0x04], 0x503DC0
        W32(c.eax + 0x8u, c.edi);  // 00509F83 mov [eax+0x08], edi
        goto loc_00509F8A;  // 00509F86 jmp 0x00509F8A
    }
    c.eax = 0u;  // 00509F88 xor eax, eax
loc_00509F8A:
    Push(c, c.ebx);  // 00509F8A push ebx
    Push(c, c.eax);  // 00509F8B push eax
    Push(c, c.edi);  // 00509F8C push edi
    Push(c, c.ebx);  // 00509F8D push ebx
    Push(c, c.ebx);  // 00509F8E push ebx
    Push(c, c.ebx);  // 00509F8F push ebx
    CallAt(c, R32(0x92216Cu), 0x00509F96);  // 00509F90 call [0x0092216C]
    c.ecx = R32(c.esp + 0x2Cu);  // 00509F96 mov ecx, [esp+0x2C]
    c.esp = c.esp + 0x18u;  // 00509F9A add esp, 0x18
    c.esi = c.esi + 1u;  // 00509F9D inc esi
    c.eax = 0u;  // 00509F9E xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 00509FA2 setl al
    if (c.eax != c.ebx) goto loc_00509F40;  // 00509FA7 jnz 0x00509F40
    c.edi = Pop(c);  // 00509FA9 pop edi
loc_00509FAA:
    c.eax = R32(c.esp + 0x8u);  // 00509FAA mov eax, [esp+0x08]
    c.esi = Pop(c);  // 00509FAE pop esi
    W8(c.esp + 0x18u, uint8_t((c.ebx & 0xFF)));  // 00509FAF mov byte ptr [esp+0x18], bl
    ua = c.eax; ub = c.ebx;
    c.ebx = Pop(c);  // 00509FB5 pop ebx
    if (ua != ub) {  // 00509FB6 jz 0x00509FC1
        Push(c, c.eax);  // 00509FB8 push eax
        CallAt(c, 0x002F5E10, 0x00509FBE);  // 00509FB9 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00509FBE add esp, 0x04
    }
    c.ecx = c.esp + 0x1Cu;  // 00509FC1 lea ecx, [esp+0x1C]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 00509FC5 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00509FD2);  // 00509FCD call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 00509FD2 mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 00509FD6 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x18u;  // 00509FDD add esp, 0x18
    return Ret(c);  // 00509FE0 ret
}

// Scr_StartThread_ent_i_KASSPASS (0050BEF0): calls ScrHandle_GetString2C28, ScriptString_Release; the script interface's 0x9229E0, 0x922928, 0x92216C; an SEH frame
void Scr_StartThread_ent_i_KASSPASS(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0050BEF0 push 0xFFFFFFFF
    Push(c, 0x347B1Bu);  // 0050BEF2 push 0x347B1B
    c.eax = R32(c.fs_base);  // 0050BEF7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0050BEFD push eax
    W32(c.fs_base, c.esp);  // 0050BEFE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0050BF05 push ecx
    c.eax = R32(0x921DBCu);  // 0050BF06 mov eax, [0x00921DBC]
    ua = c.eax;
    Push(c, c.esi);  // 0050BF0D push esi
    Push(c, c.edi);  // 0050BF0E push edi
    if (ua != 0) {  // 0050BF0F jz 0x0050BF16
        c.esi = c.eax + 0x4u;  // 0050BF11 lea esi, [eax+0x04]
        goto loc_0050BF18;  // 0050BF14 jmp 0x0050BF18
    }
    c.esi = 0u;  // 0050BF16 xor esi, esi
loc_0050BF18:
    c.eax = c.esp + 0x8u;  // 0050BF18 lea eax, [esp+0x08]
    Push(c, c.eax);  // 0050BF1C push eax
    c.ecx = c.esp + 0x20u;  // 0050BF1D lea ecx, [esp+0x20]
    CallAt(c, 0x0011A0D0, 0x0050BF26);  // 0050BF21 call 0x0011A0D0
    c.eax = R32(c.eax);  // 0050BF26 mov eax, [eax]
    ua = c.eax;
    W32(c.esp + 0x14u, 0x0u);  // 0050BF2A mov dword ptr [esp+0x14], 0x00
    if (ua != 0) {  // 0050BF32 jz 0x0050BF39
        c.eax = c.eax + 0x6u;  // 0050BF34 add eax, 0x06
        goto loc_0050BF3B;  // 0050BF37 jmp 0x0050BF3B
    }
    c.eax = 0u;  // 0050BF39 xor eax, eax
loc_0050BF3B:
    Push(c, c.eax);  // 0050BF3B push eax
    CallAt(c, R32(0x9229E0u), 0x0050BF42);  // 0050BF3C call [0x009229E0]
    c.esi = R32(c.esi);  // 0050BF42 mov esi, [esi]
    Push(c, 0x10u);  // 0050BF44 push 0x10
    c.edi = c.eax;  // 0050BF46 mov edi, eax
    CallAt(c, R32(0x922928u), 0x0050BF4E);  // 0050BF48 call [0x00922928]
    c.esp = c.esp + 0x8u;  // 0050BF4E add esp, 0x08
    if (c.eax != 0) {  // 0050BF53 jz 0x0050BF6A
        W32(c.eax, 0x7F4A1Cu);  // 0050BF55 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x507A00u);  // 0050BF5B mov dword ptr [eax+0x04], 0x507A00
        W32(c.eax + 0x8u, c.esi);  // 0050BF62 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 0050BF65 mov [eax+0x0C], edi
        goto loc_0050BF6C;  // 0050BF68 jmp 0x0050BF6C
    }
    c.eax = 0u;  // 0050BF6A xor eax, eax
loc_0050BF6C:
    Push(c, 0x0u);  // 0050BF6C push 0x00
    Push(c, c.eax);  // 0050BF6E push eax
    Push(c, c.esi);  // 0050BF6F push esi
    Push(c, 0x0u);  // 0050BF70 push 0x00
    Push(c, 0x0u);  // 0050BF72 push 0x00
    Push(c, 0x0u);  // 0050BF74 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0050BF7C);  // 0050BF76 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0050BF7C add esp, 0x18
    c.ecx = c.esp + 0x8u;  // 0050BF7F lea ecx, [esp+0x08]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0050BF83 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0050BF90);  // 0050BF8B call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 0050BF90 mov ecx, [esp+0x0C]
    c.edi = Pop(c);  // 0050BF94 pop edi
    W32(c.fs_base, c.ecx);  // 0050BF95 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0050BF9C pop esi
    c.esp = c.esp + 0x10u;  // 0050BF9D add esp, 0x10
    return Ret(c);  // 0050BFA0 ret
}

// BroLvl_kasspass_CanyonDust_Loop (0050C11D): a piece of BroLvl_kasserine_pass_CanyonDust (+0x16D); the loop of BroLvl_kasserine_pass_CanyonDust: duststorm_heavy_lc played on each spot; the texts duststorm_heavy_lc; calls ScriptString_FromText, DynArray_Resize, ScriptString_Release, PtrArray_PushBack_ORAN, Scr_Free; the script interface's 0x9221DC; a loop
void BroLvl_kasspass_CanyonDust_Loop(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = c.ecx;  // 0050C11D lea ecx, [ecx]
loc_0050C120:
    Push(c, 0x7FCF50u);  // 0050C120 push 0x7FCF50
    c.ecx = c.esp + 0x48u;  // 0050C125 lea ecx, [esp+0x48]
    CallAt(c, 0x0011EB50, 0x0050C12E);  // 0050C129 call 0x0011EB50
    ua = c.esi; ub = R32(c.esp + 0x18u);
    W8(c.esp + 0x3Cu, uint8_t(0x3u));  // 0050C132 mov byte ptr [esp+0x3C], 0x03
    if (ua < ub) {  // 0050C137 jnb 0x0050C142
        c.ecx = R32(c.esp + 0x10u);  // 0050C139 mov ecx, [esp+0x10]
        c.eax = c.ecx + c.esi * 4;  // 0050C13D lea eax, [ecx+esi*4]
        goto loc_0050C15A;  // 0050C140 jmp 0x0050C15A
    }
    c.eax = c.esi + 0x1u;  // 0050C142 lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 0050C145 lea edx, [eax+0x03]
    Push(c, c.edx);  // 0050C148 push edx
    Push(c, c.eax);  // 0050C149 push eax
    c.ecx = c.esp + 0x18u;  // 0050C14A lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x0050C153);  // 0050C14E call 0x00015A90
    c.eax = R32(c.esp + 0x10u);  // 0050C153 mov eax, [esp+0x10]
    c.eax = c.eax + c.esi * 4;  // 0050C157 lea eax, [eax+esi*4]
loc_0050C15A:
    c.eax = R32(c.eax);  // 0050C15A mov eax, [eax]
    Push(c, c.ebx);  // 0050C15C push ebx
    Push(c, c.ebx);  // 0050C15D push ebx
    Push(c, c.ebx);  // 0050C15E push ebx
    c.ecx = c.esp + 0x50u;  // 0050C15F lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 0050C163 push ecx
    Push(c, c.eax);  // 0050C164 push eax
    CallAt(c, R32(0x9221DCu), 0x0050C16B);  // 0050C165 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0050C16B add esp, 0x14
    c.ecx = c.esp + 0x44u;  // 0050C16E lea ecx, [esp+0x44]
    c.edi = c.eax;  // 0050C172 mov edi, eax
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 0050C174 mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x0050C17D);  // 0050C178 call 0x0011D640
    c.ecx = R32(0x921DBCu);  // 0050C17D mov ecx, [0x00921DBC]
    c.edx = c.esp + 0xCu;  // 0050C183 lea edx, [esp+0x0C]
    c.ecx = c.ecx + 0x8B0u;  // 0050C187 add ecx, 0x8B0
    Push(c, c.edx);  // 0050C18D push edx
    W32(c.esp + 0x10u, c.edi);  // 0050C18E mov [esp+0x10], edi
    CallAt(c, 0x004B1370, 0x0050C197);  // 0050C192 call 0x004B1370
    c.edx = R32(c.esp + 0x18u);  // 0050C197 mov edx, [esp+0x18]
    c.esi = c.esi + 1u;  // 0050C19B inc esi
    c.eax = 0u;  // 0050C19C xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edx)) ? 1u : 0u);  // 0050C1A0 setl al
    if (c.eax != c.ebx) goto loc_0050C120;  // 0050C1A5 jnz 0x0050C120
    c.edi = Pop(c);  // 0050C1AB pop edi
    c.eax = R32(c.esp + 0xCu);  // 0050C1AC mov eax, [esp+0x0C]
    c.esi = Pop(c);  // 0050C1B0 pop esi
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 0050C1B3 mov dword ptr [esp+0x34], 0xFFFFFFFF
    c.ebx = Pop(c);  // 0050C1BB pop ebx
    if (ua != ub) {  // 0050C1BC jz 0x0050C1C7
        Push(c, c.eax);  // 0050C1BE push eax
        CallAt(c, 0x002F5E10, 0x0050C1C4);  // 0050C1BF call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0050C1C4 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x28u);  // 0050C1C7 mov ecx, [esp+0x28]
    W32(c.fs_base, c.ecx);  // 0050C1CB mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x34u;  // 0050C1D2 add esp, 0x34
    return Ret(c);  // 0050C1D5 ret
}

// BroLvl_kasspass_Event9Stuarts_Loop (0050EE16): a piece of BroLvl_kasserine_pass_Event9Stuarts (+0x306); the thread loop of BroLvl_kasserine_pass_Event9Stuarts; calls DynArray_Resize, PtrVector_Assign_PROLOGUE_45C270, Scr_Free; the script interface's 0x922928, 0x92216C; a loop
void BroLvl_kasspass_Event9Stuarts_Loop(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp;  // 0050EE16 lea esp, [esp]
    c.ecx = c.ecx;  // 0050EE1D lea ecx, [ecx]
loc_0050EE20:
    c.eax = R32(c.esi + 0x8A4u);  // 0050EE20 mov eax, [esi+0x8A4]
    c.esi = c.esi + 0x89Cu;  // 0050EE26 add esi, 0x89C
    if (c.edi >= c.eax) {  // 0050EE2E jb 0x0050EE3F
        c.eax = c.edi + 0x1u;  // 0050EE30 lea eax, [edi+0x01]
        c.ecx = c.eax + 0x3u;  // 0050EE33 lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 0050EE36 push ecx
        Push(c, c.eax);  // 0050EE37 push eax
        c.ecx = c.esi;  // 0050EE38 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0050EE3F);  // 0050EE3A call 0x00015A90
    }
    c.edx = R32(c.esi);  // 0050EE3F mov edx, [esi]
    c.ebp = R32(c.edx + c.edi * 4);  // 0050EE41 mov ebp, [edx+edi*4]
    c.eax = c.edx + c.edi * 4;  // 0050EE44 lea eax, [edx+edi*4]
    Push(c, 0x18u);  // 0050EE47 push 0x18
    CallAt(c, R32(0x922928u), 0x0050EE4F);  // 0050EE49 call [0x00922928]
    c.esi = c.eax;  // 0050EE4F mov esi, eax
    c.esp = c.esp + 0x4u;  // 0050EE51 add esp, 0x04
    W32(c.esp + 0x2Cu, c.esi);  // 0050EE54 mov [esp+0x2C], esi
    if (c.esi != c.ebx) {  // 0050EE5A jz 0x0050EE88
        W32(c.esi, 0x7F9A78u);  // 0050EE5C mov dword ptr [esi], 0x7F9A78
        W32(c.esi + 0x4u, 0x50DA70u);  // 0050EE62 mov dword ptr [esi+0x04], 0x50DA70
        c.ecx = c.esi + 0xCu;  // 0050EE69 lea ecx, [esi+0x0C]
        W32(c.esi + 0x8u, c.ebp);  // 0050EE6C mov [esi+0x08], ebp
        c.eax = c.esp + 0x30u;  // 0050EE6F lea eax, [esp+0x30]
        Push(c, c.eax);  // 0050EE73 push eax
        W8(c.esp + 0x78u, uint8_t(0x9u));  // 0050EE74 mov byte ptr [esp+0x78], 0x09
        W32(c.ecx, c.ebx);  // 0050EE79 mov [ecx], ebx
        W32(c.ecx + 0x4u, c.ebx);  // 0050EE7B mov [ecx+0x04], ebx
        W32(c.ecx + 0x8u, c.ebx);  // 0050EE7E mov [ecx+0x08], ebx
        CallAt(c, 0x0045C270, 0x0050EE86);  // 0050EE81 call 0x0045C270
        goto loc_0050EE8A;  // 0050EE86 jmp 0x0050EE8A
    }
    c.esi = 0u;  // 0050EE88 xor esi, esi
loc_0050EE8A:
    Push(c, c.ebx);  // 0050EE8A push ebx
    Push(c, c.esi);  // 0050EE8B push esi
    Push(c, c.ebp);  // 0050EE8C push ebp
    Push(c, c.ebx);  // 0050EE8D push ebx
    Push(c, c.ebx);  // 0050EE8E push ebx
    Push(c, c.ebx);  // 0050EE8F push ebx
    W8(c.esp + 0x8Cu, uint8_t((c.ebx & 0xFF)));  // 0050EE90 mov byte ptr [esp+0x8C], bl
    CallAt(c, R32(0x92216Cu), 0x0050EE9D);  // 0050EE97 call [0x0092216C]
    c.esi = R32(0x921DBCu);  // 0050EE9D mov esi, [0x00921DBC]
    c.eax = R32(c.esi + 0x8A4u);  // 0050EEA3 mov eax, [esi+0x8A4]
    c.esp = c.esp + 0x18u;  // 0050EEA9 add esp, 0x18
    c.ecx = 0u;  // 0050EEAC xor ecx, ecx
    c.edi = c.edi + 1u;  // 0050EEAE inc edi
    SetLow8(c.ecx, (int32_t(c.edi) < int32_t(c.eax)) ? 1u : 0u);  // 0050EEB1 setl cl
    c.eax = c.ecx;  // 0050EEB4 mov eax, ecx
    if (c.eax != c.ebx) goto loc_0050EE20;  // 0050EEB8 jnz 0x0050EE20
    c.eax = R32(c.esp + 0x30u);  // 0050EEBE mov eax, [esp+0x30]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x74u, 0xFFFFFFFFu);  // 0050EEC4 mov dword ptr [esp+0x74], 0xFFFFFFFF
    if (ua != ub) {  // 0050EECC jz 0x0050EED7
        Push(c, c.eax);  // 0050EECE push eax
        CallAt(c, 0x002F5E10, 0x0050EED4);  // 0050EECF call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0050EED4 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x6Cu);  // 0050EED7 mov ecx, [esp+0x6C]
    c.edi = Pop(c);  // 0050EEDB pop edi
    c.esi = Pop(c);  // 0050EEDC pop esi
    c.ebp = Pop(c);  // 0050EEDD pop ebp
    W32(c.fs_base, c.ecx);  // 0050EEDE mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0050EEE5 pop ebx
    c.esp = c.esp + 0x68u;  // 0050EEE6 add esp, 0x68
    return Ret(c);  // 0050EEE9 ret
}

// BroLvl_kasspass_P38RocketsCopy (0050EEF0): the string copied and passed to BroLvl_kasserine_pass_P38Rockets; calls ScriptString_Copy, BroLvl_kasserine_pass_P38Rockets, ScriptString_Release; an SEH frame
void BroLvl_kasspass_P38RocketsCopy(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0050EEF0 push 0xFFFFFFFF
    Push(c, 0x347DEBu);  // 0050EEF2 push 0x347DEB
    c.eax = R32(c.fs_base);  // 0050EEF7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0050EEFD push eax
    W32(c.fs_base, c.esp);  // 0050EEFE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0050EF05 push ecx
    Push(c, 0x0u);  // 0050EF06 push 0x00
    Push(c, c.ecx);  // 0050EF08 push ecx
    c.eax = c.esp + 0x24u;  // 0050EF09 lea eax, [esp+0x24]
    c.ecx = c.esp;  // 0050EF0D mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0050EF0F mov [esp+0x08], esp
    Push(c, c.eax);  // 0050EF13 push eax
    W32(c.esp + 0x18u, 0x0u);  // 0050EF14 mov dword ptr [esp+0x18], 0x00
    CallAt(c, 0x0011D5E0, 0x0050EF21);  // 0050EF1C call 0x0011D5E0
    c.ecx = R32(c.esp + 0x20u);  // 0050EF21 mov ecx, [esp+0x20]
    c.edx = R32(c.esp + 0x1Cu);  // 0050EF25 mov edx, [esp+0x1C]
    Push(c, c.ecx);  // 0050EF29 push ecx
    Push(c, c.ecx);  // 0050EF2A push ecx
    c.eax = c.esp;  // 0050EF2B mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0050EF2D mov [esp+0x28], esp
    W32(c.eax, c.edx);  // 0050EF31 mov [eax], edx
    CallAt(c, 0x0050DC40, 0x0050EF38);  // 0050EF33 call 0x0050DC40
    c.esp = c.esp + 0x10u;  // 0050EF38 add esp, 0x10
    c.ecx = c.esp + 0x1Cu;  // 0050EF3B lea ecx, [esp+0x1C]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 0050EF3F mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0050EF4C);  // 0050EF47 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 0050EF4C mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0050EF50 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0050EF57 add esp, 0x10
    return Ret(c);  // 0050EF5A ret
}

// BroLvl_kasspass_P38RocketsFromRep (0050EF60): a piece of FUN_0050eef0 (+0x70); a string made and passed to BroLvl_kasserine_pass_P38Rockets; calls ScriptString_FromRep, BroLvl_kasserine_pass_P38Rockets
void BroLvl_kasspass_P38RocketsFromRep(X86Context& c) {
    c.eax = R32(c.esp + 0xCu);  // 0050EF60 mov eax, [esp+0x0C]
    Push(c, c.eax);  // 0050EF64 push eax
    Push(c, c.ecx);  // 0050EF65 push ecx
    c.ecx = c.esp;  // 0050EF66 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0050EF68 mov [esp+0x14], esp
    Push(c, 0x0u);  // 0050EF6C push 0x00
    CallAt(c, 0x0011D5D0, 0x0050EF73);  // 0050EF6E call 0x0011D5D0
    c.ecx = R32(c.esp + 0x10u);  // 0050EF73 mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0xCu);  // 0050EF77 mov edx, [esp+0x0C]
    Push(c, c.ecx);  // 0050EF7B push ecx
    Push(c, c.ecx);  // 0050EF7C push ecx
    c.eax = c.esp;  // 0050EF7D mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0050EF7F mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 0050EF83 mov [eax], edx
    CallAt(c, 0x0050DC40, 0x0050EF8A);  // 0050EF85 call 0x0050DC40
    c.esp = c.esp + 0x10u;  // 0050EF8A add esp, 0x10
    return Ret(c);  // 0050EF8D ret
}

// BroLvl_kasspass_P38RocketsFromRep2 (0050EF90): a piece of FUN_0050eef0 (+0xA0); a string made and passed to FUN_0050eef0; calls ScriptString_FromRep, FUN_0050eef0
void BroLvl_kasspass_P38RocketsFromRep2(X86Context& c) {
    Push(c, c.ecx);  // 0050EF90 push ecx
    Push(c, c.ecx);  // 0050EF91 push ecx
    c.ecx = c.esp;  // 0050EF92 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 0050EF94 mov [esp+0x04], esp
    Push(c, 0x0u);  // 0050EF98 push 0x00
    CallAt(c, 0x0011D5D0, 0x0050EF9F);  // 0050EF9A call 0x0011D5D0
    c.eax = R32(c.esp + 0x10u);  // 0050EF9F mov eax, [esp+0x10]
    Push(c, c.eax);  // 0050EFA3 push eax
    Push(c, c.ecx);  // 0050EFA4 push ecx
    c.ecx = R32(c.esp + 0x14u);  // 0050EFA5 mov ecx, [esp+0x14]
    c.eax = c.esp;  // 0050EFA9 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0050EFAB mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 0050EFAF mov [eax], ecx
    CallAt(c, 0x0050EEF0, 0x0050EFB6);  // 0050EFB1 call 0x0050EEF0
    c.esp = c.esp + 0x10u;  // 0050EFB6 add esp, 0x10
    return Ret(c);  // 0050EFB9 ret
}

// BroScr_SetWheelSmokeFxCall_KASSPASS (0050FF40): calls HashMap_CopyCtor_PROLOGUE_6, HashMap_Dtor_PROLOGUE, StringMap_Index_PROLOGUE_461120, ScriptString_Copy, Scr_SetMenuStrings
void BroScr_SetWheelSmokeFxCall_KASSPASS(X86Context& c) {
    c.esp = c.esp - 0x2Cu;  // 0050FF40 sub esp, 0x2C
    c.eax = R32(0x921DBCu);  // 0050FF43 mov eax, [0x00921DBC]
    c.eax = c.eax + 0x57Cu;  // 0050FF48 add eax, 0x57C
    Push(c, c.eax);  // 0050FF4D push eax
    c.ecx = c.esp + 0x8u;  // 0050FF4E lea ecx, [esp+0x08]
    CallAt(c, 0x00460D40, 0x0050FF57);  // 0050FF52 call 0x00460D40
    c.ecx = c.esp + 0x4u;  // 0050FF57 lea ecx, [esp+0x04]
    CallAt(c, 0x0045EBE0, 0x0050FF60);  // 0050FF5B call 0x0045EBE0
    c.ecx = R32(0x921DBCu);  // 0050FF60 mov ecx, [0x00921DBC]
    c.eax = c.esp;  // 0050FF66 lea eax, [esp]
    Push(c, c.eax);  // 0050FF69 push eax
    c.ecx = c.ecx + 0x57Cu;  // 0050FF6A add ecx, 0x57C
    W32(c.esp + 0x4u, 0x438C482Fu);  // 0050FF70 mov dword ptr [esp+0x04], 0x438C482F
    CallAt(c, 0x00461120, 0x0050FF7D);  // 0050FF78 call 0x00461120
    if (R32(c.eax) == 0x0u) {  // 0050FF80 jnz 0x0050FFAA
        Push(c, c.ecx);  // 0050FF82 push ecx
        c.ecx = c.esp;  // 0050FF83 mov ecx, esp
        W32(c.esp + 0x4u, c.esp);  // 0050FF85 mov [esp+0x04], esp
        Push(c, 0x922E90u);  // 0050FF89 push 0x922E90
        CallAt(c, 0x0011D5E0, 0x0050FF93);  // 0050FF8E call 0x0011D5E0
        Push(c, c.ecx);  // 0050FF93 push ecx
        c.ecx = R32(0x922E84u);  // 0050FF94 mov ecx, [0x00922E84]
        c.eax = c.esp;  // 0050FF9A mov eax, esp
        W32(c.esp + 0x8u, c.esp);  // 0050FF9C mov [esp+0x08], esp
        W32(c.eax, c.ecx);  // 0050FFA0 mov [eax], ecx
        CallAt(c, 0x0015D170, 0x0050FFA7);  // 0050FFA2 call 0x0015D170
        c.esp = c.esp + 0x8u;  // 0050FFA7 add esp, 0x08
    }
    c.esp = c.esp + 0x2Cu;  // 0050FFAA add esp, 0x2C
    return Ret(c);  // 0050FFAD ret
}

// BroLvl_kasspass_SpawnConvoyGroup_Free (0051580A): a piece of BroLvl_kasserine_pass_SpawnConvoyGroup (+0x85A); the strings released and the arrays freed; calls ScriptString_Release, Scr_Free; a loop
void BroLvl_kasspass_SpawnConvoyGroup_Free(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ebx = c.ebx;  // 0051580A lea ebx, [ebx]
loc_00515810:
    c.edi = R32(c.esi);  // 00515810 mov edi, [esi]
    c.ebp = c.esi + 0xCu;  // 00515812 lea ebp, [esi+0x0C]
    W32(c.esp + 0x34u, c.ebp);  // 00515815 mov [esp+0x34], ebp
    c.ecx = c.ebp + 0x4u;  // 00515819 lea ecx, [ebp+0x04]
    W8(c.esp + 0xC0u, uint8_t(0x12u));  // 0051581C mov byte ptr [esp+0xC0], 0x12
    CallAt(c, 0x0011D640, 0x00515829);  // 00515824 call 0x0011D640
    c.ecx = c.ebp;  // 00515829 mov ecx, ebp
    W8(c.esp + 0xC0u, uint8_t(0x1u));  // 0051582B mov byte ptr [esp+0xC0], 0x01
    CallAt(c, 0x0011D640, 0x00515838);  // 00515833 call 0x0011D640
    Push(c, c.esi);  // 00515838 push esi
    CallAt(c, 0x002F5E10, 0x0051583E);  // 00515839 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0051583E add esp, 0x04
    ua = c.edi; ub = c.ebx;
    c.esi = c.edi;  // 00515843 mov esi, edi
    if (ua != ub) goto loc_00515810;  // 00515845 jnz 0x00515810
    Push(c, c.ebx);  // 00515847 push ebx
    CallAt(c, 0x002F5E10, 0x0051584D);  // 00515848 call 0x002F5E10
    c.ebx = R32(c.esp + 0xF8u);  // 0051584D mov ebx, [esp+0xF8]
    c.esp = c.esp + 0x4u;  // 00515854 add esp, 0x04
    ua = c.ebx;
    W8(c.esp + 0xC0u, uint8_t(0x0u));  // 00515859 mov byte ptr [esp+0xC0], 0x00
    if (ua == 0) goto loc_0051588A;  // 00515861 jz 0x0051588A
    c.eax = R32(c.esp + 0xFCu);  // 00515863 mov eax, [esp+0xFC]
    c.edi = c.ebx + c.eax * 4;  // 0051586A lea edi, [ebx+eax*4]
    ua = c.ebx; ub = c.edi;
    c.esi = c.ebx;  // 0051586F mov esi, ebx
    if (ua == ub) goto loc_00515881;  // 00515871 jz 0x00515881
loc_00515873:
    c.ecx = c.esi;  // 00515873 mov ecx, esi
    CallAt(c, 0x0011D640, 0x0051587A);  // 00515875 call 0x0011D640
    c.esi = c.esi + 0x4u;  // 0051587A add esi, 0x04
    if (c.esi != c.edi) goto loc_00515873;  // 0051587F jnz 0x00515873
loc_00515881:
    Push(c, c.ebx);  // 00515881 push ebx
    CallAt(c, 0x002F5E10, 0x00515887);  // 00515882 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 00515887 add esp, 0x04
loc_0051588A:
    c.ecx = c.esp + 0x100u;  // 0051588A lea ecx, [esp+0x100]
    W32(c.esp + 0xC0u, 0xFFFFFFFFu);  // 00515891 mov dword ptr [esp+0xC0], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005158A1);  // 0051589C call 0x0011D640
    c.ecx = R32(c.esp + 0xB8u);  // 005158A1 mov ecx, [esp+0xB8]
    c.edi = Pop(c);  // 005158A8 pop edi
    c.esi = Pop(c);  // 005158A9 pop esi
    c.ebp = Pop(c);  // 005158AA pop ebp
    W32(c.fs_base, c.ecx);  // 005158AB mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005158B2 pop ebx
    c.esp = c.esp + 0xB4u;  // 005158B3 add esp, 0xB4
    return Ret(c);  // 005158B9 ret
}

// BroLvl_kasspass_ScriptChainThread (00515930): a piece of FUN_005158c0 (+0x70); a thread on the entity's script_chain; calls ScrHandle_GetString2C28, ScrField_script_chain, Scr_StartThread_ent_str_str_PROLOGUE, ScriptString_Release; an SEH frame
void BroLvl_kasspass_ScriptChainThread(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00515930 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00515936 push 0xFFFFFFFF
    Push(c, 0x348310u);  // 00515938 push 0x348310
    Push(c, c.eax);  // 0051593D push eax
    c.eax = R32(0x921DBCu);  // 0051593E mov eax, [0x00921DBC]
    W32(c.fs_base, c.esp);  // 00515943 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0051594A sub esp, 0x08
    ua = c.eax;
    Push(c, c.esi);  // 0051594F push esi
    Push(c, c.edi);  // 00515950 push edi
    if (ua != 0) {  // 00515951 jz 0x00515958
        c.edi = c.eax + 0x4u;  // 00515953 lea edi, [eax+0x04]
        goto loc_0051595A;  // 00515956 jmp 0x0051595A
    }
    c.edi = 0u;  // 00515958 xor edi, edi
loc_0051595A:
    c.eax = c.esp + 0x8u;  // 0051595A lea eax, [esp+0x08]
    Push(c, c.eax);  // 0051595E push eax
    c.ecx = c.esp + 0x24u;  // 0051595F lea ecx, [esp+0x24]
    CallAt(c, 0x0011A0D0, 0x00515968);  // 00515963 call 0x0011A0D0
    c.esi = c.eax;  // 00515968 mov esi, eax
    Push(c, c.ecx);  // 0051596A push ecx
    c.ecx = R32(c.esp + 0x24u);  // 0051596B mov ecx, [esp+0x24]
    c.eax = c.esp;  // 0051596F mov eax, esp
    W32(c.esp + 0x1Cu, 0x0u);  // 00515971 mov dword ptr [esp+0x1C], 0x00
    W32(c.esp + 0x10u, c.esp);  // 00515979 mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 0051597D mov [eax], ecx
    CallAt(c, 0x001901E0, 0x00515984);  // 0051597F call 0x001901E0
    c.edx = R32(c.edi);  // 00515984 mov edx, [edi]
    c.esp = c.esp + 0x4u;  // 00515986 add esp, 0x04
    Push(c, c.eax);  // 00515989 push eax
    Push(c, c.esi);  // 0051598A push esi
    Push(c, c.ecx);  // 0051598B push ecx
    c.eax = c.esp;  // 0051598C mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0051598E mov [esp+0x2C], esp
    Push(c, 0x5141B0u);  // 00515992 push 0x5141B0
    Push(c, 0x0u);  // 00515997 push 0x00
    Push(c, 0x0u);  // 00515999 push 0x00
    Push(c, 0x0u);  // 0051599B push 0x00
    Push(c, 0x0u);  // 0051599D push 0x00
    W32(c.eax, c.edx);  // 0051599F mov [eax], edx
    CallAt(c, 0x0045AFF0, 0x005159A6);  // 005159A1 call 0x0045AFF0
    c.esp = c.esp + 0x20u;  // 005159A6 add esp, 0x20
    c.ecx = c.esp + 0x8u;  // 005159A9 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 005159AD mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005159BA);  // 005159B5 call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 005159BA mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 005159BE pop edi
    W32(c.fs_base, c.ecx);  // 005159BF mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005159C6 pop esi
    c.esp = c.esp + 0x14u;  // 005159C7 add esp, 0x14
    return Ret(c);  // 005159CA ret
}

// BroLvl_kasspass_ArgStringsLoop (00516D7D): a piece of FUN_00516a50 (+0x32D); the argument strings read into an array (DynArray_ReserveString_PROLOGUE) and passed to 0x922894; calls DynArray_ReserveString_PROLOGUE, Scr_GetArgStrings, DynArray_Resize, Scr_Free, ScriptString_Release; the script interface's 0x922894; a loop
void BroLvl_kasspass_ArgStringsLoop(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    goto loc_00516D7D;
loc_00516D22:
    W32(c.esp + 0x20u, c.ebx);  // 00516D22 mov [esp+0x20], ebx
    W32(c.esp + 0x24u, c.ebx);  // 00516D26 mov [esp+0x24], ebx
    W32(c.esp + 0x28u, c.ebx);  // 00516D2A mov [esp+0x28], ebx
    ua = c.edi; ub = R32(c.esp + 0x1Cu);
    W8(c.esp + 0x34u, uint8_t(0x2u));  // 00516D32 mov byte ptr [esp+0x34], 0x02
    if (ua < ub) {  // 00516D37 jnb 0x00516D42
        c.eax = R32(c.esp + 0x14u);  // 00516D39 mov eax, [esp+0x14]
        c.eax = c.eax + c.edi * 4;  // 00516D3D lea eax, [eax+edi*4]
        goto loc_00516D5A;  // 00516D40 jmp 0x00516D5A
    }
    c.eax = c.edi + 0x1u;  // 00516D42 lea eax, [edi+0x01]
    c.ecx = c.eax + 0x3u;  // 00516D45 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 00516D48 push ecx
    Push(c, c.eax);  // 00516D49 push eax
    c.ecx = c.esp + 0x1Cu;  // 00516D4A lea ecx, [esp+0x1C]
    CallAt(c, 0x0045C2E0, 0x00516D53);  // 00516D4E call 0x0045C2E0
    c.edx = R32(c.esp + 0x14u);  // 00516D53 mov edx, [esp+0x14]
    c.eax = c.edx + c.edi * 4;  // 00516D57 lea eax, [edx+edi*4]
loc_00516D5A:
    Push(c, c.ebx);  // 00516D5A push ebx
    c.ecx = c.esp + 0x24u;  // 00516D5B lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00516D5F push ecx
    Push(c, c.ebp);  // 00516D60 push ebp
    Push(c, c.eax);  // 00516D61 push eax
    CallAt(c, 0x0011F5D0, 0x00516D67);  // 00516D62 call 0x0011F5D0
    c.ecx = R32(c.esp + 0x38u);  // 00516D67 mov ecx, [esp+0x38]
    c.eax = 0u;  // 00516D6B xor eax, eax
    c.esp = c.esp + 0x10u;  // 00516D6D add esp, 0x10
    c.esi = 0u;  // 00516D70 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 00516D74 setnle al
    if (c.eax == c.ebx) goto loc_00516DBD;  // 00516D79 jz 0x00516DBD
    goto loc_00516D80;  // 00516D7B jmp 0x00516D80
loc_00516D7D:
    c.ecx = c.ecx;  // 00516D7D lea ecx, [ecx]
loc_00516D80:
    if (c.esi >= c.ecx) {  // 00516D82 jb 0x00516D95
        c.eax = c.esi + 0x1u;  // 00516D84 lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 00516D87 lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 00516D8A push ecx
        Push(c, c.eax);  // 00516D8B push eax
        c.ecx = c.esp + 0x28u;  // 00516D8C lea ecx, [esp+0x28]
        CallAt(c, 0x00015A90, 0x00516D95);  // 00516D90 call 0x00015A90
    }
    c.edx = R32(c.esp + 0x20u);  // 00516D95 mov edx, [esp+0x20]
    c.eax = c.edx + c.esi * 4;  // 00516D99 lea eax, [edx+esi*4]
    c.eax = R32(c.eax);  // 00516D9C mov eax, [eax]
    Push(c, 0x43960000u);  // 00516D9E push 0x43960000
    Push(c, c.eax);  // 00516DA3 push eax
    CallAt(c, R32(0x922894u), 0x00516DAA);  // 00516DA4 call [0x00922894]
    c.ecx = R32(c.esp + 0x30u);  // 00516DAA mov ecx, [esp+0x30]
    c.esp = c.esp + 0x8u;  // 00516DAE add esp, 0x08
    c.esi = c.esi + 1u;  // 00516DB1 inc esi
    c.eax = 0u;  // 00516DB2 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 00516DB6 setl al
    if (c.eax != c.ebx) goto loc_00516D80;  // 00516DBB jnz 0x00516D80
loc_00516DBD:
    c.eax = R32(c.esp + 0x20u);  // 00516DBD mov eax, [esp+0x20]
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 00516DC3 mov byte ptr [esp+0x34], bl
    if (ua != ub) {  // 00516DC7 jz 0x00516DD2
        Push(c, c.eax);  // 00516DC9 push eax
        CallAt(c, 0x002F5E10, 0x00516DCF);  // 00516DCA call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00516DCF add esp, 0x04
    }
    c.edx = R32(c.esp + 0x1Cu);  // 00516DD2 mov edx, [esp+0x1C]
    c.edi = c.edi + 1u;  // 00516DD6 inc edi
    c.eax = 0u;  // 00516DD7 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(c.edx)) ? 1u : 0u);  // 00516DDB setl al
    if (c.eax != c.ebx) goto loc_00516D22;  // 00516DE0 jnz 0x00516D22
    c.esi = R32(c.esp + 0x14u);  // 00516DE6 mov esi, [esp+0x14]
    ua = c.esi; ub = c.ebx;
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 00516DEC mov dword ptr [esp+0x34], 0xFFFFFFFF
    if (ua == ub) goto loc_00516E1A;  // 00516DF4 jz 0x00516E1A
    c.eax = R32(c.esp + 0x1Cu);  // 00516DF6 mov eax, [esp+0x1C]
    c.ebx = c.esi;  // 00516DFA mov ebx, esi
    c.edi = c.ebx + c.eax * 4;  // 00516DFC lea edi, [ebx+eax*4]
    if (c.ebx == c.edi) goto loc_00516E11;  // 00516E01 jz 0x00516E11
loc_00516E03:
    c.ecx = c.esi;  // 00516E03 mov ecx, esi
    CallAt(c, 0x0011D640, 0x00516E0A);  // 00516E05 call 0x0011D640
    c.esi = c.esi + 0x4u;  // 00516E0A add esi, 0x04
    if (c.esi != c.edi) goto loc_00516E03;  // 00516E0F jnz 0x00516E03
loc_00516E11:
    Push(c, c.ebx);  // 00516E11 push ebx
    CallAt(c, 0x002F5E10, 0x00516E17);  // 00516E12 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 00516E17 add esp, 0x04
loc_00516E1A:
    c.ecx = R32(c.esp + 0x2Cu);  // 00516E1A mov ecx, [esp+0x2C]
    c.edi = Pop(c);  // 00516E1E pop edi
    c.esi = Pop(c);  // 00516E1F pop esi
    c.ebp = Pop(c);  // 00516E20 pop ebp
    W32(c.fs_base, c.ecx);  // 00516E21 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00516E28 pop ebx
    c.esp = c.esp + 0x28u;  // 00516E29 add esp, 0x28
    return Ret(c);  // 00516E2C ret
}

// BroLvl_kasspass_ThreadImport516F90 (00516F90): a thread import; calls Scr_AddThreadImport
void BroLvl_kasspass_ThreadImport516F90(X86Context& c) {
    c.eax = R32(0x921DBCu);  // 00516F90 mov eax, [0x00921DBC]
    if (c.eax != 0) {  // 00516F97 jz 0x00516F9E
        c.ecx = c.eax + 0x4u;  // 00516F99 lea ecx, [eax+0x04]
        goto loc_00516FA0;  // 00516F9C jmp 0x00516FA0
    }
    c.ecx = 0u;  // 00516F9E xor ecx, ecx
loc_00516FA0:
    Push(c, c.ecx);  // 00516FA0 push ecx
    c.ecx = R32(c.ecx);  // 00516FA1 mov ecx, [ecx]
    c.eax = c.esp;  // 00516FA3 mov eax, esp
    Push(c, 0x501DD0u);  // 00516FA5 push 0x501DD0
    Push(c, 0x0u);  // 00516FAA push 0x00
    Push(c, 0x0u);  // 00516FAC push 0x00
    Push(c, 0x0u);  // 00516FAE push 0x00
    Push(c, 0x0u);  // 00516FB0 push 0x00
    W32(c.eax, c.ecx);  // 00516FB2 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x00516FB9);  // 00516FB4 call 0x0011A910
    c.eax = R32(0x921DBCu);  // 00516FB9 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x18u;  // 00516FBE add esp, 0x18
    if (c.eax != 0) {  // 00516FC3 jz 0x00516FCA
        c.ecx = c.eax + 0x4u;  // 00516FC5 lea ecx, [eax+0x04]
        goto loc_00516FCC;  // 00516FC8 jmp 0x00516FCC
    }
    c.ecx = 0u;  // 00516FCA xor ecx, ecx
loc_00516FCC:
    c.edx = R32(c.ecx);  // 00516FCC mov edx, [ecx]
    Push(c, c.ecx);  // 00516FCE push ecx
    c.eax = c.esp;  // 00516FCF mov eax, esp
    Push(c, 0x50D0C0u);  // 00516FD1 push 0x50D0C0
    Push(c, 0x0u);  // 00516FD6 push 0x00
    Push(c, 0x0u);  // 00516FD8 push 0x00
    Push(c, 0x0u);  // 00516FDA push 0x00
    Push(c, 0x0u);  // 00516FDC push 0x00
    W32(c.eax, c.edx);  // 00516FDE mov [eax], edx
    CallAt(c, 0x0011A910, 0x00516FE5);  // 00516FE0 call 0x0011A910
    c.eax = R32(0x921DBCu);  // 00516FE5 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x18u;  // 00516FEA add esp, 0x18
    if (c.eax != 0) {  // 00516FEF jz 0x00516FF6
        c.ecx = c.eax + 0x4u;  // 00516FF1 lea ecx, [eax+0x04]
        goto loc_00516FF8;  // 00516FF4 jmp 0x00516FF8
    }
    c.ecx = 0u;  // 00516FF6 xor ecx, ecx
loc_00516FF8:
    Push(c, c.ecx);  // 00516FF8 push ecx
    c.ecx = R32(c.ecx);  // 00516FF9 mov ecx, [ecx]
    c.eax = c.esp;  // 00516FFB mov eax, esp
    Push(c, 0x5166E0u);  // 00516FFD push 0x5166E0
    Push(c, 0x0u);  // 00517002 push 0x00
    Push(c, 0x0u);  // 00517004 push 0x00
    Push(c, 0x0u);  // 00517006 push 0x00
    Push(c, 0x0u);  // 00517008 push 0x00
    W32(c.eax, c.ecx);  // 0051700A mov [eax], ecx
    CallAt(c, 0x0011A910, 0x00517011);  // 0051700C call 0x0011A910
    c.eax = R32(0x921DBCu);  // 00517011 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x18u;  // 00517016 add esp, 0x18
    if (c.eax != 0) {  // 0051701B jz 0x00517022
        c.eax = c.eax + 0x4u;  // 0051701D add eax, 0x04
        goto loc_00517024;  // 00517020 jmp 0x00517024
    }
    c.eax = 0u;  // 00517022 xor eax, eax
loc_00517024:
    c.edx = R32(c.eax);  // 00517024 mov edx, [eax]
    Push(c, c.ecx);  // 00517026 push ecx
    c.ecx = c.esp;  // 00517027 mov ecx, esp
    Push(c, 0x4F0AC0u);  // 00517029 push 0x4F0AC0
    Push(c, 0x0u);  // 0051702E push 0x00
    Push(c, 0x0u);  // 00517030 push 0x00
    Push(c, 0x0u);  // 00517032 push 0x00
    Push(c, 0x0u);  // 00517034 push 0x00
    W32(c.ecx, c.edx);  // 00517036 mov [ecx], edx
    CallAt(c, 0x0011A910, 0x0051703D);  // 00517038 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0051703D add esp, 0x18
    return Ret(c);  // 00517040 ret
}

// BroLvl_kasspass_Call516F90 (00517050): FUN_00516f90; calls FUN_00516f90
void BroLvl_kasspass_Call516F90(X86Context& c) {
    Push(c, c.ecx);  // 00517050 push ecx
    c.ecx = R32(c.esp + 0x8u);  // 00517051 mov ecx, [esp+0x08]
    c.eax = c.esp;  // 00517055 mov eax, esp
    W32(c.eax, c.ecx);  // 00517057 mov [eax], ecx
    CallAt(c, 0x00516F90, 0x0051705E);  // 00517059 call 0x00516F90
    c.ecx = Pop(c);  // 0051705E pop ecx
    return Ret(c);  // 0051705F ret
}

// BroLvl_kasserine_pass_SetupWoundedDrones (00518DD0): the texts kasspass_wounded, c_1stinfafr_lod1_multi_4, worldmodel_m1, G_TOMP_world; calls StringMap_Index_PROLOGUE_461120, ScriptString_SetText, HashMap_Index_PROLOGUE_4642B0, StringMap_Index_PROLOGUE_461230, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2
void BroLvl_kasserine_pass_SetupWoundedDrones(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 00518DD0 sub esp, 0x10
    c.ecx = R32(0x921DBCu);  // 00518DD3 mov ecx, [0x00921DBC]
    Push(c, c.esi);  // 00518DD9 push esi
    Push(c, c.edi);  // 00518DDA push edi
    Push(c, 0x7FFA10u);  // 00518DDB push 0x7FFA10
    c.eax = c.esp + 0xCu;  // 00518DE0 lea eax, [esp+0x0C]
    c.edi = 0x658F814Au;  // 00518DE4 mov edi, 0x658F814A
    Push(c, c.eax);  // 00518DE9 push eax
    c.ecx = c.ecx + 0x238u;  // 00518DEA add ecx, 0x238
    W32(c.esp + 0x10u, c.edi);  // 00518DF0 mov [esp+0x10], edi
    CallAt(c, 0x00461120, 0x00518DF9);  // 00518DF4 call 0x00461120
    c.ecx = c.eax;  // 00518DF9 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00518E00);  // 00518DFB call 0x0011DD20
    Push(c, 0x801BACu);  // 00518E00 push 0x801BAC
    c.ecx = c.esp + 0xCu;  // 00518E05 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00518E09 push ecx
    c.ecx = R32(0x921DBCu);  // 00518E0A mov ecx, [0x00921DBC]
    c.edx = c.esp + 0x18u;  // 00518E10 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00518E14 push edx
    c.ecx = c.ecx + 0x814u;  // 00518E15 add ecx, 0x814
    W32(c.esp + 0x14u, 0x0u);  // 00518E1B mov dword ptr [esp+0x14], 0x00
    W32(c.esp + 0x1Cu, c.edi);  // 00518E23 mov [esp+0x1C], edi
    CallAt(c, 0x004642B0, 0x00518E2C);  // 00518E27 call 0x004642B0
    c.ecx = c.eax;  // 00518E2C mov ecx, eax
    CallAt(c, 0x00461230, 0x00518E33);  // 00518E2E call 0x00461230
    c.ecx = c.eax;  // 00518E33 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00518E3A);  // 00518E35 call 0x0011DD20
    Push(c, 0x801BACu);  // 00518E3A push 0x801BAC
    c.eax = c.esp + 0x14u;  // 00518E3F lea eax, [esp+0x14]
    Push(c, c.eax);  // 00518E43 push eax
    c.ecx = c.esp + 0x10u;  // 00518E44 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00518E48 push ecx
    c.ecx = R32(0x921DBCu);  // 00518E49 mov ecx, [0x00921DBC]
    c.esi = 0x1u;  // 00518E4F mov esi, 0x01
    c.ecx = c.ecx + 0x814u;  // 00518E54 add ecx, 0x814
    W32(c.esp + 0x1Cu, c.esi);  // 00518E5A mov [esp+0x1C], esi
    W32(c.esp + 0x14u, c.edi);  // 00518E5E mov [esp+0x14], edi
    CallAt(c, 0x004642B0, 0x00518E67);  // 00518E62 call 0x004642B0
    c.ecx = c.eax;  // 00518E67 mov ecx, eax
    CallAt(c, 0x00461230, 0x00518E6E);  // 00518E69 call 0x00461230
    c.ecx = c.eax;  // 00518E6E mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00518E75);  // 00518E70 call 0x0011DD20
    c.ecx = R32(0x921DBCu);  // 00518E75 mov ecx, [0x00921DBC]
    Push(c, 0x7F8584u);  // 00518E7B push 0x7F8584
    c.edx = c.esp + 0x14u;  // 00518E80 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00518E84 push edx
    c.eax = c.esp + 0x10u;  // 00518E85 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00518E89 push eax
    c.ecx = c.ecx + 0x274u;  // 00518E8A add ecx, 0x274
    W32(c.esp + 0x1Cu, 0x0u);  // 00518E90 mov dword ptr [esp+0x1C], 0x00
    W32(c.esp + 0x14u, c.edi);  // 00518E98 mov [esp+0x14], edi
    CallAt(c, 0x004642B0, 0x00518EA1);  // 00518E9C call 0x004642B0
    c.ecx = c.eax;  // 00518EA1 mov ecx, eax
    CallAt(c, 0x00461230, 0x00518EA8);  // 00518EA3 call 0x00461230
    c.ecx = c.eax;  // 00518EA8 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00518EAF);  // 00518EAA call 0x0011DD20
    Push(c, 0x7F8574u);  // 00518EAF push 0x7F8574
    c.ecx = c.esp + 0x14u;  // 00518EB4 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00518EB8 push ecx
    c.ecx = R32(0x921DBCu);  // 00518EB9 mov ecx, [0x00921DBC]
    c.edx = c.esp + 0x10u;  // 00518EBF lea edx, [esp+0x10]
    Push(c, c.edx);  // 00518EC3 push edx
    c.ecx = c.ecx + 0x274u;  // 00518EC4 add ecx, 0x274
    W32(c.esp + 0x1Cu, c.esi);  // 00518ECA mov [esp+0x1C], esi
    W32(c.esp + 0x14u, c.edi);  // 00518ECE mov [esp+0x14], edi
    CallAt(c, 0x004642B0, 0x00518ED7);  // 00518ED2 call 0x004642B0
    c.ecx = c.eax;  // 00518ED7 mov ecx, eax
    CallAt(c, 0x00461230, 0x00518EDE);  // 00518ED9 call 0x00461230
    c.ecx = c.eax;  // 00518EDE mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00518EE5);  // 00518EE0 call 0x0011DD20
    c.esi = R32(0x921DBCu);  // 00518EE5 mov esi, [0x00921DBC]
    c.eax = c.esp + 0x10u;  // 00518EEB lea eax, [esp+0x10]
    Push(c, c.eax);  // 00518EEF push eax
    c.ecx = c.esp + 0xCu;  // 00518EF0 lea ecx, [esp+0x0C]
    c.esi = c.esi + 0x7C8u;  // 00518EF4 add esi, 0x7C8
    Push(c, c.ecx);  // 00518EFA push ecx
    c.ecx = c.esi;  // 00518EFB mov ecx, esi
    W32(c.esp + 0x18u, c.edi);  // 00518EFD mov [esp+0x18], edi
    CallAt(c, 0x0045E6D0, 0x00518F06);  // 00518F01 call 0x0045E6D0
    c.eax = R32(c.esp + 0x8u);  // 00518F06 mov eax, [esp+0x08]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00518F0D jnz 0x00518F3F
        c.edx = R32(0x922EC0u);  // 00518F0F mov edx, [0x00922EC0]
        c.eax = c.esp + 0x10u;  // 00518F15 lea eax, [esp+0x10]
        Push(c, c.eax);  // 00518F19 push eax
        c.ecx = c.esp + 0xCu;  // 00518F1A lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 00518F1E push ecx
        c.ecx = c.esi;  // 00518F1F mov ecx, esi
        W32(c.esp + 0x18u, c.edi);  // 00518F21 mov [esp+0x18], edi
        W32(c.esp + 0x1Cu, c.edx);  // 00518F25 mov [esp+0x1C], edx
        CallAt(c, 0x004608A0, 0x00518F2E);  // 00518F29 call 0x004608A0
        c.eax = R32(c.eax);  // 00518F2E mov eax, [eax]
        c.edx = R32(0x8C881Cu);  // 00518F30 mov edx, [0x008C881C]
        c.edi = Pop(c);  // 00518F36 pop edi
        W32(c.eax + 0xCu, c.edx);  // 00518F37 mov [eax+0x0C], edx
        c.esi = Pop(c);  // 00518F3A pop esi
        c.esp = c.esp + 0x10u;  // 00518F3B add esp, 0x10
        return Ret(c);  // 00518F3E ret
    }
    c.ecx = R32(0x8C881Cu);  // 00518F3F mov ecx, [0x008C881C]
    c.edi = Pop(c);  // 00518F45 pop edi
    W32(c.eax + 0xCu, c.ecx);  // 00518F46 mov [eax+0x0C], ecx
    c.esi = Pop(c);  // 00518F49 pop esi
    c.esp = c.esp + 0x10u;  // 00518F4A add esp, 0x10
    return Ret(c);  // 00518F4D ret
}

// BroLvl_kasspass_RegisterKey519480 (00519480): keys of the level's map found or inserted; calls HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2
void BroLvl_kasspass_RegisterKey519480(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 00519480 sub esp, 0x10
    c.ecx = R32(0x921DBCu);  // 00519483 mov ecx, [0x00921DBC]
    Push(c, c.esi);  // 00519489 push esi
    Push(c, c.edi);  // 0051948A push edi
    c.eax = c.esp + 0x8u;  // 0051948B lea eax, [esp+0x08]
    c.edi = 0x61u;  // 0051948F mov edi, 0x61
    Push(c, c.eax);  // 00519494 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00519495 add ecx, 0x19C
    W32(c.esp + 0x14u, c.edi);  // 0051949B mov [esp+0x14], edi
    W32(c.esp + 0xCu, 0x2B4F4A0Bu);  // 0051949F mov dword ptr [esp+0x0C], 0x2B4F4A0B
    CallAt(c, 0x004641E0, 0x005194AC);  // 005194A7 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 005194AC lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005194B0 push ecx
    c.esi = c.eax;  // 005194B1 mov esi, eax
    c.edx = c.esp + 0xCu;  // 005194B3 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 005194B7 push edx
    c.ecx = c.esi;  // 005194B8 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x005194BF);  // 005194BA call 0x0045E6D0
    c.eax = R32(c.esp + 0x8u);  // 005194BF mov eax, [esp+0x08]
    if (c.eax == R32(c.esi + 0x8u)) {  // 005194C6 jnz 0x005194E7
        c.eax = c.esp + 0x10u;  // 005194C8 lea eax, [esp+0x10]
        Push(c, c.eax);  // 005194CC push eax
        c.ecx = c.esp + 0xCu;  // 005194CD lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 005194D1 push ecx
        c.ecx = c.esi;  // 005194D2 mov ecx, esi
        W32(c.esp + 0x18u, c.edi);  // 005194D4 mov [esp+0x18], edi
        W32(c.esp + 0x1Cu, 0x0u);  // 005194D8 mov dword ptr [esp+0x1C], 0x00
        CallAt(c, 0x004608A0, 0x005194E5);  // 005194E0 call 0x004608A0
        c.eax = R32(c.eax);  // 005194E5 mov eax, [eax]
    }
    c.edx = R32(0x8C8648u);  // 005194E7 mov edx, [0x008C8648]
    W32(c.eax + 0xCu, c.edx);  // 005194ED mov [eax+0x0C], edx
    c.ecx = R32(0x921DBCu);  // 005194F0 mov ecx, [0x00921DBC]
    c.eax = c.esp + 0x10u;  // 005194F6 lea eax, [esp+0x10]
    c.edi = 0x62u;  // 005194FA mov edi, 0x62
    Push(c, c.eax);  // 005194FF push eax
    c.ecx = c.ecx + 0x19Cu;  // 00519500 add ecx, 0x19C
    W32(c.esp + 0xCu, c.edi);  // 00519506 mov [esp+0x0C], edi
    W32(c.esp + 0x14u, 0x2B4F4A0Bu);  // 0051950A mov dword ptr [esp+0x14], 0x2B4F4A0B
    CallAt(c, 0x004641E0, 0x00519517);  // 00519512 call 0x004641E0
    c.ecx = c.esp + 0x8u;  // 00519517 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0051951B push ecx
    c.esi = c.eax;  // 0051951C mov esi, eax
    c.edx = c.esp + 0x14u;  // 0051951E lea edx, [esp+0x14]
    Push(c, c.edx);  // 00519522 push edx
    c.ecx = c.esi;  // 00519523 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0051952A);  // 00519525 call 0x0045E6D0
    c.eax = R32(c.esp + 0x10u);  // 0051952A mov eax, [esp+0x10]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00519531 jnz 0x00519552
        c.eax = c.esp + 0x10u;  // 00519533 lea eax, [esp+0x10]
        Push(c, c.eax);  // 00519537 push eax
        c.ecx = c.esp + 0xCu;  // 00519538 lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 0051953C push ecx
        c.ecx = c.esi;  // 0051953D mov ecx, esi
        W32(c.esp + 0x18u, c.edi);  // 0051953F mov [esp+0x18], edi
        W32(c.esp + 0x1Cu, 0x0u);  // 00519543 mov dword ptr [esp+0x1C], 0x00
        CallAt(c, 0x004608A0, 0x00519550);  // 0051954B call 0x004608A0
        c.eax = R32(c.eax);  // 00519550 mov eax, [eax]
    }
    c.edx = R32(0x8C8654u);  // 00519552 mov edx, [0x008C8654]
    W32(c.eax + 0xCu, c.edx);  // 00519558 mov [eax+0x0C], edx
    c.ecx = R32(0x921DBCu);  // 0051955B mov ecx, [0x00921DBC]
    c.eax = c.esp + 0x10u;  // 00519561 lea eax, [esp+0x10]
    c.edi = 0xC5083CC8u;  // 00519565 mov edi, 0xC5083CC8
    Push(c, c.eax);  // 0051956A push eax
    c.ecx = c.ecx + 0x19Cu;  // 0051956B add ecx, 0x19C
    W32(c.esp + 0xCu, c.edi);  // 00519571 mov [esp+0x0C], edi
    W32(c.esp + 0x14u, 0x2B4F4A0Bu);  // 00519575 mov dword ptr [esp+0x14], 0x2B4F4A0B
    CallAt(c, 0x004641E0, 0x00519582);  // 0051957D call 0x004641E0
    c.ecx = c.esp + 0x8u;  // 00519582 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00519586 push ecx
    c.esi = c.eax;  // 00519587 mov esi, eax
    c.edx = c.esp + 0x14u;  // 00519589 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0051958D push edx
    c.ecx = c.esi;  // 0051958E mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00519595);  // 00519590 call 0x0045E6D0
    c.eax = R32(c.esp + 0x10u);  // 00519595 mov eax, [esp+0x10]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0051959C jnz 0x005195CC
        c.eax = c.esp + 0x10u;  // 0051959E lea eax, [esp+0x10]
        Push(c, c.eax);  // 005195A2 push eax
        c.ecx = c.esp + 0xCu;  // 005195A3 lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 005195A7 push ecx
        c.ecx = c.esi;  // 005195A8 mov ecx, esi
        W32(c.esp + 0x18u, c.edi);  // 005195AA mov [esp+0x18], edi
        W32(c.esp + 0x1Cu, 0x0u);  // 005195AE mov dword ptr [esp+0x1C], 0x00
        CallAt(c, 0x004608A0, 0x005195BB);  // 005195B6 call 0x004608A0
        c.eax = R32(c.eax);  // 005195BB mov eax, [eax]
        c.edx = R32(0x8C8618u);  // 005195BD mov edx, [0x008C8618]
        c.edi = Pop(c);  // 005195C3 pop edi
        W32(c.eax + 0xCu, c.edx);  // 005195C4 mov [eax+0x0C], edx
        c.esi = Pop(c);  // 005195C7 pop esi
        c.esp = c.esp + 0x10u;  // 005195C8 add esp, 0x10
        return Ret(c);  // 005195CB ret
    }
    c.ecx = R32(0x8C8618u);  // 005195CC mov ecx, [0x008C8618]
    c.edi = Pop(c);  // 005195D2 pop edi
    W32(c.eax + 0xCu, c.ecx);  // 005195D3 mov [eax+0x0C], ecx
    c.esi = Pop(c);  // 005195D6 pop esi
    c.esp = c.esp + 0x10u;  // 005195D7 add esp, 0x10
    return Ret(c);  // 005195DA ret
}

// BroLvl_kasserine_pass_SetupJeepSnipedDrones (0051B700): the texts c_1stinfafr_lod1_multi_4, kasspass_jeep_sniped, worldmodel_m1; calls HashMap_Index_PROLOGUE_4642B0, StringMap_Index_PROLOGUE_461230, ScriptString_SetText, StringMap_Index_PROLOGUE_461120
void BroLvl_kasserine_pass_SetupJeepSnipedDrones(X86Context& c) {
    c.esp = c.esp - 0x8u;  // 0051B700 sub esp, 0x08
    Push(c, 0x801BACu);  // 0051B703 push 0x801BAC
    c.eax = c.esp + 0x4u;  // 0051B708 lea eax, [esp+0x04]
    Push(c, c.eax);  // 0051B70C push eax
    c.ecx = c.esp + 0xCu;  // 0051B70D lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0051B711 push ecx
    c.ecx = R32(0x921DBCu);  // 0051B712 mov ecx, [0x00921DBC]
    c.ecx = c.ecx + 0x814u;  // 0051B718 add ecx, 0x814
    W32(c.esp + 0xCu, 0x0u);  // 0051B71E mov dword ptr [esp+0x0C], 0x00
    W32(c.esp + 0x10u, 0x21498EE5u);  // 0051B726 mov dword ptr [esp+0x10], 0x21498EE5
    CallAt(c, 0x004642B0, 0x0051B733);  // 0051B72E call 0x004642B0
    c.ecx = c.eax;  // 0051B733 mov ecx, eax
    CallAt(c, 0x00461230, 0x0051B73A);  // 0051B735 call 0x00461230
    c.ecx = c.eax;  // 0051B73A mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0051B741);  // 0051B73C call 0x0011DD20
    c.ecx = R32(0x921DBCu);  // 0051B741 mov ecx, [0x00921DBC]
    Push(c, 0x7FFA88u);  // 0051B747 push 0x7FFA88
    c.edx = c.esp + 0x8u;  // 0051B74C lea edx, [esp+0x08]
    Push(c, c.edx);  // 0051B750 push edx
    c.ecx = c.ecx + 0x238u;  // 0051B751 add ecx, 0x238
    W32(c.esp + 0xCu, 0x21498EE5u);  // 0051B757 mov dword ptr [esp+0x0C], 0x21498EE5
    CallAt(c, 0x00461120, 0x0051B764);  // 0051B75F call 0x00461120
    c.ecx = c.eax;  // 0051B764 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0051B76B);  // 0051B766 call 0x0011DD20
    Push(c, 0x7F8584u);  // 0051B76B push 0x7F8584
    c.eax = c.esp + 0x8u;  // 0051B770 lea eax, [esp+0x08]
    Push(c, c.eax);  // 0051B774 push eax
    c.ecx = c.esp + 0x8u;  // 0051B775 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0051B779 push ecx
    c.ecx = R32(0x921DBCu);  // 0051B77A mov ecx, [0x00921DBC]
    c.ecx = c.ecx + 0x274u;  // 0051B780 add ecx, 0x274
    W32(c.esp + 0x10u, 0x0u);  // 0051B786 mov dword ptr [esp+0x10], 0x00
    W32(c.esp + 0xCu, 0x21498EE5u);  // 0051B78E mov dword ptr [esp+0x0C], 0x21498EE5
    CallAt(c, 0x004642B0, 0x0051B79B);  // 0051B796 call 0x004642B0
    c.ecx = c.eax;  // 0051B79B mov ecx, eax
    CallAt(c, 0x00461230, 0x0051B7A2);  // 0051B79D call 0x00461230
    c.ecx = c.eax;  // 0051B7A2 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0051B7A9);  // 0051B7A4 call 0x0011DD20
    c.esp = c.esp + 0x8u;  // 0051B7A9 add esp, 0x08
    return Ret(c);  // 0051B7AC ret
}

// BroLvl_kasspass_SetupConvoyStuartDronesFall (0051D6C0): a piece of FUN_0051cd30 (+0x990); the convoy Stuart drones set up with c_1stInffall; the texts c_1stInffall; calls ScriptString_FromText, BroLvl_kasserine_pass_SetupConvoyStuartDrones
void BroLvl_kasspass_SetupConvoyStuartDronesFall(X86Context& c) {
    Push(c, c.ecx);  // 0051D6C0 push ecx
    Push(c, c.ecx);  // 0051D6C1 push ecx
    c.ecx = c.esp;  // 0051D6C2 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 0051D6C4 mov [esp+0x04], esp
    Push(c, 0x801CB4u);  // 0051D6C8 push 0x801CB4
    CallAt(c, 0x0011EB50, 0x0051D6D2);  // 0051D6CD call 0x0011EB50
    CallAt(c, 0x005180E0, 0x0051D6D7);  // 0051D6D2 call 0x005180E0
    c.esp = c.esp + 0x8u;  // 0051D6D7 add esp, 0x08
    return Ret(c);  // 0051D6DA ret
}

// BroLvl_kasspass_SetZfarThread (00520E40): the r_zfar dvar (0x9222E8) and a thread (Scr_StartThread_ent_f_b_PROLOGUE, FUN_00520440); the texts r_zfar; calls Scr_AddThreadImport, Scr_StartThread_ent_f_b_PROLOGUE, FUN_00520440; the script interface's 0x9222E8
void BroLvl_kasspass_SetZfarThread(X86Context& c) {
    c.esp = c.esp - 0x8u;  // 00520E40 sub esp, 0x08
    Push(c, 0x1DB0u);  // 00520E43 push 0x1DB0
    Push(c, 0x83C34Cu);  // 00520E48 push 0x83C34C
    CallAt(c, R32(0x9222E8u), 0x00520E53);  // 00520E4D call [0x009222E8]
    c.eax = R32(0x921DBCu);  // 00520E53 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x8u;  // 00520E58 add esp, 0x08
    if (c.eax != 0) {  // 00520E5D jz 0x00520E64
        c.ecx = c.eax + 0x4u;  // 00520E5F lea ecx, [eax+0x04]
        goto loc_00520E66;  // 00520E62 jmp 0x00520E66
    }
    c.ecx = 0u;  // 00520E64 xor ecx, ecx
loc_00520E66:
    Push(c, c.ecx);  // 00520E66 push ecx
    c.ecx = R32(c.ecx);  // 00520E67 mov ecx, [ecx]
    c.eax = c.esp;  // 00520E69 mov eax, esp
    Push(c, 0x4EF3E0u);  // 00520E6B push 0x4EF3E0
    Push(c, 0x0u);  // 00520E70 push 0x00
    Push(c, 0x0u);  // 00520E72 push 0x00
    Push(c, 0x0u);  // 00520E74 push 0x00
    Push(c, 0x0u);  // 00520E76 push 0x00
    W32(c.eax, c.ecx);  // 00520E78 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x00520E7F);  // 00520E7A call 0x0011A910
    c.eax = R32(0x921DBCu);  // 00520E7F mov eax, [0x00921DBC]
    c.esp = c.esp + 0x18u;  // 00520E84 add esp, 0x18
    if (c.eax != 0) {  // 00520E89 jz 0x00520E90
        c.ecx = c.eax + 0x4u;  // 00520E8B lea ecx, [eax+0x04]
        goto loc_00520E92;  // 00520E8E jmp 0x00520E92
    }
    c.ecx = 0u;  // 00520E90 xor ecx, ecx
loc_00520E92:
    c.xmm[0] = X86Xmm{};  // 00520E92 xorps xmm0, xmm0
    c.edx = c.esp + 0x3u;  // 00520E95 lea edx, [esp+0x03]
    Push(c, c.edx);  // 00520E99 push edx
    c.eax = c.esp + 0x8u;  // 00520E9A lea eax, [esp+0x08]
    Push(c, c.eax);  // 00520E9E push eax
    Push(c, c.ecx);  // 00520E9F push ecx
    c.ecx = R32(c.ecx);  // 00520EA0 mov ecx, [ecx]
    c.eax = c.esp;  // 00520EA2 mov eax, esp
    Push(c, 0x148CE0u);  // 00520EA4 push 0x148CE0
    Push(c, 0x0u);  // 00520EA9 push 0x00
    Push(c, 0x0u);  // 00520EAB push 0x00
    Push(c, 0x0u);  // 00520EAD push 0x00
    Push(c, 0x0u);  // 00520EAF push 0x00
    W8(c.esp + 0x23u, uint8_t(0x1u));  // 00520EB1 mov byte ptr [esp+0x23], 0x01
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00520EB6 movss [esp+0x24], xmm0
    W32(c.eax, c.ecx);  // 00520EBC mov [eax], ecx
    CallAt(c, 0x0045B590, 0x00520EC3);  // 00520EBE call 0x0045B590
    c.eax = R32(0x921DBCu);  // 00520EC3 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x20u;  // 00520EC8 add esp, 0x20
    if (c.eax != 0) {  // 00520ECD jz 0x00520ED4
        c.eax = c.eax + 0x4u;  // 00520ECF add eax, 0x04
        goto loc_00520ED6;  // 00520ED2 jmp 0x00520ED6
    }
    c.eax = 0u;  // 00520ED4 xor eax, eax
loc_00520ED6:
    c.edx = R32(c.eax);  // 00520ED6 mov edx, [eax]
    Push(c, c.ecx);  // 00520ED8 push ecx
    c.ecx = c.esp;  // 00520ED9 mov ecx, esp
    Push(c, 0x50C2B0u);  // 00520EDB push 0x50C2B0
    Push(c, 0x0u);  // 00520EE0 push 0x00
    Push(c, 0x0u);  // 00520EE2 push 0x00
    Push(c, 0x0u);  // 00520EE4 push 0x00
    Push(c, 0x0u);  // 00520EE6 push 0x00
    W32(c.ecx, c.edx);  // 00520EE8 mov [ecx], edx
    CallAt(c, 0x0011A910, 0x00520EEF);  // 00520EEA call 0x0011A910
    CallAt(c, 0x00520440, 0x00520EF4);  // 00520EEF call 0x00520440
    c.esp = c.esp + 0x20u;  // 00520EF4 add esp, 0x20
    return Ret(c);  // 00520EF7 ret
}

// BroLvl_kasspass_NotifyThread (00520F00): a piece of FUN_00520e40 (+0xC0); 0x9221A4, then a thread import; calls Scr_AddThreadImport; the script interface's 0x9221A4
void BroLvl_kasspass_NotifyThread(X86Context& c) {
    c.eax = R32(0x921DBCu);  // 00520F00 mov eax, [0x00921DBC]
    W8(c.eax + 0x994u, uint8_t(0x0u));  // 00520F05 mov byte ptr [eax+0x994], 0x00
    c.ecx = R32(0x921DBCu);  // 00520F0C mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x4u);  // 00520F12 mov edx, [ecx+0x04]
    Push(c, 0x9B55953Au);  // 00520F15 push 0x9B55953A
    Push(c, c.edx);  // 00520F1A push edx
    CallAt(c, R32(0x9221A4u), 0x00520F21);  // 00520F1B call [0x009221A4]
    c.ecx = R32(c.esp + 0xCu);  // 00520F21 mov ecx, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 00520F25 add esp, 0x04
    c.eax = c.esp;  // 00520F28 mov eax, esp
    Push(c, 0x5205A0u);  // 00520F2A push 0x5205A0
    Push(c, 0x0u);  // 00520F2F push 0x00
    Push(c, 0x0u);  // 00520F31 push 0x00
    Push(c, 0x0u);  // 00520F33 push 0x00
    Push(c, 0x0u);  // 00520F35 push 0x00
    W32(c.eax, c.ecx);  // 00520F37 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x00520F3E);  // 00520F39 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 00520F3E add esp, 0x18
    return Ret(c);  // 00520F41 ret
}

// BroLvl_kasspass_ThreadImport526000 (00526000): a piece of BroLvl_kasserine_pass_Event7ConvoyVehicles (+0x6F0); a thread import; calls Scr_AddThreadImport
void BroLvl_kasspass_ThreadImport526000(X86Context& c) {
    c.eax = R32(0x921DBCu);  // 00526000 mov eax, [0x00921DBC]
    if (c.eax != 0) {  // 00526007 jz 0x0052600E
        c.ecx = c.eax + 0x4u;  // 00526009 lea ecx, [eax+0x04]
        goto loc_00526010;  // 0052600C jmp 0x00526010
    }
    c.ecx = 0u;  // 0052600E xor ecx, ecx
loc_00526010:
    Push(c, c.ecx);  // 00526010 push ecx
    c.ecx = R32(c.ecx);  // 00526011 mov ecx, [ecx]
    c.eax = c.esp;  // 00526013 mov eax, esp
    Push(c, 0x522D50u);  // 00526015 push 0x522D50
    Push(c, 0x0u);  // 0052601A push 0x00
    Push(c, 0x0u);  // 0052601C push 0x00
    Push(c, 0x0u);  // 0052601E push 0x00
    Push(c, 0x0u);  // 00526020 push 0x00
    W32(c.eax, c.ecx);  // 00526022 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x00526029);  // 00526024 call 0x0011A910
    c.eax = R32(0x921DBCu);  // 00526029 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x18u;  // 0052602E add esp, 0x18
    if (c.eax != 0) {  // 00526033 jz 0x0052603A
        c.ecx = c.eax + 0x4u;  // 00526035 lea ecx, [eax+0x04]
        goto loc_0052603C;  // 00526038 jmp 0x0052603C
    }
    c.ecx = 0u;  // 0052603A xor ecx, ecx
loc_0052603C:
    c.edx = R32(c.ecx);  // 0052603C mov edx, [ecx]
    Push(c, c.ecx);  // 0052603E push ecx
    c.eax = c.esp;  // 0052603F mov eax, esp
    Push(c, 0x505A80u);  // 00526041 push 0x505A80
    Push(c, 0x0u);  // 00526046 push 0x00
    Push(c, 0x0u);  // 00526048 push 0x00
    Push(c, 0x0u);  // 0052604A push 0x00
    Push(c, 0x0u);  // 0052604C push 0x00
    W32(c.eax, c.edx);  // 0052604E mov [eax], edx
    CallAt(c, 0x0011A910, 0x00526055);  // 00526050 call 0x0011A910
    c.eax = R32(0x921DBCu);  // 00526055 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x18u;  // 0052605A add esp, 0x18
    if (c.eax != 0) {  // 0052605F jz 0x00526066
        c.eax = c.eax + 0x4u;  // 00526061 add eax, 0x04
        goto loc_00526068;  // 00526064 jmp 0x00526068
    }
    c.eax = 0u;  // 00526066 xor eax, eax
loc_00526068:
    c.eax = R32(c.eax);  // 00526068 mov eax, [eax]
    Push(c, c.ecx);  // 0052606A push ecx
    c.ecx = c.esp;  // 0052606B mov ecx, esp
    Push(c, 0x50EB10u);  // 0052606D push 0x50EB10
    Push(c, 0x0u);  // 00526072 push 0x00
    Push(c, 0x0u);  // 00526074 push 0x00
    Push(c, 0x0u);  // 00526076 push 0x00
    Push(c, 0x0u);  // 00526078 push 0x00
    W32(c.ecx, c.eax);  // 0052607A mov [ecx], eax
    CallAt(c, 0x0011A910, 0x00526081);  // 0052607C call 0x0011A910
    c.esp = c.esp + 0x18u;  // 00526081 add esp, 0x18
    return Ret(c);  // 00526084 ret
}

// BroLvl_kasspass_ThreadImport527230 (00527230): a piece of BroLvl_kasserine_pass_Event3TankBattle (+0x9F0); a thread import; calls Scr_AddThreadImport
void BroLvl_kasspass_ThreadImport527230(X86Context& c) {
    Push(c, c.ecx);  // 00527230 push ecx
    c.ecx = R32(0x921DBCu);  // 00527231 mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x898u);  // 00527237 mov edx, [ecx+0x898]
    c.eax = c.esp;  // 0052723D mov eax, esp
    Push(c, 0x524F80u);  // 0052723F push 0x524F80
    Push(c, 0x0u);  // 00527244 push 0x00
    Push(c, 0x0u);  // 00527246 push 0x00
    Push(c, 0x0u);  // 00527248 push 0x00
    Push(c, 0x0u);  // 0052724A push 0x00
    W32(c.eax, c.edx);  // 0052724C mov [eax], edx
    CallAt(c, 0x0011A910, 0x00527253);  // 0052724E call 0x0011A910
    c.eax = R32(0x921DBCu);  // 00527253 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x18u;  // 00527258 add esp, 0x18
    if (c.eax != 0) {  // 0052725D jz 0x00527264
        c.eax = c.eax + 0x4u;  // 0052725F add eax, 0x04
        goto loc_00527266;  // 00527262 jmp 0x00527266
    }
    c.eax = 0u;  // 00527264 xor eax, eax
loc_00527266:
    c.eax = R32(c.eax);  // 00527266 mov eax, [eax]
    Push(c, c.ecx);  // 00527268 push ecx
    c.ecx = c.esp;  // 00527269 mov ecx, esp
    Push(c, 0x4EF470u);  // 0052726B push 0x4EF470
    Push(c, 0x0u);  // 00527270 push 0x00
    Push(c, 0x0u);  // 00527272 push 0x00
    Push(c, 0x0u);  // 00527274 push 0x00
    Push(c, 0x0u);  // 00527276 push 0x00
    W32(c.ecx, c.eax);  // 00527278 mov [ecx], eax
    CallAt(c, 0x0011A910, 0x0052727F);  // 0052727A call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0052727F add esp, 0x18
    return Ret(c);  // 00527282 ret
}

// BroLvl_kasspass_StartThreadB527290 (00527290): a piece of BroLvl_kasserine_pass_Event3TankBattle (+0xA50); a thread with a flag (Scr_StartThread_ent_b_PROLOGUE); calls Scr_StartThread_ent_b_PROLOGUE
void BroLvl_kasspass_StartThreadB527290(X86Context& c) {
    Push(c, c.ecx);  // 00527290 push ecx
    c.eax = R32(0x921DBCu);  // 00527291 mov eax, [0x00921DBC]
    if (c.eax != 0) {  // 00527298 jz 0x0052729F
        c.eax = c.eax + 0x4u;  // 0052729A add eax, 0x04
        goto loc_005272A1;  // 0052729D jmp 0x005272A1
    }
    c.eax = 0u;  // 0052729F xor eax, eax
loc_005272A1:
    c.edx = R32(c.eax);  // 005272A1 mov edx, [eax]
    c.ecx = c.esp + 0x3u;  // 005272A3 lea ecx, [esp+0x03]
    Push(c, c.ecx);  // 005272A7 push ecx
    Push(c, c.ecx);  // 005272A8 push ecx
    c.ecx = c.esp;  // 005272A9 mov ecx, esp
    Push(c, 0x5251F0u);  // 005272AB push 0x5251F0
    Push(c, 0x0u);  // 005272B0 push 0x00
    Push(c, 0x0u);  // 005272B2 push 0x00
    Push(c, 0x0u);  // 005272B4 push 0x00
    Push(c, 0x0u);  // 005272B6 push 0x00
    W8(c.esp + 0x1Fu, uint8_t(0x1u));  // 005272B8 mov byte ptr [esp+0x1F], 0x01
    W32(c.ecx, c.edx);  // 005272BD mov [ecx], edx
    CallAt(c, 0x0045B810, 0x005272C4);  // 005272BF call 0x0045B810
    c.esp = c.esp + 0x20u;  // 005272C4 add esp, 0x20
    return Ret(c);  // 005272C7 ret
}

// BroLvl_kasspass_P38RocketsNotify (00527D60): a piece of FUN_005279c0 (+0x3A0); P38_Rockets set and 0x9221A4, then a thread import; the texts P38_Rockets; calls ScriptString_SetText, Scr_AddThreadImport; the script interface's 0x9221A4
void BroLvl_kasspass_P38RocketsNotify(X86Context& c) {
    c.ecx = R32(0x921DBCu);  // 00527D60 mov ecx, [0x00921DBC]
    Push(c, 0x8021A8u);  // 00527D66 push 0x8021A8
    c.ecx = c.ecx + 0x928u;  // 00527D6B add ecx, 0x928
    CallAt(c, 0x0011DD20, 0x00527D76);  // 00527D71 call 0x0011DD20
    c.eax = R32(0x921DBCu);  // 00527D76 mov eax, [0x00921DBC]
    if (c.eax != 0) {  // 00527D7D jz 0x00527D84
        c.eax = c.eax + 0x4u;  // 00527D7F add eax, 0x04
        goto loc_00527D86;  // 00527D82 jmp 0x00527D86
    }
    c.eax = 0u;  // 00527D84 xor eax, eax
loc_00527D86:
    c.eax = R32(c.eax);  // 00527D86 mov eax, [eax]
    Push(c, 0xE9E9DE70u);  // 00527D88 push 0xE9E9DE70
    Push(c, c.eax);  // 00527D8D push eax
    CallAt(c, R32(0x9221A4u), 0x00527D94);  // 00527D8E call [0x009221A4]
    c.eax = R32(0x921DBCu);  // 00527D94 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x8u;  // 00527D99 add esp, 0x08
    if (c.eax != 0) {  // 00527D9E jz 0x00527DA5
        c.eax = c.eax + 0x4u;  // 00527DA0 add eax, 0x04
        goto loc_00527DA7;  // 00527DA3 jmp 0x00527DA7
    }
    c.eax = 0u;  // 00527DA5 xor eax, eax
loc_00527DA7:
    c.edx = R32(c.eax);  // 00527DA7 mov edx, [eax]
    Push(c, c.ecx);  // 00527DA9 push ecx
    c.ecx = c.esp;  // 00527DAA mov ecx, esp
    Push(c, 0x527740u);  // 00527DAC push 0x527740
    Push(c, 0x0u);  // 00527DB1 push 0x00
    Push(c, 0x0u);  // 00527DB3 push 0x00
    Push(c, 0x0u);  // 00527DB5 push 0x00
    Push(c, 0x0u);  // 00527DB7 push 0x00
    W32(c.ecx, c.edx);  // 00527DB9 mov [ecx], edx
    CallAt(c, 0x0011A910, 0x00527DC0);  // 00527DBB call 0x0011A910
    c.esp = c.esp + 0x18u;  // 00527DC0 add esp, 0x18
    return Ret(c);  // 00527DC3 ret
}

// BroLvl_kasspass_ThreadImport527DD0 (00527DD0): a piece of FUN_005279c0 (+0x410); a thread import; calls Scr_AddThreadImport
void BroLvl_kasspass_ThreadImport527DD0(X86Context& c) {
    c.eax = R32(0x921DBCu);  // 00527DD0 mov eax, [0x00921DBC]
    Push(c, c.ecx);  // 00527DD5 push ecx
    W8(c.eax + 0x95Cu, uint8_t(0x0u));  // 00527DD6 mov byte ptr [eax+0x95C], 0x00
    c.ecx = R32(0x921DBCu);  // 00527DDD mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x4u);  // 00527DE3 mov edx, [ecx+0x04]
    c.eax = c.esp;  // 00527DE6 mov eax, esp
    Push(c, 0x4F20C0u);  // 00527DE8 push 0x4F20C0
    Push(c, 0x0u);  // 00527DED push 0x00
    Push(c, 0x0u);  // 00527DEF push 0x00
    Push(c, 0x0u);  // 00527DF1 push 0x00
    Push(c, 0x0u);  // 00527DF3 push 0x00
    W32(c.eax, c.edx);  // 00527DF5 mov [eax], edx
    CallAt(c, 0x0011A910, 0x00527DFC);  // 00527DF7 call 0x0011A910
    c.eax = R32(0x921DBCu);  // 00527DFC mov eax, [0x00921DBC]
    c.esp = c.esp + 0x18u;  // 00527E01 add esp, 0x18
    if (c.eax != 0) {  // 00527E06 jz 0x00527E0D
        c.ecx = c.eax + 0x4u;  // 00527E08 lea ecx, [eax+0x04]
        goto loc_00527E0F;  // 00527E0B jmp 0x00527E0F
    }
    c.ecx = 0u;  // 00527E0D xor ecx, ecx
loc_00527E0F:
    Push(c, c.ecx);  // 00527E0F push ecx
    c.ecx = R32(c.ecx);  // 00527E10 mov ecx, [ecx]
    c.eax = c.esp;  // 00527E12 mov eax, esp
    Push(c, 0x5279C0u);  // 00527E14 push 0x5279C0
    Push(c, 0x0u);  // 00527E19 push 0x00
    Push(c, 0x0u);  // 00527E1B push 0x00
    Push(c, 0x0u);  // 00527E1D push 0x00
    Push(c, 0x0u);  // 00527E1F push 0x00
    W32(c.eax, c.ecx);  // 00527E21 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x00527E28);  // 00527E23 call 0x0011A910
    c.eax = R32(0x921DBCu);  // 00527E28 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x18u;  // 00527E2D add esp, 0x18
    if (c.eax != 0) {  // 00527E32 jz 0x00527E39
        c.eax = c.eax + 0x4u;  // 00527E34 add eax, 0x04
        goto loc_00527E3B;  // 00527E37 jmp 0x00527E3B
    }
    c.eax = 0u;  // 00527E39 xor eax, eax
loc_00527E3B:
    c.edx = R32(c.eax);  // 00527E3B mov edx, [eax]
    Push(c, c.ecx);  // 00527E3D push ecx
    c.ecx = c.esp;  // 00527E3E mov ecx, esp
    Push(c, 0x50D940u);  // 00527E40 push 0x50D940
    Push(c, 0x0u);  // 00527E45 push 0x00
    Push(c, 0x0u);  // 00527E47 push 0x00
    Push(c, 0x0u);  // 00527E49 push 0x00
    Push(c, 0x0u);  // 00527E4B push 0x00
    W32(c.ecx, c.edx);  // 00527E4D mov [ecx], edx
    CallAt(c, 0x0011A910, 0x00527E54);  // 00527E4F call 0x0011A910
    c.esp = c.esp + 0x18u;  // 00527E54 add esp, 0x18
    return Ret(c);  // 00527E57 ret
}

// LevelScript_kasserine_pass_Main (0052B440): the texts InternalMain, entrypoint.inl; calls Scr_Alloc, FUN_00530f20, anim_wad_Anim_Ctor_PROLOGUE; the script interface's 0x9229EC, 0x9229F0, 0x922928, 0x92216C; an SEH frame
void LevelScript_kasserine_pass_Main(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0052B440 push 0xFFFFFFFF
    Push(c, 0x3490BDu);  // 0052B442 push 0x3490BD
    c.eax = R32(c.fs_base);  // 0052B447 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0052B44D push eax
    W32(c.fs_base, c.esp);  // 0052B44E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0052B455 push ecx
    Push(c, 0x4u);  // 0052B456 push 0x04
    Push(c, 0x9F0u);  // 0052B458 push 0x9F0
    CallAt(c, 0x002FB3D0, 0x0052B462);  // 0052B45D call 0x002FB3D0
    c.esp = c.esp + 0x8u;  // 0052B462 add esp, 0x08
    W32(c.esp, c.eax);  // 0052B465 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 0052B46A mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 0052B472 jz 0x0052B47D
        c.ecx = c.eax;  // 0052B474 mov ecx, eax
        CallAt(c, 0x00530F20, 0x0052B47B);  // 0052B476 call 0x00530F20
        goto loc_0052B47F;  // 0052B47B jmp 0x0052B47F
    }
    c.eax = 0u;  // 0052B47D xor eax, eax
loc_0052B47F:
    Push(c, c.esi);  // 0052B47F push esi
    Push(c, 0x4u);  // 0052B480 push 0x04
    Push(c, 0x19Cu);  // 0052B482 push 0x19C
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0052B487 mov dword ptr [esp+0x18], 0xFFFFFFFF
    W32(0x921DC4u, c.eax);  // 0052B48F mov [0x00921DC4], eax
    W32(0x921DBCu, c.eax);  // 0052B494 mov [0x00921DBC], eax
    W32(0x922EF8u, c.eax);  // 0052B499 mov [0x00922EF8], eax
    W32(0x922EE0u, c.eax);  // 0052B49E mov [0x00922EE0], eax
    CallAt(c, 0x002FB3D0, 0x0052B4A8);  // 0052B4A3 call 0x002FB3D0
    c.esi = c.eax;  // 0052B4A8 mov esi, eax
    c.esp = c.esp + 0x8u;  // 0052B4AA add esp, 0x08
    W32(c.esp + 0x4u, c.esi);  // 0052B4AD mov [esp+0x04], esi
    ua = c.esi;
    W32(c.esp + 0x10u, 0x1u);  // 0052B4B3 mov dword ptr [esp+0x10], 0x01
    if (ua != 0) {  // 0052B4BB jz 0x0052B4CE
        c.ecx = c.esi;  // 0052B4BD mov ecx, esi
        CallAt(c, 0x0045D710, 0x0052B4C4);  // 0052B4BF call 0x0045D710
        W32(c.esi, 0x8016BCu);  // 0052B4C4 mov dword ptr [esi], 0x8016BC
        c.eax = c.esi;  // 0052B4CA mov eax, esi
        goto loc_0052B4D0;  // 0052B4CC jmp 0x0052B4D0
    }
    c.eax = 0u;  // 0052B4CE xor eax, eax
loc_0052B4D0:
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0052B4D0 mov dword ptr [esp+0x10], 0xFFFFFFFF
    W32(0x921DC8u, c.eax);  // 0052B4D8 mov [0x00921DC8], eax
    W32(0x921DC0u, c.eax);  // 0052B4DD mov [0x00921DC0], eax
    W32(0x922EFCu, c.eax);  // 0052B4E2 mov [0x00922EFC], eax
    W32(0x922EE4u, c.eax);  // 0052B4E7 mov [0x00922EE4], eax
    CallAt(c, R32(0x9229ECu), 0x0052B4F2);  // 0052B4EC call [0x009229EC]
    c.ecx = R32(0x921DC4u);  // 0052B4F2 mov ecx, [0x00921DC4]
    W32(c.ecx + 0x4u, c.eax);  // 0052B4F8 mov [ecx+0x04], eax
    CallAt(c, R32(0x9229F0u), 0x0052B501);  // 0052B4FB call [0x009229F0]
    Push(c, 0xCu);  // 0052B501 push 0x0C
    W32(0x922EECu, c.eax);  // 0052B503 mov [0x00922EEC], eax
    W32(0x9236DCu, c.eax);  // 0052B508 mov [0x009236DC], eax
    W32(0x921DD0u, c.eax);  // 0052B50D mov [0x00921DD0], eax
    CallAt(c, R32(0x922928u), 0x0052B518);  // 0052B512 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0052B518 add esp, 0x04
    ua = c.eax;
    c.esi = Pop(c);  // 0052B51D pop esi
    if (ua == 0) goto loc_0052B545;  // 0052B51E jz 0x0052B545
    c.ecx = R32(0x921DC4u);  // 0052B520 mov ecx, [0x00921DC4]
    if (c.ecx != 0) {  // 0052B528 jz 0x0052B52F
        c.ecx = c.ecx + 0x4u;  // 0052B52A add ecx, 0x04
        goto loc_0052B531;  // 0052B52D jmp 0x0052B531
    }
    c.ecx = 0u;  // 0052B52F xor ecx, ecx
loc_0052B531:
    W32(c.eax, 0x7F5BA0u);  // 0052B531 mov dword ptr [eax], 0x7F5BA0
    W32(c.eax + 0x4u, 0x52B430u);  // 0052B537 mov dword ptr [eax+0x04], 0x52B430
    c.edx = R32(c.ecx);  // 0052B53E mov edx, [ecx]
    W32(c.eax + 0x8u, c.edx);  // 0052B540 mov [eax+0x08], edx
    goto loc_0052B547;  // 0052B543 jmp 0x0052B547
loc_0052B545:
    c.eax = 0u;  // 0052B545 xor eax, eax
loc_0052B547:
    c.ecx = R32(0x921DC4u);  // 0052B547 mov ecx, [0x00921DC4]
    c.ecx = R32(c.ecx + 0x4u);  // 0052B54D mov ecx, [ecx+0x04]
    Push(c, 0x1u);  // 0052B550 push 0x01
    Push(c, c.eax);  // 0052B552 push eax
    Push(c, c.ecx);  // 0052B553 push ecx
    Push(c, 0x7F8B1Cu);  // 0052B554 push 0x7F8B1C
    Push(c, 0x0u);  // 0052B559 push 0x00
    Push(c, 0x7F8B0Cu);  // 0052B55B push 0x7F8B0C
    CallAt(c, R32(0x92216Cu), 0x0052B566);  // 0052B560 call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 0052B566 mov ecx, [esp+0x1C]
    W32(0x9229D8u, c.eax);  // 0052B56A mov [0x009229D8], eax
    W32(c.fs_base, c.ecx);  // 0052B56F mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 0052B576 add esp, 0x28
    return Ret(c);  // 0052B579 ret
}

// BroLvl_kasspass_ReleaseStringB970 (0052B970): a string released; calls ScriptString_Release; an SEH frame
void BroLvl_kasspass_ReleaseStringB970(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0052B970 push 0xFFFFFFFF
    Push(c, 0x349108u);  // 0052B972 push 0x349108
    c.eax = R32(c.fs_base);  // 0052B977 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0052B97D push eax
    W32(c.fs_base, c.esp);  // 0052B97E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0052B985 push ecx
    Push(c, c.esi);  // 0052B986 push esi
    c.esi = c.ecx;  // 0052B987 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0052B989 mov [esp+0x04], esi
    c.ecx = c.esi + 0xC8u;  // 0052B98D lea ecx, [esi+0xC8]
    W32(c.esp + 0x10u, 0x3u);  // 0052B993 mov dword ptr [esp+0x10], 0x03
    CallAt(c, 0x0011D640, 0x0052B9A0);  // 0052B99B call 0x0011D640
    c.ecx = c.esi + 0xC4u;  // 0052B9A0 lea ecx, [esi+0xC4]
    W8(c.esp + 0x10u, uint8_t(0x2u));  // 0052B9A6 mov byte ptr [esp+0x10], 0x02
    CallAt(c, 0x0011D640, 0x0052B9B0);  // 0052B9AB call 0x0011D640
    c.ecx = c.esi + 0xC0u;  // 0052B9B0 lea ecx, [esi+0xC0]
    W8(c.esp + 0x10u, uint8_t(0x1u));  // 0052B9B6 mov byte ptr [esp+0x10], 0x01
    CallAt(c, 0x0011D640, 0x0052B9C0);  // 0052B9BB call 0x0011D640
    c.ecx = c.esi + 0xBCu;  // 0052B9C0 lea ecx, [esi+0xBC]
    W8(c.esp + 0x10u, uint8_t(0x0u));  // 0052B9C6 mov byte ptr [esp+0x10], 0x00
    CallAt(c, 0x0011D640, 0x0052B9D0);  // 0052B9CB call 0x0011D640
    c.ecx = c.esi + 0x84u;  // 0052B9D0 lea ecx, [esi+0x84]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0052B9D6 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0052B9E3);  // 0052B9DE call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0052B9E3 mov ecx, [esp+0x08]
    c.esi = Pop(c);  // 0052B9E7 pop esi
    W32(c.fs_base, c.ecx);  // 0052B9E8 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0052B9EF add esp, 0x10
    return Ret(c);  // 0052B9F2 ret
}

// BroLvl_kasspass_ReleaseStringBA00 (0052BA00): a string released; calls ScriptString_Release; an SEH frame
void BroLvl_kasspass_ReleaseStringBA00(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0052BA00 push 0xFFFFFFFF
    Push(c, 0x345E28u);  // 0052BA02 push 0x345E28
    c.eax = R32(c.fs_base);  // 0052BA07 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0052BA0D push eax
    W32(c.fs_base, c.esp);  // 0052BA0E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0052BA15 push ecx
    Push(c, c.esi);  // 0052BA16 push esi
    c.esi = c.ecx + 0x4u;  // 0052BA17 lea esi, [ecx+0x04]
    W32(c.esp + 0x4u, c.esi);  // 0052BA1A mov [esp+0x04], esi
    c.ecx = c.esi + 0x4u;  // 0052BA1E lea ecx, [esi+0x04]
    W32(c.esp + 0x10u, 0x0u);  // 0052BA21 mov dword ptr [esp+0x10], 0x00
    CallAt(c, 0x0011D640, 0x0052BA2E);  // 0052BA29 call 0x0011D640
    c.ecx = c.esi;  // 0052BA2E mov ecx, esi
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0052BA30 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0052BA3D);  // 0052BA38 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0052BA3D mov ecx, [esp+0x08]
    c.esi = Pop(c);  // 0052BA41 pop esi
    W32(c.fs_base, c.ecx);  // 0052BA42 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0052BA49 add esp, 0x10
    return Ret(c);  // 0052BA4C ret
}

// BroLvl_kasspass_CopyString (0052BCB0): a string copied; calls ScriptString_Copy; an SEH frame; ret 0x4
void BroLvl_kasspass_CopyString(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0052BCB0 push 0xFFFFFFFF
    Push(c, 0x345E28u);  // 0052BCB2 push 0x345E28
    c.eax = R32(c.fs_base);  // 0052BCB7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0052BCBD push eax
    W32(c.fs_base, c.esp);  // 0052BCBE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0052BCC5 push ecx
    Push(c, c.esi);  // 0052BCC6 push esi
    Push(c, c.edi);  // 0052BCC7 push edi
    c.edi = R32(c.esp + 0x1Cu);  // 0052BCC8 mov edi, [esp+0x1C]
    c.esi = c.ecx;  // 0052BCCC mov esi, ecx
    Push(c, c.edi);  // 0052BCCE push edi
    W32(c.esp + 0xCu, c.esi);  // 0052BCCF mov [esp+0x0C], esi
    CallAt(c, 0x0011D5E0, 0x0052BCD8);  // 0052BCD3 call 0x0011D5E0
    c.eax = c.edi + 0x4u;  // 0052BCD8 lea eax, [edi+0x04]
    Push(c, c.eax);  // 0052BCDB push eax
    c.ecx = c.esi + 0x4u;  // 0052BCDC lea ecx, [esi+0x04]
    W32(c.esp + 0x18u, 0x0u);  // 0052BCDF mov dword ptr [esp+0x18], 0x00
    CallAt(c, 0x0011D5E0, 0x0052BCEC);  // 0052BCE7 call 0x0011D5E0
    c.ecx = R32(c.edi + 0x8u);  // 0052BCEC mov ecx, [edi+0x08]
    W32(c.esi + 0x8u, c.ecx);  // 0052BCEF mov [esi+0x08], ecx
    SetLow8(c.edx, uint32_t(R8(c.edi + 0xCu)));  // 0052BCF2 mov dl, byte ptr [edi+0x0C]
    c.ecx = R32(c.esp + 0xCu);  // 0052BCF5 mov ecx, [esp+0x0C]
    W8(c.esi + 0xCu, uint8_t((c.edx & 0xFF)));  // 0052BCF9 mov byte ptr [esi+0x0C], dl
    c.edi = Pop(c);  // 0052BCFC pop edi
    c.eax = c.esi;  // 0052BCFD mov eax, esi
    c.esi = Pop(c);  // 0052BCFF pop esi
    W32(c.fs_base, c.ecx);  // 0052BD00 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0052BD07 add esp, 0x10
    return Ret(c, 0x4);  // 0052BD0A ret 0x04
}

// ScriptKeyTable_GetStringCopy (0052BD10): calls ScriptKeyTable_Find, ScriptString_Copy, ScriptString_FromRep; ret 0x8
void ScriptKeyTable_GetStringCopy(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 0052BD10 push ecx
    c.eax = R32(c.esp + 0xCu);  // 0052BD11 mov eax, [esp+0x0C]
    Push(c, c.esi);  // 0052BD15 push esi
    Push(c, c.eax);  // 0052BD16 push eax
    W32(c.esp + 0x8u, 0x0u);  // 0052BD17 mov dword ptr [esp+0x08], 0x00
    CallAt(c, 0x0011DB70, 0x0052BD24);  // 0052BD1F call 0x0011DB70
    ua = c.eax;
    c.esi = R32(c.esp + 0xCu);  // 0052BD26 mov esi, [esp+0x0C]
    c.ecx = c.esi;  // 0052BD2A mov ecx, esi
    if (ua != 0) {  // 0052BD2C jz 0x0052BD3B
        Push(c, c.eax);  // 0052BD2E push eax
        CallAt(c, 0x0011D5E0, 0x0052BD34);  // 0052BD2F call 0x0011D5E0
        c.eax = c.esi;  // 0052BD34 mov eax, esi
        c.esi = Pop(c);  // 0052BD36 pop esi
        c.ecx = Pop(c);  // 0052BD37 pop ecx
        return Ret(c, 0x8);  // 0052BD38 ret 0x08
    }
    Push(c, 0x0u);  // 0052BD3B push 0x00
    CallAt(c, 0x0011D5D0, 0x0052BD42);  // 0052BD3D call 0x0011D5D0
    c.eax = c.esi;  // 0052BD42 mov eax, esi
    c.esi = Pop(c);  // 0052BD44 pop esi
    c.ecx = Pop(c);  // 0052BD45 pop ecx
    return Ret(c, 0x8);  // 0052BD46 ret 0x08
}

// AeThreadFunctor4_ent_ent_i_str_KASSPASS_Ctor (0052BD90): calls ScriptString_Copy; an SEH frame; ret 0x14
void AeThreadFunctor4_ent_ent_i_str_KASSPASS_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0052BD90 push 0xFFFFFFFF
    Push(c, 0x349128u);  // 0052BD92 push 0x349128
    c.eax = R32(c.fs_base);  // 0052BD97 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0052BD9D push eax
    W32(c.fs_base, c.esp);  // 0052BD9E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0052BDA5 push ecx
    Push(c, c.esi);  // 0052BDA6 push esi
    c.esi = c.ecx;  // 0052BDA7 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0052BDA9 mov [esp+0x04], esi
    c.eax = R32(c.esp + 0x18u);  // 0052BDAD mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 0052BDB1 mov ecx, [esp+0x1C]
    W32(c.esi + 0x4u, c.eax);  // 0052BDB5 mov [esi+0x04], eax
    c.eax = R32(c.esp + 0x20u);  // 0052BDB8 mov eax, [esp+0x20]
    W32(c.esi, 0x7FFB0Cu);  // 0052BDBC mov dword ptr [esi], 0x7FFB0C
    c.edx = R32(c.ecx);  // 0052BDC2 mov edx, [ecx]
    W32(c.esi + 0x8u, c.edx);  // 0052BDC4 mov [esi+0x08], edx
    c.ecx = R32(c.eax);  // 0052BDC7 mov ecx, [eax]
    c.edx = R32(c.esp + 0x24u);  // 0052BDC9 mov edx, [esp+0x24]
    W32(c.esi + 0xCu, c.ecx);  // 0052BDCD mov [esi+0x0C], ecx
    c.ecx = R32(c.esp + 0x28u);  // 0052BDD0 mov ecx, [esp+0x28]
    c.eax = R32(c.edx);  // 0052BDD4 mov eax, [edx]
    Push(c, c.ecx);  // 0052BDD6 push ecx
    c.ecx = c.esi + 0x14u;  // 0052BDD7 lea ecx, [esi+0x14]
    W32(c.esp + 0x14u, 0x0u);  // 0052BDDA mov dword ptr [esp+0x14], 0x00
    W32(c.esi + 0x10u, c.eax);  // 0052BDE2 mov [esi+0x10], eax
    CallAt(c, 0x0011D5E0, 0x0052BDEA);  // 0052BDE5 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x8u);  // 0052BDEA mov ecx, [esp+0x08]
    c.eax = c.esi;  // 0052BDEE mov eax, esi
    c.esi = Pop(c);  // 0052BDF0 pop esi
    W32(c.fs_base, c.ecx);  // 0052BDF1 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0052BDF8 add esp, 0x10
    return Ret(c, 0x14);  // 0052BDFB ret 0x14
}

// AeThreadFunctor4_ent_ent_i_str_Invoke (0052BE00): calls ScriptString_Copy
void AeThreadFunctor4_ent_ent_i_str_Invoke(X86Context& c) {
    Push(c, c.ecx);  // 0052BE00 push ecx
    Push(c, c.esi);  // 0052BE01 push esi
    c.esi = c.ecx;  // 0052BE02 mov esi, ecx
    Push(c, c.ecx);  // 0052BE04 push ecx
    c.eax = c.esi + 0x14u;  // 0052BE05 lea eax, [esi+0x14]
    c.ecx = c.esp;  // 0052BE08 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0052BE0A mov [esp+0x08], esp
    Push(c, c.eax);  // 0052BE0E push eax
    CallAt(c, 0x0011D5E0, 0x0052BE14);  // 0052BE0F call 0x0011D5E0
    c.ecx = R32(c.esi + 0x10u);  // 0052BE14 mov ecx, [esi+0x10]
    c.edx = R32(c.esi + 0xCu);  // 0052BE17 mov edx, [esi+0x0C]
    Push(c, c.ecx);  // 0052BE1A push ecx
    Push(c, c.ecx);  // 0052BE1B push ecx
    c.eax = c.esp;  // 0052BE1C mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0052BE1E mov [esp+0x10], esp
    Push(c, c.ecx);  // 0052BE22 push ecx
    W32(c.eax, c.edx);  // 0052BE23 mov [eax], edx
    c.ecx = R32(c.esi + 0x8u);  // 0052BE25 mov ecx, [esi+0x08]
    c.eax = c.esp;  // 0052BE28 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0052BE2A mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 0052BE2E mov [eax], ecx
    CallAt(c, R32(c.esi + 0x4u), 0x0052BE33);  // 0052BE30 call [esi+0x04]
    c.esp = c.esp + 0x10u;  // 0052BE33 add esp, 0x10
    c.esi = Pop(c);  // 0052BE36 pop esi
    c.ecx = Pop(c);  // 0052BE37 pop ecx
    return Ret(c);  // 0052BE38 ret
}

// AeThreadFunctor9_ent_ent_str_i_f_f_f_f_b_KASSPASS_Ctor (0052BEA0): calls ScriptString_Copy; an SEH frame; ret 0x28
void AeThreadFunctor9_ent_ent_str_i_f_f_f_f_b_KASSPASS_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0052BEA0 push 0xFFFFFFFF
    Push(c, 0x349128u);  // 0052BEA2 push 0x349128
    c.eax = R32(c.fs_base);  // 0052BEA7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0052BEAD push eax
    W32(c.fs_base, c.esp);  // 0052BEAE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0052BEB5 push ecx
    Push(c, c.esi);  // 0052BEB6 push esi
    c.esi = c.ecx;  // 0052BEB7 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0052BEB9 mov [esp+0x04], esi
    c.eax = R32(c.esp + 0x18u);  // 0052BEBD mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 0052BEC1 mov ecx, [esp+0x1C]
    W32(c.esi + 0x4u, c.eax);  // 0052BEC5 mov [esi+0x04], eax
    c.eax = R32(c.esp + 0x20u);  // 0052BEC8 mov eax, [esp+0x20]
    W32(c.esi, 0x7FFB30u);  // 0052BECC mov dword ptr [esi], 0x7FFB30
    c.edx = R32(c.ecx);  // 0052BED2 mov edx, [ecx]
    W32(c.esi + 0x8u, c.edx);  // 0052BED4 mov [esi+0x08], edx
    c.ecx = R32(c.eax);  // 0052BED7 mov ecx, [eax]
    c.edx = R32(c.esp + 0x24u);  // 0052BED9 mov edx, [esp+0x24]
    W32(c.esi + 0xCu, c.ecx);  // 0052BEDD mov [esi+0x0C], ecx
    Push(c, c.edx);  // 0052BEE0 push edx
    c.ecx = c.esi + 0x10u;  // 0052BEE1 lea ecx, [esi+0x10]
    W32(c.esp + 0x14u, 0x0u);  // 0052BEE4 mov dword ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D5E0, 0x0052BEF1);  // 0052BEEC call 0x0011D5E0
    c.eax = R32(c.esp + 0x28u);  // 0052BEF1 mov eax, [esp+0x28]
    c.ecx = R32(c.eax);  // 0052BEF5 mov ecx, [eax]
    c.edx = R32(c.esp + 0x2Cu);  // 0052BEF7 mov edx, [esp+0x2C]
    W32(c.esi + 0x14u, c.ecx);  // 0052BEFB mov [esi+0x14], ecx
    c.eax = R32(c.edx);  // 0052BEFE mov eax, [edx]
    c.ecx = R32(c.esp + 0x30u);  // 0052BF00 mov ecx, [esp+0x30]
    W32(c.esi + 0x18u, c.eax);  // 0052BF04 mov [esi+0x18], eax
    c.edx = R32(c.ecx);  // 0052BF07 mov edx, [ecx]
    c.eax = R32(c.esp + 0x34u);  // 0052BF09 mov eax, [esp+0x34]
    W32(c.esi + 0x1Cu, c.edx);  // 0052BF0D mov [esi+0x1C], edx
    c.ecx = R32(c.eax);  // 0052BF10 mov ecx, [eax]
    c.edx = R32(c.esp + 0x38u);  // 0052BF12 mov edx, [esp+0x38]
    W32(c.esi + 0x20u, c.ecx);  // 0052BF16 mov [esi+0x20], ecx
    c.eax = R32(c.edx);  // 0052BF19 mov eax, [edx]
    c.ecx = R32(c.esp + 0x3Cu);  // 0052BF1B mov ecx, [esp+0x3C]
    W32(c.esi + 0x24u, c.eax);  // 0052BF1F mov [esi+0x24], eax
    SetLow8(c.edx, uint32_t(R8(c.ecx)));  // 0052BF22 mov dl, byte ptr [ecx]
    c.ecx = R32(c.esp + 0x8u);  // 0052BF24 mov ecx, [esp+0x08]
    W8(c.esi + 0x28u, uint8_t((c.edx & 0xFF)));  // 0052BF28 mov byte ptr [esi+0x28], dl
    c.eax = c.esi;  // 0052BF2B mov eax, esi
    c.esi = Pop(c);  // 0052BF2D pop esi
    W32(c.fs_base, c.ecx);  // 0052BF2E mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0052BF35 add esp, 0x10
    return Ret(c, 0x28);  // 0052BF38 ret 0x28
}

// AeThreadFunctor9_ent_ent_str_i_f_f_f_f_b_Invoke (0052BF40): calls ScriptString_Copy
void AeThreadFunctor9_ent_ent_str_i_f_f_f_f_b_Invoke(X86Context& c) {
    Push(c, c.ecx);  // 0052BF40 push ecx
    Push(c, c.esi);  // 0052BF41 push esi
    c.esi = c.ecx;  // 0052BF42 mov esi, ecx
    c.ecx = R32(c.esi + 0x24u);  // 0052BF44 mov ecx, [esi+0x24]
    c.edx = R32(c.esi + 0x20u);  // 0052BF47 mov edx, [esi+0x20]
    c.eax = 0u;  // 0052BF4A xor eax, eax
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x28u)));  // 0052BF4C mov al, byte ptr [esi+0x28]
    Push(c, c.eax);  // 0052BF4F push eax
    c.eax = R32(c.esi + 0x1Cu);  // 0052BF50 mov eax, [esi+0x1C]
    Push(c, c.ecx);  // 0052BF53 push ecx
    c.ecx = R32(c.esi + 0x18u);  // 0052BF54 mov ecx, [esi+0x18]
    Push(c, c.edx);  // 0052BF57 push edx
    c.edx = R32(c.esi + 0x14u);  // 0052BF58 mov edx, [esi+0x14]
    Push(c, c.eax);  // 0052BF5B push eax
    Push(c, c.ecx);  // 0052BF5C push ecx
    Push(c, c.edx);  // 0052BF5D push edx
    Push(c, c.ecx);  // 0052BF5E push ecx
    c.eax = c.esi + 0x10u;  // 0052BF5F lea eax, [esi+0x10]
    c.ecx = c.esp;  // 0052BF62 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0052BF64 mov [esp+0x20], esp
    Push(c, c.eax);  // 0052BF68 push eax
    CallAt(c, 0x0011D5E0, 0x0052BF6E);  // 0052BF69 call 0x0011D5E0
    Push(c, c.ecx);  // 0052BF6E push ecx
    c.ecx = R32(c.esi + 0xCu);  // 0052BF6F mov ecx, [esi+0x0C]
    c.eax = c.esp;  // 0052BF72 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0052BF74 mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 0052BF78 mov [eax], ecx
    c.edx = R32(c.esi + 0x8u);  // 0052BF7A mov edx, [esi+0x08]
    Push(c, c.ecx);  // 0052BF7D push ecx
    c.eax = c.esp;  // 0052BF7E mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0052BF80 mov [esp+0x28], esp
    W32(c.eax, c.edx);  // 0052BF84 mov [eax], edx
    CallAt(c, R32(c.esi + 0x4u), 0x0052BF89);  // 0052BF86 call [esi+0x04]
    c.esp = c.esp + 0x24u;  // 0052BF89 add esp, 0x24
    c.esi = Pop(c);  // 0052BF8C pop esi
    c.ecx = Pop(c);  // 0052BF8D pop ecx
    return Ret(c);  // 0052BF8E ret
}

// AeThreadFunctor9_ent_i_f_f_f_f_i_i_i_Invoke (0052BFB0): 
void AeThreadFunctor9_ent_i_f_f_f_f_i_i_i_Invoke(X86Context& c) {
    c.eax = R32(c.ecx + 0x28u);  // 0052BFB0 mov eax, [ecx+0x28]
    c.edx = R32(c.ecx + 0x24u);  // 0052BFB3 mov edx, [ecx+0x24]
    Push(c, c.eax);  // 0052BFB6 push eax
    c.eax = R32(c.ecx + 0x20u);  // 0052BFB7 mov eax, [ecx+0x20]
    Push(c, c.edx);  // 0052BFBA push edx
    c.edx = R32(c.ecx + 0x1Cu);  // 0052BFBB mov edx, [ecx+0x1C]
    Push(c, c.eax);  // 0052BFBE push eax
    c.eax = R32(c.ecx + 0x18u);  // 0052BFBF mov eax, [ecx+0x18]
    Push(c, c.edx);  // 0052BFC2 push edx
    c.edx = R32(c.ecx + 0x14u);  // 0052BFC3 mov edx, [ecx+0x14]
    Push(c, c.eax);  // 0052BFC6 push eax
    c.eax = R32(c.ecx + 0x10u);  // 0052BFC7 mov eax, [ecx+0x10]
    Push(c, c.edx);  // 0052BFCA push edx
    c.edx = R32(c.ecx + 0xCu);  // 0052BFCB mov edx, [ecx+0x0C]
    Push(c, c.eax);  // 0052BFCE push eax
    Push(c, c.edx);  // 0052BFCF push edx
    c.edx = R32(c.ecx + 0x8u);  // 0052BFD0 mov edx, [ecx+0x08]
    Push(c, c.ecx);  // 0052BFD3 push ecx
    c.eax = c.esp;  // 0052BFD4 mov eax, esp
    W32(c.eax, c.edx);  // 0052BFD6 mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x0052BFDB);  // 0052BFD8 call [ecx+0x04]
    c.esp = c.esp + 0x24u;  // 0052BFDB add esp, 0x24
    return Ret(c);  // 0052BFDE ret
}

// AeThreadFunctor4_ent_ent_str_b_KASSPASS_Ctor (0052C000): calls ScriptString_Copy; an SEH frame; ret 0x14
void AeThreadFunctor4_ent_ent_str_b_KASSPASS_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0052C000 push 0xFFFFFFFF
    Push(c, 0x349128u);  // 0052C002 push 0x349128
    c.eax = R32(c.fs_base);  // 0052C007 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0052C00D push eax
    W32(c.fs_base, c.esp);  // 0052C00E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0052C015 push ecx
    Push(c, c.esi);  // 0052C016 push esi
    c.esi = c.ecx;  // 0052C017 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0052C019 mov [esp+0x04], esi
    c.eax = R32(c.esp + 0x18u);  // 0052C01D mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 0052C021 mov ecx, [esp+0x1C]
    W32(c.esi + 0x4u, c.eax);  // 0052C025 mov [esi+0x04], eax
    c.eax = R32(c.esp + 0x20u);  // 0052C028 mov eax, [esp+0x20]
    W32(c.esi, 0x7FFB60u);  // 0052C02C mov dword ptr [esi], 0x7FFB60
    c.edx = R32(c.ecx);  // 0052C032 mov edx, [ecx]
    W32(c.esi + 0x8u, c.edx);  // 0052C034 mov [esi+0x08], edx
    c.ecx = R32(c.eax);  // 0052C037 mov ecx, [eax]
    c.edx = R32(c.esp + 0x24u);  // 0052C039 mov edx, [esp+0x24]
    W32(c.esi + 0xCu, c.ecx);  // 0052C03D mov [esi+0x0C], ecx
    Push(c, c.edx);  // 0052C040 push edx
    c.ecx = c.esi + 0x10u;  // 0052C041 lea ecx, [esi+0x10]
    W32(c.esp + 0x14u, 0x0u);  // 0052C044 mov dword ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D5E0, 0x0052C051);  // 0052C04C call 0x0011D5E0
    c.eax = R32(c.esp + 0x28u);  // 0052C051 mov eax, [esp+0x28]
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0052C055 mov cl, byte ptr [eax]
    W8(c.esi + 0x14u, uint8_t((c.ecx & 0xFF)));  // 0052C057 mov byte ptr [esi+0x14], cl
    c.ecx = R32(c.esp + 0x8u);  // 0052C05A mov ecx, [esp+0x08]
    c.eax = c.esi;  // 0052C05E mov eax, esi
    c.esi = Pop(c);  // 0052C060 pop esi
    W32(c.fs_base, c.ecx);  // 0052C061 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0052C068 add esp, 0x10
    return Ret(c, 0x14);  // 0052C06B ret 0x14
}

// AeThreadFunctor4_ent_ent_str_b_Invoke (0052C070): calls ScriptString_Copy
void AeThreadFunctor4_ent_ent_str_b_Invoke(X86Context& c) {
    Push(c, c.ecx);  // 0052C070 push ecx
    Push(c, c.esi);  // 0052C071 push esi
    c.esi = c.ecx;  // 0052C072 mov esi, ecx
    c.eax = 0u;  // 0052C074 xor eax, eax
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x14u)));  // 0052C076 mov al, byte ptr [esi+0x14]
    c.edx = c.esi + 0x10u;  // 0052C079 lea edx, [esi+0x10]
    Push(c, c.eax);  // 0052C07C push eax
    Push(c, c.ecx);  // 0052C07D push ecx
    c.ecx = c.esp;  // 0052C07E mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 0052C080 mov [esp+0x0C], esp
    Push(c, c.edx);  // 0052C084 push edx
    CallAt(c, 0x0011D5E0, 0x0052C08A);  // 0052C085 call 0x0011D5E0
    Push(c, c.ecx);  // 0052C08A push ecx
    c.ecx = R32(c.esi + 0xCu);  // 0052C08B mov ecx, [esi+0x0C]
    c.eax = c.esp;  // 0052C08E mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0052C090 mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 0052C094 mov [eax], ecx
    c.edx = R32(c.esi + 0x8u);  // 0052C096 mov edx, [esi+0x08]
    Push(c, c.ecx);  // 0052C099 push ecx
    c.eax = c.esp;  // 0052C09A mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0052C09C mov [esp+0x14], esp
    W32(c.eax, c.edx);  // 0052C0A0 mov [eax], edx
    CallAt(c, R32(c.esi + 0x4u), 0x0052C0A5);  // 0052C0A2 call [esi+0x04]
    c.esp = c.esp + 0x10u;  // 0052C0A5 add esp, 0x10
    c.esi = Pop(c);  // 0052C0A8 pop esi
    c.ecx = Pop(c);  // 0052C0A9 pop ecx
    return Ret(c);  // 0052C0AA ret
}

// AeThreadFunctor4_ent_ent_ent_ent_Invoke (0052C0B0): 
void AeThreadFunctor4_ent_ent_ent_ent_Invoke(X86Context& c) {
    c.edx = R32(c.ecx + 0x14u);  // 0052C0B0 mov edx, [ecx+0x14]
    Push(c, c.ecx);  // 0052C0B3 push ecx
    c.eax = c.esp;  // 0052C0B4 mov eax, esp
    W32(c.eax, c.edx);  // 0052C0B6 mov [eax], edx
    c.edx = R32(c.ecx + 0x10u);  // 0052C0B8 mov edx, [ecx+0x10]
    Push(c, c.ecx);  // 0052C0BB push ecx
    c.eax = c.esp;  // 0052C0BC mov eax, esp
    W32(c.eax, c.edx);  // 0052C0BE mov [eax], edx
    c.edx = R32(c.ecx + 0xCu);  // 0052C0C0 mov edx, [ecx+0x0C]
    Push(c, c.ecx);  // 0052C0C3 push ecx
    c.eax = c.esp;  // 0052C0C4 mov eax, esp
    W32(c.eax, c.edx);  // 0052C0C6 mov [eax], edx
    c.edx = R32(c.ecx + 0x8u);  // 0052C0C8 mov edx, [ecx+0x08]
    Push(c, c.ecx);  // 0052C0CB push ecx
    c.eax = c.esp;  // 0052C0CC mov eax, esp
    W32(c.eax, c.edx);  // 0052C0CE mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x0052C0D3);  // 0052C0D0 call [ecx+0x04]
    c.esp = c.esp + 0x10u;  // 0052C0D3 add esp, 0x10
    return Ret(c);  // 0052C0D6 ret
}

// AeThreadFunctor4_ent_ent_str_pathnode_Invoke (0052C150): calls ScriptString_Copy
void AeThreadFunctor4_ent_ent_str_pathnode_Invoke(X86Context& c) {
    Push(c, c.ecx);  // 0052C150 push ecx
    Push(c, c.esi);  // 0052C151 push esi
    c.esi = c.ecx;  // 0052C152 mov esi, ecx
    c.eax = R32(c.esi + 0x14u);  // 0052C154 mov eax, [esi+0x14]
    Push(c, c.eax);  // 0052C157 push eax
    Push(c, c.ecx);  // 0052C158 push ecx
    c.edx = c.esi + 0x10u;  // 0052C159 lea edx, [esi+0x10]
    c.ecx = c.esp;  // 0052C15C mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 0052C15E mov [esp+0x0C], esp
    Push(c, c.edx);  // 0052C162 push edx
    CallAt(c, 0x0011D5E0, 0x0052C168);  // 0052C163 call 0x0011D5E0
    Push(c, c.ecx);  // 0052C168 push ecx
    c.ecx = R32(c.esi + 0xCu);  // 0052C169 mov ecx, [esi+0x0C]
    c.eax = c.esp;  // 0052C16C mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0052C16E mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 0052C172 mov [eax], ecx
    c.edx = R32(c.esi + 0x8u);  // 0052C174 mov edx, [esi+0x08]
    Push(c, c.ecx);  // 0052C177 push ecx
    c.eax = c.esp;  // 0052C178 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0052C17A mov [esp+0x14], esp
    W32(c.eax, c.edx);  // 0052C17E mov [eax], edx
    CallAt(c, R32(c.esi + 0x4u), 0x0052C183);  // 0052C180 call [esi+0x04]
    c.esp = c.esp + 0x10u;  // 0052C183 add esp, 0x10
    c.esi = Pop(c);  // 0052C186 pop esi
    c.ecx = Pop(c);  // 0052C187 pop ecx
    return Ret(c);  // 0052C188 ret
}

// AeThreadFunctor5_ent_ent_b_f_b_Invoke (0052C220): 
void AeThreadFunctor5_ent_ent_b_f_b_Invoke(X86Context& c) {
    c.edx = R32(c.ecx + 0x14u);  // 0052C220 mov edx, [ecx+0x14]
    c.eax = 0u;  // 0052C223 xor eax, eax
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x18u)));  // 0052C225 mov al, byte ptr [ecx+0x18]
    Push(c, c.eax);  // 0052C228 push eax
    c.eax = 0u;  // 0052C229 xor eax, eax
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x10u)));  // 0052C22B mov al, byte ptr [ecx+0x10]
    Push(c, c.edx);  // 0052C22E push edx
    c.edx = R32(c.ecx + 0xCu);  // 0052C22F mov edx, [ecx+0x0C]
    Push(c, c.eax);  // 0052C232 push eax
    Push(c, c.ecx);  // 0052C233 push ecx
    c.eax = c.esp;  // 0052C234 mov eax, esp
    W32(c.eax, c.edx);  // 0052C236 mov [eax], edx
    c.edx = R32(c.ecx + 0x8u);  // 0052C238 mov edx, [ecx+0x08]
    Push(c, c.ecx);  // 0052C23B push ecx
    c.eax = c.esp;  // 0052C23C mov eax, esp
    W32(c.eax, c.edx);  // 0052C23E mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x0052C243);  // 0052C240 call [ecx+0x04]
    c.esp = c.esp + 0x14u;  // 0052C243 add esp, 0x14
    return Ret(c);  // 0052C246 ret
}

// AeThreadFunctor7_ent_i_i_i_i_i_str_KASSPASS_Ctor (0052C250): calls ScriptString_Copy; an SEH frame; ret 0x20
void AeThreadFunctor7_ent_i_i_i_i_i_str_KASSPASS_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0052C250 push 0xFFFFFFFF
    Push(c, 0x349128u);  // 0052C252 push 0x349128
    c.eax = R32(c.fs_base);  // 0052C257 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0052C25D push eax
    W32(c.fs_base, c.esp);  // 0052C25E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0052C265 push ecx
    Push(c, c.esi);  // 0052C266 push esi
    c.esi = c.ecx;  // 0052C267 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0052C269 mov [esp+0x04], esi
    c.eax = R32(c.esp + 0x18u);  // 0052C26D mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 0052C271 mov ecx, [esp+0x1C]
    W32(c.esi + 0x4u, c.eax);  // 0052C275 mov [esi+0x04], eax
    c.eax = R32(c.esp + 0x20u);  // 0052C278 mov eax, [esp+0x20]
    W32(c.esi, 0x7FFBB4u);  // 0052C27C mov dword ptr [esi], 0x7FFBB4
    c.edx = R32(c.ecx);  // 0052C282 mov edx, [ecx]
    W32(c.esi + 0x8u, c.edx);  // 0052C284 mov [esi+0x08], edx
    c.ecx = R32(c.eax);  // 0052C287 mov ecx, [eax]
    c.edx = R32(c.esp + 0x24u);  // 0052C289 mov edx, [esp+0x24]
    W32(c.esi + 0xCu, c.ecx);  // 0052C28D mov [esi+0x0C], ecx
    c.eax = R32(c.edx);  // 0052C290 mov eax, [edx]
    c.ecx = R32(c.esp + 0x28u);  // 0052C292 mov ecx, [esp+0x28]
    W32(c.esi + 0x10u, c.eax);  // 0052C296 mov [esi+0x10], eax
    c.edx = R32(c.ecx);  // 0052C299 mov edx, [ecx]
    c.eax = R32(c.esp + 0x2Cu);  // 0052C29B mov eax, [esp+0x2C]
    W32(c.esi + 0x14u, c.edx);  // 0052C29F mov [esi+0x14], edx
    c.ecx = R32(c.eax);  // 0052C2A2 mov ecx, [eax]
    c.edx = R32(c.esp + 0x30u);  // 0052C2A4 mov edx, [esp+0x30]
    W32(c.esi + 0x18u, c.ecx);  // 0052C2A8 mov [esi+0x18], ecx
    c.ecx = R32(c.esp + 0x34u);  // 0052C2AB mov ecx, [esp+0x34]
    c.eax = R32(c.edx);  // 0052C2AF mov eax, [edx]
    Push(c, c.ecx);  // 0052C2B1 push ecx
    c.ecx = c.esi + 0x20u;  // 0052C2B2 lea ecx, [esi+0x20]
    W32(c.esp + 0x14u, 0x0u);  // 0052C2B5 mov dword ptr [esp+0x14], 0x00
    W32(c.esi + 0x1Cu, c.eax);  // 0052C2BD mov [esi+0x1C], eax
    CallAt(c, 0x0011D5E0, 0x0052C2C5);  // 0052C2C0 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x8u);  // 0052C2C5 mov ecx, [esp+0x08]
    c.eax = c.esi;  // 0052C2C9 mov eax, esi
    c.esi = Pop(c);  // 0052C2CB pop esi
    W32(c.fs_base, c.ecx);  // 0052C2CC mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0052C2D3 add esp, 0x10
    return Ret(c, 0x20);  // 0052C2D6 ret 0x20
}

// AeThreadFunctor7_ent_i_i_i_i_i_str_Invoke (0052C2E0): calls ScriptString_Copy
void AeThreadFunctor7_ent_i_i_i_i_i_str_Invoke(X86Context& c) {
    Push(c, c.ecx);  // 0052C2E0 push ecx
    Push(c, c.esi);  // 0052C2E1 push esi
    c.esi = c.ecx;  // 0052C2E2 mov esi, ecx
    Push(c, c.ecx);  // 0052C2E4 push ecx
    c.eax = c.esi + 0x20u;  // 0052C2E5 lea eax, [esi+0x20]
    c.ecx = c.esp;  // 0052C2E8 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0052C2EA mov [esp+0x08], esp
    Push(c, c.eax);  // 0052C2EE push eax
    CallAt(c, 0x0011D5E0, 0x0052C2F4);  // 0052C2EF call 0x0011D5E0
    c.ecx = R32(c.esi + 0x1Cu);  // 0052C2F4 mov ecx, [esi+0x1C]
    c.edx = R32(c.esi + 0x18u);  // 0052C2F7 mov edx, [esi+0x18]
    c.eax = R32(c.esi + 0x14u);  // 0052C2FA mov eax, [esi+0x14]
    Push(c, c.ecx);  // 0052C2FD push ecx
    c.ecx = R32(c.esi + 0x10u);  // 0052C2FE mov ecx, [esi+0x10]
    Push(c, c.edx);  // 0052C301 push edx
    c.edx = R32(c.esi + 0xCu);  // 0052C302 mov edx, [esi+0x0C]
    Push(c, c.eax);  // 0052C305 push eax
    Push(c, c.ecx);  // 0052C306 push ecx
    Push(c, c.edx);  // 0052C307 push edx
    Push(c, c.ecx);  // 0052C308 push ecx
    c.ecx = R32(c.esi + 0x8u);  // 0052C309 mov ecx, [esi+0x08]
    c.eax = c.esp;  // 0052C30C mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0052C30E mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 0052C312 mov [eax], ecx
    CallAt(c, R32(c.esi + 0x4u), 0x0052C317);  // 0052C314 call [esi+0x04]
    c.esp = c.esp + 0x1Cu;  // 0052C317 add esp, 0x1C
    c.esi = Pop(c);  // 0052C31A pop esi
    c.ecx = Pop(c);  // 0052C31B pop ecx
    return Ret(c);  // 0052C31C ret
}

// AeThreadFunctor7_ent_ent_b_b_f_b_i_Invoke (0052C320): 
void AeThreadFunctor7_ent_ent_b_b_f_b_i_Invoke(X86Context& c) {
    c.eax = R32(c.ecx + 0x1Cu);  // 0052C320 mov eax, [ecx+0x1C]
    c.edx = 0u;  // 0052C323 xor edx, edx
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x18u)));  // 0052C325 mov dl, byte ptr [ecx+0x18]
    Push(c, c.eax);  // 0052C328 push eax
    c.eax = R32(c.ecx + 0x14u);  // 0052C329 mov eax, [ecx+0x14]
    Push(c, c.edx);  // 0052C32C push edx
    Push(c, c.eax);  // 0052C32D push eax
    c.edx = 0u;  // 0052C32E xor edx, edx
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x11u)));  // 0052C330 mov dl, byte ptr [ecx+0x11]
    c.eax = 0u;  // 0052C333 xor eax, eax
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x10u)));  // 0052C335 mov al, byte ptr [ecx+0x10]
    Push(c, c.edx);  // 0052C338 push edx
    c.edx = R32(c.ecx + 0xCu);  // 0052C339 mov edx, [ecx+0x0C]
    Push(c, c.eax);  // 0052C33C push eax
    Push(c, c.ecx);  // 0052C33D push ecx
    c.eax = c.esp;  // 0052C33E mov eax, esp
    W32(c.eax, c.edx);  // 0052C340 mov [eax], edx
    c.edx = R32(c.ecx + 0x8u);  // 0052C342 mov edx, [ecx+0x08]
    Push(c, c.ecx);  // 0052C345 push ecx
    c.eax = c.esp;  // 0052C346 mov eax, esp
    W32(c.eax, c.edx);  // 0052C348 mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x0052C34D);  // 0052C34A call [ecx+0x04]
    c.esp = c.esp + 0x1Cu;  // 0052C34D add esp, 0x1C
    return Ret(c);  // 0052C350 ret
}

// AeThreadFunctor3_ent_str_b_KASSPASS_Ctor (0052C360): calls ScriptString_Copy; an SEH frame; ret 0x10
void AeThreadFunctor3_ent_str_b_KASSPASS_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0052C360 push 0xFFFFFFFF
    Push(c, 0x349128u);  // 0052C362 push 0x349128
    c.eax = R32(c.fs_base);  // 0052C367 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0052C36D push eax
    W32(c.fs_base, c.esp);  // 0052C36E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0052C375 push ecx
    Push(c, c.esi);  // 0052C376 push esi
    c.esi = c.ecx;  // 0052C377 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0052C379 mov [esp+0x04], esi
    c.eax = R32(c.esp + 0x18u);  // 0052C37D mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 0052C381 mov ecx, [esp+0x1C]
    W32(c.esi + 0x4u, c.eax);  // 0052C385 mov [esi+0x04], eax
    c.eax = R32(c.esp + 0x20u);  // 0052C388 mov eax, [esp+0x20]
    W32(c.esi, 0x7FFBCCu);  // 0052C38C mov dword ptr [esi], 0x7FFBCC
    c.edx = R32(c.ecx);  // 0052C392 mov edx, [ecx]
    Push(c, c.eax);  // 0052C394 push eax
    c.ecx = c.esi + 0xCu;  // 0052C395 lea ecx, [esi+0x0C]
    W32(c.esp + 0x14u, 0x0u);  // 0052C398 mov dword ptr [esp+0x14], 0x00
    W32(c.esi + 0x8u, c.edx);  // 0052C3A0 mov [esi+0x08], edx
    CallAt(c, 0x0011D5E0, 0x0052C3A8);  // 0052C3A3 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x24u);  // 0052C3A8 mov ecx, [esp+0x24]
    SetLow8(c.edx, uint32_t(R8(c.ecx)));  // 0052C3AC mov dl, byte ptr [ecx]
    c.ecx = R32(c.esp + 0x8u);  // 0052C3AE mov ecx, [esp+0x08]
    W8(c.esi + 0x10u, uint8_t((c.edx & 0xFF)));  // 0052C3B2 mov byte ptr [esi+0x10], dl
    c.eax = c.esi;  // 0052C3B5 mov eax, esi
    c.esi = Pop(c);  // 0052C3B7 pop esi
    W32(c.fs_base, c.ecx);  // 0052C3B8 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0052C3BF add esp, 0x10
    return Ret(c, 0x10);  // 0052C3C2 ret 0x10
}

// AeThreadFunctor3_ent_str_b_Invoke (0052C3D0): calls ScriptString_Copy
void AeThreadFunctor3_ent_str_b_Invoke(X86Context& c) {
    Push(c, c.ecx);  // 0052C3D0 push ecx
    Push(c, c.esi);  // 0052C3D1 push esi
    c.esi = c.ecx;  // 0052C3D2 mov esi, ecx
    c.eax = 0u;  // 0052C3D4 xor eax, eax
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x10u)));  // 0052C3D6 mov al, byte ptr [esi+0x10]
    c.edx = c.esi + 0xCu;  // 0052C3D9 lea edx, [esi+0x0C]
    Push(c, c.eax);  // 0052C3DC push eax
    Push(c, c.ecx);  // 0052C3DD push ecx
    c.ecx = c.esp;  // 0052C3DE mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 0052C3E0 mov [esp+0x0C], esp
    Push(c, c.edx);  // 0052C3E4 push edx
    CallAt(c, 0x0011D5E0, 0x0052C3EA);  // 0052C3E5 call 0x0011D5E0
    Push(c, c.ecx);  // 0052C3EA push ecx
    c.ecx = R32(c.esi + 0x8u);  // 0052C3EB mov ecx, [esi+0x08]
    c.eax = c.esp;  // 0052C3EE mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0052C3F0 mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 0052C3F4 mov [eax], ecx
    CallAt(c, R32(c.esi + 0x4u), 0x0052C3F9);  // 0052C3F6 call [esi+0x04]
    c.esp = c.esp + 0xCu;  // 0052C3F9 add esp, 0x0C
    c.esi = Pop(c);  // 0052C3FC pop esi
    c.ecx = Pop(c);  // 0052C3FD pop ecx
    return Ret(c);  // 0052C3FE ret
}

// BroLvl_kasspass_AllocZeroed (0052C470): a block allocated (Scr_Alloc) and cleared; calls Scr_Alloc; a loop; ret 0x4
void BroLvl_kasspass_AllocZeroed(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0052C470 push esi
    c.esi = R32(c.esp + 0x8u);  // 0052C471 mov esi, [esp+0x08]
    c.esi = c.esi << 2u;  // 0052C475 shl esi, 0x02
    Push(c, 0x4u);  // 0052C478 push 0x04
    Push(c, c.esi);  // 0052C47A push esi
    CallAt(c, 0x002FB3D0, 0x0052C480);  // 0052C47B call 0x002FB3D0
    c.edx = c.esi + c.eax * 1;  // 0052C480 lea edx, [esi+eax*1]
    c.esp = c.esp + 0x8u;  // 0052C483 add esp, 0x08
    ua = c.eax; ub = c.edx;
    c.ecx = c.eax;  // 0052C488 mov ecx, eax
    c.esi = Pop(c);  // 0052C48A pop esi
    if (ua == ub) goto loc_0052C4A7;  // 0052C48B jz 0x0052C4A7
    c.ecx = c.ecx;  // 0052C48D lea ecx, [ecx]
loc_0052C490:
    if (c.ecx != 0) {  // 0052C492 jz 0x0052C4A0
        LoadSS(c, 0, R32(0x922EACu));  // 0052C494 movss xmm0, dword ptr [0x00922EAC]
        W32(c.ecx, c.xmm[0].u[0]);  // 0052C49C movss [ecx], xmm0
    }
    c.ecx = c.ecx + 0x4u;  // 0052C4A0 add ecx, 0x04
    if (c.ecx != c.edx) goto loc_0052C490;  // 0052C4A5 jnz 0x0052C490
loc_0052C4A7:
    return Ret(c, 0x4);  // 0052C4A7 ret 0x04
}

// BroLvl_kasspass_MakeStringEntry (0052C4B0): a string entry made (ScriptString_FromRep); calls ScriptString_FromRep; an SEH frame
void BroLvl_kasspass_MakeStringEntry(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0052C4B0 push 0xFFFFFFFF
    Push(c, 0x345E28u);  // 0052C4B2 push 0x345E28
    c.eax = R32(c.fs_base);  // 0052C4B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0052C4BD push eax
    W32(c.fs_base, c.esp);  // 0052C4BE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0052C4C5 push ecx
    Push(c, c.esi);  // 0052C4C6 push esi
    c.esi = c.ecx;  // 0052C4C7 mov esi, ecx
    Push(c, 0x0u);  // 0052C4C9 push 0x00
    W32(c.esp + 0x8u, c.esi);  // 0052C4CB mov [esp+0x08], esi
    CallAt(c, 0x0011D5D0, 0x0052C4D4);  // 0052C4CF call 0x0011D5D0
    Push(c, 0x0u);  // 0052C4D4 push 0x00
    c.ecx = c.esi + 0x4u;  // 0052C4D6 lea ecx, [esi+0x04]
    W32(c.esp + 0x14u, 0x0u);  // 0052C4D9 mov dword ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D5D0, 0x0052C4E6);  // 0052C4E1 call 0x0011D5D0
    c.eax = R32(0x922EC0u);  // 0052C4E6 mov eax, [0x00922EC0]
    W32(c.esi + 0x8u, c.eax);  // 0052C4EB mov [esi+0x08], eax
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0052C4EE mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0xCu, uint8_t((c.ecx & 0xFF)));  // 0052C4F4 mov byte ptr [esi+0x0C], cl
    c.ecx = R32(c.esp + 0x8u);  // 0052C4F7 mov ecx, [esp+0x08]
    c.eax = c.esi;  // 0052C4FB mov eax, esi
    c.esi = Pop(c);  // 0052C4FD pop esi
    W32(c.fs_base, c.ecx);  // 0052C4FE mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0052C505 add esp, 0x10
    return Ret(c);  // 0052C508 ret
}

// BroLvl_kasspass_CopyEntry (0052C510): an entry copied
void BroLvl_kasspass_CopyEntry(X86Context& c) {
    c.eax = c.ecx;  // 0052C510 mov eax, ecx
    W32(c.eax, 0x0u);  // 0052C512 mov dword ptr [eax], 0x00
    W32(c.eax + 0x4u, 0x0u);  // 0052C518 mov dword ptr [eax+0x04], 0x00
    c.ecx = R32(0x922EC0u);  // 0052C51F mov ecx, [0x00922EC0]
    W32(c.eax + 0x8u, c.ecx);  // 0052C525 mov [eax+0x08], ecx
    c.ecx = R32(0x922EC0u);  // 0052C528 mov ecx, [0x00922EC0]
    W32(c.eax + 0xCu, c.ecx);  // 0052C52E mov [eax+0x0C], ecx
    c.ecx = R32(0x922EC0u);  // 0052C531 mov ecx, [0x00922EC0]
    W32(c.eax + 0x10u, c.ecx);  // 0052C537 mov [eax+0x10], ecx
    LoadSS(c, 0, R32(0x922EACu));  // 0052C53A movss xmm0, dword ptr [0x00922EAC]
    W32(c.eax + 0x14u, c.xmm[0].u[0]);  // 0052C542 movss [eax+0x14], xmm0
    c.edx = c.eax + 0x4u;  // 0052C547 lea edx, [eax+0x04]
    W32(c.edx + 0x14u, 0x0u);  // 0052C54A mov dword ptr [edx+0x14], 0x00
    c.ecx = R32(0x922EC0u);  // 0052C551 mov ecx, [0x00922EC0]
    W32(c.edx + 0x18u, c.ecx);  // 0052C557 mov [edx+0x18], ecx
    c.ecx = R32(0x922EC0u);  // 0052C55A mov ecx, [0x00922EC0]
    W32(c.edx + 0x1Cu, c.ecx);  // 0052C560 mov [edx+0x1C], ecx
    c.ecx = R32(0x922EC0u);  // 0052C563 mov ecx, [0x00922EC0]
    W32(c.edx + 0x20u, c.ecx);  // 0052C569 mov [edx+0x20], ecx
    LoadSS(c, 0, R32(0x922EACu));  // 0052C56C movss xmm0, dword ptr [0x00922EAC]
    c.edx = c.edx + 0x14u;  // 0052C574 add edx, 0x14
    W32(c.edx + 0x10u, c.xmm[0].u[0]);  // 0052C577 movss [edx+0x10], xmm0
    W32(c.edx + 0x14u, 0x0u);  // 0052C57C mov dword ptr [edx+0x14], 0x00
    c.ecx = R32(0x922EC0u);  // 0052C583 mov ecx, [0x00922EC0]
    W32(c.edx + 0x18u, c.ecx);  // 0052C589 mov [edx+0x18], ecx
    c.ecx = R32(0x922EC0u);  // 0052C58C mov ecx, [0x00922EC0]
    c.edx = c.edx + 0x14u;  // 0052C592 add edx, 0x14
    W32(c.edx + 0x8u, c.ecx);  // 0052C595 mov [edx+0x08], ecx
    c.ecx = R32(0x922EC0u);  // 0052C598 mov ecx, [0x00922EC0]
    W32(c.edx + 0xCu, c.ecx);  // 0052C59E mov [edx+0x0C], ecx
    LoadSS(c, 0, R32(0x922EACu));  // 0052C5A1 movss xmm0, dword ptr [0x00922EAC]
    W32(c.edx + 0x10u, c.xmm[0].u[0]);  // 0052C5A9 movss [edx+0x10], xmm0
    W32(c.edx + 0x14u, 0x0u);  // 0052C5AE mov dword ptr [edx+0x14], 0x00
    c.ecx = R32(0x922EC0u);  // 0052C5B5 mov ecx, [0x00922EC0]
    c.edx = c.edx + 0x14u;  // 0052C5BB add edx, 0x14
    W32(c.edx + 0x4u, c.ecx);  // 0052C5BE mov [edx+0x04], ecx
    c.ecx = R32(0x922EC0u);  // 0052C5C1 mov ecx, [0x00922EC0]
    W32(c.edx + 0x8u, c.ecx);  // 0052C5C7 mov [edx+0x08], ecx
    c.ecx = R32(0x922EC0u);  // 0052C5CA mov ecx, [0x00922EC0]
    W32(c.edx + 0xCu, c.ecx);  // 0052C5D0 mov [edx+0x0C], ecx
    LoadSS(c, 0, R32(0x922EACu));  // 0052C5D3 movss xmm0, dword ptr [0x00922EAC]
    W32(c.edx + 0x10u, c.xmm[0].u[0]);  // 0052C5DB movss [edx+0x10], xmm0
    return Ret(c);  // 0052C5E0 ret
}

// AeThreadFunctor3_ent_str_RespawnerAttributes_KASSPASS_Invoke (0052C5F0): calls FUN_0052ba50, ScriptString_Copy; an SEH frame
void AeThreadFunctor3_ent_str_RespawnerAttributes_KASSPASS_Invoke(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0052C5F0 push 0xFFFFFFFF
    Push(c, 0x349168u);  // 0052C5F2 push 0x349168
    c.eax = R32(c.fs_base);  // 0052C5F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0052C5FD push eax
    W32(c.fs_base, c.esp);  // 0052C5FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0052C605 sub esp, 0x08
    Push(c, c.esi);  // 0052C608 push esi
    c.esi = c.ecx;  // 0052C609 mov esi, ecx
    c.esp = c.esp - 0xE0u;  // 0052C60B sub esp, 0xE0
    c.eax = c.esi + 0x10u;  // 0052C611 lea eax, [esi+0x10]
    c.ecx = c.esp;  // 0052C614 mov ecx, esp
    W32(c.esp + 0xE4u, c.esp);  // 0052C616 mov [esp+0xE4], esp
    Push(c, c.eax);  // 0052C61D push eax
    CallAt(c, 0x0052BA50, 0x0052C623);  // 0052C61E call 0x0052BA50
    Push(c, c.ecx);  // 0052C623 push ecx
    c.edx = c.esi + 0xCu;  // 0052C624 lea edx, [esi+0x0C]
    c.ecx = c.esp;  // 0052C627 mov ecx, esp
    W32(c.esp + 0xECu, c.esp);  // 0052C629 mov [esp+0xEC], esp
    Push(c, c.edx);  // 0052C630 push edx
    W32(c.esp + 0xFCu, 0x0u);  // 0052C631 mov dword ptr [esp+0xFC], 0x00
    CallAt(c, 0x0011D5E0, 0x0052C641);  // 0052C63C call 0x0011D5E0
    Push(c, c.ecx);  // 0052C641 push ecx
    c.ecx = R32(c.esi + 0x8u);  // 0052C642 mov ecx, [esi+0x08]
    c.eax = c.esp;  // 0052C645 mov eax, esp
    W32(c.esp + 0xF0u, c.esp);  // 0052C647 mov [esp+0xF0], esp
    W32(c.eax, c.ecx);  // 0052C64E mov [eax], ecx
    W32(c.esp + 0xFCu, 0xFFFFFFFFu);  // 0052C650 mov dword ptr [esp+0xFC], 0xFFFFFFFF
    CallAt(c, R32(c.esi + 0x4u), 0x0052C65E);  // 0052C65B call [esi+0x04]
    c.ecx = R32(c.esp + 0xF4u);  // 0052C65E mov ecx, [esp+0xF4]
    c.esp = c.esp + 0xE8u;  // 0052C665 add esp, 0xE8
    W32(c.fs_base, c.ecx);  // 0052C66B mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0052C672 pop esi
    c.esp = c.esp + 0x14u;  // 0052C673 add esp, 0x14
    return Ret(c);  // 0052C676 ret
}

// BroLvl_kasspass_ClearEntries (0052C680): the entries of a block cleared; a loop; ret 0x4
void BroLvl_kasspass_ClearEntries(X86Context& c) {
    Push(c, c.ebx);  // 0052C680 push ebx
    c.eax = c.ecx;  // 0052C681 mov eax, ecx
    Push(c, c.esi);  // 0052C683 push esi
    Push(c, c.edi);  // 0052C684 push edi
    c.edi = R32(c.esp + 0x10u);  // 0052C685 mov edi, [esp+0x10]
    c.ecx = R32(c.edi);  // 0052C689 mov ecx, [edi]
    c.esi = c.eax + 0x4u;  // 0052C68B lea esi, [eax+0x04]
    W32(c.eax, c.ecx);  // 0052C68E mov [eax], ecx
    c.edx = c.esi;  // 0052C690 mov edx, esi
    c.edx = c.edx - c.eax;  // 0052C692 sub edx, eax
    c.ecx = c.eax;  // 0052C694 mov ecx, eax
    c.edx = c.edx + c.edi * 1 + 0x8u;  // 0052C696 lea edx, [edx+edi*1+0x08]
    c.ecx = c.ecx - c.edi;  // 0052C69A sub ecx, edi
    c.edi = 0x4u;  // 0052C69C mov edi, 0x04
loc_0052C6A1:
    c.ebx = R32(c.edx - 0x8u);  // 0052C6A1 mov ebx, [edx-0x08]
    W32(c.esi, c.ebx);  // 0052C6A4 mov [esi], ebx
    c.ebx = R32(c.edx - 0x4u);  // 0052C6A6 mov ebx, [edx-0x04]
    W32(c.esi + 0x4u, c.ebx);  // 0052C6A9 mov [esi+0x04], ebx
    c.ebx = R32(c.edx);  // 0052C6AC mov ebx, [edx]
    W32(c.ecx + c.edx * 1, c.ebx);  // 0052C6AE mov [ecx+edx*1], ebx
    c.ebx = R32(c.edx + 0x4u);  // 0052C6B1 mov ebx, [edx+0x04]
    W32(c.esi + 0xCu, c.ebx);  // 0052C6B4 mov [esi+0x0C], ebx
    c.ebx = R32(c.edx + 0x8u);  // 0052C6B7 mov ebx, [edx+0x08]
    W32(c.esi + 0x10u, c.ebx);  // 0052C6BA mov [esi+0x10], ebx
    c.esi = c.esi + 0x14u;  // 0052C6BD add esi, 0x14
    c.edx = c.edx + 0x14u;  // 0052C6C0 add edx, 0x14
    c.edi = c.edi - 1u;  // 0052C6C3 dec edi
    if (c.edi != 0) goto loc_0052C6A1;  // 0052C6C4 jnz 0x0052C6A1
    c.edi = Pop(c);  // 0052C6C6 pop edi
    c.esi = Pop(c);  // 0052C6C7 pop esi
    c.ebx = Pop(c);  // 0052C6C8 pop ebx
    return Ret(c, 0x4);  // 0052C6C9 ret 0x04
}

// Scr_StartThread_ent_ent_str_i_f_f_f_f_b_KASSPASS (0052C7F0): calls AeThreadFunctor9_ent_ent_str_i_f_f_f_f_b_KASSPASS_Ctor; the script interface's 0x922928, 0x92216C; an SEH frame
void Scr_StartThread_ent_ent_str_i_f_f_f_f_b_KASSPASS(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0052C7F0 push 0xFFFFFFFF
    Push(c, 0x34948Bu);  // 0052C7F2 push 0x34948B
    c.eax = R32(c.fs_base);  // 0052C7F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0052C7FD push eax
    W32(c.fs_base, c.esp);  // 0052C7FE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0052C805 push ecx
    Push(c, 0x2Cu);  // 0052C806 push 0x2C
    CallAt(c, R32(0x922928u), 0x0052C80E);  // 0052C808 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0052C80E add esp, 0x04
    W32(c.esp, c.eax);  // 0052C811 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 0052C816 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 0052C81E jz 0x0052C85B
        c.ecx = R32(c.esp + 0x48u);  // 0052C820 mov ecx, [esp+0x48]
        c.edx = R32(c.esp + 0x44u);  // 0052C824 mov edx, [esp+0x44]
        Push(c, c.ecx);  // 0052C828 push ecx
        c.ecx = R32(c.esp + 0x44u);  // 0052C829 mov ecx, [esp+0x44]
        Push(c, c.edx);  // 0052C82D push edx
        c.edx = R32(c.esp + 0x44u);  // 0052C82E mov edx, [esp+0x44]
        Push(c, c.ecx);  // 0052C832 push ecx
        c.ecx = R32(c.esp + 0x44u);  // 0052C833 mov ecx, [esp+0x44]
        Push(c, c.edx);  // 0052C837 push edx
        c.edx = R32(c.esp + 0x44u);  // 0052C838 mov edx, [esp+0x44]
        Push(c, c.ecx);  // 0052C83C push ecx
        c.ecx = R32(c.esp + 0x44u);  // 0052C83D mov ecx, [esp+0x44]
        Push(c, c.edx);  // 0052C841 push edx
        c.edx = R32(c.esp + 0x44u);  // 0052C842 mov edx, [esp+0x44]
        Push(c, c.ecx);  // 0052C846 push ecx
        Push(c, c.edx);  // 0052C847 push edx
        c.edx = R32(c.esp + 0x44u);  // 0052C848 mov edx, [esp+0x44]
        c.ecx = c.esp + 0x48u;  // 0052C84C lea ecx, [esp+0x48]
        Push(c, c.ecx);  // 0052C850 push ecx
        Push(c, c.edx);  // 0052C851 push edx
        c.ecx = c.eax;  // 0052C852 mov ecx, eax
        CallAt(c, 0x0052BEA0, 0x0052C859);  // 0052C854 call 0x0052BEA0
        goto loc_0052C85D;  // 0052C859 jmp 0x0052C85D
    }
    c.eax = 0u;  // 0052C85B xor eax, eax
loc_0052C85D:
    c.ecx = R32(c.esp + 0x14u);  // 0052C85D mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x28u);  // 0052C861 mov edx, [esp+0x28]
    Push(c, c.ecx);  // 0052C865 push ecx
    c.ecx = R32(c.esp + 0x20u);  // 0052C866 mov ecx, [esp+0x20]
    Push(c, c.eax);  // 0052C86A push eax
    c.eax = R32(c.esp + 0x28u);  // 0052C86B mov eax, [esp+0x28]
    Push(c, c.edx);  // 0052C86F push edx
    c.edx = R32(c.esp + 0x24u);  // 0052C870 mov edx, [esp+0x24]
    Push(c, c.eax);  // 0052C874 push eax
    Push(c, c.ecx);  // 0052C875 push ecx
    Push(c, c.edx);  // 0052C876 push edx
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0052C877 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x0052C885);  // 0052C87F call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 0052C885 mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 0052C889 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 0052C890 add esp, 0x28
    return Ret(c);  // 0052C893 ret
}

// Scr_StartThread_ent_i_f_f_f_f_i_i_i_KASSPASS (0052C920): the script interface's 0x922928, 0x92216C
void Scr_StartThread_ent_i_f_f_f_f_i_i_i_KASSPASS(X86Context& c) {
    Push(c, 0x2Cu);  // 0052C920 push 0x2C
    CallAt(c, R32(0x922928u), 0x0052C928);  // 0052C922 call [0x00922928]
    c.ecx = R32(c.esp + 0x1Cu);  // 0052C928 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 0052C92C add esp, 0x04
    if (c.eax != 0) {  // 0052C931 jz 0x0052C98D
        c.edx = R32(c.esp + 0x14u);  // 0052C933 mov edx, [esp+0x14]
        W32(c.eax + 0x4u, c.edx);  // 0052C937 mov [eax+0x04], edx
        c.edx = R32(c.esp + 0x1Cu);  // 0052C93A mov edx, [esp+0x1C]
        W32(c.eax, 0x7FFB48u);  // 0052C93E mov dword ptr [eax], 0x7FFB48
        W32(c.eax + 0x8u, c.ecx);  // 0052C944 mov [eax+0x08], ecx
        c.edx = R32(c.edx);  // 0052C947 mov edx, [edx]
        W32(c.eax + 0xCu, c.edx);  // 0052C949 mov [eax+0x0C], edx
        c.edx = R32(c.esp + 0x20u);  // 0052C94C mov edx, [esp+0x20]
        c.edx = R32(c.edx);  // 0052C950 mov edx, [edx]
        W32(c.eax + 0x10u, c.edx);  // 0052C952 mov [eax+0x10], edx
        c.edx = R32(c.esp + 0x24u);  // 0052C955 mov edx, [esp+0x24]
        c.edx = R32(c.edx);  // 0052C959 mov edx, [edx]
        W32(c.eax + 0x14u, c.edx);  // 0052C95B mov [eax+0x14], edx
        c.edx = R32(c.esp + 0x28u);  // 0052C95E mov edx, [esp+0x28]
        c.edx = R32(c.edx);  // 0052C962 mov edx, [edx]
        W32(c.eax + 0x18u, c.edx);  // 0052C964 mov [eax+0x18], edx
        c.edx = R32(c.esp + 0x2Cu);  // 0052C967 mov edx, [esp+0x2C]
        c.edx = R32(c.edx);  // 0052C96B mov edx, [edx]
        W32(c.eax + 0x1Cu, c.edx);  // 0052C96D mov [eax+0x1C], edx
        c.edx = R32(c.esp + 0x30u);  // 0052C970 mov edx, [esp+0x30]
        c.edx = R32(c.edx);  // 0052C974 mov edx, [edx]
        W32(c.eax + 0x20u, c.edx);  // 0052C976 mov [eax+0x20], edx
        c.edx = R32(c.esp + 0x34u);  // 0052C979 mov edx, [esp+0x34]
        c.edx = R32(c.edx);  // 0052C97D mov edx, [edx]
        W32(c.eax + 0x24u, c.edx);  // 0052C97F mov [eax+0x24], edx
        c.edx = R32(c.esp + 0x38u);  // 0052C982 mov edx, [esp+0x38]
        c.edx = R32(c.edx);  // 0052C986 mov edx, [edx]
        W32(c.eax + 0x28u, c.edx);  // 0052C988 mov [eax+0x28], edx
        goto loc_0052C98F;  // 0052C98B jmp 0x0052C98F
    }
    c.eax = 0u;  // 0052C98D xor eax, eax
loc_0052C98F:
    c.edx = R32(c.esp + 0x4u);  // 0052C98F mov edx, [esp+0x04]
    Push(c, c.edx);  // 0052C993 push edx
    c.edx = R32(c.esp + 0xCu);  // 0052C994 mov edx, [esp+0x0C]
    Push(c, c.eax);  // 0052C998 push eax
    c.eax = R32(c.esp + 0x18u);  // 0052C999 mov eax, [esp+0x18]
    Push(c, c.ecx);  // 0052C99D push ecx
    c.ecx = R32(c.esp + 0x18u);  // 0052C99E mov ecx, [esp+0x18]
    Push(c, c.eax);  // 0052C9A2 push eax
    Push(c, c.ecx);  // 0052C9A3 push ecx
    Push(c, c.edx);  // 0052C9A4 push edx
    CallAt(c, R32(0x92216Cu), 0x0052C9AB);  // 0052C9A5 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0052C9AB add esp, 0x18
    return Ret(c);  // 0052C9AE ret
}

// Scr_StartThread_ent_str_RespawnerAttributes_KASSPASS (0052CAD0): calls AeThreadFunctor3_ent_str_str_KASSPASS_Ctor; the script interface's 0x922928, 0x92216C; an SEH frame
void Scr_StartThread_ent_str_RespawnerAttributes_KASSPASS(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0052CAD0 push 0xFFFFFFFF
    Push(c, 0x34948Bu);  // 0052CAD2 push 0x34948B
    c.eax = R32(c.fs_base);  // 0052CAD7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0052CADD push eax
    W32(c.fs_base, c.esp);  // 0052CADE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0052CAE5 push ecx
    Push(c, 0xF0u);  // 0052CAE6 push 0xF0
    CallAt(c, R32(0x922928u), 0x0052CAF1);  // 0052CAEB call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0052CAF1 add esp, 0x04
    W32(c.esp, c.eax);  // 0052CAF4 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 0052CAF9 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 0052CB01 jz 0x0052CB20
        c.ecx = R32(c.esp + 0x30u);  // 0052CB03 mov ecx, [esp+0x30]
        c.edx = R32(c.esp + 0x2Cu);  // 0052CB07 mov edx, [esp+0x2C]
        Push(c, c.ecx);  // 0052CB0B push ecx
        Push(c, c.edx);  // 0052CB0C push edx
        c.edx = R32(c.esp + 0x2Cu);  // 0052CB0D mov edx, [esp+0x2C]
        c.ecx = c.esp + 0x30u;  // 0052CB11 lea ecx, [esp+0x30]
        Push(c, c.ecx);  // 0052CB15 push ecx
        Push(c, c.edx);  // 0052CB16 push edx
        c.ecx = c.eax;  // 0052CB17 mov ecx, eax
        CallAt(c, 0x0052C190, 0x0052CB1E);  // 0052CB19 call 0x0052C190
        goto loc_0052CB22;  // 0052CB1E jmp 0x0052CB22
    }
    c.eax = 0u;  // 0052CB20 xor eax, eax
loc_0052CB22:
    c.ecx = R32(c.esp + 0x14u);  // 0052CB22 mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x28u);  // 0052CB26 mov edx, [esp+0x28]
    Push(c, c.ecx);  // 0052CB2A push ecx
    c.ecx = R32(c.esp + 0x20u);  // 0052CB2B mov ecx, [esp+0x20]
    Push(c, c.eax);  // 0052CB2F push eax
    c.eax = R32(c.esp + 0x28u);  // 0052CB30 mov eax, [esp+0x28]
    Push(c, c.edx);  // 0052CB34 push edx
    c.edx = R32(c.esp + 0x24u);  // 0052CB35 mov edx, [esp+0x24]
    Push(c, c.eax);  // 0052CB39 push eax
    Push(c, c.ecx);  // 0052CB3A push ecx
    Push(c, c.edx);  // 0052CB3B push edx
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0052CB3C mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x0052CB4A);  // 0052CB44 call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 0052CB4A mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 0052CB4E mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 0052CB55 add esp, 0x28
    return Ret(c);  // 0052CB58 ret
}

// Scr_StartThread_ent_ent_b_b_f_b_i_KASSPASS (0052CCD0): the script interface's 0x922928, 0x92216C
void Scr_StartThread_ent_ent_b_b_f_b_i_KASSPASS(X86Context& c) {
    Push(c, 0x20u);  // 0052CCD0 push 0x20
    CallAt(c, R32(0x922928u), 0x0052CCD8);  // 0052CCD2 call [0x00922928]
    c.ecx = R32(c.esp + 0x1Cu);  // 0052CCD8 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 0052CCDC add esp, 0x04
    if (c.eax != 0) {  // 0052CCE1 jz 0x0052CD2B
        c.edx = R32(c.esp + 0x14u);  // 0052CCE3 mov edx, [esp+0x14]
        W32(c.eax + 0x4u, c.edx);  // 0052CCE7 mov [eax+0x04], edx
        c.edx = R32(c.esp + 0x1Cu);  // 0052CCEA mov edx, [esp+0x1C]
        W32(c.eax, 0x7FFBC0u);  // 0052CCEE mov dword ptr [eax], 0x7FFBC0
        W32(c.eax + 0x8u, c.ecx);  // 0052CCF4 mov [eax+0x08], ecx
        c.edx = R32(c.edx);  // 0052CCF7 mov edx, [edx]
        W32(c.eax + 0xCu, c.edx);  // 0052CCF9 mov [eax+0x0C], edx
        c.edx = R32(c.esp + 0x20u);  // 0052CCFC mov edx, [esp+0x20]
        SetLow8(c.edx, uint32_t(R8(c.edx)));  // 0052CD00 mov dl, byte ptr [edx]
        W8(c.eax + 0x10u, uint8_t((c.edx & 0xFF)));  // 0052CD02 mov byte ptr [eax+0x10], dl
        c.edx = R32(c.esp + 0x24u);  // 0052CD05 mov edx, [esp+0x24]
        SetLow8(c.edx, uint32_t(R8(c.edx)));  // 0052CD09 mov dl, byte ptr [edx]
        W8(c.eax + 0x11u, uint8_t((c.edx & 0xFF)));  // 0052CD0B mov byte ptr [eax+0x11], dl
        c.edx = R32(c.esp + 0x28u);  // 0052CD0E mov edx, [esp+0x28]
        c.edx = R32(c.edx);  // 0052CD12 mov edx, [edx]
        W32(c.eax + 0x14u, c.edx);  // 0052CD14 mov [eax+0x14], edx
        c.edx = R32(c.esp + 0x2Cu);  // 0052CD17 mov edx, [esp+0x2C]
        SetLow8(c.edx, uint32_t(R8(c.edx)));  // 0052CD1B mov dl, byte ptr [edx]
        W8(c.eax + 0x18u, uint8_t((c.edx & 0xFF)));  // 0052CD1D mov byte ptr [eax+0x18], dl
        c.edx = R32(c.esp + 0x30u);  // 0052CD20 mov edx, [esp+0x30]
        c.edx = R32(c.edx);  // 0052CD24 mov edx, [edx]
        W32(c.eax + 0x1Cu, c.edx);  // 0052CD26 mov [eax+0x1C], edx
        goto loc_0052CD2D;  // 0052CD29 jmp 0x0052CD2D
    }
    c.eax = 0u;  // 0052CD2B xor eax, eax
loc_0052CD2D:
    c.edx = R32(c.esp + 0x4u);  // 0052CD2D mov edx, [esp+0x04]
    Push(c, c.edx);  // 0052CD31 push edx
    c.edx = R32(c.esp + 0xCu);  // 0052CD32 mov edx, [esp+0x0C]
    Push(c, c.eax);  // 0052CD36 push eax
    c.eax = R32(c.esp + 0x18u);  // 0052CD37 mov eax, [esp+0x18]
    Push(c, c.ecx);  // 0052CD3B push ecx
    c.ecx = R32(c.esp + 0x18u);  // 0052CD3C mov ecx, [esp+0x18]
    Push(c, c.eax);  // 0052CD40 push eax
    Push(c, c.ecx);  // 0052CD41 push ecx
    Push(c, c.edx);  // 0052CD42 push edx
    CallAt(c, R32(0x92216Cu), 0x0052CD49);  // 0052CD43 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0052CD49 add esp, 0x18
    return Ret(c);  // 0052CD4C ret
}

// ScrCall_SendGameMessageBoldCStr_KASSPASS (0052CD50): calls ScriptString_FromRep, ScriptString_SetText, ScriptString_Release; the script interface's 0x92214C; an SEH frame
void ScrCall_SendGameMessageBoldCStr_KASSPASS(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0052CD50 push 0xFFFFFFFF
    Push(c, 0x349188u);  // 0052CD52 push 0x349188
    c.eax = R32(c.fs_base);  // 0052CD57 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0052CD5D push eax
    W32(c.fs_base, c.esp);  // 0052CD5E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0052CD65 push ecx
    Push(c, 0x0u);  // 0052CD66 push 0x00
    c.ecx = c.esp + 0x4u;  // 0052CD68 lea ecx, [esp+0x04]
    CallAt(c, 0x0011D5D0, 0x0052CD71);  // 0052CD6C call 0x0011D5D0
    c.eax = R32(c.esp + 0x14u);  // 0052CD71 mov eax, [esp+0x14]
    Push(c, c.eax);  // 0052CD75 push eax
    c.ecx = c.esp + 0x4u;  // 0052CD76 lea ecx, [esp+0x04]
    W32(c.esp + 0x10u, 0x0u);  // 0052CD7A mov dword ptr [esp+0x10], 0x00
    CallAt(c, 0x0011DD20, 0x0052CD87);  // 0052CD82 call 0x0011DD20
    c.eax = R32(c.esp);  // 0052CD87 mov eax, [esp]
    if (c.eax != 0) {  // 0052CD8C jz 0x0052CD93
        c.eax = c.eax + 0x6u;  // 0052CD8E add eax, 0x06
        goto loc_0052CD95;  // 0052CD91 jmp 0x0052CD95
    }
    c.eax = 0u;  // 0052CD93 xor eax, eax
loc_0052CD95:
    Push(c, c.eax);  // 0052CD95 push eax
    CallAt(c, R32(0x92214Cu), 0x0052CD9C);  // 0052CD96 call [0x0092214C]
    c.esp = c.esp + 0x4u;  // 0052CD9C add esp, 0x04
    c.ecx = c.esp;  // 0052CD9F lea ecx, [esp]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 0052CDA2 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0052CDAF);  // 0052CDAA call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 0052CDAF mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0052CDB3 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0052CDBA add esp, 0x10
    return Ret(c);  // 0052CDBD ret
}

// Scr_StartThread_ent_vec_f_KASSPASS (0052D160): the script interface's 0x922928, 0x92216C
void Scr_StartThread_ent_vec_f_KASSPASS(X86Context& c) {
    Push(c, 0x1Cu);  // 0052D160 push 0x1C
    CallAt(c, R32(0x922928u), 0x0052D168);  // 0052D162 call [0x00922928]
    c.ecx = R32(c.esp + 0x1Cu);  // 0052D168 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 0052D16C add esp, 0x04
    if (c.eax != 0) {  // 0052D171 jz 0x0052D1A9
        c.edx = R32(c.esp + 0x14u);  // 0052D173 mov edx, [esp+0x14]
        W32(c.eax + 0x4u, c.edx);  // 0052D177 mov [eax+0x04], edx
        Push(c, c.esi);  // 0052D17A push esi
        c.esi = R32(c.esp + 0x20u);  // 0052D17B mov esi, [esp+0x20]
        W32(c.eax, 0x7FFC14u);  // 0052D17F mov dword ptr [eax], 0x7FFC14
        W32(c.eax + 0x8u, c.ecx);  // 0052D185 mov [eax+0x08], ecx
        Push(c, c.edi);  // 0052D188 push edi
        c.edi = R32(c.esi);  // 0052D189 mov edi, [esi]
        c.edx = c.eax + 0xCu;  // 0052D18B lea edx, [eax+0x0C]
        W32(c.edx, c.edi);  // 0052D18E mov [edx], edi
        c.edi = R32(c.esi + 0x4u);  // 0052D190 mov edi, [esi+0x04]
        W32(c.edx + 0x4u, c.edi);  // 0052D193 mov [edx+0x04], edi
        c.esi = R32(c.esi + 0x8u);  // 0052D196 mov esi, [esi+0x08]
        W32(c.edx + 0x8u, c.esi);  // 0052D199 mov [edx+0x08], esi
        c.edx = R32(c.esp + 0x28u);  // 0052D19C mov edx, [esp+0x28]
        c.edx = R32(c.edx);  // 0052D1A0 mov edx, [edx]
        c.edi = Pop(c);  // 0052D1A2 pop edi
        W32(c.eax + 0x18u, c.edx);  // 0052D1A3 mov [eax+0x18], edx
        c.esi = Pop(c);  // 0052D1A6 pop esi
        goto loc_0052D1AB;  // 0052D1A7 jmp 0x0052D1AB
    }
    c.eax = 0u;  // 0052D1A9 xor eax, eax
loc_0052D1AB:
    c.edx = R32(c.esp + 0x4u);  // 0052D1AB mov edx, [esp+0x04]
    Push(c, c.edx);  // 0052D1AF push edx
    c.edx = R32(c.esp + 0xCu);  // 0052D1B0 mov edx, [esp+0x0C]
    Push(c, c.eax);  // 0052D1B4 push eax
    c.eax = R32(c.esp + 0x18u);  // 0052D1B5 mov eax, [esp+0x18]
    Push(c, c.ecx);  // 0052D1B9 push ecx
    c.ecx = R32(c.esp + 0x18u);  // 0052D1BA mov ecx, [esp+0x18]
    Push(c, c.eax);  // 0052D1BE push eax
    Push(c, c.ecx);  // 0052D1BF push ecx
    Push(c, c.edx);  // 0052D1C0 push edx
    CallAt(c, R32(0x92216Cu), 0x0052D1C7);  // 0052D1C1 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0052D1C7 add esp, 0x18
    return Ret(c);  // 0052D1CA ret
}

// WaitTilOutputInst1_f_VFunc1 (0052D200): ret 0x4
void WaitTilOutputInst1_f_VFunc1(X86Context& c) {
    c.eax = R32(c.ecx + 0xCu);  // 0052D200 mov eax, [ecx+0x0C]
    c.ecx = R32(c.esp + 0x4u);  // 0052D203 mov ecx, [esp+0x04]
    W32(c.ecx + 0xCu, c.eax);  // 0052D207 mov [ecx+0x0C], eax
    return Ret(c, 0x4);  // 0052D20A ret 0x04
}

// WaitTilOutputInst1_f_VFunc2 (0052D210): 
void WaitTilOutputInst1_f_VFunc2(X86Context& c) {
    c.eax = 0x1u;  // 0052D210 mov eax, 0x01
    return Ret(c);  // 0052D215 ret
}

// AeThreadFunctor7_ent_i_i_i_i_i_str_KASSPASS_Dtor (0052D3E0): calls ScriptString_Release; an SEH frame
void AeThreadFunctor7_ent_i_i_i_i_i_str_KASSPASS_Dtor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0052D3E0 push 0xFFFFFFFF
    Push(c, 0x349128u);  // 0052D3E2 push 0x349128
    c.eax = R32(c.fs_base);  // 0052D3E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0052D3ED push eax
    W32(c.fs_base, c.esp);  // 0052D3EE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0052D3F5 push ecx
    Push(c, c.esi);  // 0052D3F6 push esi
    c.esi = c.ecx;  // 0052D3F7 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0052D3F9 mov [esp+0x04], esi
    c.ecx = c.esi + 0x20u;  // 0052D3FD lea ecx, [esi+0x20]
    W32(c.esp + 0x10u, 0x0u);  // 0052D400 mov dword ptr [esp+0x10], 0x00
    CallAt(c, 0x0011D640, 0x0052D40D);  // 0052D408 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0052D40D mov ecx, [esp+0x08]
    W32(c.esi, 0x7F48D4u);  // 0052D411 mov dword ptr [esi], 0x7F48D4
    c.esi = Pop(c);  // 0052D417 pop esi
    W32(c.fs_base, c.ecx);  // 0052D418 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0052D41F add esp, 0x10
    return Ret(c);  // 0052D422 ret
}

// DynArray_AssignString_KASSPASS (0052D4A0): calls ScriptString_Release, Scr_Free, AllocScrStrings_PROLOGUE, ScriptString_Assign; a loop; ret 0x4
void DynArray_AssignString_KASSPASS(X86Context& c) {
    Push(c, c.ebx);  // 0052D4A0 push ebx
    Push(c, c.ebp);  // 0052D4A1 push ebp
    Push(c, c.esi);  // 0052D4A2 push esi
    c.ebx = c.ecx;  // 0052D4A3 mov ebx, ecx
    c.esi = R32(c.ebx);  // 0052D4A5 mov esi, [ebx]
    Push(c, c.edi);  // 0052D4A7 push edi
    c.edi = 0u;  // 0052D4A8 xor edi, edi
    if (c.esi == c.edi) goto loc_0052D4D1;  // 0052D4AC jz 0x0052D4D1
    c.eax = R32(c.ebx + 0x8u);  // 0052D4AE mov eax, [ebx+0x08]
    c.ebp = c.esi + c.eax * 4;  // 0052D4B1 lea ebp, [esi+eax*4]
    if (c.esi == c.ebp) goto loc_0052D4C6;  // 0052D4B6 jz 0x0052D4C6
loc_0052D4B8:
    c.ecx = c.esi;  // 0052D4B8 mov ecx, esi
    CallAt(c, 0x0011D640, 0x0052D4BF);  // 0052D4BA call 0x0011D640
    c.esi = c.esi + 0x4u;  // 0052D4BF add esi, 0x04
    if (c.esi != c.ebp) goto loc_0052D4B8;  // 0052D4C4 jnz 0x0052D4B8
loc_0052D4C6:
    c.ecx = R32(c.ebx);  // 0052D4C6 mov ecx, [ebx]
    Push(c, c.ecx);  // 0052D4C8 push ecx
    CallAt(c, 0x002F5E10, 0x0052D4CE);  // 0052D4C9 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0052D4CE add esp, 0x04
loc_0052D4D1:
    c.esi = R32(c.esp + 0x14u);  // 0052D4D1 mov esi, [esp+0x14]
    if (R32(c.esi + 0x8u) == c.edi) goto loc_0052D521;  // 0052D4D8 jz 0x0052D521
    c.eax = R32(c.esi + 0x4u);  // 0052D4DA mov eax, [esi+0x04]
    Push(c, c.eax);  // 0052D4DD push eax
    c.ecx = c.ebx;  // 0052D4DE mov ecx, ebx
    CallAt(c, 0x0045A380, 0x0052D4E5);  // 0052D4E0 call 0x0045A380
    c.ebp = c.eax;  // 0052D4E5 mov ebp, eax
    if (int32_t(R32(c.esi + 0x8u)) <= int32_t(c.edi)) goto loc_0052D50C;  // 0052D4EA jle 0x0052D50C
    c.esp = c.esp;  // 0052D4EC lea esp, [esp]
loc_0052D4F0:
    c.edx = R32(c.esi);  // 0052D4F0 mov edx, [esi]
    c.eax = c.edi * 4;  // 0052D4F2 lea eax, [edi*4]
    c.edx = c.edx + c.eax;  // 0052D4F9 add edx, eax
    Push(c, c.edx);  // 0052D4FB push edx
    c.ecx = c.eax + c.ebp * 1;  // 0052D4FC lea ecx, [eax+ebp*1]
    CallAt(c, 0x0011D600, 0x0052D504);  // 0052D4FF call 0x0011D600
    c.eax = R32(c.esi + 0x8u);  // 0052D504 mov eax, [esi+0x08]
    c.edi = c.edi + 1u;  // 0052D507 inc edi
    if (int32_t(c.edi) < int32_t(c.eax)) goto loc_0052D4F0;  // 0052D50A jl 0x0052D4F0
loc_0052D50C:
    W32(c.ebx, c.ebp);  // 0052D50C mov [ebx], ebp
    c.eax = R32(c.esi + 0x8u);  // 0052D50E mov eax, [esi+0x08]
    c.edi = Pop(c);  // 0052D511 pop edi
    W32(c.ebx + 0x8u, c.eax);  // 0052D512 mov [ebx+0x08], eax
    c.ecx = R32(c.esi + 0x4u);  // 0052D515 mov ecx, [esi+0x04]
    c.esi = Pop(c);  // 0052D518 pop esi
    c.ebp = Pop(c);  // 0052D519 pop ebp
    W32(c.ebx + 0x4u, c.ecx);  // 0052D51A mov [ebx+0x04], ecx
    c.ebx = Pop(c);  // 0052D51D pop ebx
    return Ret(c, 0x4);  // 0052D51E ret 0x04
loc_0052D521:
    W32(c.ebx, c.edi);  // 0052D521 mov [ebx], edi
    W32(c.ebx + 0x8u, c.edi);  // 0052D523 mov [ebx+0x08], edi
    W32(c.ebx + 0x4u, c.edi);  // 0052D526 mov [ebx+0x04], edi
    c.edi = Pop(c);  // 0052D529 pop edi
    c.esi = Pop(c);  // 0052D52A pop esi
    c.ebp = Pop(c);  // 0052D52B pop ebp
    c.ebx = Pop(c);  // 0052D52C pop ebx
    return Ret(c, 0x4);  // 0052D52D ret 0x04
}

// DynArray_Reserve_KASSPASS (0052D530): calls Scr_Alloc, Scr_Free; a loop; ret 0x8
void DynArray_Reserve_KASSPASS(X86Context& c) {
    Push(c, c.ebx);  // 0052D530 push ebx
    c.ebx = c.ecx;  // 0052D531 mov ebx, ecx
    c.eax = R32(c.ebx + 0x4u);  // 0052D533 mov eax, [ebx+0x04]
    Push(c, c.ebp);  // 0052D536 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 0052D537 mov ebp, [esp+0x0C]
    if (c.ebp > c.eax) goto loc_0052D57F;  // 0052D53D jnbe 0x0052D57F
    c.eax = R32(c.ebx + 0x8u);  // 0052D53F mov eax, [ebx+0x08]
    if (c.ebp <= c.eax) goto loc_0052D5F1;  // 0052D544 jbe 0x0052D5F1
    c.ecx = R32(c.ebx);  // 0052D54A mov ecx, [ebx]
    c.eax = c.ecx + c.eax * 4;  // 0052D54C lea eax, [ecx+eax*4]
    c.ecx = c.ecx + c.ebp * 4;  // 0052D54F lea ecx, [ecx+ebp*4]
    if (c.eax == c.ecx) goto loc_0052D5F1;  // 0052D554 jz 0x0052D5F1
    c.ebx = c.ebx;  // 0052D55A lea ebx, [ebx]
loc_0052D560:
    if (c.eax != 0) {  // 0052D562 jz 0x0052D570
        LoadSS(c, 0, R32(0x922EACu));  // 0052D564 movss xmm0, dword ptr [0x00922EAC]
        W32(c.eax, c.xmm[0].u[0]);  // 0052D56C movss [eax], xmm0
    }
    c.eax = c.eax + 0x4u;  // 0052D570 add eax, 0x04
    if (c.eax != c.ecx) goto loc_0052D560;  // 0052D575 jnz 0x0052D560
    W32(c.ebx + 0x8u, c.ebp);  // 0052D577 mov [ebx+0x08], ebp
    c.ebp = Pop(c);  // 0052D57A pop ebp
    c.ebx = Pop(c);  // 0052D57B pop ebx
    return Ret(c, 0x8);  // 0052D57C ret 0x08
loc_0052D57F:
    Push(c, c.esi);  // 0052D57F push esi
    c.esi = R32(c.esp + 0x14u);  // 0052D580 mov esi, [esp+0x14]
    Push(c, c.edi);  // 0052D584 push edi
    c.esi = c.esi << 2u;  // 0052D585 shl esi, 0x02
    Push(c, 0x4u);  // 0052D588 push 0x04
    Push(c, c.esi);  // 0052D58A push esi
    CallAt(c, 0x002FB3D0, 0x0052D590);  // 0052D58B call 0x002FB3D0
    c.edi = c.eax;  // 0052D590 mov edi, eax
    c.ecx = c.esi + c.edi * 1;  // 0052D592 lea ecx, [esi+edi*1]
    c.esp = c.esp + 0x8u;  // 0052D595 add esp, 0x08
    if (c.edi == c.ecx) goto loc_0052D5B7;  // 0052D59A jz 0x0052D5B7
    c.esp = c.esp;  // 0052D59C lea esp, [esp]
loc_0052D5A0:
    if (c.eax != 0) {  // 0052D5A2 jz 0x0052D5B0
        LoadSS(c, 0, R32(0x922EACu));  // 0052D5A4 movss xmm0, dword ptr [0x00922EAC]
        W32(c.eax, c.xmm[0].u[0]);  // 0052D5AC movss [eax], xmm0
    }
    c.eax = c.eax + 0x4u;  // 0052D5B0 add eax, 0x04
    if (c.eax != c.ecx) goto loc_0052D5A0;  // 0052D5B5 jnz 0x0052D5A0
loc_0052D5B7:
    c.eax = 0u;  // 0052D5B7 xor eax, eax
    c.esp = c.esp;  // 0052D5B9 lea esp, [esp]
loc_0052D5C0:
    c.ecx = R32(c.ebx + 0x8u);  // 0052D5C0 mov ecx, [ebx+0x08]
    if (c.ecx >= c.ebp) c.ecx = c.ebp;  // 0052D5C5 cmovnb ecx, ebp (flags of 0052D5C3 cmp ecx, ebp)
    if (c.eax < c.ecx) {  // 0052D5CA jnb 0x0052D5D7
        c.ecx = R32(c.ebx);  // 0052D5CC mov ecx, [ebx]
        c.edx = R32(c.ecx + c.eax * 4);  // 0052D5CE mov edx, [ecx+eax*4]
        W32(c.edi + c.eax * 4, c.edx);  // 0052D5D1 mov [edi+eax*4], edx
        c.eax = c.eax + 1u;  // 0052D5D4 inc eax
        goto loc_0052D5C0;  // 0052D5D5 jmp 0x0052D5C0
    }
    c.eax = R32(c.ebx);  // 0052D5D7 mov eax, [ebx]
    if (c.eax != 0) {  // 0052D5DB jz 0x0052D5E6
        Push(c, c.eax);  // 0052D5DD push eax
        CallAt(c, 0x002F5E10, 0x0052D5E3);  // 0052D5DE call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0052D5E3 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x18u);  // 0052D5E6 mov eax, [esp+0x18]
    W32(c.ebx, c.edi);  // 0052D5EA mov [ebx], edi
    c.edi = Pop(c);  // 0052D5EC pop edi
    W32(c.ebx + 0x4u, c.eax);  // 0052D5ED mov [ebx+0x04], eax
    c.esi = Pop(c);  // 0052D5F0 pop esi
loc_0052D5F1:
    W32(c.ebx + 0x8u, c.ebp);  // 0052D5F1 mov [ebx+0x08], ebp
    c.ebp = Pop(c);  // 0052D5F4 pop ebp
    c.ebx = Pop(c);  // 0052D5F5 pop ebx
    return Ret(c, 0x8);  // 0052D5F6 ret 0x08
}

// AeThreadFunctor6_vt008000cc_KASSPASS_Invoke (0052D710): calls FUN_0052c680
void AeThreadFunctor6_vt008000cc_KASSPASS_Invoke(X86Context& c) {
    Push(c, c.esi);  // 0052D710 push esi
    c.esi = c.ecx;  // 0052D711 mov esi, ecx
    c.esp = c.esp - 0xCu;  // 0052D713 sub esp, 0x0C
    c.ecx = c.esp;  // 0052D716 mov ecx, esp
    c.eax = c.esi + 0x74u;  // 0052D718 lea eax, [esi+0x74]
    c.edx = R32(c.eax);  // 0052D71B mov edx, [eax]
    W32(c.ecx, c.edx);  // 0052D71D mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 0052D71F mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0052D722 mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 0052D725 mov [ecx+0x04], edx
    W32(c.ecx + 0x8u, c.eax);  // 0052D728 mov [ecx+0x08], eax
    c.esp = c.esp - 0xCu;  // 0052D72B sub esp, 0x0C
    c.edx = c.esp;  // 0052D72E mov edx, esp
    c.ecx = c.esi + 0x68u;  // 0052D730 lea ecx, [esi+0x68]
    c.eax = R32(c.ecx);  // 0052D733 mov eax, [ecx]
    W32(c.edx, c.eax);  // 0052D735 mov [edx], eax
    c.eax = R32(c.ecx + 0x4u);  // 0052D737 mov eax, [ecx+0x04]
    c.ecx = R32(c.ecx + 0x8u);  // 0052D73A mov ecx, [ecx+0x08]
    W32(c.edx + 0x4u, c.eax);  // 0052D73D mov [edx+0x04], eax
    Push(c, c.ecx);  // 0052D740 push ecx
    c.eax = c.esp;  // 0052D741 mov eax, esp
    W32(c.edx + 0x8u, c.ecx);  // 0052D743 mov [edx+0x08], ecx
    c.edx = R32(c.esi + 0x64u);  // 0052D746 mov edx, [esi+0x64]
    W32(c.eax, c.edx);  // 0052D749 mov [eax], edx
    c.eax = R32(c.esi + 0x60u);  // 0052D74B mov eax, [esi+0x60]
    Push(c, c.eax);  // 0052D74E push eax
    c.esp = c.esp - 0x54u;  // 0052D74F sub esp, 0x54
    c.edx = c.esi + 0xCu;  // 0052D752 lea edx, [esi+0x0C]
    c.ecx = c.esp;  // 0052D755 mov ecx, esp
    Push(c, c.edx);  // 0052D757 push edx
    CallAt(c, 0x0052C680, 0x0052D75D);  // 0052D758 call 0x0052C680
    Push(c, c.ecx);  // 0052D75D push ecx
    c.ecx = R32(c.esi + 0x8u);  // 0052D75E mov ecx, [esi+0x08]
    c.eax = c.esp;  // 0052D761 mov eax, esp
    W32(c.eax, c.ecx);  // 0052D763 mov [eax], ecx
    CallAt(c, R32(c.esi + 0x4u), 0x0052D768);  // 0052D765 call [esi+0x04]
    c.esp = c.esp + 0x78u;  // 0052D768 add esp, 0x78
    c.esi = Pop(c);  // 0052D76B pop esi
    return Ret(c);  // 0052D76C ret
}

// BroLvl_kasspass_AllocD780 (0052D780): a block allocated (Scr_Alloc); calls Scr_Alloc
void BroLvl_kasspass_AllocD780(X86Context& c) {
    Push(c, 0x4u);  // 0052D780 push 0x04
    Push(c, 0x1Cu);  // 0052D782 push 0x1C
    CallAt(c, 0x002FB3D0, 0x0052D789);  // 0052D784 call 0x002FB3D0
    c.esp = c.esp + 0x8u;  // 0052D789 add esp, 0x08
    if (c.eax != 0) {  // 0052D78E jz 0x0052D792
        W32(c.eax, c.eax);  // 0052D790 mov [eax], eax
    }
    c.ecx = c.eax + 0x4u;  // 0052D792 lea ecx, [eax+0x04]
    if (c.ecx != 0) {  // 0052D797 jz 0x0052D79B
        W32(c.ecx, c.eax);  // 0052D799 mov [ecx], eax
    }
    return Ret(c);  // 0052D79B ret
}

// BroLvl_kasspass_NewStringPair (0052D7C0): a block allocated and its strings copied (FUN_0052bcb0); calls Scr_Alloc, FUN_0052bcb0; an SEH frame; ret 0xC
void BroLvl_kasspass_NewStringPair(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 0052D7C0 push ebp
    c.ebp = c.esp;  // 0052D7C1 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 0052D7C3 push 0xFFFFFFFF
    Push(c, 0x3491B1u);  // 0052D7C5 push 0x3491B1
    c.eax = R32(c.fs_base);  // 0052D7CA mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0052D7D0 push eax
    W32(c.fs_base, c.esp);  // 0052D7D1 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0052D7D8 sub esp, 0x0C
    Push(c, c.ebx);  // 0052D7DB push ebx
    Push(c, c.esi);  // 0052D7DC push esi
    Push(c, c.edi);  // 0052D7DD push edi
    W32(c.ebp - 0x10u, c.esp);  // 0052D7DE mov [ebp-0x10], esp
    Push(c, 0x4u);  // 0052D7E1 push 0x04
    Push(c, 0x1Cu);  // 0052D7E3 push 0x1C
    CallAt(c, 0x002FB3D0, 0x0052D7EA);  // 0052D7E5 call 0x002FB3D0
    c.esi = c.eax;  // 0052D7EA mov esi, eax
    c.esp = c.esp + 0x8u;  // 0052D7EC add esp, 0x08
    W32(c.ebp - 0x14u, c.esi);  // 0052D7EF mov [ebp-0x14], esi
    W32(c.ebp - 0x4u, 0x0u);  // 0052D7F2 mov dword ptr [ebp-0x04], 0x00
    W32(c.ebp - 0x18u, c.esi);  // 0052D7F9 mov [ebp-0x18], esi
    ua = c.esi;
    W8(c.ebp - 0x4u, uint8_t(0x1u));  // 0052D7FE mov byte ptr [ebp-0x04], 0x01
    if (ua != 0) {  // 0052D802 jz 0x0052D823
        c.eax = R32(c.ebp + 0x8u);  // 0052D804 mov eax, [ebp+0x08]
        c.ecx = R32(c.ebp + 0xCu);  // 0052D807 mov ecx, [ebp+0x0C]
        W32(c.esi, c.eax);  // 0052D80A mov [esi], eax
        c.eax = R32(c.ebp + 0x10u);  // 0052D80C mov eax, [ebp+0x10]
        W32(c.esi + 0x4u, c.ecx);  // 0052D80F mov [esi+0x04], ecx
        c.edx = R32(c.eax);  // 0052D812 mov edx, [eax]
        c.eax = c.eax + 0x4u;  // 0052D814 add eax, 0x04
        Push(c, c.eax);  // 0052D817 push eax
        c.ecx = c.esi + 0xCu;  // 0052D818 lea ecx, [esi+0x0C]
        W32(c.esi + 0x8u, c.edx);  // 0052D81B mov [esi+0x08], edx
        CallAt(c, 0x0052BCB0, 0x0052D823);  // 0052D81E call 0x0052BCB0
    }
    c.ecx = R32(c.ebp - 0xCu);  // 0052D823 mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 0052D826 pop edi
    c.eax = c.esi;  // 0052D827 mov eax, esi
    c.esi = Pop(c);  // 0052D829 pop esi
    W32(c.fs_base, c.ecx);  // 0052D82A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0052D831 pop ebx
    c.esp = c.ebp;  // 0052D832 mov esp, ebp
    c.ebp = Pop(c);  // 0052D834 pop ebp
    return Ret(c, 0xC);  // 0052D835 ret 0x0C
}

// AeThreadFunctor9_ent_arrent_str_i_f_f_f_f_b_KASSPASS_Ctor (0052D9D0): calls PtrVector_Assign_PROLOGUE_45C270, ScriptString_Copy; an SEH frame; ret 0x28
void AeThreadFunctor9_ent_arrent_str_i_f_f_f_f_b_KASSPASS_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0052D9D0 push 0xFFFFFFFF
    Push(c, 0x3491F3u);  // 0052D9D2 push 0x3491F3
    c.eax = R32(c.fs_base);  // 0052D9D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0052D9DD push eax
    W32(c.fs_base, c.esp);  // 0052D9DE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0052D9E5 push ecx
    Push(c, c.esi);  // 0052D9E6 push esi
    c.esi = c.ecx;  // 0052D9E7 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0052D9E9 mov [esp+0x04], esi
    c.ecx = R32(c.esp + 0x18u);  // 0052D9ED mov ecx, [esp+0x18]
    c.edx = R32(c.esp + 0x1Cu);  // 0052D9F1 mov edx, [esp+0x1C]
    W32(c.esi + 0x4u, c.ecx);  // 0052D9F5 mov [esi+0x04], ecx
    W32(c.esi, 0x801324u);  // 0052D9F8 mov dword ptr [esi], 0x801324
    c.ecx = R32(c.edx);  // 0052D9FE mov ecx, [edx]
    c.edx = R32(c.esp + 0x20u);  // 0052DA00 mov edx, [esp+0x20]
    W32(c.esi + 0x8u, c.ecx);  // 0052DA04 mov [esi+0x08], ecx
    c.eax = 0u;  // 0052DA07 xor eax, eax
    c.ecx = c.esi + 0xCu;  // 0052DA09 lea ecx, [esi+0x0C]
    Push(c, c.edx);  // 0052DA0C push edx
    W32(c.esp + 0x14u, c.eax);  // 0052DA0D mov [esp+0x14], eax
    W32(c.ecx, c.eax);  // 0052DA11 mov [ecx], eax
    W32(c.ecx + 0x4u, c.eax);  // 0052DA13 mov [ecx+0x04], eax
    W32(c.ecx + 0x8u, c.eax);  // 0052DA16 mov [ecx+0x08], eax
    CallAt(c, 0x0045C270, 0x0052DA1E);  // 0052DA19 call 0x0045C270
    c.eax = R32(c.esp + 0x24u);  // 0052DA1E mov eax, [esp+0x24]
    Push(c, c.eax);  // 0052DA22 push eax
    c.ecx = c.esi + 0x18u;  // 0052DA23 lea ecx, [esi+0x18]
    W8(c.esp + 0x14u, uint8_t(0x1u));  // 0052DA26 mov byte ptr [esp+0x14], 0x01
    CallAt(c, 0x0011D5E0, 0x0052DA30);  // 0052DA2B call 0x0011D5E0
    c.ecx = R32(c.esp + 0x28u);  // 0052DA30 mov ecx, [esp+0x28]
    c.edx = R32(c.ecx);  // 0052DA34 mov edx, [ecx]
    c.eax = R32(c.esp + 0x2Cu);  // 0052DA36 mov eax, [esp+0x2C]
    W32(c.esi + 0x1Cu, c.edx);  // 0052DA3A mov [esi+0x1C], edx
    c.ecx = R32(c.eax);  // 0052DA3D mov ecx, [eax]
    c.edx = R32(c.esp + 0x30u);  // 0052DA3F mov edx, [esp+0x30]
    W32(c.esi + 0x20u, c.ecx);  // 0052DA43 mov [esi+0x20], ecx
    c.eax = R32(c.edx);  // 0052DA46 mov eax, [edx]
    c.ecx = R32(c.esp + 0x34u);  // 0052DA48 mov ecx, [esp+0x34]
    W32(c.esi + 0x24u, c.eax);  // 0052DA4C mov [esi+0x24], eax
    c.edx = R32(c.ecx);  // 0052DA4F mov edx, [ecx]
    c.eax = R32(c.esp + 0x38u);  // 0052DA51 mov eax, [esp+0x38]
    W32(c.esi + 0x28u, c.edx);  // 0052DA55 mov [esi+0x28], edx
    c.ecx = R32(c.eax);  // 0052DA58 mov ecx, [eax]
    c.edx = R32(c.esp + 0x3Cu);  // 0052DA5A mov edx, [esp+0x3C]
    W32(c.esi + 0x2Cu, c.ecx);  // 0052DA5E mov [esi+0x2C], ecx
    SetLow8(c.eax, uint32_t(R8(c.edx)));  // 0052DA61 mov al, byte ptr [edx]
    c.ecx = R32(c.esp + 0x8u);  // 0052DA63 mov ecx, [esp+0x08]
    W8(c.esi + 0x30u, uint8_t((c.eax & 0xFF)));  // 0052DA67 mov byte ptr [esi+0x30], al
    c.eax = c.esi;  // 0052DA6A mov eax, esi
    c.esi = Pop(c);  // 0052DA6C pop esi
    W32(c.fs_base, c.ecx);  // 0052DA6D mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0052DA74 add esp, 0x10
    return Ret(c, 0x28);  // 0052DA77 ret 0x28
}

// AeThreadFunctor9_ent_arrent_str_i_f_f_f_f_b_KASSPASS_Invoke (0052DB00): calls ScriptString_Copy, PtrVector_Assign_PROLOGUE_45C270; an SEH frame
void AeThreadFunctor9_ent_arrent_str_i_f_f_f_f_b_KASSPASS_Invoke(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0052DB00 push 0xFFFFFFFF
    Push(c, 0x349208u);  // 0052DB02 push 0x349208
    c.eax = R32(c.fs_base);  // 0052DB07 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0052DB0D push eax
    W32(c.fs_base, c.esp);  // 0052DB0E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0052DB15 sub esp, 0x08
    Push(c, c.esi);  // 0052DB18 push esi
    c.esi = c.ecx;  // 0052DB19 mov esi, ecx
    c.ecx = R32(c.esi + 0x2Cu);  // 0052DB1B mov ecx, [esi+0x2C]
    c.edx = R32(c.esi + 0x28u);  // 0052DB1E mov edx, [esi+0x28]
    c.eax = 0u;  // 0052DB21 xor eax, eax
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x30u)));  // 0052DB23 mov al, byte ptr [esi+0x30]
    Push(c, c.eax);  // 0052DB26 push eax
    c.eax = R32(c.esi + 0x24u);  // 0052DB27 mov eax, [esi+0x24]
    Push(c, c.ecx);  // 0052DB2A push ecx
    c.ecx = R32(c.esi + 0x20u);  // 0052DB2B mov ecx, [esi+0x20]
    Push(c, c.edx);  // 0052DB2E push edx
    c.edx = R32(c.esi + 0x1Cu);  // 0052DB2F mov edx, [esi+0x1C]
    Push(c, c.eax);  // 0052DB32 push eax
    Push(c, c.ecx);  // 0052DB33 push ecx
    Push(c, c.edx);  // 0052DB34 push edx
    Push(c, c.ecx);  // 0052DB35 push ecx
    c.eax = c.esi + 0x18u;  // 0052DB36 lea eax, [esi+0x18]
    c.ecx = c.esp;  // 0052DB39 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0052DB3B mov [esp+0x20], esp
    Push(c, c.eax);  // 0052DB3F push eax
    CallAt(c, 0x0011D5E0, 0x0052DB45);  // 0052DB40 call 0x0011D5E0
    c.esp = c.esp - 0xCu;  // 0052DB45 sub esp, 0x0C
    c.eax = 0u;  // 0052DB48 xor eax, eax
    c.ecx = c.esp;  // 0052DB4A mov ecx, esp
    c.edx = c.esi + 0xCu;  // 0052DB4C lea edx, [esi+0x0C]
    W32(c.esp + 0x30u, c.esp);  // 0052DB4F mov [esp+0x30], esp
    Push(c, c.edx);  // 0052DB53 push edx
    W32(c.esp + 0x40u, c.eax);  // 0052DB54 mov [esp+0x40], eax
    W32(c.ecx, c.eax);  // 0052DB58 mov [ecx], eax
    W32(c.ecx + 0x4u, c.eax);  // 0052DB5A mov [ecx+0x04], eax
    W32(c.ecx + 0x8u, c.eax);  // 0052DB5D mov [ecx+0x08], eax
    CallAt(c, 0x0045C270, 0x0052DB65);  // 0052DB60 call 0x0045C270
    Push(c, c.ecx);  // 0052DB65 push ecx
    c.ecx = R32(c.esi + 0x8u);  // 0052DB66 mov ecx, [esi+0x08]
    c.eax = c.esp;  // 0052DB69 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0052DB6B mov [esp+0x34], esp
    W32(c.eax, c.ecx);  // 0052DB6F mov [eax], ecx
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 0052DB71 mov dword ptr [esp+0x40], 0xFFFFFFFF
    CallAt(c, R32(c.esi + 0x4u), 0x0052DB7C);  // 0052DB79 call [esi+0x04]
    c.ecx = R32(c.esp + 0x38u);  // 0052DB7C mov ecx, [esp+0x38]
    c.esp = c.esp + 0x2Cu;  // 0052DB80 add esp, 0x2C
    W32(c.fs_base, c.ecx);  // 0052DB83 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0052DB8A pop esi
    c.esp = c.esp + 0x14u;  // 0052DB8B add esp, 0x14
    return Ret(c);  // 0052DB8E ret
}

// Scr_StartThread_ent_arrent_str_i_f_f_f_f_b_KASSPASS (0052DCA0): calls AeThreadFunctor9_ent_arrent_str_i_f_f_f_f_b_KASSPASS_Ctor; the script interface's 0x922928, 0x92216C; an SEH frame
void Scr_StartThread_ent_arrent_str_i_f_f_f_f_b_KASSPASS(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0052DCA0 push 0xFFFFFFFF
    Push(c, 0x34948Bu);  // 0052DCA2 push 0x34948B
    c.eax = R32(c.fs_base);  // 0052DCA7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0052DCAD push eax
    W32(c.fs_base, c.esp);  // 0052DCAE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0052DCB5 push ecx
    Push(c, 0x34u);  // 0052DCB6 push 0x34
    CallAt(c, R32(0x922928u), 0x0052DCBE);  // 0052DCB8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0052DCBE add esp, 0x04
    W32(c.esp, c.eax);  // 0052DCC1 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 0052DCC6 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 0052DCCE jz 0x0052DD0B
        c.ecx = R32(c.esp + 0x48u);  // 0052DCD0 mov ecx, [esp+0x48]
        c.edx = R32(c.esp + 0x44u);  // 0052DCD4 mov edx, [esp+0x44]
        Push(c, c.ecx);  // 0052DCD8 push ecx
        c.ecx = R32(c.esp + 0x44u);  // 0052DCD9 mov ecx, [esp+0x44]
        Push(c, c.edx);  // 0052DCDD push edx
        c.edx = R32(c.esp + 0x44u);  // 0052DCDE mov edx, [esp+0x44]
        Push(c, c.ecx);  // 0052DCE2 push ecx
        c.ecx = R32(c.esp + 0x44u);  // 0052DCE3 mov ecx, [esp+0x44]
        Push(c, c.edx);  // 0052DCE7 push edx
        c.edx = R32(c.esp + 0x44u);  // 0052DCE8 mov edx, [esp+0x44]
        Push(c, c.ecx);  // 0052DCEC push ecx
        c.ecx = R32(c.esp + 0x44u);  // 0052DCED mov ecx, [esp+0x44]
        Push(c, c.edx);  // 0052DCF1 push edx
        c.edx = R32(c.esp + 0x44u);  // 0052DCF2 mov edx, [esp+0x44]
        Push(c, c.ecx);  // 0052DCF6 push ecx
        Push(c, c.edx);  // 0052DCF7 push edx
        c.edx = R32(c.esp + 0x44u);  // 0052DCF8 mov edx, [esp+0x44]
        c.ecx = c.esp + 0x48u;  // 0052DCFC lea ecx, [esp+0x48]
        Push(c, c.ecx);  // 0052DD00 push ecx
        Push(c, c.edx);  // 0052DD01 push edx
        c.ecx = c.eax;  // 0052DD02 mov ecx, eax
        CallAt(c, 0x0052D9D0, 0x0052DD09);  // 0052DD04 call 0x0052D9D0
        goto loc_0052DD0D;  // 0052DD09 jmp 0x0052DD0D
    }
    c.eax = 0u;  // 0052DD0B xor eax, eax
loc_0052DD0D:
    c.ecx = R32(c.esp + 0x14u);  // 0052DD0D mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x28u);  // 0052DD11 mov edx, [esp+0x28]
    Push(c, c.ecx);  // 0052DD15 push ecx
    c.ecx = R32(c.esp + 0x20u);  // 0052DD16 mov ecx, [esp+0x20]
    Push(c, c.eax);  // 0052DD1A push eax
    c.eax = R32(c.esp + 0x28u);  // 0052DD1B mov eax, [esp+0x28]
    Push(c, c.edx);  // 0052DD1F push edx
    c.edx = R32(c.esp + 0x24u);  // 0052DD20 mov edx, [esp+0x24]
    Push(c, c.eax);  // 0052DD24 push eax
    Push(c, c.ecx);  // 0052DD25 push ecx
    Push(c, c.edx);  // 0052DD26 push edx
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0052DD27 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x0052DD35);  // 0052DD2F call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 0052DD35 mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 0052DD39 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 0052DD40 add esp, 0x28
    return Ret(c);  // 0052DD43 ret
}

// BroLvl_kasspass_HashMapSetString (0052F6A0): a key found or inserted in the map (HashMap_Find_KASSPASS, HashMap_Insert_KASSPASS) and its string set; calls HashMap_Find_KASSPASS, FUN_0052c4b0, FUN_0052bcb0, HashMap_Insert_KASSPASS, FUN_0052ba00, FUN_004eac20; an SEH frame; ret 0x4
void BroLvl_kasspass_HashMapSetString(X86Context& c) {
    c.eax = R32(c.fs_base);  // 0052F6A0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0052F6A6 push 0xFFFFFFFF
    Push(c, 0x3493E0u);  // 0052F6A8 push 0x3493E0
    Push(c, c.eax);  // 0052F6AD push eax
    W32(c.fs_base, c.esp);  // 0052F6AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x2Cu;  // 0052F6B5 sub esp, 0x2C
    Push(c, c.esi);  // 0052F6B8 push esi
    Push(c, c.edi);  // 0052F6B9 push edi
    c.edi = R32(c.esp + 0x44u);  // 0052F6BA mov edi, [esp+0x44]
    Push(c, c.edi);  // 0052F6BE push edi
    c.eax = c.esp + 0x48u;  // 0052F6BF lea eax, [esp+0x48]
    Push(c, c.eax);  // 0052F6C3 push eax
    c.esi = c.ecx;  // 0052F6C4 mov esi, ecx
    CallAt(c, 0x0052DB90, 0x0052F6CB);  // 0052F6C6 call 0x0052DB90
    c.eax = R32(c.esi + 0x8u);  // 0052F6CB mov eax, [esi+0x08]
    c.ecx = R32(c.esp + 0x44u);  // 0052F6CE mov ecx, [esp+0x44]
    if (c.ecx == c.eax) {  // 0052F6D4 jnz 0x0052F744
        c.ecx = c.esp + 0x10u;  // 0052F6D6 lea ecx, [esp+0x10]
        CallAt(c, 0x0052C4B0, 0x0052F6DF);  // 0052F6DA call 0x0052C4B0
        c.ecx = R32(c.edi);  // 0052F6DF mov ecx, [edi]
        W32(c.esp + 0x20u, c.ecx);  // 0052F6E1 mov [esp+0x20], ecx
        Push(c, c.eax);  // 0052F6E5 push eax
        c.ecx = c.esp + 0x28u;  // 0052F6E6 lea ecx, [esp+0x28]
        W32(c.esp + 0x40u, 0x0u);  // 0052F6EA mov dword ptr [esp+0x40], 0x00
        CallAt(c, 0x0052BCB0, 0x0052F6F7);  // 0052F6F2 call 0x0052BCB0
        c.edx = c.esp + 0x20u;  // 0052F6F7 lea edx, [esp+0x20]
        Push(c, c.edx);  // 0052F6FB push edx
        c.eax = c.esp + 0xCu;  // 0052F6FC lea eax, [esp+0x0C]
        Push(c, c.eax);  // 0052F700 push eax
        c.ecx = c.esi;  // 0052F701 mov ecx, esi
        W8(c.esp + 0x44u, uint8_t(0x1u));  // 0052F703 mov byte ptr [esp+0x44], 0x01
        CallAt(c, 0x0052EF40, 0x0052F70D);  // 0052F708 call 0x0052EF40
        c.esi = R32(c.eax);  // 0052F70D mov esi, [eax]
        c.ecx = c.esp + 0x20u;  // 0052F70F lea ecx, [esp+0x20]
        W8(c.esp + 0x3Cu, uint8_t(0x0u));  // 0052F713 mov byte ptr [esp+0x3C], 0x00
        CallAt(c, 0x0052BA00, 0x0052F71D);  // 0052F718 call 0x0052BA00
        c.ecx = c.esp + 0x10u;  // 0052F71D lea ecx, [esp+0x10]
        W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 0052F721 mov dword ptr [esp+0x3C], 0xFFFFFFFF
        CallAt(c, 0x004EAC20, 0x0052F72E);  // 0052F729 call 0x004EAC20
        c.edi = Pop(c);  // 0052F72E pop edi
        c.eax = c.esi + 0xCu;  // 0052F72F lea eax, [esi+0x0C]
        c.esi = Pop(c);  // 0052F732 pop esi
        c.ecx = R32(c.esp + 0x2Cu);  // 0052F733 mov ecx, [esp+0x2C]
        W32(c.fs_base, c.ecx);  // 0052F737 mov fs:[0x00000000], ecx
        c.esp = c.esp + 0x38u;  // 0052F73E add esp, 0x38
        return Ret(c, 0x4);  // 0052F741 ret 0x04
    }
    c.eax = c.ecx + 0xCu;  // 0052F744 lea eax, [ecx+0x0C]
    c.ecx = R32(c.esp + 0x34u);  // 0052F747 mov ecx, [esp+0x34]
    c.edi = Pop(c);  // 0052F74B pop edi
    c.esi = Pop(c);  // 0052F74C pop esi
    W32(c.fs_base, c.ecx);  // 0052F74D mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x38u;  // 0052F754 add esp, 0x38
    return Ret(c, 0x4);  // 0052F757 ret 0x04
}

// BroLvl_kasspass_GetHashMapKeyField (0052F900): the key table field's hash map found or an empty one; calls ScriptKeyTable_Find, HashMap_CopyCtor_PROLOGUE_8, HashMap_Ctor_PROLOGUE_8; ret 0x8
void BroLvl_kasspass_GetHashMapKeyField(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 0052F900 push ecx
    c.eax = R32(c.esp + 0xCu);  // 0052F901 mov eax, [esp+0x0C]
    Push(c, c.esi);  // 0052F905 push esi
    Push(c, c.eax);  // 0052F906 push eax
    W32(c.esp + 0x8u, 0x0u);  // 0052F907 mov dword ptr [esp+0x08], 0x00
    CallAt(c, 0x0011DB70, 0x0052F914);  // 0052F90F call 0x0011DB70
    ua = c.eax;
    c.esi = R32(c.esp + 0xCu);  // 0052F916 mov esi, [esp+0x0C]
    if (ua != 0) {  // 0052F91A jz 0x0052F92D
        c.ecx = R32(c.eax);  // 0052F91C mov ecx, [eax]
        Push(c, c.ecx);  // 0052F91E push ecx
        c.ecx = c.esi;  // 0052F91F mov ecx, esi
        CallAt(c, 0x00460E20, 0x0052F926);  // 0052F921 call 0x00460E20
        c.eax = c.esi;  // 0052F926 mov eax, esi
        c.esi = Pop(c);  // 0052F928 pop esi
        c.ecx = Pop(c);  // 0052F929 pop ecx
        return Ret(c, 0x8);  // 0052F92A ret 0x08
    }
    c.edx = c.esp + 0xCu;  // 0052F92D lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0052F931 push edx
    c.eax = c.esp + 0x10u;  // 0052F932 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0052F936 push eax
    c.ecx = c.esi;  // 0052F937 mov ecx, esi
    CallAt(c, 0x0045FC30, 0x0052F93E);  // 0052F939 call 0x0045FC30
    c.eax = c.esi;  // 0052F93E mov eax, esi
    c.esi = Pop(c);  // 0052F940 pop esi
    c.ecx = Pop(c);  // 0052F941 pop ecx
    return Ret(c, 0x8);  // 0052F942 ret 0x08
}

// AeThreadFunctor5_vt0080174c_KASSPASS_Ctor (0052F950): calls HashMap_CopyCtor_KASSPASS, DynArray_AssignString_KASSPASS, ScriptString_Copy; an SEH frame; ret 0x18
void AeThreadFunctor5_vt0080174c_KASSPASS_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0052F950 push 0xFFFFFFFF
    Push(c, 0x34944Eu);  // 0052F952 push 0x34944E
    c.eax = R32(c.fs_base);  // 0052F957 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0052F95D push eax
    W32(c.fs_base, c.esp);  // 0052F95E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0052F965 push ecx
    Push(c, c.esi);  // 0052F966 push esi
    c.esi = c.ecx;  // 0052F967 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0052F969 mov [esp+0x04], esi
    c.eax = R32(c.esp + 0x18u);  // 0052F96D mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 0052F971 mov ecx, [esp+0x1C]
    W32(c.esi + 0x4u, c.eax);  // 0052F975 mov [esi+0x04], eax
    c.eax = R32(c.esp + 0x20u);  // 0052F978 mov eax, [esp+0x20]
    W32(c.esi, 0x80174Cu);  // 0052F97C mov dword ptr [esi], 0x80174C
    c.edx = R32(c.ecx);  // 0052F982 mov edx, [ecx]
    c.ecx = c.esi + 0xCu;  // 0052F984 lea ecx, [esi+0x0C]
    Push(c, c.eax);  // 0052F987 push eax
    W32(c.esp + 0x14u, 0x0u);  // 0052F988 mov dword ptr [esp+0x14], 0x00
    W32(c.esi + 0x8u, c.edx);  // 0052F990 mov [esi+0x08], edx
    CallAt(c, 0x0052EED0, 0x0052F998);  // 0052F993 call 0x0052EED0
    c.edx = R32(c.esp + 0x24u);  // 0052F998 mov edx, [esp+0x24]
    c.ecx = c.esi + 0x34u;  // 0052F99C lea ecx, [esi+0x34]
    Push(c, c.edx);  // 0052F99F push edx
    W8(c.esp + 0x14u, uint8_t(0x1u));  // 0052F9A0 mov byte ptr [esp+0x14], 0x01
    W32(c.ecx, 0x0u);  // 0052F9A5 mov dword ptr [ecx], 0x00
    W32(c.ecx + 0x4u, 0x0u);  // 0052F9AB mov dword ptr [ecx+0x04], 0x00
    W32(c.ecx + 0x8u, 0x0u);  // 0052F9B2 mov dword ptr [ecx+0x08], 0x00
    CallAt(c, 0x0052D4A0, 0x0052F9BE);  // 0052F9B9 call 0x0052D4A0
    c.eax = R32(c.esp + 0x28u);  // 0052F9BE mov eax, [esp+0x28]
    Push(c, c.eax);  // 0052F9C2 push eax
    c.ecx = c.esi + 0x40u;  // 0052F9C3 lea ecx, [esi+0x40]
    W8(c.esp + 0x14u, uint8_t(0x2u));  // 0052F9C6 mov byte ptr [esp+0x14], 0x02
    CallAt(c, 0x0011D5E0, 0x0052F9D0);  // 0052F9CB call 0x0011D5E0
    c.ecx = R32(c.esp + 0x2Cu);  // 0052F9D0 mov ecx, [esp+0x2C]
    c.edx = R32(c.ecx);  // 0052F9D4 mov edx, [ecx]
    c.ecx = R32(c.esp + 0x8u);  // 0052F9D6 mov ecx, [esp+0x08]
    W32(c.esi + 0x44u, c.edx);  // 0052F9DA mov [esi+0x44], edx
    c.eax = c.esi;  // 0052F9DD mov eax, esi
    c.esi = Pop(c);  // 0052F9DF pop esi
    W32(c.fs_base, c.ecx);  // 0052F9E0 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0052F9E7 add esp, 0x10
    return Ret(c, 0x18);  // 0052F9EA ret 0x18
}

// AeThreadFunctor_KASSPASS_Dtor_3 (0052F9F0): calls ScriptString_Release, Scr_Free, HashMap_Dtor_KASSPASS; a loop; an SEH frame
void AeThreadFunctor_KASSPASS_Dtor_3(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0052F9F0 push 0xFFFFFFFF
    Push(c, 0x34944Eu);  // 0052F9F2 push 0x34944E
    c.eax = R32(c.fs_base);  // 0052F9F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0052F9FD push eax
    W32(c.fs_base, c.esp);  // 0052F9FE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0052FA05 push ecx
    Push(c, c.esi);  // 0052FA06 push esi
    Push(c, c.edi);  // 0052FA07 push edi
    c.edi = c.ecx;  // 0052FA08 mov edi, ecx
    W32(c.esp + 0x8u, c.edi);  // 0052FA0A mov [esp+0x08], edi
    c.ecx = c.edi + 0x40u;  // 0052FA0E lea ecx, [edi+0x40]
    W32(c.esp + 0x14u, 0x2u);  // 0052FA11 mov dword ptr [esp+0x14], 0x02
    CallAt(c, 0x0011D640, 0x0052FA1E);  // 0052FA19 call 0x0011D640
    c.esi = R32(c.edi + 0x34u);  // 0052FA1E mov esi, [edi+0x34]
    ua = c.esi;
    W8(c.esp + 0x14u, uint8_t(0x1u));  // 0052FA23 mov byte ptr [esp+0x14], 0x01
    if (ua == 0) goto loc_0052FA50;  // 0052FA28 jz 0x0052FA50
    c.eax = R32(c.edi + 0x3Cu);  // 0052FA2A mov eax, [edi+0x3C]
    Push(c, c.ebx);  // 0052FA2D push ebx
    c.ebx = c.esi + c.eax * 4;  // 0052FA2E lea ebx, [esi+eax*4]
    if (c.esi == c.ebx) goto loc_0052FA43;  // 0052FA33 jz 0x0052FA43
loc_0052FA35:
    c.ecx = c.esi;  // 0052FA35 mov ecx, esi
    CallAt(c, 0x0011D640, 0x0052FA3C);  // 0052FA37 call 0x0011D640
    c.esi = c.esi + 0x4u;  // 0052FA3C add esi, 0x04
    if (c.esi != c.ebx) goto loc_0052FA35;  // 0052FA41 jnz 0x0052FA35
loc_0052FA43:
    c.ecx = R32(c.edi + 0x34u);  // 0052FA43 mov ecx, [edi+0x34]
    Push(c, c.ecx);  // 0052FA46 push ecx
    CallAt(c, 0x002F5E10, 0x0052FA4C);  // 0052FA47 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0052FA4C add esp, 0x04
    c.ebx = Pop(c);  // 0052FA4F pop ebx
loc_0052FA50:
    c.ecx = c.edi + 0xCu;  // 0052FA50 lea ecx, [edi+0x0C]
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 0052FA53 mov byte ptr [esp+0x14], 0x00
    CallAt(c, 0x0052DFD0, 0x0052FA5D);  // 0052FA58 call 0x0052DFD0
    c.ecx = R32(c.esp + 0xCu);  // 0052FA5D mov ecx, [esp+0x0C]
    W32(c.edi, 0x7F48D4u);  // 0052FA61 mov dword ptr [edi], 0x7F48D4
    c.edi = Pop(c);  // 0052FA67 pop edi
    c.esi = Pop(c);  // 0052FA68 pop esi
    W32(c.fs_base, c.ecx);  // 0052FA69 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0052FA70 add esp, 0x10
    return Ret(c);  // 0052FA73 ret
}

// AeThreadFunctor5_vt0080174c_KASSPASS_Invoke (0052FA80): calls ScriptString_Copy, DynArray_AssignString_KASSPASS, HashMap_CopyCtor_KASSPASS; an SEH frame
void AeThreadFunctor5_vt0080174c_KASSPASS_Invoke(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0052FA80 push 0xFFFFFFFF
    Push(c, 0x349470u);  // 0052FA82 push 0x349470
    c.eax = R32(c.fs_base);  // 0052FA87 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0052FA8D push eax
    W32(c.fs_base, c.esp);  // 0052FA8E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0052FA95 sub esp, 0x0C
    Push(c, c.esi);  // 0052FA98 push esi
    c.esi = c.ecx;  // 0052FA99 mov esi, ecx
    c.eax = R32(c.esi + 0x44u);  // 0052FA9B mov eax, [esi+0x44]
    Push(c, c.eax);  // 0052FA9E push eax
    Push(c, c.ecx);  // 0052FA9F push ecx
    c.edx = c.esi + 0x40u;  // 0052FAA0 lea edx, [esi+0x40]
    c.ecx = c.esp;  // 0052FAA3 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 0052FAA5 mov [esp+0x0C], esp
    Push(c, c.edx);  // 0052FAA9 push edx
    CallAt(c, 0x0011D5E0, 0x0052FAAF);  // 0052FAAA call 0x0011D5E0
    c.eax = 0u;  // 0052FAAF xor eax, eax
    c.esp = c.esp - 0xCu;  // 0052FAB1 sub esp, 0x0C
    c.ecx = c.esp;  // 0052FAB4 mov ecx, esp
    W32(c.esp + 0x2Cu, c.eax);  // 0052FAB6 mov [esp+0x2C], eax
    W32(c.ecx, c.eax);  // 0052FABA mov [ecx], eax
    W32(c.ecx + 0x4u, c.eax);  // 0052FABC mov [ecx+0x04], eax
    W32(c.ecx + 0x8u, c.eax);  // 0052FABF mov [ecx+0x08], eax
    c.eax = c.esi + 0x34u;  // 0052FAC2 lea eax, [esi+0x34]
    W32(c.esp + 0x1Cu, c.esp);  // 0052FAC5 mov [esp+0x1C], esp
    Push(c, c.eax);  // 0052FAC9 push eax
    CallAt(c, 0x0052D4A0, 0x0052FACF);  // 0052FACA call 0x0052D4A0
    c.esp = c.esp - 0x28u;  // 0052FACF sub esp, 0x28
    c.edx = c.esi + 0xCu;  // 0052FAD2 lea edx, [esi+0x0C]
    W32(c.esp + 0x48u, c.esp);  // 0052FAD5 mov [esp+0x48], esp
    c.ecx = c.esp;  // 0052FAD9 mov ecx, esp
    Push(c, c.edx);  // 0052FADB push edx
    W8(c.esp + 0x58u, uint8_t(0x1u));  // 0052FADC mov byte ptr [esp+0x58], 0x01
    CallAt(c, 0x0052EED0, 0x0052FAE6);  // 0052FAE1 call 0x0052EED0
    Push(c, c.ecx);  // 0052FAE6 push ecx
    c.ecx = R32(c.esi + 0x8u);  // 0052FAE7 mov ecx, [esi+0x08]
    c.eax = c.esp;  // 0052FAEA mov eax, esp
    W32(c.esp + 0x4Cu, c.esp);  // 0052FAEC mov [esp+0x4C], esp
    W32(c.eax, c.ecx);  // 0052FAF0 mov [eax], ecx
    W32(c.esp + 0x58u, 0xFFFFFFFFu);  // 0052FAF2 mov dword ptr [esp+0x58], 0xFFFFFFFF
    CallAt(c, R32(c.esi + 0x4u), 0x0052FAFD);  // 0052FAFA call [esi+0x04]
    c.ecx = R32(c.esp + 0x50u);  // 0052FAFD mov ecx, [esp+0x50]
    c.esp = c.esp + 0x40u;  // 0052FB01 add esp, 0x40
    W32(c.fs_base, c.ecx);  // 0052FB04 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0052FB0B pop esi
    c.esp = c.esp + 0x18u;  // 0052FB0C add esp, 0x18
    return Ret(c);  // 0052FB0F ret
}

// AeThreadFunctor6_vt00801758_KASSPASS_Ctor (0052FB10): calls HashMap_CopyCtor_KASSPASS, DynArray_AssignString_KASSPASS, ScriptString_Copy; an SEH frame; ret 0x1C
void AeThreadFunctor6_vt00801758_KASSPASS_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0052FB10 push 0xFFFFFFFF
    Push(c, 0x34944Eu);  // 0052FB12 push 0x34944E
    c.eax = R32(c.fs_base);  // 0052FB17 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0052FB1D push eax
    W32(c.fs_base, c.esp);  // 0052FB1E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0052FB25 push ecx
    Push(c, c.esi);  // 0052FB26 push esi
    c.esi = c.ecx;  // 0052FB27 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0052FB29 mov [esp+0x04], esi
    c.eax = R32(c.esp + 0x18u);  // 0052FB2D mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 0052FB31 mov ecx, [esp+0x1C]
    W32(c.esi + 0x4u, c.eax);  // 0052FB35 mov [esi+0x04], eax
    c.eax = R32(c.esp + 0x20u);  // 0052FB38 mov eax, [esp+0x20]
    W32(c.esi, 0x801758u);  // 0052FB3C mov dword ptr [esi], 0x801758
    c.edx = R32(c.ecx);  // 0052FB42 mov edx, [ecx]
    c.ecx = c.esi + 0xCu;  // 0052FB44 lea ecx, [esi+0x0C]
    Push(c, c.eax);  // 0052FB47 push eax
    W32(c.esp + 0x14u, 0x0u);  // 0052FB48 mov dword ptr [esp+0x14], 0x00
    W32(c.esi + 0x8u, c.edx);  // 0052FB50 mov [esi+0x08], edx
    CallAt(c, 0x0052EED0, 0x0052FB58);  // 0052FB53 call 0x0052EED0
    c.edx = R32(c.esp + 0x24u);  // 0052FB58 mov edx, [esp+0x24]
    c.ecx = c.esi + 0x34u;  // 0052FB5C lea ecx, [esi+0x34]
    Push(c, c.edx);  // 0052FB5F push edx
    W8(c.esp + 0x14u, uint8_t(0x1u));  // 0052FB60 mov byte ptr [esp+0x14], 0x01
    W32(c.ecx, 0x0u);  // 0052FB65 mov dword ptr [ecx], 0x00
    W32(c.ecx + 0x4u, 0x0u);  // 0052FB6B mov dword ptr [ecx+0x04], 0x00
    W32(c.ecx + 0x8u, 0x0u);  // 0052FB72 mov dword ptr [ecx+0x08], 0x00
    CallAt(c, 0x0052D4A0, 0x0052FB7E);  // 0052FB79 call 0x0052D4A0
    c.eax = R32(c.esp + 0x28u);  // 0052FB7E mov eax, [esp+0x28]
    Push(c, c.eax);  // 0052FB82 push eax
    c.ecx = c.esi + 0x40u;  // 0052FB83 lea ecx, [esi+0x40]
    W8(c.esp + 0x14u, uint8_t(0x2u));  // 0052FB86 mov byte ptr [esp+0x14], 0x02
    CallAt(c, 0x0011D5E0, 0x0052FB90);  // 0052FB8B call 0x0011D5E0
    c.ecx = R32(c.esp + 0x2Cu);  // 0052FB90 mov ecx, [esp+0x2C]
    c.edx = R32(c.ecx);  // 0052FB94 mov edx, [ecx]
    c.eax = R32(c.esp + 0x30u);  // 0052FB96 mov eax, [esp+0x30]
    W32(c.esi + 0x44u, c.edx);  // 0052FB9A mov [esi+0x44], edx
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0052FB9D mov cl, byte ptr [eax]
    W8(c.esi + 0x48u, uint8_t((c.ecx & 0xFF)));  // 0052FB9F mov byte ptr [esi+0x48], cl
    c.ecx = R32(c.esp + 0x8u);  // 0052FBA2 mov ecx, [esp+0x08]
    c.eax = c.esi;  // 0052FBA6 mov eax, esi
    c.esi = Pop(c);  // 0052FBA8 pop esi
    W32(c.fs_base, c.ecx);  // 0052FBA9 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0052FBB0 add esp, 0x10
    return Ret(c, 0x1C);  // 0052FBB3 ret 0x1C
}

// AeThreadFunctor6_vt00801758_KASSPASS_Invoke (0052FBE0): calls ScriptString_Copy, DynArray_AssignString_KASSPASS, HashMap_CopyCtor_KASSPASS; an SEH frame
void AeThreadFunctor6_vt00801758_KASSPASS_Invoke(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0052FBE0 push 0xFFFFFFFF
    Push(c, 0x349470u);  // 0052FBE2 push 0x349470
    c.eax = R32(c.fs_base);  // 0052FBE7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0052FBED push eax
    W32(c.fs_base, c.esp);  // 0052FBEE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0052FBF5 sub esp, 0x0C
    Push(c, c.esi);  // 0052FBF8 push esi
    c.esi = c.ecx;  // 0052FBF9 mov esi, ecx
    c.ecx = R32(c.esi + 0x44u);  // 0052FBFB mov ecx, [esi+0x44]
    c.eax = 0u;  // 0052FBFE xor eax, eax
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x48u)));  // 0052FC00 mov al, byte ptr [esi+0x48]
    c.edx = c.esi + 0x40u;  // 0052FC03 lea edx, [esi+0x40]
    Push(c, c.eax);  // 0052FC06 push eax
    Push(c, c.ecx);  // 0052FC07 push ecx
    Push(c, c.ecx);  // 0052FC08 push ecx
    c.ecx = c.esp;  // 0052FC09 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 0052FC0B mov [esp+0x10], esp
    Push(c, c.edx);  // 0052FC0F push edx
    CallAt(c, 0x0011D5E0, 0x0052FC15);  // 0052FC10 call 0x0011D5E0
    c.eax = 0u;  // 0052FC15 xor eax, eax
    c.esp = c.esp - 0xCu;  // 0052FC17 sub esp, 0x0C
    c.ecx = c.esp;  // 0052FC1A mov ecx, esp
    W32(c.esp + 0x30u, c.eax);  // 0052FC1C mov [esp+0x30], eax
    W32(c.ecx, c.eax);  // 0052FC20 mov [ecx], eax
    W32(c.ecx + 0x4u, c.eax);  // 0052FC22 mov [ecx+0x04], eax
    W32(c.ecx + 0x8u, c.eax);  // 0052FC25 mov [ecx+0x08], eax
    c.eax = c.esi + 0x34u;  // 0052FC28 lea eax, [esi+0x34]
    W32(c.esp + 0x20u, c.esp);  // 0052FC2B mov [esp+0x20], esp
    Push(c, c.eax);  // 0052FC2F push eax
    CallAt(c, 0x0052D4A0, 0x0052FC35);  // 0052FC30 call 0x0052D4A0
    c.esp = c.esp - 0x28u;  // 0052FC35 sub esp, 0x28
    c.edx = c.esi + 0xCu;  // 0052FC38 lea edx, [esi+0x0C]
    W32(c.esp + 0x4Cu, c.esp);  // 0052FC3B mov [esp+0x4C], esp
    c.ecx = c.esp;  // 0052FC3F mov ecx, esp
    Push(c, c.edx);  // 0052FC41 push edx
    W8(c.esp + 0x5Cu, uint8_t(0x1u));  // 0052FC42 mov byte ptr [esp+0x5C], 0x01
    CallAt(c, 0x0052EED0, 0x0052FC4C);  // 0052FC47 call 0x0052EED0
    Push(c, c.ecx);  // 0052FC4C push ecx
    c.ecx = R32(c.esi + 0x8u);  // 0052FC4D mov ecx, [esi+0x08]
    c.eax = c.esp;  // 0052FC50 mov eax, esp
    W32(c.esp + 0x50u, c.esp);  // 0052FC52 mov [esp+0x50], esp
    W32(c.eax, c.ecx);  // 0052FC56 mov [eax], ecx
    W32(c.esp + 0x5Cu, 0xFFFFFFFFu);  // 0052FC58 mov dword ptr [esp+0x5C], 0xFFFFFFFF
    CallAt(c, R32(c.esi + 0x4u), 0x0052FC63);  // 0052FC60 call [esi+0x04]
    c.ecx = R32(c.esp + 0x54u);  // 0052FC63 mov ecx, [esp+0x54]
    c.esp = c.esp + 0x44u;  // 0052FC67 add esp, 0x44
    W32(c.fs_base, c.ecx);  // 0052FC6A mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0052FC71 pop esi
    c.esp = c.esp + 0x18u;  // 0052FC72 add esp, 0x18
    return Ret(c);  // 0052FC75 ret
}

// Scr_StartThread_vt0080174c_KASSPASS (0052FC80): calls AeThreadFunctor5_vt0080174c_KASSPASS_Ctor; the script interface's 0x922928, 0x92216C; an SEH frame
void Scr_StartThread_vt0080174c_KASSPASS(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0052FC80 push 0xFFFFFFFF
    Push(c, 0x34948Bu);  // 0052FC82 push 0x34948B
    c.eax = R32(c.fs_base);  // 0052FC87 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0052FC8D push eax
    W32(c.fs_base, c.esp);  // 0052FC8E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0052FC95 push ecx
    Push(c, 0x48u);  // 0052FC96 push 0x48
    CallAt(c, R32(0x922928u), 0x0052FC9E);  // 0052FC98 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0052FC9E add esp, 0x04
    W32(c.esp, c.eax);  // 0052FCA1 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 0052FCA6 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 0052FCAE jz 0x0052FCD7
        c.ecx = R32(c.esp + 0x38u);  // 0052FCB0 mov ecx, [esp+0x38]
        c.edx = R32(c.esp + 0x34u);  // 0052FCB4 mov edx, [esp+0x34]
        Push(c, c.ecx);  // 0052FCB8 push ecx
        c.ecx = R32(c.esp + 0x34u);  // 0052FCB9 mov ecx, [esp+0x34]
        Push(c, c.edx);  // 0052FCBD push edx
        c.edx = R32(c.esp + 0x34u);  // 0052FCBE mov edx, [esp+0x34]
        Push(c, c.ecx);  // 0052FCC2 push ecx
        Push(c, c.edx);  // 0052FCC3 push edx
        c.edx = R32(c.esp + 0x34u);  // 0052FCC4 mov edx, [esp+0x34]
        c.ecx = c.esp + 0x38u;  // 0052FCC8 lea ecx, [esp+0x38]
        Push(c, c.ecx);  // 0052FCCC push ecx
        Push(c, c.edx);  // 0052FCCD push edx
        c.ecx = c.eax;  // 0052FCCE mov ecx, eax
        CallAt(c, 0x0052F950, 0x0052FCD5);  // 0052FCD0 call 0x0052F950
        goto loc_0052FCD9;  // 0052FCD5 jmp 0x0052FCD9
    }
    c.eax = 0u;  // 0052FCD7 xor eax, eax
loc_0052FCD9:
    c.ecx = R32(c.esp + 0x14u);  // 0052FCD9 mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x28u);  // 0052FCDD mov edx, [esp+0x28]
    Push(c, c.ecx);  // 0052FCE1 push ecx
    c.ecx = R32(c.esp + 0x20u);  // 0052FCE2 mov ecx, [esp+0x20]
    Push(c, c.eax);  // 0052FCE6 push eax
    c.eax = R32(c.esp + 0x28u);  // 0052FCE7 mov eax, [esp+0x28]
    Push(c, c.edx);  // 0052FCEB push edx
    c.edx = R32(c.esp + 0x24u);  // 0052FCEC mov edx, [esp+0x24]
    Push(c, c.eax);  // 0052FCF0 push eax
    Push(c, c.ecx);  // 0052FCF1 push ecx
    Push(c, c.edx);  // 0052FCF2 push edx
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0052FCF3 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x0052FD01);  // 0052FCFB call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 0052FD01 mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 0052FD05 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 0052FD0C add esp, 0x28
    return Ret(c);  // 0052FD0F ret
}

// Scr_StartThread_vt00801758_KASSPASS (0052FD10): calls AeThreadFunctor6_vt00801758_KASSPASS_Ctor; the script interface's 0x922928, 0x92216C; an SEH frame
void Scr_StartThread_vt00801758_KASSPASS(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0052FD10 push 0xFFFFFFFF
    Push(c, 0x34948Bu);  // 0052FD12 push 0x34948B
    c.eax = R32(c.fs_base);  // 0052FD17 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0052FD1D push eax
    W32(c.fs_base, c.esp);  // 0052FD1E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0052FD25 push ecx
    Push(c, 0x4Cu);  // 0052FD26 push 0x4C
    CallAt(c, R32(0x922928u), 0x0052FD2E);  // 0052FD28 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0052FD2E add esp, 0x04
    W32(c.esp, c.eax);  // 0052FD31 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 0052FD36 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 0052FD3E jz 0x0052FD6C
        c.ecx = R32(c.esp + 0x3Cu);  // 0052FD40 mov ecx, [esp+0x3C]
        c.edx = R32(c.esp + 0x38u);  // 0052FD44 mov edx, [esp+0x38]
        Push(c, c.ecx);  // 0052FD48 push ecx
        c.ecx = R32(c.esp + 0x38u);  // 0052FD49 mov ecx, [esp+0x38]
        Push(c, c.edx);  // 0052FD4D push edx
        c.edx = R32(c.esp + 0x38u);  // 0052FD4E mov edx, [esp+0x38]
        Push(c, c.ecx);  // 0052FD52 push ecx
        c.ecx = R32(c.esp + 0x38u);  // 0052FD53 mov ecx, [esp+0x38]
        Push(c, c.edx);  // 0052FD57 push edx
        Push(c, c.ecx);  // 0052FD58 push ecx
        c.ecx = R32(c.esp + 0x38u);  // 0052FD59 mov ecx, [esp+0x38]
        c.edx = c.esp + 0x3Cu;  // 0052FD5D lea edx, [esp+0x3C]
        Push(c, c.edx);  // 0052FD61 push edx
        Push(c, c.ecx);  // 0052FD62 push ecx
        c.ecx = c.eax;  // 0052FD63 mov ecx, eax
        CallAt(c, 0x0052FB10, 0x0052FD6A);  // 0052FD65 call 0x0052FB10
        goto loc_0052FD6E;  // 0052FD6A jmp 0x0052FD6E
    }
    c.eax = 0u;  // 0052FD6C xor eax, eax
loc_0052FD6E:
    c.edx = R32(c.esp + 0x14u);  // 0052FD6E mov edx, [esp+0x14]
    c.ecx = R32(c.esp + 0x20u);  // 0052FD72 mov ecx, [esp+0x20]
    Push(c, c.edx);  // 0052FD76 push edx
    c.edx = R32(c.esp + 0x20u);  // 0052FD77 mov edx, [esp+0x20]
    Push(c, c.eax);  // 0052FD7B push eax
    c.eax = R32(c.esp + 0x30u);  // 0052FD7C mov eax, [esp+0x30]
    Push(c, c.eax);  // 0052FD80 push eax
    c.eax = R32(c.esp + 0x24u);  // 0052FD81 mov eax, [esp+0x24]
    Push(c, c.ecx);  // 0052FD85 push ecx
    Push(c, c.edx);  // 0052FD86 push edx
    Push(c, c.eax);  // 0052FD87 push eax
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0052FD88 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x0052FD96);  // 0052FD90 call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 0052FD96 mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 0052FD9A mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 0052FDA1 add esp, 0x28
    return Ret(c);  // 0052FDA4 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(004EAC20) { decomp::BroLvl_kasspass_ReleaseStringEntry(ctx); }
DECOMP_FUNC(004EAFE0) { decomp::BroLvl_kasspass_SeatPassenger2(ctx); }
DECOMP_FUNC(004EB0E0) { decomp::BroLvl_kasspass_CheckWeaponFlash(ctx); }
DECOMP_FUNC(004EB220) { decomp::BroLvl_kasspass_E1PassengerOutOfJeep(ctx); }
DECOMP_FUNC(004EB310) { decomp::BroLvl_kasspass_E1PassengerOutOfJeep_Tail(ctx); }
DECOMP_FUNC(004EBA00) { decomp::BroLvl_kasspass_WalkTargetChain(ctx); }
DECOMP_FUNC(004EBF70) { decomp::BroLvl_kasspass_EndOnDeathCalls(ctx); }
DECOMP_FUNC(004EC060) { decomp::LevelScript_kasserine_pass_AnimHandles_kasspass_stuart_drones(ctx); }
DECOMP_FUNC(004EC150) { decomp::LevelScript_kasserine_pass_AnimHandles_kasspass_truck_loaders(ctx); }
DECOMP_FUNC(004EC1A0) { decomp::LevelScript_kasserine_pass_AnimHandles_convoy_stuart_drones(ctx); }
DECOMP_FUNC(004ECF40) { decomp::LevelScript_kasserine_pass_AnimHandles_kasspass_walk_drones(ctx); }
DECOMP_FUNC(004ED000) { decomp::LevelScript_kasserine_pass_AnimHandles_howitzer_m2a1(ctx); }
DECOMP_FUNC(004ED200) { decomp::LevelScript_kasserine_pass_AnimHandles_kasspass_wounded(ctx); }
DECOMP_FUNC(004ED680) { decomp::BroLvl_kasspass_AnimSetNames(ctx); }
DECOMP_FUNC(004ED830) { decomp::BroLvl_kasspass_SetGoalAndCall9228D4(ctx); }
DECOMP_FUNC(004EDB40) { decomp::BroLvl_kasspass_SetGoalFromDefaults(ctx); }
DECOMP_FUNC(004EDC40) { decomp::BroLvl_kasspass_CallSlot9224A4(ctx); }
DECOMP_FUNC(004EDC60) { decomp::BroLvl_kasspass_SetSunSettings(ctx); }
DECOMP_FUNC(004EDD30) { decomp::BroLvl_kasspass_SetAmbientTrack(ctx); }
DECOMP_FUNC(004EDD90) { decomp::BroLvl_kasspass_DuststormFx(ctx); }
DECOMP_FUNC(004EDF00) { decomp::BroLvl_kasspass_UnlinkAndDelete(ctx); }
DECOMP_FUNC(004EE340) { decomp::BroLvl_kasspass_RandomGoalHealth(ctx); }
DECOMP_FUNC(004EE400) { decomp::Bro_kasserine_pass__MissionFail(ctx); }
DECOMP_FUNC(004EEE60) { decomp::BroLvl_kasserine_pass_SaveJeepPosition(ctx); }
DECOMP_FUNC(004EF0A0) { decomp::BroLvl_kasspass_RestoreJeepPosition(ctx); }
DECOMP_FUNC(004EFDA0) { decomp::BroLvl_kasspass_TankCommClipOn(ctx); }
DECOMP_FUNC(004F03E0) { decomp::BroLvl_kasserine_pass_FrontGateWarn(ctx); }
DECOMP_FUNC(004F15B0) { decomp::BroLvl_kasserine_pass_Event5Fences_3(ctx); }
DECOMP_FUNC(004F20C0) { decomp::BroLvl_kasspass_E7DenleyCover(ctx); }
DECOMP_FUNC(004F2370) { decomp::BroLvl_kasspass_VehicleExplode(ctx); }
DECOMP_FUNC(004F25B0) { decomp::BroLvl_kasspass_NotifyByNameHash(ctx); }
DECOMP_FUNC(004F2C10) { decomp::BroLvl_kasspass_CallSlot922414(ctx); }
DECOMP_FUNC(004F31B0) { decomp::ScrField_fire_sound_IsDefined_KASSPASS(ctx); }
DECOMP_FUNC(004F39E0) { decomp::BroLvl_kasspass_Call922414Loop(ctx); }
DECOMP_FUNC(004F4090) { decomp::BroLvl_kasspass_SpawnScriptOriginThread(ctx); }
DECOMP_FUNC(004F5170) { decomp::BroLvl_kasspass_E3BigBattleSpawners(ctx); }
DECOMP_FUNC(004F5380) { decomp::BroLvl_kasspass_TigerBattlePals(ctx); }
DECOMP_FUNC(004F5460) { decomp::BroLvl_kasspass_E3TigerBattleSpawners(ctx); }
DECOMP_FUNC(004F6620) { decomp::BroLvl_kasserine_pass_JeepSniped(ctx); }
DECOMP_FUNC(004F6880) { decomp::BroLvl_kasspass_DenleyLookItsHawkins(ctx); }
DECOMP_FUNC(004F6B70) { decomp::BroLvl_kasspass_ClearPassObjective(ctx); }
DECOMP_FUNC(004F6C70) { decomp::BroLvl_kasspass_SetKeyFieldNotify(ctx); }
DECOMP_FUNC(004FA680) { decomp::BroScr_SetHealthByDifficulty_KASSPASS(ctx); }
DECOMP_FUNC(004FA7F0) { decomp::BroScr_SetHealthByDifficulty_KASSPASS_Tail(ctx); }
DECOMP_FUNC(004FAA40) { decomp::BroLvl_kasspass_AxisDefaultsGoal(ctx); }
DECOMP_FUNC(004FB070) { decomp::BroLvl_kasspass_TankHatchSpawner_Tail(ctx); }
DECOMP_FUNC(004FB580) { decomp::BroLvl_kasspass_LoadVehicleSets(ctx); }
DECOMP_FUNC(004FB598) { decomp::BroLvl_kasspass_LoadVehicleSets_Loop(ctx); }
DECOMP_FUNC(004FBC80) { decomp::BroLvl_kasspass_FriendlyChainTriggersOff(ctx); }
DECOMP_FUNC(004FE380) { decomp::BroLvl_kasspass_Checkpoint7(ctx); }
DECOMP_FUNC(004FE650) { decomp::BroLvl_kasspass_Event1WalkingDrones(ctx); }
DECOMP_FUNC(004FEB90) { decomp::BroLvl_kasspass_Event1To3Defenders_Tail(ctx); }
DECOMP_FUNC(00501420) { decomp::Bro_kasserine_pass_ev3__KillEmplacedStuart(ctx); }
DECOMP_FUNC(00502750) { decomp::BroLvl_kasspass_E4Nest1Mg42(ctx); }
DECOMP_FUNC(005029F0) { decomp::BroLvl_kasspass_Checkpoint4(ctx); }
DECOMP_FUNC(00502F30) { decomp::BroLvl_kasspass_RandomThreadImport(ctx); }
DECOMP_FUNC(005030FD) { decomp::BroLvl_kasspass_StartThreadsLoop(ctx); }
DECOMP_FUNC(00503210) { decomp::BroLvl_kasspass_AxisCall922D14(ctx); }
DECOMP_FUNC(00503470) { decomp::BroLvl_kasspass_RandomArrayPick(ctx); }
DECOMP_FUNC(005060B0) { decomp::BroLvl_kasspass_Event9PanzerIV_Thread(ctx); }
DECOMP_FUNC(00507810) { decomp::BroLvl_kasspass_Molloy1761Engineers_Tail(ctx); }
DECOMP_FUNC(005078B0) { decomp::BroLvl_kasspass_SetHealthThread(ctx); }
DECOMP_FUNC(005087C0) { decomp::BroLvl_kasspass_DeleteAndThread(ctx); }
DECOMP_FUNC(00508890) { decomp::BroLvl_kasspass_SpawnPlanesEnd(ctx); }
DECOMP_FUNC(00509B50) { decomp::Bro_kasserine_pass_ev5__TrigCantDoAnythingWithThatArmor(ctx); }
DECOMP_FUNC(00509EE0) { decomp::Scr_StartThread_ent_KASSPASS_2(ctx); }
DECOMP_FUNC(0050BEF0) { decomp::Scr_StartThread_ent_i_KASSPASS(ctx); }
DECOMP_FUNC(0050C11D) { decomp::BroLvl_kasspass_CanyonDust_Loop(ctx); }
DECOMP_FUNC(0050EE16) { decomp::BroLvl_kasspass_Event9Stuarts_Loop(ctx); }
DECOMP_FUNC(0050EEF0) { decomp::BroLvl_kasspass_P38RocketsCopy(ctx); }
DECOMP_FUNC(0050EF60) { decomp::BroLvl_kasspass_P38RocketsFromRep(ctx); }
DECOMP_FUNC(0050EF90) { decomp::BroLvl_kasspass_P38RocketsFromRep2(ctx); }
DECOMP_FUNC(0050FF40) { decomp::BroScr_SetWheelSmokeFxCall_KASSPASS(ctx); }
DECOMP_FUNC(0051580A) { decomp::BroLvl_kasspass_SpawnConvoyGroup_Free(ctx); }
DECOMP_FUNC(00515930) { decomp::BroLvl_kasspass_ScriptChainThread(ctx); }
DECOMP_FUNC(00516D7D) { decomp::BroLvl_kasspass_ArgStringsLoop(ctx); }
DECOMP_FUNC(00516F90) { decomp::BroLvl_kasspass_ThreadImport516F90(ctx); }
DECOMP_FUNC(00517050) { decomp::BroLvl_kasspass_Call516F90(ctx); }
DECOMP_FUNC(00518DD0) { decomp::BroLvl_kasserine_pass_SetupWoundedDrones(ctx); }
DECOMP_FUNC(00519480) { decomp::BroLvl_kasspass_RegisterKey519480(ctx); }
DECOMP_FUNC(0051B700) { decomp::BroLvl_kasserine_pass_SetupJeepSnipedDrones(ctx); }
DECOMP_FUNC(0051D6C0) { decomp::BroLvl_kasspass_SetupConvoyStuartDronesFall(ctx); }
DECOMP_FUNC(00520E40) { decomp::BroLvl_kasspass_SetZfarThread(ctx); }
DECOMP_FUNC(00520F00) { decomp::BroLvl_kasspass_NotifyThread(ctx); }
DECOMP_FUNC(00526000) { decomp::BroLvl_kasspass_ThreadImport526000(ctx); }
DECOMP_FUNC(00527230) { decomp::BroLvl_kasspass_ThreadImport527230(ctx); }
DECOMP_FUNC(00527290) { decomp::BroLvl_kasspass_StartThreadB527290(ctx); }
DECOMP_FUNC(00527D60) { decomp::BroLvl_kasspass_P38RocketsNotify(ctx); }
DECOMP_FUNC(00527DD0) { decomp::BroLvl_kasspass_ThreadImport527DD0(ctx); }
DECOMP_FUNC(0052B440) { decomp::LevelScript_kasserine_pass_Main(ctx); }
DECOMP_FUNC(0052B970) { decomp::BroLvl_kasspass_ReleaseStringB970(ctx); }
DECOMP_FUNC(0052BA00) { decomp::BroLvl_kasspass_ReleaseStringBA00(ctx); }
DECOMP_FUNC(0052BCB0) { decomp::BroLvl_kasspass_CopyString(ctx); }
DECOMP_FUNC(0052BD10) { decomp::ScriptKeyTable_GetStringCopy(ctx); }
DECOMP_FUNC(0052BD90) { decomp::AeThreadFunctor4_ent_ent_i_str_KASSPASS_Ctor(ctx); }
DECOMP_FUNC(0052BE00) { decomp::AeThreadFunctor4_ent_ent_i_str_Invoke(ctx); }
DECOMP_FUNC(0052BEA0) { decomp::AeThreadFunctor9_ent_ent_str_i_f_f_f_f_b_KASSPASS_Ctor(ctx); }
DECOMP_FUNC(0052BF40) { decomp::AeThreadFunctor9_ent_ent_str_i_f_f_f_f_b_Invoke(ctx); }
DECOMP_FUNC(0052BFB0) { decomp::AeThreadFunctor9_ent_i_f_f_f_f_i_i_i_Invoke(ctx); }
DECOMP_FUNC(0052C000) { decomp::AeThreadFunctor4_ent_ent_str_b_KASSPASS_Ctor(ctx); }
DECOMP_FUNC(0052C070) { decomp::AeThreadFunctor4_ent_ent_str_b_Invoke(ctx); }
DECOMP_FUNC(0052C0B0) { decomp::AeThreadFunctor4_ent_ent_ent_ent_Invoke(ctx); }
DECOMP_FUNC(0052C150) { decomp::AeThreadFunctor4_ent_ent_str_pathnode_Invoke(ctx); }
DECOMP_FUNC(0052C220) { decomp::AeThreadFunctor5_ent_ent_b_f_b_Invoke(ctx); }
DECOMP_FUNC(0052C250) { decomp::AeThreadFunctor7_ent_i_i_i_i_i_str_KASSPASS_Ctor(ctx); }
DECOMP_FUNC(0052C2E0) { decomp::AeThreadFunctor7_ent_i_i_i_i_i_str_Invoke(ctx); }
DECOMP_FUNC(0052C320) { decomp::AeThreadFunctor7_ent_ent_b_b_f_b_i_Invoke(ctx); }
DECOMP_FUNC(0052C360) { decomp::AeThreadFunctor3_ent_str_b_KASSPASS_Ctor(ctx); }
DECOMP_FUNC(0052C3D0) { decomp::AeThreadFunctor3_ent_str_b_Invoke(ctx); }
DECOMP_FUNC(0052C470) { decomp::BroLvl_kasspass_AllocZeroed(ctx); }
DECOMP_FUNC(0052C4B0) { decomp::BroLvl_kasspass_MakeStringEntry(ctx); }
DECOMP_FUNC(0052C510) { decomp::BroLvl_kasspass_CopyEntry(ctx); }
DECOMP_FUNC(0052C5F0) { decomp::AeThreadFunctor3_ent_str_RespawnerAttributes_KASSPASS_Invoke(ctx); }
DECOMP_FUNC(0052C680) { decomp::BroLvl_kasspass_ClearEntries(ctx); }
DECOMP_FUNC(0052C7F0) { decomp::Scr_StartThread_ent_ent_str_i_f_f_f_f_b_KASSPASS(ctx); }
DECOMP_FUNC(0052C920) { decomp::Scr_StartThread_ent_i_f_f_f_f_i_i_i_KASSPASS(ctx); }
DECOMP_FUNC(0052CAD0) { decomp::Scr_StartThread_ent_str_RespawnerAttributes_KASSPASS(ctx); }
DECOMP_FUNC(0052CCD0) { decomp::Scr_StartThread_ent_ent_b_b_f_b_i_KASSPASS(ctx); }
DECOMP_FUNC(0052CD50) { decomp::ScrCall_SendGameMessageBoldCStr_KASSPASS(ctx); }
DECOMP_FUNC(0052D160) { decomp::Scr_StartThread_ent_vec_f_KASSPASS(ctx); }
DECOMP_FUNC(0052D200) { decomp::WaitTilOutputInst1_f_VFunc1(ctx); }
DECOMP_FUNC(0052D210) { decomp::WaitTilOutputInst1_f_VFunc2(ctx); }
DECOMP_FUNC(0052D3E0) { decomp::AeThreadFunctor7_ent_i_i_i_i_i_str_KASSPASS_Dtor(ctx); }
DECOMP_FUNC(0052D4A0) { decomp::DynArray_AssignString_KASSPASS(ctx); }
DECOMP_FUNC(0052D530) { decomp::DynArray_Reserve_KASSPASS(ctx); }
DECOMP_FUNC(0052D710) { decomp::AeThreadFunctor6_vt008000cc_KASSPASS_Invoke(ctx); }
DECOMP_FUNC(0052D780) { decomp::BroLvl_kasspass_AllocD780(ctx); }
DECOMP_FUNC(0052D7C0) { decomp::BroLvl_kasspass_NewStringPair(ctx); }
DECOMP_FUNC(0052D9D0) { decomp::AeThreadFunctor9_ent_arrent_str_i_f_f_f_f_b_KASSPASS_Ctor(ctx); }
DECOMP_FUNC(0052DB00) { decomp::AeThreadFunctor9_ent_arrent_str_i_f_f_f_f_b_KASSPASS_Invoke(ctx); }
DECOMP_FUNC(0052DCA0) { decomp::Scr_StartThread_ent_arrent_str_i_f_f_f_f_b_KASSPASS(ctx); }
DECOMP_FUNC(0052F6A0) { decomp::BroLvl_kasspass_HashMapSetString(ctx); }
DECOMP_FUNC(0052F900) { decomp::BroLvl_kasspass_GetHashMapKeyField(ctx); }
DECOMP_FUNC(0052F950) { decomp::AeThreadFunctor5_vt0080174c_KASSPASS_Ctor(ctx); }
DECOMP_FUNC(0052F9F0) { decomp::AeThreadFunctor_KASSPASS_Dtor_3(ctx); }
DECOMP_FUNC(0052FA80) { decomp::AeThreadFunctor5_vt0080174c_KASSPASS_Invoke(ctx); }
DECOMP_FUNC(0052FB10) { decomp::AeThreadFunctor6_vt00801758_KASSPASS_Ctor(ctx); }
DECOMP_FUNC(0052FBE0) { decomp::AeThreadFunctor6_vt00801758_KASSPASS_Invoke(ctx); }
DECOMP_FUNC(0052FC80) { decomp::Scr_StartThread_vt0080174c_KASSPASS(ctx); }
DECOMP_FUNC(0052FD10) { decomp::Scr_StartThread_vt00801758_KASSPASS(ctx); }
