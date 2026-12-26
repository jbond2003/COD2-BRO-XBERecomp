// script / OMAHEACH mission section, agent 1 round 78: omaheach level script functions (one per code shape; the functions of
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

// BroLvl_omaha_beach_RaftMortars_WaitTill_695EE0 (00695EE0): the texts raft_mortar1, raft_mortar2, artillery_water; calls ScriptString_FromText, ScriptString_Release, Scr_WaitTill; the script interface's 0x9221C4, 0x9221DC; an SEH frame
void BroLvl_omaha_beach_RaftMortars_WaitTill_695EE0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00695EE0 push 0xFFFFFFFF
    Push(c, 0x35BA5Au);  // 00695EE2 push 0x35BA5A
    c.eax = R32(c.fs_base);  // 00695EE7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00695EED push eax
    W32(c.fs_base, c.esp);  // 00695EEE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00695EF5 sub esp, 0x08
    Push(c, c.ebx);  // 00695EF8 push ebx
    Push(c, c.ebp);  // 00695EF9 push ebp
    Push(c, c.esi);  // 00695EFA push esi
    Push(c, c.edi);  // 00695EFB push edi
    Push(c, 0x815EA8u);  // 00695EFC push 0x815EA8
    c.ecx = c.esp + 0x14u;  // 00695F01 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00695F0A);  // 00695F05 call 0x0011EB50
    Push(c, 0x0u);  // 00695F0A push 0x00
    Push(c, 0x0u);  // 00695F0C push 0x00
    Push(c, 0x0u);  // 00695F0E push 0x00
    c.eax = c.esp + 0x1Cu;  // 00695F10 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00695F14 push 0xD786B4C
    Push(c, c.eax);  // 00695F19 push eax
    W32(c.esp + 0x34u, 0x0u);  // 00695F1A mov dword ptr [esp+0x34], 0x00
    CallAt(c, R32(0x9221C4u), 0x00695F28);  // 00695F22 call [0x009221C4]
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 00695F28 or ebx, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 00695F2B add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00695F2E lea ecx, [esp+0x10]
    c.esi = c.eax;  // 00695F32 mov esi, eax
    W32(c.esp + 0x20u, c.ebx);  // 00695F34 mov [esp+0x20], ebx
    CallAt(c, 0x0011D640, 0x00695F3D);  // 00695F38 call 0x0011D640
    Push(c, 0x815E98u);  // 00695F3D push 0x815E98
    c.ecx = c.esp + 0x14u;  // 00695F42 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00695F4B);  // 00695F46 call 0x0011EB50
    Push(c, 0x0u);  // 00695F4B push 0x00
    Push(c, 0x0u);  // 00695F4D push 0x00
    Push(c, 0x0u);  // 00695F4F push 0x00
    c.ecx = c.esp + 0x1Cu;  // 00695F51 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00695F55 push 0xD786B4C
    Push(c, c.ecx);  // 00695F5A push ecx
    W32(c.esp + 0x34u, 0x1u);  // 00695F5B mov dword ptr [esp+0x34], 0x01
    CallAt(c, R32(0x9221C4u), 0x00695F69);  // 00695F63 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00695F69 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00695F6C lea ecx, [esp+0x10]
    c.ebp = c.eax;  // 00695F70 mov ebp, eax
    W32(c.esp + 0x20u, c.ebx);  // 00695F72 mov [esp+0x20], ebx
    CallAt(c, 0x0011D640, 0x00695F7B);  // 00695F76 call 0x0011D640
    c.edi = R32(c.esp + 0x28u);  // 00695F7B mov edi, [esp+0x28]
    c.eax = 0x27A81555u;  // 00695F7F mov eax, 0x27A81555
    Push(c, c.eax);  // 00695F84 push eax
    Push(c, c.ecx);  // 00695F85 push ecx
    c.eax = c.esp;  // 00695F86 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00695F88 mov [esp+0x18], esp
    W32(c.eax, c.edi);  // 00695F8C mov [eax], edi
    CallAt(c, 0x0011E570, 0x00695F93);  // 00695F8E call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00695F93 add esp, 0x08
    Push(c, 0x7F7ABCu);  // 00695F96 push 0x7F7ABC
    c.ecx = c.esp + 0x2Cu;  // 00695F9B lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x00695FA4);  // 00695F9F call 0x0011EB50
    Push(c, 0x0u);  // 00695FA4 push 0x00
    Push(c, 0x0u);  // 00695FA6 push 0x00
    Push(c, 0x0u);  // 00695FA8 push 0x00
    c.edx = c.esp + 0x34u;  // 00695FAA lea edx, [esp+0x34]
    Push(c, c.edx);  // 00695FAE push edx
    Push(c, c.esi);  // 00695FAF push esi
    W32(c.esp + 0x34u, 0x2u);  // 00695FB0 mov dword ptr [esp+0x34], 0x02
    CallAt(c, R32(0x9221DCu), 0x00695FBE);  // 00695FB8 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00695FBE add esp, 0x14
    c.ecx = c.esp + 0x28u;  // 00695FC1 lea ecx, [esp+0x28]
    W32(c.esp + 0x20u, c.ebx);  // 00695FC5 mov [esp+0x20], ebx
    CallAt(c, 0x0011D640, 0x00695FCE);  // 00695FC9 call 0x0011D640
    c.eax = 0x27A81556u;  // 00695FCE mov eax, 0x27A81556
    Push(c, c.eax);  // 00695FD3 push eax
    Push(c, c.ecx);  // 00695FD4 push ecx
    c.eax = c.esp;  // 00695FD5 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 00695FD7 mov [esp+0x30], esp
    W32(c.eax, c.edi);  // 00695FDB mov [eax], edi
    CallAt(c, 0x0011E570, 0x00695FE2);  // 00695FDD call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00695FE2 add esp, 0x08
    Push(c, 0x7F7ABCu);  // 00695FE5 push 0x7F7ABC
    c.ecx = c.esp + 0x2Cu;  // 00695FEA lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x00695FF3);  // 00695FEE call 0x0011EB50
    Push(c, 0x0u);  // 00695FF3 push 0x00
    Push(c, 0x0u);  // 00695FF5 push 0x00
    W32(c.esp + 0x28u, 0x3u);  // 00695FF7 mov dword ptr [esp+0x28], 0x03
    Push(c, 0x0u);  // 00695FFF push 0x00
    c.eax = c.esp + 0x34u;  // 00696001 lea eax, [esp+0x34]
    Push(c, c.eax);  // 00696005 push eax
    Push(c, c.ebp);  // 00696006 push ebp
    CallAt(c, R32(0x9221DCu), 0x0069600D);  // 00696007 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0069600D add esp, 0x14
    c.ecx = c.esp + 0x28u;  // 00696010 lea ecx, [esp+0x28]
    W32(c.esp + 0x20u, c.ebx);  // 00696014 mov [esp+0x20], ebx
    CallAt(c, 0x0011D640, 0x0069601D);  // 00696018 call 0x0011D640
    c.eax = 0x27A81557u;  // 0069601D mov eax, 0x27A81557
    Push(c, c.eax);  // 00696022 push eax
    Push(c, c.ecx);  // 00696023 push ecx
    c.eax = c.esp;  // 00696024 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 00696026 mov [esp+0x30], esp
    W32(c.eax, c.edi);  // 0069602A mov [eax], edi
    CallAt(c, 0x0011E570, 0x00696031);  // 0069602C call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00696031 add esp, 0x08
    Push(c, 0x7F7ABCu);  // 00696034 push 0x7F7ABC
    c.ecx = c.esp + 0x18u;  // 00696039 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00696042);  // 0069603D call 0x0011EB50
    Push(c, 0x0u);  // 00696042 push 0x00
    Push(c, 0x0u);  // 00696044 push 0x00
    Push(c, 0x0u);  // 00696046 push 0x00
    c.ecx = c.esp + 0x20u;  // 00696048 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0069604C push ecx
    Push(c, c.esi);  // 0069604D push esi
    W32(c.esp + 0x34u, 0x4u);  // 0069604E mov dword ptr [esp+0x34], 0x04
    CallAt(c, R32(0x9221DCu), 0x0069605C);  // 00696056 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0069605C add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0069605F lea ecx, [esp+0x14]
    W32(c.esp + 0x20u, c.ebx);  // 00696063 mov [esp+0x20], ebx
    CallAt(c, 0x0011D640, 0x0069606C);  // 00696067 call 0x0011D640
    c.ecx = R32(c.esp + 0x18u);  // 0069606C mov ecx, [esp+0x18]
    c.edi = Pop(c);  // 00696070 pop edi
    c.esi = Pop(c);  // 00696071 pop esi
    c.ebp = Pop(c);  // 00696072 pop ebp
    W32(c.fs_base, c.ecx);  // 00696073 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0069607A pop ebx
    c.esp = c.esp + 0x14u;  // 0069607B add esp, 0x14
    return Ret(c);  // 0069607E ret
}

// BroLvl_omaha_beach_OpenMortarDoor1_WaitNotify_69A8E0 (0069A8E0): the texts open_mortar_door1, trigger, mortar1_door_guy, mortar_door1, Door_Kick_Metal, Schmitty, watchout!, BAN_HAW_SMI_Watchout; calls ScriptString_FromText, ScriptString_Release, ScrWait_NotifyName, ScrCall_SendGameMessageBoldCStr_LIBEATOR; the script interface's 0x9221C4, 0x922520, 0x9221DC, 0x9227B0, 0x922574, 0x92220C; an SEH frame
void BroLvl_omaha_beach_OpenMortarDoor1_WaitNotify_69A8E0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0069A8E0 push 0xFFFFFFFF
    Push(c, 0x35BF92u);  // 0069A8E2 push 0x35BF92
    c.eax = R32(c.fs_base);  // 0069A8E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0069A8ED push eax
    W32(c.fs_base, c.esp);  // 0069A8EE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0069A8F5 sub esp, 0x08
    Push(c, c.esi);  // 0069A8F8 push esi
    Push(c, c.edi);  // 0069A8F9 push edi
    Push(c, 0x816428u);  // 0069A8FA push 0x816428
    c.ecx = c.esp + 0xCu;  // 0069A8FF lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0069A908);  // 0069A903 call 0x0011EB50
    Push(c, 0x0u);  // 0069A908 push 0x00
    Push(c, 0x0u);  // 0069A90A push 0x00
    Push(c, 0x0u);  // 0069A90C push 0x00
    c.eax = c.esp + 0x14u;  // 0069A90E lea eax, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 0069A912 push 0xD786B4C
    Push(c, c.eax);  // 0069A917 push eax
    W32(c.esp + 0x2Cu, 0x0u);  // 0069A918 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, R32(0x9221C4u), 0x0069A926);  // 0069A920 call [0x009221C4]
    c.edi = c.edi | 0xFFFFFFFFu;  // 0069A926 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 0069A929 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 0069A92C lea ecx, [esp+0x08]
    c.esi = c.eax;  // 0069A930 mov esi, eax
    W32(c.esp + 0x18u, c.edi);  // 0069A932 mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x0069A93B);  // 0069A936 call 0x0011D640
    Push(c, 0x83AA58u);  // 0069A93B push 0x83AA58
    Push(c, c.ecx);  // 0069A940 push ecx
    c.eax = c.esp;  // 0069A941 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0069A943 mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 0069A947 mov [eax], esi
    CallAt(c, 0x0011E750, 0x0069A94E);  // 0069A949 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 0069A94E add esp, 0x08
    Push(c, 0x816414u);  // 0069A951 push 0x816414
    c.ecx = c.esp + 0xCu;  // 0069A956 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0069A95F);  // 0069A95A call 0x0011EB50
    Push(c, 0x0u);  // 0069A95F push 0x00
    Push(c, 0x0u);  // 0069A961 push 0x00
    Push(c, 0x0u);  // 0069A963 push 0x00
    c.ecx = c.esp + 0x14u;  // 0069A965 lea ecx, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 0069A969 push 0xD786B4C
    Push(c, c.ecx);  // 0069A96E push ecx
    W32(c.esp + 0x2Cu, 0x1u);  // 0069A96F mov dword ptr [esp+0x2C], 0x01
    CallAt(c, R32(0x9221C4u), 0x0069A97D);  // 0069A977 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0069A97D add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 0069A980 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 0069A984 mov esi, eax
    W32(c.esp + 0x18u, c.edi);  // 0069A986 mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x0069A98F);  // 0069A98A call 0x0011D640
    Push(c, 0x0u);  // 0069A98F push 0x00
    Push(c, c.esi);  // 0069A991 push esi
    CallAt(c, R32(0x922520u), 0x0069A998);  // 0069A992 call [0x00922520]
    c.esp = c.esp + 0x8u;  // 0069A998 add esp, 0x08
    Push(c, 0x816404u);  // 0069A99B push 0x816404
    c.ecx = c.esp + 0xCu;  // 0069A9A0 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0069A9A9);  // 0069A9A4 call 0x0011EB50
    Push(c, 0x0u);  // 0069A9A9 push 0x00
    Push(c, 0x0u);  // 0069A9AB push 0x00
    Push(c, 0x0u);  // 0069A9AD push 0x00
    c.edx = c.esp + 0x14u;  // 0069A9AF lea edx, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 0069A9B3 push 0xD786B4C
    Push(c, c.edx);  // 0069A9B8 push edx
    W32(c.esp + 0x2Cu, 0x2u);  // 0069A9B9 mov dword ptr [esp+0x2C], 0x02
    CallAt(c, R32(0x9221C4u), 0x0069A9C7);  // 0069A9C1 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0069A9C7 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 0069A9CA lea ecx, [esp+0x08]
    c.esi = c.eax;  // 0069A9CE mov esi, eax
    W32(c.esp + 0x18u, c.edi);  // 0069A9D0 mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x0069A9D9);  // 0069A9D4 call 0x0011D640
    Push(c, 0x80B694u);  // 0069A9D9 push 0x80B694
    c.ecx = c.esp + 0xCu;  // 0069A9DE lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0069A9E7);  // 0069A9E2 call 0x0011EB50
    Push(c, 0x0u);  // 0069A9E7 push 0x00
    Push(c, 0x0u);  // 0069A9E9 push 0x00
    Push(c, 0x0u);  // 0069A9EB push 0x00
    c.eax = c.esp + 0x14u;  // 0069A9ED lea eax, [esp+0x14]
    Push(c, c.eax);  // 0069A9F1 push eax
    Push(c, c.esi);  // 0069A9F2 push esi
    W32(c.esp + 0x2Cu, 0x3u);  // 0069A9F3 mov dword ptr [esp+0x2C], 0x03
    CallAt(c, R32(0x9221DCu), 0x0069AA01);  // 0069A9FB call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0069AA01 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 0069AA04 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, c.edi);  // 0069AA08 mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x0069AA11);  // 0069AA0C call 0x0011D640
    Push(c, 0x0u);  // 0069AA11 push 0x00
    Push(c, 0x0u);  // 0069AA13 push 0x00
    Push(c, 0x3ECCCCCDu);  // 0069AA15 push 0x3ECCCCCD
    Push(c, 0xC2C80000u);  // 0069AA1A push 0xC2C80000
    Push(c, c.esi);  // 0069AA1F push esi
    CallAt(c, R32(0x9227B0u), 0x0069AA26);  // 0069AA20 call [0x009227B0]
    Push(c, c.esi);  // 0069AA26 push esi
    CallAt(c, R32(0x922574u), 0x0069AA2D);  // 0069AA27 call [0x00922574]
    Push(c, 0x8163F0u);  // 0069AA2D push 0x8163F0
    CallAt(c, 0x005B45B0, 0x0069AA37);  // 0069AA32 call 0x005B45B0
    c.esp = c.esp + 0x1Cu;  // 0069AA37 add esp, 0x1C
    Push(c, 0x8163D8u);  // 0069AA3A push 0x8163D8
    c.ecx = c.esp + 0x10u;  // 0069AA3F lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0069AA48);  // 0069AA43 call 0x0011EB50
    c.ecx = R32(0x921F94u);  // 0069AA48 mov ecx, [0x00921F94]
    c.eax = R32(c.ecx + 0x8A0u);  // 0069AA4E mov eax, [ecx+0x8A0]
    Push(c, 0x0u);  // 0069AA54 push 0x00
    Push(c, 0x0u);  // 0069AA56 push 0x00
    c.edx = c.esp + 0x14u;  // 0069AA58 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0069AA5C push edx
    Push(c, c.eax);  // 0069AA5D push eax
    W32(c.esp + 0x28u, 0x4u);  // 0069AA5E mov dword ptr [esp+0x28], 0x04
    CallAt(c, R32(0x92220Cu), 0x0069AA6C);  // 0069AA66 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0069AA6C add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 0069AA6F lea ecx, [esp+0x0C]
    W32(c.esp + 0x18u, c.edi);  // 0069AA73 mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x0069AA7C);  // 0069AA77 call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 0069AA7C mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 0069AA80 pop edi
    W32(c.fs_base, c.ecx);  // 0069AA81 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0069AA88 pop esi
    c.esp = c.esp + 0x14u;  // 0069AA89 add esp, 0x14
    return Ret(c);  // 0069AA8C ret
}

