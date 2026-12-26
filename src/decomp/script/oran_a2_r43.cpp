// script / ORAN mission section, agent 2 round 43: oran level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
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

// BroLvl_oran_ScrEnt_GetScriptNoteworthy_GetEntArray_event5_shelf_no_fall_trigger (004799A0): calls ScrCall_ScrEnt_GetScriptNoteworthy (2 times), the script interface's GScr_GetEntArray, the script interface's ScrEnt_GetAngles (3 times), the script interface's ScrEnt_GetOrigin, the script interface's GScr_Delete, the script interface's Ent_Set29C, ScrField_script_health_IsDefined, ScrField_script_health, the script interface's GScr_GetEntArray ("event5_shelf_no_fall_trigger"), BroLvl_prologue_Scr_WaitTillOutput2_PROLOGUE_WaitTill_45CF40, the script interface's GScr_IsTouching, ScrCall_ScrEnt_GetTarget (2 times), Scr_GetEntArray, DynArray_Resize (2 times), the script interface's GScr_LinkTo, DynArray_Resize, ScrCall_ScrEnt_GetTarget, BroLvl_prologue_DynArray_At_Resize, ScrCall_ScrEnt_GetTarget, the script interface's GScr_GetEntArray, DynArray_PushBack, the script interface's ScrEnt_GetOrigin, the script interface's GScr_GetEntArray ("event5_shelf_collision"), the script interface's GScr_RotateTo, the script interface's GScr_RotatePitch, the script interface's GScr_MoveTo (2 times), Scr_WaitTill, the script interface's GScr_PlaySound ("table_Impact"), the script interface's ScrEnt_GetAngles, the script interface's Scr_AnglesToUp, the script interface's ScrEnt_GetAngles, the script interface's Scr_AnglesToRight, DynArray_Resize (2 times), the script interface's GScr_Unlink, DynArray_Resize, Scr_StartThread_ent_u_vec_vec_ORAN, Scr_Free; in an SEH frame, its script strings released
void BroLvl_oran_ScrEnt_GetScriptNoteworthy_GetEntArray_event5_shelf_no_fall_trigger(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 004799A0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 004799A6 push 0xFFFFFFFF
    Push(c, 0x340603u);  // 004799A8 push 0x340603
    Push(c, c.eax);  // 004799AD push eax
    W32(c.fs_base, c.esp);  // 004799AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xA0u;  // 004799B5 sub esp, 0xA0
    Push(c, c.ebx);  // 004799BB push ebx
    Push(c, c.ebp);  // 004799BC push ebp
    Push(c, c.esi);  // 004799BD push esi
    Push(c, c.edi);  // 004799BE push edi
    c.eax = c.esp + 0x10u;  // 004799BF lea eax, [esp+0x10]
    Push(c, c.eax);  // 004799C3 push eax
    c.ecx = c.esp + 0xC4u;  // 004799C4 lea ecx, [esp+0xC4]
    CallAt(c, 0x0011A0D0, 0x004799D0);  // 004799CB call 0x0011A0D0
    c.ecx = R32(c.eax);  // 004799D0 mov ecx, [eax]
    c.ebp = 0u;  // 004799D2 xor ebp, ebp
    ua = c.ecx; ub = c.ebp;
    c.ecx = c.esp + 0x10u;  // 004799D6 lea ecx, [esp+0x10]
    SetLow8(c.ebx, (ua == ub) ? 1u : 0u);  // 004799DA setz bl
    CallAt(c, 0x0011D640, 0x004799E2);  // 004799DD call 0x0011D640
    if ((c.ebx & 0xFF) != 0) goto loc_0047A0D5;  // 004799E4 jnz 0x0047A0D5
    c.ecx = c.esp + 0x10u;  // 004799EA lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004799EE push ecx
    c.ecx = c.esp + 0xC4u;  // 004799EF lea ecx, [esp+0xC4]
    CallAt(c, 0x0011A0D0, 0x004799FB);  // 004799F6 call 0x0011A0D0
    Push(c, c.ebp);  // 004799FB push ebp
    Push(c, c.ebp);  // 004799FC push ebp
    Push(c, c.ebp);  // 004799FD push ebp
    Push(c, 0xD786B4Cu);  // 004799FE push 0xD786B4C
    Push(c, c.eax);  // 00479A03 push eax
    W32(c.esp + 0xCCu, c.ebp);  // 00479A04 mov [esp+0xCC], ebp
    CallAt(c, R32(0x9221C4u), 0x00479A11);  // 00479A0B call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00479A11 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00479A14 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 00479A18 mov edi, eax
    W32(c.esp + 0xB8u, 0xFFFFFFFFu);  // 00479A1A mov dword ptr [esp+0xB8], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00479A2A);  // 00479A25 call 0x0011D640
    Push(c, c.edi);  // 00479A2A push edi
    CallAt(c, R32(0x922214u), 0x00479A31);  // 00479A2B call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00479A31 add esp, 0x04
    if (c.eax == 0) goto loc_0047A0D5;  // 00479A36 jz 0x0047A0D5
    c.esi = R32(c.esp + 0xC0u);  // 00479A3C mov esi, [esp+0xC0]
    c.edx = c.esp + 0x98u;  // 00479A43 lea edx, [esp+0x98]
    Push(c, c.esi);  // 00479A4A push esi
    Push(c, c.edx);  // 00479A4B push edx
    CallAt(c, R32(0x922BA0u), 0x00479A52);  // 00479A4C call [0x00922BA0]
    c.ecx = R32(c.eax);  // 00479A52 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00479A54 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00479A57 mov eax, [eax+0x08]
    W32(c.esp + 0x30u, c.ecx);  // 00479A5A mov [esp+0x30], ecx
    c.ecx = c.esp + 0x94u;  // 00479A5E lea ecx, [esp+0x94]
    Push(c, c.esi);  // 00479A65 push esi
    Push(c, c.ecx);  // 00479A66 push ecx
    W32(c.esp + 0x3Cu, c.edx);  // 00479A67 mov [esp+0x3C], edx
    W32(c.esp + 0x40u, c.eax);  // 00479A6B mov [esp+0x40], eax
    CallAt(c, R32(0x922BA0u), 0x00479A75);  // 00479A6F call [0x00922BA0]
    c.edx = R32(c.eax);  // 00479A75 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 00479A77 mov ecx, [eax+0x04]
    W32(c.esp + 0x54u, c.edx);  // 00479A7A mov [esp+0x54], edx
    c.edx = R32(c.eax + 0x8u);  // 00479A7E mov edx, [eax+0x08]
    c.eax = c.esp + 0x84u;  // 00479A81 lea eax, [esp+0x84]
    Push(c, c.edi);  // 00479A88 push edi
    Push(c, c.eax);  // 00479A89 push eax
    W32(c.esp + 0x60u, c.ecx);  // 00479A8A mov [esp+0x60], ecx
    W32(c.esp + 0x64u, c.edx);  // 00479A8E mov [esp+0x64], edx
    CallAt(c, R32(0x922BA0u), 0x00479A98);  // 00479A92 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 00479A98 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00479A9A mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00479A9D mov eax, [eax+0x08]
    LoadSS(c, 3, R32(c.esp + 0x48u));  // 00479AA0 movss xmm3, dword ptr [esp+0x48]
    W32(c.esp + 0x70u, c.eax);  // 00479AA6 mov [esp+0x70], eax
    LoadSS(c, 1, R32(c.esp + 0x70u));  // 00479AAA movss xmm1, dword ptr [esp+0x70]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x64u);  // 00479AB0 subss xmm1, [esp+0x64]
    W32(c.esp + 0x68u, c.ecx);  // 00479AB6 mov [esp+0x68], ecx
    LoadSS(c, 0, R32(c.esp + 0x68u));  // 00479ABA movss xmm0, dword ptr [esp+0x68]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x5Cu);  // 00479AC0 subss xmm0, [esp+0x5C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x40u));  // 00479AC6 addss xmm0, [esp+0x40]
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 00479ACC addss xmm3, xmm1
    LoadSS(c, 1, R32(c.esp + 0x44u));  // 00479AD0 movss xmm1, dword ptr [esp+0x44]
    W32(c.esp + 0x6Cu, c.edx);  // 00479AD6 mov [esp+0x6C], edx
    LoadSS(c, 2, R32(c.esp + 0x6Cu));  // 00479ADA movss xmm2, dword ptr [esp+0x6C]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x60u);  // 00479AE0 subss xmm2, [esp+0x60]
    c.ecx = c.esp + 0x8Cu;  // 00479AE6 lea ecx, [esp+0x8C]
    Push(c, c.edi);  // 00479AED push edi
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 00479AEE addss xmm1, xmm2
    Push(c, c.ecx);  // 00479AF2 push ecx
    W32(c.esp + 0xA0u, c.xmm[0].u[0]);  // 00479AF3 movss [esp+0xA0], xmm0
    W32(c.esp + 0xA4u, c.xmm[1].u[0]);  // 00479AFC movss [esp+0xA4], xmm1
    W32(c.esp + 0xA8u, c.xmm[3].u[0]);  // 00479B05 movss [esp+0xA8], xmm3
    CallAt(c, R32(0x922B20u), 0x00479B14);  // 00479B0E call [0x00922B20]
    c.edx = R32(c.eax);  // 00479B14 mov edx, [eax]
    W32(c.esp + 0x7Cu, c.edx);  // 00479B16 mov [esp+0x7C], edx
    c.ecx = R32(c.eax + 0x4u);  // 00479B1A mov ecx, [eax+0x04]
    W32(c.esp + 0x80u, c.ecx);  // 00479B1D mov [esp+0x80], ecx
    c.edx = R32(c.eax + 0x8u);  // 00479B24 mov edx, [eax+0x08]
    Push(c, c.edi);  // 00479B27 push edi
    W32(c.esp + 0x88u, c.edx);  // 00479B28 mov [esp+0x88], edx
    CallAt(c, R32(0x922540u), 0x00479B35);  // 00479B2F call [0x00922540]
    Push(c, 0x1u);  // 00479B35 push 0x01
    Push(c, c.esi);  // 00479B37 push esi
    CallAt(c, R32(0x92255Cu), 0x00479B3E);  // 00479B38 call [0x0092255C]
    c.esp = c.esp + 0x28u;  // 00479B3E add esp, 0x28
    c.eax = c.esp;  // 00479B41 mov eax, esp
    W32(c.eax, c.esi);  // 00479B43 mov [eax], esi
    c.eax = c.esp + 0x47u;  // 00479B45 lea eax, [esp+0x47]
    W32(c.esp + 0x28u, c.esp);  // 00479B49 mov [esp+0x28], esp
    Push(c, c.eax);  // 00479B4D push eax
    c.edi = 0x1u;  // 00479B4E mov edi, 0x01
    CallAt(c, 0x00196780, 0x00479B58);  // 00479B53 call 0x00196780
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00479B58 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 00479B5A add esp, 0x08
    if ((c.ecx & 0xFF) != 0) {  // 00479B5F jz 0x00479B74
        Push(c, c.ecx);  // 00479B61 push ecx
        c.eax = c.esp;  // 00479B62 mov eax, esp
        W32(c.esp + 0x28u, c.esp);  // 00479B64 mov [esp+0x28], esp
        W32(c.eax, c.esi);  // 00479B68 mov [eax], esi
        CallAt(c, 0x00196740, 0x00479B6F);  // 00479B6A call 0x00196740
        c.edi = R32(c.eax);  // 00479B6F mov edi, [eax]
        c.esp = c.esp + 0x4u;  // 00479B71 add esp, 0x04
    }
    Push(c, 0x7FA1DCu);  // 00479B74 push 0x7FA1DC
    c.ecx = c.esp + 0x14u;  // 00479B79 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00479B82);  // 00479B7D call 0x0011EB50
    Push(c, c.ebp);  // 00479B82 push ebp
    Push(c, c.ebp);  // 00479B83 push ebp
    Push(c, c.ebp);  // 00479B84 push ebp
    c.ecx = c.esp + 0x1Cu;  // 00479B85 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00479B89 push 0xD786B4C
    Push(c, c.ecx);  // 00479B8E push ecx
    W32(c.esp + 0xCCu, 0x1u);  // 00479B8F mov dword ptr [esp+0xCC], 0x01
    CallAt(c, R32(0x9221C4u), 0x00479BA0);  // 00479B9A call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00479BA0 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00479BA3 lea ecx, [esp+0x10]
    c.ebx = c.eax;  // 00479BA7 mov ebx, eax
    W32(c.esp + 0xB8u, 0xFFFFFFFFu);  // 00479BA9 mov dword ptr [esp+0xB8], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00479BB9);  // 00479BB4 call 0x0011D640
    c.edx = R32(0x922EC0u);  // 00479BB9 mov edx, [0x00922EC0]
    c.eax = 0u;  // 00479BBF xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) > int32_t(c.ebp)) ? 1u : 0u);  // 00479BC3 setnle al
    W32(c.esp + 0x10u, c.edx);  // 00479BC6 mov [esp+0x10], edx
    W32(c.esp + 0x20u, c.ebp);  // 00479BCA mov [esp+0x20], ebp
    if (c.eax == c.ebp) goto loc_00479C1C;  // 00479BD0 jz 0x00479C1C
    c.ebp = 0xCE270885u;  // 00479BD2 mov ebp, 0xCE270885
loc_00479BD7:
    c.eax = c.esp + 0x20u;  // 00479BD7 lea eax, [esp+0x20]
    Push(c, c.eax);  // 00479BDB push eax
    c.ecx = c.esp + 0x14u;  // 00479BDC lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00479BE0 push ecx
    Push(c, c.ebp);  // 00479BE1 push ebp
    Push(c, c.ecx);  // 00479BE2 push ecx
    c.eax = c.esp;  // 00479BE3 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 00479BE5 mov [esp+0x34], esp
    W32(c.eax, c.esi);  // 00479BE9 mov [eax], esi
    CallAt(c, 0x0045CF40, 0x00479BF0);  // 00479BEB call 0x0045CF40
    c.edx = R32(0x921D04u);  // 00479BF0 mov edx, [0x00921D04]
    c.eax = R32(c.edx + 0x7F8u);  // 00479BF6 mov eax, [edx+0x7F8]
    Push(c, c.eax);  // 00479BFC push eax
    Push(c, c.ebx);  // 00479BFD push ebx
    CallAt(c, R32(0x922530u), 0x00479C04);  // 00479BFE call [0x00922530]
    c.esp = c.esp + 0x18u;  // 00479C04 add esp, 0x18
    if ((c.eax & 0xFF) == 0) {  // 00479C09 jnz 0x00479C0F
        c.edi = c.edi - R32(c.esp + 0x10u);  // 00479C0B sub edi, [esp+0x10]
    }
    c.eax = 0u;  // 00479C0F xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) > 0) ? 1u : 0u);  // 00479C13 setnle al
    if (c.eax != 0) goto loc_00479BD7;  // 00479C18 jnz 0x00479BD7
    c.ebp = 0u;  // 00479C1A xor ebp, ebp
loc_00479C1C:
    W32(c.esp + 0x14u, c.ebp);  // 00479C1C mov [esp+0x14], ebp
    W32(c.esp + 0x18u, c.ebp);  // 00479C20 mov [esp+0x18], ebp
    W32(c.esp + 0x1Cu, c.ebp);  // 00479C24 mov [esp+0x1C], ebp
    c.eax = c.esp + 0x20u;  // 00479C28 lea eax, [esp+0x20]
    Push(c, c.eax);  // 00479C2C push eax
    c.ecx = c.esp + 0xC4u;  // 00479C2D lea ecx, [esp+0xC4]
    W32(c.esp + 0xBCu, 0x2u);  // 00479C34 mov dword ptr [esp+0xBC], 0x02
    CallAt(c, 0x00119E50, 0x00479C44);  // 00479C3F call 0x00119E50
    ua = R32(c.eax); ub = c.ebp;
    c.ecx = c.esp + 0x20u;  // 00479C46 lea ecx, [esp+0x20]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 00479C4A setnz bl
    CallAt(c, 0x0011D640, 0x00479C52);  // 00479C4D call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_00479DD0;  // 00479C54 jz 0x00479DD0
    c.ecx = c.esp + 0x20u;  // 00479C5A lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00479C5E push ecx
    c.ecx = c.esp + 0xC4u;  // 00479C5F lea ecx, [esp+0xC4]
    CallAt(c, 0x00119E50, 0x00479C6B);  // 00479C66 call 0x00119E50
    Push(c, c.ebp);  // 00479C6B push ebp
    c.edx = c.esp + 0x18u;  // 00479C6C lea edx, [esp+0x18]
    Push(c, c.edx);  // 00479C70 push edx
    c.ecx = 0xD786B4Cu;  // 00479C71 mov ecx, 0xD786B4C
    Push(c, c.ecx);  // 00479C76 push ecx
    Push(c, c.eax);  // 00479C77 push eax
    W8(c.esp + 0xC8u, uint8_t(0x3u));  // 00479C78 mov byte ptr [esp+0xC8], 0x03
    CallAt(c, 0x0011F5D0, 0x00479C85);  // 00479C80 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00479C85 add esp, 0x10
    c.ecx = c.esp + 0x20u;  // 00479C88 lea ecx, [esp+0x20]
    W8(c.esp + 0xB8u, uint8_t(0x2u));  // 00479C8C mov byte ptr [esp+0xB8], 0x02
    CallAt(c, 0x0011D640, 0x00479C99);  // 00479C94 call 0x0011D640
    c.ecx = R32(c.esp + 0x1Cu);  // 00479C99 mov ecx, [esp+0x1C]
    c.eax = 0u;  // 00479C9D xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 00479CA1 setnle al
    if (c.eax == c.ebp) goto loc_00479DD0;  // 00479CA6 jz 0x00479DD0
    c.edi = 0x1u;  // 00479CAC mov edi, 0x01
loc_00479CB1:
    c.ebx = c.edi - 0x1u;  // 00479CB1 lea ebx, [edi-0x01]
    if (c.ebx < c.ecx) {  // 00479CB6 jnb 0x00479CC0
        c.eax = R32(c.esp + 0x14u);  // 00479CB8 mov eax, [esp+0x14]
        c.eax = c.eax + c.ebp;  // 00479CBC add eax, ebp
        goto loc_00479CD5;  // 00479CBE jmp 0x00479CD5
    }
    c.ecx = c.edi + 0x3u;  // 00479CC0 lea ecx, [edi+0x03]
    Push(c, c.ecx);  // 00479CC3 push ecx
    Push(c, c.edi);  // 00479CC4 push edi
    c.ecx = c.esp + 0x1Cu;  // 00479CC5 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x00479CCE);  // 00479CC9 call 0x00015A90
    c.edx = R32(c.esp + 0x14u);  // 00479CCE mov edx, [esp+0x14]
    c.eax = c.edx + c.ebp * 1;  // 00479CD2 lea eax, [edx+ebp*1]
loc_00479CD5:
    c.eax = R32(c.eax);  // 00479CD5 mov eax, [eax]
    Push(c, c.eax);  // 00479CD7 push eax
    CallAt(c, R32(0x922214u), 0x00479CDE);  // 00479CD8 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00479CDE add esp, 0x04
    if (c.eax == 0) goto loc_00479DB4;  // 00479CE3 jz 0x00479DB4
    if (c.ebx < R32(c.esp + 0x1Cu)) {  // 00479CED jnb 0x00479CF8
        c.ecx = R32(c.esp + 0x14u);  // 00479CEF mov ecx, [esp+0x14]
        c.eax = c.ecx + c.ebp * 1;  // 00479CF3 lea eax, [ecx+ebp*1]
        goto loc_00479D0C;  // 00479CF6 jmp 0x00479D0C
    }
    c.edx = c.edi + 0x3u;  // 00479CF8 lea edx, [edi+0x03]
    Push(c, c.edx);  // 00479CFB push edx
    Push(c, c.edi);  // 00479CFC push edi
    c.ecx = c.esp + 0x1Cu;  // 00479CFD lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x00479D06);  // 00479D01 call 0x00015A90
    c.eax = R32(c.esp + 0x14u);  // 00479D06 mov eax, [esp+0x14]
    c.eax = c.eax + c.ebp;  // 00479D0A add eax, ebp
loc_00479D0C:
    c.eax = R32(c.eax);  // 00479D0C mov eax, [eax]
    Push(c, c.esi);  // 00479D0E push esi
    Push(c, c.eax);  // 00479D0F push eax
    CallAt(c, R32(0x9224FCu), 0x00479D16);  // 00479D10 call [0x009224FC]
    c.eax = R32(c.esp + 0x24u);  // 00479D16 mov eax, [esp+0x24]
    c.esp = c.esp + 0x8u;  // 00479D1A add esp, 0x08
    if (c.ebx < c.eax) {  // 00479D1F jnb 0x00479D29
        c.ecx = R32(c.esp + 0x14u);  // 00479D21 mov ecx, [esp+0x14]
        c.ecx = c.ecx + c.ebp;  // 00479D25 add ecx, ebp
        goto loc_00479D3E;  // 00479D27 jmp 0x00479D3E
    }
    c.edx = c.edi + 0x3u;  // 00479D29 lea edx, [edi+0x03]
    Push(c, c.edx);  // 00479D2C push edx
    Push(c, c.edi);  // 00479D2D push edi
    c.ecx = c.esp + 0x1Cu;  // 00479D2E lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x00479D37);  // 00479D32 call 0x00015A90
    c.eax = R32(c.esp + 0x14u);  // 00479D37 mov eax, [esp+0x14]
    c.ecx = c.eax + c.ebp * 1;  // 00479D3B lea ecx, [eax+ebp*1]
loc_00479D3E:
    c.edx = c.esp + 0x20u;  // 00479D3E lea edx, [esp+0x20]
    Push(c, c.edx);  // 00479D42 push edx
    CallAt(c, 0x00119E50, 0x00479D48);  // 00479D43 call 0x00119E50
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x20u;  // 00479D4B lea ecx, [esp+0x20]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 00479D4F setnz bl
    CallAt(c, 0x0011D640, 0x00479D57);  // 00479D52 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_00479DB4;  // 00479D59 jz 0x00479DB4
    c.eax = c.esp + 0x24u;  // 00479D5B lea eax, [esp+0x24]
    Push(c, c.eax);  // 00479D5F push eax
    c.eax = c.edi - 0x1u;  // 00479D60 lea eax, [edi-0x01]
    Push(c, c.eax);  // 00479D63 push eax
    c.ecx = c.esp + 0x1Cu;  // 00479D64 lea ecx, [esp+0x1C]
    CallAt(c, 0x0045CB70, 0x00479D6D);  // 00479D68 call 0x0045CB70
    c.ecx = c.eax;  // 00479D6D mov ecx, eax
    CallAt(c, 0x00119E50, 0x00479D74);  // 00479D6F call 0x00119E50
    Push(c, 0x0u);  // 00479D74 push 0x00
    Push(c, 0x0u);  // 00479D76 push 0x00
    Push(c, 0x0u);  // 00479D78 push 0x00
    Push(c, 0xD786B4Cu);  // 00479D7A push 0xD786B4C
    Push(c, c.eax);  // 00479D7F push eax
    W8(c.esp + 0xCCu, uint8_t(0x4u));  // 00479D80 mov byte ptr [esp+0xCC], 0x04
    CallAt(c, R32(0x9221C4u), 0x00479D8E);  // 00479D88 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00479D8E add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00479D91 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00479D95 push ecx
    c.ecx = c.esp + 0x18u;  // 00479D96 lea ecx, [esp+0x18]
    W32(c.esp + 0x14u, c.eax);  // 00479D9A mov [esp+0x14], eax
    CallAt(c, 0x00015B50, 0x00479DA3);  // 00479D9E call 0x00015B50
    c.ecx = c.esp + 0x24u;  // 00479DA3 lea ecx, [esp+0x24]
    W8(c.esp + 0xB8u, uint8_t(0x2u));  // 00479DA7 mov byte ptr [esp+0xB8], 0x02
    CallAt(c, 0x0011D640, 0x00479DB4);  // 00479DAF call 0x0011D640
loc_00479DB4:
    c.ecx = R32(c.esp + 0x1Cu);  // 00479DB4 mov ecx, [esp+0x1C]
    c.edi = c.edi + 1u;  // 00479DB8 inc edi
    c.eax = 0u;  // 00479DB9 xor eax, eax
    c.ebp = c.ebp + 0x4u;  // 00479DBB add ebp, 0x04
    c.edx = c.edi - 0x1u;  // 00479DBE lea edx, [edi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 00479DC3 setl al
    if (c.eax != 0) goto loc_00479CB1;  // 00479DC8 jnz 0x00479CB1
    c.ebp = 0u;  // 00479DCE xor ebp, ebp
loc_00479DD0:
    c.eax = c.esp + 0x74u;  // 00479DD0 lea eax, [esp+0x74]
    Push(c, c.esi);  // 00479DD4 push esi
    Push(c, c.eax);  // 00479DD5 push eax
    CallAt(c, R32(0x922B20u), 0x00479DDC);  // 00479DD6 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00479DDC mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00479DDE mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00479DE1 mov eax, [eax+0x08]
    c.esp = c.esp + 0x8u;  // 00479DE4 add esp, 0x08
    W32(c.esp + 0x28u, c.ecx);  // 00479DE7 mov [esp+0x28], ecx
    W32(c.esp + 0x30u, c.eax);  // 00479DEB mov [esp+0x30], eax
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 00479DEF movss xmm0, dword ptr [esp+0x30]
    Push(c, 0x7FA1C4u);  // 00479DF5 push 0x7FA1C4
    c.ecx = c.esp + 0x14u;  // 00479DFA lea ecx, [esp+0x14]
    W32(c.esp + 0x30u, c.edx);  // 00479DFE mov [esp+0x30], edx
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00479E02 movss [esp+0x28], xmm0
    CallAt(c, 0x0011EB50, 0x00479E0D);  // 00479E08 call 0x0011EB50
    Push(c, c.ebp);  // 00479E0D push ebp
    Push(c, c.ebp);  // 00479E0E push ebp
    Push(c, c.ebp);  // 00479E0F push ebp
    c.ecx = c.esp + 0x1Cu;  // 00479E10 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00479E14 push 0xD786B4C
    Push(c, c.ecx);  // 00479E19 push ecx
    W8(c.esp + 0xCCu, uint8_t(0x5u));  // 00479E1A mov byte ptr [esp+0xCC], 0x05
    CallAt(c, R32(0x9221C4u), 0x00479E28);  // 00479E22 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00479E28 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00479E2B lea ecx, [esp+0x10]
    c.edi = c.eax;  // 00479E2F mov edi, eax
    W8(c.esp + 0xB8u, uint8_t(0x2u));  // 00479E31 mov byte ptr [esp+0xB8], 0x02
    CallAt(c, 0x0011D640, 0x00479E3E);  // 00479E39 call 0x0011D640
    Push(c, c.ebp);  // 00479E3E push ebp
    Push(c, 0x3E4CCCCDu);  // 00479E3F push 0x3E4CCCCD
    Push(c, 0x3ECCCCCDu);  // 00479E44 push 0x3ECCCCCD
    c.edx = c.esp + 0x8Cu;  // 00479E49 lea edx, [esp+0x8C]
    Push(c, c.edx);  // 00479E50 push edx
    Push(c, c.esi);  // 00479E51 push esi
    CallAt(c, R32(0x9227A8u), 0x00479E58);  // 00479E52 call [0x009227A8]
    Push(c, c.ebp);  // 00479E58 push ebp
    Push(c, 0x3E4CCCCDu);  // 00479E59 push 0x3E4CCCCD
    Push(c, 0x3ECCCCCDu);  // 00479E5E push 0x3ECCCCCD
    Push(c, 0x42B40000u);  // 00479E63 push 0x42B40000
    Push(c, c.edi);  // 00479E68 push edi
    CallAt(c, R32(0x9227ACu), 0x00479E6F);  // 00479E69 call [0x009227AC]
    Push(c, c.ebp);  // 00479E6F push ebp
    Push(c, 0x3E4CCCCDu);  // 00479E70 push 0x3E4CCCCD
    Push(c, 0x3ECCCCCDu);  // 00479E75 push 0x3ECCCCCD
    c.eax = c.esp + 0x90u;  // 00479E7A lea eax, [esp+0x90]
    Push(c, c.eax);  // 00479E81 push eax
    Push(c, c.esi);  // 00479E82 push esi
    CallAt(c, R32(0x922794u), 0x00479E89);  // 00479E83 call [0x00922794]
    Push(c, c.ebp);  // 00479E89 push ebp
    Push(c, 0x3E4CCCCDu);  // 00479E8A push 0x3E4CCCCD
    Push(c, 0x3ECCCCCDu);  // 00479E8F push 0x3ECCCCCD
    c.ecx = c.esp + 0xA4u;  // 00479E94 lea ecx, [esp+0xA4]
    Push(c, c.ecx);  // 00479E9B push ecx
    Push(c, c.edi);  // 00479E9C push edi
    CallAt(c, R32(0x922794u), 0x00479EA3);  // 00479E9D call [0x00922794]
    c.esp = c.esp + 0x50u;  // 00479EA3 add esp, 0x50
    c.eax = 0xAE6D9D1Du;  // 00479EA6 mov eax, 0xAE6D9D1D
    Push(c, c.eax);  // 00479EAB push eax
    Push(c, c.ecx);  // 00479EAC push ecx
    c.eax = c.esp;  // 00479EAD mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00479EAF mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 00479EB3 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00479EBA);  // 00479EB5 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00479EBA add esp, 0x08
    Push(c, 0x7F92D8u);  // 00479EBD push 0x7F92D8
    c.ecx = c.esp + 0x14u;  // 00479EC2 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00479ECB);  // 00479EC6 call 0x0011EB50
    Push(c, c.ebp);  // 00479ECB push ebp
    Push(c, c.ebp);  // 00479ECC push ebp
    Push(c, c.ebp);  // 00479ECD push ebp
    c.edx = c.esp + 0x1Cu;  // 00479ECE lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00479ED2 push edx
    Push(c, c.esi);  // 00479ED3 push esi
    W8(c.esp + 0xCCu, uint8_t(0x6u));  // 00479ED4 mov byte ptr [esp+0xCC], 0x06
    CallAt(c, R32(0x9221DCu), 0x00479EE2);  // 00479EDC call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00479EE2 add esp, 0x14
    W8(c.esp + 0xB8u, uint8_t(0x2u));  // 00479EE5 mov byte ptr [esp+0xB8], 0x02
    c.ecx = c.esp + 0x10u;  // 00479EED lea ecx, [esp+0x10]
    CallAt(c, 0x0011D640, 0x00479EF6);  // 00479EF1 call 0x0011D640
    c.eax = c.esp + 0x74u;  // 00479EF6 lea eax, [esp+0x74]
    Push(c, c.esi);  // 00479EFA push esi
    Push(c, c.eax);  // 00479EFB push eax
    CallAt(c, R32(0x922BA0u), 0x00479F02);  // 00479EFC call [0x00922BA0]
    c.ecx = R32(c.eax);  // 00479F02 mov ecx, [eax]
    LoadSS(c, 0, R32(0x922EB8u));  // 00479F04 movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x30u, c.ecx);  // 00479F0C mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x4u);  // 00479F10 mov edx, [eax+0x04]
    W32(c.esp + 0x34u, c.edx);  // 00479F13 mov [esp+0x34], edx
    c.eax = R32(c.eax + 0x8u);  // 00479F17 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x30u;  // 00479F1A lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 00479F1E push ecx
    c.edx = c.esp + 0x40u;  // 00479F1F lea edx, [esp+0x40]
    Push(c, c.edx);  // 00479F23 push edx
    W32(c.esp + 0x40u, c.eax);  // 00479F24 mov [esp+0x40], eax
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00479F28 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00479F2E movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 00479F34 movss [esp+0x4C], xmm0
    CallAt(c, R32(0x922288u), 0x00479F40);  // 00479F3A call [0x00922288]
    c.eax = R32(c.esp + 0x44u);  // 00479F40 mov eax, [esp+0x44]
    c.ecx = R32(c.esp + 0x48u);  // 00479F44 mov ecx, [esp+0x48]
    c.edx = R32(c.esp + 0x4Cu);  // 00479F48 mov edx, [esp+0x4C]
    W32(c.esp + 0x54u, c.eax);  // 00479F4C mov [esp+0x54], eax
    c.eax = c.esp + 0xB4u;  // 00479F50 lea eax, [esp+0xB4]
    Push(c, c.esi);  // 00479F57 push esi
    Push(c, c.eax);  // 00479F58 push eax
    W32(c.esp + 0x60u, c.ecx);  // 00479F59 mov [esp+0x60], ecx
    W32(c.esp + 0x64u, c.edx);  // 00479F5D mov [esp+0x64], edx
    CallAt(c, R32(0x922BA0u), 0x00479F67);  // 00479F61 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 00479F67 mov ecx, [eax]
    LoadSS(c, 0, R32(0x922EB8u));  // 00479F69 movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x80u, c.ecx);  // 00479F71 mov [esp+0x80], ecx
    c.edx = R32(c.eax + 0x4u);  // 00479F78 mov edx, [eax+0x04]
    W32(c.esp + 0x84u, c.edx);  // 00479F7B mov [esp+0x84], edx
    c.eax = R32(c.eax + 0x8u);  // 00479F82 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x80u;  // 00479F85 lea ecx, [esp+0x80]
    Push(c, c.ecx);  // 00479F8C push ecx
    c.edx = c.esp + 0x50u;  // 00479F8D lea edx, [esp+0x50]
    Push(c, c.edx);  // 00479F91 push edx
    W32(c.esp + 0x90u, c.eax);  // 00479F92 mov [esp+0x90], eax
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 00479F99 movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 00479F9F movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 00479FA5 movss [esp+0x5C], xmm0
    CallAt(c, R32(0x92228Cu), 0x00479FB1);  // 00479FAB call [0x0092228C]
    c.eax = R32(c.esp + 0x54u);  // 00479FB1 mov eax, [esp+0x54]
    c.ecx = R32(c.esp + 0x58u);  // 00479FB5 mov ecx, [esp+0x58]
    c.edx = R32(c.esp + 0x5Cu);  // 00479FB9 mov edx, [esp+0x5C]
    W32(c.esp + 0x48u, c.eax);  // 00479FBD mov [esp+0x48], eax
    c.eax = R32(c.esp + 0x3Cu);  // 00479FC1 mov eax, [esp+0x3C]
    W32(c.esp + 0x4Cu, c.ecx);  // 00479FC5 mov [esp+0x4C], ecx
    c.ecx = 0u;  // 00479FC9 xor ecx, ecx
    c.esp = c.esp + 0x20u;  // 00479FCB add esp, 0x20
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebp)) ? 1u : 0u);  // 00479FD0 setnle cl
    W32(c.esp + 0x30u, c.edx);  // 00479FD3 mov [esp+0x30], edx
    if (c.ecx == c.ebp) goto loc_0047A0B9;  // 00479FD9 jz 0x0047A0B9
    c.edi = 0u;  // 00479FDF xor edi, edi
    c.esi = 0x1u;  // 00479FE1 mov esi, 0x01
