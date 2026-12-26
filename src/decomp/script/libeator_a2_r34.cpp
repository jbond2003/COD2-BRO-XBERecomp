// script / LIBEATOR mission section, agent 2 round 34: libeator level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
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

// BroLvl_libeator_EndOn_GetAngles (005673C0): calls the script interface's Scr_EndOn, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill
void BroLvl_libeator_EndOn_GetAngles(X86Context& c) {
    c.esp = c.esp - 0x30u;  // 005673C0 sub esp, 0x30
    Push(c, c.ebx);  // 005673C3 push ebx
    Push(c, c.esi);  // 005673C4 push esi
    c.esi = R32(c.esp + 0x3Cu);  // 005673C5 mov esi, [esp+0x3C]
    Push(c, c.edi);  // 005673C9 push edi
    Push(c, 0x6730AE8u);  // 005673CA push 0x6730AE8
    Push(c, c.esi);  // 005673CF push esi
    CallAt(c, R32(0x922188u), 0x005673D6);  // 005673D0 call [0x00922188]
    c.edi = R32(0x8C9140u);  // 005673D6 mov edi, [0x008C9140]
    c.ebx = 0x6A3BCC1u;  // 005673DC mov ebx, 0x6A3BCC1
loc_005673E1:
    c.esp = c.esp + 0x8u;  // 005673E1 add esp, 0x08
    c.eax = c.esp + 0x24u;  // 005673E4 lea eax, [esp+0x24]
    Push(c, c.esi);  // 005673E8 push esi
    Push(c, c.eax);  // 005673E9 push eax
    CallAt(c, R32(0x922BA0u), 0x005673F0);  // 005673EA call [0x00922BA0]
    c.ecx = R32(c.eax);  // 005673F0 mov ecx, [eax]
    W32(c.esp + 0x14u, c.ecx);  // 005673F2 mov [esp+0x14], ecx
    c.edx = R32(c.eax + 0x4u);  // 005673F6 mov edx, [eax+0x04]
    W32(c.esp + 0x18u, c.edx);  // 005673F9 mov [esp+0x18], edx
    c.eax = R32(c.eax + 0x8u);  // 005673FD mov eax, [eax+0x08]
    c.ecx = c.esp + 0x38u;  // 00567400 lea ecx, [esp+0x38]
    Push(c, c.esi);  // 00567404 push esi
    Push(c, c.ecx);  // 00567405 push ecx
    W32(c.esp + 0x24u, c.eax);  // 00567406 mov [esp+0x24], eax
    CallAt(c, R32(0x922B20u), 0x00567410);  // 0056740A call [0x00922B20]
    c.edx = R32(c.eax);  // 00567410 mov edx, [eax]
    W32(c.esp + 0x28u, c.edx);  // 00567412 mov [esp+0x28], edx
    c.ecx = R32(c.eax + 0x4u);  // 00567416 mov ecx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.ecx);  // 00567419 mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x8u);  // 0056741D mov edx, [eax+0x08]
    Push(c, c.edi);  // 00567420 push edi
    c.eax = c.esp + 0x20u;  // 00567421 lea eax, [esp+0x20]
    Push(c, c.eax);  // 00567425 push eax
    c.ecx = c.esp + 0x30u;  // 00567426 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0056742A push ecx
    Push(c, 0x6A3BCC1u);  // 0056742B push 0x6A3BCC1
    Push(c, c.esi);  // 00567430 push esi
    W32(c.esp + 0x44u, c.edx);  // 00567431 mov [esp+0x44], edx
    CallAt(c, R32(0x9224C0u), 0x0056743B);  // 00567435 call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 0056743B add esp, 0x24
    Push(c, c.ebx);  // 0056743E push ebx
    Push(c, c.ecx);  // 0056743F push ecx
    c.eax = c.esp;  // 00567440 mov eax, esp
    W32(c.eax, c.esi);  // 00567442 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00567449);  // 00567444 call 0x0011E570
    goto loc_005673E1;  // 00567449 jmp 0x005673E1
}

// BroLvl_libeator_EndOn_HudSetTextByHash_MX_LIB02_BallTurret (00567E50): calls the script interface's Scr_EndOn, the script interface's GScr_HudSetTextByHash, Scr_Wait, the script interface's GScr_HudSetTextByHash, Scr_Wait, the script interface's GScr_MusicStop, the script interface's GScr_MusicPlay ("MX_LIB02_BallTurret"); in an SEH frame, its script strings released
void BroLvl_libeator_EndOn_HudSetTextByHash_MX_LIB02_BallTurret(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00567E50 push 0xFFFFFFFF
    Push(c, 0x34C072u);  // 00567E52 push 0x34C072
    c.eax = R32(c.fs_base);  // 00567E57 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00567E5D push eax
    W32(c.fs_base, c.esp);  // 00567E5E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00567E65 push ecx
    c.eax = R32(0x921E54u);  // 00567E66 mov eax, [0x00921E54]
    if (c.eax != 0) {  // 00567E6D jz 0x00567E74
        c.eax = c.eax + 0x4u;  // 00567E6F add eax, 0x04
        goto loc_00567E76;  // 00567E72 jmp 0x00567E76
    }
    c.eax = 0u;  // 00567E74 xor eax, eax
loc_00567E76:
    c.eax = R32(c.eax);  // 00567E76 mov eax, [eax]
    Push(c, 0xAF6736A1u);  // 00567E78 push 0xAF6736A1
    Push(c, c.eax);  // 00567E7D push eax
    CallAt(c, R32(0x922188u), 0x00567E84);  // 00567E7E call [0x00922188]
    Push(c, 0x2BF17A08u);  // 00567E84 push 0x2BF17A08
    CallAt(c, R32(0x922364u), 0x00567E8F);  // 00567E89 call [0x00922364]
    Push(c, 0x40B00000u);  // 00567E8F push 0x40B00000
    CallAt(c, 0x0011E4F0, 0x00567E99);  // 00567E94 call 0x0011E4F0
    Push(c, 0x2BF17A09u);  // 00567E99 push 0x2BF17A09
    CallAt(c, R32(0x922364u), 0x00567EA4);  // 00567E9E call [0x00922364]
    Push(c, 0x42A00000u);  // 00567EA4 push 0x42A00000
    CallAt(c, 0x0011E4F0, 0x00567EAE);  // 00567EA9 call 0x0011E4F0
    Push(c, 0x0u);  // 00567EAE push 0x00
    CallAt(c, R32(0x92230Cu), 0x00567EB6);  // 00567EB0 call [0x0092230C]
    c.esp = c.esp + 0x1Cu;  // 00567EB6 add esp, 0x1C
    Push(c, 0x805494u);  // 00567EB9 push 0x805494
    c.ecx = c.esp + 0x4u;  // 00567EBE lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x00567EC7);  // 00567EC2 call 0x0011EB50
    c.eax = c.esp;  // 00567EC7 lea eax, [esp]
    Push(c, c.eax);  // 00567ECA push eax
    W32(c.esp + 0x10u, 0x0u);  // 00567ECB mov dword ptr [esp+0x10], 0x00
    CallAt(c, R32(0x922308u), 0x00567ED9);  // 00567ED3 call [0x00922308]
    c.esp = c.esp + 0x4u;  // 00567ED9 add esp, 0x04
    c.ecx = c.esp;  // 00567EDC lea ecx, [esp]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 00567EDF mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00567EEC);  // 00567EE7 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 00567EEC mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 00567EF0 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00567EF7 add esp, 0x10
    return Ret(c);  // 00567EFA ret
}