// BroLvl_omaha_beach_Event12ChurchGun_WaitNotify_69BDF0 (0069BDF0): a piece of BroLvl_omaha_beach_Event12ChurchGun (+0x1D0); the texts objective_complete_11, targetname, church_front_node, church_enter, trigger, ***EVENT 13 - CROSS THE CHURCH***, church_end, objective_complete_12; calls ScrWait_NotifyName, ScriptString_FromText, ScriptString_Release, ScrCall_SendGameMessageBoldCStr_KASSPASS, Scr_HashName; the script interface's 0x9221CC, 0x922618, 0x9221C4, 0x9221A4; an SEH frame
void BroLvl_omaha_beach_Event12ChurchGun_WaitNotify_69BDF0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 0069BDF0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0069BDF6 push 0xFFFFFFFF
    Push(c, 0x35C14Eu);  // 0069BDF8 push 0x35C14E
    Push(c, c.eax);  // 0069BDFD push eax
    c.eax = R32(0x921F94u);  // 0069BDFE mov eax, [0x00921F94]
    W32(c.fs_base, c.esp);  // 0069BE03 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 0069BE0A sub esp, 0x10
    Push(c, c.ebx);  // 0069BE0D push ebx
    c.ebx = 0u;  // 0069BE0E xor ebx, ebx
    ua = c.eax; ub = c.ebx;
    Push(c, c.esi);  // 0069BE12 push esi
    if (ua != ub) {  // 0069BE13 jz 0x0069BE1A
        c.ecx = c.eax + 0x4u;  // 0069BE15 lea ecx, [eax+0x04]
        goto loc_0069BE1C;  // 0069BE18 jmp 0x0069BE1C
    }
    c.ecx = 0u;  // 0069BE1A xor ecx, ecx
loc_0069BE1C:
    Push(c, 0x816634u);  // 0069BE1C push 0x816634
    Push(c, c.ecx);  // 0069BE21 push ecx
    W32(c.esp + 0x18u, c.esp);  // 0069BE22 mov [esp+0x18], esp
    c.ecx = R32(c.ecx);  // 0069BE26 mov ecx, [ecx]
    c.eax = c.esp;  // 0069BE28 mov eax, esp
    W32(c.eax, c.ecx);  // 0069BE2A mov [eax], ecx
    CallAt(c, 0x0011E750, 0x0069BE31);  // 0069BE2C call 0x0011E750
    c.esp = c.esp + 0x8u;  // 0069BE31 add esp, 0x08
    Push(c, 0x82DDA8u);  // 0069BE34 push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 0069BE39 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0069BE42);  // 0069BE3D call 0x0011EB50
    Push(c, 0x81672Cu);  // 0069BE42 push 0x81672C
    c.ecx = c.esp + 0xCu;  // 0069BE47 lea ecx, [esp+0x0C]
    W32(c.esp + 0x24u, c.ebx);  // 0069BE4B mov [esp+0x24], ebx
    CallAt(c, 0x0011EB50, 0x0069BE54);  // 0069BE4F call 0x0011EB50
    Push(c, c.ebx);  // 0069BE54 push ebx
    Push(c, c.ebx);  // 0069BE55 push ebx
    c.edx = c.esp + 0x14u;  // 0069BE56 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0069BE5A push edx
    c.eax = c.esp + 0x14u;  // 0069BE5B lea eax, [esp+0x14]
    Push(c, c.eax);  // 0069BE5F push eax
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 0069BE60 mov byte ptr [esp+0x30], 0x01
    CallAt(c, R32(0x9221CCu), 0x0069BE6B);  // 0069BE65 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0069BE6B add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x10u, c.eax);  // 0069BE71 mov [esp+0x10], eax
    if (ua == ub) {  // 0069BE75 jnz 0x0069BE7B
        W32(c.esp + 0x10u, c.ebx);  // 0069BE77 mov [esp+0x10], ebx
    }
    c.ecx = c.esp + 0x8u;  // 0069BE7B lea ecx, [esp+0x08]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 0069BE7F mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x0069BE88);  // 0069BE83 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 0069BE88 lea ecx, [esp+0x0C]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 0069BE8C mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0069BE99);  // 0069BE94 call 0x0011D640
    c.ecx = R32(0x921F94u);  // 0069BE99 mov ecx, [0x00921F94]
    c.eax = R32(c.ecx + 0x7F8u);  // 0069BE9F mov eax, [ecx+0x7F8]
    c.edx = c.esp + 0x10u;  // 0069BEA5 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0069BEA9 push edx
    Push(c, c.eax);  // 0069BEAA push eax
    CallAt(c, R32(0x922618u), 0x0069BEB1);  // 0069BEAB call [0x00922618]
    c.esp = c.esp + 0x8u;  // 0069BEB1 add esp, 0x08
    Push(c, 0x81671Cu);  // 0069BEB4 push 0x81671C
    c.ecx = c.esp + 0x10u;  // 0069BEB9 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0069BEC2);  // 0069BEBD call 0x0011EB50
    Push(c, c.ebx);  // 0069BEC2 push ebx
    Push(c, c.ebx);  // 0069BEC3 push ebx
    Push(c, c.ebx);  // 0069BEC4 push ebx
    c.eax = c.esp + 0x18u;  // 0069BEC5 lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 0069BEC9 push 0xD786B4C
    Push(c, c.eax);  // 0069BECE push eax
    W32(c.esp + 0x34u, 0x2u);  // 0069BECF mov dword ptr [esp+0x34], 0x02
    CallAt(c, R32(0x9221C4u), 0x0069BEDD);  // 0069BED7 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0069BEDD add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0069BEE0 lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 0069BEE4 mov esi, eax
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 0069BEE6 mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0069BEF3);  // 0069BEEE call 0x0011D640
    Push(c, 0x83AA58u);  // 0069BEF3 push 0x83AA58
    Push(c, c.ecx);  // 0069BEF8 push ecx
    c.eax = c.esp;  // 0069BEF9 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0069BEFB mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 0069BEFF mov [eax], esi
    CallAt(c, 0x0011E750, 0x0069BF06);  // 0069BF01 call 0x0011E750
    Push(c, 0x8166F8u);  // 0069BF06 push 0x8166F8
    CallAt(c, 0x0052CD50, 0x0069BF10);  // 0069BF0B call 0x0052CD50
    c.esp = c.esp + 0xCu;  // 0069BF10 add esp, 0x0C
    Push(c, 0x8166ECu);  // 0069BF13 push 0x8166EC
    c.ecx = c.esp + 0x10u;  // 0069BF18 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0069BF21);  // 0069BF1C call 0x0011EB50
    Push(c, c.ebx);  // 0069BF21 push ebx
    Push(c, c.ebx);  // 0069BF22 push ebx
    Push(c, c.ebx);  // 0069BF23 push ebx
    c.ecx = c.esp + 0x18u;  // 0069BF24 lea ecx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 0069BF28 push 0xD786B4C
    Push(c, c.ecx);  // 0069BF2D push ecx
    W32(c.esp + 0x34u, 0x3u);  // 0069BF2E mov dword ptr [esp+0x34], 0x03
    CallAt(c, R32(0x9221C4u), 0x0069BF3C);  // 0069BF36 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0069BF3C add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0069BF3F lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 0069BF43 mov esi, eax
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 0069BF45 mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0069BF52);  // 0069BF4D call 0x0011D640
    Push(c, 0x83AA58u);  // 0069BF52 push 0x83AA58
    Push(c, c.ecx);  // 0069BF57 push ecx
    c.eax = c.esp;  // 0069BF58 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0069BF5A mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 0069BF5E mov [eax], esi
    CallAt(c, 0x0011E750, 0x0069BF65);  // 0069BF60 call 0x0011E750
    c.eax = R32(0x921F94u);  // 0069BF65 mov eax, [0x00921F94]
    c.esp = c.esp + 0x8u;  // 0069BF6A add esp, 0x08
    if (c.eax != c.ebx) {  // 0069BF6F jz 0x0069BF74
        c.ebx = c.eax + 0x4u;  // 0069BF71 lea ebx, [eax+0x04]
    }
    c.edx = c.esp + 0x14u;  // 0069BF74 lea edx, [esp+0x14]
    Push(c, 0x8166D4u);  // 0069BF78 push 0x8166D4
    Push(c, c.edx);  // 0069BF7D push edx
    CallAt(c, 0x0011D890, 0x0069BF83);  // 0069BF7E call 0x0011D890
    c.eax = R32(c.eax);  // 0069BF83 mov eax, [eax]
    c.ecx = R32(c.ebx);  // 0069BF85 mov ecx, [ebx]
    Push(c, c.eax);  // 0069BF87 push eax
    Push(c, c.ecx);  // 0069BF88 push ecx
    CallAt(c, R32(0x9221A4u), 0x0069BF8F);  // 0069BF89 call [0x009221A4]
    c.ecx = R32(c.esp + 0x28u);  // 0069BF8F mov ecx, [esp+0x28]
    c.esp = c.esp + 0x10u;  // 0069BF93 add esp, 0x10
    c.esi = Pop(c);  // 0069BF96 pop esi
    W32(c.fs_base, c.ecx);  // 0069BF97 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0069BF9E pop ebx
    c.esp = c.esp + 0x1Cu;  // 0069BF9F add esp, 0x1C
    return Ret(c);  // 0069BFA2 ret
}

// BroLvl_omaha_beach_GrenadeGuy88Plume_WaitLoop_69C409 (0069C409): a piece of BroLvl_omaha_beach_GrenadeGuy88Plume (+0x89); the texts stand, origin_2nd_88_plume; calls Scr_Wait, ScriptString_Equals, ScriptString_FromText, Mission_CallPickTeamParams2_Undef, ScriptString_Release, BroLvl_omaheach_EndOn_DoDamage; the script interface's 0x922234, 0x922600, 0x9221C4, 0x922B20, 0x922D14, 0x922D24; a loop; no return of its own (runs on or jumps on)
void BroLvl_omaha_beach_GrenadeGuy88Plume_WaitLoop_69C409(X86Context& c) {
    c.esp = c.esp;  // 0069C409 lea esp, [esp]
loc_0069C410:
    Push(c, 0x9u);  // 0069C410 push 0x09
    Push(c, 0x6u);  // 0069C412 push 0x06
    CallAt(c, R32(0x922234u), 0x0069C41A);  // 0069C414 call [0x00922234]
    c.esp = c.esp + 0x4u;  // 0069C41A add esp, 0x04
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0069C41D cvtsi2ss xmm0, eax
    W32(c.esp, c.xmm[0].u[0]);  // 0069C421 movss [esp], xmm0
    CallAt(c, 0x0011E4F0, 0x0069C42B);  // 0069C426 call 0x0011E4F0
    c.ecx = R32(0x921F94u);  // 0069C42B mov ecx, [0x00921F94]
    c.eax = R32(c.ecx + 0x7F8u);  // 0069C431 mov eax, [ecx+0x7F8]
    c.edx = c.esp + 0x10u;  // 0069C437 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0069C43B push edx
    Push(c, c.eax);  // 0069C43C push eax
    CallAt(c, R32(0x922600u), 0x0069C443);  // 0069C43D call [0x00922600]
    c.eax = c.esp + 0x18u;  // 0069C443 lea eax, [esp+0x18]
    Push(c, 0x83680Cu);  // 0069C447 push 0x83680C
    Push(c, c.eax);  // 0069C44C push eax
    CallAt(c, 0x0011D7C0, 0x0069C452);  // 0069C44D call 0x0011D7C0
    c.esp = c.esp + 0x14u;  // 0069C452 add esp, 0x14
    if ((c.eax & 0xFF) != 0) {  // 0069C457 jz 0x0069C557
        Push(c, 0xD2u);  // 0069C45D push 0xD2
        Push(c, 0xFFFFFF2Eu);  // 0069C462 push 0xFFFFFF2E
        CallAt(c, R32(0x922234u), 0x0069C46D);  // 0069C467 call [0x00922234]
        Push(c, 0xB4u);  // 0069C46D push 0xB4
        Push(c, 0xFFFFFF2Eu);  // 0069C472 push 0xFFFFFF2E
        c.edi = c.eax;  // 0069C477 mov edi, eax
        CallAt(c, R32(0x922234u), 0x0069C47F);  // 0069C479 call [0x00922234]
        c.esp = c.esp + 0x10u;  // 0069C47F add esp, 0x10
        Push(c, 0x8167F8u);  // 0069C482 push 0x8167F8
        c.ecx = c.esp + 0x14u;  // 0069C487 lea ecx, [esp+0x14]
        c.ebp = c.eax;  // 0069C48B mov ebp, eax
        CallAt(c, 0x0011EB50, 0x0069C492);  // 0069C48D call 0x0011EB50
        Push(c, 0x0u);  // 0069C492 push 0x00
        Push(c, 0x0u);  // 0069C494 push 0x00
        Push(c, 0x0u);  // 0069C496 push 0x00
        c.xmm[0].f[0] = float(int32_t(c.ebp));  // 0069C498 cvtsi2ss xmm0, ebp
        c.ecx = c.esp + 0x1Cu;  // 0069C49C lea ecx, [esp+0x1C]
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0069C4A0 movss [esp+0x20], xmm0
        Push(c, 0xD786B4Cu);  // 0069C4A6 push 0xD786B4C
        c.xmm[0].f[0] = float(int32_t(c.edi));  // 0069C4AB cvtsi2ss xmm0, edi
        Push(c, c.ecx);  // 0069C4AF push ecx
        W8(c.esp + 0x9Cu, uint8_t(0x1u));  // 0069C4B0 mov byte ptr [esp+0x9C], 0x01
        W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 0069C4B8 movss [esp+0x64], xmm0
        CallAt(c, R32(0x9221C4u), 0x0069C4C4);  // 0069C4BE call [0x009221C4]
        Push(c, c.eax);  // 0069C4C4 push eax
        c.edx = c.esp + 0x80u;  // 0069C4C5 lea edx, [esp+0x80]
        Push(c, c.edx);  // 0069C4CC push edx
        CallAt(c, R32(0x922B20u), 0x0069C4D3);  // 0069C4CD call [0x00922B20]
        c.ecx = R32(c.eax);  // 0069C4D3 mov ecx, [eax]
        c.edx = R32(c.eax + 0x4u);  // 0069C4D5 mov edx, [eax+0x04]
        c.eax = R32(c.eax + 0x8u);  // 0069C4D8 mov eax, [eax+0x08]
        W32(c.esp + 0x3Cu, c.ecx);  // 0069C4DB mov [esp+0x3C], ecx
        LoadSS(c, 2, R32(c.esp + 0x3Cu));  // 0069C4DF movss xmm2, dword ptr [esp+0x3C]
        c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0x6Cu));  // 0069C4E5 addss xmm2, [esp+0x6C]
        W32(c.esp + 0x40u, c.edx);  // 0069C4EB mov [esp+0x40], edx
        LoadSS(c, 0, R32(c.esp + 0x40u));  // 0069C4EF movss xmm0, dword ptr [esp+0x40]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x30u));  // 0069C4F5 addss xmm0, [esp+0x30]
        c.esp = c.esp + 0x10u;  // 0069C4FB add esp, 0x10
        W32(c.esp + 0x34u, c.eax);  // 0069C4FE mov [esp+0x34], eax
        LoadSS(c, 1, R32(c.esp + 0x34u));  // 0069C502 movss xmm1, dword ptr [esp+0x34]
        W32(c.esp + 0x38u, c.xmm[2].u[0]);  // 0069C508 movss [esp+0x38], xmm2
        c.edx = R32(c.esp + 0x38u);  // 0069C50E mov edx, [esp+0x38]
        c.ecx = c.esp;  // 0069C512 mov ecx, esp
        W32(c.ecx, c.edx);  // 0069C514 mov [ecx], edx
        W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0069C516 movss [esp+0x3C], xmm0
        c.eax = R32(c.esp + 0x3Cu);  // 0069C51C mov eax, [esp+0x3C]
        W32(c.ecx + 0x4u, c.eax);  // 0069C520 mov [ecx+0x04], eax
        Push(c, c.ecx);  // 0069C523 push ecx
        W32(c.esp + 0x44u, c.xmm[1].u[0]);  // 0069C524 movss [esp+0x44], xmm1
        c.edx = R32(c.esp + 0x44u);  // 0069C52A mov edx, [esp+0x44]
        c.eax = c.esp;  // 0069C52E mov eax, esp
        W32(c.ecx + 0x8u, c.edx);  // 0069C530 mov [ecx+0x08], edx
        W32(c.esp + 0x2Cu, c.esp);  // 0069C533 mov [esp+0x2C], esp
        W32(c.eax, c.esi);  // 0069C537 mov [eax], esi
        CallAt(c, 0x00148C90, 0x0069C53E);  // 0069C539 call 0x00148C90
        c.esp = c.esp + 0x10u;  // 0069C53E add esp, 0x10
        c.ecx = c.esp + 0x10u;  // 0069C541 lea ecx, [esp+0x10]
        W8(c.esp + 0x88u, uint8_t(0x0u));  // 0069C545 mov byte ptr [esp+0x88], 0x00
        CallAt(c, 0x0011D640, 0x0069C552);  // 0069C54D call 0x0011D640
        goto loc_0069C617;  // 0069C552 jmp 0x0069C617
    }
    Push(c, 0x82u);  // 0069C557 push 0x82
    Push(c, 0xFFFFFF7Eu);  // 0069C55C push 0xFFFFFF7E
    CallAt(c, R32(0x922234u), 0x0069C567);  // 0069C561 call [0x00922234]
    Push(c, 0x8Cu);  // 0069C567 push 0x8C
    Push(c, 0xFFFFFF74u);  // 0069C56C push 0xFFFFFF74
    c.edi = c.eax;  // 0069C571 mov edi, eax
    CallAt(c, R32(0x922234u), 0x0069C579);  // 0069C573 call [0x00922234]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0069C579 cvtsi2ss xmm0, eax
    c.eax = R32(0x921FA8u);  // 0069C57D mov eax, [0x00921FA8]
    Push(c, c.eax);  // 0069C582 push eax
    c.ecx = c.esp + 0x88u;  // 0069C583 lea ecx, [esp+0x88]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0069C58A movss [esp+0x2C], xmm0
    c.xmm[0].f[0] = float(int32_t(c.edi));  // 0069C590 cvtsi2ss xmm0, edi
    Push(c, c.ecx);  // 0069C594 push ecx
    W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 0069C595 movss [esp+0x74], xmm0
    CallAt(c, R32(0x922B20u), 0x0069C5A1);  // 0069C59B call [0x00922B20]
    c.edx = R32(c.eax);  // 0069C5A1 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0069C5A3 mov ecx, [eax+0x04]
    W32(c.esp + 0x50u, c.edx);  // 0069C5A6 mov [esp+0x50], edx
    c.edx = R32(c.eax + 0x8u);  // 0069C5AA mov edx, [eax+0x08]
    LoadSS(c, 2, R32(c.esp + 0x50u));  // 0069C5AD movss xmm2, dword ptr [esp+0x50]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0x74u));  // 0069C5B3 addss xmm2, [esp+0x74]
    W32(c.esp + 0x54u, c.ecx);  // 0069C5B9 mov [esp+0x54], ecx
    LoadSS(c, 1, R32(c.esp + 0x54u));  // 0069C5BD movss xmm1, dword ptr [esp+0x54]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x30u));  // 0069C5C3 addss xmm1, [esp+0x30]
    W32(c.esp + 0x58u, c.edx);  // 0069C5C9 mov [esp+0x58], edx
    LoadSS(c, 0, R32(c.esp + 0x58u));  // 0069C5CD movss xmm0, dword ptr [esp+0x58]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EE38u));  // 0069C5D3 addss xmm0, [0x0083EE38]
    c.esp = c.esp + 0xCu;  // 0069C5DB add esp, 0x0C
    W32(c.esp + 0x50u, c.xmm[2].u[0]);  // 0069C5DE movss [esp+0x50], xmm2
    c.ecx = R32(c.esp + 0x50u);  // 0069C5E4 mov ecx, [esp+0x50]
    c.eax = c.esp;  // 0069C5E8 mov eax, esp
    W32(c.eax, c.ecx);  // 0069C5EA mov [eax], ecx
    W32(c.esp + 0x54u, c.xmm[1].u[0]);  // 0069C5EC movss [esp+0x54], xmm1
    c.edx = R32(c.esp + 0x54u);  // 0069C5F2 mov edx, [esp+0x54]
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 0069C5F6 movss [esp+0x58], xmm0
    c.ecx = R32(c.esp + 0x58u);  // 0069C5FC mov ecx, [esp+0x58]
    W32(c.eax + 0x4u, c.edx);  // 0069C600 mov [eax+0x04], edx
    Push(c, c.ecx);  // 0069C603 push ecx
    W32(c.eax + 0x8u, c.ecx);  // 0069C604 mov [eax+0x08], ecx
    c.eax = c.esp;  // 0069C607 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0069C609 mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 0069C60D mov [eax], esi
    CallAt(c, 0x00148C90, 0x0069C614);  // 0069C60F call 0x00148C90
    c.esp = c.esp + 0x10u;  // 0069C614 add esp, 0x10
