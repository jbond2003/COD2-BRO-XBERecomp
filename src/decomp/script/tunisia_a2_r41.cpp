// script / TUNISIA mission section, agent 2 round 41: tunisia level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;
// st(i) of the x87 stack
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }

// Bro_tunisia__crossroads_DestroyWall (004BF510): calls Scr_HashName ("tunisia::crossroads_DestroyWall"), the script interface's GScr_GetEntVar, BroLvl_tunisia_PlayBuildingExplodeSounds ("crossroads_destroywall_dust1"), Scr_Wait, BroScr_Exploder, the script interface's GScr_GetEntArray ("crossroads_rifle_1_guy"), BroScr_AppendIfValidEnt, the script interface's GScr_GetEntArray ("crossroads_rifle_2_guy"), BroScr_AppendIfValidEnt, the script interface's GScr_GetEntArray ("crossroads_breda_guy"), BroScr_AppendIfValidEnt, DynArray_Resize (2 times), the script interface's GScr_IsAlive, DynArray_Resize, the script interface's ScrEnt_GetOrigin, the script interface's Scr_Distance, DynArray_Resize, BroLvl_tunisia_RunOn_4B84F0, Scr_Free; sets to 1 the byte +0x68 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void Bro_tunisia__crossroads_DestroyWall(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    Push(c, 0xFFFFFFFFu);  // 004BF510 push 0xFFFFFFFF
    Push(c, 0x343EC6u);  // 004BF512 push 0x343EC6
    c.eax = R32(c.fs_base);  // 004BF517 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004BF51D push eax
    W32(c.fs_base, c.esp);  // 004BF51E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x38u;  // 004BF525 sub esp, 0x38
    Push(c, c.ebx);  // 004BF528 push ebx
    Push(c, c.ebp);  // 004BF529 push ebp
    Push(c, c.esi);  // 004BF52A push esi
    Push(c, c.edi);  // 004BF52B push edi
    c.eax = c.esp + 0x10u;  // 004BF52C lea eax, [esp+0x10]
    Push(c, 0x7FDF68u);  // 004BF530 push 0x7FDF68
    Push(c, c.eax);  // 004BF535 push eax
    CallAt(c, 0x0011D890, 0x004BF53B);  // 004BF536 call 0x0011D890
    c.eax = R32(c.eax);  // 004BF53B mov eax, [eax]
    c.ecx = R32(c.esp + 0x60u);  // 004BF53D mov ecx, [esp+0x60]
    Push(c, c.eax);  // 004BF541 push eax
    Push(c, 0xE2A210CFu);  // 004BF542 push 0xE2A210CF
    Push(c, c.ecx);  // 004BF547 push ecx
    CallAt(c, R32(0x9221C0u), 0x004BF54E);  // 004BF548 call [0x009221C0]
    c.esp = c.esp + 0x10u;  // 004BF54E add esp, 0x10
    c.ecx = c.esp;  // 004BF551 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 004BF553 mov [esp+0x14], esp
    Push(c, 0x7FDF48u);  // 004BF557 push 0x7FDF48
    CallAt(c, 0x0011EB50, 0x004BF561);  // 004BF55C call 0x0011EB50
    CallAt(c, 0x004B8370, 0x004BF566);  // 004BF561 call 0x004B8370
    Push(c, 0x3E4CCCCDu);  // 004BF566 push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x004BF570);  // 004BF56B call 0x0011E4F0
    c.eax = R32(0x921D6Cu);  // 004BF570 mov eax, [0x00921D6C]
    c.ebx = 0u;  // 004BF575 xor ebx, ebx
    c.esp = c.esp + 0x8u;  // 004BF577 add esp, 0x08
    if (c.eax != c.ebx) {  // 004BF57C jz 0x004BF583
        c.ecx = c.eax + 0x4u;  // 004BF57E lea ecx, [eax+0x04]
        goto loc_004BF585;  // 004BF581 jmp 0x004BF585
    }
    c.ecx = 0u;  // 004BF583 xor ecx, ecx
loc_004BF585:
    Push(c, c.ecx);  // 004BF585 push ecx
    c.eax = c.esp;  // 004BF586 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004BF588 mov [esp+0x14], esp
    W32(c.eax, 0x66u);  // 004BF58C mov dword ptr [eax], 0x66
    c.edx = R32(c.ecx);  // 004BF592 mov edx, [ecx]
    Push(c, c.ecx);  // 004BF594 push ecx
    c.eax = c.esp;  // 004BF595 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004BF597 mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 004BF59B mov [eax], edx
    CallAt(c, 0x001A9BF0, 0x004BF5A2);  // 004BF59D call 0x001A9BF0
    c.esp = c.esp + 0x8u;  // 004BF5A2 add esp, 0x08
    W32(c.esp + 0x18u, c.ebx);  // 004BF5A5 mov [esp+0x18], ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 004BF5A9 mov [esp+0x1C], ebx
    W32(c.esp + 0x20u, c.ebx);  // 004BF5AD mov [esp+0x20], ebx
    Push(c, 0x7FDF30u);  // 004BF5B1 push 0x7FDF30
    c.ecx = c.esp + 0x14u;  // 004BF5B6 lea ecx, [esp+0x14]
    W32(c.esp + 0x54u, c.ebx);  // 004BF5BA mov [esp+0x54], ebx
    CallAt(c, 0x0011EB50, 0x004BF5C3);  // 004BF5BE call 0x0011EB50
    Push(c, c.ecx);  // 004BF5C3 push ecx
    W32(c.esp + 0x18u, c.esp);  // 004BF5C4 mov [esp+0x18], esp
    c.esi = c.esp;  // 004BF5C8 mov esi, esp
    Push(c, c.ebx);  // 004BF5CA push ebx
    Push(c, c.ebx);  // 004BF5CB push ebx
    Push(c, c.ebx);  // 004BF5CC push ebx
    c.eax = c.esp + 0x20u;  // 004BF5CD lea eax, [esp+0x20]
    Push(c, 0x2D36ED4Eu);  // 004BF5D1 push 0x2D36ED4E
    Push(c, c.eax);  // 004BF5D6 push eax
    W8(c.esp + 0x68u, uint8_t(0x1u));  // 004BF5D7 mov byte ptr [esp+0x68], 0x01
    CallAt(c, R32(0x9221C4u), 0x004BF5E2);  // 004BF5DC call [0x009221C4]
    c.ecx = c.esp + 0x30u;  // 004BF5E2 lea ecx, [esp+0x30]
    c.esp = c.esp + 0x14u;  // 004BF5E6 add esp, 0x14
    Push(c, c.ecx);  // 004BF5E9 push ecx
    W32(c.esi, c.eax);  // 004BF5EA mov [esi], eax
    CallAt(c, 0x001A8840, 0x004BF5F1);  // 004BF5EC call 0x001A8840
    c.esp = c.esp + 0x8u;  // 004BF5F1 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 004BF5F4 lea ecx, [esp+0x10]
    W8(c.esp + 0x50u, uint8_t((c.ebx & 0xFF)));  // 004BF5F8 mov byte ptr [esp+0x50], bl
    CallAt(c, 0x0011D640, 0x004BF601);  // 004BF5FC call 0x0011D640
    Push(c, 0x7FDF18u);  // 004BF601 push 0x7FDF18
    c.ecx = c.esp + 0x14u;  // 004BF606 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004BF60F);  // 004BF60A call 0x0011EB50
    Push(c, c.ecx);  // 004BF60F push ecx
    W32(c.esp + 0x18u, c.esp);  // 004BF610 mov [esp+0x18], esp
    c.esi = c.esp;  // 004BF614 mov esi, esp
    Push(c, c.ebx);  // 004BF616 push ebx
    Push(c, c.ebx);  // 004BF617 push ebx
    Push(c, c.ebx);  // 004BF618 push ebx
    c.edx = c.esp + 0x20u;  // 004BF619 lea edx, [esp+0x20]
    Push(c, 0x2D36ED4Eu);  // 004BF61D push 0x2D36ED4E
    Push(c, c.edx);  // 004BF622 push edx
    W8(c.esp + 0x68u, uint8_t(0x2u));  // 004BF623 mov byte ptr [esp+0x68], 0x02
    CallAt(c, R32(0x9221C4u), 0x004BF62E);  // 004BF628 call [0x009221C4]
    W32(c.esi, c.eax);  // 004BF62E mov [esi], eax
    c.eax = c.esp + 0x30u;  // 004BF630 lea eax, [esp+0x30]
    c.esp = c.esp + 0x14u;  // 004BF634 add esp, 0x14
    Push(c, c.eax);  // 004BF637 push eax
    CallAt(c, 0x001A8840, 0x004BF63D);  // 004BF638 call 0x001A8840
    c.esp = c.esp + 0x8u;  // 004BF63D add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 004BF640 lea ecx, [esp+0x10]
    W8(c.esp + 0x50u, uint8_t((c.ebx & 0xFF)));  // 004BF644 mov byte ptr [esp+0x50], bl
    CallAt(c, 0x0011D640, 0x004BF64D);  // 004BF648 call 0x0011D640
    Push(c, 0x7FDF00u);  // 004BF64D push 0x7FDF00
    c.ecx = c.esp + 0x14u;  // 004BF652 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004BF65B);  // 004BF656 call 0x0011EB50
    Push(c, c.ecx);  // 004BF65B push ecx
    W32(c.esp + 0x18u, c.esp);  // 004BF65C mov [esp+0x18], esp
    c.esi = c.esp;  // 004BF660 mov esi, esp
    Push(c, c.ebx);  // 004BF662 push ebx
    Push(c, c.ebx);  // 004BF663 push ebx
    Push(c, c.ebx);  // 004BF664 push ebx
    c.ecx = c.esp + 0x20u;  // 004BF665 lea ecx, [esp+0x20]
    Push(c, 0x2D36ED4Eu);  // 004BF669 push 0x2D36ED4E
    Push(c, c.ecx);  // 004BF66E push ecx
    W8(c.esp + 0x68u, uint8_t(0x3u));  // 004BF66F mov byte ptr [esp+0x68], 0x03
    CallAt(c, R32(0x9221C4u), 0x004BF67A);  // 004BF674 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004BF67A add esp, 0x14
    W32(c.esi, c.eax);  // 004BF67D mov [esi], eax
    c.edx = c.esp + 0x1Cu;  // 004BF67F lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004BF683 push edx
    CallAt(c, 0x001A8840, 0x004BF689);  // 004BF684 call 0x001A8840
    c.esp = c.esp + 0x8u;  // 004BF689 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 004BF68C lea ecx, [esp+0x10]
    W8(c.esp + 0x50u, uint8_t((c.ebx & 0xFF)));  // 004BF690 mov byte ptr [esp+0x50], bl
    CallAt(c, 0x0011D640, 0x004BF699);  // 004BF694 call 0x0011D640
    c.eax = R32(c.esp + 0x20u);  // 004BF699 mov eax, [esp+0x20]
    LoadSS(c, 0, R32(0x7FDEFCu));  // 004BF69D movss xmm0, dword ptr [0x007FDEFC]
    c.ecx = 0u;  // 004BF6A5 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 004BF6A9 setnle cl
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 004BF6AC movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(0x7FDEF8u));  // 004BF6B2 movss xmm0, dword ptr [0x007FDEF8]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 004BF6BA movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(0x7FDEF4u));  // 004BF6C0 movss xmm0, dword ptr [0x007FDEF4]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 004BF6C8 movss [esp+0x2C], xmm0
    if (c.ecx == c.ebx) goto loc_004BF81E;  // 004BF6D0 jz 0x004BF81E
    c.edi = 0u;  // 004BF6D6 xor edi, edi
    c.esi = 0x1u;  // 004BF6D8 mov esi, 0x01
    c.ecx = c.ecx;  // 004BF6DD lea ecx, [ecx]
loc_004BF6E0:
    c.ebp = c.esi - 0x1u;  // 004BF6E0 lea ebp, [esi-0x01]
    if (c.ebp < c.eax) {  // 004BF6E5 jnb 0x004BF6EF
        c.eax = R32(c.esp + 0x18u);  // 004BF6E7 mov eax, [esp+0x18]
        c.eax = c.eax + c.edi;  // 004BF6EB add eax, edi
        goto loc_004BF704;  // 004BF6ED jmp 0x004BF704
    }
    c.ecx = c.esi + 0x3u;  // 004BF6EF lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 004BF6F2 push ecx
    Push(c, c.esi);  // 004BF6F3 push esi
    c.ecx = c.esp + 0x20u;  // 004BF6F4 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x004BF6FD);  // 004BF6F8 call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 004BF6FD mov edx, [esp+0x18]
    c.eax = c.edi + c.edx * 1;  // 004BF701 lea eax, [edi+edx*1]
loc_004BF704:
    c.eax = R32(c.eax);  // 004BF704 mov eax, [eax]
    Push(c, c.eax);  // 004BF706 push eax
    CallAt(c, R32(0x922214u), 0x004BF70D);  // 004BF707 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004BF70D add esp, 0x04
    if (c.eax == 0) goto loc_004BF802;  // 004BF712 jz 0x004BF802
    if (c.ebp < R32(c.esp + 0x20u)) {  // 004BF71C jnb 0x004BF727
        c.ecx = R32(c.esp + 0x18u);  // 004BF71E mov ecx, [esp+0x18]
        c.eax = c.edi + c.ecx * 1;  // 004BF722 lea eax, [edi+ecx*1]
        goto loc_004BF73B;  // 004BF725 jmp 0x004BF73B
    }
    c.edx = c.esi + 0x3u;  // 004BF727 lea edx, [esi+0x03]
    Push(c, c.edx);  // 004BF72A push edx
    Push(c, c.esi);  // 004BF72B push esi
    c.ecx = c.esp + 0x20u;  // 004BF72C lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x004BF735);  // 004BF730 call 0x00015A90
    c.eax = R32(c.esp + 0x18u);  // 004BF735 mov eax, [esp+0x18]
    c.eax = c.eax + c.edi;  // 004BF739 add eax, edi
loc_004BF73B:
    c.eax = R32(c.eax);  // 004BF73B mov eax, [eax]
    Push(c, c.eax);  // 004BF73D push eax
    CallAt(c, R32(0x922210u), 0x004BF744);  // 004BF73E call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004BF744 add esp, 0x04
    if (c.eax == 0) goto loc_004BF802;  // 004BF749 jz 0x004BF802
    if (c.ebp < R32(c.esp + 0x20u)) {  // 004BF753 jnb 0x004BF75E
        c.ecx = R32(c.esp + 0x18u);  // 004BF755 mov ecx, [esp+0x18]
        c.eax = c.edi + c.ecx * 1;  // 004BF759 lea eax, [edi+ecx*1]
        goto loc_004BF772;  // 004BF75C jmp 0x004BF772
    }
    c.edx = c.esi + 0x3u;  // 004BF75E lea edx, [esi+0x03]
    Push(c, c.edx);  // 004BF761 push edx
    Push(c, c.esi);  // 004BF762 push esi
    c.ecx = c.esp + 0x20u;  // 004BF763 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x004BF76C);  // 004BF767 call 0x00015A90
    c.eax = R32(c.esp + 0x18u);  // 004BF76C mov eax, [esp+0x18]
    c.eax = c.eax + c.edi;  // 004BF770 add eax, edi
loc_004BF772:
    c.ecx = R32(c.eax);  // 004BF772 mov ecx, [eax]
    Push(c, c.ecx);  // 004BF774 push ecx
    c.edx = c.esp + 0x40u;  // 004BF775 lea edx, [esp+0x40]
    Push(c, c.edx);  // 004BF779 push edx
    CallAt(c, R32(0x922B20u), 0x004BF780);  // 004BF77A call [0x00922B20]
    c.ecx = R32(c.eax);  // 004BF780 mov ecx, [eax]
    W32(c.esp + 0x38u, c.ecx);  // 004BF782 mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x4u);  // 004BF786 mov edx, [eax+0x04]
    W32(c.esp + 0x3Cu, c.edx);  // 004BF789 mov [esp+0x3C], edx
    c.eax = R32(c.eax + 0x8u);  // 004BF78D mov eax, [eax+0x08]
    c.ecx = c.esp + 0x2Cu;  // 004BF790 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 004BF794 push ecx
    c.edx = c.esp + 0x3Cu;  // 004BF795 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 004BF799 push edx
    W32(c.esp + 0x48u, c.eax);  // 004BF79A mov [esp+0x48], eax
    CallAt(c, R32(0x922268u), 0x004BF7A4);  // 004BF79E call [0x00922268]
    x87_push(c, double(F(0x7E5BF4u)));  // 004BF7A4 fld [0x007E5BF4]
    c.esp = c.esp + 0x10u;  // 004BF7AA add esp, 0x10
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 004BF7AD fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 004BF7AF fstp st0
    if (!(da > db)) goto loc_004BF802;  // 004BF7B1 jbe 0x004BF802
    if (c.ebp < R32(c.esp + 0x20u)) {  // 004BF7B7 jnb 0x004BF7C1
        c.eax = R32(c.esp + 0x18u);  // 004BF7B9 mov eax, [esp+0x18]
        c.eax = c.eax + c.edi;  // 004BF7BD add eax, edi
        goto loc_004BF7D6;  // 004BF7BF jmp 0x004BF7D6
    }
    c.ecx = c.esi + 0x3u;  // 004BF7C1 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 004BF7C4 push ecx
    Push(c, c.esi);  // 004BF7C5 push esi
    c.ecx = c.esp + 0x20u;  // 004BF7C6 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x004BF7CF);  // 004BF7CA call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 004BF7CF mov edx, [esp+0x18]
    c.eax = c.edi + c.edx * 1;  // 004BF7D3 lea eax, [edi+edx*1]
loc_004BF7D6:
    c.edx = R32(c.esp + 0x24u);  // 004BF7D6 mov edx, [esp+0x24]
    c.eax = R32(c.eax);  // 004BF7DA mov eax, [eax]
    c.esp = c.esp - 0xCu;  // 004BF7DC sub esp, 0x0C
    c.ecx = c.esp;  // 004BF7DF mov ecx, esp
    W32(c.ecx, c.edx);  // 004BF7E1 mov [ecx], edx
    c.edx = R32(c.esp + 0x34u);  // 004BF7E3 mov edx, [esp+0x34]
    W32(c.ecx + 0x4u, c.edx);  // 004BF7E7 mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0x38u);  // 004BF7EA mov edx, [esp+0x38]
    Push(c, c.ecx);  // 004BF7EE push ecx
    W32(c.ecx + 0x8u, c.edx);  // 004BF7EF mov [ecx+0x08], edx
    c.ecx = c.esp;  // 004BF7F2 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 004BF7F4 mov [esp+0x24], esp
    W32(c.ecx, c.eax);  // 004BF7F8 mov [ecx], eax
    CallAt(c, 0x004B84F0, 0x004BF7FF);  // 004BF7FA call 0x004B84F0
    c.esp = c.esp + 0x10u;  // 004BF7FF add esp, 0x10
loc_004BF802:
    c.eax = R32(c.esp + 0x20u);  // 004BF802 mov eax, [esp+0x20]
    c.esi = c.esi + 1u;  // 004BF806 inc esi
    c.edx = 0u;  // 004BF807 xor edx, edx
    c.ecx = c.esi - 0x1u;  // 004BF809 lea ecx, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 004BF80C add edi, 0x04
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 004BF811 setl dl
    c.ecx = c.edx;  // 004BF814 mov ecx, edx
    if (c.ecx != c.ebx) goto loc_004BF6E0;  // 004BF818 jnz 0x004BF6E0
loc_004BF81E:
    c.eax = R32(c.esp + 0x18u);  // 004BF81E mov eax, [esp+0x18]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x50u, 0xFFFFFFFFu);  // 004BF824 mov dword ptr [esp+0x50], 0xFFFFFFFF
    if (ua != ub) {  // 004BF82C jz 0x004BF837
        Push(c, c.eax);  // 004BF82E push eax
        CallAt(c, 0x002F5E10, 0x004BF834);  // 004BF82F call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004BF834 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x48u);  // 004BF837 mov ecx, [esp+0x48]
    c.edi = Pop(c);  // 004BF83B pop edi
    c.esi = Pop(c);  // 004BF83C pop esi
    c.ebp = Pop(c);  // 004BF83D pop ebp
    W32(c.fs_base, c.ecx);  // 004BF83E mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004BF845 pop ebx
    c.esp = c.esp + 0x44u;  // 004BF846 add esp, 0x44
    return Ret(c);  // 004BF849 ret
}