// BroLvl_libeator_Notify1D084530 (00568270): calls the script interface's Scr_QueueNotify, Scr_WaitFrames, the script interface's Scr_RandomFloat, the script interface's ScrEnt_GetAngles (3 times), the script interface's GScr_RotateTo, Scr_WaitTill (notify hashes 0x1D084530, 0x3F800000, 0x3EE66666, 0x3F000000)
void BroLvl_libeator_Notify1D084530(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 00568270 sub esp, 0x0C
    Push(c, c.esi);  // 00568273 push esi
    c.esi = R32(c.esp + 0x14u);  // 00568274 mov esi, [esp+0x14]
    Push(c, 0x1D084530u);  // 00568278 push 0x1D084530
    Push(c, c.esi);  // 0056827D push esi
    CallAt(c, R32(0x9221A4u), 0x00568284);  // 0056827E call [0x009221A4]
    Push(c, 0x0u);  // 00568284 push 0x00
    CallAt(c, 0x0011E540, 0x0056828B);  // 00568286 call 0x0011E540
    Push(c, 0x3F800000u);  // 0056828B push 0x3F800000
    CallAt(c, R32(0x922230u), 0x00568296);  // 00568290 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EB20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00568296 fadd [0x0083EB20]
    c.eax = c.esp + 0x14u;  // 0056829C lea eax, [esp+0x14]
    Push(c, c.esi);  // 005682A0 push esi
    FstpF(c, c.esp + 0x28u);  // 005682A1 fstp [esp+0x28]
    Push(c, c.eax);  // 005682A5 push eax
    CallAt(c, R32(0x922BA0u), 0x005682AC);  // 005682A6 call [0x00922BA0]
    c.ecx = c.esp + 0x1Cu;  // 005682AC lea ecx, [esp+0x1C]
    Push(c, c.esi);  // 005682B0 push esi
    Push(c, c.ecx);  // 005682B1 push ecx
    CallAt(c, R32(0x922BA0u), 0x005682B8);  // 005682B2 call [0x00922BA0]
    c.edx = c.esp + 0x24u;  // 005682B8 lea edx, [esp+0x24]
    Push(c, c.esi);  // 005682BC push esi
    Push(c, c.edx);  // 005682BD push edx
    CallAt(c, R32(0x922BA0u), 0x005682C4);  // 005682BE call [0x00922BA0]
    c.eax = R32(c.esp + 0x3Cu);  // 005682C4 mov eax, [esp+0x3C]
    c.xmm[0] = X86Xmm{};  // 005682C8 xorps xmm0, xmm0
    Push(c, 0x3EE66666u);  // 005682CB push 0x3EE66666
    Push(c, 0x3F000000u);  // 005682D0 push 0x3F000000
    Push(c, c.eax);  // 005682D5 push eax
    c.ecx = c.esp + 0x38u;  // 005682D6 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 005682DA push ecx
    Push(c, c.esi);  // 005682DB push esi
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 005682DC movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 005682E2 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 005682E8 movss [esp+0x48], xmm0
    CallAt(c, R32(0x9227A8u), 0x005682F4);  // 005682EE call [0x009227A8]
    c.esp = c.esp + 0x3Cu;  // 005682F4 add esp, 0x3C
    c.eax = 0xAE6D9D1Du;  // 005682F7 mov eax, 0xAE6D9D1D
    Push(c, c.eax);  // 005682FC push eax
    Push(c, c.ecx);  // 005682FD push ecx
    c.eax = c.esp;  // 005682FE mov eax, esp
    W32(c.eax, c.esi);  // 00568300 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00568307);  // 00568302 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00568307 add esp, 0x08
    c.esi = Pop(c);  // 0056830A pop esi
    c.esp = c.esp + 0xCu;  // 0056830B add esp, 0x0C
    return Ret(c);  // 0056830E ret
}

// BroLvl_libeator_Wait_QueueNotify (00568930): calls Scr_Wait, the script interface's Scr_QueueNotify, the script interface's GScr_MissionFailed (notify hashes 0xFFFFFFFF, 0x40000000, 0xA264707F); sets to 1 the byte +0xF0 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_libeator_Wait_QueueNotify(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00568930 push 0xFFFFFFFF
    Push(c, 0x34C0D2u);  // 00568932 push 0x34C0D2
    c.eax = R32(c.fs_base);  // 00568937 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0056893D push eax
    W32(c.fs_base, c.esp);  // 0056893E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00568945 push ecx
    Push(c, 0x40000000u);  // 00568946 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x00568950);  // 0056894B call 0x0011E4F0
    c.eax = R32(0x921E54u);  // 00568950 mov eax, [0x00921E54]
    c.esp = c.esp + 0x4u;  // 00568955 add esp, 0x04
    if (c.eax != 0) {  // 0056895A jz 0x00568961
        c.eax = c.eax + 0x4u;  // 0056895C add eax, 0x04
        goto loc_00568963;  // 0056895F jmp 0x00568963
    }
    c.eax = 0u;  // 00568961 xor eax, eax
loc_00568963:
    c.eax = R32(c.eax);  // 00568963 mov eax, [eax]
    Push(c, 0xA264707Fu);  // 00568965 push 0xA264707F
    Push(c, c.eax);  // 0056896A push eax
    CallAt(c, R32(0x9221A4u), 0x00568971);  // 0056896B call [0x009221A4]
    c.eax = R32(0x921E54u);  // 00568971 mov eax, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 00568976 add esp, 0x08
    Push(c, 0x8054F8u);  // 00568979 push 0x8054F8
    c.ecx = c.esp + 0x4u;  // 0056897E lea ecx, [esp+0x04]
    W8(c.eax + 0xF0u, uint8_t(0x1u));  // 00568982 mov byte ptr [eax+0xF0], 0x01
    CallAt(c, 0x0011EB50, 0x0056898E);  // 00568989 call 0x0011EB50
    c.ecx = c.esp;  // 0056898E lea ecx, [esp]
    Push(c, c.ecx);  // 00568991 push ecx
    W32(c.esp + 0x10u, 0x0u);  // 00568992 mov dword ptr [esp+0x10], 0x00
    CallAt(c, R32(0x922438u), 0x005689A0);  // 0056899A call [0x00922438]
    c.esp = c.esp + 0x4u;  // 005689A0 add esp, 0x04
    c.ecx = c.esp;  // 005689A3 lea ecx, [esp]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 005689A6 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005689B3);  // 005689AE call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 005689B3 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 005689B7 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 005689BE add esp, 0x10
    return Ret(c);  // 005689C1 ret
}

// BroLvl_libeator_Default_EF6522F9_Default_EEAD8089 (0056A300): calls ScrField_Default_EF6522F9, ScrField_Default_EEAD8089, Scr_WaitTill, the script interface's GScr_Delete (2 times)
void BroLvl_libeator_Default_EF6522F9_Default_EEAD8089(X86Context& c) {
    Push(c, c.ebx);  // 0056A300 push ebx
    Push(c, c.esi);  // 0056A301 push esi
    c.esi = R32(c.esp + 0xCu);  // 0056A302 mov esi, [esp+0x0C]
    Push(c, c.edi);  // 0056A306 push edi
    Push(c, c.ecx);  // 0056A307 push ecx
    c.eax = c.esp;  // 0056A308 mov eax, esp
    W32(c.eax, c.esi);  // 0056A30A mov [eax], esi
    CallAt(c, 0x0012E160, 0x0056A311);  // 0056A30C call 0x0012E160
    c.edi = R32(c.eax);  // 0056A311 mov edi, [eax]
    c.eax = c.esp;  // 0056A313 mov eax, esp
    W32(c.eax, c.esi);  // 0056A315 mov [eax], esi
    CallAt(c, 0x0012ED10, 0x0056A31C);  // 0056A317 call 0x0012ED10
    c.ebx = R32(c.eax);  // 0056A31C mov ebx, [eax]
    c.esp = c.esp + 0x4u;  // 0056A31E add esp, 0x04
    c.eax = 0x6730AE8u;  // 0056A321 mov eax, 0x6730AE8
    Push(c, c.eax);  // 0056A326 push eax
    Push(c, c.ecx);  // 0056A327 push ecx
    c.eax = c.esp;  // 0056A328 mov eax, esp
    W32(c.eax, c.esi);  // 0056A32A mov [eax], esi
    CallAt(c, 0x0011E570, 0x0056A331);  // 0056A32C call 0x0011E570
    Push(c, c.edi);  // 0056A331 push edi
    CallAt(c, R32(0x922214u), 0x0056A338);  // 0056A332 call [0x00922214]
    c.esp = c.esp + 0xCu;  // 0056A338 add esp, 0x0C
    if (c.eax != 0) {  // 0056A33D jz 0x0056A349
        Push(c, c.edi);  // 0056A33F push edi
        CallAt(c, R32(0x922540u), 0x0056A346);  // 0056A340 call [0x00922540]
        c.esp = c.esp + 0x4u;  // 0056A346 add esp, 0x04
    }
    Push(c, c.ebx);  // 0056A349 push ebx
    CallAt(c, R32(0x922214u), 0x0056A350);  // 0056A34A call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0056A350 add esp, 0x04
    if (c.eax != 0) {  // 0056A355 jz 0x0056A361
        Push(c, c.ebx);  // 0056A357 push ebx
        CallAt(c, R32(0x922540u), 0x0056A35E);  // 0056A358 call [0x00922540]
        c.esp = c.esp + 0x4u;  // 0056A35E add esp, 0x04
    }
    c.edi = Pop(c);  // 0056A361 pop edi
    c.esi = Pop(c);  // 0056A362 pop esi
    c.ebx = Pop(c);  // 0056A363 pop ebx
    return Ret(c);  // 0056A364 ret
}