loc_0069C617:
    c.edx = R32(0x921F94u);  // 0069C617 mov edx, [0x00921F94]
    SetLow8(c.eax, uint32_t(R8(c.edx + 0x974u)));  // 0069C61D mov al, byte ptr [edx+0x974]
    if ((c.eax & 0xFF) == 0) goto loc_0069C410;  // 0069C625 jz 0x0069C410
    Push(c, 0x0u);  // 0069C62B push 0x00
    Push(c, c.esi);  // 0069C62D push esi
    CallAt(c, R32(0x922D14u), 0x0069C634);  // 0069C62E call [0x00922D14]
    Push(c, 0x0u);  // 0069C634 push 0x00
    Push(c, c.esi);  // 0069C636 push esi
    CallAt(c, R32(0x922D24u), 0x0069C63D);  // 0069C637 call [0x00922D24]
    c.esp = c.esp + 0xCu;  // 0069C63D add esp, 0x0C
    c.eax = c.esp;  // 0069C640 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0069C642 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 0069C646 mov [eax], esi
    CallAt(c, 0x006980F0, 0x0069C64D);  // 0069C648 call 0x006980F0
    x86_trap(c, 0x69C64D, "int3");  // 0069C64D int3
}

// BroLvl_omaha_beach_WaitNotifyLoop_69C8D0 (0069C8D0): a piece of FUN_0069c650 (+0x280); the texts hit_mines, gameplay_start, bunker_killed, There you go!, OMA_E01L16_HAW_ThereYouGo, Keep it up!, OMA_E01L17_HAW_KeepItUp, Direct hit!, OMA_E01L15_HAW_DirectHit; calls Scr_EndOnString, ScrWait_NotifyName, ScrCall_SendGameMessageBoldCStr_OMAHEACH, ScriptString_FromText, ScriptString_Release, ScrCall_SendGameMessageBoldCStr_LIBEATOR; the script interface's 0x922188, 0x92222C, 0x92220C; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_omaha_beach_WaitNotifyLoop_69C8D0(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0069C8D0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0069C8D6 push 0xFFFFFFFF
    Push(c, 0x35C20Au);  // 0069C8D8 push 0x35C20A
    Push(c, c.eax);  // 0069C8DD push eax
    c.eax = R32(0x921F94u);  // 0069C8DE mov eax, [0x00921F94]
    W32(c.fs_base, c.esp);  // 0069C8E3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 0069C8EA sub esp, 0x10
    ua = c.eax;
    Push(c, c.esi);  // 0069C8EF push esi
    if (ua != 0) {  // 0069C8F0 jz 0x0069C8F7
        c.ecx = c.eax + 0x4u;  // 0069C8F2 lea ecx, [eax+0x04]
        goto loc_0069C8F9;  // 0069C8F5 jmp 0x0069C8F9
    }
    c.ecx = 0u;  // 0069C8F7 xor ecx, ecx
loc_0069C8F9:
    Push(c, 0x81694Cu);  // 0069C8F9 push 0x81694C
    Push(c, c.ecx);  // 0069C8FE push ecx
    c.ecx = R32(c.ecx);  // 0069C8FF mov ecx, [ecx]
    c.eax = c.esp;  // 0069C901 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0069C903 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 0069C907 mov [eax], ecx
    CallAt(c, 0x0011D930, 0x0069C90E);  // 0069C909 call 0x0011D930
    c.eax = R32(0x921F94u);  // 0069C90E mov eax, [0x00921F94]
    c.esp = c.esp + 0x8u;  // 0069C913 add esp, 0x08
    if (c.eax != 0) {  // 0069C918 jz 0x0069C91F
        c.eax = c.eax + 0x4u;  // 0069C91A add eax, 0x04
        goto loc_0069C921;  // 0069C91D jmp 0x0069C921
    }
    c.eax = 0u;  // 0069C91F xor eax, eax
loc_0069C921:
    c.eax = R32(c.eax);  // 0069C921 mov eax, [eax]
    Push(c, 0x47B05CA0u);  // 0069C923 push 0x47B05CA0
    Push(c, c.eax);  // 0069C928 push eax
    CallAt(c, R32(0x922188u), 0x0069C92F);  // 0069C929 call [0x00922188]
    c.eax = R32(0x921F94u);  // 0069C92F mov eax, [0x00921F94]
    c.esp = c.esp + 0x8u;  // 0069C934 add esp, 0x08
    if (c.eax != 0) {  // 0069C939 jz 0x0069C940
        c.eax = c.eax + 0x4u;  // 0069C93B add eax, 0x04
        goto loc_0069C942;  // 0069C93E jmp 0x0069C942
    }
    c.eax = 0u;  // 0069C940 xor eax, eax
loc_0069C942:
    c.edx = R32(c.eax);  // 0069C942 mov edx, [eax]
    Push(c, 0x81693Cu);  // 0069C944 push 0x81693C
    Push(c, c.ecx);  // 0069C949 push ecx
    c.ecx = c.esp;  // 0069C94A mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0069C94C mov [esp+0x18], esp
    W32(c.ecx, c.edx);  // 0069C950 mov [ecx], edx
    CallAt(c, 0x0011E750, 0x0069C957);  // 0069C952 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 0069C957 add esp, 0x08
    c.esi = c.esi | 0xFFFFFFFFu;  // 0069C95A or esi, 0xFFFFFFFF
    c.ecx = c.ecx;  // 0069C95D lea ecx, [ecx]
loc_0069C960:
    c.eax = R32(0x921F94u);  // 0069C960 mov eax, [0x00921F94]
    if (c.eax != 0) {  // 0069C967 jz 0x0069C96E
        c.ecx = c.eax + 0x4u;  // 0069C969 lea ecx, [eax+0x04]
        goto loc_0069C970;  // 0069C96C jmp 0x0069C970
    }
    c.ecx = 0u;  // 0069C96E xor ecx, ecx
loc_0069C970:
    Push(c, 0x81692Cu);  // 0069C970 push 0x81692C
    Push(c, c.ecx);  // 0069C975 push ecx
    c.ecx = R32(c.ecx);  // 0069C976 mov ecx, [ecx]
    c.eax = c.esp;  // 0069C978 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0069C97A mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 0069C97E mov [eax], ecx
    CallAt(c, 0x0011E750, 0x0069C985);  // 0069C980 call 0x0011E750
    Push(c, 0x2u);  // 0069C985 push 0x02
    CallAt(c, R32(0x92222Cu), 0x0069C98D);  // 0069C987 call [0x0092222C]
    c.esp = c.esp + 0xCu;  // 0069C98D add esp, 0x0C
    c.eax = c.eax + 1u;  // 0069C990 inc eax
    c.eax = c.eax - 1u;  // 0069C991 dec eax
    if (c.eax != 0) {  // 0069C992 jz 0x0069CA46
        c.eax = c.eax - 1u;  // 0069C998 dec eax
        if (c.eax != 0) {  // 0069C999 jz 0x0069C9F2
            c.eax = c.eax - 1u;  // 0069C99B dec eax
            if (c.eax != 0) goto loc_0069C960;  // 0069C99C jnz 0x0069C960
            Push(c, 0x81691Cu);  // 0069C99E push 0x81691C
            CallAt(c, 0x006D1000, 0x0069C9A8);  // 0069C9A3 call 0x006D1000
            c.esp = c.esp + 0x4u;  // 0069C9A8 add esp, 0x04
            Push(c, 0x816900u);  // 0069C9AB push 0x816900
            c.ecx = c.esp + 0x8u;  // 0069C9B0 lea ecx, [esp+0x08]
            CallAt(c, 0x0011EB50, 0x0069C9B9);  // 0069C9B4 call 0x0011EB50
            c.edx = R32(0x921F94u);  // 0069C9B9 mov edx, [0x00921F94]
            c.eax = R32(c.edx + 0x8A0u);  // 0069C9BF mov eax, [edx+0x8A0]
            Push(c, 0x0u);  // 0069C9C5 push 0x00
            Push(c, 0x0u);  // 0069C9C7 push 0x00
            c.ecx = c.esp + 0xCu;  // 0069C9C9 lea ecx, [esp+0x0C]
            Push(c, c.ecx);  // 0069C9CD push ecx
            Push(c, c.eax);  // 0069C9CE push eax
            W32(c.esp + 0x2Cu, 0x2u);  // 0069C9CF mov dword ptr [esp+0x2C], 0x02
            CallAt(c, R32(0x92220Cu), 0x0069C9DD);  // 0069C9D7 call [0x0092220C]
            c.esp = c.esp + 0x10u;  // 0069C9DD add esp, 0x10
            c.ecx = c.esp + 0x4u;  // 0069C9E0 lea ecx, [esp+0x04]
            W32(c.esp + 0x1Cu, c.esi);  // 0069C9E4 mov [esp+0x1C], esi
            CallAt(c, 0x0011D640, 0x0069C9ED);  // 0069C9E8 call 0x0011D640
            goto loc_0069C960;  // 0069C9ED jmp 0x0069C960
        }
        Push(c, 0x8168F4u);  // 0069C9F2 push 0x8168F4
        CallAt(c, 0x005B45B0, 0x0069C9FC);  // 0069C9F7 call 0x005B45B0
        c.esp = c.esp + 0x4u;  // 0069C9FC add esp, 0x04
        Push(c, 0x8168DCu);  // 0069C9FF push 0x8168DC
        c.ecx = c.esp + 0xCu;  // 0069CA04 lea ecx, [esp+0x0C]
        CallAt(c, 0x0011EB50, 0x0069CA0D);  // 0069CA08 call 0x0011EB50
        c.edx = R32(0x921F94u);  // 0069CA0D mov edx, [0x00921F94]
        c.eax = R32(c.edx + 0x8A0u);  // 0069CA13 mov eax, [edx+0x8A0]
        Push(c, 0x0u);  // 0069CA19 push 0x00
        Push(c, 0x0u);  // 0069CA1B push 0x00
        c.ecx = c.esp + 0x10u;  // 0069CA1D lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 0069CA21 push ecx
        Push(c, c.eax);  // 0069CA22 push eax
        W32(c.esp + 0x2Cu, 0x1u);  // 0069CA23 mov dword ptr [esp+0x2C], 0x01
        CallAt(c, R32(0x92220Cu), 0x0069CA31);  // 0069CA2B call [0x0092220C]
        c.esp = c.esp + 0x10u;  // 0069CA31 add esp, 0x10
        c.ecx = c.esp + 0x8u;  // 0069CA34 lea ecx, [esp+0x08]
        W32(c.esp + 0x1Cu, c.esi);  // 0069CA38 mov [esp+0x1C], esi
        CallAt(c, 0x0011D640, 0x0069CA41);  // 0069CA3C call 0x0011D640
        goto loc_0069C960;  // 0069CA41 jmp 0x0069C960
    }
    Push(c, 0x8168D0u);  // 0069CA46 push 0x8168D0
    CallAt(c, 0x005B45B0, 0x0069CA50);  // 0069CA4B call 0x005B45B0
    c.esp = c.esp + 0x4u;  // 0069CA50 add esp, 0x04
    Push(c, 0x8168B4u);  // 0069CA53 push 0x8168B4
    c.ecx = c.esp + 0x10u;  // 0069CA58 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0069CA61);  // 0069CA5C call 0x0011EB50
    c.edx = R32(0x921F94u);  // 0069CA61 mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x8A0u);  // 0069CA67 mov eax, [edx+0x8A0]
    Push(c, 0x0u);  // 0069CA6D push 0x00
    Push(c, 0x0u);  // 0069CA6F push 0x00
    c.ecx = c.esp + 0x14u;  // 0069CA71 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0069CA75 push ecx
    Push(c, c.eax);  // 0069CA76 push eax
    W32(c.esp + 0x2Cu, 0x0u);  // 0069CA77 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, R32(0x92220Cu), 0x0069CA85);  // 0069CA7F call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0069CA85 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 0069CA88 lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, c.esi);  // 0069CA8C mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x0069CA95);  // 0069CA90 call 0x0011D640
    goto loc_0069C960;  // 0069CA95 jmp 0x0069C960
}

