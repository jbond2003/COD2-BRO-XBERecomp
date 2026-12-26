// script / GELA mission section, agent 2 round 43: gela level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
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

// BroLvl_gela_ObjectiveThread (005BCA20): calls Scr_WaitFrames, the script interface's Scr_Call2FE3B0ByName, the script interface's Scr_SetObjectiveState ("done"), the script interface's GScr_ObjectiveCurrent, the script interface's Objective_SetOrigin, the script interface's Objective_ToggleRing, the script interface's Objective_Delete (3 times), the script interface's Scr_SetObjectiveState ("active"), the script interface's Scr_Call2FE3B0ByName, the script interface's Scr_SetObjectiveState ("done"), the script interface's GScr_ObjectiveCurrent, the script interface's Scr_Call2FE3B0ByName, the script interface's GScr_ObjectiveCurrent, the script interface's Objective_Delete, the script interface's Objective_ToggleRing, the script interface's Scr_Call2FE3B0ByName, ScrIface_CallVa2B4 ("active"), the script interface's GScr_ObjectiveCurrent, the script interface's Objective_ToggleRing, the script interface's Scr_SetObjectiveState ("done"), the script interface's GScr_ObjectiveCurrent, the script interface's Scr_SetObjectiveState ("active"), the script interface's Scr_Call2FE3B0ByName, the script interface's GScr_ObjectiveCurrent, the script interface's Objective_SetOrigin, the script interface's Objective_ToggleRing, the script interface's Scr_SetObjectiveState ("done"), the script interface's GScr_ObjectiveCurrent, the script interface's Objective_SetOrigin, the script interface's Objective_ToggleRing, the script interface's Scr_Call2FE3B0ByName, the script interface's GScr_ObjectiveCurrent, the script interface's Objective_SetOrigin, ScrIface_CallVa2B4 ("active"), the script interface's GScr_ObjectiveCurrent, the script interface's Objective_ToggleRing, the script interface's Scr_SetObjectiveState ("done"), the script interface's Scr_SetObjectiveState ("active"), the script interface's Scr_Call2FE3B0ByName, the script interface's Objective_SetOrigin, the script interface's GScr_ObjectiveCurrent, the script interface's Objective_ToggleRing, the script interface's Scr_SetObjectiveState ("done"), the script interface's Scr_Call2FE3B0ByName, the script interface's GScr_ObjectiveCurrent, the script interface's Objective_Delete, the script interface's Objective_SetOrigin, the script interface's Objective_ToggleRing, Scr_WaitTill, the script interface's Objective_SetOrigin, the script interface's Objective_ToggleRing, Scr_WaitTill, the script interface's Objective_SetOrigin, the script interface's Objective_ToggleRing, ScrIface_CallVa2B4 ("active"), the script interface's GScr_ObjectiveCurrent, the script interface's Objective_ToggleRing, the script interface's Scr_SetObjectiveState ("done"), the script interface's GScr_ObjectiveCurrent, the script interface's Objective_ToggleRing, the script interface's Scr_Call2FE3B0ByName, the script interface's Objective_SetOrigin, the script interface's GScr_ObjectiveCurrent, the script interface's Objective_Delete, the script interface's Objective_ToggleRing; in an SEH frame, its script strings released
void BroLvl_gela_ObjectiveThread(X86Context& c) {
    c.eax = R32(c.fs_base);  // 005BCA20 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 005BCA26 push 0xFFFFFFFF
    Push(c, 0x34EE43u);  // 005BCA28 push 0x34EE43
    Push(c, c.eax);  // 005BCA2D push eax
    W32(c.fs_base, c.esp);  // 005BCA2E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xD4u;  // 005BCA35 sub esp, 0xD4
    Push(c, 0x0u);  // 005BCA3B push 0x00
    CallAt(c, 0x0011E540, 0x005BCA42);  // 005BCA3D call 0x0011E540
    c.eax = R32(c.esp + 0xECu);  // 005BCA42 mov eax, [esp+0xEC]
    c.esp = c.esp + 0x4u;  // 005BCA49 add esp, 0x04
    c.eax = c.eax - 1u;  // 005BCA4C dec eax
    if (c.eax > 0x10u) goto loc_005BD418;  // 005BCA50 jnbe 0x005BD418
    switch (R32(c.eax * 4 + 0x5BD430u)) {  // 005BCA56 jmp [eax*4+0x5BD430]
    case 0x5BCA5Du: goto loc_005BCA5D;
    case 0x5BCB33u: goto loc_005BCB33;
    case 0x5BCBB8u: goto loc_005BCBB8;
    case 0x5BCC3Cu: goto loc_005BCC3C;
    case 0x5BCC80u: goto loc_005BCC80;
    case 0x5BCD42u: goto loc_005BCD42;
    case 0x5BCDBEu: goto loc_005BCDBE;
    case 0x5BCE7Au: goto loc_005BCE7A;
    case 0x5BCF16u: goto loc_005BCF16;
    case 0x5BCF6Eu: goto loc_005BCF6E;
    case 0x5BD01Au: goto loc_005BD01A;
    case 0x5BD049u: goto loc_005BD049;
    case 0x5BD0F8u: goto loc_005BD0F8;
    case 0x5BD127u: goto loc_005BD127;
    case 0x5BD295u: goto loc_005BD295;
    case 0x5BD341u: goto loc_005BD341;
    case 0x5BD3A6u: goto loc_005BD3A6;
    default: return Jump(c, R32(c.eax * 4 + 0x5BD430u));
    }
loc_005BCA5D:
    c.eax = R32(0x922EC0u);  // 005BCA5D mov eax, [0x00922EC0]
    Push(c, c.eax);  // 005BCA62 push eax
    Push(c, 0x11795201u);  // 005BCA63 push 0x11795201
    Push(c, 0x2u);  // 005BCA68 push 0x02
    CallAt(c, R32(0x9222C4u), 0x005BCA70);  // 005BCA6A call [0x009222C4]
    c.esp = c.esp + 0xCu;  // 005BCA70 add esp, 0x0C
    Push(c, 0x83AE34u);  // 005BCA73 push 0x83AE34
    c.ecx = c.esp + 0x40u;  // 005BCA78 lea ecx, [esp+0x40]
    CallAt(c, 0x0011EB50, 0x005BCA81);  // 005BCA7C call 0x0011EB50
    c.ecx = c.esp + 0x3Cu;  // 005BCA81 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 005BCA85 push ecx
    Push(c, 0x2u);  // 005BCA86 push 0x02
    W32(c.esp + 0xE4u, 0x0u);  // 005BCA88 mov dword ptr [esp+0xE4], 0x00
    CallAt(c, R32(0x9222BCu), 0x005BCA99);  // 005BCA93 call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 005BCA99 add esp, 0x08
    c.ecx = c.esp + 0x3Cu;  // 005BCA9C lea ecx, [esp+0x3C]
    W32(c.esp + 0xDCu, 0xFFFFFFFFu);  // 005BCAA0 mov dword ptr [esp+0xDC], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005BCAB0);  // 005BCAAB call 0x0011D640
    Push(c, 0x1u);  // 005BCAB0 push 0x01
    CallAt(c, R32(0x9222D0u), 0x005BCAB8);  // 005BCAB2 call [0x009222D0]
    LoadSS(c, 0, R32(0x808C84u));  // 005BCAB8 movss xmm0, dword ptr [0x00808C84]
    W32(c.esp + 0x90u, c.xmm[0].u[0]);  // 005BCAC0 movss [esp+0x90], xmm0
    LoadSS(c, 0, R32(0x808C80u));  // 005BCAC9 movss xmm0, dword ptr [0x00808C80]
    c.edx = c.esp + 0x90u;  // 005BCAD1 lea edx, [esp+0x90]
    Push(c, c.edx);  // 005BCAD8 push edx
    W32(c.esp + 0x98u, c.xmm[0].u[0]);  // 005BCAD9 movss [esp+0x98], xmm0
    LoadSS(c, 0, R32(0x7FF588u));  // 005BCAE2 movss xmm0, dword ptr [0x007FF588]
    Push(c, 0x1u);  // 005BCAEA push 0x01
    W32(c.esp + 0xA0u, c.xmm[0].u[0]);  // 005BCAEC movss [esp+0xA0], xmm0
    CallAt(c, R32(0x9222CCu), 0x005BCAFB);  // 005BCAF5 call [0x009222CC]
    Push(c, 0x1u);  // 005BCAFB push 0x01
    CallAt(c, R32(0x9222D4u), 0x005BCB03);  // 005BCAFD call [0x009222D4]
    Push(c, 0x3u);  // 005BCB03 push 0x03
    CallAt(c, R32(0x9222B8u), 0x005BCB0B);  // 005BCB05 call [0x009222B8]
    Push(c, 0x4u);  // 005BCB0B push 0x04
    CallAt(c, R32(0x9222B8u), 0x005BCB13);  // 005BCB0D call [0x009222B8]
    Push(c, 0x5u);  // 005BCB13 push 0x05
    CallAt(c, R32(0x9222B8u), 0x005BCB1B);  // 005BCB15 call [0x009222B8]
    c.esp = c.esp + 0x1Cu;  // 005BCB1B add esp, 0x1C
    c.ecx = R32(c.esp + 0xD4u);  // 005BCB1E mov ecx, [esp+0xD4]
    W32(c.fs_base, c.ecx);  // 005BCB25 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0xE0u;  // 005BCB2C add esp, 0xE0
    return Ret(c);  // 005BCB32 ret
loc_005BCB33:
    Push(c, 0x83AECCu);  // 005BCB33 push 0x83AECC
    c.ecx = c.esp + 0x34u;  // 005BCB38 lea ecx, [esp+0x34]
    CallAt(c, 0x0011EB50, 0x005BCB41);  // 005BCB3C call 0x0011EB50
    c.eax = c.esp + 0x30u;  // 005BCB41 lea eax, [esp+0x30]
    Push(c, c.eax);  // 005BCB45 push eax
    Push(c, 0x2u);  // 005BCB46 push 0x02
    W32(c.esp + 0xE4u, 0x1u);  // 005BCB48 mov dword ptr [esp+0xE4], 0x01
    CallAt(c, R32(0x9222BCu), 0x005BCB59);  // 005BCB53 call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 005BCB59 add esp, 0x08
    c.ecx = c.esp + 0x30u;  // 005BCB5C lea ecx, [esp+0x30]
    W32(c.esp + 0xDCu, 0xFFFFFFFFu);  // 005BCB60 mov dword ptr [esp+0xDC], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005BCB70);  // 005BCB6B call 0x0011D640
    c.ecx = R32(0x922EC0u);  // 005BCB70 mov ecx, [0x00922EC0]
    Push(c, c.ecx);  // 005BCB76 push ecx
    Push(c, 0xFF49FCFDu);  // 005BCB77 push 0xFF49FCFD
    Push(c, 0x2u);  // 005BCB7C push 0x02
    CallAt(c, R32(0x9222C4u), 0x005BCB84);  // 005BCB7E call [0x009222C4]
    LoadSS(c, 0, R32(0x808C7Cu));  // 005BCB84 movss xmm0, dword ptr [0x00808C7C]
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 005BCB8C movss [esp+0x68], xmm0
    LoadSS(c, 0, R32(0x808C78u));  // 005BCB92 movss xmm0, dword ptr [0x00808C78]
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 005BCB9A movss [esp+0x6C], xmm0
    LoadSS(c, 0, R32(0x808C74u));  // 005BCBA0 movss xmm0, dword ptr [0x00808C74]
    c.edx = c.esp + 0x68u;  // 005BCBA8 lea edx, [esp+0x68]
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 005BCBAC movss [esp+0x70], xmm0
    Push(c, c.edx);  // 005BCBB2 push edx
    goto loc_005BD0C8;  // 005BCBB3 jmp 0x005BD0C8
loc_005BCBB8:
    Push(c, 0x83AE34u);  // 005BCBB8 push 0x83AE34
    c.ecx = c.esp + 0x2Cu;  // 005BCBBD lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x005BCBC6);  // 005BCBC1 call 0x0011EB50
    c.eax = c.esp + 0x28u;  // 005BCBC6 lea eax, [esp+0x28]
    Push(c, c.eax);  // 005BCBCA push eax
    Push(c, 0x2u);  // 005BCBCB push 0x02
    W32(c.esp + 0xE4u, 0x2u);  // 005BCBCD mov dword ptr [esp+0xE4], 0x02
    CallAt(c, R32(0x9222BCu), 0x005BCBDE);  // 005BCBD8 call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 005BCBDE add esp, 0x08
    c.ecx = c.esp + 0x28u;  // 005BCBE1 lea ecx, [esp+0x28]
    W32(c.esp + 0xDCu, 0xFFFFFFFFu);  // 005BCBE5 mov dword ptr [esp+0xDC], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005BCBF5);  // 005BCBF0 call 0x0011D640
    Push(c, 0x1u);  // 005BCBF5 push 0x01
    CallAt(c, R32(0x9222D0u), 0x005BCBFD);  // 005BCBF7 call [0x009222D0]
    LoadSS(c, 0, R32(0x808C70u));  // 005BCBFD movss xmm0, dword ptr [0x00808C70]
    W32(c.esp + 0xC0u, c.xmm[0].u[0]);  // 005BCC05 movss [esp+0xC0], xmm0
    LoadSS(c, 0, R32(0x808C6Cu));  // 005BCC0E movss xmm0, dword ptr [0x00808C6C]
    W32(c.esp + 0xC4u, c.xmm[0].u[0]);  // 005BCC16 movss [esp+0xC4], xmm0
    LoadSS(c, 0, R32(0x808C68u));  // 005BCC1F movss xmm0, dword ptr [0x00808C68]
    W32(c.esp + 0xC8u, c.xmm[0].u[0]);  // 005BCC27 movss [esp+0xC8], xmm0
    c.ecx = c.esp + 0xC0u;  // 005BCC30 lea ecx, [esp+0xC0]
    goto loc_005BCEED;  // 005BCC37 jmp 0x005BCEED
loc_005BCC3C:
    c.edx = R32(0x922EC0u);  // 005BCC3C mov edx, [0x00922EC0]
    Push(c, c.edx);  // 005BCC42 push edx
    Push(c, 0x93F347F8u);  // 005BCC43 push 0x93F347F8
    Push(c, 0x1u);  // 005BCC48 push 0x01
    CallAt(c, R32(0x9222C4u), 0x005BCC50);  // 005BCC4A call [0x009222C4]
    Push(c, 0x1u);  // 005BCC50 push 0x01
    CallAt(c, R32(0x9222D0u), 0x005BCC58);  // 005BCC52 call [0x009222D0]
    Push(c, 0x2u);  // 005BCC58 push 0x02
    CallAt(c, R32(0x9222B8u), 0x005BCC60);  // 005BCC5A call [0x009222B8]
    Push(c, 0x1u);  // 005BCC60 push 0x01
    CallAt(c, R32(0x9222D4u), 0x005BCC68);  // 005BCC62 call [0x009222D4]
    c.esp = c.esp + 0x18u;  // 005BCC68 add esp, 0x18
    c.ecx = R32(c.esp + 0xD4u);  // 005BCC6B mov ecx, [esp+0xD4]
    W32(c.fs_base, c.ecx);  // 005BCC72 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0xE0u;  // 005BCC79 add esp, 0xE0
    return Ret(c);  // 005BCC7F ret
loc_005BCC80:
    c.eax = R32(0x922EC0u);  // 005BCC80 mov eax, [0x00922EC0]
    Push(c, c.eax);  // 005BCC85 push eax
    Push(c, 0xAEEB4A9Bu);  // 005BCC86 push 0xAEEB4A9B
    Push(c, 0x1u);  // 005BCC8B push 0x01
    CallAt(c, R32(0x9222C4u), 0x005BCC93);  // 005BCC8D call [0x009222C4]
    c.esp = c.esp + 0xCu;  // 005BCC93 add esp, 0x0C
    Push(c, 0x83AECCu);  // 005BCC96 push 0x83AECC
    c.ecx = c.esp + 0x1Cu;  // 005BCC9B lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x005BCCA4);  // 005BCC9F call 0x0011EB50
    LoadSS(c, 0, R32(0x808C64u));  // 005BCCA4 movss xmm0, dword ptr [0x00808C64]
    c.esp = c.esp - 0xCu;  // 005BCCAC sub esp, 0x0C
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 005BCCAF movss [esp+0x0C], xmm0
    LoadSS(c, 0, R32(0x808C60u));  // 005BCCB5 movss xmm0, dword ptr [0x00808C60]
    c.edx = R32(c.esp + 0xCu);  // 005BCCBD mov edx, [esp+0x0C]
    c.ecx = c.esp;  // 005BCCC1 mov ecx, esp
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 005BCCC3 movss [esp+0x10], xmm0
    c.eax = R32(c.esp + 0x10u);  // 005BCCC9 mov eax, [esp+0x10]
    LoadSS(c, 0, R32(0x808C5Cu));  // 005BCCCD movss xmm0, dword ptr [0x00808C5C]
    W32(c.ecx, c.edx);  // 005BCCD5 mov [ecx], edx
    W32(c.ecx + 0x4u, c.eax);  // 005BCCD7 mov [ecx+0x04], eax
    Push(c, 0xC9A1EBFBu);  // 005BCCDA push 0xC9A1EBFB
    c.eax = c.esp + 0x28u;  // 005BCCDF lea eax, [esp+0x28]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 005BCCE3 movss [esp+0x18], xmm0
    c.edx = R32(c.esp + 0x18u);  // 005BCCE9 mov edx, [esp+0x18]
    Push(c, c.eax);  // 005BCCED push eax
    Push(c, 0x2u);  // 005BCCEE push 0x02
    W32(c.esp + 0xF4u, 0x3u);  // 005BCCF0 mov dword ptr [esp+0xF4], 0x03
    W32(c.ecx + 0x8u, c.edx);  // 005BCCFB mov [ecx+0x08], edx
    CallAt(c, 0x0011A730, 0x005BCD03);  // 005BCCFE call 0x0011A730
    c.esp = c.esp + 0x18u;  // 005BCD03 add esp, 0x18
    c.ecx = c.esp + 0x18u;  // 005BCD06 lea ecx, [esp+0x18]
    W32(c.esp + 0xDCu, 0xFFFFFFFFu);  // 005BCD0A mov dword ptr [esp+0xDC], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005BCD1A);  // 005BCD15 call 0x0011D640
    Push(c, 0x2u);  // 005BCD1A push 0x02
    CallAt(c, R32(0x9222D0u), 0x005BCD22);  // 005BCD1C call [0x009222D0]
    Push(c, 0x2u);  // 005BCD22 push 0x02
    CallAt(c, R32(0x9222D4u), 0x005BCD2A);  // 005BCD24 call [0x009222D4]
    c.esp = c.esp + 0x8u;  // 005BCD2A add esp, 0x08
    c.ecx = R32(c.esp + 0xD4u);  // 005BCD2D mov ecx, [esp+0xD4]
    W32(c.fs_base, c.ecx);  // 005BCD34 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0xE0u;  // 005BCD3B add esp, 0xE0
    return Ret(c);  // 005BCD41 ret
loc_005BCD42:
    Push(c, 0x83AE34u);  // 005BCD42 push 0x83AE34
    c.ecx = c.esp + 0x3Cu;  // 005BCD47 lea ecx, [esp+0x3C]
    CallAt(c, 0x0011EB50, 0x005BCD50);  // 005BCD4B call 0x0011EB50
    c.ecx = c.esp + 0x38u;  // 005BCD50 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 005BCD54 push ecx
    Push(c, 0x2u);  // 005BCD55 push 0x02
    W32(c.esp + 0xE4u, 0x4u);  // 005BCD57 mov dword ptr [esp+0xE4], 0x04
    CallAt(c, R32(0x9222BCu), 0x005BCD68);  // 005BCD62 call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 005BCD68 add esp, 0x08
    c.ecx = c.esp + 0x38u;  // 005BCD6B lea ecx, [esp+0x38]
    W32(c.esp + 0xDCu, 0xFFFFFFFFu);  // 005BCD6F mov dword ptr [esp+0xDC], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005BCD7F);  // 005BCD7A call 0x0011D640
    Push(c, 0x1u);  // 005BCD7F push 0x01
    CallAt(c, R32(0x9222D0u), 0x005BCD87);  // 005BCD81 call [0x009222D0]
    LoadSS(c, 0, R32(0x7FA97Cu));  // 005BCD87 movss xmm0, dword ptr [0x007FA97C]
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 005BCD8F movss [esp+0x78], xmm0
    LoadSS(c, 0, R32(0x808C58u));  // 005BCD95 movss xmm0, dword ptr [0x00808C58]
    W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 005BCD9D movss [esp+0x7C], xmm0
    LoadSS(c, 0, R32(0x808C54u));  // 005BCDA3 movss xmm0, dword ptr [0x00808C54]
    c.edx = c.esp + 0x78u;  // 005BCDAB lea edx, [esp+0x78]
    W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 005BCDAF movss [esp+0x80], xmm0
    Push(c, c.edx);  // 005BCDB8 push edx
    goto loc_005BCEEE;  // 005BCDB9 jmp 0x005BCEEE
loc_005BCDBE:
    Push(c, 0x83AECCu);  // 005BCDBE push 0x83AECC
    c.ecx = c.esp + 0x24u;  // 005BCDC3 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x005BCDCC);  // 005BCDC7 call 0x0011EB50
    c.eax = c.esp + 0x20u;  // 005BCDCC lea eax, [esp+0x20]
    Push(c, c.eax);  // 005BCDD0 push eax
    Push(c, 0x2u);  // 005BCDD1 push 0x02
    W32(c.esp + 0xE4u, 0x5u);  // 005BCDD3 mov dword ptr [esp+0xE4], 0x05
    CallAt(c, R32(0x9222BCu), 0x005BCDE4);  // 005BCDDE call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 005BCDE4 add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 005BCDE7 lea ecx, [esp+0x20]
    W32(c.esp + 0xDCu, 0xFFFFFFFFu);  // 005BCDEB mov dword ptr [esp+0xDC], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005BCDFB);  // 005BCDF6 call 0x0011D640
    c.ecx = R32(0x922EC0u);  // 005BCDFB mov ecx, [0x00922EC0]
    Push(c, c.ecx);  // 005BCE01 push ecx
    Push(c, 0x47286E92u);  // 005BCE02 push 0x47286E92
    Push(c, 0x2u);  // 005BCE07 push 0x02
    CallAt(c, R32(0x9222C4u), 0x005BCE0F);  // 005BCE09 call [0x009222C4]
    Push(c, 0x2u);  // 005BCE0F push 0x02
    CallAt(c, R32(0x9222D0u), 0x005BCE17);  // 005BCE11 call [0x009222D0]
    LoadSS(c, 0, R32(0x808C50u));  // 005BCE17 movss xmm0, dword ptr [0x00808C50]
    W32(c.esp + 0xB4u, c.xmm[0].u[0]);  // 005BCE1F movss [esp+0xB4], xmm0
    LoadSS(c, 0, R32(0x808C4Cu));  // 005BCE28 movss xmm0, dword ptr [0x00808C4C]
    c.edx = c.esp + 0xB4u;  // 005BCE30 lea edx, [esp+0xB4]
    Push(c, c.edx);  // 005BCE37 push edx
    W32(c.esp + 0xBCu, c.xmm[0].u[0]);  // 005BCE38 movss [esp+0xBC], xmm0
    LoadSS(c, 0, R32(0x808C48u));  // 005BCE41 movss xmm0, dword ptr [0x00808C48]
    Push(c, 0x2u);  // 005BCE49 push 0x02
    W32(c.esp + 0xC4u, c.xmm[0].u[0]);  // 005BCE4B movss [esp+0xC4], xmm0
    CallAt(c, R32(0x9222CCu), 0x005BCE5A);  // 005BCE54 call [0x009222CC]
    Push(c, 0x2u);  // 005BCE5A push 0x02
    CallAt(c, R32(0x9222D4u), 0x005BCE62);  // 005BCE5C call [0x009222D4]
    c.esp = c.esp + 0x1Cu;  // 005BCE62 add esp, 0x1C
    c.ecx = R32(c.esp + 0xD4u);  // 005BCE65 mov ecx, [esp+0xD4]
    W32(c.fs_base, c.ecx);  // 005BCE6C mov fs:[0x00000000], ecx
    c.esp = c.esp + 0xE0u;  // 005BCE73 add esp, 0xE0
    return Ret(c);  // 005BCE79 ret
loc_005BCE7A:
    Push(c, 0x83AE34u);  // 005BCE7A push 0x83AE34
    c.ecx = c.esp + 0x10u;  // 005BCE7F lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005BCE88);  // 005BCE83 call 0x0011EB50
    c.eax = c.esp + 0xCu;  // 005BCE88 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 005BCE8C push eax
    Push(c, 0x2u);  // 005BCE8D push 0x02
    W32(c.esp + 0xE4u, 0x6u);  // 005BCE8F mov dword ptr [esp+0xE4], 0x06
    CallAt(c, R32(0x9222BCu), 0x005BCEA0);  // 005BCE9A call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 005BCEA0 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 005BCEA3 lea ecx, [esp+0x0C]
    W32(c.esp + 0xDCu, 0xFFFFFFFFu);  // 005BCEA7 mov dword ptr [esp+0xDC], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005BCEB7);  // 005BCEB2 call 0x0011D640
    Push(c, 0x1u);  // 005BCEB7 push 0x01
    CallAt(c, R32(0x9222D0u), 0x005BCEBF);  // 005BCEB9 call [0x009222D0]
    LoadSS(c, 0, R32(0x808C44u));  // 005BCEBF movss xmm0, dword ptr [0x00808C44]
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 005BCEC7 movss [esp+0x48], xmm0
    LoadSS(c, 0, R32(0x7F767Cu));  // 005BCECD movss xmm0, dword ptr [0x007F767C]
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 005BCED5 movss [esp+0x4C], xmm0
    LoadSS(c, 0, R32(0x808C40u));  // 005BCEDB movss xmm0, dword ptr [0x00808C40]
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 005BCEE3 movss [esp+0x50], xmm0
    c.ecx = c.esp + 0x48u;  // 005BCEE9 lea ecx, [esp+0x48]
loc_005BCEED:
    Push(c, c.ecx);  // 005BCEED push ecx
loc_005BCEEE:
    Push(c, 0x1u);  // 005BCEEE push 0x01
    CallAt(c, R32(0x9222CCu), 0x005BCEF6);  // 005BCEF0 call [0x009222CC]
    Push(c, 0x1u);  // 005BCEF6 push 0x01
    CallAt(c, R32(0x9222D4u), 0x005BCEFE);  // 005BCEF8 call [0x009222D4]
    c.esp = c.esp + 0x10u;  // 005BCEFE add esp, 0x10
    c.ecx = R32(c.esp + 0xD4u);  // 005BCF01 mov ecx, [esp+0xD4]
    W32(c.fs_base, c.ecx);  // 005BCF08 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0xE0u;  // 005BCF0F add esp, 0xE0
    return Ret(c);  // 005BCF15 ret
loc_005BCF16:
    c.edx = R32(0x922EC0u);  // 005BCF16 mov edx, [0x00922EC0]
    Push(c, c.edx);  // 005BCF1C push edx
    Push(c, 0xD37FC987u);  // 005BCF1D push 0xD37FC987
    Push(c, 0x1u);  // 005BCF22 push 0x01
    CallAt(c, R32(0x9222C4u), 0x005BCF2A);  // 005BCF24 call [0x009222C4]
    Push(c, 0x1u);  // 005BCF2A push 0x01
    CallAt(c, R32(0x9222D0u), 0x005BCF32);  // 005BCF2C call [0x009222D0]
    LoadSS(c, 0, R32(0x808C3Cu));  // 005BCF32 movss xmm0, dword ptr [0x00808C3C]
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 005BCF3A movss [esp+0x60], xmm0
    LoadSS(c, 0, R32(0x808C38u));  // 005BCF40 movss xmm0, dword ptr [0x00808C38]
    c.eax = c.esp + 0x60u;  // 005BCF48 lea eax, [esp+0x60]
    Push(c, c.eax);  // 005BCF4C push eax
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 005BCF4D movss [esp+0x68], xmm0
    LoadSS(c, 0, R32(0x83F1F4u));  // 005BCF53 movss xmm0, dword ptr [0x0083F1F4]
    Push(c, 0x1u);  // 005BCF5B push 0x01
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 005BCF5D movss [esp+0x70], xmm0
    CallAt(c, R32(0x9222CCu), 0x005BCF69);  // 005BCF63 call [0x009222CC]
    goto loc_005BD405;  // 005BCF69 jmp 0x005BD405
loc_005BCF6E:
    Push(c, 0x83AECCu);  // 005BCF6E push 0x83AECC
    c.ecx = c.esp + 0x14u;  // 005BCF73 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005BCF7C);  // 005BCF77 call 0x0011EB50
    LoadSS(c, 0, R32(0x808C34u));  // 005BCF7C movss xmm0, dword ptr [0x00808C34]
    c.esp = c.esp - 0xCu;  // 005BCF84 sub esp, 0x0C
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 005BCF87 movss [esp+0x0C], xmm0
    LoadSS(c, 0, R32(0x808C30u));  // 005BCF8D movss xmm0, dword ptr [0x00808C30]
    c.edx = R32(c.esp + 0xCu);  // 005BCF95 mov edx, [esp+0x0C]
    c.ecx = c.esp;  // 005BCF99 mov ecx, esp
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 005BCF9B movss [esp+0x10], xmm0
    c.eax = R32(c.esp + 0x10u);  // 005BCFA1 mov eax, [esp+0x10]
    LoadSS(c, 0, R32(0x7FCB88u));  // 005BCFA5 movss xmm0, dword ptr [0x007FCB88]
    W32(c.ecx, c.edx);  // 005BCFAD mov [ecx], edx
    W32(c.ecx + 0x4u, c.eax);  // 005BCFAF mov [ecx+0x04], eax
    Push(c, 0x32216E0Au);  // 005BCFB2 push 0x32216E0A
    c.eax = c.esp + 0x20u;  // 005BCFB7 lea eax, [esp+0x20]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 005BCFBB movss [esp+0x18], xmm0
    c.edx = R32(c.esp + 0x18u);  // 005BCFC1 mov edx, [esp+0x18]
    Push(c, c.eax);  // 005BCFC5 push eax
    Push(c, 0x2u);  // 005BCFC6 push 0x02
    W32(c.esp + 0xF4u, 0x7u);  // 005BCFC8 mov dword ptr [esp+0xF4], 0x07
    W32(c.ecx + 0x8u, c.edx);  // 005BCFD3 mov [ecx+0x08], edx
    CallAt(c, 0x0011A730, 0x005BCFDB);  // 005BCFD6 call 0x0011A730
    c.esp = c.esp + 0x18u;  // 005BCFDB add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 005BCFDE lea ecx, [esp+0x10]
    W32(c.esp + 0xDCu, 0xFFFFFFFFu);  // 005BCFE2 mov dword ptr [esp+0xDC], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005BCFF2);  // 005BCFED call 0x0011D640
    Push(c, 0x2u);  // 005BCFF2 push 0x02
    CallAt(c, R32(0x9222D0u), 0x005BCFFA);  // 005BCFF4 call [0x009222D0]
    Push(c, 0x2u);  // 005BCFFA push 0x02
    CallAt(c, R32(0x9222D4u), 0x005BD002);  // 005BCFFC call [0x009222D4]
    c.esp = c.esp + 0x8u;  // 005BD002 add esp, 0x08
    c.ecx = R32(c.esp + 0xD4u);  // 005BD005 mov ecx, [esp+0xD4]
    W32(c.fs_base, c.ecx);  // 005BD00C mov fs:[0x00000000], ecx
    c.esp = c.esp + 0xE0u;  // 005BD013 add esp, 0xE0
    return Ret(c);  // 005BD019 ret
loc_005BD01A:
    Push(c, 0x83AE34u);  // 005BD01A push 0x83AE34
    c.ecx = c.esp + 0x18u;  // 005BD01F lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005BD028);  // 005BD023 call 0x0011EB50
    c.ecx = c.esp + 0x14u;  // 005BD028 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 005BD02C push ecx
    Push(c, 0x2u);  // 005BD02D push 0x02
    W32(c.esp + 0xE4u, 0x8u);  // 005BD02F mov dword ptr [esp+0xE4], 0x08
    CallAt(c, R32(0x9222BCu), 0x005BD040);  // 005BD03A call [0x009222BC]
    c.ecx = c.esp + 0x1Cu;  // 005BD040 lea ecx, [esp+0x1C]
    goto loc_005BD36B;  // 005BD044 jmp 0x005BD36B
loc_005BD049:
    Push(c, 0x83AECCu);  // 005BD049 push 0x83AECC
    c.ecx = c.esp + 0x20u;  // 005BD04E lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x005BD057);  // 005BD052 call 0x0011EB50
    c.edx = c.esp + 0x1Cu;  // 005BD057 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005BD05B push edx
    Push(c, 0x2u);  // 005BD05C push 0x02
    W32(c.esp + 0xE4u, 0x9u);  // 005BD05E mov dword ptr [esp+0xE4], 0x09
    CallAt(c, R32(0x9222BCu), 0x005BD06F);  // 005BD069 call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 005BD06F add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 005BD072 lea ecx, [esp+0x1C]
    W32(c.esp + 0xDCu, 0xFFFFFFFFu);  // 005BD076 mov dword ptr [esp+0xDC], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005BD086);  // 005BD081 call 0x0011D640
    c.eax = R32(0x922EC0u);  // 005BD086 mov eax, [0x00922EC0]
    Push(c, c.eax);  // 005BD08B push eax
    Push(c, 0x7DA8DF2Cu);  // 005BD08C push 0x7DA8DF2C
    Push(c, 0x2u);  // 005BD091 push 0x02
    CallAt(c, R32(0x9222C4u), 0x005BD099);  // 005BD093 call [0x009222C4]
    LoadSS(c, 0, R32(0x808C2Cu));  // 005BD099 movss xmm0, dword ptr [0x00808C2C]
    W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 005BD0A1 movss [esp+0x74], xmm0
    LoadSS(c, 0, R32(0x808C28u));  // 005BD0A7 movss xmm0, dword ptr [0x00808C28]
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 005BD0AF movss [esp+0x78], xmm0
    LoadSS(c, 0, R32(0x808C24u));  // 005BD0B5 movss xmm0, dword ptr [0x00808C24]
    c.ecx = c.esp + 0x74u;  // 005BD0BD lea ecx, [esp+0x74]
    W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 005BD0C1 movss [esp+0x7C], xmm0
    Push(c, c.ecx);  // 005BD0C7 push ecx
loc_005BD0C8:
    Push(c, 0x2u);  // 005BD0C8 push 0x02
    CallAt(c, R32(0x9222CCu), 0x005BD0D0);  // 005BD0CA call [0x009222CC]
    Push(c, 0x2u);  // 005BD0D0 push 0x02
    CallAt(c, R32(0x9222D0u), 0x005BD0D8);  // 005BD0D2 call [0x009222D0]
    Push(c, 0x2u);  // 005BD0D8 push 0x02
    CallAt(c, R32(0x9222D4u), 0x005BD0E0);  // 005BD0DA call [0x009222D4]
    c.esp = c.esp + 0x1Cu;  // 005BD0E0 add esp, 0x1C
    c.ecx = R32(c.esp + 0xD4u);  // 005BD0E3 mov ecx, [esp+0xD4]
    W32(c.fs_base, c.ecx);  // 005BD0EA mov fs:[0x00000000], ecx
    c.esp = c.esp + 0xE0u;  // 005BD0F1 add esp, 0xE0
    return Ret(c);  // 005BD0F7 ret
loc_005BD0F8:
    Push(c, 0x83AE34u);  // 005BD0F8 push 0x83AE34
    c.ecx = c.esp + 0x28u;  // 005BD0FD lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x005BD106);  // 005BD101 call 0x0011EB50
    c.edx = c.esp + 0x24u;  // 005BD106 lea edx, [esp+0x24]
    Push(c, c.edx);  // 005BD10A push edx
    Push(c, 0x2u);  // 005BD10B push 0x02
    W32(c.esp + 0xE4u, 0xAu);  // 005BD10D mov dword ptr [esp+0xE4], 0x0A
    CallAt(c, R32(0x9222BCu), 0x005BD11E);  // 005BD118 call [0x009222BC]
    c.ecx = c.esp + 0x2Cu;  // 005BD11E lea ecx, [esp+0x2C]
    goto loc_005BD36B;  // 005BD122 jmp 0x005BD36B
loc_005BD127:
    c.eax = R32(0x922EC0u);  // 005BD127 mov eax, [0x00922EC0]
    Push(c, c.eax);  // 005BD12C push eax
    Push(c, 0x27E2D49Eu);  // 005BD12D push 0x27E2D49E
    Push(c, 0x1u);  // 005BD132 push 0x01
    CallAt(c, R32(0x9222C4u), 0x005BD13A);  // 005BD134 call [0x009222C4]
    Push(c, 0x1u);  // 005BD13A push 0x01
    CallAt(c, R32(0x9222D0u), 0x005BD142);  // 005BD13C call [0x009222D0]
    Push(c, 0x2u);  // 005BD142 push 0x02
    CallAt(c, R32(0x9222B8u), 0x005BD14A);  // 005BD144 call [0x009222B8]
    LoadSS(c, 0, R32(0x808C2Cu));  // 005BD14A movss xmm0, dword ptr [0x00808C2C]
    W32(c.esp + 0x94u, c.xmm[0].u[0]);  // 005BD152 movss [esp+0x94], xmm0
    LoadSS(c, 0, R32(0x808C28u));  // 005BD15B movss xmm0, dword ptr [0x00808C28]
    c.ecx = c.esp + 0x94u;  // 005BD163 lea ecx, [esp+0x94]
    Push(c, c.ecx);  // 005BD16A push ecx
    W32(c.esp + 0x9Cu, c.xmm[0].u[0]);  // 005BD16B movss [esp+0x9C], xmm0
    LoadSS(c, 0, R32(0x808C24u));  // 005BD174 movss xmm0, dword ptr [0x00808C24]
    Push(c, 0x1u);  // 005BD17C push 0x01
    W32(c.esp + 0xA4u, c.xmm[0].u[0]);  // 005BD17E movss [esp+0xA4], xmm0
    CallAt(c, R32(0x9222CCu), 0x005BD18D);  // 005BD187 call [0x009222CC]
    Push(c, 0x1u);  // 005BD18D push 0x01
    CallAt(c, R32(0x9222D4u), 0x005BD195);  // 005BD18F call [0x009222D4]
    c.eax = R32(0x921EBCu);  // 005BD195 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x20u;  // 005BD19A add esp, 0x20
    if (c.eax != 0) {  // 005BD19F jz 0x005BD1A6
        c.ecx = c.eax + 0x4u;  // 005BD1A1 lea ecx, [eax+0x04]
        goto loc_005BD1A8;  // 005BD1A4 jmp 0x005BD1A8
    }
    c.ecx = 0u;  // 005BD1A6 xor ecx, ecx
loc_005BD1A8:
    c.edx = R32(c.ecx);  // 005BD1A8 mov edx, [ecx]
    c.eax = 0x1DA5DB7Fu;  // 005BD1AA mov eax, 0x1DA5DB7F
    Push(c, c.eax);  // 005BD1AF push eax
    Push(c, c.ecx);  // 005BD1B0 push ecx
    c.eax = c.esp;  // 005BD1B1 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 005BD1B3 mov [esp+0x48], esp
    W32(c.eax, c.edx);  // 005BD1B7 mov [eax], edx
    CallAt(c, 0x0011E570, 0x005BD1BE);  // 005BD1B9 call 0x0011E570
    LoadSS(c, 0, R32(0x808C20u));  // 005BD1BE movss xmm0, dword ptr [0x00808C20]
    W32(c.esp + 0xA0u, c.xmm[0].u[0]);  // 005BD1C6 movss [esp+0xA0], xmm0
    LoadSS(c, 0, R32(0x808C1Cu));  // 005BD1CF movss xmm0, dword ptr [0x00808C1C]
    c.eax = c.esp + 0xA0u;  // 005BD1D7 lea eax, [esp+0xA0]
    Push(c, c.eax);  // 005BD1DE push eax
    W32(c.esp + 0xA8u, c.xmm[0].u[0]);  // 005BD1DF movss [esp+0xA8], xmm0
    LoadSS(c, 0, R32(0x808C18u));  // 005BD1E8 movss xmm0, dword ptr [0x00808C18]
    Push(c, 0x1u);  // 005BD1F0 push 0x01
    W32(c.esp + 0xB0u, c.xmm[0].u[0]);  // 005BD1F2 movss [esp+0xB0], xmm0
    CallAt(c, R32(0x9222CCu), 0x005BD201);  // 005BD1FB call [0x009222CC]
    Push(c, 0x1u);  // 005BD201 push 0x01
    CallAt(c, R32(0x9222D4u), 0x005BD209);  // 005BD203 call [0x009222D4]
    c.eax = R32(0x921EBCu);  // 005BD209 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x14u;  // 005BD20E add esp, 0x14
    if (c.eax != 0) {  // 005BD213 jz 0x005BD21A
        c.ecx = c.eax + 0x4u;  // 005BD215 lea ecx, [eax+0x04]
        goto loc_005BD21C;  // 005BD218 jmp 0x005BD21C
    }
    c.ecx = 0u;  // 005BD21A xor ecx, ecx
loc_005BD21C:
    c.eax = 0x1DA5DB7Eu;  // 005BD21C mov eax, 0x1DA5DB7E
    Push(c, c.eax);  // 005BD221 push eax
    Push(c, c.ecx);  // 005BD222 push ecx
    c.ecx = R32(c.ecx);  // 005BD223 mov ecx, [ecx]
    c.eax = c.esp;  // 005BD225 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 005BD227 mov [esp+0x48], esp
    W32(c.eax, c.ecx);  // 005BD22B mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005BD232);  // 005BD22D call 0x0011E570
    LoadSS(c, 0, R32(0x83F158u));  // 005BD232 movss xmm0, dword ptr [0x0083F158]
    W32(c.esp + 0xB8u, c.xmm[0].u[0]);  // 005BD23A movss [esp+0xB8], xmm0
    LoadSS(c, 0, R32(0x808C1Cu));  // 005BD243 movss xmm0, dword ptr [0x00808C1C]
    c.edx = c.esp + 0xB8u;  // 005BD24B lea edx, [esp+0xB8]
    Push(c, c.edx);  // 005BD252 push edx
    W32(c.esp + 0xC0u, c.xmm[0].u[0]);  // 005BD253 movss [esp+0xC0], xmm0
    LoadSS(c, 0, R32(0x808C14u));  // 005BD25C movss xmm0, dword ptr [0x00808C14]
    Push(c, 0x1u);  // 005BD264 push 0x01
    W32(c.esp + 0xC8u, c.xmm[0].u[0]);  // 005BD266 movss [esp+0xC8], xmm0
    CallAt(c, R32(0x9222CCu), 0x005BD275);  // 005BD26F call [0x009222CC]
    Push(c, 0x1u);  // 005BD275 push 0x01
    CallAt(c, R32(0x9222D4u), 0x005BD27D);  // 005BD277 call [0x009222D4]
    c.esp = c.esp + 0x14u;  // 005BD27D add esp, 0x14
    c.ecx = R32(c.esp + 0xD4u);  // 005BD280 mov ecx, [esp+0xD4]
    W32(c.fs_base, c.ecx);  // 005BD287 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0xE0u;  // 005BD28E add esp, 0xE0
    return Ret(c);  // 005BD294 ret
loc_005BD295:
    Push(c, 0x83AECCu);  // 005BD295 push 0x83AECC
    c.ecx = c.esp + 0x30u;  // 005BD29A lea ecx, [esp+0x30]
    CallAt(c, 0x0011EB50, 0x005BD2A3);  // 005BD29E call 0x0011EB50
    LoadSS(c, 0, R32(0x808AA4u));  // 005BD2A3 movss xmm0, dword ptr [0x00808AA4]
    c.esp = c.esp - 0xCu;  // 005BD2AB sub esp, 0x0C
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 005BD2AE movss [esp+0x0C], xmm0
    LoadSS(c, 0, R32(0x808AA0u));  // 005BD2B4 movss xmm0, dword ptr [0x00808AA0]
    c.ecx = R32(c.esp + 0xCu);  // 005BD2BC mov ecx, [esp+0x0C]
    c.eax = c.esp;  // 005BD2C0 mov eax, esp
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 005BD2C2 movss [esp+0x10], xmm0
    c.edx = R32(c.esp + 0x10u);  // 005BD2C8 mov edx, [esp+0x10]
    LoadSS(c, 0, R32(0x808A9Cu));  // 005BD2CC movss xmm0, dword ptr [0x00808A9C]
    W32(c.eax, c.ecx);  // 005BD2D4 mov [eax], ecx
    W32(c.eax + 0x4u, c.edx);  // 005BD2D6 mov [eax+0x04], edx
    Push(c, 0xC9A06BBCu);  // 005BD2D9 push 0xC9A06BBC
    c.edx = c.esp + 0x3Cu;  // 005BD2DE lea edx, [esp+0x3C]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 005BD2E2 movss [esp+0x18], xmm0
    c.ecx = R32(c.esp + 0x18u);  // 005BD2E8 mov ecx, [esp+0x18]
    Push(c, c.edx);  // 005BD2EC push edx
    Push(c, 0x2u);  // 005BD2ED push 0x02
    W32(c.esp + 0xF4u, 0xBu);  // 005BD2EF mov dword ptr [esp+0xF4], 0x0B
    W32(c.eax + 0x8u, c.ecx);  // 005BD2FA mov [eax+0x08], ecx
    CallAt(c, 0x0011A730, 0x005BD302);  // 005BD2FD call 0x0011A730
    c.esp = c.esp + 0x18u;  // 005BD302 add esp, 0x18
    c.ecx = c.esp + 0x2Cu;  // 005BD305 lea ecx, [esp+0x2C]
    W32(c.esp + 0xDCu, 0xFFFFFFFFu);  // 005BD309 mov dword ptr [esp+0xDC], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005BD319);  // 005BD314 call 0x0011D640
    Push(c, 0x2u);  // 005BD319 push 0x02
    CallAt(c, R32(0x9222D0u), 0x005BD321);  // 005BD31B call [0x009222D0]
    Push(c, 0x2u);  // 005BD321 push 0x02
    CallAt(c, R32(0x9222D4u), 0x005BD329);  // 005BD323 call [0x009222D4]
    c.esp = c.esp + 0x8u;  // 005BD329 add esp, 0x08
    c.ecx = R32(c.esp + 0xD4u);  // 005BD32C mov ecx, [esp+0xD4]
    W32(c.fs_base, c.ecx);  // 005BD333 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0xE0u;  // 005BD33A add esp, 0xE0
    return Ret(c);  // 005BD340 ret
loc_005BD341:
    Push(c, 0x83AE34u);  // 005BD341 push 0x83AE34
    c.ecx = c.esp + 0x38u;  // 005BD346 lea ecx, [esp+0x38]
    CallAt(c, 0x0011EB50, 0x005BD34F);  // 005BD34A call 0x0011EB50
    c.eax = c.esp + 0x34u;  // 005BD34F lea eax, [esp+0x34]
    Push(c, c.eax);  // 005BD353 push eax
    Push(c, 0x2u);  // 005BD354 push 0x02
    W32(c.esp + 0xE4u, 0xCu);  // 005BD356 mov dword ptr [esp+0xE4], 0x0C
    CallAt(c, R32(0x9222BCu), 0x005BD367);  // 005BD361 call [0x009222BC]
    c.ecx = c.esp + 0x3Cu;  // 005BD367 lea ecx, [esp+0x3C]
loc_005BD36B:
    c.esp = c.esp + 0x8u;  // 005BD36B add esp, 0x08
    W32(c.esp + 0xDCu, 0xFFFFFFFFu);  // 005BD36E mov dword ptr [esp+0xDC], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005BD37E);  // 005BD379 call 0x0011D640
    Push(c, 0x1u);  // 005BD37E push 0x01
    CallAt(c, R32(0x9222D0u), 0x005BD386);  // 005BD380 call [0x009222D0]
    Push(c, 0x1u);  // 005BD386 push 0x01
    CallAt(c, R32(0x9222D4u), 0x005BD38E);  // 005BD388 call [0x009222D4]
    c.esp = c.esp + 0x8u;  // 005BD38E add esp, 0x08
    c.ecx = R32(c.esp + 0xD4u);  // 005BD391 mov ecx, [esp+0xD4]
    W32(c.fs_base, c.ecx);  // 005BD398 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0xE0u;  // 005BD39F add esp, 0xE0
    return Ret(c);  // 005BD3A5 ret
loc_005BD3A6:
    c.ecx = R32(0x922EC0u);  // 005BD3A6 mov ecx, [0x00922EC0]
    Push(c, c.ecx);  // 005BD3AC push ecx
    Push(c, 0x1E165288u);  // 005BD3AD push 0x1E165288
    Push(c, 0x1u);  // 005BD3B2 push 0x01
    CallAt(c, R32(0x9222C4u), 0x005BD3BA);  // 005BD3B4 call [0x009222C4]
    LoadSS(c, 0, R32(0x808C10u));  // 005BD3BA movss xmm0, dword ptr [0x00808C10]
    W32(c.esp + 0xD4u, c.xmm[0].u[0]);  // 005BD3C2 movss [esp+0xD4], xmm0
    LoadSS(c, 0, R32(0x808C0Cu));  // 005BD3CB movss xmm0, dword ptr [0x00808C0C]
    c.edx = c.esp + 0xD4u;  // 005BD3D3 lea edx, [esp+0xD4]
    Push(c, c.edx);  // 005BD3DA push edx
    W32(c.esp + 0xDCu, c.xmm[0].u[0]);  // 005BD3DB movss [esp+0xDC], xmm0
    LoadSS(c, 0, R32(0x808C08u));  // 005BD3E4 movss xmm0, dword ptr [0x00808C08]
    Push(c, 0x1u);  // 005BD3EC push 0x01
    W32(c.esp + 0xE4u, c.xmm[0].u[0]);  // 005BD3EE movss [esp+0xE4], xmm0
    CallAt(c, R32(0x9222CCu), 0x005BD3FD);  // 005BD3F7 call [0x009222CC]
    Push(c, 0x1u);  // 005BD3FD push 0x01
    CallAt(c, R32(0x9222D0u), 0x005BD405);  // 005BD3FF call [0x009222D0]
loc_005BD405:
    Push(c, 0x2u);  // 005BD405 push 0x02
    CallAt(c, R32(0x9222B8u), 0x005BD40D);  // 005BD407 call [0x009222B8]
    Push(c, 0x1u);  // 005BD40D push 0x01
    CallAt(c, R32(0x9222D4u), 0x005BD415);  // 005BD40F call [0x009222D4]
    c.esp = c.esp + 0x20u;  // 005BD415 add esp, 0x20
loc_005BD418:
    c.ecx = R32(c.esp + 0xD4u);  // 005BD418 mov ecx, [esp+0xD4]
    W32(c.fs_base, c.ecx);  // 005BD41F mov fs:[0x00000000], ecx
    c.esp = c.esp + 0xE0u;  // 005BD426 add esp, 0xE0
    return Ret(c);  // 005BD42C ret
}

// BroLvl_gela_Event5RangerPass (005CF040): calls Scr_GetEntArray ("path_event05_ranger_pass"), DynArray_Resize ("drones_running"), Scr_StartThread_ent_ent_hash_str_ent_ent_b_GELA, DynArray_Resize ("drones_running"), Scr_StartThread_ent_ent_hash_str_ent_ent_b_GELA, the script interface's GScr_GetNode ("targetname", "nod_event05_ranger_pass"), DynArray_Resize, the script interface's ScrSentient_SetFloat_18, Scr_WaitFrames, DynArray_Resize, the script interface's GScr_SetGoalPosFromNode, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_gela_SetFriendlyChain, the script interface's GScr_PlaySoundWithNotify ("GEL_ADDL11_PAR_Sarge"), Scr_WaitTill, the script interface's GScr_SaveCheckpoint ("event05_bridge_cleared"), the script interface's GScr_PlaySoundWithNotify ("GEL_ADDL12_HAW_ParkerYoug"), Scr_WaitTill, the script interface's GScr_PlaySoundWithNotify ("GEL_ADDL13_PAR_Bottomofth"), Scr_WaitTill, the script interface's GScr_PlaySoundWithNotify ("GEL_ADDL14_HAW_ToobadWeCo"), Scr_WaitTill, the script interface's Scr_QueueNotify, Scr_WaitFrames, the script interface's GScr_GetEntArray ("trig_evnt06_start"), the script interface's Scr_QueueNotify, Scr_Free (notify hashes 0xFFFFFFFF, 0x41800000, 0x9BCFE79F, 0x1BAECF5A, 0xE2A210CF); sets to 1 the bytes +0x50, +0x13, +0x13 of an object it holds (the level object for a notify); threads of BroScr_DronePathSpawnLoopCall_6; in an SEH frame, its script strings released
void BroLvl_gela_Event5RangerPass(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005CF040 push 0xFFFFFFFF
    Push(c, 0x3501BFu);  // 005CF042 push 0x3501BF
    c.eax = R32(c.fs_base);  // 005CF047 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005CF04D push eax
    W32(c.fs_base, c.esp);  // 005CF04E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 005CF055 sub esp, 0x28
    Push(c, c.ebx);  // 005CF058 push ebx
    Push(c, c.ebp);  // 005CF059 push ebp
    c.ebx = 0u;  // 005CF05A xor ebx, ebx
    Push(c, c.esi);  // 005CF05C push esi
    Push(c, c.edi);  // 005CF05D push edi
    W32(c.esp + 0x2Cu, c.ebx);  // 005CF05E mov [esp+0x2C], ebx
    W32(c.esp + 0x30u, c.ebx);  // 005CF062 mov [esp+0x30], ebx
    W32(c.esp + 0x34u, c.ebx);  // 005CF066 mov [esp+0x34], ebx
    Push(c, 0x80AF38u);  // 005CF06A push 0x80AF38
    c.ecx = c.esp + 0x18u;  // 005CF06F lea ecx, [esp+0x18]
    W32(c.esp + 0x44u, c.ebx);  // 005CF073 mov [esp+0x44], ebx
    CallAt(c, 0x0011EB50, 0x005CF07C);  // 005CF077 call 0x0011EB50
    Push(c, c.ebx);  // 005CF07C push ebx
    c.ecx = c.esp + 0x30u;  // 005CF07D lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 005CF081 push ecx
    c.eax = 0x2D36ED4Eu;  // 005CF082 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 005CF087 push eax
    c.edx = c.esp + 0x20u;  // 005CF088 lea edx, [esp+0x20]
    Push(c, c.edx);  // 005CF08C push edx
    W8(c.esp + 0x50u, uint8_t(0x1u));  // 005CF08D mov byte ptr [esp+0x50], 0x01
    CallAt(c, 0x0011F5D0, 0x005CF097);  // 005CF092 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005CF097 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 005CF09A lea ecx, [esp+0x14]
    W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 005CF09E mov byte ptr [esp+0x40], bl
    CallAt(c, 0x0011D640, 0x005CF0A7);  // 005CF0A2 call 0x0011D640
    c.eax = R32(0x921EBCu);  // 005CF0A7 mov eax, [0x00921EBC]
    if (c.eax != c.ebx) {  // 005CF0AE jz 0x005CF0B5
        c.edi = c.eax + 0x4u;  // 005CF0B0 lea edi, [eax+0x04]
        goto loc_005CF0B7;  // 005CF0B3 jmp 0x005CF0B7
    }
    c.edi = 0u;  // 005CF0B5 xor edi, edi
loc_005CF0B7:
    Push(c, 0x809394u);  // 005CF0B7 push 0x809394
    c.ecx = c.esp + 0x28u;  // 005CF0BC lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x005CF0C5);  // 005CF0C0 call 0x0011EB50
    c.esi = c.eax;  // 005CF0C5 mov esi, eax
    LoadSS(c, 0, R32(0x83EB24u));  // 005CF0C7 movss xmm0, dword ptr [0x0083EB24]
    ua = R32(c.esp + 0x34u); ub = c.ebx;
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 005CF0D3 movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(0x83EBA8u));  // 005CF0D9 movss xmm0, dword ptr [0x0083EBA8]
    c.ebp = 0x12u;  // 005CF0E1 mov ebp, 0x12
    W8(c.esp + 0x40u, uint8_t(0x2u));  // 005CF0E6 mov byte ptr [esp+0x40], 0x02
    W8(c.esp + 0x13u, uint8_t(0x1u));  // 005CF0EB mov byte ptr [esp+0x13], 0x01
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 005CF0F0 movss [esp+0x14], xmm0
    W32(c.esp + 0x20u, c.ebp);  // 005CF0F6 mov [esp+0x20], ebp
    if (ua <= ub) {  // 005CF0FA jnbe 0x005CF109
        Push(c, 0x4u);  // 005CF0FC push 0x04
        Push(c, 0x1u);  // 005CF0FE push 0x01
        c.ecx = c.esp + 0x34u;  // 005CF100 lea ecx, [esp+0x34]
        CallAt(c, 0x00015A90, 0x005CF109);  // 005CF104 call 0x00015A90
    }
    c.eax = c.esp + 0x13u;  // 005CF109 lea eax, [esp+0x13]
    Push(c, c.eax);  // 005CF10D push eax
    c.ecx = c.esp + 0x1Cu;  // 005CF10E lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005CF112 push ecx
    c.ecx = R32(c.esp + 0x34u);  // 005CF113 mov ecx, [esp+0x34]
    c.edx = c.esp + 0x1Cu;  // 005CF117 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005CF11B push edx
    c.edx = R32(c.edi);  // 005CF11C mov edx, [edi]
    c.eax = c.esp + 0x2Cu;  // 005CF11E lea eax, [esp+0x2C]
    Push(c, c.eax);  // 005CF122 push eax
    Push(c, c.esi);  // 005CF123 push esi
    Push(c, c.ecx);  // 005CF124 push ecx
    Push(c, c.ecx);  // 005CF125 push ecx
    c.eax = c.esp;  // 005CF126 mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 005CF128 mov [esp+0x44], esp
    Push(c, 0x172680u);  // 005CF12C push 0x172680
    Push(c, c.ebx);  // 005CF131 push ebx
    Push(c, c.ebx);  // 005CF132 push ebx
    Push(c, c.ebx);  // 005CF133 push ebx
    Push(c, c.ebx);  // 005CF134 push ebx
    W32(c.eax, c.edx);  // 005CF135 mov [eax], edx
    CallAt(c, 0x00602510, 0x005CF13C);  // 005CF137 call 0x00602510
    c.esp = c.esp + 0x30u;  // 005CF13C add esp, 0x30
    c.ecx = c.esp + 0x24u;  // 005CF13F lea ecx, [esp+0x24]
    W8(c.esp + 0x40u, uint8_t(0x0u));  // 005CF143 mov byte ptr [esp+0x40], 0x00
    CallAt(c, 0x0011D640, 0x005CF14D);  // 005CF148 call 0x0011D640
    c.eax = R32(0x921EBCu);  // 005CF14D mov eax, [0x00921EBC]
    if (c.eax != c.ebx) {  // 005CF154 jz 0x005CF15B
        c.edi = c.eax + 0x4u;  // 005CF156 lea edi, [eax+0x04]
        goto loc_005CF15D;  // 005CF159 jmp 0x005CF15D
    }
    c.edi = 0u;  // 005CF15B xor edi, edi
loc_005CF15D:
    Push(c, 0x809394u);  // 005CF15D push 0x809394
    c.ecx = c.esp + 0x18u;  // 005CF162 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005CF16B);  // 005CF166 call 0x0011EB50
    c.esi = c.eax;  // 005CF16B mov esi, eax
    LoadSS(c, 0, R32(0x83EB24u));  // 005CF16D movss xmm0, dword ptr [0x0083EB24]
    ua = R32(c.esp + 0x34u); ub = 0x1u;
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 005CF17A movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(0x83EBA8u));  // 005CF180 movss xmm0, dword ptr [0x0083EBA8]
    W8(c.esp + 0x40u, uint8_t(0x3u));  // 005CF188 mov byte ptr [esp+0x40], 0x03
    W8(c.esp + 0x13u, uint8_t(0x1u));  // 005CF18D mov byte ptr [esp+0x13], 0x01
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 005CF192 movss [esp+0x20], xmm0
    W32(c.esp + 0x18u, c.ebp);  // 005CF198 mov [esp+0x18], ebp
    if (ua <= ub) {  // 005CF19C jnbe 0x005CF1AB
        Push(c, 0x5u);  // 005CF19E push 0x05
        Push(c, 0x2u);  // 005CF1A0 push 0x02
        c.ecx = c.esp + 0x34u;  // 005CF1A2 lea ecx, [esp+0x34]
        CallAt(c, 0x00015A90, 0x005CF1AB);  // 005CF1A6 call 0x00015A90
    }
    c.eax = R32(c.esp + 0x2Cu);  // 005CF1AB mov eax, [esp+0x2C]
    c.ecx = c.esp + 0x13u;  // 005CF1AF lea ecx, [esp+0x13]
    Push(c, c.ecx);  // 005CF1B3 push ecx
    c.edx = c.esp + 0x28u;  // 005CF1B4 lea edx, [esp+0x28]
    Push(c, c.edx);  // 005CF1B8 push edx
    c.ecx = c.esp + 0x28u;  // 005CF1B9 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 005CF1BD push ecx
    c.edx = c.esp + 0x24u;  // 005CF1BE lea edx, [esp+0x24]
    Push(c, c.edx);  // 005CF1C2 push edx
    Push(c, c.esi);  // 005CF1C3 push esi
    c.eax = c.eax + 0x4u;  // 005CF1C4 add eax, 0x04
    Push(c, c.eax);  // 005CF1C7 push eax
    Push(c, c.ecx);  // 005CF1C8 push ecx
    c.ecx = R32(c.edi);  // 005CF1C9 mov ecx, [edi]
    c.eax = c.esp;  // 005CF1CB mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 005CF1CD mov [esp+0x44], esp
    Push(c, 0x172680u);  // 005CF1D1 push 0x172680
    Push(c, c.ebx);  // 005CF1D6 push ebx
    Push(c, c.ebx);  // 005CF1D7 push ebx
    Push(c, c.ebx);  // 005CF1D8 push ebx
    Push(c, c.ebx);  // 005CF1D9 push ebx
    W32(c.eax, c.ecx);  // 005CF1DA mov [eax], ecx
    CallAt(c, 0x00602510, 0x005CF1E1);  // 005CF1DC call 0x00602510
    c.esp = c.esp + 0x30u;  // 005CF1E1 add esp, 0x30
    c.ecx = c.esp + 0x14u;  // 005CF1E4 lea ecx, [esp+0x14]
    W8(c.esp + 0x40u, uint8_t(0x0u));  // 005CF1E8 mov byte ptr [esp+0x40], 0x00
    CallAt(c, 0x0011D640, 0x005CF1F2);  // 005CF1ED call 0x0011D640
    Push(c, 0x82DDA8u);  // 005CF1F2 push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 005CF1F7 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x005CF200);  // 005CF1FB call 0x0011EB50
    Push(c, 0x80AF20u);  // 005CF200 push 0x80AF20
    c.ecx = c.esp + 0x18u;  // 005CF205 lea ecx, [esp+0x18]
    W8(c.esp + 0x44u, uint8_t(0x4u));  // 005CF209 mov byte ptr [esp+0x44], 0x04
    CallAt(c, 0x0011EB50, 0x005CF213);  // 005CF20E call 0x0011EB50
    Push(c, c.ebx);  // 005CF213 push ebx
    Push(c, c.ebx);  // 005CF214 push ebx
    c.edx = c.esp + 0x20u;  // 005CF215 lea edx, [esp+0x20]
    Push(c, c.edx);  // 005CF219 push edx
    c.eax = c.esp + 0x20u;  // 005CF21A lea eax, [esp+0x20]
    Push(c, c.eax);  // 005CF21E push eax
    W8(c.esp + 0x50u, uint8_t(0x5u));  // 005CF21F mov byte ptr [esp+0x50], 0x05
    CallAt(c, R32(0x9221CCu), 0x005CF22A);  // 005CF224 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 005CF22A add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x1Cu, c.eax);  // 005CF230 mov [esp+0x1C], eax
    if (ua == ub) {  // 005CF234 jnz 0x005CF23A
        W32(c.esp + 0x1Cu, c.ebx);  // 005CF236 mov [esp+0x1C], ebx
    }
    c.ecx = c.esp + 0x14u;  // 005CF23A lea ecx, [esp+0x14]
    W8(c.esp + 0x40u, uint8_t(0x4u));  // 005CF23E mov byte ptr [esp+0x40], 0x04
    CallAt(c, 0x0011D640, 0x005CF248);  // 005CF243 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 005CF248 lea ecx, [esp+0x18]
    W8(c.esp + 0x40u, uint8_t(0x0u));  // 005CF24C mov byte ptr [esp+0x40], 0x00
    CallAt(c, 0x0011D640, 0x005CF256);  // 005CF251 call 0x0011D640
    c.ecx = R32(0x921EBCu);  // 005CF256 mov ecx, [0x00921EBC]
    c.eax = R32(c.ecx + 0x878u);  // 005CF25C mov eax, [ecx+0x878]
    c.edx = 0u;  // 005CF262 xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 005CF266 setnle dl
    c.eax = c.edx;  // 005CF269 mov eax, edx
    if (c.eax == c.ebx) goto loc_005CF376;  // 005CF26D jz 0x005CF376
    c.ebp = 0u;  // 005CF273 xor ebp, ebp
    c.esi = 0x1u;  // 005CF275 mov esi, 0x01
    c.ebx = c.ebx;  // 005CF27A lea ebx, [ebx]
loc_005CF280:
    c.eax = R32(c.ecx + 0x878u);  // 005CF280 mov eax, [ecx+0x878]
    c.edi = c.ecx + 0x870u;  // 005CF286 lea edi, [ecx+0x870]
    c.ebx = c.esi - 0x1u;  // 005CF28C lea ebx, [esi-0x01]
    if (c.ebx >= c.eax) {  // 005CF291 jb 0x005CF29F
        c.eax = c.esi + 0x3u;  // 005CF293 lea eax, [esi+0x03]
        Push(c, c.eax);  // 005CF296 push eax
        Push(c, c.esi);  // 005CF297 push esi
        c.ecx = c.edi;  // 005CF298 mov ecx, edi
        CallAt(c, 0x00015A90, 0x005CF29F);  // 005CF29A call 0x00015A90
    }
    c.eax = R32(c.edi);  // 005CF29F mov eax, [edi]
    c.ecx = R32(c.eax + c.ebp * 1);  // 005CF2A1 mov ecx, [eax+ebp*1]
    c.eax = c.eax + c.ebp;  // 005CF2A4 add eax, ebp
    Push(c, 0x41800000u);  // 005CF2A6 push 0x41800000
    Push(c, c.ecx);  // 005CF2AB push ecx
    CallAt(c, R32(0x922DF4u), 0x005CF2B2);  // 005CF2AC call [0x00922DF4]
    Push(c, 0x0u);  // 005CF2B2 push 0x00
    CallAt(c, 0x0011E540, 0x005CF2B9);  // 005CF2B4 call 0x0011E540
    c.edi = R32(0x921EBCu);  // 005CF2B9 mov edi, [0x00921EBC]
    c.eax = R32(c.edi + 0x878u);  // 005CF2BF mov eax, [edi+0x878]
    c.edi = c.edi + 0x870u;  // 005CF2C5 add edi, 0x870
    c.esp = c.esp + 0xCu;  // 005CF2CB add esp, 0x0C
    if (c.ebx >= c.eax) {  // 005CF2D0 jb 0x005CF2DE
        c.edx = c.esi + 0x3u;  // 005CF2D2 lea edx, [esi+0x03]
        Push(c, c.edx);  // 005CF2D5 push edx
        Push(c, c.esi);  // 005CF2D6 push esi
        c.ecx = c.edi;  // 005CF2D7 mov ecx, edi
        CallAt(c, 0x00015A90, 0x005CF2DE);  // 005CF2D9 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 005CF2DE mov eax, [edi]
    c.eax = c.eax + c.ebp;  // 005CF2E0 add eax, ebp
    c.eax = R32(c.eax);  // 005CF2E2 mov eax, [eax]
    c.ecx = c.esp + 0x1Cu;  // 005CF2E4 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005CF2E8 push ecx
    Push(c, c.eax);  // 005CF2E9 push eax
    CallAt(c, R32(0x922688u), 0x005CF2F0);  // 005CF2EA call [0x00922688]
    c.edi = R32(0x921EBCu);  // 005CF2F0 mov edi, [0x00921EBC]
    c.eax = R32(c.edi + 0x878u);  // 005CF2F6 mov eax, [edi+0x878]
    c.edi = c.edi + 0x870u;  // 005CF2FC add edi, 0x870
    c.esp = c.esp + 0x8u;  // 005CF302 add esp, 0x08
    if (c.ebx >= c.eax) {  // 005CF307 jb 0x005CF315
        c.edx = c.esi + 0x3u;  // 005CF309 lea edx, [esi+0x03]
        Push(c, c.edx);  // 005CF30C push edx
        Push(c, c.esi);  // 005CF30D push esi
        c.ecx = c.edi;  // 005CF30E mov ecx, edi
        CallAt(c, 0x00015A90, 0x005CF315);  // 005CF310 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 005CF315 mov eax, [edi]
    c.edi = R32(c.eax + c.ebp * 1);  // 005CF317 mov edi, [eax+ebp*1]
    c.eax = c.eax + c.ebp;  // 005CF31A add eax, ebp
    Push(c, 0xCu);  // 005CF31C push 0x0C
    CallAt(c, R32(0x922928u), 0x005CF324);  // 005CF31E call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005CF324 add esp, 0x04
    if (c.eax != 0) {  // 005CF329 jz 0x005CF33D
        W32(c.eax, 0x7F5BA0u);  // 005CF32B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5C0000u);  // 005CF331 mov dword ptr [eax+0x04], 0x5C0000
        W32(c.eax + 0x8u, c.edi);  // 005CF338 mov [eax+0x08], edi
        goto loc_005CF33F;  // 005CF33B jmp 0x005CF33F
    }
    c.eax = 0u;  // 005CF33D xor eax, eax
loc_005CF33F:
    Push(c, 0x0u);  // 005CF33F push 0x00
    Push(c, c.eax);  // 005CF341 push eax
    Push(c, c.edi);  // 005CF342 push edi
    Push(c, 0x0u);  // 005CF343 push 0x00
    Push(c, 0x0u);  // 005CF345 push 0x00
    Push(c, 0x0u);  // 005CF347 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005CF34F);  // 005CF349 call [0x0092216C]
    c.ecx = R32(0x921EBCu);  // 005CF34F mov ecx, [0x00921EBC]
    c.eax = R32(c.ecx + 0x878u);  // 005CF355 mov eax, [ecx+0x878]
    c.esp = c.esp + 0x18u;  // 005CF35B add esp, 0x18
    c.esi = c.esi + 1u;  // 005CF35E inc esi
    c.ebx = 0u;  // 005CF35F xor ebx, ebx
    c.ebp = c.ebp + 0x4u;  // 005CF361 add ebp, 0x04
    c.edx = c.esi - 0x1u;  // 005CF364 lea edx, [esi-0x01]
    SetLow8(c.ebx, (int32_t(c.edx) < int32_t(c.eax)) ? 1u : 0u);  // 005CF369 setl bl
    c.eax = c.ebx;  // 005CF36C mov eax, ebx
    if (c.eax != 0) goto loc_005CF280;  // 005CF370 jnz 0x005CF280
loc_005CF376:
    Push(c, c.ecx);  // 005CF376 push ecx
    c.ecx = c.esp;  // 005CF377 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 005CF379 mov [esp+0x2C], esp
    Push(c, 0x804F64u);  // 005CF37D push 0x804F64
    CallAt(c, 0x0011EB50, 0x005CF387);  // 005CF382 call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005CF38C);  // 005CF387 call 0x005BD570
    c.esp = c.esp + 0x4u;  // 005CF38C add esp, 0x04
    Push(c, 0x80AF08u);  // 005CF38F push 0x80AF08
    c.ecx = c.esp + 0x1Cu;  // 005CF394 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x005CF39D);  // 005CF398 call 0x0011EB50
    c.eax = R32(0x921EBCu);  // 005CF39D mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x88Cu);  // 005CF3A2 mov eax, [eax+0x88C]
    Push(c, c.ebx);  // 005CF3A8 push ebx
    Push(c, 0x9BCFE79Fu);  // 005CF3A9 push 0x9BCFE79F
    c.ecx = c.esp + 0x20u;  // 005CF3AE lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 005CF3B2 push ecx
    Push(c, c.eax);  // 005CF3B3 push eax
    W8(c.esp + 0x50u, uint8_t(0x6u));  // 005CF3B4 mov byte ptr [esp+0x50], 0x06
    CallAt(c, R32(0x92220Cu), 0x005CF3BF);  // 005CF3B9 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005CF3BF add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 005CF3C2 lea ecx, [esp+0x18]
    W8(c.esp + 0x40u, uint8_t(0x0u));  // 005CF3C6 mov byte ptr [esp+0x40], 0x00
    CallAt(c, 0x0011D640, 0x005CF3D0);  // 005CF3CB call 0x0011D640
    c.edx = R32(0x921EBCu);  // 005CF3D0 mov edx, [0x00921EBC]
    c.eax = 0x9BCFE79Fu;  // 005CF3D6 mov eax, 0x9BCFE79F
    Push(c, c.eax);  // 005CF3DB push eax
    Push(c, c.ecx);  // 005CF3DC push ecx
    c.ecx = R32(c.edx + 0x88Cu);  // 005CF3DD mov ecx, [edx+0x88C]
    c.eax = c.esp;  // 005CF3E3 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 005CF3E5 mov [esp+0x30], esp
    W32(c.eax, c.ecx);  // 005CF3E9 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005CF3F0);  // 005CF3EB call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005CF3F0 add esp, 0x08
    Push(c, 0x80AEF0u);  // 005CF3F3 push 0x80AEF0
    c.ecx = c.esp + 0x28u;  // 005CF3F8 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x005CF401);  // 005CF3FC call 0x0011EB50
    c.eax = R32(c.eax);  // 005CF401 mov eax, [eax]
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x40u, uint8_t(0x7u));  // 005CF405 mov byte ptr [esp+0x40], 0x07
    if (ua != ub) {  // 005CF40A jz 0x005CF411
        c.eax = c.eax + 0x6u;  // 005CF40C add eax, 0x06
        goto loc_005CF413;  // 005CF40F jmp 0x005CF413
    }
    c.eax = 0u;  // 005CF411 xor eax, eax
loc_005CF413:
    Push(c, c.eax);  // 005CF413 push eax
    CallAt(c, R32(0x922320u), 0x005CF41A);  // 005CF414 call [0x00922320]
    c.esp = c.esp + 0x4u;  // 005CF41A add esp, 0x04
    c.ecx = c.esp + 0x24u;  // 005CF41D lea ecx, [esp+0x24]
    W8(c.esp + 0x40u, uint8_t(0x0u));  // 005CF421 mov byte ptr [esp+0x40], 0x00
    CallAt(c, 0x0011D640, 0x005CF42B);  // 005CF426 call 0x0011D640
    Push(c, 0x80AED4u);  // 005CF42B push 0x80AED4
    c.ecx = c.esp + 0x1Cu;  // 005CF430 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x005CF439);  // 005CF434 call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005CF439 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x864u);  // 005CF43F mov eax, [edx+0x864]
    Push(c, c.ebx);  // 005CF445 push ebx
    Push(c, 0x9BCFE79Fu);  // 005CF446 push 0x9BCFE79F
    c.ecx = c.esp + 0x20u;  // 005CF44B lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 005CF44F push ecx
    Push(c, c.eax);  // 005CF450 push eax
    W8(c.esp + 0x50u, uint8_t(0x8u));  // 005CF451 mov byte ptr [esp+0x50], 0x08
    CallAt(c, R32(0x92220Cu), 0x005CF45C);  // 005CF456 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005CF45C add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 005CF45F lea ecx, [esp+0x18]
    W8(c.esp + 0x40u, uint8_t(0x0u));  // 005CF463 mov byte ptr [esp+0x40], 0x00
    CallAt(c, 0x0011D640, 0x005CF46D);  // 005CF468 call 0x0011D640
    c.edx = R32(0x921EBCu);  // 005CF46D mov edx, [0x00921EBC]
    c.eax = 0x9BCFE79Fu;  // 005CF473 mov eax, 0x9BCFE79F
    Push(c, c.eax);  // 005CF478 push eax
    Push(c, c.ecx);  // 005CF479 push ecx
    c.ecx = R32(c.edx + 0x864u);  // 005CF47A mov ecx, [edx+0x864]
    c.eax = c.esp;  // 005CF480 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 005CF482 mov [esp+0x30], esp
    W32(c.eax, c.ecx);  // 005CF486 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005CF48D);  // 005CF488 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005CF48D add esp, 0x08
    Push(c, 0x80AEB8u);  // 005CF490 push 0x80AEB8
    c.ecx = c.esp + 0x1Cu;  // 005CF495 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x005CF49E);  // 005CF499 call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005CF49E mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x88Cu);  // 005CF4A4 mov eax, [edx+0x88C]
    Push(c, c.ebx);  // 005CF4AA push ebx
    Push(c, 0x9BCFE79Fu);  // 005CF4AB push 0x9BCFE79F
    c.ecx = c.esp + 0x20u;  // 005CF4B0 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 005CF4B4 push ecx
    Push(c, c.eax);  // 005CF4B5 push eax
    W8(c.esp + 0x50u, uint8_t(0x9u));  // 005CF4B6 mov byte ptr [esp+0x50], 0x09
    CallAt(c, R32(0x92220Cu), 0x005CF4C1);  // 005CF4BB call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005CF4C1 add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 005CF4C4 lea ecx, [esp+0x18]
    W8(c.esp + 0x40u, uint8_t(0x0u));  // 005CF4C8 mov byte ptr [esp+0x40], 0x00
    CallAt(c, 0x0011D640, 0x005CF4D2);  // 005CF4CD call 0x0011D640
    c.edx = R32(0x921EBCu);  // 005CF4D2 mov edx, [0x00921EBC]
    c.eax = 0x9BCFE79Fu;  // 005CF4D8 mov eax, 0x9BCFE79F
    Push(c, c.eax);  // 005CF4DD push eax
    Push(c, c.ecx);  // 005CF4DE push ecx
    c.ecx = R32(c.edx + 0x88Cu);  // 005CF4DF mov ecx, [edx+0x88C]
    c.eax = c.esp;  // 005CF4E5 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 005CF4E7 mov [esp+0x30], esp
    W32(c.eax, c.ecx);  // 005CF4EB mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005CF4F2);  // 005CF4ED call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005CF4F2 add esp, 0x08
    Push(c, 0x80AE9Cu);  // 005CF4F5 push 0x80AE9C
    c.ecx = c.esp + 0x1Cu;  // 005CF4FA lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x005CF503);  // 005CF4FE call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005CF503 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x864u);  // 005CF509 mov eax, [edx+0x864]
    Push(c, c.ebx);  // 005CF50F push ebx
    Push(c, 0x9BCFE79Fu);  // 005CF510 push 0x9BCFE79F
    c.ecx = c.esp + 0x20u;  // 005CF515 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 005CF519 push ecx
    Push(c, c.eax);  // 005CF51A push eax
    W8(c.esp + 0x50u, uint8_t(0xAu));  // 005CF51B mov byte ptr [esp+0x50], 0x0A
    CallAt(c, R32(0x92220Cu), 0x005CF526);  // 005CF520 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005CF526 add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 005CF529 lea ecx, [esp+0x18]
    W8(c.esp + 0x40u, uint8_t(0x0u));  // 005CF52D mov byte ptr [esp+0x40], 0x00
    CallAt(c, 0x0011D640, 0x005CF537);  // 005CF532 call 0x0011D640
    c.eax = 0x9BCFE79Fu;  // 005CF537 mov eax, 0x9BCFE79F
    Push(c, c.eax);  // 005CF53C push eax
    Push(c, c.ecx);  // 005CF53D push ecx
    W32(c.esp + 0x30u, c.esp);  // 005CF53E mov [esp+0x30], esp
    c.edx = R32(0x921EBCu);  // 005CF542 mov edx, [0x00921EBC]
    c.ecx = R32(c.edx + 0x864u);  // 005CF548 mov ecx, [edx+0x864]
    c.eax = c.esp;  // 005CF54E mov eax, esp
    W32(c.eax, c.ecx);  // 005CF550 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005CF557);  // 005CF552 call 0x0011E570
    c.eax = R32(0x921EBCu);  // 005CF557 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005CF55C add esp, 0x08
    if (c.eax != c.ebx) {  // 005CF561 jz 0x005CF568
        c.eax = c.eax + 0x4u;  // 005CF563 add eax, 0x04
        goto loc_005CF56A;  // 005CF566 jmp 0x005CF56A
    }
    c.eax = 0u;  // 005CF568 xor eax, eax
loc_005CF56A:
    c.eax = R32(c.eax);  // 005CF56A mov eax, [eax]
    Push(c, 0x1BAECF5Au);  // 005CF56C push 0x1BAECF5A
    Push(c, c.eax);  // 005CF571 push eax
    CallAt(c, R32(0x9221A4u), 0x005CF578);  // 005CF572 call [0x009221A4]
    Push(c, c.ebx);  // 005CF578 push ebx
    CallAt(c, 0x0011E540, 0x005CF57E);  // 005CF579 call 0x0011E540
    c.esp = c.esp + 0xCu;  // 005CF57E add esp, 0x0C
    Push(c, 0x808CE8u);  // 005CF581 push 0x808CE8
    c.ecx = c.esp + 0x1Cu;  // 005CF586 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x005CF58F);  // 005CF58A call 0x0011EB50
    Push(c, c.ebx);  // 005CF58F push ebx
    Push(c, c.ebx);  // 005CF590 push ebx
    Push(c, c.ebx);  // 005CF591 push ebx
    c.edx = c.esp + 0x24u;  // 005CF592 lea edx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 005CF596 push 0xD786B4C
    Push(c, c.edx);  // 005CF59B push edx
    W8(c.esp + 0x54u, uint8_t(0xBu));  // 005CF59C mov byte ptr [esp+0x54], 0x0B
    CallAt(c, R32(0x9221C4u), 0x005CF5A7);  // 005CF5A1 call [0x009221C4]
    Push(c, 0xE2A210CFu);  // 005CF5A7 push 0xE2A210CF
    Push(c, c.eax);  // 005CF5AC push eax
    CallAt(c, R32(0x9221A4u), 0x005CF5B3);  // 005CF5AD call [0x009221A4]
    c.esp = c.esp + 0x1Cu;  // 005CF5B3 add esp, 0x1C
    c.ecx = c.esp + 0x18u;  // 005CF5B6 lea ecx, [esp+0x18]
    W8(c.esp + 0x40u, uint8_t(0x0u));  // 005CF5BA mov byte ptr [esp+0x40], 0x00
    CallAt(c, 0x0011D640, 0x005CF5C4);  // 005CF5BF call 0x0011D640
    c.eax = R32(c.esp + 0x2Cu);  // 005CF5C4 mov eax, [esp+0x2C]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 005CF5CA mov dword ptr [esp+0x40], 0xFFFFFFFF
    if (ua != ub) {  // 005CF5D2 jz 0x005CF5DD
        Push(c, c.eax);  // 005CF5D4 push eax
        CallAt(c, 0x002F5E10, 0x005CF5DA);  // 005CF5D5 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005CF5DA add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x38u);  // 005CF5DD mov ecx, [esp+0x38]
    c.edi = Pop(c);  // 005CF5E1 pop edi
    c.esi = Pop(c);  // 005CF5E2 pop esi
    c.ebp = Pop(c);  // 005CF5E3 pop ebp
    W32(c.fs_base, c.ecx);  // 005CF5E4 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005CF5EB pop ebx
    c.esp = c.esp + 0x34u;  // 005CF5EC add esp, 0x34
    return Ret(c);  // 005CF5EF ret
}

// BroLvl_gela_Event6ParkerDeath (005CFCC0): calls the script interface's GScr_GetEntArray ("event6_parker_death_effect"), the script interface's GScr_GetEntArray ("event6_parker_death_hide"), the script interface's GScr_DisconnectPaths, the script interface's GScr_PlayLoopSound ("Bazooka_Blow_Wire"), Scr_WaitTill, the script interface's GScr_GetEntArray ("event6_parker_death_explosion_show"), Scr_GetEntArray ("event6_parker_death_explosion_show"), DynArray_Resize, the script interface's GScr_SetEntFlag400, Scr_WaitFrames, the script interface's GScr_SetEntFlag400, Scr_WaitTill, the script interface's ScrEnt_GetOrigin, the script interface's Ent_GetCenter, the script interface's Scr_Distance, Mission_StartThread13D650, the script interface's GScr_PlaySound ("grenade_generic"), the script interface's GScr_StopSound, the script interface's GScr_PlaySound ("Bazooka_Blow_Wire"), the script interface's GScr_PlaySound ("smk_mist_plume_sm_black_a"), Scr_GetEntArray ("event6_parker_death_explosion"), DynArray_Resize, the script interface's GScr_SetEntFlag400, Scr_GetEntArray ("event6_parker_death_explosion_show"), DynArray_Resize, the script interface's Ent_ClearFlag400 (2 times), the script interface's GScr_ConnectPaths, Scr_WaitFrames, the script interface's GScr_Delete, Scr_Free (2 times); sets to 1 the byte +0x70 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_gela_Event6ParkerDeath(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    Push(c, 0xFFFFFFFFu);  // 005CFCC0 push 0xFFFFFFFF
    Push(c, 0x350325u);  // 005CFCC2 push 0x350325
    c.eax = R32(c.fs_base);  // 005CFCC7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005CFCCD push eax
    W32(c.fs_base, c.esp);  // 005CFCCE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x58u;  // 005CFCD5 sub esp, 0x58
    Push(c, c.ebx);  // 005CFCD8 push ebx
    Push(c, c.ebp);  // 005CFCD9 push ebp
    Push(c, c.esi);  // 005CFCDA push esi
    Push(c, c.edi);  // 005CFCDB push edi
    Push(c, 0x80B080u);  // 005CFCDC push 0x80B080
    c.ecx = c.esp + 0x14u;  // 005CFCE1 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005CFCEA);  // 005CFCE5 call 0x0011EB50
    c.ebp = 0u;  // 005CFCEA xor ebp, ebp
    Push(c, c.ebp);  // 005CFCEC push ebp
    Push(c, c.ebp);  // 005CFCED push ebp
    Push(c, c.ebp);  // 005CFCEE push ebp
    c.eax = c.esp + 0x1Cu;  // 005CFCEF lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005CFCF3 push 0xD786B4C
    Push(c, c.eax);  // 005CFCF8 push eax
    W32(c.esp + 0x84u, c.ebp);  // 005CFCF9 mov [esp+0x84], ebp
    CallAt(c, R32(0x9221C4u), 0x005CFD06);  // 005CFD00 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005CFD06 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005CFD09 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 005CFD0D mov edi, eax
    W32(c.esp + 0x70u, 0xFFFFFFFFu);  // 005CFD0F mov dword ptr [esp+0x70], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005CFD1C);  // 005CFD17 call 0x0011D640
    W32(c.esp + 0x2Cu, c.ebp);  // 005CFD1C mov [esp+0x2C], ebp
    W32(c.esp + 0x30u, c.ebp);  // 005CFD20 mov [esp+0x30], ebp
    W32(c.esp + 0x34u, c.ebp);  // 005CFD24 mov [esp+0x34], ebp
    W32(c.esp + 0x70u, 0x1u);  // 005CFD28 mov dword ptr [esp+0x70], 0x01
    W32(c.esp + 0x20u, c.ebp);  // 005CFD30 mov [esp+0x20], ebp
    W32(c.esp + 0x24u, c.ebp);  // 005CFD34 mov [esp+0x24], ebp
    W32(c.esp + 0x28u, c.ebp);  // 005CFD38 mov [esp+0x28], ebp
    c.ebx = 0x2u;  // 005CFD3C mov ebx, 0x02
    Push(c, 0x80B064u);  // 005CFD41 push 0x80B064
    c.ecx = c.esp + 0x14u;  // 005CFD46 lea ecx, [esp+0x14]
    W8(c.esp + 0x74u, uint8_t((c.ebx & 0xFF)));  // 005CFD4A mov byte ptr [esp+0x74], bl
    CallAt(c, 0x0011EB50, 0x005CFD53);  // 005CFD4E call 0x0011EB50
    Push(c, c.ebp);  // 005CFD53 push ebp
    Push(c, c.ebp);  // 005CFD54 push ebp
    Push(c, c.ebp);  // 005CFD55 push ebp
    c.ecx = c.esp + 0x1Cu;  // 005CFD56 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005CFD5A push 0xD786B4C
    Push(c, c.ecx);  // 005CFD5F push ecx
    W8(c.esp + 0x84u, uint8_t(0x3u));  // 005CFD60 mov byte ptr [esp+0x84], 0x03
    CallAt(c, R32(0x9221C4u), 0x005CFD6E);  // 005CFD68 call [0x009221C4]
    c.esi = c.eax;  // 005CFD6E mov esi, eax
    c.esp = c.esp + 0x14u;  // 005CFD70 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005CFD73 lea ecx, [esp+0x10]
    W32(c.esp + 0x1Cu, c.esi);  // 005CFD77 mov [esp+0x1C], esi
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 005CFD7B mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x005CFD84);  // 005CFD7F call 0x0011D640
    Push(c, c.esi);  // 005CFD84 push esi
    CallAt(c, R32(0x922570u), 0x005CFD8B);  // 005CFD85 call [0x00922570]
    c.esp = c.esp + 0x4u;  // 005CFD8B add esp, 0x04
    Push(c, 0x80B050u);  // 005CFD8E push 0x80B050
    c.ecx = c.esp + 0x14u;  // 005CFD93 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005CFD9C);  // 005CFD97 call 0x0011EB50
    Push(c, c.ebp);  // 005CFD9C push ebp
    Push(c, c.ebp);  // 005CFD9D push ebp
    Push(c, 0x25635B90u);  // 005CFD9E push 0x25635B90
    c.edx = c.esp + 0x1Cu;  // 005CFDA3 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005CFDA7 push edx
    Push(c, c.edi);  // 005CFDA8 push edi
    W8(c.esp + 0x84u, uint8_t(0x4u));  // 005CFDA9 mov byte ptr [esp+0x84], 0x04
    CallAt(c, R32(0x9221E4u), 0x005CFDB7);  // 005CFDB1 call [0x009221E4]
    c.esp = c.esp + 0x14u;  // 005CFDB7 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005CFDBA lea ecx, [esp+0x10]
    W32(c.esp + 0x14u, c.eax);  // 005CFDBE mov [esp+0x14], eax
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 005CFDC2 mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x005CFDCB);  // 005CFDC6 call 0x0011D640
    c.eax = 0x25635B90u;  // 005CFDCB mov eax, 0x25635B90
    Push(c, c.eax);  // 005CFDD0 push eax
    Push(c, c.ecx);  // 005CFDD1 push ecx
    c.eax = c.esp;  // 005CFDD2 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 005CFDD4 mov [esp+0x20], esp
    W32(c.eax, c.edi);  // 005CFDD8 mov [eax], edi
    CallAt(c, 0x0011E570, 0x005CFDDF);  // 005CFDDA call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005CFDDF add esp, 0x08
    Push(c, 0x80B02Cu);  // 005CFDE2 push 0x80B02C
    c.ecx = c.esp + 0x14u;  // 005CFDE7 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005CFDF0);  // 005CFDEB call 0x0011EB50
    Push(c, c.ebp);  // 005CFDF0 push ebp
    Push(c, c.ebp);  // 005CFDF1 push ebp
    Push(c, c.ebp);  // 005CFDF2 push ebp
    c.eax = c.esp + 0x1Cu;  // 005CFDF3 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005CFDF7 push 0xD786B4C
    Push(c, c.eax);  // 005CFDFC push eax
    W8(c.esp + 0x84u, uint8_t(0x5u));  // 005CFDFD mov byte ptr [esp+0x84], 0x05
    CallAt(c, R32(0x9221C4u), 0x005CFE0B);  // 005CFE05 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005CFE0B add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005CFE0E lea ecx, [esp+0x10]
    W32(c.esp + 0x18u, c.eax);  // 005CFE12 mov [esp+0x18], eax
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 005CFE16 mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x005CFE1F);  // 005CFE1A call 0x0011D640
    Push(c, 0x80B02Cu);  // 005CFE1F push 0x80B02C
    c.ecx = c.esp + 0x14u;  // 005CFE24 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005CFE2D);  // 005CFE28 call 0x0011EB50
    Push(c, c.ebp);  // 005CFE2D push ebp
    c.ecx = c.esp + 0x24u;  // 005CFE2E lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 005CFE32 push ecx
    c.eax = 0x2D36ED4Eu;  // 005CFE33 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 005CFE38 push eax
    c.edx = c.esp + 0x1Cu;  // 005CFE39 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005CFE3D push edx
    W8(c.esp + 0x80u, uint8_t(0x6u));  // 005CFE3E mov byte ptr [esp+0x80], 0x06
    CallAt(c, 0x0011F5D0, 0x005CFE4B);  // 005CFE46 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005CFE4B add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005CFE4E lea ecx, [esp+0x10]
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 005CFE52 mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x005CFE5B);  // 005CFE56 call 0x0011D640
    c.ecx = R32(c.esp + 0x28u);  // 005CFE5B mov ecx, [esp+0x28]
    c.eax = 0u;  // 005CFE5F xor eax, eax
    c.esi = 0u;  // 005CFE61 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 005CFE65 setnle al
    if (c.eax == c.ebp) goto loc_005CFEB1;  // 005CFE6A jz 0x005CFEB1
    c.esp = c.esp;  // 005CFE6C lea esp, [esp]
loc_005CFE70:
    if (c.esi < c.ecx) {  // 005CFE72 jnb 0x005CFE7D
        c.eax = R32(c.esp + 0x20u);  // 005CFE74 mov eax, [esp+0x20]
        c.eax = c.eax + c.esi * 4;  // 005CFE78 lea eax, [eax+esi*4]
        goto loc_005CFE95;  // 005CFE7B jmp 0x005CFE95
    }
    c.eax = c.esi + 0x1u;  // 005CFE7D lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 005CFE80 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 005CFE83 push ecx
    Push(c, c.eax);  // 005CFE84 push eax
    c.ecx = c.esp + 0x28u;  // 005CFE85 lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x005CFE8E);  // 005CFE89 call 0x00015A90
    c.edx = R32(c.esp + 0x20u);  // 005CFE8E mov edx, [esp+0x20]
    c.eax = c.edx + c.esi * 4;  // 005CFE92 lea eax, [edx+esi*4]
loc_005CFE95:
    c.eax = R32(c.eax);  // 005CFE95 mov eax, [eax]
    Push(c, c.eax);  // 005CFE97 push eax
    CallAt(c, R32(0x922568u), 0x005CFE9E);  // 005CFE98 call [0x00922568]
    c.ecx = R32(c.esp + 0x2Cu);  // 005CFE9E mov ecx, [esp+0x2C]
    c.esp = c.esp + 0x4u;  // 005CFEA2 add esp, 0x04
    c.esi = c.esi + 1u;  // 005CFEA5 inc esi
    c.eax = 0u;  // 005CFEA6 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 005CFEAA setl al
    if (c.eax != c.ebp) goto loc_005CFE70;  // 005CFEAF jnz 0x005CFE70
loc_005CFEB1:
    Push(c, 0x1u);  // 005CFEB1 push 0x01
    CallAt(c, 0x0011E540, 0x005CFEB8);  // 005CFEB3 call 0x0011E540
    c.eax = R32(c.esp + 0x1Cu);  // 005CFEB8 mov eax, [esp+0x1C]
    Push(c, c.eax);  // 005CFEBC push eax
    CallAt(c, R32(0x922568u), 0x005CFEC3);  // 005CFEBD call [0x00922568]
    c.eax = R32(0x921EBCu);  // 005CFEC3 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005CFEC8 add esp, 0x08
    if (c.eax != c.ebp) {  // 005CFECD jz 0x005CFED4
        c.ecx = c.eax + 0x4u;  // 005CFECF lea ecx, [eax+0x04]
        goto loc_005CFED6;  // 005CFED2 jmp 0x005CFED6
    }
    c.ecx = 0u;  // 005CFED4 xor ecx, ecx
loc_005CFED6:
    c.eax = 0xF11A9E12u;  // 005CFED6 mov eax, 0xF11A9E12
    Push(c, c.eax);  // 005CFEDB push eax
    Push(c, c.ecx);  // 005CFEDC push ecx
    c.ecx = R32(c.ecx);  // 005CFEDD mov ecx, [ecx]
    c.eax = c.esp;  // 005CFEDF mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005CFEE1 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 005CFEE5 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005CFEEC);  // 005CFEE7 call 0x0011E570
    c.edx = R32(0x921EBCu);  // 005CFEEC mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x88Cu);  // 005CFEF2 mov eax, [edx+0x88C]
    Push(c, c.eax);  // 005CFEF8 push eax
    c.ecx = c.esp + 0x68u;  // 005CFEF9 lea ecx, [esp+0x68]
    Push(c, c.ecx);  // 005CFEFD push ecx
    CallAt(c, R32(0x922B20u), 0x005CFF04);  // 005CFEFE call [0x00922B20]
    c.edx = R32(c.eax);  // 005CFF04 mov edx, [eax]
    LoadSS(c, 0, R32(0x922EB8u));  // 005CFF06 movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x54u, c.edx);  // 005CFF0E mov [esp+0x54], edx
    c.ecx = R32(c.eax + 0x4u);  // 005CFF12 mov ecx, [eax+0x04]
    W32(c.esp + 0x58u, c.ecx);  // 005CFF15 mov [esp+0x58], ecx
    c.edx = R32(c.eax + 0x8u);  // 005CFF19 mov edx, [eax+0x08]
    c.eax = R32(0x921EBCu);  // 005CFF1C mov eax, [0x00921EBC]
    c.ecx = c.esp + 0x48u;  // 005CFF21 lea ecx, [esp+0x48]
    W32(c.esp + 0x5Cu, c.edx);  // 005CFF25 mov [esp+0x5C], edx
    c.eax = R32(c.eax + 0x7F8u);  // 005CFF29 mov eax, [eax+0x7F8]
    Push(c, c.ecx);  // 005CFF2F push ecx
    Push(c, c.eax);  // 005CFF30 push eax
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 005CFF31 movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 005CFF37 movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 005CFF3D movss [esp+0x58], xmm0
    CallAt(c, R32(0x922524u), 0x005CFF49);  // 005CFF43 call [0x00922524]
    c.edx = R32(c.esp + 0x50u);  // 005CFF49 mov edx, [esp+0x50]
    c.eax = R32(c.esp + 0x54u);  // 005CFF4D mov eax, [esp+0x54]
    c.ecx = R32(c.esp + 0x58u);  // 005CFF51 mov ecx, [esp+0x58]
    W32(c.esp + 0x68u, c.edx);  // 005CFF55 mov [esp+0x68], edx
    c.edx = c.esp + 0x5Cu;  // 005CFF59 lea edx, [esp+0x5C]
    W32(c.esp + 0x6Cu, c.eax);  // 005CFF5D mov [esp+0x6C], eax
    Push(c, c.edx);  // 005CFF61 push edx
    c.eax = c.esp + 0x6Cu;  // 005CFF62 lea eax, [esp+0x6C]
    Push(c, c.eax);  // 005CFF66 push eax
    W32(c.esp + 0x78u, c.ecx);  // 005CFF67 mov [esp+0x78], ecx
    CallAt(c, R32(0x922268u), 0x005CFF71);  // 005CFF6B call [0x00922268]
    x87_push(c, double(F(0x83EF30u)));  // 005CFF71 fld [0x0083EF30]
    c.esp = c.esp + 0x20u;  // 005CFF77 add esp, 0x20
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 005CFF7A fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 005CFF7C fstp st0
    if (da > db) {  // 005CFF7E jbe 0x005CFFEB
        Push(c, c.ecx);  // 005CFF80 push ecx
        c.ecx = c.esp;  // 005CFF81 mov ecx, esp
        W32(c.esp + 0x14u, c.esp);  // 005CFF83 mov [esp+0x14], esp
        Push(c, 0x922E90u);  // 005CFF87 push 0x922E90
        CallAt(c, 0x0011D5E0, 0x005CFF91);  // 005CFF8C call 0x0011D5E0
        Push(c, c.ecx);  // 005CFF91 push ecx
        c.eax = c.esp;  // 005CFF92 mov eax, esp
        W32(c.eax, 0x1u);  // 005CFF94 mov dword ptr [eax], 0x01
        W32(c.esp + 0x18u, c.esp);  // 005CFF9A mov [esp+0x18], esp
        Push(c, c.ecx);  // 005CFF9E push ecx
        c.eax = c.esp;  // 005CFF9F mov eax, esp
        W32(c.eax, 0x1u);  // 005CFFA1 mov dword ptr [eax], 0x01
        W32(c.esp + 0x1Cu, c.esp);  // 005CFFA7 mov [esp+0x1C], esp
        Push(c, c.ecx);  // 005CFFAB push ecx
        c.eax = c.esp;  // 005CFFAC mov eax, esp
        W32(c.eax, c.ebx);  // 005CFFAE mov [eax], ebx
        W32(c.esp + 0x20u, c.esp);  // 005CFFB0 mov [esp+0x20], esp
        Push(c, c.ecx);  // 005CFFB4 push ecx
        c.eax = c.esp;  // 005CFFB5 mov eax, esp
        W32(c.eax, 0x1u);  // 005CFFB7 mov dword ptr [eax], 0x01
        W32(c.esp + 0x24u, c.esp);  // 005CFFBD mov [esp+0x24], esp
        Push(c, c.ecx);  // 005CFFC1 push ecx
        c.eax = c.esp;  // 005CFFC2 mov eax, esp
        W32(c.eax, 0x5u);  // 005CFFC4 mov dword ptr [eax], 0x05
        W32(c.esp + 0x28u, c.esp);  // 005CFFCA mov [esp+0x28], esp
        Push(c, c.ecx);  // 005CFFCE push ecx
        c.ecx = R32(0x921EBCu);  // 005CFFCF mov ecx, [0x00921EBC]
        c.edx = R32(c.ecx + 0x7F8u);  // 005CFFD5 mov edx, [ecx+0x7F8]
        c.eax = c.esp;  // 005CFFDB mov eax, esp
        W32(c.esp + 0x2Cu, c.esp);  // 005CFFDD mov [esp+0x2C], esp
        W32(c.eax, c.edx);  // 005CFFE1 mov [eax], edx
        CallAt(c, 0x00145000, 0x005CFFE8);  // 005CFFE3 call 0x00145000
        c.esp = c.esp + 0x1Cu;  // 005CFFE8 add esp, 0x1C
    }
    Push(c, 0x80B01Cu);  // 005CFFEB push 0x80B01C
    c.ecx = c.esp + 0x14u;  // 005CFFF0 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005CFFF9);  // 005CFFF4 call 0x0011EB50
    Push(c, c.ebp);  // 005CFFF9 push ebp
    Push(c, c.ebp);  // 005CFFFA push ebp
    Push(c, c.ebp);  // 005CFFFB push ebp
    c.eax = c.esp + 0x1Cu;  // 005CFFFC lea eax, [esp+0x1C]
    Push(c, c.eax);  // 005D0000 push eax
    Push(c, c.edi);  // 005D0001 push edi
    W8(c.esp + 0x84u, uint8_t(0x7u));  // 005D0002 mov byte ptr [esp+0x84], 0x07
    CallAt(c, R32(0x9221DCu), 0x005D0010);  // 005D000A call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005D0010 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005D0013 lea ecx, [esp+0x10]
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 005D0017 mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x005D0020);  // 005D001B call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 005D0020 mov ecx, [esp+0x14]
    Push(c, c.ecx);  // 005D0024 push ecx
    CallAt(c, R32(0x9221ECu), 0x005D002B);  // 005D0025 call [0x009221EC]
    c.esp = c.esp + 0x4u;  // 005D002B add esp, 0x04
    Push(c, 0x80B050u);  // 005D002E push 0x80B050
    c.ecx = c.esp + 0x14u;  // 005D0033 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005D003C);  // 005D0037 call 0x0011EB50
    Push(c, c.ebp);  // 005D003C push ebp
    Push(c, c.ebp);  // 005D003D push ebp
    Push(c, c.ebp);  // 005D003E push ebp
    c.edx = c.esp + 0x1Cu;  // 005D003F lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005D0043 push edx
    Push(c, c.edi);  // 005D0044 push edi
    W8(c.esp + 0x84u, uint8_t(0x8u));  // 005D0045 mov byte ptr [esp+0x84], 0x08
    CallAt(c, R32(0x9221DCu), 0x005D0053);  // 005D004D call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005D0053 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005D0056 lea ecx, [esp+0x10]
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 005D005A mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x005D0063);  // 005D005E call 0x0011D640
    Push(c, 0x80B000u);  // 005D0063 push 0x80B000
    c.ecx = c.esp + 0x14u;  // 005D0068 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005D0071);  // 005D006C call 0x0011EB50
    Push(c, c.ebp);  // 005D0071 push ebp
    Push(c, c.ebp);  // 005D0072 push ebp
    Push(c, c.ebp);  // 005D0073 push ebp
    c.eax = c.esp + 0x1Cu;  // 005D0074 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 005D0078 push eax
    Push(c, c.edi);  // 005D0079 push edi
    W8(c.esp + 0x84u, uint8_t(0x9u));  // 005D007A mov byte ptr [esp+0x84], 0x09
    CallAt(c, R32(0x9221DCu), 0x005D0088);  // 005D0082 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005D0088 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005D008B lea ecx, [esp+0x10]
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 005D008F mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x005D0098);  // 005D0093 call 0x0011D640
    Push(c, 0x80AFE0u);  // 005D0098 push 0x80AFE0
    c.ecx = c.esp + 0x14u;  // 005D009D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005D00A6);  // 005D00A1 call 0x0011EB50
    Push(c, c.ebp);  // 005D00A6 push ebp
    c.ecx = c.esp + 0x30u;  // 005D00A7 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 005D00AB push ecx
    c.eax = 0x2D36ED4Eu;  // 005D00AC mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 005D00B1 push eax
    c.edx = c.esp + 0x1Cu;  // 005D00B2 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005D00B6 push edx
    W8(c.esp + 0x80u, uint8_t(0xAu));  // 005D00B7 mov byte ptr [esp+0x80], 0x0A
    CallAt(c, 0x0011F5D0, 0x005D00C4);  // 005D00BF call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005D00C4 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005D00C7 lea ecx, [esp+0x10]
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 005D00CB mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x005D00D4);  // 005D00CF call 0x0011D640
    c.eax = R32(c.esp + 0x34u);  // 005D00D4 mov eax, [esp+0x34]
    c.ecx = 0u;  // 005D00D8 xor ecx, ecx
    c.esi = 0u;  // 005D00DA xor esi, esi
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebp)) ? 1u : 0u);  // 005D00DE setnle cl
    if (c.ecx == c.ebp) goto loc_005D0126;  // 005D00E3 jz 0x005D0126
loc_005D00E5:
    if (c.esi < c.eax) {  // 005D00E7 jnb 0x005D00F2
        c.eax = R32(c.esp + 0x2Cu);  // 005D00E9 mov eax, [esp+0x2C]
        c.eax = c.eax + c.esi * 4;  // 005D00ED lea eax, [eax+esi*4]
        goto loc_005D010A;  // 005D00F0 jmp 0x005D010A
    }
    c.eax = c.esi + 0x1u;  // 005D00F2 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 005D00F5 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 005D00F8 push ecx
    Push(c, c.eax);  // 005D00F9 push eax
    c.ecx = c.esp + 0x34u;  // 005D00FA lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x005D0103);  // 005D00FE call 0x00015A90
    c.edx = R32(c.esp + 0x2Cu);  // 005D0103 mov edx, [esp+0x2C]
    c.eax = c.edx + c.esi * 4;  // 005D0107 lea eax, [edx+esi*4]
loc_005D010A:
    c.eax = R32(c.eax);  // 005D010A mov eax, [eax]
    Push(c, c.eax);  // 005D010C push eax
    CallAt(c, R32(0x922568u), 0x005D0113);  // 005D010D call [0x00922568]
    c.eax = R32(c.esp + 0x38u);  // 005D0113 mov eax, [esp+0x38]
    c.esp = c.esp + 0x4u;  // 005D0117 add esp, 0x04
    c.esi = c.esi + 1u;  // 005D011A inc esi
    c.ecx = 0u;  // 005D011B xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 005D011F setl cl
    if (c.ecx != c.ebp) goto loc_005D00E5;  // 005D0124 jnz 0x005D00E5
loc_005D0126:
    Push(c, 0x80B02Cu);  // 005D0126 push 0x80B02C
    c.ecx = c.esp + 0x18u;  // 005D012B lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005D0134);  // 005D012F call 0x0011EB50
    Push(c, c.ebp);  // 005D0134 push ebp
    c.ecx = c.esp + 0x24u;  // 005D0135 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 005D0139 push ecx
    c.eax = 0x2D36ED4Eu;  // 005D013A mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 005D013F push eax
    c.edx = c.esp + 0x20u;  // 005D0140 lea edx, [esp+0x20]
    Push(c, c.edx);  // 005D0144 push edx
    W8(c.esp + 0x80u, uint8_t(0xBu));  // 005D0145 mov byte ptr [esp+0x80], 0x0B
    CallAt(c, 0x0011F5D0, 0x005D0152);  // 005D014D call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005D0152 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 005D0155 lea ecx, [esp+0x14]
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 005D0159 mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x005D0162);  // 005D015D call 0x0011D640
    c.eax = R32(c.esp + 0x28u);  // 005D0162 mov eax, [esp+0x28]
    c.ecx = 0u;  // 005D0166 xor ecx, ecx
    c.esi = 0u;  // 005D0168 xor esi, esi
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebp)) ? 1u : 0u);  // 005D016C setnle cl
    if (c.ecx == c.ebp) goto loc_005D01B4;  // 005D0171 jz 0x005D01B4
loc_005D0173:
    if (c.esi < c.eax) {  // 005D0175 jnb 0x005D0180
        c.eax = R32(c.esp + 0x20u);  // 005D0177 mov eax, [esp+0x20]
        c.eax = c.eax + c.esi * 4;  // 005D017B lea eax, [eax+esi*4]
        goto loc_005D0198;  // 005D017E jmp 0x005D0198
    }
    c.eax = c.esi + 0x1u;  // 005D0180 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 005D0183 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 005D0186 push ecx
    Push(c, c.eax);  // 005D0187 push eax
    c.ecx = c.esp + 0x28u;  // 005D0188 lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x005D0191);  // 005D018C call 0x00015A90
    c.edx = R32(c.esp + 0x20u);  // 005D0191 mov edx, [esp+0x20]
    c.eax = c.edx + c.esi * 4;  // 005D0195 lea eax, [edx+esi*4]
loc_005D0198:
    c.eax = R32(c.eax);  // 005D0198 mov eax, [eax]
    Push(c, c.eax);  // 005D019A push eax
    CallAt(c, R32(0x922564u), 0x005D01A1);  // 005D019B call [0x00922564]
    c.eax = R32(c.esp + 0x2Cu);  // 005D01A1 mov eax, [esp+0x2C]
    c.esp = c.esp + 0x4u;  // 005D01A5 add esp, 0x04
    c.esi = c.esi + 1u;  // 005D01A8 inc esi
    c.ecx = 0u;  // 005D01A9 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 005D01AD setl cl
    if (c.ecx != c.ebp) goto loc_005D0173;  // 005D01B2 jnz 0x005D0173
loc_005D01B4:
    c.eax = R32(c.esp + 0x18u);  // 005D01B4 mov eax, [esp+0x18]
    Push(c, c.eax);  // 005D01B8 push eax
    CallAt(c, R32(0x922564u), 0x005D01BF);  // 005D01B9 call [0x00922564]
    c.esi = R32(c.esp + 0x20u);  // 005D01BF mov esi, [esp+0x20]
    Push(c, c.esi);  // 005D01C3 push esi
    CallAt(c, R32(0x922574u), 0x005D01CA);  // 005D01C4 call [0x00922574]
    Push(c, c.ebp);  // 005D01CA push ebp
    CallAt(c, 0x0011E540, 0x005D01D0);  // 005D01CB call 0x0011E540
    Push(c, c.esi);  // 005D01D0 push esi
    CallAt(c, R32(0x922540u), 0x005D01D7);  // 005D01D1 call [0x00922540]
    c.eax = R32(c.esp + 0x30u);  // 005D01D7 mov eax, [esp+0x30]
    c.esp = c.esp + 0x10u;  // 005D01DB add esp, 0x10
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x70u, uint8_t(0x1u));  // 005D01E0 mov byte ptr [esp+0x70], 0x01
    if (ua != ub) {  // 005D01E5 jz 0x005D01F0
        Push(c, c.eax);  // 005D01E7 push eax
        CallAt(c, 0x002F5E10, 0x005D01ED);  // 005D01E8 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005D01ED add esp, 0x04
    }
    c.eax = R32(c.esp + 0x2Cu);  // 005D01F0 mov eax, [esp+0x2C]
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x70u, 0xFFFFFFFFu);  // 005D01F6 mov dword ptr [esp+0x70], 0xFFFFFFFF
    if (ua != ub) {  // 005D01FE jz 0x005D0209
        Push(c, c.eax);  // 005D0200 push eax
        CallAt(c, 0x002F5E10, 0x005D0206);  // 005D0201 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005D0206 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x68u);  // 005D0209 mov ecx, [esp+0x68]
    c.edi = Pop(c);  // 005D020D pop edi
    c.esi = Pop(c);  // 005D020E pop esi
    c.ebp = Pop(c);  // 005D020F pop ebp
    W32(c.fs_base, c.ecx);  // 005D0210 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005D0217 pop ebx
    c.esp = c.esp + 0x64u;  // 005D0218 add esp, 0x64
    return Ret(c);  // 005D021B ret
}

// BroLvl_gela_Event6GliderCrash (005D0340): calls BroLvl_gela_WaitTriggerOff ("trig_evnt06_vista_plane"), BroLvl_gela_FindZoneAndWait_WaitOnObject_5BD800 ("gela_dyn_vehicles2"), the script interface's GScr_SpawnVehicle ("Glider", "ent_event06_planecrash", "p_sta_sicily_v_waco_glider01"), the script interface's GScr_GetVehicleNode ("targetname", "path_event06_planecrash"), the script interface's GScr_Vehicle_AttachPath, the script interface's GScr_Vehicle_StartPath, the script interface's GScr_Vehicle_SetSpeed, the script interface's ScrEnt_GetOrigin ("script_origin"), the script interface's GScr_Spawn, the script interface's GScr_LinkToTagWithOffset, the script interface's ScrEnt_GetOrigin ("script_origin"), the script interface's GScr_Spawn, the script interface's GScr_LinkToTagWithOffset, Scr_WaitFrames, the script interface's GScr_PlaySound ("fire_nosmk_a150_xxlg_a") (2 times), the script interface's GScr_PlaySound ("Gel_Glider_Burning"), the script interface's GScr_PlayLoopSound ("Gel_Glider_Burning"), Scr_WaitTill, Scr_WaitFrames, the script interface's GScr_GetVehicleNode ("targetname", "jl291"), the script interface's GScr_Vehicle_SetWaitNode, ScrWait_NotifyName ("reached_wait_node"), the script interface's GScr_StopSound, BroLvl_gela_MineExplosion, Scr_WaitFrames, the script interface's GScr_GetVehicleNode ("targetname", "jl293"), the script interface's GScr_Vehicle_SetWaitNode, ScrWait_NotifyName ("reached_wait_node"), BroLvl_gela_MineExplosion, Scr_Wait, BroLvl_gela_MineExplosion, ScrCall_SendGameMessageBoldCStr_GELA ("Plane on fire, trailing smoke, flies over the head of the player."), ScrCall_SendGameMessageBoldCStr_GELA ("<Squadmate> - Check that out! <points>"), Scr_Wait, ScrCall_SendGameMessageBoldCStr_GELA ("<Squadmate> moves barraced out of the way."), Scr_GetEntArray ("event6_side_battle"), DynArray_Resize, the script interface's GScr_Delete, ScrWait_NotifyName ("reached_end_node"), the script interface's Scr_QueueNotify, Scr_Wait, the script interface's GScr_Delete (3 times), Scr_Free (notify hashes 0xFFFFFFFF, 0x461C4000, 0x42960000, 0x25635B90, 0x3E4CCCCD, 0x3F800000, 0x3D470ED5, 0x40A00000); sets to 1 the bytes +0x58, +0x54 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_gela_Event6GliderCrash(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 005D0340 push 0xFFFFFFFF
    Push(c, 0x3503D1u);  // 005D0342 push 0x3503D1
    c.eax = R32(c.fs_base);  // 005D0347 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005D034D push eax
    W32(c.fs_base, c.esp);  // 005D034E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x3Cu;  // 005D0355 sub esp, 0x3C
    Push(c, c.ebx);  // 005D0358 push ebx
    Push(c, c.ebp);  // 005D0359 push ebp
    Push(c, c.esi);  // 005D035A push esi
    Push(c, c.edi);  // 005D035B push edi
    Push(c, c.ecx);  // 005D035C push ecx
    c.ecx = c.esp;  // 005D035D mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 005D035F mov [esp+0x28], esp
    Push(c, 0x80B1E0u);  // 005D0363 push 0x80B1E0
    CallAt(c, 0x0011EB50, 0x005D036D);  // 005D0368 call 0x0011EB50
    CallAt(c, 0x005BD600, 0x005D0372);  // 005D036D call 0x005BD600
    c.ecx = c.esp;  // 005D0372 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 005D0374 mov [esp+0x28], esp
    Push(c, 0x808F34u);  // 005D0378 push 0x808F34
    CallAt(c, 0x0011EB50, 0x005D0382);  // 005D037D call 0x0011EB50
    CallAt(c, 0x005BD800, 0x005D0387);  // 005D0382 call 0x005BD800
    c.esp = c.esp + 0x4u;  // 005D0387 add esp, 0x04
    Push(c, 0x809578u);  // 005D038A push 0x809578
    c.ecx = c.esp + 0x1Cu;  // 005D038F lea ecx, [esp+0x1C]
    c.esi = c.eax;  // 005D0393 mov esi, eax
    CallAt(c, 0x0011EB50, 0x005D039A);  // 005D0395 call 0x0011EB50
    Push(c, 0x80B1C8u);  // 005D039A push 0x80B1C8
    c.ecx = c.esp + 0x18u;  // 005D039F lea ecx, [esp+0x18]
    W32(c.esp + 0x58u, 0x0u);  // 005D03A3 mov dword ptr [esp+0x58], 0x00
    CallAt(c, 0x0011EB50, 0x005D03B0);  // 005D03AB call 0x0011EB50
    Push(c, 0x80904Cu);  // 005D03B0 push 0x80904C
    c.ecx = c.esp + 0x14u;  // 005D03B5 lea ecx, [esp+0x14]
    W8(c.esp + 0x58u, uint8_t(0x1u));  // 005D03B9 mov byte ptr [esp+0x58], 0x01
    CallAt(c, 0x0011EB50, 0x005D03C3);  // 005D03BE call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 005D03C3 xorps xmm0, xmm0
    Push(c, c.esi);  // 005D03C6 push esi
    c.eax = c.esp + 0x38u;  // 005D03C7 lea eax, [esp+0x38]
    Push(c, c.eax);  // 005D03CB push eax
    c.ecx = c.esp + 0x48u;  // 005D03CC lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 005D03D0 push ecx
    c.edx = c.esp + 0x24u;  // 005D03D1 lea edx, [esp+0x24]
    Push(c, c.edx);  // 005D03D5 push edx
    c.eax = c.esp + 0x24u;  // 005D03D6 lea eax, [esp+0x24]
    Push(c, c.eax);  // 005D03DA push eax
    c.ecx = c.esp + 0x24u;  // 005D03DB lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 005D03DF push ecx
    W8(c.esp + 0x6Cu, uint8_t(0x2u));  // 005D03E0 mov byte ptr [esp+0x6C], 0x02
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 005D03E5 movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 005D03EB movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 005D03F1 movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 005D03F7 movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 005D03FD movss [esp+0x5C], xmm0
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 005D0403 movss [esp+0x60], xmm0
    CallAt(c, R32(0x9222FCu), 0x005D040F);  // 005D0409 call [0x009222FC]
    c.esp = c.esp + 0x18u;  // 005D040F add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 005D0412 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 005D0416 mov esi, eax
    W8(c.esp + 0x54u, uint8_t(0x1u));  // 005D0418 mov byte ptr [esp+0x54], 0x01
    CallAt(c, 0x0011D640, 0x005D0422);  // 005D041D call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 005D0422 lea ecx, [esp+0x14]
    W8(c.esp + 0x54u, uint8_t(0x0u));  // 005D0426 mov byte ptr [esp+0x54], 0x00
    CallAt(c, 0x0011D640, 0x005D0430);  // 005D042B call 0x0011D640
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 005D0430 or ebp, 0xFFFFFFFF
    c.ecx = c.esp + 0x18u;  // 005D0433 lea ecx, [esp+0x18]
    W32(c.esp + 0x54u, c.ebp);  // 005D0437 mov [esp+0x54], ebp
    CallAt(c, 0x0011D640, 0x005D0440);  // 005D043B call 0x0011D640
    Push(c, 0x82DDA8u);  // 005D0440 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 005D0445 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005D044E);  // 005D0449 call 0x0011EB50
    c.ebx = 0x3u;  // 005D044E mov ebx, 0x03
    Push(c, 0x80B1B0u);  // 005D0453 push 0x80B1B0
    c.ecx = c.esp + 0x1Cu;  // 005D0458 lea ecx, [esp+0x1C]
    W32(c.esp + 0x58u, c.ebx);  // 005D045C mov [esp+0x58], ebx
    CallAt(c, 0x0011EB50, 0x005D0465);  // 005D0460 call 0x0011EB50
    Push(c, 0x0u);  // 005D0465 push 0x00
    Push(c, 0x0u);  // 005D0467 push 0x00
    c.edx = c.esp + 0x1Cu;  // 005D0469 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005D046D push edx
    c.eax = c.esp + 0x24u;  // 005D046E lea eax, [esp+0x24]
    Push(c, c.eax);  // 005D0472 push eax
    W8(c.esp + 0x64u, uint8_t(0x4u));  // 005D0473 mov byte ptr [esp+0x64], 0x04
    CallAt(c, R32(0x9221D0u), 0x005D047E);  // 005D0478 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 005D047E add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 005D0481 lea ecx, [esp+0x18]
    W32(c.esp + 0x20u, c.eax);  // 005D0485 mov [esp+0x20], eax
    W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 005D0489 mov byte ptr [esp+0x54], bl
    CallAt(c, 0x0011D640, 0x005D0492);  // 005D048D call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 005D0492 lea ecx, [esp+0x14]
    W32(c.esp + 0x54u, c.ebp);  // 005D0496 mov [esp+0x54], ebp
    CallAt(c, 0x0011D640, 0x005D049F);  // 005D049A call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 005D049F lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 005D04A3 push ecx
    Push(c, c.esi);  // 005D04A4 push esi
    CallAt(c, R32(0x92287Cu), 0x005D04AB);  // 005D04A5 call [0x0092287C]
    Push(c, c.esi);  // 005D04AB push esi
    CallAt(c, R32(0x922880u), 0x005D04B2);  // 005D04AC call [0x00922880]
    Push(c, 0x461C4000u);  // 005D04B2 push 0x461C4000
    Push(c, 0x42960000u);  // 005D04B7 push 0x42960000
    Push(c, c.esi);  // 005D04BC push esi
    CallAt(c, R32(0x922890u), 0x005D04C3);  // 005D04BD call [0x00922890]
    c.esp = c.esp + 0x18u;  // 005D04C3 add esp, 0x18
    Push(c, 0x83AB88u);  // 005D04C6 push 0x83AB88
    c.ecx = c.esp + 0x1Cu;  // 005D04CB lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x005D04D4);  // 005D04CF call 0x0011EB50
    c.edx = c.esp + 0x34u;  // 005D04D4 lea edx, [esp+0x34]
    Push(c, c.esi);  // 005D04D8 push esi
    Push(c, c.edx);  // 005D04D9 push edx
    W32(c.esp + 0x5Cu, 0x5u);  // 005D04DA mov dword ptr [esp+0x5C], 0x05
    CallAt(c, R32(0x922B20u), 0x005D04E8);  // 005D04E2 call [0x00922B20]
    c.ecx = R32(c.eax);  // 005D04E8 mov ecx, [eax]
    W32(c.esp + 0x48u, c.ecx);  // 005D04EA mov [esp+0x48], ecx
    c.edx = R32(c.eax + 0x4u);  // 005D04EE mov edx, [eax+0x04]
    W32(c.esp + 0x4Cu, c.edx);  // 005D04F1 mov [esp+0x4C], edx
    c.eax = R32(c.eax + 0x8u);  // 005D04F5 mov eax, [eax+0x08]
    Push(c, 0x0u);  // 005D04F8 push 0x00
    c.ecx = c.esp + 0x4Cu;  // 005D04FA lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 005D04FE push ecx
    c.edx = c.esp + 0x28u;  // 005D04FF lea edx, [esp+0x28]
    Push(c, c.edx);  // 005D0503 push edx
    W32(c.esp + 0x5Cu, c.eax);  // 005D0504 mov [esp+0x5C], eax
    CallAt(c, R32(0x9222F0u), 0x005D050E);  // 005D0508 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 005D050E add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 005D0511 lea ecx, [esp+0x18]
    c.ebx = c.eax;  // 005D0515 mov ebx, eax
    W32(c.esp + 0x54u, c.ebp);  // 005D0517 mov [esp+0x54], ebp
    CallAt(c, 0x0011D640, 0x005D0520);  // 005D051B call 0x0011D640
    c.xmm[0] = X86Xmm{};  // 005D0520 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x802C64u));  // 005D0523 movss xmm1, dword ptr [0x00802C64]
    Push(c, 0x0u);  // 005D052B push 0x00
    c.eax = c.esp + 0x44u;  // 005D052D lea eax, [esp+0x44]
    Push(c, c.eax);  // 005D0531 push eax
    c.ecx = c.esp + 0x3Cu;  // 005D0532 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 005D0536 push ecx
    Push(c, 0x922E90u);  // 005D0537 push 0x922E90
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 005D053C movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 005D0542 movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 005D0548 movss [esp+0x58], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 005D054E movss [esp+0x48], xmm0
    LoadSS(c, 0, R32(0x83EC30u));  // 005D0554 movss xmm0, dword ptr [0x0083EC30]
    Push(c, c.esi);  // 005D055C push esi
    Push(c, c.ebx);  // 005D055D push ebx
    W32(c.esp + 0x4Cu, c.xmm[1].u[0]);  // 005D055E movss [esp+0x4C], xmm1
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 005D0564 movss [esp+0x54], xmm0
    CallAt(c, R32(0x9224F4u), 0x005D0570);  // 005D056A call [0x009224F4]
    c.esp = c.esp + 0x18u;  // 005D0570 add esp, 0x18
    Push(c, 0x83AB88u);  // 005D0573 push 0x83AB88
    c.ecx = c.esp + 0x1Cu;  // 005D0578 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x005D0581);  // 005D057C call 0x0011EB50
    c.edx = c.esp + 0x34u;  // 005D0581 lea edx, [esp+0x34]
    Push(c, c.esi);  // 005D0585 push esi
    Push(c, c.edx);  // 005D0586 push edx
    W32(c.esp + 0x5Cu, 0x6u);  // 005D0587 mov dword ptr [esp+0x5C], 0x06
    CallAt(c, R32(0x922B20u), 0x005D0595);  // 005D058F call [0x00922B20]
    c.ecx = R32(c.eax);  // 005D0595 mov ecx, [eax]
    W32(c.esp + 0x48u, c.ecx);  // 005D0597 mov [esp+0x48], ecx
    c.edx = R32(c.eax + 0x4u);  // 005D059B mov edx, [eax+0x04]
    W32(c.esp + 0x4Cu, c.edx);  // 005D059E mov [esp+0x4C], edx
    c.eax = R32(c.eax + 0x8u);  // 005D05A2 mov eax, [eax+0x08]
    W32(c.esp + 0x50u, c.eax);  // 005D05A5 mov [esp+0x50], eax
    Push(c, 0x0u);  // 005D05A9 push 0x00
    c.ecx = c.esp + 0x4Cu;  // 005D05AB lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 005D05AF push ecx
    c.edx = c.esp + 0x28u;  // 005D05B0 lea edx, [esp+0x28]
    Push(c, c.edx);  // 005D05B4 push edx
    CallAt(c, R32(0x9222F0u), 0x005D05BB);  // 005D05B5 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 005D05BB add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 005D05BE lea ecx, [esp+0x18]
    c.edi = c.eax;  // 005D05C2 mov edi, eax
    W32(c.esp + 0x54u, c.ebp);  // 005D05C4 mov [esp+0x54], ebp
    CallAt(c, 0x0011D640, 0x005D05CD);  // 005D05C8 call 0x0011D640
    c.xmm[0] = X86Xmm{};  // 005D05CD xorps xmm0, xmm0
    Push(c, 0x0u);  // 005D05D0 push 0x00
    c.eax = c.esp + 0x44u;  // 005D05D2 lea eax, [esp+0x44]
    Push(c, c.eax);  // 005D05D6 push eax
    c.ecx = c.esp + 0x3Cu;  // 005D05D7 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 005D05DB push ecx
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 005D05DC movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 005D05E2 movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 005D05E8 movss [esp+0x54], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 005D05EE movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x83F11Cu));  // 005D05F4 movss xmm0, dword ptr [0x0083F11C]
    Push(c, 0x922E90u);  // 005D05FC push 0x922E90
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 005D0601 movss [esp+0x48], xmm0
    LoadSS(c, 0, R32(0x83EC30u));  // 005D0607 movss xmm0, dword ptr [0x0083EC30]
    Push(c, c.esi);  // 005D060F push esi
    Push(c, c.edi);  // 005D0610 push edi
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 005D0611 movss [esp+0x54], xmm0
    CallAt(c, R32(0x9224F4u), 0x005D061D);  // 005D0617 call [0x009224F4]
    Push(c, 0x1u);  // 005D061D push 0x01
    CallAt(c, 0x0011E540, 0x005D0624);  // 005D061F call 0x0011E540
    c.esp = c.esp + 0x1Cu;  // 005D0624 add esp, 0x1C
    Push(c, 0x80B198u);  // 005D0627 push 0x80B198
    c.ecx = c.esp + 0x1Cu;  // 005D062C lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x005D0635);  // 005D0630 call 0x0011EB50
    Push(c, 0x0u);  // 005D0635 push 0x00
    Push(c, 0x0u);  // 005D0637 push 0x00
    Push(c, 0x0u);  // 005D0639 push 0x00
    c.edx = c.esp + 0x24u;  // 005D063B lea edx, [esp+0x24]
    Push(c, c.edx);  // 005D063F push edx
    Push(c, c.ebx);  // 005D0640 push ebx
    W32(c.esp + 0x68u, 0x7u);  // 005D0641 mov dword ptr [esp+0x68], 0x07
    CallAt(c, R32(0x9221DCu), 0x005D064F);  // 005D0649 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005D064F add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 005D0652 lea ecx, [esp+0x18]
    W32(c.esp + 0x54u, c.ebp);  // 005D0656 mov [esp+0x54], ebp
    CallAt(c, 0x0011D640, 0x005D065F);  // 005D065A call 0x0011D640
    Push(c, 0x80B198u);  // 005D065F push 0x80B198
    c.ecx = c.esp + 0x1Cu;  // 005D0664 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x005D066D);  // 005D0668 call 0x0011EB50
    Push(c, 0x0u);  // 005D066D push 0x00
    Push(c, 0x0u);  // 005D066F push 0x00
    Push(c, 0x0u);  // 005D0671 push 0x00
    c.eax = c.esp + 0x24u;  // 005D0673 lea eax, [esp+0x24]
    Push(c, c.eax);  // 005D0677 push eax
    Push(c, c.edi);  // 005D0678 push edi
    W32(c.esp + 0x68u, 0x8u);  // 005D0679 mov dword ptr [esp+0x68], 0x08
    CallAt(c, R32(0x9221DCu), 0x005D0687);  // 005D0681 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005D0687 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 005D068A lea ecx, [esp+0x18]
    W32(c.esp + 0x54u, c.ebp);  // 005D068E mov [esp+0x54], ebp
    CallAt(c, 0x0011D640, 0x005D0697);  // 005D0692 call 0x0011D640
    Push(c, 0x80B184u);  // 005D0697 push 0x80B184
    c.ecx = c.esp + 0x1Cu;  // 005D069C lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x005D06A5);  // 005D06A0 call 0x0011EB50
    Push(c, 0x0u);  // 005D06A5 push 0x00
    Push(c, 0x0u);  // 005D06A7 push 0x00
    Push(c, 0x0u);  // 005D06A9 push 0x00
    c.ecx = c.esp + 0x24u;  // 005D06AB lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 005D06AF push ecx
    Push(c, c.edi);  // 005D06B0 push edi
    W32(c.esp + 0x68u, 0x9u);  // 005D06B1 mov dword ptr [esp+0x68], 0x09
    CallAt(c, R32(0x9221DCu), 0x005D06BF);  // 005D06B9 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005D06BF add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 005D06C2 lea ecx, [esp+0x18]
    W32(c.esp + 0x54u, c.ebp);  // 005D06C6 mov [esp+0x54], ebp
    CallAt(c, 0x0011D640, 0x005D06CF);  // 005D06CA call 0x0011D640
    Push(c, 0x80B184u);  // 005D06CF push 0x80B184
    c.ecx = c.esp + 0x1Cu;  // 005D06D4 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x005D06DD);  // 005D06D8 call 0x0011EB50
    Push(c, 0x0u);  // 005D06DD push 0x00
    Push(c, 0x0u);  // 005D06DF push 0x00
    Push(c, 0x25635B90u);  // 005D06E1 push 0x25635B90
    c.edx = c.esp + 0x24u;  // 005D06E6 lea edx, [esp+0x24]
    Push(c, c.edx);  // 005D06EA push edx
    Push(c, c.edi);  // 005D06EB push edi
    W32(c.esp + 0x68u, 0xAu);  // 005D06EC mov dword ptr [esp+0x68], 0x0A
    CallAt(c, R32(0x9221E4u), 0x005D06FA);  // 005D06F4 call [0x009221E4]
    c.esp = c.esp + 0x14u;  // 005D06FA add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 005D06FD lea ecx, [esp+0x18]
    W32(c.esp + 0x24u, c.eax);  // 005D0701 mov [esp+0x24], eax
    W32(c.esp + 0x54u, c.ebp);  // 005D0705 mov [esp+0x54], ebp
    CallAt(c, 0x0011D640, 0x005D070E);  // 005D0709 call 0x0011D640
    c.eax = 0x25635B90u;  // 005D070E mov eax, 0x25635B90
    Push(c, c.eax);  // 005D0713 push eax
    Push(c, c.ecx);  // 005D0714 push ecx
    c.eax = c.esp;  // 005D0715 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 005D0717 mov [esp+0x20], esp
    W32(c.eax, c.edi);  // 005D071B mov [eax], edi
    CallAt(c, 0x0011E570, 0x005D0722);  // 005D071D call 0x0011E570
    Push(c, 0x1u);  // 005D0722 push 0x01
    CallAt(c, 0x0011E540, 0x005D0729);  // 005D0724 call 0x0011E540
    c.esp = c.esp + 0xCu;  // 005D0729 add esp, 0x0C
    Push(c, 0x82DDA8u);  // 005D072C push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 005D0731 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005D073A);  // 005D0735 call 0x0011EB50
    Push(c, 0x80B17Cu);  // 005D073A push 0x80B17C
    c.ecx = c.esp + 0x1Cu;  // 005D073F lea ecx, [esp+0x1C]
    W32(c.esp + 0x58u, 0xBu);  // 005D0743 mov dword ptr [esp+0x58], 0x0B
    CallAt(c, 0x0011EB50, 0x005D0750);  // 005D074B call 0x0011EB50
    Push(c, 0x0u);  // 005D0750 push 0x00
    Push(c, 0x0u);  // 005D0752 push 0x00
    c.eax = c.esp + 0x1Cu;  // 005D0754 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 005D0758 push eax
    c.ecx = c.esp + 0x24u;  // 005D0759 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 005D075D push ecx
    W8(c.esp + 0x64u, uint8_t(0xCu));  // 005D075E mov byte ptr [esp+0x64], 0x0C
    CallAt(c, R32(0x9221D0u), 0x005D0769);  // 005D0763 call [0x009221D0]
    c.edx = c.esp + 0x20u;  // 005D0769 lea edx, [esp+0x20]
    Push(c, c.edx);  // 005D076D push edx
    Push(c, c.esi);  // 005D076E push esi
    W32(c.esp + 0x28u, c.eax);  // 005D076F mov [esp+0x28], eax
    CallAt(c, R32(0x922888u), 0x005D0779);  // 005D0773 call [0x00922888]
    c.esp = c.esp + 0x18u;  // 005D0779 add esp, 0x18
    c.ecx = c.esp + 0x18u;  // 005D077C lea ecx, [esp+0x18]
    W8(c.esp + 0x54u, uint8_t(0xBu));  // 005D0780 mov byte ptr [esp+0x54], 0x0B
    CallAt(c, 0x0011D640, 0x005D078A);  // 005D0785 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 005D078A lea ecx, [esp+0x14]
    W32(c.esp + 0x54u, c.ebp);  // 005D078E mov [esp+0x54], ebp
    CallAt(c, 0x0011D640, 0x005D0797);  // 005D0792 call 0x0011D640
    Push(c, 0x83ABE8u);  // 005D0797 push 0x83ABE8
    Push(c, c.ecx);  // 005D079C push ecx
    c.eax = c.esp;  // 005D079D mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 005D079F mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 005D07A3 mov [eax], esi
    CallAt(c, 0x0011E750, 0x005D07AA);  // 005D07A5 call 0x0011E750
    c.eax = R32(c.esp + 0x2Cu);  // 005D07AA mov eax, [esp+0x2C]
    Push(c, c.eax);  // 005D07AE push eax
    CallAt(c, R32(0x9221ECu), 0x005D07B5);  // 005D07AF call [0x009221EC]
    c.esp = c.esp + 0x8u;  // 005D07B5 add esp, 0x08
    c.eax = c.esp;  // 005D07B8 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 005D07BA mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 005D07BE mov [eax], esi
    CallAt(c, 0x005C0A40, 0x005D07C5);  // 005D07C0 call 0x005C0A40
    Push(c, 0x1u);  // 005D07C5 push 0x01
    CallAt(c, 0x0011E540, 0x005D07CC);  // 005D07C7 call 0x0011E540
    c.esp = c.esp + 0x8u;  // 005D07CC add esp, 0x08
    Push(c, 0x82DDA8u);  // 005D07CF push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 005D07D4 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005D07DD);  // 005D07D8 call 0x0011EB50
    Push(c, 0x80B174u);  // 005D07DD push 0x80B174
    c.ecx = c.esp + 0x1Cu;  // 005D07E2 lea ecx, [esp+0x1C]
    W32(c.esp + 0x58u, 0xDu);  // 005D07E6 mov dword ptr [esp+0x58], 0x0D
    CallAt(c, 0x0011EB50, 0x005D07F3);  // 005D07EE call 0x0011EB50
    W8(c.esp + 0x54u, uint8_t(0xEu));  // 005D07F3 mov byte ptr [esp+0x54], 0x0E
    Push(c, 0x0u);  // 005D07F8 push 0x00
    Push(c, 0x0u);  // 005D07FA push 0x00
    c.ecx = c.esp + 0x1Cu;  // 005D07FC lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005D0800 push ecx
    c.edx = c.esp + 0x24u;  // 005D0801 lea edx, [esp+0x24]
    Push(c, c.edx);  // 005D0805 push edx
    CallAt(c, R32(0x9221D0u), 0x005D080C);  // 005D0806 call [0x009221D0]
    W32(c.esp + 0x34u, c.eax);  // 005D080C mov [esp+0x34], eax
    c.eax = c.esp + 0x34u;  // 005D0810 lea eax, [esp+0x34]
    Push(c, c.eax);  // 005D0814 push eax
    Push(c, c.esi);  // 005D0815 push esi
    CallAt(c, R32(0x922888u), 0x005D081C);  // 005D0816 call [0x00922888]
    c.esp = c.esp + 0x18u;  // 005D081C add esp, 0x18
    c.ecx = c.esp + 0x18u;  // 005D081F lea ecx, [esp+0x18]
    W8(c.esp + 0x54u, uint8_t(0xDu));  // 005D0823 mov byte ptr [esp+0x54], 0x0D
    CallAt(c, 0x0011D640, 0x005D082D);  // 005D0828 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 005D082D lea ecx, [esp+0x14]
    W32(c.esp + 0x54u, c.ebp);  // 005D0831 mov [esp+0x54], ebp
    CallAt(c, 0x0011D640, 0x005D083A);  // 005D0835 call 0x0011D640
    Push(c, 0x83ABE8u);  // 005D083A push 0x83ABE8
    Push(c, c.ecx);  // 005D083F push ecx
    c.eax = c.esp;  // 005D0840 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 005D0842 mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 005D0846 mov [eax], esi
    CallAt(c, 0x0011E750, 0x005D084D);  // 005D0848 call 0x0011E750
    c.esp = c.esp + 0x4u;  // 005D084D add esp, 0x04
    c.eax = c.esp;  // 005D0850 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 005D0852 mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 005D0856 mov [eax], esi
    CallAt(c, 0x005C0A40, 0x005D085D);  // 005D0858 call 0x005C0A40
    Push(c, 0x3E4CCCCDu);  // 005D085D push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x005D0867);  // 005D0862 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005D0867 add esp, 0x04
    c.eax = c.esp;  // 005D086A mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 005D086C mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 005D0870 mov [eax], esi
    CallAt(c, 0x005C0A40, 0x005D0877);  // 005D0872 call 0x005C0A40
    Push(c, 0x80B130u);  // 005D0877 push 0x80B130
    CallAt(c, 0x006025B0, 0x005D0881);  // 005D087C call 0x006025B0
    Push(c, 0x80B108u);  // 005D0881 push 0x80B108
    CallAt(c, 0x006025B0, 0x005D088B);  // 005D0886 call 0x006025B0
    Push(c, 0x3F800000u);  // 005D088B push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x005D0895);  // 005D0890 call 0x0011E4F0
    Push(c, 0x80B0DCu);  // 005D0895 push 0x80B0DC
    CallAt(c, 0x006025B0, 0x005D089F);  // 005D089A call 0x006025B0
    c.eax = 0u;  // 005D089F xor eax, eax
    c.esp = c.esp + 0x14u;  // 005D08A1 add esp, 0x14
    W32(c.esp + 0x28u, c.eax);  // 005D08A4 mov [esp+0x28], eax
    W32(c.esp + 0x2Cu, c.eax);  // 005D08A8 mov [esp+0x2C], eax
    W32(c.esp + 0x30u, c.eax);  // 005D08AC mov [esp+0x30], eax
    Push(c, 0x80B0C8u);  // 005D08B0 push 0x80B0C8
    c.ecx = c.esp + 0x20u;  // 005D08B5 lea ecx, [esp+0x20]
    W32(c.esp + 0x58u, 0xFu);  // 005D08B9 mov dword ptr [esp+0x58], 0x0F
    CallAt(c, 0x0011EB50, 0x005D08C6);  // 005D08C1 call 0x0011EB50
    Push(c, 0x0u);  // 005D08C6 push 0x00
    c.ecx = c.esp + 0x2Cu;  // 005D08C8 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 005D08CC push ecx
    c.eax = 0x2D36ED4Eu;  // 005D08CD mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 005D08D2 push eax
    c.edx = c.esp + 0x28u;  // 005D08D3 lea edx, [esp+0x28]
    Push(c, c.edx);  // 005D08D7 push edx
    W8(c.esp + 0x64u, uint8_t(0x10u));  // 005D08D8 mov byte ptr [esp+0x64], 0x10
    CallAt(c, 0x0011F5D0, 0x005D08E2);  // 005D08DD call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005D08E2 add esp, 0x10
    c.ecx = c.esp + 0x1Cu;  // 005D08E5 lea ecx, [esp+0x1C]
    W8(c.esp + 0x54u, uint8_t(0xFu));  // 005D08E9 mov byte ptr [esp+0x54], 0x0F
    CallAt(c, 0x0011D640, 0x005D08F3);  // 005D08EE call 0x0011D640
    c.ecx = R32(c.esp + 0x30u);  // 005D08F3 mov ecx, [esp+0x30]
    c.edx = 0u;  // 005D08F7 xor edx, edx
    c.eax = 0u;  // 005D08F9 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > 0) ? 1u : 0u);  // 005D08FD setnle al
    W32(c.esp + 0x10u, c.edx);  // 005D0900 mov [esp+0x10], edx
    if (c.eax == 0) goto loc_005D095F;  // 005D0906 jz 0x005D095F
    goto loc_005D0910;  // 005D0908 jmp 0x005D0910
loc_005D090A:
    c.edx = R32(c.esp + 0x10u);  // 005D090A mov edx, [esp+0x10]
    c.edi = c.edi;  // 005D090E mov edi, edi
loc_005D0910:
    if (c.edx < c.ecx) {  // 005D0912 jnb 0x005D091D
        c.eax = R32(c.esp + 0x28u);  // 005D0914 mov eax, [esp+0x28]
        c.eax = c.eax + c.edx * 4;  // 005D0918 lea eax, [eax+edx*4]
        goto loc_005D0939;  // 005D091B jmp 0x005D0939
    }
    c.eax = c.edx + 0x1u;  // 005D091D lea eax, [edx+0x01]
    c.ecx = c.eax + 0x3u;  // 005D0920 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 005D0923 push ecx
    Push(c, c.eax);  // 005D0924 push eax
    c.ecx = c.esp + 0x30u;  // 005D0925 lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x005D092E);  // 005D0929 call 0x00015A90
    c.edx = R32(c.esp + 0x28u);  // 005D092E mov edx, [esp+0x28]
    c.eax = R32(c.esp + 0x10u);  // 005D0932 mov eax, [esp+0x10]
    c.eax = c.edx + c.eax * 4;  // 005D0936 lea eax, [edx+eax*4]
loc_005D0939:
    c.eax = R32(c.eax);  // 005D0939 mov eax, [eax]
    Push(c, c.eax);  // 005D093B push eax
    CallAt(c, R32(0x922540u), 0x005D0942);  // 005D093C call [0x00922540]
    c.eax = R32(c.esp + 0x14u);  // 005D0942 mov eax, [esp+0x14]
    c.ecx = R32(c.esp + 0x34u);  // 005D0946 mov ecx, [esp+0x34]
    c.esp = c.esp + 0x4u;  // 005D094A add esp, 0x04
    c.eax = c.eax + 1u;  // 005D094D inc eax
    c.edx = 0u;  // 005D094E xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 005D0952 setl dl
    W32(c.esp + 0x10u, c.eax);  // 005D0955 mov [esp+0x10], eax
    c.eax = c.edx;  // 005D0959 mov eax, edx
    if (c.eax != 0) goto loc_005D090A;  // 005D095D jnz 0x005D090A
loc_005D095F:
    Push(c, 0x83ABFCu);  // 005D095F push 0x83ABFC
    Push(c, c.ecx);  // 005D0964 push ecx
    c.eax = c.esp;  // 005D0965 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 005D0967 mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 005D096B mov [eax], esi
    CallAt(c, 0x0011E750, 0x005D0972);  // 005D096D call 0x0011E750
    c.eax = R32(0x921EBCu);  // 005D0972 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005D0977 add esp, 0x08
    if (c.eax != 0) {  // 005D097C jz 0x005D0983
        c.eax = c.eax + 0x4u;  // 005D097E add eax, 0x04
        goto loc_005D0985;  // 005D0981 jmp 0x005D0985
    }
    c.eax = 0u;  // 005D0983 xor eax, eax
loc_005D0985:
    c.eax = R32(c.eax);  // 005D0985 mov eax, [eax]
    Push(c, 0x3D470ED5u);  // 005D0987 push 0x3D470ED5
    Push(c, c.eax);  // 005D098C push eax
    CallAt(c, R32(0x9221A4u), 0x005D0993);  // 005D098D call [0x009221A4]
    Push(c, 0x40A00000u);  // 005D0993 push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x005D099D);  // 005D0998 call 0x0011E4F0
    Push(c, c.esi);  // 005D099D push esi
    CallAt(c, R32(0x922540u), 0x005D09A4);  // 005D099E call [0x00922540]
    Push(c, c.ebx);  // 005D09A4 push ebx
    CallAt(c, R32(0x922540u), 0x005D09AB);  // 005D09A5 call [0x00922540]
    Push(c, c.edi);  // 005D09AB push edi
    CallAt(c, R32(0x922540u), 0x005D09B2);  // 005D09AC call [0x00922540]
    c.eax = R32(c.esp + 0x40u);  // 005D09B2 mov eax, [esp+0x40]
    c.esp = c.esp + 0x18u;  // 005D09B6 add esp, 0x18
    ua = c.eax;
    W32(c.esp + 0x54u, c.ebp);  // 005D09BB mov [esp+0x54], ebp
    if (ua != 0) {  // 005D09BF jz 0x005D09CA
        Push(c, c.eax);  // 005D09C1 push eax
        CallAt(c, 0x002F5E10, 0x005D09C7);  // 005D09C2 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005D09C7 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x4Cu);  // 005D09CA mov ecx, [esp+0x4C]
    c.edi = Pop(c);  // 005D09CE pop edi
    c.esi = Pop(c);  // 005D09CF pop esi
    c.ebp = Pop(c);  // 005D09D0 pop ebp
    W32(c.fs_base, c.ecx);  // 005D09D1 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005D09D8 pop ebx
    c.esp = c.esp + 0x48u;  // 005D09D9 add esp, 0x48
    return Ret(c);  // 005D09DC ret
}

// BroLvl_gela_GetEntArray_DynArray_Resize_pos_event1_plane (005D6C89): calls the script interface's GScr_GetEntArray ("pos_event1_plane_", "_begin"), DynArray_Resize, the script interface's GScr_GetEntArray ("pos_event1_plane_", "_end"), DynArray_Resize, the script interface's Scr_RandomIntRange, DynArray_Resize (2 times), the script interface's ScrIface_Alloc, DynArray_Resize (2 times), the script interface's ScrIface_Alloc, DynArray_Resize (2 times), the script interface's ScrIface_Alloc, DynArray_Resize (2 times), the script interface's ScrIface_Alloc, DynArray_Resize (2 times), the script interface's ScrIface_Alloc, DynArray_Resize (2 times), the script interface's ScrIface_Alloc, DynArray_Resize (2 times), the script interface's ScrIface_Alloc, DynArray_Resize (2 times), the script interface's ScrIface_Alloc, DynArray_Resize (2 times), the script interface's ScrIface_Alloc, DynArray_Resize (2 times), the script interface's ScrIface_Alloc, DynArray_Resize (2 times), the script interface's ScrIface_Alloc, DynArray_Resize (2 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait; sets to 1 the bytes +0x44, +0x44 of an object it holds (the level object for a notify); threads of BroLvl_gela_C47Mini
void BroLvl_gela_GetEntArray_DynArray_Resize_pos_event1_plane(X86Context& c) {
    c.esp = c.esp;  // 005D6C89 lea esp, [esp]
loc_005D6C90:
    Push(c, c.esi);  // 005D6C90 push esi
    c.edx = c.esp + 0x18u;  // 005D6C91 lea edx, [esp+0x18]
    Push(c, 0x80B7B4u);  // 005D6C95 push 0x80B7B4
    Push(c, c.edx);  // 005D6C9A push edx
    CallAt(c, 0x0011A7D0, 0x005D6CA0);  // 005D6C9B call 0x0011A7D0
    Push(c, 0x80B7ACu);  // 005D6CA0 push 0x80B7AC
    Push(c, c.eax);  // 005D6CA5 push eax
    c.eax = c.esp + 0x24u;  // 005D6CA6 lea eax, [esp+0x24]
    Push(c, c.eax);  // 005D6CAA push eax
    W8(c.esp + 0x5Cu, uint8_t(0x2u));  // 005D6CAB mov byte ptr [esp+0x5C], 0x02
    CallAt(c, 0x0011EEC0, 0x005D6CB5);  // 005D6CB0 call 0x0011EEC0
    Push(c, 0x0u);  // 005D6CB5 push 0x00
    Push(c, 0x0u);  // 005D6CB7 push 0x00
    Push(c, 0x0u);  // 005D6CB9 push 0x00
    Push(c, 0xD786B4Cu);  // 005D6CBB push 0xD786B4C
    Push(c, c.eax);  // 005D6CC0 push eax
    W8(c.esp + 0x70u, uint8_t(0x3u));  // 005D6CC1 mov byte ptr [esp+0x70], 0x03
    CallAt(c, R32(0x9221C4u), 0x005D6CCC);  // 005D6CC6 call [0x009221C4]
    c.edi = c.eax;  // 005D6CCC mov edi, eax
    c.eax = R32(c.esp + 0x64u);  // 005D6CCE mov eax, [esp+0x64]
    c.esp = c.esp + 0x2Cu;  // 005D6CD2 add esp, 0x2C
    if (c.esi >= c.eax) {  // 005D6CD7 jb 0x005D6CEE
        c.ecx = c.esi + 0x4u;  // 005D6CD9 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 005D6CDC push ecx
        c.edx = c.esi + 0x1u;  // 005D6CDD lea edx, [esi+0x01]
        Push(c, c.edx);  // 005D6CE0 push edx
        c.ecx = c.esp + 0x38u;  // 005D6CE1 lea ecx, [esp+0x38]
        CallAt(c, 0x00015A90, 0x005D6CEA);  // 005D6CE5 call 0x00015A90
        c.ebx = R32(c.esp + 0x30u);  // 005D6CEA mov ebx, [esp+0x30]
    }
    c.ecx = c.esp + 0x10u;  // 005D6CEE lea ecx, [esp+0x10]
    W32(c.ebx + c.esi * 4, c.edi);  // 005D6CF2 mov [ebx+esi*4], edi
    W8(c.esp + 0x44u, uint8_t(0x2u));  // 005D6CF5 mov byte ptr [esp+0x44], 0x02
    CallAt(c, 0x0011D640, 0x005D6CFF);  // 005D6CFA call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 005D6CFF lea ecx, [esp+0x14]
    W8(c.esp + 0x44u, uint8_t(0x1u));  // 005D6D03 mov byte ptr [esp+0x44], 0x01
    CallAt(c, 0x0011D640, 0x005D6D0D);  // 005D6D08 call 0x0011D640
    Push(c, c.esi);  // 005D6D0D push esi
    c.eax = c.esp + 0x20u;  // 005D6D0E lea eax, [esp+0x20]
    Push(c, 0x80B7B4u);  // 005D6D12 push 0x80B7B4
    Push(c, c.eax);  // 005D6D17 push eax
    CallAt(c, 0x0011A7D0, 0x005D6D1D);  // 005D6D18 call 0x0011A7D0
    Push(c, 0x80B7A4u);  // 005D6D1D push 0x80B7A4
    Push(c, c.eax);  // 005D6D22 push eax
    c.ecx = c.esp + 0x2Cu;  // 005D6D23 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 005D6D27 push ecx
    W8(c.esp + 0x5Cu, uint8_t(0x4u));  // 005D6D28 mov byte ptr [esp+0x5C], 0x04
    CallAt(c, 0x0011EEC0, 0x005D6D32);  // 005D6D2D call 0x0011EEC0
    Push(c, 0x0u);  // 005D6D32 push 0x00
    Push(c, 0x0u);  // 005D6D34 push 0x00
    Push(c, 0x0u);  // 005D6D36 push 0x00
    Push(c, 0xD786B4Cu);  // 005D6D38 push 0xD786B4C
    Push(c, c.eax);  // 005D6D3D push eax
    W8(c.esp + 0x70u, uint8_t(0x5u));  // 005D6D3E mov byte ptr [esp+0x70], 0x05
    CallAt(c, R32(0x9221C4u), 0x005D6D49);  // 005D6D43 call [0x009221C4]
    c.edi = c.eax;  // 005D6D49 mov edi, eax
    c.eax = R32(c.esp + 0x58u);  // 005D6D4B mov eax, [esp+0x58]
    c.esp = c.esp + 0x2Cu;  // 005D6D4F add esp, 0x2C
    if (c.esi >= c.eax) {  // 005D6D54 jb 0x005D6D6B
        c.edx = c.esi + 0x4u;  // 005D6D56 lea edx, [esi+0x04]
        Push(c, c.edx);  // 005D6D59 push edx
        c.eax = c.esi + 0x1u;  // 005D6D5A lea eax, [esi+0x01]
        Push(c, c.eax);  // 005D6D5D push eax
        c.ecx = c.esp + 0x2Cu;  // 005D6D5E lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x005D6D67);  // 005D6D62 call 0x00015A90
        c.ebp = R32(c.esp + 0x24u);  // 005D6D67 mov ebp, [esp+0x24]
    }
    c.ecx = c.esp + 0x18u;  // 005D6D6B lea ecx, [esp+0x18]
    W32(c.ebp + c.esi * 4, c.edi);  // 005D6D6F mov [ebp+esi*4], edi
    W8(c.esp + 0x44u, uint8_t(0x4u));  // 005D6D73 mov byte ptr [esp+0x44], 0x04
    CallAt(c, 0x0011D640, 0x005D6D7D);  // 005D6D78 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 005D6D7D lea ecx, [esp+0x1C]
    W8(c.esp + 0x44u, uint8_t(0x1u));  // 005D6D81 mov byte ptr [esp+0x44], 0x01
    CallAt(c, 0x0011D640, 0x005D6D8B);  // 005D6D86 call 0x0011D640
    c.esi = c.esi + 1u;  // 005D6D8B inc esi
    if (int32_t(c.esi) < int32_t(0xCu)) goto loc_005D6C90;  // 005D6D8F jl 0x005D6C90
    c.edi = R32(c.esp + 0x20u);  // 005D6D95 mov edi, [esp+0x20]
    c.esp = c.esp;  // 005D6D99 lea esp, [esp]
loc_005D6DA0:
    c.ecx = R32(c.esp + 0x54u);  // 005D6DA0 mov ecx, [esp+0x54]
    c.edx = R32(c.esp + 0x50u);  // 005D6DA4 mov edx, [esp+0x50]
    Push(c, c.ecx);  // 005D6DA8 push ecx
    Push(c, c.edx);  // 005D6DA9 push edx
    CallAt(c, R32(0x922234u), 0x005D6DB0);  // 005D6DAA call [0x00922234]
    c.esp = c.esp + 0x8u;  // 005D6DB0 add esp, 0x08
    if (c.eax > 0xBu) goto loc_005D72AD;  // 005D6DB6 jnbe 0x005D72AD
    switch (R32(c.eax * 4 + 0x5D72C0u)) {  // 005D6DBC jmp [eax*4+0x5D72C0]
    case 0x5D6DC3u: goto loc_005D6DC3;
    case 0x5D6E28u: goto loc_005D6E28;
    case 0x5D6E91u: goto loc_005D6E91;
    case 0x5D6EFAu: goto loc_005D6EFA;
    case 0x5D6F63u: goto loc_005D6F63;
    case 0x5D6FCCu: goto loc_005D6FCC;
    case 0x5D7035u: goto loc_005D7035;
    case 0x5D709Eu: goto loc_005D709E;
    case 0x5D7107u: goto loc_005D7107;
    case 0x5D7170u: goto loc_005D7170;
    case 0x5D71D9u: goto loc_005D71D9;
    case 0x5D723Bu: goto loc_005D723B;
    default: return Jump(c, R32(c.eax * 4 + 0x5D72C0u));
    }
loc_005D6DC3:
    c.eax = R32(c.esp + 0x2Cu);  // 005D6DC3 mov eax, [esp+0x2C]
    if (int32_t(c.eax) == 0) {  // 005D6DC9 jnbe 0x005D6DDC
        Push(c, 0x4u);  // 005D6DCB push 0x04
        Push(c, 0x1u);  // 005D6DCD push 0x01
        c.ecx = c.esp + 0x2Cu;  // 005D6DCF lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x005D6DD8);  // 005D6DD3 call 0x00015A90
        c.ebp = R32(c.esp + 0x24u);  // 005D6DD8 mov ebp, [esp+0x24]
    }
    c.eax = R32(c.esp + 0x38u);  // 005D6DDC mov eax, [esp+0x38]
    if (int32_t(c.eax) == 0) {  // 005D6DE2 jnbe 0x005D6DF5
        Push(c, 0x4u);  // 005D6DE4 push 0x04
        Push(c, 0x1u);  // 005D6DE6 push 0x01
        c.ecx = c.esp + 0x38u;  // 005D6DE8 lea ecx, [esp+0x38]
        CallAt(c, 0x00015A90, 0x005D6DF1);  // 005D6DEC call 0x00015A90
        c.ebx = R32(c.esp + 0x30u);  // 005D6DF1 mov ebx, [esp+0x30]
    }
    c.esi = R32(c.ebx);  // 005D6DF5 mov esi, [ebx]
    Push(c, 0x14u);  // 005D6DF7 push 0x14
    CallAt(c, R32(0x922928u), 0x005D6DFF);  // 005D6DF9 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005D6DFF add esp, 0x04
    if (c.eax == 0) goto loc_005D7298;  // 005D6E04 jz 0x005D7298
    W32(c.eax, 0x808BE8u);  // 005D6E0A mov dword ptr [eax], 0x808BE8
    W32(c.eax + 0x4u, 0x5C8B00u);  // 005D6E10 mov dword ptr [eax+0x04], 0x5C8B00
    W32(c.eax + 0x8u, c.esi);  // 005D6E17 mov [eax+0x08], esi
    c.ecx = R32(c.ebp);  // 005D6E1A mov ecx, [ebp]
    W32(c.eax + 0xCu, c.ecx);  // 005D6E1D mov [eax+0x0C], ecx
    W32(c.eax + 0x10u, c.edi);  // 005D6E20 mov [eax+0x10], edi
    goto loc_005D729A;  // 005D6E23 jmp 0x005D729A
loc_005D6E28:
    c.eax = R32(c.esp + 0x2Cu);  // 005D6E28 mov eax, [esp+0x2C]
    c.esi = 0x1u;  // 005D6E2C mov esi, 0x01
    if (c.eax <= c.esi) {  // 005D6E33 jnbe 0x005D6E46
        Push(c, 0x5u);  // 005D6E35 push 0x05
        Push(c, 0x2u);  // 005D6E37 push 0x02
        c.ecx = c.esp + 0x2Cu;  // 005D6E39 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x005D6E42);  // 005D6E3D call 0x00015A90
        c.ebp = R32(c.esp + 0x24u);  // 005D6E42 mov ebp, [esp+0x24]
    }
    if (R32(c.esp + 0x38u) <= c.esi) {  // 005D6E4A jnbe 0x005D6E5D
        Push(c, 0x5u);  // 005D6E4C push 0x05
        Push(c, 0x2u);  // 005D6E4E push 0x02
        c.ecx = c.esp + 0x38u;  // 005D6E50 lea ecx, [esp+0x38]
        CallAt(c, 0x00015A90, 0x005D6E59);  // 005D6E54 call 0x00015A90
        c.ebx = R32(c.esp + 0x30u);  // 005D6E59 mov ebx, [esp+0x30]
    }
    c.esi = R32(c.ebx + 0x4u);  // 005D6E5D mov esi, [ebx+0x04]
    Push(c, 0x14u);  // 005D6E60 push 0x14
    CallAt(c, R32(0x922928u), 0x005D6E68);  // 005D6E62 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005D6E68 add esp, 0x04
    if (c.eax == 0) goto loc_005D7298;  // 005D6E6D jz 0x005D7298
    W32(c.eax, 0x808BE8u);  // 005D6E73 mov dword ptr [eax], 0x808BE8
    W32(c.eax + 0x4u, 0x5C8B00u);  // 005D6E79 mov dword ptr [eax+0x04], 0x5C8B00
    W32(c.eax + 0x8u, c.esi);  // 005D6E80 mov [eax+0x08], esi
    c.edx = R32(c.ebp + 0x4u);  // 005D6E83 mov edx, [ebp+0x04]
    W32(c.eax + 0xCu, c.edx);  // 005D6E86 mov [eax+0x0C], edx
    W32(c.eax + 0x10u, c.edi);  // 005D6E89 mov [eax+0x10], edi
    goto loc_005D729A;  // 005D6E8C jmp 0x005D729A
loc_005D6E91:
    c.eax = R32(c.esp + 0x2Cu);  // 005D6E91 mov eax, [esp+0x2C]
    c.esi = 0x2u;  // 005D6E95 mov esi, 0x02
    if (c.eax <= c.esi) {  // 005D6E9C jnbe 0x005D6EAF
        Push(c, 0x6u);  // 005D6E9E push 0x06
        Push(c, 0x3u);  // 005D6EA0 push 0x03
        c.ecx = c.esp + 0x2Cu;  // 005D6EA2 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x005D6EAB);  // 005D6EA6 call 0x00015A90
        c.ebp = R32(c.esp + 0x24u);  // 005D6EAB mov ebp, [esp+0x24]
    }
    if (R32(c.esp + 0x38u) <= c.esi) {  // 005D6EB3 jnbe 0x005D6EC6
        Push(c, 0x6u);  // 005D6EB5 push 0x06
        Push(c, 0x3u);  // 005D6EB7 push 0x03
        c.ecx = c.esp + 0x38u;  // 005D6EB9 lea ecx, [esp+0x38]
        CallAt(c, 0x00015A90, 0x005D6EC2);  // 005D6EBD call 0x00015A90
        c.ebx = R32(c.esp + 0x30u);  // 005D6EC2 mov ebx, [esp+0x30]
    }
    c.esi = R32(c.ebx + 0x8u);  // 005D6EC6 mov esi, [ebx+0x08]
    Push(c, 0x14u);  // 005D6EC9 push 0x14
    CallAt(c, R32(0x922928u), 0x005D6ED1);  // 005D6ECB call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005D6ED1 add esp, 0x04
    if (c.eax == 0) goto loc_005D7298;  // 005D6ED6 jz 0x005D7298
    W32(c.eax, 0x808BE8u);  // 005D6EDC mov dword ptr [eax], 0x808BE8
    W32(c.eax + 0x4u, 0x5C8B00u);  // 005D6EE2 mov dword ptr [eax+0x04], 0x5C8B00
    W32(c.eax + 0x8u, c.esi);  // 005D6EE9 mov [eax+0x08], esi
    c.ecx = R32(c.ebp + 0x8u);  // 005D6EEC mov ecx, [ebp+0x08]
    W32(c.eax + 0xCu, c.ecx);  // 005D6EEF mov [eax+0x0C], ecx
    W32(c.eax + 0x10u, c.edi);  // 005D6EF2 mov [eax+0x10], edi
    goto loc_005D729A;  // 005D6EF5 jmp 0x005D729A
loc_005D6EFA:
    c.eax = R32(c.esp + 0x2Cu);  // 005D6EFA mov eax, [esp+0x2C]
    c.esi = 0x3u;  // 005D6EFE mov esi, 0x03
    if (c.eax <= c.esi) {  // 005D6F05 jnbe 0x005D6F18
        Push(c, 0x7u);  // 005D6F07 push 0x07
        Push(c, 0x4u);  // 005D6F09 push 0x04
        c.ecx = c.esp + 0x2Cu;  // 005D6F0B lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x005D6F14);  // 005D6F0F call 0x00015A90
        c.ebp = R32(c.esp + 0x24u);  // 005D6F14 mov ebp, [esp+0x24]
    }
    if (R32(c.esp + 0x38u) <= c.esi) {  // 005D6F1C jnbe 0x005D6F2F
        Push(c, 0x7u);  // 005D6F1E push 0x07
        Push(c, 0x4u);  // 005D6F20 push 0x04
        c.ecx = c.esp + 0x38u;  // 005D6F22 lea ecx, [esp+0x38]
        CallAt(c, 0x00015A90, 0x005D6F2B);  // 005D6F26 call 0x00015A90
        c.ebx = R32(c.esp + 0x30u);  // 005D6F2B mov ebx, [esp+0x30]
    }
    c.esi = R32(c.ebx + 0xCu);  // 005D6F2F mov esi, [ebx+0x0C]
    Push(c, 0x14u);  // 005D6F32 push 0x14
    CallAt(c, R32(0x922928u), 0x005D6F3A);  // 005D6F34 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005D6F3A add esp, 0x04
    if (c.eax == 0) goto loc_005D7298;  // 005D6F3F jz 0x005D7298
    W32(c.eax, 0x808BE8u);  // 005D6F45 mov dword ptr [eax], 0x808BE8
    W32(c.eax + 0x4u, 0x5C8B00u);  // 005D6F4B mov dword ptr [eax+0x04], 0x5C8B00
    W32(c.eax + 0x8u, c.esi);  // 005D6F52 mov [eax+0x08], esi
    c.edx = R32(c.ebp + 0xCu);  // 005D6F55 mov edx, [ebp+0x0C]
    W32(c.eax + 0xCu, c.edx);  // 005D6F58 mov [eax+0x0C], edx
    W32(c.eax + 0x10u, c.edi);  // 005D6F5B mov [eax+0x10], edi
    goto loc_005D729A;  // 005D6F5E jmp 0x005D729A
loc_005D6F63:
    c.eax = R32(c.esp + 0x2Cu);  // 005D6F63 mov eax, [esp+0x2C]
    c.esi = 0x4u;  // 005D6F67 mov esi, 0x04
    if (c.eax <= c.esi) {  // 005D6F6E jnbe 0x005D6F81
        Push(c, 0x8u);  // 005D6F70 push 0x08
        Push(c, 0x5u);  // 005D6F72 push 0x05
        c.ecx = c.esp + 0x2Cu;  // 005D6F74 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x005D6F7D);  // 005D6F78 call 0x00015A90
        c.ebp = R32(c.esp + 0x24u);  // 005D6F7D mov ebp, [esp+0x24]
    }
    if (R32(c.esp + 0x38u) <= c.esi) {  // 005D6F85 jnbe 0x005D6F98
        Push(c, 0x8u);  // 005D6F87 push 0x08
        Push(c, 0x5u);  // 005D6F89 push 0x05
        c.ecx = c.esp + 0x38u;  // 005D6F8B lea ecx, [esp+0x38]
        CallAt(c, 0x00015A90, 0x005D6F94);  // 005D6F8F call 0x00015A90
        c.ebx = R32(c.esp + 0x30u);  // 005D6F94 mov ebx, [esp+0x30]
    }
    c.esi = R32(c.ebx + 0x10u);  // 005D6F98 mov esi, [ebx+0x10]
    Push(c, 0x14u);  // 005D6F9B push 0x14
    CallAt(c, R32(0x922928u), 0x005D6FA3);  // 005D6F9D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005D6FA3 add esp, 0x04
    if (c.eax == 0) goto loc_005D7298;  // 005D6FA8 jz 0x005D7298
    W32(c.eax, 0x808BE8u);  // 005D6FAE mov dword ptr [eax], 0x808BE8
    W32(c.eax + 0x4u, 0x5C8B00u);  // 005D6FB4 mov dword ptr [eax+0x04], 0x5C8B00
    W32(c.eax + 0x8u, c.esi);  // 005D6FBB mov [eax+0x08], esi
    c.ecx = R32(c.ebp + 0x10u);  // 005D6FBE mov ecx, [ebp+0x10]
    W32(c.eax + 0xCu, c.ecx);  // 005D6FC1 mov [eax+0x0C], ecx
    W32(c.eax + 0x10u, c.edi);  // 005D6FC4 mov [eax+0x10], edi
    goto loc_005D729A;  // 005D6FC7 jmp 0x005D729A
loc_005D6FCC:
    c.eax = R32(c.esp + 0x2Cu);  // 005D6FCC mov eax, [esp+0x2C]
    c.esi = 0x5u;  // 005D6FD0 mov esi, 0x05
    if (c.eax <= c.esi) {  // 005D6FD7 jnbe 0x005D6FEA
        Push(c, 0x9u);  // 005D6FD9 push 0x09
        Push(c, 0x6u);  // 005D6FDB push 0x06
        c.ecx = c.esp + 0x2Cu;  // 005D6FDD lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x005D6FE6);  // 005D6FE1 call 0x00015A90
        c.ebp = R32(c.esp + 0x24u);  // 005D6FE6 mov ebp, [esp+0x24]
    }
    if (R32(c.esp + 0x38u) <= c.esi) {  // 005D6FEE jnbe 0x005D7001
        Push(c, 0x9u);  // 005D6FF0 push 0x09
        Push(c, 0x6u);  // 005D6FF2 push 0x06
        c.ecx = c.esp + 0x38u;  // 005D6FF4 lea ecx, [esp+0x38]
        CallAt(c, 0x00015A90, 0x005D6FFD);  // 005D6FF8 call 0x00015A90
        c.ebx = R32(c.esp + 0x30u);  // 005D6FFD mov ebx, [esp+0x30]
    }
    c.esi = R32(c.ebx + 0x14u);  // 005D7001 mov esi, [ebx+0x14]
    Push(c, 0x14u);  // 005D7004 push 0x14
    CallAt(c, R32(0x922928u), 0x005D700C);  // 005D7006 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005D700C add esp, 0x04
    if (c.eax == 0) goto loc_005D7298;  // 005D7011 jz 0x005D7298
    W32(c.eax, 0x808BE8u);  // 005D7017 mov dword ptr [eax], 0x808BE8
    W32(c.eax + 0x4u, 0x5C8B00u);  // 005D701D mov dword ptr [eax+0x04], 0x5C8B00
    W32(c.eax + 0x8u, c.esi);  // 005D7024 mov [eax+0x08], esi
    c.edx = R32(c.ebp + 0x14u);  // 005D7027 mov edx, [ebp+0x14]
    W32(c.eax + 0xCu, c.edx);  // 005D702A mov [eax+0x0C], edx
    W32(c.eax + 0x10u, c.edi);  // 005D702D mov [eax+0x10], edi
    goto loc_005D729A;  // 005D7030 jmp 0x005D729A
loc_005D7035:
    c.eax = R32(c.esp + 0x2Cu);  // 005D7035 mov eax, [esp+0x2C]
    c.esi = 0x6u;  // 005D7039 mov esi, 0x06
    if (c.eax <= c.esi) {  // 005D7040 jnbe 0x005D7053
        Push(c, 0xAu);  // 005D7042 push 0x0A
        Push(c, 0x7u);  // 005D7044 push 0x07
        c.ecx = c.esp + 0x2Cu;  // 005D7046 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x005D704F);  // 005D704A call 0x00015A90
        c.ebp = R32(c.esp + 0x24u);  // 005D704F mov ebp, [esp+0x24]
    }
    if (R32(c.esp + 0x38u) <= c.esi) {  // 005D7057 jnbe 0x005D706A
        Push(c, 0xAu);  // 005D7059 push 0x0A
        Push(c, 0x7u);  // 005D705B push 0x07
        c.ecx = c.esp + 0x38u;  // 005D705D lea ecx, [esp+0x38]
        CallAt(c, 0x00015A90, 0x005D7066);  // 005D7061 call 0x00015A90
        c.ebx = R32(c.esp + 0x30u);  // 005D7066 mov ebx, [esp+0x30]
    }
    c.esi = R32(c.ebx + 0x18u);  // 005D706A mov esi, [ebx+0x18]
    Push(c, 0x14u);  // 005D706D push 0x14
    CallAt(c, R32(0x922928u), 0x005D7075);  // 005D706F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005D7075 add esp, 0x04
    if (c.eax == 0) goto loc_005D7298;  // 005D707A jz 0x005D7298
    W32(c.eax, 0x808BE8u);  // 005D7080 mov dword ptr [eax], 0x808BE8
    W32(c.eax + 0x4u, 0x5C8B00u);  // 005D7086 mov dword ptr [eax+0x04], 0x5C8B00
    W32(c.eax + 0x8u, c.esi);  // 005D708D mov [eax+0x08], esi
    c.ecx = R32(c.ebp + 0x18u);  // 005D7090 mov ecx, [ebp+0x18]
    W32(c.eax + 0xCu, c.ecx);  // 005D7093 mov [eax+0x0C], ecx
    W32(c.eax + 0x10u, c.edi);  // 005D7096 mov [eax+0x10], edi
    goto loc_005D729A;  // 005D7099 jmp 0x005D729A
loc_005D709E:
    c.eax = R32(c.esp + 0x2Cu);  // 005D709E mov eax, [esp+0x2C]
    c.esi = 0x7u;  // 005D70A2 mov esi, 0x07
    if (c.eax <= c.esi) {  // 005D70A9 jnbe 0x005D70BC
        Push(c, 0xBu);  // 005D70AB push 0x0B
        Push(c, 0x8u);  // 005D70AD push 0x08
        c.ecx = c.esp + 0x2Cu;  // 005D70AF lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x005D70B8);  // 005D70B3 call 0x00015A90
        c.ebp = R32(c.esp + 0x24u);  // 005D70B8 mov ebp, [esp+0x24]
    }
    if (R32(c.esp + 0x38u) <= c.esi) {  // 005D70C0 jnbe 0x005D70D3
        Push(c, 0xBu);  // 005D70C2 push 0x0B
        Push(c, 0x8u);  // 005D70C4 push 0x08
        c.ecx = c.esp + 0x38u;  // 005D70C6 lea ecx, [esp+0x38]
        CallAt(c, 0x00015A90, 0x005D70CF);  // 005D70CA call 0x00015A90
        c.ebx = R32(c.esp + 0x30u);  // 005D70CF mov ebx, [esp+0x30]
    }
    c.esi = R32(c.ebx + 0x1Cu);  // 005D70D3 mov esi, [ebx+0x1C]
    Push(c, 0x14u);  // 005D70D6 push 0x14
    CallAt(c, R32(0x922928u), 0x005D70DE);  // 005D70D8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005D70DE add esp, 0x04
    if (c.eax == 0) goto loc_005D7298;  // 005D70E3 jz 0x005D7298
    W32(c.eax, 0x808BE8u);  // 005D70E9 mov dword ptr [eax], 0x808BE8
    W32(c.eax + 0x4u, 0x5C8B00u);  // 005D70EF mov dword ptr [eax+0x04], 0x5C8B00
    W32(c.eax + 0x8u, c.esi);  // 005D70F6 mov [eax+0x08], esi
    c.edx = R32(c.ebp + 0x1Cu);  // 005D70F9 mov edx, [ebp+0x1C]
    W32(c.eax + 0xCu, c.edx);  // 005D70FC mov [eax+0x0C], edx
    W32(c.eax + 0x10u, c.edi);  // 005D70FF mov [eax+0x10], edi
    goto loc_005D729A;  // 005D7102 jmp 0x005D729A
loc_005D7107:
    c.eax = R32(c.esp + 0x2Cu);  // 005D7107 mov eax, [esp+0x2C]
    c.esi = 0x8u;  // 005D710B mov esi, 0x08
    if (c.eax <= c.esi) {  // 005D7112 jnbe 0x005D7125
        Push(c, 0xCu);  // 005D7114 push 0x0C
        Push(c, 0x9u);  // 005D7116 push 0x09
        c.ecx = c.esp + 0x2Cu;  // 005D7118 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x005D7121);  // 005D711C call 0x00015A90
        c.ebp = R32(c.esp + 0x24u);  // 005D7121 mov ebp, [esp+0x24]
    }
    if (R32(c.esp + 0x38u) <= c.esi) {  // 005D7129 jnbe 0x005D713C
        Push(c, 0xCu);  // 005D712B push 0x0C
        Push(c, 0x9u);  // 005D712D push 0x09
        c.ecx = c.esp + 0x38u;  // 005D712F lea ecx, [esp+0x38]
        CallAt(c, 0x00015A90, 0x005D7138);  // 005D7133 call 0x00015A90
        c.ebx = R32(c.esp + 0x30u);  // 005D7138 mov ebx, [esp+0x30]
    }
    c.esi = R32(c.ebx + 0x20u);  // 005D713C mov esi, [ebx+0x20]
    Push(c, 0x14u);  // 005D713F push 0x14
    CallAt(c, R32(0x922928u), 0x005D7147);  // 005D7141 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005D7147 add esp, 0x04
    if (c.eax == 0) goto loc_005D7298;  // 005D714C jz 0x005D7298
    W32(c.eax, 0x808BE8u);  // 005D7152 mov dword ptr [eax], 0x808BE8
    W32(c.eax + 0x4u, 0x5C8B00u);  // 005D7158 mov dword ptr [eax+0x04], 0x5C8B00
    W32(c.eax + 0x8u, c.esi);  // 005D715F mov [eax+0x08], esi
    c.ecx = R32(c.ebp + 0x20u);  // 005D7162 mov ecx, [ebp+0x20]
    W32(c.eax + 0xCu, c.ecx);  // 005D7165 mov [eax+0x0C], ecx
    W32(c.eax + 0x10u, c.edi);  // 005D7168 mov [eax+0x10], edi
    goto loc_005D729A;  // 005D716B jmp 0x005D729A
loc_005D7170:
    c.eax = R32(c.esp + 0x2Cu);  // 005D7170 mov eax, [esp+0x2C]
    c.esi = 0x9u;  // 005D7174 mov esi, 0x09
    if (c.eax <= c.esi) {  // 005D717B jnbe 0x005D718E
        Push(c, 0xDu);  // 005D717D push 0x0D
        Push(c, 0xAu);  // 005D717F push 0x0A
        c.ecx = c.esp + 0x2Cu;  // 005D7181 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x005D718A);  // 005D7185 call 0x00015A90
        c.ebp = R32(c.esp + 0x24u);  // 005D718A mov ebp, [esp+0x24]
    }
    if (R32(c.esp + 0x38u) <= c.esi) {  // 005D7192 jnbe 0x005D71A5
        Push(c, 0xDu);  // 005D7194 push 0x0D
        Push(c, 0xAu);  // 005D7196 push 0x0A
        c.ecx = c.esp + 0x38u;  // 005D7198 lea ecx, [esp+0x38]
        CallAt(c, 0x00015A90, 0x005D71A1);  // 005D719C call 0x00015A90
        c.ebx = R32(c.esp + 0x30u);  // 005D71A1 mov ebx, [esp+0x30]
    }
    c.esi = R32(c.ebx + 0x24u);  // 005D71A5 mov esi, [ebx+0x24]
    Push(c, 0x14u);  // 005D71A8 push 0x14
    CallAt(c, R32(0x922928u), 0x005D71B0);  // 005D71AA call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005D71B0 add esp, 0x04
    if (c.eax == 0) goto loc_005D7298;  // 005D71B5 jz 0x005D7298
    W32(c.eax, 0x808BE8u);  // 005D71BB mov dword ptr [eax], 0x808BE8
    W32(c.eax + 0x4u, 0x5C8B00u);  // 005D71C1 mov dword ptr [eax+0x04], 0x5C8B00
    W32(c.eax + 0x8u, c.esi);  // 005D71C8 mov [eax+0x08], esi
    c.edx = R32(c.ebp + 0x24u);  // 005D71CB mov edx, [ebp+0x24]
    W32(c.eax + 0xCu, c.edx);  // 005D71CE mov [eax+0x0C], edx
    W32(c.eax + 0x10u, c.edi);  // 005D71D1 mov [eax+0x10], edi
    goto loc_005D729A;  // 005D71D4 jmp 0x005D729A
loc_005D71D9:
    c.eax = R32(c.esp + 0x2Cu);  // 005D71D9 mov eax, [esp+0x2C]
    c.esi = 0xAu;  // 005D71DD mov esi, 0x0A
    if (c.eax <= c.esi) {  // 005D71E4 jnbe 0x005D71F7
        Push(c, 0xEu);  // 005D71E6 push 0x0E
        Push(c, 0xBu);  // 005D71E8 push 0x0B
        c.ecx = c.esp + 0x2Cu;  // 005D71EA lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x005D71F3);  // 005D71EE call 0x00015A90
        c.ebp = R32(c.esp + 0x24u);  // 005D71F3 mov ebp, [esp+0x24]
    }
    if (R32(c.esp + 0x38u) <= c.esi) {  // 005D71FB jnbe 0x005D720E
        Push(c, 0xEu);  // 005D71FD push 0x0E
        Push(c, 0xBu);  // 005D71FF push 0x0B
        c.ecx = c.esp + 0x38u;  // 005D7201 lea ecx, [esp+0x38]
        CallAt(c, 0x00015A90, 0x005D720A);  // 005D7205 call 0x00015A90
        c.ebx = R32(c.esp + 0x30u);  // 005D720A mov ebx, [esp+0x30]
    }
    c.esi = R32(c.ebx + 0x28u);  // 005D720E mov esi, [ebx+0x28]
    Push(c, 0x14u);  // 005D7211 push 0x14
    CallAt(c, R32(0x922928u), 0x005D7219);  // 005D7213 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005D7219 add esp, 0x04
    if (c.eax == 0) goto loc_005D7298;  // 005D721E jz 0x005D7298
    W32(c.eax, 0x808BE8u);  // 005D7220 mov dword ptr [eax], 0x808BE8
    W32(c.eax + 0x4u, 0x5C8B00u);  // 005D7226 mov dword ptr [eax+0x04], 0x5C8B00
    W32(c.eax + 0x8u, c.esi);  // 005D722D mov [eax+0x08], esi
    c.ecx = R32(c.ebp + 0x28u);  // 005D7230 mov ecx, [ebp+0x28]
    W32(c.eax + 0xCu, c.ecx);  // 005D7233 mov [eax+0x0C], ecx
    W32(c.eax + 0x10u, c.edi);  // 005D7236 mov [eax+0x10], edi
    goto loc_005D729A;  // 005D7239 jmp 0x005D729A
loc_005D723B:
    if (R32(c.esp + 0x2Cu) <= 0xBu) {  // 005D7240 jnbe 0x005D7253
        Push(c, 0xFu);  // 005D7242 push 0x0F
        Push(c, 0xCu);  // 005D7244 push 0x0C
        c.ecx = c.esp + 0x2Cu;  // 005D7246 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x005D724F);  // 005D724A call 0x00015A90
        c.ebp = R32(c.esp + 0x24u);  // 005D724F mov ebp, [esp+0x24]
    }
    if (R32(c.esp + 0x38u) <= 0xBu) {  // 005D7258 jnbe 0x005D726B
        Push(c, 0xFu);  // 005D725A push 0x0F
        Push(c, 0xCu);  // 005D725C push 0x0C
        c.ecx = c.esp + 0x38u;  // 005D725E lea ecx, [esp+0x38]
        CallAt(c, 0x00015A90, 0x005D7267);  // 005D7262 call 0x00015A90
        c.ebx = R32(c.esp + 0x30u);  // 005D7267 mov ebx, [esp+0x30]
    }
    c.esi = R32(c.ebx + 0x2Cu);  // 005D726B mov esi, [ebx+0x2C]
    Push(c, 0x14u);  // 005D726E push 0x14
    CallAt(c, R32(0x922928u), 0x005D7276);  // 005D7270 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005D7276 add esp, 0x04
    if (c.eax == 0) goto loc_005D7298;  // 005D727B jz 0x005D7298
    W32(c.eax, 0x808BE8u);  // 005D727D mov dword ptr [eax], 0x808BE8
    W32(c.eax + 0x4u, 0x5C8B00u);  // 005D7283 mov dword ptr [eax+0x04], 0x5C8B00
    W32(c.eax + 0x8u, c.esi);  // 005D728A mov [eax+0x08], esi
    c.edx = R32(c.ebp + 0x2Cu);  // 005D728D mov edx, [ebp+0x2C]
    W32(c.eax + 0xCu, c.edx);  // 005D7290 mov [eax+0x0C], edx
    W32(c.eax + 0x10u, c.edi);  // 005D7293 mov [eax+0x10], edi
    goto loc_005D729A;  // 005D7296 jmp 0x005D729A
loc_005D7298:
    c.eax = 0u;  // 005D7298 xor eax, eax
loc_005D729A:
    Push(c, 0x0u);  // 005D729A push 0x00
    Push(c, c.eax);  // 005D729C push eax
    Push(c, c.esi);  // 005D729D push esi
    Push(c, 0x0u);  // 005D729E push 0x00
    Push(c, 0x0u);  // 005D72A0 push 0x00
    Push(c, 0x0u);  // 005D72A2 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005D72AA);  // 005D72A4 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005D72AA add esp, 0x18
loc_005D72AD:
    c.eax = R32(c.esp + 0x58u);  // 005D72AD mov eax, [esp+0x58]
    Push(c, c.eax);  // 005D72B1 push eax
    CallAt(c, 0x0011E4F0, 0x005D72B7);  // 005D72B2 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005D72B7 add esp, 0x04
    goto loc_005D6DA0;  // 005D72BA jmp 0x005D6DA0
}

// BroLvl_gela_Event2BeachMg42s (005D8F90): calls the script interface's GScr_GetEntArray ("pos_event02_drone_"), DynArray_Resize, the script interface's GScr_GetEntArray ("mg42_event02_A"), the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, PtrVector_Assign_PROLOGUE_45C270, BroLvl_gela_BredaTurret, DynArray_Resize, the script interface's GScr_GetEntArray ("mg42_event02_B"), the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, BroLvl_gela_BredaTurret_2, DynArray_Resize, Scr_WaitFrames, the script interface's GScr_GetEntArray ("mg42_event02_C"), the script interface's GScr_GetEntArray ("pos_event02_drone_"), DynArray_Resize, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, PtrVector_Assign_PROLOGUE_45C270, BroLvl_gela_BredaTurret, DynArray_Resize, Scr_WaitFrames, the script interface's GScr_GetEntArray ("mg42_event02_D"), Scr_GetEntArray ("path_event02_drone_beach_B"), the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, PtrVector_Assign_PROLOGUE_45C270, BroLvl_gela_BredaTurret, DynArray_Resize, ScrWait_NotifyName ("event 2 mg B neutralized"), DynArray_Resize, the script interface's GScr_Delete, ScrWait_NotifyName ("event 2 mg C neutralized"), DynArray_Resize, the script interface's GScr_Delete, ScrWait_NotifyName ("event 2 mg D neutralized"), DynArray_Resize, the script interface's GScr_Delete, ScrWait_NotifyName ("event 2 mg A neutralized"), DynArray_Resize, the script interface's GScr_Delete, Scr_Free (2 times); sets to 1 the bytes +0x50, +0x50, +0x50, +0x50, +0x50, +0x50, +0x50, +0x50 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_gela_Event2BeachMg42s(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005D8F90 push 0xFFFFFFFF
    Push(c, 0x350D61u);  // 005D8F92 push 0x350D61
    c.eax = R32(c.fs_base);  // 005D8F97 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005D8F9D push eax
    W32(c.fs_base, c.esp);  // 005D8F9E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x38u;  // 005D8FA5 sub esp, 0x38
    Push(c, c.ebx);  // 005D8FA8 push ebx
    Push(c, c.ebp);  // 005D8FA9 push ebp
    c.ebx = 0u;  // 005D8FAA xor ebx, ebx
    Push(c, c.esi);  // 005D8FAC push esi
    Push(c, c.edi);  // 005D8FAD push edi
    W32(c.esp + 0x18u, c.ebx);  // 005D8FAE mov [esp+0x18], ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 005D8FB2 mov [esp+0x1C], ebx
    W32(c.esp + 0x20u, c.ebx);  // 005D8FB6 mov [esp+0x20], ebx
    W32(c.esp + 0x50u, c.ebx);  // 005D8FBA mov [esp+0x50], ebx
    W32(c.esp + 0x24u, c.ebx);  // 005D8FBE mov [esp+0x24], ebx
    W32(c.esp + 0x28u, c.ebx);  // 005D8FC2 mov [esp+0x28], ebx
    W32(c.esp + 0x2Cu, c.ebx);  // 005D8FC6 mov [esp+0x2C], ebx
    W8(c.esp + 0x50u, uint8_t(0x1u));  // 005D8FCA mov byte ptr [esp+0x50], 0x01
    c.edi = 0x4u;  // 005D8FCF mov edi, 0x04
    c.ebp = 0u;  // 005D8FD4 xor ebp, ebp
    c.esi = 0x1u;  // 005D8FD6 mov esi, 0x01
    goto loc_005D8FE0;  // 005D8FDB jmp 0x005D8FE0
loc_005D8FDD:
    c.ebx = 0u;  // 005D8FDD xor ebx, ebx
loc_005D8FE0:
    Push(c, c.edi);  // 005D8FE0 push edi
    c.eax = c.esp + 0x14u;  // 005D8FE1 lea eax, [esp+0x14]
    Push(c, 0x80BAECu);  // 005D8FE5 push 0x80BAEC
    Push(c, c.eax);  // 005D8FEA push eax
    CallAt(c, 0x0011A7D0, 0x005D8FF0);  // 005D8FEB call 0x0011A7D0
    Push(c, c.ebx);  // 005D8FF0 push ebx
    Push(c, c.ebx);  // 005D8FF1 push ebx
    Push(c, c.ebx);  // 005D8FF2 push ebx
    Push(c, 0xD786B4Cu);  // 005D8FF3 push 0xD786B4C
    Push(c, c.eax);  // 005D8FF8 push eax
    W8(c.esp + 0x70u, uint8_t(0x2u));  // 005D8FF9 mov byte ptr [esp+0x70], 0x02
    CallAt(c, R32(0x9221C4u), 0x005D9004);  // 005D8FFE call [0x009221C4]
    c.ebx = c.eax;  // 005D9004 mov ebx, eax
    c.eax = R32(c.esp + 0x4Cu);  // 005D9006 mov eax, [esp+0x4C]
    c.ecx = c.esi - 0x1u;  // 005D900A lea ecx, [esi-0x01]
    c.esp = c.esp + 0x20u;  // 005D900D add esp, 0x20
    if (c.ecx < c.eax) {  // 005D9012 jnb 0x005D901D
        c.edx = R32(c.esp + 0x24u);  // 005D9014 mov edx, [esp+0x24]
        c.eax = c.edx + c.ebp * 1;  // 005D9018 lea eax, [edx+ebp*1]
        goto loc_005D9032;  // 005D901B jmp 0x005D9032
    }
    c.eax = c.esi + 0x3u;  // 005D901D lea eax, [esi+0x03]
    Push(c, c.eax);  // 005D9020 push eax
    Push(c, c.esi);  // 005D9021 push esi
    c.ecx = c.esp + 0x2Cu;  // 005D9022 lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x005D902B);  // 005D9026 call 0x00015A90
    c.ecx = R32(c.esp + 0x24u);  // 005D902B mov ecx, [esp+0x24]
    c.eax = c.ecx + c.ebp * 1;  // 005D902F lea eax, [ecx+ebp*1]
loc_005D9032:
    c.ecx = c.esp + 0x10u;  // 005D9032 lea ecx, [esp+0x10]
    W32(c.eax, c.ebx);  // 005D9036 mov [eax], ebx
    W8(c.esp + 0x50u, uint8_t(0x1u));  // 005D9038 mov byte ptr [esp+0x50], 0x01
    CallAt(c, 0x0011D640, 0x005D9042);  // 005D903D call 0x0011D640
    c.esi = c.esi + 1u;  // 005D9042 inc esi
    c.ebp = c.ebp + 0x4u;  // 005D9043 add ebp, 0x04
    c.edi = c.edi + 1u;  // 005D9046 inc edi
    c.eax = 0u;  // 005D9047 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(0x8u)) ? 1u : 0u);  // 005D904C setl al
    if (c.eax != 0) goto loc_005D8FDD;  // 005D9051 jnz 0x005D8FDD
    Push(c, 0x80BADCu);  // 005D9053 push 0x80BADC
    c.ecx = c.esp + 0x14u;  // 005D9058 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005D9061);  // 005D905C call 0x0011EB50
    c.edi = 0u;  // 005D9061 xor edi, edi
    Push(c, c.edi);  // 005D9063 push edi
    Push(c, c.edi);  // 005D9064 push edi
    Push(c, c.edi);  // 005D9065 push edi
    c.edx = c.esp + 0x1Cu;  // 005D9066 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005D906A push 0xD786B4C
    Push(c, c.edx);  // 005D906F push edx
    W8(c.esp + 0x64u, uint8_t(0x3u));  // 005D9070 mov byte ptr [esp+0x64], 0x03
    CallAt(c, R32(0x9221C4u), 0x005D907B);  // 005D9075 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005D907B add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005D907E lea ecx, [esp+0x10]
    c.esi = c.eax;  // 005D9082 mov esi, eax
    W8(c.esp + 0x50u, uint8_t(0x1u));  // 005D9084 mov byte ptr [esp+0x50], 0x01
    CallAt(c, 0x0011D640, 0x005D908E);  // 005D9089 call 0x0011D640
    c.eax = c.esp + 0x30u;  // 005D908E lea eax, [esp+0x30]
    Push(c, c.esi);  // 005D9092 push esi
    Push(c, c.eax);  // 005D9093 push eax
    CallAt(c, R32(0x922BA0u), 0x005D909A);  // 005D9094 call [0x00922BA0]
    c.edx = R32(c.eax);  // 005D909A mov edx, [eax]
    LoadSS(c, 0, R32(0x83EB94u));  // 005D909C movss xmm0, dword ptr [0x0083EB94]
    Push(c, c.ecx);  // 005D90A4 push ecx
    c.ecx = c.esp;  // 005D90A5 mov ecx, esp
    W32(c.ecx, c.edx);  // 005D90A7 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 005D90A9 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 005D90AC mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 005D90AF mov [ecx+0x04], edx
    Push(c, c.ecx);  // 005D90B2 push ecx
    W32(c.ecx + 0x8u, c.eax);  // 005D90B3 mov [ecx+0x08], eax
    c.eax = c.esp;  // 005D90B6 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 005D90B8 mov [esp+0x20], esp
    c.ecx = c.esp + 0x40u;  // 005D90BC lea ecx, [esp+0x40]
    Push(c, c.esi);  // 005D90C0 push esi
    Push(c, c.ecx);  // 005D90C1 push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 005D90C2 movss [eax], xmm0
    CallAt(c, R32(0x922B20u), 0x005D90CC);  // 005D90C6 call [0x00922B20]
    Push(c, c.ecx);  // 005D90CC push ecx
    c.ecx = R32(c.eax);  // 005D90CD mov ecx, [eax]
    c.edx = c.esp;  // 005D90CF mov edx, esp
    W32(c.edx, c.ecx);  // 005D90D1 mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 005D90D3 mov ecx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 005D90D6 mov eax, [eax+0x08]
    W32(c.edx + 0x4u, c.ecx);  // 005D90D9 mov [edx+0x04], ecx
    c.esp = c.esp - 0xCu;  // 005D90DC sub esp, 0x0C
    c.ecx = c.esp;  // 005D90DF mov ecx, esp
    W32(c.edx + 0x8u, c.eax);  // 005D90E1 mov [edx+0x08], eax
    c.edx = c.esp + 0x4Cu;  // 005D90E4 lea edx, [esp+0x4C]
    W32(c.esp + 0x38u, c.esp);  // 005D90E8 mov [esp+0x38], esp
    Push(c, c.edx);  // 005D90EC push edx
    W32(c.ecx, c.edi);  // 005D90ED mov [ecx], edi
    W32(c.ecx + 0x4u, c.edi);  // 005D90EF mov [ecx+0x04], edi
    W32(c.ecx + 0x8u, c.edi);  // 005D90F2 mov [ecx+0x08], edi
    CallAt(c, 0x0045C270, 0x005D90FA);  // 005D90F5 call 0x0045C270
    c.eax = c.esp + 0x3Cu;  // 005D90FA lea eax, [esp+0x3C]
    Push(c, c.eax);  // 005D90FE push eax
    CallAt(c, 0x005D58C0, 0x005D9104);  // 005D90FF call 0x005D58C0
    c.esp = c.esp + 0x2Cu;  // 005D9104 add esp, 0x2C
    Push(c, 0x4u);  // 005D9107 push 0x04
    Push(c, 0x1u);  // 005D9109 push 0x01
    c.ecx = c.esp + 0x20u;  // 005D910B lea ecx, [esp+0x20]
    c.esi = c.eax;  // 005D910F mov esi, eax
    CallAt(c, 0x00015A90, 0x005D9116);  // 005D9111 call 0x00015A90
    c.ecx = R32(c.esi);  // 005D9116 mov ecx, [esi]
    c.ebp = R32(c.esp + 0x18u);  // 005D9118 mov ebp, [esp+0x18]
    W32(c.ebp, c.ecx);  // 005D911C mov [ebp], ecx
    Push(c, 0x80BACCu);  // 005D911F push 0x80BACC
    c.ecx = c.esp + 0x14u;  // 005D9124 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005D912D);  // 005D9128 call 0x0011EB50
    Push(c, c.edi);  // 005D912D push edi
    Push(c, c.edi);  // 005D912E push edi
    Push(c, c.edi);  // 005D912F push edi
    c.edx = c.esp + 0x1Cu;  // 005D9130 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005D9134 push 0xD786B4C
    Push(c, c.edx);  // 005D9139 push edx
    W8(c.esp + 0x64u, uint8_t(0x4u));  // 005D913A mov byte ptr [esp+0x64], 0x04
    CallAt(c, R32(0x9221C4u), 0x005D9145);  // 005D913F call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005D9145 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005D9148 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 005D914C mov esi, eax
    W8(c.esp + 0x50u, uint8_t(0x1u));  // 005D914E mov byte ptr [esp+0x50], 0x01
    CallAt(c, 0x0011D640, 0x005D9158);  // 005D9153 call 0x0011D640
    c.eax = c.esp + 0x30u;  // 005D9158 lea eax, [esp+0x30]
    Push(c, c.esi);  // 005D915C push esi
    Push(c, c.eax);  // 005D915D push eax
    CallAt(c, R32(0x922BA0u), 0x005D9164);  // 005D915E call [0x00922BA0]
    c.edx = R32(c.eax);  // 005D9164 mov edx, [eax]
    LoadSS(c, 0, R32(0x83EB4Cu));  // 005D9166 movss xmm0, dword ptr [0x0083EB4C]
    Push(c, c.ecx);  // 005D916E push ecx
    c.ecx = c.esp;  // 005D916F mov ecx, esp
    W32(c.ecx, c.edx);  // 005D9171 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 005D9173 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 005D9176 mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 005D9179 mov [ecx+0x04], edx
    Push(c, c.ecx);  // 005D917C push ecx
    W32(c.ecx + 0x8u, c.eax);  // 005D917D mov [ecx+0x08], eax
    c.eax = c.esp;  // 005D9180 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 005D9182 mov [esp+0x24], esp
    c.ecx = c.esp + 0x4Cu;  // 005D9186 lea ecx, [esp+0x4C]
    Push(c, c.esi);  // 005D918A push esi
    Push(c, c.ecx);  // 005D918B push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 005D918C movss [eax], xmm0
    CallAt(c, R32(0x922B20u), 0x005D9196);  // 005D9190 call [0x00922B20]
    Push(c, c.ecx);  // 005D9196 push ecx
    c.ecx = R32(c.eax);  // 005D9197 mov ecx, [eax]
    c.edx = c.esp;  // 005D9199 mov edx, esp
    W32(c.edx, c.ecx);  // 005D919B mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 005D919D mov ecx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 005D91A0 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 005D91A3 push ecx
    W32(c.edx + 0x4u, c.ecx);  // 005D91A4 mov [edx+0x04], ecx
    c.ecx = R32(0x921EBCu);  // 005D91A7 mov ecx, [0x00921EBC]
    W32(c.edx + 0x8u, c.eax);  // 005D91AD mov [edx+0x08], eax
    c.edx = R32(c.ecx + 0x7F8u);  // 005D91B0 mov edx, [ecx+0x7F8]
    c.eax = c.esp;  // 005D91B6 mov eax, esp
    W32(c.eax, c.edx);  // 005D91B8 mov [eax], edx
    c.eax = c.esp + 0x30u;  // 005D91BA lea eax, [esp+0x30]
    W32(c.esp + 0x34u, c.esp);  // 005D91BE mov [esp+0x34], esp
    Push(c, c.eax);  // 005D91C2 push eax
    CallAt(c, 0x005C79A0, 0x005D91C8);  // 005D91C3 call 0x005C79A0
    c.esi = c.eax;  // 005D91C8 mov esi, eax
    c.eax = R32(c.esp + 0x44u);  // 005D91CA mov eax, [esp+0x44]
    c.esp = c.esp + 0x24u;  // 005D91CE add esp, 0x24
    if (c.eax <= 0x1u) {  // 005D91D4 jnbe 0x005D91E7
        Push(c, 0x5u);  // 005D91D6 push 0x05
        Push(c, 0x2u);  // 005D91D8 push 0x02
        c.ecx = c.esp + 0x20u;  // 005D91DA lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x005D91E3);  // 005D91DE call 0x00015A90
        c.ebp = R32(c.esp + 0x18u);  // 005D91E3 mov ebp, [esp+0x18]
    }
    c.ecx = R32(c.esi);  // 005D91E7 mov ecx, [esi]
    Push(c, c.edi);  // 005D91E9 push edi
    W32(c.ebp + 0x4u, c.ecx);  // 005D91EA mov [ebp+0x04], ecx
    CallAt(c, 0x0011E540, 0x005D91F2);  // 005D91ED call 0x0011E540
    c.esp = c.esp + 0x4u;  // 005D91F2 add esp, 0x04
    Push(c, 0x80BABCu);  // 005D91F5 push 0x80BABC
    c.ecx = c.esp + 0x14u;  // 005D91FA lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005D9203);  // 005D91FE call 0x0011EB50
    Push(c, c.edi);  // 005D9203 push edi
    Push(c, c.edi);  // 005D9204 push edi
    Push(c, c.edi);  // 005D9205 push edi
    c.edx = c.esp + 0x1Cu;  // 005D9206 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005D920A push 0xD786B4C
    Push(c, c.edx);  // 005D920F push edx
    W8(c.esp + 0x64u, uint8_t(0x5u));  // 005D9210 mov byte ptr [esp+0x64], 0x05
    CallAt(c, R32(0x9221C4u), 0x005D921B);  // 005D9215 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005D921B add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005D921E lea ecx, [esp+0x10]
    c.ebx = c.eax;  // 005D9222 mov ebx, eax
    W8(c.esp + 0x50u, uint8_t(0x1u));  // 005D9224 mov byte ptr [esp+0x50], 0x01
    CallAt(c, 0x0011D640, 0x005D922E);  // 005D9229 call 0x0011D640
    c.esi = 0u;  // 005D922E xor esi, esi
loc_005D9230:
    Push(c, c.esi);  // 005D9230 push esi
    c.eax = c.esp + 0x14u;  // 005D9231 lea eax, [esp+0x14]
    Push(c, 0x80BAECu);  // 005D9235 push 0x80BAEC
    Push(c, c.eax);  // 005D923A push eax
    CallAt(c, 0x0011A7D0, 0x005D9240);  // 005D923B call 0x0011A7D0
    Push(c, 0x0u);  // 005D9240 push 0x00
    Push(c, 0x0u);  // 005D9242 push 0x00
    Push(c, 0x0u);  // 005D9244 push 0x00
    Push(c, 0xD786B4Cu);  // 005D9246 push 0xD786B4C
    Push(c, c.eax);  // 005D924B push eax
    W8(c.esp + 0x70u, uint8_t(0x6u));  // 005D924C mov byte ptr [esp+0x70], 0x06
    CallAt(c, R32(0x9221C4u), 0x005D9257);  // 005D9251 call [0x009221C4]
    c.edi = c.eax;  // 005D9257 mov edi, eax
    c.eax = R32(c.esp + 0x4Cu);  // 005D9259 mov eax, [esp+0x4C]
    c.esp = c.esp + 0x20u;  // 005D925D add esp, 0x20
    if (c.esi >= c.eax) {  // 005D9262 jb 0x005D9275
        c.edx = c.esi + 0x4u;  // 005D9264 lea edx, [esi+0x04]
        Push(c, c.edx);  // 005D9267 push edx
        c.eax = c.esi + 0x1u;  // 005D9268 lea eax, [esi+0x01]
        Push(c, c.eax);  // 005D926B push eax
        c.ecx = c.esp + 0x2Cu;  // 005D926C lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x005D9275);  // 005D9270 call 0x00015A90
    }
    c.ecx = R32(c.esp + 0x24u);  // 005D9275 mov ecx, [esp+0x24]
    c.eax = c.ecx + c.esi * 4;  // 005D9279 lea eax, [ecx+esi*4]
    c.ecx = c.esp + 0x10u;  // 005D927C lea ecx, [esp+0x10]
    W32(c.eax, c.edi);  // 005D9280 mov [eax], edi
    W8(c.esp + 0x50u, uint8_t(0x1u));  // 005D9282 mov byte ptr [esp+0x50], 0x01
    CallAt(c, 0x0011D640, 0x005D928C);  // 005D9287 call 0x0011D640
    c.esi = c.esi + 1u;  // 005D928C inc esi
    c.eax = 0u;  // 005D928D xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(0x4u)) ? 1u : 0u);  // 005D9292 setl al
    if (c.eax != 0) goto loc_005D9230;  // 005D9297 jnz 0x005D9230
    c.edx = c.esp + 0x3Cu;  // 005D9299 lea edx, [esp+0x3C]
    Push(c, c.ebx);  // 005D929D push ebx
    Push(c, c.edx);  // 005D929E push edx
    CallAt(c, R32(0x922BA0u), 0x005D92A5);  // 005D929F call [0x00922BA0]
    c.edx = R32(c.eax);  // 005D92A5 mov edx, [eax]
    LoadSS(c, 0, R32(0x83EB94u));  // 005D92A7 movss xmm0, dword ptr [0x0083EB94]
    Push(c, c.ecx);  // 005D92AF push ecx
    c.ecx = c.esp;  // 005D92B0 mov ecx, esp
    W32(c.ecx, c.edx);  // 005D92B2 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 005D92B4 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 005D92B7 mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 005D92BA mov [ecx+0x04], edx
    Push(c, c.ecx);  // 005D92BD push ecx
    W32(c.ecx + 0x8u, c.eax);  // 005D92BE mov [ecx+0x08], eax
    c.eax = c.esp;  // 005D92C1 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 005D92C3 mov [esp+0x24], esp
    c.ecx = c.esp + 0x4Cu;  // 005D92C7 lea ecx, [esp+0x4C]
    Push(c, c.ebx);  // 005D92CB push ebx
    Push(c, c.ecx);  // 005D92CC push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 005D92CD movss [eax], xmm0
    CallAt(c, R32(0x922B20u), 0x005D92D7);  // 005D92D1 call [0x00922B20]
    Push(c, c.ecx);  // 005D92D7 push ecx
    c.ecx = R32(c.eax);  // 005D92D8 mov ecx, [eax]
    c.edx = c.esp;  // 005D92DA mov edx, esp
    W32(c.edx, c.ecx);  // 005D92DC mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 005D92DE mov ecx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 005D92E1 mov eax, [eax+0x08]
    W32(c.edx + 0x4u, c.ecx);  // 005D92E4 mov [edx+0x04], ecx
    c.esp = c.esp - 0xCu;  // 005D92E7 sub esp, 0x0C
    c.ecx = c.esp;  // 005D92EA mov ecx, esp
    W32(c.edx + 0x8u, c.eax);  // 005D92EC mov [edx+0x08], eax
    c.edi = 0u;  // 005D92EF xor edi, edi
    c.edx = c.esp + 0x4Cu;  // 005D92F1 lea edx, [esp+0x4C]
    W32(c.esp + 0x3Cu, c.esp);  // 005D92F5 mov [esp+0x3C], esp
    Push(c, c.edx);  // 005D92F9 push edx
    W32(c.ecx, c.edi);  // 005D92FA mov [ecx], edi
    W32(c.ecx + 0x4u, c.edi);  // 005D92FC mov [ecx+0x04], edi
    W32(c.ecx + 0x8u, c.edi);  // 005D92FF mov [ecx+0x08], edi
    CallAt(c, 0x0045C270, 0x005D9307);  // 005D9302 call 0x0045C270
    c.eax = c.esp + 0x38u;  // 005D9307 lea eax, [esp+0x38]
    Push(c, c.eax);  // 005D930B push eax
    CallAt(c, 0x005D58C0, 0x005D9311);  // 005D930C call 0x005D58C0
    c.esi = c.eax;  // 005D9311 mov esi, eax
    c.eax = R32(c.esp + 0x4Cu);  // 005D9313 mov eax, [esp+0x4C]
    c.esp = c.esp + 0x2Cu;  // 005D9317 add esp, 0x2C
    if (c.eax <= 0x2u) {  // 005D931D jnbe 0x005D9330
        Push(c, 0x6u);  // 005D931F push 0x06
        Push(c, 0x3u);  // 005D9321 push 0x03
        c.ecx = c.esp + 0x20u;  // 005D9323 lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x005D932C);  // 005D9327 call 0x00015A90
        c.ebp = R32(c.esp + 0x18u);  // 005D932C mov ebp, [esp+0x18]
    }
    c.ecx = R32(c.esi);  // 005D9330 mov ecx, [esi]
    Push(c, c.edi);  // 005D9332 push edi
    W32(c.ebp + 0x8u, c.ecx);  // 005D9333 mov [ebp+0x08], ecx
    CallAt(c, 0x0011E540, 0x005D933B);  // 005D9336 call 0x0011E540
    c.esp = c.esp + 0x4u;  // 005D933B add esp, 0x04
    Push(c, 0x80BAACu);  // 005D933E push 0x80BAAC
    c.ecx = c.esp + 0x14u;  // 005D9343 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005D934C);  // 005D9347 call 0x0011EB50
    Push(c, c.edi);  // 005D934C push edi
    Push(c, c.edi);  // 005D934D push edi
    Push(c, c.edi);  // 005D934E push edi
    c.edx = c.esp + 0x1Cu;  // 005D934F lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005D9353 push 0xD786B4C
    Push(c, c.edx);  // 005D9358 push edx
    W8(c.esp + 0x64u, uint8_t(0x7u));  // 005D9359 mov byte ptr [esp+0x64], 0x07
    CallAt(c, R32(0x9221C4u), 0x005D9364);  // 005D935E call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005D9364 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005D9367 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 005D936B mov esi, eax
    W8(c.esp + 0x50u, uint8_t(0x1u));  // 005D936D mov byte ptr [esp+0x50], 0x01
    CallAt(c, 0x0011D640, 0x005D9377);  // 005D9372 call 0x0011D640
    Push(c, 0x80B870u);  // 005D9377 push 0x80B870
    c.ecx = c.esp + 0x14u;  // 005D937C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005D9385);  // 005D9380 call 0x0011EB50
    Push(c, c.edi);  // 005D9385 push edi
    c.ecx = c.esp + 0x28u;  // 005D9386 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 005D938A push ecx
    c.eax = 0x2D36ED4Eu;  // 005D938B mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 005D9390 push eax
    c.edx = c.esp + 0x1Cu;  // 005D9391 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005D9395 push edx
    W8(c.esp + 0x60u, uint8_t(0x8u));  // 005D9396 mov byte ptr [esp+0x60], 0x08
    CallAt(c, 0x0011F5D0, 0x005D93A0);  // 005D939B call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005D93A0 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005D93A3 lea ecx, [esp+0x10]
    W8(c.esp + 0x50u, uint8_t(0x1u));  // 005D93A7 mov byte ptr [esp+0x50], 0x01
    CallAt(c, 0x0011D640, 0x005D93B1);  // 005D93AC call 0x0011D640
    c.eax = c.esp + 0x3Cu;  // 005D93B1 lea eax, [esp+0x3C]
    Push(c, c.esi);  // 005D93B5 push esi
    Push(c, c.eax);  // 005D93B6 push eax
    CallAt(c, R32(0x922BA0u), 0x005D93BD);  // 005D93B7 call [0x00922BA0]
    c.edx = R32(c.eax);  // 005D93BD mov edx, [eax]
    LoadSS(c, 0, R32(0x83EB94u));  // 005D93BF movss xmm0, dword ptr [0x0083EB94]
    Push(c, c.ecx);  // 005D93C7 push ecx
    c.ecx = c.esp;  // 005D93C8 mov ecx, esp
    W32(c.ecx, c.edx);  // 005D93CA mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 005D93CC mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 005D93CF mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 005D93D2 mov [ecx+0x04], edx
    Push(c, c.ecx);  // 005D93D5 push ecx
    W32(c.ecx + 0x8u, c.eax);  // 005D93D6 mov [ecx+0x08], eax
    c.eax = c.esp;  // 005D93D9 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 005D93DB mov [esp+0x24], esp
    c.ecx = c.esp + 0x4Cu;  // 005D93DF lea ecx, [esp+0x4C]
    Push(c, c.esi);  // 005D93E3 push esi
    Push(c, c.ecx);  // 005D93E4 push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 005D93E5 movss [eax], xmm0
    CallAt(c, R32(0x922B20u), 0x005D93EF);  // 005D93E9 call [0x00922B20]
    Push(c, c.ecx);  // 005D93EF push ecx
    c.ecx = R32(c.eax);  // 005D93F0 mov ecx, [eax]
    c.edx = c.esp;  // 005D93F2 mov edx, esp
    W32(c.edx, c.ecx);  // 005D93F4 mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 005D93F6 mov ecx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 005D93F9 mov eax, [eax+0x08]
    W32(c.edx + 0x4u, c.ecx);  // 005D93FC mov [edx+0x04], ecx
    c.esp = c.esp - 0xCu;  // 005D93FF sub esp, 0x0C
    c.ecx = c.esp;  // 005D9402 mov ecx, esp
    W32(c.edx + 0x8u, c.eax);  // 005D9404 mov [edx+0x08], eax
    c.edx = c.esp + 0x4Cu;  // 005D9407 lea edx, [esp+0x4C]
    W32(c.esp + 0x3Cu, c.esp);  // 005D940B mov [esp+0x3C], esp
    Push(c, c.edx);  // 005D940F push edx
    W32(c.ecx, c.edi);  // 005D9410 mov [ecx], edi
    W32(c.ecx + 0x4u, c.edi);  // 005D9412 mov [ecx+0x04], edi
    W32(c.ecx + 0x8u, c.edi);  // 005D9415 mov [ecx+0x08], edi
    CallAt(c, 0x0045C270, 0x005D941D);  // 005D9418 call 0x0045C270
    c.eax = c.esp + 0x38u;  // 005D941D lea eax, [esp+0x38]
    Push(c, c.eax);  // 005D9421 push eax
    CallAt(c, 0x005D58C0, 0x005D9427);  // 005D9422 call 0x005D58C0
    c.esp = c.esp + 0x2Cu;  // 005D9427 add esp, 0x2C
    c.esi = c.eax;  // 005D942A mov esi, eax
    c.eax = R32(c.esp + 0x20u);  // 005D942C mov eax, [esp+0x20]
    c.ebx = 0x3u;  // 005D9430 mov ebx, 0x03
    if (c.eax <= c.ebx) {  // 005D9437 jnbe 0x005D944A
        Push(c, 0x7u);  // 005D9439 push 0x07
        Push(c, 0x4u);  // 005D943B push 0x04
        c.ecx = c.esp + 0x20u;  // 005D943D lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x005D9446);  // 005D9441 call 0x00015A90
        c.ebp = R32(c.esp + 0x18u);  // 005D9446 mov ebp, [esp+0x18]
    }
    c.ecx = R32(c.esi);  // 005D944A mov ecx, [esi]
    W32(c.ebp + 0xCu, c.ecx);  // 005D944C mov [ebp+0x0C], ecx
    c.eax = R32(0x921EBCu);  // 005D944F mov eax, [0x00921EBC]
    if (c.eax != c.edi) {  // 005D9456 jz 0x005D945D
        c.ecx = c.eax + 0x4u;  // 005D9458 lea ecx, [eax+0x04]
        goto loc_005D945F;  // 005D945B jmp 0x005D945F
    }
    c.ecx = 0u;  // 005D945D xor ecx, ecx
loc_005D945F:
    c.edx = R32(c.ecx);  // 005D945F mov edx, [ecx]
    Push(c, 0x80A9B0u);  // 005D9461 push 0x80A9B0
    Push(c, c.ecx);  // 005D9466 push ecx
    c.eax = c.esp;  // 005D9467 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005D9469 mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 005D946D mov [eax], edx
    CallAt(c, 0x0011E750, 0x005D9474);  // 005D946F call 0x0011E750
    c.eax = R32(c.esp + 0x28u);  // 005D9474 mov eax, [esp+0x28]
    c.esp = c.esp + 0x8u;  // 005D9478 add esp, 0x08
    if (c.eax <= 0x1u) {  // 005D947E jnbe 0x005D9491
        Push(c, 0x5u);  // 005D9480 push 0x05
        Push(c, 0x2u);  // 005D9482 push 0x02
        c.ecx = c.esp + 0x20u;  // 005D9484 lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x005D948D);  // 005D9488 call 0x00015A90
        c.ebp = R32(c.esp + 0x18u);  // 005D948D mov ebp, [esp+0x18]
    }
    c.eax = R32(c.ebp + 0x4u);  // 005D9491 mov eax, [ebp+0x04]
    Push(c, c.eax);  // 005D9494 push eax
    CallAt(c, R32(0x922540u), 0x005D949B);  // 005D9495 call [0x00922540]
    c.eax = R32(0x921EBCu);  // 005D949B mov eax, [0x00921EBC]
    c.esp = c.esp + 0x4u;  // 005D94A0 add esp, 0x04
    if (c.eax != c.edi) {  // 005D94A5 jz 0x005D94AC
        c.ecx = c.eax + 0x4u;  // 005D94A7 lea ecx, [eax+0x04]
        goto loc_005D94AE;  // 005D94AA jmp 0x005D94AE
    }
    c.ecx = 0u;  // 005D94AC xor ecx, ecx
loc_005D94AE:
    Push(c, 0x80A63Cu);  // 005D94AE push 0x80A63C
    Push(c, c.ecx);  // 005D94B3 push ecx
    c.ecx = R32(c.ecx);  // 005D94B4 mov ecx, [ecx]
    c.eax = c.esp;  // 005D94B6 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005D94B8 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 005D94BC mov [eax], ecx
    CallAt(c, 0x0011E750, 0x005D94C3);  // 005D94BE call 0x0011E750
    c.eax = R32(c.esp + 0x28u);  // 005D94C3 mov eax, [esp+0x28]
    c.esp = c.esp + 0x8u;  // 005D94C7 add esp, 0x08
    if (c.eax <= 0x2u) {  // 005D94CD jnbe 0x005D94DF
        Push(c, 0x6u);  // 005D94CF push 0x06
        Push(c, c.ebx);  // 005D94D1 push ebx
        c.ecx = c.esp + 0x20u;  // 005D94D2 lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x005D94DB);  // 005D94D6 call 0x00015A90
        c.ebp = R32(c.esp + 0x18u);  // 005D94DB mov ebp, [esp+0x18]
    }
    c.eax = R32(c.ebp + 0x8u);  // 005D94DF mov eax, [ebp+0x08]
    Push(c, c.eax);  // 005D94E2 push eax
    CallAt(c, R32(0x922540u), 0x005D94E9);  // 005D94E3 call [0x00922540]
    c.eax = R32(0x921EBCu);  // 005D94E9 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x4u;  // 005D94EE add esp, 0x04
    if (c.eax != c.edi) {  // 005D94F3 jz 0x005D94FA
        c.ecx = c.eax + 0x4u;  // 005D94F5 lea ecx, [eax+0x04]
        goto loc_005D94FC;  // 005D94F8 jmp 0x005D94FC
    }
    c.ecx = 0u;  // 005D94FA xor ecx, ecx
loc_005D94FC:
    c.edx = R32(c.ecx);  // 005D94FC mov edx, [ecx]
    Push(c, 0x80BA28u);  // 005D94FE push 0x80BA28
    Push(c, c.ecx);  // 005D9503 push ecx
    c.eax = c.esp;  // 005D9504 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005D9506 mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 005D950A mov [eax], edx
    CallAt(c, 0x0011E750, 0x005D9511);  // 005D950C call 0x0011E750
    c.eax = R32(c.esp + 0x28u);  // 005D9511 mov eax, [esp+0x28]
    c.esp = c.esp + 0x8u;  // 005D9515 add esp, 0x08
    if (c.eax <= c.ebx) {  // 005D951A jnbe 0x005D952D
        Push(c, 0x7u);  // 005D951C push 0x07
        Push(c, 0x4u);  // 005D951E push 0x04
        c.ecx = c.esp + 0x20u;  // 005D9520 lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x005D9529);  // 005D9524 call 0x00015A90
        c.ebp = R32(c.esp + 0x18u);  // 005D9529 mov ebp, [esp+0x18]
    }
    c.eax = R32(c.ebp + 0xCu);  // 005D952D mov eax, [ebp+0x0C]
    Push(c, c.eax);  // 005D9530 push eax
    CallAt(c, R32(0x922540u), 0x005D9537);  // 005D9531 call [0x00922540]
    c.eax = R32(0x921EBCu);  // 005D9537 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x4u;  // 005D953C add esp, 0x04
    if (c.eax != c.edi) {  // 005D9541 jz 0x005D9548
        c.ecx = c.eax + 0x4u;  // 005D9543 lea ecx, [eax+0x04]
        goto loc_005D954A;  // 005D9546 jmp 0x005D954A
    }
    c.ecx = 0u;  // 005D9548 xor ecx, ecx
loc_005D954A:
    Push(c, 0x80BA90u);  // 005D954A push 0x80BA90
    Push(c, c.ecx);  // 005D954F push ecx
    c.ecx = R32(c.ecx);  // 005D9550 mov ecx, [ecx]
    c.eax = c.esp;  // 005D9552 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005D9554 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 005D9558 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x005D955F);  // 005D955A call 0x0011E750
    c.eax = R32(c.esp + 0x28u);  // 005D955F mov eax, [esp+0x28]
    c.esp = c.esp + 0x8u;  // 005D9563 add esp, 0x08
    if (c.eax <= c.edi) {  // 005D9568 jnbe 0x005D957B
        Push(c, 0x4u);  // 005D956A push 0x04
        Push(c, 0x1u);  // 005D956C push 0x01
        c.ecx = c.esp + 0x20u;  // 005D956E lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x005D9577);  // 005D9572 call 0x00015A90
        c.ebp = R32(c.esp + 0x18u);  // 005D9577 mov ebp, [esp+0x18]
    }
    c.eax = R32(c.ebp);  // 005D957B mov eax, [ebp]
    Push(c, c.eax);  // 005D957E push eax
    CallAt(c, R32(0x922540u), 0x005D9585);  // 005D957F call [0x00922540]
    c.eax = R32(c.esp + 0x28u);  // 005D9585 mov eax, [esp+0x28]
    c.esp = c.esp + 0x4u;  // 005D9589 add esp, 0x04
    ua = c.eax; ub = c.edi;
    W8(c.esp + 0x50u, uint8_t(0x0u));  // 005D958E mov byte ptr [esp+0x50], 0x00
    if (ua != ub) {  // 005D9593 jz 0x005D959E
        Push(c, c.eax);  // 005D9595 push eax
        CallAt(c, 0x002F5E10, 0x005D959B);  // 005D9596 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005D959B add esp, 0x04
    }
    Push(c, c.ebp);  // 005D959E push ebp
    W32(c.esp + 0x54u, 0xFFFFFFFFu);  // 005D959F mov dword ptr [esp+0x54], 0xFFFFFFFF
    CallAt(c, 0x002F5E10, 0x005D95AC);  // 005D95A7 call 0x002F5E10
    c.ecx = R32(c.esp + 0x4Cu);  // 005D95AC mov ecx, [esp+0x4C]
    c.esp = c.esp + 0x4u;  // 005D95B0 add esp, 0x04
    c.edi = Pop(c);  // 005D95B3 pop edi
    c.esi = Pop(c);  // 005D95B4 pop esi
    c.ebp = Pop(c);  // 005D95B5 pop ebp
    W32(c.fs_base, c.ecx);  // 005D95B6 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005D95BD pop ebx
    c.esp = c.esp + 0x44u;  // 005D95BE add esp, 0x44
    return Ret(c);  // 005D95C1 ret
}

// BroLvl_gela_Event4SearchlightGuards (005DA810): calls Scr_GetEntArray ("ent_event04_searchlight_guards"), DynArray_Resize, the script interface's GScr_ForceSpawn, BroLvl_gela_WaitTriggerOff ("trig_evnt04_searchlight"), Scr_GetEntArray ("ent_evnt04_bzk_team"), DynArray_Resize, the script interface's GScr_ForceSpawn, DynArray_Resize (2 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_GetEntArray ("path_event04_drone_kill"), the script interface's ScrIface_Alloc, PtrVector_Assign_PROLOGUE_45C270, the script interface's Scr_CreateThread, Scr_GetEntArray ("ent_event04_mg"), DynArray_Resize, the script interface's Turret_SetF54, Scr_Wait, the script interface's GScr_FindZone ("gela_town"), the script interface's GameApi_SetFloat34AndBump, Scr_WaitOnObject, the script interface's GScr_GetEntArray ("ent_evnt04_searchlight"), the script interface's GScr_GetEntArray ("ent_evnt04_lightbeam"), the script interface's GScr_SetEntFlag400, Scr_WaitFrames, the script interface's GScr_GetEntArray ("searchlight_break", "pos_event04_searchlight_exp"), the script interface's GScr_PlaySound, the script interface's GScr_GetEntArray ("glass_shatter", "pos_event04_searchlight_exp"), the script interface's GScr_PlaySound, the script interface's GScr_SetModel ("p_lvl_searchlight_lg_d1"), the script interface's GScr_PlaySoundWithNotify ("GEL_ADDL07_KEL_Uptherebyt"), Scr_WaitTill, Scr_Free (2 times); sets to 1 the byte +0x48 of an object it holds (the level object for a notify); threads of BroScr_MagicBulletShieldDefault, BroLvl_gela_Event2DronesRunning; in an SEH frame, its script strings released
void BroLvl_gela_Event4SearchlightGuards(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 005DA810 push 0xFFFFFFFF
    Push(c, 0x350EE0u);  // 005DA812 push 0x350EE0
    c.eax = R32(c.fs_base);  // 005DA817 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005DA81D push eax
    W32(c.fs_base, c.esp);  // 005DA81E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 005DA825 sub esp, 0x20
    Push(c, c.ebx);  // 005DA828 push ebx
    Push(c, c.ebp);  // 005DA829 push ebp
    Push(c, c.esi);  // 005DA82A push esi
    Push(c, c.edi);  // 005DA82B push edi
    c.edi = 0u;  // 005DA82C xor edi, edi
    W32(c.esp + 0x18u, c.edi);  // 005DA82E mov [esp+0x18], edi
    W32(c.esp + 0x1Cu, c.edi);  // 005DA832 mov [esp+0x1C], edi
    W32(c.esp + 0x20u, c.edi);  // 005DA836 mov [esp+0x20], edi
    Push(c, 0x80BEE8u);  // 005DA83A push 0x80BEE8
    c.ecx = c.esp + 0x14u;  // 005DA83F lea ecx, [esp+0x14]
    W32(c.esp + 0x3Cu, c.edi);  // 005DA843 mov [esp+0x3C], edi
    CallAt(c, 0x0011EB50, 0x005DA84C);  // 005DA847 call 0x0011EB50
    Push(c, c.edi);  // 005DA84C push edi
    c.ecx = c.esp + 0x1Cu;  // 005DA84D lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005DA851 push ecx
    c.eax = 0x2D36ED4Eu;  // 005DA852 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 005DA857 push eax
    c.edx = c.esp + 0x1Cu;  // 005DA858 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005DA85C push edx
    W8(c.esp + 0x48u, uint8_t(0x1u));  // 005DA85D mov byte ptr [esp+0x48], 0x01
    CallAt(c, 0x0011F5D0, 0x005DA867);  // 005DA862 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005DA867 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005DA86A lea ecx, [esp+0x10]
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 005DA86E mov byte ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D640, 0x005DA878);  // 005DA873 call 0x0011D640
    c.ecx = R32(c.esp + 0x20u);  // 005DA878 mov ecx, [esp+0x20]
    c.eax = 0u;  // 005DA87C xor eax, eax
    c.esi = 0u;  // 005DA87E xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.edi)) ? 1u : 0u);  // 005DA882 setnle al
    if (c.eax == c.edi) goto loc_005DA8D2;  // 005DA887 jz 0x005DA8D2
    c.esp = c.esp;  // 005DA889 lea esp, [esp]
loc_005DA890:
    if (c.esi < c.ecx) {  // 005DA892 jnb 0x005DA89D
        c.eax = R32(c.esp + 0x18u);  // 005DA894 mov eax, [esp+0x18]
        c.eax = c.eax + c.esi * 4;  // 005DA898 lea eax, [eax+esi*4]
        goto loc_005DA8B5;  // 005DA89B jmp 0x005DA8B5
    }
    c.eax = c.esi + 0x1u;  // 005DA89D lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 005DA8A0 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 005DA8A3 push ecx
    Push(c, c.eax);  // 005DA8A4 push eax
    c.ecx = c.esp + 0x20u;  // 005DA8A5 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x005DA8AE);  // 005DA8A9 call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 005DA8AE mov edx, [esp+0x18]
    c.eax = c.edx + c.esi * 4;  // 005DA8B2 lea eax, [edx+esi*4]
loc_005DA8B5:
    c.eax = R32(c.eax);  // 005DA8B5 mov eax, [eax]
    Push(c, c.edi);  // 005DA8B7 push edi
    Push(c, c.eax);  // 005DA8B8 push eax
    CallAt(c, R32(0x922520u), 0x005DA8BF);  // 005DA8B9 call [0x00922520]
    c.ecx = R32(c.esp + 0x28u);  // 005DA8BF mov ecx, [esp+0x28]
    c.esp = c.esp + 0x8u;  // 005DA8C3 add esp, 0x08
    c.esi = c.esi + 1u;  // 005DA8C6 inc esi
    c.eax = 0u;  // 005DA8C7 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 005DA8CB setl al
    if (c.eax != c.edi) goto loc_005DA890;  // 005DA8D0 jnz 0x005DA890
loc_005DA8D2:
    Push(c, c.ecx);  // 005DA8D2 push ecx
    c.ecx = c.esp;  // 005DA8D3 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 005DA8D5 mov [esp+0x18], esp
    Push(c, 0x80BED0u);  // 005DA8D9 push 0x80BED0
    CallAt(c, 0x0011EB50, 0x005DA8E3);  // 005DA8DE call 0x0011EB50
    CallAt(c, 0x005BD600, 0x005DA8E8);  // 005DA8E3 call 0x005BD600
    c.esp = c.esp + 0x4u;  // 005DA8E8 add esp, 0x04
    Push(c, 0x80BEBCu);  // 005DA8EB push 0x80BEBC
    c.ecx = c.esp + 0x14u;  // 005DA8F0 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005DA8F9);  // 005DA8F4 call 0x0011EB50
    Push(c, c.edi);  // 005DA8F9 push edi
    c.ecx = c.esp + 0x1Cu;  // 005DA8FA lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005DA8FE push ecx
    c.eax = 0x2D36ED4Eu;  // 005DA8FF mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 005DA904 push eax
    c.edx = c.esp + 0x1Cu;  // 005DA905 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005DA909 push edx
    W8(c.esp + 0x48u, uint8_t(0x2u));  // 005DA90A mov byte ptr [esp+0x48], 0x02
    CallAt(c, 0x0011F5D0, 0x005DA914);  // 005DA90F call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005DA914 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005DA917 lea ecx, [esp+0x10]
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 005DA91B mov byte ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D640, 0x005DA925);  // 005DA920 call 0x0011D640
    c.ecx = R32(c.esp + 0x20u);  // 005DA925 mov ecx, [esp+0x20]
    c.eax = 0u;  // 005DA929 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.edi)) ? 1u : 0u);  // 005DA92D setnle al
    if (c.eax == c.edi) goto loc_005DAA1B;  // 005DA932 jz 0x005DAA1B
    c.ebx = 0u;  // 005DA938 xor ebx, ebx
    c.esi = 0x1u;  // 005DA93A mov esi, 0x01
loc_005DA940:
    c.ebp = c.esi - 0x1u;  // 005DA940 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 005DA945 jnb 0x005DA94F
        c.eax = R32(c.esp + 0x18u);  // 005DA947 mov eax, [esp+0x18]
        c.eax = c.eax + c.ebx;  // 005DA94B add eax, ebx
        goto loc_005DA964;  // 005DA94D jmp 0x005DA964
    }
    c.ecx = c.esi + 0x3u;  // 005DA94F lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 005DA952 push ecx
    Push(c, c.esi);  // 005DA953 push esi
    c.ecx = c.esp + 0x20u;  // 005DA954 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x005DA95D);  // 005DA958 call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 005DA95D mov edx, [esp+0x18]
    c.eax = c.ebx + c.edx * 1;  // 005DA961 lea eax, [ebx+edx*1]
loc_005DA964:
    c.eax = R32(c.eax);  // 005DA964 mov eax, [eax]
    Push(c, c.edi);  // 005DA966 push edi
    Push(c, c.eax);  // 005DA967 push eax
    CallAt(c, R32(0x922520u), 0x005DA96E);  // 005DA968 call [0x00922520]
    c.edi = R32(0x921EBCu);  // 005DA96E mov edi, [0x00921EBC]
    c.edi = c.edi + 0x870u;  // 005DA974 add edi, 0x870
    W32(c.esp + 0x1Cu, c.eax);  // 005DA97A mov [esp+0x1C], eax
    c.eax = R32(c.edi + 0x8u);  // 005DA97E mov eax, [edi+0x08]
    c.esp = c.esp + 0x8u;  // 005DA981 add esp, 0x08
    if (c.ebp >= c.eax) {  // 005DA986 jb 0x005DA994
        c.eax = c.esi + 0x3u;  // 005DA988 lea eax, [esi+0x03]
        Push(c, c.eax);  // 005DA98B push eax
        Push(c, c.esi);  // 005DA98C push esi
        c.ecx = c.edi;  // 005DA98D mov ecx, edi
        CallAt(c, 0x00015A90, 0x005DA994);  // 005DA98F call 0x00015A90
    }
    c.eax = R32(c.edi);  // 005DA994 mov eax, [edi]
    c.ecx = R32(c.esp + 0x14u);  // 005DA996 mov ecx, [esp+0x14]
    c.eax = c.eax + c.ebx;  // 005DA99A add eax, ebx
    W32(c.eax, c.ecx);  // 005DA99C mov [eax], ecx
    c.edi = R32(0x921EBCu);  // 005DA99E mov edi, [0x00921EBC]
    c.eax = R32(c.edi + 0x878u);  // 005DA9A4 mov eax, [edi+0x878]
    c.edi = c.edi + 0x870u;  // 005DA9AA add edi, 0x870
    if (c.ebp >= c.eax) {  // 005DA9B2 jb 0x005DA9C0
        c.edx = c.esi + 0x3u;  // 005DA9B4 lea edx, [esi+0x03]
        Push(c, c.edx);  // 005DA9B7 push edx
        Push(c, c.esi);  // 005DA9B8 push esi
        c.ecx = c.edi;  // 005DA9B9 mov ecx, edi
        CallAt(c, 0x00015A90, 0x005DA9C0);  // 005DA9BB call 0x00015A90
    }
    c.eax = R32(c.edi);  // 005DA9C0 mov eax, [edi]
    c.edi = R32(c.eax + c.ebx * 1);  // 005DA9C2 mov edi, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 005DA9C5 add eax, ebx
    Push(c, 0xCu);  // 005DA9C7 push 0x0C
    CallAt(c, R32(0x922928u), 0x005DA9CF);  // 005DA9C9 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005DA9CF add esp, 0x04
    if (c.eax != 0) {  // 005DA9D4 jz 0x005DA9E8
        W32(c.eax, 0x7F5BA0u);  // 005DA9D6 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x1A95A0u);  // 005DA9DC mov dword ptr [eax+0x04], 0x1A95A0
        W32(c.eax + 0x8u, c.edi);  // 005DA9E3 mov [eax+0x08], edi
        goto loc_005DA9EA;  // 005DA9E6 jmp 0x005DA9EA
    }
    c.eax = 0u;  // 005DA9E8 xor eax, eax
loc_005DA9EA:
    Push(c, 0x0u);  // 005DA9EA push 0x00
    Push(c, c.eax);  // 005DA9EC push eax
    Push(c, c.edi);  // 005DA9ED push edi
    Push(c, 0x0u);  // 005DA9EE push 0x00
    Push(c, 0x0u);  // 005DA9F0 push 0x00
    Push(c, 0x0u);  // 005DA9F2 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005DA9FA);  // 005DA9F4 call [0x0092216C]
    c.ecx = R32(c.esp + 0x38u);  // 005DA9FA mov ecx, [esp+0x38]
    c.esp = c.esp + 0x18u;  // 005DA9FE add esp, 0x18
    c.esi = c.esi + 1u;  // 005DAA01 inc esi
    c.edx = 0u;  // 005DAA02 xor edx, edx
    c.eax = c.esi - 0x1u;  // 005DAA04 lea eax, [esi-0x01]
    c.ebx = c.ebx + 0x4u;  // 005DAA07 add ebx, 0x04
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 005DAA0C setl dl
    c.edi = 0u;  // 005DAA0F xor edi, edi
    c.eax = c.edx;  // 005DAA11 mov eax, edx
    if (c.eax != 0) goto loc_005DA940;  // 005DAA15 jnz 0x005DA940
loc_005DAA1B:
    Push(c, 0x80BEA4u);  // 005DAA1B push 0x80BEA4
    c.ecx = c.esp + 0x14u;  // 005DAA20 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005DAA29);  // 005DAA24 call 0x0011EB50
    Push(c, c.edi);  // 005DAA29 push edi
    c.ecx = c.esp + 0x1Cu;  // 005DAA2A lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005DAA2E push ecx
    c.eax = 0x2D36ED4Eu;  // 005DAA2F mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 005DAA34 push eax
    c.edx = c.esp + 0x1Cu;  // 005DAA35 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005DAA39 push edx
    W8(c.esp + 0x48u, uint8_t(0x3u));  // 005DAA3A mov byte ptr [esp+0x48], 0x03
    CallAt(c, 0x0011F5D0, 0x005DAA44);  // 005DAA3F call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005DAA44 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005DAA47 lea ecx, [esp+0x10]
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 005DAA4B mov byte ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D640, 0x005DAA55);  // 005DAA50 call 0x0011D640
    c.eax = R32(0x921EBCu);  // 005DAA55 mov eax, [0x00921EBC]
    if (c.eax != c.edi) {  // 005DAA5C jz 0x005DAA63
        c.eax = c.eax + 0x4u;  // 005DAA5E add eax, 0x04
        goto loc_005DAA65;  // 005DAA61 jmp 0x005DAA65
    }
    c.eax = 0u;  // 005DAA63 xor eax, eax
loc_005DAA65:
    c.ebx = R32(c.eax);  // 005DAA65 mov ebx, [eax]
    Push(c, 0x1Cu);  // 005DAA67 push 0x1C
    CallAt(c, R32(0x922928u), 0x005DAA6F);  // 005DAA69 call [0x00922928]
    c.esi = c.eax;  // 005DAA6F mov esi, eax
    c.esp = c.esp + 0x4u;  // 005DAA71 add esp, 0x04
    W32(c.esp + 0x14u, c.esi);  // 005DAA74 mov [esp+0x14], esi
    if (c.esi != c.edi) {  // 005DAA7A jz 0x005DAAAF
        W32(c.esi, 0x7F5F90u);  // 005DAA7C mov dword ptr [esi], 0x7F5F90
        W32(c.esi + 0x4u, 0x5CCCD0u);  // 005DAA82 mov dword ptr [esi+0x04], 0x5CCCD0
        c.ecx = c.esi + 0xCu;  // 005DAA89 lea ecx, [esi+0x0C]
        W32(c.esi + 0x8u, c.ebx);  // 005DAA8C mov [esi+0x08], ebx
        c.eax = c.esp + 0x18u;  // 005DAA8F lea eax, [esp+0x18]
        Push(c, c.eax);  // 005DAA93 push eax
        W8(c.esp + 0x3Cu, uint8_t(0x5u));  // 005DAA94 mov byte ptr [esp+0x3C], 0x05
        W32(c.ecx, c.edi);  // 005DAA99 mov [ecx], edi
        W32(c.ecx + 0x4u, c.edi);  // 005DAA9B mov [ecx+0x04], edi
        W32(c.ecx + 0x8u, c.edi);  // 005DAA9E mov [ecx+0x08], edi
        CallAt(c, 0x0045C270, 0x005DAAA6);  // 005DAAA1 call 0x0045C270
        W32(c.esi + 0x18u, 0xCu);  // 005DAAA6 mov dword ptr [esi+0x18], 0x0C
        goto loc_005DAAB1;  // 005DAAAD jmp 0x005DAAB1
    }
    c.esi = 0u;  // 005DAAAF xor esi, esi
loc_005DAAB1:
    Push(c, c.edi);  // 005DAAB1 push edi
    Push(c, c.esi);  // 005DAAB2 push esi
    Push(c, c.ebx);  // 005DAAB3 push ebx
    Push(c, c.edi);  // 005DAAB4 push edi
    Push(c, c.edi);  // 005DAAB5 push edi
    Push(c, c.edi);  // 005DAAB6 push edi
    W8(c.esp + 0x50u, uint8_t(0x0u));  // 005DAAB7 mov byte ptr [esp+0x50], 0x00
    CallAt(c, R32(0x92216Cu), 0x005DAAC2);  // 005DAABC call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005DAAC2 add esp, 0x18
    W32(c.esp + 0x24u, c.edi);  // 005DAAC5 mov [esp+0x24], edi
    W32(c.esp + 0x28u, c.edi);  // 005DAAC9 mov [esp+0x28], edi
    W32(c.esp + 0x2Cu, c.edi);  // 005DAACD mov [esp+0x2C], edi
    SetLow8(c.ebx, 0x6u);  // 005DAAD1 mov bl, 0x06
    Push(c, 0x80AD4Cu);  // 005DAAD3 push 0x80AD4C
    c.ecx = c.esp + 0x14u;  // 005DAAD8 lea ecx, [esp+0x14]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 005DAADC mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011EB50, 0x005DAAE5);  // 005DAAE0 call 0x0011EB50
    Push(c, c.edi);  // 005DAAE5 push edi
    c.ecx = c.esp + 0x28u;  // 005DAAE6 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 005DAAEA push ecx
    c.eax = 0x2D36ED4Eu;  // 005DAAEB mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 005DAAF0 push eax
    c.edx = c.esp + 0x1Cu;  // 005DAAF1 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005DAAF5 push edx
    W8(c.esp + 0x48u, uint8_t(0x7u));  // 005DAAF6 mov byte ptr [esp+0x48], 0x07
    CallAt(c, 0x0011F5D0, 0x005DAB00);  // 005DAAFB call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005DAB00 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005DAB03 lea ecx, [esp+0x10]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 005DAB07 mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x005DAB10);  // 005DAB0B call 0x0011D640
    c.ecx = R32(c.esp + 0x2Cu);  // 005DAB10 mov ecx, [esp+0x2C]
    c.eax = 0u;  // 005DAB14 xor eax, eax
    c.esi = 0u;  // 005DAB16 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.edi)) ? 1u : 0u);  // 005DAB1A setnle al
    if (c.eax == c.edi) goto loc_005DAB67;  // 005DAB1F jz 0x005DAB67
loc_005DAB21:
    if (c.esi < c.ecx) {  // 005DAB23 jnb 0x005DAB2E
        c.eax = R32(c.esp + 0x24u);  // 005DAB25 mov eax, [esp+0x24]
        c.eax = c.eax + c.esi * 4;  // 005DAB29 lea eax, [eax+esi*4]
        goto loc_005DAB46;  // 005DAB2C jmp 0x005DAB46
    }
    c.eax = c.esi + 0x1u;  // 005DAB2E lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 005DAB31 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 005DAB34 push ecx
    Push(c, c.eax);  // 005DAB35 push eax
    c.ecx = c.esp + 0x2Cu;  // 005DAB36 lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x005DAB3F);  // 005DAB3A call 0x00015A90
    c.edx = R32(c.esp + 0x24u);  // 005DAB3F mov edx, [esp+0x24]
    c.eax = c.edx + c.esi * 4;  // 005DAB43 lea eax, [edx+esi*4]
loc_005DAB46:
    c.eax = R32(c.eax);  // 005DAB46 mov eax, [eax]
    Push(c, 0x3F000000u);  // 005DAB48 push 0x3F000000
    Push(c, c.eax);  // 005DAB4D push eax
    CallAt(c, R32(0x9225A4u), 0x005DAB54);  // 005DAB4E call [0x009225A4]
    c.ecx = R32(c.esp + 0x34u);  // 005DAB54 mov ecx, [esp+0x34]
    c.esp = c.esp + 0x8u;  // 005DAB58 add esp, 0x08
    c.esi = c.esi + 1u;  // 005DAB5B inc esi
    c.eax = 0u;  // 005DAB5C xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 005DAB60 setl al
    if (c.eax != c.edi) goto loc_005DAB21;  // 005DAB65 jnz 0x005DAB21
loc_005DAB67:
    Push(c, 0x40400000u);  // 005DAB67 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x005DAB71);  // 005DAB6C call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005DAB71 add esp, 0x04
    Push(c, 0x80BE98u);  // 005DAB74 push 0x80BE98
    c.ecx = c.esp + 0x14u;  // 005DAB79 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005DAB82);  // 005DAB7D call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 005DAB82 lea eax, [esp+0x10]
    Push(c, c.eax);  // 005DAB86 push eax
    W8(c.esp + 0x3Cu, uint8_t(0x8u));  // 005DAB87 mov byte ptr [esp+0x3C], 0x08
    CallAt(c, R32(0x922494u), 0x005DAB92);  // 005DAB8C call [0x00922494]
    c.esi = c.eax;  // 005DAB92 mov esi, eax
    Push(c, c.edi);  // 005DAB94 push edi
    Push(c, c.esi);  // 005DAB95 push esi
    CallAt(c, R32(0x9224A4u), 0x005DAB9C);  // 005DAB96 call [0x009224A4]
    Push(c, c.esi);  // 005DAB9C push esi
    CallAt(c, 0x0011E780, 0x005DABA2);  // 005DAB9D call 0x0011E780
    c.esp = c.esp + 0x10u;  // 005DABA2 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005DABA5 lea ecx, [esp+0x10]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 005DABA9 mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x005DABB2);  // 005DABAD call 0x0011D640
    Push(c, 0x80BE80u);  // 005DABB2 push 0x80BE80
    c.ecx = c.esp + 0x14u;  // 005DABB7 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005DABC0);  // 005DABBB call 0x0011EB50
    Push(c, c.edi);  // 005DABC0 push edi
    Push(c, c.edi);  // 005DABC1 push edi
    Push(c, c.edi);  // 005DABC2 push edi
    c.ecx = c.esp + 0x1Cu;  // 005DABC3 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005DABC7 push 0xD786B4C
    Push(c, c.ecx);  // 005DABCC push ecx
    W8(c.esp + 0x4Cu, uint8_t(0x9u));  // 005DABCD mov byte ptr [esp+0x4C], 0x09
    CallAt(c, R32(0x9221C4u), 0x005DABD8);  // 005DABD2 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005DABD8 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005DABDB lea ecx, [esp+0x10]
    c.edi = c.eax;  // 005DABDF mov edi, eax
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 005DABE1 mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x005DABEA);  // 005DABE5 call 0x0011D640
    Push(c, 0x80BE68u);  // 005DABEA push 0x80BE68
    c.ecx = c.esp + 0x14u;  // 005DABEF lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005DABF8);  // 005DABF3 call 0x0011EB50
    Push(c, 0x0u);  // 005DABF8 push 0x00
    Push(c, 0x0u);  // 005DABFA push 0x00
    Push(c, 0x0u);  // 005DABFC push 0x00
    c.edx = c.esp + 0x1Cu;  // 005DABFE lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005DAC02 push 0xD786B4C
    Push(c, c.edx);  // 005DAC07 push edx
    W8(c.esp + 0x4Cu, uint8_t(0xAu));  // 005DAC08 mov byte ptr [esp+0x4C], 0x0A
    CallAt(c, R32(0x9221C4u), 0x005DAC13);  // 005DAC0D call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005DAC13 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005DAC16 lea ecx, [esp+0x10]
    c.ebp = c.eax;  // 005DAC1A mov ebp, eax
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 005DAC1C mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x005DAC25);  // 005DAC20 call 0x0011D640
    Push(c, c.ebp);  // 005DAC25 push ebp
    CallAt(c, R32(0x922568u), 0x005DAC2C);  // 005DAC26 call [0x00922568]
    Push(c, 0x0u);  // 005DAC2C push 0x00
    CallAt(c, 0x0011E540, 0x005DAC33);  // 005DAC2E call 0x0011E540
    c.esp = c.esp + 0x8u;  // 005DAC33 add esp, 0x08
    Push(c, 0x80BE54u);  // 005DAC36 push 0x80BE54
    c.ecx = c.esp + 0x18u;  // 005DAC3B lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005DAC44);  // 005DAC3F call 0x0011EB50
    Push(c, 0x80BE38u);  // 005DAC44 push 0x80BE38
    c.ecx = c.esp + 0x14u;  // 005DAC49 lea ecx, [esp+0x14]
    W8(c.esp + 0x3Cu, uint8_t(0xBu));  // 005DAC4D mov byte ptr [esp+0x3C], 0x0B
    CallAt(c, 0x0011EB50, 0x005DAC57);  // 005DAC52 call 0x0011EB50
    Push(c, 0x0u);  // 005DAC57 push 0x00
    Push(c, 0x0u);  // 005DAC59 push 0x00
    Push(c, 0x0u);  // 005DAC5B push 0x00
    c.eax = c.esp + 0x1Cu;  // 005DAC5D lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005DAC61 push 0xD786B4C
    Push(c, c.eax);  // 005DAC66 push eax
    W8(c.esp + 0x4Cu, uint8_t(0xCu));  // 005DAC67 mov byte ptr [esp+0x4C], 0x0C
    CallAt(c, R32(0x9221C4u), 0x005DAC72);  // 005DAC6C call [0x009221C4]
    Push(c, 0x0u);  // 005DAC72 push 0x00
    Push(c, 0x0u);  // 005DAC74 push 0x00
    Push(c, 0x0u);  // 005DAC76 push 0x00
    c.ecx = c.esp + 0x34u;  // 005DAC78 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 005DAC7C push ecx
    Push(c, c.eax);  // 005DAC7D push eax
    CallAt(c, R32(0x9221DCu), 0x005DAC84);  // 005DAC7E call [0x009221DC]
    c.esp = c.esp + 0x28u;  // 005DAC84 add esp, 0x28
    c.ecx = c.esp + 0x10u;  // 005DAC87 lea ecx, [esp+0x10]
    W8(c.esp + 0x38u, uint8_t(0xBu));  // 005DAC8B mov byte ptr [esp+0x38], 0x0B
    CallAt(c, 0x0011D640, 0x005DAC95);  // 005DAC90 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 005DAC95 lea ecx, [esp+0x14]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 005DAC99 mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x005DACA2);  // 005DAC9D call 0x0011D640
    Push(c, 0x7F99BCu);  // 005DACA2 push 0x7F99BC
    c.ecx = c.esp + 0x14u;  // 005DACA7 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005DACB0);  // 005DACAB call 0x0011EB50
    Push(c, 0x80BE38u);  // 005DACB0 push 0x80BE38
    c.ecx = c.esp + 0x18u;  // 005DACB5 lea ecx, [esp+0x18]
    W8(c.esp + 0x3Cu, uint8_t(0xDu));  // 005DACB9 mov byte ptr [esp+0x3C], 0x0D
    CallAt(c, 0x0011EB50, 0x005DACC3);  // 005DACBE call 0x0011EB50
    Push(c, 0x0u);  // 005DACC3 push 0x00
    Push(c, 0x0u);  // 005DACC5 push 0x00
    Push(c, 0x0u);  // 005DACC7 push 0x00
    c.edx = c.esp + 0x20u;  // 005DACC9 lea edx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 005DACCD push 0xD786B4C
    Push(c, c.edx);  // 005DACD2 push edx
    W8(c.esp + 0x4Cu, uint8_t(0xEu));  // 005DACD3 mov byte ptr [esp+0x4C], 0x0E
    CallAt(c, R32(0x9221C4u), 0x005DACDE);  // 005DACD8 call [0x009221C4]
    Push(c, 0x0u);  // 005DACDE push 0x00
    Push(c, 0x0u);  // 005DACE0 push 0x00
    Push(c, 0x0u);  // 005DACE2 push 0x00
    c.ecx = c.esp + 0x30u;  // 005DACE4 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 005DACE8 push ecx
    Push(c, c.eax);  // 005DACE9 push eax
    CallAt(c, R32(0x9221DCu), 0x005DACF0);  // 005DACEA call [0x009221DC]
    c.esp = c.esp + 0x28u;  // 005DACF0 add esp, 0x28
    c.ecx = c.esp + 0x14u;  // 005DACF3 lea ecx, [esp+0x14]
    W8(c.esp + 0x38u, uint8_t(0xDu));  // 005DACF7 mov byte ptr [esp+0x38], 0x0D
    CallAt(c, 0x0011D640, 0x005DAD01);  // 005DACFC call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 005DAD01 lea ecx, [esp+0x10]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 005DAD05 mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x005DAD0E);  // 005DAD09 call 0x0011D640
    Push(c, 0x80BE20u);  // 005DAD0E push 0x80BE20
    c.ecx = c.esp + 0x18u;  // 005DAD13 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005DAD1C);  // 005DAD17 call 0x0011EB50
    Push(c, c.esi);  // 005DAD1C push esi
    c.edx = c.esp + 0x18u;  // 005DAD1D lea edx, [esp+0x18]
    Push(c, c.edx);  // 005DAD21 push edx
    Push(c, c.edi);  // 005DAD22 push edi
    W8(c.esp + 0x44u, uint8_t(0xFu));  // 005DAD23 mov byte ptr [esp+0x44], 0x0F
    CallAt(c, R32(0x922548u), 0x005DAD2E);  // 005DAD28 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 005DAD2E add esp, 0x0C
    c.ecx = c.esp + 0x14u;  // 005DAD31 lea ecx, [esp+0x14]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 005DAD35 mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x005DAD3E);  // 005DAD39 call 0x0011D640
    Push(c, 0x80BE04u);  // 005DAD3E push 0x80BE04
    c.ecx = c.esp + 0x18u;  // 005DAD43 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005DAD4C);  // 005DAD47 call 0x0011EB50
    c.eax = R32(0x921EBCu);  // 005DAD4C mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x840u);  // 005DAD51 mov eax, [eax+0x840]
    Push(c, 0x0u);  // 005DAD57 push 0x00
    Push(c, 0x9BCFE79Fu);  // 005DAD59 push 0x9BCFE79F
    c.ecx = c.esp + 0x1Cu;  // 005DAD5E lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005DAD62 push ecx
    Push(c, c.eax);  // 005DAD63 push eax
    W8(c.esp + 0x48u, uint8_t(0x10u));  // 005DAD64 mov byte ptr [esp+0x48], 0x10
    CallAt(c, R32(0x92220Cu), 0x005DAD6F);  // 005DAD69 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005DAD6F add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 005DAD72 lea ecx, [esp+0x14]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 005DAD76 mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x005DAD7F);  // 005DAD7A call 0x0011D640
    c.edx = R32(0x921EBCu);  // 005DAD7F mov edx, [0x00921EBC]
    c.eax = 0x9BCFE79Fu;  // 005DAD85 mov eax, 0x9BCFE79F
    Push(c, c.eax);  // 005DAD8A push eax
    Push(c, c.ecx);  // 005DAD8B push ecx
    c.ecx = R32(c.edx + 0x840u);  // 005DAD8C mov ecx, [edx+0x840]
    c.eax = c.esp;  // 005DAD92 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005DAD94 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 005DAD98 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005DAD9F);  // 005DAD9A call 0x0011E570
    c.eax = R32(c.esp + 0x2Cu);  // 005DAD9F mov eax, [esp+0x2C]
    c.esp = c.esp + 0x8u;  // 005DADA3 add esp, 0x08
    ua = c.eax;
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 005DADA8 mov byte ptr [esp+0x38], 0x00
    if (ua != 0) {  // 005DADAD jz 0x005DADB8
        Push(c, c.eax);  // 005DADAF push eax
        CallAt(c, 0x002F5E10, 0x005DADB5);  // 005DADB0 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005DADB5 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x18u);  // 005DADB8 mov eax, [esp+0x18]
    ua = c.eax;
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 005DADBE mov dword ptr [esp+0x38], 0xFFFFFFFF
    if (ua != 0) {  // 005DADC6 jz 0x005DADD1
        Push(c, c.eax);  // 005DADC8 push eax
        CallAt(c, 0x002F5E10, 0x005DADCE);  // 005DADC9 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005DADCE add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x30u);  // 005DADD1 mov ecx, [esp+0x30]
    c.edi = Pop(c);  // 005DADD5 pop edi
    c.esi = Pop(c);  // 005DADD6 pop esi
    c.ebp = Pop(c);  // 005DADD7 pop ebp
    W32(c.fs_base, c.ecx);  // 005DADD8 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005DADDF pop ebx
    c.esp = c.esp + 0x2Cu;  // 005DADE0 add esp, 0x2C
    return Ret(c);  // 005DADE3 ret
}

// BroLvl_gela_HanomagPassengers (005DCAE0): calls Scr_GetEntArray, DynArray_Resize, the script interface's GScr_ForceSpawn, DynArray_Resize (2 times), ScrWait_NotifyName ("finished spawning"), DynArray_Resize ("hano_passenger"), the script interface's ScrEnt_SetAnimname, DynArray_Resize, the script interface's ScrActor_SetFloat_7e4, DynArray_Resize, the script interface's ScrSentient_SetFloat_18, DynArray_Resize, the script interface's ScrActor_SetInt_7e8, DynArray_Resize, the script interface's Actor_SetAllowedStances, DynArray_Resize, ScrCall_ScrEnt_GetTarget, DynArray_Resize, the script interface's GScr_IsAlive, DynArray_Resize ("targetname"), ScrCall_ScrEnt_GetTarget, the script interface's GScr_GetNode, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, DynArray_Resize ("targetname"), ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrCall_ScrPathNode_GetTarget, the script interface's GScr_GetNode, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, DynArray_Resize (2 times), ScrField_Slot_B6ABDC5E ("tag_passenger6"), DynArray_Resize (2 times), ScrField_Slot_B6ABDC5E, DynArray_Resize, the script interface's GScr_LinkToTagWithOffset, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Free (2 times); sets to 1 the byte +0x68 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_gela_HanomagPassengers(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005DCAE0 push 0xFFFFFFFF
    Push(c, 0x351136u);  // 005DCAE2 push 0x351136
    c.eax = R32(c.fs_base);  // 005DCAE7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005DCAED push eax
    W32(c.fs_base, c.esp);  // 005DCAEE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x50u;  // 005DCAF5 sub esp, 0x50
    Push(c, c.ebx);  // 005DCAF8 push ebx
    Push(c, c.ebp);  // 005DCAF9 push ebp
    Push(c, c.esi);  // 005DCAFA push esi
    Push(c, c.edi);  // 005DCAFB push edi
    c.esi = 0u;  // 005DCAFC xor esi, esi
    c.ebx = 0u;  // 005DCAFE xor ebx, ebx
    W32(c.esp + 0x68u, c.esi);  // 005DCB00 mov [esp+0x68], esi
    W32(c.esp + 0x30u, c.ebx);  // 005DCB04 mov [esp+0x30], ebx
    W32(c.esp + 0x34u, c.esi);  // 005DCB08 mov [esp+0x34], esi
    W32(c.esp + 0x38u, c.esi);  // 005DCB0C mov [esp+0x38], esi
    W32(c.esp + 0x3Cu, c.esi);  // 005DCB10 mov [esp+0x3C], esi
    W32(c.esp + 0x40u, c.esi);  // 005DCB14 mov [esp+0x40], esi
    W32(c.esp + 0x44u, c.esi);  // 005DCB18 mov [esp+0x44], esi
    Push(c, c.esi);  // 005DCB1C push esi
    c.ecx = c.esp + 0x40u;  // 005DCB1D lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 005DCB21 push ecx
    c.eax = 0xD786B4Cu;  // 005DCB22 mov eax, 0xD786B4C
    Push(c, c.eax);  // 005DCB27 push eax
    c.edx = c.esp + 0x80u;  // 005DCB28 lea edx, [esp+0x80]
    Push(c, c.edx);  // 005DCB2F push edx
    W8(c.esp + 0x78u, uint8_t(0x2u));  // 005DCB30 mov byte ptr [esp+0x78], 0x02
    CallAt(c, 0x0011F5D0, 0x005DCB3A);  // 005DCB35 call 0x0011F5D0
    c.ecx = R32(c.esp + 0x54u);  // 005DCB3A mov ecx, [esp+0x54]
    c.eax = 0u;  // 005DCB3E xor eax, eax
    c.esp = c.esp + 0x10u;  // 005DCB40 add esp, 0x10
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.esi)) ? 1u : 0u);  // 005DCB45 setnle al
    if (c.eax == c.esi) goto loc_005DCFA6;  // 005DCB4A jz 0x005DCFA6
    c.ebp = 0u;  // 005DCB50 xor ebp, ebp
    c.esi = 0x1u;  // 005DCB52 mov esi, 0x01
loc_005DCB57:
    c.edi = c.esi - 0x1u;  // 005DCB57 lea edi, [esi-0x01]
    if (c.edi < c.ecx) {  // 005DCB5C jnb 0x005DCB66
        c.eax = R32(c.esp + 0x3Cu);  // 005DCB5E mov eax, [esp+0x3C]
        c.eax = c.eax + c.ebp;  // 005DCB62 add eax, ebp
        goto loc_005DCB7B;  // 005DCB64 jmp 0x005DCB7B
    }
    c.ecx = c.esi + 0x3u;  // 005DCB66 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 005DCB69 push ecx
    Push(c, c.esi);  // 005DCB6A push esi
    c.ecx = c.esp + 0x44u;  // 005DCB6B lea ecx, [esp+0x44]
    CallAt(c, 0x00015A90, 0x005DCB74);  // 005DCB6F call 0x00015A90
    c.edx = R32(c.esp + 0x3Cu);  // 005DCB74 mov edx, [esp+0x3C]
    c.eax = c.edx + c.ebp * 1;  // 005DCB78 lea eax, [edx+ebp*1]
loc_005DCB7B:
    c.eax = R32(c.eax);  // 005DCB7B mov eax, [eax]
    Push(c, 0x0u);  // 005DCB7D push 0x00
    Push(c, c.eax);  // 005DCB7F push eax
    CallAt(c, R32(0x922520u), 0x005DCB86);  // 005DCB80 call [0x00922520]
    W32(c.esp + 0x20u, c.eax);  // 005DCB86 mov [esp+0x20], eax
    c.eax = R32(c.esp + 0x40u);  // 005DCB8A mov eax, [esp+0x40]
    c.esp = c.esp + 0x8u;  // 005DCB8E add esp, 0x08
    if (c.edi >= c.eax) {  // 005DCB93 jb 0x005DCBA7
        c.eax = c.esi + 0x3u;  // 005DCB95 lea eax, [esi+0x03]
        Push(c, c.eax);  // 005DCB98 push eax
        Push(c, c.esi);  // 005DCB99 push esi
        c.ecx = c.esp + 0x38u;  // 005DCB9A lea ecx, [esp+0x38]
        CallAt(c, 0x00015A90, 0x005DCBA3);  // 005DCB9E call 0x00015A90
        c.ebx = R32(c.esp + 0x30u);  // 005DCBA3 mov ebx, [esp+0x30]
    }
    c.ecx = R32(c.esp + 0x18u);  // 005DCBA7 mov ecx, [esp+0x18]
    c.edi = c.ebx + c.ebp * 1;  // 005DCBAB lea edi, [ebx+ebp*1]
    W32(c.edi, c.ecx);  // 005DCBAE mov [edi], ecx
    c.ecx = R32(c.esp + 0x38u);  // 005DCBB0 mov ecx, [esp+0x38]
    c.eax = c.esi - 0x1u;  // 005DCBB4 lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 005DCBB9 jb 0x005DCBD0
        c.edx = c.esi + 0x3u;  // 005DCBBB lea edx, [esi+0x03]
        Push(c, c.edx);  // 005DCBBE push edx
        Push(c, c.esi);  // 005DCBBF push esi
        c.ecx = c.esp + 0x38u;  // 005DCBC0 lea ecx, [esp+0x38]
        CallAt(c, 0x00015A90, 0x005DCBC9);  // 005DCBC4 call 0x00015A90
        c.ebx = R32(c.esp + 0x30u);  // 005DCBC9 mov ebx, [esp+0x30]
        c.edi = c.ebx + c.ebp * 1;  // 005DCBCD lea edi, [ebx+ebp*1]
    }
    Push(c, 0x7F6000u);  // 005DCBD0 push 0x7F6000
    Push(c, c.ecx);  // 005DCBD5 push ecx
    c.ecx = R32(c.edi);  // 005DCBD6 mov ecx, [edi]
    c.eax = c.esp;  // 005DCBD8 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 005DCBDA mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 005DCBDE mov [eax], ecx
    CallAt(c, 0x0011E750, 0x005DCBE5);  // 005DCBE0 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 005DCBE5 add esp, 0x08
    Push(c, 0x80C334u);  // 005DCBE8 push 0x80C334
    c.ecx = c.esp + 0x18u;  // 005DCBED lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005DCBF6);  // 005DCBF1 call 0x0011EB50
    c.ecx = R32(c.esp + 0x38u);  // 005DCBF6 mov ecx, [esp+0x38]
    c.eax = c.esi - 0x1u;  // 005DCBFA lea eax, [esi-0x01]
    ua = c.eax; ub = c.ecx;
    W8(c.esp + 0x68u, uint8_t(0x3u));  // 005DCBFF mov byte ptr [esp+0x68], 0x03
    if (ua >= ub) {  // 005DCC04 jb 0x005DCC1B
        c.edx = c.esi + 0x3u;  // 005DCC06 lea edx, [esi+0x03]
        Push(c, c.edx);  // 005DCC09 push edx
        Push(c, c.esi);  // 005DCC0A push esi
        c.ecx = c.esp + 0x38u;  // 005DCC0B lea ecx, [esp+0x38]
        CallAt(c, 0x00015A90, 0x005DCC14);  // 005DCC0F call 0x00015A90
        c.ebx = R32(c.esp + 0x30u);  // 005DCC14 mov ebx, [esp+0x30]
        c.edi = c.ebx + c.ebp * 1;  // 005DCC18 lea edi, [ebx+ebp*1]
    }
    Push(c, c.ecx);  // 005DCC1B push ecx
    c.eax = c.esp + 0x18u;  // 005DCC1C lea eax, [esp+0x18]
    c.ecx = c.esp;  // 005DCC20 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005DCC22 mov [esp+0x1C], esp
    Push(c, c.eax);  // 005DCC26 push eax
    CallAt(c, 0x0011D5E0, 0x005DCC2C);  // 005DCC27 call 0x0011D5E0
    c.eax = c.edi;  // 005DCC2C mov eax, edi
    c.ecx = R32(c.eax);  // 005DCC2E mov ecx, [eax]
    Push(c, c.ecx);  // 005DCC30 push ecx
    CallAt(c, R32(0x922C44u), 0x005DCC37);  // 005DCC31 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 005DCC37 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 005DCC3A lea ecx, [esp+0x14]
    W8(c.esp + 0x68u, uint8_t(0x2u));  // 005DCC3E mov byte ptr [esp+0x68], 0x02
    CallAt(c, 0x0011D640, 0x005DCC48);  // 005DCC43 call 0x0011D640
    c.ecx = R32(c.esp + 0x38u);  // 005DCC48 mov ecx, [esp+0x38]
    c.eax = c.esi - 0x1u;  // 005DCC4C lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 005DCC51 jb 0x005DCC68
        c.edx = c.esi + 0x3u;  // 005DCC53 lea edx, [esi+0x03]
        Push(c, c.edx);  // 005DCC56 push edx
        Push(c, c.esi);  // 005DCC57 push esi
        c.ecx = c.esp + 0x38u;  // 005DCC58 lea ecx, [esp+0x38]
        CallAt(c, 0x00015A90, 0x005DCC61);  // 005DCC5C call 0x00015A90
        c.ebx = R32(c.esp + 0x30u);  // 005DCC61 mov ebx, [esp+0x30]
        c.edi = c.ebx + c.ebp * 1;  // 005DCC65 lea edi, [ebx+ebp*1]
    }
    c.eax = R32(c.edi);  // 005DCC68 mov eax, [edi]
    Push(c, 0x461C4000u);  // 005DCC6A push 0x461C4000
    Push(c, c.eax);  // 005DCC6F push eax
    CallAt(c, R32(0x922D0Cu), 0x005DCC76);  // 005DCC70 call [0x00922D0C]
    c.ecx = R32(c.esp + 0x40u);  // 005DCC76 mov ecx, [esp+0x40]
    c.eax = c.esi - 0x1u;  // 005DCC7A lea eax, [esi-0x01]
    c.esp = c.esp + 0x8u;  // 005DCC7D add esp, 0x08
    if (c.eax >= c.ecx) {  // 005DCC82 jb 0x005DCC99
        c.ecx = c.esi + 0x3u;  // 005DCC84 lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 005DCC87 push ecx
        Push(c, c.esi);  // 005DCC88 push esi
        c.ecx = c.esp + 0x38u;  // 005DCC89 lea ecx, [esp+0x38]
        CallAt(c, 0x00015A90, 0x005DCC92);  // 005DCC8D call 0x00015A90
        c.ebx = R32(c.esp + 0x30u);  // 005DCC92 mov ebx, [esp+0x30]
        c.edi = c.ebx + c.ebp * 1;  // 005DCC96 lea edi, [ebx+ebp*1]
    }
    c.edx = R32(c.edi);  // 005DCC99 mov edx, [edi]
    Push(c, 0x40800000u);  // 005DCC9B push 0x40800000
    Push(c, c.edx);  // 005DCCA0 push edx
    CallAt(c, R32(0x922DF4u), 0x005DCCA7);  // 005DCCA1 call [0x00922DF4]
    c.ecx = R32(c.esp + 0x40u);  // 005DCCA7 mov ecx, [esp+0x40]
    c.eax = c.esi - 0x1u;  // 005DCCAB lea eax, [esi-0x01]
    c.esp = c.esp + 0x8u;  // 005DCCAE add esp, 0x08
    if (c.eax >= c.ecx) {  // 005DCCB3 jb 0x005DCCCA
        c.eax = c.esi + 0x3u;  // 005DCCB5 lea eax, [esi+0x03]
        Push(c, c.eax);  // 005DCCB8 push eax
        Push(c, c.esi);  // 005DCCB9 push esi
        c.ecx = c.esp + 0x38u;  // 005DCCBA lea ecx, [esp+0x38]
        CallAt(c, 0x00015A90, 0x005DCCC3);  // 005DCCBE call 0x00015A90
        c.ebx = R32(c.esp + 0x30u);  // 005DCCC3 mov ebx, [esp+0x30]
        c.edi = c.ebx + c.ebp * 1;  // 005DCCC7 lea edi, [ebx+ebp*1]
    }
    c.ecx = R32(c.edi);  // 005DCCCA mov ecx, [edi]
    Push(c, 0x1u);  // 005DCCCC push 0x01
    Push(c, c.ecx);  // 005DCCCE push ecx
    CallAt(c, R32(0x922D14u), 0x005DCCD5);  // 005DCCCF call [0x00922D14]
    c.ecx = R32(c.esp + 0x40u);  // 005DCCD5 mov ecx, [esp+0x40]
    c.eax = c.esi - 0x1u;  // 005DCCD9 lea eax, [esi-0x01]
    c.esp = c.esp + 0x8u;  // 005DCCDC add esp, 0x08
    if (c.eax >= c.ecx) {  // 005DCCE1 jb 0x005DCCF8
        c.edx = c.esi + 0x3u;  // 005DCCE3 lea edx, [esi+0x03]
        Push(c, c.edx);  // 005DCCE6 push edx
        Push(c, c.esi);  // 005DCCE7 push esi
        c.ecx = c.esp + 0x38u;  // 005DCCE8 lea ecx, [esp+0x38]
        CallAt(c, 0x00015A90, 0x005DCCF1);  // 005DCCEC call 0x00015A90
        c.ebx = R32(c.esp + 0x30u);  // 005DCCF1 mov ebx, [esp+0x30]
        c.edi = c.ebx + c.ebp * 1;  // 005DCCF5 lea edi, [ebx+ebp*1]
    }
    c.eax = R32(c.edi);  // 005DCCF8 mov eax, [edi]
    Push(c, 0x70B89A4u);  // 005DCCFA push 0x70B89A4
    Push(c, 0x70B89A4u);  // 005DCCFF push 0x70B89A4
    Push(c, 0x70B89A4u);  // 005DCD04 push 0x70B89A4
    Push(c, c.eax);  // 005DCD09 push eax
    CallAt(c, R32(0x922710u), 0x005DCD10);  // 005DCD0A call [0x00922710]
    c.ecx = R32(c.esp + 0x54u);  // 005DCD10 mov ecx, [esp+0x54]
    c.eax = c.esi - 0x1u;  // 005DCD14 lea eax, [esi-0x01]
    c.esp = c.esp + 0x10u;  // 005DCD17 add esp, 0x10
    if (c.eax < c.ecx) {  // 005DCD1C jnb 0x005DCD27
        c.eax = R32(c.esp + 0x3Cu);  // 005DCD1E mov eax, [esp+0x3C]
        c.ecx = c.eax + c.ebp * 1;  // 005DCD22 lea ecx, [eax+ebp*1]
        goto loc_005DCD3C;  // 005DCD25 jmp 0x005DCD3C
    }
    c.ecx = c.esi + 0x3u;  // 005DCD27 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 005DCD2A push ecx
    Push(c, c.esi);  // 005DCD2B push esi
    c.ecx = c.esp + 0x44u;  // 005DCD2C lea ecx, [esp+0x44]
    CallAt(c, 0x00015A90, 0x005DCD35);  // 005DCD30 call 0x00015A90
    c.edx = R32(c.esp + 0x3Cu);  // 005DCD35 mov edx, [esp+0x3C]
    c.ecx = c.edx + c.ebp * 1;  // 005DCD39 lea ecx, [edx+ebp*1]
loc_005DCD3C:
    c.eax = c.esp + 0x24u;  // 005DCD3C lea eax, [esp+0x24]
    Push(c, c.eax);  // 005DCD40 push eax
    CallAt(c, 0x00119E50, 0x005DCD46);  // 005DCD41 call 0x00119E50
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x24u;  // 005DCD49 lea ecx, [esp+0x24]
    W8(c.esp + 0x13u, uint8_t((ua != ub) ? 1u : 0u));  // 005DCD4D setnz byte ptr [esp+0x13]
    CallAt(c, 0x0011D640, 0x005DCD57);  // 005DCD52 call 0x0011D640
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x13u)));  // 005DCD57 mov al, byte ptr [esp+0x13]
    if ((c.eax & 0xFF) == 0) goto loc_005DCF85;  // 005DCD5D jz 0x005DCF85
    c.ecx = R32(c.esp + 0x44u);  // 005DCD63 mov ecx, [esp+0x44]
    c.eax = c.esi - 0x1u;  // 005DCD67 lea eax, [esi-0x01]
    if (c.eax < c.ecx) {  // 005DCD6C jnb 0x005DCD77
        c.ecx = R32(c.esp + 0x3Cu);  // 005DCD6E mov ecx, [esp+0x3C]
        c.eax = c.ecx + c.ebp * 1;  // 005DCD72 lea eax, [ecx+ebp*1]
        goto loc_005DCD8B;  // 005DCD75 jmp 0x005DCD8B
    }
    c.edx = c.esi + 0x3u;  // 005DCD77 lea edx, [esi+0x03]
    Push(c, c.edx);  // 005DCD7A push edx
    Push(c, c.esi);  // 005DCD7B push esi
    c.ecx = c.esp + 0x44u;  // 005DCD7C lea ecx, [esp+0x44]
    CallAt(c, 0x00015A90, 0x005DCD85);  // 005DCD80 call 0x00015A90
    c.eax = R32(c.esp + 0x3Cu);  // 005DCD85 mov eax, [esp+0x3C]
    c.eax = c.eax + c.ebp;  // 005DCD89 add eax, ebp
loc_005DCD8B:
    c.eax = R32(c.eax);  // 005DCD8B mov eax, [eax]
    Push(c, c.eax);  // 005DCD8D push eax
    CallAt(c, R32(0x922210u), 0x005DCD94);  // 005DCD8E call [0x00922210]
    c.esp = c.esp + 0x4u;  // 005DCD94 add esp, 0x04
    if (c.eax == 0) goto loc_005DCF85;  // 005DCD99 jz 0x005DCF85
    Push(c, 0x82DDA8u);  // 005DCD9F push 0x82DDA8
    c.ecx = c.esp + 0x20u;  // 005DCDA4 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x005DCDAD);  // 005DCDA8 call 0x0011EB50
    c.eax = R32(c.esp + 0x44u);  // 005DCDAD mov eax, [esp+0x44]
    c.ebx = c.esi - 0x1u;  // 005DCDB1 lea ebx, [esi-0x01]
    ua = c.ebx; ub = c.eax;
    W8(c.esp + 0x68u, uint8_t(0x4u));  // 005DCDB6 mov byte ptr [esp+0x68], 0x04
    if (ua < ub) {  // 005DCDBB jnb 0x005DCDC5
        c.ecx = R32(c.esp + 0x3Cu);  // 005DCDBD mov ecx, [esp+0x3C]
        c.ecx = c.ecx + c.ebp;  // 005DCDC1 add ecx, ebp
        goto loc_005DCDDA;  // 005DCDC3 jmp 0x005DCDDA
    }
    c.edx = c.esi + 0x3u;  // 005DCDC5 lea edx, [esi+0x03]
    Push(c, c.edx);  // 005DCDC8 push edx
    Push(c, c.esi);  // 005DCDC9 push esi
    c.ecx = c.esp + 0x44u;  // 005DCDCA lea ecx, [esp+0x44]
    CallAt(c, 0x00015A90, 0x005DCDD3);  // 005DCDCE call 0x00015A90
    c.eax = R32(c.esp + 0x3Cu);  // 005DCDD3 mov eax, [esp+0x3C]
    c.ecx = c.eax + c.ebp * 1;  // 005DCDD7 lea ecx, [eax+ebp*1]
loc_005DCDDA:
    c.edx = c.esp + 0x28u;  // 005DCDDA lea edx, [esp+0x28]
    Push(c, c.edx);  // 005DCDDE push edx
    CallAt(c, 0x00119E50, 0x005DCDE4);  // 005DCDDF call 0x00119E50
    Push(c, 0x0u);  // 005DCDE4 push 0x00
    Push(c, 0x0u);  // 005DCDE6 push 0x00
    c.ecx = c.esp + 0x24u;  // 005DCDE8 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 005DCDEC push ecx
    Push(c, c.eax);  // 005DCDED push eax
    W8(c.esp + 0x78u, uint8_t(0x5u));  // 005DCDEE mov byte ptr [esp+0x78], 0x05
    CallAt(c, R32(0x9221CCu), 0x005DCDF9);  // 005DCDF3 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 005DCDF9 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x18u, c.eax);  // 005DCDFF mov [esp+0x18], eax
    if (ua == ub) {  // 005DCE03 jnz 0x005DCE0D
        W32(c.esp + 0x18u, 0x0u);  // 005DCE05 mov dword ptr [esp+0x18], 0x00
    }
    if (c.ebx >= R32(c.esp + 0x38u)) {  // 005DCE11 jb 0x005DCE28
        c.edx = c.esi + 0x3u;  // 005DCE13 lea edx, [esi+0x03]
        Push(c, c.edx);  // 005DCE16 push edx
        Push(c, c.esi);  // 005DCE17 push esi
        c.ecx = c.esp + 0x38u;  // 005DCE18 lea ecx, [esp+0x38]
        CallAt(c, 0x00015A90, 0x005DCE21);  // 005DCE1C call 0x00015A90
        c.eax = R32(c.esp + 0x30u);  // 005DCE21 mov eax, [esp+0x30]
        c.edi = c.eax + c.ebp * 1;  // 005DCE25 lea edi, [eax+ebp*1]
    }
    c.eax = R32(c.edi);  // 005DCE28 mov eax, [edi]
    Push(c, c.eax);  // 005DCE2A push eax
    CallAt(c, 0x0011DB20, 0x005DCE30);  // 005DCE2B call 0x0011DB20
    c.ebx = c.eax;  // 005DCE30 mov ebx, eax
    c.esp = c.esp + 0x4u;  // 005DCE32 add esp, 0x04
    if (c.ebx == 0) {  // 005DCE37 jnz 0x005DCE3E
        c.ebx = 0x922E94u;  // 005DCE39 mov ebx, 0x922E94
    }
    Push(c, 0x4F6B3C6u);  // 005DCE3E push 0x4F6B3C6
    c.ecx = c.ebx;  // 005DCE43 mov ecx, ebx
    CallAt(c, 0x0011DB70, 0x005DCE4A);  // 005DCE45 call 0x0011DB70
    if (c.eax == 0) {  // 005DCE4C jnz 0x005DCE5B
        Push(c, c.eax);  // 005DCE4E push eax
        Push(c, 0x4F6B3C6u);  // 005DCE4F push 0x4F6B3C6
        c.ecx = c.ebx;  // 005DCE54 mov ecx, ebx
        CallAt(c, 0x0011EA10, 0x005DCE5B);  // 005DCE56 call 0x0011EA10
    }
    c.ecx = R32(c.esp + 0x18u);  // 005DCE5B mov ecx, [esp+0x18]
    W32(c.eax, c.ecx);  // 005DCE5F mov [eax], ecx
    c.ecx = c.esp + 0x28u;  // 005DCE61 lea ecx, [esp+0x28]
    W8(c.esp + 0x68u, uint8_t(0x4u));  // 005DCE65 mov byte ptr [esp+0x68], 0x04
    CallAt(c, 0x0011D640, 0x005DCE6F);  // 005DCE6A call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 005DCE6F lea ecx, [esp+0x1C]
    W8(c.esp + 0x68u, uint8_t(0x2u));  // 005DCE73 mov byte ptr [esp+0x68], 0x02
    CallAt(c, 0x0011D640, 0x005DCE7D);  // 005DCE78 call 0x0011D640
    Push(c, 0x82DDA8u);  // 005DCE7D push 0x82DDA8
    c.ecx = c.esp + 0x24u;  // 005DCE82 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x005DCE8B);  // 005DCE86 call 0x0011EB50
    c.ecx = R32(c.esp + 0x38u);  // 005DCE8B mov ecx, [esp+0x38]
    c.eax = c.esi - 0x1u;  // 005DCE8F lea eax, [esi-0x01]
    ua = c.eax; ub = c.ecx;
    W8(c.esp + 0x68u, uint8_t(0x6u));  // 005DCE94 mov byte ptr [esp+0x68], 0x06
    if (ua >= ub) {  // 005DCE99 jb 0x005DCEB0
        c.edx = c.esi + 0x3u;  // 005DCE9B lea edx, [esi+0x03]
        Push(c, c.edx);  // 005DCE9E push edx
        Push(c, c.esi);  // 005DCE9F push esi
        c.ecx = c.esp + 0x38u;  // 005DCEA0 lea ecx, [esp+0x38]
        CallAt(c, 0x00015A90, 0x005DCEA9);  // 005DCEA4 call 0x00015A90
        c.eax = R32(c.esp + 0x30u);  // 005DCEA9 mov eax, [esp+0x30]
        c.edi = c.eax + c.ebp * 1;  // 005DCEAD lea edi, [eax+ebp*1]
    }
    c.eax = R32(c.edi);  // 005DCEB0 mov eax, [edi]
    c.ecx = c.esp + 0x2Cu;  // 005DCEB2 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 005DCEB6 push ecx
    Push(c, c.eax);  // 005DCEB7 push eax
    CallAt(c, 0x0011DB20, 0x005DCEBD);  // 005DCEB8 call 0x0011DB20
    c.ebx = c.eax;  // 005DCEBD mov ebx, eax
    c.esp = c.esp + 0x4u;  // 005DCEBF add esp, 0x04
    if (c.ebx == 0) {  // 005DCEC4 jnz 0x005DCECB
        c.ebx = 0x922E94u;  // 005DCEC6 mov ebx, 0x922E94
    }
    Push(c, 0x4F6B3C6u);  // 005DCECB push 0x4F6B3C6
    c.ecx = c.ebx;  // 005DCED0 mov ecx, ebx
    CallAt(c, 0x0011DB70, 0x005DCED7);  // 005DCED2 call 0x0011DB70
    if (c.eax == 0) {  // 005DCED9 jnz 0x005DCEE8
        Push(c, c.eax);  // 005DCEDB push eax
        Push(c, 0x4F6B3C6u);  // 005DCEDC push 0x4F6B3C6
        c.ecx = c.ebx;  // 005DCEE1 mov ecx, ebx
        CallAt(c, 0x0011EA10, 0x005DCEE8);  // 005DCEE3 call 0x0011EA10
    }
    c.ecx = c.eax;  // 005DCEE8 mov ecx, eax
    CallAt(c, 0x00119A80, 0x005DCEEF);  // 005DCEEA call 0x00119A80
    Push(c, 0x0u);  // 005DCEEF push 0x00
    Push(c, 0x0u);  // 005DCEF1 push 0x00
    c.edx = c.esp + 0x28u;  // 005DCEF3 lea edx, [esp+0x28]
    Push(c, c.edx);  // 005DCEF7 push edx
    Push(c, c.eax);  // 005DCEF8 push eax
    W8(c.esp + 0x78u, uint8_t(0x7u));  // 005DCEF9 mov byte ptr [esp+0x78], 0x07
    CallAt(c, R32(0x9221CCu), 0x005DCF04);  // 005DCEFE call [0x009221CC]
    c.ebx = c.eax;  // 005DCF04 mov ebx, eax
    c.esp = c.esp + 0x10u;  // 005DCF06 add esp, 0x10
    if (c.ebx == 0xFFFFFFFFu) {  // 005DCF0C jnz 0x005DCF10
        c.ebx = 0u;  // 005DCF0E xor ebx, ebx
    }
    c.ecx = R32(c.esp + 0x38u);  // 005DCF10 mov ecx, [esp+0x38]
    c.eax = c.esi - 0x1u;  // 005DCF14 lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 005DCF19 jb 0x005DCF30
        c.eax = c.esi + 0x3u;  // 005DCF1B lea eax, [esi+0x03]
        Push(c, c.eax);  // 005DCF1E push eax
        Push(c, c.esi);  // 005DCF1F push esi
        c.ecx = c.esp + 0x38u;  // 005DCF20 lea ecx, [esp+0x38]
        CallAt(c, 0x00015A90, 0x005DCF29);  // 005DCF24 call 0x00015A90
        c.ecx = R32(c.esp + 0x30u);  // 005DCF29 mov ecx, [esp+0x30]
        c.edi = c.ecx + c.ebp * 1;  // 005DCF2D lea edi, [ecx+ebp*1]
    }
    c.edi = R32(c.edi);  // 005DCF30 mov edi, [edi]
    Push(c, c.edi);  // 005DCF32 push edi
    CallAt(c, 0x0011DB20, 0x005DCF38);  // 005DCF33 call 0x0011DB20
    c.edi = c.eax;  // 005DCF38 mov edi, eax
    c.esp = c.esp + 0x4u;  // 005DCF3A add esp, 0x04
    if (c.edi == 0) {  // 005DCF3F jnz 0x005DCF46
        c.edi = 0x922E94u;  // 005DCF41 mov edi, 0x922E94
    }
    Push(c, 0xCF5A61C0u);  // 005DCF46 push 0xCF5A61C0
    c.ecx = c.edi;  // 005DCF4B mov ecx, edi
    CallAt(c, 0x0011DB70, 0x005DCF52);  // 005DCF4D call 0x0011DB70
    if (c.eax == 0) {  // 005DCF54 jnz 0x005DCF63
        Push(c, c.eax);  // 005DCF56 push eax
        Push(c, 0xCF5A61C0u);  // 005DCF57 push 0xCF5A61C0
        c.ecx = c.edi;  // 005DCF5C mov ecx, edi
        CallAt(c, 0x0011EA10, 0x005DCF63);  // 005DCF5E call 0x0011EA10
    }
    c.ecx = c.esp + 0x2Cu;  // 005DCF63 lea ecx, [esp+0x2C]
    W32(c.eax, c.ebx);  // 005DCF67 mov [eax], ebx
    W8(c.esp + 0x68u, uint8_t(0x6u));  // 005DCF69 mov byte ptr [esp+0x68], 0x06
    CallAt(c, 0x0011D640, 0x005DCF73);  // 005DCF6E call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 005DCF73 lea ecx, [esp+0x20]
    W8(c.esp + 0x68u, uint8_t(0x2u));  // 005DCF77 mov byte ptr [esp+0x68], 0x02
    CallAt(c, 0x0011D640, 0x005DCF81);  // 005DCF7C call 0x0011D640
    c.ebx = R32(c.esp + 0x30u);  // 005DCF81 mov ebx, [esp+0x30]
loc_005DCF85:
    c.ecx = R32(c.esp + 0x44u);  // 005DCF85 mov ecx, [esp+0x44]
    c.esi = c.esi + 1u;  // 005DCF89 inc esi
    c.eax = 0u;  // 005DCF8A xor eax, eax
    c.ebp = c.ebp + 0x4u;  // 005DCF8C add ebp, 0x04
    c.edx = c.esi - 0x1u;  // 005DCF8F lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 005DCF94 setl al
    if (c.eax != 0) goto loc_005DCB57;  // 005DCF99 jnz 0x005DCB57
    if (R32(c.esp + 0x38u) > 0x5u) goto loc_005DCFB7;  // 005DCFA4 jnbe 0x005DCFB7
loc_005DCFA6:
    Push(c, 0x9u);  // 005DCFA6 push 0x09
    Push(c, 0x6u);  // 005DCFA8 push 0x06
    c.ecx = c.esp + 0x38u;  // 005DCFAA lea ecx, [esp+0x38]
    CallAt(c, 0x00015A90, 0x005DCFB3);  // 005DCFAE call 0x00015A90
    c.ebx = R32(c.esp + 0x30u);  // 005DCFB3 mov ebx, [esp+0x30]
loc_005DCFB7:
    c.esi = c.ebx + 0x14u;  // 005DCFB7 lea esi, [ebx+0x14]
    c.eax = c.esi;  // 005DCFBA mov eax, esi
    c.eax = R32(c.eax);  // 005DCFBC mov eax, [eax]
    Push(c, c.eax);  // 005DCFBE push eax
    CallAt(c, R32(0x922214u), 0x005DCFC5);  // 005DCFBF call [0x00922214]
    c.esp = c.esp + 0x4u;  // 005DCFC5 add esp, 0x04
    if (c.eax != 0) {  // 005DCFCA jz 0x005DD006
        if (R32(c.esp + 0x38u) <= 0x5u) {  // 005DCFD1 jnbe 0x005DCFE7
            Push(c, 0x9u);  // 005DCFD3 push 0x09
            Push(c, 0x6u);  // 005DCFD5 push 0x06
            c.ecx = c.esp + 0x38u;  // 005DCFD7 lea ecx, [esp+0x38]
            CallAt(c, 0x00015A90, 0x005DCFE0);  // 005DCFDB call 0x00015A90
            c.ebx = R32(c.esp + 0x30u);  // 005DCFE0 mov ebx, [esp+0x30]
            c.esi = c.ebx + 0x14u;  // 005DCFE4 lea esi, [ebx+0x14]
        }
        Push(c, 0x7F5BD8u);  // 005DCFE7 push 0x7F5BD8
        Push(c, c.ecx);  // 005DCFEC push ecx
        c.ecx = R32(c.esi);  // 005DCFED mov ecx, [esi]
        c.eax = c.esp;  // 005DCFEF mov eax, esp
        W32(c.esp + 0x34u, c.esp);  // 005DCFF1 mov [esp+0x34], esp
        W32(c.eax, c.ecx);  // 005DCFF5 mov [eax], ecx
        CallAt(c, 0x0012AD40, 0x005DCFFC);  // 005DCFF7 call 0x0012AD40
        c.esp = c.esp + 0x4u;  // 005DCFFC add esp, 0x04
        c.ecx = c.eax;  // 005DCFFF mov ecx, eax
        CallAt(c, 0x0011DD20, 0x005DD006);  // 005DD001 call 0x0011DD20
    }
    c.edx = R32(c.esp + 0x38u);  // 005DD006 mov edx, [esp+0x38]
    c.eax = 0u;  // 005DD00A xor eax, eax
    SetLow8(c.eax, (int32_t(c.edx) > 0) ? 1u : 0u);  // 005DD00E setnle al
    if (c.eax == 0) goto loc_005DD16E;  // 005DD013 jz 0x005DD16E
    c.ebp = 0u;  // 005DD019 xor ebp, ebp
    c.edi = 0x1u;  // 005DD01B mov edi, 0x01
loc_005DD020:
    c.ecx = R32(c.esp + 0x38u);  // 005DD020 mov ecx, [esp+0x38]
    c.eax = c.edi - 0x1u;  // 005DD024 lea eax, [edi-0x01]
    if (c.eax >= c.ecx) {  // 005DD029 jb 0x005DD03D
        c.edx = c.edi + 0x3u;  // 005DD02B lea edx, [edi+0x03]
        Push(c, c.edx);  // 005DD02E push edx
        Push(c, c.edi);  // 005DD02F push edi
        c.ecx = c.esp + 0x38u;  // 005DD030 lea ecx, [esp+0x38]
        CallAt(c, 0x00015A90, 0x005DD039);  // 005DD034 call 0x00015A90
        c.ebx = R32(c.esp + 0x30u);  // 005DD039 mov ebx, [esp+0x30]
    }
    c.eax = R32(c.ebx + c.ebp * 1);  // 005DD03D mov eax, [ebx+ebp*1]
    c.esi = c.ebx + c.ebp * 1;  // 005DD040 lea esi, [ebx+ebp*1]
    Push(c, c.eax);  // 005DD043 push eax
    CallAt(c, R32(0x922214u), 0x005DD04A);  // 005DD044 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 005DD04A add esp, 0x04
    if (c.eax == 0) goto loc_005DD154;  // 005DD04F jz 0x005DD154
    c.xmm[0] = X86Xmm{};  // 005DD055 xorps xmm0, xmm0
    c.ecx = R32(c.esp + 0x38u);  // 005DD058 mov ecx, [esp+0x38]
    c.eax = c.edi - 0x1u;  // 005DD05C lea eax, [edi-0x01]
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 005DD061 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 005DD067 movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 005DD06D movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 005DD073 movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 005DD079 movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 005DD07F movss [esp+0x5C], xmm0
    if (ua >= ub) {  // 005DD085 jb 0x005DD09C
        c.ecx = c.edi + 0x3u;  // 005DD087 lea ecx, [edi+0x03]
        Push(c, c.ecx);  // 005DD08A push ecx
        Push(c, c.edi);  // 005DD08B push edi
        c.ecx = c.esp + 0x38u;  // 005DD08C lea ecx, [esp+0x38]
        CallAt(c, 0x00015A90, 0x005DD095);  // 005DD090 call 0x00015A90
        c.ebx = R32(c.esp + 0x30u);  // 005DD095 mov ebx, [esp+0x30]
        c.esi = c.ebx + c.ebp * 1;  // 005DD099 lea esi, [ebx+ebp*1]
    }
    c.edx = R32(c.esi);  // 005DD09C mov edx, [esi]
    Push(c, c.ecx);  // 005DD09E push ecx
    c.eax = c.esp;  // 005DD09F mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 005DD0A1 mov [esp+0x30], esp
    W32(c.eax, c.edx);  // 005DD0A5 mov [eax], edx
    CallAt(c, 0x0012AD40, 0x005DD0AC);  // 005DD0A7 call 0x0012AD40
    c.ecx = R32(c.esp + 0x3Cu);  // 005DD0AC mov ecx, [esp+0x3C]
    W32(c.esp + 0x30u, c.eax);  // 005DD0B0 mov [esp+0x30], eax
    c.eax = c.edi - 0x1u;  // 005DD0B4 lea eax, [edi-0x01]
    c.esp = c.esp + 0x4u;  // 005DD0B7 add esp, 0x04
    if (c.eax >= c.ecx) {  // 005DD0BC jb 0x005DD0D3
        c.eax = c.edi + 0x3u;  // 005DD0BE lea eax, [edi+0x03]
        Push(c, c.eax);  // 005DD0C1 push eax
        Push(c, c.edi);  // 005DD0C2 push edi
        c.ecx = c.esp + 0x38u;  // 005DD0C3 lea ecx, [esp+0x38]
        CallAt(c, 0x00015A90, 0x005DD0CC);  // 005DD0C7 call 0x00015A90
        c.ebx = R32(c.esp + 0x30u);  // 005DD0CC mov ebx, [esp+0x30]
        c.esi = c.ebx + c.ebp * 1;  // 005DD0D0 lea esi, [ebx+ebp*1]
    }
    c.eax = R32(c.esi);  // 005DD0D3 mov eax, [esi]
    Push(c, 0x0u);  // 005DD0D5 push 0x00
    c.ecx = c.esp + 0x4Cu;  // 005DD0D7 lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 005DD0DB push ecx
    c.ecx = R32(c.esp + 0x34u);  // 005DD0DC mov ecx, [esp+0x34]
    c.edx = c.esp + 0x5Cu;  // 005DD0E0 lea edx, [esp+0x5C]
    Push(c, c.edx);  // 005DD0E4 push edx
    c.edx = R32(c.esp + 0x7Cu);  // 005DD0E5 mov edx, [esp+0x7C]
    Push(c, c.ecx);  // 005DD0E9 push ecx
    Push(c, c.edx);  // 005DD0EA push edx
    Push(c, c.eax);  // 005DD0EB push eax
    CallAt(c, R32(0x9224F4u), 0x005DD0F2);  // 005DD0EC call [0x009224F4]
    c.ecx = R32(c.esp + 0x50u);  // 005DD0F2 mov ecx, [esp+0x50]
    c.eax = c.edi - 0x1u;  // 005DD0F6 lea eax, [edi-0x01]
    c.esp = c.esp + 0x18u;  // 005DD0F9 add esp, 0x18
    if (c.eax >= c.ecx) {  // 005DD0FE jb 0x005DD115
        c.eax = c.edi + 0x3u;  // 005DD100 lea eax, [edi+0x03]
        Push(c, c.eax);  // 005DD103 push eax
        Push(c, c.edi);  // 005DD104 push edi
        c.ecx = c.esp + 0x38u;  // 005DD105 lea ecx, [esp+0x38]
        CallAt(c, 0x00015A90, 0x005DD10E);  // 005DD109 call 0x00015A90
        c.ebx = R32(c.esp + 0x30u);  // 005DD10E mov ebx, [esp+0x30]
        c.esi = c.ebx + c.ebp * 1;  // 005DD112 lea esi, [ebx+ebp*1]
    }
    c.esi = R32(c.esi);  // 005DD115 mov esi, [esi]
    Push(c, 0x10u);  // 005DD117 push 0x10
    CallAt(c, R32(0x922928u), 0x005DD11F);  // 005DD119 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005DD11F add esp, 0x04
    if (c.eax != 0) {  // 005DD124 jz 0x005DD13F
        c.ecx = R32(c.esp + 0x70u);  // 005DD126 mov ecx, [esp+0x70]
        W32(c.eax, 0x7F4A28u);  // 005DD12A mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x5D3F70u);  // 005DD130 mov dword ptr [eax+0x04], 0x5D3F70
        W32(c.eax + 0x8u, c.esi);  // 005DD137 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 005DD13A mov [eax+0x0C], ecx
        goto loc_005DD141;  // 005DD13D jmp 0x005DD141
    }
    c.eax = 0u;  // 005DD13F xor eax, eax
loc_005DD141:
    Push(c, 0x0u);  // 005DD141 push 0x00
    Push(c, c.eax);  // 005DD143 push eax
    Push(c, c.esi);  // 005DD144 push esi
    Push(c, 0x0u);  // 005DD145 push 0x00
    Push(c, 0x0u);  // 005DD147 push 0x00
    Push(c, 0x0u);  // 005DD149 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005DD151);  // 005DD14B call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005DD151 add esp, 0x18
loc_005DD154:
    c.esi = R32(c.esp + 0x38u);  // 005DD154 mov esi, [esp+0x38]
    c.edi = c.edi + 1u;  // 005DD158 inc edi
    c.eax = 0u;  // 005DD159 xor eax, eax
    c.ebp = c.ebp + 0x4u;  // 005DD15B add ebp, 0x04
    c.edx = c.edi - 0x1u;  // 005DD15E lea edx, [edi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.esi)) ? 1u : 0u);  // 005DD163 setl al
    if (c.eax != 0) goto loc_005DD020;  // 005DD168 jnz 0x005DD020
loc_005DD16E:
    c.eax = R32(c.esp + 0x3Cu);  // 005DD16E mov eax, [esp+0x3C]
    ua = c.eax;
    W8(c.esp + 0x68u, uint8_t(0x1u));  // 005DD174 mov byte ptr [esp+0x68], 0x01
    if (ua != 0) {  // 005DD179 jz 0x005DD184
        Push(c, c.eax);  // 005DD17B push eax
        CallAt(c, 0x002F5E10, 0x005DD181);  // 005DD17C call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005DD181 add esp, 0x04
    }
    ua = c.ebx;
    W8(c.esp + 0x68u, uint8_t(0x0u));  // 005DD186 mov byte ptr [esp+0x68], 0x00
    if (ua != 0) {  // 005DD18B jz 0x005DD196
        Push(c, c.ebx);  // 005DD18D push ebx
        CallAt(c, 0x002F5E10, 0x005DD193);  // 005DD18E call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005DD193 add esp, 0x04
    }
    c.ecx = c.esp + 0x74u;  // 005DD196 lea ecx, [esp+0x74]
    W32(c.esp + 0x68u, 0xFFFFFFFFu);  // 005DD19A mov dword ptr [esp+0x68], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005DD1A7);  // 005DD1A2 call 0x0011D640
    c.ecx = R32(c.esp + 0x60u);  // 005DD1A7 mov ecx, [esp+0x60]
    c.edi = Pop(c);  // 005DD1AB pop edi
    c.esi = Pop(c);  // 005DD1AC pop esi
    c.ebp = Pop(c);  // 005DD1AD pop ebp
    W32(c.fs_base, c.ecx);  // 005DD1AE mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005DD1B5 pop ebx
    c.esp = c.esp + 0x5Cu;  // 005DD1B6 add esp, 0x5C
    return Ret(c);  // 005DD1B9 ret
}

// BroLvl_gela_Event2IgcStart (005E47E0): calls BroLvl_gela_WaitTriggerOff ("trig_evnt02_igc_start"), the script interface's GScr_PlaySoundWithNotify ("GEL_ADDL01_HAW_Wehavetocl"), Scr_WaitTill, Scr_Wait, the script interface's GScr_GetEntArray ("trig_evnt02_igc_start"), BroScr_TriggerOn, BroLvl_gela_SetFriendlyChain, the script interface's GScr_GetNode ("targetname", "nod_event02_igc_denly"), the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetNode ("targetname", "nod_event02_igc_hawkins"), the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetNode ("targetname", "nod_event02_igc_saunders"), DynArray_Resize, the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetNode ("targetname", "nod_event02_igc_blackburn"), DynArray_Resize, the script interface's GScr_SetGoalPosFromNode, BroLvl_gela_WaitTriggerOff ("trig_evnt02_igc_start"), the script interface's ScrEnt_SetAnimname ("hawkins"), the script interface's ScrEnt_SetAnimname ("denley"), the script interface's ScrEnt_SetAnimname ("bloomfield"), the script interface's ScrEnt_SetAnimname ("kelly"), DynArray_Resize ("redshirt"), the script interface's ScrEnt_SetAnimname, BroLvl_gela_FindZoneAndWait_WaitOnObject_5BD800 ("gela_Char_lod1"), the script interface's GScr_SetModel ("c_vicsic1_Lod1_BodyA1"), the script interface's GScr_SetModel ("c_hawksic1_Lod1_BodyA1"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_gela_Event2IgcPlayer_WaitNotify_5DEDF0; sets to 1 the byte +0x10 of an object it holds (the level object for a notify); threads of BroScr_LetterboxFadeOn; in an SEH frame, its script strings released
void BroLvl_gela_Event2IgcStart(X86Context& c) {
    bool zf = false;  // the zero flag of the compares the jumps and moves marked zf read
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005E47E0 push 0xFFFFFFFF
    Push(c, 0x35173Au);  // 005E47E2 push 0x35173A
    c.eax = R32(c.fs_base);  // 005E47E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005E47ED push eax
    W32(c.fs_base, c.esp);  // 005E47EE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 005E47F5 sub esp, 0x0C
    Push(c, c.ebp);  // 005E47F8 push ebp
    Push(c, c.esi);  // 005E47F9 push esi
    Push(c, c.edi);  // 005E47FA push edi
    Push(c, c.ecx);  // 005E47FB push ecx
    c.ecx = c.esp;  // 005E47FC mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 005E47FE mov [esp+0x18], esp
    Push(c, 0x80C928u);  // 005E4802 push 0x80C928
    CallAt(c, 0x0011EB50, 0x005E480C);  // 005E4807 call 0x0011EB50
    CallAt(c, 0x005BD600, 0x005E4811);  // 005E480C call 0x005BD600
    c.eax = R32(0x921EBCu);  // 005E4811 mov eax, [0x00921EBC]
    SetLow8(c.eax, uint32_t(R8(c.eax + 0x8A8u)));  // 005E4816 mov al, byte ptr [eax+0x8A8]
    c.esp = c.esp + 0x4u;  // 005E481C add esp, 0x04
    c.esi = c.esi | 0xFFFFFFFFu;  // 005E481F or esi, 0xFFFFFFFF
    if ((c.eax & 0xFF) != 0) goto loc_005E4B65;  // 005E4824 jnz 0x005E4B65
    Push(c, 0x80C90Cu);  // 005E482A push 0x80C90C
    c.ecx = c.esp + 0x14u;  // 005E482F lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005E4838);  // 005E4833 call 0x0011EB50
    c.ecx = R32(0x921EBCu);  // 005E4838 mov ecx, [0x00921EBC]
    c.eax = R32(c.ecx + 0x864u);  // 005E483E mov eax, [ecx+0x864]
    c.ebp = 0u;  // 005E4844 xor ebp, ebp
    Push(c, c.ebp);  // 005E4846 push ebp
    Push(c, 0x9BCFE79Fu);  // 005E4847 push 0x9BCFE79F
    c.edx = c.esp + 0x18u;  // 005E484C lea edx, [esp+0x18]
    Push(c, c.edx);  // 005E4850 push edx
    Push(c, c.eax);  // 005E4851 push eax
    W32(c.esp + 0x30u, c.ebp);  // 005E4852 mov [esp+0x30], ebp
    CallAt(c, R32(0x92220Cu), 0x005E485C);  // 005E4856 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005E485C add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005E485F lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, c.esi);  // 005E4863 mov [esp+0x20], esi
    CallAt(c, 0x0011D640, 0x005E486C);  // 005E4867 call 0x0011D640
    c.eax = 0x9BCFE79Fu;  // 005E486C mov eax, 0x9BCFE79F
    Push(c, c.eax);  // 005E4871 push eax
    Push(c, c.ecx);  // 005E4872 push ecx
    c.ecx = R32(0x921EBCu);  // 005E4873 mov ecx, [0x00921EBC]
    c.edx = R32(c.ecx + 0x864u);  // 005E4879 mov edx, [ecx+0x864]
    c.eax = c.esp;  // 005E487F mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005E4881 mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 005E4885 mov [eax], edx
    CallAt(c, 0x0011E570, 0x005E488C);  // 005E4887 call 0x0011E570
    c.eax = R32(0x921EBCu);  // 005E488C mov eax, [0x00921EBC]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x8A8u)));  // 005E4891 mov cl, byte ptr [eax+0x8A8]
    c.esp = c.esp + 0x8u;  // 005E4897 add esp, 0x08
    if ((c.ecx & 0xFF) != 0) goto loc_005E48BD;  // 005E489C jnz 0x005E48BD
    c.edi = c.edi;  // 005E489E mov edi, edi
loc_005E48A0:
    Push(c, 0x3DCCCCCDu);  // 005E48A0 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x005E48AA);  // 005E48A5 call 0x0011E4F0
    c.ecx = R32(0x921EBCu);  // 005E48AA mov ecx, [0x00921EBC]
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x8A8u)));  // 005E48B0 mov al, byte ptr [ecx+0x8A8]
    c.esp = c.esp + 0x4u;  // 005E48B6 add esp, 0x04
    if ((c.eax & 0xFF) == 0) goto loc_005E48A0;  // 005E48BB jz 0x005E48A0
loc_005E48BD:
    Push(c, 0x80C928u);  // 005E48BD push 0x80C928
    c.ecx = c.esp + 0x14u;  // 005E48C2 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005E48CB);  // 005E48C6 call 0x0011EB50
    Push(c, c.ecx);  // 005E48CB push ecx
    W32(c.esp + 0x18u, c.esp);  // 005E48CC mov [esp+0x18], esp
    c.edi = c.esp;  // 005E48D0 mov edi, esp
    Push(c, c.ebp);  // 005E48D2 push ebp
    Push(c, c.ebp);  // 005E48D3 push ebp
    Push(c, c.ebp);  // 005E48D4 push ebp
    c.edx = c.esp + 0x20u;  // 005E48D5 lea edx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 005E48D9 push 0xD786B4C
    Push(c, c.edx);  // 005E48DE push edx
    W32(c.esp + 0x38u, 0x1u);  // 005E48DF mov dword ptr [esp+0x38], 0x01
    CallAt(c, R32(0x9221C4u), 0x005E48ED);  // 005E48E7 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005E48ED add esp, 0x14
    W32(c.edi, c.eax);  // 005E48F0 mov [edi], eax
    CallAt(c, 0x0019B940, 0x005E48F7);  // 005E48F2 call 0x0019B940
    c.esp = c.esp + 0x4u;  // 005E48F7 add esp, 0x04
    c.ecx = c.esp + 0x10u;  // 005E48FA lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, c.esi);  // 005E48FE mov [esp+0x20], esi
    CallAt(c, 0x0011D640, 0x005E4907);  // 005E4902 call 0x0011D640
    Push(c, c.ecx);  // 005E4907 push ecx
    c.ecx = c.esp;  // 005E4908 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 005E490A mov [esp+0x18], esp
    Push(c, 0x834B10u);  // 005E490E push 0x834B10
    CallAt(c, 0x0011EB50, 0x005E4918);  // 005E4913 call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005E491D);  // 005E4918 call 0x005BD570
    c.esp = c.esp + 0x4u;  // 005E491D add esp, 0x04
    Push(c, 0x82DDA8u);  // 005E4920 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 005E4925 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005E492E);  // 005E4929 call 0x0011EB50
    Push(c, 0x80A7E8u);  // 005E492E push 0x80A7E8
    c.ecx = c.esp + 0x14u;  // 005E4933 lea ecx, [esp+0x14]
    W32(c.esp + 0x24u, 0x2u);  // 005E4937 mov dword ptr [esp+0x24], 0x02
    CallAt(c, 0x0011EB50, 0x005E4944);  // 005E493F call 0x0011EB50
    Push(c, c.ebp);  // 005E4944 push ebp
    Push(c, c.ebp);  // 005E4945 push ebp
    c.eax = c.esp + 0x1Cu;  // 005E4946 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 005E494A push eax
    c.ecx = c.esp + 0x1Cu;  // 005E494B lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005E494F push ecx
    W8(c.esp + 0x30u, uint8_t(0x3u));  // 005E4950 mov byte ptr [esp+0x30], 0x03
    CallAt(c, R32(0x9221CCu), 0x005E495B);  // 005E4955 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 005E495B add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0xCu, c.eax);  // 005E4960 mov [esp+0x0C], eax
    if (ua == ub) {  // 005E4964 jnz 0x005E496A
        W32(c.esp + 0xCu, c.ebp);  // 005E4966 mov [esp+0x0C], ebp
    }
    c.ecx = c.esp + 0x10u;  // 005E496A lea ecx, [esp+0x10]
    W8(c.esp + 0x20u, uint8_t(0x2u));  // 005E496E mov byte ptr [esp+0x20], 0x02
    CallAt(c, 0x0011D640, 0x005E4978);  // 005E4973 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 005E4978 lea ecx, [esp+0x14]
    W32(c.esp + 0x20u, c.esi);  // 005E497C mov [esp+0x20], esi
    CallAt(c, 0x0011D640, 0x005E4985);  // 005E4980 call 0x0011D640
    c.edx = R32(0x921EBCu);  // 005E4985 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x8B8u);  // 005E498B mov eax, [edx+0x8B8]
    c.ecx = c.esp + 0xCu;  // 005E4991 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005E4995 push ecx
    Push(c, c.eax);  // 005E4996 push eax
    CallAt(c, R32(0x922688u), 0x005E499D);  // 005E4997 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 005E499D add esp, 0x08
    Push(c, 0x82DDA8u);  // 005E49A0 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 005E49A5 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005E49AE);  // 005E49A9 call 0x0011EB50
    Push(c, 0x80A7D0u);  // 005E49AE push 0x80A7D0
    c.ecx = c.esp + 0x18u;  // 005E49B3 lea ecx, [esp+0x18]
    W32(c.esp + 0x24u, 0x4u);  // 005E49B7 mov dword ptr [esp+0x24], 0x04
    CallAt(c, 0x0011EB50, 0x005E49C4);  // 005E49BF call 0x0011EB50
    Push(c, c.ebp);  // 005E49C4 push ebp
    Push(c, c.ebp);  // 005E49C5 push ebp
    c.edx = c.esp + 0x18u;  // 005E49C6 lea edx, [esp+0x18]
    Push(c, c.edx);  // 005E49CA push edx
    c.eax = c.esp + 0x20u;  // 005E49CB lea eax, [esp+0x20]
    Push(c, c.eax);  // 005E49CF push eax
    W8(c.esp + 0x30u, uint8_t(0x5u));  // 005E49D0 mov byte ptr [esp+0x30], 0x05
    CallAt(c, R32(0x9221CCu), 0x005E49DB);  // 005E49D5 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 005E49DB add esp, 0x10
    zf = c.eax == c.esi;  // 005E49DE cmp eax, esi
    if (zf) c.eax = c.ebp;  // 005E49E0 cmovz eax, ebp
    c.ecx = c.esp + 0x14u;  // 005E49E3 lea ecx, [esp+0x14]
    W32(c.esp + 0xCu, c.eax);  // 005E49E7 mov [esp+0x0C], eax
    W8(c.esp + 0x20u, uint8_t(0x4u));  // 005E49EB mov byte ptr [esp+0x20], 0x04
    CallAt(c, 0x0011D640, 0x005E49F5);  // 005E49F0 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 005E49F5 lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, c.esi);  // 005E49F9 mov [esp+0x20], esi
    CallAt(c, 0x0011D640, 0x005E4A02);  // 005E49FD call 0x0011D640
    c.ecx = R32(0x921EBCu);  // 005E4A02 mov ecx, [0x00921EBC]
    c.eax = R32(c.ecx + 0x864u);  // 005E4A08 mov eax, [ecx+0x864]
    c.edx = c.esp + 0xCu;  // 005E4A0E lea edx, [esp+0x0C]
    Push(c, c.edx);  // 005E4A12 push edx
    Push(c, c.eax);  // 005E4A13 push eax
    CallAt(c, R32(0x922688u), 0x005E4A1A);  // 005E4A14 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 005E4A1A add esp, 0x08
    Push(c, 0x82DDA8u);  // 005E4A1D push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 005E4A22 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005E4A2B);  // 005E4A26 call 0x0011EB50
    Push(c, 0x80A7B4u);  // 005E4A2B push 0x80A7B4
    c.ecx = c.esp + 0x18u;  // 005E4A30 lea ecx, [esp+0x18]
    W32(c.esp + 0x24u, 0x6u);  // 005E4A34 mov dword ptr [esp+0x24], 0x06
    CallAt(c, 0x0011EB50, 0x005E4A41);  // 005E4A3C call 0x0011EB50
    Push(c, c.ebp);  // 005E4A41 push ebp
    Push(c, c.ebp);  // 005E4A42 push ebp
    c.eax = c.esp + 0x18u;  // 005E4A43 lea eax, [esp+0x18]
    Push(c, c.eax);  // 005E4A47 push eax
    c.ecx = c.esp + 0x20u;  // 005E4A48 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 005E4A4C push ecx
    W8(c.esp + 0x30u, uint8_t(0x7u));  // 005E4A4D mov byte ptr [esp+0x30], 0x07
    CallAt(c, R32(0x9221CCu), 0x005E4A58);  // 005E4A52 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 005E4A58 add esp, 0x10
    zf = c.eax == c.esi;  // 005E4A5B cmp eax, esi
    if (zf) c.eax = c.ebp;  // 005E4A5D cmovz eax, ebp
    c.ecx = c.esp + 0x14u;  // 005E4A60 lea ecx, [esp+0x14]
    W32(c.esp + 0xCu, c.eax);  // 005E4A64 mov [esp+0x0C], eax
    W8(c.esp + 0x20u, uint8_t(0x6u));  // 005E4A68 mov byte ptr [esp+0x20], 0x06
    CallAt(c, 0x0011D640, 0x005E4A72);  // 005E4A6D call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 005E4A72 lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, c.esi);  // 005E4A76 mov [esp+0x20], esi
    CallAt(c, 0x0011D640, 0x005E4A7F);  // 005E4A7A call 0x0011D640
    c.edi = R32(0x921EBCu);  // 005E4A7F mov edi, [0x00921EBC]
    c.eax = R32(c.edi + 0x878u);  // 005E4A85 mov eax, [edi+0x878]
    c.edi = c.edi + 0x870u;  // 005E4A8B add edi, 0x870
    if (c.eax <= c.ebp) {  // 005E4A93 jnbe 0x005E4AA0
        Push(c, 0x4u);  // 005E4A95 push 0x04
        Push(c, 0x1u);  // 005E4A97 push 0x01
        c.ecx = c.edi;  // 005E4A99 mov ecx, edi
        CallAt(c, 0x00015A90, 0x005E4AA0);  // 005E4A9B call 0x00015A90
    }
    c.edi = R32(c.edi);  // 005E4AA0 mov edi, [edi]
    c.eax = R32(c.edi);  // 005E4AA2 mov eax, [edi]
    c.edx = c.esp + 0xCu;  // 005E4AA4 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 005E4AA8 push edx
    Push(c, c.eax);  // 005E4AA9 push eax
    CallAt(c, R32(0x922688u), 0x005E4AB0);  // 005E4AAA call [0x00922688]
    c.esp = c.esp + 0x8u;  // 005E4AB0 add esp, 0x08
    Push(c, 0x82DDA8u);  // 005E4AB3 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 005E4AB8 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005E4AC1);  // 005E4ABC call 0x0011EB50
    Push(c, 0x80A798u);  // 005E4AC1 push 0x80A798
    c.ecx = c.esp + 0x18u;  // 005E4AC6 lea ecx, [esp+0x18]
    W32(c.esp + 0x24u, 0x8u);  // 005E4ACA mov dword ptr [esp+0x24], 0x08
    CallAt(c, 0x0011EB50, 0x005E4AD7);  // 005E4AD2 call 0x0011EB50
    Push(c, c.ebp);  // 005E4AD7 push ebp
    Push(c, c.ebp);  // 005E4AD8 push ebp
    c.eax = c.esp + 0x18u;  // 005E4AD9 lea eax, [esp+0x18]
    Push(c, c.eax);  // 005E4ADD push eax
    c.ecx = c.esp + 0x20u;  // 005E4ADE lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 005E4AE2 push ecx
    W8(c.esp + 0x30u, uint8_t(0x9u));  // 005E4AE3 mov byte ptr [esp+0x30], 0x09
    CallAt(c, R32(0x9221CCu), 0x005E4AEE);  // 005E4AE8 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 005E4AEE add esp, 0x10
    zf = c.eax == c.esi;  // 005E4AF1 cmp eax, esi
    if (zf) c.eax = c.ebp;  // 005E4AF3 cmovz eax, ebp
    c.ecx = c.esp + 0x14u;  // 005E4AF6 lea ecx, [esp+0x14]
    W32(c.esp + 0xCu, c.eax);  // 005E4AFA mov [esp+0x0C], eax
    W8(c.esp + 0x20u, uint8_t(0x8u));  // 005E4AFE mov byte ptr [esp+0x20], 0x08
    CallAt(c, 0x0011D640, 0x005E4B08);  // 005E4B03 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 005E4B08 lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, c.esi);  // 005E4B0C mov [esp+0x20], esi
    CallAt(c, 0x0011D640, 0x005E4B15);  // 005E4B10 call 0x0011D640
    c.edi = R32(0x921EBCu);  // 005E4B15 mov edi, [0x00921EBC]
    c.eax = R32(c.edi + 0x878u);  // 005E4B1B mov eax, [edi+0x878]
    c.edi = c.edi + 0x870u;  // 005E4B21 add edi, 0x870
    if (c.eax <= 0x1u) {  // 005E4B2A jnbe 0x005E4B37
        Push(c, 0x5u);  // 005E4B2C push 0x05
        Push(c, 0x2u);  // 005E4B2E push 0x02
        c.ecx = c.edi;  // 005E4B30 mov ecx, edi
        CallAt(c, 0x00015A90, 0x005E4B37);  // 005E4B32 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 005E4B37 mov eax, [edi]
    c.eax = c.eax + 0x4u;  // 005E4B39 add eax, 0x04
    c.eax = R32(c.eax);  // 005E4B3C mov eax, [eax]
    c.edx = c.esp + 0xCu;  // 005E4B3E lea edx, [esp+0x0C]
    Push(c, c.edx);  // 005E4B42 push edx
    Push(c, c.eax);  // 005E4B43 push eax
    CallAt(c, R32(0x922688u), 0x005E4B4A);  // 005E4B44 call [0x00922688]
    c.esp = c.esp + 0x4u;  // 005E4B4A add esp, 0x04
    c.ecx = c.esp;  // 005E4B4D mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 005E4B4F mov [esp+0x18], esp
    Push(c, 0x80C928u);  // 005E4B53 push 0x80C928
    CallAt(c, 0x0011EB50, 0x005E4B5D);  // 005E4B58 call 0x0011EB50
    CallAt(c, 0x005BD600, 0x005E4B62);  // 005E4B5D call 0x005BD600
    c.esp = c.esp + 0x4u;  // 005E4B62 add esp, 0x04
loc_005E4B65:
    Push(c, 0x7F96D8u);  // 005E4B65 push 0x7F96D8
    c.ecx = c.esp + 0x18u;  // 005E4B6A lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005E4B73);  // 005E4B6E call 0x0011EB50
    c.edi = R32(0x921EBCu);  // 005E4B73 mov edi, [0x00921EBC]
    Push(c, c.ecx);  // 005E4B79 push ecx
    c.ecx = c.esp;  // 005E4B7A mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005E4B7C mov [esp+0x14], esp
    Push(c, c.eax);  // 005E4B80 push eax
    W32(c.esp + 0x28u, 0xAu);  // 005E4B81 mov dword ptr [esp+0x28], 0x0A
    c.edi = c.edi + 0x864u;  // 005E4B89 add edi, 0x864
    CallAt(c, 0x0011D5E0, 0x005E4B94);  // 005E4B8F call 0x0011D5E0
    c.eax = R32(c.edi);  // 005E4B94 mov eax, [edi]
    Push(c, c.eax);  // 005E4B96 push eax
    CallAt(c, R32(0x922C44u), 0x005E4B9D);  // 005E4B97 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 005E4B9D add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 005E4BA0 lea ecx, [esp+0x14]
    W32(c.esp + 0x20u, c.esi);  // 005E4BA4 mov [esp+0x20], esi
    CallAt(c, 0x0011D640, 0x005E4BAD);  // 005E4BA8 call 0x0011D640
    Push(c, 0x7F96C0u);  // 005E4BAD push 0x7F96C0
    c.ecx = c.esp + 0x18u;  // 005E4BB2 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005E4BBB);  // 005E4BB6 call 0x0011EB50
    c.edi = R32(0x921EBCu);  // 005E4BBB mov edi, [0x00921EBC]
    Push(c, c.ecx);  // 005E4BC1 push ecx
    c.ecx = c.esp;  // 005E4BC2 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005E4BC4 mov [esp+0x14], esp
    Push(c, c.eax);  // 005E4BC8 push eax
    W32(c.esp + 0x28u, 0xBu);  // 005E4BC9 mov dword ptr [esp+0x28], 0x0B
    c.edi = c.edi + 0x8B8u;  // 005E4BD1 add edi, 0x8B8
    CallAt(c, 0x0011D5E0, 0x005E4BDC);  // 005E4BD7 call 0x0011D5E0
    c.ecx = R32(c.edi);  // 005E4BDC mov ecx, [edi]
    Push(c, c.ecx);  // 005E4BDE push ecx
    CallAt(c, R32(0x922C44u), 0x005E4BE5);  // 005E4BDF call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 005E4BE5 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 005E4BE8 lea ecx, [esp+0x14]
    W32(c.esp + 0x20u, c.esi);  // 005E4BEC mov [esp+0x20], esi
    CallAt(c, 0x0011D640, 0x005E4BF5);  // 005E4BF0 call 0x0011D640
    Push(c, 0x7F602Cu);  // 005E4BF5 push 0x7F602C
    c.ecx = c.esp + 0x18u;  // 005E4BFA lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005E4C03);  // 005E4BFE call 0x0011EB50
    c.edi = R32(0x921EBCu);  // 005E4C03 mov edi, [0x00921EBC]
    Push(c, c.ecx);  // 005E4C09 push ecx
    c.ecx = c.esp;  // 005E4C0A mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005E4C0C mov [esp+0x14], esp
    Push(c, c.eax);  // 005E4C10 push eax
    W32(c.esp + 0x28u, 0xCu);  // 005E4C11 mov dword ptr [esp+0x28], 0x0C
    c.edi = c.edi + 0x848u;  // 005E4C19 add edi, 0x848
    CallAt(c, 0x0011D5E0, 0x005E4C24);  // 005E4C1F call 0x0011D5E0
    c.edx = R32(c.edi);  // 005E4C24 mov edx, [edi]
    Push(c, c.edx);  // 005E4C26 push edx
    CallAt(c, R32(0x922C44u), 0x005E4C2D);  // 005E4C27 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 005E4C2D add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 005E4C30 lea ecx, [esp+0x14]
    W32(c.esp + 0x20u, c.esi);  // 005E4C34 mov [esp+0x20], esi
    CallAt(c, 0x0011D640, 0x005E4C3D);  // 005E4C38 call 0x0011D640
    Push(c, 0x7F6024u);  // 005E4C3D push 0x7F6024
    c.ecx = c.esp + 0x18u;  // 005E4C42 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005E4C4B);  // 005E4C46 call 0x0011EB50
    c.edi = R32(0x921EBCu);  // 005E4C4B mov edi, [0x00921EBC]
    Push(c, c.ecx);  // 005E4C51 push ecx
    c.ecx = c.esp;  // 005E4C52 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005E4C54 mov [esp+0x14], esp
    Push(c, c.eax);  // 005E4C58 push eax
    W32(c.esp + 0x28u, 0xDu);  // 005E4C59 mov dword ptr [esp+0x28], 0x0D
    c.edi = c.edi + 0x840u;  // 005E4C61 add edi, 0x840
    CallAt(c, 0x0011D5E0, 0x005E4C6C);  // 005E4C67 call 0x0011D5E0
    c.eax = R32(c.edi);  // 005E4C6C mov eax, [edi]
    Push(c, c.eax);  // 005E4C6E push eax
    CallAt(c, R32(0x922C44u), 0x005E4C75);  // 005E4C6F call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 005E4C75 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 005E4C78 lea ecx, [esp+0x14]
    W32(c.esp + 0x20u, c.esi);  // 005E4C7C mov [esp+0x20], esi
    CallAt(c, 0x0011D640, 0x005E4C85);  // 005E4C80 call 0x0011D640
    Push(c, 0x80C900u);  // 005E4C85 push 0x80C900
    c.ecx = c.esp + 0x18u;  // 005E4C8A lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005E4C93);  // 005E4C8E call 0x0011EB50
    c.ebp = c.eax;  // 005E4C93 mov ebp, eax
    c.edi = R32(0x921EBCu);  // 005E4C95 mov edi, [0x00921EBC]
    c.eax = R32(c.edi + 0x878u);  // 005E4C9B mov eax, [edi+0x878]
    c.edi = c.edi + 0x870u;  // 005E4CA1 add edi, 0x870
    ua = c.eax;
    W32(c.esp + 0x20u, 0xEu);  // 005E4CA9 mov dword ptr [esp+0x20], 0x0E
    if (int32_t(ua) == 0) {  // 005E4CB1 jnbe 0x005E4CBE
        Push(c, 0x4u);  // 005E4CB3 push 0x04
        Push(c, 0x1u);  // 005E4CB5 push 0x01
        c.ecx = c.edi;  // 005E4CB7 mov ecx, edi
        CallAt(c, 0x00015A90, 0x005E4CBE);  // 005E4CB9 call 0x00015A90
    }
    c.edi = R32(c.edi);  // 005E4CBE mov edi, [edi]
    Push(c, c.ecx);  // 005E4CC0 push ecx
    c.ecx = c.esp;  // 005E4CC1 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005E4CC3 mov [esp+0x14], esp
    Push(c, c.ebp);  // 005E4CC7 push ebp
    CallAt(c, 0x0011D5E0, 0x005E4CCD);  // 005E4CC8 call 0x0011D5E0
    c.ecx = R32(c.edi);  // 005E4CCD mov ecx, [edi]
    Push(c, c.ecx);  // 005E4CCF push ecx
    CallAt(c, R32(0x922C44u), 0x005E4CD6);  // 005E4CD0 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 005E4CD6 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 005E4CD9 lea ecx, [esp+0x14]
    W32(c.esp + 0x20u, c.esi);  // 005E4CDD mov [esp+0x20], esi
    CallAt(c, 0x0011D640, 0x005E4CE6);  // 005E4CE1 call 0x0011D640
    Push(c, c.ecx);  // 005E4CE6 push ecx
    c.ecx = c.esp;  // 005E4CE7 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 005E4CE9 mov [esp+0x18], esp
    Push(c, 0x80C8F0u);  // 005E4CED push 0x80C8F0
    CallAt(c, 0x0011EB50, 0x005E4CF7);  // 005E4CF2 call 0x0011EB50
    CallAt(c, 0x005BD800, 0x005E4CFC);  // 005E4CF7 call 0x005BD800
    c.esp = c.esp + 0x4u;  // 005E4CFC add esp, 0x04
    Push(c, 0x80C8D8u);  // 005E4CFF push 0x80C8D8
    c.ecx = c.esp + 0x18u;  // 005E4D04 lea ecx, [esp+0x18]
    c.edi = c.eax;  // 005E4D08 mov edi, eax
    CallAt(c, 0x0011EB50, 0x005E4D0F);  // 005E4D0A call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005E4D0F mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x8B8u);  // 005E4D15 mov eax, [edx+0x8B8]
    Push(c, c.edi);  // 005E4D1B push edi
    c.ecx = c.esp + 0x18u;  // 005E4D1C lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005E4D20 push ecx
    Push(c, c.eax);  // 005E4D21 push eax
    W32(c.esp + 0x2Cu, 0xFu);  // 005E4D22 mov dword ptr [esp+0x2C], 0x0F
    CallAt(c, R32(0x922548u), 0x005E4D30);  // 005E4D2A call [0x00922548]
    c.esp = c.esp + 0xCu;  // 005E4D30 add esp, 0x0C
    c.ecx = c.esp + 0x14u;  // 005E4D33 lea ecx, [esp+0x14]
    W32(c.esp + 0x20u, c.esi);  // 005E4D37 mov [esp+0x20], esi
    CallAt(c, 0x0011D640, 0x005E4D40);  // 005E4D3B call 0x0011D640
    Push(c, 0x80A268u);  // 005E4D40 push 0x80A268
    c.ecx = c.esp + 0x18u;  // 005E4D45 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005E4D4E);  // 005E4D49 call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005E4D4E mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x864u);  // 005E4D54 mov eax, [edx+0x864]
    Push(c, c.edi);  // 005E4D5A push edi
    c.ecx = c.esp + 0x18u;  // 005E4D5B lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005E4D5F push ecx
    Push(c, c.eax);  // 005E4D60 push eax
    W32(c.esp + 0x2Cu, 0x10u);  // 005E4D61 mov dword ptr [esp+0x2C], 0x10
    CallAt(c, R32(0x922548u), 0x005E4D6F);  // 005E4D69 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 005E4D6F add esp, 0x0C
    c.ecx = c.esp + 0x14u;  // 005E4D72 lea ecx, [esp+0x14]
    W32(c.esp + 0x20u, c.esi);  // 005E4D76 mov [esp+0x20], esi
    CallAt(c, 0x0011D640, 0x005E4D7F);  // 005E4D7A call 0x0011D640
    c.eax = R32(0x921EBCu);  // 005E4D7F mov eax, [0x00921EBC]
    if (c.eax != 0) {  // 005E4D86 jz 0x005E4D8D
        c.eax = c.eax + 0x4u;  // 005E4D88 add eax, 0x04
        goto loc_005E4D8F;  // 005E4D8B jmp 0x005E4D8F
    }
    c.eax = 0u;  // 005E4D8D xor eax, eax
loc_005E4D8F:
    LoadSS(c, 0, R32(0x83EC24u));  // 005E4D8F movss xmm0, dword ptr [0x0083EC24]
    c.esi = R32(c.eax);  // 005E4D97 mov esi, [eax]
    Push(c, 0x14u);  // 005E4D99 push 0x14
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 005E4D9B movss [esp+0x18], xmm0
    CallAt(c, R32(0x922928u), 0x005E4DA7);  // 005E4DA1 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005E4DA7 add esp, 0x04
    if (c.eax != 0) {  // 005E4DAC jz 0x005E4DCB
        c.edx = R32(c.esp + 0x14u);  // 005E4DAE mov edx, [esp+0x14]
        W32(c.eax, 0x7F4BE4u);  // 005E4DB2 mov dword ptr [eax], 0x7F4BE4
        W32(c.eax + 0x4u, 0x148CE0u);  // 005E4DB8 mov dword ptr [eax+0x04], 0x148CE0
        W32(c.eax + 0x8u, c.esi);  // 005E4DBF mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edx);  // 005E4DC2 mov [eax+0x0C], edx
        W8(c.eax + 0x10u, uint8_t(0x1u));  // 005E4DC5 mov byte ptr [eax+0x10], 0x01
        goto loc_005E4DCD;  // 005E4DC9 jmp 0x005E4DCD
    }
    c.eax = 0u;  // 005E4DCB xor eax, eax
loc_005E4DCD:
    Push(c, 0x0u);  // 005E4DCD push 0x00
    Push(c, c.eax);  // 005E4DCF push eax
    Push(c, c.esi);  // 005E4DD0 push esi
    Push(c, 0x0u);  // 005E4DD1 push 0x00
    Push(c, 0x0u);  // 005E4DD3 push 0x00
    Push(c, 0x0u);  // 005E4DD5 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005E4DDD);  // 005E4DD7 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005E4DDD add esp, 0x18
    CallAt(c, 0x005DEDF0, 0x005E4DE5);  // 005E4DE0 call 0x005DEDF0
    c.ecx = R32(c.esp + 0x18u);  // 005E4DE5 mov ecx, [esp+0x18]
    c.edi = Pop(c);  // 005E4DE9 pop edi
    c.esi = Pop(c);  // 005E4DEA pop esi
    W32(c.fs_base, c.ecx);  // 005E4DEB mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 005E4DF2 pop ebp
    c.esp = c.esp + 0x18u;  // 005E4DF3 add esp, 0x18
    return Ret(c);  // 005E4DF6 ret
}

// BroLvl_gela_Event3Mortars (005E8360): calls BroLvl_gela_WaitOnZone_WaitOnObject_5BD7B0 ("gela_zone06"), BroLvl_gela_WaitOnZone_WaitOnObject_5BD7B0 ("gela_zone07"), HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, StringMap_Index_PROLOGUE_461120 ("artillery_sand"), Scr_GetEntArray ("pos_event03_mortar"), Scr_StartThread_ent_vec_f_str_GELA ("stop mortars"), BroLvl_gela_FindZoneAndWait_WaitOnObject_5BD800 ("gela_dyn_vehicles1"), the script interface's GScr_GetEntArray ("pos_event3_higgins_drone_B"), the script interface's ScrEnt_GetOrigin ("script_model"), the script interface's GScr_Spawn, the script interface's GScr_SetModel ("v_higgins_lcvp_intro"), the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_SetAngles, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitFrames, BroLvl_gela_FindZoneAndWait_WaitOnObject_5BD800 ("gela_bunkers"), the script interface's GScr_GetEntArray ("pos_event03_lci_docked"), the script interface's ScrEnt_GetOrigin ("script_model"), the script interface's GScr_Spawn, the script interface's GScr_SetModel ("v_lci_1"), the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_SetAngles, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_GetEntArray ("path_event03_drone_beach_B"), Scr_StartThread_ent_arrent_i_PROLOGUE, BroScr_SpawnEventDronesCall_1 ("path_event03_shrimp_lci_docked"), Scr_Free (2 times); sets to 1 the byte +0x5C of an object it holds (the level object for a notify); threads of BroScr_MortarGroupShuffledLoopCall_4, BroLvl_gela_Event2DronesRunning; in an SEH frame, its script strings released
void BroLvl_gela_Event3Mortars(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005E8360 push 0xFFFFFFFF
    Push(c, 0x351B85u);  // 005E8362 push 0x351B85
    c.eax = R32(c.fs_base);  // 005E8367 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005E836D push eax
    W32(c.fs_base, c.esp);  // 005E836E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x34u;  // 005E8375 sub esp, 0x34
    Push(c, c.ebx);  // 005E8378 push ebx
    Push(c, c.ebp);  // 005E8379 push ebp
    Push(c, c.esi);  // 005E837A push esi
    Push(c, c.edi);  // 005E837B push edi
    Push(c, c.ecx);  // 005E837C push ecx
    c.ecx = c.esp;  // 005E837D mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 005E837F mov [esp+0x18], esp
    Push(c, 0x80BCE0u);  // 005E8383 push 0x80BCE0
    CallAt(c, 0x0011EB50, 0x005E838D);  // 005E8388 call 0x0011EB50
    CallAt(c, 0x005BD7B0, 0x005E8392);  // 005E838D call 0x005BD7B0
    c.ecx = c.esp;  // 005E8392 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 005E8394 mov [esp+0x18], esp
    Push(c, 0x80BCD4u);  // 005E8398 push 0x80BCD4
    CallAt(c, 0x0011EB50, 0x005E83A2);  // 005E839D call 0x0011EB50
    CallAt(c, 0x005BD7B0, 0x005E83A7);  // 005E83A2 call 0x005BD7B0
    c.edi = R32(0x921EBCu);  // 005E83A7 mov edi, [0x00921EBC]
    c.esp = c.esp + 0x4u;  // 005E83AD add esp, 0x04
    c.eax = c.esp + 0x10u;  // 005E83B0 lea eax, [esp+0x10]
    Push(c, c.eax);  // 005E83B4 push eax
    c.ecx = c.esp + 0x18u;  // 005E83B5 lea ecx, [esp+0x18]
    c.edi = c.edi + 0x2E8u;  // 005E83B9 add edi, 0x2E8
    Push(c, c.ecx);  // 005E83BF push ecx
    c.esi = 0x2C509C05u;  // 005E83C0 mov esi, 0x2C509C05
    c.ecx = c.edi;  // 005E83C5 mov ecx, edi
    W32(c.esp + 0x18u, c.esi);  // 005E83C7 mov [esp+0x18], esi
    CallAt(c, 0x0045E6D0, 0x005E83D0);  // 005E83CB call 0x0045E6D0
    c.ecx = R32(c.edi + 0x8u);  // 005E83D0 mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x14u);  // 005E83D3 mov eax, [esp+0x14]
    if (c.eax == c.ecx) {  // 005E83D9 jnz 0x005E83FC
        c.edx = R32(0x922EC0u);  // 005E83DB mov edx, [0x00922EC0]
        c.eax = c.esp + 0x20u;  // 005E83E1 lea eax, [esp+0x20]
        Push(c, c.eax);  // 005E83E5 push eax
        c.ecx = c.esp + 0x18u;  // 005E83E6 lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 005E83EA push ecx
        c.ecx = c.edi;  // 005E83EB mov ecx, edi
        W32(c.esp + 0x28u, c.esi);  // 005E83ED mov [esp+0x28], esi
        W32(c.esp + 0x2Cu, c.edx);  // 005E83F1 mov [esp+0x2C], edx
        CallAt(c, 0x004608A0, 0x005E83FA);  // 005E83F5 call 0x004608A0
        c.eax = R32(c.eax);  // 005E83FA mov eax, [eax]
    }
    c.ebx = 0u;  // 005E83FC xor ebx, ebx
    W32(c.eax + 0xCu, c.ebx);  // 005E83FE mov [eax+0x0C], ebx
    c.edi = R32(0x921EBCu);  // 005E8401 mov edi, [0x00921EBC]
    c.edx = c.esp + 0x14u;  // 005E8407 lea edx, [esp+0x14]
    Push(c, c.edx);  // 005E840B push edx
    c.eax = c.esp + 0x14u;  // 005E840C lea eax, [esp+0x14]
    c.edi = c.edi + 0x208u;  // 005E8410 add edi, 0x208
    Push(c, c.eax);  // 005E8416 push eax
    c.ecx = c.edi;  // 005E8417 mov ecx, edi
    W32(c.esp + 0x1Cu, c.esi);  // 005E8419 mov [esp+0x1C], esi
    CallAt(c, 0x0045E6D0, 0x005E8422);  // 005E841D call 0x0045E6D0
    c.ecx = R32(c.edi + 0x8u);  // 005E8422 mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x10u);  // 005E8425 mov eax, [esp+0x10]
    if (c.eax == c.ecx) {  // 005E842B jnz 0x005E844E
        c.ecx = R32(0x922EC0u);  // 005E842D mov ecx, [0x00922EC0]
        c.edx = c.esp + 0x20u;  // 005E8433 lea edx, [esp+0x20]
        Push(c, c.edx);  // 005E8437 push edx
        c.eax = c.esp + 0x18u;  // 005E8438 lea eax, [esp+0x18]
        W32(c.esp + 0x28u, c.ecx);  // 005E843C mov [esp+0x28], ecx
        Push(c, c.eax);  // 005E8440 push eax
        c.ecx = c.edi;  // 005E8441 mov ecx, edi
        W32(c.esp + 0x28u, c.esi);  // 005E8443 mov [esp+0x28], esi
        CallAt(c, 0x004608A0, 0x005E844C);  // 005E8447 call 0x004608A0
        c.eax = R32(c.eax);  // 005E844C mov eax, [eax]
    }
    W32(c.eax + 0xCu, 0x1u);  // 005E844E mov dword ptr [eax+0x0C], 0x01
    c.edi = R32(0x921EBCu);  // 005E8455 mov edi, [0x00921EBC]
    c.ecx = c.esp + 0x14u;  // 005E845B lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 005E845F push ecx
    c.edx = c.esp + 0x14u;  // 005E8460 lea edx, [esp+0x14]
    c.edi = c.edi + 0x71Cu;  // 005E8464 add edi, 0x71C
    Push(c, c.edx);  // 005E846A push edx
    c.ecx = c.edi;  // 005E846B mov ecx, edi
    W32(c.esp + 0x1Cu, c.esi);  // 005E846D mov [esp+0x1C], esi
    CallAt(c, 0x0045E6D0, 0x005E8476);  // 005E8471 call 0x0045E6D0
    c.ecx = R32(c.edi + 0x8u);  // 005E8476 mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x10u);  // 005E8479 mov eax, [esp+0x10]
    if (c.eax == c.ecx) {  // 005E847F jnz 0x005E84A1
        c.eax = R32(0x922EC0u);  // 005E8481 mov eax, [0x00922EC0]
        c.ecx = c.esp + 0x20u;  // 005E8486 lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 005E848A push ecx
        c.edx = c.esp + 0x18u;  // 005E848B lea edx, [esp+0x18]
        Push(c, c.edx);  // 005E848F push edx
        c.ecx = c.edi;  // 005E8490 mov ecx, edi
        W32(c.esp + 0x28u, c.esi);  // 005E8492 mov [esp+0x28], esi
        W32(c.esp + 0x2Cu, c.eax);  // 005E8496 mov [esp+0x2C], eax
        CallAt(c, 0x004608A0, 0x005E849F);  // 005E849A call 0x004608A0
        c.eax = R32(c.eax);  // 005E849F mov eax, [eax]
    }
    W32(c.eax + 0xCu, c.ebx);  // 005E84A1 mov [eax+0x0C], ebx
    c.ecx = R32(0x921EBCu);  // 005E84A4 mov ecx, [0x00921EBC]
    Push(c, 0x80A850u);  // 005E84AA push 0x80A850
    c.eax = c.esp + 0x18u;  // 005E84AF lea eax, [esp+0x18]
    Push(c, c.eax);  // 005E84B3 push eax
    c.ecx = c.ecx + 0x488u;  // 005E84B4 add ecx, 0x488
    W32(c.esp + 0x1Cu, c.esi);  // 005E84BA mov [esp+0x1C], esi
    CallAt(c, 0x00461120, 0x005E84C3);  // 005E84BE call 0x00461120
    c.ecx = c.eax;  // 005E84C3 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005E84CA);  // 005E84C5 call 0x0011DD20
    W32(c.esp + 0x38u, c.ebx);  // 005E84CA mov [esp+0x38], ebx
    W32(c.esp + 0x3Cu, c.ebx);  // 005E84CE mov [esp+0x3C], ebx
    W32(c.esp + 0x40u, c.ebx);  // 005E84D2 mov [esp+0x40], ebx
    Push(c, 0x80CC88u);  // 005E84D6 push 0x80CC88
    c.ecx = c.esp + 0x14u;  // 005E84DB lea ecx, [esp+0x14]
    W32(c.esp + 0x50u, c.ebx);  // 005E84DF mov [esp+0x50], ebx
    CallAt(c, 0x0011EB50, 0x005E84E8);  // 005E84E3 call 0x0011EB50
    Push(c, c.ebx);  // 005E84E8 push ebx
    c.ecx = c.esp + 0x3Cu;  // 005E84E9 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 005E84ED push ecx
    c.eax = 0x2D36ED4Eu;  // 005E84EE mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 005E84F3 push eax
    c.edx = c.esp + 0x1Cu;  // 005E84F4 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005E84F8 push edx
    W8(c.esp + 0x5Cu, uint8_t(0x1u));  // 005E84F9 mov byte ptr [esp+0x5C], 0x01
    CallAt(c, 0x0011F5D0, 0x005E8503);  // 005E84FE call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005E8503 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005E8506 lea ecx, [esp+0x10]
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 005E850A mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x005E8513);  // 005E850E call 0x0011D640
    c.eax = R32(0x921EBCu);  // 005E8513 mov eax, [0x00921EBC]
    if (c.eax != c.ebx) {  // 005E851A jz 0x005E8521
        c.edi = c.eax + 0x4u;  // 005E851C lea edi, [eax+0x04]
        goto loc_005E8523;  // 005E851F jmp 0x005E8523
    }
    c.edi = 0u;  // 005E8521 xor edi, edi
loc_005E8523:
    Push(c, 0x808EE4u);  // 005E8523 push 0x808EE4
    c.ecx = c.esp + 0x14u;  // 005E8528 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005E8531);  // 005E852C call 0x0011EB50
    c.ecx = c.esp + 0x14u;  // 005E8531 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 005E8535 push ecx
    Push(c, c.eax);  // 005E8536 push eax
    c.edx = c.esp + 0x40u;  // 005E8537 lea edx, [esp+0x40]
    Push(c, c.edx);  // 005E853B push edx
    Push(c, c.ecx);  // 005E853C push ecx
    c.ecx = R32(c.edi);  // 005E853D mov ecx, [edi]
    c.eax = c.esp;  // 005E853F mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 005E8541 mov [esp+0x30], esp
    Push(c, 0x172840u);  // 005E8545 push 0x172840
    Push(c, c.ebx);  // 005E854A push ebx
    Push(c, c.ebx);  // 005E854B push ebx
    Push(c, c.ebx);  // 005E854C push ebx
    Push(c, c.ebx);  // 005E854D push ebx
    W8(c.esp + 0x70u, uint8_t(0x2u));  // 005E854E mov byte ptr [esp+0x70], 0x02
    W32(c.esp + 0x38u, c.esi);  // 005E8553 mov [esp+0x38], esi
    W32(c.eax, c.ecx);  // 005E8557 mov [eax], ecx
    CallAt(c, 0x00602B40, 0x005E855E);  // 005E8559 call 0x00602B40
    c.esp = c.esp + 0x24u;  // 005E855E add esp, 0x24
    c.ecx = c.esp + 0x10u;  // 005E8561 lea ecx, [esp+0x10]
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 005E8565 mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x005E856E);  // 005E8569 call 0x0011D640
    Push(c, c.ecx);  // 005E856E push ecx
    c.ecx = c.esp;  // 005E856F mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 005E8571 mov [esp+0x24], esp
    Push(c, 0x808F48u);  // 005E8575 push 0x808F48
    CallAt(c, 0x0011EB50, 0x005E857F);  // 005E857A call 0x0011EB50
    CallAt(c, 0x005BD800, 0x005E8584);  // 005E857F call 0x005BD800
    c.esp = c.esp + 0x4u;  // 005E8584 add esp, 0x04
    Push(c, 0x80CC6Cu);  // 005E8587 push 0x80CC6C
    c.ecx = c.esp + 0x14u;  // 005E858C lea ecx, [esp+0x14]
    c.ebp = c.eax;  // 005E8590 mov ebp, eax
    CallAt(c, 0x0011EB50, 0x005E8597);  // 005E8592 call 0x0011EB50
    Push(c, c.ebx);  // 005E8597 push ebx
    Push(c, c.ebx);  // 005E8598 push ebx
    Push(c, c.ebx);  // 005E8599 push ebx
    c.edx = c.esp + 0x1Cu;  // 005E859A lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005E859E push 0xD786B4C
    Push(c, c.edx);  // 005E85A3 push edx
    W8(c.esp + 0x60u, uint8_t(0x3u));  // 005E85A4 mov byte ptr [esp+0x60], 0x03
    CallAt(c, R32(0x9221C4u), 0x005E85AF);  // 005E85A9 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005E85AF add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005E85B2 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 005E85B6 mov edi, eax
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 005E85B8 mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x005E85C1);  // 005E85BC call 0x0011D640
    Push(c, 0x83AB98u);  // 005E85C1 push 0x83AB98
    c.ecx = c.esp + 0x14u;  // 005E85C6 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005E85CF);  // 005E85CA call 0x0011EB50
    c.eax = c.esp + 0x14u;  // 005E85CF lea eax, [esp+0x14]
    Push(c, c.edi);  // 005E85D3 push edi
    Push(c, c.eax);  // 005E85D4 push eax
    W8(c.esp + 0x54u, uint8_t(0x4u));  // 005E85D5 mov byte ptr [esp+0x54], 0x04
    CallAt(c, R32(0x922B20u), 0x005E85E0);  // 005E85DA call [0x00922B20]
    c.ecx = R32(c.eax);  // 005E85E0 mov ecx, [eax]
    W32(c.esp + 0x28u, c.ecx);  // 005E85E2 mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x4u);  // 005E85E6 mov edx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.edx);  // 005E85E9 mov [esp+0x2C], edx
    c.eax = R32(c.eax + 0x8u);  // 005E85ED mov eax, [eax+0x08]
    Push(c, c.ebx);  // 005E85F0 push ebx
    c.ecx = c.esp + 0x2Cu;  // 005E85F1 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 005E85F5 push ecx
    c.edx = c.esp + 0x20u;  // 005E85F6 lea edx, [esp+0x20]
    Push(c, c.edx);  // 005E85FA push edx
    W32(c.esp + 0x3Cu, c.eax);  // 005E85FB mov [esp+0x3C], eax
    CallAt(c, R32(0x9222F0u), 0x005E8605);  // 005E85FF call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 005E8605 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005E8608 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 005E860C mov esi, eax
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 005E860E mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x005E8617);  // 005E8612 call 0x0011D640
    Push(c, 0x80A38Cu);  // 005E8617 push 0x80A38C
    c.ecx = c.esp + 0x14u;  // 005E861C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005E8625);  // 005E8620 call 0x0011EB50
    Push(c, c.ebp);  // 005E8625 push ebp
    c.eax = c.esp + 0x14u;  // 005E8626 lea eax, [esp+0x14]
    Push(c, c.eax);  // 005E862A push eax
    Push(c, c.esi);  // 005E862B push esi
    W8(c.esp + 0x58u, uint8_t(0x5u));  // 005E862C mov byte ptr [esp+0x58], 0x05
    CallAt(c, R32(0x922548u), 0x005E8637);  // 005E8631 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 005E8637 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 005E863A lea ecx, [esp+0x10]
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 005E863E mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x005E8647);  // 005E8642 call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 005E8647 lea ecx, [esp+0x20]
    Push(c, c.edi);  // 005E864B push edi
    Push(c, c.ecx);  // 005E864C push ecx
    CallAt(c, R32(0x922BA0u), 0x005E8653);  // 005E864D call [0x00922BA0]
    Push(c, c.ecx);  // 005E8653 push ecx
    c.ecx = R32(c.eax);  // 005E8654 mov ecx, [eax]
    c.edx = c.esp;  // 005E8656 mov edx, esp
    W32(c.edx, c.ecx);  // 005E8658 mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 005E865A mov ecx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 005E865D mov eax, [eax+0x08]
    W32(c.edx + 0x4u, c.ecx);  // 005E8660 mov [edx+0x04], ecx
    Push(c, c.esi);  // 005E8663 push esi
    W32(c.edx + 0x8u, c.eax);  // 005E8664 mov [edx+0x08], eax
    CallAt(c, R32(0x922BA4u), 0x005E866D);  // 005E8667 call [0x00922BA4]
    Push(c, 0xCu);  // 005E866D push 0x0C
    CallAt(c, R32(0x922928u), 0x005E8675);  // 005E866F call [0x00922928]
    c.esp = c.esp + 0x14u;  // 005E8675 add esp, 0x14
    if (c.eax != c.ebx) {  // 005E867A jz 0x005E868E
        W32(c.eax, 0x7F5BA0u);  // 005E867C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5BEF20u);  // 005E8682 mov dword ptr [eax+0x04], 0x5BEF20
        W32(c.eax + 0x8u, c.esi);  // 005E8689 mov [eax+0x08], esi
        goto loc_005E8690;  // 005E868C jmp 0x005E8690
    }
    c.eax = 0u;  // 005E868E xor eax, eax
loc_005E8690:
    Push(c, c.ebx);  // 005E8690 push ebx
    Push(c, c.eax);  // 005E8691 push eax
    Push(c, c.esi);  // 005E8692 push esi
    Push(c, c.ebx);  // 005E8693 push ebx
    Push(c, c.ebx);  // 005E8694 push ebx
    Push(c, c.ebx);  // 005E8695 push ebx
    CallAt(c, R32(0x92216Cu), 0x005E869C);  // 005E8696 call [0x0092216C]
    Push(c, c.ebx);  // 005E869C push ebx
    CallAt(c, 0x0011E540, 0x005E86A2);  // 005E869D call 0x0011E540
    c.esp = c.esp + 0x18u;  // 005E86A2 add esp, 0x18
    c.ecx = c.esp;  // 005E86A5 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 005E86A7 mov [esp+0x24], esp
    Push(c, 0x80A3B0u);  // 005E86AB push 0x80A3B0
    CallAt(c, 0x0011EB50, 0x005E86B5);  // 005E86B0 call 0x0011EB50
    CallAt(c, 0x005BD800, 0x005E86BA);  // 005E86B5 call 0x005BD800
    c.esp = c.esp + 0x4u;  // 005E86BA add esp, 0x04
    Push(c, 0x80CC54u);  // 005E86BD push 0x80CC54
    c.ecx = c.esp + 0x14u;  // 005E86C2 lea ecx, [esp+0x14]
    c.ebp = c.eax;  // 005E86C6 mov ebp, eax
    CallAt(c, 0x0011EB50, 0x005E86CD);  // 005E86C8 call 0x0011EB50
    Push(c, c.ebx);  // 005E86CD push ebx
    Push(c, c.ebx);  // 005E86CE push ebx
    Push(c, c.ebx);  // 005E86CF push ebx
    c.ecx = c.esp + 0x1Cu;  // 005E86D0 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005E86D4 push 0xD786B4C
    Push(c, c.ecx);  // 005E86D9 push ecx
    W8(c.esp + 0x60u, uint8_t(0x6u));  // 005E86DA mov byte ptr [esp+0x60], 0x06
    CallAt(c, R32(0x9221C4u), 0x005E86E5);  // 005E86DF call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005E86E5 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005E86E8 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 005E86EC mov edi, eax
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 005E86EE mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x005E86F7);  // 005E86F2 call 0x0011D640
    Push(c, 0x83AB98u);  // 005E86F7 push 0x83AB98
    c.ecx = c.esp + 0x14u;  // 005E86FC lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005E8705);  // 005E8700 call 0x0011EB50
    c.edx = c.esp + 0x14u;  // 005E8705 lea edx, [esp+0x14]
    Push(c, c.edi);  // 005E8709 push edi
    Push(c, c.edx);  // 005E870A push edx
    W8(c.esp + 0x54u, uint8_t(0x7u));  // 005E870B mov byte ptr [esp+0x54], 0x07
    CallAt(c, R32(0x922B20u), 0x005E8716);  // 005E8710 call [0x00922B20]
    c.ecx = R32(c.eax);  // 005E8716 mov ecx, [eax]
    W32(c.esp + 0x28u, c.ecx);  // 005E8718 mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x4u);  // 005E871C mov edx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.edx);  // 005E871F mov [esp+0x2C], edx
    c.eax = R32(c.eax + 0x8u);  // 005E8723 mov eax, [eax+0x08]
    Push(c, c.ebx);  // 005E8726 push ebx
    c.ecx = c.esp + 0x2Cu;  // 005E8727 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 005E872B push ecx
    c.edx = c.esp + 0x20u;  // 005E872C lea edx, [esp+0x20]
    Push(c, c.edx);  // 005E8730 push edx
    W32(c.esp + 0x3Cu, c.eax);  // 005E8731 mov [esp+0x3C], eax
    CallAt(c, R32(0x9222F0u), 0x005E873B);  // 005E8735 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 005E873B add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005E873E lea ecx, [esp+0x10]
    c.esi = c.eax;  // 005E8742 mov esi, eax
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 005E8744 mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x005E874D);  // 005E8748 call 0x0011D640
    Push(c, 0x80CC4Cu);  // 005E874D push 0x80CC4C
    c.ecx = c.esp + 0x14u;  // 005E8752 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005E875B);  // 005E8756 call 0x0011EB50
    Push(c, c.ebp);  // 005E875B push ebp
    c.eax = c.esp + 0x14u;  // 005E875C lea eax, [esp+0x14]
    Push(c, c.eax);  // 005E8760 push eax
    Push(c, c.esi);  // 005E8761 push esi
    W8(c.esp + 0x58u, uint8_t(0x8u));  // 005E8762 mov byte ptr [esp+0x58], 0x08
    CallAt(c, R32(0x922548u), 0x005E876D);  // 005E8767 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 005E876D add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 005E8770 lea ecx, [esp+0x10]
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 005E8774 mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x005E877D);  // 005E8778 call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 005E877D lea ecx, [esp+0x20]
    Push(c, c.edi);  // 005E8781 push edi
    Push(c, c.ecx);  // 005E8782 push ecx
    CallAt(c, R32(0x922BA0u), 0x005E8789);  // 005E8783 call [0x00922BA0]
    Push(c, c.ecx);  // 005E8789 push ecx
    c.ecx = R32(c.eax);  // 005E878A mov ecx, [eax]
    c.edx = c.esp;  // 005E878C mov edx, esp
    W32(c.edx, c.ecx);  // 005E878E mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 005E8790 mov ecx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 005E8793 mov eax, [eax+0x08]
    W32(c.edx + 0x4u, c.ecx);  // 005E8796 mov [edx+0x04], ecx
    Push(c, c.esi);  // 005E8799 push esi
    W32(c.edx + 0x8u, c.eax);  // 005E879A mov [edx+0x08], eax
    CallAt(c, R32(0x922BA4u), 0x005E87A3);  // 005E879D call [0x00922BA4]
    Push(c, 0xCu);  // 005E87A3 push 0x0C
    CallAt(c, R32(0x922928u), 0x005E87AB);  // 005E87A5 call [0x00922928]
    c.esp = c.esp + 0x14u;  // 005E87AB add esp, 0x14
    if (c.eax != c.ebx) {  // 005E87B0 jz 0x005E87C4
        W32(c.eax, 0x7F5BA0u);  // 005E87B2 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5BEF20u);  // 005E87B8 mov dword ptr [eax+0x04], 0x5BEF20
        W32(c.eax + 0x8u, c.esi);  // 005E87BF mov [eax+0x08], esi
        goto loc_005E87C6;  // 005E87C2 jmp 0x005E87C6
    }
    c.eax = 0u;  // 005E87C4 xor eax, eax
loc_005E87C6:
    Push(c, c.ebx);  // 005E87C6 push ebx
    Push(c, c.eax);  // 005E87C7 push eax
    Push(c, c.esi);  // 005E87C8 push esi
    Push(c, c.ebx);  // 005E87C9 push ebx
    Push(c, c.ebx);  // 005E87CA push ebx
    Push(c, c.ebx);  // 005E87CB push ebx
    CallAt(c, R32(0x92216Cu), 0x005E87D2);  // 005E87CC call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005E87D2 add esp, 0x18
    W32(c.esp + 0x2Cu, c.ebx);  // 005E87D5 mov [esp+0x2C], ebx
    W32(c.esp + 0x30u, c.ebx);  // 005E87D9 mov [esp+0x30], ebx
    W32(c.esp + 0x34u, c.ebx);  // 005E87DD mov [esp+0x34], ebx
    Push(c, 0x80CC30u);  // 005E87E1 push 0x80CC30
    c.ecx = c.esp + 0x14u;  // 005E87E6 lea ecx, [esp+0x14]
    W8(c.esp + 0x50u, uint8_t(0x9u));  // 005E87EA mov byte ptr [esp+0x50], 0x09
    CallAt(c, 0x0011EB50, 0x005E87F4);  // 005E87EF call 0x0011EB50
    Push(c, c.ebx);  // 005E87F4 push ebx
    c.ecx = c.esp + 0x30u;  // 005E87F5 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 005E87F9 push ecx
    c.eax = 0x2D36ED4Eu;  // 005E87FA mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 005E87FF push eax
    c.edx = c.esp + 0x1Cu;  // 005E8800 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005E8804 push edx
    W8(c.esp + 0x5Cu, uint8_t(0xAu));  // 005E8805 mov byte ptr [esp+0x5C], 0x0A
    CallAt(c, 0x0011F5D0, 0x005E880F);  // 005E880A call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005E880F add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005E8812 lea ecx, [esp+0x10]
    W8(c.esp + 0x4Cu, uint8_t(0x9u));  // 005E8816 mov byte ptr [esp+0x4C], 0x09
    CallAt(c, 0x0011D640, 0x005E8820);  // 005E881B call 0x0011D640
    c.eax = R32(0x921EBCu);  // 005E8820 mov eax, [0x00921EBC]
    if (c.eax != c.ebx) {  // 005E8827 jz 0x005E882E
        c.ecx = c.eax + 0x4u;  // 005E8829 lea ecx, [eax+0x04]
        goto loc_005E8830;  // 005E882C jmp 0x005E8830
    }
    c.ecx = 0u;  // 005E882E xor ecx, ecx
loc_005E8830:
    c.eax = c.esp + 0x14u;  // 005E8830 lea eax, [esp+0x14]
    Push(c, c.eax);  // 005E8834 push eax
    c.edx = c.esp + 0x30u;  // 005E8835 lea edx, [esp+0x30]
    Push(c, c.edx);  // 005E8839 push edx
    Push(c, c.ecx);  // 005E883A push ecx
    c.ecx = R32(c.ecx);  // 005E883B mov ecx, [ecx]
    c.eax = c.esp;  // 005E883D mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 005E883F mov [esp+0x2C], esp
    Push(c, 0x5CCCD0u);  // 005E8843 push 0x5CCCD0
    Push(c, c.ebx);  // 005E8848 push ebx
    Push(c, c.ebx);  // 005E8849 push ebx
    Push(c, c.ebx);  // 005E884A push ebx
    Push(c, c.ebx);  // 005E884B push ebx
    W32(c.esp + 0x34u, 0x60u);  // 005E884C mov dword ptr [esp+0x34], 0x60
    W32(c.eax, c.ecx);  // 005E8854 mov [eax], ecx
    CallAt(c, 0x0045E0C0, 0x005E885B);  // 005E8856 call 0x0045E0C0
    c.eax = R32(0x921EBCu);  // 005E885B mov eax, [0x00921EBC]
    c.esp = c.esp + 0x20u;  // 005E8860 add esp, 0x20
    if (c.eax != c.ebx) {  // 005E8865 jz 0x005E886C
        c.esi = c.eax + 0x4u;  // 005E8867 lea esi, [eax+0x04]
        goto loc_005E886E;  // 005E886A jmp 0x005E886E
    }
    c.esi = 0u;  // 005E886C xor esi, esi
loc_005E886E:
    Push(c, c.ecx);  // 005E886E push ecx
    c.ecx = c.esp;  // 005E886F mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 005E8871 mov [esp+0x24], esp
    Push(c, 0x808F68u);  // 005E8875 push 0x808F68
    CallAt(c, 0x0011EB50, 0x005E887F);  // 005E887A call 0x0011EB50
    c.edx = R32(c.esi);  // 005E887F mov edx, [esi]
    Push(c, c.ecx);  // 005E8881 push ecx
    c.eax = c.esp;  // 005E8882 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 005E8884 mov [esp+0x28], esp
    W32(c.eax, c.edx);  // 005E8888 mov [eax], edx
    CallAt(c, 0x00174F60, 0x005E888F);  // 005E888A call 0x00174F60
    c.eax = R32(c.esp + 0x34u);  // 005E888F mov eax, [esp+0x34]
    c.esp = c.esp + 0x8u;  // 005E8893 add esp, 0x08
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 005E8898 mov byte ptr [esp+0x4C], bl
    if (ua != ub) {  // 005E889C jz 0x005E88A7
        Push(c, c.eax);  // 005E889E push eax
        CallAt(c, 0x002F5E10, 0x005E88A4);  // 005E889F call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005E88A4 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x38u);  // 005E88A7 mov eax, [esp+0x38]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x4Cu, 0xFFFFFFFFu);  // 005E88AD mov dword ptr [esp+0x4C], 0xFFFFFFFF
    if (ua != ub) {  // 005E88B5 jz 0x005E88C0
        Push(c, c.eax);  // 005E88B7 push eax
        CallAt(c, 0x002F5E10, 0x005E88BD);  // 005E88B8 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005E88BD add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x44u);  // 005E88C0 mov ecx, [esp+0x44]
    c.edi = Pop(c);  // 005E88C4 pop edi
    c.esi = Pop(c);  // 005E88C5 pop esi
    c.ebp = Pop(c);  // 005E88C6 pop ebp
    W32(c.fs_base, c.ecx);  // 005E88C7 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005E88CE pop ebx
    c.esp = c.esp + 0x40u;  // 005E88CF add esp, 0x40
    return Ret(c);  // 005E88D2 ret
}

// BroLvl_gela_Event3PillboxA (005E9610): calls Scr_GetEntArray ("ent_evnt03_pillboxA"), DynArray_Resize, the script interface's GScr_ForceSpawn, DynArray_Resize, BroLvl_gela_GetEntArray_RotateTo ("door_event03_2"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, ScrWait_NotifyName ("blam"), the script interface's GScr_GetEntArray ("pos_evnt03_trench_A_grenade"), the script interface's GScr_GetEntArray ("pos_objective_6"), the script interface's GScr_PlaySound ("bunker_wall_exp"), the script interface's GScr_PlaySound ("exp_barbwire"), the script interface's ScrEnt_GetOrigin, the script interface's Scr_RadiusDamage, the script interface's ScrEnt_GetOrigin (2 times), the script interface's Scr_DistanceSquared, Mission_StartThread13D650, Scr_WaitFrames, DynArray_Resize, BroScr_DeathPhysicsLaunchNoForce, Scr_WaitFrames, DynArray_Resize, the script interface's ScrEnt_GetHealth, DynArray_Resize, the script interface's GScr_DoDamage, BroLvl_gela_DelayedTriggerOff_Wait_5C30F0 ("trig_evnt03_kcheck320"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Resize, the script interface's GScr_Delete, BroLvl_gela_Event3PillboxAExit, Scr_Free (2 times); sets to 1 the bytes +0x68, +0x64, +0x64, +0x64, +0x64, +0x64 of an object it holds (the level object for a notify); threads of BroLvl_gela_Event3ShrimpBeach; in an SEH frame, its script strings released
void BroLvl_gela_Event3PillboxA(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    Push(c, 0xFFFFFFFFu);  // 005E9610 push 0xFFFFFFFF
    Push(c, 0x351C47u);  // 005E9612 push 0x351C47
    c.eax = R32(c.fs_base);  // 005E9617 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005E961D push eax
    W32(c.fs_base, c.esp);  // 005E961E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x4Cu;  // 005E9625 sub esp, 0x4C
    Push(c, c.ebx);  // 005E9628 push ebx
    Push(c, c.ebp);  // 005E9629 push ebp
    c.ebp = 0u;  // 005E962A xor ebp, ebp
    Push(c, c.esi);  // 005E962C push esi
    Push(c, c.edi);  // 005E962D push edi
    W32(c.esp + 0x20u, c.ebp);  // 005E962E mov [esp+0x20], ebp
    W32(c.esp + 0x24u, c.ebp);  // 005E9632 mov [esp+0x24], ebp
    W32(c.esp + 0x28u, c.ebp);  // 005E9636 mov [esp+0x28], ebp
    c.ebx = 0u;  // 005E963A xor ebx, ebx
    W32(c.esp + 0x64u, c.ebp);  // 005E963C mov [esp+0x64], ebp
    W32(c.esp + 0x14u, c.ebp);  // 005E9640 mov [esp+0x14], ebp
    W32(c.esp + 0x18u, c.ebp);  // 005E9644 mov [esp+0x18], ebp
    W32(c.esp + 0x1Cu, c.ebx);  // 005E9648 mov [esp+0x1C], ebx
    Push(c, 0x80CD18u);  // 005E964C push 0x80CD18
    c.ecx = c.esp + 0x14u;  // 005E9651 lea ecx, [esp+0x14]
    W8(c.esp + 0x68u, uint8_t(0x1u));  // 005E9655 mov byte ptr [esp+0x68], 0x01
    CallAt(c, 0x0011EB50, 0x005E965F);  // 005E965A call 0x0011EB50
    Push(c, c.ebp);  // 005E965F push ebp
    c.ecx = c.esp + 0x24u;  // 005E9660 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 005E9664 push ecx
    c.eax = 0xD786B4Cu;  // 005E9665 mov eax, 0xD786B4C
    Push(c, c.eax);  // 005E966A push eax
    c.edx = c.esp + 0x1Cu;  // 005E966B lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005E966F push edx
    W8(c.esp + 0x74u, uint8_t(0x2u));  // 005E9670 mov byte ptr [esp+0x74], 0x02
    CallAt(c, 0x0011F5D0, 0x005E967A);  // 005E9675 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005E967A add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005E967D lea ecx, [esp+0x10]
    W8(c.esp + 0x64u, uint8_t(0x1u));  // 005E9681 mov byte ptr [esp+0x64], 0x01
    CallAt(c, 0x0011D640, 0x005E968B);  // 005E9686 call 0x0011D640
    c.ecx = R32(c.esp + 0x28u);  // 005E968B mov ecx, [esp+0x28]
    c.eax = 0u;  // 005E968F xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 005E9693 setnle al
    if (c.eax == c.ebp) goto loc_005E9718;  // 005E9698 jz 0x005E9718
    c.edi = 0u;  // 005E969A xor edi, edi
    c.esi = 0x1u;  // 005E969C mov esi, 0x01
loc_005E96A1:
    c.eax = c.esi - 0x1u;  // 005E96A1 lea eax, [esi-0x01]
    if (c.eax < c.ecx) {  // 005E96A6 jnb 0x005E96B0
        c.eax = R32(c.esp + 0x20u);  // 005E96A8 mov eax, [esp+0x20]
        c.eax = c.eax + c.edi;  // 005E96AC add eax, edi
        goto loc_005E96C5;  // 005E96AE jmp 0x005E96C5
    }
    c.ecx = c.esi + 0x3u;  // 005E96B0 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 005E96B3 push ecx
    Push(c, c.esi);  // 005E96B4 push esi
    c.ecx = c.esp + 0x28u;  // 005E96B5 lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x005E96BE);  // 005E96B9 call 0x00015A90
    c.edx = R32(c.esp + 0x20u);  // 005E96BE mov edx, [esp+0x20]
    c.eax = c.edi + c.edx * 1;  // 005E96C2 lea eax, [edi+edx*1]
loc_005E96C5:
    c.eax = R32(c.eax);  // 005E96C5 mov eax, [eax]
    Push(c, c.ebp);  // 005E96C7 push ebp
    Push(c, c.eax);  // 005E96C8 push eax
    CallAt(c, R32(0x922520u), 0x005E96CF);  // 005E96C9 call [0x00922520]
    c.ebp = c.eax;  // 005E96CF mov ebp, eax
    c.eax = c.esi - 0x1u;  // 005E96D1 lea eax, [esi-0x01]
    c.esp = c.esp + 0x8u;  // 005E96D4 add esp, 0x08
    if (c.eax < c.ebx) {  // 005E96D9 jnb 0x005E96E3
        c.eax = R32(c.esp + 0x14u);  // 005E96DB mov eax, [esp+0x14]
        c.eax = c.eax + c.edi;  // 005E96DF add eax, edi
        goto loc_005E96FC;  // 005E96E1 jmp 0x005E96FC
    }
    c.ecx = c.esi + 0x3u;  // 005E96E3 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 005E96E6 push ecx
    Push(c, c.esi);  // 005E96E7 push esi
    c.ecx = c.esp + 0x1Cu;  // 005E96E8 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x005E96F1);  // 005E96EC call 0x00015A90
    c.edx = R32(c.esp + 0x14u);  // 005E96F1 mov edx, [esp+0x14]
    c.ebx = R32(c.esp + 0x1Cu);  // 005E96F5 mov ebx, [esp+0x1C]
    c.eax = c.edi + c.edx * 1;  // 005E96F9 lea eax, [edi+edx*1]
loc_005E96FC:
    W32(c.eax, c.ebp);  // 005E96FC mov [eax], ebp
    c.ecx = R32(c.esp + 0x28u);  // 005E96FE mov ecx, [esp+0x28]
    c.esi = c.esi + 1u;  // 005E9702 inc esi
    c.edx = 0u;  // 005E9703 xor edx, edx
    c.eax = c.esi - 0x1u;  // 005E9705 lea eax, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 005E9708 add edi, 0x04
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 005E970D setl dl
    c.ebp = 0u;  // 005E9710 xor ebp, ebp
    c.eax = c.edx;  // 005E9712 mov eax, edx
    if (c.eax != 0) goto loc_005E96A1;  // 005E9716 jnz 0x005E96A1
loc_005E9718:
    c.eax = R32(0x921EBCu);  // 005E9718 mov eax, [0x00921EBC]
    if (c.eax != c.ebp) {  // 005E971F jz 0x005E9726
        c.esi = c.eax + 0x4u;  // 005E9721 lea esi, [eax+0x04]
        goto loc_005E9728;  // 005E9724 jmp 0x005E9728
    }
    c.esi = 0u;  // 005E9726 xor esi, esi
loc_005E9728:
    c.xmm[0] = X86Xmm{};  // 005E9728 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EFCCu));  // 005E972B movss xmm1, dword ptr [0x0083EFCC]
    c.esp = c.esp - 0xCu;  // 005E9733 sub esp, 0x0C
    c.eax = c.esp;  // 005E9736 mov eax, esp
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 005E9738 movss [esp+0x38], xmm0
    c.ecx = R32(c.esp + 0x38u);  // 005E973E mov ecx, [esp+0x38]
    W32(c.eax, c.ecx);  // 005E9742 mov [eax], ecx
    W32(c.esp + 0x3Cu, c.xmm[1].u[0]);  // 005E9744 movss [esp+0x3C], xmm1
    c.edx = R32(c.esp + 0x3Cu);  // 005E974A mov edx, [esp+0x3C]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 005E974E movss [esp+0x40], xmm0
    c.ecx = R32(c.esp + 0x40u);  // 005E9754 mov ecx, [esp+0x40]
    Push(c, c.ecx);  // 005E9758 push ecx
    W32(c.eax + 0x4u, c.edx);  // 005E9759 mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.ecx);  // 005E975C mov [eax+0x08], ecx
    c.ecx = c.esp;  // 005E975F mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 005E9761 mov [esp+0x20], esp
    Push(c, 0x80CD08u);  // 005E9765 push 0x80CD08
    CallAt(c, 0x0011EB50, 0x005E976F);  // 005E976A call 0x0011EB50
    c.edx = R32(c.esi);  // 005E976F mov edx, [esi]
    Push(c, c.ecx);  // 005E9771 push ecx
    c.eax = c.esp;  // 005E9772 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 005E9774 mov [esp+0x24], esp
    W32(c.eax, c.edx);  // 005E9778 mov [eax], edx
    CallAt(c, 0x005BDD90, 0x005E977F);  // 005E977A call 0x005BDD90
    c.eax = R32(0x921EBCu);  // 005E977F mov eax, [0x00921EBC]
    c.esp = c.esp + 0x14u;  // 005E9784 add esp, 0x14
    if (c.eax != c.ebp) {  // 005E9789 jz 0x005E9790
        c.eax = c.eax + 0x4u;  // 005E978B add eax, 0x04
        goto loc_005E9792;  // 005E978E jmp 0x005E9792
    }
    c.eax = 0u;  // 005E9790 xor eax, eax
loc_005E9792:
    c.esi = R32(c.eax);  // 005E9792 mov esi, [eax]
    Push(c, 0xCu);  // 005E9794 push 0x0C
    CallAt(c, R32(0x922928u), 0x005E979C);  // 005E9796 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005E979C add esp, 0x04
    if (c.eax != c.ebp) {  // 005E97A1 jz 0x005E97B5
        W32(c.eax, 0x7F5BA0u);  // 005E97A3 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5E80C0u);  // 005E97A9 mov dword ptr [eax+0x04], 0x5E80C0
        W32(c.eax + 0x8u, c.esi);  // 005E97B0 mov [eax+0x08], esi
        goto loc_005E97B7;  // 005E97B3 jmp 0x005E97B7
    }
    c.eax = 0u;  // 005E97B5 xor eax, eax
loc_005E97B7:
    Push(c, c.ebp);  // 005E97B7 push ebp
    Push(c, c.eax);  // 005E97B8 push eax
    Push(c, c.esi);  // 005E97B9 push esi
    Push(c, c.ebp);  // 005E97BA push ebp
    Push(c, c.ebp);  // 005E97BB push ebp
    Push(c, c.ebp);  // 005E97BC push ebp
    CallAt(c, R32(0x92216Cu), 0x005E97C3);  // 005E97BD call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005E97C3 add esp, 0x18
    Push(c, 0x808EA8u);  // 005E97C6 push 0x808EA8
    Push(c, c.ecx);  // 005E97CB push ecx
    c.ecx = R32(0x921EBCu);  // 005E97CC mov ecx, [0x00921EBC]
    c.edx = R32(c.ecx + 0x848u);  // 005E97D2 mov edx, [ecx+0x848]
    c.eax = c.esp;  // 005E97D8 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005E97DA mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 005E97DE mov [eax], edx
    CallAt(c, 0x0011E750, 0x005E97E5);  // 005E97E0 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 005E97E5 add esp, 0x08
    Push(c, 0x80BBFCu);  // 005E97E8 push 0x80BBFC
    c.ecx = c.esp + 0x14u;  // 005E97ED lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005E97F6);  // 005E97F1 call 0x0011EB50
    Push(c, c.ebp);  // 005E97F6 push ebp
    Push(c, c.ebp);  // 005E97F7 push ebp
    Push(c, c.ebp);  // 005E97F8 push ebp
    c.eax = c.esp + 0x1Cu;  // 005E97F9 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005E97FD push 0xD786B4C
    Push(c, c.eax);  // 005E9802 push eax
    W8(c.esp + 0x78u, uint8_t(0x3u));  // 005E9803 mov byte ptr [esp+0x78], 0x03
    CallAt(c, R32(0x9221C4u), 0x005E980E);  // 005E9808 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005E980E add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005E9811 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 005E9815 mov edi, eax
    W8(c.esp + 0x64u, uint8_t(0x1u));  // 005E9817 mov byte ptr [esp+0x64], 0x01
    CallAt(c, 0x0011D640, 0x005E9821);  // 005E981C call 0x0011D640
    Push(c, 0x80CCF8u);  // 005E9821 push 0x80CCF8
    c.ecx = c.esp + 0x14u;  // 005E9826 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005E982F);  // 005E982A call 0x0011EB50
    Push(c, c.ebp);  // 005E982F push ebp
    Push(c, c.ebp);  // 005E9830 push ebp
    Push(c, c.ebp);  // 005E9831 push ebp
    c.ecx = c.esp + 0x1Cu;  // 005E9832 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005E9836 push 0xD786B4C
    Push(c, c.ecx);  // 005E983B push ecx
    W8(c.esp + 0x78u, uint8_t(0x4u));  // 005E983C mov byte ptr [esp+0x78], 0x04
    CallAt(c, R32(0x9221C4u), 0x005E9847);  // 005E9841 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005E9847 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005E984A lea ecx, [esp+0x10]
    c.esi = c.eax;  // 005E984E mov esi, eax
    W8(c.esp + 0x64u, uint8_t(0x1u));  // 005E9850 mov byte ptr [esp+0x64], 0x01
    CallAt(c, 0x0011D640, 0x005E985A);  // 005E9855 call 0x0011D640
    Push(c, 0x80ABECu);  // 005E985A push 0x80ABEC
    c.ecx = c.esp + 0x14u;  // 005E985F lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005E9868);  // 005E9863 call 0x0011EB50
    Push(c, c.ebp);  // 005E9868 push ebp
    Push(c, c.ebp);  // 005E9869 push ebp
    Push(c, c.ebp);  // 005E986A push ebp
    c.edx = c.esp + 0x1Cu;  // 005E986B lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005E986F push edx
    Push(c, c.edi);  // 005E9870 push edi
    W8(c.esp + 0x78u, uint8_t(0x5u));  // 005E9871 mov byte ptr [esp+0x78], 0x05
    CallAt(c, R32(0x9221DCu), 0x005E987C);  // 005E9876 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005E987C add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005E987F lea ecx, [esp+0x10]
    W8(c.esp + 0x64u, uint8_t(0x1u));  // 005E9883 mov byte ptr [esp+0x64], 0x01
    CallAt(c, 0x0011D640, 0x005E988D);  // 005E9888 call 0x0011D640
    Push(c, 0x80B964u);  // 005E988D push 0x80B964
    c.ecx = c.esp + 0x14u;  // 005E9892 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005E989B);  // 005E9896 call 0x0011EB50
    Push(c, c.ebp);  // 005E989B push ebp
    Push(c, c.ebp);  // 005E989C push ebp
    Push(c, c.ebp);  // 005E989D push ebp
    c.eax = c.esp + 0x1Cu;  // 005E989E lea eax, [esp+0x1C]
    Push(c, c.eax);  // 005E98A2 push eax
    Push(c, c.esi);  // 005E98A3 push esi
    W8(c.esp + 0x78u, uint8_t(0x6u));  // 005E98A4 mov byte ptr [esp+0x78], 0x06
    CallAt(c, R32(0x9221DCu), 0x005E98AF);  // 005E98A9 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005E98AF add esp, 0x14
    W8(c.esp + 0x64u, uint8_t(0x1u));  // 005E98B2 mov byte ptr [esp+0x64], 0x01
    c.ecx = c.esp + 0x10u;  // 005E98B7 lea ecx, [esp+0x10]
    CallAt(c, 0x0011D640, 0x005E98C0);  // 005E98BB call 0x0011D640
    c.ecx = c.esp + 0x38u;  // 005E98C0 lea ecx, [esp+0x38]
    Push(c, c.esi);  // 005E98C4 push esi
    Push(c, c.ecx);  // 005E98C5 push ecx
    CallAt(c, R32(0x922B20u), 0x005E98CC);  // 005E98C6 call [0x00922B20]
    c.edx = R32(c.eax);  // 005E98CC mov edx, [eax]
    W32(c.esp + 0x34u, c.edx);  // 005E98CE mov [esp+0x34], edx
    c.ecx = R32(c.eax + 0x4u);  // 005E98D2 mov ecx, [eax+0x04]
    Push(c, 0x44160000u);  // 005E98D5 push 0x44160000
    Push(c, 0x447A0000u);  // 005E98DA push 0x447A0000
    W32(c.esp + 0x40u, c.ecx);  // 005E98DF mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x8u);  // 005E98E3 mov edx, [eax+0x08]
    Push(c, 0x42C80000u);  // 005E98E6 push 0x42C80000
    c.eax = c.esp + 0x40u;  // 005E98EB lea eax, [esp+0x40]
    Push(c, c.eax);  // 005E98EF push eax
    Push(c, c.esi);  // 005E98F0 push esi
    W32(c.esp + 0x50u, c.edx);  // 005E98F1 mov [esp+0x50], edx
    CallAt(c, R32(0x92242Cu), 0x005E98FB);  // 005E98F5 call [0x0092242C]
    c.ecx = c.esp + 0x60u;  // 005E98FB lea ecx, [esp+0x60]
    Push(c, c.esi);  // 005E98FF push esi
    Push(c, c.ecx);  // 005E9900 push ecx
    CallAt(c, R32(0x922B20u), 0x005E9907);  // 005E9901 call [0x00922B20]
    c.edx = R32(c.eax);  // 005E9907 mov edx, [eax]
    W32(c.esp + 0x50u, c.edx);  // 005E9909 mov [esp+0x50], edx
    c.ecx = R32(c.eax + 0x4u);  // 005E990D mov ecx, [eax+0x04]
    W32(c.esp + 0x54u, c.ecx);  // 005E9910 mov [esp+0x54], ecx
    c.edx = R32(c.eax + 0x8u);  // 005E9914 mov edx, [eax+0x08]
    c.eax = R32(0x921EBCu);  // 005E9917 mov eax, [0x00921EBC]
    W32(c.esp + 0x58u, c.edx);  // 005E991C mov [esp+0x58], edx
    c.ecx = R32(c.eax + 0x7F8u);  // 005E9920 mov ecx, [eax+0x7F8]
    Push(c, c.ecx);  // 005E9926 push ecx
    c.edx = c.esp + 0x78u;  // 005E9927 lea edx, [esp+0x78]
    Push(c, c.edx);  // 005E992B push edx
    CallAt(c, R32(0x922B20u), 0x005E9932);  // 005E992C call [0x00922B20]
    c.ecx = R32(c.eax);  // 005E9932 mov ecx, [eax]
    W32(c.esp + 0x64u, c.ecx);  // 005E9934 mov [esp+0x64], ecx
    c.edx = R32(c.eax + 0x4u);  // 005E9938 mov edx, [eax+0x04]
    W32(c.esp + 0x68u, c.edx);  // 005E993B mov [esp+0x68], edx
    c.eax = R32(c.eax + 0x8u);  // 005E993F mov eax, [eax+0x08]
    c.ecx = c.esp + 0x58u;  // 005E9942 lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 005E9946 push ecx
    c.edx = c.esp + 0x68u;  // 005E9947 lea edx, [esp+0x68]
    Push(c, c.edx);  // 005E994B push edx
    W32(c.esp + 0x74u, c.eax);  // 005E994C mov [esp+0x74], eax
    CallAt(c, R32(0x92226Cu), 0x005E9956);  // 005E9950 call [0x0092226C]
    x87_push(c, double(F(0x80CCF4u)));  // 005E9956 fld [0x0080CCF4]
    c.esp = c.esp + 0x34u;  // 005E995C add esp, 0x34
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 005E995F fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 005E9961 fstp st0
    if (da > db) {  // 005E9963 jbe 0x005E99D4
        Push(c, c.ecx);  // 005E9965 push ecx
        c.ecx = c.esp;  // 005E9966 mov ecx, esp
        W32(c.esp + 0x14u, c.esp);  // 005E9968 mov [esp+0x14], esp
        Push(c, 0x922E90u);  // 005E996C push 0x922E90
        CallAt(c, 0x0011D5E0, 0x005E9976);  // 005E9971 call 0x0011D5E0
        Push(c, c.ecx);  // 005E9976 push ecx
        c.eax = c.esp;  // 005E9977 mov eax, esp
        W32(c.eax, 0x1u);  // 005E9979 mov dword ptr [eax], 0x01
        W32(c.esp + 0x18u, c.esp);  // 005E997F mov [esp+0x18], esp
        Push(c, c.ecx);  // 005E9983 push ecx
        c.eax = c.esp;  // 005E9984 mov eax, esp
        W32(c.eax, 0x1u);  // 005E9986 mov dword ptr [eax], 0x01
        W32(c.esp + 0x1Cu, c.esp);  // 005E998C mov [esp+0x1C], esp
        Push(c, c.ecx);  // 005E9990 push ecx
        c.eax = c.esp;  // 005E9991 mov eax, esp
        W32(c.eax, 0x2u);  // 005E9993 mov dword ptr [eax], 0x02
        W32(c.esp + 0x20u, c.esp);  // 005E9999 mov [esp+0x20], esp
        Push(c, c.ecx);  // 005E999D push ecx
        c.eax = c.esp;  // 005E999E mov eax, esp
        W32(c.eax, 0x1u);  // 005E99A0 mov dword ptr [eax], 0x01
        W32(c.esp + 0x24u, c.esp);  // 005E99A6 mov [esp+0x24], esp
        Push(c, c.ecx);  // 005E99AA push ecx
        c.eax = c.esp;  // 005E99AB mov eax, esp
        W32(c.eax, 0x3u);  // 005E99AD mov dword ptr [eax], 0x03
        W32(c.esp + 0x28u, c.esp);  // 005E99B3 mov [esp+0x28], esp
        Push(c, c.ecx);  // 005E99B7 push ecx
        c.ecx = R32(0x921EBCu);  // 005E99B8 mov ecx, [0x00921EBC]
        c.edx = R32(c.ecx + 0x7F8u);  // 005E99BE mov edx, [ecx+0x7F8]
        c.eax = c.esp;  // 005E99C4 mov eax, esp
        W32(c.esp + 0x2Cu, c.esp);  // 005E99C6 mov [esp+0x2C], esp
        W32(c.eax, c.edx);  // 005E99CA mov [eax], edx
        CallAt(c, 0x00145000, 0x005E99D1);  // 005E99CC call 0x00145000
        c.esp = c.esp + 0x1Cu;  // 005E99D1 add esp, 0x1C
    }
    Push(c, c.ebp);  // 005E99D4 push ebp
    CallAt(c, 0x0011E540, 0x005E99DA);  // 005E99D5 call 0x0011E540
    c.eax = 0u;  // 005E99DA xor eax, eax
    c.esp = c.esp + 0x4u;  // 005E99DC add esp, 0x04
    c.esi = 0u;  // 005E99DF xor esi, esi
    SetLow8(c.eax, (int32_t(c.ebx) > int32_t(c.ebp)) ? 1u : 0u);  // 005E99E3 setnle al
    if (c.eax == c.ebp) goto loc_005E9A5E;  // 005E99E8 jz 0x005E9A5E
    LoadSS(c, 0, R32(0x83ED04u));  // 005E99EA movss xmm0, dword ptr [0x0083ED04]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 005E99F2 movss [esp+0x10], xmm0
    c.edi = R32(c.esp + 0x10u);  // 005E99F8 mov edi, [esp+0x10]
    c.esp = c.esp;  // 005E99FC lea esp, [esp]
loc_005E9A00:
    ua = c.esi; ub = c.ebx;
    Push(c, c.edi);  // 005E9A02 push edi
    Push(c, c.ecx);  // 005E9A03 push ecx
    c.ecx = R32(0x921EBCu);  // 005E9A04 mov ecx, [0x00921EBC]
    c.edx = R32(c.ecx + 0x7F8u);  // 005E9A0A mov edx, [ecx+0x7F8]
    c.eax = c.esp;  // 005E9A10 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005E9A12 mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 005E9A16 mov [eax], edx
    if (ua < ub) {  // 005E9A18 jnb 0x005E9A23
        c.eax = R32(c.esp + 0x1Cu);  // 005E9A1A mov eax, [esp+0x1C]
        c.eax = c.eax + c.esi * 4;  // 005E9A1E lea eax, [eax+esi*4]
        goto loc_005E9A3F;  // 005E9A21 jmp 0x005E9A3F
    }
    c.eax = c.esi + 0x1u;  // 005E9A23 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 005E9A26 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 005E9A29 push ecx
    Push(c, c.eax);  // 005E9A2A push eax
    c.ecx = c.esp + 0x24u;  // 005E9A2B lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x005E9A34);  // 005E9A2F call 0x00015A90
    c.edx = R32(c.esp + 0x1Cu);  // 005E9A34 mov edx, [esp+0x1C]
    c.ebx = R32(c.esp + 0x24u);  // 005E9A38 mov ebx, [esp+0x24]
    c.eax = c.edx + c.esi * 4;  // 005E9A3C lea eax, [edx+esi*4]
loc_005E9A3F:
    c.eax = R32(c.eax);  // 005E9A3F mov eax, [eax]
    Push(c, c.ecx);  // 005E9A41 push ecx
    c.ecx = c.esp;  // 005E9A42 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005E9A44 mov [esp+0x1C], esp
    W32(c.ecx, c.eax);  // 005E9A48 mov [ecx], eax
    CallAt(c, 0x001285E0, 0x005E9A4F);  // 005E9A4A call 0x001285E0
    c.esp = c.esp + 0xCu;  // 005E9A4F add esp, 0x0C
    c.esi = c.esi + 1u;  // 005E9A52 inc esi
    c.eax = 0u;  // 005E9A53 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ebx)) ? 1u : 0u);  // 005E9A57 setl al
    if (c.eax != c.ebp) goto loc_005E9A00;  // 005E9A5C jnz 0x005E9A00
loc_005E9A5E:
    Push(c, c.ebp);  // 005E9A5E push ebp
    CallAt(c, 0x0011E540, 0x005E9A64);  // 005E9A5F call 0x0011E540
    c.eax = 0u;  // 005E9A64 xor eax, eax
    c.esp = c.esp + 0x4u;  // 005E9A66 add esp, 0x04
    SetLow8(c.eax, (int32_t(c.ebx) > int32_t(c.ebp)) ? 1u : 0u);  // 005E9A6B setnle al
    if (c.eax == c.ebp) goto loc_005E9B29;  // 005E9A70 jz 0x005E9B29
    c.edi = 0u;  // 005E9A76 xor edi, edi
    c.esi = 0x1u;  // 005E9A78 mov esi, 0x01
    c.ecx = c.ecx;  // 005E9A7D lea ecx, [ecx]
loc_005E9A80:
    c.xmm[0] = X86Xmm{};  // 005E9A80 xorps xmm0, xmm0
    c.eax = c.esi - 0x1u;  // 005E9A83 lea eax, [esi-0x01]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 005E9A88 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 005E9A8E movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 005E9A94 movss [esp+0x40], xmm0
    if (ua < ub) {  // 005E9A9A jnb 0x005E9AA5
        c.ecx = R32(c.esp + 0x14u);  // 005E9A9C mov ecx, [esp+0x14]
        c.ebp = c.edi + c.ecx * 1;  // 005E9AA0 lea ebp, [edi+ecx*1]
        goto loc_005E9ABE;  // 005E9AA3 jmp 0x005E9ABE
    }
    c.edx = c.esi + 0x3u;  // 005E9AA5 lea edx, [esi+0x03]
    Push(c, c.edx);  // 005E9AA8 push edx
    Push(c, c.esi);  // 005E9AA9 push esi
    c.ecx = c.esp + 0x1Cu;  // 005E9AAA lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x005E9AB3);  // 005E9AAE call 0x00015A90
    c.eax = R32(c.esp + 0x14u);  // 005E9AB3 mov eax, [esp+0x14]
    c.ebx = R32(c.esp + 0x1Cu);  // 005E9AB7 mov ebx, [esp+0x1C]
    c.ebp = c.edi + c.eax * 1;  // 005E9ABB lea ebp, [edi+eax*1]
loc_005E9ABE:
    c.ecx = R32(c.ebp);  // 005E9ABE mov ecx, [ebp]
    Push(c, c.ecx);  // 005E9AC1 push ecx
    CallAt(c, R32(0x922B90u), 0x005E9AC8);  // 005E9AC2 call [0x00922B90]
    c.eax = c.eax + 0x64u;  // 005E9AC8 add eax, 0x64
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 005E9ACB cvtsi2ss xmm0, eax
    c.eax = c.esi - 0x1u;  // 005E9ACF lea eax, [esi-0x01]
    c.esp = c.esp + 0x4u;  // 005E9AD2 add esp, 0x04
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 005E9AD7 movss [esp+0x10], xmm0
    if (ua >= ub) {  // 005E9ADD jb 0x005E9AF8
        c.edx = c.esi + 0x3u;  // 005E9ADF lea edx, [esi+0x03]
        Push(c, c.edx);  // 005E9AE2 push edx
        Push(c, c.esi);  // 005E9AE3 push esi
        c.ecx = c.esp + 0x1Cu;  // 005E9AE4 lea ecx, [esp+0x1C]
        CallAt(c, 0x00015A90, 0x005E9AED);  // 005E9AE8 call 0x00015A90
        c.eax = R32(c.esp + 0x14u);  // 005E9AED mov eax, [esp+0x14]
        c.ebx = R32(c.esp + 0x1Cu);  // 005E9AF1 mov ebx, [esp+0x1C]
        c.ebp = c.edi + c.eax * 1;  // 005E9AF5 lea ebp, [edi+eax*1]
    }
    c.edx = R32(c.esp + 0x10u);  // 005E9AF8 mov edx, [esp+0x10]
    c.eax = R32(c.ebp);  // 005E9AFC mov eax, [ebp]
    c.ecx = c.esp + 0x38u;  // 005E9AFF lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 005E9B03 push ecx
    Push(c, c.edx);  // 005E9B04 push edx
    Push(c, c.eax);  // 005E9B05 push eax
    CallAt(c, R32(0x922558u), 0x005E9B0C);  // 005E9B06 call [0x00922558]
    c.esp = c.esp + 0xCu;  // 005E9B0C add esp, 0x0C
    c.esi = c.esi + 1u;  // 005E9B0F inc esi
    c.ecx = 0u;  // 005E9B10 xor ecx, ecx
    c.eax = c.esi - 0x1u;  // 005E9B12 lea eax, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 005E9B15 add edi, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(c.ebx)) ? 1u : 0u);  // 005E9B1A setl cl
    c.eax = c.ecx;  // 005E9B1D mov eax, ecx
    if (c.eax != 0) goto loc_005E9A80;  // 005E9B21 jnz 0x005E9A80
    c.ebp = 0u;  // 005E9B27 xor ebp, ebp
loc_005E9B29:
    Push(c, c.ecx);  // 005E9B29 push ecx
    c.ecx = c.esp;  // 005E9B2A mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005E9B2C mov [esp+0x14], esp
    Push(c, 0x80CCDCu);  // 005E9B30 push 0x80CCDC
    CallAt(c, 0x0011EB50, 0x005E9B3A);  // 005E9B35 call 0x0011EB50
    CallAt(c, 0x005C30F0, 0x005E9B3F);  // 005E9B3A call 0x005C30F0
    c.eax = R32(0x921EBCu);  // 005E9B3F mov eax, [0x00921EBC]
    c.esp = c.esp + 0x4u;  // 005E9B44 add esp, 0x04
    if (c.eax != c.ebp) {  // 005E9B49 jz 0x005E9B50
        c.eax = c.eax + 0x4u;  // 005E9B4B add eax, 0x04
        goto loc_005E9B52;  // 005E9B4E jmp 0x005E9B52
    }
    c.eax = 0u;  // 005E9B50 xor eax, eax
loc_005E9B52:
    c.esi = R32(c.eax);  // 005E9B52 mov esi, [eax]
    Push(c, 0xCu);  // 005E9B54 push 0x0C
    CallAt(c, R32(0x922928u), 0x005E9B5C);  // 005E9B56 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005E9B5C add esp, 0x04
    if (c.eax != c.ebp) {  // 005E9B61 jz 0x005E9B75
        W32(c.eax, 0x7F5BA0u);  // 005E9B63 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5BF5B0u);  // 005E9B69 mov dword ptr [eax+0x04], 0x5BF5B0
        W32(c.eax + 0x8u, c.esi);  // 005E9B70 mov [eax+0x08], esi
        goto loc_005E9B77;  // 005E9B73 jmp 0x005E9B77
    }
    c.eax = 0u;  // 005E9B75 xor eax, eax
loc_005E9B77:
    Push(c, c.ebp);  // 005E9B77 push ebp
    Push(c, c.eax);  // 005E9B78 push eax
    Push(c, c.esi);  // 005E9B79 push esi
    Push(c, c.ebp);  // 005E9B7A push ebp
    Push(c, c.ebp);  // 005E9B7B push ebp
    Push(c, c.ebp);  // 005E9B7C push ebp
    CallAt(c, R32(0x92216Cu), 0x005E9B83);  // 005E9B7D call [0x0092216C]
    c.eax = 0u;  // 005E9B83 xor eax, eax
    c.esp = c.esp + 0x18u;  // 005E9B85 add esp, 0x18
    c.esi = 0u;  // 005E9B88 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ebx) > int32_t(c.ebp)) ? 1u : 0u);  // 005E9B8C setnle al
    if (c.eax == c.ebp) goto loc_005E9BCB;  // 005E9B91 jz 0x005E9BCB
loc_005E9B93:
    if (c.esi >= c.ebx) {  // 005E9B95 jb 0x005E9BAC
        c.eax = c.esi + 0x1u;  // 005E9B97 lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 005E9B9A lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 005E9B9D push ecx
        Push(c, c.eax);  // 005E9B9E push eax
        c.ecx = c.esp + 0x1Cu;  // 005E9B9F lea ecx, [esp+0x1C]
        CallAt(c, 0x00015A90, 0x005E9BA8);  // 005E9BA3 call 0x00015A90
        c.ebx = R32(c.esp + 0x1Cu);  // 005E9BA8 mov ebx, [esp+0x1C]
    }
    c.edx = R32(c.esp + 0x14u);  // 005E9BAC mov edx, [esp+0x14]
    c.eax = c.edx + c.esi * 4;  // 005E9BB0 lea eax, [edx+esi*4]
    c.eax = R32(c.eax);  // 005E9BB3 mov eax, [eax]
    Push(c, c.eax);  // 005E9BB5 push eax
    CallAt(c, R32(0x922540u), 0x005E9BBC);  // 005E9BB6 call [0x00922540]
    c.esp = c.esp + 0x4u;  // 005E9BBC add esp, 0x04
    c.esi = c.esi + 1u;  // 005E9BBF inc esi
    c.eax = 0u;  // 005E9BC0 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ebx)) ? 1u : 0u);  // 005E9BC4 setl al
    if (c.eax != c.ebp) goto loc_005E9B93;  // 005E9BC9 jnz 0x005E9B93
loc_005E9BCB:
    CallAt(c, 0x005DF490, 0x005E9BD0);  // 005E9BCB call 0x005DF490
    c.eax = R32(c.esp + 0x14u);  // 005E9BD0 mov eax, [esp+0x14]
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x64u, uint8_t(0x0u));  // 005E9BD6 mov byte ptr [esp+0x64], 0x00
    if (ua != ub) {  // 005E9BDB jz 0x005E9BE6
        Push(c, c.eax);  // 005E9BDD push eax
        CallAt(c, 0x002F5E10, 0x005E9BE3);  // 005E9BDE call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005E9BE3 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x20u);  // 005E9BE6 mov eax, [esp+0x20]
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x64u, 0xFFFFFFFFu);  // 005E9BEC mov dword ptr [esp+0x64], 0xFFFFFFFF
    if (ua != ub) {  // 005E9BF4 jz 0x005E9BFF
        Push(c, c.eax);  // 005E9BF6 push eax
        CallAt(c, 0x002F5E10, 0x005E9BFC);  // 005E9BF7 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005E9BFC add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x5Cu);  // 005E9BFF mov ecx, [esp+0x5C]
    c.edi = Pop(c);  // 005E9C03 pop edi
    c.esi = Pop(c);  // 005E9C04 pop esi
    c.ebp = Pop(c);  // 005E9C05 pop ebp
    W32(c.fs_base, c.ecx);  // 005E9C06 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005E9C0D pop ebx
    c.esp = c.esp + 0x58u;  // 005E9C0E add esp, 0x58
    return Ret(c);  // 005E9C11 ret
}

// BroLvl_gela_DukwUnload (005F2970): calls ScrWait_NotifyName ("reached_end_node"), the script interface's Scr_QueueNotify (2 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Resize, the script interface's GScr_ClearEntFlag4000000, DynArray_Resize, the script interface's GScr_Unlink, Scr_Wait, the script interface's Ent_UseBy, the script interface's GScr_GetTagOrigin ("tag_detatch"), the script interface's Player_Teleport, the script interface's GScr_PlayerAllowPmFlag200000, the script interface's GScr_PlayerAllowPmFlag100000, the script interface's GScr_GetEntArray ("rutherford"), the script interface's GScr_ForceSpawn, DynArray_Resize, Scr_WaitFrames, the script interface's ScrActor_SetString_ec ("Pvt. Rutherford"), the script interface's GScr_SetGoalEntity, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_HashName ("reached_end_node"), the script interface's Scr_QueueNotify, Scr_WaitFrames, the script interface's GScr_GetEntArray ("dukw_gunner"), the script interface's GScr_Delete, the script interface's GScr_GetEntArray ("dukw_driver"), the script interface's GScr_Delete, Scr_WaitFrames, the script interface's Vehicle_MakeUnusable, the script interface's Ent_SetFlag100000, the script interface's GScr_PlayerGiveWeapon ("m1garand"), the script interface's GScr_PlayerGiveWeapon ("fraggrenade"), the script interface's GScr_PlayerGiveWeapon ("mg30cal"), the script interface's GScr_PlayerSwitchToWeapon ("mg30cal"), BroLvl_gela_SetFriendlyChain, DynArray_Resize, the script interface's GScr_SetGoalEntity, the script interface's GScr_SaveCheckpoint ("event02_beach_landing") (notify hashes 0xFFFFFFFF, 0x485DE552, 0x25C145F6, 0x3F800000); threads of BroScr_MagicBulletShieldDefault; in an SEH frame, its script strings released
void BroLvl_gela_DukwUnload(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005F2970 push 0xFFFFFFFF
    Push(c, 0x352317u);  // 005F2972 push 0x352317
    c.eax = R32(c.fs_base);  // 005F2977 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005F297D push eax
    W32(c.fs_base, c.esp);  // 005F297E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 005F2985 sub esp, 0x20
    Push(c, c.ebx);  // 005F2988 push ebx
    Push(c, c.esi);  // 005F2989 push esi
    c.esi = R32(c.esp + 0x38u);  // 005F298A mov esi, [esp+0x38]
    Push(c, c.edi);  // 005F298E push edi
    Push(c, 0x83ABFCu);  // 005F298F push 0x83ABFC
    Push(c, c.ecx);  // 005F2994 push ecx
    c.eax = c.esp;  // 005F2995 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005F2997 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 005F299B mov [eax], esi
    CallAt(c, 0x0011E750, 0x005F29A2);  // 005F299D call 0x0011E750
    Push(c, 0x485DE552u);  // 005F29A2 push 0x485DE552
    Push(c, c.esi);  // 005F29A7 push esi
    CallAt(c, R32(0x9221A4u), 0x005F29AE);  // 005F29A8 call [0x009221A4]
    Push(c, 0x25C145F6u);  // 005F29AE push 0x25C145F6
    Push(c, c.esi);  // 005F29B3 push esi
    CallAt(c, R32(0x9221A4u), 0x005F29BA);  // 005F29B4 call [0x009221A4]
    Push(c, 0xCu);  // 005F29BA push 0x0C
    CallAt(c, R32(0x922928u), 0x005F29C2);  // 005F29BC call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 005F29C2 add esp, 0x1C
    if (c.eax != 0) {  // 005F29C7 jz 0x005F29DB
        W32(c.eax, 0x7F5BA0u);  // 005F29C9 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5EE8B0u);  // 005F29CF mov dword ptr [eax+0x04], 0x5EE8B0
        W32(c.eax + 0x8u, c.esi);  // 005F29D6 mov [eax+0x08], esi
        goto loc_005F29DD;  // 005F29D9 jmp 0x005F29DD
    }
    c.eax = 0u;  // 005F29DB xor eax, eax
loc_005F29DD:
    Push(c, 0x0u);  // 005F29DD push 0x00
    Push(c, c.eax);  // 005F29DF push eax
    Push(c, c.esi);  // 005F29E0 push esi
    Push(c, 0x0u);  // 005F29E1 push 0x00
    Push(c, 0x0u);  // 005F29E3 push 0x00
    Push(c, 0x0u);  // 005F29E5 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005F29ED);  // 005F29E7 call [0x0092216C]
    Push(c, 0xCu);  // 005F29ED push 0x0C
    CallAt(c, R32(0x922928u), 0x005F29F5);  // 005F29EF call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 005F29F5 add esp, 0x1C
    if (c.eax != 0) {  // 005F29FA jz 0x005F2A0E
        W32(c.eax, 0x7F5BA0u);  // 005F29FC mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5EEA60u);  // 005F2A02 mov dword ptr [eax+0x04], 0x5EEA60
        W32(c.eax + 0x8u, c.esi);  // 005F2A09 mov [eax+0x08], esi
        goto loc_005F2A10;  // 005F2A0C jmp 0x005F2A10
    }
    c.eax = 0u;  // 005F2A0E xor eax, eax
loc_005F2A10:
    Push(c, 0x0u);  // 005F2A10 push 0x00
    Push(c, c.eax);  // 005F2A12 push eax
    Push(c, c.esi);  // 005F2A13 push esi
    Push(c, 0x0u);  // 005F2A14 push 0x00
    Push(c, 0x0u);  // 005F2A16 push 0x00
    Push(c, 0x0u);  // 005F2A18 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005F2A20);  // 005F2A1A call [0x0092216C]
    Push(c, 0xCu);  // 005F2A20 push 0x0C
    CallAt(c, R32(0x922928u), 0x005F2A28);  // 005F2A22 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 005F2A28 add esp, 0x1C
    if (c.eax != 0) {  // 005F2A2D jz 0x005F2A41
        W32(c.eax, 0x7F5BA0u);  // 005F2A2F mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5EEC10u);  // 005F2A35 mov dword ptr [eax+0x04], 0x5EEC10
        W32(c.eax + 0x8u, c.esi);  // 005F2A3C mov [eax+0x08], esi
        goto loc_005F2A43;  // 005F2A3F jmp 0x005F2A43
    }
    c.eax = 0u;  // 005F2A41 xor eax, eax
loc_005F2A43:
    Push(c, 0x0u);  // 005F2A43 push 0x00
    Push(c, c.eax);  // 005F2A45 push eax
    Push(c, c.esi);  // 005F2A46 push esi
    Push(c, 0x0u);  // 005F2A47 push 0x00
    Push(c, 0x0u);  // 005F2A49 push 0x00
    Push(c, 0x0u);  // 005F2A4B push 0x00
    CallAt(c, R32(0x92216Cu), 0x005F2A53);  // 005F2A4D call [0x0092216C]
    Push(c, 0xCu);  // 005F2A53 push 0x0C
    CallAt(c, R32(0x922928u), 0x005F2A5B);  // 005F2A55 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 005F2A5B add esp, 0x1C
    if (c.eax != 0) {  // 005F2A60 jz 0x005F2A74
        W32(c.eax, 0x7F5BA0u);  // 005F2A62 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5EEDC0u);  // 005F2A68 mov dword ptr [eax+0x04], 0x5EEDC0
        W32(c.eax + 0x8u, c.esi);  // 005F2A6F mov [eax+0x08], esi
        goto loc_005F2A76;  // 005F2A72 jmp 0x005F2A76
    }
    c.eax = 0u;  // 005F2A74 xor eax, eax
loc_005F2A76:
    Push(c, 0x0u);  // 005F2A76 push 0x00
    Push(c, c.eax);  // 005F2A78 push eax
    Push(c, c.esi);  // 005F2A79 push esi
    Push(c, 0x0u);  // 005F2A7A push 0x00
    Push(c, 0x0u);  // 005F2A7C push 0x00
    Push(c, 0x0u);  // 005F2A7E push 0x00
    CallAt(c, R32(0x92216Cu), 0x005F2A86);  // 005F2A80 call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005F2A86 mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x8B4u);  // 005F2A8B mov ecx, [eax+0x8B4]
    c.edx = 0u;  // 005F2A91 xor edx, edx
    c.esp = c.esp + 0x18u;  // 005F2A93 add esp, 0x18
    c.edi = 0u;  // 005F2A96 xor edi, edi
    SetLow8(c.edx, (int32_t(c.ecx) > 0) ? 1u : 0u);  // 005F2A9A setnle dl
    c.ecx = c.edx;  // 005F2A9D mov ecx, edx
    if (c.ecx == 0) goto loc_005F2AEE;  // 005F2AA1 jz 0x005F2AEE
loc_005F2AA3:
    c.ebx = c.eax + 0x8ACu;  // 005F2AA3 lea ebx, [eax+0x8AC]
    if (c.edi < R32(c.ebx + 0x8u)) {  // 005F2AAC jnb 0x005F2AB5
        c.eax = R32(c.ebx);  // 005F2AAE mov eax, [ebx]
        c.eax = c.eax + c.edi * 4;  // 005F2AB0 lea eax, [eax+edi*4]
        goto loc_005F2AC9;  // 005F2AB3 jmp 0x005F2AC9
    }
    c.eax = c.edi + 0x1u;  // 005F2AB5 lea eax, [edi+0x01]
    c.ecx = c.eax + 0x3u;  // 005F2AB8 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 005F2ABB push ecx
    Push(c, c.eax);  // 005F2ABC push eax
    c.ecx = c.ebx;  // 005F2ABD mov ecx, ebx
    CallAt(c, 0x00015A90, 0x005F2AC4);  // 005F2ABF call 0x00015A90
    c.edx = R32(c.ebx);  // 005F2AC4 mov edx, [ebx]
    c.eax = c.edx + c.edi * 4;  // 005F2AC6 lea eax, [edx+edi*4]
loc_005F2AC9:
    c.eax = R32(c.eax);  // 005F2AC9 mov eax, [eax]
    Push(c, c.eax);  // 005F2ACB push eax
    CallAt(c, R32(0x922A44u), 0x005F2AD2);  // 005F2ACC call [0x00922A44]
    c.eax = R32(0x921EBCu);  // 005F2AD2 mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x8B4u);  // 005F2AD7 mov ecx, [eax+0x8B4]
    c.esp = c.esp + 0x4u;  // 005F2ADD add esp, 0x04
    c.edx = 0u;  // 005F2AE0 xor edx, edx
    c.edi = c.edi + 1u;  // 005F2AE2 inc edi
    SetLow8(c.edx, (int32_t(c.edi) < int32_t(c.ecx)) ? 1u : 0u);  // 005F2AE5 setl dl
    c.ecx = c.edx;  // 005F2AE8 mov ecx, edx
    if (c.ecx != 0) goto loc_005F2AA3;  // 005F2AEC jnz 0x005F2AA3
loc_005F2AEE:
    c.ecx = R32(c.eax + 0x8B4u);  // 005F2AEE mov ecx, [eax+0x8B4]
    c.edx = 0u;  // 005F2AF4 xor edx, edx
    c.edi = 0u;  // 005F2AF6 xor edi, edi
    SetLow8(c.edx, (int32_t(c.ecx) > 0) ? 1u : 0u);  // 005F2AFA setnle dl
    c.ecx = c.edx;  // 005F2AFD mov ecx, edx
    if (c.ecx == 0) goto loc_005F2B4E;  // 005F2B01 jz 0x005F2B4E
loc_005F2B03:
    c.ebx = c.eax + 0x8ACu;  // 005F2B03 lea ebx, [eax+0x8AC]
    if (c.edi < R32(c.ebx + 0x8u)) {  // 005F2B0C jnb 0x005F2B15
        c.eax = R32(c.ebx);  // 005F2B0E mov eax, [ebx]
        c.eax = c.eax + c.edi * 4;  // 005F2B10 lea eax, [eax+edi*4]
        goto loc_005F2B29;  // 005F2B13 jmp 0x005F2B29
    }
    c.eax = c.edi + 0x1u;  // 005F2B15 lea eax, [edi+0x01]
    c.ecx = c.eax + 0x3u;  // 005F2B18 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 005F2B1B push ecx
    Push(c, c.eax);  // 005F2B1C push eax
    c.ecx = c.ebx;  // 005F2B1D mov ecx, ebx
    CallAt(c, 0x00015A90, 0x005F2B24);  // 005F2B1F call 0x00015A90
    c.edx = R32(c.ebx);  // 005F2B24 mov edx, [ebx]
    c.eax = c.edx + c.edi * 4;  // 005F2B26 lea eax, [edx+edi*4]
loc_005F2B29:
    c.eax = R32(c.eax);  // 005F2B29 mov eax, [eax]
    Push(c, c.eax);  // 005F2B2B push eax
    CallAt(c, R32(0x92250Cu), 0x005F2B32);  // 005F2B2C call [0x0092250C]
    c.eax = R32(0x921EBCu);  // 005F2B32 mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x8B4u);  // 005F2B37 mov ecx, [eax+0x8B4]
    c.esp = c.esp + 0x4u;  // 005F2B3D add esp, 0x04
    c.edx = 0u;  // 005F2B40 xor edx, edx
    c.edi = c.edi + 1u;  // 005F2B42 inc edi
    SetLow8(c.edx, (int32_t(c.edi) < int32_t(c.ecx)) ? 1u : 0u);  // 005F2B45 setl dl
    c.ecx = c.edx;  // 005F2B48 mov ecx, edx
    if (c.ecx != 0) goto loc_005F2B03;  // 005F2B4C jnz 0x005F2B03
loc_005F2B4E:
    Push(c, 0x3F800000u);  // 005F2B4E push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x005F2B58);  // 005F2B53 call 0x0011E4F0
    c.eax = R32(0x921EBCu);  // 005F2B58 mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x7F8u);  // 005F2B5D mov eax, [eax+0x7F8]
    Push(c, c.eax);  // 005F2B63 push eax
    Push(c, c.esi);  // 005F2B64 push esi
    CallAt(c, R32(0x92252Cu), 0x005F2B6B);  // 005F2B65 call [0x0092252C]
    c.esp = c.esp + 0xCu;  // 005F2B6B add esp, 0x0C
    Push(c, 0x80D0DCu);  // 005F2B6E push 0x80D0DC
    c.ecx = c.esp + 0x40u;  // 005F2B73 lea ecx, [esp+0x40]
    CallAt(c, 0x0011EB50, 0x005F2B7C);  // 005F2B77 call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 005F2B7C movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.eax);  // 005F2B84 push eax
    c.ecx = c.esp + 0x24u;  // 005F2B85 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 005F2B89 push ecx
    Push(c, c.esi);  // 005F2B8A push esi
    W32(c.esp + 0x40u, 0x0u);  // 005F2B8B mov dword ptr [esp+0x40], 0x00
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 005F2B93 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005F2B99 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 005F2B9F movss [esp+0x34], xmm0
    CallAt(c, R32(0x92261Cu), 0x005F2BAB);  // 005F2BA5 call [0x0092261C]
    c.ecx = R32(c.esp + 0x34u);  // 005F2BAB mov ecx, [esp+0x34]
    c.edx = R32(c.esp + 0x2Cu);  // 005F2BAF mov edx, [esp+0x2C]
    c.eax = R32(c.esp + 0x30u);  // 005F2BB3 mov eax, [esp+0x30]
    W32(c.esp + 0x28u, c.ecx);  // 005F2BB7 mov [esp+0x28], ecx
    c.edi = c.edi | 0xFFFFFFFFu;  // 005F2BBB or edi, 0xFFFFFFFF
    c.esp = c.esp + 0xCu;  // 005F2BBE add esp, 0x0C
    c.ecx = c.esp + 0x3Cu;  // 005F2BC1 lea ecx, [esp+0x3C]
    W32(c.esp + 0x14u, c.edx);  // 005F2BC5 mov [esp+0x14], edx
    W32(c.esp + 0x18u, c.eax);  // 005F2BC9 mov [esp+0x18], eax
    W32(c.esp + 0x34u, c.edi);  // 005F2BCD mov [esp+0x34], edi
    CallAt(c, 0x0011D640, 0x005F2BD6);  // 005F2BD1 call 0x0011D640
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 005F2BD6 movss xmm0, dword ptr [esp+0x14]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EB90u));  // 005F2BDC addss xmm0, [0x0083EB90]
    c.edx = R32(0x921EBCu);  // 005F2BE4 mov edx, [0x00921EBC]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 005F2BEA movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 005F2BF0 movss xmm0, dword ptr [esp+0x1C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EF04u));  // 005F2BF6 addss xmm0, [0x0083EF04]
    c.ecx = c.esp + 0x14u;  // 005F2BFE lea ecx, [esp+0x14]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 005F2C02 movss [esp+0x1C], xmm0
    c.eax = R32(c.edx + 0x7F8u);  // 005F2C08 mov eax, [edx+0x7F8]
    Push(c, c.ecx);  // 005F2C0E push ecx
    Push(c, c.eax);  // 005F2C0F push eax
    CallAt(c, R32(0x9227F4u), 0x005F2C16);  // 005F2C10 call [0x009227F4]
    c.edx = R32(0x921EBCu);  // 005F2C16 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x7F8u);  // 005F2C1C mov eax, [edx+0x7F8]
    Push(c, 0x1u);  // 005F2C22 push 0x01
    Push(c, c.eax);  // 005F2C24 push eax
    CallAt(c, R32(0x922828u), 0x005F2C2B);  // 005F2C25 call [0x00922828]
    c.eax = R32(0x921EBCu);  // 005F2C2B mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x7F8u);  // 005F2C30 mov eax, [eax+0x7F8]
    Push(c, 0x1u);  // 005F2C36 push 0x01
    Push(c, c.eax);  // 005F2C38 push eax
    CallAt(c, R32(0x922824u), 0x005F2C3F);  // 005F2C39 call [0x00922824]
    c.esp = c.esp + 0x18u;  // 005F2C3F add esp, 0x18
    Push(c, 0x80C354u);  // 005F2C42 push 0x80C354
    c.ecx = c.esp + 0x40u;  // 005F2C47 lea ecx, [esp+0x40]
    CallAt(c, 0x0011EB50, 0x005F2C50);  // 005F2C4B call 0x0011EB50
    Push(c, 0x0u);  // 005F2C50 push 0x00
    Push(c, 0x0u);  // 005F2C52 push 0x00
    Push(c, 0x0u);  // 005F2C54 push 0x00
    c.ecx = c.esp + 0x48u;  // 005F2C56 lea ecx, [esp+0x48]
    Push(c, 0xD786B4Cu);  // 005F2C5A push 0xD786B4C
    Push(c, c.ecx);  // 005F2C5F push ecx
    W32(c.esp + 0x48u, 0x1u);  // 005F2C60 mov dword ptr [esp+0x48], 0x01
    CallAt(c, R32(0x9221C4u), 0x005F2C6E);  // 005F2C68 call [0x009221C4]
    Push(c, 0x0u);  // 005F2C6E push 0x00
    Push(c, c.eax);  // 005F2C70 push eax
    CallAt(c, R32(0x922520u), 0x005F2C77);  // 005F2C71 call [0x00922520]
    c.edx = R32(0x921EBCu);  // 005F2C77 mov edx, [0x00921EBC]
    c.esp = c.esp + 0x1Cu;  // 005F2C7D add esp, 0x1C
    c.ecx = c.esp + 0x3Cu;  // 005F2C80 lea ecx, [esp+0x3C]
    W32(c.edx + 0x8A4u, c.eax);  // 005F2C84 mov [edx+0x8A4], eax
    W32(c.esp + 0x34u, c.edi);  // 005F2C8A mov [esp+0x34], edi
    CallAt(c, 0x0011D640, 0x005F2C93);  // 005F2C8E call 0x0011D640
    c.ebx = R32(0x921EBCu);  // 005F2C93 mov ebx, [0x00921EBC]
    c.eax = R32(c.ebx + 0x8B4u);  // 005F2C99 mov eax, [ebx+0x8B4]
    c.ebx = c.ebx + 0x8ACu;  // 005F2C9F add ebx, 0x8AC
    if (c.eax <= 0x4u) {  // 005F2CA8 jnbe 0x005F2CB5
        Push(c, 0x8u);  // 005F2CAA push 0x08
        Push(c, 0x5u);  // 005F2CAC push 0x05
        c.ecx = c.ebx;  // 005F2CAE mov ecx, ebx
        CallAt(c, 0x00015A90, 0x005F2CB5);  // 005F2CB0 call 0x00015A90
    }
    c.ebx = R32(c.ebx);  // 005F2CB5 mov ebx, [ebx]
    c.eax = R32(0x921EBCu);  // 005F2CB7 mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x8A4u);  // 005F2CBC mov ecx, [eax+0x8A4]
    c.ebx = c.ebx + 0x10u;  // 005F2CC2 add ebx, 0x10
    Push(c, 0x0u);  // 005F2CC5 push 0x00
    W32(c.ebx, c.ecx);  // 005F2CC7 mov [ebx], ecx
    CallAt(c, 0x0011E540, 0x005F2CCE);  // 005F2CC9 call 0x0011E540
    c.esp = c.esp + 0x4u;  // 005F2CCE add esp, 0x04
    Push(c, 0x80C344u);  // 005F2CD1 push 0x80C344
    c.ecx = c.esp + 0x40u;  // 005F2CD6 lea ecx, [esp+0x40]
    CallAt(c, 0x0011EB50, 0x005F2CDF);  // 005F2CDA call 0x0011EB50
    c.ebx = R32(0x921EBCu);  // 005F2CDF mov ebx, [0x00921EBC]
    Push(c, c.ecx);  // 005F2CE5 push ecx
    c.edx = c.esp + 0x40u;  // 005F2CE6 lea edx, [esp+0x40]
    c.ecx = c.esp;  // 005F2CEA mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005F2CEC mov [esp+0x14], esp
    Push(c, c.edx);  // 005F2CF0 push edx
    W32(c.esp + 0x3Cu, 0x2u);  // 005F2CF1 mov dword ptr [esp+0x3C], 0x02
    c.ebx = c.ebx + 0x8A4u;  // 005F2CF9 add ebx, 0x8A4
    CallAt(c, 0x0011D5E0, 0x005F2D04);  // 005F2CFF call 0x0011D5E0
    c.eax = R32(c.ebx);  // 005F2D04 mov eax, [ebx]
    Push(c, c.eax);  // 005F2D06 push eax
    CallAt(c, R32(0x922D2Cu), 0x005F2D0D);  // 005F2D07 call [0x00922D2C]
    c.esp = c.esp + 0x8u;  // 005F2D0D add esp, 0x08
    c.ecx = c.esp + 0x3Cu;  // 005F2D10 lea ecx, [esp+0x3C]
    W32(c.esp + 0x34u, c.edi);  // 005F2D14 mov [esp+0x34], edi
    CallAt(c, 0x0011D640, 0x005F2D1D);  // 005F2D18 call 0x0011D640
    c.eax = R32(0x921EBCu);  // 005F2D1D mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x7F8u);  // 005F2D22 mov ecx, [eax+0x7F8]
    c.eax = R32(c.eax + 0x8A4u);  // 005F2D28 mov eax, [eax+0x8A4]
    Push(c, c.ecx);  // 005F2D2E push ecx
    Push(c, c.eax);  // 005F2D2F push eax
    CallAt(c, R32(0x92268Cu), 0x005F2D36);  // 005F2D30 call [0x0092268C]
    c.ecx = R32(0x921EBCu);  // 005F2D36 mov ecx, [0x00921EBC]
    c.ebx = R32(c.ecx + 0x8A4u);  // 005F2D3C mov ebx, [ecx+0x8A4]
    Push(c, 0xCu);  // 005F2D42 push 0x0C
    CallAt(c, R32(0x922928u), 0x005F2D4A);  // 005F2D44 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 005F2D4A add esp, 0x0C
    if (c.eax != 0) {  // 005F2D4F jz 0x005F2D63
        W32(c.eax, 0x7F5BA0u);  // 005F2D51 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x1A95A0u);  // 005F2D57 mov dword ptr [eax+0x04], 0x1A95A0
        W32(c.eax + 0x8u, c.ebx);  // 005F2D5E mov [eax+0x08], ebx
        goto loc_005F2D65;  // 005F2D61 jmp 0x005F2D65
    }
    c.eax = 0u;  // 005F2D63 xor eax, eax
loc_005F2D65:
    Push(c, 0x0u);  // 005F2D65 push 0x00
    Push(c, c.eax);  // 005F2D67 push eax
    Push(c, c.ebx);  // 005F2D68 push ebx
    Push(c, 0x0u);  // 005F2D69 push 0x00
    Push(c, 0x0u);  // 005F2D6B push 0x00
    Push(c, 0x0u);  // 005F2D6D push 0x00
    CallAt(c, R32(0x92216Cu), 0x005F2D75);  // 005F2D6F call [0x0092216C]
    c.edx = c.esp + 0x54u;  // 005F2D75 lea edx, [esp+0x54]
    Push(c, 0x83ABFCu);  // 005F2D79 push 0x83ABFC
    Push(c, c.edx);  // 005F2D7E push edx
    CallAt(c, 0x0011D890, 0x005F2D84);  // 005F2D7F call 0x0011D890
    c.eax = R32(c.eax);  // 005F2D84 mov eax, [eax]
    Push(c, c.eax);  // 005F2D86 push eax
    Push(c, c.esi);  // 005F2D87 push esi
    CallAt(c, R32(0x9221A4u), 0x005F2D8E);  // 005F2D88 call [0x009221A4]
    Push(c, 0x0u);  // 005F2D8E push 0x00
    CallAt(c, 0x0011E540, 0x005F2D95);  // 005F2D90 call 0x0011E540
    c.esp = c.esp + 0x2Cu;  // 005F2D95 add esp, 0x2C
    Push(c, 0x80CFC0u);  // 005F2D98 push 0x80CFC0
    c.ecx = c.esp + 0x40u;  // 005F2D9D lea ecx, [esp+0x40]
    CallAt(c, 0x0011EB50, 0x005F2DA6);  // 005F2DA1 call 0x0011EB50
    Push(c, 0x0u);  // 005F2DA6 push 0x00
    Push(c, 0x0u);  // 005F2DA8 push 0x00
    Push(c, 0x0u);  // 005F2DAA push 0x00
    c.eax = c.esp + 0x48u;  // 005F2DAC lea eax, [esp+0x48]
    Push(c, 0xD786B4Cu);  // 005F2DB0 push 0xD786B4C
    Push(c, c.eax);  // 005F2DB5 push eax
    W32(c.esp + 0x48u, 0x3u);  // 005F2DB6 mov dword ptr [esp+0x48], 0x03
    CallAt(c, R32(0x9221C4u), 0x005F2DC4);  // 005F2DBE call [0x009221C4]
    Push(c, c.eax);  // 005F2DC4 push eax
    CallAt(c, R32(0x922540u), 0x005F2DCB);  // 005F2DC5 call [0x00922540]
    c.esp = c.esp + 0x18u;  // 005F2DCB add esp, 0x18
    c.ecx = c.esp + 0x3Cu;  // 005F2DCE lea ecx, [esp+0x3C]
    W32(c.esp + 0x34u, c.edi);  // 005F2DD2 mov [esp+0x34], edi
    CallAt(c, 0x0011D640, 0x005F2DDB);  // 005F2DD6 call 0x0011D640
    Push(c, 0x80CFB4u);  // 005F2DDB push 0x80CFB4
    c.ecx = c.esp + 0x40u;  // 005F2DE0 lea ecx, [esp+0x40]
    CallAt(c, 0x0011EB50, 0x005F2DE9);  // 005F2DE4 call 0x0011EB50
    Push(c, 0x0u);  // 005F2DE9 push 0x00
    Push(c, 0x0u);  // 005F2DEB push 0x00
    Push(c, 0x0u);  // 005F2DED push 0x00
    c.ecx = c.esp + 0x48u;  // 005F2DEF lea ecx, [esp+0x48]
    Push(c, 0xD786B4Cu);  // 005F2DF3 push 0xD786B4C
    Push(c, c.ecx);  // 005F2DF8 push ecx
    W32(c.esp + 0x48u, 0x4u);  // 005F2DF9 mov dword ptr [esp+0x48], 0x04
    CallAt(c, R32(0x9221C4u), 0x005F2E07);  // 005F2E01 call [0x009221C4]
    Push(c, c.eax);  // 005F2E07 push eax
    CallAt(c, R32(0x922540u), 0x005F2E0E);  // 005F2E08 call [0x00922540]
    c.esp = c.esp + 0x18u;  // 005F2E0E add esp, 0x18
    c.ecx = c.esp + 0x3Cu;  // 005F2E11 lea ecx, [esp+0x3C]
    W32(c.esp + 0x34u, c.edi);  // 005F2E15 mov [esp+0x34], edi
    CallAt(c, 0x0011D640, 0x005F2E1E);  // 005F2E19 call 0x0011D640
    Push(c, 0x0u);  // 005F2E1E push 0x00
    CallAt(c, 0x0011E540, 0x005F2E25);  // 005F2E20 call 0x0011E540
    Push(c, c.esi);  // 005F2E25 push esi
    CallAt(c, R32(0x9228B8u), 0x005F2E2C);  // 005F2E26 call [0x009228B8]
    c.edx = R32(0x921EBCu);  // 005F2E2C mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x7F8u);  // 005F2E32 mov eax, [edx+0x7F8]
    Push(c, 0x1u);  // 005F2E38 push 0x01
    Push(c, c.eax);  // 005F2E3A push eax
    CallAt(c, R32(0x92281Cu), 0x005F2E41);  // 005F2E3B call [0x0092281C]
    c.esp = c.esp + 0x10u;  // 005F2E41 add esp, 0x10
    Push(c, 0x7F88C0u);  // 005F2E44 push 0x7F88C0
    c.ecx = c.esp + 0x40u;  // 005F2E49 lea ecx, [esp+0x40]
    CallAt(c, 0x0011EB50, 0x005F2E52);  // 005F2E4D call 0x0011EB50
    c.eax = R32(0x921EBCu);  // 005F2E52 mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x7F8u);  // 005F2E57 mov eax, [eax+0x7F8]
    c.ecx = c.esp + 0x3Cu;  // 005F2E5D lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 005F2E61 push ecx
    Push(c, c.eax);  // 005F2E62 push eax
    W32(c.esp + 0x3Cu, 0x5u);  // 005F2E63 mov dword ptr [esp+0x3C], 0x05
    CallAt(c, R32(0x9227C4u), 0x005F2E71);  // 005F2E6B call [0x009227C4]
    c.esp = c.esp + 0x8u;  // 005F2E71 add esp, 0x08
    c.ecx = c.esp + 0x3Cu;  // 005F2E74 lea ecx, [esp+0x3C]
    W32(c.esp + 0x34u, c.edi);  // 005F2E78 mov [esp+0x34], edi
    CallAt(c, 0x0011D640, 0x005F2E81);  // 005F2E7C call 0x0011D640
    Push(c, 0x839978u);  // 005F2E81 push 0x839978
    c.ecx = c.esp + 0x40u;  // 005F2E86 lea ecx, [esp+0x40]
    CallAt(c, 0x0011EB50, 0x005F2E8F);  // 005F2E8A call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005F2E8F mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x7F8u);  // 005F2E95 mov eax, [edx+0x7F8]
    c.ecx = c.esp + 0x3Cu;  // 005F2E9B lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 005F2E9F push ecx
    Push(c, c.eax);  // 005F2EA0 push eax
    W32(c.esp + 0x3Cu, 0x6u);  // 005F2EA1 mov dword ptr [esp+0x3C], 0x06
    CallAt(c, R32(0x9227C4u), 0x005F2EAF);  // 005F2EA9 call [0x009227C4]
    c.esp = c.esp + 0x8u;  // 005F2EAF add esp, 0x08
    c.ecx = c.esp + 0x3Cu;  // 005F2EB2 lea ecx, [esp+0x3C]
    W32(c.esp + 0x34u, c.edi);  // 005F2EB6 mov [esp+0x34], edi
    CallAt(c, 0x0011D640, 0x005F2EBF);  // 005F2EBA call 0x0011D640
    Push(c, 0x80D0D4u);  // 005F2EBF push 0x80D0D4
    c.ecx = c.esp + 0x40u;  // 005F2EC4 lea ecx, [esp+0x40]
    CallAt(c, 0x0011EB50, 0x005F2ECD);  // 005F2EC8 call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005F2ECD mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x7F8u);  // 005F2ED3 mov eax, [edx+0x7F8]
    c.ecx = c.esp + 0x3Cu;  // 005F2ED9 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 005F2EDD push ecx
    Push(c, c.eax);  // 005F2EDE push eax
    W32(c.esp + 0x3Cu, 0x7u);  // 005F2EDF mov dword ptr [esp+0x3C], 0x07
    CallAt(c, R32(0x9227C4u), 0x005F2EED);  // 005F2EE7 call [0x009227C4]
    c.esp = c.esp + 0x8u;  // 005F2EED add esp, 0x08
    c.ecx = c.esp + 0x3Cu;  // 005F2EF0 lea ecx, [esp+0x3C]
    W32(c.esp + 0x34u, c.edi);  // 005F2EF4 mov [esp+0x34], edi
    CallAt(c, 0x0011D640, 0x005F2EFD);  // 005F2EF8 call 0x0011D640
    Push(c, 0x80D0D4u);  // 005F2EFD push 0x80D0D4
    c.ecx = c.esp + 0x40u;  // 005F2F02 lea ecx, [esp+0x40]
    CallAt(c, 0x0011EB50, 0x005F2F0B);  // 005F2F06 call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005F2F0B mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x7F8u);  // 005F2F11 mov eax, [edx+0x7F8]
    c.ecx = c.esp + 0x3Cu;  // 005F2F17 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 005F2F1B push ecx
    Push(c, c.eax);  // 005F2F1C push eax
    W32(c.esp + 0x3Cu, 0x8u);  // 005F2F1D mov dword ptr [esp+0x3C], 0x08
    CallAt(c, R32(0x9227E0u), 0x005F2F2B);  // 005F2F25 call [0x009227E0]
    c.esp = c.esp + 0x8u;  // 005F2F2B add esp, 0x08
    c.ecx = c.esp + 0x3Cu;  // 005F2F2E lea ecx, [esp+0x3C]
    W32(c.esp + 0x34u, c.edi);  // 005F2F32 mov [esp+0x34], edi
    CallAt(c, 0x0011D640, 0x005F2F3B);  // 005F2F36 call 0x0011D640
    Push(c, c.ecx);  // 005F2F3B push ecx
    c.ecx = c.esp;  // 005F2F3C mov ecx, esp
    W32(c.esp + 0x40u, c.esp);  // 005F2F3E mov [esp+0x40], esp
    Push(c, 0x990B00u);  // 005F2F42 push 0x990B00
    CallAt(c, 0x0011EB50, 0x005F2F4C);  // 005F2F47 call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005F2F51);  // 005F2F4C call 0x005BD570
    c.eax = R32(0x921EBCu);  // 005F2F51 mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x8B4u);  // 005F2F56 mov ecx, [eax+0x8B4]
    c.edx = 0u;  // 005F2F5C xor edx, edx
    c.esp = c.esp + 0x4u;  // 005F2F5E add esp, 0x04
    c.esi = 0u;  // 005F2F61 xor esi, esi
    SetLow8(c.edx, (int32_t(c.ecx) > 0) ? 1u : 0u);  // 005F2F65 setnle dl
    c.ecx = c.edx;  // 005F2F68 mov ecx, edx
    if (c.ecx == 0) goto loc_005F2FCC;  // 005F2F6C jz 0x005F2FCC
    c.edi = c.edi;  // 005F2F6E mov edi, edi
loc_005F2F70:
    c.ecx = R32(c.eax + 0x8B4u);  // 005F2F70 mov ecx, [eax+0x8B4]
    ua = c.esi; ub = c.ecx;
    c.ebx = c.eax + 0x8ACu;  // 005F2F78 lea ebx, [eax+0x8AC]
    if (ua < ub) {  // 005F2F7E jnb 0x005F2F87
        c.ecx = R32(c.ebx);  // 005F2F80 mov ecx, [ebx]
        c.ecx = c.ecx + c.esi * 4;  // 005F2F82 lea ecx, [ecx+esi*4]
        goto loc_005F2FA0;  // 005F2F85 jmp 0x005F2FA0
    }
    c.eax = c.esi + 0x1u;  // 005F2F87 lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 005F2F8A lea edx, [eax+0x03]
    Push(c, c.edx);  // 005F2F8D push edx
    Push(c, c.eax);  // 005F2F8E push eax
    c.ecx = c.ebx;  // 005F2F8F mov ecx, ebx
    CallAt(c, 0x00015A90, 0x005F2F96);  // 005F2F91 call 0x00015A90
    c.eax = R32(c.ebx);  // 005F2F96 mov eax, [ebx]
    c.ecx = c.eax + c.esi * 4;  // 005F2F98 lea ecx, [eax+esi*4]
    c.eax = R32(0x921EBCu);  // 005F2F9B mov eax, [0x00921EBC]
loc_005F2FA0:
    c.eax = R32(c.eax + 0x7F8u);  // 005F2FA0 mov eax, [eax+0x7F8]
    c.ecx = R32(c.ecx);  // 005F2FA6 mov ecx, [ecx]
    Push(c, c.eax);  // 005F2FA8 push eax
    Push(c, c.ecx);  // 005F2FA9 push ecx
    CallAt(c, R32(0x92268Cu), 0x005F2FB0);  // 005F2FAA call [0x0092268C]
    c.eax = R32(0x921EBCu);  // 005F2FB0 mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x8B4u);  // 005F2FB5 mov ecx, [eax+0x8B4]
    c.esp = c.esp + 0x8u;  // 005F2FBB add esp, 0x08
    c.edx = 0u;  // 005F2FBE xor edx, edx
    c.esi = c.esi + 1u;  // 005F2FC0 inc esi
    SetLow8(c.edx, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 005F2FC3 setl dl
    c.ecx = c.edx;  // 005F2FC6 mov ecx, edx
    if (c.ecx != 0) goto loc_005F2F70;  // 005F2FCA jnz 0x005F2F70
loc_005F2FCC:
    Push(c, 0x80D0BCu);  // 005F2FCC push 0x80D0BC
    c.ecx = c.esp + 0x10u;  // 005F2FD1 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005F2FDA);  // 005F2FD5 call 0x0011EB50
    c.eax = R32(c.esp + 0xCu);  // 005F2FDA mov eax, [esp+0x0C]
    ua = c.eax;
    W32(c.esp + 0x34u, 0x9u);  // 005F2FE0 mov dword ptr [esp+0x34], 0x09
    if (ua != 0) {  // 005F2FE8 jz 0x005F2FEF
        c.eax = c.eax + 0x6u;  // 005F2FEA add eax, 0x06
        goto loc_005F2FF1;  // 005F2FED jmp 0x005F2FF1
    }
    c.eax = 0u;  // 005F2FEF xor eax, eax
loc_005F2FF1:
    Push(c, c.eax);  // 005F2FF1 push eax
    CallAt(c, R32(0x922320u), 0x005F2FF8);  // 005F2FF2 call [0x00922320]
    c.esp = c.esp + 0x4u;  // 005F2FF8 add esp, 0x04
    c.ecx = c.esp + 0xCu;  // 005F2FFB lea ecx, [esp+0x0C]
    W32(c.esp + 0x34u, c.edi);  // 005F2FFF mov [esp+0x34], edi
    CallAt(c, 0x0011D640, 0x005F3008);  // 005F3003 call 0x0011D640
    c.ecx = R32(c.esp + 0x2Cu);  // 005F3008 mov ecx, [esp+0x2C]
    c.edi = Pop(c);  // 005F300C pop edi
    c.esi = Pop(c);  // 005F300D pop esi
    W32(c.fs_base, c.ecx);  // 005F300E mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005F3015 pop ebx
    c.esp = c.esp + 0x2Cu;  // 005F3016 add esp, 0x2C
    return Ret(c);  // 005F3019 ret
}

// BroLvl_gela_Event5To6Lines (005F3110): calls the script interface's GScr_PlaySoundWithNotify ("GEL_E05L02_HAW_GoodWorkRa"), HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, Scr_WaitFrames, BroLvl_gela_Call, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("SQD_KEL_ENE_10_RightFlank "), Scr_WaitTill, the script interface's ScrEnt_GetOrigin, the script interface's Ent_GetCenter, the script interface's Scr_Distance, Scr_Wait, the script interface's ScrEnt_GetOrigin, the script interface's Ent_GetCenter, the script interface's Scr_Distance, Scr_Wait, the script interface's Scr_QueueNotify (2 times), the script interface's Scr_RandomFloat, Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("GEL_E06L04_HAW_ParkerClea"), HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, Scr_WaitFrames, BroLvl_gela_Call, Scr_WaitTill, the script interface's GScr_PlaySoundWithNotify ("SQD_BLO_ING_06_LookoutGre"), Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("GEL_E06L05_KEL_TakeCover"), ScrCall_SendGameMessageBoldCStr_LIBEATOR, Scr_WaitTill, the script interface's GScr_PlaySoundWithNotify ("GEL_E06L04a_BLO_PARKER"), ScrCall_SendGameMessageBoldCStr_GELA ("bloomfield:  ^6 PARKER!!!!!!!!!!!!!!!!!!!!!!!!!-- MISSING SOUND FILE"), Scr_WaitTill, the script interface's GScr_PlaySoundWithNotify ("GEL_E06L02_BLO_ThatsTheLa"), the script interface's Scr_RandomFloat, Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("GEL_E06L06_HAW_MoveUp"), ScrCall_SendGameMessageBoldCStr_GELA ("HAWKINS: Good!  Move up! -- MISSING SOUND FILE"), Scr_WaitTill, the script interface's GScr_PlaySoundWithNotify ("GEL_ADDL15_BLO_Jeezthatsa") (notify hashes 0xFFFFFFFF, 0xC54429A9, 0x40800000, 0x3F800000, 0x64BD5E8E, 0x3FA66666); threads of BroLvl_gela_ObjectiveThread; in an SEH frame, its script strings released
void BroLvl_gela_Event5To6Lines(X86Context& c) {
    double da = 0, db = 0;
    Push(c, 0xFFFFFFFFu);  // 005F3110 push 0xFFFFFFFF
    Push(c, 0x35237Bu);  // 005F3112 push 0x35237B
    c.eax = R32(c.fs_base);  // 005F3117 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005F311D push eax
    W32(c.fs_base, c.esp);  // 005F311E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x34u;  // 005F3125 sub esp, 0x34
    Push(c, c.ebp);  // 005F3128 push ebp
    Push(c, c.esi);  // 005F3129 push esi
    Push(c, c.edi);  // 005F312A push edi
    Push(c, 0x80918Cu);  // 005F312B push 0x80918C
    c.ecx = c.esp + 0x10u;  // 005F3130 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005F3139);  // 005F3134 call 0x0011EB50
    c.eax = R32(0x921EBCu);  // 005F3139 mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x864u);  // 005F313E mov eax, [eax+0x864]
    Push(c, 0x0u);  // 005F3144 push 0x00
    Push(c, 0x0u);  // 005F3146 push 0x00
    c.ecx = c.esp + 0x14u;  // 005F3148 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 005F314C push ecx
    Push(c, c.eax);  // 005F314D push eax
    W32(c.esp + 0x58u, 0x0u);  // 005F314E mov dword ptr [esp+0x58], 0x00
    CallAt(c, R32(0x92220Cu), 0x005F315C);  // 005F3156 call [0x0092220C]
    c.edi = c.edi | 0xFFFFFFFFu;  // 005F315C or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 005F315F add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 005F3162 lea ecx, [esp+0x0C]
    W32(c.esp + 0x48u, c.edi);  // 005F3166 mov [esp+0x48], edi
    CallAt(c, 0x0011D640, 0x005F316F);  // 005F316A call 0x0011D640
    c.ecx = R32(0x921EBCu);  // 005F316F mov ecx, [0x00921EBC]
    c.edx = c.esp + 0xCu;  // 005F3175 lea edx, [esp+0x0C]
    c.ebp = 0x73629B4u;  // 005F3179 mov ebp, 0x73629B4
    Push(c, c.edx);  // 005F317E push edx
    c.ecx = c.ecx + 0x19Cu;  // 005F317F add ecx, 0x19C
    W32(c.esp + 0x20u, c.ebp);  // 005F3185 mov [esp+0x20], ebp
    W32(c.esp + 0x10u, 0xC54429A9u);  // 005F3189 mov dword ptr [esp+0x10], 0xC54429A9
    CallAt(c, 0x004641E0, 0x005F3196);  // 005F3191 call 0x004641E0
    c.esi = c.eax;  // 005F3196 mov esi, eax
    c.eax = c.esp + 0x1Cu;  // 005F3198 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 005F319C push eax
    c.ecx = c.esp + 0x1Cu;  // 005F319D lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005F31A1 push ecx
    c.ecx = c.esi;  // 005F31A2 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x005F31A9);  // 005F31A4 call 0x0045E6D0
    c.eax = R32(c.esi + 0x8u);  // 005F31A9 mov eax, [esi+0x08]
    c.ecx = R32(c.esp + 0x18u);  // 005F31AC mov ecx, [esp+0x18]
    if (c.ecx == c.eax) {  // 005F31B2 jnz 0x005F31D3
        c.edx = c.esp + 0x1Cu;  // 005F31B4 lea edx, [esp+0x1C]
        Push(c, c.edx);  // 005F31B8 push edx
        c.eax = c.esp + 0x10u;  // 005F31B9 lea eax, [esp+0x10]
        Push(c, c.eax);  // 005F31BD push eax
        c.ecx = c.esi;  // 005F31BE mov ecx, esi
        W32(c.esp + 0x24u, c.ebp);  // 005F31C0 mov [esp+0x24], ebp
        W32(c.esp + 0x28u, 0x0u);  // 005F31C4 mov dword ptr [esp+0x28], 0x00
        CallAt(c, 0x004608A0, 0x005F31D1);  // 005F31CC call 0x004608A0
        c.ecx = R32(c.eax);  // 005F31D1 mov ecx, [eax]
    }
    c.edx = R32(0x8C98B4u);  // 005F31D3 mov edx, [0x008C98B4]
    Push(c, 0x1u);  // 005F31D9 push 0x01
    W32(c.ecx + 0xCu, c.edx);  // 005F31DB mov [ecx+0x0C], edx
    CallAt(c, 0x0011E540, 0x005F31E3);  // 005F31DE call 0x0011E540
    c.ecx = R32(0x921EBCu);  // 005F31E3 mov ecx, [0x00921EBC]
    c.esp = c.esp + 0x4u;  // 005F31E9 add esp, 0x04
    if (c.ecx != 0) {  // 005F31EE jz 0x005F31F5
        c.edx = c.ecx + 0x4u;  // 005F31F0 lea edx, [ecx+0x04]
        goto loc_005F31F7;  // 005F31F3 jmp 0x005F31F7
    }
    c.edx = 0u;  // 005F31F5 xor edx, edx
loc_005F31F7:
    c.eax = c.ebp;  // 005F31F7 mov eax, ebp
    Push(c, c.eax);  // 005F31F9 push eax
    Push(c, c.ecx);  // 005F31FA push ecx
    c.ecx = R32(c.ecx + 0x864u);  // 005F31FB mov ecx, [ecx+0x864]
    c.eax = c.esp;  // 005F3201 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 005F3203 mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 005F3207 mov [eax], ecx
    c.edx = R32(c.edx);  // 005F3209 mov edx, [edx]
    Push(c, c.ecx);  // 005F320B push ecx
    c.eax = c.esp;  // 005F320C mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 005F320E mov [esp+0x28], esp
    W32(c.eax, c.edx);  // 005F3212 mov [eax], edx
    CallAt(c, 0x005DBD90, 0x005F3219);  // 005F3214 call 0x005DBD90
    c.eax = R32(0x921EBCu);  // 005F3219 mov eax, [0x00921EBC]
    c.esp = c.esp + 0xCu;  // 005F321E add esp, 0x0C
    if (c.eax != 0) {  // 005F3223 jz 0x005F322A
        c.eax = c.eax + 0x4u;  // 005F3225 add eax, 0x04
        goto loc_005F322C;  // 005F3228 jmp 0x005F322C
    }
    c.eax = 0u;  // 005F322A xor eax, eax
loc_005F322C:
    c.esi = R32(c.eax);  // 005F322C mov esi, [eax]
    Push(c, 0x10u);  // 005F322E push 0x10
    CallAt(c, R32(0x922928u), 0x005F3236);  // 005F3230 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005F3236 add esp, 0x04
    if (c.eax != 0) {  // 005F323B jz 0x005F3256
        W32(c.eax, 0x7F4A1Cu);  // 005F323D mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x5BCA20u);  // 005F3243 mov dword ptr [eax+0x04], 0x5BCA20
        W32(c.eax + 0x8u, c.esi);  // 005F324A mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x9u);  // 005F324D mov dword ptr [eax+0x0C], 0x09
        goto loc_005F3258;  // 005F3254 jmp 0x005F3258
    }
    c.eax = 0u;  // 005F3256 xor eax, eax
loc_005F3258:
    Push(c, 0x0u);  // 005F3258 push 0x00
    Push(c, c.eax);  // 005F325A push eax
    Push(c, c.esi);  // 005F325B push esi
    Push(c, 0x0u);  // 005F325C push 0x00
    Push(c, 0x0u);  // 005F325E push 0x00
    Push(c, 0x0u);  // 005F3260 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005F3268);  // 005F3262 call [0x0092216C]
    Push(c, 0x40800000u);  // 005F3268 push 0x40800000
    CallAt(c, 0x0011E4F0, 0x005F3272);  // 005F326D call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 005F3272 add esp, 0x1C
    Push(c, 0x80D244u);  // 005F3275 push 0x80D244
    c.ecx = c.esp + 0x10u;  // 005F327A lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005F3283);  // 005F327E call 0x0011EB50
    c.eax = R32(0x921EBCu);  // 005F3283 mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x840u);  // 005F3288 mov eax, [eax+0x840]
    Push(c, 0x0u);  // 005F328E push 0x00
    Push(c, 0x0u);  // 005F3290 push 0x00
    c.ecx = c.esp + 0x14u;  // 005F3292 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 005F3296 push ecx
    Push(c, c.eax);  // 005F3297 push eax
    W32(c.esp + 0x58u, 0x1u);  // 005F3298 mov dword ptr [esp+0x58], 0x01
    CallAt(c, R32(0x92220Cu), 0x005F32A6);  // 005F32A0 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005F32A6 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 005F32A9 lea ecx, [esp+0x0C]
    W32(c.esp + 0x48u, c.edi);  // 005F32AD mov [esp+0x48], edi
    CallAt(c, 0x0011D640, 0x005F32B6);  // 005F32B1 call 0x0011D640
    c.eax = R32(0x921EBCu);  // 005F32B6 mov eax, [0x00921EBC]
    if (c.eax != 0) {  // 005F32BD jz 0x005F32C4
        c.ecx = c.eax + 0x4u;  // 005F32BF lea ecx, [eax+0x04]
        goto loc_005F32C6;  // 005F32C2 jmp 0x005F32C6
    }
    c.ecx = 0u;  // 005F32C4 xor ecx, ecx
loc_005F32C6:
    c.edx = R32(c.ecx);  // 005F32C6 mov edx, [ecx]
    c.eax = 0xF6E2C61Eu;  // 005F32C8 mov eax, 0xF6E2C61E
    Push(c, c.eax);  // 005F32CD push eax
    Push(c, c.ecx);  // 005F32CE push ecx
    c.eax = c.esp;  // 005F32CF mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 005F32D1 mov [esp+0x24], esp
    W32(c.eax, c.edx);  // 005F32D5 mov [eax], edx
    CallAt(c, 0x0011E570, 0x005F32DC);  // 005F32D7 call 0x0011E570
    c.eax = R32(0x921EBCu);  // 005F32DC mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x864u);  // 005F32E1 mov ecx, [eax+0x864]
    Push(c, c.ecx);  // 005F32E7 push ecx
    c.edx = c.esp + 0x40u;  // 005F32E8 lea edx, [esp+0x40]
    Push(c, c.edx);  // 005F32EC push edx
    CallAt(c, R32(0x922B20u), 0x005F32F3);  // 005F32ED call [0x00922B20]
    c.ecx = R32(c.eax);  // 005F32F3 mov ecx, [eax]
    LoadSS(c, 0, R32(0x922EB8u));  // 005F32F5 movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x1Cu, c.ecx);  // 005F32FD mov [esp+0x1C], ecx
    c.edx = R32(c.eax + 0x4u);  // 005F3301 mov edx, [eax+0x04]
    c.ecx = R32(0x921EBCu);  // 005F3304 mov ecx, [0x00921EBC]
    W32(c.esp + 0x20u, c.edx);  // 005F330A mov [esp+0x20], edx
    c.eax = R32(c.eax + 0x8u);  // 005F330E mov eax, [eax+0x08]
    c.edx = c.esp + 0x2Cu;  // 005F3311 lea edx, [esp+0x2C]
    W32(c.esp + 0x24u, c.eax);  // 005F3315 mov [esp+0x24], eax
    c.eax = R32(c.ecx + 0x7F8u);  // 005F3319 mov eax, [ecx+0x7F8]
    Push(c, c.edx);  // 005F331F push edx
    Push(c, c.eax);  // 005F3320 push eax
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 005F3321 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 005F3327 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 005F332D movss [esp+0x3C], xmm0
    CallAt(c, R32(0x922524u), 0x005F3339);  // 005F3333 call [0x00922524]
    c.eax = R32(c.esp + 0x34u);  // 005F3339 mov eax, [esp+0x34]
    c.ecx = R32(c.esp + 0x38u);  // 005F333D mov ecx, [esp+0x38]
    c.edx = R32(c.esp + 0x3Cu);  // 005F3341 mov edx, [esp+0x3C]
    W32(c.esp + 0x40u, c.eax);  // 005F3345 mov [esp+0x40], eax
    c.eax = c.esp + 0x24u;  // 005F3349 lea eax, [esp+0x24]
    W32(c.esp + 0x44u, c.ecx);  // 005F334D mov [esp+0x44], ecx
    Push(c, c.eax);  // 005F3351 push eax
    c.ecx = c.esp + 0x44u;  // 005F3352 lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 005F3356 push ecx
    W32(c.esp + 0x50u, c.edx);  // 005F3357 mov [esp+0x50], edx
    CallAt(c, R32(0x922268u), 0x005F3361);  // 005F335B call [0x00922268]
    x87_push(c, double(F(0x80D240u)));  // 005F3361 fld [0x0080D240]
    c.esp = c.esp + 0x20u;  // 005F3367 add esp, 0x20
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 005F336A fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 005F336C fstp st0
    if (da > db) goto loc_005F3416;  // 005F336E jnbe 0x005F3416
loc_005F3374:
    Push(c, 0x3F800000u);  // 005F3374 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x005F337E);  // 005F3379 call 0x0011E4F0
    c.edx = R32(0x921EBCu);  // 005F337E mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x864u);  // 005F3384 mov eax, [edx+0x864]
    Push(c, c.eax);  // 005F338A push eax
    c.ecx = c.esp + 0x3Cu;  // 005F338B lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 005F338F push ecx
    CallAt(c, R32(0x922B20u), 0x005F3396);  // 005F3390 call [0x00922B20]
    c.edx = R32(c.eax);  // 005F3396 mov edx, [eax]
    LoadSS(c, 0, R32(0x922EB8u));  // 005F3398 movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x18u, c.edx);  // 005F33A0 mov [esp+0x18], edx
    c.ecx = R32(c.eax + 0x4u);  // 005F33A4 mov ecx, [eax+0x04]
    W32(c.esp + 0x1Cu, c.ecx);  // 005F33A7 mov [esp+0x1C], ecx
    c.edx = R32(c.eax + 0x8u);  // 005F33AB mov edx, [eax+0x08]
    c.eax = R32(0x921EBCu);  // 005F33AE mov eax, [0x00921EBC]
    c.ecx = c.esp + 0x28u;  // 005F33B3 lea ecx, [esp+0x28]
    W32(c.esp + 0x20u, c.edx);  // 005F33B7 mov [esp+0x20], edx
    c.eax = R32(c.eax + 0x7F8u);  // 005F33BB mov eax, [eax+0x7F8]
    Push(c, c.ecx);  // 005F33C1 push ecx
    Push(c, c.eax);  // 005F33C2 push eax
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005F33C3 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 005F33C9 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 005F33CF movss [esp+0x38], xmm0
    CallAt(c, R32(0x922524u), 0x005F33DB);  // 005F33D5 call [0x00922524]
    c.edx = R32(c.esp + 0x30u);  // 005F33DB mov edx, [esp+0x30]
    c.eax = R32(c.esp + 0x34u);  // 005F33DF mov eax, [esp+0x34]
    c.ecx = R32(c.esp + 0x38u);  // 005F33E3 mov ecx, [esp+0x38]
    W32(c.esp + 0x3Cu, c.edx);  // 005F33E7 mov [esp+0x3C], edx
    c.edx = c.esp + 0x20u;  // 005F33EB lea edx, [esp+0x20]
    W32(c.esp + 0x40u, c.eax);  // 005F33EF mov [esp+0x40], eax
    Push(c, c.edx);  // 005F33F3 push edx
    c.eax = c.esp + 0x40u;  // 005F33F4 lea eax, [esp+0x40]
    Push(c, c.eax);  // 005F33F8 push eax
    W32(c.esp + 0x4Cu, c.ecx);  // 005F33F9 mov [esp+0x4C], ecx
    CallAt(c, R32(0x922268u), 0x005F3403);  // 005F33FD call [0x00922268]
    x87_push(c, double(F(0x80D240u)));  // 005F3403 fld [0x0080D240]
    c.esp = c.esp + 0x1Cu;  // 005F3409 add esp, 0x1C
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 005F340C fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 005F340E fstp st0
    if (!(da > db)) goto loc_005F3374;  // 005F3410 jbe 0x005F3374
loc_005F3416:
    Push(c, 0x3F800000u);  // 005F3416 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x005F3420);  // 005F341B call 0x0011E4F0
    c.eax = R32(0x921EBCu);  // 005F3420 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x4u;  // 005F3425 add esp, 0x04
    if (c.eax != 0) {  // 005F342A jz 0x005F3431
        c.eax = c.eax + 0x4u;  // 005F342C add eax, 0x04
        goto loc_005F3433;  // 005F342F jmp 0x005F3433
    }
    c.eax = 0u;  // 005F3431 xor eax, eax
loc_005F3433:
    c.eax = R32(c.eax);  // 005F3433 mov eax, [eax]
    Push(c, 0x64BD5E8Eu);  // 005F3435 push 0x64BD5E8E
    Push(c, c.eax);  // 005F343A push eax
    CallAt(c, R32(0x9221A4u), 0x005F3441);  // 005F343B call [0x009221A4]
    c.eax = R32(0x921EBCu);  // 005F3441 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005F3446 add esp, 0x08
    if (c.eax != 0) {  // 005F344B jz 0x005F3452
        c.eax = c.eax + 0x4u;  // 005F344D add eax, 0x04
        goto loc_005F3454;  // 005F3450 jmp 0x005F3454
    }
    c.eax = 0u;  // 005F3452 xor eax, eax
loc_005F3454:
    c.eax = R32(c.eax);  // 005F3454 mov eax, [eax]
    Push(c, 0x64BD5E8Eu);  // 005F3456 push 0x64BD5E8E
    Push(c, c.eax);  // 005F345B push eax
    CallAt(c, R32(0x9221A4u), 0x005F3462);  // 005F345C call [0x009221A4]
    Push(c, 0x3F800000u);  // 005F3462 push 0x3F800000
    CallAt(c, R32(0x922230u), 0x005F346D);  // 005F3467 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EC9Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005F346D fadd [0x0083EC9C]
    c.esp = c.esp + 0x8u;  // 005F3473 add esp, 0x08
    FstpF(c, c.esp);  // 005F3476 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005F347E);  // 005F3479 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005F347E add esp, 0x04
    Push(c, 0x80D224u);  // 005F3481 push 0x80D224
    c.ecx = c.esp + 0x10u;  // 005F3486 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005F348F);  // 005F348A call 0x0011EB50
    c.ecx = R32(0x921EBCu);  // 005F348F mov ecx, [0x00921EBC]
    c.eax = R32(c.ecx + 0x864u);  // 005F3495 mov eax, [ecx+0x864]
    Push(c, 0x0u);  // 005F349B push 0x00
    Push(c, 0x0u);  // 005F349D push 0x00
    c.edx = c.esp + 0x14u;  // 005F349F lea edx, [esp+0x14]
    Push(c, c.edx);  // 005F34A3 push edx
    Push(c, c.eax);  // 005F34A4 push eax
    W32(c.esp + 0x58u, 0x2u);  // 005F34A5 mov dword ptr [esp+0x58], 0x02
    CallAt(c, R32(0x92220Cu), 0x005F34B3);  // 005F34AD call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005F34B3 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 005F34B6 lea ecx, [esp+0x0C]
    W32(c.esp + 0x48u, c.edi);  // 005F34BA mov [esp+0x48], edi
    CallAt(c, 0x0011D640, 0x005F34C3);  // 005F34BE call 0x0011D640
    c.ecx = R32(0x921EBCu);  // 005F34C3 mov ecx, [0x00921EBC]
    c.eax = c.esp + 0x1Cu;  // 005F34C9 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 005F34CD push eax
    c.ecx = c.ecx + 0x19Cu;  // 005F34CE add ecx, 0x19C
    W32(c.esp + 0x10u, c.ebp);  // 005F34D4 mov [esp+0x10], ebp
    W32(c.esp + 0x20u, 0xC54429A9u);  // 005F34D8 mov dword ptr [esp+0x20], 0xC54429A9
    CallAt(c, 0x004641E0, 0x005F34E5);  // 005F34E0 call 0x004641E0
    c.ecx = c.esp + 0xCu;  // 005F34E5 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005F34E9 push ecx
    c.esi = c.eax;  // 005F34EA mov esi, eax
    c.edx = c.esp + 0x20u;  // 005F34EC lea edx, [esp+0x20]
    Push(c, c.edx);  // 005F34F0 push edx
    c.ecx = c.esi;  // 005F34F1 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x005F34F8);  // 005F34F3 call 0x0045E6D0
    c.eax = R32(c.esi + 0x8u);  // 005F34F8 mov eax, [esi+0x08]
    c.ecx = R32(c.esp + 0x1Cu);  // 005F34FB mov ecx, [esp+0x1C]
    if (c.ecx == c.eax) {  // 005F3501 jnz 0x005F3522
        c.eax = c.esp + 0x1Cu;  // 005F3503 lea eax, [esp+0x1C]
        Push(c, c.eax);  // 005F3507 push eax
        c.ecx = c.esp + 0x10u;  // 005F3508 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 005F350C push ecx
        c.ecx = c.esi;  // 005F350D mov ecx, esi
        W32(c.esp + 0x24u, c.ebp);  // 005F350F mov [esp+0x24], ebp
        W32(c.esp + 0x28u, 0x0u);  // 005F3513 mov dword ptr [esp+0x28], 0x00
        CallAt(c, 0x004608A0, 0x005F3520);  // 005F351B call 0x004608A0
        c.ecx = R32(c.eax);  // 005F3520 mov ecx, [eax]
    }
    c.edx = R32(0x8C98B4u);  // 005F3522 mov edx, [0x008C98B4]
    Push(c, 0x1u);  // 005F3528 push 0x01
    W32(c.ecx + 0xCu, c.edx);  // 005F352A mov [ecx+0x0C], edx
    CallAt(c, 0x0011E540, 0x005F3532);  // 005F352D call 0x0011E540
    c.ecx = R32(0x921EBCu);  // 005F3532 mov ecx, [0x00921EBC]
    c.esp = c.esp + 0x4u;  // 005F3538 add esp, 0x04
    if (c.ecx != 0) {  // 005F353D jz 0x005F3544
        c.edx = c.ecx + 0x4u;  // 005F353F lea edx, [ecx+0x04]
        goto loc_005F3546;  // 005F3542 jmp 0x005F3546
    }
    c.edx = 0u;  // 005F3544 xor edx, edx
loc_005F3546:
    c.eax = c.ebp;  // 005F3546 mov eax, ebp
    Push(c, c.eax);  // 005F3548 push eax
    Push(c, c.ecx);  // 005F3549 push ecx
    c.ecx = R32(c.ecx + 0x864u);  // 005F354A mov ecx, [ecx+0x864]
    c.eax = c.esp;  // 005F3550 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 005F3552 mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 005F3556 mov [eax], ecx
    c.edx = R32(c.edx);  // 005F3558 mov edx, [edx]
    Push(c, c.ecx);  // 005F355A push ecx
    c.eax = c.esp;  // 005F355B mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 005F355D mov [esp+0x28], esp
    W32(c.eax, c.edx);  // 005F3561 mov [eax], edx
    CallAt(c, 0x005DBD90, 0x005F3568);  // 005F3563 call 0x005DBD90
    c.eax = R32(0x921EBCu);  // 005F3568 mov eax, [0x00921EBC]
    c.esp = c.esp + 0xCu;  // 005F356D add esp, 0x0C
    if (c.eax != 0) {  // 005F3572 jz 0x005F3579
        c.ecx = c.eax + 0x4u;  // 005F3574 lea ecx, [eax+0x04]
        goto loc_005F357B;  // 005F3577 jmp 0x005F357B
    }
    c.ecx = 0u;  // 005F3579 xor ecx, ecx
loc_005F357B:
    c.eax = 0x2D88A3C8u;  // 005F357B mov eax, 0x2D88A3C8
    Push(c, c.eax);  // 005F3580 push eax
    Push(c, c.ecx);  // 005F3581 push ecx
    c.ecx = R32(c.ecx);  // 005F3582 mov ecx, [ecx]
    c.eax = c.esp;  // 005F3584 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 005F3586 mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 005F358A mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005F3591);  // 005F358C call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005F3591 add esp, 0x08
    Push(c, 0x7F5ADCu);  // 005F3594 push 0x7F5ADC
    c.ecx = c.esp + 0x10u;  // 005F3599 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005F35A2);  // 005F359D call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005F35A2 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x848u);  // 005F35A8 mov eax, [edx+0x848]
    Push(c, 0x0u);  // 005F35AE push 0x00
    Push(c, 0x0u);  // 005F35B0 push 0x00
    c.ecx = c.esp + 0x14u;  // 005F35B2 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 005F35B6 push ecx
    Push(c, c.eax);  // 005F35B7 push eax
    W32(c.esp + 0x58u, 0x3u);  // 005F35B8 mov dword ptr [esp+0x58], 0x03
    CallAt(c, R32(0x92220Cu), 0x005F35C6);  // 005F35C0 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005F35C6 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 005F35C9 lea ecx, [esp+0x0C]
    W32(c.esp + 0x48u, c.edi);  // 005F35CD mov [esp+0x48], edi
    CallAt(c, 0x0011D640, 0x005F35D6);  // 005F35D1 call 0x0011D640
    Push(c, 0x3FA66666u);  // 005F35D6 push 0x3FA66666
    CallAt(c, 0x0011E4F0, 0x005F35E0);  // 005F35DB call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005F35E0 add esp, 0x04
    Push(c, 0x80D208u);  // 005F35E3 push 0x80D208
    c.ecx = c.esp + 0x10u;  // 005F35E8 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005F35F1);  // 005F35EC call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005F35F1 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x848u);  // 005F35F7 mov eax, [edx+0x848]
    Push(c, 0x0u);  // 005F35FD push 0x00
    Push(c, 0x0u);  // 005F35FF push 0x00
    c.ecx = c.esp + 0x14u;  // 005F3601 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 005F3605 push ecx
    Push(c, c.eax);  // 005F3606 push eax
    W32(c.esp + 0x58u, 0x4u);  // 005F3607 mov dword ptr [esp+0x58], 0x04
    CallAt(c, R32(0x92220Cu), 0x005F3615);  // 005F360F call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005F3615 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 005F3618 lea ecx, [esp+0x0C]
    W32(c.esp + 0x48u, c.edi);  // 005F361C mov [esp+0x48], edi
    CallAt(c, 0x0011D640, 0x005F3625);  // 005F3620 call 0x0011D640
    Push(c, 0x80D1D8u);  // 005F3625 push 0x80D1D8
    CallAt(c, 0x005B45B0, 0x005F362F);  // 005F362A call 0x005B45B0
    c.eax = R32(0x921EBCu);  // 005F362F mov eax, [0x00921EBC]
    c.esp = c.esp + 0x4u;  // 005F3634 add esp, 0x04
    if (c.eax != 0) {  // 005F3639 jz 0x005F3640
        c.ecx = c.eax + 0x4u;  // 005F363B lea ecx, [eax+0x04]
        goto loc_005F3642;  // 005F363E jmp 0x005F3642
    }
    c.ecx = 0u;  // 005F3640 xor ecx, ecx
loc_005F3642:
    c.edx = R32(c.ecx);  // 005F3642 mov edx, [ecx]
    c.eax = 0xF11A9E12u;  // 005F3644 mov eax, 0xF11A9E12
    Push(c, c.eax);  // 005F3649 push eax
    Push(c, c.ecx);  // 005F364A push ecx
    c.eax = c.esp;  // 005F364B mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 005F364D mov [esp+0x24], esp
    W32(c.eax, c.edx);  // 005F3651 mov [eax], edx
    CallAt(c, 0x0011E570, 0x005F3658);  // 005F3653 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005F3658 add esp, 0x08
    Push(c, 0x80D1C0u);  // 005F365B push 0x80D1C0
    c.ecx = c.esp + 0x10u;  // 005F3660 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005F3669);  // 005F3664 call 0x0011EB50
    c.eax = R32(0x921EBCu);  // 005F3669 mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x848u);  // 005F366E mov eax, [eax+0x848]
    Push(c, 0x0u);  // 005F3674 push 0x00
    Push(c, 0x0u);  // 005F3676 push 0x00
    c.ecx = c.esp + 0x14u;  // 005F3678 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 005F367C push ecx
    Push(c, c.eax);  // 005F367D push eax
    W32(c.esp + 0x58u, 0x5u);  // 005F367E mov dword ptr [esp+0x58], 0x05
    CallAt(c, R32(0x92220Cu), 0x005F368C);  // 005F3686 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005F368C add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 005F368F lea ecx, [esp+0x0C]
    W32(c.esp + 0x48u, c.edi);  // 005F3693 mov [esp+0x48], edi
    CallAt(c, 0x0011D640, 0x005F369C);  // 005F3697 call 0x0011D640
    Push(c, 0x80D178u);  // 005F369C push 0x80D178
    CallAt(c, 0x006025B0, 0x005F36A6);  // 005F36A1 call 0x006025B0
    c.eax = R32(0x921EBCu);  // 005F36A6 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x4u;  // 005F36AB add esp, 0x04
    if (c.eax != 0) {  // 005F36B0 jz 0x005F36B7
        c.ecx = c.eax + 0x4u;  // 005F36B2 lea ecx, [eax+0x04]
        goto loc_005F36B9;  // 005F36B5 jmp 0x005F36B9
    }
    c.ecx = 0u;  // 005F36B7 xor ecx, ecx
loc_005F36B9:
    c.edx = R32(c.ecx);  // 005F36B9 mov edx, [ecx]
    c.eax = 0xD509123Eu;  // 005F36BB mov eax, 0xD509123E
    Push(c, c.eax);  // 005F36C0 push eax
    Push(c, c.ecx);  // 005F36C1 push ecx
    c.eax = c.esp;  // 005F36C2 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 005F36C4 mov [esp+0x24], esp
    W32(c.eax, c.edx);  // 005F36C8 mov [eax], edx
    CallAt(c, 0x0011E570, 0x005F36CF);  // 005F36CA call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005F36CF add esp, 0x08
    Push(c, 0x80D15Cu);  // 005F36D2 push 0x80D15C
    c.ecx = c.esp + 0x10u;  // 005F36D7 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005F36E0);  // 005F36DB call 0x0011EB50
    c.eax = R32(0x921EBCu);  // 005F36E0 mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x848u);  // 005F36E5 mov eax, [eax+0x848]
    Push(c, 0x0u);  // 005F36EB push 0x00
    Push(c, 0x0u);  // 005F36ED push 0x00
    c.ecx = c.esp + 0x14u;  // 005F36EF lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 005F36F3 push ecx
    Push(c, c.eax);  // 005F36F4 push eax
    W32(c.esp + 0x58u, 0x6u);  // 005F36F5 mov dword ptr [esp+0x58], 0x06
    CallAt(c, R32(0x92220Cu), 0x005F3703);  // 005F36FD call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005F3703 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 005F3706 lea ecx, [esp+0x0C]
    W32(c.esp + 0x48u, c.edi);  // 005F370A mov [esp+0x48], edi
    CallAt(c, 0x0011D640, 0x005F3713);  // 005F370E call 0x0011D640
    Push(c, 0x3F800000u);  // 005F3713 push 0x3F800000
    CallAt(c, R32(0x922230u), 0x005F371E);  // 005F3718 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EC9Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005F371E fadd [0x0083EC9C]
    FstpF(c, c.esp);  // 005F3724 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005F372C);  // 005F3727 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005F372C add esp, 0x04
    Push(c, 0x80D144u);  // 005F372F push 0x80D144
    c.ecx = c.esp + 0x10u;  // 005F3734 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005F373D);  // 005F3738 call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005F373D mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x864u);  // 005F3743 mov eax, [edx+0x864]
    Push(c, 0x0u);  // 005F3749 push 0x00
    Push(c, 0x0u);  // 005F374B push 0x00
    c.ecx = c.esp + 0x14u;  // 005F374D lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 005F3751 push ecx
    Push(c, c.eax);  // 005F3752 push eax
    W32(c.esp + 0x58u, 0x7u);  // 005F3753 mov dword ptr [esp+0x58], 0x07
    CallAt(c, R32(0x92220Cu), 0x005F3761);  // 005F375B call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005F3761 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 005F3764 lea ecx, [esp+0x0C]
    W32(c.esp + 0x48u, c.edi);  // 005F3768 mov [esp+0x48], edi
    CallAt(c, 0x0011D640, 0x005F3771);  // 005F376C call 0x0011D640
    Push(c, 0x80D114u);  // 005F3771 push 0x80D114
    CallAt(c, 0x006025B0, 0x005F377B);  // 005F3776 call 0x006025B0
    c.eax = R32(0x921EBCu);  // 005F377B mov eax, [0x00921EBC]
    c.esp = c.esp + 0x4u;  // 005F3780 add esp, 0x04
    if (c.eax != 0) {  // 005F3785 jz 0x005F378C
        c.ecx = c.eax + 0x4u;  // 005F3787 lea ecx, [eax+0x04]
        goto loc_005F378E;  // 005F378A jmp 0x005F378E
    }
    c.ecx = 0u;  // 005F378C xor ecx, ecx
loc_005F378E:
    c.edx = R32(c.ecx);  // 005F378E mov edx, [ecx]
    c.eax = 0x3D470ED5u;  // 005F3790 mov eax, 0x3D470ED5
    Push(c, c.eax);  // 005F3795 push eax
    Push(c, c.ecx);  // 005F3796 push ecx
    c.eax = c.esp;  // 005F3797 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 005F3799 mov [esp+0x24], esp
    W32(c.eax, c.edx);  // 005F379D mov [eax], edx
    CallAt(c, 0x0011E570, 0x005F37A4);  // 005F379F call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005F37A4 add esp, 0x08
    Push(c, 0x80D0F8u);  // 005F37A7 push 0x80D0F8
    c.ecx = c.esp + 0x1Cu;  // 005F37AC lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x005F37B5);  // 005F37B0 call 0x0011EB50
    c.eax = R32(0x921EBCu);  // 005F37B5 mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x848u);  // 005F37BA mov eax, [eax+0x848]
    Push(c, 0x0u);  // 005F37C0 push 0x00
    Push(c, 0x0u);  // 005F37C2 push 0x00
    c.ecx = c.esp + 0x20u;  // 005F37C4 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 005F37C8 push ecx
    Push(c, c.eax);  // 005F37C9 push eax
    W32(c.esp + 0x58u, 0x8u);  // 005F37CA mov dword ptr [esp+0x58], 0x08
    CallAt(c, R32(0x92220Cu), 0x005F37D8);  // 005F37D2 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005F37D8 add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 005F37DB lea ecx, [esp+0x18]
    W32(c.esp + 0x48u, c.edi);  // 005F37DF mov [esp+0x48], edi
    CallAt(c, 0x0011D640, 0x005F37E8);  // 005F37E3 call 0x0011D640
    c.ecx = R32(c.esp + 0x40u);  // 005F37E8 mov ecx, [esp+0x40]
    c.edi = Pop(c);  // 005F37EC pop edi
    c.esi = Pop(c);  // 005F37ED pop esi
    W32(c.fs_base, c.ecx);  // 005F37EE mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 005F37F5 pop ebp
    c.esp = c.esp + 0x40u;  // 005F37F6 add esp, 0x40
    return Ret(c);  // 005F37F9 ret
}

// BroLvl_gela_SetCvar_ScrIface_Alloc_quick11 (005FA3E0): calls the script interface's GScr_SetCvar ("quick11"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_gela_WaitOnZone_WaitOnObject_5BD7B0 ("gela_zone14"), BroLvl_gela_WaitOnZone_WaitOnObject_5BD7B0 ("gela_zone20"), Scr_WaitFrames, Scr_GetEntArray ("ent_evnt11_vehicles"), DynArray_Resize, the script interface's GScr_SetEntFlag400, BroLvl_gela_WaitTriggerOff ("trig_evnt11_start"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, ScrCall_SendGameMessageBoldCStr_GELA ("Col. Gavin - Glad to see you made it 1st."), Scr_Free; sets to 1 the byte +0x30 of an object it holds (the level object for a notify); threads of BroLvl_gela_Event11Searchlight, BroLvl_gela_Event11Tillman, BroLvl_gela_Event10EndScene, BroLvl_gela_Event11BazookaAttacker, BroLvl_gela_Event11UseBomb, BroLvl_gela_BuildingTriggers; in an SEH frame, its script strings released
void BroLvl_gela_SetCvar_ScrIface_Alloc_quick11(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 005FA3E0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 005FA3E6 push 0xFFFFFFFF
    Push(c, 0x352A23u);  // 005FA3E8 push 0x352A23
    Push(c, c.eax);  // 005FA3ED push eax
    W32(c.fs_base, c.esp);  // 005FA3EE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 005FA3F5 sub esp, 0x10
    Push(c, c.ebx);  // 005FA3F8 push ebx
    Push(c, c.esi);  // 005FA3F9 push esi
    Push(c, 0x82E098u);  // 005FA3FA push 0x82E098
    Push(c, 0x80C7A0u);  // 005FA3FF push 0x80C7A0
    CallAt(c, R32(0x9222E4u), 0x005FA40A);  // 005FA404 call [0x009222E4]
    c.eax = R32(0x921EBCu);  // 005FA40A mov eax, [0x00921EBC]
    c.ebx = 0u;  // 005FA40F xor ebx, ebx
    c.esp = c.esp + 0x8u;  // 005FA411 add esp, 0x08
    if (c.eax != c.ebx) {  // 005FA416 jz 0x005FA41D
        c.eax = c.eax + 0x4u;  // 005FA418 add eax, 0x04
        goto loc_005FA41F;  // 005FA41B jmp 0x005FA41F
    }
    c.eax = 0u;  // 005FA41D xor eax, eax
loc_005FA41F:
    c.esi = R32(c.eax);  // 005FA41F mov esi, [eax]
    Push(c, 0xCu);  // 005FA421 push 0x0C
    CallAt(c, R32(0x922928u), 0x005FA429);  // 005FA423 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FA429 add esp, 0x04
    if (c.eax != c.ebx) {  // 005FA42E jz 0x005FA442
        W32(c.eax, 0x7F5BA0u);  // 005FA430 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5D4A30u);  // 005FA436 mov dword ptr [eax+0x04], 0x5D4A30
        W32(c.eax + 0x8u, c.esi);  // 005FA43D mov [eax+0x08], esi
        goto loc_005FA444;  // 005FA440 jmp 0x005FA444
    }
    c.eax = 0u;  // 005FA442 xor eax, eax
loc_005FA444:
    Push(c, c.ebx);  // 005FA444 push ebx
    Push(c, c.eax);  // 005FA445 push eax
    Push(c, c.esi);  // 005FA446 push esi
    Push(c, c.ebx);  // 005FA447 push ebx
    Push(c, c.ebx);  // 005FA448 push ebx
    Push(c, c.ebx);  // 005FA449 push ebx
    CallAt(c, R32(0x92216Cu), 0x005FA450);  // 005FA44A call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 005FA450 add esp, 0x14
    c.ecx = c.esp;  // 005FA453 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 005FA455 mov [esp+0x0C], esp
    Push(c, 0x8092BCu);  // 005FA459 push 0x8092BC
    CallAt(c, 0x0011EB50, 0x005FA463);  // 005FA45E call 0x0011EB50
    CallAt(c, 0x005BD7B0, 0x005FA468);  // 005FA463 call 0x005BD7B0
    c.ecx = c.esp;  // 005FA468 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 005FA46A mov [esp+0x0C], esp
    Push(c, 0x808AB0u);  // 005FA46E push 0x808AB0
    CallAt(c, 0x0011EB50, 0x005FA478);  // 005FA473 call 0x0011EB50
    CallAt(c, 0x005BD7B0, 0x005FA47D);  // 005FA478 call 0x005BD7B0
    Push(c, 0x1u);  // 005FA47D push 0x01
    CallAt(c, 0x0011E540, 0x005FA484);  // 005FA47F call 0x0011E540
    c.esp = c.esp + 0x8u;  // 005FA484 add esp, 0x08
    W32(c.esp + 0xCu, c.ebx);  // 005FA487 mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 005FA48B mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 005FA48F mov [esp+0x14], ebx
    Push(c, 0x80D764u);  // 005FA493 push 0x80D764
    c.ecx = c.esp + 0xCu;  // 005FA498 lea ecx, [esp+0x0C]
    W32(c.esp + 0x24u, c.ebx);  // 005FA49C mov [esp+0x24], ebx
    CallAt(c, 0x0011EB50, 0x005FA4A5);  // 005FA4A0 call 0x0011EB50
    Push(c, c.ebx);  // 005FA4A5 push ebx
    c.ecx = c.esp + 0x10u;  // 005FA4A6 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005FA4AA push ecx
    c.eax = 0x2D36ED4Eu;  // 005FA4AB mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 005FA4B0 push eax
    c.edx = c.esp + 0x14u;  // 005FA4B1 lea edx, [esp+0x14]
    Push(c, c.edx);  // 005FA4B5 push edx
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 005FA4B6 mov byte ptr [esp+0x30], 0x01
    CallAt(c, 0x0011F5D0, 0x005FA4C0);  // 005FA4BB call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005FA4C0 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 005FA4C3 lea ecx, [esp+0x08]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 005FA4C7 mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x005FA4D0);  // 005FA4CB call 0x0011D640
    c.eax = R32(c.esp + 0x14u);  // 005FA4D0 mov eax, [esp+0x14]
    c.ecx = 0u;  // 005FA4D4 xor ecx, ecx
    c.esi = 0u;  // 005FA4D6 xor esi, esi
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 005FA4DA setnle cl
    if (c.ecx == c.ebx) goto loc_005FA522;  // 005FA4DF jz 0x005FA522
loc_005FA4E1:
    if (c.esi < c.eax) {  // 005FA4E3 jnb 0x005FA4EE
        c.eax = R32(c.esp + 0xCu);  // 005FA4E5 mov eax, [esp+0x0C]
        c.eax = c.eax + c.esi * 4;  // 005FA4E9 lea eax, [eax+esi*4]
        goto loc_005FA506;  // 005FA4EC jmp 0x005FA506
    }
    c.eax = c.esi + 0x1u;  // 005FA4EE lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 005FA4F1 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 005FA4F4 push ecx
    Push(c, c.eax);  // 005FA4F5 push eax
    c.ecx = c.esp + 0x14u;  // 005FA4F6 lea ecx, [esp+0x14]
    CallAt(c, 0x00015A90, 0x005FA4FF);  // 005FA4FA call 0x00015A90
    c.edx = R32(c.esp + 0xCu);  // 005FA4FF mov edx, [esp+0x0C]
    c.eax = c.edx + c.esi * 4;  // 005FA503 lea eax, [edx+esi*4]
loc_005FA506:
    c.eax = R32(c.eax);  // 005FA506 mov eax, [eax]
    Push(c, c.eax);  // 005FA508 push eax
    CallAt(c, R32(0x922568u), 0x005FA50F);  // 005FA509 call [0x00922568]
    c.eax = R32(c.esp + 0x18u);  // 005FA50F mov eax, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 005FA513 add esp, 0x04
    c.esi = c.esi + 1u;  // 005FA516 inc esi
    c.ecx = 0u;  // 005FA517 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 005FA51B setl cl
    if (c.ecx != c.ebx) goto loc_005FA4E1;  // 005FA520 jnz 0x005FA4E1
loc_005FA522:
    Push(c, c.ecx);  // 005FA522 push ecx
    c.ecx = c.esp;  // 005FA523 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 005FA525 mov [esp+0x0C], esp
    Push(c, 0x80B640u);  // 005FA529 push 0x80B640
    CallAt(c, 0x0011EB50, 0x005FA533);  // 005FA52E call 0x0011EB50
    CallAt(c, 0x005BD600, 0x005FA538);  // 005FA533 call 0x005BD600
    c.eax = R32(0x921EBCu);  // 005FA538 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x4u;  // 005FA53D add esp, 0x04
    if (c.eax != c.ebx) {  // 005FA542 jz 0x005FA549
        c.eax = c.eax + 0x4u;  // 005FA544 add eax, 0x04
        goto loc_005FA54B;  // 005FA547 jmp 0x005FA54B
    }
    c.eax = 0u;  // 005FA549 xor eax, eax
loc_005FA54B:
    c.esi = R32(c.eax);  // 005FA54B mov esi, [eax]
    Push(c, 0xCu);  // 005FA54D push 0x0C
    CallAt(c, R32(0x922928u), 0x005FA555);  // 005FA54F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FA555 add esp, 0x04
    if (c.eax != c.ebx) {  // 005FA55A jz 0x005FA56E
        W32(c.eax, 0x7F5BA0u);  // 005FA55C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5C1CF0u);  // 005FA562 mov dword ptr [eax+0x04], 0x5C1CF0
        W32(c.eax + 0x8u, c.esi);  // 005FA569 mov [eax+0x08], esi
        goto loc_005FA570;  // 005FA56C jmp 0x005FA570
    }
    c.eax = 0u;  // 005FA56E xor eax, eax
loc_005FA570:
    Push(c, c.ebx);  // 005FA570 push ebx
    Push(c, c.eax);  // 005FA571 push eax
    Push(c, c.esi);  // 005FA572 push esi
    Push(c, c.ebx);  // 005FA573 push ebx
    Push(c, c.ebx);  // 005FA574 push ebx
    Push(c, c.ebx);  // 005FA575 push ebx
    CallAt(c, R32(0x92216Cu), 0x005FA57C);  // 005FA576 call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005FA57C mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005FA581 add esp, 0x18
    if (c.eax != c.ebx) {  // 005FA586 jz 0x005FA58D
        c.eax = c.eax + 0x4u;  // 005FA588 add eax, 0x04
        goto loc_005FA58F;  // 005FA58B jmp 0x005FA58F
    }
    c.eax = 0u;  // 005FA58D xor eax, eax
loc_005FA58F:
    c.esi = R32(c.eax);  // 005FA58F mov esi, [eax]
    Push(c, 0xCu);  // 005FA591 push 0x0C
    CallAt(c, R32(0x922928u), 0x005FA599);  // 005FA593 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FA599 add esp, 0x04
    if (c.eax != c.ebx) {  // 005FA59E jz 0x005FA5B2
        W32(c.eax, 0x7F5BA0u);  // 005FA5A0 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5F6570u);  // 005FA5A6 mov dword ptr [eax+0x04], 0x5F6570
        W32(c.eax + 0x8u, c.esi);  // 005FA5AD mov [eax+0x08], esi
        goto loc_005FA5B4;  // 005FA5B0 jmp 0x005FA5B4
    }
    c.eax = 0u;  // 005FA5B2 xor eax, eax
loc_005FA5B4:
    Push(c, c.ebx);  // 005FA5B4 push ebx
    Push(c, c.eax);  // 005FA5B5 push eax
    Push(c, c.esi);  // 005FA5B6 push esi
    Push(c, c.ebx);  // 005FA5B7 push ebx
    Push(c, c.ebx);  // 005FA5B8 push ebx
    Push(c, c.ebx);  // 005FA5B9 push ebx
    CallAt(c, R32(0x92216Cu), 0x005FA5C0);  // 005FA5BA call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005FA5C0 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005FA5C5 add esp, 0x18
    if (c.eax != c.ebx) {  // 005FA5CA jz 0x005FA5D1
        c.eax = c.eax + 0x4u;  // 005FA5CC add eax, 0x04
        goto loc_005FA5D3;  // 005FA5CF jmp 0x005FA5D3
    }
    c.eax = 0u;  // 005FA5D1 xor eax, eax
loc_005FA5D3:
    c.esi = R32(c.eax);  // 005FA5D3 mov esi, [eax]
    Push(c, 0xCu);  // 005FA5D5 push 0x0C
    CallAt(c, R32(0x922928u), 0x005FA5DD);  // 005FA5D7 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FA5DD add esp, 0x04
    if (c.eax != c.ebx) {  // 005FA5E2 jz 0x005FA5F6
        W32(c.eax, 0x7F5BA0u);  // 005FA5E4 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5C5690u);  // 005FA5EA mov dword ptr [eax+0x04], 0x5C5690
        W32(c.eax + 0x8u, c.esi);  // 005FA5F1 mov [eax+0x08], esi
        goto loc_005FA5F8;  // 005FA5F4 jmp 0x005FA5F8
    }
    c.eax = 0u;  // 005FA5F6 xor eax, eax
loc_005FA5F8:
    Push(c, c.ebx);  // 005FA5F8 push ebx
    Push(c, c.eax);  // 005FA5F9 push eax
    Push(c, c.esi);  // 005FA5FA push esi
    Push(c, c.ebx);  // 005FA5FB push ebx
    Push(c, c.ebx);  // 005FA5FC push ebx
    Push(c, c.ebx);  // 005FA5FD push ebx
    CallAt(c, R32(0x92216Cu), 0x005FA604);  // 005FA5FE call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005FA604 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005FA609 add esp, 0x18
    if (c.eax != c.ebx) {  // 005FA60E jz 0x005FA615
        c.eax = c.eax + 0x4u;  // 005FA610 add eax, 0x04
        goto loc_005FA617;  // 005FA613 jmp 0x005FA617
    }
    c.eax = 0u;  // 005FA615 xor eax, eax
loc_005FA617:
    c.esi = R32(c.eax);  // 005FA617 mov esi, [eax]
    Push(c, 0xCu);  // 005FA619 push 0x0C
    CallAt(c, R32(0x922928u), 0x005FA621);  // 005FA61B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FA621 add esp, 0x04
    if (c.eax != c.ebx) {  // 005FA626 jz 0x005FA63A
        W32(c.eax, 0x7F5BA0u);  // 005FA628 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5C5A60u);  // 005FA62E mov dword ptr [eax+0x04], 0x5C5A60
        W32(c.eax + 0x8u, c.esi);  // 005FA635 mov [eax+0x08], esi
        goto loc_005FA63C;  // 005FA638 jmp 0x005FA63C
    }
    c.eax = 0u;  // 005FA63A xor eax, eax
loc_005FA63C:
    Push(c, c.ebx);  // 005FA63C push ebx
    Push(c, c.eax);  // 005FA63D push eax
    Push(c, c.esi);  // 005FA63E push esi
    Push(c, c.ebx);  // 005FA63F push ebx
    Push(c, c.ebx);  // 005FA640 push ebx
    Push(c, c.ebx);  // 005FA641 push ebx
    CallAt(c, R32(0x92216Cu), 0x005FA648);  // 005FA642 call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005FA648 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005FA64D add esp, 0x18
    if (c.eax != c.ebx) {  // 005FA652 jz 0x005FA659
        c.eax = c.eax + 0x4u;  // 005FA654 add eax, 0x04
        goto loc_005FA65B;  // 005FA657 jmp 0x005FA65B
    }
    c.eax = 0u;  // 005FA659 xor eax, eax
loc_005FA65B:
    c.esi = R32(c.eax);  // 005FA65B mov esi, [eax]
    Push(c, 0xCu);  // 005FA65D push 0x0C
    CallAt(c, R32(0x922928u), 0x005FA665);  // 005FA65F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FA665 add esp, 0x04
    if (c.eax != c.ebx) {  // 005FA66A jz 0x005FA67E
        W32(c.eax, 0x7F5BA0u);  // 005FA66C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5E0DD0u);  // 005FA672 mov dword ptr [eax+0x04], 0x5E0DD0
        W32(c.eax + 0x8u, c.esi);  // 005FA679 mov [eax+0x08], esi
        goto loc_005FA680;  // 005FA67C jmp 0x005FA680
    }
    c.eax = 0u;  // 005FA67E xor eax, eax
loc_005FA680:
    Push(c, c.ebx);  // 005FA680 push ebx
    Push(c, c.eax);  // 005FA681 push eax
    Push(c, c.esi);  // 005FA682 push esi
    Push(c, c.ebx);  // 005FA683 push ebx
    Push(c, c.ebx);  // 005FA684 push ebx
    Push(c, c.ebx);  // 005FA685 push ebx
    CallAt(c, R32(0x92216Cu), 0x005FA68C);  // 005FA686 call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005FA68C mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005FA691 add esp, 0x18
    if (c.eax != c.ebx) {  // 005FA696 jz 0x005FA69D
        c.eax = c.eax + 0x4u;  // 005FA698 add eax, 0x04
        goto loc_005FA69F;  // 005FA69B jmp 0x005FA69F
    }
    c.eax = 0u;  // 005FA69D xor eax, eax
loc_005FA69F:
    c.esi = R32(c.eax);  // 005FA69F mov esi, [eax]
    Push(c, 0xCu);  // 005FA6A1 push 0x0C
    CallAt(c, R32(0x922928u), 0x005FA6A9);  // 005FA6A3 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FA6A9 add esp, 0x04
    if (c.eax != c.ebx) {  // 005FA6AE jz 0x005FA6C2
        W32(c.eax, 0x7F5BA0u);  // 005FA6B0 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5E6570u);  // 005FA6B6 mov dword ptr [eax+0x04], 0x5E6570
        W32(c.eax + 0x8u, c.esi);  // 005FA6BD mov [eax+0x08], esi
        goto loc_005FA6C4;  // 005FA6C0 jmp 0x005FA6C4
    }
    c.eax = 0u;  // 005FA6C2 xor eax, eax
loc_005FA6C4:
    Push(c, c.ebx);  // 005FA6C4 push ebx
    Push(c, c.eax);  // 005FA6C5 push eax
    Push(c, c.esi);  // 005FA6C6 push esi
    Push(c, c.ebx);  // 005FA6C7 push ebx
    Push(c, c.ebx);  // 005FA6C8 push ebx
    Push(c, c.ebx);  // 005FA6C9 push ebx
    CallAt(c, R32(0x92216Cu), 0x005FA6D0);  // 005FA6CA call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005FA6D0 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005FA6D5 add esp, 0x18
    if (c.eax != c.ebx) {  // 005FA6DA jz 0x005FA6E1
        c.eax = c.eax + 0x4u;  // 005FA6DC add eax, 0x04
        goto loc_005FA6E3;  // 005FA6DF jmp 0x005FA6E3
    }
    c.eax = 0u;  // 005FA6E1 xor eax, eax
loc_005FA6E3:
    c.esi = R32(c.eax);  // 005FA6E3 mov esi, [eax]
    Push(c, 0xCu);  // 005FA6E5 push 0x0C
    CallAt(c, R32(0x922928u), 0x005FA6ED);  // 005FA6E7 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FA6ED add esp, 0x04
    if (c.eax != c.ebx) {  // 005FA6F2 jz 0x005FA706
        W32(c.eax, 0x7F5BA0u);  // 005FA6F4 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5E6950u);  // 005FA6FA mov dword ptr [eax+0x04], 0x5E6950
        W32(c.eax + 0x8u, c.esi);  // 005FA701 mov [eax+0x08], esi
        goto loc_005FA708;  // 005FA704 jmp 0x005FA708
    }
    c.eax = 0u;  // 005FA706 xor eax, eax
loc_005FA708:
    Push(c, c.ebx);  // 005FA708 push ebx
    Push(c, c.eax);  // 005FA709 push eax
    Push(c, c.esi);  // 005FA70A push esi
    Push(c, c.ebx);  // 005FA70B push ebx
    Push(c, c.ebx);  // 005FA70C push ebx
    Push(c, c.ebx);  // 005FA70D push ebx
    CallAt(c, R32(0x92216Cu), 0x005FA714);  // 005FA70E call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005FA714 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005FA719 add esp, 0x18
    if (c.eax != c.ebx) {  // 005FA71E jz 0x005FA725
        c.eax = c.eax + 0x4u;  // 005FA720 add eax, 0x04
        goto loc_005FA727;  // 005FA723 jmp 0x005FA727
    }
    c.eax = 0u;  // 005FA725 xor eax, eax
loc_005FA727:
    c.esi = R32(c.eax);  // 005FA727 mov esi, [eax]
    Push(c, 0xCu);  // 005FA729 push 0x0C
    CallAt(c, R32(0x922928u), 0x005FA731);  // 005FA72B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FA731 add esp, 0x04
    if (c.eax != c.ebx) {  // 005FA736 jz 0x005FA74A
        W32(c.eax, 0x7F5BA0u);  // 005FA738 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5C6410u);  // 005FA73E mov dword ptr [eax+0x04], 0x5C6410
        W32(c.eax + 0x8u, c.esi);  // 005FA745 mov [eax+0x08], esi
        goto loc_005FA74C;  // 005FA748 jmp 0x005FA74C
    }
    c.eax = 0u;  // 005FA74A xor eax, eax
loc_005FA74C:
    Push(c, c.ebx);  // 005FA74C push ebx
    Push(c, c.eax);  // 005FA74D push eax
    Push(c, c.esi);  // 005FA74E push esi
    Push(c, c.ebx);  // 005FA74F push ebx
    Push(c, c.ebx);  // 005FA750 push ebx
    Push(c, c.ebx);  // 005FA751 push ebx
    CallAt(c, R32(0x92216Cu), 0x005FA758);  // 005FA752 call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005FA758 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005FA75D add esp, 0x18
    if (c.eax != c.ebx) {  // 005FA762 jz 0x005FA769
        c.eax = c.eax + 0x4u;  // 005FA764 add eax, 0x04
        goto loc_005FA76B;  // 005FA767 jmp 0x005FA76B
    }
    c.eax = 0u;  // 005FA769 xor eax, eax
loc_005FA76B:
    c.esi = R32(c.eax);  // 005FA76B mov esi, [eax]
    Push(c, 0xCu);  // 005FA76D push 0x0C
    CallAt(c, R32(0x922928u), 0x005FA775);  // 005FA76F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FA775 add esp, 0x04
    if (c.eax != c.ebx) {  // 005FA77A jz 0x005FA78E
        W32(c.eax, 0x7F5BA0u);  // 005FA77C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5E6DE0u);  // 005FA782 mov dword ptr [eax+0x04], 0x5E6DE0
        W32(c.eax + 0x8u, c.esi);  // 005FA789 mov [eax+0x08], esi
        goto loc_005FA790;  // 005FA78C jmp 0x005FA790
    }
    c.eax = 0u;  // 005FA78E xor eax, eax
loc_005FA790:
    Push(c, c.ebx);  // 005FA790 push ebx
    Push(c, c.eax);  // 005FA791 push eax
    Push(c, c.esi);  // 005FA792 push esi
    Push(c, c.ebx);  // 005FA793 push ebx
    Push(c, c.ebx);  // 005FA794 push ebx
    Push(c, c.ebx);  // 005FA795 push ebx
    CallAt(c, R32(0x92216Cu), 0x005FA79C);  // 005FA796 call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005FA79C mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005FA7A1 add esp, 0x18
    if (c.eax != c.ebx) {  // 005FA7A6 jz 0x005FA7AD
        c.eax = c.eax + 0x4u;  // 005FA7A8 add eax, 0x04
        goto loc_005FA7AF;  // 005FA7AB jmp 0x005FA7AF
    }
    c.eax = 0u;  // 005FA7AD xor eax, eax
loc_005FA7AF:
    c.esi = R32(c.eax);  // 005FA7AF mov esi, [eax]
    Push(c, 0xCu);  // 005FA7B1 push 0x0C
    CallAt(c, R32(0x922928u), 0x005FA7B9);  // 005FA7B3 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FA7B9 add esp, 0x04
    if (c.eax != c.ebx) {  // 005FA7BE jz 0x005FA7D2
        W32(c.eax, 0x7F5BA0u);  // 005FA7C0 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5D4540u);  // 005FA7C6 mov dword ptr [eax+0x04], 0x5D4540
        W32(c.eax + 0x8u, c.esi);  // 005FA7CD mov [eax+0x08], esi
        goto loc_005FA7D4;  // 005FA7D0 jmp 0x005FA7D4
    }
    c.eax = 0u;  // 005FA7D2 xor eax, eax
loc_005FA7D4:
    Push(c, c.ebx);  // 005FA7D4 push ebx
    Push(c, c.eax);  // 005FA7D5 push eax
    Push(c, c.esi);  // 005FA7D6 push esi
    Push(c, c.ebx);  // 005FA7D7 push ebx
    Push(c, c.ebx);  // 005FA7D8 push ebx
    Push(c, c.ebx);  // 005FA7D9 push ebx
    CallAt(c, R32(0x92216Cu), 0x005FA7E0);  // 005FA7DA call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005FA7E0 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005FA7E5 add esp, 0x18
    if (c.eax != c.ebx) {  // 005FA7EA jz 0x005FA7F1
        c.eax = c.eax + 0x4u;  // 005FA7EC add eax, 0x04
        goto loc_005FA7F3;  // 005FA7EF jmp 0x005FA7F3
    }
    c.eax = 0u;  // 005FA7F1 xor eax, eax
loc_005FA7F3:
    c.esi = R32(c.eax);  // 005FA7F3 mov esi, [eax]
    Push(c, 0xCu);  // 005FA7F5 push 0x0C
    CallAt(c, R32(0x922928u), 0x005FA7FD);  // 005FA7F7 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FA7FD add esp, 0x04
    if (c.eax != c.ebx) {  // 005FA802 jz 0x005FA816
        W32(c.eax, 0x7F5BA0u);  // 005FA804 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5D4E60u);  // 005FA80A mov dword ptr [eax+0x04], 0x5D4E60
        W32(c.eax + 0x8u, c.esi);  // 005FA811 mov [eax+0x08], esi
        goto loc_005FA818;  // 005FA814 jmp 0x005FA818
    }
    c.eax = 0u;  // 005FA816 xor eax, eax
loc_005FA818:
    Push(c, c.ebx);  // 005FA818 push ebx
    Push(c, c.eax);  // 005FA819 push eax
    Push(c, c.esi);  // 005FA81A push esi
    Push(c, c.ebx);  // 005FA81B push ebx
    Push(c, c.ebx);  // 005FA81C push ebx
    Push(c, c.ebx);  // 005FA81D push ebx
    CallAt(c, R32(0x92216Cu), 0x005FA824);  // 005FA81E call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005FA824 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005FA829 add esp, 0x18
    if (c.eax != c.ebx) {  // 005FA82E jz 0x005FA835
        c.eax = c.eax + 0x4u;  // 005FA830 add eax, 0x04
        goto loc_005FA837;  // 005FA833 jmp 0x005FA837
    }
    c.eax = 0u;  // 005FA835 xor eax, eax
loc_005FA837:
    c.esi = R32(c.eax);  // 005FA837 mov esi, [eax]
    Push(c, 0xCu);  // 005FA839 push 0x0C
    CallAt(c, R32(0x922928u), 0x005FA841);  // 005FA83B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FA841 add esp, 0x04
    if (c.eax != c.ebx) {  // 005FA846 jz 0x005FA85A
        W32(c.eax, 0x7F5BA0u);  // 005FA848 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5D4F70u);  // 005FA84E mov dword ptr [eax+0x04], 0x5D4F70
        W32(c.eax + 0x8u, c.esi);  // 005FA855 mov [eax+0x08], esi
        goto loc_005FA85C;  // 005FA858 jmp 0x005FA85C
    }
    c.eax = 0u;  // 005FA85A xor eax, eax
loc_005FA85C:
    Push(c, c.ebx);  // 005FA85C push ebx
    Push(c, c.eax);  // 005FA85D push eax
    Push(c, c.esi);  // 005FA85E push esi
    Push(c, c.ebx);  // 005FA85F push ebx
    Push(c, c.ebx);  // 005FA860 push ebx
    Push(c, c.ebx);  // 005FA861 push ebx
    CallAt(c, R32(0x92216Cu), 0x005FA868);  // 005FA862 call [0x0092216C]
    Push(c, 0x80D738u);  // 005FA868 push 0x80D738
    CallAt(c, 0x006025B0, 0x005FA872);  // 005FA86D call 0x006025B0
    c.eax = R32(c.esp + 0x28u);  // 005FA872 mov eax, [esp+0x28]
    c.esp = c.esp + 0x1Cu;  // 005FA876 add esp, 0x1C
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 005FA87B mov dword ptr [esp+0x20], 0xFFFFFFFF
    if (ua != ub) {  // 005FA883 jz 0x005FA88E
        Push(c, c.eax);  // 005FA885 push eax
        CallAt(c, 0x002F5E10, 0x005FA88B);  // 005FA886 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005FA88B add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x18u);  // 005FA88E mov ecx, [esp+0x18]
    c.esi = Pop(c);  // 005FA892 pop esi
    W32(c.fs_base, c.ecx);  // 005FA893 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005FA89A pop ebx
    c.esp = c.esp + 0x1Cu;  // 005FA89B add esp, 0x1C
    return Ret(c);  // 005FA89E ret
}

// BroLvl_gela_GetCvarInt_FindZone_GameApi_SetFloat34AndBump_skipto (005FDA30): calls the script interface's GScr_GetCvarInt ("skipto"), BroLvl_gela_FindZone_GameApi_SetFloat34AndBump ("gela_dyn_vehicles1", "gela_dyn_vehicles2"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_gela_WaitOnZone_WaitOnObject_5BD7B0 ("gela_zone08"), BroLvl_gela_WaitOnZone_WaitOnObject_5BD7B0 ("gela_zone09"), the script interface's GScr_GetEntArray ("trig_evnt06_start"), BroScr_TriggerOff, the script interface's GScr_GetCvarInt ("skipto"), BroScr_TriggerOn, Scr_WaitTill, BroScr_TriggerOn, the script interface's GScr_GetEntArray ("trig_evnt06_start"), BroLvl_gela_WaitTriggerOff ("trig_evnt06_start"), the script interface's GScr_MusicPlay, BroLvl_gela_FindZone_GameApi_SetFloat34AndBump ("gela_bunkers", "gela_zone09"), BroLvl_gela_FindZone_GameApi_SetFloat34AndBump ("gela_dyn_vehicles1", "gela_dyn_vehicles2"), ScrCall_GScr_GetCvar ("event05_bridge_cleared", "checkpoint"), Scr_Wait, BroLvl_gela_SetFriendlyChain, ScrThread_StartFunctor168 (10 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, ScrCall_SendGameMessageBoldCStr_GELA ("Sarge - Gather up."), Scr_Wait, ScrCall_SendGameMessageBoldCStr_GELA ("Sarge - 2nd platoon is heading directly into town. We're going to flank around to the other side of town and provide support."), Scr_Wait, ScrCall_SendGameMessageBoldCStr_LIBEATOR ("Sarge - Let's move out."), ScrCall_GScr_GetCvar ("skipto"), the script interface's GScr_Delete; sets to 1 the bytes +0x85C, +0x85C of an object it holds (the level object for a notify); threads of Scr_StartThread_ent_GELA_5, BroLvl_gela_Event5To6Lines, BroLvl_gela_Event6Gate, BroLvl_gela_Event6Vista, BroLvl_gela_Event6GliderCrash, BroLvl_gela_Event6ParkerDeath; in an SEH frame, its script strings released
void BroLvl_gela_GetCvarInt_FindZone_GameApi_SetFloat34AndBump_skipto(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 005FDA30 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 005FDA36 push 0xFFFFFFFF
    Push(c, 0x352B7Du);  // 005FDA38 push 0x352B7D
    Push(c, c.eax);  // 005FDA3D push eax
    W32(c.fs_base, c.esp);  // 005FDA3E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 005FDA45 sub esp, 0x0C
    Push(c, c.ebx);  // 005FDA48 push ebx
    Push(c, c.esi);  // 005FDA49 push esi
    Push(c, c.edi);  // 005FDA4A push edi
    Push(c, 0x7F4CCCu);  // 005FDA4B push 0x7F4CCC
    CallAt(c, R32(0x9222DCu), 0x005FDA56);  // 005FDA50 call [0x009222DC]
    c.esp = c.esp + 0x4u;  // 005FDA56 add esp, 0x04
    c.edi = c.edi | 0xFFFFFFFFu;  // 005FDA59 or edi, 0xFFFFFFFF
    if (int32_t(c.eax) <= int32_t(0x5u)) goto loc_005FDAFD;  // 005FDA5F jle 0x005FDAFD
    c.eax = R32(0x921EBCu);  // 005FDA65 mov eax, [0x00921EBC]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x8C0u)));  // 005FDA6A mov cl, byte ptr [eax+0x8C0]
    if ((c.ecx & 0xFF) != 0) goto loc_005FDAFD;  // 005FDA72 jnz 0x005FDAFD
    Push(c, c.ecx);  // 005FDA78 push ecx
    c.ecx = c.esp;  // 005FDA79 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005FDA7B mov [esp+0x14], esp
    Push(c, 0x808F48u);  // 005FDA7F push 0x808F48
    W8(c.eax + 0x85Cu, uint8_t(0x1u));  // 005FDA84 mov byte ptr [eax+0x85C], 0x01
    CallAt(c, 0x0011EB50, 0x005FDA90);  // 005FDA8B call 0x0011EB50
    Push(c, c.ecx);  // 005FDA90 push ecx
    c.ecx = c.esp;  // 005FDA91 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005FDA93 mov [esp+0x14], esp
    Push(c, 0x808F34u);  // 005FDA97 push 0x808F34
    W32(c.esp + 0x2Cu, 0x0u);  // 005FDA9C mov dword ptr [esp+0x2C], 0x00
    CallAt(c, 0x0011EB50, 0x005FDAA9);  // 005FDAA4 call 0x0011EB50
    W32(c.esp + 0x28u, c.edi);  // 005FDAA9 mov [esp+0x28], edi
    CallAt(c, 0x005BD8D0, 0x005FDAB2);  // 005FDAAD call 0x005BD8D0
    c.eax = R32(0x921EBCu);  // 005FDAB2 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005FDAB7 add esp, 0x08
    if (c.eax != 0) {  // 005FDABC jz 0x005FDAC3
        c.eax = c.eax + 0x4u;  // 005FDABE add eax, 0x04
        goto loc_005FDAC5;  // 005FDAC1 jmp 0x005FDAC5
    }
    c.eax = 0u;  // 005FDAC3 xor eax, eax
loc_005FDAC5:
    c.esi = R32(c.eax);  // 005FDAC5 mov esi, [eax]
    Push(c, 0xCu);  // 005FDAC7 push 0x0C
    CallAt(c, R32(0x922928u), 0x005FDACF);  // 005FDAC9 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FDACF add esp, 0x04
    if (c.eax != 0) {  // 005FDAD4 jz 0x005FDAE8
        W32(c.eax, 0x7F5BA0u);  // 005FDAD6 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5CF800u);  // 005FDADC mov dword ptr [eax+0x04], 0x5CF800
        W32(c.eax + 0x8u, c.esi);  // 005FDAE3 mov [eax+0x08], esi
        goto loc_005FDAEA;  // 005FDAE6 jmp 0x005FDAEA
    }
    c.eax = 0u;  // 005FDAE8 xor eax, eax
loc_005FDAEA:
    Push(c, 0x0u);  // 005FDAEA push 0x00
    Push(c, c.eax);  // 005FDAEC push eax
    Push(c, c.esi);  // 005FDAED push esi
    Push(c, 0x0u);  // 005FDAEE push 0x00
    Push(c, 0x0u);  // 005FDAF0 push 0x00
    Push(c, 0x0u);  // 005FDAF2 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005FDAFA);  // 005FDAF4 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005FDAFA add esp, 0x18
loc_005FDAFD:
    Push(c, c.ecx);  // 005FDAFD push ecx
    c.ecx = c.esp;  // 005FDAFE mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005FDB00 mov [esp+0x14], esp
    Push(c, 0x808FC4u);  // 005FDB04 push 0x808FC4
    CallAt(c, 0x0011EB50, 0x005FDB0E);  // 005FDB09 call 0x0011EB50
    CallAt(c, 0x005BD7B0, 0x005FDB13);  // 005FDB0E call 0x005BD7B0
    c.ecx = c.esp;  // 005FDB13 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005FDB15 mov [esp+0x14], esp
    Push(c, 0x8091F4u);  // 005FDB19 push 0x8091F4
    CallAt(c, 0x0011EB50, 0x005FDB23);  // 005FDB1E call 0x0011EB50
    CallAt(c, 0x005BD7B0, 0x005FDB28);  // 005FDB23 call 0x005BD7B0
    c.esp = c.esp + 0x4u;  // 005FDB28 add esp, 0x04
    Push(c, 0x808CE8u);  // 005FDB2B push 0x808CE8
    c.ecx = c.esp + 0x10u;  // 005FDB30 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005FDB39);  // 005FDB34 call 0x0011EB50
    Push(c, 0x0u);  // 005FDB39 push 0x00
    Push(c, 0x0u);  // 005FDB3B push 0x00
    Push(c, 0x0u);  // 005FDB3D push 0x00
    c.eax = c.esp + 0x18u;  // 005FDB3F lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 005FDB43 push 0xD786B4C
    Push(c, c.eax);  // 005FDB48 push eax
    W32(c.esp + 0x34u, 0x1u);  // 005FDB49 mov dword ptr [esp+0x34], 0x01
    CallAt(c, R32(0x9221C4u), 0x005FDB57);  // 005FDB51 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005FDB57 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 005FDB5A lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 005FDB5E mov esi, eax
    W32(c.esp + 0x20u, c.edi);  // 005FDB60 mov [esp+0x20], edi
    CallAt(c, 0x0011D640, 0x005FDB69);  // 005FDB64 call 0x0011D640
    Push(c, c.ecx);  // 005FDB69 push ecx
    c.eax = c.esp;  // 005FDB6A mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005FDB6C mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 005FDB70 mov [eax], esi
    CallAt(c, 0x0019B830, 0x005FDB77);  // 005FDB72 call 0x0019B830
    Push(c, 0x7F4CCCu);  // 005FDB77 push 0x7F4CCC
    CallAt(c, R32(0x9222DCu), 0x005FDB82);  // 005FDB7C call [0x009222DC]
    c.esp = c.esp + 0x8u;  // 005FDB82 add esp, 0x08
    if (int32_t(c.eax) <= int32_t(0x5u)) goto loc_005FDBAB;  // 005FDB88 jle 0x005FDBAB
    c.ecx = R32(0x921EBCu);  // 005FDB8A mov ecx, [0x00921EBC]
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x8C0u)));  // 005FDB90 mov al, byte ptr [ecx+0x8C0]
    if ((c.eax & 0xFF) != 0) goto loc_005FDBAB;  // 005FDB98 jnz 0x005FDBAB
    Push(c, c.ecx);  // 005FDB9A push ecx
    c.eax = c.esp;  // 005FDB9B mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005FDB9D mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 005FDBA1 mov [eax], esi
    CallAt(c, 0x0019B940, 0x005FDBA8);  // 005FDBA3 call 0x0019B940
    c.esp = c.esp + 0x4u;  // 005FDBA8 add esp, 0x04
loc_005FDBAB:
    c.ecx = R32(0x921EBCu);  // 005FDBAB mov ecx, [0x00921EBC]
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x8C0u)));  // 005FDBB1 mov al, byte ptr [ecx+0x8C0]
    if ((c.eax & 0xFF) != 0) {  // 005FDBB9 jz 0x005FDBE5
        c.edx = R32(c.ecx + 0x4u);  // 005FDBBB mov edx, [ecx+0x04]
        c.eax = 0x1BAECF5Au;  // 005FDBBE mov eax, 0x1BAECF5A
        Push(c, c.eax);  // 005FDBC3 push eax
        Push(c, c.ecx);  // 005FDBC4 push ecx
        c.eax = c.esp;  // 005FDBC5 mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 005FDBC7 mov [esp+0x18], esp
        W32(c.eax, c.edx);  // 005FDBCB mov [eax], edx
        CallAt(c, 0x0011E570, 0x005FDBD2);  // 005FDBCD call 0x0011E570
        c.esp = c.esp + 0x4u;  // 005FDBD2 add esp, 0x04
        c.eax = c.esp;  // 005FDBD5 mov eax, esp
        W32(c.esp + 0x14u, c.esp);  // 005FDBD7 mov [esp+0x14], esp
        W32(c.eax, c.esi);  // 005FDBDB mov [eax], esi
        CallAt(c, 0x0019B940, 0x005FDBE2);  // 005FDBDD call 0x0019B940
        c.esp = c.esp + 0x4u;  // 005FDBE2 add esp, 0x04
    }
    Push(c, 0x808CE8u);  // 005FDBE5 push 0x808CE8
    c.ecx = c.esp + 0x10u;  // 005FDBEA lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005FDBF3);  // 005FDBEE call 0x0011EB50
    Push(c, 0x0u);  // 005FDBF3 push 0x00
    Push(c, 0x0u);  // 005FDBF5 push 0x00
    Push(c, 0x0u);  // 005FDBF7 push 0x00
    c.eax = c.esp + 0x18u;  // 005FDBF9 lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 005FDBFD push 0xD786B4C
    Push(c, c.eax);  // 005FDC02 push eax
    W32(c.esp + 0x34u, 0x2u);  // 005FDC03 mov dword ptr [esp+0x34], 0x02
    CallAt(c, R32(0x9221C4u), 0x005FDC11);  // 005FDC0B call [0x009221C4]
    Push(c, c.eax);  // 005FDC11 push eax
    CallAt(c, R32(0x922214u), 0x005FDC18);  // 005FDC12 call [0x00922214]
    c.esp = c.esp + 0x18u;  // 005FDC18 add esp, 0x18
    ua = c.eax;
    c.ecx = c.esp + 0xCu;  // 005FDC1D lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (ua != 0) ? 1u : 0u);  // 005FDC21 setnz bl
    W32(c.esp + 0x20u, c.edi);  // 005FDC24 mov [esp+0x20], edi
    CallAt(c, 0x0011D640, 0x005FDC2D);  // 005FDC28 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_005FE0F0;  // 005FDC2F jz 0x005FE0F0
    Push(c, c.ecx);  // 005FDC35 push ecx
    c.ecx = c.esp;  // 005FDC36 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005FDC38 mov [esp+0x14], esp
    Push(c, 0x808CE8u);  // 005FDC3C push 0x808CE8
    CallAt(c, 0x0011EB50, 0x005FDC46);  // 005FDC41 call 0x0011EB50
    CallAt(c, 0x005BD600, 0x005FDC4B);  // 005FDC46 call 0x005BD600
    c.esp = c.esp + 0x4u;  // 005FDC4B add esp, 0x04
    Push(c, 0x808E98u);  // 005FDC4E push 0x808E98
    c.ecx = c.esp + 0x10u;  // 005FDC53 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005FDC5C);  // 005FDC57 call 0x0011EB50
    c.ecx = c.esp + 0xCu;  // 005FDC5C lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005FDC60 push ecx
    W32(c.esp + 0x24u, 0x3u);  // 005FDC61 mov dword ptr [esp+0x24], 0x03
    CallAt(c, R32(0x922308u), 0x005FDC6F);  // 005FDC69 call [0x00922308]
    c.esp = c.esp + 0x4u;  // 005FDC6F add esp, 0x04
    c.ecx = c.esp + 0xCu;  // 005FDC72 lea ecx, [esp+0x0C]
    W32(c.esp + 0x20u, c.edi);  // 005FDC76 mov [esp+0x20], edi
    CallAt(c, 0x0011D640, 0x005FDC7F);  // 005FDC7A call 0x0011D640
    Push(c, c.ecx);  // 005FDC7F push ecx
    c.ecx = c.esp;  // 005FDC80 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005FDC82 mov [esp+0x14], esp
    Push(c, 0x80A3B0u);  // 005FDC86 push 0x80A3B0
    CallAt(c, 0x0011EB50, 0x005FDC90);  // 005FDC8B call 0x0011EB50
    Push(c, c.ecx);  // 005FDC90 push ecx
    c.ecx = c.esp;  // 005FDC91 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005FDC93 mov [esp+0x14], esp
    Push(c, 0x8091F4u);  // 005FDC97 push 0x8091F4
    W32(c.esp + 0x2Cu, 0x4u);  // 005FDC9C mov dword ptr [esp+0x2C], 0x04
    CallAt(c, 0x0011EB50, 0x005FDCA9);  // 005FDCA4 call 0x0011EB50
    W32(c.esp + 0x28u, c.edi);  // 005FDCA9 mov [esp+0x28], edi
    CallAt(c, 0x005BD8D0, 0x005FDCB2);  // 005FDCAD call 0x005BD8D0
    c.esp = c.esp + 0x4u;  // 005FDCB2 add esp, 0x04
    c.ecx = c.esp;  // 005FDCB5 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005FDCB7 mov [esp+0x14], esp
    Push(c, 0x808F48u);  // 005FDCBB push 0x808F48
    CallAt(c, 0x0011EB50, 0x005FDCC5);  // 005FDCC0 call 0x0011EB50
    Push(c, c.ecx);  // 005FDCC5 push ecx
    c.ecx = c.esp;  // 005FDCC6 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005FDCC8 mov [esp+0x14], esp
    Push(c, 0x808F34u);  // 005FDCCC push 0x808F34
    W32(c.esp + 0x2Cu, 0x5u);  // 005FDCD1 mov dword ptr [esp+0x2C], 0x05
    CallAt(c, 0x0011EB50, 0x005FDCDE);  // 005FDCD9 call 0x0011EB50
    W32(c.esp + 0x28u, c.edi);  // 005FDCDE mov [esp+0x28], edi
    CallAt(c, 0x005BD8D0, 0x005FDCE7);  // 005FDCE2 call 0x005BD8D0
    c.esp = c.esp + 0x8u;  // 005FDCE7 add esp, 0x08
    Push(c, 0x80AEF0u);  // 005FDCEA push 0x80AEF0
    c.ecx = c.esp + 0x14u;  // 005FDCEF lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005FDCF8);  // 005FDCF3 call 0x0011EB50
    c.esi = c.eax;  // 005FDCF8 mov esi, eax
    c.edx = c.esp + 0xCu;  // 005FDCFA lea edx, [esp+0x0C]
    Push(c, 0x8353B8u);  // 005FDCFE push 0x8353B8
    Push(c, c.edx);  // 005FDD03 push edx
    W32(c.esp + 0x28u, 0x6u);  // 005FDD04 mov dword ptr [esp+0x28], 0x06
    CallAt(c, 0x0011A6B0, 0x005FDD11);  // 005FDD0C call 0x0011A6B0
    Push(c, c.esi);  // 005FDD11 push esi
    Push(c, c.eax);  // 005FDD12 push eax
    W8(c.esp + 0x30u, uint8_t(0x7u));  // 005FDD13 mov byte ptr [esp+0x30], 0x07
    CallAt(c, 0x0011D820, 0x005FDD1D);  // 005FDD18 call 0x0011D820
    c.esp = c.esp + 0x10u;  // 005FDD1D add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 005FDD20 lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 005FDD24 mov bl, al
    W8(c.esp + 0x20u, uint8_t(0x6u));  // 005FDD26 mov byte ptr [esp+0x20], 0x06
    CallAt(c, 0x0011D640, 0x005FDD30);  // 005FDD2B call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 005FDD30 lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, c.edi);  // 005FDD34 mov [esp+0x20], edi
    CallAt(c, 0x0011D640, 0x005FDD3D);  // 005FDD38 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 005FDD3F jz 0x005FDD4D
        c.eax = R32(0x921EBCu);  // 005FDD41 mov eax, [0x00921EBC]
        W8(c.eax + 0x85Cu, uint8_t(0x1u));  // 005FDD46 mov byte ptr [eax+0x85C], 0x01
    }
    c.ecx = R32(0x921EBCu);  // 005FDD4D mov ecx, [0x00921EBC]
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x85Cu)));  // 005FDD53 mov al, byte ptr [ecx+0x85C]
    if ((c.eax & 0xFF) != 0) goto loc_005FDD7D;  // 005FDD5B jnz 0x005FDD7D
    c.ecx = c.ecx;  // 005FDD5D lea ecx, [ecx]
loc_005FDD60:
    Push(c, 0x3DCCCCCDu);  // 005FDD60 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x005FDD6A);  // 005FDD65 call 0x0011E4F0
    c.edx = R32(0x921EBCu);  // 005FDD6A mov edx, [0x00921EBC]
    SetLow8(c.eax, uint32_t(R8(c.edx + 0x85Cu)));  // 005FDD70 mov al, byte ptr [edx+0x85C]
    c.esp = c.esp + 0x4u;  // 005FDD76 add esp, 0x04
    if ((c.eax & 0xFF) == 0) goto loc_005FDD60;  // 005FDD7B jz 0x005FDD60
loc_005FDD7D:
    Push(c, c.ecx);  // 005FDD7D push ecx
    c.ecx = c.esp;  // 005FDD7E mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005FDD80 mov [esp+0x14], esp
    Push(c, 0x804F64u);  // 005FDD84 push 0x804F64
    CallAt(c, 0x0011EB50, 0x005FDD8E);  // 005FDD89 call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005FDD93);  // 005FDD8E call 0x005BD570
    c.eax = R32(0x921EBCu);  // 005FDD93 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x4u;  // 005FDD98 add esp, 0x04
    if (c.eax != 0) {  // 005FDD9D jz 0x005FDDA4
        c.ecx = c.eax + 0x4u;  // 005FDD9F lea ecx, [eax+0x04]
        goto loc_005FDDA6;  // 005FDDA2 jmp 0x005FDDA6
    }
    c.ecx = 0u;  // 005FDDA4 xor ecx, ecx
loc_005FDDA6:
    Push(c, c.ecx);  // 005FDDA6 push ecx
    c.ecx = R32(c.ecx);  // 005FDDA7 mov ecx, [ecx]
    c.eax = c.esp;  // 005FDDA9 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005FDDAB mov [esp+0x14], esp
    Push(c, 0x5FAED0u);  // 005FDDAF push 0x5FAED0
    Push(c, 0x0u);  // 005FDDB4 push 0x00
    Push(c, 0x0u);  // 005FDDB6 push 0x00
    Push(c, 0x0u);  // 005FDDB8 push 0x00
    Push(c, 0x0u);  // 005FDDBA push 0x00
    W32(c.eax, c.ecx);  // 005FDDBC mov [eax], ecx
    CallAt(c, 0x0011B4D0, 0x005FDDC3);  // 005FDDBE call 0x0011B4D0
    c.eax = R32(0x921EBCu);  // 005FDDC3 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005FDDC8 add esp, 0x18
    if (c.eax != 0) {  // 005FDDCD jz 0x005FDDD4
        c.ecx = c.eax + 0x4u;  // 005FDDCF lea ecx, [eax+0x04]
        goto loc_005FDDD6;  // 005FDDD2 jmp 0x005FDDD6
    }
    c.ecx = 0u;  // 005FDDD4 xor ecx, ecx
loc_005FDDD6:
    c.edx = R32(c.ecx);  // 005FDDD6 mov edx, [ecx]
    Push(c, c.ecx);  // 005FDDD8 push ecx
    c.eax = c.esp;  // 005FDDD9 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005FDDDB mov [esp+0x14], esp
    Push(c, 0x5F3110u);  // 005FDDDF push 0x5F3110
    Push(c, 0x0u);  // 005FDDE4 push 0x00
    Push(c, 0x0u);  // 005FDDE6 push 0x00
    Push(c, 0x0u);  // 005FDDE8 push 0x00
    Push(c, 0x0u);  // 005FDDEA push 0x00
    W32(c.eax, c.edx);  // 005FDDEC mov [eax], edx
    CallAt(c, 0x0011B4D0, 0x005FDDF3);  // 005FDDEE call 0x0011B4D0
    c.eax = R32(0x921EBCu);  // 005FDDF3 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005FDDF8 add esp, 0x18
    if (c.eax != 0) {  // 005FDDFD jz 0x005FDE04
        c.ecx = c.eax + 0x4u;  // 005FDDFF lea ecx, [eax+0x04]
        goto loc_005FDE06;  // 005FDE02 jmp 0x005FDE06
    }
    c.ecx = 0u;  // 005FDE04 xor ecx, ecx
loc_005FDE06:
    Push(c, c.ecx);  // 005FDE06 push ecx
    c.ecx = R32(c.ecx);  // 005FDE07 mov ecx, [ecx]
    c.eax = c.esp;  // 005FDE09 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005FDE0B mov [esp+0x14], esp
    Push(c, 0x5E0880u);  // 005FDE0F push 0x5E0880
    Push(c, 0x0u);  // 005FDE14 push 0x00
    Push(c, 0x0u);  // 005FDE16 push 0x00
    Push(c, 0x0u);  // 005FDE18 push 0x00
    Push(c, 0x0u);  // 005FDE1A push 0x00
    W32(c.eax, c.ecx);  // 005FDE1C mov [eax], ecx
    CallAt(c, 0x0011B4D0, 0x005FDE23);  // 005FDE1E call 0x0011B4D0
    c.eax = R32(0x921EBCu);  // 005FDE23 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005FDE28 add esp, 0x18
    if (c.eax != 0) {  // 005FDE2D jz 0x005FDE34
        c.ecx = c.eax + 0x4u;  // 005FDE2F lea ecx, [eax+0x04]
        goto loc_005FDE36;  // 005FDE32 jmp 0x005FDE36
    }
    c.ecx = 0u;  // 005FDE34 xor ecx, ecx
loc_005FDE36:
    c.edx = R32(c.ecx);  // 005FDE36 mov edx, [ecx]
    Push(c, c.ecx);  // 005FDE38 push ecx
    c.eax = c.esp;  // 005FDE39 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005FDE3B mov [esp+0x14], esp
    Push(c, 0x5C3620u);  // 005FDE3F push 0x5C3620
    Push(c, 0x0u);  // 005FDE44 push 0x00
    Push(c, 0x0u);  // 005FDE46 push 0x00
    Push(c, 0x0u);  // 005FDE48 push 0x00
    Push(c, 0x0u);  // 005FDE4A push 0x00
    W32(c.eax, c.edx);  // 005FDE4C mov [eax], edx
    CallAt(c, 0x0011B4D0, 0x005FDE53);  // 005FDE4E call 0x0011B4D0
    c.eax = R32(0x921EBCu);  // 005FDE53 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005FDE58 add esp, 0x18
    if (c.eax != 0) {  // 005FDE5D jz 0x005FDE64
        c.ecx = c.eax + 0x4u;  // 005FDE5F lea ecx, [eax+0x04]
        goto loc_005FDE66;  // 005FDE62 jmp 0x005FDE66
    }
    c.ecx = 0u;  // 005FDE64 xor ecx, ecx
loc_005FDE66:
    Push(c, c.ecx);  // 005FDE66 push ecx
    c.ecx = R32(c.ecx);  // 005FDE67 mov ecx, [ecx]
    c.eax = c.esp;  // 005FDE69 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005FDE6B mov [esp+0x14], esp
    Push(c, 0x5C04E0u);  // 005FDE6F push 0x5C04E0
    Push(c, 0x0u);  // 005FDE74 push 0x00
    Push(c, 0x0u);  // 005FDE76 push 0x00
    Push(c, 0x0u);  // 005FDE78 push 0x00
    Push(c, 0x0u);  // 005FDE7A push 0x00
    W32(c.eax, c.ecx);  // 005FDE7C mov [eax], ecx
    CallAt(c, 0x0011B4D0, 0x005FDE83);  // 005FDE7E call 0x0011B4D0
    c.eax = R32(0x921EBCu);  // 005FDE83 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005FDE88 add esp, 0x18
    if (c.eax != 0) {  // 005FDE8D jz 0x005FDE94
        c.ecx = c.eax + 0x4u;  // 005FDE8F lea ecx, [eax+0x04]
        goto loc_005FDE96;  // 005FDE92 jmp 0x005FDE96
    }
    c.ecx = 0u;  // 005FDE94 xor ecx, ecx
loc_005FDE96:
    c.edx = R32(c.ecx);  // 005FDE96 mov edx, [ecx]
    Push(c, c.ecx);  // 005FDE98 push ecx
    c.eax = c.esp;  // 005FDE99 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005FDE9B mov [esp+0x14], esp
    Push(c, 0x5D0220u);  // 005FDE9F push 0x5D0220
    Push(c, 0x0u);  // 005FDEA4 push 0x00
    Push(c, 0x0u);  // 005FDEA6 push 0x00
    Push(c, 0x0u);  // 005FDEA8 push 0x00
    Push(c, 0x0u);  // 005FDEAA push 0x00
    W32(c.eax, c.edx);  // 005FDEAC mov [eax], edx
    CallAt(c, 0x0011B4D0, 0x005FDEB3);  // 005FDEAE call 0x0011B4D0
    c.eax = R32(0x921EBCu);  // 005FDEB3 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005FDEB8 add esp, 0x18
    if (c.eax != 0) {  // 005FDEBD jz 0x005FDEC4
        c.ecx = c.eax + 0x4u;  // 005FDEBF lea ecx, [eax+0x04]
        goto loc_005FDEC6;  // 005FDEC2 jmp 0x005FDEC6
    }
    c.ecx = 0u;  // 005FDEC4 xor ecx, ecx
loc_005FDEC6:
    Push(c, c.ecx);  // 005FDEC6 push ecx
    c.ecx = R32(c.ecx);  // 005FDEC7 mov ecx, [ecx]
    c.eax = c.esp;  // 005FDEC9 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005FDECB mov [esp+0x14], esp
    Push(c, 0x5D0340u);  // 005FDECF push 0x5D0340
    Push(c, 0x0u);  // 005FDED4 push 0x00
    Push(c, 0x0u);  // 005FDED6 push 0x00
    Push(c, 0x0u);  // 005FDED8 push 0x00
    Push(c, 0x0u);  // 005FDEDA push 0x00
    W32(c.eax, c.ecx);  // 005FDEDC mov [eax], ecx
    CallAt(c, 0x0011B4D0, 0x005FDEE3);  // 005FDEDE call 0x0011B4D0
    c.eax = R32(0x921EBCu);  // 005FDEE3 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005FDEE8 add esp, 0x18
    if (c.eax != 0) {  // 005FDEED jz 0x005FDEF4
        c.ecx = c.eax + 0x4u;  // 005FDEEF lea ecx, [eax+0x04]
        goto loc_005FDEF6;  // 005FDEF2 jmp 0x005FDEF6
    }
    c.ecx = 0u;  // 005FDEF4 xor ecx, ecx
loc_005FDEF6:
    c.edx = R32(c.ecx);  // 005FDEF6 mov edx, [ecx]
    Push(c, c.ecx);  // 005FDEF8 push ecx
    c.eax = c.esp;  // 005FDEF9 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005FDEFB mov [esp+0x14], esp
    Push(c, 0x5F8870u);  // 005FDEFF push 0x5F8870
    Push(c, 0x0u);  // 005FDF04 push 0x00
    Push(c, 0x0u);  // 005FDF06 push 0x00
    Push(c, 0x0u);  // 005FDF08 push 0x00
    Push(c, 0x0u);  // 005FDF0A push 0x00
    W32(c.eax, c.edx);  // 005FDF0C mov [eax], edx
    CallAt(c, 0x0011B4D0, 0x005FDF13);  // 005FDF0E call 0x0011B4D0
    c.eax = R32(0x921EBCu);  // 005FDF13 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005FDF18 add esp, 0x18
    if (c.eax != 0) {  // 005FDF1D jz 0x005FDF24
        c.ecx = c.eax + 0x4u;  // 005FDF1F lea ecx, [eax+0x04]
        goto loc_005FDF26;  // 005FDF22 jmp 0x005FDF26
    }
    c.ecx = 0u;  // 005FDF24 xor ecx, ecx
loc_005FDF26:
    Push(c, c.ecx);  // 005FDF26 push ecx
    c.ecx = R32(c.ecx);  // 005FDF27 mov ecx, [ecx]
    c.eax = c.esp;  // 005FDF29 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005FDF2B mov [esp+0x14], esp
    Push(c, 0x5CFCC0u);  // 005FDF2F push 0x5CFCC0
    Push(c, 0x0u);  // 005FDF34 push 0x00
    Push(c, 0x0u);  // 005FDF36 push 0x00
    Push(c, 0x0u);  // 005FDF38 push 0x00
    Push(c, 0x0u);  // 005FDF3A push 0x00
    W32(c.eax, c.ecx);  // 005FDF3C mov [eax], ecx
    CallAt(c, 0x0011B4D0, 0x005FDF43);  // 005FDF3E call 0x0011B4D0
    c.eax = R32(0x921EBCu);  // 005FDF43 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005FDF48 add esp, 0x18
    if (c.eax != 0) {  // 005FDF4D jz 0x005FDF54
        c.ecx = c.eax + 0x4u;  // 005FDF4F lea ecx, [eax+0x04]
        goto loc_005FDF56;  // 005FDF52 jmp 0x005FDF56
    }
    c.ecx = 0u;  // 005FDF54 xor ecx, ecx
loc_005FDF56:
    c.edx = R32(c.ecx);  // 005FDF56 mov edx, [ecx]
    Push(c, c.ecx);  // 005FDF58 push ecx
    c.eax = c.esp;  // 005FDF59 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005FDF5B mov [esp+0x14], esp
    Push(c, 0x5F8BC0u);  // 005FDF5F push 0x5F8BC0
    Push(c, 0x0u);  // 005FDF64 push 0x00
    Push(c, 0x0u);  // 005FDF66 push 0x00
    Push(c, 0x0u);  // 005FDF68 push 0x00
    Push(c, 0x0u);  // 005FDF6A push 0x00
    W32(c.eax, c.edx);  // 005FDF6C mov [eax], edx
    CallAt(c, 0x0011B4D0, 0x005FDF73);  // 005FDF6E call 0x0011B4D0
    c.eax = R32(0x921EBCu);  // 005FDF73 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005FDF78 add esp, 0x18
    if (c.eax != 0) {  // 005FDF7D jz 0x005FDF84
        c.eax = c.eax + 0x4u;  // 005FDF7F add eax, 0x04
        goto loc_005FDF86;  // 005FDF82 jmp 0x005FDF86
    }
    c.eax = 0u;  // 005FDF84 xor eax, eax
loc_005FDF86:
    c.esi = R32(c.eax);  // 005FDF86 mov esi, [eax]
    Push(c, 0xCu);  // 005FDF88 push 0x0C
    CallAt(c, R32(0x922928u), 0x005FDF90);  // 005FDF8A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FDF90 add esp, 0x04
    if (c.eax != 0) {  // 005FDF95 jz 0x005FDFA9
        W32(c.eax, 0x7F5BA0u);  // 005FDF97 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5B7DA0u);  // 005FDF9D mov dword ptr [eax+0x04], 0x5B7DA0
        W32(c.eax + 0x8u, c.esi);  // 005FDFA4 mov [eax+0x08], esi
        goto loc_005FDFAB;  // 005FDFA7 jmp 0x005FDFAB
    }
    c.eax = 0u;  // 005FDFA9 xor eax, eax
loc_005FDFAB:
    Push(c, 0x0u);  // 005FDFAB push 0x00
    Push(c, c.eax);  // 005FDFAD push eax
    Push(c, c.esi);  // 005FDFAE push esi
    Push(c, 0x0u);  // 005FDFAF push 0x00
    Push(c, 0x0u);  // 005FDFB1 push 0x00
    Push(c, 0x0u);  // 005FDFB3 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005FDFBB);  // 005FDFB5 call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005FDFBB mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005FDFC0 add esp, 0x18
    if (c.eax != 0) {  // 005FDFC5 jz 0x005FDFCC
        c.eax = c.eax + 0x4u;  // 005FDFC7 add eax, 0x04
        goto loc_005FDFCE;  // 005FDFCA jmp 0x005FDFCE
    }
    c.eax = 0u;  // 005FDFCC xor eax, eax
loc_005FDFCE:
    c.esi = R32(c.eax);  // 005FDFCE mov esi, [eax]
    Push(c, 0xCu);  // 005FDFD0 push 0x0C
    CallAt(c, R32(0x922928u), 0x005FDFD8);  // 005FDFD2 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FDFD8 add esp, 0x04
    if (c.eax != 0) {  // 005FDFDD jz 0x005FDFF1
        W32(c.eax, 0x7F5BA0u);  // 005FDFDF mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5C3680u);  // 005FDFE5 mov dword ptr [eax+0x04], 0x5C3680
        W32(c.eax + 0x8u, c.esi);  // 005FDFEC mov [eax+0x08], esi
        goto loc_005FDFF3;  // 005FDFEF jmp 0x005FDFF3
    }
    c.eax = 0u;  // 005FDFF1 xor eax, eax
loc_005FDFF3:
    Push(c, 0x0u);  // 005FDFF3 push 0x00
    Push(c, c.eax);  // 005FDFF5 push eax
    Push(c, c.esi);  // 005FDFF6 push esi
    Push(c, 0x0u);  // 005FDFF7 push 0x00
    Push(c, 0x0u);  // 005FDFF9 push 0x00
    Push(c, 0x0u);  // 005FDFFB push 0x00
    CallAt(c, R32(0x92216Cu), 0x005FE003);  // 005FDFFD call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005FE003 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005FE008 add esp, 0x18
    if (c.eax != 0) {  // 005FE00D jz 0x005FE014
        c.eax = c.eax + 0x4u;  // 005FE00F add eax, 0x04
        goto loc_005FE016;  // 005FE012 jmp 0x005FE016
    }
    c.eax = 0u;  // 005FE014 xor eax, eax
loc_005FE016:
    c.esi = R32(c.eax);  // 005FE016 mov esi, [eax]
    Push(c, 0xCu);  // 005FE018 push 0x0C
    CallAt(c, R32(0x922928u), 0x005FE020);  // 005FE01A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FE020 add esp, 0x04
    if (c.eax != 0) {  // 005FE025 jz 0x005FE039
        W32(c.eax, 0x7F5BA0u);  // 005FE027 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5D0C80u);  // 005FE02D mov dword ptr [eax+0x04], 0x5D0C80
        W32(c.eax + 0x8u, c.esi);  // 005FE034 mov [eax+0x08], esi
        goto loc_005FE03B;  // 005FE037 jmp 0x005FE03B
    }
    c.eax = 0u;  // 005FE039 xor eax, eax
loc_005FE03B:
    Push(c, 0x0u);  // 005FE03B push 0x00
    Push(c, c.eax);  // 005FE03D push eax
    Push(c, c.esi);  // 005FE03E push esi
    Push(c, 0x0u);  // 005FE03F push 0x00
    Push(c, 0x0u);  // 005FE041 push 0x00
    Push(c, 0x0u);  // 005FE043 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005FE04B);  // 005FE045 call [0x0092216C]
    Push(c, 0x40000000u);  // 005FE04B push 0x40000000
    CallAt(c, 0x0011E4F0, 0x005FE055);  // 005FE050 call 0x0011E4F0
    Push(c, 0x80D980u);  // 005FE055 push 0x80D980
    CallAt(c, 0x006025B0, 0x005FE05F);  // 005FE05A call 0x006025B0
    Push(c, 0x3FC00000u);  // 005FE05F push 0x3FC00000
    CallAt(c, 0x0011E4F0, 0x005FE069);  // 005FE064 call 0x0011E4F0
    Push(c, 0x80D900u);  // 005FE069 push 0x80D900
    CallAt(c, 0x006025B0, 0x005FE073);  // 005FE06E call 0x006025B0
    Push(c, 0x3F800000u);  // 005FE073 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x005FE07D);  // 005FE078 call 0x0011E4F0
    Push(c, 0x80D8E8u);  // 005FE07D push 0x80D8E8
    CallAt(c, 0x005B45B0, 0x005FE087);  // 005FE082 call 0x005B45B0
    c.eax = c.esp + 0x44u;  // 005FE087 lea eax, [esp+0x44]
    Push(c, 0x7F4CCCu);  // 005FE08B push 0x7F4CCC
    Push(c, c.eax);  // 005FE090 push eax
    CallAt(c, 0x0011A6B0, 0x005FE096);  // 005FE091 call 0x0011A6B0
    Push(c, 0x80D8E4u);  // 005FE096 push 0x80D8E4
    Push(c, c.eax);  // 005FE09B push eax
    W32(c.esp + 0x60u, 0x8u);  // 005FE09C mov dword ptr [esp+0x60], 0x08
    CallAt(c, 0x0011D7C0, 0x005FE0A9);  // 005FE0A4 call 0x0011D7C0
    c.esp = c.esp + 0x40u;  // 005FE0A9 add esp, 0x40
    c.ecx = c.esp + 0x14u;  // 005FE0AC lea ecx, [esp+0x14]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 005FE0B0 mov bl, al
    W32(c.esp + 0x20u, c.edi);  // 005FE0B2 mov [esp+0x20], edi
    CallAt(c, 0x0011D640, 0x005FE0BB);  // 005FE0B6 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_005FE0F0;  // 005FE0BD jz 0x005FE0F0
    c.eax = R32(0x921EBCu);  // 005FE0BF mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x8B4u);  // 005FE0C4 mov ecx, [eax+0x8B4]
    c.esi = 0u;  // 005FE0CA xor esi, esi
    if (int32_t(c.ecx) <= 0) goto loc_005FE0F0;  // 005FE0CE jle 0x005FE0F0
loc_005FE0D0:
    c.ecx = R32(c.eax + 0x8A4u);  // 005FE0D0 mov ecx, [eax+0x8A4]
    Push(c, c.ecx);  // 005FE0D6 push ecx
    CallAt(c, R32(0x922540u), 0x005FE0DD);  // 005FE0D7 call [0x00922540]
    c.eax = R32(0x921EBCu);  // 005FE0DD mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x8B4u);  // 005FE0E2 mov ecx, [eax+0x8B4]
    c.esp = c.esp + 0x4u;  // 005FE0E8 add esp, 0x04
    c.esi = c.esi + 1u;  // 005FE0EB inc esi
    if (int32_t(c.esi) < int32_t(c.ecx)) goto loc_005FE0D0;  // 005FE0EE jl 0x005FE0D0
loc_005FE0F0:
    c.ecx = R32(c.esp + 0x18u);  // 005FE0F0 mov ecx, [esp+0x18]
    c.edi = Pop(c);  // 005FE0F4 pop edi
    c.esi = Pop(c);  // 005FE0F5 pop esi
    W32(c.fs_base, c.ecx);  // 005FE0F6 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005FE0FD pop ebx
    c.esp = c.esp + 0x18u;  // 005FE0FE add esp, 0x18
    return Ret(c);  // 005FE101 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(005BCA20) { decomp::BroLvl_gela_ObjectiveThread(ctx); }
DECOMP_FUNC(005CF040) { decomp::BroLvl_gela_Event5RangerPass(ctx); }
DECOMP_FUNC(005CFCC0) { decomp::BroLvl_gela_Event6ParkerDeath(ctx); }
DECOMP_FUNC(005D0340) { decomp::BroLvl_gela_Event6GliderCrash(ctx); }
DECOMP_FUNC(005D6C89) { decomp::BroLvl_gela_GetEntArray_DynArray_Resize_pos_event1_plane(ctx); }
DECOMP_FUNC(005D8F90) { decomp::BroLvl_gela_Event2BeachMg42s(ctx); }
DECOMP_FUNC(005DA810) { decomp::BroLvl_gela_Event4SearchlightGuards(ctx); }
DECOMP_FUNC(005DCAE0) { decomp::BroLvl_gela_HanomagPassengers(ctx); }
DECOMP_FUNC(005E47E0) { decomp::BroLvl_gela_Event2IgcStart(ctx); }
DECOMP_FUNC(005E8360) { decomp::BroLvl_gela_Event3Mortars(ctx); }
DECOMP_FUNC(005E9610) { decomp::BroLvl_gela_Event3PillboxA(ctx); }
DECOMP_FUNC(005F2970) { decomp::BroLvl_gela_DukwUnload(ctx); }
DECOMP_FUNC(005F3110) { decomp::BroLvl_gela_Event5To6Lines(ctx); }
DECOMP_FUNC(005FA3E0) { decomp::BroLvl_gela_SetCvar_ScrIface_Alloc_quick11(ctx); }
DECOMP_FUNC(005FDA30) { decomp::BroLvl_gela_GetCvarInt_FindZone_GameApi_SetFloat34AndBump_skipto(ctx); }