// BroLvl_libeator_EndOn_GetTurretTarget (0056BCB0): calls the script interface's Scr_EndOn, the script interface's Scr_GetTurretTarget (2 times), Scr_WaitFrames
void BroLvl_libeator_EndOn_GetTurretTarget(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x921E54u);  // 0056BCB0 mov eax, [0x00921E54]
    ua = c.eax;
    Push(c, c.esi);  // 0056BCB7 push esi
    Push(c, c.edi);  // 0056BCB8 push edi
    if (ua != 0) {  // 0056BCB9 jz 0x0056BCC0
        c.eax = c.eax + 0x4u;  // 0056BCBB add eax, 0x04
        goto loc_0056BCC2;  // 0056BCBE jmp 0x0056BCC2
    }
    c.eax = 0u;  // 0056BCC0 xor eax, eax
loc_0056BCC2:
    c.eax = R32(c.eax);  // 0056BCC2 mov eax, [eax]
    Push(c, 0x9573C605u);  // 0056BCC4 push 0x9573C605
    Push(c, c.eax);  // 0056BCC9 push eax
    CallAt(c, R32(0x922188u), 0x0056BCD0);  // 0056BCCA call [0x00922188]
    c.edi = R32(c.esp + 0x14u);  // 0056BCD0 mov edi, [esp+0x14]
    Push(c, c.edi);  // 0056BCD4 push edi
    CallAt(c, R32(0x922588u), 0x0056BCDB);  // 0056BCD5 call [0x00922588]
    Push(c, c.eax);  // 0056BCDB push eax
    CallAt(c, R32(0x922214u), 0x0056BCE2);  // 0056BCDC call [0x00922214]
    c.esp = c.esp + 0x10u;  // 0056BCE2 add esp, 0x10
    if (c.eax == 0) goto loc_0056BD0E;  // 0056BCE7 jz 0x0056BD0E
    c.esp = c.esp;  // 0056BCE9 lea esp, [esp]
loc_0056BCF0:
    Push(c, c.edi);  // 0056BCF0 push edi
    CallAt(c, R32(0x922588u), 0x0056BCF7);  // 0056BCF1 call [0x00922588]
    Push(c, 0x0u);  // 0056BCF7 push 0x00
    c.esi = c.eax;  // 0056BCF9 mov esi, eax
    CallAt(c, 0x0011E540, 0x0056BD00);  // 0056BCFB call 0x0011E540
    Push(c, c.esi);  // 0056BD00 push esi
    CallAt(c, R32(0x922214u), 0x0056BD07);  // 0056BD01 call [0x00922214]
    c.esp = c.esp + 0xCu;  // 0056BD07 add esp, 0x0C
    if (c.eax != 0) goto loc_0056BCF0;  // 0056BD0C jnz 0x0056BCF0
loc_0056BD0E:
    c.edi = Pop(c);  // 0056BD0E pop edi
    c.esi = Pop(c);  // 0056BD0F pop esi
    return Ret(c);  // 0056BD10 ret
}

// BroLvl_libeator_WaitTill_ScrIface_Jump9E8 (0056FCB0): calls Scr_WaitTill, ScrIface_Jump9E8, ScriptKeyTable_Find, BroLvl_prologue_KeyTable_SetFromPtr, the script interface's HudApi_SetMessageValue
void BroLvl_libeator_WaitTill_ScrIface_Jump9E8(X86Context& c) {
    Push(c, c.esi);  // 0056FCB0 push esi
    c.esi = R32(c.esp + 0xCu);  // 0056FCB1 mov esi, [esp+0x0C]
    c.eax = 0xE6F61FF2u;  // 0056FCB5 mov eax, 0xE6F61FF2
    Push(c, c.eax);  // 0056FCBA push eax
    Push(c, c.ecx);  // 0056FCBB push ecx
    c.eax = c.esp;  // 0056FCBC mov eax, esp
    W32(c.eax, c.esi);  // 0056FCBE mov [eax], esi
    CallAt(c, 0x0011E570, 0x0056FCC5);  // 0056FCC0 call 0x0011E570
    Push(c, c.esi);  // 0056FCC5 push esi
    CallAt(c, 0x0011DB20, 0x0056FCCB);  // 0056FCC6 call 0x0011DB20
    c.esi = c.eax;  // 0056FCCB mov esi, eax
    c.esp = c.esp + 0xCu;  // 0056FCCD add esp, 0x0C
    if (c.esi == 0) {  // 0056FCD2 jnz 0x0056FCD9
        c.esi = 0x922E94u;  // 0056FCD4 mov esi, 0x922E94
    }
    Push(c, 0x49AA371Au);  // 0056FCD9 push 0x49AA371A
    c.ecx = c.esi;  // 0056FCDE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0056FCE5);  // 0056FCE0 call 0x0011DB70
    if (c.eax == 0) {  // 0056FCE7 jnz 0x0056FCFE
        W32(c.esp + 0xCu, c.eax);  // 0056FCE9 mov [esp+0x0C], eax
        c.eax = c.esp + 0xCu;  // 0056FCED lea eax, [esp+0x0C]
        Push(c, c.eax);  // 0056FCF1 push eax
        Push(c, 0x49AA371Au);  // 0056FCF2 push 0x49AA371A
        c.ecx = c.esi;  // 0056FCF7 mov ecx, esi
        CallAt(c, 0x00458E10, 0x0056FCFE);  // 0056FCF9 call 0x00458E10
    }
    c.ecx = R32(c.eax);  // 0056FCFE mov ecx, [eax]
    if (c.ecx == R32(0x921E68u)) {  // 0056FD06 jnz 0x0056FD34
        c.eax = R32(0x921E54u);  // 0056FD08 mov eax, [0x00921E54]
        W32(c.eax + 0x98Cu, R32(c.eax + 0x98Cu) + 1u);  // 0056FD0D inc [eax+0x98C]
        c.eax = R32(0x921E54u);  // 0056FD13 mov eax, [0x00921E54]
        W32(c.eax + 0xD24u, R32(c.eax + 0xD24u) + 1u);  // 0056FD18 inc [eax+0xD24]
        c.edx = R32(0x921E54u);  // 0056FD1E mov edx, [0x00921E54]
        c.eax = R32(c.edx + 0x98Cu);  // 0056FD24 mov eax, [edx+0x98C]
        Push(c, c.eax);  // 0056FD2A push eax
        CallAt(c, R32(0x922380u), 0x0056FD31);  // 0056FD2B call [0x00922380]
        c.esp = c.esp + 0x4u;  // 0056FD31 add esp, 0x04
    }
    c.esi = Pop(c);  // 0056FD34 pop esi
    return Ret(c);  // 0056FD35 ret
}