// BroLvl_omaha_beach_WaitNotify_69E0C0 (0069E0C0): the texts script_origin, movedone; calls ScriptString_FromText, ScriptString_Release, ScrWait_NotifyName, BroLvl_omaheach_LocationalTraceSurface, Scr_Wait; the script interface's 0x922B20, 0x9222F0, 0x9224FC, 0x922794, 0x92250C, 0x922540; an SEH frame
void BroLvl_omaha_beach_WaitNotify_69E0C0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0069E0C0 push 0xFFFFFFFF
    Push(c, 0x35C43Cu);  // 0069E0C2 push 0x35C43C
    c.eax = R32(c.fs_base);  // 0069E0C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0069E0CD push eax
    W32(c.fs_base, c.esp);  // 0069E0CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x2Cu;  // 0069E0D5 sub esp, 0x2C
    c.eax = R32(c.esp + 0x58u);  // 0069E0D8 mov eax, [esp+0x58]
    LoadSS(c, 1, R32(c.esp + 0x54u));  // 0069E0DC movss xmm1, dword ptr [esp+0x54]
    c.eax = c.eax + 1u;  // 0069E0E2 inc eax
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0069E0E3 cvtsi2ss xmm0, eax
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0069E0E7 mulss xmm1, xmm0
    W32(c.esp, c.xmm[1].u[0]);  // 0069E0EB movss [esp], xmm1
    LoadSS(c, 1, R32(c.esp + 0x50u));  // 0069E0F0 movss xmm1, dword ptr [esp+0x50]
    Push(c, c.esi);  // 0069E0F6 push esi
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0069E0F7 mulss xmm1, xmm0
    W32(c.esp + 0x8u, c.xmm[1].u[0]);  // 0069E0FB movss [esp+0x08], xmm1
    LoadSS(c, 1, R32(c.esp + 0x50u));  // 0069E101 movss xmm1, dword ptr [esp+0x50]
    Push(c, c.edi);  // 0069E107 push edi
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0069E108 mulss xmm1, xmm0
    Push(c, 0x83AB88u);  // 0069E10C push 0x83AB88
    c.ecx = c.esp + 0x64u;  // 0069E111 lea ecx, [esp+0x64]
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 0069E115 movss [esp+0x14], xmm1
    CallAt(c, 0x0011EB50, 0x0069E120);  // 0069E11B call 0x0011EB50
    c.edi = R32(c.esp + 0x44u);  // 0069E120 mov edi, [esp+0x44]
    c.eax = c.esp + 0x28u;  // 0069E124 lea eax, [esp+0x28]
    Push(c, c.edi);  // 0069E128 push edi
    Push(c, c.eax);  // 0069E129 push eax
    W32(c.esp + 0x44u, 0x0u);  // 0069E12A mov dword ptr [esp+0x44], 0x00
    CallAt(c, R32(0x922B20u), 0x0069E138);  // 0069E132 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0069E138 mov ecx, [eax]
    W32(c.esp + 0x5Cu, c.ecx);  // 0069E13A mov [esp+0x5C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0069E13E mov edx, [eax+0x04]
    W32(c.esp + 0x60u, c.edx);  // 0069E141 mov [esp+0x60], edx
    c.eax = R32(c.eax + 0x8u);  // 0069E145 mov eax, [eax+0x08]
    Push(c, 0x0u);  // 0069E148 push 0x00
    c.ecx = c.esp + 0x60u;  // 0069E14A lea ecx, [esp+0x60]
    Push(c, c.ecx);  // 0069E14E push ecx
    c.edx = c.esp + 0x70u;  // 0069E14F lea edx, [esp+0x70]
    Push(c, c.edx);  // 0069E153 push edx
    W32(c.esp + 0x70u, c.eax);  // 0069E154 mov [esp+0x70], eax
    CallAt(c, R32(0x9222F0u), 0x0069E15E);  // 0069E158 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 0069E15E add esp, 0x14
    c.ecx = c.esp + 0x60u;  // 0069E161 lea ecx, [esp+0x60]
    c.esi = c.eax;  // 0069E165 mov esi, eax
    W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 0069E167 mov dword ptr [esp+0x3C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0069E174);  // 0069E16F call 0x0011D640
    Push(c, c.esi);  // 0069E174 push esi
    Push(c, c.edi);  // 0069E175 push edi
    CallAt(c, R32(0x9224FCu), 0x0069E17C);  // 0069E176 call [0x009224FC]
    LoadSS(c, 0, R32(c.esp + 0x58u));  // 0069E17C movss xmm0, dword ptr [esp+0x58]
    LoadSS(c, 1, R32(c.esp + 0x54u));  // 0069E182 movss xmm1, dword ptr [esp+0x54]
    LoadSS(c, 2, R32(c.esp + 0x18u));  // 0069E188 movss xmm2, dword ptr [esp+0x18]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x10u));  // 0069E18E addss xmm0, [esp+0x10]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x14u));  // 0069E194 addss xmm1, [esp+0x14]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0x50u));  // 0069E19A addss xmm2, [esp+0x50]
    Push(c, 0x0u);  // 0069E1A0 push 0x00
    Push(c, 0x0u);  // 0069E1A2 push 0x00
    Push(c, 0x3F000000u);  // 0069E1A4 push 0x3F000000
    c.eax = c.esp + 0x68u;  // 0069E1A9 lea eax, [esp+0x68]
    Push(c, c.eax);  // 0069E1AD push eax
    Push(c, c.esi);  // 0069E1AE push esi
    W32(c.esp + 0x70u, c.xmm[2].u[0]);  // 0069E1AF movss [esp+0x70], xmm2
    W32(c.esp + 0x74u, c.xmm[1].u[0]);  // 0069E1B5 movss [esp+0x74], xmm1
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 0069E1BB movss [esp+0x78], xmm0
    CallAt(c, R32(0x922794u), 0x0069E1C7);  // 0069E1C1 call [0x00922794]
    c.esp = c.esp + 0x1Cu;  // 0069E1C7 add esp, 0x1C
    Push(c, 0x83AC7Cu);  // 0069E1CA push 0x83AC7C
    Push(c, c.ecx);  // 0069E1CF push ecx
    c.eax = c.esp;  // 0069E1D0 mov eax, esp
    W32(c.esp + 0x68u, c.esp);  // 0069E1D2 mov [esp+0x68], esp
    W32(c.eax, c.esi);  // 0069E1D6 mov [eax], esi
    CallAt(c, 0x0011E750, 0x0069E1DD);  // 0069E1D8 call 0x0011E750
    c.ecx = c.esp + 0x50u;  // 0069E1DD lea ecx, [esp+0x50]
    Push(c, c.esi);  // 0069E1E1 push esi
    Push(c, c.ecx);  // 0069E1E2 push ecx
    CallAt(c, R32(0x922B20u), 0x0069E1E9);  // 0069E1E3 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0069E1E9 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 0069E1EB add esp, 0x04
    c.edx = c.esp;  // 0069E1EE mov edx, esp
    W32(c.edx, c.ecx);  // 0069E1F0 mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 0069E1F2 mov ecx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0069E1F5 mov eax, [eax+0x08]
    W32(c.edx + 0x4u, c.ecx);  // 0069E1F8 mov [edx+0x04], ecx
    c.ecx = c.esp + 0x28u;  // 0069E1FB lea ecx, [esp+0x28]
    W32(c.edx + 0x8u, c.eax);  // 0069E1FF mov [edx+0x08], eax
    Push(c, c.ecx);  // 0069E202 push ecx
    CallAt(c, 0x00699EE0, 0x0069E208);  // 0069E203 call 0x00699EE0
    Push(c, 0x0u);  // 0069E208 push 0x00
    Push(c, 0x0u);  // 0069E20A push 0x00
    Push(c, 0x3F000000u);  // 0069E20C push 0x3F000000
    c.edx = c.esp + 0x38u;  // 0069E211 lea edx, [esp+0x38]
    Push(c, c.edx);  // 0069E215 push edx
    Push(c, c.esi);  // 0069E216 push esi
    CallAt(c, R32(0x922794u), 0x0069E21D);  // 0069E217 call [0x00922794]
    c.esp = c.esp + 0x24u;  // 0069E21D add esp, 0x24
    Push(c, 0x83AC7Cu);  // 0069E220 push 0x83AC7C
    Push(c, c.ecx);  // 0069E225 push ecx
    c.eax = c.esp;  // 0069E226 mov eax, esp
    W32(c.esp + 0x68u, c.esp);  // 0069E228 mov [esp+0x68], esp
    W32(c.eax, c.esi);  // 0069E22C mov [eax], esi
    CallAt(c, 0x0011E750, 0x0069E233);  // 0069E22E call 0x0011E750
    Push(c, c.edi);  // 0069E233 push edi
    CallAt(c, R32(0x92250Cu), 0x0069E23A);  // 0069E234 call [0x0092250C]
    Push(c, 0x3DCCCCCDu);  // 0069E23A push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x0069E244);  // 0069E23F call 0x0011E4F0
    Push(c, c.esi);  // 0069E244 push esi
    CallAt(c, R32(0x922540u), 0x0069E24B);  // 0069E245 call [0x00922540]
    c.ecx = R32(c.esp + 0x48u);  // 0069E24B mov ecx, [esp+0x48]
    c.esp = c.esp + 0x14u;  // 0069E24F add esp, 0x14
    c.edi = Pop(c);  // 0069E252 pop edi
    W32(c.fs_base, c.ecx);  // 0069E253 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0069E25A pop esi
    c.esp = c.esp + 0x38u;  // 0069E25B add esp, 0x38
    return Ret(c);  // 0069E25E ret
}

// BroLvl_omaha_beach_RidgePanzerfaustLines_WaitTill_69FFB0 (0069FFB0): the texts Where the hell'd that come from!?, OMA_E05L02_SMI_WhereTheHe, Panzerfaust on the left!, OMA_E05L03_HAW_Panzerfaus, ridge, trigger, Germans! Right Flank!, SQD_SMI_ENE_08_GermansRig; calls ScrCall_SendGameMessageBoldCStr_KASSPASS, ScriptString_FromText, ScriptString_Release, Scr_WaitTill, ScrCall_SendGameMessageBoldCStr_LIBEATOR, ScrWait_NotifyName; the script interface's 0x92220C, 0x922928, 0x92216C, 0x9221C4; an SEH frame
void BroLvl_omaha_beach_RidgePanzerfaustLines_WaitTill_69FFB0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0069FFB0 push 0xFFFFFFFF
    Push(c, 0x35C638u);  // 0069FFB2 push 0x35C638
    c.eax = R32(c.fs_base);  // 0069FFB7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0069FFBD push eax
    W32(c.fs_base, c.esp);  // 0069FFBE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0069FFC5 sub esp, 0x08
    Push(c, c.esi);  // 0069FFC8 push esi
    Push(c, c.edi);  // 0069FFC9 push edi
    Push(c, 0x816D80u);  // 0069FFCA push 0x816D80
    CallAt(c, 0x0052CD50, 0x0069FFD4);  // 0069FFCF call 0x0052CD50
    c.esp = c.esp + 0x4u;  // 0069FFD4 add esp, 0x04
    Push(c, 0x816D64u);  // 0069FFD7 push 0x816D64
    c.ecx = c.esp + 0xCu;  // 0069FFDC lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0069FFE5);  // 0069FFE0 call 0x0011EB50
    c.eax = R32(0x921F94u);  // 0069FFE5 mov eax, [0x00921F94]
    c.eax = R32(c.eax + 0x968u);  // 0069FFEA mov eax, [eax+0x968]
    Push(c, 0x0u);  // 0069FFF0 push 0x00
    Push(c, 0x4DC7AA96u);  // 0069FFF2 push 0x4DC7AA96
    c.ecx = c.esp + 0x10u;  // 0069FFF7 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0069FFFB push ecx
    Push(c, c.eax);  // 0069FFFC push eax
    W32(c.esp + 0x28u, 0x0u);  // 0069FFFD mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x92220Cu), 0x006A000B);  // 006A0005 call [0x0092220C]
    c.edi = c.edi | 0xFFFFFFFFu;  // 006A000B or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 006A000E add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 006A0011 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, c.edi);  // 006A0015 mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x006A001E);  // 006A0019 call 0x0011D640
    c.edx = R32(0x921F94u);  // 006A001E mov edx, [0x00921F94]
    c.eax = 0x4DC7AA96u;  // 006A0024 mov eax, 0x4DC7AA96
    Push(c, c.eax);  // 006A0029 push eax
    Push(c, c.ecx);  // 006A002A push ecx
    c.ecx = R32(c.edx + 0x968u);  // 006A002B mov ecx, [edx+0x968]
    c.eax = c.esp;  // 006A0031 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 006A0033 mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 006A0037 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006A003E);  // 006A0039 call 0x0011E570
    Push(c, 0x816D48u);  // 006A003E push 0x816D48
    CallAt(c, 0x005B45B0, 0x006A0048);  // 006A0043 call 0x005B45B0
    c.esp = c.esp + 0xCu;  // 006A0048 add esp, 0x0C
    Push(c, 0x816D2Cu);  // 006A004B push 0x816D2C
    c.ecx = c.esp + 0xCu;  // 006A0050 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006A0059);  // 006A0054 call 0x0011EB50
    c.edx = R32(0x921F94u);  // 006A0059 mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x8A0u);  // 006A005F mov eax, [edx+0x8A0]
    Push(c, 0x0u);  // 006A0065 push 0x00
    Push(c, 0x4DC7AA96u);  // 006A0067 push 0x4DC7AA96
    c.ecx = c.esp + 0x10u;  // 006A006C lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006A0070 push ecx
    Push(c, c.eax);  // 006A0071 push eax
    W32(c.esp + 0x28u, 0x1u);  // 006A0072 mov dword ptr [esp+0x28], 0x01
    CallAt(c, R32(0x92220Cu), 0x006A0080);  // 006A007A call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006A0080 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 006A0083 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, c.edi);  // 006A0087 mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x006A0090);  // 006A008B call 0x0011D640
    c.eax = R32(0x921F94u);  // 006A0090 mov eax, [0x00921F94]
    if (c.eax != 0) {  // 006A0097 jz 0x006A009E
        c.eax = c.eax + 0x4u;  // 006A0099 add eax, 0x04
        goto loc_006A00A0;  // 006A009C jmp 0x006A00A0
    }
    c.eax = 0u;  // 006A009E xor eax, eax
loc_006A00A0:
    c.esi = R32(c.eax);  // 006A00A0 mov esi, [eax]
    Push(c, 0xCu);  // 006A00A2 push 0x0C
    CallAt(c, R32(0x922928u), 0x006A00AA);  // 006A00A4 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006A00AA add esp, 0x04
    if (c.eax != 0) {  // 006A00AF jz 0x006A00C3
        W32(c.eax, 0x7F5BA0u);  // 006A00B1 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6951E0u);  // 006A00B7 mov dword ptr [eax+0x04], 0x6951E0
        W32(c.eax + 0x8u, c.esi);  // 006A00BE mov [eax+0x08], esi
        goto loc_006A00C5;  // 006A00C1 jmp 0x006A00C5
    }
    c.eax = 0u;  // 006A00C3 xor eax, eax
loc_006A00C5:
    Push(c, 0x0u);  // 006A00C5 push 0x00
    Push(c, c.eax);  // 006A00C7 push eax
    Push(c, c.esi);  // 006A00C8 push esi
    Push(c, 0x0u);  // 006A00C9 push 0x00
    Push(c, 0x0u);  // 006A00CB push 0x00
    Push(c, 0x0u);  // 006A00CD push 0x00
    CallAt(c, R32(0x92216Cu), 0x006A00D5);  // 006A00CF call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006A00D5 add esp, 0x18
    Push(c, 0x816D24u);  // 006A00D8 push 0x816D24
    c.ecx = c.esp + 0xCu;  // 006A00DD lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006A00E6);  // 006A00E1 call 0x0011EB50
    Push(c, 0x0u);  // 006A00E6 push 0x00
    Push(c, 0x0u);  // 006A00E8 push 0x00
    Push(c, 0x0u);  // 006A00EA push 0x00
    c.edx = c.esp + 0x14u;  // 006A00EC lea edx, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 006A00F0 push 0xD786B4C
    Push(c, c.edx);  // 006A00F5 push edx
    W32(c.esp + 0x2Cu, 0x2u);  // 006A00F6 mov dword ptr [esp+0x2C], 0x02
    CallAt(c, R32(0x9221C4u), 0x006A0104);  // 006A00FE call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006A0104 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 006A0107 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 006A010B mov esi, eax
    W32(c.esp + 0x18u, c.edi);  // 006A010D mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x006A0116);  // 006A0111 call 0x0011D640
    Push(c, 0x83AA58u);  // 006A0116 push 0x83AA58
    Push(c, c.ecx);  // 006A011B push ecx
    c.eax = c.esp;  // 006A011C mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 006A011E mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 006A0122 mov [eax], esi
    CallAt(c, 0x0011E750, 0x006A0129);  // 006A0124 call 0x0011E750
    Push(c, 0x816D0Cu);  // 006A0129 push 0x816D0C
    CallAt(c, 0x0052CD50, 0x006A0133);  // 006A012E call 0x0052CD50
    c.esp = c.esp + 0xCu;  // 006A0133 add esp, 0x0C
    Push(c, 0x816CF0u);  // 006A0136 push 0x816CF0
    c.ecx = c.esp + 0x10u;  // 006A013B lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006A0144);  // 006A013F call 0x0011EB50
    c.eax = R32(0x921F94u);  // 006A0144 mov eax, [0x00921F94]
    c.eax = R32(c.eax + 0x968u);  // 006A0149 mov eax, [eax+0x968]
    Push(c, 0x0u);  // 006A014F push 0x00
    Push(c, 0x4DC7AA96u);  // 006A0151 push 0x4DC7AA96
    c.ecx = c.esp + 0x14u;  // 006A0156 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 006A015A push ecx
    Push(c, c.eax);  // 006A015B push eax
    W32(c.esp + 0x28u, 0x3u);  // 006A015C mov dword ptr [esp+0x28], 0x03
    CallAt(c, R32(0x92220Cu), 0x006A016A);  // 006A0164 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006A016A add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 006A016D lea ecx, [esp+0x0C]
    W32(c.esp + 0x18u, c.edi);  // 006A0171 mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x006A017A);  // 006A0175 call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 006A017A mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 006A017E pop edi
    W32(c.fs_base, c.ecx);  // 006A017F mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006A0186 pop esi
    c.esp = c.esp + 0x14u;  // 006A0187 add esp, 0x14
    return Ret(c);  // 006A018A ret
}