// BroLvl_tunisia_HashName_GetEntVar_tunisia_utility_DestroyObjec (004C05F0): calls Scr_HashName ("tunisia_utility::DestroyObject"), the script interface's GScr_GetEntVar, ScrCall_ScrEnt_GetTarget (2 times), the script interface's GScr_GetEntArray, the script interface's GScr_GetEntArray ("koppel_1_guy"), BroScr_AppendIfValidEnt, the script interface's GScr_GetEntArray ("koppel_2_guy"), BroScr_AppendIfValidEnt, DynArray_Resize (2 times), the script interface's GScr_IsAlive, the script interface's ScrEnt_GetOrigin, DynArray_Resize, ScrCall_ScrEnt_GetOrigin, the script interface's Scr_Distance, ScrCall_ScrEnt_GetOrigin, BroLvl_prologue_DynArray_At_Resize, BroLvl_tunisia_RunOn_4B84F0, ScrCall_ScrEnt_GetTarget, BroLvl_tunisia_PlayBarrelImpact, Scr_Wait, the script interface's GScr_Delete, Scr_WaitFrames, the script interface's ScrEnt_GetOrigin, the script interface's GScr_RadiusDamage, the script interface's GScr_Delete, Scr_Free; in an SEH frame, its script strings released
void BroLvl_tunisia_HashName_GetEntVar_tunisia_utility_DestroyObjec(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    c.eax = R32(c.fs_base);  // 004C05F0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 004C05F6 push 0xFFFFFFFF
    Push(c, 0x343FCFu);  // 004C05F8 push 0x343FCF
    Push(c, c.eax);  // 004C05FD push eax
    W32(c.fs_base, c.esp);  // 004C05FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x48u;  // 004C0605 sub esp, 0x48
    Push(c, c.ebx);  // 004C0608 push ebx
    Push(c, c.ebp);  // 004C0609 push ebp
    Push(c, c.esi);  // 004C060A push esi
    Push(c, c.edi);  // 004C060B push edi
    c.eax = c.esp + 0x14u;  // 004C060C lea eax, [esp+0x14]
    Push(c, 0x7FD540u);  // 004C0610 push 0x7FD540
    Push(c, c.eax);  // 004C0615 push eax
    CallAt(c, 0x0011D890, 0x004C061B);  // 004C0616 call 0x0011D890
    c.eax = R32(c.eax);  // 004C061B mov eax, [eax]
    c.ecx = R32(c.esp + 0x70u);  // 004C061D mov ecx, [esp+0x70]
    Push(c, c.eax);  // 004C0621 push eax
    Push(c, 0xE2A210CFu);  // 004C0622 push 0xE2A210CF
    Push(c, c.ecx);  // 004C0627 push ecx
    CallAt(c, R32(0x9221C0u), 0x004C062E);  // 004C0628 call [0x009221C0]
    c.esp = c.esp + 0x14u;  // 004C062E add esp, 0x14
    c.edx = c.esp + 0x14u;  // 004C0631 lea edx, [esp+0x14]
    Push(c, c.edx);  // 004C0635 push edx
    c.ecx = c.esp + 0x6Cu;  // 004C0636 lea ecx, [esp+0x6C]
    CallAt(c, 0x00119E50, 0x004C063F);  // 004C063A call 0x00119E50
    c.ecx = R32(c.eax);  // 004C063F mov ecx, [eax]
    c.ebp = 0u;  // 004C0641 xor ebp, ebp
    ua = c.ecx; ub = c.ebp;
    c.ecx = c.esp + 0x14u;  // 004C0645 lea ecx, [esp+0x14]
    SetLow8(c.ebx, (ua == ub) ? 1u : 0u);  // 004C0649 setz bl
    CallAt(c, 0x0011D640, 0x004C0651);  // 004C064C call 0x0011D640
    if ((c.ebx & 0xFF) != 0) goto loc_004C0940;  // 004C0653 jnz 0x004C0940
    c.eax = c.esp + 0x14u;  // 004C0659 lea eax, [esp+0x14]
    Push(c, c.eax);  // 004C065D push eax
    c.ecx = c.esp + 0x6Cu;  // 004C065E lea ecx, [esp+0x6C]
    CallAt(c, 0x00119E50, 0x004C0667);  // 004C0662 call 0x00119E50
    Push(c, c.ebp);  // 004C0667 push ebp
    Push(c, c.ebp);  // 004C0668 push ebp
    Push(c, c.ebp);  // 004C0669 push ebp
    Push(c, 0xD786B4Cu);  // 004C066A push 0xD786B4C
    Push(c, c.eax);  // 004C066F push eax
    W32(c.esp + 0x74u, c.ebp);  // 004C0670 mov [esp+0x74], ebp
    CallAt(c, R32(0x9221C4u), 0x004C067A);  // 004C0674 call [0x009221C4]
    c.edi = c.eax;  // 004C067A mov edi, eax
    c.esp = c.esp + 0x14u;  // 004C067C add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 004C067F lea ecx, [esp+0x14]
    W32(c.esp + 0x10u, c.edi);  // 004C0683 mov [esp+0x10], edi
    W32(c.esp + 0x60u, 0xFFFFFFFFu);  // 004C0687 mov dword ptr [esp+0x60], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004C0694);  // 004C068F call 0x0011D640
    Push(c, c.edi);  // 004C0694 push edi
    CallAt(c, R32(0x922214u), 0x004C069B);  // 004C0695 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004C069B add esp, 0x04
    if (c.eax == 0) goto loc_004C0940;  // 004C06A0 jz 0x004C0940
    W32(c.esp + 0x1Cu, c.ebp);  // 004C06A6 mov [esp+0x1C], ebp
    W32(c.esp + 0x20u, c.ebp);  // 004C06AA mov [esp+0x20], ebp
    W32(c.esp + 0x24u, c.ebp);  // 004C06AE mov [esp+0x24], ebp
    c.ebx = 0x1u;  // 004C06B2 mov ebx, 0x01
    Push(c, 0x7FE03Cu);  // 004C06B7 push 0x7FE03C
    c.ecx = c.esp + 0x18u;  // 004C06BC lea ecx, [esp+0x18]
    W32(c.esp + 0x64u, c.ebx);  // 004C06C0 mov [esp+0x64], ebx
    CallAt(c, 0x0011EB50, 0x004C06C9);  // 004C06C4 call 0x0011EB50
    Push(c, c.ecx);  // 004C06C9 push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 004C06CA mov [esp+0x1C], esp
    c.esi = c.esp;  // 004C06CE mov esi, esp
    Push(c, c.ebp);  // 004C06D0 push ebp
    Push(c, c.ebp);  // 004C06D1 push ebp
    Push(c, c.ebp);  // 004C06D2 push ebp
    c.ecx = c.esp + 0x24u;  // 004C06D3 lea ecx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 004C06D7 push 0xD786B4C
    Push(c, c.ecx);  // 004C06DC push ecx
    W8(c.esp + 0x78u, uint8_t(0x2u));  // 004C06DD mov byte ptr [esp+0x78], 0x02
    CallAt(c, R32(0x9221C4u), 0x004C06E8);  // 004C06E2 call [0x009221C4]
    c.edx = c.esp + 0x34u;  // 004C06E8 lea edx, [esp+0x34]
    c.esp = c.esp + 0x14u;  // 004C06EC add esp, 0x14
    Push(c, c.edx);  // 004C06EF push edx
    W32(c.esi, c.eax);  // 004C06F0 mov [esi], eax
    CallAt(c, 0x001A8840, 0x004C06F7);  // 004C06F2 call 0x001A8840
    c.esp = c.esp + 0x8u;  // 004C06F7 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 004C06FA lea ecx, [esp+0x14]
    W8(c.esp + 0x60u, uint8_t((c.ebx & 0xFF)));  // 004C06FE mov byte ptr [esp+0x60], bl
    CallAt(c, 0x0011D640, 0x004C0707);  // 004C0702 call 0x0011D640
    Push(c, 0x7FE02Cu);  // 004C0707 push 0x7FE02C
    c.ecx = c.esp + 0x18u;  // 004C070C lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004C0715);  // 004C0710 call 0x0011EB50
    Push(c, c.ecx);  // 004C0715 push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 004C0716 mov [esp+0x1C], esp
    c.esi = c.esp;  // 004C071A mov esi, esp
    Push(c, c.ebp);  // 004C071C push ebp
    Push(c, c.ebp);  // 004C071D push ebp
    Push(c, c.ebp);  // 004C071E push ebp
    c.eax = c.esp + 0x24u;  // 004C071F lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 004C0723 push 0xD786B4C
    Push(c, c.eax);  // 004C0728 push eax
    W8(c.esp + 0x78u, uint8_t(0x3u));  // 004C0729 mov byte ptr [esp+0x78], 0x03
    CallAt(c, R32(0x9221C4u), 0x004C0734);  // 004C072E call [0x009221C4]
    c.ecx = c.esp + 0x34u;  // 004C0734 lea ecx, [esp+0x34]
    c.esp = c.esp + 0x14u;  // 004C0738 add esp, 0x14
    Push(c, c.ecx);  // 004C073B push ecx
    W32(c.esi, c.eax);  // 004C073C mov [esi], eax
    CallAt(c, 0x001A8840, 0x004C0743);  // 004C073E call 0x001A8840
    c.esp = c.esp + 0x8u;  // 004C0743 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 004C0746 lea ecx, [esp+0x14]
    W8(c.esp + 0x60u, uint8_t((c.ebx & 0xFF)));  // 004C074A mov byte ptr [esp+0x60], bl
    CallAt(c, 0x0011D640, 0x004C0753);  // 004C074E call 0x0011D640
    c.ecx = R32(c.esp + 0x24u);  // 004C0753 mov ecx, [esp+0x24]
    c.eax = 0u;  // 004C0757 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 004C075B setnle al
    if (c.eax == c.ebp) goto loc_004C08B2;  // 004C0760 jz 0x004C08B2
    c.edi = 0u;  // 004C0766 xor edi, edi
    c.esi = c.ebx;  // 004C0768 mov esi, ebx
    c.ebx = c.ebx;  // 004C076A lea ebx, [ebx]
loc_004C0770:
    c.ebx = c.esi - 0x1u;  // 004C0770 lea ebx, [esi-0x01]
    if (c.ebx < c.ecx) {  // 004C0775 jnb 0x004C0780
        c.edx = R32(c.esp + 0x1Cu);  // 004C0777 mov edx, [esp+0x1C]
        c.eax = c.edi + c.edx * 1;  // 004C077B lea eax, [edi+edx*1]
        goto loc_004C0795;  // 004C077E jmp 0x004C0795
    }
    c.eax = c.esi + 0x3u;  // 004C0780 lea eax, [esi+0x03]
    Push(c, c.eax);  // 004C0783 push eax
    Push(c, c.esi);  // 004C0784 push esi
    c.ecx = c.esp + 0x24u;  // 004C0785 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x004C078E);  // 004C0789 call 0x00015A90
    c.ecx = R32(c.esp + 0x1Cu);  // 004C078E mov ecx, [esp+0x1C]
    c.eax = c.edi + c.ecx * 1;  // 004C0792 lea eax, [edi+ecx*1]
loc_004C0795:
    c.edx = R32(c.eax);  // 004C0795 mov edx, [eax]
    Push(c, c.edx);  // 004C0797 push edx
    CallAt(c, R32(0x922214u), 0x004C079E);  // 004C0798 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004C079E add esp, 0x04
    if (c.eax == 0) goto loc_004C0892;  // 004C07A3 jz 0x004C0892
    if (c.ebx < R32(c.esp + 0x24u)) {  // 004C07AD jnb 0x004C07B7
        c.eax = R32(c.esp + 0x1Cu);  // 004C07AF mov eax, [esp+0x1C]
        c.eax = c.eax + c.edi;  // 004C07B3 add eax, edi
        goto loc_004C07CC;  // 004C07B5 jmp 0x004C07CC
    }
    c.ecx = c.esi + 0x3u;  // 004C07B7 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 004C07BA push ecx
    Push(c, c.esi);  // 004C07BB push esi
    c.ecx = c.esp + 0x24u;  // 004C07BC lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x004C07C5);  // 004C07C0 call 0x00015A90
    c.edx = R32(c.esp + 0x1Cu);  // 004C07C5 mov edx, [esp+0x1C]
    c.eax = c.edi + c.edx * 1;  // 004C07C9 lea eax, [edi+edx*1]
loc_004C07CC:
    c.eax = R32(c.eax);  // 004C07CC mov eax, [eax]
    Push(c, c.eax);  // 004C07CE push eax
    CallAt(c, R32(0x922210u), 0x004C07D5);  // 004C07CF call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004C07D5 add esp, 0x04
    if (c.eax == 0) goto loc_004C0892;  // 004C07DA jz 0x004C0892
    c.eax = R32(c.esp + 0x10u);  // 004C07E0 mov eax, [esp+0x10]
    Push(c, c.eax);  // 004C07E4 push eax
    c.ecx = c.esp + 0x38u;  // 004C07E5 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 004C07E9 push ecx
    CallAt(c, R32(0x922B20u), 0x004C07F0);  // 004C07EA call [0x00922B20]
    c.edx = R32(c.eax);  // 004C07F0 mov edx, [eax]
    W32(c.esp + 0x30u, c.edx);  // 004C07F2 mov [esp+0x30], edx
    c.ecx = R32(c.eax + 0x4u);  // 004C07F6 mov ecx, [eax+0x04]
    W32(c.esp + 0x34u, c.ecx);  // 004C07F9 mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x8u);  // 004C07FD mov edx, [eax+0x08]
    c.eax = R32(c.esp + 0x2Cu);  // 004C0800 mov eax, [esp+0x2C]
    c.esp = c.esp + 0x8u;  // 004C0804 add esp, 0x08
    ua = c.ebx; ub = c.eax;
    W32(c.esp + 0x30u, c.edx);  // 004C0809 mov [esp+0x30], edx
    if (ua < ub) {  // 004C080D jnb 0x004C0818
        c.eax = R32(c.esp + 0x1Cu);  // 004C080F mov eax, [esp+0x1C]
        c.ecx = c.edi + c.eax * 1;  // 004C0813 lea ecx, [edi+eax*1]
        goto loc_004C082D;  // 004C0816 jmp 0x004C082D
    }
    c.ecx = c.esi + 0x3u;  // 004C0818 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 004C081B push ecx
    Push(c, c.esi);  // 004C081C push esi
    c.ecx = c.esp + 0x24u;  // 004C081D lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x004C0826);  // 004C0821 call 0x00015A90
    c.edx = R32(c.esp + 0x1Cu);  // 004C0826 mov edx, [esp+0x1C]
    c.ecx = c.edi + c.edx * 1;  // 004C082A lea ecx, [edi+edx*1]
loc_004C082D:
    c.eax = c.esp + 0x40u;  // 004C082D lea eax, [esp+0x40]
    Push(c, c.eax);  // 004C0831 push eax
    CallAt(c, 0x00119DA0, 0x004C0837);  // 004C0832 call 0x00119DA0
    c.ecx = c.esp + 0x28u;  // 004C0837 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 004C083B push ecx
    Push(c, c.eax);  // 004C083C push eax
    CallAt(c, R32(0x922268u), 0x004C0843);  // 004C083D call [0x00922268]
    x87_push(c, double(F(0x7E5BF4u)));  // 004C0843 fld [0x007E5BF4]
    c.esp = c.esp + 0x8u;  // 004C0849 add esp, 0x08
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 004C084C fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 004C084E fstp st0
    if (!(da > db)) goto loc_004C0892;  // 004C0850 jbe 0x004C0892
    c.edx = c.esp + 0x4Cu;  // 004C0852 lea edx, [esp+0x4C]
    Push(c, c.edx);  // 004C0856 push edx
    c.ecx = c.esp + 0x14u;  // 004C0857 lea ecx, [esp+0x14]
    CallAt(c, 0x00119DA0, 0x004C0860);  // 004C085B call 0x00119DA0
    c.edx = R32(c.eax);  // 004C0860 mov edx, [eax]
    c.esp = c.esp - 0xCu;  // 004C0862 sub esp, 0x0C
    c.ecx = c.esp;  // 004C0865 mov ecx, esp
    W32(c.ecx, c.edx);  // 004C0867 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 004C0869 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004C086C mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 004C086F mov [ecx+0x04], edx
    W32(c.ecx + 0x8u, c.eax);  // 004C0872 mov [ecx+0x08], eax
    Push(c, c.ebx);  // 004C0875 push ebx
    c.ecx = c.esp + 0x2Cu;  // 004C0876 lea ecx, [esp+0x2C]
    CallAt(c, 0x0045CB70, 0x004C087F);  // 004C087A call 0x0045CB70
    c.edx = R32(c.eax);  // 004C087F mov edx, [eax]
    Push(c, c.ecx);  // 004C0881 push ecx
    c.ecx = c.esp;  // 004C0882 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 004C0884 mov [esp+0x28], esp
    W32(c.ecx, c.edx);  // 004C0888 mov [ecx], edx
    CallAt(c, 0x004B84F0, 0x004C088F);  // 004C088A call 0x004B84F0
    c.esp = c.esp + 0x10u;  // 004C088F add esp, 0x10
loc_004C0892:
    c.ecx = R32(c.esp + 0x24u);  // 004C0892 mov ecx, [esp+0x24]
    c.esi = c.esi + 1u;  // 004C0896 inc esi
    c.edx = 0u;  // 004C0897 xor edx, edx
    c.eax = c.esi - 0x1u;  // 004C0899 lea eax, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 004C089C add edi, 0x04
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 004C08A1 setl dl
    c.eax = c.edx;  // 004C08A4 mov eax, edx
    if (c.eax != c.ebp) goto loc_004C0770;  // 004C08A8 jnz 0x004C0770
    c.edi = R32(c.esp + 0x10u);  // 004C08AE mov edi, [esp+0x10]
loc_004C08B2:
    Push(c, c.ecx);  // 004C08B2 push ecx
    c.eax = c.esp;  // 004C08B3 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004C08B5 mov [esp+0x1C], esp
    Push(c, c.eax);  // 004C08B9 push eax
    c.ecx = c.esp + 0x70u;  // 004C08BA lea ecx, [esp+0x70]
    CallAt(c, 0x00119E50, 0x004C08C3);  // 004C08BE call 0x00119E50
    CallAt(c, 0x004B8450, 0x004C08C8);  // 004C08C3 call 0x004B8450
    Push(c, 0x3E4CCCCDu);  // 004C08C8 push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x004C08D2);  // 004C08CD call 0x0011E4F0
    Push(c, c.edi);  // 004C08D2 push edi
    CallAt(c, R32(0x922540u), 0x004C08D9);  // 004C08D3 call [0x00922540]
    Push(c, c.ebp);  // 004C08D9 push ebp
    CallAt(c, 0x0011E540, 0x004C08DF);  // 004C08DA call 0x0011E540
    c.esi = R32(c.esp + 0x78u);  // 004C08DF mov esi, [esp+0x78]
    c.ecx = c.esp + 0x5Cu;  // 004C08E3 lea ecx, [esp+0x5C]
    Push(c, c.esi);  // 004C08E7 push esi
    Push(c, c.ecx);  // 004C08E8 push ecx
    CallAt(c, R32(0x922B20u), 0x004C08EF);  // 004C08E9 call [0x00922B20]
    c.edx = R32(c.eax);  // 004C08EF mov edx, [eax]
    W32(c.esp + 0x40u, c.edx);  // 004C08F1 mov [esp+0x40], edx
    c.ecx = R32(c.eax + 0x4u);  // 004C08F5 mov ecx, [eax+0x04]
    Push(c, 0x42480000u);  // 004C08F8 push 0x42480000
    W32(c.esp + 0x48u, c.ecx);  // 004C08FD mov [esp+0x48], ecx
    c.edx = R32(c.eax + 0x8u);  // 004C0901 mov edx, [eax+0x08]
    Push(c, 0x437A0000u);  // 004C0904 push 0x437A0000
    c.eax = c.esp + 0x48u;  // 004C0909 lea eax, [esp+0x48]
    Push(c, 0x43400000u);  // 004C090D push 0x43400000
    Push(c, c.eax);  // 004C0912 push eax
    W32(c.esp + 0x58u, c.edx);  // 004C0913 mov [esp+0x58], edx
    CallAt(c, R32(0x922428u), 0x004C091D);  // 004C0917 call [0x00922428]
    Push(c, c.esi);  // 004C091D push esi
    CallAt(c, R32(0x922540u), 0x004C0924);  // 004C091E call [0x00922540]
    c.eax = R32(c.esp + 0x48u);  // 004C0924 mov eax, [esp+0x48]
    c.esp = c.esp + 0x2Cu;  // 004C0928 add esp, 0x2C
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x60u, 0xFFFFFFFFu);  // 004C092D mov dword ptr [esp+0x60], 0xFFFFFFFF
    if (ua == ub) goto loc_004C0940;  // 004C0935 jz 0x004C0940
    Push(c, c.eax);  // 004C0937 push eax
    CallAt(c, 0x002F5E10, 0x004C093D);  // 004C0938 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 004C093D add esp, 0x04
loc_004C0940:
    c.ecx = R32(c.esp + 0x58u);  // 004C0940 mov ecx, [esp+0x58]
    c.edi = Pop(c);  // 004C0944 pop edi
    c.esi = Pop(c);  // 004C0945 pop esi
    c.ebp = Pop(c);  // 004C0946 pop ebp
    W32(c.fs_base, c.ecx);  // 004C0947 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004C094E pop ebx
    c.esp = c.esp + 0x54u;  // 004C094F add esp, 0x54
    return Ret(c);  // 004C0952 ret
}