// BroLvl_libeator_WaitTill_003768B8_IsDefined_LIBEATOR (00570330): calls Scr_WaitTill, ScrField_003768B8_IsDefined_LIBEATOR, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's GScr_FreeSound, the script interface's GScr_Delete
void BroLvl_libeator_WaitTill_003768B8_IsDefined_LIBEATOR(X86Context& c) {
    Push(c, c.esi);  // 00570330 push esi
    Push(c, c.edi);  // 00570331 push edi
    c.edi = R32(c.esp + 0x10u);  // 00570332 mov edi, [esp+0x10]
    c.eax = 0x80CECB27u;  // 00570336 mov eax, 0x80CECB27
    Push(c, c.eax);  // 0057033B push eax
    Push(c, c.ecx);  // 0057033C push ecx
    c.eax = c.esp;  // 0057033D mov eax, esp
    W32(c.eax, c.edi);  // 0057033F mov [eax], edi
    CallAt(c, 0x0011E570, 0x00570346);  // 00570341 call 0x0011E570
    c.esp = c.esp + 0x4u;  // 00570346 add esp, 0x04
    c.eax = c.esp;  // 00570349 mov eax, esp
    c.esi = c.esp + 0x14u;  // 0057034B lea esi, [esp+0x14]
    W32(c.eax, c.edi);  // 0057034F mov [eax], edi
    CallAt(c, 0x0056AE40, 0x00570356);  // 00570351 call 0x0056AE40
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00570356 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 00570358 add esp, 0x04
    if ((c.ecx & 0xFF) != 0) {  // 0057035D jz 0x005703A1
        Push(c, c.edi);  // 0057035F push edi
        CallAt(c, 0x0011DB20, 0x00570365);  // 00570360 call 0x0011DB20
        c.esi = c.eax;  // 00570365 mov esi, eax
        c.esp = c.esp + 0x4u;  // 00570367 add esp, 0x04
        if (c.esi == 0) {  // 0057036C jnz 0x00570373
            c.esi = 0x922E94u;  // 0057036E mov esi, 0x922E94
        }
        Push(c, 0x3768B8u);  // 00570373 push 0x3768B8
        c.ecx = c.esi;  // 00570378 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x0057037F);  // 0057037A call 0x0011DB70
        if (c.eax == 0) {  // 00570381 jnz 0x00570395
            c.eax = R32(0x922EC0u);  // 00570383 mov eax, [0x00922EC0]
            Push(c, c.eax);  // 00570388 push eax
            Push(c, 0x3768B8u);  // 00570389 push 0x3768B8
            c.ecx = c.esi;  // 0057038E mov ecx, esi
            CallAt(c, 0x0011EA10, 0x00570395);  // 00570390 call 0x0011EA10
        }
        c.eax = R32(c.eax);  // 00570395 mov eax, [eax]
        Push(c, c.eax);  // 00570397 push eax
        CallAt(c, R32(0x9221F4u), 0x0057039E);  // 00570398 call [0x009221F4]
        c.esp = c.esp + 0x4u;  // 0057039E add esp, 0x04
    }
    Push(c, c.edi);  // 005703A1 push edi
    CallAt(c, R32(0x922540u), 0x005703A8);  // 005703A2 call [0x00922540]
    c.esp = c.esp + 0x4u;  // 005703A8 add esp, 0x04
    c.edi = Pop(c);  // 005703AB pop edi
    c.esi = Pop(c);  // 005703AC pop esi
    return Ret(c);  // 005703AD ret
}