// BroLvl_omaha_beach_EndMortarGrenade_WaitLoop_6A11A9 (006A11A9): a piece of BroLvl_omaha_beach_EndMortarGrenade (+0x59); the texts grenade, end_mortar; calls ScriptString_FromText, Scr_GetArgStrings, ScriptString_Release, Scr_Wait, DynArray_Resize, Scr_HashName; the script interface's 0x922B20, 0x92226C, 0x9225D4, 0x922DF4, 0x922D14, 0x92268C, 0x9221A4; a loop; no return of its own (runs on or jumps on)
void BroLvl_omaha_beach_EndMortarGrenade_WaitLoop_6A11A9(X86Context& c) {
    double da = 0, db = 0;
    c.esp = c.esp;  // 006A11A9 lea esp, [esp]
loc_006A11B0:
    Push(c, 0x82B690u);  // 006A11B0 push 0x82B690
    c.ecx = c.esp + 0x6Cu;  // 006A11B5 lea ecx, [esp+0x6C]
    CallAt(c, 0x0011EB50, 0x006A11BE);  // 006A11B9 call 0x0011EB50
    Push(c, c.ebp);  // 006A11BE push ebp
    c.eax = c.esp + 0x20u;  // 006A11BF lea eax, [esp+0x20]
    Push(c, c.eax);  // 006A11C3 push eax
    c.eax = 0xA106E9BDu;  // 006A11C4 mov eax, 0xA106E9BD
    Push(c, c.eax);  // 006A11C9 push eax
    c.ecx = c.esp + 0x74u;  // 006A11CA lea ecx, [esp+0x74]
    Push(c, c.ecx);  // 006A11CE push ecx
    W8(c.esp + 0x70u, uint8_t(0x1u));  // 006A11CF mov byte ptr [esp+0x70], 0x01
    CallAt(c, 0x0011F5D0, 0x006A11D9);  // 006A11D4 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006A11D9 add esp, 0x10
    c.ecx = c.esp + 0x68u;  // 006A11DC lea ecx, [esp+0x68]
    W8(c.esp + 0x60u, uint8_t(0x0u));  // 006A11E0 mov byte ptr [esp+0x60], 0x00
    CallAt(c, 0x0011D640, 0x006A11EA);  // 006A11E5 call 0x0011D640
    c.eax = R32(c.esp + 0x24u);  // 006A11EA mov eax, [esp+0x24]
    if (c.eax == c.ebp) {  // 006A11F0 jnz 0x006A1201
        Push(c, 0x3F000000u);  // 006A11F2 push 0x3F000000
        CallAt(c, 0x0011E4F0, 0x006A11FC);  // 006A11F7 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 006A11FC add esp, 0x04
        goto loc_006A11B0;  // 006A11FF jmp 0x006A11B0
    }
    if (int32_t(c.eax) <= 0) goto loc_006A135D;  // 006A1203 jle 0x006A135D
    c.edx = R32(c.esp + 0x10u);  // 006A1209 mov edx, [esp+0x10]
    W32(c.esp + 0x14u, c.edx);  // 006A120D mov [esp+0x14], edx
loc_006A1211:
    c.eax = c.esp + 0x40u;  // 006A1211 lea eax, [esp+0x40]
    Push(c, c.ebx);  // 006A1215 push ebx
    Push(c, c.eax);  // 006A1216 push eax
    CallAt(c, R32(0x922B20u), 0x006A121D);  // 006A1217 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006A121D mov ecx, [eax]
    W32(c.esp + 0x30u, c.ecx);  // 006A121F mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x4u);  // 006A1223 mov edx, [eax+0x04]
    W32(c.esp + 0x34u, c.edx);  // 006A1226 mov [esp+0x34], edx
    c.eax = R32(c.eax + 0x8u);  // 006A122A mov eax, [eax+0x08]
    W32(c.esp + 0x38u, c.eax);  // 006A122D mov [esp+0x38], eax
    c.eax = R32(c.esp + 0x2Cu);  // 006A1231 mov eax, [esp+0x2C]
    c.esp = c.esp + 0x8u;  // 006A1235 add esp, 0x08
    if (c.ebp < c.eax) {  // 006A123A jnb 0x006A1245
        c.ecx = R32(c.esp + 0x1Cu);  // 006A123C mov ecx, [esp+0x1C]
        c.eax = c.ecx + c.ebp * 4;  // 006A1240 lea eax, [ecx+ebp*4]
        goto loc_006A125D;  // 006A1243 jmp 0x006A125D
    }
    c.eax = c.ebp + 0x1u;  // 006A1245 lea eax, [ebp+0x01]
    c.edx = c.eax + 0x3u;  // 006A1248 lea edx, [eax+0x03]
    Push(c, c.edx);  // 006A124B push edx
    Push(c, c.eax);  // 006A124C push eax
    c.ecx = c.esp + 0x24u;  // 006A124D lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x006A1256);  // 006A1251 call 0x00015A90
    c.eax = R32(c.esp + 0x1Cu);  // 006A1256 mov eax, [esp+0x1C]
    c.eax = c.eax + c.ebp * 4;  // 006A125A lea eax, [eax+ebp*4]
loc_006A125D:
    c.ecx = R32(c.eax);  // 006A125D mov ecx, [eax]
    Push(c, c.ecx);  // 006A125F push ecx
    c.edx = c.esp + 0x50u;  // 006A1260 lea edx, [esp+0x50]
    Push(c, c.edx);  // 006A1264 push edx
    CallAt(c, R32(0x922B20u), 0x006A126B);  // 006A1265 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006A126B mov ecx, [eax]
    W32(c.esp + 0x3Cu, c.ecx);  // 006A126D mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x4u);  // 006A1271 mov edx, [eax+0x04]
    W32(c.esp + 0x40u, c.edx);  // 006A1274 mov [esp+0x40], edx
    c.eax = R32(c.eax + 0x8u);  // 006A1278 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x30u;  // 006A127B lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 006A127F push ecx
    c.edx = c.esp + 0x40u;  // 006A1280 lea edx, [esp+0x40]
    Push(c, c.edx);  // 006A1284 push edx
    W32(c.esp + 0x4Cu, c.eax);  // 006A1285 mov [esp+0x4C], eax
    CallAt(c, R32(0x92226Cu), 0x006A128F);  // 006A1289 call [0x0092226C]
    x87_push(c, double(F(c.esp + 0x24u)));  // 006A128F fld [esp+0x24]
    c.esp = c.esp + 0x10u;  // 006A1293 add esp, 0x10
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 006A1296 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 006A1298 fstp st0
    if (da > db) {  // 006A129A jbe 0x006A12A3
        c.eax = 0x1u;  // 006A129C mov eax, 0x01
        goto loc_006A12A5;  // 006A12A1 jmp 0x006A12A5
    }
    c.eax = 0u;  // 006A12A3 xor eax, eax
loc_006A12A5:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 006A12A5 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 006A12B0 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 006A12B4 jnp 0x006A1350
        c.eax = R32(0x8CF300u);  // 006A12BA mov eax, [0x008CF300]
        Push(c, 0x3E4CCCCDu);  // 006A12BF push 0x3E4CCCCD
        Push(c, c.eax);  // 006A12C4 push eax
        Push(c, c.edi);  // 006A12C5 push edi
        CallAt(c, R32(0x9225D4u), 0x006A12CC);  // 006A12C6 call [0x009225D4]
        c.ecx = R32(0x8CF300u);  // 006A12CC mov ecx, [0x008CF300]
        Push(c, 0x3E4CCCCDu);  // 006A12D2 push 0x3E4CCCCD
        Push(c, c.ecx);  // 006A12D7 push ecx
        Push(c, c.esi);  // 006A12D8 push esi
        CallAt(c, R32(0x9225D4u), 0x006A12DF);  // 006A12D9 call [0x009225D4]
        Push(c, 0x43000000u);  // 006A12DF push 0x43000000
        Push(c, c.edi);  // 006A12E4 push edi
        CallAt(c, R32(0x922DF4u), 0x006A12EB);  // 006A12E5 call [0x00922DF4]
        Push(c, 0x43000000u);  // 006A12EB push 0x43000000
        Push(c, c.esi);  // 006A12F0 push esi
        CallAt(c, R32(0x922DF4u), 0x006A12F7);  // 006A12F1 call [0x00922DF4]
        Push(c, 0x0u);  // 006A12F7 push 0x00
        Push(c, c.edi);  // 006A12F9 push edi
        CallAt(c, R32(0x922D14u), 0x006A1300);  // 006A12FA call [0x00922D14]
        Push(c, 0x0u);  // 006A1300 push 0x00
        Push(c, c.esi);  // 006A1302 push esi
        CallAt(c, R32(0x922D14u), 0x006A1309);  // 006A1303 call [0x00922D14]
        c.edx = R32(0x921F94u);  // 006A1309 mov edx, [0x00921F94]
        c.eax = R32(c.edx + 0x7F8u);  // 006A130F mov eax, [edx+0x7F8]
        Push(c, c.eax);  // 006A1315 push eax
        Push(c, c.edi);  // 006A1316 push edi
        CallAt(c, R32(0x92268Cu), 0x006A131D);  // 006A1317 call [0x0092268C]
        c.ecx = R32(0x921F94u);  // 006A131D mov ecx, [0x00921F94]
        c.edx = R32(c.ecx + 0x7F8u);  // 006A1323 mov edx, [ecx+0x7F8]
        c.esp = c.esp + 0x40u;  // 006A1329 add esp, 0x40
        Push(c, c.edx);  // 006A132C push edx
        Push(c, c.esi);  // 006A132D push esi
        CallAt(c, R32(0x92268Cu), 0x006A1334);  // 006A132E call [0x0092268C]
        c.eax = c.esp + 0x20u;  // 006A1334 lea eax, [esp+0x20]
        Push(c, 0x815DB4u);  // 006A1338 push 0x815DB4
        Push(c, c.eax);  // 006A133D push eax
        CallAt(c, 0x0011D890, 0x006A1343);  // 006A133E call 0x0011D890
        c.ecx = R32(c.eax);  // 006A1343 mov ecx, [eax]
        Push(c, c.ecx);  // 006A1345 push ecx
        Push(c, c.ebx);  // 006A1346 push ebx
        CallAt(c, R32(0x9221A4u), 0x006A134D);  // 006A1347 call [0x009221A4]
        c.esp = c.esp + 0x18u;  // 006A134D add esp, 0x18
    }
    c.eax = R32(c.esp + 0x24u);  // 006A1350 mov eax, [esp+0x24]
    c.ebp = c.ebp + 1u;  // 006A1354 inc ebp
    if (int32_t(c.ebp) < int32_t(c.eax)) goto loc_006A1211;  // 006A1357 jl 0x006A1211
loc_006A135D:
    Push(c, 0x3F000000u);  // 006A135D push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x006A1367);  // 006A1362 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006A1367 add esp, 0x04
    c.ebp = 0u;  // 006A136A xor ebp, ebp
    goto loc_006A11B0;  // 006A136C jmp 0x006A11B0
}

// BroLvl_omaha_beach_Event9HedgerowGun_WaitLoop_6A40ED (006A40ED): a piece of BroLvl_omaha_beach_Event9HedgerowGun (+0x11D); the texts Hint: clear area so bomb can be planted, area_cleared; calls ScriptString_Release, DynArray_Resize, Scr_Wait, ScriptString_FromRep, ScriptString_SetText, Scr_HashName, Scr_Free; the script interface's 0x922210, 0x922530, 0x92214C, 0x9221A4; a loop
void BroLvl_omaha_beach_Event9HedgerowGun_WaitLoop_6A40ED(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    goto loc_006A40ED;
loc_006A40BF:
    c.ecx = c.esp + 0x14u;  // 006A40BF lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t(0x2u));  // 006A40C3 mov byte ptr [esp+0x30], 0x02
    CallAt(c, 0x0011D640, 0x006A40CD);  // 006A40C8 call 0x0011D640
    c.ecx = R32(c.esp + 0x24u);  // 006A40CD mov ecx, [esp+0x24]
    c.eax = 0u;  // 006A40D1 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 006A40D5 setnle al
    W32(c.esp + 0x10u, c.ebx);  // 006A40D8 mov [esp+0x10], ebx
    if (c.eax == c.ebx) goto loc_006A41D5;  // 006A40DE jz 0x006A41D5
    c.edi = 0u;  // 006A40E4 xor edi, edi
    c.esi = 0x1u;  // 006A40E6 mov esi, 0x01
    goto loc_006A40F0;  // 006A40EB jmp 0x006A40F0
loc_006A40ED:
    c.ecx = c.ecx;  // 006A40ED lea ecx, [ecx]
loc_006A40F0:
    c.ebp = c.esi - 0x1u;  // 006A40F0 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 006A40F5 jnb 0x006A4100
        c.ecx = R32(c.esp + 0x1Cu);  // 006A40F7 mov ecx, [esp+0x1C]
        c.eax = c.edi + c.ecx * 1;  // 006A40FB lea eax, [edi+ecx*1]
        goto loc_006A4114;  // 006A40FE jmp 0x006A4114
    }
    c.edx = c.esi + 0x3u;  // 006A4100 lea edx, [esi+0x03]
    Push(c, c.edx);  // 006A4103 push edx
    Push(c, c.esi);  // 006A4104 push esi
    c.ecx = c.esp + 0x24u;  // 006A4105 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x006A410E);  // 006A4109 call 0x00015A90
    c.eax = R32(c.esp + 0x1Cu);  // 006A410E mov eax, [esp+0x1C]
    c.eax = c.eax + c.edi;  // 006A4112 add eax, edi
loc_006A4114:
    c.eax = R32(c.eax);  // 006A4114 mov eax, [eax]
    Push(c, c.eax);  // 006A4116 push eax
    CallAt(c, R32(0x922210u), 0x006A411D);  // 006A4117 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 006A411D add esp, 0x04
    if (c.eax == 0) goto loc_006A4160;  // 006A4122 jz 0x006A4160
    if (c.ebp < R32(c.esp + 0x24u)) {  // 006A4128 jnb 0x006A4133
        c.ecx = R32(c.esp + 0x1Cu);  // 006A412A mov ecx, [esp+0x1C]
        c.eax = c.edi + c.ecx * 1;  // 006A412E lea eax, [edi+ecx*1]
        goto loc_006A4147;  // 006A4131 jmp 0x006A4147
    }
    c.edx = c.esi + 0x3u;  // 006A4133 lea edx, [esi+0x03]
    Push(c, c.edx);  // 006A4136 push edx
    Push(c, c.esi);  // 006A4137 push esi
    c.ecx = c.esp + 0x24u;  // 006A4138 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x006A4141);  // 006A413C call 0x00015A90
    c.eax = R32(c.esp + 0x1Cu);  // 006A4141 mov eax, [esp+0x1C]
    c.eax = c.eax + c.edi;  // 006A4145 add eax, edi
loc_006A4147:
    c.ecx = R32(c.esp + 0x18u);  // 006A4147 mov ecx, [esp+0x18]
    c.eax = R32(c.eax);  // 006A414B mov eax, [eax]
    Push(c, c.ecx);  // 006A414D push ecx
    Push(c, c.eax);  // 006A414E push eax
    CallAt(c, R32(0x922530u), 0x006A4155);  // 006A414F call [0x00922530]
    c.esp = c.esp + 0x8u;  // 006A4155 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_006A4160;  // 006A415A jz 0x006A4160
    W32(c.esp + 0x10u, R32(c.esp + 0x10u) + 1u);  // 006A415C inc [esp+0x10]
loc_006A4160:
    c.ecx = R32(c.esp + 0x24u);  // 006A4160 mov ecx, [esp+0x24]
    c.esi = c.esi + 1u;  // 006A4164 inc esi
    c.eax = 0u;  // 006A4165 xor eax, eax
    c.edi = c.edi + 0x4u;  // 006A4167 add edi, 0x04
    c.edx = c.esi - 0x1u;  // 006A416A lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 006A416F setl al
    if (c.eax != c.ebx) goto loc_006A40F0;  // 006A4174 jnz 0x006A40F0
    if (R32(c.esp + 0x10u) == c.ebx) goto loc_006A41D5;  // 006A417E jz 0x006A41D5
    Push(c, 0x3F800000u);  // 006A4180 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x006A418A);  // 006A4185 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006A418A add esp, 0x04
    Push(c, c.ebx);  // 006A418D push ebx
    c.ecx = c.esp + 0x18u;  // 006A418E lea ecx, [esp+0x18]
    CallAt(c, 0x0011D5D0, 0x006A4197);  // 006A4192 call 0x0011D5D0
    Push(c, 0x8171E0u);  // 006A4197 push 0x8171E0
    c.ecx = c.esp + 0x18u;  // 006A419C lea ecx, [esp+0x18]
    W8(c.esp + 0x34u, uint8_t(0x4u));  // 006A41A0 mov byte ptr [esp+0x34], 0x04
    CallAt(c, 0x0011DD20, 0x006A41AA);  // 006A41A5 call 0x0011DD20
    c.eax = R32(c.esp + 0x14u);  // 006A41AA mov eax, [esp+0x14]
    if (c.eax != c.ebx) {  // 006A41B0 jz 0x006A41C4
        c.eax = c.eax + 0x6u;  // 006A41B2 add eax, 0x06
        Push(c, c.eax);  // 006A41B5 push eax
        CallAt(c, R32(0x92214Cu), 0x006A41BC);  // 006A41B6 call [0x0092214C]
        c.esp = c.esp + 0x4u;  // 006A41BC add esp, 0x04
        goto loc_006A40BF;  // 006A41BF jmp 0x006A40BF
    }
    c.eax = 0u;  // 006A41C4 xor eax, eax
    Push(c, c.eax);  // 006A41C6 push eax
    CallAt(c, R32(0x92214Cu), 0x006A41CD);  // 006A41C7 call [0x0092214C]
    c.esp = c.esp + 0x4u;  // 006A41CD add esp, 0x04
    goto loc_006A40BF;  // 006A41D0 jmp 0x006A40BF
loc_006A41D5:
    c.eax = R32(0x921F94u);  // 006A41D5 mov eax, [0x00921F94]
    if (c.eax != c.ebx) {  // 006A41DC jz 0x006A41E3
        c.esi = c.eax + 0x4u;  // 006A41DE lea esi, [eax+0x04]
        goto loc_006A41E5;  // 006A41E1 jmp 0x006A41E5
    }
    c.esi = 0u;  // 006A41E3 xor esi, esi