// BroLvl_tunisia_DynArray_Resize_IsAlive_event7_flak1 (004C43E8): calls DynArray_Resize (2 times), the script interface's GScr_IsAlive, Scr_Wait, the script interface's BroLvl_prologue_VarsD_Set, Scr_Wait, the script interface's BroLvl_prologue_VarsD_Set, DynArray_Resize (2 times), the script interface's GScr_IsAlive, Scr_Wait, the script interface's GScr_GetEntArray ("event7_flak1"), the script interface's GScr_IsAlive, Scr_Wait, the script interface's BroLvl_prologue_VarsD_Set, Scr_Wait, the script interface's BroLvl_prologue_VarsD_Set, Scr_Wait, the script interface's BroLvl_prologue_VarsD_Set, DynArray_Resize (2 times), the script interface's GScr_IsAlive, DynArray_Resize, Scr_HashName ("stopthink"), the script interface's Scr_QueueNotify, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread (notify hashes 0x3F800000, 0x37FF641A, 0x3E99999A, 0xFFFFFFFF, 0x3E4CCCCD, 0x3DCCCCCD); in an SEH frame, its script strings released
void BroLvl_tunisia_DynArray_Resize_IsAlive_event7_flak1(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp;  // 004C43E8 lea esp, [esp]
loc_004C43F0:
    c.esi = R32(0x921D6Cu);  // 004C43F0 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x93Cu);  // 004C43F6 mov eax, [esi+0x93C]
    c.esi = c.esi + 0x934u;  // 004C43FC add esi, 0x934
    ua = c.eax;
    c.ebx = 0x1u;  // 004C4404 mov ebx, 0x01
    if (int32_t(ua) == 0) {  // 004C4409 jnbe 0x004C4415
        Push(c, 0x4u);  // 004C440B push 0x04
        Push(c, c.ebx);  // 004C440D push ebx
        c.ecx = c.esi;  // 004C440E mov ecx, esi
        CallAt(c, 0x00015A90, 0x004C4415);  // 004C4410 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004C4415 mov esi, [esi]
    c.ecx = R32(c.esi);  // 004C4417 mov ecx, [esi]
    Push(c, c.ecx);  // 004C4419 push ecx
    CallAt(c, R32(0x922214u), 0x004C4420);  // 004C441A call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004C4420 add esp, 0x04
    if (c.eax == 0) goto loc_004C4468;  // 004C4425 jz 0x004C4468
    c.esi = R32(0x921D6Cu);  // 004C4427 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x93Cu);  // 004C442D mov eax, [esi+0x93C]
    c.esi = c.esi + 0x934u;  // 004C4433 add esi, 0x934
    if (int32_t(c.eax) == 0) {  // 004C443B jnbe 0x004C4447
        Push(c, 0x4u);  // 004C443D push 0x04
        Push(c, c.ebx);  // 004C443F push ebx
        c.ecx = c.esi;  // 004C4440 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004C4447);  // 004C4442 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004C4447 mov esi, [esi]
    c.esi = R32(c.esi);  // 004C4449 mov esi, [esi]
    Push(c, c.esi);  // 004C444B push esi
    CallAt(c, R32(0x922210u), 0x004C4452);  // 004C444C call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004C4452 add esp, 0x04
    if (c.eax == 0) goto loc_004C4468;  // 004C4457 jz 0x004C4468
    Push(c, 0x3F800000u);  // 004C4459 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x004C4463);  // 004C445E call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004C4463 add esp, 0x04
    goto loc_004C43F0;  // 004C4466 jmp 0x004C43F0
loc_004C4468:
    Push(c, 0x2u);  // 004C4468 push 0x02
    Push(c, 0x37FF641Au);  // 004C446A push 0x37FF641A
    Push(c, c.ebp);  // 004C446F push ebp
    CallAt(c, R32(0x92297Cu), 0x004C4476);  // 004C4470 call [0x0092297C]
    Push(c, 0x3E99999Au);  // 004C4476 push 0x3E99999A
    CallAt(c, 0x0011E4F0, 0x004C4480);  // 004C447B call 0x0011E4F0
    Push(c, 0x2u);  // 004C4480 push 0x02
    Push(c, 0x37FF641Au);  // 004C4482 push 0x37FF641A
    Push(c, c.edi);  // 004C4487 push edi
    CallAt(c, R32(0x92297Cu), 0x004C448E);  // 004C4488 call [0x0092297C]
    c.esp = c.esp + 0x1Cu;  // 004C448E add esp, 0x1C
loc_004C4491:
    c.esi = R32(0x921D6Cu);  // 004C4491 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x93Cu);  // 004C4497 mov eax, [esi+0x93C]
    c.esi = c.esi + 0x934u;  // 004C449D add esi, 0x934
    if (c.eax <= c.ebx) {  // 004C44A5 jnbe 0x004C44B2
        Push(c, 0x5u);  // 004C44A7 push 0x05
        Push(c, 0x2u);  // 004C44A9 push 0x02
        c.ecx = c.esi;  // 004C44AB mov ecx, esi
        CallAt(c, 0x00015A90, 0x004C44B2);  // 004C44AD call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004C44B2 mov eax, [esi]
    c.edx = R32(c.eax + 0x4u);  // 004C44B4 mov edx, [eax+0x04]
    c.eax = c.eax + 0x4u;  // 004C44B7 add eax, 0x04
    Push(c, c.edx);  // 004C44BA push edx
    CallAt(c, R32(0x922214u), 0x004C44C1);  // 004C44BB call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004C44C1 add esp, 0x04
    if (c.eax == 0) goto loc_004C450D;  // 004C44C6 jz 0x004C450D
    c.esi = R32(0x921D6Cu);  // 004C44C8 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x93Cu);  // 004C44CE mov eax, [esi+0x93C]
    c.esi = c.esi + 0x934u;  // 004C44D4 add esi, 0x934
    if (c.eax <= c.ebx) {  // 004C44DC jnbe 0x004C44E9
        Push(c, 0x5u);  // 004C44DE push 0x05
        Push(c, 0x2u);  // 004C44E0 push 0x02
        c.ecx = c.esi;  // 004C44E2 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004C44E9);  // 004C44E4 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004C44E9 mov eax, [esi]
    c.eax = c.eax + 0x4u;  // 004C44EB add eax, 0x04
    c.eax = R32(c.eax);  // 004C44EE mov eax, [eax]
    Push(c, c.eax);  // 004C44F0 push eax
    CallAt(c, R32(0x922210u), 0x004C44F7);  // 004C44F1 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004C44F7 add esp, 0x04
    if (c.eax == 0) goto loc_004C450D;  // 004C44FC jz 0x004C450D
    Push(c, 0x3F800000u);  // 004C44FE push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x004C4508);  // 004C4503 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004C4508 add esp, 0x04
    goto loc_004C4491;  // 004C450B jmp 0x004C4491
loc_004C450D:
    c.eax = R32(0x921D6Cu);  // 004C450D mov eax, [0x00921D6C]
    Push(c, 0x7FE6ACu);  // 004C4512 push 0x7FE6AC
    c.ecx = c.esp + 0x18u;  // 004C4517 lea ecx, [esp+0x18]
    W32(c.eax + 0x8FCu, c.ebx);  // 004C451B mov [eax+0x8FC], ebx
    CallAt(c, 0x0011EB50, 0x004C4526);  // 004C4521 call 0x0011EB50
    Push(c, 0x0u);  // 004C4526 push 0x00
    Push(c, 0x0u);  // 004C4528 push 0x00
    Push(c, 0x0u);  // 004C452A push 0x00
    c.ecx = c.esp + 0x20u;  // 004C452C lea ecx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 004C4530 push 0xD786B4C
    Push(c, c.ecx);  // 004C4535 push ecx
    W32(c.esp + 0x40u, 0xAu);  // 004C4536 mov dword ptr [esp+0x40], 0x0A
    CallAt(c, R32(0x9221C4u), 0x004C4544);  // 004C453E call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004C4544 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 004C4547 lea ecx, [esp+0x14]
    c.esi = c.eax;  // 004C454B mov esi, eax
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 004C454D mov dword ptr [esp+0x2C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004C455A);  // 004C4555 call 0x0011D640
    Push(c, c.esi);  // 004C455A push esi
    CallAt(c, R32(0x922214u), 0x004C4561);  // 004C455B call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004C4561 add esp, 0x04
    if (c.eax == 0) goto loc_004C458E;  // 004C4566 jz 0x004C458E
loc_004C4568:
    Push(c, c.esi);  // 004C4568 push esi
    CallAt(c, R32(0x922210u), 0x004C456F);  // 004C4569 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004C456F add esp, 0x04
    if (c.eax == 0) goto loc_004C458E;  // 004C4574 jz 0x004C458E
    Push(c, 0x3F800000u);  // 004C4576 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x004C4580);  // 004C457B call 0x0011E4F0
    Push(c, c.esi);  // 004C4580 push esi
    CallAt(c, R32(0x922214u), 0x004C4587);  // 004C4581 call [0x00922214]
    c.esp = c.esp + 0x8u;  // 004C4587 add esp, 0x08
    if (c.eax != 0) goto loc_004C4568;  // 004C458C jnz 0x004C4568
loc_004C458E:
    c.edx = R32(c.esp + 0x18u);  // 004C458E mov edx, [esp+0x18]
    Push(c, 0x2u);  // 004C4592 push 0x02
    Push(c, 0x37FF641Au);  // 004C4594 push 0x37FF641A
    Push(c, c.edx);  // 004C4599 push edx
    CallAt(c, R32(0x92297Cu), 0x004C45A0);  // 004C459A call [0x0092297C]
    Push(c, 0x3E4CCCCDu);  // 004C45A0 push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x004C45AA);  // 004C45A5 call 0x0011E4F0
    c.eax = R32(c.esp + 0x2Cu);  // 004C45AA mov eax, [esp+0x2C]
    Push(c, 0x2u);  // 004C45AE push 0x02
    Push(c, 0x37FF641Au);  // 004C45B0 push 0x37FF641A
    Push(c, c.eax);  // 004C45B5 push eax
    CallAt(c, R32(0x92297Cu), 0x004C45BC);  // 004C45B6 call [0x0092297C]
    Push(c, 0x3DCCCCCDu);  // 004C45BC push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x004C45C6);  // 004C45C1 call 0x0011E4F0
    c.ecx = R32(c.esp + 0x40u);  // 004C45C6 mov ecx, [esp+0x40]
    Push(c, 0x2u);  // 004C45CA push 0x02
    Push(c, 0x37FF641Au);  // 004C45CC push 0x37FF641A
    Push(c, c.ecx);  // 004C45D1 push ecx
    CallAt(c, R32(0x92297Cu), 0x004C45D8);  // 004C45D2 call [0x0092297C]
    c.eax = R32(0x921D6Cu);  // 004C45D8 mov eax, [0x00921D6C]
    c.ecx = R32(c.eax + 0x914u);  // 004C45DD mov ecx, [eax+0x914]
    c.esp = c.esp + 0x2Cu;  // 004C45E3 add esp, 0x2C
    if (int32_t(c.ecx) <= 0) goto loc_004C471D;  // 004C45E8 jle 0x004C471D
    c.ebp = 0u;  // 004C45EE xor ebp, ebp
    c.edi = c.ebx;  // 004C45F0 mov edi, ebx
loc_004C45F2:
    c.esi = c.eax + 0x90Cu;  // 004C45F2 lea esi, [eax+0x90C]
    c.eax = R32(c.esi + 0x8u);  // 004C45F8 mov eax, [esi+0x08]
    c.ebx = c.edi - 0x1u;  // 004C45FB lea ebx, [edi-0x01]
    if (c.ebx >= c.eax) {  // 004C4600 jb 0x004C460E
        c.edx = c.edi + 0x3u;  // 004C4602 lea edx, [edi+0x03]
        Push(c, c.edx);  // 004C4605 push edx
        Push(c, c.edi);  // 004C4606 push edi
        c.ecx = c.esi;  // 004C4607 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004C460E);  // 004C4609 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004C460E mov eax, [esi]
    c.eax = c.eax + c.ebp;  // 004C4610 add eax, ebp
    c.eax = R32(c.eax);  // 004C4612 mov eax, [eax]
    Push(c, c.eax);  // 004C4614 push eax
    CallAt(c, R32(0x922214u), 0x004C461B);  // 004C4615 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004C461B add esp, 0x04
    if (c.eax == 0) goto loc_004C4703;  // 004C4620 jz 0x004C4703
    c.esi = R32(0x921D6Cu);  // 004C4626 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004C462C mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004C4632 add esi, 0x90C
    if (c.ebx >= c.eax) {  // 004C463A jb 0x004C4648
        c.ecx = c.edi + 0x3u;  // 004C463C lea ecx, [edi+0x03]
        Push(c, c.ecx);  // 004C463F push ecx
        Push(c, c.edi);  // 004C4640 push edi
        c.ecx = c.esi;  // 004C4641 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004C4648);  // 004C4643 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004C4648 mov eax, [esi]
    c.eax = c.eax + c.ebp;  // 004C464A add eax, ebp
    c.eax = R32(c.eax);  // 004C464C mov eax, [eax]
    Push(c, c.eax);  // 004C464E push eax
    CallAt(c, R32(0x922210u), 0x004C4655);  // 004C464F call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004C4655 add esp, 0x04
    if (c.eax == 0) goto loc_004C4703;  // 004C465A jz 0x004C4703
    c.esi = R32(0x921D6Cu);  // 004C4660 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004C4666 mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004C466C add esi, 0x90C
    if (c.ebx >= c.eax) {  // 004C4674 jb 0x004C4682
        c.edx = c.edi + 0x3u;  // 004C4676 lea edx, [edi+0x03]
        Push(c, c.edx);  // 004C4679 push edx
        Push(c, c.edi);  // 004C467A push edi
        c.ecx = c.esi;  // 004C467B mov ecx, esi
        CallAt(c, 0x00015A90, 0x004C4682);  // 004C467D call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004C4682 mov esi, [esi]
    c.eax = c.esp + 0x20u;  // 004C4684 lea eax, [esp+0x20]
    Push(c, 0x7FDFA0u);  // 004C4688 push 0x7FDFA0
    Push(c, c.eax);  // 004C468D push eax
    c.esi = c.esi + c.ebp;  // 004C468E add esi, ebp
    CallAt(c, 0x0011D890, 0x004C4695);  // 004C4690 call 0x0011D890
    c.ecx = R32(c.eax);  // 004C4695 mov ecx, [eax]
    c.edx = R32(c.esi);  // 004C4697 mov edx, [esi]
    Push(c, c.ecx);  // 004C4699 push ecx
    Push(c, c.edx);  // 004C469A push edx
    CallAt(c, R32(0x9221A4u), 0x004C46A1);  // 004C469B call [0x009221A4]
    c.esi = R32(0x921D6Cu);  // 004C46A1 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004C46A7 mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004C46AD add esi, 0x90C
    c.esp = c.esp + 0x10u;  // 004C46B3 add esp, 0x10
    if (c.ebx >= c.eax) {  // 004C46B8 jb 0x004C46C6
        c.eax = c.edi + 0x3u;  // 004C46BA lea eax, [edi+0x03]
        Push(c, c.eax);  // 004C46BD push eax
        Push(c, c.edi);  // 004C46BE push edi
        c.ecx = c.esi;  // 004C46BF mov ecx, esi
        CallAt(c, 0x00015A90, 0x004C46C6);  // 004C46C1 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004C46C6 mov eax, [esi]
    c.esi = R32(c.eax + c.ebp * 1);  // 004C46C8 mov esi, [eax+ebp*1]
    c.eax = c.eax + c.ebp;  // 004C46CB add eax, ebp
    Push(c, 0xCu);  // 004C46CD push 0x0C
    CallAt(c, R32(0x922928u), 0x004C46D5);  // 004C46CF call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004C46D5 add esp, 0x04
    if (c.eax != 0) {  // 004C46DA jz 0x004C46EE
        W32(c.eax, 0x7F5BA0u);  // 004C46DC mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4B77A0u);  // 004C46E2 mov dword ptr [eax+0x04], 0x4B77A0
        W32(c.eax + 0x8u, c.esi);  // 004C46E9 mov [eax+0x08], esi
        goto loc_004C46F0;  // 004C46EC jmp 0x004C46F0
    }
    c.eax = 0u;  // 004C46EE xor eax, eax
loc_004C46F0:
    Push(c, 0x0u);  // 004C46F0 push 0x00
    Push(c, c.eax);  // 004C46F2 push eax
    Push(c, c.esi);  // 004C46F3 push esi
    Push(c, 0x0u);  // 004C46F4 push 0x00
    Push(c, 0x0u);  // 004C46F6 push 0x00
    Push(c, 0x0u);  // 004C46F8 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004C4700);  // 004C46FA call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004C4700 add esp, 0x18
loc_004C4703:
    c.eax = R32(0x921D6Cu);  // 004C4703 mov eax, [0x00921D6C]
    c.edx = R32(c.eax + 0x914u);  // 004C4708 mov edx, [eax+0x914]
    c.edi = c.edi + 1u;  // 004C470E inc edi
    c.ecx = c.edi - 0x1u;  // 004C470F lea ecx, [edi-0x01]
    c.ebp = c.ebp + 0x4u;  // 004C4712 add ebp, 0x04
    if (int32_t(c.ecx) < int32_t(c.edx)) goto loc_004C45F2;  // 004C4717 jl 0x004C45F2
loc_004C471D:
    c.ecx = R32(c.esp + 0x24u);  // 004C471D mov ecx, [esp+0x24]
    c.edi = Pop(c);  // 004C4721 pop edi
    c.esi = Pop(c);  // 004C4722 pop esi
    c.ebp = Pop(c);  // 004C4723 pop ebp
    c.ebx = Pop(c);  // 004C4724 pop ebx
    W32(c.fs_base, c.ecx);  // 004C4725 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x20u;  // 004C472C add esp, 0x20
    return Ret(c);  // 004C472F ret
}

// BroLvl_tunisia_CrossroadsDefenders (004C7DF0): calls the script interface's GScr_GetEntArray ("crossroads_rifle_1"), the script interface's GScr_GetEntArray ("crossroads_rifle_2"), the script interface's GScr_GetEntArray ("crossroads_rifle_roof"), the script interface's GScr_GetEntArray ("crossroads_breda"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("koppel_1"), the script interface's GScr_GetEntArray ("koppel_2"), the script interface's GScr_ForceSpawn, the script interface's ScrActor_SetInt_1328, the script interface's ScrEnt_SetTargetname ("koppel_1_guy"), the script interface's GScr_ForceSpawn, the script interface's ScrActor_SetInt_1328, the script interface's ScrEnt_SetTargetname ("koppel_2_guy"), Scr_Wait, Scr_HashName ("stop_spawning"), the script interface's Scr_QueueNotify, Scr_HashName ("stop_spawning"), the script interface's Scr_QueueNotify, Scr_HashName ("stop_spawning"), the script interface's Scr_QueueNotify, Scr_HashName ("stop_spawning"), the script interface's Scr_QueueNotify (notify hashes 0xFFFFFFFF, 0x3F000000); threads of BroLvl_tunisia_StopSpawning; in an SEH frame, its script strings released
void BroLvl_tunisia_CrossroadsDefenders(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 004C7DF0 push 0xFFFFFFFF
    Push(c, 0x344899u);  // 004C7DF2 push 0x344899
    c.eax = R32(c.fs_base);  // 004C7DF7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004C7DFD push eax
    W32(c.fs_base, c.esp);  // 004C7DFE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 004C7E05 sub esp, 0x18
    Push(c, c.ebx);  // 004C7E08 push ebx
    Push(c, c.ebp);  // 004C7E09 push ebp
    Push(c, c.esi);  // 004C7E0A push esi
    Push(c, c.edi);  // 004C7E0B push edi
    Push(c, 0x7FE8E4u);  // 004C7E0C push 0x7FE8E4
    c.ecx = c.esp + 0x14u;  // 004C7E11 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004C7E1A);  // 004C7E15 call 0x0011EB50
    Push(c, 0x0u);  // 004C7E1A push 0x00
    Push(c, 0x0u);  // 004C7E1C push 0x00
    Push(c, 0x0u);  // 004C7E1E push 0x00
    c.eax = c.esp + 0x1Cu;  // 004C7E20 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 004C7E24 push 0xD786B4C
    Push(c, c.eax);  // 004C7E29 push eax
    W32(c.esp + 0x44u, 0x0u);  // 004C7E2A mov dword ptr [esp+0x44], 0x00
    CallAt(c, R32(0x9221C4u), 0x004C7E38);  // 004C7E32 call [0x009221C4]
    c.esi = c.eax;  // 004C7E38 mov esi, eax
    c.edi = c.edi | 0xFFFFFFFFu;  // 004C7E3A or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 004C7E3D add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 004C7E40 lea ecx, [esp+0x10]
    W32(c.esp + 0x18u, c.esi);  // 004C7E44 mov [esp+0x18], esi
    W32(c.esp + 0x30u, c.edi);  // 004C7E48 mov [esp+0x30], edi
    CallAt(c, 0x0011D640, 0x004C7E51);  // 004C7E4C call 0x0011D640
    Push(c, 0x7FE8D0u);  // 004C7E51 push 0x7FE8D0
    c.ecx = c.esp + 0x14u;  // 004C7E56 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004C7E5F);  // 004C7E5A call 0x0011EB50
    Push(c, 0x0u);  // 004C7E5F push 0x00
    Push(c, 0x0u);  // 004C7E61 push 0x00
    Push(c, 0x0u);  // 004C7E63 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 004C7E65 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 004C7E69 push 0xD786B4C
    Push(c, c.ecx);  // 004C7E6E push ecx
    W32(c.esp + 0x44u, 0x1u);  // 004C7E6F mov dword ptr [esp+0x44], 0x01
    CallAt(c, R32(0x9221C4u), 0x004C7E7D);  // 004C7E77 call [0x009221C4]
    c.ebx = c.eax;  // 004C7E7D mov ebx, eax
    c.esp = c.esp + 0x14u;  // 004C7E7F add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 004C7E82 lea ecx, [esp+0x10]
    W32(c.esp + 0x1Cu, c.ebx);  // 004C7E86 mov [esp+0x1C], ebx
    W32(c.esp + 0x30u, c.edi);  // 004C7E8A mov [esp+0x30], edi
    CallAt(c, 0x0011D640, 0x004C7E93);  // 004C7E8E call 0x0011D640
    Push(c, 0x7FE8B8u);  // 004C7E93 push 0x7FE8B8
    c.ecx = c.esp + 0x18u;  // 004C7E98 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004C7EA1);  // 004C7E9C call 0x0011EB50
    Push(c, 0x0u);  // 004C7EA1 push 0x00
    Push(c, 0x0u);  // 004C7EA3 push 0x00
    Push(c, 0x0u);  // 004C7EA5 push 0x00
    c.edx = c.esp + 0x20u;  // 004C7EA7 lea edx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 004C7EAB push 0xD786B4C
    Push(c, c.edx);  // 004C7EB0 push edx
    W32(c.esp + 0x44u, 0x2u);  // 004C7EB1 mov dword ptr [esp+0x44], 0x02
    CallAt(c, R32(0x9221C4u), 0x004C7EBF);  // 004C7EB9 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004C7EBF add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 004C7EC2 lea ecx, [esp+0x14]
    W32(c.esp + 0x10u, c.eax);  // 004C7EC6 mov [esp+0x10], eax
    W32(c.esp + 0x30u, c.edi);  // 004C7ECA mov [esp+0x30], edi
    CallAt(c, 0x0011D640, 0x004C7ED3);  // 004C7ECE call 0x0011D640
    Push(c, 0x7FE8A4u);  // 004C7ED3 push 0x7FE8A4
    c.ecx = c.esp + 0x18u;  // 004C7ED8 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004C7EE1);  // 004C7EDC call 0x0011EB50
    Push(c, 0x0u);  // 004C7EE1 push 0x00
    Push(c, 0x0u);  // 004C7EE3 push 0x00
    Push(c, 0x0u);  // 004C7EE5 push 0x00
    c.eax = c.esp + 0x20u;  // 004C7EE7 lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 004C7EEB push 0xD786B4C
    Push(c, c.eax);  // 004C7EF0 push eax
    W32(c.esp + 0x44u, 0x3u);  // 004C7EF1 mov dword ptr [esp+0x44], 0x03
    CallAt(c, R32(0x9221C4u), 0x004C7EFF);  // 004C7EF9 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004C7EFF add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 004C7F02 lea ecx, [esp+0x14]
    c.ebp = c.eax;  // 004C7F06 mov ebp, eax
    W32(c.esp + 0x30u, c.edi);  // 004C7F08 mov [esp+0x30], edi
    CallAt(c, 0x0011D640, 0x004C7F11);  // 004C7F0C call 0x0011D640
    LoadSS(c, 0, R32(0x83EC9Cu));  // 004C7F11 movss xmm0, dword ptr [0x0083EC9C]
    Push(c, 0x10u);  // 004C7F19 push 0x10
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 004C7F1B movss [esp+0x18], xmm0
    CallAt(c, R32(0x922928u), 0x004C7F27);  // 004C7F21 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004C7F27 add esp, 0x04
    if (c.eax != 0) {  // 004C7F2C jz 0x004C7F47
        c.ecx = R32(c.esp + 0x14u);  // 004C7F2E mov ecx, [esp+0x14]
        W32(c.eax, 0x7F4A70u);  // 004C7F32 mov dword ptr [eax], 0x7F4A70
        W32(c.eax + 0x4u, 0x4C0190u);  // 004C7F38 mov dword ptr [eax+0x04], 0x4C0190
        W32(c.eax + 0x8u, c.esi);  // 004C7F3F mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 004C7F42 mov [eax+0x0C], ecx
        goto loc_004C7F49;  // 004C7F45 jmp 0x004C7F49
    }
    c.eax = 0u;  // 004C7F47 xor eax, eax
loc_004C7F49:
    Push(c, 0x0u);  // 004C7F49 push 0x00
    Push(c, c.eax);  // 004C7F4B push eax
    Push(c, c.esi);  // 004C7F4C push esi
    Push(c, 0x0u);  // 004C7F4D push 0x00
    Push(c, 0x0u);  // 004C7F4F push 0x00
    Push(c, 0x0u);  // 004C7F51 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004C7F59);  // 004C7F53 call [0x0092216C]
    LoadSS(c, 0, R32(0x83ECE8u));  // 004C7F59 movss xmm0, dword ptr [0x0083ECE8]
    Push(c, 0x10u);  // 004C7F61 push 0x10
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 004C7F63 movss [esp+0x30], xmm0
    CallAt(c, R32(0x922928u), 0x004C7F6F);  // 004C7F69 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 004C7F6F add esp, 0x1C
    ua = c.eax;
    c.esi = 0x4C0190u;  // 004C7F74 mov esi, 0x4C0190
    if (ua != 0) {  // 004C7F79 jz 0x004C7F90
        c.edx = R32(c.esp + 0x14u);  // 004C7F7B mov edx, [esp+0x14]
        W32(c.eax, 0x7F4A70u);  // 004C7F7F mov dword ptr [eax], 0x7F4A70
        W32(c.eax + 0x4u, c.esi);  // 004C7F85 mov [eax+0x04], esi
        W32(c.eax + 0x8u, c.ebx);  // 004C7F88 mov [eax+0x08], ebx
        W32(c.eax + 0xCu, c.edx);  // 004C7F8B mov [eax+0x0C], edx
        goto loc_004C7F92;  // 004C7F8E jmp 0x004C7F92
    }
    c.eax = 0u;  // 004C7F90 xor eax, eax
loc_004C7F92:
    Push(c, 0x0u);  // 004C7F92 push 0x00
    Push(c, c.eax);  // 004C7F94 push eax
    Push(c, c.ebx);  // 004C7F95 push ebx
    Push(c, 0x0u);  // 004C7F96 push 0x00
    Push(c, 0x0u);  // 004C7F98 push 0x00
    Push(c, 0x0u);  // 004C7F9A push 0x00
    CallAt(c, R32(0x92216Cu), 0x004C7FA2);  // 004C7F9C call [0x0092216C]
    LoadSS(c, 0, R32(0x83EB98u));  // 004C7FA2 movss xmm0, dword ptr [0x0083EB98]
    Push(c, 0x10u);  // 004C7FAA push 0x10
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 004C7FAC movss [esp+0x30], xmm0
    CallAt(c, R32(0x922928u), 0x004C7FB8);  // 004C7FB2 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 004C7FB8 add esp, 0x1C
    if (c.eax != 0) {  // 004C7FBD jz 0x004C7FD8
        c.ecx = R32(c.esp + 0x10u);  // 004C7FBF mov ecx, [esp+0x10]
        c.edx = R32(c.esp + 0x14u);  // 004C7FC3 mov edx, [esp+0x14]
        W32(c.eax, 0x7F4A70u);  // 004C7FC7 mov dword ptr [eax], 0x7F4A70
        W32(c.eax + 0x4u, c.esi);  // 004C7FCD mov [eax+0x04], esi
        W32(c.eax + 0x8u, c.ecx);  // 004C7FD0 mov [eax+0x08], ecx
        W32(c.eax + 0xCu, c.edx);  // 004C7FD3 mov [eax+0x0C], edx
        goto loc_004C7FDA;  // 004C7FD6 jmp 0x004C7FDA
    }
    c.eax = 0u;  // 004C7FD8 xor eax, eax
loc_004C7FDA:
    Push(c, 0x0u);  // 004C7FDA push 0x00
    Push(c, c.eax);  // 004C7FDC push eax
    c.eax = R32(c.esp + 0x18u);  // 004C7FDD mov eax, [esp+0x18]
    Push(c, c.eax);  // 004C7FE1 push eax
    Push(c, 0x0u);  // 004C7FE2 push 0x00
    Push(c, 0x0u);  // 004C7FE4 push 0x00
    Push(c, 0x0u);  // 004C7FE6 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004C7FEE);  // 004C7FE8 call [0x0092216C]
    LoadSS(c, 0, R32(0x83EF10u));  // 004C7FEE movss xmm0, dword ptr [0x0083EF10]
    Push(c, 0x10u);  // 004C7FF6 push 0x10
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 004C7FF8 movss [esp+0x30], xmm0
    CallAt(c, R32(0x922928u), 0x004C8004);  // 004C7FFE call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 004C8004 add esp, 0x1C
    if (c.eax != 0) {  // 004C8009 jz 0x004C8020
        c.ecx = R32(c.esp + 0x14u);  // 004C800B mov ecx, [esp+0x14]
        W32(c.eax, 0x7F4A70u);  // 004C800F mov dword ptr [eax], 0x7F4A70
        W32(c.eax + 0x4u, c.esi);  // 004C8015 mov [eax+0x04], esi
        W32(c.eax + 0x8u, c.ebp);  // 004C8018 mov [eax+0x08], ebp
        W32(c.eax + 0xCu, c.ecx);  // 004C801B mov [eax+0x0C], ecx
        goto loc_004C8022;  // 004C801E jmp 0x004C8022
    }
    c.eax = 0u;  // 004C8020 xor eax, eax
loc_004C8022:
    Push(c, 0x0u);  // 004C8022 push 0x00
    Push(c, c.eax);  // 004C8024 push eax
    Push(c, c.ebp);  // 004C8025 push ebp
    Push(c, 0x0u);  // 004C8026 push 0x00
    Push(c, 0x0u);  // 004C8028 push 0x00
    Push(c, 0x0u);  // 004C802A push 0x00
    CallAt(c, R32(0x92216Cu), 0x004C8032);  // 004C802C call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004C8032 add esp, 0x18
    Push(c, 0x7FE898u);  // 004C8035 push 0x7FE898
    c.ecx = c.esp + 0x18u;  // 004C803A lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004C8043);  // 004C803E call 0x0011EB50
    Push(c, 0x0u);  // 004C8043 push 0x00
    Push(c, 0x0u);  // 004C8045 push 0x00
    Push(c, 0x0u);  // 004C8047 push 0x00
    c.edx = c.esp + 0x20u;  // 004C8049 lea edx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 004C804D push 0xD786B4C
    Push(c, c.edx);  // 004C8052 push edx
    W32(c.esp + 0x44u, 0x4u);  // 004C8053 mov dword ptr [esp+0x44], 0x04
    CallAt(c, R32(0x9221C4u), 0x004C8061);  // 004C805B call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004C8061 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 004C8064 lea ecx, [esp+0x14]
    c.esi = c.eax;  // 004C8068 mov esi, eax
    W32(c.esp + 0x30u, c.edi);  // 004C806A mov [esp+0x30], edi
    CallAt(c, 0x0011D640, 0x004C8073);  // 004C806E call 0x0011D640
    Push(c, 0x7FE88Cu);  // 004C8073 push 0x7FE88C
    c.ecx = c.esp + 0x18u;  // 004C8078 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004C8081);  // 004C807C call 0x0011EB50
    Push(c, 0x0u);  // 004C8081 push 0x00
    Push(c, 0x0u);  // 004C8083 push 0x00
    Push(c, 0x0u);  // 004C8085 push 0x00
    c.eax = c.esp + 0x20u;  // 004C8087 lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 004C808B push 0xD786B4C
    Push(c, c.eax);  // 004C8090 push eax
    W32(c.esp + 0x44u, 0x5u);  // 004C8091 mov dword ptr [esp+0x44], 0x05
    CallAt(c, R32(0x9221C4u), 0x004C809F);  // 004C8099 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004C809F add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 004C80A2 lea ecx, [esp+0x14]
    c.ebx = c.eax;  // 004C80A6 mov ebx, eax
    W32(c.esp + 0x30u, c.edi);  // 004C80A8 mov [esp+0x30], edi
    CallAt(c, 0x0011D640, 0x004C80B1);  // 004C80AC call 0x0011D640
    Push(c, 0x0u);  // 004C80B1 push 0x00
    Push(c, c.esi);  // 004C80B3 push esi
    CallAt(c, R32(0x922520u), 0x004C80BA);  // 004C80B4 call [0x00922520]
    c.esi = c.eax;  // 004C80BA mov esi, eax
    Push(c, 0x29Au);  // 004C80BC push 0x29A
    Push(c, c.esi);  // 004C80C1 push esi
    CallAt(c, R32(0x922D6Cu), 0x004C80C8);  // 004C80C2 call [0x00922D6C]
    c.esp = c.esp + 0x10u;  // 004C80C8 add esp, 0x10
    Push(c, 0x7FE03Cu);  // 004C80CB push 0x7FE03C
    c.ecx = c.esp + 0x18u;  // 004C80D0 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004C80D9);  // 004C80D4 call 0x0011EB50
    Push(c, c.ecx);  // 004C80D9 push ecx
    c.edx = c.esp + 0x18u;  // 004C80DA lea edx, [esp+0x18]
    c.ecx = c.esp;  // 004C80DE mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 004C80E0 mov [esp+0x24], esp
    Push(c, c.edx);  // 004C80E4 push edx
    W32(c.esp + 0x38u, 0x6u);  // 004C80E5 mov dword ptr [esp+0x38], 0x06
    CallAt(c, 0x0011D5E0, 0x004C80F2);  // 004C80ED call 0x0011D5E0
    Push(c, c.esi);  // 004C80F2 push esi
    CallAt(c, R32(0x922B54u), 0x004C80F9);  // 004C80F3 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 004C80F9 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 004C80FC lea ecx, [esp+0x14]
    W32(c.esp + 0x30u, c.edi);  // 004C8100 mov [esp+0x30], edi
    CallAt(c, 0x0011D640, 0x004C8109);  // 004C8104 call 0x0011D640
    Push(c, 0x0u);  // 004C8109 push 0x00
    Push(c, c.ebx);  // 004C810B push ebx
    CallAt(c, R32(0x922520u), 0x004C8112);  // 004C810C call [0x00922520]
    c.esi = c.eax;  // 004C8112 mov esi, eax
    Push(c, 0x29Au);  // 004C8114 push 0x29A
    Push(c, c.esi);  // 004C8119 push esi
    CallAt(c, R32(0x922D6Cu), 0x004C8120);  // 004C811A call [0x00922D6C]
    c.esp = c.esp + 0x10u;  // 004C8120 add esp, 0x10
    Push(c, 0x7FE02Cu);  // 004C8123 push 0x7FE02C
    c.ecx = c.esp + 0x18u;  // 004C8128 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004C8131);  // 004C812C call 0x0011EB50
    W32(c.esp + 0x30u, 0x7u);  // 004C8131 mov dword ptr [esp+0x30], 0x07
    Push(c, c.ecx);  // 004C8139 push ecx
    c.eax = c.esp + 0x18u;  // 004C813A lea eax, [esp+0x18]
    c.ecx = c.esp;  // 004C813E mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 004C8140 mov [esp+0x24], esp
    Push(c, c.eax);  // 004C8144 push eax
    CallAt(c, 0x0011D5E0, 0x004C814A);  // 004C8145 call 0x0011D5E0
    Push(c, c.esi);  // 004C814A push esi
    CallAt(c, R32(0x922B54u), 0x004C8151);  // 004C814B call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 004C8151 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 004C8154 lea ecx, [esp+0x14]
    W32(c.esp + 0x30u, c.edi);  // 004C8158 mov [esp+0x30], edi
    CallAt(c, 0x0011D640, 0x004C8161);  // 004C815C call 0x0011D640
    c.ecx = R32(0x921D6Cu);  // 004C8161 mov ecx, [0x00921D6C]
    c.esi = 0x1u;  // 004C8167 mov esi, 0x01
    W32(c.ecx + 0x8D8u, c.esi);  // 004C816C mov [ecx+0x8D8], esi
    c.edx = R32(0x921D6Cu);  // 004C8172 mov edx, [0x00921D6C]
    if (R32(c.edx + 0x8D8u) != c.esi) goto loc_004C819C;  // 004C817E jnz 0x004C819C
loc_004C8180:
    Push(c, 0x3F000000u);  // 004C8180 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x004C818A);  // 004C8185 call 0x0011E4F0
    c.eax = R32(0x921D6Cu);  // 004C818A mov eax, [0x00921D6C]
    c.ecx = R32(c.eax + 0x8D8u);  // 004C818F mov ecx, [eax+0x8D8]
    c.esp = c.esp + 0x4u;  // 004C8195 add esp, 0x04
    if (c.ecx == c.esi) goto loc_004C8180;  // 004C819A jz 0x004C8180
loc_004C819C:
    c.ecx = c.esp + 0x20u;  // 004C819C lea ecx, [esp+0x20]
    Push(c, 0x7FDFF0u);  // 004C81A0 push 0x7FDFF0
    Push(c, c.ecx);  // 004C81A5 push ecx
    CallAt(c, 0x0011D890, 0x004C81AB);  // 004C81A6 call 0x0011D890
    c.edx = R32(c.eax);  // 004C81AB mov edx, [eax]
    c.eax = R32(c.esp + 0x20u);  // 004C81AD mov eax, [esp+0x20]
    Push(c, c.edx);  // 004C81B1 push edx
    Push(c, c.eax);  // 004C81B2 push eax
    CallAt(c, R32(0x9221A4u), 0x004C81B9);  // 004C81B3 call [0x009221A4]
    c.ecx = c.esp + 0x30u;  // 004C81B9 lea ecx, [esp+0x30]
    Push(c, 0x7FDFF0u);  // 004C81BD push 0x7FDFF0
    Push(c, c.ecx);  // 004C81C2 push ecx
    CallAt(c, 0x0011D890, 0x004C81C8);  // 004C81C3 call 0x0011D890
    c.edx = R32(c.eax);  // 004C81C8 mov edx, [eax]
    c.eax = R32(c.esp + 0x34u);  // 004C81CA mov eax, [esp+0x34]
    Push(c, c.edx);  // 004C81CE push edx
    Push(c, c.eax);  // 004C81CF push eax
    CallAt(c, R32(0x9221A4u), 0x004C81D6);  // 004C81D0 call [0x009221A4]
    c.ecx = c.esp + 0x40u;  // 004C81D6 lea ecx, [esp+0x40]
    Push(c, 0x7FDFF0u);  // 004C81DA push 0x7FDFF0
    Push(c, c.ecx);  // 004C81DF push ecx
    CallAt(c, 0x0011D890, 0x004C81E5);  // 004C81E0 call 0x0011D890
    c.edx = R32(c.eax);  // 004C81E5 mov edx, [eax]
    c.eax = R32(c.esp + 0x38u);  // 004C81E7 mov eax, [esp+0x38]
    Push(c, c.edx);  // 004C81EB push edx
    Push(c, c.eax);  // 004C81EC push eax
    CallAt(c, R32(0x9221A4u), 0x004C81F3);  // 004C81ED call [0x009221A4]
    c.ecx = c.esp + 0x54u;  // 004C81F3 lea ecx, [esp+0x54]
    Push(c, 0x7FDFF0u);  // 004C81F7 push 0x7FDFF0
    Push(c, c.ecx);  // 004C81FC push ecx
    CallAt(c, 0x0011D890, 0x004C8202);  // 004C81FD call 0x0011D890
    c.edx = R32(c.eax);  // 004C8202 mov edx, [eax]
    Push(c, c.edx);  // 004C8204 push edx
    Push(c, c.ebp);  // 004C8205 push ebp
    CallAt(c, R32(0x9221A4u), 0x004C820C);  // 004C8206 call [0x009221A4]
    c.ecx = R32(c.esp + 0x68u);  // 004C820C mov ecx, [esp+0x68]
    c.esp = c.esp + 0x40u;  // 004C8210 add esp, 0x40
    c.edi = Pop(c);  // 004C8213 pop edi
    c.esi = Pop(c);  // 004C8214 pop esi
    c.ebp = Pop(c);  // 004C8215 pop ebp
    W32(c.fs_base, c.ecx);  // 004C8216 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004C821D pop ebx
    c.esp = c.esp + 0x24u;  // 004C821E add esp, 0x24
    return Ret(c);  // 004C8221 ret
}

// BroLvl_tunisia_Event7Flak2 (004C8E70): calls the script interface's GScr_GetVehicleNode ("targetname", "dkramer_198"), the script interface's GScr_GetVehicleNode ("targetname", "dkramer_204"), the script interface's GScr_GetVehicleNode ("targetname", "dkramer_206"), PtrVector_Assign_PROLOGUE_45C270, BroLvl_tunisia_SpawnArray, Scr_Wait, the script interface's GScr_GetEntArray ("event7_flak2"), the script interface's GScr_IsAlive, Scr_Wait (2 times), the script interface's BroLvl_prologue_VarsD_Set, Scr_Wait, the script interface's BroLvl_prologue_VarsD_Set, Scr_Wait, the script interface's BroLvl_prologue_VarsD_Set, DynArray_Resize (2 times), the script interface's GScr_IsAlive, DynArray_Resize, Scr_HashName ("stopthink"), the script interface's Scr_QueueNotify, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's Scr_QueueNotify (notify hashes 0xFFFFFFFF, 0x3F800000, 0x3E99999A, 0x37FF641A, 0x3E4CCCCD, 0x674450F8); sets to 1 the byte +0x38 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_tunisia_Event7Flak2(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 004C8E70 push 0xFFFFFFFF
    Push(c, 0x3449A1u);  // 004C8E72 push 0x3449A1
    c.eax = R32(c.fs_base);  // 004C8E77 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004C8E7D push eax
    W32(c.fs_base, c.esp);  // 004C8E7E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 004C8E85 sub esp, 0x10
    Push(c, c.ebx);  // 004C8E88 push ebx
    Push(c, c.ebp);  // 004C8E89 push ebp
    Push(c, c.esi);  // 004C8E8A push esi
    Push(c, c.edi);  // 004C8E8B push edi
    Push(c, 0x82DDA8u);  // 004C8E8C push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 004C8E91 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004C8E9A);  // 004C8E95 call 0x0011EB50
    c.ebp = 0u;  // 004C8E9A xor ebp, ebp
    Push(c, 0x7FE95Cu);  // 004C8E9C push 0x7FE95C
    c.ecx = c.esp + 0x14u;  // 004C8EA1 lea ecx, [esp+0x14]
    W32(c.esp + 0x2Cu, c.ebp);  // 004C8EA5 mov [esp+0x2C], ebp
    CallAt(c, 0x0011EB50, 0x004C8EAE);  // 004C8EA9 call 0x0011EB50
    Push(c, c.ebp);  // 004C8EAE push ebp
    Push(c, c.ebp);  // 004C8EAF push ebp
    c.eax = c.esp + 0x1Cu;  // 004C8EB0 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 004C8EB4 push eax
    c.ecx = c.esp + 0x1Cu;  // 004C8EB5 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004C8EB9 push ecx
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 004C8EBA mov byte ptr [esp+0x38], 0x01
    CallAt(c, R32(0x9221D0u), 0x004C8EC5);  // 004C8EBF call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 004C8EC5 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 004C8EC8 lea ecx, [esp+0x10]
    c.ebx = c.eax;  // 004C8ECC mov ebx, eax
    W8(c.esp + 0x28u, uint8_t(0x0u));  // 004C8ECE mov byte ptr [esp+0x28], 0x00
    CallAt(c, 0x0011D640, 0x004C8ED8);  // 004C8ED3 call 0x0011D640
    c.edi = c.edi | 0xFFFFFFFFu;  // 004C8ED8 or edi, 0xFFFFFFFF
    c.ecx = c.esp + 0x14u;  // 004C8EDB lea ecx, [esp+0x14]
    W32(c.esp + 0x28u, c.edi);  // 004C8EDF mov [esp+0x28], edi
    CallAt(c, 0x0011D640, 0x004C8EE8);  // 004C8EE3 call 0x0011D640
    Push(c, 0x82DDA8u);  // 004C8EE8 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 004C8EED lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004C8EF6);  // 004C8EF1 call 0x0011EB50
    Push(c, 0x7FE950u);  // 004C8EF6 push 0x7FE950
    c.ecx = c.esp + 0x18u;  // 004C8EFB lea ecx, [esp+0x18]
    W32(c.esp + 0x2Cu, 0x2u);  // 004C8EFF mov dword ptr [esp+0x2C], 0x02
    CallAt(c, 0x0011EB50, 0x004C8F0C);  // 004C8F07 call 0x0011EB50
    Push(c, c.ebp);  // 004C8F0C push ebp
    Push(c, c.ebp);  // 004C8F0D push ebp
    c.edx = c.esp + 0x18u;  // 004C8F0E lea edx, [esp+0x18]
    Push(c, c.edx);  // 004C8F12 push edx
    c.eax = c.esp + 0x20u;  // 004C8F13 lea eax, [esp+0x20]
    Push(c, c.eax);  // 004C8F17 push eax
    W8(c.esp + 0x38u, uint8_t(0x3u));  // 004C8F18 mov byte ptr [esp+0x38], 0x03
    CallAt(c, R32(0x9221D0u), 0x004C8F23);  // 004C8F1D call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 004C8F23 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 004C8F26 lea ecx, [esp+0x14]
    W32(c.esp + 0x18u, c.eax);  // 004C8F2A mov [esp+0x18], eax
    W8(c.esp + 0x28u, uint8_t(0x2u));  // 004C8F2E mov byte ptr [esp+0x28], 0x02
    CallAt(c, 0x0011D640, 0x004C8F38);  // 004C8F33 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 004C8F38 lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.edi);  // 004C8F3C mov [esp+0x28], edi
    CallAt(c, 0x0011D640, 0x004C8F45);  // 004C8F40 call 0x0011D640
    Push(c, 0x82DDA8u);  // 004C8F45 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 004C8F4A lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004C8F53);  // 004C8F4E call 0x0011EB50
    Push(c, 0x7FE944u);  // 004C8F53 push 0x7FE944
    c.ecx = c.esp + 0x18u;  // 004C8F58 lea ecx, [esp+0x18]
    W32(c.esp + 0x2Cu, 0x4u);  // 004C8F5C mov dword ptr [esp+0x2C], 0x04
    CallAt(c, 0x0011EB50, 0x004C8F69);  // 004C8F64 call 0x0011EB50
    Push(c, c.ebp);  // 004C8F69 push ebp
    Push(c, c.ebp);  // 004C8F6A push ebp
    c.ecx = c.esp + 0x18u;  // 004C8F6B lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 004C8F6F push ecx
    c.edx = c.esp + 0x20u;  // 004C8F70 lea edx, [esp+0x20]
    Push(c, c.edx);  // 004C8F74 push edx
    W8(c.esp + 0x38u, uint8_t(0x5u));  // 004C8F75 mov byte ptr [esp+0x38], 0x05
    CallAt(c, R32(0x9221D0u), 0x004C8F80);  // 004C8F7A call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 004C8F80 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 004C8F83 lea ecx, [esp+0x14]
    W32(c.esp + 0x1Cu, c.eax);  // 004C8F87 mov [esp+0x1C], eax
    W8(c.esp + 0x28u, uint8_t(0x4u));  // 004C8F8B mov byte ptr [esp+0x28], 0x04
    CallAt(c, 0x0011D640, 0x004C8F95);  // 004C8F90 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 004C8F95 lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.edi);  // 004C8F99 mov [esp+0x28], edi
    CallAt(c, 0x0011D640, 0x004C8FA2);  // 004C8F9D call 0x0011D640
loc_004C8FA2:
    c.eax = R32(0x921D6Cu);  // 004C8FA2 mov eax, [0x00921D6C]
    c.esp = c.esp - 0xCu;  // 004C8FA7 sub esp, 0x0C
    c.ecx = c.esp;  // 004C8FAA mov ecx, esp
    c.eax = c.eax + 0x878u;  // 004C8FAC add eax, 0x878
    W32(c.esp + 0x20u, c.esp);  // 004C8FB1 mov [esp+0x20], esp
    Push(c, c.eax);  // 004C8FB5 push eax
    W32(c.ecx, c.ebp);  // 004C8FB6 mov [ecx], ebp
    W32(c.ecx + 0x4u, c.ebp);  // 004C8FB8 mov [ecx+0x04], ebp
    W32(c.ecx + 0x8u, c.ebp);  // 004C8FBB mov [ecx+0x08], ebp
    CallAt(c, 0x0045C270, 0x004C8FC3);  // 004C8FBE call 0x0045C270
    c.eax = c.esp + 0x1Cu;  // 004C8FC3 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 004C8FC7 push eax
    CallAt(c, 0x004C6750, 0x004C8FCD);  // 004C8FC8 call 0x004C6750
    c.eax = R32(c.eax);  // 004C8FCD mov eax, [eax]
    c.ecx = 0u;  // 004C8FCF xor ecx, ecx
    c.esp = c.esp + 0x10u;  // 004C8FD1 add esp, 0x10
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebp)) ? 1u : 0u);  // 004C8FD6 setnle cl
    c.eax = c.ecx;  // 004C8FD9 mov eax, ecx
    if (c.eax != c.ebp) {  // 004C8FDD jz 0x004C8FEE
        Push(c, 0x3F800000u);  // 004C8FDF push 0x3F800000
        CallAt(c, 0x0011E4F0, 0x004C8FE9);  // 004C8FE4 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 004C8FE9 add esp, 0x04
        goto loc_004C8FA2;  // 004C8FEC jmp 0x004C8FA2
    }
    c.edx = R32(0x921D6Cu);  // 004C8FEE mov edx, [0x00921D6C]
    Push(c, 0x7FE8F8u);  // 004C8FF4 push 0x7FE8F8
    c.ecx = c.esp + 0x18u;  // 004C8FF9 lea ecx, [esp+0x18]
    W32(c.edx + 0x868u, 0x1u);  // 004C8FFD mov dword ptr [edx+0x868], 0x01
    CallAt(c, 0x0011EB50, 0x004C900C);  // 004C9007 call 0x0011EB50
    Push(c, c.ebp);  // 004C900C push ebp
    Push(c, c.ebp);  // 004C900D push ebp
    Push(c, c.ebp);  // 004C900E push ebp
    c.eax = c.esp + 0x20u;  // 004C900F lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 004C9013 push 0xD786B4C
    Push(c, c.eax);  // 004C9018 push eax
    W32(c.esp + 0x3Cu, 0x6u);  // 004C9019 mov dword ptr [esp+0x3C], 0x06
    CallAt(c, R32(0x9221C4u), 0x004C9027);  // 004C9021 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004C9027 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 004C902A lea ecx, [esp+0x14]
    c.esi = c.eax;  // 004C902E mov esi, eax
    W32(c.esp + 0x28u, c.edi);  // 004C9030 mov [esp+0x28], edi
    CallAt(c, 0x0011D640, 0x004C9039);  // 004C9034 call 0x0011D640
    Push(c, c.esi);  // 004C9039 push esi
    CallAt(c, R32(0x922214u), 0x004C9040);  // 004C903A call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004C9040 add esp, 0x04
    if (c.eax == 0) goto loc_004C906D;  // 004C9045 jz 0x004C906D
loc_004C9047:
    Push(c, c.esi);  // 004C9047 push esi
    CallAt(c, R32(0x922210u), 0x004C904E);  // 004C9048 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004C904E add esp, 0x04
    if (c.eax == 0) goto loc_004C906D;  // 004C9053 jz 0x004C906D
    Push(c, 0x3F800000u);  // 004C9055 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x004C905F);  // 004C905A call 0x0011E4F0
    Push(c, c.esi);  // 004C905F push esi
    CallAt(c, R32(0x922214u), 0x004C9066);  // 004C9060 call [0x00922214]
    c.esp = c.esp + 0x8u;  // 004C9066 add esp, 0x08
    if (c.eax != 0) goto loc_004C9047;  // 004C906B jnz 0x004C9047
loc_004C906D:
    Push(c, 0x3E99999Au);  // 004C906D push 0x3E99999A
    CallAt(c, 0x0011E4F0, 0x004C9077);  // 004C9072 call 0x0011E4F0
    Push(c, 0x2u);  // 004C9077 push 0x02
    Push(c, 0x37FF641Au);  // 004C9079 push 0x37FF641A
    Push(c, c.ebx);  // 004C907E push ebx
    CallAt(c, R32(0x92297Cu), 0x004C9085);  // 004C907F call [0x0092297C]
    Push(c, 0x3E4CCCCDu);  // 004C9085 push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x004C908F);  // 004C908A call 0x0011E4F0
    c.ecx = R32(c.esp + 0x2Cu);  // 004C908F mov ecx, [esp+0x2C]
    Push(c, 0x2u);  // 004C9093 push 0x02
    Push(c, 0x37FF641Au);  // 004C9095 push 0x37FF641A
    Push(c, c.ecx);  // 004C909A push ecx
    CallAt(c, R32(0x92297Cu), 0x004C90A1);  // 004C909B call [0x0092297C]
    Push(c, 0x3E99999Au);  // 004C90A1 push 0x3E99999A
    CallAt(c, 0x0011E4F0, 0x004C90AB);  // 004C90A6 call 0x0011E4F0
    c.edx = R32(c.esp + 0x40u);  // 004C90AB mov edx, [esp+0x40]
    Push(c, 0x2u);  // 004C90AF push 0x02
    Push(c, 0x37FF641Au);  // 004C90B1 push 0x37FF641A
    Push(c, c.edx);  // 004C90B6 push edx
    CallAt(c, R32(0x92297Cu), 0x004C90BD);  // 004C90B7 call [0x0092297C]
    c.eax = R32(0x921D6Cu);  // 004C90BD mov eax, [0x00921D6C]
    c.ecx = R32(c.eax + 0x914u);  // 004C90C2 mov ecx, [eax+0x914]
    c.esp = c.esp + 0x30u;  // 004C90C8 add esp, 0x30
    ua = c.ecx; ub = c.ebp;
    W32(c.esp + 0x10u, c.ebp);  // 004C90CD mov [esp+0x10], ebp
    if (int32_t(ua) <= int32_t(ub)) goto loc_004C921D;  // 004C90D1 jle 0x004C921D
    c.edi = 0x1u;  // 004C90D7 mov edi, 0x01
    c.esp = c.esp;  // 004C90DC lea esp, [esp]
loc_004C90E0:
    c.esi = c.eax + 0x90Cu;  // 004C90E0 lea esi, [eax+0x90C]
    c.eax = R32(c.esi + 0x8u);  // 004C90E6 mov eax, [esi+0x08]
    c.ebx = c.edi - 0x1u;  // 004C90E9 lea ebx, [edi-0x01]
    if (c.ebx >= c.eax) {  // 004C90EE jb 0x004C90FC
        c.eax = c.edi + 0x3u;  // 004C90F0 lea eax, [edi+0x03]
        Push(c, c.eax);  // 004C90F3 push eax
        Push(c, c.edi);  // 004C90F4 push edi
        c.ecx = c.esi;  // 004C90F5 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004C90FC);  // 004C90F7 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004C90FC mov eax, [esi]
    c.ecx = R32(c.eax + c.ebp * 1);  // 004C90FE mov ecx, [eax+ebp*1]
    c.eax = c.eax + c.ebp;  // 004C9101 add eax, ebp
    Push(c, c.ecx);  // 004C9103 push ecx
    CallAt(c, R32(0x922214u), 0x004C910A);  // 004C9104 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004C910A add esp, 0x04
    if (c.eax == 0) goto loc_004C91FB;  // 004C910F jz 0x004C91FB
    c.esi = R32(0x921D6Cu);  // 004C9115 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004C911B mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004C9121 add esi, 0x90C
    if (c.ebx >= c.eax) {  // 004C9129 jb 0x004C9137
        c.edx = c.edi + 0x3u;  // 004C912B lea edx, [edi+0x03]
        Push(c, c.edx);  // 004C912E push edx
        Push(c, c.edi);  // 004C912F push edi
        c.ecx = c.esi;  // 004C9130 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004C9137);  // 004C9132 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004C9137 mov eax, [esi]
    c.eax = c.eax + c.ebp;  // 004C9139 add eax, ebp
    c.eax = R32(c.eax);  // 004C913B mov eax, [eax]
    Push(c, c.eax);  // 004C913D push eax
    CallAt(c, R32(0x922210u), 0x004C9144);  // 004C913E call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004C9144 add esp, 0x04
    if (c.eax == 0) goto loc_004C91FB;  // 004C9149 jz 0x004C91FB
    c.esi = R32(0x921D6Cu);  // 004C914F mov esi, [0x00921D6C]
    c.ecx = R32(c.esp + 0x10u);  // 004C9155 mov ecx, [esp+0x10]
    c.eax = R32(c.esi + 0x914u);  // 004C9159 mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004C915F add esi, 0x90C
    c.ecx = c.ecx + 1u;  // 004C9165 inc ecx
    ua = c.ebx; ub = c.eax;
    W32(c.esp + 0x10u, c.ecx);  // 004C9168 mov [esp+0x10], ecx
    if (ua >= ub) {  // 004C916C jb 0x004C917A
        c.eax = c.edi + 0x3u;  // 004C916E lea eax, [edi+0x03]
        Push(c, c.eax);  // 004C9171 push eax
        Push(c, c.edi);  // 004C9172 push edi
        c.ecx = c.esi;  // 004C9173 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004C917A);  // 004C9175 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004C917A mov esi, [esi]
    c.ecx = c.esp + 0x1Cu;  // 004C917C lea ecx, [esp+0x1C]
    Push(c, 0x7FDFA0u);  // 004C9180 push 0x7FDFA0
    Push(c, c.ecx);  // 004C9185 push ecx
    c.esi = c.esi + c.ebp;  // 004C9186 add esi, ebp
    CallAt(c, 0x0011D890, 0x004C918D);  // 004C9188 call 0x0011D890
    c.edx = R32(c.eax);  // 004C918D mov edx, [eax]
    c.eax = R32(c.esi);  // 004C918F mov eax, [esi]
    Push(c, c.edx);  // 004C9191 push edx
    Push(c, c.eax);  // 004C9192 push eax
    CallAt(c, R32(0x9221A4u), 0x004C9199);  // 004C9193 call [0x009221A4]
    c.esi = R32(0x921D6Cu);  // 004C9199 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004C919F mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004C91A5 add esi, 0x90C
    c.esp = c.esp + 0x10u;  // 004C91AB add esp, 0x10
    if (c.ebx >= c.eax) {  // 004C91B0 jb 0x004C91BE
        c.ecx = c.edi + 0x3u;  // 004C91B2 lea ecx, [edi+0x03]
        Push(c, c.ecx);  // 004C91B5 push ecx
        Push(c, c.edi);  // 004C91B6 push edi
        c.ecx = c.esi;  // 004C91B7 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004C91BE);  // 004C91B9 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004C91BE mov eax, [esi]
    c.esi = R32(c.eax + c.ebp * 1);  // 004C91C0 mov esi, [eax+ebp*1]
    c.eax = c.eax + c.ebp;  // 004C91C3 add eax, ebp
    Push(c, 0xCu);  // 004C91C5 push 0x0C
    CallAt(c, R32(0x922928u), 0x004C91CD);  // 004C91C7 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004C91CD add esp, 0x04
    if (c.eax != 0) {  // 004C91D2 jz 0x004C91E6
        W32(c.eax, 0x7F5BA0u);  // 004C91D4 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4B77A0u);  // 004C91DA mov dword ptr [eax+0x04], 0x4B77A0
        W32(c.eax + 0x8u, c.esi);  // 004C91E1 mov [eax+0x08], esi
        goto loc_004C91E8;  // 004C91E4 jmp 0x004C91E8
    }
    c.eax = 0u;  // 004C91E6 xor eax, eax
loc_004C91E8:
    Push(c, 0x0u);  // 004C91E8 push 0x00
    Push(c, c.eax);  // 004C91EA push eax
    Push(c, c.esi);  // 004C91EB push esi
    Push(c, 0x0u);  // 004C91EC push 0x00
    Push(c, 0x0u);  // 004C91EE push 0x00
    Push(c, 0x0u);  // 004C91F0 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004C91F8);  // 004C91F2 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004C91F8 add esp, 0x18
loc_004C91FB:
    c.eax = R32(0x921D6Cu);  // 004C91FB mov eax, [0x00921D6C]
    c.ecx = R32(c.eax + 0x914u);  // 004C9200 mov ecx, [eax+0x914]
    c.edi = c.edi + 1u;  // 004C9206 inc edi
    c.edx = c.edi - 0x1u;  // 004C9207 lea edx, [edi-0x01]
    c.ebp = c.ebp + 0x4u;  // 004C920A add ebp, 0x04
    if (int32_t(c.edx) < int32_t(c.ecx)) goto loc_004C90E0;  // 004C920F jl 0x004C90E0
    c.ecx = R32(c.esp + 0x10u);  // 004C9215 mov ecx, [esp+0x10]
    if (c.ecx != 0) goto loc_004C922F;  // 004C921B jnz 0x004C922F
loc_004C921D:
    c.eax = R32(c.eax + 0x4u);  // 004C921D mov eax, [eax+0x04]
    Push(c, 0x674450F8u);  // 004C9220 push 0x674450F8
    Push(c, c.eax);  // 004C9225 push eax
    CallAt(c, R32(0x9221A4u), 0x004C922C);  // 004C9226 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 004C922C add esp, 0x08
loc_004C922F:
    c.ecx = R32(c.esp + 0x20u);  // 004C922F mov ecx, [esp+0x20]
    c.edi = Pop(c);  // 004C9233 pop edi
    c.esi = Pop(c);  // 004C9234 pop esi
    c.ebp = Pop(c);  // 004C9235 pop ebp
    W32(c.fs_base, c.ecx);  // 004C9236 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004C923D pop ebx
    c.esp = c.esp + 0x1Cu;  // 004C923E add esp, 0x1C
    return Ret(c);  // 004C9241 ret
}

// BroLvl_tunisia_DynArray_Resize_IsAlive_targetname (004CA040): calls DynArray_Resize (2 times), the script interface's GScr_IsAlive, DynArray_Resize, the script interface's ScrEnt_GetOrigin, the script interface's Objective_SetOrigin, Scr_Wait, DynArray_Resize (2 times), the script interface's GScr_IsAlive, DynArray_Resize, the script interface's ScrEnt_GetOrigin, the script interface's Objective_SetOrigin, Scr_Wait, the script interface's GScr_GetVehicleNode ("targetname", "dkramer_73"), the script interface's BroLvl_prologue_VarsD_Set (2 times), the script interface's GScr_IsAlive, Scr_HashName ("stopthink"), the script interface's Scr_QueueNotify, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's Scr_QueueNotify, BroLvl_tunisia_Event2NoBacktrackOff_4C89C0, Scr_WaitFrames, the script interface's Scr_QueueNotify, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread (notify hashes 0xFFFFFFFF, 0x3D4CCCCD, 0xFEFDB41B, 0x37FF641A, 0x4CE6BD5B, 0x6A07CE36); threads of BroLvl_tunisia_Event2Guys; in an SEH frame, its script strings released
void BroLvl_tunisia_DynArray_Resize_IsAlive_targetname(X86Context& c) {
    c.eax = R32(c.fs_base);  // 004CA040 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 004CA046 push 0xFFFFFFFF
    Push(c, 0x344A7Fu);  // 004CA048 push 0x344A7F
    Push(c, c.eax);  // 004CA04D push eax
    W32(c.fs_base, c.esp);  // 004CA04E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 004CA055 sub esp, 0x20
    Push(c, c.ebx);  // 004CA058 push ebx
    Push(c, c.esi);  // 004CA059 push esi
    c.ebx = 0x1u;  // 004CA05A mov ebx, 0x01
loc_004CA060:
    c.esi = R32(0x921D6Cu);  // 004CA060 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x854u);  // 004CA066 mov eax, [esi+0x854]
    c.esi = c.esi + 0x84Cu;  // 004CA06C add esi, 0x84C
    if (int32_t(c.eax) == 0) {  // 004CA074 jnbe 0x004CA080
        Push(c, 0x4u);  // 004CA076 push 0x04
        Push(c, c.ebx);  // 004CA078 push ebx
        c.ecx = c.esi;  // 004CA079 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004CA080);  // 004CA07B call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004CA080 mov esi, [esi]
    c.eax = R32(c.esi);  // 004CA082 mov eax, [esi]
    Push(c, c.eax);  // 004CA084 push eax
    CallAt(c, R32(0x922214u), 0x004CA08B);  // 004CA085 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004CA08B add esp, 0x04
    if (c.eax == 0) goto loc_004CA130;  // 004CA090 jz 0x004CA130
    c.esi = R32(0x921D6Cu);  // 004CA096 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x854u);  // 004CA09C mov eax, [esi+0x854]
    c.esi = c.esi + 0x84Cu;  // 004CA0A2 add esi, 0x84C
    if (int32_t(c.eax) == 0) {  // 004CA0AA jnbe 0x004CA0B6
        Push(c, 0x4u);  // 004CA0AC push 0x04
        Push(c, c.ebx);  // 004CA0AE push ebx
        c.ecx = c.esi;  // 004CA0AF mov ecx, esi
        CallAt(c, 0x00015A90, 0x004CA0B6);  // 004CA0B1 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004CA0B6 mov esi, [esi]
    c.esi = R32(c.esi);  // 004CA0B8 mov esi, [esi]
    Push(c, c.esi);  // 004CA0BA push esi
    CallAt(c, R32(0x922210u), 0x004CA0C1);  // 004CA0BB call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004CA0C1 add esp, 0x04
    if (c.eax == 0) goto loc_004CA130;  // 004CA0C6 jz 0x004CA130
    c.esi = R32(0x921D6Cu);  // 004CA0C8 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x854u);  // 004CA0CE mov eax, [esi+0x854]
    c.esi = c.esi + 0x84Cu;  // 004CA0D4 add esi, 0x84C
    if (int32_t(c.eax) == 0) {  // 004CA0DC jnbe 0x004CA0E8
        Push(c, 0x4u);  // 004CA0DE push 0x04
        Push(c, c.ebx);  // 004CA0E0 push ebx
        c.ecx = c.esi;  // 004CA0E1 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004CA0E8);  // 004CA0E3 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004CA0E8 mov esi, [esi]
    c.ecx = R32(c.esi);  // 004CA0EA mov ecx, [esi]
    Push(c, c.ecx);  // 004CA0EC push ecx
    c.edx = c.esp + 0x20u;  // 004CA0ED lea edx, [esp+0x20]
    Push(c, c.edx);  // 004CA0F1 push edx
    CallAt(c, R32(0x922B20u), 0x004CA0F8);  // 004CA0F2 call [0x00922B20]
    c.ecx = R32(c.eax);  // 004CA0F8 mov ecx, [eax]
    W32(c.esp + 0x18u, c.ecx);  // 004CA0FA mov [esp+0x18], ecx
    c.edx = R32(c.eax + 0x4u);  // 004CA0FE mov edx, [eax+0x04]
    c.ecx = c.esp + 0x18u;  // 004CA101 lea ecx, [esp+0x18]
    W32(c.esp + 0x1Cu, c.edx);  // 004CA105 mov [esp+0x1C], edx
    c.eax = R32(c.eax + 0x8u);  // 004CA109 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 004CA10C push ecx
    Push(c, 0x4u);  // 004CA10D push 0x04
    W32(c.esp + 0x28u, c.eax);  // 004CA10F mov [esp+0x28], eax
    CallAt(c, R32(0x9222CCu), 0x004CA119);  // 004CA113 call [0x009222CC]
    Push(c, 0x3D4CCCCDu);  // 004CA119 push 0x3D4CCCCD
    CallAt(c, 0x0011E4F0, 0x004CA123);  // 004CA11E call 0x0011E4F0
    c.esp = c.esp + 0x14u;  // 004CA123 add esp, 0x14
    goto loc_004CA060;  // 004CA126 jmp 0x004CA060
loc_004CA130:
    c.esi = R32(0x921D6Cu);  // 004CA130 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x854u);  // 004CA136 mov eax, [esi+0x854]
    c.esi = c.esi + 0x84Cu;  // 004CA13C add esi, 0x84C
    if (c.eax <= c.ebx) {  // 004CA144 jnbe 0x004CA151
        Push(c, 0x5u);  // 004CA146 push 0x05
        Push(c, 0x2u);  // 004CA148 push 0x02
        c.ecx = c.esi;  // 004CA14A mov ecx, esi
        CallAt(c, 0x00015A90, 0x004CA151);  // 004CA14C call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004CA151 mov eax, [esi]
    c.edx = R32(c.eax + 0x4u);  // 004CA153 mov edx, [eax+0x04]
    c.eax = c.eax + 0x4u;  // 004CA156 add eax, 0x04
    Push(c, c.edx);  // 004CA159 push edx
    CallAt(c, R32(0x922214u), 0x004CA160);  // 004CA15A call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004CA160 add esp, 0x04
    if (c.eax == 0) goto loc_004CA208;  // 004CA165 jz 0x004CA208
    c.esi = R32(0x921D6Cu);  // 004CA16B mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x854u);  // 004CA171 mov eax, [esi+0x854]
    c.esi = c.esi + 0x84Cu;  // 004CA177 add esi, 0x84C
    if (c.eax <= c.ebx) {  // 004CA17F jnbe 0x004CA18C
        Push(c, 0x5u);  // 004CA181 push 0x05
        Push(c, 0x2u);  // 004CA183 push 0x02
        c.ecx = c.esi;  // 004CA185 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004CA18C);  // 004CA187 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004CA18C mov eax, [esi]
    c.eax = c.eax + 0x4u;  // 004CA18E add eax, 0x04
    c.eax = R32(c.eax);  // 004CA191 mov eax, [eax]
    Push(c, c.eax);  // 004CA193 push eax
    CallAt(c, R32(0x922210u), 0x004CA19A);  // 004CA194 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004CA19A add esp, 0x04
    if (c.eax == 0) goto loc_004CA208;  // 004CA19F jz 0x004CA208
    c.esi = R32(0x921D6Cu);  // 004CA1A1 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x854u);  // 004CA1A7 mov eax, [esi+0x854]
    c.esi = c.esi + 0x84Cu;  // 004CA1AD add esi, 0x84C
    if (c.eax <= c.ebx) {  // 004CA1B5 jnbe 0x004CA1C2
        Push(c, 0x5u);  // 004CA1B7 push 0x05
        Push(c, 0x2u);  // 004CA1B9 push 0x02
        c.ecx = c.esi;  // 004CA1BB mov ecx, esi
        CallAt(c, 0x00015A90, 0x004CA1C2);  // 004CA1BD call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004CA1C2 mov eax, [esi]
    c.eax = c.eax + 0x4u;  // 004CA1C4 add eax, 0x04
    c.eax = R32(c.eax);  // 004CA1C7 mov eax, [eax]
    Push(c, c.eax);  // 004CA1C9 push eax
    c.ecx = c.esp + 0x20u;  // 004CA1CA lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 004CA1CE push ecx
    CallAt(c, R32(0x922B20u), 0x004CA1D5);  // 004CA1CF call [0x00922B20]
    c.edx = R32(c.eax);  // 004CA1D5 mov edx, [eax]
    W32(c.esp + 0x18u, c.edx);  // 004CA1D7 mov [esp+0x18], edx
    c.ecx = R32(c.eax + 0x4u);  // 004CA1DB mov ecx, [eax+0x04]
    W32(c.esp + 0x1Cu, c.ecx);  // 004CA1DE mov [esp+0x1C], ecx
    c.edx = R32(c.eax + 0x8u);  // 004CA1E2 mov edx, [eax+0x08]
    c.eax = c.esp + 0x18u;  // 004CA1E5 lea eax, [esp+0x18]
    Push(c, c.eax);  // 004CA1E9 push eax
    Push(c, 0x4u);  // 004CA1EA push 0x04
    W32(c.esp + 0x28u, c.edx);  // 004CA1EC mov [esp+0x28], edx
    CallAt(c, R32(0x9222CCu), 0x004CA1F6);  // 004CA1F0 call [0x009222CC]
    Push(c, 0x3D4CCCCDu);  // 004CA1F6 push 0x3D4CCCCD
    CallAt(c, 0x0011E4F0, 0x004CA200);  // 004CA1FB call 0x0011E4F0
    c.esp = c.esp + 0x14u;  // 004CA200 add esp, 0x14
    goto loc_004CA130;  // 004CA203 jmp 0x004CA130
loc_004CA208:
    Push(c, 0x82DDA8u);  // 004CA208 push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 004CA20D lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x004CA216);  // 004CA211 call 0x0011EB50
    Push(c, 0x7FE9B0u);  // 004CA216 push 0x7FE9B0
    c.ecx = c.esp + 0xCu;  // 004CA21B lea ecx, [esp+0x0C]
    W32(c.esp + 0x34u, 0x0u);  // 004CA21F mov dword ptr [esp+0x34], 0x00
    CallAt(c, 0x0011EB50, 0x004CA22C);  // 004CA227 call 0x0011EB50
    Push(c, 0x0u);  // 004CA22C push 0x00
    Push(c, 0x0u);  // 004CA22E push 0x00
    c.ecx = c.esp + 0x14u;  // 004CA230 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 004CA234 push ecx
    c.edx = c.esp + 0x14u;  // 004CA235 lea edx, [esp+0x14]
    Push(c, c.edx);  // 004CA239 push edx
    W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 004CA23A mov byte ptr [esp+0x40], bl
    CallAt(c, R32(0x9221D0u), 0x004CA244);  // 004CA23E call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 004CA244 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 004CA247 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 004CA24B mov esi, eax
    W8(c.esp + 0x30u, uint8_t(0x0u));  // 004CA24D mov byte ptr [esp+0x30], 0x00
    CallAt(c, 0x0011D640, 0x004CA257);  // 004CA252 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 004CA257 lea ecx, [esp+0x0C]
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 004CA25B mov dword ptr [esp+0x30], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004CA268);  // 004CA263 call 0x0011D640
    Push(c, c.ebx);  // 004CA268 push ebx
    Push(c, 0xFEFDB41Bu);  // 004CA269 push 0xFEFDB41B
    Push(c, c.esi);  // 004CA26E push esi
    CallAt(c, R32(0x92297Cu), 0x004CA275);  // 004CA26F call [0x0092297C]
    Push(c, 0x2u);  // 004CA275 push 0x02
    Push(c, 0x37FF641Au);  // 004CA277 push 0x37FF641A
    Push(c, c.esi);  // 004CA27C push esi
    CallAt(c, R32(0x92297Cu), 0x004CA283);  // 004CA27D call [0x0092297C]
    c.eax = R32(0x921D6Cu);  // 004CA283 mov eax, [0x00921D6C]
    c.ecx = R32(c.eax + 0x858u);  // 004CA288 mov ecx, [eax+0x858]
    Push(c, c.ecx);  // 004CA28E push ecx
    CallAt(c, R32(0x922214u), 0x004CA295);  // 004CA28F call [0x00922214]
    c.esp = c.esp + 0x1Cu;  // 004CA295 add esp, 0x1C
    if (c.eax == 0) goto loc_004CA322;  // 004CA29A jz 0x004CA322
    c.edx = R32(0x921D6Cu);  // 004CA2A0 mov edx, [0x00921D6C]
    c.eax = R32(c.edx + 0x858u);  // 004CA2A6 mov eax, [edx+0x858]
    Push(c, c.eax);  // 004CA2AC push eax
    CallAt(c, R32(0x922210u), 0x004CA2B3);  // 004CA2AD call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004CA2B3 add esp, 0x04
    if (c.eax == 0) goto loc_004CA322;  // 004CA2B8 jz 0x004CA322
    c.esi = R32(0x921D6Cu);  // 004CA2BA mov esi, [0x00921D6C]
    c.eax = c.esp + 0xCu;  // 004CA2C0 lea eax, [esp+0x0C]
    Push(c, 0x7FDFA0u);  // 004CA2C4 push 0x7FDFA0
    Push(c, c.eax);  // 004CA2C9 push eax
    c.esi = c.esi + 0x858u;  // 004CA2CA add esi, 0x858
    CallAt(c, 0x0011D890, 0x004CA2D5);  // 004CA2D0 call 0x0011D890
    c.ecx = R32(c.eax);  // 004CA2D5 mov ecx, [eax]
    c.edx = R32(c.esi);  // 004CA2D7 mov edx, [esi]
    Push(c, c.ecx);  // 004CA2D9 push ecx
    Push(c, c.edx);  // 004CA2DA push edx
    CallAt(c, R32(0x9221A4u), 0x004CA2E1);  // 004CA2DB call [0x009221A4]
    c.eax = R32(0x921D6Cu);  // 004CA2E1 mov eax, [0x00921D6C]
    c.esi = R32(c.eax + 0x858u);  // 004CA2E6 mov esi, [eax+0x858]
    Push(c, 0xCu);  // 004CA2EC push 0x0C
    CallAt(c, R32(0x922928u), 0x004CA2F4);  // 004CA2EE call [0x00922928]
    c.esp = c.esp + 0x14u;  // 004CA2F4 add esp, 0x14
    if (c.eax != 0) {  // 004CA2F9 jz 0x004CA30D
        W32(c.eax, 0x7F5BA0u);  // 004CA2FB mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4B77A0u);  // 004CA301 mov dword ptr [eax+0x04], 0x4B77A0
        W32(c.eax + 0x8u, c.esi);  // 004CA308 mov [eax+0x08], esi
        goto loc_004CA30F;  // 004CA30B jmp 0x004CA30F
    }
    c.eax = 0u;  // 004CA30D xor eax, eax
loc_004CA30F:
    Push(c, 0x0u);  // 004CA30F push 0x00
    Push(c, c.eax);  // 004CA311 push eax
    Push(c, c.esi);  // 004CA312 push esi
    Push(c, 0x0u);  // 004CA313 push 0x00
    Push(c, 0x0u);  // 004CA315 push 0x00
    Push(c, 0x0u);  // 004CA317 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004CA31F);  // 004CA319 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004CA31F add esp, 0x18
loc_004CA322:
    c.eax = R32(0x921D6Cu);  // 004CA322 mov eax, [0x00921D6C]
    if (c.eax != 0) {  // 004CA329 jz 0x004CA330
        c.eax = c.eax + 0x4u;  // 004CA32B add eax, 0x04
        goto loc_004CA332;  // 004CA32E jmp 0x004CA332
    }
    c.eax = 0u;  // 004CA330 xor eax, eax
loc_004CA332:
    c.ecx = R32(c.eax);  // 004CA332 mov ecx, [eax]
    Push(c, 0x4CE6BD5Bu);  // 004CA334 push 0x4CE6BD5B
    Push(c, c.ecx);  // 004CA339 push ecx
    CallAt(c, R32(0x9221A4u), 0x004CA340);  // 004CA33A call [0x009221A4]
    CallAt(c, 0x004C89C0, 0x004CA345);  // 004CA340 call 0x004C89C0
    Push(c, 0x0u);  // 004CA345 push 0x00
    CallAt(c, 0x0011E540, 0x004CA34C);  // 004CA347 call 0x0011E540
    c.eax = R32(0x921D6Cu);  // 004CA34C mov eax, [0x00921D6C]
    c.esp = c.esp + 0xCu;  // 004CA351 add esp, 0x0C
    if (c.eax != 0) {  // 004CA356 jz 0x004CA35D
        c.eax = c.eax + 0x4u;  // 004CA358 add eax, 0x04
        goto loc_004CA35F;  // 004CA35B jmp 0x004CA35F
    }
    c.eax = 0u;  // 004CA35D xor eax, eax
loc_004CA35F:
    c.edx = R32(c.eax);  // 004CA35F mov edx, [eax]
    Push(c, 0x6A07CE36u);  // 004CA361 push 0x6A07CE36
    Push(c, c.edx);  // 004CA366 push edx
    CallAt(c, R32(0x9221A4u), 0x004CA36D);  // 004CA367 call [0x009221A4]
    c.eax = R32(0x921D6Cu);  // 004CA36D mov eax, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004CA372 add esp, 0x08
    if (c.eax != 0) {  // 004CA377 jz 0x004CA37E
        c.eax = c.eax + 0x4u;  // 004CA379 add eax, 0x04
        goto loc_004CA380;  // 004CA37C jmp 0x004CA380
    }
    c.eax = 0u;  // 004CA37E xor eax, eax
loc_004CA380:
    c.esi = R32(c.eax);  // 004CA380 mov esi, [eax]
    Push(c, 0xCu);  // 004CA382 push 0x0C
    CallAt(c, R32(0x922928u), 0x004CA38A);  // 004CA384 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004CA38A add esp, 0x04
    if (c.eax != 0) {  // 004CA38F jz 0x004CA3A3
        W32(c.eax, 0x7F5BA0u);  // 004CA391 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4BB720u);  // 004CA397 mov dword ptr [eax+0x04], 0x4BB720
        W32(c.eax + 0x8u, c.esi);  // 004CA39E mov [eax+0x08], esi
        goto loc_004CA3A5;  // 004CA3A1 jmp 0x004CA3A5
    }
    c.eax = 0u;  // 004CA3A3 xor eax, eax
loc_004CA3A5:
    Push(c, 0x0u);  // 004CA3A5 push 0x00
    Push(c, c.eax);  // 004CA3A7 push eax
    Push(c, c.esi);  // 004CA3A8 push esi
    Push(c, 0x0u);  // 004CA3A9 push 0x00
    Push(c, 0x0u);  // 004CA3AB push 0x00
    Push(c, 0x0u);  // 004CA3AD push 0x00
    CallAt(c, R32(0x92216Cu), 0x004CA3B5);  // 004CA3AF call [0x0092216C]
    c.ecx = R32(c.esp + 0x40u);  // 004CA3B5 mov ecx, [esp+0x40]
    c.esp = c.esp + 0x18u;  // 004CA3B9 add esp, 0x18
    c.esi = Pop(c);  // 004CA3BC pop esi
    c.ebx = Pop(c);  // 004CA3BD pop ebx
    W32(c.fs_base, c.ecx);  // 004CA3BE mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x2Cu;  // 004CA3C5 add esp, 0x2C
    return Ret(c);  // 004CA3C8 ret
}

// Bro_tunisia2__event3_FlakBunkerShot (004CD7B0): calls Scr_HashName ("tunisia2::event3_FlakBunkerShot"), the script interface's GScr_GetEntVar, the script interface's GScr_GetEntArray ("event3_towerguy"), the script interface's GScr_IsAlive, BroLvl_tunisia_RunOn_4B85E0, Scr_WaitFrames, the script interface's G_CreateCodNote ("explo_1"), Scr_WaitTill, the script interface's G_StartCodNote, the script interface's GScr_GetEntArray ("event3_towertop"), Scr_Wait, the script interface's GScr_PlaySound ("building_explo"), Scr_Wait, BroLvl_tunisia_PlayBuildingExplodeSounds ("event3_flak1_dustpuff_a"), BroLvl_tunisia_FlakDeath, Scr_WaitTill, the script interface's Objective_SetOrigin, BroLvl_tunisia_Event3TankWait, the script interface's Scr_QueueNotify, the script interface's GScr_GetVehicleNode ("targetname", "event3_tankwait_c"), the script interface's BroLvl_prologue_VarsD_Set, Scr_WaitFrames, the script interface's GScr_Delete (notify hashes 0xFFFFFFFF, 0xE2A210CF, 0x5B1AF321, 0xF95C2FCF, 0x3DCCCCCD, 0x3FC00000, 0x22C35715, 0x37FF641A); in an SEH frame, its script strings released
void Bro_tunisia2__event3_FlakBunkerShot(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 004CD7B0 mov eax, fs:[0x00000000]
    c.ecx = R32(0x921D88u);  // 004CD7B6 mov ecx, [0x00921D88]
    Push(c, 0xFFFFFFFFu);  // 004CD7BC push 0xFFFFFFFF
    Push(c, 0x344DD6u);  // 004CD7BE push 0x344DD6
    Push(c, c.eax);  // 004CD7C3 push eax
    c.eax = R32(c.esp + 0x14u);  // 004CD7C4 mov eax, [esp+0x14]
    W32(c.fs_base, c.esp);  // 004CD7C8 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 004CD7CF sub esp, 0x14
    Push(c, c.ebx);  // 004CD7D2 push ebx
    Push(c, c.ebp);  // 004CD7D3 push ebp
    Push(c, c.esi);  // 004CD7D4 push esi
    ua = c.eax; ub = c.ecx;
    c.ecx = R32(0x921D6Cu);  // 004CD7D7 mov ecx, [0x00921D6C]
    Push(c, c.edi);  // 004CD7DD push edi
    if (ua != ub) {  // 004CD7DE jz 0x004CD7EC
        if (c.eax != R32(c.ecx + 0x6ECu)) goto loc_004CDB6D;  // 004CD7E6 jnz 0x004CDB6D
    }
    c.eax = R32(c.ecx + 0x88Cu);  // 004CD7EC mov eax, [ecx+0x88C]
    c.ebx = 0x1u;  // 004CD7F2 mov ebx, 0x01
    if (c.eax != c.ebx) goto loc_004CDB6D;  // 004CD7F9 jnz 0x004CDB6D
    c.eax = c.esp + 0x38u;  // 004CD7FF lea eax, [esp+0x38]
    Push(c, 0x7FEB90u);  // 004CD803 push 0x7FEB90
    Push(c, c.eax);  // 004CD808 push eax
    CallAt(c, 0x0011D890, 0x004CD80E);  // 004CD809 call 0x0011D890
    c.eax = R32(c.eax);  // 004CD80E mov eax, [eax]
    c.ebp = R32(c.esp + 0x3Cu);  // 004CD810 mov ebp, [esp+0x3C]
    Push(c, c.eax);  // 004CD814 push eax
    Push(c, 0xE2A210CFu);  // 004CD815 push 0xE2A210CF
    Push(c, c.ebp);  // 004CD81A push ebp
    CallAt(c, R32(0x9221C0u), 0x004CD821);  // 004CD81B call [0x009221C0]
    c.esp = c.esp + 0x14u;  // 004CD821 add esp, 0x14
    Push(c, 0x7FEB80u);  // 004CD824 push 0x7FEB80
    c.ecx = c.esp + 0x3Cu;  // 004CD829 lea ecx, [esp+0x3C]
    CallAt(c, 0x0011EB50, 0x004CD832);  // 004CD82D call 0x0011EB50
    Push(c, 0x0u);  // 004CD832 push 0x00
    Push(c, 0x0u);  // 004CD834 push 0x00
    Push(c, 0x0u);  // 004CD836 push 0x00
    c.ecx = c.esp + 0x44u;  // 004CD838 lea ecx, [esp+0x44]
    Push(c, 0xD786B4Cu);  // 004CD83C push 0xD786B4C
    Push(c, c.ecx);  // 004CD841 push ecx
    W32(c.esp + 0x40u, 0x0u);  // 004CD842 mov dword ptr [esp+0x40], 0x00
    CallAt(c, R32(0x9221C4u), 0x004CD850);  // 004CD84A call [0x009221C4]
    c.edi = c.edi | 0xFFFFFFFFu;  // 004CD850 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 004CD853 add esp, 0x14
    c.ecx = c.esp + 0x38u;  // 004CD856 lea ecx, [esp+0x38]
    c.esi = c.eax;  // 004CD85A mov esi, eax
    W32(c.esp + 0x2Cu, c.edi);  // 004CD85C mov [esp+0x2C], edi
    CallAt(c, 0x0011D640, 0x004CD865);  // 004CD860 call 0x0011D640
    Push(c, c.esi);  // 004CD865 push esi
    CallAt(c, R32(0x922214u), 0x004CD86C);  // 004CD866 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004CD86C add esp, 0x04
    if (c.eax == 0) goto loc_004CD8D0;  // 004CD871 jz 0x004CD8D0
    Push(c, c.esi);  // 004CD873 push esi
    CallAt(c, R32(0x922210u), 0x004CD87A);  // 004CD874 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004CD87A add esp, 0x04
    if (c.eax == 0) goto loc_004CD8D0;  // 004CD87F jz 0x004CD8D0
    LoadSS(c, 0, R32(0x83EB34u));  // 004CD881 movss xmm0, dword ptr [0x0083EB34]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 004CD889 movss [esp+0x18], xmm0
    c.xmm[0] = X86Xmm{};  // 004CD88F xorps xmm0, xmm0
    c.eax = R32(c.esp + 0x18u);  // 004CD892 mov eax, [esp+0x18]
    c.esp = c.esp - 0xCu;  // 004CD896 sub esp, 0x0C
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 004CD899 movss [esp+0x28], xmm0
    c.ecx = R32(c.esp + 0x28u);  // 004CD89F mov ecx, [esp+0x28]
    LoadSS(c, 0, R32(0x83EC24u));  // 004CD8A3 movss xmm0, dword ptr [0x0083EC24]
    c.edx = c.esp;  // 004CD8AB mov edx, esp
    W32(c.edx, c.eax);  // 004CD8AD mov [edx], eax
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 004CD8AF movss [esp+0x2C], xmm0
    c.eax = R32(c.esp + 0x2Cu);  // 004CD8B5 mov eax, [esp+0x2C]
    W32(c.edx + 0x4u, c.ecx);  // 004CD8B9 mov [edx+0x04], ecx
    Push(c, c.ecx);  // 004CD8BC push ecx
    W32(c.edx + 0x8u, c.eax);  // 004CD8BD mov [edx+0x08], eax
    c.eax = c.esp;  // 004CD8C0 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 004CD8C2 mov [esp+0x48], esp
    W32(c.eax, c.esi);  // 004CD8C6 mov [eax], esi
    CallAt(c, 0x004B85E0, 0x004CD8CD);  // 004CD8C8 call 0x004B85E0
    c.esp = c.esp + 0x10u;  // 004CD8CD add esp, 0x10
loc_004CD8D0:
    Push(c, 0x0u);  // 004CD8D0 push 0x00
    CallAt(c, 0x0011E540, 0x004CD8D7);  // 004CD8D2 call 0x0011E540
    c.esp = c.esp + 0x4u;  // 004CD8D7 add esp, 0x04
    Push(c, 0x7FEB78u);  // 004CD8DA push 0x7FEB78
    c.ecx = c.esp + 0x3Cu;  // 004CD8DF lea ecx, [esp+0x3C]
    CallAt(c, 0x0011EB50, 0x004CD8E8);  // 004CD8E3 call 0x0011EB50
    c.eax = R32(c.esp + 0x38u);  // 004CD8E8 mov eax, [esp+0x38]
    ua = c.eax;
    W32(c.esp + 0x2Cu, c.ebx);  // 004CD8EE mov [esp+0x2C], ebx
    if (ua != 0) {  // 004CD8F2 jz 0x004CD8F9
        c.eax = c.eax + 0x6u;  // 004CD8F4 add eax, 0x06
        goto loc_004CD8FB;  // 004CD8F7 jmp 0x004CD8FB
    }
    c.eax = 0u;  // 004CD8F9 xor eax, eax
loc_004CD8FB:
    Push(c, c.ebx);  // 004CD8FB push ebx
    Push(c, 0x0u);  // 004CD8FC push 0x00
    Push(c, 0x0u);  // 004CD8FE push 0x00
    Push(c, 0x5B1AF321u);  // 004CD900 push 0x5B1AF321
    Push(c, c.eax);  // 004CD905 push eax
    CallAt(c, R32(0x922A30u), 0x004CD90C);  // 004CD906 call [0x00922A30]
    c.ecx = R32(0x921D6Cu);  // 004CD90C mov ecx, [0x00921D6C]
    W32(c.ecx + 0x928u, c.eax);  // 004CD912 mov [ecx+0x928], eax
    c.esp = c.esp + 0x14u;  // 004CD918 add esp, 0x14
    c.ecx = c.esp + 0x38u;  // 004CD91B lea ecx, [esp+0x38]
    W32(c.esp + 0x2Cu, c.edi);  // 004CD91F mov [esp+0x2C], edi
    CallAt(c, 0x0011D640, 0x004CD928);  // 004CD923 call 0x0011D640
    c.eax = R32(0x921D6Cu);  // 004CD928 mov eax, [0x00921D6C]
    if (c.eax != 0) {  // 004CD92F jz 0x004CD936
        c.ecx = c.eax + 0x4u;  // 004CD931 lea ecx, [eax+0x04]
        goto loc_004CD938;  // 004CD934 jmp 0x004CD938
    }
    c.ecx = 0u;  // 004CD936 xor ecx, ecx
loc_004CD938:
    c.edx = R32(c.ecx);  // 004CD938 mov edx, [ecx]
    c.eax = 0x5B1AF321u;  // 004CD93A mov eax, 0x5B1AF321
    Push(c, c.eax);  // 004CD93F push eax
    Push(c, c.ecx);  // 004CD940 push ecx
    c.eax = c.esp;  // 004CD941 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 004CD943 mov [esp+0x40], esp
    W32(c.eax, c.edx);  // 004CD947 mov [eax], edx
    CallAt(c, 0x0011E570, 0x004CD94E);  // 004CD949 call 0x0011E570
    c.eax = R32(0x921D6Cu);  // 004CD94E mov eax, [0x00921D6C]
    c.eax = R32(c.eax + 0x928u);  // 004CD953 mov eax, [eax+0x928]
    Push(c, 0x0u);  // 004CD959 push 0x00
    Push(c, 0xF95C2FCFu);  // 004CD95B push 0xF95C2FCF
    Push(c, c.eax);  // 004CD960 push eax
    CallAt(c, R32(0x922A34u), 0x004CD967);  // 004CD961 call [0x00922A34]
    c.esp = c.esp + 0x14u;  // 004CD967 add esp, 0x14
    Push(c, 0x7FEB68u);  // 004CD96A push 0x7FEB68
    c.ecx = c.esp + 0x3Cu;  // 004CD96F lea ecx, [esp+0x3C]
    CallAt(c, 0x0011EB50, 0x004CD978);  // 004CD973 call 0x0011EB50
    Push(c, 0x0u);  // 004CD978 push 0x00
    Push(c, 0x0u);  // 004CD97A push 0x00
    Push(c, 0x0u);  // 004CD97C push 0x00
    c.ecx = c.esp + 0x44u;  // 004CD97E lea ecx, [esp+0x44]
    Push(c, 0xD786B4Cu);  // 004CD982 push 0xD786B4C
    Push(c, c.ecx);  // 004CD987 push ecx
    W32(c.esp + 0x40u, 0x2u);  // 004CD988 mov dword ptr [esp+0x40], 0x02
    CallAt(c, R32(0x9221C4u), 0x004CD996);  // 004CD990 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004CD996 add esp, 0x14
    c.ecx = c.esp + 0x38u;  // 004CD999 lea ecx, [esp+0x38]
    c.esi = c.eax;  // 004CD99D mov esi, eax
    W32(c.esp + 0x2Cu, c.edi);  // 004CD99F mov [esp+0x2C], edi
    CallAt(c, 0x0011D640, 0x004CD9A8);  // 004CD9A3 call 0x0011D640
    Push(c, 0x3DCCCCCDu);  // 004CD9A8 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x004CD9B2);  // 004CD9AD call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004CD9B2 add esp, 0x04
    Push(c, 0x7FD504u);  // 004CD9B5 push 0x7FD504
    c.ecx = c.esp + 0x3Cu;  // 004CD9BA lea ecx, [esp+0x3C]
    CallAt(c, 0x0011EB50, 0x004CD9C3);  // 004CD9BE call 0x0011EB50
    Push(c, 0x0u);  // 004CD9C3 push 0x00
    Push(c, 0x0u);  // 004CD9C5 push 0x00
    Push(c, 0x0u);  // 004CD9C7 push 0x00
    c.edx = c.esp + 0x44u;  // 004CD9C9 lea edx, [esp+0x44]
    Push(c, c.edx);  // 004CD9CD push edx
    Push(c, c.esi);  // 004CD9CE push esi
    W32(c.esp + 0x40u, 0x3u);  // 004CD9CF mov dword ptr [esp+0x40], 0x03
    CallAt(c, R32(0x9221DCu), 0x004CD9DD);  // 004CD9D7 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 004CD9DD add esp, 0x14
    c.ecx = c.esp + 0x38u;  // 004CD9E0 lea ecx, [esp+0x38]
    W32(c.esp + 0x2Cu, c.edi);  // 004CD9E4 mov [esp+0x2C], edi
    CallAt(c, 0x0011D640, 0x004CD9ED);  // 004CD9E8 call 0x0011D640
    Push(c, 0x3FC00000u);  // 004CD9ED push 0x3FC00000
    CallAt(c, 0x0011E4F0, 0x004CD9F7);  // 004CD9F2 call 0x0011E4F0
    c.ecx = c.esp;  // 004CD9F7 mov ecx, esp
    W32(c.esp + 0x3Cu, c.esp);  // 004CD9F9 mov [esp+0x3C], esp
    Push(c, 0x7FEB50u);  // 004CD9FD push 0x7FEB50
    CallAt(c, 0x0011EB50, 0x004CDA07);  // 004CDA02 call 0x0011EB50
    CallAt(c, 0x004B8370, 0x004CDA0C);  // 004CDA07 call 0x004B8370
    c.ecx = R32(0x921D6Cu);  // 004CDA0C mov ecx, [0x00921D6C]
    c.edx = R32(c.ecx + 0x844u);  // 004CDA12 mov edx, [ecx+0x844]
    c.eax = c.esp;  // 004CDA18 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 004CDA1A mov [esp+0x3C], esp
    W32(c.eax, c.edx);  // 004CDA1E mov [eax], edx
    CallAt(c, 0x004CADD0, 0x004CDA25);  // 004CDA20 call 0x004CADD0
    c.eax = R32(0x921D6Cu);  // 004CDA25 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x4u;  // 004CDA2A add esp, 0x04
    if (c.eax != 0) {  // 004CDA2F jz 0x004CDA36
        c.ecx = c.eax + 0x4u;  // 004CDA31 lea ecx, [eax+0x04]
        goto loc_004CDA38;  // 004CDA34 jmp 0x004CDA38
    }
    c.ecx = 0u;  // 004CDA36 xor ecx, ecx
loc_004CDA38:
    c.eax = 0xF95C2FCFu;  // 004CDA38 mov eax, 0xF95C2FCF
    Push(c, c.eax);  // 004CDA3D push eax
    Push(c, c.ecx);  // 004CDA3E push ecx
    c.ecx = R32(c.ecx);  // 004CDA3F mov ecx, [ecx]
    c.eax = c.esp;  // 004CDA41 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 004CDA43 mov [esp+0x40], esp
    W32(c.eax, c.ecx);  // 004CDA47 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004CDA4E);  // 004CDA49 call 0x0011E570
    c.eax = R32(0x921D6Cu);  // 004CDA4E mov eax, [0x00921D6C]
    c.ecx = R32(c.eax + 0x900u);  // 004CDA53 mov ecx, [eax+0x900]
    c.esp = c.esp + 0x8u;  // 004CDA59 add esp, 0x08
    c.ecx = c.ecx + 1u;  // 004CDA5C inc ecx
    W32(c.eax + 0x900u, c.ecx);  // 004CDA5D mov [eax+0x900], ecx
    c.edx = R32(0x921D6Cu);  // 004CDA63 mov edx, [0x00921D6C]
    if (R32(c.edx + 0x900u) == c.ebx) {  // 004CDA6F jnz 0x004CDAAB
        LoadSS(c, 0, R32(0x7FEB4Cu));  // 004CDA71 movss xmm0, dword ptr [0x007FEB4C]
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 004CDA79 movss [esp+0x18], xmm0
        LoadSS(c, 0, R32(0x7FEB48u));  // 004CDA7F movss xmm0, dword ptr [0x007FEB48]
        c.eax = c.esp + 0x18u;  // 004CDA87 lea eax, [esp+0x18]
        Push(c, c.eax);  // 004CDA8B push eax
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 004CDA8C movss [esp+0x20], xmm0
        LoadSS(c, 0, R32(0x83EB98u));  // 004CDA92 movss xmm0, dword ptr [0x0083EB98]
        Push(c, 0x8u);  // 004CDA9A push 0x08
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 004CDA9C movss [esp+0x28], xmm0
        CallAt(c, R32(0x9222CCu), 0x004CDAA8);  // 004CDAA2 call [0x009222CC]
        c.esp = c.esp + 0x8u;  // 004CDAA8 add esp, 0x08
    }
    CallAt(c, 0x004BC0C0, 0x004CDAB0);  // 004CDAAB call 0x004BC0C0
    c.ecx = R32(0x921D6Cu);  // 004CDAB0 mov ecx, [0x00921D6C]
    W8(c.ecx + 0x904u, uint8_t((c.ebx & 0xFF)));  // 004CDAB6 mov byte ptr [ecx+0x904], bl
    c.edx = R32(0x921D6Cu);  // 004CDABC mov edx, [0x00921D6C]
    W8(c.edx + 0x890u, uint8_t(0x0u));  // 004CDAC2 mov byte ptr [edx+0x890], 0x00
    c.eax = R32(0x921D6Cu);  // 004CDAC9 mov eax, [0x00921D6C]
    if (c.eax != 0) {  // 004CDAD0 jz 0x004CDAD7
        c.eax = c.eax + 0x4u;  // 004CDAD2 add eax, 0x04
        goto loc_004CDAD9;  // 004CDAD5 jmp 0x004CDAD9
    }
    c.eax = 0u;  // 004CDAD7 xor eax, eax
loc_004CDAD9:
    c.eax = R32(c.eax);  // 004CDAD9 mov eax, [eax]
    Push(c, 0x22C35715u);  // 004CDADB push 0x22C35715
    Push(c, c.eax);  // 004CDAE0 push eax
    CallAt(c, R32(0x9221A4u), 0x004CDAE7);  // 004CDAE1 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 004CDAE7 add esp, 0x08
    Push(c, 0x82DDA8u);  // 004CDAEA push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 004CDAEF lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004CDAF8);  // 004CDAF3 call 0x0011EB50
    c.ebx = 0x4u;  // 004CDAF8 mov ebx, 0x04
    Push(c, 0x7FEB34u);  // 004CDAFD push 0x7FEB34
    c.ecx = c.esp + 0x14u;  // 004CDB02 lea ecx, [esp+0x14]
    W32(c.esp + 0x30u, c.ebx);  // 004CDB06 mov [esp+0x30], ebx
    CallAt(c, 0x0011EB50, 0x004CDB0F);  // 004CDB0A call 0x0011EB50
    Push(c, 0x0u);  // 004CDB0F push 0x00
    Push(c, 0x0u);  // 004CDB11 push 0x00
    c.eax = c.esp + 0x1Cu;  // 004CDB13 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 004CDB17 push eax
    c.ecx = c.esp + 0x1Cu;  // 004CDB18 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004CDB1C push ecx
    W8(c.esp + 0x3Cu, uint8_t(0x5u));  // 004CDB1D mov byte ptr [esp+0x3C], 0x05
    CallAt(c, R32(0x9221D0u), 0x004CDB28);  // 004CDB22 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 004CDB28 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 004CDB2B lea ecx, [esp+0x10]
    c.esi = c.eax;  // 004CDB2F mov esi, eax
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 004CDB31 mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x004CDB3A);  // 004CDB35 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 004CDB3A lea ecx, [esp+0x14]
    W32(c.esp + 0x2Cu, c.edi);  // 004CDB3E mov [esp+0x2C], edi
    CallAt(c, 0x0011D640, 0x004CDB47);  // 004CDB42 call 0x0011D640
    if (c.esi != c.edi) {  // 004CDB49 jz 0x004CDB5C
        Push(c, 0x2u);  // 004CDB4B push 0x02
        Push(c, 0x37FF641Au);  // 004CDB4D push 0x37FF641A
        Push(c, c.esi);  // 004CDB52 push esi
        CallAt(c, R32(0x92297Cu), 0x004CDB59);  // 004CDB53 call [0x0092297C]
        c.esp = c.esp + 0xCu;  // 004CDB59 add esp, 0x0C
    }
    Push(c, 0x0u);  // 004CDB5C push 0x00
    CallAt(c, 0x0011E540, 0x004CDB63);  // 004CDB5E call 0x0011E540
    Push(c, c.ebp);  // 004CDB63 push ebp
    CallAt(c, R32(0x922540u), 0x004CDB6A);  // 004CDB64 call [0x00922540]
    c.esp = c.esp + 0x8u;  // 004CDB6A add esp, 0x08
loc_004CDB6D:
    c.ecx = R32(c.esp + 0x24u);  // 004CDB6D mov ecx, [esp+0x24]
    c.edi = Pop(c);  // 004CDB71 pop edi
    c.esi = Pop(c);  // 004CDB72 pop esi
    c.ebp = Pop(c);  // 004CDB73 pop ebp
    W32(c.fs_base, c.ecx);  // 004CDB74 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004CDB7B pop ebx
    c.esp = c.esp + 0x20u;  // 004CDB7C add esp, 0x20
    return Ret(c);  // 004CDB7F ret
}

// Bro_tunisia2__event6_StartAction (004E6A40): calls Scr_HashName ("tunisia2::event6_StartAction"), the script interface's GScr_GetEntVar, BroLvl_tunisia_Event2NoBacktrackOff_4C8C30, Scr_Wait, the script interface's Scr_QueueNotify (2 times), BroLvl_tunisia_Wait_GetEntArray ("event6"), BroLvl_tunisia_Event2NoBacktrackOff_4C8CF0, the script interface's Scr_QueueNotify, DynArray_Resize, Scr_HashName ("stopthink"), the script interface's Scr_QueueNotify, DynArray_Resize, Scr_HashName ("stopthink"), the script interface's Scr_QueueNotify, DynArray_Resize, Scr_HashName ("stopthink"), the script interface's Scr_QueueNotify, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_tunisia_HandleEarlyEventGroups, BroLvl_tunisia_Event6Wait_Wait_4B5300, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_Delete (notify hashes 0xE2A210CF, 0x3F800000, 0x6E921C2F, 0xC6B55A8C, 0xC6B53A8C)
void Bro_tunisia2__event6_StartAction(X86Context& c) {
    Push(c, c.ecx);  // 004E6A40 push ecx
    Push(c, c.esi);  // 004E6A41 push esi
    c.eax = c.esp + 0x4u;  // 004E6A42 lea eax, [esp+0x04]
    Push(c, 0x7FF648u);  // 004E6A46 push 0x7FF648
    Push(c, c.eax);  // 004E6A4B push eax
    CallAt(c, 0x0011D890, 0x004E6A51);  // 004E6A4C call 0x0011D890
    c.eax = R32(c.eax);  // 004E6A51 mov eax, [eax]
    c.ecx = R32(c.esp + 0x14u);  // 004E6A53 mov ecx, [esp+0x14]
    Push(c, c.eax);  // 004E6A57 push eax
    Push(c, 0xE2A210CFu);  // 004E6A58 push 0xE2A210CF
    Push(c, c.ecx);  // 004E6A5D push ecx
    CallAt(c, R32(0x9221C0u), 0x004E6A64);  // 004E6A5E call [0x009221C0]
    CallAt(c, 0x004C8C30, 0x004E6A69);  // 004E6A64 call 0x004C8C30
    Push(c, 0x3F800000u);  // 004E6A69 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x004E6A73);  // 004E6A6E call 0x0011E4F0
    c.eax = R32(0x921D6Cu);  // 004E6A73 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x18u;  // 004E6A78 add esp, 0x18
    if (c.eax != 0) {  // 004E6A7D jz 0x004E6A84
        c.eax = c.eax + 0x4u;  // 004E6A7F add eax, 0x04
        goto loc_004E6A86;  // 004E6A82 jmp 0x004E6A86
    }
    c.eax = 0u;  // 004E6A84 xor eax, eax
loc_004E6A86:
    c.edx = R32(c.eax);  // 004E6A86 mov edx, [eax]
    Push(c, 0x6E921C2Fu);  // 004E6A88 push 0x6E921C2F
    Push(c, c.edx);  // 004E6A8D push edx
    CallAt(c, R32(0x9221A4u), 0x004E6A94);  // 004E6A8E call [0x009221A4]
    c.eax = R32(0x921D6Cu);  // 004E6A94 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004E6A99 add esp, 0x08
    if (c.eax != 0) {  // 004E6A9E jz 0x004E6AA5
        c.eax = c.eax + 0x4u;  // 004E6AA0 add eax, 0x04
        goto loc_004E6AA7;  // 004E6AA3 jmp 0x004E6AA7
    }
    c.eax = 0u;  // 004E6AA5 xor eax, eax
loc_004E6AA7:
    c.eax = R32(c.eax);  // 004E6AA7 mov eax, [eax]
    Push(c, 0xC6B55A8Cu);  // 004E6AA9 push 0xC6B55A8C
    Push(c, c.eax);  // 004E6AAE push eax
    CallAt(c, R32(0x9221A4u), 0x004E6AB5);  // 004E6AAF call [0x009221A4]
    c.esp = c.esp + 0x4u;  // 004E6AB5 add esp, 0x04
    c.ecx = c.esp;  // 004E6AB8 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 004E6ABA mov [esp+0x08], esp
    Push(c, 0x7FCF40u);  // 004E6ABE push 0x7FCF40
    CallAt(c, 0x0011EB50, 0x004E6AC8);  // 004E6AC3 call 0x0011EB50
    CallAt(c, 0x004C6F10, 0x004E6ACD);  // 004E6AC8 call 0x004C6F10
    c.esp = c.esp + 0x4u;  // 004E6ACD add esp, 0x04
    CallAt(c, 0x004C8CF0, 0x004E6AD5);  // 004E6AD0 call 0x004C8CF0
    c.eax = R32(0x921D6Cu);  // 004E6AD5 mov eax, [0x00921D6C]
    if (c.eax != 0) {  // 004E6ADC jz 0x004E6AE3
        c.eax = c.eax + 0x4u;  // 004E6ADE add eax, 0x04
        goto loc_004E6AE5;  // 004E6AE1 jmp 0x004E6AE5
    }
    c.eax = 0u;  // 004E6AE3 xor eax, eax
loc_004E6AE5:
    c.ecx = R32(c.eax);  // 004E6AE5 mov ecx, [eax]
    Push(c, 0xC6B53A8Cu);  // 004E6AE7 push 0xC6B53A8C
    Push(c, c.ecx);  // 004E6AEC push ecx
    CallAt(c, R32(0x9221A4u), 0x004E6AF3);  // 004E6AED call [0x009221A4]
    c.esi = R32(0x921D6Cu);  // 004E6AF3 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004E6AF9 mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004E6AFF add esi, 0x90C
    c.esp = c.esp + 0x8u;  // 004E6B05 add esp, 0x08
    if (int32_t(c.eax) == 0) {  // 004E6B0A jnbe 0x004E6B17
        Push(c, 0x4u);  // 004E6B0C push 0x04
        Push(c, 0x1u);  // 004E6B0E push 0x01
        c.ecx = c.esi;  // 004E6B10 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004E6B17);  // 004E6B12 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004E6B17 mov esi, [esi]
    c.edx = c.esp + 0x4u;  // 004E6B19 lea edx, [esp+0x04]
    Push(c, 0x7FDFA0u);  // 004E6B1D push 0x7FDFA0
    Push(c, c.edx);  // 004E6B22 push edx
    CallAt(c, 0x0011D890, 0x004E6B28);  // 004E6B23 call 0x0011D890
    c.eax = R32(c.eax);  // 004E6B28 mov eax, [eax]
    c.ecx = R32(c.esi);  // 004E6B2A mov ecx, [esi]
    Push(c, c.eax);  // 004E6B2C push eax
    Push(c, c.ecx);  // 004E6B2D push ecx
    CallAt(c, R32(0x9221A4u), 0x004E6B34);  // 004E6B2E call [0x009221A4]
    c.esi = R32(0x921D6Cu);  // 004E6B34 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004E6B3A mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004E6B40 add esi, 0x90C
    c.esp = c.esp + 0x10u;  // 004E6B46 add esp, 0x10
    if (c.eax <= 0x1u) {  // 004E6B4C jnbe 0x004E6B59
        Push(c, 0x5u);  // 004E6B4E push 0x05
        Push(c, 0x2u);  // 004E6B50 push 0x02
        c.ecx = c.esi;  // 004E6B52 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004E6B59);  // 004E6B54 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004E6B59 mov esi, [esi]
    c.edx = c.esp + 0x4u;  // 004E6B5B lea edx, [esp+0x04]
    Push(c, 0x7FDFA0u);  // 004E6B5F push 0x7FDFA0
    Push(c, c.edx);  // 004E6B64 push edx
    c.esi = c.esi + 0x4u;  // 004E6B65 add esi, 0x04
    CallAt(c, 0x0011D890, 0x004E6B6D);  // 004E6B68 call 0x0011D890
    c.eax = R32(c.eax);  // 004E6B6D mov eax, [eax]
    c.ecx = R32(c.esi);  // 004E6B6F mov ecx, [esi]
    Push(c, c.eax);  // 004E6B71 push eax
    Push(c, c.ecx);  // 004E6B72 push ecx
    CallAt(c, R32(0x9221A4u), 0x004E6B79);  // 004E6B73 call [0x009221A4]
    c.esi = R32(0x921D6Cu);  // 004E6B79 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004E6B7F mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004E6B85 add esi, 0x90C
    c.esp = c.esp + 0x10u;  // 004E6B8B add esp, 0x10
    if (c.eax <= 0x2u) {  // 004E6B91 jnbe 0x004E6B9E
        Push(c, 0x6u);  // 004E6B93 push 0x06
        Push(c, 0x3u);  // 004E6B95 push 0x03
        c.ecx = c.esi;  // 004E6B97 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004E6B9E);  // 004E6B99 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004E6B9E mov esi, [esi]
    c.edx = c.esp + 0x4u;  // 004E6BA0 lea edx, [esp+0x04]
    Push(c, 0x7FDFA0u);  // 004E6BA4 push 0x7FDFA0
    Push(c, c.edx);  // 004E6BA9 push edx
    c.esi = c.esi + 0x8u;  // 004E6BAA add esi, 0x08
    CallAt(c, 0x0011D890, 0x004E6BB2);  // 004E6BAD call 0x0011D890
    c.eax = R32(c.eax);  // 004E6BB2 mov eax, [eax]
    c.ecx = R32(c.esi);  // 004E6BB4 mov ecx, [esi]
    Push(c, c.eax);  // 004E6BB6 push eax
    Push(c, c.ecx);  // 004E6BB7 push ecx
    CallAt(c, R32(0x9221A4u), 0x004E6BBE);  // 004E6BB8 call [0x009221A4]
    c.esi = R32(0x921D6Cu);  // 004E6BBE mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004E6BC4 mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004E6BCA add esi, 0x90C
    c.esp = c.esp + 0x10u;  // 004E6BD0 add esp, 0x10
    if (int32_t(c.eax) == 0) {  // 004E6BD5 jnbe 0x004E6BE2
        Push(c, 0x4u);  // 004E6BD7 push 0x04
        Push(c, 0x1u);  // 004E6BD9 push 0x01
        c.ecx = c.esi;  // 004E6BDB mov ecx, esi
        CallAt(c, 0x00015A90, 0x004E6BE2);  // 004E6BDD call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004E6BE2 mov esi, [esi]
    c.esi = R32(c.esi);  // 004E6BE4 mov esi, [esi]
    Push(c, 0xCu);  // 004E6BE6 push 0x0C
    CallAt(c, R32(0x922928u), 0x004E6BEE);  // 004E6BE8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004E6BEE add esp, 0x04
    if (c.eax != 0) {  // 004E6BF3 jz 0x004E6C07
        W32(c.eax, 0x7F5BA0u);  // 004E6BF5 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4B77A0u);  // 004E6BFB mov dword ptr [eax+0x04], 0x4B77A0
        W32(c.eax + 0x8u, c.esi);  // 004E6C02 mov [eax+0x08], esi
        goto loc_004E6C09;  // 004E6C05 jmp 0x004E6C09
    }
    c.eax = 0u;  // 004E6C07 xor eax, eax
loc_004E6C09:
    Push(c, 0x0u);  // 004E6C09 push 0x00
    Push(c, c.eax);  // 004E6C0B push eax
    Push(c, c.esi);  // 004E6C0C push esi
    Push(c, 0x0u);  // 004E6C0D push 0x00
    Push(c, 0x0u);  // 004E6C0F push 0x00
    Push(c, 0x0u);  // 004E6C11 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004E6C19);  // 004E6C13 call [0x0092216C]
    c.esi = R32(0x921D6Cu);  // 004E6C19 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004E6C1F mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004E6C25 add esi, 0x90C
    c.esp = c.esp + 0x18u;  // 004E6C2B add esp, 0x18
    if (c.eax <= 0x1u) {  // 004E6C31 jnbe 0x004E6C3E
        Push(c, 0x5u);  // 004E6C33 push 0x05
        Push(c, 0x2u);  // 004E6C35 push 0x02
        c.ecx = c.esi;  // 004E6C37 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004E6C3E);  // 004E6C39 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004E6C3E mov eax, [esi]
    c.esi = R32(c.eax + 0x4u);  // 004E6C40 mov esi, [eax+0x04]
    c.eax = c.eax + 0x4u;  // 004E6C43 add eax, 0x04
    Push(c, 0xCu);  // 004E6C46 push 0x0C
    CallAt(c, R32(0x922928u), 0x004E6C4E);  // 004E6C48 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004E6C4E add esp, 0x04
    if (c.eax != 0) {  // 004E6C53 jz 0x004E6C67
        W32(c.eax, 0x7F5BA0u);  // 004E6C55 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4B77A0u);  // 004E6C5B mov dword ptr [eax+0x04], 0x4B77A0
        W32(c.eax + 0x8u, c.esi);  // 004E6C62 mov [eax+0x08], esi
        goto loc_004E6C69;  // 004E6C65 jmp 0x004E6C69
    }
    c.eax = 0u;  // 004E6C67 xor eax, eax
loc_004E6C69:
    Push(c, 0x0u);  // 004E6C69 push 0x00
    Push(c, c.eax);  // 004E6C6B push eax
    Push(c, c.esi);  // 004E6C6C push esi
    Push(c, 0x0u);  // 004E6C6D push 0x00
    Push(c, 0x0u);  // 004E6C6F push 0x00
    Push(c, 0x0u);  // 004E6C71 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004E6C79);  // 004E6C73 call [0x0092216C]
    c.esi = R32(0x921D6Cu);  // 004E6C79 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004E6C7F mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004E6C85 add esi, 0x90C
    c.esp = c.esp + 0x18u;  // 004E6C8B add esp, 0x18
    if (c.eax <= 0x2u) {  // 004E6C91 jnbe 0x004E6C9E
        Push(c, 0x6u);  // 004E6C93 push 0x06
        Push(c, 0x3u);  // 004E6C95 push 0x03
        c.ecx = c.esi;  // 004E6C97 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004E6C9E);  // 004E6C99 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004E6C9E mov eax, [esi]
    c.esi = R32(c.eax + 0x8u);  // 004E6CA0 mov esi, [eax+0x08]
    c.eax = c.eax + 0x8u;  // 004E6CA3 add eax, 0x08
    Push(c, 0xCu);  // 004E6CA6 push 0x0C
    CallAt(c, R32(0x922928u), 0x004E6CAE);  // 004E6CA8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004E6CAE add esp, 0x04
    if (c.eax != 0) {  // 004E6CB3 jz 0x004E6CC7
        W32(c.eax, 0x7F5BA0u);  // 004E6CB5 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4B77A0u);  // 004E6CBB mov dword ptr [eax+0x04], 0x4B77A0
        W32(c.eax + 0x8u, c.esi);  // 004E6CC2 mov [eax+0x08], esi
        goto loc_004E6CC9;  // 004E6CC5 jmp 0x004E6CC9
    }
    c.eax = 0u;  // 004E6CC7 xor eax, eax
loc_004E6CC9:
    Push(c, 0x0u);  // 004E6CC9 push 0x00
    Push(c, c.eax);  // 004E6CCB push eax
    Push(c, c.esi);  // 004E6CCC push esi
    Push(c, 0x0u);  // 004E6CCD push 0x00
    Push(c, 0x0u);  // 004E6CCF push 0x00
    Push(c, 0x0u);  // 004E6CD1 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004E6CD9);  // 004E6CD3 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004E6CD9 add esp, 0x18
    CallAt(c, 0x004C27E0, 0x004E6CE1);  // 004E6CDC call 0x004C27E0
    CallAt(c, 0x004B5300, 0x004E6CE6);  // 004E6CE1 call 0x004B5300
    c.eax = R32(0x921D6Cu);  // 004E6CE6 mov eax, [0x00921D6C]
    if (c.eax != 0) {  // 004E6CED jz 0x004E6CF4
        c.eax = c.eax + 0x4u;  // 004E6CEF add eax, 0x04
        goto loc_004E6CF6;  // 004E6CF2 jmp 0x004E6CF6
    }
    c.eax = 0u;  // 004E6CF4 xor eax, eax
loc_004E6CF6:
    c.esi = R32(c.eax);  // 004E6CF6 mov esi, [eax]
    Push(c, 0xCu);  // 004E6CF8 push 0x0C
    CallAt(c, R32(0x922928u), 0x004E6D00);  // 004E6CFA call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004E6D00 add esp, 0x04
    if (c.eax != 0) {  // 004E6D05 jz 0x004E6D19
        W32(c.eax, 0x7F5BA0u);  // 004E6D07 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4E0700u);  // 004E6D0D mov dword ptr [eax+0x04], 0x4E0700
        W32(c.eax + 0x8u, c.esi);  // 004E6D14 mov [eax+0x08], esi
        goto loc_004E6D1B;  // 004E6D17 jmp 0x004E6D1B
    }
    c.eax = 0u;  // 004E6D19 xor eax, eax
loc_004E6D1B:
    Push(c, 0x0u);  // 004E6D1B push 0x00
    Push(c, c.eax);  // 004E6D1D push eax
    Push(c, c.esi);  // 004E6D1E push esi
    Push(c, 0x0u);  // 004E6D1F push 0x00
    Push(c, 0x0u);  // 004E6D21 push 0x00
    Push(c, 0x0u);  // 004E6D23 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004E6D2B);  // 004E6D25 call [0x0092216C]
    c.edx = R32(c.esp + 0x24u);  // 004E6D2B mov edx, [esp+0x24]
    Push(c, c.edx);  // 004E6D2F push edx
    CallAt(c, R32(0x922540u), 0x004E6D36);  // 004E6D30 call [0x00922540]
    c.esp = c.esp + 0x1Cu;  // 004E6D36 add esp, 0x1C
    c.esi = Pop(c);  // 004E6D39 pop esi
    c.ecx = Pop(c);  // 004E6D3A pop ecx
    return Ret(c);  // 004E6D3B ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(004BF510) { decomp::Bro_tunisia__crossroads_DestroyWall(ctx); }
DECOMP_FUNC(004C05F0) { decomp::BroLvl_tunisia_HashName_GetEntVar_tunisia_utility_DestroyObjec(ctx); }
DECOMP_FUNC(004C43E8) { decomp::BroLvl_tunisia_DynArray_Resize_IsAlive_event7_flak1(ctx); }
DECOMP_FUNC(004C7DF0) { decomp::BroLvl_tunisia_CrossroadsDefenders(ctx); }
DECOMP_FUNC(004C8E70) { decomp::BroLvl_tunisia_Event7Flak2(ctx); }
DECOMP_FUNC(004CA040) { decomp::BroLvl_tunisia_DynArray_Resize_IsAlive_targetname(ctx); }
DECOMP_FUNC(004CD7B0) { decomp::Bro_tunisia2__event3_FlakBunkerShot(ctx); }
DECOMP_FUNC(004E6A40) { decomp::Bro_tunisia2__event6_StartAction(ctx); }