// BroLvl_libeator_EndOn_ScrIface_Jump9E8_5703B0 (005703B0): calls the script interface's Scr_EndOn (3 times), ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's Scr_EndOn, ScrCall_ScrEnt_GetTargetname, Scr_WaitFrames; in an SEH frame, its script strings released
void BroLvl_libeator_EndOn_ScrIface_Jump9E8_5703B0(X86Context& c) {
    c.eax = R32(c.fs_base);  // 005703B0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 005703B6 push 0xFFFFFFFF
    Push(c, 0x34C3DCu);  // 005703B8 push 0x34C3DC
    Push(c, c.eax);  // 005703BD push eax
    W32(c.fs_base, c.esp);  // 005703BE mov fs:[0x00000000], esp
    Push(c, c.esi);  // 005703C5 push esi
    c.esi = R32(c.esp + 0x14u);  // 005703C6 mov esi, [esp+0x14]
    Push(c, 0x6730AE8u);  // 005703CA push 0x6730AE8
    Push(c, c.esi);  // 005703CF push esi
    CallAt(c, R32(0x922188u), 0x005703D6);  // 005703D0 call [0x00922188]
    Push(c, 0xB6A4530u);  // 005703D6 push 0xB6A4530
    Push(c, c.esi);  // 005703DB push esi
    CallAt(c, R32(0x922188u), 0x005703E2);  // 005703DC call [0x00922188]
    Push(c, 0xE6F61FF2u);  // 005703E2 push 0xE6F61FF2
    Push(c, c.esi);  // 005703E7 push esi
    CallAt(c, R32(0x922188u), 0x005703EE);  // 005703E8 call [0x00922188]
    Push(c, c.esi);  // 005703EE push esi
    CallAt(c, 0x0011DB20, 0x005703F4);  // 005703EF call 0x0011DB20
    c.esi = c.eax;  // 005703F4 mov esi, eax
    c.esp = c.esp + 0x1Cu;  // 005703F6 add esp, 0x1C
    if (c.esi == 0) {  // 005703FB jnz 0x00570402
        c.esi = 0x922E94u;  // 005703FD mov esi, 0x922E94
    }
    Push(c, 0xAE2893A2u);  // 00570402 push 0xAE2893A2
    c.ecx = c.esi;  // 00570407 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0057040E);  // 00570409 call 0x0011DB70
    if (c.eax == 0) {  // 00570410 jnz 0x0057041F
        Push(c, c.eax);  // 00570412 push eax
        Push(c, 0xAE2893A2u);  // 00570413 push 0xAE2893A2
        c.ecx = c.esi;  // 00570418 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0057041F);  // 0057041A call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 0057041F mov eax, [eax]
    Push(c, 0x6730AE8u);  // 00570421 push 0x6730AE8
    Push(c, c.eax);  // 00570426 push eax
    CallAt(c, R32(0x922188u), 0x0057042D);  // 00570427 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 0057042D add esp, 0x08
    c.eax = c.esp + 0x14u;  // 00570430 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00570434 push eax
    c.ecx = c.esp + 0x1Cu;  // 00570435 lea ecx, [esp+0x1C]
    CallAt(c, 0x00119EF0, 0x0057043E);  // 00570439 call 0x00119EF0
    W32(c.esp + 0xCu, 0x0u);  // 0057043E mov dword ptr [esp+0x0C], 0x00
loc_00570446:
    Push(c, 0x0u);  // 00570446 push 0x00
    CallAt(c, 0x0011E540, 0x0057044D);  // 00570448 call 0x0011E540
    c.esp = c.esp + 0x4u;  // 0057044D add esp, 0x04
    goto loc_00570446;  // 00570450 jmp 0x00570446
}

// BroLvl_libeator_EndOn_ScrIface_Jump9E8 (00573940): calls the script interface's Scr_EndOn, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrString_FromIntB, Scr_WaitFrames; in an SEH frame, its script strings released
void BroLvl_libeator_EndOn_ScrIface_Jump9E8(X86Context& c) {
    c.eax = R32(c.fs_base);  // 00573940 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00573946 push 0xFFFFFFFF
    Push(c, 0x34C668u);  // 00573948 push 0x34C668
    Push(c, c.eax);  // 0057394D push eax
    W32(c.fs_base, c.esp);  // 0057394E mov fs:[0x00000000], esp
    Push(c, c.esi);  // 00573955 push esi
    c.esi = R32(c.esp + 0x14u);  // 00573956 mov esi, [esp+0x14]
    Push(c, 0x9A73C1C0u);  // 0057395A push 0x9A73C1C0
    Push(c, c.esi);  // 0057395F push esi
    CallAt(c, R32(0x922188u), 0x00573966);  // 00573960 call [0x00922188]
    Push(c, c.esi);  // 00573966 push esi
    CallAt(c, 0x0011DB20, 0x0057396C);  // 00573967 call 0x0011DB20
    c.esi = c.eax;  // 0057396C mov esi, eax
    c.esp = c.esp + 0xCu;  // 0057396E add esp, 0x0C
    if (c.esi == 0) {  // 00573973 jnz 0x0057397A
        c.esi = 0x922E94u;  // 00573975 mov esi, 0x922E94
    }
    Push(c, 0x77C745B5u);  // 0057397A push 0x77C745B5
    c.ecx = c.esi;  // 0057397F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00573986);  // 00573981 call 0x0011DB70
    if (c.eax == 0) {  // 00573988 jnz 0x0057399C
        c.eax = R32(0x922EC0u);  // 0057398A mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0057398F push eax
        Push(c, 0x77C745B5u);  // 00573990 push 0x77C745B5
        c.ecx = c.esi;  // 00573995 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0057399C);  // 00573997 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 0057399C mov eax, [eax]
    Push(c, c.eax);  // 0057399E push eax
    c.ecx = c.esp + 0x18u;  // 0057399F lea ecx, [esp+0x18]
    CallAt(c, 0x0011DF90, 0x005739A8);  // 005739A3 call 0x0011DF90
    W32(c.esp + 0xCu, 0x0u);  // 005739A8 mov dword ptr [esp+0x0C], 0x00
loc_005739B0:
    Push(c, 0x0u);  // 005739B0 push 0x00
    CallAt(c, 0x0011E540, 0x005739B7);  // 005739B2 call 0x0011E540
    c.esp = c.esp + 0x4u;  // 005739B7 add esp, 0x04
    goto loc_005739B0;  // 005739BA jmp 0x005739B0
}

// BroLvl_libeator_WaitTill_WaitFrames (005740F0): calls Scr_WaitTill (2 times), Scr_WaitFrames, Scr_StartThreadFunctor1
void BroLvl_libeator_WaitTill_WaitFrames(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x921E54u);  // 005740F0 mov eax, [0x00921E54]
    ua = c.eax;
    Push(c, c.esi);  // 005740F7 push esi
    if (ua != 0) {  // 005740F8 jz 0x005740FF
        c.ecx = c.eax + 0x4u;  // 005740FA lea ecx, [eax+0x04]
        goto loc_00574101;  // 005740FD jmp 0x00574101
    }
    c.ecx = 0u;  // 005740FF xor ecx, ecx
loc_00574101:
    c.eax = 0x2465537Du;  // 00574101 mov eax, 0x2465537D
    Push(c, c.eax);  // 00574106 push eax
    Push(c, c.ecx);  // 00574107 push ecx
    c.ecx = R32(c.ecx);  // 00574108 mov ecx, [ecx]
    c.eax = c.esp;  // 0057410A mov eax, esp
    W32(c.eax, c.ecx);  // 0057410C mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00574113);  // 0057410E call 0x0011E570
    c.esi = R32(c.esp + 0x10u);  // 00574113 mov esi, [esp+0x10]
    c.esp = c.esp + 0x8u;  // 00574117 add esp, 0x08
    c.eax = 0xE2A210CFu;  // 0057411A mov eax, 0xE2A210CF
    Push(c, c.eax);  // 0057411F push eax
    Push(c, c.ecx);  // 00574120 push ecx
    c.eax = c.esp;  // 00574121 mov eax, esp
    W32(c.eax, c.esi);  // 00574123 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0057412A);  // 00574125 call 0x0011E570
    c.edx = R32(0x921E54u);  // 0057412A mov edx, [0x00921E54]
    Push(c, 0x0u);  // 00574130 push 0x00
    W32(c.edx + 0x9F8u, 0x2u);  // 00574132 mov dword ptr [edx+0x9F8], 0x02
    CallAt(c, 0x0011E540, 0x00574141);  // 0057413C call 0x0011E540
    c.esp = c.esp + 0x8u;  // 00574141 add esp, 0x08
    c.eax = c.esp;  // 00574144 mov eax, esp
    Push(c, 0x5740F0u);  // 00574146 push 0x5740F0
    Push(c, 0x0u);  // 0057414B push 0x00
    Push(c, 0x0u);  // 0057414D push 0x00
    Push(c, 0x0u);  // 0057414F push 0x00
    Push(c, 0x0u);  // 00574151 push 0x00
    W32(c.eax, c.esi);  // 00574153 mov [eax], esi
    CallAt(c, 0x0011A910, 0x0057415A);  // 00574155 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0057415A add esp, 0x18
    c.esi = Pop(c);  // 0057415D pop esi
    return Ret(c);  // 0057415E ret
}

// BroLvl_libeator_TurretFire_Wait (0057C84D): calls the script interface's Scr_TurretFire (2 times), Scr_Wait (2 times), the script interface's Scr_RandomInt, the script interface's GScr_Delete (2 times)
void BroLvl_libeator_TurretFire_Wait(X86Context& c) {
    c.ecx = c.ecx;  // 0057C84D lea ecx, [ecx]
loc_0057C850:
    Push(c, 0x0u);  // 0057C850 push 0x00
    Push(c, c.ebp);  // 0057C852 push ebp
    CallAt(c, R32(0x922580u), 0x0057C859);  // 0057C853 call [0x00922580]
    Push(c, 0x0u);  // 0057C859 push 0x00
    Push(c, c.ebx);  // 0057C85B push ebx
    CallAt(c, R32(0x922580u), 0x0057C862);  // 0057C85C call [0x00922580]
    Push(c, 0x3E19999Au);  // 0057C862 push 0x3E19999A
    CallAt(c, 0x0011E4F0, 0x0057C86C);  // 0057C867 call 0x0011E4F0
    c.esp = c.esp + 0x14u;  // 0057C86C add esp, 0x14
    c.edi = c.edi + 1u;  // 0057C86F inc edi
    if (int32_t(c.edi) > int32_t(c.esi)) {  // 0057C872 jle 0x0057C890
        Push(c, 0x3F266666u);  // 0057C874 push 0x3F266666
        CallAt(c, 0x0011E4F0, 0x0057C87E);  // 0057C879 call 0x0011E4F0
        Push(c, 0x7u);  // 0057C87E push 0x07
        c.edi = 0u;  // 0057C880 xor edi, edi
        CallAt(c, R32(0x92222Cu), 0x0057C888);  // 0057C882 call [0x0092222C]
        c.esi = c.eax;  // 0057C888 mov esi, eax
        c.esp = c.esp + 0x8u;  // 0057C88A add esp, 0x08
        c.esi = c.esi + 0x5u;  // 0057C88D add esi, 0x05
    }
    W32(c.esp + 0x14u, R32(c.esp + 0x14u) - 1u);  // 0057C890 dec [esp+0x14]
    if (R32(c.esp + 0x14u) != 0) goto loc_0057C850;  // 0057C894 jnz 0x0057C850
    Push(c, c.ebx);  // 0057C896 push ebx
    CallAt(c, R32(0x922214u), 0x0057C89D);  // 0057C897 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0057C89D add esp, 0x04
    if (c.eax != 0) {  // 0057C8A2 jz 0x0057C8AE
        Push(c, c.ebx);  // 0057C8A4 push ebx
        CallAt(c, R32(0x922540u), 0x0057C8AB);  // 0057C8A5 call [0x00922540]
        c.esp = c.esp + 0x4u;  // 0057C8AB add esp, 0x04
    }
    Push(c, c.ebp);  // 0057C8AE push ebp
    CallAt(c, R32(0x922214u), 0x0057C8B5);  // 0057C8AF call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0057C8B5 add esp, 0x04
    if (c.eax != 0) {  // 0057C8BA jz 0x0057C8C6
        Push(c, c.ebp);  // 0057C8BC push ebp
        CallAt(c, R32(0x922540u), 0x0057C8C3);  // 0057C8BD call [0x00922540]
        c.esp = c.esp + 0x4u;  // 0057C8C3 add esp, 0x04
    }
    c.edi = Pop(c);  // 0057C8C6 pop edi
    c.esi = Pop(c);  // 0057C8C7 pop esi
    c.ebp = Pop(c);  // 0057C8C8 pop ebp
    c.ebx = Pop(c);  // 0057C8C9 pop ebx
    return Ret(c);  // 0057C8CA ret
}

// BroLvl_libeator_Wait_DynArray_Resize (00599290): calls Scr_Wait, DynArray_Resize, Scr_StartThread_ent_ent_ent_KASSPASS
void BroLvl_libeator_Wait_DynArray_Resize(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x8u;  // 00599290 sub esp, 0x08
    Push(c, c.esi);  // 00599293 push esi
    Push(c, 0x41200000u);  // 00599294 push 0x41200000
    CallAt(c, 0x0011E4F0, 0x0059929E);  // 00599299 call 0x0011E4F0
    c.esi = R32(0x921E54u);  // 0059929E mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC9Cu);  // 005992A4 mov eax, [esi+0xC9C]
    c.esi = c.esi + 0xC94u;  // 005992AA add esi, 0xC94
    c.esp = c.esp + 0x4u;  // 005992B0 add esp, 0x04
    ua = c.eax;
    W32(c.esp + 0x4u, 0x12u);  // 005992B5 mov dword ptr [esp+0x04], 0x12
    W32(c.esp + 0x8u, 0x3u);  // 005992BD mov dword ptr [esp+0x08], 0x03
    if (int32_t(ua) == 0) {  // 005992C5 jnbe 0x005992D2
        Push(c, 0x4u);  // 005992C7 push 0x04
        Push(c, 0x1u);  // 005992C9 push 0x01
        c.ecx = c.esi;  // 005992CB mov ecx, esi
        CallAt(c, 0x00015A90, 0x005992D2);  // 005992CD call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005992D2 mov esi, [esi]
    c.edx = R32(c.esi);  // 005992D4 mov edx, [esi]
    c.eax = c.esp + 0x4u;  // 005992D6 lea eax, [esp+0x04]
    Push(c, c.eax);  // 005992DA push eax
    c.ecx = c.esp + 0xCu;  // 005992DB lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005992DF push ecx
    Push(c, c.ecx);  // 005992E0 push ecx
    c.eax = c.esp;  // 005992E1 mov eax, esp
    Push(c, 0x597C00u);  // 005992E3 push 0x597C00
    Push(c, 0x0u);  // 005992E8 push 0x00
    Push(c, 0x0u);  // 005992EA push 0x00
    Push(c, 0x0u);  // 005992EC push 0x00
    Push(c, 0x0u);  // 005992EE push 0x00
    W32(c.eax, c.edx);  // 005992F0 mov [eax], edx
    CallAt(c, 0x0052CBD0, 0x005992F7);  // 005992F2 call 0x0052CBD0
    c.esp = c.esp + 0x20u;  // 005992F7 add esp, 0x20
    c.esi = Pop(c);  // 005992FA pop esi
    c.esp = c.esp + 0x8u;  // 005992FB add esp, 0x08
    return Ret(c);  // 005992FE ret
}

// BroLvl_libeator_PlayDialogArray_DynArray_Resize (00599580): calls BroLvl_liberator_PlayDialogArray, DynArray_Resize, Scr_StartThread_ent_ent_ent_KASSPASS
void BroLvl_libeator_PlayDialogArray_DynArray_Resize(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8u;  // 00599580 sub esp, 0x08
    c.edx = R32(0x921E68u);  // 00599583 mov edx, [0x00921E68]
    Push(c, c.esi);  // 00599589 push esi
    c.ecx = 0x3u;  // 0059958A mov ecx, 0x03
    Push(c, c.ecx);  // 0059958F push ecx
    c.esi = c.esp;  // 00599590 mov esi, esp
    c.eax = 0xAu;  // 00599592 mov eax, 0x0A
    Push(c, c.eax);  // 00599597 push eax
    Push(c, c.ecx);  // 00599598 push ecx
    Push(c, c.ecx);  // 00599599 push ecx
    c.eax = c.esp;  // 0059959A mov eax, esp
    W8(c.esi, uint8_t(0x1u));  // 0059959C mov byte ptr [esi], 0x01
    W32(c.eax, c.edx);  // 0059959F mov [eax], edx
    CallAt(c, 0x00593690, 0x005995A6);  // 005995A1 call 0x00593690
    c.esi = R32(0x921E54u);  // 005995A6 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC9Cu);  // 005995AC mov eax, [esi+0xC9C]
    c.esi = c.esi + 0xC94u;  // 005995B2 add esi, 0xC94
    c.esp = c.esp + 0x10u;  // 005995B8 add esp, 0x10
    ua = c.eax; ub = 0x2u;
    W32(c.esp + 0x4u, 0x5u);  // 005995BE mov dword ptr [esp+0x04], 0x05
    W32(c.esp + 0x8u, 0x6u);  // 005995C6 mov dword ptr [esp+0x08], 0x06
    if (ua <= ub) {  // 005995CE jnbe 0x005995DB
        Push(c, 0x6u);  // 005995D0 push 0x06
        Push(c, 0x3u);  // 005995D2 push 0x03
        c.ecx = c.esi;  // 005995D4 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005995DB);  // 005995D6 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005995DB mov esi, [esi]
    c.edx = R32(c.esi + 0x8u);  // 005995DD mov edx, [esi+0x08]
    c.eax = c.esp + 0x4u;  // 005995E0 lea eax, [esp+0x04]
    Push(c, c.eax);  // 005995E4 push eax
    c.ecx = c.esp + 0xCu;  // 005995E5 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005995E9 push ecx
    Push(c, c.ecx);  // 005995EA push ecx
    c.eax = c.esp;  // 005995EB mov eax, esp
    Push(c, 0x597C00u);  // 005995ED push 0x597C00
    Push(c, 0x0u);  // 005995F2 push 0x00
    Push(c, 0x0u);  // 005995F4 push 0x00
    c.esi = c.esi + 0x8u;  // 005995F6 add esi, 0x08
    Push(c, 0x0u);  // 005995F9 push 0x00
    Push(c, 0x0u);  // 005995FB push 0x00
    W32(c.eax, c.edx);  // 005995FD mov [eax], edx
    CallAt(c, 0x0052CBD0, 0x00599604);  // 005995FF call 0x0052CBD0
    c.esp = c.esp + 0x20u;  // 00599604 add esp, 0x20
    c.esi = Pop(c);  // 00599607 pop esi
    c.esp = c.esp + 0x8u;  // 00599608 add esp, 0x08
    return Ret(c);  // 0059960B ret
}

// BroLvl_libeator_DynArray_Resize_PlayDialogArray (005998E0): calls DynArray_Resize, BroLvl_liberator_PlayDialogArray (2 times)
void BroLvl_libeator_DynArray_Resize_PlayDialogArray(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 005998E0 push ebx
    c.ebx = R32(0x921E54u);  // 005998E1 mov ebx, [0x00921E54]
    c.eax = R32(c.ebx + 0xC9Cu);  // 005998E7 mov eax, [ebx+0xC9C]
    c.ebx = c.ebx + 0xC94u;  // 005998ED add ebx, 0xC94
    ua = c.eax; ub = 0x2u;
    Push(c, c.esi);  // 005998F6 push esi
    Push(c, c.edi);  // 005998F7 push edi
    c.esi = 0xAu;  // 005998F8 mov esi, 0x0A
    c.edi = 0x5u;  // 005998FD mov edi, 0x05
    if (ua <= ub) {  // 00599902 jnbe 0x0059990F
        Push(c, 0x6u);  // 00599904 push 0x06
        Push(c, 0x3u);  // 00599906 push 0x03
        c.ecx = c.ebx;  // 00599908 mov ecx, ebx
        CallAt(c, 0x00015A90, 0x0059990F);  // 0059990A call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 0059990F mov eax, [ebx]
    Push(c, c.ecx);  // 00599911 push ecx
    c.ecx = c.esp;  // 00599912 mov ecx, esp
    Push(c, c.esi);  // 00599914 push esi
    c.eax = c.eax + 0x8u;  // 00599915 add eax, 0x08
    c.eax = R32(c.eax);  // 00599918 mov eax, [eax]
    Push(c, c.edi);  // 0059991A push edi
    W8(c.ecx, uint8_t(0x1u));  // 0059991B mov byte ptr [ecx], 0x01
    Push(c, c.ecx);  // 0059991E push ecx
    c.ecx = c.esp;  // 0059991F mov ecx, esp
    W32(c.ecx, c.eax);  // 00599921 mov [ecx], eax
    CallAt(c, 0x00593690, 0x00599928);  // 00599923 call 0x00593690
    c.edx = R32(0x921E68u);  // 00599928 mov edx, [0x00921E68]
    c.esp = c.esp + 0xCu;  // 0059992E add esp, 0x0C
    c.esi = c.esp;  // 00599931 mov esi, esp
    c.eax = 0x11u;  // 00599933 mov eax, 0x11
    Push(c, c.eax);  // 00599938 push eax
    c.ecx = 0x4u;  // 00599939 mov ecx, 0x04
    Push(c, c.ecx);  // 0059993E push ecx
    Push(c, c.ecx);  // 0059993F push ecx
    c.eax = c.esp;  // 00599940 mov eax, esp
    W8(c.esi, uint8_t(0x1u));  // 00599942 mov byte ptr [esi], 0x01
    W32(c.eax, c.edx);  // 00599945 mov [eax], edx
    CallAt(c, 0x00593690, 0x0059994C);  // 00599947 call 0x00593690
    c.esp = c.esp + 0x10u;  // 0059994C add esp, 0x10
    c.edi = Pop(c);  // 0059994F pop edi
    c.esi = Pop(c);  // 00599950 pop esi
    c.ebx = Pop(c);  // 00599951 pop ebx
    return Ret(c);  // 00599952 ret
}

// BroLvl_libeator_Wait_RandomFloat (0059A54D): calls Scr_Wait, the script interface's Scr_RandomFloat, DynArray_Resize, BroLvl_liberator_PlayDialogArray
void BroLvl_libeator_Wait_RandomFloat(X86Context& c) {
    uint32_t ua = 0;
    double da = 0, db = 0;
    c.ecx = c.ecx;  // 0059A54D lea ecx, [ecx]
loc_0059A550:
    c.ecx = R32(0x921E54u);  // 0059A550 mov ecx, [0x00921E54]
    if (c.esi != R32(c.ecx + 0x98Cu)) goto loc_0059A57D;  // 0059A55C jnz 0x0059A57D
    c.edi = c.edi;  // 0059A55E mov edi, edi
loc_0059A560:
    Push(c, 0x3F000000u);  // 0059A560 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x0059A56A);  // 0059A565 call 0x0011E4F0
    c.edx = R32(0x921E54u);  // 0059A56A mov edx, [0x00921E54]
    c.eax = R32(c.edx + 0x98Cu);  // 0059A570 mov eax, [edx+0x98C]
    c.esp = c.esp + 0x4u;  // 0059A576 add esp, 0x04
    if (c.esi == c.eax) goto loc_0059A560;  // 0059A57B jz 0x0059A560
loc_0059A57D:
    Push(c, 0x3F800000u);  // 0059A57D push 0x3F800000
    CallAt(c, R32(0x922230u), 0x0059A588);  // 0059A582 call [0x00922230]
    x87_push(c, double(F(0x83EC18u)));  // 0059A588 fld [0x0083EC18]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 0059A58E fxch st1
    c.esp = c.esp + 0x4u;  // 0059A590 add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0059A593 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0059A595 fstp st0
    if (!(da >= db)) goto loc_0059A550;  // 0059A597 jb 0x0059A550
    c.esi = R32(0x921E54u);  // 0059A599 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC9Cu);  // 0059A59F mov eax, [esi+0xC9C]
    c.esi = c.esi + 0xC94u;  // 0059A5A5 add esi, 0xC94
    ua = c.eax;
    c.edi = 0x30u;  // 0059A5AD mov edi, 0x30
    c.ebx = 0x4u;  // 0059A5B2 mov ebx, 0x04
    if (int32_t(ua) == 0) {  // 0059A5B7 jnbe 0x0059A5C3
        Push(c, c.ebx);  // 0059A5B9 push ebx
        Push(c, 0x1u);  // 0059A5BA push 0x01
        c.ecx = c.esi;  // 0059A5BC mov ecx, esi
        CallAt(c, 0x00015A90, 0x0059A5C3);  // 0059A5BE call 0x00015A90
    }
    c.esi = R32(c.esi);  // 0059A5C3 mov esi, [esi]
    c.eax = R32(c.esi);  // 0059A5C5 mov eax, [esi]
    Push(c, c.ecx);  // 0059A5C7 push ecx
    c.ecx = c.esp;  // 0059A5C8 mov ecx, esp
    Push(c, c.edi);  // 0059A5CA push edi
    Push(c, c.ebx);  // 0059A5CB push ebx
    W8(c.ecx, uint8_t(0x1u));  // 0059A5CC mov byte ptr [ecx], 0x01
    Push(c, c.ecx);  // 0059A5CF push ecx
    c.ecx = c.esp;  // 0059A5D0 mov ecx, esp
    W32(c.ecx, c.eax);  // 0059A5D2 mov [ecx], eax
    CallAt(c, 0x00593690, 0x0059A5D9);  // 0059A5D4 call 0x00593690
    c.esp = c.esp + 0x10u;  // 0059A5D9 add esp, 0x10
    c.edi = Pop(c);  // 0059A5DC pop edi
    c.esi = Pop(c);  // 0059A5DD pop esi
    c.ebx = Pop(c);  // 0059A5DE pop ebx
    return Ret(c);  // 0059A5DF ret
}

// BroLvl_libeator_Thunk_24D940_SetupShipsAndTurrets_r_testshadow (005B0AC0): calls the script interface's Thunk_24D940, BroLvl_liberator_SetupShipsAndTurrets, BroLvl_liberator_SetupBomberModels, BroLvl_liberator_SetupBomberParts, the script interface's GameApi_SetFloat897958, BroLvl_liberator_Call922568Thread, BroLvl_liberator_BombbayWind, the script interface's GScr_SetCvar ("r_testshadow")
void BroLvl_libeator_Thunk_24D940_SetupShipsAndTurrets_r_testshadow(X86Context& c) {
    Push(c, 0x46u);  // 005B0AC0 push 0x46
    CallAt(c, R32(0x92244Cu), 0x005B0AC8);  // 005B0AC2 call [0x0092244C]
    CallAt(c, 0x0057D520, 0x005B0ACD);  // 005B0AC8 call 0x0057D520
    CallAt(c, 0x005AD710, 0x005B0AD2);  // 005B0ACD call 0x005AD710
    CallAt(c, 0x005A2970, 0x005B0AD7);  // 005B0AD2 call 0x005A2970
    Push(c, 0x3F666666u);  // 005B0AD7 push 0x3F666666
    CallAt(c, R32(0x922A18u), 0x005B0AE2);  // 005B0ADC call [0x00922A18]
    c.eax = R32(0x921E54u);  // 005B0AE2 mov eax, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 005B0AE7 add esp, 0x08
    if (c.eax != 0) {  // 005B0AEC jz 0x005B0AF3
        c.ecx = c.eax + 0x4u;  // 005B0AEE lea ecx, [eax+0x04]
        goto loc_005B0AF5;  // 005B0AF1 jmp 0x005B0AF5
    }
    c.ecx = 0u;  // 005B0AF3 xor ecx, ecx
loc_005B0AF5:
    Push(c, c.ecx);  // 005B0AF5 push ecx
    c.ecx = R32(c.ecx);  // 005B0AF6 mov ecx, [ecx]
    c.eax = c.esp;  // 005B0AF8 mov eax, esp
    W32(c.eax, c.ecx);  // 005B0AFA mov [eax], ecx
    CallAt(c, 0x00589CB0, 0x005B0B01);  // 005B0AFC call 0x00589CB0
    c.eax = R32(0x921E54u);  // 005B0B01 mov eax, [0x00921E54]
    c.esp = c.esp + 0x4u;  // 005B0B06 add esp, 0x04
    if (c.eax != 0) {  // 005B0B0B jz 0x005B0B12
        c.eax = c.eax + 0x4u;  // 005B0B0D add eax, 0x04
        goto loc_005B0B14;  // 005B0B10 jmp 0x005B0B14
    }
    c.eax = 0u;  // 005B0B12 xor eax, eax
loc_005B0B14:
    c.edx = R32(c.eax);  // 005B0B14 mov edx, [eax]
    Push(c, c.ecx);  // 005B0B16 push ecx
    c.ecx = c.esp;  // 005B0B17 mov ecx, esp
    W32(c.ecx, c.edx);  // 005B0B19 mov [ecx], edx
    CallAt(c, 0x0057F3D0, 0x005B0B20);  // 005B0B1B call 0x0057F3D0
    Push(c, 0x82E098u);  // 005B0B20 push 0x82E098
    Push(c, 0x83C0F8u);  // 005B0B25 push 0x83C0F8
    CallAt(c, R32(0x9222E4u), 0x005B0B30);  // 005B0B2A call [0x009222E4]
    c.esp = c.esp + 0xCu;  // 005B0B30 add esp, 0x0C
    return Ret(c);  // 005B0B33 ret
}

// Scr_WaitTillOutputEnt_LIBEATOR_5B4DA0 (005B4DA0): calls Scr_WaitTill, the script interface's GScr_EntHasNotifyListener; in an SEH frame, its script strings released (the same code as Scr_WaitTillOutputEnt_ORAN, 0x004B1590, of ORAN)
void Scr_WaitTillOutputEnt_LIBEATOR_5B4DA0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005B4DA0 push 0xFFFFFFFF
    Push(c, 0x34E008u);  // 005B4DA2 push 0x34E008
    c.eax = R32(c.fs_base);  // 005B4DA7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005B4DAD push eax
    W32(c.fs_base, c.esp);  // 005B4DAE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 005B4DB5 sub esp, 0x10
    Push(c, c.ebx);  // 005B4DB8 push ebx
    c.ebx = R32(c.esp + 0x2Cu);  // 005B4DB9 mov ebx, [esp+0x2C]
    c.eax = R32(c.ebx);  // 005B4DBD mov eax, [ebx]
    Push(c, c.esi);  // 005B4DBF push esi
    Push(c, c.edi);  // 005B4DC0 push edi
    W32(c.esp + 0xCu, 0x8055D4u);  // 005B4DC1 mov dword ptr [esp+0x0C], 0x8055D4
    W32(c.esp + 0x18u, c.eax);  // 005B4DC9 mov [esp+0x18], eax
    c.esi = R32(c.esp + 0x30u);  // 005B4DCD mov esi, [esp+0x30]
    c.edi = R32(c.esp + 0x2Cu);  // 005B4DD1 mov edi, [esp+0x2C]
    Push(c, c.esi);  // 005B4DD5 push esi
    Push(c, c.ecx);  // 005B4DD6 push ecx
    c.eax = c.esp;  // 005B4DD7 mov eax, esp
    W32(c.esp + 0x2Cu, 0x0u);  // 005B4DD9 mov dword ptr [esp+0x2C], 0x00
    W32(c.esp + 0x3Cu, c.esp);  // 005B4DE1 mov [esp+0x3C], esp
    W32(c.eax, c.edi);  // 005B4DE5 mov [eax], edi
    CallAt(c, 0x0011E570, 0x005B4DEC);  // 005B4DE7 call 0x0011E570
    c.ecx = c.esp + 0x14u;  // 005B4DEC lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 005B4DF0 push ecx
    Push(c, c.esi);  // 005B4DF1 push esi
    Push(c, c.edi);  // 005B4DF2 push edi
    CallAt(c, R32(0x9221B8u), 0x005B4DF9);  // 005B4DF3 call [0x009221B8]
    c.esp = c.esp + 0x14u;  // 005B4DF9 add esp, 0x14
    if ((c.eax & 0xFF) != 0) {  // 005B4DFE jz 0x005B4E06
        c.edx = R32(c.esp + 0x18u);  // 005B4E00 mov edx, [esp+0x18]
        W32(c.ebx, c.edx);  // 005B4E04 mov [ebx], edx
    }
    c.ecx = R32(c.esp + 0x1Cu);  // 005B4E06 mov ecx, [esp+0x1C]
    c.edi = Pop(c);  // 005B4E0A pop edi
    c.esi = Pop(c);  // 005B4E0B pop esi
    W32(c.fs_base, c.ecx);  // 005B4E0C mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005B4E13 pop ebx
    c.esp = c.esp + 0x1Cu;  // 005B4E14 add esp, 0x1C
    return Ret(c);  // 005B4E17 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(005673C0) { decomp::BroLvl_libeator_EndOn_GetAngles(ctx); }
DECOMP_FUNC(00567E50) { decomp::BroLvl_libeator_EndOn_HudSetTextByHash_MX_LIB02_BallTurret(ctx); }
DECOMP_FUNC(00568270) { decomp::BroLvl_libeator_Notify1D084530(ctx); }
DECOMP_FUNC(00568930) { decomp::BroLvl_libeator_Wait_QueueNotify(ctx); }
DECOMP_FUNC(0056A300) { decomp::BroLvl_libeator_Default_EF6522F9_Default_EEAD8089(ctx); }
DECOMP_FUNC(0056BCB0) { decomp::BroLvl_libeator_EndOn_GetTurretTarget(ctx); }
DECOMP_FUNC(0056FCB0) { decomp::BroLvl_libeator_WaitTill_ScrIface_Jump9E8(ctx); }
DECOMP_FUNC(00570330) { decomp::BroLvl_libeator_WaitTill_003768B8_IsDefined_LIBEATOR(ctx); }
DECOMP_FUNC(005703B0) { decomp::BroLvl_libeator_EndOn_ScrIface_Jump9E8_5703B0(ctx); }
DECOMP_FUNC(00573940) { decomp::BroLvl_libeator_EndOn_ScrIface_Jump9E8(ctx); }
DECOMP_FUNC(005740F0) { decomp::BroLvl_libeator_WaitTill_WaitFrames(ctx); }
DECOMP_FUNC(0057C84D) { decomp::BroLvl_libeator_TurretFire_Wait(ctx); }
DECOMP_FUNC(00599290) { decomp::BroLvl_libeator_Wait_DynArray_Resize(ctx); }
DECOMP_FUNC(00599580) { decomp::BroLvl_libeator_PlayDialogArray_DynArray_Resize(ctx); }
DECOMP_FUNC(005998E0) { decomp::BroLvl_libeator_DynArray_Resize_PlayDialogArray(ctx); }
DECOMP_FUNC(0059A54D) { decomp::BroLvl_libeator_Wait_RandomFloat(ctx); }
DECOMP_FUNC(005B0AC0) { decomp::BroLvl_libeator_Thunk_24D940_SetupShipsAndTurrets_r_testshadow(ctx); }
DECOMP_FUNC(005B4DA0) { decomp::Scr_WaitTillOutputEnt_LIBEATOR_5B4DA0(ctx); }