loc_006A41E5:
    c.eax = c.esp + 0x18u;  // 006A41E5 lea eax, [esp+0x18]
    Push(c, 0x817180u);  // 006A41E9 push 0x817180
    Push(c, c.eax);  // 006A41EE push eax
    CallAt(c, 0x0011D890, 0x006A41F4);  // 006A41EF call 0x0011D890
    c.eax = R32(c.eax);  // 006A41F4 mov eax, [eax]
    c.ecx = R32(c.esi);  // 006A41F6 mov ecx, [esi]
    Push(c, c.eax);  // 006A41F8 push eax
    Push(c, c.ecx);  // 006A41F9 push ecx
    CallAt(c, R32(0x9221A4u), 0x006A4200);  // 006A41FA call [0x009221A4]
    c.eax = R32(c.esp + 0x2Cu);  // 006A4200 mov eax, [esp+0x2C]
    c.esp = c.esp + 0x10u;  // 006A4204 add esp, 0x10
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 006A4209 mov dword ptr [esp+0x30], 0xFFFFFFFF
    if (ua != ub) {  // 006A4211 jz 0x006A421C
        Push(c, c.eax);  // 006A4213 push eax
        CallAt(c, 0x002F5E10, 0x006A4219);  // 006A4214 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006A4219 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x28u);  // 006A421C mov ecx, [esp+0x28]
    c.edi = Pop(c);  // 006A4220 pop edi
    c.esi = Pop(c);  // 006A4221 pop esi
    c.ebp = Pop(c);  // 006A4222 pop ebp
    W32(c.fs_base, c.ecx);  // 006A4223 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006A422A pop ebx
    c.esp = c.esp + 0x24u;  // 006A422B add esp, 0x24
    return Ret(c);  // 006A422E ret
}

// BroLvl_omaha_beach_LciBeachedFallguys_WaitNotify_6A5A10 (006A5A10): a piece of BroLvl_omaha_beach_LciBeachedFallguys (+0xAD0); the texts gameplay_start, Give Player Binoculars, binoculars_seaspray, player_boat_done; calls ScrWait_NotifyName, ScriptString_FromText, Scr_StartThread_ent_str_PROLOGUE, ScriptString_Release; the script interface's 0x922298, 0x9227C4, 0x9227E0, 0x922928, 0x92216C; an SEH frame
void BroLvl_omaha_beach_LciBeachedFallguys_WaitNotify_6A5A10(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 006A5A10 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006A5A16 push 0xFFFFFFFF
    Push(c, 0x35CC76u);  // 006A5A18 push 0x35CC76
    Push(c, c.eax);  // 006A5A1D push eax
    c.eax = R32(0x921F94u);  // 006A5A1E mov eax, [0x00921F94]
    W32(c.fs_base, c.esp);  // 006A5A23 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 006A5A2A sub esp, 0x08
    ua = c.eax;
    Push(c, c.esi);  // 006A5A2F push esi
    if (ua != 0) {  // 006A5A30 jz 0x006A5A37
        c.ecx = c.eax + 0x4u;  // 006A5A32 lea ecx, [eax+0x04]
        goto loc_006A5A39;  // 006A5A35 jmp 0x006A5A39
    }
    c.ecx = 0u;  // 006A5A37 xor ecx, ecx
loc_006A5A39:
    Push(c, 0x81693Cu);  // 006A5A39 push 0x81693C
    Push(c, c.ecx);  // 006A5A3E push ecx
    c.ecx = R32(c.ecx);  // 006A5A3F mov ecx, [ecx]
    c.eax = c.esp;  // 006A5A41 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 006A5A43 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 006A5A47 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x006A5A4E);  // 006A5A49 call 0x0011E750
    Push(c, 0x469C4000u);  // 006A5A4E push 0x469C4000
    CallAt(c, R32(0x922298u), 0x006A5A59);  // 006A5A53 call [0x00922298]
    c.eax = R32(0x921F94u);  // 006A5A59 mov eax, [0x00921F94]
    c.esp = c.esp + 0xCu;  // 006A5A5E add esp, 0x0C
    if (c.eax != 0) {  // 006A5A63 jz 0x006A5A6A
        c.esi = c.eax + 0x4u;  // 006A5A65 lea esi, [eax+0x04]
        goto loc_006A5A6C;  // 006A5A68 jmp 0x006A5A6C
    }
    c.esi = 0u;  // 006A5A6A xor esi, esi
loc_006A5A6C:
    Push(c, 0x81737Cu);  // 006A5A6C push 0x81737C
    c.ecx = c.esp + 0x8u;  // 006A5A71 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x006A5A7A);  // 006A5A75 call 0x0011EB50
    c.edx = R32(c.esi);  // 006A5A7A mov edx, [esi]
    Push(c, c.eax);  // 006A5A7C push eax
    Push(c, c.ecx);  // 006A5A7D push ecx
    c.eax = c.esp;  // 006A5A7E mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 006A5A80 mov [esp+0x10], esp
    Push(c, 0x692420u);  // 006A5A84 push 0x692420
    Push(c, 0x0u);  // 006A5A89 push 0x00
    Push(c, 0x0u);  // 006A5A8B push 0x00
    Push(c, 0x0u);  // 006A5A8D push 0x00
    Push(c, 0x0u);  // 006A5A8F push 0x00
    W32(c.esp + 0x30u, 0x0u);  // 006A5A91 mov dword ptr [esp+0x30], 0x00
    W32(c.eax, c.edx);  // 006A5A99 mov [eax], edx
    CallAt(c, 0x0045A7C0, 0x006A5AA0);  // 006A5A9B call 0x0045A7C0
    c.esi = c.esi | 0xFFFFFFFFu;  // 006A5AA0 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x1Cu;  // 006A5AA3 add esp, 0x1C
    c.ecx = c.esp + 0x4u;  // 006A5AA6 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 006A5AAA mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x006A5AB3);  // 006A5AAE call 0x0011D640
    Push(c, 0x817368u);  // 006A5AB3 push 0x817368
    c.ecx = c.esp + 0x8u;  // 006A5AB8 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x006A5AC1);  // 006A5ABC call 0x0011EB50
    c.ecx = R32(0x921FA8u);  // 006A5AC1 mov ecx, [0x00921FA8]
    c.eax = c.esp + 0x4u;  // 006A5AC7 lea eax, [esp+0x04]
    Push(c, c.eax);  // 006A5ACB push eax
    Push(c, c.ecx);  // 006A5ACC push ecx
    W32(c.esp + 0x1Cu, 0x1u);  // 006A5ACD mov dword ptr [esp+0x1C], 0x01
    CallAt(c, R32(0x9227C4u), 0x006A5ADB);  // 006A5AD5 call [0x009227C4]
    c.esp = c.esp + 0x8u;  // 006A5ADB add esp, 0x08
    c.ecx = c.esp + 0x4u;  // 006A5ADE lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 006A5AE2 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x006A5AEB);  // 006A5AE6 call 0x0011D640
    Push(c, 0x817368u);  // 006A5AEB push 0x817368
    c.ecx = c.esp + 0x8u;  // 006A5AF0 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x006A5AF9);  // 006A5AF4 call 0x0011EB50
    c.eax = R32(0x921FA8u);  // 006A5AF9 mov eax, [0x00921FA8]
    c.edx = c.esp + 0x4u;  // 006A5AFE lea edx, [esp+0x04]
    Push(c, c.edx);  // 006A5B02 push edx
    Push(c, c.eax);  // 006A5B03 push eax
    W32(c.esp + 0x1Cu, 0x2u);  // 006A5B04 mov dword ptr [esp+0x1C], 0x02
    CallAt(c, R32(0x9227E0u), 0x006A5B12);  // 006A5B0C call [0x009227E0]
    c.esp = c.esp + 0x8u;  // 006A5B12 add esp, 0x08
    c.ecx = c.esp + 0x4u;  // 006A5B15 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 006A5B19 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x006A5B22);  // 006A5B1D call 0x0011D640
    c.eax = R32(0x921F94u);  // 006A5B22 mov eax, [0x00921F94]
    if (c.eax != 0) {  // 006A5B29 jz 0x006A5B30
        c.eax = c.eax + 0x4u;  // 006A5B2B add eax, 0x04
        goto loc_006A5B32;  // 006A5B2E jmp 0x006A5B32
    }
    c.eax = 0u;  // 006A5B30 xor eax, eax
loc_006A5B32:
    c.esi = R32(c.eax);  // 006A5B32 mov esi, [eax]
    Push(c, 0xCu);  // 006A5B34 push 0x0C
    CallAt(c, R32(0x922928u), 0x006A5B3C);  // 006A5B36 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006A5B3C add esp, 0x04
    if (c.eax != 0) {  // 006A5B41 jz 0x006A5B55
        W32(c.eax, 0x7F5BA0u);  // 006A5B43 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6965F0u);  // 006A5B49 mov dword ptr [eax+0x04], 0x6965F0
        W32(c.eax + 0x8u, c.esi);  // 006A5B50 mov [eax+0x08], esi
        goto loc_006A5B57;  // 006A5B53 jmp 0x006A5B57
    }
    c.eax = 0u;  // 006A5B55 xor eax, eax
loc_006A5B57:
    Push(c, 0x0u);  // 006A5B57 push 0x00
    Push(c, c.eax);  // 006A5B59 push eax
    Push(c, c.esi);  // 006A5B5A push esi
    Push(c, 0x0u);  // 006A5B5B push 0x00
    Push(c, 0x0u);  // 006A5B5D push 0x00
    Push(c, 0x0u);  // 006A5B5F push 0x00
    CallAt(c, R32(0x92216Cu), 0x006A5B67);  // 006A5B61 call [0x0092216C]
    c.eax = R32(0x921F94u);  // 006A5B67 mov eax, [0x00921F94]
    c.esp = c.esp + 0x18u;  // 006A5B6C add esp, 0x18
    if (c.eax != 0) {  // 006A5B71 jz 0x006A5B78
        c.eax = c.eax + 0x4u;  // 006A5B73 add eax, 0x04
        goto loc_006A5B7A;  // 006A5B76 jmp 0x006A5B7A
    }
    c.eax = 0u;  // 006A5B78 xor eax, eax
loc_006A5B7A:
    c.edx = R32(c.eax);  // 006A5B7A mov edx, [eax]
    Push(c, 0x815F04u);  // 006A5B7C push 0x815F04
    Push(c, c.ecx);  // 006A5B81 push ecx
    c.ecx = c.esp;  // 006A5B82 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 006A5B84 mov [esp+0x10], esp
    W32(c.ecx, c.edx);  // 006A5B88 mov [ecx], edx
    CallAt(c, 0x0011E750, 0x006A5B8F);  // 006A5B8A call 0x0011E750
    Push(c, 0xBF800000u);  // 006A5B8F push 0xBF800000
    CallAt(c, R32(0x922298u), 0x006A5B9A);  // 006A5B94 call [0x00922298]
    c.ecx = R32(c.esp + 0x18u);  // 006A5B9A mov ecx, [esp+0x18]
    c.esp = c.esp + 0xCu;  // 006A5B9E add esp, 0x0C
    W32(c.fs_base, c.ecx);  // 006A5BA1 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006A5BA8 pop esi
    c.esp = c.esp + 0x14u;  // 006A5BA9 add esp, 0x14
    return Ret(c);  // 006A5BAC ret
}