loc_00479FE6:
    c.ebx = c.esi - 0x1u;  // 00479FE6 lea ebx, [esi-0x01]
    if (c.ebx < c.eax) {  // 00479FEB jnb 0x00479FF5
        c.eax = R32(c.esp + 0x14u);  // 00479FED mov eax, [esp+0x14]
        c.eax = c.eax + c.edi;  // 00479FF1 add eax, edi
        goto loc_0047A00A;  // 00479FF3 jmp 0x0047A00A
    }
    c.ecx = c.esi + 0x3u;  // 00479FF5 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00479FF8 push ecx
    Push(c, c.esi);  // 00479FF9 push esi
    c.ecx = c.esp + 0x1Cu;  // 00479FFA lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x0047A003);  // 00479FFE call 0x00015A90
    c.edx = R32(c.esp + 0x14u);  // 0047A003 mov edx, [esp+0x14]
    c.eax = c.edi + c.edx * 1;  // 0047A007 lea eax, [edi+edx*1]
loc_0047A00A:
    c.eax = R32(c.eax);  // 0047A00A mov eax, [eax]
    Push(c, c.eax);  // 0047A00C push eax
    CallAt(c, R32(0x922214u), 0x0047A013);  // 0047A00D call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0047A013 add esp, 0x04
    if (c.eax == 0) goto loc_0047A09D;  // 0047A018 jz 0x0047A09D
    if (c.ebx < R32(c.esp + 0x1Cu)) {  // 0047A022 jnb 0x0047A02D
        c.ecx = R32(c.esp + 0x14u);  // 0047A024 mov ecx, [esp+0x14]
        c.eax = c.edi + c.ecx * 1;  // 0047A028 lea eax, [edi+ecx*1]
        goto loc_0047A041;  // 0047A02B jmp 0x0047A041
    }
    c.edx = c.esi + 0x3u;  // 0047A02D lea edx, [esi+0x03]
    Push(c, c.edx);  // 0047A030 push edx
    Push(c, c.esi);  // 0047A031 push esi
    c.ecx = c.esp + 0x1Cu;  // 0047A032 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x0047A03B);  // 0047A036 call 0x00015A90
    c.eax = R32(c.esp + 0x14u);  // 0047A03B mov eax, [esp+0x14]
    c.eax = c.eax + c.edi;  // 0047A03F add eax, edi
loc_0047A041:
    c.eax = R32(c.eax);  // 0047A041 mov eax, [eax]
    Push(c, c.eax);  // 0047A043 push eax
    CallAt(c, R32(0x92250Cu), 0x0047A04A);  // 0047A044 call [0x0092250C]
    c.eax = R32(c.esp + 0x20u);  // 0047A04A mov eax, [esp+0x20]
    c.esp = c.esp + 0x4u;  // 0047A04E add esp, 0x04
    if (c.ebx < c.eax) {  // 0047A053 jnb 0x0047A05E
        c.ecx = R32(c.esp + 0x14u);  // 0047A055 mov ecx, [esp+0x14]
        c.eax = c.edi + c.ecx * 1;  // 0047A059 lea eax, [edi+ecx*1]
        goto loc_0047A072;  // 0047A05C jmp 0x0047A072
    }
    c.edx = c.esi + 0x3u;  // 0047A05E lea edx, [esi+0x03]
    Push(c, c.edx);  // 0047A061 push edx
    Push(c, c.esi);  // 0047A062 push esi
    c.ecx = c.esp + 0x1Cu;  // 0047A063 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x0047A06C);  // 0047A067 call 0x00015A90
    c.eax = R32(c.esp + 0x14u);  // 0047A06C mov eax, [esp+0x14]
    c.eax = c.eax + c.edi;  // 0047A070 add eax, edi
loc_0047A072:
    c.ecx = c.esp + 0x28u;  // 0047A072 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0047A076 push ecx
    c.edx = c.esp + 0x48u;  // 0047A077 lea edx, [esp+0x48]
    Push(c, c.edx);  // 0047A07B push edx
    c.edx = R32(c.eax);  // 0047A07C mov edx, [eax]
    c.ecx = c.esp + 0x2Cu;  // 0047A07E lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0047A082 push ecx
    Push(c, c.ecx);  // 0047A083 push ecx
    c.ecx = c.esp;  // 0047A084 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0047A086 mov [esp+0x30], esp
    Push(c, 0x466570u);  // 0047A08A push 0x466570
    Push(c, c.ebp);  // 0047A08F push ebp
    Push(c, c.ebp);  // 0047A090 push ebp
    Push(c, c.ebp);  // 0047A091 push ebp
    Push(c, c.ebp);  // 0047A092 push ebp
    W32(c.ecx, c.edx);  // 0047A093 mov [ecx], edx
    CallAt(c, 0x004B0CD0, 0x0047A09A);  // 0047A095 call 0x004B0CD0
    c.esp = c.esp + 0x24u;  // 0047A09A add esp, 0x24
loc_0047A09D:
    c.eax = R32(c.esp + 0x1Cu);  // 0047A09D mov eax, [esp+0x1C]
    c.esi = c.esi + 1u;  // 0047A0A1 inc esi
    c.edx = 0u;  // 0047A0A2 xor edx, edx
    c.ecx = c.esi - 0x1u;  // 0047A0A4 lea ecx, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 0047A0A7 add edi, 0x04
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 0047A0AC setl dl
    c.ecx = c.edx;  // 0047A0AF mov ecx, edx
    if (c.ecx != c.ebp) goto loc_00479FE6;  // 0047A0B3 jnz 0x00479FE6
loc_0047A0B9:
    c.eax = R32(c.esp + 0x14u);  // 0047A0B9 mov eax, [esp+0x14]
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0xB8u, 0xFFFFFFFFu);  // 0047A0BF mov dword ptr [esp+0xB8], 0xFFFFFFFF
    if (ua == ub) goto loc_0047A0D5;  // 0047A0CA jz 0x0047A0D5
    Push(c, c.eax);  // 0047A0CC push eax
    CallAt(c, 0x002F5E10, 0x0047A0D2);  // 0047A0CD call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0047A0D2 add esp, 0x04
loc_0047A0D5:
    c.ecx = R32(c.esp + 0xB0u);  // 0047A0D5 mov ecx, [esp+0xB0]
    c.edi = Pop(c);  // 0047A0DC pop edi
    c.esi = Pop(c);  // 0047A0DD pop esi
    c.ebp = Pop(c);  // 0047A0DE pop ebp
    W32(c.fs_base, c.ecx);  // 0047A0DF mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0047A0E6 pop ebx
    c.esp = c.esp + 0xACu;  // 0047A0E7 add esp, 0xAC
    return Ret(c);  // 0047A0ED ret
}

