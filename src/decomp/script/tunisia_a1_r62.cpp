// script / TUNISIA mission section, agent 1 round 62: tunisia level script functions (one per code shape; the functions of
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

// BroLvl_tunisia_PlayerIsHereName (004B3D70): (out, ent) out = "playerishere_" followed by the entity's name; the texts playerishere_; calls ScrHandle_GetString2AE0, ScriptString_Release, ScriptString_FromText, ScriptString_Concat, ScriptString_Copy; an SEH frame
void BroLvl_tunisia_PlayerIsHereName(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004B3D70 push 0xFFFFFFFF
    Push(c, 0x343441u);  // 004B3D72 push 0x343441
    c.eax = R32(c.fs_base);  // 004B3D77 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004B3D7D push eax
    W32(c.fs_base, c.esp);  // 004B3D7E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 004B3D85 sub esp, 0x14
    Push(c, c.esi);  // 004B3D88 push esi
    c.eax = c.esp + 0xCu;  // 004B3D89 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 004B3D8D push eax
    c.ecx = c.esp + 0x30u;  // 004B3D8E lea ecx, [esp+0x30]
    W32(c.esp + 0x18u, 0x0u);  // 004B3D92 mov dword ptr [esp+0x18], 0x00
    CallAt(c, 0x00119B70, 0x004B3D9F);  // 004B3D9A call 0x00119B70
    c.ecx = c.esp + 0xCu;  // 004B3D9F lea ecx, [esp+0x0C]
    CallAt(c, 0x0011D640, 0x004B3DA8);  // 004B3DA3 call 0x0011D640
    Push(c, 0x7FCEB8u);  // 004B3DA8 push 0x7FCEB8
    c.ecx = c.esp + 0x8u;  // 004B3DAD lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x004B3DB6);  // 004B3DB1 call 0x0011EB50
    c.ecx = c.esp + 0x10u;  // 004B3DB6 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004B3DBA push ecx
    c.ecx = c.esp + 0x30u;  // 004B3DBB lea ecx, [esp+0x30]
    W32(c.esp + 0x24u, 0x1u);  // 004B3DBF mov dword ptr [esp+0x24], 0x01
    CallAt(c, 0x00119B70, 0x004B3DCC);  // 004B3DC7 call 0x00119B70
    Push(c, c.eax);  // 004B3DCC push eax
    c.edx = c.esp + 0x8u;  // 004B3DCD lea edx, [esp+0x08]
    Push(c, c.edx);  // 004B3DD1 push edx
    c.eax = c.esp + 0x10u;  // 004B3DD2 lea eax, [esp+0x10]
    Push(c, c.eax);  // 004B3DD6 push eax
    W8(c.esp + 0x2Cu, uint8_t(0x2u));  // 004B3DD7 mov byte ptr [esp+0x2C], 0x02
    CallAt(c, 0x0011E340, 0x004B3DE1);  // 004B3DDC call 0x0011E340
    c.esp = c.esp + 0xCu;  // 004B3DE1 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 004B3DE4 lea ecx, [esp+0x10]
    W8(c.esp + 0x20u, uint8_t(0x5u));  // 004B3DE8 mov byte ptr [esp+0x20], 0x05
    CallAt(c, 0x0011D640, 0x004B3DF2);  // 004B3DED call 0x0011D640
    c.ecx = c.esp + 0x4u;  // 004B3DF2 lea ecx, [esp+0x04]
    W8(c.esp + 0x20u, uint8_t(0x4u));  // 004B3DF6 mov byte ptr [esp+0x20], 0x04
    CallAt(c, 0x0011D640, 0x004B3E00);  // 004B3DFB call 0x0011D640
    c.esi = R32(c.esp + 0x28u);  // 004B3E00 mov esi, [esp+0x28]
    c.ecx = c.esp + 0x8u;  // 004B3E04 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 004B3E08 push ecx
    c.ecx = c.esi;  // 004B3E09 mov ecx, esi
    CallAt(c, 0x0011D5E0, 0x004B3E10);  // 004B3E0B call 0x0011D5E0
    c.ecx = c.esp + 0x8u;  // 004B3E10 lea ecx, [esp+0x08]
    W32(c.esp + 0x14u, 0x1u);  // 004B3E14 mov dword ptr [esp+0x14], 0x01
    W8(c.esp + 0x20u, uint8_t(0x0u));  // 004B3E1C mov byte ptr [esp+0x20], 0x00
    CallAt(c, 0x0011D640, 0x004B3E26);  // 004B3E21 call 0x0011D640
    c.ecx = R32(c.esp + 0x18u);  // 004B3E26 mov ecx, [esp+0x18]
    c.eax = c.esi;  // 004B3E2A mov eax, esi
    c.esi = Pop(c);  // 004B3E2C pop esi
    W32(c.fs_base, c.ecx);  // 004B3E2D mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x20u;  // 004B3E34 add esp, 0x20
    return Ret(c);  // 004B3E37 ret
}

// BroLvl_tunisia_SetGoalDefault70C2E5BB (004B3E80): 0x922B90 on the entity with its field 0x70C2E5BB; calls ScrField_Default_70C2E5BB; the script interface's 0x922B90
void BroLvl_tunisia_SetGoalDefault70C2E5BB(X86Context& c) {
    Push(c, c.esi);  // 004B3E80 push esi
    c.esi = R32(c.esp + 0x8u);  // 004B3E81 mov esi, [esp+0x08]
    Push(c, c.esi);  // 004B3E85 push esi
    CallAt(c, R32(0x922B90u), 0x004B3E8C);  // 004B3E86 call [0x00922B90]
    c.esp = c.esp + 0x4u;  // 004B3E8C add esp, 0x04
    if (int32_t(c.eax) > 0) {  // 004B3E91 jle 0x004B3EA6
        Push(c, c.ecx);  // 004B3E93 push ecx
        c.eax = c.esp;  // 004B3E94 mov eax, esp
        W32(c.eax, c.esi);  // 004B3E96 mov [eax], esi
        CallAt(c, 0x0012B360, 0x004B3E9D);  // 004B3E98 call 0x0012B360
        c.esp = c.esp + 0x4u;  // 004B3E9D add esp, 0x04
        W32(c.eax, 0x1u);  // 004B3EA0 mov dword ptr [eax], 0x01
    }
    c.esi = Pop(c);  // 004B3EA6 pop esi
    return Ret(c);  // 004B3EA7 ret
}

// BroLvl_tunisia_InitSkiptoCheckpoint (004B4420): the texts skipto, checkpoint; calls ScriptString_FromText, ScrValue_GetString22D8, ScriptString_Equals, ScriptString_Release, ScriptString_Assign, ScriptString_Copy; the script interface's 0x922324; an SEH frame
void BroLvl_tunisia_InitSkiptoCheckpoint(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 004B4420 push 0xFFFFFFFF
    Push(c, 0x34351Cu);  // 004B4422 push 0x34351C
    c.eax = R32(c.fs_base);  // 004B4427 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004B442D push eax
    W32(c.fs_base, c.esp);  // 004B442E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 004B4435 sub esp, 0x14
    Push(c, c.ebx);  // 004B4438 push ebx
    Push(c, c.esi);  // 004B4439 push esi
    Push(c, 0x82DFEBu);  // 004B443A push 0x82DFEB
    c.ecx = c.esp + 0x14u;  // 004B443F lea ecx, [esp+0x14]
    W32(c.esp + 0x10u, 0x0u);  // 004B4443 mov dword ptr [esp+0x10], 0x00
    CallAt(c, 0x0011EB50, 0x004B4450);  // 004B444B call 0x0011EB50
    c.eax = c.esp + 0x18u;  // 004B4450 lea eax, [esp+0x18]
    Push(c, 0x7F4CCCu);  // 004B4454 push 0x7F4CCC
    c.esi = 0x1u;  // 004B4459 mov esi, 0x01
    Push(c, c.eax);  // 004B445E push eax
    W32(c.esp + 0x2Cu, c.esi);  // 004B445F mov [esp+0x2C], esi
    CallAt(c, 0x0011A6B0, 0x004B4468);  // 004B4463 call 0x0011A6B0
    Push(c, 0x82DFEBu);  // 004B4468 push 0x82DFEB
    c.ebx = c.esi;  // 004B446D mov ebx, esi
    Push(c, c.eax);  // 004B446F push eax
    W8(c.esp + 0x34u, uint8_t(0x2u));  // 004B4470 mov byte ptr [esp+0x34], 0x02
    W32(c.esp + 0x1Cu, c.ebx);  // 004B4475 mov [esp+0x1C], ebx
    CallAt(c, 0x0011D7C0, 0x004B447E);  // 004B4479 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 004B447E add esp, 0x10
    if ((c.eax & 0xFF) == 0) {  // 004B4483 jnz 0x004B44B8
        c.ecx = c.esp + 0x14u;  // 004B4485 lea ecx, [esp+0x14]
        Push(c, 0x7F4CCCu);  // 004B4489 push 0x7F4CCC
        Push(c, c.ecx);  // 004B448E push ecx
        CallAt(c, 0x0011A6B0, 0x004B4494);  // 004B448F call 0x0011A6B0
        c.ebx = 0x3u;  // 004B4494 mov ebx, 0x03
        Push(c, 0x82E098u);  // 004B4499 push 0x82E098
        Push(c, c.eax);  // 004B449E push eax
        W32(c.esp + 0x34u, c.ebx);  // 004B449F mov [esp+0x34], ebx
        W32(c.esp + 0x1Cu, c.ebx);  // 004B44A3 mov [esp+0x1C], ebx
        CallAt(c, 0x0011D7C0, 0x004B44AC);  // 004B44A7 call 0x0011D7C0
        c.esp = c.esp + 0x10u;  // 004B44AC add esp, 0x10
        ua = (c.eax & 0xFF);
        W8(c.esp + 0xBu, uint8_t(0x1u));  // 004B44B1 mov byte ptr [esp+0x0B], 0x01
        if (ua == 0) goto loc_004B44BD;  // 004B44B6 jz 0x004B44BD
    }
    W8(c.esp + 0xBu, uint8_t(0x0u));  // 004B44B8 mov byte ptr [esp+0x0B], 0x00
loc_004B44BD:
    ua = (c.ebx & 0xFF); ub = 0x2u;
    W32(c.esp + 0x24u, 0x2u);  // 004B44C0 mov dword ptr [esp+0x24], 0x02
    if ((ua & ub) != 0) {  // 004B44C8 jz 0x004B44DA
        c.ebx = c.ebx & 0xFFFFFFFDu;  // 004B44CA and ebx, 0xFFFFFFFD
        c.ecx = c.esp + 0x14u;  // 004B44CD lea ecx, [esp+0x14]
        W32(c.esp + 0xCu, c.ebx);  // 004B44D1 mov [esp+0x0C], ebx
        CallAt(c, 0x0011D640, 0x004B44DA);  // 004B44D5 call 0x0011D640
    }
    ua = (c.ebx & 0xFF); ub = 0x1u;
    W32(c.esp + 0x24u, c.esi);  // 004B44DD mov [esp+0x24], esi
    if ((ua & ub) != 0) {  // 004B44E1 jz 0x004B44F3
        c.ebx = c.ebx & 0xFFFFFFFEu;  // 004B44E3 and ebx, 0xFFFFFFFE
        c.ecx = c.esp + 0x18u;  // 004B44E6 lea ecx, [esp+0x18]
        W32(c.esp + 0xCu, c.ebx);  // 004B44EA mov [esp+0x0C], ebx
        CallAt(c, 0x0011D640, 0x004B44F3);  // 004B44EE call 0x0011D640
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xBu)));  // 004B44F3 mov al, byte ptr [esp+0x0B]
    if ((c.eax & 0xFF) != 0) {  // 004B44F9 jz 0x004B452A
        c.edx = c.esp + 0x18u;  // 004B44FB lea edx, [esp+0x18]
        Push(c, 0x7F4CCCu);  // 004B44FF push 0x7F4CCC
        Push(c, c.edx);  // 004B4504 push edx
        CallAt(c, 0x0011A6B0, 0x004B450A);  // 004B4505 call 0x0011A6B0
        c.esp = c.esp + 0x8u;  // 004B450A add esp, 0x08
        Push(c, c.eax);  // 004B450D push eax
        c.ecx = c.esp + 0x14u;  // 004B450E lea ecx, [esp+0x14]
        W8(c.esp + 0x28u, uint8_t(0x4u));  // 004B4512 mov byte ptr [esp+0x28], 0x04
        CallAt(c, 0x0011D600, 0x004B451C);  // 004B4517 call 0x0011D600
        c.ecx = c.esp + 0x18u;  // 004B451C lea ecx, [esp+0x18]
        W8(c.esp + 0x24u, uint8_t(0x1u));  // 004B4520 mov byte ptr [esp+0x24], 0x01
        CallAt(c, 0x0011D640, 0x004B452A);  // 004B4525 call 0x0011D640
    }
    c.eax = c.esp + 0x14u;  // 004B452A lea eax, [esp+0x14]
    Push(c, 0x8353B8u);  // 004B452E push 0x8353B8
    Push(c, c.eax);  // 004B4533 push eax
    CallAt(c, 0x0011A6B0, 0x004B4539);  // 004B4534 call 0x0011A6B0
    Push(c, 0x82DFEBu);  // 004B4539 push 0x82DFEB
    c.ebx = c.ebx | 0x4u;  // 004B453E or ebx, 0x04
    Push(c, c.eax);  // 004B4541 push eax
    W8(c.esp + 0x34u, uint8_t(0x5u));  // 004B4542 mov byte ptr [esp+0x34], 0x05
    W32(c.esp + 0x1Cu, c.ebx);  // 004B4547 mov [esp+0x1C], ebx
    CallAt(c, 0x0011D7C0, 0x004B4550);  // 004B454B call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 004B4550 add esp, 0x10
    if ((c.eax & 0xFF) == 0) {  // 004B4555 jnz 0x004B458C
        c.ecx = c.esp + 0x18u;  // 004B4557 lea ecx, [esp+0x18]
        Push(c, 0x8353B8u);  // 004B455B push 0x8353B8
        Push(c, c.ecx);  // 004B4560 push ecx
        CallAt(c, 0x0011A6B0, 0x004B4566);  // 004B4561 call 0x0011A6B0
        Push(c, 0x82E098u);  // 004B4566 push 0x82E098
        c.ebx = c.ebx | 0x8u;  // 004B456B or ebx, 0x08
        Push(c, c.eax);  // 004B456E push eax
        W32(c.esp + 0x34u, 0x6u);  // 004B456F mov dword ptr [esp+0x34], 0x06
        W32(c.esp + 0x1Cu, c.ebx);  // 004B4577 mov [esp+0x1C], ebx
        CallAt(c, 0x0011D7C0, 0x004B4580);  // 004B457B call 0x0011D7C0
        c.esp = c.esp + 0x10u;  // 004B4580 add esp, 0x10
        ua = (c.eax & 0xFF);
        W8(c.esp + 0xBu, uint8_t(0x1u));  // 004B4585 mov byte ptr [esp+0x0B], 0x01
        if (ua == 0) goto loc_004B4591;  // 004B458A jz 0x004B4591
    }
    W8(c.esp + 0xBu, uint8_t(0x0u));  // 004B458C mov byte ptr [esp+0x0B], 0x00
loc_004B4591:
    ua = (c.ebx & 0xFF); ub = 0x8u;
    W32(c.esp + 0x24u, 0x5u);  // 004B4594 mov dword ptr [esp+0x24], 0x05
    if ((ua & ub) != 0) {  // 004B459C jz 0x004B45AE
        c.ebx = c.ebx & 0xFFFFFFF7u;  // 004B459E and ebx, 0xFFFFFFF7
        c.ecx = c.esp + 0x18u;  // 004B45A1 lea ecx, [esp+0x18]
        W32(c.esp + 0xCu, c.ebx);  // 004B45A5 mov [esp+0x0C], ebx
        CallAt(c, 0x0011D640, 0x004B45AE);  // 004B45A9 call 0x0011D640
    }
    ua = (c.ebx & 0xFF); ub = 0x4u;
    W32(c.esp + 0x24u, c.esi);  // 004B45B1 mov [esp+0x24], esi
    if ((ua & ub) != 0) {  // 004B45B5 jz 0x004B45C7
        c.ebx = c.ebx & 0xFFFFFFFBu;  // 004B45B7 and ebx, 0xFFFFFFFB
        c.ecx = c.esp + 0x14u;  // 004B45BA lea ecx, [esp+0x14]
        W32(c.esp + 0xCu, c.ebx);  // 004B45BE mov [esp+0x0C], ebx
        CallAt(c, 0x0011D640, 0x004B45C7);  // 004B45C2 call 0x0011D640
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xBu)));  // 004B45C7 mov al, byte ptr [esp+0x0B]
    if ((c.eax & 0xFF) != 0) {  // 004B45CD jz 0x004B4610
        CallAt(c, R32(0x922324u), 0x004B45D5);  // 004B45CF call [0x00922324]
        c.edx = c.esp + 0x18u;  // 004B45D5 lea edx, [esp+0x18]
        Push(c, 0x8353B8u);  // 004B45D9 push 0x8353B8
        Push(c, c.edx);  // 004B45DE push edx
        CallAt(c, 0x0011A6B0, 0x004B45E4);  // 004B45DF call 0x0011A6B0
        c.esp = c.esp + 0x8u;  // 004B45E4 add esp, 0x08
        Push(c, c.eax);  // 004B45E7 push eax
        c.ecx = c.esp + 0x14u;  // 004B45E8 lea ecx, [esp+0x14]
        W8(c.esp + 0x28u, uint8_t(0x7u));  // 004B45EC mov byte ptr [esp+0x28], 0x07
        CallAt(c, 0x0011D600, 0x004B45F6);  // 004B45F1 call 0x0011D600
        c.ecx = c.esp + 0x18u;  // 004B45F6 lea ecx, [esp+0x18]
        W8(c.esp + 0x24u, uint8_t(0x1u));  // 004B45FA mov byte ptr [esp+0x24], 0x01
        CallAt(c, 0x0011D640, 0x004B4604);  // 004B45FF call 0x0011D640
        c.eax = R32(0x921D6Cu);  // 004B4604 mov eax, [0x00921D6C]
        W8(c.eax + 0x920u, uint8_t(0x1u));  // 004B4609 mov byte ptr [eax+0x920], 0x01
    }
    c.esi = R32(c.esp + 0x2Cu);  // 004B4610 mov esi, [esp+0x2C]
    c.ecx = c.esp + 0x10u;  // 004B4614 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004B4618 push ecx
    c.ecx = c.esi;  // 004B4619 mov ecx, esi
    CallAt(c, 0x0011D5E0, 0x004B4620);  // 004B461B call 0x0011D5E0
    c.ebx = c.ebx | 0x10u;  // 004B4620 or ebx, 0x10
    c.ecx = c.esp + 0x10u;  // 004B4623 lea ecx, [esp+0x10]
    W32(c.esp + 0xCu, c.ebx);  // 004B4627 mov [esp+0x0C], ebx
    W8(c.esp + 0x24u, uint8_t(0x0u));  // 004B462B mov byte ptr [esp+0x24], 0x00
    CallAt(c, 0x0011D640, 0x004B4635);  // 004B4630 call 0x0011D640
    c.ecx = R32(c.esp + 0x1Cu);  // 004B4635 mov ecx, [esp+0x1C]
    c.eax = c.esi;  // 004B4639 mov eax, esi
    c.esi = Pop(c);  // 004B463B pop esi
    c.ebx = Pop(c);  // 004B463C pop ebx
    W32(c.fs_base, c.ecx);  // 004B463D mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x20u;  // 004B4644 add esp, 0x20
    return Ret(c);  // 004B4647 ret
}

// BroLvl_tunisia_HandleSkipto (004B4650): the texts event2, event3, event6, event7, event8; calls ScriptString_Equals, ScriptString_Release; an SEH frame
void BroLvl_tunisia_HandleSkipto(X86Context& c) {
    c.eax = R32(c.fs_base);  // 004B4650 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 004B4656 push 0xFFFFFFFF
    Push(c, 0x34352Eu);  // 004B4658 push 0x34352E
    Push(c, c.eax);  // 004B465D push eax
    W32(c.fs_base, c.esp);  // 004B465E mov fs:[0x00000000], esp
    c.eax = c.esp + 0x10u;  // 004B4665 lea eax, [esp+0x10]
    Push(c, 0x7F8A20u);  // 004B4669 push 0x7F8A20
    Push(c, c.eax);  // 004B466E push eax
    W32(c.esp + 0x10u, 0x0u);  // 004B466F mov dword ptr [esp+0x10], 0x00
    CallAt(c, 0x0011D7C0, 0x004B467C);  // 004B4677 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004B467C add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 004B4681 jz 0x004B4698
        c.ecx = R32(0x921D6Cu);  // 004B4683 mov ecx, [0x00921D6C]
        W32(c.ecx + 0x8E8u, 0x2u);  // 004B4689 mov dword ptr [ecx+0x8E8], 0x02
        goto loc_004B4734;  // 004B4693 jmp 0x004B4734
    }
    c.edx = c.esp + 0x10u;  // 004B4698 lea edx, [esp+0x10]
    Push(c, 0x7FCF48u);  // 004B469C push 0x7FCF48
    Push(c, c.edx);  // 004B46A1 push edx
    CallAt(c, 0x0011D7C0, 0x004B46A7);  // 004B46A2 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004B46A7 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 004B46AC jz 0x004B46BF
        c.eax = R32(0x921D6Cu);  // 004B46AE mov eax, [0x00921D6C]
        W32(c.eax + 0x8E8u, 0x3u);  // 004B46B3 mov dword ptr [eax+0x8E8], 0x03
        goto loc_004B4734;  // 004B46BD jmp 0x004B4734
    }
    c.ecx = c.esp + 0x10u;  // 004B46BF lea ecx, [esp+0x10]
    Push(c, 0x7FCF40u);  // 004B46C3 push 0x7FCF40
    Push(c, c.ecx);  // 004B46C8 push ecx
    CallAt(c, 0x0011D7C0, 0x004B46CE);  // 004B46C9 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004B46CE add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 004B46D3 jz 0x004B46E7
        c.edx = R32(0x921D6Cu);  // 004B46D5 mov edx, [0x00921D6C]
        W32(c.edx + 0x8E8u, 0x5u);  // 004B46DB mov dword ptr [edx+0x8E8], 0x05
        goto loc_004B4734;  // 004B46E5 jmp 0x004B4734
    }
    c.eax = c.esp + 0x10u;  // 004B46E7 lea eax, [esp+0x10]
    Push(c, 0x7FAF88u);  // 004B46EB push 0x7FAF88
    Push(c, c.eax);  // 004B46F0 push eax
    CallAt(c, 0x0011D7C0, 0x004B46F6);  // 004B46F1 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004B46F6 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 004B46FB jz 0x004B470F
        c.ecx = R32(0x921D6Cu);  // 004B46FD mov ecx, [0x00921D6C]
        W32(c.ecx + 0x8E8u, 0x6u);  // 004B4703 mov dword ptr [ecx+0x8E8], 0x06
        goto loc_004B4734;  // 004B470D jmp 0x004B4734
    }
    c.edx = c.esp + 0x10u;  // 004B470F lea edx, [esp+0x10]
    Push(c, 0x7FCF38u);  // 004B4713 push 0x7FCF38
    Push(c, c.edx);  // 004B4718 push edx
    CallAt(c, 0x0011D7C0, 0x004B471E);  // 004B4719 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004B471E add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_004B4734;  // 004B4723 jz 0x004B4734
    c.eax = R32(0x921D6Cu);  // 004B4725 mov eax, [0x00921D6C]
    W32(c.eax + 0x8E8u, 0x7u);  // 004B472A mov dword ptr [eax+0x8E8], 0x07
loc_004B4734:
    c.ecx = c.esp + 0x10u;  // 004B4734 lea ecx, [esp+0x10]
    W32(c.esp + 0x8u, 0xFFFFFFFFu);  // 004B4738 mov dword ptr [esp+0x08], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004B4745);  // 004B4740 call 0x0011D640
    c.ecx = R32(c.esp);  // 004B4745 mov ecx, [esp]
    W32(c.fs_base, c.ecx);  // 004B4748 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0xCu;  // 004B474F add esp, 0x0C
    return Ret(c);  // 004B4752 ret
}

// BroLvl_tunisia_DuststormFx (004B4790): the texts script_origin, dust, duststorm_heavy_lc; calls ScriptString_FromText, ScriptString_Release, ScriptString_Copy; the script interface's 0x922B20, 0x9222F0, 0x922B54, 0x9224FC, 0x9221DC; an SEH frame
void BroLvl_tunisia_DuststormFx(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004B4790 push 0xFFFFFFFF
    Push(c, 0x343550u);  // 004B4792 push 0x343550
    c.eax = R32(c.fs_base);  // 004B4797 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004B479D push eax
    W32(c.fs_base, c.esp);  // 004B479E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 004B47A5 sub esp, 0x24
    Push(c, c.esi);  // 004B47A8 push esi
    Push(c, 0x83AB88u);  // 004B47A9 push 0x83AB88
    c.ecx = c.esp + 0x8u;  // 004B47AE lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x004B47B7);  // 004B47B2 call 0x0011EB50
    c.eax = R32(0x921D88u);  // 004B47B7 mov eax, [0x00921D88]
    Push(c, c.eax);  // 004B47BC push eax
    c.ecx = c.esp + 0x20u;  // 004B47BD lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 004B47C1 push ecx
    W32(c.esp + 0x38u, 0x0u);  // 004B47C2 mov dword ptr [esp+0x38], 0x00
    CallAt(c, R32(0x922B20u), 0x004B47D0);  // 004B47CA call [0x00922B20]
    c.edx = R32(c.eax);  // 004B47D0 mov edx, [eax]
    W32(c.esp + 0x18u, c.edx);  // 004B47D2 mov [esp+0x18], edx
    c.ecx = R32(c.eax + 0x4u);  // 004B47D6 mov ecx, [eax+0x04]
    W32(c.esp + 0x1Cu, c.ecx);  // 004B47D9 mov [esp+0x1C], ecx
    c.edx = R32(c.eax + 0x8u);  // 004B47DD mov edx, [eax+0x08]
    Push(c, 0x0u);  // 004B47E0 push 0x00
    c.eax = c.esp + 0x1Cu;  // 004B47E2 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 004B47E6 push eax
    c.ecx = c.esp + 0x14u;  // 004B47E7 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 004B47EB push ecx
    W32(c.esp + 0x2Cu, c.edx);  // 004B47EC mov [esp+0x2C], edx
    CallAt(c, R32(0x9222F0u), 0x004B47F6);  // 004B47F0 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 004B47F6 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 004B47F9 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 004B47FD mov esi, eax
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 004B47FF mov dword ptr [esp+0x30], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004B480C);  // 004B4807 call 0x0011D640
    Push(c, 0x7FAABCu);  // 004B480C push 0x7FAABC
    c.ecx = c.esp + 0x8u;  // 004B4811 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x004B481A);  // 004B4815 call 0x0011EB50
    Push(c, c.ecx);  // 004B481A push ecx
    c.edx = c.esp + 0x8u;  // 004B481B lea edx, [esp+0x08]
    c.ecx = c.esp;  // 004B481F mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 004B4821 mov [esp+0x10], esp
    Push(c, c.edx);  // 004B4825 push edx
    W32(c.esp + 0x38u, 0x1u);  // 004B4826 mov dword ptr [esp+0x38], 0x01
    CallAt(c, 0x0011D5E0, 0x004B4833);  // 004B482E call 0x0011D5E0
    Push(c, c.esi);  // 004B4833 push esi
    CallAt(c, R32(0x922B54u), 0x004B483A);  // 004B4834 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 004B483A add esp, 0x08
    c.ecx = c.esp + 0x4u;  // 004B483D lea ecx, [esp+0x04]
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 004B4841 mov dword ptr [esp+0x30], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004B484E);  // 004B4849 call 0x0011D640
    c.eax = R32(0x921D88u);  // 004B484E mov eax, [0x00921D88]
    Push(c, c.eax);  // 004B4853 push eax
    Push(c, c.esi);  // 004B4854 push esi
    CallAt(c, R32(0x9224FCu), 0x004B485B);  // 004B4855 call [0x009224FC]
    c.esp = c.esp + 0x8u;  // 004B485B add esp, 0x08
    Push(c, 0x7FCF50u);  // 004B485E push 0x7FCF50
    c.ecx = c.esp + 0xCu;  // 004B4863 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004B486C);  // 004B4867 call 0x0011EB50
    Push(c, 0x0u);  // 004B486C push 0x00
    Push(c, 0x1u);  // 004B486E push 0x01
    Push(c, 0xD933D991u);  // 004B4870 push 0xD933D991
    c.ecx = c.esp + 0x14u;  // 004B4875 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 004B4879 push ecx
    Push(c, c.esi);  // 004B487A push esi
    W32(c.esp + 0x44u, 0x2u);  // 004B487B mov dword ptr [esp+0x44], 0x02
    CallAt(c, R32(0x9221DCu), 0x004B4889);  // 004B4883 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 004B4889 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 004B488C lea ecx, [esp+0x08]
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 004B4890 mov dword ptr [esp+0x30], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004B489D);  // 004B4898 call 0x0011D640
    c.ecx = R32(c.esp + 0x28u);  // 004B489D mov ecx, [esp+0x28]
    W32(c.fs_base, c.ecx);  // 004B48A1 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004B48A8 pop esi
    c.esp = c.esp + 0x30u;  // 004B48A9 add esp, 0x30
    return Ret(c);  // 004B48AC ret
}

// BroLvl_tunisia_Event2DkramerNodes (004B4AA0): the texts targetname, dkramer_82, dkramer_80, dkramer_67; calls ScriptString_FromText, ScriptString_Release; the script interface's 0x9221D0, 0x92297C; an SEH frame
void BroLvl_tunisia_Event2DkramerNodes(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004B4AA0 push 0xFFFFFFFF
    Push(c, 0x3435A4u);  // 004B4AA2 push 0x3435A4
    c.eax = R32(c.fs_base);  // 004B4AA7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004B4AAD push eax
    W32(c.fs_base, c.esp);  // 004B4AAE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 004B4AB5 sub esp, 0x10
    Push(c, c.ebp);  // 004B4AB8 push ebp
    Push(c, c.esi);  // 004B4AB9 push esi
    Push(c, c.edi);  // 004B4ABA push edi
    Push(c, 0x82DDA8u);  // 004B4ABB push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 004B4AC0 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004B4AC9);  // 004B4AC4 call 0x0011EB50
    Push(c, 0x7FCFB4u);  // 004B4AC9 push 0x7FCFB4
    c.ecx = c.esp + 0x10u;  // 004B4ACE lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, 0x0u);  // 004B4AD2 mov dword ptr [esp+0x28], 0x00
    CallAt(c, 0x0011EB50, 0x004B4ADF);  // 004B4ADA call 0x0011EB50
    Push(c, 0x0u);  // 004B4ADF push 0x00
    Push(c, 0x0u);  // 004B4AE1 push 0x00
    c.eax = c.esp + 0x18u;  // 004B4AE3 lea eax, [esp+0x18]
    Push(c, c.eax);  // 004B4AE7 push eax
    c.ecx = c.esp + 0x18u;  // 004B4AE8 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 004B4AEC push ecx
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 004B4AED mov byte ptr [esp+0x34], 0x01
    CallAt(c, R32(0x9221D0u), 0x004B4AF8);  // 004B4AF2 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 004B4AF8 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 004B4AFB lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 004B4AFF mov esi, eax
    W8(c.esp + 0x24u, uint8_t(0x0u));  // 004B4B01 mov byte ptr [esp+0x24], 0x00
    CallAt(c, 0x0011D640, 0x004B4B0B);  // 004B4B06 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 004B4B0B lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 004B4B0F mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004B4B1C);  // 004B4B17 call 0x0011D640
    Push(c, 0x82DDA8u);  // 004B4B1C push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 004B4B21 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x004B4B2A);  // 004B4B25 call 0x0011EB50
    Push(c, 0x7FCFA8u);  // 004B4B2A push 0x7FCFA8
    c.ecx = c.esp + 0x14u;  // 004B4B2F lea ecx, [esp+0x14]
    W32(c.esp + 0x28u, 0x2u);  // 004B4B33 mov dword ptr [esp+0x28], 0x02
    CallAt(c, 0x0011EB50, 0x004B4B40);  // 004B4B3B call 0x0011EB50
    Push(c, 0x0u);  // 004B4B40 push 0x00
    Push(c, 0x0u);  // 004B4B42 push 0x00
    c.edx = c.esp + 0x14u;  // 004B4B44 lea edx, [esp+0x14]
    Push(c, c.edx);  // 004B4B48 push edx
    c.eax = c.esp + 0x1Cu;  // 004B4B49 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 004B4B4D push eax
    W8(c.esp + 0x34u, uint8_t(0x3u));  // 004B4B4E mov byte ptr [esp+0x34], 0x03
    CallAt(c, R32(0x9221D0u), 0x004B4B59);  // 004B4B53 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 004B4B59 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 004B4B5C lea ecx, [esp+0x10]
    c.edi = c.eax;  // 004B4B60 mov edi, eax
    W8(c.esp + 0x24u, uint8_t(0x2u));  // 004B4B62 mov byte ptr [esp+0x24], 0x02
    CallAt(c, 0x0011D640, 0x004B4B6C);  // 004B4B67 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 004B4B6C lea ecx, [esp+0x0C]
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 004B4B70 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004B4B7D);  // 004B4B78 call 0x0011D640
    Push(c, 0x82DDA8u);  // 004B4B7D push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 004B4B82 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004B4B8B);  // 004B4B86 call 0x0011EB50
    Push(c, 0x7FCF9Cu);  // 004B4B8B push 0x7FCF9C
    c.ecx = c.esp + 0x18u;  // 004B4B90 lea ecx, [esp+0x18]
    W32(c.esp + 0x28u, 0x4u);  // 004B4B94 mov dword ptr [esp+0x28], 0x04
    CallAt(c, 0x0011EB50, 0x004B4BA1);  // 004B4B9C call 0x0011EB50
    Push(c, 0x0u);  // 004B4BA1 push 0x00
    Push(c, 0x0u);  // 004B4BA3 push 0x00
    c.ecx = c.esp + 0x20u;  // 004B4BA5 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 004B4BA9 push ecx
    c.edx = c.esp + 0x20u;  // 004B4BAA lea edx, [esp+0x20]
    Push(c, c.edx);  // 004B4BAE push edx
    W8(c.esp + 0x34u, uint8_t(0x5u));  // 004B4BAF mov byte ptr [esp+0x34], 0x05
    CallAt(c, R32(0x9221D0u), 0x004B4BBA);  // 004B4BB4 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 004B4BBA add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 004B4BBD lea ecx, [esp+0x14]
    c.ebp = c.eax;  // 004B4BC1 mov ebp, eax
    W8(c.esp + 0x24u, uint8_t(0x4u));  // 004B4BC3 mov byte ptr [esp+0x24], 0x04
    CallAt(c, 0x0011D640, 0x004B4BCD);  // 004B4BC8 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 004B4BCD lea ecx, [esp+0x18]
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 004B4BD1 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004B4BDE);  // 004B4BD9 call 0x0011D640
    Push(c, 0x1u);  // 004B4BDE push 0x01
    Push(c, 0xFEFDB41Bu);  // 004B4BE0 push 0xFEFDB41B
    Push(c, c.esi);  // 004B4BE5 push esi
    CallAt(c, R32(0x92297Cu), 0x004B4BEC);  // 004B4BE6 call [0x0092297C]
    Push(c, 0x2u);  // 004B4BEC push 0x02
    Push(c, 0x37FF641Au);  // 004B4BEE push 0x37FF641A
    Push(c, c.esi);  // 004B4BF3 push esi
    CallAt(c, R32(0x92297Cu), 0x004B4BFA);  // 004B4BF4 call [0x0092297C]
    Push(c, 0x1u);  // 004B4BFA push 0x01
    Push(c, 0xFEFDB41Bu);  // 004B4BFC push 0xFEFDB41B
    Push(c, c.edi);  // 004B4C01 push edi
    CallAt(c, R32(0x92297Cu), 0x004B4C08);  // 004B4C02 call [0x0092297C]
    Push(c, 0x2u);  // 004B4C08 push 0x02
    Push(c, 0x37FF641Au);  // 004B4C0A push 0x37FF641A
    Push(c, c.edi);  // 004B4C0F push edi
    CallAt(c, R32(0x92297Cu), 0x004B4C16);  // 004B4C10 call [0x0092297C]
    Push(c, 0x1u);  // 004B4C16 push 0x01
    Push(c, 0xFEFDB41Bu);  // 004B4C18 push 0xFEFDB41B
    Push(c, c.ebp);  // 004B4C1D push ebp
    CallAt(c, R32(0x92297Cu), 0x004B4C24);  // 004B4C1E call [0x0092297C]
    Push(c, 0x2u);  // 004B4C24 push 0x02
    Push(c, 0x37FF641Au);  // 004B4C26 push 0x37FF641A
    Push(c, c.ebp);  // 004B4C2B push ebp
    CallAt(c, R32(0x92297Cu), 0x004B4C32);  // 004B4C2C call [0x0092297C]
    c.ecx = R32(c.esp + 0x64u);  // 004B4C32 mov ecx, [esp+0x64]
    c.esp = c.esp + 0x48u;  // 004B4C36 add esp, 0x48
    c.edi = Pop(c);  // 004B4C39 pop edi
    c.esi = Pop(c);  // 004B4C3A pop esi
    c.ebp = Pop(c);  // 004B4C3B pop ebp
    W32(c.fs_base, c.ecx);  // 004B4C3C mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 004B4C43 add esp, 0x1C
    return Ret(c);  // 004B4C46 ret
}

// BroLvl_tunisia_Event3TankwaitFlak2 (004B4F10): the node event3_tankwait_flak2 found (0x9221D0) and passed to 0x92297C; the texts targetname, event3_tankwait_flak2; calls ScriptString_FromText, ScriptString_Release; the script interface's 0x9221D0, 0x92297C; an SEH frame
void BroLvl_tunisia_Event3TankwaitFlak2(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004B4F10 push 0xFFFFFFFF
    Push(c, 0x3435F2u);  // 004B4F12 push 0x3435F2
    c.eax = R32(c.fs_base);  // 004B4F17 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004B4F1D push eax
    W32(c.fs_base, c.esp);  // 004B4F1E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 004B4F25 sub esp, 0x08
    Push(c, c.esi);  // 004B4F28 push esi
    Push(c, 0x82DDA8u);  // 004B4F29 push 0x82DDA8
    c.ecx = c.esp + 0xCu;  // 004B4F2E lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004B4F37);  // 004B4F32 call 0x0011EB50
    Push(c, 0x7FCFECu);  // 004B4F37 push 0x7FCFEC
    c.ecx = c.esp + 0x8u;  // 004B4F3C lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, 0x0u);  // 004B4F40 mov dword ptr [esp+0x18], 0x00
    CallAt(c, 0x0011EB50, 0x004B4F4D);  // 004B4F48 call 0x0011EB50
    Push(c, 0x0u);  // 004B4F4D push 0x00
    Push(c, 0x0u);  // 004B4F4F push 0x00
    c.eax = c.esp + 0x10u;  // 004B4F51 lea eax, [esp+0x10]
    Push(c, c.eax);  // 004B4F55 push eax
    c.ecx = c.esp + 0x10u;  // 004B4F56 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004B4F5A push ecx
    W8(c.esp + 0x24u, uint8_t(0x1u));  // 004B4F5B mov byte ptr [esp+0x24], 0x01
    CallAt(c, R32(0x9221D0u), 0x004B4F66);  // 004B4F60 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 004B4F66 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 004B4F69 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 004B4F6D mov esi, eax
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 004B4F6F mov byte ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D640, 0x004B4F79);  // 004B4F74 call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 004B4F79 lea ecx, [esp+0x08]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 004B4F7D mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004B4F8A);  // 004B4F85 call 0x0011D640
    if (c.esi != 0xFFFFFFFFu) {  // 004B4F8D jz 0x004B4FA0
        Push(c, 0x2u);  // 004B4F8F push 0x02
        Push(c, 0x37FF641Au);  // 004B4F91 push 0x37FF641A
        Push(c, c.esi);  // 004B4F96 push esi
        CallAt(c, R32(0x92297Cu), 0x004B4F9D);  // 004B4F97 call [0x0092297C]
        c.esp = c.esp + 0xCu;  // 004B4F9D add esp, 0x0C
    }
    c.ecx = R32(c.esp + 0xCu);  // 004B4FA0 mov ecx, [esp+0x0C]
    c.esi = Pop(c);  // 004B4FA4 pop esi
    W32(c.fs_base, c.ecx);  // 004B4FA5 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 004B4FAC add esp, 0x14
    return Ret(c);  // 004B4FAF ret
}

// BroLvl_tunisia_Event3TankwaitFlak2_Notify (004B4FB0): a piece of FUN_004b4f10 (+0xA0); 0x9221A4 on the level object; the script interface's 0x9221A4
void BroLvl_tunisia_Event3TankwaitFlak2_Notify(X86Context& c) {
    c.eax = R32(0x921D6Cu);  // 004B4FB0 mov eax, [0x00921D6C]
    if (c.eax != 0) {  // 004B4FB7 jz 0x004B4FCE
        c.eax = c.eax + 0x4u;  // 004B4FB9 add eax, 0x04
        c.eax = R32(c.eax);  // 004B4FBC mov eax, [eax]
        Push(c, 0x8B47DCE3u);  // 004B4FBE push 0x8B47DCE3
        Push(c, c.eax);  // 004B4FC3 push eax
        CallAt(c, R32(0x9221A4u), 0x004B4FCA);  // 004B4FC4 call [0x009221A4]
        c.esp = c.esp + 0x8u;  // 004B4FCA add esp, 0x08
        return Ret(c);  // 004B4FCD ret
    }
    c.eax = 0u;  // 004B4FCE xor eax, eax
    c.eax = R32(c.eax);  // 004B4FD0 mov eax, [eax]
    Push(c, 0x8B47DCE3u);  // 004B4FD2 push 0x8B47DCE3
    Push(c, c.eax);  // 004B4FD7 push eax
    CallAt(c, R32(0x9221A4u), 0x004B4FDE);  // 004B4FD8 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 004B4FDE add esp, 0x08
    return Ret(c);  // 004B4FE1 ret
}

// Bro_tunisia2__event3_NotifyMG42Death (004B5030): the texts tunisia2::event3_NotifyMG42Death; calls Scr_HashName; the script interface's 0x9221A4, 0x9221C0
void Bro_tunisia2__event3_NotifyMG42Death(X86Context& c) {
    Push(c, c.ecx);  // 004B5030 push ecx
    c.eax = R32(0x921D6Cu);  // 004B5031 mov eax, [0x00921D6C]
    if (c.eax != 0) {  // 004B5038 jz 0x004B503F
        c.eax = c.eax + 0x4u;  // 004B503A add eax, 0x04
        goto loc_004B5041;  // 004B503D jmp 0x004B5041
    }
    c.eax = 0u;  // 004B503F xor eax, eax
loc_004B5041:
    c.eax = R32(c.eax);  // 004B5041 mov eax, [eax]
    Push(c, 0xBB07233Du);  // 004B5043 push 0xBB07233D
    Push(c, c.eax);  // 004B5048 push eax
    CallAt(c, R32(0x9221A4u), 0x004B504F);  // 004B5049 call [0x009221A4]
    c.ecx = c.esp + 0x8u;  // 004B504F lea ecx, [esp+0x08]
    Push(c, 0x7FCFC0u);  // 004B5053 push 0x7FCFC0
    Push(c, c.ecx);  // 004B5058 push ecx
    CallAt(c, 0x0011D890, 0x004B505E);  // 004B5059 call 0x0011D890
    c.eax = R32(c.eax);  // 004B505E mov eax, [eax]
    c.edx = R32(c.esp + 0x18u);  // 004B5060 mov edx, [esp+0x18]
    Push(c, c.eax);  // 004B5064 push eax
    Push(c, 0x6730AE8u);  // 004B5065 push 0x6730AE8
    Push(c, c.edx);  // 004B506A push edx
    CallAt(c, R32(0x9221C0u), 0x004B5071);  // 004B506B call [0x009221C0]
    c.esp = c.esp + 0x20u;  // 004B5071 add esp, 0x20
    return Ret(c);  // 004B5074 ret
}

// Bro_tunisia2__event3_NotifyFlakDeath (004B50D0): the texts tunisia2::event3_HandleLeadTankDeath, tunisia2::event3_NotifyFlakDeath; calls Scr_HashName; the script interface's 0x9221A4, 0x9221C0
void Bro_tunisia2__event3_NotifyFlakDeath(X86Context& c) {
    Push(c, c.ecx);  // 004B50D0 push ecx
    c.eax = R32(0x921D6Cu);  // 004B50D1 mov eax, [0x00921D6C]
    if (c.eax != 0) {  // 004B50D8 jz 0x004B50DF
        c.eax = c.eax + 0x4u;  // 004B50DA add eax, 0x04
        goto loc_004B50E1;  // 004B50DD jmp 0x004B50E1
    }
    c.eax = 0u;  // 004B50DF xor eax, eax
loc_004B50E1:
    c.eax = R32(c.eax);  // 004B50E1 mov eax, [eax]
    Push(c, 0xA255BDC5u);  // 004B50E3 push 0xA255BDC5
    Push(c, c.eax);  // 004B50E8 push eax
    CallAt(c, R32(0x9221A4u), 0x004B50EF);  // 004B50E9 call [0x009221A4]
    c.ecx = c.esp + 0x8u;  // 004B50EF lea ecx, [esp+0x08]
    Push(c, 0x7FD004u);  // 004B50F3 push 0x7FD004
    Push(c, c.ecx);  // 004B50F8 push ecx
    CallAt(c, 0x0011D890, 0x004B50FE);  // 004B50F9 call 0x0011D890
    c.eax = R32(c.eax);  // 004B50FE mov eax, [eax]
    c.edx = R32(0x921D6Cu);  // 004B5100 mov edx, [0x00921D6C]
    Push(c, c.eax);  // 004B5106 push eax
    c.eax = R32(c.edx + 0x858u);  // 004B5107 mov eax, [edx+0x858]
    Push(c, 0x6730AE8u);  // 004B510D push 0x6730AE8
    Push(c, c.eax);  // 004B5112 push eax
    CallAt(c, R32(0x9221C0u), 0x004B5119);  // 004B5113 call [0x009221C0]
    c.ecx = c.esp + 0x1Cu;  // 004B5119 lea ecx, [esp+0x1C]
    Push(c, 0x7FD02Cu);  // 004B511D push 0x7FD02C
    Push(c, c.ecx);  // 004B5122 push ecx
    CallAt(c, 0x0011D890, 0x004B5128);  // 004B5123 call 0x0011D890
    c.eax = R32(c.eax);  // 004B5128 mov eax, [eax]
    c.edx = R32(c.esp + 0x2Cu);  // 004B512A mov edx, [esp+0x2C]
    Push(c, c.eax);  // 004B512E push eax
    Push(c, 0x6730AE8u);  // 004B512F push 0x6730AE8
    Push(c, c.edx);  // 004B5134 push edx
    CallAt(c, R32(0x9221C0u), 0x004B513B);  // 004B5135 call [0x009221C0]
    c.esp = c.esp + 0x34u;  // 004B513B add esp, 0x34
    return Ret(c);  // 004B513E ret
}

// Bro_tunisia2__DestroyTruck (004B51A0): the texts tunisia2::DestroyTruck, vehicle_explode, p_sta_desert_v_opeltruck_d1; calls Scr_HashName, ScrHandle_GetString2B48, ScriptString_Release, ScriptString_FromText; the script interface's 0x9221C0, 0x9221C4, 0x9221DC, 0x922548; an SEH frame
void Bro_tunisia2__DestroyTruck(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 004B51A0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 004B51A6 push 0xFFFFFFFF
    Push(c, 0x343614u);  // 004B51A8 push 0x343614
    Push(c, c.eax);  // 004B51AD push eax
    W32(c.fs_base, c.esp);  // 004B51AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 004B51B5 sub esp, 0x08
    Push(c, c.ebx);  // 004B51B8 push ebx
    c.eax = c.esp + 0x4u;  // 004B51B9 lea eax, [esp+0x04]
    Push(c, 0x7FD098u);  // 004B51BD push 0x7FD098
    Push(c, c.eax);  // 004B51C2 push eax
    CallAt(c, 0x0011D890, 0x004B51C8);  // 004B51C3 call 0x0011D890
    c.eax = R32(c.eax);  // 004B51C8 mov eax, [eax]
    c.ecx = R32(c.esp + 0x24u);  // 004B51CA mov ecx, [esp+0x24]
    Push(c, c.eax);  // 004B51CE push eax
    Push(c, 0xE2A210CFu);  // 004B51CF push 0xE2A210CF
    Push(c, c.ecx);  // 004B51D4 push ecx
    CallAt(c, R32(0x9221C0u), 0x004B51DB);  // 004B51D5 call [0x009221C0]
    c.esp = c.esp + 0x14u;  // 004B51DB add esp, 0x14
    c.edx = c.esp + 0x4u;  // 004B51DE lea edx, [esp+0x04]
    Push(c, c.edx);  // 004B51E2 push edx
    c.ecx = c.esp + 0x20u;  // 004B51E3 lea ecx, [esp+0x20]
    CallAt(c, 0x00119E50, 0x004B51EC);  // 004B51E7 call 0x00119E50
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x4u;  // 004B51EF lea ecx, [esp+0x04]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 004B51F3 setnz bl
    CallAt(c, 0x0011D640, 0x004B51FB);  // 004B51F6 call 0x0011D640
    ua = (c.ebx & 0xFF);
    c.ebx = Pop(c);  // 004B51FD pop ebx
    if (ua != 0) {  // 004B51FE jz 0x004B52B8
        Push(c, c.esi);  // 004B5204 push esi
        c.eax = c.esp + 0x4u;  // 004B5205 lea eax, [esp+0x04]
        Push(c, c.eax);  // 004B5209 push eax
        c.ecx = c.esp + 0x20u;  // 004B520A lea ecx, [esp+0x20]
        CallAt(c, 0x00119E50, 0x004B5213);  // 004B520E call 0x00119E50
        Push(c, 0x0u);  // 004B5213 push 0x00
        Push(c, 0x0u);  // 004B5215 push 0x00
        Push(c, 0x0u);  // 004B5217 push 0x00
        Push(c, 0xD786B4Cu);  // 004B5219 push 0xD786B4C
        Push(c, c.eax);  // 004B521E push eax
        W32(c.esp + 0x28u, 0x0u);  // 004B521F mov dword ptr [esp+0x28], 0x00
        CallAt(c, R32(0x9221C4u), 0x004B522D);  // 004B5227 call [0x009221C4]
        c.esp = c.esp + 0x14u;  // 004B522D add esp, 0x14
        c.ecx = c.esp + 0x4u;  // 004B5230 lea ecx, [esp+0x04]
        c.esi = c.eax;  // 004B5234 mov esi, eax
        W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 004B5236 mov dword ptr [esp+0x14], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x004B5243);  // 004B523E call 0x0011D640
        Push(c, 0x7F4E40u);  // 004B5243 push 0x7F4E40
        c.ecx = c.esp + 0x8u;  // 004B5248 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x004B5251);  // 004B524C call 0x0011EB50
        Push(c, 0x0u);  // 004B5251 push 0x00
        Push(c, 0x0u);  // 004B5253 push 0x00
        Push(c, 0x0u);  // 004B5255 push 0x00
        c.ecx = c.esp + 0x10u;  // 004B5257 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 004B525B push ecx
        Push(c, c.esi);  // 004B525C push esi
        W32(c.esp + 0x28u, 0x1u);  // 004B525D mov dword ptr [esp+0x28], 0x01
        CallAt(c, R32(0x9221DCu), 0x004B526B);  // 004B5265 call [0x009221DC]
        c.esp = c.esp + 0x14u;  // 004B526B add esp, 0x14
        c.ecx = c.esp + 0x4u;  // 004B526E lea ecx, [esp+0x04]
        W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 004B5272 mov dword ptr [esp+0x14], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x004B527F);  // 004B527A call 0x0011D640
        Push(c, 0x7FD07Cu);  // 004B527F push 0x7FD07C
        c.ecx = c.esp + 0xCu;  // 004B5284 lea ecx, [esp+0x0C]
        CallAt(c, 0x0011EB50, 0x004B528D);  // 004B5288 call 0x0011EB50
        Push(c, 0x0u);  // 004B528D push 0x00
        c.edx = c.esp + 0xCu;  // 004B528F lea edx, [esp+0x0C]
        Push(c, c.edx);  // 004B5293 push edx
        Push(c, c.esi);  // 004B5294 push esi
        W32(c.esp + 0x20u, 0x2u);  // 004B5295 mov dword ptr [esp+0x20], 0x02
        CallAt(c, R32(0x922548u), 0x004B52A3);  // 004B529D call [0x00922548]
        c.esp = c.esp + 0xCu;  // 004B52A3 add esp, 0x0C
        c.ecx = c.esp + 0x8u;  // 004B52A6 lea ecx, [esp+0x08]
        W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 004B52AA mov dword ptr [esp+0x14], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x004B52B7);  // 004B52B2 call 0x0011D640
        c.esi = Pop(c);  // 004B52B7 pop esi
    }
    c.ecx = R32(c.esp + 0x8u);  // 004B52B8 mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 004B52BC mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 004B52C3 add esp, 0x14
    return Ret(c);  // 004B52C6 ret
}

// BroLvl_tunisia_Event6Wait_Tail (004B5420): a piece of BroLvl_tunisia_Event6Wait (+0x120); the tail of BroLvl_tunisia_Event6Wait; calls ScrHandle_GetString2B48, ScriptString_Release; the script interface's 0x9221C4, 0x922B94, 0x9221A4; an SEH frame
void BroLvl_tunisia_Event6Wait_Tail(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 004B5420 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 004B5426 push 0xFFFFFFFF
    Push(c, 0x343650u);  // 004B5428 push 0x343650
    Push(c, c.eax);  // 004B542D push eax
    W32(c.fs_base, c.esp);  // 004B542E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 004B5435 sub esp, 0x08
    Push(c, c.ebx);  // 004B5438 push ebx
    c.eax = c.esp + 0x4u;  // 004B5439 lea eax, [esp+0x04]
    Push(c, c.eax);  // 004B543D push eax
    c.ecx = c.esp + 0x20u;  // 004B543E lea ecx, [esp+0x20]
    CallAt(c, 0x00119E50, 0x004B5447);  // 004B5442 call 0x00119E50
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x4u;  // 004B544A lea ecx, [esp+0x04]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 004B544E setnz bl
    CallAt(c, 0x0011D640, 0x004B5456);  // 004B5451 call 0x0011D640
    ua = (c.ebx & 0xFF);
    c.ebx = Pop(c);  // 004B5458 pop ebx
    if (ua != 0) {  // 004B5459 jz 0x004B54B3
        Push(c, c.esi);  // 004B545B push esi
        c.ecx = c.esp + 0x8u;  // 004B545C lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 004B5460 push ecx
        c.ecx = c.esp + 0x20u;  // 004B5461 lea ecx, [esp+0x20]
        CallAt(c, 0x00119E50, 0x004B546A);  // 004B5465 call 0x00119E50
        Push(c, 0x0u);  // 004B546A push 0x00
        Push(c, 0x0u);  // 004B546C push 0x00
        Push(c, 0x0u);  // 004B546E push 0x00
        Push(c, 0xD786B4Cu);  // 004B5470 push 0xD786B4C
        Push(c, c.eax);  // 004B5475 push eax
        W32(c.esp + 0x28u, 0x0u);  // 004B5476 mov dword ptr [esp+0x28], 0x00
        CallAt(c, R32(0x9221C4u), 0x004B5484);  // 004B547E call [0x009221C4]
        c.esp = c.esp + 0x14u;  // 004B5484 add esp, 0x14
        c.ecx = c.esp + 0x8u;  // 004B5487 lea ecx, [esp+0x08]
        c.esi = c.eax;  // 004B548B mov esi, eax
        W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 004B548D mov dword ptr [esp+0x14], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x004B549A);  // 004B5495 call 0x0011D640
        Push(c, 0x0u);  // 004B549A push 0x00
        Push(c, c.esi);  // 004B549C push esi
        CallAt(c, R32(0x922B94u), 0x004B54A3);  // 004B549D call [0x00922B94]
        Push(c, 0x6730AE8u);  // 004B54A3 push 0x6730AE8
        Push(c, c.esi);  // 004B54A8 push esi
        CallAt(c, R32(0x9221A4u), 0x004B54AF);  // 004B54A9 call [0x009221A4]
        c.esp = c.esp + 0x10u;  // 004B54AF add esp, 0x10
        c.esi = Pop(c);  // 004B54B2 pop esi
    }
    c.ecx = R32(c.esp + 0x8u);  // 004B54B3 mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 004B54B7 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 004B54BE add esp, 0x14
    return Ret(c);  // 004B54C1 ret
}

// BroLvl_tunisia_GetVierlingFakeTargets_2 (004B54D0): the texts event6_vierling_faketarget_3, event6_vierling_faketarget_2, event6_vierling_faketarget_1; calls ScriptString_FromText; the script interface's 0x92222C
void BroLvl_tunisia_GetVierlingFakeTargets_2(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 004B54D0 push ecx
    Push(c, c.esi);  // 004B54D1 push esi
    Push(c, 0x3u);  // 004B54D2 push 0x03
    W32(c.esp + 0x8u, 0x0u);  // 004B54D4 mov dword ptr [esp+0x08], 0x00
    CallAt(c, R32(0x92222Cu), 0x004B54E2);  // 004B54DC call [0x0092222C]
    c.esi = R32(c.esp + 0x10u);  // 004B54E2 mov esi, [esp+0x10]
    c.esp = c.esp + 0x4u;  // 004B54E6 add esp, 0x04
    ua = c.eax; ub = 0x0u;
    c.eax = c.eax - 0x0u;  // 004B54E9 sub eax, 0x00
    c.ecx = c.esi;  // 004B54EC mov ecx, esi
    if (ua == ub) goto loc_004B5514;  // 004B54EE jz 0x004B5514
    c.eax = c.eax - 1u;  // 004B54F0 dec eax
    if (c.eax != 0) {  // 004B54F1 jz 0x004B5505
        c.eax = c.eax - 1u;  // 004B54F3 dec eax
        if (c.eax != 0) goto loc_004B5514;  // 004B54F4 jnz 0x004B5514
        Push(c, 0x7FD110u);  // 004B54F6 push 0x7FD110
        CallAt(c, 0x0011EB50, 0x004B5500);  // 004B54FB call 0x0011EB50
        c.eax = c.esi;  // 004B5500 mov eax, esi
        c.esi = Pop(c);  // 004B5502 pop esi
        c.ecx = Pop(c);  // 004B5503 pop ecx
        return Ret(c);  // 004B5504 ret
    }
    Push(c, 0x7FD0F0u);  // 004B5505 push 0x7FD0F0
    CallAt(c, 0x0011EB50, 0x004B550F);  // 004B550A call 0x0011EB50
    c.eax = c.esi;  // 004B550F mov eax, esi
    c.esi = Pop(c);  // 004B5511 pop esi
    c.ecx = Pop(c);  // 004B5512 pop ecx
    return Ret(c);  // 004B5513 ret
loc_004B5514:
    Push(c, 0x7FD0D0u);  // 004B5514 push 0x7FD0D0
    CallAt(c, 0x0011EB50, 0x004B551E);  // 004B5519 call 0x0011EB50
    c.eax = c.esi;  // 004B551E mov eax, esi
    c.esi = Pop(c);  // 004B5520 pop esi
    c.ecx = Pop(c);  // 004B5521 pop ecx
    return Ret(c);  // 004B5522 ret
}

// BroLvl_tunisia_Event6ReinforcementWait_2 (004B58B0): the texts targetname, event6_reinforcementwait_a, event6_reinforcementwait_b, event6_reinforcementwait_c, eventwait; calls ScriptString_FromText, ScriptString_Release, ScriptString_Copy; the script interface's 0x9221D0, 0x922B14; an SEH frame
void BroLvl_tunisia_Event6ReinforcementWait_2(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004B58B0 push 0xFFFFFFFF
    Push(c, 0x3436D4u);  // 004B58B2 push 0x3436D4
    c.eax = R32(c.fs_base);  // 004B58B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004B58BD push eax
    W32(c.fs_base, c.esp);  // 004B58BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 004B58C5 sub esp, 0x0C
    Push(c, c.ebx);  // 004B58C8 push ebx
    Push(c, c.ebp);  // 004B58C9 push ebp
    Push(c, c.esi);  // 004B58CA push esi
    Push(c, c.edi);  // 004B58CB push edi
    Push(c, 0x82DDA8u);  // 004B58CC push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 004B58D1 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004B58DA);  // 004B58D5 call 0x0011EB50
    Push(c, 0x7FD1D0u);  // 004B58DA push 0x7FD1D0
    c.ecx = c.esp + 0x14u;  // 004B58DF lea ecx, [esp+0x14]
    W32(c.esp + 0x28u, 0x0u);  // 004B58E3 mov dword ptr [esp+0x28], 0x00
    CallAt(c, 0x0011EB50, 0x004B58F0);  // 004B58EB call 0x0011EB50
    Push(c, 0x0u);  // 004B58F0 push 0x00
    Push(c, 0x0u);  // 004B58F2 push 0x00
    c.eax = c.esp + 0x1Cu;  // 004B58F4 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 004B58F8 push eax
    c.ecx = c.esp + 0x1Cu;  // 004B58F9 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004B58FD push ecx
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 004B58FE mov byte ptr [esp+0x34], 0x01
    CallAt(c, R32(0x9221D0u), 0x004B5909);  // 004B5903 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 004B5909 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 004B590C lea ecx, [esp+0x10]
    c.edi = c.eax;  // 004B5910 mov edi, eax
    W8(c.esp + 0x24u, uint8_t(0x0u));  // 004B5912 mov byte ptr [esp+0x24], 0x00
    CallAt(c, 0x0011D640, 0x004B591C);  // 004B5917 call 0x0011D640
    c.esi = c.esi | 0xFFFFFFFFu;  // 004B591C or esi, 0xFFFFFFFF
    c.ecx = c.esp + 0x14u;  // 004B591F lea ecx, [esp+0x14]
    W32(c.esp + 0x24u, c.esi);  // 004B5923 mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x004B592C);  // 004B5927 call 0x0011D640
    Push(c, 0x82DDA8u);  // 004B592C push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 004B5931 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004B593A);  // 004B5935 call 0x0011EB50
    c.ebx = 0x2u;  // 004B593A mov ebx, 0x02
    Push(c, 0x7FD1B4u);  // 004B593F push 0x7FD1B4
    c.ecx = c.esp + 0x18u;  // 004B5944 lea ecx, [esp+0x18]
    W32(c.esp + 0x28u, c.ebx);  // 004B5948 mov [esp+0x28], ebx
    CallAt(c, 0x0011EB50, 0x004B5951);  // 004B594C call 0x0011EB50
    Push(c, 0x0u);  // 004B5951 push 0x00
    Push(c, 0x0u);  // 004B5953 push 0x00
    c.edx = c.esp + 0x18u;  // 004B5955 lea edx, [esp+0x18]
    Push(c, c.edx);  // 004B5959 push edx
    c.eax = c.esp + 0x20u;  // 004B595A lea eax, [esp+0x20]
    Push(c, c.eax);  // 004B595E push eax
    W8(c.esp + 0x34u, uint8_t(0x3u));  // 004B595F mov byte ptr [esp+0x34], 0x03
    CallAt(c, R32(0x9221D0u), 0x004B596A);  // 004B5964 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 004B596A add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 004B596D lea ecx, [esp+0x14]
    c.ebp = c.eax;  // 004B5971 mov ebp, eax
    W8(c.esp + 0x24u, uint8_t((c.ebx & 0xFF)));  // 004B5973 mov byte ptr [esp+0x24], bl
    CallAt(c, 0x0011D640, 0x004B597C);  // 004B5977 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 004B597C lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, c.esi);  // 004B5980 mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x004B5989);  // 004B5984 call 0x0011D640
    Push(c, 0x82DDA8u);  // 004B5989 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 004B598E lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004B5997);  // 004B5992 call 0x0011EB50
    Push(c, 0x7FD198u);  // 004B5997 push 0x7FD198
    c.ecx = c.esp + 0x18u;  // 004B599C lea ecx, [esp+0x18]
    W32(c.esp + 0x28u, 0x4u);  // 004B59A0 mov dword ptr [esp+0x28], 0x04
    CallAt(c, 0x0011EB50, 0x004B59AD);  // 004B59A8 call 0x0011EB50
    Push(c, 0x0u);  // 004B59AD push 0x00
    Push(c, 0x0u);  // 004B59AF push 0x00
    c.ecx = c.esp + 0x18u;  // 004B59B1 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 004B59B5 push ecx
    c.edx = c.esp + 0x20u;  // 004B59B6 lea edx, [esp+0x20]
    Push(c, c.edx);  // 004B59BA push edx
    W8(c.esp + 0x34u, uint8_t(0x5u));  // 004B59BB mov byte ptr [esp+0x34], 0x05
    CallAt(c, R32(0x9221D0u), 0x004B59C6);  // 004B59C0 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 004B59C6 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 004B59C9 lea ecx, [esp+0x14]
    c.ebx = c.eax;  // 004B59CD mov ebx, eax
    W8(c.esp + 0x24u, uint8_t(0x4u));  // 004B59CF mov byte ptr [esp+0x24], 0x04
    CallAt(c, 0x0011D640, 0x004B59D9);  // 004B59D4 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 004B59D9 lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, c.esi);  // 004B59DD mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x004B59E6);  // 004B59E1 call 0x0011D640
    if (c.edi == c.esi) goto loc_004B5AB8;  // 004B59E8 jz 0x004B5AB8
    if (c.ebp == c.esi) goto loc_004B5AB8;  // 004B59F0 jz 0x004B5AB8
    if (c.ebx == c.esi) goto loc_004B5AB8;  // 004B59F8 jz 0x004B5AB8
    Push(c, 0x7FD18Cu);  // 004B59FE push 0x7FD18C
    c.ecx = c.esp + 0x18u;  // 004B5A03 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004B5A0C);  // 004B5A07 call 0x0011EB50
    Push(c, c.ecx);  // 004B5A0C push ecx
    c.eax = c.esp + 0x18u;  // 004B5A0D lea eax, [esp+0x18]
    c.ecx = c.esp;  // 004B5A11 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 004B5A13 mov [esp+0x14], esp
    Push(c, c.eax);  // 004B5A17 push eax
    W32(c.esp + 0x2Cu, 0x6u);  // 004B5A18 mov dword ptr [esp+0x2C], 0x06
    CallAt(c, 0x0011D5E0, 0x004B5A25);  // 004B5A20 call 0x0011D5E0
    Push(c, c.edi);  // 004B5A25 push edi
    CallAt(c, R32(0x922B14u), 0x004B5A2C);  // 004B5A26 call [0x00922B14]
    c.esp = c.esp + 0x8u;  // 004B5A2C add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 004B5A2F lea ecx, [esp+0x14]
    W32(c.esp + 0x24u, c.esi);  // 004B5A33 mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x004B5A3C);  // 004B5A37 call 0x0011D640
    Push(c, 0x7FD18Cu);  // 004B5A3C push 0x7FD18C
    c.ecx = c.esp + 0x18u;  // 004B5A41 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004B5A4A);  // 004B5A45 call 0x0011EB50
    Push(c, c.ecx);  // 004B5A4A push ecx
    c.edx = c.esp + 0x18u;  // 004B5A4B lea edx, [esp+0x18]
    c.ecx = c.esp;  // 004B5A4F mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 004B5A51 mov [esp+0x14], esp
    Push(c, c.edx);  // 004B5A55 push edx
    W32(c.esp + 0x2Cu, 0x7u);  // 004B5A56 mov dword ptr [esp+0x2C], 0x07
    CallAt(c, 0x0011D5E0, 0x004B5A63);  // 004B5A5E call 0x0011D5E0
    Push(c, c.ebp);  // 004B5A63 push ebp
    CallAt(c, R32(0x922B14u), 0x004B5A6A);  // 004B5A64 call [0x00922B14]
    c.esp = c.esp + 0x8u;  // 004B5A6A add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 004B5A6D lea ecx, [esp+0x14]
    W32(c.esp + 0x24u, c.esi);  // 004B5A71 mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x004B5A7A);  // 004B5A75 call 0x0011D640
    Push(c, 0x7FD18Cu);  // 004B5A7A push 0x7FD18C
    c.ecx = c.esp + 0x1Cu;  // 004B5A7F lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004B5A88);  // 004B5A83 call 0x0011EB50
    Push(c, c.ecx);  // 004B5A88 push ecx
    c.eax = c.esp + 0x1Cu;  // 004B5A89 lea eax, [esp+0x1C]
    c.ecx = c.esp;  // 004B5A8D mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 004B5A8F mov [esp+0x18], esp
    Push(c, c.eax);  // 004B5A93 push eax
    W32(c.esp + 0x2Cu, 0x8u);  // 004B5A94 mov dword ptr [esp+0x2C], 0x08
    CallAt(c, 0x0011D5E0, 0x004B5AA1);  // 004B5A9C call 0x0011D5E0
    Push(c, c.ebx);  // 004B5AA1 push ebx
    CallAt(c, R32(0x922B14u), 0x004B5AA8);  // 004B5AA2 call [0x00922B14]
    c.esp = c.esp + 0x8u;  // 004B5AA8 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 004B5AAB lea ecx, [esp+0x18]
    W32(c.esp + 0x24u, c.esi);  // 004B5AAF mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x004B5AB8);  // 004B5AB3 call 0x0011D640
loc_004B5AB8:
    c.ecx = R32(c.esp + 0x1Cu);  // 004B5AB8 mov ecx, [esp+0x1C]
    c.edi = Pop(c);  // 004B5ABC pop edi
    c.esi = Pop(c);  // 004B5ABD pop esi
    c.ebp = Pop(c);  // 004B5ABE pop ebp
    W32(c.fs_base, c.ecx);  // 004B5ABF mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004B5AC6 pop ebx
    c.esp = c.esp + 0x18u;  // 004B5AC7 add esp, 0x18
    return Ret(c);  // 004B5ACA ret
}

// BroLvl_tunisia_Event6ReinforcementWait (004B5AD0): the texts targetname, event6_reinforcementwait_a, event6_reinforcementwait_b, event6_reinforcementwait_c; calls ScriptString_FromText, ScriptString_Release; the script interface's 0x9221D0, 0x92297C; an SEH frame
void BroLvl_tunisia_Event6ReinforcementWait(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004B5AD0 push 0xFFFFFFFF
    Push(c, 0x34370Eu);  // 004B5AD2 push 0x34370E
    c.eax = R32(c.fs_base);  // 004B5AD7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004B5ADD push eax
    W32(c.fs_base, c.esp);  // 004B5ADE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 004B5AE5 sub esp, 0x10
    Push(c, c.ebp);  // 004B5AE8 push ebp
    Push(c, c.esi);  // 004B5AE9 push esi
    Push(c, c.edi);  // 004B5AEA push edi
    Push(c, 0x82DDA8u);  // 004B5AEB push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 004B5AF0 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004B5AF9);  // 004B5AF4 call 0x0011EB50
    Push(c, 0x7FD1D0u);  // 004B5AF9 push 0x7FD1D0
    c.ecx = c.esp + 0x10u;  // 004B5AFE lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, 0x0u);  // 004B5B02 mov dword ptr [esp+0x28], 0x00
    CallAt(c, 0x0011EB50, 0x004B5B0F);  // 004B5B0A call 0x0011EB50
    Push(c, 0x0u);  // 004B5B0F push 0x00
    Push(c, 0x0u);  // 004B5B11 push 0x00
    c.eax = c.esp + 0x18u;  // 004B5B13 lea eax, [esp+0x18]
    Push(c, c.eax);  // 004B5B17 push eax
    c.ecx = c.esp + 0x18u;  // 004B5B18 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 004B5B1C push ecx
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 004B5B1D mov byte ptr [esp+0x34], 0x01
    CallAt(c, R32(0x9221D0u), 0x004B5B28);  // 004B5B22 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 004B5B28 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 004B5B2B lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 004B5B2F mov esi, eax
    W8(c.esp + 0x24u, uint8_t(0x0u));  // 004B5B31 mov byte ptr [esp+0x24], 0x00
    CallAt(c, 0x0011D640, 0x004B5B3B);  // 004B5B36 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 004B5B3B lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 004B5B3F mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004B5B4C);  // 004B5B47 call 0x0011D640
    Push(c, 0x82DDA8u);  // 004B5B4C push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 004B5B51 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x004B5B5A);  // 004B5B55 call 0x0011EB50
    Push(c, 0x7FD1B4u);  // 004B5B5A push 0x7FD1B4
    c.ecx = c.esp + 0x14u;  // 004B5B5F lea ecx, [esp+0x14]
    W32(c.esp + 0x28u, 0x2u);  // 004B5B63 mov dword ptr [esp+0x28], 0x02
    CallAt(c, 0x0011EB50, 0x004B5B70);  // 004B5B6B call 0x0011EB50
    Push(c, 0x0u);  // 004B5B70 push 0x00
    Push(c, 0x0u);  // 004B5B72 push 0x00
    c.edx = c.esp + 0x14u;  // 004B5B74 lea edx, [esp+0x14]
    Push(c, c.edx);  // 004B5B78 push edx
    c.eax = c.esp + 0x1Cu;  // 004B5B79 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 004B5B7D push eax
    W8(c.esp + 0x34u, uint8_t(0x3u));  // 004B5B7E mov byte ptr [esp+0x34], 0x03
    CallAt(c, R32(0x9221D0u), 0x004B5B89);  // 004B5B83 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 004B5B89 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 004B5B8C lea ecx, [esp+0x10]
    c.edi = c.eax;  // 004B5B90 mov edi, eax
    W8(c.esp + 0x24u, uint8_t(0x2u));  // 004B5B92 mov byte ptr [esp+0x24], 0x02
    CallAt(c, 0x0011D640, 0x004B5B9C);  // 004B5B97 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 004B5B9C lea ecx, [esp+0x0C]
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 004B5BA0 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004B5BAD);  // 004B5BA8 call 0x0011D640
    Push(c, 0x82DDA8u);  // 004B5BAD push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 004B5BB2 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004B5BBB);  // 004B5BB6 call 0x0011EB50
    Push(c, 0x7FD198u);  // 004B5BBB push 0x7FD198
    c.ecx = c.esp + 0x18u;  // 004B5BC0 lea ecx, [esp+0x18]
    W32(c.esp + 0x28u, 0x4u);  // 004B5BC4 mov dword ptr [esp+0x28], 0x04
    CallAt(c, 0x0011EB50, 0x004B5BD1);  // 004B5BCC call 0x0011EB50
    Push(c, 0x0u);  // 004B5BD1 push 0x00
    Push(c, 0x0u);  // 004B5BD3 push 0x00
    c.ecx = c.esp + 0x20u;  // 004B5BD5 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 004B5BD9 push ecx
    c.edx = c.esp + 0x20u;  // 004B5BDA lea edx, [esp+0x20]
    Push(c, c.edx);  // 004B5BDE push edx
    W8(c.esp + 0x34u, uint8_t(0x5u));  // 004B5BDF mov byte ptr [esp+0x34], 0x05
    CallAt(c, R32(0x9221D0u), 0x004B5BEA);  // 004B5BE4 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 004B5BEA add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 004B5BED lea ecx, [esp+0x14]
    c.ebp = c.eax;  // 004B5BF1 mov ebp, eax
    W8(c.esp + 0x24u, uint8_t(0x4u));  // 004B5BF3 mov byte ptr [esp+0x24], 0x04
    CallAt(c, 0x0011D640, 0x004B5BFD);  // 004B5BF8 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 004B5BFD lea ecx, [esp+0x18]
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 004B5C01 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004B5C0E);  // 004B5C09 call 0x0011D640
    if (c.esi == 0xFFFFFFFFu) goto loc_004B5C4A;  // 004B5C11 jz 0x004B5C4A
    if (c.edi == 0xFFFFFFFFu) goto loc_004B5C4A;  // 004B5C16 jz 0x004B5C4A
    if (c.ebp == 0xFFFFFFFFu) goto loc_004B5C4A;  // 004B5C1B jz 0x004B5C4A
    Push(c, 0x2u);  // 004B5C1D push 0x02
    Push(c, 0x37FF641Au);  // 004B5C1F push 0x37FF641A
    Push(c, c.esi);  // 004B5C24 push esi
    CallAt(c, R32(0x92297Cu), 0x004B5C2B);  // 004B5C25 call [0x0092297C]
    Push(c, 0x2u);  // 004B5C2B push 0x02
    Push(c, 0x37FF641Au);  // 004B5C2D push 0x37FF641A
    Push(c, c.edi);  // 004B5C32 push edi
    CallAt(c, R32(0x92297Cu), 0x004B5C39);  // 004B5C33 call [0x0092297C]
    Push(c, 0x2u);  // 004B5C39 push 0x02
    Push(c, 0x37FF641Au);  // 004B5C3B push 0x37FF641A
    Push(c, c.ebp);  // 004B5C40 push ebp
    CallAt(c, R32(0x92297Cu), 0x004B5C47);  // 004B5C41 call [0x0092297C]
    c.esp = c.esp + 0x24u;  // 004B5C47 add esp, 0x24
loc_004B5C4A:
    c.ecx = R32(c.esp + 0x1Cu);  // 004B5C4A mov ecx, [esp+0x1C]
    c.edi = Pop(c);  // 004B5C4E pop edi
    c.esi = Pop(c);  // 004B5C4F pop esi
    c.ebp = Pop(c);  // 004B5C50 pop ebp
    W32(c.fs_base, c.ecx);  // 004B5C51 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 004B5C58 add esp, 0x1C
    return Ret(c);  // 004B5C5B ret
}

// Bro_tunisia3__event8_DestroyTruck1 (004B5FD0): the texts tunisia3::event8_DestroyTruck1, event8_truck1, vehicle_explode, p_sta_desert_v_opeltruck_d1; calls Scr_HashName, ScriptString_FromText, ScriptString_Release; the script interface's 0x9221C0, 0x9221C4, 0x9221DC, 0x922548; an SEH frame
void Bro_tunisia3__event8_DestroyTruck1(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004B5FD0 push 0xFFFFFFFF
    Push(c, 0x343730u);  // 004B5FD2 push 0x343730
    c.eax = R32(c.fs_base);  // 004B5FD7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004B5FDD push eax
    W32(c.fs_base, c.esp);  // 004B5FDE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 004B5FE5 sub esp, 0x08
    Push(c, c.esi);  // 004B5FE8 push esi
    c.eax = c.esp + 0x4u;  // 004B5FE9 lea eax, [esp+0x04]
    Push(c, 0x7FD294u);  // 004B5FED push 0x7FD294
    Push(c, c.eax);  // 004B5FF2 push eax
    CallAt(c, 0x0011D890, 0x004B5FF8);  // 004B5FF3 call 0x0011D890
    c.eax = R32(c.eax);  // 004B5FF8 mov eax, [eax]
    c.ecx = R32(c.esp + 0x24u);  // 004B5FFA mov ecx, [esp+0x24]
    Push(c, c.eax);  // 004B5FFE push eax
    Push(c, 0xE2A210CFu);  // 004B5FFF push 0xE2A210CF
    Push(c, c.ecx);  // 004B6004 push ecx
    CallAt(c, R32(0x9221C0u), 0x004B600B);  // 004B6005 call [0x009221C0]
    c.esp = c.esp + 0x14u;  // 004B600B add esp, 0x14
    Push(c, 0x7FD284u);  // 004B600E push 0x7FD284
    c.ecx = c.esp + 0x8u;  // 004B6013 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x004B601C);  // 004B6017 call 0x0011EB50
    Push(c, 0x0u);  // 004B601C push 0x00
    Push(c, 0x0u);  // 004B601E push 0x00
    Push(c, 0x0u);  // 004B6020 push 0x00
    c.edx = c.esp + 0x10u;  // 004B6022 lea edx, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 004B6026 push 0xD786B4C
    Push(c, c.edx);  // 004B602B push edx
    W32(c.esp + 0x28u, 0x0u);  // 004B602C mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x9221C4u), 0x004B603A);  // 004B6034 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004B603A add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 004B603D lea ecx, [esp+0x04]
    c.esi = c.eax;  // 004B6041 mov esi, eax
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 004B6043 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004B6050);  // 004B604B call 0x0011D640
    Push(c, 0x7F4E40u);  // 004B6050 push 0x7F4E40
    c.ecx = c.esp + 0x8u;  // 004B6055 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x004B605E);  // 004B6059 call 0x0011EB50
    Push(c, 0x0u);  // 004B605E push 0x00
    Push(c, 0x0u);  // 004B6060 push 0x00
    Push(c, 0x0u);  // 004B6062 push 0x00
    c.eax = c.esp + 0x10u;  // 004B6064 lea eax, [esp+0x10]
    Push(c, c.eax);  // 004B6068 push eax
    Push(c, c.esi);  // 004B6069 push esi
    W32(c.esp + 0x28u, 0x1u);  // 004B606A mov dword ptr [esp+0x28], 0x01
    CallAt(c, R32(0x9221DCu), 0x004B6078);  // 004B6072 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 004B6078 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 004B607B lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 004B607F mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004B608C);  // 004B6087 call 0x0011D640
    Push(c, 0x7FD07Cu);  // 004B608C push 0x7FD07C
    c.ecx = c.esp + 0xCu;  // 004B6091 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004B609A);  // 004B6095 call 0x0011EB50
    Push(c, 0x0u);  // 004B609A push 0x00
    c.ecx = c.esp + 0xCu;  // 004B609C lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 004B60A0 push ecx
    Push(c, c.esi);  // 004B60A1 push esi
    W32(c.esp + 0x20u, 0x2u);  // 004B60A2 mov dword ptr [esp+0x20], 0x02
    CallAt(c, R32(0x922548u), 0x004B60B0);  // 004B60AA call [0x00922548]
    c.esp = c.esp + 0xCu;  // 004B60B0 add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 004B60B3 lea ecx, [esp+0x08]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 004B60B7 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004B60C4);  // 004B60BF call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 004B60C4 mov ecx, [esp+0x0C]
    c.esi = Pop(c);  // 004B60C8 pop esi
    W32(c.fs_base, c.ecx);  // 004B60C9 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 004B60D0 add esp, 0x14
    return Ret(c);  // 004B60D3 ret
}

// BroLvl_tunisia_MuzzleFlashShot (004B69F0): random checks (0x922188), the fx at tag_flash (0x92261C) and a shot from the tag's position (0x922B20, 0x922414, 0x922268); the texts tag_flash; calls ScriptString_FromText, ScriptString_Release, ScriptString_FromRep; the script interface's 0x922188, 0x92261C, 0x922B20, 0x922414, 0x922268; an SEH frame
void BroLvl_tunisia_MuzzleFlashShot(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    Push(c, 0xFFFFFFFFu);  // 004B69F0 push 0xFFFFFFFF
    Push(c, 0x34383Eu);  // 004B69F2 push 0x34383E
    c.eax = R32(c.fs_base);  // 004B69F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004B69FD push eax
    W32(c.fs_base, c.esp);  // 004B69FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x60u;  // 004B6A05 sub esp, 0x60
    Push(c, c.ebx);  // 004B6A08 push ebx
    Push(c, c.esi);  // 004B6A09 push esi
    Push(c, c.edi);  // 004B6A0A push edi
    c.esi = R32(c.esp + 0x80u);  // 004B6A0B mov esi, [esp+0x80]
    Push(c, 0x6730AE8u);  // 004B6A12 push 0x6730AE8
    c.ebx = 0u;  // 004B6A17 xor ebx, ebx
    Push(c, c.esi);  // 004B6A19 push esi
    W32(c.esp + 0x7Cu, c.ebx);  // 004B6A1A mov [esp+0x7C], ebx
    CallAt(c, R32(0x922188u), 0x004B6A24);  // 004B6A1E call [0x00922188]
    Push(c, 0xA79D83C5u);  // 004B6A24 push 0xA79D83C5
    Push(c, c.esi);  // 004B6A29 push esi
    CallAt(c, R32(0x922188u), 0x004B6A30);  // 004B6A2A call [0x00922188]
    LoadSS(c, 0, R32(0x922EB8u));  // 004B6A30 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0x98u);  // 004B6A38 mov eax, [esp+0x98]
    c.esp = c.esp + 0x10u;  // 004B6A3F add esp, 0x10
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 004B6A44 movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 004B6A4A movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 004B6A50 movss [esp+0x20], xmm0
    if (ua != ub) {  // 004B6A56 jz 0x004B6A9B
        c.eax = c.esp + 0x88u;  // 004B6A58 lea eax, [esp+0x88]
        Push(c, c.eax);  // 004B6A5F push eax
        c.ecx = c.esp + 0x28u;  // 004B6A60 lea ecx, [esp+0x28]
        Push(c, c.ecx);  // 004B6A64 push ecx
        Push(c, c.esi);  // 004B6A65 push esi
        W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 004B6A66 movss [esp+0x30], xmm0
        W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 004B6A6C movss [esp+0x34], xmm0
        W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 004B6A72 movss [esp+0x38], xmm0
        CallAt(c, R32(0x92261Cu), 0x004B6A7E);  // 004B6A78 call [0x0092261C]
        c.edx = R32(c.esp + 0x30u);  // 004B6A7E mov edx, [esp+0x30]
        c.eax = R32(c.esp + 0x34u);  // 004B6A82 mov eax, [esp+0x34]
        c.ecx = R32(c.esp + 0x38u);  // 004B6A86 mov ecx, [esp+0x38]
        c.esp = c.esp + 0xCu;  // 004B6A8A add esp, 0x0C
        W32(c.esp + 0x18u, c.edx);  // 004B6A8D mov [esp+0x18], edx
        W32(c.esp + 0x1Cu, c.eax);  // 004B6A91 mov [esp+0x1C], eax
        W32(c.esp + 0x20u, c.ecx);  // 004B6A95 mov [esp+0x20], ecx
        goto loc_004B6B0D;  // 004B6A99 jmp 0x004B6B0D
    }
    Push(c, 0x8389C0u);  // 004B6A9B push 0x8389C0
    c.ecx = c.esp + 0x84u;  // 004B6AA0 lea ecx, [esp+0x84]
    CallAt(c, 0x0011EB50, 0x004B6AAC);  // 004B6AA7 call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 004B6AAC movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x80u;  // 004B6AB4 lea edx, [esp+0x80]
    Push(c, c.edx);  // 004B6ABB push edx
    c.eax = c.esp + 0x28u;  // 004B6ABC lea eax, [esp+0x28]
    Push(c, c.eax);  // 004B6AC0 push eax
    Push(c, c.esi);  // 004B6AC1 push esi
    W8(c.esp + 0x80u, uint8_t(0x1u));  // 004B6AC2 mov byte ptr [esp+0x80], 0x01
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 004B6ACA movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 004B6AD0 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 004B6AD6 movss [esp+0x38], xmm0
    CallAt(c, R32(0x92261Cu), 0x004B6AE2);  // 004B6ADC call [0x0092261C]
    c.ecx = R32(c.esp + 0x30u);  // 004B6AE2 mov ecx, [esp+0x30]
    c.edx = R32(c.esp + 0x34u);  // 004B6AE6 mov edx, [esp+0x34]
    c.eax = R32(c.esp + 0x38u);  // 004B6AEA mov eax, [esp+0x38]
    W32(c.esp + 0x24u, c.ecx);  // 004B6AEE mov [esp+0x24], ecx
    c.esp = c.esp + 0xCu;  // 004B6AF2 add esp, 0x0C
    c.ecx = c.esp + 0x80u;  // 004B6AF5 lea ecx, [esp+0x80]
    W32(c.esp + 0x1Cu, c.edx);  // 004B6AFC mov [esp+0x1C], edx
    W32(c.esp + 0x20u, c.eax);  // 004B6B00 mov [esp+0x20], eax
    W8(c.esp + 0x74u, uint8_t((c.ebx & 0xFF)));  // 004B6B04 mov byte ptr [esp+0x74], bl
    CallAt(c, 0x0011D640, 0x004B6B0D);  // 004B6B08 call 0x0011D640
loc_004B6B0D:
    LoadSS(c, 0, R32(0x922EB8u));  // 004B6B0D movss xmm0, dword ptr [0x00922EB8]
    LoadSS(c, 1, R32(c.esp + 0x8Cu));  // 004B6B15 movss xmm1, dword ptr [esp+0x8C]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 004B6B21 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 004B6B25 movss [esp+0x0C], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 004B6B2B movss [esp+0x10], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 004B6B31 movss [esp+0x14], xmm0
    if (EvenParity(ua & ub)) goto loc_004B6B61;  // 004B6B37 jp 0x004B6B61
    LoadSS(c, 1, R32(c.esp + 0x90u));  // 004B6B39 movss xmm1, dword ptr [esp+0x90]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 004B6B45 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_004B6B61;  // 004B6B49 jp 0x004B6B61
    LoadSS(c, 1, R32(c.esp + 0x94u));  // 004B6B4B movss xmm1, dword ptr [esp+0x94]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 004B6B57 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_004B6BF3;  // 004B6B5B jnp 0x004B6BF3
loc_004B6B61:
    c.edi = R32(c.esp + 0x84u);  // 004B6B61 mov edi, [esp+0x84]
    c.ecx = c.esp + 0x3Cu;  // 004B6B68 lea ecx, [esp+0x3C]
    Push(c, c.edi);  // 004B6B6C push edi
    Push(c, c.ecx);  // 004B6B6D push ecx
    CallAt(c, R32(0x922B20u), 0x004B6B74);  // 004B6B6E call [0x00922B20]
    c.edx = R32(c.eax);  // 004B6B74 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 004B6B76 mov ecx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.edx);  // 004B6B79 mov [esp+0x2C], edx
    c.edx = R32(c.eax + 0x8u);  // 004B6B7D mov edx, [eax+0x08]
    LoadSS(c, 2, R32(c.esp + 0x2Cu));  // 004B6B80 movss xmm2, dword ptr [esp+0x2C]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0x94u));  // 004B6B86 addss xmm2, [esp+0x94]
    W32(c.esp + 0x30u, c.ecx);  // 004B6B8F mov [esp+0x30], ecx
    LoadSS(c, 1, R32(c.esp + 0x30u));  // 004B6B93 movss xmm1, dword ptr [esp+0x30]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x98u));  // 004B6B99 addss xmm1, [esp+0x98]
    W32(c.esp + 0x34u, c.edx);  // 004B6BA2 mov [esp+0x34], edx
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 004B6BA6 movss xmm0, dword ptr [esp+0x34]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x9Cu));  // 004B6BAC addss xmm0, [esp+0x9C]
    W32(c.esp + 0x94u, c.xmm[2].u[0]);  // 004B6BB5 movss [esp+0x94], xmm2
    c.eax = R32(c.esp + 0x94u);  // 004B6BBE mov eax, [esp+0x94]
    W32(c.esp + 0x98u, c.xmm[1].u[0]);  // 004B6BC5 movss [esp+0x98], xmm1
    c.ecx = R32(c.esp + 0x98u);  // 004B6BCE mov ecx, [esp+0x98]
    W32(c.esp + 0x9Cu, c.xmm[0].u[0]);  // 004B6BD5 movss [esp+0x9C], xmm0
    c.edx = R32(c.esp + 0x9Cu);  // 004B6BDE mov edx, [esp+0x9C]
    W32(c.esp + 0x14u, c.eax);  // 004B6BE5 mov [esp+0x14], eax
    W32(c.esp + 0x18u, c.ecx);  // 004B6BE9 mov [esp+0x18], ecx
    W32(c.esp + 0x1Cu, c.edx);  // 004B6BED mov [esp+0x1C], edx
    goto loc_004B6C1D;  // 004B6BF1 jmp 0x004B6C1D
loc_004B6BF3:
    c.edi = R32(c.esp + 0x84u);  // 004B6BF3 mov edi, [esp+0x84]
    c.eax = c.esp + 0x8Cu;  // 004B6BFA lea eax, [esp+0x8C]
    Push(c, c.edi);  // 004B6C01 push edi
    Push(c, c.eax);  // 004B6C02 push eax
    CallAt(c, R32(0x922B20u), 0x004B6C09);  // 004B6C03 call [0x00922B20]
    c.ecx = R32(c.eax);  // 004B6C09 mov ecx, [eax]
    W32(c.esp + 0x14u, c.ecx);  // 004B6C0B mov [esp+0x14], ecx
    c.edx = R32(c.eax + 0x4u);  // 004B6C0F mov edx, [eax+0x04]
    W32(c.esp + 0x18u, c.edx);  // 004B6C12 mov [esp+0x18], edx
    c.eax = R32(c.eax + 0x8u);  // 004B6C16 mov eax, [eax+0x08]
    W32(c.esp + 0x1Cu, c.eax);  // 004B6C19 mov [esp+0x1C], eax
loc_004B6C1D:
    LoadSS(c, 0, R32(0x922EB8u));  // 004B6C1D movss xmm0, dword ptr [0x00922EB8]
    c.esp = c.esp + 0x8u;  // 004B6C25 add esp, 0x08
    Push(c, c.ebx);  // 004B6C28 push ebx
    c.ecx = c.esp + 0x6Cu;  // 004B6C29 lea ecx, [esp+0x6C]
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 004B6C2D movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 004B6C33 movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 004B6C39 movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.ebx);  // 004B6C3F mov [esp+0x5C], ebx
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 004B6C43 movss [esp+0x60], xmm0
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 004B6C49 movss [esp+0x64], xmm0
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 004B6C4F movss [esp+0x68], xmm0
    CallAt(c, 0x0011D5D0, 0x004B6C5A);  // 004B6C55 call 0x0011D5D0
    Push(c, c.esi);  // 004B6C5A push esi
    Push(c, c.ebx);  // 004B6C5B push ebx
    c.ecx = c.esp + 0x14u;  // 004B6C5C lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 004B6C60 push ecx
    c.edx = c.esp + 0x24u;  // 004B6C61 lea edx, [esp+0x24]
    Push(c, c.edx);  // 004B6C65 push edx
    c.eax = c.esp + 0x58u;  // 004B6C66 lea eax, [esp+0x58]
    Push(c, c.eax);  // 004B6C6A push eax
    W8(c.esp + 0x88u, uint8_t(0x2u));  // 004B6C6B mov byte ptr [esp+0x88], 0x02
    CallAt(c, R32(0x922414u), 0x004B6C79);  // 004B6C73 call [0x00922414]
    c.ecx = R32(c.esp + 0x60u);  // 004B6C79 mov ecx, [esp+0x60]
    c.edx = R32(c.esp + 0x64u);  // 004B6C7D mov edx, [esp+0x64]
    c.eax = R32(c.esp + 0x68u);  // 004B6C81 mov eax, [esp+0x68]
    W32(c.esp + 0x44u, c.ecx);  // 004B6C85 mov [esp+0x44], ecx
    c.ecx = c.esp + 0x50u;  // 004B6C89 lea ecx, [esp+0x50]
    Push(c, c.edi);  // 004B6C8D push edi
    Push(c, c.ecx);  // 004B6C8E push ecx
    W32(c.esp + 0x50u, c.edx);  // 004B6C8F mov [esp+0x50], edx
    W32(c.esp + 0x54u, c.eax);  // 004B6C93 mov [esp+0x54], eax
    CallAt(c, R32(0x922B20u), 0x004B6C9D);  // 004B6C97 call [0x00922B20]
    c.edx = R32(c.eax);  // 004B6C9D mov edx, [eax]
    W32(c.esp + 0xA8u, c.edx);  // 004B6C9F mov [esp+0xA8], edx
    c.ecx = R32(c.eax + 0x4u);  // 004B6CA6 mov ecx, [eax+0x04]
    W32(c.esp + 0xACu, c.ecx);  // 004B6CA9 mov [esp+0xAC], ecx
    c.edx = R32(c.eax + 0x8u);  // 004B6CB0 mov edx, [eax+0x08]
    c.eax = c.esp + 0xA8u;  // 004B6CB3 lea eax, [esp+0xA8]
    Push(c, c.eax);  // 004B6CBA push eax
    c.ecx = c.esp + 0x50u;  // 004B6CBB lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 004B6CBF push ecx
    W32(c.esp + 0xB8u, c.edx);  // 004B6CC0 mov [esp+0xB8], edx
    CallAt(c, R32(0x922268u), 0x004B6CCD);  // 004B6CC7 call [0x00922268]
    x87_push(c, double(F(0x83EBF0u)));  // 004B6CCD fld [0x0083EBF0]
    c.esi = R32(c.esp + 0xA0u);  // 004B6CD3 mov esi, [esp+0xA0]
    c.esp = c.esp + 0x24u;  // 004B6CDA add esp, 0x24
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 004B6CDD fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 004B6CDF fstp st0
    c.ecx = c.esp + 0x68u;  // 004B6CE1 lea ecx, [esp+0x68]
    W8(c.esp + 0x74u, uint8_t((c.ebx & 0xFF)));  // 004B6CE5 mov byte ptr [esp+0x74], bl
    if (da > db) {  // 004B6CE9 jbe 0x004B6CF0
        W8(c.esi, uint8_t(0x1u));  // 004B6CEB mov byte ptr [esi], 0x01
        goto loc_004B6CF2;  // 004B6CEE jmp 0x004B6CF2
    }
    W8(c.esi, uint8_t((c.ebx & 0xFF)));  // 004B6CF0 mov byte ptr [esi], bl
loc_004B6CF2:
    CallAt(c, 0x0011D640, 0x004B6CF7);  // 004B6CF2 call 0x0011D640
    c.ecx = c.esp + 0x88u;  // 004B6CF7 lea ecx, [esp+0x88]
    W32(c.esp + 0x74u, 0xFFFFFFFFu);  // 004B6CFE mov dword ptr [esp+0x74], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004B6D0B);  // 004B6D06 call 0x0011D640
    c.ecx = R32(c.esp + 0x6Cu);  // 004B6D0B mov ecx, [esp+0x6C]
    c.edi = Pop(c);  // 004B6D0F pop edi
    c.eax = c.esi;  // 004B6D10 mov eax, esi
    c.esi = Pop(c);  // 004B6D12 pop esi
    W32(c.fs_base, c.ecx);  // 004B6D13 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004B6D1A pop ebx
    c.esp = c.esp + 0x6Cu;  // 004B6D1B add esp, 0x6C
    return Ret(c);  // 004B6D1E ret
}

// BroLvl_tunisia_LoadEventVehicleSets (004B70A0): the vehicle sets tunisia_event6 and tunisia_event8 loaded (0x922494); the texts tunisia_event6, tunisia_event8; calls ScriptString_FromText, ScriptString_Release; the script interface's 0x922494; an SEH frame
void BroLvl_tunisia_LoadEventVehicleSets(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004B70A0 push 0xFFFFFFFF
    Push(c, 0x343882u);  // 004B70A2 push 0x343882
    c.eax = R32(c.fs_base);  // 004B70A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004B70AD push eax
    W32(c.fs_base, c.esp);  // 004B70AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 004B70B5 sub esp, 0x08
    Push(c, 0x7FD4A0u);  // 004B70B8 push 0x7FD4A0
    c.ecx = c.esp + 0x4u;  // 004B70BD lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x004B70C6);  // 004B70C1 call 0x0011EB50
    c.eax = c.esp;  // 004B70C6 lea eax, [esp]
    Push(c, c.eax);  // 004B70C9 push eax
    W32(c.esp + 0x14u, 0x0u);  // 004B70CA mov dword ptr [esp+0x14], 0x00
    CallAt(c, R32(0x922494u), 0x004B70D8);  // 004B70D2 call [0x00922494]
    c.ecx = R32(0x921D6Cu);  // 004B70D8 mov ecx, [0x00921D6C]
    W32(c.ecx + 0x8B8u, c.eax);  // 004B70DE mov [ecx+0x8B8], eax
    c.esp = c.esp + 0x4u;  // 004B70E4 add esp, 0x04
    c.ecx = c.esp;  // 004B70E7 lea ecx, [esp]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 004B70EA mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004B70F7);  // 004B70F2 call 0x0011D640
    Push(c, 0x7FD490u);  // 004B70F7 push 0x7FD490
    c.ecx = c.esp + 0x8u;  // 004B70FC lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x004B7105);  // 004B7100 call 0x0011EB50
    c.edx = c.esp + 0x4u;  // 004B7105 lea edx, [esp+0x04]
    Push(c, c.edx);  // 004B7109 push edx
    W32(c.esp + 0x14u, 0x1u);  // 004B710A mov dword ptr [esp+0x14], 0x01
    CallAt(c, R32(0x922494u), 0x004B7118);  // 004B7112 call [0x00922494]
    c.ecx = R32(0x921D6Cu);  // 004B7118 mov ecx, [0x00921D6C]
    W32(c.ecx + 0x898u, c.eax);  // 004B711E mov [ecx+0x898], eax
    c.esp = c.esp + 0x4u;  // 004B7124 add esp, 0x04
    c.ecx = c.esp + 0x4u;  // 004B7127 lea ecx, [esp+0x04]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 004B712B mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004B7138);  // 004B7133 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 004B7138 mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 004B713C mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 004B7143 add esp, 0x14
    return Ret(c);  // 004B7146 ret
}

// BroLvl_tunisia_CallSlot9224A4_A (004B7150): a piece of FUN_004b70a0 (+0xB0); a piece of FUN_004b70a0: the script interface's 0x9224A4; the script interface's 0x9224A4
void BroLvl_tunisia_CallSlot9224A4_A(X86Context& c) {
    c.eax = R32(0x921D6Cu);  // 004B7150 mov eax, [0x00921D6C]
    c.ecx = R32(c.eax + 0x8B8u);  // 004B7155 mov ecx, [eax+0x8B8]
    Push(c, 0x0u);  // 004B715B push 0x00
    Push(c, c.ecx);  // 004B715D push ecx
    CallAt(c, R32(0x9224A4u), 0x004B7164);  // 004B715E call [0x009224A4]
    c.esp = c.esp + 0x8u;  // 004B7164 add esp, 0x08
    return Ret(c);  // 004B7167 ret
}

// BroLvl_tunisia_CallSlot9224A4_B (004B7170): a piece of FUN_004b70a0 (+0xD0); a piece of FUN_004b70a0: the script interface's 0x9224A4; the script interface's 0x9224A4
void BroLvl_tunisia_CallSlot9224A4_B(X86Context& c) {
    c.eax = R32(0x921D6Cu);  // 004B7170 mov eax, [0x00921D6C]
    c.ecx = R32(c.eax + 0x8B8u);  // 004B7175 mov ecx, [eax+0x8B8]
    Push(c, 0xBF800000u);  // 004B717B push 0xBF800000
    Push(c, c.ecx);  // 004B7180 push ecx
    CallAt(c, R32(0x9224A4u), 0x004B7187);  // 004B7181 call [0x009224A4]
    c.esp = c.esp + 0x8u;  // 004B7187 add esp, 0x08
    return Ret(c);  // 004B718A ret
}

// BroLvl_tunisia_CallSlot9224A0 (004B7190): the script interface's 0x9224A0; the script interface's 0x9224A0
void BroLvl_tunisia_CallSlot9224A0(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x921D6Cu);  // 004B7190 mov eax, [0x00921D6C]
    c.eax = R32(c.eax + 0x8B8u);  // 004B7195 mov eax, [eax+0x8B8]
    Push(c, c.eax);  // 004B719B push eax
    CallAt(c, R32(0x9224A0u), 0x004B71A2);  // 004B719C call [0x009224A0]
    c.esp = c.esp + 0x4u;  // 004B71A2 add esp, 0x04
    ua = (c.eax & 0xFF);
    c.eax = R32(c.esp + 0x4u);  // 004B71A7 mov eax, [esp+0x04]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 004B71AB setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 004B71AE mov byte ptr [eax], cl
    return Ret(c);  // 004B71B0 ret
}

// BroLvl_tunisia_CallSlot9224A4_C (004B71F0): a piece of FUN_004b7190 (+0x60); the script interface's 0x9224A4; the script interface's 0x9224A4
void BroLvl_tunisia_CallSlot9224A4_C(X86Context& c) {
    c.eax = R32(0x921D6Cu);  // 004B71F0 mov eax, [0x00921D6C]
    c.ecx = R32(c.eax + 0x898u);  // 004B71F5 mov ecx, [eax+0x898]
    Push(c, 0xBF800000u);  // 004B71FB push 0xBF800000
    Push(c, c.ecx);  // 004B7200 push ecx
    CallAt(c, R32(0x9224A4u), 0x004B7207);  // 004B7201 call [0x009224A4]
    c.esp = c.esp + 0x8u;  // 004B7207 add esp, 0x08
    return Ret(c);  // 004B720A ret
}

// BroLvl_tunisia_CallSlot9224A0_B (004B7210): a piece of FUN_004b7190 (+0x80); the script interface's 0x9224A0; the script interface's 0x9224A0
void BroLvl_tunisia_CallSlot9224A0_B(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x921D6Cu);  // 004B7210 mov eax, [0x00921D6C]
    c.eax = R32(c.eax + 0x898u);  // 004B7215 mov eax, [eax+0x898]
    Push(c, c.eax);  // 004B721B push eax
    CallAt(c, R32(0x9224A0u), 0x004B7222);  // 004B721C call [0x009224A0]
    c.esp = c.esp + 0x4u;  // 004B7222 add esp, 0x04
    ua = (c.eax & 0xFF);
    c.eax = R32(c.esp + 0x4u);  // 004B7227 mov eax, [esp+0x04]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 004B722B setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 004B722E mov byte ptr [eax], cl
    return Ret(c);  // 004B7230 ret
}

// BroLvl_tunisia_GetTargetNode (004B7240): (out, ent) the node named by the entity's target (ScrHandle_GetString2AE8) found by targetname (0x9221D0); the texts targetname; calls ScrHandle_GetString2AE8, ScriptString_Release, ScriptString_FromText; the script interface's 0x9221D0; an SEH frame
void BroLvl_tunisia_GetTargetNode(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 004B7240 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 004B7246 push 0xFFFFFFFF
    Push(c, 0x34389Cu);  // 004B7248 push 0x34389C
    Push(c, c.eax);  // 004B724D push eax
    W32(c.fs_base, c.esp);  // 004B724E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 004B7255 sub esp, 0x0C
    Push(c, c.ebx);  // 004B7258 push ebx
    c.eax = c.esp + 0x8u;  // 004B7259 lea eax, [esp+0x08]
    Push(c, c.eax);  // 004B725D push eax
    c.ecx = c.esp + 0x2Cu;  // 004B725E lea ecx, [esp+0x2C]
    CallAt(c, 0x00119BE0, 0x004B7267);  // 004B7262 call 0x00119BE0
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x8u;  // 004B726A lea ecx, [esp+0x08]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 004B726E setnz bl
    CallAt(c, 0x0011D640, 0x004B7276);  // 004B7271 call 0x0011D640
    ua = (c.ebx & 0xFF);
    c.ebx = Pop(c);  // 004B7278 pop ebx
    if (ua != 0) {  // 004B7279 jz 0x004B72EF
        Push(c, c.esi);  // 004B727B push esi
        Push(c, 0x82DDA8u);  // 004B727C push 0x82DDA8
        c.ecx = c.esp + 0x8u;  // 004B7281 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x004B728A);  // 004B7285 call 0x0011EB50
        c.ecx = c.esp + 0xCu;  // 004B728A lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 004B728E push ecx
        c.ecx = c.esp + 0x2Cu;  // 004B728F lea ecx, [esp+0x2C]
        W32(c.esp + 0x1Cu, 0x0u);  // 004B7293 mov dword ptr [esp+0x1C], 0x00
        CallAt(c, 0x00119BE0, 0x004B72A0);  // 004B729B call 0x00119BE0
        Push(c, 0x0u);  // 004B72A0 push 0x00
        Push(c, 0x0u);  // 004B72A2 push 0x00
        c.edx = c.esp + 0xCu;  // 004B72A4 lea edx, [esp+0x0C]
        Push(c, c.edx);  // 004B72A8 push edx
        Push(c, c.eax);  // 004B72A9 push eax
        W8(c.esp + 0x28u, uint8_t(0x1u));  // 004B72AA mov byte ptr [esp+0x28], 0x01
        CallAt(c, R32(0x9221D0u), 0x004B72B5);  // 004B72AF call [0x009221D0]
        c.esp = c.esp + 0x10u;  // 004B72B5 add esp, 0x10
        c.ecx = c.esp + 0xCu;  // 004B72B8 lea ecx, [esp+0x0C]
        c.esi = c.eax;  // 004B72BC mov esi, eax
        W8(c.esp + 0x18u, uint8_t(0x0u));  // 004B72BE mov byte ptr [esp+0x18], 0x00
        CallAt(c, 0x0011D640, 0x004B72C8);  // 004B72C3 call 0x0011D640
        c.ecx = c.esp + 0x4u;  // 004B72C8 lea ecx, [esp+0x04]
        W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 004B72CC mov dword ptr [esp+0x18], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x004B72D9);  // 004B72D4 call 0x0011D640
        c.eax = R32(c.esp + 0x20u);  // 004B72D9 mov eax, [esp+0x20]
        W32(c.eax, c.esi);  // 004B72DD mov [eax], esi
        c.esi = Pop(c);  // 004B72DF pop esi
        c.ecx = R32(c.esp + 0xCu);  // 004B72E0 mov ecx, [esp+0x0C]
        W32(c.fs_base, c.ecx);  // 004B72E4 mov fs:[0x00000000], ecx
        c.esp = c.esp + 0x18u;  // 004B72EB add esp, 0x18
        return Ret(c);  // 004B72EE ret
    }
    c.eax = R32(c.esp + 0x1Cu);  // 004B72EF mov eax, [esp+0x1C]
    c.ecx = R32(c.esp + 0xCu);  // 004B72F3 mov ecx, [esp+0x0C]
    W32(c.eax, 0xFFFFFFFFu);  // 004B72F7 mov dword ptr [eax], 0xFFFFFFFF
    W32(c.fs_base, c.ecx);  // 004B72FD mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x18u;  // 004B7304 add esp, 0x18
    return Ret(c);  // 004B7307 ret
}

// BroLvl_tunisia_SendToTargetNode (004B7310): the node named by the entity's string found by targetname (0x9221D0) and passed to 0x92297C; the texts targetname; calls ScrHandle_GetString2B48, ScriptString_Release, ScriptString_FromText; the script interface's 0x9221D0, 0x92297C; an SEH frame
void BroLvl_tunisia_SendToTargetNode(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 004B7310 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 004B7316 push 0xFFFFFFFF
    Push(c, 0x3438B6u);  // 004B7318 push 0x3438B6
    Push(c, c.eax);  // 004B731D push eax
    W32(c.fs_base, c.esp);  // 004B731E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 004B7325 sub esp, 0x08
    Push(c, c.ebx);  // 004B7328 push ebx
    c.eax = c.esp + 0x4u;  // 004B7329 lea eax, [esp+0x04]
    Push(c, c.eax);  // 004B732D push eax
    c.ecx = c.esp + 0x24u;  // 004B732E lea ecx, [esp+0x24]
    CallAt(c, 0x00119E50, 0x004B7337);  // 004B7332 call 0x00119E50
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x4u;  // 004B733A lea ecx, [esp+0x04]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 004B733E setnz bl
    CallAt(c, 0x0011D640, 0x004B7346);  // 004B7341 call 0x0011D640
    ua = (c.ebx & 0xFF);
    c.ebx = Pop(c);  // 004B7348 pop ebx
    if (ua != 0) {  // 004B7349 jz 0x004B73F7
        Push(c, c.esi);  // 004B734F push esi
        Push(c, 0x82DDA8u);  // 004B7350 push 0x82DDA8
        c.ecx = c.esp + 0x8u;  // 004B7355 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x004B735E);  // 004B7359 call 0x0011EB50
        c.ecx = c.esp + 0x8u;  // 004B735E lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 004B7362 push ecx
        c.ecx = c.esp + 0x24u;  // 004B7363 lea ecx, [esp+0x24]
        W32(c.esp + 0x18u, 0x0u);  // 004B7367 mov dword ptr [esp+0x18], 0x00
        CallAt(c, 0x00119E50, 0x004B7374);  // 004B736F call 0x00119E50
        Push(c, 0x0u);  // 004B7374 push 0x00
        Push(c, 0x0u);  // 004B7376 push 0x00
        c.edx = c.esp + 0xCu;  // 004B7378 lea edx, [esp+0x0C]
        Push(c, c.edx);  // 004B737C push edx
        Push(c, c.eax);  // 004B737D push eax
        W8(c.esp + 0x24u, uint8_t(0x1u));  // 004B737E mov byte ptr [esp+0x24], 0x01
        CallAt(c, R32(0x9221D0u), 0x004B7389);  // 004B7383 call [0x009221D0]
        c.esp = c.esp + 0x10u;  // 004B7389 add esp, 0x10
        c.ecx = c.esp + 0x8u;  // 004B738C lea ecx, [esp+0x08]
        c.esi = c.eax;  // 004B7390 mov esi, eax
        W8(c.esp + 0x14u, uint8_t(0x0u));  // 004B7392 mov byte ptr [esp+0x14], 0x00
        CallAt(c, 0x0011D640, 0x004B739C);  // 004B7397 call 0x0011D640
        c.ecx = c.esp + 0x4u;  // 004B739C lea ecx, [esp+0x04]
        W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 004B73A0 mov dword ptr [esp+0x14], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x004B73AD);  // 004B73A8 call 0x0011D640
        if (c.esi != 0xFFFFFFFFu) {  // 004B73B0 jz 0x004B73DD
            Push(c, 0x1u);  // 004B73B2 push 0x01
            Push(c, 0xED6F4F3Du);  // 004B73B4 push 0xED6F4F3D
            Push(c, c.esi);  // 004B73B9 push esi
            CallAt(c, R32(0x92297Cu), 0x004B73C0);  // 004B73BA call [0x0092297C]
            c.eax = R32(c.esp + 0x28u);  // 004B73C0 mov eax, [esp+0x28]
            c.esp = c.esp + 0xCu;  // 004B73C4 add esp, 0x0C
            W32(c.eax, 0x1u);  // 004B73C7 mov dword ptr [eax], 0x01
            c.esi = Pop(c);  // 004B73CD pop esi
            c.ecx = R32(c.esp + 0x8u);  // 004B73CE mov ecx, [esp+0x08]
            W32(c.fs_base, c.ecx);  // 004B73D2 mov fs:[0x00000000], ecx
            c.esp = c.esp + 0x14u;  // 004B73D9 add esp, 0x14
            return Ret(c);  // 004B73DC ret
        }
        c.eax = R32(c.esp + 0x1Cu);  // 004B73DD mov eax, [esp+0x1C]
        W32(c.eax, 0x0u);  // 004B73E1 mov dword ptr [eax], 0x00
        c.esi = Pop(c);  // 004B73E7 pop esi
        c.ecx = R32(c.esp + 0x8u);  // 004B73E8 mov ecx, [esp+0x08]
        W32(c.fs_base, c.ecx);  // 004B73EC mov fs:[0x00000000], ecx
        c.esp = c.esp + 0x14u;  // 004B73F3 add esp, 0x14
        return Ret(c);  // 004B73F6 ret
    }
    c.eax = R32(c.esp + 0x18u);  // 004B73F7 mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x8u);  // 004B73FB mov ecx, [esp+0x08]
    W32(c.eax, 0x0u);  // 004B73FF mov dword ptr [eax], 0x00
    W32(c.fs_base, c.ecx);  // 004B7405 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 004B740C add esp, 0x14
    return Ret(c);  // 004B740F ret
}

// BroLvl_tunisia_SendToDkramer28 (004B76E0): the node dkramer_28 found (0x9221D0) and passed to 0x92297C; the texts targetname, dkramer_28; calls ScriptString_FromText, ScriptString_Release; the script interface's 0x92297C, 0x9221D0; an SEH frame
void BroLvl_tunisia_SendToDkramer28(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004B76E0 push 0xFFFFFFFF
    Push(c, 0x3438FCu);  // 004B76E2 push 0x3438FC
    c.eax = R32(c.fs_base);  // 004B76E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004B76ED push eax
    W32(c.fs_base, c.esp);  // 004B76EE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 004B76F5 sub esp, 0x08
    c.eax = R32(c.esp + 0x1Cu);  // 004B76F8 mov eax, [esp+0x1C]
    Push(c, c.esi);  // 004B76FC push esi
    Push(c, 0x1u);  // 004B76FD push 0x01
    Push(c, 0xFEFDB41Bu);  // 004B76FF push 0xFEFDB41B
    Push(c, c.eax);  // 004B7704 push eax
    CallAt(c, R32(0x92297Cu), 0x004B770B);  // 004B7705 call [0x0092297C]
    c.esp = c.esp + 0xCu;  // 004B770B add esp, 0x0C
    Push(c, 0x82DDA8u);  // 004B770E push 0x82DDA8
    c.ecx = c.esp + 0xCu;  // 004B7713 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004B771C);  // 004B7717 call 0x0011EB50
    Push(c, 0x7FD4C0u);  // 004B771C push 0x7FD4C0
    c.ecx = c.esp + 0x8u;  // 004B7721 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, 0x0u);  // 004B7725 mov dword ptr [esp+0x18], 0x00
    CallAt(c, 0x0011EB50, 0x004B7732);  // 004B772D call 0x0011EB50
    Push(c, 0x0u);  // 004B7732 push 0x00
    Push(c, 0x0u);  // 004B7734 push 0x00
    c.ecx = c.esp + 0x10u;  // 004B7736 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004B773A push ecx
    c.edx = c.esp + 0x10u;  // 004B773B lea edx, [esp+0x10]
    Push(c, c.edx);  // 004B773F push edx
    W8(c.esp + 0x24u, uint8_t(0x1u));  // 004B7740 mov byte ptr [esp+0x24], 0x01
    CallAt(c, R32(0x9221D0u), 0x004B774B);  // 004B7745 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 004B774B add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 004B774E lea ecx, [esp+0x04]
    c.esi = c.eax;  // 004B7752 mov esi, eax
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 004B7754 mov byte ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D640, 0x004B775E);  // 004B7759 call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 004B775E lea ecx, [esp+0x08]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 004B7762 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004B776F);  // 004B776A call 0x0011D640
    Push(c, 0x1u);  // 004B776F push 0x01
    Push(c, 0xFEFDB41Bu);  // 004B7771 push 0xFEFDB41B
    Push(c, c.esi);  // 004B7776 push esi
    CallAt(c, R32(0x92297Cu), 0x004B777D);  // 004B7777 call [0x0092297C]
    Push(c, 0x2u);  // 004B777D push 0x02
    Push(c, 0x37FF641Au);  // 004B777F push 0x37FF641A
    Push(c, c.esi);  // 004B7784 push esi
    CallAt(c, R32(0x92297Cu), 0x004B778B);  // 004B7785 call [0x0092297C]
    c.ecx = R32(c.esp + 0x24u);  // 004B778B mov ecx, [esp+0x24]
    c.esp = c.esp + 0x18u;  // 004B778F add esp, 0x18
    c.esi = Pop(c);  // 004B7792 pop esi
    W32(c.fs_base, c.ecx);  // 004B7793 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 004B779A add esp, 0x14
    return Ret(c);  // 004B779D ret
}

// BroLvl_tunisia_NotifyDefault70C2E5BB (004B7930): 0x9221A4 with the entity's field 0x70C2E5BB; calls ScrField_Default_70C2E5BB; the script interface's 0x9221A4
void BroLvl_tunisia_NotifyDefault70C2E5BB(X86Context& c) {
    Push(c, c.esi);  // 004B7930 push esi
    c.esi = R32(c.esp + 0x8u);  // 004B7931 mov esi, [esp+0x08]
    Push(c, c.ecx);  // 004B7935 push ecx
    c.eax = c.esp;  // 004B7936 mov eax, esp
    W32(c.eax, c.esi);  // 004B7938 mov [eax], esi
    CallAt(c, 0x0012B360, 0x004B793F);  // 004B793A call 0x0012B360
    c.ecx = R32(0x922EBCu);  // 004B793F mov ecx, [0x00922EBC]
    Push(c, 0x6B6FE7FAu);  // 004B7945 push 0x6B6FE7FA
    Push(c, c.esi);  // 004B794A push esi
    W32(c.eax, c.ecx);  // 004B794B mov [eax], ecx
    CallAt(c, R32(0x9221A4u), 0x004B7953);  // 004B794D call [0x009221A4]
    c.esp = c.esp + 0xCu;  // 004B7953 add esp, 0x0C
    c.esi = Pop(c);  // 004B7956 pop esi
    return Ret(c);  // 004B7957 ret
}

// BroLvl_tunisia_PlayBuildingExplodeSounds (004B8370): the texts exp_bldg_b, building_explo; calls ScriptString_FromText, ScriptString_Release; the script interface's 0x9221C4, 0x922214, 0x9221DC; an SEH frame
void BroLvl_tunisia_PlayBuildingExplodeSounds(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004B8370 push 0xFFFFFFFF
    Push(c, 0x34398Cu);  // 004B8372 push 0x34398C
    c.eax = R32(c.fs_base);  // 004B8377 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004B837D push eax
    W32(c.fs_base, c.esp);  // 004B837E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004B8385 push ecx
    Push(c, c.esi);  // 004B8386 push esi
    Push(c, 0x0u);  // 004B8387 push 0x00
    Push(c, 0x0u);  // 004B8389 push 0x00
    Push(c, 0x0u);  // 004B838B push 0x00
    c.eax = c.esp + 0x24u;  // 004B838D lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 004B8391 push 0xD786B4C
    Push(c, c.eax);  // 004B8396 push eax
    W32(c.esp + 0x24u, 0x0u);  // 004B8397 mov dword ptr [esp+0x24], 0x00
    CallAt(c, R32(0x9221C4u), 0x004B83A5);  // 004B839F call [0x009221C4]
    c.esi = c.eax;  // 004B83A5 mov esi, eax
    Push(c, c.esi);  // 004B83A7 push esi
    CallAt(c, R32(0x922214u), 0x004B83AE);  // 004B83A8 call [0x00922214]
    c.esp = c.esp + 0x18u;  // 004B83AE add esp, 0x18
    if (c.eax != 0) {  // 004B83B3 jz 0x004B8421
        Push(c, 0x7FD514u);  // 004B83B5 push 0x7FD514
        c.ecx = c.esp + 0x8u;  // 004B83BA lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x004B83C3);  // 004B83BE call 0x0011EB50
        Push(c, 0x0u);  // 004B83C3 push 0x00
        Push(c, 0x0u);  // 004B83C5 push 0x00
        Push(c, 0x0u);  // 004B83C7 push 0x00
        c.ecx = c.esp + 0x10u;  // 004B83C9 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 004B83CD push ecx
        Push(c, c.esi);  // 004B83CE push esi
        W8(c.esp + 0x24u, uint8_t(0x1u));  // 004B83CF mov byte ptr [esp+0x24], 0x01
        CallAt(c, R32(0x9221DCu), 0x004B83DA);  // 004B83D4 call [0x009221DC]
        c.esp = c.esp + 0x14u;  // 004B83DA add esp, 0x14
        c.ecx = c.esp + 0x4u;  // 004B83DD lea ecx, [esp+0x04]
        W8(c.esp + 0x10u, uint8_t(0x0u));  // 004B83E1 mov byte ptr [esp+0x10], 0x00
        CallAt(c, 0x0011D640, 0x004B83EB);  // 004B83E6 call 0x0011D640
        Push(c, 0x7FD504u);  // 004B83EB push 0x7FD504
        c.ecx = c.esp + 0x8u;  // 004B83F0 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x004B83F9);  // 004B83F4 call 0x0011EB50
        Push(c, 0x0u);  // 004B83F9 push 0x00
        Push(c, 0x0u);  // 004B83FB push 0x00
        Push(c, 0x0u);  // 004B83FD push 0x00
        c.edx = c.esp + 0x10u;  // 004B83FF lea edx, [esp+0x10]
        Push(c, c.edx);  // 004B8403 push edx
        Push(c, c.esi);  // 004B8404 push esi
        W8(c.esp + 0x24u, uint8_t(0x2u));  // 004B8405 mov byte ptr [esp+0x24], 0x02
        CallAt(c, R32(0x9221DCu), 0x004B8410);  // 004B840A call [0x009221DC]
        c.esp = c.esp + 0x14u;  // 004B8410 add esp, 0x14
        c.ecx = c.esp + 0x4u;  // 004B8413 lea ecx, [esp+0x04]
        W8(c.esp + 0x10u, uint8_t(0x0u));  // 004B8417 mov byte ptr [esp+0x10], 0x00
        CallAt(c, 0x0011D640, 0x004B8421);  // 004B841C call 0x0011D640
    }
    c.ecx = c.esp + 0x18u;  // 004B8421 lea ecx, [esp+0x18]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 004B8425 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004B8432);  // 004B842D call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 004B8432 mov ecx, [esp+0x08]
    c.esi = Pop(c);  // 004B8436 pop esi
    W32(c.fs_base, c.ecx);  // 004B8437 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 004B843E add esp, 0x10
    return Ret(c);  // 004B8441 ret
}

// BroLvl_tunisia_PlayBarrelImpact (004B8450): the entity found (0x9221C4) and when valid (0x922214) the sound barrel_impact played on it (0x9221DC); the texts barrel_impact; calls ScriptString_FromText, ScriptString_Release; the script interface's 0x9221C4, 0x922214, 0x9221DC; an SEH frame
void BroLvl_tunisia_PlayBarrelImpact(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004B8450 push 0xFFFFFFFF
    Push(c, 0x3439A6u);  // 004B8452 push 0x3439A6
    c.eax = R32(c.fs_base);  // 004B8457 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004B845D push eax
    W32(c.fs_base, c.esp);  // 004B845E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004B8465 push ecx
    Push(c, c.esi);  // 004B8466 push esi
    Push(c, 0x0u);  // 004B8467 push 0x00
    Push(c, 0x0u);  // 004B8469 push 0x00
    Push(c, 0x0u);  // 004B846B push 0x00
    c.eax = c.esp + 0x24u;  // 004B846D lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 004B8471 push 0xD786B4C
    Push(c, c.eax);  // 004B8476 push eax
    W32(c.esp + 0x24u, 0x0u);  // 004B8477 mov dword ptr [esp+0x24], 0x00
    CallAt(c, R32(0x9221C4u), 0x004B8485);  // 004B847F call [0x009221C4]
    c.esi = c.eax;  // 004B8485 mov esi, eax
    Push(c, c.esi);  // 004B8487 push esi
    CallAt(c, R32(0x922214u), 0x004B848E);  // 004B8488 call [0x00922214]
    c.esp = c.esp + 0x18u;  // 004B848E add esp, 0x18
    if (c.eax != 0) {  // 004B8493 jz 0x004B84CB
        Push(c, 0x7FD520u);  // 004B8495 push 0x7FD520
        c.ecx = c.esp + 0x8u;  // 004B849A lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x004B84A3);  // 004B849E call 0x0011EB50
        Push(c, 0x0u);  // 004B84A3 push 0x00
        Push(c, 0x0u);  // 004B84A5 push 0x00
        Push(c, 0x0u);  // 004B84A7 push 0x00
        c.ecx = c.esp + 0x10u;  // 004B84A9 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 004B84AD push ecx
        Push(c, c.esi);  // 004B84AE push esi
        W8(c.esp + 0x24u, uint8_t(0x1u));  // 004B84AF mov byte ptr [esp+0x24], 0x01
        CallAt(c, R32(0x9221DCu), 0x004B84BA);  // 004B84B4 call [0x009221DC]
        c.esp = c.esp + 0x14u;  // 004B84BA add esp, 0x14
        c.ecx = c.esp + 0x4u;  // 004B84BD lea ecx, [esp+0x04]
        W8(c.esp + 0x10u, uint8_t(0x0u));  // 004B84C1 mov byte ptr [esp+0x10], 0x00
        CallAt(c, 0x0011D640, 0x004B84CB);  // 004B84C6 call 0x0011D640
    }
    c.ecx = c.esp + 0x18u;  // 004B84CB lea ecx, [esp+0x18]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 004B84CF mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004B84DC);  // 004B84D7 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 004B84DC mov ecx, [esp+0x08]
    c.esi = Pop(c);  // 004B84E0 pop esi
    W32(c.fs_base, c.ecx);  // 004B84E1 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 004B84E8 add esp, 0x10
    return Ret(c);  // 004B84EB ret
}

// BroLvl_tunisia_GenericExploder_Tail (004B8960): a piece of Bro_tunisia_utility__GenericExploder (+0xE0); 0x922B90 and 0x922338 on the exploder; the script interface's 0x922B90, 0x922338
void BroLvl_tunisia_GenericExploder_Tail(X86Context& c) {
    c.eax = R32(0x921D6Cu);  // 004B8960 mov eax, [0x00921D6C]
    c.ecx = R32(c.eax + 0x6ECu);  // 004B8965 mov ecx, [eax+0x6EC]
    Push(c, c.ecx);  // 004B896B push ecx
    CallAt(c, R32(0x922B90u), 0x004B8972);  // 004B896C call [0x00922B90]
    Push(c, c.eax);  // 004B8972 push eax
    Push(c, 0x1652652Au);  // 004B8973 push 0x1652652A
    CallAt(c, R32(0x922338u), 0x004B897E);  // 004B8978 call [0x00922338]
    c.esp = c.esp + 0xCu;  // 004B897E add esp, 0x0C
    return Ret(c);  // 004B8981 ret
}

// Bro_tunisia_utility__PrintBlockadeTextBack (004B8D90): the texts tunisia_utility::PrintBlockadeTextBack; calls Scr_HashName; the script interface's 0x9221C0, 0x922364
void Bro_tunisia_utility__PrintBlockadeTextBack(X86Context& c) {
    Push(c, c.ecx);  // 004B8D90 push ecx
    c.eax = c.esp;  // 004B8D91 lea eax, [esp]
    Push(c, 0x7FD630u);  // 004B8D94 push 0x7FD630
    Push(c, c.eax);  // 004B8D99 push eax
    CallAt(c, 0x0011D890, 0x004B8D9F);  // 004B8D9A call 0x0011D890
    c.eax = R32(c.eax);  // 004B8D9F mov eax, [eax]
    c.ecx = R32(c.esp + 0x10u);  // 004B8DA1 mov ecx, [esp+0x10]
    Push(c, c.eax);  // 004B8DA5 push eax
    Push(c, 0xE2A210CFu);  // 004B8DA6 push 0xE2A210CF
    Push(c, c.ecx);  // 004B8DAB push ecx
    CallAt(c, R32(0x9221C0u), 0x004B8DB2);  // 004B8DAC call [0x009221C0]
    Push(c, 0xEA09271Eu);  // 004B8DB2 push 0xEA09271E
    CallAt(c, R32(0x922364u), 0x004B8DBD);  // 004B8DB7 call [0x00922364]
    c.esp = c.esp + 0x1Cu;  // 004B8DBD add esp, 0x1C
    return Ret(c);  // 004B8DC0 ret
}

// LevelScript_tunisia_AnimHandles_oran_halftrack_gunner (004B94D0): (key in ecx, out* in eax, value in edx) the oran_halftrack_gunner anim handle table of tunisia
void LevelScript_tunisia_AnimHandles_oran_halftrack_gunner(X86Context& c) {
    if (c.ecx != 0x39402D4Eu) {  // 004B94D6 jz 0x004B9521
        if (c.ecx != 0x3D02BA6Au) {  // 004B94DE jz 0x004B9506
            if (c.ecx != 0xCE6510D4u) {  // 004B94E6 jz 0x004B94EB
                c.eax = 0u;  // 004B94E8 xor eax, eax
                return Ret(c);  // 004B94EA ret
            }
            if (c.eax != 0) {  // 004B94ED jz 0x004B94FD
                c.ecx = R32(0x8C7148u);  // 004B94EF mov ecx, [0x008C7148]
                W32(c.eax, c.ecx);  // 004B94F5 mov [eax], ecx
                c.eax = R32(0x8C7148u);  // 004B94F7 mov eax, [0x008C7148]
                return Ret(c);  // 004B94FC ret
            }
            W32(0x8C7148u, c.edx);  // 004B94FD mov [0x008C7148], edx
            c.eax = c.edx;  // 004B9503 mov eax, edx
            return Ret(c);  // 004B9505 ret
        }
        if (c.eax != 0) {  // 004B9508 jz 0x004B9518
            c.edx = R32(0x8C713Cu);  // 004B950A mov edx, [0x008C713C]
            W32(c.eax, c.edx);  // 004B9510 mov [eax], edx
            c.eax = R32(0x8C713Cu);  // 004B9512 mov eax, [0x008C713C]
            return Ret(c);  // 004B9517 ret
        }
        W32(0x8C713Cu, c.edx);  // 004B9518 mov [0x008C713C], edx
        c.eax = c.edx;  // 004B951E mov eax, edx
        return Ret(c);  // 004B9520 ret
    }
    if (c.eax != 0) {  // 004B9523 jz 0x004B9533
        c.ecx = R32(0x8C7154u);  // 004B9525 mov ecx, [0x008C7154]
        W32(c.eax, c.ecx);  // 004B952B mov [eax], ecx
        c.eax = R32(0x8C7154u);  // 004B952D mov eax, [0x008C7154]
        return Ret(c);  // 004B9532 ret
    }
    W32(0x8C7154u, c.edx);  // 004B9533 mov [0x008C7154], edx
    c.eax = c.edx;  // 004B9539 mov eax, edx
    return Ret(c);  // 004B953B ret
}

// LevelScript_tunisia_AnimHandles_oran_halftrack_driver (004BA4E0): (key in ecx, out* in eax, value in edx) the oran_halftrack_driver anim handle table of tunisia
void LevelScript_tunisia_AnimHandles_oran_halftrack_driver(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    if (c.ecx <= 0x7CD31C15u) {  // 004BA4E6 jnbe 0x004BA5C3
        if (c.ecx != 0x7CD31C15u) {  // 004BA4EC jz 0x004BA5A8
            if (c.ecx <= 0x505BD938u) {  // 004BA4F8 jnbe 0x004BA55E
                if (c.ecx != 0x505BD938u) {  // 004BA4FA jz 0x004BA543
                    ua = c.ecx; ub = 0x502B16A0u;
                    c.ecx = c.ecx - 0x502B16A0u;  // 004BA4FC sub ecx, 0x502B16A0
                    if (ua != ub) {  // 004BA502 jz 0x004BA528
                        ua = c.ecx; ub = 0x1Eu;
                        c.ecx = c.ecx - 0x1Eu;  // 004BA504 sub ecx, 0x1E
                        if (ua != ub) goto loc_004BA636;  // 004BA507 jnz 0x004BA636
                        if (c.eax != 0) {  // 004BA50F jz 0x004BA51F
                            c.ecx = R32(0x8C76C4u);  // 004BA511 mov ecx, [0x008C76C4]
                            W32(c.eax, c.ecx);  // 004BA517 mov [eax], ecx
                            c.eax = R32(0x8C76C4u);  // 004BA519 mov eax, [0x008C76C4]
                            return Ret(c);  // 004BA51E ret
                        }
                        W32(0x8C76C4u, c.edx);  // 004BA51F mov [0x008C76C4], edx
                        c.eax = c.edx;  // 004BA525 mov eax, edx
                        return Ret(c);  // 004BA527 ret
                    }
                    if (c.eax != 0) {  // 004BA52A jz 0x004BA53A
                        c.edx = R32(0x8C76A0u);  // 004BA52C mov edx, [0x008C76A0]
                        W32(c.eax, c.edx);  // 004BA532 mov [eax], edx
                        c.eax = R32(0x8C76A0u);  // 004BA534 mov eax, [0x008C76A0]
                        return Ret(c);  // 004BA539 ret
                    }
                    W32(0x8C76A0u, c.edx);  // 004BA53A mov [0x008C76A0], edx
                    c.eax = c.edx;  // 004BA540 mov eax, edx
                    return Ret(c);  // 004BA542 ret
                }
                if (c.eax != 0) {  // 004BA545 jz 0x004BA555
                    c.ecx = R32(0x8C7688u);  // 004BA547 mov ecx, [0x008C7688]
                    W32(c.eax, c.ecx);  // 004BA54D mov [eax], ecx
                    c.eax = R32(0x8C7688u);  // 004BA54F mov eax, [0x008C7688]
                    return Ret(c);  // 004BA554 ret
                }
                W32(0x8C7688u, c.edx);  // 004BA555 mov [0x008C7688], edx
                c.eax = c.edx;  // 004BA55B mov eax, edx
                return Ret(c);  // 004BA55D ret
            }
            if (c.ecx != 0x51F3EFCDu) {  // 004BA564 jz 0x004BA58D
                if (c.ecx != 0x6282DF08u) goto loc_004BA636;  // 004BA56C jnz 0x004BA636
                if (c.eax != 0) {  // 004BA574 jz 0x004BA584
                    c.edx = R32(0x8C7694u);  // 004BA576 mov edx, [0x008C7694]
                    W32(c.eax, c.edx);  // 004BA57C mov [eax], edx
                    c.eax = R32(0x8C7694u);  // 004BA57E mov eax, [0x008C7694]
                    return Ret(c);  // 004BA583 ret
                }
                W32(0x8C7694u, c.edx);  // 004BA584 mov [0x008C7694], edx
                c.eax = c.edx;  // 004BA58A mov eax, edx
                return Ret(c);  // 004BA58C ret
            }
            if (c.eax != 0) {  // 004BA58F jz 0x004BA59F
                c.ecx = R32(0x8C767Cu);  // 004BA591 mov ecx, [0x008C767C]
                W32(c.eax, c.ecx);  // 004BA597 mov [eax], ecx
                c.eax = R32(0x8C767Cu);  // 004BA599 mov eax, [0x008C767C]
                return Ret(c);  // 004BA59E ret
            }
            W32(0x8C767Cu, c.edx);  // 004BA59F mov [0x008C767C], edx
            c.eax = c.edx;  // 004BA5A5 mov eax, edx
            return Ret(c);  // 004BA5A7 ret
        }
        if (c.eax != 0) {  // 004BA5AA jz 0x004BA5BA
            c.edx = R32(0x8C7670u);  // 004BA5AC mov edx, [0x008C7670]
            W32(c.eax, c.edx);  // 004BA5B2 mov [eax], edx
            c.eax = R32(0x8C7670u);  // 004BA5B4 mov eax, [0x008C7670]
            return Ret(c);  // 004BA5B9 ret
        }
        W32(0x8C7670u, c.edx);  // 004BA5BA mov [0x008C7670], edx
        c.eax = c.edx;  // 004BA5C0 mov eax, edx
        return Ret(c);  // 004BA5C2 ret
    }
    if (c.ecx <= 0xAC5A8C0Eu) {  // 004BA5C9 jnbe 0x004BA62E
        if (c.ecx != 0xAC5A8C0Eu) {  // 004BA5CB jz 0x004BA613
            if (c.ecx != 0x8B519AC1u) {  // 004BA5D3 jz 0x004BA5F8
                if (c.ecx != 0x8B5E9AC1u) goto loc_004BA636;  // 004BA5DB jnz 0x004BA636
                if (c.eax != 0) {  // 004BA5DF jz 0x004BA5EF
                    c.ecx = R32(0x8C76DCu);  // 004BA5E1 mov ecx, [0x008C76DC]
                    W32(c.eax, c.ecx);  // 004BA5E7 mov [eax], ecx
                    c.eax = R32(0x8C76DCu);  // 004BA5E9 mov eax, [0x008C76DC]
                    return Ret(c);  // 004BA5EE ret
                }
                W32(0x8C76DCu, c.edx);  // 004BA5EF mov [0x008C76DC], edx
                c.eax = c.edx;  // 004BA5F5 mov eax, edx
                return Ret(c);  // 004BA5F7 ret
            }
            if (c.eax != 0) {  // 004BA5FA jz 0x004BA60A
                c.edx = R32(0x8C76B8u);  // 004BA5FC mov edx, [0x008C76B8]
                W32(c.eax, c.edx);  // 004BA602 mov [eax], edx
                c.eax = R32(0x8C76B8u);  // 004BA604 mov eax, [0x008C76B8]
                return Ret(c);  // 004BA609 ret
            }
            W32(0x8C76B8u, c.edx);  // 004BA60A mov [0x008C76B8], edx
            c.eax = c.edx;  // 004BA610 mov eax, edx
            return Ret(c);  // 004BA612 ret
        }
        if (c.eax != 0) {  // 004BA615 jz 0x004BA625
            c.ecx = R32(0x8C76ACu);  // 004BA617 mov ecx, [0x008C76AC]
            W32(c.eax, c.ecx);  // 004BA61D mov [eax], ecx
            c.eax = R32(0x8C76ACu);  // 004BA61F mov eax, [0x008C76AC]
            return Ret(c);  // 004BA624 ret
        }
        W32(0x8C76ACu, c.edx);  // 004BA625 mov [0x008C76AC], edx
        c.eax = c.edx;  // 004BA62B mov eax, edx
        return Ret(c);  // 004BA62D ret
    }
    if (c.ecx == 0xAC5AF40Eu) goto loc_004BA639;  // 004BA634 jz 0x004BA639
loc_004BA636:
    c.eax = 0u;  // 004BA636 xor eax, eax
    return Ret(c);  // 004BA638 ret
loc_004BA639:
    if (c.eax != 0) {  // 004BA63B jz 0x004BA64B
        c.edx = R32(0x8C76D0u);  // 004BA63D mov edx, [0x008C76D0]
        W32(c.eax, c.edx);  // 004BA643 mov [eax], edx
        c.eax = R32(0x8C76D0u);  // 004BA645 mov eax, [0x008C76D0]
        return Ret(c);  // 004BA64A ret
    }
    W32(0x8C76D0u, c.edx);  // 004BA64B mov [0x008C76D0], edx
    c.eax = c.edx;  // 004BA651 mov eax, edx
    return Ret(c);  // 004BA653 ret
}

// LevelScript_tunisia_AnimHandle_GetSet (004BA8A0): (key, name, ...) the tunisia anim handle lookup: the dispatcher first, then the anim table picked by key; calls Scr_Dispatch18B090, LevelScript_tunisia_AnimHandles_oran_halftrack_gunner, LevelScript_tunisia_AnimHandles_generic_human, LevelScript_tunisia_AnimHandles_oran_halftrack_driver, LevelScript_tunisia_AnimHandles_oran_halftrack_passenger5, LevelScript_tunisia_AnimHandles_oran_halftrack_passenger4, LevelScript_tunisia_AnimHandles_oran_halftrack_passenger2, LevelScript_tunisia_AnimHandles_oran_halftrack_passenger3, LevelScript_tunisia_AnimHandles_oran_halftrack_passenger1
void LevelScript_tunisia_AnimHandle_GetSet(X86Context& c) {
    Push(c, c.ebx);  // 004BA8A0 push ebx
    c.ebx = R32(c.esp + 0xCu);  // 004BA8A1 mov ebx, [esp+0x0C]
    Push(c, c.ebp);  // 004BA8A5 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 004BA8A6 mov ebp, [esp+0x0C]
    Push(c, c.esi);  // 004BA8AA push esi
    c.esi = R32(c.esp + 0x1Cu);  // 004BA8AB mov esi, [esp+0x1C]
    Push(c, c.edi);  // 004BA8AF push edi
    c.edi = R32(c.esp + 0x1Cu);  // 004BA8B0 mov edi, [esp+0x1C]
    Push(c, c.esi);  // 004BA8B4 push esi
    Push(c, c.edi);  // 004BA8B5 push edi
    Push(c, c.ebx);  // 004BA8B6 push ebx
    Push(c, c.ebp);  // 004BA8B7 push ebp
    CallAt(c, 0x00124AB0, 0x004BA8BD);  // 004BA8B8 call 0x00124AB0
    c.esp = c.esp + 0x10u;  // 004BA8BD add esp, 0x10
    if (c.eax != 0) {  // 004BA8C2 jz 0x004BA8CE
        c.edi = Pop(c);  // 004BA8C4 pop edi
        c.esi = Pop(c);  // 004BA8C5 pop esi
        c.ebp = Pop(c);  // 004BA8C6 pop ebp
        c.eax = 0x1u;  // 004BA8C7 mov eax, 0x01
        c.ebx = Pop(c);  // 004BA8CC pop ebx
        return Ret(c);  // 004BA8CD ret
    }
    if (c.ebp <= 0xED4D5D71u) {  // 004BA8D4 jnbe 0x004BA945
        if (c.ebp != 0xED4D5D71u) {  // 004BA8D6 jz 0x004BA936
            if (c.ebp <= 0xDD4D4ACBu) {  // 004BA8DE jnbe 0x004BA91F
                if (c.ebp != 0xDD4D4ACBu) {  // 004BA8E0 jz 0x004BA910
                    if (c.ebp != 0x3B8FE918u) {  // 004BA8E8 jz 0x004BA901
                        if (c.ebp != 0xDB3EAACBu) goto loc_004BA95D;  // 004BA8F0 jnz 0x004BA95D
                        c.eax = c.edi;  // 004BA8F2 mov eax, edi
                        c.edi = Pop(c);  // 004BA8F4 pop edi
                        c.edx = c.esi;  // 004BA8F5 mov edx, esi
                        c.esi = Pop(c);  // 004BA8F7 pop esi
                        c.ebp = Pop(c);  // 004BA8F8 pop ebp
                        c.ecx = c.ebx;  // 004BA8F9 mov ecx, ebx
                        c.ebx = Pop(c);  // 004BA8FB pop ebx
                        return Jump(c, 0x004B94D0);  // 004BA8FC jmp 0x004B94D0
                    }
                    c.ecx = c.edi;  // 004BA901 mov ecx, edi
                    c.edi = Pop(c);  // 004BA903 pop edi
                    c.edx = c.esi;  // 004BA904 mov edx, esi
                    c.esi = Pop(c);  // 004BA906 pop esi
                    c.ebp = Pop(c);  // 004BA907 pop ebp
                    c.eax = c.ebx;  // 004BA908 mov eax, ebx
                    c.ebx = Pop(c);  // 004BA90A pop ebx
                    return Jump(c, 0x004B9540);  // 004BA90B jmp 0x004B9540
                }
                c.eax = c.edi;  // 004BA910 mov eax, edi
                c.edi = Pop(c);  // 004BA912 pop edi
                c.edx = c.esi;  // 004BA913 mov edx, esi
                c.esi = Pop(c);  // 004BA915 pop esi
                c.ebp = Pop(c);  // 004BA916 pop ebp
                c.ecx = c.ebx;  // 004BA917 mov ecx, ebx
                c.ebx = Pop(c);  // 004BA919 pop ebx
                return Jump(c, 0x004BA4E0);  // 004BA91A jmp 0x004BA4E0
            }
            if (c.ebp != 0xED4D5D70u) goto loc_004BA95D;  // 004BA925 jnz 0x004BA95D
            c.eax = c.edi;  // 004BA927 mov eax, edi
            c.edi = Pop(c);  // 004BA929 pop edi
            c.edx = c.esi;  // 004BA92A mov edx, esi
            c.esi = Pop(c);  // 004BA92C pop esi
            c.ebp = Pop(c);  // 004BA92D pop ebp
            c.ecx = c.ebx;  // 004BA92E mov ecx, ebx
            c.ebx = Pop(c);  // 004BA930 pop ebx
            return Jump(c, 0x004B9290);  // 004BA931 jmp 0x004B9290
        }
        c.eax = c.edi;  // 004BA936 mov eax, edi
        c.edi = Pop(c);  // 004BA938 pop edi
        c.edx = c.esi;  // 004BA939 mov edx, esi
        c.esi = Pop(c);  // 004BA93B pop esi
        c.ebp = Pop(c);  // 004BA93C pop ebp
        c.ecx = c.ebx;  // 004BA93D mov ecx, ebx
        c.ebx = Pop(c);  // 004BA93F pop ebx
        return Jump(c, 0x004B9050);  // 004BA940 jmp 0x004B9050
    }
    if (c.ebp == 0xED4D5D74u) goto loc_004BA982;  // 004BA94B jz 0x004BA982
    if (c.ebp == 0xED4D5D76u) goto loc_004BA973;  // 004BA953 jz 0x004BA973
    if (c.ebp == 0xED4D5D77u) goto loc_004BA964;  // 004BA95B jz 0x004BA964
loc_004BA95D:
    c.edi = Pop(c);  // 004BA95D pop edi
    c.esi = Pop(c);  // 004BA95E pop esi
    c.ebp = Pop(c);  // 004BA95F pop ebp
    c.eax = 0u;  // 004BA960 xor eax, eax
    c.ebx = Pop(c);  // 004BA962 pop ebx
    return Ret(c);  // 004BA963 ret
loc_004BA964:
    c.eax = c.edi;  // 004BA964 mov eax, edi
    c.edi = Pop(c);  // 004BA966 pop edi
    c.edx = c.esi;  // 004BA967 mov edx, esi
    c.esi = Pop(c);  // 004BA969 pop esi
    c.ebp = Pop(c);  // 004BA96A pop ebp
    c.ecx = c.ebx;  // 004BA96B mov ecx, ebx
    c.ebx = Pop(c);  // 004BA96D pop ebx
    return Jump(c, 0x004B8E10);  // 004BA96E jmp 0x004B8E10
loc_004BA973:
    c.eax = c.edi;  // 004BA973 mov eax, edi
    c.edi = Pop(c);  // 004BA975 pop edi
    c.edx = c.esi;  // 004BA976 mov edx, esi
    c.esi = Pop(c);  // 004BA978 pop esi
    c.ebp = Pop(c);  // 004BA979 pop ebp
    c.ecx = c.ebx;  // 004BA97A mov ecx, ebx
    c.ebx = Pop(c);  // 004BA97C pop ebx
    return Jump(c, 0x004BA660);  // 004BA97D jmp 0x004BA660
loc_004BA982:
    c.eax = c.edi;  // 004BA982 mov eax, edi
    c.edi = Pop(c);  // 004BA984 pop edi
    c.edx = c.esi;  // 004BA985 mov edx, esi
    c.esi = Pop(c);  // 004BA987 pop esi
    c.ebp = Pop(c);  // 004BA988 pop ebp
    c.ecx = c.ebx;  // 004BA989 mov ecx, ebx
    c.ebx = Pop(c);  // 004BA98B pop ebx
    return Jump(c, 0x004BA2A0);  // 004BA98C jmp 0x004BA2A0
}

// LevelScript_tunisia_AnimHandle_GetSet_Lookup (004BA9A0): a piece of LevelScript_tunisia_AnimHandle_GetSet (+0x100); unless BroScr_AnimHandle_Lookup finds it, the anim table picked by key asked for the name; calls BroScr_AnimHandle_Lookup, LevelScript_tunisia_AnimHandles_oran_halftrack_gunner, LevelScript_tunisia_AnimHandles_generic_human, LevelScript_tunisia_AnimHandles_oran_halftrack_driver, LevelScript_tunisia_AnimHandles_oran_halftrack_passenger5, LevelScript_tunisia_AnimHandles_oran_halftrack_passenger4, LevelScript_tunisia_AnimHandles_oran_halftrack_passenger2, LevelScript_tunisia_AnimHandles_oran_halftrack_passenger3, LevelScript_tunisia_AnimHandles_oran_halftrack_passenger1
void LevelScript_tunisia_AnimHandle_GetSet_Lookup(X86Context& c) {
    Push(c, c.ecx);  // 004BA9A0 push ecx
    Push(c, c.esi);  // 004BA9A1 push esi
    c.esi = R32(c.esp + 0xCu);  // 004BA9A2 mov esi, [esp+0x0C]
    Push(c, c.edi);  // 004BA9A6 push edi
    c.edi = R32(c.esp + 0x14u);  // 004BA9A7 mov edi, [esp+0x14]
    Push(c, c.edi);  // 004BA9AB push edi
    Push(c, c.esi);  // 004BA9AC push esi
    CallAt(c, 0x00124BE0, 0x004BA9B2);  // 004BA9AD call 0x00124BE0
    c.esp = c.esp + 0x8u;  // 004BA9B2 add esp, 0x08
    if (c.eax != 0) goto loc_004BAA8B;  // 004BA9B7 jnz 0x004BAA8B
    if (c.esi <= 0xED4D5D71u) {  // 004BA9C3 jnbe 0x004BAA3E
        if (c.esi != 0xED4D5D71u) {  // 004BA9C5 jz 0x004BAA2D
            if (c.esi <= 0xDD4D4ACBu) {  // 004BA9CD jnbe 0x004BAA14
                if (c.esi != 0xDD4D4ACBu) {  // 004BA9CF jz 0x004BAA03
                    if (c.esi != 0x3B8FE918u) {  // 004BA9D7 jz 0x004BA9F2
                        if (c.esi != 0xDB3EAACBu) goto loc_004BAA56;  // 004BA9DF jnz 0x004BAA56
                        c.edx = 0u;  // 004BA9E1 xor edx, edx
                        c.eax = c.esp + 0x8u;  // 004BA9E3 lea eax, [esp+0x08]
                        c.ecx = c.edi;  // 004BA9E7 mov ecx, edi
                        CallAt(c, 0x004B94D0, 0x004BA9EE);  // 004BA9E9 call 0x004B94D0
                        c.edi = Pop(c);  // 004BA9EE pop edi
                        c.esi = Pop(c);  // 004BA9EF pop esi
                        c.ecx = Pop(c);  // 004BA9F0 pop ecx
                        return Ret(c);  // 004BA9F1 ret
                    }
                    c.edx = 0u;  // 004BA9F2 xor edx, edx
                    c.ecx = c.esp + 0x8u;  // 004BA9F4 lea ecx, [esp+0x08]
                    c.eax = c.edi;  // 004BA9F8 mov eax, edi
                    CallAt(c, 0x004B9540, 0x004BA9FF);  // 004BA9FA call 0x004B9540
                    c.edi = Pop(c);  // 004BA9FF pop edi
                    c.esi = Pop(c);  // 004BAA00 pop esi
                    c.ecx = Pop(c);  // 004BAA01 pop ecx
                    return Ret(c);  // 004BAA02 ret
                }
                c.edx = 0u;  // 004BAA03 xor edx, edx
                c.eax = c.esp + 0x8u;  // 004BAA05 lea eax, [esp+0x08]
                c.ecx = c.edi;  // 004BAA09 mov ecx, edi
                CallAt(c, 0x004BA4E0, 0x004BAA10);  // 004BAA0B call 0x004BA4E0
                c.edi = Pop(c);  // 004BAA10 pop edi
                c.esi = Pop(c);  // 004BAA11 pop esi
                c.ecx = Pop(c);  // 004BAA12 pop ecx
                return Ret(c);  // 004BAA13 ret
            }
            if (c.esi != 0xED4D5D70u) goto loc_004BAA56;  // 004BAA1A jnz 0x004BAA56
            c.edx = 0u;  // 004BAA1C xor edx, edx
            c.eax = c.esp + 0x8u;  // 004BAA1E lea eax, [esp+0x08]
            c.ecx = c.edi;  // 004BAA22 mov ecx, edi
            CallAt(c, 0x004B9290, 0x004BAA29);  // 004BAA24 call 0x004B9290
            c.edi = Pop(c);  // 004BAA29 pop edi
            c.esi = Pop(c);  // 004BAA2A pop esi
            c.ecx = Pop(c);  // 004BAA2B pop ecx
            return Ret(c);  // 004BAA2C ret
        }
        c.edx = 0u;  // 004BAA2D xor edx, edx
        c.eax = c.esp + 0x8u;  // 004BAA2F lea eax, [esp+0x08]
        c.ecx = c.edi;  // 004BAA33 mov ecx, edi
        CallAt(c, 0x004B9050, 0x004BAA3A);  // 004BAA35 call 0x004B9050
        c.edi = Pop(c);  // 004BAA3A pop edi
        c.esi = Pop(c);  // 004BAA3B pop esi
        c.ecx = Pop(c);  // 004BAA3C pop ecx
        return Ret(c);  // 004BAA3D ret
    }
    if (c.esi == 0xED4D5D74u) goto loc_004BAA7E;  // 004BAA44 jz 0x004BAA7E
    if (c.esi == 0xED4D5D76u) goto loc_004BAA6D;  // 004BAA4C jz 0x004BAA6D
    if (c.esi == 0xED4D5D77u) goto loc_004BAA5C;  // 004BAA54 jz 0x004BAA5C
loc_004BAA56:
    c.edi = Pop(c);  // 004BAA56 pop edi
    c.eax = 0u;  // 004BAA57 xor eax, eax
    c.esi = Pop(c);  // 004BAA59 pop esi
    c.ecx = Pop(c);  // 004BAA5A pop ecx
    return Ret(c);  // 004BAA5B ret
loc_004BAA5C:
    c.edx = 0u;  // 004BAA5C xor edx, edx
    c.eax = c.esp + 0x8u;  // 004BAA5E lea eax, [esp+0x08]
    c.ecx = c.edi;  // 004BAA62 mov ecx, edi
    CallAt(c, 0x004B8E10, 0x004BAA69);  // 004BAA64 call 0x004B8E10
    c.edi = Pop(c);  // 004BAA69 pop edi
    c.esi = Pop(c);  // 004BAA6A pop esi
    c.ecx = Pop(c);  // 004BAA6B pop ecx
    return Ret(c);  // 004BAA6C ret
loc_004BAA6D:
    c.edx = 0u;  // 004BAA6D xor edx, edx
    c.eax = c.esp + 0x8u;  // 004BAA6F lea eax, [esp+0x08]
    c.ecx = c.edi;  // 004BAA73 mov ecx, edi
    CallAt(c, 0x004BA660, 0x004BAA7A);  // 004BAA75 call 0x004BA660
    c.edi = Pop(c);  // 004BAA7A pop edi
    c.esi = Pop(c);  // 004BAA7B pop esi
    c.ecx = Pop(c);  // 004BAA7C pop ecx
    return Ret(c);  // 004BAA7D ret
loc_004BAA7E:
    c.edx = 0u;  // 004BAA7E xor edx, edx
    c.eax = c.esp + 0x8u;  // 004BAA80 lea eax, [esp+0x08]
    c.ecx = c.edi;  // 004BAA84 mov ecx, edi
    CallAt(c, 0x004BA2A0, 0x004BAA8B);  // 004BAA86 call 0x004BA2A0
loc_004BAA8B:
    c.edi = Pop(c);  // 004BAA8B pop edi
    c.esi = Pop(c);  // 004BAA8C pop esi
    c.ecx = Pop(c);  // 004BAA8D pop ecx
    return Ret(c);  // 004BAA8E ret
}

// ScrField_hefb05f93_TUNISIA (004BABD0): the entity's key table field 0xEFB05F93 set; calls ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set
void ScrField_hefb05f93_TUNISIA(X86Context& c) {
    Push(c, c.ecx);  // 004BABD0 push ecx
    c.eax = R32(c.esp + 0x8u);  // 004BABD1 mov eax, [esp+0x08]
    Push(c, c.esi);  // 004BABD5 push esi
    Push(c, c.eax);  // 004BABD6 push eax
    CallAt(c, 0x0011DB20, 0x004BABDC);  // 004BABD7 call 0x0011DB20
    c.esi = c.eax;  // 004BABDC mov esi, eax
    c.esp = c.esp + 0x4u;  // 004BABDE add esp, 0x04
    if (c.esi == 0) {  // 004BABE3 jnz 0x004BABEA
        c.esi = 0x922E94u;  // 004BABE5 mov esi, 0x922E94
    }
    Push(c, 0xEFB05F93u);  // 004BABEA push 0xEFB05F93
    c.ecx = c.esi;  // 004BABEF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004BABF6);  // 004BABF1 call 0x0011DB70
    if (c.eax == 0) {  // 004BABF8 jnz 0x004BAC19
        LoadSS(c, 0, R32(0x922EACu));  // 004BABFA movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 004BAC02 movss [esp+0x04], xmm0
        c.ecx = R32(c.esp + 0x4u);  // 004BAC08 mov ecx, [esp+0x04]
        Push(c, c.ecx);  // 004BAC0C push ecx
        Push(c, 0xEFB05F93u);  // 004BAC0D push 0xEFB05F93
        c.ecx = c.esi;  // 004BAC12 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x004BAC19);  // 004BAC14 call 0x0011EA10
    }
    c.esi = Pop(c);  // 004BAC19 pop esi
    c.ecx = Pop(c);  // 004BAC1A pop ecx
    return Ret(c);  // 004BAC1B ret
}

// ScrField_hefb05f93_IsDefined_TUNISIA (004BAC20): whether the entity's key table field 0xEFB05F93 is defined (and valid, 0x922214); calls ScrIface_Jump9E8, ScriptKeyTable_Find; the script interface's 0x922214
void ScrField_hefb05f93_IsDefined_TUNISIA(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 004BAC20 push ecx
    Push(c, c.edi);  // 004BAC21 push edi
    c.edi = R32(c.esp + 0xCu);  // 004BAC22 mov edi, [esp+0x0C]
    Push(c, c.edi);  // 004BAC26 push edi
    CallAt(c, R32(0x922214u), 0x004BAC2D);  // 004BAC27 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004BAC2D add esp, 0x04
    if (c.eax != 0) {  // 004BAC32 jz 0x004BAC41
        Push(c, c.edi);  // 004BAC34 push edi
        CallAt(c, 0x0011DB20, 0x004BAC3A);  // 004BAC35 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 004BAC3A add esp, 0x04
        if (c.eax != 0) goto loc_004BAC49;  // 004BAC3F jnz 0x004BAC49
    }
    W8(c.esi, uint8_t(0x0u));  // 004BAC41 mov byte ptr [esi], 0x00
    c.eax = c.esi;  // 004BAC44 mov eax, esi
    c.edi = Pop(c);  // 004BAC46 pop edi
    c.ecx = Pop(c);  // 004BAC47 pop ecx
    return Ret(c);  // 004BAC48 ret
loc_004BAC49:
    Push(c, 0xEFB05F93u);  // 004BAC49 push 0xEFB05F93
    c.ecx = c.eax;  // 004BAC4E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x004BAC55);  // 004BAC50 call 0x0011DB70
    ua = c.eax;
    LoadSS(c, 0, R32(0x922EACu));  // 004BAC57 movss xmm0, dword ptr [0x00922EAC]
    if (ua != 0) {  // 004BAC5F jz 0x004BAC65
        c.eax = R32(c.eax);  // 004BAC61 mov eax, [eax]
        goto loc_004BAC6F;  // 004BAC63 jmp 0x004BAC6F
    }
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 004BAC65 movss [esp+0x04], xmm0
    c.eax = R32(c.esp + 0x4u);  // 004BAC6B mov eax, [esp+0x04]
loc_004BAC6F:
    W32(c.esp + 0x4u, c.eax);  // 004BAC6F mov [esp+0x04], eax
    LoadSS(c, 1, R32(c.esp + 0x4u));  // 004BAC73 movss xmm1, dword ptr [esp+0x04]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 004BAC7C lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 004BAC80 jnp 0x004BAC93
        c.eax = 0x1u;  // 004BAC82 mov eax, 0x01
        SetLow8(c.eax, ((c.eax & 0xFF) != 0) ? 1u : 0u);  // 004BAC89 setnz al
        W8(c.esi, uint8_t((c.eax & 0xFF)));  // 004BAC8C mov byte ptr [esi], al
        c.eax = c.esi;  // 004BAC8E mov eax, esi
        c.edi = Pop(c);  // 004BAC90 pop edi
        c.ecx = Pop(c);  // 004BAC91 pop ecx
        return Ret(c);  // 004BAC92 ret
    }
    c.eax = 0u;  // 004BAC93 xor eax, eax
    SetLow8(c.eax, ((c.eax & 0xFF) != 0) ? 1u : 0u);  // 004BAC97 setnz al
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 004BAC9A mov byte ptr [esi], al
    c.eax = c.esi;  // 004BAC9C mov eax, esi
    c.edi = Pop(c);  // 004BAC9E pop edi
    c.ecx = Pop(c);  // 004BAC9F pop ecx
    return Ret(c);  // 004BACA0 ret
}

// Bro_tunisia__crossroads_DestroyBuilding2 (004BB140): the texts tunisia::crossroads_DestroyBuilding2, crossroads_buildingdust2; calls Scr_HashName, BroScr_Exploder, ScriptString_FromText, BroLvl_tunisia_PlayBuildingExplodeSounds; the script interface's 0x9221C0
void Bro_tunisia__crossroads_DestroyBuilding2(X86Context& c) {
    Push(c, c.ecx);  // 004BB140 push ecx
    c.eax = c.esp;  // 004BB141 lea eax, [esp]
    Push(c, 0x7FD6F8u);  // 004BB144 push 0x7FD6F8
    Push(c, c.eax);  // 004BB149 push eax
    CallAt(c, 0x0011D890, 0x004BB14F);  // 004BB14A call 0x0011D890
    c.eax = R32(c.eax);  // 004BB14F mov eax, [eax]
    c.ecx = R32(c.esp + 0x10u);  // 004BB151 mov ecx, [esp+0x10]
    Push(c, c.eax);  // 004BB155 push eax
    Push(c, 0xE2A210CFu);  // 004BB156 push 0xE2A210CF
    Push(c, c.ecx);  // 004BB15B push ecx
    CallAt(c, R32(0x9221C0u), 0x004BB162);  // 004BB15C call [0x009221C0]
    c.eax = R32(0x921D6Cu);  // 004BB162 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x14u;  // 004BB167 add esp, 0x14
    if (c.eax != 0) {  // 004BB16C jz 0x004BB173
        c.eax = c.eax + 0x4u;  // 004BB16E add eax, 0x04
        goto loc_004BB175;  // 004BB171 jmp 0x004BB175
    }
    c.eax = 0u;  // 004BB173 xor eax, eax
loc_004BB175:
    Push(c, c.ecx);  // 004BB175 push ecx
    c.ecx = c.esp;  // 004BB176 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 004BB178 mov [esp+0x04], esp
    W32(c.ecx, 0x65u);  // 004BB17C mov dword ptr [ecx], 0x65
    c.edx = R32(c.eax);  // 004BB182 mov edx, [eax]
    Push(c, c.ecx);  // 004BB184 push ecx
    c.ecx = c.esp;  // 004BB185 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 004BB187 mov [esp+0x08], esp
    W32(c.ecx, c.edx);  // 004BB18B mov [ecx], edx
    CallAt(c, 0x001A9BF0, 0x004BB192);  // 004BB18D call 0x001A9BF0
    c.esp = c.esp + 0x4u;  // 004BB192 add esp, 0x04
    c.ecx = c.esp;  // 004BB195 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 004BB197 mov [esp+0x04], esp
    Push(c, 0x7FD6DCu);  // 004BB19B push 0x7FD6DC
    CallAt(c, 0x0011EB50, 0x004BB1A5);  // 004BB1A0 call 0x0011EB50
    CallAt(c, 0x004B8370, 0x004BB1AA);  // 004BB1A5 call 0x004B8370
    c.esp = c.esp + 0x8u;  // 004BB1AA add esp, 0x08
    return Ret(c);  // 004BB1AD ret
}

// Bro_tunisia__crossroads_DestroyWall2 (004BB1B0): the texts tunisia::crossroads_DestroyWall2, crossroads_buildingdust3; calls Scr_HashName, BroScr_Exploder, ScriptString_FromText, BroLvl_tunisia_PlayBuildingExplodeSounds; the script interface's 0x9221C0
void Bro_tunisia__crossroads_DestroyWall2(X86Context& c) {
    Push(c, c.ecx);  // 004BB1B0 push ecx
    c.eax = c.esp;  // 004BB1B1 lea eax, [esp]
    Push(c, 0x7FD73Cu);  // 004BB1B4 push 0x7FD73C
    Push(c, c.eax);  // 004BB1B9 push eax
    CallAt(c, 0x0011D890, 0x004BB1BF);  // 004BB1BA call 0x0011D890
    c.eax = R32(c.eax);  // 004BB1BF mov eax, [eax]
    c.ecx = R32(c.esp + 0x10u);  // 004BB1C1 mov ecx, [esp+0x10]
    Push(c, c.eax);  // 004BB1C5 push eax
    Push(c, 0xE2A210CFu);  // 004BB1C6 push 0xE2A210CF
    Push(c, c.ecx);  // 004BB1CB push ecx
    CallAt(c, R32(0x9221C0u), 0x004BB1D2);  // 004BB1CC call [0x009221C0]
    c.eax = R32(0x921D6Cu);  // 004BB1D2 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x14u;  // 004BB1D7 add esp, 0x14
    if (c.eax != 0) {  // 004BB1DC jz 0x004BB1E3
        c.eax = c.eax + 0x4u;  // 004BB1DE add eax, 0x04
        goto loc_004BB1E5;  // 004BB1E1 jmp 0x004BB1E5
    }
    c.eax = 0u;  // 004BB1E3 xor eax, eax
loc_004BB1E5:
    Push(c, c.ecx);  // 004BB1E5 push ecx
    c.ecx = c.esp;  // 004BB1E6 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 004BB1E8 mov [esp+0x04], esp
    W32(c.ecx, 0x67u);  // 004BB1EC mov dword ptr [ecx], 0x67
    c.edx = R32(c.eax);  // 004BB1F2 mov edx, [eax]
    Push(c, c.ecx);  // 004BB1F4 push ecx
    c.ecx = c.esp;  // 004BB1F5 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 004BB1F7 mov [esp+0x08], esp
    W32(c.ecx, c.edx);  // 004BB1FB mov [ecx], edx
    CallAt(c, 0x001A9BF0, 0x004BB202);  // 004BB1FD call 0x001A9BF0
    c.esp = c.esp + 0x4u;  // 004BB202 add esp, 0x04
    c.ecx = c.esp;  // 004BB205 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 004BB207 mov [esp+0x04], esp
    Push(c, 0x7FD720u);  // 004BB20B push 0x7FD720
    CallAt(c, 0x0011EB50, 0x004BB215);  // 004BB210 call 0x0011EB50
    CallAt(c, 0x004B8370, 0x004BB21A);  // 004BB215 call 0x004B8370
    c.esp = c.esp + 0x8u;  // 004BB21A add esp, 0x08
    return Ret(c);  // 004BB21D ret
}

// Bro_tunisia__crossroads_DestroyWall2_Tail (004BB220): a piece of Bro_tunisia__crossroads_DestroyWall2 (+0x70); the tail of the crossroads wall exploders; the script interface's 0x9221A4, 0x922B90, 0x922338
void Bro_tunisia__crossroads_DestroyWall2_Tail(X86Context& c) {
    c.eax = R32(0x921D6Cu);  // 004BB220 mov eax, [0x00921D6C]
    if (c.eax != 0) {  // 004BB227 jz 0x004BB22E
        c.eax = c.eax + 0x4u;  // 004BB229 add eax, 0x04
        goto loc_004BB230;  // 004BB22C jmp 0x004BB230
    }
    c.eax = 0u;  // 004BB22E xor eax, eax
loc_004BB230:
    c.eax = R32(c.eax);  // 004BB230 mov eax, [eax]
    Push(c, 0x14849BA9u);  // 004BB232 push 0x14849BA9
    Push(c, c.eax);  // 004BB237 push eax
    CallAt(c, R32(0x9221A4u), 0x004BB23E);  // 004BB238 call [0x009221A4]
    c.ecx = R32(0x921D6Cu);  // 004BB23E mov ecx, [0x00921D6C]
    c.edx = R32(c.ecx + 0x6ECu);  // 004BB244 mov edx, [ecx+0x6EC]
    Push(c, c.edx);  // 004BB24A push edx
    CallAt(c, R32(0x922B90u), 0x004BB251);  // 004BB24B call [0x00922B90]
    Push(c, c.eax);  // 004BB251 push eax
    Push(c, 0x1652652Au);  // 004BB252 push 0x1652652A
    CallAt(c, R32(0x922338u), 0x004BB25D);  // 004BB257 call [0x00922338]
    c.esp = c.esp + 0x14u;  // 004BB25D add esp, 0x14
    return Ret(c);  // 004BB260 ret
}

// Bro_tunisia__event2_DestroyWall_a (004BB270): the texts tunisia::event2_DestroyWall_a, event2dusta; calls Scr_HashName, BroScr_Exploder, ScriptString_FromText, BroLvl_tunisia_PlayBuildingExplodeSounds; the script interface's 0x9221C0
void Bro_tunisia__event2_DestroyWall_a(X86Context& c) {
    Push(c, c.ecx);  // 004BB270 push ecx
    c.eax = c.esp;  // 004BB271 lea eax, [esp]
    Push(c, 0x7FD76Cu);  // 004BB274 push 0x7FD76C
    Push(c, c.eax);  // 004BB279 push eax
    CallAt(c, 0x0011D890, 0x004BB27F);  // 004BB27A call 0x0011D890
    c.eax = R32(c.eax);  // 004BB27F mov eax, [eax]
    c.ecx = R32(c.esp + 0x10u);  // 004BB281 mov ecx, [esp+0x10]
    Push(c, c.eax);  // 004BB285 push eax
    Push(c, 0xE2A210CFu);  // 004BB286 push 0xE2A210CF
    Push(c, c.ecx);  // 004BB28B push ecx
    CallAt(c, R32(0x9221C0u), 0x004BB292);  // 004BB28C call [0x009221C0]
    c.eax = R32(0x921D6Cu);  // 004BB292 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x14u;  // 004BB297 add esp, 0x14
    if (c.eax != 0) {  // 004BB29C jz 0x004BB2A3
        c.eax = c.eax + 0x4u;  // 004BB29E add eax, 0x04
        goto loc_004BB2A5;  // 004BB2A1 jmp 0x004BB2A5
    }
    c.eax = 0u;  // 004BB2A3 xor eax, eax
loc_004BB2A5:
    Push(c, c.ecx);  // 004BB2A5 push ecx
    c.ecx = c.esp;  // 004BB2A6 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 004BB2A8 mov [esp+0x04], esp
    W32(c.ecx, 0xC8u);  // 004BB2AC mov dword ptr [ecx], 0xC8
    c.edx = R32(c.eax);  // 004BB2B2 mov edx, [eax]
    Push(c, c.ecx);  // 004BB2B4 push ecx
    c.ecx = c.esp;  // 004BB2B5 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 004BB2B7 mov [esp+0x08], esp
    W32(c.ecx, c.edx);  // 004BB2BB mov [ecx], edx
    CallAt(c, 0x001A9BF0, 0x004BB2C2);  // 004BB2BD call 0x001A9BF0
    c.esp = c.esp + 0x4u;  // 004BB2C2 add esp, 0x04
    c.ecx = c.esp;  // 004BB2C5 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 004BB2C7 mov [esp+0x04], esp
    Push(c, 0x7FD760u);  // 004BB2CB push 0x7FD760
    CallAt(c, 0x0011EB50, 0x004BB2D5);  // 004BB2D0 call 0x0011EB50
    CallAt(c, 0x004B8370, 0x004BB2DA);  // 004BB2D5 call 0x004B8370
    c.esp = c.esp + 0x8u;  // 004BB2DA add esp, 0x08
    return Ret(c);  // 004BB2DD ret
}

// BroLvl_tunisia_Event2Guys (004BB720): the texts event2_panzerschreck_guy1, event2_panzerschreck_guy2, event2_panzerschreck_guy3, event2_rifle_guy1, event2_rifle_guy2, event2_rifle_guy3; calls ScriptString_FromText, ScriptString_Release; the script interface's 0x9221C4, 0x922214, 0x922540; an SEH frame
void BroLvl_tunisia_Event2Guys(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004BB720 push 0xFFFFFFFF
    Push(c, 0x343AA8u);  // 004BB722 push 0x343AA8
    c.eax = R32(c.fs_base);  // 004BB727 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004BB72D push eax
    W32(c.fs_base, c.esp);  // 004BB72E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 004BB735 sub esp, 0x08
    Push(c, c.ebx);  // 004BB738 push ebx
    Push(c, c.ebp);  // 004BB739 push ebp
    Push(c, c.esi);  // 004BB73A push esi
    Push(c, c.edi);  // 004BB73B push edi
    Push(c, 0x7FD900u);  // 004BB73C push 0x7FD900
    c.ecx = c.esp + 0x14u;  // 004BB741 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004BB74A);  // 004BB745 call 0x0011EB50
    Push(c, 0x1u);  // 004BB74A push 0x01
    Push(c, 0x0u);  // 004BB74C push 0x00
    Push(c, 0x0u);  // 004BB74E push 0x00
    c.eax = c.esp + 0x1Cu;  // 004BB750 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 004BB754 push 0xD786B4C
    Push(c, c.eax);  // 004BB759 push eax
    W32(c.esp + 0x34u, 0x0u);  // 004BB75A mov dword ptr [esp+0x34], 0x00
    CallAt(c, R32(0x9221C4u), 0x004BB768);  // 004BB762 call [0x009221C4]
    c.esi = c.esi | 0xFFFFFFFFu;  // 004BB768 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 004BB76B add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 004BB76E lea ecx, [esp+0x10]
    c.edi = c.eax;  // 004BB772 mov edi, eax
    W32(c.esp + 0x20u, c.esi);  // 004BB774 mov [esp+0x20], esi
    CallAt(c, 0x0011D640, 0x004BB77D);  // 004BB778 call 0x0011D640
    Push(c, 0x7FD8E4u);  // 004BB77D push 0x7FD8E4
    c.ecx = c.esp + 0x14u;  // 004BB782 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004BB78B);  // 004BB786 call 0x0011EB50
    Push(c, 0x1u);  // 004BB78B push 0x01
    Push(c, 0x0u);  // 004BB78D push 0x00
    Push(c, 0x0u);  // 004BB78F push 0x00
    c.ecx = c.esp + 0x1Cu;  // 004BB791 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 004BB795 push 0xD786B4C
    Push(c, c.ecx);  // 004BB79A push ecx
    W32(c.esp + 0x34u, 0x1u);  // 004BB79B mov dword ptr [esp+0x34], 0x01
    CallAt(c, R32(0x9221C4u), 0x004BB7A9);  // 004BB7A3 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004BB7A9 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 004BB7AC lea ecx, [esp+0x10]
    c.ebx = c.eax;  // 004BB7B0 mov ebx, eax
    W32(c.esp + 0x20u, c.esi);  // 004BB7B2 mov [esp+0x20], esi
    CallAt(c, 0x0011D640, 0x004BB7BB);  // 004BB7B6 call 0x0011D640
    Push(c, 0x7FD8C8u);  // 004BB7BB push 0x7FD8C8
    c.ecx = c.esp + 0x14u;  // 004BB7C0 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004BB7C9);  // 004BB7C4 call 0x0011EB50
    Push(c, 0x1u);  // 004BB7C9 push 0x01
    Push(c, 0x0u);  // 004BB7CB push 0x00
    Push(c, 0x0u);  // 004BB7CD push 0x00
    c.edx = c.esp + 0x1Cu;  // 004BB7CF lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 004BB7D3 push 0xD786B4C
    Push(c, c.edx);  // 004BB7D8 push edx
    W32(c.esp + 0x34u, 0x2u);  // 004BB7D9 mov dword ptr [esp+0x34], 0x02
    CallAt(c, R32(0x9221C4u), 0x004BB7E7);  // 004BB7E1 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004BB7E7 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 004BB7EA lea ecx, [esp+0x10]
    c.ebp = c.eax;  // 004BB7EE mov ebp, eax
    W32(c.esp + 0x20u, c.esi);  // 004BB7F0 mov [esp+0x20], esi
    CallAt(c, 0x0011D640, 0x004BB7F9);  // 004BB7F4 call 0x0011D640
    Push(c, c.edi);  // 004BB7F9 push edi
    CallAt(c, R32(0x922214u), 0x004BB800);  // 004BB7FA call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004BB800 add esp, 0x04
    if (c.eax != 0) {  // 004BB805 jz 0x004BB811
        Push(c, c.edi);  // 004BB807 push edi
        CallAt(c, R32(0x922540u), 0x004BB80E);  // 004BB808 call [0x00922540]
        c.esp = c.esp + 0x4u;  // 004BB80E add esp, 0x04
    }
    Push(c, c.ebx);  // 004BB811 push ebx
    CallAt(c, R32(0x922214u), 0x004BB818);  // 004BB812 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004BB818 add esp, 0x04
    if (c.eax != 0) {  // 004BB81D jz 0x004BB829
        Push(c, c.ebx);  // 004BB81F push ebx
        CallAt(c, R32(0x922540u), 0x004BB826);  // 004BB820 call [0x00922540]
        c.esp = c.esp + 0x4u;  // 004BB826 add esp, 0x04
    }
    Push(c, c.ebp);  // 004BB829 push ebp
    CallAt(c, R32(0x922214u), 0x004BB830);  // 004BB82A call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004BB830 add esp, 0x04
    if (c.eax != 0) {  // 004BB835 jz 0x004BB841
        Push(c, c.ebp);  // 004BB837 push ebp
        CallAt(c, R32(0x922540u), 0x004BB83E);  // 004BB838 call [0x00922540]
        c.esp = c.esp + 0x4u;  // 004BB83E add esp, 0x04
    }
    Push(c, 0x7FD8B4u);  // 004BB841 push 0x7FD8B4
    c.ecx = c.esp + 0x14u;  // 004BB846 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004BB84F);  // 004BB84A call 0x0011EB50
    Push(c, 0x1u);  // 004BB84F push 0x01
    Push(c, 0x0u);  // 004BB851 push 0x00
    Push(c, 0x0u);  // 004BB853 push 0x00
    c.eax = c.esp + 0x1Cu;  // 004BB855 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 004BB859 push 0xD786B4C
    Push(c, c.eax);  // 004BB85E push eax
    W32(c.esp + 0x34u, 0x3u);  // 004BB85F mov dword ptr [esp+0x34], 0x03
    CallAt(c, R32(0x9221C4u), 0x004BB86D);  // 004BB867 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004BB86D add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 004BB870 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 004BB874 mov edi, eax
    W32(c.esp + 0x20u, c.esi);  // 004BB876 mov [esp+0x20], esi
    CallAt(c, 0x0011D640, 0x004BB87F);  // 004BB87A call 0x0011D640
    Push(c, 0x7FD8A0u);  // 004BB87F push 0x7FD8A0
    c.ecx = c.esp + 0x14u;  // 004BB884 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004BB88D);  // 004BB888 call 0x0011EB50
    Push(c, 0x1u);  // 004BB88D push 0x01
    Push(c, 0x0u);  // 004BB88F push 0x00
    Push(c, 0x0u);  // 004BB891 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 004BB893 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 004BB897 push 0xD786B4C
    Push(c, c.ecx);  // 004BB89C push ecx
    W32(c.esp + 0x34u, 0x4u);  // 004BB89D mov dword ptr [esp+0x34], 0x04
    CallAt(c, R32(0x9221C4u), 0x004BB8AB);  // 004BB8A5 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004BB8AB add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 004BB8AE lea ecx, [esp+0x10]
    c.ebx = c.eax;  // 004BB8B2 mov ebx, eax
    W32(c.esp + 0x20u, c.esi);  // 004BB8B4 mov [esp+0x20], esi
    CallAt(c, 0x0011D640, 0x004BB8BD);  // 004BB8B8 call 0x0011D640
    Push(c, 0x7FD88Cu);  // 004BB8BD push 0x7FD88C
    c.ecx = c.esp + 0x18u;  // 004BB8C2 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004BB8CB);  // 004BB8C6 call 0x0011EB50
    Push(c, 0x1u);  // 004BB8CB push 0x01
    Push(c, 0x0u);  // 004BB8CD push 0x00
    Push(c, 0x0u);  // 004BB8CF push 0x00
    c.edx = c.esp + 0x20u;  // 004BB8D1 lea edx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 004BB8D5 push 0xD786B4C
    Push(c, c.edx);  // 004BB8DA push edx
    W32(c.esp + 0x34u, 0x5u);  // 004BB8DB mov dword ptr [esp+0x34], 0x05
    CallAt(c, R32(0x9221C4u), 0x004BB8E9);  // 004BB8E3 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004BB8E9 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 004BB8EC lea ecx, [esp+0x14]
    c.ebp = c.eax;  // 004BB8F0 mov ebp, eax
    W32(c.esp + 0x20u, c.esi);  // 004BB8F2 mov [esp+0x20], esi
    CallAt(c, 0x0011D640, 0x004BB8FB);  // 004BB8F6 call 0x0011D640
    Push(c, c.edi);  // 004BB8FB push edi
    CallAt(c, R32(0x922214u), 0x004BB902);  // 004BB8FC call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004BB902 add esp, 0x04
    if (c.eax != 0) {  // 004BB907 jz 0x004BB913
        Push(c, c.edi);  // 004BB909 push edi
        CallAt(c, R32(0x922540u), 0x004BB910);  // 004BB90A call [0x00922540]
        c.esp = c.esp + 0x4u;  // 004BB910 add esp, 0x04
    }
    Push(c, c.ebx);  // 004BB913 push ebx
    CallAt(c, R32(0x922214u), 0x004BB91A);  // 004BB914 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004BB91A add esp, 0x04
    if (c.eax != 0) {  // 004BB91F jz 0x004BB92B
        Push(c, c.ebx);  // 004BB921 push ebx
        CallAt(c, R32(0x922540u), 0x004BB928);  // 004BB922 call [0x00922540]
        c.esp = c.esp + 0x4u;  // 004BB928 add esp, 0x04
    }
    Push(c, c.ebp);  // 004BB92B push ebp
    CallAt(c, R32(0x922214u), 0x004BB932);  // 004BB92C call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004BB932 add esp, 0x04
    if (c.eax != 0) {  // 004BB937 jz 0x004BB943
        Push(c, c.ebp);  // 004BB939 push ebp
        CallAt(c, R32(0x922540u), 0x004BB940);  // 004BB93A call [0x00922540]
        c.esp = c.esp + 0x4u;  // 004BB940 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x18u);  // 004BB943 mov ecx, [esp+0x18]
    c.edi = Pop(c);  // 004BB947 pop edi
    c.esi = Pop(c);  // 004BB948 pop esi
    c.ebp = Pop(c);  // 004BB949 pop ebp
    c.ebx = Pop(c);  // 004BB94A pop ebx
    W32(c.fs_base, c.ecx);  // 004BB94B mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 004BB952 add esp, 0x14
    return Ret(c);  // 004BB955 ret
}

// BroLvl_tunisia_Event2DeadTanks (004BBE80): the texts event2_tank1_dead, script_model, v_m13_d1, event2_tank2_dead; calls ScriptString_FromText, ScriptString_Release; the script interface's 0x9221C4, 0x922214, 0x922B20, 0x9222F0, 0x922548, 0x922BA0, 0x922BA4; an SEH frame
void BroLvl_tunisia_Event2DeadTanks(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004BBE80 push 0xFFFFFFFF
    Push(c, 0x343B3Cu);  // 004BBE82 push 0x343B3C
    c.eax = R32(c.fs_base);  // 004BBE87 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004BBE8D push eax
    W32(c.fs_base, c.esp);  // 004BBE8E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 004BBE95 sub esp, 0x28
    Push(c, c.ebx);  // 004BBE98 push ebx
    Push(c, c.esi);  // 004BBE99 push esi
    Push(c, c.edi);  // 004BBE9A push edi
    Push(c, 0x7FDA54u);  // 004BBE9B push 0x7FDA54
    c.ecx = c.esp + 0x10u;  // 004BBEA0 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x004BBEA9);  // 004BBEA4 call 0x0011EB50
    Push(c, 0x0u);  // 004BBEA9 push 0x00
    Push(c, 0x0u);  // 004BBEAB push 0x00
    Push(c, 0x0u);  // 004BBEAD push 0x00
    c.eax = c.esp + 0x18u;  // 004BBEAF lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 004BBEB3 push 0xD786B4C
    Push(c, c.eax);  // 004BBEB8 push eax
    W32(c.esp + 0x50u, 0x0u);  // 004BBEB9 mov dword ptr [esp+0x50], 0x00
    CallAt(c, R32(0x9221C4u), 0x004BBEC7);  // 004BBEC1 call [0x009221C4]
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 004BBEC7 or ebx, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 004BBECA add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 004BBECD lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 004BBED1 mov esi, eax
    W32(c.esp + 0x3Cu, c.ebx);  // 004BBED3 mov [esp+0x3C], ebx
    CallAt(c, 0x0011D640, 0x004BBEDC);  // 004BBED7 call 0x0011D640
    Push(c, c.esi);  // 004BBEDC push esi
    CallAt(c, R32(0x922214u), 0x004BBEE3);  // 004BBEDD call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004BBEE3 add esp, 0x04
    if (c.eax != 0) {  // 004BBEE8 jz 0x004BBFA5
        Push(c, 0x83AB98u);  // 004BBEEE push 0x83AB98
        c.ecx = c.esp + 0x10u;  // 004BBEF3 lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x004BBEFC);  // 004BBEF7 call 0x0011EB50
        c.ecx = c.esp + 0x1Cu;  // 004BBEFC lea ecx, [esp+0x1C]
        Push(c, c.esi);  // 004BBF00 push esi
        Push(c, c.ecx);  // 004BBF01 push ecx
        W32(c.esp + 0x44u, 0x1u);  // 004BBF02 mov dword ptr [esp+0x44], 0x01
        CallAt(c, R32(0x922B20u), 0x004BBF10);  // 004BBF0A call [0x00922B20]
        c.edx = R32(c.eax);  // 004BBF10 mov edx, [eax]
        W32(c.esp + 0x18u, c.edx);  // 004BBF12 mov [esp+0x18], edx
        c.ecx = R32(c.eax + 0x4u);  // 004BBF16 mov ecx, [eax+0x04]
        W32(c.esp + 0x1Cu, c.ecx);  // 004BBF19 mov [esp+0x1C], ecx
        c.edx = R32(c.eax + 0x8u);  // 004BBF1D mov edx, [eax+0x08]
        Push(c, 0x0u);  // 004BBF20 push 0x00
        c.eax = c.esp + 0x1Cu;  // 004BBF22 lea eax, [esp+0x1C]
        Push(c, c.eax);  // 004BBF26 push eax
        c.ecx = c.esp + 0x1Cu;  // 004BBF27 lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 004BBF2B push ecx
        W32(c.esp + 0x2Cu, c.edx);  // 004BBF2C mov [esp+0x2C], edx
        CallAt(c, R32(0x9222F0u), 0x004BBF36);  // 004BBF30 call [0x009222F0]
        c.esp = c.esp + 0x14u;  // 004BBF36 add esp, 0x14
        c.ecx = c.esp + 0xCu;  // 004BBF39 lea ecx, [esp+0x0C]
        c.edi = c.eax;  // 004BBF3D mov edi, eax
        W32(c.esp + 0x3Cu, c.ebx);  // 004BBF3F mov [esp+0x3C], ebx
        CallAt(c, 0x0011D640, 0x004BBF48);  // 004BBF43 call 0x0011D640
        Push(c, 0x7FDA48u);  // 004BBF48 push 0x7FDA48
        c.ecx = c.esp + 0x10u;  // 004BBF4D lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x004BBF56);  // 004BBF51 call 0x0011EB50
        Push(c, 0x0u);  // 004BBF56 push 0x00
        c.edx = c.esp + 0x10u;  // 004BBF58 lea edx, [esp+0x10]
        Push(c, c.edx);  // 004BBF5C push edx
        Push(c, c.edi);  // 004BBF5D push edi
        W32(c.esp + 0x48u, 0x2u);  // 004BBF5E mov dword ptr [esp+0x48], 0x02
        CallAt(c, R32(0x922548u), 0x004BBF6C);  // 004BBF66 call [0x00922548]
        c.esp = c.esp + 0xCu;  // 004BBF6C add esp, 0x0C
        c.ecx = c.esp + 0xCu;  // 004BBF6F lea ecx, [esp+0x0C]
        W32(c.esp + 0x3Cu, c.ebx);  // 004BBF73 mov [esp+0x3C], ebx
        CallAt(c, 0x0011D640, 0x004BBF7C);  // 004BBF77 call 0x0011D640
        c.eax = c.esp + 0x1Cu;  // 004BBF7C lea eax, [esp+0x1C]
        Push(c, c.esi);  // 004BBF80 push esi
        Push(c, c.eax);  // 004BBF81 push eax
        CallAt(c, R32(0x922BA0u), 0x004BBF88);  // 004BBF82 call [0x00922BA0]
        c.edx = R32(c.eax);  // 004BBF88 mov edx, [eax]
        Push(c, c.ecx);  // 004BBF8A push ecx
        c.ecx = c.esp;  // 004BBF8B mov ecx, esp
        W32(c.ecx, c.edx);  // 004BBF8D mov [ecx], edx
        c.edx = R32(c.eax + 0x4u);  // 004BBF8F mov edx, [eax+0x04]
        c.eax = R32(c.eax + 0x8u);  // 004BBF92 mov eax, [eax+0x08]
        W32(c.ecx + 0x4u, c.edx);  // 004BBF95 mov [ecx+0x04], edx
        Push(c, c.edi);  // 004BBF98 push edi
        W32(c.ecx + 0x8u, c.eax);  // 004BBF99 mov [ecx+0x08], eax
        CallAt(c, R32(0x922BA4u), 0x004BBFA2);  // 004BBF9C call [0x00922BA4]
        c.esp = c.esp + 0x10u;  // 004BBFA2 add esp, 0x10
    }
    Push(c, 0x7FDA34u);  // 004BBFA5 push 0x7FDA34
    c.ecx = c.esp + 0x10u;  // 004BBFAA lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x004BBFB3);  // 004BBFAE call 0x0011EB50
    Push(c, 0x0u);  // 004BBFB3 push 0x00
    Push(c, 0x0u);  // 004BBFB5 push 0x00
    Push(c, 0x0u);  // 004BBFB7 push 0x00
    c.ecx = c.esp + 0x18u;  // 004BBFB9 lea ecx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 004BBFBD push 0xD786B4C
    Push(c, c.ecx);  // 004BBFC2 push ecx
    W32(c.esp + 0x50u, 0x3u);  // 004BBFC3 mov dword ptr [esp+0x50], 0x03
    CallAt(c, R32(0x9221C4u), 0x004BBFD1);  // 004BBFCB call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004BBFD1 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 004BBFD4 lea ecx, [esp+0x0C]
    c.edi = c.eax;  // 004BBFD8 mov edi, eax
    W32(c.esp + 0x3Cu, c.ebx);  // 004BBFDA mov [esp+0x3C], ebx
    CallAt(c, 0x0011D640, 0x004BBFE3);  // 004BBFDE call 0x0011D640
    Push(c, c.edi);  // 004BBFE3 push edi
    CallAt(c, R32(0x922214u), 0x004BBFEA);  // 004BBFE4 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004BBFEA add esp, 0x04
    if (c.eax != 0) {  // 004BBFEF jz 0x004BC0AC
        Push(c, 0x83AB98u);  // 004BBFF5 push 0x83AB98
        c.ecx = c.esp + 0x10u;  // 004BBFFA lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x004BC003);  // 004BBFFE call 0x0011EB50
        c.edx = c.esp + 0x1Cu;  // 004BC003 lea edx, [esp+0x1C]
        Push(c, c.edi);  // 004BC007 push edi
        Push(c, c.edx);  // 004BC008 push edx
        W32(c.esp + 0x44u, 0x4u);  // 004BC009 mov dword ptr [esp+0x44], 0x04
        CallAt(c, R32(0x922B20u), 0x004BC017);  // 004BC011 call [0x00922B20]
        c.ecx = R32(c.eax);  // 004BC017 mov ecx, [eax]
        W32(c.esp + 0x18u, c.ecx);  // 004BC019 mov [esp+0x18], ecx
        c.edx = R32(c.eax + 0x4u);  // 004BC01D mov edx, [eax+0x04]
        W32(c.esp + 0x1Cu, c.edx);  // 004BC020 mov [esp+0x1C], edx
        c.eax = R32(c.eax + 0x8u);  // 004BC024 mov eax, [eax+0x08]
        Push(c, 0x0u);  // 004BC027 push 0x00
        c.ecx = c.esp + 0x1Cu;  // 004BC029 lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 004BC02D push ecx
        c.edx = c.esp + 0x1Cu;  // 004BC02E lea edx, [esp+0x1C]
        Push(c, c.edx);  // 004BC032 push edx
        W32(c.esp + 0x2Cu, c.eax);  // 004BC033 mov [esp+0x2C], eax
        CallAt(c, R32(0x9222F0u), 0x004BC03D);  // 004BC037 call [0x009222F0]
        c.esp = c.esp + 0x14u;  // 004BC03D add esp, 0x14
        c.ecx = c.esp + 0xCu;  // 004BC040 lea ecx, [esp+0x0C]
        c.esi = c.eax;  // 004BC044 mov esi, eax
        W32(c.esp + 0x3Cu, c.ebx);  // 004BC046 mov [esp+0x3C], ebx
        CallAt(c, 0x0011D640, 0x004BC04F);  // 004BC04A call 0x0011D640
        Push(c, 0x7FDA48u);  // 004BC04F push 0x7FDA48
        c.ecx = c.esp + 0x10u;  // 004BC054 lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x004BC05D);  // 004BC058 call 0x0011EB50
        Push(c, 0x0u);  // 004BC05D push 0x00
        c.eax = c.esp + 0x10u;  // 004BC05F lea eax, [esp+0x10]
        Push(c, c.eax);  // 004BC063 push eax
        Push(c, c.esi);  // 004BC064 push esi
        W32(c.esp + 0x48u, 0x5u);  // 004BC065 mov dword ptr [esp+0x48], 0x05
        CallAt(c, R32(0x922548u), 0x004BC073);  // 004BC06D call [0x00922548]
        c.esp = c.esp + 0xCu;  // 004BC073 add esp, 0x0C
        c.ecx = c.esp + 0xCu;  // 004BC076 lea ecx, [esp+0x0C]
        W32(c.esp + 0x3Cu, c.ebx);  // 004BC07A mov [esp+0x3C], ebx
        CallAt(c, 0x0011D640, 0x004BC083);  // 004BC07E call 0x0011D640
        c.ecx = c.esp + 0x28u;  // 004BC083 lea ecx, [esp+0x28]
        Push(c, c.edi);  // 004BC087 push edi
        Push(c, c.ecx);  // 004BC088 push ecx
        CallAt(c, R32(0x922BA0u), 0x004BC08F);  // 004BC089 call [0x00922BA0]
        Push(c, c.ecx);  // 004BC08F push ecx
        c.ecx = R32(c.eax);  // 004BC090 mov ecx, [eax]
        c.edx = c.esp;  // 004BC092 mov edx, esp
        W32(c.edx, c.ecx);  // 004BC094 mov [edx], ecx
        c.ecx = R32(c.eax + 0x4u);  // 004BC096 mov ecx, [eax+0x04]
        c.eax = R32(c.eax + 0x8u);  // 004BC099 mov eax, [eax+0x08]
        W32(c.edx + 0x4u, c.ecx);  // 004BC09C mov [edx+0x04], ecx
        Push(c, c.esi);  // 004BC09F push esi
        W32(c.edx + 0x8u, c.eax);  // 004BC0A0 mov [edx+0x08], eax
        CallAt(c, R32(0x922BA4u), 0x004BC0A9);  // 004BC0A3 call [0x00922BA4]
        c.esp = c.esp + 0x10u;  // 004BC0A9 add esp, 0x10
    }
    c.ecx = R32(c.esp + 0x34u);  // 004BC0AC mov ecx, [esp+0x34]
    c.edi = Pop(c);  // 004BC0B0 pop edi
    c.esi = Pop(c);  // 004BC0B1 pop esi
    W32(c.fs_base, c.ecx);  // 004BC0B2 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004BC0B9 pop ebx
    c.esp = c.esp + 0x34u;  // 004BC0BA add esp, 0x34
    return Ret(c);  // 004BC0BD ret
}

// BroLvl_tunisia_Event3TankWait (004BC0C0): the texts targetname, event3_tankwait_a, event3_tankwait_b; calls ScriptString_FromText, ScriptString_Release; the script interface's 0x922214, 0x922210, 0x9221D0, 0x92297C, 0x9221A4; an SEH frame
void BroLvl_tunisia_Event3TankWait(X86Context& c) {
    c.eax = R32(c.fs_base);  // 004BC0C0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 004BC0C6 push 0xFFFFFFFF
    Push(c, 0x343B66u);  // 004BC0C8 push 0x343B66
    Push(c, c.eax);  // 004BC0CD push eax
    c.eax = R32(0x921D6Cu);  // 004BC0CE mov eax, [0x00921D6C]
    W32(c.fs_base, c.esp);  // 004BC0D3 mov fs:[0x00000000], esp
    c.ecx = R32(c.eax + 0x844u);  // 004BC0DA mov ecx, [eax+0x844]
    c.esp = c.esp - 0x10u;  // 004BC0E0 sub esp, 0x10
    Push(c, c.ecx);  // 004BC0E3 push ecx
    CallAt(c, R32(0x922214u), 0x004BC0EA);  // 004BC0E4 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004BC0EA add esp, 0x04
    if (c.eax != 0) {  // 004BC0EF jz 0x004BC10F
        c.edx = R32(0x921D6Cu);  // 004BC0F1 mov edx, [0x00921D6C]
        c.eax = R32(c.edx + 0x844u);  // 004BC0F7 mov eax, [edx+0x844]
        Push(c, c.eax);  // 004BC0FD push eax
        CallAt(c, R32(0x922210u), 0x004BC104);  // 004BC0FE call [0x00922210]
        c.esp = c.esp + 0x4u;  // 004BC104 add esp, 0x04
        if (c.eax != 0) goto loc_004BC283;  // 004BC109 jnz 0x004BC283
    }
    c.eax = R32(0x921D6Cu);  // 004BC10F mov eax, [0x00921D6C]
    c.ecx = R32(c.eax + 0x8F4u);  // 004BC114 mov ecx, [eax+0x8F4]
    Push(c, c.ecx);  // 004BC11A push ecx
    CallAt(c, R32(0x922214u), 0x004BC121);  // 004BC11B call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004BC121 add esp, 0x04
    if (c.eax != 0) {  // 004BC126 jz 0x004BC146
        c.edx = R32(0x921D6Cu);  // 004BC128 mov edx, [0x00921D6C]
        c.eax = R32(c.edx + 0x8F4u);  // 004BC12E mov eax, [edx+0x8F4]
        Push(c, c.eax);  // 004BC134 push eax
        CallAt(c, R32(0x922210u), 0x004BC13B);  // 004BC135 call [0x00922210]
        c.esp = c.esp + 0x4u;  // 004BC13B add esp, 0x04
        if (c.eax != 0) goto loc_004BC283;  // 004BC140 jnz 0x004BC283
    }
    Push(c, c.esi);  // 004BC146 push esi
    Push(c, c.edi);  // 004BC147 push edi
    Push(c, 0x82DDA8u);  // 004BC148 push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 004BC14D lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x004BC156);  // 004BC151 call 0x0011EB50
    Push(c, 0x7FDA7Cu);  // 004BC156 push 0x7FDA7C
    c.ecx = c.esp + 0xCu;  // 004BC15B lea ecx, [esp+0x0C]
    W32(c.esp + 0x24u, 0x0u);  // 004BC15F mov dword ptr [esp+0x24], 0x00
    CallAt(c, 0x0011EB50, 0x004BC16C);  // 004BC167 call 0x0011EB50
    Push(c, 0x0u);  // 004BC16C push 0x00
    Push(c, 0x0u);  // 004BC16E push 0x00
    c.eax = c.esp + 0x14u;  // 004BC170 lea eax, [esp+0x14]
    Push(c, c.eax);  // 004BC174 push eax
    c.ecx = c.esp + 0x14u;  // 004BC175 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 004BC179 push ecx
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 004BC17A mov byte ptr [esp+0x30], 0x01
    CallAt(c, R32(0x9221D0u), 0x004BC185);  // 004BC17F call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 004BC185 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 004BC188 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 004BC18C mov esi, eax
    W8(c.esp + 0x20u, uint8_t(0x0u));  // 004BC18E mov byte ptr [esp+0x20], 0x00
    CallAt(c, 0x0011D640, 0x004BC198);  // 004BC193 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 004BC198 lea ecx, [esp+0x0C]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 004BC19C mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004BC1A9);  // 004BC1A4 call 0x0011D640
    Push(c, 0x82DDA8u);  // 004BC1A9 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 004BC1AE lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004BC1B7);  // 004BC1B2 call 0x0011EB50
    Push(c, 0x7FDA68u);  // 004BC1B7 push 0x7FDA68
    c.ecx = c.esp + 0x14u;  // 004BC1BC lea ecx, [esp+0x14]
    W32(c.esp + 0x24u, 0x2u);  // 004BC1C0 mov dword ptr [esp+0x24], 0x02
    CallAt(c, 0x0011EB50, 0x004BC1CD);  // 004BC1C8 call 0x0011EB50
    Push(c, 0x0u);  // 004BC1CD push 0x00
    Push(c, 0x0u);  // 004BC1CF push 0x00
    c.edx = c.esp + 0x1Cu;  // 004BC1D1 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004BC1D5 push edx
    c.eax = c.esp + 0x1Cu;  // 004BC1D6 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 004BC1DA push eax
    W8(c.esp + 0x30u, uint8_t(0x3u));  // 004BC1DB mov byte ptr [esp+0x30], 0x03
    CallAt(c, R32(0x9221D0u), 0x004BC1E6);  // 004BC1E0 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 004BC1E6 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 004BC1E9 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 004BC1ED mov edi, eax
    W8(c.esp + 0x20u, uint8_t(0x2u));  // 004BC1EF mov byte ptr [esp+0x20], 0x02
    CallAt(c, 0x0011D640, 0x004BC1F9);  // 004BC1F4 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 004BC1F9 lea ecx, [esp+0x14]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 004BC1FD mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004BC20A);  // 004BC205 call 0x0011D640
    if (c.esi == 0xFFFFFFFFu) goto loc_004BC281;  // 004BC20D jz 0x004BC281
    if (c.edi == 0xFFFFFFFFu) goto loc_004BC281;  // 004BC212 jz 0x004BC281
    Push(c, 0x2u);  // 004BC214 push 0x02
    Push(c, 0x37FF641Au);  // 004BC216 push 0x37FF641A
    Push(c, c.esi);  // 004BC21B push esi
    CallAt(c, R32(0x92297Cu), 0x004BC222);  // 004BC21C call [0x0092297C]
    Push(c, 0x2u);  // 004BC222 push 0x02
    Push(c, 0x37FF641Au);  // 004BC224 push 0x37FF641A
    Push(c, c.edi);  // 004BC229 push edi
    CallAt(c, R32(0x92297Cu), 0x004BC230);  // 004BC22A call [0x0092297C]
    c.eax = R32(0x921D6Cu);  // 004BC230 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x18u;  // 004BC235 add esp, 0x18
    if (c.eax != 0) {  // 004BC23A jz 0x004BC241
        c.eax = c.eax + 0x4u;  // 004BC23C add eax, 0x04
        goto loc_004BC243;  // 004BC23F jmp 0x004BC243
    }
    c.eax = 0u;  // 004BC241 xor eax, eax
loc_004BC243:
    c.ecx = R32(c.eax);  // 004BC243 mov ecx, [eax]
    Push(c, 0x8B47DCE3u);  // 004BC245 push 0x8B47DCE3
    Push(c, c.ecx);  // 004BC24A push ecx
    CallAt(c, R32(0x9221A4u), 0x004BC251);  // 004BC24B call [0x009221A4]
    c.eax = R32(0x921D6Cu);  // 004BC251 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004BC256 add esp, 0x08
    if (c.eax != 0) {  // 004BC25B jz 0x004BC262
        c.eax = c.eax + 0x4u;  // 004BC25D add eax, 0x04
        goto loc_004BC264;  // 004BC260 jmp 0x004BC264
    }
    c.eax = 0u;  // 004BC262 xor eax, eax
loc_004BC264:
    c.edx = R32(c.eax);  // 004BC264 mov edx, [eax]
    Push(c, 0x4BEAC305u);  // 004BC266 push 0x4BEAC305
    Push(c, c.edx);  // 004BC26B push edx
    CallAt(c, R32(0x9221A4u), 0x004BC272);  // 004BC26C call [0x009221A4]
    c.eax = R32(0x921D6Cu);  // 004BC272 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004BC277 add esp, 0x08
    W8(c.eax + 0x94Cu, uint8_t(0x1u));  // 004BC27A mov byte ptr [eax+0x94C], 0x01
loc_004BC281:
    c.edi = Pop(c);  // 004BC281 pop edi
    c.esi = Pop(c);  // 004BC282 pop esi
loc_004BC283:
    c.ecx = R32(c.esp + 0x10u);  // 004BC283 mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 004BC287 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 004BC28E add esp, 0x1C
    return Ret(c);  // 004BC291 ret
}

// BroLvl_tunisia_SpawnWithFieldEFB05F93 (004BC2A0): the entity checked (0x922214), 0x922B94, spawned (0x922210) and 0x9228CC; its field 0xEFB05F93 set; calls ScrField_hefb05f93_TUNISIA; the script interface's 0x922214, 0x922B94, 0x922210, 0x9228CC
void BroLvl_tunisia_SpawnWithFieldEFB05F93(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 004BC2A0 sub esp, 0x0C
    Push(c, c.esi);  // 004BC2A3 push esi
    c.esi = R32(c.esp + 0x18u);  // 004BC2A4 mov esi, [esp+0x18]
    Push(c, c.esi);  // 004BC2A8 push esi
    CallAt(c, R32(0x922214u), 0x004BC2AF);  // 004BC2A9 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004BC2AF add esp, 0x04
    if (c.eax == 0) goto loc_004BC364;  // 004BC2B4 jz 0x004BC364
    c.eax = R32(0x921D6Cu);  // 004BC2BA mov eax, [0x00921D6C]
    c.eax = R32(c.eax + 0x858u);  // 004BC2BF mov eax, [eax+0x858]
    if (c.esi != c.eax) goto loc_004BC364;  // 004BC2C7 jnz 0x004BC364
    Push(c, 0x3E8u);  // 004BC2CD push 0x3E8
    Push(c, c.eax);  // 004BC2D2 push eax
    CallAt(c, R32(0x922B94u), 0x004BC2D9);  // 004BC2D3 call [0x00922B94]
    c.ecx = R32(0x921D6Cu);  // 004BC2D9 mov ecx, [0x00921D6C]
    c.edx = R32(c.ecx + 0x858u);  // 004BC2DF mov edx, [ecx+0x858]
    c.esp = c.esp + 0x4u;  // 004BC2E5 add esp, 0x04
    c.eax = c.esp;  // 004BC2E8 mov eax, esp
    W32(c.eax, c.edx);  // 004BC2EA mov [eax], edx
    CallAt(c, 0x004BABD0, 0x004BC2F1);  // 004BC2EC call 0x004BABD0
    c.xmm[0] = X86Xmm{};  // 004BC2F1 xorps xmm0, xmm0
    W32(c.eax, c.xmm[0].u[0]);  // 004BC2F4 movss [eax], xmm0
    c.eax = R32(0x921D6Cu);  // 004BC2F8 mov eax, [0x00921D6C]
    c.ecx = R32(c.eax + 0x844u);  // 004BC2FD mov ecx, [eax+0x844]
    Push(c, c.ecx);  // 004BC303 push ecx
    CallAt(c, R32(0x922214u), 0x004BC30A);  // 004BC304 call [0x00922214]
    c.esp = c.esp + 0x8u;  // 004BC30A add esp, 0x08
    if (c.eax == 0) goto loc_004BC364;  // 004BC30F jz 0x004BC364
    c.edx = R32(0x921D6Cu);  // 004BC311 mov edx, [0x00921D6C]
    c.eax = R32(c.edx + 0x844u);  // 004BC317 mov eax, [edx+0x844]
    Push(c, c.eax);  // 004BC31D push eax
    CallAt(c, R32(0x922210u), 0x004BC324);  // 004BC31E call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004BC324 add esp, 0x04
    if (c.eax == 0) goto loc_004BC364;  // 004BC329 jz 0x004BC364
    c.xmm[0] = X86Xmm{};  // 004BC32B xorps xmm0, xmm0
    c.ecx = R32(0x921D6Cu);  // 004BC32E mov ecx, [0x00921D6C]
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 004BC334 movss [esp+0x04], xmm0
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 004BC33A movss [esp+0x08], xmm0
    LoadSS(c, 0, R32(0x83ECD8u));  // 004BC340 movss xmm0, dword ptr [0x0083ECD8]
    c.eax = c.esp + 0x4u;  // 004BC348 lea eax, [esp+0x04]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 004BC34C movss [esp+0x0C], xmm0
    c.edx = R32(c.ecx + 0x844u);  // 004BC352 mov edx, [ecx+0x844]
    Push(c, c.eax);  // 004BC358 push eax
    Push(c, c.edx);  // 004BC359 push edx
    Push(c, c.esi);  // 004BC35A push esi
    CallAt(c, R32(0x9228CCu), 0x004BC361);  // 004BC35B call [0x009228CC]
    c.esp = c.esp + 0xCu;  // 004BC361 add esp, 0x0C
loc_004BC364:
    c.esi = Pop(c);  // 004BC364 pop esi
    c.esp = c.esp + 0xCu;  // 004BC365 add esp, 0x0C
    return Ret(c);  // 004BC368 ret
}

// BroLvl_tunisia_SpawnAndCall9228CC (004BC370): the entity checked (0x922214), spawned (0x922210) and 0x9228CC called; the script interface's 0x922214, 0x922210, 0x9228CC
void BroLvl_tunisia_SpawnAndCall9228CC(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 004BC370 sub esp, 0x0C
    Push(c, c.esi);  // 004BC373 push esi
    c.esi = R32(c.esp + 0x18u);  // 004BC374 mov esi, [esp+0x18]
    Push(c, c.esi);  // 004BC378 push esi
    CallAt(c, R32(0x922214u), 0x004BC37F);  // 004BC379 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004BC37F add esp, 0x04
    if (c.eax == 0) goto loc_004BC40B;  // 004BC384 jz 0x004BC40B
    Push(c, c.esi);  // 004BC38A push esi
    CallAt(c, R32(0x922210u), 0x004BC391);  // 004BC38B call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004BC391 add esp, 0x04
    if (c.eax == 0) goto loc_004BC40B;  // 004BC396 jz 0x004BC40B
    c.eax = R32(0x921D6Cu);  // 004BC398 mov eax, [0x00921D6C]
    if (c.esi != R32(c.eax + 0x858u)) goto loc_004BC40B;  // 004BC3A3 jnz 0x004BC40B
    c.eax = R32(c.eax + 0x8F4u);  // 004BC3A5 mov eax, [eax+0x8F4]
    Push(c, c.eax);  // 004BC3AB push eax
    CallAt(c, R32(0x922214u), 0x004BC3B2);  // 004BC3AC call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004BC3B2 add esp, 0x04
    if (c.eax == 0) goto loc_004BC40B;  // 004BC3B7 jz 0x004BC40B
    c.ecx = R32(0x921D6Cu);  // 004BC3B9 mov ecx, [0x00921D6C]
    c.eax = R32(c.ecx + 0x8F4u);  // 004BC3BF mov eax, [ecx+0x8F4]
    Push(c, c.eax);  // 004BC3C5 push eax
    CallAt(c, R32(0x922210u), 0x004BC3CC);  // 004BC3C6 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004BC3CC add esp, 0x04
    if (c.eax == 0) goto loc_004BC40B;  // 004BC3D1 jz 0x004BC40B
    c.xmm[0] = X86Xmm{};  // 004BC3D3 xorps xmm0, xmm0
    c.eax = R32(0x921D6Cu);  // 004BC3D6 mov eax, [0x00921D6C]
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 004BC3DB movss [esp+0x04], xmm0
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 004BC3E1 movss [esp+0x08], xmm0
    LoadSS(c, 0, R32(0x83ECD8u));  // 004BC3E7 movss xmm0, dword ptr [0x0083ECD8]
    c.edx = c.esp + 0x4u;  // 004BC3EF lea edx, [esp+0x04]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 004BC3F3 movss [esp+0x0C], xmm0
    c.ecx = R32(c.eax + 0x8F4u);  // 004BC3F9 mov ecx, [eax+0x8F4]
    Push(c, c.edx);  // 004BC3FF push edx
    Push(c, c.ecx);  // 004BC400 push ecx
    Push(c, c.esi);  // 004BC401 push esi
    CallAt(c, R32(0x9228CCu), 0x004BC408);  // 004BC402 call [0x009228CC]
    c.esp = c.esp + 0xCu;  // 004BC408 add esp, 0x0C
loc_004BC40B:
    c.esi = Pop(c);  // 004BC40B pop esi
    c.esp = c.esp + 0xCu;  // 004BC40C add esp, 0x0C
    return Ret(c);  // 004BC40F ret
}

// Scr_StartThread_ent_ent_TUNISIA (004BC8F0): calls ScriptString_Release; the script interface's 0x9221C4, 0x922214, 0x922928, 0x92216C; an SEH frame
void Scr_StartThread_ent_ent_TUNISIA(X86Context& c) {
    c.eax = R32(c.fs_base);  // 004BC8F0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 004BC8F6 push 0xFFFFFFFF
    Push(c, 0x343BB6u);  // 004BC8F8 push 0x343BB6
    Push(c, c.eax);  // 004BC8FD push eax
    W32(c.fs_base, c.esp);  // 004BC8FE mov fs:[0x00000000], esp
    Push(c, c.esi);  // 004BC905 push esi
    Push(c, 0x0u);  // 004BC906 push 0x00
    Push(c, 0x0u);  // 004BC908 push 0x00
    Push(c, 0x0u);  // 004BC90A push 0x00
    c.eax = c.esp + 0x20u;  // 004BC90C lea eax, [esp+0x20]
    Push(c, 0xEE2890D4u);  // 004BC910 push 0xEE2890D4
    Push(c, c.eax);  // 004BC915 push eax
    W32(c.esp + 0x20u, 0x0u);  // 004BC916 mov dword ptr [esp+0x20], 0x00
    CallAt(c, R32(0x9221C4u), 0x004BC924);  // 004BC91E call [0x009221C4]
    c.esi = c.eax;  // 004BC924 mov esi, eax
    Push(c, c.esi);  // 004BC926 push esi
    CallAt(c, R32(0x922214u), 0x004BC92D);  // 004BC927 call [0x00922214]
    c.esp = c.esp + 0x18u;  // 004BC92D add esp, 0x18
    if (c.eax == 0) goto loc_004BC971;  // 004BC932 jz 0x004BC971
    Push(c, 0x10u);  // 004BC934 push 0x10
    CallAt(c, R32(0x922928u), 0x004BC93C);  // 004BC936 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004BC93C add esp, 0x04
    if (c.eax != 0) {  // 004BC941 jz 0x004BC95C
        c.ecx = R32(c.esp + 0x18u);  // 004BC943 mov ecx, [esp+0x18]
        W32(c.eax, 0x7F4A28u);  // 004BC947 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x1288E0u);  // 004BC94D mov dword ptr [eax+0x04], 0x1288E0
        W32(c.eax + 0x8u, c.esi);  // 004BC954 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 004BC957 mov [eax+0x0C], ecx
        goto loc_004BC95E;  // 004BC95A jmp 0x004BC95E
    }
    c.eax = 0u;  // 004BC95C xor eax, eax
loc_004BC95E:
    Push(c, 0x0u);  // 004BC95E push 0x00
    Push(c, c.eax);  // 004BC960 push eax
    Push(c, c.esi);  // 004BC961 push esi
    Push(c, 0x0u);  // 004BC962 push 0x00
    Push(c, 0x0u);  // 004BC964 push 0x00
    Push(c, 0x0u);  // 004BC966 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004BC96E);  // 004BC968 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004BC96E add esp, 0x18
loc_004BC971:
    c.ecx = c.esp + 0x14u;  // 004BC971 lea ecx, [esp+0x14]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 004BC975 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004BC982);  // 004BC97D call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 004BC982 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 004BC986 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004BC98D pop esi
    c.esp = c.esp + 0xCu;  // 004BC98E add esp, 0x0C
    return Ret(c);  // 004BC991 ret
}

// BroLvl_tunisia_Event4RifleInfantry (004BCBC0): the texts event4_rifle1_spawner, event4_rifle2_spawner, event4_rifleinfantry; calls ScriptString_FromText, ScriptString_Release, ScriptString_Copy; the script interface's 0x9221C4, 0x922520, 0x922214, 0x922C1C, 0x922D94; an SEH frame
void BroLvl_tunisia_Event4RifleInfantry(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004BCBC0 push 0xFFFFFFFF
    Push(c, 0x343C02u);  // 004BCBC2 push 0x343C02
    c.eax = R32(c.fs_base);  // 004BCBC7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004BCBCD push eax
    W32(c.fs_base, c.esp);  // 004BCBCE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 004BCBD5 sub esp, 0x0C
    Push(c, c.ebx);  // 004BCBD8 push ebx
    Push(c, c.esi);  // 004BCBD9 push esi
    Push(c, c.edi);  // 004BCBDA push edi
    Push(c, 0x7FDBA8u);  // 004BCBDB push 0x7FDBA8
    c.ecx = c.esp + 0x10u;  // 004BCBE0 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x004BCBE9);  // 004BCBE4 call 0x0011EB50
    Push(c, 0x0u);  // 004BCBE9 push 0x00
    Push(c, 0x0u);  // 004BCBEB push 0x00
    Push(c, 0x0u);  // 004BCBED push 0x00
    c.eax = c.esp + 0x18u;  // 004BCBEF lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 004BCBF3 push 0xD786B4C
    Push(c, c.eax);  // 004BCBF8 push eax
    W32(c.esp + 0x34u, 0x0u);  // 004BCBF9 mov dword ptr [esp+0x34], 0x00
    CallAt(c, R32(0x9221C4u), 0x004BCC07);  // 004BCC01 call [0x009221C4]
    Push(c, 0x0u);  // 004BCC07 push 0x00
    Push(c, c.eax);  // 004BCC09 push eax
    CallAt(c, R32(0x922520u), 0x004BCC10);  // 004BCC0A call [0x00922520]
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 004BCC10 or ebx, 0xFFFFFFFF
    c.esp = c.esp + 0x1Cu;  // 004BCC13 add esp, 0x1C
    c.ecx = c.esp + 0xCu;  // 004BCC16 lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 004BCC1A mov esi, eax
    W32(c.esp + 0x20u, c.ebx);  // 004BCC1C mov [esp+0x20], ebx
    CallAt(c, 0x0011D640, 0x004BCC25);  // 004BCC20 call 0x0011D640
    Push(c, 0x7FDB90u);  // 004BCC25 push 0x7FDB90
    c.ecx = c.esp + 0x10u;  // 004BCC2A lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x004BCC33);  // 004BCC2E call 0x0011EB50
    Push(c, 0x0u);  // 004BCC33 push 0x00
    Push(c, 0x0u);  // 004BCC35 push 0x00
    Push(c, 0x0u);  // 004BCC37 push 0x00
    c.ecx = c.esp + 0x18u;  // 004BCC39 lea ecx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 004BCC3D push 0xD786B4C
    Push(c, c.ecx);  // 004BCC42 push ecx
    W32(c.esp + 0x34u, 0x1u);  // 004BCC43 mov dword ptr [esp+0x34], 0x01
    CallAt(c, R32(0x9221C4u), 0x004BCC51);  // 004BCC4B call [0x009221C4]
    Push(c, 0x0u);  // 004BCC51 push 0x00
    Push(c, c.eax);  // 004BCC53 push eax
    CallAt(c, R32(0x922520u), 0x004BCC5A);  // 004BCC54 call [0x00922520]
    c.esp = c.esp + 0x1Cu;  // 004BCC5A add esp, 0x1C
    c.ecx = c.esp + 0xCu;  // 004BCC5D lea ecx, [esp+0x0C]
    c.edi = c.eax;  // 004BCC61 mov edi, eax
    W32(c.esp + 0x20u, c.ebx);  // 004BCC63 mov [esp+0x20], ebx
    CallAt(c, 0x0011D640, 0x004BCC6C);  // 004BCC67 call 0x0011D640
    Push(c, c.esi);  // 004BCC6C push esi
    CallAt(c, R32(0x922214u), 0x004BCC73);  // 004BCC6D call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004BCC73 add esp, 0x04
    if (c.eax == 0) goto loc_004BCD21;  // 004BCC78 jz 0x004BCD21
    Push(c, c.edi);  // 004BCC7E push edi
    CallAt(c, R32(0x922214u), 0x004BCC85);  // 004BCC7F call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004BCC85 add esp, 0x04
    if (c.eax == 0) goto loc_004BCD21;  // 004BCC8A jz 0x004BCD21
    Push(c, 0x7FDB78u);  // 004BCC90 push 0x7FDB78
    c.ecx = c.esp + 0x10u;  // 004BCC95 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x004BCC9E);  // 004BCC99 call 0x0011EB50
    Push(c, c.ecx);  // 004BCC9E push ecx
    c.edx = c.esp + 0x10u;  // 004BCC9F lea edx, [esp+0x10]
    c.ecx = c.esp;  // 004BCCA3 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 004BCCA5 mov [esp+0x18], esp
    Push(c, c.edx);  // 004BCCA9 push edx
    W32(c.esp + 0x28u, 0x2u);  // 004BCCAA mov dword ptr [esp+0x28], 0x02
    CallAt(c, 0x0011D5E0, 0x004BCCB7);  // 004BCCB2 call 0x0011D5E0
    Push(c, c.esi);  // 004BCCB7 push esi
    CallAt(c, R32(0x922C1Cu), 0x004BCCBE);  // 004BCCB8 call [0x00922C1C]
    c.esp = c.esp + 0x8u;  // 004BCCBE add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 004BCCC1 lea ecx, [esp+0x0C]
    W32(c.esp + 0x20u, c.ebx);  // 004BCCC5 mov [esp+0x20], ebx
    CallAt(c, 0x0011D640, 0x004BCCCE);  // 004BCCC9 call 0x0011D640
    Push(c, 0x7FDB78u);  // 004BCCCE push 0x7FDB78
    c.ecx = c.esp + 0x14u;  // 004BCCD3 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004BCCDC);  // 004BCCD7 call 0x0011EB50
    Push(c, c.ecx);  // 004BCCDC push ecx
    c.eax = c.esp + 0x14u;  // 004BCCDD lea eax, [esp+0x14]
    c.ecx = c.esp;  // 004BCCE1 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 004BCCE3 mov [esp+0x18], esp
    Push(c, c.eax);  // 004BCCE7 push eax
    W32(c.esp + 0x28u, 0x3u);  // 004BCCE8 mov dword ptr [esp+0x28], 0x03
    CallAt(c, 0x0011D5E0, 0x004BCCF5);  // 004BCCF0 call 0x0011D5E0
    Push(c, c.edi);  // 004BCCF5 push edi
    CallAt(c, R32(0x922C1Cu), 0x004BCCFC);  // 004BCCF6 call [0x00922C1C]
    c.esp = c.esp + 0x8u;  // 004BCCFC add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 004BCCFF lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, c.ebx);  // 004BCD03 mov [esp+0x20], ebx
    CallAt(c, 0x0011D640, 0x004BCD0C);  // 004BCD07 call 0x0011D640
    Push(c, 0x0u);  // 004BCD0C push 0x00
    Push(c, c.esi);  // 004BCD0E push esi
    CallAt(c, R32(0x922D94u), 0x004BCD15);  // 004BCD0F call [0x00922D94]
    Push(c, 0x0u);  // 004BCD15 push 0x00
    Push(c, c.edi);  // 004BCD17 push edi
    CallAt(c, R32(0x922D94u), 0x004BCD1E);  // 004BCD18 call [0x00922D94]
    c.esp = c.esp + 0x10u;  // 004BCD1E add esp, 0x10
loc_004BCD21:
    c.ecx = R32(c.esp + 0x18u);  // 004BCD21 mov ecx, [esp+0x18]
    c.edi = Pop(c);  // 004BCD25 pop edi
    c.esi = Pop(c);  // 004BCD26 pop esi
    W32(c.fs_base, c.ecx);  // 004BCD27 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004BCD2E pop ebx
    c.esp = c.esp + 0x18u;  // 004BCD2F add esp, 0x18
    return Ret(c);  // 004BCD32 ret
}

// BroLvl_tunisia_SetKeyField_BE090 (004BE090): a piece of FUN_004bd670 (+0xA20); a key table field of the entity set (ScriptKeyTable_Find, KeyTable_Set); calls ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set
void BroLvl_tunisia_SetKeyField_BE090(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 004BE090 mov eax, [esp+0x08]
    Push(c, c.esi);  // 004BE094 push esi
    Push(c, c.eax);  // 004BE095 push eax
    CallAt(c, 0x0011DB20, 0x004BE09B);  // 004BE096 call 0x0011DB20
    c.esi = c.eax;  // 004BE09B mov esi, eax
    c.esp = c.esp + 0x4u;  // 004BE09D add esp, 0x04
    if (c.esi == 0) {  // 004BE0A2 jnz 0x004BE0A9
        c.esi = 0x922E94u;  // 004BE0A4 mov esi, 0x922E94
    }
    Push(c, 0xEFB05F93u);  // 004BE0A9 push 0xEFB05F93
    c.ecx = c.esi;  // 004BE0AE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004BE0B5);  // 004BE0B0 call 0x0011DB70
    if (c.eax == 0) {  // 004BE0B7 jnz 0x004BE0D8
        LoadSS(c, 0, R32(0x922EACu));  // 004BE0B9 movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 004BE0C1 movss [esp+0x0C], xmm0
        c.ecx = R32(c.esp + 0xCu);  // 004BE0C7 mov ecx, [esp+0x0C]
        Push(c, c.ecx);  // 004BE0CB push ecx
        Push(c, 0xEFB05F93u);  // 004BE0CC push 0xEFB05F93
        c.ecx = c.esi;  // 004BE0D1 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x004BE0D8);  // 004BE0D3 call 0x0011EA10
    }
    c.xmm[0] = X86Xmm{};  // 004BE0D8 xorps xmm0, xmm0
    W32(c.eax, c.xmm[0].u[0]);  // 004BE0DB movss [eax], xmm0
    c.esi = Pop(c);  // 004BE0DF pop esi
    return Ret(c);  // 004BE0E0 ret
}

// BroLvl_tunisia_SetKeyField_BE0F0 (004BE0F0): a piece of FUN_004bd670 (+0xA80); a key table field of the entity set (ScriptKeyTable_Find, KeyTable_Set); calls ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set
void BroLvl_tunisia_SetKeyField_BE0F0(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 004BE0F0 mov eax, [esp+0x08]
    Push(c, c.esi);  // 004BE0F4 push esi
    Push(c, c.eax);  // 004BE0F5 push eax
    CallAt(c, 0x0011DB20, 0x004BE0FB);  // 004BE0F6 call 0x0011DB20
    c.esi = c.eax;  // 004BE0FB mov esi, eax
    c.esp = c.esp + 0x4u;  // 004BE0FD add esp, 0x04
    if (c.esi == 0) {  // 004BE102 jnz 0x004BE109
        c.esi = 0x922E94u;  // 004BE104 mov esi, 0x922E94
    }
    Push(c, 0xEFB05F93u);  // 004BE109 push 0xEFB05F93
    c.ecx = c.esi;  // 004BE10E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004BE115);  // 004BE110 call 0x0011DB70
    if (c.eax == 0) {  // 004BE117 jnz 0x004BE138
        LoadSS(c, 0, R32(0x922EACu));  // 004BE119 movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 004BE121 movss [esp+0x0C], xmm0
        c.ecx = R32(c.esp + 0xCu);  // 004BE127 mov ecx, [esp+0x0C]
        Push(c, c.ecx);  // 004BE12B push ecx
        Push(c, 0xEFB05F93u);  // 004BE12C push 0xEFB05F93
        c.ecx = c.esi;  // 004BE131 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x004BE138);  // 004BE133 call 0x0011EA10
    }
    LoadSS(c, 0, R32(0x83EB20u));  // 004BE138 movss xmm0, dword ptr [0x0083EB20]
    W32(c.eax, c.xmm[0].u[0]);  // 004BE140 movss [eax], xmm0
    c.esi = Pop(c);  // 004BE144 pop esi
    return Ret(c);  // 004BE145 ret
}

// BroLvl_tunisia_SetKeyFieldAndNotify (004BE820): a key table field set, 0x9221A4 and 0x9228D0 called; calls ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set; the script interface's 0x9221A4, 0x9228D0
void BroLvl_tunisia_SetKeyFieldAndNotify(X86Context& c) {
    Push(c, c.esi);  // 004BE820 push esi
    c.esi = R32(c.esp + 0x8u);  // 004BE821 mov esi, [esp+0x08]
    Push(c, 0xA79D83C5u);  // 004BE825 push 0xA79D83C5
    Push(c, c.esi);  // 004BE82A push esi
    CallAt(c, R32(0x9221A4u), 0x004BE831);  // 004BE82B call [0x009221A4]
    Push(c, c.esi);  // 004BE831 push esi
    CallAt(c, R32(0x9228D0u), 0x004BE838);  // 004BE832 call [0x009228D0]
    Push(c, c.esi);  // 004BE838 push esi
    CallAt(c, 0x0011DB20, 0x004BE83E);  // 004BE839 call 0x0011DB20
    c.esi = c.eax;  // 004BE83E mov esi, eax
    c.esp = c.esp + 0x10u;  // 004BE840 add esp, 0x10
    if (c.esi == 0) {  // 004BE845 jnz 0x004BE84C
        c.esi = 0x922E94u;  // 004BE847 mov esi, 0x922E94
    }
    Push(c, 0xED4F70C4u);  // 004BE84C push 0xED4F70C4
    c.ecx = c.esi;  // 004BE851 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004BE858);  // 004BE853 call 0x0011DB70
    if (c.eax == 0) {  // 004BE85A jnz 0x004BE876
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 004BE85C mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x8u, uint8_t((c.eax & 0xFF)));  // 004BE861 mov byte ptr [esp+0x08], al
        c.ecx = R32(c.esp + 0x8u);  // 004BE865 mov ecx, [esp+0x08]
        Push(c, c.ecx);  // 004BE869 push ecx
        Push(c, 0xED4F70C4u);  // 004BE86A push 0xED4F70C4
        c.ecx = c.esi;  // 004BE86F mov ecx, esi
        CallAt(c, 0x0011EA10, 0x004BE876);  // 004BE871 call 0x0011EA10
    }
    W8(c.eax, uint8_t(0x1u));  // 004BE876 mov byte ptr [eax], 0x01
    c.esi = Pop(c);  // 004BE879 pop esi
    return Ret(c);  // 004BE87A ret
}

// BroLvl_tunisia_PlayerIsHereWait (004BEB80): the node of the entity's string found by targetname and the entity sent there (0x92297C) and notified (0x9221A4) by its playerishere name (FUN_004b3d70); the texts targetname; calls ScrHandle_GetString2B48, ScriptString_Release, ScriptString_FromText, FUN_004b3d70, Scr_HashScriptString; the script interface's 0x922214, 0x9221D0, 0x92297C, 0x9221A4; an SEH frame
void BroLvl_tunisia_PlayerIsHereWait(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 004BEB80 push 0xFFFFFFFF
    Push(c, 0x343E1Eu);  // 004BEB82 push 0x343E1E
    c.eax = R32(c.fs_base);  // 004BEB87 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004BEB8D push eax
    W32(c.fs_base, c.esp);  // 004BEB8E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 004BEB95 sub esp, 0x14
    Push(c, c.ebx);  // 004BEB98 push ebx
    c.ebx = 0u;  // 004BEB99 xor ebx, ebx
    W32(c.esp + 0x10u, c.ebx);  // 004BEB9B mov [esp+0x10], ebx
    c.eax = R32(c.esp + 0x28u);  // 004BEB9F mov eax, [esp+0x28]
    Push(c, c.esi);  // 004BEBA3 push esi
    Push(c, c.eax);  // 004BEBA4 push eax
    c.esi = c.esi | 0xFFFFFFFFu;  // 004BEBA5 or esi, 0xFFFFFFFF
    CallAt(c, R32(0x922214u), 0x004BEBAE);  // 004BEBA8 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004BEBAE add esp, 0x04
    if (c.eax != 0) {  // 004BEBB3 jz 0x004BEBD1
        c.ecx = c.esp + 0xCu;  // 004BEBB5 lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 004BEBB9 push ecx
        c.ecx = c.esp + 0x30u;  // 004BEBBA lea ecx, [esp+0x30]
        CallAt(c, 0x00119E50, 0x004BEBC3);  // 004BEBBE call 0x00119E50
        ua = R32(c.eax); ub = 0x0u;
        c.ebx = 0x1u;  // 004BEBC6 mov ebx, 0x01
        W8(c.esp + 0xBu, uint8_t((c.ebx & 0xFF)));  // 004BEBCB mov byte ptr [esp+0x0B], bl
        if (ua != ub) goto loc_004BEBD6;  // 004BEBCF jnz 0x004BEBD6
    }
    W8(c.esp + 0xBu, uint8_t(0x0u));  // 004BEBD1 mov byte ptr [esp+0x0B], 0x00
loc_004BEBD6:
    if (((c.ebx & 0xFF) & 0x1u) != 0) {  // 004BEBD9 jz 0x004BEBE4
        c.ecx = c.esp + 0xCu;  // 004BEBDB lea ecx, [esp+0x0C]
        CallAt(c, 0x0011D640, 0x004BEBE4);  // 004BEBDF call 0x0011D640
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xBu)));  // 004BEBE4 mov al, byte ptr [esp+0x0B]
    if ((c.eax & 0xFF) != 0) {  // 004BEBEA jz 0x004BEC4E
        Push(c, 0x82DDA8u);  // 004BEBEC push 0x82DDA8
        c.ecx = c.esp + 0x10u;  // 004BEBF1 lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x004BEBFA);  // 004BEBF5 call 0x0011EB50
        c.edx = c.esp + 0x14u;  // 004BEBFA lea edx, [esp+0x14]
        Push(c, c.edx);  // 004BEBFE push edx
        c.ecx = c.esp + 0x30u;  // 004BEBFF lea ecx, [esp+0x30]
        W32(c.esp + 0x28u, 0x0u);  // 004BEC03 mov dword ptr [esp+0x28], 0x00
        CallAt(c, 0x00119E50, 0x004BEC10);  // 004BEC0B call 0x00119E50
        Push(c, 0x0u);  // 004BEC10 push 0x00
        Push(c, 0x0u);  // 004BEC12 push 0x00
        c.ecx = c.esp + 0x14u;  // 004BEC14 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004BEC18 push ecx
        Push(c, c.eax);  // 004BEC19 push eax
        W8(c.esp + 0x34u, uint8_t(0x1u));  // 004BEC1A mov byte ptr [esp+0x34], 0x01
        CallAt(c, R32(0x9221D0u), 0x004BEC25);  // 004BEC1F call [0x009221D0]
        c.esp = c.esp + 0x10u;  // 004BEC25 add esp, 0x10
        c.ecx = c.esp + 0x14u;  // 004BEC28 lea ecx, [esp+0x14]
        c.esi = c.eax;  // 004BEC2C mov esi, eax
        W8(c.esp + 0x24u, uint8_t(0x0u));  // 004BEC2E mov byte ptr [esp+0x24], 0x00
        CallAt(c, 0x0011D640, 0x004BEC38);  // 004BEC33 call 0x0011D640
        c.ecx = c.esp + 0xCu;  // 004BEC38 lea ecx, [esp+0x0C]
        W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 004BEC3C mov dword ptr [esp+0x24], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x004BEC49);  // 004BEC44 call 0x0011D640
        if (c.esi == 0xFFFFFFFFu) goto loc_004BECB1;  // 004BEC4C jz 0x004BECB1
    }
    Push(c, 0x1u);  // 004BEC4E push 0x01
    Push(c, 0xE40AB298u);  // 004BEC50 push 0xE40AB298
    Push(c, c.esi);  // 004BEC55 push esi
    CallAt(c, R32(0x92297Cu), 0x004BEC5C);  // 004BEC56 call [0x0092297C]
    c.edx = c.esp + 0x1Cu;  // 004BEC5C lea edx, [esp+0x1C]
    Push(c, c.esi);  // 004BEC60 push esi
    Push(c, c.edx);  // 004BEC61 push edx
    CallAt(c, 0x004B3D70, 0x004BEC67);  // 004BEC62 call 0x004B3D70
    c.esp = c.esp + 0x14u;  // 004BEC67 add esp, 0x14
    c.eax = R32(0x921D6Cu);  // 004BEC6A mov eax, [0x00921D6C]
    ua = c.eax;
    W32(c.esp + 0x24u, 0x2u);  // 004BEC71 mov dword ptr [esp+0x24], 0x02
    if (ua != 0) {  // 004BEC79 jz 0x004BEC80
        c.esi = c.eax + 0x4u;  // 004BEC7B lea esi, [eax+0x04]
        goto loc_004BEC82;  // 004BEC7E jmp 0x004BEC82
    }
    c.esi = 0u;  // 004BEC80 xor esi, esi
loc_004BEC82:
    c.eax = c.esp + 0x10u;  // 004BEC82 lea eax, [esp+0x10]
    Push(c, c.eax);  // 004BEC86 push eax
    c.ecx = c.esp + 0x1Cu;  // 004BEC87 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004BEC8B push ecx
    CallAt(c, 0x0011D8B0, 0x004BEC91);  // 004BEC8C call 0x0011D8B0
    c.eax = R32(c.eax);  // 004BEC91 mov eax, [eax]
    c.ecx = R32(c.esi);  // 004BEC93 mov ecx, [esi]
    Push(c, c.eax);  // 004BEC95 push eax
    Push(c, c.ecx);  // 004BEC96 push ecx
    CallAt(c, R32(0x9221A4u), 0x004BEC9D);  // 004BEC97 call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 004BEC9D add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 004BECA0 lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 004BECA4 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004BECB1);  // 004BECAC call 0x0011D640
loc_004BECB1:
    c.ecx = R32(c.esp + 0x1Cu);  // 004BECB1 mov ecx, [esp+0x1C]
    c.esi = Pop(c);  // 004BECB5 pop esi
    c.ebx = Pop(c);  // 004BECB6 pop ebx
    W32(c.fs_base, c.ecx);  // 004BECB7 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x20u;  // 004BECBE add esp, 0x20
    return Ret(c);  // 004BECC1 ret
}

// BroLvl_tunisia_SetKeyField_BEE60 (004BEE60): a piece of FUN_004bed20 (+0x140); a key table field of the entity set (ScriptKeyTable_Find, KeyTable_Set); calls ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set
void BroLvl_tunisia_SetKeyField_BEE60(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 004BEE60 mov eax, [esp+0x04]
    Push(c, c.esi);  // 004BEE64 push esi
    Push(c, c.eax);  // 004BEE65 push eax
    CallAt(c, 0x0011DB20, 0x004BEE6B);  // 004BEE66 call 0x0011DB20
    c.esi = c.eax;  // 004BEE6B mov esi, eax
    c.esp = c.esp + 0x4u;  // 004BEE6D add esp, 0x04
    if (c.esi == 0) {  // 004BEE72 jnz 0x004BEE79
        c.esi = 0x922E94u;  // 004BEE74 mov esi, 0x922E94
    }
    Push(c, 0x9AF3E4C4u);  // 004BEE79 push 0x9AF3E4C4
    c.ecx = c.esi;  // 004BEE7E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004BEE85);  // 004BEE80 call 0x0011DB70
    if (c.eax == 0) {  // 004BEE87 jnz 0x004BEE96
        Push(c, c.eax);  // 004BEE89 push eax
        Push(c, 0x9AF3E4C4u);  // 004BEE8A push 0x9AF3E4C4
        c.ecx = c.esi;  // 004BEE8F mov ecx, esi
        CallAt(c, 0x0011EA10, 0x004BEE96);  // 004BEE91 call 0x0011EA10
    }
    c.esi = Pop(c);  // 004BEE96 pop esi
    return Ret(c);  // 004BEE97 ret
}

// BroLvl_tunisia_KubelwagenDeath_Push (004BF180): a piece of BroLvl_tunisia_KubelwagenDeath (+0x2E0); the entity appended to the slot array 0xE104FD5C; calls ScrField_Slot_E104FD5C, DynArray_PushBack
void BroLvl_tunisia_KubelwagenDeath_Push(X86Context& c) {
    c.eax = c.esp + 0x8u;  // 004BF180 lea eax, [esp+0x08]
    Push(c, c.eax);  // 004BF184 push eax
    Push(c, c.ecx);  // 004BF185 push ecx
    c.ecx = R32(c.esp + 0xCu);  // 004BF186 mov ecx, [esp+0x0C]
    c.eax = c.esp;  // 004BF18A mov eax, esp
    W32(c.eax, c.ecx);  // 004BF18C mov [eax], ecx
    CallAt(c, 0x00146CE0, 0x004BF193);  // 004BF18E call 0x00146CE0
    c.esp = c.esp + 0x4u;  // 004BF193 add esp, 0x04
    c.ecx = c.eax;  // 004BF196 mov ecx, eax
    CallAt(c, 0x00015B50, 0x004BF19D);  // 004BF198 call 0x00015B50
    return Ret(c);  // 004BF19D ret
}

// BroLvl_tunisia_AttachHalftrackDrones (004BF1A0): the texts script_model, driver, c_1stInfafr_01, gunner, passenger_, passenger; calls ScriptString_FromText, ScriptString_Release, ScriptString_Copy, DynArray_PushBack, Call16DAE0_Args_16F6B0, ScrString_AppendInt, Call16DAE0_Args_16F790; the script interface's 0x922B20, 0x9222F0, 0x922B54, 0x922674; a loop; an SEH frame
void BroLvl_tunisia_AttachHalftrackDrones(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004BF1A0 push 0xFFFFFFFF
    Push(c, 0x343E9Cu);  // 004BF1A2 push 0x343E9C
    c.eax = R32(c.fs_base);  // 004BF1A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004BF1AD push eax
    W32(c.fs_base, c.esp);  // 004BF1AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 004BF1B5 sub esp, 0x28
    Push(c, c.ebx);  // 004BF1B8 push ebx
    Push(c, c.ebp);  // 004BF1B9 push ebp
    Push(c, c.esi);  // 004BF1BA push esi
    Push(c, c.edi);  // 004BF1BB push edi
    Push(c, 0x83AB98u);  // 004BF1BC push 0x83AB98
    c.ecx = c.esp + 0x14u;  // 004BF1C1 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004BF1CA);  // 004BF1C5 call 0x0011EB50
    c.ebx = R32(c.esp + 0x48u);  // 004BF1CA mov ebx, [esp+0x48]
    c.eax = c.esp + 0x2Cu;  // 004BF1CE lea eax, [esp+0x2C]
    Push(c, c.ebx);  // 004BF1D2 push ebx
    Push(c, c.eax);  // 004BF1D3 push eax
    W32(c.esp + 0x48u, 0x0u);  // 004BF1D4 mov dword ptr [esp+0x48], 0x00
    CallAt(c, R32(0x922B20u), 0x004BF1E2);  // 004BF1DC call [0x00922B20]
    c.ecx = R32(c.eax);  // 004BF1E2 mov ecx, [eax]
    W32(c.esp + 0x28u, c.ecx);  // 004BF1E4 mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x4u);  // 004BF1E8 mov edx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.edx);  // 004BF1EB mov [esp+0x2C], edx
    c.eax = R32(c.eax + 0x8u);  // 004BF1EF mov eax, [eax+0x08]
    Push(c, 0x0u);  // 004BF1F2 push 0x00
    c.ecx = c.esp + 0x2Cu;  // 004BF1F4 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 004BF1F8 push ecx
    c.edx = c.esp + 0x20u;  // 004BF1F9 lea edx, [esp+0x20]
    Push(c, c.edx);  // 004BF1FD push edx
    W32(c.esp + 0x3Cu, c.eax);  // 004BF1FE mov [esp+0x3C], eax
    CallAt(c, R32(0x9222F0u), 0x004BF208);  // 004BF202 call [0x009222F0]
    c.esi = c.eax;  // 004BF208 mov esi, eax
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 004BF20A or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 004BF20D add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 004BF210 lea ecx, [esp+0x10]
    W32(c.esp + 0x48u, c.esi);  // 004BF214 mov [esp+0x48], esi
    W32(c.esp + 0x40u, c.ebp);  // 004BF218 mov [esp+0x40], ebp
    CallAt(c, 0x0011D640, 0x004BF221);  // 004BF21C call 0x0011D640
    Push(c, 0x7FC068u);  // 004BF221 push 0x7FC068
    c.ecx = c.esp + 0x14u;  // 004BF226 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004BF22F);  // 004BF22A call 0x0011EB50
    Push(c, c.ecx);  // 004BF22F push ecx
    c.eax = c.esp + 0x14u;  // 004BF230 lea eax, [esp+0x14]
    c.ecx = c.esp;  // 004BF234 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004BF236 mov [esp+0x1C], esp
    c.edi = 0x1u;  // 004BF23A mov edi, 0x01
    Push(c, c.eax);  // 004BF23F push eax
    W32(c.esp + 0x48u, c.edi);  // 004BF240 mov [esp+0x48], edi
    CallAt(c, 0x0011D5E0, 0x004BF249);  // 004BF244 call 0x0011D5E0
    Push(c, c.esi);  // 004BF249 push esi
    CallAt(c, R32(0x922B54u), 0x004BF250);  // 004BF24A call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 004BF250 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 004BF253 lea ecx, [esp+0x10]
    W32(c.esp + 0x40u, c.ebp);  // 004BF257 mov [esp+0x40], ebp
    CallAt(c, 0x0011D640, 0x004BF260);  // 004BF25B call 0x0011D640
    Push(c, 0x7FDEE4u);  // 004BF260 push 0x7FDEE4
    c.ecx = c.esp + 0x14u;  // 004BF265 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004BF26E);  // 004BF269 call 0x0011EB50
    c.ecx = c.esp + 0x10u;  // 004BF26E lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004BF272 push ecx
    Push(c, c.esi);  // 004BF273 push esi
    W32(c.esp + 0x48u, 0x2u);  // 004BF274 mov dword ptr [esp+0x48], 0x02
    CallAt(c, R32(0x922674u), 0x004BF282);  // 004BF27C call [0x00922674]
    c.esp = c.esp + 0x8u;  // 004BF282 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 004BF285 lea ecx, [esp+0x10]
    W32(c.esp + 0x40u, c.ebp);  // 004BF289 mov [esp+0x40], ebp
    CallAt(c, 0x0011D640, 0x004BF292);  // 004BF28D call 0x0011D640
    c.ecx = R32(0x921D6Cu);  // 004BF292 mov ecx, [0x00921D6C]
    c.edx = c.esp + 0x48u;  // 004BF298 lea edx, [esp+0x48]
    Push(c, c.edx);  // 004BF29C push edx
    c.ecx = c.ecx + 0x4ECu;  // 004BF29D add ecx, 0x4EC
    CallAt(c, 0x00015B50, 0x004BF2A8);  // 004BF2A3 call 0x00015B50
    Push(c, c.ecx);  // 004BF2A8 push ecx
    c.ecx = c.esp;  // 004BF2A9 mov ecx, esp
    W32(c.esp + 0x4Cu, c.esp);  // 004BF2AB mov [esp+0x4C], esp
    Push(c, 0x7FC068u);  // 004BF2AF push 0x7FC068
    CallAt(c, 0x0011EB50, 0x004BF2B9);  // 004BF2B4 call 0x0011EB50
    Push(c, c.ecx);  // 004BF2B9 push ecx
    c.eax = c.esp;  // 004BF2BA mov eax, esp
    W32(c.esp + 0x50u, c.esp);  // 004BF2BC mov [esp+0x50], esp
    Push(c, c.ecx);  // 004BF2C0 push ecx
    W32(c.eax, c.esi);  // 004BF2C1 mov [eax], esi
    W32(c.esp + 0x54u, c.esp);  // 004BF2C3 mov [esp+0x54], esp
    c.eax = c.esp;  // 004BF2C7 mov eax, esp
    W32(c.eax, c.ebx);  // 004BF2C9 mov [eax], ebx
    CallAt(c, 0x0016F6B0, 0x004BF2D0);  // 004BF2CB call 0x0016F6B0
    c.esp = c.esp + 0xCu;  // 004BF2D0 add esp, 0x0C
    Push(c, 0x83AB98u);  // 004BF2D3 push 0x83AB98
    c.ecx = c.esp + 0x14u;  // 004BF2D8 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004BF2E1);  // 004BF2DC call 0x0011EB50
    c.eax = c.esp + 0x2Cu;  // 004BF2E1 lea eax, [esp+0x2C]
    Push(c, c.ebx);  // 004BF2E5 push ebx
    Push(c, c.eax);  // 004BF2E6 push eax
    W32(c.esp + 0x48u, 0x3u);  // 004BF2E7 mov dword ptr [esp+0x48], 0x03
    CallAt(c, R32(0x922B20u), 0x004BF2F5);  // 004BF2EF call [0x00922B20]
    c.ecx = R32(c.eax);  // 004BF2F5 mov ecx, [eax]
    W32(c.esp + 0x28u, c.ecx);  // 004BF2F7 mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x4u);  // 004BF2FB mov edx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.edx);  // 004BF2FE mov [esp+0x2C], edx
    c.eax = R32(c.eax + 0x8u);  // 004BF302 mov eax, [eax+0x08]
    Push(c, 0x0u);  // 004BF305 push 0x00
    c.ecx = c.esp + 0x2Cu;  // 004BF307 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 004BF30B push ecx
    c.edx = c.esp + 0x20u;  // 004BF30C lea edx, [esp+0x20]
    Push(c, c.edx);  // 004BF310 push edx
    W32(c.esp + 0x3Cu, c.eax);  // 004BF311 mov [esp+0x3C], eax
    CallAt(c, R32(0x9222F0u), 0x004BF31B);  // 004BF315 call [0x009222F0]
    c.esi = c.eax;  // 004BF31B mov esi, eax
    c.esp = c.esp + 0x14u;  // 004BF31D add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 004BF320 lea ecx, [esp+0x10]
    W32(c.esp + 0x48u, c.esi);  // 004BF324 mov [esp+0x48], esi
    W32(c.esp + 0x40u, c.ebp);  // 004BF328 mov [esp+0x40], ebp
    CallAt(c, 0x0011D640, 0x004BF331);  // 004BF32C call 0x0011D640
    Push(c, 0x7FC050u);  // 004BF331 push 0x7FC050
    c.ecx = c.esp + 0x14u;  // 004BF336 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004BF33F);  // 004BF33A call 0x0011EB50
    Push(c, c.ecx);  // 004BF33F push ecx
    c.eax = c.esp + 0x14u;  // 004BF340 lea eax, [esp+0x14]
    c.ecx = c.esp;  // 004BF344 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004BF346 mov [esp+0x1C], esp
    Push(c, c.eax);  // 004BF34A push eax
    W32(c.esp + 0x48u, 0x4u);  // 004BF34B mov dword ptr [esp+0x48], 0x04
    CallAt(c, 0x0011D5E0, 0x004BF358);  // 004BF353 call 0x0011D5E0
    Push(c, c.esi);  // 004BF358 push esi
    CallAt(c, R32(0x922B54u), 0x004BF35F);  // 004BF359 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 004BF35F add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 004BF362 lea ecx, [esp+0x10]
    W32(c.esp + 0x40u, c.ebp);  // 004BF366 mov [esp+0x40], ebp
    CallAt(c, 0x0011D640, 0x004BF36F);  // 004BF36A call 0x0011D640
    Push(c, 0x7FDEE4u);  // 004BF36F push 0x7FDEE4
    c.ecx = c.esp + 0x14u;  // 004BF374 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004BF37D);  // 004BF378 call 0x0011EB50
    c.ecx = c.esp + 0x10u;  // 004BF37D lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004BF381 push ecx
    Push(c, c.esi);  // 004BF382 push esi
    W32(c.esp + 0x48u, 0x5u);  // 004BF383 mov dword ptr [esp+0x48], 0x05
    CallAt(c, R32(0x922674u), 0x004BF391);  // 004BF38B call [0x00922674]
    c.esp = c.esp + 0x8u;  // 004BF391 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 004BF394 lea ecx, [esp+0x10]
    W32(c.esp + 0x40u, c.ebp);  // 004BF398 mov [esp+0x40], ebp
    CallAt(c, 0x0011D640, 0x004BF3A1);  // 004BF39C call 0x0011D640
    c.ecx = R32(0x921D6Cu);  // 004BF3A1 mov ecx, [0x00921D6C]
    c.edx = c.esp + 0x48u;  // 004BF3A7 lea edx, [esp+0x48]
    Push(c, c.edx);  // 004BF3AB push edx
    c.ecx = c.ecx + 0x4ECu;  // 004BF3AC add ecx, 0x4EC
    CallAt(c, 0x00015B50, 0x004BF3B7);  // 004BF3B2 call 0x00015B50
    Push(c, c.ecx);  // 004BF3B7 push ecx
    c.ecx = c.esp;  // 004BF3B8 mov ecx, esp
    W32(c.esp + 0x4Cu, c.esp);  // 004BF3BA mov [esp+0x4C], esp
    Push(c, 0x7FC050u);  // 004BF3BE push 0x7FC050
    CallAt(c, 0x0011EB50, 0x004BF3C8);  // 004BF3C3 call 0x0011EB50
    Push(c, c.ecx);  // 004BF3C8 push ecx
    c.eax = c.esp;  // 004BF3C9 mov eax, esp
    W32(c.esp + 0x50u, c.esp);  // 004BF3CB mov [esp+0x50], esp
    Push(c, c.ecx);  // 004BF3CF push ecx
    W32(c.eax, c.esi);  // 004BF3D0 mov [eax], esi
    c.eax = c.esp;  // 004BF3D2 mov eax, esp
    W32(c.esp + 0x54u, c.esp);  // 004BF3D4 mov [esp+0x54], esp
    W32(c.eax, c.ebx);  // 004BF3D8 mov [eax], ebx
    CallAt(c, 0x0016F6B0, 0x004BF3DF);  // 004BF3DA call 0x0016F6B0
    c.esp = c.esp + 0xCu;  // 004BF3DF add esp, 0x0C
loc_004BF3E2:
    Push(c, 0x83AB98u);  // 004BF3E2 push 0x83AB98
    c.ecx = c.esp + 0x14u;  // 004BF3E7 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004BF3F0);  // 004BF3EB call 0x0011EB50
    c.eax = c.esp + 0x2Cu;  // 004BF3F0 lea eax, [esp+0x2C]
    Push(c, c.ebx);  // 004BF3F4 push ebx
    Push(c, c.eax);  // 004BF3F5 push eax
    W32(c.esp + 0x48u, 0x6u);  // 004BF3F6 mov dword ptr [esp+0x48], 0x06
    CallAt(c, R32(0x922B20u), 0x004BF404);  // 004BF3FE call [0x00922B20]
    c.ecx = R32(c.eax);  // 004BF404 mov ecx, [eax]
    W32(c.esp + 0x28u, c.ecx);  // 004BF406 mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x4u);  // 004BF40A mov edx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.edx);  // 004BF40D mov [esp+0x2C], edx
    c.eax = R32(c.eax + 0x8u);  // 004BF411 mov eax, [eax+0x08]
    Push(c, 0x0u);  // 004BF414 push 0x00
    c.ecx = c.esp + 0x2Cu;  // 004BF416 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 004BF41A push ecx
    c.edx = c.esp + 0x20u;  // 004BF41B lea edx, [esp+0x20]
    Push(c, c.edx);  // 004BF41F push edx
    W32(c.esp + 0x3Cu, c.eax);  // 004BF420 mov [esp+0x3C], eax
    CallAt(c, R32(0x9222F0u), 0x004BF42A);  // 004BF424 call [0x009222F0]
    c.esi = c.eax;  // 004BF42A mov esi, eax
    c.esp = c.esp + 0x14u;  // 004BF42C add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 004BF42F lea ecx, [esp+0x10]
    W32(c.esp + 0x48u, c.esi);  // 004BF433 mov [esp+0x48], esi
    W32(c.esp + 0x40u, c.ebp);  // 004BF437 mov [esp+0x40], ebp
    CallAt(c, 0x0011D640, 0x004BF440);  // 004BF43B call 0x0011D640
    Push(c, c.edi);  // 004BF440 push edi
    c.eax = c.esp + 0x1Cu;  // 004BF441 lea eax, [esp+0x1C]
    Push(c, 0x7FDED8u);  // 004BF445 push 0x7FDED8
    Push(c, c.eax);  // 004BF44A push eax
    CallAt(c, 0x0011A7D0, 0x004BF450);  // 004BF44B call 0x0011A7D0
    c.esp = c.esp + 0x8u;  // 004BF450 add esp, 0x08
    c.ecx = c.esp;  // 004BF453 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 004BF455 mov [esp+0x20], esp
    Push(c, c.eax);  // 004BF459 push eax
    W32(c.esp + 0x48u, 0x7u);  // 004BF45A mov dword ptr [esp+0x48], 0x07
    CallAt(c, 0x0011D5E0, 0x004BF467);  // 004BF462 call 0x0011D5E0
    Push(c, c.esi);  // 004BF467 push esi
    CallAt(c, R32(0x922B54u), 0x004BF46E);  // 004BF468 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 004BF46E add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 004BF471 lea ecx, [esp+0x18]
    W32(c.esp + 0x40u, c.ebp);  // 004BF475 mov [esp+0x40], ebp
    CallAt(c, 0x0011D640, 0x004BF47E);  // 004BF479 call 0x0011D640
    Push(c, 0x7FDEE4u);  // 004BF47E push 0x7FDEE4
    c.ecx = c.esp + 0x18u;  // 004BF483 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004BF48C);  // 004BF487 call 0x0011EB50
    c.ecx = c.esp + 0x14u;  // 004BF48C lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 004BF490 push ecx
    Push(c, c.esi);  // 004BF491 push esi
    W32(c.esp + 0x48u, 0x8u);  // 004BF492 mov dword ptr [esp+0x48], 0x08
    CallAt(c, R32(0x922674u), 0x004BF4A0);  // 004BF49A call [0x00922674]
    c.esp = c.esp + 0x8u;  // 004BF4A0 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 004BF4A3 lea ecx, [esp+0x14]
    W32(c.esp + 0x40u, c.ebp);  // 004BF4A7 mov [esp+0x40], ebp
    CallAt(c, 0x0011D640, 0x004BF4B0);  // 004BF4AB call 0x0011D640
    c.ecx = R32(0x921D6Cu);  // 004BF4B0 mov ecx, [0x00921D6C]
    c.edx = c.esp + 0x48u;  // 004BF4B6 lea edx, [esp+0x48]
    Push(c, c.edx);  // 004BF4BA push edx
    c.ecx = c.ecx + 0x4ECu;  // 004BF4BB add ecx, 0x4EC
    CallAt(c, 0x00015B50, 0x004BF4C6);  // 004BF4C1 call 0x00015B50
    Push(c, c.edi);  // 004BF4C6 push edi
    Push(c, c.ecx);  // 004BF4C7 push ecx
    c.ecx = c.esp;  // 004BF4C8 mov ecx, esp
    W32(c.esp + 0x50u, c.esp);  // 004BF4CA mov [esp+0x50], esp
    Push(c, 0x7FB8B4u);  // 004BF4CE push 0x7FB8B4
    CallAt(c, 0x0011EB50, 0x004BF4D8);  // 004BF4D3 call 0x0011EB50
    Push(c, c.ecx);  // 004BF4D8 push ecx
    c.eax = c.esp;  // 004BF4D9 mov eax, esp
    W32(c.esp + 0x54u, c.esp);  // 004BF4DB mov [esp+0x54], esp
    Push(c, c.ecx);  // 004BF4DF push ecx
    W32(c.eax, c.esi);  // 004BF4E0 mov [eax], esi
    c.eax = c.esp;  // 004BF4E2 mov eax, esp
    W32(c.esp + 0x58u, c.esp);  // 004BF4E4 mov [esp+0x58], esp
    W32(c.eax, c.ebx);  // 004BF4E8 mov [eax], ebx
    CallAt(c, 0x0016F790, 0x004BF4EF);  // 004BF4EA call 0x0016F790
    c.esp = c.esp + 0x10u;  // 004BF4EF add esp, 0x10
    c.edi = c.edi + 1u;  // 004BF4F2 inc edi
    if (int32_t(c.edi) < int32_t(0x6u)) goto loc_004BF3E2;  // 004BF4F6 jl 0x004BF3E2
    c.ecx = R32(c.esp + 0x38u);  // 004BF4FC mov ecx, [esp+0x38]
    c.edi = Pop(c);  // 004BF500 pop edi
    c.esi = Pop(c);  // 004BF501 pop esi
    c.ebp = Pop(c);  // 004BF502 pop ebp
    W32(c.fs_base, c.ecx);  // 004BF503 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004BF50A pop ebx
    c.esp = c.esp + 0x34u;  // 004BF50B add esp, 0x34
    return Ret(c);  // 004BF50E ret
}

// BroLvl_tunisia_CallOnArray9228CC (004BF900): 0x9228CC on each entity of an array; calls DynArray_Resize; the script interface's 0x9228CC
void BroLvl_tunisia_CallOnArray9228CC(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0xCu;  // 004BF900 sub esp, 0x0C
    c.xmm[0] = X86Xmm{};  // 004BF903 xorps xmm0, xmm0
    Push(c, c.esi);  // 004BF906 push esi
    c.esi = R32(0x921D6Cu);  // 004BF907 mov esi, [0x00921D6C]
    c.esi = c.esi + 0x8C8u;  // 004BF90D add esi, 0x8C8
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 004BF913 movss [esp+0x04], xmm0
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 004BF919 movss [esp+0x08], xmm0
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 004BF91F movss [esp+0x0C], xmm0
    c.eax = R32(c.esi + 0x8u);  // 004BF925 mov eax, [esi+0x08]
    ua = c.eax;
    Push(c, c.edi);  // 004BF92A push edi
    if (int32_t(ua) == 0) {  // 004BF92B jnbe 0x004BF938
        Push(c, 0x4u);  // 004BF92D push 0x04
        Push(c, 0x1u);  // 004BF92F push 0x01
        c.ecx = c.esi;  // 004BF931 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004BF938);  // 004BF933 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004BF938 mov esi, [esi]
    c.edi = R32(c.esp + 0x18u);  // 004BF93A mov edi, [esp+0x18]
    c.ecx = R32(c.esi);  // 004BF93E mov ecx, [esi]
    c.eax = c.esp + 0x8u;  // 004BF940 lea eax, [esp+0x08]
    Push(c, c.eax);  // 004BF944 push eax
    Push(c, c.edi);  // 004BF945 push edi
    Push(c, c.ecx);  // 004BF946 push ecx
    CallAt(c, R32(0x9228CCu), 0x004BF94D);  // 004BF947 call [0x009228CC]
    c.xmm[0] = X86Xmm{};  // 004BF94D xorps xmm0, xmm0
    c.esi = R32(0x921D6Cu);  // 004BF950 mov esi, [0x00921D6C]
    c.esi = c.esi + 0x8C8u;  // 004BF956 add esi, 0x8C8
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 004BF95C movss [esp+0x14], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 004BF962 movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 004BF968 movss [esp+0x1C], xmm0
    c.eax = R32(c.esi + 0x8u);  // 004BF96E mov eax, [esi+0x08]
    c.esp = c.esp + 0xCu;  // 004BF971 add esp, 0x0C
    if (c.eax <= 0x1u) {  // 004BF977 jnbe 0x004BF984
        Push(c, 0x5u);  // 004BF979 push 0x05
        Push(c, 0x2u);  // 004BF97B push 0x02
        c.ecx = c.esi;  // 004BF97D mov ecx, esi
        CallAt(c, 0x00015A90, 0x004BF984);  // 004BF97F call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004BF984 mov eax, [esi]
    c.edx = c.esp + 0x8u;  // 004BF986 lea edx, [esp+0x08]
    Push(c, c.edx);  // 004BF98A push edx
    c.eax = c.eax + 0x4u;  // 004BF98B add eax, 0x04
    c.eax = R32(c.eax);  // 004BF98E mov eax, [eax]
    Push(c, c.edi);  // 004BF990 push edi
    Push(c, c.eax);  // 004BF991 push eax
    CallAt(c, R32(0x9228CCu), 0x004BF998);  // 004BF992 call [0x009228CC]
    c.esp = c.esp + 0xCu;  // 004BF998 add esp, 0x0C
    c.edi = Pop(c);  // 004BF99B pop edi
    c.esi = Pop(c);  // 004BF99C pop esi
    c.esp = c.esp + 0xCu;  // 004BF99D add esp, 0x0C
    return Ret(c);  // 004BF9A0 ret
}

// BroLvl_tunisia_CrossroadsInfantry (004C0310): the texts crossroads_infantry, halftrack_crossroads; calls DynArray_Resize, ScriptString_FromText, Scr_GetArgStrings, ScriptString_Release, Scr_Free; the script interface's 0x922214, 0x922540, 0x9221C4; a loop; an SEH frame
void BroLvl_tunisia_CrossroadsInfantry(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 004C0310 mov eax, fs:[0x00000000]
    c.ecx = R32(0x921D6Cu);  // 004C0316 mov ecx, [0x00921D6C]
    Push(c, 0xFFFFFFFFu);  // 004C031C push 0xFFFFFFFF
    Push(c, 0x343FA5u);  // 004C031E push 0x343FA5
    Push(c, c.eax);  // 004C0323 push eax
    W32(c.fs_base, c.esp);  // 004C0324 mov fs:[0x00000000], esp
    c.eax = R32(c.ecx + 0x864u);  // 004C032B mov eax, [ecx+0x864]
    c.esp = c.esp - 0x10u;  // 004C0331 sub esp, 0x10
    Push(c, c.ebx);  // 004C0334 push ebx
    Push(c, c.ebp);  // 004C0335 push ebp
    c.edx = 0u;  // 004C0336 xor edx, edx
    c.ebp = 0u;  // 004C0338 xor ebp, ebp
    SetLow8(c.edx, (int32_t(c.eax) > int32_t(c.ebp)) ? 1u : 0u);  // 004C033C setnle dl
    Push(c, c.esi);  // 004C033F push esi
    Push(c, c.edi);  // 004C0340 push edi
    c.eax = c.edx;  // 004C0341 mov eax, edx
    if (c.eax == c.ebp) goto loc_004C03DC;  // 004C0345 jz 0x004C03DC
    c.esi = 0x1u;  // 004C034B mov esi, 0x01
loc_004C0350:
    c.eax = R32(c.ecx + 0x864u);  // 004C0350 mov eax, [ecx+0x864]
    c.edi = c.ecx + 0x85Cu;  // 004C0356 lea edi, [ecx+0x85C]
    c.ebx = c.esi - 0x1u;  // 004C035C lea ebx, [esi-0x01]
    if (c.ebx >= c.eax) {  // 004C0361 jb 0x004C036F
        c.eax = c.esi + 0x3u;  // 004C0363 lea eax, [esi+0x03]
        Push(c, c.eax);  // 004C0366 push eax
        Push(c, c.esi);  // 004C0367 push esi
        c.ecx = c.edi;  // 004C0368 mov ecx, edi
        CallAt(c, 0x00015A90, 0x004C036F);  // 004C036A call 0x00015A90
    }
    c.eax = R32(c.edi);  // 004C036F mov eax, [edi]
    c.ecx = R32(c.eax + c.ebp * 1);  // 004C0371 mov ecx, [eax+ebp*1]
    c.eax = c.eax + c.ebp;  // 004C0374 add eax, ebp
    Push(c, c.ecx);  // 004C0376 push ecx
    CallAt(c, R32(0x922214u), 0x004C037D);  // 004C0377 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004C037D add esp, 0x04
    if (c.eax != 0) {  // 004C0382 jz 0x004C03B6
        c.edi = R32(0x921D6Cu);  // 004C0384 mov edi, [0x00921D6C]
        c.eax = R32(c.edi + 0x864u);  // 004C038A mov eax, [edi+0x864]
        c.edi = c.edi + 0x85Cu;  // 004C0390 add edi, 0x85C
        if (c.ebx >= c.eax) {  // 004C0398 jb 0x004C03A6
            c.edx = c.esi + 0x3u;  // 004C039A lea edx, [esi+0x03]
            Push(c, c.edx);  // 004C039D push edx
            Push(c, c.esi);  // 004C039E push esi
            c.ecx = c.edi;  // 004C039F mov ecx, edi
            CallAt(c, 0x00015A90, 0x004C03A6);  // 004C03A1 call 0x00015A90
        }
        c.eax = R32(c.edi);  // 004C03A6 mov eax, [edi]
        c.eax = c.eax + c.ebp;  // 004C03A8 add eax, ebp
        c.eax = R32(c.eax);  // 004C03AA mov eax, [eax]
        Push(c, c.eax);  // 004C03AC push eax
        CallAt(c, R32(0x922540u), 0x004C03B3);  // 004C03AD call [0x00922540]
        c.esp = c.esp + 0x4u;  // 004C03B3 add esp, 0x04
    }
    c.ecx = R32(0x921D6Cu);  // 004C03B6 mov ecx, [0x00921D6C]
    c.eax = R32(c.ecx + 0x864u);  // 004C03BC mov eax, [ecx+0x864]
    c.esi = c.esi + 1u;  // 004C03C2 inc esi
    c.ebx = 0u;  // 004C03C3 xor ebx, ebx
    c.ebp = c.ebp + 0x4u;  // 004C03C5 add ebp, 0x04
    c.edx = c.esi - 0x1u;  // 004C03C8 lea edx, [esi-0x01]
    SetLow8(c.ebx, (int32_t(c.edx) < int32_t(c.eax)) ? 1u : 0u);  // 004C03CD setl bl
    c.eax = c.ebx;  // 004C03D0 mov eax, ebx
    if (c.eax != 0) goto loc_004C0350;  // 004C03D4 jnz 0x004C0350
    c.ebp = 0u;  // 004C03DA xor ebp, ebp
loc_004C03DC:
    W32(c.esp + 0x14u, c.ebp);  // 004C03DC mov [esp+0x14], ebp
    W32(c.esp + 0x18u, c.ebp);  // 004C03E0 mov [esp+0x18], ebp
    W32(c.esp + 0x1Cu, c.ebp);  // 004C03E4 mov [esp+0x1C], ebp
    Push(c, 0x7FE018u);  // 004C03E8 push 0x7FE018
    c.ecx = c.esp + 0x14u;  // 004C03ED lea ecx, [esp+0x14]
    W32(c.esp + 0x2Cu, c.ebp);  // 004C03F1 mov [esp+0x2C], ebp
    CallAt(c, 0x0011EB50, 0x004C03FA);  // 004C03F5 call 0x0011EB50
    Push(c, c.ebp);  // 004C03FA push ebp
    c.ecx = c.esp + 0x18u;  // 004C03FB lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 004C03FF push ecx
    c.eax = 0x2D36ED4Eu;  // 004C0400 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 004C0405 push eax
    c.edx = c.esp + 0x1Cu;  // 004C0406 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004C040A push edx
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 004C040B mov byte ptr [esp+0x38], 0x01
    CallAt(c, 0x0011F5D0, 0x004C0415);  // 004C0410 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 004C0415 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 004C0418 lea ecx, [esp+0x10]
    W8(c.esp + 0x28u, uint8_t(0x0u));  // 004C041C mov byte ptr [esp+0x28], 0x00
    CallAt(c, 0x0011D640, 0x004C0426);  // 004C0421 call 0x0011D640
    c.ecx = R32(c.esp + 0x1Cu);  // 004C0426 mov ecx, [esp+0x1C]
    c.eax = 0u;  // 004C042A xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 004C042E setnle al
    if (c.eax == c.ebp) goto loc_004C04B9;  // 004C0433 jz 0x004C04B9
    c.edi = 0u;  // 004C0439 xor edi, edi
    c.esi = 0x1u;  // 004C043B mov esi, 0x01
loc_004C0440:
    c.ebx = c.esi - 0x1u;  // 004C0440 lea ebx, [esi-0x01]
    if (c.ebx < c.ecx) {  // 004C0445 jnb 0x004C044F
        c.eax = R32(c.esp + 0x14u);  // 004C0447 mov eax, [esp+0x14]
        c.eax = c.eax + c.edi;  // 004C044B add eax, edi
        goto loc_004C0464;  // 004C044D jmp 0x004C0464
    }
    c.ecx = c.esi + 0x3u;  // 004C044F lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 004C0452 push ecx
    Push(c, c.esi);  // 004C0453 push esi
    c.ecx = c.esp + 0x1Cu;  // 004C0454 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x004C045D);  // 004C0458 call 0x00015A90
    c.edx = R32(c.esp + 0x14u);  // 004C045D mov edx, [esp+0x14]
    c.eax = c.edi + c.edx * 1;  // 004C0461 lea eax, [edi+edx*1]
loc_004C0464:
    c.eax = R32(c.eax);  // 004C0464 mov eax, [eax]
    Push(c, c.eax);  // 004C0466 push eax
    CallAt(c, R32(0x922214u), 0x004C046D);  // 004C0467 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004C046D add esp, 0x04
    if (c.eax == 0) goto loc_004C04A3;  // 004C0472 jz 0x004C04A3
    if (c.ebx < R32(c.esp + 0x1Cu)) {  // 004C0478 jnb 0x004C0483
        c.ecx = R32(c.esp + 0x14u);  // 004C047A mov ecx, [esp+0x14]
        c.eax = c.edi + c.ecx * 1;  // 004C047E lea eax, [edi+ecx*1]
        goto loc_004C0497;  // 004C0481 jmp 0x004C0497
    }
    c.edx = c.esi + 0x3u;  // 004C0483 lea edx, [esi+0x03]
    Push(c, c.edx);  // 004C0486 push edx
    Push(c, c.esi);  // 004C0487 push esi
    c.ecx = c.esp + 0x1Cu;  // 004C0488 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x004C0491);  // 004C048C call 0x00015A90
    c.eax = R32(c.esp + 0x14u);  // 004C0491 mov eax, [esp+0x14]
    c.eax = c.eax + c.edi;  // 004C0495 add eax, edi
loc_004C0497:
    c.eax = R32(c.eax);  // 004C0497 mov eax, [eax]
    Push(c, c.eax);  // 004C0499 push eax
    CallAt(c, R32(0x922540u), 0x004C04A0);  // 004C049A call [0x00922540]
    c.esp = c.esp + 0x4u;  // 004C04A0 add esp, 0x04
loc_004C04A3:
    c.ecx = R32(c.esp + 0x1Cu);  // 004C04A3 mov ecx, [esp+0x1C]
    c.esi = c.esi + 1u;  // 004C04A7 inc esi
    c.eax = 0u;  // 004C04A8 xor eax, eax
    c.edi = c.edi + 0x4u;  // 004C04AA add edi, 0x04
    c.edx = c.esi - 0x1u;  // 004C04AD lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 004C04B2 setl al
    if (c.eax != c.ebp) goto loc_004C0440;  // 004C04B7 jnz 0x004C0440
loc_004C04B9:
    Push(c, 0x7FE000u);  // 004C04B9 push 0x7FE000
    c.ecx = c.esp + 0x14u;  // 004C04BE lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004C04C7);  // 004C04C2 call 0x0011EB50
    Push(c, 0x1u);  // 004C04C7 push 0x01
    Push(c, c.ebp);  // 004C04C9 push ebp
    Push(c, c.ebp);  // 004C04CA push ebp
    c.eax = c.esp + 0x1Cu;  // 004C04CB lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 004C04CF push 0xD786B4C
    Push(c, c.eax);  // 004C04D4 push eax
    W8(c.esp + 0x3Cu, uint8_t(0x2u));  // 004C04D5 mov byte ptr [esp+0x3C], 0x02
    CallAt(c, R32(0x9221C4u), 0x004C04E0);  // 004C04DA call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004C04E0 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 004C04E3 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 004C04E7 mov esi, eax
    W8(c.esp + 0x28u, uint8_t(0x0u));  // 004C04E9 mov byte ptr [esp+0x28], 0x00
    CallAt(c, 0x0011D640, 0x004C04F3);  // 004C04EE call 0x0011D640
    Push(c, c.esi);  // 004C04F3 push esi
    CallAt(c, R32(0x922214u), 0x004C04FA);  // 004C04F4 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004C04FA add esp, 0x04
    if (c.eax != 0) {  // 004C04FF jz 0x004C050B
        Push(c, c.esi);  // 004C0501 push esi
        CallAt(c, R32(0x922540u), 0x004C0508);  // 004C0502 call [0x00922540]
        c.esp = c.esp + 0x4u;  // 004C0508 add esp, 0x04
    }
    c.ecx = R32(0x921D6Cu);  // 004C050B mov ecx, [0x00921D6C]
    c.eax = R32(c.ecx + 0x8D0u);  // 004C0511 mov eax, [ecx+0x8D0]
    c.edx = 0u;  // 004C0517 xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) > int32_t(c.ebp)) ? 1u : 0u);  // 004C051B setnle dl
    c.eax = c.edx;  // 004C051E mov eax, edx
    if (c.eax == c.ebp) goto loc_004C05BC;  // 004C0522 jz 0x004C05BC
    c.esi = 0x1u;  // 004C0528 mov esi, 0x01
    c.ecx = c.ecx;  // 004C052D lea ecx, [ecx]
loc_004C0530:
    c.eax = R32(c.ecx + 0x8D0u);  // 004C0530 mov eax, [ecx+0x8D0]
    c.edi = c.ecx + 0x8C8u;  // 004C0536 lea edi, [ecx+0x8C8]
    c.ebx = c.esi - 0x1u;  // 004C053C lea ebx, [esi-0x01]
    if (c.ebx >= c.eax) {  // 004C0541 jb 0x004C054F
        c.eax = c.esi + 0x3u;  // 004C0543 lea eax, [esi+0x03]
        Push(c, c.eax);  // 004C0546 push eax
        Push(c, c.esi);  // 004C0547 push esi
        c.ecx = c.edi;  // 004C0548 mov ecx, edi
        CallAt(c, 0x00015A90, 0x004C054F);  // 004C054A call 0x00015A90
    }
    c.eax = R32(c.edi);  // 004C054F mov eax, [edi]
    c.ecx = R32(c.eax + c.ebp * 1);  // 004C0551 mov ecx, [eax+ebp*1]
    c.eax = c.eax + c.ebp;  // 004C0554 add eax, ebp
    Push(c, c.ecx);  // 004C0556 push ecx
    CallAt(c, R32(0x922214u), 0x004C055D);  // 004C0557 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004C055D add esp, 0x04
    if (c.eax != 0) {  // 004C0562 jz 0x004C0596
        c.edi = R32(0x921D6Cu);  // 004C0564 mov edi, [0x00921D6C]
        c.eax = R32(c.edi + 0x8D0u);  // 004C056A mov eax, [edi+0x8D0]
        c.edi = c.edi + 0x8C8u;  // 004C0570 add edi, 0x8C8
        if (c.ebx >= c.eax) {  // 004C0578 jb 0x004C0586
            c.edx = c.esi + 0x3u;  // 004C057A lea edx, [esi+0x03]
            Push(c, c.edx);  // 004C057D push edx
            Push(c, c.esi);  // 004C057E push esi
            c.ecx = c.edi;  // 004C057F mov ecx, edi
            CallAt(c, 0x00015A90, 0x004C0586);  // 004C0581 call 0x00015A90
        }
        c.eax = R32(c.edi);  // 004C0586 mov eax, [edi]
        c.eax = c.eax + c.ebp;  // 004C0588 add eax, ebp
        c.eax = R32(c.eax);  // 004C058A mov eax, [eax]
        Push(c, c.eax);  // 004C058C push eax
        CallAt(c, R32(0x922540u), 0x004C0593);  // 004C058D call [0x00922540]
        c.esp = c.esp + 0x4u;  // 004C0593 add esp, 0x04
    }
    c.ecx = R32(0x921D6Cu);  // 004C0596 mov ecx, [0x00921D6C]
    c.eax = R32(c.ecx + 0x8D0u);  // 004C059C mov eax, [ecx+0x8D0]
    c.esi = c.esi + 1u;  // 004C05A2 inc esi
    c.ebx = 0u;  // 004C05A3 xor ebx, ebx
    c.ebp = c.ebp + 0x4u;  // 004C05A5 add ebp, 0x04
    c.edx = c.esi - 0x1u;  // 004C05A8 lea edx, [esi-0x01]
    SetLow8(c.ebx, (int32_t(c.edx) < int32_t(c.eax)) ? 1u : 0u);  // 004C05AD setl bl
    c.eax = c.ebx;  // 004C05B0 mov eax, ebx
    if (c.eax != 0) goto loc_004C0530;  // 004C05B4 jnz 0x004C0530
    c.ebp = 0u;  // 004C05BA xor ebp, ebp
loc_004C05BC:
    c.eax = R32(c.esp + 0x14u);  // 004C05BC mov eax, [esp+0x14]
    c.edi = Pop(c);  // 004C05C0 pop edi
    c.esi = Pop(c);  // 004C05C1 pop esi
    ua = c.eax; ub = c.ebp;
    c.ebp = Pop(c);  // 004C05C4 pop ebp
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 004C05C5 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    c.ebx = Pop(c);  // 004C05CD pop ebx
    if (ua != ub) {  // 004C05CE jz 0x004C05D9
        Push(c, c.eax);  // 004C05D0 push eax
        CallAt(c, 0x002F5E10, 0x004C05D6);  // 004C05D1 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004C05D6 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x10u);  // 004C05D9 mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 004C05DD mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 004C05E4 add esp, 0x1C
    return Ret(c);  // 004C05E7 ret
}

// BroLvl_tunisia_Event2Defenders (004C0AF0): the texts event2_mg42_guy, event2_mg42_friend, event2_stairsguy, event2_roofguy, event2_wallguy; calls ScriptString_FromText, ScriptString_Release, DynArray_Resize; the script interface's 0x9221C4, 0x922214, 0x922540; an SEH frame
void BroLvl_tunisia_Event2Defenders(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004C0AF0 push 0xFFFFFFFF
    Push(c, 0x34402Du);  // 004C0AF2 push 0x34402D
    c.eax = R32(c.fs_base);  // 004C0AF7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004C0AFD push eax
    W32(c.fs_base, c.esp);  // 004C0AFE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 004C0B05 sub esp, 0x08
    Push(c, c.esi);  // 004C0B08 push esi
    Push(c, c.edi);  // 004C0B09 push edi
    Push(c, 0x7FD87Cu);  // 004C0B0A push 0x7FD87C
    c.ecx = c.esp + 0xCu;  // 004C0B0F lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004C0B18);  // 004C0B13 call 0x0011EB50
    Push(c, 0x1u);  // 004C0B18 push 0x01
    Push(c, 0x0u);  // 004C0B1A push 0x00
    Push(c, 0x0u);  // 004C0B1C push 0x00
    c.eax = c.esp + 0x14u;  // 004C0B1E lea eax, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 004C0B22 push 0xD786B4C
    Push(c, c.eax);  // 004C0B27 push eax
    W32(c.esp + 0x2Cu, 0x0u);  // 004C0B28 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, R32(0x9221C4u), 0x004C0B36);  // 004C0B30 call [0x009221C4]
    c.edi = c.edi | 0xFFFFFFFFu;  // 004C0B36 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 004C0B39 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 004C0B3C lea ecx, [esp+0x08]
    c.esi = c.eax;  // 004C0B40 mov esi, eax
    W32(c.esp + 0x18u, c.edi);  // 004C0B42 mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x004C0B4B);  // 004C0B46 call 0x0011D640
    Push(c, c.esi);  // 004C0B4B push esi
    CallAt(c, R32(0x922214u), 0x004C0B52);  // 004C0B4C call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004C0B52 add esp, 0x04
    if (c.eax != 0) {  // 004C0B57 jz 0x004C0B63
        Push(c, c.esi);  // 004C0B59 push esi
        CallAt(c, R32(0x922540u), 0x004C0B60);  // 004C0B5A call [0x00922540]
        c.esp = c.esp + 0x4u;  // 004C0B60 add esp, 0x04
    }
    Push(c, 0x7FD868u);  // 004C0B63 push 0x7FD868
    c.ecx = c.esp + 0xCu;  // 004C0B68 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004C0B71);  // 004C0B6C call 0x0011EB50
    Push(c, 0x1u);  // 004C0B71 push 0x01
    Push(c, 0x0u);  // 004C0B73 push 0x00
    Push(c, 0x0u);  // 004C0B75 push 0x00
    c.ecx = c.esp + 0x14u;  // 004C0B77 lea ecx, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 004C0B7B push 0xD786B4C
    Push(c, c.ecx);  // 004C0B80 push ecx
    W32(c.esp + 0x2Cu, 0x1u);  // 004C0B81 mov dword ptr [esp+0x2C], 0x01
    CallAt(c, R32(0x9221C4u), 0x004C0B8F);  // 004C0B89 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004C0B8F add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 004C0B92 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 004C0B96 mov esi, eax
    W32(c.esp + 0x18u, c.edi);  // 004C0B98 mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x004C0BA1);  // 004C0B9C call 0x0011D640
    Push(c, c.esi);  // 004C0BA1 push esi
    CallAt(c, R32(0x922214u), 0x004C0BA8);  // 004C0BA2 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004C0BA8 add esp, 0x04
    if (c.eax != 0) {  // 004C0BAD jz 0x004C0BB9
        Push(c, c.esi);  // 004C0BAF push esi
        CallAt(c, R32(0x922540u), 0x004C0BB6);  // 004C0BB0 call [0x00922540]
        c.esp = c.esp + 0x4u;  // 004C0BB6 add esp, 0x04
    }
    Push(c, 0x7FE0B4u);  // 004C0BB9 push 0x7FE0B4
    c.ecx = c.esp + 0xCu;  // 004C0BBE lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004C0BC7);  // 004C0BC2 call 0x0011EB50
    Push(c, 0x1u);  // 004C0BC7 push 0x01
    Push(c, 0x0u);  // 004C0BC9 push 0x00
    Push(c, 0x0u);  // 004C0BCB push 0x00
    c.edx = c.esp + 0x14u;  // 004C0BCD lea edx, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 004C0BD1 push 0xD786B4C
    Push(c, c.edx);  // 004C0BD6 push edx
    W32(c.esp + 0x2Cu, 0x2u);  // 004C0BD7 mov dword ptr [esp+0x2C], 0x02
    CallAt(c, R32(0x9221C4u), 0x004C0BE5);  // 004C0BDF call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004C0BE5 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 004C0BE8 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 004C0BEC mov esi, eax
    W32(c.esp + 0x18u, c.edi);  // 004C0BEE mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x004C0BF7);  // 004C0BF2 call 0x0011D640
    Push(c, c.esi);  // 004C0BF7 push esi
    CallAt(c, R32(0x922214u), 0x004C0BFE);  // 004C0BF8 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004C0BFE add esp, 0x04
    if (c.eax != 0) {  // 004C0C03 jz 0x004C0C0F
        Push(c, c.esi);  // 004C0C05 push esi
        CallAt(c, R32(0x922540u), 0x004C0C0C);  // 004C0C06 call [0x00922540]
        c.esp = c.esp + 0x4u;  // 004C0C0C add esp, 0x04
    }
    Push(c, 0x7FD78Cu);  // 004C0C0F push 0x7FD78C
    c.ecx = c.esp + 0xCu;  // 004C0C14 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004C0C1D);  // 004C0C18 call 0x0011EB50
    Push(c, 0x1u);  // 004C0C1D push 0x01
    Push(c, 0x0u);  // 004C0C1F push 0x00
    Push(c, 0x0u);  // 004C0C21 push 0x00
    c.eax = c.esp + 0x14u;  // 004C0C23 lea eax, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 004C0C27 push 0xD786B4C
    Push(c, c.eax);  // 004C0C2C push eax
    W32(c.esp + 0x2Cu, 0x3u);  // 004C0C2D mov dword ptr [esp+0x2C], 0x03
    CallAt(c, R32(0x9221C4u), 0x004C0C3B);  // 004C0C35 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004C0C3B add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 004C0C3E lea ecx, [esp+0x08]
    c.esi = c.eax;  // 004C0C42 mov esi, eax
    W32(c.esp + 0x18u, c.edi);  // 004C0C44 mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x004C0C4D);  // 004C0C48 call 0x0011D640
    Push(c, c.esi);  // 004C0C4D push esi
    CallAt(c, R32(0x922214u), 0x004C0C54);  // 004C0C4E call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004C0C54 add esp, 0x04
    if (c.eax != 0) {  // 004C0C59 jz 0x004C0C65
        Push(c, c.esi);  // 004C0C5B push esi
        CallAt(c, R32(0x922540u), 0x004C0C62);  // 004C0C5C call [0x00922540]
        c.esp = c.esp + 0x4u;  // 004C0C62 add esp, 0x04
    }
    Push(c, 0x7FE0A4u);  // 004C0C65 push 0x7FE0A4
    c.ecx = c.esp + 0x10u;  // 004C0C6A lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x004C0C73);  // 004C0C6E call 0x0011EB50
    Push(c, 0x1u);  // 004C0C73 push 0x01
    Push(c, 0x0u);  // 004C0C75 push 0x00
    Push(c, 0x0u);  // 004C0C77 push 0x00
    c.ecx = c.esp + 0x18u;  // 004C0C79 lea ecx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 004C0C7D push 0xD786B4C
    Push(c, c.ecx);  // 004C0C82 push ecx
    W32(c.esp + 0x2Cu, 0x4u);  // 004C0C83 mov dword ptr [esp+0x2C], 0x04
    CallAt(c, R32(0x9221C4u), 0x004C0C91);  // 004C0C8B call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004C0C91 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 004C0C94 lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 004C0C98 mov esi, eax
    W32(c.esp + 0x18u, c.edi);  // 004C0C9A mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x004C0CA3);  // 004C0C9E call 0x0011D640
    Push(c, c.esi);  // 004C0CA3 push esi
    CallAt(c, R32(0x922214u), 0x004C0CAA);  // 004C0CA4 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004C0CAA add esp, 0x04
    if (c.eax != 0) {  // 004C0CAF jz 0x004C0CBB
        Push(c, c.esi);  // 004C0CB1 push esi
        CallAt(c, R32(0x922540u), 0x004C0CB8);  // 004C0CB2 call [0x00922540]
        c.esp = c.esp + 0x4u;  // 004C0CB8 add esp, 0x04
    }
    c.esi = R32(0x921D6Cu);  // 004C0CBB mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x854u);  // 004C0CC1 mov eax, [esi+0x854]
    c.esi = c.esi + 0x84Cu;  // 004C0CC7 add esi, 0x84C
    if (int32_t(c.eax) == 0) {  // 004C0CCF jnbe 0x004C0CDC
        Push(c, 0x4u);  // 004C0CD1 push 0x04
        Push(c, 0x1u);  // 004C0CD3 push 0x01
        c.ecx = c.esi;  // 004C0CD5 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004C0CDC);  // 004C0CD7 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004C0CDC mov esi, [esi]
    c.edx = R32(c.esi);  // 004C0CDE mov edx, [esi]
    Push(c, c.edx);  // 004C0CE0 push edx
    CallAt(c, R32(0x922214u), 0x004C0CE7);  // 004C0CE1 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004C0CE7 add esp, 0x04
    if (c.eax != 0) {  // 004C0CEC jz 0x004C0D1D
        c.esi = R32(0x921D6Cu);  // 004C0CEE mov esi, [0x00921D6C]
        c.eax = R32(c.esi + 0x854u);  // 004C0CF4 mov eax, [esi+0x854]
        c.esi = c.esi + 0x84Cu;  // 004C0CFA add esi, 0x84C
        if (int32_t(c.eax) == 0) {  // 004C0D02 jnbe 0x004C0D0F
            Push(c, 0x4u);  // 004C0D04 push 0x04
            Push(c, 0x1u);  // 004C0D06 push 0x01
            c.ecx = c.esi;  // 004C0D08 mov ecx, esi
            CallAt(c, 0x00015A90, 0x004C0D0F);  // 004C0D0A call 0x00015A90
        }
        c.esi = R32(c.esi);  // 004C0D0F mov esi, [esi]
        c.eax = R32(c.esi);  // 004C0D11 mov eax, [esi]
        Push(c, c.eax);  // 004C0D13 push eax
        CallAt(c, R32(0x922540u), 0x004C0D1A);  // 004C0D14 call [0x00922540]
        c.esp = c.esp + 0x4u;  // 004C0D1A add esp, 0x04
    }
    c.esi = R32(0x921D6Cu);  // 004C0D1D mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x854u);  // 004C0D23 mov eax, [esi+0x854]
    c.esi = c.esi + 0x84Cu;  // 004C0D29 add esi, 0x84C
    if (c.eax <= 0x1u) {  // 004C0D32 jnbe 0x004C0D3F
        Push(c, 0x5u);  // 004C0D34 push 0x05
        Push(c, 0x2u);  // 004C0D36 push 0x02
        c.ecx = c.esi;  // 004C0D38 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004C0D3F);  // 004C0D3A call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004C0D3F mov eax, [esi]
    c.ecx = R32(c.eax + 0x4u);  // 004C0D41 mov ecx, [eax+0x04]
    c.eax = c.eax + 0x4u;  // 004C0D44 add eax, 0x04
    Push(c, c.ecx);  // 004C0D47 push ecx
    CallAt(c, R32(0x922214u), 0x004C0D4E);  // 004C0D48 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004C0D4E add esp, 0x04
    if (c.eax != 0) {  // 004C0D53 jz 0x004C0D89
        c.esi = R32(0x921D6Cu);  // 004C0D55 mov esi, [0x00921D6C]
        c.eax = R32(c.esi + 0x854u);  // 004C0D5B mov eax, [esi+0x854]
        c.esi = c.esi + 0x84Cu;  // 004C0D61 add esi, 0x84C
        if (c.eax <= 0x1u) {  // 004C0D6A jnbe 0x004C0D77
            Push(c, 0x5u);  // 004C0D6C push 0x05
            Push(c, 0x2u);  // 004C0D6E push 0x02
            c.ecx = c.esi;  // 004C0D70 mov ecx, esi
            CallAt(c, 0x00015A90, 0x004C0D77);  // 004C0D72 call 0x00015A90
        }
        c.eax = R32(c.esi);  // 004C0D77 mov eax, [esi]
        c.edx = R32(c.eax + 0x4u);  // 004C0D79 mov edx, [eax+0x04]
        c.eax = c.eax + 0x4u;  // 004C0D7C add eax, 0x04
        Push(c, c.edx);  // 004C0D7F push edx
        CallAt(c, R32(0x922540u), 0x004C0D86);  // 004C0D80 call [0x00922540]
        c.esp = c.esp + 0x4u;  // 004C0D86 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x10u);  // 004C0D89 mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 004C0D8D pop edi
    c.esi = Pop(c);  // 004C0D8E pop esi
    W32(c.fs_base, c.ecx);  // 004C0D8F mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 004C0D96 add esp, 0x14
    return Ret(c);  // 004C0D99 ret
}

// BroLvl_tunisia_Event5TruckGuys (004C1EF0): the texts event5_truckguy1_spawner, event5_truckguy2_spawner, event5_truckguy1, event5_truckguy2, targetname, event5_truck_prone, event5_truck_boxnode; calls ScriptString_FromText, ScriptString_Release, ScriptString_Copy, Scr_StartThread_ent_str_f_f_TUNISIA; the script interface's 0x9221C4, 0x922520, 0x922214, 0x922D94, 0x922D6C, 0x922B54; an SEH frame
void BroLvl_tunisia_Event5TruckGuys(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004C1EF0 push 0xFFFFFFFF
    Push(c, 0x3441BBu);  // 004C1EF2 push 0x3441BB
    c.eax = R32(c.fs_base);  // 004C1EF7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004C1EFD push eax
    W32(c.fs_base, c.esp);  // 004C1EFE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 004C1F05 sub esp, 0x18
    Push(c, c.ebx);  // 004C1F08 push ebx
    Push(c, c.ebp);  // 004C1F09 push ebp
    Push(c, c.esi);  // 004C1F0A push esi
    Push(c, c.edi);  // 004C1F0B push edi
    Push(c, 0x7FE2A8u);  // 004C1F0C push 0x7FE2A8
    c.ecx = c.esp + 0x14u;  // 004C1F11 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004C1F1A);  // 004C1F15 call 0x0011EB50
    Push(c, 0x0u);  // 004C1F1A push 0x00
    Push(c, 0x0u);  // 004C1F1C push 0x00
    Push(c, 0x0u);  // 004C1F1E push 0x00
    c.eax = c.esp + 0x1Cu;  // 004C1F20 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 004C1F24 push 0xD786B4C
    Push(c, c.eax);  // 004C1F29 push eax
    W32(c.esp + 0x44u, 0x0u);  // 004C1F2A mov dword ptr [esp+0x44], 0x00
    CallAt(c, R32(0x9221C4u), 0x004C1F38);  // 004C1F32 call [0x009221C4]
    Push(c, 0x0u);  // 004C1F38 push 0x00
    Push(c, c.eax);  // 004C1F3A push eax
    CallAt(c, R32(0x922520u), 0x004C1F41);  // 004C1F3B call [0x00922520]
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 004C1F41 or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x1Cu;  // 004C1F44 add esp, 0x1C
    c.ecx = c.esp + 0x10u;  // 004C1F47 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 004C1F4B mov esi, eax
    W32(c.esp + 0x30u, c.ebp);  // 004C1F4D mov [esp+0x30], ebp
    CallAt(c, 0x0011D640, 0x004C1F56);  // 004C1F51 call 0x0011D640
    Push(c, 0x7FE28Cu);  // 004C1F56 push 0x7FE28C
    c.ecx = c.esp + 0x14u;  // 004C1F5B lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004C1F64);  // 004C1F5F call 0x0011EB50
    Push(c, 0x0u);  // 004C1F64 push 0x00
    Push(c, 0x0u);  // 004C1F66 push 0x00
    Push(c, 0x0u);  // 004C1F68 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 004C1F6A lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 004C1F6E push 0xD786B4C
    Push(c, c.ecx);  // 004C1F73 push ecx
    W32(c.esp + 0x44u, 0x1u);  // 004C1F74 mov dword ptr [esp+0x44], 0x01
    CallAt(c, R32(0x9221C4u), 0x004C1F82);  // 004C1F7C call [0x009221C4]
    Push(c, 0x0u);  // 004C1F82 push 0x00
    Push(c, c.eax);  // 004C1F84 push eax
    CallAt(c, R32(0x922520u), 0x004C1F8B);  // 004C1F85 call [0x00922520]
    c.esp = c.esp + 0x1Cu;  // 004C1F8B add esp, 0x1C
    c.ecx = c.esp + 0x10u;  // 004C1F8E lea ecx, [esp+0x10]
    c.edi = c.eax;  // 004C1F92 mov edi, eax
    W32(c.esp + 0x30u, c.ebp);  // 004C1F94 mov [esp+0x30], ebp
    CallAt(c, 0x0011D640, 0x004C1F9D);  // 004C1F98 call 0x0011D640
    Push(c, c.esi);  // 004C1F9D push esi
    CallAt(c, R32(0x922214u), 0x004C1FA4);  // 004C1F9E call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004C1FA4 add esp, 0x04
    if (c.eax == 0) goto loc_004C2150;  // 004C1FA9 jz 0x004C2150
    Push(c, c.edi);  // 004C1FAF push edi
    CallAt(c, R32(0x922214u), 0x004C1FB6);  // 004C1FB0 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004C1FB6 add esp, 0x04
    if (c.eax == 0) goto loc_004C2150;  // 004C1FBB jz 0x004C2150
    Push(c, 0x0u);  // 004C1FC1 push 0x00
    Push(c, c.esi);  // 004C1FC3 push esi
    CallAt(c, R32(0x922D94u), 0x004C1FCA);  // 004C1FC4 call [0x00922D94]
    Push(c, 0x0u);  // 004C1FCA push 0x00
    Push(c, c.edi);  // 004C1FCC push edi
    CallAt(c, R32(0x922D94u), 0x004C1FD3);  // 004C1FCD call [0x00922D94]
    Push(c, 0x7A69u);  // 004C1FD3 push 0x7A69
    Push(c, c.esi);  // 004C1FD8 push esi
    CallAt(c, R32(0x922D6Cu), 0x004C1FDF);  // 004C1FD9 call [0x00922D6C]
    Push(c, 0x7A69u);  // 004C1FDF push 0x7A69
    Push(c, c.edi);  // 004C1FE4 push edi
    CallAt(c, R32(0x922D6Cu), 0x004C1FEB);  // 004C1FE5 call [0x00922D6C]
    c.esp = c.esp + 0x20u;  // 004C1FEB add esp, 0x20
    Push(c, 0x7FDD60u);  // 004C1FEE push 0x7FDD60
    c.ecx = c.esp + 0x14u;  // 004C1FF3 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004C1FFC);  // 004C1FF7 call 0x0011EB50
    Push(c, c.ecx);  // 004C1FFC push ecx
    c.edx = c.esp + 0x14u;  // 004C1FFD lea edx, [esp+0x14]
    c.ecx = c.esp;  // 004C2001 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004C2003 mov [esp+0x1C], esp
    Push(c, c.edx);  // 004C2007 push edx
    W32(c.esp + 0x38u, 0x2u);  // 004C2008 mov dword ptr [esp+0x38], 0x02
    CallAt(c, 0x0011D5E0, 0x004C2015);  // 004C2010 call 0x0011D5E0
    Push(c, c.esi);  // 004C2015 push esi
    CallAt(c, R32(0x922B54u), 0x004C201C);  // 004C2016 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 004C201C add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 004C201F lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, c.ebp);  // 004C2023 mov [esp+0x30], ebp
    CallAt(c, 0x0011D640, 0x004C202C);  // 004C2027 call 0x0011D640
    Push(c, 0x7FDD4Cu);  // 004C202C push 0x7FDD4C
    c.ecx = c.esp + 0x14u;  // 004C2031 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004C203A);  // 004C2035 call 0x0011EB50
    Push(c, c.ecx);  // 004C203A push ecx
    c.eax = c.esp + 0x14u;  // 004C203B lea eax, [esp+0x14]
    c.ecx = c.esp;  // 004C203F mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004C2041 mov [esp+0x1C], esp
    Push(c, c.eax);  // 004C2045 push eax
    W32(c.esp + 0x38u, 0x3u);  // 004C2046 mov dword ptr [esp+0x38], 0x03
    CallAt(c, 0x0011D5E0, 0x004C2053);  // 004C204E call 0x0011D5E0
    Push(c, c.edi);  // 004C2053 push edi
    CallAt(c, R32(0x922B54u), 0x004C205A);  // 004C2054 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 004C205A add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 004C205D lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, c.ebp);  // 004C2061 mov [esp+0x30], ebp
    CallAt(c, 0x0011D640, 0x004C206A);  // 004C2065 call 0x0011D640
    Push(c, 0x82DDA8u);  // 004C206A push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 004C206F lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004C2078);  // 004C2073 call 0x0011EB50
    c.ebx = c.eax;  // 004C2078 mov ebx, eax
    Push(c, 0x7FE278u);  // 004C207A push 0x7FE278
    c.ecx = c.esp + 0x18u;  // 004C207F lea ecx, [esp+0x18]
    W32(c.esp + 0x34u, 0x4u);  // 004C2083 mov dword ptr [esp+0x34], 0x04
    CallAt(c, 0x0011EB50, 0x004C2090);  // 004C208B call 0x0011EB50
    c.ecx = c.esp + 0x10u;  // 004C2090 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004C2094 push ecx
    Push(c, c.ebx);  // 004C2095 push ebx
    Push(c, c.eax);  // 004C2096 push eax
    Push(c, c.ecx);  // 004C2097 push ecx
    c.eax = c.esp;  // 004C2098 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 004C209A mov [esp+0x34], esp
    Push(c, 0x4BED20u);  // 004C209E push 0x4BED20
    Push(c, 0x0u);  // 004C20A3 push 0x00
    Push(c, 0x0u);  // 004C20A5 push 0x00
    Push(c, 0x0u);  // 004C20A7 push 0x00
    Push(c, 0x0u);  // 004C20A9 push 0x00
    W8(c.esp + 0x54u, uint8_t(0x5u));  // 004C20AB mov byte ptr [esp+0x54], 0x05
    W32(c.esp + 0x34u, 0x5u);  // 004C20B0 mov dword ptr [esp+0x34], 0x05
    W32(c.eax, c.esi);  // 004C20B8 mov [eax], esi
    CallAt(c, 0x004E9500, 0x004C20BF);  // 004C20BA call 0x004E9500
    c.esp = c.esp + 0x24u;  // 004C20BF add esp, 0x24
    c.ecx = c.esp + 0x14u;  // 004C20C2 lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t(0x4u));  // 004C20C6 mov byte ptr [esp+0x30], 0x04
    CallAt(c, 0x0011D640, 0x004C20D0);  // 004C20CB call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 004C20D0 lea ecx, [esp+0x18]
    W32(c.esp + 0x30u, c.ebp);  // 004C20D4 mov [esp+0x30], ebp
    CallAt(c, 0x0011D640, 0x004C20DD);  // 004C20D8 call 0x0011D640
    Push(c, 0x82DDA8u);  // 004C20DD push 0x82DDA8
    c.ecx = c.esp + 0x24u;  // 004C20E2 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x004C20EB);  // 004C20E6 call 0x0011EB50
    c.esi = c.eax;  // 004C20EB mov esi, eax
    c.ebx = 0x6u;  // 004C20ED mov ebx, 0x06
    Push(c, 0x7FE260u);  // 004C20F2 push 0x7FE260
    c.ecx = c.esp + 0x20u;  // 004C20F7 lea ecx, [esp+0x20]
    W32(c.esp + 0x34u, c.ebx);  // 004C20FB mov [esp+0x34], ebx
    CallAt(c, 0x0011EB50, 0x004C2104);  // 004C20FF call 0x0011EB50
    c.edx = c.esp + 0x18u;  // 004C2104 lea edx, [esp+0x18]
    Push(c, c.edx);  // 004C2108 push edx
    Push(c, c.esi);  // 004C2109 push esi
    Push(c, c.eax);  // 004C210A push eax
    Push(c, c.ecx);  // 004C210B push ecx
    c.eax = c.esp;  // 004C210C mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 004C210E mov [esp+0x34], esp
    Push(c, 0x4BED20u);  // 004C2112 push 0x4BED20
    Push(c, 0x0u);  // 004C2117 push 0x00
    Push(c, 0x0u);  // 004C2119 push 0x00
    Push(c, 0x0u);  // 004C211B push 0x00
    Push(c, 0x0u);  // 004C211D push 0x00
    W8(c.esp + 0x54u, uint8_t(0x7u));  // 004C211F mov byte ptr [esp+0x54], 0x07
    W32(c.esp + 0x3Cu, 0x5u);  // 004C2124 mov dword ptr [esp+0x3C], 0x05
    W32(c.eax, c.edi);  // 004C212C mov [eax], edi
    CallAt(c, 0x004E9500, 0x004C2133);  // 004C212E call 0x004E9500
    c.esp = c.esp + 0x24u;  // 004C2133 add esp, 0x24
    c.ecx = c.esp + 0x1Cu;  // 004C2136 lea ecx, [esp+0x1C]
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 004C213A mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x004C2143);  // 004C213E call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 004C2143 lea ecx, [esp+0x20]
    W32(c.esp + 0x30u, c.ebp);  // 004C2147 mov [esp+0x30], ebp
    CallAt(c, 0x0011D640, 0x004C2150);  // 004C214B call 0x0011D640
loc_004C2150:
    c.ecx = R32(c.esp + 0x28u);  // 004C2150 mov ecx, [esp+0x28]
    c.edi = Pop(c);  // 004C2154 pop edi
    c.esi = Pop(c);  // 004C2155 pop esi
    c.ebp = Pop(c);  // 004C2156 pop ebp
    W32(c.fs_base, c.ecx);  // 004C2157 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004C215E pop ebx
    c.esp = c.esp + 0x24u;  // 004C215F add esp, 0x24
    return Ret(c);  // 004C2162 ret
}

// BroLvl_tunisia_NearestInArray (004C2170): the positions of an array's entities read (0x922B20) and compared; calls DynArray_Resize; the script interface's 0x922B20
void BroLvl_tunisia_NearestInArray(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    c.esp = c.esp - 0x18u;  // 004C2170 sub esp, 0x18
    Push(c, c.esi);  // 004C2173 push esi
    c.esi = R32(0x921D6Cu);  // 004C2174 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004C217A mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004C2180 add esi, 0x90C
    if (int32_t(c.eax) == 0) {  // 004C2188 jnbe 0x004C2195
        Push(c, 0x4u);  // 004C218A push 0x04
        Push(c, 0x1u);  // 004C218C push 0x01
        c.ecx = c.esi;  // 004C218E mov ecx, esi
        CallAt(c, 0x00015A90, 0x004C2195);  // 004C2190 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004C2195 mov esi, [esi]
    c.eax = R32(c.esi);  // 004C2197 mov eax, [esi]
    Push(c, c.edi);  // 004C2199 push edi
    Push(c, c.eax);  // 004C219A push eax
    c.ecx = c.esp + 0x18u;  // 004C219B lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 004C219F push ecx
    CallAt(c, R32(0x922B20u), 0x004C21A6);  // 004C21A0 call [0x00922B20]
    c.edx = R32(c.eax);  // 004C21A6 mov edx, [eax]
    c.esi = R32(0x921D6Cu);  // 004C21A8 mov esi, [0x00921D6C]
    c.ecx = R32(c.eax + 0x4u);  // 004C21AE mov ecx, [eax+0x04]
    c.esi = c.esi + 0x90Cu;  // 004C21B1 add esi, 0x90C
    W32(c.esp + 0x10u, c.edx);  // 004C21B7 mov [esp+0x10], edx
    c.edx = R32(c.eax + 0x8u);  // 004C21BB mov edx, [eax+0x08]
    c.eax = R32(c.esi + 0x8u);  // 004C21BE mov eax, [esi+0x08]
    c.esp = c.esp + 0x8u;  // 004C21C1 add esp, 0x08
    ua = c.eax;
    W32(c.esp + 0xCu, c.ecx);  // 004C21C6 mov [esp+0x0C], ecx
    c.edi = uint32_t(sse_cvtt(F(c.esp + 0xCu)));  // 004C21CA cvttss2si edi, [esp+0x0C]
    W32(c.esp + 0x10u, c.edx);  // 004C21D0 mov [esp+0x10], edx
    if (int32_t(ua) == 0) {  // 004C21D4 jnbe 0x004C21E1
        Push(c, 0x4u);  // 004C21D6 push 0x04
        Push(c, 0x1u);  // 004C21D8 push 0x01
        c.ecx = c.esi;  // 004C21DA mov ecx, esi
        CallAt(c, 0x00015A90, 0x004C21E1);  // 004C21DC call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004C21E1 mov esi, [esi]
    c.eax = R32(c.esi);  // 004C21E3 mov eax, [esi]
    c.ecx = R32(0x921D6Cu);  // 004C21E5 mov ecx, [0x00921D6C]
    W32(c.ecx + 0x858u, c.eax);  // 004C21EB mov [ecx+0x858], eax
    c.esi = R32(0x921D6Cu);  // 004C21F1 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004C21F7 mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004C21FD add esi, 0x90C
    if (c.eax <= 0x1u) {  // 004C2206 jnbe 0x004C2213
        Push(c, 0x5u);  // 004C2208 push 0x05
        Push(c, 0x2u);  // 004C220A push 0x02
        c.ecx = c.esi;  // 004C220C mov ecx, esi
        CallAt(c, 0x00015A90, 0x004C2213);  // 004C220E call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004C2213 mov eax, [esi]
    c.edx = R32(c.eax + 0x4u);  // 004C2215 mov edx, [eax+0x04]
    c.eax = c.eax + 0x4u;  // 004C2218 add eax, 0x04
    Push(c, c.edx);  // 004C221B push edx
    c.eax = c.esp + 0x18u;  // 004C221C lea eax, [esp+0x18]
    Push(c, c.eax);  // 004C2220 push eax
    CallAt(c, R32(0x922B20u), 0x004C2227);  // 004C2221 call [0x00922B20]
    c.edx = R32(c.eax + 0x4u);  // 004C2227 mov edx, [eax+0x04]
    c.ecx = R32(c.eax);  // 004C222A mov ecx, [eax]
    c.eax = R32(c.eax + 0x8u);  // 004C222C mov eax, [eax+0x08]
    c.esp = c.esp + 0x8u;  // 004C222F add esp, 0x08
    W32(c.esp + 0xCu, c.edx);  // 004C2232 mov [esp+0x0C], edx
    c.xmm[0].f[0] = float(int32_t(c.edi));  // 004C2236 cvtsi2ss xmm0, edi
    fa = c.xmm[0].f[0]; fb = F(c.esp + 0xCu);
    W32(c.esp + 0x8u, c.ecx);  // 004C223F mov [esp+0x08], ecx
    W32(c.esp + 0x10u, c.eax);  // 004C2243 mov [esp+0x10], eax
    if (fa > fb) {  // 004C2247 jbe 0x004C2250
        c.eax = 0x1u;  // 004C2249 mov eax, 0x01
        goto loc_004C2252;  // 004C224E jmp 0x004C2252
    }
    c.eax = 0u;  // 004C2250 xor eax, eax
loc_004C2252:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004C2252 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 004C225D lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 004C2261 jnp 0x004C22ED
        c.esi = R32(0x921D6Cu);  // 004C2267 mov esi, [0x00921D6C]
        c.eax = R32(c.esi + 0x914u);  // 004C226D mov eax, [esi+0x914]
        c.esi = c.esi + 0x90Cu;  // 004C2273 add esi, 0x90C
        if (c.eax <= 0x1u) {  // 004C227C jnbe 0x004C2289
            Push(c, 0x5u);  // 004C227E push 0x05
            Push(c, 0x2u);  // 004C2280 push 0x02
            c.ecx = c.esi;  // 004C2282 mov ecx, esi
            CallAt(c, 0x00015A90, 0x004C2289);  // 004C2284 call 0x00015A90
        }
        c.eax = R32(c.esi);  // 004C2289 mov eax, [esi]
        c.ecx = R32(c.eax + 0x4u);  // 004C228B mov ecx, [eax+0x04]
        c.eax = c.eax + 0x4u;  // 004C228E add eax, 0x04
        Push(c, c.ecx);  // 004C2291 push ecx
        c.edx = c.esp + 0x18u;  // 004C2292 lea edx, [esp+0x18]
        Push(c, c.edx);  // 004C2296 push edx
        CallAt(c, R32(0x922B20u), 0x004C229D);  // 004C2297 call [0x00922B20]
        c.ecx = R32(c.eax);  // 004C229D mov ecx, [eax]
        c.edx = R32(c.eax + 0x4u);  // 004C229F mov edx, [eax+0x04]
        c.eax = R32(c.eax + 0x8u);  // 004C22A2 mov eax, [eax+0x08]
        c.esi = R32(0x921D6Cu);  // 004C22A5 mov esi, [0x00921D6C]
        c.esi = c.esi + 0x90Cu;  // 004C22AB add esi, 0x90C
        W32(c.esp + 0x18u, c.eax);  // 004C22B1 mov [esp+0x18], eax
        c.eax = R32(c.esi + 0x8u);  // 004C22B5 mov eax, [esi+0x08]
        c.esp = c.esp + 0x8u;  // 004C22B8 add esp, 0x08
        ua = c.eax; ub = 0x1u;
        W32(c.esp + 0xCu, c.edx);  // 004C22BE mov [esp+0x0C], edx
        c.edi = uint32_t(sse_cvtt(F(c.esp + 0xCu)));  // 004C22C2 cvttss2si edi, [esp+0x0C]
        W32(c.esp + 0x8u, c.ecx);  // 004C22C8 mov [esp+0x08], ecx
        if (ua <= ub) {  // 004C22CC jnbe 0x004C22D9
            Push(c, 0x5u);  // 004C22CE push 0x05
            Push(c, 0x2u);  // 004C22D0 push 0x02
            c.ecx = c.esi;  // 004C22D2 mov ecx, esi
            CallAt(c, 0x00015A90, 0x004C22D9);  // 004C22D4 call 0x00015A90
        }
        c.eax = R32(c.esi);  // 004C22D9 mov eax, [esi]
        c.ecx = R32(c.eax + 0x4u);  // 004C22DB mov ecx, [eax+0x04]
        c.edx = R32(0x921D6Cu);  // 004C22DE mov edx, [0x00921D6C]
        c.eax = c.eax + 0x4u;  // 004C22E4 add eax, 0x04
        W32(c.edx + 0x858u, c.ecx);  // 004C22E7 mov [edx+0x858], ecx
    }
    c.esi = R32(0x921D6Cu);  // 004C22ED mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004C22F3 mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004C22F9 add esi, 0x90C
    if (c.eax <= 0x2u) {  // 004C2302 jnbe 0x004C230F
        Push(c, 0x6u);  // 004C2304 push 0x06
        Push(c, 0x3u);  // 004C2306 push 0x03
        c.ecx = c.esi;  // 004C2308 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004C230F);  // 004C230A call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004C230F mov eax, [esi]
    c.eax = c.eax + 0x8u;  // 004C2311 add eax, 0x08
    c.eax = R32(c.eax);  // 004C2314 mov eax, [eax]
    Push(c, c.eax);  // 004C2316 push eax
    c.ecx = c.esp + 0x18u;  // 004C2317 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 004C231B push ecx
    CallAt(c, R32(0x922B20u), 0x004C2322);  // 004C231C call [0x00922B20]
    c.edx = R32(c.eax);  // 004C2322 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 004C2324 mov ecx, [eax+0x04]
    c.esp = c.esp + 0x8u;  // 004C2327 add esp, 0x08
    W32(c.esp + 0x8u, c.edx);  // 004C232A mov [esp+0x08], edx
    c.edx = R32(c.eax + 0x8u);  // 004C232E mov edx, [eax+0x08]
    c.xmm[0].f[0] = float(int32_t(c.edi));  // 004C2331 cvtsi2ss xmm0, edi
    W32(c.esp + 0xCu, c.ecx);  // 004C2335 mov [esp+0x0C], ecx
    fa = c.xmm[0].f[0]; fb = F(c.esp + 0xCu);
    W32(c.esp + 0x10u, c.edx);  // 004C233E mov [esp+0x10], edx
    c.edi = Pop(c);  // 004C2342 pop edi
    if (fa > fb) {  // 004C2343 jbe 0x004C234C
        c.eax = 0x1u;  // 004C2345 mov eax, 0x01
        goto loc_004C234E;  // 004C234A jmp 0x004C234E
    }
    c.eax = 0u;  // 004C234C xor eax, eax
loc_004C234E:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004C234E cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 004C2359 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 004C235D jnp 0x004C23CC
        c.esi = R32(0x921D6Cu);  // 004C235F mov esi, [0x00921D6C]
        c.eax = R32(c.esi + 0x914u);  // 004C2365 mov eax, [esi+0x914]
        c.esi = c.esi + 0x90Cu;  // 004C236B add esi, 0x90C
        if (c.eax <= 0x2u) {  // 004C2374 jnbe 0x004C2381
            Push(c, 0x6u);  // 004C2376 push 0x06
            Push(c, 0x3u);  // 004C2378 push 0x03
            c.ecx = c.esi;  // 004C237A mov ecx, esi
            CallAt(c, 0x00015A90, 0x004C2381);  // 004C237C call 0x00015A90
        }
        c.eax = R32(c.esi);  // 004C2381 mov eax, [esi]
        c.eax = c.eax + 0x8u;  // 004C2383 add eax, 0x08
        c.eax = R32(c.eax);  // 004C2386 mov eax, [eax]
        Push(c, c.eax);  // 004C2388 push eax
        c.ecx = c.esp + 0x14u;  // 004C2389 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004C238D push ecx
        CallAt(c, R32(0x922B20u), 0x004C2394);  // 004C238E call [0x00922B20]
        c.esi = R32(0x921D6Cu);  // 004C2394 mov esi, [0x00921D6C]
        c.eax = R32(c.esi + 0x914u);  // 004C239A mov eax, [esi+0x914]
        c.esi = c.esi + 0x90Cu;  // 004C23A0 add esi, 0x90C
        c.esp = c.esp + 0x8u;  // 004C23A6 add esp, 0x08
        if (c.eax <= 0x2u) {  // 004C23AC jnbe 0x004C23B9
            Push(c, 0x6u);  // 004C23AE push 0x06
            Push(c, 0x3u);  // 004C23B0 push 0x03
            c.ecx = c.esi;  // 004C23B2 mov ecx, esi
            CallAt(c, 0x00015A90, 0x004C23B9);  // 004C23B4 call 0x00015A90
        }
        c.eax = R32(c.esi);  // 004C23B9 mov eax, [esi]
        c.edx = R32(c.eax + 0x8u);  // 004C23BB mov edx, [eax+0x08]
        c.eax = c.eax + 0x8u;  // 004C23BE add eax, 0x08
        c.eax = R32(0x921D6Cu);  // 004C23C1 mov eax, [0x00921D6C]
        W32(c.eax + 0x858u, c.edx);  // 004C23C6 mov [eax+0x858], edx
    }
    c.esi = Pop(c);  // 004C23CC pop esi
    c.esp = c.esp + 0x18u;  // 004C23CD add esp, 0x18
    return Ret(c);  // 004C23D0 ret
}

// BroLvl_tunisia_Event4SchreckWest (004C25C0): the texts event4_schreck_spawner, targetname, event4_schreck_destination_west; calls ScriptString_FromText, ScriptString_Release, Scr_StartThread_ent_str_f_f_TUNISIA; the script interface's 0x9221C4, 0x922520, 0x922214, 0x922D94; an SEH frame
void BroLvl_tunisia_Event4SchreckWest(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004C25C0 push 0xFFFFFFFF
    Push(c, 0x3441F7u);  // 004C25C2 push 0x3441F7
    c.eax = R32(c.fs_base);  // 004C25C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004C25CD push eax
    W32(c.fs_base, c.esp);  // 004C25CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 004C25D5 sub esp, 0x10
    Push(c, c.esi);  // 004C25D8 push esi
    Push(c, c.edi);  // 004C25D9 push edi
    Push(c, 0x7FE310u);  // 004C25DA push 0x7FE310
    c.ecx = c.esp + 0xCu;  // 004C25DF lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004C25E8);  // 004C25E3 call 0x0011EB50
    Push(c, 0x0u);  // 004C25E8 push 0x00
    Push(c, 0x0u);  // 004C25EA push 0x00
    Push(c, 0x0u);  // 004C25EC push 0x00
    c.eax = c.esp + 0x14u;  // 004C25EE lea eax, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 004C25F2 push 0xD786B4C
    Push(c, c.eax);  // 004C25F7 push eax
    W32(c.esp + 0x34u, 0x0u);  // 004C25F8 mov dword ptr [esp+0x34], 0x00
    CallAt(c, R32(0x9221C4u), 0x004C2606);  // 004C2600 call [0x009221C4]
    Push(c, 0x0u);  // 004C2606 push 0x00
    Push(c, c.eax);  // 004C2608 push eax
    CallAt(c, R32(0x922520u), 0x004C260F);  // 004C2609 call [0x00922520]
    c.esp = c.esp + 0x1Cu;  // 004C260F add esp, 0x1C
    c.ecx = c.esp + 0x8u;  // 004C2612 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 004C2616 mov esi, eax
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 004C2618 mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004C2625);  // 004C2620 call 0x0011D640
    Push(c, c.esi);  // 004C2625 push esi
    CallAt(c, R32(0x922214u), 0x004C262C);  // 004C2626 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004C262C add esp, 0x04
    if (c.eax != 0) {  // 004C2631 jz 0x004C26BA
        Push(c, 0x0u);  // 004C2637 push 0x00
        Push(c, c.esi);  // 004C2639 push esi
        CallAt(c, R32(0x922D94u), 0x004C2640);  // 004C263A call [0x00922D94]
        c.esp = c.esp + 0x8u;  // 004C2640 add esp, 0x08
        Push(c, 0x82DDA8u);  // 004C2643 push 0x82DDA8
        c.ecx = c.esp + 0x14u;  // 004C2648 lea ecx, [esp+0x14]
        CallAt(c, 0x0011EB50, 0x004C2651);  // 004C264C call 0x0011EB50
        c.edi = c.eax;  // 004C2651 mov edi, eax
        Push(c, 0x7FE2F0u);  // 004C2653 push 0x7FE2F0
        c.ecx = c.esp + 0x10u;  // 004C2658 lea ecx, [esp+0x10]
        W32(c.esp + 0x24u, 0x1u);  // 004C265C mov dword ptr [esp+0x24], 0x01
        CallAt(c, 0x0011EB50, 0x004C2669);  // 004C2664 call 0x0011EB50
        c.ecx = c.esp + 0x8u;  // 004C2669 lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 004C266D push ecx
        Push(c, c.edi);  // 004C266E push edi
        Push(c, c.eax);  // 004C266F push eax
        Push(c, c.ecx);  // 004C2670 push ecx
        c.eax = c.esp;  // 004C2671 mov eax, esp
        W32(c.esp + 0x24u, c.esp);  // 004C2673 mov [esp+0x24], esp
        Push(c, 0x4BED20u);  // 004C2677 push 0x4BED20
        Push(c, 0x0u);  // 004C267C push 0x00
        Push(c, 0x0u);  // 004C267E push 0x00
        Push(c, 0x0u);  // 004C2680 push 0x00
        Push(c, 0x0u);  // 004C2682 push 0x00
        W8(c.esp + 0x44u, uint8_t(0x2u));  // 004C2684 mov byte ptr [esp+0x44], 0x02
        W32(c.esp + 0x2Cu, 0x5u);  // 004C2689 mov dword ptr [esp+0x2C], 0x05
        W32(c.eax, c.esi);  // 004C2691 mov [eax], esi
        CallAt(c, 0x004E9500, 0x004C2698);  // 004C2693 call 0x004E9500
        c.esp = c.esp + 0x24u;  // 004C2698 add esp, 0x24
        c.ecx = c.esp + 0xCu;  // 004C269B lea ecx, [esp+0x0C]
        W8(c.esp + 0x20u, uint8_t(0x1u));  // 004C269F mov byte ptr [esp+0x20], 0x01
        CallAt(c, 0x0011D640, 0x004C26A9);  // 004C26A4 call 0x0011D640
        c.ecx = c.esp + 0x10u;  // 004C26A9 lea ecx, [esp+0x10]
        W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 004C26AD mov dword ptr [esp+0x20], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x004C26BA);  // 004C26B5 call 0x0011D640
    }
    c.ecx = R32(c.esp + 0x18u);  // 004C26BA mov ecx, [esp+0x18]
    c.edi = Pop(c);  // 004C26BE pop edi
    W32(c.fs_base, c.ecx);  // 004C26BF mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004C26C6 pop esi
    c.esp = c.esp + 0x1Cu;  // 004C26C7 add esp, 0x1C
    return Ret(c);  // 004C26CA ret
}

// BroLvl_tunisia_DeleteGroups_Event4Tanks (004C29FD): a piece of BroLvl_tunisia_HandleEarlyEventGroups (+0x21D); the groups from event4_tanks on deleted (0x922540); the texts event4_tanks, event3_cleanuptarget, event4_justincase1, event4_justincase2, event5_justincase; calls DynArray_Resize, ScriptString_FromText, Scr_GetArgStrings, ScriptString_Release, Scr_Free; the script interface's 0x922540; a loop
void BroLvl_tunisia_DeleteGroups_Event4Tanks(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = c.ecx;  // 004C29FD lea ecx, [ecx]
loc_004C2A00:
    if (c.esi < c.ecx) {  // 004C2A02 jnb 0x004C2A0D
        c.eax = R32(c.esp + 0xCu);  // 004C2A04 mov eax, [esp+0x0C]
        c.eax = c.eax + c.esi * 4;  // 004C2A08 lea eax, [eax+esi*4]
        goto loc_004C2A25;  // 004C2A0B jmp 0x004C2A25
    }
    c.eax = c.esi + 0x1u;  // 004C2A0D lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 004C2A10 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 004C2A13 push ecx
    Push(c, c.eax);  // 004C2A14 push eax
    c.ecx = c.esp + 0x14u;  // 004C2A15 lea ecx, [esp+0x14]
    CallAt(c, 0x00015A90, 0x004C2A1E);  // 004C2A19 call 0x00015A90
    c.edx = R32(c.esp + 0xCu);  // 004C2A1E mov edx, [esp+0x0C]
    c.eax = c.edx + c.esi * 4;  // 004C2A22 lea eax, [edx+esi*4]
loc_004C2A25:
    c.eax = R32(c.eax);  // 004C2A25 mov eax, [eax]
    Push(c, c.eax);  // 004C2A27 push eax
    CallAt(c, R32(0x922540u), 0x004C2A2E);  // 004C2A28 call [0x00922540]
    c.ecx = R32(c.esp + 0x18u);  // 004C2A2E mov ecx, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 004C2A32 add esp, 0x04
    c.esi = c.esi + 1u;  // 004C2A35 inc esi
    c.eax = 0u;  // 004C2A36 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 004C2A3A setl al
    if (c.eax != c.ebx) goto loc_004C2A00;  // 004C2A3F jnz 0x004C2A00
    Push(c, 0x7FE39Cu);  // 004C2A41 push 0x7FE39C
    c.ecx = c.esp + 0xCu;  // 004C2A46 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004C2A4F);  // 004C2A4A call 0x0011EB50
    Push(c, c.ebx);  // 004C2A4F push ebx
    c.ecx = c.esp + 0x10u;  // 004C2A50 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004C2A54 push ecx
    c.eax = 0x2D36ED4Eu;  // 004C2A55 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 004C2A5A push eax
    c.edx = c.esp + 0x14u;  // 004C2A5B lea edx, [esp+0x14]
    Push(c, c.edx);  // 004C2A5F push edx
    W8(c.esp + 0x30u, uint8_t(0x5u));  // 004C2A60 mov byte ptr [esp+0x30], 0x05
    CallAt(c, 0x0011F5D0, 0x004C2A6A);  // 004C2A65 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 004C2A6A add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 004C2A6D lea ecx, [esp+0x08]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 004C2A71 mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x004C2A7A);  // 004C2A75 call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 004C2A7A mov ecx, [esp+0x14]
    c.eax = 0u;  // 004C2A7E xor eax, eax
    c.esi = 0u;  // 004C2A80 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 004C2A84 setnle al
    if (c.eax == c.ebx) goto loc_004C2AD1;  // 004C2A89 jz 0x004C2AD1
    goto loc_004C2A90;  // 004C2A8B jmp 0x004C2A90
loc_004C2A90:
    if (c.esi < c.ecx) {  // 004C2A92 jnb 0x004C2A9D
        c.eax = R32(c.esp + 0xCu);  // 004C2A94 mov eax, [esp+0x0C]
        c.eax = c.eax + c.esi * 4;  // 004C2A98 lea eax, [eax+esi*4]
        goto loc_004C2AB5;  // 004C2A9B jmp 0x004C2AB5
    }
    c.eax = c.esi + 0x1u;  // 004C2A9D lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 004C2AA0 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 004C2AA3 push ecx
    Push(c, c.eax);  // 004C2AA4 push eax
    c.ecx = c.esp + 0x14u;  // 004C2AA5 lea ecx, [esp+0x14]
    CallAt(c, 0x00015A90, 0x004C2AAE);  // 004C2AA9 call 0x00015A90
    c.edx = R32(c.esp + 0xCu);  // 004C2AAE mov edx, [esp+0x0C]
    c.eax = c.edx + c.esi * 4;  // 004C2AB2 lea eax, [edx+esi*4]
loc_004C2AB5:
    c.eax = R32(c.eax);  // 004C2AB5 mov eax, [eax]
    Push(c, c.eax);  // 004C2AB7 push eax
    CallAt(c, R32(0x922540u), 0x004C2ABE);  // 004C2AB8 call [0x00922540]
    c.ecx = R32(c.esp + 0x18u);  // 004C2ABE mov ecx, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 004C2AC2 add esp, 0x04
    c.esi = c.esi + 1u;  // 004C2AC5 inc esi
    c.eax = 0u;  // 004C2AC6 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 004C2ACA setl al
    if (c.eax != c.ebx) goto loc_004C2A90;  // 004C2ACF jnz 0x004C2A90
loc_004C2AD1:
    Push(c, 0x7FE384u);  // 004C2AD1 push 0x7FE384
    c.ecx = c.esp + 0xCu;  // 004C2AD6 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004C2ADF);  // 004C2ADA call 0x0011EB50
    Push(c, c.ebx);  // 004C2ADF push ebx
    c.ecx = c.esp + 0x10u;  // 004C2AE0 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004C2AE4 push ecx
    c.eax = 0xD786B4Cu;  // 004C2AE5 mov eax, 0xD786B4C
    Push(c, c.eax);  // 004C2AEA push eax
    c.edx = c.esp + 0x14u;  // 004C2AEB lea edx, [esp+0x14]
    Push(c, c.edx);  // 004C2AEF push edx
    W8(c.esp + 0x30u, uint8_t(0x6u));  // 004C2AF0 mov byte ptr [esp+0x30], 0x06
    CallAt(c, 0x0011F5D0, 0x004C2AFA);  // 004C2AF5 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 004C2AFA add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 004C2AFD lea ecx, [esp+0x08]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 004C2B01 mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x004C2B0A);  // 004C2B05 call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 004C2B0A mov ecx, [esp+0x14]
    c.eax = 0u;  // 004C2B0E xor eax, eax
    c.esi = 0u;  // 004C2B10 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 004C2B14 setnle al
    if (c.eax == c.ebx) goto loc_004C2B61;  // 004C2B19 jz 0x004C2B61
    goto loc_004C2B20;  // 004C2B1B jmp 0x004C2B20
loc_004C2B20:
    if (c.esi < c.ecx) {  // 004C2B22 jnb 0x004C2B2D
        c.eax = R32(c.esp + 0xCu);  // 004C2B24 mov eax, [esp+0x0C]
        c.eax = c.eax + c.esi * 4;  // 004C2B28 lea eax, [eax+esi*4]
        goto loc_004C2B45;  // 004C2B2B jmp 0x004C2B45
    }
    c.eax = c.esi + 0x1u;  // 004C2B2D lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 004C2B30 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 004C2B33 push ecx
    Push(c, c.eax);  // 004C2B34 push eax
    c.ecx = c.esp + 0x14u;  // 004C2B35 lea ecx, [esp+0x14]
    CallAt(c, 0x00015A90, 0x004C2B3E);  // 004C2B39 call 0x00015A90
    c.edx = R32(c.esp + 0xCu);  // 004C2B3E mov edx, [esp+0x0C]
    c.eax = c.edx + c.esi * 4;  // 004C2B42 lea eax, [edx+esi*4]
loc_004C2B45:
    c.eax = R32(c.eax);  // 004C2B45 mov eax, [eax]
    Push(c, c.eax);  // 004C2B47 push eax
    CallAt(c, R32(0x922540u), 0x004C2B4E);  // 004C2B48 call [0x00922540]
    c.ecx = R32(c.esp + 0x18u);  // 004C2B4E mov ecx, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 004C2B52 add esp, 0x04
    c.esi = c.esi + 1u;  // 004C2B55 inc esi
    c.eax = 0u;  // 004C2B56 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 004C2B5A setl al
    if (c.eax != c.ebx) goto loc_004C2B20;  // 004C2B5F jnz 0x004C2B20
loc_004C2B61:
    Push(c, 0x7FE370u);  // 004C2B61 push 0x7FE370
    c.ecx = c.esp + 0xCu;  // 004C2B66 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004C2B6F);  // 004C2B6A call 0x0011EB50
    Push(c, c.ebx);  // 004C2B6F push ebx
    c.ecx = c.esp + 0x10u;  // 004C2B70 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004C2B74 push ecx
    c.eax = 0xD786B4Cu;  // 004C2B75 mov eax, 0xD786B4C
    Push(c, c.eax);  // 004C2B7A push eax
    c.edx = c.esp + 0x14u;  // 004C2B7B lea edx, [esp+0x14]
    Push(c, c.edx);  // 004C2B7F push edx
    W8(c.esp + 0x30u, uint8_t(0x7u));  // 004C2B80 mov byte ptr [esp+0x30], 0x07
    CallAt(c, 0x0011F5D0, 0x004C2B8A);  // 004C2B85 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 004C2B8A add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 004C2B8D lea ecx, [esp+0x08]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 004C2B91 mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x004C2B9A);  // 004C2B95 call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 004C2B9A mov ecx, [esp+0x14]
    c.eax = 0u;  // 004C2B9E xor eax, eax
    c.esi = 0u;  // 004C2BA0 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 004C2BA4 setnle al
    if (c.eax == c.ebx) goto loc_004C2BF1;  // 004C2BA9 jz 0x004C2BF1
    goto loc_004C2BB0;  // 004C2BAB jmp 0x004C2BB0
loc_004C2BB0:
    if (c.esi < c.ecx) {  // 004C2BB2 jnb 0x004C2BBD
        c.eax = R32(c.esp + 0xCu);  // 004C2BB4 mov eax, [esp+0x0C]
        c.eax = c.eax + c.esi * 4;  // 004C2BB8 lea eax, [eax+esi*4]
        goto loc_004C2BD5;  // 004C2BBB jmp 0x004C2BD5
    }
    c.eax = c.esi + 0x1u;  // 004C2BBD lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 004C2BC0 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 004C2BC3 push ecx
    Push(c, c.eax);  // 004C2BC4 push eax
    c.ecx = c.esp + 0x14u;  // 004C2BC5 lea ecx, [esp+0x14]
    CallAt(c, 0x00015A90, 0x004C2BCE);  // 004C2BC9 call 0x00015A90
    c.edx = R32(c.esp + 0xCu);  // 004C2BCE mov edx, [esp+0x0C]
    c.eax = c.edx + c.esi * 4;  // 004C2BD2 lea eax, [edx+esi*4]
loc_004C2BD5:
    c.eax = R32(c.eax);  // 004C2BD5 mov eax, [eax]
    Push(c, c.eax);  // 004C2BD7 push eax
    CallAt(c, R32(0x922540u), 0x004C2BDE);  // 004C2BD8 call [0x00922540]
    c.ecx = R32(c.esp + 0x18u);  // 004C2BDE mov ecx, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 004C2BE2 add esp, 0x04
    c.esi = c.esi + 1u;  // 004C2BE5 inc esi
    c.eax = 0u;  // 004C2BE6 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 004C2BEA setl al
    if (c.eax != c.ebx) goto loc_004C2BB0;  // 004C2BEF jnz 0x004C2BB0
loc_004C2BF1:
    Push(c, 0x7FE35Cu);  // 004C2BF1 push 0x7FE35C
    c.ecx = c.esp + 0xCu;  // 004C2BF6 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004C2BFF);  // 004C2BFA call 0x0011EB50
    Push(c, c.ebx);  // 004C2BFF push ebx
    c.ecx = c.esp + 0x10u;  // 004C2C00 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004C2C04 push ecx
    c.eax = 0xD786B4Cu;  // 004C2C05 mov eax, 0xD786B4C
    Push(c, c.eax);  // 004C2C0A push eax
    c.edx = c.esp + 0x14u;  // 004C2C0B lea edx, [esp+0x14]
    Push(c, c.edx);  // 004C2C0F push edx
    W8(c.esp + 0x30u, uint8_t(0x8u));  // 004C2C10 mov byte ptr [esp+0x30], 0x08
    CallAt(c, 0x0011F5D0, 0x004C2C1A);  // 004C2C15 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 004C2C1A add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 004C2C1D lea ecx, [esp+0x08]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 004C2C21 mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x004C2C2A);  // 004C2C25 call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 004C2C2A mov ecx, [esp+0x14]
    c.eax = 0u;  // 004C2C2E xor eax, eax
    c.esi = 0u;  // 004C2C30 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 004C2C34 setnle al
    if (c.eax == c.ebx) goto loc_004C2C81;  // 004C2C39 jz 0x004C2C81
    goto loc_004C2C40;  // 004C2C3B jmp 0x004C2C40
loc_004C2C40:
    if (c.esi < c.ecx) {  // 004C2C42 jnb 0x004C2C4D
        c.eax = R32(c.esp + 0xCu);  // 004C2C44 mov eax, [esp+0x0C]
        c.eax = c.eax + c.esi * 4;  // 004C2C48 lea eax, [eax+esi*4]
        goto loc_004C2C65;  // 004C2C4B jmp 0x004C2C65
    }
    c.eax = c.esi + 0x1u;  // 004C2C4D lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 004C2C50 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 004C2C53 push ecx
    Push(c, c.eax);  // 004C2C54 push eax
    c.ecx = c.esp + 0x14u;  // 004C2C55 lea ecx, [esp+0x14]
    CallAt(c, 0x00015A90, 0x004C2C5E);  // 004C2C59 call 0x00015A90
    c.edx = R32(c.esp + 0xCu);  // 004C2C5E mov edx, [esp+0x0C]
    c.eax = c.edx + c.esi * 4;  // 004C2C62 lea eax, [edx+esi*4]
loc_004C2C65:
    c.eax = R32(c.eax);  // 004C2C65 mov eax, [eax]
    Push(c, c.eax);  // 004C2C67 push eax
    CallAt(c, R32(0x922540u), 0x004C2C6E);  // 004C2C68 call [0x00922540]
    c.ecx = R32(c.esp + 0x18u);  // 004C2C6E mov ecx, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 004C2C72 add esp, 0x04
    c.esi = c.esi + 1u;  // 004C2C75 inc esi
    c.eax = 0u;  // 004C2C76 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 004C2C7A setl al
    if (c.eax != c.ebx) goto loc_004C2C40;  // 004C2C7F jnz 0x004C2C40
loc_004C2C81:
    Push(c, 0x7FE348u);  // 004C2C81 push 0x7FE348
    c.ecx = c.esp + 0xCu;  // 004C2C86 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004C2C8F);  // 004C2C8A call 0x0011EB50
    Push(c, c.ebx);  // 004C2C8F push ebx
    c.ecx = c.esp + 0x10u;  // 004C2C90 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004C2C94 push ecx
    c.eax = 0xD786B4Cu;  // 004C2C95 mov eax, 0xD786B4C
    Push(c, c.eax);  // 004C2C9A push eax
    c.edx = c.esp + 0x14u;  // 004C2C9B lea edx, [esp+0x14]
    Push(c, c.edx);  // 004C2C9F push edx
    W8(c.esp + 0x30u, uint8_t(0x9u));  // 004C2CA0 mov byte ptr [esp+0x30], 0x09
    CallAt(c, 0x0011F5D0, 0x004C2CAA);  // 004C2CA5 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 004C2CAA add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 004C2CAD lea ecx, [esp+0x08]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 004C2CB1 mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x004C2CBA);  // 004C2CB5 call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 004C2CBA mov ecx, [esp+0x14]
    c.eax = 0u;  // 004C2CBE xor eax, eax
    c.esi = 0u;  // 004C2CC0 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 004C2CC4 setnle al
    if (c.eax == c.ebx) goto loc_004C2D11;  // 004C2CC9 jz 0x004C2D11
    goto loc_004C2CD0;  // 004C2CCB jmp 0x004C2CD0
loc_004C2CD0:
    if (c.esi < c.ecx) {  // 004C2CD2 jnb 0x004C2CDD
        c.eax = R32(c.esp + 0xCu);  // 004C2CD4 mov eax, [esp+0x0C]
        c.eax = c.eax + c.esi * 4;  // 004C2CD8 lea eax, [eax+esi*4]
        goto loc_004C2CF5;  // 004C2CDB jmp 0x004C2CF5
    }
    c.eax = c.esi + 0x1u;  // 004C2CDD lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 004C2CE0 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 004C2CE3 push ecx
    Push(c, c.eax);  // 004C2CE4 push eax
    c.ecx = c.esp + 0x14u;  // 004C2CE5 lea ecx, [esp+0x14]
    CallAt(c, 0x00015A90, 0x004C2CEE);  // 004C2CE9 call 0x00015A90
    c.edx = R32(c.esp + 0xCu);  // 004C2CEE mov edx, [esp+0x0C]
    c.eax = c.edx + c.esi * 4;  // 004C2CF2 lea eax, [edx+esi*4]
loc_004C2CF5:
    c.eax = R32(c.eax);  // 004C2CF5 mov eax, [eax]
    Push(c, c.eax);  // 004C2CF7 push eax
    CallAt(c, R32(0x922540u), 0x004C2CFE);  // 004C2CF8 call [0x00922540]
    c.ecx = R32(c.esp + 0x18u);  // 004C2CFE mov ecx, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 004C2D02 add esp, 0x04
    c.esi = c.esi + 1u;  // 004C2D05 inc esi
    c.eax = 0u;  // 004C2D06 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 004C2D0A setl al
    if (c.eax != c.ebx) goto loc_004C2CD0;  // 004C2D0F jnz 0x004C2CD0
loc_004C2D11:
    c.eax = R32(c.esp + 0xCu);  // 004C2D11 mov eax, [esp+0x0C]
    c.esi = Pop(c);  // 004C2D15 pop esi
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 004C2D18 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    c.ebx = Pop(c);  // 004C2D20 pop ebx
    if (ua != ub) {  // 004C2D21 jz 0x004C2D2C
        Push(c, c.eax);  // 004C2D23 push eax
        CallAt(c, 0x002F5E10, 0x004C2D29);  // 004C2D24 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004C2D29 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x10u);  // 004C2D2C mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 004C2D30 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 004C2D37 add esp, 0x1C
    return Ret(c);  // 004C2D3A ret
}

// BroLvl_tunisia_DeleteGroups_Event3Cleanup (004C2A8D): a piece of BroLvl_tunisia_HandleEarlyEventGroups (+0x2AD); the groups from event3_cleanuptarget on deleted; the texts event3_cleanuptarget, event4_justincase1, event4_justincase2, event5_justincase; calls DynArray_Resize, ScriptString_FromText, Scr_GetArgStrings, ScriptString_Release, Scr_Free; the script interface's 0x922540; a loop
void BroLvl_tunisia_DeleteGroups_Event3Cleanup(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = c.ecx;  // 004C2A8D lea ecx, [ecx]
loc_004C2A90:
    if (c.esi < c.ecx) {  // 004C2A92 jnb 0x004C2A9D
        c.eax = R32(c.esp + 0xCu);  // 004C2A94 mov eax, [esp+0x0C]
        c.eax = c.eax + c.esi * 4;  // 004C2A98 lea eax, [eax+esi*4]
        goto loc_004C2AB5;  // 004C2A9B jmp 0x004C2AB5
    }
    c.eax = c.esi + 0x1u;  // 004C2A9D lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 004C2AA0 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 004C2AA3 push ecx
    Push(c, c.eax);  // 004C2AA4 push eax
    c.ecx = c.esp + 0x14u;  // 004C2AA5 lea ecx, [esp+0x14]
    CallAt(c, 0x00015A90, 0x004C2AAE);  // 004C2AA9 call 0x00015A90
    c.edx = R32(c.esp + 0xCu);  // 004C2AAE mov edx, [esp+0x0C]
    c.eax = c.edx + c.esi * 4;  // 004C2AB2 lea eax, [edx+esi*4]
loc_004C2AB5:
    c.eax = R32(c.eax);  // 004C2AB5 mov eax, [eax]
    Push(c, c.eax);  // 004C2AB7 push eax
    CallAt(c, R32(0x922540u), 0x004C2ABE);  // 004C2AB8 call [0x00922540]
    c.ecx = R32(c.esp + 0x18u);  // 004C2ABE mov ecx, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 004C2AC2 add esp, 0x04
    c.esi = c.esi + 1u;  // 004C2AC5 inc esi
    c.eax = 0u;  // 004C2AC6 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 004C2ACA setl al
    if (c.eax != c.ebx) goto loc_004C2A90;  // 004C2ACF jnz 0x004C2A90
    Push(c, 0x7FE384u);  // 004C2AD1 push 0x7FE384
    c.ecx = c.esp + 0xCu;  // 004C2AD6 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004C2ADF);  // 004C2ADA call 0x0011EB50
    Push(c, c.ebx);  // 004C2ADF push ebx
    c.ecx = c.esp + 0x10u;  // 004C2AE0 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004C2AE4 push ecx
    c.eax = 0xD786B4Cu;  // 004C2AE5 mov eax, 0xD786B4C
    Push(c, c.eax);  // 004C2AEA push eax
    c.edx = c.esp + 0x14u;  // 004C2AEB lea edx, [esp+0x14]
    Push(c, c.edx);  // 004C2AEF push edx
    W8(c.esp + 0x30u, uint8_t(0x6u));  // 004C2AF0 mov byte ptr [esp+0x30], 0x06
    CallAt(c, 0x0011F5D0, 0x004C2AFA);  // 004C2AF5 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 004C2AFA add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 004C2AFD lea ecx, [esp+0x08]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 004C2B01 mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x004C2B0A);  // 004C2B05 call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 004C2B0A mov ecx, [esp+0x14]
    c.eax = 0u;  // 004C2B0E xor eax, eax
    c.esi = 0u;  // 004C2B10 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 004C2B14 setnle al
    if (c.eax == c.ebx) goto loc_004C2B61;  // 004C2B19 jz 0x004C2B61
    goto loc_004C2B20;  // 004C2B1B jmp 0x004C2B20
loc_004C2B20:
    if (c.esi < c.ecx) {  // 004C2B22 jnb 0x004C2B2D
        c.eax = R32(c.esp + 0xCu);  // 004C2B24 mov eax, [esp+0x0C]
        c.eax = c.eax + c.esi * 4;  // 004C2B28 lea eax, [eax+esi*4]
        goto loc_004C2B45;  // 004C2B2B jmp 0x004C2B45
    }
    c.eax = c.esi + 0x1u;  // 004C2B2D lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 004C2B30 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 004C2B33 push ecx
    Push(c, c.eax);  // 004C2B34 push eax
    c.ecx = c.esp + 0x14u;  // 004C2B35 lea ecx, [esp+0x14]
    CallAt(c, 0x00015A90, 0x004C2B3E);  // 004C2B39 call 0x00015A90
    c.edx = R32(c.esp + 0xCu);  // 004C2B3E mov edx, [esp+0x0C]
    c.eax = c.edx + c.esi * 4;  // 004C2B42 lea eax, [edx+esi*4]
loc_004C2B45:
    c.eax = R32(c.eax);  // 004C2B45 mov eax, [eax]
    Push(c, c.eax);  // 004C2B47 push eax
    CallAt(c, R32(0x922540u), 0x004C2B4E);  // 004C2B48 call [0x00922540]
    c.ecx = R32(c.esp + 0x18u);  // 004C2B4E mov ecx, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 004C2B52 add esp, 0x04
    c.esi = c.esi + 1u;  // 004C2B55 inc esi
    c.eax = 0u;  // 004C2B56 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 004C2B5A setl al
    if (c.eax != c.ebx) goto loc_004C2B20;  // 004C2B5F jnz 0x004C2B20
loc_004C2B61:
    Push(c, 0x7FE370u);  // 004C2B61 push 0x7FE370
    c.ecx = c.esp + 0xCu;  // 004C2B66 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004C2B6F);  // 004C2B6A call 0x0011EB50
    Push(c, c.ebx);  // 004C2B6F push ebx
    c.ecx = c.esp + 0x10u;  // 004C2B70 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004C2B74 push ecx
    c.eax = 0xD786B4Cu;  // 004C2B75 mov eax, 0xD786B4C
    Push(c, c.eax);  // 004C2B7A push eax
    c.edx = c.esp + 0x14u;  // 004C2B7B lea edx, [esp+0x14]
    Push(c, c.edx);  // 004C2B7F push edx
    W8(c.esp + 0x30u, uint8_t(0x7u));  // 004C2B80 mov byte ptr [esp+0x30], 0x07
    CallAt(c, 0x0011F5D0, 0x004C2B8A);  // 004C2B85 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 004C2B8A add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 004C2B8D lea ecx, [esp+0x08]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 004C2B91 mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x004C2B9A);  // 004C2B95 call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 004C2B9A mov ecx, [esp+0x14]
    c.eax = 0u;  // 004C2B9E xor eax, eax
    c.esi = 0u;  // 004C2BA0 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 004C2BA4 setnle al
    if (c.eax == c.ebx) goto loc_004C2BF1;  // 004C2BA9 jz 0x004C2BF1
    goto loc_004C2BB0;  // 004C2BAB jmp 0x004C2BB0
loc_004C2BB0:
    if (c.esi < c.ecx) {  // 004C2BB2 jnb 0x004C2BBD
        c.eax = R32(c.esp + 0xCu);  // 004C2BB4 mov eax, [esp+0x0C]
        c.eax = c.eax + c.esi * 4;  // 004C2BB8 lea eax, [eax+esi*4]
        goto loc_004C2BD5;  // 004C2BBB jmp 0x004C2BD5
    }
    c.eax = c.esi + 0x1u;  // 004C2BBD lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 004C2BC0 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 004C2BC3 push ecx
    Push(c, c.eax);  // 004C2BC4 push eax
    c.ecx = c.esp + 0x14u;  // 004C2BC5 lea ecx, [esp+0x14]
    CallAt(c, 0x00015A90, 0x004C2BCE);  // 004C2BC9 call 0x00015A90
    c.edx = R32(c.esp + 0xCu);  // 004C2BCE mov edx, [esp+0x0C]
    c.eax = c.edx + c.esi * 4;  // 004C2BD2 lea eax, [edx+esi*4]
loc_004C2BD5:
    c.eax = R32(c.eax);  // 004C2BD5 mov eax, [eax]
    Push(c, c.eax);  // 004C2BD7 push eax
    CallAt(c, R32(0x922540u), 0x004C2BDE);  // 004C2BD8 call [0x00922540]
    c.ecx = R32(c.esp + 0x18u);  // 004C2BDE mov ecx, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 004C2BE2 add esp, 0x04
    c.esi = c.esi + 1u;  // 004C2BE5 inc esi
    c.eax = 0u;  // 004C2BE6 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 004C2BEA setl al
    if (c.eax != c.ebx) goto loc_004C2BB0;  // 004C2BEF jnz 0x004C2BB0
loc_004C2BF1:
    Push(c, 0x7FE35Cu);  // 004C2BF1 push 0x7FE35C
    c.ecx = c.esp + 0xCu;  // 004C2BF6 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004C2BFF);  // 004C2BFA call 0x0011EB50
    Push(c, c.ebx);  // 004C2BFF push ebx
    c.ecx = c.esp + 0x10u;  // 004C2C00 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004C2C04 push ecx
    c.eax = 0xD786B4Cu;  // 004C2C05 mov eax, 0xD786B4C
    Push(c, c.eax);  // 004C2C0A push eax
    c.edx = c.esp + 0x14u;  // 004C2C0B lea edx, [esp+0x14]
    Push(c, c.edx);  // 004C2C0F push edx
    W8(c.esp + 0x30u, uint8_t(0x8u));  // 004C2C10 mov byte ptr [esp+0x30], 0x08
    CallAt(c, 0x0011F5D0, 0x004C2C1A);  // 004C2C15 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 004C2C1A add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 004C2C1D lea ecx, [esp+0x08]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 004C2C21 mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x004C2C2A);  // 004C2C25 call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 004C2C2A mov ecx, [esp+0x14]
    c.eax = 0u;  // 004C2C2E xor eax, eax
    c.esi = 0u;  // 004C2C30 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 004C2C34 setnle al
    if (c.eax == c.ebx) goto loc_004C2C81;  // 004C2C39 jz 0x004C2C81
    goto loc_004C2C40;  // 004C2C3B jmp 0x004C2C40
loc_004C2C40:
    if (c.esi < c.ecx) {  // 004C2C42 jnb 0x004C2C4D
        c.eax = R32(c.esp + 0xCu);  // 004C2C44 mov eax, [esp+0x0C]
        c.eax = c.eax + c.esi * 4;  // 004C2C48 lea eax, [eax+esi*4]
        goto loc_004C2C65;  // 004C2C4B jmp 0x004C2C65
    }
    c.eax = c.esi + 0x1u;  // 004C2C4D lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 004C2C50 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 004C2C53 push ecx
    Push(c, c.eax);  // 004C2C54 push eax
    c.ecx = c.esp + 0x14u;  // 004C2C55 lea ecx, [esp+0x14]
    CallAt(c, 0x00015A90, 0x004C2C5E);  // 004C2C59 call 0x00015A90
    c.edx = R32(c.esp + 0xCu);  // 004C2C5E mov edx, [esp+0x0C]
    c.eax = c.edx + c.esi * 4;  // 004C2C62 lea eax, [edx+esi*4]
loc_004C2C65:
    c.eax = R32(c.eax);  // 004C2C65 mov eax, [eax]
    Push(c, c.eax);  // 004C2C67 push eax
    CallAt(c, R32(0x922540u), 0x004C2C6E);  // 004C2C68 call [0x00922540]
    c.ecx = R32(c.esp + 0x18u);  // 004C2C6E mov ecx, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 004C2C72 add esp, 0x04
    c.esi = c.esi + 1u;  // 004C2C75 inc esi
    c.eax = 0u;  // 004C2C76 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 004C2C7A setl al
    if (c.eax != c.ebx) goto loc_004C2C40;  // 004C2C7F jnz 0x004C2C40
loc_004C2C81:
    Push(c, 0x7FE348u);  // 004C2C81 push 0x7FE348
    c.ecx = c.esp + 0xCu;  // 004C2C86 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004C2C8F);  // 004C2C8A call 0x0011EB50
    Push(c, c.ebx);  // 004C2C8F push ebx
    c.ecx = c.esp + 0x10u;  // 004C2C90 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004C2C94 push ecx
    c.eax = 0xD786B4Cu;  // 004C2C95 mov eax, 0xD786B4C
    Push(c, c.eax);  // 004C2C9A push eax
    c.edx = c.esp + 0x14u;  // 004C2C9B lea edx, [esp+0x14]
    Push(c, c.edx);  // 004C2C9F push edx
    W8(c.esp + 0x30u, uint8_t(0x9u));  // 004C2CA0 mov byte ptr [esp+0x30], 0x09
    CallAt(c, 0x0011F5D0, 0x004C2CAA);  // 004C2CA5 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 004C2CAA add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 004C2CAD lea ecx, [esp+0x08]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 004C2CB1 mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x004C2CBA);  // 004C2CB5 call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 004C2CBA mov ecx, [esp+0x14]
    c.eax = 0u;  // 004C2CBE xor eax, eax
    c.esi = 0u;  // 004C2CC0 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 004C2CC4 setnle al
    if (c.eax == c.ebx) goto loc_004C2D11;  // 004C2CC9 jz 0x004C2D11
    goto loc_004C2CD0;  // 004C2CCB jmp 0x004C2CD0
loc_004C2CD0:
    if (c.esi < c.ecx) {  // 004C2CD2 jnb 0x004C2CDD
        c.eax = R32(c.esp + 0xCu);  // 004C2CD4 mov eax, [esp+0x0C]
        c.eax = c.eax + c.esi * 4;  // 004C2CD8 lea eax, [eax+esi*4]
        goto loc_004C2CF5;  // 004C2CDB jmp 0x004C2CF5
    }
    c.eax = c.esi + 0x1u;  // 004C2CDD lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 004C2CE0 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 004C2CE3 push ecx
    Push(c, c.eax);  // 004C2CE4 push eax
    c.ecx = c.esp + 0x14u;  // 004C2CE5 lea ecx, [esp+0x14]
    CallAt(c, 0x00015A90, 0x004C2CEE);  // 004C2CE9 call 0x00015A90
    c.edx = R32(c.esp + 0xCu);  // 004C2CEE mov edx, [esp+0x0C]
    c.eax = c.edx + c.esi * 4;  // 004C2CF2 lea eax, [edx+esi*4]
loc_004C2CF5:
    c.eax = R32(c.eax);  // 004C2CF5 mov eax, [eax]
    Push(c, c.eax);  // 004C2CF7 push eax
    CallAt(c, R32(0x922540u), 0x004C2CFE);  // 004C2CF8 call [0x00922540]
    c.ecx = R32(c.esp + 0x18u);  // 004C2CFE mov ecx, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 004C2D02 add esp, 0x04
    c.esi = c.esi + 1u;  // 004C2D05 inc esi
    c.eax = 0u;  // 004C2D06 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 004C2D0A setl al
    if (c.eax != c.ebx) goto loc_004C2CD0;  // 004C2D0F jnz 0x004C2CD0
loc_004C2D11:
    c.eax = R32(c.esp + 0xCu);  // 004C2D11 mov eax, [esp+0x0C]
    c.esi = Pop(c);  // 004C2D15 pop esi
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 004C2D18 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    c.ebx = Pop(c);  // 004C2D20 pop ebx
    if (ua != ub) {  // 004C2D21 jz 0x004C2D2C
        Push(c, c.eax);  // 004C2D23 push eax
        CallAt(c, 0x002F5E10, 0x004C2D29);  // 004C2D24 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004C2D29 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x10u);  // 004C2D2C mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 004C2D30 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 004C2D37 add esp, 0x1C
    return Ret(c);  // 004C2D3A ret
}

// BroLvl_tunisia_DeleteGroups_Event4JustInCase1 (004C2B1D): a piece of BroLvl_tunisia_HandleEarlyEventGroups (+0x33D); the groups from event4_justincase1 on deleted; the texts event4_justincase1, event4_justincase2, event5_justincase; calls DynArray_Resize, ScriptString_FromText, Scr_GetArgStrings, ScriptString_Release, Scr_Free; the script interface's 0x922540; a loop
void BroLvl_tunisia_DeleteGroups_Event4JustInCase1(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = c.ecx;  // 004C2B1D lea ecx, [ecx]
loc_004C2B20:
    if (c.esi < c.ecx) {  // 004C2B22 jnb 0x004C2B2D
        c.eax = R32(c.esp + 0xCu);  // 004C2B24 mov eax, [esp+0x0C]
        c.eax = c.eax + c.esi * 4;  // 004C2B28 lea eax, [eax+esi*4]
        goto loc_004C2B45;  // 004C2B2B jmp 0x004C2B45
    }
    c.eax = c.esi + 0x1u;  // 004C2B2D lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 004C2B30 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 004C2B33 push ecx
    Push(c, c.eax);  // 004C2B34 push eax
    c.ecx = c.esp + 0x14u;  // 004C2B35 lea ecx, [esp+0x14]
    CallAt(c, 0x00015A90, 0x004C2B3E);  // 004C2B39 call 0x00015A90
    c.edx = R32(c.esp + 0xCu);  // 004C2B3E mov edx, [esp+0x0C]
    c.eax = c.edx + c.esi * 4;  // 004C2B42 lea eax, [edx+esi*4]
loc_004C2B45:
    c.eax = R32(c.eax);  // 004C2B45 mov eax, [eax]
    Push(c, c.eax);  // 004C2B47 push eax
    CallAt(c, R32(0x922540u), 0x004C2B4E);  // 004C2B48 call [0x00922540]
    c.ecx = R32(c.esp + 0x18u);  // 004C2B4E mov ecx, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 004C2B52 add esp, 0x04
    c.esi = c.esi + 1u;  // 004C2B55 inc esi
    c.eax = 0u;  // 004C2B56 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 004C2B5A setl al
    if (c.eax != c.ebx) goto loc_004C2B20;  // 004C2B5F jnz 0x004C2B20
    Push(c, 0x7FE370u);  // 004C2B61 push 0x7FE370
    c.ecx = c.esp + 0xCu;  // 004C2B66 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004C2B6F);  // 004C2B6A call 0x0011EB50
    Push(c, c.ebx);  // 004C2B6F push ebx
    c.ecx = c.esp + 0x10u;  // 004C2B70 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004C2B74 push ecx
    c.eax = 0xD786B4Cu;  // 004C2B75 mov eax, 0xD786B4C
    Push(c, c.eax);  // 004C2B7A push eax
    c.edx = c.esp + 0x14u;  // 004C2B7B lea edx, [esp+0x14]
    Push(c, c.edx);  // 004C2B7F push edx
    W8(c.esp + 0x30u, uint8_t(0x7u));  // 004C2B80 mov byte ptr [esp+0x30], 0x07
    CallAt(c, 0x0011F5D0, 0x004C2B8A);  // 004C2B85 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 004C2B8A add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 004C2B8D lea ecx, [esp+0x08]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 004C2B91 mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x004C2B9A);  // 004C2B95 call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 004C2B9A mov ecx, [esp+0x14]
    c.eax = 0u;  // 004C2B9E xor eax, eax
    c.esi = 0u;  // 004C2BA0 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 004C2BA4 setnle al
    if (c.eax == c.ebx) goto loc_004C2BF1;  // 004C2BA9 jz 0x004C2BF1
    goto loc_004C2BB0;  // 004C2BAB jmp 0x004C2BB0
loc_004C2BB0:
    if (c.esi < c.ecx) {  // 004C2BB2 jnb 0x004C2BBD
        c.eax = R32(c.esp + 0xCu);  // 004C2BB4 mov eax, [esp+0x0C]
        c.eax = c.eax + c.esi * 4;  // 004C2BB8 lea eax, [eax+esi*4]
        goto loc_004C2BD5;  // 004C2BBB jmp 0x004C2BD5
    }
    c.eax = c.esi + 0x1u;  // 004C2BBD lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 004C2BC0 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 004C2BC3 push ecx
    Push(c, c.eax);  // 004C2BC4 push eax
    c.ecx = c.esp + 0x14u;  // 004C2BC5 lea ecx, [esp+0x14]
    CallAt(c, 0x00015A90, 0x004C2BCE);  // 004C2BC9 call 0x00015A90
    c.edx = R32(c.esp + 0xCu);  // 004C2BCE mov edx, [esp+0x0C]
    c.eax = c.edx + c.esi * 4;  // 004C2BD2 lea eax, [edx+esi*4]
loc_004C2BD5:
    c.eax = R32(c.eax);  // 004C2BD5 mov eax, [eax]
    Push(c, c.eax);  // 004C2BD7 push eax
    CallAt(c, R32(0x922540u), 0x004C2BDE);  // 004C2BD8 call [0x00922540]
    c.ecx = R32(c.esp + 0x18u);  // 004C2BDE mov ecx, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 004C2BE2 add esp, 0x04
    c.esi = c.esi + 1u;  // 004C2BE5 inc esi
    c.eax = 0u;  // 004C2BE6 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 004C2BEA setl al
    if (c.eax != c.ebx) goto loc_004C2BB0;  // 004C2BEF jnz 0x004C2BB0
loc_004C2BF1:
    Push(c, 0x7FE35Cu);  // 004C2BF1 push 0x7FE35C
    c.ecx = c.esp + 0xCu;  // 004C2BF6 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004C2BFF);  // 004C2BFA call 0x0011EB50
    Push(c, c.ebx);  // 004C2BFF push ebx
    c.ecx = c.esp + 0x10u;  // 004C2C00 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004C2C04 push ecx
    c.eax = 0xD786B4Cu;  // 004C2C05 mov eax, 0xD786B4C
    Push(c, c.eax);  // 004C2C0A push eax
    c.edx = c.esp + 0x14u;  // 004C2C0B lea edx, [esp+0x14]
    Push(c, c.edx);  // 004C2C0F push edx
    W8(c.esp + 0x30u, uint8_t(0x8u));  // 004C2C10 mov byte ptr [esp+0x30], 0x08
    CallAt(c, 0x0011F5D0, 0x004C2C1A);  // 004C2C15 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 004C2C1A add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 004C2C1D lea ecx, [esp+0x08]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 004C2C21 mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x004C2C2A);  // 004C2C25 call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 004C2C2A mov ecx, [esp+0x14]
    c.eax = 0u;  // 004C2C2E xor eax, eax
    c.esi = 0u;  // 004C2C30 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 004C2C34 setnle al
    if (c.eax == c.ebx) goto loc_004C2C81;  // 004C2C39 jz 0x004C2C81
    goto loc_004C2C40;  // 004C2C3B jmp 0x004C2C40
loc_004C2C40:
    if (c.esi < c.ecx) {  // 004C2C42 jnb 0x004C2C4D
        c.eax = R32(c.esp + 0xCu);  // 004C2C44 mov eax, [esp+0x0C]
        c.eax = c.eax + c.esi * 4;  // 004C2C48 lea eax, [eax+esi*4]
        goto loc_004C2C65;  // 004C2C4B jmp 0x004C2C65
    }
    c.eax = c.esi + 0x1u;  // 004C2C4D lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 004C2C50 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 004C2C53 push ecx
    Push(c, c.eax);  // 004C2C54 push eax
    c.ecx = c.esp + 0x14u;  // 004C2C55 lea ecx, [esp+0x14]
    CallAt(c, 0x00015A90, 0x004C2C5E);  // 004C2C59 call 0x00015A90
    c.edx = R32(c.esp + 0xCu);  // 004C2C5E mov edx, [esp+0x0C]
    c.eax = c.edx + c.esi * 4;  // 004C2C62 lea eax, [edx+esi*4]
loc_004C2C65:
    c.eax = R32(c.eax);  // 004C2C65 mov eax, [eax]
    Push(c, c.eax);  // 004C2C67 push eax
    CallAt(c, R32(0x922540u), 0x004C2C6E);  // 004C2C68 call [0x00922540]
    c.ecx = R32(c.esp + 0x18u);  // 004C2C6E mov ecx, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 004C2C72 add esp, 0x04
    c.esi = c.esi + 1u;  // 004C2C75 inc esi
    c.eax = 0u;  // 004C2C76 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 004C2C7A setl al
    if (c.eax != c.ebx) goto loc_004C2C40;  // 004C2C7F jnz 0x004C2C40
loc_004C2C81:
    Push(c, 0x7FE348u);  // 004C2C81 push 0x7FE348
    c.ecx = c.esp + 0xCu;  // 004C2C86 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004C2C8F);  // 004C2C8A call 0x0011EB50
    Push(c, c.ebx);  // 004C2C8F push ebx
    c.ecx = c.esp + 0x10u;  // 004C2C90 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004C2C94 push ecx
    c.eax = 0xD786B4Cu;  // 004C2C95 mov eax, 0xD786B4C
    Push(c, c.eax);  // 004C2C9A push eax
    c.edx = c.esp + 0x14u;  // 004C2C9B lea edx, [esp+0x14]
    Push(c, c.edx);  // 004C2C9F push edx
    W8(c.esp + 0x30u, uint8_t(0x9u));  // 004C2CA0 mov byte ptr [esp+0x30], 0x09
    CallAt(c, 0x0011F5D0, 0x004C2CAA);  // 004C2CA5 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 004C2CAA add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 004C2CAD lea ecx, [esp+0x08]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 004C2CB1 mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x004C2CBA);  // 004C2CB5 call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 004C2CBA mov ecx, [esp+0x14]
    c.eax = 0u;  // 004C2CBE xor eax, eax
    c.esi = 0u;  // 004C2CC0 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 004C2CC4 setnle al
    if (c.eax == c.ebx) goto loc_004C2D11;  // 004C2CC9 jz 0x004C2D11
    goto loc_004C2CD0;  // 004C2CCB jmp 0x004C2CD0
loc_004C2CD0:
    if (c.esi < c.ecx) {  // 004C2CD2 jnb 0x004C2CDD
        c.eax = R32(c.esp + 0xCu);  // 004C2CD4 mov eax, [esp+0x0C]
        c.eax = c.eax + c.esi * 4;  // 004C2CD8 lea eax, [eax+esi*4]
        goto loc_004C2CF5;  // 004C2CDB jmp 0x004C2CF5
    }
    c.eax = c.esi + 0x1u;  // 004C2CDD lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 004C2CE0 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 004C2CE3 push ecx
    Push(c, c.eax);  // 004C2CE4 push eax
    c.ecx = c.esp + 0x14u;  // 004C2CE5 lea ecx, [esp+0x14]
    CallAt(c, 0x00015A90, 0x004C2CEE);  // 004C2CE9 call 0x00015A90
    c.edx = R32(c.esp + 0xCu);  // 004C2CEE mov edx, [esp+0x0C]
    c.eax = c.edx + c.esi * 4;  // 004C2CF2 lea eax, [edx+esi*4]
loc_004C2CF5:
    c.eax = R32(c.eax);  // 004C2CF5 mov eax, [eax]
    Push(c, c.eax);  // 004C2CF7 push eax
    CallAt(c, R32(0x922540u), 0x004C2CFE);  // 004C2CF8 call [0x00922540]
    c.ecx = R32(c.esp + 0x18u);  // 004C2CFE mov ecx, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 004C2D02 add esp, 0x04
    c.esi = c.esi + 1u;  // 004C2D05 inc esi
    c.eax = 0u;  // 004C2D06 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 004C2D0A setl al
    if (c.eax != c.ebx) goto loc_004C2CD0;  // 004C2D0F jnz 0x004C2CD0
loc_004C2D11:
    c.eax = R32(c.esp + 0xCu);  // 004C2D11 mov eax, [esp+0x0C]
    c.esi = Pop(c);  // 004C2D15 pop esi
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 004C2D18 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    c.ebx = Pop(c);  // 004C2D20 pop ebx
    if (ua != ub) {  // 004C2D21 jz 0x004C2D2C
        Push(c, c.eax);  // 004C2D23 push eax
        CallAt(c, 0x002F5E10, 0x004C2D29);  // 004C2D24 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004C2D29 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x10u);  // 004C2D2C mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 004C2D30 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 004C2D37 add esp, 0x1C
    return Ret(c);  // 004C2D3A ret
}

// BroLvl_tunisia_DeleteGroups_Event4JustInCase2 (004C2BAD): a piece of BroLvl_tunisia_HandleEarlyEventGroups (+0x3CD); the groups from event4_justincase2 on deleted; the texts event4_justincase2, event5_justincase; calls DynArray_Resize, ScriptString_FromText, Scr_GetArgStrings, ScriptString_Release, Scr_Free; the script interface's 0x922540; a loop
void BroLvl_tunisia_DeleteGroups_Event4JustInCase2(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = c.ecx;  // 004C2BAD lea ecx, [ecx]
loc_004C2BB0:
    if (c.esi < c.ecx) {  // 004C2BB2 jnb 0x004C2BBD
        c.eax = R32(c.esp + 0xCu);  // 004C2BB4 mov eax, [esp+0x0C]
        c.eax = c.eax + c.esi * 4;  // 004C2BB8 lea eax, [eax+esi*4]
        goto loc_004C2BD5;  // 004C2BBB jmp 0x004C2BD5
    }
    c.eax = c.esi + 0x1u;  // 004C2BBD lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 004C2BC0 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 004C2BC3 push ecx
    Push(c, c.eax);  // 004C2BC4 push eax
    c.ecx = c.esp + 0x14u;  // 004C2BC5 lea ecx, [esp+0x14]
    CallAt(c, 0x00015A90, 0x004C2BCE);  // 004C2BC9 call 0x00015A90
    c.edx = R32(c.esp + 0xCu);  // 004C2BCE mov edx, [esp+0x0C]
    c.eax = c.edx + c.esi * 4;  // 004C2BD2 lea eax, [edx+esi*4]
loc_004C2BD5:
    c.eax = R32(c.eax);  // 004C2BD5 mov eax, [eax]
    Push(c, c.eax);  // 004C2BD7 push eax
    CallAt(c, R32(0x922540u), 0x004C2BDE);  // 004C2BD8 call [0x00922540]
    c.ecx = R32(c.esp + 0x18u);  // 004C2BDE mov ecx, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 004C2BE2 add esp, 0x04
    c.esi = c.esi + 1u;  // 004C2BE5 inc esi
    c.eax = 0u;  // 004C2BE6 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 004C2BEA setl al
    if (c.eax != c.ebx) goto loc_004C2BB0;  // 004C2BEF jnz 0x004C2BB0
    Push(c, 0x7FE35Cu);  // 004C2BF1 push 0x7FE35C
    c.ecx = c.esp + 0xCu;  // 004C2BF6 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004C2BFF);  // 004C2BFA call 0x0011EB50
    Push(c, c.ebx);  // 004C2BFF push ebx
    c.ecx = c.esp + 0x10u;  // 004C2C00 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004C2C04 push ecx
    c.eax = 0xD786B4Cu;  // 004C2C05 mov eax, 0xD786B4C
    Push(c, c.eax);  // 004C2C0A push eax
    c.edx = c.esp + 0x14u;  // 004C2C0B lea edx, [esp+0x14]
    Push(c, c.edx);  // 004C2C0F push edx
    W8(c.esp + 0x30u, uint8_t(0x8u));  // 004C2C10 mov byte ptr [esp+0x30], 0x08
    CallAt(c, 0x0011F5D0, 0x004C2C1A);  // 004C2C15 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 004C2C1A add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 004C2C1D lea ecx, [esp+0x08]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 004C2C21 mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x004C2C2A);  // 004C2C25 call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 004C2C2A mov ecx, [esp+0x14]
    c.eax = 0u;  // 004C2C2E xor eax, eax
    c.esi = 0u;  // 004C2C30 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 004C2C34 setnle al
    if (c.eax == c.ebx) goto loc_004C2C81;  // 004C2C39 jz 0x004C2C81
    goto loc_004C2C40;  // 004C2C3B jmp 0x004C2C40
loc_004C2C40:
    if (c.esi < c.ecx) {  // 004C2C42 jnb 0x004C2C4D
        c.eax = R32(c.esp + 0xCu);  // 004C2C44 mov eax, [esp+0x0C]
        c.eax = c.eax + c.esi * 4;  // 004C2C48 lea eax, [eax+esi*4]
        goto loc_004C2C65;  // 004C2C4B jmp 0x004C2C65
    }
    c.eax = c.esi + 0x1u;  // 004C2C4D lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 004C2C50 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 004C2C53 push ecx
    Push(c, c.eax);  // 004C2C54 push eax
    c.ecx = c.esp + 0x14u;  // 004C2C55 lea ecx, [esp+0x14]
    CallAt(c, 0x00015A90, 0x004C2C5E);  // 004C2C59 call 0x00015A90
    c.edx = R32(c.esp + 0xCu);  // 004C2C5E mov edx, [esp+0x0C]
    c.eax = c.edx + c.esi * 4;  // 004C2C62 lea eax, [edx+esi*4]
loc_004C2C65:
    c.eax = R32(c.eax);  // 004C2C65 mov eax, [eax]
    Push(c, c.eax);  // 004C2C67 push eax
    CallAt(c, R32(0x922540u), 0x004C2C6E);  // 004C2C68 call [0x00922540]
    c.ecx = R32(c.esp + 0x18u);  // 004C2C6E mov ecx, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 004C2C72 add esp, 0x04
    c.esi = c.esi + 1u;  // 004C2C75 inc esi
    c.eax = 0u;  // 004C2C76 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 004C2C7A setl al
    if (c.eax != c.ebx) goto loc_004C2C40;  // 004C2C7F jnz 0x004C2C40
loc_004C2C81:
    Push(c, 0x7FE348u);  // 004C2C81 push 0x7FE348
    c.ecx = c.esp + 0xCu;  // 004C2C86 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004C2C8F);  // 004C2C8A call 0x0011EB50
    Push(c, c.ebx);  // 004C2C8F push ebx
    c.ecx = c.esp + 0x10u;  // 004C2C90 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004C2C94 push ecx
    c.eax = 0xD786B4Cu;  // 004C2C95 mov eax, 0xD786B4C
    Push(c, c.eax);  // 004C2C9A push eax
    c.edx = c.esp + 0x14u;  // 004C2C9B lea edx, [esp+0x14]
    Push(c, c.edx);  // 004C2C9F push edx
    W8(c.esp + 0x30u, uint8_t(0x9u));  // 004C2CA0 mov byte ptr [esp+0x30], 0x09
    CallAt(c, 0x0011F5D0, 0x004C2CAA);  // 004C2CA5 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 004C2CAA add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 004C2CAD lea ecx, [esp+0x08]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 004C2CB1 mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x004C2CBA);  // 004C2CB5 call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 004C2CBA mov ecx, [esp+0x14]
    c.eax = 0u;  // 004C2CBE xor eax, eax
    c.esi = 0u;  // 004C2CC0 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 004C2CC4 setnle al
    if (c.eax == c.ebx) goto loc_004C2D11;  // 004C2CC9 jz 0x004C2D11
    goto loc_004C2CD0;  // 004C2CCB jmp 0x004C2CD0
loc_004C2CD0:
    if (c.esi < c.ecx) {  // 004C2CD2 jnb 0x004C2CDD
        c.eax = R32(c.esp + 0xCu);  // 004C2CD4 mov eax, [esp+0x0C]
        c.eax = c.eax + c.esi * 4;  // 004C2CD8 lea eax, [eax+esi*4]
        goto loc_004C2CF5;  // 004C2CDB jmp 0x004C2CF5
    }
    c.eax = c.esi + 0x1u;  // 004C2CDD lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 004C2CE0 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 004C2CE3 push ecx
    Push(c, c.eax);  // 004C2CE4 push eax
    c.ecx = c.esp + 0x14u;  // 004C2CE5 lea ecx, [esp+0x14]
    CallAt(c, 0x00015A90, 0x004C2CEE);  // 004C2CE9 call 0x00015A90
    c.edx = R32(c.esp + 0xCu);  // 004C2CEE mov edx, [esp+0x0C]
    c.eax = c.edx + c.esi * 4;  // 004C2CF2 lea eax, [edx+esi*4]
loc_004C2CF5:
    c.eax = R32(c.eax);  // 004C2CF5 mov eax, [eax]
    Push(c, c.eax);  // 004C2CF7 push eax
    CallAt(c, R32(0x922540u), 0x004C2CFE);  // 004C2CF8 call [0x00922540]
    c.ecx = R32(c.esp + 0x18u);  // 004C2CFE mov ecx, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 004C2D02 add esp, 0x04
    c.esi = c.esi + 1u;  // 004C2D05 inc esi
    c.eax = 0u;  // 004C2D06 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 004C2D0A setl al
    if (c.eax != c.ebx) goto loc_004C2CD0;  // 004C2D0F jnz 0x004C2CD0
loc_004C2D11:
    c.eax = R32(c.esp + 0xCu);  // 004C2D11 mov eax, [esp+0x0C]
    c.esi = Pop(c);  // 004C2D15 pop esi
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 004C2D18 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    c.ebx = Pop(c);  // 004C2D20 pop ebx
    if (ua != ub) {  // 004C2D21 jz 0x004C2D2C
        Push(c, c.eax);  // 004C2D23 push eax
        CallAt(c, 0x002F5E10, 0x004C2D29);  // 004C2D24 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004C2D29 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x10u);  // 004C2D2C mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 004C2D30 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 004C2D37 add esp, 0x1C
    return Ret(c);  // 004C2D3A ret
}

// BroLvl_tunisia_DeleteGroups_Event5JustInCase (004C2C3D): a piece of BroLvl_tunisia_HandleEarlyEventGroups (+0x45D); the event5_justincase group deleted; the texts event5_justincase; calls DynArray_Resize, ScriptString_FromText, Scr_GetArgStrings, ScriptString_Release, Scr_Free; the script interface's 0x922540; a loop
void BroLvl_tunisia_DeleteGroups_Event5JustInCase(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = c.ecx;  // 004C2C3D lea ecx, [ecx]
loc_004C2C40:
    if (c.esi < c.ecx) {  // 004C2C42 jnb 0x004C2C4D
        c.eax = R32(c.esp + 0xCu);  // 004C2C44 mov eax, [esp+0x0C]
        c.eax = c.eax + c.esi * 4;  // 004C2C48 lea eax, [eax+esi*4]
        goto loc_004C2C65;  // 004C2C4B jmp 0x004C2C65
    }
    c.eax = c.esi + 0x1u;  // 004C2C4D lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 004C2C50 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 004C2C53 push ecx
    Push(c, c.eax);  // 004C2C54 push eax
    c.ecx = c.esp + 0x14u;  // 004C2C55 lea ecx, [esp+0x14]
    CallAt(c, 0x00015A90, 0x004C2C5E);  // 004C2C59 call 0x00015A90
    c.edx = R32(c.esp + 0xCu);  // 004C2C5E mov edx, [esp+0x0C]
    c.eax = c.edx + c.esi * 4;  // 004C2C62 lea eax, [edx+esi*4]
loc_004C2C65:
    c.eax = R32(c.eax);  // 004C2C65 mov eax, [eax]
    Push(c, c.eax);  // 004C2C67 push eax
    CallAt(c, R32(0x922540u), 0x004C2C6E);  // 004C2C68 call [0x00922540]
    c.ecx = R32(c.esp + 0x18u);  // 004C2C6E mov ecx, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 004C2C72 add esp, 0x04
    c.esi = c.esi + 1u;  // 004C2C75 inc esi
    c.eax = 0u;  // 004C2C76 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 004C2C7A setl al
    if (c.eax != c.ebx) goto loc_004C2C40;  // 004C2C7F jnz 0x004C2C40
    Push(c, 0x7FE348u);  // 004C2C81 push 0x7FE348
    c.ecx = c.esp + 0xCu;  // 004C2C86 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004C2C8F);  // 004C2C8A call 0x0011EB50
    Push(c, c.ebx);  // 004C2C8F push ebx
    c.ecx = c.esp + 0x10u;  // 004C2C90 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004C2C94 push ecx
    c.eax = 0xD786B4Cu;  // 004C2C95 mov eax, 0xD786B4C
    Push(c, c.eax);  // 004C2C9A push eax
    c.edx = c.esp + 0x14u;  // 004C2C9B lea edx, [esp+0x14]
    Push(c, c.edx);  // 004C2C9F push edx
    W8(c.esp + 0x30u, uint8_t(0x9u));  // 004C2CA0 mov byte ptr [esp+0x30], 0x09
    CallAt(c, 0x0011F5D0, 0x004C2CAA);  // 004C2CA5 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 004C2CAA add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 004C2CAD lea ecx, [esp+0x08]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 004C2CB1 mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x004C2CBA);  // 004C2CB5 call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 004C2CBA mov ecx, [esp+0x14]
    c.eax = 0u;  // 004C2CBE xor eax, eax
    c.esi = 0u;  // 004C2CC0 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 004C2CC4 setnle al
    if (c.eax == c.ebx) goto loc_004C2D11;  // 004C2CC9 jz 0x004C2D11
    goto loc_004C2CD0;  // 004C2CCB jmp 0x004C2CD0
loc_004C2CD0:
    if (c.esi < c.ecx) {  // 004C2CD2 jnb 0x004C2CDD
        c.eax = R32(c.esp + 0xCu);  // 004C2CD4 mov eax, [esp+0x0C]
        c.eax = c.eax + c.esi * 4;  // 004C2CD8 lea eax, [eax+esi*4]
        goto loc_004C2CF5;  // 004C2CDB jmp 0x004C2CF5
    }
    c.eax = c.esi + 0x1u;  // 004C2CDD lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 004C2CE0 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 004C2CE3 push ecx
    Push(c, c.eax);  // 004C2CE4 push eax
    c.ecx = c.esp + 0x14u;  // 004C2CE5 lea ecx, [esp+0x14]
    CallAt(c, 0x00015A90, 0x004C2CEE);  // 004C2CE9 call 0x00015A90
    c.edx = R32(c.esp + 0xCu);  // 004C2CEE mov edx, [esp+0x0C]
    c.eax = c.edx + c.esi * 4;  // 004C2CF2 lea eax, [edx+esi*4]
loc_004C2CF5:
    c.eax = R32(c.eax);  // 004C2CF5 mov eax, [eax]
    Push(c, c.eax);  // 004C2CF7 push eax
    CallAt(c, R32(0x922540u), 0x004C2CFE);  // 004C2CF8 call [0x00922540]
    c.ecx = R32(c.esp + 0x18u);  // 004C2CFE mov ecx, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 004C2D02 add esp, 0x04
    c.esi = c.esi + 1u;  // 004C2D05 inc esi
    c.eax = 0u;  // 004C2D06 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 004C2D0A setl al
    if (c.eax != c.ebx) goto loc_004C2CD0;  // 004C2D0F jnz 0x004C2CD0
loc_004C2D11:
    c.eax = R32(c.esp + 0xCu);  // 004C2D11 mov eax, [esp+0x0C]
    c.esi = Pop(c);  // 004C2D15 pop esi
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 004C2D18 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    c.ebx = Pop(c);  // 004C2D20 pop ebx
    if (ua != ub) {  // 004C2D21 jz 0x004C2D2C
        Push(c, c.eax);  // 004C2D23 push eax
        CallAt(c, 0x002F5E10, 0x004C2D29);  // 004C2D24 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004C2D29 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x10u);  // 004C2D2C mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 004C2D30 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 004C2D37 add esp, 0x1C
    return Ret(c);  // 004C2D3A ret
}

// BroLvl_tunisia_DeleteGroups_Last (004C2CCD): a piece of BroLvl_tunisia_HandleEarlyEventGroups (+0x4ED); the last group deleted and the array freed; calls DynArray_Resize, Scr_Free; the script interface's 0x922540; a loop
void BroLvl_tunisia_DeleteGroups_Last(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = c.ecx;  // 004C2CCD lea ecx, [ecx]
loc_004C2CD0:
    if (c.esi < c.ecx) {  // 004C2CD2 jnb 0x004C2CDD
        c.eax = R32(c.esp + 0xCu);  // 004C2CD4 mov eax, [esp+0x0C]
        c.eax = c.eax + c.esi * 4;  // 004C2CD8 lea eax, [eax+esi*4]
        goto loc_004C2CF5;  // 004C2CDB jmp 0x004C2CF5
    }
    c.eax = c.esi + 0x1u;  // 004C2CDD lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 004C2CE0 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 004C2CE3 push ecx
    Push(c, c.eax);  // 004C2CE4 push eax
    c.ecx = c.esp + 0x14u;  // 004C2CE5 lea ecx, [esp+0x14]
    CallAt(c, 0x00015A90, 0x004C2CEE);  // 004C2CE9 call 0x00015A90
    c.edx = R32(c.esp + 0xCu);  // 004C2CEE mov edx, [esp+0x0C]
    c.eax = c.edx + c.esi * 4;  // 004C2CF2 lea eax, [edx+esi*4]
loc_004C2CF5:
    c.eax = R32(c.eax);  // 004C2CF5 mov eax, [eax]
    Push(c, c.eax);  // 004C2CF7 push eax
    CallAt(c, R32(0x922540u), 0x004C2CFE);  // 004C2CF8 call [0x00922540]
    c.ecx = R32(c.esp + 0x18u);  // 004C2CFE mov ecx, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 004C2D02 add esp, 0x04
    c.esi = c.esi + 1u;  // 004C2D05 inc esi
    c.eax = 0u;  // 004C2D06 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 004C2D0A setl al
    if (c.eax != c.ebx) goto loc_004C2CD0;  // 004C2D0F jnz 0x004C2CD0
    c.eax = R32(c.esp + 0xCu);  // 004C2D11 mov eax, [esp+0x0C]
    c.esi = Pop(c);  // 004C2D15 pop esi
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 004C2D18 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    c.ebx = Pop(c);  // 004C2D20 pop ebx
    if (ua != ub) {  // 004C2D21 jz 0x004C2D2C
        Push(c, c.eax);  // 004C2D23 push eax
        CallAt(c, 0x002F5E10, 0x004C2D29);  // 004C2D24 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004C2D29 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x10u);  // 004C2D2C mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 004C2D30 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 004C2D37 add esp, 0x1C
    return Ret(c);  // 004C2D3A ret
}

// BroLvl_tunisia_Event3TankWaitThread (004C3220): a piece of FUN_004c2d40 (+0x4E0); 0x9224A4, then the event 3 tank wait (BroLvl_tunisia_Event3TankWait) and a thread import; calls Scr_AddThreadImport, BroLvl_tunisia_Event3TankWait; the script interface's 0x9224A4; no return of its own (runs on or jumps on)
void BroLvl_tunisia_Event3TankWaitThread(X86Context& c) {
    c.eax = R32(0x921D6Cu);  // 004C3220 mov eax, [0x00921D6C]
    c.ecx = R32(c.eax + 0x8B8u);  // 004C3225 mov ecx, [eax+0x8B8]
    Push(c, 0x0u);  // 004C322B push 0x00
    Push(c, c.ecx);  // 004C322D push ecx
    CallAt(c, R32(0x9224A4u), 0x004C3234);  // 004C322E call [0x009224A4]
    c.eax = R32(0x921D6Cu);  // 004C3234 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004C3239 add esp, 0x08
    if (c.eax != 0) {  // 004C323E jz 0x004C3245
        c.eax = c.eax + 0x4u;  // 004C3240 add eax, 0x04
        goto loc_004C3247;  // 004C3243 jmp 0x004C3247
    }
    c.eax = 0u;  // 004C3245 xor eax, eax
loc_004C3247:
    c.edx = R32(c.eax);  // 004C3247 mov edx, [eax]
    Push(c, c.ecx);  // 004C3249 push ecx
    c.ecx = c.esp;  // 004C324A mov ecx, esp
    Push(c, 0x4C1970u);  // 004C324C push 0x4C1970
    Push(c, 0x0u);  // 004C3251 push 0x00
    Push(c, 0x0u);  // 004C3253 push 0x00
    Push(c, 0x0u);  // 004C3255 push 0x00
    Push(c, 0x0u);  // 004C3257 push 0x00
    W32(c.ecx, c.edx);  // 004C3259 mov [ecx], edx
    CallAt(c, 0x0011A910, 0x004C3260);  // 004C325B call 0x0011A910
    c.esp = c.esp + 0x18u;  // 004C3260 add esp, 0x18
    return Jump(c, 0x004BC0C0);  // 004C3263 jmp 0x004BC0C0
}

// Bro_tunisia2__event6_NotifyAboutReinforcements (004C3970): the texts event6_NoticeReinforcementsTrigger, tunisia2::event6_NotifyAboutReinforcements; calls ScriptString_FromText, ScriptString_Release, Scr_HashName, DynArray_Resize; the script interface's 0x9221C4, 0x922214, 0x922540, 0x9221C0, 0x9221A4; an SEH frame
void Bro_tunisia2__event6_NotifyAboutReinforcements(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 004C3970 push 0xFFFFFFFF
    Push(c, 0x3443B5u);  // 004C3972 push 0x3443B5
    c.eax = R32(c.fs_base);  // 004C3977 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004C397D push eax
    W32(c.fs_base, c.esp);  // 004C397E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 004C3985 sub esp, 0x08
    Push(c, c.esi);  // 004C3988 push esi
    Push(c, 0x7FE63Cu);  // 004C3989 push 0x7FE63C
    c.ecx = c.esp + 0x8u;  // 004C398E lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x004C3997);  // 004C3992 call 0x0011EB50
    Push(c, 0x1u);  // 004C3997 push 0x01
    Push(c, 0x0u);  // 004C3999 push 0x00
    Push(c, 0x0u);  // 004C399B push 0x00
    c.eax = c.esp + 0x10u;  // 004C399D lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 004C39A1 push 0xD786B4C
    Push(c, c.eax);  // 004C39A6 push eax
    W32(c.esp + 0x28u, 0x0u);  // 004C39A7 mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x9221C4u), 0x004C39B5);  // 004C39AF call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004C39B5 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 004C39B8 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 004C39BC mov esi, eax
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 004C39BE mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004C39CB);  // 004C39C6 call 0x0011D640
    Push(c, c.esi);  // 004C39CB push esi
    CallAt(c, R32(0x922214u), 0x004C39D2);  // 004C39CC call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004C39D2 add esp, 0x04
    if (c.eax != 0) {  // 004C39D7 jz 0x004C39E3
        Push(c, c.esi);  // 004C39D9 push esi
        CallAt(c, R32(0x922540u), 0x004C39E0);  // 004C39DA call [0x00922540]
        c.esp = c.esp + 0x4u;  // 004C39E0 add esp, 0x04
    }
    c.ecx = c.esp + 0x4u;  // 004C39E3 lea ecx, [esp+0x04]
    Push(c, 0x7FE610u);  // 004C39E7 push 0x7FE610
    Push(c, c.ecx);  // 004C39EC push ecx
    CallAt(c, 0x0011D890, 0x004C39F2);  // 004C39ED call 0x0011D890
    c.eax = R32(c.eax);  // 004C39F2 mov eax, [eax]
    c.edx = R32(0x921D6Cu);  // 004C39F4 mov edx, [0x00921D6C]
    Push(c, c.eax);  // 004C39FA push eax
    c.eax = R32(c.edx + 0x6ECu);  // 004C39FB mov eax, [edx+0x6EC]
    Push(c, 0xCE270885u);  // 004C3A01 push 0xCE270885
    Push(c, c.eax);  // 004C3A06 push eax
    CallAt(c, R32(0x9221C0u), 0x004C3A0D);  // 004C3A07 call [0x009221C0]
    c.esi = R32(0x921D6Cu);  // 004C3A0D mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004C3A13 mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004C3A19 add esi, 0x90C
    c.esp = c.esp + 0x14u;  // 004C3A1F add esp, 0x14
    if (int32_t(c.eax) == 0) {  // 004C3A24 jnbe 0x004C3A31
        Push(c, 0x4u);  // 004C3A26 push 0x04
        Push(c, 0x1u);  // 004C3A28 push 0x01
        c.ecx = c.esi;  // 004C3A2A mov ecx, esi
        CallAt(c, 0x00015A90, 0x004C3A31);  // 004C3A2C call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004C3A31 mov esi, [esi]
    c.ecx = c.esp + 0x4u;  // 004C3A33 lea ecx, [esp+0x04]
    Push(c, 0x7FE610u);  // 004C3A37 push 0x7FE610
    Push(c, c.ecx);  // 004C3A3C push ecx
    CallAt(c, 0x0011D890, 0x004C3A42);  // 004C3A3D call 0x0011D890
    c.eax = R32(c.eax);  // 004C3A42 mov eax, [eax]
    c.edx = R32(c.esi);  // 004C3A44 mov edx, [esi]
    Push(c, c.eax);  // 004C3A46 push eax
    Push(c, 0xCE270885u);  // 004C3A47 push 0xCE270885
    Push(c, c.edx);  // 004C3A4C push edx
    CallAt(c, R32(0x9221C0u), 0x004C3A53);  // 004C3A4D call [0x009221C0]
    c.esi = R32(0x921D6Cu);  // 004C3A53 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004C3A59 mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004C3A5F add esi, 0x90C
    c.esp = c.esp + 0x14u;  // 004C3A65 add esp, 0x14
    if (c.eax <= 0x1u) {  // 004C3A6B jnbe 0x004C3A78
        Push(c, 0x5u);  // 004C3A6D push 0x05
        Push(c, 0x2u);  // 004C3A6F push 0x02
        c.ecx = c.esi;  // 004C3A71 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004C3A78);  // 004C3A73 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004C3A78 mov esi, [esi]
    c.eax = c.esp + 0x4u;  // 004C3A7A lea eax, [esp+0x04]
    Push(c, 0x7FE610u);  // 004C3A7E push 0x7FE610
    Push(c, c.eax);  // 004C3A83 push eax
    c.esi = c.esi + 0x4u;  // 004C3A84 add esi, 0x04
    CallAt(c, 0x0011D890, 0x004C3A8C);  // 004C3A87 call 0x0011D890
    c.eax = R32(c.eax);  // 004C3A8C mov eax, [eax]
    c.ecx = R32(c.esi);  // 004C3A8E mov ecx, [esi]
    Push(c, c.eax);  // 004C3A90 push eax
    Push(c, 0xCE270885u);  // 004C3A91 push 0xCE270885
    Push(c, c.ecx);  // 004C3A96 push ecx
    CallAt(c, R32(0x9221C0u), 0x004C3A9D);  // 004C3A97 call [0x009221C0]
    c.esi = R32(0x921D6Cu);  // 004C3A9D mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004C3AA3 mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004C3AA9 add esi, 0x90C
    c.esp = c.esp + 0x14u;  // 004C3AAF add esp, 0x14
    if (c.eax <= 0x2u) {  // 004C3AB5 jnbe 0x004C3AC2
        Push(c, 0x6u);  // 004C3AB7 push 0x06
        Push(c, 0x3u);  // 004C3AB9 push 0x03
        c.ecx = c.esi;  // 004C3ABB mov ecx, esi
        CallAt(c, 0x00015A90, 0x004C3AC2);  // 004C3ABD call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004C3AC2 mov esi, [esi]
    c.edx = c.esp + 0x8u;  // 004C3AC4 lea edx, [esp+0x08]
    Push(c, 0x7FE610u);  // 004C3AC8 push 0x7FE610
    Push(c, c.edx);  // 004C3ACD push edx
    c.esi = c.esi + 0x8u;  // 004C3ACE add esi, 0x08
    CallAt(c, 0x0011D890, 0x004C3AD6);  // 004C3AD1 call 0x0011D890
    c.eax = R32(c.eax);  // 004C3AD6 mov eax, [eax]
    Push(c, c.eax);  // 004C3AD8 push eax
    c.eax = R32(c.esi);  // 004C3AD9 mov eax, [esi]
    Push(c, 0xCE270885u);  // 004C3ADB push 0xCE270885
    Push(c, c.eax);  // 004C3AE0 push eax
    CallAt(c, R32(0x9221C0u), 0x004C3AE7);  // 004C3AE1 call [0x009221C0]
    c.eax = R32(0x921D6Cu);  // 004C3AE7 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x14u;  // 004C3AEC add esp, 0x14
    ua = c.eax;
    c.esi = Pop(c);  // 004C3AF1 pop esi
    if (ua != 0) {  // 004C3AF2 jz 0x004C3AF9
        c.eax = c.eax + 0x4u;  // 004C3AF4 add eax, 0x04
        goto loc_004C3AFB;  // 004C3AF7 jmp 0x004C3AFB
    }
    c.eax = 0u;  // 004C3AF9 xor eax, eax
loc_004C3AFB:
    c.ecx = R32(c.eax);  // 004C3AFB mov ecx, [eax]
    Push(c, 0x7D50F385u);  // 004C3AFD push 0x7D50F385
    Push(c, c.ecx);  // 004C3B02 push ecx
    CallAt(c, R32(0x9221A4u), 0x004C3B09);  // 004C3B03 call [0x009221A4]
    c.ecx = R32(c.esp + 0x10u);  // 004C3B09 mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 004C3B0D mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 004C3B14 add esp, 0x1C
    return Ret(c);  // 004C3B17 ret
}

// BroLvl_tunisia_GuyThink (004C5310): ends on "death"; the guy's gun put in hand (BroScr_PutGunInHand), his node by targetname and its radius (BroScr_GetNodeRadius) set; the texts death, targetname; calls Scr_EndOnString, BroScr_PutGunInHand, ScrField_0032BC4B_TUNISIA, ScrIface_Jump9E8, ScriptKeyTable_GetString, ScriptString_Assign, ScrHandle_GetString2B48, ScriptString_Release, ScriptString_FromText, BroScr_IsValidHandle, BroScr_GetNodeRadius, ScrObj_SetHandle_DF4, Scr_StartThread_ent_str_f_f_TUNISIA, ScrVec_Call22B20; the script interface's 0x92250C, 0x922214, 0x922210, 0x922C8C, 0x922D14, 0x922E0C, 0x922B94, 0x9221CC, 0x922DF4, 0x922684; an SEH frame
void BroLvl_tunisia_GuyThink(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 004C5310 push 0xFFFFFFFF
    Push(c, 0x34464Bu);  // 004C5312 push 0x34464B
    c.eax = R32(c.fs_base);  // 004C5317 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004C531D push eax
    W32(c.fs_base, c.esp);  // 004C531E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 004C5325 sub esp, 0x1C
    Push(c, c.ebx);  // 004C5328 push ebx
    Push(c, c.esi);  // 004C5329 push esi
    c.esi = R32(c.esp + 0x34u);  // 004C532A mov esi, [esp+0x34]
    Push(c, c.edi);  // 004C532E push edi
    Push(c, 0x831F60u);  // 004C532F push 0x831F60
    Push(c, c.ecx);  // 004C5334 push ecx
    c.eax = c.esp;  // 004C5335 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004C5337 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 004C533B mov [eax], esi
    CallAt(c, 0x0011D930, 0x004C5342);  // 004C533D call 0x0011D930
    Push(c, c.esi);  // 004C5342 push esi
    CallAt(c, R32(0x92250Cu), 0x004C5349);  // 004C5343 call [0x0092250C]
    Push(c, c.esi);  // 004C5349 push esi
    CallAt(c, R32(0x922214u), 0x004C5350);  // 004C534A call [0x00922214]
    c.esp = c.esp + 0x10u;  // 004C5350 add esp, 0x10
    if (c.eax == 0) goto loc_004C5581;  // 004C5355 jz 0x004C5581
    Push(c, c.esi);  // 004C535B push esi
    CallAt(c, R32(0x922210u), 0x004C5362);  // 004C535C call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004C5362 add esp, 0x04
    if (c.eax == 0) goto loc_004C5581;  // 004C5367 jz 0x004C5581
    c.eax = 0x7151174u;  // 004C536D mov eax, 0x7151174
    Push(c, c.eax);  // 004C5372 push eax
    Push(c, c.ecx);  // 004C5373 push ecx
    c.eax = c.esp;  // 004C5374 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004C5376 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 004C537A mov [eax], esi
    CallAt(c, 0x001AD3F0, 0x004C5381);  // 004C537C call 0x001AD3F0
    Push(c, 0x495BBA00u);  // 004C5381 push 0x495BBA00
    Push(c, c.esi);  // 004C5386 push esi
    CallAt(c, R32(0x922C8Cu), 0x004C538D);  // 004C5387 call [0x00922C8C]
    Push(c, 0x0u);  // 004C538D push 0x00
    Push(c, c.esi);  // 004C538F push esi
    CallAt(c, R32(0x922D14u), 0x004C5396);  // 004C5390 call [0x00922D14]
    Push(c, 0x0u);  // 004C5396 push 0x00
    Push(c, c.esi);  // 004C5398 push esi
    CallAt(c, R32(0x922E0Cu), 0x004C539F);  // 004C5399 call [0x00922E0C]
    Push(c, 0x19u);  // 004C539F push 0x19
    Push(c, c.esi);  // 004C53A1 push esi
    CallAt(c, R32(0x922B94u), 0x004C53A8);  // 004C53A2 call [0x00922B94]
    c.esp = c.esp + 0x24u;  // 004C53A8 add esp, 0x24
    c.eax = c.esp;  // 004C53AB mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004C53AD mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 004C53B1 mov [eax], esi
    CallAt(c, 0x004BAE20, 0x004C53B8);  // 004C53B3 call 0x004BAE20
    c.ecx = R32(0x922E84u);  // 004C53B8 mov ecx, [0x00922E84]
    c.esp = c.esp + 0x4u;  // 004C53BE add esp, 0x04
    Push(c, 0x922E90u);  // 004C53C1 push 0x922E90
    Push(c, c.esi);  // 004C53C6 push esi
    W32(c.eax, c.ecx);  // 004C53C7 mov [eax], ecx
    CallAt(c, 0x0011DB20, 0x004C53CE);  // 004C53C9 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 004C53CE add esp, 0x04
    if (c.eax == 0) {  // 004C53D3 jnz 0x004C53DA
        c.eax = 0x922E94u;  // 004C53D5 mov eax, 0x922E94
    }
    Push(c, 0x1B231515u);  // 004C53DA push 0x1B231515
    c.ecx = c.eax;  // 004C53DF mov ecx, eax
    CallAt(c, 0x00458DA0, 0x004C53E6);  // 004C53E1 call 0x00458DA0
    c.ecx = c.eax;  // 004C53E6 mov ecx, eax
    CallAt(c, 0x0011D600, 0x004C53ED);  // 004C53E8 call 0x0011D600
    c.edx = c.esp + 0x10u;  // 004C53ED lea edx, [esp+0x10]
    Push(c, c.edx);  // 004C53F1 push edx
    c.ecx = c.esp + 0x3Cu;  // 004C53F2 lea ecx, [esp+0x3C]
    CallAt(c, 0x00119E50, 0x004C53FB);  // 004C53F6 call 0x00119E50
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x10u;  // 004C53FE lea ecx, [esp+0x10]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 004C5402 setnz bl
    CallAt(c, 0x0011D640, 0x004C540A);  // 004C5405 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_004C5559;  // 004C540C jz 0x004C5559
    Push(c, 0x82DDA8u);  // 004C5412 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 004C5417 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004C5420);  // 004C541B call 0x0011EB50
    c.eax = c.esp + 0x14u;  // 004C5420 lea eax, [esp+0x14]
    Push(c, c.eax);  // 004C5424 push eax
    c.ecx = c.esp + 0x3Cu;  // 004C5425 lea ecx, [esp+0x3C]
    W32(c.esp + 0x34u, 0x0u);  // 004C5429 mov dword ptr [esp+0x34], 0x00
    CallAt(c, 0x00119E50, 0x004C5436);  // 004C5431 call 0x00119E50
    Push(c, 0x0u);  // 004C5436 push 0x00
    Push(c, 0x0u);  // 004C5438 push 0x00
    c.ecx = c.esp + 0x18u;  // 004C543A lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 004C543E push ecx
    Push(c, c.eax);  // 004C543F push eax
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 004C5440 mov byte ptr [esp+0x40], 0x01
    CallAt(c, R32(0x9221CCu), 0x004C544B);  // 004C5445 call [0x009221CC]
    c.edi = c.eax;  // 004C544B mov edi, eax
    c.esp = c.esp + 0x10u;  // 004C544D add esp, 0x10
    if (c.edi == 0xFFFFFFFFu) {  // 004C5453 jnz 0x004C5457
        c.edi = 0u;  // 004C5455 xor edi, edi
    }
    c.ecx = c.esp + 0x14u;  // 004C5457 lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t(0x0u));  // 004C545B mov byte ptr [esp+0x30], 0x00
    CallAt(c, 0x0011D640, 0x004C5465);  // 004C5460 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 004C5465 lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 004C5469 mov dword ptr [esp+0x30], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004C5476);  // 004C5471 call 0x0011D640
    if (c.edi == 0) goto loc_004C5581;  // 004C5478 jz 0x004C5581
    if (c.edi == 0xFFFFFFFFu) goto loc_004C5581;  // 004C5481 jz 0x004C5581
    c.edx = c.esp + 0xFu;  // 004C5487 lea edx, [esp+0x0F]
    Push(c, c.edi);  // 004C548B push edi
    Push(c, c.edx);  // 004C548C push edx
    CallAt(c, 0x0018B200, 0x004C5492);  // 004C548D call 0x0018B200
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 004C5492 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 004C5494 add esp, 0x08
    if ((c.ecx & 0xFF) != 0) {  // 004C5499 jz 0x004C54B4
        c.eax = c.esp + 0x10u;  // 004C549B lea eax, [esp+0x10]
        Push(c, c.edi);  // 004C549F push edi
        Push(c, c.eax);  // 004C54A0 push eax
        CallAt(c, 0x0018B1E0, 0x004C54A6);  // 004C54A1 call 0x0018B1E0
        LoadSS(c, 0, R32(c.eax));  // 004C54A6 movss xmm0, dword ptr [eax]
        c.esp = c.esp + 0x8u;  // 004C54AA add esp, 0x08
        c.ecx = c.esp + 0x14u;  // 004C54AD lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004C54B1 push ecx
        goto loc_004C54C1;  // 004C54B2 jmp 0x004C54C1
    }
    LoadSS(c, 0, R32(0x83EBE8u));  // 004C54B4 movss xmm0, dword ptr [0x0083EBE8]
    c.edx = c.esp + 0x14u;  // 004C54BC lea edx, [esp+0x14]
    Push(c, c.edx);  // 004C54C0 push edx
loc_004C54C1:
    c.ecx = c.esp + 0x3Cu;  // 004C54C1 lea ecx, [esp+0x3C]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 004C54C5 movss [esp+0x18], xmm0
    CallAt(c, 0x0011A290, 0x004C54D0);  // 004C54CB call 0x0011A290
    Push(c, 0x82DDA8u);  // 004C54D0 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 004C54D5 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004C54DE);  // 004C54D9 call 0x0011EB50
    c.edi = c.eax;  // 004C54DE mov edi, eax
    c.eax = c.esp + 0x14u;  // 004C54E0 lea eax, [esp+0x14]
    c.ebx = 0x2u;  // 004C54E4 mov ebx, 0x02
    Push(c, c.eax);  // 004C54E9 push eax
    c.ecx = c.esp + 0x3Cu;  // 004C54EA lea ecx, [esp+0x3C]
    W32(c.esp + 0x34u, c.ebx);  // 004C54EE mov [esp+0x34], ebx
    CallAt(c, 0x00119E50, 0x004C54F7);  // 004C54F2 call 0x00119E50
    c.ecx = c.esp + 0x38u;  // 004C54F7 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 004C54FB push ecx
    Push(c, c.edi);  // 004C54FC push edi
    Push(c, c.eax);  // 004C54FD push eax
    Push(c, c.ecx);  // 004C54FE push ecx
    c.eax = c.esp;  // 004C54FF mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 004C5501 mov [esp+0x28], esp
    Push(c, 0x4BED20u);  // 004C5505 push 0x4BED20
    Push(c, 0x0u);  // 004C550A push 0x00
    Push(c, 0x0u);  // 004C550C push 0x00
    Push(c, 0x0u);  // 004C550E push 0x00
    Push(c, 0x0u);  // 004C5510 push 0x00
    W8(c.esp + 0x54u, uint8_t(0x3u));  // 004C5512 mov byte ptr [esp+0x54], 0x03
    W32(c.esp + 0x5Cu, 0x5u);  // 004C5517 mov dword ptr [esp+0x5C], 0x05
    W32(c.eax, c.esi);  // 004C551F mov [eax], esi
    CallAt(c, 0x004E9500, 0x004C5526);  // 004C5521 call 0x004E9500
    c.esp = c.esp + 0x24u;  // 004C5526 add esp, 0x24
    c.ecx = c.esp + 0x14u;  // 004C5529 lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 004C552D mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x004C5536);  // 004C5531 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 004C5536 lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 004C553A mov dword ptr [esp+0x30], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004C5547);  // 004C5542 call 0x0011D640
    c.ecx = R32(c.esp + 0x28u);  // 004C5547 mov ecx, [esp+0x28]
    W32(c.fs_base, c.ecx);  // 004C554B mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 004C5552 pop edi
    c.esi = Pop(c);  // 004C5553 pop esi
    c.ebx = Pop(c);  // 004C5554 pop ebx
    c.esp = c.esp + 0x28u;  // 004C5555 add esp, 0x28
    return Ret(c);  // 004C5558 ret
loc_004C5559:
    Push(c, 0x43800000u);  // 004C5559 push 0x43800000
    Push(c, c.esi);  // 004C555E push esi
    CallAt(c, R32(0x922DF4u), 0x004C5565);  // 004C555F call [0x00922DF4]
    c.esp = c.esp + 0x8u;  // 004C5565 add esp, 0x08
    c.edx = c.esp + 0x1Cu;  // 004C5568 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004C556C push edx
    c.ecx = c.esp + 0x3Cu;  // 004C556D lea ecx, [esp+0x3C]
    CallAt(c, 0x00119DA0, 0x004C5576);  // 004C5571 call 0x00119DA0
    Push(c, c.eax);  // 004C5576 push eax
    Push(c, c.esi);  // 004C5577 push esi
    CallAt(c, R32(0x922684u), 0x004C557E);  // 004C5578 call [0x00922684]
    c.esp = c.esp + 0x8u;  // 004C557E add esp, 0x08
loc_004C5581:
    c.ecx = R32(c.esp + 0x28u);  // 004C5581 mov ecx, [esp+0x28]
    c.edi = Pop(c);  // 004C5585 pop edi
    c.esi = Pop(c);  // 004C5586 pop esi
    W32(c.fs_base, c.ecx);  // 004C5587 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004C558E pop ebx
    c.esp = c.esp + 0x28u;  // 004C558F add esp, 0x28
    return Ret(c);  // 004C5592 ret
}

// BroLvl_tunisia_PathNodesTime (004C5F90): path nodes read (0x922AF0) and a time from their distances (0x922268); calls DynArray_ReserveIntNeg1_PROLOGUE; the script interface's 0x922AF0, 0x922268; a loop
void BroLvl_tunisia_PathNodesTime(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x44u;  // 004C5F90 sub esp, 0x44
    c.ecx = R32(0x921D6Cu);  // 004C5F93 mov ecx, [0x00921D6C]
    c.eax = R32(c.ecx + 0x944u);  // 004C5F99 mov eax, [ecx+0x944]
    ua = c.eax;
    W32(c.esp + 0x4u, 0xFFFFFFFFu);  // 004C5FA1 mov dword ptr [esp+0x04], 0xFFFFFFFF
    if (ua == 0) goto loc_004C60FB;  // 004C5FA9 jz 0x004C60FB
    c.eax = R32(c.ecx + 0x948u);  // 004C5FAF mov eax, [ecx+0x948]
    ua = c.eax;
    LoadSS(c, 0, R32(0x83EBE8u));  // 004C5FB7 movss xmm0, dword ptr [0x0083EBE8]
    W32(c.esp, c.xmm[0].u[0]);  // 004C5FBF movss [esp], xmm0
    if (int32_t(ua) <= 0) goto loc_004C60FB;  // 004C5FC4 jle 0x004C60FB
    Push(c, c.ebx);  // 004C5FCA push ebx
    Push(c, c.ebp);  // 004C5FCB push ebp
    Push(c, c.esi);  // 004C5FCC push esi
    Push(c, c.edi);  // 004C5FCD push edi
    c.ebx = 0u;  // 004C5FCE xor ebx, ebx
    c.edi = 0x1u;  // 004C5FD0 mov edi, 0x01
    goto loc_004C5FE0;  // 004C5FD5 jmp 0x004C5FE0
loc_004C5FE0:
    c.esi = c.ecx + 0x940u;  // 004C5FE0 lea esi, [ecx+0x940]
    c.ecx = R32(c.esi + 0x8u);  // 004C5FE6 mov ecx, [esi+0x08]
    c.eax = c.edi - 0x1u;  // 004C5FE9 lea eax, [edi-0x01]
    if (c.eax >= c.ecx) {  // 004C5FEE jb 0x004C5FFC
        c.eax = c.edi + 0x3u;  // 004C5FF0 lea eax, [edi+0x03]
        Push(c, c.eax);  // 004C5FF3 push eax
        Push(c, c.edi);  // 004C5FF4 push edi
        c.ecx = c.esi;  // 004C5FF5 mov ecx, esi
        CallAt(c, 0x0045C4A0, 0x004C5FFC);  // 004C5FF7 call 0x0045C4A0
    }
    c.eax = R32(c.esi);  // 004C5FFC mov eax, [esi]
    c.ecx = R32(c.eax + c.ebx * 1);  // 004C5FFE mov ecx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 004C6001 add eax, ebx
    Push(c, c.ecx);  // 004C6003 push ecx
    c.edx = c.esp + 0x40u;  // 004C6004 lea edx, [esp+0x40]
    Push(c, c.edx);  // 004C6008 push edx
    CallAt(c, R32(0x922AF0u), 0x004C600F);  // 004C6009 call [0x00922AF0]
    c.ecx = R32(c.eax);  // 004C600F mov ecx, [eax]
    W32(c.esp + 0x2Cu, c.ecx);  // 004C6011 mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x4u);  // 004C6015 mov edx, [eax+0x04]
    c.ecx = R32(c.esp + 0x68u);  // 004C6018 mov ecx, [esp+0x68]
    W32(c.esp + 0x30u, c.edx);  // 004C601C mov [esp+0x30], edx
    c.eax = R32(c.eax + 0x8u);  // 004C6020 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 004C6023 push ecx
    c.edx = c.esp + 0x54u;  // 004C6024 lea edx, [esp+0x54]
    Push(c, c.edx);  // 004C6028 push edx
    W32(c.esp + 0x3Cu, c.eax);  // 004C6029 mov [esp+0x3C], eax
    CallAt(c, R32(0x922AF0u), 0x004C6033);  // 004C602D call [0x00922AF0]
    c.ecx = R32(c.eax);  // 004C6033 mov ecx, [eax]
    W32(c.esp + 0x40u, c.ecx);  // 004C6035 mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x4u);  // 004C6039 mov edx, [eax+0x04]
    W32(c.esp + 0x44u, c.edx);  // 004C603C mov [esp+0x44], edx
    c.eax = R32(c.eax + 0x8u);  // 004C6040 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x34u;  // 004C6043 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 004C6047 push ecx
    c.edx = c.esp + 0x44u;  // 004C6048 lea edx, [esp+0x44]
    Push(c, c.edx);  // 004C604C push edx
    W32(c.esp + 0x50u, c.eax);  // 004C604D mov [esp+0x50], eax
    CallAt(c, R32(0x922268u), 0x004C6057);  // 004C6051 call [0x00922268]
    c.eax = R32(c.esp + 0x28u);  // 004C6057 mov eax, [esp+0x28]
    FstpF(c, c.esp + 0x30u);  // 004C605B fstp [esp+0x30]
    c.ebp = R32(c.esp + 0x30u);  // 004C605F mov ebp, [esp+0x30]
    W32(c.esp + 0x34u, c.eax);  // 004C6063 mov [esp+0x34], eax
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 004C6067 movss xmm0, dword ptr [esp+0x34]
    c.esp = c.esp + 0x18u;  // 004C606D add esp, 0x18
    W32(c.esp + 0x20u, c.ebp);  // 004C6070 mov [esp+0x20], ebp
    if (c.xmm[0].f[0] > F(c.esp + 0x20u)) {  // 004C6079 jbe 0x004C6082
        c.eax = 0x1u;  // 004C607B mov eax, 0x01
        goto loc_004C6084;  // 004C6080 jmp 0x004C6084
    }
    c.eax = 0u;  // 004C6082 xor eax, eax
loc_004C6084:
    c.ecx = R32(0x921D6Cu);  // 004C6084 mov ecx, [0x00921D6C]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004C608A cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 004C6095 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 004C6099 jnp 0x004C60CF
        c.edx = R32(c.ecx + 0x948u);  // 004C609B mov edx, [ecx+0x948]
        c.esi = c.ecx + 0x940u;  // 004C60A1 lea esi, [ecx+0x940]
        c.eax = c.edi - 0x1u;  // 004C60A7 lea eax, [edi-0x01]
        if (c.eax >= c.edx) {  // 004C60AC jb 0x004C60C0
            c.ecx = c.edi + 0x3u;  // 004C60AE lea ecx, [edi+0x03]
            Push(c, c.ecx);  // 004C60B1 push ecx
            Push(c, c.edi);  // 004C60B2 push edi
            c.ecx = c.esi;  // 004C60B3 mov ecx, esi
            CallAt(c, 0x0045C4A0, 0x004C60BA);  // 004C60B5 call 0x0045C4A0
            c.ecx = R32(0x921D6Cu);  // 004C60BA mov ecx, [0x00921D6C]
        }
        c.eax = R32(c.esi);  // 004C60C0 mov eax, [esi]
        c.edx = R32(c.eax + c.ebx * 1);  // 004C60C2 mov edx, [eax+ebx*1]
        c.eax = c.eax + c.ebx;  // 004C60C5 add eax, ebx
        W32(c.esp + 0x14u, c.edx);  // 004C60C7 mov [esp+0x14], edx
        W32(c.esp + 0x10u, c.ebp);  // 004C60CB mov [esp+0x10], ebp
    }
    c.edx = R32(c.ecx + 0x948u);  // 004C60CF mov edx, [ecx+0x948]
    c.edi = c.edi + 1u;  // 004C60D5 inc edi
    c.eax = c.edi - 0x1u;  // 004C60D6 lea eax, [edi-0x01]
    c.ebx = c.ebx + 0x4u;  // 004C60D9 add ebx, 0x04
    if (int32_t(c.eax) < int32_t(c.edx)) goto loc_004C5FE0;  // 004C60DE jl 0x004C5FE0
    c.ecx = R32(c.esp + 0x14u);  // 004C60E4 mov ecx, [esp+0x14]
    ua = c.ecx; ub = 0xFFFFFFFFu;
    c.edi = Pop(c);  // 004C60EB pop edi
    c.esi = Pop(c);  // 004C60EC pop esi
    c.ebp = Pop(c);  // 004C60ED pop ebp
    c.ebx = Pop(c);  // 004C60EE pop ebx
    if (ua == ub) goto loc_004C60FB;  // 004C60EF jz 0x004C60FB
    c.eax = R32(c.esp + 0x48u);  // 004C60F1 mov eax, [esp+0x48]
    W32(c.eax, c.ecx);  // 004C60F5 mov [eax], ecx
    c.esp = c.esp + 0x44u;  // 004C60F7 add esp, 0x44
    return Ret(c);  // 004C60FA ret
loc_004C60FB:
    c.eax = R32(c.esp + 0x48u);  // 004C60FB mov eax, [esp+0x48]
    W32(c.eax, 0xFFFFFFFFu);  // 004C60FF mov dword ptr [eax], 0xFFFFFFFF
    c.esp = c.esp + 0x44u;  // 004C6105 add esp, 0x44
    return Ret(c);  // 004C6108 ret
}

// BroLvl_tunisia_PathNodesTime_Loop (004C5FD7): a piece of FUN_004c5f90 (+0x47); the loop of BroLvl_tunisia_PathNodesTime; calls DynArray_ReserveIntNeg1_PROLOGUE; the script interface's 0x922AF0, 0x922268; a loop
void BroLvl_tunisia_PathNodesTime_Loop(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp;  // 004C5FD7 lea esp, [esp]
    c.edi = c.edi;  // 004C5FDE mov edi, edi
loc_004C5FE0:
    c.esi = c.ecx + 0x940u;  // 004C5FE0 lea esi, [ecx+0x940]
    c.ecx = R32(c.esi + 0x8u);  // 004C5FE6 mov ecx, [esi+0x08]
    c.eax = c.edi - 0x1u;  // 004C5FE9 lea eax, [edi-0x01]
    if (c.eax >= c.ecx) {  // 004C5FEE jb 0x004C5FFC
        c.eax = c.edi + 0x3u;  // 004C5FF0 lea eax, [edi+0x03]
        Push(c, c.eax);  // 004C5FF3 push eax
        Push(c, c.edi);  // 004C5FF4 push edi
        c.ecx = c.esi;  // 004C5FF5 mov ecx, esi
        CallAt(c, 0x0045C4A0, 0x004C5FFC);  // 004C5FF7 call 0x0045C4A0
    }
    c.eax = R32(c.esi);  // 004C5FFC mov eax, [esi]
    c.ecx = R32(c.eax + c.ebx * 1);  // 004C5FFE mov ecx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 004C6001 add eax, ebx
    Push(c, c.ecx);  // 004C6003 push ecx
    c.edx = c.esp + 0x40u;  // 004C6004 lea edx, [esp+0x40]
    Push(c, c.edx);  // 004C6008 push edx
    CallAt(c, R32(0x922AF0u), 0x004C600F);  // 004C6009 call [0x00922AF0]
    c.ecx = R32(c.eax);  // 004C600F mov ecx, [eax]
    W32(c.esp + 0x2Cu, c.ecx);  // 004C6011 mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x4u);  // 004C6015 mov edx, [eax+0x04]
    c.ecx = R32(c.esp + 0x68u);  // 004C6018 mov ecx, [esp+0x68]
    W32(c.esp + 0x30u, c.edx);  // 004C601C mov [esp+0x30], edx
    c.eax = R32(c.eax + 0x8u);  // 004C6020 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 004C6023 push ecx
    c.edx = c.esp + 0x54u;  // 004C6024 lea edx, [esp+0x54]
    Push(c, c.edx);  // 004C6028 push edx
    W32(c.esp + 0x3Cu, c.eax);  // 004C6029 mov [esp+0x3C], eax
    CallAt(c, R32(0x922AF0u), 0x004C6033);  // 004C602D call [0x00922AF0]
    c.ecx = R32(c.eax);  // 004C6033 mov ecx, [eax]
    W32(c.esp + 0x40u, c.ecx);  // 004C6035 mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x4u);  // 004C6039 mov edx, [eax+0x04]
    W32(c.esp + 0x44u, c.edx);  // 004C603C mov [esp+0x44], edx
    c.eax = R32(c.eax + 0x8u);  // 004C6040 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x34u;  // 004C6043 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 004C6047 push ecx
    c.edx = c.esp + 0x44u;  // 004C6048 lea edx, [esp+0x44]
    Push(c, c.edx);  // 004C604C push edx
    W32(c.esp + 0x50u, c.eax);  // 004C604D mov [esp+0x50], eax
    CallAt(c, R32(0x922268u), 0x004C6057);  // 004C6051 call [0x00922268]
    c.eax = R32(c.esp + 0x28u);  // 004C6057 mov eax, [esp+0x28]
    FstpF(c, c.esp + 0x30u);  // 004C605B fstp [esp+0x30]
    c.ebp = R32(c.esp + 0x30u);  // 004C605F mov ebp, [esp+0x30]
    W32(c.esp + 0x34u, c.eax);  // 004C6063 mov [esp+0x34], eax
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 004C6067 movss xmm0, dword ptr [esp+0x34]
    c.esp = c.esp + 0x18u;  // 004C606D add esp, 0x18
    W32(c.esp + 0x20u, c.ebp);  // 004C6070 mov [esp+0x20], ebp
    if (c.xmm[0].f[0] > F(c.esp + 0x20u)) {  // 004C6079 jbe 0x004C6082
        c.eax = 0x1u;  // 004C607B mov eax, 0x01
        goto loc_004C6084;  // 004C6080 jmp 0x004C6084
    }
    c.eax = 0u;  // 004C6082 xor eax, eax
loc_004C6084:
    c.ecx = R32(0x921D6Cu);  // 004C6084 mov ecx, [0x00921D6C]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004C608A cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 004C6095 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 004C6099 jnp 0x004C60CF
        c.edx = R32(c.ecx + 0x948u);  // 004C609B mov edx, [ecx+0x948]
        c.esi = c.ecx + 0x940u;  // 004C60A1 lea esi, [ecx+0x940]
        c.eax = c.edi - 0x1u;  // 004C60A7 lea eax, [edi-0x01]
        if (c.eax >= c.edx) {  // 004C60AC jb 0x004C60C0
            c.ecx = c.edi + 0x3u;  // 004C60AE lea ecx, [edi+0x03]
            Push(c, c.ecx);  // 004C60B1 push ecx
            Push(c, c.edi);  // 004C60B2 push edi
            c.ecx = c.esi;  // 004C60B3 mov ecx, esi
            CallAt(c, 0x0045C4A0, 0x004C60BA);  // 004C60B5 call 0x0045C4A0
            c.ecx = R32(0x921D6Cu);  // 004C60BA mov ecx, [0x00921D6C]
        }
        c.eax = R32(c.esi);  // 004C60C0 mov eax, [esi]
        c.edx = R32(c.eax + c.ebx * 1);  // 004C60C2 mov edx, [eax+ebx*1]
        c.eax = c.eax + c.ebx;  // 004C60C5 add eax, ebx
        W32(c.esp + 0x14u, c.edx);  // 004C60C7 mov [esp+0x14], edx
        W32(c.esp + 0x10u, c.ebp);  // 004C60CB mov [esp+0x10], ebp
    }
    c.edx = R32(c.ecx + 0x948u);  // 004C60CF mov edx, [ecx+0x948]
    c.edi = c.edi + 1u;  // 004C60D5 inc edi
    c.eax = c.edi - 0x1u;  // 004C60D6 lea eax, [edi-0x01]
    c.ebx = c.ebx + 0x4u;  // 004C60D9 add ebx, 0x04
    if (int32_t(c.eax) < int32_t(c.edx)) goto loc_004C5FE0;  // 004C60DE jl 0x004C5FE0
    c.ecx = R32(c.esp + 0x14u);  // 004C60E4 mov ecx, [esp+0x14]
    ua = c.ecx; ub = 0xFFFFFFFFu;
    c.edi = Pop(c);  // 004C60EB pop edi
    c.esi = Pop(c);  // 004C60EC pop esi
    c.ebp = Pop(c);  // 004C60ED pop ebp
    c.ebx = Pop(c);  // 004C60EE pop ebx
    if (ua != ub) {  // 004C60EF jz 0x004C60FB
        c.eax = R32(c.esp + 0x48u);  // 004C60F1 mov eax, [esp+0x48]
        W32(c.eax, c.ecx);  // 004C60F5 mov [eax], ecx
        c.esp = c.esp + 0x44u;  // 004C60F7 add esp, 0x44
        return Ret(c);  // 004C60FA ret
    }
    c.eax = R32(c.esp + 0x48u);  // 004C60FB mov eax, [esp+0x48]
    W32(c.eax, 0xFFFFFFFFu);  // 004C60FF mov dword ptr [eax], 0xFFFFFFFF
    c.esp = c.esp + 0x44u;  // 004C6105 add esp, 0x44
    return Ret(c);  // 004C6108 ret
}

// BroLvl_tunisia_FriendWait (004C6110): the friendwait entities read and each sent to its target node (FUN_004b7310); the texts friendwait; calls ScriptString_FromText, Scr_GetArgStrings, ScriptString_Release, DynArray_Resize, FUN_004b7310, Scr_Free; a loop; an SEH frame
void BroLvl_tunisia_FriendWait(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 004C6110 push 0xFFFFFFFF
    Push(c, 0x344685u);  // 004C6112 push 0x344685
    c.eax = R32(c.fs_base);  // 004C6117 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004C611D push eax
    W32(c.fs_base, c.esp);  // 004C611E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 004C6125 sub esp, 0x14
    Push(c, c.ebx);  // 004C6128 push ebx
    c.ebx = 0u;  // 004C6129 xor ebx, ebx
    Push(c, c.esi);  // 004C612B push esi
    W32(c.esp + 0x10u, c.ebx);  // 004C612C mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 004C6130 mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.ebx);  // 004C6134 mov [esp+0x18], ebx
    Push(c, 0x7FE70Cu);  // 004C6138 push 0x7FE70C
    c.ecx = c.esp + 0xCu;  // 004C613D lea ecx, [esp+0x0C]
    W32(c.esp + 0x28u, c.ebx);  // 004C6141 mov [esp+0x28], ebx
    CallAt(c, 0x0011EB50, 0x004C614A);  // 004C6145 call 0x0011EB50
    Push(c, c.ebx);  // 004C614A push ebx
    c.ecx = c.esp + 0x14u;  // 004C614B lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 004C614F push ecx
    c.eax = 0xD786B4Cu;  // 004C6150 mov eax, 0xD786B4C
    Push(c, c.eax);  // 004C6155 push eax
    c.edx = c.esp + 0x14u;  // 004C6156 lea edx, [esp+0x14]
    Push(c, c.edx);  // 004C615A push edx
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 004C615B mov byte ptr [esp+0x34], 0x01
    CallAt(c, 0x0011F5D0, 0x004C6165);  // 004C6160 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 004C6165 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 004C6168 lea ecx, [esp+0x08]
    W8(c.esp + 0x24u, uint8_t((c.ebx & 0xFF)));  // 004C616C mov byte ptr [esp+0x24], bl
    CallAt(c, 0x0011D640, 0x004C6175);  // 004C6170 call 0x0011D640
    c.ecx = R32(c.esp + 0x18u);  // 004C6175 mov ecx, [esp+0x18]
    c.eax = 0u;  // 004C6179 xor eax, eax
    c.esi = 0u;  // 004C617B xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 004C617F setnle al
    if (c.eax == c.ebx) goto loc_004C61D3;  // 004C6184 jz 0x004C61D3
loc_004C6186:
    if (c.esi < c.ecx) {  // 004C6188 jnb 0x004C6193
        c.eax = R32(c.esp + 0x10u);  // 004C618A mov eax, [esp+0x10]
        c.eax = c.eax + c.esi * 4;  // 004C618E lea eax, [eax+esi*4]
        goto loc_004C61AB;  // 004C6191 jmp 0x004C61AB
    }
    c.eax = c.esi + 0x1u;  // 004C6193 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 004C6196 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 004C6199 push ecx
    Push(c, c.eax);  // 004C619A push eax
    c.ecx = c.esp + 0x18u;  // 004C619B lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x004C61A4);  // 004C619F call 0x00015A90
    c.edx = R32(c.esp + 0x10u);  // 004C61A4 mov edx, [esp+0x10]
    c.eax = c.edx + c.esi * 4;  // 004C61A8 lea eax, [edx+esi*4]
loc_004C61AB:
    c.eax = R32(c.eax);  // 004C61AB mov eax, [eax]
    Push(c, c.ecx);  // 004C61AD push ecx
    c.ecx = c.esp;  // 004C61AE mov ecx, esp
    W32(c.ecx, c.eax);  // 004C61B0 mov [ecx], eax
    c.ecx = c.esp + 0x10u;  // 004C61B2 lea ecx, [esp+0x10]
    W32(c.esp + 0xCu, c.esp);  // 004C61B6 mov [esp+0x0C], esp
    Push(c, c.ecx);  // 004C61BA push ecx
    CallAt(c, 0x004B7310, 0x004C61C0);  // 004C61BB call 0x004B7310
    c.ecx = R32(c.esp + 0x20u);  // 004C61C0 mov ecx, [esp+0x20]
    c.esp = c.esp + 0x8u;  // 004C61C4 add esp, 0x08
    c.esi = c.esi + 1u;  // 004C61C7 inc esi
    c.eax = 0u;  // 004C61C8 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 004C61CC setl al
    if (c.eax != c.ebx) goto loc_004C6186;  // 004C61D1 jnz 0x004C6186
loc_004C61D3:
    c.eax = R32(c.esp + 0x10u);  // 004C61D3 mov eax, [esp+0x10]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 004C61D9 mov dword ptr [esp+0x24], 0xFFFFFFFF
    if (ua != ub) {  // 004C61E1 jz 0x004C61EC
        Push(c, c.eax);  // 004C61E3 push eax
        CallAt(c, 0x002F5E10, 0x004C61E9);  // 004C61E4 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004C61E9 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x1Cu);  // 004C61EC mov ecx, [esp+0x1C]
    c.esi = Pop(c);  // 004C61F0 pop esi
    W32(c.fs_base, c.ecx);  // 004C61F1 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004C61F8 pop ebx
    c.esp = c.esp + 0x20u;  // 004C61F9 add esp, 0x20
    return Ret(c);  // 004C61FC ret
}

// BroLvl_tunisia_OnRampNoteworthy (004C6550): the texts script_noteworthy, onramp; calls ScriptString_FromText, ScrArray_AppendList, ScriptString_Release, DynArray_ReserveIntNeg1_PROLOGUE, Scr_Free; a loop; an SEH frame
void BroLvl_tunisia_OnRampNoteworthy(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 004C6550 push 0xFFFFFFFF
    Push(c, 0x3446D9u);  // 004C6552 push 0x3446D9
    c.eax = R32(c.fs_base);  // 004C6557 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004C655D push eax
    W32(c.fs_base, c.esp);  // 004C655E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 004C6565 sub esp, 0x14
    Push(c, c.ebx);  // 004C6568 push ebx
    Push(c, c.edi);  // 004C6569 push edi
    c.edi = 0u;  // 004C656A xor edi, edi
    W32(c.esp + 0x10u, c.edi);  // 004C656C mov [esp+0x10], edi
    W32(c.esp + 0x14u, c.edi);  // 004C6570 mov [esp+0x14], edi
    W32(c.esp + 0x18u, c.edi);  // 004C6574 mov [esp+0x18], edi
    Push(c, 0x833AB0u);  // 004C6578 push 0x833AB0
    c.ecx = c.esp + 0x10u;  // 004C657D lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.edi);  // 004C6581 mov [esp+0x28], edi
    CallAt(c, 0x0011EB50, 0x004C658A);  // 004C6585 call 0x0011EB50
    c.ebx = 0x1u;  // 004C658A mov ebx, 0x01
    Push(c, 0x7FE764u);  // 004C658F push 0x7FE764
    c.ecx = c.esp + 0xCu;  // 004C6594 lea ecx, [esp+0x0C]
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 004C6598 mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011EB50, 0x004C65A1);  // 004C659C call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 004C65A1 lea eax, [esp+0x10]
    Push(c, c.eax);  // 004C65A5 push eax
    c.ecx = c.esp + 0x10u;  // 004C65A6 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004C65AA push ecx
    c.edx = c.esp + 0x10u;  // 004C65AB lea edx, [esp+0x10]
    Push(c, c.edx);  // 004C65AF push edx
    W8(c.esp + 0x30u, uint8_t(0x2u));  // 004C65B0 mov byte ptr [esp+0x30], 0x02
    CallAt(c, 0x0011F320, 0x004C65BA);  // 004C65B5 call 0x0011F320
    c.esp = c.esp + 0xCu;  // 004C65BA add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 004C65BD lea ecx, [esp+0x08]
    W8(c.esp + 0x24u, uint8_t((c.ebx & 0xFF)));  // 004C65C1 mov byte ptr [esp+0x24], bl
    CallAt(c, 0x0011D640, 0x004C65CA);  // 004C65C5 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 004C65CA lea ecx, [esp+0x0C]
    W8(c.esp + 0x24u, uint8_t(0x0u));  // 004C65CE mov byte ptr [esp+0x24], 0x00
    CallAt(c, 0x0011D640, 0x004C65D8);  // 004C65D3 call 0x0011D640
    c.ecx = R32(c.esp + 0x18u);  // 004C65D8 mov ecx, [esp+0x18]
    c.eax = 0u;  // 004C65DC xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.edi)) ? 1u : 0u);  // 004C65E0 setnle al
    if (c.eax == c.edi) goto loc_004C665D;  // 004C65E5 jz 0x004C665D
    Push(c, c.ebp);  // 004C65E7 push ebp
    Push(c, c.esi);  // 004C65E8 push esi
    c.esi = c.ebx;  // 004C65E9 mov esi, ebx
    goto loc_004C65F0;  // 004C65EB jmp 0x004C65F0
loc_004C65F0:
    c.eax = c.esi - 0x1u;  // 004C65F0 lea eax, [esi-0x01]
    if (c.eax < c.ecx) {  // 004C65F5 jnb 0x004C6600
        c.eax = R32(c.esp + 0x18u);  // 004C65F7 mov eax, [esp+0x18]
        c.ebx = c.edi + c.eax * 1;  // 004C65FB lea ebx, [edi+eax*1]
        goto loc_004C6615;  // 004C65FE jmp 0x004C6615
    }
    c.ecx = c.esi + 0x3u;  // 004C6600 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 004C6603 push ecx
    Push(c, c.esi);  // 004C6604 push esi
    c.ecx = c.esp + 0x20u;  // 004C6605 lea ecx, [esp+0x20]
    CallAt(c, 0x0045C4A0, 0x004C660E);  // 004C6609 call 0x0045C4A0
    c.edx = R32(c.esp + 0x18u);  // 004C660E mov edx, [esp+0x18]
    c.ebx = c.edi + c.edx * 1;  // 004C6612 lea ebx, [edi+edx*1]
loc_004C6615:
    c.ebp = R32(0x921D6Cu);  // 004C6615 mov ebp, [0x00921D6C]
    c.ecx = R32(c.ebp + 0x948u);  // 004C661B mov ecx, [ebp+0x948]
    c.ebp = c.ebp + 0x940u;  // 004C6621 add ebp, 0x940
    c.eax = c.esi - 0x1u;  // 004C6627 lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 004C662C jb 0x004C663A
        c.eax = c.esi + 0x3u;  // 004C662E lea eax, [esi+0x03]
        Push(c, c.eax);  // 004C6631 push eax
        Push(c, c.esi);  // 004C6632 push esi
        c.ecx = c.ebp;  // 004C6633 mov ecx, ebp
        CallAt(c, 0x0045C4A0, 0x004C663A);  // 004C6635 call 0x0045C4A0
    }
    c.eax = R32(c.ebp);  // 004C663A mov eax, [ebp]
    c.ecx = R32(c.ebx);  // 004C663D mov ecx, [ebx]
    c.eax = c.eax + c.edi;  // 004C663F add eax, edi
    c.esi = c.esi + 1u;  // 004C6641 inc esi
    W32(c.eax, c.ecx);  // 004C6642 mov [eax], ecx
    c.ecx = R32(c.esp + 0x20u);  // 004C6644 mov ecx, [esp+0x20]
    c.eax = 0u;  // 004C6648 xor eax, eax
    c.edi = c.edi + 0x4u;  // 004C664A add edi, 0x04
    c.edx = c.esi - 0x1u;  // 004C664D lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 004C6652 setl al
    if (c.eax != 0) goto loc_004C65F0;  // 004C6657 jnz 0x004C65F0
    c.esi = Pop(c);  // 004C6659 pop esi
    c.edi = 0u;  // 004C665A xor edi, edi
    c.ebp = Pop(c);  // 004C665C pop ebp
loc_004C665D:
    c.eax = R32(c.esp + 0x10u);  // 004C665D mov eax, [esp+0x10]
    ua = c.eax; ub = c.edi;
    c.edi = Pop(c);  // 004C6663 pop edi
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 004C6664 mov dword ptr [esp+0x20], 0xFFFFFFFF
    c.ebx = Pop(c);  // 004C666C pop ebx
    if (ua != ub) {  // 004C666D jz 0x004C6678
        Push(c, c.eax);  // 004C666F push eax
        CallAt(c, 0x002F5E10, 0x004C6675);  // 004C6670 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004C6675 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x14u);  // 004C6678 mov ecx, [esp+0x14]
    W32(c.fs_base, c.ecx);  // 004C667C mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x20u;  // 004C6683 add esp, 0x20
    return Ret(c);  // 004C6686 ret
}

// BroLvl_tunisia_OnRampNoteworthy_Loop (004C65ED): a piece of BroLvl_tunisia_OnRampNoteworthy (+0x9D); the loop of BroLvl_tunisia_OnRampNoteworthy; calls DynArray_ReserveIntNeg1_PROLOGUE, Scr_Free; a loop
void BroLvl_tunisia_OnRampNoteworthy_Loop(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = c.ecx;  // 004C65ED lea ecx, [ecx]
loc_004C65F0:
    c.eax = c.esi - 0x1u;  // 004C65F0 lea eax, [esi-0x01]
    if (c.eax < c.ecx) {  // 004C65F5 jnb 0x004C6600
        c.eax = R32(c.esp + 0x18u);  // 004C65F7 mov eax, [esp+0x18]
        c.ebx = c.edi + c.eax * 1;  // 004C65FB lea ebx, [edi+eax*1]
        goto loc_004C6615;  // 004C65FE jmp 0x004C6615
    }
    c.ecx = c.esi + 0x3u;  // 004C6600 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 004C6603 push ecx
    Push(c, c.esi);  // 004C6604 push esi
    c.ecx = c.esp + 0x20u;  // 004C6605 lea ecx, [esp+0x20]
    CallAt(c, 0x0045C4A0, 0x004C660E);  // 004C6609 call 0x0045C4A0
    c.edx = R32(c.esp + 0x18u);  // 004C660E mov edx, [esp+0x18]
    c.ebx = c.edi + c.edx * 1;  // 004C6612 lea ebx, [edi+edx*1]
loc_004C6615:
    c.ebp = R32(0x921D6Cu);  // 004C6615 mov ebp, [0x00921D6C]
    c.ecx = R32(c.ebp + 0x948u);  // 004C661B mov ecx, [ebp+0x948]
    c.ebp = c.ebp + 0x940u;  // 004C6621 add ebp, 0x940
    c.eax = c.esi - 0x1u;  // 004C6627 lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 004C662C jb 0x004C663A
        c.eax = c.esi + 0x3u;  // 004C662E lea eax, [esi+0x03]
        Push(c, c.eax);  // 004C6631 push eax
        Push(c, c.esi);  // 004C6632 push esi
        c.ecx = c.ebp;  // 004C6633 mov ecx, ebp
        CallAt(c, 0x0045C4A0, 0x004C663A);  // 004C6635 call 0x0045C4A0
    }
    c.eax = R32(c.ebp);  // 004C663A mov eax, [ebp]
    c.ecx = R32(c.ebx);  // 004C663D mov ecx, [ebx]
    c.eax = c.eax + c.edi;  // 004C663F add eax, edi
    c.esi = c.esi + 1u;  // 004C6641 inc esi
    W32(c.eax, c.ecx);  // 004C6642 mov [eax], ecx
    c.ecx = R32(c.esp + 0x20u);  // 004C6644 mov ecx, [esp+0x20]
    c.eax = 0u;  // 004C6648 xor eax, eax
    c.edi = c.edi + 0x4u;  // 004C664A add edi, 0x04
    c.edx = c.esi - 0x1u;  // 004C664D lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 004C6652 setl al
    if (c.eax != 0) goto loc_004C65F0;  // 004C6657 jnz 0x004C65F0
    c.esi = Pop(c);  // 004C6659 pop esi
    c.edi = 0u;  // 004C665A xor edi, edi
    c.ebp = Pop(c);  // 004C665C pop ebp
    c.eax = R32(c.esp + 0x10u);  // 004C665D mov eax, [esp+0x10]
    ua = c.eax; ub = c.edi;
    c.edi = Pop(c);  // 004C6663 pop edi
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 004C6664 mov dword ptr [esp+0x20], 0xFFFFFFFF
    c.ebx = Pop(c);  // 004C666C pop ebx
    if (ua != ub) {  // 004C666D jz 0x004C6678
        Push(c, c.eax);  // 004C666F push eax
        CallAt(c, 0x002F5E10, 0x004C6675);  // 004C6670 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004C6675 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x14u);  // 004C6678 mov ecx, [esp+0x14]
    W32(c.fs_base, c.ecx);  // 004C667C mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x20u;  // 004C6683 add esp, 0x20
    return Ret(c);  // 004C6686 ret
}

// BroLvl_tunisia_FollowPathThread (004C6690): 0x922980, 0x92297C and 0x922884 on the entity, then a thread with the path time (FUN_004c5f90, Scr_StartThread_ent_i_ORAN); calls FUN_004c5f90, Scr_StartThread_ent_i_ORAN; the script interface's 0x922980, 0x92297C, 0x922884
void BroLvl_tunisia_FollowPathThread(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 004C6690 push ecx
    c.eax = R32(c.esp + 0xCu);  // 004C6691 mov eax, [esp+0x0C]
    Push(c, c.esi);  // 004C6695 push esi
    Push(c, 0x93DFF1D7u);  // 004C6696 push 0x93DFF1D7
    Push(c, c.eax);  // 004C669B push eax
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 004C669C mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, R32(0x922980u), 0x004C66AA);  // 004C66A4 call [0x00922980]
    c.ecx = R32(0x922EC0u);  // 004C66AA mov ecx, [0x00922EC0]
    c.esp = c.esp + 0x8u;  // 004C66B0 add esp, 0x08
    if (c.eax == c.ecx) {  // 004C66B5 jnz 0x004C66CC
        c.ecx = R32(c.esp + 0x10u);  // 004C66B7 mov ecx, [esp+0x10]
        Push(c, 0x0u);  // 004C66BB push 0x00
        Push(c, 0x93DFF1D7u);  // 004C66BD push 0x93DFF1D7
        Push(c, c.ecx);  // 004C66C2 push ecx
        CallAt(c, R32(0x92297Cu), 0x004C66C9);  // 004C66C3 call [0x0092297C]
        c.esp = c.esp + 0xCu;  // 004C66C9 add esp, 0x0C
    }
    c.edx = R32(c.esp + 0x10u);  // 004C66CC mov edx, [esp+0x10]
    Push(c, 0x93DFF1D7u);  // 004C66D0 push 0x93DFF1D7
    Push(c, c.edx);  // 004C66D5 push edx
    CallAt(c, R32(0x922980u), 0x004C66DC);  // 004C66D6 call [0x00922980]
    c.eax = c.eax + 1u;  // 004C66DC inc eax
    Push(c, c.eax);  // 004C66DD push eax
    c.eax = R32(c.esp + 0x1Cu);  // 004C66DE mov eax, [esp+0x1C]
    Push(c, 0x93DFF1D7u);  // 004C66E2 push 0x93DFF1D7
    Push(c, c.eax);  // 004C66E7 push eax
    CallAt(c, R32(0x92297Cu), 0x004C66EE);  // 004C66E8 call [0x0092297C]
    c.ecx = R32(c.esp + 0x24u);  // 004C66EE mov ecx, [esp+0x24]
    c.esi = R32(c.esp + 0x20u);  // 004C66F2 mov esi, [esp+0x20]
    c.esp = c.esp + 0x14u;  // 004C66F6 add esp, 0x14
    Push(c, c.ecx);  // 004C66F9 push ecx
    Push(c, c.ecx);  // 004C66FA push ecx
    c.eax = c.esp;  // 004C66FB mov eax, esp
    c.edx = c.esp + 0x14u;  // 004C66FD lea edx, [esp+0x14]
    Push(c, c.edx);  // 004C6701 push edx
    W32(c.eax, c.esi);  // 004C6702 mov [eax], esi
    CallAt(c, 0x004C5F90, 0x004C6709);  // 004C6704 call 0x004C5F90
    c.eax = R32(c.eax);  // 004C6709 mov eax, [eax]
    c.esp = c.esp + 0xCu;  // 004C670B add esp, 0x0C
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x4u, c.eax);  // 004C6711 mov [esp+0x04], eax
    if (ua != ub) {  // 004C6715 jz 0x004C674A
        c.eax = c.esp + 0x4u;  // 004C6717 lea eax, [esp+0x04]
        Push(c, c.eax);  // 004C671B push eax
        c.ecx = c.esp + 0x14u;  // 004C671C lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004C6720 push ecx
        Push(c, c.esi);  // 004C6721 push esi
        CallAt(c, R32(0x922884u), 0x004C6728);  // 004C6722 call [0x00922884]
        c.esp = c.esp + 0xCu;  // 004C6728 add esp, 0x0C
        c.edx = c.esp + 0x4u;  // 004C672B lea edx, [esp+0x04]
        Push(c, c.edx);  // 004C672F push edx
        Push(c, c.ecx);  // 004C6730 push ecx
        c.eax = c.esp;  // 004C6731 mov eax, esp
        Push(c, 0x4D61B0u);  // 004C6733 push 0x4D61B0
        Push(c, 0x0u);  // 004C6738 push 0x00
        Push(c, 0x0u);  // 004C673A push 0x00
        Push(c, 0x0u);  // 004C673C push 0x00
        Push(c, 0x0u);  // 004C673E push 0x00
        W32(c.eax, c.esi);  // 004C6740 mov [eax], esi
        CallAt(c, 0x004B04F0, 0x004C6747);  // 004C6742 call 0x004B04F0
        c.esp = c.esp + 0x1Cu;  // 004C6747 add esp, 0x1C
    }
    c.esi = Pop(c);  // 004C674A pop esi
    c.ecx = Pop(c);  // 004C674B pop ecx
    return Ret(c);  // 004C674C ret
}

// BroLvl_tunisia_SpawnArray (004C6750): each entity of an array checked (0x922214) and spawned (0x922210); calls DynArray_Resize, Scr_Free; the script interface's 0x922214, 0x922210; a loop; an SEH frame
void BroLvl_tunisia_SpawnArray(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 004C6750 push 0xFFFFFFFF
    Push(c, 0x3446EBu);  // 004C6752 push 0x3446EB
    c.eax = R32(c.fs_base);  // 004C6757 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004C675D push eax
    W32(c.fs_base, c.esp);  // 004C675E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004C6765 push ecx
    Push(c, c.ebx);  // 004C6766 push ebx
    Push(c, c.ebp);  // 004C6767 push ebp
    Push(c, c.esi);  // 004C6768 push esi
    c.edx = R32(c.esp + 0x2Cu);  // 004C6769 mov edx, [esp+0x2C]
    c.ebp = R32(c.esp + 0x24u);  // 004C676D mov ebp, [esp+0x24]
    c.ebx = 0u;  // 004C6771 xor ebx, ebx
    c.eax = 0u;  // 004C6773 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.ebx)) ? 1u : 0u);  // 004C6777 setnle al
    W32(c.esp + 0x18u, c.ebx);  // 004C677A mov [esp+0x18], ebx
    W32(c.esp + 0xCu, c.ebx);  // 004C677E mov [esp+0x0C], ebx
    if (c.eax == c.ebx) goto loc_004C680F;  // 004C6784 jz 0x004C680F
    c.esi = 0x1u;  // 004C678A mov esi, 0x01
    Push(c, c.edi);  // 004C678F push edi
loc_004C6790:
    c.ecx = R32(c.esp + 0x30u);  // 004C6790 mov ecx, [esp+0x30]
    c.eax = c.esi - 0x1u;  // 004C6794 lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 004C6799 jb 0x004C67AD
        c.eax = c.esi + 0x3u;  // 004C679B lea eax, [esi+0x03]
        Push(c, c.eax);  // 004C679E push eax
        Push(c, c.esi);  // 004C679F push esi
        c.ecx = c.esp + 0x30u;  // 004C67A0 lea ecx, [esp+0x30]
        CallAt(c, 0x00015A90, 0x004C67A9);  // 004C67A4 call 0x00015A90
        c.ebp = R32(c.esp + 0x28u);  // 004C67A9 mov ebp, [esp+0x28]
    }
    c.edi = c.ebx + c.ebp * 1;  // 004C67AD lea edi, [ebx+ebp*1]
    c.eax = c.edi;  // 004C67B0 mov eax, edi
    c.ecx = R32(c.eax);  // 004C67B2 mov ecx, [eax]
    Push(c, c.ecx);  // 004C67B4 push ecx
    CallAt(c, R32(0x922214u), 0x004C67BB);  // 004C67B5 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004C67BB add esp, 0x04
    if (c.eax == 0) goto loc_004C67F6;  // 004C67C0 jz 0x004C67F6
    c.ecx = R32(c.esp + 0x30u);  // 004C67C2 mov ecx, [esp+0x30]
    c.eax = c.esi - 0x1u;  // 004C67C6 lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 004C67CB jb 0x004C67E2
        c.edx = c.esi + 0x3u;  // 004C67CD lea edx, [esi+0x03]
        Push(c, c.edx);  // 004C67D0 push edx
        Push(c, c.esi);  // 004C67D1 push esi
        c.ecx = c.esp + 0x30u;  // 004C67D2 lea ecx, [esp+0x30]
        CallAt(c, 0x00015A90, 0x004C67DB);  // 004C67D6 call 0x00015A90
        c.ebp = R32(c.esp + 0x28u);  // 004C67DB mov ebp, [esp+0x28]
        c.edi = c.ebx + c.ebp * 1;  // 004C67DF lea edi, [ebx+ebp*1]
    }
    c.edi = R32(c.edi);  // 004C67E2 mov edi, [edi]
    Push(c, c.edi);  // 004C67E4 push edi
    CallAt(c, R32(0x922210u), 0x004C67EB);  // 004C67E5 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004C67EB add esp, 0x04
    if (c.eax == 0) goto loc_004C67F6;  // 004C67F0 jz 0x004C67F6
    W32(c.esp + 0x10u, R32(c.esp + 0x10u) + 1u);  // 004C67F2 inc [esp+0x10]
loc_004C67F6:
    c.edx = R32(c.esp + 0x30u);  // 004C67F6 mov edx, [esp+0x30]
    c.esi = c.esi + 1u;  // 004C67FA inc esi
    c.ecx = 0u;  // 004C67FB xor ecx, ecx
    c.eax = c.esi - 0x1u;  // 004C67FD lea eax, [esi-0x01]
    c.ebx = c.ebx + 0x4u;  // 004C6800 add ebx, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(c.edx)) ? 1u : 0u);  // 004C6805 setl cl
    c.eax = c.ecx;  // 004C6808 mov eax, ecx
    if (c.eax != 0) goto loc_004C6790;  // 004C680C jnz 0x004C6790
    c.edi = Pop(c);  // 004C680E pop edi
loc_004C680F:
    ua = c.ebp;
    c.esi = R32(c.esp + 0x20u);  // 004C6811 mov esi, [esp+0x20]
    c.edx = R32(c.esp + 0xCu);  // 004C6815 mov edx, [esp+0x0C]
    W32(c.esi, c.edx);  // 004C6819 mov [esi], edx
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 004C681B mov dword ptr [esp+0x18], 0xFFFFFFFF
    if (ua != 0) {  // 004C6823 jz 0x004C682E
        Push(c, c.ebp);  // 004C6825 push ebp
        CallAt(c, 0x002F5E10, 0x004C682B);  // 004C6826 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004C682B add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x10u);  // 004C682E mov ecx, [esp+0x10]
    c.eax = c.esi;  // 004C6832 mov eax, esi
    c.esi = Pop(c);  // 004C6834 pop esi
    c.ebp = Pop(c);  // 004C6835 pop ebp
    c.ebx = Pop(c);  // 004C6836 pop ebx
    W32(c.fs_base, c.ecx);  // 004C6837 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 004C683E add esp, 0x10
    return Ret(c);  // 004C6841 ret
}

// BroLvl_tunisia_SpawnArrayAtPositions (004C6850): each entity of an array checked and spawned at a position (0x922B20, ScrVec_Call22B20, 0x922268); calls DynArray_Resize, ScrVec_Call22B20, BroLvl_prologue_DynArray_At_Resize, Scr_Free; the script interface's 0x922B20, 0x922214, 0x922210, 0x922268; a loop; an SEH frame
void BroLvl_tunisia_SpawnArrayAtPositions(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 004C6850 push 0xFFFFFFFF
    Push(c, 0x3446FDu);  // 004C6852 push 0x3446FD
    c.eax = R32(c.fs_base);  // 004C6857 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004C685D push eax
    W32(c.fs_base, c.esp);  // 004C685E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x38u;  // 004C6865 sub esp, 0x38
    Push(c, c.ebx);  // 004C6868 push ebx
    Push(c, c.esi);  // 004C6869 push esi
    c.eax = R32(c.esp + 0x54u);  // 004C686A mov eax, [esp+0x54]
    Push(c, c.eax);  // 004C686E push eax
    c.ecx = c.esp + 0x2Cu;  // 004C686F lea ecx, [esp+0x2C]
    c.ebx = 0u;  // 004C6873 xor ebx, ebx
    Push(c, c.ecx);  // 004C6875 push ecx
    W32(c.esp + 0x50u, c.ebx);  // 004C6876 mov [esp+0x50], ebx
    CallAt(c, R32(0x922B20u), 0x004C6880);  // 004C687A call [0x00922B20]
    c.edx = R32(c.eax);  // 004C6880 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 004C6882 mov ecx, [eax+0x04]
    LoadSS(c, 0, R32(0x922EB8u));  // 004C6885 movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x24u, c.edx);  // 004C688D mov [esp+0x24], edx
    c.edx = R32(c.eax + 0x8u);  // 004C6891 mov edx, [eax+0x08]
    LoadSS(c, 1, R32(c.esp + 0x24u));  // 004C6894 movss xmm1, dword ptr [esp+0x24]
    c.esp = c.esp + 0x8u;  // 004C689A add esp, 0x08
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 004C68A0 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.esp + 0x20u, c.ecx);  // 004C68A4 mov [esp+0x20], ecx
    W32(c.esp + 0x24u, c.edx);  // 004C68A8 mov [esp+0x24], edx
    if (EvenParity(ua & ub)) goto loc_004C68E2;  // 004C68AC jp 0x004C68E2
    LoadSS(c, 1, R32(c.esp + 0x20u));  // 004C68AE movss xmm1, dword ptr [esp+0x20]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 004C68B7 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_004C68E2;  // 004C68BB jp 0x004C68E2
    LoadSS(c, 1, R32(c.esp + 0x24u));  // 004C68BD movss xmm1, dword ptr [esp+0x24]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 004C68C6 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_004C68E2;  // 004C68CA jp 0x004C68E2
    c.eax = R32(0x922E84u);  // 004C68CC mov eax, [0x00922E84]
    c.esi = R32(c.esp + 0x50u);  // 004C68D1 mov esi, [esp+0x50]
    W32(c.esi, c.eax);  // 004C68D5 mov [esi], eax
    c.eax = R32(c.esp + 0x58u);  // 004C68D7 mov eax, [esp+0x58]
    goto loc_004C6A79;  // 004C68DD jmp 0x004C6A79
loc_004C68E2:
    if (R32(c.esp + 0x5Cu) == c.ebx) {  // 004C68E6 jnz 0x004C68FF
        c.esi = R32(c.esp + 0x50u);  // 004C68E8 mov esi, [esp+0x50]
        c.ecx = R32(0x922E84u);  // 004C68EC mov ecx, [0x00922E84]
        c.eax = R32(c.esp + 0x58u);  // 004C68F2 mov eax, [esp+0x58]
        W32(c.esi, c.ecx);  // 004C68F6 mov [esi], ecx
        goto loc_004C6A79;  // 004C68FA jmp 0x004C6A79
    }
    c.edx = R32(0x922E84u);  // 004C68FF mov edx, [0x00922E84]
    LoadSS(c, 0, R32(0x83EF20u));  // 004C6905 movss xmm0, dword ptr [0x0083EF20]
    W32(c.esp + 0xCu, c.edx);  // 004C690D mov [esp+0x0C], edx
    c.edx = R32(c.esp + 0x60u);  // 004C6911 mov edx, [esp+0x60]
    c.eax = 0u;  // 004C6915 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.ebx)) ? 1u : 0u);  // 004C6919 setnle al
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 004C691C movss [esp+0x08], xmm0
    if (c.eax == c.ebx) goto loc_004C6A69;  // 004C6924 jz 0x004C6A69
    Push(c, c.ebp);  // 004C692A push ebp
    c.esi = 0x1u;  // 004C692B mov esi, 0x01
    Push(c, c.edi);  // 004C6930 push edi
loc_004C6931:
    c.eax = R32(c.esp + 0x68u);  // 004C6931 mov eax, [esp+0x68]
    c.ebp = c.esi - 0x1u;  // 004C6935 lea ebp, [esi-0x01]
    if (c.ebp < c.eax) {  // 004C693A jnb 0x004C6945
        c.eax = R32(c.esp + 0x60u);  // 004C693C mov eax, [esp+0x60]
        c.edi = c.ebx + c.eax * 1;  // 004C6940 lea edi, [ebx+eax*1]
        goto loc_004C695A;  // 004C6943 jmp 0x004C695A
    }
    c.ecx = c.esi + 0x3u;  // 004C6945 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 004C6948 push ecx
    Push(c, c.esi);  // 004C6949 push esi
    c.ecx = c.esp + 0x68u;  // 004C694A lea ecx, [esp+0x68]
    CallAt(c, 0x00015A90, 0x004C6953);  // 004C694E call 0x00015A90
    c.edx = R32(c.esp + 0x60u);  // 004C6953 mov edx, [esp+0x60]
    c.edi = c.ebx + c.edx * 1;  // 004C6957 lea edi, [ebx+edx*1]
loc_004C695A:
    c.eax = c.edi;  // 004C695A mov eax, edi
    c.eax = R32(c.eax);  // 004C695C mov eax, [eax]
    Push(c, c.eax);  // 004C695E push eax
    CallAt(c, R32(0x922214u), 0x004C6965);  // 004C695F call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004C6965 add esp, 0x04
    if (c.eax == 0) goto loc_004C6A4D;  // 004C696A jz 0x004C6A4D
    if (c.ebp >= R32(c.esp + 0x68u)) {  // 004C6974 jb 0x004C698B
        c.ecx = c.esi + 0x3u;  // 004C6976 lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 004C6979 push ecx
        Push(c, c.esi);  // 004C697A push esi
        c.ecx = c.esp + 0x68u;  // 004C697B lea ecx, [esp+0x68]
        CallAt(c, 0x00015A90, 0x004C6984);  // 004C697F call 0x00015A90
        c.edx = R32(c.esp + 0x60u);  // 004C6984 mov edx, [esp+0x60]
        c.edi = c.ebx + c.edx * 1;  // 004C6988 lea edi, [ebx+edx*1]
    }
    c.eax = c.edi;  // 004C698B mov eax, edi
    c.eax = R32(c.eax);  // 004C698D mov eax, [eax]
    Push(c, c.eax);  // 004C698F push eax
    CallAt(c, R32(0x922210u), 0x004C6996);  // 004C6990 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004C6996 add esp, 0x04
    if (c.eax == 0) goto loc_004C6A4D;  // 004C699B jz 0x004C6A4D
    if (c.ebp >= R32(c.esp + 0x68u)) {  // 004C69A5 jb 0x004C69BC
        c.eax = c.esi + 0x3u;  // 004C69A7 lea eax, [esi+0x03]
        Push(c, c.eax);  // 004C69AA push eax
        Push(c, c.esi);  // 004C69AB push esi
        c.ecx = c.esp + 0x68u;  // 004C69AC lea ecx, [esp+0x68]
        CallAt(c, 0x00015A90, 0x004C69B5);  // 004C69B0 call 0x00015A90
        c.ecx = R32(c.esp + 0x60u);  // 004C69B5 mov ecx, [esp+0x60]
        c.edi = c.ebx + c.ecx * 1;  // 004C69B9 lea edi, [ebx+ecx*1]
    }
    c.edx = R32(c.esp + 0x5Cu);  // 004C69BC mov edx, [esp+0x5C]
    Push(c, c.edx);  // 004C69C0 push edx
    c.eax = c.esp + 0x34u;  // 004C69C1 lea eax, [esp+0x34]
    Push(c, c.eax);  // 004C69C5 push eax
    CallAt(c, R32(0x922B20u), 0x004C69CC);  // 004C69C6 call [0x00922B20]
    c.ecx = R32(c.eax);  // 004C69CC mov ecx, [eax]
    W32(c.esp + 0x2Cu, c.ecx);  // 004C69CE mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x4u);  // 004C69D2 mov edx, [eax+0x04]
    c.esp = c.esp + 0x8u;  // 004C69D5 add esp, 0x08
    c.ecx = c.esp + 0x3Cu;  // 004C69D8 lea ecx, [esp+0x3C]
    W32(c.esp + 0x28u, c.edx);  // 004C69DC mov [esp+0x28], edx
    c.eax = R32(c.eax + 0x8u);  // 004C69E0 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 004C69E3 push ecx
    c.ecx = c.edi;  // 004C69E4 mov ecx, edi
    W32(c.esp + 0x30u, c.eax);  // 004C69E6 mov [esp+0x30], eax
    CallAt(c, 0x00119DA0, 0x004C69EF);  // 004C69EA call 0x00119DA0
    Push(c, c.eax);  // 004C69EF push eax
    c.edx = c.esp + 0x28u;  // 004C69F0 lea edx, [esp+0x28]
    Push(c, c.edx);  // 004C69F4 push edx
    CallAt(c, R32(0x922268u), 0x004C69FB);  // 004C69F5 call [0x00922268]
    c.eax = R32(c.esp + 0x18u);  // 004C69FB mov eax, [esp+0x18]
    FstpF(c, c.esp + 0x20u);  // 004C69FF fstp [esp+0x20]
    c.edi = R32(c.esp + 0x20u);  // 004C6A03 mov edi, [esp+0x20]
    W32(c.esp + 0x24u, c.eax);  // 004C6A07 mov [esp+0x24], eax
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 004C6A0B movss xmm0, dword ptr [esp+0x24]
    c.esp = c.esp + 0x8u;  // 004C6A11 add esp, 0x08
    W32(c.esp + 0x20u, c.edi);  // 004C6A14 mov [esp+0x20], edi
    if (c.xmm[0].f[0] > F(c.esp + 0x20u)) {  // 004C6A1D jbe 0x004C6A26
        c.eax = 0x1u;  // 004C6A1F mov eax, 0x01
        goto loc_004C6A28;  // 004C6A24 jmp 0x004C6A28
    }
    c.eax = 0u;  // 004C6A26 xor eax, eax
loc_004C6A28:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004C6A28 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 004C6A33 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_004C6A4D;  // 004C6A37 jnp 0x004C6A4D
    Push(c, c.ebp);  // 004C6A39 push ebp
    c.ecx = c.esp + 0x64u;  // 004C6A3A lea ecx, [esp+0x64]
    CallAt(c, 0x0045CB70, 0x004C6A43);  // 004C6A3E call 0x0045CB70
    c.ecx = R32(c.eax);  // 004C6A43 mov ecx, [eax]
    W32(c.esp + 0x14u, c.ecx);  // 004C6A45 mov [esp+0x14], ecx
    W32(c.esp + 0x10u, c.edi);  // 004C6A49 mov [esp+0x10], edi
loc_004C6A4D:
    c.edi = R32(c.esp + 0x68u);  // 004C6A4D mov edi, [esp+0x68]
    c.esi = c.esi + 1u;  // 004C6A51 inc esi
    c.eax = 0u;  // 004C6A52 xor eax, eax
    c.ebx = c.ebx + 0x4u;  // 004C6A54 add ebx, 0x04
    c.edx = c.esi - 0x1u;  // 004C6A57 lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.edi)) ? 1u : 0u);  // 004C6A5C setl al
    if (c.eax != 0) goto loc_004C6931;  // 004C6A61 jnz 0x004C6931
    c.edi = Pop(c);  // 004C6A67 pop edi
    c.ebp = Pop(c);  // 004C6A68 pop ebp
loc_004C6A69:
    c.eax = R32(c.esp + 0xCu);  // 004C6A69 mov eax, [esp+0x0C]
    c.esi = R32(c.esp + 0x50u);  // 004C6A6D mov esi, [esp+0x50]
    W32(c.esi, c.eax);  // 004C6A71 mov [esi], eax
    c.eax = R32(c.esp + 0x58u);  // 004C6A73 mov eax, [esp+0x58]
loc_004C6A79:
    W32(c.esp + 0x48u, 0xFFFFFFFFu);  // 004C6A79 mov dword ptr [esp+0x48], 0xFFFFFFFF
    if (c.eax == 0) goto loc_004C6A8C;  // 004C6A81 jz 0x004C6A8C (flags of 004C6A77 test eax, eax, or of cmp eax, ebx at 004C68DB / 004C68F8 with ebx still 0)
    Push(c, c.eax);  // 004C6A83 push eax
    CallAt(c, 0x002F5E10, 0x004C6A89);  // 004C6A84 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 004C6A89 add esp, 0x04
loc_004C6A8C:
    c.ecx = R32(c.esp + 0x40u);  // 004C6A8C mov ecx, [esp+0x40]
    c.eax = c.esi;  // 004C6A90 mov eax, esi
    c.esi = Pop(c);  // 004C6A92 pop esi
    c.ebx = Pop(c);  // 004C6A93 pop ebx
    W32(c.fs_base, c.ecx);  // 004C6A94 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x44u;  // 004C6A9B add esp, 0x44
    return Ret(c);  // 004C6A9E ret
}

// BroLvl_tunisia_RandomArgEntity (004C7060): the argument entities read and one picked at random (0x92222C); calls Scr_GetArgStrings, DynArray_Resize, Scr_Free, ScriptString_Release; the script interface's 0x92222C; an SEH frame
void BroLvl_tunisia_RandomArgEntity(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 004C7060 push 0xFFFFFFFF
    Push(c, 0x344743u);  // 004C7062 push 0x344743
    c.eax = R32(c.fs_base);  // 004C7067 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004C706D push eax
    W32(c.fs_base, c.esp);  // 004C706E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 004C7075 sub esp, 0x0C
    Push(c, c.ebx);  // 004C7078 push ebx
    Push(c, c.esi);  // 004C7079 push esi
    c.ebx = 0u;  // 004C707A xor ebx, ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 004C707C mov [esp+0x1C], ebx
    W32(c.esp + 0x8u, c.ebx);  // 004C7080 mov [esp+0x08], ebx
    W32(c.esp + 0xCu, c.ebx);  // 004C7084 mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 004C7088 mov [esp+0x10], ebx
    Push(c, c.ebx);  // 004C708C push ebx
    c.ecx = c.esp + 0xCu;  // 004C708D lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 004C7091 push ecx
    c.eax = 0x2D36ED4Eu;  // 004C7092 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 004C7097 push eax
    c.edx = c.esp + 0x34u;  // 004C7098 lea edx, [esp+0x34]
    Push(c, c.edx);  // 004C709C push edx
    W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 004C709D mov byte ptr [esp+0x2C], 0x01
    CallAt(c, 0x0011F5D0, 0x004C70A7);  // 004C70A2 call 0x0011F5D0
    c.eax = R32(c.esp + 0x1Cu);  // 004C70A7 mov eax, [esp+0x1C]
    c.esp = c.esp + 0x10u;  // 004C70AB add esp, 0x10
    if (c.eax == c.ebx) {  // 004C70B0 jnz 0x004C70C3
        c.eax = R32(0x922E84u);  // 004C70B2 mov eax, [0x00922E84]
        c.esi = R32(c.esp + 0x24u);  // 004C70B7 mov esi, [esp+0x24]
        W32(c.esi, c.eax);  // 004C70BB mov [esi], eax
        c.eax = R32(c.esp + 0x8u);  // 004C70BD mov eax, [esp+0x08]
        goto loc_004C70FB;  // 004C70C1 jmp 0x004C70FB
    }
    c.ecx = R32(c.esp + 0x10u);  // 004C70C3 mov ecx, [esp+0x10]
    Push(c, c.ecx);  // 004C70C7 push ecx
    CallAt(c, R32(0x92222Cu), 0x004C70CE);  // 004C70C8 call [0x0092222C]
    c.esi = c.eax;  // 004C70CE mov esi, eax
    c.eax = R32(c.esp + 0x14u);  // 004C70D0 mov eax, [esp+0x14]
    c.esp = c.esp + 0x4u;  // 004C70D4 add esp, 0x04
    if (c.esi >= c.eax) {  // 004C70D9 jb 0x004C70EC
        c.edx = c.esi + 0x4u;  // 004C70DB lea edx, [esi+0x04]
        Push(c, c.edx);  // 004C70DE push edx
        c.eax = c.esi + 0x1u;  // 004C70DF lea eax, [esi+0x01]
        Push(c, c.eax);  // 004C70E2 push eax
        c.ecx = c.esp + 0x10u;  // 004C70E3 lea ecx, [esp+0x10]
        CallAt(c, 0x00015A90, 0x004C70EC);  // 004C70E7 call 0x00015A90
    }
    c.eax = R32(c.esp + 0x8u);  // 004C70EC mov eax, [esp+0x08]
    c.ecx = c.eax + c.esi * 4;  // 004C70F0 lea ecx, [eax+esi*4]
    c.ecx = R32(c.ecx);  // 004C70F3 mov ecx, [ecx]
    c.esi = R32(c.esp + 0x24u);  // 004C70F5 mov esi, [esp+0x24]
    W32(c.esi, c.ecx);  // 004C70F9 mov [esi], ecx
loc_004C70FB:
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x1Cu, uint8_t((c.ebx & 0xFF)));  // 004C70FD mov byte ptr [esp+0x1C], bl
    if (ua != ub) {  // 004C7101 jz 0x004C710C
        Push(c, c.eax);  // 004C7103 push eax
        CallAt(c, 0x002F5E10, 0x004C7109);  // 004C7104 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004C7109 add esp, 0x04
    }
    c.ecx = c.esp + 0x28u;  // 004C710C lea ecx, [esp+0x28]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 004C7110 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004C711D);  // 004C7118 call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 004C711D mov ecx, [esp+0x14]
    c.eax = c.esi;  // 004C7121 mov eax, esi
    c.esi = Pop(c);  // 004C7123 pop esi
    c.ebx = Pop(c);  // 004C7124 pop ebx
    W32(c.fs_base, c.ecx);  // 004C7125 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x18u;  // 004C712C add esp, 0x18
    return Ret(c);  // 004C712F ret
}

// BroLvl_tunisia_TriggersOff (004C71A0): each trigger of an array turned off (BroScr_TriggerOff); calls DynArray_Resize, BroScr_TriggerOff, Scr_Free; a loop; an SEH frame
void BroLvl_tunisia_TriggersOff(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 004C71A0 push 0xFFFFFFFF
    Push(c, 0x344755u);  // 004C71A2 push 0x344755
    c.eax = R32(c.fs_base);  // 004C71A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004C71AD push eax
    W32(c.fs_base, c.esp);  // 004C71AE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004C71B5 push ecx
    Push(c, c.ebx);  // 004C71B6 push ebx
    Push(c, c.esi);  // 004C71B7 push esi
    Push(c, c.edi);  // 004C71B8 push edi
    c.eax = R32(c.esp + 0x24u);  // 004C71B9 mov eax, [esp+0x24]
    ua = c.eax;
    W32(c.esp + 0x18u, 0x0u);  // 004C71BF mov dword ptr [esp+0x18], 0x00
    if (ua == 0) {  // 004C71C7 jnz 0x004C71DC
        c.eax = R32(c.esp + 0x20u);  // 004C71C9 mov eax, [esp+0x20]
        ua = c.eax;
        W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 004C71CF mov dword ptr [esp+0x18], 0xFFFFFFFF
        if (ua == 0) goto loc_004C7243;  // 004C71D7 jz 0x004C7243
        Push(c, c.eax);  // 004C71D9 push eax
        goto loc_004C723B;  // 004C71DA jmp 0x004C723B
    }
    c.edi = R32(c.esp + 0x28u);  // 004C71DC mov edi, [esp+0x28]
    c.ebx = R32(c.esp + 0x20u);  // 004C71E0 mov ebx, [esp+0x20]
    c.eax = 0u;  // 004C71E4 xor eax, eax
    c.esi = 0u;  // 004C71E6 xor esi, esi
    SetLow8(c.eax, (int32_t(c.edi) > 0) ? 1u : 0u);  // 004C71EA setnle al
    if (c.eax == 0) goto loc_004C722E;  // 004C71EF jz 0x004C722E
loc_004C71F1:
    if (c.esi >= c.edi) {  // 004C71F3 jb 0x004C720E
        c.eax = c.esi + 0x1u;  // 004C71F5 lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 004C71F8 lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 004C71FB push ecx
        Push(c, c.eax);  // 004C71FC push eax
        c.ecx = c.esp + 0x28u;  // 004C71FD lea ecx, [esp+0x28]
        CallAt(c, 0x00015A90, 0x004C7206);  // 004C7201 call 0x00015A90
        c.ebx = R32(c.esp + 0x20u);  // 004C7206 mov ebx, [esp+0x20]
        c.edi = R32(c.esp + 0x28u);  // 004C720A mov edi, [esp+0x28]
    }
    c.edx = R32(c.ebx + c.esi * 4);  // 004C720E mov edx, [ebx+esi*4]
    Push(c, c.ecx);  // 004C7211 push ecx
    c.eax = c.esp;  // 004C7212 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 004C7214 mov [esp+0x10], esp
    W32(c.eax, c.edx);  // 004C7218 mov [eax], edx
    CallAt(c, 0x0019B830, 0x004C721F);  // 004C721A call 0x0019B830
    c.esp = c.esp + 0x4u;  // 004C721F add esp, 0x04
    c.esi = c.esi + 1u;  // 004C7222 inc esi
    c.eax = 0u;  // 004C7223 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edi)) ? 1u : 0u);  // 004C7227 setl al
    if (c.eax != 0) goto loc_004C71F1;  // 004C722C jnz 0x004C71F1
loc_004C722E:
    ua = c.ebx;
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 004C7230 mov dword ptr [esp+0x18], 0xFFFFFFFF
    if (ua == 0) goto loc_004C7243;  // 004C7238 jz 0x004C7243
    Push(c, c.ebx);  // 004C723A push ebx
loc_004C723B:
    CallAt(c, 0x002F5E10, 0x004C7240);  // 004C723B call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 004C7240 add esp, 0x04
loc_004C7243:
    c.ecx = R32(c.esp + 0x10u);  // 004C7243 mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 004C7247 pop edi
    c.esi = Pop(c);  // 004C7248 pop esi
    W32(c.fs_base, c.ecx);  // 004C7249 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004C7250 pop ebx
    c.esp = c.esp + 0x10u;  // 004C7251 add esp, 0x10
    return Ret(c);  // 004C7254 ret
}

// BroLvl_tunisia_AddThreadImport_C7320 (004C7320): a piece of FUN_004c7260 (+0xC0); a thread import added (Scr_AddThreadImport); calls Scr_AddThreadImport
void BroLvl_tunisia_AddThreadImport_C7320(X86Context& c) {
    Push(c, c.esi);  // 004C7320 push esi
    c.esi = R32(c.esp + 0x8u);  // 004C7321 mov esi, [esp+0x08]
    Push(c, c.ecx);  // 004C7325 push ecx
    c.eax = c.esp;  // 004C7326 mov eax, esp
    Push(c, 0x4BEEA0u);  // 004C7328 push 0x4BEEA0
    Push(c, 0x0u);  // 004C732D push 0x00
    Push(c, 0x0u);  // 004C732F push 0x00
    Push(c, 0x0u);  // 004C7331 push 0x00
    Push(c, 0x0u);  // 004C7333 push 0x00
    W32(c.eax, c.esi);  // 004C7335 mov [eax], esi
    CallAt(c, 0x0011A910, 0x004C733C);  // 004C7337 call 0x0011A910
    c.esp = c.esp + 0x14u;  // 004C733C add esp, 0x14
    c.eax = c.esp;  // 004C733F mov eax, esp
    Push(c, 0x1655F0u);  // 004C7341 push 0x1655F0
    Push(c, 0x0u);  // 004C7346 push 0x00
    Push(c, 0x0u);  // 004C7348 push 0x00
    Push(c, 0x0u);  // 004C734A push 0x00
    Push(c, 0x0u);  // 004C734C push 0x00
    W32(c.eax, c.esi);  // 004C734E mov [eax], esi
    CallAt(c, 0x0011A910, 0x004C7355);  // 004C7350 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 004C7355 add esp, 0x18
    c.esi = Pop(c);  // 004C7358 pop esi
    return Ret(c);  // 004C7359 ret
}

// BroLvl_tunisia_Event2NoBacktrackOff (004C7360): the event2_nobacktrack triggers read and turned off (FUN_004c71a0); the texts event2_nobacktrack; calls ScriptString_FromText, Scr_GetArgStrings, ScriptString_Release, PtrVector_Assign_PROLOGUE_45C270, FUN_004c71a0, Scr_Free; an SEH frame
void BroLvl_tunisia_Event2NoBacktrackOff(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 004C7360 push 0xFFFFFFFF
    Push(c, 0x344781u);  // 004C7362 push 0x344781
    c.eax = R32(c.fs_base);  // 004C7367 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004C736D push eax
    W32(c.fs_base, c.esp);  // 004C736E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 004C7375 sub esp, 0x14
    Push(c, c.ebx);  // 004C7378 push ebx
    c.ebx = 0u;  // 004C7379 xor ebx, ebx
    W32(c.esp + 0xCu, c.ebx);  // 004C737B mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 004C737F mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 004C7383 mov [esp+0x14], ebx
    Push(c, 0x7FE780u);  // 004C7387 push 0x7FE780
    c.ecx = c.esp + 0x8u;  // 004C738C lea ecx, [esp+0x08]
    W32(c.esp + 0x24u, c.ebx);  // 004C7390 mov [esp+0x24], ebx
    CallAt(c, 0x0011EB50, 0x004C7399);  // 004C7394 call 0x0011EB50
    Push(c, c.ebx);  // 004C7399 push ebx
    c.ecx = c.esp + 0x10u;  // 004C739A lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004C739E push ecx
    c.eax = 0xD786B4Cu;  // 004C739F mov eax, 0xD786B4C
    Push(c, c.eax);  // 004C73A4 push eax
    c.edx = c.esp + 0x10u;  // 004C73A5 lea edx, [esp+0x10]
    Push(c, c.edx);  // 004C73A9 push edx
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 004C73AA mov byte ptr [esp+0x30], 0x01
    CallAt(c, 0x0011F5D0, 0x004C73B4);  // 004C73AF call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 004C73B4 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 004C73B7 lea ecx, [esp+0x04]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 004C73BB mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x004C73C4);  // 004C73BF call 0x0011D640
    if (R32(c.esp + 0x10u) != c.ebx) {  // 004C73C8 jz 0x004C73ED
        c.esp = c.esp - 0xCu;  // 004C73CA sub esp, 0x0C
        c.ecx = c.esp;  // 004C73CD mov ecx, esp
        c.eax = c.esp + 0x18u;  // 004C73CF lea eax, [esp+0x18]
        W32(c.esp + 0x14u, c.esp);  // 004C73D3 mov [esp+0x14], esp
        Push(c, c.eax);  // 004C73D7 push eax
        W32(c.ecx, c.ebx);  // 004C73D8 mov [ecx], ebx
        W32(c.ecx + 0x4u, c.ebx);  // 004C73DA mov [ecx+0x04], ebx
        W32(c.ecx + 0x8u, c.ebx);  // 004C73DD mov [ecx+0x08], ebx
        CallAt(c, 0x0045C270, 0x004C73E5);  // 004C73E0 call 0x0045C270
        CallAt(c, 0x004C71A0, 0x004C73EA);  // 004C73E5 call 0x004C71A0
        c.esp = c.esp + 0xCu;  // 004C73EA add esp, 0x0C
    }
    c.eax = R32(c.esp + 0xCu);  // 004C73ED mov eax, [esp+0x0C]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 004C73F3 mov dword ptr [esp+0x20], 0xFFFFFFFF
    if (ua != ub) {  // 004C73FB jz 0x004C7406
        Push(c, c.eax);  // 004C73FD push eax
        CallAt(c, 0x002F5E10, 0x004C7403);  // 004C73FE call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004C7403 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x18u);  // 004C7406 mov ecx, [esp+0x18]
    W32(c.fs_base, c.ecx);  // 004C740A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004C7411 pop ebx
    c.esp = c.esp + 0x20u;  // 004C7412 add esp, 0x20
    return Ret(c);  // 004C7415 ret
}

// BroLvl_tunisia_CrossroadsHalftrackStart (004C74E0): the texts halftrack_crossroads, targetname, crossroads_start; calls ScriptString_FromText, ScriptString_Release, ScrHandle_GetString2B48, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, BroScr_TriggerOff, BroLvl_tunisia_AttachHalftrackDrones; the script interface's 0x9221C4, 0x922928, 0x92216C, 0x9221D0, 0x92287C; an SEH frame
void BroLvl_tunisia_CrossroadsHalftrackStart(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004C74E0 push 0xFFFFFFFF
    Push(c, 0x3447C5u);  // 004C74E2 push 0x3447C5
    c.eax = R32(c.fs_base);  // 004C74E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004C74ED push eax
    W32(c.fs_base, c.esp);  // 004C74EE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 004C74F5 sub esp, 0x14
    Push(c, c.esi);  // 004C74F8 push esi
    Push(c, c.edi);  // 004C74F9 push edi
    Push(c, 0x7FE000u);  // 004C74FA push 0x7FE000
    c.ecx = c.esp + 0xCu;  // 004C74FF lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004C7508);  // 004C7503 call 0x0011EB50
    Push(c, 0x0u);  // 004C7508 push 0x00
    Push(c, 0x0u);  // 004C750A push 0x00
    Push(c, 0x0u);  // 004C750C push 0x00
    c.eax = c.esp + 0x14u;  // 004C750E lea eax, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 004C7512 push 0xD786B4C
    Push(c, c.eax);  // 004C7517 push eax
    W32(c.esp + 0x38u, 0x0u);  // 004C7518 mov dword ptr [esp+0x38], 0x00
    CallAt(c, R32(0x9221C4u), 0x004C7526);  // 004C7520 call [0x009221C4]
    c.esi = c.eax;  // 004C7526 mov esi, eax
    c.esp = c.esp + 0x14u;  // 004C7528 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 004C752B lea ecx, [esp+0x08]
    W32(c.esp + 0x14u, c.esi);  // 004C752F mov [esp+0x14], esi
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 004C7533 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004C7540);  // 004C753B call 0x0011D640
    Push(c, 0xCu);  // 004C7540 push 0x0C
    CallAt(c, R32(0x922928u), 0x004C7548);  // 004C7542 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004C7548 add esp, 0x04
    if (c.eax != 0) {  // 004C754D jz 0x004C7561
        W32(c.eax, 0x7F5BA0u);  // 004C754F mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x166D90u);  // 004C7555 mov dword ptr [eax+0x04], 0x166D90
        W32(c.eax + 0x8u, c.esi);  // 004C755C mov [eax+0x08], esi
        goto loc_004C7563;  // 004C755F jmp 0x004C7563
    }
    c.eax = 0u;  // 004C7561 xor eax, eax
loc_004C7563:
    Push(c, 0x0u);  // 004C7563 push 0x00
    Push(c, c.eax);  // 004C7565 push eax
    Push(c, c.esi);  // 004C7566 push esi
    Push(c, 0x0u);  // 004C7567 push 0x00
    Push(c, 0x0u);  // 004C7569 push 0x00
    Push(c, 0x0u);  // 004C756B push 0x00
    CallAt(c, R32(0x92216Cu), 0x004C7573);  // 004C756D call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004C7573 add esp, 0x18
    Push(c, 0x82DDA8u);  // 004C7576 push 0x82DDA8
    c.ecx = c.esp + 0xCu;  // 004C757B lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004C7584);  // 004C757F call 0x0011EB50
    c.ecx = c.esp + 0x18u;  // 004C7584 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 004C7588 push ecx
    c.ecx = c.esp + 0x18u;  // 004C7589 lea ecx, [esp+0x18]
    W32(c.esp + 0x28u, 0x1u);  // 004C758D mov dword ptr [esp+0x28], 0x01
    CallAt(c, 0x00119E50, 0x004C759A);  // 004C7595 call 0x00119E50
    Push(c, 0x0u);  // 004C759A push 0x00
    Push(c, 0x0u);  // 004C759C push 0x00
    c.edx = c.esp + 0x10u;  // 004C759E lea edx, [esp+0x10]
    Push(c, c.edx);  // 004C75A2 push edx
    Push(c, c.eax);  // 004C75A3 push eax
    W8(c.esp + 0x34u, uint8_t(0x2u));  // 004C75A4 mov byte ptr [esp+0x34], 0x02
    CallAt(c, R32(0x9221D0u), 0x004C75AF);  // 004C75A9 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 004C75AF add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 004C75B2 lea ecx, [esp+0x18]
    W32(c.esp + 0xCu, c.eax);  // 004C75B6 mov [esp+0x0C], eax
    W8(c.esp + 0x24u, uint8_t(0x1u));  // 004C75BA mov byte ptr [esp+0x24], 0x01
    CallAt(c, 0x0011D640, 0x004C75C4);  // 004C75BF call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 004C75C4 lea ecx, [esp+0x08]
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 004C75C8 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004C75D5);  // 004C75D0 call 0x0011D640
    Push(c, c.esi);  // 004C75D5 push esi
    CallAt(c, 0x0011DB20, 0x004C75DB);  // 004C75D6 call 0x0011DB20
    c.edi = c.eax;  // 004C75DB mov edi, eax
    c.esp = c.esp + 0x4u;  // 004C75DD add esp, 0x04
    if (c.edi == 0) {  // 004C75E2 jnz 0x004C75E9
        c.edi = 0x922E94u;  // 004C75E4 mov edi, 0x922E94
    }
    Push(c, 0xFD2768EAu);  // 004C75E9 push 0xFD2768EA
    c.ecx = c.edi;  // 004C75EE mov ecx, edi
    CallAt(c, 0x0011DB70, 0x004C75F5);  // 004C75F0 call 0x0011DB70
    if (c.eax == 0) {  // 004C75F7 jnz 0x004C7607
        Push(c, 0xFFFFFFFFu);  // 004C75F9 push 0xFFFFFFFF
        Push(c, 0xFD2768EAu);  // 004C75FB push 0xFD2768EA
        c.ecx = c.edi;  // 004C7600 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x004C7607);  // 004C7602 call 0x0011EA10
    }
    c.ecx = R32(c.esp + 0xCu);  // 004C7607 mov ecx, [esp+0x0C]
    c.edx = c.esp + 0xCu;  // 004C760B lea edx, [esp+0x0C]
    Push(c, c.edx);  // 004C760F push edx
    Push(c, c.esi);  // 004C7610 push esi
    W32(c.eax, c.ecx);  // 004C7611 mov [eax], ecx
    CallAt(c, R32(0x92287Cu), 0x004C7619);  // 004C7613 call [0x0092287C]
    Push(c, c.esi);  // 004C7619 push esi
    CallAt(c, 0x0011DB20, 0x004C761F);  // 004C761A call 0x0011DB20
    c.edi = c.eax;  // 004C761F mov edi, eax
    c.esp = c.esp + 0xCu;  // 004C7621 add esp, 0x0C
    if (c.edi == 0) {  // 004C7626 jnz 0x004C762D
        c.edi = 0x922E94u;  // 004C7628 mov edi, 0x922E94
    }
    Push(c, 0xEFB05F93u);  // 004C762D push 0xEFB05F93
    c.ecx = c.edi;  // 004C7632 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x004C7639);  // 004C7634 call 0x0011DB70
    if (c.eax == 0) {  // 004C763B jnz 0x004C765C
        LoadSS(c, 0, R32(0x922EACu));  // 004C763D movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 004C7645 movss [esp+0x18], xmm0
        c.eax = R32(c.esp + 0x18u);  // 004C764B mov eax, [esp+0x18]
        Push(c, c.eax);  // 004C764F push eax
        Push(c, 0xEFB05F93u);  // 004C7650 push 0xEFB05F93
        c.ecx = c.edi;  // 004C7655 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x004C765C);  // 004C7657 call 0x0011EA10
    }
    c.xmm[0] = X86Xmm{};  // 004C765C xorps xmm0, xmm0
    Push(c, 0xCu);  // 004C765F push 0x0C
    W32(c.eax, c.xmm[0].u[0]);  // 004C7661 movss [eax], xmm0
    CallAt(c, R32(0x922928u), 0x004C766B);  // 004C7665 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004C766B add esp, 0x04
    if (c.eax != 0) {  // 004C7670 jz 0x004C7684
        W32(c.eax, 0x7F5BA0u);  // 004C7672 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4C5B00u);  // 004C7678 mov dword ptr [eax+0x04], 0x4C5B00
        W32(c.eax + 0x8u, c.esi);  // 004C767F mov [eax+0x08], esi
        goto loc_004C7686;  // 004C7682 jmp 0x004C7686
    }
    c.eax = 0u;  // 004C7684 xor eax, eax
loc_004C7686:
    Push(c, 0x0u);  // 004C7686 push 0x00
    Push(c, c.eax);  // 004C7688 push eax
    Push(c, c.esi);  // 004C7689 push esi
    Push(c, 0x0u);  // 004C768A push 0x00
    Push(c, 0x0u);  // 004C768C push 0x00
    Push(c, 0x0u);  // 004C768E push 0x00
    CallAt(c, R32(0x92216Cu), 0x004C7696);  // 004C7690 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004C7696 add esp, 0x18
    Push(c, 0x7FE794u);  // 004C7699 push 0x7FE794
    c.ecx = c.esp + 0x14u;  // 004C769E lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004C76A7);  // 004C76A2 call 0x0011EB50
    Push(c, 0x0u);  // 004C76A7 push 0x00
    Push(c, 0x0u);  // 004C76A9 push 0x00
    Push(c, 0x0u);  // 004C76AB push 0x00
    c.ecx = c.esp + 0x1Cu;  // 004C76AD lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 004C76B1 push 0xD786B4C
    Push(c, c.ecx);  // 004C76B6 push ecx
    W32(c.esp + 0x38u, 0x3u);  // 004C76B7 mov dword ptr [esp+0x38], 0x03
    CallAt(c, R32(0x9221C4u), 0x004C76C5);  // 004C76BF call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004C76C5 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 004C76C8 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 004C76CC mov edi, eax
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 004C76CE mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004C76DB);  // 004C76D6 call 0x0011D640
    Push(c, c.ecx);  // 004C76DB push ecx
    c.eax = c.esp;  // 004C76DC mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004C76DE mov [esp+0x1C], esp
    W32(c.eax, c.edi);  // 004C76E2 mov [eax], edi
    CallAt(c, 0x0019B830, 0x004C76E9);  // 004C76E4 call 0x0019B830
    c.eax = c.esp;  // 004C76E9 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004C76EB mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 004C76EF mov [eax], esi
    CallAt(c, 0x004BF1A0, 0x004C76F6);  // 004C76F1 call 0x004BF1A0
    c.ecx = R32(c.esp + 0x20u);  // 004C76F6 mov ecx, [esp+0x20]
    c.esp = c.esp + 0x4u;  // 004C76FA add esp, 0x04
    c.edi = Pop(c);  // 004C76FD pop edi
    W32(c.fs_base, c.ecx);  // 004C76FE mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004C7705 pop esi
    c.esp = c.esp + 0x20u;  // 004C7706 add esp, 0x20
    return Ret(c);  // 004C7709 ret
}

// BroLvl_tunisia_HalftrackCrew_Buildings (004C79F8): a piece of BroLvl_tunisia_HalftrackCrew (+0x2E8); the dkramer_42 / dkramer_40 nodes and crossroads_building3-5 threads of BroLvl_tunisia_HalftrackCrew; the texts targetname, dkramer_42, dkramer_40, crossroads_building3, crossroads_building4, crossroads_building5; calls DynArray_Resize, ScriptString_FromText, ScriptString_Release; the script interface's 0x922DF4, 0x9221CC, 0x922688, 0x922928, 0x92216C; a loop
void BroLvl_tunisia_HalftrackCrew_Buildings(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp;  // 004C79F8 lea esp, [esp]
loc_004C7A00:
    c.eax = R32(c.ecx + 0x864u);  // 004C7A00 mov eax, [ecx+0x864]
    ua = c.esi; ub = c.eax;
    c.edi = c.ecx + 0x85Cu;  // 004C7A08 lea edi, [ecx+0x85C]
    if (ua < ub) {  // 004C7A0E jnb 0x004C7A17
        c.eax = R32(c.edi);  // 004C7A10 mov eax, [edi]
        c.eax = c.eax + c.esi * 4;  // 004C7A12 lea eax, [eax+esi*4]
        goto loc_004C7A2B;  // 004C7A15 jmp 0x004C7A2B
    }
    c.eax = c.esi + 0x1u;  // 004C7A17 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 004C7A1A lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 004C7A1D push ecx
    Push(c, c.eax);  // 004C7A1E push eax
    c.ecx = c.edi;  // 004C7A1F mov ecx, edi
    CallAt(c, 0x00015A90, 0x004C7A26);  // 004C7A21 call 0x00015A90
    c.edx = R32(c.edi);  // 004C7A26 mov edx, [edi]
    c.eax = c.edx + c.esi * 4;  // 004C7A28 lea eax, [edx+esi*4]
loc_004C7A2B:
    c.eax = R32(c.eax);  // 004C7A2B mov eax, [eax]
    Push(c, 0x41200000u);  // 004C7A2D push 0x41200000
    Push(c, c.eax);  // 004C7A32 push eax
    CallAt(c, R32(0x922DF4u), 0x004C7A39);  // 004C7A33 call [0x00922DF4]
    c.ecx = R32(0x921D6Cu);  // 004C7A39 mov ecx, [0x00921D6C]
    c.eax = R32(c.ecx + 0x864u);  // 004C7A3F mov eax, [ecx+0x864]
    c.esp = c.esp + 0x8u;  // 004C7A45 add esp, 0x08
    c.edx = 0u;  // 004C7A48 xor edx, edx
    c.esi = c.esi + 1u;  // 004C7A4A inc esi
    SetLow8(c.edx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 004C7A4D setl dl
    c.eax = c.edx;  // 004C7A50 mov eax, edx
    if (c.eax != c.ebx) goto loc_004C7A00;  // 004C7A54 jnz 0x004C7A00
    Push(c, 0x82DDA8u);  // 004C7A56 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 004C7A5B lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004C7A64);  // 004C7A5F call 0x0011EB50
    Push(c, 0x7FE7FCu);  // 004C7A64 push 0x7FE7FC
    c.ecx = c.esp + 0x3Cu;  // 004C7A69 lea ecx, [esp+0x3C]
    W32(c.esp + 0x34u, 0x6u);  // 004C7A6D mov dword ptr [esp+0x34], 0x06
    CallAt(c, 0x0011EB50, 0x004C7A7A);  // 004C7A75 call 0x0011EB50
    Push(c, c.ebx);  // 004C7A7A push ebx
    Push(c, c.ebx);  // 004C7A7B push ebx
    c.eax = c.esp + 0x18u;  // 004C7A7C lea eax, [esp+0x18]
    Push(c, c.eax);  // 004C7A80 push eax
    c.ecx = c.esp + 0x44u;  // 004C7A81 lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 004C7A85 push ecx
    W8(c.esp + 0x40u, uint8_t(0x7u));  // 004C7A86 mov byte ptr [esp+0x40], 0x07
    CallAt(c, R32(0x9221CCu), 0x004C7A91);  // 004C7A8B call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 004C7A91 add esp, 0x10
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x14u, c.eax);  // 004C7A96 mov [esp+0x14], eax
    if (ua == ub) {  // 004C7A9A jnz 0x004C7AA0
        W32(c.esp + 0x14u, c.ebx);  // 004C7A9C mov [esp+0x14], ebx
    }
    c.ecx = c.esp + 0x38u;  // 004C7AA0 lea ecx, [esp+0x38]
    W8(c.esp + 0x30u, uint8_t(0x6u));  // 004C7AA4 mov byte ptr [esp+0x30], 0x06
    CallAt(c, 0x0011D640, 0x004C7AAE);  // 004C7AA9 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 004C7AAE lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, c.ebp);  // 004C7AB2 mov [esp+0x30], ebp
    CallAt(c, 0x0011D640, 0x004C7ABB);  // 004C7AB6 call 0x0011D640
    Push(c, 0x82DDA8u);  // 004C7ABB push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 004C7AC0 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004C7AC9);  // 004C7AC4 call 0x0011EB50
    Push(c, 0x7FE7F0u);  // 004C7AC9 push 0x7FE7F0
    c.ecx = c.esp + 0x3Cu;  // 004C7ACE lea ecx, [esp+0x3C]
    W32(c.esp + 0x34u, 0x8u);  // 004C7AD2 mov dword ptr [esp+0x34], 0x08
    CallAt(c, 0x0011EB50, 0x004C7ADF);  // 004C7ADA call 0x0011EB50
    Push(c, c.ebx);  // 004C7ADF push ebx
    Push(c, c.ebx);  // 004C7AE0 push ebx
    c.edx = c.esp + 0x18u;  // 004C7AE1 lea edx, [esp+0x18]
    Push(c, c.edx);  // 004C7AE5 push edx
    c.eax = c.esp + 0x44u;  // 004C7AE6 lea eax, [esp+0x44]
    Push(c, c.eax);  // 004C7AEA push eax
    W8(c.esp + 0x40u, uint8_t(0x9u));  // 004C7AEB mov byte ptr [esp+0x40], 0x09
    CallAt(c, R32(0x9221CCu), 0x004C7AF6);  // 004C7AF0 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 004C7AF6 add esp, 0x10
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x18u, c.eax);  // 004C7AFB mov [esp+0x18], eax
    if (ua == ub) {  // 004C7AFF jnz 0x004C7B05
        W32(c.esp + 0x18u, c.ebx);  // 004C7B01 mov [esp+0x18], ebx
    }
    c.ecx = c.esp + 0x38u;  // 004C7B05 lea ecx, [esp+0x38]
    W8(c.esp + 0x30u, uint8_t(0x8u));  // 004C7B09 mov byte ptr [esp+0x30], 0x08
    CallAt(c, 0x0011D640, 0x004C7B13);  // 004C7B0E call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 004C7B13 lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, c.ebp);  // 004C7B17 mov [esp+0x30], ebp
    CallAt(c, 0x0011D640, 0x004C7B20);  // 004C7B1B call 0x0011D640
    Push(c, 0x82DDA8u);  // 004C7B20 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 004C7B25 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004C7B2E);  // 004C7B29 call 0x0011EB50
    c.ebx = 0xAu;  // 004C7B2E mov ebx, 0x0A
    Push(c, 0x7FE7D8u);  // 004C7B33 push 0x7FE7D8
    c.ecx = c.esp + 0x3Cu;  // 004C7B38 lea ecx, [esp+0x3C]
    W32(c.esp + 0x34u, c.ebx);  // 004C7B3C mov [esp+0x34], ebx
    CallAt(c, 0x0011EB50, 0x004C7B45);  // 004C7B40 call 0x0011EB50
    c.edi = 0u;  // 004C7B45 xor edi, edi
    Push(c, c.edi);  // 004C7B47 push edi
    Push(c, c.edi);  // 004C7B48 push edi
    c.ecx = c.esp + 0x18u;  // 004C7B49 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 004C7B4D push ecx
    c.edx = c.esp + 0x44u;  // 004C7B4E lea edx, [esp+0x44]
    Push(c, c.edx);  // 004C7B52 push edx
    W8(c.esp + 0x40u, uint8_t(0xBu));  // 004C7B53 mov byte ptr [esp+0x40], 0x0B
    CallAt(c, R32(0x9221CCu), 0x004C7B5E);  // 004C7B58 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 004C7B5E add esp, 0x10
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x1Cu, c.eax);  // 004C7B63 mov [esp+0x1C], eax
    if (ua == ub) {  // 004C7B67 jnz 0x004C7B6D
        W32(c.esp + 0x1Cu, c.edi);  // 004C7B69 mov [esp+0x1C], edi
    }
    c.ecx = c.esp + 0x38u;  // 004C7B6D lea ecx, [esp+0x38]
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 004C7B71 mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x004C7B7A);  // 004C7B75 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 004C7B7A lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, c.ebp);  // 004C7B7E mov [esp+0x30], ebp
    CallAt(c, 0x0011D640, 0x004C7B87);  // 004C7B82 call 0x0011D640
    Push(c, 0x82DDA8u);  // 004C7B87 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 004C7B8C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004C7B95);  // 004C7B90 call 0x0011EB50
    Push(c, 0x7FE7C0u);  // 004C7B95 push 0x7FE7C0
    c.ecx = c.esp + 0x3Cu;  // 004C7B9A lea ecx, [esp+0x3C]
    W32(c.esp + 0x34u, 0xCu);  // 004C7B9E mov dword ptr [esp+0x34], 0x0C
    CallAt(c, 0x0011EB50, 0x004C7BAB);  // 004C7BA6 call 0x0011EB50
    Push(c, c.edi);  // 004C7BAB push edi
    Push(c, c.edi);  // 004C7BAC push edi
    c.eax = c.esp + 0x18u;  // 004C7BAD lea eax, [esp+0x18]
    Push(c, c.eax);  // 004C7BB1 push eax
    c.ecx = c.esp + 0x44u;  // 004C7BB2 lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 004C7BB6 push ecx
    W8(c.esp + 0x40u, uint8_t(0xDu));  // 004C7BB7 mov byte ptr [esp+0x40], 0x0D
    CallAt(c, R32(0x9221CCu), 0x004C7BC2);  // 004C7BBC call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 004C7BC2 add esp, 0x10
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x20u, c.eax);  // 004C7BC7 mov [esp+0x20], eax
    if (ua == ub) {  // 004C7BCB jnz 0x004C7BD1
        W32(c.esp + 0x20u, c.edi);  // 004C7BCD mov [esp+0x20], edi
    }
    c.ecx = c.esp + 0x38u;  // 004C7BD1 lea ecx, [esp+0x38]
    W8(c.esp + 0x30u, uint8_t(0xCu));  // 004C7BD5 mov byte ptr [esp+0x30], 0x0C
    CallAt(c, 0x0011D640, 0x004C7BDF);  // 004C7BDA call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 004C7BDF lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, c.ebp);  // 004C7BE3 mov [esp+0x30], ebp
    CallAt(c, 0x0011D640, 0x004C7BEC);  // 004C7BE7 call 0x0011D640
    Push(c, 0x82DDA8u);  // 004C7BEC push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 004C7BF1 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004C7BFA);  // 004C7BF5 call 0x0011EB50
    c.ebx = 0xEu;  // 004C7BFA mov ebx, 0x0E
    Push(c, 0x7FE7A8u);  // 004C7BFF push 0x7FE7A8
    c.ecx = c.esp + 0x3Cu;  // 004C7C04 lea ecx, [esp+0x3C]
    W32(c.esp + 0x34u, c.ebx);  // 004C7C08 mov [esp+0x34], ebx
    CallAt(c, 0x0011EB50, 0x004C7C11);  // 004C7C0C call 0x0011EB50
    Push(c, c.edi);  // 004C7C11 push edi
    Push(c, c.edi);  // 004C7C12 push edi
    c.edx = c.esp + 0x18u;  // 004C7C13 lea edx, [esp+0x18]
    Push(c, c.edx);  // 004C7C17 push edx
    c.eax = c.esp + 0x44u;  // 004C7C18 lea eax, [esp+0x44]
    Push(c, c.eax);  // 004C7C1C push eax
    W8(c.esp + 0x40u, uint8_t(0xFu));  // 004C7C1D mov byte ptr [esp+0x40], 0x0F
    CallAt(c, R32(0x9221CCu), 0x004C7C28);  // 004C7C22 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 004C7C28 add esp, 0x10
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x24u, c.eax);  // 004C7C2D mov [esp+0x24], eax
    if (ua == ub) {  // 004C7C31 jnz 0x004C7C37
        W32(c.esp + 0x24u, c.edi);  // 004C7C33 mov [esp+0x24], edi
    }
    c.ecx = c.esp + 0x38u;  // 004C7C37 lea ecx, [esp+0x38]
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 004C7C3B mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x004C7C44);  // 004C7C3F call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 004C7C44 lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, c.ebp);  // 004C7C48 mov [esp+0x30], ebp
    CallAt(c, 0x0011D640, 0x004C7C51);  // 004C7C4C call 0x0011D640
    c.esi = R32(0x921D6Cu);  // 004C7C51 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x864u);  // 004C7C57 mov eax, [esi+0x864]
    c.esi = c.esi + 0x85Cu;  // 004C7C5D add esi, 0x85C
    if (c.eax <= c.edi) {  // 004C7C65 jnbe 0x004C7C72
        Push(c, 0x4u);  // 004C7C67 push 0x04
        Push(c, 0x1u);  // 004C7C69 push 0x01
        c.ecx = c.esi;  // 004C7C6B mov ecx, esi
        CallAt(c, 0x00015A90, 0x004C7C72);  // 004C7C6D call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004C7C72 mov esi, [esi]
    c.edx = R32(c.esi);  // 004C7C74 mov edx, [esi]
    c.ecx = c.esp + 0x14u;  // 004C7C76 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 004C7C7A push ecx
    Push(c, c.edx);  // 004C7C7B push edx
    CallAt(c, R32(0x922688u), 0x004C7C82);  // 004C7C7C call [0x00922688]
    c.esi = R32(0x921D6Cu);  // 004C7C82 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x864u);  // 004C7C88 mov eax, [esi+0x864]
    c.esi = c.esi + 0x85Cu;  // 004C7C8E add esi, 0x85C
    c.esp = c.esp + 0x8u;  // 004C7C94 add esp, 0x08
    if (c.eax <= 0x1u) {  // 004C7C9A jnbe 0x004C7CA7
        Push(c, 0x5u);  // 004C7C9C push 0x05
        Push(c, 0x2u);  // 004C7C9E push 0x02
        c.ecx = c.esi;  // 004C7CA0 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004C7CA7);  // 004C7CA2 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004C7CA7 mov eax, [esi]
    c.edx = R32(c.eax + 0x4u);  // 004C7CA9 mov edx, [eax+0x04]
    c.eax = c.eax + 0x4u;  // 004C7CAC add eax, 0x04
    c.ecx = c.esp + 0x18u;  // 004C7CAF lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 004C7CB3 push ecx
    Push(c, c.edx);  // 004C7CB4 push edx
    CallAt(c, R32(0x922688u), 0x004C7CBB);  // 004C7CB5 call [0x00922688]
    c.esi = R32(0x921D6Cu);  // 004C7CBB mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x864u);  // 004C7CC1 mov eax, [esi+0x864]
    c.esi = c.esi + 0x85Cu;  // 004C7CC7 add esi, 0x85C
    c.esp = c.esp + 0x8u;  // 004C7CCD add esp, 0x08
    if (c.eax <= 0x2u) {  // 004C7CD3 jnbe 0x004C7CE0
        Push(c, 0x6u);  // 004C7CD5 push 0x06
        Push(c, 0x3u);  // 004C7CD7 push 0x03
        c.ecx = c.esi;  // 004C7CD9 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004C7CE0);  // 004C7CDB call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004C7CE0 mov eax, [esi]
    c.edx = R32(c.eax + 0x8u);  // 004C7CE2 mov edx, [eax+0x08]
    c.eax = c.eax + 0x8u;  // 004C7CE5 add eax, 0x08
    c.ecx = c.esp + 0x1Cu;  // 004C7CE8 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004C7CEC push ecx
    Push(c, c.edx);  // 004C7CED push edx
    CallAt(c, R32(0x922688u), 0x004C7CF4);  // 004C7CEE call [0x00922688]
    c.esi = R32(0x921D6Cu);  // 004C7CF4 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x864u);  // 004C7CFA mov eax, [esi+0x864]
    c.esi = c.esi + 0x85Cu;  // 004C7D00 add esi, 0x85C
    c.esp = c.esp + 0x8u;  // 004C7D06 add esp, 0x08
    if (c.eax <= 0x3u) {  // 004C7D0C jnbe 0x004C7D19
        Push(c, 0x7u);  // 004C7D0E push 0x07
        Push(c, 0x4u);  // 004C7D10 push 0x04
        c.ecx = c.esi;  // 004C7D12 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004C7D19);  // 004C7D14 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004C7D19 mov eax, [esi]
    c.edx = R32(c.eax + 0xCu);  // 004C7D1B mov edx, [eax+0x0C]
    c.eax = c.eax + 0xCu;  // 004C7D1E add eax, 0x0C
    c.ecx = c.esp + 0x20u;  // 004C7D21 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 004C7D25 push ecx
    Push(c, c.edx);  // 004C7D26 push edx
    CallAt(c, R32(0x922688u), 0x004C7D2D);  // 004C7D27 call [0x00922688]
    c.esi = R32(0x921D6Cu);  // 004C7D2D mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x864u);  // 004C7D33 mov eax, [esi+0x864]
    c.esi = c.esi + 0x85Cu;  // 004C7D39 add esi, 0x85C
    c.esp = c.esp + 0x8u;  // 004C7D3F add esp, 0x08
    if (c.eax <= 0x4u) {  // 004C7D45 jnbe 0x004C7D52
        Push(c, 0x8u);  // 004C7D47 push 0x08
        Push(c, 0x5u);  // 004C7D49 push 0x05
        c.ecx = c.esi;  // 004C7D4B mov ecx, esi
        CallAt(c, 0x00015A90, 0x004C7D52);  // 004C7D4D call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004C7D52 mov eax, [esi]
    c.edx = R32(c.eax + 0x10u);  // 004C7D54 mov edx, [eax+0x10]
    c.eax = c.eax + 0x10u;  // 004C7D57 add eax, 0x10
    c.ecx = c.esp + 0x24u;  // 004C7D5A lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 004C7D5E push ecx
    Push(c, c.edx);  // 004C7D5F push edx
    CallAt(c, R32(0x922688u), 0x004C7D66);  // 004C7D60 call [0x00922688]
    c.eax = R32(0x921D6Cu);  // 004C7D66 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004C7D6B add esp, 0x08
    if (c.eax != c.edi) {  // 004C7D70 jz 0x004C7D77
        c.eax = c.eax + 0x4u;  // 004C7D72 add eax, 0x04
        goto loc_004C7D79;  // 004C7D75 jmp 0x004C7D79
    }
    c.eax = 0u;  // 004C7D77 xor eax, eax
loc_004C7D79:
    c.esi = R32(c.eax);  // 004C7D79 mov esi, [eax]
    Push(c, 0xCu);  // 004C7D7B push 0x0C
    CallAt(c, R32(0x922928u), 0x004C7D83);  // 004C7D7D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004C7D83 add esp, 0x04
    if (c.eax != c.edi) {  // 004C7D88 jz 0x004C7D9C
        W32(c.eax, 0x7F5BA0u);  // 004C7D8A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4BFE40u);  // 004C7D90 mov dword ptr [eax+0x04], 0x4BFE40
        W32(c.eax + 0x8u, c.esi);  // 004C7D97 mov [eax+0x08], esi
        goto loc_004C7D9E;  // 004C7D9A jmp 0x004C7D9E
    }
    c.eax = 0u;  // 004C7D9C xor eax, eax
loc_004C7D9E:
    Push(c, c.edi);  // 004C7D9E push edi
    Push(c, c.eax);  // 004C7D9F push eax
    Push(c, c.esi);  // 004C7DA0 push esi
    Push(c, c.edi);  // 004C7DA1 push edi
    Push(c, c.edi);  // 004C7DA2 push edi
    Push(c, c.edi);  // 004C7DA3 push edi
    CallAt(c, R32(0x92216Cu), 0x004C7DAA);  // 004C7DA4 call [0x0092216C]
    c.ecx = R32(c.esp + 0x40u);  // 004C7DAA mov ecx, [esp+0x40]
    c.esp = c.esp + 0x18u;  // 004C7DAE add esp, 0x18
    c.edi = Pop(c);  // 004C7DB1 pop edi
    c.esi = Pop(c);  // 004C7DB2 pop esi
    c.ebp = Pop(c);  // 004C7DB3 pop ebp
    W32(c.fs_base, c.ecx);  // 004C7DB4 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004C7DBB pop ebx
    c.esp = c.esp + 0x24u;  // 004C7DBC add esp, 0x24
    return Ret(c);  // 004C7DBF ret
}

// BroLvl_tunisia_ThreadOnDefault70C2E5BB (004C9490): a thread import on the entity's field 0x70C2E5BB; calls ScrField_Default_70C2E5BB, Scr_AddThreadImport
void BroLvl_tunisia_ThreadOnDefault70C2E5BB(X86Context& c) {
    Push(c, c.esi);  // 004C9490 push esi
    c.esi = R32(c.esp + 0x8u);  // 004C9491 mov esi, [esp+0x08]
    Push(c, c.ecx);  // 004C9495 push ecx
    c.eax = c.esp;  // 004C9496 mov eax, esp
    W32(c.eax, c.esi);  // 004C9498 mov [eax], esi
    CallAt(c, 0x0012B360, 0x004C949F);  // 004C949A call 0x0012B360
    W32(c.eax, 0x0u);  // 004C949F mov dword ptr [eax], 0x00
    c.eax = c.esp;  // 004C94A5 mov eax, esp
    Push(c, 0x4C55A0u);  // 004C94A7 push 0x4C55A0
    Push(c, 0x0u);  // 004C94AC push 0x00
    Push(c, 0x0u);  // 004C94AE push 0x00
    Push(c, 0x0u);  // 004C94B0 push 0x00
    Push(c, 0x0u);  // 004C94B2 push 0x00
    W32(c.eax, c.esi);  // 004C94B4 mov [eax], esi
    CallAt(c, 0x0011A910, 0x004C94BB);  // 004C94B6 call 0x0011A910
    c.esp = c.esp + 0x14u;  // 004C94BB add esp, 0x14
    c.eax = c.esp;  // 004C94BE mov eax, esp
    Push(c, 0x1655F0u);  // 004C94C0 push 0x1655F0
    Push(c, 0x0u);  // 004C94C5 push 0x00
    Push(c, 0x0u);  // 004C94C7 push 0x00
    Push(c, 0x0u);  // 004C94C9 push 0x00
    Push(c, 0x0u);  // 004C94CB push 0x00
    W32(c.eax, c.esi);  // 004C94CD mov [eax], esi
    CallAt(c, 0x0011A910, 0x004C94D4);  // 004C94CF call 0x0011A910
    c.esp = c.esp + 0x18u;  // 004C94D4 add esp, 0x18
    c.esi = Pop(c);  // 004C94D7 pop esi
    return Ret(c);  // 004C94D8 ret
}

// BroLvl_tunisia_Call9228C0Thread (004C94E0): 0x9228C0, then a thread import; calls Scr_AddThreadImport; the script interface's 0x9228C0
void BroLvl_tunisia_Call9228C0Thread(X86Context& c) {
    Push(c, c.esi);  // 004C94E0 push esi
    c.esi = R32(c.esp + 0x8u);  // 004C94E1 mov esi, [esp+0x08]
    Push(c, 0x0u);  // 004C94E5 push 0x00
    Push(c, c.esi);  // 004C94E7 push esi
    CallAt(c, R32(0x9228C0u), 0x004C94EE);  // 004C94E8 call [0x009228C0]
    c.esp = c.esp + 0x4u;  // 004C94EE add esp, 0x04
    c.eax = c.esp;  // 004C94F1 mov eax, esp
    Push(c, 0x4C5B00u);  // 004C94F3 push 0x4C5B00
    Push(c, 0x0u);  // 004C94F8 push 0x00
    Push(c, 0x0u);  // 004C94FA push 0x00
    Push(c, 0x0u);  // 004C94FC push 0x00
    Push(c, 0x0u);  // 004C94FE push 0x00
    W32(c.eax, c.esi);  // 004C9500 mov [eax], esi
    CallAt(c, 0x0011A910, 0x004C9507);  // 004C9502 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 004C9507 add esp, 0x18
    c.esi = Pop(c);  // 004C950A pop esi
    return Ret(c);  // 004C950B ret
}

// BroLvl_tunisia_PathExitSwitch (004C9510): the path's nodes walked (FUN_004b7240, FUN_004c5f90) until a pathexitswitch node, 0x922B14 and 0x92298C on it; the texts pathexitswitch; calls DynArray_ReserveIntNeg1_PROLOGUE, FUN_004b7240, FUN_004c5f90, ScriptString_FromText, ScriptString_Copy, ScriptString_Release, Scr_Free; the script interface's 0x922B14, 0x92298C; a loop; an SEH frame
void BroLvl_tunisia_PathExitSwitch(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 004C9510 push 0xFFFFFFFF
    Push(c, 0x3449CDu);  // 004C9512 push 0x3449CD
    c.eax = R32(c.fs_base);  // 004C9517 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004C951D push eax
    W32(c.fs_base, c.esp);  // 004C951E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 004C9525 sub esp, 0x10
    Push(c, c.ebx);  // 004C9528 push ebx
    Push(c, c.ebp);  // 004C9529 push ebp
    Push(c, c.esi);  // 004C952A push esi
    Push(c, c.edi);  // 004C952B push edi
    c.edi = 0u;  // 004C952C xor edi, edi
    c.ebp = 0u;  // 004C952E xor ebp, ebp
    W32(c.esp + 0x14u, c.ebp);  // 004C9530 mov [esp+0x14], ebp
    W32(c.esp + 0x18u, c.edi);  // 004C9534 mov [esp+0x18], edi
    W32(c.esp + 0x1Cu, c.edi);  // 004C9538 mov [esp+0x1C], edi
    c.esi = R32(c.esp + 0x34u);  // 004C953C mov esi, [esp+0x34]
    ua = c.esi; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x28u, c.edi);  // 004C9543 mov [esp+0x28], edi
    c.ebx = c.esi;  // 004C9547 mov ebx, esi
    if (ua == ub) goto loc_004C9594;  // 004C9549 jz 0x004C9594
    goto loc_004C9550;  // 004C954B jmp 0x004C9550
loc_004C9550:
    if (c.edi >= R32(c.esp + 0x1Cu)) {  // 004C9554 jb 0x004C956B
        c.eax = c.edi + 0x4u;  // 004C9556 lea eax, [edi+0x04]
        Push(c, c.eax);  // 004C9559 push eax
        c.ecx = c.edi + 0x1u;  // 004C955A lea ecx, [edi+0x01]
        Push(c, c.ecx);  // 004C955D push ecx
        c.ecx = c.esp + 0x1Cu;  // 004C955E lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C4A0, 0x004C9567);  // 004C9562 call 0x0045C4A0
        c.ebp = R32(c.esp + 0x14u);  // 004C9567 mov ebp, [esp+0x14]
    }
    c.edx = R32(c.esp + 0x30u);  // 004C956B mov edx, [esp+0x30]
    Push(c, c.esi);  // 004C956F push esi
    Push(c, c.ecx);  // 004C9570 push ecx
    c.eax = c.esp;  // 004C9571 mov eax, esp
    W32(c.ebp + c.edi * 4, c.esi);  // 004C9573 mov [ebp+edi*4], esi
    W32(c.eax, c.edx);  // 004C9577 mov [eax], edx
    c.eax = c.esp + 0x18u;  // 004C9579 lea eax, [esp+0x18]
    W32(c.esp + 0x3Cu, c.esp);  // 004C957D mov [esp+0x3C], esp
    Push(c, c.eax);  // 004C9581 push eax
    c.edi = c.edi + 1u;  // 004C9582 inc edi
    c.ebx = c.esi;  // 004C9583 mov ebx, esi
    CallAt(c, 0x004B7240, 0x004C958A);  // 004C9585 call 0x004B7240
    c.esi = R32(c.eax);  // 004C958A mov esi, [eax]
    c.esp = c.esp + 0xCu;  // 004C958C add esp, 0x0C
    if (c.esi != 0xFFFFFFFFu) goto loc_004C9550;  // 004C9592 jnz 0x004C9550
loc_004C9594:
    Push(c, c.ebx);  // 004C9594 push ebx
    Push(c, c.ecx);  // 004C9595 push ecx
    c.ecx = R32(c.esp + 0x38u);  // 004C9596 mov ecx, [esp+0x38]
    c.eax = c.esp;  // 004C959A mov eax, esp
    c.edx = c.esp + 0x38u;  // 004C959C lea edx, [esp+0x38]
    W32(c.esp + 0x3Cu, c.esp);  // 004C95A0 mov [esp+0x3C], esp
    Push(c, c.edx);  // 004C95A4 push edx
    W32(c.eax, c.ecx);  // 004C95A5 mov [eax], ecx
    CallAt(c, 0x004C5F90, 0x004C95AC);  // 004C95A7 call 0x004C5F90
    c.eax = R32(c.eax);  // 004C95AC mov eax, [eax]
    c.esp = c.esp + 0xCu;  // 004C95AE add esp, 0x0C
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x34u, c.eax);  // 004C95B4 mov [esp+0x34], eax
    if (ua != ub) {  // 004C95B8 jz 0x004C9686
        Push(c, 0x7FE968u);  // 004C95BE push 0x7FE968
        c.ecx = c.esp + 0x34u;  // 004C95C3 lea ecx, [esp+0x34]
        CallAt(c, 0x0011EB50, 0x004C95CC);  // 004C95C7 call 0x0011EB50
        c.eax = R32(c.esp + 0x1Cu);  // 004C95CC mov eax, [esp+0x1C]
        c.esi = c.edi - 0x1u;  // 004C95D0 lea esi, [edi-0x01]
        ua = c.esi; ub = c.eax;
        W8(c.esp + 0x28u, uint8_t(0x1u));  // 004C95D5 mov byte ptr [esp+0x28], 0x01
        if (ua >= ub) {  // 004C95DA jb 0x004C95F1
            c.eax = c.esi + 0x4u;  // 004C95DC lea eax, [esi+0x04]
            Push(c, c.eax);  // 004C95DF push eax
            c.ecx = c.esi + 0x1u;  // 004C95E0 lea ecx, [esi+0x01]
            Push(c, c.ecx);  // 004C95E3 push ecx
            c.ecx = c.esp + 0x1Cu;  // 004C95E4 lea ecx, [esp+0x1C]
            CallAt(c, 0x0045C4A0, 0x004C95ED);  // 004C95E8 call 0x0045C4A0
            c.ebp = R32(c.esp + 0x14u);  // 004C95ED mov ebp, [esp+0x14]
        }
        Push(c, c.ecx);  // 004C95F1 push ecx
        c.edx = c.esp + 0x34u;  // 004C95F2 lea edx, [esp+0x34]
        c.ecx = c.esp;  // 004C95F6 mov ecx, esp
        W32(c.esp + 0x14u, c.esp);  // 004C95F8 mov [esp+0x14], esp
        Push(c, c.edx);  // 004C95FC push edx
        CallAt(c, 0x0011D5E0, 0x004C9602);  // 004C95FD call 0x0011D5E0
        c.eax = R32(c.ebp + c.esi * 4);  // 004C9602 mov eax, [ebp+esi*4]
        Push(c, c.eax);  // 004C9606 push eax
        CallAt(c, R32(0x922B14u), 0x004C960D);  // 004C9607 call [0x00922B14]
        c.esp = c.esp + 0x8u;  // 004C960D add esp, 0x08
        c.ecx = c.esp + 0x30u;  // 004C9610 lea ecx, [esp+0x30]
        W8(c.esp + 0x28u, uint8_t(0x0u));  // 004C9614 mov byte ptr [esp+0x28], 0x00
        CallAt(c, 0x0011D640, 0x004C961E);  // 004C9619 call 0x0011D640
        if (c.esi >= R32(c.esp + 0x1Cu)) {  // 004C9622 jb 0x004C9639
            c.ecx = c.esi + 0x4u;  // 004C9624 lea ecx, [esi+0x04]
            Push(c, c.ecx);  // 004C9627 push ecx
            c.edx = c.esi + 0x1u;  // 004C9628 lea edx, [esi+0x01]
            Push(c, c.edx);  // 004C962B push edx
            c.ecx = c.esp + 0x1Cu;  // 004C962C lea ecx, [esp+0x1C]
            CallAt(c, 0x0045C4A0, 0x004C9635);  // 004C9630 call 0x0045C4A0
            c.ebp = R32(c.esp + 0x14u);  // 004C9635 mov ebp, [esp+0x14]
        }
        c.eax = R32(c.ebp + c.esi * 4);  // 004C9639 mov eax, [ebp+esi*4]
        Push(c, c.ebx);  // 004C963D push ebx
        Push(c, 0xE087BE85u);  // 004C963E push 0xE087BE85
        Push(c, c.eax);  // 004C9643 push eax
        CallAt(c, R32(0x92298Cu), 0x004C964A);  // 004C9644 call [0x0092298C]
        c.eax = R32(c.esp + 0x28u);  // 004C964A mov eax, [esp+0x28]
        c.esp = c.esp + 0xCu;  // 004C964E add esp, 0x0C
        if (c.esi >= c.eax) {  // 004C9653 jb 0x004C966A
            c.ecx = c.esi + 0x4u;  // 004C9655 lea ecx, [esi+0x04]
            Push(c, c.ecx);  // 004C9658 push ecx
            c.edx = c.esi + 0x1u;  // 004C9659 lea edx, [esi+0x01]
            Push(c, c.edx);  // 004C965C push edx
            c.ecx = c.esp + 0x1Cu;  // 004C965D lea ecx, [esp+0x1C]
            CallAt(c, 0x0045C4A0, 0x004C9666);  // 004C9661 call 0x0045C4A0
            c.ebp = R32(c.esp + 0x14u);  // 004C9666 mov ebp, [esp+0x14]
        }
        c.ecx = R32(c.esp + 0x34u);  // 004C966A mov ecx, [esp+0x34]
        c.edx = R32(c.ebp + c.esi * 4);  // 004C966E mov edx, [ebp+esi*4]
        Push(c, c.ecx);  // 004C9672 push ecx
        c.eax = c.ebp + c.esi * 4;  // 004C9673 lea eax, [ebp+esi*4]
        Push(c, 0xE1453A61u);  // 004C9677 push 0xE1453A61
        Push(c, c.edx);  // 004C967C push edx
        CallAt(c, R32(0x92298Cu), 0x004C9683);  // 004C967D call [0x0092298C]
        c.esp = c.esp + 0xCu;  // 004C9683 add esp, 0x0C
    }
    ua = c.ebp;
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 004C9688 mov dword ptr [esp+0x28], 0xFFFFFFFF
    if (ua != 0) {  // 004C9690 jz 0x004C969B
        Push(c, c.ebp);  // 004C9692 push ebp
        CallAt(c, 0x002F5E10, 0x004C9698);  // 004C9693 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004C9698 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x20u);  // 004C969B mov ecx, [esp+0x20]
    c.edi = Pop(c);  // 004C969F pop edi
    c.esi = Pop(c);  // 004C96A0 pop esi
    c.ebp = Pop(c);  // 004C96A1 pop ebp
    W32(c.fs_base, c.ecx);  // 004C96A2 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004C96A9 pop ebx
    c.esp = c.esp + 0x1Cu;  // 004C96AA add esp, 0x1C
    return Ret(c);  // 004C96AD ret
}

// BroLvl_tunisia_PathExitSwitch_Loop (004C954D): a piece of FUN_004c9510 (+0x3D); the loop of BroLvl_tunisia_PathExitSwitch; the texts pathexitswitch; calls DynArray_ReserveIntNeg1_PROLOGUE, FUN_004b7240, FUN_004c5f90, ScriptString_FromText, ScriptString_Copy, ScriptString_Release, Scr_Free; the script interface's 0x922B14, 0x92298C; a loop
void BroLvl_tunisia_PathExitSwitch_Loop(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = c.ecx;  // 004C954D lea ecx, [ecx]
loc_004C9550:
    if (c.edi >= R32(c.esp + 0x1Cu)) {  // 004C9554 jb 0x004C956B
        c.eax = c.edi + 0x4u;  // 004C9556 lea eax, [edi+0x04]
        Push(c, c.eax);  // 004C9559 push eax
        c.ecx = c.edi + 0x1u;  // 004C955A lea ecx, [edi+0x01]
        Push(c, c.ecx);  // 004C955D push ecx
        c.ecx = c.esp + 0x1Cu;  // 004C955E lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C4A0, 0x004C9567);  // 004C9562 call 0x0045C4A0
        c.ebp = R32(c.esp + 0x14u);  // 004C9567 mov ebp, [esp+0x14]
    }
    c.edx = R32(c.esp + 0x30u);  // 004C956B mov edx, [esp+0x30]
    Push(c, c.esi);  // 004C956F push esi
    Push(c, c.ecx);  // 004C9570 push ecx
    c.eax = c.esp;  // 004C9571 mov eax, esp
    W32(c.ebp + c.edi * 4, c.esi);  // 004C9573 mov [ebp+edi*4], esi
    W32(c.eax, c.edx);  // 004C9577 mov [eax], edx
    c.eax = c.esp + 0x18u;  // 004C9579 lea eax, [esp+0x18]
    W32(c.esp + 0x3Cu, c.esp);  // 004C957D mov [esp+0x3C], esp
    Push(c, c.eax);  // 004C9581 push eax
    c.edi = c.edi + 1u;  // 004C9582 inc edi
    c.ebx = c.esi;  // 004C9583 mov ebx, esi
    CallAt(c, 0x004B7240, 0x004C958A);  // 004C9585 call 0x004B7240
    c.esi = R32(c.eax);  // 004C958A mov esi, [eax]
    c.esp = c.esp + 0xCu;  // 004C958C add esp, 0x0C
    if (c.esi != 0xFFFFFFFFu) goto loc_004C9550;  // 004C9592 jnz 0x004C9550
    Push(c, c.ebx);  // 004C9594 push ebx
    Push(c, c.ecx);  // 004C9595 push ecx
    c.ecx = R32(c.esp + 0x38u);  // 004C9596 mov ecx, [esp+0x38]
    c.eax = c.esp;  // 004C959A mov eax, esp
    c.edx = c.esp + 0x38u;  // 004C959C lea edx, [esp+0x38]
    W32(c.esp + 0x3Cu, c.esp);  // 004C95A0 mov [esp+0x3C], esp
    Push(c, c.edx);  // 004C95A4 push edx
    W32(c.eax, c.ecx);  // 004C95A5 mov [eax], ecx
    CallAt(c, 0x004C5F90, 0x004C95AC);  // 004C95A7 call 0x004C5F90
    c.eax = R32(c.eax);  // 004C95AC mov eax, [eax]
    c.esp = c.esp + 0xCu;  // 004C95AE add esp, 0x0C
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x34u, c.eax);  // 004C95B4 mov [esp+0x34], eax
    if (ua != ub) {  // 004C95B8 jz 0x004C9686
        Push(c, 0x7FE968u);  // 004C95BE push 0x7FE968
        c.ecx = c.esp + 0x34u;  // 004C95C3 lea ecx, [esp+0x34]
        CallAt(c, 0x0011EB50, 0x004C95CC);  // 004C95C7 call 0x0011EB50
        c.eax = R32(c.esp + 0x1Cu);  // 004C95CC mov eax, [esp+0x1C]
        c.esi = c.edi - 0x1u;  // 004C95D0 lea esi, [edi-0x01]
        ua = c.esi; ub = c.eax;
        W8(c.esp + 0x28u, uint8_t(0x1u));  // 004C95D5 mov byte ptr [esp+0x28], 0x01
        if (ua >= ub) {  // 004C95DA jb 0x004C95F1
            c.eax = c.esi + 0x4u;  // 004C95DC lea eax, [esi+0x04]
            Push(c, c.eax);  // 004C95DF push eax
            c.ecx = c.esi + 0x1u;  // 004C95E0 lea ecx, [esi+0x01]
            Push(c, c.ecx);  // 004C95E3 push ecx
            c.ecx = c.esp + 0x1Cu;  // 004C95E4 lea ecx, [esp+0x1C]
            CallAt(c, 0x0045C4A0, 0x004C95ED);  // 004C95E8 call 0x0045C4A0
            c.ebp = R32(c.esp + 0x14u);  // 004C95ED mov ebp, [esp+0x14]
        }
        Push(c, c.ecx);  // 004C95F1 push ecx
        c.edx = c.esp + 0x34u;  // 004C95F2 lea edx, [esp+0x34]
        c.ecx = c.esp;  // 004C95F6 mov ecx, esp
        W32(c.esp + 0x14u, c.esp);  // 004C95F8 mov [esp+0x14], esp
        Push(c, c.edx);  // 004C95FC push edx
        CallAt(c, 0x0011D5E0, 0x004C9602);  // 004C95FD call 0x0011D5E0
        c.eax = R32(c.ebp + c.esi * 4);  // 004C9602 mov eax, [ebp+esi*4]
        Push(c, c.eax);  // 004C9606 push eax
        CallAt(c, R32(0x922B14u), 0x004C960D);  // 004C9607 call [0x00922B14]
        c.esp = c.esp + 0x8u;  // 004C960D add esp, 0x08
        c.ecx = c.esp + 0x30u;  // 004C9610 lea ecx, [esp+0x30]
        W8(c.esp + 0x28u, uint8_t(0x0u));  // 004C9614 mov byte ptr [esp+0x28], 0x00
        CallAt(c, 0x0011D640, 0x004C961E);  // 004C9619 call 0x0011D640
        if (c.esi >= R32(c.esp + 0x1Cu)) {  // 004C9622 jb 0x004C9639
            c.ecx = c.esi + 0x4u;  // 004C9624 lea ecx, [esi+0x04]
            Push(c, c.ecx);  // 004C9627 push ecx
            c.edx = c.esi + 0x1u;  // 004C9628 lea edx, [esi+0x01]
            Push(c, c.edx);  // 004C962B push edx
            c.ecx = c.esp + 0x1Cu;  // 004C962C lea ecx, [esp+0x1C]
            CallAt(c, 0x0045C4A0, 0x004C9635);  // 004C9630 call 0x0045C4A0
            c.ebp = R32(c.esp + 0x14u);  // 004C9635 mov ebp, [esp+0x14]
        }
        c.eax = R32(c.ebp + c.esi * 4);  // 004C9639 mov eax, [ebp+esi*4]
        Push(c, c.ebx);  // 004C963D push ebx
        Push(c, 0xE087BE85u);  // 004C963E push 0xE087BE85
        Push(c, c.eax);  // 004C9643 push eax
        CallAt(c, R32(0x92298Cu), 0x004C964A);  // 004C9644 call [0x0092298C]
        c.eax = R32(c.esp + 0x28u);  // 004C964A mov eax, [esp+0x28]
        c.esp = c.esp + 0xCu;  // 004C964E add esp, 0x0C
        if (c.esi >= c.eax) {  // 004C9653 jb 0x004C966A
            c.ecx = c.esi + 0x4u;  // 004C9655 lea ecx, [esi+0x04]
            Push(c, c.ecx);  // 004C9658 push ecx
            c.edx = c.esi + 0x1u;  // 004C9659 lea edx, [esi+0x01]
            Push(c, c.edx);  // 004C965C push edx
            c.ecx = c.esp + 0x1Cu;  // 004C965D lea ecx, [esp+0x1C]
            CallAt(c, 0x0045C4A0, 0x004C9666);  // 004C9661 call 0x0045C4A0
            c.ebp = R32(c.esp + 0x14u);  // 004C9666 mov ebp, [esp+0x14]
        }
        c.ecx = R32(c.esp + 0x34u);  // 004C966A mov ecx, [esp+0x34]
        c.edx = R32(c.ebp + c.esi * 4);  // 004C966E mov edx, [ebp+esi*4]
        Push(c, c.ecx);  // 004C9672 push ecx
        c.eax = c.ebp + c.esi * 4;  // 004C9673 lea eax, [ebp+esi*4]
        Push(c, 0xE1453A61u);  // 004C9677 push 0xE1453A61
        Push(c, c.edx);  // 004C967C push edx
        CallAt(c, R32(0x92298Cu), 0x004C9683);  // 004C967D call [0x0092298C]
        c.esp = c.esp + 0xCu;  // 004C9683 add esp, 0x0C
    }
    ua = c.ebp;
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 004C9688 mov dword ptr [esp+0x28], 0xFFFFFFFF
    if (ua != 0) {  // 004C9690 jz 0x004C969B
        Push(c, c.ebp);  // 004C9692 push ebp
        CallAt(c, 0x002F5E10, 0x004C9698);  // 004C9693 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004C9698 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x20u);  // 004C969B mov ecx, [esp+0x20]
    c.edi = Pop(c);  // 004C969F pop edi
    c.esi = Pop(c);  // 004C96A0 pop esi
    c.ebp = Pop(c);  // 004C96A1 pop ebp
    W32(c.fs_base, c.ecx);  // 004C96A2 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004C96A9 pop ebx
    c.esp = c.esp + 0x1Cu;  // 004C96AA add esp, 0x1C
    return Ret(c);  // 004C96AD ret
}

// BroLvl_tunisia_ArrayCopyLoopA (004C96F0): an array copied (PtrVector_Assign_PROLOGUE_45C270) and walked; calls DynArray_Resize, PtrVector_Assign_PROLOGUE_45C270, Scr_Free; a loop; an SEH frame
void BroLvl_tunisia_ArrayCopyLoopA(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 004C96F0 push 0xFFFFFFFF
    Push(c, 0x344A00u);  // 004C96F2 push 0x344A00
    c.eax = R32(c.fs_base);  // 004C96F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004C96FD push eax
    W32(c.fs_base, c.esp);  // 004C96FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 004C9705 sub esp, 0x10
    Push(c, c.ebp);  // 004C9708 push ebp
    Push(c, c.esi);  // 004C9709 push esi
    c.ebp = 0u;  // 004C970A xor ebp, ebp
    Push(c, c.edi);  // 004C970C push edi
    W32(c.esp + 0xCu, c.ebp);  // 004C970D mov [esp+0x0C], ebp
    c.esi = 0x1u;  // 004C9711 mov esi, 0x01
    W32(c.esp + 0x24u, c.esi);  // 004C9716 mov [esp+0x24], esi
    W32(c.esp + 0x10u, c.ebp);  // 004C971A mov [esp+0x10], ebp
    W32(c.esp + 0x14u, c.ebp);  // 004C971E mov [esp+0x14], ebp
    W32(c.esp + 0x18u, c.ebp);  // 004C9722 mov [esp+0x18], ebp
    Push(c, 0x4u);  // 004C9726 push 0x04
    Push(c, c.esi);  // 004C9728 push esi
    c.ecx = c.esp + 0x18u;  // 004C9729 lea ecx, [esp+0x18]
    W8(c.esp + 0x2Cu, uint8_t(0x2u));  // 004C972D mov byte ptr [esp+0x2C], 0x02
    CallAt(c, 0x00015A90, 0x004C9737);  // 004C9732 call 0x00015A90
    c.eax = R32(c.esp + 0x3Cu);  // 004C9737 mov eax, [esp+0x3C]
    c.edi = R32(c.esp + 0x10u);  // 004C973B mov edi, [esp+0x10]
    W32(c.edi, c.eax);  // 004C973F mov [edi], eax
    if (R32(c.esp + 0x34u) == c.ebp) goto loc_004C97EF;  // 004C9745 jz 0x004C97EF
    c.ecx = R32(c.esp + 0x38u);  // 004C974B mov ecx, [esp+0x38]
    c.eax = 0u;  // 004C974F xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 004C9753 setnle al
    if (c.eax == c.ebp) goto loc_004C97EF;  // 004C9758 jz 0x004C97EF
    c.edi = 0u;  // 004C975E xor edi, edi
    Push(c, c.ebx);  // 004C9760 push ebx
loc_004C9761:
    c.ebx = c.esi - 0x1u;  // 004C9761 lea ebx, [esi-0x01]
    if (c.ebx < c.ecx) {  // 004C9766 jnb 0x004C9771
        c.edx = R32(c.esp + 0x34u);  // 004C9768 mov edx, [esp+0x34]
        c.eax = c.edi + c.edx * 1;  // 004C976C lea eax, [edi+edx*1]
        goto loc_004C978A;  // 004C976F jmp 0x004C978A
    }
    c.eax = c.esi + 0x3u;  // 004C9771 lea eax, [esi+0x03]
    Push(c, c.eax);  // 004C9774 push eax
    Push(c, c.esi);  // 004C9775 push esi
    c.ecx = c.esp + 0x3Cu;  // 004C9776 lea ecx, [esp+0x3C]
    CallAt(c, 0x00015A90, 0x004C977F);  // 004C977A call 0x00015A90
    c.ecx = R32(c.esp + 0x34u);  // 004C977F mov ecx, [esp+0x34]
    c.eax = c.edi + c.ecx * 1;  // 004C9783 lea eax, [edi+ecx*1]
    c.ecx = R32(c.esp + 0x3Cu);  // 004C9786 mov ecx, [esp+0x3C]
loc_004C978A:
    c.edx = R32(c.esp + 0x40u);  // 004C978A mov edx, [esp+0x40]
    if (c.edx == R32(c.eax)) goto loc_004C97D4;  // 004C9790 jz 0x004C97D4
    if (c.ebx < c.ecx) {  // 004C9794 jnb 0x004C979A
        c.ebp = c.eax;  // 004C9796 mov ebp, eax
        goto loc_004C97AF;  // 004C9798 jmp 0x004C97AF
    }
    c.eax = c.esi + 0x3u;  // 004C979A lea eax, [esi+0x03]
    Push(c, c.eax);  // 004C979D push eax
    Push(c, c.esi);  // 004C979E push esi
    c.ecx = c.esp + 0x3Cu;  // 004C979F lea ecx, [esp+0x3C]
    CallAt(c, 0x00015A90, 0x004C97A8);  // 004C97A3 call 0x00015A90
    c.ecx = R32(c.esp + 0x34u);  // 004C97A8 mov ecx, [esp+0x34]
    c.ebp = c.edi + c.ecx * 1;  // 004C97AC lea ebp, [edi+ecx*1]
loc_004C97AF:
    c.eax = R32(c.esp + 0x1Cu);  // 004C97AF mov eax, [esp+0x1C]
    c.edx = c.eax + 0x4u;  // 004C97B3 lea edx, [eax+0x04]
    c.ebx = c.eax;  // 004C97B6 mov ebx, eax
    Push(c, c.edx);  // 004C97B8 push edx
    c.eax = c.eax + 1u;  // 004C97B9 inc eax
    Push(c, c.eax);  // 004C97BA push eax
    c.ecx = c.esp + 0x1Cu;  // 004C97BB lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x004C97C4);  // 004C97BF call 0x00015A90
    c.eax = R32(c.ebp);  // 004C97C4 mov eax, [ebp]
    c.ecx = R32(c.esp + 0x14u);  // 004C97C7 mov ecx, [esp+0x14]
    W32(c.ecx + c.ebx * 4, c.eax);  // 004C97CB mov [ecx+ebx*4], eax
    c.ecx = R32(c.esp + 0x3Cu);  // 004C97CE mov ecx, [esp+0x3C]
    c.ebp = 0u;  // 004C97D2 xor ebp, ebp
loc_004C97D4:
    c.esi = c.esi + 1u;  // 004C97D4 inc esi
    c.eax = 0u;  // 004C97D5 xor eax, eax
    c.edi = c.edi + 0x4u;  // 004C97D7 add edi, 0x04
    c.edx = c.esi - 0x1u;  // 004C97DA lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 004C97DF setl al
    if (c.eax != c.ebp) goto loc_004C9761;  // 004C97E4 jnz 0x004C9761
    c.edi = R32(c.esp + 0x14u);  // 004C97EA mov edi, [esp+0x14]
    c.ebx = Pop(c);  // 004C97EE pop ebx
loc_004C97EF:
    c.esi = R32(c.esp + 0x2Cu);  // 004C97EF mov esi, [esp+0x2C]
    c.eax = c.esp + 0x10u;  // 004C97F3 lea eax, [esp+0x10]
    Push(c, c.eax);  // 004C97F7 push eax
    c.ecx = c.esi;  // 004C97F8 mov ecx, esi
    W32(c.esi, c.ebp);  // 004C97FA mov [esi], ebp
    W32(c.esi + 0x4u, c.ebp);  // 004C97FC mov [esi+0x04], ebp
    W32(c.esi + 0x8u, c.ebp);  // 004C97FF mov [esi+0x08], ebp
    CallAt(c, 0x0045C270, 0x004C9807);  // 004C9802 call 0x0045C270
    ua = c.edi; ub = c.ebp;
    W32(c.esp + 0xCu, 0x1u);  // 004C9809 mov dword ptr [esp+0x0C], 0x01
    W8(c.esp + 0x24u, uint8_t(0x1u));  // 004C9811 mov byte ptr [esp+0x24], 0x01
    if (ua != ub) {  // 004C9816 jz 0x004C9821
        Push(c, c.edi);  // 004C9818 push edi
        CallAt(c, 0x002F5E10, 0x004C981E);  // 004C9819 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004C981E add esp, 0x04
    }
    c.eax = R32(c.esp + 0x30u);  // 004C9821 mov eax, [esp+0x30]
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x24u, uint8_t(0x0u));  // 004C9827 mov byte ptr [esp+0x24], 0x00
    if (ua != ub) {  // 004C982C jz 0x004C9837
        Push(c, c.eax);  // 004C982E push eax
        CallAt(c, 0x002F5E10, 0x004C9834);  // 004C982F call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004C9834 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x1Cu);  // 004C9837 mov ecx, [esp+0x1C]
    c.edi = Pop(c);  // 004C983B pop edi
    c.eax = c.esi;  // 004C983C mov eax, esi
    c.esi = Pop(c);  // 004C983E pop esi
    c.ebp = Pop(c);  // 004C983F pop ebp
    W32(c.fs_base, c.ecx);  // 004C9840 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 004C9847 add esp, 0x1C
    return Ret(c);  // 004C984A ret
}

// BroLvl_tunisia_ArrayCopyLoopB (004C9850): an array copied (PtrVector_Assign_PROLOGUE_45C270) and walked; calls DynArray_Resize, PtrVector_Assign_PROLOGUE_45C270, Scr_Free; a loop; an SEH frame
void BroLvl_tunisia_ArrayCopyLoopB(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 004C9850 push 0xFFFFFFFF
    Push(c, 0x344A33u);  // 004C9852 push 0x344A33
    c.eax = R32(c.fs_base);  // 004C9857 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004C985D push eax
    W32(c.fs_base, c.esp);  // 004C985E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 004C9865 sub esp, 0x10
    Push(c, c.ebx);  // 004C9868 push ebx
    Push(c, c.ebp);  // 004C9869 push ebp
    Push(c, c.esi);  // 004C986A push esi
    c.ebx = 0u;  // 004C986B xor ebx, ebx
    Push(c, c.edi);  // 004C986D push edi
    W32(c.esp + 0x10u, c.ebx);  // 004C986E mov [esp+0x10], ebx
    W32(c.esp + 0x28u, 0x1u);  // 004C9872 mov dword ptr [esp+0x28], 0x01
    W32(c.esp + 0x14u, c.ebx);  // 004C987A mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.ebx);  // 004C987E mov [esp+0x18], ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 004C9882 mov [esp+0x1C], ebx
    c.ebp = R32(c.esp + 0x3Cu);  // 004C9886 mov ebp, [esp+0x3C]
    c.edi = 0u;  // 004C988A xor edi, edi
    ua = c.ebp; ub = 0x1u;
    W8(c.esp + 0x28u, uint8_t(0x2u));  // 004C988F mov byte ptr [esp+0x28], 0x02
    if (int32_t(ua) <= int32_t(ub)) goto loc_004C9980;  // 004C9894 jle 0x004C9980
    c.eax = 0u;  // 004C989A xor eax, eax
    SetLow8(c.eax, (int32_t(c.ebp) > int32_t(0x1u)) ? 1u : 0u);  // 004C989F setnle al
    if (c.eax == c.ebx) goto loc_004C990B;  // 004C98A4 jz 0x004C990B
    c.esi = 0x2u;  // 004C98A6 mov esi, 0x02
    goto loc_004C98B0;  // 004C98AB jmp 0x004C98B0
loc_004C98B0:
    c.ebx = c.esi - 0x1u;  // 004C98B0 lea ebx, [esi-0x01]
    if (c.ebx >= c.ebp) {  // 004C98B5 jb 0x004C98C9
        c.eax = c.esi + 0x3u;  // 004C98B7 lea eax, [esi+0x03]
        Push(c, c.eax);  // 004C98BA push eax
        Push(c, c.esi);  // 004C98BB push esi
        c.ecx = c.esp + 0x3Cu;  // 004C98BC lea ecx, [esp+0x3C]
        CallAt(c, 0x00015A90, 0x004C98C5);  // 004C98C0 call 0x00015A90
        c.ebp = R32(c.esp + 0x3Cu);  // 004C98C5 mov ebp, [esp+0x3C]
    }
    if (c.edi < R32(c.esp + 0x1Cu)) {  // 004C98CD jnb 0x004C98D8
        c.ecx = R32(c.esp + 0x14u);  // 004C98CF mov ecx, [esp+0x14]
        c.eax = c.ecx + c.edi * 4;  // 004C98D3 lea eax, [ecx+edi*4]
        goto loc_004C98ED;  // 004C98D6 jmp 0x004C98ED
    }
    c.edx = c.esi + 0x2u;  // 004C98D8 lea edx, [esi+0x02]
    Push(c, c.edx);  // 004C98DB push edx
    Push(c, c.ebx);  // 004C98DC push ebx
    c.ecx = c.esp + 0x1Cu;  // 004C98DD lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x004C98E6);  // 004C98E1 call 0x00015A90
    c.eax = R32(c.esp + 0x14u);  // 004C98E6 mov eax, [esp+0x14]
    c.eax = c.eax + c.edi * 4;  // 004C98EA lea eax, [eax+edi*4]
loc_004C98ED:
    c.ecx = R32(c.esp + 0x34u);  // 004C98ED mov ecx, [esp+0x34]
    c.edx = R32(c.ecx + c.edi * 4 + 0x4u);  // 004C98F1 mov edx, [ecx+edi*4+0x04]
    c.edi = c.edi + 1u;  // 004C98F5 inc edi
    c.esi = c.esi + 1u;  // 004C98F6 inc esi
    W32(c.eax, c.edx);  // 004C98F7 mov [eax], edx
    c.ecx = 0u;  // 004C98F9 xor ecx, ecx
    c.eax = c.esi - 0x1u;  // 004C98FB lea eax, [esi-0x01]
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(c.ebp)) ? 1u : 0u);  // 004C9900 setl cl
    c.eax = c.ecx;  // 004C9903 mov eax, ecx
    if (c.eax != 0) goto loc_004C98B0;  // 004C9907 jnz 0x004C98B0
    c.ebx = 0u;  // 004C9909 xor ebx, ebx
loc_004C990B:
    if (c.ebp <= c.ebx) {  // 004C990D jnbe 0x004C991C
        Push(c, 0x4u);  // 004C990F push 0x04
        Push(c, 0x1u);  // 004C9911 push 0x01
        c.ecx = c.esp + 0x3Cu;  // 004C9913 lea ecx, [esp+0x3C]
        CallAt(c, 0x00015A90, 0x004C991C);  // 004C9917 call 0x00015A90
    }
    if (c.edi >= R32(c.esp + 0x1Cu)) {  // 004C9920 jb 0x004C9933
        c.eax = c.edi + 0x4u;  // 004C9922 lea eax, [edi+0x04]
        Push(c, c.eax);  // 004C9925 push eax
        c.ecx = c.edi + 0x1u;  // 004C9926 lea ecx, [edi+0x01]
        Push(c, c.ecx);  // 004C9929 push ecx
        c.ecx = c.esp + 0x1Cu;  // 004C992A lea ecx, [esp+0x1C]
        CallAt(c, 0x00015A90, 0x004C9933);  // 004C992E call 0x00015A90
    }
    c.edx = R32(c.esp + 0x14u);  // 004C9933 mov edx, [esp+0x14]
    c.esi = R32(c.esp + 0x30u);  // 004C9937 mov esi, [esp+0x30]
    c.eax = c.edx + c.edi * 4;  // 004C993B lea eax, [edx+edi*4]
    c.edi = R32(c.esp + 0x34u);  // 004C993E mov edi, [esp+0x34]
    c.ecx = R32(c.edi);  // 004C9942 mov ecx, [edi]
    W32(c.eax, c.ecx);  // 004C9944 mov [eax], ecx
    c.edx = c.esp + 0x14u;  // 004C9946 lea edx, [esp+0x14]
    Push(c, c.edx);  // 004C994A push edx
    c.ecx = c.esi;  // 004C994B mov ecx, esi
    W32(c.esi, c.ebx);  // 004C994D mov [esi], ebx
    W32(c.esi + 0x4u, c.ebx);  // 004C994F mov [esi+0x04], ebx
    W32(c.esi + 0x8u, c.ebx);  // 004C9952 mov [esi+0x08], ebx
    CallAt(c, 0x0045C270, 0x004C995A);  // 004C9955 call 0x0045C270
    c.eax = R32(c.esp + 0x14u);  // 004C995A mov eax, [esp+0x14]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x10u, 0x1u);  // 004C9960 mov dword ptr [esp+0x10], 0x01
    W8(c.esp + 0x28u, uint8_t(0x1u));  // 004C9968 mov byte ptr [esp+0x28], 0x01
    if (ua != ub) {  // 004C996D jz 0x004C9978
        Push(c, c.eax);  // 004C996F push eax
        CallAt(c, 0x002F5E10, 0x004C9975);  // 004C9970 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004C9975 add esp, 0x04
    }
    W8(c.esp + 0x28u, uint8_t(0x0u));  // 004C9978 mov byte ptr [esp+0x28], 0x00
    Push(c, c.edi);  // 004C997D push edi
    goto loc_004C99AE;  // 004C997E jmp 0x004C99AE
loc_004C9980:
    c.esi = R32(c.esp + 0x30u);  // 004C9980 mov esi, [esp+0x30]
    c.eax = c.esp + 0x34u;  // 004C9984 lea eax, [esp+0x34]
    Push(c, c.eax);  // 004C9988 push eax
    c.ecx = c.esi;  // 004C9989 mov ecx, esi
    W32(c.esi, c.ebx);  // 004C998B mov [esi], ebx
    W32(c.esi + 0x4u, c.ebx);  // 004C998D mov [esi+0x04], ebx
    W32(c.esi + 0x8u, c.ebx);  // 004C9990 mov [esi+0x08], ebx
    CallAt(c, 0x0045C270, 0x004C9998);  // 004C9993 call 0x0045C270
    c.eax = R32(c.esp + 0x34u);  // 004C9998 mov eax, [esp+0x34]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x10u, 0x1u);  // 004C999E mov dword ptr [esp+0x10], 0x01
    W8(c.esp + 0x28u, uint8_t(0x0u));  // 004C99A6 mov byte ptr [esp+0x28], 0x00
    if (ua == ub) goto loc_004C99B6;  // 004C99AB jz 0x004C99B6
    Push(c, c.eax);  // 004C99AD push eax
loc_004C99AE:
    CallAt(c, 0x002F5E10, 0x004C99B3);  // 004C99AE call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 004C99B3 add esp, 0x04
loc_004C99B6:
    c.ecx = R32(c.esp + 0x20u);  // 004C99B6 mov ecx, [esp+0x20]
    c.edi = Pop(c);  // 004C99BA pop edi
    c.eax = c.esi;  // 004C99BB mov eax, esi
    c.esi = Pop(c);  // 004C99BD pop esi
    c.ebp = Pop(c);  // 004C99BE pop ebp
    c.ebx = Pop(c);  // 004C99BF pop ebx
    W32(c.fs_base, c.ecx);  // 004C99C0 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 004C99C7 add esp, 0x1C
    return Ret(c);  // 004C99CA ret
}

// BroLvl_tunisia_ArrayCopyLoopB_Loop (004C98AD): a piece of FUN_004c9850 (+0x5D); the loop of BroLvl_tunisia_ArrayCopyLoopB; calls DynArray_Resize, PtrVector_Assign_PROLOGUE_45C270, Scr_Free; a loop
void BroLvl_tunisia_ArrayCopyLoopB_Loop(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = c.ecx;  // 004C98AD lea ecx, [ecx]
loc_004C98B0:
    c.ebx = c.esi - 0x1u;  // 004C98B0 lea ebx, [esi-0x01]
    if (c.ebx >= c.ebp) {  // 004C98B5 jb 0x004C98C9
        c.eax = c.esi + 0x3u;  // 004C98B7 lea eax, [esi+0x03]
        Push(c, c.eax);  // 004C98BA push eax
        Push(c, c.esi);  // 004C98BB push esi
        c.ecx = c.esp + 0x3Cu;  // 004C98BC lea ecx, [esp+0x3C]
        CallAt(c, 0x00015A90, 0x004C98C5);  // 004C98C0 call 0x00015A90
        c.ebp = R32(c.esp + 0x3Cu);  // 004C98C5 mov ebp, [esp+0x3C]
    }
    if (c.edi < R32(c.esp + 0x1Cu)) {  // 004C98CD jnb 0x004C98D8
        c.ecx = R32(c.esp + 0x14u);  // 004C98CF mov ecx, [esp+0x14]
        c.eax = c.ecx + c.edi * 4;  // 004C98D3 lea eax, [ecx+edi*4]
        goto loc_004C98ED;  // 004C98D6 jmp 0x004C98ED
    }
    c.edx = c.esi + 0x2u;  // 004C98D8 lea edx, [esi+0x02]
    Push(c, c.edx);  // 004C98DB push edx
    Push(c, c.ebx);  // 004C98DC push ebx
    c.ecx = c.esp + 0x1Cu;  // 004C98DD lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x004C98E6);  // 004C98E1 call 0x00015A90
    c.eax = R32(c.esp + 0x14u);  // 004C98E6 mov eax, [esp+0x14]
    c.eax = c.eax + c.edi * 4;  // 004C98EA lea eax, [eax+edi*4]
loc_004C98ED:
    c.ecx = R32(c.esp + 0x34u);  // 004C98ED mov ecx, [esp+0x34]
    c.edx = R32(c.ecx + c.edi * 4 + 0x4u);  // 004C98F1 mov edx, [ecx+edi*4+0x04]
    c.edi = c.edi + 1u;  // 004C98F5 inc edi
    c.esi = c.esi + 1u;  // 004C98F6 inc esi
    W32(c.eax, c.edx);  // 004C98F7 mov [eax], edx
    c.ecx = 0u;  // 004C98F9 xor ecx, ecx
    c.eax = c.esi - 0x1u;  // 004C98FB lea eax, [esi-0x01]
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(c.ebp)) ? 1u : 0u);  // 004C9900 setl cl
    c.eax = c.ecx;  // 004C9903 mov eax, ecx
    if (c.eax != 0) goto loc_004C98B0;  // 004C9907 jnz 0x004C98B0
    c.ebx = 0u;  // 004C9909 xor ebx, ebx
    if (c.ebp <= c.ebx) {  // 004C990D jnbe 0x004C991C
        Push(c, 0x4u);  // 004C990F push 0x04
        Push(c, 0x1u);  // 004C9911 push 0x01
        c.ecx = c.esp + 0x3Cu;  // 004C9913 lea ecx, [esp+0x3C]
        CallAt(c, 0x00015A90, 0x004C991C);  // 004C9917 call 0x00015A90
    }
    if (c.edi >= R32(c.esp + 0x1Cu)) {  // 004C9920 jb 0x004C9933
        c.eax = c.edi + 0x4u;  // 004C9922 lea eax, [edi+0x04]
        Push(c, c.eax);  // 004C9925 push eax
        c.ecx = c.edi + 0x1u;  // 004C9926 lea ecx, [edi+0x01]
        Push(c, c.ecx);  // 004C9929 push ecx
        c.ecx = c.esp + 0x1Cu;  // 004C992A lea ecx, [esp+0x1C]
        CallAt(c, 0x00015A90, 0x004C9933);  // 004C992E call 0x00015A90
    }
    c.edx = R32(c.esp + 0x14u);  // 004C9933 mov edx, [esp+0x14]
    c.esi = R32(c.esp + 0x30u);  // 004C9937 mov esi, [esp+0x30]
    c.eax = c.edx + c.edi * 4;  // 004C993B lea eax, [edx+edi*4]
    c.edi = R32(c.esp + 0x34u);  // 004C993E mov edi, [esp+0x34]
    c.ecx = R32(c.edi);  // 004C9942 mov ecx, [edi]
    W32(c.eax, c.ecx);  // 004C9944 mov [eax], ecx
    c.edx = c.esp + 0x14u;  // 004C9946 lea edx, [esp+0x14]
    Push(c, c.edx);  // 004C994A push edx
    c.ecx = c.esi;  // 004C994B mov ecx, esi
    W32(c.esi, c.ebx);  // 004C994D mov [esi], ebx
    W32(c.esi + 0x4u, c.ebx);  // 004C994F mov [esi+0x04], ebx
    W32(c.esi + 0x8u, c.ebx);  // 004C9952 mov [esi+0x08], ebx
    CallAt(c, 0x0045C270, 0x004C995A);  // 004C9955 call 0x0045C270
    c.eax = R32(c.esp + 0x14u);  // 004C995A mov eax, [esp+0x14]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x10u, 0x1u);  // 004C9960 mov dword ptr [esp+0x10], 0x01
    W8(c.esp + 0x28u, uint8_t(0x1u));  // 004C9968 mov byte ptr [esp+0x28], 0x01
    if (ua != ub) {  // 004C996D jz 0x004C9978
        Push(c, c.eax);  // 004C996F push eax
        CallAt(c, 0x002F5E10, 0x004C9975);  // 004C9970 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004C9975 add esp, 0x04
    }
    W8(c.esp + 0x28u, uint8_t(0x0u));  // 004C9978 mov byte ptr [esp+0x28], 0x00
    Push(c, c.edi);  // 004C997D push edi
    goto loc_004C99AE;  // 004C997E jmp 0x004C99AE
loc_004C99AE:
    CallAt(c, 0x002F5E10, 0x004C99B3);  // 004C99AE call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 004C99B3 add esp, 0x04
    c.ecx = R32(c.esp + 0x20u);  // 004C99B6 mov ecx, [esp+0x20]
    c.edi = Pop(c);  // 004C99BA pop edi
    c.eax = c.esi;  // 004C99BB mov eax, esi
    c.esi = Pop(c);  // 004C99BD pop esi
    c.ebp = Pop(c);  // 004C99BE pop ebp
    c.ebx = Pop(c);  // 004C99BF pop ebx
    W32(c.fs_base, c.ecx);  // 004C99C0 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 004C99C7 add esp, 0x1C
    return Ret(c);  // 004C99CA ret
}

// BroLvl_tunisia_SetupArrayFieldA22FA6BA (004C99D0): for each entity of an array with field 0xA22FA6BA, FUN_004c6aa0 and its key table pointer field and field 0xD510F90E set; calls DynArray_Resize, ScrField_ha22fa6ba, FUN_004c6aa0, ScrIface_Jump9E8, ScriptKeyTable_Find, BroLvl_prologue_KeyTable_SetFromPtr, ScrField_D510F90E_TUNISIA; the script interface's 0x922214; a loop
void BroLvl_tunisia_SetupArrayFieldA22FA6BA(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0xCu;  // 004C99D0 sub esp, 0x0C
    Push(c, c.ebx);  // 004C99D3 push ebx
    Push(c, c.ebp);  // 004C99D4 push ebp
    Push(c, c.esi);  // 004C99D5 push esi
    c.esi = R32(c.esp + 0x24u);  // 004C99D6 mov esi, [esp+0x24]
    c.eax = R32(c.esi + 0x8u);  // 004C99DA mov eax, [esi+0x08]
    c.ecx = 0u;  // 004C99DD xor ecx, ecx
    c.ebx = 0u;  // 004C99DF xor ebx, ebx
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 004C99E3 setnle cl
    Push(c, c.edi);  // 004C99E6 push edi
    if (c.ecx == 0) goto loc_004C9AF3;  // 004C99E9 jz 0x004C9AF3
    c.ebp = 0x1u;  // 004C99EF mov ebp, 0x01
    W32(c.esp + 0x28u, c.ebp);  // 004C99F4 mov [esp+0x28], ebp
loc_004C99FA:
    if (c.ebx < c.eax) goto loc_004C9A08;  // 004C99FA jb 0x004C9A08 (flags of cmp ebx, eax at 004C99F8 or 004C9AE7)
    c.eax = c.ebp + 0x3u;  // 004C99FC lea eax, [ebp+0x03]
    Push(c, c.eax);  // 004C99FF push eax
    Push(c, c.ebp);  // 004C9A00 push ebp
    c.ecx = c.esi;  // 004C9A01 mov ecx, esi
    CallAt(c, 0x00015A90, 0x004C9A08);  // 004C9A03 call 0x00015A90
loc_004C9A08:
    c.eax = R32(c.esi);  // 004C9A08 mov eax, [esi]
    c.edi = c.ebx * 4;  // 004C9A0A lea edi, [ebx*4]
    c.ecx = R32(c.eax + c.edi * 1);  // 004C9A11 mov ecx, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 004C9A14 add eax, edi
    Push(c, c.ecx);  // 004C9A16 push ecx
    CallAt(c, R32(0x922214u), 0x004C9A1D);  // 004C9A17 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004C9A1D add esp, 0x04
    if (c.eax != 0) {  // 004C9A22 jz 0x004C9AE2
        c.edx = R32(c.esp + 0x24u);  // 004C9A28 mov edx, [esp+0x24]
        Push(c, c.ecx);  // 004C9A2C push ecx
        c.eax = c.esp;  // 004C9A2D mov eax, esp
        W32(c.eax, c.edx);  // 004C9A2F mov [eax], edx
        CallAt(c, 0x00129ED0, 0x004C9A36);  // 004C9A31 call 0x00129ED0
        c.ebp = c.eax;  // 004C9A36 mov ebp, eax
        c.eax = R32(c.esi + 0x8u);  // 004C9A38 mov eax, [esi+0x08]
        c.esp = c.esp + 0x4u;  // 004C9A3B add esp, 0x04
        if (c.ebx >= c.eax) {  // 004C9A40 jb 0x004C9A52
            c.eax = R32(c.esp + 0x28u);  // 004C9A42 mov eax, [esp+0x28]
            c.ecx = c.eax + 0x3u;  // 004C9A46 lea ecx, [eax+0x03]
            Push(c, c.ecx);  // 004C9A49 push ecx
            Push(c, c.eax);  // 004C9A4A push eax
            c.ecx = c.esi;  // 004C9A4B mov ecx, esi
            CallAt(c, 0x00015A90, 0x004C9A52);  // 004C9A4D call 0x00015A90
        }
        c.edx = R32(c.ebp);  // 004C9A52 mov edx, [ebp]
        c.eax = R32(c.esi);  // 004C9A55 mov eax, [esi]
        c.ebp = R32(c.esp + 0x24u);  // 004C9A57 mov ebp, [esp+0x24]
        Push(c, c.edx);  // 004C9A5B push edx
        Push(c, c.ecx);  // 004C9A5C push ecx
        c.eax = c.eax + c.edi;  // 004C9A5D add eax, edi
        c.eax = R32(c.eax);  // 004C9A5F mov eax, [eax]
        c.ecx = c.esp;  // 004C9A61 mov ecx, esp
        W32(c.ecx, c.eax);  // 004C9A63 mov [ecx], eax
        Push(c, c.ecx);  // 004C9A65 push ecx
        c.eax = c.esp;  // 004C9A66 mov eax, esp
        Push(c, c.ecx);  // 004C9A68 push ecx
        W32(c.eax, c.ebp);  // 004C9A69 mov [eax], ebp
        c.eax = c.esp;  // 004C9A6B mov eax, esp
        c.ecx = c.esp + 0x28u;  // 004C9A6D lea ecx, [esp+0x28]
        Push(c, c.ecx);  // 004C9A71 push ecx
        W32(c.eax, c.ebp);  // 004C9A72 mov [eax], ebp
        CallAt(c, 0x004C6AA0, 0x004C9A79);  // 004C9A74 call 0x004C6AA0
        c.eax = R32(c.eax);  // 004C9A79 mov eax, [eax]
        c.esp = c.esp + 0x14u;  // 004C9A7B add esp, 0x14
        ua = c.eax;
        W32(c.esp + 0x14u, c.eax);  // 004C9A80 mov [esp+0x14], eax
        if (ua != 0) {  // 004C9A84 jz 0x004C9ADE
            if (c.ebx >= R32(c.esi + 0x8u)) {  // 004C9A89 jb 0x004C9A9B
                c.eax = R32(c.esp + 0x28u);  // 004C9A8B mov eax, [esp+0x28]
                c.edx = c.eax + 0x3u;  // 004C9A8F lea edx, [eax+0x03]
                Push(c, c.edx);  // 004C9A92 push edx
                Push(c, c.eax);  // 004C9A93 push eax
                c.ecx = c.esi;  // 004C9A94 mov ecx, esi
                CallAt(c, 0x00015A90, 0x004C9A9B);  // 004C9A96 call 0x00015A90
            }
            c.eax = R32(c.esi);  // 004C9A9B mov eax, [esi]
            c.eax = c.eax + c.edi;  // 004C9A9D add eax, edi
            c.eax = R32(c.eax);  // 004C9A9F mov eax, [eax]
            Push(c, c.eax);  // 004C9AA1 push eax
            CallAt(c, 0x0011DB20, 0x004C9AA7);  // 004C9AA2 call 0x0011DB20
            c.edi = c.eax;  // 004C9AA7 mov edi, eax
            c.esp = c.esp + 0x4u;  // 004C9AA9 add esp, 0x04
            if (c.edi == 0) {  // 004C9AAE jnz 0x004C9AB5
                c.edi = 0x922E94u;  // 004C9AB0 mov edi, 0x922E94
            }
            Push(c, 0xD510F90Eu);  // 004C9AB5 push 0xD510F90E
            c.ecx = c.edi;  // 004C9ABA mov ecx, edi
            CallAt(c, 0x0011DB70, 0x004C9AC1);  // 004C9ABC call 0x0011DB70
            if (c.eax == 0) {  // 004C9AC3 jnz 0x004C9ADA
                W32(c.esp + 0x10u, c.eax);  // 004C9AC5 mov [esp+0x10], eax
                c.eax = c.esp + 0x10u;  // 004C9AC9 lea eax, [esp+0x10]
                Push(c, c.eax);  // 004C9ACD push eax
                Push(c, 0xD510F90Eu);  // 004C9ACE push 0xD510F90E
                c.ecx = c.edi;  // 004C9AD3 mov ecx, edi
                CallAt(c, 0x00458E10, 0x004C9ADA);  // 004C9AD5 call 0x00458E10
            }
            if (R32(c.eax) != c.ebp) goto loc_004C9B4A;  // 004C9ADC jnz 0x004C9B4A
        }
        c.ebp = R32(c.esp + 0x28u);  // 004C9ADE mov ebp, [esp+0x28]
    }
    c.eax = R32(c.esi + 0x8u);  // 004C9AE2 mov eax, [esi+0x08]
    c.ebx = c.ebx + 1u;  // 004C9AE5 inc ebx
    c.ebp = c.ebp + 1u;  // 004C9AE6 inc ebp
    ua = c.ebx; ub = c.eax;
    W32(c.esp + 0x28u, c.ebp);  // 004C9AE9 mov [esp+0x28], ebp
    if (int32_t(ua) < int32_t(ub)) goto loc_004C99FA;  // 004C9AED jl 0x004C99FA
loc_004C9AF3:
    c.edx = R32(c.esp + 0x24u);  // 004C9AF3 mov edx, [esp+0x24]
    Push(c, c.edx);  // 004C9AF7 push edx
    CallAt(c, 0x0011DB20, 0x004C9AFD);  // 004C9AF8 call 0x0011DB20
    c.esi = c.eax;  // 004C9AFD mov esi, eax
    c.esp = c.esp + 0x4u;  // 004C9AFF add esp, 0x04
    if (c.esi == 0) {  // 004C9B04 jnz 0x004C9B0B
        c.esi = 0x922E94u;  // 004C9B06 mov esi, 0x922E94
    }
    Push(c, 0xD510F90Eu);  // 004C9B0B push 0xD510F90E
    c.ecx = c.esi;  // 004C9B10 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004C9B17);  // 004C9B12 call 0x0011DB70
    if (c.eax == 0) {  // 004C9B19 jnz 0x004C9B30
        W32(c.esp + 0x28u, c.eax);  // 004C9B1B mov [esp+0x28], eax
        c.eax = c.esp + 0x28u;  // 004C9B1F lea eax, [esp+0x28]
        Push(c, c.eax);  // 004C9B23 push eax
        Push(c, 0xD510F90Eu);  // 004C9B24 push 0xD510F90E
        c.ecx = c.esi;  // 004C9B29 mov ecx, esi
        CallAt(c, 0x00458E10, 0x004C9B30);  // 004C9B2B call 0x00458E10
    }
    c.ecx = R32(0x922E84u);  // 004C9B30 mov ecx, [0x00922E84]
    W32(c.eax, c.ecx);  // 004C9B36 mov [eax], ecx
    c.eax = R32(c.esp + 0x20u);  // 004C9B38 mov eax, [esp+0x20]
    W32(c.eax, 0x0u);  // 004C9B3C mov dword ptr [eax], 0x00
    c.edi = Pop(c);  // 004C9B42 pop edi
    c.esi = Pop(c);  // 004C9B43 pop esi
    c.ebp = Pop(c);  // 004C9B44 pop ebp
    c.ebx = Pop(c);  // 004C9B45 pop ebx
    c.esp = c.esp + 0xCu;  // 004C9B46 add esp, 0x0C
    return Ret(c);  // 004C9B49 ret
loc_004C9B4A:
    if (c.ebx >= R32(c.esi + 0x8u)) {  // 004C9B4D jb 0x004C9B5E
        c.edx = c.ebx + 0x4u;  // 004C9B4F lea edx, [ebx+0x04]
        Push(c, c.edx);  // 004C9B52 push edx
        c.eax = c.ebx + 0x1u;  // 004C9B53 lea eax, [ebx+0x01]
        Push(c, c.eax);  // 004C9B56 push eax
        c.ecx = c.esi;  // 004C9B57 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004C9B5E);  // 004C9B59 call 0x00015A90
    }
    c.ecx = R32(c.esi);  // 004C9B5E mov ecx, [esi]
    Push(c, c.ecx);  // 004C9B60 push ecx
    c.eax = c.esp;  // 004C9B61 mov eax, esp
    c.ebx = c.ecx + c.ebx * 4;  // 004C9B63 lea ebx, [ecx+ebx*4]
    W32(c.eax, c.ebp);  // 004C9B66 mov [eax], ebp
    CallAt(c, 0x004BAB80, 0x004C9B6D);  // 004C9B68 call 0x004BAB80
    c.edx = R32(c.ebx);  // 004C9B6D mov edx, [ebx]
    c.ecx = R32(c.esp + 0x18u);  // 004C9B6F mov ecx, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 004C9B73 add esp, 0x04
    c.edi = Pop(c);  // 004C9B76 pop edi
    c.esi = Pop(c);  // 004C9B77 pop esi
    W32(c.eax, c.edx);  // 004C9B78 mov [eax], edx
    c.eax = R32(c.esp + 0x18u);  // 004C9B7A mov eax, [esp+0x18]
    c.ebp = Pop(c);  // 004C9B7E pop ebp
    W32(c.eax, c.ecx);  // 004C9B7F mov [eax], ecx
    c.ebx = Pop(c);  // 004C9B81 pop ebx
    c.esp = c.esp + 0xCu;  // 004C9B82 add esp, 0x0C
    return Ret(c);  // 004C9B85 ret
}

// BroLvl_tunisia_SetupCrossroadsStart (004C9D00): the texts targetname, m13_crossroads_1_start, m13_crossroads_2_start, tunisia_utility::CommendPlayer, crossroads_start; calls ScriptString_FromText, ScriptString_Release, DynArray_Resize, BroScr_VehicleInit_PanzerIV_2, Scr_HashName, Scr_StartThread_ent_ptrvec_ORAN; the script interface's 0x9221D0, 0x922B94, 0x92287C, 0x9221BC, 0x9221C4; an SEH frame
void BroLvl_tunisia_SetupCrossroadsStart(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004C9D00 push 0xFFFFFFFF
    Push(c, 0x344A65u);  // 004C9D02 push 0x344A65
    c.eax = R32(c.fs_base);  // 004C9D07 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004C9D0D push eax
    W32(c.fs_base, c.esp);  // 004C9D0E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 004C9D15 sub esp, 0x14
    Push(c, c.ebx);  // 004C9D18 push ebx
    Push(c, c.esi);  // 004C9D19 push esi
    Push(c, 0x82DDA8u);  // 004C9D1A push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 004C9D1F lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x004C9D28);  // 004C9D23 call 0x0011EB50
    Push(c, 0x7FE998u);  // 004C9D28 push 0x7FE998
    c.ecx = c.esp + 0xCu;  // 004C9D2D lea ecx, [esp+0x0C]
    W32(c.esp + 0x28u, 0x0u);  // 004C9D31 mov dword ptr [esp+0x28], 0x00
    CallAt(c, 0x0011EB50, 0x004C9D3E);  // 004C9D39 call 0x0011EB50
    Push(c, 0x0u);  // 004C9D3E push 0x00
    Push(c, 0x0u);  // 004C9D40 push 0x00
    c.eax = c.esp + 0x14u;  // 004C9D42 lea eax, [esp+0x14]
    Push(c, c.eax);  // 004C9D46 push eax
    c.ecx = c.esp + 0x14u;  // 004C9D47 lea ecx, [esp+0x14]
    c.ebx = 0x1u;  // 004C9D4B mov ebx, 0x01
    Push(c, c.ecx);  // 004C9D50 push ecx
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 004C9D51 mov byte ptr [esp+0x34], bl
    CallAt(c, R32(0x9221D0u), 0x004C9D5B);  // 004C9D55 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 004C9D5B add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 004C9D5E lea ecx, [esp+0x08]
    W32(c.esp + 0x14u, c.eax);  // 004C9D62 mov [esp+0x14], eax
    W8(c.esp + 0x24u, uint8_t(0x0u));  // 004C9D66 mov byte ptr [esp+0x24], 0x00
    CallAt(c, 0x0011D640, 0x004C9D70);  // 004C9D6B call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 004C9D70 lea ecx, [esp+0x0C]
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 004C9D74 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004C9D81);  // 004C9D7C call 0x0011D640
    Push(c, 0x82DDA8u);  // 004C9D81 push 0x82DDA8
    c.ecx = c.esp + 0xCu;  // 004C9D86 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004C9D8F);  // 004C9D8A call 0x0011EB50
    Push(c, 0x7FE980u);  // 004C9D8F push 0x7FE980
    c.ecx = c.esp + 0x10u;  // 004C9D94 lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, 0x2u);  // 004C9D98 mov dword ptr [esp+0x28], 0x02
    CallAt(c, 0x0011EB50, 0x004C9DA5);  // 004C9DA0 call 0x0011EB50
    Push(c, 0x0u);  // 004C9DA5 push 0x00
    Push(c, 0x0u);  // 004C9DA7 push 0x00
    c.edx = c.esp + 0x10u;  // 004C9DA9 lea edx, [esp+0x10]
    Push(c, c.edx);  // 004C9DAD push edx
    c.eax = c.esp + 0x18u;  // 004C9DAE lea eax, [esp+0x18]
    Push(c, c.eax);  // 004C9DB2 push eax
    W8(c.esp + 0x34u, uint8_t(0x3u));  // 004C9DB3 mov byte ptr [esp+0x34], 0x03
    CallAt(c, R32(0x9221D0u), 0x004C9DBE);  // 004C9DB8 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 004C9DBE add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 004C9DC1 lea ecx, [esp+0x0C]
    W32(c.esp + 0x18u, c.eax);  // 004C9DC5 mov [esp+0x18], eax
    W8(c.esp + 0x24u, uint8_t(0x2u));  // 004C9DC9 mov byte ptr [esp+0x24], 0x02
    CallAt(c, 0x0011D640, 0x004C9DD3);  // 004C9DCE call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 004C9DD3 lea ecx, [esp+0x08]
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 004C9DD7 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004C9DE4);  // 004C9DDF call 0x0011D640
    c.esi = R32(0x921D6Cu);  // 004C9DE4 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x8D0u);  // 004C9DEA mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004C9DF0 add esi, 0x8C8
    if (int32_t(c.eax) == 0) {  // 004C9DF8 jnbe 0x004C9E04
        Push(c, 0x4u);  // 004C9DFA push 0x04
        Push(c, c.ebx);  // 004C9DFC push ebx
        c.ecx = c.esi;  // 004C9DFD mov ecx, esi
        CallAt(c, 0x00015A90, 0x004C9E04);  // 004C9DFF call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004C9E04 mov esi, [esi]
    c.ecx = R32(c.esi);  // 004C9E06 mov ecx, [esi]
    Push(c, 0x5DCu);  // 004C9E08 push 0x5DC
    Push(c, c.ecx);  // 004C9E0D push ecx
    CallAt(c, R32(0x922B94u), 0x004C9E14);  // 004C9E0E call [0x00922B94]
    c.esi = R32(0x921D6Cu);  // 004C9E14 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x8D0u);  // 004C9E1A mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004C9E20 add esi, 0x8C8
    c.esp = c.esp + 0x8u;  // 004C9E26 add esp, 0x08
    if (c.eax <= c.ebx) {  // 004C9E2B jnbe 0x004C9E38
        Push(c, 0x5u);  // 004C9E2D push 0x05
        Push(c, 0x2u);  // 004C9E2F push 0x02
        c.ecx = c.esi;  // 004C9E31 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004C9E38);  // 004C9E33 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004C9E38 mov eax, [esi]
    c.edx = R32(c.eax + 0x4u);  // 004C9E3A mov edx, [eax+0x04]
    c.eax = c.eax + 0x4u;  // 004C9E3D add eax, 0x04
    Push(c, 0x5DCu);  // 004C9E40 push 0x5DC
    Push(c, c.edx);  // 004C9E45 push edx
    CallAt(c, R32(0x922B94u), 0x004C9E4C);  // 004C9E46 call [0x00922B94]
    c.esi = R32(0x921D6Cu);  // 004C9E4C mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x8D0u);  // 004C9E52 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004C9E58 add esi, 0x8C8
    c.esp = c.esp + 0x8u;  // 004C9E5E add esp, 0x08
    if (int32_t(c.eax) == 0) {  // 004C9E63 jnbe 0x004C9E6F
        Push(c, 0x4u);  // 004C9E65 push 0x04
        Push(c, c.ebx);  // 004C9E67 push ebx
        c.ecx = c.esi;  // 004C9E68 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004C9E6F);  // 004C9E6A call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004C9E6F mov esi, [esi]
    Push(c, c.ecx);  // 004C9E71 push ecx
    c.ecx = R32(c.esi);  // 004C9E72 mov ecx, [esi]
    c.eax = c.esp;  // 004C9E74 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 004C9E76 mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 004C9E7A mov [eax], ecx
    CallAt(c, 0x00166B70, 0x004C9E81);  // 004C9E7C call 0x00166B70
    c.esi = R32(0x921D6Cu);  // 004C9E81 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x8D0u);  // 004C9E87 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004C9E8D add esi, 0x8C8
    c.esp = c.esp + 0x4u;  // 004C9E93 add esp, 0x04
    if (c.eax <= c.ebx) {  // 004C9E98 jnbe 0x004C9EA5
        Push(c, 0x5u);  // 004C9E9A push 0x05
        Push(c, 0x2u);  // 004C9E9C push 0x02
        c.ecx = c.esi;  // 004C9E9E mov ecx, esi
        CallAt(c, 0x00015A90, 0x004C9EA5);  // 004C9EA0 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004C9EA5 mov eax, [esi]
    c.edx = R32(c.eax + 0x4u);  // 004C9EA7 mov edx, [eax+0x04]
    Push(c, c.ecx);  // 004C9EAA push ecx
    c.eax = c.eax + 0x4u;  // 004C9EAB add eax, 0x04
    c.ecx = c.esp;  // 004C9EAE mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 004C9EB0 mov [esp+0x10], esp
    W32(c.ecx, c.edx);  // 004C9EB4 mov [ecx], edx
    CallAt(c, 0x00166B70, 0x004C9EBB);  // 004C9EB6 call 0x00166B70
    c.esi = R32(0x921D6Cu);  // 004C9EBB mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x8D0u);  // 004C9EC1 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004C9EC7 add esi, 0x8C8
    c.esp = c.esp + 0x4u;  // 004C9ECD add esp, 0x04
    if (int32_t(c.eax) == 0) {  // 004C9ED2 jnbe 0x004C9EDE
        Push(c, 0x4u);  // 004C9ED4 push 0x04
        Push(c, c.ebx);  // 004C9ED6 push ebx
        c.ecx = c.esi;  // 004C9ED7 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004C9EDE);  // 004C9ED9 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004C9EDE mov esi, [esi]
    c.esi = R32(c.esi);  // 004C9EE0 mov esi, [esi]
    c.eax = c.esp + 0x14u;  // 004C9EE2 lea eax, [esp+0x14]
    Push(c, c.eax);  // 004C9EE6 push eax
    Push(c, c.esi);  // 004C9EE7 push esi
    CallAt(c, R32(0x92287Cu), 0x004C9EEE);  // 004C9EE8 call [0x0092287C]
    c.esi = R32(0x921D6Cu);  // 004C9EEE mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x8D0u);  // 004C9EF4 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004C9EFA add esi, 0x8C8
    c.esp = c.esp + 0x8u;  // 004C9F00 add esp, 0x08
    if (c.eax <= c.ebx) {  // 004C9F05 jnbe 0x004C9F12
        Push(c, 0x5u);  // 004C9F07 push 0x05
        Push(c, 0x2u);  // 004C9F09 push 0x02
        c.ecx = c.esi;  // 004C9F0B mov ecx, esi
        CallAt(c, 0x00015A90, 0x004C9F12);  // 004C9F0D call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004C9F12 mov eax, [esi]
    c.eax = c.eax + 0x4u;  // 004C9F14 add eax, 0x04
    c.eax = R32(c.eax);  // 004C9F17 mov eax, [eax]
    c.ecx = c.esp + 0x18u;  // 004C9F19 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 004C9F1D push ecx
    Push(c, c.eax);  // 004C9F1E push eax
    CallAt(c, R32(0x92287Cu), 0x004C9F25);  // 004C9F1F call [0x0092287C]
    c.esi = R32(0x921D6Cu);  // 004C9F25 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x8D0u);  // 004C9F2B mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004C9F31 add esi, 0x8C8
    c.esp = c.esp + 0x8u;  // 004C9F37 add esp, 0x08
    if (int32_t(c.eax) == 0) {  // 004C9F3C jnbe 0x004C9F48
        Push(c, 0x4u);  // 004C9F3E push 0x04
        Push(c, c.ebx);  // 004C9F40 push ebx
        c.ecx = c.esi;  // 004C9F41 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004C9F48);  // 004C9F43 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004C9F48 mov esi, [esi]
    c.edx = c.esp + 0xCu;  // 004C9F4A lea edx, [esp+0x0C]
    Push(c, 0x7FD610u);  // 004C9F4E push 0x7FD610
    Push(c, c.edx);  // 004C9F53 push edx
    CallAt(c, 0x0011D890, 0x004C9F59);  // 004C9F54 call 0x0011D890
    c.eax = R32(c.eax);  // 004C9F59 mov eax, [eax]
    c.ecx = R32(c.esi);  // 004C9F5B mov ecx, [esi]
    Push(c, c.eax);  // 004C9F5D push eax
    Push(c, 0x6730AE8u);  // 004C9F5E push 0x6730AE8
    Push(c, c.ecx);  // 004C9F63 push ecx
    CallAt(c, R32(0x9221BCu), 0x004C9F6A);  // 004C9F64 call [0x009221BC]
    c.esi = R32(0x921D6Cu);  // 004C9F6A mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x8D0u);  // 004C9F70 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004C9F76 add esi, 0x8C8
    c.esp = c.esp + 0x14u;  // 004C9F7C add esp, 0x14
    if (c.eax <= c.ebx) {  // 004C9F81 jnbe 0x004C9F8E
        Push(c, 0x5u);  // 004C9F83 push 0x05
        Push(c, 0x2u);  // 004C9F85 push 0x02
        c.ecx = c.esi;  // 004C9F87 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004C9F8E);  // 004C9F89 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004C9F8E mov esi, [esi]
    c.eax = c.esp + 0xCu;  // 004C9F90 lea eax, [esp+0x0C]
    Push(c, 0x7FD610u);  // 004C9F94 push 0x7FD610
    Push(c, c.eax);  // 004C9F99 push eax
    c.esi = c.esi + 0x4u;  // 004C9F9A add esi, 0x04
    CallAt(c, 0x0011D890, 0x004C9FA2);  // 004C9F9D call 0x0011D890
    c.eax = R32(c.eax);  // 004C9FA2 mov eax, [eax]
    c.esi = R32(c.esi);  // 004C9FA4 mov esi, [esi]
    Push(c, c.eax);  // 004C9FA6 push eax
    Push(c, 0x6730AE8u);  // 004C9FA7 push 0x6730AE8
    Push(c, c.esi);  // 004C9FAC push esi
    CallAt(c, R32(0x9221BCu), 0x004C9FB3);  // 004C9FAD call [0x009221BC]
    c.esp = c.esp + 0x14u;  // 004C9FB3 add esp, 0x14
    Push(c, 0x7FE794u);  // 004C9FB6 push 0x7FE794
    c.ecx = c.esp + 0x14u;  // 004C9FBB lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004C9FC4);  // 004C9FBF call 0x0011EB50
    Push(c, 0x0u);  // 004C9FC4 push 0x00
    Push(c, 0x0u);  // 004C9FC6 push 0x00
    Push(c, 0x0u);  // 004C9FC8 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 004C9FCA lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 004C9FCE push 0xD786B4C
    Push(c, c.ecx);  // 004C9FD3 push ecx
    W32(c.esp + 0x38u, 0x4u);  // 004C9FD4 mov dword ptr [esp+0x38], 0x04
    CallAt(c, R32(0x9221C4u), 0x004C9FE2);  // 004C9FDC call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004C9FE2 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 004C9FE5 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 004C9FE9 mov esi, eax
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 004C9FEB mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004C9FF8);  // 004C9FF3 call 0x0011D640
    c.edx = R32(0x921D6Cu);  // 004C9FF8 mov edx, [0x00921D6C]
    c.edx = c.edx + 0x8C8u;  // 004C9FFE add edx, 0x8C8
    Push(c, c.edx);  // 004CA004 push edx
    Push(c, c.ecx);  // 004CA005 push ecx
    c.eax = c.esp;  // 004CA006 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004CA008 mov [esp+0x14], esp
    Push(c, 0x4BF850u);  // 004CA00C push 0x4BF850
    Push(c, 0x0u);  // 004CA011 push 0x00
    Push(c, 0x0u);  // 004CA013 push 0x00
    Push(c, 0x0u);  // 004CA015 push 0x00
    Push(c, 0x0u);  // 004CA017 push 0x00
    W32(c.eax, c.esi);  // 004CA019 mov [eax], esi
    CallAt(c, 0x004B1850, 0x004CA020);  // 004CA01B call 0x004B1850
    c.ecx = R32(c.esp + 0x38u);  // 004CA020 mov ecx, [esp+0x38]
    c.esp = c.esp + 0x1Cu;  // 004CA024 add esp, 0x1C
    c.esi = Pop(c);  // 004CA027 pop esi
    W32(c.fs_base, c.ecx);  // 004CA028 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004CA02F pop ebx
    c.esp = c.esp + 0x20u;  // 004CA030 add esp, 0x20
    return Ret(c);  // 004CA033 ret
}

// BroLvl_tunisia_GatherValidSpawned (004CA3D0): a key table array read, each entry spawned (0x922210) and gathered when valid (BroScr_AppendIfValidEnt); calls DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_GetArray, BroScr_AppendIfValidEnt; the script interface's 0x922210
void BroLvl_tunisia_GatherValidSpawned(X86Context& c) {
    Push(c, c.ebp);  // 004CA3D0 push ebp
    Push(c, c.esi);  // 004CA3D1 push esi
    c.esi = R32(0x921D6Cu);  // 004CA3D2 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004CA3D8 mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004CA3DE add esi, 0x90C
    if (int32_t(c.eax) == 0) {  // 004CA3E6 jnbe 0x004CA3F3
        Push(c, 0x4u);  // 004CA3E8 push 0x04
        Push(c, 0x1u);  // 004CA3EA push 0x01
        c.ecx = c.esi;  // 004CA3EC mov ecx, esi
        CallAt(c, 0x00015A90, 0x004CA3F3);  // 004CA3EE call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004CA3F3 mov esi, [esi]
    c.esi = R32(c.esi);  // 004CA3F5 mov esi, [esi]
    Push(c, c.esi);  // 004CA3F7 push esi
    CallAt(c, R32(0x922210u), 0x004CA3FE);  // 004CA3F8 call [0x00922210]
    c.ebp = R32(c.esp + 0x10u);  // 004CA3FE mov ebp, [esp+0x10]
    c.esp = c.esp + 0x4u;  // 004CA402 add esp, 0x04
    if (c.eax != 0) {  // 004CA407 jz 0x004CA45A
        Push(c, c.ecx);  // 004CA409 push ecx
        c.eax = c.esp;  // 004CA40A mov eax, esp
        W32(c.eax, c.ebp);  // 004CA40C mov [eax], ebp
        c.esi = R32(0x921D6Cu);  // 004CA40E mov esi, [0x00921D6C]
        c.eax = R32(c.esi + 0x914u);  // 004CA414 mov eax, [esi+0x914]
        c.esi = c.esi + 0x90Cu;  // 004CA41A add esi, 0x90C
        if (int32_t(c.eax) == 0) {  // 004CA422 jnbe 0x004CA42F
            Push(c, 0x4u);  // 004CA424 push 0x04
            Push(c, 0x1u);  // 004CA426 push 0x01
            c.ecx = c.esi;  // 004CA428 mov ecx, esi
            CallAt(c, 0x00015A90, 0x004CA42F);  // 004CA42A call 0x00015A90
        }
        c.esi = R32(c.esi);  // 004CA42F mov esi, [esi]
        c.esi = R32(c.esi);  // 004CA431 mov esi, [esi]
        Push(c, c.esi);  // 004CA433 push esi
        CallAt(c, 0x0011DB20, 0x004CA439);  // 004CA434 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 004CA439 add esp, 0x04
        if (c.eax == 0) {  // 004CA43E jnz 0x004CA445
            c.eax = 0x922E94u;  // 004CA440 mov eax, 0x922E94
        }
        Push(c, 0xB527D7F6u);  // 004CA445 push 0xB527D7F6
        c.ecx = c.eax;  // 004CA44A mov ecx, eax
        CallAt(c, 0x0045CD50, 0x004CA451);  // 004CA44C call 0x0045CD50
        Push(c, c.eax);  // 004CA451 push eax
        CallAt(c, 0x001A8840, 0x004CA457);  // 004CA452 call 0x001A8840
        c.esp = c.esp + 0x8u;  // 004CA457 add esp, 0x08
    }
    c.esi = R32(0x921D6Cu);  // 004CA45A mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004CA460 mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004CA466 add esi, 0x90C
    if (c.eax <= 0x1u) {  // 004CA46F jnbe 0x004CA47C
        Push(c, 0x5u);  // 004CA471 push 0x05
        Push(c, 0x2u);  // 004CA473 push 0x02
        c.ecx = c.esi;  // 004CA475 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004CA47C);  // 004CA477 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004CA47C mov eax, [esi]
    c.eax = c.eax + 0x4u;  // 004CA47E add eax, 0x04
    c.eax = R32(c.eax);  // 004CA481 mov eax, [eax]
    Push(c, c.eax);  // 004CA483 push eax
    CallAt(c, R32(0x922210u), 0x004CA48A);  // 004CA484 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004CA48A add esp, 0x04
    if (c.eax != 0) {  // 004CA48F jz 0x004CA4E6
        Push(c, c.ecx);  // 004CA491 push ecx
        c.eax = c.esp;  // 004CA492 mov eax, esp
        W32(c.eax, c.ebp);  // 004CA494 mov [eax], ebp
        c.esi = R32(0x921D6Cu);  // 004CA496 mov esi, [0x00921D6C]
        c.eax = R32(c.esi + 0x914u);  // 004CA49C mov eax, [esi+0x914]
        c.esi = c.esi + 0x90Cu;  // 004CA4A2 add esi, 0x90C
        if (c.eax <= 0x1u) {  // 004CA4AB jnbe 0x004CA4B8
            Push(c, 0x5u);  // 004CA4AD push 0x05
            Push(c, 0x2u);  // 004CA4AF push 0x02
            c.ecx = c.esi;  // 004CA4B1 mov ecx, esi
            CallAt(c, 0x00015A90, 0x004CA4B8);  // 004CA4B3 call 0x00015A90
        }
        c.eax = R32(c.esi);  // 004CA4B8 mov eax, [esi]
        c.eax = c.eax + 0x4u;  // 004CA4BA add eax, 0x04
        c.eax = R32(c.eax);  // 004CA4BD mov eax, [eax]
        Push(c, c.eax);  // 004CA4BF push eax
        CallAt(c, 0x0011DB20, 0x004CA4C5);  // 004CA4C0 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 004CA4C5 add esp, 0x04
        if (c.eax == 0) {  // 004CA4CA jnz 0x004CA4D1
            c.eax = 0x922E94u;  // 004CA4CC mov eax, 0x922E94
        }
        Push(c, 0xB527D7F6u);  // 004CA4D1 push 0xB527D7F6
        c.ecx = c.eax;  // 004CA4D6 mov ecx, eax
        CallAt(c, 0x0045CD50, 0x004CA4DD);  // 004CA4D8 call 0x0045CD50
        Push(c, c.eax);  // 004CA4DD push eax
        CallAt(c, 0x001A8840, 0x004CA4E3);  // 004CA4DE call 0x001A8840
        c.esp = c.esp + 0x8u;  // 004CA4E3 add esp, 0x08
    }
    c.esi = R32(0x921D6Cu);  // 004CA4E6 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004CA4EC mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004CA4F2 add esi, 0x90C
    if (c.eax <= 0x2u) {  // 004CA4FB jnbe 0x004CA508
        Push(c, 0x6u);  // 004CA4FD push 0x06
        Push(c, 0x3u);  // 004CA4FF push 0x03
        c.ecx = c.esi;  // 004CA501 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004CA508);  // 004CA503 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004CA508 mov eax, [esi]
    c.eax = c.eax + 0x8u;  // 004CA50A add eax, 0x08
    c.eax = R32(c.eax);  // 004CA50D mov eax, [eax]
    Push(c, c.eax);  // 004CA50F push eax
    CallAt(c, R32(0x922210u), 0x004CA516);  // 004CA510 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004CA516 add esp, 0x04
    if (c.eax != 0) {  // 004CA51B jz 0x004CA572
        Push(c, c.ecx);  // 004CA51D push ecx
        c.eax = c.esp;  // 004CA51E mov eax, esp
        W32(c.eax, c.ebp);  // 004CA520 mov [eax], ebp
        c.esi = R32(0x921D6Cu);  // 004CA522 mov esi, [0x00921D6C]
        c.eax = R32(c.esi + 0x914u);  // 004CA528 mov eax, [esi+0x914]
        c.esi = c.esi + 0x90Cu;  // 004CA52E add esi, 0x90C
        if (c.eax <= 0x2u) {  // 004CA537 jnbe 0x004CA544
            Push(c, 0x6u);  // 004CA539 push 0x06
            Push(c, 0x3u);  // 004CA53B push 0x03
            c.ecx = c.esi;  // 004CA53D mov ecx, esi
            CallAt(c, 0x00015A90, 0x004CA544);  // 004CA53F call 0x00015A90
        }
        c.eax = R32(c.esi);  // 004CA544 mov eax, [esi]
        c.eax = c.eax + 0x8u;  // 004CA546 add eax, 0x08
        c.eax = R32(c.eax);  // 004CA549 mov eax, [eax]
        Push(c, c.eax);  // 004CA54B push eax
        CallAt(c, 0x0011DB20, 0x004CA551);  // 004CA54C call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 004CA551 add esp, 0x04
        if (c.eax == 0) {  // 004CA556 jnz 0x004CA55D
            c.eax = 0x922E94u;  // 004CA558 mov eax, 0x922E94
        }
        Push(c, 0xB527D7F6u);  // 004CA55D push 0xB527D7F6
        c.ecx = c.eax;  // 004CA562 mov ecx, eax
        CallAt(c, 0x0045CD50, 0x004CA569);  // 004CA564 call 0x0045CD50
        Push(c, c.eax);  // 004CA569 push eax
        CallAt(c, 0x001A8840, 0x004CA56F);  // 004CA56A call 0x001A8840
        c.esp = c.esp + 0x8u;  // 004CA56F add esp, 0x08
    }
    c.esi = Pop(c);  // 004CA572 pop esi
    c.ebp = Pop(c);  // 004CA573 pop ebp
    return Ret(c);  // 004CA574 ret
}

// BroLvl_tunisia_FakeTarget (004CB260): the texts fake_target, script_origin; calls ScrField_2E267BEB_IsDefined_TUNISIA, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, ScrHandle_GetString2C28, ScrField_2E267BEB_TUNISIA, ScriptString_Equals, ScriptString_Release, ScrObj_GetString_B18, ScriptKeyTable_GetArray, PtrArray_RemoveValue, ScrField_IsSet_484FD687, ScrVec_Call22B20, ScrField_Default_484FD687; the script interface's 0x922210, 0x922268; a loop; an SEH frame
void BroLvl_tunisia_FakeTarget(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    Push(c, 0xFFFFFFFFu);  // 004CB260 push 0xFFFFFFFF
    Push(c, 0x344BA0u);  // 004CB262 push 0x344BA0
    c.eax = R32(c.fs_base);  // 004CB267 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004CB26D push eax
    W32(c.fs_base, c.esp);  // 004CB26E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x2Cu;  // 004CB275 sub esp, 0x2C
    Push(c, c.ebx);  // 004CB278 push ebx
    Push(c, c.esi);  // 004CB279 push esi
    Push(c, c.edi);  // 004CB27A push edi
    W32(c.esp + 0x10u, 0x0u);  // 004CB27B mov dword ptr [esp+0x10], 0x00
    c.edi = R32(c.esp + 0x4Cu);  // 004CB283 mov edi, [esp+0x4C]
    Push(c, c.ecx);  // 004CB287 push ecx
    c.eax = c.esp;  // 004CB288 mov eax, esp
    c.esi = c.esp + 0x13u;  // 004CB28A lea esi, [esp+0x13]
    W32(c.esp + 0x1Cu, c.esp);  // 004CB28E mov [esp+0x1C], esp
    W32(c.eax, c.edi);  // 004CB292 mov [eax], edi
    CallAt(c, 0x004BAD90, 0x004CB299);  // 004CB294 call 0x004BAD90
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 004CB299 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 004CB29B add esp, 0x04
    if ((c.ecx & 0xFF) == 0) goto loc_004CB43F;  // 004CB2A0 jz 0x004CB43F
    c.eax = c.esp + 0x18u;  // 004CB2A6 lea eax, [esp+0x18]
    Push(c, c.eax);  // 004CB2AA push eax
    Push(c, c.edi);  // 004CB2AB push edi
    CallAt(c, 0x0011DB20, 0x004CB2B1);  // 004CB2AC call 0x0011DB20
    c.esi = c.eax;  // 004CB2B1 mov esi, eax
    c.esp = c.esp + 0x4u;  // 004CB2B3 add esp, 0x04
    if (c.esi == 0) {  // 004CB2B8 jnz 0x004CB2BF
        c.esi = 0x922E94u;  // 004CB2BA mov esi, 0x922E94
    }
    Push(c, 0x2E267BEBu);  // 004CB2BF push 0x2E267BEB
    c.ecx = c.esi;  // 004CB2C4 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004CB2CB);  // 004CB2C6 call 0x0011DB70
    if (c.eax == 0) {  // 004CB2CD jnz 0x004CB2DC
        Push(c, c.eax);  // 004CB2CF push eax
        Push(c, 0x2E267BEBu);  // 004CB2D0 push 0x2E267BEB
        c.ecx = c.esi;  // 004CB2D5 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x004CB2DC);  // 004CB2D7 call 0x0011EA10
    }
    c.ecx = c.eax;  // 004CB2DC mov ecx, eax
    CallAt(c, 0x0011A0D0, 0x004CB2E3);  // 004CB2DE call 0x0011A0D0
    ua = R32(c.eax); ub = 0x0u;
    c.ebx = 0x1u;  // 004CB2E6 mov ebx, 0x01
    W32(c.esp + 0x40u, 0x0u);  // 004CB2EB mov dword ptr [esp+0x40], 0x00
    W32(c.esp + 0x10u, c.ebx);  // 004CB2F3 mov [esp+0x10], ebx
    if (ua != ub) {  // 004CB2F7 jz 0x004CB33A
        c.ecx = c.esp + 0x14u;  // 004CB2F9 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004CB2FD push ecx
        Push(c, c.ecx);  // 004CB2FE push ecx
        c.eax = c.esp;  // 004CB2FF mov eax, esp
        W32(c.esp + 0x24u, c.esp);  // 004CB301 mov [esp+0x24], esp
        W32(c.eax, c.edi);  // 004CB305 mov [eax], edi
        CallAt(c, 0x004BAD40, 0x004CB30C);  // 004CB307 call 0x004BAD40
        c.esp = c.esp + 0x4u;  // 004CB30C add esp, 0x04
        c.ecx = c.eax;  // 004CB30F mov ecx, eax
        CallAt(c, 0x0011A0D0, 0x004CB316);  // 004CB311 call 0x0011A0D0
        W32(c.esp + 0x40u, c.ebx);  // 004CB316 mov [esp+0x40], ebx
        Push(c, 0x7F7958u);  // 004CB31A push 0x7F7958
        c.ebx = 0x3u;  // 004CB31F mov ebx, 0x03
        Push(c, c.eax);  // 004CB324 push eax
        W32(c.esp + 0x18u, c.ebx);  // 004CB325 mov [esp+0x18], ebx
        CallAt(c, 0x0011D7C0, 0x004CB32E);  // 004CB329 call 0x0011D7C0
        c.esp = c.esp + 0x8u;  // 004CB32E add esp, 0x08
        ua = (c.eax & 0xFF);
        W8(c.esp + 0xFu, uint8_t(0x1u));  // 004CB333 mov byte ptr [esp+0x0F], 0x01
        if (ua != 0) goto loc_004CB33F;  // 004CB338 jnz 0x004CB33F
    }
    W8(c.esp + 0xFu, uint8_t(0x0u));  // 004CB33A mov byte ptr [esp+0x0F], 0x00
loc_004CB33F:
    ua = (c.ebx & 0xFF); ub = 0x2u;
    W32(c.esp + 0x40u, 0x0u);  // 004CB342 mov dword ptr [esp+0x40], 0x00
    if ((ua & ub) != 0) {  // 004CB34A jz 0x004CB35C
        c.ebx = c.ebx & 0xFFFFFFFDu;  // 004CB34C and ebx, 0xFFFFFFFD
        c.ecx = c.esp + 0x14u;  // 004CB34F lea ecx, [esp+0x14]
        W32(c.esp + 0x10u, c.ebx);  // 004CB353 mov [esp+0x10], ebx
        CallAt(c, 0x0011D640, 0x004CB35C);  // 004CB357 call 0x0011D640
    }
    c.esi = c.esi | 0xFFFFFFFFu;  // 004CB35C or esi, 0xFFFFFFFF
    ua = (c.ebx & 0xFF); ub = 0x1u;
    W32(c.esp + 0x40u, c.esi);  // 004CB362 mov [esp+0x40], esi
    if ((ua & ub) != 0) {  // 004CB366 jz 0x004CB374
        c.ecx = c.esp + 0x18u;  // 004CB368 lea ecx, [esp+0x18]
        c.ebx = c.ebx & 0xFFFFFFFEu;  // 004CB36C and ebx, 0xFFFFFFFE
        CallAt(c, 0x0011D640, 0x004CB374);  // 004CB36F call 0x0011D640
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xFu)));  // 004CB374 mov al, byte ptr [esp+0x0F]
    if ((c.eax & 0xFF) != 0) goto loc_004CB4CD;  // 004CB37A jnz 0x004CB4CD
    c.edx = c.esp + 0x18u;  // 004CB380 lea edx, [esp+0x18]
    Push(c, c.edx);  // 004CB384 push edx
    Push(c, c.ecx);  // 004CB385 push ecx
    c.eax = c.esp;  // 004CB386 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 004CB388 mov [esp+0x24], esp
    W32(c.eax, c.edi);  // 004CB38C mov [eax], edi
    CallAt(c, 0x004BAD40, 0x004CB393);  // 004CB38E call 0x004BAD40
    c.esp = c.esp + 0x4u;  // 004CB393 add esp, 0x04
    c.ecx = c.eax;  // 004CB396 mov ecx, eax
    CallAt(c, 0x00119D00, 0x004CB39D);  // 004CB398 call 0x00119D00
    Push(c, 0x83AB88u);  // 004CB39D push 0x83AB88
    c.ebx = c.ebx | 0x4u;  // 004CB3A2 or ebx, 0x04
    Push(c, c.eax);  // 004CB3A5 push eax
    W32(c.esp + 0x48u, 0x2u);  // 004CB3A6 mov dword ptr [esp+0x48], 0x02
    W32(c.esp + 0x18u, c.ebx);  // 004CB3AE mov [esp+0x18], ebx
    CallAt(c, 0x0011D7C0, 0x004CB3B7);  // 004CB3B2 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004CB3B7 add esp, 0x08
    if ((c.eax & 0xFF) == 0) {  // 004CB3BC jnz 0x004CB3E1
        Push(c, c.ecx);  // 004CB3BE push ecx
        c.eax = c.esp;  // 004CB3BF mov eax, esp
        W32(c.esp + 0x20u, c.esp);  // 004CB3C1 mov [esp+0x20], esp
        W32(c.eax, c.edi);  // 004CB3C5 mov [eax], edi
        CallAt(c, 0x004BAD40, 0x004CB3CC);  // 004CB3C7 call 0x004BAD40
        c.eax = R32(c.eax);  // 004CB3CC mov eax, [eax]
        Push(c, c.eax);  // 004CB3CE push eax
        CallAt(c, R32(0x922210u), 0x004CB3D5);  // 004CB3CF call [0x00922210]
        c.esp = c.esp + 0x8u;  // 004CB3D5 add esp, 0x08
        ua = c.eax;
        W8(c.esp + 0xFu, uint8_t(0x1u));  // 004CB3DA mov byte ptr [esp+0x0F], 0x01
        if (ua == 0) goto loc_004CB3E6;  // 004CB3DF jz 0x004CB3E6
    }
    W8(c.esp + 0xFu, uint8_t(0x0u));  // 004CB3E1 mov byte ptr [esp+0x0F], 0x00
loc_004CB3E6:
    ua = (c.ebx & 0xFF); ub = 0x4u;
    W32(c.esp + 0x40u, c.esi);  // 004CB3E9 mov [esp+0x40], esi
    if ((ua & ub) != 0) {  // 004CB3ED jz 0x004CB3F8
        c.ecx = c.esp + 0x18u;  // 004CB3EF lea ecx, [esp+0x18]
        CallAt(c, 0x0011D640, 0x004CB3F8);  // 004CB3F3 call 0x0011D640
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xFu)));  // 004CB3F8 mov al, byte ptr [esp+0x0F]
    Push(c, c.ecx);  // 004CB3FC push ecx
    ua = (c.eax & 0xFF);
    c.eax = c.esp;  // 004CB3FF mov eax, esp
    W32(c.eax, c.edi);  // 004CB401 mov [eax], edi
    if (ua == 0) goto loc_004CB458;  // 004CB403 jz 0x004CB458
    W32(c.esp + 0x50u, c.esp);  // 004CB405 mov [esp+0x50], esp
    CallAt(c, 0x004BAD40, 0x004CB40E);  // 004CB409 call 0x004BAD40
    c.eax = R32(c.eax);  // 004CB40E mov eax, [eax]
    c.ecx = c.esp;  // 004CB410 mov ecx, esp
    W32(c.esp + 0x50u, c.esp);  // 004CB412 mov [esp+0x50], esp
    Push(c, c.edi);  // 004CB416 push edi
    W32(c.ecx, c.eax);  // 004CB417 mov [ecx], eax
    CallAt(c, 0x0011DB20, 0x004CB41E);  // 004CB419 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 004CB41E add esp, 0x04
    if (c.eax == 0) {  // 004CB423 jnz 0x004CB42A
        c.eax = 0x922E94u;  // 004CB425 mov eax, 0x922E94
    }
    Push(c, 0xC5121AEEu);  // 004CB42A push 0xC5121AEE
    c.ecx = c.eax;  // 004CB42F mov ecx, eax
    CallAt(c, 0x0045CD50, 0x004CB436);  // 004CB431 call 0x0045CD50
    Push(c, c.eax);  // 004CB436 push eax
    CallAt(c, 0x0019BA60, 0x004CB43C);  // 004CB437 call 0x0019BA60
    c.esp = c.esp + 0x8u;  // 004CB43C add esp, 0x08
loc_004CB43F:
    c.eax = R32(c.esp + 0x48u);  // 004CB43F mov eax, [esp+0x48]
    W8(c.eax, uint8_t(0x0u));  // 004CB443 mov byte ptr [eax], 0x00
    c.ecx = R32(c.esp + 0x38u);  // 004CB446 mov ecx, [esp+0x38]
    W32(c.fs_base, c.ecx);  // 004CB44A mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 004CB451 pop edi
    c.esi = Pop(c);  // 004CB452 pop esi
    c.ebx = Pop(c);  // 004CB453 pop ebx
    c.esp = c.esp + 0x38u;  // 004CB454 add esp, 0x38
    return Ret(c);  // 004CB457 ret
loc_004CB458:
    c.ecx = c.esp + 0x13u;  // 004CB458 lea ecx, [esp+0x13]
    W32(c.esp + 0x20u, c.esp);  // 004CB45C mov [esp+0x20], esp
    Push(c, c.ecx);  // 004CB460 push ecx
    CallAt(c, 0x0012AB00, 0x004CB466);  // 004CB461 call 0x0012AB00
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 004CB466 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 004CB468 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_004CB4CD;  // 004CB46D jz 0x004CB4CD
    c.edx = c.esp + 0x20u;  // 004CB46F lea edx, [esp+0x20]
    Push(c, c.edx);  // 004CB473 push edx
    Push(c, c.ecx);  // 004CB474 push ecx
    c.eax = c.esp;  // 004CB475 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 004CB477 mov [esp+0x24], esp
    W32(c.eax, c.edi);  // 004CB47B mov [eax], edi
    CallAt(c, 0x004BAD40, 0x004CB482);  // 004CB47D call 0x004BAD40
    c.esi = c.eax;  // 004CB482 mov esi, eax
    c.esp = c.esp + 0x4u;  // 004CB484 add esp, 0x04
    c.eax = c.esp + 0x30u;  // 004CB487 lea eax, [esp+0x30]
    Push(c, c.eax);  // 004CB48B push eax
    c.ecx = c.esp + 0x54u;  // 004CB48C lea ecx, [esp+0x54]
    CallAt(c, 0x00119DA0, 0x004CB495);  // 004CB490 call 0x00119DA0
    c.ecx = c.esi;  // 004CB495 mov ecx, esi
    c.ebx = c.eax;  // 004CB497 mov ebx, eax
    CallAt(c, 0x00119DA0, 0x004CB49E);  // 004CB499 call 0x00119DA0
    Push(c, c.ebx);  // 004CB49E push ebx
    Push(c, c.eax);  // 004CB49F push eax
    CallAt(c, R32(0x922268u), 0x004CB4A6);  // 004CB4A0 call [0x00922268]
    c.esp = c.esp + 0x4u;  // 004CB4A6 add esp, 0x04
    c.eax = c.esp;  // 004CB4A9 mov eax, esp
    FstpF(c, c.esp + 0x50u);  // 004CB4AB fstp [esp+0x50]
    W32(c.esp + 0x20u, c.esp);  // 004CB4AF mov [esp+0x20], esp
    W32(c.eax, c.edi);  // 004CB4B3 mov [eax], edi
    CallAt(c, 0x0012AAC0, 0x004CB4BA);  // 004CB4B5 call 0x0012AAC0
    { uint32_t ea = (uint32_t)(c.eax); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 004CB4BA fild [eax]
    x87_push(c, double(F(c.esp + 0x50u)));  // 004CB4BC fld [esp+0x50]
    c.esp = c.esp + 0x4u;  // 004CB4C0 add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 004CB4C3 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 004CB4C5 fstp st0
    if (da >= db) goto loc_004CB43F;  // 004CB4C7 jnb 0x004CB43F
loc_004CB4CD:
    c.eax = R32(c.esp + 0x48u);  // 004CB4CD mov eax, [esp+0x48]
    c.ecx = R32(c.esp + 0x38u);  // 004CB4D1 mov ecx, [esp+0x38]
    c.edi = Pop(c);  // 004CB4D5 pop edi
    c.esi = Pop(c);  // 004CB4D6 pop esi
    W8(c.eax, uint8_t(0x1u));  // 004CB4D7 mov byte ptr [eax], 0x01
    W32(c.fs_base, c.ecx);  // 004CB4DA mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004CB4E1 pop ebx
    c.esp = c.esp + 0x38u;  // 004CB4E2 add esp, 0x38
    return Ret(c);  // 004CB4E5 ret
}

// BroLvl_tunisia_KeyArrayGoal (004CB4F0): a key table array copied and walked (FUN_004c96f0), valid ones given a goal (0x922B90); calls ScrIface_Jump9E8, ScriptKeyTable_GetArray, PtrVector_Assign_PROLOGUE_45C270, FUN_004c96f0, Scr_Free; the script interface's 0x922214, 0x922B90; an SEH frame
void BroLvl_tunisia_KeyArrayGoal(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 004CB4F0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 004CB4F6 push 0xFFFFFFFF
    Push(c, 0x344BB2u);  // 004CB4F8 push 0x344BB2
    Push(c, c.eax);  // 004CB4FD push eax
    W32(c.fs_base, c.esp);  // 004CB4FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 004CB505 sub esp, 0x10
    Push(c, c.esi);  // 004CB508 push esi
    c.esi = R32(c.esp + 0x28u);  // 004CB509 mov esi, [esp+0x28]
    Push(c, c.esi);  // 004CB50D push esi
    CallAt(c, R32(0x922214u), 0x004CB514);  // 004CB50E call [0x00922214]
    Push(c, c.esi);  // 004CB514 push esi
    CallAt(c, R32(0x922B90u), 0x004CB51B);  // 004CB515 call [0x00922B90]
    c.ecx = 0u;  // 004CB51B xor ecx, ecx
    c.esp = c.esp + 0x8u;  // 004CB51D add esp, 0x08
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 004CB522 setnle cl
    c.eax = c.ecx;  // 004CB525 mov eax, ecx
    if (c.eax == 0) goto loc_004CB5D1;  // 004CB529 jz 0x004CB5D1
    Push(c, c.ecx);  // 004CB52F push ecx
    c.eax = c.esp;  // 004CB530 mov eax, esp
    W32(c.eax, c.esi);  // 004CB532 mov [eax], esi
    c.esi = R32(c.esp + 0x28u);  // 004CB534 mov esi, [esp+0x28]
    W32(c.esp + 0x8u, c.esp);  // 004CB538 mov [esp+0x08], esp
    Push(c, c.esi);  // 004CB53C push esi
    CallAt(c, 0x0011DB20, 0x004CB542);  // 004CB53D call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 004CB542 add esp, 0x04
    if (c.eax == 0) {  // 004CB547 jnz 0x004CB54E
        c.eax = 0x922E94u;  // 004CB549 mov eax, 0x922E94
    }
    Push(c, 0xB527D7F6u);  // 004CB54E push 0xB527D7F6
    c.ecx = c.eax;  // 004CB553 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x004CB55A);  // 004CB555 call 0x0045CD50
    c.esp = c.esp - 0xCu;  // 004CB55A sub esp, 0x0C
    c.ecx = c.esp;  // 004CB55D mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 004CB55F mov [esp+0x14], esp
    Push(c, c.eax);  // 004CB563 push eax
    W32(c.ecx, 0x0u);  // 004CB564 mov dword ptr [ecx], 0x00
    W32(c.ecx + 0x4u, 0x0u);  // 004CB56A mov dword ptr [ecx+0x04], 0x00
    W32(c.ecx + 0x8u, 0x0u);  // 004CB571 mov dword ptr [ecx+0x08], 0x00
    CallAt(c, 0x0045C270, 0x004CB57D);  // 004CB578 call 0x0045C270
    c.edx = c.esp + 0x18u;  // 004CB57D lea edx, [esp+0x18]
    Push(c, c.edx);  // 004CB581 push edx
    CallAt(c, 0x004C96F0, 0x004CB587);  // 004CB582 call 0x004C96F0
    c.esp = c.esp + 0x14u;  // 004CB587 add esp, 0x14
    Push(c, c.eax);  // 004CB58A push eax
    Push(c, c.esi);  // 004CB58B push esi
    W32(c.esp + 0x24u, 0x0u);  // 004CB58C mov dword ptr [esp+0x24], 0x00
    CallAt(c, 0x0011DB20, 0x004CB599);  // 004CB594 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 004CB599 add esp, 0x04
    if (c.eax == 0) {  // 004CB59E jnz 0x004CB5A5
        c.eax = 0x922E94u;  // 004CB5A0 mov eax, 0x922E94
    }
    Push(c, 0xB527D7F6u);  // 004CB5A5 push 0xB527D7F6
    c.ecx = c.eax;  // 004CB5AA mov ecx, eax
    CallAt(c, 0x0045CD50, 0x004CB5B1);  // 004CB5AC call 0x0045CD50
    c.ecx = c.eax;  // 004CB5B1 mov ecx, eax
    CallAt(c, 0x0045C270, 0x004CB5B8);  // 004CB5B3 call 0x0045C270
    c.eax = R32(c.esp + 0x8u);  // 004CB5B8 mov eax, [esp+0x08]
    ua = c.eax;
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 004CB5BE mov dword ptr [esp+0x1C], 0xFFFFFFFF
    if (ua == 0) goto loc_004CB5D1;  // 004CB5C6 jz 0x004CB5D1
    Push(c, c.eax);  // 004CB5C8 push eax
    CallAt(c, 0x002F5E10, 0x004CB5CE);  // 004CB5C9 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 004CB5CE add esp, 0x04
loc_004CB5D1:
    c.ecx = R32(c.esp + 0x14u);  // 004CB5D1 mov ecx, [esp+0x14]
    W32(c.fs_base, c.ecx);  // 004CB5D5 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004CB5DC pop esi
    c.esp = c.esp + 0x1Cu;  // 004CB5DD add esp, 0x1C
    return Ret(c);  // 004CB5E0 ret
}

// BroLvl_tunisia_KeyArrayGoal_Check (004CB5F0): a piece of FUN_004cb4f0 (+0x100); the field 0xB527D7F6 checked; calls ScrField_B527D7F6_IsDefined_TUNISIA
void BroLvl_tunisia_KeyArrayGoal_Check(X86Context& c) {
    Push(c, c.esi);  // 004CB5F0 push esi
    Push(c, c.ecx);  // 004CB5F1 push ecx
    c.ecx = R32(c.esp + 0x10u);  // 004CB5F2 mov ecx, [esp+0x10]
    c.eax = c.esp;  // 004CB5F6 mov eax, esp
    c.esi = c.esp + 0x10u;  // 004CB5F8 lea esi, [esp+0x10]
    W32(c.eax, c.ecx);  // 004CB5FC mov [eax], ecx
    CallAt(c, 0x004C9C90, 0x004CB603);  // 004CB5FE call 0x004C9C90
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 004CB603 mov cl, byte ptr [eax]
    c.eax = R32(c.esp + 0xCu);  // 004CB605 mov eax, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 004CB609 add esp, 0x04
    if ((c.ecx & 0xFF) != 0) {  // 004CB60E jz 0x004CB615
        W8(c.eax, uint8_t(0x1u));  // 004CB610 mov byte ptr [eax], 0x01
        c.esi = Pop(c);  // 004CB613 pop esi
        return Ret(c);  // 004CB614 ret
    }
    W8(c.eax, uint8_t(0x0u));  // 004CB615 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 004CB618 pop esi
    return Ret(c);  // 004CB619 ret
}

// BroLvl_tunisia_FieldB527D7F6Spawn (004CB620): when the field 0xB527D7F6 is defined the key array's entries spawned and positioned (0x922B20, 0x922268), field 0x484FD687 read; calls ScrField_B527D7F6_IsDefined_TUNISIA, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, ScrField_IsSet_484FD687, ScrField_Default_484FD687; the script interface's 0x922214, 0x922210, 0x922B20, 0x922268
void BroLvl_tunisia_FieldB527D7F6Spawn(X86Context& c) {
    double da = 0, db = 0;
    c.esp = c.esp - 0x34u;  // 004CB620 sub esp, 0x34
    Push(c, c.ebx);  // 004CB623 push ebx
    Push(c, c.esi);  // 004CB624 push esi
    c.esi = R32(c.esp + 0x48u);  // 004CB625 mov esi, [esp+0x48]
    Push(c, c.edi);  // 004CB629 push edi
    Push(c, c.esi);  // 004CB62A push esi
    CallAt(c, R32(0x922214u), 0x004CB631);  // 004CB62B call [0x00922214]
    c.edi = R32(c.esp + 0x4Cu);  // 004CB631 mov edi, [esp+0x4C]
    c.esp = c.esp + 0x4u;  // 004CB635 add esp, 0x04
    if (c.eax == 0) {  // 004CB63A jnz 0x004CB6B1
        Push(c, c.ecx);  // 004CB63C push ecx
        c.eax = c.esp;  // 004CB63D mov eax, esp
        c.esi = c.esp + 0x13u;  // 004CB63F lea esi, [esp+0x13]
        W32(c.eax, c.edi);  // 004CB643 mov [eax], edi
        CallAt(c, 0x004C9C90, 0x004CB64A);  // 004CB645 call 0x004C9C90
        SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 004CB64A mov cl, byte ptr [eax]
        c.esp = c.esp + 0x4u;  // 004CB64C add esp, 0x04
        if ((c.ecx & 0xFF) == 0) goto loc_004CB750;  // 004CB651 jz 0x004CB750
        Push(c, c.edi);  // 004CB657 push edi
        CallAt(c, 0x0011DB20, 0x004CB65D);  // 004CB658 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 004CB65D add esp, 0x04
        if (c.eax == 0) {  // 004CB662 jnz 0x004CB669
            c.eax = 0x922E94u;  // 004CB664 mov eax, 0x922E94
        }
        Push(c, 0xB527D7F6u);  // 004CB669 push 0xB527D7F6
        c.ecx = c.eax;  // 004CB66E mov ecx, eax
        CallAt(c, 0x0045CD50, 0x004CB675);  // 004CB670 call 0x0045CD50
        c.esi = c.eax;  // 004CB675 mov esi, eax
        c.eax = R32(c.esi + 0x8u);  // 004CB677 mov eax, [esi+0x08]
        if (int32_t(c.eax) == 0) {  // 004CB67C jnbe 0x004CB689
            Push(c, 0x4u);  // 004CB67E push 0x04
            Push(c, 0x1u);  // 004CB680 push 0x01
            c.ecx = c.esi;  // 004CB682 mov ecx, esi
            CallAt(c, 0x00015A90, 0x004CB689);  // 004CB684 call 0x00015A90
        }
        c.esi = R32(c.esi);  // 004CB689 mov esi, [esi]
        c.esi = R32(c.esi);  // 004CB68B mov esi, [esi]
        Push(c, c.esi);  // 004CB68D push esi
        CallAt(c, R32(0x922214u), 0x004CB694);  // 004CB68E call [0x00922214]
        c.esp = c.esp + 0x4u;  // 004CB694 add esp, 0x04
        if (c.eax == 0) goto loc_004CB750;  // 004CB699 jz 0x004CB750
        Push(c, c.esi);  // 004CB69F push esi
        CallAt(c, R32(0x922210u), 0x004CB6A6);  // 004CB6A0 call [0x00922210]
        c.esp = c.esp + 0x4u;  // 004CB6A6 add esp, 0x04
        if (c.eax == 0) goto loc_004CB750;  // 004CB6AB jz 0x004CB750
    }
    Push(c, c.ecx);  // 004CB6B1 push ecx
    c.eax = c.esp;  // 004CB6B2 mov eax, esp
    W32(c.eax, c.edi);  // 004CB6B4 mov [eax], edi
    c.eax = c.esp + 0x13u;  // 004CB6B6 lea eax, [esp+0x13]
    Push(c, c.eax);  // 004CB6BA push eax
    CallAt(c, 0x0012AB00, 0x004CB6C0);  // 004CB6BB call 0x0012AB00
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 004CB6C0 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 004CB6C2 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_004CB75E;  // 004CB6C7 jz 0x004CB75E
    Push(c, c.ecx);  // 004CB6CD push ecx
    c.eax = c.esp;  // 004CB6CE mov eax, esp
    W32(c.eax, c.edi);  // 004CB6D0 mov [eax], edi
    CallAt(c, 0x0012AAC0, 0x004CB6D7);  // 004CB6D2 call 0x0012AAC0
    c.ecx = c.esp + 0x2Cu;  // 004CB6D7 lea ecx, [esp+0x2C]
    Push(c, c.edi);  // 004CB6DB push edi
    Push(c, c.ecx);  // 004CB6DC push ecx
    c.ebx = c.eax;  // 004CB6DD mov ebx, eax
    CallAt(c, R32(0x922B20u), 0x004CB6E5);  // 004CB6DF call [0x00922B20]
    c.edx = R32(c.eax);  // 004CB6E5 mov edx, [eax]
    W32(c.esp + 0x1Cu, c.edx);  // 004CB6E7 mov [esp+0x1C], edx
    c.ecx = R32(c.eax + 0x4u);  // 004CB6EB mov ecx, [eax+0x04]
    W32(c.esp + 0x20u, c.ecx);  // 004CB6EE mov [esp+0x20], ecx
    c.edx = R32(c.eax + 0x8u);  // 004CB6F2 mov edx, [eax+0x08]
    c.eax = c.esp + 0x40u;  // 004CB6F5 lea eax, [esp+0x40]
    Push(c, c.esi);  // 004CB6F9 push esi
    Push(c, c.eax);  // 004CB6FA push eax
    W32(c.esp + 0x2Cu, c.edx);  // 004CB6FB mov [esp+0x2C], edx
    CallAt(c, R32(0x922B20u), 0x004CB705);  // 004CB6FF call [0x00922B20]
    c.ecx = R32(c.eax);  // 004CB705 mov ecx, [eax]
    W32(c.esp + 0x30u, c.ecx);  // 004CB707 mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x4u);  // 004CB70B mov edx, [eax+0x04]
    W32(c.esp + 0x34u, c.edx);  // 004CB70E mov [esp+0x34], edx
    c.eax = R32(c.eax + 0x8u);  // 004CB712 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x24u;  // 004CB715 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 004CB719 push ecx
    c.edx = c.esp + 0x34u;  // 004CB71A lea edx, [esp+0x34]
    Push(c, c.edx);  // 004CB71E push edx
    W32(c.esp + 0x40u, c.eax);  // 004CB71F mov [esp+0x40], eax
    CallAt(c, R32(0x922268u), 0x004CB729);  // 004CB723 call [0x00922268]
    { uint32_t ea = (uint32_t)(c.ebx); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 004CB729 fild [ebx]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 004CB72B fxch st1
    c.esp = c.esp + 0x1Cu;  // 004CB72D add esp, 0x1C
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 004CB730 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 004CB732 fstp st0
    if (da > db) {  // 004CB734 jbe 0x004CB73D
        c.eax = 0x1u;  // 004CB736 mov eax, 0x01
        goto loc_004CB73F;  // 004CB73B jmp 0x004CB73F
    }
    c.eax = 0u;  // 004CB73D xor eax, eax
loc_004CB73F:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004CB73F cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 004CB74A lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_004CB75E;  // 004CB74E jnp 0x004CB75E
loc_004CB750:
    c.eax = R32(c.esp + 0x44u);  // 004CB750 mov eax, [esp+0x44]
    W8(c.eax, uint8_t(0x0u));  // 004CB754 mov byte ptr [eax], 0x00
    c.edi = Pop(c);  // 004CB757 pop edi
    c.esi = Pop(c);  // 004CB758 pop esi
    c.ebx = Pop(c);  // 004CB759 pop ebx
    c.esp = c.esp + 0x34u;  // 004CB75A add esp, 0x34
    return Ret(c);  // 004CB75D ret
loc_004CB75E:
    c.eax = R32(c.esp + 0x44u);  // 004CB75E mov eax, [esp+0x44]
    c.edi = Pop(c);  // 004CB762 pop edi
    c.esi = Pop(c);  // 004CB763 pop esi
    W8(c.eax, uint8_t(0x1u));  // 004CB764 mov byte ptr [eax], 0x01
    c.ebx = Pop(c);  // 004CB767 pop ebx
    c.esp = c.esp + 0x34u;  // 004CB768 add esp, 0x34
    return Ret(c);  // 004CB76B ret
}

// BroLvl_tunisia_FieldB527D7F6Remove (004CB770): a piece of FUN_004cb620 (+0x150); when the field 0xB527D7F6 is defined the entity removed from the key array (PtrArray_RemoveValue); calls ScrField_B527D7F6_IsDefined_TUNISIA, ScrIface_Jump9E8, ScriptKeyTable_GetArray, PtrArray_RemoveValue
void BroLvl_tunisia_FieldB527D7F6Remove(X86Context& c) {
    Push(c, c.esi);  // 004CB770 push esi
    Push(c, c.edi);  // 004CB771 push edi
    c.edi = R32(c.esp + 0xCu);  // 004CB772 mov edi, [esp+0x0C]
    Push(c, c.ecx);  // 004CB776 push ecx
    c.eax = c.esp;  // 004CB777 mov eax, esp
    c.esi = c.esp + 0x10u;  // 004CB779 lea esi, [esp+0x10]
    W32(c.eax, c.edi);  // 004CB77D mov [eax], edi
    CallAt(c, 0x004C9C90, 0x004CB784);  // 004CB77F call 0x004C9C90
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 004CB784 mov al, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 004CB786 add esp, 0x04
    if ((c.eax & 0xFF) != 0) {  // 004CB78B jz 0x004CB7BD
        Push(c, c.ecx);  // 004CB78D push ecx
        c.ecx = R32(c.esp + 0x14u);  // 004CB78E mov ecx, [esp+0x14]
        c.eax = c.esp;  // 004CB792 mov eax, esp
        Push(c, c.edi);  // 004CB794 push edi
        W32(c.eax, c.ecx);  // 004CB795 mov [eax], ecx
        CallAt(c, 0x0011DB20, 0x004CB79C);  // 004CB797 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 004CB79C add esp, 0x04
        if (c.eax == 0) {  // 004CB7A1 jnz 0x004CB7A8
            c.eax = 0x922E94u;  // 004CB7A3 mov eax, 0x922E94
        }
        Push(c, 0xB527D7F6u);  // 004CB7A8 push 0xB527D7F6
        c.ecx = c.eax;  // 004CB7AD mov ecx, eax
        CallAt(c, 0x0045CD50, 0x004CB7B4);  // 004CB7AF call 0x0045CD50
        Push(c, c.eax);  // 004CB7B4 push eax
        CallAt(c, 0x0019BA60, 0x004CB7BA);  // 004CB7B5 call 0x0019BA60
        c.esp = c.esp + 0x8u;  // 004CB7BA add esp, 0x08
    }
    c.edi = Pop(c);  // 004CB7BD pop edi
    c.esi = Pop(c);  // 004CB7BE pop esi
    return Ret(c);  // 004CB7BF ret
}

// BroLvl_tunisia_SpawnWithAccuracy (004CFBE0): each entity checked and spawned, its script_accuracy set and a key table field set; a thread import; calls DynArray_Resize, Scr_AddThreadImport, ScrField_script_accuracy, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set; the script interface's 0x922214, 0x922210; a loop
void BroLvl_tunisia_SpawnWithAccuracy(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 004CFBE0 push ecx
    c.eax = R32(0x921D6Cu);  // 004CFBE1 mov eax, [0x00921D6C]
    c.ecx = R32(c.eax + 0x8D0u);  // 004CFBE6 mov ecx, [eax+0x8D0]
    ua = c.ecx;
    Push(c, c.ebx);  // 004CFBEE push ebx
    Push(c, c.ebp);  // 004CFBEF push ebp
    Push(c, c.esi);  // 004CFBF0 push esi
    Push(c, c.edi);  // 004CFBF1 push edi
    if (int32_t(ua) <= 0) goto loc_004CFD51;  // 004CFBF2 jle 0x004CFD51
    c.edi = 0u;  // 004CFBF8 xor edi, edi
    c.esi = 0x1u;  // 004CFBFA mov esi, 0x01
loc_004CFC00:
    c.ebx = c.eax + 0x8C8u;  // 004CFC00 lea ebx, [eax+0x8C8]
    c.eax = R32(c.ebx + 0x8u);  // 004CFC06 mov eax, [ebx+0x08]
    c.ebp = c.esi - 0x1u;  // 004CFC09 lea ebp, [esi-0x01]
    if (c.ebp >= c.eax) {  // 004CFC0E jb 0x004CFC1C
        c.eax = c.esi + 0x3u;  // 004CFC10 lea eax, [esi+0x03]
        Push(c, c.eax);  // 004CFC13 push eax
        Push(c, c.esi);  // 004CFC14 push esi
        c.ecx = c.ebx;  // 004CFC15 mov ecx, ebx
        CallAt(c, 0x00015A90, 0x004CFC1C);  // 004CFC17 call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 004CFC1C mov eax, [ebx]
    c.ecx = R32(c.eax + c.edi * 1);  // 004CFC1E mov ecx, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 004CFC21 add eax, edi
    Push(c, c.ecx);  // 004CFC23 push ecx
    CallAt(c, R32(0x922214u), 0x004CFC2A);  // 004CFC24 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004CFC2A add esp, 0x04
    if (c.eax == 0) goto loc_004CFD37;  // 004CFC2F jz 0x004CFD37
    c.ebx = R32(0x921D6Cu);  // 004CFC35 mov ebx, [0x00921D6C]
    c.eax = R32(c.ebx + 0x8D0u);  // 004CFC3B mov eax, [ebx+0x8D0]
    c.ebx = c.ebx + 0x8C8u;  // 004CFC41 add ebx, 0x8C8
    if (c.ebp >= c.eax) {  // 004CFC49 jb 0x004CFC57
        c.edx = c.esi + 0x3u;  // 004CFC4B lea edx, [esi+0x03]
        Push(c, c.edx);  // 004CFC4E push edx
        Push(c, c.esi);  // 004CFC4F push esi
        c.ecx = c.ebx;  // 004CFC50 mov ecx, ebx
        CallAt(c, 0x00015A90, 0x004CFC57);  // 004CFC52 call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 004CFC57 mov eax, [ebx]
    c.eax = c.eax + c.edi;  // 004CFC59 add eax, edi
    c.eax = R32(c.eax);  // 004CFC5B mov eax, [eax]
    Push(c, c.eax);  // 004CFC5D push eax
    CallAt(c, R32(0x922210u), 0x004CFC64);  // 004CFC5E call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004CFC64 add esp, 0x04
    if (c.eax == 0) goto loc_004CFD37;  // 004CFC69 jz 0x004CFD37
    c.ebx = R32(0x921D6Cu);  // 004CFC6F mov ebx, [0x00921D6C]
    c.eax = R32(c.ebx + 0x8D0u);  // 004CFC75 mov eax, [ebx+0x8D0]
    c.ebx = c.ebx + 0x8C8u;  // 004CFC7B add ebx, 0x8C8
    if (c.ebp >= c.eax) {  // 004CFC83 jb 0x004CFC91
        c.eax = c.esi + 0x3u;  // 004CFC85 lea eax, [esi+0x03]
        Push(c, c.eax);  // 004CFC88 push eax
        Push(c, c.esi);  // 004CFC89 push esi
        c.ecx = c.ebx;  // 004CFC8A mov ecx, ebx
        CallAt(c, 0x00015A90, 0x004CFC91);  // 004CFC8C call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 004CFC91 mov eax, [ebx]
    c.edx = R32(c.eax + c.edi * 1);  // 004CFC93 mov edx, [eax+edi*1]
    Push(c, c.ecx);  // 004CFC96 push ecx
    c.ecx = c.esp;  // 004CFC97 mov ecx, esp
    Push(c, 0x4CED00u);  // 004CFC99 push 0x4CED00
    Push(c, 0x0u);  // 004CFC9E push 0x00
    Push(c, 0x0u);  // 004CFCA0 push 0x00
    c.eax = c.eax + c.edi;  // 004CFCA2 add eax, edi
    Push(c, 0x0u);  // 004CFCA4 push 0x00
    Push(c, 0x0u);  // 004CFCA6 push 0x00
    W32(c.ecx, c.edx);  // 004CFCA8 mov [ecx], edx
    CallAt(c, 0x0011A910, 0x004CFCAF);  // 004CFCAA call 0x0011A910
    c.ebx = R32(0x921D6Cu);  // 004CFCAF mov ebx, [0x00921D6C]
    c.eax = R32(c.ebx + 0x8D0u);  // 004CFCB5 mov eax, [ebx+0x8D0]
    c.ebx = c.ebx + 0x8C8u;  // 004CFCBB add ebx, 0x8C8
    c.esp = c.esp + 0x18u;  // 004CFCC1 add esp, 0x18
    if (c.ebp >= c.eax) {  // 004CFCC6 jb 0x004CFCD4
        c.eax = c.esi + 0x3u;  // 004CFCC8 lea eax, [esi+0x03]
        Push(c, c.eax);  // 004CFCCB push eax
        Push(c, c.esi);  // 004CFCCC push esi
        c.ecx = c.ebx;  // 004CFCCD mov ecx, ebx
        CallAt(c, 0x00015A90, 0x004CFCD4);  // 004CFCCF call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 004CFCD4 mov eax, [ebx]
    c.edx = R32(c.eax + c.edi * 1);  // 004CFCD6 mov edx, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 004CFCD9 add eax, edi
    Push(c, c.ecx);  // 004CFCDB push ecx
    c.ecx = c.esp;  // 004CFCDC mov ecx, esp
    W32(c.ecx, c.edx);  // 004CFCDE mov [ecx], edx
    CallAt(c, 0x00192770, 0x004CFCE5);  // 004CFCE0 call 0x00192770
    LoadSS(c, 0, R32(0x83EB9Cu));  // 004CFCE5 movss xmm0, dword ptr [0x0083EB9C]
    W32(c.eax, c.xmm[0].u[0]);  // 004CFCED movss [eax], xmm0
    c.ebx = R32(0x921D6Cu);  // 004CFCF1 mov ebx, [0x00921D6C]
    c.eax = R32(c.ebx + 0x8D0u);  // 004CFCF7 mov eax, [ebx+0x8D0]
    c.ebx = c.ebx + 0x8C8u;  // 004CFCFD add ebx, 0x8C8
    c.esp = c.esp + 0x4u;  // 004CFD03 add esp, 0x04
    if (c.ebp >= c.eax) {  // 004CFD08 jb 0x004CFD16
        c.eax = c.esi + 0x3u;  // 004CFD0A lea eax, [esi+0x03]
        Push(c, c.eax);  // 004CFD0D push eax
        Push(c, c.esi);  // 004CFD0E push esi
        c.ecx = c.ebx;  // 004CFD0F mov ecx, ebx
        CallAt(c, 0x00015A90, 0x004CFD16);  // 004CFD11 call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 004CFD16 mov eax, [ebx]
    c.edx = R32(c.eax + c.edi * 1);  // 004CFD18 mov edx, [eax+edi*1]
    Push(c, c.ecx);  // 004CFD1B push ecx
    c.ecx = c.esp;  // 004CFD1C mov ecx, esp
    Push(c, 0x4CEFF0u);  // 004CFD1E push 0x4CEFF0
    Push(c, 0x0u);  // 004CFD23 push 0x00
    Push(c, 0x0u);  // 004CFD25 push 0x00
    c.eax = c.eax + c.edi;  // 004CFD27 add eax, edi
    Push(c, 0x0u);  // 004CFD29 push 0x00
    Push(c, 0x0u);  // 004CFD2B push 0x00
    W32(c.ecx, c.edx);  // 004CFD2D mov [ecx], edx
    CallAt(c, 0x0011A910, 0x004CFD34);  // 004CFD2F call 0x0011A910
    c.esp = c.esp + 0x18u;  // 004CFD34 add esp, 0x18
loc_004CFD37:
    c.eax = R32(0x921D6Cu);  // 004CFD37 mov eax, [0x00921D6C]
    c.edx = R32(c.eax + 0x8D0u);  // 004CFD3C mov edx, [eax+0x8D0]
    c.esi = c.esi + 1u;  // 004CFD42 inc esi
    c.ecx = c.esi - 0x1u;  // 004CFD43 lea ecx, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 004CFD46 add edi, 0x04
    if (int32_t(c.ecx) < int32_t(c.edx)) goto loc_004CFC00;  // 004CFD4B jl 0x004CFC00
loc_004CFD51:
    c.edx = R32(c.eax + 0x858u);  // 004CFD51 mov edx, [eax+0x858]
    Push(c, c.ecx);  // 004CFD57 push ecx
    c.ecx = c.esp;  // 004CFD58 mov ecx, esp
    Push(c, 0x4CC040u);  // 004CFD5A push 0x4CC040
    Push(c, 0x0u);  // 004CFD5F push 0x00
    Push(c, 0x0u);  // 004CFD61 push 0x00
    Push(c, 0x0u);  // 004CFD63 push 0x00
    Push(c, 0x0u);  // 004CFD65 push 0x00
    W32(c.ecx, c.edx);  // 004CFD67 mov [ecx], edx
    CallAt(c, 0x0011A910, 0x004CFD6E);  // 004CFD69 call 0x0011A910
    c.ecx = R32(0x921D6Cu);  // 004CFD6E mov ecx, [0x00921D6C]
    c.edx = R32(c.ecx + 0x858u);  // 004CFD74 mov edx, [ecx+0x858]
    c.esp = c.esp + 0x14u;  // 004CFD7A add esp, 0x14
    c.eax = c.esp;  // 004CFD7D mov eax, esp
    W32(c.eax, c.edx);  // 004CFD7F mov [eax], edx
    CallAt(c, 0x00192770, 0x004CFD86);  // 004CFD81 call 0x00192770
    LoadSS(c, 0, R32(0x83F11Cu));  // 004CFD86 movss xmm0, dword ptr [0x0083F11C]
    W32(c.eax, c.xmm[0].u[0]);  // 004CFD8E movss [eax], xmm0
    c.eax = R32(0x921D6Cu);  // 004CFD92 mov eax, [0x00921D6C]
    c.eax = R32(c.eax + 0x858u);  // 004CFD97 mov eax, [eax+0x858]
    Push(c, c.eax);  // 004CFD9D push eax
    CallAt(c, 0x0011DB20, 0x004CFDA3);  // 004CFD9E call 0x0011DB20
    c.esi = c.eax;  // 004CFDA3 mov esi, eax
    c.esp = c.esp + 0x8u;  // 004CFDA5 add esp, 0x08
    if (c.esi == 0) {  // 004CFDAA jnz 0x004CFDB1
        c.esi = 0x922E94u;  // 004CFDAC mov esi, 0x922E94
    }
    Push(c, 0xEFB05F93u);  // 004CFDB1 push 0xEFB05F93
    c.ecx = c.esi;  // 004CFDB6 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004CFDBD);  // 004CFDB8 call 0x0011DB70
    if (c.eax == 0) {  // 004CFDBF jnz 0x004CFDE0
        LoadSS(c, 0, R32(0x922EACu));  // 004CFDC1 movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 004CFDC9 movss [esp+0x10], xmm0
        c.ecx = R32(c.esp + 0x10u);  // 004CFDCF mov ecx, [esp+0x10]
        Push(c, c.ecx);  // 004CFDD3 push ecx
        Push(c, 0xEFB05F93u);  // 004CFDD4 push 0xEFB05F93
        c.ecx = c.esi;  // 004CFDD9 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x004CFDE0);  // 004CFDDB call 0x0011EA10
    }
    LoadSS(c, 0, R32(0x83EB20u));  // 004CFDE0 movss xmm0, dword ptr [0x0083EB20]
    Push(c, c.ecx);  // 004CFDE8 push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 004CFDE9 movss [eax], xmm0
    c.edx = R32(0x921D6Cu);  // 004CFDED mov edx, [0x00921D6C]
    c.ecx = R32(c.edx + 0x858u);  // 004CFDF3 mov ecx, [edx+0x858]
    c.eax = c.esp;  // 004CFDF9 mov eax, esp
    Push(c, 0x4CEFF0u);  // 004CFDFB push 0x4CEFF0
    Push(c, 0x0u);  // 004CFE00 push 0x00
    Push(c, 0x0u);  // 004CFE02 push 0x00
    Push(c, 0x0u);  // 004CFE04 push 0x00
    Push(c, 0x0u);  // 004CFE06 push 0x00
    W32(c.eax, c.ecx);  // 004CFE08 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x004CFE0F);  // 004CFE0A call 0x0011A910
    c.esp = c.esp + 0x18u;  // 004CFE0F add esp, 0x18
    c.edi = Pop(c);  // 004CFE12 pop edi
    c.esi = Pop(c);  // 004CFE13 pop esi
    c.ebp = Pop(c);  // 004CFE14 pop ebp
    c.ebx = Pop(c);  // 004CFE15 pop ebx
    c.ecx = Pop(c);  // 004CFE16 pop ecx
    return Ret(c);  // 004CFE17 ret
}

// BroLvl_tunisia_SetupEvent4Panzer1Targets (004D1AE0): the texts event4_panzer_1, tunisia2::event4_AddFriendlyTargetsToTank; calls ScriptString_FromText, ScriptString_Release, ScrIface_Jump9E8, ScriptKeyTable_GetArray, BroScr_AppendIfValidEnt, Scr_HashName, FUN_004ca3d0; the script interface's 0x9221C4, 0x922214, 0x922928, 0x92216C, 0x9221C0; an SEH frame
void BroLvl_tunisia_SetupEvent4Panzer1Targets(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004D1AE0 push 0xFFFFFFFF
    Push(c, 0x345138u);  // 004D1AE2 push 0x345138
    c.eax = R32(c.fs_base);  // 004D1AE7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004D1AED push eax
    W32(c.fs_base, c.esp);  // 004D1AEE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 004D1AF5 sub esp, 0x08
    Push(c, c.esi);  // 004D1AF8 push esi
    Push(c, 0x7FEEB4u);  // 004D1AF9 push 0x7FEEB4
    c.ecx = c.esp + 0x8u;  // 004D1AFE lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x004D1B07);  // 004D1B02 call 0x0011EB50
    Push(c, 0x0u);  // 004D1B07 push 0x00
    Push(c, 0x0u);  // 004D1B09 push 0x00
    Push(c, 0x0u);  // 004D1B0B push 0x00
    c.eax = c.esp + 0x10u;  // 004D1B0D lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 004D1B11 push 0xD786B4C
    Push(c, c.eax);  // 004D1B16 push eax
    W32(c.esp + 0x28u, 0x0u);  // 004D1B17 mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x9221C4u), 0x004D1B25);  // 004D1B1F call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004D1B25 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 004D1B28 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 004D1B2C mov esi, eax
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 004D1B2E mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004D1B3B);  // 004D1B36 call 0x0011D640
    Push(c, c.esi);  // 004D1B3B push esi
    CallAt(c, R32(0x922214u), 0x004D1B42);  // 004D1B3C call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004D1B42 add esp, 0x04
    if (c.eax == 0) goto loc_004D1BDC;  // 004D1B47 jz 0x004D1BDC
    Push(c, 0xCu);  // 004D1B4D push 0x0C
    CallAt(c, R32(0x922928u), 0x004D1B55);  // 004D1B4F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004D1B55 add esp, 0x04
    if (c.eax != 0) {  // 004D1B5A jz 0x004D1B6E
        W32(c.eax, 0x7F5BA0u);  // 004D1B5C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4CEFF0u);  // 004D1B62 mov dword ptr [eax+0x04], 0x4CEFF0
        W32(c.eax + 0x8u, c.esi);  // 004D1B69 mov [eax+0x08], esi
        goto loc_004D1B70;  // 004D1B6C jmp 0x004D1B70
    }
    c.eax = 0u;  // 004D1B6E xor eax, eax
loc_004D1B70:
    Push(c, 0x0u);  // 004D1B70 push 0x00
    Push(c, c.eax);  // 004D1B72 push eax
    Push(c, c.esi);  // 004D1B73 push esi
    Push(c, 0x0u);  // 004D1B74 push 0x00
    Push(c, 0x0u);  // 004D1B76 push 0x00
    Push(c, 0x0u);  // 004D1B78 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004D1B80);  // 004D1B7A call [0x0092216C]
    c.ecx = R32(0x921D6Cu);  // 004D1B80 mov ecx, [0x00921D6C]
    c.edx = R32(c.ecx + 0x6ECu);  // 004D1B86 mov edx, [ecx+0x6EC]
    c.esp = c.esp + 0x14u;  // 004D1B8C add esp, 0x14
    c.eax = c.esp;  // 004D1B8F mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 004D1B91 mov [esp+0x08], esp
    Push(c, c.esi);  // 004D1B95 push esi
    W32(c.eax, c.edx);  // 004D1B96 mov [eax], edx
    CallAt(c, 0x0011DB20, 0x004D1B9D);  // 004D1B98 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 004D1B9D add esp, 0x04
    if (c.eax == 0) {  // 004D1BA2 jnz 0x004D1BA9
        c.eax = 0x922E94u;  // 004D1BA4 mov eax, 0x922E94
    }
    Push(c, 0xB527D7F6u);  // 004D1BA9 push 0xB527D7F6
    c.ecx = c.eax;  // 004D1BAE mov ecx, eax
    CallAt(c, 0x0045CD50, 0x004D1BB5);  // 004D1BB0 call 0x0045CD50
    Push(c, c.eax);  // 004D1BB5 push eax
    CallAt(c, 0x001A8840, 0x004D1BBB);  // 004D1BB6 call 0x001A8840
    c.eax = c.esp + 0x10u;  // 004D1BBB lea eax, [esp+0x10]
    Push(c, 0x7FEE88u);  // 004D1BBF push 0x7FEE88
    Push(c, c.eax);  // 004D1BC4 push eax
    CallAt(c, 0x0011D890, 0x004D1BCA);  // 004D1BC5 call 0x0011D890
    c.eax = R32(c.eax);  // 004D1BCA mov eax, [eax]
    Push(c, c.eax);  // 004D1BCC push eax
    Push(c, 0xCE270885u);  // 004D1BCD push 0xCE270885
    Push(c, c.esi);  // 004D1BD2 push esi
    CallAt(c, R32(0x9221C0u), 0x004D1BD9);  // 004D1BD3 call [0x009221C0]
    c.esp = c.esp + 0x1Cu;  // 004D1BD9 add esp, 0x1C
loc_004D1BDC:
    Push(c, c.ecx);  // 004D1BDC push ecx
    c.eax = c.esp;  // 004D1BDD mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 004D1BDF mov [esp+0x08], esp
    W32(c.eax, c.esi);  // 004D1BE3 mov [eax], esi
    CallAt(c, 0x004CA3D0, 0x004D1BEA);  // 004D1BE5 call 0x004CA3D0
    c.ecx = R32(c.esp + 0x10u);  // 004D1BEA mov ecx, [esp+0x10]
    c.esp = c.esp + 0x4u;  // 004D1BEE add esp, 0x04
    W32(c.fs_base, c.ecx);  // 004D1BF1 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004D1BF8 pop esi
    c.esp = c.esp + 0x14u;  // 004D1BF9 add esp, 0x14
    return Ret(c);  // 004D1BFC ret
}

// Bro_tunisia2__event4_AddFriendlyTargetsToTank (004D1D20): the texts event4_panzer_1, event4_panzer_2, tunisia2::event4_AddFriendlyTargetsToTank; calls ScrIface_Jump9E8, ScriptKeyTable_GetArray, BroScr_AppendIfValidEnt, ScriptString_FromText, ScriptString_Release, DynArray_Resize, FUN_004ca3d0, Scr_HashName; the script interface's 0x922210, 0x922928, 0x92216C, 0x9221C4, 0x922214, 0x9221C0; an SEH frame
void Bro_tunisia2__event4_AddFriendlyTargetsToTank(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 004D1D20 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 004D1D26 push 0xFFFFFFFF
    Push(c, 0x345164u);  // 004D1D28 push 0x345164
    Push(c, c.eax);  // 004D1D2D push eax
    c.eax = R32(0x921D6Cu);  // 004D1D2E mov eax, [0x00921D6C]
    W32(c.fs_base, c.esp);  // 004D1D33 mov fs:[0x00000000], esp
    c.eax = R32(c.eax + 0x6ECu);  // 004D1D3A mov eax, [eax+0x6EC]
    c.esp = c.esp - 0xCu;  // 004D1D40 sub esp, 0x0C
    Push(c, c.ebx);  // 004D1D43 push ebx
    Push(c, c.ebp);  // 004D1D44 push ebp
    Push(c, c.esi);  // 004D1D45 push esi
    Push(c, c.eax);  // 004D1D46 push eax
    CallAt(c, R32(0x922210u), 0x004D1D4D);  // 004D1D47 call [0x00922210]
    c.ebx = R32(c.esp + 0x2Cu);  // 004D1D4D mov ebx, [esp+0x2C]
    c.esp = c.esp + 0x4u;  // 004D1D51 add esp, 0x04
    if (c.eax != 0) {  // 004D1D56 jz 0x004D1D94
        Push(c, c.ecx);  // 004D1D58 push ecx
        c.ecx = R32(0x921D6Cu);  // 004D1D59 mov ecx, [0x00921D6C]
        c.edx = R32(c.ecx + 0x6ECu);  // 004D1D5F mov edx, [ecx+0x6EC]
        c.eax = c.esp;  // 004D1D65 mov eax, esp
        W32(c.esp + 0x2Cu, c.esp);  // 004D1D67 mov [esp+0x2C], esp
        Push(c, c.ebx);  // 004D1D6B push ebx
        W32(c.eax, c.edx);  // 004D1D6C mov [eax], edx
        CallAt(c, 0x0011DB20, 0x004D1D73);  // 004D1D6E call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 004D1D73 add esp, 0x04
        if (c.eax == 0) {  // 004D1D78 jnz 0x004D1D7F
            c.eax = 0x922E94u;  // 004D1D7A mov eax, 0x922E94
        }
        Push(c, 0xB527D7F6u);  // 004D1D7F push 0xB527D7F6
        c.ecx = c.eax;  // 004D1D84 mov ecx, eax
        CallAt(c, 0x0045CD50, 0x004D1D8B);  // 004D1D86 call 0x0045CD50
        Push(c, c.eax);  // 004D1D8B push eax
        CallAt(c, 0x001A8840, 0x004D1D91);  // 004D1D8C call 0x001A8840
        c.esp = c.esp + 0x8u;  // 004D1D91 add esp, 0x08
    }
    Push(c, 0xCu);  // 004D1D94 push 0x0C
    CallAt(c, R32(0x922928u), 0x004D1D9C);  // 004D1D96 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004D1D9C add esp, 0x04
    if (c.eax != 0) {  // 004D1DA1 jz 0x004D1DB5
        W32(c.eax, 0x7F5BA0u);  // 004D1DA3 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4CEFF0u);  // 004D1DA9 mov dword ptr [eax+0x04], 0x4CEFF0
        W32(c.eax + 0x8u, c.ebx);  // 004D1DB0 mov [eax+0x08], ebx
        goto loc_004D1DB7;  // 004D1DB3 jmp 0x004D1DB7
    }
    c.eax = 0u;  // 004D1DB5 xor eax, eax
loc_004D1DB7:
    Push(c, 0x0u);  // 004D1DB7 push 0x00
    Push(c, c.eax);  // 004D1DB9 push eax
    Push(c, c.ebx);  // 004D1DBA push ebx
    Push(c, 0x0u);  // 004D1DBB push 0x00
    Push(c, 0x0u);  // 004D1DBD push 0x00
    Push(c, 0x0u);  // 004D1DBF push 0x00
    CallAt(c, R32(0x92216Cu), 0x004D1DC7);  // 004D1DC1 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004D1DC7 add esp, 0x18
    Push(c, 0x7FEEB4u);  // 004D1DCA push 0x7FEEB4
    c.ecx = c.esp + 0x2Cu;  // 004D1DCF lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x004D1DD8);  // 004D1DD3 call 0x0011EB50
    Push(c, 0x0u);  // 004D1DD8 push 0x00
    Push(c, 0x0u);  // 004D1DDA push 0x00
    Push(c, 0x0u);  // 004D1DDC push 0x00
    c.eax = c.esp + 0x34u;  // 004D1DDE lea eax, [esp+0x34]
    Push(c, 0xD786B4Cu);  // 004D1DE2 push 0xD786B4C
    Push(c, c.eax);  // 004D1DE7 push eax
    W32(c.esp + 0x34u, 0x0u);  // 004D1DE8 mov dword ptr [esp+0x34], 0x00
    CallAt(c, R32(0x9221C4u), 0x004D1DF6);  // 004D1DF0 call [0x009221C4]
    c.ebp = c.eax;  // 004D1DF6 mov ebp, eax
    c.esi = c.esi | 0xFFFFFFFFu;  // 004D1DF8 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 004D1DFB add esp, 0x14
    c.ecx = c.esp + 0x28u;  // 004D1DFE lea ecx, [esp+0x28]
    W32(c.esp + 0x10u, c.ebp);  // 004D1E02 mov [esp+0x10], ebp
    W32(c.esp + 0x20u, c.esi);  // 004D1E06 mov [esp+0x20], esi
    CallAt(c, 0x0011D640, 0x004D1E0F);  // 004D1E0A call 0x0011D640
    Push(c, 0x7FEE78u);  // 004D1E0F push 0x7FEE78
    c.ecx = c.esp + 0x2Cu;  // 004D1E14 lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x004D1E1D);  // 004D1E18 call 0x0011EB50
    Push(c, 0x0u);  // 004D1E1D push 0x00
    Push(c, 0x0u);  // 004D1E1F push 0x00
    Push(c, 0x0u);  // 004D1E21 push 0x00
    c.ecx = c.esp + 0x34u;  // 004D1E23 lea ecx, [esp+0x34]
    Push(c, 0xD786B4Cu);  // 004D1E27 push 0xD786B4C
    Push(c, c.ecx);  // 004D1E2C push ecx
    W32(c.esp + 0x34u, 0x1u);  // 004D1E2D mov dword ptr [esp+0x34], 0x01
    CallAt(c, R32(0x9221C4u), 0x004D1E3B);  // 004D1E35 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004D1E3B add esp, 0x14
    c.ecx = c.esp + 0x28u;  // 004D1E3E lea ecx, [esp+0x28]
    W32(c.esp + 0xCu, c.eax);  // 004D1E42 mov [esp+0x0C], eax
    W32(c.esp + 0x20u, c.esi);  // 004D1E46 mov [esp+0x20], esi
    CallAt(c, 0x0011D640, 0x004D1E4F);  // 004D1E4A call 0x0011D640
    Push(c, c.ebp);  // 004D1E4F push ebp
    CallAt(c, R32(0x922214u), 0x004D1E56);  // 004D1E50 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004D1E56 add esp, 0x04
    if (c.eax == 0) goto loc_004D2065;  // 004D1E5B jz 0x004D2065
    c.edx = R32(c.esp + 0xCu);  // 004D1E61 mov edx, [esp+0x0C]
    Push(c, c.edx);  // 004D1E65 push edx
    CallAt(c, R32(0x922214u), 0x004D1E6C);  // 004D1E66 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004D1E6C add esp, 0x04
    if (c.eax == 0) goto loc_004D2065;  // 004D1E71 jz 0x004D2065
    c.esi = R32(0x921D6Cu);  // 004D1E77 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004D1E7D mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004D1E83 add esi, 0x90C
    if (int32_t(c.eax) == 0) {  // 004D1E8B jnbe 0x004D1E98
        Push(c, 0x4u);  // 004D1E8D push 0x04
        Push(c, 0x1u);  // 004D1E8F push 0x01
        c.ecx = c.esi;  // 004D1E91 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D1E98);  // 004D1E93 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004D1E98 mov esi, [esi]
    c.esi = R32(c.esi);  // 004D1E9A mov esi, [esi]
    Push(c, c.esi);  // 004D1E9C push esi
    CallAt(c, R32(0x922210u), 0x004D1EA3);  // 004D1E9D call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004D1EA3 add esp, 0x04
    if (c.eax != 0) {  // 004D1EA8 jz 0x004D1EFF
        c.esi = R32(0x921D6Cu);  // 004D1EAA mov esi, [0x00921D6C]
        c.eax = R32(c.esi + 0x914u);  // 004D1EB0 mov eax, [esi+0x914]
        c.esi = c.esi + 0x90Cu;  // 004D1EB6 add esi, 0x90C
        if (int32_t(c.eax) == 0) {  // 004D1EBE jnbe 0x004D1ECB
            Push(c, 0x4u);  // 004D1EC0 push 0x04
            Push(c, 0x1u);  // 004D1EC2 push 0x01
            c.ecx = c.esi;  // 004D1EC4 mov ecx, esi
            CallAt(c, 0x00015A90, 0x004D1ECB);  // 004D1EC6 call 0x00015A90
        }
        c.esi = R32(c.esi);  // 004D1ECB mov esi, [esi]
        Push(c, c.ecx);  // 004D1ECD push ecx
        c.ecx = R32(c.esi);  // 004D1ECE mov ecx, [esi]
        c.eax = c.esp;  // 004D1ED0 mov eax, esp
        W32(c.esp + 0x2Cu, c.esp);  // 004D1ED2 mov [esp+0x2C], esp
        Push(c, c.ebx);  // 004D1ED6 push ebx
        W32(c.eax, c.ecx);  // 004D1ED7 mov [eax], ecx
        CallAt(c, 0x0011DB20, 0x004D1EDE);  // 004D1ED9 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 004D1EDE add esp, 0x04
        if (c.eax == 0) {  // 004D1EE3 jnz 0x004D1EEA
            c.eax = 0x922E94u;  // 004D1EE5 mov eax, 0x922E94
        }
        Push(c, 0xB527D7F6u);  // 004D1EEA push 0xB527D7F6
        c.ecx = c.eax;  // 004D1EEF mov ecx, eax
        CallAt(c, 0x0045CD50, 0x004D1EF6);  // 004D1EF1 call 0x0045CD50
        Push(c, c.eax);  // 004D1EF6 push eax
        CallAt(c, 0x001A8840, 0x004D1EFC);  // 004D1EF7 call 0x001A8840
        c.esp = c.esp + 0x8u;  // 004D1EFC add esp, 0x08
    }
    c.esi = R32(0x921D6Cu);  // 004D1EFF mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004D1F05 mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004D1F0B add esi, 0x90C
    ua = c.eax; ub = 0x1u;
    c.ebp = 0x2u;  // 004D1F14 mov ebp, 0x02
    if (ua <= ub) {  // 004D1F19 jnbe 0x004D1F25
        Push(c, 0x5u);  // 004D1F1B push 0x05
        Push(c, c.ebp);  // 004D1F1D push ebp
        c.ecx = c.esi;  // 004D1F1E mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D1F25);  // 004D1F20 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004D1F25 mov eax, [esi]
    c.eax = c.eax + 0x4u;  // 004D1F27 add eax, 0x04
    c.eax = R32(c.eax);  // 004D1F2A mov eax, [eax]
    Push(c, c.eax);  // 004D1F2C push eax
    CallAt(c, R32(0x922210u), 0x004D1F33);  // 004D1F2D call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004D1F33 add esp, 0x04
    if (c.eax != 0) {  // 004D1F38 jz 0x004D1F93
        c.esi = R32(0x921D6Cu);  // 004D1F3A mov esi, [0x00921D6C]
        c.eax = R32(c.esi + 0x914u);  // 004D1F40 mov eax, [esi+0x914]
        c.esi = c.esi + 0x90Cu;  // 004D1F46 add esi, 0x90C
        if (c.eax <= 0x1u) {  // 004D1F4F jnbe 0x004D1F5B
            Push(c, 0x5u);  // 004D1F51 push 0x05
            Push(c, c.ebp);  // 004D1F53 push ebp
            c.ecx = c.esi;  // 004D1F54 mov ecx, esi
            CallAt(c, 0x00015A90, 0x004D1F5B);  // 004D1F56 call 0x00015A90
        }
        c.eax = R32(c.esi);  // 004D1F5B mov eax, [esi]
        c.edx = R32(c.eax + 0x4u);  // 004D1F5D mov edx, [eax+0x04]
        Push(c, c.ecx);  // 004D1F60 push ecx
        c.eax = c.eax + 0x4u;  // 004D1F61 add eax, 0x04
        c.ecx = c.esp;  // 004D1F64 mov ecx, esp
        W32(c.esp + 0x2Cu, c.esp);  // 004D1F66 mov [esp+0x2C], esp
        Push(c, c.ebx);  // 004D1F6A push ebx
        W32(c.ecx, c.edx);  // 004D1F6B mov [ecx], edx
        CallAt(c, 0x0011DB20, 0x004D1F72);  // 004D1F6D call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 004D1F72 add esp, 0x04
        if (c.eax == 0) {  // 004D1F77 jnz 0x004D1F7E
            c.eax = 0x922E94u;  // 004D1F79 mov eax, 0x922E94
        }
        Push(c, 0xB527D7F6u);  // 004D1F7E push 0xB527D7F6
        c.ecx = c.eax;  // 004D1F83 mov ecx, eax
        CallAt(c, 0x0045CD50, 0x004D1F8A);  // 004D1F85 call 0x0045CD50
        Push(c, c.eax);  // 004D1F8A push eax
        CallAt(c, 0x001A8840, 0x004D1F90);  // 004D1F8B call 0x001A8840
        c.esp = c.esp + 0x8u;  // 004D1F90 add esp, 0x08
    }
    c.esi = R32(0x921D6Cu);  // 004D1F93 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004D1F99 mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004D1F9F add esi, 0x90C
    if (c.eax <= c.ebp) {  // 004D1FA7 jnbe 0x004D1FB4
        Push(c, 0x6u);  // 004D1FA9 push 0x06
        Push(c, 0x3u);  // 004D1FAB push 0x03
        c.ecx = c.esi;  // 004D1FAD mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D1FB4);  // 004D1FAF call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004D1FB4 mov eax, [esi]
    c.eax = c.eax + 0x8u;  // 004D1FB6 add eax, 0x08
    c.eax = R32(c.eax);  // 004D1FB9 mov eax, [eax]
    Push(c, c.eax);  // 004D1FBB push eax
    CallAt(c, R32(0x922210u), 0x004D1FC2);  // 004D1FBC call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004D1FC2 add esp, 0x04
    if (c.eax != 0) {  // 004D1FC7 jz 0x004D2021
        c.esi = R32(0x921D6Cu);  // 004D1FC9 mov esi, [0x00921D6C]
        c.eax = R32(c.esi + 0x914u);  // 004D1FCF mov eax, [esi+0x914]
        c.esi = c.esi + 0x90Cu;  // 004D1FD5 add esi, 0x90C
        if (c.eax <= c.ebp) {  // 004D1FDD jnbe 0x004D1FEA
            Push(c, 0x6u);  // 004D1FDF push 0x06
            Push(c, 0x3u);  // 004D1FE1 push 0x03
            c.ecx = c.esi;  // 004D1FE3 mov ecx, esi
            CallAt(c, 0x00015A90, 0x004D1FEA);  // 004D1FE5 call 0x00015A90
        }
        c.eax = R32(c.esi);  // 004D1FEA mov eax, [esi]
        Push(c, c.ecx);  // 004D1FEC push ecx
        c.eax = c.eax + 0x8u;  // 004D1FED add eax, 0x08
        c.eax = R32(c.eax);  // 004D1FF0 mov eax, [eax]
        c.ecx = c.esp;  // 004D1FF2 mov ecx, esp
        W32(c.esp + 0x2Cu, c.esp);  // 004D1FF4 mov [esp+0x2C], esp
        Push(c, c.ebx);  // 004D1FF8 push ebx
        W32(c.ecx, c.eax);  // 004D1FF9 mov [ecx], eax
        CallAt(c, 0x0011DB20, 0x004D2000);  // 004D1FFB call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 004D2000 add esp, 0x04
        if (c.eax == 0) {  // 004D2005 jnz 0x004D200C
            c.eax = 0x922E94u;  // 004D2007 mov eax, 0x922E94
        }
        Push(c, 0xB527D7F6u);  // 004D200C push 0xB527D7F6
        c.ecx = c.eax;  // 004D2011 mov ecx, eax
        CallAt(c, 0x0045CD50, 0x004D2018);  // 004D2013 call 0x0045CD50
        Push(c, c.eax);  // 004D2018 push eax
        CallAt(c, 0x001A8840, 0x004D201E);  // 004D2019 call 0x001A8840
        c.esp = c.esp + 0x8u;  // 004D201E add esp, 0x08
    }
    Push(c, c.ecx);  // 004D2021 push ecx
    c.ecx = R32(c.esp + 0x14u);  // 004D2022 mov ecx, [esp+0x14]
    c.eax = c.esp;  // 004D2026 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 004D2028 mov [esp+0x2C], esp
    W32(c.eax, c.ecx);  // 004D202C mov [eax], ecx
    CallAt(c, 0x004CA3D0, 0x004D2033);  // 004D202E call 0x004CA3D0
    c.edx = R32(c.esp + 0x10u);  // 004D2033 mov edx, [esp+0x10]
    c.eax = c.esp;  // 004D2037 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 004D2039 mov [esp+0x2C], esp
    W32(c.eax, c.edx);  // 004D203D mov [eax], edx
    CallAt(c, 0x004CA3D0, 0x004D2044);  // 004D203F call 0x004CA3D0
    c.eax = c.esp + 0x18u;  // 004D2044 lea eax, [esp+0x18]
    Push(c, 0x7FEE88u);  // 004D2048 push 0x7FEE88
    Push(c, c.eax);  // 004D204D push eax
    CallAt(c, 0x0011D890, 0x004D2053);  // 004D204E call 0x0011D890
    c.eax = R32(c.eax);  // 004D2053 mov eax, [eax]
    Push(c, c.eax);  // 004D2055 push eax
    Push(c, 0xCE270885u);  // 004D2056 push 0xCE270885
    Push(c, c.ebx);  // 004D205B push ebx
    CallAt(c, R32(0x9221C0u), 0x004D2062);  // 004D205C call [0x009221C0]
    c.esp = c.esp + 0x18u;  // 004D2062 add esp, 0x18
loc_004D2065:
    c.ecx = R32(c.esp + 0x18u);  // 004D2065 mov ecx, [esp+0x18]
    c.esi = Pop(c);  // 004D2069 pop esi
    c.ebp = Pop(c);  // 004D206A pop ebp
    W32(c.fs_base, c.ecx);  // 004D206B mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004D2072 pop ebx
    c.esp = c.esp + 0x18u;  // 004D2073 add esp, 0x18
    return Ret(c);  // 004D2076 ret
}

// BroLvl_tunisia_SpawnWithAccuracy_D27C0 (004D27C0): a piece of FUN_004d2080 (+0x740); each entity checked and spawned, its field 0x9A652FCD and script_accuracy set and a key table field set; calls DynArray_Resize, ScrField_Default_9A652FCD, Scr_AddThreadImport, ScrField_script_accuracy, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set; the script interface's 0x922214, 0x922210; a loop
void BroLvl_tunisia_SpawnWithAccuracy_D27C0(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 004D27C0 push ecx
    c.eax = R32(0x921D6Cu);  // 004D27C1 mov eax, [0x00921D6C]
    c.ecx = R32(c.eax + 0x914u);  // 004D27C6 mov ecx, [eax+0x914]
    ua = c.ecx;
    Push(c, c.ebx);  // 004D27CE push ebx
    Push(c, c.ebp);  // 004D27CF push ebp
    Push(c, c.esi);  // 004D27D0 push esi
    Push(c, c.edi);  // 004D27D1 push edi
    if (int32_t(ua) <= 0) goto loc_004D29DE;  // 004D27D2 jle 0x004D29DE
    c.edi = 0u;  // 004D27D8 xor edi, edi
    c.esi = 0x1u;  // 004D27DA mov esi, 0x01
loc_004D27E0:
    c.ebx = c.eax + 0x90Cu;  // 004D27E0 lea ebx, [eax+0x90C]
    c.eax = R32(c.ebx + 0x8u);  // 004D27E6 mov eax, [ebx+0x08]
    c.ebp = c.esi - 0x1u;  // 004D27E9 lea ebp, [esi-0x01]
    if (c.ebp >= c.eax) {  // 004D27EE jb 0x004D27FC
        c.eax = c.esi + 0x3u;  // 004D27F0 lea eax, [esi+0x03]
        Push(c, c.eax);  // 004D27F3 push eax
        Push(c, c.esi);  // 004D27F4 push esi
        c.ecx = c.ebx;  // 004D27F5 mov ecx, ebx
        CallAt(c, 0x00015A90, 0x004D27FC);  // 004D27F7 call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 004D27FC mov eax, [ebx]
    c.ecx = R32(c.eax + c.edi * 1);  // 004D27FE mov ecx, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 004D2801 add eax, edi
    Push(c, c.ecx);  // 004D2803 push ecx
    CallAt(c, R32(0x922214u), 0x004D280A);  // 004D2804 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004D280A add esp, 0x04
    if (c.eax == 0) goto loc_004D29C4;  // 004D280F jz 0x004D29C4
    c.ebx = R32(0x921D6Cu);  // 004D2815 mov ebx, [0x00921D6C]
    c.eax = R32(c.ebx + 0x914u);  // 004D281B mov eax, [ebx+0x914]
    c.ebx = c.ebx + 0x90Cu;  // 004D2821 add ebx, 0x90C
    if (c.ebp >= c.eax) {  // 004D2829 jb 0x004D2837
        c.edx = c.esi + 0x3u;  // 004D282B lea edx, [esi+0x03]
        Push(c, c.edx);  // 004D282E push edx
        Push(c, c.esi);  // 004D282F push esi
        c.ecx = c.ebx;  // 004D2830 mov ecx, ebx
        CallAt(c, 0x00015A90, 0x004D2837);  // 004D2832 call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 004D2837 mov eax, [ebx]
    c.eax = c.eax + c.edi;  // 004D2839 add eax, edi
    c.eax = R32(c.eax);  // 004D283B mov eax, [eax]
    Push(c, c.eax);  // 004D283D push eax
    CallAt(c, R32(0x922210u), 0x004D2844);  // 004D283E call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004D2844 add esp, 0x04
    if (c.eax == 0) goto loc_004D29C4;  // 004D2849 jz 0x004D29C4
    c.ebx = R32(0x921D6Cu);  // 004D284F mov ebx, [0x00921D6C]
    c.eax = R32(c.ebx + 0x914u);  // 004D2855 mov eax, [ebx+0x914]
    c.ebx = c.ebx + 0x90Cu;  // 004D285B add ebx, 0x90C
    if (c.ebp >= c.eax) {  // 004D2863 jb 0x004D2871
        c.eax = c.esi + 0x3u;  // 004D2865 lea eax, [esi+0x03]
        Push(c, c.eax);  // 004D2868 push eax
        Push(c, c.esi);  // 004D2869 push esi
        c.ecx = c.ebx;  // 004D286A mov ecx, ebx
        CallAt(c, 0x00015A90, 0x004D2871);  // 004D286C call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 004D2871 mov eax, [ebx]
    c.edx = R32(c.eax + c.edi * 1);  // 004D2873 mov edx, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 004D2876 add eax, edi
    Push(c, c.ecx);  // 004D2878 push ecx
    c.ecx = c.esp;  // 004D2879 mov ecx, esp
    W32(c.ecx, c.edx);  // 004D287B mov [ecx], edx
    CallAt(c, 0x001297F0, 0x004D2882);  // 004D287D call 0x001297F0
    W32(c.eax, 0x1u);  // 004D2882 mov dword ptr [eax], 0x01
    c.ebx = R32(0x921D6Cu);  // 004D2888 mov ebx, [0x00921D6C]
    c.eax = R32(c.ebx + 0x914u);  // 004D288E mov eax, [ebx+0x914]
    c.ebx = c.ebx + 0x90Cu;  // 004D2894 add ebx, 0x90C
    c.esp = c.esp + 0x4u;  // 004D289A add esp, 0x04
    if (c.ebp >= c.eax) {  // 004D289F jb 0x004D28AD
        c.eax = c.esi + 0x3u;  // 004D28A1 lea eax, [esi+0x03]
        Push(c, c.eax);  // 004D28A4 push eax
        Push(c, c.esi);  // 004D28A5 push esi
        c.ecx = c.ebx;  // 004D28A6 mov ecx, ebx
        CallAt(c, 0x00015A90, 0x004D28AD);  // 004D28A8 call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 004D28AD mov eax, [ebx]
    c.edx = R32(c.eax + c.edi * 1);  // 004D28AF mov edx, [eax+edi*1]
    Push(c, c.ecx);  // 004D28B2 push ecx
    c.ecx = c.esp;  // 004D28B3 mov ecx, esp
    Push(c, 0x4CE760u);  // 004D28B5 push 0x4CE760
    Push(c, 0x0u);  // 004D28BA push 0x00
    Push(c, 0x0u);  // 004D28BC push 0x00
    c.eax = c.eax + c.edi;  // 004D28BE add eax, edi
    Push(c, 0x0u);  // 004D28C0 push 0x00
    Push(c, 0x0u);  // 004D28C2 push 0x00
    W32(c.ecx, c.edx);  // 004D28C4 mov [ecx], edx
    CallAt(c, 0x0011A910, 0x004D28CB);  // 004D28C6 call 0x0011A910
    c.ebx = R32(0x921D6Cu);  // 004D28CB mov ebx, [0x00921D6C]
    c.eax = R32(c.ebx + 0x914u);  // 004D28D1 mov eax, [ebx+0x914]
    c.ebx = c.ebx + 0x90Cu;  // 004D28D7 add ebx, 0x90C
    c.esp = c.esp + 0x18u;  // 004D28DD add esp, 0x18
    if (c.ebp >= c.eax) {  // 004D28E2 jb 0x004D28F0
        c.eax = c.esi + 0x3u;  // 004D28E4 lea eax, [esi+0x03]
        Push(c, c.eax);  // 004D28E7 push eax
        Push(c, c.esi);  // 004D28E8 push esi
        c.ecx = c.ebx;  // 004D28E9 mov ecx, ebx
        CallAt(c, 0x00015A90, 0x004D28F0);  // 004D28EB call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 004D28F0 mov eax, [ebx]
    c.edx = R32(c.eax + c.edi * 1);  // 004D28F2 mov edx, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 004D28F5 add eax, edi
    Push(c, c.ecx);  // 004D28F7 push ecx
    c.ecx = c.esp;  // 004D28F8 mov ecx, esp
    W32(c.ecx, c.edx);  // 004D28FA mov [ecx], edx
    CallAt(c, 0x00192770, 0x004D2901);  // 004D28FC call 0x00192770
    LoadSS(c, 0, R32(0x83F11Cu));  // 004D2901 movss xmm0, dword ptr [0x0083F11C]
    W32(c.eax, c.xmm[0].u[0]);  // 004D2909 movss [eax], xmm0
    c.ebx = R32(0x921D6Cu);  // 004D290D mov ebx, [0x00921D6C]
    c.eax = R32(c.ebx + 0x914u);  // 004D2913 mov eax, [ebx+0x914]
    c.ebx = c.ebx + 0x90Cu;  // 004D2919 add ebx, 0x90C
    c.esp = c.esp + 0x4u;  // 004D291F add esp, 0x04
    if (c.ebp >= c.eax) {  // 004D2924 jb 0x004D2932
        c.eax = c.esi + 0x3u;  // 004D2926 lea eax, [esi+0x03]
        Push(c, c.eax);  // 004D2929 push eax
        Push(c, c.esi);  // 004D292A push esi
        c.ecx = c.ebx;  // 004D292B mov ecx, ebx
        CallAt(c, 0x00015A90, 0x004D2932);  // 004D292D call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 004D2932 mov eax, [ebx]
    c.eax = c.eax + c.edi;  // 004D2934 add eax, edi
    c.eax = R32(c.eax);  // 004D2936 mov eax, [eax]
    Push(c, c.eax);  // 004D2938 push eax
    CallAt(c, 0x0011DB20, 0x004D293E);  // 004D2939 call 0x0011DB20
    c.ebx = c.eax;  // 004D293E mov ebx, eax
    c.esp = c.esp + 0x4u;  // 004D2940 add esp, 0x04
    if (c.ebx == 0) {  // 004D2945 jnz 0x004D294C
        c.ebx = 0x922E94u;  // 004D2947 mov ebx, 0x922E94
    }
    Push(c, 0xEFB05F93u);  // 004D294C push 0xEFB05F93
    c.ecx = c.ebx;  // 004D2951 mov ecx, ebx
    CallAt(c, 0x0011DB70, 0x004D2958);  // 004D2953 call 0x0011DB70
    if (c.eax == 0) {  // 004D295A jnz 0x004D297B
        LoadSS(c, 0, R32(0x922EACu));  // 004D295C movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 004D2964 movss [esp+0x10], xmm0
        c.ecx = R32(c.esp + 0x10u);  // 004D296A mov ecx, [esp+0x10]
        Push(c, c.ecx);  // 004D296E push ecx
        Push(c, 0xEFB05F93u);  // 004D296F push 0xEFB05F93
        c.ecx = c.ebx;  // 004D2974 mov ecx, ebx
        CallAt(c, 0x0011EA10, 0x004D297B);  // 004D2976 call 0x0011EA10
    }
    c.xmm[0] = X86Xmm{};  // 004D297B xorps xmm0, xmm0
    W32(c.eax, c.xmm[0].u[0]);  // 004D297E movss [eax], xmm0
    c.ebx = R32(0x921D6Cu);  // 004D2982 mov ebx, [0x00921D6C]
    c.eax = R32(c.ebx + 0x914u);  // 004D2988 mov eax, [ebx+0x914]
    c.ebx = c.ebx + 0x90Cu;  // 004D298E add ebx, 0x90C
    if (c.ebp >= c.eax) {  // 004D2996 jb 0x004D29A4
        c.edx = c.esi + 0x3u;  // 004D2998 lea edx, [esi+0x03]
        Push(c, c.edx);  // 004D299B push edx
        Push(c, c.esi);  // 004D299C push esi
        c.ecx = c.ebx;  // 004D299D mov ecx, ebx
        CallAt(c, 0x00015A90, 0x004D29A4);  // 004D299F call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 004D29A4 mov eax, [ebx]
    Push(c, c.ecx);  // 004D29A6 push ecx
    c.ecx = c.esp;  // 004D29A7 mov ecx, esp
    Push(c, 0x4CEFF0u);  // 004D29A9 push 0x4CEFF0
    Push(c, 0x0u);  // 004D29AE push 0x00
    Push(c, 0x0u);  // 004D29B0 push 0x00
    c.eax = c.eax + c.edi;  // 004D29B2 add eax, edi
    c.eax = R32(c.eax);  // 004D29B4 mov eax, [eax]
    Push(c, 0x0u);  // 004D29B6 push 0x00
    Push(c, 0x0u);  // 004D29B8 push 0x00
    W32(c.ecx, c.eax);  // 004D29BA mov [ecx], eax
    CallAt(c, 0x0011A910, 0x004D29C1);  // 004D29BC call 0x0011A910
    c.esp = c.esp + 0x18u;  // 004D29C1 add esp, 0x18
loc_004D29C4:
    c.eax = R32(0x921D6Cu);  // 004D29C4 mov eax, [0x00921D6C]
    c.edx = R32(c.eax + 0x914u);  // 004D29C9 mov edx, [eax+0x914]
    c.esi = c.esi + 1u;  // 004D29CF inc esi
    c.ecx = c.esi - 0x1u;  // 004D29D0 lea ecx, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 004D29D3 add edi, 0x04
    if (int32_t(c.ecx) < int32_t(c.edx)) goto loc_004D27E0;  // 004D29D8 jl 0x004D27E0
loc_004D29DE:
    c.edi = Pop(c);  // 004D29DE pop edi
    c.esi = Pop(c);  // 004D29DF pop esi
    c.ebp = Pop(c);  // 004D29E0 pop ebp
    c.ebx = Pop(c);  // 004D29E1 pop ebx
    c.ecx = Pop(c);  // 004D29E2 pop ecx
    return Ret(c);  // 004D29E3 ret
}

// BroLvl_tunisia_Reinforcements (004D8280): the texts reinforcements_01, reinforcements_02, reinforcements_03; calls ScriptString_FromText, BroLvl_tunisia_ReinforcementStuarts, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set
void BroLvl_tunisia_Reinforcements(X86Context& c) {
    Push(c, c.ecx);  // 004D8280 push ecx
    Push(c, c.esi);  // 004D8281 push esi
    Push(c, c.ecx);  // 004D8282 push ecx
    c.ecx = c.esp;  // 004D8283 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 004D8285 mov [esp+0x08], esp
    Push(c, 0x7FF2D8u);  // 004D8289 push 0x7FF2D8
    CallAt(c, 0x0011EB50, 0x004D8293);  // 004D828E call 0x0011EB50
    Push(c, c.ecx);  // 004D8293 push ecx
    c.eax = c.esp;  // 004D8294 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 004D8296 mov [esp+0x0C], esp
    W32(c.eax, 0x0u);  // 004D829A mov dword ptr [eax], 0x00
    CallAt(c, 0x004D61F0, 0x004D82A5);  // 004D82A0 call 0x004D61F0
    c.esp = c.esp + 0x4u;  // 004D82A5 add esp, 0x04
    c.ecx = c.esp;  // 004D82A8 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 004D82AA mov [esp+0x08], esp
    Push(c, 0x7FF2C4u);  // 004D82AE push 0x7FF2C4
    CallAt(c, 0x0011EB50, 0x004D82B8);  // 004D82B3 call 0x0011EB50
    Push(c, c.ecx);  // 004D82B8 push ecx
    c.eax = c.esp;  // 004D82B9 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 004D82BB mov [esp+0x0C], esp
    W32(c.eax, 0x1u);  // 004D82BF mov dword ptr [eax], 0x01
    CallAt(c, 0x004D61F0, 0x004D82CA);  // 004D82C5 call 0x004D61F0
    c.esp = c.esp + 0x4u;  // 004D82CA add esp, 0x04
    c.ecx = c.esp;  // 004D82CD mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 004D82CF mov [esp+0x08], esp
    Push(c, 0x7FF2B0u);  // 004D82D3 push 0x7FF2B0
    CallAt(c, 0x0011EB50, 0x004D82DD);  // 004D82D8 call 0x0011EB50
    Push(c, c.ecx);  // 004D82DD push ecx
    c.eax = c.esp;  // 004D82DE mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 004D82E0 mov [esp+0x0C], esp
    W32(c.eax, 0x2u);  // 004D82E4 mov dword ptr [eax], 0x02
    CallAt(c, 0x004D61F0, 0x004D82EF);  // 004D82EA call 0x004D61F0
    c.esi = R32(0x921D6Cu);  // 004D82EF mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004D82F5 mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004D82FB add esi, 0x90C
    c.esp = c.esp + 0x8u;  // 004D8301 add esp, 0x08
    if (int32_t(c.eax) == 0) {  // 004D8306 jnbe 0x004D8313
        Push(c, 0x4u);  // 004D8308 push 0x04
        Push(c, 0x1u);  // 004D830A push 0x01
        c.ecx = c.esi;  // 004D830C mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D8313);  // 004D830E call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004D8313 mov esi, [esi]
    c.esi = R32(c.esi);  // 004D8315 mov esi, [esi]
    Push(c, c.esi);  // 004D8317 push esi
    CallAt(c, 0x0011DB20, 0x004D831D);  // 004D8318 call 0x0011DB20
    c.esi = c.eax;  // 004D831D mov esi, eax
    c.esp = c.esp + 0x4u;  // 004D831F add esp, 0x04
    if (c.esi == 0) {  // 004D8324 jnz 0x004D832B
        c.esi = 0x922E94u;  // 004D8326 mov esi, 0x922E94
    }
    Push(c, 0xEFB05F93u);  // 004D832B push 0xEFB05F93
    c.ecx = c.esi;  // 004D8330 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004D8337);  // 004D8332 call 0x0011DB70
    if (c.eax == 0) {  // 004D8339 jnz 0x004D835A
        LoadSS(c, 0, R32(0x922EACu));  // 004D833B movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 004D8343 movss [esp+0x04], xmm0
        c.eax = R32(c.esp + 0x4u);  // 004D8349 mov eax, [esp+0x04]
        Push(c, c.eax);  // 004D834D push eax
        Push(c, 0xEFB05F93u);  // 004D834E push 0xEFB05F93
        c.ecx = c.esi;  // 004D8353 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x004D835A);  // 004D8355 call 0x0011EA10
    }
    LoadSS(c, 0, R32(0x83EB20u));  // 004D835A movss xmm0, dword ptr [0x0083EB20]
    W32(c.eax, c.xmm[0].u[0]);  // 004D8362 movss [eax], xmm0
    c.esi = R32(0x921D6Cu);  // 004D8366 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004D836C mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004D8372 add esi, 0x90C
    if (c.eax <= 0x1u) {  // 004D837B jnbe 0x004D8388
        Push(c, 0x5u);  // 004D837D push 0x05
        Push(c, 0x2u);  // 004D837F push 0x02
        c.ecx = c.esi;  // 004D8381 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D8388);  // 004D8383 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004D8388 mov eax, [esi]
    c.eax = c.eax + 0x4u;  // 004D838A add eax, 0x04
    c.eax = R32(c.eax);  // 004D838D mov eax, [eax]
    Push(c, c.eax);  // 004D838F push eax
    CallAt(c, 0x0011DB20, 0x004D8395);  // 004D8390 call 0x0011DB20
    c.esi = c.eax;  // 004D8395 mov esi, eax
    c.esp = c.esp + 0x4u;  // 004D8397 add esp, 0x04
    if (c.esi == 0) {  // 004D839C jnz 0x004D83A3
        c.esi = 0x922E94u;  // 004D839E mov esi, 0x922E94
    }
    Push(c, 0xEFB05F93u);  // 004D83A3 push 0xEFB05F93
    c.ecx = c.esi;  // 004D83A8 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004D83AF);  // 004D83AA call 0x0011DB70
    if (c.eax == 0) {  // 004D83B1 jnz 0x004D83D2
        LoadSS(c, 0, R32(0x922EACu));  // 004D83B3 movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 004D83BB movss [esp+0x04], xmm0
        c.ecx = R32(c.esp + 0x4u);  // 004D83C1 mov ecx, [esp+0x04]
        Push(c, c.ecx);  // 004D83C5 push ecx
        Push(c, 0xEFB05F93u);  // 004D83C6 push 0xEFB05F93
        c.ecx = c.esi;  // 004D83CB mov ecx, esi
        CallAt(c, 0x0011EA10, 0x004D83D2);  // 004D83CD call 0x0011EA10
    }
    LoadSS(c, 0, R32(0x83EB20u));  // 004D83D2 movss xmm0, dword ptr [0x0083EB20]
    W32(c.eax, c.xmm[0].u[0]);  // 004D83DA movss [eax], xmm0
    c.esi = R32(0x921D6Cu);  // 004D83DE mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004D83E4 mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004D83EA add esi, 0x90C
    if (c.eax <= 0x2u) {  // 004D83F3 jnbe 0x004D8400
        Push(c, 0x6u);  // 004D83F5 push 0x06
        Push(c, 0x3u);  // 004D83F7 push 0x03
        c.ecx = c.esi;  // 004D83F9 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004D8400);  // 004D83FB call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004D8400 mov eax, [esi]
    c.eax = c.eax + 0x8u;  // 004D8402 add eax, 0x08
    c.eax = R32(c.eax);  // 004D8405 mov eax, [eax]
    Push(c, c.eax);  // 004D8407 push eax
    CallAt(c, 0x0011DB20, 0x004D840D);  // 004D8408 call 0x0011DB20
    c.esi = c.eax;  // 004D840D mov esi, eax
    c.esp = c.esp + 0x4u;  // 004D840F add esp, 0x04
    if (c.esi == 0) {  // 004D8414 jnz 0x004D841B
        c.esi = 0x922E94u;  // 004D8416 mov esi, 0x922E94
    }
    Push(c, 0xEFB05F93u);  // 004D841B push 0xEFB05F93
    c.ecx = c.esi;  // 004D8420 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004D8427);  // 004D8422 call 0x0011DB70
    if (c.eax == 0) {  // 004D8429 jnz 0x004D844A
        LoadSS(c, 0, R32(0x922EACu));  // 004D842B movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 004D8433 movss [esp+0x04], xmm0
        c.edx = R32(c.esp + 0x4u);  // 004D8439 mov edx, [esp+0x04]
        Push(c, c.edx);  // 004D843D push edx
        Push(c, 0xEFB05F93u);  // 004D843E push 0xEFB05F93
        c.ecx = c.esi;  // 004D8443 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x004D844A);  // 004D8445 call 0x0011EA10
    }
    LoadSS(c, 0, R32(0x83EB20u));  // 004D844A movss xmm0, dword ptr [0x0083EB20]
    W32(c.eax, c.xmm[0].u[0]);  // 004D8452 movss [eax], xmm0
    c.esi = Pop(c);  // 004D8456 pop esi
    c.ecx = Pop(c);  // 004D8457 pop ecx
    return Ret(c);  // 004D8458 ret
}

// BroScr_SetWheelSmokeFxCall_TUNISIA (004D99D0): the texts day; calls HashMap_CopyCtor_PROLOGUE_6, HashMap_Dtor_PROLOGUE, StringMap_Index_PROLOGUE_461120, ScriptString_FromText, Scr_SetMenuStrings
void BroScr_SetWheelSmokeFxCall_TUNISIA(X86Context& c) {
    c.esp = c.esp - 0x2Cu;  // 004D99D0 sub esp, 0x2C
    c.eax = R32(0x921D6Cu);  // 004D99D3 mov eax, [0x00921D6C]
    c.eax = c.eax + 0x57Cu;  // 004D99D8 add eax, 0x57C
    Push(c, c.eax);  // 004D99DD push eax
    c.ecx = c.esp + 0x8u;  // 004D99DE lea ecx, [esp+0x08]
    CallAt(c, 0x00460D40, 0x004D99E7);  // 004D99E2 call 0x00460D40
    c.ecx = c.esp + 0x4u;  // 004D99E7 lea ecx, [esp+0x04]
    CallAt(c, 0x0045EBE0, 0x004D99F0);  // 004D99EB call 0x0045EBE0
    c.ecx = R32(0x921D6Cu);  // 004D99F0 mov ecx, [0x00921D6C]
    c.eax = c.esp;  // 004D99F6 lea eax, [esp]
    Push(c, c.eax);  // 004D99F9 push eax
    c.ecx = c.ecx + 0x57Cu;  // 004D99FA add ecx, 0x57C
    W32(c.esp + 0x4u, 0x438C482Fu);  // 004D9A00 mov dword ptr [esp+0x04], 0x438C482F
    CallAt(c, 0x00461120, 0x004D9A0D);  // 004D9A08 call 0x00461120
    if (R32(c.eax) == 0x0u) {  // 004D9A10 jnz 0x004D9A38
        Push(c, c.ecx);  // 004D9A12 push ecx
        c.ecx = c.esp;  // 004D9A13 mov ecx, esp
        W32(c.esp + 0x4u, c.esp);  // 004D9A15 mov [esp+0x04], esp
        Push(c, 0x7FF364u);  // 004D9A19 push 0x7FF364
        CallAt(c, 0x0011EB50, 0x004D9A23);  // 004D9A1E call 0x0011EB50
        Push(c, c.ecx);  // 004D9A23 push ecx
        c.ecx = R32(c.esp + 0x38u);  // 004D9A24 mov ecx, [esp+0x38]
        c.eax = c.esp;  // 004D9A28 mov eax, esp
        W32(c.esp + 0x8u, c.esp);  // 004D9A2A mov [esp+0x08], esp
        W32(c.eax, c.ecx);  // 004D9A2E mov [eax], ecx
        CallAt(c, 0x0015D170, 0x004D9A35);  // 004D9A30 call 0x0015D170
        c.esp = c.esp + 0x8u;  // 004D9A35 add esp, 0x08
    }
    c.esp = c.esp + 0x2Cu;  // 004D9A38 add esp, 0x2C
    return Ret(c);  // 004D9A3B ret
}

// BroLvl_tunisia_FlakGunCrew (004DC0A0): the texts tunisia_flakgun::GuyDeath, tunisia_flakgun::GuyPain; calls ScrHandle_GetString2B48, ScriptString_Release, Scr_GetArgStrings, DynArray_Resize, Scr_HashName, ScrField_0032BC4B_TUNISIA, ScrIface_Jump9E8, ScriptKeyTable_GetArray, BroScr_PutGunInHand, Scr_StartThread_ent_ent_i_PROLOGUE, Scr_StartThread_ent_ent_PROLOGUE, Scr_Free; the script interface's 0x922214, 0x922520, 0x9221BC, 0x922E0C, 0x922D94, 0x922C8C, 0x922D14; a loop; an SEH frame
void BroLvl_tunisia_FlakGunCrew(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 004DC0A0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 004DC0A6 push 0xFFFFFFFF
    Push(c, 0x34566Fu);  // 004DC0A8 push 0x34566F
    Push(c, c.eax);  // 004DC0AD push eax
    W32(c.fs_base, c.esp);  // 004DC0AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 004DC0B5 sub esp, 0x1C
    Push(c, c.ebx);  // 004DC0B8 push ebx
    Push(c, c.ebp);  // 004DC0B9 push ebp
    c.ebp = R32(c.esp + 0x34u);  // 004DC0BA mov ebp, [esp+0x34]
    Push(c, c.esi);  // 004DC0BE push esi
    Push(c, c.edi);  // 004DC0BF push edi
    Push(c, c.ebp);  // 004DC0C0 push ebp
    CallAt(c, R32(0x922214u), 0x004DC0C7);  // 004DC0C1 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004DC0C7 add esp, 0x04
    if (c.eax == 0) goto loc_004DC30D;  // 004DC0CC jz 0x004DC30D
    c.eax = c.esp + 0x10u;  // 004DC0D2 lea eax, [esp+0x10]
    Push(c, c.eax);  // 004DC0D6 push eax
    c.ecx = c.esp + 0x40u;  // 004DC0D7 lea ecx, [esp+0x40]
    CallAt(c, 0x00119E50, 0x004DC0E0);  // 004DC0DB call 0x00119E50
    c.ecx = R32(c.eax);  // 004DC0E0 mov ecx, [eax]
    c.esi = 0u;  // 004DC0E2 xor esi, esi
    ua = c.ecx; ub = c.esi;
    c.ecx = c.esp + 0x10u;  // 004DC0E6 lea ecx, [esp+0x10]
    SetLow8(c.ebx, (ua == ub) ? 1u : 0u);  // 004DC0EA setz bl
    CallAt(c, 0x0011D640, 0x004DC0F2);  // 004DC0ED call 0x0011D640
    if ((c.ebx & 0xFF) != 0) goto loc_004DC30D;  // 004DC0F4 jnz 0x004DC30D
    W32(c.esp + 0x20u, c.esi);  // 004DC0FA mov [esp+0x20], esi
    W32(c.esp + 0x24u, c.esi);  // 004DC0FE mov [esp+0x24], esi
    W32(c.esp + 0x28u, c.esi);  // 004DC102 mov [esp+0x28], esi
    c.ecx = c.esp + 0x10u;  // 004DC106 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004DC10A push ecx
    c.ecx = c.esp + 0x40u;  // 004DC10B lea ecx, [esp+0x40]
    W32(c.esp + 0x38u, c.esi);  // 004DC10F mov [esp+0x38], esi
    CallAt(c, 0x00119E50, 0x004DC118);  // 004DC113 call 0x00119E50
    Push(c, c.esi);  // 004DC118 push esi
    c.edx = c.esp + 0x24u;  // 004DC119 lea edx, [esp+0x24]
    Push(c, c.edx);  // 004DC11D push edx
    c.ecx = 0xD786B4Cu;  // 004DC11E mov ecx, 0xD786B4C
    Push(c, c.ecx);  // 004DC123 push ecx
    Push(c, c.eax);  // 004DC124 push eax
    W8(c.esp + 0x44u, uint8_t(0x1u));  // 004DC125 mov byte ptr [esp+0x44], 0x01
    CallAt(c, 0x0011F5D0, 0x004DC12F);  // 004DC12A call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 004DC12F add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 004DC132 lea ecx, [esp+0x10]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 004DC136 mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011D640, 0x004DC13F);  // 004DC13A call 0x0011D640
    c.ecx = R32(c.esp + 0x28u);  // 004DC13F mov ecx, [esp+0x28]
    c.edi = 0u;  // 004DC143 xor edi, edi
    c.eax = 0u;  // 004DC145 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.esi)) ? 1u : 0u);  // 004DC149 setnle al
    W32(c.esp + 0x10u, c.edi);  // 004DC14C mov [esp+0x10], edi
    if (c.eax == c.esi) goto loc_004DC2F4;  // 004DC152 jz 0x004DC2F4
loc_004DC158:
    c.eax = 0u;  // 004DC158 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) > int32_t(0x2u)) ? 1u : 0u);  // 004DC15D setnle al
    if (c.eax != c.esi) goto loc_004DC2DA;  // 004DC162 jnz 0x004DC2DA
    if (c.edi >= c.ecx) {  // 004DC16A jb 0x004DC17D
        c.ecx = c.edi + 0x4u;  // 004DC16C lea ecx, [edi+0x04]
        Push(c, c.ecx);  // 004DC16F push ecx
        c.edx = c.edi + 0x1u;  // 004DC170 lea edx, [edi+0x01]
        Push(c, c.edx);  // 004DC173 push edx
        c.ecx = c.esp + 0x28u;  // 004DC174 lea ecx, [esp+0x28]
        CallAt(c, 0x00015A90, 0x004DC17D);  // 004DC178 call 0x00015A90
    }
    c.eax = R32(c.esp + 0x20u);  // 004DC17D mov eax, [esp+0x20]
    c.ebx = c.edi * 4;  // 004DC181 lea ebx, [edi*4]
    c.eax = c.eax + c.ebx;  // 004DC188 add eax, ebx
    c.eax = R32(c.eax);  // 004DC18A mov eax, [eax]
    Push(c, c.esi);  // 004DC18C push esi
    Push(c, c.eax);  // 004DC18D push eax
    CallAt(c, R32(0x922520u), 0x004DC194);  // 004DC18E call [0x00922520]
    c.esi = c.eax;  // 004DC194 mov esi, eax
    Push(c, c.esi);  // 004DC196 push esi
    CallAt(c, R32(0x922214u), 0x004DC19D);  // 004DC197 call [0x00922214]
    c.esp = c.esp + 0xCu;  // 004DC19D add esp, 0x0C
    if (c.eax == 0) goto loc_004DC2DA;  // 004DC1A2 jz 0x004DC2DA
    c.eax = R32(c.esp + 0x40u);  // 004DC1A8 mov eax, [esp+0x40]
    if (c.eax != R32(0x922EB4u)) {  // 004DC1B2 jz 0x004DC1C4
        Push(c, c.eax);  // 004DC1B4 push eax
        Push(c, 0x6730AE8u);  // 004DC1B5 push 0x6730AE8
        Push(c, c.esi);  // 004DC1BA push esi
        CallAt(c, R32(0x9221BCu), 0x004DC1C1);  // 004DC1BB call [0x009221BC]
        c.esp = c.esp + 0xCu;  // 004DC1C1 add esp, 0x0C
    }
    c.ecx = c.esp + 0x14u;  // 004DC1C4 lea ecx, [esp+0x14]
    Push(c, 0x7FF3C0u);  // 004DC1C8 push 0x7FF3C0
    Push(c, c.ecx);  // 004DC1CD push ecx
    CallAt(c, 0x0011D890, 0x004DC1D3);  // 004DC1CE call 0x0011D890
    c.eax = R32(c.eax);  // 004DC1D3 mov eax, [eax]
    Push(c, c.eax);  // 004DC1D5 push eax
    Push(c, 0x6730AE8u);  // 004DC1D6 push 0x6730AE8
    Push(c, c.esi);  // 004DC1DB push esi
    CallAt(c, R32(0x9221BCu), 0x004DC1E2);  // 004DC1DC call [0x009221BC]
    c.edx = c.esp + 0x2Cu;  // 004DC1E2 lea edx, [esp+0x2C]
    Push(c, 0x7FF3A4u);  // 004DC1E6 push 0x7FF3A4
    Push(c, c.edx);  // 004DC1EB push edx
    CallAt(c, 0x0011D890, 0x004DC1F1);  // 004DC1EC call 0x0011D890
    c.eax = R32(c.eax);  // 004DC1F1 mov eax, [eax]
    Push(c, c.eax);  // 004DC1F3 push eax
    Push(c, 0xCE270885u);  // 004DC1F4 push 0xCE270885
    Push(c, c.esi);  // 004DC1F9 push esi
    CallAt(c, R32(0x9221BCu), 0x004DC200);  // 004DC1FA call [0x009221BC]
    c.esp = c.esp + 0x24u;  // 004DC200 add esp, 0x24
    c.eax = c.esp;  // 004DC203 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 004DC205 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 004DC209 mov [eax], esi
    CallAt(c, 0x004BAE20, 0x004DC210);  // 004DC20B call 0x004BAE20
    Push(c, 0x1u);  // 004DC210 push 0x01
    Push(c, c.esi);  // 004DC212 push esi
    W32(c.eax, c.ebp);  // 004DC213 mov [eax], ebp
    CallAt(c, R32(0x922E0Cu), 0x004DC21B);  // 004DC215 call [0x00922E0C]
    Push(c, 0x0u);  // 004DC21B push 0x00
    Push(c, c.esi);  // 004DC21D push esi
    CallAt(c, R32(0x922D94u), 0x004DC224);  // 004DC21E call [0x00922D94]
    Push(c, 0x47800000u);  // 004DC224 push 0x47800000
    Push(c, c.esi);  // 004DC229 push esi
    CallAt(c, R32(0x922C8Cu), 0x004DC230);  // 004DC22A call [0x00922C8C]
    Push(c, 0x1u);  // 004DC230 push 0x01
    Push(c, c.esi);  // 004DC232 push esi
    CallAt(c, R32(0x922D14u), 0x004DC239);  // 004DC233 call [0x00922D14]
    Push(c, c.ebp);  // 004DC239 push ebp
    CallAt(c, 0x0011DB20, 0x004DC23F);  // 004DC23A call 0x0011DB20
    c.esp = c.esp + 0x28u;  // 004DC23F add esp, 0x28
    if (c.eax == 0) {  // 004DC244 jnz 0x004DC24B
        c.eax = 0x922E94u;  // 004DC246 mov eax, 0x922E94
    }
    Push(c, 0x5E241A2Au);  // 004DC24B push 0x5E241A2A
    c.ecx = c.eax;  // 004DC250 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x004DC257);  // 004DC252 call 0x0045CD50
    c.ebp = c.eax;  // 004DC257 mov ebp, eax
    if (c.edi >= R32(c.ebp + 0x8u)) {  // 004DC25C jb 0x004DC26D
        c.eax = c.edi + 0x4u;  // 004DC25E lea eax, [edi+0x04]
        Push(c, c.eax);  // 004DC261 push eax
        c.ecx = c.edi + 0x1u;  // 004DC262 lea ecx, [edi+0x01]
        Push(c, c.ecx);  // 004DC265 push ecx
        c.ecx = c.ebp;  // 004DC266 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x004DC26D);  // 004DC268 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 004DC26D mov eax, [ebp]
    c.eax = c.eax + c.ebx;  // 004DC270 add eax, ebx
    W32(c.eax, c.esi);  // 004DC272 mov [eax], esi
    c.eax = 0x36B1A5u;  // 004DC274 mov eax, 0x36B1A5
    Push(c, c.eax);  // 004DC279 push eax
    Push(c, c.ecx);  // 004DC27A push ecx
    c.eax = c.esp;  // 004DC27B mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 004DC27D mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 004DC281 mov [eax], esi
    CallAt(c, 0x001AD3F0, 0x004DC288);  // 004DC283 call 0x001AD3F0
    c.esp = c.esp + 0x8u;  // 004DC288 add esp, 0x08
    c.edx = c.esp + 0x10u;  // 004DC28B lea edx, [esp+0x10]
    Push(c, c.edx);  // 004DC28F push edx
    c.eax = c.esp + 0x40u;  // 004DC290 lea eax, [esp+0x40]
    Push(c, c.eax);  // 004DC294 push eax
    Push(c, c.ecx);  // 004DC295 push ecx
    c.eax = c.esp;  // 004DC296 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 004DC298 mov [esp+0x28], esp
    Push(c, 0x4DB660u);  // 004DC29C push 0x4DB660
    Push(c, 0x0u);  // 004DC2A1 push 0x00
    Push(c, 0x0u);  // 004DC2A3 push 0x00
    Push(c, 0x0u);  // 004DC2A5 push 0x00
    Push(c, 0x0u);  // 004DC2A7 push 0x00
    W32(c.eax, c.esi);  // 004DC2A9 mov [eax], esi
    CallAt(c, 0x0045AD90, 0x004DC2B0);  // 004DC2AB call 0x0045AD90
    c.esp = c.esp + 0x20u;  // 004DC2B0 add esp, 0x20
    c.ecx = c.esp + 0x3Cu;  // 004DC2B3 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 004DC2B7 push ecx
    Push(c, c.ecx);  // 004DC2B8 push ecx
    c.eax = c.esp;  // 004DC2B9 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 004DC2BB mov [esp+0x24], esp
    Push(c, 0x4DBE60u);  // 004DC2BF push 0x4DBE60
    Push(c, 0x0u);  // 004DC2C4 push 0x00
    Push(c, 0x0u);  // 004DC2C6 push 0x00
    Push(c, 0x0u);  // 004DC2C8 push 0x00
    Push(c, 0x0u);  // 004DC2CA push 0x00
    W32(c.eax, c.esi);  // 004DC2CC mov [eax], esi
    CallAt(c, 0x0045A6D0, 0x004DC2D3);  // 004DC2CE call 0x0045A6D0
    c.ebp = R32(c.esp + 0x58u);  // 004DC2D3 mov ebp, [esp+0x58]
    c.esp = c.esp + 0x1Cu;  // 004DC2D7 add esp, 0x1C
loc_004DC2DA:
    c.ecx = R32(c.esp + 0x28u);  // 004DC2DA mov ecx, [esp+0x28]
    c.edi = c.edi + 1u;  // 004DC2DE inc edi
    c.eax = 0u;  // 004DC2DF xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(c.ecx)) ? 1u : 0u);  // 004DC2E3 setl al
    c.esi = 0u;  // 004DC2E6 xor esi, esi
    W32(c.esp + 0x10u, c.edi);  // 004DC2E8 mov [esp+0x10], edi
    if (c.eax != c.esi) goto loc_004DC158;  // 004DC2EE jnz 0x004DC158
loc_004DC2F4:
    c.eax = R32(c.esp + 0x20u);  // 004DC2F4 mov eax, [esp+0x20]
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 004DC2FA mov dword ptr [esp+0x34], 0xFFFFFFFF
    if (ua == ub) goto loc_004DC30D;  // 004DC302 jz 0x004DC30D
    Push(c, c.eax);  // 004DC304 push eax
    CallAt(c, 0x002F5E10, 0x004DC30A);  // 004DC305 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 004DC30A add esp, 0x04
loc_004DC30D:
    c.ecx = R32(c.esp + 0x2Cu);  // 004DC30D mov ecx, [esp+0x2C]
    c.edi = Pop(c);  // 004DC311 pop edi
    c.esi = Pop(c);  // 004DC312 pop esi
    c.ebp = Pop(c);  // 004DC313 pop ebp
    W32(c.fs_base, c.ecx);  // 004DC314 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004DC31B pop ebx
    c.esp = c.esp + 0x28u;  // 004DC31C add esp, 0x28
    return Ret(c);  // 004DC31F ret
}

// BroLvl_tunisia_FlakGunCrew_Threads (004DC320): a piece of BroLvl_tunisia_FlakGunCrew (+0x280); the crew threads of BroLvl_tunisia_FlakGunCrew; calls ScrField_5E241A2A_IsDefined_TUNISIA, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, Scr_StartThread_ent_ent_hash_PROLOGUE; a loop
void BroLvl_tunisia_FlakGunCrew_Threads(X86Context& c) {
    Push(c, c.ecx);  // 004DC320 push ecx
    Push(c, c.ebx);  // 004DC321 push ebx
    c.ebx = R32(c.esp + 0xCu);  // 004DC322 mov ebx, [esp+0x0C]
    Push(c, c.esi);  // 004DC326 push esi
    Push(c, c.edi);  // 004DC327 push edi
    Push(c, c.ecx);  // 004DC328 push ecx
    c.eax = c.esp;  // 004DC329 mov eax, esp
    c.esi = c.esp + 0x13u;  // 004DC32B lea esi, [esp+0x13]
    W32(c.eax, c.ebx);  // 004DC32F mov [eax], ebx
    CallAt(c, 0x004C9BC0, 0x004DC336);  // 004DC331 call 0x004C9BC0
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 004DC336 mov al, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 004DC338 add esp, 0x04
    if ((c.eax & 0xFF) == 0) goto loc_004DC3DF;  // 004DC33D jz 0x004DC3DF
    c.esi = 0u;  // 004DC343 xor esi, esi
loc_004DC345:
    Push(c, c.ebx);  // 004DC345 push ebx
    CallAt(c, 0x0011DB20, 0x004DC34B);  // 004DC346 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 004DC34B add esp, 0x04
    if (c.eax == 0) {  // 004DC350 jnz 0x004DC357
        c.eax = 0x922E94u;  // 004DC352 mov eax, 0x922E94
    }
    Push(c, 0x5E241A2Au);  // 004DC357 push 0x5E241A2A
    c.ecx = c.eax;  // 004DC35C mov ecx, eax
    CallAt(c, 0x0045CD50, 0x004DC363);  // 004DC35E call 0x0045CD50
    c.eax = R32(c.eax + 0x8u);  // 004DC363 mov eax, [eax+0x08]
    c.ecx = 0u;  // 004DC366 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 004DC36A setl cl
    c.eax = c.ecx;  // 004DC36D mov eax, ecx
    if (c.eax == 0) goto loc_004DC3DF;  // 004DC371 jz 0x004DC3DF
    c.edx = c.esp + 0x18u;  // 004DC373 lea edx, [esp+0x18]
    Push(c, c.edx);  // 004DC377 push edx
    c.eax = c.esp + 0x18u;  // 004DC378 lea eax, [esp+0x18]
    Push(c, c.eax);  // 004DC37C push eax
    Push(c, c.ebx);  // 004DC37D push ebx
    CallAt(c, 0x0011DB20, 0x004DC383);  // 004DC37E call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 004DC383 add esp, 0x04
    if (c.eax == 0) {  // 004DC388 jnz 0x004DC38F
        c.eax = 0x922E94u;  // 004DC38A mov eax, 0x922E94
    }
    Push(c, 0x5E241A2Au);  // 004DC38F push 0x5E241A2A
    c.ecx = c.eax;  // 004DC394 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x004DC39B);  // 004DC396 call 0x0045CD50
    c.edi = c.eax;  // 004DC39B mov edi, eax
    if (c.esi < R32(c.edi + 0x8u)) {  // 004DC3A0 jnb 0x004DC3A9
        c.ecx = R32(c.edi);  // 004DC3A2 mov ecx, [edi]
        c.eax = c.ecx + c.esi * 4;  // 004DC3A4 lea eax, [ecx+esi*4]
        goto loc_004DC3BD;  // 004DC3A7 jmp 0x004DC3BD
    }
    c.eax = c.esi + 0x1u;  // 004DC3A9 lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 004DC3AC lea edx, [eax+0x03]
    Push(c, c.edx);  // 004DC3AF push edx
    Push(c, c.eax);  // 004DC3B0 push eax
    c.ecx = c.edi;  // 004DC3B1 mov ecx, edi
    CallAt(c, 0x00015A90, 0x004DC3B8);  // 004DC3B3 call 0x00015A90
    c.eax = R32(c.edi);  // 004DC3B8 mov eax, [edi]
    c.eax = c.eax + c.esi * 4;  // 004DC3BA lea eax, [eax+esi*4]
loc_004DC3BD:
    c.edx = R32(c.eax);  // 004DC3BD mov edx, [eax]
    Push(c, c.ecx);  // 004DC3BF push ecx
    c.ecx = c.esp;  // 004DC3C0 mov ecx, esp
    Push(c, 0x4DBBD0u);  // 004DC3C2 push 0x4DBBD0
    Push(c, 0x0u);  // 004DC3C7 push 0x00
    Push(c, 0x0u);  // 004DC3C9 push 0x00
    Push(c, 0x0u);  // 004DC3CB push 0x00
    Push(c, 0x0u);  // 004DC3CD push 0x00
    W32(c.ecx, c.edx);  // 004DC3CF mov [ecx], edx
    CallAt(c, 0x0045A9D0, 0x004DC3D6);  // 004DC3D1 call 0x0045A9D0
    c.esp = c.esp + 0x20u;  // 004DC3D6 add esp, 0x20
    c.esi = c.esi + 1u;  // 004DC3D9 inc esi
    goto loc_004DC345;  // 004DC3DA jmp 0x004DC345
loc_004DC3DF:
    c.edi = Pop(c);  // 004DC3DF pop edi
    c.esi = Pop(c);  // 004DC3E0 pop esi
    c.ebx = Pop(c);  // 004DC3E1 pop ebx
    c.ecx = Pop(c);  // 004DC3E2 pop ecx
    return Ret(c);  // 004DC3E3 ret
}

// BroLvl_tunisia_RegisterKeyE0710 (004E0710): keys of the level's map found or inserted; calls HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2
void BroLvl_tunisia_RegisterKeyE0710(X86Context& c) {
    Push(c, c.ebp);  // 004E0710 push ebp
    c.ebp = c.esp;  // 004E0711 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF8u;  // 004E0713 and esp, 0xFFFFFFF8
    c.esp = c.esp - 0x10u;  // 004E0716 sub esp, 0x10
    c.ecx = R32(0x921D6Cu);  // 004E0719 mov ecx, [0x00921D6C]
    Push(c, c.ebx);  // 004E071F push ebx
    Push(c, c.ebp);  // 004E0720 push ebp
    Push(c, c.esi);  // 004E0721 push esi
    Push(c, c.edi);  // 004E0722 push edi
    c.eax = c.esp + 0x10u;  // 004E0723 lea eax, [esp+0x10]
    c.ebx = 0xDA056640u;  // 004E0727 mov ebx, 0xDA056640
    c.edi = 0x18F3A8CEu;  // 004E072C mov edi, 0x18F3A8CE
    Push(c, c.eax);  // 004E0731 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E0732 add ecx, 0x19C
    W32(c.esp + 0x1Cu, c.ebx);  // 004E0738 mov [esp+0x1C], ebx
    W32(c.esp + 0x14u, c.edi);  // 004E073C mov [esp+0x14], edi
    CallAt(c, 0x004641E0, 0x004E0745);  // 004E0740 call 0x004641E0
    c.ecx = c.esp + 0x18u;  // 004E0745 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 004E0749 push ecx
    c.esi = c.eax;  // 004E074A mov esi, eax
    c.edx = c.esp + 0x14u;  // 004E074C lea edx, [esp+0x14]
    Push(c, c.edx);  // 004E0750 push edx
    c.ecx = c.esi;  // 004E0751 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E0758);  // 004E0753 call 0x0045E6D0
    c.eax = R32(c.esp + 0x10u);  // 004E0758 mov eax, [esp+0x10]
    c.ecx = R32(c.esi + 0x8u);  // 004E075C mov ecx, [esi+0x08]
    c.ebp = 0u;  // 004E075F xor ebp, ebp
    if (c.eax == c.ecx) {  // 004E0763 jnz 0x004E0780
        c.eax = c.esp + 0x18u;  // 004E0765 lea eax, [esp+0x18]
        Push(c, c.eax);  // 004E0769 push eax
        c.ecx = c.esp + 0x14u;  // 004E076A lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004E076E push ecx
        c.ecx = c.esi;  // 004E076F mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004E0771 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004E0775 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004E077E);  // 004E0779 call 0x004608A0
        c.eax = R32(c.eax);  // 004E077E mov eax, [eax]
    }
    c.edx = R32(0x8C7178u);  // 004E0780 mov edx, [0x008C7178]
    W32(c.eax + 0xCu, c.edx);  // 004E0786 mov [eax+0x0C], edx
    c.ecx = R32(0x921D6Cu);  // 004E0789 mov ecx, [0x00921D6C]
    c.eax = c.esp + 0x18u;  // 004E078F lea eax, [esp+0x18]
    c.ebx = 0xF80ABE7Bu;  // 004E0793 mov ebx, 0xF80ABE7B
    Push(c, c.eax);  // 004E0798 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E0799 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004E079F mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004E07A3 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E07AC);  // 004E07A7 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E07AC lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E07B0 push ecx
    c.esi = c.eax;  // 004E07B1 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 004E07B3 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004E07B7 push edx
    c.ecx = c.esi;  // 004E07B8 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E07BF);  // 004E07BA call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E07BF mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E07C6 jnz 0x004E07E3
        c.eax = c.esp + 0x18u;  // 004E07C8 lea eax, [esp+0x18]
        Push(c, c.eax);  // 004E07CC push eax
        c.ecx = c.esp + 0x14u;  // 004E07CD lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004E07D1 push ecx
        c.ecx = c.esi;  // 004E07D2 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004E07D4 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004E07D8 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004E07E1);  // 004E07DC call 0x004608A0
        c.eax = R32(c.eax);  // 004E07E1 mov eax, [eax]
    }
    c.edx = R32(0x8C7160u);  // 004E07E3 mov edx, [0x008C7160]
    W32(c.eax + 0xCu, c.edx);  // 004E07E9 mov [eax+0x0C], edx
    c.ecx = R32(0x921D6Cu);  // 004E07EC mov ecx, [0x00921D6C]
    c.eax = c.esp + 0x18u;  // 004E07F2 lea eax, [esp+0x18]
    c.ebx = 0x4FC8CD50u;  // 004E07F6 mov ebx, 0x4FC8CD50
    Push(c, c.eax);  // 004E07FB push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E07FC add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004E0802 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004E0806 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E080F);  // 004E080A call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E080F lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E0813 push ecx
    c.esi = c.eax;  // 004E0814 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 004E0816 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004E081A push edx
    c.ecx = c.esi;  // 004E081B mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E0822);  // 004E081D call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E0822 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E0829 jnz 0x004E0846
        c.eax = c.esp + 0x18u;  // 004E082B lea eax, [esp+0x18]
        Push(c, c.eax);  // 004E082F push eax
        c.ecx = c.esp + 0x14u;  // 004E0830 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004E0834 push ecx
        c.ecx = c.esi;  // 004E0835 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004E0837 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004E083B mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004E0844);  // 004E083F call 0x004608A0
        c.eax = R32(c.eax);  // 004E0844 mov eax, [eax]
    }
    c.edx = R32(0x8C716Cu);  // 004E0846 mov edx, [0x008C716C]
    W32(c.eax + 0xCu, c.edx);  // 004E084C mov [eax+0x0C], edx
    c.ecx = R32(0x921D6Cu);  // 004E084F mov ecx, [0x00921D6C]
    c.eax = c.esp + 0x18u;  // 004E0855 lea eax, [esp+0x18]
    c.ebx = 0xFD8355A5u;  // 004E0859 mov ebx, 0xFD8355A5
    Push(c, c.eax);  // 004E085E push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E085F add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004E0865 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004E0869 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E0872);  // 004E086D call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E0872 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E0876 push ecx
    c.esi = c.eax;  // 004E0877 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 004E0879 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004E087D push edx
    c.ecx = c.esi;  // 004E087E mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E0885);  // 004E0880 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E0885 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E088C jnz 0x004E08A9
        c.eax = c.esp + 0x18u;  // 004E088E lea eax, [esp+0x18]
        Push(c, c.eax);  // 004E0892 push eax
        c.ecx = c.esp + 0x14u;  // 004E0893 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004E0897 push ecx
        c.ecx = c.esi;  // 004E0898 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004E089A mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004E089E mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004E08A7);  // 004E08A2 call 0x004608A0
        c.eax = R32(c.eax);  // 004E08A7 mov eax, [eax]
    }
    c.edx = R32(0x8CDE18u);  // 004E08A9 mov edx, [0x008CDE18]
    W32(c.eax + 0xCu, c.edx);  // 004E08AF mov [eax+0x0C], edx
    c.ecx = R32(0x921D6Cu);  // 004E08B2 mov ecx, [0x00921D6C]
    c.eax = c.esp + 0x18u;  // 004E08B8 lea eax, [esp+0x18]
    c.ebx = 0xB18CB34Bu;  // 004E08BC mov ebx, 0xB18CB34B
    Push(c, c.eax);  // 004E08C1 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E08C2 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004E08C8 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004E08CC mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E08D5);  // 004E08D0 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E08D5 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E08D9 push ecx
    c.esi = c.eax;  // 004E08DA mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 004E08DC lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004E08E0 push edx
    c.ecx = c.esi;  // 004E08E1 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E08E8);  // 004E08E3 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E08E8 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E08EF jnz 0x004E090C
        c.eax = c.esp + 0x18u;  // 004E08F1 lea eax, [esp+0x18]
        Push(c, c.eax);  // 004E08F5 push eax
        c.ecx = c.esp + 0x14u;  // 004E08F6 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004E08FA push ecx
        c.ecx = c.esi;  // 004E08FB mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004E08FD mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004E0901 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004E090A);  // 004E0905 call 0x004608A0
        c.eax = R32(c.eax);  // 004E090A mov eax, [eax]
    }
    c.edx = R32(0x8CDE24u);  // 004E090C mov edx, [0x008CDE24]
    W32(c.eax + 0xCu, c.edx);  // 004E0912 mov [eax+0x0C], edx
    c.ecx = R32(0x921D6Cu);  // 004E0915 mov ecx, [0x00921D6C]
    c.eax = c.esp + 0x18u;  // 004E091B lea eax, [esp+0x18]
    c.ebx = 0x787B3873u;  // 004E091F mov ebx, 0x787B3873
    Push(c, c.eax);  // 004E0924 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E0925 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004E092B mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004E092F mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E0938);  // 004E0933 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E0938 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E093C push ecx
    c.esi = c.eax;  // 004E093D mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 004E093F lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004E0943 push edx
    c.ecx = c.esi;  // 004E0944 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E094B);  // 004E0946 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E094B mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E0952 jnz 0x004E096F
        c.eax = c.esp + 0x18u;  // 004E0954 lea eax, [esp+0x18]
        Push(c, c.eax);  // 004E0958 push eax
        c.ecx = c.esp + 0x14u;  // 004E0959 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004E095D push ecx
        c.ecx = c.esi;  // 004E095E mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004E0960 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004E0964 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004E096D);  // 004E0968 call 0x004608A0
        c.eax = R32(c.eax);  // 004E096D mov eax, [eax]
    }
    c.edx = R32(0x8C7184u);  // 004E096F mov edx, [0x008C7184]
    W32(c.eax + 0xCu, c.edx);  // 004E0975 mov [eax+0x0C], edx
    c.ecx = R32(0x921D6Cu);  // 004E0978 mov ecx, [0x00921D6C]
    c.eax = c.esp + 0x18u;  // 004E097E lea eax, [esp+0x18]
    c.ebx = 0x787B3870u;  // 004E0982 mov ebx, 0x787B3870
    Push(c, c.eax);  // 004E0987 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E0988 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004E098E mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004E0992 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E099B);  // 004E0996 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E099B lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E099F push ecx
    c.esi = c.eax;  // 004E09A0 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 004E09A2 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004E09A6 push edx
    c.ecx = c.esi;  // 004E09A7 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E09AE);  // 004E09A9 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E09AE mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E09B5 jnz 0x004E09D2
        c.eax = c.esp + 0x18u;  // 004E09B7 lea eax, [esp+0x18]
        Push(c, c.eax);  // 004E09BB push eax
        c.ecx = c.esp + 0x14u;  // 004E09BC lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004E09C0 push ecx
        c.ecx = c.esi;  // 004E09C1 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004E09C3 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004E09C7 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004E09D0);  // 004E09CB call 0x004608A0
        c.eax = R32(c.eax);  // 004E09D0 mov eax, [eax]
    }
    c.edx = R32(0x8C75B0u);  // 004E09D2 mov edx, [0x008C75B0]
    W32(c.eax + 0xCu, c.edx);  // 004E09D8 mov [eax+0x0C], edx
    c.ecx = R32(0x921D6Cu);  // 004E09DB mov ecx, [0x00921D6C]
    c.eax = c.esp + 0x18u;  // 004E09E1 lea eax, [esp+0x18]
    c.ebx = 0xB97DAAB1u;  // 004E09E5 mov ebx, 0xB97DAAB1
    Push(c, c.eax);  // 004E09EA push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E09EB add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004E09F1 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004E09F5 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E09FE);  // 004E09F9 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E09FE lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E0A02 push ecx
    c.esi = c.eax;  // 004E0A03 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 004E0A05 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004E0A09 push edx
    c.ecx = c.esi;  // 004E0A0A mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E0A11);  // 004E0A0C call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E0A11 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E0A18 jnz 0x004E0A35
        c.eax = c.esp + 0x18u;  // 004E0A1A lea eax, [esp+0x18]
        Push(c, c.eax);  // 004E0A1E push eax
        c.ecx = c.esp + 0x14u;  // 004E0A1F lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004E0A23 push ecx
        c.ecx = c.esi;  // 004E0A24 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004E0A26 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004E0A2A mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004E0A33);  // 004E0A2E call 0x004608A0
        c.eax = R32(c.eax);  // 004E0A33 mov eax, [eax]
    }
    c.edx = R32(0x8C75A4u);  // 004E0A35 mov edx, [0x008C75A4]
    W32(c.eax + 0xCu, c.edx);  // 004E0A3B mov [eax+0x0C], edx
    c.ecx = R32(0x921D6Cu);  // 004E0A3E mov ecx, [0x00921D6C]
    c.eax = c.esp + 0x18u;  // 004E0A44 lea eax, [esp+0x18]
    c.ebx = 0x21C62BADu;  // 004E0A48 mov ebx, 0x21C62BAD
    Push(c, c.eax);  // 004E0A4D push eax
    c.ecx = c.ecx + 0x19Cu;  // 004E0A4E add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004E0A54 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004E0A58 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004E0A61);  // 004E0A5C call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 004E0A61 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004E0A65 push ecx
    c.esi = c.eax;  // 004E0A66 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 004E0A68 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004E0A6C push edx
    c.ecx = c.esi;  // 004E0A6D mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E0A74);  // 004E0A6F call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004E0A74 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E0A7B jnz 0x004E0AA9
        c.eax = c.esp + 0x18u;  // 004E0A7D lea eax, [esp+0x18]
        Push(c, c.eax);  // 004E0A81 push eax
        c.ecx = c.esp + 0x14u;  // 004E0A82 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004E0A86 push ecx
        c.ecx = c.esi;  // 004E0A87 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004E0A89 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004E0A8D mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004E0A96);  // 004E0A91 call 0x004608A0
        c.eax = R32(c.eax);  // 004E0A96 mov eax, [eax]
        c.edx = R32(0x8C7598u);  // 004E0A98 mov edx, [0x008C7598]
        W32(c.eax + 0xCu, c.edx);  // 004E0A9E mov [eax+0x0C], edx
        c.edi = Pop(c);  // 004E0AA1 pop edi
        c.esi = Pop(c);  // 004E0AA2 pop esi
        c.ebp = Pop(c);  // 004E0AA3 pop ebp
        c.ebx = Pop(c);  // 004E0AA4 pop ebx
        c.esp = c.ebp;  // 004E0AA5 mov esp, ebp
        c.ebp = Pop(c);  // 004E0AA7 pop ebp
        return Ret(c);  // 004E0AA8 ret
    }
    c.ecx = R32(0x8C7598u);  // 004E0AA9 mov ecx, [0x008C7598]
    c.edi = Pop(c);  // 004E0AAF pop edi
    W32(c.eax + 0xCu, c.ecx);  // 004E0AB0 mov [eax+0x0C], ecx
    c.esi = Pop(c);  // 004E0AB3 pop esi
    c.ebp = Pop(c);  // 004E0AB4 pop ebp
    c.ebx = Pop(c);  // 004E0AB5 pop ebx
    c.esp = c.ebp;  // 004E0AB6 mov esp, ebp
    c.ebp = Pop(c);  // 004E0AB8 pop ebp
    return Ret(c);  // 004E0AB9 ret
}

// BroLvl_tunisia_RegisterHalftrackGunnerAnims (004E4DD0): the oran_halftrack_gunner anim set stored and its keys registered; the texts oran_halftrack_gunner; calls StringMap_Index_PROLOGUE_461120, ScriptString_SetText, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2
void BroLvl_tunisia_RegisterHalftrackGunnerAnims(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 004E4DD0 sub esp, 0x10
    c.ecx = R32(0x921D6Cu);  // 004E4DD3 mov ecx, [0x00921D6C]
    Push(c, c.ebx);  // 004E4DD9 push ebx
    Push(c, c.esi);  // 004E4DDA push esi
    Push(c, c.edi);  // 004E4DDB push edi
    Push(c, 0x7F8EE8u);  // 004E4DDC push 0x7F8EE8
    c.eax = c.esp + 0x10u;  // 004E4DE1 lea eax, [esp+0x10]
    c.edi = 0x3AA339EDu;  // 004E4DE5 mov edi, 0x3AA339ED
    Push(c, c.eax);  // 004E4DEA push eax
    c.ecx = c.ecx + 0x238u;  // 004E4DEB add ecx, 0x238
    W32(c.esp + 0x14u, c.edi);  // 004E4DF1 mov [esp+0x14], edi
    CallAt(c, 0x00461120, 0x004E4DFA);  // 004E4DF5 call 0x00461120
    c.ecx = c.eax;  // 004E4DFA mov ecx, eax
    CallAt(c, 0x0011DD20, 0x004E4E01);  // 004E4DFC call 0x0011DD20
    c.ecx = c.esp + 0xCu;  // 004E4E01 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 004E4E05 push ecx
    c.ecx = R32(0x921D6Cu);  // 004E4E06 mov ecx, [0x00921D6C]
    c.ebx = 0x8AA69263u;  // 004E4E0C mov ebx, 0x8AA69263
    c.ecx = c.ecx + 0x19Cu;  // 004E4E11 add ecx, 0x19C
    W32(c.esp + 0x18u, c.ebx);  // 004E4E17 mov [esp+0x18], ebx
    W32(c.esp + 0x10u, c.edi);  // 004E4E1B mov [esp+0x10], edi
    CallAt(c, 0x004641E0, 0x004E4E24);  // 004E4E1F call 0x004641E0
    c.esi = c.eax;  // 004E4E24 mov esi, eax
    c.edx = c.esp + 0x14u;  // 004E4E26 lea edx, [esp+0x14]
    Push(c, c.edx);  // 004E4E2A push edx
    c.eax = c.esp + 0x10u;  // 004E4E2B lea eax, [esp+0x10]
    Push(c, c.eax);  // 004E4E2F push eax
    c.ecx = c.esi;  // 004E4E30 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E4E37);  // 004E4E32 call 0x0045E6D0
    c.eax = R32(c.esp + 0xCu);  // 004E4E37 mov eax, [esp+0x0C]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E4E3E jnz 0x004E4E5F
        c.ecx = c.esp + 0x14u;  // 004E4E40 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004E4E44 push ecx
        c.edx = c.esp + 0x10u;  // 004E4E45 lea edx, [esp+0x10]
        Push(c, c.edx);  // 004E4E49 push edx
        c.ecx = c.esi;  // 004E4E4A mov ecx, esi
        W32(c.esp + 0x1Cu, c.ebx);  // 004E4E4C mov [esp+0x1C], ebx
        W32(c.esp + 0x20u, 0x0u);  // 004E4E50 mov dword ptr [esp+0x20], 0x00
        CallAt(c, 0x004608A0, 0x004E4E5D);  // 004E4E58 call 0x004608A0
        c.eax = R32(c.eax);  // 004E4E5D mov eax, [eax]
    }
    c.ecx = R32(0x8C7148u);  // 004E4E5F mov ecx, [0x008C7148]
    W32(c.eax + 0xCu, c.ecx);  // 004E4E65 mov [eax+0x0C], ecx
    c.ecx = R32(0x921D6Cu);  // 004E4E68 mov ecx, [0x00921D6C]
    c.edx = c.esp + 0x14u;  // 004E4E6E lea edx, [esp+0x14]
    c.ebx = 0x7B125415u;  // 004E4E72 mov ebx, 0x7B125415
    Push(c, c.edx);  // 004E4E77 push edx
    c.ecx = c.ecx + 0x19Cu;  // 004E4E78 add ecx, 0x19C
    W32(c.esp + 0x10u, c.ebx);  // 004E4E7E mov [esp+0x10], ebx
    W32(c.esp + 0x18u, c.edi);  // 004E4E82 mov [esp+0x18], edi
    CallAt(c, 0x004641E0, 0x004E4E8B);  // 004E4E86 call 0x004641E0
    c.esi = c.eax;  // 004E4E8B mov esi, eax
    c.eax = c.esp + 0xCu;  // 004E4E8D lea eax, [esp+0x0C]
    Push(c, c.eax);  // 004E4E91 push eax
    c.ecx = c.esp + 0x18u;  // 004E4E92 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 004E4E96 push ecx
    c.ecx = c.esi;  // 004E4E97 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E4E9E);  // 004E4E99 call 0x0045E6D0
    c.eax = R32(c.esp + 0x14u);  // 004E4E9E mov eax, [esp+0x14]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E4EA5 jnz 0x004E4EC6
        c.edx = c.esp + 0x14u;  // 004E4EA7 lea edx, [esp+0x14]
        Push(c, c.edx);  // 004E4EAB push edx
        c.eax = c.esp + 0x10u;  // 004E4EAC lea eax, [esp+0x10]
        Push(c, c.eax);  // 004E4EB0 push eax
        c.ecx = c.esi;  // 004E4EB1 mov ecx, esi
        W32(c.esp + 0x1Cu, c.ebx);  // 004E4EB3 mov [esp+0x1C], ebx
        W32(c.esp + 0x20u, 0x0u);  // 004E4EB7 mov dword ptr [esp+0x20], 0x00
        CallAt(c, 0x004608A0, 0x004E4EC4);  // 004E4EBF call 0x004608A0
        c.eax = R32(c.eax);  // 004E4EC4 mov eax, [eax]
    }
    c.ecx = R32(0x8C7154u);  // 004E4EC6 mov ecx, [0x008C7154]
    W32(c.eax + 0xCu, c.ecx);  // 004E4ECC mov [eax+0x0C], ecx
    c.ecx = R32(0x921D6Cu);  // 004E4ECF mov ecx, [0x00921D6C]
    c.edx = c.esp + 0x14u;  // 004E4ED5 lea edx, [esp+0x14]
    c.ebx = 0x1AF1B43u;  // 004E4ED9 mov ebx, 0x1AF1B43
    Push(c, c.edx);  // 004E4EDE push edx
    c.ecx = c.ecx + 0x19Cu;  // 004E4EDF add ecx, 0x19C
    W32(c.esp + 0x10u, c.ebx);  // 004E4EE5 mov [esp+0x10], ebx
    W32(c.esp + 0x18u, c.edi);  // 004E4EE9 mov [esp+0x18], edi
    CallAt(c, 0x004641E0, 0x004E4EF2);  // 004E4EED call 0x004641E0
    c.esi = c.eax;  // 004E4EF2 mov esi, eax
    c.eax = c.esp + 0xCu;  // 004E4EF4 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 004E4EF8 push eax
    c.ecx = c.esp + 0x18u;  // 004E4EF9 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 004E4EFD push ecx
    c.ecx = c.esi;  // 004E4EFE mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004E4F05);  // 004E4F00 call 0x0045E6D0
    c.eax = R32(c.esp + 0x14u);  // 004E4F05 mov eax, [esp+0x14]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004E4F0C jnz 0x004E4F3D
        c.edx = c.esp + 0x14u;  // 004E4F0E lea edx, [esp+0x14]
        Push(c, c.edx);  // 004E4F12 push edx
        c.eax = c.esp + 0x10u;  // 004E4F13 lea eax, [esp+0x10]
        Push(c, c.eax);  // 004E4F17 push eax
        c.ecx = c.esi;  // 004E4F18 mov ecx, esi
        W32(c.esp + 0x1Cu, c.ebx);  // 004E4F1A mov [esp+0x1C], ebx
        W32(c.esp + 0x20u, 0x0u);  // 004E4F1E mov dword ptr [esp+0x20], 0x00
        CallAt(c, 0x004608A0, 0x004E4F2B);  // 004E4F26 call 0x004608A0
        c.eax = R32(c.eax);  // 004E4F2B mov eax, [eax]
        c.ecx = R32(0x8C713Cu);  // 004E4F2D mov ecx, [0x008C713C]
        c.edi = Pop(c);  // 004E4F33 pop edi
        c.esi = Pop(c);  // 004E4F34 pop esi
        W32(c.eax + 0xCu, c.ecx);  // 004E4F35 mov [eax+0x0C], ecx
        c.ebx = Pop(c);  // 004E4F38 pop ebx
        c.esp = c.esp + 0x10u;  // 004E4F39 add esp, 0x10
        return Ret(c);  // 004E4F3C ret
    }
    c.edx = R32(0x8C713Cu);  // 004E4F3D mov edx, [0x008C713C]
    c.edi = Pop(c);  // 004E4F43 pop edi
    c.esi = Pop(c);  // 004E4F44 pop esi
    W32(c.eax + 0xCu, c.edx);  // 004E4F45 mov [eax+0x0C], edx
    c.ebx = Pop(c);  // 004E4F48 pop ebx
    c.esp = c.esp + 0x10u;  // 004E4F49 add esp, 0x10
    return Ret(c);  // 004E4F4C ret
}

// BroLvl_tunisia_AttachDroneDriver (004E6170): the texts driver, script_model, drone_driver, tag_driver; calls ScriptString_FromRep, ScriptString_Equals, ScrObj_GetString_B18, ScriptString_Release, ScriptString_FromText, ScriptString_Copy, ScrHandle_GetString2C40, Scr_HashScriptString, StringMap_Index_PROLOGUE_461120, ScrField_Slot_55576ED6, ScriptString_Assign, ScrField_Slot_D91E5C5B, ScriptString_SetText, ScrField_Slot_E2A39A33, DynArray_PushBack, ScrField_Slot_E104FD5C, Scr_StartThread_ent_ent_str_PROLOGUE; the script interface's 0x922C44, 0x9225F0, 0x9224F4; an SEH frame
void BroLvl_tunisia_AttachDroneDriver(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, 0xFFFFFFFFu);  // 004E6170 push 0xFFFFFFFF
    Push(c, 0x345A6Au);  // 004E6172 push 0x345A6A
    c.eax = R32(c.fs_base);  // 004E6177 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004E617D push eax
    W32(c.fs_base, c.esp);  // 004E617E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 004E6185 sub esp, 0x1C
    Push(c, c.ebx);  // 004E6188 push ebx
    Push(c, c.esi);  // 004E6189 push esi
    Push(c, c.edi);  // 004E618A push edi
    LoadSS(c, 1, R32(c.esp + 0x44u));  // 004E618B movss xmm1, dword ptr [esp+0x44]
    LoadSS(c, 0, R32(0x922EB8u));  // 004E6191 movss xmm0, dword ptr [0x00922EB8]
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    c.xmm[1] = X86Xmm{};  // 004E619C xorps xmm1, xmm1
    SetHigh8(c.eax, LahfOf(fa, fb));  // 004E619F lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.esp + 0x30u, 0x0u);  // 004E61A3 mov dword ptr [esp+0x30], 0x00
    if (EvenParity(ua & ub)) goto loc_004E61F5;  // 004E61AB jp 0x004E61F5
    LoadSS(c, 2, R32(c.esp + 0x48u));  // 004E61AD movss xmm2, dword ptr [esp+0x48]
    SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], c.xmm[0].f[0]));  // 004E61B6 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_004E61F5;  // 004E61BA jp 0x004E61F5
    LoadSS(c, 2, R32(c.esp + 0x4Cu));  // 004E61BC movss xmm2, dword ptr [esp+0x4C]
    SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], c.xmm[0].f[0]));  // 004E61C5 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_004E61F5;  // 004E61C9 jp 0x004E61F5
    W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 004E61CB movss [esp+0x1C], xmm1
    c.eax = R32(c.esp + 0x1Cu);  // 004E61D1 mov eax, [esp+0x1C]
    W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 004E61D5 movss [esp+0x20], xmm1
    c.ecx = R32(c.esp + 0x20u);  // 004E61DB mov ecx, [esp+0x20]
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 004E61DF movss [esp+0x24], xmm1
    c.edx = R32(c.esp + 0x24u);  // 004E61E5 mov edx, [esp+0x24]
    W32(c.esp + 0x44u, c.eax);  // 004E61E9 mov [esp+0x44], eax
    W32(c.esp + 0x48u, c.ecx);  // 004E61ED mov [esp+0x48], ecx
    W32(c.esp + 0x4Cu, c.edx);  // 004E61F1 mov [esp+0x4C], edx
loc_004E61F5:
    LoadSS(c, 2, R32(c.esp + 0x50u));  // 004E61F5 movss xmm2, dword ptr [esp+0x50]
    SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], c.xmm[0].f[0]));  // 004E61FE lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_004E624C;  // 004E6202 jp 0x004E624C
    LoadSS(c, 2, R32(c.esp + 0x54u));  // 004E6204 movss xmm2, dword ptr [esp+0x54]
    SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], c.xmm[0].f[0]));  // 004E620D lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_004E624C;  // 004E6211 jp 0x004E624C
    LoadSS(c, 2, R32(c.esp + 0x58u));  // 004E6213 movss xmm2, dword ptr [esp+0x58]
    SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], c.xmm[0].f[0]));  // 004E621C lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_004E624C;  // 004E6220 jp 0x004E624C
    W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 004E6222 movss [esp+0x1C], xmm1
    c.eax = R32(c.esp + 0x1Cu);  // 004E6228 mov eax, [esp+0x1C]
    W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 004E622C movss [esp+0x20], xmm1
    c.ecx = R32(c.esp + 0x20u);  // 004E6232 mov ecx, [esp+0x20]
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 004E6236 movss [esp+0x24], xmm1
    c.edx = R32(c.esp + 0x24u);  // 004E623C mov edx, [esp+0x24]
    W32(c.esp + 0x50u, c.eax);  // 004E6240 mov [esp+0x50], eax
    W32(c.esp + 0x54u, c.ecx);  // 004E6244 mov [esp+0x54], ecx
    W32(c.esp + 0x58u, c.edx);  // 004E6248 mov [esp+0x58], edx
loc_004E624C:
    Push(c, 0x0u);  // 004E624C push 0x00
    c.ecx = c.esp + 0x14u;  // 004E624E lea ecx, [esp+0x14]
    CallAt(c, 0x0011D5D0, 0x004E6257);  // 004E6252 call 0x0011D5D0
    c.eax = c.esp + 0x40u;  // 004E6257 lea eax, [esp+0x40]
    Push(c, 0x7FC068u);  // 004E625B push 0x7FC068
    SetLow8(c.ebx, 0x1u);  // 004E6260 mov bl, 0x01
    Push(c, c.eax);  // 004E6262 push eax
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 004E6263 mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D7C0, 0x004E626C);  // 004E6267 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004E626C add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_004E6490;  // 004E6271 jz 0x004E6490
    c.ecx = c.esp + 0x14u;  // 004E6277 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 004E627B push ecx
    c.ecx = c.esp + 0x40u;  // 004E627C lea ecx, [esp+0x40]
    CallAt(c, 0x00119D00, 0x004E6285);  // 004E6280 call 0x00119D00
    Push(c, 0x83AB98u);  // 004E6285 push 0x83AB98
    Push(c, c.eax);  // 004E628A push eax
    W8(c.esp + 0x38u, uint8_t(0x2u));  // 004E628B mov byte ptr [esp+0x38], 0x02
    CallAt(c, 0x0011D7C0, 0x004E6295);  // 004E6290 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004E6295 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 004E6298 lea ecx, [esp+0x14]
    W8(c.esp + 0xFu, uint8_t((c.eax & 0xFF)));  // 004E629C mov byte ptr [esp+0x0F], al
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 004E62A0 mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x004E62A9);  // 004E62A4 call 0x0011D640
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xFu)));  // 004E62A9 mov al, byte ptr [esp+0x0F]
    if ((c.eax & 0xFF) != 0) {  // 004E62AF jz 0x004E6330
        Push(c, 0x7FC058u);  // 004E62B1 push 0x7FC058
        c.ecx = c.esp + 0x18u;  // 004E62B6 lea ecx, [esp+0x18]
        CallAt(c, 0x0011EB50, 0x004E62BF);  // 004E62BA call 0x0011EB50
        Push(c, c.ecx);  // 004E62BF push ecx
        c.edx = c.esp + 0x18u;  // 004E62C0 lea edx, [esp+0x18]
        c.ecx = c.esp;  // 004E62C4 mov ecx, esp
        W32(c.esp + 0x1Cu, c.esp);  // 004E62C6 mov [esp+0x1C], esp
        Push(c, c.edx);  // 004E62CA push edx
        W8(c.esp + 0x38u, uint8_t(0x3u));  // 004E62CB mov byte ptr [esp+0x38], 0x03
        CallAt(c, 0x0011D5E0, 0x004E62D5);  // 004E62D0 call 0x0011D5E0
        c.esi = R32(c.esp + 0x40u);  // 004E62D5 mov esi, [esp+0x40]
        Push(c, c.esi);  // 004E62D9 push esi
        CallAt(c, R32(0x922C44u), 0x004E62E0);  // 004E62DA call [0x00922C44]
        c.esp = c.esp + 0x8u;  // 004E62E0 add esp, 0x08
        c.ecx = c.esp + 0x14u;  // 004E62E3 lea ecx, [esp+0x14]
        W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 004E62E7 mov byte ptr [esp+0x30], bl
        CallAt(c, 0x0011D640, 0x004E62F0);  // 004E62EB call 0x0011D640
        c.eax = c.esp + 0x14u;  // 004E62F0 lea eax, [esp+0x14]
        Push(c, c.eax);  // 004E62F4 push eax
        c.ecx = c.esp + 0x40u;  // 004E62F5 lea ecx, [esp+0x40]
        CallAt(c, 0x0011A170, 0x004E62FE);  // 004E62F9 call 0x0011A170
        Push(c, c.eax);  // 004E62FE push eax
        c.ecx = c.esp + 0x1Cu;  // 004E62FF lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 004E6303 push ecx
        W8(c.esp + 0x38u, uint8_t(0x4u));  // 004E6304 mov byte ptr [esp+0x38], 0x04
        CallAt(c, 0x0011D8B0, 0x004E630E);  // 004E6309 call 0x0011D8B0
        c.ecx = R32(0x921D6Cu);  // 004E630E mov ecx, [0x00921D6C]
        c.esp = c.esp + 0x8u;  // 004E6314 add esp, 0x08
        Push(c, c.eax);  // 004E6317 push eax
        c.ecx = c.ecx + 0x238u;  // 004E6318 add ecx, 0x238
        CallAt(c, 0x00461120, 0x004E6323);  // 004E631E call 0x00461120
        Push(c, c.eax);  // 004E6323 push eax
        Push(c, c.esi);  // 004E6324 push esi
        CallAt(c, R32(0x9225F0u), 0x004E632B);  // 004E6325 call [0x009225F0]
        goto loc_004E63D3;  // 004E632B jmp 0x004E63D3
    }
    c.edx = R32(0x921D6Cu);  // 004E6330 mov edx, [0x00921D6C]
    c.eax = R32(c.edx + 0x7F8u);  // 004E6336 mov eax, [edx+0x7F8]
    c.esi = R32(c.esp + 0x3Cu);  // 004E633C mov esi, [esp+0x3C]
    if (c.esi == c.eax) goto loc_004E63E3;  // 004E6342 jz 0x004E63E3
    c.eax = c.esp + 0x14u;  // 004E6348 lea eax, [esp+0x14]
    Push(c, c.eax);  // 004E634C push eax
    c.ecx = c.esp + 0x40u;  // 004E634D lea ecx, [esp+0x40]
    CallAt(c, 0x0011A170, 0x004E6356);  // 004E6351 call 0x0011A170
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x14u;  // 004E6359 lea ecx, [esp+0x14]
    W8(c.esp + 0xFu, uint8_t((ua != ub) ? 1u : 0u));  // 004E635D setnz byte ptr [esp+0x0F]
    CallAt(c, 0x0011D640, 0x004E6367);  // 004E6362 call 0x0011D640
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xFu)));  // 004E6367 mov al, byte ptr [esp+0x0F]
    if ((c.eax & 0xFF) != 0) {  // 004E636D jz 0x004E63A8
        c.ecx = c.esp + 0x14u;  // 004E636F lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004E6373 push ecx
        c.ecx = c.esp + 0x40u;  // 004E6374 lea ecx, [esp+0x40]
        CallAt(c, 0x0011A170, 0x004E637D);  // 004E6378 call 0x0011A170
        Push(c, c.eax);  // 004E637D push eax
        Push(c, c.ecx);  // 004E637E push ecx
        c.eax = c.esp;  // 004E637F mov eax, esp
        W8(c.esp + 0x38u, uint8_t(0x5u));  // 004E6381 mov byte ptr [esp+0x38], 0x05
        W32(c.esp + 0x20u, c.esp);  // 004E6386 mov [esp+0x20], esp
        W32(c.eax, c.esi);  // 004E638A mov [eax], esi
        CallAt(c, 0x00129610, 0x004E6391);  // 004E638C call 0x00129610
        c.esp = c.esp + 0x4u;  // 004E6391 add esp, 0x04
        c.ecx = c.eax;  // 004E6394 mov ecx, eax
        CallAt(c, 0x0011D600, 0x004E639B);  // 004E6396 call 0x0011D600
        c.ecx = c.esp + 0x14u;  // 004E639B lea ecx, [esp+0x14]
        W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 004E639F mov byte ptr [esp+0x30], bl
        CallAt(c, 0x0011D640, 0x004E63A8);  // 004E63A3 call 0x0011D640
    }
    Push(c, 0x7FC068u);  // 004E63A8 push 0x7FC068
    c.ecx = c.esp + 0x18u;  // 004E63AD lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004E63B6);  // 004E63B1 call 0x0011EB50
    Push(c, c.ecx);  // 004E63B6 push ecx
    c.edx = c.esp + 0x18u;  // 004E63B7 lea edx, [esp+0x18]
    c.ecx = c.esp;  // 004E63BB mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004E63BD mov [esp+0x1C], esp
    Push(c, c.edx);  // 004E63C1 push edx
    W8(c.esp + 0x38u, uint8_t(0x6u));  // 004E63C2 mov byte ptr [esp+0x38], 0x06
    CallAt(c, 0x0011D5E0, 0x004E63CC);  // 004E63C7 call 0x0011D5E0
    Push(c, c.esi);  // 004E63CC push esi
    CallAt(c, R32(0x922C44u), 0x004E63D3);  // 004E63CD call [0x00922C44]
loc_004E63D3:
    c.ecx = c.esp + 0x1Cu;  // 004E63D3 lea ecx, [esp+0x1C]
    c.esp = c.esp + 0x8u;  // 004E63D7 add esp, 0x08
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 004E63DA mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x004E63E3);  // 004E63DE call 0x0011D640
loc_004E63E3:
    Push(c, 0x7F5C28u);  // 004E63E3 push 0x7F5C28
    Push(c, c.ecx);  // 004E63E8 push ecx
    c.eax = c.esp;  // 004E63E9 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 004E63EB mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 004E63EF mov [eax], esi
    CallAt(c, 0x0012CBB0, 0x004E63F6);  // 004E63F1 call 0x0012CBB0
    c.esp = c.esp + 0x4u;  // 004E63F6 add esp, 0x04
    c.ecx = c.eax;  // 004E63F9 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x004E6400);  // 004E63FB call 0x0011DD20
    Push(c, 0x7F5C28u);  // 004E6400 push 0x7F5C28
    c.ecx = c.esp + 0x14u;  // 004E6405 lea ecx, [esp+0x14]
    CallAt(c, 0x0011DD20, 0x004E640E);  // 004E6409 call 0x0011DD20
    c.edi = R32(c.esp + 0x38u);  // 004E640E mov edi, [esp+0x38]
    c.eax = c.esp + 0x3Cu;  // 004E6412 lea eax, [esp+0x3C]
    Push(c, c.eax);  // 004E6416 push eax
    Push(c, c.ecx);  // 004E6417 push ecx
    c.eax = c.esp;  // 004E6418 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 004E641A mov [esp+0x20], esp
    W32(c.eax, c.edi);  // 004E641E mov [eax], edi
    CallAt(c, 0x00146C40, 0x004E6425);  // 004E6420 call 0x00146C40
    c.esp = c.esp + 0x4u;  // 004E6425 add esp, 0x04
    c.ecx = c.eax;  // 004E6428 mov ecx, eax
    CallAt(c, 0x00015B50, 0x004E642F);  // 004E642A call 0x00015B50
    Push(c, 0x0u);  // 004E642F push 0x00
    c.ecx = c.esp + 0x54u;  // 004E6431 lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 004E6435 push ecx
    c.edx = c.esp + 0x4Cu;  // 004E6436 lea edx, [esp+0x4C]
    Push(c, c.edx);  // 004E643A push edx
    c.eax = c.esp + 0x1Cu;  // 004E643B lea eax, [esp+0x1C]
    Push(c, c.eax);  // 004E643F push eax
    Push(c, c.edi);  // 004E6440 push edi
    Push(c, c.esi);  // 004E6441 push esi
    CallAt(c, R32(0x9224F4u), 0x004E6448);  // 004E6442 call [0x009224F4]
    c.ecx = c.esp + 0x2Cu;  // 004E6448 lea ecx, [esp+0x2C]
    c.esp = c.esp + 0x18u;  // 004E644C add esp, 0x18
    Push(c, c.ecx);  // 004E644F push ecx
    Push(c, c.ecx);  // 004E6450 push ecx
    c.eax = c.esp;  // 004E6451 mov eax, esp
    W32(c.esp + 0x1Cu, c.esi);  // 004E6453 mov [esp+0x1C], esi
    W32(c.eax, c.edi);  // 004E6457 mov [eax], edi
    CallAt(c, 0x00146CE0, 0x004E645E);  // 004E6459 call 0x00146CE0
    c.esp = c.esp + 0x4u;  // 004E645E add esp, 0x04
    c.ecx = c.eax;  // 004E6461 mov ecx, eax
    CallAt(c, 0x00015B50, 0x004E6468);  // 004E6463 call 0x00015B50
    c.edx = c.esp + 0x10u;  // 004E6468 lea edx, [esp+0x10]
    Push(c, c.edx);  // 004E646C push edx
    c.eax = c.esp + 0x40u;  // 004E646D lea eax, [esp+0x40]
    Push(c, c.eax);  // 004E6471 push eax
    Push(c, c.ecx);  // 004E6472 push ecx
    c.eax = c.esp;  // 004E6473 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 004E6475 mov [esp+0x24], esp
    Push(c, 0x4DECB0u);  // 004E6479 push 0x4DECB0
    Push(c, 0x0u);  // 004E647E push 0x00
    Push(c, 0x0u);  // 004E6480 push 0x00
    Push(c, 0x0u);  // 004E6482 push 0x00
    Push(c, 0x0u);  // 004E6484 push 0x00
    W32(c.eax, c.edi);  // 004E6486 mov [eax], edi
    CallAt(c, 0x0045B3B0, 0x004E648D);  // 004E6488 call 0x0045B3B0
    c.esp = c.esp + 0x20u;  // 004E648D add esp, 0x20
loc_004E6490:
    c.ecx = c.esp + 0x10u;  // 004E6490 lea ecx, [esp+0x10]
    W8(c.esp + 0x30u, uint8_t(0x0u));  // 004E6494 mov byte ptr [esp+0x30], 0x00
    CallAt(c, 0x0011D640, 0x004E649E);  // 004E6499 call 0x0011D640
    c.ecx = c.esp + 0x40u;  // 004E649E lea ecx, [esp+0x40]
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 004E64A2 mov dword ptr [esp+0x30], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004E64AF);  // 004E64AA call 0x0011D640
    c.ecx = R32(c.esp + 0x28u);  // 004E64AF mov ecx, [esp+0x28]
    c.edi = Pop(c);  // 004E64B3 pop edi
    c.esi = Pop(c);  // 004E64B4 pop esi
    W32(c.fs_base, c.ecx);  // 004E64B5 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004E64BC pop ebx
    c.esp = c.esp + 0x28u;  // 004E64BD add esp, 0x28
    return Ret(c);  // 004E64C0 ret
}

// BroLvl_tunisia_Event6Vehicles_Setup (004E7CF0): a piece of BroLvl_tunisia_Event6Vehicles (+0x750); the vehicle set-up calls of BroLvl_tunisia_Event6Vehicles; calls FUN_004e0710, FUN_004e0ac0, FUN_004e2aa0, FUN_004e2ee0, FUN_004e3510, FUN_004e3b40, FUN_004e4170, FUN_004e47a0, FUN_004e4dd0; no return of its own (runs on or jumps on)
void BroLvl_tunisia_Event6Vehicles_Setup(X86Context& c) {
    CallAt(c, 0x004E0710, 0x004E7CF5);  // 004E7CF0 call 0x004E0710
    CallAt(c, 0x004E0AC0, 0x004E7CFA);  // 004E7CF5 call 0x004E0AC0
    CallAt(c, 0x004E2AA0, 0x004E7CFF);  // 004E7CFA call 0x004E2AA0
    CallAt(c, 0x004E2EE0, 0x004E7D04);  // 004E7CFF call 0x004E2EE0
    CallAt(c, 0x004E3510, 0x004E7D09);  // 004E7D04 call 0x004E3510
    CallAt(c, 0x004E3B40, 0x004E7D0E);  // 004E7D09 call 0x004E3B40
    CallAt(c, 0x004E4170, 0x004E7D13);  // 004E7D0E call 0x004E4170
    CallAt(c, 0x004E47A0, 0x004E7D18);  // 004E7D13 call 0x004E47A0
    return Jump(c, 0x004E4DD0);  // 004E7D18 jmp 0x004E4DD0
}

// LevelScript_tunisia_Main (004E8DF0): the texts InternalMain, entrypoint.inl; calls Scr_Alloc, FUN_004ea9f0, anim_wad_Anim_Ctor_PROLOGUE; the script interface's 0x9229EC, 0x9229F0, 0x922928, 0x92216C; an SEH frame
void LevelScript_tunisia_Main(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 004E8DF0 push 0xFFFFFFFF
    Push(c, 0x345C3Cu);  // 004E8DF2 push 0x345C3C
    c.eax = R32(c.fs_base);  // 004E8DF7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004E8DFD push eax
    W32(c.fs_base, c.esp);  // 004E8DFE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004E8E05 push ecx
    Push(c, 0x4u);  // 004E8E06 push 0x04
    Push(c, 0x950u);  // 004E8E08 push 0x950
    CallAt(c, 0x002FB3D0, 0x004E8E12);  // 004E8E0D call 0x002FB3D0
    c.esp = c.esp + 0x8u;  // 004E8E12 add esp, 0x08
    W32(c.esp, c.eax);  // 004E8E15 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 004E8E1A mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 004E8E22 jz 0x004E8E2D
        c.ecx = c.eax;  // 004E8E24 mov ecx, eax
        CallAt(c, 0x004EA9F0, 0x004E8E2B);  // 004E8E26 call 0x004EA9F0
        goto loc_004E8E2F;  // 004E8E2B jmp 0x004E8E2F
    }
    c.eax = 0u;  // 004E8E2D xor eax, eax
loc_004E8E2F:
    Push(c, c.esi);  // 004E8E2F push esi
    Push(c, 0x4u);  // 004E8E30 push 0x04
    Push(c, 0x19Cu);  // 004E8E32 push 0x19C
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 004E8E37 mov dword ptr [esp+0x18], 0xFFFFFFFF
    W32(0x921D74u, c.eax);  // 004E8E3F mov [0x00921D74], eax
    W32(0x921D6Cu, c.eax);  // 004E8E44 mov [0x00921D6C], eax
    W32(0x922EF8u, c.eax);  // 004E8E49 mov [0x00922EF8], eax
    W32(0x922EE0u, c.eax);  // 004E8E4E mov [0x00922EE0], eax
    CallAt(c, 0x002FB3D0, 0x004E8E58);  // 004E8E53 call 0x002FB3D0
    c.esi = c.eax;  // 004E8E58 mov esi, eax
    c.esp = c.esp + 0x8u;  // 004E8E5A add esp, 0x08
    W32(c.esp + 0x4u, c.esi);  // 004E8E5D mov [esp+0x04], esi
    ua = c.esi;
    W32(c.esp + 0x10u, 0x1u);  // 004E8E63 mov dword ptr [esp+0x10], 0x01
    if (ua != 0) {  // 004E8E6B jz 0x004E8E7E
        c.ecx = c.esi;  // 004E8E6D mov ecx, esi
        CallAt(c, 0x0045D710, 0x004E8E74);  // 004E8E6F call 0x0045D710
        W32(c.esi, 0x7FEA88u);  // 004E8E74 mov dword ptr [esi], 0x7FEA88
        c.eax = c.esi;  // 004E8E7A mov eax, esi
        goto loc_004E8E80;  // 004E8E7C jmp 0x004E8E80
    }
    c.eax = 0u;  // 004E8E7E xor eax, eax
loc_004E8E80:
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 004E8E80 mov dword ptr [esp+0x10], 0xFFFFFFFF
    W32(0x921D78u, c.eax);  // 004E8E88 mov [0x00921D78], eax
    W32(0x921D70u, c.eax);  // 004E8E8D mov [0x00921D70], eax
    W32(0x922EFCu, c.eax);  // 004E8E92 mov [0x00922EFC], eax
    W32(0x922EE4u, c.eax);  // 004E8E97 mov [0x00922EE4], eax
    CallAt(c, R32(0x9229ECu), 0x004E8EA2);  // 004E8E9C call [0x009229EC]
    c.ecx = R32(0x921D74u);  // 004E8EA2 mov ecx, [0x00921D74]
    W32(c.ecx + 0x4u, c.eax);  // 004E8EA8 mov [ecx+0x04], eax
    CallAt(c, R32(0x9229F0u), 0x004E8EB1);  // 004E8EAB call [0x009229F0]
    Push(c, 0xCu);  // 004E8EB1 push 0x0C
    W32(0x922EECu, c.eax);  // 004E8EB3 mov [0x00922EEC], eax
    W32(0x9236DCu, c.eax);  // 004E8EB8 mov [0x009236DC], eax
    W32(0x921D88u, c.eax);  // 004E8EBD mov [0x00921D88], eax
    CallAt(c, R32(0x922928u), 0x004E8EC8);  // 004E8EC2 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004E8EC8 add esp, 0x04
    ua = c.eax;
    c.esi = Pop(c);  // 004E8ECD pop esi
    if (ua == 0) goto loc_004E8EF5;  // 004E8ECE jz 0x004E8EF5
    c.ecx = R32(0x921D74u);  // 004E8ED0 mov ecx, [0x00921D74]
    if (c.ecx != 0) {  // 004E8ED8 jz 0x004E8EDF
        c.ecx = c.ecx + 0x4u;  // 004E8EDA add ecx, 0x04
        goto loc_004E8EE1;  // 004E8EDD jmp 0x004E8EE1
    }
    c.ecx = 0u;  // 004E8EDF xor ecx, ecx
loc_004E8EE1:
    W32(c.eax, 0x7F5BA0u);  // 004E8EE1 mov dword ptr [eax], 0x7F5BA0
    W32(c.eax + 0x4u, 0x4E8DE0u);  // 004E8EE7 mov dword ptr [eax+0x04], 0x4E8DE0
    c.edx = R32(c.ecx);  // 004E8EEE mov edx, [ecx]
    W32(c.eax + 0x8u, c.edx);  // 004E8EF0 mov [eax+0x08], edx
    goto loc_004E8EF7;  // 004E8EF3 jmp 0x004E8EF7
loc_004E8EF5:
    c.eax = 0u;  // 004E8EF5 xor eax, eax
loc_004E8EF7:
    c.ecx = R32(0x921D74u);  // 004E8EF7 mov ecx, [0x00921D74]
    c.ecx = R32(c.ecx + 0x4u);  // 004E8EFD mov ecx, [ecx+0x04]
    Push(c, 0x1u);  // 004E8F00 push 0x01
    Push(c, c.eax);  // 004E8F02 push eax
    Push(c, c.ecx);  // 004E8F03 push ecx
    Push(c, 0x7F8B1Cu);  // 004E8F04 push 0x7F8B1C
    Push(c, 0x0u);  // 004E8F09 push 0x00
    Push(c, 0x7F8B0Cu);  // 004E8F0B push 0x7F8B0C
    CallAt(c, R32(0x92216Cu), 0x004E8F16);  // 004E8F10 call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 004E8F16 mov ecx, [esp+0x1C]
    W32(0x9229D8u, c.eax);  // 004E8F1A mov [0x009229D8], eax
    W32(c.fs_base, c.ecx);  // 004E8F1F mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 004E8F26 add esp, 0x28
    return Ret(c);  // 004E8F29 ret
}

// AeThreadFunctor4_ent_str_str_i_TUNISIA_Ctor (004E9320): calls ScriptString_Copy; an SEH frame; ret 0x14
void AeThreadFunctor4_ent_str_str_i_TUNISIA_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004E9320 push 0xFFFFFFFF
    Push(c, 0x345C83u);  // 004E9322 push 0x345C83
    c.eax = R32(c.fs_base);  // 004E9327 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004E932D push eax
    W32(c.fs_base, c.esp);  // 004E932E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004E9335 push ecx
    Push(c, c.esi);  // 004E9336 push esi
    c.esi = c.ecx;  // 004E9337 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 004E9339 mov [esp+0x04], esi
    c.eax = R32(c.esp + 0x18u);  // 004E933D mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 004E9341 mov ecx, [esp+0x1C]
    W32(c.esi + 0x4u, c.eax);  // 004E9345 mov [esi+0x04], eax
    c.eax = R32(c.esp + 0x20u);  // 004E9348 mov eax, [esp+0x20]
    W32(c.esi, 0x7FCED8u);  // 004E934C mov dword ptr [esi], 0x7FCED8
    c.edx = R32(c.ecx);  // 004E9352 mov edx, [ecx]
    Push(c, c.eax);  // 004E9354 push eax
    c.ecx = c.esi + 0xCu;  // 004E9355 lea ecx, [esi+0x0C]
    W32(c.esp + 0x14u, 0x0u);  // 004E9358 mov dword ptr [esp+0x14], 0x00
    W32(c.esi + 0x8u, c.edx);  // 004E9360 mov [esi+0x08], edx
    CallAt(c, 0x0011D5E0, 0x004E9368);  // 004E9363 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x24u);  // 004E9368 mov ecx, [esp+0x24]
    Push(c, c.ecx);  // 004E936C push ecx
    c.ecx = c.esi + 0x10u;  // 004E936D lea ecx, [esi+0x10]
    W8(c.esp + 0x14u, uint8_t(0x1u));  // 004E9370 mov byte ptr [esp+0x14], 0x01
    CallAt(c, 0x0011D5E0, 0x004E937A);  // 004E9375 call 0x0011D5E0
    c.edx = R32(c.esp + 0x28u);  // 004E937A mov edx, [esp+0x28]
    c.eax = R32(c.edx);  // 004E937E mov eax, [edx]
    c.ecx = R32(c.esp + 0x8u);  // 004E9380 mov ecx, [esp+0x08]
    W32(c.esi + 0x14u, c.eax);  // 004E9384 mov [esi+0x14], eax
    c.eax = c.esi;  // 004E9387 mov eax, esi
    c.esi = Pop(c);  // 004E9389 pop esi
    W32(c.fs_base, c.ecx);  // 004E938A mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 004E9391 add esp, 0x10
    return Ret(c, 0x14);  // 004E9394 ret 0x14
}

// AeThreadFunctor4_ent_str_str_i_TUNISIA_Invoke (004E93A0): calls ScriptString_Copy; an SEH frame
void AeThreadFunctor4_ent_str_str_i_TUNISIA_Invoke(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004E93A0 push 0xFFFFFFFF
    Push(c, 0x345C58u);  // 004E93A2 push 0x345C58
    c.eax = R32(c.fs_base);  // 004E93A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004E93AD push eax
    W32(c.fs_base, c.esp);  // 004E93AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 004E93B5 sub esp, 0x08
    Push(c, c.esi);  // 004E93B8 push esi
    c.esi = c.ecx;  // 004E93B9 mov esi, ecx
    c.eax = R32(c.esi + 0x14u);  // 004E93BB mov eax, [esi+0x14]
    Push(c, c.eax);  // 004E93BE push eax
    Push(c, c.ecx);  // 004E93BF push ecx
    c.edx = c.esi + 0x10u;  // 004E93C0 lea edx, [esi+0x10]
    c.ecx = c.esp;  // 004E93C3 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 004E93C5 mov [esp+0x0C], esp
    Push(c, c.edx);  // 004E93C9 push edx
    CallAt(c, 0x0011D5E0, 0x004E93CF);  // 004E93CA call 0x0011D5E0
    Push(c, c.ecx);  // 004E93CF push ecx
    c.eax = c.esi + 0xCu;  // 004E93D0 lea eax, [esi+0x0C]
    c.ecx = c.esp;  // 004E93D3 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 004E93D5 mov [esp+0x14], esp
    Push(c, c.eax);  // 004E93D9 push eax
    W32(c.esp + 0x24u, 0x0u);  // 004E93DA mov dword ptr [esp+0x24], 0x00
    CallAt(c, 0x0011D5E0, 0x004E93E7);  // 004E93E2 call 0x0011D5E0
    Push(c, c.ecx);  // 004E93E7 push ecx
    c.ecx = R32(c.esi + 0x8u);  // 004E93E8 mov ecx, [esi+0x08]
    c.eax = c.esp;  // 004E93EB mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004E93ED mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 004E93F1 mov [eax], ecx
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 004E93F3 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(c.esi + 0x4u), 0x004E93FE);  // 004E93FB call [esi+0x04]
    c.ecx = R32(c.esp + 0x1Cu);  // 004E93FE mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x10u;  // 004E9402 add esp, 0x10
    W32(c.fs_base, c.ecx);  // 004E9405 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004E940C pop esi
    c.esp = c.esp + 0x14u;  // 004E940D add esp, 0x14
    return Ret(c);  // 004E9410 ret
}

// AeThreadFunctor9_ent_i_f_f_i_i_i_f_b_Invoke (004E94C0): 
void AeThreadFunctor9_ent_i_f_f_i_i_i_f_b_Invoke(X86Context& c) {
    c.edx = R32(c.ecx + 0x24u);  // 004E94C0 mov edx, [ecx+0x24]
    c.eax = 0u;  // 004E94C3 xor eax, eax
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x28u)));  // 004E94C5 mov al, byte ptr [ecx+0x28]
    Push(c, c.eax);  // 004E94C8 push eax
    c.eax = R32(c.ecx + 0x20u);  // 004E94C9 mov eax, [ecx+0x20]
    Push(c, c.edx);  // 004E94CC push edx
    c.edx = R32(c.ecx + 0x1Cu);  // 004E94CD mov edx, [ecx+0x1C]
    Push(c, c.eax);  // 004E94D0 push eax
    c.eax = R32(c.ecx + 0x18u);  // 004E94D1 mov eax, [ecx+0x18]
    Push(c, c.edx);  // 004E94D4 push edx
    c.edx = R32(c.ecx + 0x14u);  // 004E94D5 mov edx, [ecx+0x14]
    Push(c, c.eax);  // 004E94D8 push eax
    c.eax = R32(c.ecx + 0x10u);  // 004E94D9 mov eax, [ecx+0x10]
    Push(c, c.edx);  // 004E94DC push edx
    c.edx = R32(c.ecx + 0xCu);  // 004E94DD mov edx, [ecx+0x0C]
    Push(c, c.eax);  // 004E94E0 push eax
    Push(c, c.edx);  // 004E94E1 push edx
    c.edx = R32(c.ecx + 0x8u);  // 004E94E2 mov edx, [ecx+0x08]
    Push(c, c.ecx);  // 004E94E5 push ecx
    c.eax = c.esp;  // 004E94E6 mov eax, esp
    W32(c.eax, c.edx);  // 004E94E8 mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x004E94ED);  // 004E94EA call [ecx+0x04]
    c.esp = c.esp + 0x24u;  // 004E94ED add esp, 0x24
    return Ret(c);  // 004E94F0 ret
}

// Scr_StartThread_ent_i_f_f_i_i_i_f_b_TUNISIA (004E9680): the script interface's 0x922928, 0x92216C
void Scr_StartThread_ent_i_f_f_i_i_i_f_b_TUNISIA(X86Context& c) {
    Push(c, 0x2Cu);  // 004E9680 push 0x2C
    CallAt(c, R32(0x922928u), 0x004E9688);  // 004E9682 call [0x00922928]
    c.ecx = R32(c.esp + 0x1Cu);  // 004E9688 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 004E968C add esp, 0x04
    if (c.eax != 0) {  // 004E9691 jz 0x004E96ED
        c.edx = R32(c.esp + 0x14u);  // 004E9693 mov edx, [esp+0x14]
        W32(c.eax + 0x4u, c.edx);  // 004E9697 mov [eax+0x04], edx
        c.edx = R32(c.esp + 0x1Cu);  // 004E969A mov edx, [esp+0x1C]
        W32(c.eax, 0x7FCEFCu);  // 004E969E mov dword ptr [eax], 0x7FCEFC
        W32(c.eax + 0x8u, c.ecx);  // 004E96A4 mov [eax+0x08], ecx
        c.edx = R32(c.edx);  // 004E96A7 mov edx, [edx]
        W32(c.eax + 0xCu, c.edx);  // 004E96A9 mov [eax+0x0C], edx
        c.edx = R32(c.esp + 0x20u);  // 004E96AC mov edx, [esp+0x20]
        c.edx = R32(c.edx);  // 004E96B0 mov edx, [edx]
        W32(c.eax + 0x10u, c.edx);  // 004E96B2 mov [eax+0x10], edx
        c.edx = R32(c.esp + 0x24u);  // 004E96B5 mov edx, [esp+0x24]
        c.edx = R32(c.edx);  // 004E96B9 mov edx, [edx]
        W32(c.eax + 0x14u, c.edx);  // 004E96BB mov [eax+0x14], edx
        c.edx = R32(c.esp + 0x28u);  // 004E96BE mov edx, [esp+0x28]
        c.edx = R32(c.edx);  // 004E96C2 mov edx, [edx]
        W32(c.eax + 0x18u, c.edx);  // 004E96C4 mov [eax+0x18], edx
        c.edx = R32(c.esp + 0x2Cu);  // 004E96C7 mov edx, [esp+0x2C]
        c.edx = R32(c.edx);  // 004E96CB mov edx, [edx]
        W32(c.eax + 0x1Cu, c.edx);  // 004E96CD mov [eax+0x1C], edx
        c.edx = R32(c.esp + 0x30u);  // 004E96D0 mov edx, [esp+0x30]
        c.edx = R32(c.edx);  // 004E96D4 mov edx, [edx]
        W32(c.eax + 0x20u, c.edx);  // 004E96D6 mov [eax+0x20], edx
        c.edx = R32(c.esp + 0x34u);  // 004E96D9 mov edx, [esp+0x34]
        c.edx = R32(c.edx);  // 004E96DD mov edx, [edx]
        W32(c.eax + 0x24u, c.edx);  // 004E96DF mov [eax+0x24], edx
        c.edx = R32(c.esp + 0x38u);  // 004E96E2 mov edx, [esp+0x38]
        SetLow8(c.edx, uint32_t(R8(c.edx)));  // 004E96E6 mov dl, byte ptr [edx]
        W8(c.eax + 0x28u, uint8_t((c.edx & 0xFF)));  // 004E96E8 mov byte ptr [eax+0x28], dl
        goto loc_004E96EF;  // 004E96EB jmp 0x004E96EF
    }
    c.eax = 0u;  // 004E96ED xor eax, eax
loc_004E96EF:
    c.edx = R32(c.esp + 0x4u);  // 004E96EF mov edx, [esp+0x04]
    Push(c, c.edx);  // 004E96F3 push edx
    c.edx = R32(c.esp + 0xCu);  // 004E96F4 mov edx, [esp+0x0C]
    Push(c, c.eax);  // 004E96F8 push eax
    c.eax = R32(c.esp + 0x18u);  // 004E96F9 mov eax, [esp+0x18]
    Push(c, c.ecx);  // 004E96FD push ecx
    c.ecx = R32(c.esp + 0x18u);  // 004E96FE mov ecx, [esp+0x18]
    Push(c, c.eax);  // 004E9702 push eax
    Push(c, c.ecx);  // 004E9703 push ecx
    Push(c, c.edx);  // 004E9704 push edx
    CallAt(c, R32(0x92216Cu), 0x004E970B);  // 004E9705 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004E970B add esp, 0x18
    return Ret(c);  // 004E970E ret
}

// AeThreadFunctor7_ent_vec_vec_str_str_arrent_vec_TUNISIA_Ctor (004E97B0): calls ScriptString_Copy, PtrVector_Assign_PROLOGUE_45C270; an SEH frame; ret 0x20
void AeThreadFunctor7_ent_vec_vec_str_str_arrent_vec_TUNISIA_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004E97B0 push 0xFFFFFFFF
    Push(c, 0x345CAEu);  // 004E97B2 push 0x345CAE
    c.eax = R32(c.fs_base);  // 004E97B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004E97BD push eax
    W32(c.fs_base, c.esp);  // 004E97BE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004E97C5 push ecx
    Push(c, c.esi);  // 004E97C6 push esi
    c.esi = c.ecx;  // 004E97C7 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 004E97C9 mov [esp+0x04], esi
    c.eax = R32(c.esp + 0x18u);  // 004E97CD mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 004E97D1 mov ecx, [esp+0x1C]
    W32(c.esi + 0x4u, c.eax);  // 004E97D5 mov [esi+0x04], eax
    W32(c.esi, 0x7FE778u);  // 004E97D8 mov dword ptr [esi], 0x7FE778
    c.edx = R32(c.ecx);  // 004E97DE mov edx, [ecx]
    c.ecx = R32(c.esp + 0x20u);  // 004E97E0 mov ecx, [esp+0x20]
    W32(c.esi + 0x8u, c.edx);  // 004E97E4 mov [esi+0x08], edx
    c.edx = R32(c.ecx);  // 004E97E7 mov edx, [ecx]
    c.eax = c.esi + 0xCu;  // 004E97E9 lea eax, [esi+0x0C]
    W32(c.eax, c.edx);  // 004E97EC mov [eax], edx
    c.edx = R32(c.ecx + 0x4u);  // 004E97EE mov edx, [ecx+0x04]
    W32(c.eax + 0x4u, c.edx);  // 004E97F1 mov [eax+0x04], edx
    c.ecx = R32(c.ecx + 0x8u);  // 004E97F4 mov ecx, [ecx+0x08]
    W32(c.eax + 0x8u, c.ecx);  // 004E97F7 mov [eax+0x08], ecx
    c.eax = R32(c.esp + 0x24u);  // 004E97FA mov eax, [esp+0x24]
    c.ecx = R32(c.eax);  // 004E97FE mov ecx, [eax]
    c.edx = c.esi + 0x18u;  // 004E9800 lea edx, [esi+0x18]
    W32(c.edx, c.ecx);  // 004E9803 mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 004E9805 mov ecx, [eax+0x04]
    W32(c.edx + 0x4u, c.ecx);  // 004E9808 mov [edx+0x04], ecx
    c.ecx = R32(c.esp + 0x28u);  // 004E980B mov ecx, [esp+0x28]
    c.eax = R32(c.eax + 0x8u);  // 004E980F mov eax, [eax+0x08]
    Push(c, c.ecx);  // 004E9812 push ecx
    c.ecx = c.esi + 0x24u;  // 004E9813 lea ecx, [esi+0x24]
    W32(c.esp + 0x14u, 0x0u);  // 004E9816 mov dword ptr [esp+0x14], 0x00
    W32(c.edx + 0x8u, c.eax);  // 004E981E mov [edx+0x08], eax
    CallAt(c, 0x0011D5E0, 0x004E9826);  // 004E9821 call 0x0011D5E0
    c.edx = R32(c.esp + 0x2Cu);  // 004E9826 mov edx, [esp+0x2C]
    Push(c, c.edx);  // 004E982A push edx
    c.ecx = c.esi + 0x28u;  // 004E982B lea ecx, [esi+0x28]
    W8(c.esp + 0x14u, uint8_t(0x1u));  // 004E982E mov byte ptr [esp+0x14], 0x01
    CallAt(c, 0x0011D5E0, 0x004E9838);  // 004E9833 call 0x0011D5E0
    c.eax = R32(c.esp + 0x30u);  // 004E9838 mov eax, [esp+0x30]
    c.ecx = c.esi + 0x2Cu;  // 004E983C lea ecx, [esi+0x2C]
    Push(c, c.eax);  // 004E983F push eax
    W8(c.esp + 0x14u, uint8_t(0x2u));  // 004E9840 mov byte ptr [esp+0x14], 0x02
    W32(c.ecx, 0x0u);  // 004E9845 mov dword ptr [ecx], 0x00
    W32(c.ecx + 0x4u, 0x0u);  // 004E984B mov dword ptr [ecx+0x04], 0x00
    W32(c.ecx + 0x8u, 0x0u);  // 004E9852 mov dword ptr [ecx+0x08], 0x00
    CallAt(c, 0x0045C270, 0x004E985E);  // 004E9859 call 0x0045C270
    c.edx = R32(c.esp + 0x34u);  // 004E985E mov edx, [esp+0x34]
    c.eax = R32(c.edx);  // 004E9862 mov eax, [edx]
    c.ecx = c.esi + 0x38u;  // 004E9864 lea ecx, [esi+0x38]
    W32(c.ecx, c.eax);  // 004E9867 mov [ecx], eax
    c.eax = R32(c.edx + 0x4u);  // 004E9869 mov eax, [edx+0x04]
    W32(c.ecx + 0x4u, c.eax);  // 004E986C mov [ecx+0x04], eax
    c.edx = R32(c.edx + 0x8u);  // 004E986F mov edx, [edx+0x08]
    W32(c.ecx + 0x8u, c.edx);  // 004E9872 mov [ecx+0x08], edx
    c.ecx = R32(c.esp + 0x8u);  // 004E9875 mov ecx, [esp+0x08]
    c.eax = c.esi;  // 004E9879 mov eax, esi
    c.esi = Pop(c);  // 004E987B pop esi
    W32(c.fs_base, c.ecx);  // 004E987C mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 004E9883 add esp, 0x10
    return Ret(c, 0x20);  // 004E9886 ret 0x20
}

// AeThreadFunctor7_ent_vec_vec_str_str_arrent_vec_TUNISIA_Dtor (004E98B0): calls Scr_Free, ScriptString_Release; an SEH frame
void AeThreadFunctor7_ent_vec_vec_str_str_arrent_vec_TUNISIA_Dtor(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 004E98B0 push 0xFFFFFFFF
    Push(c, 0x345CAEu);  // 004E98B2 push 0x345CAE
    c.eax = R32(c.fs_base);  // 004E98B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004E98BD push eax
    W32(c.fs_base, c.esp);  // 004E98BE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004E98C5 push ecx
    Push(c, c.esi);  // 004E98C6 push esi
    c.esi = c.ecx;  // 004E98C7 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 004E98C9 mov [esp+0x04], esi
    c.eax = R32(c.esi + 0x2Cu);  // 004E98CD mov eax, [esi+0x2C]
    ua = c.eax;
    W32(c.esp + 0x10u, 0x2u);  // 004E98D2 mov dword ptr [esp+0x10], 0x02
    if (ua != 0) {  // 004E98DA jz 0x004E98E5
        Push(c, c.eax);  // 004E98DC push eax
        CallAt(c, 0x002F5E10, 0x004E98E2);  // 004E98DD call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004E98E2 add esp, 0x04
    }
    c.ecx = c.esi + 0x28u;  // 004E98E5 lea ecx, [esi+0x28]
    W8(c.esp + 0x10u, uint8_t(0x1u));  // 004E98E8 mov byte ptr [esp+0x10], 0x01
    CallAt(c, 0x0011D640, 0x004E98F2);  // 004E98ED call 0x0011D640
    c.ecx = c.esi + 0x24u;  // 004E98F2 lea ecx, [esi+0x24]
    W8(c.esp + 0x10u, uint8_t(0x0u));  // 004E98F5 mov byte ptr [esp+0x10], 0x00
    CallAt(c, 0x0011D640, 0x004E98FF);  // 004E98FA call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 004E98FF mov ecx, [esp+0x08]
    W32(c.esi, 0x7F48D4u);  // 004E9903 mov dword ptr [esi], 0x7F48D4
    c.esi = Pop(c);  // 004E9909 pop esi
    W32(c.fs_base, c.ecx);  // 004E990A mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 004E9911 add esp, 0x10
    return Ret(c);  // 004E9914 ret
}

// AeThreadFunctor7_ent_vec_vec_str_str_arrent_vec_TUNISIA_Invoke (004E9920): calls PtrVector_Assign_PROLOGUE_45C270, ScriptString_Copy; an SEH frame
void AeThreadFunctor7_ent_vec_vec_str_str_arrent_vec_TUNISIA_Invoke(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004E9920 push 0xFFFFFFFF
    Push(c, 0x345CD0u);  // 004E9922 push 0x345CD0
    c.eax = R32(c.fs_base);  // 004E9927 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004E992D push eax
    W32(c.fs_base, c.esp);  // 004E992E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 004E9935 sub esp, 0x0C
    Push(c, c.esi);  // 004E9938 push esi
    c.esi = c.ecx;  // 004E9939 mov esi, ecx
    c.esp = c.esp - 0xCu;  // 004E993B sub esp, 0x0C
    c.eax = c.esi + 0x38u;  // 004E993E lea eax, [esi+0x38]
    c.edx = R32(c.eax);  // 004E9941 mov edx, [eax]
    c.ecx = c.esp;  // 004E9943 mov ecx, esp
    W32(c.ecx, c.edx);  // 004E9945 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 004E9947 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004E994A mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 004E994D mov [ecx+0x04], edx
    c.esp = c.esp - 0xCu;  // 004E9950 sub esp, 0x0C
    W32(c.ecx + 0x8u, c.eax);  // 004E9953 mov [ecx+0x08], eax
    c.ecx = c.esp;  // 004E9956 mov ecx, esp
    c.edx = c.esi + 0x2Cu;  // 004E9958 lea edx, [esi+0x2C]
    W32(c.esp + 0x1Cu, c.esp);  // 004E995B mov [esp+0x1C], esp
    Push(c, c.edx);  // 004E995F push edx
    W32(c.ecx, 0x0u);  // 004E9960 mov dword ptr [ecx], 0x00
    W32(c.ecx + 0x4u, 0x0u);  // 004E9966 mov dword ptr [ecx+0x04], 0x00
    W32(c.ecx + 0x8u, 0x0u);  // 004E996D mov dword ptr [ecx+0x08], 0x00
    CallAt(c, 0x0045C270, 0x004E9979);  // 004E9974 call 0x0045C270
    Push(c, c.ecx);  // 004E9979 push ecx
    c.eax = c.esi + 0x28u;  // 004E997A lea eax, [esi+0x28]
    c.ecx = c.esp;  // 004E997D mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 004E997F mov [esp+0x24], esp
    Push(c, c.eax);  // 004E9983 push eax
    W32(c.esp + 0x38u, 0x0u);  // 004E9984 mov dword ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D5E0, 0x004E9991);  // 004E998C call 0x0011D5E0
    Push(c, c.ecx);  // 004E9991 push ecx
    c.edx = c.esi + 0x24u;  // 004E9992 lea edx, [esi+0x24]
    c.ecx = c.esp;  // 004E9995 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 004E9997 mov [esp+0x2C], esp
    Push(c, c.edx);  // 004E999B push edx
    W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 004E999C mov byte ptr [esp+0x3C], 0x01
    CallAt(c, 0x0011D5E0, 0x004E99A6);  // 004E99A1 call 0x0011D5E0
    c.esp = c.esp - 0xCu;  // 004E99A6 sub esp, 0x0C
    c.eax = c.esi + 0x18u;  // 004E99A9 lea eax, [esi+0x18]
    c.edx = R32(c.eax);  // 004E99AC mov edx, [eax]
    c.ecx = c.esp;  // 004E99AE mov ecx, esp
    W32(c.ecx, c.edx);  // 004E99B0 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 004E99B2 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004E99B5 mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 004E99B8 mov [ecx+0x04], edx
    W32(c.ecx + 0x8u, c.eax);  // 004E99BB mov [ecx+0x08], eax
    c.ecx = c.esi + 0xCu;  // 004E99BE lea ecx, [esi+0x0C]
    c.eax = R32(c.ecx);  // 004E99C1 mov eax, [ecx]
    c.esp = c.esp - 0xCu;  // 004E99C3 sub esp, 0x0C
    c.edx = c.esp;  // 004E99C6 mov edx, esp
    W32(c.edx, c.eax);  // 004E99C8 mov [edx], eax
    c.eax = R32(c.ecx + 0x4u);  // 004E99CA mov eax, [ecx+0x04]
    c.ecx = R32(c.ecx + 0x8u);  // 004E99CD mov ecx, [ecx+0x08]
    W32(c.edx + 0x4u, c.eax);  // 004E99D0 mov [edx+0x04], eax
    Push(c, c.ecx);  // 004E99D3 push ecx
    W32(c.edx + 0x8u, c.ecx);  // 004E99D4 mov [edx+0x08], ecx
    c.edx = R32(c.esi + 0x8u);  // 004E99D7 mov edx, [esi+0x08]
    c.eax = c.esp;  // 004E99DA mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 004E99DC mov [esp+0x48], esp
    W32(c.eax, c.edx);  // 004E99E0 mov [eax], edx
    W32(c.esp + 0x54u, 0xFFFFFFFFu);  // 004E99E2 mov dword ptr [esp+0x54], 0xFFFFFFFF
    CallAt(c, R32(c.esi + 0x4u), 0x004E99ED);  // 004E99EA call [esi+0x04]
    c.ecx = R32(c.esp + 0x4Cu);  // 004E99ED mov ecx, [esp+0x4C]
    c.esp = c.esp + 0x3Cu;  // 004E99F1 add esp, 0x3C
    W32(c.fs_base, c.ecx);  // 004E99F4 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004E99FB pop esi
    c.esp = c.esp + 0x18u;  // 004E99FC add esp, 0x18
    return Ret(c);  // 004E99FF ret
}

// Scr_StartThread_ent_vec_vec_str_str_arrent_vec_TUNISIA (004E9A00): calls AeThreadFunctor7_ent_vec_vec_str_str_arrent_vec_TUNISIA_Ctor; the script interface's 0x922928, 0x92216C; an SEH frame
void Scr_StartThread_ent_vec_vec_str_str_arrent_vec_TUNISIA(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 004E9A00 push 0xFFFFFFFF
    Push(c, 0x345CEBu);  // 004E9A02 push 0x345CEB
    c.eax = R32(c.fs_base);  // 004E9A07 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004E9A0D push eax
    W32(c.fs_base, c.esp);  // 004E9A0E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004E9A15 push ecx
    Push(c, 0x44u);  // 004E9A16 push 0x44
    CallAt(c, R32(0x922928u), 0x004E9A1E);  // 004E9A18 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004E9A1E add esp, 0x04
    W32(c.esp, c.eax);  // 004E9A21 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 004E9A26 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 004E9A2E jz 0x004E9A61
        c.ecx = R32(c.esp + 0x40u);  // 004E9A30 mov ecx, [esp+0x40]
        c.edx = R32(c.esp + 0x3Cu);  // 004E9A34 mov edx, [esp+0x3C]
        Push(c, c.ecx);  // 004E9A38 push ecx
        c.ecx = R32(c.esp + 0x3Cu);  // 004E9A39 mov ecx, [esp+0x3C]
        Push(c, c.edx);  // 004E9A3D push edx
        c.edx = R32(c.esp + 0x3Cu);  // 004E9A3E mov edx, [esp+0x3C]
        Push(c, c.ecx);  // 004E9A42 push ecx
        c.ecx = R32(c.esp + 0x3Cu);  // 004E9A43 mov ecx, [esp+0x3C]
        Push(c, c.edx);  // 004E9A47 push edx
        c.edx = R32(c.esp + 0x3Cu);  // 004E9A48 mov edx, [esp+0x3C]
        Push(c, c.ecx);  // 004E9A4C push ecx
        Push(c, c.edx);  // 004E9A4D push edx
        c.edx = R32(c.esp + 0x3Cu);  // 004E9A4E mov edx, [esp+0x3C]
        c.ecx = c.esp + 0x40u;  // 004E9A52 lea ecx, [esp+0x40]
        Push(c, c.ecx);  // 004E9A56 push ecx
        Push(c, c.edx);  // 004E9A57 push edx
        c.ecx = c.eax;  // 004E9A58 mov ecx, eax
        CallAt(c, 0x004E97B0, 0x004E9A5F);  // 004E9A5A call 0x004E97B0
        goto loc_004E9A63;  // 004E9A5F jmp 0x004E9A63
    }
    c.eax = 0u;  // 004E9A61 xor eax, eax
loc_004E9A63:
    c.ecx = R32(c.esp + 0x14u);  // 004E9A63 mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x28u);  // 004E9A67 mov edx, [esp+0x28]
    Push(c, c.ecx);  // 004E9A6B push ecx
    c.ecx = R32(c.esp + 0x20u);  // 004E9A6C mov ecx, [esp+0x20]
    Push(c, c.eax);  // 004E9A70 push eax
    c.eax = R32(c.esp + 0x28u);  // 004E9A71 mov eax, [esp+0x28]
    Push(c, c.edx);  // 004E9A75 push edx
    c.edx = R32(c.esp + 0x24u);  // 004E9A76 mov edx, [esp+0x24]
    Push(c, c.eax);  // 004E9A7A push eax
    Push(c, c.ecx);  // 004E9A7B push ecx
    Push(c, c.edx);  // 004E9A7C push edx
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 004E9A7D mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x004E9A8B);  // 004E9A85 call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 004E9A8B mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 004E9A8F mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 004E9A96 add esp, 0x28
    return Ret(c);  // 004E9A99 ret
}

// BroLvl_tunisia_NewHashMapKeyField (004E9AC0): a hash map allocated and copied (HashMap_CopyCtor_PROLOGUE_8) and stored in a key table field; calls Scr_Alloc, HashMap_CopyCtor_PROLOGUE_8, KeyTable_Set; an SEH frame; ret 0x8
void BroLvl_tunisia_NewHashMapKeyField(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 004E9AC0 push 0xFFFFFFFF
    Push(c, 0x345D2Bu);  // 004E9AC2 push 0x345D2B
    c.eax = R32(c.fs_base);  // 004E9AC7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004E9ACD push eax
    W32(c.fs_base, c.esp);  // 004E9ACE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004E9AD5 push ecx
    Push(c, c.esi);  // 004E9AD6 push esi
    Push(c, c.edi);  // 004E9AD7 push edi
    Push(c, 0x4u);  // 004E9AD8 push 0x04
    Push(c, 0x28u);  // 004E9ADA push 0x28
    c.edi = c.ecx;  // 004E9ADC mov edi, ecx
    CallAt(c, 0x002FB3D0, 0x004E9AE3);  // 004E9ADE call 0x002FB3D0
    c.esi = c.eax;  // 004E9AE3 mov esi, eax
    c.esp = c.esp + 0x8u;  // 004E9AE5 add esp, 0x08
    W32(c.esp + 0x8u, c.esi);  // 004E9AE8 mov [esp+0x08], esi
    ua = c.esi;
    W32(c.esp + 0x14u, 0x1u);  // 004E9AEE mov dword ptr [esp+0x14], 0x01
    if (ua != 0) {  // 004E9AF6 jz 0x004E9B06
        c.eax = R32(c.esp + 0x20u);  // 004E9AF8 mov eax, [esp+0x20]
        Push(c, c.eax);  // 004E9AFC push eax
        c.ecx = c.esi;  // 004E9AFD mov ecx, esi
        CallAt(c, 0x00460E20, 0x004E9B04);  // 004E9AFF call 0x00460E20
        goto loc_004E9B08;  // 004E9B04 jmp 0x004E9B08
    }
    c.esi = 0u;  // 004E9B06 xor esi, esi
loc_004E9B08:
    c.ecx = R32(c.esp + 0x1Cu);  // 004E9B08 mov ecx, [esp+0x1C]
    Push(c, c.esi);  // 004E9B0C push esi
    Push(c, c.ecx);  // 004E9B0D push ecx
    c.ecx = c.edi;  // 004E9B0E mov ecx, edi
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 004E9B10 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011EA10, 0x004E9B1D);  // 004E9B18 call 0x0011EA10
    c.ecx = R32(c.esp + 0xCu);  // 004E9B1D mov ecx, [esp+0x0C]
    c.edi = Pop(c);  // 004E9B21 pop edi
    c.esi = Pop(c);  // 004E9B22 pop esi
    W32(c.fs_base, c.ecx);  // 004E9B23 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 004E9B2A add esp, 0x10
    return Ret(c, 0x8);  // 004E9B2D ret 0x08
}

// BroLvl_tunisia_GetHashMapKeyField (004E9B30): the key table field's hash map found, or an empty one made and stored (FUN_004e9ac0); calls ScriptKeyTable_Find, HashMap_Ctor_PROLOGUE_8, FUN_004e9ac0, HashMap_Dtor_PROLOGUE_2; an SEH frame; ret 0x4
void BroLvl_tunisia_GetHashMapKeyField(X86Context& c) {
    c.eax = R32(c.fs_base);  // 004E9B30 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 004E9B36 push 0xFFFFFFFF
    Push(c, 0x345D08u);  // 004E9B38 push 0x345D08
    Push(c, c.eax);  // 004E9B3D push eax
    W32(c.fs_base, c.esp);  // 004E9B3E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 004E9B45 sub esp, 0x28
    Push(c, c.esi);  // 004E9B48 push esi
    Push(c, c.edi);  // 004E9B49 push edi
    c.edi = R32(c.esp + 0x40u);  // 004E9B4A mov edi, [esp+0x40]
    Push(c, c.edi);  // 004E9B4E push edi
    c.esi = c.ecx;  // 004E9B4F mov esi, ecx
    CallAt(c, 0x0011DB70, 0x004E9B56);  // 004E9B51 call 0x0011DB70
    if (c.eax == 0) {  // 004E9B58 jnz 0x004E9BAA
        c.eax = c.esp + 0x40u;  // 004E9B5A lea eax, [esp+0x40]
        Push(c, c.eax);  // 004E9B5E push eax
        c.ecx = c.esp + 0x44u;  // 004E9B5F lea ecx, [esp+0x44]
        Push(c, c.ecx);  // 004E9B63 push ecx
        c.ecx = c.esp + 0x10u;  // 004E9B64 lea ecx, [esp+0x10]
        CallAt(c, 0x0045FC30, 0x004E9B6D);  // 004E9B68 call 0x0045FC30
        c.edx = c.esp + 0x8u;  // 004E9B6D lea edx, [esp+0x08]
        Push(c, c.edx);  // 004E9B71 push edx
        Push(c, c.edi);  // 004E9B72 push edi
        c.ecx = c.esi;  // 004E9B73 mov ecx, esi
        W32(c.esp + 0x40u, 0x0u);  // 004E9B75 mov dword ptr [esp+0x40], 0x00
        CallAt(c, 0x004E9AC0, 0x004E9B82);  // 004E9B7D call 0x004E9AC0
        c.ecx = c.esp + 0x8u;  // 004E9B82 lea ecx, [esp+0x08]
        c.esi = c.eax;  // 004E9B86 mov esi, eax
        W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 004E9B88 mov dword ptr [esp+0x38], 0xFFFFFFFF
        CallAt(c, 0x0045EC50, 0x004E9B95);  // 004E9B90 call 0x0045EC50
        c.eax = R32(c.esi);  // 004E9B95 mov eax, [esi]
        c.edi = Pop(c);  // 004E9B97 pop edi
        c.esi = Pop(c);  // 004E9B98 pop esi
        c.ecx = R32(c.esp + 0x28u);  // 004E9B99 mov ecx, [esp+0x28]
        W32(c.fs_base, c.ecx);  // 004E9B9D mov fs:[0x00000000], ecx
        c.esp = c.esp + 0x34u;  // 004E9BA4 add esp, 0x34
        return Ret(c, 0x4);  // 004E9BA7 ret 0x04
    }
    c.ecx = R32(c.esp + 0x30u);  // 004E9BAA mov ecx, [esp+0x30]
    c.eax = R32(c.eax);  // 004E9BAE mov eax, [eax]
    c.edi = Pop(c);  // 004E9BB0 pop edi
    c.esi = Pop(c);  // 004E9BB1 pop esi
    W32(c.fs_base, c.ecx);  // 004E9BB2 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x34u;  // 004E9BB9 add esp, 0x34
    return Ret(c, 0x4);  // 004E9BBC ret 0x04
}

// BroLvl_tunisia_NewHashMapCopy (004E9BC0): a hash map allocated and copied (HashMap_CopyCtor_PROLOGUE_8); calls Scr_Alloc, HashMap_CopyCtor_PROLOGUE_8; an SEH frame
void BroLvl_tunisia_NewHashMapCopy(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 004E9BC0 push 0xFFFFFFFF
    Push(c, 0x345D2Bu);  // 004E9BC2 push 0x345D2B
    c.eax = R32(c.fs_base);  // 004E9BC7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004E9BCD push eax
    W32(c.fs_base, c.esp);  // 004E9BCE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004E9BD5 push ecx
    Push(c, c.esi);  // 004E9BD6 push esi
    Push(c, 0x4u);  // 004E9BD7 push 0x04
    Push(c, 0x28u);  // 004E9BD9 push 0x28
    CallAt(c, 0x002FB3D0, 0x004E9BE0);  // 004E9BDB call 0x002FB3D0
    c.esi = c.eax;  // 004E9BE0 mov esi, eax
    c.esp = c.esp + 0x8u;  // 004E9BE2 add esp, 0x08
    W32(c.esp + 0x4u, c.esi);  // 004E9BE5 mov [esp+0x04], esi
    ua = c.esi;
    W32(c.esp + 0x10u, 0x1u);  // 004E9BEB mov dword ptr [esp+0x10], 0x01
    if (ua != 0) {  // 004E9BF3 jz 0x004E9C13
        c.eax = R32(c.esp + 0x18u);  // 004E9BF5 mov eax, [esp+0x18]
        Push(c, c.eax);  // 004E9BF9 push eax
        c.ecx = c.esi;  // 004E9BFA mov ecx, esi
        CallAt(c, 0x00460E20, 0x004E9C01);  // 004E9BFC call 0x00460E20
        c.eax = c.esi;  // 004E9C01 mov eax, esi
        c.esi = Pop(c);  // 004E9C03 pop esi
        c.ecx = R32(c.esp + 0x4u);  // 004E9C04 mov ecx, [esp+0x04]
        W32(c.fs_base, c.ecx);  // 004E9C08 mov fs:[0x00000000], ecx
        c.esp = c.esp + 0x10u;  // 004E9C0F add esp, 0x10
        return Ret(c);  // 004E9C12 ret
    }
    c.ecx = R32(c.esp + 0x8u);  // 004E9C13 mov ecx, [esp+0x08]
    c.eax = 0u;  // 004E9C17 xor eax, eax
    c.esi = Pop(c);  // 004E9C19 pop esi
    W32(c.fs_base, c.ecx);  // 004E9C1A mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 004E9C21 add esp, 0x10
    return Ret(c);  // 004E9C24 ret
}

// BroLvl_tunisia_Level_Ctor (004EA9F0): the tunisia level object built (util_wad_Level_Ctor_PROLOGUE); calls util_wad_Level_Ctor_PROLOGUE
void BroLvl_tunisia_Level_Ctor(X86Context& c) {
    Push(c, c.esi);  // 004EA9F0 push esi
    c.esi = c.ecx;  // 004EA9F1 mov esi, ecx
    CallAt(c, 0x00465BD0, 0x004EA9F8);  // 004EA9F3 call 0x00465BD0
    W32(c.esi, 0x7FF7D4u);  // 004EA9F8 mov dword ptr [esi], 0x7FF7D4
    c.eax = 0u;  // 004EA9FE xor eax, eax
    W32(c.esi + 0x844u, c.eax);  // 004EAA00 mov [esi+0x844], eax
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 004EAA06 mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x848u, uint8_t((c.ecx & 0xFF)));  // 004EAA0C mov byte ptr [esi+0x848], cl
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 004EAA12 mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0x849u, uint8_t((c.edx & 0xFF)));  // 004EAA18 mov byte ptr [esi+0x849], dl
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 004EAA1E mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x84Au, uint8_t((c.ecx & 0xFF)));  // 004EAA24 mov byte ptr [esi+0x84A], cl
    W32(c.esi + 0x84Cu, c.eax);  // 004EAA2A mov [esi+0x84C], eax
    W32(c.esi + 0x850u, c.eax);  // 004EAA30 mov [esi+0x850], eax
    W32(c.esi + 0x854u, c.eax);  // 004EAA36 mov [esi+0x854], eax
    W32(c.esi + 0x858u, c.eax);  // 004EAA3C mov [esi+0x858], eax
    W32(c.esi + 0x85Cu, c.eax);  // 004EAA42 mov [esi+0x85C], eax
    W32(c.esi + 0x860u, c.eax);  // 004EAA48 mov [esi+0x860], eax
    W32(c.esi + 0x864u, c.eax);  // 004EAA4E mov [esi+0x864], eax
    c.edx = R32(0x922EC0u);  // 004EAA54 mov edx, [0x00922EC0]
    W32(c.esi + 0x868u, c.edx);  // 004EAA5A mov [esi+0x868], edx
    c.ecx = R32(0x922EC0u);  // 004EAA60 mov ecx, [0x00922EC0]
    W32(c.esi + 0x86Cu, c.ecx);  // 004EAA66 mov [esi+0x86C], ecx
    c.edx = R32(0x922EC0u);  // 004EAA6C mov edx, [0x00922EC0]
    W32(c.esi + 0x870u, c.edx);  // 004EAA72 mov [esi+0x870], edx
    W32(c.esi + 0x874u, c.eax);  // 004EAA78 mov [esi+0x874], eax
    W32(c.esi + 0x878u, c.eax);  // 004EAA7E mov [esi+0x878], eax
    W32(c.esi + 0x87Cu, c.eax);  // 004EAA84 mov [esi+0x87C], eax
    W32(c.esi + 0x880u, c.eax);  // 004EAA8A mov [esi+0x880], eax
    c.ecx = R32(0x922EC0u);  // 004EAA90 mov ecx, [0x00922EC0]
    W32(c.esi + 0x884u, c.ecx);  // 004EAA96 mov [esi+0x884], ecx
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 004EAA9C mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0x888u, uint8_t((c.edx & 0xFF)));  // 004EAAA2 mov byte ptr [esi+0x888], dl
    c.ecx = R32(0x922EC0u);  // 004EAAA8 mov ecx, [0x00922EC0]
    W32(c.esi + 0x88Cu, c.ecx);  // 004EAAAE mov [esi+0x88C], ecx
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 004EAAB4 mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0x890u, uint8_t((c.edx & 0xFF)));  // 004EAABA mov byte ptr [esi+0x890], dl
    c.ecx = R32(0x922EC0u);  // 004EAAC0 mov ecx, [0x00922EC0]
    W32(c.esi + 0x89Cu, c.ecx);  // 004EAAC6 mov [esi+0x89C], ecx
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 004EAACC mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0x8A0u, uint8_t((c.edx & 0xFF)));  // 004EAAD2 mov byte ptr [esi+0x8A0], dl
    c.ecx = R32(0x922EC0u);  // 004EAAD8 mov ecx, [0x00922EC0]
    W32(c.esi + 0x8ACu, c.ecx);  // 004EAADE mov [esi+0x8AC], ecx
    c.edx = R32(0x922EC0u);  // 004EAAE4 mov edx, [0x00922EC0]
    W32(c.esi + 0x8B4u, c.edx);  // 004EAAEA mov [esi+0x8B4], edx
    W32(c.esi + 0x8BCu, c.eax);  // 004EAAF0 mov [esi+0x8BC], eax
    c.ecx = R32(0x922EC0u);  // 004EAAF6 mov ecx, [0x00922EC0]
    W32(c.esi + 0x8C0u, c.ecx);  // 004EAAFC mov [esi+0x8C0], ecx
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 004EAB02 mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0x8C4u, uint8_t((c.edx & 0xFF)));  // 004EAB08 mov byte ptr [esi+0x8C4], dl
    W32(c.esi + 0x8C8u, c.eax);  // 004EAB0E mov [esi+0x8C8], eax
    W32(c.esi + 0x8CCu, c.eax);  // 004EAB14 mov [esi+0x8CC], eax
    W32(c.esi + 0x8D0u, c.eax);  // 004EAB1A mov [esi+0x8D0], eax
    c.ecx = R32(0x922EC0u);  // 004EAB20 mov ecx, [0x00922EC0]
    W32(c.esi + 0x8D8u, c.ecx);  // 004EAB26 mov [esi+0x8D8], ecx
    W32(c.esi + 0x8DCu, c.eax);  // 004EAB2C mov [esi+0x8DC], eax
    W32(c.esi + 0x8E0u, c.eax);  // 004EAB32 mov [esi+0x8E0], eax
    W32(c.esi + 0x8E4u, c.eax);  // 004EAB38 mov [esi+0x8E4], eax
    c.edx = R32(0x922EC0u);  // 004EAB3E mov edx, [0x00922EC0]
    W32(c.esi + 0x8E8u, c.edx);  // 004EAB44 mov [esi+0x8E8], edx
    W32(c.esi + 0x8F4u, c.eax);  // 004EAB4A mov [esi+0x8F4], eax
    c.ecx = R32(0x922EC0u);  // 004EAB50 mov ecx, [0x00922EC0]
    W32(c.esi + 0x8F8u, c.ecx);  // 004EAB56 mov [esi+0x8F8], ecx
    c.edx = R32(0x922EC0u);  // 004EAB5C mov edx, [0x00922EC0]
    W32(c.esi + 0x8FCu, c.edx);  // 004EAB62 mov [esi+0x8FC], edx
    c.ecx = R32(0x922EC0u);  // 004EAB68 mov ecx, [0x00922EC0]
    W32(c.esi + 0x900u, c.ecx);  // 004EAB6E mov [esi+0x900], ecx
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 004EAB74 mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0x904u, uint8_t((c.edx & 0xFF)));  // 004EAB7A mov byte ptr [esi+0x904], dl
    c.ecx = R32(0x922EC0u);  // 004EAB80 mov ecx, [0x00922EC0]
    W32(c.esi + 0x908u, c.ecx);  // 004EAB86 mov [esi+0x908], ecx
    W32(c.esi + 0x90Cu, c.eax);  // 004EAB8C mov [esi+0x90C], eax
    W32(c.esi + 0x910u, c.eax);  // 004EAB92 mov [esi+0x910], eax
    W32(c.esi + 0x914u, c.eax);  // 004EAB98 mov [esi+0x914], eax
    c.edx = R32(0x922EC0u);  // 004EAB9E mov edx, [0x00922EC0]
    W32(c.esi + 0x918u, c.edx);  // 004EABA4 mov [esi+0x918], edx
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 004EABAA mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x920u, uint8_t((c.ecx & 0xFF)));  // 004EABB0 mov byte ptr [esi+0x920], cl
    c.edx = R32(0x922EC0u);  // 004EABB6 mov edx, [0x00922EC0]
    W32(c.esi + 0x924u, c.edx);  // 004EABBC mov [esi+0x924], edx
    c.ecx = R32(0x922EC0u);  // 004EABC2 mov ecx, [0x00922EC0]
    W32(c.esi + 0x92Cu, c.ecx);  // 004EABC8 mov [esi+0x92C], ecx
    W32(c.esi + 0x934u, c.eax);  // 004EABCE mov [esi+0x934], eax
    W32(c.esi + 0x938u, c.eax);  // 004EABD4 mov [esi+0x938], eax
    W32(c.esi + 0x93Cu, c.eax);  // 004EABDA mov [esi+0x93C], eax
    W32(c.esi + 0x940u, c.eax);  // 004EABE0 mov [esi+0x940], eax
    W32(c.esi + 0x944u, c.eax);  // 004EABE6 mov [esi+0x944], eax
    W32(c.esi + 0x948u, c.eax);  // 004EABEC mov [esi+0x948], eax
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 004EABF2 mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0x94Cu, uint8_t((c.edx & 0xFF)));  // 004EABF8 mov byte ptr [esi+0x94C], dl
    c.eax = c.esi;  // 004EABFE mov eax, esi
    c.esi = Pop(c);  // 004EAC00 pop esi
    return Ret(c);  // 004EAC01 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(004B3D70) { decomp::BroLvl_tunisia_PlayerIsHereName(ctx); }
DECOMP_FUNC(004B3E80) { decomp::BroLvl_tunisia_SetGoalDefault70C2E5BB(ctx); }
DECOMP_FUNC(004B4420) { decomp::BroLvl_tunisia_InitSkiptoCheckpoint(ctx); }
DECOMP_FUNC(004B4650) { decomp::BroLvl_tunisia_HandleSkipto(ctx); }
DECOMP_FUNC(004B4790) { decomp::BroLvl_tunisia_DuststormFx(ctx); }
DECOMP_FUNC(004B4AA0) { decomp::BroLvl_tunisia_Event2DkramerNodes(ctx); }
DECOMP_FUNC(004B4F10) { decomp::BroLvl_tunisia_Event3TankwaitFlak2(ctx); }
DECOMP_FUNC(004B4FB0) { decomp::BroLvl_tunisia_Event3TankwaitFlak2_Notify(ctx); }
DECOMP_FUNC(004B5030) { decomp::Bro_tunisia2__event3_NotifyMG42Death(ctx); }
DECOMP_FUNC(004B50D0) { decomp::Bro_tunisia2__event3_NotifyFlakDeath(ctx); }
DECOMP_FUNC(004B51A0) { decomp::Bro_tunisia2__DestroyTruck(ctx); }
DECOMP_FUNC(004B5420) { decomp::BroLvl_tunisia_Event6Wait_Tail(ctx); }
DECOMP_FUNC(004B54D0) { decomp::BroLvl_tunisia_GetVierlingFakeTargets_2(ctx); }
DECOMP_FUNC(004B58B0) { decomp::BroLvl_tunisia_Event6ReinforcementWait_2(ctx); }
DECOMP_FUNC(004B5AD0) { decomp::BroLvl_tunisia_Event6ReinforcementWait(ctx); }
DECOMP_FUNC(004B5FD0) { decomp::Bro_tunisia3__event8_DestroyTruck1(ctx); }
DECOMP_FUNC(004B69F0) { decomp::BroLvl_tunisia_MuzzleFlashShot(ctx); }
DECOMP_FUNC(004B70A0) { decomp::BroLvl_tunisia_LoadEventVehicleSets(ctx); }
DECOMP_FUNC(004B7150) { decomp::BroLvl_tunisia_CallSlot9224A4_A(ctx); }
DECOMP_FUNC(004B7170) { decomp::BroLvl_tunisia_CallSlot9224A4_B(ctx); }
DECOMP_FUNC(004B7190) { decomp::BroLvl_tunisia_CallSlot9224A0(ctx); }
DECOMP_FUNC(004B71F0) { decomp::BroLvl_tunisia_CallSlot9224A4_C(ctx); }
DECOMP_FUNC(004B7210) { decomp::BroLvl_tunisia_CallSlot9224A0_B(ctx); }
DECOMP_FUNC(004B7240) { decomp::BroLvl_tunisia_GetTargetNode(ctx); }
DECOMP_FUNC(004B7310) { decomp::BroLvl_tunisia_SendToTargetNode(ctx); }
DECOMP_FUNC(004B76E0) { decomp::BroLvl_tunisia_SendToDkramer28(ctx); }
DECOMP_FUNC(004B7930) { decomp::BroLvl_tunisia_NotifyDefault70C2E5BB(ctx); }
DECOMP_FUNC(004B8370) { decomp::BroLvl_tunisia_PlayBuildingExplodeSounds(ctx); }
DECOMP_FUNC(004B8450) { decomp::BroLvl_tunisia_PlayBarrelImpact(ctx); }
DECOMP_FUNC(004B8960) { decomp::BroLvl_tunisia_GenericExploder_Tail(ctx); }
DECOMP_FUNC(004B8D90) { decomp::Bro_tunisia_utility__PrintBlockadeTextBack(ctx); }
DECOMP_FUNC(004B94D0) { decomp::LevelScript_tunisia_AnimHandles_oran_halftrack_gunner(ctx); }
DECOMP_FUNC(004BA4E0) { decomp::LevelScript_tunisia_AnimHandles_oran_halftrack_driver(ctx); }
DECOMP_FUNC(004BA8A0) { decomp::LevelScript_tunisia_AnimHandle_GetSet(ctx); }
DECOMP_FUNC(004BA9A0) { decomp::LevelScript_tunisia_AnimHandle_GetSet_Lookup(ctx); }
DECOMP_FUNC(004BABD0) { decomp::ScrField_hefb05f93_TUNISIA(ctx); }
DECOMP_FUNC(004BAC20) { decomp::ScrField_hefb05f93_IsDefined_TUNISIA(ctx); }
DECOMP_FUNC(004BB140) { decomp::Bro_tunisia__crossroads_DestroyBuilding2(ctx); }
DECOMP_FUNC(004BB1B0) { decomp::Bro_tunisia__crossroads_DestroyWall2(ctx); }
DECOMP_FUNC(004BB220) { decomp::Bro_tunisia__crossroads_DestroyWall2_Tail(ctx); }
DECOMP_FUNC(004BB270) { decomp::Bro_tunisia__event2_DestroyWall_a(ctx); }
DECOMP_FUNC(004BB720) { decomp::BroLvl_tunisia_Event2Guys(ctx); }
DECOMP_FUNC(004BBE80) { decomp::BroLvl_tunisia_Event2DeadTanks(ctx); }
DECOMP_FUNC(004BC0C0) { decomp::BroLvl_tunisia_Event3TankWait(ctx); }
DECOMP_FUNC(004BC2A0) { decomp::BroLvl_tunisia_SpawnWithFieldEFB05F93(ctx); }
DECOMP_FUNC(004BC370) { decomp::BroLvl_tunisia_SpawnAndCall9228CC(ctx); }
DECOMP_FUNC(004BC8F0) { decomp::Scr_StartThread_ent_ent_TUNISIA(ctx); }
DECOMP_FUNC(004BCBC0) { decomp::BroLvl_tunisia_Event4RifleInfantry(ctx); }
DECOMP_FUNC(004BE090) { decomp::BroLvl_tunisia_SetKeyField_BE090(ctx); }
DECOMP_FUNC(004BE0F0) { decomp::BroLvl_tunisia_SetKeyField_BE0F0(ctx); }
DECOMP_FUNC(004BE820) { decomp::BroLvl_tunisia_SetKeyFieldAndNotify(ctx); }
DECOMP_FUNC(004BEB80) { decomp::BroLvl_tunisia_PlayerIsHereWait(ctx); }
DECOMP_FUNC(004BEE60) { decomp::BroLvl_tunisia_SetKeyField_BEE60(ctx); }
DECOMP_FUNC(004BF180) { decomp::BroLvl_tunisia_KubelwagenDeath_Push(ctx); }
DECOMP_FUNC(004BF1A0) { decomp::BroLvl_tunisia_AttachHalftrackDrones(ctx); }
DECOMP_FUNC(004BF900) { decomp::BroLvl_tunisia_CallOnArray9228CC(ctx); }
DECOMP_FUNC(004C0310) { decomp::BroLvl_tunisia_CrossroadsInfantry(ctx); }
DECOMP_FUNC(004C0AF0) { decomp::BroLvl_tunisia_Event2Defenders(ctx); }
DECOMP_FUNC(004C1EF0) { decomp::BroLvl_tunisia_Event5TruckGuys(ctx); }
DECOMP_FUNC(004C2170) { decomp::BroLvl_tunisia_NearestInArray(ctx); }
DECOMP_FUNC(004C25C0) { decomp::BroLvl_tunisia_Event4SchreckWest(ctx); }
DECOMP_FUNC(004C29FD) { decomp::BroLvl_tunisia_DeleteGroups_Event4Tanks(ctx); }
DECOMP_FUNC(004C2A8D) { decomp::BroLvl_tunisia_DeleteGroups_Event3Cleanup(ctx); }
DECOMP_FUNC(004C2B1D) { decomp::BroLvl_tunisia_DeleteGroups_Event4JustInCase1(ctx); }
DECOMP_FUNC(004C2BAD) { decomp::BroLvl_tunisia_DeleteGroups_Event4JustInCase2(ctx); }
DECOMP_FUNC(004C2C3D) { decomp::BroLvl_tunisia_DeleteGroups_Event5JustInCase(ctx); }
DECOMP_FUNC(004C2CCD) { decomp::BroLvl_tunisia_DeleteGroups_Last(ctx); }
DECOMP_FUNC(004C3220) { decomp::BroLvl_tunisia_Event3TankWaitThread(ctx); }
DECOMP_FUNC(004C3970) { decomp::Bro_tunisia2__event6_NotifyAboutReinforcements(ctx); }
DECOMP_FUNC(004C5310) { decomp::BroLvl_tunisia_GuyThink(ctx); }
DECOMP_FUNC(004C5F90) { decomp::BroLvl_tunisia_PathNodesTime(ctx); }
DECOMP_FUNC(004C5FD7) { decomp::BroLvl_tunisia_PathNodesTime_Loop(ctx); }
DECOMP_FUNC(004C6110) { decomp::BroLvl_tunisia_FriendWait(ctx); }
DECOMP_FUNC(004C6550) { decomp::BroLvl_tunisia_OnRampNoteworthy(ctx); }
DECOMP_FUNC(004C65ED) { decomp::BroLvl_tunisia_OnRampNoteworthy_Loop(ctx); }
DECOMP_FUNC(004C6690) { decomp::BroLvl_tunisia_FollowPathThread(ctx); }
DECOMP_FUNC(004C6750) { decomp::BroLvl_tunisia_SpawnArray(ctx); }
DECOMP_FUNC(004C6850) { decomp::BroLvl_tunisia_SpawnArrayAtPositions(ctx); }
DECOMP_FUNC(004C7060) { decomp::BroLvl_tunisia_RandomArgEntity(ctx); }
DECOMP_FUNC(004C71A0) { decomp::BroLvl_tunisia_TriggersOff(ctx); }
DECOMP_FUNC(004C7320) { decomp::BroLvl_tunisia_AddThreadImport_C7320(ctx); }
DECOMP_FUNC(004C7360) { decomp::BroLvl_tunisia_Event2NoBacktrackOff(ctx); }
DECOMP_FUNC(004C74E0) { decomp::BroLvl_tunisia_CrossroadsHalftrackStart(ctx); }
DECOMP_FUNC(004C79F8) { decomp::BroLvl_tunisia_HalftrackCrew_Buildings(ctx); }
DECOMP_FUNC(004C9490) { decomp::BroLvl_tunisia_ThreadOnDefault70C2E5BB(ctx); }
DECOMP_FUNC(004C94E0) { decomp::BroLvl_tunisia_Call9228C0Thread(ctx); }
DECOMP_FUNC(004C9510) { decomp::BroLvl_tunisia_PathExitSwitch(ctx); }
DECOMP_FUNC(004C954D) { decomp::BroLvl_tunisia_PathExitSwitch_Loop(ctx); }
DECOMP_FUNC(004C96F0) { decomp::BroLvl_tunisia_ArrayCopyLoopA(ctx); }
DECOMP_FUNC(004C9850) { decomp::BroLvl_tunisia_ArrayCopyLoopB(ctx); }
DECOMP_FUNC(004C98AD) { decomp::BroLvl_tunisia_ArrayCopyLoopB_Loop(ctx); }
DECOMP_FUNC(004C99D0) { decomp::BroLvl_tunisia_SetupArrayFieldA22FA6BA(ctx); }
DECOMP_FUNC(004C9D00) { decomp::BroLvl_tunisia_SetupCrossroadsStart(ctx); }
DECOMP_FUNC(004CA3D0) { decomp::BroLvl_tunisia_GatherValidSpawned(ctx); }
DECOMP_FUNC(004CB260) { decomp::BroLvl_tunisia_FakeTarget(ctx); }
DECOMP_FUNC(004CB4F0) { decomp::BroLvl_tunisia_KeyArrayGoal(ctx); }
DECOMP_FUNC(004CB5F0) { decomp::BroLvl_tunisia_KeyArrayGoal_Check(ctx); }
DECOMP_FUNC(004CB620) { decomp::BroLvl_tunisia_FieldB527D7F6Spawn(ctx); }
DECOMP_FUNC(004CB770) { decomp::BroLvl_tunisia_FieldB527D7F6Remove(ctx); }
DECOMP_FUNC(004CFBE0) { decomp::BroLvl_tunisia_SpawnWithAccuracy(ctx); }
DECOMP_FUNC(004D1AE0) { decomp::BroLvl_tunisia_SetupEvent4Panzer1Targets(ctx); }
DECOMP_FUNC(004D1D20) { decomp::Bro_tunisia2__event4_AddFriendlyTargetsToTank(ctx); }
DECOMP_FUNC(004D27C0) { decomp::BroLvl_tunisia_SpawnWithAccuracy_D27C0(ctx); }
DECOMP_FUNC(004D8280) { decomp::BroLvl_tunisia_Reinforcements(ctx); }
DECOMP_FUNC(004D99D0) { decomp::BroScr_SetWheelSmokeFxCall_TUNISIA(ctx); }
DECOMP_FUNC(004DC0A0) { decomp::BroLvl_tunisia_FlakGunCrew(ctx); }
DECOMP_FUNC(004DC320) { decomp::BroLvl_tunisia_FlakGunCrew_Threads(ctx); }
DECOMP_FUNC(004E0710) { decomp::BroLvl_tunisia_RegisterKeyE0710(ctx); }
DECOMP_FUNC(004E4DD0) { decomp::BroLvl_tunisia_RegisterHalftrackGunnerAnims(ctx); }
DECOMP_FUNC(004E6170) { decomp::BroLvl_tunisia_AttachDroneDriver(ctx); }
DECOMP_FUNC(004E7CF0) { decomp::BroLvl_tunisia_Event6Vehicles_Setup(ctx); }
DECOMP_FUNC(004E8DF0) { decomp::LevelScript_tunisia_Main(ctx); }
DECOMP_FUNC(004E9320) { decomp::AeThreadFunctor4_ent_str_str_i_TUNISIA_Ctor(ctx); }
DECOMP_FUNC(004E93A0) { decomp::AeThreadFunctor4_ent_str_str_i_TUNISIA_Invoke(ctx); }
DECOMP_FUNC(004E94C0) { decomp::AeThreadFunctor9_ent_i_f_f_i_i_i_f_b_Invoke(ctx); }
DECOMP_FUNC(004E9680) { decomp::Scr_StartThread_ent_i_f_f_i_i_i_f_b_TUNISIA(ctx); }
DECOMP_FUNC(004E97B0) { decomp::AeThreadFunctor7_ent_vec_vec_str_str_arrent_vec_TUNISIA_Ctor(ctx); }
DECOMP_FUNC(004E98B0) { decomp::AeThreadFunctor7_ent_vec_vec_str_str_arrent_vec_TUNISIA_Dtor(ctx); }
DECOMP_FUNC(004E9920) { decomp::AeThreadFunctor7_ent_vec_vec_str_str_arrent_vec_TUNISIA_Invoke(ctx); }
DECOMP_FUNC(004E9A00) { decomp::Scr_StartThread_ent_vec_vec_str_str_arrent_vec_TUNISIA(ctx); }
DECOMP_FUNC(004E9AC0) { decomp::BroLvl_tunisia_NewHashMapKeyField(ctx); }
DECOMP_FUNC(004E9B30) { decomp::BroLvl_tunisia_GetHashMapKeyField(ctx); }
DECOMP_FUNC(004E9BC0) { decomp::BroLvl_tunisia_NewHashMapCopy(ctx); }
DECOMP_FUNC(004EA9F0) { decomp::BroLvl_tunisia_Level_Ctor(ctx); }
