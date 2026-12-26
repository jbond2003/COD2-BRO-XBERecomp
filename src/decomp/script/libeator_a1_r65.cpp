// script / LIBEATOR mission section, agent 1 round 65: libeator level script functions (one per code shape; the functions of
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

// BroLvl_liberator_Call922230 (00567150): 0x922230 on the entity; the script interface's 0x922230
void BroLvl_liberator_Call922230(X86Context& c) {
    double da = 0, db = 0;
    Push(c, 0x3F800000u);  // 00567150 push 0x3F800000
    CallAt(c, R32(0x922230u), 0x0056715B);  // 00567155 call [0x00922230]
    c.eax = R32(c.esp + 0x8u);  // 0056715B mov eax, [esp+0x08]
    x87_push(c, double(F(c.esp + 0xCu)));  // 0056715F fld [esp+0x0C]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 00567163 fxch st1
    c.esp = c.esp + 0x4u;  // 00567165 add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00567168 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0056716A fstp st0
    if (da >= db) {  // 0056716C jb 0x00567172
        W8(c.eax, uint8_t(0x1u));  // 0056716E mov byte ptr [eax], 0x01
        return Ret(c);  // 00567171 ret
    }
    W8(c.eax, uint8_t(0x0u));  // 00567172 mov byte ptr [eax], 0x00
    return Ret(c);  // 00567175 ret
}

// BroLvl_liberator_Call922A18 (00567380): a piece of FUN_00567290 (+0xF0); 0x922A18; the script interface's 0x922A18
void BroLvl_liberator_Call922A18(X86Context& c) {
    Push(c, 0x3F666666u);  // 00567380 push 0x3F666666
    CallAt(c, R32(0x922A18u), 0x0056738B);  // 00567385 call [0x00922A18]
    c.ecx = Pop(c);  // 0056738B pop ecx
    return Ret(c);  // 0056738C ret
}

// BroLvl_liberator_Call92239C (00567390): a piece of FUN_00567290 (+0x100); 0x92239C and 0x922390; the script interface's 0x92239C, 0x922390; no return of its own (runs on or jumps on)
void BroLvl_liberator_Call92239C(X86Context& c) {
    CallAt(c, R32(0x92239Cu), 0x00567396);  // 00567390 call [0x0092239C]
    return Jump(c, R32(0x922390u));  // 00567396 jmp [0x00922390]
}

// LevelScript_liberator_AnimHandles_liberator_tanker (005675D0): (key in ecx, out* in eax, value in edx) the liberator_tanker anim handle table
void LevelScript_liberator_AnimHandles_liberator_tanker(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    ua = c.eax; ub = 0x5193BC3Cu;
    c.eax = c.eax - 0x5193BC3Cu;  // 005675D0 sub eax, 0x5193BC3C
    if (ua != ub) {  // 005675D5 jz 0x005675F9
        ua = c.eax; ub = 0x3u;
        c.eax = c.eax - 0x3u;  // 005675D7 sub eax, 0x03
        if (ua != ub) {  // 005675DA jz 0x005675DF
            c.eax = 0u;  // 005675DC xor eax, eax
            return Ret(c);  // 005675DE ret
        }
        if (c.ecx != 0) {  // 005675E1 jz 0x005675F0
            c.eax = R32(0x8C90ECu);  // 005675E3 mov eax, [0x008C90EC]
            W32(c.ecx, c.eax);  // 005675E8 mov [ecx], eax
            c.eax = R32(0x8C90ECu);  // 005675EA mov eax, [0x008C90EC]
            return Ret(c);  // 005675EF ret
        }
        W32(0x8C90ECu, c.edx);  // 005675F0 mov [0x008C90EC], edx
        c.eax = c.edx;  // 005675F6 mov eax, edx
        return Ret(c);  // 005675F8 ret
    }
    if (c.ecx != 0) {  // 005675FB jz 0x0056760B
        c.edx = R32(0x8C90F8u);  // 005675FD mov edx, [0x008C90F8]
        W32(c.ecx, c.edx);  // 00567603 mov [ecx], edx
        c.eax = R32(0x8C90F8u);  // 00567605 mov eax, [0x008C90F8]
        return Ret(c);  // 0056760A ret
    }
    W32(0x8C90F8u, c.edx);  // 0056760B mov [0x008C90F8], edx
    c.eax = c.edx;  // 00567611 mov eax, edx
    return Ret(c);  // 00567613 ret
}

// LevelScript_liberator_AnimHandles_generic_human (00567620): (key in ecx, out* in eax, value in edx) the generic_human anim handle table of liberator
void LevelScript_liberator_AnimHandles_generic_human(X86Context& c) {
    if (c.ecx <= 0x93ECF1DCu) {  // 00567626 jnbe 0x0056777D
        if (c.ecx != 0x93ECF1DCu) {  // 0056762C jz 0x00567762
            if (c.ecx <= 0x2E3D6D1Du) {  // 00567638 jnbe 0x005676F5
                if (c.ecx != 0x2E3D6D1Du) {  // 0056763E jz 0x005676DA
                    if (c.ecx <= 0x8249E4Au) {  // 0056764A jnbe 0x005676B3
                        if (c.ecx != 0x8249E4Au) {  // 0056764C jz 0x00567698
                            if (c.ecx != 0x4266AA0u) {  // 00567654 jz 0x0056767D
                                if (c.ecx != 0x4F6DC89u) goto loc_0056782B;  // 0056765C jnz 0x0056782B
                                if (c.eax != 0) {  // 00567664 jz 0x00567674
                                    c.ecx = R32(0x8C91A0u);  // 00567666 mov ecx, [0x008C91A0]
                                    W32(c.eax, c.ecx);  // 0056766C mov [eax], ecx
                                    c.eax = R32(0x8C91A0u);  // 0056766E mov eax, [0x008C91A0]
                                    return Ret(c);  // 00567673 ret
                                }
                                W32(0x8C91A0u, c.edx);  // 00567674 mov [0x008C91A0], edx
                                c.eax = c.edx;  // 0056767A mov eax, edx
                                return Ret(c);  // 0056767C ret
                            }
                            if (c.eax != 0) {  // 0056767F jz 0x0056768F
                                c.edx = R32(0x8C91B8u);  // 00567681 mov edx, [0x008C91B8]
                                W32(c.eax, c.edx);  // 00567687 mov [eax], edx
                                c.eax = R32(0x8C91B8u);  // 00567689 mov eax, [0x008C91B8]
                                return Ret(c);  // 0056768E ret
                            }
                            W32(0x8C91B8u, c.edx);  // 0056768F mov [0x008C91B8], edx
                            c.eax = c.edx;  // 00567695 mov eax, edx
                            return Ret(c);  // 00567697 ret
                        }
                        if (c.eax != 0) {  // 0056769A jz 0x005676AA
                            c.ecx = R32(0x8C9194u);  // 0056769C mov ecx, [0x008C9194]
                            W32(c.eax, c.ecx);  // 005676A2 mov [eax], ecx
                            c.eax = R32(0x8C9194u);  // 005676A4 mov eax, [0x008C9194]
                            return Ret(c);  // 005676A9 ret
                        }
                        W32(0x8C9194u, c.edx);  // 005676AA mov [0x008C9194], edx
                        c.eax = c.edx;  // 005676B0 mov eax, edx
                        return Ret(c);  // 005676B2 ret
                    }
                    if (c.ecx != 0x15741830u) goto loc_0056782B;  // 005676B9 jnz 0x0056782B
                    if (c.eax != 0) {  // 005676C1 jz 0x005676D1
                        c.edx = R32(0x8C9128u);  // 005676C3 mov edx, [0x008C9128]
                        W32(c.eax, c.edx);  // 005676C9 mov [eax], edx
                        c.eax = R32(0x8C9128u);  // 005676CB mov eax, [0x008C9128]
                        return Ret(c);  // 005676D0 ret
                    }
                    W32(0x8C9128u, c.edx);  // 005676D1 mov [0x008C9128], edx
                    c.eax = c.edx;  // 005676D7 mov eax, edx
                    return Ret(c);  // 005676D9 ret
                }
                if (c.eax != 0) {  // 005676DC jz 0x005676EC
                    c.ecx = R32(0x8C914Cu);  // 005676DE mov ecx, [0x008C914C]
                    W32(c.eax, c.ecx);  // 005676E4 mov [eax], ecx
                    c.eax = R32(0x8C914Cu);  // 005676E6 mov eax, [0x008C914C]
                    return Ret(c);  // 005676EB ret
                }
                W32(0x8C914Cu, c.edx);  // 005676EC mov [0x008C914C], edx
                c.eax = c.edx;  // 005676F2 mov eax, edx
                return Ret(c);  // 005676F4 ret
            }
            if (c.ecx != 0x2FEFECDDu) {  // 005676FB jz 0x00567747
                if (c.ecx != 0x396D6E1Du) {  // 00567703 jz 0x0056772C
                    if (c.ecx != 0x63C50EFEu) goto loc_0056782B;  // 0056770B jnz 0x0056782B
                    if (c.eax != 0) {  // 00567713 jz 0x00567723
                        c.edx = R32(0x8C9134u);  // 00567715 mov edx, [0x008C9134]
                        W32(c.eax, c.edx);  // 0056771B mov [eax], edx
                        c.eax = R32(0x8C9134u);  // 0056771D mov eax, [0x008C9134]
                        return Ret(c);  // 00567722 ret
                    }
                    W32(0x8C9134u, c.edx);  // 00567723 mov [0x008C9134], edx
                    c.eax = c.edx;  // 00567729 mov eax, edx
                    return Ret(c);  // 0056772B ret
                }
                if (c.eax != 0) {  // 0056772E jz 0x0056773E
                    c.ecx = R32(0x8C9104u);  // 00567730 mov ecx, [0x008C9104]
                    W32(c.eax, c.ecx);  // 00567736 mov [eax], ecx
                    c.eax = R32(0x8C9104u);  // 00567738 mov eax, [0x008C9104]
                    return Ret(c);  // 0056773D ret
                }
                W32(0x8C9104u, c.edx);  // 0056773E mov [0x008C9104], edx
                c.eax = c.edx;  // 00567744 mov eax, edx
                return Ret(c);  // 00567746 ret
            }
            if (c.eax != 0) {  // 00567749 jz 0x00567759
                c.edx = R32(0x8C9158u);  // 0056774B mov edx, [0x008C9158]
                W32(c.eax, c.edx);  // 00567751 mov [eax], edx
                c.eax = R32(0x8C9158u);  // 00567753 mov eax, [0x008C9158]
                return Ret(c);  // 00567758 ret
            }
            W32(0x8C9158u, c.edx);  // 00567759 mov [0x008C9158], edx
            c.eax = c.edx;  // 0056775F mov eax, edx
            return Ret(c);  // 00567761 ret
        }
        if (c.eax != 0) {  // 00567764 jz 0x00567774
            c.ecx = R32(0x8C917Cu);  // 00567766 mov ecx, [0x008C917C]
            W32(c.eax, c.ecx);  // 0056776C mov [eax], ecx
            c.eax = R32(0x8C917Cu);  // 0056776E mov eax, [0x008C917C]
            return Ret(c);  // 00567773 ret
        }
        W32(0x8C917Cu, c.edx);  // 00567774 mov [0x008C917C], edx
        c.eax = c.edx;  // 0056777A mov eax, edx
        return Ret(c);  // 0056777C ret
    }
    if (c.ecx <= 0xA75B2BC1u) {  // 00567783 jnbe 0x00567813
        if (c.ecx != 0xA75B2BC1u) {  // 00567789 jz 0x005677F8
            if (c.ecx != 0x93ECF1DDu) {  // 00567791 jz 0x005677DD
                if (c.ecx != 0x93ECF1DEu) {  // 00567799 jz 0x005677C2
                    if (c.ecx != 0x9F299BBEu) goto loc_0056782B;  // 005677A1 jnz 0x0056782B
                    if (c.eax != 0) {  // 005677A9 jz 0x005677B9
                        c.edx = R32(0x8C9188u);  // 005677AB mov edx, [0x008C9188]
                        W32(c.eax, c.edx);  // 005677B1 mov [eax], edx
                        c.eax = R32(0x8C9188u);  // 005677B3 mov eax, [0x008C9188]
                        return Ret(c);  // 005677B8 ret
                    }
                    W32(0x8C9188u, c.edx);  // 005677B9 mov [0x008C9188], edx
                    c.eax = c.edx;  // 005677BF mov eax, edx
                    return Ret(c);  // 005677C1 ret
                }
                if (c.eax != 0) {  // 005677C4 jz 0x005677D4
                    c.ecx = R32(0x8C9164u);  // 005677C6 mov ecx, [0x008C9164]
                    W32(c.eax, c.ecx);  // 005677CC mov [eax], ecx
                    c.eax = R32(0x8C9164u);  // 005677CE mov eax, [0x008C9164]
                    return Ret(c);  // 005677D3 ret
                }
                W32(0x8C9164u, c.edx);  // 005677D4 mov [0x008C9164], edx
                c.eax = c.edx;  // 005677DA mov eax, edx
                return Ret(c);  // 005677DC ret
            }
            if (c.eax != 0) {  // 005677DF jz 0x005677EF
                c.edx = R32(0x8C9170u);  // 005677E1 mov edx, [0x008C9170]
                W32(c.eax, c.edx);  // 005677E7 mov [eax], edx
                c.eax = R32(0x8C9170u);  // 005677E9 mov eax, [0x008C9170]
                return Ret(c);  // 005677EE ret
            }
            W32(0x8C9170u, c.edx);  // 005677EF mov [0x008C9170], edx
            c.eax = c.edx;  // 005677F5 mov eax, edx
            return Ret(c);  // 005677F7 ret
        }
        if (c.eax != 0) {  // 005677FA jz 0x0056780A
            c.ecx = R32(0x8C91ACu);  // 005677FC mov ecx, [0x008C91AC]
            W32(c.eax, c.ecx);  // 00567802 mov [eax], ecx
            c.eax = R32(0x8C91ACu);  // 00567804 mov eax, [0x008C91AC]
            return Ret(c);  // 00567809 ret
        }
        W32(0x8C91ACu, c.edx);  // 0056780A mov [0x008C91AC], edx
        c.eax = c.edx;  // 00567810 mov eax, edx
        return Ret(c);  // 00567812 ret
    }
    if (c.ecx == 0xB9199ACAu) goto loc_00567864;  // 00567819 jz 0x00567864
    if (c.ecx == 0xD3E0F183u) goto loc_00567849;  // 00567821 jz 0x00567849
    if (c.ecx == 0xD68F1343u) goto loc_0056782E;  // 00567829 jz 0x0056782E
loc_0056782B:
    c.eax = 0u;  // 0056782B xor eax, eax
    return Ret(c);  // 0056782D ret
loc_0056782E:
    if (c.eax != 0) {  // 00567830 jz 0x00567840
        c.edx = R32(0x8C9140u);  // 00567832 mov edx, [0x008C9140]
        W32(c.eax, c.edx);  // 00567838 mov [eax], edx
        c.eax = R32(0x8C9140u);  // 0056783A mov eax, [0x008C9140]
        return Ret(c);  // 0056783F ret
    }
    W32(0x8C9140u, c.edx);  // 00567840 mov [0x008C9140], edx
    c.eax = c.edx;  // 00567846 mov eax, edx
    return Ret(c);  // 00567848 ret
loc_00567849:
    if (c.eax != 0) {  // 0056784B jz 0x0056785B
        c.ecx = R32(0x8C9110u);  // 0056784D mov ecx, [0x008C9110]
        W32(c.eax, c.ecx);  // 00567853 mov [eax], ecx
        c.eax = R32(0x8C9110u);  // 00567855 mov eax, [0x008C9110]
        return Ret(c);  // 0056785A ret
    }
    W32(0x8C9110u, c.edx);  // 0056785B mov [0x008C9110], edx
    c.eax = c.edx;  // 00567861 mov eax, edx
    return Ret(c);  // 00567863 ret
loc_00567864:
    if (c.eax != 0) {  // 00567866 jz 0x00567876
        c.edx = R32(0x8C911Cu);  // 00567868 mov edx, [0x008C911C]
        W32(c.eax, c.edx);  // 0056786E mov [eax], edx
        c.eax = R32(0x8C911Cu);  // 00567870 mov eax, [0x008C911C]
        return Ret(c);  // 00567875 ret
    }
    W32(0x8C911Cu, c.edx);  // 00567876 mov [0x008C911C], edx
    c.eax = c.edx;  // 0056787C mov eax, edx
    return Ret(c);  // 0056787E ret
}

// LevelScript_liberator_AnimHandle_GetSet (005678C0): (key, name, ...) the liberator anim handle lookup: the dispatcher first, then the anim table picked by key; calls Scr_Dispatch18B090, LevelScript_liberator_AnimHandles_liberator_zerstorer, LevelScript_liberator_AnimHandles_liberator_tanker, LevelScript_liberator_AnimHandles_generic_human
void LevelScript_liberator_AnimHandle_GetSet(X86Context& c) {
    Push(c, c.ebx);  // 005678C0 push ebx
    c.ebx = R32(c.esp + 0xCu);  // 005678C1 mov ebx, [esp+0x0C]
    Push(c, c.ebp);  // 005678C5 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 005678C6 mov ebp, [esp+0x0C]
    Push(c, c.esi);  // 005678CA push esi
    c.esi = R32(c.esp + 0x1Cu);  // 005678CB mov esi, [esp+0x1C]
    Push(c, c.edi);  // 005678CF push edi
    c.edi = R32(c.esp + 0x1Cu);  // 005678D0 mov edi, [esp+0x1C]
    Push(c, c.esi);  // 005678D4 push esi
    Push(c, c.edi);  // 005678D5 push edi
    Push(c, c.ebx);  // 005678D6 push ebx
    Push(c, c.ebp);  // 005678D7 push ebp
    CallAt(c, 0x00124AB0, 0x005678DD);  // 005678D8 call 0x00124AB0
    c.esp = c.esp + 0x10u;  // 005678DD add esp, 0x10
    if (c.eax != 0) {  // 005678E2 jz 0x005678EE
        c.edi = Pop(c);  // 005678E4 pop edi
        c.esi = Pop(c);  // 005678E5 pop esi
        c.ebp = Pop(c);  // 005678E6 pop ebp
        c.eax = 0x1u;  // 005678E7 mov eax, 0x01
        c.ebx = Pop(c);  // 005678EC pop ebx
        return Ret(c);  // 005678ED ret
    }
    if (c.ebp != 0x3B8FE918u) {  // 005678F4 jz 0x0056792B
        if (c.ebp != 0x46AF36D7u) {  // 005678FC jz 0x0056791C
            if (c.ebp != 0xAA74E9A2u) {  // 00567904 jz 0x0056790D
                c.edi = Pop(c);  // 00567906 pop edi
                c.esi = Pop(c);  // 00567907 pop esi
                c.ebp = Pop(c);  // 00567908 pop ebp
                c.eax = 0u;  // 00567909 xor eax, eax
                c.ebx = Pop(c);  // 0056790B pop ebx
                return Ret(c);  // 0056790C ret
            }
            c.eax = c.edi;  // 0056790D mov eax, edi
            c.edi = Pop(c);  // 0056790F pop edi
            c.edx = c.esi;  // 00567910 mov edx, esi
            c.esi = Pop(c);  // 00567912 pop esi
            c.ebp = Pop(c);  // 00567913 pop ebp
            c.ecx = c.ebx;  // 00567914 mov ecx, ebx
            c.ebx = Pop(c);  // 00567916 pop ebx
            return Jump(c, 0x00567880);  // 00567917 jmp 0x00567880
        }
        c.ecx = c.edi;  // 0056791C mov ecx, edi
        c.edi = Pop(c);  // 0056791E pop edi
        c.edx = c.esi;  // 0056791F mov edx, esi
        c.esi = Pop(c);  // 00567921 pop esi
        c.ebp = Pop(c);  // 00567922 pop ebp
        c.eax = c.ebx;  // 00567923 mov eax, ebx
        c.ebx = Pop(c);  // 00567925 pop ebx
        return Jump(c, 0x005675D0);  // 00567926 jmp 0x005675D0
    }
    c.eax = c.edi;  // 0056792B mov eax, edi
    c.edi = Pop(c);  // 0056792D pop edi
    c.edx = c.esi;  // 0056792E mov edx, esi
    c.esi = Pop(c);  // 00567930 pop esi
    c.ebp = Pop(c);  // 00567931 pop ebp
    c.ecx = c.ebx;  // 00567932 mov ecx, ebx
    c.ebx = Pop(c);  // 00567934 pop ebx
    return Jump(c, 0x00567620);  // 00567935 jmp 0x00567620
}

// LevelScript_liberator_AnimHandle_GetSet_Lookup (00567960): a piece of LevelScript_liberator_AnimHandle_GetSet (+0xA0); unless BroScr_AnimHandle_Lookup finds it, the anim table picked by key asked for the name; calls BroScr_AnimHandle_Lookup, LevelScript_liberator_AnimHandles_liberator_zerstorer, LevelScript_liberator_AnimHandles_liberator_tanker, LevelScript_liberator_AnimHandles_generic_human
void LevelScript_liberator_AnimHandle_GetSet_Lookup(X86Context& c) {
    Push(c, c.ecx);  // 00567960 push ecx
    Push(c, c.esi);  // 00567961 push esi
    c.esi = R32(c.esp + 0xCu);  // 00567962 mov esi, [esp+0x0C]
    Push(c, c.edi);  // 00567966 push edi
    c.edi = R32(c.esp + 0x14u);  // 00567967 mov edi, [esp+0x14]
    Push(c, c.edi);  // 0056796B push edi
    Push(c, c.esi);  // 0056796C push esi
    CallAt(c, 0x00124BE0, 0x00567972);  // 0056796D call 0x00124BE0
    c.esp = c.esp + 0x8u;  // 00567972 add esp, 0x08
    if (c.eax == 0) {  // 00567977 jnz 0x005679C4
        if (c.esi != 0x3B8FE918u) {  // 0056797F jz 0x005679B7
            if (c.esi != 0x46AF36D7u) {  // 00567987 jz 0x005679A6
                if (c.esi != 0xAA74E9A2u) {  // 0056798F jz 0x00567995
                    c.edi = Pop(c);  // 00567991 pop edi
                    c.esi = Pop(c);  // 00567992 pop esi
                    c.ecx = Pop(c);  // 00567993 pop ecx
                    return Ret(c);  // 00567994 ret
                }
                c.edx = 0u;  // 00567995 xor edx, edx
                c.eax = c.esp + 0x8u;  // 00567997 lea eax, [esp+0x08]
                c.ecx = c.edi;  // 0056799B mov ecx, edi
                CallAt(c, 0x00567880, 0x005679A2);  // 0056799D call 0x00567880
                c.edi = Pop(c);  // 005679A2 pop edi
                c.esi = Pop(c);  // 005679A3 pop esi
                c.ecx = Pop(c);  // 005679A4 pop ecx
                return Ret(c);  // 005679A5 ret
            }
            c.edx = 0u;  // 005679A6 xor edx, edx
            c.ecx = c.esp + 0x8u;  // 005679A8 lea ecx, [esp+0x08]
            c.eax = c.edi;  // 005679AC mov eax, edi
            CallAt(c, 0x005675D0, 0x005679B3);  // 005679AE call 0x005675D0
            c.edi = Pop(c);  // 005679B3 pop edi
            c.esi = Pop(c);  // 005679B4 pop esi
            c.ecx = Pop(c);  // 005679B5 pop ecx
            return Ret(c);  // 005679B6 ret
        }
        c.edx = 0u;  // 005679B7 xor edx, edx
        c.eax = c.esp + 0x8u;  // 005679B9 lea eax, [esp+0x08]
        c.ecx = c.edi;  // 005679BD mov ecx, edi
        CallAt(c, 0x00567620, 0x005679C4);  // 005679BF call 0x00567620
    }
    c.edi = Pop(c);  // 005679C4 pop edi
    c.esi = Pop(c);  // 005679C5 pop esi
    c.ecx = Pop(c);  // 005679C6 pop ecx
    return Ret(c);  // 005679C7 ret
}

// BroLvl_liberator_MissionFailDisobeyed (005688A0): the mission failed with LIBERATOR_MISSIONFAIL_DISOBEYED_ORDERS (0x9221A4, 0x922438); the texts LIBERATOR_MISSIONFAIL_DISOBEYED_ORDERS; calls ScriptString_FromText, ScriptString_Release; the script interface's 0x9221A4, 0x922438; an SEH frame
void BroLvl_liberator_MissionFailDisobeyed(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005688A0 push 0xFFFFFFFF
    Push(c, 0x34C0C0u);  // 005688A2 push 0x34C0C0
    c.eax = R32(c.fs_base);  // 005688A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005688AD push eax
    W32(c.fs_base, c.esp);  // 005688AE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 005688B5 push ecx
    c.eax = R32(0x921E54u);  // 005688B6 mov eax, [0x00921E54]
    if (c.eax != 0) {  // 005688BD jz 0x005688C4
        c.eax = c.eax + 0x4u;  // 005688BF add eax, 0x04
        goto loc_005688C6;  // 005688C2 jmp 0x005688C6
    }
    c.eax = 0u;  // 005688C4 xor eax, eax
loc_005688C6:
    c.eax = R32(c.eax);  // 005688C6 mov eax, [eax]
    Push(c, 0xA264707Fu);  // 005688C8 push 0xA264707F
    Push(c, c.eax);  // 005688CD push eax
    CallAt(c, R32(0x9221A4u), 0x005688D4);  // 005688CE call [0x009221A4]
    c.eax = R32(0x921E54u);  // 005688D4 mov eax, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 005688D9 add esp, 0x08
    Push(c, 0x8054D0u);  // 005688DC push 0x8054D0
    c.ecx = c.esp + 0x4u;  // 005688E1 lea ecx, [esp+0x04]
    W8(c.eax + 0xF0u, uint8_t(0x1u));  // 005688E5 mov byte ptr [eax+0xF0], 0x01
    CallAt(c, 0x0011EB50, 0x005688F1);  // 005688EC call 0x0011EB50
    c.ecx = c.esp;  // 005688F1 lea ecx, [esp]
    Push(c, c.ecx);  // 005688F4 push ecx
    W32(c.esp + 0x10u, 0x0u);  // 005688F5 mov dword ptr [esp+0x10], 0x00
    CallAt(c, R32(0x922438u), 0x00568903);  // 005688FD call [0x00922438]
    c.esp = c.esp + 0x4u;  // 00568903 add esp, 0x04
    c.ecx = c.esp;  // 00568906 lea ecx, [esp]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 00568909 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00568916);  // 00568911 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 00568916 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0056891A mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00568921 add esp, 0x10
    return Ret(c);  // 00568924 ret
}

// BroLvl_liberator_Part568D10 (00568D10): a piece of FUN_00568a10 (+0x300)
void BroLvl_liberator_Part568D10(X86Context& c) {
    c.ecx = R32(c.esp + 0x8u);  // 00568D10 mov ecx, [esp+0x08]
    if (c.ecx == R32(0x922EC0u)) {  // 00568D1A jnz 0x00568D27
        c.eax = R32(c.esp + 0x4u);  // 00568D1C mov eax, [esp+0x04]
        W32(c.eax, 0x0u);  // 00568D20 mov dword ptr [eax], 0x00
        return Ret(c);  // 00568D26 ret
    }
    if (int32_t(c.ecx) < 0) {  // 00568D29 jnl 0x00568D2D
        c.ecx = 0u - c.ecx;  // 00568D2B neg ecx
    }
    c.eax = R32(c.esp + 0x4u);  // 00568D2D mov eax, [esp+0x04]
    W32(c.eax, c.ecx);  // 00568D31 mov [eax], ecx
    return Ret(c);  // 00568D33 ret
}

// BroLvl_liberator_FlyingConvoy (00568EC0): a piece of FUN_00568e60 (+0x60); the planes Flying_Convoy_1 to 4; the texts Flying_Convoy_1, Flying_Convoy_2, Flying_Convoy_3, Flying_Convoy_4; calls ScriptString_FromText, ScriptString_Release; the script interface's 0x922188, 0x9221DC; an SEH frame
void BroLvl_liberator_FlyingConvoy(X86Context& c) {
    c.eax = R32(c.fs_base);  // 00568EC0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00568EC6 push 0xFFFFFFFF
    Push(c, 0x34C120u);  // 00568EC8 push 0x34C120
    Push(c, c.eax);  // 00568ECD push eax
    W32(c.fs_base, c.esp);  // 00568ECE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00568ED5 sub esp, 0x08
    Push(c, c.esi);  // 00568ED8 push esi
    c.esi = R32(c.esp + 0x1Cu);  // 00568ED9 mov esi, [esp+0x1C]
    Push(c, 0x6730AE8u);  // 00568EDD push 0x6730AE8
    Push(c, c.esi);  // 00568EE2 push esi
    CallAt(c, R32(0x922188u), 0x00568EE9);  // 00568EE3 call [0x00922188]
    c.eax = R32(c.esp + 0x28u);  // 00568EE9 mov eax, [esp+0x28]
    c.esp = c.esp + 0x8u;  // 00568EED add esp, 0x08
    if (c.eax > 0x3u) goto loc_00568FC9;  // 00568EF3 jnbe 0x00568FC9
    switch (R32(c.eax * 4 + 0x568FDCu)) {  // 00568EF9 jmp [eax*4+0x568FDC]
    case 0x568F00u: goto loc_00568F00;
    case 0x568F31u: goto loc_00568F31;
    case 0x568F5Fu: goto loc_00568F5F;
    case 0x568F8Du: goto loc_00568F8D;
    default: return Jump(c, R32(c.eax * 4 + 0x568FDCu));
    }
loc_00568F00:
    Push(c, 0x80555Cu);  // 00568F00 push 0x80555C
    c.ecx = c.esp + 0x20u;  // 00568F05 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00568F0E);  // 00568F09 call 0x0011EB50
    Push(c, 0x0u);  // 00568F0E push 0x00
    Push(c, 0x0u);  // 00568F10 push 0x00
    Push(c, 0x0u);  // 00568F12 push 0x00
    c.eax = c.esp + 0x28u;  // 00568F14 lea eax, [esp+0x28]
    Push(c, c.eax);  // 00568F18 push eax
    Push(c, c.esi);  // 00568F19 push esi
    W32(c.esp + 0x28u, 0x0u);  // 00568F1A mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x9221DCu), 0x00568F28);  // 00568F22 call [0x009221DC]
    c.ecx = c.esp + 0x30u;  // 00568F28 lea ecx, [esp+0x30]
    goto loc_00568FB9;  // 00568F2C jmp 0x00568FB9
loc_00568F31:
    Push(c, 0x80554Cu);  // 00568F31 push 0x80554C
    c.ecx = c.esp + 0x24u;  // 00568F36 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x00568F3F);  // 00568F3A call 0x0011EB50
    Push(c, 0x0u);  // 00568F3F push 0x00
    Push(c, 0x0u);  // 00568F41 push 0x00
    Push(c, 0x0u);  // 00568F43 push 0x00
    c.ecx = c.esp + 0x2Cu;  // 00568F45 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 00568F49 push ecx
    Push(c, c.esi);  // 00568F4A push esi
    W32(c.esp + 0x28u, 0x1u);  // 00568F4B mov dword ptr [esp+0x28], 0x01
    CallAt(c, R32(0x9221DCu), 0x00568F59);  // 00568F53 call [0x009221DC]
    c.ecx = c.esp + 0x34u;  // 00568F59 lea ecx, [esp+0x34]
    goto loc_00568FB9;  // 00568F5D jmp 0x00568FB9
loc_00568F5F:
    Push(c, 0x80553Cu);  // 00568F5F push 0x80553C
    c.ecx = c.esp + 0x8u;  // 00568F64 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00568F6D);  // 00568F68 call 0x0011EB50
    Push(c, 0x0u);  // 00568F6D push 0x00
    Push(c, 0x0u);  // 00568F6F push 0x00
    Push(c, 0x0u);  // 00568F71 push 0x00
    c.edx = c.esp + 0x10u;  // 00568F73 lea edx, [esp+0x10]
    Push(c, c.edx);  // 00568F77 push edx
    Push(c, c.esi);  // 00568F78 push esi
    W32(c.esp + 0x28u, 0x2u);  // 00568F79 mov dword ptr [esp+0x28], 0x02
    CallAt(c, R32(0x9221DCu), 0x00568F87);  // 00568F81 call [0x009221DC]
    c.ecx = c.esp + 0x18u;  // 00568F87 lea ecx, [esp+0x18]
    goto loc_00568FB9;  // 00568F8B jmp 0x00568FB9
loc_00568F8D:
    Push(c, 0x80552Cu);  // 00568F8D push 0x80552C
    c.ecx = c.esp + 0xCu;  // 00568F92 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00568F9B);  // 00568F96 call 0x0011EB50
    Push(c, 0x0u);  // 00568F9B push 0x00
    Push(c, 0x0u);  // 00568F9D push 0x00
    Push(c, 0x0u);  // 00568F9F push 0x00
    c.eax = c.esp + 0x14u;  // 00568FA1 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00568FA5 push eax
    Push(c, c.esi);  // 00568FA6 push esi
    W32(c.esp + 0x28u, 0x3u);  // 00568FA7 mov dword ptr [esp+0x28], 0x03
    CallAt(c, R32(0x9221DCu), 0x00568FB5);  // 00568FAF call [0x009221DC]
    c.ecx = c.esp + 0x1Cu;  // 00568FB5 lea ecx, [esp+0x1C]
loc_00568FB9:
    c.esp = c.esp + 0x14u;  // 00568FB9 add esp, 0x14
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 00568FBC mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00568FC9);  // 00568FC4 call 0x0011D640
loc_00568FC9:
    c.ecx = R32(c.esp + 0xCu);  // 00568FC9 mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 00568FCD mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00568FD4 pop esi
    c.esp = c.esp + 0x14u;  // 00568FD5 add esp, 0x14
    return Ret(c);  // 00568FD8 ret
}

// BroLvl_liberator_DiveSound (005691E0): the sound Liberator_Dive played (0x9221DC); the texts Liberator_Dive; calls ScriptString_FromText, ScriptString_Release; the script interface's 0x9221DC; an SEH frame
void BroLvl_liberator_DiveSound(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005691E0 push 0xFFFFFFFF
    Push(c, 0x34C132u);  // 005691E2 push 0x34C132
    c.eax = R32(c.fs_base);  // 005691E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005691ED push eax
    W32(c.fs_base, c.esp);  // 005691EE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 005691F5 push ecx
    Push(c, 0x80556Cu);  // 005691F6 push 0x80556C
    c.ecx = c.esp + 0x4u;  // 005691FB lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x00569204);  // 005691FF call 0x0011EB50
    c.eax = R32(0x921E54u);  // 00569204 mov eax, [0x00921E54]
    c.eax = R32(c.eax + 0xCD4u);  // 00569209 mov eax, [eax+0xCD4]
    Push(c, 0x0u);  // 0056920F push 0x00
    Push(c, 0x0u);  // 00569211 push 0x00
    Push(c, 0x0u);  // 00569213 push 0x00
    c.ecx = c.esp + 0xCu;  // 00569215 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00569219 push ecx
    Push(c, c.eax);  // 0056921A push eax
    W32(c.esp + 0x20u, 0x0u);  // 0056921B mov dword ptr [esp+0x20], 0x00
    CallAt(c, R32(0x9221DCu), 0x00569229);  // 00569223 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00569229 add esp, 0x14
    c.ecx = c.esp;  // 0056922C lea ecx, [esp]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 0056922F mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0056923C);  // 00569237 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 0056923C mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 00569240 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00569247 add esp, 0x10
    return Ret(c);  // 0056924A ret
}

// BroLvl_liberator_GetDirectionNodes (00569A20): the texts direction_, targetname; calls ScriptString_FromRep, ScrString_AppendInt, ScriptString_Concat, ScrString_CopyAppendInt, ScriptString_Assign, ScriptString_Release, ScriptString_FromText; the script interface's 0x92222C, 0x9221D0; an SEH frame
void BroLvl_liberator_GetDirectionNodes(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00569A20 push 0xFFFFFFFF
    Push(c, 0x34C1AAu);  // 00569A22 push 0x34C1AA
    c.eax = R32(c.fs_base);  // 00569A27 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00569A2D push eax
    W32(c.fs_base, c.esp);  // 00569A2E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 00569A35 sub esp, 0x10
    Push(c, c.esi);  // 00569A38 push esi
    Push(c, c.edi);  // 00569A39 push edi
    Push(c, 0x0u);  // 00569A3A push 0x00
    c.ecx = c.esp + 0xCu;  // 00569A3C lea ecx, [esp+0x0C]
    W32(c.esp + 0x24u, 0x0u);  // 00569A40 mov dword ptr [esp+0x24], 0x00
    CallAt(c, 0x0011D5D0, 0x00569A4D);  // 00569A48 call 0x0011D5D0
    Push(c, 0xAu);  // 00569A4D push 0x0A
    W8(c.esp + 0x24u, uint8_t(0x1u));  // 00569A4F mov byte ptr [esp+0x24], 0x01
    CallAt(c, R32(0x92222Cu), 0x00569A5A);  // 00569A54 call [0x0092222C]
    c.esi = c.eax;  // 00569A5A mov esi, eax
    c.eax = R32(c.esp + 0x34u);  // 00569A5C mov eax, [esp+0x34]
    Push(c, c.eax);  // 00569A60 push eax
    c.ecx = c.esp + 0x1Cu;  // 00569A61 lea ecx, [esp+0x1C]
    Push(c, 0x8055C4u);  // 00569A65 push 0x8055C4
    Push(c, c.ecx);  // 00569A6A push ecx
    c.esi = c.esi + 1u;  // 00569A6B inc esi
    CallAt(c, 0x0011A7D0, 0x00569A71);  // 00569A6C call 0x0011A7D0
    c.edx = c.esp + 0x44u;  // 00569A71 lea edx, [esp+0x44]
    Push(c, c.edx);  // 00569A75 push edx
    Push(c, c.eax);  // 00569A76 push eax
    c.eax = c.esp + 0x28u;  // 00569A77 lea eax, [esp+0x28]
    Push(c, c.eax);  // 00569A7B push eax
    W8(c.esp + 0x3Cu, uint8_t(0x2u));  // 00569A7C mov byte ptr [esp+0x3C], 0x02
    CallAt(c, 0x0011E340, 0x00569A86);  // 00569A81 call 0x0011E340
    Push(c, c.esi);  // 00569A86 push esi
    Push(c, c.eax);  // 00569A87 push eax
    c.ecx = c.esp + 0x30u;  // 00569A88 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 00569A8C push ecx
    W8(c.esp + 0x48u, uint8_t(0x3u));  // 00569A8D mov byte ptr [esp+0x48], 0x03
    CallAt(c, 0x0011B1C0, 0x00569A97);  // 00569A92 call 0x0011B1C0
    c.esp = c.esp + 0x28u;  // 00569A97 add esp, 0x28
    Push(c, c.eax);  // 00569A9A push eax
    c.ecx = c.esp + 0xCu;  // 00569A9B lea ecx, [esp+0x0C]
    W8(c.esp + 0x24u, uint8_t(0x4u));  // 00569A9F mov byte ptr [esp+0x24], 0x04
    CallAt(c, 0x0011D600, 0x00569AA9);  // 00569AA4 call 0x0011D600
    c.ecx = c.esp + 0xCu;  // 00569AA9 lea ecx, [esp+0x0C]
    W8(c.esp + 0x20u, uint8_t(0x3u));  // 00569AAD mov byte ptr [esp+0x20], 0x03
    CallAt(c, 0x0011D640, 0x00569AB7);  // 00569AB2 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00569AB7 lea ecx, [esp+0x10]
    W8(c.esp + 0x20u, uint8_t(0x2u));  // 00569ABB mov byte ptr [esp+0x20], 0x02
    CallAt(c, 0x0011D640, 0x00569AC5);  // 00569AC0 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00569AC5 lea ecx, [esp+0x14]
    W8(c.esp + 0x20u, uint8_t(0x1u));  // 00569AC9 mov byte ptr [esp+0x20], 0x01
    CallAt(c, 0x0011D640, 0x00569AD3);  // 00569ACE call 0x0011D640
    Push(c, 0x82DDA8u);  // 00569AD3 push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 00569AD8 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00569AE1);  // 00569ADC call 0x0011EB50
    Push(c, 0x0u);  // 00569AE1 push 0x00
    Push(c, 0x0u);  // 00569AE3 push 0x00
    c.edx = c.esp + 0x14u;  // 00569AE5 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00569AE9 push edx
    c.eax = c.esp + 0x14u;  // 00569AEA lea eax, [esp+0x14]
    Push(c, c.eax);  // 00569AEE push eax
    W8(c.esp + 0x30u, uint8_t(0x5u));  // 00569AEF mov byte ptr [esp+0x30], 0x05
    CallAt(c, R32(0x9221D0u), 0x00569AFA);  // 00569AF4 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 00569AFA add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 00569AFD lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 00569B01 mov esi, eax
    W8(c.esp + 0x20u, uint8_t(0x1u));  // 00569B03 mov byte ptr [esp+0x20], 0x01
    CallAt(c, 0x0011D640, 0x00569B0D);  // 00569B08 call 0x0011D640
    c.edi = R32(c.esp + 0x28u);  // 00569B0D mov edi, [esp+0x28]
    c.ecx = c.esp + 0x8u;  // 00569B11 lea ecx, [esp+0x08]
    W32(c.edi, c.esi);  // 00569B15 mov [edi], esi
    W8(c.esp + 0x20u, uint8_t(0x0u));  // 00569B17 mov byte ptr [esp+0x20], 0x00
    CallAt(c, 0x0011D640, 0x00569B21);  // 00569B1C call 0x0011D640
    c.ecx = c.esp + 0x34u;  // 00569B21 lea ecx, [esp+0x34]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 00569B25 mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00569B32);  // 00569B2D call 0x0011D640
    c.ecx = R32(c.esp + 0x18u);  // 00569B32 mov ecx, [esp+0x18]
    c.eax = c.edi;  // 00569B36 mov eax, edi
    c.edi = Pop(c);  // 00569B38 pop edi
    c.esi = Pop(c);  // 00569B39 pop esi
    W32(c.fs_base, c.ecx);  // 00569B3A mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 00569B41 add esp, 0x1C
    return Ret(c);  // 00569B44 ret
}

// ScrField_h226a4d8b_LIBEATOR (0056ADA0): the entity's key table field 0x226A4D8B set to a vector; calls ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_SetVector
void ScrField_h226a4d8b_LIBEATOR(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0056ADA0 mov eax, [esp+0x04]
    c.esp = c.esp - 0xCu;  // 0056ADA4 sub esp, 0x0C
    Push(c, c.esi);  // 0056ADA7 push esi
    Push(c, c.eax);  // 0056ADA8 push eax
    CallAt(c, 0x0011DB20, 0x0056ADAE);  // 0056ADA9 call 0x0011DB20
    c.esi = c.eax;  // 0056ADAE mov esi, eax
    c.esp = c.esp + 0x4u;  // 0056ADB0 add esp, 0x04
    if (c.esi == 0) {  // 0056ADB5 jnz 0x0056ADBC
        c.esi = 0x922E94u;  // 0056ADB7 mov esi, 0x922E94
    }
    Push(c, 0x226A4D8Bu);  // 0056ADBC push 0x226A4D8B
    c.ecx = c.esi;  // 0056ADC1 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0056ADC8);  // 0056ADC3 call 0x0011DB70
    if (c.eax == 0) {  // 0056ADCA jnz 0x0056ADF7
        LoadSS(c, 0, R32(0x922EB8u));  // 0056ADCC movss xmm0, dword ptr [0x00922EB8]
        c.ecx = c.esp + 0x4u;  // 0056ADD4 lea ecx, [esp+0x04]
        Push(c, c.ecx);  // 0056ADD8 push ecx
        Push(c, 0x226A4D8Bu);  // 0056ADD9 push 0x226A4D8B
        c.ecx = c.esi;  // 0056ADDE mov ecx, esi
        W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0056ADE0 movss [esp+0x0C], xmm0
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0056ADE6 movss [esp+0x10], xmm0
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0056ADEC movss [esp+0x14], xmm0
        CallAt(c, 0x005B41B0, 0x0056ADF7);  // 0056ADF2 call 0x005B41B0
    }
    c.eax = R32(c.eax);  // 0056ADF7 mov eax, [eax]
    c.esi = Pop(c);  // 0056ADF9 pop esi
    c.esp = c.esp + 0xCu;  // 0056ADFA add esp, 0x0C
    return Ret(c);  // 0056ADFD ret
}

// ScrField_h6229c1e2_Set_LIBEATOR (0056BBB0): a piece of ScrField_h6229c1e2_IsDefined_LIBEATOR (+0x50); the entity's key table field 0x6229C1E2 set; calls ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set
void ScrField_h6229c1e2_Set_LIBEATOR(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0056BBB0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0056BBB4 push esi
    Push(c, c.eax);  // 0056BBB5 push eax
    CallAt(c, 0x0011DB20, 0x0056BBBB);  // 0056BBB6 call 0x0011DB20
    c.esi = c.eax;  // 0056BBBB mov esi, eax
    c.esp = c.esp + 0x4u;  // 0056BBBD add esp, 0x04
    if (c.esi == 0) {  // 0056BBC2 jnz 0x0056BBC9
        c.esi = 0x922E94u;  // 0056BBC4 mov esi, 0x922E94
    }
    Push(c, 0xC44u);  // 0056BBC9 push 0xC44
    c.ecx = c.esi;  // 0056BBCE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0056BBD5);  // 0056BBD0 call 0x0011DB70
    if (c.eax == 0) {  // 0056BBD7 jnz 0x0056BBEB
        c.eax = R32(0x922EC0u);  // 0056BBD9 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0056BBDE push eax
        Push(c, 0xC44u);  // 0056BBDF push 0xC44
        c.ecx = c.esi;  // 0056BBE4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0056BBEB);  // 0056BBE6 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0056BBEB pop esi
    return Ret(c);  // 0056BBEC ret
}

// ScrField_h00000c44_IsDefined_LIBEATOR (0056BBF0): calls ScrIface_Jump9E8, ScriptKeyTable_Find; the script interface's 0x922214
void ScrField_h00000c44_IsDefined_LIBEATOR(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.edi);  // 0056BBF0 push edi
    c.edi = R32(c.esp + 0x8u);  // 0056BBF1 mov edi, [esp+0x08]
    Push(c, c.edi);  // 0056BBF5 push edi
    CallAt(c, R32(0x922214u), 0x0056BBFC);  // 0056BBF6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0056BBFC add esp, 0x04
    if (c.eax != 0) {  // 0056BC01 jz 0x0056BC10
        Push(c, c.edi);  // 0056BC03 push edi
        CallAt(c, 0x0011DB20, 0x0056BC09);  // 0056BC04 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0056BC09 add esp, 0x04
        if (c.eax != 0) goto loc_0056BC17;  // 0056BC0E jnz 0x0056BC17
    }
    W8(c.esi, uint8_t(0x0u));  // 0056BC10 mov byte ptr [esi], 0x00
    c.eax = c.esi;  // 0056BC13 mov eax, esi
    c.edi = Pop(c);  // 0056BC15 pop edi
    return Ret(c);  // 0056BC16 ret
loc_0056BC17:
    Push(c, 0xC44u);  // 0056BC17 push 0xC44
    c.ecx = c.eax;  // 0056BC1C mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0056BC23);  // 0056BC1E call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 0056BC25 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0056BC2B jz 0x0056BC3A
        c.eax = R32(c.eax);  // 0056BC2D mov eax, [eax]
        SetLow8(c.eax, (c.eax != c.ecx) ? 1u : 0u);  // 0056BC31 setnz al
        W8(c.esi, uint8_t((c.eax & 0xFF)));  // 0056BC34 mov byte ptr [esi], al
        c.eax = c.esi;  // 0056BC36 mov eax, esi
        c.edi = Pop(c);  // 0056BC38 pop edi
        return Ret(c);  // 0056BC39 ret
    }
    c.eax = c.ecx;  // 0056BC3A mov eax, ecx
    SetLow8(c.eax, (c.eax != c.ecx) ? 1u : 0u);  // 0056BC3E setnz al
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 0056BC41 mov byte ptr [esi], al
    c.eax = c.esi;  // 0056BC43 mov eax, esi
    c.edi = Pop(c);  // 0056BC45 pop edi
    return Ret(c);  // 0056BC46 ret
}

// BroLvl_liberator_CheckNoLock (0056C7F0): the texts LIBERATOR_NOLOCK in effect!, no use, use allowed; calls ScrCall_SendGameMessageBoldCStr_LIBEATOR; the script interface's 0x92281C; a loop
void BroLvl_liberator_CheckNoLock(X86Context& c) {
    c.ecx = R32(0x921E54u);  // 0056C7F0 mov ecx, [0x00921E54]
    if (R32(c.ecx + 0x970u) != 0x1u) goto loc_0056C80D;  // 0056C7FD jnz 0x0056C80D
    Push(c, 0x8055F4u);  // 0056C7FF push 0x8055F4
    CallAt(c, 0x005B45B0, 0x0056C809);  // 0056C804 call 0x005B45B0
    c.esp = c.esp + 0x4u;  // 0056C809 add esp, 0x04
loc_0056C80C:
    return Ret(c);  // 0056C80C ret
loc_0056C80D:
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x8u)));  // 0056C80D mov al, byte ptr [esp+0x08]
    if ((c.eax & 0xFF) == 0) {  // 0056C813 jnz 0x0056C843
        SetLow8(c.eax, uint32_t(R8(c.ecx + 0xB68u)));  // 0056C815 mov al, byte ptr [ecx+0xB68]
        if ((c.eax & 0xFF) != 0) {  // 0056C81D jz 0x0056C82C
            Push(c, 0x8055ECu);  // 0056C81F push 0x8055EC
            CallAt(c, 0x005B45B0, 0x0056C829);  // 0056C824 call 0x005B45B0
            c.esp = c.esp + 0x4u;  // 0056C829 add esp, 0x04
        }
        c.eax = R32(0x921E68u);  // 0056C82C mov eax, [0x00921E68]
        W32(c.esp + 0x8u, 0x0u);  // 0056C831 mov dword ptr [esp+0x08], 0x00
        W32(c.esp + 0x4u, c.eax);  // 0056C839 mov [esp+0x04], eax
        return Jump(c, R32(0x92281Cu));  // 0056C83D jmp [0x0092281C]
    }
    if ((c.eax & 0xFF) != 0x1u) goto loc_0056C80C;  // 0056C845 jnz 0x0056C80C
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0xB68u)));  // 0056C847 mov al, byte ptr [ecx+0xB68]
    if ((c.eax & 0xFF) != 0) {  // 0056C84F jz 0x0056C85E
        Push(c, 0x8055E0u);  // 0056C851 push 0x8055E0
        CallAt(c, 0x005B45B0, 0x0056C85B);  // 0056C856 call 0x005B45B0
        c.esp = c.esp + 0x4u;  // 0056C85B add esp, 0x04
    }
    c.ecx = R32(0x921E68u);  // 0056C85E mov ecx, [0x00921E68]
    W32(c.esp + 0x8u, 0x1u);  // 0056C864 mov dword ptr [esp+0x08], 0x01
    W32(c.esp + 0x4u, c.ecx);  // 0056C86C mov [esp+0x04], ecx
    return Jump(c, R32(0x92281Cu));  // 0056C870 jmp [0x0092281C]
}

// BroLvl_liberator_ShipWakes (0056CD50): the texts wake_boat_destroyer, wake_boat_tanker, zerstorer; calls ScriptString_FromText, ScrHandle_GetString2B50, ScriptString_Equals, ScriptString_Release, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set; the script interface's 0x9221DC; an SEH frame
void BroLvl_liberator_ShipWakes(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0056CD50 push 0xFFFFFFFF
    Push(c, 0x34C1F0u);  // 0056CD52 push 0x34C1F0
    c.eax = R32(c.fs_base);  // 0056CD57 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0056CD5D push eax
    W32(c.fs_base, c.esp);  // 0056CD5E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0056CD65 sub esp, 0x0C
    Push(c, c.ebx);  // 0056CD68 push ebx
    Push(c, c.esi);  // 0056CD69 push esi
    Push(c, c.edi);  // 0056CD6A push edi
    Push(c, 0x805648u);  // 0056CD6B push 0x805648
    c.ecx = c.esp + 0x14u;  // 0056CD70 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0056CD79);  // 0056CD74 call 0x0011EB50
    Push(c, 0x805634u);  // 0056CD79 push 0x805634
    c.ecx = c.esp + 0x10u;  // 0056CD7E lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, 0x0u);  // 0056CD82 mov dword ptr [esp+0x24], 0x00
    CallAt(c, 0x0011EB50, 0x0056CD8F);  // 0056CD8A call 0x0011EB50
    c.eax = c.esp + 0x14u;  // 0056CD8F lea eax, [esp+0x14]
    Push(c, c.eax);  // 0056CD93 push eax
    c.ecx = c.esp + 0x30u;  // 0056CD94 lea ecx, [esp+0x30]
    W8(c.esp + 0x24u, uint8_t(0x1u));  // 0056CD98 mov byte ptr [esp+0x24], 0x01
    CallAt(c, 0x00119EF0, 0x0056CDA2);  // 0056CD9D call 0x00119EF0
    Push(c, 0x805628u);  // 0056CDA2 push 0x805628
    Push(c, c.eax);  // 0056CDA7 push eax
    W8(c.esp + 0x28u, uint8_t(0x2u));  // 0056CDA8 mov byte ptr [esp+0x28], 0x02
    CallAt(c, 0x0011D7C0, 0x0056CDB2);  // 0056CDAD call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0056CDB2 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0056CDB5 lea ecx, [esp+0x14]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0056CDB9 mov bl, al
    W8(c.esp + 0x20u, uint8_t(0x1u));  // 0056CDBB mov byte ptr [esp+0x20], 0x01
    CallAt(c, 0x0011D640, 0x0056CDC5);  // 0056CDC0 call 0x0011D640
    ua = (c.ebx & 0xFF);
    c.ebx = R32(c.esp + 0x2Cu);  // 0056CDC7 mov ebx, [esp+0x2C]
    Push(c, c.ebx);  // 0056CDCB push ebx
    if (ua != 0) {  // 0056CDCC jz 0x0056CE14
        CallAt(c, 0x0011DB20, 0x0056CDD3);  // 0056CDCE call 0x0011DB20
        c.edi = c.eax;  // 0056CDD3 mov edi, eax
        c.esp = c.esp + 0x4u;  // 0056CDD5 add esp, 0x04
        if (c.edi == 0) {  // 0056CDDA jnz 0x0056CDE1
            c.edi = 0x922E94u;  // 0056CDDC mov edi, 0x922E94
        }
        Push(c, 0x3768B8u);  // 0056CDE1 push 0x3768B8
        c.ecx = c.edi;  // 0056CDE6 mov ecx, edi
        CallAt(c, 0x0011DB70, 0x0056CDED);  // 0056CDE8 call 0x0011DB70
        c.esi = c.eax;  // 0056CDED mov esi, eax
        if (c.esi == 0) {  // 0056CDF1 jnz 0x0056CE07
            c.eax = R32(0x922EC0u);  // 0056CDF3 mov eax, [0x00922EC0]
            Push(c, c.eax);  // 0056CDF8 push eax
            Push(c, 0x3768B8u);  // 0056CDF9 push 0x3768B8
            c.ecx = c.edi;  // 0056CDFE mov ecx, edi
            CallAt(c, 0x0011EA10, 0x0056CE05);  // 0056CE00 call 0x0011EA10
            c.esi = c.eax;  // 0056CE05 mov esi, eax
        }
        Push(c, 0x0u);  // 0056CE07 push 0x00
        Push(c, 0x0u);  // 0056CE09 push 0x00
        Push(c, 0x0u);  // 0056CE0B push 0x00
        c.ecx = c.esp + 0x1Cu;  // 0056CE0D lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 0056CE11 push ecx
        goto loc_0056CE58;  // 0056CE12 jmp 0x0056CE58
    }
    CallAt(c, 0x0011DB20, 0x0056CE19);  // 0056CE14 call 0x0011DB20
    c.edi = c.eax;  // 0056CE19 mov edi, eax
    c.esp = c.esp + 0x4u;  // 0056CE1B add esp, 0x04
    if (c.edi == 0) {  // 0056CE20 jnz 0x0056CE27
        c.edi = 0x922E94u;  // 0056CE22 mov edi, 0x922E94
    }
    Push(c, 0x3768B8u);  // 0056CE27 push 0x3768B8
    c.ecx = c.edi;  // 0056CE2C mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0056CE33);  // 0056CE2E call 0x0011DB70
    c.esi = c.eax;  // 0056CE33 mov esi, eax
    if (c.esi == 0) {  // 0056CE37 jnz 0x0056CE4D
        c.eax = R32(0x922EC0u);  // 0056CE39 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0056CE3E push eax
        Push(c, 0x3768B8u);  // 0056CE3F push 0x3768B8
        c.ecx = c.edi;  // 0056CE44 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0056CE4B);  // 0056CE46 call 0x0011EA10
        c.esi = c.eax;  // 0056CE4B mov esi, eax
    }
    Push(c, 0x0u);  // 0056CE4D push 0x00
    Push(c, 0x0u);  // 0056CE4F push 0x00
    Push(c, 0x0u);  // 0056CE51 push 0x00
    c.edx = c.esp + 0x18u;  // 0056CE53 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0056CE57 push edx
loc_0056CE58:
    Push(c, c.ebx);  // 0056CE58 push ebx
    CallAt(c, R32(0x9221DCu), 0x0056CE5F);  // 0056CE59 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0056CE5F add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0056CE62 lea ecx, [esp+0x0C]
    W32(c.esi, c.eax);  // 0056CE66 mov [esi], eax
    W8(c.esp + 0x20u, uint8_t(0x0u));  // 0056CE68 mov byte ptr [esp+0x20], 0x00
    CallAt(c, 0x0011D640, 0x0056CE72);  // 0056CE6D call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0056CE72 lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 0056CE76 mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0056CE83);  // 0056CE7E call 0x0011D640
    c.ecx = R32(c.esp + 0x18u);  // 0056CE83 mov ecx, [esp+0x18]
    c.edi = Pop(c);  // 0056CE87 pop edi
    c.esi = Pop(c);  // 0056CE88 pop esi
    W32(c.fs_base, c.ecx);  // 0056CE89 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0056CE90 pop ebx
    c.esp = c.esp + 0x18u;  // 0056CE91 add esp, 0x18
    return Ret(c);  // 0056CE94 ret
}

// BroLvl_liberator_ShipSmoke (0056D790): the texts tag_ship_smoke, script_origin, smk_stack_ship_a, zerstorer, tag_ship_smoke02; calls ScriptString_FromText, ScriptString_Release, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, ScrHandle_GetString2B50, ScriptString_Equals; the script interface's 0x92261C, 0x9222F0, 0x9224FC, 0x9221DC; an SEH frame
void BroLvl_liberator_ShipSmoke(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0056D790 push 0xFFFFFFFF
    Push(c, 0x34C2ADu);  // 0056D792 push 0x34C2AD
    c.eax = R32(c.fs_base);  // 0056D797 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0056D79D push eax
    W32(c.fs_base, c.esp);  // 0056D79E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 0056D7A5 sub esp, 0x20
    Push(c, c.ebx);  // 0056D7A8 push ebx
    Push(c, c.ebp);  // 0056D7A9 push ebp
    Push(c, c.esi);  // 0056D7AA push esi
    Push(c, c.edi);  // 0056D7AB push edi
    Push(c, 0x8056BCu);  // 0056D7AC push 0x8056BC
    c.ecx = c.esp + 0x14u;  // 0056D7B1 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0056D7BA);  // 0056D7B5 call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 0056D7BA movss xmm0, dword ptr [0x00922EB8]
    c.esi = R32(c.esp + 0x40u);  // 0056D7C2 mov esi, [esp+0x40]
    c.eax = c.esp + 0x10u;  // 0056D7C6 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0056D7CA push eax
    c.ecx = c.esp + 0x1Cu;  // 0056D7CB lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0056D7CF push ecx
    Push(c, c.esi);  // 0056D7D0 push esi
    W32(c.esp + 0x44u, 0x0u);  // 0056D7D1 mov dword ptr [esp+0x44], 0x00
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0056D7D9 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0056D7DF movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0056D7E5 movss [esp+0x2C], xmm0
    CallAt(c, R32(0x92261Cu), 0x0056D7F1);  // 0056D7EB call [0x0092261C]
    c.ecx = R32(c.esp + 0x2Cu);  // 0056D7F1 mov ecx, [esp+0x2C]
    c.edx = R32(c.esp + 0x24u);  // 0056D7F5 mov edx, [esp+0x24]
    c.eax = R32(c.esp + 0x28u);  // 0056D7F9 mov eax, [esp+0x28]
    W32(c.esp + 0x38u, c.ecx);  // 0056D7FD mov [esp+0x38], ecx
    c.edi = c.edi | 0xFFFFFFFFu;  // 0056D801 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0xCu;  // 0056D804 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 0056D807 lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, c.edx);  // 0056D80B mov [esp+0x24], edx
    W32(c.esp + 0x28u, c.eax);  // 0056D80F mov [esp+0x28], eax
    W32(c.esp + 0x38u, c.edi);  // 0056D813 mov [esp+0x38], edi
    CallAt(c, 0x0011D640, 0x0056D81C);  // 0056D817 call 0x0011D640
    Push(c, 0x83AB88u);  // 0056D81C push 0x83AB88
    c.ecx = c.esp + 0x14u;  // 0056D821 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0056D82A);  // 0056D825 call 0x0011EB50
    Push(c, 0x0u);  // 0056D82A push 0x00
    c.edx = c.esp + 0x28u;  // 0056D82C lea edx, [esp+0x28]
    Push(c, c.edx);  // 0056D830 push edx
    Push(c, c.eax);  // 0056D831 push eax
    W32(c.esp + 0x44u, 0x1u);  // 0056D832 mov dword ptr [esp+0x44], 0x01
    CallAt(c, R32(0x9222F0u), 0x0056D840);  // 0056D83A call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 0056D840 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 0056D843 lea ecx, [esp+0x10]
    c.ebx = c.eax;  // 0056D847 mov ebx, eax
    W32(c.esp + 0x38u, c.edi);  // 0056D849 mov [esp+0x38], edi
    CallAt(c, 0x0011D640, 0x0056D852);  // 0056D84D call 0x0011D640
    Push(c, c.esi);  // 0056D852 push esi
    Push(c, c.ebx);  // 0056D853 push ebx
    CallAt(c, R32(0x9224FCu), 0x0056D85A);  // 0056D854 call [0x009224FC]
    c.esp = c.esp + 0x8u;  // 0056D85A add esp, 0x08
    Push(c, 0x8056A8u);  // 0056D85D push 0x8056A8
    c.ecx = c.esp + 0x14u;  // 0056D862 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0056D86B);  // 0056D866 call 0x0011EB50
    Push(c, c.esi);  // 0056D86B push esi
    W32(c.esp + 0x3Cu, 0x2u);  // 0056D86C mov dword ptr [esp+0x3C], 0x02
    CallAt(c, 0x0011DB20, 0x0056D879);  // 0056D874 call 0x0011DB20
    c.edi = c.eax;  // 0056D879 mov edi, eax
    c.esp = c.esp + 0x4u;  // 0056D87B add esp, 0x04
    if (c.edi == 0) {  // 0056D880 jnz 0x0056D887
        c.edi = 0x922E94u;  // 0056D882 mov edi, 0x922E94
    }
    Push(c, 0x6ED1731u);  // 0056D887 push 0x6ED1731
    c.ecx = c.edi;  // 0056D88C mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0056D893);  // 0056D88E call 0x0011DB70
    c.ebp = c.eax;  // 0056D893 mov ebp, eax
    if (c.ebp == 0) {  // 0056D897 jnz 0x0056D8AD
        c.eax = R32(0x922EC0u);  // 0056D899 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0056D89E push eax
        Push(c, 0x6ED1731u);  // 0056D89F push 0x6ED1731
        c.ecx = c.edi;  // 0056D8A4 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0056D8AB);  // 0056D8A6 call 0x0011EA10
        c.ebp = c.eax;  // 0056D8AB mov ebp, eax
    }
    Push(c, 0x0u);  // 0056D8AD push 0x00
    Push(c, 0x0u);  // 0056D8AF push 0x00
    Push(c, 0x0u);  // 0056D8B1 push 0x00
    c.eax = c.esp + 0x1Cu;  // 0056D8B3 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0056D8B7 push eax
    Push(c, c.ebx);  // 0056D8B8 push ebx
    CallAt(c, R32(0x9221DCu), 0x0056D8BF);  // 0056D8B9 call [0x009221DC]
    W32(c.ebp, c.eax);  // 0056D8BF mov [ebp], eax
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 0056D8C2 or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 0056D8C5 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0056D8C8 lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.ebp);  // 0056D8CC mov [esp+0x38], ebp
    CallAt(c, 0x0011D640, 0x0056D8D5);  // 0056D8D0 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0056D8D5 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0056D8D9 push ecx
    c.ecx = c.esp + 0x44u;  // 0056D8DA lea ecx, [esp+0x44]
    CallAt(c, 0x00119EF0, 0x0056D8E3);  // 0056D8DE call 0x00119EF0
    Push(c, 0x805628u);  // 0056D8E3 push 0x805628
    Push(c, c.eax);  // 0056D8E8 push eax
    W32(c.esp + 0x40u, 0x3u);  // 0056D8E9 mov dword ptr [esp+0x40], 0x03
    CallAt(c, 0x0011D7C0, 0x0056D8F6);  // 0056D8F1 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0056D8F6 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0056D8F9 lea ecx, [esp+0x10]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0056D8FD mov bl, al
    W32(c.esp + 0x38u, c.ebp);  // 0056D8FF mov [esp+0x38], ebp
    CallAt(c, 0x0011D640, 0x0056D908);  // 0056D903 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 0056D90A jz 0x0056DA16
        Push(c, 0x805694u);  // 0056D910 push 0x805694
        c.ecx = c.esp + 0x44u;  // 0056D915 lea ecx, [esp+0x44]
        CallAt(c, 0x0011EB50, 0x0056D91E);  // 0056D919 call 0x0011EB50
        LoadSS(c, 0, R32(0x922EB8u));  // 0056D91E movss xmm0, dword ptr [0x00922EB8]
        c.edx = c.esp + 0x40u;  // 0056D926 lea edx, [esp+0x40]
        Push(c, c.edx);  // 0056D92A push edx
        c.eax = c.esp + 0x1Cu;  // 0056D92B lea eax, [esp+0x1C]
        Push(c, c.eax);  // 0056D92F push eax
        Push(c, c.esi);  // 0056D930 push esi
        W32(c.esp + 0x44u, 0x4u);  // 0056D931 mov dword ptr [esp+0x44], 0x04
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0056D939 movss [esp+0x24], xmm0
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0056D93F movss [esp+0x28], xmm0
        W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0056D945 movss [esp+0x2C], xmm0
        CallAt(c, R32(0x92261Cu), 0x0056D951);  // 0056D94B call [0x0092261C]
        c.esp = c.esp + 0xCu;  // 0056D951 add esp, 0x0C
        c.ecx = c.esp + 0x40u;  // 0056D954 lea ecx, [esp+0x40]
        W32(c.esp + 0x38u, c.ebp);  // 0056D958 mov [esp+0x38], ebp
        CallAt(c, 0x0011D640, 0x0056D961);  // 0056D95C call 0x0011D640
        Push(c, 0x83AB88u);  // 0056D961 push 0x83AB88
        c.ecx = c.esp + 0x44u;  // 0056D966 lea ecx, [esp+0x44]
        CallAt(c, 0x0011EB50, 0x0056D96F);  // 0056D96A call 0x0011EB50
        Push(c, 0x0u);  // 0056D96F push 0x00
        c.ecx = c.esp + 0x28u;  // 0056D971 lea ecx, [esp+0x28]
        Push(c, c.ecx);  // 0056D975 push ecx
        Push(c, c.eax);  // 0056D976 push eax
        W32(c.esp + 0x44u, 0x5u);  // 0056D977 mov dword ptr [esp+0x44], 0x05
        CallAt(c, R32(0x9222F0u), 0x0056D985);  // 0056D97F call [0x009222F0]
        c.esp = c.esp + 0xCu;  // 0056D985 add esp, 0x0C
        c.ecx = c.esp + 0x40u;  // 0056D988 lea ecx, [esp+0x40]
        c.ebx = c.eax;  // 0056D98C mov ebx, eax
        W32(c.esp + 0x38u, c.ebp);  // 0056D98E mov [esp+0x38], ebp
        CallAt(c, 0x0011D640, 0x0056D997);  // 0056D992 call 0x0011D640
        Push(c, c.esi);  // 0056D997 push esi
        Push(c, c.ebx);  // 0056D998 push ebx
        CallAt(c, R32(0x9224FCu), 0x0056D99F);  // 0056D999 call [0x009224FC]
        c.esp = c.esp + 0x8u;  // 0056D99F add esp, 0x08
        Push(c, 0x8056A8u);  // 0056D9A2 push 0x8056A8
        c.ecx = c.esp + 0x18u;  // 0056D9A7 lea ecx, [esp+0x18]
        CallAt(c, 0x0011EB50, 0x0056D9B0);  // 0056D9AB call 0x0011EB50
        Push(c, c.esi);  // 0056D9B0 push esi
        W32(c.esp + 0x3Cu, 0x6u);  // 0056D9B1 mov dword ptr [esp+0x3C], 0x06
        CallAt(c, 0x0011DB20, 0x0056D9BE);  // 0056D9B9 call 0x0011DB20
        c.esi = c.eax;  // 0056D9BE mov esi, eax
        c.esp = c.esp + 0x4u;  // 0056D9C0 add esp, 0x04
        if (c.esi == 0) {  // 0056D9C5 jnz 0x0056D9CC
            c.esi = 0x922E94u;  // 0056D9C7 mov esi, 0x922E94
        }
        Push(c, 0x6ED1732u);  // 0056D9CC push 0x6ED1732
        c.ecx = c.esi;  // 0056D9D1 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x0056D9D8);  // 0056D9D3 call 0x0011DB70
        c.edi = c.eax;  // 0056D9D8 mov edi, eax
        if (c.edi == 0) {  // 0056D9DC jnz 0x0056D9F2
            c.eax = R32(0x922EC0u);  // 0056D9DE mov eax, [0x00922EC0]
            Push(c, c.eax);  // 0056D9E3 push eax
            Push(c, 0x6ED1732u);  // 0056D9E4 push 0x6ED1732
            c.ecx = c.esi;  // 0056D9E9 mov ecx, esi
            CallAt(c, 0x0011EA10, 0x0056D9F0);  // 0056D9EB call 0x0011EA10
            c.edi = c.eax;  // 0056D9F0 mov edi, eax
        }
        Push(c, 0x0u);  // 0056D9F2 push 0x00
        Push(c, 0x0u);  // 0056D9F4 push 0x00
        Push(c, 0x0u);  // 0056D9F6 push 0x00
        c.edx = c.esp + 0x20u;  // 0056D9F8 lea edx, [esp+0x20]
        Push(c, c.edx);  // 0056D9FC push edx
        Push(c, c.ebx);  // 0056D9FD push ebx
        CallAt(c, R32(0x9221DCu), 0x0056DA04);  // 0056D9FE call [0x009221DC]
        c.esp = c.esp + 0x14u;  // 0056DA04 add esp, 0x14
        c.ecx = c.esp + 0x14u;  // 0056DA07 lea ecx, [esp+0x14]
        W32(c.edi, c.eax);  // 0056DA0B mov [edi], eax
        W32(c.esp + 0x38u, c.ebp);  // 0056DA0D mov [esp+0x38], ebp
        CallAt(c, 0x0011D640, 0x0056DA16);  // 0056DA11 call 0x0011D640
    }
    c.ecx = R32(c.esp + 0x30u);  // 0056DA16 mov ecx, [esp+0x30]
    c.edi = Pop(c);  // 0056DA1A pop edi
    c.esi = Pop(c);  // 0056DA1B pop esi
    c.ebp = Pop(c);  // 0056DA1C pop ebp
    W32(c.fs_base, c.ecx);  // 0056DA1D mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0056DA24 pop ebx
    c.esp = c.esp + 0x2Cu;  // 0056DA25 add esp, 0x2C
    return Ret(c);  // 0056DA28 ret
}

// BroLvl_liberator_SetBomberKeyFields (0056DA30): the bomber's key table fields 0x003768B8, 0x06ED1731, 0x06ED1732 checked and set; calls ScrField_003768B8_IsDefined_LIBEATOR, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, ScrField_06ED1731_IsDefined_LIBEATOR, ScrField_06ED1732_IsDefined_LIBEATOR; the script interface's 0x9221F4
void BroLvl_liberator_SetBomberKeyFields(X86Context& c) {
    Push(c, c.esi);  // 0056DA30 push esi
    Push(c, c.edi);  // 0056DA31 push edi
    c.edi = R32(c.esp + 0x10u);  // 0056DA32 mov edi, [esp+0x10]
    Push(c, c.ecx);  // 0056DA36 push ecx
    c.eax = c.esp;  // 0056DA37 mov eax, esp
    c.esi = c.esp + 0x14u;  // 0056DA39 lea esi, [esp+0x14]
    W32(c.eax, c.edi);  // 0056DA3D mov [eax], edi
    CallAt(c, 0x0056AE40, 0x0056DA44);  // 0056DA3F call 0x0056AE40
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0056DA44 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0056DA46 add esp, 0x04
    if ((c.ecx & 0xFF) != 0) {  // 0056DA4B jz 0x0056DA8F
        Push(c, c.edi);  // 0056DA4D push edi
        CallAt(c, 0x0011DB20, 0x0056DA53);  // 0056DA4E call 0x0011DB20
        c.esi = c.eax;  // 0056DA53 mov esi, eax
        c.esp = c.esp + 0x4u;  // 0056DA55 add esp, 0x04
        if (c.esi == 0) {  // 0056DA5A jnz 0x0056DA61
            c.esi = 0x922E94u;  // 0056DA5C mov esi, 0x922E94
        }
        Push(c, 0x3768B8u);  // 0056DA61 push 0x3768B8
        c.ecx = c.esi;  // 0056DA66 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x0056DA6D);  // 0056DA68 call 0x0011DB70
        if (c.eax == 0) {  // 0056DA6F jnz 0x0056DA83
            c.eax = R32(0x922EC0u);  // 0056DA71 mov eax, [0x00922EC0]
            Push(c, c.eax);  // 0056DA76 push eax
            Push(c, 0x3768B8u);  // 0056DA77 push 0x3768B8
            c.ecx = c.esi;  // 0056DA7C mov ecx, esi
            CallAt(c, 0x0011EA10, 0x0056DA83);  // 0056DA7E call 0x0011EA10
        }
        c.eax = R32(c.eax);  // 0056DA83 mov eax, [eax]
        Push(c, c.eax);  // 0056DA85 push eax
        CallAt(c, R32(0x9221F4u), 0x0056DA8C);  // 0056DA86 call [0x009221F4]
        c.esp = c.esp + 0x4u;  // 0056DA8C add esp, 0x04
    }
    Push(c, c.ecx);  // 0056DA8F push ecx
    c.eax = c.esp;  // 0056DA90 mov eax, esp
    c.esi = c.esp + 0x14u;  // 0056DA92 lea esi, [esp+0x14]
    W32(c.eax, c.edi);  // 0056DA96 mov [eax], edi
    CallAt(c, 0x0056A9C0, 0x0056DA9D);  // 0056DA98 call 0x0056A9C0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0056DA9D mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0056DA9F add esp, 0x04
    if ((c.ecx & 0xFF) != 0) {  // 0056DAA4 jz 0x0056DAE8
        Push(c, c.edi);  // 0056DAA6 push edi
        CallAt(c, 0x0011DB20, 0x0056DAAC);  // 0056DAA7 call 0x0011DB20
        c.esi = c.eax;  // 0056DAAC mov esi, eax
        c.esp = c.esp + 0x4u;  // 0056DAAE add esp, 0x04
        if (c.esi == 0) {  // 0056DAB3 jnz 0x0056DABA
            c.esi = 0x922E94u;  // 0056DAB5 mov esi, 0x922E94
        }
        Push(c, 0x6ED1731u);  // 0056DABA push 0x6ED1731
        c.ecx = c.esi;  // 0056DABF mov ecx, esi
        CallAt(c, 0x0011DB70, 0x0056DAC6);  // 0056DAC1 call 0x0011DB70
        if (c.eax == 0) {  // 0056DAC8 jnz 0x0056DADC
            c.eax = R32(0x922EC0u);  // 0056DACA mov eax, [0x00922EC0]
            Push(c, c.eax);  // 0056DACF push eax
            Push(c, 0x6ED1731u);  // 0056DAD0 push 0x6ED1731
            c.ecx = c.esi;  // 0056DAD5 mov ecx, esi
            CallAt(c, 0x0011EA10, 0x0056DADC);  // 0056DAD7 call 0x0011EA10
        }
        c.ecx = R32(c.eax);  // 0056DADC mov ecx, [eax]
        Push(c, c.ecx);  // 0056DADE push ecx
        CallAt(c, R32(0x9221F4u), 0x0056DAE5);  // 0056DADF call [0x009221F4]
        c.esp = c.esp + 0x4u;  // 0056DAE5 add esp, 0x04
    }
    Push(c, c.ecx);  // 0056DAE8 push ecx
    c.eax = c.esp;  // 0056DAE9 mov eax, esp
    c.esi = c.esp + 0x14u;  // 0056DAEB lea esi, [esp+0x14]
    W32(c.eax, c.edi);  // 0056DAEF mov [eax], edi
    CallAt(c, 0x0056AAB0, 0x0056DAF6);  // 0056DAF1 call 0x0056AAB0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0056DAF6 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0056DAF8 add esp, 0x04
    if ((c.ecx & 0xFF) != 0) {  // 0056DAFD jz 0x0056DB41
        Push(c, c.edi);  // 0056DAFF push edi
        CallAt(c, 0x0011DB20, 0x0056DB05);  // 0056DB00 call 0x0011DB20
        c.esi = c.eax;  // 0056DB05 mov esi, eax
        c.esp = c.esp + 0x4u;  // 0056DB07 add esp, 0x04
        if (c.esi == 0) {  // 0056DB0C jnz 0x0056DB13
            c.esi = 0x922E94u;  // 0056DB0E mov esi, 0x922E94
        }
        Push(c, 0x6ED1732u);  // 0056DB13 push 0x6ED1732
        c.ecx = c.esi;  // 0056DB18 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x0056DB1F);  // 0056DB1A call 0x0011DB70
        if (c.eax == 0) {  // 0056DB21 jnz 0x0056DB35
            c.eax = R32(0x922EC0u);  // 0056DB23 mov eax, [0x00922EC0]
            Push(c, c.eax);  // 0056DB28 push eax
            Push(c, 0x6ED1732u);  // 0056DB29 push 0x6ED1732
            c.ecx = c.esi;  // 0056DB2E mov ecx, esi
            CallAt(c, 0x0011EA10, 0x0056DB35);  // 0056DB30 call 0x0011EA10
        }
        c.edx = R32(c.eax);  // 0056DB35 mov edx, [eax]
        Push(c, c.edx);  // 0056DB37 push edx
        CallAt(c, R32(0x9221F4u), 0x0056DB3E);  // 0056DB38 call [0x009221F4]
        c.esp = c.esp + 0x4u;  // 0056DB3E add esp, 0x04
    }
    c.edi = Pop(c);  // 0056DB41 pop edi
    c.esi = Pop(c);  // 0056DB42 pop esi
    return Ret(c);  // 0056DB43 ret
}

// BroLvl_liberator_SetBombPitch (0056DD30): the bombpitch field read and a key table field set; calls ScrField_bombpitch_IsDefined_LIBEATOR, ScrField_bombpitch_LIBEATOR, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set; the script interface's 0x922188, 0x922BA0
void BroLvl_liberator_SetBombPitch(X86Context& c) {
    c.esp = c.esp - 0x1Cu;  // 0056DD30 sub esp, 0x1C
    Push(c, c.esi);  // 0056DD33 push esi
    Push(c, c.edi);  // 0056DD34 push edi
    c.edi = R32(c.esp + 0x28u);  // 0056DD35 mov edi, [esp+0x28]
    Push(c, 0xE6F61FF2u);  // 0056DD39 push 0xE6F61FF2
    Push(c, c.edi);  // 0056DD3E push edi
    CallAt(c, R32(0x922188u), 0x0056DD45);  // 0056DD3F call [0x00922188]
    c.esp = c.esp + 0x4u;  // 0056DD45 add esp, 0x04
    c.eax = c.esp;  // 0056DD48 mov eax, esp
    c.esi = c.esp + 0x2Cu;  // 0056DD4A lea esi, [esp+0x2C]
    W32(c.eax, c.edi);  // 0056DD4E mov [eax], edi
    CallAt(c, 0x0056AC70, 0x0056DD55);  // 0056DD50 call 0x0056AC70
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0056DD55 mov al, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0056DD57 add esp, 0x04
    if ((c.eax & 0xFF) == 0) {  // 0056DD5C jnz 0x0056DD97
        c.eax = c.esp + 0x18u;  // 0056DD5E lea eax, [esp+0x18]
        Push(c, c.edi);  // 0056DD62 push edi
        Push(c, c.eax);  // 0056DD63 push eax
        CallAt(c, R32(0x922BA0u), 0x0056DD6A);  // 0056DD64 call [0x00922BA0]
        c.ecx = R32(c.eax);  // 0056DD6A mov ecx, [eax]
        c.edx = R32(c.eax + 0x4u);  // 0056DD6C mov edx, [eax+0x04]
        c.eax = R32(c.eax + 0x8u);  // 0056DD6F mov eax, [eax+0x08]
        c.esp = c.esp + 0x4u;  // 0056DD72 add esp, 0x04
        W32(c.esp + 0x18u, c.eax);  // 0056DD75 mov [esp+0x18], eax
        c.eax = c.esp;  // 0056DD79 mov eax, esp
        W32(c.esp + 0x10u, c.ecx);  // 0056DD7B mov [esp+0x10], ecx
        W32(c.esp + 0x14u, c.edx);  // 0056DD7F mov [esp+0x14], edx
        W32(c.eax, c.edi);  // 0056DD83 mov [eax], edi
        CallAt(c, 0x0056AC20, 0x0056DD8A);  // 0056DD85 call 0x0056AC20
        LoadSS(c, 0, R32(c.esp + 0x10u));  // 0056DD8A movss xmm0, dword ptr [esp+0x10]
        c.esp = c.esp + 0x4u;  // 0056DD90 add esp, 0x04
        W32(c.eax, c.xmm[0].u[0]);  // 0056DD93 movss [eax], xmm0
    }
    Push(c, c.edi);  // 0056DD97 push edi
    CallAt(c, 0x0011DB20, 0x0056DD9D);  // 0056DD98 call 0x0011DB20
    c.esi = c.eax;  // 0056DD9D mov esi, eax
    c.esp = c.esp + 0x4u;  // 0056DD9F add esp, 0x04
    if (c.esi == 0) {  // 0056DDA4 jnz 0x0056DDAB
        c.esi = 0x922E94u;  // 0056DDA6 mov esi, 0x922E94
    }
    Push(c, 0x83353D6Bu);  // 0056DDAB push 0x83353D6B
    c.ecx = c.esi;  // 0056DDB0 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0056DDB7);  // 0056DDB2 call 0x0011DB70
    if (c.eax == 0) {  // 0056DDB9 jnz 0x0056DDDA
        LoadSS(c, 0, R32(0x922EACu));  // 0056DDBB movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0056DDC3 movss [esp+0x28], xmm0
        c.ecx = R32(c.esp + 0x28u);  // 0056DDC9 mov ecx, [esp+0x28]
        Push(c, c.ecx);  // 0056DDCD push ecx
        Push(c, 0x83353D6Bu);  // 0056DDCE push 0x83353D6B
        c.ecx = c.esi;  // 0056DDD3 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0056DDDA);  // 0056DDD5 call 0x0011EA10
    }
    c.edx = R32(c.eax);  // 0056DDDA mov edx, [eax]
    LoadSS(c, 0, R32(0x83EE48u));  // 0056DDDC movss xmm0, dword ptr [0x0083EE48]
    W32(c.esp + 0x28u, c.edx);  // 0056DDE4 mov [esp+0x28], edx
    if (c.xmm[0].f[0] > F(c.esp + 0x28u)) {  // 0056DDED jbe 0x0056DDF6
        c.eax = 0x1u;  // 0056DDEF mov eax, 0x01
        goto loc_0056DDF8;  // 0056DDF4 jmp 0x0056DDF8
    }
    c.eax = 0u;  // 0056DDF6 xor eax, eax
loc_0056DDF8:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0056DDF8 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0056DE03 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0056DEAA;  // 0056DE07 jnp 0x0056DEAA
    Push(c, c.ecx);  // 0056DE0D push ecx
    c.eax = c.esp;  // 0056DE0E mov eax, esp
    W32(c.eax, c.edi);  // 0056DE10 mov [eax], edi
    CallAt(c, 0x0056AC20, 0x0056DE17);  // 0056DE12 call 0x0056AC20
    LoadSS(c, 0, R32(c.eax));  // 0056DE17 movss xmm0, dword ptr [eax]
    c.eax = R32(c.esp + 0x30u);  // 0056DE1B mov eax, [esp+0x30]
    W32(c.esp + 0x2Cu, c.eax);  // 0056DE1F mov [esp+0x2C], eax
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0056DE23 movss [esp+0x0C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 0056DE29 movss xmm0, dword ptr [esp+0x2C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EC84u));  // 0056DE2F mulss xmm0, [0x0083EC84]
    c.eax = c.esp;  // 0056DE37 mov eax, esp
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0056DE39 movss [esp+0x2C], xmm0
    W32(c.eax, c.edi);  // 0056DE3F mov [eax], edi
    CallAt(c, 0x0056AC20, 0x0056DE46);  // 0056DE41 call 0x0056AC20
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 0056DE46 movss xmm0, dword ptr [esp+0x0C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x2Cu);  // 0056DE4C subss xmm0, [esp+0x2C]
    W32(c.eax, c.xmm[0].u[0]);  // 0056DE52 movss [eax], xmm0
    c.eax = c.esp;  // 0056DE56 mov eax, esp
    W32(c.eax, c.edi);  // 0056DE58 mov [eax], edi
    CallAt(c, 0x0056AC20, 0x0056DE5F);  // 0056DE5A call 0x0056AC20
    c.ecx = R32(c.eax);  // 0056DE5F mov ecx, [eax]
    W32(c.esp + 0x2Cu, c.ecx);  // 0056DE61 mov [esp+0x2C], ecx
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 0056DE65 movss xmm0, dword ptr [esp+0x2C]
    c.esp = c.esp + 0x4u;  // 0056DE6B add esp, 0x04
    if (c.xmm[0].f[0] > F(0x83EE48u)) {  // 0056DE75 jbe 0x0056DE7E
        c.eax = 0x1u;  // 0056DE77 mov eax, 0x01
        goto loc_0056DE80;  // 0056DE7C jmp 0x0056DE80
    }
    c.eax = 0u;  // 0056DE7E xor eax, eax
loc_0056DE80:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0056DE80 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0056DE8B lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0056DEAA;  // 0056DE8F jnp 0x0056DEAA
    Push(c, c.ecx);  // 0056DE91 push ecx
    c.eax = c.esp;  // 0056DE92 mov eax, esp
    W32(c.eax, c.edi);  // 0056DE94 mov [eax], edi
    CallAt(c, 0x0056AC20, 0x0056DE9B);  // 0056DE96 call 0x0056AC20
    LoadSS(c, 0, R32(0x83EE48u));  // 0056DE9B movss xmm0, dword ptr [0x0083EE48]
    c.esp = c.esp + 0x4u;  // 0056DEA3 add esp, 0x04
    W32(c.eax, c.xmm[0].u[0]);  // 0056DEA6 movss [eax], xmm0
loc_0056DEAA:
    c.edi = Pop(c);  // 0056DEAA pop edi
    c.esi = Pop(c);  // 0056DEAB pop esi
    c.esp = c.esp + 0x1Cu;  // 0056DEAC add esp, 0x1C
    return Ret(c);  // 0056DEAF ret
}

// Scr_StartThread_ent_i_f_LIBEATOR (0056F060): calls ScriptString_Release; the script interface's 0x9221DC, 0x922928, 0x92216C; an SEH frame
void Scr_StartThread_ent_i_f_LIBEATOR(X86Context& c) {
    c.eax = R32(c.fs_base);  // 0056F060 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0056F066 push 0xFFFFFFFF
    Push(c, 0x34C345u);  // 0056F068 push 0x34C345
    Push(c, c.eax);  // 0056F06D push eax
    W32(c.fs_base, c.esp);  // 0056F06E mov fs:[0x00000000], esp
    Push(c, c.esi);  // 0056F075 push esi
    Push(c, c.edi);  // 0056F076 push edi
    c.esi = R32(c.esp + 0x1Cu);  // 0056F077 mov esi, [esp+0x1C]
    Push(c, 0x0u);  // 0056F07B push 0x00
    Push(c, 0x0u);  // 0056F07D push 0x00
    Push(c, 0x0u);  // 0056F07F push 0x00
    c.eax = c.esp + 0x2Cu;  // 0056F081 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 0056F085 push eax
    Push(c, c.esi);  // 0056F086 push esi
    W32(c.esp + 0x24u, 0x0u);  // 0056F087 mov dword ptr [esp+0x24], 0x00
    CallAt(c, R32(0x9221DCu), 0x0056F095);  // 0056F08F call [0x009221DC]
    LoadSS(c, 0, R32(0x83EF1Cu));  // 0056F095 movss xmm0, dword ptr [0x0083EF1C]
    Push(c, 0x14u);  // 0056F09D push 0x14
    c.edi = c.eax;  // 0056F09F mov edi, eax
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0056F0A1 movss [esp+0x34], xmm0
    CallAt(c, R32(0x922928u), 0x0056F0AD);  // 0056F0A7 call [0x00922928]
    c.esp = c.esp + 0x18u;  // 0056F0AD add esp, 0x18
    if (c.eax != 0) {  // 0056F0B2 jz 0x0056F0D0
        c.ecx = R32(c.esp + 0x1Cu);  // 0056F0B4 mov ecx, [esp+0x1C]
        W32(c.eax, 0x7F49ECu);  // 0056F0B8 mov dword ptr [eax], 0x7F49EC
        W32(c.eax + 0x4u, 0x56A260u);  // 0056F0BE mov dword ptr [eax+0x04], 0x56A260
        W32(c.eax + 0x8u, c.esi);  // 0056F0C5 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 0056F0C8 mov [eax+0x0C], edi
        W32(c.eax + 0x10u, c.ecx);  // 0056F0CB mov [eax+0x10], ecx
        goto loc_0056F0D2;  // 0056F0CE jmp 0x0056F0D2
    }
    c.eax = 0u;  // 0056F0D0 xor eax, eax
loc_0056F0D2:
    Push(c, 0x0u);  // 0056F0D2 push 0x00
    Push(c, c.eax);  // 0056F0D4 push eax
    Push(c, c.esi);  // 0056F0D5 push esi
    Push(c, 0x0u);  // 0056F0D6 push 0x00
    Push(c, 0x0u);  // 0056F0D8 push 0x00
    Push(c, 0x0u);  // 0056F0DA push 0x00
    CallAt(c, R32(0x92216Cu), 0x0056F0E2);  // 0056F0DC call [0x0092216C]
    c.esi = R32(c.esp + 0x30u);  // 0056F0E2 mov esi, [esp+0x30]
    c.esp = c.esp + 0x18u;  // 0056F0E6 add esp, 0x18
    c.ecx = c.esp + 0x20u;  // 0056F0E9 lea ecx, [esp+0x20]
    W32(c.esi, c.edi);  // 0056F0ED mov [esi], edi
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0056F0EF mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0056F0FC);  // 0056F0F7 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0056F0FC mov ecx, [esp+0x08]
    c.edi = Pop(c);  // 0056F100 pop edi
    c.eax = c.esi;  // 0056F101 mov eax, esi
    W32(c.fs_base, c.ecx);  // 0056F103 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0056F10A pop esi
    c.esp = c.esp + 0xCu;  // 0056F10B add esp, 0x0C
    return Ret(c);  // 0056F10E ret
}

// BroLvl_liberator_SetKeyFieldsFromDefaults (00570E40): key table pointers set from the fields 0xEF6522F9 and 0xEEAD8089; calls ScrField_Default_EF6522F9, ScrField_Default_EEAD8089, ScrIface_Jump9E8, ScriptKeyTable_Find, BroLvl_prologue_KeyTable_SetFromPtr; the script interface's 0x922214, 0x922540
void BroLvl_liberator_SetKeyFieldsFromDefaults(X86Context& c) {
    Push(c, c.ebx);  // 00570E40 push ebx
    Push(c, c.esi);  // 00570E41 push esi
    c.esi = R32(c.esp + 0x10u);  // 00570E42 mov esi, [esp+0x10]
    Push(c, c.edi);  // 00570E46 push edi
    Push(c, c.ecx);  // 00570E47 push ecx
    c.eax = c.esp;  // 00570E48 mov eax, esp
    W32(c.eax, c.esi);  // 00570E4A mov [eax], esi
    CallAt(c, 0x0012E160, 0x00570E51);  // 00570E4C call 0x0012E160
    c.edi = R32(c.eax);  // 00570E51 mov edi, [eax]
    c.eax = c.esp;  // 00570E53 mov eax, esp
    W32(c.eax, c.esi);  // 00570E55 mov [eax], esi
    CallAt(c, 0x0012ED10, 0x00570E5C);  // 00570E57 call 0x0012ED10
    c.ebx = R32(c.eax);  // 00570E5C mov ebx, [eax]
    Push(c, c.esi);  // 00570E5E push esi
    CallAt(c, 0x0011DB20, 0x00570E64);  // 00570E5F call 0x0011DB20
    c.esi = c.eax;  // 00570E64 mov esi, eax
    c.esp = c.esp + 0x8u;  // 00570E66 add esp, 0x08
    if (c.esi == 0) {  // 00570E6B jnz 0x00570E72
        c.esi = 0x922E94u;  // 00570E6D mov esi, 0x922E94
    }
    Push(c, 0xAF656855u);  // 00570E72 push 0xAF656855
    c.ecx = c.esi;  // 00570E77 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00570E7E);  // 00570E79 call 0x0011DB70
    if (c.eax == 0) {  // 00570E80 jnz 0x00570E97
        W32(c.esp + 0x14u, c.eax);  // 00570E82 mov [esp+0x14], eax
        c.eax = c.esp + 0x14u;  // 00570E86 lea eax, [esp+0x14]
        Push(c, c.eax);  // 00570E8A push eax
        Push(c, 0xAF656855u);  // 00570E8B push 0xAF656855
        c.ecx = c.esi;  // 00570E90 mov ecx, esi
        CallAt(c, 0x00458E10, 0x00570E97);  // 00570E92 call 0x00458E10
    }
    c.esi = R32(c.eax);  // 00570E97 mov esi, [eax]
    Push(c, c.edi);  // 00570E99 push edi
    CallAt(c, R32(0x922214u), 0x00570EA0);  // 00570E9A call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00570EA0 add esp, 0x04
    if (c.eax != 0) {  // 00570EA5 jz 0x00570EC3
        Push(c, c.edi);  // 00570EA7 push edi
        CallAt(c, R32(0x922540u), 0x00570EAE);  // 00570EA8 call [0x00922540]
        c.eax = R32(0x921E54u);  // 00570EAE mov eax, [0x00921E54]
        c.ecx = R32(c.eax + 0xB8Cu);  // 00570EB3 mov ecx, [eax+0xB8C]
        c.esp = c.esp + 0x4u;  // 00570EB9 add esp, 0x04
        c.ecx = c.ecx - 1u;  // 00570EBC dec ecx
        W32(c.eax + 0xB8Cu, c.ecx);  // 00570EBD mov [eax+0xB8C], ecx
    }
    Push(c, c.ebx);  // 00570EC3 push ebx
    CallAt(c, R32(0x922214u), 0x00570ECA);  // 00570EC4 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00570ECA add esp, 0x04
    if (c.eax != 0) {  // 00570ECF jz 0x00570EED
        Push(c, c.ebx);  // 00570ED1 push ebx
        CallAt(c, R32(0x922540u), 0x00570ED8);  // 00570ED2 call [0x00922540]
        c.eax = R32(0x921E54u);  // 00570ED8 mov eax, [0x00921E54]
        c.ecx = R32(c.eax + 0xB8Cu);  // 00570EDD mov ecx, [eax+0xB8C]
        c.esp = c.esp + 0x4u;  // 00570EE3 add esp, 0x04
        c.ecx = c.ecx - 1u;  // 00570EE6 dec ecx
        W32(c.eax + 0xB8Cu, c.ecx);  // 00570EE7 mov [eax+0xB8C], ecx
    }
    Push(c, c.esi);  // 00570EED push esi
    CallAt(c, R32(0x922214u), 0x00570EF4);  // 00570EEE call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00570EF4 add esp, 0x04
    if (c.eax != 0) {  // 00570EF9 jz 0x00570F17
        Push(c, c.esi);  // 00570EFB push esi
        CallAt(c, R32(0x922540u), 0x00570F02);  // 00570EFC call [0x00922540]
        c.eax = R32(0x921E54u);  // 00570F02 mov eax, [0x00921E54]
        c.ecx = R32(c.eax + 0xB8Cu);  // 00570F07 mov ecx, [eax+0xB8C]
        c.esp = c.esp + 0x4u;  // 00570F0D add esp, 0x04
        c.ecx = c.ecx - 1u;  // 00570F10 dec ecx
        W32(c.eax + 0xB8Cu, c.ecx);  // 00570F11 mov [eax+0xB8C], ecx
    }
    c.edi = Pop(c);  // 00570F17 pop edi
    c.esi = Pop(c);  // 00570F18 pop esi
    c.ebx = Pop(c);  // 00570F19 pop ebx
    return Ret(c);  // 00570F1A ret
}

// BroLvl_liberator_FighterSmokeTrail (00572390): a piece of FUN_00572030 (+0x360); the fighter's smoke trail smk_trail_fighter_pushed_a_lc and its flag field 0x1CC429BB; the texts smk_trail_fighter_pushed_a_lc; calls BroLvl_libeator_EntFlag1CC429BB, ScrField_1CC429BB_LIBEATOR, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, ScriptString_FromText, Scr_StartThread_ent_i_f_LIBEATOR; the script interface's 0x922188, 0x922928, 0x92216C
void BroLvl_liberator_FighterSmokeTrail(X86Context& c) {
    Push(c, c.ecx);  // 00572390 push ecx
    Push(c, c.ebx);  // 00572391 push ebx
    Push(c, c.esi);  // 00572392 push esi
    Push(c, c.edi);  // 00572393 push edi
    c.edi = R32(c.esp + 0x14u);  // 00572394 mov edi, [esp+0x14]
    Push(c, 0xD8D2AA25u);  // 00572398 push 0xD8D2AA25
    Push(c, c.edi);  // 0057239D push edi
    CallAt(c, R32(0x922188u), 0x005723A4);  // 0057239E call [0x00922188]
    Push(c, 0x6730AE8u);  // 005723A4 push 0x6730AE8
    Push(c, c.edi);  // 005723A9 push edi
    CallAt(c, R32(0x922188u), 0x005723B0);  // 005723AA call [0x00922188]
    c.esp = c.esp + 0xCu;  // 005723B0 add esp, 0x0C
    c.eax = c.esp;  // 005723B3 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005723B5 mov [esp+0x18], esp
    c.esi = c.esp + 0x18u;  // 005723B9 lea esi, [esp+0x18]
    W32(c.eax, c.edi);  // 005723BD mov [eax], edi
    CallAt(c, 0x0056BA90, 0x005723C4);  // 005723BF call 0x0056BA90
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 005723C4 mov al, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 005723C6 add esp, 0x04
    if ((c.eax & 0xFF) == 0) {  // 005723CB jnz 0x005723E1
        Push(c, c.ecx);  // 005723CD push ecx
        c.eax = c.esp;  // 005723CE mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 005723D0 mov [esp+0x18], esp
        W32(c.eax, c.edi);  // 005723D4 mov [eax], edi
        CallAt(c, 0x0056BA40, 0x005723DB);  // 005723D6 call 0x0056BA40
        c.esp = c.esp + 0x4u;  // 005723DB add esp, 0x04
        W8(c.eax, uint8_t(0x0u));  // 005723DE mov byte ptr [eax], 0x00
    }
    Push(c, c.edi);  // 005723E1 push edi
    CallAt(c, 0x0011DB20, 0x005723E7);  // 005723E2 call 0x0011DB20
    c.esi = c.eax;  // 005723E7 mov esi, eax
    c.esp = c.esp + 0x4u;  // 005723E9 add esp, 0x04
    if (c.esi == 0) {  // 005723EE jnz 0x005723F5
        c.esi = 0x922E94u;  // 005723F0 mov esi, 0x922E94
    }
    Push(c, 0x1CC429BBu);  // 005723F5 push 0x1CC429BB
    c.ecx = c.esi;  // 005723FA mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00572401);  // 005723FC call 0x0011DB70
    if (c.eax == 0) {  // 00572403 jnz 0x0057241F
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 00572405 mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x14u, uint8_t((c.eax & 0xFF)));  // 0057240A mov byte ptr [esp+0x14], al
        c.ecx = R32(c.esp + 0x14u);  // 0057240E mov ecx, [esp+0x14]
        Push(c, c.ecx);  // 00572412 push ecx
        Push(c, 0x1CC429BBu);  // 00572413 push 0x1CC429BB
        c.ecx = c.esi;  // 00572418 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0057241F);  // 0057241A call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) == 0x1u) goto loc_0057252E;  // 00572422 jz 0x0057252E
    Push(c, c.ecx);  // 00572428 push ecx
    c.eax = c.esp;  // 00572429 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0057242B mov [esp+0x18], esp
    W32(c.eax, c.edi);  // 0057242F mov [eax], edi
    CallAt(c, 0x0056BA40, 0x00572436);  // 00572431 call 0x0056BA40
    c.ecx = c.esp;  // 00572436 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00572438 mov [esp+0x18], esp
    Push(c, 0x80575Cu);  // 0057243C push 0x80575C
    W8(c.eax, uint8_t(0x1u));  // 00572441 mov byte ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x00572449);  // 00572444 call 0x0011EB50
    Push(c, c.ecx);  // 00572449 push ecx
    c.eax = c.esp;  // 0057244A mov eax, esp
    c.edx = c.esp + 0x14u;  // 0057244C lea edx, [esp+0x14]
    W32(c.esp + 0x1Cu, c.esp);  // 00572450 mov [esp+0x1C], esp
    Push(c, c.edx);  // 00572454 push edx
    W32(c.eax, c.edi);  // 00572455 mov [eax], edi
    CallAt(c, 0x0056F060, 0x0057245C);  // 00572457 call 0x0056F060
    Push(c, c.edi);  // 0057245C push edi
    c.ebx = c.eax;  // 0057245D mov ebx, eax
    CallAt(c, 0x0011DB20, 0x00572464);  // 0057245F call 0x0011DB20
    c.esi = c.eax;  // 00572464 mov esi, eax
    c.esp = c.esp + 0x10u;  // 00572466 add esp, 0x10
    if (c.esi == 0) {  // 0057246B jnz 0x00572472
        c.esi = 0x922E94u;  // 0057246D mov esi, 0x922E94
    }
    Push(c, 0x3768B8u);  // 00572472 push 0x3768B8
    c.ecx = c.esi;  // 00572477 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0057247E);  // 00572479 call 0x0011DB70
    if (c.eax == 0) {  // 00572480 jnz 0x00572494
        c.eax = R32(0x922EC0u);  // 00572482 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00572487 push eax
        Push(c, 0x3768B8u);  // 00572488 push 0x3768B8
        c.ecx = c.esi;  // 0057248D mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00572494);  // 0057248F call 0x0011EA10
    }
    c.ecx = R32(c.ebx);  // 00572494 mov ecx, [ebx]
    W32(c.eax, c.ecx);  // 00572496 mov [eax], ecx
    c.eax = R32(0x921E54u);  // 00572498 mov eax, [0x00921E54]
    if (c.eax != 0) {  // 0057249F jz 0x005724A6
        c.eax = c.eax + 0x4u;  // 005724A1 add eax, 0x04
        goto loc_005724A8;  // 005724A4 jmp 0x005724A8
    }
    c.eax = 0u;  // 005724A6 xor eax, eax
loc_005724A8:
    c.esi = R32(c.eax);  // 005724A8 mov esi, [eax]
    Push(c, 0x10u);  // 005724AA push 0x10
    CallAt(c, R32(0x922928u), 0x005724B2);  // 005724AC call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005724B2 add esp, 0x04
    if (c.eax != 0) {  // 005724B7 jz 0x005724CE
        W32(c.eax, 0x7F4A28u);  // 005724B9 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x56EF10u);  // 005724BF mov dword ptr [eax+0x04], 0x56EF10
        W32(c.eax + 0x8u, c.esi);  // 005724C6 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 005724C9 mov [eax+0x0C], edi
        goto loc_005724D0;  // 005724CC jmp 0x005724D0
    }
    c.eax = 0u;  // 005724CE xor eax, eax
loc_005724D0:
    Push(c, 0x0u);  // 005724D0 push 0x00
    Push(c, c.eax);  // 005724D2 push eax
    Push(c, c.esi);  // 005724D3 push esi
    Push(c, 0x0u);  // 005724D4 push 0x00
    Push(c, 0x0u);  // 005724D6 push 0x00
    Push(c, 0x0u);  // 005724D8 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005724E0);  // 005724DA call [0x0092216C]
    c.eax = R32(0x921E54u);  // 005724E0 mov eax, [0x00921E54]
    c.esp = c.esp + 0x18u;  // 005724E5 add esp, 0x18
    if (c.eax != 0) {  // 005724EA jz 0x005724F1
        c.eax = c.eax + 0x4u;  // 005724EC add eax, 0x04
        goto loc_005724F3;  // 005724EF jmp 0x005724F3
    }
    c.eax = 0u;  // 005724F1 xor eax, eax
loc_005724F3:
    c.esi = R32(c.eax);  // 005724F3 mov esi, [eax]
    Push(c, 0x10u);  // 005724F5 push 0x10
    CallAt(c, R32(0x922928u), 0x005724FD);  // 005724F7 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005724FD add esp, 0x04
    if (c.eax != 0) {  // 00572502 jz 0x00572519
        W32(c.eax, 0x7F4A28u);  // 00572504 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x5708C0u);  // 0057250A mov dword ptr [eax+0x04], 0x5708C0
        W32(c.eax + 0x8u, c.esi);  // 00572511 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 00572514 mov [eax+0x0C], edi
        goto loc_0057251B;  // 00572517 jmp 0x0057251B
    }
    c.eax = 0u;  // 00572519 xor eax, eax
loc_0057251B:
    Push(c, 0x0u);  // 0057251B push 0x00
    Push(c, c.eax);  // 0057251D push eax
    Push(c, c.esi);  // 0057251E push esi
    Push(c, 0x0u);  // 0057251F push 0x00
    Push(c, 0x0u);  // 00572521 push 0x00
    Push(c, 0x0u);  // 00572523 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0057252B);  // 00572525 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0057252B add esp, 0x18
loc_0057252E:
    c.edi = Pop(c);  // 0057252E pop edi
    c.esi = Pop(c);  // 0057252F pop esi
    c.ebx = Pop(c);  // 00572530 pop ebx
    c.ecx = Pop(c);  // 00572531 pop ecx
    return Ret(c);  // 00572532 ret
}

// BroLvl_liberator_ThreadImport5744F0 (005744F0): a piece of FUN_00574160 (+0x390); a thread import; calls Scr_AddThreadImport
void BroLvl_liberator_ThreadImport5744F0(X86Context& c) {
    c.eax = R32(0x921E54u);  // 005744F0 mov eax, [0x00921E54]
    W8(c.eax + 0xB80u, uint8_t(0x0u));  // 005744F5 mov byte ptr [eax+0xB80], 0x00
    c.ecx = R32(0x921E54u);  // 005744FC mov ecx, [0x00921E54]
    Push(c, c.ecx);  // 00574502 push ecx
    c.eax = c.esp;  // 00574503 mov eax, esp
    Push(c, 0x56A660u);  // 00574505 push 0x56A660
    Push(c, 0x0u);  // 0057450A push 0x00
    W8(c.ecx + 0xB80u, uint8_t(0x0u));  // 0057450C mov byte ptr [ecx+0xB80], 0x00
    c.edx = R32(0x921E54u);  // 00574513 mov edx, [0x00921E54]
    c.ecx = R32(c.edx + 0x4u);  // 00574519 mov ecx, [edx+0x04]
    Push(c, 0x0u);  // 0057451C push 0x00
    Push(c, 0x0u);  // 0057451E push 0x00
    Push(c, 0x0u);  // 00574520 push 0x00
    W32(c.eax, c.ecx);  // 00574522 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x00574529);  // 00574524 call 0x0011A910
    c.eax = R32(0x921E54u);  // 00574529 mov eax, [0x00921E54]
    c.esp = c.esp + 0x18u;  // 0057452E add esp, 0x18
    if (c.eax != 0) {  // 00574533 jz 0x0057453A
        c.eax = c.eax + 0x4u;  // 00574535 add eax, 0x04
        goto loc_0057453C;  // 00574538 jmp 0x0057453C
    }
    c.eax = 0u;  // 0057453A xor eax, eax
loc_0057453C:
    c.edx = R32(c.eax);  // 0057453C mov edx, [eax]
    Push(c, c.ecx);  // 0057453E push ecx
    c.ecx = c.esp;  // 0057453F mov ecx, esp
    Push(c, 0x56A6C0u);  // 00574541 push 0x56A6C0
    Push(c, 0x0u);  // 00574546 push 0x00
    Push(c, 0x0u);  // 00574548 push 0x00
    Push(c, 0x0u);  // 0057454A push 0x00
    Push(c, 0x0u);  // 0057454C push 0x00
    W32(c.ecx, c.edx);  // 0057454E mov [ecx], edx
    CallAt(c, 0x0011A910, 0x00574555);  // 00574550 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 00574555 add esp, 0x18
    return Ret(c);  // 00574558 ret
}

// BroLvl_liberator_SetVecKeyField (00574560): a vector key table field set from the entity's position (0x922B20, ScrIface_GetVec3_280, 0x92227C); calls ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, ScrIface_GetVec3_280; the script interface's 0x922B20, 0x92227C
void BroLvl_liberator_SetVecKeyField(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x40u;  // 00574560 sub esp, 0x40
    c.xmm[0] = X86Xmm{};  // 00574563 xorps xmm0, xmm0
    Push(c, c.esi);  // 00574566 push esi
    c.esi = R32(c.esp + 0x4Cu);  // 00574567 mov esi, [esp+0x4C]
    c.eax = c.esp + 0x2Cu;  // 0057456B lea eax, [esp+0x2C]
    Push(c, c.esi);  // 0057456F push esi
    Push(c, c.eax);  // 00574570 push eax
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00574571 movss [esp+0x0C], xmm0
    CallAt(c, R32(0x922B20u), 0x0057457D);  // 00574577 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0057457D mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0057457F mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00574582 mov eax, [eax+0x08]
    W32(c.esp + 0x28u, c.ecx);  // 00574585 mov [esp+0x28], ecx
    c.ecx = R32(c.esp + 0x58u);  // 00574589 mov ecx, [esp+0x58]
    W32(c.esp + 0x2Cu, c.edx);  // 0057458D mov [esp+0x2C], edx
    Push(c, c.ecx);  // 00574591 push ecx
    c.edx = c.esp + 0x44u;  // 00574592 lea edx, [esp+0x44]
    Push(c, c.edx);  // 00574596 push edx
    W32(c.esp + 0x38u, c.eax);  // 00574597 mov [esp+0x38], eax
    CallAt(c, R32(0x922B20u), 0x005745A1);  // 0057459B call [0x00922B20]
    c.ecx = R32(c.eax);  // 005745A1 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 005745A3 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 005745A6 mov eax, [eax+0x08]
    W32(c.esp + 0x24u, c.ecx);  // 005745A9 mov [esp+0x24], ecx
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 005745AD movss xmm0, dword ptr [esp+0x24]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x30u);  // 005745B3 subss xmm0, [esp+0x30]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 005745B9 movss [esp+0x18], xmm0
    W32(c.esp + 0x28u, c.edx);  // 005745BF mov [esp+0x28], edx
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 005745C3 movss xmm0, dword ptr [esp+0x28]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x34u);  // 005745C9 subss xmm0, [esp+0x34]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 005745CF movss [esp+0x1C], xmm0
    W32(c.esp + 0x2Cu, c.eax);  // 005745D5 mov [esp+0x2C], eax
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 005745D9 movss xmm0, dword ptr [esp+0x2C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x38u);  // 005745DF subss xmm0, [esp+0x38]
    Push(c, c.esi);  // 005745E5 push esi
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 005745E6 movss [esp+0x24], xmm0
    CallAt(c, 0x0011DB20, 0x005745F1);  // 005745EC call 0x0011DB20
    c.esi = c.eax;  // 005745F1 mov esi, eax
    c.esp = c.esp + 0x14u;  // 005745F3 add esp, 0x14
    if (c.esi == 0) {  // 005745F8 jnz 0x005745FF
        c.esi = 0x922E94u;  // 005745FA mov esi, 0x922E94
    }
    Push(c, 0x4D751CE9u);  // 005745FF push 0x4D751CE9
    c.ecx = c.esi;  // 00574604 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0057460B);  // 00574606 call 0x0011DB70
    if (c.eax == 0) {  // 0057460D jnz 0x00574621
        c.eax = R32(0x922EC0u);  // 0057460F mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00574614 push eax
        Push(c, 0x4D751CE9u);  // 00574615 push 0x4D751CE9
        c.ecx = c.esi;  // 0057461A mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00574621);  // 0057461C call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 00574621 mov eax, [eax]
    ua = c.eax; ub = 0x3u;
    c.esi = Pop(c);  // 00574626 pop esi
    if (ua > ub) goto loc_005746FB;  // 00574627 jnbe 0x005746FB
    switch (R32(c.eax * 4 + 0x574708u)) {  // 0057462D jmp [eax*4+0x574708]
    case 0x574634u: goto loc_00574634;
    case 0x5746D6u: goto loc_005746D6;
    case 0x5746E4u: goto loc_005746E4;
    case 0x574685u: goto loc_00574685;
    default: return Jump(c, R32(c.eax * 4 + 0x574708u));
    }
loc_00574634:
    c.ecx = c.esp + 0x4u;  // 00574634 lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 00574638 push ecx
    c.edx = c.esp + 0x38u;  // 00574639 lea edx, [esp+0x38]
    Push(c, c.edx);  // 0057463D push edx
    CallAt(c, 0x0011B340, 0x00574643);  // 0057463E call 0x0011B340
    LoadSS(c, 0, R32(0x83EB20u));  // 00574643 movss xmm0, dword ptr [0x0083EB20]
    c.eax = c.esp + 0x24u;  // 0057464B lea eax, [esp+0x24]
    Push(c, c.eax);  // 0057464F push eax
    c.ecx = c.esp + 0x10u;  // 00574650 lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00574654 movss [esp+0x28], xmm0
    c.xmm[0] = X86Xmm{};  // 0057465A xorps xmm0, xmm0
    Push(c, c.ecx);  // 0057465D push ecx
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0057465E movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00574664 movss [esp+0x34], xmm0
    CallAt(c, R32(0x92227Cu), 0x00574670);  // 0057466A call [0x0092227C]
    c.eax = R32(c.esp + 0x54u);  // 00574670 mov eax, [esp+0x54]
    FstpF(c, c.esp + 0x10u);  // 00574674 fstp [esp+0x10]
    c.ecx = R32(c.esp + 0x10u);  // 00574678 mov ecx, [esp+0x10]
    c.esp = c.esp + 0x10u;  // 0057467C add esp, 0x10
    W32(c.eax, c.ecx);  // 0057467F mov [eax], ecx
    c.esp = c.esp + 0x40u;  // 00574681 add esp, 0x40
    return Ret(c);  // 00574684 ret
loc_00574685:
    c.edx = c.esp + 0x4u;  // 00574685 lea edx, [esp+0x04]
    Push(c, c.edx);  // 00574689 push edx
    c.eax = c.esp + 0x38u;  // 0057468A lea eax, [esp+0x38]
    Push(c, c.eax);  // 0057468E push eax
    CallAt(c, 0x0011B340, 0x00574694);  // 0057468F call 0x0011B340
    LoadSS(c, 0, R32(0x83EB34u));  // 00574694 movss xmm0, dword ptr [0x0083EB34]
    c.ecx = c.esp + 0x18u;  // 0057469C lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005746A0 push ecx
    c.edx = c.esp + 0x10u;  // 005746A1 lea edx, [esp+0x10]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 005746A5 movss [esp+0x1C], xmm0
    c.xmm[0] = X86Xmm{};  // 005746AB xorps xmm0, xmm0
    Push(c, c.edx);  // 005746AE push edx
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 005746AF movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 005746B5 movss [esp+0x28], xmm0
    CallAt(c, R32(0x92227Cu), 0x005746C1);  // 005746BB call [0x0092227C]
    c.eax = R32(c.esp + 0x54u);  // 005746C1 mov eax, [esp+0x54]
    FstpF(c, c.esp + 0x10u);  // 005746C5 fstp [esp+0x10]
    c.ecx = R32(c.esp + 0x10u);  // 005746C9 mov ecx, [esp+0x10]
    c.esp = c.esp + 0x10u;  // 005746CD add esp, 0x10
    W32(c.eax, c.ecx);  // 005746D0 mov [eax], ecx
    c.esp = c.esp + 0x40u;  // 005746D2 add esp, 0x40
    return Ret(c);  // 005746D5 ret
loc_005746D6:
    LoadSS(c, 1, R32(c.esp + 0xCu));  // 005746D6 movss xmm1, dword ptr [esp+0x0C]
    c.xmm[0] = X86Xmm{};  // 005746DC xorps xmm0, xmm0
    // 005746DF comiss xmm1, xmm0; 005746E2 jmp 0x005746EC; 005746EC jbe 0x005746F6
    if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_005746F6;
    goto loc_005746EE;
loc_005746E4:
    c.xmm[0] = X86Xmm{};  // 005746E4 xorps xmm0, xmm0
    // 005746E7 comiss xmm0, [esp+0x0C]; 005746EC jbe 0x005746F6
    if (!(c.xmm[0].f[0] > F(c.esp + 0xCu))) goto loc_005746F6;
loc_005746EE:
    LoadSS(c, 0, R32(0x83EB20u));  // 005746EE movss xmm0, dword ptr [0x0083EB20]
loc_005746F6:
    W32(c.esp, c.xmm[0].u[0]);  // 005746F6 movss [esp], xmm0
loc_005746FB:
    c.eax = R32(c.esp + 0x44u);  // 005746FB mov eax, [esp+0x44]
    c.ecx = R32(c.esp);  // 005746FF mov ecx, [esp]
    W32(c.eax, c.ecx);  // 00574702 mov [eax], ecx
    c.esp = c.esp + 0x40u;  // 00574704 add esp, 0x40
    return Ret(c);  // 00574707 ret
}

// BroLvl_liberator_SetDistKeyField (00574720): a key table field set from a distance (0x922B20, 0x92226C); calls ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set; the script interface's 0x922B20, 0x92226C
void BroLvl_liberator_SetDistKeyField(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x38u;  // 00574720 sub esp, 0x38
    Push(c, c.esi);  // 00574723 push esi
    c.esi = R32(c.esp + 0x48u);  // 00574724 mov esi, [esp+0x48]
    c.eax = c.esp + 0x24u;  // 00574728 lea eax, [esp+0x24]
    Push(c, c.esi);  // 0057472C push esi
    Push(c, c.eax);  // 0057472D push eax
    CallAt(c, R32(0x922B20u), 0x00574734);  // 0057472E call [0x00922B20]
    c.ecx = R32(c.eax);  // 00574734 mov ecx, [eax]
    W32(c.esp + 0x14u, c.ecx);  // 00574736 mov [esp+0x14], ecx
    c.edx = R32(c.eax + 0x4u);  // 0057473A mov edx, [eax+0x04]
    c.ecx = R32(c.esp + 0x4Cu);  // 0057473D mov ecx, [esp+0x4C]
    W32(c.esp + 0x18u, c.edx);  // 00574741 mov [esp+0x18], edx
    c.eax = R32(c.eax + 0x8u);  // 00574745 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 00574748 push ecx
    c.edx = c.esp + 0x3Cu;  // 00574749 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 0057474D push edx
    W32(c.esp + 0x24u, c.eax);  // 0057474E mov [esp+0x24], eax
    CallAt(c, R32(0x922B20u), 0x00574758);  // 00574752 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00574758 mov ecx, [eax]
    W32(c.esp + 0x28u, c.ecx);  // 0057475A mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x4u);  // 0057475E mov edx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.edx);  // 00574761 mov [esp+0x2C], edx
    c.eax = R32(c.eax + 0x8u);  // 00574765 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x1Cu;  // 00574768 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0057476C push ecx
    c.edx = c.esp + 0x2Cu;  // 0057476D lea edx, [esp+0x2C]
    Push(c, c.edx);  // 00574771 push edx
    W32(c.esp + 0x38u, c.eax);  // 00574772 mov [esp+0x38], eax
    CallAt(c, R32(0x92226Cu), 0x0057477C);  // 00574776 call [0x0092226C]
    c.eax = R32(0x921E54u);  // 0057477C mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0xBB4u);  // 00574781 mov ecx, [eax+0xBB4]
    FstpF(c, c.esp + 0x1Cu);  // 00574787 fstp [esp+0x1C]
    Push(c, c.esi);  // 0057478B push esi
    W32(c.esp + 0x64u, c.ecx);  // 0057478C mov [esp+0x64], ecx
    CallAt(c, 0x0011DB20, 0x00574795);  // 00574790 call 0x0011DB20
    c.esi = c.eax;  // 00574795 mov esi, eax
    c.esp = c.esp + 0x1Cu;  // 00574797 add esp, 0x1C
    if (c.esi == 0) {  // 0057479C jnz 0x005747A3
        c.esi = 0x922E94u;  // 0057479E mov esi, 0x922E94
    }
    Push(c, 0xD41BEA7Eu);  // 005747A3 push 0xD41BEA7E
    c.ecx = c.esi;  // 005747A8 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005747AF);  // 005747AA call 0x0011DB70
    if (c.eax == 0) {  // 005747B1 jnz 0x005747C5
        c.eax = R32(0x922EC0u);  // 005747B3 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 005747B8 push eax
        Push(c, 0xD41BEA7Eu);  // 005747B9 push 0xD41BEA7E
        c.ecx = c.esi;  // 005747BE mov ecx, esi
        CallAt(c, 0x0011EA10, 0x005747C5);  // 005747C0 call 0x0011EA10
    }
    if (R32(c.eax) == 0x0u) {  // 005747C8 jnz 0x005747DA
        c.edx = R32(0x921E54u);  // 005747CA mov edx, [0x00921E54]
        c.eax = R32(c.edx + 0xC80u);  // 005747D0 mov eax, [edx+0xC80]
        W32(c.esp + 0x48u, c.eax);  // 005747D6 mov [esp+0x48], eax
    }
    LoadSS(c, 0, R32(c.esp + 0x48u));  // 005747DA movss xmm0, dword ptr [esp+0x48]
    c.edx = R32(c.esp + 0x4u);  // 005747E0 mov edx, [esp+0x04]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[0].f[0]);  // 005747E4 mulss xmm0, xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 005747E8 movss [esp+0x48], xmm0
    c.ecx = R32(c.esp + 0x48u);  // 005747EE mov ecx, [esp+0x48]
    W32(c.esp + 0x48u, c.ecx);  // 005747F2 mov [esp+0x48], ecx
    LoadSS(c, 1, R32(c.esp + 0x48u));  // 005747F6 movss xmm1, dword ptr [esp+0x48]
    W32(c.esp + 0x8u, c.edx);  // 005747FC mov [esp+0x08], edx
    if (c.xmm[1].f[0] > F(c.esp + 0x8u)) {  // 00574805 jbe 0x0057480E
        c.eax = 0x1u;  // 00574807 mov eax, 0x01
        goto loc_00574810;  // 0057480C jmp 0x00574810
    }
    c.eax = 0u;  // 0057480E xor eax, eax
loc_00574810:
    c.xmm[1] = X86Xmm{};  // 00574810 xorps xmm1, xmm1
    c.xmm[2].f[0] = float(int32_t(c.eax));  // 00574813 cvtsi2ss xmm2, eax
    SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], c.xmm[1].f[0]));  // 0057481A lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    c.eax = R32(c.esp + 0x40u);  // 0057481E mov eax, [esp+0x40]
    if (EvenParity(ua & ub)) {  // 00574822 jnp 0x00574843
        LoadSS(c, 1, R32(c.esp + 0x4u));  // 00574824 movss xmm1, dword ptr [esp+0x04]
        c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[0].f[0];  // 0057482A divss xmm1, xmm0
        LoadSS(c, 0, R32(0x83EB20u));  // 0057482E movss xmm0, dword ptr [0x0083EB20]
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 00574836 subss xmm0, xmm1
        W32(c.eax, c.xmm[0].u[0]);  // 0057483A movss [eax], xmm0
        c.esi = Pop(c);  // 0057483E pop esi
        c.esp = c.esp + 0x38u;  // 0057483F add esp, 0x38
        return Ret(c);  // 00574842 ret
    }
    W32(c.eax, c.xmm[1].u[0]);  // 00574843 movss [eax], xmm1
    c.esi = Pop(c);  // 00574847 pop esi
    c.esp = c.esp + 0x38u;  // 00574848 add esp, 0x38
    return Ret(c);  // 0057484B ret
}

// LevelScript_liberator_CallFunctionByHash (00574850): calls Scr_AddThreadImport, Scr_StartThread_ent_ent_i_PROLOGUE, Scr_StartThread_ent_i_ent_PROLOGUE, Scr_StartThread_ent_ent_PROLOGUE
void LevelScript_liberator_CallFunctionByHash(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00574850 mov eax, [esp+0x04]
    if (c.eax <= 0x75B21E35u) {  // 00574859 jnbe 0x005749F9
        if (c.eax != 0x75B21E35u) {  // 0057485F jz 0x005749D8
            if (c.eax <= 0x37332270u) {  // 0057486A jnbe 0x00574951
                if (c.eax != 0x37332270u) {  // 00574870 jz 0x00574944
                    if (c.eax <= 0x515C11Cu) {  // 0057487B jnbe 0x005748D6
                        if (c.eax != 0x515C11Cu) {  // 0057487D jz 0x005748B5
                            if (c.eax != 0x24380Au) {  // 00574884 jz 0x005748A3
                                if (c.eax != 0x3305D88u) goto loc_00574B4B;  // 0057488B jnz 0x00574B4B
                                c.eax = c.esp + 0xCu;  // 00574891 lea eax, [esp+0x0C]
                                Push(c, c.eax);  // 00574895 push eax
                                Push(c, c.ecx);  // 00574896 push ecx
                                c.eax = c.esp;  // 00574897 mov eax, esp
                                Push(c, 0x1288E0u);  // 00574899 push 0x1288E0
                                goto loc_00574B0A;  // 0057489E jmp 0x00574B0A
                            }
                            c.edx = c.esp + 0xCu;  // 005748A3 lea edx, [esp+0x0C]
                            Push(c, c.edx);  // 005748A7 push edx
                            Push(c, c.ecx);  // 005748A8 push ecx
                            c.eax = c.esp;  // 005748A9 mov eax, esp
                            Push(c, 0x19B6B0u);  // 005748AB push 0x19B6B0
                            goto loc_00574B0A;  // 005748B0 jmp 0x00574B0A
                        }
                        c.edx = R32(c.esp + 0x8u);  // 005748B5 mov edx, [esp+0x08]
                        Push(c, c.ecx);  // 005748B9 push ecx
                        c.eax = c.esp;  // 005748BA mov eax, esp
                        Push(c, 0x14F560u);  // 005748BC push 0x14F560
                        Push(c, 0x0u);  // 005748C1 push 0x00
                        Push(c, 0x0u);  // 005748C3 push 0x00
                        Push(c, 0x0u);  // 005748C5 push 0x00
                        Push(c, 0x0u);  // 005748C7 push 0x00
                        W32(c.eax, c.edx);  // 005748C9 mov [eax], edx
                        CallAt(c, 0x0011A910, 0x005748D0);  // 005748CB call 0x0011A910
                        c.esp = c.esp + 0x18u;  // 005748D0 add esp, 0x18
                        SetLow8(c.eax, 0x1u);  // 005748D3 mov al, 0x01
                        return Ret(c);  // 005748D5 ret
                    }
                    if (c.eax != 0xBC95135u) {  // 005748DB jz 0x0057491D
                        if (c.eax != 0x3628E4EBu) goto loc_00574B4B;  // 005748E2 jnz 0x00574B4B
                        c.eax = uint32_t(sse_cvtt(F(c.esp + 0x14u)));  // 005748E8 cvttss2si eax, [esp+0x14]
                        c.ecx = c.esp + 0x4u;  // 005748EE lea ecx, [esp+0x04]
                        Push(c, c.ecx);  // 005748F2 push ecx
                        c.edx = c.esp + 0x10u;  // 005748F3 lea edx, [esp+0x10]
                        Push(c, c.edx);  // 005748F7 push edx
                        Push(c, c.ecx);  // 005748F8 push ecx
                        c.ecx = R32(c.esp + 0x14u);  // 005748F9 mov ecx, [esp+0x14]
                        W32(c.esp + 0x10u, c.eax);  // 005748FD mov [esp+0x10], eax
                        c.eax = c.esp;  // 00574901 mov eax, esp
                        Push(c, 0x123C00u);  // 00574903 push 0x123C00
                        Push(c, 0x0u);  // 00574908 push 0x00
                        Push(c, 0x0u);  // 0057490A push 0x00
                        Push(c, 0x0u);  // 0057490C push 0x00
                        Push(c, 0x0u);  // 0057490E push 0x00
                        W32(c.eax, c.ecx);  // 00574910 mov [eax], ecx
                        CallAt(c, 0x0045AD90, 0x00574917);  // 00574912 call 0x0045AD90
                        c.esp = c.esp + 0x20u;  // 00574917 add esp, 0x20
                        SetLow8(c.eax, 0x1u);  // 0057491A mov al, 0x01
                        return Ret(c);  // 0057491C ret
                    }
                    c.edx = uint32_t(sse_cvtt(F(c.esp + 0x14u)));  // 0057491D cvttss2si edx, [esp+0x14]
                    c.eax = c.esp + 0xCu;  // 00574923 lea eax, [esp+0x0C]
                    Push(c, c.eax);  // 00574927 push eax
                    c.ecx = c.esp + 0x8u;  // 00574928 lea ecx, [esp+0x08]
                    Push(c, c.ecx);  // 0057492C push ecx
                    Push(c, c.ecx);  // 0057492D push ecx
                    W32(c.esp + 0x10u, c.edx);  // 0057492E mov [esp+0x10], edx
                    c.edx = R32(c.esp + 0x14u);  // 00574932 mov edx, [esp+0x14]
                    c.eax = c.esp;  // 00574936 mov eax, esp
                    W32(c.eax, c.edx);  // 00574938 mov [eax], edx
                    Push(c, 0x19B540u);  // 0057493A push 0x19B540
                    goto loc_00574A99;  // 0057493F jmp 0x00574A99
                }
                Push(c, c.ecx);  // 00574944 push ecx
                c.eax = c.esp;  // 00574945 mov eax, esp
                Push(c, 0x128FF0u);  // 00574947 push 0x128FF0
                goto loc_00574B56;  // 0057494C jmp 0x00574B56
            }
            if (c.eax <= 0x526D4537u) {  // 00574956 jnbe 0x005749C0
                if (c.eax != 0x526D4537u) {  // 00574958 jz 0x0057499F
                    if (c.eax != 0x3A523A33u) {  // 0057495F jz 0x0057498D
                        if (c.eax != 0x4D100B0Fu) goto loc_00574B4B;  // 00574966 jnz 0x00574B4B
                        c.edx = R32(c.esp + 0x8u);  // 0057496C mov edx, [esp+0x08]
                        Push(c, c.ecx);  // 00574970 push ecx
                        c.eax = c.esp;  // 00574971 mov eax, esp
                        Push(c, 0x130B50u);  // 00574973 push 0x130B50
                        Push(c, 0x0u);  // 00574978 push 0x00
                        Push(c, 0x0u);  // 0057497A push 0x00
                        Push(c, 0x0u);  // 0057497C push 0x00
                        Push(c, 0x0u);  // 0057497E push 0x00
                        W32(c.eax, c.edx);  // 00574980 mov [eax], edx
                        CallAt(c, 0x0011A910, 0x00574987);  // 00574982 call 0x0011A910
                        c.esp = c.esp + 0x18u;  // 00574987 add esp, 0x18
                        SetLow8(c.eax, 0x1u);  // 0057498A mov al, 0x01
                        return Ret(c);  // 0057498C ret
                    }
                    c.eax = c.esp + 0xCu;  // 0057498D lea eax, [esp+0x0C]
                    Push(c, c.eax);  // 00574991 push eax
                    Push(c, c.ecx);  // 00574992 push ecx
                    c.eax = c.esp;  // 00574993 mov eax, esp
                    Push(c, 0x19B440u);  // 00574995 push 0x19B440
                    goto loc_00574B0A;  // 0057499A jmp 0x00574B0A
                }
                c.edx = R32(c.esp + 0x8u);  // 0057499F mov edx, [esp+0x08]
                Push(c, c.ecx);  // 005749A3 push ecx
                c.eax = c.esp;  // 005749A4 mov eax, esp
                Push(c, 0x18C190u);  // 005749A6 push 0x18C190
                Push(c, 0x0u);  // 005749AB push 0x00
                Push(c, 0x0u);  // 005749AD push 0x00
                Push(c, 0x0u);  // 005749AF push 0x00
                Push(c, 0x0u);  // 005749B1 push 0x00
                W32(c.eax, c.edx);  // 005749B3 mov [eax], edx
                CallAt(c, 0x0011A910, 0x005749BA);  // 005749B5 call 0x0011A910
                c.esp = c.esp + 0x18u;  // 005749BA add esp, 0x18
                SetLow8(c.eax, 0x1u);  // 005749BD mov al, 0x01
                return Ret(c);  // 005749BF ret
            }
            if (c.eax != 0x6E3830C1u) goto loc_00574B4B;  // 005749C5 jnz 0x00574B4B
            Push(c, c.ecx);  // 005749CB push ecx
            c.eax = c.esp;  // 005749CC mov eax, esp
            Push(c, 0x154990u);  // 005749CE push 0x154990
            goto loc_00574B56;  // 005749D3 jmp 0x00574B56
        }
        c.edx = R32(c.esp + 0x8u);  // 005749D8 mov edx, [esp+0x08]
        Push(c, c.ecx);  // 005749DC push ecx
        c.eax = c.esp;  // 005749DD mov eax, esp
        Push(c, 0x137D60u);  // 005749DF push 0x137D60
        Push(c, 0x0u);  // 005749E4 push 0x00
        Push(c, 0x0u);  // 005749E6 push 0x00
        Push(c, 0x0u);  // 005749E8 push 0x00
        Push(c, 0x0u);  // 005749EA push 0x00
        W32(c.eax, c.edx);  // 005749EC mov [eax], edx
        CallAt(c, 0x0011A910, 0x005749F3);  // 005749EE call 0x0011A910
        c.esp = c.esp + 0x18u;  // 005749F3 add esp, 0x18
        SetLow8(c.eax, 0x1u);  // 005749F6 mov al, 0x01
        return Ret(c);  // 005749F8 ret
    }
    if (c.eax > 0x9EECE3FEu) goto loc_00574AD7;  // 005749FE jnbe 0x00574AD7
    if (c.eax == 0x9EECE3FEu) goto loc_00574ACD;  // 00574A04 jz 0x00574ACD
    if (c.eax <= 0x82A4A831u) {  // 00574A0F jnbe 0x00574A65
        if (c.eax != 0x82A4A831u) {  // 00574A11 jz 0x00574A44
            if (c.eax != 0x7803136Cu) {  // 00574A18 jz 0x00574A32
                if (c.eax != 0x7BDB8BFDu) goto loc_00574B4B;  // 00574A1F jnz 0x00574B4B
                Push(c, c.ecx);  // 00574A25 push ecx
                c.eax = c.esp;  // 00574A26 mov eax, esp
                Push(c, 0x138BA0u);  // 00574A28 push 0x138BA0
                goto loc_00574B56;  // 00574A2D jmp 0x00574B56
            }
            c.edx = c.esp + 0xCu;  // 00574A32 lea edx, [esp+0x0C]
            Push(c, c.edx);  // 00574A36 push edx
            Push(c, c.ecx);  // 00574A37 push ecx
            c.eax = c.esp;  // 00574A38 mov eax, esp
            Push(c, 0x19B760u);  // 00574A3A push 0x19B760
            goto loc_00574B0A;  // 00574A3F jmp 0x00574B0A
        }
        c.edx = R32(c.esp + 0x8u);  // 00574A44 mov edx, [esp+0x08]
        Push(c, c.ecx);  // 00574A48 push ecx
        c.eax = c.esp;  // 00574A49 mov eax, esp
        Push(c, 0x1BE170u);  // 00574A4B push 0x1BE170
        Push(c, 0x0u);  // 00574A50 push 0x00
        Push(c, 0x0u);  // 00574A52 push 0x00
        Push(c, 0x0u);  // 00574A54 push 0x00
        Push(c, 0x0u);  // 00574A56 push 0x00
        W32(c.eax, c.edx);  // 00574A58 mov [eax], edx
        CallAt(c, 0x0011A910, 0x00574A5F);  // 00574A5A call 0x0011A910
        c.esp = c.esp + 0x18u;  // 00574A5F add esp, 0x18
        SetLow8(c.eax, 0x1u);  // 00574A62 mov al, 0x01
        return Ret(c);  // 00574A64 ret
    }
    if (c.eax == 0x9537FF97u) goto loc_00574AAC;  // 00574A6A jz 0x00574AAC
    if (c.eax != 0x9AF90F54u) goto loc_00574B4B;  // 00574A71 jnz 0x00574B4B
    c.eax = uint32_t(sse_cvtt(F(c.esp + 0x14u)));  // 00574A77 cvttss2si eax, [esp+0x14]
    c.ecx = c.esp + 0xCu;  // 00574A7D lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00574A81 push ecx
    c.edx = c.esp + 0x8u;  // 00574A82 lea edx, [esp+0x08]
    Push(c, c.edx);  // 00574A86 push edx
    Push(c, c.ecx);  // 00574A87 push ecx
    c.ecx = R32(c.esp + 0x14u);  // 00574A88 mov ecx, [esp+0x14]
    W32(c.esp + 0x10u, c.eax);  // 00574A8C mov [esp+0x10], eax
    c.eax = c.esp;  // 00574A90 mov eax, esp
    W32(c.eax, c.ecx);  // 00574A92 mov [eax], ecx
    Push(c, 0x19B390u);  // 00574A94 push 0x19B390
loc_00574A99:
    Push(c, 0x0u);  // 00574A99 push 0x00
    Push(c, 0x0u);  // 00574A9B push 0x00
    Push(c, 0x0u);  // 00574A9D push 0x00
    Push(c, 0x0u);  // 00574A9F push 0x00
    CallAt(c, 0x0045BBB0, 0x00574AA6);  // 00574AA1 call 0x0045BBB0
    c.esp = c.esp + 0x20u;  // 00574AA6 add esp, 0x20
    SetLow8(c.eax, 0x1u);  // 00574AA9 mov al, 0x01
    return Ret(c);  // 00574AAB ret
loc_00574AAC:
    c.edx = R32(c.esp + 0x8u);  // 00574AAC mov edx, [esp+0x08]
    Push(c, c.ecx);  // 00574AB0 push ecx
    c.eax = c.esp;  // 00574AB1 mov eax, esp
    Push(c, 0x120E40u);  // 00574AB3 push 0x120E40
    Push(c, 0x0u);  // 00574AB8 push 0x00
    Push(c, 0x0u);  // 00574ABA push 0x00
    Push(c, 0x0u);  // 00574ABC push 0x00
    Push(c, 0x0u);  // 00574ABE push 0x00
    W32(c.eax, c.edx);  // 00574AC0 mov [eax], edx
    CallAt(c, 0x0011A910, 0x00574AC7);  // 00574AC2 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 00574AC7 add esp, 0x18
    SetLow8(c.eax, 0x1u);  // 00574ACA mov al, 0x01
    return Ret(c);  // 00574ACC ret
loc_00574ACD:
    Push(c, c.ecx);  // 00574ACD push ecx
    c.eax = c.esp;  // 00574ACE mov eax, esp
    Push(c, 0x14F000u);  // 00574AD0 push 0x14F000
    goto loc_00574B56;  // 00574AD5 jmp 0x00574B56
loc_00574AD7:
    if (c.eax > 0xFEB3A855u) goto loc_00574B44;  // 00574ADC jnbe 0x00574B44
    if (c.eax == 0xFEB3A855u) goto loc_00574B23;  // 00574ADE jz 0x00574B23
    if (c.eax != 0xADBE0D94u) {  // 00574AE5 jz 0x00574AFD
        if (c.eax != 0xC3A3968Au) goto loc_00574B4B;  // 00574AEC jnz 0x00574B4B
        c.edx = c.esp + 0xCu;  // 00574AEE lea edx, [esp+0x0C]
        Push(c, c.edx);  // 00574AF2 push edx
        Push(c, c.ecx);  // 00574AF3 push ecx
        c.eax = c.esp;  // 00574AF4 mov eax, esp
        Push(c, 0x18C0B0u);  // 00574AF6 push 0x18C0B0
        goto loc_00574B0A;  // 00574AFB jmp 0x00574B0A
    }
    c.edx = c.esp + 0xCu;  // 00574AFD lea edx, [esp+0x0C]
    Push(c, c.edx);  // 00574B01 push edx
    Push(c, c.ecx);  // 00574B02 push ecx
    c.eax = c.esp;  // 00574B03 mov eax, esp
    Push(c, 0x181CF0u);  // 00574B05 push 0x181CF0
loc_00574B0A:
    c.ecx = R32(c.esp + 0x14u);  // 00574B0A mov ecx, [esp+0x14]
    Push(c, 0x0u);  // 00574B0E push 0x00
    Push(c, 0x0u);  // 00574B10 push 0x00
    Push(c, 0x0u);  // 00574B12 push 0x00
    Push(c, 0x0u);  // 00574B14 push 0x00
    W32(c.eax, c.ecx);  // 00574B16 mov [eax], ecx
    CallAt(c, 0x0045A6D0, 0x00574B1D);  // 00574B18 call 0x0045A6D0
    c.esp = c.esp + 0x1Cu;  // 00574B1D add esp, 0x1C
    SetLow8(c.eax, 0x1u);  // 00574B20 mov al, 0x01
    return Ret(c);  // 00574B22 ret
loc_00574B23:
    c.edx = R32(c.esp + 0x8u);  // 00574B23 mov edx, [esp+0x08]
    Push(c, c.ecx);  // 00574B27 push ecx
    c.eax = c.esp;  // 00574B28 mov eax, esp
    Push(c, 0x120B00u);  // 00574B2A push 0x120B00
    Push(c, 0x0u);  // 00574B2F push 0x00
    Push(c, 0x0u);  // 00574B31 push 0x00
    Push(c, 0x0u);  // 00574B33 push 0x00
    Push(c, 0x0u);  // 00574B35 push 0x00
    W32(c.eax, c.edx);  // 00574B37 mov [eax], edx
    CallAt(c, 0x0011A910, 0x00574B3E);  // 00574B39 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 00574B3E add esp, 0x18
    SetLow8(c.eax, 0x1u);  // 00574B41 mov al, 0x01
    return Ret(c);  // 00574B43 ret
loc_00574B44:
    if (c.eax == 0xFF04651Eu) goto loc_00574B4E;  // 00574B49 jz 0x00574B4E
loc_00574B4B:
    SetLow8(c.eax, 0u);  // 00574B4B xor al, al
    return Ret(c);  // 00574B4D ret
loc_00574B4E:
    Push(c, c.ecx);  // 00574B4E push ecx
    c.eax = c.esp;  // 00574B4F mov eax, esp
    Push(c, 0x122CF0u);  // 00574B51 push 0x122CF0
loc_00574B56:
    c.ecx = R32(c.esp + 0x10u);  // 00574B56 mov ecx, [esp+0x10]
    Push(c, 0x0u);  // 00574B5A push 0x00
    Push(c, 0x0u);  // 00574B5C push 0x00
    Push(c, 0x0u);  // 00574B5E push 0x00
    Push(c, 0x0u);  // 00574B60 push 0x00
    W32(c.eax, c.ecx);  // 00574B62 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x00574B69);  // 00574B64 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 00574B69 add esp, 0x18
    SetLow8(c.eax, 0x1u);  // 00574B6C mov al, 0x01
    return Ret(c);  // 00574B6E ret
}

// BroLvl_liberator_DeleteGarbage (00575140): the "garbage" entities read and each deleted; the texts garbage; calls ScriptString_FromText, Scr_GetArgStrings, ScriptString_Release, DynArray_Resize, Scr_Free; the script interface's 0x922540; a loop; an SEH frame
void BroLvl_liberator_DeleteGarbage(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00575140 push 0xFFFFFFFF
    Push(c, 0x34C6C9u);  // 00575142 push 0x34C6C9
    c.eax = R32(c.fs_base);  // 00575147 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0057514D push eax
    W32(c.fs_base, c.esp);  // 0057514E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 00575155 sub esp, 0x10
    Push(c, c.ebx);  // 00575158 push ebx
    c.ebx = 0u;  // 00575159 xor ebx, ebx
    Push(c, c.esi);  // 0057515B push esi
    W32(c.esp + 0xCu, c.ebx);  // 0057515C mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 00575160 mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 00575164 mov [esp+0x14], ebx
    Push(c, 0x7F8AD4u);  // 00575168 push 0x7F8AD4
    c.ecx = c.esp + 0xCu;  // 0057516D lea ecx, [esp+0x0C]
    W32(c.esp + 0x24u, c.ebx);  // 00575171 mov [esp+0x24], ebx
    CallAt(c, 0x0011EB50, 0x0057517A);  // 00575175 call 0x0011EB50
    Push(c, c.ebx);  // 0057517A push ebx
    c.edx = c.esp + 0x10u;  // 0057517B lea edx, [esp+0x10]
    Push(c, c.edx);  // 0057517F push edx
    c.ecx = 0x2D36ED4Eu;  // 00575180 mov ecx, 0x2D36ED4E
    Push(c, c.ecx);  // 00575185 push ecx
    Push(c, c.eax);  // 00575186 push eax
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 00575187 mov byte ptr [esp+0x30], 0x01
    CallAt(c, 0x0011F5D0, 0x00575191);  // 0057518C call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00575191 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 00575194 lea ecx, [esp+0x08]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 00575198 mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x005751A1);  // 0057519C call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 005751A1 mov ecx, [esp+0x14]
    c.eax = 0u;  // 005751A5 xor eax, eax
    c.esi = 0u;  // 005751A7 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 005751AB setnle al
    if (c.eax == c.ebx) goto loc_005751F3;  // 005751B0 jz 0x005751F3
loc_005751B2:
    if (c.esi < c.ecx) {  // 005751B4 jnb 0x005751BF
        c.eax = R32(c.esp + 0xCu);  // 005751B6 mov eax, [esp+0x0C]
        c.eax = c.eax + c.esi * 4;  // 005751BA lea eax, [eax+esi*4]
        goto loc_005751D7;  // 005751BD jmp 0x005751D7
    }
    c.eax = c.esi + 0x1u;  // 005751BF lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 005751C2 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 005751C5 push ecx
    Push(c, c.eax);  // 005751C6 push eax
    c.ecx = c.esp + 0x14u;  // 005751C7 lea ecx, [esp+0x14]
    CallAt(c, 0x00015A90, 0x005751D0);  // 005751CB call 0x00015A90
    c.edx = R32(c.esp + 0xCu);  // 005751D0 mov edx, [esp+0x0C]
    c.eax = c.edx + c.esi * 4;  // 005751D4 lea eax, [edx+esi*4]
loc_005751D7:
    c.eax = R32(c.eax);  // 005751D7 mov eax, [eax]
    Push(c, c.eax);  // 005751D9 push eax
    CallAt(c, R32(0x922540u), 0x005751E0);  // 005751DA call [0x00922540]
    c.ecx = R32(c.esp + 0x18u);  // 005751E0 mov ecx, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 005751E4 add esp, 0x04
    c.esi = c.esi + 1u;  // 005751E7 inc esi
    c.eax = 0u;  // 005751E8 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 005751EC setl al
    if (c.eax != c.ebx) goto loc_005751B2;  // 005751F1 jnz 0x005751B2
loc_005751F3:
    c.eax = R32(c.esp + 0xCu);  // 005751F3 mov eax, [esp+0x0C]
    c.esi = Pop(c);  // 005751F7 pop esi
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 005751FA mov dword ptr [esp+0x1C], 0xFFFFFFFF
    c.ebx = Pop(c);  // 00575202 pop ebx
    if (ua != ub) {  // 00575203 jz 0x0057520E
        Push(c, c.eax);  // 00575205 push eax
        CallAt(c, 0x002F5E10, 0x0057520B);  // 00575206 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0057520B add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x10u);  // 0057520E mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 00575212 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 00575219 add esp, 0x1C
    return Ret(c);  // 0057521C ret
}

// BroLvl_liberator_StartThreadLoop (005756C8): a piece of Scr_StartThread_ent_LIBEATOR (+0x2F8); 0x922564 and 0x9221A4 on each entity, then a thread import; calls DynArray_Resize, Scr_AddThreadImport; the script interface's 0x922564, 0x9221A4; a loop
void BroLvl_liberator_StartThreadLoop(X86Context& c) {
    c.esp = c.esp;  // 005756C8 lea esp, [esp]
loc_005756D0:
    c.edi = R32(0x921E54u);  // 005756D0 mov edi, [0x00921E54]
    c.eax = R32(c.edi + 0xAE8u);  // 005756D6 mov eax, [edi+0xAE8]
    c.edi = c.edi + 0xAE0u;  // 005756DC add edi, 0xAE0
    if (c.esi < c.eax) {  // 005756E4 jnb 0x005756ED
        c.eax = R32(c.edi);  // 005756E6 mov eax, [edi]
        c.eax = c.eax + c.esi * 4;  // 005756E8 lea eax, [eax+esi*4]
        goto loc_00575701;  // 005756EB jmp 0x00575701
    }
    c.eax = c.esi + 0x1u;  // 005756ED lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 005756F0 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 005756F3 push ecx
    Push(c, c.eax);  // 005756F4 push eax
    c.ecx = c.edi;  // 005756F5 mov ecx, edi
    CallAt(c, 0x00015A90, 0x005756FC);  // 005756F7 call 0x00015A90
    c.edx = R32(c.edi);  // 005756FC mov edx, [edi]
    c.eax = c.edx + c.esi * 4;  // 005756FE lea eax, [edx+esi*4]
loc_00575701:
    c.eax = R32(c.eax);  // 00575701 mov eax, [eax]
    Push(c, c.eax);  // 00575703 push eax
    CallAt(c, R32(0x922564u), 0x0057570A);  // 00575704 call [0x00922564]
    c.esp = c.esp + 0x4u;  // 0057570A add esp, 0x04
    c.esi = c.esi + 1u;  // 0057570D inc esi
    if (int32_t(c.esi) < int32_t(0xDu)) goto loc_005756D0;  // 00575711 jl 0x005756D0
    c.eax = R32(0x921E54u);  // 00575713 mov eax, [0x00921E54]
    if (c.eax != 0) {  // 0057571A jz 0x00575721
        c.eax = c.eax + 0x4u;  // 0057571C add eax, 0x04
        goto loc_00575723;  // 0057571F jmp 0x00575723
    }
    c.eax = 0u;  // 00575721 xor eax, eax
loc_00575723:
    c.ecx = R32(c.eax);  // 00575723 mov ecx, [eax]
    Push(c, 0x418CF5Eu);  // 00575725 push 0x418CF5E
    Push(c, c.ecx);  // 0057572A push ecx
    CallAt(c, R32(0x9221A4u), 0x00575731);  // 0057572B call [0x009221A4]
    c.eax = R32(0x921E54u);  // 00575731 mov eax, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 00575736 add esp, 0x08
    if (c.eax != 0) {  // 0057573B jz 0x00575742
        c.eax = c.eax + 0x4u;  // 0057573D add eax, 0x04
        goto loc_00575744;  // 00575740 jmp 0x00575744
    }
    c.eax = 0u;  // 00575742 xor eax, eax
loc_00575744:
    c.edx = R32(c.eax);  // 00575744 mov edx, [eax]
    Push(c, c.ecx);  // 00575746 push ecx
    c.ecx = c.esp;  // 00575747 mov ecx, esp
    Push(c, 0x582480u);  // 00575749 push 0x582480
    Push(c, 0x0u);  // 0057574E push 0x00
    Push(c, 0x0u);  // 00575750 push 0x00
    Push(c, 0x0u);  // 00575752 push 0x00
    Push(c, 0x0u);  // 00575754 push 0x00
    W32(c.ecx, c.edx);  // 00575756 mov [ecx], edx
    CallAt(c, 0x0011A910, 0x0057575D);  // 00575758 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0057575D add esp, 0x18
    c.edi = Pop(c);  // 00575760 pop edi
    c.esi = Pop(c);  // 00575761 pop esi
    return Ret(c);  // 00575762 ret
}

// BroLvl_liberator_ThreadLoop576A2D (00576A2D): a piece of FUN_00576550 (+0x4DD); 0x922568 and 0x9221A4 on each entity and a thread started; calls DynArray_Resize; the script interface's 0x922568, 0x9221A4, 0x922928, 0x92216C; a loop
void BroLvl_liberator_ThreadLoop576A2D(X86Context& c) {
    c.ecx = c.ecx;  // 00576A2D lea ecx, [ecx]
loc_00576A30:
    if (c.esi != 0x2u) {  // 00576A33 jz 0x00576A3A
        if (c.esi != 0x3u) goto loc_00576A41;  // 00576A38 jnz 0x00576A41
    }
    c.esi = 0x4u;  // 00576A3A mov esi, 0x04
    goto loc_00576A4B;  // 00576A3F jmp 0x00576A4B
loc_00576A41:
    if (c.esi != 0xAu) goto loc_00576A4B;  // 00576A44 jnz 0x00576A4B
    c.esi = 0xBu;  // 00576A46 mov esi, 0x0B
loc_00576A4B:
    c.edi = R32(0x921E54u);  // 00576A4B mov edi, [0x00921E54]
    c.eax = R32(c.edi + 0xAE8u);  // 00576A51 mov eax, [edi+0xAE8]
    c.edi = c.edi + 0xAE0u;  // 00576A57 add edi, 0xAE0
    if (c.esi >= c.eax) {  // 00576A5F jb 0x00576A70
        c.edx = c.esi + 0x4u;  // 00576A61 lea edx, [esi+0x04]
        Push(c, c.edx);  // 00576A64 push edx
        c.eax = c.esi + 0x1u;  // 00576A65 lea eax, [esi+0x01]
        Push(c, c.eax);  // 00576A68 push eax
        c.ecx = c.edi;  // 00576A69 mov ecx, edi
        CallAt(c, 0x00015A90, 0x00576A70);  // 00576A6B call 0x00015A90
    }
    c.ecx = R32(c.edi);  // 00576A70 mov ecx, [edi]
    c.edx = R32(c.ecx + c.esi * 4);  // 00576A72 mov edx, [ecx+esi*4]
    c.eax = c.ecx + c.esi * 4;  // 00576A75 lea eax, [ecx+esi*4]
    Push(c, c.edx);  // 00576A78 push edx
    CallAt(c, R32(0x922568u), 0x00576A7F);  // 00576A79 call [0x00922568]
    c.esp = c.esp + 0x4u;  // 00576A7F add esp, 0x04
    c.esi = c.esi + 1u;  // 00576A82 inc esi
    if (int32_t(c.esi) < int32_t(0xCu)) goto loc_00576A30;  // 00576A86 jl 0x00576A30
    c.eax = R32(0x921E54u);  // 00576A88 mov eax, [0x00921E54]
    if (c.eax != 0) {  // 00576A8F jz 0x00576A96
        c.eax = c.eax + 0x4u;  // 00576A91 add eax, 0x04
        goto loc_00576A98;  // 00576A94 jmp 0x00576A98
    }
    c.eax = 0u;  // 00576A96 xor eax, eax
loc_00576A98:
    c.eax = R32(c.eax);  // 00576A98 mov eax, [eax]
    Push(c, 0xBDC1533u);  // 00576A9A push 0xBDC1533
    Push(c, c.eax);  // 00576A9F push eax
    CallAt(c, R32(0x9221A4u), 0x00576AA6);  // 00576AA0 call [0x009221A4]
    c.eax = R32(0x921E54u);  // 00576AA6 mov eax, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 00576AAB add esp, 0x08
    if (c.eax != 0) {  // 00576AB0 jz 0x00576AB7
        c.eax = c.eax + 0x4u;  // 00576AB2 add eax, 0x04
        goto loc_00576AB9;  // 00576AB5 jmp 0x00576AB9
    }
    c.eax = 0u;  // 00576AB7 xor eax, eax
loc_00576AB9:
    c.ecx = R32(c.eax);  // 00576AB9 mov ecx, [eax]
    Push(c, 0x4BEBC305u);  // 00576ABB push 0x4BEBC305
    Push(c, c.ecx);  // 00576AC0 push ecx
    CallAt(c, R32(0x9221A4u), 0x00576AC7);  // 00576AC1 call [0x009221A4]
    c.eax = R32(0x921E54u);  // 00576AC7 mov eax, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 00576ACC add esp, 0x08
    if (c.eax != 0) {  // 00576AD1 jz 0x00576AD8
        c.eax = c.eax + 0x4u;  // 00576AD3 add eax, 0x04
        goto loc_00576ADA;  // 00576AD6 jmp 0x00576ADA
    }
    c.eax = 0u;  // 00576AD8 xor eax, eax
loc_00576ADA:
    c.esi = R32(c.eax);  // 00576ADA mov esi, [eax]
    Push(c, 0xCu);  // 00576ADC push 0x0C
    CallAt(c, R32(0x922928u), 0x00576AE4);  // 00576ADE call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00576AE4 add esp, 0x04
    if (c.eax != 0) {  // 00576AE9 jz 0x00576AFD
        W32(c.eax, 0x7F5BA0u);  // 00576AEB mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x567E50u);  // 00576AF1 mov dword ptr [eax+0x04], 0x567E50
        W32(c.eax + 0x8u, c.esi);  // 00576AF8 mov [eax+0x08], esi
        goto loc_00576AFF;  // 00576AFB jmp 0x00576AFF
    }
    c.eax = 0u;  // 00576AFD xor eax, eax
loc_00576AFF:
    Push(c, 0x0u);  // 00576AFF push 0x00
    Push(c, c.eax);  // 00576B01 push eax
    Push(c, c.esi);  // 00576B02 push esi
    Push(c, 0x0u);  // 00576B03 push 0x00
    Push(c, 0x0u);  // 00576B05 push 0x00
    Push(c, 0x0u);  // 00576B07 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00576B0F);  // 00576B09 call [0x0092216C]
    c.ecx = R32(c.esp + 0x5Cu);  // 00576B0F mov ecx, [esp+0x5C]
    c.esp = c.esp + 0x18u;  // 00576B13 add esp, 0x18
    c.edi = Pop(c);  // 00576B16 pop edi
    c.esi = Pop(c);  // 00576B17 pop esi
    c.ebp = Pop(c);  // 00576B18 pop ebp
    W32(c.fs_base, c.ecx);  // 00576B19 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00576B20 pop ebx
    c.esp = c.esp + 0x40u;  // 00576B21 add esp, 0x40
    return Ret(c);  // 00576B24 ret
}

// BroLvl_liberator_SpawnScriptOriginKey (00577580): a script_origin spawned and stored in a key table field; the texts script_origin; calls ScriptString_FromText, ScriptString_Release, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set; the script interface's 0x922B20, 0x9222F0, 0x9224FC, 0x9221DC, 0x922928, 0x92216C; an SEH frame
void BroLvl_liberator_SpawnScriptOriginKey(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00577580 push 0xFFFFFFFF
    Push(c, 0x34C7CFu);  // 00577582 push 0x34C7CF
    c.eax = R32(c.fs_base);  // 00577587 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0057758D push eax
    W32(c.fs_base, c.esp);  // 0057758E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 00577595 sub esp, 0x1C
    Push(c, c.ebx);  // 00577598 push ebx
    Push(c, c.ebp);  // 00577599 push ebp
    Push(c, c.esi);  // 0057759A push esi
    Push(c, c.edi);  // 0057759B push edi
    Push(c, 0x83AB88u);  // 0057759C push 0x83AB88
    c.ecx = c.esp + 0x14u;  // 005775A1 lea ecx, [esp+0x14]
    W32(c.esp + 0x38u, 0x0u);  // 005775A5 mov dword ptr [esp+0x38], 0x00
    CallAt(c, 0x0011EB50, 0x005775B2);  // 005775AD call 0x0011EB50
    c.ebx = R32(c.esp + 0x40u);  // 005775B2 mov ebx, [esp+0x40]
    c.eax = c.esp + 0x20u;  // 005775B6 lea eax, [esp+0x20]
    Push(c, c.ebx);  // 005775BA push ebx
    Push(c, c.eax);  // 005775BB push eax
    W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 005775BC mov byte ptr [esp+0x3C], 0x01
    CallAt(c, R32(0x922B20u), 0x005775C7);  // 005775C1 call [0x00922B20]
    c.ecx = R32(c.eax);  // 005775C7 mov ecx, [eax]
    W32(c.esp + 0x1Cu, c.ecx);  // 005775C9 mov [esp+0x1C], ecx
    c.edx = R32(c.eax + 0x4u);  // 005775CD mov edx, [eax+0x04]
    W32(c.esp + 0x20u, c.edx);  // 005775D0 mov [esp+0x20], edx
    c.eax = R32(c.eax + 0x8u);  // 005775D4 mov eax, [eax+0x08]
    Push(c, 0x0u);  // 005775D7 push 0x00
    c.ecx = c.esp + 0x20u;  // 005775D9 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 005775DD push ecx
    c.edx = c.esp + 0x20u;  // 005775DE lea edx, [esp+0x20]
    Push(c, c.edx);  // 005775E2 push edx
    W32(c.esp + 0x30u, c.eax);  // 005775E3 mov [esp+0x30], eax
    CallAt(c, R32(0x9222F0u), 0x005775ED);  // 005775E7 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 005775ED add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005775F0 lea ecx, [esp+0x10]
    c.ebp = c.eax;  // 005775F4 mov ebp, eax
    W8(c.esp + 0x34u, uint8_t(0x0u));  // 005775F6 mov byte ptr [esp+0x34], 0x00
    CallAt(c, 0x0011D640, 0x00577600);  // 005775FB call 0x0011D640
    Push(c, c.ebx);  // 00577600 push ebx
    Push(c, c.ebp);  // 00577601 push ebp
    CallAt(c, R32(0x9224FCu), 0x00577608);  // 00577602 call [0x009224FC]
    Push(c, c.ebp);  // 00577608 push ebp
    CallAt(c, 0x0011DB20, 0x0057760E);  // 00577609 call 0x0011DB20
    c.esi = c.eax;  // 0057760E mov esi, eax
    c.esp = c.esp + 0xCu;  // 00577610 add esp, 0x0C
    if (c.esi == 0) {  // 00577615 jnz 0x0057761C
        c.esi = 0x922E94u;  // 00577617 mov esi, 0x922E94
    }
    Push(c, 0x3768B8u);  // 0057761C push 0x3768B8
    c.ecx = c.esi;  // 00577621 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00577628);  // 00577623 call 0x0011DB70
    c.edi = c.eax;  // 00577628 mov edi, eax
    if (c.edi == 0) {  // 0057762C jnz 0x00577642
        c.eax = R32(0x922EC0u);  // 0057762E mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00577633 push eax
        Push(c, 0x3768B8u);  // 00577634 push 0x3768B8
        c.ecx = c.esi;  // 00577639 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00577640);  // 0057763B call 0x0011EA10
        c.edi = c.eax;  // 00577640 mov edi, eax
    }
    Push(c, 0x0u);  // 00577642 push 0x00
    Push(c, 0x0u);  // 00577644 push 0x00
    Push(c, 0x0u);  // 00577646 push 0x00
    c.eax = c.esp + 0x50u;  // 00577648 lea eax, [esp+0x50]
    Push(c, c.eax);  // 0057764C push eax
    Push(c, c.ebp);  // 0057764D push ebp
    CallAt(c, R32(0x9221DCu), 0x00577654);  // 0057764E call [0x009221DC]
    W32(c.edi, c.eax);  // 00577654 mov [edi], eax
    c.eax = R32(0x921E54u);  // 00577656 mov eax, [0x00921E54]
    c.esp = c.esp + 0x14u;  // 0057765B add esp, 0x14
    if (c.eax != 0) {  // 00577660 jz 0x00577667
        c.eax = c.eax + 0x4u;  // 00577662 add eax, 0x04
        goto loc_00577669;  // 00577665 jmp 0x00577669
    }
    c.eax = 0u;  // 00577667 xor eax, eax
loc_00577669:
    c.esi = R32(c.eax);  // 00577669 mov esi, [eax]
    Push(c, 0x14u);  // 0057766B push 0x14
    CallAt(c, R32(0x922928u), 0x00577673);  // 0057766D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00577673 add esp, 0x04
    if (c.eax != 0) {  // 00577678 jz 0x00577692
        W32(c.eax, 0x7F4A10u);  // 0057767A mov dword ptr [eax], 0x7F4A10
        W32(c.eax + 0x4u, 0x56CC00u);  // 00577680 mov dword ptr [eax+0x04], 0x56CC00
        W32(c.eax + 0x8u, c.esi);  // 00577687 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ebx);  // 0057768A mov [eax+0x0C], ebx
        W32(c.eax + 0x10u, c.ebp);  // 0057768D mov [eax+0x10], ebp
        goto loc_00577694;  // 00577690 jmp 0x00577694
    }
    c.eax = 0u;  // 00577692 xor eax, eax
loc_00577694:
    Push(c, 0x0u);  // 00577694 push 0x00
    Push(c, c.eax);  // 00577696 push eax
    Push(c, c.esi);  // 00577697 push esi
    Push(c, 0x0u);  // 00577698 push 0x00
    Push(c, 0x0u);  // 0057769A push 0x00
    Push(c, 0x0u);  // 0057769C push 0x00
    CallAt(c, R32(0x92216Cu), 0x005776A4);  // 0057769E call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005776A4 add esp, 0x18
    c.ecx = c.esp + 0x44u;  // 005776A7 lea ecx, [esp+0x44]
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 005776AB mov dword ptr [esp+0x34], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005776B8);  // 005776B3 call 0x0011D640
    c.ecx = R32(c.esp + 0x2Cu);  // 005776B8 mov ecx, [esp+0x2C]
    c.edi = Pop(c);  // 005776BC pop edi
    c.esi = Pop(c);  // 005776BD pop esi
    c.ebp = Pop(c);  // 005776BE pop ebp
    W32(c.fs_base, c.ecx);  // 005776BF mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005776C6 pop ebx
    c.esp = c.esp + 0x28u;  // 005776C7 add esp, 0x28
    return Ret(c);  // 005776CA ret
}

// BroLvl_liberator_SpawnWithFlags (00579240): entities spawned (0x922210) and their fields 0xE62840C4 and 0xD8D2AA25 set; calls DynArray_Resize, ScrField_E62840C4_LIBEATOR, ScrField_D8D2AA25_LIBEATOR, Scr_Free; the script interface's 0x922210; an SEH frame
void BroLvl_liberator_SpawnWithFlags(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00579240 push 0xFFFFFFFF
    Push(c, 0x34C881u);  // 00579242 push 0x34C881
    c.eax = R32(c.fs_base);  // 00579247 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0057924D push eax
    W32(c.fs_base, c.esp);  // 0057924E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00579255 push ecx
    Push(c, c.ebx);  // 00579256 push ebx
    Push(c, c.esi);  // 00579257 push esi
    Push(c, c.edi);  // 00579258 push edi
    c.ebx = R32(c.esp + 0x30u);  // 00579259 mov ebx, [esp+0x30]
    ua = c.ebx; ub = 0x2u;
    W32(c.esp + 0x18u, 0x0u);  // 00579260 mov dword ptr [esp+0x18], 0x00
    if (ua <= ub) {  // 00579268 jnbe 0x0057927B
        Push(c, 0x6u);  // 0057926A push 0x06
        Push(c, 0x3u);  // 0057926C push 0x03
        c.ecx = c.esp + 0x30u;  // 0057926E lea ecx, [esp+0x30]
        CallAt(c, 0x00015A90, 0x00579277);  // 00579272 call 0x00015A90
        c.ebx = R32(c.esp + 0x30u);  // 00579277 mov ebx, [esp+0x30]
    }
    c.esi = R32(c.esp + 0x28u);  // 0057927B mov esi, [esp+0x28]
    c.edi = c.esi + 0x8u;  // 0057927F lea edi, [esi+0x08]
    c.eax = c.edi;  // 00579282 mov eax, edi
    c.eax = R32(c.eax);  // 00579284 mov eax, [eax]
    Push(c, c.eax);  // 00579286 push eax
    CallAt(c, R32(0x922210u), 0x0057928D);  // 00579287 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 0057928D add esp, 0x04
    if (c.eax == 0) goto loc_0057932E;  // 00579292 jz 0x0057932E
    if (c.ebx <= 0x2u) {  // 0057929B jnbe 0x005792B5
        Push(c, 0x6u);  // 0057929D push 0x06
        Push(c, 0x3u);  // 0057929F push 0x03
        c.ecx = c.esp + 0x30u;  // 005792A1 lea ecx, [esp+0x30]
        CallAt(c, 0x00015A90, 0x005792AA);  // 005792A5 call 0x00015A90
        c.esi = R32(c.esp + 0x28u);  // 005792AA mov esi, [esp+0x28]
        c.ebx = R32(c.esp + 0x30u);  // 005792AE mov ebx, [esp+0x30]
        c.edi = c.esi + 0x8u;  // 005792B2 lea edi, [esi+0x08]
    }
    Push(c, c.ecx);  // 005792B5 push ecx
    c.eax = c.edi;  // 005792B6 mov eax, edi
    c.eax = R32(c.eax);  // 005792B8 mov eax, [eax]
    c.ecx = c.esp;  // 005792BA mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 005792BC mov [esp+0x10], esp
    W32(c.ecx, c.eax);  // 005792C0 mov [ecx], eax
    CallAt(c, 0x0056B720, 0x005792C7);  // 005792C2 call 0x0056B720
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 005792C7 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 005792C9 add esp, 0x04
    if ((c.ecx & 0xFF) != 0) goto loc_0057932E;  // 005792CE jnz 0x0057932E
    if (c.ebx <= 0x2u) {  // 005792D3 jnbe 0x005792ED
        Push(c, 0x6u);  // 005792D5 push 0x06
        Push(c, 0x3u);  // 005792D7 push 0x03
        c.ecx = c.esp + 0x30u;  // 005792D9 lea ecx, [esp+0x30]
        CallAt(c, 0x00015A90, 0x005792E2);  // 005792DD call 0x00015A90
        c.esi = R32(c.esp + 0x28u);  // 005792E2 mov esi, [esp+0x28]
        c.ebx = R32(c.esp + 0x30u);  // 005792E6 mov ebx, [esp+0x30]
        c.edi = c.esi + 0x8u;  // 005792EA lea edi, [esi+0x08]
    }
    Push(c, c.ecx);  // 005792ED push ecx
    c.eax = c.edi;  // 005792EE mov eax, edi
    c.edx = R32(c.eax);  // 005792F0 mov edx, [eax]
    c.ecx = c.esp;  // 005792F2 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 005792F4 mov [esp+0x10], esp
    W32(c.ecx, c.edx);  // 005792F8 mov [ecx], edx
    CallAt(c, 0x0056B7B0, 0x005792FF);  // 005792FA call 0x0056B7B0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 005792FF mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 00579301 add esp, 0x04
    if ((c.ecx & 0xFF) != 0) goto loc_0057932E;  // 00579306 jnz 0x0057932E
    if (c.ebx <= 0x2u) {  // 0057930B jnbe 0x00579321
        Push(c, 0x6u);  // 0057930D push 0x06
        Push(c, 0x3u);  // 0057930F push 0x03
        c.ecx = c.esp + 0x30u;  // 00579311 lea ecx, [esp+0x30]
        CallAt(c, 0x00015A90, 0x0057931A);  // 00579315 call 0x00015A90
        c.esi = R32(c.esp + 0x28u);  // 0057931A mov esi, [esp+0x28]
        c.edi = c.esi + 0x8u;  // 0057931E lea edi, [esi+0x08]
    }
    c.eax = R32(c.edi);  // 00579321 mov eax, [edi]
    c.edi = R32(c.esp + 0x20u);  // 00579323 mov edi, [esp+0x20]
    W32(c.edi, c.eax);  // 00579327 mov [edi], eax
    goto loc_005793F2;  // 00579329 jmp 0x005793F2
loc_0057932E:
    if (c.ebx <= 0x1u) {  // 00579331 jnbe 0x00579348
        Push(c, 0x5u);  // 00579333 push 0x05
        Push(c, 0x2u);  // 00579335 push 0x02
        c.ecx = c.esp + 0x30u;  // 00579337 lea ecx, [esp+0x30]
        CallAt(c, 0x00015A90, 0x00579340);  // 0057933B call 0x00015A90
        c.esi = R32(c.esp + 0x28u);  // 00579340 mov esi, [esp+0x28]
        c.ebx = R32(c.esp + 0x30u);  // 00579344 mov ebx, [esp+0x30]
    }
    c.edi = c.esi + 0x4u;  // 00579348 lea edi, [esi+0x04]
    c.eax = c.edi;  // 0057934B mov eax, edi
    c.eax = R32(c.eax);  // 0057934D mov eax, [eax]
    Push(c, c.eax);  // 0057934F push eax
    CallAt(c, R32(0x922210u), 0x00579356);  // 00579350 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00579356 add esp, 0x04
    if (c.eax == 0) goto loc_00579407;  // 0057935B jz 0x00579407
    if (c.ebx <= 0x1u) {  // 00579364 jnbe 0x0057937E
        Push(c, 0x5u);  // 00579366 push 0x05
        Push(c, 0x2u);  // 00579368 push 0x02
        c.ecx = c.esp + 0x30u;  // 0057936A lea ecx, [esp+0x30]
        CallAt(c, 0x00015A90, 0x00579373);  // 0057936E call 0x00015A90
        c.esi = R32(c.esp + 0x28u);  // 00579373 mov esi, [esp+0x28]
        c.ebx = R32(c.esp + 0x30u);  // 00579377 mov ebx, [esp+0x30]
        c.edi = c.esi + 0x4u;  // 0057937B lea edi, [esi+0x04]
    }
    Push(c, c.ecx);  // 0057937E push ecx
    c.eax = c.edi;  // 0057937F mov eax, edi
    c.edx = R32(c.eax);  // 00579381 mov edx, [eax]
    c.ecx = c.esp;  // 00579383 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 00579385 mov [esp+0x10], esp
    W32(c.ecx, c.edx);  // 00579389 mov [ecx], edx
    CallAt(c, 0x0056B7B0, 0x00579390);  // 0057938B call 0x0056B7B0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00579390 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 00579392 add esp, 0x04
    if ((c.ecx & 0xFF) != 0) goto loc_00579407;  // 00579397 jnz 0x00579407
    if (c.ebx <= 0x1u) {  // 0057939C jnbe 0x005793B6
        Push(c, 0x5u);  // 0057939E push 0x05
        Push(c, 0x2u);  // 005793A0 push 0x02
        c.ecx = c.esp + 0x30u;  // 005793A2 lea ecx, [esp+0x30]
        CallAt(c, 0x00015A90, 0x005793AB);  // 005793A6 call 0x00015A90
        c.esi = R32(c.esp + 0x28u);  // 005793AB mov esi, [esp+0x28]
        c.ebx = R32(c.esp + 0x30u);  // 005793AF mov ebx, [esp+0x30]
        c.edi = c.esi + 0x4u;  // 005793B3 lea edi, [esi+0x04]
    }
    Push(c, c.ecx);  // 005793B6 push ecx
    c.eax = c.edi;  // 005793B7 mov eax, edi
    c.eax = R32(c.eax);  // 005793B9 mov eax, [eax]
    c.ecx = c.esp;  // 005793BB mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 005793BD mov [esp+0x10], esp
    W32(c.ecx, c.eax);  // 005793C1 mov [ecx], eax
    CallAt(c, 0x0056B720, 0x005793C8);  // 005793C3 call 0x0056B720
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 005793C8 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 005793CA add esp, 0x04
    if ((c.ecx & 0xFF) != 0) goto loc_00579407;  // 005793CF jnz 0x00579407
    if (c.ebx <= 0x1u) {  // 005793D4 jnbe 0x005793EA
        Push(c, 0x5u);  // 005793D6 push 0x05
        Push(c, 0x2u);  // 005793D8 push 0x02
        c.ecx = c.esp + 0x30u;  // 005793DA lea ecx, [esp+0x30]
        CallAt(c, 0x00015A90, 0x005793E3);  // 005793DE call 0x00015A90
        c.esi = R32(c.esp + 0x28u);  // 005793E3 mov esi, [esp+0x28]
        c.edi = c.esi + 0x4u;  // 005793E7 lea edi, [esi+0x04]
    }
    c.ecx = R32(c.edi);  // 005793EA mov ecx, [edi]
    c.edi = R32(c.esp + 0x20u);  // 005793EC mov edi, [esp+0x20]
    W32(c.edi, c.ecx);  // 005793F0 mov [edi], ecx
loc_005793F2:
    ua = c.esi;
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 005793F4 mov dword ptr [esp+0x18], 0xFFFFFFFF
    if (ua == 0) goto loc_005794D3;  // 005793FC jz 0x005794D3
    goto loc_005794CA;  // 00579402 jmp 0x005794CA
loc_00579407:
    if (int32_t(c.ebx) == 0) {  // 00579409 jnbe 0x00579420
        Push(c, 0x4u);  // 0057940B push 0x04
        Push(c, 0x1u);  // 0057940D push 0x01
        c.ecx = c.esp + 0x30u;  // 0057940F lea ecx, [esp+0x30]
        CallAt(c, 0x00015A90, 0x00579418);  // 00579413 call 0x00015A90
        c.ebx = R32(c.esp + 0x30u);  // 00579418 mov ebx, [esp+0x30]
        c.esi = R32(c.esp + 0x28u);  // 0057941C mov esi, [esp+0x28]
    }
    c.eax = R32(c.esi);  // 00579420 mov eax, [esi]
    Push(c, c.eax);  // 00579422 push eax
    CallAt(c, R32(0x922210u), 0x00579429);  // 00579423 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00579429 add esp, 0x04
    if (c.eax == 0) goto loc_005794B7;  // 0057942E jz 0x005794B7
    if (int32_t(c.ebx) == 0) {  // 00579436 jnbe 0x0057944D
        Push(c, 0x4u);  // 00579438 push 0x04
        Push(c, 0x1u);  // 0057943A push 0x01
        c.ecx = c.esp + 0x30u;  // 0057943C lea ecx, [esp+0x30]
        CallAt(c, 0x00015A90, 0x00579445);  // 00579440 call 0x00015A90
        c.ebx = R32(c.esp + 0x30u);  // 00579445 mov ebx, [esp+0x30]
        c.esi = R32(c.esp + 0x28u);  // 00579449 mov esi, [esp+0x28]
    }
    c.edx = R32(c.esi);  // 0057944D mov edx, [esi]
    Push(c, c.ecx);  // 0057944F push ecx
    c.eax = c.esp;  // 00579450 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 00579452 mov [esp+0x10], esp
    W32(c.eax, c.edx);  // 00579456 mov [eax], edx
    CallAt(c, 0x0056B7B0, 0x0057945D);  // 00579458 call 0x0056B7B0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0057945D mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0057945F add esp, 0x04
    if ((c.ecx & 0xFF) != 0) goto loc_005794B7;  // 00579464 jnz 0x005794B7
    if (int32_t(c.ebx) == 0) {  // 00579468 jnbe 0x0057947F
        Push(c, 0x4u);  // 0057946A push 0x04
        Push(c, 0x1u);  // 0057946C push 0x01
        c.ecx = c.esp + 0x30u;  // 0057946E lea ecx, [esp+0x30]
        CallAt(c, 0x00015A90, 0x00579477);  // 00579472 call 0x00015A90
        c.ebx = R32(c.esp + 0x30u);  // 00579477 mov ebx, [esp+0x30]
        c.esi = R32(c.esp + 0x28u);  // 0057947B mov esi, [esp+0x28]
    }
    Push(c, c.ecx);  // 0057947F push ecx
    c.ecx = R32(c.esi);  // 00579480 mov ecx, [esi]
    c.eax = c.esp;  // 00579482 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 00579484 mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 00579488 mov [eax], ecx
    CallAt(c, 0x0056B720, 0x0057948F);  // 0057948A call 0x0056B720
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0057948F mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 00579491 add esp, 0x04
    if ((c.ecx & 0xFF) != 0) goto loc_005794B7;  // 00579496 jnz 0x005794B7
    if (int32_t(c.ebx) == 0) {  // 0057949A jnbe 0x005794AD
        Push(c, 0x4u);  // 0057949C push 0x04
        Push(c, 0x1u);  // 0057949E push 0x01
        c.ecx = c.esp + 0x30u;  // 005794A0 lea ecx, [esp+0x30]
        CallAt(c, 0x00015A90, 0x005794A9);  // 005794A4 call 0x00015A90
        c.esi = R32(c.esp + 0x28u);  // 005794A9 mov esi, [esp+0x28]
    }
    c.edx = R32(c.esi);  // 005794AD mov edx, [esi]
    c.edi = R32(c.esp + 0x20u);  // 005794AF mov edi, [esp+0x20]
    W32(c.edi, c.edx);  // 005794B3 mov [edi], edx
    goto loc_005794C2;  // 005794B5 jmp 0x005794C2
loc_005794B7:
    c.edi = R32(c.esp + 0x20u);  // 005794B7 mov edi, [esp+0x20]
    c.eax = R32(0x921E68u);  // 005794BB mov eax, [0x00921E68]
    W32(c.edi, c.eax);  // 005794C0 mov [edi], eax
loc_005794C2:
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 005794C2 mov dword ptr [esp+0x18], 0xFFFFFFFF
loc_005794CA:
    Push(c, c.esi);  // 005794CA push esi
    CallAt(c, 0x002F5E10, 0x005794D0);  // 005794CB call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 005794D0 add esp, 0x04
loc_005794D3:
    c.ecx = R32(c.esp + 0x10u);  // 005794D3 mov ecx, [esp+0x10]
    c.eax = c.edi;  // 005794D7 mov eax, edi
    c.edi = Pop(c);  // 005794D9 pop edi
    c.esi = Pop(c);  // 005794DA pop esi
    W32(c.fs_base, c.ecx);  // 005794DB mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005794E2 pop ebx
    c.esp = c.esp + 0x10u;  // 005794E3 add esp, 0x10
    return Ret(c);  // 005794E6 ret
}

// BroLvl_liberator_ReserveIntArrays (005794F0): int arrays reserved (DynArray_ReserveIntNeg1_PROLOGUE); calls DynArray_ReserveIntNeg1_PROLOGUE; a loop
void BroLvl_liberator_ReserveIntArrays(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(0x921E54u);  // 005794F0 mov ecx, [0x00921E54]
    c.eax = R32(c.ecx + 0xC8Cu);  // 005794F6 mov eax, [ecx+0xC8C]
    Push(c, c.ebx);  // 005794FC push ebx
    Push(c, c.esi);  // 005794FD push esi
    c.esi = 0u;  // 005794FE xor esi, esi
    ua = c.eax;
    Push(c, c.edi);  // 00579502 push edi
    if (int32_t(ua) <= 0) goto loc_00579550;  // 00579503 jle 0x00579550
    c.ebx = R32(c.esp + 0x18u);  // 00579505 mov ebx, [esp+0x18]
    c.esp = c.esp;  // 00579509 lea esp, [esp]
loc_00579510:
    c.eax = R32(c.ecx + 0xC8Cu);  // 00579510 mov eax, [ecx+0xC8C]
    ua = c.esi; ub = c.eax;
    c.edi = c.ecx + 0xC84u;  // 00579518 lea edi, [ecx+0xC84]
    if (ua < ub) {  // 0057951E jnb 0x00579527
        c.eax = R32(c.edi);  // 00579520 mov eax, [edi]
        c.eax = c.eax + c.esi * 4;  // 00579522 lea eax, [eax+esi*4]
        goto loc_00579541;  // 00579525 jmp 0x00579541
    }
    c.eax = c.esi + 0x1u;  // 00579527 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 0057952A lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 0057952D push ecx
    Push(c, c.eax);  // 0057952E push eax
    c.ecx = c.edi;  // 0057952F mov ecx, edi
    CallAt(c, 0x0045C4A0, 0x00579536);  // 00579531 call 0x0045C4A0
    c.edx = R32(c.edi);  // 00579536 mov edx, [edi]
    c.ecx = R32(0x921E54u);  // 00579538 mov ecx, [0x00921E54]
    c.eax = c.edx + c.esi * 4;  // 0057953E lea eax, [edx+esi*4]
loc_00579541:
    if (c.ebx == R32(c.eax)) goto loc_0057955B;  // 00579543 jz 0x0057955B
    c.eax = R32(c.ecx + 0xC8Cu);  // 00579545 mov eax, [ecx+0xC8C]
    c.esi = c.esi + 1u;  // 0057954B inc esi
    if (int32_t(c.esi) < int32_t(c.eax)) goto loc_00579510;  // 0057954E jl 0x00579510
loc_00579550:
    c.eax = R32(c.esp + 0x10u);  // 00579550 mov eax, [esp+0x10]
    c.edi = Pop(c);  // 00579554 pop edi
    c.esi = Pop(c);  // 00579555 pop esi
    W8(c.eax, uint8_t(0x0u));  // 00579556 mov byte ptr [eax], 0x00
    c.ebx = Pop(c);  // 00579559 pop ebx
    return Ret(c);  // 0057955A ret
loc_0057955B:
    c.eax = R32(c.esp + 0x10u);  // 0057955B mov eax, [esp+0x10]
    c.edi = Pop(c);  // 0057955F pop edi
    c.esi = Pop(c);  // 00579560 pop esi
    W8(c.eax, uint8_t(0x1u));  // 00579561 mov byte ptr [eax], 0x01
    c.ebx = Pop(c);  // 00579564 pop ebx
    return Ret(c);  // 00579565 ret
}

// BroLvl_liberator_FindTarget (00579570): a target picked from a key table array (field 0xAE2893A2); " CANNOT FIND A TARGET" otherwise; the texts  CANNOT FIND A TARGET; calls DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, ScriptKeyTable_GetArray, ScrField_AE2893A2_LIBEATOR, BroLvl_prologue_DynArray_At_Resize, ScrField_AE2893A2_IsDefined_LIBEATOR, ScrHandle_GetString2B50, FUN_005b48d0, ScriptString_Release; the script interface's 0x92222C, 0x922230, 0x922214; an SEH frame
void BroLvl_liberator_FindTarget(X86Context& c) {
    double da = 0, db = 0;
    Push(c, 0xFFFFFFFFu);  // 00579570 push 0xFFFFFFFF
    Push(c, 0x34C893u);  // 00579572 push 0x34C893
    c.eax = R32(c.fs_base);  // 00579577 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0057957D push eax
    W32(c.fs_base, c.esp);  // 0057957E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00579585 sub esp, 0x08
    Push(c, c.ebx);  // 00579588 push ebx
    Push(c, c.ebp);  // 00579589 push ebp
    Push(c, c.esi);  // 0057958A push esi
    Push(c, c.edi);  // 0057958B push edi
    Push(c, 0x4u);  // 0057958C push 0x04
    CallAt(c, R32(0x92222Cu), 0x00579594);  // 0057958E call [0x0092222C]
    c.esi = c.eax;  // 00579594 mov esi, eax
    c.eax = R32(0x921E54u);  // 00579596 mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0xBB0u);  // 0057959B mov ecx, [eax+0xBB0]
    Push(c, 0x3F800000u);  // 005795A1 push 0x3F800000
    c.esi = c.esi + 1u;  // 005795A6 inc esi
    W32(c.esp + 0x1Cu, c.ecx);  // 005795A7 mov [esp+0x1C], ecx
    CallAt(c, R32(0x922230u), 0x005795B1);  // 005795AB call [0x00922230]
    x87_push(c, double(F(c.esp + 0x1Cu)));  // 005795B1 fld [esp+0x1C]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 005795B5 fxch st1
    c.esp = c.esp + 0x8u;  // 005795B7 add esp, 0x08
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 005795BA fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 005795BC fstp st0
    if (!(da >= db)) goto loc_00579708;  // 005795BE jb 0x00579708
    c.edi = R32(0x921E54u);  // 005795C4 mov edi, [0x00921E54]
    c.eax = R32(c.edi + 0xAE8u);  // 005795CA mov eax, [edi+0xAE8]
    c.edi = c.edi + 0xAE0u;  // 005795D0 add edi, 0xAE0
    if (c.esi >= c.eax) {  // 005795D8 jb 0x005795E9
        c.edx = c.esi + 0x4u;  // 005795DA lea edx, [esi+0x04]
        Push(c, c.edx);  // 005795DD push edx
        c.eax = c.esi + 0x1u;  // 005795DE lea eax, [esi+0x01]
        Push(c, c.eax);  // 005795E1 push eax
        c.ecx = c.edi;  // 005795E2 mov ecx, edi
        CallAt(c, 0x00015A90, 0x005795E9);  // 005795E4 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 005795E9 mov eax, [edi]
    c.ebx = c.esi * 4;  // 005795EB lea ebx, [esi*4]
    c.ecx = R32(c.eax + c.ebx * 1);  // 005795F2 mov ecx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 005795F5 add eax, ebx
    Push(c, c.ecx);  // 005795F7 push ecx
    CallAt(c, R32(0x922214u), 0x005795FE);  // 005795F8 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 005795FE add esp, 0x04
    if (c.eax == 0) goto loc_00579708;  // 00579603 jz 0x00579708
    c.edi = R32(0x921E54u);  // 00579609 mov edi, [0x00921E54]
    c.eax = R32(c.edi + 0xAE8u);  // 0057960F mov eax, [edi+0xAE8]
    c.edi = c.edi + 0xAE0u;  // 00579615 add edi, 0xAE0
    if (c.esi >= c.eax) {  // 0057961D jb 0x0057962E
        c.edx = c.esi + 0x4u;  // 0057961F lea edx, [esi+0x04]
        Push(c, c.edx);  // 00579622 push edx
        c.eax = c.esi + 0x1u;  // 00579623 lea eax, [esi+0x01]
        Push(c, c.eax);  // 00579626 push eax
        c.ecx = c.edi;  // 00579627 mov ecx, edi
        CallAt(c, 0x00015A90, 0x0057962E);  // 00579629 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 0057962E mov eax, [edi]
    c.ecx = R32(c.eax + c.ebx * 1);  // 00579630 mov ecx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 00579633 add eax, ebx
    Push(c, c.ecx);  // 00579635 push ecx
    CallAt(c, 0x0011DB20, 0x0057963B);  // 00579636 call 0x0011DB20
    c.edi = c.eax;  // 0057963B mov edi, eax
    c.esp = c.esp + 0x4u;  // 0057963D add esp, 0x04
    if (c.edi == 0) {  // 00579642 jnz 0x00579649
        c.edi = 0x922E94u;  // 00579644 mov edi, 0x922E94
    }
    Push(c, 0xE6F61FF2u);  // 00579649 push 0xE6F61FF2
    c.ecx = c.edi;  // 0057964E mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00579655);  // 00579650 call 0x0011DB70
    if (c.eax == 0) {  // 00579657 jnz 0x00579674
        SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 00579659 mov dl, byte ptr [0x00922ED0]
        W8(c.esp + 0x14u, uint8_t((c.edx & 0xFF)));  // 0057965F mov byte ptr [esp+0x14], dl
        c.eax = R32(c.esp + 0x14u);  // 00579663 mov eax, [esp+0x14]
        Push(c, c.eax);  // 00579667 push eax
        Push(c, 0xE6F61FF2u);  // 00579668 push 0xE6F61FF2
        c.ecx = c.edi;  // 0057966D mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00579674);  // 0057966F call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) != 0x0u) goto loc_00579708;  // 00579677 jnz 0x00579708
    Push(c, 0x4u);  // 0057967D push 0x04
    CallAt(c, R32(0x92222Cu), 0x00579685);  // 0057967F call [0x0092222C]
    c.edi = R32(0x921E54u);  // 00579685 mov edi, [0x00921E54]
    c.edi = c.edi + 0xAE0u;  // 0057968B add edi, 0xAE0
    c.ebp = c.eax;  // 00579691 mov ebp, eax
    c.eax = R32(c.edi + 0x8u);  // 00579693 mov eax, [edi+0x08]
    c.esp = c.esp + 0x4u;  // 00579696 add esp, 0x04
    if (c.esi >= c.eax) {  // 0057969B jb 0x005796AA
        c.ecx = c.esi + 0x4u;  // 0057969D lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 005796A0 push ecx
        c.esi = c.esi + 1u;  // 005796A1 inc esi
        Push(c, c.esi);  // 005796A2 push esi
        c.ecx = c.edi;  // 005796A3 mov ecx, edi
        CallAt(c, 0x00015A90, 0x005796AA);  // 005796A5 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 005796AA mov eax, [edi]
    c.edx = R32(c.eax + c.ebx * 1);  // 005796AC mov edx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 005796AF add eax, ebx
    Push(c, c.edx);  // 005796B1 push edx
    CallAt(c, 0x0011DB20, 0x005796B7);  // 005796B2 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 005796B7 add esp, 0x04
    if (c.eax == 0) {  // 005796BC jnz 0x005796C3
        c.eax = 0x922E94u;  // 005796BE mov eax, 0x922E94
    }
    Push(c, 0xF9364BE7u);  // 005796C3 push 0xF9364BE7
    c.ecx = c.eax;  // 005796C8 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x005796CF);  // 005796CA call 0x0045CD50
    c.esi = c.eax;  // 005796CF mov esi, eax
    if (c.ebp >= R32(c.esi + 0x8u)) {  // 005796D4 jb 0x005796E5
        c.ecx = c.ebp + 0x4u;  // 005796D6 lea ecx, [ebp+0x04]
        Push(c, c.ecx);  // 005796D9 push ecx
        c.edx = c.ebp + 0x1u;  // 005796DA lea edx, [ebp+0x01]
        Push(c, c.edx);  // 005796DD push edx
        c.ecx = c.esi;  // 005796DE mov ecx, esi
        CallAt(c, 0x00015A90, 0x005796E5);  // 005796E0 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005796E5 mov eax, [esi]
    c.edi = R32(c.esp + 0x28u);  // 005796E7 mov edi, [esp+0x28]
    Push(c, c.ecx);  // 005796EB push ecx
    c.esi = c.eax + c.ebp * 4;  // 005796EC lea esi, [eax+ebp*4]
    c.eax = c.esp;  // 005796EF mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005796F1 mov [esp+0x18], esp
    W32(c.eax, c.edi);  // 005796F5 mov [eax], edi
    CallAt(c, 0x0056B4D0, 0x005796FC);  // 005796F7 call 0x0056B4D0
    c.ecx = R32(c.esi);  // 005796FC mov ecx, [esi]
    c.esp = c.esp + 0x4u;  // 005796FE add esp, 0x04
    W32(c.eax, c.ecx);  // 00579701 mov [eax], ecx
    goto loc_00579803;  // 00579703 jmp 0x00579803
loc_00579708:
    Push(c, 0x6u);  // 00579708 push 0x06
    CallAt(c, R32(0x92222Cu), 0x00579710);  // 0057970A call [0x0092222C]
    c.edi = R32(c.esp + 0x2Cu);  // 00579710 mov edi, [esp+0x2C]
    Push(c, c.edi);  // 00579714 push edi
    c.esi = c.eax;  // 00579715 mov esi, eax
    CallAt(c, 0x0011DB20, 0x0057971C);  // 00579717 call 0x0011DB20
    c.ebx = c.eax;  // 0057971C mov ebx, eax
    c.esp = c.esp + 0x8u;  // 0057971E add esp, 0x08
    if (c.ebx == 0) {  // 00579723 jnz 0x0057972A
        c.ebx = 0x922E94u;  // 00579725 mov ebx, 0x922E94
    }
    Push(c, 0xC44u);  // 0057972A push 0xC44
    c.ecx = c.ebx;  // 0057972F mov ecx, ebx
    CallAt(c, 0x0011DB70, 0x00579736);  // 00579731 call 0x0011DB70
    if (c.eax == 0) {  // 00579738 jnz 0x0057974C
        c.eax = R32(0x922EC0u);  // 0057973A mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0057973F push eax
        Push(c, 0xC44u);  // 00579740 push 0xC44
        c.ecx = c.ebx;  // 00579745 mov ecx, ebx
        CallAt(c, 0x0011EA10, 0x0057974C);  // 00579747 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 0057974C mov eax, [eax]
    c.eax = c.eax + 0xFFFFFFFDu;  // 0057974E add eax, 0xFFFFFFFD
    if (c.eax > 0x9u) goto loc_00579803;  // 00579754 jnbe 0x00579803
    c.edx = uint32_t(R8(c.eax + 0x5798B4u));  // 0057975A movzx edx, byte ptr [eax+0x5798B4]
    switch (R32(c.edx * 4 + 0x5798A0u)) {  // 00579761 jmp [edx*4+0x5798A0]
    case 0x579768u: goto loc_00579768;
    case 0x579784u: goto loc_00579784;
    case 0x5797AFu: goto loc_005797AF;
    case 0x5797DAu: goto loc_005797DA;
    case 0x579803u: goto loc_00579803;
    default: return Jump(c, R32(c.edx * 4 + 0x5798A0u));
    }
loc_00579768:
    Push(c, c.ecx);  // 00579768 push ecx
    c.eax = c.esp;  // 00579769 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0057976B mov [esp+0x18], esp
    W32(c.eax, c.edi);  // 0057976F mov [eax], edi
    CallAt(c, 0x0056B4D0, 0x00579776);  // 00579771 call 0x0056B4D0
    c.ecx = R32(0x921E54u);  // 00579776 mov ecx, [0x00921E54]
    c.ecx = c.ecx + 0x998u;  // 0057977C add ecx, 0x998
    goto loc_005797F4;  // 00579782 jmp 0x005797F4
loc_00579784:
    Push(c, c.ecx);  // 00579784 push ecx
    c.eax = c.esp;  // 00579785 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00579787 mov [esp+0x18], esp
    W32(c.eax, c.edi);  // 0057978B mov [eax], edi
    CallAt(c, 0x0056B4D0, 0x00579792);  // 0057978D call 0x0056B4D0
    c.ecx = R32(0x921E54u);  // 00579792 mov ecx, [0x00921E54]
    c.esp = c.esp + 0x4u;  // 00579798 add esp, 0x04
    Push(c, c.esi);  // 0057979B push esi
    c.ecx = c.ecx + 0xDC8u;  // 0057979C add ecx, 0xDC8
    c.ebx = c.eax;  // 005797A2 mov ebx, eax
    CallAt(c, 0x0045CB70, 0x005797A9);  // 005797A4 call 0x0045CB70
    c.ecx = R32(c.eax);  // 005797A9 mov ecx, [eax]
    W32(c.ebx, c.ecx);  // 005797AB mov [ebx], ecx
    goto loc_00579803;  // 005797AD jmp 0x00579803
loc_005797AF:
    Push(c, c.ecx);  // 005797AF push ecx
    c.eax = c.esp;  // 005797B0 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005797B2 mov [esp+0x18], esp
    W32(c.eax, c.edi);  // 005797B6 mov [eax], edi
    CallAt(c, 0x0056B4D0, 0x005797BD);  // 005797B8 call 0x0056B4D0
    c.ecx = R32(0x921E54u);  // 005797BD mov ecx, [0x00921E54]
    c.esp = c.esp + 0x4u;  // 005797C3 add esp, 0x04
    Push(c, c.esi);  // 005797C6 push esi
    c.ecx = c.ecx + 0xC44u;  // 005797C7 add ecx, 0xC44
    c.ebx = c.eax;  // 005797CD mov ebx, eax
    CallAt(c, 0x0045CB70, 0x005797D4);  // 005797CF call 0x0045CB70
    c.edx = R32(c.eax);  // 005797D4 mov edx, [eax]
    W32(c.ebx, c.edx);  // 005797D6 mov [ebx], edx
    goto loc_00579803;  // 005797D8 jmp 0x00579803
loc_005797DA:
    Push(c, c.ecx);  // 005797DA push ecx
    c.eax = c.esp;  // 005797DB mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005797DD mov [esp+0x18], esp
    W32(c.eax, c.edi);  // 005797E1 mov [eax], edi
    CallAt(c, 0x0056B4D0, 0x005797E8);  // 005797E3 call 0x0056B4D0
    c.ecx = R32(0x921E54u);  // 005797E8 mov ecx, [0x00921E54]
    c.ecx = c.ecx + 0x9FCu;  // 005797EE add ecx, 0x9FC
loc_005797F4:
    c.esp = c.esp + 0x4u;  // 005797F4 add esp, 0x04
    Push(c, c.esi);  // 005797F7 push esi
    c.ebx = c.eax;  // 005797F8 mov ebx, eax
    CallAt(c, 0x0045CB70, 0x005797FF);  // 005797FA call 0x0045CB70
    c.eax = R32(c.eax);  // 005797FF mov eax, [eax]
    W32(c.ebx, c.eax);  // 00579801 mov [ebx], eax
loc_00579803:
    Push(c, c.ecx);  // 00579803 push ecx
    c.eax = c.esp;  // 00579804 mov eax, esp
    c.esi = c.esp + 0x17u;  // 00579806 lea esi, [esp+0x17]
    W32(c.esp + 0x18u, c.esp);  // 0057980A mov [esp+0x18], esp
    W32(c.eax, c.edi);  // 0057980E mov [eax], edi
    CallAt(c, 0x0056B520, 0x00579815);  // 00579810 call 0x0056B520
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00579815 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 00579817 add esp, 0x04
    if ((c.ecx & 0xFF) == 0) {  // 0057981C jnz 0x0057988C
        c.ecx = c.esp + 0x14u;  // 0057981E lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00579822 push ecx
        c.ecx = c.esp + 0x2Cu;  // 00579823 lea ecx, [esp+0x2C]
        CallAt(c, 0x00119EF0, 0x0057982C);  // 00579827 call 0x00119EF0
        Push(c, 0x805BE8u);  // 0057982C push 0x805BE8
        Push(c, c.eax);  // 00579831 push eax
        W32(c.esp + 0x28u, 0x0u);  // 00579832 mov dword ptr [esp+0x28], 0x00
        CallAt(c, 0x005B48D0, 0x0057983F);  // 0057983A call 0x005B48D0
        c.esp = c.esp + 0x8u;  // 0057983F add esp, 0x08
        c.ecx = c.esp + 0x14u;  // 00579842 lea ecx, [esp+0x14]
        W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 00579846 mov dword ptr [esp+0x20], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x00579853);  // 0057984E call 0x0011D640
        Push(c, c.edi);  // 00579853 push edi
        CallAt(c, 0x0011DB20, 0x00579859);  // 00579854 call 0x0011DB20
        c.esi = c.eax;  // 00579859 mov esi, eax
        c.esp = c.esp + 0x4u;  // 0057985B add esp, 0x04
        if (c.esi == 0) {  // 00579860 jnz 0x00579867
            c.esi = 0x922E94u;  // 00579862 mov esi, 0x922E94
        }
        Push(c, 0xAE2893A2u);  // 00579867 push 0xAE2893A2
        c.ecx = c.esi;  // 0057986C mov ecx, esi
        CallAt(c, 0x0011DB70, 0x00579873);  // 0057986E call 0x0011DB70
        if (c.eax == 0) {  // 00579875 jnz 0x00579884
            Push(c, c.eax);  // 00579877 push eax
            Push(c, 0xAE2893A2u);  // 00579878 push 0xAE2893A2
            c.ecx = c.esi;  // 0057987D mov ecx, esi
            CallAt(c, 0x0011EA10, 0x00579884);  // 0057987F call 0x0011EA10
        }
        c.edx = R32(0x921E68u);  // 00579884 mov edx, [0x00921E68]
        W32(c.eax, c.edx);  // 0057988A mov [eax], edx
    }
    c.ecx = R32(c.esp + 0x18u);  // 0057988C mov ecx, [esp+0x18]
    c.edi = Pop(c);  // 00579890 pop edi
    c.esi = Pop(c);  // 00579891 pop esi
    c.ebp = Pop(c);  // 00579892 pop ebp
    W32(c.fs_base, c.ecx);  // 00579893 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0057989A pop ebx
    c.esp = c.esp + 0x14u;  // 0057989B add esp, 0x14
    return Ret(c);  // 0057989E ret
}

// BroLvl_liberator_InitAceStarts (005798C0): the texts targetname, ace_start_0, ace_start_1, ace_start_2; calls ScriptString_FromText, DynArray_ReserveIntNeg1_PROLOGUE, ScriptString_Release; the script interface's 0x9221D0; an SEH frame
void BroLvl_liberator_InitAceStarts(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005798C0 push 0xFFFFFFFF
    Push(c, 0x34C8CDu);  // 005798C2 push 0x34C8CD
    c.eax = R32(c.fs_base);  // 005798C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005798CD push eax
    W32(c.fs_base, c.esp);  // 005798CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 005798D5 sub esp, 0x10
    Push(c, c.esi);  // 005798D8 push esi
    Push(c, c.edi);  // 005798D9 push edi
    Push(c, 0x82DDA8u);  // 005798DA push 0x82DDA8
    c.ecx = c.esp + 0xCu;  // 005798DF lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005798E8);  // 005798E3 call 0x0011EB50
    Push(c, 0x805C18u);  // 005798E8 push 0x805C18
    c.ecx = c.esp + 0x14u;  // 005798ED lea ecx, [esp+0x14]
    W32(c.esp + 0x24u, 0x0u);  // 005798F1 mov dword ptr [esp+0x24], 0x00
    CallAt(c, 0x0011EB50, 0x005798FE);  // 005798F9 call 0x0011EB50
    Push(c, 0x0u);  // 005798FE push 0x00
    Push(c, 0x0u);  // 00579900 push 0x00
    c.ecx = c.esp + 0x10u;  // 00579902 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00579906 push ecx
    Push(c, c.eax);  // 00579907 push eax
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 00579908 mov byte ptr [esp+0x30], 0x01
    CallAt(c, R32(0x9221D0u), 0x00579913);  // 0057990D call [0x009221D0]
    c.esi = R32(0x921E54u);  // 00579913 mov esi, [0x00921E54]
    c.esi = c.esi + 0x894u;  // 00579919 add esi, 0x894
    c.edi = c.eax;  // 0057991F mov edi, eax
    c.eax = R32(c.esi + 0x8u);  // 00579921 mov eax, [esi+0x08]
    c.esp = c.esp + 0x10u;  // 00579924 add esp, 0x10
    if (int32_t(c.eax) == 0) {  // 00579929 jnbe 0x00579936
        Push(c, 0x4u);  // 0057992B push 0x04
        Push(c, 0x1u);  // 0057992D push 0x01
        c.ecx = c.esi;  // 0057992F mov ecx, esi
        CallAt(c, 0x0045C4A0, 0x00579936);  // 00579931 call 0x0045C4A0
    }
    c.esi = R32(c.esi);  // 00579936 mov esi, [esi]
    c.ecx = c.esp + 0x10u;  // 00579938 lea ecx, [esp+0x10]
    W32(c.esi, c.edi);  // 0057993C mov [esi], edi
    W8(c.esp + 0x20u, uint8_t(0x0u));  // 0057993E mov byte ptr [esp+0x20], 0x00
    CallAt(c, 0x0011D640, 0x00579948);  // 00579943 call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 00579948 lea ecx, [esp+0x08]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 0057994C mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00579959);  // 00579954 call 0x0011D640
    Push(c, 0x82DDA8u);  // 00579959 push 0x82DDA8
    c.ecx = c.esp + 0xCu;  // 0057995E lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00579967);  // 00579962 call 0x0011EB50
    Push(c, 0x805C0Cu);  // 00579967 push 0x805C0C
    c.ecx = c.esp + 0x14u;  // 0057996C lea ecx, [esp+0x14]
    W32(c.esp + 0x24u, 0x2u);  // 00579970 mov dword ptr [esp+0x24], 0x02
    CallAt(c, 0x0011EB50, 0x0057997D);  // 00579978 call 0x0011EB50
    Push(c, 0x0u);  // 0057997D push 0x00
    Push(c, 0x0u);  // 0057997F push 0x00
    c.edx = c.esp + 0x10u;  // 00579981 lea edx, [esp+0x10]
    Push(c, c.edx);  // 00579985 push edx
    Push(c, c.eax);  // 00579986 push eax
    W8(c.esp + 0x30u, uint8_t(0x3u));  // 00579987 mov byte ptr [esp+0x30], 0x03
    CallAt(c, R32(0x9221D0u), 0x00579992);  // 0057998C call [0x009221D0]
    c.esi = R32(0x921E54u);  // 00579992 mov esi, [0x00921E54]
    c.esi = c.esi + 0x894u;  // 00579998 add esi, 0x894
    c.edi = c.eax;  // 0057999E mov edi, eax
    c.eax = R32(c.esi + 0x8u);  // 005799A0 mov eax, [esi+0x08]
    c.esp = c.esp + 0x10u;  // 005799A3 add esp, 0x10
    if (c.eax <= 0x1u) {  // 005799A9 jnbe 0x005799B6
        Push(c, 0x5u);  // 005799AB push 0x05
        Push(c, 0x2u);  // 005799AD push 0x02
        c.ecx = c.esi;  // 005799AF mov ecx, esi
        CallAt(c, 0x0045C4A0, 0x005799B6);  // 005799B1 call 0x0045C4A0
    }
    c.esi = R32(c.esi);  // 005799B6 mov esi, [esi]
    c.esi = c.esi + 0x4u;  // 005799B8 add esi, 0x04
    c.ecx = c.esp + 0x10u;  // 005799BB lea ecx, [esp+0x10]
    W32(c.esi, c.edi);  // 005799BF mov [esi], edi
    W8(c.esp + 0x20u, uint8_t(0x2u));  // 005799C1 mov byte ptr [esp+0x20], 0x02
    CallAt(c, 0x0011D640, 0x005799CB);  // 005799C6 call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 005799CB lea ecx, [esp+0x08]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 005799CF mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005799DC);  // 005799D7 call 0x0011D640
    Push(c, 0x82DDA8u);  // 005799DC push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 005799E1 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005799EA);  // 005799E5 call 0x0011EB50
    Push(c, 0x805C00u);  // 005799EA push 0x805C00
    c.ecx = c.esp + 0x18u;  // 005799EF lea ecx, [esp+0x18]
    W32(c.esp + 0x24u, 0x4u);  // 005799F3 mov dword ptr [esp+0x24], 0x04
    CallAt(c, 0x0011EB50, 0x00579A00);  // 005799FB call 0x0011EB50
    Push(c, 0x0u);  // 00579A00 push 0x00
    Push(c, 0x0u);  // 00579A02 push 0x00
    c.ecx = c.esp + 0x14u;  // 00579A04 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00579A08 push ecx
    Push(c, c.eax);  // 00579A09 push eax
    W8(c.esp + 0x30u, uint8_t(0x5u));  // 00579A0A mov byte ptr [esp+0x30], 0x05
    CallAt(c, R32(0x9221D0u), 0x00579A15);  // 00579A0F call [0x009221D0]
    c.esi = R32(0x921E54u);  // 00579A15 mov esi, [0x00921E54]
    c.esi = c.esi + 0x894u;  // 00579A1B add esi, 0x894
    c.edi = c.eax;  // 00579A21 mov edi, eax
    c.eax = R32(c.esi + 0x8u);  // 00579A23 mov eax, [esi+0x08]
    c.esp = c.esp + 0x10u;  // 00579A26 add esp, 0x10
    if (c.eax <= 0x2u) {  // 00579A2C jnbe 0x00579A39
        Push(c, 0x6u);  // 00579A2E push 0x06
        Push(c, 0x3u);  // 00579A30 push 0x03
        c.ecx = c.esi;  // 00579A32 mov ecx, esi
        CallAt(c, 0x0045C4A0, 0x00579A39);  // 00579A34 call 0x0045C4A0
    }
    c.esi = R32(c.esi);  // 00579A39 mov esi, [esi]
    c.esi = c.esi + 0x8u;  // 00579A3B add esi, 0x08
    c.ecx = c.esp + 0x14u;  // 00579A3E lea ecx, [esp+0x14]
    W32(c.esi, c.edi);  // 00579A42 mov [esi], edi
    W8(c.esp + 0x20u, uint8_t(0x4u));  // 00579A44 mov byte ptr [esp+0x20], 0x04
    CallAt(c, 0x0011D640, 0x00579A4E);  // 00579A49 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 00579A4E lea ecx, [esp+0x0C]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 00579A52 mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00579A5F);  // 00579A5A call 0x0011D640
    c.ecx = R32(c.esp + 0x18u);  // 00579A5F mov ecx, [esp+0x18]
    c.edi = Pop(c);  // 00579A63 pop edi
    c.esi = Pop(c);  // 00579A64 pop esi
    W32(c.fs_base, c.ecx);  // 00579A65 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 00579A6C add esp, 0x1C
    return Ret(c);  // 00579A6F ret
}

// BroLvl_liberator_InitBombTargets (00579A70): the texts railroad.xmp, oil_refinery.xmp, oil_tanks.xmp, oil_tanks_small, oil_tankers3_white, oil_tankers3.xmp, oil_tankers2.xmp, oil_tanker.xmp, oil_refinery_d.xmp, oil_tanks_d.xmp, oil_tanks_small_d.xmp, oil_tankers3_white_d.xmp, oil_tankers2_d.xmp, oil_tanker_d.xmp; calls DynArray_ReserveString_PROLOGUE, ScriptString_SetText
void BroLvl_liberator_InitBombTargets(X86Context& c) {
    c.ecx = R32(0x921E54u);  // 00579A70 mov ecx, [0x00921E54]
    LoadSS(c, 0, R32(0x83EB9Cu));  // 00579A76 movss xmm0, dword ptr [0x0083EB9C]
    c.eax = 0u;  // 00579A7E xor eax, eax
    W8(c.ecx + 0xB90u, uint8_t((c.eax & 0xFF)));  // 00579A80 mov byte ptr [ecx+0xB90], al
    c.edx = R32(0x921E54u);  // 00579A86 mov edx, [0x00921E54]
    W32(c.edx + 0xC1Cu, c.xmm[0].u[0]);  // 00579A8C movss [edx+0xC1C], xmm0
    c.ecx = R32(0x921E54u);  // 00579A94 mov ecx, [0x00921E54]
    LoadSS(c, 0, R32(0x805D34u));  // 00579A9A movss xmm0, dword ptr [0x00805D34]
    W32(c.ecx + 0xA74u, c.xmm[0].u[0]);  // 00579AA2 movss [ecx+0xA74], xmm0
    c.edx = R32(0x921E54u);  // 00579AAA mov edx, [0x00921E54]
    LoadSS(c, 0, R32(0x83EF28u));  // 00579AB0 movss xmm0, dword ptr [0x0083EF28]
    W32(c.edx + 0xA54u, c.xmm[0].u[0]);  // 00579AB8 movss [edx+0xA54], xmm0
    c.ecx = R32(0x921E54u);  // 00579AC0 mov ecx, [0x00921E54]
    W8(c.ecx + 0x860u, uint8_t((c.eax & 0xFF)));  // 00579AC6 mov byte ptr [ecx+0x860], al
    c.edx = R32(0x921E54u);  // 00579ACC mov edx, [0x00921E54]
    W8(c.edx + 0x95Cu, uint8_t((c.eax & 0xFF)));  // 00579AD2 mov byte ptr [edx+0x95C], al
    c.ecx = R32(0x921E54u);  // 00579AD8 mov ecx, [0x00921E54]
    Push(c, c.esi);  // 00579ADE push esi
    W32(c.ecx + 0xA50u, c.eax);  // 00579ADF mov [ecx+0xA50], eax
    c.esi = R32(0x921E54u);  // 00579AE5 mov esi, [0x00921E54]
    c.ecx = R32(c.esi + 0x854u);  // 00579AEB mov ecx, [esi+0x854]
    c.esi = c.esi + 0x84Cu;  // 00579AF1 add esi, 0x84C
    if (c.ecx <= c.eax) {  // 00579AF9 jnbe 0x00579B06
        Push(c, 0x4u);  // 00579AFB push 0x04
        Push(c, 0x1u);  // 00579AFD push 0x01
        c.ecx = c.esi;  // 00579AFF mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x00579B06);  // 00579B01 call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 00579B06 mov ecx, [esi]
    Push(c, 0x805D24u);  // 00579B08 push 0x805D24
    CallAt(c, 0x0011DD20, 0x00579B12);  // 00579B0D call 0x0011DD20
    c.esi = R32(0x921E54u);  // 00579B12 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x854u);  // 00579B18 mov eax, [esi+0x854]
    c.esi = c.esi + 0x84Cu;  // 00579B1E add esi, 0x84C
    if (c.eax <= 0x1u) {  // 00579B27 jnbe 0x00579B34
        Push(c, 0x5u);  // 00579B29 push 0x05
        Push(c, 0x2u);  // 00579B2B push 0x02
        c.ecx = c.esi;  // 00579B2D mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x00579B34);  // 00579B2F call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 00579B34 mov ecx, [esi]
    c.ecx = c.ecx + 0x4u;  // 00579B36 add ecx, 0x04
    Push(c, 0x805D10u);  // 00579B39 push 0x805D10
    CallAt(c, 0x0011DD20, 0x00579B43);  // 00579B3E call 0x0011DD20
    c.esi = R32(0x921E54u);  // 00579B43 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x854u);  // 00579B49 mov eax, [esi+0x854]
    c.esi = c.esi + 0x84Cu;  // 00579B4F add esi, 0x84C
    if (c.eax <= 0x2u) {  // 00579B58 jnbe 0x00579B65
        Push(c, 0x6u);  // 00579B5A push 0x06
        Push(c, 0x3u);  // 00579B5C push 0x03
        c.ecx = c.esi;  // 00579B5E mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x00579B65);  // 00579B60 call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 00579B65 mov ecx, [esi]
    c.ecx = c.ecx + 0x8u;  // 00579B67 add ecx, 0x08
    Push(c, 0x805D00u);  // 00579B6A push 0x805D00
    CallAt(c, 0x0011DD20, 0x00579B74);  // 00579B6F call 0x0011DD20
    c.esi = R32(0x921E54u);  // 00579B74 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x854u);  // 00579B7A mov eax, [esi+0x854]
    c.esi = c.esi + 0x84Cu;  // 00579B80 add esi, 0x84C
    if (c.eax <= 0x3u) {  // 00579B89 jnbe 0x00579B96
        Push(c, 0x7u);  // 00579B8B push 0x07
        Push(c, 0x4u);  // 00579B8D push 0x04
        c.ecx = c.esi;  // 00579B8F mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x00579B96);  // 00579B91 call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 00579B96 mov ecx, [esi]
    c.ecx = c.ecx + 0xCu;  // 00579B98 add ecx, 0x0C
    Push(c, 0x805CF0u);  // 00579B9B push 0x805CF0
    CallAt(c, 0x0011DD20, 0x00579BA5);  // 00579BA0 call 0x0011DD20
    c.esi = R32(0x921E54u);  // 00579BA5 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x854u);  // 00579BAB mov eax, [esi+0x854]
    c.esi = c.esi + 0x84Cu;  // 00579BB1 add esi, 0x84C
    if (c.eax <= 0x4u) {  // 00579BBA jnbe 0x00579BC7
        Push(c, 0x8u);  // 00579BBC push 0x08
        Push(c, 0x5u);  // 00579BBE push 0x05
        c.ecx = c.esi;  // 00579BC0 mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x00579BC7);  // 00579BC2 call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 00579BC7 mov ecx, [esi]
    c.ecx = c.ecx + 0x10u;  // 00579BC9 add ecx, 0x10
    Push(c, 0x805CDCu);  // 00579BCC push 0x805CDC
    CallAt(c, 0x0011DD20, 0x00579BD6);  // 00579BD1 call 0x0011DD20
    c.esi = R32(0x921E54u);  // 00579BD6 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x854u);  // 00579BDC mov eax, [esi+0x854]
    c.esi = c.esi + 0x84Cu;  // 00579BE2 add esi, 0x84C
    if (c.eax <= 0x5u) {  // 00579BEB jnbe 0x00579BF8
        Push(c, 0x9u);  // 00579BED push 0x09
        Push(c, 0x6u);  // 00579BEF push 0x06
        c.ecx = c.esi;  // 00579BF1 mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x00579BF8);  // 00579BF3 call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 00579BF8 mov ecx, [esi]
    c.ecx = c.ecx + 0x14u;  // 00579BFA add ecx, 0x14
    Push(c, 0x805CC8u);  // 00579BFD push 0x805CC8
    CallAt(c, 0x0011DD20, 0x00579C07);  // 00579C02 call 0x0011DD20
    c.esi = R32(0x921E54u);  // 00579C07 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x854u);  // 00579C0D mov eax, [esi+0x854]
    c.esi = c.esi + 0x84Cu;  // 00579C13 add esi, 0x84C
    if (c.eax <= 0x6u) {  // 00579C1C jnbe 0x00579C29
        Push(c, 0xAu);  // 00579C1E push 0x0A
        Push(c, 0x7u);  // 00579C20 push 0x07
        c.ecx = c.esi;  // 00579C22 mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x00579C29);  // 00579C24 call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 00579C29 mov ecx, [esi]
    c.ecx = c.ecx + 0x18u;  // 00579C2B add ecx, 0x18
    Push(c, 0x805CB4u);  // 00579C2E push 0x805CB4
    CallAt(c, 0x0011DD20, 0x00579C38);  // 00579C33 call 0x0011DD20
    c.esi = R32(0x921E54u);  // 00579C38 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x854u);  // 00579C3E mov eax, [esi+0x854]
    c.esi = c.esi + 0x84Cu;  // 00579C44 add esi, 0x84C
    if (c.eax <= 0x7u) {  // 00579C4D jnbe 0x00579C5A
        Push(c, 0xBu);  // 00579C4F push 0x0B
        Push(c, 0x8u);  // 00579C51 push 0x08
        c.ecx = c.esi;  // 00579C53 mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x00579C5A);  // 00579C55 call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 00579C5A mov ecx, [esi]
    c.ecx = c.ecx + 0x1Cu;  // 00579C5C add ecx, 0x1C
    Push(c, 0x805CA4u);  // 00579C5F push 0x805CA4
    CallAt(c, 0x0011DD20, 0x00579C69);  // 00579C64 call 0x0011DD20
    c.esi = R32(0x921E54u);  // 00579C69 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x854u);  // 00579C6F mov eax, [esi+0x854]
    c.esi = c.esi + 0x84Cu;  // 00579C75 add esi, 0x84C
    if (c.eax <= 0x8u) {  // 00579C7E jnbe 0x00579C8B
        Push(c, 0xCu);  // 00579C80 push 0x0C
        Push(c, 0x9u);  // 00579C82 push 0x09
        c.ecx = c.esi;  // 00579C84 mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x00579C8B);  // 00579C86 call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 00579C8B mov ecx, [esi]
    c.ecx = c.ecx + 0x20u;  // 00579C8D add ecx, 0x20
    Push(c, 0x805C90u);  // 00579C90 push 0x805C90
    CallAt(c, 0x0011DD20, 0x00579C9A);  // 00579C95 call 0x0011DD20
    c.esi = R32(0x921E54u);  // 00579C9A mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x854u);  // 00579CA0 mov eax, [esi+0x854]
    c.esi = c.esi + 0x84Cu;  // 00579CA6 add esi, 0x84C
    if (c.eax <= 0x9u) {  // 00579CAF jnbe 0x00579CBC
        Push(c, 0xDu);  // 00579CB1 push 0x0D
        Push(c, 0xAu);  // 00579CB3 push 0x0A
        c.ecx = c.esi;  // 00579CB5 mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x00579CBC);  // 00579CB7 call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 00579CBC mov ecx, [esi]
    c.ecx = c.ecx + 0x24u;  // 00579CBE add ecx, 0x24
    Push(c, 0x805C80u);  // 00579CC1 push 0x805C80
    CallAt(c, 0x0011DD20, 0x00579CCB);  // 00579CC6 call 0x0011DD20
    c.esi = R32(0x921E54u);  // 00579CCB mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x854u);  // 00579CD1 mov eax, [esi+0x854]
    c.esi = c.esi + 0x84Cu;  // 00579CD7 add esi, 0x84C
    if (c.eax <= 0xAu) {  // 00579CE0 jnbe 0x00579CED
        Push(c, 0xEu);  // 00579CE2 push 0x0E
        Push(c, 0xBu);  // 00579CE4 push 0x0B
        c.ecx = c.esi;  // 00579CE6 mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x00579CED);  // 00579CE8 call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 00579CED mov ecx, [esi]
    c.ecx = c.ecx + 0x28u;  // 00579CEF add ecx, 0x28
    Push(c, 0x805C68u);  // 00579CF2 push 0x805C68
    CallAt(c, 0x0011DD20, 0x00579CFC);  // 00579CF7 call 0x0011DD20
    c.esi = R32(0x921E54u);  // 00579CFC mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x854u);  // 00579D02 mov eax, [esi+0x854]
    c.esi = c.esi + 0x84Cu;  // 00579D08 add esi, 0x84C
    if (c.eax <= 0xBu) {  // 00579D11 jnbe 0x00579D1E
        Push(c, 0xFu);  // 00579D13 push 0x0F
        Push(c, 0xCu);  // 00579D15 push 0x0C
        c.ecx = c.esi;  // 00579D17 mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x00579D1E);  // 00579D19 call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 00579D1E mov ecx, [esi]
    c.ecx = c.ecx + 0x2Cu;  // 00579D20 add ecx, 0x2C
    Push(c, 0x805C4Cu);  // 00579D23 push 0x805C4C
    CallAt(c, 0x0011DD20, 0x00579D2D);  // 00579D28 call 0x0011DD20
    c.esi = R32(0x921E54u);  // 00579D2D mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x854u);  // 00579D33 mov eax, [esi+0x854]
    c.esi = c.esi + 0x84Cu;  // 00579D39 add esi, 0x84C
    if (c.eax <= 0xCu) {  // 00579D42 jnbe 0x00579D4F
        Push(c, 0x10u);  // 00579D44 push 0x10
        Push(c, 0xDu);  // 00579D46 push 0x0D
        c.ecx = c.esi;  // 00579D48 mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x00579D4F);  // 00579D4A call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 00579D4F mov ecx, [esi]
    c.ecx = c.ecx + 0x30u;  // 00579D51 add ecx, 0x30
    Push(c, 0x805C4Cu);  // 00579D54 push 0x805C4C
    CallAt(c, 0x0011DD20, 0x00579D5E);  // 00579D59 call 0x0011DD20
    c.esi = R32(0x921E54u);  // 00579D5E mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x854u);  // 00579D64 mov eax, [esi+0x854]
    c.esi = c.esi + 0x84Cu;  // 00579D6A add esi, 0x84C
    if (c.eax <= 0xDu) {  // 00579D73 jnbe 0x00579D80
        Push(c, 0x11u);  // 00579D75 push 0x11
        Push(c, 0xEu);  // 00579D77 push 0x0E
        c.ecx = c.esi;  // 00579D79 mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x00579D80);  // 00579D7B call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 00579D80 mov ecx, [esi]
    c.ecx = c.ecx + 0x34u;  // 00579D82 add ecx, 0x34
    Push(c, 0x805C38u);  // 00579D85 push 0x805C38
    CallAt(c, 0x0011DD20, 0x00579D8F);  // 00579D8A call 0x0011DD20
    c.esi = R32(0x921E54u);  // 00579D8F mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x854u);  // 00579D95 mov eax, [esi+0x854]
    c.esi = c.esi + 0x84Cu;  // 00579D9B add esi, 0x84C
    if (c.eax <= 0xEu) {  // 00579DA4 jnbe 0x00579DB1
        Push(c, 0x12u);  // 00579DA6 push 0x12
        Push(c, 0xFu);  // 00579DA8 push 0x0F
        c.ecx = c.esi;  // 00579DAA mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x00579DB1);  // 00579DAC call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 00579DB1 mov ecx, [esi]
    c.ecx = c.ecx + 0x38u;  // 00579DB3 add ecx, 0x38
    Push(c, 0x805C24u);  // 00579DB6 push 0x805C24
    CallAt(c, 0x0011DD20, 0x00579DC0);  // 00579DBB call 0x0011DD20
    c.esi = Pop(c);  // 00579DC0 pop esi
    return Ret(c);  // 00579DC1 ret
}

// BroLvl_liberator_InitBombTargets_Threads (0057AE40): a piece of BroLvl_liberator_InitBombTargets (+0x13D0); the thread loop of BroLvl_liberator_InitBombTargets; calls DynArray_Resize, Scr_AddThreadImport; a loop
void BroLvl_liberator_InitBombTargets_Threads(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x921E54u);  // 0057AE40 mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0xDF0u);  // 0057AE45 mov ecx, [eax+0xDF0]
    Push(c, c.esi);  // 0057AE4B push esi
    c.esi = 0u;  // 0057AE4C xor esi, esi
    ua = c.ecx;
    Push(c, c.edi);  // 0057AE50 push edi
    if (int32_t(ua) <= 0) goto loc_0057AEA5;  // 0057AE51 jle 0x0057AEA5
loc_0057AE53:
    c.edi = c.eax + 0xDE8u;  // 0057AE53 lea edi, [eax+0xDE8]
    if (c.esi < R32(c.edi + 0x8u)) {  // 0057AE5C jnb 0x0057AE65
        c.eax = R32(c.edi);  // 0057AE5E mov eax, [edi]
        c.eax = c.eax + c.esi * 4;  // 0057AE60 lea eax, [eax+esi*4]
        goto loc_0057AE79;  // 0057AE63 jmp 0x0057AE79
    }
    c.eax = c.esi + 0x1u;  // 0057AE65 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 0057AE68 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 0057AE6B push ecx
    Push(c, c.eax);  // 0057AE6C push eax
    c.ecx = c.edi;  // 0057AE6D mov ecx, edi
    CallAt(c, 0x00015A90, 0x0057AE74);  // 0057AE6F call 0x00015A90
    c.edx = R32(c.edi);  // 0057AE74 mov edx, [edi]
    c.eax = c.edx + c.esi * 4;  // 0057AE76 lea eax, [edx+esi*4]
loc_0057AE79:
    c.eax = R32(c.eax);  // 0057AE79 mov eax, [eax]
    Push(c, c.ecx);  // 0057AE7B push ecx
    c.ecx = c.esp;  // 0057AE7C mov ecx, esp
    Push(c, 0x567100u);  // 0057AE7E push 0x567100
    Push(c, 0x0u);  // 0057AE83 push 0x00
    Push(c, 0x0u);  // 0057AE85 push 0x00
    Push(c, 0x0u);  // 0057AE87 push 0x00
    Push(c, 0x0u);  // 0057AE89 push 0x00
    W32(c.ecx, c.eax);  // 0057AE8B mov [ecx], eax
    CallAt(c, 0x0011A910, 0x0057AE92);  // 0057AE8D call 0x0011A910
    c.eax = R32(0x921E54u);  // 0057AE92 mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0xDF0u);  // 0057AE97 mov ecx, [eax+0xDF0]
    c.esp = c.esp + 0x18u;  // 0057AE9D add esp, 0x18
    c.esi = c.esi + 1u;  // 0057AEA0 inc esi
    if (int32_t(c.esi) < int32_t(c.ecx)) goto loc_0057AE53;  // 0057AEA3 jl 0x0057AE53
loc_0057AEA5:
    c.edi = Pop(c);  // 0057AEA5 pop edi
    c.esi = Pop(c);  // 0057AEA6 pop esi
    return Ret(c);  // 0057AEA7 ret
}

// BroLvl_liberator_FighterFlyby (0057CC20): the texts ^1ERROR - SELF.AD NOT DEFINED FOR FLYBY, ^1ERROR - LOCALSPEED FAILED TO GET SET, LIKELY CAUSE == UNKNOWN AD, FW190, P38; calls ScrField_h00000c44_IsDefined_LIBEATOR, ScrCall_SendGameMessageBoldCStr_LIBEATOR, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, Scr_IntToFloat, ScrHandle_GetString2B50, ScriptString_Equals, ScriptString_Release, ScrField_77C745B5_LIBEATOR, DynArray_Resize4_PROLOGUE, ScrField_flyby_start_dist_LIBEATOR; the script interface's 0x92222C, 0x922928, 0x92216C; an SEH frame
void BroLvl_liberator_FighterFlyby(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0057CC20 push 0xFFFFFFFF
    Push(c, 0x34C9EEu);  // 0057CC22 push 0x34C9EE
    c.eax = R32(c.fs_base);  // 0057CC27 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0057CC2D push eax
    W32(c.fs_base, c.esp);  // 0057CC2E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0057CC35 sub esp, 0x0C
    LoadSS(c, 0, R32(0x922EACu));  // 0057CC38 movss xmm0, dword ptr [0x00922EAC]
    Push(c, c.ebx);  // 0057CC40 push ebx
    Push(c, c.ebp);  // 0057CC41 push ebp
    c.ebp = R32(c.esp + 0x24u);  // 0057CC42 mov ebp, [esp+0x24]
    Push(c, c.esi);  // 0057CC46 push esi
    Push(c, c.edi);  // 0057CC47 push edi
    Push(c, c.ecx);  // 0057CC48 push ecx
    c.eax = c.esp;  // 0057CC49 mov eax, esp
    c.esi = c.esp + 0x17u;  // 0057CC4B lea esi, [esp+0x17]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0057CC4F movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.esp);  // 0057CC55 mov [esp+0x1C], esp
    W32(c.eax, c.ebp);  // 0057CC59 mov [eax], ebp
    CallAt(c, 0x0056BBF0, 0x0057CC60);  // 0057CC5B call 0x0056BBF0
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0057CC60 mov al, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0057CC62 add esp, 0x04
    if ((c.eax & 0xFF) == 0) {  // 0057CC67 jnz 0x0057CC89
        Push(c, 0x805E54u);  // 0057CC69 push 0x805E54
        CallAt(c, 0x005B45B0, 0x0057CC73);  // 0057CC6E call 0x005B45B0
        c.esp = c.esp + 0x4u;  // 0057CC73 add esp, 0x04
        c.ecx = R32(c.esp + 0x1Cu);  // 0057CC76 mov ecx, [esp+0x1C]
        W32(c.fs_base, c.ecx);  // 0057CC7A mov fs:[0x00000000], ecx
        c.edi = Pop(c);  // 0057CC81 pop edi
        c.esi = Pop(c);  // 0057CC82 pop esi
        c.ebp = Pop(c);  // 0057CC83 pop ebp
        c.ebx = Pop(c);  // 0057CC84 pop ebx
        c.esp = c.esp + 0x18u;  // 0057CC85 add esp, 0x18
        return Ret(c);  // 0057CC88 ret
    }
    Push(c, c.ebp);  // 0057CC89 push ebp
    CallAt(c, 0x0011DB20, 0x0057CC8F);  // 0057CC8A call 0x0011DB20
    c.esi = c.eax;  // 0057CC8F mov esi, eax
    c.esp = c.esp + 0x4u;  // 0057CC91 add esp, 0x04
    if (c.esi == 0) {  // 0057CC96 jnz 0x0057CC9D
        c.esi = 0x922E94u;  // 0057CC98 mov esi, 0x922E94
    }
    Push(c, 0xC44u);  // 0057CC9D push 0xC44
    c.ecx = c.esi;  // 0057CCA2 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0057CCA9);  // 0057CCA4 call 0x0011DB70
    if (c.eax == 0) {  // 0057CCAB jnz 0x0057CCBF
        c.eax = R32(0x922EC0u);  // 0057CCAD mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0057CCB2 push eax
        Push(c, 0xC44u);  // 0057CCB3 push 0xC44
        c.ecx = c.esi;  // 0057CCB8 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0057CCBF);  // 0057CCBA call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 0057CCBF mov eax, [eax]
    c.eax = c.eax + 0xFFFFFFFDu;  // 0057CCC1 add eax, 0xFFFFFFFD
    if (c.eax > 0x9u) goto loc_0057CD1A;  // 0057CCC7 jnbe 0x0057CD1A
    c.eax = uint32_t(R8(c.eax + 0x57CEC4u));  // 0057CCC9 movzx eax, byte ptr [eax+0x57CEC4]
    switch (R32(c.eax * 4 + 0x57CEB0u)) {  // 0057CCD0 jmp [eax*4+0x57CEB0]
    case 0x57CCD7u: goto loc_0057CCD7;
    case 0x57CCE5u: goto loc_0057CCE5;
    case 0x57CCF3u: goto loc_0057CCF3;
    case 0x57CD02u: goto loc_0057CD02;
    case 0x57CD1Au: goto loc_0057CD1A;
    default: return Jump(c, R32(c.eax * 4 + 0x57CEB0u));
    }
loc_0057CCD7:
    c.ecx = R32(0x921E54u);  // 0057CCD7 mov ecx, [0x00921E54]
    c.edx = R32(c.ecx + 0xD9Cu);  // 0057CCDD mov edx, [ecx+0xD9C]
    goto loc_0057CD0E;  // 0057CCE3 jmp 0x0057CD0E
loc_0057CCE5:
    c.eax = R32(0x921E54u);  // 0057CCE5 mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0xD1Cu);  // 0057CCEA mov ecx, [eax+0xD1C]
    Push(c, c.ecx);  // 0057CCF0 push ecx
    goto loc_0057CD0F;  // 0057CCF1 jmp 0x0057CD0F
loc_0057CCF3:
    c.edx = R32(0x921E54u);  // 0057CCF3 mov edx, [0x00921E54]
    c.eax = R32(c.edx + 0xD9Cu);  // 0057CCF9 mov eax, [edx+0xD9C]
    Push(c, c.eax);  // 0057CCFF push eax
    goto loc_0057CD0F;  // 0057CD00 jmp 0x0057CD0F
loc_0057CD02:
    c.ecx = R32(0x921E54u);  // 0057CD02 mov ecx, [0x00921E54]
    c.edx = R32(c.ecx + 0xA48u);  // 0057CD08 mov edx, [ecx+0xA48]
loc_0057CD0E:
    Push(c, c.edx);  // 0057CD0E push edx
loc_0057CD0F:
    c.ecx = c.esp + 0x18u;  // 0057CD0F lea ecx, [esp+0x18]
    CallAt(c, 0x0011B470, 0x0057CD18);  // 0057CD13 call 0x0011B470
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0057CD18 fstp st0
loc_0057CD1A:
    c.eax = R32(c.esp + 0x14u);  // 0057CD1A mov eax, [esp+0x14]
    W32(c.esp + 0x18u, c.eax);  // 0057CD1E mov [esp+0x18], eax
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 0057CD22 movss xmm0, dword ptr [esp+0x18]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 0057CD2F lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0057CD33 jp 0x0057CD55
        Push(c, 0x805E10u);  // 0057CD35 push 0x805E10
        CallAt(c, 0x005B45B0, 0x0057CD3F);  // 0057CD3A call 0x005B45B0
        c.esp = c.esp + 0x4u;  // 0057CD3F add esp, 0x04
        c.ecx = R32(c.esp + 0x1Cu);  // 0057CD42 mov ecx, [esp+0x1C]
        W32(c.fs_base, c.ecx);  // 0057CD46 mov fs:[0x00000000], ecx
        c.edi = Pop(c);  // 0057CD4D pop edi
        c.esi = Pop(c);  // 0057CD4E pop esi
        c.ebp = Pop(c);  // 0057CD4F pop ebp
        c.ebx = Pop(c);  // 0057CD50 pop ebx
        c.esp = c.esp + 0x18u;  // 0057CD51 add esp, 0x18
        return Ret(c);  // 0057CD54 ret
    }
    Push(c, 0x4u);  // 0057CD55 push 0x04
    CallAt(c, R32(0x92222Cu), 0x0057CD5D);  // 0057CD57 call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 0057CD5D add esp, 0x04
    c.ecx = c.esp + 0x18u;  // 0057CD60 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0057CD64 push ecx
    c.ecx = c.esp + 0x30u;  // 0057CD65 lea ecx, [esp+0x30]
    c.esi = c.eax;  // 0057CD69 mov esi, eax
    CallAt(c, 0x00119EF0, 0x0057CD70);  // 0057CD6B call 0x00119EF0
    Push(c, 0x805884u);  // 0057CD70 push 0x805884
    Push(c, c.eax);  // 0057CD75 push eax
    W32(c.esp + 0x2Cu, 0x0u);  // 0057CD76 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, 0x0011D7C0, 0x0057CD83);  // 0057CD7E call 0x0011D7C0
    c.edi = c.edi | 0xFFFFFFFFu;  // 0057CD83 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 0057CD86 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 0057CD89 lea ecx, [esp+0x18]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0057CD8D mov bl, al
    W32(c.esp + 0x24u, c.edi);  // 0057CD8F mov [esp+0x24], edi
    CallAt(c, 0x0011D640, 0x0057CD98);  // 0057CD93 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 0057CD9A jz 0x0057CDAC
        Push(c, 0x3u);  // 0057CD9C push 0x03
        CallAt(c, R32(0x92222Cu), 0x0057CDA4);  // 0057CD9E call [0x0092222C]
        c.esi = c.eax;  // 0057CDA4 mov esi, eax
        c.esp = c.esp + 0x4u;  // 0057CDA6 add esp, 0x04
        c.esi = c.esi + 0x4u;  // 0057CDA9 add esi, 0x04
    }
    c.edx = c.esp + 0x18u;  // 0057CDAC lea edx, [esp+0x18]
    Push(c, c.edx);  // 0057CDB0 push edx
    c.ecx = c.esp + 0x30u;  // 0057CDB1 lea ecx, [esp+0x30]
    CallAt(c, 0x00119EF0, 0x0057CDBA);  // 0057CDB5 call 0x00119EF0
    Push(c, 0x7FDEB4u);  // 0057CDBA push 0x7FDEB4
    Push(c, c.eax);  // 0057CDBF push eax
    W32(c.esp + 0x2Cu, 0x1u);  // 0057CDC0 mov dword ptr [esp+0x2C], 0x01
    CallAt(c, 0x0011D7C0, 0x0057CDCD);  // 0057CDC8 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0057CDCD add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 0057CDD0 lea ecx, [esp+0x18]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0057CDD4 mov bl, al
    W32(c.esp + 0x24u, c.edi);  // 0057CDD6 mov [esp+0x24], edi
    CallAt(c, 0x0011D640, 0x0057CDDF);  // 0057CDDA call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 0057CDE1 jz 0x0057CDF3
        Push(c, 0x3u);  // 0057CDE3 push 0x03
        CallAt(c, R32(0x92222Cu), 0x0057CDEB);  // 0057CDE5 call [0x0092222C]
        c.esi = c.eax;  // 0057CDEB mov esi, eax
        c.esp = c.esp + 0x4u;  // 0057CDED add esp, 0x04
        c.esi = c.esi + 0x7u;  // 0057CDF0 add esi, 0x07
    }
    Push(c, c.ecx);  // 0057CDF3 push ecx
    c.eax = c.esp;  // 0057CDF4 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 0057CDF6 mov [esp+0x30], esp
    W32(c.eax, c.ebp);  // 0057CDFA mov [eax], ebp
    CallAt(c, 0x0056A720, 0x0057CE01);  // 0057CDFC call 0x0056A720
    W32(c.eax, c.esi);  // 0057CE01 mov [eax], esi
    c.edi = R32(0x921E54u);  // 0057CE03 mov edi, [0x00921E54]
    c.eax = R32(c.edi + 0x9F0u);  // 0057CE09 mov eax, [edi+0x9F0]
    c.edi = c.edi + 0x9E8u;  // 0057CE0F add edi, 0x9E8
    c.esp = c.esp + 0x4u;  // 0057CE15 add esp, 0x04
    if (c.esi >= c.eax) {  // 0057CE1A jb 0x0057CE2B
        c.ecx = c.esi + 0x4u;  // 0057CE1C lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 0057CE1F push ecx
        c.edx = c.esi + 0x1u;  // 0057CE20 lea edx, [esi+0x01]
        Push(c, c.edx);  // 0057CE23 push edx
        c.ecx = c.edi;  // 0057CE24 mov ecx, edi
        CallAt(c, 0x0045CAD0, 0x0057CE2B);  // 0057CE26 call 0x0045CAD0
    }
    c.eax = R32(c.edi);  // 0057CE2B mov eax, [edi]
    c.ecx = R32(c.esp + 0x14u);  // 0057CE2D mov ecx, [esp+0x14]
    W32(c.esp + 0x2Cu, c.ecx);  // 0057CE31 mov [esp+0x2C], ecx
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 0057CE35 movss xmm0, dword ptr [esp+0x2C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EE64u));  // 0057CE3B mulss xmm0, [0x0083EE64]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.eax + c.esi * 4));  // 0057CE43 mulss xmm0, [eax+esi*4]
    Push(c, c.ecx);  // 0057CE48 push ecx
    c.esi = c.eax + c.esi * 4;  // 0057CE49 lea esi, [eax+esi*4]
    c.eax = c.esp;  // 0057CE4C mov eax, esp
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0057CE4E movss [esp+0x30], xmm0
    W32(c.esp + 0x1Cu, c.esp);  // 0057CE54 mov [esp+0x1C], esp
    W32(c.eax, c.ebp);  // 0057CE58 mov [eax], ebp
    CallAt(c, 0x0056AB10, 0x0057CE5F);  // 0057CE5A call 0x0056AB10
    c.edx = R32(c.esp + 0x30u);  // 0057CE5F mov edx, [esp+0x30]
    Push(c, 0xCu);  // 0057CE63 push 0x0C
    W32(c.eax, c.edx);  // 0057CE65 mov [eax], edx
    CallAt(c, R32(0x922928u), 0x0057CE6D);  // 0057CE67 call [0x00922928]
    c.esp = c.esp + 0x8u;  // 0057CE6D add esp, 0x08
    if (c.eax != 0) {  // 0057CE72 jz 0x0057CE86
        W32(c.eax, 0x7F5BA0u);  // 0057CE74 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5730B0u);  // 0057CE7A mov dword ptr [eax+0x04], 0x5730B0
        W32(c.eax + 0x8u, c.ebp);  // 0057CE81 mov [eax+0x08], ebp
        goto loc_0057CE88;  // 0057CE84 jmp 0x0057CE88
    }
    c.eax = 0u;  // 0057CE86 xor eax, eax
loc_0057CE88:
    Push(c, 0x0u);  // 0057CE88 push 0x00
    Push(c, c.eax);  // 0057CE8A push eax
    Push(c, c.ebp);  // 0057CE8B push ebp
    Push(c, 0x0u);  // 0057CE8C push 0x00
    Push(c, 0x0u);  // 0057CE8E push 0x00
    Push(c, 0x0u);  // 0057CE90 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0057CE98);  // 0057CE92 call [0x0092216C]
    c.ecx = R32(c.esp + 0x34u);  // 0057CE98 mov ecx, [esp+0x34]
    c.esp = c.esp + 0x18u;  // 0057CE9C add esp, 0x18
    c.edi = Pop(c);  // 0057CE9F pop edi
    c.esi = Pop(c);  // 0057CEA0 pop esi
    c.ebp = Pop(c);  // 0057CEA1 pop ebp
    W32(c.fs_base, c.ecx);  // 0057CEA2 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0057CEA9 pop ebx
    c.esp = c.esp + 0x18u;  // 0057CEAA add esp, 0x18
    return Ret(c);  // 0057CEAD ret
}

// BroLvl_liberator_FighterBuzzFlyby (0057CED0): a piece of BroLvl_liberator_FighterFlyby (+0x2B0); the buzz flyby part of BroLvl_liberator_FighterFlyby; the texts ^1ERROR - SELF.AD NOT DEFINED FOR BUZZ_FLYBY, ^1ERROR - LOCALSPEED FAILED TO GET SET, LIKELY CAUSE == UNKNOWN AD; calls ScrField_h00000c44_IsDefined_LIBEATOR, ScrCall_SendGameMessageBoldCStr_LIBEATOR, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, Scr_IntToFloat, ScrField_77C745B5_LIBEATOR, DynArray_Resize4_PROLOGUE, ScrField_flyby_start_dist_LIBEATOR, Scr_AddThreadImport; the script interface's 0x92222C
void BroLvl_liberator_FighterBuzzFlyby(X86Context& c) {
    Push(c, c.ecx);  // 0057CED0 push ecx
    LoadSS(c, 0, R32(0x922EACu));  // 0057CED1 movss xmm0, dword ptr [0x00922EAC]
    Push(c, c.ebx);  // 0057CED9 push ebx
    c.ebx = R32(c.esp + 0xCu);  // 0057CEDA mov ebx, [esp+0x0C]
    Push(c, c.ebp);  // 0057CEDE push ebp
    Push(c, c.esi);  // 0057CEDF push esi
    Push(c, c.edi);  // 0057CEE0 push edi
    Push(c, c.ecx);  // 0057CEE1 push ecx
    c.eax = c.esp;  // 0057CEE2 mov eax, esp
    c.esi = c.esp + 0x1Cu;  // 0057CEE4 lea esi, [esp+0x1C]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0057CEE8 movss [esp+0x14], xmm0
    W32(c.eax, c.ebx);  // 0057CEEE mov [eax], ebx
    CallAt(c, 0x0056BBF0, 0x0057CEF5);  // 0057CEF0 call 0x0056BBF0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0057CEF5 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0057CEF7 add esp, 0x04
    if ((c.ecx & 0xFF) == 0) {  // 0057CEFC jnz 0x0057CF11
        Push(c, 0x805E7Cu);  // 0057CEFE push 0x805E7C
        CallAt(c, 0x005B45B0, 0x0057CF08);  // 0057CF03 call 0x005B45B0
        c.esp = c.esp + 0x4u;  // 0057CF08 add esp, 0x04
        c.edi = Pop(c);  // 0057CF0B pop edi
        c.esi = Pop(c);  // 0057CF0C pop esi
        c.ebp = Pop(c);  // 0057CF0D pop ebp
        c.ebx = Pop(c);  // 0057CF0E pop ebx
        c.ecx = Pop(c);  // 0057CF0F pop ecx
        return Ret(c);  // 0057CF10 ret
    }
    Push(c, c.ebx);  // 0057CF11 push ebx
    CallAt(c, 0x0011DB20, 0x0057CF17);  // 0057CF12 call 0x0011DB20
    c.esi = c.eax;  // 0057CF17 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0057CF19 add esp, 0x04
    if (c.esi == 0) {  // 0057CF1E jnz 0x0057CF25
        c.esi = 0x922E94u;  // 0057CF20 mov esi, 0x922E94
    }
    Push(c, 0xC44u);  // 0057CF25 push 0xC44
    c.ecx = c.esi;  // 0057CF2A mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0057CF31);  // 0057CF2C call 0x0011DB70
    if (c.eax == 0) {  // 0057CF33 jnz 0x0057CF47
        c.eax = R32(0x922EC0u);  // 0057CF35 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0057CF3A push eax
        Push(c, 0xC44u);  // 0057CF3B push 0xC44
        c.ecx = c.esi;  // 0057CF40 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0057CF47);  // 0057CF42 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 0057CF47 mov eax, [eax]
    c.eax = c.eax + 0xFFFFFFFDu;  // 0057CF49 add eax, 0xFFFFFFFD
    if (c.eax > 0x9u) goto loc_0057CFA2;  // 0057CF4F jnbe 0x0057CFA2
    c.eax = uint32_t(R8(c.eax + 0x57D078u));  // 0057CF51 movzx eax, byte ptr [eax+0x57D078]
    switch (R32(c.eax * 4 + 0x57D064u)) {  // 0057CF58 jmp [eax*4+0x57D064]
    case 0x57CF5Fu: goto loc_0057CF5F;
    case 0x57CF6Du: goto loc_0057CF6D;
    case 0x57CF7Bu: goto loc_0057CF7B;
    case 0x57CF8Au: goto loc_0057CF8A;
    case 0x57CFA2u: goto loc_0057CFA2;
    default: return Jump(c, R32(c.eax * 4 + 0x57D064u));
    }
loc_0057CF5F:
    c.ecx = R32(0x921E54u);  // 0057CF5F mov ecx, [0x00921E54]
    c.edx = R32(c.ecx + 0xD9Cu);  // 0057CF65 mov edx, [ecx+0xD9C]
    goto loc_0057CF96;  // 0057CF6B jmp 0x0057CF96
loc_0057CF6D:
    c.eax = R32(0x921E54u);  // 0057CF6D mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0xD1Cu);  // 0057CF72 mov ecx, [eax+0xD1C]
    Push(c, c.ecx);  // 0057CF78 push ecx
    goto loc_0057CF97;  // 0057CF79 jmp 0x0057CF97
loc_0057CF7B:
    c.edx = R32(0x921E54u);  // 0057CF7B mov edx, [0x00921E54]
    c.eax = R32(c.edx + 0xD9Cu);  // 0057CF81 mov eax, [edx+0xD9C]
    Push(c, c.eax);  // 0057CF87 push eax
    goto loc_0057CF97;  // 0057CF88 jmp 0x0057CF97
loc_0057CF8A:
    c.ecx = R32(0x921E54u);  // 0057CF8A mov ecx, [0x00921E54]
    c.edx = R32(c.ecx + 0xA48u);  // 0057CF90 mov edx, [ecx+0xA48]
loc_0057CF96:
    Push(c, c.edx);  // 0057CF96 push edx
loc_0057CF97:
    c.ecx = c.esp + 0x14u;  // 0057CF97 lea ecx, [esp+0x14]
    CallAt(c, 0x0011B470, 0x0057CFA0);  // 0057CF9B call 0x0011B470
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0057CFA0 fstp st0
loc_0057CFA2:
    c.ebp = R32(c.esp + 0x10u);  // 0057CFA2 mov ebp, [esp+0x10]
    W32(c.esp + 0x18u, c.ebp);  // 0057CFA6 mov [esp+0x18], ebp
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 0057CFAA movss xmm0, dword ptr [esp+0x18]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 0057CFB7 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0057CFBB jp 0x0057CFD0
        Push(c, 0x805E10u);  // 0057CFBD push 0x805E10
        CallAt(c, 0x005B45B0, 0x0057CFC7);  // 0057CFC2 call 0x005B45B0
        c.esp = c.esp + 0x4u;  // 0057CFC7 add esp, 0x04
        c.edi = Pop(c);  // 0057CFCA pop edi
        c.esi = Pop(c);  // 0057CFCB pop esi
        c.ebp = Pop(c);  // 0057CFCC pop ebp
        c.ebx = Pop(c);  // 0057CFCD pop ebx
        c.ecx = Pop(c);  // 0057CFCE pop ecx
        return Ret(c);  // 0057CFCF ret
    }
    Push(c, 0x4u);  // 0057CFD0 push 0x04
    CallAt(c, R32(0x92222Cu), 0x0057CFD8);  // 0057CFD2 call [0x0092222C]
    c.esi = c.eax;  // 0057CFD8 mov esi, eax
    c.eax = c.esp;  // 0057CFDA mov eax, esp
    W32(c.eax, c.ebx);  // 0057CFDC mov [eax], ebx
    CallAt(c, 0x0056A720, 0x0057CFE3);  // 0057CFDE call 0x0056A720
    W32(c.eax, c.esi);  // 0057CFE3 mov [eax], esi
    c.edi = R32(0x921E54u);  // 0057CFE5 mov edi, [0x00921E54]
    c.eax = R32(c.edi + 0xCF4u);  // 0057CFEB mov eax, [edi+0xCF4]
    c.edi = c.edi + 0xCECu;  // 0057CFF1 add edi, 0xCEC
    c.esp = c.esp + 0x4u;  // 0057CFF7 add esp, 0x04
    if (c.esi >= c.eax) {  // 0057CFFC jb 0x0057D00D
        c.ecx = c.esi + 0x4u;  // 0057CFFE lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 0057D001 push ecx
        c.edx = c.esi + 0x1u;  // 0057D002 lea edx, [esi+0x01]
        Push(c, c.edx);  // 0057D005 push edx
        c.ecx = c.edi;  // 0057D006 mov ecx, edi
        CallAt(c, 0x0045CAD0, 0x0057D00D);  // 0057D008 call 0x0045CAD0
    }
    c.eax = R32(c.edi);  // 0057D00D mov eax, [edi]
    LoadSS(c, 1, R32(c.eax + c.esi * 4));  // 0057D00F movss xmm1, dword ptr [eax+esi*4]
    c.esi = c.eax + c.esi * 4;  // 0057D014 lea esi, [eax+esi*4]
    W32(c.esp + 0x18u, c.ebp);  // 0057D017 mov [esp+0x18], ebp
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 0057D01B movss xmm0, dword ptr [esp+0x18]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EE64u));  // 0057D021 mulss xmm0, [0x0083EE64]
    Push(c, c.ecx);  // 0057D029 push ecx
    c.eax = c.esp;  // 0057D02A mov eax, esp
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0057D02C mulss xmm1, xmm0
    W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 0057D030 movss [esp+0x1C], xmm1
    W32(c.eax, c.ebx);  // 0057D036 mov [eax], ebx
    CallAt(c, 0x0056AB10, 0x0057D03D);  // 0057D038 call 0x0056AB10
    c.ecx = R32(c.esp + 0x1Cu);  // 0057D03D mov ecx, [esp+0x1C]
    W32(c.eax, c.ecx);  // 0057D041 mov [eax], ecx
    c.eax = c.esp;  // 0057D043 mov eax, esp
    Push(c, 0x573600u);  // 0057D045 push 0x573600
    Push(c, 0x0u);  // 0057D04A push 0x00
    Push(c, 0x0u);  // 0057D04C push 0x00
    Push(c, 0x0u);  // 0057D04E push 0x00
    Push(c, 0x0u);  // 0057D050 push 0x00
    W32(c.eax, c.ebx);  // 0057D052 mov [eax], ebx
    CallAt(c, 0x0011A910, 0x0057D059);  // 0057D054 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0057D059 add esp, 0x18
    c.edi = Pop(c);  // 0057D05C pop edi
    c.esi = Pop(c);  // 0057D05D pop esi
    c.ebp = Pop(c);  // 0057D05E pop ebp
    c.ebx = Pop(c);  // 0057D05F pop ebx
    c.ecx = Pop(c);  // 0057D060 pop ecx
    return Ret(c);  // 0057D061 ret
}

// BroLvl_liberator_Call922568 (0057F150): 0x922568 on the entity; calls DynArray_Resize; the script interface's 0x922568; no return of its own (runs on or jumps on)
void BroLvl_liberator_Call922568(X86Context& c) {
    Push(c, c.esi);  // 0057F150 push esi
    c.esi = R32(0x921E54u);  // 0057F151 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 0057F157 mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 0057F15D add esi, 0xCFC
    if (c.eax <= 0x5u) {  // 0057F166 jnbe 0x0057F173
        Push(c, 0x9u);  // 0057F168 push 0x09
        Push(c, 0x6u);  // 0057F16A push 0x06
        c.ecx = c.esi;  // 0057F16C mov ecx, esi
        CallAt(c, 0x00015A90, 0x0057F173);  // 0057F16E call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0057F173 mov eax, [esi]
    c.eax = c.eax + 0x14u;  // 0057F175 add eax, 0x14
    c.eax = R32(c.eax);  // 0057F178 mov eax, [eax]
    Push(c, c.eax);  // 0057F17A push eax
    CallAt(c, R32(0x922568u), 0x0057F181);  // 0057F17B call [0x00922568]
    c.esi = R32(0x921E54u);  // 0057F181 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 0057F187 mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 0057F18D add esi, 0xCFC
    c.esp = c.esp + 0x4u;  // 0057F193 add esp, 0x04
    if (int32_t(c.eax) == 0) {  // 0057F198 jnbe 0x0057F1A5
        Push(c, 0x4u);  // 0057F19A push 0x04
        Push(c, 0x1u);  // 0057F19C push 0x01
        c.ecx = c.esi;  // 0057F19E mov ecx, esi
        CallAt(c, 0x00015A90, 0x0057F1A5);  // 0057F1A0 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 0057F1A5 mov esi, [esi]
    c.ecx = R32(c.esi);  // 0057F1A7 mov ecx, [esi]
    Push(c, c.ecx);  // 0057F1A9 push ecx
    CallAt(c, R32(0x922568u), 0x0057F1B0);  // 0057F1AA call [0x00922568]
    c.esi = R32(0x921E54u);  // 0057F1B0 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 0057F1B6 mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 0057F1BC add esi, 0xCFC
    c.esp = c.esp + 0x4u;  // 0057F1C2 add esp, 0x04
    if (c.eax <= 0x1u) {  // 0057F1C8 jnbe 0x0057F1D5
        Push(c, 0x5u);  // 0057F1CA push 0x05
        Push(c, 0x2u);  // 0057F1CC push 0x02
        c.ecx = c.esi;  // 0057F1CE mov ecx, esi
        CallAt(c, 0x00015A90, 0x0057F1D5);  // 0057F1D0 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0057F1D5 mov eax, [esi]
    c.edx = R32(c.eax + 0x4u);  // 0057F1D7 mov edx, [eax+0x04]
    c.eax = c.eax + 0x4u;  // 0057F1DA add eax, 0x04
    Push(c, c.edx);  // 0057F1DD push edx
    CallAt(c, R32(0x922568u), 0x0057F1E4);  // 0057F1DE call [0x00922568]
    c.esi = R32(0x921E54u);  // 0057F1E4 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 0057F1EA mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 0057F1F0 add esi, 0xCFC
    c.esp = c.esp + 0x4u;  // 0057F1F6 add esp, 0x04
    if (c.eax <= 0x2u) {  // 0057F1FC jnbe 0x0057F209
        Push(c, 0x6u);  // 0057F1FE push 0x06
        Push(c, 0x3u);  // 0057F200 push 0x03
        c.ecx = c.esi;  // 0057F202 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0057F209);  // 0057F204 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0057F209 mov eax, [esi]
    c.eax = c.eax + 0x8u;  // 0057F20B add eax, 0x08
    c.eax = R32(c.eax);  // 0057F20E mov eax, [eax]
    Push(c, c.eax);  // 0057F210 push eax
    CallAt(c, R32(0x922568u), 0x0057F217);  // 0057F211 call [0x00922568]
    c.esi = R32(0x921E54u);  // 0057F217 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 0057F21D mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 0057F223 add esi, 0xCFC
    c.esp = c.esp + 0x4u;  // 0057F229 add esp, 0x04
    if (c.eax <= 0x3u) {  // 0057F22F jnbe 0x0057F23C
        Push(c, 0x7u);  // 0057F231 push 0x07
        Push(c, 0x4u);  // 0057F233 push 0x04
        c.ecx = c.esi;  // 0057F235 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0057F23C);  // 0057F237 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0057F23C mov eax, [esi]
    c.ecx = R32(c.eax + 0xCu);  // 0057F23E mov ecx, [eax+0x0C]
    c.eax = c.eax + 0xCu;  // 0057F241 add eax, 0x0C
    Push(c, c.ecx);  // 0057F244 push ecx
    CallAt(c, R32(0x922568u), 0x0057F24B);  // 0057F245 call [0x00922568]
    c.esi = R32(0x921E54u);  // 0057F24B mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 0057F251 mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 0057F257 add esi, 0xCFC
    c.esp = c.esp + 0x4u;  // 0057F25D add esp, 0x04
    if (c.eax <= 0x4u) {  // 0057F263 jnbe 0x0057F270
        Push(c, 0x8u);  // 0057F265 push 0x08
        Push(c, 0x5u);  // 0057F267 push 0x05
        c.ecx = c.esi;  // 0057F269 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0057F270);  // 0057F26B call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0057F270 mov eax, [esi]
    c.edx = R32(c.eax + 0x10u);  // 0057F272 mov edx, [eax+0x10]
    c.eax = c.eax + 0x10u;  // 0057F275 add eax, 0x10
    c.esi = Pop(c);  // 0057F278 pop esi
    W32(c.esp + 0x4u, c.edx);  // 0057F279 mov [esp+0x04], edx
    return Jump(c, R32(0x922568u));  // 0057F27D jmp [0x00922568]
}

// BroLvl_liberator_BombbayWind (0057F3D0): the sounds bombbay_wind_in / bombbay_wind_out on the argument entities; the texts bombbay_wind_in, bombbay_wind_out; calls ScriptString_FromText, Scr_GetArgStrings, ScriptString_Release, DynArray_Resize, Scr_Free; the script interface's 0x922928, 0x92216C; a loop; an SEH frame
void BroLvl_liberator_BombbayWind(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0057F3D0 push 0xFFFFFFFF
    Push(c, 0x34CA88u);  // 0057F3D2 push 0x34CA88
    c.eax = R32(c.fs_base);  // 0057F3D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0057F3DD push eax
    W32(c.fs_base, c.esp);  // 0057F3DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 0057F3E5 sub esp, 0x1C
    Push(c, c.ebx);  // 0057F3E8 push ebx
    Push(c, c.ebp);  // 0057F3E9 push ebp
    c.ebp = 0u;  // 0057F3EA xor ebp, ebp
    Push(c, c.esi);  // 0057F3EC push esi
    Push(c, c.edi);  // 0057F3ED push edi
    W32(c.esp + 0x20u, c.ebp);  // 0057F3EE mov [esp+0x20], ebp
    W32(c.esp + 0x24u, c.ebp);  // 0057F3F2 mov [esp+0x24], ebp
    W32(c.esp + 0x28u, c.ebp);  // 0057F3F6 mov [esp+0x28], ebp
    Push(c, 0x805F7Cu);  // 0057F3FA push 0x805F7C
    c.ecx = c.esp + 0x14u;  // 0057F3FF lea ecx, [esp+0x14]
    W32(c.esp + 0x38u, c.ebp);  // 0057F403 mov [esp+0x38], ebp
    CallAt(c, 0x0011EB50, 0x0057F40C);  // 0057F407 call 0x0011EB50
    Push(c, c.ebp);  // 0057F40C push ebp
    c.ecx = c.esp + 0x24u;  // 0057F40D lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0057F411 push ecx
    c.eax = 0xD786B4Cu;  // 0057F412 mov eax, 0xD786B4C
    Push(c, c.eax);  // 0057F417 push eax
    c.edx = c.esp + 0x1Cu;  // 0057F418 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0057F41C push edx
    W8(c.esp + 0x44u, uint8_t(0x1u));  // 0057F41D mov byte ptr [esp+0x44], 0x01
    CallAt(c, 0x0011F5D0, 0x0057F427);  // 0057F422 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0057F427 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 0057F42A lea ecx, [esp+0x10]
    W8(c.esp + 0x34u, uint8_t(0x0u));  // 0057F42E mov byte ptr [esp+0x34], 0x00
    CallAt(c, 0x0011D640, 0x0057F438);  // 0057F433 call 0x0011D640
    c.ecx = R32(c.esp + 0x28u);  // 0057F438 mov ecx, [esp+0x28]
    c.eax = 0u;  // 0057F43C xor eax, eax
    c.esi = 0u;  // 0057F43E xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 0057F442 setnle al
    if (c.eax == c.ebp) goto loc_0057F4B5;  // 0057F447 jz 0x0057F4B5
    c.ebx = 0x574080u;  // 0057F449 mov ebx, 0x574080
    c.edi = c.edi;  // 0057F44E mov edi, edi
loc_0057F450:
    if (c.esi < c.ecx) {  // 0057F452 jnb 0x0057F45D
        c.eax = R32(c.esp + 0x20u);  // 0057F454 mov eax, [esp+0x20]
        c.eax = c.eax + c.esi * 4;  // 0057F458 lea eax, [eax+esi*4]
        goto loc_0057F475;  // 0057F45B jmp 0x0057F475
    }
    c.eax = c.esi + 0x1u;  // 0057F45D lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 0057F460 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 0057F463 push ecx
    Push(c, c.eax);  // 0057F464 push eax
    c.ecx = c.esp + 0x28u;  // 0057F465 lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x0057F46E);  // 0057F469 call 0x00015A90
    c.edx = R32(c.esp + 0x20u);  // 0057F46E mov edx, [esp+0x20]
    c.eax = c.edx + c.esi * 4;  // 0057F472 lea eax, [edx+esi*4]
loc_0057F475:
    c.edi = R32(c.eax);  // 0057F475 mov edi, [eax]
    Push(c, 0xCu);  // 0057F477 push 0x0C
    CallAt(c, R32(0x922928u), 0x0057F47F);  // 0057F479 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0057F47F add esp, 0x04
    if (c.eax != c.ebp) {  // 0057F484 jz 0x0057F494
        W32(c.eax, 0x7F5BA0u);  // 0057F486 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.ebx);  // 0057F48C mov [eax+0x04], ebx
        W32(c.eax + 0x8u, c.edi);  // 0057F48F mov [eax+0x08], edi
        goto loc_0057F496;  // 0057F492 jmp 0x0057F496
    }
    c.eax = 0u;  // 0057F494 xor eax, eax
loc_0057F496:
    Push(c, c.ebp);  // 0057F496 push ebp
    Push(c, c.eax);  // 0057F497 push eax
    Push(c, c.edi);  // 0057F498 push edi
    Push(c, c.ebp);  // 0057F499 push ebp
    Push(c, c.ebp);  // 0057F49A push ebp
    Push(c, c.ebp);  // 0057F49B push ebp
    CallAt(c, R32(0x92216Cu), 0x0057F4A2);  // 0057F49C call [0x0092216C]
    c.ecx = R32(c.esp + 0x40u);  // 0057F4A2 mov ecx, [esp+0x40]
    c.esp = c.esp + 0x18u;  // 0057F4A6 add esp, 0x18
    c.esi = c.esi + 1u;  // 0057F4A9 inc esi
    c.eax = 0u;  // 0057F4AA xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 0057F4AE setl al
    if (c.eax != c.ebp) goto loc_0057F450;  // 0057F4B3 jnz 0x0057F450
loc_0057F4B5:
    W32(c.esp + 0x14u, c.ebp);  // 0057F4B5 mov [esp+0x14], ebp
    W32(c.esp + 0x18u, c.ebp);  // 0057F4B9 mov [esp+0x18], ebp
    W32(c.esp + 0x1Cu, c.ebp);  // 0057F4BD mov [esp+0x1C], ebp
    SetLow8(c.ebx, 0x2u);  // 0057F4C1 mov bl, 0x02
    Push(c, 0x805F68u);  // 0057F4C3 push 0x805F68
    c.ecx = c.esp + 0x14u;  // 0057F4C8 lea ecx, [esp+0x14]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 0057F4CC mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011EB50, 0x0057F4D5);  // 0057F4D0 call 0x0011EB50
    Push(c, c.ebp);  // 0057F4D5 push ebp
    c.ecx = c.esp + 0x18u;  // 0057F4D6 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0057F4DA push ecx
    c.eax = 0xD786B4Cu;  // 0057F4DB mov eax, 0xD786B4C
    Push(c, c.eax);  // 0057F4E0 push eax
    c.edx = c.esp + 0x1Cu;  // 0057F4E1 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0057F4E5 push edx
    W8(c.esp + 0x44u, uint8_t(0x3u));  // 0057F4E6 mov byte ptr [esp+0x44], 0x03
    CallAt(c, 0x0011F5D0, 0x0057F4F0);  // 0057F4EB call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0057F4F0 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 0057F4F3 lea ecx, [esp+0x10]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 0057F4F7 mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011D640, 0x0057F500);  // 0057F4FB call 0x0011D640
    c.ecx = R32(c.esp + 0x1Cu);  // 0057F500 mov ecx, [esp+0x1C]
    c.eax = 0u;  // 0057F504 xor eax, eax
    c.esi = 0u;  // 0057F506 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 0057F50A setnle al
    if (c.eax == c.ebp) goto loc_0057F57B;  // 0057F50F jz 0x0057F57B
    c.ebx = 0x5740F0u;  // 0057F511 mov ebx, 0x5740F0
loc_0057F516:
    if (c.esi < c.ecx) {  // 0057F518 jnb 0x0057F523
        c.eax = R32(c.esp + 0x14u);  // 0057F51A mov eax, [esp+0x14]
        c.eax = c.eax + c.esi * 4;  // 0057F51E lea eax, [eax+esi*4]
        goto loc_0057F53B;  // 0057F521 jmp 0x0057F53B
    }
    c.eax = c.esi + 0x1u;  // 0057F523 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 0057F526 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 0057F529 push ecx
    Push(c, c.eax);  // 0057F52A push eax
    c.ecx = c.esp + 0x1Cu;  // 0057F52B lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x0057F534);  // 0057F52F call 0x00015A90
    c.edx = R32(c.esp + 0x14u);  // 0057F534 mov edx, [esp+0x14]
    c.eax = c.edx + c.esi * 4;  // 0057F538 lea eax, [edx+esi*4]
loc_0057F53B:
    c.edi = R32(c.eax);  // 0057F53B mov edi, [eax]
    Push(c, 0xCu);  // 0057F53D push 0x0C
    CallAt(c, R32(0x922928u), 0x0057F545);  // 0057F53F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0057F545 add esp, 0x04
    if (c.eax != c.ebp) {  // 0057F54A jz 0x0057F55A
        W32(c.eax, 0x7F5BA0u);  // 0057F54C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.ebx);  // 0057F552 mov [eax+0x04], ebx
        W32(c.eax + 0x8u, c.edi);  // 0057F555 mov [eax+0x08], edi
        goto loc_0057F55C;  // 0057F558 jmp 0x0057F55C
    }
    c.eax = 0u;  // 0057F55A xor eax, eax
loc_0057F55C:
    Push(c, c.ebp);  // 0057F55C push ebp
    Push(c, c.eax);  // 0057F55D push eax
    Push(c, c.edi);  // 0057F55E push edi
    Push(c, c.ebp);  // 0057F55F push ebp
    Push(c, c.ebp);  // 0057F560 push ebp
    Push(c, c.ebp);  // 0057F561 push ebp
    CallAt(c, R32(0x92216Cu), 0x0057F568);  // 0057F562 call [0x0092216C]
    c.ecx = R32(c.esp + 0x34u);  // 0057F568 mov ecx, [esp+0x34]
    c.esp = c.esp + 0x18u;  // 0057F56C add esp, 0x18
    c.esi = c.esi + 1u;  // 0057F56F inc esi
    c.eax = 0u;  // 0057F570 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 0057F574 setl al
    if (c.eax != c.ebp) goto loc_0057F516;  // 0057F579 jnz 0x0057F516
loc_0057F57B:
    c.eax = R32(c.esp + 0x14u);  // 0057F57B mov eax, [esp+0x14]
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x34u, uint8_t(0x0u));  // 0057F581 mov byte ptr [esp+0x34], 0x00
    if (ua != ub) {  // 0057F586 jz 0x0057F591
        Push(c, c.eax);  // 0057F588 push eax
        CallAt(c, 0x002F5E10, 0x0057F58E);  // 0057F589 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0057F58E add esp, 0x04
    }
    c.eax = R32(c.esp + 0x20u);  // 0057F591 mov eax, [esp+0x20]
    c.edi = Pop(c);  // 0057F595 pop edi
    c.esi = Pop(c);  // 0057F596 pop esi
    ua = c.eax; ub = c.ebp;
    c.ebp = Pop(c);  // 0057F599 pop ebp
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 0057F59A mov dword ptr [esp+0x28], 0xFFFFFFFF
    c.ebx = Pop(c);  // 0057F5A2 pop ebx
    if (ua != ub) {  // 0057F5A3 jz 0x0057F5AE
        Push(c, c.eax);  // 0057F5A5 push eax
        CallAt(c, 0x002F5E10, 0x0057F5AB);  // 0057F5A6 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0057F5AB add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x1Cu);  // 0057F5AE mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 0057F5B2 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 0057F5B9 add esp, 0x28
    return Ret(c);  // 0057F5BC ret
}

// BroLvl_liberator_UseSettings (005817C0): the use settings 0x92237C, 0x922378, 0x922380, 0x922368, 0x92236C and BroLvl_liberator_CheckNoLock; calls DynArray_Resize4_PROLOGUE, BroLvl_liberator_CheckNoLock; the script interface's 0x92237C, 0x922378, 0x922380, 0x922368, 0x92236C
void BroLvl_liberator_UseSettings(X86Context& c) {
    Push(c, c.esi);  // 005817C0 push esi
    c.esi = R32(0x921E54u);  // 005817C1 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xBD4u);  // 005817C7 mov eax, [esi+0xBD4]
    c.esi = c.esi + 0xBCCu;  // 005817CD add esi, 0xBCC
    if (int32_t(c.eax) == 0) {  // 005817D5 jnbe 0x005817E2
        Push(c, 0x4u);  // 005817D7 push 0x04
        Push(c, 0x1u);  // 005817D9 push 0x01
        c.ecx = c.esi;  // 005817DB mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x005817E2);  // 005817DD call 0x0045CAD0
    }
    c.esi = R32(c.esi);  // 005817E2 mov esi, [esi]
    c.eax = R32(c.esi);  // 005817E4 mov eax, [esi]
    Push(c, 0x0u);  // 005817E6 push 0x00
    Push(c, c.eax);  // 005817E8 push eax
    CallAt(c, R32(0x92237Cu), 0x005817EF);  // 005817E9 call [0x0092237C]
    c.esi = R32(0x921E54u);  // 005817EF mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xBD4u);  // 005817F5 mov eax, [esi+0xBD4]
    c.esi = c.esi + 0xBCCu;  // 005817FB add esi, 0xBCC
    c.esp = c.esp + 0x8u;  // 00581801 add esp, 0x08
    if (c.eax <= 0x1u) {  // 00581807 jnbe 0x00581814
        Push(c, 0x5u);  // 00581809 push 0x05
        Push(c, 0x2u);  // 0058180B push 0x02
        c.ecx = c.esi;  // 0058180D mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x00581814);  // 0058180F call 0x0045CAD0
    }
    c.eax = R32(c.esi);  // 00581814 mov eax, [esi]
    c.ecx = R32(c.eax + 0x4u);  // 00581816 mov ecx, [eax+0x04]
    c.eax = c.eax + 0x4u;  // 00581819 add eax, 0x04
    Push(c, 0x0u);  // 0058181C push 0x00
    Push(c, c.ecx);  // 0058181E push ecx
    CallAt(c, R32(0x92237Cu), 0x00581825);  // 0058181F call [0x0092237C]
    c.esi = R32(0x921E54u);  // 00581825 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xBD4u);  // 0058182B mov eax, [esi+0xBD4]
    c.esi = c.esi + 0xBCCu;  // 00581831 add esi, 0xBCC
    c.esp = c.esp + 0x8u;  // 00581837 add esp, 0x08
    if (c.eax <= 0x2u) {  // 0058183D jnbe 0x0058184A
        Push(c, 0x6u);  // 0058183F push 0x06
        Push(c, 0x3u);  // 00581841 push 0x03
        c.ecx = c.esi;  // 00581843 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x0058184A);  // 00581845 call 0x0045CAD0
    }
    c.eax = R32(c.esi);  // 0058184A mov eax, [esi]
    c.edx = R32(c.eax + 0x8u);  // 0058184C mov edx, [eax+0x08]
    c.eax = c.eax + 0x8u;  // 0058184F add eax, 0x08
    Push(c, 0x0u);  // 00581852 push 0x00
    Push(c, c.edx);  // 00581854 push edx
    CallAt(c, R32(0x92237Cu), 0x0058185B);  // 00581855 call [0x0092237C]
    c.esi = R32(0x921E54u);  // 0058185B mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xBD4u);  // 00581861 mov eax, [esi+0xBD4]
    c.esi = c.esi + 0xBCCu;  // 00581867 add esi, 0xBCC
    c.esp = c.esp + 0x8u;  // 0058186D add esp, 0x08
    if (c.eax <= 0x3u) {  // 00581873 jnbe 0x00581880
        Push(c, 0x7u);  // 00581875 push 0x07
        Push(c, 0x4u);  // 00581877 push 0x04
        c.ecx = c.esi;  // 00581879 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x00581880);  // 0058187B call 0x0045CAD0
    }
    c.eax = R32(c.esi);  // 00581880 mov eax, [esi]
    c.eax = c.eax + 0xCu;  // 00581882 add eax, 0x0C
    c.eax = R32(c.eax);  // 00581885 mov eax, [eax]
    Push(c, 0x0u);  // 00581887 push 0x00
    Push(c, c.eax);  // 00581889 push eax
    CallAt(c, R32(0x92237Cu), 0x00581890);  // 0058188A call [0x0092237C]
    c.esi = R32(0x921E54u);  // 00581890 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xBD4u);  // 00581896 mov eax, [esi+0xBD4]
    c.esi = c.esi + 0xBCCu;  // 0058189C add esi, 0xBCC
    c.esp = c.esp + 0x8u;  // 005818A2 add esp, 0x08
    if (c.eax <= 0x4u) {  // 005818A8 jnbe 0x005818B5
        Push(c, 0x8u);  // 005818AA push 0x08
        Push(c, 0x5u);  // 005818AC push 0x05
        c.ecx = c.esi;  // 005818AE mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x005818B5);  // 005818B0 call 0x0045CAD0
    }
    c.eax = R32(c.esi);  // 005818B5 mov eax, [esi]
    c.ecx = R32(c.eax + 0x10u);  // 005818B7 mov ecx, [eax+0x10]
    c.eax = c.eax + 0x10u;  // 005818BA add eax, 0x10
    Push(c, 0x0u);  // 005818BD push 0x00
    Push(c, c.ecx);  // 005818BF push ecx
    CallAt(c, R32(0x92237Cu), 0x005818C6);  // 005818C0 call [0x0092237C]
    c.esi = R32(0x921E54u);  // 005818C6 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xBD4u);  // 005818CC mov eax, [esi+0xBD4]
    c.esi = c.esi + 0xBCCu;  // 005818D2 add esi, 0xBCC
    c.esp = c.esp + 0x8u;  // 005818D8 add esp, 0x08
    if (c.eax <= 0x5u) {  // 005818DE jnbe 0x005818EB
        Push(c, 0x9u);  // 005818E0 push 0x09
        Push(c, 0x6u);  // 005818E2 push 0x06
        c.ecx = c.esi;  // 005818E4 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x005818EB);  // 005818E6 call 0x0045CAD0
    }
    c.eax = R32(c.esi);  // 005818EB mov eax, [esi]
    c.edx = R32(c.eax + 0x14u);  // 005818ED mov edx, [eax+0x14]
    c.eax = c.eax + 0x14u;  // 005818F0 add eax, 0x14
    Push(c, 0x0u);  // 005818F3 push 0x00
    Push(c, c.edx);  // 005818F5 push edx
    CallAt(c, R32(0x92237Cu), 0x005818FC);  // 005818F6 call [0x0092237C]
    c.esi = R32(0x921E54u);  // 005818FC mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xBD4u);  // 00581902 mov eax, [esi+0xBD4]
    c.esi = c.esi + 0xBCCu;  // 00581908 add esi, 0xBCC
    c.esp = c.esp + 0x8u;  // 0058190E add esp, 0x08
    if (c.eax <= 0x6u) {  // 00581914 jnbe 0x00581921
        Push(c, 0xAu);  // 00581916 push 0x0A
        Push(c, 0x7u);  // 00581918 push 0x07
        c.ecx = c.esi;  // 0058191A mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x00581921);  // 0058191C call 0x0045CAD0
    }
    c.eax = R32(c.esi);  // 00581921 mov eax, [esi]
    c.eax = c.eax + 0x18u;  // 00581923 add eax, 0x18
    c.eax = R32(c.eax);  // 00581926 mov eax, [eax]
    Push(c, 0x0u);  // 00581928 push 0x00
    Push(c, c.eax);  // 0058192A push eax
    CallAt(c, R32(0x92237Cu), 0x00581931);  // 0058192B call [0x0092237C]
    c.esi = R32(0x921E54u);  // 00581931 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xBD4u);  // 00581937 mov eax, [esi+0xBD4]
    c.esi = c.esi + 0xBCCu;  // 0058193D add esi, 0xBCC
    c.esp = c.esp + 0x8u;  // 00581943 add esp, 0x08
    if (c.eax <= 0x7u) {  // 00581949 jnbe 0x00581956
        Push(c, 0xBu);  // 0058194B push 0x0B
        Push(c, 0x8u);  // 0058194D push 0x08
        c.ecx = c.esi;  // 0058194F mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x00581956);  // 00581951 call 0x0045CAD0
    }
    c.eax = R32(c.esi);  // 00581956 mov eax, [esi]
    c.ecx = R32(c.eax + 0x1Cu);  // 00581958 mov ecx, [eax+0x1C]
    c.eax = c.eax + 0x1Cu;  // 0058195B add eax, 0x1C
    Push(c, 0x0u);  // 0058195E push 0x00
    Push(c, c.ecx);  // 00581960 push ecx
    CallAt(c, R32(0x92237Cu), 0x00581967);  // 00581961 call [0x0092237C]
    c.esi = R32(0x921E54u);  // 00581967 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xBD4u);  // 0058196D mov eax, [esi+0xBD4]
    c.esi = c.esi + 0xBCCu;  // 00581973 add esi, 0xBCC
    c.esp = c.esp + 0x8u;  // 00581979 add esp, 0x08
    if (c.eax <= 0x8u) {  // 0058197F jnbe 0x0058198C
        Push(c, 0xCu);  // 00581981 push 0x0C
        Push(c, 0x9u);  // 00581983 push 0x09
        c.ecx = c.esi;  // 00581985 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x0058198C);  // 00581987 call 0x0045CAD0
    }
    c.eax = R32(c.esi);  // 0058198C mov eax, [esi]
    c.edx = R32(c.eax + 0x20u);  // 0058198E mov edx, [eax+0x20]
    c.eax = c.eax + 0x20u;  // 00581991 add eax, 0x20
    Push(c, 0x0u);  // 00581994 push 0x00
    Push(c, c.edx);  // 00581996 push edx
    CallAt(c, R32(0x92237Cu), 0x0058199D);  // 00581997 call [0x0092237C]
    c.esi = R32(0x921E54u);  // 0058199D mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xBD4u);  // 005819A3 mov eax, [esi+0xBD4]
    c.esi = c.esi + 0xBCCu;  // 005819A9 add esi, 0xBCC
    c.esp = c.esp + 0x8u;  // 005819AF add esp, 0x08
    if (c.eax <= 0x9u) {  // 005819B5 jnbe 0x005819C2
        Push(c, 0xDu);  // 005819B7 push 0x0D
        Push(c, 0xAu);  // 005819B9 push 0x0A
        c.ecx = c.esi;  // 005819BB mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x005819C2);  // 005819BD call 0x0045CAD0
    }
    c.eax = R32(c.esi);  // 005819C2 mov eax, [esi]
    c.eax = c.eax + 0x24u;  // 005819C4 add eax, 0x24
    c.eax = R32(c.eax);  // 005819C7 mov eax, [eax]
    Push(c, 0x0u);  // 005819C9 push 0x00
    Push(c, c.eax);  // 005819CB push eax
    CallAt(c, R32(0x92237Cu), 0x005819D2);  // 005819CC call [0x0092237C]
    CallAt(c, R32(0x922378u), 0x005819D8);  // 005819D2 call [0x00922378]
    Push(c, 0x0u);  // 005819D8 push 0x00
    CallAt(c, R32(0x922380u), 0x005819E0);  // 005819DA call [0x00922380]
    Push(c, 0x0u);  // 005819E0 push 0x00
    CallAt(c, R32(0x922368u), 0x005819E8);  // 005819E2 call [0x00922368]
    Push(c, 0x0u);  // 005819E8 push 0x00
    CallAt(c, R32(0x92236Cu), 0x005819F0);  // 005819EA call [0x0092236C]
    c.esp = c.esp + 0x10u;  // 005819F0 add esp, 0x10
    c.eax = c.esp;  // 005819F3 mov eax, esp
    W8(c.eax, uint8_t(0x1u));  // 005819F5 mov byte ptr [eax], 0x01
    Push(c, c.ecx);  // 005819F8 push ecx
    c.ecx = R32(0x921E68u);  // 005819F9 mov ecx, [0x00921E68]
    c.eax = c.esp;  // 005819FF mov eax, esp
    W32(c.eax, c.ecx);  // 00581A01 mov [eax], ecx
    CallAt(c, 0x0056C7F0, 0x00581A08);  // 00581A03 call 0x0056C7F0
    c.edx = R32(0x921E54u);  // 00581A08 mov edx, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 00581A0E add esp, 0x08
    W32(c.edx + 0xA44u, 0x0u);  // 00581A11 mov dword ptr [edx+0xA44], 0x00
    c.esi = Pop(c);  // 00581A1B pop esi
    return Ret(c);  // 00581A1C ret
}

// BroLvl_liberator_PlayWindDamageSounds (00581D50): the texts DMG_Wind_Aft, DMG_Wind_Center, DMG_Wind_Fwd, script_origin; calls ScriptString_FromRep, DynArray_Resize4_PROLOGUE, ScriptString_SetText, ScriptString_FromText, ScriptString_Release, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set; the script interface's 0x9222F0, 0x9221DC, 0x922928, 0x92216C; an SEH frame
void BroLvl_liberator_PlayWindDamageSounds(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00581D50 push 0xFFFFFFFF
    Push(c, 0x34CADEu);  // 00581D52 push 0x34CADE
    c.eax = R32(c.fs_base);  // 00581D57 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00581D5D push eax
    W32(c.fs_base, c.esp);  // 00581D5E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 00581D65 sub esp, 0x1C
    LoadSS(c, 0, R32(0x922EB8u));  // 00581D68 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.ebp);  // 00581D70 push ebp
    Push(c, c.esi);  // 00581D71 push esi
    Push(c, c.edi);  // 00581D72 push edi
    Push(c, 0x0u);  // 00581D73 push 0x00
    c.ecx = c.esp + 0x10u;  // 00581D75 lea ecx, [esp+0x10]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00581D79 movss [esp+0x14], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00581D7F movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00581D85 movss [esp+0x1C], xmm0
    CallAt(c, 0x0011D5D0, 0x00581D90);  // 00581D8B call 0x0011D5D0
    c.eax = R32(c.esp + 0x3Cu);  // 00581D90 mov eax, [esp+0x3C]
    ua = c.eax; ub = 0x0u;
    c.eax = c.eax - 0x0u;  // 00581D94 sub eax, 0x00
    W32(c.esp + 0x30u, 0x0u);  // 00581D97 mov dword ptr [esp+0x30], 0x00
    if (ua != ub) {  // 00581D9F jz 0x00581EF7
        c.eax = c.eax - 1u;  // 00581DA5 dec eax
        if (c.eax != 0) {  // 00581DA6 jz 0x00581E55
            c.eax = c.eax - 1u;  // 00581DAC dec eax
            if (c.eax != 0) goto loc_00581F88;  // 00581DAD jnz 0x00581F88
            c.esi = R32(0x921E54u);  // 00581DB3 mov esi, [0x00921E54]
            c.eax = R32(c.esi + 0x86Cu);  // 00581DB9 mov eax, [esi+0x86C]
            c.esi = c.esi + 0x864u;  // 00581DBF add esi, 0x864
            if (c.eax <= 0x2u) {  // 00581DC8 jnbe 0x00581DD5
                Push(c, 0x6u);  // 00581DCA push 0x06
                Push(c, 0x3u);  // 00581DCC push 0x03
                c.ecx = c.esi;  // 00581DCE mov ecx, esi
                CallAt(c, 0x0045CAD0, 0x00581DD5);  // 00581DD0 call 0x0045CAD0
            }
            c.eax = R32(c.esi);  // 00581DD5 mov eax, [esi]
            c.ecx = R32(c.eax + 0x8u);  // 00581DD7 mov ecx, [eax+0x08]
            c.eax = c.eax + 0x8u;  // 00581DDA add eax, 0x08
            if (c.ecx != 0) goto loc_00581F88;  // 00581DDF jnz 0x00581F88
            Push(c, 0x806014u);  // 00581DE5 push 0x806014
            c.ecx = c.esp + 0x10u;  // 00581DEA lea ecx, [esp+0x10]
            CallAt(c, 0x0011DD20, 0x00581DF3);  // 00581DEE call 0x0011DD20
            LoadSS(c, 0, R32(0x806010u));  // 00581DF3 movss xmm0, dword ptr [0x00806010]
            c.esi = R32(0x921E54u);  // 00581DFB mov esi, [0x00921E54]
            W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00581E01 movss [esp+0x1C], xmm0
            c.xmm[0] = X86Xmm{};  // 00581E07 xorps xmm0, xmm0
            c.eax = R32(c.esp + 0x1Cu);  // 00581E0A mov eax, [esp+0x1C]
            W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00581E0E movss [esp+0x20], xmm0
            c.ecx = R32(c.esp + 0x20u);  // 00581E14 mov ecx, [esp+0x20]
            W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00581E18 movss [esp+0x24], xmm0
            c.edx = R32(c.esp + 0x24u);  // 00581E1E mov edx, [esp+0x24]
            c.esi = c.esi + 0x864u;  // 00581E22 add esi, 0x864
            W32(c.esp + 0x10u, c.eax);  // 00581E28 mov [esp+0x10], eax
            W32(c.esp + 0x14u, c.ecx);  // 00581E2C mov [esp+0x14], ecx
            W32(c.esp + 0x18u, c.edx);  // 00581E30 mov [esp+0x18], edx
            if (R32(c.esi + 0x8u) <= 0x2u) {  // 00581E38 jnbe 0x00581E45
                Push(c, 0x6u);  // 00581E3A push 0x06
                Push(c, 0x3u);  // 00581E3C push 0x03
                c.ecx = c.esi;  // 00581E3E mov ecx, esi
                CallAt(c, 0x0045CAD0, 0x00581E45);  // 00581E40 call 0x0045CAD0
            }
            c.eax = R32(c.esi);  // 00581E45 mov eax, [esi]
            c.eax = c.eax + 0x8u;  // 00581E47 add eax, 0x08
            W32(c.eax, 0x1u);  // 00581E4A mov dword ptr [eax], 0x01
            goto loc_00581F88;  // 00581E50 jmp 0x00581F88
        }
        c.esi = R32(0x921E54u);  // 00581E55 mov esi, [0x00921E54]
        c.eax = R32(c.esi + 0x86Cu);  // 00581E5B mov eax, [esi+0x86C]
        c.esi = c.esi + 0x864u;  // 00581E61 add esi, 0x864
        if (c.eax <= 0x1u) {  // 00581E6A jnbe 0x00581E77
            Push(c, 0x5u);  // 00581E6C push 0x05
            Push(c, 0x2u);  // 00581E6E push 0x02
            c.ecx = c.esi;  // 00581E70 mov ecx, esi
            CallAt(c, 0x0045CAD0, 0x00581E77);  // 00581E72 call 0x0045CAD0
        }
        c.eax = R32(c.esi);  // 00581E77 mov eax, [esi]
        c.ecx = R32(c.eax + 0x4u);  // 00581E79 mov ecx, [eax+0x04]
        c.eax = c.eax + 0x4u;  // 00581E7C add eax, 0x04
        if (c.ecx != 0) goto loc_00581F88;  // 00581E81 jnz 0x00581F88
        Push(c, 0x806000u);  // 00581E87 push 0x806000
        c.ecx = c.esp + 0x10u;  // 00581E8C lea ecx, [esp+0x10]
        CallAt(c, 0x0011DD20, 0x00581E95);  // 00581E90 call 0x0011DD20
        LoadSS(c, 0, R32(0x805FFCu));  // 00581E95 movss xmm0, dword ptr [0x00805FFC]
        c.esi = R32(0x921E54u);  // 00581E9D mov esi, [0x00921E54]
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00581EA3 movss [esp+0x1C], xmm0
        c.xmm[0] = X86Xmm{};  // 00581EA9 xorps xmm0, xmm0
        c.eax = R32(c.esp + 0x1Cu);  // 00581EAC mov eax, [esp+0x1C]
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00581EB0 movss [esp+0x20], xmm0
        c.ecx = R32(c.esp + 0x20u);  // 00581EB6 mov ecx, [esp+0x20]
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00581EBA movss [esp+0x24], xmm0
        c.edx = R32(c.esp + 0x24u);  // 00581EC0 mov edx, [esp+0x24]
        c.esi = c.esi + 0x864u;  // 00581EC4 add esi, 0x864
        W32(c.esp + 0x10u, c.eax);  // 00581ECA mov [esp+0x10], eax
        W32(c.esp + 0x14u, c.ecx);  // 00581ECE mov [esp+0x14], ecx
        W32(c.esp + 0x18u, c.edx);  // 00581ED2 mov [esp+0x18], edx
        if (R32(c.esi + 0x8u) <= 0x1u) {  // 00581EDA jnbe 0x00581EE7
            Push(c, 0x5u);  // 00581EDC push 0x05
            Push(c, 0x2u);  // 00581EDE push 0x02
            c.ecx = c.esi;  // 00581EE0 mov ecx, esi
            CallAt(c, 0x0045CAD0, 0x00581EE7);  // 00581EE2 call 0x0045CAD0
        }
        c.eax = R32(c.esi);  // 00581EE7 mov eax, [esi]
        c.eax = c.eax + 0x4u;  // 00581EE9 add eax, 0x04
        W32(c.eax, 0x1u);  // 00581EEC mov dword ptr [eax], 0x01
        goto loc_00581F88;  // 00581EF2 jmp 0x00581F88
    }
    c.esi = R32(0x921E54u);  // 00581EF7 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x86Cu);  // 00581EFD mov eax, [esi+0x86C]
    c.esi = c.esi + 0x864u;  // 00581F03 add esi, 0x864
    if (int32_t(c.eax) == 0) {  // 00581F0B jnbe 0x00581F18
        Push(c, 0x4u);  // 00581F0D push 0x04
        Push(c, 0x1u);  // 00581F0F push 0x01
        c.ecx = c.esi;  // 00581F11 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x00581F18);  // 00581F13 call 0x0045CAD0
    }
    c.esi = R32(c.esi);  // 00581F18 mov esi, [esi]
    if (R32(c.esi) != 0x0u) goto loc_00581F88;  // 00581F1D jnz 0x00581F88
    Push(c, 0x805FECu);  // 00581F1F push 0x805FEC
    c.ecx = c.esp + 0x10u;  // 00581F24 lea ecx, [esp+0x10]
    CallAt(c, 0x0011DD20, 0x00581F2D);  // 00581F28 call 0x0011DD20
    LoadSS(c, 0, R32(0x805FE8u));  // 00581F2D movss xmm0, dword ptr [0x00805FE8]
    c.esi = R32(0x921E54u);  // 00581F35 mov esi, [0x00921E54]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00581F3B movss [esp+0x1C], xmm0
    c.xmm[0] = X86Xmm{};  // 00581F41 xorps xmm0, xmm0
    c.eax = R32(c.esp + 0x1Cu);  // 00581F44 mov eax, [esp+0x1C]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00581F48 movss [esp+0x20], xmm0
    c.ecx = R32(c.esp + 0x20u);  // 00581F4E mov ecx, [esp+0x20]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00581F52 movss [esp+0x24], xmm0
    c.edx = R32(c.esp + 0x24u);  // 00581F58 mov edx, [esp+0x24]
    c.esi = c.esi + 0x864u;  // 00581F5C add esi, 0x864
    W32(c.esp + 0x10u, c.eax);  // 00581F62 mov [esp+0x10], eax
    W32(c.esp + 0x14u, c.ecx);  // 00581F66 mov [esp+0x14], ecx
    W32(c.esp + 0x18u, c.edx);  // 00581F6A mov [esp+0x18], edx
    c.eax = R32(c.esi + 0x8u);  // 00581F6E mov eax, [esi+0x08]
    if (int32_t(c.eax) == 0) {  // 00581F73 jnbe 0x00581F80
        Push(c, 0x4u);  // 00581F75 push 0x04
        Push(c, 0x1u);  // 00581F77 push 0x01
        c.ecx = c.esi;  // 00581F79 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x00581F80);  // 00581F7B call 0x0045CAD0
    }
    c.esi = R32(c.esi);  // 00581F80 mov esi, [esi]
    W32(c.esi, 0x1u);  // 00581F82 mov dword ptr [esi], 0x01
loc_00581F88:
    LoadSS(c, 1, R32(c.esp + 0x10u));  // 00581F88 movss xmm1, dword ptr [esp+0x10]
    LoadSS(c, 0, R32(0x922EB8u));  // 00581F8E movss xmm0, dword ptr [0x00922EB8]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00581F99 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00581FC1;  // 00581F9D jp 0x00581FC1
    LoadSS(c, 1, R32(c.esp + 0x14u));  // 00581F9F movss xmm1, dword ptr [esp+0x14]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00581FA8 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00581FC1;  // 00581FAC jp 0x00581FC1
    LoadSS(c, 1, R32(c.esp + 0x18u));  // 00581FAE movss xmm1, dword ptr [esp+0x18]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00581FB7 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0058208F;  // 00581FBB jnp 0x0058208F
loc_00581FC1:
    Push(c, 0x83AB88u);  // 00581FC1 push 0x83AB88
    c.ecx = c.esp + 0x40u;  // 00581FC6 lea ecx, [esp+0x40]
    CallAt(c, 0x0011EB50, 0x00581FCF);  // 00581FCA call 0x0011EB50
    Push(c, 0x0u);  // 00581FCF push 0x00
    c.eax = c.esp + 0x14u;  // 00581FD1 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00581FD5 push eax
    c.ecx = c.esp + 0x44u;  // 00581FD6 lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 00581FDA push ecx
    W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 00581FDB mov byte ptr [esp+0x3C], 0x01
    CallAt(c, R32(0x9222F0u), 0x00581FE6);  // 00581FE0 call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 00581FE6 add esp, 0x0C
    c.ecx = c.esp + 0x3Cu;  // 00581FE9 lea ecx, [esp+0x3C]
    c.ebp = c.eax;  // 00581FED mov ebp, eax
    W8(c.esp + 0x30u, uint8_t(0x0u));  // 00581FEF mov byte ptr [esp+0x30], 0x00
    CallAt(c, 0x0011D640, 0x00581FF9);  // 00581FF4 call 0x0011D640
    Push(c, c.ebp);  // 00581FF9 push ebp
    CallAt(c, 0x0011DB20, 0x00581FFF);  // 00581FFA call 0x0011DB20
    c.esi = c.eax;  // 00581FFF mov esi, eax
    c.esp = c.esp + 0x4u;  // 00582001 add esp, 0x04
    if (c.esi == 0) {  // 00582006 jnz 0x0058200D
        c.esi = 0x922E94u;  // 00582008 mov esi, 0x922E94
    }
    Push(c, 0x3768B8u);  // 0058200D push 0x3768B8
    c.ecx = c.esi;  // 00582012 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00582019);  // 00582014 call 0x0011DB70
    c.edi = c.eax;  // 00582019 mov edi, eax
    if (c.edi == 0) {  // 0058201D jnz 0x00582033
        c.eax = R32(0x922EC0u);  // 0058201F mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00582024 push eax
        Push(c, 0x3768B8u);  // 00582025 push 0x3768B8
        c.ecx = c.esi;  // 0058202A mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00582031);  // 0058202C call 0x0011EA10
        c.edi = c.eax;  // 00582031 mov edi, eax
    }
    Push(c, 0x0u);  // 00582033 push 0x00
    Push(c, 0x0u);  // 00582035 push 0x00
    Push(c, 0x0u);  // 00582037 push 0x00
    c.edx = c.esp + 0x18u;  // 00582039 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0058203D push edx
    Push(c, c.ebp);  // 0058203E push ebp
    CallAt(c, R32(0x9221DCu), 0x00582045);  // 0058203F call [0x009221DC]
    W32(c.edi, c.eax);  // 00582045 mov [edi], eax
    c.eax = R32(0x921E54u);  // 00582047 mov eax, [0x00921E54]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0xB68u)));  // 0058204C mov cl, byte ptr [eax+0xB68]
    c.esp = c.esp + 0x14u;  // 00582052 add esp, 0x14
    if ((c.ecx & 0xFF) == 0) goto loc_0058208F;  // 00582057 jz 0x0058208F
    Push(c, 0xCu);  // 00582059 push 0x0C
    CallAt(c, R32(0x922928u), 0x00582061);  // 0058205B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00582061 add esp, 0x04
    if (c.eax != 0) {  // 00582066 jz 0x0058207A
        W32(c.eax, 0x7F5BA0u);  // 00582068 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x567500u);  // 0058206E mov dword ptr [eax+0x04], 0x567500
        W32(c.eax + 0x8u, c.ebp);  // 00582075 mov [eax+0x08], ebp
        goto loc_0058207C;  // 00582078 jmp 0x0058207C
    }
    c.eax = 0u;  // 0058207A xor eax, eax
loc_0058207C:
    Push(c, 0x0u);  // 0058207C push 0x00
    Push(c, c.eax);  // 0058207E push eax
    Push(c, c.ebp);  // 0058207F push ebp
    Push(c, 0x0u);  // 00582080 push 0x00
    Push(c, 0x0u);  // 00582082 push 0x00
    Push(c, 0x0u);  // 00582084 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0058208C);  // 00582086 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0058208C add esp, 0x18
loc_0058208F:
    c.ecx = c.esp + 0xCu;  // 0058208F lea ecx, [esp+0x0C]
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 00582093 mov dword ptr [esp+0x30], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005820A0);  // 0058209B call 0x0011D640
    c.ecx = R32(c.esp + 0x28u);  // 005820A0 mov ecx, [esp+0x28]
    c.edi = Pop(c);  // 005820A4 pop edi
    c.esi = Pop(c);  // 005820A5 pop esi
    W32(c.fs_base, c.ecx);  // 005820A6 mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 005820AD pop ebp
    c.esp = c.esp + 0x28u;  // 005820AE add esp, 0x28
    return Ret(c);  // 005820B1 ret
}

// BroLvl_liberator_SpawnSetFields (005820C0): spawned (0x922210), then FUN_00574720 and FUN_00574560; calls FUN_00574720, FUN_00574560; the script interface's 0x922210
void BroLvl_liberator_SpawnSetFields(X86Context& c) {
    c.esp = c.esp - 0x8u;  // 005820C0 sub esp, 0x08
    Push(c, c.esi);  // 005820C3 push esi
    c.esi = R32(c.esp + 0x18u);  // 005820C4 mov esi, [esp+0x18]
    Push(c, c.edi);  // 005820C8 push edi
    Push(c, c.esi);  // 005820C9 push esi
    CallAt(c, R32(0x922210u), 0x005820D0);  // 005820CA call [0x00922210]
    c.esp = c.esp + 0x4u;  // 005820D0 add esp, 0x04
    if (c.eax == 0) {  // 005820D5 jnz 0x005820E8
        c.eax = R32(c.esp + 0x14u);  // 005820D7 mov eax, [esp+0x14]
        c.xmm[0] = X86Xmm{};  // 005820DB xorps xmm0, xmm0
        W32(c.eax, c.xmm[0].u[0]);  // 005820DE movss [eax], xmm0
        c.edi = Pop(c);  // 005820E2 pop edi
        c.esi = Pop(c);  // 005820E3 pop esi
        c.esp = c.esp + 0x8u;  // 005820E4 add esp, 0x08
        return Ret(c);  // 005820E7 ret
    }
    c.edi = R32(c.esp + 0x18u);  // 005820E8 mov edi, [esp+0x18]
    Push(c, c.ecx);  // 005820EC push ecx
    c.eax = c.esp;  // 005820ED mov eax, esp
    W32(c.eax, c.esi);  // 005820EF mov [eax], esi
    Push(c, c.ecx);  // 005820F1 push ecx
    c.eax = c.esp;  // 005820F2 mov eax, esp
    W32(c.eax, c.edi);  // 005820F4 mov [eax], edi
    c.eax = c.esp + 0x10u;  // 005820F6 lea eax, [esp+0x10]
    Push(c, c.eax);  // 005820FA push eax
    CallAt(c, 0x00574720, 0x00582100);  // 005820FB call 0x00574720
    c.ecx = R32(c.eax);  // 00582100 mov ecx, [eax]
    c.xmm[0] = X86Xmm{};  // 00582102 xorps xmm0, xmm0
    c.esp = c.esp + 0xCu;  // 00582105 add esp, 0x0C
    W32(c.esp + 0x8u, c.ecx);  // 00582108 mov [esp+0x08], ecx
    LoadSS(c, 1, R32(c.esp + 0x8u));  // 0058210C movss xmm1, dword ptr [esp+0x08]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00582115 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00582119 jnp 0x0058213C
        Push(c, c.ecx);  // 0058211B push ecx
        c.eax = c.esp;  // 0058211C mov eax, esp
        Push(c, c.ecx);  // 0058211E push ecx
        W32(c.eax, c.esi);  // 0058211F mov [eax], esi
        c.eax = c.esp;  // 00582121 mov eax, esp
        c.edx = c.esp + 0x14u;  // 00582123 lea edx, [esp+0x14]
        Push(c, c.edx);  // 00582127 push edx
        W32(c.eax, c.edi);  // 00582128 mov [eax], edi
        CallAt(c, 0x00574560, 0x0058212F);  // 0058212A call 0x00574560
        LoadSS(c, 0, R32(c.eax));  // 0058212F movss xmm0, dword ptr [eax]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x14u));  // 00582133 mulss xmm0, [esp+0x14]
        c.esp = c.esp + 0xCu;  // 00582139 add esp, 0x0C
    }
    c.eax = R32(c.esp + 0x14u);  // 0058213C mov eax, [esp+0x14]
    c.edi = Pop(c);  // 00582140 pop edi
    W32(c.eax, c.xmm[0].u[0]);  // 00582141 movss [eax], xmm0
    c.esi = Pop(c);  // 00582145 pop esi
    c.esp = c.esp + 0x8u;  // 00582146 add esp, 0x08
    return Ret(c);  // 00582149 ret
}

// BroLvl_liberator_ThreadLoop5824E7 (005824E7): a piece of FUN_00582220 (+0x2C7); 0x922568, 0x92252C and 0x9221A4 on each entity, then a thread import; calls DynArray_Resize, Scr_AddThreadImport; the script interface's 0x922568, 0x92252C, 0x9221A4; a loop
void BroLvl_liberator_ThreadLoop5824E7(X86Context& c) {
    c.esp = c.esp;  // 005824E7 lea esp, [esp]
    c.edi = c.edi;  // 005824EE mov edi, edi
loc_005824F0:
    c.edi = R32(0x921E54u);  // 005824F0 mov edi, [0x00921E54]
    c.eax = R32(c.edi + 0xAE8u);  // 005824F6 mov eax, [edi+0xAE8]
    c.edi = c.edi + 0xAE0u;  // 005824FC add edi, 0xAE0
    if (c.esi < c.eax) {  // 00582504 jnb 0x0058250D
        c.ecx = R32(c.edi);  // 00582506 mov ecx, [edi]
        c.eax = c.ecx + c.esi * 4;  // 00582508 lea eax, [ecx+esi*4]
        goto loc_00582521;  // 0058250B jmp 0x00582521
    }
    c.eax = c.esi + 0x1u;  // 0058250D lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 00582510 lea edx, [eax+0x03]
    Push(c, c.edx);  // 00582513 push edx
    Push(c, c.eax);  // 00582514 push eax
    c.ecx = c.edi;  // 00582515 mov ecx, edi
    CallAt(c, 0x00015A90, 0x0058251C);  // 00582517 call 0x00015A90
    c.eax = R32(c.edi);  // 0058251C mov eax, [edi]
    c.eax = c.eax + c.esi * 4;  // 0058251E lea eax, [eax+esi*4]
loc_00582521:
    c.ecx = R32(c.eax);  // 00582521 mov ecx, [eax]
    Push(c, c.ecx);  // 00582523 push ecx
    CallAt(c, R32(0x922568u), 0x0058252A);  // 00582524 call [0x00922568]
    c.esp = c.esp + 0x4u;  // 0058252A add esp, 0x04
    c.esi = c.esi + 1u;  // 0058252D inc esi
    if (int32_t(c.esi) < int32_t(0xDu)) goto loc_005824F0;  // 00582531 jl 0x005824F0
    c.edx = R32(0x921E68u);  // 00582533 mov edx, [0x00921E68]
    c.eax = R32(0x921E54u);  // 00582539 mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0xD7Cu);  // 0058253E mov ecx, [eax+0xD7C]
    Push(c, c.edx);  // 00582544 push edx
    Push(c, c.ecx);  // 00582545 push ecx
    CallAt(c, R32(0x92252Cu), 0x0058254C);  // 00582546 call [0x0092252C]
    c.eax = R32(0x921E54u);  // 0058254C mov eax, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 00582551 add esp, 0x08
    if (c.eax != 0) {  // 00582556 jz 0x0058255D
        c.eax = c.eax + 0x4u;  // 00582558 add eax, 0x04
        goto loc_0058255F;  // 0058255B jmp 0x0058255F
    }
    c.eax = 0u;  // 0058255D xor eax, eax
loc_0058255F:
    c.edx = R32(c.eax);  // 0058255F mov edx, [eax]
    Push(c, 0xC918CF81u);  // 00582561 push 0xC918CF81
    Push(c, c.edx);  // 00582566 push edx
    CallAt(c, R32(0x9221A4u), 0x0058256D);  // 00582567 call [0x009221A4]
    c.eax = R32(0x921E54u);  // 0058256D mov eax, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 00582572 add esp, 0x08
    if (c.eax != 0) {  // 00582577 jz 0x0058257E
        c.eax = c.eax + 0x4u;  // 00582579 add eax, 0x04
        goto loc_00582580;  // 0058257C jmp 0x00582580
    }
    c.eax = 0u;  // 0058257E xor eax, eax
loc_00582580:
    c.eax = R32(c.eax);  // 00582580 mov eax, [eax]
    Push(c, c.ecx);  // 00582582 push ecx
    c.ecx = c.esp;  // 00582583 mov ecx, esp
    Push(c, 0x575650u);  // 00582585 push 0x575650
    Push(c, 0x0u);  // 0058258A push 0x00
    Push(c, 0x0u);  // 0058258C push 0x00
    Push(c, 0x0u);  // 0058258E push 0x00
    Push(c, 0x0u);  // 00582590 push 0x00
    W32(c.ecx, c.eax);  // 00582592 mov [ecx], eax
    CallAt(c, 0x0011A910, 0x00582599);  // 00582594 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 00582599 add esp, 0x18
    c.edi = Pop(c);  // 0058259C pop edi
    c.esi = Pop(c);  // 0058259D pop esi
    return Ret(c);  // 0058259E ret
}

// BroLvl_liberator_ZerstorerThread (005831C0): when the entity is named zerstorer a thread started on it; the texts zerstorer; calls ScrHandle_GetString2B50, ScriptString_Equals, ScriptString_Release; the script interface's 0x922928, 0x92216C; an SEH frame
void BroLvl_liberator_ZerstorerThread(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 005831C0 push 0xFFFFFFFF
    Push(c, 0x34CB14u);  // 005831C2 push 0x34CB14
    c.eax = R32(c.fs_base);  // 005831C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005831CD push eax
    W32(c.fs_base, c.esp);  // 005831CE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 005831D5 push ecx
    Push(c, c.ebx);  // 005831D6 push ebx
    Push(c, c.esi);  // 005831D7 push esi
    c.eax = c.esp + 0x8u;  // 005831D8 lea eax, [esp+0x08]
    Push(c, c.eax);  // 005831DC push eax
    c.ecx = c.esp + 0x24u;  // 005831DD lea ecx, [esp+0x24]
    CallAt(c, 0x00119EF0, 0x005831E6);  // 005831E1 call 0x00119EF0
    Push(c, 0x805628u);  // 005831E6 push 0x805628
    Push(c, c.eax);  // 005831EB push eax
    W32(c.esp + 0x1Cu, 0x0u);  // 005831EC mov dword ptr [esp+0x1C], 0x00
    CallAt(c, 0x0011D7C0, 0x005831F9);  // 005831F4 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 005831F9 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 005831FC lea ecx, [esp+0x08]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00583200 mov bl, al
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 00583202 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0058320F);  // 0058320A call 0x0011D640
    ua = (c.ebx & 0xFF);
    c.eax = R32(0x921E54u);  // 00583211 mov eax, [0x00921E54]
    if (ua == 0) goto loc_0058324D;  // 00583216 jz 0x0058324D
    if (c.eax != 0) {  // 0058321A jz 0x00583221
        c.eax = c.eax + 0x4u;  // 0058321C add eax, 0x04
        goto loc_00583223;  // 0058321F jmp 0x00583223
    }
    c.eax = 0u;  // 00583221 xor eax, eax
loc_00583223:
    c.esi = R32(c.eax);  // 00583223 mov esi, [eax]
    Push(c, 0x10u);  // 00583225 push 0x10
    CallAt(c, R32(0x922928u), 0x0058322D);  // 00583227 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0058322D add esp, 0x04
    if (c.eax == 0) goto loc_00583282;  // 00583232 jz 0x00583282
    c.ecx = R32(c.esp + 0x20u);  // 00583234 mov ecx, [esp+0x20]
    W32(c.eax, 0x7F4A28u);  // 00583238 mov dword ptr [eax], 0x7F4A28
    W32(c.eax + 0x4u, 0x577880u);  // 0058323E mov dword ptr [eax+0x04], 0x577880
    W32(c.eax + 0x8u, c.esi);  // 00583245 mov [eax+0x08], esi
    W32(c.eax + 0xCu, c.ecx);  // 00583248 mov [eax+0x0C], ecx
    goto loc_00583284;  // 0058324B jmp 0x00583284
loc_0058324D:
    if (c.eax != 0) {  // 0058324F jz 0x00583256
        c.eax = c.eax + 0x4u;  // 00583251 add eax, 0x04
        goto loc_00583258;  // 00583254 jmp 0x00583258
    }
    c.eax = 0u;  // 00583256 xor eax, eax
loc_00583258:
    c.esi = R32(c.eax);  // 00583258 mov esi, [eax]
    Push(c, 0x10u);  // 0058325A push 0x10
    CallAt(c, R32(0x922928u), 0x00583262);  // 0058325C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00583262 add esp, 0x04
    if (c.eax == 0) goto loc_00583282;  // 00583267 jz 0x00583282
    c.edx = R32(c.esp + 0x20u);  // 00583269 mov edx, [esp+0x20]
    W32(c.eax, 0x7F4A28u);  // 0058326D mov dword ptr [eax], 0x7F4A28
    W32(c.eax + 0x4u, 0x5779F0u);  // 00583273 mov dword ptr [eax+0x04], 0x5779F0
    W32(c.eax + 0x8u, c.esi);  // 0058327A mov [eax+0x08], esi
    W32(c.eax + 0xCu, c.edx);  // 0058327D mov [eax+0x0C], edx
    goto loc_00583284;  // 00583280 jmp 0x00583284
loc_00583282:
    c.eax = 0u;  // 00583282 xor eax, eax
loc_00583284:
    Push(c, 0x0u);  // 00583284 push 0x00
    Push(c, c.eax);  // 00583286 push eax
    Push(c, c.esi);  // 00583287 push esi
    Push(c, 0x0u);  // 00583288 push 0x00
    Push(c, 0x0u);  // 0058328A push 0x00
    Push(c, 0x0u);  // 0058328C push 0x00
    CallAt(c, R32(0x92216Cu), 0x00583294);  // 0058328E call [0x0092216C]
    c.ecx = R32(c.esp + 0x24u);  // 00583294 mov ecx, [esp+0x24]
    c.esp = c.esp + 0x18u;  // 00583298 add esp, 0x18
    c.esi = Pop(c);  // 0058329B pop esi
    W32(c.fs_base, c.ecx);  // 0058329C mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005832A3 pop ebx
    c.esp = c.esp + 0x10u;  // 005832A4 add esp, 0x10
    return Ret(c);  // 005832A7 ret
}

// BroLvl_liberator_DirectionNodeArrays (005832B0): the direction nodes gathered into arrays (BroLvl_liberator_GetDirectionNodes); calls FUN_005794f0, ScriptString_Copy, BroLvl_liberator_GetDirectionNodes, DynArray_ReserveIntNeg1_PROLOGUE, ScriptString_Release; a loop; an SEH frame
void BroLvl_liberator_DirectionNodeArrays(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 005832B0 push 0xFFFFFFFF
    Push(c, 0x34CB26u);  // 005832B2 push 0x34CB26
    c.eax = R32(c.fs_base);  // 005832B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005832BD push eax
    W32(c.fs_base, c.esp);  // 005832BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 005832C5 sub esp, 0x08
    Push(c, c.ebx);  // 005832C8 push ebx
    Push(c, c.esi);  // 005832C9 push esi
    Push(c, c.edi);  // 005832CA push edi
    c.eax = R32(0x921E54u);  // 005832CB mov eax, [0x00921E54]
    ua = c.eax;
    W32(c.esp + 0x1Cu, 0x0u);  // 005832D2 mov dword ptr [esp+0x1C], 0x00
    if (ua != 0) {  // 005832DA jz 0x005832E1
        c.ecx = c.eax + 0x4u;  // 005832DC lea ecx, [eax+0x04]
        goto loc_005832E3;  // 005832DF jmp 0x005832E3
    }
    c.ecx = 0u;  // 005832E1 xor ecx, ecx
loc_005832E3:
    c.esi = R32(c.esp + 0x2Cu);  // 005832E3 mov esi, [esp+0x2C]
    Push(c, c.esi);  // 005832E7 push esi
    Push(c, c.ecx);  // 005832E8 push ecx
    c.ecx = R32(c.ecx);  // 005832E9 mov ecx, [ecx]
    c.eax = c.esp;  // 005832EB mov eax, esp
    c.edx = c.esp + 0x34u;  // 005832ED lea edx, [esp+0x34]
    W32(c.esp + 0x34u, c.esp);  // 005832F1 mov [esp+0x34], esp
    Push(c, c.edx);  // 005832F5 push edx
    W32(c.eax, c.ecx);  // 005832F6 mov [eax], ecx
    CallAt(c, 0x005794F0, 0x005832FD);  // 005832F8 call 0x005794F0
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x38u)));  // 005832FD mov al, byte ptr [esp+0x38]
    c.esp = c.esp + 0xCu;  // 00583301 add esp, 0x0C
    if ((c.eax & 0xFF) == 0) goto loc_0058337B;  // 00583306 jz 0x0058337B
    c.edi = R32(c.esp + 0x30u);  // 00583308 mov edi, [esp+0x30]
    c.esp = c.esp;  // 0058330C lea esp, [esp]
loc_00583310:
    c.eax = R32(0x921E54u);  // 00583310 mov eax, [0x00921E54]
    if (c.eax != 0) {  // 00583317 jz 0x0058331E
        c.esi = c.eax + 0x4u;  // 00583319 lea esi, [eax+0x04]
        goto loc_00583320;  // 0058331C jmp 0x00583320
    }
    c.esi = 0u;  // 0058331E xor esi, esi
loc_00583320:
    Push(c, c.ecx);  // 00583320 push ecx
    c.eax = c.esp + 0x38u;  // 00583321 lea eax, [esp+0x38]
    c.ecx = c.esp;  // 00583325 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 00583327 mov [esp+0x10], esp
    Push(c, c.eax);  // 0058332B push eax
    CallAt(c, 0x0011D5E0, 0x00583331);  // 0058332C call 0x0011D5E0
    Push(c, c.edi);  // 00583331 push edi
    Push(c, c.ecx);  // 00583332 push ecx
    c.ecx = R32(c.esi);  // 00583333 mov ecx, [esi]
    c.eax = c.esp;  // 00583335 mov eax, esp
    c.edx = c.esp + 0x1Cu;  // 00583337 lea edx, [esp+0x1C]
    W32(c.esp + 0x18u, c.esp);  // 0058333B mov [esp+0x18], esp
    Push(c, c.edx);  // 0058333F push edx
    W32(c.eax, c.ecx);  // 00583340 mov [eax], ecx
    CallAt(c, 0x00569A20, 0x00583347);  // 00583342 call 0x00569A20
    c.esi = R32(c.eax);  // 00583347 mov esi, [eax]
    c.eax = R32(0x921E54u);  // 00583349 mov eax, [0x00921E54]
    c.esp = c.esp + 0x10u;  // 0058334E add esp, 0x10
    if (c.eax != 0) {  // 00583353 jz 0x0058335A
        c.ecx = c.eax + 0x4u;  // 00583355 lea ecx, [eax+0x04]
        goto loc_0058335C;  // 00583358 jmp 0x0058335C
    }
    c.ecx = 0u;  // 0058335A xor ecx, ecx
loc_0058335C:
    Push(c, c.esi);  // 0058335C push esi
    Push(c, c.ecx);  // 0058335D push ecx
    c.ecx = R32(c.ecx);  // 0058335E mov ecx, [ecx]
    c.eax = c.esp;  // 00583360 mov eax, esp
    c.edx = c.esp + 0x34u;  // 00583362 lea edx, [esp+0x34]
    W32(c.esp + 0x14u, c.esp);  // 00583366 mov [esp+0x14], esp
    Push(c, c.edx);  // 0058336A push edx
    W32(c.eax, c.ecx);  // 0058336B mov [eax], ecx
    CallAt(c, 0x005794F0, 0x00583372);  // 0058336D call 0x005794F0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00583372 mov cl, byte ptr [eax]
    c.esp = c.esp + 0xCu;  // 00583374 add esp, 0x0C
    if ((c.ecx & 0xFF) != 0) goto loc_00583310;  // 00583379 jnz 0x00583310
loc_0058337B:
    c.eax = R32(0x921E54u);  // 0058337B mov eax, [0x00921E54]
    c.edi = R32(c.eax + 0xC8Cu);  // 00583380 mov edi, [eax+0xC8C]
    c.ebx = c.eax + 0xC84u;  // 00583386 lea ebx, [eax+0xC84]
    if (c.edi >= R32(c.ebx + 0x8u)) {  // 0058338F jb 0x005833A0
        c.ecx = c.edi + 0x4u;  // 00583391 lea ecx, [edi+0x04]
        Push(c, c.ecx);  // 00583394 push ecx
        c.edx = c.edi + 0x1u;  // 00583395 lea edx, [edi+0x01]
        Push(c, c.edx);  // 00583398 push edx
        c.ecx = c.ebx;  // 00583399 mov ecx, ebx
        CallAt(c, 0x0045C4A0, 0x005833A0);  // 0058339B call 0x0045C4A0
    }
    c.eax = R32(c.ebx);  // 005833A0 mov eax, [ebx]
    c.eax = c.eax + c.edi * 4;  // 005833A2 lea eax, [eax+edi*4]
    c.edi = R32(c.esp + 0x24u);  // 005833A5 mov edi, [esp+0x24]
    W32(c.eax, c.esi);  // 005833A9 mov [eax], esi
    c.ecx = c.esp + 0x34u;  // 005833AB lea ecx, [esp+0x34]
    W32(c.edi, c.esi);  // 005833AF mov [edi], esi
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 005833B1 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005833BE);  // 005833B9 call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 005833BE mov ecx, [esp+0x14]
    c.eax = c.edi;  // 005833C2 mov eax, edi
    c.edi = Pop(c);  // 005833C4 pop edi
    c.esi = Pop(c);  // 005833C5 pop esi
    W32(c.fs_base, c.ecx);  // 005833C6 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005833CD pop ebx
    c.esp = c.esp + 0x14u;  // 005833CE add esp, 0x14
    return Ret(c);  // 005833D1 ret
}

// BroLvl_liberator_CreateMe323NoseTurret (00587A50): the texts me323_turret, misc_turret, _noseturret; calls ScrField_AF656855_IsDefined_LIBEATOR, ScriptString_FromText, ScriptString_Release, DynArray_ReserveString_PROLOGUE, ScrHandle_GetString2B50, ScriptString_ConcatText, ScriptString_Copy, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set; the script interface's 0x922B20, 0x922238, 0x922BA0, 0x922304, 0x922584, 0x922548, 0x9224FC, 0x922B54, 0x922928, 0x92216C; an SEH frame
void BroLvl_liberator_CreateMe323NoseTurret(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00587A50 push 0xFFFFFFFF
    Push(c, 0x34CD05u);  // 00587A52 push 0x34CD05
    c.eax = R32(c.fs_base);  // 00587A57 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00587A5D push eax
    W32(c.fs_base, c.esp);  // 00587A5E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x3Cu;  // 00587A65 sub esp, 0x3C
    LoadSS(c, 0, R32(0x922EB8u));  // 00587A68 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.ebp);  // 00587A70 push ebp
    Push(c, c.esi);  // 00587A71 push esi
    Push(c, c.edi);  // 00587A72 push edi
    c.edi = R32(c.esp + 0x5Cu);  // 00587A73 mov edi, [esp+0x5C]
    Push(c, c.ecx);  // 00587A77 push ecx
    c.eax = c.esp;  // 00587A78 mov eax, esp
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00587A7A movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00587A80 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00587A86 movss [esp+0x30], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00587A8C movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00587A92 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00587A98 movss [esp+0x24], xmm0
    c.esi = c.esp + 0x13u;  // 00587A9E lea esi, [esp+0x13]
    W32(c.esp + 0x18u, c.esp);  // 00587AA2 mov [esp+0x18], esp
    W32(c.eax, c.edi);  // 00587AA6 mov [eax], edi
    CallAt(c, 0x0056A7B0, 0x00587AAD);  // 00587AA8 call 0x0056A7B0
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 00587AAD mov al, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 00587AAF add esp, 0x04
    if ((c.eax & 0xFF) != 0) goto loc_00587D41;  // 00587AB4 jnz 0x00587D41
    c.eax = c.esp + 0x3Cu;  // 00587ABA lea eax, [esp+0x3C]
    Push(c, c.edi);  // 00587ABE push edi
    Push(c, c.eax);  // 00587ABF push eax
    CallAt(c, R32(0x922B20u), 0x00587AC6);  // 00587AC0 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00587AC6 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00587AC8 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00587ACB mov eax, [eax+0x08]
    W32(c.esp + 0x40u, c.eax);  // 00587ACE mov [esp+0x40], eax
    LoadSS(c, 0, R32(c.esp + 0x40u));  // 00587AD2 movss xmm0, dword ptr [esp+0x40]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x8061C4u));  // 00587AD8 addss xmm0, [0x008061C4]
    W32(c.esp + 0x38u, c.ecx);  // 00587AE0 mov [esp+0x38], ecx
    LoadSS(c, 2, R32(c.esp + 0x38u));  // 00587AE4 movss xmm2, dword ptr [esp+0x38]
    W32(c.esp + 0x3Cu, c.edx);  // 00587AEA mov [esp+0x3C], edx
    LoadSS(c, 1, R32(c.esp + 0x3Cu));  // 00587AEE movss xmm1, dword ptr [esp+0x3C]
    W32(c.esp + 0x38u, c.xmm[2].u[0]);  // 00587AF4 movss [esp+0x38], xmm2
    c.ecx = R32(c.esp + 0x38u);  // 00587AFA mov ecx, [esp+0x38]
    W32(c.esp + 0x3Cu, c.xmm[1].u[0]);  // 00587AFE movss [esp+0x3C], xmm1
    c.edx = R32(c.esp + 0x3Cu);  // 00587B04 mov edx, [esp+0x3C]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00587B08 movss [esp+0x40], xmm0
    c.eax = R32(c.esp + 0x40u);  // 00587B0E mov eax, [esp+0x40]
    Push(c, 0x3F800000u);  // 00587B12 push 0x3F800000
    Push(c, 0xBF800000u);  // 00587B17 push 0xBF800000
    W32(c.esp + 0x34u, c.ecx);  // 00587B1C mov [esp+0x34], ecx
    W32(c.esp + 0x38u, c.edx);  // 00587B20 mov [esp+0x38], edx
    W32(c.esp + 0x3Cu, c.eax);  // 00587B24 mov [esp+0x3C], eax
    CallAt(c, R32(0x922238u), 0x00587B2E);  // 00587B28 call [0x00922238]
    { uint32_t ea = (uint32_t)(0x83EB64u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00587B2E fmul [0x0083EB64]
    c.ecx = c.esp + 0x4Cu;  // 00587B34 lea ecx, [esp+0x4C]
    Push(c, c.edi);  // 00587B38 push edi
    FstpF(c, c.esp + 0x24u);  // 00587B39 fstp [esp+0x24]
    Push(c, c.ecx);  // 00587B3D push ecx
    CallAt(c, R32(0x922BA0u), 0x00587B44);  // 00587B3E call [0x00922BA0]
    c.edx = R32(c.eax);  // 00587B44 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 00587B46 mov ecx, [eax+0x04]
    W32(c.esp + 0x48u, c.edx);  // 00587B49 mov [esp+0x48], edx
    c.edx = R32(c.eax + 0x8u);  // 00587B4D mov edx, [eax+0x08]
    LoadSS(c, 2, R32(c.esp + 0x48u));  // 00587B50 movss xmm2, dword ptr [esp+0x48]
    W32(c.esp + 0x4Cu, c.ecx);  // 00587B56 mov [esp+0x4C], ecx
    LoadSS(c, 0, R32(c.esp + 0x4Cu));  // 00587B5A movss xmm0, dword ptr [esp+0x4C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x28u));  // 00587B60 addss xmm0, [esp+0x28]
    W32(c.esp + 0x50u, c.edx);  // 00587B66 mov [esp+0x50], edx
    LoadSS(c, 1, R32(c.esp + 0x50u));  // 00587B6A movss xmm1, dword ptr [esp+0x50]
    W32(c.esp + 0x48u, c.xmm[2].u[0]);  // 00587B70 movss [esp+0x48], xmm2
    c.eax = R32(c.esp + 0x48u);  // 00587B76 mov eax, [esp+0x48]
    W32(c.esp + 0x30u, c.eax);  // 00587B7A mov [esp+0x30], eax
    c.eax = R32(0x921E54u);  // 00587B7E mov eax, [0x00921E54]
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 00587B83 movss [esp+0x4C], xmm0
    c.ecx = R32(c.esp + 0x4Cu);  // 00587B89 mov ecx, [esp+0x4C]
    W32(c.esp + 0x50u, c.xmm[1].u[0]);  // 00587B8D movss [esp+0x50], xmm1
    c.edx = R32(c.esp + 0x50u);  // 00587B93 mov edx, [esp+0x50]
    W32(c.esp + 0x34u, c.ecx);  // 00587B97 mov [esp+0x34], ecx
    W32(c.esp + 0x38u, c.edx);  // 00587B9B mov [esp+0x38], edx
    c.ecx = R32(c.eax + 0xB8Cu);  // 00587B9F mov ecx, [eax+0xB8C]
    c.esp = c.esp + 0x18u;  // 00587BA5 add esp, 0x18
    c.ecx = c.ecx + 1u;  // 00587BA8 inc ecx
    W32(c.eax + 0xB8Cu, c.ecx);  // 00587BA9 mov [eax+0xB8C], ecx
    Push(c, 0x8061B4u);  // 00587BAF push 0x8061B4
    c.ecx = c.esp + 0x14u;  // 00587BB4 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00587BBD);  // 00587BB8 call 0x0011EB50
    Push(c, 0x839E8Cu);  // 00587BBD push 0x839E8C
    c.ecx = c.esp + 0x18u;  // 00587BC2 lea ecx, [esp+0x18]
    W32(c.esp + 0x54u, 0x0u);  // 00587BC6 mov dword ptr [esp+0x54], 0x00
    CallAt(c, 0x0011EB50, 0x00587BD3);  // 00587BCE call 0x0011EB50
    Push(c, 0x0u);  // 00587BD3 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 00587BD5 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00587BD9 push ecx
    c.edx = c.esp + 0x18u;  // 00587BDA lea edx, [esp+0x18]
    Push(c, c.edx);  // 00587BDE push edx
    c.ecx = c.esp + 0x30u;  // 00587BDF lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 00587BE3 push ecx
    Push(c, c.eax);  // 00587BE4 push eax
    W8(c.esp + 0x64u, uint8_t(0x1u));  // 00587BE5 mov byte ptr [esp+0x64], 0x01
    CallAt(c, R32(0x922304u), 0x00587BF0);  // 00587BEA call [0x00922304]
    c.esp = c.esp + 0x14u;  // 00587BF0 add esp, 0x14
    c.esi = c.eax;  // 00587BF3 mov esi, eax
    W8(c.esp + 0x50u, uint8_t(0x0u));  // 00587BF5 mov byte ptr [esp+0x50], 0x00
    c.ecx = c.esp + 0x14u;  // 00587BFA lea ecx, [esp+0x14]
    CallAt(c, 0x0011D640, 0x00587C03);  // 00587BFE call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00587C03 lea ecx, [esp+0x10]
    W32(c.esp + 0x50u, 0xFFFFFFFFu);  // 00587C07 mov dword ptr [esp+0x50], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00587C14);  // 00587C0F call 0x0011D640
    Push(c, 0x78DA62F2u);  // 00587C14 push 0x78DA62F2
    Push(c, c.esi);  // 00587C19 push esi
    CallAt(c, R32(0x922584u), 0x00587C20);  // 00587C1A call [0x00922584]
    c.ebp = R32(0x921E54u);  // 00587C20 mov ebp, [0x00921E54]
    c.eax = R32(c.ebp + 0xDACu);  // 00587C26 mov eax, [ebp+0xDAC]
    c.ebp = c.ebp + 0xDA4u;  // 00587C2C add ebp, 0xDA4
    c.esp = c.esp + 0x8u;  // 00587C32 add esp, 0x08
    if (c.eax <= 0x5u) {  // 00587C38 jnbe 0x00587C45
        Push(c, 0x9u);  // 00587C3A push 0x09
        Push(c, 0x6u);  // 00587C3C push 0x06
        c.ecx = c.ebp;  // 00587C3E mov ecx, ebp
        CallAt(c, 0x0045C2E0, 0x00587C45);  // 00587C40 call 0x0045C2E0
    }
    c.ebp = R32(c.ebp);  // 00587C45 mov ebp, [ebp]
    Push(c, 0x0u);  // 00587C48 push 0x00
    c.ebp = c.ebp + 0x14u;  // 00587C4A add ebp, 0x14
    Push(c, c.ebp);  // 00587C4D push ebp
    Push(c, c.esi);  // 00587C4E push esi
    CallAt(c, R32(0x922548u), 0x00587C55);  // 00587C4F call [0x00922548]
    Push(c, c.edi);  // 00587C55 push edi
    Push(c, c.esi);  // 00587C56 push esi
    CallAt(c, R32(0x9224FCu), 0x00587C5D);  // 00587C57 call [0x009224FC]
    c.esp = c.esp + 0x14u;  // 00587C5D add esp, 0x14
    c.edx = c.esp + 0x10u;  // 00587C60 lea edx, [esp+0x10]
    Push(c, c.edx);  // 00587C64 push edx
    c.ecx = c.esp + 0x60u;  // 00587C65 lea ecx, [esp+0x60]
    CallAt(c, 0x00119EF0, 0x00587C6E);  // 00587C69 call 0x00119EF0
    Push(c, 0x8061A8u);  // 00587C6E push 0x8061A8
    Push(c, c.eax);  // 00587C73 push eax
    c.eax = c.esp + 0x1Cu;  // 00587C74 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00587C78 push eax
    W32(c.esp + 0x5Cu, 0x2u);  // 00587C79 mov dword ptr [esp+0x5C], 0x02
    CallAt(c, 0x0011EEC0, 0x00587C86);  // 00587C81 call 0x0011EEC0
    c.esp = c.esp + 0x8u;  // 00587C86 add esp, 0x08
    c.ecx = c.esp;  // 00587C89 mov ecx, esp
    W32(c.esp + 0x60u, c.esp);  // 00587C8B mov [esp+0x60], esp
    Push(c, c.eax);  // 00587C8F push eax
    W8(c.esp + 0x58u, uint8_t(0x3u));  // 00587C90 mov byte ptr [esp+0x58], 0x03
    CallAt(c, 0x0011D5E0, 0x00587C9A);  // 00587C95 call 0x0011D5E0
    Push(c, c.esi);  // 00587C9A push esi
    CallAt(c, R32(0x922B54u), 0x00587CA1);  // 00587C9B call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 00587CA1 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 00587CA4 lea ecx, [esp+0x14]
    W8(c.esp + 0x50u, uint8_t(0x2u));  // 00587CA8 mov byte ptr [esp+0x50], 0x02
    CallAt(c, 0x0011D640, 0x00587CB2);  // 00587CAD call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00587CB2 lea ecx, [esp+0x10]
    W32(c.esp + 0x50u, 0xFFFFFFFFu);  // 00587CB6 mov dword ptr [esp+0x50], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00587CC3);  // 00587CBE call 0x0011D640
    Push(c, c.edi);  // 00587CC3 push edi
    CallAt(c, 0x0011DB20, 0x00587CC9);  // 00587CC4 call 0x0011DB20
    c.ebp = c.eax;  // 00587CC9 mov ebp, eax
    c.esp = c.esp + 0x4u;  // 00587CCB add esp, 0x04
    if (c.ebp == 0) {  // 00587CD0 jnz 0x00587CD7
        c.ebp = 0x922E94u;  // 00587CD2 mov ebp, 0x922E94
    }
    Push(c, 0xAF656855u);  // 00587CD7 push 0xAF656855
    c.ecx = c.ebp;  // 00587CDC mov ecx, ebp
    CallAt(c, 0x0011DB70, 0x00587CE3);  // 00587CDE call 0x0011DB70
    if (c.eax == 0) {  // 00587CE5 jnz 0x00587CF4
        Push(c, c.eax);  // 00587CE7 push eax
        Push(c, 0xAF656855u);  // 00587CE8 push 0xAF656855
        c.ecx = c.ebp;  // 00587CED mov ecx, ebp
        CallAt(c, 0x0011EA10, 0x00587CF4);  // 00587CEF call 0x0011EA10
    }
    W32(c.eax, c.esi);  // 00587CF4 mov [eax], esi
    c.eax = R32(0x921E54u);  // 00587CF6 mov eax, [0x00921E54]
    if (c.eax != 0) {  // 00587CFD jz 0x00587D04
        c.eax = c.eax + 0x4u;  // 00587CFF add eax, 0x04
        goto loc_00587D06;  // 00587D02 jmp 0x00587D06
    }
    c.eax = 0u;  // 00587D04 xor eax, eax
loc_00587D06:
    c.esi = R32(c.eax);  // 00587D06 mov esi, [eax]
    Push(c, 0x10u);  // 00587D08 push 0x10
    CallAt(c, R32(0x922928u), 0x00587D10);  // 00587D0A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00587D10 add esp, 0x04
    if (c.eax != 0) {  // 00587D15 jz 0x00587D2C
        W32(c.eax, 0x7F4A28u);  // 00587D17 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x57BDB0u);  // 00587D1D mov dword ptr [eax+0x04], 0x57BDB0
        W32(c.eax + 0x8u, c.esi);  // 00587D24 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 00587D27 mov [eax+0x0C], edi
        goto loc_00587D2E;  // 00587D2A jmp 0x00587D2E
    }
    c.eax = 0u;  // 00587D2C xor eax, eax
loc_00587D2E:
    Push(c, 0x0u);  // 00587D2E push 0x00
    Push(c, c.eax);  // 00587D30 push eax
    Push(c, c.esi);  // 00587D31 push esi
    Push(c, 0x0u);  // 00587D32 push 0x00
    Push(c, 0x0u);  // 00587D34 push 0x00
    Push(c, 0x0u);  // 00587D36 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00587D3E);  // 00587D38 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00587D3E add esp, 0x18
loc_00587D41:
    c.ecx = R32(c.esp + 0x48u);  // 00587D41 mov ecx, [esp+0x48]
    c.edi = Pop(c);  // 00587D45 pop edi
    c.esi = Pop(c);  // 00587D46 pop esi
    W32(c.fs_base, c.ecx);  // 00587D47 mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 00587D4E pop ebp
    c.esp = c.esp + 0x48u;  // 00587D4F add esp, 0x48
    return Ret(c);  // 00587D52 ret
}

// BroLvl_liberator_FighterFireTrail (00588B20): a piece of BroLvl_liberator_FighterExplode_2 (+0xDC0); the fighter's fire trail fire_trail_fighter_pushed_a_lc and its flag field 0xD8D2AA25; the texts fire_trail_fighter_pushed_a_lc; calls BroLvl_libeator_EntFlagD8D2AA25, ScrField_D8D2AA25_LIBEATOR, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, ScriptString_FromText, Scr_StartThread_ent_i_f_LIBEATOR, ScrField_003768B8_LIBEATOR; the script interface's 0x922230, 0x922928, 0x92216C
void BroLvl_liberator_FighterFireTrail(X86Context& c) {
    double da = 0, db = 0;
    Push(c, c.ecx);  // 00588B20 push ecx
    Push(c, c.esi);  // 00588B21 push esi
    Push(c, c.edi);  // 00588B22 push edi
    c.edi = R32(c.esp + 0x10u);  // 00588B23 mov edi, [esp+0x10]
    Push(c, c.ecx);  // 00588B27 push ecx
    c.eax = c.esp;  // 00588B28 mov eax, esp
    c.esi = c.esp + 0x14u;  // 00588B2A lea esi, [esp+0x14]
    W32(c.esp + 0xCu, c.esp);  // 00588B2E mov [esp+0x0C], esp
    W32(c.eax, c.edi);  // 00588B32 mov [eax], edi
    CallAt(c, 0x0056B800, 0x00588B39);  // 00588B34 call 0x0056B800
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 00588B39 mov al, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 00588B3B add esp, 0x04
    if ((c.eax & 0xFF) == 0) {  // 00588B40 jnz 0x00588B56
        Push(c, c.ecx);  // 00588B42 push ecx
        c.eax = c.esp;  // 00588B43 mov eax, esp
        W32(c.esp + 0x14u, c.esp);  // 00588B45 mov [esp+0x14], esp
        W32(c.eax, c.edi);  // 00588B49 mov [eax], edi
        CallAt(c, 0x0056B7B0, 0x00588B50);  // 00588B4B call 0x0056B7B0
        c.esp = c.esp + 0x4u;  // 00588B50 add esp, 0x04
        W8(c.eax, uint8_t(0x0u));  // 00588B53 mov byte ptr [eax], 0x00
    }
    Push(c, c.edi);  // 00588B56 push edi
    CallAt(c, 0x0011DB20, 0x00588B5C);  // 00588B57 call 0x0011DB20
    c.esi = c.eax;  // 00588B5C mov esi, eax
    c.esp = c.esp + 0x4u;  // 00588B5E add esp, 0x04
    if (c.esi == 0) {  // 00588B63 jnz 0x00588B6A
        c.esi = 0x922E94u;  // 00588B65 mov esi, 0x922E94
    }
    Push(c, 0xD8D2AA25u);  // 00588B6A push 0xD8D2AA25
    c.ecx = c.esi;  // 00588B6F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00588B76);  // 00588B71 call 0x0011DB70
    if (c.eax == 0) {  // 00588B78 jnz 0x00588B94
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 00588B7A mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x10u, uint8_t((c.eax & 0xFF)));  // 00588B7F mov byte ptr [esp+0x10], al
        c.ecx = R32(c.esp + 0x10u);  // 00588B83 mov ecx, [esp+0x10]
        Push(c, c.ecx);  // 00588B87 push ecx
        Push(c, 0xD8D2AA25u);  // 00588B88 push 0xD8D2AA25
        c.ecx = c.esi;  // 00588B8D mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00588B94);  // 00588B8F call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) == 0x1u) goto loc_00588C8B;  // 00588B97 jz 0x00588C8B
    Push(c, 0x3F800000u);  // 00588B9D push 0x3F800000
    CallAt(c, R32(0x922230u), 0x00588BA8);  // 00588BA2 call [0x00922230]
    x87_push(c, double(F(0x83EB24u)));  // 00588BA8 fld [0x0083EB24]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 00588BAE fxch st1
    c.esp = c.esp + 0x4u;  // 00588BB0 add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00588BB3 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00588BB5 fstp st0
    if (da >= db) goto loc_00588C8B;  // 00588BB7 jnb 0x00588C8B
    Push(c, c.ecx);  // 00588BBD push ecx
    c.eax = c.esp;  // 00588BBE mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00588BC0 mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 00588BC4 mov [eax], edi
    CallAt(c, 0x0056B7B0, 0x00588BCB);  // 00588BC6 call 0x0056B7B0
    Push(c, 0xCu);  // 00588BCB push 0x0C
    W8(c.eax, uint8_t(0x1u));  // 00588BCD mov byte ptr [eax], 0x01
    CallAt(c, R32(0x922928u), 0x00588BD6);  // 00588BD0 call [0x00922928]
    c.esp = c.esp + 0x8u;  // 00588BD6 add esp, 0x08
    if (c.eax != 0) {  // 00588BDB jz 0x00588BEF
        W32(c.eax, 0x7F5BA0u);  // 00588BDD mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x57CBD0u);  // 00588BE3 mov dword ptr [eax+0x04], 0x57CBD0
        W32(c.eax + 0x8u, c.edi);  // 00588BEA mov [eax+0x08], edi
        goto loc_00588BF1;  // 00588BED jmp 0x00588BF1
    }
    c.eax = 0u;  // 00588BEF xor eax, eax
loc_00588BF1:
    Push(c, 0x0u);  // 00588BF1 push 0x00
    Push(c, c.eax);  // 00588BF3 push eax
    Push(c, c.edi);  // 00588BF4 push edi
    Push(c, 0x0u);  // 00588BF5 push 0x00
    Push(c, 0x0u);  // 00588BF7 push 0x00
    Push(c, 0x0u);  // 00588BF9 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00588C01);  // 00588BFB call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 00588C01 add esp, 0x14
    c.ecx = c.esp;  // 00588C04 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 00588C06 mov [esp+0x14], esp
    Push(c, 0x8061C8u);  // 00588C0A push 0x8061C8
    CallAt(c, 0x0011EB50, 0x00588C14);  // 00588C0F call 0x0011EB50
    Push(c, c.ecx);  // 00588C14 push ecx
    c.eax = c.esp;  // 00588C15 mov eax, esp
    c.edx = c.esp + 0x10u;  // 00588C17 lea edx, [esp+0x10]
    W32(c.esp + 0x18u, c.esp);  // 00588C1B mov [esp+0x18], esp
    Push(c, c.edx);  // 00588C1F push edx
    W32(c.eax, c.edi);  // 00588C20 mov [eax], edi
    CallAt(c, 0x0056F060, 0x00588C27);  // 00588C22 call 0x0056F060
    c.esp = c.esp + 0x8u;  // 00588C27 add esp, 0x08
    c.esi = c.eax;  // 00588C2A mov esi, eax
    c.eax = c.esp;  // 00588C2C mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00588C2E mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 00588C32 mov [eax], edi
    CallAt(c, 0x0056AE00, 0x00588C39);  // 00588C34 call 0x0056AE00
    c.ecx = R32(c.esi);  // 00588C39 mov ecx, [esi]
    W32(c.eax, c.ecx);  // 00588C3B mov [eax], ecx
    c.eax = R32(0x921E54u);  // 00588C3D mov eax, [0x00921E54]
    c.esp = c.esp + 0x4u;  // 00588C42 add esp, 0x04
    if (c.eax != 0) {  // 00588C47 jz 0x00588C4E
        c.eax = c.eax + 0x4u;  // 00588C49 add eax, 0x04
        goto loc_00588C50;  // 00588C4C jmp 0x00588C50
    }
    c.eax = 0u;  // 00588C4E xor eax, eax
loc_00588C50:
    c.esi = R32(c.eax);  // 00588C50 mov esi, [eax]
    Push(c, 0x10u);  // 00588C52 push 0x10
    CallAt(c, R32(0x922928u), 0x00588C5A);  // 00588C54 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00588C5A add esp, 0x04
    if (c.eax != 0) {  // 00588C5F jz 0x00588C76
        W32(c.eax, 0x7F4A28u);  // 00588C61 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x5708C0u);  // 00588C67 mov dword ptr [eax+0x04], 0x5708C0
        W32(c.eax + 0x8u, c.esi);  // 00588C6E mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 00588C71 mov [eax+0x0C], edi
        goto loc_00588C78;  // 00588C74 jmp 0x00588C78
    }
    c.eax = 0u;  // 00588C76 xor eax, eax
loc_00588C78:
    Push(c, 0x0u);  // 00588C78 push 0x00
    Push(c, c.eax);  // 00588C7A push eax
    Push(c, c.esi);  // 00588C7B push esi
    Push(c, 0x0u);  // 00588C7C push 0x00
    Push(c, 0x0u);  // 00588C7E push 0x00
    Push(c, 0x0u);  // 00588C80 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00588C88);  // 00588C82 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00588C88 add esp, 0x18
loc_00588C8B:
    c.edi = Pop(c);  // 00588C8B pop edi
    c.esi = Pop(c);  // 00588C8C pop esi
    c.ecx = Pop(c);  // 00588C8D pop ecx
    return Ret(c);  // 00588C8E ret
}

// BroLvl_liberator_Call922568Thread (00589CB0): 0x922568, then a thread import; calls DynArray_Resize, Scr_AddThreadImport; the script interface's 0x922568
void BroLvl_liberator_Call922568Thread(X86Context& c) {
    Push(c, c.esi);  // 00589CB0 push esi
    c.esi = R32(0x921E54u);  // 00589CB1 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 00589CB7 mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 00589CBD add esi, 0xCFC
    if (c.eax <= 0x5u) {  // 00589CC6 jnbe 0x00589CD3
        Push(c, 0x9u);  // 00589CC8 push 0x09
        Push(c, 0x6u);  // 00589CCA push 0x06
        c.ecx = c.esi;  // 00589CCC mov ecx, esi
        CallAt(c, 0x00015A90, 0x00589CD3);  // 00589CCE call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00589CD3 mov eax, [esi]
    c.eax = c.eax + 0x14u;  // 00589CD5 add eax, 0x14
    c.eax = R32(c.eax);  // 00589CD8 mov eax, [eax]
    Push(c, c.eax);  // 00589CDA push eax
    CallAt(c, R32(0x922568u), 0x00589CE1);  // 00589CDB call [0x00922568]
    c.esi = R32(0x921E54u);  // 00589CE1 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 00589CE7 mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 00589CED add esi, 0xCFC
    c.esp = c.esp + 0x4u;  // 00589CF3 add esp, 0x04
    if (int32_t(c.eax) == 0) {  // 00589CF8 jnbe 0x00589D05
        Push(c, 0x4u);  // 00589CFA push 0x04
        Push(c, 0x1u);  // 00589CFC push 0x01
        c.ecx = c.esi;  // 00589CFE mov ecx, esi
        CallAt(c, 0x00015A90, 0x00589D05);  // 00589D00 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 00589D05 mov esi, [esi]
    c.ecx = R32(c.esi);  // 00589D07 mov ecx, [esi]
    Push(c, c.ecx);  // 00589D09 push ecx
    CallAt(c, R32(0x922568u), 0x00589D10);  // 00589D0A call [0x00922568]
    c.esi = R32(0x921E54u);  // 00589D10 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 00589D16 mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 00589D1C add esi, 0xCFC
    c.esp = c.esp + 0x4u;  // 00589D22 add esp, 0x04
    if (c.eax <= 0x1u) {  // 00589D28 jnbe 0x00589D35
        Push(c, 0x5u);  // 00589D2A push 0x05
        Push(c, 0x2u);  // 00589D2C push 0x02
        c.ecx = c.esi;  // 00589D2E mov ecx, esi
        CallAt(c, 0x00015A90, 0x00589D35);  // 00589D30 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00589D35 mov eax, [esi]
    c.edx = R32(c.eax + 0x4u);  // 00589D37 mov edx, [eax+0x04]
    c.eax = c.eax + 0x4u;  // 00589D3A add eax, 0x04
    Push(c, c.edx);  // 00589D3D push edx
    CallAt(c, R32(0x922568u), 0x00589D44);  // 00589D3E call [0x00922568]
    c.esi = R32(0x921E54u);  // 00589D44 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 00589D4A mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 00589D50 add esi, 0xCFC
    c.esp = c.esp + 0x4u;  // 00589D56 add esp, 0x04
    if (c.eax <= 0x2u) {  // 00589D5C jnbe 0x00589D69
        Push(c, 0x6u);  // 00589D5E push 0x06
        Push(c, 0x3u);  // 00589D60 push 0x03
        c.ecx = c.esi;  // 00589D62 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00589D69);  // 00589D64 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00589D69 mov eax, [esi]
    c.eax = c.eax + 0x8u;  // 00589D6B add eax, 0x08
    c.eax = R32(c.eax);  // 00589D6E mov eax, [eax]
    Push(c, c.eax);  // 00589D70 push eax
    CallAt(c, R32(0x922568u), 0x00589D77);  // 00589D71 call [0x00922568]
    c.eax = R32(0x921E54u);  // 00589D77 mov eax, [0x00921E54]
    c.esp = c.esp + 0x4u;  // 00589D7C add esp, 0x04
    if (c.eax != 0) {  // 00589D81 jz 0x00589D88
        c.ecx = c.eax + 0x4u;  // 00589D83 lea ecx, [eax+0x04]
        goto loc_00589D8A;  // 00589D86 jmp 0x00589D8A
    }
    c.ecx = 0u;  // 00589D88 xor ecx, ecx
loc_00589D8A:
    Push(c, c.ecx);  // 00589D8A push ecx
    c.ecx = R32(c.ecx);  // 00589D8B mov ecx, [ecx]
    c.eax = c.esp;  // 00589D8D mov eax, esp
    Push(c, 0x57ED40u);  // 00589D8F push 0x57ED40
    Push(c, 0x0u);  // 00589D94 push 0x00
    Push(c, 0x0u);  // 00589D96 push 0x00
    Push(c, 0x0u);  // 00589D98 push 0x00
    Push(c, 0x0u);  // 00589D9A push 0x00
    W32(c.eax, c.ecx);  // 00589D9C mov [eax], ecx
    CallAt(c, 0x0011A910, 0x00589DA3);  // 00589D9E call 0x0011A910
    c.eax = R32(0x921E54u);  // 00589DA3 mov eax, [0x00921E54]
    c.esp = c.esp + 0x18u;  // 00589DA8 add esp, 0x18
    if (c.eax != 0) {  // 00589DAD jz 0x00589DB4
        c.eax = c.eax + 0x4u;  // 00589DAF add eax, 0x04
        goto loc_00589DB6;  // 00589DB2 jmp 0x00589DB6
    }
    c.eax = 0u;  // 00589DB4 xor eax, eax
loc_00589DB6:
    c.edx = R32(c.eax);  // 00589DB6 mov edx, [eax]
    Push(c, c.ecx);  // 00589DB8 push ecx
    c.ecx = c.esp;  // 00589DB9 mov ecx, esp
    Push(c, 0x57F000u);  // 00589DBB push 0x57F000
    Push(c, 0x0u);  // 00589DC0 push 0x00
    Push(c, 0x0u);  // 00589DC2 push 0x00
    Push(c, 0x0u);  // 00589DC4 push 0x00
    Push(c, 0x0u);  // 00589DC6 push 0x00
    W32(c.ecx, c.edx);  // 00589DC8 mov [ecx], edx
    CallAt(c, 0x0011A910, 0x00589DCF);  // 00589DCA call 0x0011A910
    c.esp = c.esp + 0x18u;  // 00589DCF add esp, 0x18
    c.esi = Pop(c);  // 00589DD2 pop esi
    return Ret(c);  // 00589DD3 ret
}

// BroLvl_liberator_SpawnAllSetFields (0058DF10): FUN_005820c0 on each entity of an array; calls DynArray_Resize, FUN_005820c0; a loop
void BroLvl_liberator_SpawnAllSetFields(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 0058DF10 sub esp, 0x0C
    c.eax = R32(0x921E54u);  // 0058DF13 mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0xA9Cu);  // 0058DF18 mov ecx, [eax+0xA9C]
    c.xmm[0] = X86Xmm{};  // 0058DF1E xorps xmm0, xmm0
    Push(c, c.ebx);  // 0058DF21 push ebx
    Push(c, c.ebp);  // 0058DF22 push ebp
    Push(c, c.esi);  // 0058DF23 push esi
    c.edx = 0u;  // 0058DF24 xor edx, edx
    Push(c, c.edi);  // 0058DF26 push edi
    c.ebp = 0u;  // 0058DF27 xor ebp, ebp
    c.edi = 0u;  // 0058DF29 xor edi, edi
    SetLow8(c.edx, (int32_t(c.ecx) > 0) ? 1u : 0u);  // 0058DF2D setnle dl
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0058DF30 movss [esp+0x10], xmm0
    c.ecx = c.edx;  // 0058DF36 mov ecx, edx
    if (c.ecx == 0) goto loc_0058DFC9;  // 0058DF3A jz 0x0058DFC9
    c.ecx = R32(c.esp + 0x10u);  // 0058DF40 mov ecx, [esp+0x10]
    c.ebx = R32(c.esp + 0x24u);  // 0058DF44 mov ebx, [esp+0x24]
    W32(c.esp + 0x18u, c.ecx);  // 0058DF48 mov [esp+0x18], ecx
    c.esp = c.esp;  // 0058DF4C lea esp, [esp]
loc_0058DF50:
    c.esi = c.eax + 0xA94u;  // 0058DF50 lea esi, [eax+0xA94]
    if (c.edi >= R32(c.esi + 0x8u)) {  // 0058DF59 jb 0x0058DF6A
        c.eax = c.edi + 0x1u;  // 0058DF5B lea eax, [edi+0x01]
        c.ecx = c.eax + 0x3u;  // 0058DF5E lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 0058DF61 push ecx
        Push(c, c.eax);  // 0058DF62 push eax
        c.ecx = c.esi;  // 0058DF63 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0058DF6A);  // 0058DF65 call 0x00015A90
    }
    c.edx = R32(c.esi);  // 0058DF6A mov edx, [esi]
    c.esi = R32(c.edx + c.edi * 4);  // 0058DF6C mov esi, [edx+edi*4]
    c.eax = c.edx + c.edi * 4;  // 0058DF6F lea eax, [edx+edi*4]
    Push(c, c.ecx);  // 0058DF72 push ecx
    c.eax = c.esp;  // 0058DF73 mov eax, esp
    W32(c.eax, c.esi);  // 0058DF75 mov [eax], esi
    Push(c, c.ecx);  // 0058DF77 push ecx
    c.eax = c.esp;  // 0058DF78 mov eax, esp
    W32(c.eax, c.ebx);  // 0058DF7A mov [eax], ebx
    c.eax = c.esp + 0x18u;  // 0058DF7C lea eax, [esp+0x18]
    Push(c, c.eax);  // 0058DF80 push eax
    CallAt(c, 0x005820C0, 0x0058DF86);  // 0058DF81 call 0x005820C0
    c.ecx = R32(c.esp + 0x1Cu);  // 0058DF86 mov ecx, [esp+0x1C]
    W32(c.esp + 0x20u, c.ecx);  // 0058DF8A mov [esp+0x20], ecx
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 0058DF8E movss xmm0, dword ptr [esp+0x20]
    c.esp = c.esp + 0xCu;  // 0058DF94 add esp, 0x0C
    if (c.xmm[0].f[0] > F(c.esp + 0x18u)) {  // 0058DF9C jbe 0x0058DFA5
        c.eax = 0x1u;  // 0058DF9E mov eax, 0x01
        goto loc_0058DFA7;  // 0058DFA3 jmp 0x0058DFA7
    }
    c.eax = 0u;  // 0058DFA5 xor eax, eax
loc_0058DFA7:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0058DFA7 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0058DFB2 lahf
    {
    const bool pf = EvenParity((c.eax >> 8) & 0x44u);  // 0058DFB3 test ah, 0x44
    c.eax = R32(0x921E54u);  // 0058DFB6 mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0xA9Cu);  // 0058DFBB mov ecx, [eax+0xA9C]
    if (pf) c.ebp = c.esi;  // 0058DFC1 cmovp ebp, esi
    }
    c.edi = c.edi + 1u;  // 0058DFC4 inc edi
    if (int32_t(c.edi) < int32_t(c.ecx)) goto loc_0058DF50;  // 0058DFC7 jl 0x0058DF50
loc_0058DFC9:
    c.eax = R32(c.esp + 0x20u);  // 0058DFC9 mov eax, [esp+0x20]
    c.edi = Pop(c);  // 0058DFCD pop edi
    c.esi = Pop(c);  // 0058DFCE pop esi
    W32(c.eax, c.ebp);  // 0058DFCF mov [eax], ebp
    c.ebp = Pop(c);  // 0058DFD1 pop ebp
    c.ebx = Pop(c);  // 0058DFD2 pop ebx
    c.esp = c.esp + 0xCu;  // 0058DFD3 add esp, 0x0C
    return Ret(c);  // 0058DFD6 ret
}

// BroLvl_liberator_RandomKeyThread (0058E0C0): a random pick (0x92222C), key table fields set and a thread started; calls ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, ScrField_E6F61FF2_LIBEATOR, Scr_StartThread_ent_ent_PROLOGUE; the script interface's 0x92222C
void BroLvl_liberator_RandomKeyThread(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 0058E0C0 push ecx
    Push(c, c.esi);  // 0058E0C1 push esi
    Push(c, c.edi);  // 0058E0C2 push edi
    c.edi = R32(c.esp + 0x14u);  // 0058E0C3 mov edi, [esp+0x14]
    Push(c, c.edi);  // 0058E0C7 push edi
    CallAt(c, 0x0011DB20, 0x0058E0CD);  // 0058E0C8 call 0x0011DB20
    c.esi = c.eax;  // 0058E0CD mov esi, eax
    c.esp = c.esp + 0x4u;  // 0058E0CF add esp, 0x04
    if (c.esi == 0) {  // 0058E0D4 jnz 0x0058E0DB
        c.esi = 0x922E94u;  // 0058E0D6 mov esi, 0x922E94
    }
    Push(c, 0xE6F61FF2u);  // 0058E0DB push 0xE6F61FF2
    c.ecx = c.esi;  // 0058E0E0 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0058E0E7);  // 0058E0E2 call 0x0011DB70
    if (c.eax == 0) {  // 0058E0E9 jnz 0x0058E105
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0058E0EB mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x8u, uint8_t((c.eax & 0xFF)));  // 0058E0F0 mov byte ptr [esp+0x08], al
        c.ecx = R32(c.esp + 0x8u);  // 0058E0F4 mov ecx, [esp+0x08]
        Push(c, c.ecx);  // 0058E0F8 push ecx
        Push(c, 0xE6F61FF2u);  // 0058E0F9 push 0xE6F61FF2
        c.ecx = c.esi;  // 0058E0FE mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0058E105);  // 0058E100 call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) != 0x0u) goto loc_0058E194;  // 0058E108 jnz 0x0058E194
    Push(c, c.ecx);  // 0058E10E push ecx
    c.eax = c.esp;  // 0058E10F mov eax, esp
    W32(c.eax, c.edi);  // 0058E111 mov [eax], edi
    CallAt(c, 0x0056AFB0, 0x0058E118);  // 0058E113 call 0x0056AFB0
    Push(c, 0x2u);  // 0058E118 push 0x02
    W8(c.eax, uint8_t(0x1u));  // 0058E11A mov byte ptr [eax], 0x01
    CallAt(c, R32(0x92222Cu), 0x0058E123);  // 0058E11D call [0x0092222C]
    c.esp = c.esp + 0x8u;  // 0058E123 add esp, 0x08
    ua = c.eax; ub = 0x0u;
    c.eax = c.eax - 0x0u;  // 0058E126 sub eax, 0x00
    if (ua == ub) goto loc_0058E163;  // 0058E129 jz 0x0058E163
    c.eax = c.eax - 1u;  // 0058E12B dec eax
    if (c.eax != 0) goto loc_0058E194;  // 0058E12C jnz 0x0058E194
    c.eax = R32(0x921E54u);  // 0058E12E mov eax, [0x00921E54]
    if (c.eax != 0) {  // 0058E135 jz 0x0058E13C
        c.eax = c.eax + 0x4u;  // 0058E137 add eax, 0x04
        goto loc_0058E13E;  // 0058E13A jmp 0x0058E13E
    }
    c.eax = 0u;  // 0058E13C xor eax, eax
loc_0058E13E:
    c.eax = R32(c.eax);  // 0058E13E mov eax, [eax]
    c.edx = c.esp + 0x14u;  // 0058E140 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0058E144 push edx
    Push(c, c.ecx);  // 0058E145 push ecx
    c.ecx = c.esp;  // 0058E146 mov ecx, esp
    Push(c, 0x586690u);  // 0058E148 push 0x586690
    Push(c, 0x0u);  // 0058E14D push 0x00
    Push(c, 0x0u);  // 0058E14F push 0x00
    Push(c, 0x0u);  // 0058E151 push 0x00
    Push(c, 0x0u);  // 0058E153 push 0x00
    W32(c.ecx, c.eax);  // 0058E155 mov [ecx], eax
    CallAt(c, 0x0045A6D0, 0x0058E15C);  // 0058E157 call 0x0045A6D0
    c.esp = c.esp + 0x1Cu;  // 0058E15C add esp, 0x1C
    c.edi = Pop(c);  // 0058E15F pop edi
    c.esi = Pop(c);  // 0058E160 pop esi
    c.ecx = Pop(c);  // 0058E161 pop ecx
    return Ret(c);  // 0058E162 ret
loc_0058E163:
    c.eax = R32(0x921E54u);  // 0058E163 mov eax, [0x00921E54]
    if (c.eax != 0) {  // 0058E16A jz 0x0058E171
        c.eax = c.eax + 0x4u;  // 0058E16C add eax, 0x04
        goto loc_0058E173;  // 0058E16F jmp 0x0058E173
    }
    c.eax = 0u;  // 0058E171 xor eax, eax
loc_0058E173:
    c.edx = R32(c.eax);  // 0058E173 mov edx, [eax]
    c.ecx = c.esp + 0x14u;  // 0058E175 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0058E179 push ecx
    Push(c, c.ecx);  // 0058E17A push ecx
    c.ecx = c.esp;  // 0058E17B mov ecx, esp
    Push(c, 0x585F40u);  // 0058E17D push 0x585F40
    Push(c, 0x0u);  // 0058E182 push 0x00
    Push(c, 0x0u);  // 0058E184 push 0x00
    Push(c, 0x0u);  // 0058E186 push 0x00
    Push(c, 0x0u);  // 0058E188 push 0x00
    W32(c.ecx, c.edx);  // 0058E18A mov [ecx], edx
    CallAt(c, 0x0045A6D0, 0x0058E191);  // 0058E18C call 0x0045A6D0
    c.esp = c.esp + 0x1Cu;  // 0058E191 add esp, 0x1C
loc_0058E194:
    c.edi = Pop(c);  // 0058E194 pop edi
    c.esi = Pop(c);  // 0058E195 pop esi
    c.ecx = Pop(c);  // 0058E196 pop ecx
    return Ret(c);  // 0058E197 ret
}

// BroLvl_liberator_Fw190Attack_Tail (005925B0): a piece of BroLvl_liberator_Fw190Attack (+0x1700); a key table pointer set, then a thread import; calls ScrIface_Jump9E8, ScriptKeyTable_Find, BroLvl_prologue_KeyTable_SetFromPtr, Scr_AddThreadImport
void BroLvl_liberator_Fw190Attack_Tail(X86Context& c) {
    Push(c, c.esi);  // 005925B0 push esi
    Push(c, c.edi);  // 005925B1 push edi
    c.edi = R32(c.esp + 0xCu);  // 005925B2 mov edi, [esp+0x0C]
    Push(c, c.edi);  // 005925B6 push edi
    CallAt(c, 0x0011DB20, 0x005925BC);  // 005925B7 call 0x0011DB20
    c.esi = c.eax;  // 005925BC mov esi, eax
    c.esp = c.esp + 0x4u;  // 005925BE add esp, 0x04
    if (c.esi == 0) {  // 005925C3 jnz 0x005925CA
        c.esi = 0x922E94u;  // 005925C5 mov esi, 0x922E94
    }
    Push(c, 0xA6289AC2u);  // 005925CA push 0xA6289AC2
    c.ecx = c.esi;  // 005925CF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005925D6);  // 005925D1 call 0x0011DB70
    if (c.eax == 0) {  // 005925D8 jnz 0x005925EF
        W32(c.esp + 0xCu, c.eax);  // 005925DA mov [esp+0x0C], eax
        c.eax = c.esp + 0xCu;  // 005925DE lea eax, [esp+0x0C]
        Push(c, c.eax);  // 005925E2 push eax
        Push(c, 0xA6289AC2u);  // 005925E3 push 0xA6289AC2
        c.ecx = c.esi;  // 005925E8 mov ecx, esi
        CallAt(c, 0x00458E10, 0x005925EF);  // 005925EA call 0x00458E10
    }
    c.ecx = R32(0x921E54u);  // 005925EF mov ecx, [0x00921E54]
    c.edx = R32(c.ecx + 0xA20u);  // 005925F5 mov edx, [ecx+0xA20]
    Push(c, c.ecx);  // 005925FB push ecx
    W32(c.eax, c.edx);  // 005925FC mov [eax], edx
    c.eax = c.esp;  // 005925FE mov eax, esp
    Push(c, 0x58E600u);  // 00592600 push 0x58E600
    Push(c, 0x0u);  // 00592605 push 0x00
    Push(c, 0x0u);  // 00592607 push 0x00
    Push(c, 0x0u);  // 00592609 push 0x00
    Push(c, 0x0u);  // 0059260B push 0x00
    W32(c.eax, c.edi);  // 0059260D mov [eax], edi
    CallAt(c, 0x0011A910, 0x00592614);  // 0059260F call 0x0011A910
    c.esp = c.esp + 0x18u;  // 00592614 add esp, 0x18
    c.edi = Pop(c);  // 00592617 pop edi
    c.esi = Pop(c);  // 00592618 pop esi
    return Ret(c);  // 00592619 ret
}

// BroLvl_liberator_IntroBuzz12Nodes (005958A0): a piece of BroLvl_liberator_IntroDialogue (+0x2070); the buzz_12_ nodes of BroLvl_liberator_IntroDialogue; the texts buzz_12_, targetname; calls ScrString_AppendInt, DynArray_ReserveString_PROLOGUE, ScriptString_Assign, ScriptString_Release, ScriptString_FromText, DynArray_ReserveIntNeg1_PROLOGUE; the script interface's 0x9221D0, 0x922928, 0x92216C; a loop; an SEH frame
void BroLvl_liberator_IntroBuzz12Nodes(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 005958A0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 005958A6 push 0xFFFFFFFF
    Push(c, 0x34CE84u);  // 005958A8 push 0x34CE84
    Push(c, c.eax);  // 005958AD push eax
    W32(c.fs_base, c.esp);  // 005958AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 005958B5 sub esp, 0x08
    Push(c, c.ebx);  // 005958B8 push ebx
    Push(c, c.ebp);  // 005958B9 push ebp
    Push(c, c.esi);  // 005958BA push esi
    Push(c, c.edi);  // 005958BB push edi
    c.esi = 0x1u;  // 005958BC mov esi, 0x01
loc_005958C1:
    Push(c, c.esi);  // 005958C1 push esi
    c.eax = c.esp + 0x14u;  // 005958C2 lea eax, [esp+0x14]
    Push(c, 0x807168u);  // 005958C6 push 0x807168
    Push(c, c.eax);  // 005958CB push eax
    CallAt(c, 0x0011A7D0, 0x005958D1);  // 005958CC call 0x0011A7D0
    c.esp = c.esp + 0xCu;  // 005958D1 add esp, 0x0C
    c.ebx = c.eax;  // 005958D4 mov ebx, eax
    c.edi = R32(0x921E54u);  // 005958D6 mov edi, [0x00921E54]
    c.eax = R32(c.edi + 0xB14u);  // 005958DC mov eax, [edi+0xB14]
    c.edi = c.edi + 0xB0Cu;  // 005958E2 add edi, 0xB0C
    ua = c.esi; ub = c.eax;
    W32(c.esp + 0x20u, 0x0u);  // 005958EA mov dword ptr [esp+0x20], 0x00
    if (ua >= ub) {  // 005958F2 jb 0x00595903
        c.edx = c.esi + 0x4u;  // 005958F4 lea edx, [esi+0x04]
        Push(c, c.edx);  // 005958F7 push edx
        c.eax = c.esi + 0x1u;  // 005958F8 lea eax, [esi+0x01]
        Push(c, c.eax);  // 005958FB push eax
        c.ecx = c.edi;  // 005958FC mov ecx, edi
        CallAt(c, 0x0045C2E0, 0x00595903);  // 005958FE call 0x0045C2E0
    }
    c.ecx = R32(c.edi);  // 00595903 mov ecx, [edi]
    c.ecx = c.ecx + c.esi * 4;  // 00595905 lea ecx, [ecx+esi*4]
    Push(c, c.ebx);  // 00595908 push ebx
    CallAt(c, 0x0011D600, 0x0059590E);  // 00595909 call 0x0011D600
    c.ecx = c.esp + 0x10u;  // 0059590E lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 00595912 mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0059591F);  // 0059591A call 0x0011D640
    c.esi = c.esi + 1u;  // 0059591F inc esi
    c.eax = 0u;  // 00595920 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(0x7u)) ? 1u : 0u);  // 00595925 setl al
    if (c.eax != 0) goto loc_005958C1;  // 0059592A jnz 0x005958C1
    c.ebx = 0x4u;  // 0059592C mov ebx, 0x04
    c.esi = 0x2u;  // 00595931 mov esi, 0x02
    goto loc_00595940;  // 00595936 jmp 0x00595940
loc_00595940:
    Push(c, 0x82DDA8u);  // 00595940 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 00595945 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0059594E);  // 00595949 call 0x0011EB50
    c.edi = R32(0x921E54u);  // 0059594E mov edi, [0x00921E54]
    c.eax = R32(c.edi + 0xB14u);  // 00595954 mov eax, [edi+0xB14]
    c.edi = c.edi + 0xB0Cu;  // 0059595A add edi, 0xB0C
    c.ebp = c.esi - 0x1u;  // 00595960 lea ebp, [esi-0x01]
    ua = c.ebp; ub = c.eax;
    W32(c.esp + 0x20u, 0x1u);  // 00595965 mov dword ptr [esp+0x20], 0x01
    if (ua >= ub) {  // 0059596D jb 0x0059597B
        c.edx = c.esi + 0x3u;  // 0059596F lea edx, [esi+0x03]
        Push(c, c.edx);  // 00595972 push edx
        Push(c, c.esi);  // 00595973 push esi
        c.ecx = c.edi;  // 00595974 mov ecx, edi
        CallAt(c, 0x0045C2E0, 0x0059597B);  // 00595976 call 0x0045C2E0
    }
    c.eax = R32(c.edi);  // 0059597B mov eax, [edi]
    Push(c, 0x0u);  // 0059597D push 0x00
    Push(c, 0x0u);  // 0059597F push 0x00
    c.ecx = c.esp + 0x18u;  // 00595981 lea ecx, [esp+0x18]
    c.eax = c.eax + c.ebx;  // 00595985 add eax, ebx
    Push(c, c.ecx);  // 00595987 push ecx
    Push(c, c.eax);  // 00595988 push eax
    CallAt(c, R32(0x9221D0u), 0x0059598F);  // 00595989 call [0x009221D0]
    c.edi = c.eax;  // 0059598F mov edi, eax
    c.esp = c.esp + 0x10u;  // 00595991 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00595994 lea ecx, [esp+0x10]
    W32(c.esp + 0x14u, c.edi);  // 00595998 mov [esp+0x14], edi
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 0059599C mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005959A9);  // 005959A4 call 0x0011D640
    if (c.edi == 0xFFFFFFFFu) goto loc_00595A36;  // 005959AC jz 0x00595A36
    c.edi = R32(0x921E54u);  // 005959B2 mov edi, [0x00921E54]
    c.eax = R32(c.edi + 0x97Cu);  // 005959B8 mov eax, [edi+0x97C]
    c.edi = c.edi + 0x974u;  // 005959BE add edi, 0x974
    if (c.ebp >= c.eax) {  // 005959C6 jb 0x005959D4
        c.edx = c.esi + 0x3u;  // 005959C8 lea edx, [esi+0x03]
        Push(c, c.edx);  // 005959CB push edx
        Push(c, c.esi);  // 005959CC push esi
        c.ecx = c.edi;  // 005959CD mov ecx, edi
        CallAt(c, 0x0045C4A0, 0x005959D4);  // 005959CF call 0x0045C4A0
    }
    c.eax = R32(c.edi);  // 005959D4 mov eax, [edi]
    c.ecx = R32(c.esp + 0x14u);  // 005959D6 mov ecx, [esp+0x14]
    c.eax = c.eax + c.ebx;  // 005959DA add eax, ebx
    c.esi = c.esi + 1u;  // 005959DC inc esi
    c.edx = c.esi - 0x1u;  // 005959DD lea edx, [esi-0x01]
    c.ebx = c.ebx + 0x4u;  // 005959E0 add ebx, 0x04
    ua = c.edx; ub = 0x7u;
    W32(c.eax, c.ecx);  // 005959E6 mov [eax], ecx
    if (int32_t(ua) < int32_t(ub)) goto loc_00595940;  // 005959E8 jl 0x00595940
    c.eax = R32(0x921E54u);  // 005959EE mov eax, [0x00921E54]
    if (c.eax != 0) {  // 005959F5 jz 0x005959FC
        c.eax = c.eax + 0x4u;  // 005959F7 add eax, 0x04
        goto loc_005959FE;  // 005959FA jmp 0x005959FE
    }
    c.eax = 0u;  // 005959FC xor eax, eax
loc_005959FE:
    c.esi = R32(c.eax);  // 005959FE mov esi, [eax]
    Push(c, 0xCu);  // 00595A00 push 0x0C
    CallAt(c, R32(0x922928u), 0x00595A08);  // 00595A02 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00595A08 add esp, 0x04
    if (c.eax != 0) {  // 00595A0D jz 0x00595A21
        W32(c.eax, 0x7F5BA0u);  // 00595A0F mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x595760u);  // 00595A15 mov dword ptr [eax+0x04], 0x595760
        W32(c.eax + 0x8u, c.esi);  // 00595A1C mov [eax+0x08], esi
        goto loc_00595A23;  // 00595A1F jmp 0x00595A23
    }
    c.eax = 0u;  // 00595A21 xor eax, eax
loc_00595A23:
    Push(c, 0x0u);  // 00595A23 push 0x00
    Push(c, c.eax);  // 00595A25 push eax
    Push(c, c.esi);  // 00595A26 push esi
    Push(c, 0x0u);  // 00595A27 push 0x00
    Push(c, 0x0u);  // 00595A29 push 0x00
    Push(c, 0x0u);  // 00595A2B push 0x00
    CallAt(c, R32(0x92216Cu), 0x00595A33);  // 00595A2D call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00595A33 add esp, 0x18
loc_00595A36:
    c.ecx = R32(c.esp + 0x18u);  // 00595A36 mov ecx, [esp+0x18]
    c.edi = Pop(c);  // 00595A3A pop edi
    c.esi = Pop(c);  // 00595A3B pop esi
    c.ebp = Pop(c);  // 00595A3C pop ebp
    c.ebx = Pop(c);  // 00595A3D pop ebx
    W32(c.fs_base, c.ecx);  // 00595A3E mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 00595A45 add esp, 0x14
    return Ret(c);  // 00595A48 ret
}

// BroLvl_liberator_IntroBuzz12Nodes_B (00595938): a piece of BroLvl_liberator_IntroDialogue (+0x2108); the texts targetname; calls ScriptString_FromText, DynArray_ReserveString_PROLOGUE, ScriptString_Release, DynArray_ReserveIntNeg1_PROLOGUE; the script interface's 0x9221D0, 0x922928, 0x92216C; a loop
void BroLvl_liberator_IntroBuzz12Nodes_B(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp;  // 00595938 lea esp, [esp]
loc_00595940:
    Push(c, 0x82DDA8u);  // 00595940 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 00595945 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0059594E);  // 00595949 call 0x0011EB50
    c.edi = R32(0x921E54u);  // 0059594E mov edi, [0x00921E54]
    c.eax = R32(c.edi + 0xB14u);  // 00595954 mov eax, [edi+0xB14]
    c.edi = c.edi + 0xB0Cu;  // 0059595A add edi, 0xB0C
    c.ebp = c.esi - 0x1u;  // 00595960 lea ebp, [esi-0x01]
    ua = c.ebp; ub = c.eax;
    W32(c.esp + 0x20u, 0x1u);  // 00595965 mov dword ptr [esp+0x20], 0x01
    if (ua >= ub) {  // 0059596D jb 0x0059597B
        c.edx = c.esi + 0x3u;  // 0059596F lea edx, [esi+0x03]
        Push(c, c.edx);  // 00595972 push edx
        Push(c, c.esi);  // 00595973 push esi
        c.ecx = c.edi;  // 00595974 mov ecx, edi
        CallAt(c, 0x0045C2E0, 0x0059597B);  // 00595976 call 0x0045C2E0
    }
    c.eax = R32(c.edi);  // 0059597B mov eax, [edi]
    Push(c, 0x0u);  // 0059597D push 0x00
    Push(c, 0x0u);  // 0059597F push 0x00
    c.ecx = c.esp + 0x18u;  // 00595981 lea ecx, [esp+0x18]
    c.eax = c.eax + c.ebx;  // 00595985 add eax, ebx
    Push(c, c.ecx);  // 00595987 push ecx
    Push(c, c.eax);  // 00595988 push eax
    CallAt(c, R32(0x9221D0u), 0x0059598F);  // 00595989 call [0x009221D0]
    c.edi = c.eax;  // 0059598F mov edi, eax
    c.esp = c.esp + 0x10u;  // 00595991 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00595994 lea ecx, [esp+0x10]
    W32(c.esp + 0x14u, c.edi);  // 00595998 mov [esp+0x14], edi
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 0059599C mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005959A9);  // 005959A4 call 0x0011D640
    if (c.edi == 0xFFFFFFFFu) goto loc_00595A36;  // 005959AC jz 0x00595A36
    c.edi = R32(0x921E54u);  // 005959B2 mov edi, [0x00921E54]
    c.eax = R32(c.edi + 0x97Cu);  // 005959B8 mov eax, [edi+0x97C]
    c.edi = c.edi + 0x974u;  // 005959BE add edi, 0x974
    if (c.ebp >= c.eax) {  // 005959C6 jb 0x005959D4
        c.edx = c.esi + 0x3u;  // 005959C8 lea edx, [esi+0x03]
        Push(c, c.edx);  // 005959CB push edx
        Push(c, c.esi);  // 005959CC push esi
        c.ecx = c.edi;  // 005959CD mov ecx, edi
        CallAt(c, 0x0045C4A0, 0x005959D4);  // 005959CF call 0x0045C4A0
    }
    c.eax = R32(c.edi);  // 005959D4 mov eax, [edi]
    c.ecx = R32(c.esp + 0x14u);  // 005959D6 mov ecx, [esp+0x14]
    c.eax = c.eax + c.ebx;  // 005959DA add eax, ebx
    c.esi = c.esi + 1u;  // 005959DC inc esi
    c.edx = c.esi - 0x1u;  // 005959DD lea edx, [esi-0x01]
    c.ebx = c.ebx + 0x4u;  // 005959E0 add ebx, 0x04
    ua = c.edx; ub = 0x7u;
    W32(c.eax, c.ecx);  // 005959E6 mov [eax], ecx
    if (int32_t(ua) < int32_t(ub)) goto loc_00595940;  // 005959E8 jl 0x00595940
    c.eax = R32(0x921E54u);  // 005959EE mov eax, [0x00921E54]
    if (c.eax != 0) {  // 005959F5 jz 0x005959FC
        c.eax = c.eax + 0x4u;  // 005959F7 add eax, 0x04
        goto loc_005959FE;  // 005959FA jmp 0x005959FE
    }
    c.eax = 0u;  // 005959FC xor eax, eax
loc_005959FE:
    c.esi = R32(c.eax);  // 005959FE mov esi, [eax]
    Push(c, 0xCu);  // 00595A00 push 0x0C
    CallAt(c, R32(0x922928u), 0x00595A08);  // 00595A02 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00595A08 add esp, 0x04
    if (c.eax != 0) {  // 00595A0D jz 0x00595A21
        W32(c.eax, 0x7F5BA0u);  // 00595A0F mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x595760u);  // 00595A15 mov dword ptr [eax+0x04], 0x595760
        W32(c.eax + 0x8u, c.esi);  // 00595A1C mov [eax+0x08], esi
        goto loc_00595A23;  // 00595A1F jmp 0x00595A23
    }
    c.eax = 0u;  // 00595A21 xor eax, eax
loc_00595A23:
    Push(c, 0x0u);  // 00595A23 push 0x00
    Push(c, c.eax);  // 00595A25 push eax
    Push(c, c.esi);  // 00595A26 push esi
    Push(c, 0x0u);  // 00595A27 push 0x00
    Push(c, 0x0u);  // 00595A29 push 0x00
    Push(c, 0x0u);  // 00595A2B push 0x00
    CallAt(c, R32(0x92216Cu), 0x00595A33);  // 00595A2D call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00595A33 add esp, 0x18
loc_00595A36:
    c.ecx = R32(c.esp + 0x18u);  // 00595A36 mov ecx, [esp+0x18]
    c.edi = Pop(c);  // 00595A3A pop edi
    c.esi = Pop(c);  // 00595A3B pop esi
    c.ebp = Pop(c);  // 00595A3C pop ebp
    c.ebx = Pop(c);  // 00595A3D pop ebx
    W32(c.fs_base, c.ecx);  // 00595A3E mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 00595A45 add esp, 0x14
    return Ret(c);  // 00595A48 ret
}

// BroLvl_liberator_IntroBuzz6Nodes (00595A50): a piece of BroLvl_liberator_IntroDialogue (+0x2220); the buzz_6_ nodes of BroLvl_liberator_IntroDialogue; the texts buzz_6_, targetname; calls ScrString_AppendInt, DynArray_ReserveString_PROLOGUE, ScriptString_Assign, ScriptString_Release, ScriptString_FromText, DynArray_ReserveIntNeg1_PROLOGUE; the script interface's 0x9221D0, 0x922928, 0x92216C; a loop; an SEH frame
void BroLvl_liberator_IntroBuzz6Nodes(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 00595A50 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00595A56 push 0xFFFFFFFF
    Push(c, 0x34CE9Eu);  // 00595A58 push 0x34CE9E
    Push(c, c.eax);  // 00595A5D push eax
    W32(c.fs_base, c.esp);  // 00595A5E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00595A65 sub esp, 0x08
    Push(c, c.ebx);  // 00595A68 push ebx
    Push(c, c.ebp);  // 00595A69 push ebp
    Push(c, c.esi);  // 00595A6A push esi
    Push(c, c.edi);  // 00595A6B push edi
    c.esi = 0x1u;  // 00595A6C mov esi, 0x01
loc_00595A71:
    Push(c, c.esi);  // 00595A71 push esi
    c.eax = c.esp + 0x14u;  // 00595A72 lea eax, [esp+0x14]
    Push(c, 0x807174u);  // 00595A76 push 0x807174
    Push(c, c.eax);  // 00595A7B push eax
    CallAt(c, 0x0011A7D0, 0x00595A81);  // 00595A7C call 0x0011A7D0
    c.esp = c.esp + 0xCu;  // 00595A81 add esp, 0x0C
    c.ebx = c.eax;  // 00595A84 mov ebx, eax
    c.edi = R32(0x921E54u);  // 00595A86 mov edi, [0x00921E54]
    c.eax = R32(c.edi + 0xB58u);  // 00595A8C mov eax, [edi+0xB58]
    c.edi = c.edi + 0xB50u;  // 00595A92 add edi, 0xB50
    ua = c.esi; ub = c.eax;
    W32(c.esp + 0x20u, 0x0u);  // 00595A9A mov dword ptr [esp+0x20], 0x00
    if (ua >= ub) {  // 00595AA2 jb 0x00595AB3
        c.edx = c.esi + 0x4u;  // 00595AA4 lea edx, [esi+0x04]
        Push(c, c.edx);  // 00595AA7 push edx
        c.eax = c.esi + 0x1u;  // 00595AA8 lea eax, [esi+0x01]
        Push(c, c.eax);  // 00595AAB push eax
        c.ecx = c.edi;  // 00595AAC mov ecx, edi
        CallAt(c, 0x0045C2E0, 0x00595AB3);  // 00595AAE call 0x0045C2E0
    }
    c.ecx = R32(c.edi);  // 00595AB3 mov ecx, [edi]
    c.ecx = c.ecx + c.esi * 4;  // 00595AB5 lea ecx, [ecx+esi*4]
    Push(c, c.ebx);  // 00595AB8 push ebx
    CallAt(c, 0x0011D600, 0x00595ABE);  // 00595AB9 call 0x0011D600
    c.ecx = c.esp + 0x10u;  // 00595ABE lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 00595AC2 mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00595ACF);  // 00595ACA call 0x0011D640
    c.esi = c.esi + 1u;  // 00595ACF inc esi
    c.eax = 0u;  // 00595AD0 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(0x7u)) ? 1u : 0u);  // 00595AD5 setl al
    if (c.eax != 0) goto loc_00595A71;  // 00595ADA jnz 0x00595A71
    c.ebx = 0x4u;  // 00595ADC mov ebx, 0x04
    c.esi = 0x2u;  // 00595AE1 mov esi, 0x02
    goto loc_00595AF0;  // 00595AE6 jmp 0x00595AF0
loc_00595AF0:
    Push(c, 0x82DDA8u);  // 00595AF0 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 00595AF5 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00595AFE);  // 00595AF9 call 0x0011EB50
    c.edi = R32(0x921E54u);  // 00595AFE mov edi, [0x00921E54]
    c.eax = R32(c.edi + 0xB58u);  // 00595B04 mov eax, [edi+0xB58]
    c.edi = c.edi + 0xB50u;  // 00595B0A add edi, 0xB50
    c.ebp = c.esi - 0x1u;  // 00595B10 lea ebp, [esi-0x01]
    ua = c.ebp; ub = c.eax;
    W32(c.esp + 0x20u, 0x1u);  // 00595B15 mov dword ptr [esp+0x20], 0x01
    if (ua >= ub) {  // 00595B1D jb 0x00595B2B
        c.edx = c.esi + 0x3u;  // 00595B1F lea edx, [esi+0x03]
        Push(c, c.edx);  // 00595B22 push edx
        Push(c, c.esi);  // 00595B23 push esi
        c.ecx = c.edi;  // 00595B24 mov ecx, edi
        CallAt(c, 0x0045C2E0, 0x00595B2B);  // 00595B26 call 0x0045C2E0
    }
    c.eax = R32(c.edi);  // 00595B2B mov eax, [edi]
    Push(c, 0x0u);  // 00595B2D push 0x00
    Push(c, 0x0u);  // 00595B2F push 0x00
    c.ecx = c.esp + 0x18u;  // 00595B31 lea ecx, [esp+0x18]
    c.eax = c.eax + c.ebx;  // 00595B35 add eax, ebx
    Push(c, c.ecx);  // 00595B37 push ecx
    Push(c, c.eax);  // 00595B38 push eax
    CallAt(c, R32(0x9221D0u), 0x00595B3F);  // 00595B39 call [0x009221D0]
    c.edi = c.eax;  // 00595B3F mov edi, eax
    c.esp = c.esp + 0x10u;  // 00595B41 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00595B44 lea ecx, [esp+0x10]
    W32(c.esp + 0x14u, c.edi);  // 00595B48 mov [esp+0x14], edi
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 00595B4C mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00595B59);  // 00595B54 call 0x0011D640
    if (c.edi == 0xFFFFFFFFu) goto loc_00595BE6;  // 00595B5C jz 0x00595BE6
    c.edi = R32(0x921E54u);  // 00595B62 mov edi, [0x00921E54]
    c.eax = R32(c.edi + 0x988u);  // 00595B68 mov eax, [edi+0x988]
    c.edi = c.edi + 0x980u;  // 00595B6E add edi, 0x980
    if (c.ebp >= c.eax) {  // 00595B76 jb 0x00595B84
        c.edx = c.esi + 0x3u;  // 00595B78 lea edx, [esi+0x03]
        Push(c, c.edx);  // 00595B7B push edx
        Push(c, c.esi);  // 00595B7C push esi
        c.ecx = c.edi;  // 00595B7D mov ecx, edi
        CallAt(c, 0x0045C4A0, 0x00595B84);  // 00595B7F call 0x0045C4A0
    }
    c.eax = R32(c.edi);  // 00595B84 mov eax, [edi]
    c.ecx = R32(c.esp + 0x14u);  // 00595B86 mov ecx, [esp+0x14]
    c.eax = c.eax + c.ebx;  // 00595B8A add eax, ebx
    c.esi = c.esi + 1u;  // 00595B8C inc esi
    c.edx = c.esi - 0x1u;  // 00595B8D lea edx, [esi-0x01]
    c.ebx = c.ebx + 0x4u;  // 00595B90 add ebx, 0x04
    ua = c.edx; ub = 0x7u;
    W32(c.eax, c.ecx);  // 00595B96 mov [eax], ecx
    if (int32_t(ua) < int32_t(ub)) goto loc_00595AF0;  // 00595B98 jl 0x00595AF0
    c.eax = R32(0x921E54u);  // 00595B9E mov eax, [0x00921E54]
    if (c.eax != 0) {  // 00595BA5 jz 0x00595BAC
        c.eax = c.eax + 0x4u;  // 00595BA7 add eax, 0x04
        goto loc_00595BAE;  // 00595BAA jmp 0x00595BAE
    }
    c.eax = 0u;  // 00595BAC xor eax, eax
loc_00595BAE:
    c.esi = R32(c.eax);  // 00595BAE mov esi, [eax]
    Push(c, 0xCu);  // 00595BB0 push 0x0C
    CallAt(c, R32(0x922928u), 0x00595BB8);  // 00595BB2 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00595BB8 add esp, 0x04
    if (c.eax != 0) {  // 00595BBD jz 0x00595BD1
        W32(c.eax, 0x7F5BA0u);  // 00595BBF mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x595760u);  // 00595BC5 mov dword ptr [eax+0x04], 0x595760
        W32(c.eax + 0x8u, c.esi);  // 00595BCC mov [eax+0x08], esi
        goto loc_00595BD3;  // 00595BCF jmp 0x00595BD3
    }
    c.eax = 0u;  // 00595BD1 xor eax, eax
loc_00595BD3:
    Push(c, 0x0u);  // 00595BD3 push 0x00
    Push(c, c.eax);  // 00595BD5 push eax
    Push(c, c.esi);  // 00595BD6 push esi
    Push(c, 0x0u);  // 00595BD7 push 0x00
    Push(c, 0x0u);  // 00595BD9 push 0x00
    Push(c, 0x0u);  // 00595BDB push 0x00
    CallAt(c, R32(0x92216Cu), 0x00595BE3);  // 00595BDD call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00595BE3 add esp, 0x18
loc_00595BE6:
    c.ecx = R32(c.esp + 0x18u);  // 00595BE6 mov ecx, [esp+0x18]
    c.edi = Pop(c);  // 00595BEA pop edi
    c.esi = Pop(c);  // 00595BEB pop esi
    c.ebp = Pop(c);  // 00595BEC pop ebp
    c.ebx = Pop(c);  // 00595BED pop ebx
    W32(c.fs_base, c.ecx);  // 00595BEE mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 00595BF5 add esp, 0x14
    return Ret(c);  // 00595BF8 ret
}

// BroLvl_liberator_IntroBuzz6Nodes_B (00595AE8): a piece of BroLvl_liberator_IntroDialogue (+0x22B8); the texts targetname; calls ScriptString_FromText, DynArray_ReserveString_PROLOGUE, ScriptString_Release, DynArray_ReserveIntNeg1_PROLOGUE; the script interface's 0x9221D0, 0x922928, 0x92216C; a loop
void BroLvl_liberator_IntroBuzz6Nodes_B(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp;  // 00595AE8 lea esp, [esp]
loc_00595AF0:
    Push(c, 0x82DDA8u);  // 00595AF0 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 00595AF5 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00595AFE);  // 00595AF9 call 0x0011EB50
    c.edi = R32(0x921E54u);  // 00595AFE mov edi, [0x00921E54]
    c.eax = R32(c.edi + 0xB58u);  // 00595B04 mov eax, [edi+0xB58]
    c.edi = c.edi + 0xB50u;  // 00595B0A add edi, 0xB50
    c.ebp = c.esi - 0x1u;  // 00595B10 lea ebp, [esi-0x01]
    ua = c.ebp; ub = c.eax;
    W32(c.esp + 0x20u, 0x1u);  // 00595B15 mov dword ptr [esp+0x20], 0x01
    if (ua >= ub) {  // 00595B1D jb 0x00595B2B
        c.edx = c.esi + 0x3u;  // 00595B1F lea edx, [esi+0x03]
        Push(c, c.edx);  // 00595B22 push edx
        Push(c, c.esi);  // 00595B23 push esi
        c.ecx = c.edi;  // 00595B24 mov ecx, edi
        CallAt(c, 0x0045C2E0, 0x00595B2B);  // 00595B26 call 0x0045C2E0
    }
    c.eax = R32(c.edi);  // 00595B2B mov eax, [edi]
    Push(c, 0x0u);  // 00595B2D push 0x00
    Push(c, 0x0u);  // 00595B2F push 0x00
    c.ecx = c.esp + 0x18u;  // 00595B31 lea ecx, [esp+0x18]
    c.eax = c.eax + c.ebx;  // 00595B35 add eax, ebx
    Push(c, c.ecx);  // 00595B37 push ecx
    Push(c, c.eax);  // 00595B38 push eax
    CallAt(c, R32(0x9221D0u), 0x00595B3F);  // 00595B39 call [0x009221D0]
    c.edi = c.eax;  // 00595B3F mov edi, eax
    c.esp = c.esp + 0x10u;  // 00595B41 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00595B44 lea ecx, [esp+0x10]
    W32(c.esp + 0x14u, c.edi);  // 00595B48 mov [esp+0x14], edi
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 00595B4C mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00595B59);  // 00595B54 call 0x0011D640
    if (c.edi == 0xFFFFFFFFu) goto loc_00595BE6;  // 00595B5C jz 0x00595BE6
    c.edi = R32(0x921E54u);  // 00595B62 mov edi, [0x00921E54]
    c.eax = R32(c.edi + 0x988u);  // 00595B68 mov eax, [edi+0x988]
    c.edi = c.edi + 0x980u;  // 00595B6E add edi, 0x980
    if (c.ebp >= c.eax) {  // 00595B76 jb 0x00595B84
        c.edx = c.esi + 0x3u;  // 00595B78 lea edx, [esi+0x03]
        Push(c, c.edx);  // 00595B7B push edx
        Push(c, c.esi);  // 00595B7C push esi
        c.ecx = c.edi;  // 00595B7D mov ecx, edi
        CallAt(c, 0x0045C4A0, 0x00595B84);  // 00595B7F call 0x0045C4A0
    }
    c.eax = R32(c.edi);  // 00595B84 mov eax, [edi]
    c.ecx = R32(c.esp + 0x14u);  // 00595B86 mov ecx, [esp+0x14]
    c.eax = c.eax + c.ebx;  // 00595B8A add eax, ebx
    c.esi = c.esi + 1u;  // 00595B8C inc esi
    c.edx = c.esi - 0x1u;  // 00595B8D lea edx, [esi-0x01]
    c.ebx = c.ebx + 0x4u;  // 00595B90 add ebx, 0x04
    ua = c.edx; ub = 0x7u;
    W32(c.eax, c.ecx);  // 00595B96 mov [eax], ecx
    if (int32_t(ua) < int32_t(ub)) goto loc_00595AF0;  // 00595B98 jl 0x00595AF0
    c.eax = R32(0x921E54u);  // 00595B9E mov eax, [0x00921E54]
    if (c.eax != 0) {  // 00595BA5 jz 0x00595BAC
        c.eax = c.eax + 0x4u;  // 00595BA7 add eax, 0x04
        goto loc_00595BAE;  // 00595BAA jmp 0x00595BAE
    }
    c.eax = 0u;  // 00595BAC xor eax, eax
loc_00595BAE:
    c.esi = R32(c.eax);  // 00595BAE mov esi, [eax]
    Push(c, 0xCu);  // 00595BB0 push 0x0C
    CallAt(c, R32(0x922928u), 0x00595BB8);  // 00595BB2 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00595BB8 add esp, 0x04
    if (c.eax != 0) {  // 00595BBD jz 0x00595BD1
        W32(c.eax, 0x7F5BA0u);  // 00595BBF mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x595760u);  // 00595BC5 mov dword ptr [eax+0x04], 0x595760
        W32(c.eax + 0x8u, c.esi);  // 00595BCC mov [eax+0x08], esi
        goto loc_00595BD3;  // 00595BCF jmp 0x00595BD3
    }
    c.eax = 0u;  // 00595BD1 xor eax, eax
loc_00595BD3:
    Push(c, 0x0u);  // 00595BD3 push 0x00
    Push(c, c.eax);  // 00595BD5 push eax
    Push(c, c.esi);  // 00595BD6 push esi
    Push(c, 0x0u);  // 00595BD7 push 0x00
    Push(c, 0x0u);  // 00595BD9 push 0x00
    Push(c, 0x0u);  // 00595BDB push 0x00
    CallAt(c, R32(0x92216Cu), 0x00595BE3);  // 00595BDD call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00595BE3 add esp, 0x18
loc_00595BE6:
    c.ecx = R32(c.esp + 0x18u);  // 00595BE6 mov ecx, [esp+0x18]
    c.edi = Pop(c);  // 00595BEA pop edi
    c.esi = Pop(c);  // 00595BEB pop esi
    c.ebp = Pop(c);  // 00595BEC pop ebp
    c.ebx = Pop(c);  // 00595BED pop ebx
    W32(c.fs_base, c.ecx);  // 00595BEE mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 00595BF5 add esp, 0x14
    return Ret(c);  // 00595BF8 ret
}

// BroLvl_liberator_SetupFlightDirections (00599300): the texts direction_12_lo_noreturn_, direction_12_hi_noreturn_, targetname; calls ScrString_AppendInt, DynArray_ReserveString_PROLOGUE, ScriptString_Assign, ScriptString_Release, ScriptString_FromText, DynArray_ReserveIntNeg1_PROLOGUE; the script interface's 0x922928, 0x92216C, 0x9221D0; a loop; an SEH frame
void BroLvl_liberator_SetupFlightDirections(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 00599300 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00599306 push 0xFFFFFFFF
    Push(c, 0x34CF5Au);  // 00599308 push 0x34CF5A
    Push(c, c.eax);  // 0059930D push eax
    c.eax = R32(0x921E54u);  // 0059930E mov eax, [0x00921E54]
    W32(c.fs_base, c.esp);  // 00599313 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0059931A sub esp, 0x0C
    if (c.eax != 0) {  // 0059931F jz 0x00599326
        c.eax = c.eax + 0x4u;  // 00599321 add eax, 0x04
        goto loc_00599328;  // 00599324 jmp 0x00599328
    }
    c.eax = 0u;  // 00599326 xor eax, eax
loc_00599328:
    Push(c, c.ebx);  // 00599328 push ebx
    Push(c, c.ebp);  // 00599329 push ebp
    Push(c, c.esi);  // 0059932A push esi
    c.esi = R32(c.eax);  // 0059932B mov esi, [eax]
    Push(c, c.edi);  // 0059932D push edi
    Push(c, 0xCu);  // 0059932E push 0x0C
    CallAt(c, R32(0x922928u), 0x00599336);  // 00599330 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00599336 add esp, 0x04
    if (c.eax != 0) {  // 0059933B jz 0x0059934F
        W32(c.eax, 0x7F5BA0u);  // 0059933D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5958A0u);  // 00599343 mov dword ptr [eax+0x04], 0x5958A0
        W32(c.eax + 0x8u, c.esi);  // 0059934A mov [eax+0x08], esi
        goto loc_00599351;  // 0059934D jmp 0x00599351
    }
    c.eax = 0u;  // 0059934F xor eax, eax
loc_00599351:
    Push(c, 0x0u);  // 00599351 push 0x00
    Push(c, c.eax);  // 00599353 push eax
    Push(c, c.esi);  // 00599354 push esi
    Push(c, 0x0u);  // 00599355 push 0x00
    Push(c, 0x0u);  // 00599357 push 0x00
    Push(c, 0x0u);  // 00599359 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00599361);  // 0059935B call [0x0092216C]
    c.eax = R32(0x921E54u);  // 00599361 mov eax, [0x00921E54]
    c.esp = c.esp + 0x18u;  // 00599366 add esp, 0x18
    if (c.eax != 0) {  // 0059936B jz 0x00599372
        c.eax = c.eax + 0x4u;  // 0059936D add eax, 0x04
        goto loc_00599374;  // 00599370 jmp 0x00599374
    }
    c.eax = 0u;  // 00599372 xor eax, eax
loc_00599374:
    c.esi = R32(c.eax);  // 00599374 mov esi, [eax]
    Push(c, 0xCu);  // 00599376 push 0x0C
    CallAt(c, R32(0x922928u), 0x0059937E);  // 00599378 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0059937E add esp, 0x04
    if (c.eax != 0) {  // 00599383 jz 0x00599397
        W32(c.eax, 0x7F5BA0u);  // 00599385 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x595A50u);  // 0059938B mov dword ptr [eax+0x04], 0x595A50
        W32(c.eax + 0x8u, c.esi);  // 00599392 mov [eax+0x08], esi
        goto loc_00599399;  // 00599395 jmp 0x00599399
    }
    c.eax = 0u;  // 00599397 xor eax, eax
loc_00599399:
    Push(c, 0x0u);  // 00599399 push 0x00
    Push(c, c.eax);  // 0059939B push eax
    Push(c, c.esi);  // 0059939C push esi
    Push(c, 0x0u);  // 0059939D push 0x00
    Push(c, 0x0u);  // 0059939F push 0x00
    Push(c, 0x0u);  // 005993A1 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005993A9);  // 005993A3 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005993A9 add esp, 0x18
    c.esi = 0x1u;  // 005993AC mov esi, 0x01
loc_005993B1:
    Push(c, c.esi);  // 005993B1 push esi
    c.eax = c.esp + 0x18u;  // 005993B2 lea eax, [esp+0x18]
    Push(c, 0x8074E4u);  // 005993B6 push 0x8074E4
    Push(c, c.eax);  // 005993BB push eax
    CallAt(c, 0x0011A7D0, 0x005993C1);  // 005993BC call 0x0011A7D0
    c.esp = c.esp + 0xCu;  // 005993C1 add esp, 0x0C
    c.ebx = c.eax;  // 005993C4 mov ebx, eax
    c.edi = R32(0x921E54u);  // 005993C6 mov edi, [0x00921E54]
    c.eax = R32(c.edi + 0xCE4u);  // 005993CC mov eax, [edi+0xCE4]
    c.edi = c.edi + 0xCDCu;  // 005993D2 add edi, 0xCDC
    ua = c.esi; ub = c.eax;
    W32(c.esp + 0x24u, 0x0u);  // 005993DA mov dword ptr [esp+0x24], 0x00
    if (ua >= ub) {  // 005993E2 jb 0x005993F3
        c.edx = c.esi + 0x4u;  // 005993E4 lea edx, [esi+0x04]
        Push(c, c.edx);  // 005993E7 push edx
        c.eax = c.esi + 0x1u;  // 005993E8 lea eax, [esi+0x01]
        Push(c, c.eax);  // 005993EB push eax
        c.ecx = c.edi;  // 005993EC mov ecx, edi
        CallAt(c, 0x0045C2E0, 0x005993F3);  // 005993EE call 0x0045C2E0
    }
    c.ecx = R32(c.edi);  // 005993F3 mov ecx, [edi]
    c.ecx = c.ecx + c.esi * 4;  // 005993F5 lea ecx, [ecx+esi*4]
    Push(c, c.ebx);  // 005993F8 push ebx
    CallAt(c, 0x0011D600, 0x005993FE);  // 005993F9 call 0x0011D600
    c.ecx = c.esp + 0x14u;  // 005993FE lea ecx, [esp+0x14]
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 00599402 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0059940F);  // 0059940A call 0x0011D640
    Push(c, c.esi);  // 0059940F push esi
    c.edx = c.esp + 0x1Cu;  // 00599410 lea edx, [esp+0x1C]
    Push(c, 0x8074C8u);  // 00599414 push 0x8074C8
    Push(c, c.edx);  // 00599419 push edx
    CallAt(c, 0x0011A7D0, 0x0059941F);  // 0059941A call 0x0011A7D0
    c.esp = c.esp + 0xCu;  // 0059941F add esp, 0x0C
    c.ebp = c.eax;  // 00599422 mov ebp, eax
    c.ebx = R32(0x921E54u);  // 00599424 mov ebx, [0x00921E54]
    c.eax = R32(c.ebx + 0xCE4u);  // 0059942A mov eax, [ebx+0xCE4]
    c.ebx = c.ebx + 0xCDCu;  // 00599430 add ebx, 0xCDC
    c.edi = c.esi + 0xAu;  // 00599436 lea edi, [esi+0x0A]
    ua = c.edi; ub = c.eax;
    W32(c.esp + 0x24u, 0x1u);  // 0059943B mov dword ptr [esp+0x24], 0x01
    if (ua >= ub) {  // 00599443 jb 0x00599454
        c.ecx = c.edi + 0x4u;  // 00599445 lea ecx, [edi+0x04]
        Push(c, c.ecx);  // 00599448 push ecx
        c.edx = c.edi + 0x1u;  // 00599449 lea edx, [edi+0x01]
        Push(c, c.edx);  // 0059944C push edx
        c.ecx = c.ebx;  // 0059944D mov ecx, ebx
        CallAt(c, 0x0045C2E0, 0x00599454);  // 0059944F call 0x0045C2E0
    }
    c.eax = R32(c.ebx);  // 00599454 mov eax, [ebx]
    c.ecx = c.eax + c.edi * 4;  // 00599456 lea ecx, [eax+edi*4]
    Push(c, c.ebp);  // 00599459 push ebp
    CallAt(c, 0x0011D600, 0x0059945F);  // 0059945A call 0x0011D600
    c.ecx = c.esp + 0x18u;  // 0059945F lea ecx, [esp+0x18]
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 00599463 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00599470);  // 0059946B call 0x0011D640
    c.esi = c.esi + 1u;  // 00599470 inc esi
    c.eax = 0u;  // 00599471 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(0xBu)) ? 1u : 0u);  // 00599476 setl al
    if (c.eax != 0) goto loc_005993B1;  // 0059947B jnz 0x005993B1
    c.ecx = R32(0x921E54u);  // 00599481 mov ecx, [0x00921E54]
    c.eax = R32(c.ecx + 0xCE4u);  // 00599487 mov eax, [ecx+0xCE4]
    c.edx = 0u;  // 0059948D xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) > int32_t(0x1u)) ? 1u : 0u);  // 00599492 setnle dl
    c.eax = c.edx;  // 00599495 mov eax, edx
    if (c.eax == 0) goto loc_00599564;  // 00599499 jz 0x00599564
    c.ebx = 0x4u;  // 0059949F mov ebx, 0x04
    c.esi = 0x2u;  // 005994A4 mov esi, 0x02
    c.esp = c.esp;  // 005994A9 lea esp, [esp]
loc_005994B0:
    Push(c, 0x82DDA8u);  // 005994B0 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 005994B5 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005994BE);  // 005994B9 call 0x0011EB50
    c.edi = R32(0x921E54u);  // 005994BE mov edi, [0x00921E54]
    c.eax = R32(c.edi + 0xCE4u);  // 005994C4 mov eax, [edi+0xCE4]
    c.edi = c.edi + 0xCDCu;  // 005994CA add edi, 0xCDC
    c.ebp = c.esi - 0x1u;  // 005994D0 lea ebp, [esi-0x01]
    ua = c.ebp; ub = c.eax;
    W32(c.esp + 0x24u, 0x2u);  // 005994D5 mov dword ptr [esp+0x24], 0x02
    if (ua >= ub) {  // 005994DD jb 0x005994EB
        c.eax = c.esi + 0x3u;  // 005994DF lea eax, [esi+0x03]
        Push(c, c.eax);  // 005994E2 push eax
        Push(c, c.esi);  // 005994E3 push esi
        c.ecx = c.edi;  // 005994E4 mov ecx, edi
        CallAt(c, 0x0045C2E0, 0x005994EB);  // 005994E6 call 0x0045C2E0
    }
    c.eax = R32(c.edi);  // 005994EB mov eax, [edi]
    Push(c, 0x0u);  // 005994ED push 0x00
    Push(c, 0x0u);  // 005994EF push 0x00
    c.ecx = c.esp + 0x18u;  // 005994F1 lea ecx, [esp+0x18]
    c.eax = c.eax + c.ebx;  // 005994F5 add eax, ebx
    Push(c, c.ecx);  // 005994F7 push ecx
    Push(c, c.eax);  // 005994F8 push eax
    CallAt(c, R32(0x9221D0u), 0x005994FF);  // 005994F9 call [0x009221D0]
    c.edi = c.eax;  // 005994FF mov edi, eax
    c.esp = c.esp + 0x10u;  // 00599501 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00599504 lea ecx, [esp+0x10]
    W32(c.esp + 0x18u, c.edi);  // 00599508 mov [esp+0x18], edi
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0059950C mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00599519);  // 00599514 call 0x0011D640
    if (c.edi == 0xFFFFFFFFu) goto loc_00599564;  // 0059951C jz 0x00599564
    c.edi = R32(0x921E54u);  // 0059951E mov edi, [0x00921E54]
    c.eax = R32(c.edi + 0x9E4u);  // 00599524 mov eax, [edi+0x9E4]
    c.edi = c.edi + 0x9DCu;  // 0059952A add edi, 0x9DC
    if (c.ebp >= c.eax) {  // 00599532 jb 0x00599540
        c.edx = c.esi + 0x3u;  // 00599534 lea edx, [esi+0x03]
        Push(c, c.edx);  // 00599537 push edx
        Push(c, c.esi);  // 00599538 push esi
        c.ecx = c.edi;  // 00599539 mov ecx, edi
        CallAt(c, 0x0045C4A0, 0x00599540);  // 0059953B call 0x0045C4A0
    }
    c.eax = R32(c.edi);  // 00599540 mov eax, [edi]
    c.ecx = R32(c.esp + 0x18u);  // 00599542 mov ecx, [esp+0x18]
    c.eax = c.eax + c.ebx;  // 00599546 add eax, ebx
    W32(c.eax, c.ecx);  // 00599548 mov [eax], ecx
    c.eax = R32(0x921E54u);  // 0059954A mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0xCE4u);  // 0059954F mov ecx, [eax+0xCE4]
    c.esi = c.esi + 1u;  // 00599555 inc esi
    c.edx = c.esi - 0x1u;  // 00599556 lea edx, [esi-0x01]
    c.ebx = c.ebx + 0x4u;  // 00599559 add ebx, 0x04
    if (int32_t(c.edx) < int32_t(c.ecx)) goto loc_005994B0;  // 0059955E jl 0x005994B0
loc_00599564:
    c.ecx = R32(c.esp + 0x1Cu);  // 00599564 mov ecx, [esp+0x1C]
    c.edi = Pop(c);  // 00599568 pop edi
    c.esi = Pop(c);  // 00599569 pop esi
    c.ebp = Pop(c);  // 0059956A pop ebp
    c.ebx = Pop(c);  // 0059956B pop ebx
    W32(c.fs_base, c.ecx);  // 0059956C mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x18u;  // 00599573 add esp, 0x18
    return Ret(c);  // 00599576 ret
}

// BroLvl_liberator_InvisibleTurret (00599830): the invisible_turret of the bomber set up (BroLvl_liberator_BomberDamageZone...); the texts invisible_turret; calls ScriptString_FromText, ScrHandle_GetString2B28, ScriptString_Assign, ScriptString_Release, BroLvl_liberator_BomberDamageZones; the script interface's 0x9221C4; an SEH frame
void BroLvl_liberator_InvisibleTurret(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00599830 push 0xFFFFFFFF
    Push(c, 0x34CF74u);  // 00599832 push 0x34CF74
    c.eax = R32(c.fs_base);  // 00599837 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0059983D push eax
    W32(c.fs_base, c.esp);  // 0059983E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00599845 sub esp, 0x0C
    Push(c, 0x807500u);  // 00599848 push 0x807500
    c.ecx = c.esp + 0x4u;  // 0059984D lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x00599856);  // 00599851 call 0x0011EB50
    Push(c, 0x0u);  // 00599856 push 0x00
    Push(c, 0x0u);  // 00599858 push 0x00
    Push(c, 0x0u);  // 0059985A push 0x00
    c.eax = c.esp + 0xCu;  // 0059985C lea eax, [esp+0x0C]
    Push(c, 0xD786B4Cu);  // 00599860 push 0xD786B4C
    Push(c, c.eax);  // 00599865 push eax
    W32(c.esp + 0x28u, 0x0u);  // 00599866 mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x9221C4u), 0x00599874);  // 0059986E call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00599874 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 00599877 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0059987B push ecx
    c.ecx = c.esp + 0x8u;  // 0059987C lea ecx, [esp+0x08]
    W32(c.esp + 0x8u, c.eax);  // 00599880 mov [esp+0x08], eax
    CallAt(c, 0x00119DE0, 0x00599889);  // 00599884 call 0x00119DE0
    c.ecx = R32(0x921E54u);  // 00599889 mov ecx, [0x00921E54]
    Push(c, c.eax);  // 0059988F push eax
    c.ecx = c.ecx + 0x88Cu;  // 00599890 add ecx, 0x88C
    W8(c.esp + 0x18u, uint8_t(0x1u));  // 00599896 mov byte ptr [esp+0x18], 0x01
    CallAt(c, 0x0011D600, 0x005998A0);  // 0059989B call 0x0011D600
    c.ecx = c.esp + 0x8u;  // 005998A0 lea ecx, [esp+0x08]
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 005998A4 mov byte ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D640, 0x005998AE);  // 005998A9 call 0x0011D640
    c.ecx = c.esp;  // 005998AE lea ecx, [esp]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 005998B1 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005998BE);  // 005998B9 call 0x0011D640
    CallAt(c, 0x00595C00, 0x005998C3);  // 005998BE call 0x00595C00
    c.ecx = R32(c.esp + 0xCu);  // 005998C3 mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 005998C7 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x18u;  // 005998CE add esp, 0x18
    return Ret(c);  // 005998D1 ret
}

// BroLvl_liberator_ThreadImport59A8D0 (0059A8D0): a thread import; calls Scr_AddThreadImport
void BroLvl_liberator_ThreadImport59A8D0(X86Context& c) {
    c.eax = R32(0x921E54u);  // 0059A8D0 mov eax, [0x00921E54]
    Push(c, c.ecx);  // 0059A8D5 push ecx
    W8(c.eax + 0xA8Cu, uint8_t(0x0u));  // 0059A8D6 mov byte ptr [eax+0xA8C], 0x00
    c.ecx = R32(0x921E54u);  // 0059A8DD mov ecx, [0x00921E54]
    c.edx = R32(c.ecx + 0x4u);  // 0059A8E3 mov edx, [ecx+0x04]
    c.eax = c.esp;  // 0059A8E6 mov eax, esp
    Push(c, 0x5982A0u);  // 0059A8E8 push 0x5982A0
    Push(c, 0x0u);  // 0059A8ED push 0x00
    Push(c, 0x0u);  // 0059A8EF push 0x00
    Push(c, 0x0u);  // 0059A8F1 push 0x00
    Push(c, 0x0u);  // 0059A8F3 push 0x00
    W32(c.eax, c.edx);  // 0059A8F5 mov [eax], edx
    CallAt(c, 0x0011A910, 0x0059A8FC);  // 0059A8F7 call 0x0011A910
    c.eax = R32(0x921E54u);  // 0059A8FC mov eax, [0x00921E54]
    c.esp = c.esp + 0x18u;  // 0059A901 add esp, 0x18
    if (c.eax != 0) {  // 0059A906 jz 0x0059A90D
        c.eax = c.eax + 0x4u;  // 0059A908 add eax, 0x04
        goto loc_0059A90F;  // 0059A90B jmp 0x0059A90F
    }
    c.eax = 0u;  // 0059A90D xor eax, eax
loc_0059A90F:
    c.eax = R32(c.eax);  // 0059A90F mov eax, [eax]
    Push(c, c.ecx);  // 0059A911 push ecx
    c.ecx = c.esp;  // 0059A912 mov ecx, esp
    Push(c, 0x5985D0u);  // 0059A914 push 0x5985D0
    Push(c, 0x0u);  // 0059A919 push 0x00
    Push(c, 0x0u);  // 0059A91B push 0x00
    Push(c, 0x0u);  // 0059A91D push 0x00
    Push(c, 0x0u);  // 0059A91F push 0x00
    W32(c.ecx, c.eax);  // 0059A921 mov [ecx], eax
    CallAt(c, 0x0011A910, 0x0059A928);  // 0059A923 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0059A928 add esp, 0x18
    return Ret(c);  // 0059A92B ret
}

// BroLvl_liberator_BombImpacts_Directions (0059C120): a piece of BroLvl_liberator_BombImpacts (+0xD90); BroLvl_liberator_SetupFlightDirections; calls BroLvl_liberator_SetupFlightDirections; no return of its own (runs on or jumps on)
void BroLvl_liberator_BombImpacts_Directions(X86Context& c) {
    c.eax = R32(0x921E54u);  // 0059C120 mov eax, [0x00921E54]
    W32(c.eax + 0x900u, 0x0u);  // 0059C125 mov dword ptr [eax+0x900], 0x00
    return Jump(c, 0x00599300);  // 0059C12F jmp 0x00599300
}

// BroLvl_liberator_BombTargetDamaged (0059C580): the texts target onfire, returning, script_origin, impact_bomb_ground,  DAMAGED, impact_bomb_sm_hit; calls ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, ScrCall_SendGameMessageBoldCStr_LIBEATOR, ScriptString_FromText, ScriptString_Release, ScrField_0035AAF3_IsDefined_LIBEATOR, ScrField_0035AAF3_LIBEATOR, Scr_StartThread_ent_ent_vec_LIBEATOR, ScrHandle_GetString2B50, FUN_005b48d0, Scr_AddThreadImport; the script interface's 0x9222F0, 0x9221DC, 0x922928, 0x92216C; an SEH frame
void BroLvl_liberator_BombTargetDamaged(X86Context& c) {
    c.eax = R32(c.fs_base);  // 0059C580 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0059C586 push 0xFFFFFFFF
    Push(c, 0x34D0E2u);  // 0059C588 push 0x34D0E2
    Push(c, c.eax);  // 0059C58D push eax
    W32(c.fs_base, c.esp);  // 0059C58E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0059C595 sub esp, 0x0C
    Push(c, c.esi);  // 0059C598 push esi
    Push(c, c.edi);  // 0059C599 push edi
    c.edi = R32(c.esp + 0x28u);  // 0059C59A mov edi, [esp+0x28]
    Push(c, c.edi);  // 0059C59E push edi
    CallAt(c, 0x0011DB20, 0x0059C5A4);  // 0059C59F call 0x0011DB20
    c.esi = c.eax;  // 0059C5A4 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0059C5A6 add esp, 0x04
    if (c.esi == 0) {  // 0059C5AB jnz 0x0059C5B2
        c.esi = 0x922E94u;  // 0059C5AD mov esi, 0x922E94
    }
    Push(c, 0xD8D2AA25u);  // 0059C5B2 push 0xD8D2AA25
    c.ecx = c.esi;  // 0059C5B7 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0059C5BE);  // 0059C5B9 call 0x0011DB70
    if (c.eax == 0) {  // 0059C5C0 jnz 0x0059C5DC
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0059C5C2 mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x10u, uint8_t((c.eax & 0xFF)));  // 0059C5C7 mov byte ptr [esp+0x10], al
        c.ecx = R32(c.esp + 0x10u);  // 0059C5CB mov ecx, [esp+0x10]
        Push(c, c.ecx);  // 0059C5CF push ecx
        Push(c, 0xD8D2AA25u);  // 0059C5D0 push 0xD8D2AA25
        c.ecx = c.esi;  // 0059C5D5 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0059C5DC);  // 0059C5D7 call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) == 0x0u) goto loc_0059C6BE;  // 0059C5DF jz 0x0059C6BE
    c.edx = R32(0x921E54u);  // 0059C5E5 mov edx, [0x00921E54]
    SetLow8(c.eax, uint32_t(R8(c.edx + 0xB68u)));  // 0059C5EB mov al, byte ptr [edx+0xB68]
    if ((c.eax & 0xFF) != 0) {  // 0059C5F3 jz 0x0059C602
        Push(c, 0x8075FCu);  // 0059C5F5 push 0x8075FC
        CallAt(c, 0x005B45B0, 0x0059C5FF);  // 0059C5FA call 0x005B45B0
        c.esp = c.esp + 0x4u;  // 0059C5FF add esp, 0x04
    }
    Push(c, 0x83AB88u);  // 0059C602 push 0x83AB88
    c.ecx = c.esp + 0x2Cu;  // 0059C607 lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x0059C610);  // 0059C60B call 0x0011EB50
    Push(c, 0x0u);  // 0059C610 push 0x00
    c.eax = c.esp + 0x30u;  // 0059C612 lea eax, [esp+0x30]
    Push(c, c.eax);  // 0059C616 push eax
    c.ecx = c.esp + 0x30u;  // 0059C617 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0059C61B push ecx
    W32(c.esp + 0x28u, 0x0u);  // 0059C61C mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x9222F0u), 0x0059C62A);  // 0059C624 call [0x009222F0]
    c.edi = c.edi | 0xFFFFFFFFu;  // 0059C62A or edi, 0xFFFFFFFF
    c.esp = c.esp + 0xCu;  // 0059C62D add esp, 0x0C
    c.ecx = c.esp + 0x28u;  // 0059C630 lea ecx, [esp+0x28]
    c.esi = c.eax;  // 0059C634 mov esi, eax
    W32(c.esp + 0x1Cu, c.edi);  // 0059C636 mov [esp+0x1C], edi
    CallAt(c, 0x0011D640, 0x0059C63F);  // 0059C63A call 0x0011D640
    Push(c, 0x8075DCu);  // 0059C63F push 0x8075DC
    c.ecx = c.esp + 0x2Cu;  // 0059C644 lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x0059C64D);  // 0059C648 call 0x0011EB50
    Push(c, 0x0u);  // 0059C64D push 0x00
    Push(c, 0x0u);  // 0059C64F push 0x00
    Push(c, 0x0u);  // 0059C651 push 0x00
    c.edx = c.esp + 0x34u;  // 0059C653 lea edx, [esp+0x34]
    Push(c, c.edx);  // 0059C657 push edx
    Push(c, c.esi);  // 0059C658 push esi
    W32(c.esp + 0x30u, 0x1u);  // 0059C659 mov dword ptr [esp+0x30], 0x01
    CallAt(c, R32(0x9221DCu), 0x0059C667);  // 0059C661 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0059C667 add esp, 0x14
    c.ecx = c.esp + 0x28u;  // 0059C66A lea ecx, [esp+0x28]
    W32(c.esp + 0x1Cu, c.edi);  // 0059C66E mov [esp+0x1C], edi
    CallAt(c, 0x0011D640, 0x0059C677);  // 0059C672 call 0x0011D640
    Push(c, 0xCu);  // 0059C677 push 0x0C
    CallAt(c, R32(0x922928u), 0x0059C67F);  // 0059C679 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0059C67F add esp, 0x04
    if (c.eax != 0) {  // 0059C684 jz 0x0059C698
        W32(c.eax, 0x7F5BA0u);  // 0059C686 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x569CC0u);  // 0059C68C mov dword ptr [eax+0x04], 0x569CC0
        W32(c.eax + 0x8u, c.esi);  // 0059C693 mov [eax+0x08], esi
        goto loc_0059C69A;  // 0059C696 jmp 0x0059C69A
    }
    c.eax = 0u;  // 0059C698 xor eax, eax
loc_0059C69A:
    Push(c, 0x0u);  // 0059C69A push 0x00
    Push(c, c.eax);  // 0059C69C push eax
    Push(c, c.esi);  // 0059C69D push esi
    Push(c, 0x0u);  // 0059C69E push 0x00
    Push(c, 0x0u);  // 0059C6A0 push 0x00
    Push(c, 0x0u);  // 0059C6A2 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0059C6AA);  // 0059C6A4 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0059C6AA add esp, 0x18
    c.ecx = R32(c.esp + 0x14u);  // 0059C6AD mov ecx, [esp+0x14]
    W32(c.fs_base, c.ecx);  // 0059C6B1 mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 0059C6B8 pop edi
    c.esi = Pop(c);  // 0059C6B9 pop esi
    c.esp = c.esp + 0x18u;  // 0059C6BA add esp, 0x18
    return Ret(c);  // 0059C6BD ret
loc_0059C6BE:
    Push(c, c.ecx);  // 0059C6BE push ecx
    c.eax = c.esp;  // 0059C6BF mov eax, esp
    c.esi = c.esp + 0xFu;  // 0059C6C1 lea esi, [esp+0x0F]
    W32(c.esp + 0x14u, c.esp);  // 0059C6C5 mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 0059C6C9 mov [eax], edi
    CallAt(c, 0x0056A850, 0x0059C6D0);  // 0059C6CB call 0x0056A850
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0059C6D0 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0059C6D2 add esp, 0x04
    if ((c.ecx & 0xFF) == 0) {  // 0059C6D7 jnz 0x0059C6F0
        Push(c, c.ecx);  // 0059C6D9 push ecx
        c.eax = c.esp;  // 0059C6DA mov eax, esp
        W32(c.esp + 0x14u, c.esp);  // 0059C6DC mov [esp+0x14], esp
        W32(c.eax, c.edi);  // 0059C6E0 mov [eax], edi
        CallAt(c, 0x0056A810, 0x0059C6E7);  // 0059C6E2 call 0x0056A810
        c.esp = c.esp + 0x4u;  // 0059C6E7 add esp, 0x04
        W32(c.eax, 0x0u);  // 0059C6EA mov dword ptr [eax], 0x00
    }
    Push(c, c.edi);  // 0059C6F0 push edi
    CallAt(c, 0x0011DB20, 0x0059C6F6);  // 0059C6F1 call 0x0011DB20
    c.esi = c.eax;  // 0059C6F6 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0059C6F8 add esp, 0x04
    if (c.esi == 0) {  // 0059C6FD jnz 0x0059C704
        c.esi = 0x922E94u;  // 0059C6FF mov esi, 0x922E94
    }
    Push(c, 0x35AAF3u);  // 0059C704 push 0x35AAF3
    c.ecx = c.esi;  // 0059C709 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0059C710);  // 0059C70B call 0x0011DB70
    if (c.eax == 0) {  // 0059C712 jnz 0x0059C726
        c.eax = R32(0x922EC0u);  // 0059C714 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0059C719 push eax
        Push(c, 0x35AAF3u);  // 0059C71A push 0x35AAF3
        c.ecx = c.esi;  // 0059C71F mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0059C726);  // 0059C721 call 0x0011EA10
    }
    if (R32(c.eax) != 0x1u) goto loc_0059C776;  // 0059C729 jnz 0x0059C776
    c.eax = R32(0x921E54u);  // 0059C72B mov eax, [0x00921E54]
    if (c.eax != 0) {  // 0059C732 jz 0x0059C739
        c.eax = c.eax + 0x4u;  // 0059C734 add eax, 0x04
        goto loc_0059C73B;  // 0059C737 jmp 0x0059C73B
    }
    c.eax = 0u;  // 0059C739 xor eax, eax
loc_0059C73B:
    c.eax = R32(c.eax);  // 0059C73B mov eax, [eax]
    c.ecx = c.esp + 0x2Cu;  // 0059C73D lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0059C741 push ecx
    c.edx = c.esp + 0x2Cu;  // 0059C742 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0059C746 push edx
    Push(c, c.ecx);  // 0059C747 push ecx
    c.ecx = c.esp;  // 0059C748 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0059C74A mov [esp+0x1C], esp
    Push(c, 0x59C140u);  // 0059C74E push 0x59C140
    Push(c, 0x0u);  // 0059C753 push 0x00
    Push(c, 0x0u);  // 0059C755 push 0x00
    Push(c, 0x0u);  // 0059C757 push 0x00
    Push(c, 0x0u);  // 0059C759 push 0x00
    W32(c.ecx, c.eax);  // 0059C75B mov [ecx], eax
    CallAt(c, 0x005B4860, 0x0059C762);  // 0059C75D call 0x005B4860
    c.esp = c.esp + 0x20u;  // 0059C762 add esp, 0x20
    c.ecx = R32(c.esp + 0x14u);  // 0059C765 mov ecx, [esp+0x14]
    W32(c.fs_base, c.ecx);  // 0059C769 mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 0059C770 pop edi
    c.esi = Pop(c);  // 0059C771 pop esi
    c.esp = c.esp + 0x18u;  // 0059C772 add esp, 0x18
    return Ret(c);  // 0059C775 ret
loc_0059C776:
    Push(c, c.ecx);  // 0059C776 push ecx
    c.eax = c.esp;  // 0059C777 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0059C779 mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 0059C77D mov [eax], edi
    CallAt(c, 0x0056A810, 0x0059C784);  // 0059C77F call 0x0056A810
    c.eax = R32(c.eax);  // 0059C784 mov eax, [eax]
    c.ecx = 0u;  // 0059C786 xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 0059C788 add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0x1u)) ? 1u : 0u);  // 0059C78E setl cl
    c.eax = c.ecx;  // 0059C791 mov eax, ecx
    if (c.eax != 0) {  // 0059C795 jz 0x0059C885
        Push(c, c.ecx);  // 0059C79B push ecx
        c.eax = c.esp;  // 0059C79C mov eax, esp
        W32(c.esp + 0x14u, c.esp);  // 0059C79E mov [esp+0x14], esp
        W32(c.eax, c.edi);  // 0059C7A2 mov [eax], edi
        CallAt(c, 0x0056A810, 0x0059C7A9);  // 0059C7A4 call 0x0056A810
        c.edx = R32(c.eax);  // 0059C7A9 mov edx, [eax]
        c.esp = c.esp + 0x4u;  // 0059C7AB add esp, 0x04
        c.edx = c.edx + 1u;  // 0059C7AE inc edx
        W32(c.eax, c.edx);  // 0059C7AF mov [eax], edx
        c.edx = R32(0x921E54u);  // 0059C7B1 mov edx, [0x00921E54]
        SetLow8(c.eax, uint32_t(R8(c.edx + 0xB68u)));  // 0059C7B7 mov al, byte ptr [edx+0xB68]
        c.edi = c.edi | 0xFFFFFFFFu;  // 0059C7BD or edi, 0xFFFFFFFF
        if ((c.eax & 0xFF) != 0) {  // 0059C7C2 jz 0x0059C7F5
            c.eax = c.esp + 0x10u;  // 0059C7C4 lea eax, [esp+0x10]
            Push(c, c.eax);  // 0059C7C8 push eax
            c.ecx = c.esp + 0x2Cu;  // 0059C7C9 lea ecx, [esp+0x2C]
            CallAt(c, 0x00119EF0, 0x0059C7D2);  // 0059C7CD call 0x00119EF0
            Push(c, 0x8075F0u);  // 0059C7D2 push 0x8075F0
            Push(c, c.eax);  // 0059C7D7 push eax
            W32(c.esp + 0x24u, 0x2u);  // 0059C7D8 mov dword ptr [esp+0x24], 0x02
            CallAt(c, 0x005B48D0, 0x0059C7E5);  // 0059C7E0 call 0x005B48D0
            c.esp = c.esp + 0x8u;  // 0059C7E5 add esp, 0x08
            c.ecx = c.esp + 0x10u;  // 0059C7E8 lea ecx, [esp+0x10]
            W32(c.esp + 0x1Cu, c.edi);  // 0059C7EC mov [esp+0x1C], edi
            CallAt(c, 0x0011D640, 0x0059C7F5);  // 0059C7F0 call 0x0011D640
        }
        Push(c, 0x83AB88u);  // 0059C7F5 push 0x83AB88
        c.ecx = c.esp + 0x2Cu;  // 0059C7FA lea ecx, [esp+0x2C]
        CallAt(c, 0x0011EB50, 0x0059C803);  // 0059C7FE call 0x0011EB50
        Push(c, 0x0u);  // 0059C803 push 0x00
        c.ecx = c.esp + 0x30u;  // 0059C805 lea ecx, [esp+0x30]
        Push(c, c.ecx);  // 0059C809 push ecx
        c.edx = c.esp + 0x30u;  // 0059C80A lea edx, [esp+0x30]
        Push(c, c.edx);  // 0059C80E push edx
        W32(c.esp + 0x28u, 0x3u);  // 0059C80F mov dword ptr [esp+0x28], 0x03
        CallAt(c, R32(0x9222F0u), 0x0059C81D);  // 0059C817 call [0x009222F0]
        c.esp = c.esp + 0xCu;  // 0059C81D add esp, 0x0C
        c.ecx = c.esp + 0x28u;  // 0059C820 lea ecx, [esp+0x28]
        c.esi = c.eax;  // 0059C824 mov esi, eax
        W32(c.esp + 0x1Cu, c.edi);  // 0059C826 mov [esp+0x1C], edi
        CallAt(c, 0x0011D640, 0x0059C82F);  // 0059C82A call 0x0011D640
        Push(c, 0x80757Cu);  // 0059C82F push 0x80757C
        c.ecx = c.esp + 0x10u;  // 0059C834 lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x0059C83D);  // 0059C838 call 0x0011EB50
        Push(c, 0x0u);  // 0059C83D push 0x00
        Push(c, 0x0u);  // 0059C83F push 0x00
        Push(c, 0x0u);  // 0059C841 push 0x00
        c.eax = c.esp + 0x18u;  // 0059C843 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0059C847 push eax
        Push(c, c.esi);  // 0059C848 push esi
        W32(c.esp + 0x30u, 0x4u);  // 0059C849 mov dword ptr [esp+0x30], 0x04
        CallAt(c, R32(0x9221DCu), 0x0059C857);  // 0059C851 call [0x009221DC]
        c.esp = c.esp + 0x14u;  // 0059C857 add esp, 0x14
        c.ecx = c.esp + 0xCu;  // 0059C85A lea ecx, [esp+0x0C]
        W32(c.esp + 0x1Cu, c.edi);  // 0059C85E mov [esp+0x1C], edi
        CallAt(c, 0x0011D640, 0x0059C867);  // 0059C862 call 0x0011D640
        Push(c, c.ecx);  // 0059C867 push ecx
        c.eax = c.esp;  // 0059C868 mov eax, esp
        W32(c.esp + 0x2Cu, c.esp);  // 0059C86A mov [esp+0x2C], esp
        Push(c, 0x569CC0u);  // 0059C86E push 0x569CC0
        Push(c, 0x0u);  // 0059C873 push 0x00
        Push(c, 0x0u);  // 0059C875 push 0x00
        Push(c, 0x0u);  // 0059C877 push 0x00
        Push(c, 0x0u);  // 0059C879 push 0x00
        W32(c.eax, c.esi);  // 0059C87B mov [eax], esi
        CallAt(c, 0x0011A910, 0x0059C882);  // 0059C87D call 0x0011A910
        c.esp = c.esp + 0x18u;  // 0059C882 add esp, 0x18
    }
    c.ecx = R32(c.esp + 0x14u);  // 0059C885 mov ecx, [esp+0x14]
    c.edi = Pop(c);  // 0059C889 pop edi
    W32(c.fs_base, c.ecx);  // 0059C88A mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0059C891 pop esi
    c.esp = c.esp + 0x18u;  // 0059C892 add esp, 0x18
    return Ret(c);  // 0059C895 ret
}

// BroLvl_liberator_MoveThread (005AB670): 0x922B20 and 0x922794, then a thread import; calls Scr_AddThreadImport; the script interface's 0x922B20, 0x922794
void BroLvl_liberator_MoveThread(X86Context& c) {
    c.esp = c.esp - 0x34u;  // 005AB670 sub esp, 0x34
    c.eax = R32(0x921E54u);  // 005AB673 mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0xA54u);  // 005AB678 mov ecx, [eax+0xA54]
    LoadSS(c, 0, R32(c.eax + 0xA74u));  // 005AB67E movss xmm0, dword ptr [eax+0xA74]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x805710u);  // 005AB686 subss xmm0, [0x00805710]
    Push(c, c.esi);  // 005AB68E push esi
    c.esi = R32(c.esp + 0x3Cu);  // 005AB68F mov esi, [esp+0x3C]
    W32(c.esp + 0x4u, c.ecx);  // 005AB693 mov [esp+0x04], ecx
    c.ecx = R32(c.eax + 0xCD0u);  // 005AB697 mov ecx, [eax+0xCD0]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 005AB69D movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(c.eax + 0xC1Cu));  // 005AB6A3 movss xmm0, dword ptr [eax+0xC1C]
    c.ecx = c.ecx + 0x158u;  // 005AB6AB add ecx, 0x158
    c.edx = c.esp + 0x2Cu;  // 005AB6B1 lea edx, [esp+0x2C]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 005AB6B5 movss [esp+0x18], xmm0
    Push(c, c.esi);  // 005AB6BB push esi
    c.xmm[0].f[0] = float(int32_t(c.ecx));  // 005AB6BC cvtsi2ss xmm0, ecx
    Push(c, c.edx);  // 005AB6C0 push edx
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 005AB6C1 movss [esp+0x24], xmm0
    CallAt(c, R32(0x922B20u), 0x005AB6CD);  // 005AB6C7 call [0x00922B20]
    c.ecx = R32(c.eax);  // 005AB6CD mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 005AB6CF mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 005AB6D2 mov eax, [eax+0x08]
    Push(c, 0x0u);  // 005AB6D5 push 0x00
    W32(c.esp + 0x14u, c.ecx);  // 005AB6D7 mov [esp+0x14], ecx
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 005AB6DB movss xmm0, dword ptr [esp+0x14]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x20u));  // 005AB6E1 addss xmm0, [esp+0x20]
    c.ecx = R32(c.esp + 0x10u);  // 005AB6E7 mov ecx, [esp+0x10]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 005AB6EB movss [esp+0x2C], xmm0
    Push(c, 0x0u);  // 005AB6F1 push 0x00
    W32(c.esp + 0x1Cu, c.edx);  // 005AB6F3 mov [esp+0x1C], edx
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 005AB6F7 movss xmm0, dword ptr [esp+0x1C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x28u));  // 005AB6FD addss xmm0, [esp+0x28]
    Push(c, c.ecx);  // 005AB703 push ecx
    c.edx = c.esp + 0x34u;  // 005AB704 lea edx, [esp+0x34]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 005AB708 movss [esp+0x38], xmm0
    W32(c.esp + 0x24u, c.eax);  // 005AB70E mov [esp+0x24], eax
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 005AB712 movss xmm0, dword ptr [esp+0x24]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x30u));  // 005AB718 addss xmm0, [esp+0x30]
    Push(c, c.edx);  // 005AB71E push edx
    Push(c, c.esi);  // 005AB71F push esi
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 005AB720 movss [esp+0x44], xmm0
    CallAt(c, R32(0x922794u), 0x005AB72C);  // 005AB726 call [0x00922794]
    c.eax = R32(0x921E54u);  // 005AB72C mov eax, [0x00921E54]
    c.esp = c.esp + 0x1Cu;  // 005AB731 add esp, 0x1C
    if (c.eax != 0) {  // 005AB736 jz 0x005AB73D
        c.eax = c.eax + 0x4u;  // 005AB738 add eax, 0x04
        goto loc_005AB73F;  // 005AB73B jmp 0x005AB73F
    }
    c.eax = 0u;  // 005AB73D xor eax, eax
loc_005AB73F:
    c.eax = R32(c.eax);  // 005AB73F mov eax, [eax]
    Push(c, c.ecx);  // 005AB741 push ecx
    c.ecx = c.esp;  // 005AB742 mov ecx, esp
    Push(c, 0x5A0000u);  // 005AB744 push 0x5A0000
    Push(c, 0x0u);  // 005AB749 push 0x00
    Push(c, 0x0u);  // 005AB74B push 0x00
    Push(c, 0x0u);  // 005AB74D push 0x00
    Push(c, 0x0u);  // 005AB74F push 0x00
    W32(c.ecx, c.eax);  // 005AB751 mov [ecx], eax
    CallAt(c, 0x0011A910, 0x005AB758);  // 005AB753 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 005AB758 add esp, 0x18
    c.esi = Pop(c);  // 005AB75B pop esi
    c.esp = c.esp + 0x34u;  // 005AB75C add esp, 0x34
    return Ret(c);  // 005AB75F ret
}

// LevelScript_liberator_Main (005B3C80): the texts InternalMain, entrypoint.inl; calls Scr_Alloc, FUN_005b7270, anim_wad_Anim_Ctor_PROLOGUE; the script interface's 0x9229EC, 0x9229F0, 0x922928, 0x92216C; an SEH frame
void LevelScript_liberator_Main(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 005B3C80 push 0xFFFFFFFF
    Push(c, 0x34DF75u);  // 005B3C82 push 0x34DF75
    c.eax = R32(c.fs_base);  // 005B3C87 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005B3C8D push eax
    W32(c.fs_base, c.esp);  // 005B3C8E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 005B3C95 push ecx
    Push(c, 0x4u);  // 005B3C96 push 0x04
    Push(c, 0xDF4u);  // 005B3C98 push 0xDF4
    CallAt(c, 0x002FB3D0, 0x005B3CA2);  // 005B3C9D call 0x002FB3D0
    c.esp = c.esp + 0x8u;  // 005B3CA2 add esp, 0x08
    W32(c.esp, c.eax);  // 005B3CA5 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 005B3CAA mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 005B3CB2 jz 0x005B3CBD
        c.ecx = c.eax;  // 005B3CB4 mov ecx, eax
        CallAt(c, 0x005B7270, 0x005B3CBB);  // 005B3CB6 call 0x005B7270
        goto loc_005B3CBF;  // 005B3CBB jmp 0x005B3CBF
    }
    c.eax = 0u;  // 005B3CBD xor eax, eax
loc_005B3CBF:
    Push(c, c.esi);  // 005B3CBF push esi
    Push(c, 0x4u);  // 005B3CC0 push 0x04
    Push(c, 0x19Cu);  // 005B3CC2 push 0x19C
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 005B3CC7 mov dword ptr [esp+0x18], 0xFFFFFFFF
    W32(0x921E5Cu, c.eax);  // 005B3CCF mov [0x00921E5C], eax
    W32(0x921E54u, c.eax);  // 005B3CD4 mov [0x00921E54], eax
    W32(0x922EF8u, c.eax);  // 005B3CD9 mov [0x00922EF8], eax
    W32(0x922EE0u, c.eax);  // 005B3CDE mov [0x00922EE0], eax
    CallAt(c, 0x002FB3D0, 0x005B3CE8);  // 005B3CE3 call 0x002FB3D0
    c.esi = c.eax;  // 005B3CE8 mov esi, eax
    c.esp = c.esp + 0x8u;  // 005B3CEA add esp, 0x08
    W32(c.esp + 0x4u, c.esi);  // 005B3CED mov [esp+0x04], esi
    ua = c.esi;
    W32(c.esp + 0x10u, 0x1u);  // 005B3CF3 mov dword ptr [esp+0x10], 0x01
    if (ua != 0) {  // 005B3CFB jz 0x005B3D0E
        c.ecx = c.esi;  // 005B3CFD mov ecx, esi
        CallAt(c, 0x0045D710, 0x005B3D04);  // 005B3CFF call 0x0045D710
        W32(c.esi, 0x806224u);  // 005B3D04 mov dword ptr [esi], 0x806224
        c.eax = c.esi;  // 005B3D0A mov eax, esi
        goto loc_005B3D10;  // 005B3D0C jmp 0x005B3D10
    }
    c.eax = 0u;  // 005B3D0E xor eax, eax
loc_005B3D10:
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 005B3D10 mov dword ptr [esp+0x10], 0xFFFFFFFF
    W32(0x921E60u, c.eax);  // 005B3D18 mov [0x00921E60], eax
    W32(0x921E58u, c.eax);  // 005B3D1D mov [0x00921E58], eax
    W32(0x922EFCu, c.eax);  // 005B3D22 mov [0x00922EFC], eax
    W32(0x922EE4u, c.eax);  // 005B3D27 mov [0x00922EE4], eax
    CallAt(c, R32(0x9229ECu), 0x005B3D32);  // 005B3D2C call [0x009229EC]
    c.ecx = R32(0x921E5Cu);  // 005B3D32 mov ecx, [0x00921E5C]
    W32(c.ecx + 0x4u, c.eax);  // 005B3D38 mov [ecx+0x04], eax
    CallAt(c, R32(0x9229F0u), 0x005B3D41);  // 005B3D3B call [0x009229F0]
    Push(c, 0xCu);  // 005B3D41 push 0x0C
    W32(0x922EECu, c.eax);  // 005B3D43 mov [0x00922EEC], eax
    W32(0x9236DCu, c.eax);  // 005B3D48 mov [0x009236DC], eax
    W32(0x921E68u, c.eax);  // 005B3D4D mov [0x00921E68], eax
    CallAt(c, R32(0x922928u), 0x005B3D58);  // 005B3D52 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005B3D58 add esp, 0x04
    ua = c.eax;
    c.esi = Pop(c);  // 005B3D5D pop esi
    if (ua == 0) goto loc_005B3D85;  // 005B3D5E jz 0x005B3D85
    c.ecx = R32(0x921E5Cu);  // 005B3D60 mov ecx, [0x00921E5C]
    if (c.ecx != 0) {  // 005B3D68 jz 0x005B3D6F
        c.ecx = c.ecx + 0x4u;  // 005B3D6A add ecx, 0x04
        goto loc_005B3D71;  // 005B3D6D jmp 0x005B3D71
    }
    c.ecx = 0u;  // 005B3D6F xor ecx, ecx
loc_005B3D71:
    W32(c.eax, 0x7F5BA0u);  // 005B3D71 mov dword ptr [eax], 0x7F5BA0
    W32(c.eax + 0x4u, 0x5B3C70u);  // 005B3D77 mov dword ptr [eax+0x04], 0x5B3C70
    c.edx = R32(c.ecx);  // 005B3D7E mov edx, [ecx]
    W32(c.eax + 0x8u, c.edx);  // 005B3D80 mov [eax+0x08], edx
    goto loc_005B3D87;  // 005B3D83 jmp 0x005B3D87
loc_005B3D85:
    c.eax = 0u;  // 005B3D85 xor eax, eax
loc_005B3D87:
    c.ecx = R32(0x921E5Cu);  // 005B3D87 mov ecx, [0x00921E5C]
    c.ecx = R32(c.ecx + 0x4u);  // 005B3D8D mov ecx, [ecx+0x04]
    Push(c, 0x1u);  // 005B3D90 push 0x01
    Push(c, c.eax);  // 005B3D92 push eax
    Push(c, c.ecx);  // 005B3D93 push ecx
    Push(c, 0x7F8B1Cu);  // 005B3D94 push 0x7F8B1C
    Push(c, 0x0u);  // 005B3D99 push 0x00
    Push(c, 0x7F8B0Cu);  // 005B3D9B push 0x7F8B0C
    CallAt(c, R32(0x92216Cu), 0x005B3DA6);  // 005B3DA0 call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 005B3DA6 mov ecx, [esp+0x1C]
    W32(0x9229D8u, c.eax);  // 005B3DAA mov [0x009229D8], eax
    W32(c.fs_base, c.ecx);  // 005B3DAF mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 005B3DB6 add esp, 0x28
    return Ret(c);  // 005B3DB9 ret
}

// ScriptKeyTable_SetVector (005B41B0): calls Scr_Alloc, KeyTable_Set; ret 0x8
void ScriptKeyTable_SetVector(X86Context& c) {
    Push(c, c.esi);  // 005B41B0 push esi
    Push(c, 0x4u);  // 005B41B1 push 0x04
    Push(c, 0xCu);  // 005B41B3 push 0x0C
    c.esi = c.ecx;  // 005B41B5 mov esi, ecx
    CallAt(c, 0x002FB3D0, 0x005B41BC);  // 005B41B7 call 0x002FB3D0
    c.esp = c.esp + 0x8u;  // 005B41BC add esp, 0x08
    if (c.eax != 0) {  // 005B41C1 jz 0x005B41EC
        c.ecx = R32(c.esp + 0xCu);  // 005B41C3 mov ecx, [esp+0x0C]
        Push(c, c.edi);  // 005B41C7 push edi
        c.edi = R32(c.ecx);  // 005B41C8 mov edi, [ecx]
        c.edx = c.eax;  // 005B41CA mov edx, eax
        W32(c.edx, c.edi);  // 005B41CC mov [edx], edi
        c.edi = R32(c.ecx + 0x4u);  // 005B41CE mov edi, [ecx+0x04]
        W32(c.edx + 0x4u, c.edi);  // 005B41D1 mov [edx+0x04], edi
        c.ecx = R32(c.ecx + 0x8u);  // 005B41D4 mov ecx, [ecx+0x08]
        c.edi = Pop(c);  // 005B41D7 pop edi
        W32(c.edx + 0x8u, c.ecx);  // 005B41D8 mov [edx+0x08], ecx
        c.edx = R32(c.esp + 0x8u);  // 005B41DB mov edx, [esp+0x08]
        Push(c, c.eax);  // 005B41DF push eax
        Push(c, c.edx);  // 005B41E0 push edx
        c.ecx = c.esi;  // 005B41E1 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x005B41E8);  // 005B41E3 call 0x0011EA10
        c.esi = Pop(c);  // 005B41E8 pop esi
        return Ret(c, 0x8);  // 005B41E9 ret 0x08
    }
    c.edx = R32(c.esp + 0x8u);  // 005B41EC mov edx, [esp+0x08]
    c.eax = 0u;  // 005B41F0 xor eax, eax
    Push(c, c.eax);  // 005B41F2 push eax
    Push(c, c.edx);  // 005B41F3 push edx
    c.ecx = c.esi;  // 005B41F4 mov ecx, esi
    CallAt(c, 0x0011EA10, 0x005B41FB);  // 005B41F6 call 0x0011EA10
    c.esi = Pop(c);  // 005B41FB pop esi
    return Ret(c, 0x8);  // 005B41FC ret 0x08
}

// AeThreadFunctor3_ent_i_vec_Invoke (005B4230): 
void AeThreadFunctor3_ent_i_vec_Invoke(X86Context& c) {
    Push(c, c.esi);  // 005B4230 push esi
    c.eax = c.ecx + 0x10u;  // 005B4231 lea eax, [ecx+0x10]
    c.esi = R32(c.eax);  // 005B4234 mov esi, [eax]
    c.esp = c.esp - 0xCu;  // 005B4236 sub esp, 0x0C
    c.edx = c.esp;  // 005B4239 mov edx, esp
    W32(c.edx, c.esi);  // 005B423B mov [edx], esi
    c.esi = R32(c.eax + 0x4u);  // 005B423D mov esi, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 005B4240 mov eax, [eax+0x08]
    W32(c.edx + 0x4u, c.esi);  // 005B4243 mov [edx+0x04], esi
    W32(c.edx + 0x8u, c.eax);  // 005B4246 mov [edx+0x08], eax
    c.edx = R32(c.ecx + 0xCu);  // 005B4249 mov edx, [ecx+0x0C]
    Push(c, c.edx);  // 005B424C push edx
    c.edx = R32(c.ecx + 0x8u);  // 005B424D mov edx, [ecx+0x08]
    Push(c, c.ecx);  // 005B4250 push ecx
    c.eax = c.esp;  // 005B4251 mov eax, esp
    W32(c.eax, c.edx);  // 005B4253 mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x005B4258);  // 005B4255 call [ecx+0x04]
    c.esp = c.esp + 0x14u;  // 005B4258 add esp, 0x14
    c.esi = Pop(c);  // 005B425B pop esi
    return Ret(c);  // 005B425C ret
}

// AeThreadFunctor3_ent_ent_vec_Invoke (005B4310): 
void AeThreadFunctor3_ent_ent_vec_Invoke(X86Context& c) {
    Push(c, c.esi);  // 005B4310 push esi
    c.eax = c.ecx + 0x10u;  // 005B4311 lea eax, [ecx+0x10]
    c.esi = R32(c.eax);  // 005B4314 mov esi, [eax]
    c.esp = c.esp - 0xCu;  // 005B4316 sub esp, 0x0C
    c.edx = c.esp;  // 005B4319 mov edx, esp
    W32(c.edx, c.esi);  // 005B431B mov [edx], esi
    c.esi = R32(c.eax + 0x4u);  // 005B431D mov esi, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 005B4320 mov eax, [eax+0x08]
    W32(c.edx + 0x4u, c.esi);  // 005B4323 mov [edx+0x04], esi
    W32(c.edx + 0x8u, c.eax);  // 005B4326 mov [edx+0x08], eax
    c.edx = R32(c.ecx + 0xCu);  // 005B4329 mov edx, [ecx+0x0C]
    Push(c, c.ecx);  // 005B432C push ecx
    c.eax = c.esp;  // 005B432D mov eax, esp
    W32(c.eax, c.edx);  // 005B432F mov [eax], edx
    c.edx = R32(c.ecx + 0x8u);  // 005B4331 mov edx, [ecx+0x08]
    Push(c, c.ecx);  // 005B4334 push ecx
    c.eax = c.esp;  // 005B4335 mov eax, esp
    W32(c.eax, c.edx);  // 005B4337 mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x005B433C);  // 005B4339 call [ecx+0x04]
    c.esp = c.esp + 0x14u;  // 005B433C add esp, 0x14
    c.esi = Pop(c);  // 005B433F pop esi
    return Ret(c);  // 005B4340 ret
}

// BroLvl_liberator_AllocVec3s (005B4350): a block of vectors allocated (Scr_Alloc) and set; calls Scr_Alloc; a loop; ret 0x8
void BroLvl_liberator_AllocVec3s(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x4u);  // 005B4350 mov eax, [esp+0x04]
    Push(c, c.esi);  // 005B4354 push esi
    c.esi = c.eax + c.eax * 2;  // 005B4355 lea esi, [eax+eax*2]
    c.esi = c.esi << 2u;  // 005B4358 shl esi, 0x02
    Push(c, 0x4u);  // 005B435B push 0x04
    Push(c, c.esi);  // 005B435D push esi
    CallAt(c, 0x002FB3D0, 0x005B4363);  // 005B435E call 0x002FB3D0
    c.edx = c.esi + c.eax * 1;  // 005B4363 lea edx, [esi+eax*1]
    c.esp = c.esp + 0x8u;  // 005B4366 add esp, 0x08
    ua = c.eax; ub = c.edx;
    c.ecx = c.eax;  // 005B436B mov ecx, eax
    c.esi = Pop(c);  // 005B436D pop esi
    if (ua == ub) goto loc_005B43A1;  // 005B436E jz 0x005B43A1
loc_005B4370:
    if (c.ecx != 0) {  // 005B4372 jz 0x005B439A
        LoadSS(c, 0, R32(0x922EB8u));  // 005B4374 movss xmm0, dword ptr [0x00922EB8]
        W32(c.ecx, c.xmm[0].u[0]);  // 005B437C movss [ecx], xmm0
        LoadSS(c, 0, R32(0x922EB8u));  // 005B4380 movss xmm0, dword ptr [0x00922EB8]
        W32(c.ecx + 0x4u, c.xmm[0].u[0]);  // 005B4388 movss [ecx+0x04], xmm0
        LoadSS(c, 0, R32(0x922EB8u));  // 005B438D movss xmm0, dword ptr [0x00922EB8]
        W32(c.ecx + 0x8u, c.xmm[0].u[0]);  // 005B4395 movss [ecx+0x08], xmm0
    }
    c.ecx = c.ecx + 0xCu;  // 005B439A add ecx, 0x0C
    if (c.ecx != c.edx) goto loc_005B4370;  // 005B439F jnz 0x005B4370
loc_005B43A1:
    return Ret(c, 0x8);  // 005B43A1 ret 0x08
}

// BroLvl_liberator_PrintTextA (005B43B0): a text built (ScriptString_SetText, ScriptString_AppendText) and printed (0x922158); calls ScriptString_SetText, ScriptString_AppendText; the script interface's 0x922158
void BroLvl_liberator_PrintTextA(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 005B43B0 mov eax, [esp+0x08]
    c.esp = c.esp - 0x100u;  // 005B43B4 sub esp, 0x100
    Push(c, c.esi);  // 005B43BA push esi
    c.esi = R32(c.esp + 0x108u);  // 005B43BB mov esi, [esp+0x108]
    Push(c, c.eax);  // 005B43C2 push eax
    c.ecx = c.esi;  // 005B43C3 mov ecx, esi
    CallAt(c, 0x0011DD20, 0x005B43CA);  // 005B43C5 call 0x0011DD20
    c.ecx = R32(c.esp + 0x110u);  // 005B43CA mov ecx, [esp+0x110]
    c.eax = R32(c.ecx);  // 005B43D1 mov eax, [ecx]
    Push(c, c.eax);  // 005B43D3 push eax
    c.edx = c.esp + 0x8u;  // 005B43D4 lea edx, [esp+0x08]
    Push(c, 0x8325B8u);  // 005B43D8 push 0x8325B8
    Push(c, c.edx);  // 005B43DD push edx
    CallAt(c, R32(0x922158u), 0x005B43E4);  // 005B43DE call [0x00922158]
    c.esp = c.esp + 0xCu;  // 005B43E4 add esp, 0x0C
    c.eax = c.esp + 0x4u;  // 005B43E7 lea eax, [esp+0x04]
    Push(c, c.eax);  // 005B43EB push eax
    c.ecx = c.esi;  // 005B43EC mov ecx, esi
    CallAt(c, 0x0011EBC0, 0x005B43F3);  // 005B43EE call 0x0011EBC0
    c.ecx = R32(c.esp + 0x114u);  // 005B43F3 mov ecx, [esp+0x114]
    c.eax = R32(c.ecx);  // 005B43FA mov eax, [ecx]
    Push(c, c.eax);  // 005B43FC push eax
    c.edx = c.esp + 0x8u;  // 005B43FD lea edx, [esp+0x08]
    Push(c, 0x8325B8u);  // 005B4401 push 0x8325B8
    Push(c, c.edx);  // 005B4406 push edx
    CallAt(c, R32(0x922158u), 0x005B440D);  // 005B4407 call [0x00922158]
    c.esp = c.esp + 0xCu;  // 005B440D add esp, 0x0C
    c.eax = c.esp + 0x4u;  // 005B4410 lea eax, [esp+0x04]
    Push(c, c.eax);  // 005B4414 push eax
    c.ecx = c.esi;  // 005B4415 mov ecx, esi
    CallAt(c, 0x0011EBC0, 0x005B441C);  // 005B4417 call 0x0011EBC0
    c.esi = Pop(c);  // 005B441C pop esi
    c.esp = c.esp + 0x100u;  // 005B441D add esp, 0x100
    return Ret(c);  // 005B4423 ret
}

// BroLvl_liberator_PrintTextB (005B4430): a text built and printed (0x922158); calls ScriptString_SetText, ScriptString_AppendText; the script interface's 0x922158
void BroLvl_liberator_PrintTextB(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 005B4430 mov eax, [esp+0x08]
    c.eax = R32(c.eax);  // 005B4434 mov eax, [eax]
    c.esp = c.esp - 0x100u;  // 005B4436 sub esp, 0x100
    Push(c, c.esi);  // 005B443C push esi
    Push(c, c.eax);  // 005B443D push eax
    c.ecx = c.esp + 0x8u;  // 005B443E lea ecx, [esp+0x08]
    Push(c, 0x8325B8u);  // 005B4442 push 0x8325B8
    Push(c, c.ecx);  // 005B4447 push ecx
    CallAt(c, R32(0x922158u), 0x005B444E);  // 005B4448 call [0x00922158]
    c.esi = R32(c.esp + 0x114u);  // 005B444E mov esi, [esp+0x114]
    c.esp = c.esp + 0xCu;  // 005B4455 add esp, 0x0C
    c.edx = c.esp + 0x4u;  // 005B4458 lea edx, [esp+0x04]
    Push(c, c.edx);  // 005B445C push edx
    c.ecx = c.esi;  // 005B445D mov ecx, esi
    CallAt(c, 0x0011DD20, 0x005B4464);  // 005B445F call 0x0011DD20
    c.eax = R32(c.esp + 0x110u);  // 005B4464 mov eax, [esp+0x110]
    Push(c, c.eax);  // 005B446B push eax
    c.ecx = c.esi;  // 005B446C mov ecx, esi
    CallAt(c, 0x0011EBC0, 0x005B4473);  // 005B446E call 0x0011EBC0
    c.ecx = R32(c.esp + 0x114u);  // 005B4473 mov ecx, [esp+0x114]
    c.eax = R32(c.ecx);  // 005B447A mov eax, [ecx]
    Push(c, c.eax);  // 005B447C push eax
    c.edx = c.esp + 0x8u;  // 005B447D lea edx, [esp+0x08]
    Push(c, 0x8325B8u);  // 005B4481 push 0x8325B8
    Push(c, c.edx);  // 005B4486 push edx
    CallAt(c, R32(0x922158u), 0x005B448D);  // 005B4487 call [0x00922158]
    c.esp = c.esp + 0xCu;  // 005B448D add esp, 0x0C
    c.eax = c.esp + 0x4u;  // 005B4490 lea eax, [esp+0x04]
    Push(c, c.eax);  // 005B4494 push eax
    c.ecx = c.esi;  // 005B4495 mov ecx, esi
    CallAt(c, 0x0011EBC0, 0x005B449C);  // 005B4497 call 0x0011EBC0
    c.esi = Pop(c);  // 005B449C pop esi
    c.esp = c.esp + 0x100u;  // 005B449D add esp, 0x100
    return Ret(c);  // 005B44A3 ret
}

// BroLvl_liberator_SendMessageA (005B44B0): a text built (FUN_005b43b0) and sent (0x92214C); calls ScriptString_FromRep, FUN_005b43b0, ScriptString_Release; the script interface's 0x92214C; an SEH frame
void BroLvl_liberator_SendMessageA(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005B44B0 push 0xFFFFFFFF
    Push(c, 0x34DFC8u);  // 005B44B2 push 0x34DFC8
    c.eax = R32(c.fs_base);  // 005B44B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005B44BD push eax
    W32(c.fs_base, c.esp);  // 005B44BE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 005B44C5 push ecx
    Push(c, 0x0u);  // 005B44C6 push 0x00
    c.ecx = c.esp + 0x4u;  // 005B44C8 lea ecx, [esp+0x04]
    CallAt(c, 0x0011D5D0, 0x005B44D1);  // 005B44CC call 0x0011D5D0
    c.eax = R32(c.esp + 0x1Cu);  // 005B44D1 mov eax, [esp+0x1C]
    c.ecx = R32(c.esp + 0x18u);  // 005B44D5 mov ecx, [esp+0x18]
    c.edx = R32(c.esp + 0x14u);  // 005B44D9 mov edx, [esp+0x14]
    Push(c, c.eax);  // 005B44DD push eax
    Push(c, c.ecx);  // 005B44DE push ecx
    Push(c, c.edx);  // 005B44DF push edx
    c.eax = c.esp + 0xCu;  // 005B44E0 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 005B44E4 push eax
    W32(c.esp + 0x1Cu, 0x0u);  // 005B44E5 mov dword ptr [esp+0x1C], 0x00
    CallAt(c, 0x005B43B0, 0x005B44F2);  // 005B44ED call 0x005B43B0
    c.eax = R32(c.esp + 0x10u);  // 005B44F2 mov eax, [esp+0x10]
    c.esp = c.esp + 0x10u;  // 005B44F6 add esp, 0x10
    if (c.eax != 0) {  // 005B44FB jz 0x005B4502
        c.eax = c.eax + 0x6u;  // 005B44FD add eax, 0x06
        goto loc_005B4504;  // 005B4500 jmp 0x005B4504
    }
    c.eax = 0u;  // 005B4502 xor eax, eax
loc_005B4504:
    Push(c, c.eax);  // 005B4504 push eax
    CallAt(c, R32(0x92214Cu), 0x005B450B);  // 005B4505 call [0x0092214C]
    c.esp = c.esp + 0x4u;  // 005B450B add esp, 0x04
    c.ecx = c.esp;  // 005B450E lea ecx, [esp]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 005B4511 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005B451E);  // 005B4519 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 005B451E mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 005B4522 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 005B4529 add esp, 0x10
    return Ret(c);  // 005B452C ret
}

// Scr_StartThread_ent_i_vec_LIBEATOR (005B4620): the script interface's 0x922928, 0x92216C
void Scr_StartThread_ent_i_vec_LIBEATOR(X86Context& c) {
    Push(c, 0x1Cu);  // 005B4620 push 0x1C
    CallAt(c, R32(0x922928u), 0x005B4628);  // 005B4622 call [0x00922928]
    c.ecx = R32(c.esp + 0x1Cu);  // 005B4628 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 005B462C add esp, 0x04
    if (c.eax != 0) {  // 005B4631 jz 0x005B4669
        c.edx = R32(c.esp + 0x14u);  // 005B4633 mov edx, [esp+0x14]
        W32(c.eax + 0x4u, c.edx);  // 005B4637 mov [eax+0x04], edx
        c.edx = R32(c.esp + 0x1Cu);  // 005B463A mov edx, [esp+0x1C]
        Push(c, c.esi);  // 005B463E push esi
        c.esi = R32(c.esp + 0x24u);  // 005B463F mov esi, [esp+0x24]
        W32(c.eax, 0x80543Cu);  // 005B4643 mov dword ptr [eax], 0x80543C
        W32(c.eax + 0x8u, c.ecx);  // 005B4649 mov [eax+0x08], ecx
        c.edx = R32(c.edx);  // 005B464C mov edx, [edx]
        W32(c.eax + 0xCu, c.edx);  // 005B464E mov [eax+0x0C], edx
        Push(c, c.edi);  // 005B4651 push edi
        c.edi = R32(c.esi);  // 005B4652 mov edi, [esi]
        c.edx = c.eax + 0x10u;  // 005B4654 lea edx, [eax+0x10]
        W32(c.edx, c.edi);  // 005B4657 mov [edx], edi
        c.edi = R32(c.esi + 0x4u);  // 005B4659 mov edi, [esi+0x04]
        W32(c.edx + 0x4u, c.edi);  // 005B465C mov [edx+0x04], edi
        c.esi = R32(c.esi + 0x8u);  // 005B465F mov esi, [esi+0x08]
        c.edi = Pop(c);  // 005B4662 pop edi
        W32(c.edx + 0x8u, c.esi);  // 005B4663 mov [edx+0x08], esi
        c.esi = Pop(c);  // 005B4666 pop esi
        goto loc_005B466B;  // 005B4667 jmp 0x005B466B
    }
    c.eax = 0u;  // 005B4669 xor eax, eax
loc_005B466B:
    c.edx = R32(c.esp + 0x4u);  // 005B466B mov edx, [esp+0x04]
    Push(c, c.edx);  // 005B466F push edx
    c.edx = R32(c.esp + 0xCu);  // 005B4670 mov edx, [esp+0x0C]
    Push(c, c.eax);  // 005B4674 push eax
    c.eax = R32(c.esp + 0x18u);  // 005B4675 mov eax, [esp+0x18]
    Push(c, c.ecx);  // 005B4679 push ecx
    c.ecx = R32(c.esp + 0x18u);  // 005B467A mov ecx, [esp+0x18]
    Push(c, c.eax);  // 005B467E push eax
    Push(c, c.ecx);  // 005B467F push ecx
    Push(c, c.edx);  // 005B4680 push edx
    CallAt(c, R32(0x92216Cu), 0x005B4687);  // 005B4681 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005B4687 add esp, 0x18
    return Ret(c);  // 005B468A ret
}

// BroLvl_liberator_SendMessageB (005B4720): a text built and sent (0x92214C); calls ScriptString_FromRep, ScriptString_SetText, ScriptString_AppendText, ScriptString_Release; the script interface's 0x92214C; an SEH frame
void BroLvl_liberator_SendMessageB(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005B4720 push 0xFFFFFFFF
    Push(c, 0x34DFC8u);  // 005B4722 push 0x34DFC8
    c.eax = R32(c.fs_base);  // 005B4727 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005B472D push eax
    W32(c.fs_base, c.esp);  // 005B472E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 005B4735 push ecx
    Push(c, 0x0u);  // 005B4736 push 0x00
    c.ecx = c.esp + 0x4u;  // 005B4738 lea ecx, [esp+0x04]
    CallAt(c, 0x0011D5D0, 0x005B4741);  // 005B473C call 0x0011D5D0
    c.eax = R32(c.esp + 0x14u);  // 005B4741 mov eax, [esp+0x14]
    Push(c, c.eax);  // 005B4745 push eax
    c.ecx = c.esp + 0x4u;  // 005B4746 lea ecx, [esp+0x04]
    W32(c.esp + 0x10u, 0x0u);  // 005B474A mov dword ptr [esp+0x10], 0x00
    CallAt(c, 0x0011DD20, 0x005B4757);  // 005B4752 call 0x0011DD20
    c.ecx = R32(c.esp + 0x18u);  // 005B4757 mov ecx, [esp+0x18]
    c.eax = R32(c.ecx);  // 005B475B mov eax, [ecx]
    if (c.eax != 0) {  // 005B475F jz 0x005B4766
        c.eax = c.eax + 0x6u;  // 005B4761 add eax, 0x06
        goto loc_005B4768;  // 005B4764 jmp 0x005B4768
    }
    c.eax = 0u;  // 005B4766 xor eax, eax
loc_005B4768:
    Push(c, c.eax);  // 005B4768 push eax
    c.ecx = c.esp + 0x4u;  // 005B4769 lea ecx, [esp+0x04]
    CallAt(c, 0x0011EBC0, 0x005B4772);  // 005B476D call 0x0011EBC0
    c.eax = R32(c.esp);  // 005B4772 mov eax, [esp]
    if (c.eax != 0) {  // 005B4777 jz 0x005B477E
        c.eax = c.eax + 0x6u;  // 005B4779 add eax, 0x06
        goto loc_005B4780;  // 005B477C jmp 0x005B4780
    }
    c.eax = 0u;  // 005B477E xor eax, eax
loc_005B4780:
    Push(c, c.eax);  // 005B4780 push eax
    CallAt(c, R32(0x92214Cu), 0x005B4787);  // 005B4781 call [0x0092214C]
    c.esp = c.esp + 0x4u;  // 005B4787 add esp, 0x04
    c.ecx = c.esp;  // 005B478A lea ecx, [esp]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 005B478D mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005B479A);  // 005B4795 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 005B479A mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 005B479E mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 005B47A5 add esp, 0x10
    return Ret(c);  // 005B47A8 ret
}

// BroLvl_liberator_PrintAndSendMessage (005B47B0): a text built, printed (0x922158) and sent (0x92214C); calls ScriptString_FromRep, ScriptString_SetText, ScriptString_AppendText, ScriptString_Release; the script interface's 0x922158, 0x92214C; an SEH frame
void BroLvl_liberator_PrintAndSendMessage(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005B47B0 push 0xFFFFFFFF
    Push(c, 0x34DFABu);  // 005B47B2 push 0x34DFAB
    c.eax = R32(c.fs_base);  // 005B47B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005B47BD push eax
    W32(c.fs_base, c.esp);  // 005B47BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x104u;  // 005B47C5 sub esp, 0x104
    Push(c, 0x0u);  // 005B47CB push 0x00
    c.ecx = c.esp + 0x4u;  // 005B47CD lea ecx, [esp+0x04]
    CallAt(c, 0x0011D5D0, 0x005B47D6);  // 005B47D1 call 0x0011D5D0
    c.eax = R32(c.esp + 0x114u);  // 005B47D6 mov eax, [esp+0x114]
    Push(c, c.eax);  // 005B47DD push eax
    c.ecx = c.esp + 0x4u;  // 005B47DE lea ecx, [esp+0x04]
    W32(c.esp + 0x110u, 0x0u);  // 005B47E2 mov dword ptr [esp+0x110], 0x00
    CallAt(c, 0x0011DD20, 0x005B47F2);  // 005B47ED call 0x0011DD20
    c.ecx = R32(c.esp + 0x118u);  // 005B47F2 mov ecx, [esp+0x118]
    c.eax = R32(c.ecx);  // 005B47F9 mov eax, [ecx]
    Push(c, c.eax);  // 005B47FB push eax
    c.edx = c.esp + 0x8u;  // 005B47FC lea edx, [esp+0x08]
    Push(c, 0x8325B8u);  // 005B4800 push 0x8325B8
    Push(c, c.edx);  // 005B4805 push edx
    CallAt(c, R32(0x922158u), 0x005B480C);  // 005B4806 call [0x00922158]
    c.esp = c.esp + 0xCu;  // 005B480C add esp, 0x0C
    c.eax = c.esp + 0x4u;  // 005B480F lea eax, [esp+0x04]
    Push(c, c.eax);  // 005B4813 push eax
    c.ecx = c.esp + 0x4u;  // 005B4814 lea ecx, [esp+0x04]
    CallAt(c, 0x0011EBC0, 0x005B481D);  // 005B4818 call 0x0011EBC0
    c.eax = R32(c.esp);  // 005B481D mov eax, [esp]
    if (c.eax != 0) {  // 005B4822 jz 0x005B4829
        c.eax = c.eax + 0x6u;  // 005B4824 add eax, 0x06
        goto loc_005B482B;  // 005B4827 jmp 0x005B482B
    }
    c.eax = 0u;  // 005B4829 xor eax, eax
loc_005B482B:
    Push(c, c.eax);  // 005B482B push eax
    CallAt(c, R32(0x92214Cu), 0x005B4832);  // 005B482C call [0x0092214C]
    c.esp = c.esp + 0x4u;  // 005B4832 add esp, 0x04
    c.ecx = c.esp;  // 005B4835 lea ecx, [esp]
    W32(c.esp + 0x10Cu, 0xFFFFFFFFu);  // 005B4838 mov dword ptr [esp+0x10C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005B4848);  // 005B4843 call 0x0011D640
    c.ecx = R32(c.esp + 0x104u);  // 005B4848 mov ecx, [esp+0x104]
    W32(c.fs_base, c.ecx);  // 005B484F mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x110u;  // 005B4856 add esp, 0x110
    return Ret(c);  // 005B485C ret
}

// Scr_StartThread_ent_ent_vec_LIBEATOR (005B4860): the script interface's 0x922928, 0x92216C
void Scr_StartThread_ent_ent_vec_LIBEATOR(X86Context& c) {
    Push(c, 0x1Cu);  // 005B4860 push 0x1C
    CallAt(c, R32(0x922928u), 0x005B4868);  // 005B4862 call [0x00922928]
    c.ecx = R32(c.esp + 0x1Cu);  // 005B4868 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 005B486C add esp, 0x04
    if (c.eax != 0) {  // 005B4871 jz 0x005B48A9
        c.edx = R32(c.esp + 0x14u);  // 005B4873 mov edx, [esp+0x14]
        W32(c.eax + 0x4u, c.edx);  // 005B4877 mov [eax+0x04], edx
        c.edx = R32(c.esp + 0x1Cu);  // 005B487A mov edx, [esp+0x1C]
        W32(c.eax, 0x805454u);  // 005B487E mov dword ptr [eax], 0x805454
        W32(c.eax + 0x8u, c.ecx);  // 005B4884 mov [eax+0x08], ecx
        c.edx = R32(c.edx);  // 005B4887 mov edx, [edx]
        Push(c, c.esi);  // 005B4889 push esi
        c.esi = R32(c.esp + 0x24u);  // 005B488A mov esi, [esp+0x24]
        W32(c.eax + 0xCu, c.edx);  // 005B488E mov [eax+0x0C], edx
        Push(c, c.edi);  // 005B4891 push edi
        c.edi = R32(c.esi);  // 005B4892 mov edi, [esi]
        c.edx = c.eax + 0x10u;  // 005B4894 lea edx, [eax+0x10]
        W32(c.edx, c.edi);  // 005B4897 mov [edx], edi
        c.edi = R32(c.esi + 0x4u);  // 005B4899 mov edi, [esi+0x04]
        W32(c.edx + 0x4u, c.edi);  // 005B489C mov [edx+0x04], edi
        c.esi = R32(c.esi + 0x8u);  // 005B489F mov esi, [esi+0x08]
        c.edi = Pop(c);  // 005B48A2 pop edi
        W32(c.edx + 0x8u, c.esi);  // 005B48A3 mov [edx+0x08], esi
        c.esi = Pop(c);  // 005B48A6 pop esi
        goto loc_005B48AB;  // 005B48A7 jmp 0x005B48AB
    }
    c.eax = 0u;  // 005B48A9 xor eax, eax
loc_005B48AB:
    c.edx = R32(c.esp + 0x4u);  // 005B48AB mov edx, [esp+0x04]
    Push(c, c.edx);  // 005B48AF push edx
    c.edx = R32(c.esp + 0xCu);  // 005B48B0 mov edx, [esp+0x0C]
    Push(c, c.eax);  // 005B48B4 push eax
    c.eax = R32(c.esp + 0x18u);  // 005B48B5 mov eax, [esp+0x18]
    Push(c, c.ecx);  // 005B48B9 push ecx
    c.ecx = R32(c.esp + 0x18u);  // 005B48BA mov ecx, [esp+0x18]
    Push(c, c.eax);  // 005B48BE push eax
    Push(c, c.ecx);  // 005B48BF push ecx
    Push(c, c.edx);  // 005B48C0 push edx
    CallAt(c, R32(0x92216Cu), 0x005B48C7);  // 005B48C1 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005B48C7 add esp, 0x18
    return Ret(c);  // 005B48CA ret
}

// BroLvl_liberator_SendMessageC (005B48D0): a text built and sent (0x92214C); calls ScriptString_FromRep, ScriptString_SetText, ScriptString_AppendText, ScriptString_Release; the script interface's 0x92214C; an SEH frame
void BroLvl_liberator_SendMessageC(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 005B48D0 push 0xFFFFFFFF
    Push(c, 0x34DFC8u);  // 005B48D2 push 0x34DFC8
    c.eax = R32(c.fs_base);  // 005B48D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005B48DD push eax
    W32(c.fs_base, c.esp);  // 005B48DE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 005B48E5 push ecx
    Push(c, 0x0u);  // 005B48E6 push 0x00
    c.ecx = c.esp + 0x4u;  // 005B48E8 lea ecx, [esp+0x04]
    CallAt(c, 0x0011D5D0, 0x005B48F1);  // 005B48EC call 0x0011D5D0
    c.eax = R32(c.esp + 0x14u);  // 005B48F1 mov eax, [esp+0x14]
    c.eax = R32(c.eax);  // 005B48F5 mov eax, [eax]
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 005B48F9 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 005B4901 jz 0x005B4908
        c.eax = c.eax + 0x6u;  // 005B4903 add eax, 0x06
        goto loc_005B490A;  // 005B4906 jmp 0x005B490A
    }
    c.eax = 0u;  // 005B4908 xor eax, eax
loc_005B490A:
    Push(c, c.eax);  // 005B490A push eax
    c.ecx = c.esp + 0x4u;  // 005B490B lea ecx, [esp+0x04]
    CallAt(c, 0x0011DD20, 0x005B4914);  // 005B490F call 0x0011DD20
    c.ecx = R32(c.esp + 0x18u);  // 005B4914 mov ecx, [esp+0x18]
    Push(c, c.ecx);  // 005B4918 push ecx
    c.ecx = c.esp + 0x4u;  // 005B4919 lea ecx, [esp+0x04]
    CallAt(c, 0x0011EBC0, 0x005B4922);  // 005B491D call 0x0011EBC0
    c.eax = R32(c.esp);  // 005B4922 mov eax, [esp]
    if (c.eax != 0) {  // 005B4927 jz 0x005B492E
        c.eax = c.eax + 0x6u;  // 005B4929 add eax, 0x06
        goto loc_005B4930;  // 005B492C jmp 0x005B4930
    }
    c.eax = 0u;  // 005B492E xor eax, eax
loc_005B4930:
    Push(c, c.eax);  // 005B4930 push eax
    CallAt(c, R32(0x92214Cu), 0x005B4937);  // 005B4931 call [0x0092214C]
    c.esp = c.esp + 0x4u;  // 005B4937 add esp, 0x04
    c.ecx = c.esp;  // 005B493A lea ecx, [esp]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 005B493D mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005B494A);  // 005B4945 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 005B494A mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 005B494E mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 005B4955 add esp, 0x10
    return Ret(c);  // 005B4958 ret
}

// BroLvl_liberator_SendMessageD (005B4960): a text built and sent (0x92214C); calls ScriptString_FromRep, ScriptString_SetText, ScriptString_AppendText, ScriptString_Release; the script interface's 0x92214C; an SEH frame
void BroLvl_liberator_SendMessageD(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 005B4960 push 0xFFFFFFFF
    Push(c, 0x34DFC8u);  // 005B4962 push 0x34DFC8
    c.eax = R32(c.fs_base);  // 005B4967 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005B496D push eax
    W32(c.fs_base, c.esp);  // 005B496E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 005B4975 push ecx
    Push(c, 0x0u);  // 005B4976 push 0x00
    c.ecx = c.esp + 0x4u;  // 005B4978 lea ecx, [esp+0x04]
    CallAt(c, 0x0011D5D0, 0x005B4981);  // 005B497C call 0x0011D5D0
    c.eax = R32(c.esp + 0x14u);  // 005B4981 mov eax, [esp+0x14]
    c.eax = R32(c.eax);  // 005B4985 mov eax, [eax]
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 005B4989 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 005B4991 jz 0x005B4998
        c.eax = c.eax + 0x6u;  // 005B4993 add eax, 0x06
        goto loc_005B499A;  // 005B4996 jmp 0x005B499A
    }
    c.eax = 0u;  // 005B4998 xor eax, eax
loc_005B499A:
    Push(c, c.eax);  // 005B499A push eax
    c.ecx = c.esp + 0x4u;  // 005B499B lea ecx, [esp+0x04]
    CallAt(c, 0x0011DD20, 0x005B49A4);  // 005B499F call 0x0011DD20
    c.ecx = R32(c.esp + 0x18u);  // 005B49A4 mov ecx, [esp+0x18]
    c.eax = R32(c.ecx);  // 005B49A8 mov eax, [ecx]
    if (c.eax != 0) {  // 005B49AC jz 0x005B49B3
        c.eax = c.eax + 0x6u;  // 005B49AE add eax, 0x06
        goto loc_005B49B5;  // 005B49B1 jmp 0x005B49B5
    }
    c.eax = 0u;  // 005B49B3 xor eax, eax
loc_005B49B5:
    Push(c, c.eax);  // 005B49B5 push eax
    c.ecx = c.esp + 0x4u;  // 005B49B6 lea ecx, [esp+0x04]
    CallAt(c, 0x0011EBC0, 0x005B49BF);  // 005B49BA call 0x0011EBC0
    c.edx = R32(c.esp + 0x1Cu);  // 005B49BF mov edx, [esp+0x1C]
    Push(c, c.edx);  // 005B49C3 push edx
    c.ecx = c.esp + 0x4u;  // 005B49C4 lea ecx, [esp+0x04]
    CallAt(c, 0x0011EBC0, 0x005B49CD);  // 005B49C8 call 0x0011EBC0
    c.eax = R32(c.esp);  // 005B49CD mov eax, [esp]
    if (c.eax != 0) {  // 005B49D2 jz 0x005B49D9
        c.eax = c.eax + 0x6u;  // 005B49D4 add eax, 0x06
        goto loc_005B49DB;  // 005B49D7 jmp 0x005B49DB
    }
    c.eax = 0u;  // 005B49D9 xor eax, eax
loc_005B49DB:
    Push(c, c.eax);  // 005B49DB push eax
    CallAt(c, R32(0x92214Cu), 0x005B49E2);  // 005B49DC call [0x0092214C]
    c.esp = c.esp + 0x4u;  // 005B49E2 add esp, 0x04
    c.ecx = c.esp;  // 005B49E5 lea ecx, [esp]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 005B49E8 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005B49F5);  // 005B49F0 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 005B49F5 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 005B49F9 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 005B4A00 add esp, 0x10
    return Ret(c);  // 005B4A03 ret
}

// BroLvl_liberator_AssignVec3Array (005B4CD0): a vector array reassigned (FUN_005b4350); calls FUN_005b4350, Scr_Free; a loop; ret 0x4
void BroLvl_liberator_AssignVec3Array(X86Context& c) {
    Push(c, c.ecx);  // 005B4CD0 push ecx
    Push(c, c.esi);  // 005B4CD1 push esi
    c.esi = c.ecx;  // 005B4CD2 mov esi, ecx
    c.eax = R32(c.esi + 0x8u);  // 005B4CD4 mov eax, [esi+0x08]
    if (c.eax < R32(c.esi + 0x4u)) goto loc_005B4D3D;  // 005B4CDA jb 0x005B4D3D
    Push(c, c.ebx);  // 005B4CDC push ebx
    c.ebx = c.eax + 0x4u;  // 005B4CDD lea ebx, [eax+0x04]
    Push(c, c.edi);  // 005B4CE0 push edi
    c.eax = c.eax + 1u;  // 005B4CE1 inc eax
    Push(c, c.eax);  // 005B4CE2 push eax
    Push(c, c.ebx);  // 005B4CE3 push ebx
    c.ecx = c.esi;  // 005B4CE4 mov ecx, esi
    W32(c.esp + 0x14u, c.ebx);  // 005B4CE6 mov [esp+0x14], ebx
    CallAt(c, 0x005B4350, 0x005B4CEF);  // 005B4CEA call 0x005B4350
    c.edi = c.eax;  // 005B4CEF mov edi, eax
    c.eax = R32(c.esi + 0x8u);  // 005B4CF1 mov eax, [esi+0x08]
    c.ecx = 0u;  // 005B4CF4 xor ecx, ecx
    if (int32_t(c.eax) == 0) goto loc_005B4D27;  // 005B4CF8 jbe 0x005B4D27
    c.eax = 0u;  // 005B4CFA xor eax, eax
    Push(c, c.ebp);  // 005B4CFC push ebp
    c.ecx = c.ecx;  // 005B4CFD lea ecx, [ecx]
loc_005B4D00:
    c.edx = R32(c.esi);  // 005B4D00 mov edx, [esi]
    c.edx = c.edx + c.eax;  // 005B4D02 add edx, eax
    c.ebp = R32(c.edx);  // 005B4D04 mov ebp, [edx]
    c.ebx = c.eax + c.edi * 1;  // 005B4D06 lea ebx, [eax+edi*1]
    W32(c.ebx, c.ebp);  // 005B4D09 mov [ebx], ebp
    c.ebp = R32(c.edx + 0x4u);  // 005B4D0B mov ebp, [edx+0x04]
    W32(c.ebx + 0x4u, c.ebp);  // 005B4D0E mov [ebx+0x04], ebp
    c.edx = R32(c.edx + 0x8u);  // 005B4D11 mov edx, [edx+0x08]
    W32(c.ebx + 0x8u, c.edx);  // 005B4D14 mov [ebx+0x08], edx
    c.edx = R32(c.esi + 0x8u);  // 005B4D17 mov edx, [esi+0x08]
    c.ecx = c.ecx + 1u;  // 005B4D1A inc ecx
    c.eax = c.eax + 0xCu;  // 005B4D1B add eax, 0x0C
    if (c.ecx < c.edx) goto loc_005B4D00;  // 005B4D20 jb 0x005B4D00
    c.ebx = R32(c.esp + 0x10u);  // 005B4D22 mov ebx, [esp+0x10]
    c.ebp = Pop(c);  // 005B4D26 pop ebp
loc_005B4D27:
    c.eax = R32(c.esi);  // 005B4D27 mov eax, [esi]
    if (c.eax != 0) {  // 005B4D2B jz 0x005B4D36
        Push(c, c.eax);  // 005B4D2D push eax
        CallAt(c, 0x002F5E10, 0x005B4D33);  // 005B4D2E call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005B4D33 add esp, 0x04
    }
    W32(c.esi, c.edi);  // 005B4D36 mov [esi], edi
    c.edi = Pop(c);  // 005B4D38 pop edi
    W32(c.esi + 0x4u, c.ebx);  // 005B4D39 mov [esi+0x04], ebx
    c.ebx = Pop(c);  // 005B4D3C pop ebx
loc_005B4D3D:
    c.eax = R32(c.esi + 0x8u);  // 005B4D3D mov eax, [esi+0x08]
    c.ecx = R32(c.esi);  // 005B4D40 mov ecx, [esi]
    c.eax = c.eax + c.eax * 2;  // 005B4D42 lea eax, [eax+eax*2]
    c.edx = c.ecx + c.eax * 4;  // 005B4D45 lea edx, [ecx+eax*4]
    c.eax = R32(c.esp + 0xCu);  // 005B4D48 mov eax, [esp+0x0C]
    c.ecx = R32(c.eax);  // 005B4D4C mov ecx, [eax]
    W32(c.edx, c.ecx);  // 005B4D4E mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 005B4D50 mov ecx, [eax+0x04]
    W32(c.edx + 0x4u, c.ecx);  // 005B4D53 mov [edx+0x04], ecx
    c.eax = R32(c.eax + 0x8u);  // 005B4D56 mov eax, [eax+0x08]
    W32(c.edx + 0x8u, c.eax);  // 005B4D59 mov [edx+0x08], eax
    W32(c.esi + 0x8u, R32(c.esi + 0x8u) + 1u);  // 005B4D5C inc [esi+0x08]
    c.esi = Pop(c);  // 005B4D5F pop esi
    c.ecx = Pop(c);  // 005B4D60 pop ecx
    return Ret(c, 0x4);  // 005B4D61 ret 0x04
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00567150) { decomp::BroLvl_liberator_Call922230(ctx); }
DECOMP_FUNC(00567380) { decomp::BroLvl_liberator_Call922A18(ctx); }
DECOMP_FUNC(00567390) { decomp::BroLvl_liberator_Call92239C(ctx); }
DECOMP_FUNC(005675D0) { decomp::LevelScript_liberator_AnimHandles_liberator_tanker(ctx); }
DECOMP_FUNC(00567620) { decomp::LevelScript_liberator_AnimHandles_generic_human(ctx); }
DECOMP_FUNC(005678C0) { decomp::LevelScript_liberator_AnimHandle_GetSet(ctx); }
DECOMP_FUNC(00567960) { decomp::LevelScript_liberator_AnimHandle_GetSet_Lookup(ctx); }
DECOMP_FUNC(005688A0) { decomp::BroLvl_liberator_MissionFailDisobeyed(ctx); }
DECOMP_FUNC(00568D10) { decomp::BroLvl_liberator_Part568D10(ctx); }
DECOMP_FUNC(00568EC0) { decomp::BroLvl_liberator_FlyingConvoy(ctx); }
DECOMP_FUNC(005691E0) { decomp::BroLvl_liberator_DiveSound(ctx); }
DECOMP_FUNC(00569A20) { decomp::BroLvl_liberator_GetDirectionNodes(ctx); }
DECOMP_FUNC(0056ADA0) { decomp::ScrField_h226a4d8b_LIBEATOR(ctx); }
DECOMP_FUNC(0056BBB0) { decomp::ScrField_h6229c1e2_Set_LIBEATOR(ctx); }
DECOMP_FUNC(0056BBF0) { decomp::ScrField_h00000c44_IsDefined_LIBEATOR(ctx); }
DECOMP_FUNC(0056C7F0) { decomp::BroLvl_liberator_CheckNoLock(ctx); }
DECOMP_FUNC(0056CD50) { decomp::BroLvl_liberator_ShipWakes(ctx); }
DECOMP_FUNC(0056D790) { decomp::BroLvl_liberator_ShipSmoke(ctx); }
DECOMP_FUNC(0056DA30) { decomp::BroLvl_liberator_SetBomberKeyFields(ctx); }
DECOMP_FUNC(0056DD30) { decomp::BroLvl_liberator_SetBombPitch(ctx); }
DECOMP_FUNC(0056F060) { decomp::Scr_StartThread_ent_i_f_LIBEATOR(ctx); }
DECOMP_FUNC(00570E40) { decomp::BroLvl_liberator_SetKeyFieldsFromDefaults(ctx); }
DECOMP_FUNC(00572390) { decomp::BroLvl_liberator_FighterSmokeTrail(ctx); }
DECOMP_FUNC(005744F0) { decomp::BroLvl_liberator_ThreadImport5744F0(ctx); }
DECOMP_FUNC(00574560) { decomp::BroLvl_liberator_SetVecKeyField(ctx); }
DECOMP_FUNC(00574720) { decomp::BroLvl_liberator_SetDistKeyField(ctx); }
DECOMP_FUNC(00574850) { decomp::LevelScript_liberator_CallFunctionByHash(ctx); }
DECOMP_FUNC(00575140) { decomp::BroLvl_liberator_DeleteGarbage(ctx); }
DECOMP_FUNC(005756C8) { decomp::BroLvl_liberator_StartThreadLoop(ctx); }
DECOMP_FUNC(00576A2D) { decomp::BroLvl_liberator_ThreadLoop576A2D(ctx); }
DECOMP_FUNC(00577580) { decomp::BroLvl_liberator_SpawnScriptOriginKey(ctx); }
DECOMP_FUNC(00579240) { decomp::BroLvl_liberator_SpawnWithFlags(ctx); }
DECOMP_FUNC(005794F0) { decomp::BroLvl_liberator_ReserveIntArrays(ctx); }
DECOMP_FUNC(00579570) { decomp::BroLvl_liberator_FindTarget(ctx); }
DECOMP_FUNC(005798C0) { decomp::BroLvl_liberator_InitAceStarts(ctx); }
DECOMP_FUNC(00579A70) { decomp::BroLvl_liberator_InitBombTargets(ctx); }
DECOMP_FUNC(0057AE40) { decomp::BroLvl_liberator_InitBombTargets_Threads(ctx); }
DECOMP_FUNC(0057CC20) { decomp::BroLvl_liberator_FighterFlyby(ctx); }
DECOMP_FUNC(0057CED0) { decomp::BroLvl_liberator_FighterBuzzFlyby(ctx); }
DECOMP_FUNC(0057F150) { decomp::BroLvl_liberator_Call922568(ctx); }
DECOMP_FUNC(0057F3D0) { decomp::BroLvl_liberator_BombbayWind(ctx); }
DECOMP_FUNC(005817C0) { decomp::BroLvl_liberator_UseSettings(ctx); }
DECOMP_FUNC(00581D50) { decomp::BroLvl_liberator_PlayWindDamageSounds(ctx); }
DECOMP_FUNC(005820C0) { decomp::BroLvl_liberator_SpawnSetFields(ctx); }
DECOMP_FUNC(005824E7) { decomp::BroLvl_liberator_ThreadLoop5824E7(ctx); }
DECOMP_FUNC(005831C0) { decomp::BroLvl_liberator_ZerstorerThread(ctx); }
DECOMP_FUNC(005832B0) { decomp::BroLvl_liberator_DirectionNodeArrays(ctx); }
DECOMP_FUNC(00587A50) { decomp::BroLvl_liberator_CreateMe323NoseTurret(ctx); }
DECOMP_FUNC(00588B20) { decomp::BroLvl_liberator_FighterFireTrail(ctx); }
DECOMP_FUNC(00589CB0) { decomp::BroLvl_liberator_Call922568Thread(ctx); }
DECOMP_FUNC(0058DF10) { decomp::BroLvl_liberator_SpawnAllSetFields(ctx); }
DECOMP_FUNC(0058E0C0) { decomp::BroLvl_liberator_RandomKeyThread(ctx); }
DECOMP_FUNC(005925B0) { decomp::BroLvl_liberator_Fw190Attack_Tail(ctx); }
DECOMP_FUNC(005958A0) { decomp::BroLvl_liberator_IntroBuzz12Nodes(ctx); }
DECOMP_FUNC(00595938) { decomp::BroLvl_liberator_IntroBuzz12Nodes_B(ctx); }
DECOMP_FUNC(00595A50) { decomp::BroLvl_liberator_IntroBuzz6Nodes(ctx); }
DECOMP_FUNC(00595AE8) { decomp::BroLvl_liberator_IntroBuzz6Nodes_B(ctx); }
DECOMP_FUNC(00599300) { decomp::BroLvl_liberator_SetupFlightDirections(ctx); }
DECOMP_FUNC(00599830) { decomp::BroLvl_liberator_InvisibleTurret(ctx); }
DECOMP_FUNC(0059A8D0) { decomp::BroLvl_liberator_ThreadImport59A8D0(ctx); }
DECOMP_FUNC(0059C120) { decomp::BroLvl_liberator_BombImpacts_Directions(ctx); }
DECOMP_FUNC(0059C580) { decomp::BroLvl_liberator_BombTargetDamaged(ctx); }
DECOMP_FUNC(005AB670) { decomp::BroLvl_liberator_MoveThread(ctx); }
DECOMP_FUNC(005B3C80) { decomp::LevelScript_liberator_Main(ctx); }
DECOMP_FUNC(005B41B0) { decomp::ScriptKeyTable_SetVector(ctx); }
DECOMP_FUNC(005B4230) { decomp::AeThreadFunctor3_ent_i_vec_Invoke(ctx); }
DECOMP_FUNC(005B4310) { decomp::AeThreadFunctor3_ent_ent_vec_Invoke(ctx); }
DECOMP_FUNC(005B4350) { decomp::BroLvl_liberator_AllocVec3s(ctx); }
DECOMP_FUNC(005B43B0) { decomp::BroLvl_liberator_PrintTextA(ctx); }
DECOMP_FUNC(005B4430) { decomp::BroLvl_liberator_PrintTextB(ctx); }
DECOMP_FUNC(005B44B0) { decomp::BroLvl_liberator_SendMessageA(ctx); }
DECOMP_FUNC(005B4620) { decomp::Scr_StartThread_ent_i_vec_LIBEATOR(ctx); }
DECOMP_FUNC(005B4720) { decomp::BroLvl_liberator_SendMessageB(ctx); }
DECOMP_FUNC(005B47B0) { decomp::BroLvl_liberator_PrintAndSendMessage(ctx); }
DECOMP_FUNC(005B4860) { decomp::Scr_StartThread_ent_ent_vec_LIBEATOR(ctx); }
DECOMP_FUNC(005B48D0) { decomp::BroLvl_liberator_SendMessageC(ctx); }
DECOMP_FUNC(005B4960) { decomp::BroLvl_liberator_SendMessageD(ctx); }
DECOMP_FUNC(005B4CD0) { decomp::BroLvl_liberator_AssignVec3Array(ctx); }