// BroLvl_oran_SoldierOpenDoor (004906C0): calls ScrCall_ScrEnt_GetAnimname, ScrIface_Jump9E8, ScriptKeyTable_GetString, the script interface's ScrEnt_SetAnimname ("soldier"), the script interface's Scr_RandomInt, BroLvl_oran_RunWithOneEntryArray, BroLvl_oran_DynArray_Resize_PtrVector_Assign_PROLOGUE_45C270, BroLvl_oran_RunWithOneEntryArray, Scr_StartThread_ent_str_f_f_ORAN, Scr_HashName ("kick"), Scr_HashName ("single_anim"), Scr_WaitTillArgs, the script interface's Scr_QueueNotify, ScrIface_Jump9E8, ScriptKeyTable_GetString, the script interface's ScrEnt_SetAnimname, the script interface's Ent_RotateYaw, ScrCall_ScrEnt_GetTargetname, Scr_HashScriptString, PtrMap_Index_ORAN (2 times), ScrCall_ScrEnt_GetTarget, the script interface's GScr_GetEntArray, the script interface's GScr_PlaySound ("Door_Kick_wood"), the script interface's Ent_RotateYaw, ScrCall_ScrEnt_GetTargetname, Scr_HashScriptString, PtrMap_Index_ORAN (2 times), ScrCall_ScrEnt_GetTarget, the script interface's GScr_GetEntArray, the script interface's GScr_PlaySound ("Door_Kick_wood"), the script interface's GScr_PlaySound, ScrWait_NotifyName ("rotatedone"), the script interface's GScr_ConnectPaths (2 times), ScrWait_NotifyName ("rotatedone") (2 times), the script interface's GScr_ConnectPaths, the script interface's GScr_Delete (2 times) (notify hashes 0xFFFFFFFF, 0x555635D6, 0xA2DE892D); in an SEH frame, its script strings released
void BroLvl_oran_SoldierOpenDoor(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 004906C0 push 0xFFFFFFFF
    Push(c, 0x3418B3u);  // 004906C2 push 0x3418B3
    c.eax = R32(c.fs_base);  // 004906C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004906CD push eax
    W32(c.fs_base, c.esp);  // 004906CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 004906D5 sub esp, 0x08
    Push(c, c.ebx);  // 004906D8 push ebx
    Push(c, c.ebp);  // 004906D9 push ebp
    Push(c, c.esi);  // 004906DA push esi
    Push(c, c.edi);  // 004906DB push edi
    c.eax = c.esp + 0x14u;  // 004906DC lea eax, [esp+0x14]
    Push(c, c.eax);  // 004906E0 push eax
    c.ecx = c.esp + 0x2Cu;  // 004906E1 lea ecx, [esp+0x2C]
    CallAt(c, 0x0011A170, 0x004906EA);  // 004906E5 call 0x0011A170
    c.esi = R32(c.esp + 0x28u);  // 004906EA mov esi, [esp+0x28]
    Push(c, c.eax);  // 004906EE push eax
    c.ebx = 0u;  // 004906EF xor ebx, ebx
    Push(c, c.esi);  // 004906F1 push esi
    W32(c.esp + 0x28u, c.ebx);  // 004906F2 mov [esp+0x28], ebx
    CallAt(c, 0x0011DB20, 0x004906FB);  // 004906F6 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 004906FB add esp, 0x04
    if (c.eax == c.ebx) {  // 00490700 jnz 0x00490707
        c.eax = 0x922E94u;  // 00490702 mov eax, 0x922E94
    }
    Push(c, 0x555635D6u);  // 00490707 push 0x555635D6
    c.ecx = c.eax;  // 0049070C mov ecx, eax
    CallAt(c, 0x00458DA0, 0x00490713);  // 0049070E call 0x00458DA0
    c.ecx = c.eax;  // 00490713 mov ecx, eax
    CallAt(c, 0x0011D600, 0x0049071A);  // 00490715 call 0x0011D600
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 0049071A or ebp, 0xFFFFFFFF
    c.ecx = c.esp + 0x14u;  // 0049071D lea ecx, [esp+0x14]
    W32(c.esp + 0x20u, c.ebp);  // 00490721 mov [esp+0x20], ebp
    CallAt(c, 0x0011D640, 0x0049072A);  // 00490725 call 0x0011D640
    Push(c, 0x7FA40Cu);  // 0049072A push 0x7FA40C
    c.ecx = c.esp + 0x2Cu;  // 0049072F lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x00490738);  // 00490733 call 0x0011EB50
    Push(c, c.ecx);  // 00490738 push ecx
    c.edx = c.esp + 0x2Cu;  // 00490739 lea edx, [esp+0x2C]
    c.ecx = c.esp;  // 0049073D mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0049073F mov [esp+0x18], esp
    Push(c, c.edx);  // 00490743 push edx
    W32(c.esp + 0x28u, 0x1u);  // 00490744 mov dword ptr [esp+0x28], 0x01
    CallAt(c, 0x0011D5E0, 0x00490751);  // 0049074C call 0x0011D5E0
    Push(c, c.esi);  // 00490751 push esi
    CallAt(c, R32(0x922C44u), 0x00490758);  // 00490752 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 00490758 add esp, 0x08
    c.ecx = c.esp + 0x28u;  // 0049075B lea ecx, [esp+0x28]
    W32(c.esp + 0x20u, c.ebp);  // 0049075F mov [esp+0x20], ebp
    CallAt(c, 0x0011D640, 0x00490768);  // 00490763 call 0x0011D640
    c.edi = R32(c.esp + 0x40u);  // 00490768 mov edi, [esp+0x40]
    if (c.edi == R32(0x922EB4u)) {  // 00490772 jnz 0x00490793
        Push(c, 0x64u);  // 00490774 push 0x64
        CallAt(c, R32(0x92222Cu), 0x0049077C);  // 00490776 call [0x0092222C]
        c.ecx = 0u;  // 0049077C xor ecx, ecx
        c.esp = c.esp + 0x4u;  // 0049077E add esp, 0x04
        SetLow8(c.ecx, (int32_t(c.eax) <= int32_t(0x32u)) ? 1u : 0u);  // 00490784 setle cl
        c.ecx = c.ecx - 1u;  // 00490787 dec ecx
        c.ecx = c.ecx & 0x3u;  // 00490788 and ecx, 0x03
        c.ecx = c.ecx + 0x787B3870u;  // 0049078B add ecx, 0x787B3870
        c.edi = c.ecx;  // 00490791 mov edi, ecx
    }
    Push(c, c.ecx);  // 00490793 push ecx
    c.eax = c.esp;  // 00490794 mov eax, esp
    W32(c.esp + 0x2Cu, c.edi);  // 00490796 mov [esp+0x2C], edi
    W32(c.esp + 0x18u, c.esp);  // 0049079A mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 0049079E mov [eax], esi
    CallAt(c, 0x00473870, 0x004907A5);  // 004907A0 call 0x00473870
    c.edx = R32(c.esp + 0x30u);  // 004907A5 mov edx, [esp+0x30]
    c.esp = c.esp + 0x4u;  // 004907A9 add esp, 0x04
    Push(c, c.edx);  // 004907AC push edx
    Push(c, c.ecx);  // 004907AD push ecx
    c.ecx = c.esp;  // 004907AE mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004907B0 mov [esp+0x1C], esp
    Push(c, 0x922E90u);  // 004907B4 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x004907BE);  // 004907B9 call 0x0011D5E0
    Push(c, c.edi);  // 004907BE push edi
    Push(c, c.ecx);  // 004907BF push ecx
    c.eax = c.esp;  // 004907C0 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 004907C2 mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 004907C6 mov [eax], esi
    CallAt(c, 0x004735D0, 0x004907CD);  // 004907C8 call 0x004735D0
    c.esp = c.esp + 0xCu;  // 004907CD add esp, 0x0C
    c.eax = c.esp;  // 004907D0 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004907D2 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 004907D6 mov [eax], esi
    CallAt(c, 0x00473900, 0x004907DD);  // 004907D8 call 0x00473900
    c.esp = c.esp + 0x4u;  // 004907DD add esp, 0x04
    c.eax = c.esp + 0x2Cu;  // 004907E0 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 004907E4 push eax
    Push(c, 0x922E90u);  // 004907E5 push 0x922E90
    c.ecx = c.esp + 0x30u;  // 004907EA lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 004907EE push ecx
    Push(c, c.ecx);  // 004907EF push ecx
    c.eax = c.esp;  // 004907F0 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 004907F2 mov [esp+0x24], esp
    Push(c, 0x473500u);  // 004907F6 push 0x473500
    Push(c, c.ebx);  // 004907FB push ebx
    Push(c, c.ebx);  // 004907FC push ebx
    Push(c, c.ebx);  // 004907FD push ebx
    Push(c, c.ebx);  // 004907FE push ebx
    W32(c.eax, c.esi);  // 004907FF mov [eax], esi
    CallAt(c, 0x004B05C0, 0x00490806);  // 00490801 call 0x004B05C0
    c.esp = c.esp + 0x20u;  // 00490806 add esp, 0x20
    c.eax = c.esp;  // 00490809 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0049080B mov [esp+0x2C], esp
    Push(c, c.ecx);  // 0049080F push ecx
    W32(c.eax, c.ebx);  // 00490810 mov [eax], ebx
    c.eax = c.esp;  // 00490812 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 00490814 mov [esp+0x30], esp
    c.edx = c.esp + 0x34u;  // 00490818 lea edx, [esp+0x34]
    Push(c, 0x7FADECu);  // 0049081C push 0x7FADEC
    Push(c, c.edx);  // 00490821 push edx
    W32(c.eax, c.ebx);  // 00490822 mov [eax], ebx
    CallAt(c, 0x0011D890, 0x00490829);  // 00490824 call 0x0011D890
    c.eax = R32(c.eax);  // 00490829 mov eax, [eax]
    c.esp = c.esp + 0x8u;  // 0049082B add esp, 0x08
    Push(c, c.eax);  // 0049082E push eax
    c.ecx = c.esp + 0x20u;  // 0049082F lea ecx, [esp+0x20]
    Push(c, 0x83CE88u);  // 00490833 push 0x83CE88
    Push(c, c.ecx);  // 00490838 push ecx
    CallAt(c, 0x0011D890, 0x0049083E);  // 00490839 call 0x0011D890
    c.edx = R32(c.eax);  // 0049083E mov edx, [eax]
    c.esp = c.esp + 0x8u;  // 00490840 add esp, 0x08
    Push(c, c.edx);  // 00490843 push edx
    Push(c, c.ecx);  // 00490844 push ecx
    c.eax = c.esp;  // 00490845 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 00490847 mov [esp+0x3C], esp
    W32(c.eax, c.esi);  // 0049084B mov [eax], esi
    CallAt(c, 0x0011E650, 0x00490852);  // 0049084D call 0x0011E650
    c.eax = R32(0x921D04u);  // 00490852 mov eax, [0x00921D04]
    c.esp = c.esp + 0x14u;  // 00490857 add esp, 0x14
    if (c.eax != c.ebx) {  // 0049085C jz 0x00490863
        c.eax = c.eax + 0x4u;  // 0049085E add eax, 0x04
        goto loc_00490865;  // 00490861 jmp 0x00490865
    }
    c.eax = 0u;  // 00490863 xor eax, eax
loc_00490865:
    c.eax = R32(c.eax);  // 00490865 mov eax, [eax]
    Push(c, 0xA2DE892Du);  // 00490867 push 0xA2DE892D
    Push(c, c.eax);  // 0049086C push eax
    CallAt(c, R32(0x9221A4u), 0x00490873);  // 0049086D call [0x009221A4]
    Push(c, c.esi);  // 00490873 push esi
    CallAt(c, 0x0011DB20, 0x00490879);  // 00490874 call 0x0011DB20
    c.esp = c.esp + 0xCu;  // 00490879 add esp, 0x0C
    if (c.eax == c.ebx) {  // 0049087E jnz 0x00490885
        c.eax = 0x922E94u;  // 00490880 mov eax, 0x922E94
    }
    Push(c, 0x555635D6u);  // 00490885 push 0x555635D6
    c.ecx = c.eax;  // 0049088A mov ecx, eax
    CallAt(c, 0x00458DA0, 0x00490891);  // 0049088C call 0x00458DA0
    Push(c, c.ecx);  // 00490891 push ecx
    c.ecx = c.esp;  // 00490892 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00490894 mov [esp+0x2C], esp
    Push(c, c.eax);  // 00490898 push eax
    CallAt(c, 0x0011D5E0, 0x0049089E);  // 00490899 call 0x0011D5E0
    Push(c, c.esi);  // 0049089E push esi
    CallAt(c, R32(0x922C44u), 0x004908A5);  // 0049089F call [0x00922C44]
    c.edi = R32(c.esp + 0x40u);  // 004908A5 mov edi, [esp+0x40]
    Push(c, c.edi);  // 004908A9 push edi
    W32(c.esp + 0x20u, 0x0u);  // 004908AA mov dword ptr [esp+0x20], 0x00
    CallAt(c, R32(0x922214u), 0x004908B8);  // 004908B2 call [0x00922214]
    c.esp = c.esp + 0xCu;  // 004908B8 add esp, 0x0C
    if (c.eax == 0) goto loc_004909F4;  // 004908BD jz 0x004909F4
    x87_push(c, double(F(c.esp + 0x3Cu)));  // 004908C3 fld [esp+0x3C]
    c.eax = R32(0x8C6210u);  // 004908C7 mov eax, [0x008C6210]
    c.esi = R32(c.esp + 0x3Cu);  // 004908CC mov esi, [esp+0x3C]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 004908D0 fabs
    W32(c.esp + 0x28u, c.eax);  // 004908D2 mov [esp+0x28], eax
    x87_push(c, double(F(c.esp + 0x28u)));  // 004908D6 fld [esp+0x28]
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s)); }  // 004908DA fmul st0, st1
    Push(c, 0x0u);  // 004908DC push 0x00
    Push(c, 0x0u);  // 004908DE push 0x00
    FstpF(c, c.esp + 0x30u);  // 004908E0 fstp [esp+0x30]
    c.ecx = R32(c.esp + 0x30u);  // 004908E4 mov ecx, [esp+0x30]
    Push(c, c.ecx);  // 004908E8 push ecx
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 004908E9 fstp st0
    Push(c, c.esi);  // 004908EB push esi
    Push(c, c.edi);  // 004908EC push edi
    CallAt(c, R32(0x9227B0u), 0x004908F3);  // 004908ED call [0x009227B0]
    c.esp = c.esp + 0x14u;  // 004908F3 add esp, 0x14
    c.edx = c.esp + 0x2Cu;  // 004908F6 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 004908FA push edx
    c.ecx = c.esp + 0x3Cu;  // 004908FB lea ecx, [esp+0x3C]
    CallAt(c, 0x00119EF0, 0x00490904);  // 004908FF call 0x00119EF0
    Push(c, c.eax);  // 00490904 push eax
    c.eax = c.esp + 0x2Cu;  // 00490905 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 00490909 push eax
    W32(c.esp + 0x28u, 0x2u);  // 0049090A mov dword ptr [esp+0x28], 0x02
    CallAt(c, 0x0011D8B0, 0x00490917);  // 00490912 call 0x0011D8B0
    c.esp = c.esp + 0x8u;  // 00490917 add esp, 0x08
    c.ecx = c.esp + 0x2Cu;  // 0049091A lea ecx, [esp+0x2C]
    W32(c.esp + 0x20u, c.ebp);  // 0049091E mov [esp+0x20], ebp
    CallAt(c, 0x0011D640, 0x00490927);  // 00490922 call 0x0011D640
    c.ecx = c.esp + 0x28u;  // 00490927 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0049092B push ecx
    c.ecx = R32(0x921D04u);  // 0049092C mov ecx, [0x00921D04]
    c.ecx = c.ecx + 0x860u;  // 00490932 add ecx, 0x860
    CallAt(c, 0x004B2B20, 0x0049093D);  // 00490938 call 0x004B2B20
    W8(c.eax, uint8_t(0x1u));  // 0049093D mov byte ptr [eax], 0x01
    c.ecx = R32(0x921D04u);  // 00490940 mov ecx, [0x00921D04]
    c.edx = c.esp + 0x28u;  // 00490946 lea edx, [esp+0x28]
    Push(c, c.edx);  // 0049094A push edx
    c.ecx = c.ecx + 0x860u;  // 0049094B add ecx, 0x860
    CallAt(c, 0x004B2B20, 0x00490956);  // 00490951 call 0x004B2B20
    W32(c.eax + 0x4u, c.esi);  // 00490956 mov [eax+0x04], esi
    c.eax = c.esp + 0x2Cu;  // 00490959 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 0049095D push eax
    c.ecx = c.esp + 0x3Cu;  // 0049095E lea ecx, [esp+0x3C]
    CallAt(c, 0x00119E50, 0x00490967);  // 00490962 call 0x00119E50
    Push(c, 0x0u);  // 00490967 push 0x00
    Push(c, 0x0u);  // 00490969 push 0x00
    Push(c, 0x0u);  // 0049096B push 0x00
    Push(c, 0xD786B4Cu);  // 0049096D push 0xD786B4C
    Push(c, c.eax);  // 00490972 push eax
    W32(c.esp + 0x34u, 0x3u);  // 00490973 mov dword ptr [esp+0x34], 0x03
    CallAt(c, R32(0x9221C4u), 0x00490981);  // 0049097B call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00490981 add esp, 0x14
    c.ecx = c.esp + 0x2Cu;  // 00490984 lea ecx, [esp+0x2C]
    c.ebx = c.eax;  // 00490988 mov ebx, eax
    W32(c.esp + 0x20u, c.ebp);  // 0049098A mov [esp+0x20], ebp
    CallAt(c, 0x0011D640, 0x00490993);  // 0049098E call 0x0011D640
    Push(c, c.ebx);  // 00490993 push ebx
    CallAt(c, R32(0x922214u), 0x0049099A);  // 00490994 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0049099A add esp, 0x04
    ua = c.eax;
    c.ecx = c.esp + 0x2Cu;  // 0049099F lea ecx, [esp+0x2C]
    Push(c, 0x7F62BCu);  // 004909A3 push 0x7F62BC
    if (ua != 0) {  // 004909A8 jz 0x004909C5
        CallAt(c, 0x0011EB50, 0x004909AF);  // 004909AA call 0x0011EB50
        Push(c, 0x0u);  // 004909AF push 0x00
        Push(c, 0x0u);  // 004909B1 push 0x00
        Push(c, 0x0u);  // 004909B3 push 0x00
        c.ecx = c.esp + 0x38u;  // 004909B5 lea ecx, [esp+0x38]
        Push(c, c.ecx);  // 004909B9 push ecx
        W32(c.esp + 0x30u, 0x4u);  // 004909BA mov dword ptr [esp+0x30], 0x04
        Push(c, c.ebx);  // 004909C2 push ebx
        goto loc_004909DE;  // 004909C3 jmp 0x004909DE
    }
    CallAt(c, 0x0011EB50, 0x004909CA);  // 004909C5 call 0x0011EB50
    Push(c, 0x0u);  // 004909CA push 0x00
    Push(c, 0x0u);  // 004909CC push 0x00
    Push(c, 0x0u);  // 004909CE push 0x00
    c.edx = c.esp + 0x38u;  // 004909D0 lea edx, [esp+0x38]
    Push(c, c.edx);  // 004909D4 push edx
    W32(c.esp + 0x30u, 0x5u);  // 004909D5 mov dword ptr [esp+0x30], 0x05
    Push(c, c.edi);  // 004909DD push edi
loc_004909DE:
    CallAt(c, R32(0x9221DCu), 0x004909E4);  // 004909DE call [0x009221DC]
    c.ecx = c.esp + 0x40u;  // 004909E4 lea ecx, [esp+0x40]
    c.esp = c.esp + 0x14u;  // 004909E8 add esp, 0x14
    W32(c.esp + 0x20u, c.ebp);  // 004909EB mov [esp+0x20], ebp
    CallAt(c, 0x0011D640, 0x004909F4);  // 004909EF call 0x0011D640
loc_004909F4:
    c.ebp = R32(c.esp + 0x30u);  // 004909F4 mov ebp, [esp+0x30]
    Push(c, c.ebp);  // 004909F8 push ebp
    CallAt(c, R32(0x922214u), 0x004909FF);  // 004909F9 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004909FF add esp, 0x04
    if (c.eax != 0) {  // 00490A04 jz 0x00490B67
        x87_push(c, double(F(c.esp + 0x34u)));  // 00490A0A fld [esp+0x34]
        c.eax = R32(0x8C6210u);  // 00490A0E mov eax, [0x008C6210]
        c.esi = R32(c.esp + 0x34u);  // 00490A13 mov esi, [esp+0x34]
        { ST(c, 0) = std::fabs(ST(c, 0)); }  // 00490A17 fabs
        W32(c.esp + 0x28u, c.eax);  // 00490A19 mov [esp+0x28], eax
        x87_push(c, double(F(c.esp + 0x28u)));  // 00490A1D fld [esp+0x28]
        { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s)); }  // 00490A21 fmul st0, st1
        Push(c, 0x0u);  // 00490A23 push 0x00
        Push(c, 0x0u);  // 00490A25 push 0x00
        FstpF(c, c.esp + 0x30u);  // 00490A27 fstp [esp+0x30]
        c.ecx = R32(c.esp + 0x30u);  // 00490A2B mov ecx, [esp+0x30]
        Push(c, c.ecx);  // 00490A2F push ecx
        { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00490A30 fstp st0
        Push(c, c.esi);  // 00490A32 push esi
        Push(c, c.ebp);  // 00490A33 push ebp
        CallAt(c, R32(0x9227B0u), 0x00490A3A);  // 00490A34 call [0x009227B0]
        c.esp = c.esp + 0x14u;  // 00490A3A add esp, 0x14
        c.edx = c.esp + 0x28u;  // 00490A3D lea edx, [esp+0x28]
        Push(c, c.edx);  // 00490A41 push edx
        c.ecx = c.esp + 0x34u;  // 00490A42 lea ecx, [esp+0x34]
        CallAt(c, 0x00119EF0, 0x00490A4B);  // 00490A46 call 0x00119EF0
        Push(c, c.eax);  // 00490A4B push eax
        c.eax = c.esp + 0x44u;  // 00490A4C lea eax, [esp+0x44]
        Push(c, c.eax);  // 00490A50 push eax
        W32(c.esp + 0x28u, 0x6u);  // 00490A51 mov dword ptr [esp+0x28], 0x06
        CallAt(c, 0x0011D8B0, 0x00490A5E);  // 00490A59 call 0x0011D8B0
        c.esp = c.esp + 0x8u;  // 00490A5E add esp, 0x08
        c.ecx = c.esp + 0x28u;  // 00490A61 lea ecx, [esp+0x28]
        W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 00490A65 mov dword ptr [esp+0x20], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x00490A72);  // 00490A6D call 0x0011D640
        c.ecx = c.esp + 0x40u;  // 00490A72 lea ecx, [esp+0x40]
        Push(c, c.ecx);  // 00490A76 push ecx
        c.ecx = R32(0x921D04u);  // 00490A77 mov ecx, [0x00921D04]
        c.ecx = c.ecx + 0x860u;  // 00490A7D add ecx, 0x860
        CallAt(c, 0x004B2B20, 0x00490A88);  // 00490A83 call 0x004B2B20
        W8(c.eax, uint8_t(0x1u));  // 00490A88 mov byte ptr [eax], 0x01
        c.ecx = R32(0x921D04u);  // 00490A8B mov ecx, [0x00921D04]
        c.edx = c.esp + 0x40u;  // 00490A91 lea edx, [esp+0x40]
        Push(c, c.edx);  // 00490A95 push edx
        c.ecx = c.ecx + 0x860u;  // 00490A96 add ecx, 0x860
        CallAt(c, 0x004B2B20, 0x00490AA1);  // 00490A9C call 0x004B2B20
        W32(c.eax + 0x4u, c.esi);  // 00490AA1 mov [eax+0x04], esi
        c.eax = c.esp + 0x28u;  // 00490AA4 lea eax, [esp+0x28]
        Push(c, c.eax);  // 00490AA8 push eax
        c.ecx = c.esp + 0x34u;  // 00490AA9 lea ecx, [esp+0x34]
        CallAt(c, 0x00119E50, 0x00490AB2);  // 00490AAD call 0x00119E50
        Push(c, 0x0u);  // 00490AB2 push 0x00
        Push(c, 0x0u);  // 00490AB4 push 0x00
        Push(c, 0x0u);  // 00490AB6 push 0x00
        Push(c, 0xD786B4Cu);  // 00490AB8 push 0xD786B4C
        Push(c, c.eax);  // 00490ABD push eax
        W32(c.esp + 0x34u, 0x7u);  // 00490ABE mov dword ptr [esp+0x34], 0x07
        CallAt(c, R32(0x9221C4u), 0x00490ACC);  // 00490AC6 call [0x009221C4]
        c.esp = c.esp + 0x14u;  // 00490ACC add esp, 0x14
        c.ecx = c.esp + 0x28u;  // 00490ACF lea ecx, [esp+0x28]
        c.esi = c.eax;  // 00490AD3 mov esi, eax
        W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 00490AD5 mov dword ptr [esp+0x20], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x00490AE2);  // 00490ADD call 0x0011D640
        Push(c, c.esi);  // 00490AE2 push esi
        CallAt(c, R32(0x922214u), 0x00490AE9);  // 00490AE3 call [0x00922214]
        c.esp = c.esp + 0x4u;  // 00490AE9 add esp, 0x04
        ua = c.eax;
        Push(c, 0x7F62BCu);  // 00490AEE push 0x7F62BC
        if (ua != 0) {  // 00490AF3 jz 0x00490B2E
            c.ecx = c.esp + 0x2Cu;  // 00490AF5 lea ecx, [esp+0x2C]
            CallAt(c, 0x0011EB50, 0x00490AFE);  // 00490AF9 call 0x0011EB50
            Push(c, 0x0u);  // 00490AFE push 0x00
            Push(c, 0x0u);  // 00490B00 push 0x00
            Push(c, 0x0u);  // 00490B02 push 0x00
            c.ecx = c.esp + 0x34u;  // 00490B04 lea ecx, [esp+0x34]
            Push(c, c.ecx);  // 00490B08 push ecx
            Push(c, c.esi);  // 00490B09 push esi
            W32(c.esp + 0x34u, 0x8u);  // 00490B0A mov dword ptr [esp+0x34], 0x08
            CallAt(c, R32(0x9221DCu), 0x00490B18);  // 00490B12 call [0x009221DC]
            c.esp = c.esp + 0x14u;  // 00490B18 add esp, 0x14
            c.ecx = c.esp + 0x28u;  // 00490B1B lea ecx, [esp+0x28]
            W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 00490B1F mov dword ptr [esp+0x20], 0xFFFFFFFF
            CallAt(c, 0x0011D640, 0x00490B2C);  // 00490B27 call 0x0011D640
            goto loc_00490B6B;  // 00490B2C jmp 0x00490B6B
        }
        c.ecx = c.esp + 0x14u;  // 00490B2E lea ecx, [esp+0x14]
        CallAt(c, 0x0011EB50, 0x00490B37);  // 00490B32 call 0x0011EB50
        Push(c, 0x0u);  // 00490B37 push 0x00
        Push(c, 0x0u);  // 00490B39 push 0x00
        Push(c, 0x0u);  // 00490B3B push 0x00
        c.edx = c.esp + 0x1Cu;  // 00490B3D lea edx, [esp+0x1C]
        Push(c, c.edx);  // 00490B41 push edx
        Push(c, c.ebp);  // 00490B42 push ebp
        W32(c.esp + 0x34u, 0x9u);  // 00490B43 mov dword ptr [esp+0x34], 0x09
        CallAt(c, R32(0x9221DCu), 0x00490B51);  // 00490B4B call [0x009221DC]
        c.esp = c.esp + 0x14u;  // 00490B51 add esp, 0x14
        c.ecx = c.esp + 0x10u;  // 00490B54 lea ecx, [esp+0x10]
        W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 00490B58 mov dword ptr [esp+0x20], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x00490B65);  // 00490B60 call 0x0011D640
        goto loc_00490B6B;  // 00490B65 jmp 0x00490B6B
    }
    c.esi = R32(c.esp + 0x14u);  // 00490B67 mov esi, [esp+0x14]
loc_00490B6B:
    Push(c, c.edi);  // 00490B6B push edi
    CallAt(c, R32(0x922214u), 0x00490B72);  // 00490B6C call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00490B72 add esp, 0x04
    if (c.eax == 0) goto loc_00490BAD;  // 00490B77 jz 0x00490BAD
    Push(c, c.ebp);  // 00490B79 push ebp
    CallAt(c, R32(0x922214u), 0x00490B80);  // 00490B7A call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00490B80 add esp, 0x04
    if (c.eax == 0) goto loc_00490BAD;  // 00490B85 jz 0x00490BAD
    Push(c, 0x83ABC8u);  // 00490B87 push 0x83ABC8
    Push(c, c.ecx);  // 00490B8C push ecx
    c.eax = c.esp;  // 00490B8D mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 00490B8F mov [esp+0x30], esp
    W32(c.eax, c.edi);  // 00490B93 mov [eax], edi
    CallAt(c, 0x0011E750, 0x00490B9A);  // 00490B95 call 0x0011E750
    Push(c, c.ebp);  // 00490B9A push ebp
    CallAt(c, R32(0x922574u), 0x00490BA1);  // 00490B9B call [0x00922574]
    Push(c, c.edi);  // 00490BA1 push edi
    CallAt(c, R32(0x922574u), 0x00490BA8);  // 00490BA2 call [0x00922574]
    c.esp = c.esp + 0x10u;  // 00490BA8 add esp, 0x10
    goto loc_00490BFC;  // 00490BAB jmp 0x00490BFC
loc_00490BAD:
    Push(c, c.edi);  // 00490BAD push edi
    CallAt(c, R32(0x922214u), 0x00490BB4);  // 00490BAE call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00490BB4 add esp, 0x04
    if (c.eax != 0) {  // 00490BB9 jz 0x00490BD1
        Push(c, 0x83ABC8u);  // 00490BBB push 0x83ABC8
        Push(c, c.ecx);  // 00490BC0 push ecx
        c.eax = c.esp;  // 00490BC1 mov eax, esp
        W32(c.esp + 0x30u, c.esp);  // 00490BC3 mov [esp+0x30], esp
        W32(c.eax, c.edi);  // 00490BC7 mov [eax], edi
        CallAt(c, 0x0011E750, 0x00490BCE);  // 00490BC9 call 0x0011E750
        Push(c, c.edi);  // 00490BCE push edi
        goto loc_00490BF3;  // 00490BCF jmp 0x00490BF3
    }
    Push(c, c.ebp);  // 00490BD1 push ebp
    CallAt(c, R32(0x922214u), 0x00490BD8);  // 00490BD2 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00490BD8 add esp, 0x04
    if (c.eax == 0) goto loc_00490BFC;  // 00490BDD jz 0x00490BFC
    Push(c, 0x83ABC8u);  // 00490BDF push 0x83ABC8
    Push(c, c.ecx);  // 00490BE4 push ecx
    c.eax = c.esp;  // 00490BE5 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 00490BE7 mov [esp+0x30], esp
    W32(c.eax, c.ebp);  // 00490BEB mov [eax], ebp
    CallAt(c, 0x0011E750, 0x00490BF2);  // 00490BED call 0x0011E750
    Push(c, c.ebp);  // 00490BF2 push ebp
loc_00490BF3:
    CallAt(c, R32(0x922574u), 0x00490BF9);  // 00490BF3 call [0x00922574]
    c.esp = c.esp + 0xCu;  // 00490BF9 add esp, 0x0C
loc_00490BFC:
    Push(c, c.ebx);  // 00490BFC push ebx
    CallAt(c, R32(0x922214u), 0x00490C03);  // 00490BFD call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00490C03 add esp, 0x04
    if (c.eax != 0) {  // 00490C08 jz 0x00490C14
        Push(c, c.ebx);  // 00490C0A push ebx
        CallAt(c, R32(0x922540u), 0x00490C11);  // 00490C0B call [0x00922540]
        c.esp = c.esp + 0x4u;  // 00490C11 add esp, 0x04
    }
    Push(c, c.esi);  // 00490C14 push esi
    CallAt(c, R32(0x922214u), 0x00490C1B);  // 00490C15 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00490C1B add esp, 0x04
    if (c.eax != 0) {  // 00490C20 jz 0x00490C2C
        Push(c, c.esi);  // 00490C22 push esi
        CallAt(c, R32(0x922540u), 0x00490C29);  // 00490C23 call [0x00922540]
        c.esp = c.esp + 0x4u;  // 00490C29 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x18u);  // 00490C2C mov ecx, [esp+0x18]
    c.edi = Pop(c);  // 00490C30 pop edi
    c.esi = Pop(c);  // 00490C31 pop esi
    c.ebp = Pop(c);  // 00490C32 pop ebp
    W32(c.fs_base, c.ecx);  // 00490C33 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00490C3A pop ebx
    c.esp = c.esp + 0x14u;  // 00490C3B add esp, 0x14
    return Ret(c);  // 00490C3E ret
}