// BroLvl_omaha_beach_depot_BunkerGuyOneDeath_Wait_6AE720 (006AE720): the texts omaha_depot::BunkerGuyOneDeath, finished spawning, node_2nd_88_bunker_top_1; calls DynArray_Resize, Scr_HashName, Scr_Wait, ScrWait_NotifyName, ScriptString_FromText, BroLvl_omaheach_Call; the script interface's 0x9221C0, 0x92222C, 0x922520, 0x9221BC; an SEH frame
void BroLvl_omaha_beach_depot_BunkerGuyOneDeath_Wait_6AE720(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 006AE720 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006AE726 push 0xFFFFFFFF
    Push(c, 0x35D74Au);  // 006AE728 push 0x35D74A
    Push(c, c.eax);  // 006AE72D push eax
    W32(c.fs_base, c.esp);  // 006AE72E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 006AE735 sub esp, 0x08
    Push(c, c.esi);  // 006AE738 push esi
    c.esi = R32(0x921F94u);  // 006AE739 mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0xA00u);  // 006AE73F mov eax, [esi+0xA00]
    c.esi = c.esi + 0x9F8u;  // 006AE745 add esi, 0x9F8
    ua = c.eax;
    Push(c, c.edi);  // 006AE74D push edi
    if (int32_t(ua) == 0) {  // 006AE74E jnbe 0x006AE75B
        Push(c, 0x4u);  // 006AE750 push 0x04
        Push(c, 0x1u);  // 006AE752 push 0x01
        c.ecx = c.esi;  // 006AE754 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006AE75B);  // 006AE756 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 006AE75B mov esi, [esi]
    c.eax = c.esp + 0x8u;  // 006AE75D lea eax, [esp+0x08]
    Push(c, 0x817C08u);  // 006AE761 push 0x817C08
    Push(c, c.eax);  // 006AE766 push eax
    CallAt(c, 0x0011D890, 0x006AE76C);  // 006AE767 call 0x0011D890
    c.eax = R32(c.eax);  // 006AE76C mov eax, [eax]
    c.ecx = R32(c.esi);  // 006AE76E mov ecx, [esi]
    Push(c, c.eax);  // 006AE770 push eax
    Push(c, 0x6730AE8u);  // 006AE771 push 0x6730AE8
    Push(c, c.ecx);  // 006AE776 push ecx
    CallAt(c, R32(0x9221C0u), 0x006AE77D);  // 006AE777 call [0x009221C0]
    Push(c, 0x4u);  // 006AE77D push 0x04
    CallAt(c, R32(0x92222Cu), 0x006AE785);  // 006AE77F call [0x0092222C]
    c.esp = c.esp + 0x14u;  // 006AE785 add esp, 0x14
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 006AE788 cvtsi2ss xmm0, eax
    W32(c.esp, c.xmm[0].u[0]);  // 006AE78C movss [esp], xmm0
    CallAt(c, 0x0011E4F0, 0x006AE796);  // 006AE791 call 0x0011E4F0
    c.esi = R32(0x921F94u);  // 006AE796 mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0xA68u);  // 006AE79C mov eax, [esi+0xA68]
    c.esi = c.esi + 0xA60u;  // 006AE7A2 add esi, 0xA60
    c.esp = c.esp + 0x4u;  // 006AE7A8 add esp, 0x04
    if (int32_t(c.eax) == 0) {  // 006AE7AD jnbe 0x006AE7BA
        Push(c, 0x4u);  // 006AE7AF push 0x04
        Push(c, 0x1u);  // 006AE7B1 push 0x01
        c.ecx = c.esi;  // 006AE7B3 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006AE7BA);  // 006AE7B5 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 006AE7BA mov esi, [esi]
    c.eax = R32(c.esi);  // 006AE7BC mov eax, [esi]
    Push(c, 0x0u);  // 006AE7BE push 0x00
    Push(c, c.eax);  // 006AE7C0 push eax
    CallAt(c, R32(0x922520u), 0x006AE7C7);  // 006AE7C1 call [0x00922520]
    c.esi = R32(0x921F94u);  // 006AE7C7 mov esi, [0x00921F94]
    c.esi = c.esi + 0x9F8u;  // 006AE7CD add esi, 0x9F8
    c.edi = c.eax;  // 006AE7D3 mov edi, eax
    c.eax = R32(c.esi + 0x8u);  // 006AE7D5 mov eax, [esi+0x08]
    c.esp = c.esp + 0x8u;  // 006AE7D8 add esp, 0x08
    if (int32_t(c.eax) == 0) {  // 006AE7DD jnbe 0x006AE7EA
        Push(c, 0x4u);  // 006AE7DF push 0x04
        Push(c, 0x1u);  // 006AE7E1 push 0x01
        c.ecx = c.esi;  // 006AE7E3 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006AE7EA);  // 006AE7E5 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 006AE7EA mov esi, [esi]
    W32(c.esi, c.edi);  // 006AE7EC mov [esi], edi
    c.esi = R32(0x921F94u);  // 006AE7EE mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0xA00u);  // 006AE7F4 mov eax, [esi+0xA00]
    c.esi = c.esi + 0x9F8u;  // 006AE7FA add esi, 0x9F8
    if (int32_t(c.eax) == 0) {  // 006AE802 jnbe 0x006AE80F
        Push(c, 0x4u);  // 006AE804 push 0x04
        Push(c, 0x1u);  // 006AE806 push 0x01
        c.ecx = c.esi;  // 006AE808 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006AE80F);  // 006AE80A call 0x00015A90
    }
    c.esi = R32(c.esi);  // 006AE80F mov esi, [esi]
    Push(c, 0x7F6000u);  // 006AE811 push 0x7F6000
    Push(c, c.ecx);  // 006AE816 push ecx
    c.ecx = R32(c.esi);  // 006AE817 mov ecx, [esi]
    c.eax = c.esp;  // 006AE819 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 006AE81B mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 006AE81F mov [eax], ecx
    CallAt(c, 0x0011E750, 0x006AE826);  // 006AE821 call 0x0011E750
    c.esi = R32(0x921F94u);  // 006AE826 mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0xA00u);  // 006AE82C mov eax, [esi+0xA00]
    c.esi = c.esi + 0x9F8u;  // 006AE832 add esi, 0x9F8
    c.esp = c.esp + 0x8u;  // 006AE838 add esp, 0x08
    if (int32_t(c.eax) == 0) {  // 006AE83D jnbe 0x006AE84A
        Push(c, 0x4u);  // 006AE83F push 0x04
        Push(c, 0x1u);  // 006AE841 push 0x01
        c.ecx = c.esi;  // 006AE843 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006AE84A);  // 006AE845 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 006AE84A mov esi, [esi]
    c.edx = c.esp + 0xCu;  // 006AE84C lea edx, [esp+0x0C]
    Push(c, 0x817C08u);  // 006AE850 push 0x817C08
    Push(c, c.edx);  // 006AE855 push edx
    CallAt(c, 0x0011D890, 0x006AE85B);  // 006AE856 call 0x0011D890
    c.eax = R32(c.eax);  // 006AE85B mov eax, [eax]
    c.ecx = R32(c.esi);  // 006AE85D mov ecx, [esi]
    Push(c, c.eax);  // 006AE85F push eax
    Push(c, 0x6730AE8u);  // 006AE860 push 0x6730AE8
    Push(c, c.ecx);  // 006AE865 push ecx
    CallAt(c, R32(0x9221BCu), 0x006AE86C);  // 006AE866 call [0x009221BC]
    c.esp = c.esp + 0x10u;  // 006AE86C add esp, 0x10
    c.ecx = c.esp;  // 006AE86F mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 006AE871 mov [esp+0x0C], esp
    Push(c, 0x817BECu);  // 006AE875 push 0x817BEC
    CallAt(c, 0x0011EB50, 0x006AE87F);  // 006AE87A call 0x0011EB50
    c.esi = R32(0x921F94u);  // 006AE87F mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0xA00u);  // 006AE885 mov eax, [esi+0xA00]
    c.esi = c.esi + 0x9F8u;  // 006AE88B add esi, 0x9F8
    ua = c.eax;
    W32(c.esp + 0x1Cu, 0x0u);  // 006AE893 mov dword ptr [esp+0x1C], 0x00
    if (int32_t(ua) == 0) {  // 006AE89B jnbe 0x006AE8A8
        Push(c, 0x4u);  // 006AE89D push 0x04
        Push(c, 0x1u);  // 006AE89F push 0x01
        c.ecx = c.esi;  // 006AE8A1 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006AE8A8);  // 006AE8A3 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 006AE8A8 mov esi, [esi]
    Push(c, c.ecx);  // 006AE8AA push ecx
    c.ecx = R32(c.esi);  // 006AE8AB mov ecx, [esi]
    c.eax = c.esp;  // 006AE8AD mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 006AE8AF mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 006AE8B3 mov [eax], ecx
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 006AE8B5 mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0069C070, 0x006AE8C2);  // 006AE8BD call 0x0069C070
    c.ecx = R32(c.esp + 0x18u);  // 006AE8C2 mov ecx, [esp+0x18]
    c.esp = c.esp + 0x8u;  // 006AE8C6 add esp, 0x08
    c.edi = Pop(c);  // 006AE8C9 pop edi
    W32(c.fs_base, c.ecx);  // 006AE8CA mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006AE8D1 pop esi
    c.esp = c.esp + 0x14u;  // 006AE8D2 add esp, 0x14
    return Ret(c);  // 006AE8D5 ret
}

// BroLvl_omaha_beach_depot_GuyDeathEjecter_Wait_6C2610 (006C2610): the texts omaha_depot::GuyDeathEjecter, restart flak guys, finished spawning, ejecter; calls Scr_HashName, DynArray_Resize4_PROLOGUE, Scr_Wait, DynArray_Resize, ScrWait_NotifyName, ScriptString_FromText, Scr_StartThread_ent_ent_str_PROLOGUE, ScriptString_Release; the script interface's 0x9221C0, 0x92250C, 0x922230, 0x922B88, 0x922520; an SEH frame
void BroLvl_omaha_beach_depot_GuyDeathEjecter_Wait_6C2610(X86Context& c) {
    c.eax = R32(c.fs_base);  // 006C2610 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006C2616 push 0xFFFFFFFF
    Push(c, 0x35E8CBu);  // 006C2618 push 0x35E8CB
    Push(c, c.eax);  // 006C261D push eax
    W32(c.fs_base, c.esp);  // 006C261E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 006C2625 sub esp, 0x0C
    Push(c, c.esi);  // 006C2628 push esi
    c.eax = c.esp + 0x4u;  // 006C2629 lea eax, [esp+0x04]
    Push(c, 0x818BE4u);  // 006C262D push 0x818BE4
    Push(c, c.eax);  // 006C2632 push eax
    CallAt(c, 0x0011D890, 0x006C2638);  // 006C2633 call 0x0011D890
    c.eax = R32(c.eax);  // 006C2638 mov eax, [eax]
    c.esi = R32(c.esp + 0x28u);  // 006C263A mov esi, [esp+0x28]
    Push(c, c.eax);  // 006C263E push eax
    Push(c, 0x6730AE8u);  // 006C263F push 0x6730AE8
    Push(c, c.esi);  // 006C2644 push esi
    CallAt(c, R32(0x9221C0u), 0x006C264B);  // 006C2645 call [0x009221C0]
    Push(c, c.esi);  // 006C264B push esi
    CallAt(c, R32(0x92250Cu), 0x006C2652);  // 006C264C call [0x0092250C]
    c.esi = R32(0x921F94u);  // 006C2652 mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0xA9Cu);  // 006C2658 mov eax, [esi+0xA9C]
    c.esi = c.esi + 0xA94u;  // 006C265E add esi, 0xA94
    c.esp = c.esp + 0x18u;  // 006C2664 add esp, 0x18
    if (c.eax <= 0x1u) {  // 006C266A jnbe 0x006C2677
        Push(c, 0x5u);  // 006C266C push 0x05
        Push(c, 0x2u);  // 006C266E push 0x02
        c.ecx = c.esi;  // 006C2670 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x006C2677);  // 006C2672 call 0x0045CAD0
    }
    c.eax = R32(c.esi);  // 006C2677 mov eax, [esi]
    c.eax = c.eax + 0x4u;  // 006C2679 add eax, 0x04
    Push(c, 0x40400000u);  // 006C267C push 0x40400000
    W32(c.eax, 0x0u);  // 006C2681 mov dword ptr [eax], 0x00
    CallAt(c, R32(0x922230u), 0x006C268D);  // 006C2687 call [0x00922230]
    FstpF(c, c.esp);  // 006C268D fstp [esp]
    CallAt(c, 0x0011E4F0, 0x006C2695);  // 006C2690 call 0x0011E4F0
    c.esi = R32(0x921F94u);  // 006C2695 mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0x9D4u);  // 006C269B mov eax, [esi+0x9D4]
    c.esi = c.esi + 0x9CCu;  // 006C26A1 add esi, 0x9CC
    c.esp = c.esp + 0x4u;  // 006C26A7 add esp, 0x04
    if (c.eax <= 0x1u) {  // 006C26AD jnbe 0x006C26BA
        Push(c, 0x5u);  // 006C26AF push 0x05
        Push(c, 0x2u);  // 006C26B1 push 0x02
        c.ecx = c.esi;  // 006C26B3 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006C26BA);  // 006C26B5 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 006C26BA mov eax, [esi]
    c.ecx = R32(c.eax + 0x4u);  // 006C26BC mov ecx, [eax+0x04]
    c.eax = c.eax + 0x4u;  // 006C26BF add eax, 0x04
    Push(c, c.ecx);  // 006C26C2 push ecx
    CallAt(c, R32(0x922B88u), 0x006C26C9);  // 006C26C3 call [0x00922B88]
    c.edx = 0u;  // 006C26C9 xor edx, edx
    c.esp = c.esp + 0x4u;  // 006C26CB add esp, 0x04
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(0x5Du)) ? 1u : 0u);  // 006C26D1 setl dl
    c.eax = c.edx;  // 006C26D4 mov eax, edx
    if (c.eax == 0) goto loc_006C2702;  // 006C26D8 jz 0x006C2702
    c.eax = R32(0x921F94u);  // 006C26DA mov eax, [0x00921F94]
    if (c.eax != 0) {  // 006C26E1 jz 0x006C26E8
        c.eax = c.eax + 0x4u;  // 006C26E3 add eax, 0x04
        goto loc_006C26EA;  // 006C26E6 jmp 0x006C26EA
    }
    c.eax = 0u;  // 006C26E8 xor eax, eax
loc_006C26EA:
    c.eax = R32(c.eax);  // 006C26EA mov eax, [eax]
    Push(c, 0x818A80u);  // 006C26EC push 0x818A80
    Push(c, c.ecx);  // 006C26F1 push ecx
    c.ecx = c.esp;  // 006C26F2 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 006C26F4 mov [esp+0x0C], esp
    W32(c.ecx, c.eax);  // 006C26F8 mov [ecx], eax
    CallAt(c, 0x0011E750, 0x006C26FF);  // 006C26FA call 0x0011E750
    c.esp = c.esp + 0x8u;  // 006C26FF add esp, 0x08
loc_006C2702:
    c.esi = R32(0x921F94u);  // 006C2702 mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0x9D4u);  // 006C2708 mov eax, [esi+0x9D4]
    c.esi = c.esi + 0x9CCu;  // 006C270E add esi, 0x9CC
    if (c.eax <= 0x1u) {  // 006C2717 jnbe 0x006C2724
        Push(c, 0x5u);  // 006C2719 push 0x05
        Push(c, 0x2u);  // 006C271B push 0x02
        c.ecx = c.esi;  // 006C271D mov ecx, esi
        CallAt(c, 0x00015A90, 0x006C2724);  // 006C271F call 0x00015A90
    }
    c.eax = R32(c.esi);  // 006C2724 mov eax, [esi]
    c.eax = c.eax + 0x4u;  // 006C2726 add eax, 0x04
    c.eax = R32(c.eax);  // 006C2729 mov eax, [eax]
    Push(c, 0x0u);  // 006C272B push 0x00
    Push(c, c.eax);  // 006C272D push eax
    CallAt(c, R32(0x922520u), 0x006C2734);  // 006C272E call [0x00922520]
    c.esp = c.esp + 0x8u;  // 006C2734 add esp, 0x08
    Push(c, 0x7F6000u);  // 006C2737 push 0x7F6000
    Push(c, c.ecx);  // 006C273C push ecx
    c.ecx = c.esp;  // 006C273D mov ecx, esp
    W32(c.esp + 0xCu, c.eax);  // 006C273F mov [esp+0x0C], eax
    W32(c.esp + 0x14u, c.esp);  // 006C2743 mov [esp+0x14], esp
    W32(c.ecx, c.eax);  // 006C2747 mov [ecx], eax
    CallAt(c, 0x0011E750, 0x006C274E);  // 006C2749 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 006C274E add esp, 0x08
    Push(c, 0x7FF390u);  // 006C2751 push 0x7FF390
    c.ecx = c.esp + 0xCu;  // 006C2756 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006C275F);  // 006C275A call 0x0011EB50
    c.edx = R32(0x921F94u);  // 006C275F mov edx, [0x00921F94]
    Push(c, c.eax);  // 006C2765 push eax
    c.ecx = c.esp + 0x8u;  // 006C2766 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 006C276A push ecx
    Push(c, c.ecx);  // 006C276B push ecx
    c.ecx = R32(c.edx + 0x9B0u);  // 006C276C mov ecx, [edx+0x9B0]
    c.eax = c.esp;  // 006C2772 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 006C2774 mov [esp+0x18], esp
    Push(c, 0x6C2090u);  // 006C2778 push 0x6C2090
    Push(c, 0x0u);  // 006C277D push 0x00
    Push(c, 0x0u);  // 006C277F push 0x00
    Push(c, 0x0u);  // 006C2781 push 0x00
    Push(c, 0x0u);  // 006C2783 push 0x00
    W32(c.esp + 0x38u, 0x0u);  // 006C2785 mov dword ptr [esp+0x38], 0x00
    W32(c.eax, c.ecx);  // 006C278D mov [eax], ecx
    CallAt(c, 0x0045B3B0, 0x006C2794);  // 006C278F call 0x0045B3B0
    c.esp = c.esp + 0x20u;  // 006C2794 add esp, 0x20
    c.ecx = c.esp + 0x8u;  // 006C2797 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 006C279B mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006C27A8);  // 006C27A3 call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 006C27A8 mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 006C27AC mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006C27B3 pop esi
    c.esp = c.esp + 0x18u;  // 006C27B4 add esp, 0x18
    return Ret(c);  // 006C27B7 ret
}

// BroLvl_omaha_beach_SkipToBeach_WaitNotifyLoop_6CDFF0 (006CDFF0): a piece of BroLvl_omaha_beach_SkipToBeach (+0x390); the texts objective_complete_2, barricade_bombs; calls ScrWait_NotifyName, ScriptString_FromText, Scr_GetArgStrings, ScriptString_Release, DynArray_Resize, Scr_Free; the script interface's 0x922928, 0x92216C, 0x922568; a loop; an SEH frame
void BroLvl_omaha_beach_SkipToBeach_WaitNotifyLoop_6CDFF0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 006CDFF0 mov eax, fs:[0x00000000]
    c.ecx = R32(0x921F94u);  // 006CDFF6 mov ecx, [0x00921F94]
    Push(c, 0xFFFFFFFFu);  // 006CDFFC push 0xFFFFFFFF
    Push(c, 0x35F188u);  // 006CDFFE push 0x35F188
    Push(c, c.eax);  // 006CE003 push eax
    W32(c.fs_base, c.esp);  // 006CE004 mov fs:[0x00000000], esp
    c.eax = R32(c.ecx + 0x844u);  // 006CE00B mov eax, [ecx+0x844]
    c.esp = c.esp - 0x14u;  // 006CE011 sub esp, 0x14
    c.edx = 0u;  // 006CE014 xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) > int32_t(0x4u)) ? 1u : 0u);  // 006CE019 setnle dl
    Push(c, c.ebx);  // 006CE01C push ebx
    c.ebx = 0u;  // 006CE01D xor ebx, ebx
    Push(c, c.esi);  // 006CE01F push esi
    c.eax = c.edx;  // 006CE020 mov eax, edx
    if (c.eax != c.ebx) goto loc_006CE17F;  // 006CE024 jnz 0x006CE17F
    Push(c, 0x815D20u);  // 006CE02A push 0x815D20
    Push(c, c.ecx);  // 006CE02F push ecx
    c.ecx = R32(c.ecx + 0x4u);  // 006CE030 mov ecx, [ecx+0x04]
    c.eax = c.esp;  // 006CE033 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 006CE035 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 006CE039 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x006CE040);  // 006CE03B call 0x0011E750
    c.eax = R32(0x921F94u);  // 006CE040 mov eax, [0x00921F94]
    c.esp = c.esp + 0x8u;  // 006CE045 add esp, 0x08
    if (c.eax != c.ebx) {  // 006CE04A jz 0x006CE051
        c.eax = c.eax + 0x4u;  // 006CE04C add eax, 0x04
        goto loc_006CE053;  // 006CE04F jmp 0x006CE053
    }
    c.eax = 0u;  // 006CE051 xor eax, eax
loc_006CE053:
    c.esi = R32(c.eax);  // 006CE053 mov esi, [eax]
    Push(c, 0xCu);  // 006CE055 push 0x0C
    CallAt(c, R32(0x922928u), 0x006CE05D);  // 006CE057 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006CE05D add esp, 0x04
    if (c.eax != c.ebx) {  // 006CE062 jz 0x006CE076
        W32(c.eax, 0x7F5BA0u);  // 006CE064 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x69FFB0u);  // 006CE06A mov dword ptr [eax+0x04], 0x69FFB0
        W32(c.eax + 0x8u, c.esi);  // 006CE071 mov [eax+0x08], esi
        goto loc_006CE078;  // 006CE074 jmp 0x006CE078
    }
    c.eax = 0u;  // 006CE076 xor eax, eax
loc_006CE078:
    Push(c, c.ebx);  // 006CE078 push ebx
    Push(c, c.eax);  // 006CE079 push eax
    Push(c, c.esi);  // 006CE07A push esi
    Push(c, c.ebx);  // 006CE07B push ebx
    Push(c, c.ebx);  // 006CE07C push ebx
    Push(c, c.ebx);  // 006CE07D push ebx
    CallAt(c, R32(0x92216Cu), 0x006CE084);  // 006CE07E call [0x0092216C]
    c.eax = R32(0x921F94u);  // 006CE084 mov eax, [0x00921F94]
    c.esp = c.esp + 0x18u;  // 006CE089 add esp, 0x18
    if (c.eax != c.ebx) {  // 006CE08E jz 0x006CE095
        c.eax = c.eax + 0x4u;  // 006CE090 add eax, 0x04
        goto loc_006CE097;  // 006CE093 jmp 0x006CE097
    }
    c.eax = 0u;  // 006CE095 xor eax, eax
loc_006CE097:
    c.esi = R32(c.eax);  // 006CE097 mov esi, [eax]
    Push(c, 0xCu);  // 006CE099 push 0x0C
    CallAt(c, R32(0x922928u), 0x006CE0A1);  // 006CE09B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006CE0A1 add esp, 0x04
    if (c.eax != c.ebx) {  // 006CE0A6 jz 0x006CE0BA
        W32(c.eax, 0x7F5BA0u);  // 006CE0A8 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6CC9E0u);  // 006CE0AE mov dword ptr [eax+0x04], 0x6CC9E0
        W32(c.eax + 0x8u, c.esi);  // 006CE0B5 mov [eax+0x08], esi
        goto loc_006CE0BC;  // 006CE0B8 jmp 0x006CE0BC
    }
    c.eax = 0u;  // 006CE0BA xor eax, eax
loc_006CE0BC:
    Push(c, c.ebx);  // 006CE0BC push ebx
    Push(c, c.eax);  // 006CE0BD push eax
    Push(c, c.esi);  // 006CE0BE push esi
    Push(c, c.ebx);  // 006CE0BF push ebx
    Push(c, c.ebx);  // 006CE0C0 push ebx
    Push(c, c.ebx);  // 006CE0C1 push ebx
    CallAt(c, R32(0x92216Cu), 0x006CE0C8);  // 006CE0C2 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006CE0C8 add esp, 0x18
    W32(c.esp + 0x10u, c.ebx);  // 006CE0CB mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 006CE0CF mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.ebx);  // 006CE0D3 mov [esp+0x18], ebx
    Push(c, 0x818030u);  // 006CE0D7 push 0x818030
    c.ecx = c.esp + 0xCu;  // 006CE0DC lea ecx, [esp+0x0C]
    W32(c.esp + 0x28u, c.ebx);  // 006CE0E0 mov [esp+0x28], ebx
    CallAt(c, 0x0011EB50, 0x006CE0E9);  // 006CE0E4 call 0x0011EB50
    Push(c, c.ebx);  // 006CE0E9 push ebx
    c.edx = c.esp + 0x14u;  // 006CE0EA lea edx, [esp+0x14]
    Push(c, c.edx);  // 006CE0EE push edx
    c.eax = 0x2D36ED4Eu;  // 006CE0EF mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 006CE0F4 push eax
    c.eax = c.esp + 0x14u;  // 006CE0F5 lea eax, [esp+0x14]
    Push(c, c.eax);  // 006CE0F9 push eax
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 006CE0FA mov byte ptr [esp+0x34], 0x01
    CallAt(c, 0x0011F5D0, 0x006CE104);  // 006CE0FF call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006CE104 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 006CE107 lea ecx, [esp+0x08]
    W8(c.esp + 0x24u, uint8_t((c.ebx & 0xFF)));  // 006CE10B mov byte ptr [esp+0x24], bl
    CallAt(c, 0x0011D640, 0x006CE114);  // 006CE10F call 0x0011D640
    c.ecx = R32(c.esp + 0x18u);  // 006CE114 mov ecx, [esp+0x18]
    c.eax = 0u;  // 006CE118 xor eax, eax
    c.esi = 0u;  // 006CE11A xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 006CE11E setnle al
    if (c.eax == c.ebx) goto loc_006CE166;  // 006CE123 jz 0x006CE166
loc_006CE125:
    if (c.esi < c.ecx) {  // 006CE127 jnb 0x006CE132
        c.ecx = R32(c.esp + 0x10u);  // 006CE129 mov ecx, [esp+0x10]
        c.eax = c.ecx + c.esi * 4;  // 006CE12D lea eax, [ecx+esi*4]
        goto loc_006CE14A;  // 006CE130 jmp 0x006CE14A
    }
    c.eax = c.esi + 0x1u;  // 006CE132 lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 006CE135 lea edx, [eax+0x03]
    Push(c, c.edx);  // 006CE138 push edx
    Push(c, c.eax);  // 006CE139 push eax
    c.ecx = c.esp + 0x18u;  // 006CE13A lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x006CE143);  // 006CE13E call 0x00015A90
    c.eax = R32(c.esp + 0x10u);  // 006CE143 mov eax, [esp+0x10]
    c.eax = c.eax + c.esi * 4;  // 006CE147 lea eax, [eax+esi*4]
loc_006CE14A:
    c.eax = R32(c.eax);  // 006CE14A mov eax, [eax]
    Push(c, c.eax);  // 006CE14C push eax
    CallAt(c, R32(0x922568u), 0x006CE153);  // 006CE14D call [0x00922568]
    c.ecx = R32(c.esp + 0x1Cu);  // 006CE153 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 006CE157 add esp, 0x04
    c.esi = c.esi + 1u;  // 006CE15A inc esi
    c.eax = 0u;  // 006CE15B xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 006CE15F setl al
    if (c.eax != c.ebx) goto loc_006CE125;  // 006CE164 jnz 0x006CE125
loc_006CE166:
    c.eax = R32(c.esp + 0x10u);  // 006CE166 mov eax, [esp+0x10]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 006CE16C mov dword ptr [esp+0x24], 0xFFFFFFFF
    if (ua == ub) goto loc_006CE17F;  // 006CE174 jz 0x006CE17F
    Push(c, c.eax);  // 006CE176 push eax
    CallAt(c, 0x002F5E10, 0x006CE17C);  // 006CE177 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 006CE17C add esp, 0x04
loc_006CE17F:
    c.ecx = R32(c.esp + 0x1Cu);  // 006CE17F mov ecx, [esp+0x1C]
    c.esi = Pop(c);  // 006CE183 pop esi
    W32(c.fs_base, c.ecx);  // 006CE184 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006CE18B pop ebx
    c.esp = c.esp + 0x20u;  // 006CE18C add esp, 0x20
    return Ret(c);  // 006CE18F ret
}

// BroLvl_omaha_beach_InitLevelSettings_WaitTill_6CFC50 (006CFC50): the texts 20000, r_zfar, r_znear, artillery_dirt, omaha_land, omaha_water, Bg_omaha_LCI; calls ScriptString_SetText, ScriptString_FromText, ScriptString_Release, Scr_WaitTill; the script interface's 0x9222E4, 0x922A08, 0x922A10, 0x922A14, 0x922A18, 0x922A1C, 0x922A20, 0x92231C, 0x922318, 0x922308, 0x922928, 0x92216C; an SEH frame
void BroLvl_omaha_beach_InitLevelSettings_WaitTill_6CFC50(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006CFC50 push 0xFFFFFFFF
    Push(c, 0x35F346u);  // 006CFC52 push 0x35F346
    c.eax = R32(c.fs_base);  // 006CFC57 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006CFC5D push eax
    W32(c.fs_base, c.esp);  // 006CFC5E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006CFC65 push ecx
    Push(c, c.esi);  // 006CFC66 push esi
    Push(c, 0x8199F0u);  // 006CFC67 push 0x8199F0
    Push(c, 0x83C34Cu);  // 006CFC6C push 0x83C34C
    CallAt(c, R32(0x9222E4u), 0x006CFC77);  // 006CFC71 call [0x009222E4]
    Push(c, 0x839724u);  // 006CFC77 push 0x839724
    Push(c, 0x83C35Cu);  // 006CFC7C push 0x83C35C
    CallAt(c, R32(0x9222E4u), 0x006CFC87);  // 006CFC81 call [0x009222E4]
    Push(c, 0x4652F000u);  // 006CFC87 push 0x4652F000
    Push(c, 0x447A0000u);  // 006CFC8C push 0x447A0000
    CallAt(c, R32(0x922A08u), 0x006CFC97);  // 006CFC91 call [0x00922A08]
    Push(c, 0x3EF8D4FEu);  // 006CFC97 push 0x3EF8D4FE
    Push(c, 0x3F028F5Cu);  // 006CFC9C push 0x3F028F5C
    Push(c, 0x3F039581u);  // 006CFCA1 push 0x3F039581
    CallAt(c, R32(0x922A10u), 0x006CFCAC);  // 006CFCA6 call [0x00922A10]
    Push(c, 0x3F266666u);  // 006CFCAC push 0x3F266666
    CallAt(c, R32(0x922A14u), 0x006CFCB7);  // 006CFCB1 call [0x00922A14]
    Push(c, 0x3F800000u);  // 006CFCB7 push 0x3F800000
    CallAt(c, R32(0x922A18u), 0x006CFCC2);  // 006CFCBC call [0x00922A18]
    Push(c, 0x3F933333u);  // 006CFCC2 push 0x3F933333
    CallAt(c, R32(0x922A1Cu), 0x006CFCCD);  // 006CFCC7 call [0x00922A1C]
    Push(c, 0x6u);  // 006CFCCD push 0x06
    CallAt(c, R32(0x922A20u), 0x006CFCD5);  // 006CFCCF call [0x00922A20]
    c.ecx = R32(0x921F94u);  // 006CFCD5 mov ecx, [0x00921F94]
    c.esp = c.esp + 0x34u;  // 006CFCDB add esp, 0x34
    Push(c, 0x7F7C7Cu);  // 006CFCDE push 0x7F7C7C
    c.ecx = c.ecx + 0x6E8u;  // 006CFCE3 add ecx, 0x6E8
    CallAt(c, 0x0011DD20, 0x006CFCEE);  // 006CFCE9 call 0x0011DD20
    Push(c, 0x8175B8u);  // 006CFCEE push 0x8175B8
    c.ecx = c.esp + 0x8u;  // 006CFCF3 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x006CFCFC);  // 006CFCF7 call 0x0011EB50
    c.eax = c.esp + 0x4u;  // 006CFCFC lea eax, [esp+0x04]
    Push(c, c.eax);  // 006CFD00 push eax
    W32(c.esp + 0x14u, 0x0u);  // 006CFD01 mov dword ptr [esp+0x14], 0x00
    CallAt(c, R32(0x92231Cu), 0x006CFD0F);  // 006CFD09 call [0x0092231C]
    c.esi = c.esi | 0xFFFFFFFFu;  // 006CFD0F or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x4u;  // 006CFD12 add esp, 0x04
    c.ecx = c.esp + 0x4u;  // 006CFD15 lea ecx, [esp+0x04]
    W32(c.esp + 0x10u, c.esi);  // 006CFD19 mov [esp+0x10], esi
    CallAt(c, 0x0011D640, 0x006CFD22);  // 006CFD1D call 0x0011D640
    c.eax = R32(0x921F94u);  // 006CFD22 mov eax, [0x00921F94]
    if (c.eax != 0) {  // 006CFD29 jz 0x006CFD30
        c.ecx = c.eax + 0x4u;  // 006CFD2B lea ecx, [eax+0x04]
        goto loc_006CFD32;  // 006CFD2E jmp 0x006CFD32
    }
    c.ecx = 0u;  // 006CFD30 xor ecx, ecx
loc_006CFD32:
    c.eax = 0x64C42077u;  // 006CFD32 mov eax, 0x64C42077
    Push(c, c.eax);  // 006CFD37 push eax
    Push(c, c.ecx);  // 006CFD38 push ecx
    c.ecx = R32(c.ecx);  // 006CFD39 mov ecx, [ecx]
    c.eax = c.esp;  // 006CFD3B mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 006CFD3D mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 006CFD41 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006CFD48);  // 006CFD43 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006CFD48 add esp, 0x08
    Push(c, 0x8175C4u);  // 006CFD4B push 0x8175C4
    c.ecx = c.esp + 0x8u;  // 006CFD50 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x006CFD59);  // 006CFD54 call 0x0011EB50
    c.edx = c.esp + 0x4u;  // 006CFD59 lea edx, [esp+0x04]
    Push(c, c.edx);  // 006CFD5D push edx
    W32(c.esp + 0x14u, 0x1u);  // 006CFD5E mov dword ptr [esp+0x14], 0x01
    CallAt(c, R32(0x922318u), 0x006CFD6C);  // 006CFD66 call [0x00922318]
    c.esp = c.esp + 0x4u;  // 006CFD6C add esp, 0x04
    c.ecx = c.esp + 0x4u;  // 006CFD6F lea ecx, [esp+0x04]
    W32(c.esp + 0x10u, c.esi);  // 006CFD73 mov [esp+0x10], esi
    CallAt(c, 0x0011D640, 0x006CFD7C);  // 006CFD77 call 0x0011D640
    c.eax = R32(0x921F94u);  // 006CFD7C mov eax, [0x00921F94]
    if (c.eax != 0) {  // 006CFD83 jz 0x006CFD8A
        c.ecx = c.eax + 0x4u;  // 006CFD85 lea ecx, [eax+0x04]
        goto loc_006CFD8C;  // 006CFD88 jmp 0x006CFD8C
    }
    c.ecx = 0u;  // 006CFD8A xor ecx, ecx
loc_006CFD8C:
    c.eax = 0x1ECF9D8Bu;  // 006CFD8C mov eax, 0x1ECF9D8B
    Push(c, c.eax);  // 006CFD91 push eax
    Push(c, c.ecx);  // 006CFD92 push ecx
    c.ecx = R32(c.ecx);  // 006CFD93 mov ecx, [ecx]
    c.eax = c.esp;  // 006CFD95 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 006CFD97 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 006CFD9B mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006CFDA2);  // 006CFD9D call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006CFDA2 add esp, 0x08
    Push(c, 0x8199E0u);  // 006CFDA5 push 0x8199E0
    c.ecx = c.esp + 0x8u;  // 006CFDAA lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x006CFDB3);  // 006CFDAE call 0x0011EB50
    c.edx = c.esp + 0x4u;  // 006CFDB3 lea edx, [esp+0x04]
    Push(c, c.edx);  // 006CFDB7 push edx
    W32(c.esp + 0x14u, 0x2u);  // 006CFDB8 mov dword ptr [esp+0x14], 0x02
    CallAt(c, R32(0x922308u), 0x006CFDC6);  // 006CFDC0 call [0x00922308]
    c.esp = c.esp + 0x4u;  // 006CFDC6 add esp, 0x04
    c.ecx = c.esp + 0x4u;  // 006CFDC9 lea ecx, [esp+0x04]
    W32(c.esp + 0x10u, c.esi);  // 006CFDCD mov [esp+0x10], esi
    CallAt(c, 0x0011D640, 0x006CFDD6);  // 006CFDD1 call 0x0011D640
    c.eax = R32(0x921F94u);  // 006CFDD6 mov eax, [0x00921F94]
    if (c.eax != 0) {  // 006CFDDD jz 0x006CFDE4
        c.eax = c.eax + 0x4u;  // 006CFDDF add eax, 0x04
        goto loc_006CFDE6;  // 006CFDE2 jmp 0x006CFDE6
    }
    c.eax = 0u;  // 006CFDE4 xor eax, eax
loc_006CFDE6:
    c.esi = R32(c.eax);  // 006CFDE6 mov esi, [eax]
    Push(c, 0xCu);  // 006CFDE8 push 0x0C
    CallAt(c, R32(0x922928u), 0x006CFDF0);  // 006CFDEA call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006CFDF0 add esp, 0x04
    if (c.eax != 0) {  // 006CFDF5 jz 0x006CFE09
        W32(c.eax, 0x7F5BA0u);  // 006CFDF7 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6CF950u);  // 006CFDFD mov dword ptr [eax+0x04], 0x6CF950
        W32(c.eax + 0x8u, c.esi);  // 006CFE04 mov [eax+0x08], esi
        goto loc_006CFE0B;  // 006CFE07 jmp 0x006CFE0B
    }
    c.eax = 0u;  // 006CFE09 xor eax, eax
loc_006CFE0B:
    Push(c, 0x0u);  // 006CFE0B push 0x00
    Push(c, c.eax);  // 006CFE0D push eax
    Push(c, c.esi);  // 006CFE0E push esi
    Push(c, 0x0u);  // 006CFE0F push 0x00
    Push(c, 0x0u);  // 006CFE11 push 0x00
    Push(c, 0x0u);  // 006CFE13 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006CFE1B);  // 006CFE15 call [0x0092216C]
    c.ecx = R32(c.esp + 0x20u);  // 006CFE1B mov ecx, [esp+0x20]
    c.esp = c.esp + 0x18u;  // 006CFE1F add esp, 0x18
    W32(c.fs_base, c.ecx);  // 006CFE22 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006CFE29 pop esi
    c.esp = c.esp + 0x10u;  // 006CFE2A add esp, 0x10
    return Ret(c);  // 006CFE2D ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00695EE0) { decomp::BroLvl_omaha_beach_RaftMortars_WaitTill_695EE0(ctx); }
DECOMP_FUNC(0069A8E0) { decomp::BroLvl_omaha_beach_OpenMortarDoor1_WaitNotify_69A8E0(ctx); }
DECOMP_FUNC(0069BDF0) { decomp::BroLvl_omaha_beach_Event12ChurchGun_WaitNotify_69BDF0(ctx); }
DECOMP_FUNC(0069C409) { decomp::BroLvl_omaha_beach_GrenadeGuy88Plume_WaitLoop_69C409(ctx); }
DECOMP_FUNC(0069C8D0) { decomp::BroLvl_omaha_beach_WaitNotifyLoop_69C8D0(ctx); }
DECOMP_FUNC(0069E0C0) { decomp::BroLvl_omaha_beach_WaitNotify_69E0C0(ctx); }
DECOMP_FUNC(0069FFB0) { decomp::BroLvl_omaha_beach_RidgePanzerfaustLines_WaitTill_69FFB0(ctx); }
DECOMP_FUNC(006A11A9) { decomp::BroLvl_omaha_beach_EndMortarGrenade_WaitLoop_6A11A9(ctx); }
DECOMP_FUNC(006A40ED) { decomp::BroLvl_omaha_beach_Event9HedgerowGun_WaitLoop_6A40ED(ctx); }
DECOMP_FUNC(006A5A10) { decomp::BroLvl_omaha_beach_LciBeachedFallguys_WaitNotify_6A5A10(ctx); }
DECOMP_FUNC(006AE720) { decomp::BroLvl_omaha_beach_depot_BunkerGuyOneDeath_Wait_6AE720(ctx); }
DECOMP_FUNC(006C2610) { decomp::BroLvl_omaha_beach_depot_GuyDeathEjecter_Wait_6C2610(ctx); }
DECOMP_FUNC(006CDFF0) { decomp::BroLvl_omaha_beach_SkipToBeach_WaitNotifyLoop_6CDFF0(ctx); }
DECOMP_FUNC(006CFC50) { decomp::BroLvl_omaha_beach_InitLevelSettings_WaitTill_6CFC50(ctx); }