// BroLvl_oran_Ent_SetSightFlags_ScrIface_Alloc_ORA_E03L22a_KEL_WhattheBr (0049B6F0): calls the script interface's Ent_SetSightFlags, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_oran_RunWithOneEntryArray, BroLvl_oran_DynArray_Resize_PtrVector_Assign_PROLOGUE_45C270, BroLvl_oran_RunWithOneEntryArray, the script interface's ScrEnt_GetOrigin, the script interface's GScr_SetGoalPos, the script interface's Scr_QueueNotify, BroLvl_oran_Call_474FA0 ("ORA_E03L22a_KEL_WhattheBr"), ScrCall_ScrEnt_GetAnimname, Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's ScrPathNode_GetAngles, the script interface's ScrPathNode_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, BroLvl_oran_WaitOpenDoor_WaitTillLoop_478310, the script interface's Scr_QueueNotify, ScrCall_ScrEnt_GetAnimname, Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, BroLvl_oran_WaitOpenDoor_WaitTillLoop_478310, BroLvl_oran_Call_474FA0 ("ORA_E03L25_BLO_TaDaJustLi"), ScrCall_ScrEnt_GetAnimname, Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, BroLvl_oran_WaitOpenDoor_WaitTillLoop_478310, the script interface's GScr_GetNode ("targetname", "event3_armory_chat_bloomfield"), the script interface's GScr_SetGoalPosFromNode, the script interface's Scr_QueueNotify, Scr_Wait, the script interface's Ent_SetSightFlags (notify hashes 0xFFFFFFFF, 0x726FB858, 0x54E3B2B6, 0x8087B391, 0x13C7DEF0, 0xE92ADFF1, 0x3F000000); threads of BroLvl_oran_Event3CoverLines; in an SEH frame, its script strings released
void BroLvl_oran_Ent_SetSightFlags_ScrIface_Alloc_ORA_E03L22a_KEL_WhattheBr(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 0049B6F0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0049B6F6 push 0xFFFFFFFF
    Push(c, 0x341E43u);  // 0049B6F8 push 0x341E43
    Push(c, c.eax);  // 0049B6FD push eax
    W32(c.fs_base, c.esp);  // 0049B6FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x58u;  // 0049B705 sub esp, 0x58
    Push(c, c.ebx);  // 0049B708 push ebx
    Push(c, c.ebp);  // 0049B709 push ebp
    Push(c, c.esi);  // 0049B70A push esi
    c.esi = R32(c.esp + 0x74u);  // 0049B70B mov esi, [esp+0x74]
    Push(c, c.edi);  // 0049B70F push edi
    Push(c, 0x1u);  // 0049B710 push 0x01
    Push(c, 0x1u);  // 0049B712 push 0x01
    Push(c, 0x1u);  // 0049B714 push 0x01
    Push(c, c.esi);  // 0049B716 push esi
    CallAt(c, R32(0x9223A0u), 0x0049B71D);  // 0049B717 call [0x009223A0]
    c.eax = R32(0x921D04u);  // 0049B71D mov eax, [0x00921D04]
    c.esp = c.esp + 0x10u;  // 0049B722 add esp, 0x10
    if (c.eax != 0) {  // 0049B727 jz 0x0049B72E
        c.eax = c.eax + 0x4u;  // 0049B729 add eax, 0x04
        goto loc_0049B730;  // 0049B72C jmp 0x0049B730
    }
    c.eax = 0u;  // 0049B72E xor eax, eax
loc_0049B730:
    c.edi = R32(c.eax);  // 0049B730 mov edi, [eax]
    Push(c, 0xCu);  // 0049B732 push 0x0C
    CallAt(c, R32(0x922928u), 0x0049B73A);  // 0049B734 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0049B73A add esp, 0x04
    if (c.eax != 0) {  // 0049B73F jz 0x0049B753
        W32(c.eax, 0x7F5BA0u);  // 0049B741 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x478130u);  // 0049B747 mov dword ptr [eax+0x04], 0x478130
        W32(c.eax + 0x8u, c.edi);  // 0049B74E mov [eax+0x08], edi
        goto loc_0049B755;  // 0049B751 jmp 0x0049B755
    }
    c.eax = 0u;  // 0049B753 xor eax, eax
loc_0049B755:
    Push(c, 0x0u);  // 0049B755 push 0x00
    Push(c, c.eax);  // 0049B757 push eax
    Push(c, c.edi);  // 0049B758 push edi
    Push(c, 0x0u);  // 0049B759 push 0x00
    Push(c, 0x0u);  // 0049B75B push 0x00
    Push(c, 0x0u);  // 0049B75D push 0x00
    CallAt(c, R32(0x92216Cu), 0x0049B765);  // 0049B75F call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 0049B765 add esp, 0x14
    c.eax = c.esp;  // 0049B768 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0049B76A mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 0049B76E mov [eax], esi
    CallAt(c, 0x00473870, 0x0049B775);  // 0049B770 call 0x00473870
    c.ebp = R32(c.esp + 0x80u);  // 0049B775 mov ebp, [esp+0x80]
    c.esp = c.esp + 0x4u;  // 0049B77C add esp, 0x04
    Push(c, c.ebp);  // 0049B77F push ebp
    Push(c, c.ecx);  // 0049B780 push ecx
    c.ecx = c.esp;  // 0049B781 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 0049B783 mov [esp+0x24], esp
    Push(c, 0x922E90u);  // 0049B787 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x0049B791);  // 0049B78C call 0x0011D5E0
    c.ebx = 0x79066636u;  // 0049B791 mov ebx, 0x79066636
    c.eax = c.ebx;  // 0049B796 mov eax, ebx
    Push(c, c.eax);  // 0049B798 push eax
    Push(c, c.ecx);  // 0049B799 push ecx
    c.eax = c.esp;  // 0049B79A mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0049B79C mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 0049B7A0 mov [eax], esi
    CallAt(c, 0x004735D0, 0x0049B7A7);  // 0049B7A2 call 0x004735D0
    c.esp = c.esp + 0xCu;  // 0049B7A7 add esp, 0x0C
    c.eax = c.esp;  // 0049B7AA mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0049B7AC mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 0049B7B0 mov [eax], esi
    CallAt(c, 0x00473900, 0x0049B7B7);  // 0049B7B2 call 0x00473900
    c.eax = R32(0x921D04u);  // 0049B7B7 mov eax, [0x00921D04]
    c.ecx = R32(c.eax + 0x850u);  // 0049B7BC mov ecx, [eax+0x850]
    Push(c, c.ecx);  // 0049B7C2 push ecx
    c.edx = c.esp + 0x4Cu;  // 0049B7C3 lea edx, [esp+0x4C]
    Push(c, c.edx);  // 0049B7C7 push edx
    CallAt(c, R32(0x922B20u), 0x0049B7CE);  // 0049B7C8 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0049B7CE mov ecx, [eax]
    W32(c.esp + 0x38u, c.ecx);  // 0049B7D0 mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x4u);  // 0049B7D4 mov edx, [eax+0x04]
    c.ecx = R32(0x921D04u);  // 0049B7D7 mov ecx, [0x00921D04]
    W32(c.esp + 0x3Cu, c.edx);  // 0049B7DD mov [esp+0x3C], edx
    c.eax = R32(c.eax + 0x8u);  // 0049B7E1 mov eax, [eax+0x08]
    c.edx = c.esp + 0x38u;  // 0049B7E4 lea edx, [esp+0x38]
    W32(c.esp + 0x40u, c.eax);  // 0049B7E8 mov [esp+0x40], eax
    c.eax = R32(c.ecx + 0x850u);  // 0049B7EC mov eax, [ecx+0x850]
    Push(c, c.edx);  // 0049B7F2 push edx
    Push(c, c.eax);  // 0049B7F3 push eax
    CallAt(c, R32(0x922684u), 0x0049B7FA);  // 0049B7F4 call [0x00922684]
    c.eax = R32(0x921D04u);  // 0049B7FA mov eax, [0x00921D04]
    c.esp = c.esp + 0x14u;  // 0049B7FF add esp, 0x14
    if (c.eax != 0) {  // 0049B804 jz 0x0049B80B
        c.eax = c.eax + 0x4u;  // 0049B806 add eax, 0x04
        goto loc_0049B80D;  // 0049B809 jmp 0x0049B80D
    }
    c.eax = 0u;  // 0049B80B xor eax, eax
loc_0049B80D:
    c.eax = R32(c.eax);  // 0049B80D mov eax, [eax]
    Push(c, 0x726FB858u);  // 0049B80F push 0x726FB858
    Push(c, c.eax);  // 0049B814 push eax
    CallAt(c, R32(0x9221A4u), 0x0049B81B);  // 0049B815 call [0x009221A4]
    c.esp = c.esp + 0x4u;  // 0049B81B add esp, 0x04
    c.ecx = c.esp;  // 0049B81E mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0049B820 mov [esp+0x20], esp
    Push(c, 0x7FB73Cu);  // 0049B824 push 0x7FB73C
    CallAt(c, 0x0011EB50, 0x0049B82E);  // 0049B829 call 0x0011EB50
    Push(c, c.ecx);  // 0049B82E push ecx
    c.ecx = R32(0x921D04u);  // 0049B82F mov ecx, [0x00921D04]
    c.edx = R32(c.ecx + 0x84Cu);  // 0049B835 mov edx, [ecx+0x84C]
    c.eax = c.esp;  // 0049B83B mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0049B83D mov [esp+0x24], esp
    W32(c.eax, c.edx);  // 0049B841 mov [eax], edx
    CallAt(c, 0x00474FA0, 0x0049B848);  // 0049B843 call 0x00474FA0
    c.esp = c.esp + 0x8u;  // 0049B848 add esp, 0x08
    c.eax = c.esp + 0x1Cu;  // 0049B84B lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0049B84F push eax
    c.ecx = c.esp + 0x7Cu;  // 0049B850 lea ecx, [esp+0x7C]
    CallAt(c, 0x0011A170, 0x0049B859);  // 0049B854 call 0x0011A170
    Push(c, c.eax);  // 0049B859 push eax
    c.ecx = c.esp + 0x24u;  // 0049B85A lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0049B85E push ecx
    W32(c.esp + 0x78u, 0x0u);  // 0049B85F mov dword ptr [esp+0x78], 0x00
    W32(c.esp + 0x84u, c.ebx);  // 0049B867 mov [esp+0x84], ebx
    CallAt(c, 0x0011D8B0, 0x0049B873);  // 0049B86E call 0x0011D8B0
    c.ecx = R32(0x921D04u);  // 0049B873 mov ecx, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 0049B879 add esp, 0x08
    Push(c, c.eax);  // 0049B87C push eax
    c.ecx = c.ecx + 0x19Cu;  // 0049B87D add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x0049B888);  // 0049B883 call 0x004641E0
    c.edi = c.eax;  // 0049B888 mov edi, eax
    c.edx = c.esp + 0x7Cu;  // 0049B88A lea edx, [esp+0x7C]
    Push(c, c.edx);  // 0049B88E push edx
    c.eax = c.esp + 0x14u;  // 0049B88F lea eax, [esp+0x14]
    Push(c, c.eax);  // 0049B893 push eax
    c.ecx = c.edi;  // 0049B894 mov ecx, edi
    CallAt(c, 0x0045E6D0, 0x0049B89B);  // 0049B896 call 0x0045E6D0
    c.ecx = R32(c.edi + 0x8u);  // 0049B89B mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x10u);  // 0049B89E mov eax, [esp+0x10]
    if (c.eax == c.ecx) {  // 0049B8A4 jnz 0x0049B8C5
        c.ecx = c.esp + 0x10u;  // 0049B8A6 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 0049B8AA push ecx
        c.edx = c.esp + 0x28u;  // 0049B8AB lea edx, [esp+0x28]
        Push(c, c.edx);  // 0049B8AF push edx
        c.ecx = c.edi;  // 0049B8B0 mov ecx, edi
        W32(c.esp + 0x18u, c.ebx);  // 0049B8B2 mov [esp+0x18], ebx
        W32(c.esp + 0x1Cu, 0x0u);  // 0049B8B6 mov dword ptr [esp+0x1C], 0x00
        CallAt(c, 0x004608A0, 0x0049B8C3);  // 0049B8BE call 0x004608A0
        c.eax = R32(c.eax);  // 0049B8C3 mov eax, [eax]
    }
    c.edi = R32(c.eax + 0xCu);  // 0049B8C5 mov edi, [eax+0x0C]
    c.eax = c.esp + 0x44u;  // 0049B8C8 lea eax, [esp+0x44]
    Push(c, c.ebp);  // 0049B8CC push ebp
    Push(c, c.eax);  // 0049B8CD push eax
    CallAt(c, R32(0x922AC0u), 0x0049B8D4);  // 0049B8CE call [0x00922AC0]
    c.ecx = R32(c.eax);  // 0049B8D4 mov ecx, [eax]
    W32(c.esp + 0x34u, c.ecx);  // 0049B8D6 mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x4u);  // 0049B8DA mov edx, [eax+0x04]
    W32(c.esp + 0x38u, c.edx);  // 0049B8DD mov [esp+0x38], edx
    c.eax = R32(c.eax + 0x8u);  // 0049B8E1 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x18u;  // 0049B8E4 lea ecx, [esp+0x18]
    Push(c, c.ebp);  // 0049B8E8 push ebp
    Push(c, c.ecx);  // 0049B8E9 push ecx
    W32(c.esp + 0x44u, c.eax);  // 0049B8EA mov [esp+0x44], eax
    CallAt(c, R32(0x922AB8u), 0x0049B8F4);  // 0049B8EE call [0x00922AB8]
    c.edx = R32(c.eax);  // 0049B8F4 mov edx, [eax]
    W32(c.esp + 0x48u, c.edx);  // 0049B8F6 mov [esp+0x48], edx
    c.ecx = R32(c.eax + 0x4u);  // 0049B8FA mov ecx, [eax+0x04]
    W32(c.esp + 0x4Cu, c.ecx);  // 0049B8FD mov [esp+0x4C], ecx
    c.edx = R32(c.eax + 0x8u);  // 0049B901 mov edx, [eax+0x08]
    Push(c, c.edi);  // 0049B904 push edi
    c.eax = c.esp + 0x40u;  // 0049B905 lea eax, [esp+0x40]
    Push(c, c.eax);  // 0049B909 push eax
    c.ecx = c.esp + 0x50u;  // 0049B90A lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 0049B90E push ecx
    Push(c, 0x54E3B2B6u);  // 0049B90F push 0x54E3B2B6
    Push(c, c.esi);  // 0049B914 push esi
    W32(c.esp + 0x64u, c.edx);  // 0049B915 mov [esp+0x64], edx
    CallAt(c, R32(0x9224C0u), 0x0049B91F);  // 0049B919 call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 0049B91F add esp, 0x24
    c.ecx = c.esp + 0x1Cu;  // 0049B922 lea ecx, [esp+0x1C]
    W32(c.esp + 0x70u, 0xFFFFFFFFu);  // 0049B926 mov dword ptr [esp+0x70], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0049B933);  // 0049B92E call 0x0011D640
    c.ebp = R32(c.esp + 0x80u);  // 0049B933 mov ebp, [esp+0x80]
    Push(c, c.ecx);  // 0049B93A push ecx
    c.eax = c.esp;  // 0049B93B mov eax, esp
    W32(c.eax, c.ebp);  // 0049B93D mov [eax], ebp
    W32(c.esp + 0x24u, c.esp);  // 0049B93F mov [esp+0x24], esp
    c.eax = 0x54E3B2B6u;  // 0049B943 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 0049B948 push eax
    Push(c, c.ecx);  // 0049B949 push ecx
    c.eax = c.esp;  // 0049B94A mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0049B94C mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 0049B950 mov [eax], esi
    CallAt(c, 0x00478310, 0x0049B957);  // 0049B952 call 0x00478310
    c.eax = R32(0x921D04u);  // 0049B957 mov eax, [0x00921D04]
    c.esp = c.esp + 0xCu;  // 0049B95C add esp, 0x0C
    if (c.eax != 0) {  // 0049B961 jz 0x0049B968
        c.eax = c.eax + 0x4u;  // 0049B963 add eax, 0x04
        goto loc_0049B96A;  // 0049B966 jmp 0x0049B96A
    }
    c.eax = 0u;  // 0049B968 xor eax, eax
loc_0049B96A:
    c.eax = R32(c.eax);  // 0049B96A mov eax, [eax]
    Push(c, 0x8087B391u);  // 0049B96C push 0x8087B391
    Push(c, c.eax);  // 0049B971 push eax
    CallAt(c, R32(0x9221A4u), 0x0049B978);  // 0049B972 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 0049B978 add esp, 0x08
    c.ebx = 0u;  // 0049B97B xor ebx, ebx
    W32(c.esp + 0x80u, 0x13C7DEF0u);  // 0049B97D mov dword ptr [esp+0x80], 0x13C7DEF0
    goto loc_0049B990;  // 0049B988 jmp 0x0049B990
loc_0049B990:
    c.edx = c.esp + 0x1Cu;  // 0049B990 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0049B994 push edx
    c.ecx = c.esp + 0x7Cu;  // 0049B995 lea ecx, [esp+0x7C]
    CallAt(c, 0x0011A170, 0x0049B99E);  // 0049B999 call 0x0011A170
    Push(c, c.eax);  // 0049B99E push eax
    c.eax = c.esp + 0x24u;  // 0049B99F lea eax, [esp+0x24]
    Push(c, c.eax);  // 0049B9A3 push eax
    W32(c.esp + 0x78u, 0x1u);  // 0049B9A4 mov dword ptr [esp+0x78], 0x01
    CallAt(c, 0x0011D8B0, 0x0049B9B1);  // 0049B9AC call 0x0011D8B0
    c.ecx = R32(0x921D04u);  // 0049B9B1 mov ecx, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 0049B9B7 add esp, 0x08
    Push(c, c.eax);  // 0049B9BA push eax
    c.ecx = c.ecx + 0x19Cu;  // 0049B9BB add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x0049B9C6);  // 0049B9C1 call 0x004641E0
    c.ecx = c.esp + 0x80u;  // 0049B9C6 lea ecx, [esp+0x80]
    Push(c, c.ecx);  // 0049B9CD push ecx
    c.edi = c.eax;  // 0049B9CE mov edi, eax
    c.edx = c.esp + 0x80u;  // 0049B9D0 lea edx, [esp+0x80]
    Push(c, c.edx);  // 0049B9D7 push edx
    c.ecx = c.edi;  // 0049B9D8 mov ecx, edi
    CallAt(c, 0x0045E6D0, 0x0049B9DF);  // 0049B9DA call 0x0045E6D0
    c.ecx = R32(c.edi + 0x8u);  // 0049B9DF mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x7Cu);  // 0049B9E2 mov eax, [esp+0x7C]
    if (c.eax == c.ecx) {  // 0049B9E8 jnz 0x0049BA11
        c.eax = c.esp + 0x24u;  // 0049B9EA lea eax, [esp+0x24]
        Push(c, c.eax);  // 0049B9EE push eax
        c.ecx = c.esp + 0x30u;  // 0049B9EF lea ecx, [esp+0x30]
        Push(c, c.ecx);  // 0049B9F3 push ecx
        c.ecx = c.edi;  // 0049B9F4 mov ecx, edi
        W32(c.esp + 0x2Cu, 0x13C7DEF0u);  // 0049B9F6 mov dword ptr [esp+0x2C], 0x13C7DEF0
        W32(c.esp + 0x30u, 0x0u);  // 0049B9FE mov dword ptr [esp+0x30], 0x00
        CallAt(c, 0x004608A0, 0x0049BA0B);  // 0049BA06 call 0x004608A0
        c.eax = R32(c.eax);  // 0049BA0B mov eax, [eax]
        W32(c.esp + 0x7Cu, c.eax);  // 0049BA0D mov [esp+0x7C], eax
    }
    c.edi = R32(c.eax + 0xCu);  // 0049BA11 mov edi, [eax+0x0C]
    c.edx = c.esp + 0x50u;  // 0049BA14 lea edx, [esp+0x50]
    Push(c, c.esi);  // 0049BA18 push esi
    Push(c, c.edx);  // 0049BA19 push edx
    CallAt(c, R32(0x922BA0u), 0x0049BA20);  // 0049BA1A call [0x00922BA0]
    c.ecx = R32(c.eax);  // 0049BA20 mov ecx, [eax]
    W32(c.esp + 0x40u, c.ecx);  // 0049BA22 mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x4u);  // 0049BA26 mov edx, [eax+0x04]
    W32(c.esp + 0x44u, c.edx);  // 0049BA29 mov [esp+0x44], edx
    c.eax = R32(c.eax + 0x8u);  // 0049BA2D mov eax, [eax+0x08]
    c.ecx = c.esp + 0x64u;  // 0049BA30 lea ecx, [esp+0x64]
    Push(c, c.esi);  // 0049BA34 push esi
    Push(c, c.ecx);  // 0049BA35 push ecx
    W32(c.esp + 0x50u, c.eax);  // 0049BA36 mov [esp+0x50], eax
    CallAt(c, R32(0x922B20u), 0x0049BA40);  // 0049BA3A call [0x00922B20]
    c.edx = R32(c.eax);  // 0049BA40 mov edx, [eax]
    W32(c.esp + 0x54u, c.edx);  // 0049BA42 mov [esp+0x54], edx
    c.ecx = R32(c.eax + 0x4u);  // 0049BA46 mov ecx, [eax+0x04]
    W32(c.esp + 0x58u, c.ecx);  // 0049BA49 mov [esp+0x58], ecx
    c.edx = R32(c.eax + 0x8u);  // 0049BA4D mov edx, [eax+0x08]
    Push(c, c.edi);  // 0049BA50 push edi
    c.eax = c.esp + 0x4Cu;  // 0049BA51 lea eax, [esp+0x4C]
    Push(c, c.eax);  // 0049BA55 push eax
    c.ecx = c.esp + 0x5Cu;  // 0049BA56 lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 0049BA5A push ecx
    Push(c, 0x54E3B2B6u);  // 0049BA5B push 0x54E3B2B6
    Push(c, c.esi);  // 0049BA60 push esi
    W32(c.esp + 0x70u, c.edx);  // 0049BA61 mov [esp+0x70], edx
    CallAt(c, R32(0x9224C0u), 0x0049BA6B);  // 0049BA65 call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 0049BA6B add esp, 0x24
    c.ecx = c.esp + 0x1Cu;  // 0049BA6E lea ecx, [esp+0x1C]
    W32(c.esp + 0x70u, 0xFFFFFFFFu);  // 0049BA72 mov dword ptr [esp+0x70], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0049BA7F);  // 0049BA7A call 0x0011D640
    Push(c, c.ecx);  // 0049BA7F push ecx
    c.eax = c.esp;  // 0049BA80 mov eax, esp
    W32(c.eax, c.ebp);  // 0049BA82 mov [eax], ebp
    W32(c.esp + 0x14u, c.esp);  // 0049BA84 mov [esp+0x14], esp
    c.eax = 0x54E3B2B6u;  // 0049BA88 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 0049BA8D push eax
    Push(c, c.ecx);  // 0049BA8E push ecx
    c.eax = c.esp;  // 0049BA8F mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0049BA91 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 0049BA95 mov [eax], esi
    CallAt(c, 0x00478310, 0x0049BA9C);  // 0049BA97 call 0x00478310
    c.esp = c.esp + 0xCu;  // 0049BA9C add esp, 0x0C
    c.ebx = c.ebx + 1u;  // 0049BA9F inc ebx
    c.eax = 0u;  // 0049BAA0 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ebx) < int32_t(0x2u)) ? 1u : 0u);  // 0049BAA5 setl al
    if (c.eax != 0) goto loc_0049B990;  // 0049BAAA jnz 0x0049B990
    Push(c, c.ecx);  // 0049BAB0 push ecx
    c.ecx = c.esp;  // 0049BAB1 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 0049BAB3 mov [esp+0x24], esp
    Push(c, 0x7FB720u);  // 0049BAB7 push 0x7FB720
    CallAt(c, 0x0011EB50, 0x0049BAC1);  // 0049BABC call 0x0011EB50
    c.edx = R32(0x921D04u);  // 0049BAC1 mov edx, [0x00921D04]
    Push(c, c.ecx);  // 0049BAC7 push ecx
    c.ecx = R32(c.edx + 0x850u);  // 0049BAC8 mov ecx, [edx+0x850]
    c.eax = c.esp;  // 0049BACE mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0049BAD0 mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 0049BAD4 mov [eax], ecx
    CallAt(c, 0x00474FA0, 0x0049BADB);  // 0049BAD6 call 0x00474FA0
    c.esp = c.esp + 0x8u;  // 0049BADB add esp, 0x08
    c.edx = c.esp + 0x1Cu;  // 0049BADE lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0049BAE2 push edx
    c.ecx = c.esp + 0x7Cu;  // 0049BAE3 lea ecx, [esp+0x7C]
    CallAt(c, 0x0011A170, 0x0049BAEC);  // 0049BAE7 call 0x0011A170
    Push(c, c.eax);  // 0049BAEC push eax
    c.eax = c.esp + 0x24u;  // 0049BAED lea eax, [esp+0x24]
    c.ebx = 0x13C3DEC5u;  // 0049BAF1 mov ebx, 0x13C3DEC5
    Push(c, c.eax);  // 0049BAF6 push eax
    W32(c.esp + 0x78u, 0x2u);  // 0049BAF7 mov dword ptr [esp+0x78], 0x02
    W32(c.esp + 0x80u, c.ebx);  // 0049BAFF mov [esp+0x80], ebx
    CallAt(c, 0x0011D8B0, 0x0049BB0B);  // 0049BB06 call 0x0011D8B0
    c.ecx = R32(0x921D04u);  // 0049BB0B mov ecx, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 0049BB11 add esp, 0x08
    Push(c, c.eax);  // 0049BB14 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0049BB15 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x0049BB20);  // 0049BB1B call 0x004641E0
    c.ecx = c.esp + 0x78u;  // 0049BB20 lea ecx, [esp+0x78]
    Push(c, c.ecx);  // 0049BB24 push ecx
    c.edi = c.eax;  // 0049BB25 mov edi, eax
    c.edx = c.esp + 0x80u;  // 0049BB27 lea edx, [esp+0x80]
    Push(c, c.edx);  // 0049BB2E push edx
    c.ecx = c.edi;  // 0049BB2F mov ecx, edi
    CallAt(c, 0x0045E6D0, 0x0049BB36);  // 0049BB31 call 0x0045E6D0
    c.ecx = R32(c.edi + 0x8u);  // 0049BB36 mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x7Cu);  // 0049BB39 mov eax, [esp+0x7C]
    if (c.eax == c.ecx) {  // 0049BB3F jnz 0x0049BB60
        c.eax = c.esp + 0x24u;  // 0049BB41 lea eax, [esp+0x24]
        Push(c, c.eax);  // 0049BB45 push eax
        c.ecx = c.esp + 0x30u;  // 0049BB46 lea ecx, [esp+0x30]
        Push(c, c.ecx);  // 0049BB4A push ecx
        c.ecx = c.edi;  // 0049BB4B mov ecx, edi
        W32(c.esp + 0x2Cu, c.ebx);  // 0049BB4D mov [esp+0x2C], ebx
        W32(c.esp + 0x30u, 0x0u);  // 0049BB51 mov dword ptr [esp+0x30], 0x00
        CallAt(c, 0x004608A0, 0x0049BB5E);  // 0049BB59 call 0x004608A0
        c.eax = R32(c.eax);  // 0049BB5E mov eax, [eax]
    }
    c.edi = R32(c.eax + 0xCu);  // 0049BB60 mov edi, [eax+0x0C]
    c.edx = c.esp + 0x5Cu;  // 0049BB63 lea edx, [esp+0x5C]
    Push(c, c.esi);  // 0049BB67 push esi
    Push(c, c.edx);  // 0049BB68 push edx
    CallAt(c, R32(0x922BA0u), 0x0049BB6F);  // 0049BB69 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 0049BB6F mov ecx, [eax]
    W32(c.esp + 0x4Cu, c.ecx);  // 0049BB71 mov [esp+0x4C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0049BB75 mov edx, [eax+0x04]
    W32(c.esp + 0x50u, c.edx);  // 0049BB78 mov [esp+0x50], edx
    c.eax = R32(c.eax + 0x8u);  // 0049BB7C mov eax, [eax+0x08]
    c.ecx = c.esp + 0x58u;  // 0049BB7F lea ecx, [esp+0x58]
    Push(c, c.esi);  // 0049BB83 push esi
    Push(c, c.ecx);  // 0049BB84 push ecx
    W32(c.esp + 0x5Cu, c.eax);  // 0049BB85 mov [esp+0x5C], eax
    CallAt(c, R32(0x922B20u), 0x0049BB8F);  // 0049BB89 call [0x00922B20]
    c.edx = R32(c.eax);  // 0049BB8F mov edx, [eax]
    W32(c.esp + 0x48u, c.edx);  // 0049BB91 mov [esp+0x48], edx
    c.ecx = R32(c.eax + 0x4u);  // 0049BB95 mov ecx, [eax+0x04]
    W32(c.esp + 0x4Cu, c.ecx);  // 0049BB98 mov [esp+0x4C], ecx
    c.edx = R32(c.eax + 0x8u);  // 0049BB9C mov edx, [eax+0x08]
    Push(c, c.edi);  // 0049BB9F push edi
    c.eax = c.esp + 0x58u;  // 0049BBA0 lea eax, [esp+0x58]
    Push(c, c.eax);  // 0049BBA4 push eax
    c.ecx = c.esp + 0x50u;  // 0049BBA5 lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 0049BBA9 push ecx
    Push(c, 0x54E3B2B6u);  // 0049BBAA push 0x54E3B2B6
    Push(c, c.esi);  // 0049BBAF push esi
    W32(c.esp + 0x64u, c.edx);  // 0049BBB0 mov [esp+0x64], edx
    CallAt(c, R32(0x9224C0u), 0x0049BBBA);  // 0049BBB4 call [0x009224C0]
    c.edi = c.edi | 0xFFFFFFFFu;  // 0049BBBA or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x24u;  // 0049BBBD add esp, 0x24
    c.ecx = c.esp + 0x1Cu;  // 0049BBC0 lea ecx, [esp+0x1C]
    W32(c.esp + 0x70u, c.edi);  // 0049BBC4 mov [esp+0x70], edi
    CallAt(c, 0x0011D640, 0x0049BBCD);  // 0049BBC8 call 0x0011D640
    Push(c, c.ecx);  // 0049BBCD push ecx
    c.eax = c.esp;  // 0049BBCE mov eax, esp
    W32(c.eax, c.ebp);  // 0049BBD0 mov [eax], ebp
    W32(c.esp + 0x24u, c.esp);  // 0049BBD2 mov [esp+0x24], esp
    c.eax = 0x54E3B2B6u;  // 0049BBD6 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 0049BBDB push eax
    Push(c, c.ecx);  // 0049BBDC push ecx
    c.eax = c.esp;  // 0049BBDD mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0049BBDF mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 0049BBE3 mov [eax], esi
    CallAt(c, 0x00478310, 0x0049BBEA);  // 0049BBE5 call 0x00478310
    c.esp = c.esp + 0xCu;  // 0049BBEA add esp, 0x0C
    Push(c, 0x82DDA8u);  // 0049BBED push 0x82DDA8
    c.ecx = c.esp + 0x84u;  // 0049BBF2 lea ecx, [esp+0x84]
    CallAt(c, 0x0011EB50, 0x0049BBFE);  // 0049BBF9 call 0x0011EB50
    c.ebx = 0x3u;  // 0049BBFE mov ebx, 0x03
    Push(c, 0x7FB700u);  // 0049BC03 push 0x7FB700
    c.ecx = c.esp + 0x80u;  // 0049BC08 lea ecx, [esp+0x80]
    W32(c.esp + 0x74u, c.ebx);  // 0049BC0F mov [esp+0x74], ebx
    CallAt(c, 0x0011EB50, 0x0049BC18);  // 0049BC13 call 0x0011EB50
    Push(c, 0x0u);  // 0049BC18 push 0x00
    Push(c, 0x0u);  // 0049BC1A push 0x00
    c.edx = c.esp + 0x88u;  // 0049BC1C lea edx, [esp+0x88]
    Push(c, c.edx);  // 0049BC23 push edx
    c.eax = c.esp + 0x88u;  // 0049BC24 lea eax, [esp+0x88]
    Push(c, c.eax);  // 0049BC2B push eax
    W8(c.esp + 0x80u, uint8_t(0x4u));  // 0049BC2C mov byte ptr [esp+0x80], 0x04
    CallAt(c, R32(0x9221CCu), 0x0049BC3A);  // 0049BC34 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0049BC3A add esp, 0x10
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x78u, c.eax);  // 0049BC3F mov [esp+0x78], eax
    if (ua == ub) {  // 0049BC43 jnz 0x0049BC4D
        W32(c.esp + 0x78u, 0x0u);  // 0049BC45 mov dword ptr [esp+0x78], 0x00
    }
    c.ecx = c.esp + 0x78u;  // 0049BC4D lea ecx, [esp+0x78]
    Push(c, c.ecx);  // 0049BC51 push ecx
    Push(c, c.esi);  // 0049BC52 push esi
    CallAt(c, R32(0x922688u), 0x0049BC59);  // 0049BC53 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0049BC59 add esp, 0x08
    c.ecx = c.esp + 0x7Cu;  // 0049BC5C lea ecx, [esp+0x7C]
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 0049BC60 mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x0049BC69);  // 0049BC64 call 0x0011D640
    c.ecx = c.esp + 0x80u;  // 0049BC69 lea ecx, [esp+0x80]
    W32(c.esp + 0x70u, c.edi);  // 0049BC70 mov [esp+0x70], edi
    CallAt(c, 0x0011D640, 0x0049BC79);  // 0049BC74 call 0x0011D640
    c.eax = R32(0x921D04u);  // 0049BC79 mov eax, [0x00921D04]
    if (c.eax != 0) {  // 0049BC80 jz 0x0049BC87
        c.eax = c.eax + 0x4u;  // 0049BC82 add eax, 0x04
        goto loc_0049BC89;  // 0049BC85 jmp 0x0049BC89
    }
    c.eax = 0u;  // 0049BC87 xor eax, eax
loc_0049BC89:
    c.edx = R32(c.eax);  // 0049BC89 mov edx, [eax]
    Push(c, 0xE92ADFF1u);  // 0049BC8B push 0xE92ADFF1
    Push(c, c.edx);  // 0049BC90 push edx
    CallAt(c, R32(0x9221A4u), 0x0049BC97);  // 0049BC91 call [0x009221A4]
    Push(c, 0x3F000000u);  // 0049BC97 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x0049BCA1);  // 0049BC9C call 0x0011E4F0
    Push(c, 0x0u);  // 0049BCA1 push 0x00
    Push(c, 0x0u);  // 0049BCA3 push 0x00
    Push(c, 0x0u);  // 0049BCA5 push 0x00
    Push(c, c.esi);  // 0049BCA7 push esi
    CallAt(c, R32(0x9223A0u), 0x0049BCAE);  // 0049BCA8 call [0x009223A0]
    c.ecx = R32(c.esp + 0x84u);  // 0049BCAE mov ecx, [esp+0x84]
    c.esp = c.esp + 0x1Cu;  // 0049BCB5 add esp, 0x1C
    c.edi = Pop(c);  // 0049BCB8 pop edi
    c.esi = Pop(c);  // 0049BCB9 pop esi
    c.ebp = Pop(c);  // 0049BCBA pop ebp
    W32(c.fs_base, c.ecx);  // 0049BCBB mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0049BCC2 pop ebx
    c.esp = c.esp + 0x64u;  // 0049BCC3 add esp, 0x64
    return Ret(c);  // 0049BCC6 ret
}

// BroLvl_oran_Event4StartHangars (0049BCD0): calls BroScr_SetPoseMovement, the script interface's Actor_SetAllowedStances, the script interface's ScrActor_SetFloat_130c, the script interface's GScr_GetEntArray ("trigger_event4_start_hangers"), Scr_WaitTill, ScrCall_GScr_GetCvar ("checkpoint"), the script interface's GScr_SaveCheckpoint ("hangers_start", "hangers_start"), the script interface's GScr_GetEntArray ("door_dinning_0"), BroLvl_oran_ScrEnt_GetTargetname_HashScriptString, the script interface's GScr_FindZone ("oran_zone02"), the script interface's GameApi_SetFloat34AndBump, the script interface's GScr_FindZone ("oran_zone02"), Scr_WaitOnObjectNoFlag, the script interface's GScr_FindZone ("oran_zone06a"), the script interface's GameApi_SetFloat34AndBump, Scr_Wait, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, BroLvl_oran_Call_474FA0 ("ORA_E04L01_HAW_SeeThoseHa"), Scr_WaitTill, Scr_Wait, Scr_GetEntArray ("event4_hanger1_stair_spawners"), the script interface's Scr_RandomInt (2 times), DynArray_Resize (2 times), the script interface's GScr_ForceSpawn, DynArray_Resize, the script interface's GScr_ForceSpawn, the script interface's GScr_GetNode ("targetname", "node_hawkins_to_hangers"), the script interface's GScr_SetGoalPosFromNode, the script interface's Actor_SetAllowedStances, Scr_WaitTill, the script interface's GScr_Delete, BroLvl_oran_GetEntArray_DynArray_Resize ("event3_entities"), Scr_Free; in an SEH frame, its script strings released
void BroLvl_oran_Event4StartHangars(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0049BCD0 push 0xFFFFFFFF
    Push(c, 0x341EADu);  // 0049BCD2 push 0x341EAD
    c.eax = R32(c.fs_base);  // 0049BCD7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0049BCDD push eax
    W32(c.fs_base, c.esp);  // 0049BCDE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x50u;  // 0049BCE5 sub esp, 0x50
    Push(c, c.ebx);  // 0049BCE8 push ebx
    Push(c, c.ebp);  // 0049BCE9 push ebp
    Push(c, c.esi);  // 0049BCEA push esi
    Push(c, c.edi);  // 0049BCEB push edi
    c.eax = 0x385D90u;  // 0049BCEC mov eax, 0x385D90
    Push(c, c.eax);  // 0049BCF1 push eax
    c.ecx = 0x70B89A4u;  // 0049BCF2 mov ecx, 0x70B89A4
    Push(c, c.ecx);  // 0049BCF7 push ecx
    Push(c, c.ecx);  // 0049BCF8 push ecx
    c.ecx = R32(0x921D04u);  // 0049BCF9 mov ecx, [0x00921D04]
    c.edx = R32(c.ecx + 0x85Cu);  // 0049BCFF mov edx, [ecx+0x85C]
    c.eax = c.esp;  // 0049BD05 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 0049BD07 mov [esp+0x30], esp
    W32(c.eax, c.edx);  // 0049BD0B mov [eax], edx
    CallAt(c, 0x001A00C0, 0x0049BD12);  // 0049BD0D call 0x001A00C0
    c.eax = R32(0x921D04u);  // 0049BD12 mov eax, [0x00921D04]
    c.eax = R32(c.eax + 0x85Cu);  // 0049BD17 mov eax, [eax+0x85C]
    Push(c, 0x70B89A4u);  // 0049BD1D push 0x70B89A4
    Push(c, 0x70B89A4u);  // 0049BD22 push 0x70B89A4
    Push(c, 0x70B89A4u);  // 0049BD27 push 0x70B89A4
    Push(c, c.eax);  // 0049BD2C push eax
    CallAt(c, R32(0x922710u), 0x0049BD33);  // 0049BD2D call [0x00922710]
    c.ecx = R32(0x921D04u);  // 0049BD33 mov ecx, [0x00921D04]
    c.edx = R32(c.ecx + 0x85Cu);  // 0049BD39 mov edx, [ecx+0x85C]
    c.edi = 0u;  // 0049BD3F xor edi, edi
    Push(c, c.edi);  // 0049BD41 push edi
    Push(c, c.edx);  // 0049BD42 push edx
    CallAt(c, R32(0x922D54u), 0x0049BD49);  // 0049BD43 call [0x00922D54]
    c.esp = c.esp + 0x24u;  // 0049BD49 add esp, 0x24
    Push(c, 0x7FB7E8u);  // 0049BD4C push 0x7FB7E8
    c.ecx = c.esp + 0x14u;  // 0049BD51 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0049BD5A);  // 0049BD55 call 0x0011EB50
    c.eax = 0xE2A210CFu;  // 0049BD5A mov eax, 0xE2A210CF
    Push(c, c.eax);  // 0049BD5F push eax
    Push(c, c.ecx);  // 0049BD60 push ecx
    W32(c.esp + 0x2Cu, c.esp);  // 0049BD61 mov [esp+0x2C], esp
    c.esi = c.esp;  // 0049BD65 mov esi, esp
    Push(c, c.edi);  // 0049BD67 push edi
    Push(c, c.edi);  // 0049BD68 push edi
    Push(c, c.edi);  // 0049BD69 push edi
    c.eax = c.esp + 0x24u;  // 0049BD6A lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 0049BD6E push 0xD786B4C
    Push(c, c.eax);  // 0049BD73 push eax
    W32(c.esp + 0x84u, c.edi);  // 0049BD74 mov [esp+0x84], edi
    CallAt(c, R32(0x9221C4u), 0x0049BD81);  // 0049BD7B call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0049BD81 add esp, 0x14
    W32(c.esi, c.eax);  // 0049BD84 mov [esi], eax
    CallAt(c, 0x0011E570, 0x0049BD8B);  // 0049BD86 call 0x0011E570
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 0049BD8B or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 0049BD8E add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0049BD91 lea ecx, [esp+0x10]
    W32(c.esp + 0x68u, c.ebp);  // 0049BD95 mov [esp+0x68], ebp
    CallAt(c, 0x0011D640, 0x0049BD9E);  // 0049BD99 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0049BD9E lea ecx, [esp+0x10]
    Push(c, 0x8353B8u);  // 0049BDA2 push 0x8353B8
    Push(c, c.ecx);  // 0049BDA7 push ecx
    CallAt(c, 0x0011A6B0, 0x0049BDAD);  // 0049BDA8 call 0x0011A6B0
    Push(c, 0x7FB7D8u);  // 0049BDAD push 0x7FB7D8
    Push(c, c.eax);  // 0049BDB2 push eax
    W32(c.esp + 0x78u, 0x1u);  // 0049BDB3 mov dword ptr [esp+0x78], 0x01
    CallAt(c, 0x0011D7C0, 0x0049BDC0);  // 0049BDBB call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 0049BDC0 add esp, 0x10
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0049BDC3 mov bl, al
    SetLow8(c.ebx, 0u - (c.ebx & 0xFF));  // 0049BDC5 neg bl
    SetLow8(c.ebx, (c.ebx & 0xFF) != 0 ? 0xFFu : 0u);  // 0049BDC7 sbb bl, bl (the carry of neg bl: it was not 0)
    c.ecx = c.esp + 0x10u;  // 0049BDC9 lea ecx, [esp+0x10]
    SetLow8(c.ebx, (c.ebx & 0xFF) + 1u);  // 0049BDCD inc bl
    W32(c.esp + 0x68u, c.ebp);  // 0049BDCF mov [esp+0x68], ebp
    CallAt(c, 0x0011D640, 0x0049BDD8);  // 0049BDD3 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_0049BE18;  // 0049BDDA jz 0x0049BE18
    Push(c, 0x7FB7D8u);  // 0049BDDC push 0x7FB7D8
    c.ecx = c.esp + 0x14u;  // 0049BDE1 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0049BDEA);  // 0049BDE5 call 0x0011EB50
    c.eax = R32(c.esp + 0x10u);  // 0049BDEA mov eax, [esp+0x10]
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x68u, 0x2u);  // 0049BDF0 mov dword ptr [esp+0x68], 0x02
    if (ua != ub) {  // 0049BDF8 jz 0x0049BDFF
        c.eax = c.eax + 0x6u;  // 0049BDFA add eax, 0x06
        goto loc_0049BE01;  // 0049BDFD jmp 0x0049BE01
    }
    c.eax = 0u;  // 0049BDFF xor eax, eax
loc_0049BE01:
    Push(c, c.eax);  // 0049BE01 push eax
    CallAt(c, R32(0x922320u), 0x0049BE08);  // 0049BE02 call [0x00922320]
    c.esp = c.esp + 0x4u;  // 0049BE08 add esp, 0x04
    c.ecx = c.esp + 0x10u;  // 0049BE0B lea ecx, [esp+0x10]
    W32(c.esp + 0x68u, c.ebp);  // 0049BE0F mov [esp+0x68], ebp
    CallAt(c, 0x0011D640, 0x0049BE18);  // 0049BE13 call 0x0011D640
loc_0049BE18:
    Push(c, 0x7FB7C8u);  // 0049BE18 push 0x7FB7C8
    c.ecx = c.esp + 0x14u;  // 0049BE1D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0049BE26);  // 0049BE21 call 0x0011EB50
    Push(c, c.ecx);  // 0049BE26 push ecx
    W32(c.esp + 0x28u, c.esp);  // 0049BE27 mov [esp+0x28], esp
    c.esi = c.esp;  // 0049BE2B mov esi, esp
    Push(c, c.edi);  // 0049BE2D push edi
    Push(c, c.edi);  // 0049BE2E push edi
    Push(c, c.edi);  // 0049BE2F push edi
    c.edx = c.esp + 0x20u;  // 0049BE30 lea edx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 0049BE34 push 0xD786B4C
    Push(c, c.edx);  // 0049BE39 push edx
    W32(c.esp + 0x80u, 0x3u);  // 0049BE3A mov dword ptr [esp+0x80], 0x03
    CallAt(c, R32(0x9221C4u), 0x0049BE4B);  // 0049BE45 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0049BE4B add esp, 0x14
    W32(c.esi, c.eax);  // 0049BE4E mov [esi], eax
    CallAt(c, 0x004910B0, 0x0049BE55);  // 0049BE50 call 0x004910B0
    c.esp = c.esp + 0x4u;  // 0049BE55 add esp, 0x04
    c.ecx = c.esp + 0x10u;  // 0049BE58 lea ecx, [esp+0x10]
    W32(c.esp + 0x68u, c.ebp);  // 0049BE5C mov [esp+0x68], ebp
    CallAt(c, 0x0011D640, 0x0049BE65);  // 0049BE60 call 0x0011D640
    Push(c, 0x7FB7BCu);  // 0049BE65 push 0x7FB7BC
    c.ecx = c.esp + 0x14u;  // 0049BE6A lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0049BE73);  // 0049BE6E call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 0049BE73 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0049BE77 push eax
    W32(c.esp + 0x6Cu, 0x4u);  // 0049BE78 mov dword ptr [esp+0x6C], 0x04
    CallAt(c, R32(0x922494u), 0x0049BE86);  // 0049BE80 call [0x00922494]
    Push(c, 0xBF800000u);  // 0049BE86 push 0xBF800000
    Push(c, c.eax);  // 0049BE8B push eax
    CallAt(c, R32(0x9224A4u), 0x0049BE92);  // 0049BE8C call [0x009224A4]
    c.esp = c.esp + 0xCu;  // 0049BE92 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 0049BE95 lea ecx, [esp+0x10]
    W32(c.esp + 0x68u, c.ebp);  // 0049BE99 mov [esp+0x68], ebp
    CallAt(c, 0x0011D640, 0x0049BEA2);  // 0049BE9D call 0x0011D640
    Push(c, 0x7FB7BCu);  // 0049BEA2 push 0x7FB7BC
    c.ecx = c.esp + 0x14u;  // 0049BEA7 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0049BEB0);  // 0049BEAB call 0x0011EB50
    c.ecx = c.esp + 0x10u;  // 0049BEB0 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0049BEB4 push ecx
    W32(c.esp + 0x6Cu, 0x5u);  // 0049BEB5 mov dword ptr [esp+0x6C], 0x05
    CallAt(c, R32(0x922494u), 0x0049BEC3);  // 0049BEBD call [0x00922494]
    Push(c, c.eax);  // 0049BEC3 push eax
    CallAt(c, 0x0011E7C0, 0x0049BEC9);  // 0049BEC4 call 0x0011E7C0
    c.esp = c.esp + 0x8u;  // 0049BEC9 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0049BECC lea ecx, [esp+0x10]
    W32(c.esp + 0x68u, c.ebp);  // 0049BED0 mov [esp+0x68], ebp
    CallAt(c, 0x0011D640, 0x0049BED9);  // 0049BED4 call 0x0011D640
    Push(c, 0x7F95E4u);  // 0049BED9 push 0x7F95E4
    c.ecx = c.esp + 0x14u;  // 0049BEDE lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0049BEE7);  // 0049BEE2 call 0x0011EB50
    c.edx = c.esp + 0x10u;  // 0049BEE7 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0049BEEB push edx
    W32(c.esp + 0x6Cu, 0x6u);  // 0049BEEC mov dword ptr [esp+0x6C], 0x06
    CallAt(c, R32(0x922494u), 0x0049BEFA);  // 0049BEF4 call [0x00922494]
    Push(c, c.edi);  // 0049BEFA push edi
    Push(c, c.eax);  // 0049BEFB push eax
    CallAt(c, R32(0x9224A4u), 0x0049BF02);  // 0049BEFC call [0x009224A4]
    c.esp = c.esp + 0xCu;  // 0049BF02 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 0049BF05 lea ecx, [esp+0x10]
    W32(c.esp + 0x68u, c.ebp);  // 0049BF09 mov [esp+0x68], ebp
    CallAt(c, 0x0011D640, 0x0049BF12);  // 0049BF0D call 0x0011D640
    Push(c, 0x3F800000u);  // 0049BF12 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0049BF1C);  // 0049BF17 call 0x0011E4F0
    c.ecx = R32(0x921D04u);  // 0049BF1C mov ecx, [0x00921D04]
    c.esp = c.esp + 0x4u;  // 0049BF22 add esp, 0x04
    c.eax = c.esp + 0x10u;  // 0049BF25 lea eax, [esp+0x10]
    c.ebp = 0xE82AA9A7u;  // 0049BF29 mov ebp, 0xE82AA9A7
    c.ebx = 0x18F3A8CEu;  // 0049BF2E mov ebx, 0x18F3A8CE
    Push(c, c.eax);  // 0049BF33 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0049BF34 add ecx, 0x19C
    W32(c.esp + 0x28u, c.ebp);  // 0049BF3A mov [esp+0x28], ebp
    W32(c.esp + 0x14u, c.ebx);  // 0049BF3E mov [esp+0x14], ebx
    CallAt(c, 0x004641E0, 0x0049BF47);  // 0049BF42 call 0x004641E0
    c.ecx = c.esp + 0x24u;  // 0049BF47 lea ecx, [esp+0x24]
    c.esi = c.eax;  // 0049BF4B mov esi, eax
    Push(c, c.ecx);  // 0049BF4D push ecx
    c.edx = c.esp + 0x24u;  // 0049BF4E lea edx, [esp+0x24]
    Push(c, c.edx);  // 0049BF52 push edx
    c.ecx = c.esi;  // 0049BF53 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0049BF5A);  // 0049BF55 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 0049BF5A mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x20u);  // 0049BF5D mov eax, [esp+0x20]
    if (c.eax == c.ecx) {  // 0049BF63 jnz 0x0049BF80
        c.eax = c.esp + 0x24u;  // 0049BF65 lea eax, [esp+0x24]
        Push(c, c.eax);  // 0049BF69 push eax
        c.ecx = c.esp + 0x14u;  // 0049BF6A lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0049BF6E push ecx
        c.ecx = c.esi;  // 0049BF6F mov ecx, esi
        W32(c.esp + 0x2Cu, c.ebp);  // 0049BF71 mov [esp+0x2C], ebp
        W32(c.esp + 0x30u, c.edi);  // 0049BF75 mov [esp+0x30], edi
        CallAt(c, 0x004608A0, 0x0049BF7E);  // 0049BF79 call 0x004608A0
        c.eax = R32(c.eax);  // 0049BF7E mov eax, [eax]
    }
    c.edx = R32(0x921D04u);  // 0049BF80 mov edx, [0x00921D04]
    c.esi = R32(c.eax + 0xCu);  // 0049BF86 mov esi, [eax+0x0C]
    c.eax = R32(c.edx + 0x85Cu);  // 0049BF89 mov eax, [edx+0x85C]
    Push(c, c.eax);  // 0049BF8F push eax
    c.ecx = c.esp + 0x28u;  // 0049BF90 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0049BF94 push ecx
    CallAt(c, R32(0x922BA0u), 0x0049BF9B);  // 0049BF95 call [0x00922BA0]
    c.edx = R32(c.eax);  // 0049BF9B mov edx, [eax]
    W32(c.esp + 0x44u, c.edx);  // 0049BF9D mov [esp+0x44], edx
    c.ecx = R32(c.eax + 0x4u);  // 0049BFA1 mov ecx, [eax+0x04]
    W32(c.esp + 0x48u, c.ecx);  // 0049BFA4 mov [esp+0x48], ecx
    c.edx = R32(c.eax + 0x8u);  // 0049BFA8 mov edx, [eax+0x08]
    c.eax = R32(0x921D04u);  // 0049BFAB mov eax, [0x00921D04]
    W32(c.esp + 0x4Cu, c.edx);  // 0049BFB0 mov [esp+0x4C], edx
    c.ecx = R32(c.eax + 0x85Cu);  // 0049BFB4 mov ecx, [eax+0x85C]
    Push(c, c.ecx);  // 0049BFBA push ecx
    c.edx = c.esp + 0x60u;  // 0049BFBB lea edx, [esp+0x60]
    Push(c, c.edx);  // 0049BFBF push edx
    CallAt(c, R32(0x922B20u), 0x0049BFC6);  // 0049BFC0 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0049BFC6 mov ecx, [eax]
    W32(c.esp + 0x58u, c.ecx);  // 0049BFC8 mov [esp+0x58], ecx
    c.edx = R32(c.eax + 0x4u);  // 0049BFCC mov edx, [eax+0x04]
    c.ecx = R32(0x921D04u);  // 0049BFCF mov ecx, [0x00921D04]
    W32(c.esp + 0x5Cu, c.edx);  // 0049BFD5 mov [esp+0x5C], edx
    c.eax = R32(c.eax + 0x8u);  // 0049BFD9 mov eax, [eax+0x08]
    Push(c, c.esi);  // 0049BFDC push esi
    W32(c.esp + 0x64u, c.eax);  // 0049BFDD mov [esp+0x64], eax
    c.eax = R32(c.ecx + 0x85Cu);  // 0049BFE1 mov eax, [ecx+0x85C]
    c.edx = c.esp + 0x50u;  // 0049BFE7 lea edx, [esp+0x50]
    Push(c, c.edx);  // 0049BFEB push edx
    c.ecx = c.esp + 0x60u;  // 0049BFEC lea ecx, [esp+0x60]
    Push(c, c.ecx);  // 0049BFF0 push ecx
    Push(c, 0x54E3B2B6u);  // 0049BFF1 push 0x54E3B2B6
    Push(c, c.eax);  // 0049BFF6 push eax
    CallAt(c, R32(0x9224C0u), 0x0049BFFD);  // 0049BFF7 call [0x009224C0]
    c.edx = R32(0x921D04u);  // 0049BFFD mov edx, [0x00921D04]
    c.esp = c.esp + 0x24u;  // 0049C003 add esp, 0x24
    c.eax = 0x54E3B2B6u;  // 0049C006 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 0049C00B push eax
    Push(c, c.ecx);  // 0049C00C push ecx
    c.ecx = R32(c.edx + 0x85Cu);  // 0049C00D mov ecx, [edx+0x85C]
    c.eax = c.esp;  // 0049C013 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0049C015 mov [esp+0x2C], esp
    W32(c.eax, c.ecx);  // 0049C019 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0049C020);  // 0049C01B call 0x0011E570
    c.ecx = R32(0x921D04u);  // 0049C020 mov ecx, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 0049C026 add esp, 0x08
    c.edx = c.esp + 0x24u;  // 0049C029 lea edx, [esp+0x24]
    c.ebp = 0x4DC98FA7u;  // 0049C02D mov ebp, 0x4DC98FA7
    Push(c, c.edx);  // 0049C032 push edx
    c.ecx = c.ecx + 0x19Cu;  // 0049C033 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebp);  // 0049C039 mov [esp+0x14], ebp
    W32(c.esp + 0x28u, c.ebx);  // 0049C03D mov [esp+0x28], ebx
    CallAt(c, 0x004641E0, 0x0049C046);  // 0049C041 call 0x004641E0
    c.esi = c.eax;  // 0049C046 mov esi, eax
    c.eax = c.esp + 0x10u;  // 0049C048 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0049C04C push eax
    c.ecx = c.esp + 0x28u;  // 0049C04D lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0049C051 push ecx
    c.ecx = c.esi;  // 0049C052 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0049C059);  // 0049C054 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 0049C059 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x24u);  // 0049C05C mov eax, [esp+0x24]
    if (c.eax == c.ecx) {  // 0049C062 jnz 0x0049C07F
        c.edx = c.esp + 0x24u;  // 0049C064 lea edx, [esp+0x24]
        Push(c, c.edx);  // 0049C068 push edx
        c.eax = c.esp + 0x14u;  // 0049C069 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0049C06D push eax
        c.ecx = c.esi;  // 0049C06E mov ecx, esi
        W32(c.esp + 0x2Cu, c.ebp);  // 0049C070 mov [esp+0x2C], ebp
        W32(c.esp + 0x30u, c.edi);  // 0049C074 mov [esp+0x30], edi
        CallAt(c, 0x004608A0, 0x0049C07D);  // 0049C078 call 0x004608A0
        c.eax = R32(c.eax);  // 0049C07D mov eax, [eax]
    }
    c.ecx = R32(0x921D04u);  // 0049C07F mov ecx, [0x00921D04]
    c.edx = R32(c.ecx + 0x85Cu);  // 0049C085 mov edx, [ecx+0x85C]
    c.esi = R32(c.eax + 0xCu);  // 0049C08B mov esi, [eax+0x0C]
    Push(c, c.edx);  // 0049C08E push edx
    c.eax = c.esp + 0x58u;  // 0049C08F lea eax, [esp+0x58]
    Push(c, c.eax);  // 0049C093 push eax
    CallAt(c, R32(0x922BA0u), 0x0049C09A);  // 0049C094 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 0049C09A mov ecx, [eax]
    W32(c.esp + 0x50u, c.ecx);  // 0049C09C mov [esp+0x50], ecx
    c.edx = R32(c.eax + 0x4u);  // 0049C0A0 mov edx, [eax+0x04]
    c.ecx = R32(0x921D04u);  // 0049C0A3 mov ecx, [0x00921D04]
    W32(c.esp + 0x54u, c.edx);  // 0049C0A9 mov [esp+0x54], edx
    c.eax = R32(c.eax + 0x8u);  // 0049C0AD mov eax, [eax+0x08]
    W32(c.esp + 0x58u, c.eax);  // 0049C0B0 mov [esp+0x58], eax
    c.edx = R32(c.ecx + 0x85Cu);  // 0049C0B4 mov edx, [ecx+0x85C]
    Push(c, c.edx);  // 0049C0BA push edx
    c.eax = c.esp + 0x30u;  // 0049C0BB lea eax, [esp+0x30]
    Push(c, c.eax);  // 0049C0BF push eax
    CallAt(c, R32(0x922B20u), 0x0049C0C6);  // 0049C0C0 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0049C0C6 mov ecx, [eax]
    W32(c.esp + 0x4Cu, c.ecx);  // 0049C0C8 mov [esp+0x4C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0049C0CC mov edx, [eax+0x04]
    c.ecx = R32(0x921D04u);  // 0049C0CF mov ecx, [0x00921D04]
    W32(c.esp + 0x50u, c.edx);  // 0049C0D5 mov [esp+0x50], edx
    c.eax = R32(c.eax + 0x8u);  // 0049C0D9 mov eax, [eax+0x08]
    Push(c, c.esi);  // 0049C0DC push esi
    W32(c.esp + 0x58u, c.eax);  // 0049C0DD mov [esp+0x58], eax
    c.eax = R32(c.ecx + 0x85Cu);  // 0049C0E1 mov eax, [ecx+0x85C]
    c.edx = c.esp + 0x5Cu;  // 0049C0E7 lea edx, [esp+0x5C]
    Push(c, c.edx);  // 0049C0EB push edx
    c.ecx = c.esp + 0x54u;  // 0049C0EC lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 0049C0F0 push ecx
    Push(c, 0x54E3B2B6u);  // 0049C0F1 push 0x54E3B2B6
    Push(c, c.eax);  // 0049C0F6 push eax
    CallAt(c, R32(0x9224C0u), 0x0049C0FD);  // 0049C0F7 call [0x009224C0]
    c.esp = c.esp + 0x20u;  // 0049C0FD add esp, 0x20
    c.ecx = c.esp;  // 0049C100 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0049C102 mov [esp+0x28], esp
    Push(c, 0x7FB7A0u);  // 0049C106 push 0x7FB7A0
    CallAt(c, 0x0011EB50, 0x0049C110);  // 0049C10B call 0x0011EB50
    c.edx = R32(0x921D04u);  // 0049C110 mov edx, [0x00921D04]
    Push(c, c.ecx);  // 0049C116 push ecx
    c.ecx = R32(c.edx + 0x85Cu);  // 0049C117 mov ecx, [edx+0x85C]
    c.eax = c.esp;  // 0049C11D mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0049C11F mov [esp+0x2C], esp
    W32(c.eax, c.ecx);  // 0049C123 mov [eax], ecx
    CallAt(c, 0x00474FA0, 0x0049C12A);  // 0049C125 call 0x00474FA0
    c.edx = R32(0x921D04u);  // 0049C12A mov edx, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 0049C130 add esp, 0x08
    c.eax = 0x54E3B2B6u;  // 0049C133 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 0049C138 push eax
    Push(c, c.ecx);  // 0049C139 push ecx
    c.ecx = R32(c.edx + 0x85Cu);  // 0049C13A mov ecx, [edx+0x85C]
    c.eax = c.esp;  // 0049C140 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0049C142 mov [esp+0x2C], esp
    W32(c.eax, c.ecx);  // 0049C146 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0049C14D);  // 0049C148 call 0x0011E570
    Push(c, 0x40800000u);  // 0049C14D push 0x40800000
    CallAt(c, 0x0011E4F0, 0x0049C157);  // 0049C152 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 0049C157 add esp, 0x0C
    W32(c.esp + 0x30u, c.edi);  // 0049C15A mov [esp+0x30], edi
    W32(c.esp + 0x34u, c.edi);  // 0049C15E mov [esp+0x34], edi
    W32(c.esp + 0x38u, c.edi);  // 0049C162 mov [esp+0x38], edi
    c.ebx = 0x7u;  // 0049C166 mov ebx, 0x07
    Push(c, 0x7FB780u);  // 0049C16B push 0x7FB780
    c.ecx = c.esp + 0x14u;  // 0049C170 lea ecx, [esp+0x14]
    W32(c.esp + 0x6Cu, c.ebx);  // 0049C174 mov [esp+0x6C], ebx
    CallAt(c, 0x0011EB50, 0x0049C17D);  // 0049C178 call 0x0011EB50
    Push(c, c.edi);  // 0049C17D push edi
    c.edx = c.esp + 0x34u;  // 0049C17E lea edx, [esp+0x34]
    Push(c, c.edx);  // 0049C182 push edx
    c.eax = 0xD786B4Cu;  // 0049C183 mov eax, 0xD786B4C
    Push(c, c.eax);  // 0049C188 push eax
    c.eax = c.esp + 0x1Cu;  // 0049C189 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0049C18D push eax
    W8(c.esp + 0x78u, uint8_t(0x8u));  // 0049C18E mov byte ptr [esp+0x78], 0x08
    CallAt(c, 0x0011F5D0, 0x0049C198);  // 0049C193 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0049C198 add esp, 0x10
    W8(c.esp + 0x68u, uint8_t((c.ebx & 0xFF)));  // 0049C19B mov byte ptr [esp+0x68], bl
    c.ecx = c.esp + 0x10u;  // 0049C19F lea ecx, [esp+0x10]
    CallAt(c, 0x0011D640, 0x0049C1A8);  // 0049C1A3 call 0x0011D640
    Push(c, 0x2u);  // 0049C1A8 push 0x02
    CallAt(c, R32(0x92222Cu), 0x0049C1B0);  // 0049C1AA call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 0049C1B0 add esp, 0x04
    if (c.eax == c.edi) {  // 0049C1B5 jnz 0x0049C1E6
        Push(c, 0x2u);  // 0049C1B7 push 0x02
        CallAt(c, R32(0x92222Cu), 0x0049C1BF);  // 0049C1B9 call [0x0092222C]
        c.esi = c.eax;  // 0049C1BF mov esi, eax
        c.eax = R32(c.esp + 0x3Cu);  // 0049C1C1 mov eax, [esp+0x3C]
        c.esp = c.esp + 0x4u;  // 0049C1C5 add esp, 0x04
        if (c.esi >= c.eax) {  // 0049C1CA jb 0x0049C1DD
            c.edx = c.esi + 0x4u;  // 0049C1CC lea edx, [esi+0x04]
            Push(c, c.edx);  // 0049C1CF push edx
            c.eax = c.esi + 0x1u;  // 0049C1D0 lea eax, [esi+0x01]
            Push(c, c.eax);  // 0049C1D3 push eax
            c.ecx = c.esp + 0x38u;  // 0049C1D4 lea ecx, [esp+0x38]
            CallAt(c, 0x00015A90, 0x0049C1DD);  // 0049C1D8 call 0x00015A90
        }
        c.ecx = R32(c.esp + 0x30u);  // 0049C1DD mov ecx, [esp+0x30]
        c.eax = c.ecx + c.esi * 4;  // 0049C1E1 lea eax, [ecx+esi*4]
        goto loc_0049C227;  // 0049C1E4 jmp 0x0049C227
    }
    if (R32(c.esp + 0x38u) <= c.edi) {  // 0049C1EA jnbe 0x0049C1F9
        Push(c, 0x4u);  // 0049C1EC push 0x04
        Push(c, 0x1u);  // 0049C1EE push 0x01
        c.ecx = c.esp + 0x38u;  // 0049C1F0 lea ecx, [esp+0x38]
        CallAt(c, 0x00015A90, 0x0049C1F9);  // 0049C1F4 call 0x00015A90
    }
    c.edx = R32(c.esp + 0x30u);  // 0049C1F9 mov edx, [esp+0x30]
    c.eax = R32(c.edx);  // 0049C1FD mov eax, [edx]
    Push(c, c.edi);  // 0049C1FF push edi
    Push(c, c.eax);  // 0049C200 push eax
    CallAt(c, R32(0x922520u), 0x0049C207);  // 0049C201 call [0x00922520]
    c.eax = R32(c.esp + 0x40u);  // 0049C207 mov eax, [esp+0x40]
    c.esp = c.esp + 0x8u;  // 0049C20B add esp, 0x08
    if (c.eax <= 0x1u) {  // 0049C211 jnbe 0x0049C220
        Push(c, 0x5u);  // 0049C213 push 0x05
        Push(c, 0x2u);  // 0049C215 push 0x02
        c.ecx = c.esp + 0x38u;  // 0049C217 lea ecx, [esp+0x38]
        CallAt(c, 0x00015A90, 0x0049C220);  // 0049C21B call 0x00015A90
    }
    c.eax = R32(c.esp + 0x30u);  // 0049C220 mov eax, [esp+0x30]
    c.eax = c.eax + 0x4u;  // 0049C224 add eax, 0x04
loc_0049C227:
    c.eax = R32(c.eax);  // 0049C227 mov eax, [eax]
    Push(c, c.edi);  // 0049C229 push edi
    Push(c, c.eax);  // 0049C22A push eax
    CallAt(c, R32(0x922520u), 0x0049C231);  // 0049C22B call [0x00922520]
    c.esp = c.esp + 0x8u;  // 0049C231 add esp, 0x08
    Push(c, 0x82DDA8u);  // 0049C234 push 0x82DDA8
    c.ecx = c.esp + 0x24u;  // 0049C239 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x0049C242);  // 0049C23D call 0x0011EB50
    Push(c, 0x7FB768u);  // 0049C242 push 0x7FB768
    c.ecx = c.esp + 0x20u;  // 0049C247 lea ecx, [esp+0x20]
    W8(c.esp + 0x6Cu, uint8_t(0x9u));  // 0049C24B mov byte ptr [esp+0x6C], 0x09
    CallAt(c, 0x0011EB50, 0x0049C255);  // 0049C250 call 0x0011EB50
    Push(c, c.edi);  // 0049C255 push edi
    Push(c, c.edi);  // 0049C256 push edi
    c.eax = c.esp + 0x28u;  // 0049C257 lea eax, [esp+0x28]
    Push(c, c.eax);  // 0049C25B push eax
    c.ecx = c.esp + 0x28u;  // 0049C25C lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0049C260 push ecx
    W8(c.esp + 0x78u, uint8_t(0xAu));  // 0049C261 mov byte ptr [esp+0x78], 0x0A
    CallAt(c, R32(0x9221CCu), 0x0049C26C);  // 0049C266 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0049C26C add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x18u, c.eax);  // 0049C272 mov [esp+0x18], eax
    if (ua == ub) {  // 0049C276 jnz 0x0049C27C
        W32(c.esp + 0x18u, c.edi);  // 0049C278 mov [esp+0x18], edi
    }
    c.edx = R32(0x921D04u);  // 0049C27C mov edx, [0x00921D04]
    c.eax = R32(c.edx + 0x85Cu);  // 0049C282 mov eax, [edx+0x85C]
    c.ecx = c.esp + 0x18u;  // 0049C288 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0049C28C push ecx
    Push(c, c.eax);  // 0049C28D push eax
    CallAt(c, R32(0x922688u), 0x0049C294);  // 0049C28E call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0049C294 add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 0049C297 lea ecx, [esp+0x1C]
    W8(c.esp + 0x68u, uint8_t(0x9u));  // 0049C29B mov byte ptr [esp+0x68], 0x09
    CallAt(c, 0x0011D640, 0x0049C2A5);  // 0049C2A0 call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 0049C2A5 lea ecx, [esp+0x20]
    W8(c.esp + 0x68u, uint8_t((c.ebx & 0xFF)));  // 0049C2A9 mov byte ptr [esp+0x68], bl
    CallAt(c, 0x0011D640, 0x0049C2B2);  // 0049C2AD call 0x0011D640
    c.edx = R32(0x921D04u);  // 0049C2B2 mov edx, [0x00921D04]
    c.eax = R32(c.edx + 0x85Cu);  // 0049C2B8 mov eax, [edx+0x85C]
    Push(c, 0x738B1A5u);  // 0049C2BE push 0x738B1A5
    Push(c, 0xC1165808u);  // 0049C2C3 push 0xC1165808
    Push(c, 0x70B89A4u);  // 0049C2C8 push 0x70B89A4
    Push(c, c.eax);  // 0049C2CD push eax
    CallAt(c, R32(0x922710u), 0x0049C2D4);  // 0049C2CE call [0x00922710]
    c.esp = c.esp + 0x10u;  // 0049C2D4 add esp, 0x10
    c.eax = 0x32304Cu;  // 0049C2D7 mov eax, 0x32304C
    Push(c, c.eax);  // 0049C2DC push eax
    Push(c, c.ecx);  // 0049C2DD push ecx
    c.ecx = R32(0x921D04u);  // 0049C2DE mov ecx, [0x00921D04]
    c.edx = R32(c.ecx + 0x85Cu);  // 0049C2E4 mov edx, [ecx+0x85C]
    c.eax = c.esp;  // 0049C2EA mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0049C2EC mov [esp+0x2C], esp
    W32(c.eax, c.edx);  // 0049C2F0 mov [eax], edx
    CallAt(c, 0x0011E570, 0x0049C2F7);  // 0049C2F2 call 0x0011E570
    c.eax = R32(0x921D04u);  // 0049C2F7 mov eax, [0x00921D04]
    c.eax = R32(c.eax + 0x85Cu);  // 0049C2FC mov eax, [eax+0x85C]
    Push(c, c.eax);  // 0049C302 push eax
    CallAt(c, R32(0x922540u), 0x0049C309);  // 0049C303 call [0x00922540]
    c.eax = R32(0x921D04u);  // 0049C309 mov eax, [0x00921D04]
    c.esp = c.esp + 0xCu;  // 0049C30E add esp, 0x0C
    if (c.eax != c.edi) {  // 0049C313 jz 0x0049C31A
        c.esi = c.eax + 0x4u;  // 0049C315 lea esi, [eax+0x04]
        goto loc_0049C31C;  // 0049C318 jmp 0x0049C31C
    }
    c.esi = 0u;  // 0049C31A xor esi, esi
loc_0049C31C:
    Push(c, c.ecx);  // 0049C31C push ecx
    W32(c.esp + 0x28u, c.esp);  // 0049C31D mov [esp+0x28], esp
    c.eax = c.esp;  // 0049C321 mov eax, esp
    Push(c, c.ecx);  // 0049C323 push ecx
    c.ecx = c.esp;  // 0049C324 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0049C326 mov [esp+0x2C], esp
    Push(c, 0x7FB758u);  // 0049C32A push 0x7FB758
    W8(c.eax, uint8_t(0x0u));  // 0049C32F mov byte ptr [eax], 0x00
    CallAt(c, 0x0011EB50, 0x0049C337);  // 0049C332 call 0x0011EB50
    Push(c, c.ecx);  // 0049C337 push ecx
    c.ecx = c.esp;  // 0049C338 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0049C33A mov [esp+0x1C], esp
    Push(c, c.edi);  // 0049C33E push edi
    W8(c.esp + 0x78u, uint8_t(0xBu));  // 0049C33F mov byte ptr [esp+0x78], 0x0B
    CallAt(c, 0x0011D5D0, 0x0049C349);  // 0049C344 call 0x0011D5D0
    Push(c, c.ecx);  // 0049C349 push ecx
    c.ecx = R32(c.esi);  // 0049C34A mov ecx, [esi]
    c.eax = c.esp;  // 0049C34C mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0049C34E mov [esp+0x34], esp
    W32(c.eax, c.ecx);  // 0049C352 mov [eax], ecx
    W8(c.esp + 0x78u, uint8_t((c.ebx & 0xFF)));  // 0049C354 mov byte ptr [esp+0x78], bl
    CallAt(c, 0x004745D0, 0x0049C35D);  // 0049C358 call 0x004745D0
    c.eax = R32(c.esp + 0x40u);  // 0049C35D mov eax, [esp+0x40]
    c.esp = c.esp + 0x10u;  // 0049C361 add esp, 0x10
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x68u, 0xFFFFFFFFu);  // 0049C366 mov dword ptr [esp+0x68], 0xFFFFFFFF
    if (ua != ub) {  // 0049C36E jz 0x0049C379
        Push(c, c.eax);  // 0049C370 push eax
        CallAt(c, 0x002F5E10, 0x0049C376);  // 0049C371 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0049C376 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x60u);  // 0049C379 mov ecx, [esp+0x60]
    c.edi = Pop(c);  // 0049C37D pop edi
    c.esi = Pop(c);  // 0049C37E pop esi
    c.ebp = Pop(c);  // 0049C37F pop ebp
    W32(c.fs_base, c.ecx);  // 0049C380 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0049C387 pop ebx
    c.esp = c.esp + 0x5Cu;  // 0049C388 add esp, 0x5C
    return Ret(c);  // 0049C38B ret
}

// BroLvl_oran_AttachHalftrackCrew (004A6060): calls the script interface's Scr_RandomInt, the script interface's ScrEnt_GetOrigin ("script_model"), the script interface's GScr_Spawn, ScrCall_ScrEnt_GetTargetname ("driver_"), the script interface's ScrEnt_SetTargetname, the script interface's Scr_EntSetModel ("c_1stInfafr_Multi_4"), the script interface's GScr_SetRefEntByte_ee, BroLvl_oran_AttachVehicleDrones_4A5DF0 ("driver"), the script interface's ScrEnt_GetOrigin ("script_model"), the script interface's GScr_Spawn, ScrCall_ScrEnt_GetTargetname ("gunner_"), the script interface's ScrEnt_SetTargetname, the script interface's Scr_EntSetModel ("c_1stInfafr_Multi_4"), the script interface's GScr_SetRefEntByte_ee, BroLvl_oran_AttachVehicleDrones_4A5DF0 ("gunner"), ScrCall_ScrEnt_GetModel, the script interface's ScrEnt_GetOrigin ("v_m3a1_halftrack_troop_desert", "script_model"), the script interface's GScr_Spawn, ScrCall_ScrEnt_GetTargetname, the script interface's ScrEnt_SetTargetname ("passenger"), the script interface's Scr_EntSetModel ("c_1stInfafr_Multi_4"), ScrField_drone_gun ("worldmodel_m1"), ScrField_drone_gun ("tag_weapon_right"), the script interface's GScr_DetachEx, BroLvl_oran_RunOn_4A5ED0 ("passenger"), ScrCall_ScrEnt_GetModel, the script interface's ScrEnt_GetOrigin ("v_m3a1_halftrack_75mm", "script_model"), the script interface's GScr_Spawn, ScrCall_ScrEnt_GetTargetname, the script interface's ScrEnt_SetTargetname ("passenger"), the script interface's Scr_EntSetModel ("c_1stInfafr_Multi_4"), ScrField_drone_gun ("worldmodel_m1"), ScrField_drone_gun ("tag_weapon_right"), the script interface's GScr_DetachEx, BroLvl_oran_RunOn_4A5ED0 ("passenger"); sets to 1 the byte +0x4C of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_oran_AttachHalftrackCrew(X86Context& c) {
    c.eax = R32(c.fs_base);  // 004A6060 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 004A6066 push 0xFFFFFFFF
    Push(c, 0x342855u);  // 004A6068 push 0x342855
    Push(c, c.eax);  // 004A606D push eax
    W32(c.fs_base, c.esp);  // 004A606E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x34u;  // 004A6075 sub esp, 0x34
    Push(c, c.ebx);  // 004A6078 push ebx
    Push(c, c.ebp);  // 004A6079 push ebp
    Push(c, c.esi);  // 004A607A push esi
    Push(c, c.edi);  // 004A607B push edi
    Push(c, 0x2u);  // 004A607C push 0x02
    CallAt(c, R32(0x92222Cu), 0x004A6084);  // 004A607E call [0x0092222C]
    c.ebp = R32(c.esp + 0x58u);  // 004A6084 mov ebp, [esp+0x58]
    c.ebx = c.eax;  // 004A6088 mov ebx, eax
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x5Cu)));  // 004A608A mov al, byte ptr [esp+0x5C]
    c.esp = c.esp + 0x4u;  // 004A608E add esp, 0x04
    c.edi = c.edi | 0xFFFFFFFFu;  // 004A6091 or edi, 0xFFFFFFFF
    if ((c.eax & 0xFF) == 0) goto loc_004A61F1;  // 004A6096 jz 0x004A61F1
    Push(c, 0x83AB98u);  // 004A609C push 0x83AB98
    c.ecx = c.esp + 0x5Cu;  // 004A60A1 lea ecx, [esp+0x5C]
    CallAt(c, 0x0011EB50, 0x004A60AA);  // 004A60A5 call 0x0011EB50
    c.eax = c.esp + 0x38u;  // 004A60AA lea eax, [esp+0x38]
    Push(c, c.ebp);  // 004A60AE push ebp
    Push(c, c.eax);  // 004A60AF push eax
    W32(c.esp + 0x54u, 0x0u);  // 004A60B0 mov dword ptr [esp+0x54], 0x00
    CallAt(c, R32(0x922B20u), 0x004A60BE);  // 004A60B8 call [0x00922B20]
    c.ecx = R32(c.eax);  // 004A60BE mov ecx, [eax]
    W32(c.esp + 0x34u, c.ecx);  // 004A60C0 mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x4u);  // 004A60C4 mov edx, [eax+0x04]
    W32(c.esp + 0x38u, c.edx);  // 004A60C7 mov [esp+0x38], edx
    c.eax = R32(c.eax + 0x8u);  // 004A60CB mov eax, [eax+0x08]
    Push(c, 0x0u);  // 004A60CE push 0x00
    c.ecx = c.esp + 0x38u;  // 004A60D0 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 004A60D4 push ecx
    c.edx = c.esp + 0x68u;  // 004A60D5 lea edx, [esp+0x68]
    Push(c, c.edx);  // 004A60D9 push edx
    W32(c.esp + 0x48u, c.eax);  // 004A60DA mov [esp+0x48], eax
    CallAt(c, R32(0x9222F0u), 0x004A60E4);  // 004A60DE call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 004A60E4 add esp, 0x14
    c.ecx = c.esp + 0x58u;  // 004A60E7 lea ecx, [esp+0x58]
    c.esi = c.eax;  // 004A60EB mov esi, eax
    W32(c.esp + 0x4Cu, c.edi);  // 004A60ED mov [esp+0x4C], edi
    CallAt(c, 0x0011D640, 0x004A60F6);  // 004A60F1 call 0x0011D640
    Push(c, 0x7FC618u);  // 004A60F6 push 0x7FC618
    c.ecx = c.esp + 0x5Cu;  // 004A60FB lea ecx, [esp+0x5C]
    CallAt(c, 0x0011EB50, 0x004A6104);  // 004A60FF call 0x0011EB50
    c.eax = c.esp + 0x18u;  // 004A6104 lea eax, [esp+0x18]
    Push(c, c.eax);  // 004A6108 push eax
    c.ecx = c.esp + 0x58u;  // 004A6109 lea ecx, [esp+0x58]
    W32(c.esp + 0x50u, 0x1u);  // 004A610D mov dword ptr [esp+0x50], 0x01
    CallAt(c, 0x00119EF0, 0x004A611A);  // 004A6115 call 0x00119EF0
    Push(c, c.eax);  // 004A611A push eax
    c.ecx = c.esp + 0x5Cu;  // 004A611B lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 004A611F push ecx
    c.edx = c.esp + 0x18u;  // 004A6120 lea edx, [esp+0x18]
    Push(c, c.edx);  // 004A6124 push edx
    W8(c.esp + 0x58u, uint8_t(0x2u));  // 004A6125 mov byte ptr [esp+0x58], 0x02
    CallAt(c, 0x0011E340, 0x004A612F);  // 004A612A call 0x0011E340
    c.esp = c.esp + 0x8u;  // 004A612F add esp, 0x08
    c.ecx = c.esp;  // 004A6132 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 004A6134 mov [esp+0x2C], esp
    Push(c, c.eax);  // 004A6138 push eax
    W8(c.esp + 0x54u, uint8_t(0x3u));  // 004A6139 mov byte ptr [esp+0x54], 0x03
    CallAt(c, 0x0011D5E0, 0x004A6143);  // 004A613E call 0x0011D5E0
    Push(c, c.esi);  // 004A6143 push esi
    CallAt(c, R32(0x922B54u), 0x004A614A);  // 004A6144 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 004A614A add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 004A614D lea ecx, [esp+0x10]
    W8(c.esp + 0x4Cu, uint8_t(0x2u));  // 004A6151 mov byte ptr [esp+0x4C], 0x02
    CallAt(c, 0x0011D640, 0x004A615B);  // 004A6156 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 004A615B lea ecx, [esp+0x18]
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 004A615F mov byte ptr [esp+0x4C], 0x01
    CallAt(c, 0x0011D640, 0x004A6169);  // 004A6164 call 0x0011D640
    c.ecx = c.esp + 0x58u;  // 004A6169 lea ecx, [esp+0x58]
    W32(c.esp + 0x4Cu, c.edi);  // 004A616D mov [esp+0x4C], edi
    CallAt(c, 0x0011D640, 0x004A6176);  // 004A6171 call 0x0011D640
    Push(c, 0x7F9BD8u);  // 004A6176 push 0x7F9BD8
    c.ecx = c.esp + 0x5Cu;  // 004A617B lea ecx, [esp+0x5C]
    CallAt(c, 0x0011EB50, 0x004A6184);  // 004A617F call 0x0011EB50
    c.eax = c.esp + 0x58u;  // 004A6184 lea eax, [esp+0x58]
    Push(c, c.eax);  // 004A6188 push eax
    Push(c, c.esi);  // 004A6189 push esi
    W32(c.esp + 0x54u, 0x4u);  // 004A618A mov dword ptr [esp+0x54], 0x04
    CallAt(c, R32(0x922674u), 0x004A6198);  // 004A6192 call [0x00922674]
    c.esp = c.esp + 0x8u;  // 004A6198 add esp, 0x08
    c.ecx = c.esp + 0x58u;  // 004A619B lea ecx, [esp+0x58]
    W32(c.esp + 0x4Cu, c.edi);  // 004A619F mov [esp+0x4C], edi
    CallAt(c, 0x0011D640, 0x004A61A8);  // 004A61A3 call 0x0011D640
    if (c.ebx == 0) {  // 004A61AA jnz 0x004A61B0
        Push(c, 0x2u);  // 004A61AC push 0x02
        goto loc_004A61B2;  // 004A61AE jmp 0x004A61B2
    }
    Push(c, 0x4u);  // 004A61B0 push 0x04
loc_004A61B2:
    Push(c, c.esi);  // 004A61B2 push esi
    CallAt(c, R32(0x92254Cu), 0x004A61B9);  // 004A61B3 call [0x0092254C]
    c.esp = c.esp + 0x8u;  // 004A61B9 add esp, 0x08
    Push(c, c.ecx);  // 004A61BC push ecx
    c.ecx = c.esp;  // 004A61BD mov ecx, esp
    W32(c.esp + 0x5Cu, c.esp);  // 004A61BF mov [esp+0x5C], esp
    Push(c, 0x7FC068u);  // 004A61C3 push 0x7FC068
    CallAt(c, 0x0011EB50, 0x004A61CD);  // 004A61C8 call 0x0011EB50
    Push(c, c.ecx);  // 004A61CD push ecx
    c.eax = c.esp;  // 004A61CE mov eax, esp
    W32(c.esp + 0x60u, c.esp);  // 004A61D0 mov [esp+0x60], esp
    W8(c.eax, uint8_t(0x0u));  // 004A61D4 mov byte ptr [eax], 0x00
    Push(c, c.ecx);  // 004A61D7 push ecx
    c.eax = c.esp;  // 004A61D8 mov eax, esp
    W32(c.esp + 0x64u, c.esp);  // 004A61DA mov [esp+0x64], esp
    Push(c, c.ecx);  // 004A61DE push ecx
    W32(c.eax, c.esi);  // 004A61DF mov [eax], esi
    c.eax = c.esp;  // 004A61E1 mov eax, esp
    W32(c.esp + 0x68u, c.esp);  // 004A61E3 mov [esp+0x68], esp
    W32(c.eax, c.ebp);  // 004A61E7 mov [eax], ebp
    CallAt(c, 0x004A5DF0, 0x004A61EE);  // 004A61E9 call 0x004A5DF0
    c.esp = c.esp + 0x10u;  // 004A61EE add esp, 0x10
loc_004A61F1:
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x5Cu)));  // 004A61F1 mov al, byte ptr [esp+0x5C]
    if ((c.eax & 0xFF) == 0) goto loc_004A6352;  // 004A61F7 jz 0x004A6352
    Push(c, 0x83AB98u);  // 004A61FD push 0x83AB98
    c.ecx = c.esp + 0x5Cu;  // 004A6202 lea ecx, [esp+0x5C]
    CallAt(c, 0x0011EB50, 0x004A620B);  // 004A6206 call 0x0011EB50
    c.ecx = c.esp + 0x38u;  // 004A620B lea ecx, [esp+0x38]
    Push(c, c.ebp);  // 004A620F push ebp
    Push(c, c.ecx);  // 004A6210 push ecx
    W32(c.esp + 0x54u, 0x5u);  // 004A6211 mov dword ptr [esp+0x54], 0x05
    CallAt(c, R32(0x922B20u), 0x004A621F);  // 004A6219 call [0x00922B20]
    c.edx = R32(c.eax);  // 004A621F mov edx, [eax]
    W32(c.esp + 0x34u, c.edx);  // 004A6221 mov [esp+0x34], edx
    c.ecx = R32(c.eax + 0x4u);  // 004A6225 mov ecx, [eax+0x04]
    W32(c.esp + 0x38u, c.ecx);  // 004A6228 mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x8u);  // 004A622C mov edx, [eax+0x08]
    Push(c, 0x0u);  // 004A622F push 0x00
    c.eax = c.esp + 0x38u;  // 004A6231 lea eax, [esp+0x38]
    Push(c, c.eax);  // 004A6235 push eax
    c.ecx = c.esp + 0x68u;  // 004A6236 lea ecx, [esp+0x68]
    Push(c, c.ecx);  // 004A623A push ecx
    W32(c.esp + 0x48u, c.edx);  // 004A623B mov [esp+0x48], edx
    CallAt(c, R32(0x9222F0u), 0x004A6245);  // 004A623F call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 004A6245 add esp, 0x14
    c.ecx = c.esp + 0x58u;  // 004A6248 lea ecx, [esp+0x58]
    c.esi = c.eax;  // 004A624C mov esi, eax
    W32(c.esp + 0x4Cu, c.edi);  // 004A624E mov [esp+0x4C], edi
    CallAt(c, 0x0011D640, 0x004A6257);  // 004A6252 call 0x0011D640
    Push(c, 0x7FC610u);  // 004A6257 push 0x7FC610
    c.ecx = c.esp + 0x5Cu;  // 004A625C lea ecx, [esp+0x5C]
    CallAt(c, 0x0011EB50, 0x004A6265);  // 004A6260 call 0x0011EB50
    c.edx = c.esp + 0x18u;  // 004A6265 lea edx, [esp+0x18]
    Push(c, c.edx);  // 004A6269 push edx
    c.ecx = c.esp + 0x58u;  // 004A626A lea ecx, [esp+0x58]
    W32(c.esp + 0x50u, 0x6u);  // 004A626E mov dword ptr [esp+0x50], 0x06
    CallAt(c, 0x00119EF0, 0x004A627B);  // 004A6276 call 0x00119EF0
    Push(c, c.eax);  // 004A627B push eax
    c.eax = c.esp + 0x5Cu;  // 004A627C lea eax, [esp+0x5C]
    Push(c, c.eax);  // 004A6280 push eax
    c.ecx = c.esp + 0x64u;  // 004A6281 lea ecx, [esp+0x64]
    Push(c, c.ecx);  // 004A6285 push ecx
    W8(c.esp + 0x58u, uint8_t(0x7u));  // 004A6286 mov byte ptr [esp+0x58], 0x07
    CallAt(c, 0x0011E340, 0x004A6290);  // 004A628B call 0x0011E340
    c.esp = c.esp + 0x8u;  // 004A6290 add esp, 0x08
    c.ecx = c.esp;  // 004A6293 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 004A6295 mov [esp+0x2C], esp
    Push(c, c.eax);  // 004A6299 push eax
    W8(c.esp + 0x54u, uint8_t(0x8u));  // 004A629A mov byte ptr [esp+0x54], 0x08
    CallAt(c, 0x0011D5E0, 0x004A62A4);  // 004A629F call 0x0011D5E0
    Push(c, c.esi);  // 004A62A4 push esi
    CallAt(c, R32(0x922B54u), 0x004A62AB);  // 004A62A5 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 004A62AB add esp, 0x08
    c.ecx = c.esp + 0x5Cu;  // 004A62AE lea ecx, [esp+0x5C]
    W8(c.esp + 0x4Cu, uint8_t(0x7u));  // 004A62B2 mov byte ptr [esp+0x4C], 0x07
    CallAt(c, 0x0011D640, 0x004A62BC);  // 004A62B7 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 004A62BC lea ecx, [esp+0x18]
    W8(c.esp + 0x4Cu, uint8_t(0x6u));  // 004A62C0 mov byte ptr [esp+0x4C], 0x06
    CallAt(c, 0x0011D640, 0x004A62CA);  // 004A62C5 call 0x0011D640
    c.ecx = c.esp + 0x58u;  // 004A62CA lea ecx, [esp+0x58]
    W32(c.esp + 0x4Cu, c.edi);  // 004A62CE mov [esp+0x4C], edi
    CallAt(c, 0x0011D640, 0x004A62D7);  // 004A62D2 call 0x0011D640
    Push(c, 0x7F9BD8u);  // 004A62D7 push 0x7F9BD8
    c.ecx = c.esp + 0x5Cu;  // 004A62DC lea ecx, [esp+0x5C]
    CallAt(c, 0x0011EB50, 0x004A62E5);  // 004A62E0 call 0x0011EB50
    c.edx = c.esp + 0x58u;  // 004A62E5 lea edx, [esp+0x58]
    Push(c, c.edx);  // 004A62E9 push edx
    Push(c, c.esi);  // 004A62EA push esi
    W32(c.esp + 0x54u, 0x9u);  // 004A62EB mov dword ptr [esp+0x54], 0x09
    CallAt(c, R32(0x922674u), 0x004A62F9);  // 004A62F3 call [0x00922674]
    c.esp = c.esp + 0x8u;  // 004A62F9 add esp, 0x08
    c.ecx = c.esp + 0x58u;  // 004A62FC lea ecx, [esp+0x58]
    W32(c.esp + 0x4Cu, c.edi);  // 004A6300 mov [esp+0x4C], edi
    CallAt(c, 0x0011D640, 0x004A6309);  // 004A6304 call 0x0011D640
    if (c.ebx == 0) {  // 004A630B jnz 0x004A6311
        Push(c, 0x2u);  // 004A630D push 0x02
        goto loc_004A6313;  // 004A630F jmp 0x004A6313
    }
    Push(c, 0x4u);  // 004A6311 push 0x04
loc_004A6313:
    Push(c, c.esi);  // 004A6313 push esi
    CallAt(c, R32(0x92254Cu), 0x004A631A);  // 004A6314 call [0x0092254C]
    c.esp = c.esp + 0x8u;  // 004A631A add esp, 0x08
    Push(c, c.ecx);  // 004A631D push ecx
    c.ecx = c.esp;  // 004A631E mov ecx, esp
    W32(c.esp + 0x5Cu, c.esp);  // 004A6320 mov [esp+0x5C], esp
    Push(c, 0x7FC050u);  // 004A6324 push 0x7FC050
    CallAt(c, 0x0011EB50, 0x004A632E);  // 004A6329 call 0x0011EB50
    Push(c, c.ecx);  // 004A632E push ecx
    c.eax = c.esp;  // 004A632F mov eax, esp
    W32(c.esp + 0x60u, c.esp);  // 004A6331 mov [esp+0x60], esp
    W8(c.eax, uint8_t(0x0u));  // 004A6335 mov byte ptr [eax], 0x00
    Push(c, c.ecx);  // 004A6338 push ecx
    c.eax = c.esp;  // 004A6339 mov eax, esp
    W32(c.esp + 0x64u, c.esp);  // 004A633B mov [esp+0x64], esp
    Push(c, c.ecx);  // 004A633F push ecx
    W32(c.eax, c.esi);  // 004A6340 mov [eax], esi
    c.eax = c.esp;  // 004A6342 mov eax, esp
    W32(c.esp + 0x68u, c.esp);  // 004A6344 mov [esp+0x68], esp
    W32(c.eax, c.ebp);  // 004A6348 mov [eax], ebp
    CallAt(c, 0x004A5DF0, 0x004A634F);  // 004A634A call 0x004A5DF0
    c.esp = c.esp + 0x10u;  // 004A634F add esp, 0x10
loc_004A6352:
    c.eax = c.esp + 0x58u;  // 004A6352 lea eax, [esp+0x58]
    Push(c, c.eax);  // 004A6356 push eax
    c.ecx = c.esp + 0x58u;  // 004A6357 lea ecx, [esp+0x58]
    CallAt(c, 0x00119DE0, 0x004A6360);  // 004A635B call 0x00119DE0
    Push(c, 0x7FA2C4u);  // 004A6360 push 0x7FA2C4
    Push(c, c.eax);  // 004A6365 push eax
    W32(c.esp + 0x54u, 0xAu);  // 004A6366 mov dword ptr [esp+0x54], 0x0A
    CallAt(c, 0x0011D7C0, 0x004A6373);  // 004A636E call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004A6373 add esp, 0x08
    c.ecx = c.esp + 0x58u;  // 004A6376 lea ecx, [esp+0x58]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 004A637A mov bl, al
    W32(c.esp + 0x4Cu, c.edi);  // 004A637C mov [esp+0x4C], edi
    CallAt(c, 0x0011D640, 0x004A6385);  // 004A6380 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_004A6595;  // 004A6387 jz 0x004A6595
    c.edx = R32(c.esp + 0x60u);  // 004A638D mov edx, [esp+0x60]
    c.eax = 0u;  // 004A6391 xor eax, eax
    c.ebx = 0u;  // 004A6393 xor ebx, ebx
    SetLow8(c.eax, (int32_t(c.edx) > 0) ? 1u : 0u);  // 004A6397 setnle al
    if (c.eax == 0) goto loc_004A67D0;  // 004A639C jz 0x004A67D0
loc_004A63A2:
    Push(c, 0x83AB98u);  // 004A63A2 push 0x83AB98
    c.ecx = c.esp + 0x5Cu;  // 004A63A7 lea ecx, [esp+0x5C]
    CallAt(c, 0x0011EB50, 0x004A63B0);  // 004A63AB call 0x0011EB50
    c.ecx = c.esp + 0x38u;  // 004A63B0 lea ecx, [esp+0x38]
    Push(c, c.ebp);  // 004A63B4 push ebp
    Push(c, c.ecx);  // 004A63B5 push ecx
    W32(c.esp + 0x54u, 0xBu);  // 004A63B6 mov dword ptr [esp+0x54], 0x0B
    CallAt(c, R32(0x922B20u), 0x004A63C4);  // 004A63BE call [0x00922B20]
    c.edx = R32(c.eax);  // 004A63C4 mov edx, [eax]
    W32(c.esp + 0x34u, c.edx);  // 004A63C6 mov [esp+0x34], edx
    c.ecx = R32(c.eax + 0x4u);  // 004A63CA mov ecx, [eax+0x04]
    W32(c.esp + 0x38u, c.ecx);  // 004A63CD mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x8u);  // 004A63D1 mov edx, [eax+0x08]
    Push(c, 0x0u);  // 004A63D4 push 0x00
    c.eax = c.esp + 0x38u;  // 004A63D6 lea eax, [esp+0x38]
    Push(c, c.eax);  // 004A63DA push eax
    c.ecx = c.esp + 0x68u;  // 004A63DB lea ecx, [esp+0x68]
    Push(c, c.ecx);  // 004A63DF push ecx
    W32(c.esp + 0x48u, c.edx);  // 004A63E0 mov [esp+0x48], edx
    CallAt(c, R32(0x9222F0u), 0x004A63EA);  // 004A63E4 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 004A63EA add esp, 0x14
    c.ecx = c.esp + 0x58u;  // 004A63ED lea ecx, [esp+0x58]
    c.esi = c.eax;  // 004A63F1 mov esi, eax
    W32(c.esp + 0x4Cu, c.edi);  // 004A63F3 mov [esp+0x4C], edi
    CallAt(c, 0x0011D640, 0x004A63FC);  // 004A63F7 call 0x0011D640
    c.edx = c.esp + 0x28u;  // 004A63FC lea edx, [esp+0x28]
    Push(c, c.edx);  // 004A6400 push edx
    c.ecx = c.esp + 0x58u;  // 004A6401 lea ecx, [esp+0x58]
    CallAt(c, 0x00119EF0, 0x004A640A);  // 004A6405 call 0x00119EF0
    W32(c.esp + 0x18u, c.eax);  // 004A640A mov [esp+0x18], eax
    Push(c, c.ebx);  // 004A640E push ebx
    c.eax = c.esp + 0x28u;  // 004A640F lea eax, [esp+0x28]
    Push(c, 0x7FB8B4u);  // 004A6413 push 0x7FB8B4
    Push(c, c.eax);  // 004A6418 push eax
    W32(c.esp + 0x58u, 0xCu);  // 004A6419 mov dword ptr [esp+0x58], 0x0C
    CallAt(c, 0x0011A7D0, 0x004A6426);  // 004A6421 call 0x0011A7D0
    Push(c, 0x82B1B8u);  // 004A6426 push 0x82B1B8
    Push(c, c.eax);  // 004A642B push eax
    c.ecx = c.esp + 0x34u;  // 004A642C lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 004A6430 push ecx
    W8(c.esp + 0x64u, uint8_t(0xDu));  // 004A6431 mov byte ptr [esp+0x64], 0x0D
    CallAt(c, 0x0011EEC0, 0x004A643B);  // 004A6436 call 0x0011EEC0
    c.edx = R32(c.esp + 0x30u);  // 004A643B mov edx, [esp+0x30]
    Push(c, c.edx);  // 004A643F push edx
    Push(c, c.eax);  // 004A6440 push eax
    c.eax = c.esp + 0x3Cu;  // 004A6441 lea eax, [esp+0x3C]
    Push(c, c.eax);  // 004A6445 push eax
    W8(c.esp + 0x70u, uint8_t(0xEu));  // 004A6446 mov byte ptr [esp+0x70], 0x0E
    CallAt(c, 0x0011E340, 0x004A6450);  // 004A644B call 0x0011E340
    c.esp = c.esp + 0x20u;  // 004A6450 add esp, 0x20
    c.ecx = c.esp;  // 004A6453 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004A6455 mov [esp+0x1C], esp
    Push(c, c.eax);  // 004A6459 push eax
    W8(c.esp + 0x54u, uint8_t(0xFu));  // 004A645A mov byte ptr [esp+0x54], 0x0F
    CallAt(c, 0x0011D5E0, 0x004A6464);  // 004A645F call 0x0011D5E0
    Push(c, c.esi);  // 004A6464 push esi
    CallAt(c, R32(0x922B54u), 0x004A646B);  // 004A6465 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 004A646B add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 004A646E lea ecx, [esp+0x1C]
    W8(c.esp + 0x4Cu, uint8_t(0xEu));  // 004A6472 mov byte ptr [esp+0x4C], 0x0E
    CallAt(c, 0x0011D640, 0x004A647C);  // 004A6477 call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 004A647C lea ecx, [esp+0x20]
    W8(c.esp + 0x4Cu, uint8_t(0xDu));  // 004A6480 mov byte ptr [esp+0x4C], 0x0D
    CallAt(c, 0x0011D640, 0x004A648A);  // 004A6485 call 0x0011D640
    c.ecx = c.esp + 0x24u;  // 004A648A lea ecx, [esp+0x24]
    W8(c.esp + 0x4Cu, uint8_t(0xCu));  // 004A648E mov byte ptr [esp+0x4C], 0x0C
    CallAt(c, 0x0011D640, 0x004A6498);  // 004A6493 call 0x0011D640
    c.ecx = c.esp + 0x28u;  // 004A6498 lea ecx, [esp+0x28]
    W32(c.esp + 0x4Cu, c.edi);  // 004A649C mov [esp+0x4C], edi
    CallAt(c, 0x0011D640, 0x004A64A5);  // 004A64A0 call 0x0011D640
    Push(c, 0x7F9BD8u);  // 004A64A5 push 0x7F9BD8
    c.ecx = c.esp + 0x60u;  // 004A64AA lea ecx, [esp+0x60]
    CallAt(c, 0x0011EB50, 0x004A64B3);  // 004A64AE call 0x0011EB50
    W32(c.esp + 0x4Cu, 0x10u);  // 004A64B3 mov dword ptr [esp+0x4C], 0x10
    c.ecx = c.esp + 0x5Cu;  // 004A64BB lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 004A64BF push ecx
    Push(c, c.esi);  // 004A64C0 push esi
    CallAt(c, R32(0x922674u), 0x004A64C7);  // 004A64C1 call [0x00922674]
    c.esp = c.esp + 0x8u;  // 004A64C7 add esp, 0x08
    c.ecx = c.esp + 0x5Cu;  // 004A64CA lea ecx, [esp+0x5C]
    W32(c.esp + 0x4Cu, c.edi);  // 004A64CE mov [esp+0x4C], edi
    CallAt(c, 0x0011D640, 0x004A64D7);  // 004A64D2 call 0x0011D640
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x64u)));  // 004A64D7 mov al, byte ptr [esp+0x64]
    if ((c.eax & 0xFF) != 0) {  // 004A64DD jz 0x004A653F
        Push(c, 0x7F8584u);  // 004A64DF push 0x7F8584
        Push(c, c.ecx);  // 004A64E4 push ecx
        c.eax = c.esp;  // 004A64E5 mov eax, esp
        W32(c.esp + 0x20u, c.esp);  // 004A64E7 mov [esp+0x20], esp
        W32(c.eax, c.esi);  // 004A64EB mov [eax], esi
        CallAt(c, 0x0012B660, 0x004A64F2);  // 004A64ED call 0x0012B660
        c.esp = c.esp + 0x4u;  // 004A64F2 add esp, 0x04
        c.ecx = c.eax;  // 004A64F5 mov ecx, eax
        CallAt(c, 0x0011DD20, 0x004A64FC);  // 004A64F7 call 0x0011DD20
        Push(c, 0x831E14u);  // 004A64FC push 0x831E14
        c.ecx = c.esp + 0x14u;  // 004A6501 lea ecx, [esp+0x14]
        CallAt(c, 0x0011EB50, 0x004A650A);  // 004A6505 call 0x0011EB50
        Push(c, c.ecx);  // 004A650A push ecx
        c.eax = c.esp;  // 004A650B mov eax, esp
        W32(c.esp + 0x50u, 0x11u);  // 004A650D mov dword ptr [esp+0x50], 0x11
        W32(c.esp + 0x1Cu, c.esp);  // 004A6515 mov [esp+0x1C], esp
        W32(c.eax, c.esi);  // 004A6519 mov [eax], esi
        CallAt(c, 0x0012B660, 0x004A6520);  // 004A651B call 0x0012B660
        Push(c, 0x0u);  // 004A6520 push 0x00
        c.edx = c.esp + 0x18u;  // 004A6522 lea edx, [esp+0x18]
        Push(c, c.edx);  // 004A6526 push edx
        Push(c, c.eax);  // 004A6527 push eax
        Push(c, c.esi);  // 004A6528 push esi
        CallAt(c, R32(0x9224D0u), 0x004A652F);  // 004A6529 call [0x009224D0]
        c.esp = c.esp + 0x14u;  // 004A652F add esp, 0x14
        c.ecx = c.esp + 0x10u;  // 004A6532 lea ecx, [esp+0x10]
        W32(c.esp + 0x4Cu, c.edi);  // 004A6536 mov [esp+0x4C], edi
        CallAt(c, 0x0011D640, 0x004A653F);  // 004A653A call 0x0011D640
    }
    c.ebx = c.ebx + 1u;  // 004A653F inc ebx
    Push(c, c.ebx);  // 004A6540 push ebx
    Push(c, c.ecx);  // 004A6541 push ecx
    c.ecx = c.esp;  // 004A6542 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 004A6544 mov [esp+0x20], esp
    Push(c, 0x7FB8B4u);  // 004A6548 push 0x7FB8B4
    CallAt(c, 0x0011EB50, 0x004A6552);  // 004A654D call 0x0011EB50
    Push(c, c.ecx);  // 004A6552 push ecx
    c.eax = c.esp;  // 004A6553 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 004A6555 mov [esp+0x24], esp
    W8(c.eax, uint8_t(0x0u));  // 004A6559 mov byte ptr [eax], 0x00
    Push(c, c.ecx);  // 004A655C push ecx
    c.eax = c.esp;  // 004A655D mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 004A655F mov [esp+0x28], esp
    Push(c, c.ecx);  // 004A6563 push ecx
    W32(c.eax, c.esi);  // 004A6564 mov [eax], esi
    c.eax = c.esp;  // 004A6566 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 004A6568 mov [esp+0x2C], esp
    W32(c.eax, c.ebp);  // 004A656C mov [eax], ebp
    CallAt(c, 0x004A5ED0, 0x004A6573);  // 004A656E call 0x004A5ED0
    c.eax = R32(c.esp + 0x74u);  // 004A6573 mov eax, [esp+0x74]
    c.esp = c.esp + 0x14u;  // 004A6577 add esp, 0x14
    if (int32_t(c.ebx) < int32_t(c.eax)) goto loc_004A63A2;  // 004A657C jl 0x004A63A2
    c.ecx = R32(c.esp + 0x44u);  // 004A6582 mov ecx, [esp+0x44]
    W32(c.fs_base, c.ecx);  // 004A6586 mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 004A658D pop edi
    c.esi = Pop(c);  // 004A658E pop esi
    c.ebp = Pop(c);  // 004A658F pop ebp
    c.ebx = Pop(c);  // 004A6590 pop ebx
    c.esp = c.esp + 0x40u;  // 004A6591 add esp, 0x40
    return Ret(c);  // 004A6594 ret
loc_004A6595:
    c.eax = c.esp + 0x58u;  // 004A6595 lea eax, [esp+0x58]
    Push(c, c.eax);  // 004A6599 push eax
    c.ecx = c.esp + 0x58u;  // 004A659A lea ecx, [esp+0x58]
    CallAt(c, 0x00119DE0, 0x004A65A3);  // 004A659E call 0x00119DE0
    Push(c, 0x7FA288u);  // 004A65A3 push 0x7FA288
    Push(c, c.eax);  // 004A65A8 push eax
    W32(c.esp + 0x54u, 0x12u);  // 004A65A9 mov dword ptr [esp+0x54], 0x12
    CallAt(c, 0x0011D7C0, 0x004A65B6);  // 004A65B1 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004A65B6 add esp, 0x08
    c.ecx = c.esp + 0x58u;  // 004A65B9 lea ecx, [esp+0x58]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 004A65BD mov bl, al
    W32(c.esp + 0x4Cu, c.edi);  // 004A65BF mov [esp+0x4C], edi
    CallAt(c, 0x0011D640, 0x004A65C8);  // 004A65C3 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_004A67D0;  // 004A65CA jz 0x004A67D0
    c.edx = R32(c.esp + 0x60u);  // 004A65D0 mov edx, [esp+0x60]
    c.eax = 0u;  // 004A65D4 xor eax, eax
    c.ebx = 0u;  // 004A65D6 xor ebx, ebx
    SetLow8(c.eax, (int32_t(c.edx) > 0) ? 1u : 0u);  // 004A65DA setnle al
    if (c.eax == 0) goto loc_004A67D0;  // 004A65DF jz 0x004A67D0
    goto loc_004A65F0;  // 004A65E5 jmp 0x004A65F0
loc_004A65F0:
    Push(c, 0x83AB98u);  // 004A65F0 push 0x83AB98
    c.ecx = c.esp + 0x5Cu;  // 004A65F5 lea ecx, [esp+0x5C]
    CallAt(c, 0x0011EB50, 0x004A65FE);  // 004A65F9 call 0x0011EB50
    c.ecx = c.esp + 0x38u;  // 004A65FE lea ecx, [esp+0x38]
    Push(c, c.ebp);  // 004A6602 push ebp
    Push(c, c.ecx);  // 004A6603 push ecx
    W32(c.esp + 0x54u, 0x13u);  // 004A6604 mov dword ptr [esp+0x54], 0x13
    CallAt(c, R32(0x922B20u), 0x004A6612);  // 004A660C call [0x00922B20]
    c.edx = R32(c.eax);  // 004A6612 mov edx, [eax]
    W32(c.esp + 0x34u, c.edx);  // 004A6614 mov [esp+0x34], edx
    c.ecx = R32(c.eax + 0x4u);  // 004A6618 mov ecx, [eax+0x04]
    W32(c.esp + 0x38u, c.ecx);  // 004A661B mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x8u);  // 004A661F mov edx, [eax+0x08]
    Push(c, 0x0u);  // 004A6622 push 0x00
    c.eax = c.esp + 0x38u;  // 004A6624 lea eax, [esp+0x38]
    Push(c, c.eax);  // 004A6628 push eax
    c.ecx = c.esp + 0x68u;  // 004A6629 lea ecx, [esp+0x68]
    Push(c, c.ecx);  // 004A662D push ecx
    W32(c.esp + 0x48u, c.edx);  // 004A662E mov [esp+0x48], edx
    CallAt(c, R32(0x9222F0u), 0x004A6638);  // 004A6632 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 004A6638 add esp, 0x14
    c.ecx = c.esp + 0x58u;  // 004A663B lea ecx, [esp+0x58]
    c.esi = c.eax;  // 004A663F mov esi, eax
    W32(c.esp + 0x4Cu, c.edi);  // 004A6641 mov [esp+0x4C], edi
    CallAt(c, 0x0011D640, 0x004A664A);  // 004A6645 call 0x0011D640
    c.edx = c.esp + 0x18u;  // 004A664A lea edx, [esp+0x18]
    Push(c, c.edx);  // 004A664E push edx
    c.ecx = c.esp + 0x58u;  // 004A664F lea ecx, [esp+0x58]
    CallAt(c, 0x00119EF0, 0x004A6658);  // 004A6653 call 0x00119EF0
    W32(c.esp + 0x28u, c.eax);  // 004A6658 mov [esp+0x28], eax
    Push(c, c.ebx);  // 004A665C push ebx
    c.eax = c.esp + 0x20u;  // 004A665D lea eax, [esp+0x20]
    Push(c, 0x7FB8B4u);  // 004A6661 push 0x7FB8B4
    Push(c, c.eax);  // 004A6666 push eax
    W32(c.esp + 0x58u, 0x14u);  // 004A6667 mov dword ptr [esp+0x58], 0x14
    CallAt(c, 0x0011A7D0, 0x004A6674);  // 004A666F call 0x0011A7D0
    Push(c, 0x82B1B8u);  // 004A6674 push 0x82B1B8
    Push(c, c.eax);  // 004A6679 push eax
    c.ecx = c.esp + 0x34u;  // 004A667A lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 004A667E push ecx
    W8(c.esp + 0x64u, uint8_t(0x15u));  // 004A667F mov byte ptr [esp+0x64], 0x15
    CallAt(c, 0x0011EEC0, 0x004A6689);  // 004A6684 call 0x0011EEC0
    c.edx = R32(c.esp + 0x40u);  // 004A6689 mov edx, [esp+0x40]
    Push(c, c.edx);  // 004A668D push edx
    Push(c, c.eax);  // 004A668E push eax
    c.eax = c.esp + 0x44u;  // 004A668F lea eax, [esp+0x44]
    Push(c, c.eax);  // 004A6693 push eax
    W8(c.esp + 0x70u, uint8_t(0x16u));  // 004A6694 mov byte ptr [esp+0x70], 0x16
    CallAt(c, 0x0011E340, 0x004A669E);  // 004A6699 call 0x0011E340
    c.esp = c.esp + 0x20u;  // 004A669E add esp, 0x20
    c.ecx = c.esp;  // 004A66A1 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 004A66A3 mov [esp+0x2C], esp
    Push(c, c.eax);  // 004A66A7 push eax
    W8(c.esp + 0x54u, uint8_t(0x17u));  // 004A66A8 mov byte ptr [esp+0x54], 0x17
    CallAt(c, 0x0011D5E0, 0x004A66B2);  // 004A66AD call 0x0011D5E0
    Push(c, c.esi);  // 004A66B2 push esi
    CallAt(c, R32(0x922B54u), 0x004A66B9);  // 004A66B3 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 004A66B9 add esp, 0x08
    c.ecx = c.esp + 0x24u;  // 004A66BC lea ecx, [esp+0x24]
    W8(c.esp + 0x4Cu, uint8_t(0x16u));  // 004A66C0 mov byte ptr [esp+0x4C], 0x16
    CallAt(c, 0x0011D640, 0x004A66CA);  // 004A66C5 call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 004A66CA lea ecx, [esp+0x20]
    W8(c.esp + 0x4Cu, uint8_t(0x15u));  // 004A66CE mov byte ptr [esp+0x4C], 0x15
    CallAt(c, 0x0011D640, 0x004A66D8);  // 004A66D3 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 004A66D8 lea ecx, [esp+0x1C]
    W8(c.esp + 0x4Cu, uint8_t(0x14u));  // 004A66DC mov byte ptr [esp+0x4C], 0x14
    CallAt(c, 0x0011D640, 0x004A66E6);  // 004A66E1 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 004A66E6 lea ecx, [esp+0x18]
    W32(c.esp + 0x4Cu, c.edi);  // 004A66EA mov [esp+0x4C], edi
    CallAt(c, 0x0011D640, 0x004A66F3);  // 004A66EE call 0x0011D640
    Push(c, 0x7F9BD8u);  // 004A66F3 push 0x7F9BD8
    c.ecx = c.esp + 0x60u;  // 004A66F8 lea ecx, [esp+0x60]
    CallAt(c, 0x0011EB50, 0x004A6701);  // 004A66FC call 0x0011EB50
    W32(c.esp + 0x4Cu, 0x18u);  // 004A6701 mov dword ptr [esp+0x4C], 0x18
    c.ecx = c.esp + 0x5Cu;  // 004A6709 lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 004A670D push ecx
    Push(c, c.esi);  // 004A670E push esi
    CallAt(c, R32(0x922674u), 0x004A6715);  // 004A670F call [0x00922674]
    c.esp = c.esp + 0x8u;  // 004A6715 add esp, 0x08
    c.ecx = c.esp + 0x5Cu;  // 004A6718 lea ecx, [esp+0x5C]
    W32(c.esp + 0x4Cu, c.edi);  // 004A671C mov [esp+0x4C], edi
    CallAt(c, 0x0011D640, 0x004A6725);  // 004A6720 call 0x0011D640
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x64u)));  // 004A6725 mov al, byte ptr [esp+0x64]
    if ((c.eax & 0xFF) != 0) {  // 004A672B jz 0x004A678D
        Push(c, 0x7F8584u);  // 004A672D push 0x7F8584
        Push(c, c.ecx);  // 004A6732 push ecx
        c.eax = c.esp;  // 004A6733 mov eax, esp
        W32(c.esp + 0x30u, c.esp);  // 004A6735 mov [esp+0x30], esp
        W32(c.eax, c.esi);  // 004A6739 mov [eax], esi
        CallAt(c, 0x0012B660, 0x004A6740);  // 004A673B call 0x0012B660
        c.esp = c.esp + 0x4u;  // 004A6740 add esp, 0x04
        c.ecx = c.eax;  // 004A6743 mov ecx, eax
        CallAt(c, 0x0011DD20, 0x004A674A);  // 004A6745 call 0x0011DD20
        Push(c, 0x831E14u);  // 004A674A push 0x831E14
        c.ecx = c.esp + 0x18u;  // 004A674F lea ecx, [esp+0x18]
        CallAt(c, 0x0011EB50, 0x004A6758);  // 004A6753 call 0x0011EB50
        Push(c, c.ecx);  // 004A6758 push ecx
        c.eax = c.esp;  // 004A6759 mov eax, esp
        W32(c.esp + 0x50u, 0x19u);  // 004A675B mov dword ptr [esp+0x50], 0x19
        W32(c.esp + 0x2Cu, c.esp);  // 004A6763 mov [esp+0x2C], esp
        W32(c.eax, c.esi);  // 004A6767 mov [eax], esi
        CallAt(c, 0x0012B660, 0x004A676E);  // 004A6769 call 0x0012B660
        Push(c, 0x0u);  // 004A676E push 0x00
        c.edx = c.esp + 0x1Cu;  // 004A6770 lea edx, [esp+0x1C]
        Push(c, c.edx);  // 004A6774 push edx
        Push(c, c.eax);  // 004A6775 push eax
        Push(c, c.esi);  // 004A6776 push esi
        CallAt(c, R32(0x9224D0u), 0x004A677D);  // 004A6777 call [0x009224D0]
        c.esp = c.esp + 0x14u;  // 004A677D add esp, 0x14
        c.ecx = c.esp + 0x14u;  // 004A6780 lea ecx, [esp+0x14]
        W32(c.esp + 0x4Cu, c.edi);  // 004A6784 mov [esp+0x4C], edi
        CallAt(c, 0x0011D640, 0x004A678D);  // 004A6788 call 0x0011D640
    }
    c.ebx = c.ebx + 1u;  // 004A678D inc ebx
    Push(c, c.ebx);  // 004A678E push ebx
    Push(c, c.ecx);  // 004A678F push ecx
    c.ecx = c.esp;  // 004A6790 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 004A6792 mov [esp+0x30], esp
    Push(c, 0x7FB8B4u);  // 004A6796 push 0x7FB8B4
    CallAt(c, 0x0011EB50, 0x004A67A0);  // 004A679B call 0x0011EB50
    Push(c, c.ecx);  // 004A67A0 push ecx
    c.eax = c.esp;  // 004A67A1 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 004A67A3 mov [esp+0x34], esp
    W8(c.eax, uint8_t(0x0u));  // 004A67A7 mov byte ptr [eax], 0x00
    Push(c, c.ecx);  // 004A67AA push ecx
    c.eax = c.esp;  // 004A67AB mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 004A67AD mov [esp+0x38], esp
    Push(c, c.ecx);  // 004A67B1 push ecx
    W32(c.eax, c.esi);  // 004A67B2 mov [eax], esi
    c.eax = c.esp;  // 004A67B4 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 004A67B6 mov [esp+0x3C], esp
    W32(c.eax, c.ebp);  // 004A67BA mov [eax], ebp
    CallAt(c, 0x004A5ED0, 0x004A67C1);  // 004A67BC call 0x004A5ED0
    c.eax = R32(c.esp + 0x74u);  // 004A67C1 mov eax, [esp+0x74]
    c.esp = c.esp + 0x14u;  // 004A67C5 add esp, 0x14
    if (int32_t(c.ebx) < int32_t(c.eax)) goto loc_004A65F0;  // 004A67CA jl 0x004A65F0
loc_004A67D0:
    c.ecx = R32(c.esp + 0x44u);  // 004A67D0 mov ecx, [esp+0x44]
    c.edi = Pop(c);  // 004A67D4 pop edi
    c.esi = Pop(c);  // 004A67D5 pop esi
    c.ebp = Pop(c);  // 004A67D6 pop ebp
    W32(c.fs_base, c.ecx);  // 004A67D7 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004A67DE pop ebx
    c.esp = c.esp + 0x40u;  // 004A67DF add esp, 0x40
    return Ret(c);  // 004A67E2 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(004799A0) { decomp::BroLvl_oran_ScrEnt_GetScriptNoteworthy_GetEntArray_event5_shelf_no_fall_trigger(ctx); }
DECOMP_FUNC(004906C0) { decomp::BroLvl_oran_SoldierOpenDoor(ctx); }
DECOMP_FUNC(0049B6F0) { decomp::BroLvl_oran_Ent_SetSightFlags_ScrIface_Alloc_ORA_E03L22a_KEL_WhattheBr(ctx); }
DECOMP_FUNC(0049BCD0) { decomp::BroLvl_oran_Event4StartHangars(ctx); }
DECOMP_FUNC(004A6060) { decomp::BroLvl_oran_AttachHalftrackCrew(ctx); }
