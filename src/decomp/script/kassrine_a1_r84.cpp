// script / KASSRINE mission section, agent 1 round 84: kassrine level script functions (one per code shape; the functions of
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

// BroLvl_kasserine_Event2Dialogue_Wait_53C8F0 (0053C8F0): the texts KAS_E02L01_BLO_HeyWereLoo, KAS_E02L02_SOL_GETDOWNARE, KAS_E02L03_KEL_GuessThisI, KAS_E02L03A_SOL_GETUPONTH, KAS_E02L06_BLO_WeGotCompa, KAS_E02L04_KEL_TheyreMovi, KAS_E02L08_LMG_KRAUTSMOVI, KAS_E02L09_KEL_ManDownMed, KAS_E02L10_KEL_SomebodyGe, KAS_E02LAB_BLO_Getupstair, KAS_E02L11_BLO_WeNeedSupp, KAS_E02L11a_BLO_TakeThatY, KAS_E02L13_SGT_HAWKINSISU, KAS_E03L02_BLO_ComeOnCome, KAS_E03L03_BLO_TheresTheS, KAS_E03L03a_MED_HangInThe, KAS_E03L03b_MED_StayWithM, KAS_E03L03c_MED_LookinGoo, KAS_E03L03d_HAW_ThatHouse, KAS_E03L03e_DEN_Clear, KAS_E03L03f_HAW_Outstandi, KAS_E03L03g_HAW_WeCouldRe, KAS_E03L04a_KEL_Sniper, KAS_E03L04_DEN_HAWKSBEENH, KAS_E03L04b_BLO_Whereishe, Kas_E03L06_KEL_WhatDoWeDo, KAS_E03L05_BLO_TheyrePinn, KAS_E03L07_DEN_SargeIsDow, Kas_E03L08_KEL_OhGod, KAS_E03L09_BLO_OkayYouGo, KAS_E03L10_MED_AlrightTak, KAS_E03L11_DEN_WheresThat, KAS_E03L12_BLO_WereSendin, KAS_E03L13_DEN_ComeOnWhat, KAS_E03L14_BLO_OkayGetOve, KAS_E03L16_BLO_ISeeImHesU, KAS_E03L16a_BLO_Youreabet, KAS_E03L16b_DEN_Younailed, KAS_E03L17_DEN_WhatAreYou, KAS_E03L18_DEN_BoutTime, KAS_E03L19_DEN_WhatTheHec, KAS_E03L20_HAW_DammitScre, KAS_E03L21_HAW_WeCantStay, KAS_E03L22_HAW_GetBackInt, KAS_E04L02_HAW_ThoseDamnR, KAS_E04L03_BLO_ICouldDoWi, KAS_E04L04_HAW_TheyreHole, KAS_E04L05_HAW_TakeDenle, KAS_E04L06_HAW_MakeSureYo, BAN_BLO_IthinkImightact, KAS_E05LAD_BLO_Getem, KAS_E05L07_DEN_MoveUpStay, KAS_E05L06_DEN_KrautsDead, KAS_E05LAF_DEN_Keeponem, KAS_E05LAG_BLO_Wegottakno, KAS_E05LAH_DEN_Wegottashu, KAS_E05LAJ_DEN_Looktheret, KAS_E05LAK_BLO_Placesomec, KAS_E05L09_DEN_Yeeeeehhaa, KAS_E05L10_BLO_LetsKeepMo, KAS_E05L11_DEN_Hustle, KAS_E06L01_DEN_WeGotEmOnT, KAS_E06L03_BLO_WeDidItThi, KAS_E06L03a_KEL_IhopeourD, KAS_E06_MXBG_TankChase, KAS_E06L03b_HAW_Ithinkweg, KAS_E06L04_BLO_AwCrap, KAS_E06L05_DEN_PANZERS, KAS_E06L07_BLO_FallBackFA, KAS_E06L06_DEN_MOVENOWRUN, Kas_E06L10_KEL_WereInTrou, KAS_E06L08_BLO_MoveMoveMo, Kas_E06L11_KEL_FALLBACKNO, Kas_E06L15_KEL_ComeOnWere, KAS_E06L18_DEN_GetBackWat, KAS_E06L17_BLO_WellGoArou, KAS_E06L23_BLO_MoreKrauts, KAS_E06L20_BLO_WeHaveToKe, KAS_E06L24_BLO_WatchOutFo, KAS_E06L27_BLO_WereCutOff, KAS_E06L29_DEN_WereDeadMe, KAS_E06L31_BLO_WeGotNowhe, KAS_E06L32_DEN_ThattaWayU, KAS_ADDL02_SOL_Chargesse, KAS_ADDL01_SOL_Chargepla, KAS_E06L30_BLO_WeGottaMov, KAS_E07L02_DEN_WereAlmost, KAS_E07L03_DEN_PushThroug, KAS_E07L05_DEN_RUN, KAS_E07L06_KEL_UpAndOver, KAS_E07L07_BLO_PanzersRig, KAS_E08L01_HAW_GetIntoThe, KAS_E08L02_HAW_GetInCmon; calls Scr_Wait, ScriptString_FromText, ScrIface_Call20C_Zero, ScriptString_Release, BroLvl_prologue_DynArray_At_Resize, ScrObj_GetHandle_B90, ScrVec_Call22B20, Scr_StartThread_ent_str_f_ORAN_4B0950; the script interface's 0x922558, 0x9221A4; an SEH frame
void BroLvl_kasserine_Event2Dialogue_Wait_53C8F0(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0053C8F0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0053C8F6 push 0xFFFFFFFF
    Push(c, 0x34A422u);  // 0053C8F8 push 0x34A422
    Push(c, c.eax);  // 0053C8FD push eax
    c.eax = R32(c.esp + 0x1Cu);  // 0053C8FE mov eax, [esp+0x1C]
    W32(c.fs_base, c.esp);  // 0053C902 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x198u;  // 0053C909 sub esp, 0x198
    Push(c, c.ebx);  // 0053C90F push ebx
    Push(c, c.esi);  // 0053C910 push esi
    Push(c, c.edi);  // 0053C911 push edi
    Push(c, c.eax);  // 0053C912 push eax
    CallAt(c, 0x0011E4F0, 0x0053C918);  // 0053C913 call 0x0011E4F0
    c.eax = R32(c.esp + 0x1BCu);  // 0053C918 mov eax, [esp+0x1BC]
    c.esp = c.esp + 0x4u;  // 0053C91F add esp, 0x04
    c.eax = c.eax - 1u;  // 0053C922 dec eax
    if (c.eax > 0x6u) goto loc_0053EC0A;  // 0053C926 jnbe 0x0053EC0A
    switch (R32(c.eax * 4 + 0x53EC24u)) {  // 0053C92C jmp [eax*4+0x53EC24]
    case 0x53C933u: goto loc_0053C933;
    case 0x53CE82u: goto loc_0053CE82;
    case 0x53EC0Au: goto loc_0053EC0A;
    case 0x53DBACu: goto loc_0053DBAC;
    case 0x53DEE7u: goto loc_0053DEE7;
    case 0x53E8CDu: goto loc_0053E8CD;
    default: return Jump(c, R32(c.eax * 4 + 0x53EC24u));
    }
loc_0053C933:
    c.eax = R32(c.esp + 0x1BCu);  // 0053C933 mov eax, [esp+0x1BC]
    ua = c.eax;
    c.ebx = 0x1u;  // 0053C93C mov ebx, 0x01
    if (ua == 0) {  // 0053C941 jnz 0x0053CA9E
        c.ecx = R32(0x921E04u);  // 0053C947 mov ecx, [0x00921E04]
        W8(c.ecx + 0x954u, uint8_t((c.ebx & 0xFF)));  // 0053C94D mov byte ptr [ecx+0x954], bl
        Push(c, 0x80372Cu);  // 0053C953 push 0x80372C
        c.ecx = c.esp + 0x174u;  // 0053C958 lea ecx, [esp+0x174]
        CallAt(c, 0x0011EB50, 0x0053C964);  // 0053C95F call 0x0011EB50
        c.eax = R32(0x921E04u);  // 0053C964 mov eax, [0x00921E04]
        c.edx = c.esp + 0x170u;  // 0053C969 lea edx, [esp+0x170]
        Push(c, c.edx);  // 0053C970 push edx
        c.eax = c.eax + 0x860u;  // 0053C971 add eax, 0x860
        Push(c, c.eax);  // 0053C976 push eax
        W32(c.esp + 0x1B4u, 0x0u);  // 0053C977 mov dword ptr [esp+0x1B4], 0x00
        CallAt(c, 0x0011B4B0, 0x0053C987);  // 0053C982 call 0x0011B4B0
        c.esi = c.esi | 0xFFFFFFFFu;  // 0053C987 or esi, 0xFFFFFFFF
        c.esp = c.esp + 0x8u;  // 0053C98A add esp, 0x08
        c.ecx = c.esp + 0x170u;  // 0053C98D lea ecx, [esp+0x170]
        W32(c.esp + 0x1ACu, c.esi);  // 0053C994 mov [esp+0x1AC], esi
        CallAt(c, 0x0011D640, 0x0053C9A0);  // 0053C99B call 0x0011D640
        Push(c, 0x40000000u);  // 0053C9A0 push 0x40000000
        CallAt(c, 0x0011E4F0, 0x0053C9AA);  // 0053C9A5 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 0053C9AA add esp, 0x04
        Push(c, 0x803710u);  // 0053C9AD push 0x803710
        c.ecx = c.esp + 0x16Cu;  // 0053C9B2 lea ecx, [esp+0x16C]
        CallAt(c, 0x0011EB50, 0x0053C9BE);  // 0053C9B9 call 0x0011EB50
        c.ecx = c.esp + 0x168u;  // 0053C9BE lea ecx, [esp+0x168]
        Push(c, c.ecx);  // 0053C9C5 push ecx
        c.ecx = R32(0x921E04u);  // 0053C9C6 mov ecx, [0x00921E04]
        Push(c, c.ebx);  // 0053C9CC push ebx
        c.ecx = c.ecx + 0x884u;  // 0053C9CD add ecx, 0x884
        W32(c.esp + 0x1B4u, c.ebx);  // 0053C9D3 mov [esp+0x1B4], ebx
        CallAt(c, 0x0045CB70, 0x0053C9DF);  // 0053C9DA call 0x0045CB70
        Push(c, c.eax);  // 0053C9DF push eax
        CallAt(c, 0x0011B4B0, 0x0053C9E5);  // 0053C9E0 call 0x0011B4B0
        c.esp = c.esp + 0x8u;  // 0053C9E5 add esp, 0x08
        c.ecx = c.esp + 0x168u;  // 0053C9E8 lea ecx, [esp+0x168]
        W32(c.esp + 0x1ACu, c.esi);  // 0053C9EF mov [esp+0x1AC], esi
        CallAt(c, 0x0011D640, 0x0053C9FB);  // 0053C9F6 call 0x0011D640
        Push(c, 0x3FE66666u);  // 0053C9FB push 0x3FE66666
        CallAt(c, 0x0011E4F0, 0x0053CA05);  // 0053CA00 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 0053CA05 add esp, 0x04
        Push(c, 0x8036F4u);  // 0053CA08 push 0x8036F4
        c.ecx = c.esp + 0xD8u;  // 0053CA0D lea ecx, [esp+0xD8]
        CallAt(c, 0x0011EB50, 0x0053CA19);  // 0053CA14 call 0x0011EB50
        c.eax = R32(0x921E04u);  // 0053CA19 mov eax, [0x00921E04]
        c.edx = c.esp + 0xD4u;  // 0053CA1E lea edx, [esp+0xD4]
        Push(c, c.edx);  // 0053CA25 push edx
        c.eax = c.eax + 0x848u;  // 0053CA26 add eax, 0x848
        Push(c, c.eax);  // 0053CA2B push eax
        W32(c.esp + 0x1B4u, 0x2u);  // 0053CA2C mov dword ptr [esp+0x1B4], 0x02
        CallAt(c, 0x0011B4B0, 0x0053CA3C);  // 0053CA37 call 0x0011B4B0
        c.esp = c.esp + 0x8u;  // 0053CA3C add esp, 0x08
        c.ecx = c.esp + 0xD4u;  // 0053CA3F lea ecx, [esp+0xD4]
        W32(c.esp + 0x1ACu, c.esi);  // 0053CA46 mov [esp+0x1AC], esi
        CallAt(c, 0x0011D640, 0x0053CA52);  // 0053CA4D call 0x0011D640
        Push(c, 0x40000000u);  // 0053CA52 push 0x40000000
        CallAt(c, 0x0011E4F0, 0x0053CA5C);  // 0053CA57 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 0053CA5C add esp, 0x04
        Push(c, 0x8036D8u);  // 0053CA5F push 0x8036D8
        c.ecx = c.esp + 0x20u;  // 0053CA64 lea ecx, [esp+0x20]
        CallAt(c, 0x0011EB50, 0x0053CA6D);  // 0053CA68 call 0x0011EB50
        c.ecx = c.esp + 0x1Cu;  // 0053CA6D lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 0053CA71 push ecx
        c.ecx = R32(0x921E04u);  // 0053CA72 mov ecx, [0x00921E04]
        Push(c, c.ebx);  // 0053CA78 push ebx
        c.ecx = c.ecx + 0x884u;  // 0053CA79 add ecx, 0x884
        W32(c.esp + 0x1B4u, 0x3u);  // 0053CA7F mov dword ptr [esp+0x1B4], 0x03
        CallAt(c, 0x0045CB70, 0x0053CA8F);  // 0053CA8A call 0x0045CB70
        Push(c, c.eax);  // 0053CA8F push eax
        CallAt(c, 0x0011B4B0, 0x0053CA95);  // 0053CA90 call 0x0011B4B0
        c.ecx = c.esp + 0x24u;  // 0053CA95 lea ecx, [esp+0x24]
        goto loc_0053E7CD;  // 0053CA99 jmp 0x0053E7CD
    }
    if (c.eax == c.ebx) {  // 0053CAA0 jnz 0x0053CAFA
        c.eax = R32(0x921E04u);  // 0053CAA2 mov eax, [0x00921E04]
        Push(c, 0x8036BCu);  // 0053CAA7 push 0x8036BC
        c.ecx = c.esp + 0x138u;  // 0053CAAC lea ecx, [esp+0x138]
        W8(c.eax + 0x954u, uint8_t((c.ebx & 0xFF)));  // 0053CAB3 mov byte ptr [eax+0x954], bl
        CallAt(c, 0x0011EB50, 0x0053CABE);  // 0053CAB9 call 0x0011EB50
        c.edx = R32(0x921E04u);  // 0053CABE mov edx, [0x00921E04]
        c.ecx = c.esp + 0x134u;  // 0053CAC4 lea ecx, [esp+0x134]
        Push(c, c.ecx);  // 0053CACB push ecx
        c.edx = c.edx + 0x860u;  // 0053CACC add edx, 0x860
        Push(c, c.edx);  // 0053CAD2 push edx
        W32(c.esp + 0x1B4u, 0x4u);  // 0053CAD3 mov dword ptr [esp+0x1B4], 0x04
        CallAt(c, 0x0011B4B0, 0x0053CAE3);  // 0053CADE call 0x0011B4B0
        W32(c.esp + 0x1B4u, 0xFFFFFFFFu);  // 0053CAE3 mov dword ptr [esp+0x1B4], 0xFFFFFFFF
        c.ecx = c.esp + 0x13Cu;  // 0053CAEE lea ecx, [esp+0x13C]
        goto loc_0053EBE9;  // 0053CAF5 jmp 0x0053EBE9
    }
    if (c.eax == 0x2u) {  // 0053CAFD jnz 0x0053CCDE
        c.ecx = R32(0x921E04u);  // 0053CB03 mov ecx, [0x00921E04]
        W8(c.ecx + 0x954u, uint8_t((c.ebx & 0xFF)));  // 0053CB09 mov byte ptr [ecx+0x954], bl
        Push(c, 0x8036A0u);  // 0053CB0F push 0x8036A0
        c.ecx = c.esp + 0x28u;  // 0053CB14 lea ecx, [esp+0x28]
        CallAt(c, 0x0011EB50, 0x0053CB1D);  // 0053CB18 call 0x0011EB50
        c.eax = R32(0x921E04u);  // 0053CB1D mov eax, [0x00921E04]
        c.edx = c.esp + 0x24u;  // 0053CB22 lea edx, [esp+0x24]
        Push(c, c.edx);  // 0053CB26 push edx
        c.eax = c.eax + 0x848u;  // 0053CB27 add eax, 0x848
        Push(c, c.eax);  // 0053CB2C push eax
        W32(c.esp + 0x1B4u, 0x5u);  // 0053CB2D mov dword ptr [esp+0x1B4], 0x05
        CallAt(c, 0x0011B4B0, 0x0053CB3D);  // 0053CB38 call 0x0011B4B0
        c.esi = c.esi | 0xFFFFFFFFu;  // 0053CB3D or esi, 0xFFFFFFFF
        c.esp = c.esp + 0x8u;  // 0053CB40 add esp, 0x08
        c.ecx = c.esp + 0x24u;  // 0053CB43 lea ecx, [esp+0x24]
        W32(c.esp + 0x1ACu, c.esi);  // 0053CB47 mov [esp+0x1AC], esi
        CallAt(c, 0x0011D640, 0x0053CB53);  // 0053CB4E call 0x0011D640
        Push(c, 0x40000000u);  // 0053CB53 push 0x40000000
        CallAt(c, 0x0011E4F0, 0x0053CB5D);  // 0053CB58 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 0053CB5D add esp, 0x04
        Push(c, 0x803684u);  // 0053CB60 push 0x803684
        c.ecx = c.esp + 0xE0u;  // 0053CB65 lea ecx, [esp+0xE0]
        CallAt(c, 0x0011EB50, 0x0053CB71);  // 0053CB6C call 0x0011EB50
        c.ecx = c.esp + 0xDCu;  // 0053CB71 lea ecx, [esp+0xDC]
        Push(c, c.ecx);  // 0053CB78 push ecx
        c.ecx = R32(0x921E04u);  // 0053CB79 mov ecx, [0x00921E04]
        Push(c, c.ebx);  // 0053CB7F push ebx
        c.ecx = c.ecx + 0x884u;  // 0053CB80 add ecx, 0x884
        W32(c.esp + 0x1B4u, 0x6u);  // 0053CB86 mov dword ptr [esp+0x1B4], 0x06
        CallAt(c, 0x0045CB70, 0x0053CB96);  // 0053CB91 call 0x0045CB70
        Push(c, c.eax);  // 0053CB96 push eax
        CallAt(c, 0x0011B4B0, 0x0053CB9C);  // 0053CB97 call 0x0011B4B0
        c.esp = c.esp + 0x8u;  // 0053CB9C add esp, 0x08
        c.ecx = c.esp + 0xDCu;  // 0053CB9F lea ecx, [esp+0xDC]
        W32(c.esp + 0x1ACu, c.esi);  // 0053CBA6 mov [esp+0x1AC], esi
        CallAt(c, 0x0011D640, 0x0053CBB2);  // 0053CBAD call 0x0011D640
        Push(c, 0x3FA00000u);  // 0053CBB2 push 0x3FA00000
        CallAt(c, 0x0011E4F0, 0x0053CBBC);  // 0053CBB7 call 0x0011E4F0
        c.xmm[0] = X86Xmm{};  // 0053CBBC xorps xmm0, xmm0
        c.ecx = R32(0x921E04u);  // 0053CBBF mov ecx, [0x00921E04]
        c.esp = c.esp + 0x4u;  // 0053CBC5 add esp, 0x04
        c.edx = c.esp + 0x194u;  // 0053CBC8 lea edx, [esp+0x194]
        Push(c, c.edx);  // 0053CBCF push edx
        Push(c, c.ebx);  // 0053CBD0 push ebx
        c.ecx = c.ecx + 0x884u;  // 0053CBD1 add ecx, 0x884
        W32(c.esp + 0x18Cu, c.xmm[0].u[0]);  // 0053CBD7 movss [esp+0x18C], xmm0
        W32(c.esp + 0x190u, c.xmm[0].u[0]);  // 0053CBE0 movss [esp+0x190], xmm0
        W32(c.esp + 0x194u, c.xmm[0].u[0]);  // 0053CBE9 movss [esp+0x194], xmm0
        CallAt(c, 0x0045CB70, 0x0053CBF7);  // 0053CBF2 call 0x0045CB70
        c.ecx = c.eax;  // 0053CBF7 mov ecx, eax
        CallAt(c, 0x00119FA0, 0x0053CBFE);  // 0053CBF9 call 0x00119FA0
        c.eax = R32(c.eax);  // 0053CBFE mov eax, [eax]
        c.ecx = R32(0x921E04u);  // 0053CC00 mov ecx, [0x00921E04]
        c.eax = c.eax + 0x32u;  // 0053CC06 add eax, 0x32
        W32(c.esp + 0xCu, c.eax);  // 0053CC09 mov [esp+0x0C], eax
        { uint32_t ea = (uint32_t)(c.esp + 0xCu); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0053CC0D fild [esp+0x0C]
        Push(c, c.ebx);  // 0053CC11 push ebx
        c.ecx = c.ecx + 0x884u;  // 0053CC12 add ecx, 0x884
        FstpF(c, c.esp + 0x10u);  // 0053CC18 fstp [esp+0x10]
        CallAt(c, 0x0045CB70, 0x0053CC21);  // 0053CC1C call 0x0045CB70
        c.edx = R32(c.esp + 0xCu);  // 0053CC21 mov edx, [esp+0x0C]
        c.eax = R32(c.eax);  // 0053CC25 mov eax, [eax]
        c.ecx = c.esp + 0x184u;  // 0053CC27 lea ecx, [esp+0x184]
        Push(c, c.ecx);  // 0053CC2E push ecx
        Push(c, c.edx);  // 0053CC2F push edx
        Push(c, c.eax);  // 0053CC30 push eax
        CallAt(c, R32(0x922558u), 0x0053CC37);  // 0053CC31 call [0x00922558]
        c.esp = c.esp + 0xCu;  // 0053CC37 add esp, 0x0C
        Push(c, 0x803668u);  // 0053CC3A push 0x803668
        c.ecx = c.esp + 0x30u;  // 0053CC3F lea ecx, [esp+0x30]
        CallAt(c, 0x0011EB50, 0x0053CC48);  // 0053CC43 call 0x0011EB50
        c.ecx = R32(0x921E04u);  // 0053CC48 mov ecx, [0x00921E04]
        c.eax = c.esp + 0x2Cu;  // 0053CC4E lea eax, [esp+0x2C]
        Push(c, c.eax);  // 0053CC52 push eax
        c.ecx = c.ecx + 0x848u;  // 0053CC53 add ecx, 0x848
        Push(c, c.ecx);  // 0053CC59 push ecx
        W32(c.esp + 0x1B4u, 0x7u);  // 0053CC5A mov dword ptr [esp+0x1B4], 0x07
        CallAt(c, 0x0011B4B0, 0x0053CC6A);  // 0053CC65 call 0x0011B4B0
        c.esp = c.esp + 0x8u;  // 0053CC6A add esp, 0x08
        c.ecx = c.esp + 0x2Cu;  // 0053CC6D lea ecx, [esp+0x2C]
        W32(c.esp + 0x1ACu, c.esi);  // 0053CC71 mov [esp+0x1AC], esi
        CallAt(c, 0x0011D640, 0x0053CC7D);  // 0053CC78 call 0x0011D640
        Push(c, 0x40000000u);  // 0053CC7D push 0x40000000
        CallAt(c, 0x0011E4F0, 0x0053CC87);  // 0053CC82 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 0053CC87 add esp, 0x04
        Push(c, 0x80364Cu);  // 0053CC8A push 0x80364C
        c.ecx = c.esp + 0x168u;  // 0053CC8F lea ecx, [esp+0x168]
        CallAt(c, 0x0011EB50, 0x0053CC9B);  // 0053CC96 call 0x0011EB50
        c.eax = R32(0x921E04u);  // 0053CC9B mov eax, [0x00921E04]
        c.edx = c.esp + 0x164u;  // 0053CCA0 lea edx, [esp+0x164]
        Push(c, c.edx);  // 0053CCA7 push edx
        c.eax = c.eax + 0x848u;  // 0053CCA8 add eax, 0x848
        Push(c, c.eax);  // 0053CCAD push eax
        W32(c.esp + 0x1B4u, 0x8u);  // 0053CCAE mov dword ptr [esp+0x1B4], 0x08
        CallAt(c, 0x0011B4B0, 0x0053CCBE);  // 0053CCB9 call 0x0011B4B0
        c.esp = c.esp + 0x8u;  // 0053CCBE add esp, 0x08
        c.ecx = c.esp + 0x164u;  // 0053CCC1 lea ecx, [esp+0x164]
        W32(c.esp + 0x1ACu, c.esi);  // 0053CCC8 mov [esp+0x1AC], esi
        CallAt(c, 0x0011D640, 0x0053CCD4);  // 0053CCCF call 0x0011D640
        Push(c, 0x3FC00000u);  // 0053CCD4 push 0x3FC00000
        goto loc_0053EA01;  // 0053CCD9 jmp 0x0053EA01
    }
    if (c.eax == 0x3u) {  // 0053CCE1 jnz 0x0053CD6E
        c.ecx = R32(0x921E04u);  // 0053CCE7 mov ecx, [0x00921E04]
        c.edx = c.esp + 0x198u;  // 0053CCED lea edx, [esp+0x198]
        Push(c, c.edx);  // 0053CCF4 push edx
        c.ecx = c.ecx + 0x7F8u;  // 0053CCF5 add ecx, 0x7F8
        CallAt(c, 0x00119DA0, 0x0053CD00);  // 0053CCFB call 0x00119DA0
        LoadSS(c, 0, R32(0x83EBF0u));  // 0053CD00 movss xmm0, dword ptr [0x0083EBF0]
        if (!(c.xmm[0].f[0] > F(c.eax + 0x8u))) goto loc_0053EC0A;  // 0053CD0C jbe 0x0053EC0A
        c.eax = R32(0x921E04u);  // 0053CD12 mov eax, [0x00921E04]
        Push(c, 0x803630u);  // 0053CD17 push 0x803630
        c.ecx = c.esp + 0x38u;  // 0053CD1C lea ecx, [esp+0x38]
        W8(c.eax + 0x954u, uint8_t((c.ebx & 0xFF)));  // 0053CD20 mov byte ptr [eax+0x954], bl
        CallAt(c, 0x0011EB50, 0x0053CD2B);  // 0053CD26 call 0x0011EB50
        c.edx = R32(0x921E04u);  // 0053CD2B mov edx, [0x00921E04]
        c.ecx = c.esp + 0x34u;  // 0053CD31 lea ecx, [esp+0x34]
        Push(c, c.ecx);  // 0053CD35 push ecx
        c.edx = c.edx + 0x860u;  // 0053CD36 add edx, 0x860
        Push(c, c.edx);  // 0053CD3C push edx
        W32(c.esp + 0x1B4u, 0x9u);  // 0053CD3D mov dword ptr [esp+0x1B4], 0x09
        CallAt(c, 0x0011B4B0, 0x0053CD4D);  // 0053CD48 call 0x0011B4B0
        c.esp = c.esp + 0x8u;  // 0053CD4D add esp, 0x08
        c.ecx = c.esp + 0x34u;  // 0053CD50 lea ecx, [esp+0x34]
        W32(c.esp + 0x1ACu, 0xFFFFFFFFu);  // 0053CD54 mov dword ptr [esp+0x1AC], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x0053CD64);  // 0053CD5F call 0x0011D640
        Push(c, 0x3F99999Au);  // 0053CD64 push 0x3F99999A
        goto loc_0053EBF6;  // 0053CD69 jmp 0x0053EBF6
    }
    if (c.eax == 0x4u) {  // 0053CD71 jnz 0x0053CDBF
        c.ecx = R32(0x921E04u);  // 0053CD73 mov ecx, [0x00921E04]
        W8(c.ecx + 0x954u, uint8_t((c.ebx & 0xFF)));  // 0053CD79 mov byte ptr [ecx+0x954], bl
        Push(c, 0x803614u);  // 0053CD7F push 0x803614
        c.ecx = c.esp + 0xE8u;  // 0053CD84 lea ecx, [esp+0xE8]
        CallAt(c, 0x0011EB50, 0x0053CD90);  // 0053CD8B call 0x0011EB50
        c.eax = R32(0x921E04u);  // 0053CD90 mov eax, [0x00921E04]
        c.edx = c.esp + 0xE4u;  // 0053CD95 lea edx, [esp+0xE4]
        Push(c, c.edx);  // 0053CD9C push edx
        c.eax = c.eax + 0x860u;  // 0053CD9D add eax, 0x860
        Push(c, c.eax);  // 0053CDA2 push eax
        W32(c.esp + 0x1B4u, 0xAu);  // 0053CDA3 mov dword ptr [esp+0x1B4], 0x0A
        CallAt(c, 0x0011B4B0, 0x0053CDB3);  // 0053CDAE call 0x0011B4B0
        c.ecx = c.esp + 0xECu;  // 0053CDB3 lea ecx, [esp+0xEC]
        goto loc_0053E9E9;  // 0053CDBA jmp 0x0053E9E9
    }
    if (c.eax == 0x5u) {  // 0053CDC2 jnz 0x0053CE14
        c.edx = R32(0x921E04u);  // 0053CDC4 mov edx, [0x00921E04]
        Push(c, 0x8035F8u);  // 0053CDCA push 0x8035F8
        c.ecx = c.esp + 0x40u;  // 0053CDCF lea ecx, [esp+0x40]
        W8(c.edx + 0x954u, uint8_t((c.ebx & 0xFF)));  // 0053CDD3 mov byte ptr [edx+0x954], bl
        CallAt(c, 0x0011EB50, 0x0053CDDE);  // 0053CDD9 call 0x0011EB50
        c.ecx = R32(0x921E04u);  // 0053CDDE mov ecx, [0x00921E04]
        c.eax = c.esp + 0x3Cu;  // 0053CDE4 lea eax, [esp+0x3C]
        Push(c, c.eax);  // 0053CDE8 push eax
        c.ecx = c.ecx + 0x860u;  // 0053CDE9 add ecx, 0x860
        Push(c, c.ecx);  // 0053CDEF push ecx
        W32(c.esp + 0x1B4u, 0xBu);  // 0053CDF0 mov dword ptr [esp+0x1B4], 0x0B
        CallAt(c, 0x0011B4B0, 0x0053CE00);  // 0053CDFB call 0x0011B4B0
        W32(c.esp + 0x1B4u, 0xFFFFFFFFu);  // 0053CE00 mov dword ptr [esp+0x1B4], 0xFFFFFFFF
        c.ecx = c.esp + 0x44u;  // 0053CE0B lea ecx, [esp+0x44]
        goto loc_0053E7D4;  // 0053CE0F jmp 0x0053E7D4
    }
    if (c.eax != 0x6u) goto loc_0053EC0A;  // 0053CE17 jnz 0x0053EC0A
    c.eax = R32(0x921E04u);  // 0053CE1D mov eax, [0x00921E04]
    Push(c, 0x8035DCu);  // 0053CE22 push 0x8035DC
    c.ecx = c.esp + 0x140u;  // 0053CE27 lea ecx, [esp+0x140]
    W8(c.eax + 0x954u, uint8_t((c.ebx & 0xFF)));  // 0053CE2E mov byte ptr [eax+0x954], bl
    CallAt(c, 0x0011EB50, 0x0053CE39);  // 0053CE34 call 0x0011EB50
    c.edx = R32(0x921E04u);  // 0053CE39 mov edx, [0x00921E04]
    c.ecx = c.esp + 0x13Cu;  // 0053CE3F lea ecx, [esp+0x13C]
    Push(c, c.ecx);  // 0053CE46 push ecx
    c.edx = c.edx + 0x86Cu;  // 0053CE47 add edx, 0x86C
    Push(c, c.edx);  // 0053CE4D push edx
    W32(c.esp + 0x1B4u, 0xCu);  // 0053CE4E mov dword ptr [esp+0x1B4], 0x0C
    CallAt(c, 0x0011B4B0, 0x0053CE5E);  // 0053CE59 call 0x0011B4B0
    c.esp = c.esp + 0x8u;  // 0053CE5E add esp, 0x08
    c.ecx = c.esp + 0x13Cu;  // 0053CE61 lea ecx, [esp+0x13C]
    W32(c.esp + 0x1ACu, 0xFFFFFFFFu);  // 0053CE68 mov dword ptr [esp+0x1AC], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0053CE78);  // 0053CE73 call 0x0011D640
    Push(c, 0x40B00000u);  // 0053CE78 push 0x40B00000
    goto loc_0053EBF6;  // 0053CE7D jmp 0x0053EBF6
loc_0053CE82:
    c.eax = R32(c.esp + 0x1BCu);  // 0053CE82 mov eax, [esp+0x1BC]
    if (c.eax == 0) {  // 0053CE8B jnz 0x0053CF31
        c.ecx = R32(0x921E04u);  // 0053CE91 mov ecx, [0x00921E04]
        W8(c.ecx + 0x954u, uint8_t(0x1u));  // 0053CE97 mov byte ptr [ecx+0x954], 0x01
        Push(c, 0x8035C0u);  // 0053CE9E push 0x8035C0
        c.ecx = c.esp + 0x48u;  // 0053CEA3 lea ecx, [esp+0x48]
        CallAt(c, 0x0011EB50, 0x0053CEAC);  // 0053CEA7 call 0x0011EB50
        c.eax = R32(0x921E04u);  // 0053CEAC mov eax, [0x00921E04]
        c.edx = c.esp + 0x44u;  // 0053CEB1 lea edx, [esp+0x44]
        Push(c, c.edx);  // 0053CEB5 push edx
        c.eax = c.eax + 0x860u;  // 0053CEB6 add eax, 0x860
        Push(c, c.eax);  // 0053CEBB push eax
        W32(c.esp + 0x1B4u, 0xDu);  // 0053CEBC mov dword ptr [esp+0x1B4], 0x0D
        CallAt(c, 0x0011B4B0, 0x0053CECC);  // 0053CEC7 call 0x0011B4B0
        c.esi = c.esi | 0xFFFFFFFFu;  // 0053CECC or esi, 0xFFFFFFFF
        c.esp = c.esp + 0x8u;  // 0053CECF add esp, 0x08
        c.ecx = c.esp + 0x44u;  // 0053CED2 lea ecx, [esp+0x44]
        W32(c.esp + 0x1ACu, c.esi);  // 0053CED6 mov [esp+0x1AC], esi
        CallAt(c, 0x0011D640, 0x0053CEE2);  // 0053CEDD call 0x0011D640
        Push(c, 0x40000000u);  // 0053CEE2 push 0x40000000
        CallAt(c, 0x0011E4F0, 0x0053CEEC);  // 0053CEE7 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 0053CEEC add esp, 0x04
        Push(c, 0x8035A4u);  // 0053CEEF push 0x8035A4
        c.ecx = c.esp + 0xF0u;  // 0053CEF4 lea ecx, [esp+0xF0]
        CallAt(c, 0x0011EB50, 0x0053CF00);  // 0053CEFB call 0x0011EB50
        c.edx = R32(0x921E04u);  // 0053CF00 mov edx, [0x00921E04]
        c.ecx = c.esp + 0xECu;  // 0053CF06 lea ecx, [esp+0xEC]
        Push(c, c.ecx);  // 0053CF0D push ecx
        c.edx = c.edx + 0x860u;  // 0053CF0E add edx, 0x860
        Push(c, c.edx);  // 0053CF14 push edx
        W32(c.esp + 0x1B4u, 0xEu);  // 0053CF15 mov dword ptr [esp+0x1B4], 0x0E
        CallAt(c, 0x0011B4B0, 0x0053CF25);  // 0053CF20 call 0x0011B4B0
        c.ecx = c.esp + 0xF4u;  // 0053CF25 lea ecx, [esp+0xF4]
        goto loc_0053EBE2;  // 0053CF2C jmp 0x0053EBE2
    }
    c.ebx = 0x1u;  // 0053CF31 mov ebx, 0x01
    if (c.eax == c.ebx) {  // 0053CF38 jnz 0x0053D041
        c.ecx = R32(0x921E04u);  // 0053CF3E mov ecx, [0x00921E04]
        W8(c.ecx + 0x954u, uint8_t((c.ebx & 0xFF)));  // 0053CF44 mov byte ptr [ecx+0x954], bl
        Push(c, 0x803588u);  // 0053CF4A push 0x803588
        c.ecx = c.esp + 0x50u;  // 0053CF4F lea ecx, [esp+0x50]
        CallAt(c, 0x0011EB50, 0x0053CF58);  // 0053CF53 call 0x0011EB50
        c.eax = R32(0x921E04u);  // 0053CF58 mov eax, [0x00921E04]
        c.edx = c.esp + 0x4Cu;  // 0053CF5D lea edx, [esp+0x4C]
        Push(c, c.edx);  // 0053CF61 push edx
        c.eax = c.eax + 0x994u;  // 0053CF62 add eax, 0x994
        Push(c, c.eax);  // 0053CF67 push eax
        W32(c.esp + 0x1B4u, 0xFu);  // 0053CF68 mov dword ptr [esp+0x1B4], 0x0F
        CallAt(c, 0x0011B4B0, 0x0053CF78);  // 0053CF73 call 0x0011B4B0
        c.esi = c.esi | 0xFFFFFFFFu;  // 0053CF78 or esi, 0xFFFFFFFF
        c.esp = c.esp + 0x8u;  // 0053CF7B add esp, 0x08
        c.ecx = c.esp + 0x4Cu;  // 0053CF7E lea ecx, [esp+0x4C]
        W32(c.esp + 0x1ACu, c.esi);  // 0053CF82 mov [esp+0x1AC], esi
        CallAt(c, 0x0011D640, 0x0053CF8E);  // 0053CF89 call 0x0011D640
        Push(c, 0x41000000u);  // 0053CF8E push 0x41000000
        CallAt(c, 0x0011E4F0, 0x0053CF98);  // 0053CF93 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 0053CF98 add esp, 0x04
        Push(c, 0x80356Cu);  // 0053CF9B push 0x80356C
        c.ecx = c.esp + 0x178u;  // 0053CFA0 lea ecx, [esp+0x178]
        CallAt(c, 0x0011EB50, 0x0053CFAC);  // 0053CFA7 call 0x0011EB50
        c.edx = R32(0x921E04u);  // 0053CFAC mov edx, [0x00921E04]
        c.ecx = c.esp + 0x174u;  // 0053CFB2 lea ecx, [esp+0x174]
        Push(c, c.ecx);  // 0053CFB9 push ecx
        c.edx = c.edx + 0x994u;  // 0053CFBA add edx, 0x994
        Push(c, c.edx);  // 0053CFC0 push edx
        W32(c.esp + 0x1B4u, 0x10u);  // 0053CFC1 mov dword ptr [esp+0x1B4], 0x10
        CallAt(c, 0x0011B4B0, 0x0053CFD1);  // 0053CFCC call 0x0011B4B0
        c.esp = c.esp + 0x8u;  // 0053CFD1 add esp, 0x08
        c.ecx = c.esp + 0x174u;  // 0053CFD4 lea ecx, [esp+0x174]
        W32(c.esp + 0x1ACu, c.esi);  // 0053CFDB mov [esp+0x1AC], esi
        CallAt(c, 0x0011D640, 0x0053CFE7);  // 0053CFE2 call 0x0011D640
        Push(c, 0x41000000u);  // 0053CFE7 push 0x41000000
        CallAt(c, 0x0011E4F0, 0x0053CFF1);  // 0053CFEC call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 0053CFF1 add esp, 0x04
        Push(c, 0x803550u);  // 0053CFF4 push 0x803550
        c.ecx = c.esp + 0x58u;  // 0053CFF9 lea ecx, [esp+0x58]
        CallAt(c, 0x0011EB50, 0x0053D002);  // 0053CFFD call 0x0011EB50
        c.ecx = R32(0x921E04u);  // 0053D002 mov ecx, [0x00921E04]
        c.eax = c.esp + 0x54u;  // 0053D008 lea eax, [esp+0x54]
        Push(c, c.eax);  // 0053D00C push eax
        c.ecx = c.ecx + 0x994u;  // 0053D00D add ecx, 0x994
        Push(c, c.ecx);  // 0053D013 push ecx
        W32(c.esp + 0x1B4u, 0x11u);  // 0053D014 mov dword ptr [esp+0x1B4], 0x11
        CallAt(c, 0x0011B4B0, 0x0053D024);  // 0053D01F call 0x0011B4B0
        c.esp = c.esp + 0x8u;  // 0053D024 add esp, 0x08
        c.ecx = c.esp + 0x54u;  // 0053D027 lea ecx, [esp+0x54]
        W32(c.esp + 0x1ACu, c.esi);  // 0053D02B mov [esp+0x1AC], esi
        CallAt(c, 0x0011D640, 0x0053D037);  // 0053D032 call 0x0011D640
        Push(c, 0x41000000u);  // 0053D037 push 0x41000000
        goto loc_0053E7E1;  // 0053D03C jmp 0x0053E7E1
    }
    if (c.eax == 0x2u) {  // 0053D044 jnz 0x0053D09E
        c.eax = R32(0x921E04u);  // 0053D046 mov eax, [0x00921E04]
        Push(c, 0x803534u);  // 0053D04B push 0x803534
        c.ecx = c.esp + 0xF8u;  // 0053D050 lea ecx, [esp+0xF8]
        W8(c.eax + 0x954u, uint8_t((c.ebx & 0xFF)));  // 0053D057 mov byte ptr [eax+0x954], bl
        CallAt(c, 0x0011EB50, 0x0053D062);  // 0053D05D call 0x0011EB50
        c.edx = R32(0x921E04u);  // 0053D062 mov edx, [0x00921E04]
        c.ecx = c.esp + 0xF4u;  // 0053D068 lea ecx, [esp+0xF4]
        Push(c, c.ecx);  // 0053D06F push ecx
        c.edx = c.edx + 0x890u;  // 0053D070 add edx, 0x890
        Push(c, c.edx);  // 0053D076 push edx
        W32(c.esp + 0x1B4u, 0x12u);  // 0053D077 mov dword ptr [esp+0x1B4], 0x12
        CallAt(c, 0x0011B4B0, 0x0053D087);  // 0053D082 call 0x0011B4B0
        W32(c.esp + 0x1B4u, 0xFFFFFFFFu);  // 0053D087 mov dword ptr [esp+0x1B4], 0xFFFFFFFF
        c.ecx = c.esp + 0xFCu;  // 0053D092 lea ecx, [esp+0xFC]
        goto loc_0053EBE9;  // 0053D099 jmp 0x0053EBE9
    }
    if (c.eax == 0x3u) {  // 0053D0A1 jnz 0x0053D146
        c.ecx = R32(0x921E04u);  // 0053D0A7 mov ecx, [0x00921E04]
        W8(c.ecx + 0x954u, uint8_t((c.ebx & 0xFF)));  // 0053D0AD mov byte ptr [ecx+0x954], bl
        Push(c, 0x80351Cu);  // 0053D0B3 push 0x80351C
        c.ecx = c.esp + 0x60u;  // 0053D0B8 lea ecx, [esp+0x60]
        CallAt(c, 0x0011EB50, 0x0053D0C1);  // 0053D0BC call 0x0011EB50
        c.eax = R32(0x921E04u);  // 0053D0C1 mov eax, [0x00921E04]
        c.edx = c.esp + 0x5Cu;  // 0053D0C6 lea edx, [esp+0x5C]
        Push(c, c.edx);  // 0053D0CA push edx
        c.eax = c.eax + 0x934u;  // 0053D0CB add eax, 0x934
        Push(c, c.eax);  // 0053D0D0 push eax
        W32(c.esp + 0x1B4u, 0x13u);  // 0053D0D1 mov dword ptr [esp+0x1B4], 0x13
        CallAt(c, 0x0011B4B0, 0x0053D0E1);  // 0053D0DC call 0x0011B4B0
        c.esi = c.esi | 0xFFFFFFFFu;  // 0053D0E1 or esi, 0xFFFFFFFF
        c.esp = c.esp + 0x8u;  // 0053D0E4 add esp, 0x08
        c.ecx = c.esp + 0x5Cu;  // 0053D0E7 lea ecx, [esp+0x5C]
        W32(c.esp + 0x1ACu, c.esi);  // 0053D0EB mov [esp+0x1AC], esi
        CallAt(c, 0x0011D640, 0x0053D0F7);  // 0053D0F2 call 0x0011D640
        Push(c, 0x40000000u);  // 0053D0F7 push 0x40000000
        CallAt(c, 0x0011E4F0, 0x0053D101);  // 0053D0FC call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 0053D101 add esp, 0x04
        Push(c, 0x803500u);  // 0053D104 push 0x803500
        c.ecx = c.esp + 0x148u;  // 0053D109 lea ecx, [esp+0x148]
        CallAt(c, 0x0011EB50, 0x0053D115);  // 0053D110 call 0x0011EB50
        c.edx = R32(0x921E04u);  // 0053D115 mov edx, [0x00921E04]
        c.ecx = c.esp + 0x144u;  // 0053D11B lea ecx, [esp+0x144]
        Push(c, c.ecx);  // 0053D122 push ecx
        c.edx = c.edx + 0x890u;  // 0053D123 add edx, 0x890
        Push(c, c.edx);  // 0053D129 push edx
        W32(c.esp + 0x1B4u, 0x14u);  // 0053D12A mov dword ptr [esp+0x1B4], 0x14
        CallAt(c, 0x0011B4B0, 0x0053D13A);  // 0053D135 call 0x0011B4B0
        c.ecx = c.esp + 0x14Cu;  // 0053D13A lea ecx, [esp+0x14C]
        goto loc_0053EBE2;  // 0053D141 jmp 0x0053EBE2
    }
    if (c.eax == 0x4u) {  // 0053D149 jnz 0x0053D1A6
        c.ecx = R32(0x921E04u);  // 0053D14B mov ecx, [0x00921E04]
        W8(c.ecx + 0x954u, uint8_t((c.ebx & 0xFF)));  // 0053D151 mov byte ptr [ecx+0x954], bl
        Push(c, 0x8034E4u);  // 0053D157 push 0x8034E4
        c.ecx = c.esp + 0x68u;  // 0053D15C lea ecx, [esp+0x68]
        CallAt(c, 0x0011EB50, 0x0053D165);  // 0053D160 call 0x0011EB50
        c.eax = R32(0x921E04u);  // 0053D165 mov eax, [0x00921E04]
        c.edx = c.esp + 0x64u;  // 0053D16A lea edx, [esp+0x64]
        Push(c, c.edx);  // 0053D16E push edx
        c.eax = c.eax + 0x890u;  // 0053D16F add eax, 0x890
        Push(c, c.eax);  // 0053D174 push eax
        W32(c.esp + 0x1B4u, 0x15u);  // 0053D175 mov dword ptr [esp+0x1B4], 0x15
        CallAt(c, 0x0011B4B0, 0x0053D185);  // 0053D180 call 0x0011B4B0
        c.esp = c.esp + 0x8u;  // 0053D185 add esp, 0x08
        c.ecx = c.esp + 0x64u;  // 0053D188 lea ecx, [esp+0x64]
        W32(c.esp + 0x1ACu, 0xFFFFFFFFu);  // 0053D18C mov dword ptr [esp+0x1AC], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x0053D19C);  // 0053D197 call 0x0011D640
        Push(c, 0x40C00000u);  // 0053D19C push 0x40C00000
        goto loc_0053EA01;  // 0053D1A1 jmp 0x0053EA01
    }
    if (c.eax == 0x5u) {  // 0053D1A9 jnz 0x0053D4A2
        c.edx = R32(0x921E04u);  // 0053D1AF mov edx, [0x00921E04]
        Push(c, 0x8034CCu);  // 0053D1B5 push 0x8034CC
        c.ecx = c.esp + 0x100u;  // 0053D1BA lea ecx, [esp+0x100]
        W8(c.edx + 0x954u, uint8_t((c.ebx & 0xFF)));  // 0053D1C1 mov byte ptr [edx+0x954], bl
        CallAt(c, 0x0011EB50, 0x0053D1CC);  // 0053D1C7 call 0x0011EB50
        c.ecx = R32(0x921E04u);  // 0053D1CC mov ecx, [0x00921E04]
        c.eax = c.esp + 0xFCu;  // 0053D1D2 lea eax, [esp+0xFC]
        Push(c, c.eax);  // 0053D1D9 push eax
        c.ecx = c.ecx + 0x848u;  // 0053D1DA add ecx, 0x848
        Push(c, c.ecx);  // 0053D1E0 push ecx
        W32(c.esp + 0x1B4u, 0x16u);  // 0053D1E1 mov dword ptr [esp+0x1B4], 0x16
        CallAt(c, 0x0011B4B0, 0x0053D1F1);  // 0053D1EC call 0x0011B4B0
        c.esi = c.esi | 0xFFFFFFFFu;  // 0053D1F1 or esi, 0xFFFFFFFF
        c.esp = c.esp + 0x8u;  // 0053D1F4 add esp, 0x08
        c.ecx = c.esp + 0xFCu;  // 0053D1F7 lea ecx, [esp+0xFC]
        W32(c.esp + 0x1ACu, c.esi);  // 0053D1FE mov [esp+0x1AC], esi
        CallAt(c, 0x0011D640, 0x0053D20A);  // 0053D205 call 0x0011D640
        Push(c, 0x3F333333u);  // 0053D20A push 0x3F333333
        CallAt(c, 0x0011E4F0, 0x0053D214);  // 0053D20F call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 0053D214 add esp, 0x04
        Push(c, 0x8034B0u);  // 0053D217 push 0x8034B0
        c.ecx = c.esp + 0x70u;  // 0053D21C lea ecx, [esp+0x70]
        CallAt(c, 0x0011EB50, 0x0053D225);  // 0053D220 call 0x0011EB50
        c.eax = R32(0x921E04u);  // 0053D225 mov eax, [0x00921E04]
        c.edx = c.esp + 0x6Cu;  // 0053D22A lea edx, [esp+0x6C]
        Push(c, c.edx);  // 0053D22E push edx
        c.eax = c.eax + 0x934u;  // 0053D22F add eax, 0x934
        Push(c, c.eax);  // 0053D234 push eax
        W32(c.esp + 0x1B4u, 0x17u);  // 0053D235 mov dword ptr [esp+0x1B4], 0x17
        CallAt(c, 0x0011B4B0, 0x0053D245);  // 0053D240 call 0x0011B4B0
        c.esp = c.esp + 0x8u;  // 0053D245 add esp, 0x08
        c.ecx = c.esp + 0x6Cu;  // 0053D248 lea ecx, [esp+0x6C]
        W32(c.esp + 0x1ACu, c.esi);  // 0053D24C mov [esp+0x1AC], esi
        CallAt(c, 0x0011D640, 0x0053D258);  // 0053D253 call 0x0011D640
        Push(c, 0x3F333333u);  // 0053D258 push 0x3F333333
        CallAt(c, 0x0011E4F0, 0x0053D262);  // 0053D25D call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 0053D262 add esp, 0x04
        Push(c, 0x803494u);  // 0053D265 push 0x803494
        c.ecx = c.esp + 0x170u;  // 0053D26A lea ecx, [esp+0x170]
        CallAt(c, 0x0011EB50, 0x0053D276);  // 0053D271 call 0x0011EB50
        c.edx = R32(0x921E04u);  // 0053D276 mov edx, [0x00921E04]
        c.ecx = c.esp + 0x16Cu;  // 0053D27C lea ecx, [esp+0x16C]
        Push(c, c.ecx);  // 0053D283 push ecx
        c.edx = c.edx + 0x860u;  // 0053D284 add edx, 0x860
        Push(c, c.edx);  // 0053D28A push edx
        W32(c.esp + 0x1B4u, 0x18u);  // 0053D28B mov dword ptr [esp+0x1B4], 0x18
        CallAt(c, 0x0011B4B0, 0x0053D29B);  // 0053D296 call 0x0011B4B0
        c.esp = c.esp + 0x8u;  // 0053D29B add esp, 0x08
        c.ecx = c.esp + 0x16Cu;  // 0053D29E lea ecx, [esp+0x16C]
        W32(c.esp + 0x1ACu, c.esi);  // 0053D2A5 mov [esp+0x1AC], esi
        CallAt(c, 0x0011D640, 0x0053D2B1);  // 0053D2AC call 0x0011D640
        Push(c, 0x3FC00000u);  // 0053D2B1 push 0x3FC00000
        CallAt(c, 0x0011E4F0, 0x0053D2BB);  // 0053D2B6 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 0053D2BB add esp, 0x04
        Push(c, 0x803478u);  // 0053D2BE push 0x803478
        c.ecx = c.esp + 0x78u;  // 0053D2C3 lea ecx, [esp+0x78]
        CallAt(c, 0x0011EB50, 0x0053D2CC);  // 0053D2C7 call 0x0011EB50
        c.ecx = R32(0x921E04u);  // 0053D2CC mov ecx, [0x00921E04]
        c.eax = c.esp + 0x74u;  // 0053D2D2 lea eax, [esp+0x74]
        Push(c, c.eax);  // 0053D2D6 push eax
        c.ecx = c.ecx + 0x848u;  // 0053D2D7 add ecx, 0x848
        Push(c, c.ecx);  // 0053D2DD push ecx
        W32(c.esp + 0x1B4u, 0x19u);  // 0053D2DE mov dword ptr [esp+0x1B4], 0x19
        CallAt(c, 0x0011B4B0, 0x0053D2EE);  // 0053D2E9 call 0x0011B4B0
        c.esp = c.esp + 0x8u;  // 0053D2EE add esp, 0x08
        c.ecx = c.esp + 0x74u;  // 0053D2F1 lea ecx, [esp+0x74]
        W32(c.esp + 0x1ACu, c.esi);  // 0053D2F5 mov [esp+0x1AC], esi
        CallAt(c, 0x0011D640, 0x0053D301);  // 0053D2FC call 0x0011D640
        Push(c, 0x3FC00000u);  // 0053D301 push 0x3FC00000
        CallAt(c, 0x0011E4F0, 0x0053D30B);  // 0053D306 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 0053D30B add esp, 0x04
        Push(c, 0x80345Cu);  // 0053D30E push 0x80345C
        c.ecx = c.esp + 0x108u;  // 0053D313 lea ecx, [esp+0x108]
        CallAt(c, 0x0011EB50, 0x0053D31F);  // 0053D31A call 0x0011EB50
        W32(c.esp + 0x1ACu, 0x1Au);  // 0053D31F mov dword ptr [esp+0x1AC], 0x1A
        c.edx = c.esp + 0x104u;  // 0053D32A lea edx, [esp+0x104]
        c.eax = R32(0x921E04u);  // 0053D331 mov eax, [0x00921E04]
        Push(c, c.edx);  // 0053D336 push edx
        c.eax = c.eax + 0x860u;  // 0053D337 add eax, 0x860
        Push(c, c.eax);  // 0053D33C push eax
        CallAt(c, 0x0011B4B0, 0x0053D342);  // 0053D33D call 0x0011B4B0
        c.esp = c.esp + 0x8u;  // 0053D342 add esp, 0x08
        c.ecx = c.esp + 0x104u;  // 0053D345 lea ecx, [esp+0x104]
        W32(c.esp + 0x1ACu, c.esi);  // 0053D34C mov [esp+0x1AC], esi
        CallAt(c, 0x0011D640, 0x0053D358);  // 0053D353 call 0x0011D640
        Push(c, 0x3F333333u);  // 0053D358 push 0x3F333333
        CallAt(c, 0x0011E4F0, 0x0053D362);  // 0053D35D call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 0053D362 add esp, 0x04
        Push(c, 0x803440u);  // 0053D365 push 0x803440
        c.ecx = c.esp + 0x80u;  // 0053D36A lea ecx, [esp+0x80]
        CallAt(c, 0x0011EB50, 0x0053D376);  // 0053D371 call 0x0011EB50
        c.edx = R32(0x921E04u);  // 0053D376 mov edx, [0x00921E04]
        c.ecx = c.esp + 0x7Cu;  // 0053D37C lea ecx, [esp+0x7C]
        Push(c, c.ecx);  // 0053D380 push ecx
        c.edx = c.edx + 0x934u;  // 0053D381 add edx, 0x934
        Push(c, c.edx);  // 0053D387 push edx
        W32(c.esp + 0x1B4u, 0x1Bu);  // 0053D388 mov dword ptr [esp+0x1B4], 0x1B
        CallAt(c, 0x0011B4B0, 0x0053D398);  // 0053D393 call 0x0011B4B0
        c.esp = c.esp + 0x8u;  // 0053D398 add esp, 0x08
        c.ecx = c.esp + 0x7Cu;  // 0053D39B lea ecx, [esp+0x7C]
        W32(c.esp + 0x1ACu, c.esi);  // 0053D39F mov [esp+0x1AC], esi
        CallAt(c, 0x0011D640, 0x0053D3AB);  // 0053D3A6 call 0x0011D640
        Push(c, 0x40000000u);  // 0053D3AB push 0x40000000
        CallAt(c, 0x0011E4F0, 0x0053D3B5);  // 0053D3B0 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 0053D3B5 add esp, 0x04
        Push(c, 0x803428u);  // 0053D3B8 push 0x803428
        c.ecx = c.esp + 0x150u;  // 0053D3BD lea ecx, [esp+0x150]
        CallAt(c, 0x0011EB50, 0x0053D3C9);  // 0053D3C4 call 0x0011EB50
        c.ecx = R32(0x921E04u);  // 0053D3C9 mov ecx, [0x00921E04]
        c.eax = c.esp + 0x14Cu;  // 0053D3CF lea eax, [esp+0x14C]
        Push(c, c.eax);  // 0053D3D6 push eax
        c.ecx = c.ecx + 0x848u;  // 0053D3D7 add ecx, 0x848
        Push(c, c.ecx);  // 0053D3DD push ecx
        W32(c.esp + 0x1B4u, 0x1Cu);  // 0053D3DE mov dword ptr [esp+0x1B4], 0x1C
        CallAt(c, 0x0011B4B0, 0x0053D3EE);  // 0053D3E9 call 0x0011B4B0
        c.esp = c.esp + 0x8u;  // 0053D3EE add esp, 0x08
        c.ecx = c.esp + 0x14Cu;  // 0053D3F1 lea ecx, [esp+0x14C]
        W32(c.esp + 0x1ACu, c.esi);  // 0053D3F8 mov [esp+0x1AC], esi
        CallAt(c, 0x0011D640, 0x0053D404);  // 0053D3FF call 0x0011D640
        Push(c, 0x3F000000u);  // 0053D404 push 0x3F000000
        CallAt(c, 0x0011E4F0, 0x0053D40E);  // 0053D409 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 0053D40E add esp, 0x04
        Push(c, 0x80340Cu);  // 0053D411 push 0x80340C
        c.ecx = c.esp + 0x88u;  // 0053D416 lea ecx, [esp+0x88]
        CallAt(c, 0x0011EB50, 0x0053D422);  // 0053D41D call 0x0011EB50
        c.eax = R32(0x921E04u);  // 0053D422 mov eax, [0x00921E04]
        c.edx = c.esp + 0x84u;  // 0053D427 lea edx, [esp+0x84]
        Push(c, c.edx);  // 0053D42E push edx
        c.eax = c.eax + 0x860u;  // 0053D42F add eax, 0x860
        Push(c, c.eax);  // 0053D434 push eax
        W32(c.esp + 0x1B4u, 0x1Du);  // 0053D435 mov dword ptr [esp+0x1B4], 0x1D
        CallAt(c, 0x0011B4B0, 0x0053D445);  // 0053D440 call 0x0011B4B0
        c.esp = c.esp + 0x8u;  // 0053D445 add esp, 0x08
        c.ecx = c.esp + 0x84u;  // 0053D448 lea ecx, [esp+0x84]
        W32(c.esp + 0x1ACu, c.esi);  // 0053D44F mov [esp+0x1AC], esi
        CallAt(c, 0x0011D640, 0x0053D45B);  // 0053D456 call 0x0011D640
        Push(c, 0x40800000u);  // 0053D45B push 0x40800000
        CallAt(c, 0x0011E4F0, 0x0053D465);  // 0053D460 call 0x0011E4F0
        c.ecx = R32(0x921E04u);  // 0053D465 mov ecx, [0x00921E04]
        W8(c.ecx + 0x954u, uint8_t(0x0u));  // 0053D46B mov byte ptr [ecx+0x954], 0x00
        c.edx = R32(0x921E04u);  // 0053D472 mov edx, [0x00921E04]
        c.eax = R32(c.edx + 0x4u);  // 0053D478 mov eax, [edx+0x04]
        Push(c, 0x47635B56u);  // 0053D47B push 0x47635B56
        Push(c, c.eax);  // 0053D480 push eax
        CallAt(c, R32(0x9221A4u), 0x0053D487);  // 0053D481 call [0x009221A4]
        c.esp = c.esp + 0xCu;  // 0053D487 add esp, 0x0C
        c.ecx = R32(c.esp + 0x1A4u);  // 0053D48A mov ecx, [esp+0x1A4]
        W32(c.fs_base, c.ecx);  // 0053D491 mov fs:[0x00000000], ecx
        c.edi = Pop(c);  // 0053D498 pop edi
        c.esi = Pop(c);  // 0053D499 pop esi
        c.ebx = Pop(c);  // 0053D49A pop ebx
        c.esp = c.esp + 0x1A4u;  // 0053D49B add esp, 0x1A4
        return Ret(c);  // 0053D4A1 ret
    }
    if (c.eax == 0x6u) {  // 0053D4A5 jnz 0x0053D4F3
        c.ecx = R32(0x921E04u);  // 0053D4A7 mov ecx, [0x00921E04]
        W8(c.ecx + 0x954u, uint8_t((c.ebx & 0xFF)));  // 0053D4AD mov byte ptr [ecx+0x954], bl
        Push(c, 0x8033F0u);  // 0053D4B3 push 0x8033F0
        c.ecx = c.esp + 0x110u;  // 0053D4B8 lea ecx, [esp+0x110]
        CallAt(c, 0x0011EB50, 0x0053D4C4);  // 0053D4BF call 0x0011EB50
        c.eax = R32(0x921E04u);  // 0053D4C4 mov eax, [0x00921E04]
        c.edx = c.esp + 0x10Cu;  // 0053D4C9 lea edx, [esp+0x10C]
        Push(c, c.edx);  // 0053D4D0 push edx
        c.eax = c.eax + 0x994u;  // 0053D4D1 add eax, 0x994
        Push(c, c.eax);  // 0053D4D6 push eax
        W32(c.esp + 0x1B4u, 0x1Eu);  // 0053D4D7 mov dword ptr [esp+0x1B4], 0x1E
        CallAt(c, 0x0011B4B0, 0x0053D4E7);  // 0053D4E2 call 0x0011B4B0
        c.ecx = c.esp + 0x114u;  // 0053D4E7 lea ecx, [esp+0x114]
        goto loc_0053E9E9;  // 0053D4EE jmp 0x0053E9E9
    }
    if (c.eax == 0x7u) {  // 0053D4F6 jnz 0x0053D656
        c.edx = R32(0x921E04u);  // 0053D4FC mov edx, [0x00921E04]
        Push(c, 0x8033D4u);  // 0053D502 push 0x8033D4
        c.ecx = c.esp + 0x90u;  // 0053D507 lea ecx, [esp+0x90]
        W8(c.edx + 0x954u, uint8_t((c.ebx & 0xFF)));  // 0053D50E mov byte ptr [edx+0x954], bl
        CallAt(c, 0x0011EB50, 0x0053D519);  // 0053D514 call 0x0011EB50
        c.ecx = R32(0x921E04u);  // 0053D519 mov ecx, [0x00921E04]
        c.eax = c.esp + 0x8Cu;  // 0053D51F lea eax, [esp+0x8C]
        Push(c, c.eax);  // 0053D526 push eax
        c.ecx = c.ecx + 0x934u;  // 0053D527 add ecx, 0x934
        Push(c, c.ecx);  // 0053D52D push ecx
        W32(c.esp + 0x1B4u, 0x1Fu);  // 0053D52E mov dword ptr [esp+0x1B4], 0x1F
        CallAt(c, 0x0011B4B0, 0x0053D53E);  // 0053D539 call 0x0011B4B0
        c.esi = c.esi | 0xFFFFFFFFu;  // 0053D53E or esi, 0xFFFFFFFF
        c.esp = c.esp + 0x8u;  // 0053D541 add esp, 0x08
        c.ecx = c.esp + 0x8Cu;  // 0053D544 lea ecx, [esp+0x8C]
        W32(c.esp + 0x1ACu, c.esi);  // 0053D54B mov [esp+0x1AC], esi
        CallAt(c, 0x0011D640, 0x0053D557);  // 0053D552 call 0x0011D640
        Push(c, 0x3FA66666u);  // 0053D557 push 0x3FA66666
        CallAt(c, 0x0011E4F0, 0x0053D561);  // 0053D55C call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 0053D561 add esp, 0x04
        Push(c, 0x8033B8u);  // 0053D564 push 0x8033B8
        c.ecx = c.esp + 0x180u;  // 0053D569 lea ecx, [esp+0x180]
        CallAt(c, 0x0011EB50, 0x0053D575);  // 0053D570 call 0x0011EB50
        c.eax = R32(0x921E04u);  // 0053D575 mov eax, [0x00921E04]
        c.edx = c.esp + 0x17Cu;  // 0053D57A lea edx, [esp+0x17C]
        Push(c, c.edx);  // 0053D581 push edx
        c.eax = c.eax + 0x860u;  // 0053D582 add eax, 0x860
        Push(c, c.eax);  // 0053D587 push eax
        W32(c.esp + 0x1B4u, 0x20u);  // 0053D588 mov dword ptr [esp+0x1B4], 0x20
        CallAt(c, 0x0011B4B0, 0x0053D598);  // 0053D593 call 0x0011B4B0
        c.esp = c.esp + 0x8u;  // 0053D598 add esp, 0x08
        c.ecx = c.esp + 0x17Cu;  // 0053D59B lea ecx, [esp+0x17C]
        W32(c.esp + 0x1ACu, c.esi);  // 0053D5A2 mov [esp+0x1AC], esi
        CallAt(c, 0x0011D640, 0x0053D5AE);  // 0053D5A9 call 0x0011D640
        Push(c, 0x40000000u);  // 0053D5AE push 0x40000000
        CallAt(c, 0x0011E4F0, 0x0053D5B8);  // 0053D5B3 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 0053D5B8 add esp, 0x04
        Push(c, 0x80339Cu);  // 0053D5BB push 0x80339C
        c.ecx = c.esp + 0x98u;  // 0053D5C0 lea ecx, [esp+0x98]
        CallAt(c, 0x0011EB50, 0x0053D5CC);  // 0053D5C7 call 0x0011EB50
        c.edx = R32(0x921E04u);  // 0053D5CC mov edx, [0x00921E04]
        c.ecx = c.esp + 0x94u;  // 0053D5D2 lea ecx, [esp+0x94]
        Push(c, c.ecx);  // 0053D5D9 push ecx
        c.edx = c.edx + 0x934u;  // 0053D5DA add edx, 0x934
        Push(c, c.edx);  // 0053D5E0 push edx
        W32(c.esp + 0x1B4u, 0x21u);  // 0053D5E1 mov dword ptr [esp+0x1B4], 0x21
        CallAt(c, 0x0011B4B0, 0x0053D5F1);  // 0053D5EC call 0x0011B4B0
        c.esp = c.esp + 0x8u;  // 0053D5F1 add esp, 0x08
        c.ecx = c.esp + 0x94u;  // 0053D5F4 lea ecx, [esp+0x94]
        W32(c.esp + 0x1ACu, c.esi);  // 0053D5FB mov [esp+0x1AC], esi
        CallAt(c, 0x0011D640, 0x0053D607);  // 0053D602 call 0x0011D640
        Push(c, 0x3FC00000u);  // 0053D607 push 0x3FC00000
        CallAt(c, 0x0011E4F0, 0x0053D611);  // 0053D60C call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 0053D611 add esp, 0x04
        Push(c, 0x803380u);  // 0053D614 push 0x803380
        c.ecx = c.esp + 0x118u;  // 0053D619 lea ecx, [esp+0x118]
        CallAt(c, 0x0011EB50, 0x0053D625);  // 0053D620 call 0x0011EB50
        c.ecx = R32(0x921E04u);  // 0053D625 mov ecx, [0x00921E04]
        c.eax = c.esp + 0x114u;  // 0053D62B lea eax, [esp+0x114]
        Push(c, c.eax);  // 0053D632 push eax
        c.ecx = c.ecx + 0x860u;  // 0053D633 add ecx, 0x860
        Push(c, c.ecx);  // 0053D639 push ecx
        W32(c.esp + 0x1B4u, 0x22u);  // 0053D63A mov dword ptr [esp+0x1B4], 0x22
        CallAt(c, 0x0011B4B0, 0x0053D64A);  // 0053D645 call 0x0011B4B0
        c.ecx = c.esp + 0x11Cu;  // 0053D64A lea ecx, [esp+0x11C]
        goto loc_0053E7CD;  // 0053D651 jmp 0x0053E7CD
    }
    if (c.eax == 0x8u) {  // 0053D659 jnz 0x0053D708
        c.eax = R32(0x921E04u);  // 0053D65F mov eax, [0x00921E04]
        Push(c, 0x803364u);  // 0053D664 push 0x803364
        c.ecx = c.esp + 0xA0u;  // 0053D669 lea ecx, [esp+0xA0]
        W8(c.eax + 0x954u, uint8_t((c.ebx & 0xFF)));  // 0053D670 mov byte ptr [eax+0x954], bl
        CallAt(c, 0x0011EB50, 0x0053D67B);  // 0053D676 call 0x0011EB50
        c.edx = R32(0x921E04u);  // 0053D67B mov edx, [0x00921E04]
        c.ecx = c.esp + 0x9Cu;  // 0053D681 lea ecx, [esp+0x9C]
        Push(c, c.ecx);  // 0053D688 push ecx
        c.edx = c.edx + 0x860u;  // 0053D689 add edx, 0x860
        Push(c, c.edx);  // 0053D68F push edx
        W32(c.esp + 0x1B4u, 0x23u);  // 0053D690 mov dword ptr [esp+0x1B4], 0x23
        CallAt(c, 0x0011B4B0, 0x0053D6A0);  // 0053D69B call 0x0011B4B0
        c.esi = c.esi | 0xFFFFFFFFu;  // 0053D6A0 or esi, 0xFFFFFFFF
        c.esp = c.esp + 0x8u;  // 0053D6A3 add esp, 0x08
        c.ecx = c.esp + 0x9Cu;  // 0053D6A6 lea ecx, [esp+0x9C]
        W32(c.esp + 0x1ACu, c.esi);  // 0053D6AD mov [esp+0x1AC], esi
        CallAt(c, 0x0011D640, 0x0053D6B9);  // 0053D6B4 call 0x0011D640
        Push(c, 0x40000000u);  // 0053D6B9 push 0x40000000
        CallAt(c, 0x0011E4F0, 0x0053D6C3);  // 0053D6BE call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 0053D6C3 add esp, 0x04
        Push(c, 0x803348u);  // 0053D6C6 push 0x803348
        c.ecx = c.esp + 0x158u;  // 0053D6CB lea ecx, [esp+0x158]
        CallAt(c, 0x0011EB50, 0x0053D6D7);  // 0053D6D2 call 0x0011EB50
        c.ecx = R32(0x921E04u);  // 0053D6D7 mov ecx, [0x00921E04]
        c.eax = c.esp + 0x154u;  // 0053D6DD lea eax, [esp+0x154]
        Push(c, c.eax);  // 0053D6E4 push eax
        c.ecx = c.ecx + 0x860u;  // 0053D6E5 add ecx, 0x860
        Push(c, c.ecx);  // 0053D6EB push ecx
        W32(c.esp + 0x1B4u, 0x24u);  // 0053D6EC mov dword ptr [esp+0x1B4], 0x24
        CallAt(c, 0x0011B4B0, 0x0053D6FC);  // 0053D6F7 call 0x0011B4B0
        c.ecx = c.esp + 0x15Cu;  // 0053D6FC lea ecx, [esp+0x15C]
        goto loc_0053E7CD;  // 0053D703 jmp 0x0053E7CD
    }
    if (c.eax == 0x9u) {  // 0053D70B jnz 0x0053D7BA
        c.eax = R32(0x921E04u);  // 0053D711 mov eax, [0x00921E04]
        Push(c, 0x80332Cu);  // 0053D716 push 0x80332C
        c.ecx = c.esp + 0xA8u;  // 0053D71B lea ecx, [esp+0xA8]
        W8(c.eax + 0x954u, uint8_t((c.ebx & 0xFF)));  // 0053D722 mov byte ptr [eax+0x954], bl
        CallAt(c, 0x0011EB50, 0x0053D72D);  // 0053D728 call 0x0011EB50
        c.edx = R32(0x921E04u);  // 0053D72D mov edx, [0x00921E04]
        c.ecx = c.esp + 0xA4u;  // 0053D733 lea ecx, [esp+0xA4]
        Push(c, c.ecx);  // 0053D73A push ecx
        c.edx = c.edx + 0x934u;  // 0053D73B add edx, 0x934
        Push(c, c.edx);  // 0053D741 push edx
        W32(c.esp + 0x1B4u, 0x25u);  // 0053D742 mov dword ptr [esp+0x1B4], 0x25
        CallAt(c, 0x0011B4B0, 0x0053D752);  // 0053D74D call 0x0011B4B0
        c.esi = c.esi | 0xFFFFFFFFu;  // 0053D752 or esi, 0xFFFFFFFF
        c.esp = c.esp + 0x8u;  // 0053D755 add esp, 0x08
        c.ecx = c.esp + 0xA4u;  // 0053D758 lea ecx, [esp+0xA4]
        W32(c.esp + 0x1ACu, c.esi);  // 0053D75F mov [esp+0x1AC], esi
        CallAt(c, 0x0011D640, 0x0053D76B);  // 0053D766 call 0x0011D640
        Push(c, 0x40000000u);  // 0053D76B push 0x40000000
        CallAt(c, 0x0011E4F0, 0x0053D775);  // 0053D770 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 0053D775 add esp, 0x04
        Push(c, 0x803310u);  // 0053D778 push 0x803310
        c.ecx = c.esp + 0x120u;  // 0053D77D lea ecx, [esp+0x120]
        CallAt(c, 0x0011EB50, 0x0053D789);  // 0053D784 call 0x0011EB50
        c.ecx = R32(0x921E04u);  // 0053D789 mov ecx, [0x00921E04]
        c.eax = c.esp + 0x11Cu;  // 0053D78F lea eax, [esp+0x11C]
        Push(c, c.eax);  // 0053D796 push eax
        c.ecx = c.ecx + 0x934u;  // 0053D797 add ecx, 0x934
        Push(c, c.ecx);  // 0053D79D push ecx
        W32(c.esp + 0x1B4u, 0x26u);  // 0053D79E mov dword ptr [esp+0x1B4], 0x26
        CallAt(c, 0x0011B4B0, 0x0053D7AE);  // 0053D7A9 call 0x0011B4B0
        c.ecx = c.esp + 0x124u;  // 0053D7AE lea ecx, [esp+0x124]
        goto loc_0053E7CD;  // 0053D7B5 jmp 0x0053E7CD
    }
    if (c.eax == 0xAu) {  // 0053D7BD jnz 0x0053D817
        c.eax = R32(0x921E04u);  // 0053D7BF mov eax, [0x00921E04]
        Push(c, 0x8032F8u);  // 0053D7C4 push 0x8032F8
        c.ecx = c.esp + 0xB0u;  // 0053D7C9 lea ecx, [esp+0xB0]
        W8(c.eax + 0x954u, uint8_t((c.ebx & 0xFF)));  // 0053D7D0 mov byte ptr [eax+0x954], bl
        CallAt(c, 0x0011EB50, 0x0053D7DB);  // 0053D7D6 call 0x0011EB50
        c.edx = R32(0x921E04u);  // 0053D7DB mov edx, [0x00921E04]
        c.ecx = c.esp + 0xACu;  // 0053D7E1 lea ecx, [esp+0xAC]
        Push(c, c.ecx);  // 0053D7E8 push ecx
        c.edx = c.edx + 0x934u;  // 0053D7E9 add edx, 0x934
        Push(c, c.edx);  // 0053D7EF push edx
        W32(c.esp + 0x1B4u, 0x27u);  // 0053D7F0 mov dword ptr [esp+0x1B4], 0x27
        CallAt(c, 0x0011B4B0, 0x0053D800);  // 0053D7FB call 0x0011B4B0
        W32(c.esp + 0x1B4u, 0xFFFFFFFFu);  // 0053D800 mov dword ptr [esp+0x1B4], 0xFFFFFFFF
        c.ecx = c.esp + 0xB4u;  // 0053D80B lea ecx, [esp+0xB4]
        goto loc_0053EBE9;  // 0053D812 jmp 0x0053EBE9
    }
    if (c.eax == 0xBu) {  // 0053D81A jnz 0x0053D97F
        c.ecx = R32(0x921E04u);  // 0053D820 mov ecx, [0x00921E04]
        W8(c.ecx + 0x954u, uint8_t((c.ebx & 0xFF)));  // 0053D826 mov byte ptr [ecx+0x954], bl
        Push(c, 0x8032DCu);  // 0053D82C push 0x8032DC
        c.ecx = c.esp + 0x17Cu;  // 0053D831 lea ecx, [esp+0x17C]
        CallAt(c, 0x0011EB50, 0x0053D83D);  // 0053D838 call 0x0011EB50
        c.eax = R32(0x921E04u);  // 0053D83D mov eax, [0x00921E04]
        c.edx = c.esp + 0x178u;  // 0053D842 lea edx, [esp+0x178]
        Push(c, c.edx);  // 0053D849 push edx
        c.eax = c.eax + 0x934u;  // 0053D84A add eax, 0x934
        Push(c, c.eax);  // 0053D84F push eax
        W32(c.esp + 0x1B4u, 0x28u);  // 0053D850 mov dword ptr [esp+0x1B4], 0x28
        CallAt(c, 0x0011B4B0, 0x0053D860);  // 0053D85B call 0x0011B4B0
        c.esi = c.esi | 0xFFFFFFFFu;  // 0053D860 or esi, 0xFFFFFFFF
        c.esp = c.esp + 0x8u;  // 0053D863 add esp, 0x08
        c.ecx = c.esp + 0x178u;  // 0053D866 lea ecx, [esp+0x178]
        W32(c.esp + 0x1ACu, c.esi);  // 0053D86D mov [esp+0x1AC], esi
        CallAt(c, 0x0011D640, 0x0053D879);  // 0053D874 call 0x0011D640
        Push(c, 0x3F333333u);  // 0053D879 push 0x3F333333
        CallAt(c, 0x0011E4F0, 0x0053D883);  // 0053D87E call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 0053D883 add esp, 0x04
        Push(c, 0x8032C0u);  // 0053D886 push 0x8032C0
        c.ecx = c.esp + 0xB8u;  // 0053D88B lea ecx, [esp+0xB8]
        CallAt(c, 0x0011EB50, 0x0053D897);  // 0053D892 call 0x0011EB50
        c.edx = R32(0x921E04u);  // 0053D897 mov edx, [0x00921E04]
        c.ecx = c.esp + 0xB4u;  // 0053D89D lea ecx, [esp+0xB4]
        Push(c, c.ecx);  // 0053D8A4 push ecx
        c.edx = c.edx + 0x890u;  // 0053D8A5 add edx, 0x890
        Push(c, c.edx);  // 0053D8AB push edx
        W32(c.esp + 0x1B4u, 0x29u);  // 0053D8AC mov dword ptr [esp+0x1B4], 0x29
        CallAt(c, 0x0011B4B0, 0x0053D8BC);  // 0053D8B7 call 0x0011B4B0
        c.esp = c.esp + 0x8u;  // 0053D8BC add esp, 0x08
        c.ecx = c.esp + 0xB4u;  // 0053D8BF lea ecx, [esp+0xB4]
        W32(c.esp + 0x1ACu, c.esi);  // 0053D8C6 mov [esp+0x1AC], esi
        CallAt(c, 0x0011D640, 0x0053D8D2);  // 0053D8CD call 0x0011D640
        Push(c, 0x3FC00000u);  // 0053D8D2 push 0x3FC00000
        CallAt(c, 0x0011E4F0, 0x0053D8DC);  // 0053D8D7 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 0053D8DC add esp, 0x04
        Push(c, 0x8032A4u);  // 0053D8DF push 0x8032A4
        c.ecx = c.esp + 0x128u;  // 0053D8E4 lea ecx, [esp+0x128]
        CallAt(c, 0x0011EB50, 0x0053D8F0);  // 0053D8EB call 0x0011EB50
        c.ecx = R32(0x921E04u);  // 0053D8F0 mov ecx, [0x00921E04]
        c.eax = c.esp + 0x124u;  // 0053D8F6 lea eax, [esp+0x124]
        Push(c, c.eax);  // 0053D8FD push eax
        c.ecx = c.ecx + 0x890u;  // 0053D8FE add ecx, 0x890
        Push(c, c.ecx);  // 0053D904 push ecx
        W32(c.esp + 0x1B4u, 0x2Au);  // 0053D905 mov dword ptr [esp+0x1B4], 0x2A
        CallAt(c, 0x0011B4B0, 0x0053D915);  // 0053D910 call 0x0011B4B0
        c.esp = c.esp + 0x8u;  // 0053D915 add esp, 0x08
        c.ecx = c.esp + 0x124u;  // 0053D918 lea ecx, [esp+0x124]
        W32(c.esp + 0x1ACu, c.esi);  // 0053D91F mov [esp+0x1AC], esi
        CallAt(c, 0x0011D640, 0x0053D92B);  // 0053D926 call 0x0011D640
        Push(c, 0x3FB33333u);  // 0053D92B push 0x3FB33333
        CallAt(c, 0x0011E4F0, 0x0053D935);  // 0053D930 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 0053D935 add esp, 0x04
        Push(c, 0x803288u);  // 0053D938 push 0x803288
        c.ecx = c.esp + 0xC0u;  // 0053D93D lea ecx, [esp+0xC0]
        CallAt(c, 0x0011EB50, 0x0053D949);  // 0053D944 call 0x0011EB50
        c.eax = R32(0x921E04u);  // 0053D949 mov eax, [0x00921E04]
        c.edx = c.esp + 0xBCu;  // 0053D94E lea edx, [esp+0xBC]
        Push(c, c.edx);  // 0053D955 push edx
        c.eax = c.eax + 0x890u;  // 0053D956 add eax, 0x890
        Push(c, c.eax);  // 0053D95B push eax
        W32(c.esp + 0x1B4u, 0x2Bu);  // 0053D95C mov dword ptr [esp+0x1B4], 0x2B
        CallAt(c, 0x0011B4B0, 0x0053D96C);  // 0053D967 call 0x0011B4B0
        W32(c.esp + 0x1B4u, c.esi);  // 0053D96C mov [esp+0x1B4], esi
        c.ecx = c.esp + 0xC4u;  // 0053D973 lea ecx, [esp+0xC4]
        goto loc_0053E9F4;  // 0053D97A jmp 0x0053E9F4
    }
    if (c.eax == 0xCu) {  // 0053D982 jnz 0x0053DB44
        c.edx = R32(0x921E04u);  // 0053D988 mov edx, [0x00921E04]
        Push(c, 0x80326Cu);  // 0053D98E push 0x80326C
        c.ecx = c.esp + 0x160u;  // 0053D993 lea ecx, [esp+0x160]
        W8(c.edx + 0x954u, uint8_t((c.ebx & 0xFF)));  // 0053D99A mov byte ptr [edx+0x954], bl
        CallAt(c, 0x0011EB50, 0x0053D9A5);  // 0053D9A0 call 0x0011EB50
        c.ecx = R32(0x921E04u);  // 0053D9A5 mov ecx, [0x00921E04]
        c.eax = c.esp + 0x15Cu;  // 0053D9AB lea eax, [esp+0x15C]
        Push(c, c.eax);  // 0053D9B2 push eax
        c.ecx = c.ecx + 0x890u;  // 0053D9B3 add ecx, 0x890
        Push(c, c.ecx);  // 0053D9B9 push ecx
        W32(c.esp + 0x1B4u, 0x2Cu);  // 0053D9BA mov dword ptr [esp+0x1B4], 0x2C
        CallAt(c, 0x0011B4B0, 0x0053D9CA);  // 0053D9C5 call 0x0011B4B0
        c.esi = c.esi | 0xFFFFFFFFu;  // 0053D9CA or esi, 0xFFFFFFFF
        c.esp = c.esp + 0x8u;  // 0053D9CD add esp, 0x08
        c.ecx = c.esp + 0x15Cu;  // 0053D9D0 lea ecx, [esp+0x15C]
        W32(c.esp + 0x1ACu, c.esi);  // 0053D9D7 mov [esp+0x1AC], esi
        CallAt(c, 0x0011D640, 0x0053D9E3);  // 0053D9DE call 0x0011D640
        Push(c, 0x406CCCCDu);  // 0053D9E3 push 0x406CCCCD
        CallAt(c, 0x0011E4F0, 0x0053D9ED);  // 0053D9E8 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 0053D9ED add esp, 0x04
        Push(c, 0x803250u);  // 0053D9F0 push 0x803250
        c.ecx = c.esp + 0xC8u;  // 0053D9F5 lea ecx, [esp+0xC8]
        CallAt(c, 0x0011EB50, 0x0053DA01);  // 0053D9FC call 0x0011EB50
        c.eax = R32(0x921E04u);  // 0053DA01 mov eax, [0x00921E04]
        c.edx = c.esp + 0xC4u;  // 0053DA06 lea edx, [esp+0xC4]
        Push(c, c.edx);  // 0053DA0D push edx
        c.eax = c.eax + 0x860u;  // 0053DA0E add eax, 0x860
        Push(c, c.eax);  // 0053DA13 push eax
        W32(c.esp + 0x1B4u, 0x2Du);  // 0053DA14 mov dword ptr [esp+0x1B4], 0x2D
        CallAt(c, 0x0011B4B0, 0x0053DA24);  // 0053DA1F call 0x0011B4B0
        c.esp = c.esp + 0x8u;  // 0053DA24 add esp, 0x08
        c.ecx = c.esp + 0xC4u;  // 0053DA27 lea ecx, [esp+0xC4]
        W32(c.esp + 0x1ACu, c.esi);  // 0053DA2E mov [esp+0x1AC], esi
        CallAt(c, 0x0011D640, 0x0053DA3A);  // 0053DA35 call 0x0011D640
        Push(c, 0x3F99999Au);  // 0053DA3A push 0x3F99999A
        CallAt(c, 0x0011E4F0, 0x0053DA44);  // 0053DA3F call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 0053DA44 add esp, 0x04
        Push(c, 0x803234u);  // 0053DA47 push 0x803234
        c.ecx = c.esp + 0x130u;  // 0053DA4C lea ecx, [esp+0x130]
        CallAt(c, 0x0011EB50, 0x0053DA58);  // 0053DA53 call 0x0011EB50
        c.edx = R32(0x921E04u);  // 0053DA58 mov edx, [0x00921E04]
        c.ecx = c.esp + 0x12Cu;  // 0053DA5E lea ecx, [esp+0x12C]
        Push(c, c.ecx);  // 0053DA65 push ecx
        c.edx = c.edx + 0x890u;  // 0053DA66 add edx, 0x890
        Push(c, c.edx);  // 0053DA6C push edx
        W32(c.esp + 0x1B4u, 0x2Eu);  // 0053DA6D mov dword ptr [esp+0x1B4], 0x2E
        CallAt(c, 0x0011B4B0, 0x0053DA7D);  // 0053DA78 call 0x0011B4B0
        c.esp = c.esp + 0x8u;  // 0053DA7D add esp, 0x08
        c.ecx = c.esp + 0x12Cu;  // 0053DA80 lea ecx, [esp+0x12C]
        W32(c.esp + 0x1ACu, c.esi);  // 0053DA87 mov [esp+0x1AC], esi
        CallAt(c, 0x0011D640, 0x0053DA93);  // 0053DA8E call 0x0011D640
        Push(c, 0x404CCCCDu);  // 0053DA93 push 0x404CCCCD
        CallAt(c, 0x0011E4F0, 0x0053DA9D);  // 0053DA98 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 0053DA9D add esp, 0x04
        Push(c, 0x803218u);  // 0053DAA0 push 0x803218
        c.ecx = c.esp + 0xD0u;  // 0053DAA5 lea ecx, [esp+0xD0]
        CallAt(c, 0x0011EB50, 0x0053DAB1);  // 0053DAAC call 0x0011EB50
        c.ecx = R32(0x921E04u);  // 0053DAB1 mov ecx, [0x00921E04]
        c.eax = c.esp + 0xCCu;  // 0053DAB7 lea eax, [esp+0xCC]
        Push(c, c.eax);  // 0053DABE push eax
        c.ecx = c.ecx + 0x890u;  // 0053DABF add ecx, 0x890
        Push(c, c.ecx);  // 0053DAC5 push ecx
        W32(c.esp + 0x1B4u, 0x2Fu);  // 0053DAC6 mov dword ptr [esp+0x1B4], 0x2F
        CallAt(c, 0x0011B4B0, 0x0053DAD6);  // 0053DAD1 call 0x0011B4B0
        c.esp = c.esp + 0x8u;  // 0053DAD6 add esp, 0x08
        c.ecx = c.esp + 0xCCu;  // 0053DAD9 lea ecx, [esp+0xCC]
        W32(c.esp + 0x1ACu, c.esi);  // 0053DAE0 mov [esp+0x1AC], esi
        CallAt(c, 0x0011D640, 0x0053DAEC);  // 0053DAE7 call 0x0011D640
        Push(c, 0x3FB33333u);  // 0053DAEC push 0x3FB33333
        CallAt(c, 0x0011E4F0, 0x0053DAF6);  // 0053DAF1 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 0053DAF6 add esp, 0x04
        Push(c, 0x8031FCu);  // 0053DAF9 push 0x8031FC
        c.ecx = c.esp + 0x14u;  // 0053DAFE lea ecx, [esp+0x14]
        CallAt(c, 0x0011EB50, 0x0053DB07);  // 0053DB02 call 0x0011EB50
        W32(c.esp + 0x1ACu, 0x30u);  // 0053DB07 mov dword ptr [esp+0x1AC], 0x30
        c.edx = c.esp + 0x10u;  // 0053DB12 lea edx, [esp+0x10]
        c.eax = R32(0x921E04u);  // 0053DB16 mov eax, [0x00921E04]
        Push(c, c.edx);  // 0053DB1B push edx
        c.eax = c.eax + 0x890u;  // 0053DB1C add eax, 0x890
        Push(c, c.eax);  // 0053DB21 push eax
        CallAt(c, 0x0011B4B0, 0x0053DB27);  // 0053DB22 call 0x0011B4B0
        c.esp = c.esp + 0x8u;  // 0053DB27 add esp, 0x08
        c.ecx = c.esp + 0x10u;  // 0053DB2A lea ecx, [esp+0x10]
        W32(c.esp + 0x1ACu, c.esi);  // 0053DB2E mov [esp+0x1AC], esi
        CallAt(c, 0x0011D640, 0x0053DB3A);  // 0053DB35 call 0x0011D640
        Push(c, 0x40800000u);  // 0053DB3A push 0x40800000
        goto loc_0053EA01;  // 0053DB3F jmp 0x0053EA01
    }
    if (c.eax != 0x29Au) goto loc_0053EC0A;  // 0053DB49 jnz 0x0053EC0A
    c.edx = R32(0x921E04u);  // 0053DB4F mov edx, [0x00921E04]
    Push(c, 0x8031E4u);  // 0053DB55 push 0x8031E4
    c.ecx = c.esp + 0x18u;  // 0053DB5A lea ecx, [esp+0x18]
    W8(c.edx + 0x954u, uint8_t((c.ebx & 0xFF)));  // 0053DB5E mov byte ptr [edx+0x954], bl
    CallAt(c, 0x0011EB50, 0x0053DB69);  // 0053DB64 call 0x0011EB50
    c.ecx = R32(0x921E04u);  // 0053DB69 mov ecx, [0x00921E04]
    c.eax = c.esp + 0x14u;  // 0053DB6F lea eax, [esp+0x14]
    Push(c, c.eax);  // 0053DB73 push eax
    c.ecx = c.ecx + 0x860u;  // 0053DB74 add ecx, 0x860
    Push(c, c.ecx);  // 0053DB7A push ecx
    W32(c.esp + 0x1B4u, 0x31u);  // 0053DB7B mov dword ptr [esp+0x1B4], 0x31
    CallAt(c, 0x0011B4B0, 0x0053DB8B);  // 0053DB86 call 0x0011B4B0
    c.esp = c.esp + 0x8u;  // 0053DB8B add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0053DB8E lea ecx, [esp+0x14]
    W32(c.esp + 0x1ACu, 0xFFFFFFFFu);  // 0053DB92 mov dword ptr [esp+0x1AC], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0053DBA2);  // 0053DB9D call 0x0011D640
    Push(c, 0x40333333u);  // 0053DBA2 push 0x40333333
    goto loc_0053E7E1;  // 0053DBA7 jmp 0x0053E7E1
loc_0053DBAC:
    c.eax = R32(c.esp + 0x1BCu);  // 0053DBAC mov eax, [esp+0x1BC]
    if (c.eax == 0) {  // 0053DBB5 jnz 0x0053DC14
        c.eax = R32(0x921E04u);  // 0053DBB7 mov eax, [0x00921E04]
        Push(c, 0x8031CCu);  // 0053DBBC push 0x8031CC
        c.ecx = c.esp + 0x1Cu;  // 0053DBC1 lea ecx, [esp+0x1C]
        W8(c.eax + 0x954u, uint8_t(0x1u));  // 0053DBC5 mov byte ptr [eax+0x954], 0x01
        CallAt(c, 0x0011EB50, 0x0053DBD1);  // 0053DBCC call 0x0011EB50
        c.edx = R32(0x921E04u);  // 0053DBD1 mov edx, [0x00921E04]
        c.ecx = c.esp + 0x18u;  // 0053DBD7 lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 0053DBDB push ecx
        c.edx = c.edx + 0x860u;  // 0053DBDC add edx, 0x860
        Push(c, c.edx);  // 0053DBE2 push edx
        W32(c.esp + 0x1B4u, 0x32u);  // 0053DBE3 mov dword ptr [esp+0x1B4], 0x32
        CallAt(c, 0x0011B4B0, 0x0053DBF3);  // 0053DBEE call 0x0011B4B0
        c.esp = c.esp + 0x8u;  // 0053DBF3 add esp, 0x08
        c.ecx = c.esp + 0x18u;  // 0053DBF6 lea ecx, [esp+0x18]
        W32(c.esp + 0x1ACu, 0xFFFFFFFFu);  // 0053DBFA mov dword ptr [esp+0x1AC], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x0053DC0A);  // 0053DC05 call 0x0011D640
        Push(c, 0x3F800000u);  // 0053DC0A push 0x3F800000
        goto loc_0053EBF6;  // 0053DC0F jmp 0x0053EBF6
    }
    c.ebx = 0x1u;  // 0053DC14 mov ebx, 0x01
    if (c.eax == c.ebx) {  // 0053DC1B jnz 0x0053DCB7
        c.ecx = R32(0x921E04u);  // 0053DC21 mov ecx, [0x00921E04]
        W8(c.ecx + 0x954u, uint8_t((c.ebx & 0xFF)));  // 0053DC27 mov byte ptr [ecx+0x954], bl
        Push(c, 0x8031B0u);  // 0053DC2D push 0x8031B0
        c.ecx = c.esp + 0x24u;  // 0053DC32 lea ecx, [esp+0x24]
        CallAt(c, 0x0011EB50, 0x0053DC3B);  // 0053DC36 call 0x0011EB50
        c.eax = R32(0x921E04u);  // 0053DC3B mov eax, [0x00921E04]
        c.edx = c.esp + 0x20u;  // 0053DC40 lea edx, [esp+0x20]
        Push(c, c.edx);  // 0053DC44 push edx
        c.eax = c.eax + 0x934u;  // 0053DC45 add eax, 0x934
        Push(c, c.eax);  // 0053DC4A push eax
        W32(c.esp + 0x1B4u, 0x33u);  // 0053DC4B mov dword ptr [esp+0x1B4], 0x33
        CallAt(c, 0x0011B4B0, 0x0053DC5B);  // 0053DC56 call 0x0011B4B0
        c.esi = c.esi | 0xFFFFFFFFu;  // 0053DC5B or esi, 0xFFFFFFFF
        c.esp = c.esp + 0x8u;  // 0053DC5E add esp, 0x08
        c.ecx = c.esp + 0x20u;  // 0053DC61 lea ecx, [esp+0x20]
        W32(c.esp + 0x1ACu, c.esi);  // 0053DC65 mov [esp+0x1AC], esi
        CallAt(c, 0x0011D640, 0x0053DC71);  // 0053DC6C call 0x0011D640
        Push(c, 0x40400000u);  // 0053DC71 push 0x40400000
        CallAt(c, 0x0011E4F0, 0x0053DC7B);  // 0053DC76 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 0053DC7B add esp, 0x04
        Push(c, 0x803194u);  // 0053DC7E push 0x803194
        c.ecx = c.esp + 0x2Cu;  // 0053DC83 lea ecx, [esp+0x2C]
        CallAt(c, 0x0011EB50, 0x0053DC8C);  // 0053DC87 call 0x0011EB50
        c.edx = R32(0x921E04u);  // 0053DC8C mov edx, [0x00921E04]
        c.ecx = c.esp + 0x28u;  // 0053DC92 lea ecx, [esp+0x28]
        Push(c, c.ecx);  // 0053DC96 push ecx
        c.edx = c.edx + 0x934u;  // 0053DC97 add edx, 0x934
        Push(c, c.edx);  // 0053DC9D push edx
        W32(c.esp + 0x1B4u, 0x34u);  // 0053DC9E mov dword ptr [esp+0x1B4], 0x34
        CallAt(c, 0x0011B4B0, 0x0053DCAE);  // 0053DCA9 call 0x0011B4B0
        c.ecx = c.esp + 0x30u;  // 0053DCAE lea ecx, [esp+0x30]
        goto loc_0053EBE2;  // 0053DCB2 jmp 0x0053EBE2
    }
    if (c.eax == 0x2u) {  // 0053DCBA jnz 0x0053DD17
        c.ecx = R32(0x921E04u);  // 0053DCBC mov ecx, [0x00921E04]
        W8(c.ecx + 0x954u, uint8_t((c.ebx & 0xFF)));  // 0053DCC2 mov byte ptr [ecx+0x954], bl
        Push(c, 0x80317Cu);  // 0053DCC8 push 0x80317C
        c.ecx = c.esp + 0x34u;  // 0053DCCD lea ecx, [esp+0x34]
        CallAt(c, 0x0011EB50, 0x0053DCD6);  // 0053DCD1 call 0x0011EB50
        c.eax = R32(0x921E04u);  // 0053DCD6 mov eax, [0x00921E04]
        c.edx = c.esp + 0x30u;  // 0053DCDB lea edx, [esp+0x30]
        Push(c, c.edx);  // 0053DCDF push edx
        c.eax = c.eax + 0x934u;  // 0053DCE0 add eax, 0x934
        Push(c, c.eax);  // 0053DCE5 push eax
        W32(c.esp + 0x1B4u, 0x35u);  // 0053DCE6 mov dword ptr [esp+0x1B4], 0x35
        CallAt(c, 0x0011B4B0, 0x0053DCF6);  // 0053DCF1 call 0x0011B4B0
        c.esp = c.esp + 0x8u;  // 0053DCF6 add esp, 0x08
        c.ecx = c.esp + 0x30u;  // 0053DCF9 lea ecx, [esp+0x30]
        W32(c.esp + 0x1ACu, 0xFFFFFFFFu);  // 0053DCFD mov dword ptr [esp+0x1AC], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x0053DD0D);  // 0053DD08 call 0x0011D640
        Push(c, 0x3F99999Au);  // 0053DD0D push 0x3F99999A
        goto loc_0053EA01;  // 0053DD12 jmp 0x0053EA01
    }
    if (c.eax == 0x3u) {  // 0053DD1A jnz 0x0053DD6C
        c.edx = R32(0x921E04u);  // 0053DD1C mov edx, [0x00921E04]
        Push(c, 0x803160u);  // 0053DD22 push 0x803160
        c.ecx = c.esp + 0x3Cu;  // 0053DD27 lea ecx, [esp+0x3C]
        W8(c.edx + 0x954u, uint8_t((c.ebx & 0xFF)));  // 0053DD2B mov byte ptr [edx+0x954], bl
        CallAt(c, 0x0011EB50, 0x0053DD36);  // 0053DD31 call 0x0011EB50
        c.ecx = R32(0x921E04u);  // 0053DD36 mov ecx, [0x00921E04]
        c.eax = c.esp + 0x38u;  // 0053DD3C lea eax, [esp+0x38]
        Push(c, c.eax);  // 0053DD40 push eax
        c.ecx = c.ecx + 0x860u;  // 0053DD41 add ecx, 0x860
        Push(c, c.ecx);  // 0053DD47 push ecx
        W32(c.esp + 0x1B4u, 0x36u);  // 0053DD48 mov dword ptr [esp+0x1B4], 0x36
        CallAt(c, 0x0011B4B0, 0x0053DD58);  // 0053DD53 call 0x0011B4B0
        W32(c.esp + 0x1B4u, 0xFFFFFFFFu);  // 0053DD58 mov dword ptr [esp+0x1B4], 0xFFFFFFFF
        c.ecx = c.esp + 0x40u;  // 0053DD63 lea ecx, [esp+0x40]
        goto loc_0053E7D4;  // 0053DD67 jmp 0x0053E7D4
    }
    if (c.eax == 0x4u) {  // 0053DD6F jnz 0x0053DDC0
        c.eax = R32(0x921E04u);  // 0053DD71 mov eax, [0x00921E04]
        Push(c, 0x803144u);  // 0053DD76 push 0x803144
        c.ecx = c.esp + 0x44u;  // 0053DD7B lea ecx, [esp+0x44]
        W8(c.eax + 0x954u, uint8_t((c.ebx & 0xFF)));  // 0053DD7F mov byte ptr [eax+0x954], bl
        CallAt(c, 0x0011EB50, 0x0053DD8A);  // 0053DD85 call 0x0011EB50
        c.edx = R32(0x921E04u);  // 0053DD8A mov edx, [0x00921E04]
        c.ecx = c.esp + 0x40u;  // 0053DD90 lea ecx, [esp+0x40]
        Push(c, c.ecx);  // 0053DD94 push ecx
        c.edx = c.edx + 0x934u;  // 0053DD95 add edx, 0x934
        Push(c, c.edx);  // 0053DD9B push edx
        W32(c.esp + 0x1B4u, 0x37u);  // 0053DD9C mov dword ptr [esp+0x1B4], 0x37
        CallAt(c, 0x0011B4B0, 0x0053DDAC);  // 0053DDA7 call 0x0011B4B0
        W32(c.esp + 0x1B4u, 0xFFFFFFFFu);  // 0053DDAC mov dword ptr [esp+0x1B4], 0xFFFFFFFF
        c.ecx = c.esp + 0x48u;  // 0053DDB7 lea ecx, [esp+0x48]
        goto loc_0053EBE9;  // 0053DDBB jmp 0x0053EBE9
    }
    if (c.eax == 0x5u) {  // 0053DDC3 jnz 0x0053DE20
        c.ecx = R32(0x921E04u);  // 0053DDC5 mov ecx, [0x00921E04]
        W8(c.ecx + 0x954u, uint8_t((c.ebx & 0xFF)));  // 0053DDCB mov byte ptr [ecx+0x954], bl
        Push(c, 0x803128u);  // 0053DDD1 push 0x803128
        c.ecx = c.esp + 0x4Cu;  // 0053DDD6 lea ecx, [esp+0x4C]
        CallAt(c, 0x0011EB50, 0x0053DDDF);  // 0053DDDA call 0x0011EB50
        c.eax = R32(0x921E04u);  // 0053DDDF mov eax, [0x00921E04]
        c.edx = c.esp + 0x48u;  // 0053DDE4 lea edx, [esp+0x48]
        Push(c, c.edx);  // 0053DDE8 push edx
        c.eax = c.eax + 0x934u;  // 0053DDE9 add eax, 0x934
        Push(c, c.eax);  // 0053DDEE push eax
        W32(c.esp + 0x1B4u, 0x38u);  // 0053DDEF mov dword ptr [esp+0x1B4], 0x38
        CallAt(c, 0x0011B4B0, 0x0053DDFF);  // 0053DDFA call 0x0011B4B0
        c.esp = c.esp + 0x8u;  // 0053DDFF add esp, 0x08
        c.ecx = c.esp + 0x48u;  // 0053DE02 lea ecx, [esp+0x48]
        W32(c.esp + 0x1ACu, 0xFFFFFFFFu);  // 0053DE06 mov dword ptr [esp+0x1AC], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x0053DE16);  // 0053DE11 call 0x0011D640
        Push(c, 0x3FC00000u);  // 0053DE16 push 0x3FC00000
        goto loc_0053EA01;  // 0053DE1B jmp 0x0053EA01
    }
    if (c.eax == 0x6u) {  // 0053DE23 jnz 0x0053DE82
        c.edx = R32(0x921E04u);  // 0053DE25 mov edx, [0x00921E04]
        Push(c, 0x80310Cu);  // 0053DE2B push 0x80310C
        c.ecx = c.esp + 0x54u;  // 0053DE30 lea ecx, [esp+0x54]
        W8(c.edx + 0x954u, uint8_t((c.ebx & 0xFF)));  // 0053DE34 mov byte ptr [edx+0x954], bl
        CallAt(c, 0x0011EB50, 0x0053DE3F);  // 0053DE3A call 0x0011EB50
        c.ecx = R32(0x921E04u);  // 0053DE3F mov ecx, [0x00921E04]
        c.eax = c.esp + 0x50u;  // 0053DE45 lea eax, [esp+0x50]
        Push(c, c.eax);  // 0053DE49 push eax
        c.ecx = c.ecx + 0x860u;  // 0053DE4A add ecx, 0x860
        Push(c, c.ecx);  // 0053DE50 push ecx
        W32(c.esp + 0x1B4u, 0x39u);  // 0053DE51 mov dword ptr [esp+0x1B4], 0x39
        CallAt(c, 0x0011B4B0, 0x0053DE61);  // 0053DE5C call 0x0011B4B0
        c.esp = c.esp + 0x8u;  // 0053DE61 add esp, 0x08
        c.ecx = c.esp + 0x50u;  // 0053DE64 lea ecx, [esp+0x50]
        W32(c.esp + 0x1ACu, 0xFFFFFFFFu);  // 0053DE68 mov dword ptr [esp+0x1AC], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x0053DE78);  // 0053DE73 call 0x0011D640
        Push(c, 0x40100000u);  // 0053DE78 push 0x40100000
        goto loc_0053E7E1;  // 0053DE7D jmp 0x0053E7E1
    }
    if (c.eax != 0x7u) goto loc_0053EC0A;  // 0053DE85 jnz 0x0053EC0A
    c.eax = R32(0x921E04u);  // 0053DE8B mov eax, [0x00921E04]
    Push(c, 0x8030F0u);  // 0053DE90 push 0x8030F0
    c.ecx = c.esp + 0x5Cu;  // 0053DE95 lea ecx, [esp+0x5C]
    W8(c.eax + 0x954u, uint8_t((c.ebx & 0xFF)));  // 0053DE99 mov byte ptr [eax+0x954], bl
    CallAt(c, 0x0011EB50, 0x0053DEA4);  // 0053DE9F call 0x0011EB50
    c.edx = R32(0x921E04u);  // 0053DEA4 mov edx, [0x00921E04]
    c.ecx = c.esp + 0x58u;  // 0053DEAA lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 0053DEAE push ecx
    c.edx = c.edx + 0x934u;  // 0053DEAF add edx, 0x934
    Push(c, c.edx);  // 0053DEB5 push edx
    W32(c.esp + 0x1B4u, 0x3Au);  // 0053DEB6 mov dword ptr [esp+0x1B4], 0x3A
    CallAt(c, 0x0011B4B0, 0x0053DEC6);  // 0053DEC1 call 0x0011B4B0
    c.esp = c.esp + 0x8u;  // 0053DEC6 add esp, 0x08
    c.ecx = c.esp + 0x58u;  // 0053DEC9 lea ecx, [esp+0x58]
    W32(c.esp + 0x1ACu, 0xFFFFFFFFu);  // 0053DECD mov dword ptr [esp+0x1AC], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0053DEDD);  // 0053DED8 call 0x0011D640
    Push(c, 0x3FC00000u);  // 0053DEDD push 0x3FC00000
    goto loc_0053EBF6;  // 0053DEE2 jmp 0x0053EBF6
loc_0053DEE7:
    c.eax = R32(c.esp + 0x1BCu);  // 0053DEE7 mov eax, [esp+0x1BC]
    if (c.eax == 0) {  // 0053DEF0 jnz 0x0053DFA1
        c.ecx = R32(0x921E04u);  // 0053DEF6 mov ecx, [0x00921E04]
        W8(c.ecx + 0x954u, uint8_t(0x1u));  // 0053DEFC mov byte ptr [ecx+0x954], 0x01
        Push(c, 0x8030D4u);  // 0053DF03 push 0x8030D4
        c.ecx = c.esp + 0x64u;  // 0053DF08 lea ecx, [esp+0x64]
        CallAt(c, 0x0011EB50, 0x0053DF11);  // 0053DF0C call 0x0011EB50
        c.eax = R32(0x921E04u);  // 0053DF11 mov eax, [0x00921E04]
        c.edx = c.esp + 0x60u;  // 0053DF16 lea edx, [esp+0x60]
        Push(c, c.edx);  // 0053DF1A push edx
        c.eax = c.eax + 0x860u;  // 0053DF1B add eax, 0x860
        Push(c, c.eax);  // 0053DF20 push eax
        W32(c.esp + 0x1B4u, 0x3Bu);  // 0053DF21 mov dword ptr [esp+0x1B4], 0x3B
        CallAt(c, 0x0011B4B0, 0x0053DF31);  // 0053DF2C call 0x0011B4B0
        c.esi = c.esi | 0xFFFFFFFFu;  // 0053DF31 or esi, 0xFFFFFFFF
        c.esp = c.esp + 0x8u;  // 0053DF34 add esp, 0x08
        c.ecx = c.esp + 0x60u;  // 0053DF37 lea ecx, [esp+0x60]
        W32(c.esp + 0x1ACu, c.esi);  // 0053DF3B mov [esp+0x1AC], esi
        CallAt(c, 0x0011D640, 0x0053DF47);  // 0053DF42 call 0x0011D640
        Push(c, 0x3F99999Au);  // 0053DF47 push 0x3F99999A
        CallAt(c, 0x0011E4F0, 0x0053DF51);  // 0053DF4C call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 0053DF51 add esp, 0x04
        Push(c, 0x8030BCu);  // 0053DF54 push 0x8030BC
        c.ecx = c.esp + 0x6Cu;  // 0053DF59 lea ecx, [esp+0x6C]
        CallAt(c, 0x0011EB50, 0x0053DF62);  // 0053DF5D call 0x0011EB50
        c.edx = R32(0x921E04u);  // 0053DF62 mov edx, [0x00921E04]
        c.ecx = c.esp + 0x68u;  // 0053DF68 lea ecx, [esp+0x68]
        Push(c, c.ecx);  // 0053DF6C push ecx
        c.edx = c.edx + 0x934u;  // 0053DF6D add edx, 0x934
        Push(c, c.edx);  // 0053DF73 push edx
        W32(c.esp + 0x1B4u, 0x3Cu);  // 0053DF74 mov dword ptr [esp+0x1B4], 0x3C
        CallAt(c, 0x0011B4B0, 0x0053DF84);  // 0053DF7F call 0x0011B4B0
        c.esp = c.esp + 0x8u;  // 0053DF84 add esp, 0x08
        c.ecx = c.esp + 0x68u;  // 0053DF87 lea ecx, [esp+0x68]
        W32(c.esp + 0x1ACu, c.esi);  // 0053DF8B mov [esp+0x1AC], esi
        CallAt(c, 0x0011D640, 0x0053DF97);  // 0053DF92 call 0x0011D640
        Push(c, 0x3F800000u);  // 0053DF97 push 0x3F800000
        goto loc_0053EBF6;  // 0053DF9C jmp 0x0053EBF6
    }
    c.ebx = 0x1u;  // 0053DFA1 mov ebx, 0x01
    if (c.eax == c.ebx) {  // 0053DFA8 jnz 0x0053DFED
        c.ecx = R32(0x921E04u);  // 0053DFAA mov ecx, [0x00921E04]
        W8(c.ecx + 0x954u, uint8_t((c.ebx & 0xFF)));  // 0053DFB0 mov byte ptr [ecx+0x954], bl
        Push(c, 0x8030A0u);  // 0053DFB6 push 0x8030A0
        c.ecx = c.esp + 0x74u;  // 0053DFBB lea ecx, [esp+0x74]
        CallAt(c, 0x0011EB50, 0x0053DFC4);  // 0053DFBF call 0x0011EB50
        c.eax = R32(0x921E04u);  // 0053DFC4 mov eax, [0x00921E04]
        c.edx = c.esp + 0x70u;  // 0053DFC9 lea edx, [esp+0x70]
        Push(c, c.edx);  // 0053DFCD push edx
        c.eax = c.eax + 0x934u;  // 0053DFCE add eax, 0x934
        Push(c, c.eax);  // 0053DFD3 push eax
        W32(c.esp + 0x1B4u, 0x3Du);  // 0053DFD4 mov dword ptr [esp+0x1B4], 0x3D
        CallAt(c, 0x0011B4B0, 0x0053DFE4);  // 0053DFDF call 0x0011B4B0
        c.ecx = c.esp + 0x78u;  // 0053DFE4 lea ecx, [esp+0x78]
        goto loc_0053E9E9;  // 0053DFE8 jmp 0x0053E9E9
    }
    if (c.eax != 0x2u) goto loc_0053E1B7;  // 0053DFF0 jnz 0x0053E1B7
    c.edx = R32(0x921E04u);  // 0053DFF6 mov edx, [0x00921E04]
    Push(c, 0x802964u);  // 0053DFFC push 0x802964
    c.ecx = c.esp + 0x7Cu;  // 0053E001 lea ecx, [esp+0x7C]
    W8(c.edx + 0x954u, uint8_t((c.ebx & 0xFF)));  // 0053E005 mov byte ptr [edx+0x954], bl
    CallAt(c, 0x0011EB50, 0x0053E010);  // 0053E00B call 0x0011EB50
    c.ecx = R32(0x921E04u);  // 0053E010 mov ecx, [0x00921E04]
    c.eax = c.esp + 0x78u;  // 0053E016 lea eax, [esp+0x78]
    Push(c, c.eax);  // 0053E01A push eax
    c.ecx = c.ecx + 0x860u;  // 0053E01B add ecx, 0x860
    Push(c, c.ecx);  // 0053E021 push ecx
    W32(c.esp + 0x1B4u, 0x3Eu);  // 0053E022 mov dword ptr [esp+0x1B4], 0x3E
    CallAt(c, 0x0011B4B0, 0x0053E032);  // 0053E02D call 0x0011B4B0
    c.esi = c.esi | 0xFFFFFFFFu;  // 0053E032 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 0053E035 add esp, 0x08
    c.ecx = c.esp + 0x78u;  // 0053E038 lea ecx, [esp+0x78]
    W32(c.esp + 0x1ACu, c.esi);  // 0053E03C mov [esp+0x1AC], esi
    CallAt(c, 0x0011D640, 0x0053E048);  // 0053E043 call 0x0011D640
    Push(c, 0x404CCCCDu);  // 0053E048 push 0x404CCCCD
    CallAt(c, 0x0011E4F0, 0x0053E052);  // 0053E04D call 0x0011E4F0
    c.eax = R32(0x921E04u);  // 0053E052 mov eax, [0x00921E04]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x908u)));  // 0053E057 mov cl, byte ptr [eax+0x908]
    c.esp = c.esp + 0x4u;  // 0053E05D add esp, 0x04
    if ((c.ecx & 0xFF) == 0) {  // 0053E062 jnz 0x0053E0C0
        Push(c, 0x802948u);  // 0053E064 push 0x802948
        c.ecx = c.esp + 0x84u;  // 0053E069 lea ecx, [esp+0x84]
        CallAt(c, 0x0011EB50, 0x0053E075);  // 0053E070 call 0x0011EB50
        c.eax = R32(0x921E04u);  // 0053E075 mov eax, [0x00921E04]
        c.edx = c.esp + 0x80u;  // 0053E07A lea edx, [esp+0x80]
        Push(c, c.edx);  // 0053E081 push edx
        c.eax = c.eax + 0x848u;  // 0053E082 add eax, 0x848
        Push(c, c.eax);  // 0053E087 push eax
        W32(c.esp + 0x1B4u, 0x3Fu);  // 0053E088 mov dword ptr [esp+0x1B4], 0x3F
        CallAt(c, 0x0011B4B0, 0x0053E098);  // 0053E093 call 0x0011B4B0
        c.esp = c.esp + 0x8u;  // 0053E098 add esp, 0x08
        c.ecx = c.esp + 0x80u;  // 0053E09B lea ecx, [esp+0x80]
        W32(c.esp + 0x1ACu, c.esi);  // 0053E0A2 mov [esp+0x1AC], esi
        CallAt(c, 0x0011D640, 0x0053E0AE);  // 0053E0A9 call 0x0011D640
        Push(c, 0x3FE66666u);  // 0053E0AE push 0x3FE66666
        CallAt(c, 0x0011E4F0, 0x0053E0B8);  // 0053E0B3 call 0x0011E4F0
        c.eax = R32(0x921E04u);  // 0053E0B8 mov eax, [0x00921E04]
        c.esp = c.esp + 0x4u;  // 0053E0BD add esp, 0x04
    }
    if (c.eax != 0) {  // 0053E0C2 jz 0x0053E0C9
        c.edi = c.eax + 0x4u;  // 0053E0C4 lea edi, [eax+0x04]
        goto loc_0053E0CB;  // 0053E0C7 jmp 0x0053E0CB
    }
    c.edi = 0u;  // 0053E0C9 xor edi, edi
loc_0053E0CB:
    Push(c, 0x802C4Cu);  // 0053E0CB push 0x802C4C
    c.ecx = c.esp + 0x184u;  // 0053E0D0 lea ecx, [esp+0x184]
    CallAt(c, 0x0011EB50, 0x0053E0DC);  // 0053E0D7 call 0x0011EB50
    c.edx = R32(c.edi);  // 0053E0DC mov edx, [edi]
    c.ecx = c.esp + 0xCu;  // 0053E0DE lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0053E0E2 push ecx
    Push(c, c.eax);  // 0053E0E3 push eax
    Push(c, c.ecx);  // 0053E0E4 push ecx
    c.eax = c.esp;  // 0053E0E5 mov eax, esp
    W32(c.esp + 0x19Cu, c.esp);  // 0053E0E7 mov [esp+0x19C], esp
    Push(c, 0x5335F0u);  // 0053E0EE push 0x5335F0
    Push(c, 0x0u);  // 0053E0F3 push 0x00
    Push(c, 0x0u);  // 0053E0F5 push 0x00
    Push(c, 0x0u);  // 0053E0F7 push 0x00
    Push(c, 0x0u);  // 0053E0F9 push 0x00
    W32(c.esp + 0x1CCu, 0x40u);  // 0053E0FB mov dword ptr [esp+0x1CC], 0x40
    W32(c.esp + 0x2Cu, 0x99u);  // 0053E106 mov dword ptr [esp+0x2C], 0x99
    W32(c.eax, c.edx);  // 0053E10E mov [eax], edx
    CallAt(c, 0x004B0950, 0x0053E115);  // 0053E110 call 0x004B0950
    c.esp = c.esp + 0x20u;  // 0053E115 add esp, 0x20
    c.ecx = c.esp + 0x180u;  // 0053E118 lea ecx, [esp+0x180]
    W32(c.esp + 0x1ACu, c.esi);  // 0053E11F mov [esp+0x1AC], esi
    CallAt(c, 0x0011D640, 0x0053E12B);  // 0053E126 call 0x0011D640
    c.eax = R32(0x921E04u);  // 0053E12B mov eax, [0x00921E04]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x908u)));  // 0053E130 mov cl, byte ptr [eax+0x908]
    if ((c.ecx & 0xFF) == 0) {  // 0053E138 jnz 0x0053E193
        Push(c, 0x80292Cu);  // 0053E13A push 0x80292C
        c.ecx = c.esp + 0x8Cu;  // 0053E13F lea ecx, [esp+0x8C]
        CallAt(c, 0x0011EB50, 0x0053E14B);  // 0053E146 call 0x0011EB50
        c.edx = R32(0x921E04u);  // 0053E14B mov edx, [0x00921E04]
        c.ecx = c.esp + 0x88u;  // 0053E151 lea ecx, [esp+0x88]
        Push(c, c.ecx);  // 0053E158 push ecx
        c.edx = c.edx + 0x890u;  // 0053E159 add edx, 0x890
        Push(c, c.edx);  // 0053E15F push edx
        W32(c.esp + 0x1B4u, 0x41u);  // 0053E160 mov dword ptr [esp+0x1B4], 0x41
        CallAt(c, 0x0011B4B0, 0x0053E170);  // 0053E16B call 0x0011B4B0
        c.esp = c.esp + 0x8u;  // 0053E170 add esp, 0x08
        c.ecx = c.esp + 0x88u;  // 0053E173 lea ecx, [esp+0x88]
        W32(c.esp + 0x1ACu, c.esi);  // 0053E17A mov [esp+0x1AC], esi
        CallAt(c, 0x0011D640, 0x0053E186);  // 0053E181 call 0x0011D640
        Push(c, 0x40A00000u);  // 0053E186 push 0x40A00000
        CallAt(c, 0x0011E4F0, 0x0053E190);  // 0053E18B call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 0053E190 add esp, 0x04
    }
    c.eax = R32(0x921E04u);  // 0053E193 mov eax, [0x00921E04]
    W8(c.eax + 0x954u, uint8_t(0x0u));  // 0053E198 mov byte ptr [eax+0x954], 0x00
    c.ecx = R32(c.esp + 0x1A4u);  // 0053E19F mov ecx, [esp+0x1A4]
    W32(c.fs_base, c.ecx);  // 0053E1A6 mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 0053E1AD pop edi
    c.esi = Pop(c);  // 0053E1AE pop esi
    c.ebx = Pop(c);  // 0053E1AF pop ebx
    c.esp = c.esp + 0x1A4u;  // 0053E1B0 add esp, 0x1A4
    return Ret(c);  // 0053E1B6 ret
loc_0053E1B7:
    if (c.eax == 0x3u) {  // 0053E1BA jnz 0x0053E27C
        c.ecx = R32(0x921E04u);  // 0053E1C0 mov ecx, [0x00921E04]
        W8(c.ecx + 0x954u, uint8_t((c.ebx & 0xFF)));  // 0053E1C6 mov byte ptr [ecx+0x954], bl
        Push(c, 0x802914u);  // 0053E1CC push 0x802914
        c.ecx = c.esp + 0x94u;  // 0053E1D1 lea ecx, [esp+0x94]
        CallAt(c, 0x0011EB50, 0x0053E1DD);  // 0053E1D8 call 0x0011EB50
        c.eax = R32(0x921E04u);  // 0053E1DD mov eax, [0x00921E04]
        c.edx = c.esp + 0x90u;  // 0053E1E2 lea edx, [esp+0x90]
        Push(c, c.edx);  // 0053E1E9 push edx
        c.eax = c.eax + 0x860u;  // 0053E1EA add eax, 0x860
        Push(c, c.eax);  // 0053E1EF push eax
        W32(c.esp + 0x1B4u, 0x42u);  // 0053E1F0 mov dword ptr [esp+0x1B4], 0x42
        CallAt(c, 0x0011B4B0, 0x0053E200);  // 0053E1FB call 0x0011B4B0
        c.esi = c.esi | 0xFFFFFFFFu;  // 0053E200 or esi, 0xFFFFFFFF
        c.esp = c.esp + 0x8u;  // 0053E203 add esp, 0x08
        c.ecx = c.esp + 0x90u;  // 0053E206 lea ecx, [esp+0x90]
        W32(c.esp + 0x1ACu, c.esi);  // 0053E20D mov [esp+0x1AC], esi
        CallAt(c, 0x0011D640, 0x0053E219);  // 0053E214 call 0x0011D640
        Push(c, 0x3F4CCCCDu);  // 0053E219 push 0x3F4CCCCD
        CallAt(c, 0x0011E4F0, 0x0053E223);  // 0053E21E call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 0053E223 add esp, 0x04
        Push(c, 0x8028FCu);  // 0053E226 push 0x8028FC
        c.ecx = c.esp + 0x9Cu;  // 0053E22B lea ecx, [esp+0x9C]
        CallAt(c, 0x0011EB50, 0x0053E237);  // 0053E232 call 0x0011EB50
        c.edx = R32(0x921E04u);  // 0053E237 mov edx, [0x00921E04]
        c.ecx = c.esp + 0x98u;  // 0053E23D lea ecx, [esp+0x98]
        Push(c, c.ecx);  // 0053E244 push ecx
        c.edx = c.edx + 0x934u;  // 0053E245 add edx, 0x934
        Push(c, c.edx);  // 0053E24B push edx
        W32(c.esp + 0x1B4u, 0x43u);  // 0053E24C mov dword ptr [esp+0x1B4], 0x43
        CallAt(c, 0x0011B4B0, 0x0053E25C);  // 0053E257 call 0x0011B4B0
        c.esp = c.esp + 0x8u;  // 0053E25C add esp, 0x08
        c.ecx = c.esp + 0x98u;  // 0053E25F lea ecx, [esp+0x98]
        W32(c.esp + 0x1ACu, c.esi);  // 0053E266 mov [esp+0x1AC], esi
        CallAt(c, 0x0011D640, 0x0053E272);  // 0053E26D call 0x0011D640
        Push(c, 0x3F4CCCCDu);  // 0053E272 push 0x3F4CCCCD
        goto loc_0053EBF6;  // 0053E277 jmp 0x0053EBF6
    }
    if (c.eax == 0x4u) {  // 0053E27F jnz 0x0053E32D
        c.ecx = R32(0x921E04u);  // 0053E285 mov ecx, [0x00921E04]
        W8(c.ecx + 0x954u, uint8_t((c.ebx & 0xFF)));  // 0053E28B mov byte ptr [ecx+0x954], bl
        Push(c, 0x803084u);  // 0053E291 push 0x803084
        c.ecx = c.esp + 0xA4u;  // 0053E296 lea ecx, [esp+0xA4]
        CallAt(c, 0x0011EB50, 0x0053E2A2);  // 0053E29D call 0x0011EB50
        c.eax = R32(0x921E04u);  // 0053E2A2 mov eax, [0x00921E04]
        c.edx = c.esp + 0xA0u;  // 0053E2A7 lea edx, [esp+0xA0]
        Push(c, c.edx);  // 0053E2AE push edx
        c.eax = c.eax + 0x860u;  // 0053E2AF add eax, 0x860
        Push(c, c.eax);  // 0053E2B4 push eax
        W32(c.esp + 0x1B4u, 0x44u);  // 0053E2B5 mov dword ptr [esp+0x1B4], 0x44
        CallAt(c, 0x0011B4B0, 0x0053E2C5);  // 0053E2C0 call 0x0011B4B0
        c.esi = c.esi | 0xFFFFFFFFu;  // 0053E2C5 or esi, 0xFFFFFFFF
        c.esp = c.esp + 0x8u;  // 0053E2C8 add esp, 0x08
        c.ecx = c.esp + 0xA0u;  // 0053E2CB lea ecx, [esp+0xA0]
        W32(c.esp + 0x1ACu, c.esi);  // 0053E2D2 mov [esp+0x1AC], esi
        CallAt(c, 0x0011D640, 0x0053E2DE);  // 0053E2D9 call 0x0011D640
        Push(c, 0x40000000u);  // 0053E2DE push 0x40000000
        CallAt(c, 0x0011E4F0, 0x0053E2E8);  // 0053E2E3 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 0053E2E8 add esp, 0x04
        Push(c, 0x803068u);  // 0053E2EB push 0x803068
        c.ecx = c.esp + 0xACu;  // 0053E2F0 lea ecx, [esp+0xAC]
        CallAt(c, 0x0011EB50, 0x0053E2FC);  // 0053E2F7 call 0x0011EB50
        c.edx = R32(0x921E04u);  // 0053E2FC mov edx, [0x00921E04]
        c.ecx = c.esp + 0xA8u;  // 0053E302 lea ecx, [esp+0xA8]
        Push(c, c.ecx);  // 0053E309 push ecx
        c.edx = c.edx + 0x934u;  // 0053E30A add edx, 0x934
        Push(c, c.edx);  // 0053E310 push edx
        W32(c.esp + 0x1B4u, 0x45u);  // 0053E311 mov dword ptr [esp+0x1B4], 0x45
        CallAt(c, 0x0011B4B0, 0x0053E321);  // 0053E31C call 0x0011B4B0
        c.ecx = c.esp + 0xB0u;  // 0053E321 lea ecx, [esp+0xB0]
        goto loc_0053EBE2;  // 0053E328 jmp 0x0053EBE2
    }
    if (c.eax == 0x5u) {  // 0053E330 jnz 0x0053E44B
        c.ecx = R32(0x921E04u);  // 0053E336 mov ecx, [0x00921E04]
        W8(c.ecx + 0x954u, uint8_t((c.ebx & 0xFF)));  // 0053E33C mov byte ptr [ecx+0x954], bl
        Push(c, 0x80304Cu);  // 0053E342 push 0x80304C
        c.ecx = c.esp + 0xB4u;  // 0053E347 lea ecx, [esp+0xB4]
        CallAt(c, 0x0011EB50, 0x0053E353);  // 0053E34E call 0x0011EB50
        c.eax = R32(0x921E04u);  // 0053E353 mov eax, [0x00921E04]
        c.edx = c.esp + 0xB0u;  // 0053E358 lea edx, [esp+0xB0]
        Push(c, c.edx);  // 0053E35F push edx
        c.eax = c.eax + 0x848u;  // 0053E360 add eax, 0x848
        Push(c, c.eax);  // 0053E365 push eax
        W32(c.esp + 0x1B4u, 0x46u);  // 0053E366 mov dword ptr [esp+0x1B4], 0x46
        CallAt(c, 0x0011B4B0, 0x0053E376);  // 0053E371 call 0x0011B4B0
        c.esi = c.esi | 0xFFFFFFFFu;  // 0053E376 or esi, 0xFFFFFFFF
        c.esp = c.esp + 0x8u;  // 0053E379 add esp, 0x08
        c.ecx = c.esp + 0xB0u;  // 0053E37C lea ecx, [esp+0xB0]
        W32(c.esp + 0x1ACu, c.esi);  // 0053E383 mov [esp+0x1AC], esi
        CallAt(c, 0x0011D640, 0x0053E38F);  // 0053E38A call 0x0011D640
        Push(c, 0x3FC00000u);  // 0053E38F push 0x3FC00000
        CallAt(c, 0x0011E4F0, 0x0053E399);  // 0053E394 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 0053E399 add esp, 0x04
        Push(c, 0x803030u);  // 0053E39C push 0x803030
        c.ecx = c.esp + 0xBCu;  // 0053E3A1 lea ecx, [esp+0xBC]
        CallAt(c, 0x0011EB50, 0x0053E3AD);  // 0053E3A8 call 0x0011EB50
        c.edx = R32(0x921E04u);  // 0053E3AD mov edx, [0x00921E04]
        c.ecx = c.esp + 0xB8u;  // 0053E3B3 lea ecx, [esp+0xB8]
        Push(c, c.ecx);  // 0053E3BA push ecx
        c.edx = c.edx + 0x860u;  // 0053E3BB add edx, 0x860
        Push(c, c.edx);  // 0053E3C1 push edx
        W32(c.esp + 0x1B4u, 0x47u);  // 0053E3C2 mov dword ptr [esp+0x1B4], 0x47
        CallAt(c, 0x0011B4B0, 0x0053E3D2);  // 0053E3CD call 0x0011B4B0
        c.esp = c.esp + 0x8u;  // 0053E3D2 add esp, 0x08
        c.ecx = c.esp + 0xB8u;  // 0053E3D5 lea ecx, [esp+0xB8]
        W32(c.esp + 0x1ACu, c.esi);  // 0053E3DC mov [esp+0x1AC], esi
        CallAt(c, 0x0011D640, 0x0053E3E8);  // 0053E3E3 call 0x0011D640
        Push(c, 0x3F800000u);  // 0053E3E8 push 0x3F800000
        CallAt(c, 0x0011E4F0, 0x0053E3F2);  // 0053E3ED call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 0053E3F2 add esp, 0x04
        Push(c, 0x803014u);  // 0053E3F5 push 0x803014
        c.ecx = c.esp + 0xC4u;  // 0053E3FA lea ecx, [esp+0xC4]
        CallAt(c, 0x0011EB50, 0x0053E406);  // 0053E401 call 0x0011EB50
        c.ecx = R32(0x921E04u);  // 0053E406 mov ecx, [0x00921E04]
        c.eax = c.esp + 0xC0u;  // 0053E40C lea eax, [esp+0xC0]
        Push(c, c.eax);  // 0053E413 push eax
        c.ecx = c.ecx + 0x848u;  // 0053E414 add ecx, 0x848
        Push(c, c.ecx);  // 0053E41A push ecx
        W32(c.esp + 0x1B4u, 0x48u);  // 0053E41B mov dword ptr [esp+0x1B4], 0x48
        CallAt(c, 0x0011B4B0, 0x0053E42B);  // 0053E426 call 0x0011B4B0
        c.esp = c.esp + 0x8u;  // 0053E42B add esp, 0x08
        c.ecx = c.esp + 0xC0u;  // 0053E42E lea ecx, [esp+0xC0]
        W32(c.esp + 0x1ACu, c.esi);  // 0053E435 mov [esp+0x1AC], esi
        CallAt(c, 0x0011D640, 0x0053E441);  // 0053E43C call 0x0011D640
        Push(c, 0x3FC00000u);  // 0053E441 push 0x3FC00000
        goto loc_0053E7E1;  // 0053E446 jmp 0x0053E7E1
    }
    if (c.eax == 0x6u) {  // 0053E44E jnz 0x0053E4A8
        c.eax = R32(0x921E04u);  // 0053E450 mov eax, [0x00921E04]
        Push(c, 0x802FF8u);  // 0053E455 push 0x802FF8
        c.ecx = c.esp + 0xCCu;  // 0053E45A lea ecx, [esp+0xCC]
        W8(c.eax + 0x954u, uint8_t((c.ebx & 0xFF)));  // 0053E461 mov byte ptr [eax+0x954], bl
        CallAt(c, 0x0011EB50, 0x0053E46C);  // 0053E467 call 0x0011EB50
        c.edx = R32(0x921E04u);  // 0053E46C mov edx, [0x00921E04]
        c.ecx = c.esp + 0xC8u;  // 0053E472 lea ecx, [esp+0xC8]
        Push(c, c.ecx);  // 0053E479 push ecx
        c.edx = c.edx + 0x848u;  // 0053E47A add edx, 0x848
        Push(c, c.edx);  // 0053E480 push edx
        W32(c.esp + 0x1B4u, 0x49u);  // 0053E481 mov dword ptr [esp+0x1B4], 0x49
        CallAt(c, 0x0011B4B0, 0x0053E491);  // 0053E48C call 0x0011B4B0
        W32(c.esp + 0x1B4u, 0xFFFFFFFFu);  // 0053E491 mov dword ptr [esp+0x1B4], 0xFFFFFFFF
        c.ecx = c.esp + 0xD0u;  // 0053E49C lea ecx, [esp+0xD0]
        goto loc_0053EBE9;  // 0053E4A3 jmp 0x0053EBE9
    }
    if (c.eax == 0x7u) {  // 0053E4AB jnz 0x0053E56D
        c.ecx = R32(0x921E04u);  // 0053E4B1 mov ecx, [0x00921E04]
        W8(c.ecx + 0x954u, uint8_t((c.ebx & 0xFF)));  // 0053E4B7 mov byte ptr [ecx+0x954], bl
        Push(c, 0x802FDCu);  // 0053E4BD push 0x802FDC
        c.ecx = c.esp + 0xD4u;  // 0053E4C2 lea ecx, [esp+0xD4]
        CallAt(c, 0x0011EB50, 0x0053E4CE);  // 0053E4C9 call 0x0011EB50
        c.eax = R32(0x921E04u);  // 0053E4CE mov eax, [0x00921E04]
        c.edx = c.esp + 0xD0u;  // 0053E4D3 lea edx, [esp+0xD0]
        Push(c, c.edx);  // 0053E4DA push edx
        c.eax = c.eax + 0x934u;  // 0053E4DB add eax, 0x934
        Push(c, c.eax);  // 0053E4E0 push eax
        W32(c.esp + 0x1B4u, 0x4Au);  // 0053E4E1 mov dword ptr [esp+0x1B4], 0x4A
        CallAt(c, 0x0011B4B0, 0x0053E4F1);  // 0053E4EC call 0x0011B4B0
        c.esi = c.esi | 0xFFFFFFFFu;  // 0053E4F1 or esi, 0xFFFFFFFF
        c.esp = c.esp + 0x8u;  // 0053E4F4 add esp, 0x08
        c.ecx = c.esp + 0xD0u;  // 0053E4F7 lea ecx, [esp+0xD0]
        W32(c.esp + 0x1ACu, c.esi);  // 0053E4FE mov [esp+0x1AC], esi
        CallAt(c, 0x0011D640, 0x0053E50A);  // 0053E505 call 0x0011D640
        Push(c, 0x3FC00000u);  // 0053E50A push 0x3FC00000
        CallAt(c, 0x0011E4F0, 0x0053E514);  // 0053E50F call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 0053E514 add esp, 0x04
        Push(c, 0x802FC0u);  // 0053E517 push 0x802FC0
        c.ecx = c.esp + 0xDCu;  // 0053E51C lea ecx, [esp+0xDC]
        CallAt(c, 0x0011EB50, 0x0053E528);  // 0053E523 call 0x0011EB50
        c.edx = R32(0x921E04u);  // 0053E528 mov edx, [0x00921E04]
        c.ecx = c.esp + 0xD8u;  // 0053E52E lea ecx, [esp+0xD8]
        Push(c, c.ecx);  // 0053E535 push ecx
        c.edx = c.edx + 0x860u;  // 0053E536 add edx, 0x860
        Push(c, c.edx);  // 0053E53C push edx
        W32(c.esp + 0x1B4u, 0x4Bu);  // 0053E53D mov dword ptr [esp+0x1B4], 0x4B
        CallAt(c, 0x0011B4B0, 0x0053E54D);  // 0053E548 call 0x0011B4B0
        c.esp = c.esp + 0x8u;  // 0053E54D add esp, 0x08
        c.ecx = c.esp + 0xD8u;  // 0053E550 lea ecx, [esp+0xD8]
        W32(c.esp + 0x1ACu, c.esi);  // 0053E557 mov [esp+0x1AC], esi
        CallAt(c, 0x0011D640, 0x0053E563);  // 0053E55E call 0x0011D640
        Push(c, 0x3FC00000u);  // 0053E563 push 0x3FC00000
        goto loc_0053EBF6;  // 0053E568 jmp 0x0053EBF6
    }
    if (c.eax == 0x8u) {  // 0053E570 jnz 0x0053E61E
        c.ecx = R32(0x921E04u);  // 0053E576 mov ecx, [0x00921E04]
        W8(c.ecx + 0x954u, uint8_t((c.ebx & 0xFF)));  // 0053E57C mov byte ptr [ecx+0x954], bl
        Push(c, 0x802FA4u);  // 0053E582 push 0x802FA4
        c.ecx = c.esp + 0xE4u;  // 0053E587 lea ecx, [esp+0xE4]
        CallAt(c, 0x0011EB50, 0x0053E593);  // 0053E58E call 0x0011EB50
        c.eax = R32(0x921E04u);  // 0053E593 mov eax, [0x00921E04]
        c.edx = c.esp + 0xE0u;  // 0053E598 lea edx, [esp+0xE0]
        Push(c, c.edx);  // 0053E59F push edx
        c.eax = c.eax + 0x860u;  // 0053E5A0 add eax, 0x860
        Push(c, c.eax);  // 0053E5A5 push eax
        W32(c.esp + 0x1B4u, 0x4Cu);  // 0053E5A6 mov dword ptr [esp+0x1B4], 0x4C
        CallAt(c, 0x0011B4B0, 0x0053E5B6);  // 0053E5B1 call 0x0011B4B0
        c.esi = c.esi | 0xFFFFFFFFu;  // 0053E5B6 or esi, 0xFFFFFFFF
        c.esp = c.esp + 0x8u;  // 0053E5B9 add esp, 0x08
        c.ecx = c.esp + 0xE0u;  // 0053E5BC lea ecx, [esp+0xE0]
        W32(c.esp + 0x1ACu, c.esi);  // 0053E5C3 mov [esp+0x1AC], esi
        CallAt(c, 0x0011D640, 0x0053E5CF);  // 0053E5CA call 0x0011D640
        Push(c, 0x4059999Au);  // 0053E5CF push 0x4059999A
        CallAt(c, 0x0011E4F0, 0x0053E5D9);  // 0053E5D4 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 0053E5D9 add esp, 0x04
        Push(c, 0x802F88u);  // 0053E5DC push 0x802F88
        c.ecx = c.esp + 0xECu;  // 0053E5E1 lea ecx, [esp+0xEC]
        CallAt(c, 0x0011EB50, 0x0053E5ED);  // 0053E5E8 call 0x0011EB50
        c.edx = R32(0x921E04u);  // 0053E5ED mov edx, [0x00921E04]
        c.ecx = c.esp + 0xE8u;  // 0053E5F3 lea ecx, [esp+0xE8]
        Push(c, c.ecx);  // 0053E5FA push ecx
        c.edx = c.edx + 0x860u;  // 0053E5FB add edx, 0x860
        Push(c, c.edx);  // 0053E601 push edx
        W32(c.esp + 0x1B4u, 0x4Du);  // 0053E602 mov dword ptr [esp+0x1B4], 0x4D
        CallAt(c, 0x0011B4B0, 0x0053E612);  // 0053E60D call 0x0011B4B0
        c.ecx = c.esp + 0xF0u;  // 0053E612 lea ecx, [esp+0xF0]
        goto loc_0053EBE2;  // 0053E619 jmp 0x0053EBE2
    }
    if (c.eax == 0x9u) {  // 0053E621 jnz 0x0053E66F
        c.ecx = R32(0x921E04u);  // 0053E623 mov ecx, [0x00921E04]
        W8(c.ecx + 0x954u, uint8_t((c.ebx & 0xFF)));  // 0053E629 mov byte ptr [ecx+0x954], bl
        Push(c, 0x802F6Cu);  // 0053E62F push 0x802F6C
        c.ecx = c.esp + 0xF4u;  // 0053E634 lea ecx, [esp+0xF4]
        CallAt(c, 0x0011EB50, 0x0053E640);  // 0053E63B call 0x0011EB50
        c.eax = R32(0x921E04u);  // 0053E640 mov eax, [0x00921E04]
        c.edx = c.esp + 0xF0u;  // 0053E645 lea edx, [esp+0xF0]
        Push(c, c.edx);  // 0053E64C push edx
        c.eax = c.eax + 0x860u;  // 0053E64D add eax, 0x860
        Push(c, c.eax);  // 0053E652 push eax
        W32(c.esp + 0x1B4u, 0x4Eu);  // 0053E653 mov dword ptr [esp+0x1B4], 0x4E
        CallAt(c, 0x0011B4B0, 0x0053E663);  // 0053E65E call 0x0011B4B0
        c.ecx = c.esp + 0xF8u;  // 0053E663 lea ecx, [esp+0xF8]
        goto loc_0053E9E9;  // 0053E66A jmp 0x0053E9E9
    }
    if (c.eax != 0xAu) goto loc_0053E7F8;  // 0053E672 jnz 0x0053E7F8
    c.edx = R32(0x921E04u);  // 0053E678 mov edx, [0x00921E04]
    Push(c, 0x802F50u);  // 0053E67E push 0x802F50
    c.ecx = c.esp + 0xFCu;  // 0053E683 lea ecx, [esp+0xFC]
    W8(c.edx + 0x954u, uint8_t((c.ebx & 0xFF)));  // 0053E68A mov byte ptr [edx+0x954], bl
    CallAt(c, 0x0011EB50, 0x0053E695);  // 0053E690 call 0x0011EB50
    c.ecx = R32(0x921E04u);  // 0053E695 mov ecx, [0x00921E04]
    c.eax = c.esp + 0xF8u;  // 0053E69B lea eax, [esp+0xF8]
    Push(c, c.eax);  // 0053E6A2 push eax
    c.ecx = c.ecx + 0x860u;  // 0053E6A3 add ecx, 0x860
    Push(c, c.ecx);  // 0053E6A9 push ecx
    W32(c.esp + 0x1B4u, 0x4Fu);  // 0053E6AA mov dword ptr [esp+0x1B4], 0x4F
    CallAt(c, 0x0011B4B0, 0x0053E6BA);  // 0053E6B5 call 0x0011B4B0
    c.esi = c.esi | 0xFFFFFFFFu;  // 0053E6BA or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 0053E6BD add esp, 0x08
    c.ecx = c.esp + 0xF8u;  // 0053E6C0 lea ecx, [esp+0xF8]
    W32(c.esp + 0x1ACu, c.esi);  // 0053E6C7 mov [esp+0x1AC], esi
    CallAt(c, 0x0011D640, 0x0053E6D3);  // 0053E6CE call 0x0011D640
    Push(c, 0x3F800000u);  // 0053E6D3 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0053E6DD);  // 0053E6D8 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0053E6DD add esp, 0x04
    Push(c, 0x802F34u);  // 0053E6E0 push 0x802F34
    c.ecx = c.esp + 0x104u;  // 0053E6E5 lea ecx, [esp+0x104]
    CallAt(c, 0x0011EB50, 0x0053E6F1);  // 0053E6EC call 0x0011EB50
    c.eax = R32(0x921E04u);  // 0053E6F1 mov eax, [0x00921E04]
    c.edx = c.esp + 0x100u;  // 0053E6F6 lea edx, [esp+0x100]
    Push(c, c.edx);  // 0053E6FD push edx
    c.eax = c.eax + 0x934u;  // 0053E6FE add eax, 0x934
    Push(c, c.eax);  // 0053E703 push eax
    W32(c.esp + 0x1B4u, 0x50u);  // 0053E704 mov dword ptr [esp+0x1B4], 0x50
    CallAt(c, 0x0011B4B0, 0x0053E714);  // 0053E70F call 0x0011B4B0
    c.esp = c.esp + 0x8u;  // 0053E714 add esp, 0x08
    c.ecx = c.esp + 0x100u;  // 0053E717 lea ecx, [esp+0x100]
    W32(c.esp + 0x1ACu, c.esi);  // 0053E71E mov [esp+0x1AC], esi
    CallAt(c, 0x0011D640, 0x0053E72A);  // 0053E725 call 0x0011D640
    Push(c, 0x3F800000u);  // 0053E72A push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0053E734);  // 0053E72F call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0053E734 add esp, 0x04
    Push(c, 0x802F18u);  // 0053E737 push 0x802F18
    c.ecx = c.esp + 0x10Cu;  // 0053E73C lea ecx, [esp+0x10C]
    CallAt(c, 0x0011EB50, 0x0053E748);  // 0053E743 call 0x0011EB50
    c.edx = R32(0x921E04u);  // 0053E748 mov edx, [0x00921E04]
    c.ecx = c.esp + 0x108u;  // 0053E74E lea ecx, [esp+0x108]
    Push(c, c.ecx);  // 0053E755 push ecx
    c.edx = c.edx + 0x860u;  // 0053E756 add edx, 0x860
    Push(c, c.edx);  // 0053E75C push edx
    W32(c.esp + 0x1B4u, 0x51u);  // 0053E75D mov dword ptr [esp+0x1B4], 0x51
    CallAt(c, 0x0011B4B0, 0x0053E76D);  // 0053E768 call 0x0011B4B0
    c.esp = c.esp + 0x8u;  // 0053E76D add esp, 0x08
    c.ecx = c.esp + 0x108u;  // 0053E770 lea ecx, [esp+0x108]
    W32(c.esp + 0x1ACu, c.esi);  // 0053E777 mov [esp+0x1AC], esi
    CallAt(c, 0x0011D640, 0x0053E783);  // 0053E77E call 0x0011D640
    Push(c, 0x3FC00000u);  // 0053E783 push 0x3FC00000
    CallAt(c, 0x0011E4F0, 0x0053E78D);  // 0053E788 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0053E78D add esp, 0x04
    Push(c, 0x802EFCu);  // 0053E790 push 0x802EFC
    c.ecx = c.esp + 0x114u;  // 0053E795 lea ecx, [esp+0x114]
    CallAt(c, 0x0011EB50, 0x0053E7A1);  // 0053E79C call 0x0011EB50
    c.ecx = R32(0x921E04u);  // 0053E7A1 mov ecx, [0x00921E04]
    c.eax = c.esp + 0x110u;  // 0053E7A7 lea eax, [esp+0x110]
    Push(c, c.eax);  // 0053E7AE push eax
    c.ecx = c.ecx + 0x934u;  // 0053E7AF add ecx, 0x934
    Push(c, c.ecx);  // 0053E7B5 push ecx
    W32(c.esp + 0x1B4u, 0x52u);  // 0053E7B6 mov dword ptr [esp+0x1B4], 0x52
    CallAt(c, 0x0011B4B0, 0x0053E7C6);  // 0053E7C1 call 0x0011B4B0
    c.ecx = c.esp + 0x118u;  // 0053E7C6 lea ecx, [esp+0x118]
loc_0053E7CD:
    W32(c.esp + 0x1B4u, c.esi);  // 0053E7CD mov [esp+0x1B4], esi
loc_0053E7D4:
    c.esp = c.esp + 0x8u;  // 0053E7D4 add esp, 0x08
    CallAt(c, 0x0011D640, 0x0053E7DC);  // 0053E7D7 call 0x0011D640
    Push(c, 0x40000000u);  // 0053E7DC push 0x40000000
loc_0053E7E1:
    CallAt(c, 0x0011E4F0, 0x0053E7E6);  // 0053E7E1 call 0x0011E4F0
    c.edx = R32(0x921E04u);  // 0053E7E6 mov edx, [0x00921E04]
    W8(c.edx + 0x954u, uint8_t(0x0u));  // 0053E7EC mov byte ptr [edx+0x954], 0x00
    goto loc_0053EC07;  // 0053E7F3 jmp 0x0053EC07
loc_0053E7F8:
    if (c.eax != 0x29Au) goto loc_0053EC0A;  // 0053E7FD jnz 0x0053EC0A
    c.eax = R32(0x921E04u);  // 0053E803 mov eax, [0x00921E04]
    Push(c, 0x802EE0u);  // 0053E808 push 0x802EE0
    c.ecx = c.esp + 0x11Cu;  // 0053E80D lea ecx, [esp+0x11C]
    W8(c.eax + 0x954u, uint8_t((c.ebx & 0xFF)));  // 0053E814 mov byte ptr [eax+0x954], bl
    CallAt(c, 0x0011EB50, 0x0053E81F);  // 0053E81A call 0x0011EB50
    c.ecx = c.esp + 0x118u;  // 0053E81F lea ecx, [esp+0x118]
    Push(c, c.ecx);  // 0053E826 push ecx
    c.ecx = R32(0x921E04u);  // 0053E827 mov ecx, [0x00921E04]
    Push(c, 0x0u);  // 0053E82D push 0x00
    c.ecx = c.ecx + 0x884u;  // 0053E82F add ecx, 0x884
    W32(c.esp + 0x1B4u, 0x53u);  // 0053E835 mov dword ptr [esp+0x1B4], 0x53
    CallAt(c, 0x0045CB70, 0x0053E845);  // 0053E840 call 0x0045CB70
    Push(c, c.eax);  // 0053E845 push eax
    CallAt(c, 0x0011B4B0, 0x0053E84B);  // 0053E846 call 0x0011B4B0
    c.esi = c.esi | 0xFFFFFFFFu;  // 0053E84B or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 0053E84E add esp, 0x08
    c.ecx = c.esp + 0x118u;  // 0053E851 lea ecx, [esp+0x118]
    W32(c.esp + 0x1ACu, c.esi);  // 0053E858 mov [esp+0x1AC], esi
    CallAt(c, 0x0011D640, 0x0053E864);  // 0053E85F call 0x0011D640
    Push(c, 0x3E99999Au);  // 0053E864 push 0x3E99999A
    CallAt(c, 0x0011E4F0, 0x0053E86E);  // 0053E869 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0053E86E add esp, 0x04
    Push(c, 0x802EC4u);  // 0053E871 push 0x802EC4
    c.ecx = c.esp + 0x124u;  // 0053E876 lea ecx, [esp+0x124]
    CallAt(c, 0x0011EB50, 0x0053E882);  // 0053E87D call 0x0011EB50
    c.ecx = R32(0x921E04u);  // 0053E882 mov ecx, [0x00921E04]
    c.edx = c.esp + 0x120u;  // 0053E888 lea edx, [esp+0x120]
    Push(c, c.edx);  // 0053E88F push edx
    Push(c, c.ebx);  // 0053E890 push ebx
    c.ecx = c.ecx + 0x884u;  // 0053E891 add ecx, 0x884
    W32(c.esp + 0x1B4u, 0x54u);  // 0053E897 mov dword ptr [esp+0x1B4], 0x54
    CallAt(c, 0x0045CB70, 0x0053E8A7);  // 0053E8A2 call 0x0045CB70
    Push(c, c.eax);  // 0053E8A7 push eax
    CallAt(c, 0x0011B4B0, 0x0053E8AD);  // 0053E8A8 call 0x0011B4B0
    c.esp = c.esp + 0x8u;  // 0053E8AD add esp, 0x08
    c.ecx = c.esp + 0x120u;  // 0053E8B0 lea ecx, [esp+0x120]
    W32(c.esp + 0x1ACu, c.esi);  // 0053E8B7 mov [esp+0x1AC], esi
    CallAt(c, 0x0011D640, 0x0053E8C3);  // 0053E8BE call 0x0011D640
    Push(c, 0x3F800000u);  // 0053E8C3 push 0x3F800000
    goto loc_0053EBF6;  // 0053E8C8 jmp 0x0053EBF6
loc_0053E8CD:
    c.eax = R32(c.esp + 0x1BCu);  // 0053E8CD mov eax, [esp+0x1BC]
    if (c.eax == 0) {  // 0053E8D6 jnz 0x0053E999
        c.ecx = R32(0x921E04u);  // 0053E8DC mov ecx, [0x00921E04]
        W8(c.ecx + 0x954u, uint8_t(0x1u));  // 0053E8E2 mov byte ptr [ecx+0x954], 0x01
        Push(c, 0x802EA8u);  // 0053E8E9 push 0x802EA8
        c.ecx = c.esp + 0x12Cu;  // 0053E8EE lea ecx, [esp+0x12C]
        CallAt(c, 0x0011EB50, 0x0053E8FA);  // 0053E8F5 call 0x0011EB50
        c.eax = R32(0x921E04u);  // 0053E8FA mov eax, [0x00921E04]
        c.edx = c.esp + 0x128u;  // 0053E8FF lea edx, [esp+0x128]
        Push(c, c.edx);  // 0053E906 push edx
        c.eax = c.eax + 0x860u;  // 0053E907 add eax, 0x860
        Push(c, c.eax);  // 0053E90C push eax
        W32(c.esp + 0x1B4u, 0x55u);  // 0053E90D mov dword ptr [esp+0x1B4], 0x55
        CallAt(c, 0x0011B4B0, 0x0053E91D);  // 0053E918 call 0x0011B4B0
        c.esi = c.esi | 0xFFFFFFFFu;  // 0053E91D or esi, 0xFFFFFFFF
        c.esp = c.esp + 0x8u;  // 0053E920 add esp, 0x08
        c.ecx = c.esp + 0x128u;  // 0053E923 lea ecx, [esp+0x128]
        W32(c.esp + 0x1ACu, c.esi);  // 0053E92A mov [esp+0x1AC], esi
        CallAt(c, 0x0011D640, 0x0053E936);  // 0053E931 call 0x0011D640
        Push(c, 0x40A00000u);  // 0053E936 push 0x40A00000
        CallAt(c, 0x0011E4F0, 0x0053E940);  // 0053E93B call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 0053E940 add esp, 0x04
        Push(c, 0x802E8Cu);  // 0053E943 push 0x802E8C
        c.ecx = c.esp + 0x134u;  // 0053E948 lea ecx, [esp+0x134]
        CallAt(c, 0x0011EB50, 0x0053E954);  // 0053E94F call 0x0011EB50
        c.edx = R32(0x921E04u);  // 0053E954 mov edx, [0x00921E04]
        c.ecx = c.esp + 0x130u;  // 0053E95A lea ecx, [esp+0x130]
        Push(c, c.ecx);  // 0053E961 push ecx
        c.edx = c.edx + 0x934u;  // 0053E962 add edx, 0x934
        Push(c, c.edx);  // 0053E968 push edx
        W32(c.esp + 0x1B4u, 0x56u);  // 0053E969 mov dword ptr [esp+0x1B4], 0x56
        CallAt(c, 0x0011B4B0, 0x0053E979);  // 0053E974 call 0x0011B4B0
        c.esp = c.esp + 0x8u;  // 0053E979 add esp, 0x08
        c.ecx = c.esp + 0x130u;  // 0053E97C lea ecx, [esp+0x130]
        W32(c.esp + 0x1ACu, c.esi);  // 0053E983 mov [esp+0x1AC], esi
        CallAt(c, 0x0011D640, 0x0053E98F);  // 0053E98A call 0x0011D640
        Push(c, 0x3FC00000u);  // 0053E98F push 0x3FC00000
        goto loc_0053EBF6;  // 0053E994 jmp 0x0053EBF6
    }
    c.ebx = 0x1u;  // 0053E999 mov ebx, 0x01
    if (c.eax != c.ebx) goto loc_0053EA18;  // 0053E9A0 jnz 0x0053EA18
    c.ecx = R32(0x921E04u);  // 0053E9A2 mov ecx, [0x00921E04]
    W8(c.ecx + 0x954u, uint8_t((c.ebx & 0xFF)));  // 0053E9A8 mov byte ptr [ecx+0x954], bl
    Push(c, 0x802E70u);  // 0053E9AE push 0x802E70
    c.ecx = c.esp + 0x13Cu;  // 0053E9B3 lea ecx, [esp+0x13C]
    CallAt(c, 0x0011EB50, 0x0053E9BF);  // 0053E9BA call 0x0011EB50
    c.eax = R32(0x921E04u);  // 0053E9BF mov eax, [0x00921E04]
    c.edx = c.esp + 0x138u;  // 0053E9C4 lea edx, [esp+0x138]
    Push(c, c.edx);  // 0053E9CB push edx
    c.eax = c.eax + 0x934u;  // 0053E9CC add eax, 0x934
    Push(c, c.eax);  // 0053E9D1 push eax
    W32(c.esp + 0x1B4u, 0x57u);  // 0053E9D2 mov dword ptr [esp+0x1B4], 0x57
    CallAt(c, 0x0011B4B0, 0x0053E9E2);  // 0053E9DD call 0x0011B4B0
    c.ecx = c.esp + 0x140u;  // 0053E9E2 lea ecx, [esp+0x140]
loc_0053E9E9:
    W32(c.esp + 0x1B4u, 0xFFFFFFFFu);  // 0053E9E9 mov dword ptr [esp+0x1B4], 0xFFFFFFFF
loc_0053E9F4:
    c.esp = c.esp + 0x8u;  // 0053E9F4 add esp, 0x08
    CallAt(c, 0x0011D640, 0x0053E9FC);  // 0053E9F7 call 0x0011D640
    Push(c, 0x40000000u);  // 0053E9FC push 0x40000000
loc_0053EA01:
    CallAt(c, 0x0011E4F0, 0x0053EA06);  // 0053EA01 call 0x0011E4F0
    c.ecx = R32(0x921E04u);  // 0053EA06 mov ecx, [0x00921E04]
    W8(c.ecx + 0x954u, uint8_t(0x0u));  // 0053EA0C mov byte ptr [ecx+0x954], 0x00
    goto loc_0053EC07;  // 0053EA13 jmp 0x0053EC07
loc_0053EA18:
    if (c.eax == 0x2u) {  // 0053EA1B jnz 0x0053EB36
        c.edx = R32(0x921E04u);  // 0053EA21 mov edx, [0x00921E04]
        Push(c, 0x802E5Cu);  // 0053EA27 push 0x802E5C
        c.ecx = c.esp + 0x144u;  // 0053EA2C lea ecx, [esp+0x144]
        W8(c.edx + 0x954u, uint8_t((c.ebx & 0xFF)));  // 0053EA33 mov byte ptr [edx+0x954], bl
        CallAt(c, 0x0011EB50, 0x0053EA3E);  // 0053EA39 call 0x0011EB50
        c.ecx = R32(0x921E04u);  // 0053EA3E mov ecx, [0x00921E04]
        c.eax = c.esp + 0x140u;  // 0053EA44 lea eax, [esp+0x140]
        Push(c, c.eax);  // 0053EA4B push eax
        c.ecx = c.ecx + 0x934u;  // 0053EA4C add ecx, 0x934
        Push(c, c.ecx);  // 0053EA52 push ecx
        W32(c.esp + 0x1B4u, 0x58u);  // 0053EA53 mov dword ptr [esp+0x1B4], 0x58
        CallAt(c, 0x0011B4B0, 0x0053EA63);  // 0053EA5E call 0x0011B4B0
        c.esi = c.esi | 0xFFFFFFFFu;  // 0053EA63 or esi, 0xFFFFFFFF
        c.esp = c.esp + 0x8u;  // 0053EA66 add esp, 0x08
        c.ecx = c.esp + 0x140u;  // 0053EA69 lea ecx, [esp+0x140]
        W32(c.esp + 0x1ACu, c.esi);  // 0053EA70 mov [esp+0x1AC], esi
        CallAt(c, 0x0011D640, 0x0053EA7C);  // 0053EA77 call 0x0011D640
        Push(c, 0x3F800000u);  // 0053EA7C push 0x3F800000
        CallAt(c, 0x0011E4F0, 0x0053EA86);  // 0053EA81 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 0053EA86 add esp, 0x04
        Push(c, 0x802E40u);  // 0053EA89 push 0x802E40
        c.ecx = c.esp + 0x14Cu;  // 0053EA8E lea ecx, [esp+0x14C]
        CallAt(c, 0x0011EB50, 0x0053EA9A);  // 0053EA95 call 0x0011EB50
        c.eax = R32(0x921E04u);  // 0053EA9A mov eax, [0x00921E04]
        c.edx = c.esp + 0x148u;  // 0053EA9F lea edx, [esp+0x148]
        Push(c, c.edx);  // 0053EAA6 push edx
        c.eax = c.eax + 0x848u;  // 0053EAA7 add eax, 0x848
        Push(c, c.eax);  // 0053EAAC push eax
        W32(c.esp + 0x1B4u, 0x59u);  // 0053EAAD mov dword ptr [esp+0x1B4], 0x59
        CallAt(c, 0x0011B4B0, 0x0053EABD);  // 0053EAB8 call 0x0011B4B0
        c.esp = c.esp + 0x8u;  // 0053EABD add esp, 0x08
        c.ecx = c.esp + 0x148u;  // 0053EAC0 lea ecx, [esp+0x148]
        W32(c.esp + 0x1ACu, c.esi);  // 0053EAC7 mov [esp+0x1AC], esi
        CallAt(c, 0x0011D640, 0x0053EAD3);  // 0053EACE call 0x0011D640
        Push(c, 0x3F800000u);  // 0053EAD3 push 0x3F800000
        CallAt(c, 0x0011E4F0, 0x0053EADD);  // 0053EAD8 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 0053EADD add esp, 0x04
        Push(c, 0x802E24u);  // 0053EAE0 push 0x802E24
        c.ecx = c.esp + 0x154u;  // 0053EAE5 lea ecx, [esp+0x154]
        CallAt(c, 0x0011EB50, 0x0053EAF1);  // 0053EAEC call 0x0011EB50
        c.edx = R32(0x921E04u);  // 0053EAF1 mov edx, [0x00921E04]
        c.ecx = c.esp + 0x150u;  // 0053EAF7 lea ecx, [esp+0x150]
        Push(c, c.ecx);  // 0053EAFE push ecx
        c.edx = c.edx + 0x860u;  // 0053EAFF add edx, 0x860
        Push(c, c.edx);  // 0053EB05 push edx
        W32(c.esp + 0x1B4u, 0x5Au);  // 0053EB06 mov dword ptr [esp+0x1B4], 0x5A
        CallAt(c, 0x0011B4B0, 0x0053EB16);  // 0053EB11 call 0x0011B4B0
        c.esp = c.esp + 0x8u;  // 0053EB16 add esp, 0x08
        c.ecx = c.esp + 0x150u;  // 0053EB19 lea ecx, [esp+0x150]
        W32(c.esp + 0x1ACu, c.esi);  // 0053EB20 mov [esp+0x1AC], esi
        CallAt(c, 0x0011D640, 0x0053EB2C);  // 0053EB27 call 0x0011D640
        Push(c, 0x3FC00000u);  // 0053EB2C push 0x3FC00000
        goto loc_0053EBF6;  // 0053EB31 jmp 0x0053EBF6
    }
    if (c.eax != 0x3u) goto loc_0053EC0A;  // 0053EB39 jnz 0x0053EC0A
    c.ecx = R32(0x921E04u);  // 0053EB3F mov ecx, [0x00921E04]
    W8(c.ecx + 0x954u, uint8_t((c.ebx & 0xFF)));  // 0053EB45 mov byte ptr [ecx+0x954], bl
    Push(c, 0x802E08u);  // 0053EB4B push 0x802E08
    c.ecx = c.esp + 0x15Cu;  // 0053EB50 lea ecx, [esp+0x15C]
    CallAt(c, 0x0011EB50, 0x0053EB5C);  // 0053EB57 call 0x0011EB50
    c.eax = R32(0x921E04u);  // 0053EB5C mov eax, [0x00921E04]
    c.edx = c.esp + 0x158u;  // 0053EB61 lea edx, [esp+0x158]
    Push(c, c.edx);  // 0053EB68 push edx
    c.eax = c.eax + 0x890u;  // 0053EB69 add eax, 0x890
    Push(c, c.eax);  // 0053EB6E push eax
    W32(c.esp + 0x1B4u, 0x5Bu);  // 0053EB6F mov dword ptr [esp+0x1B4], 0x5B
    CallAt(c, 0x0011B4B0, 0x0053EB7F);  // 0053EB7A call 0x0011B4B0
    c.esi = c.esi | 0xFFFFFFFFu;  // 0053EB7F or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 0053EB82 add esp, 0x08
    c.ecx = c.esp + 0x158u;  // 0053EB85 lea ecx, [esp+0x158]
    W32(c.esp + 0x1ACu, c.esi);  // 0053EB8C mov [esp+0x1AC], esi
    CallAt(c, 0x0011D640, 0x0053EB98);  // 0053EB93 call 0x0011D640
    Push(c, 0x40A00000u);  // 0053EB98 push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x0053EBA2);  // 0053EB9D call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0053EBA2 add esp, 0x04
    Push(c, 0x802DECu);  // 0053EBA5 push 0x802DEC
    c.ecx = c.esp + 0x164u;  // 0053EBAA lea ecx, [esp+0x164]
    CallAt(c, 0x0011EB50, 0x0053EBB6);  // 0053EBB1 call 0x0011EB50
    c.edx = R32(0x921E04u);  // 0053EBB6 mov edx, [0x00921E04]
    c.ecx = c.esp + 0x160u;  // 0053EBBC lea ecx, [esp+0x160]
    Push(c, c.ecx);  // 0053EBC3 push ecx
    c.edx = c.edx + 0x890u;  // 0053EBC4 add edx, 0x890
    Push(c, c.edx);  // 0053EBCA push edx
    W32(c.esp + 0x1B4u, 0x5Cu);  // 0053EBCB mov dword ptr [esp+0x1B4], 0x5C
    CallAt(c, 0x0011B4B0, 0x0053EBDB);  // 0053EBD6 call 0x0011B4B0
    c.ecx = c.esp + 0x168u;  // 0053EBDB lea ecx, [esp+0x168]
loc_0053EBE2:
    W32(c.esp + 0x1B4u, c.esi);  // 0053EBE2 mov [esp+0x1B4], esi
loc_0053EBE9:
    c.esp = c.esp + 0x8u;  // 0053EBE9 add esp, 0x08
    CallAt(c, 0x0011D640, 0x0053EBF1);  // 0053EBEC call 0x0011D640
    Push(c, 0x40000000u);  // 0053EBF1 push 0x40000000
loc_0053EBF6:
    CallAt(c, 0x0011E4F0, 0x0053EBFB);  // 0053EBF6 call 0x0011E4F0
    c.eax = R32(0x921E04u);  // 0053EBFB mov eax, [0x00921E04]
    W8(c.eax + 0x954u, uint8_t(0x0u));  // 0053EC00 mov byte ptr [eax+0x954], 0x00
loc_0053EC07:
    c.esp = c.esp + 0x4u;  // 0053EC07 add esp, 0x04
loc_0053EC0A:
    c.ecx = R32(c.esp + 0x1A4u);  // 0053EC0A mov ecx, [esp+0x1A4]
    c.edi = Pop(c);  // 0053EC11 pop edi
    c.esi = Pop(c);  // 0053EC12 pop esi
    W32(c.fs_base, c.ecx);  // 0053EC13 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0053EC1A pop ebx
    c.esp = c.esp + 0x1A4u;  // 0053EC1B add esp, 0x1A4
    return Ret(c);  // 0053EC21 ret
}

// BroLvl_kasserine_Ev06LastRun_WaitTillLoop_5546A0 (005546A0): the texts 4450, 4400, ev06_tank_trigger03, ev06_last_run_baddie_trigger00, Bloomfield, Denley, Hawkins, Kelly, friendly_chain_4500, 4500, ev06_last_run_baddie_trigger01, friendly_chain_4550, 4550, ev07_destroy_bridge_target, ev07_past_bridge_trigger, ev07_cowardice_warning_trigger, ev04_cowardice_fail_trigger00, kasserine::curiosity_killed_the_cat_mother_huffer, kasserine::curiosity_killed_the_cat_and_now_you_too_oh_damn, climb_into_m3a1_trigger, hawkins, kelly, denley, bloomfield, tag_passenger4, tag_passenger5, tag_passenger3, tag_passenger1, targetname, pre_climbin_node_kelly, pre_climbin_node_hawkins, pre_climbin_node_denley, pre_climbin_node_bloomfield, script_origin, event8, KAS_E08_L, KAS_E08_R; calls ScriptString_FromText, BroScr_GetFriendlyChainNode, ScriptString_Release, Scr_WaitTill, Scr_StartThread_ent_str_f_PROLOGUE, BroLvl_kassrine_TriggerOn_WaitTill, BroScr_TriggerOn, Scr_WaitFrames, Scr_HashName, BroScr_TriggerOff, ScrObj_SetString_C44, BroLvl_kassrine_GetEntKey31A2EBC9, ScriptString_SetText, ScrIface_Call1CC, BroLvl_kasserine_ClimbIntoHalftrack, Scr_StartThread_ent_ent_f_f_KASSRINE, BroLvl_kasserine_Event6SquadPassengers, Scr_Wait, BroLvl_kasserine_Ev07PlayerClimbIntoHalftrack, BroLvl_kasserine_KeyStringCall9224F4; the script interface's 0x922618, 0x922928, 0x92216C, 0x9221C4, 0x9221A4, 0x9221BC, 0x922B94, 0x922214, 0x9223A0, 0x9225C0, 0x922540, 0x9221C0, 0x922B20, 0x9222F0, 0x9224FC, 0x922A30, 0x9221E8, 0x922A34, 0x9221EC, 0x922890; a loop; an SEH frame
void BroLvl_kasserine_Ev06LastRun_WaitTillLoop_5546A0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005546A0 push 0xFFFFFFFF
    Push(c, 0x34B3DDu);  // 005546A2 push 0x34B3DD
    c.eax = R32(c.fs_base);  // 005546A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005546AD push eax
    W32(c.fs_base, c.esp);  // 005546AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x3Cu;  // 005546B5 sub esp, 0x3C
    c.eax = R32(0x921E04u);  // 005546B8 mov eax, [0x00921E04]
    Push(c, c.ebx);  // 005546BD push ebx
    Push(c, c.ebp);  // 005546BE push ebp
    Push(c, c.esi);  // 005546BF push esi
    c.ebp = 0u;  // 005546C0 xor ebp, ebp
    c.ecx = 0x1162u;  // 005546C2 mov ecx, 0x1162
    Push(c, c.edi);  // 005546C7 push edi
    W32(c.esp + 0x10u, c.ebp);  // 005546C8 mov [esp+0x10], ebp
    c.edx = R32(c.eax + 0x998u);  // 005546CC mov edx, [eax+0x998]
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 005546D2 or ebx, 0xFFFFFFFF
    ua = c.edx; ub = c.ecx;
    Push(c, c.ecx);  // 005546D7 push ecx
    W32(c.esp + 0x20u, c.esp);  // 005546D8 mov [esp+0x20], esp
    if (ua == ub) {  // 005546DC jnz 0x00554720
        W32(c.eax + 0x998u, c.ecx);  // 005546DE mov [eax+0x998], ecx
        c.ecx = c.esp;  // 005546E4 mov ecx, esp
        Push(c, 0x802A64u);  // 005546E6 push 0x802A64
        CallAt(c, 0x0011EB50, 0x005546F0);  // 005546EB call 0x0011EB50
        c.eax = c.esp + 0x20u;  // 005546F0 lea eax, [esp+0x20]
        Push(c, c.eax);  // 005546F4 push eax
        CallAt(c, 0x001AA3B0, 0x005546FA);  // 005546F5 call 0x001AA3B0
        c.ecx = R32(c.eax);  // 005546FA mov ecx, [eax]
        c.edx = R32(0x921E04u);  // 005546FC mov edx, [0x00921E04]
        W32(c.esp + 0x18u, c.ecx);  // 00554702 mov [esp+0x18], ecx
        c.eax = R32(c.edx + 0x7F8u);  // 00554706 mov eax, [edx+0x7F8]
        c.ecx = c.esp + 0x18u;  // 0055470C lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 00554710 push ecx
        Push(c, c.eax);  // 00554711 push eax
        CallAt(c, R32(0x922618u), 0x00554718);  // 00554712 call [0x00922618]
        c.esp = c.esp + 0x10u;  // 00554718 add esp, 0x10
        goto loc_0055480E;  // 0055471B jmp 0x0055480E
    }
    c.ecx = c.esp;  // 00554720 mov ecx, esp
    Push(c, 0x803E64u);  // 00554722 push 0x803E64
    W32(c.eax + 0x998u, 0x1130u);  // 00554727 mov dword ptr [eax+0x998], 0x1130
    CallAt(c, 0x0011EB50, 0x00554736);  // 00554731 call 0x0011EB50
    c.edx = c.esp + 0x20u;  // 00554736 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0055473A push edx
    CallAt(c, 0x001AA3B0, 0x00554740);  // 0055473B call 0x001AA3B0
    c.eax = R32(c.eax);  // 00554740 mov eax, [eax]
    c.ecx = R32(0x921E04u);  // 00554742 mov ecx, [0x00921E04]
    c.edx = c.esp + 0x18u;  // 00554748 lea edx, [esp+0x18]
    W32(c.esp + 0x18u, c.eax);  // 0055474C mov [esp+0x18], eax
    c.eax = R32(c.ecx + 0x7F8u);  // 00554750 mov eax, [ecx+0x7F8]
    Push(c, c.edx);  // 00554756 push edx
    Push(c, c.eax);  // 00554757 push eax
    CallAt(c, R32(0x922618u), 0x0055475E);  // 00554758 call [0x00922618]
    c.eax = R32(0x921E04u);  // 0055475E mov eax, [0x00921E04]
    c.esp = c.esp + 0x10u;  // 00554763 add esp, 0x10
    if (c.eax != c.ebp) {  // 00554768 jz 0x0055476F
        c.eax = c.eax + 0x4u;  // 0055476A add eax, 0x04
        goto loc_00554771;  // 0055476D jmp 0x00554771
    }
    c.eax = 0u;  // 0055476F xor eax, eax
loc_00554771:
    c.esi = R32(c.eax);  // 00554771 mov esi, [eax]
    Push(c, 0xCu);  // 00554773 push 0x0C
    CallAt(c, R32(0x922928u), 0x0055477B);  // 00554775 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0055477B add esp, 0x04
    if (c.eax != c.ebp) {  // 00554780 jz 0x00554794
        W32(c.eax, 0x7F5BA0u);  // 00554782 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x536B80u);  // 00554788 mov dword ptr [eax+0x04], 0x536B80
        W32(c.eax + 0x8u, c.esi);  // 0055478F mov [eax+0x08], esi
        goto loc_00554796;  // 00554792 jmp 0x00554796
    }
    c.eax = 0u;  // 00554794 xor eax, eax
loc_00554796:
    Push(c, c.ebp);  // 00554796 push ebp
    Push(c, c.eax);  // 00554797 push eax
    Push(c, c.esi);  // 00554798 push esi
    Push(c, c.ebp);  // 00554799 push ebp
    Push(c, c.ebp);  // 0055479A push ebp
    Push(c, c.ebp);  // 0055479B push ebp
    CallAt(c, R32(0x92216Cu), 0x005547A2);  // 0055479C call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005547A2 add esp, 0x18
    Push(c, 0x803F08u);  // 005547A5 push 0x803F08
    c.ecx = c.esp + 0x18u;  // 005547AA lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005547B3);  // 005547AE call 0x0011EB50
    Push(c, c.ebp);  // 005547B3 push ebp
    Push(c, c.ebp);  // 005547B4 push ebp
    Push(c, c.ebp);  // 005547B5 push ebp
    c.eax = c.esp + 0x20u;  // 005547B6 lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 005547BA push 0xD786B4C
    Push(c, c.eax);  // 005547BF push eax
    W32(c.esp + 0x68u, c.ebp);  // 005547C0 mov [esp+0x68], ebp
    CallAt(c, R32(0x9221C4u), 0x005547CA);  // 005547C4 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005547CA add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 005547CD lea ecx, [esp+0x14]
    c.esi = c.eax;  // 005547D1 mov esi, eax
    W32(c.esp + 0x54u, c.ebx);  // 005547D3 mov [esp+0x54], ebx
    CallAt(c, 0x0011D640, 0x005547DC);  // 005547D7 call 0x0011D640
    Push(c, 0xCu);  // 005547DC push 0x0C
    CallAt(c, R32(0x922928u), 0x005547E4);  // 005547DE call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005547E4 add esp, 0x04
    if (c.eax != c.ebp) {  // 005547E9 jz 0x005547FD
        W32(c.eax, 0x7F5BA0u);  // 005547EB mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x536B20u);  // 005547F1 mov dword ptr [eax+0x04], 0x536B20
        W32(c.eax + 0x8u, c.esi);  // 005547F8 mov [eax+0x08], esi
        goto loc_005547FF;  // 005547FB jmp 0x005547FF
    }
    c.eax = 0u;  // 005547FD xor eax, eax
loc_005547FF:
    Push(c, c.ebp);  // 005547FF push ebp
    Push(c, c.eax);  // 00554800 push eax
    Push(c, c.esi);  // 00554801 push esi
    Push(c, c.ebp);  // 00554802 push ebp
    Push(c, c.ebp);  // 00554803 push ebp
    Push(c, c.ebp);  // 00554804 push ebp
    CallAt(c, R32(0x92216Cu), 0x0055480B);  // 00554805 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0055480B add esp, 0x18
loc_0055480E:
    c.eax = R32(0x921E04u);  // 0055480E mov eax, [0x00921E04]
    if (c.eax != c.ebp) {  // 00554815 jz 0x0055481C
        c.eax = c.eax + 0x4u;  // 00554817 add eax, 0x04
        goto loc_0055481E;  // 0055481A jmp 0x0055481E
    }
    c.eax = 0u;  // 0055481C xor eax, eax
loc_0055481E:
    c.esi = R32(c.eax);  // 0055481E mov esi, [eax]
    Push(c, 0xCu);  // 00554820 push 0x0C
    CallAt(c, R32(0x922928u), 0x00554828);  // 00554822 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00554828 add esp, 0x04
    if (c.eax != c.ebp) {  // 0055482D jz 0x00554841
        W32(c.eax, 0x7F5BA0u);  // 0055482F mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5365D0u);  // 00554835 mov dword ptr [eax+0x04], 0x5365D0
        W32(c.eax + 0x8u, c.esi);  // 0055483C mov [eax+0x08], esi
        goto loc_00554843;  // 0055483F jmp 0x00554843
    }
    c.eax = 0u;  // 00554841 xor eax, eax
loc_00554843:
    Push(c, c.ebp);  // 00554843 push ebp
    Push(c, c.eax);  // 00554844 push eax
    Push(c, c.esi);  // 00554845 push esi
    Push(c, c.ebp);  // 00554846 push ebp
    Push(c, c.ebp);  // 00554847 push ebp
    Push(c, c.ebp);  // 00554848 push ebp
    CallAt(c, R32(0x92216Cu), 0x0055484F);  // 00554849 call [0x0092216C]
    c.eax = R32(0x921E04u);  // 0055484F mov eax, [0x00921E04]
    c.esp = c.esp + 0x18u;  // 00554854 add esp, 0x18
    if (c.eax != c.ebp) {  // 00554859 jz 0x00554860
        c.eax = c.eax + 0x4u;  // 0055485B add eax, 0x04
        goto loc_00554862;  // 0055485E jmp 0x00554862
    }
    c.eax = 0u;  // 00554860 xor eax, eax
loc_00554862:
    c.esi = R32(c.eax);  // 00554862 mov esi, [eax]
    Push(c, 0xCu);  // 00554864 push 0x0C
    CallAt(c, R32(0x922928u), 0x0055486C);  // 00554866 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0055486C add esp, 0x04
    if (c.eax != c.ebp) {  // 00554871 jz 0x00554885
        W32(c.eax, 0x7F5BA0u);  // 00554873 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x54B660u);  // 00554879 mov dword ptr [eax+0x04], 0x54B660
        W32(c.eax + 0x8u, c.esi);  // 00554880 mov [eax+0x08], esi
        goto loc_00554887;  // 00554883 jmp 0x00554887
    }
    c.eax = 0u;  // 00554885 xor eax, eax
loc_00554887:
    Push(c, c.ebp);  // 00554887 push ebp
    Push(c, c.eax);  // 00554888 push eax
    Push(c, c.esi);  // 00554889 push esi
    Push(c, c.ebp);  // 0055488A push ebp
    Push(c, c.ebp);  // 0055488B push ebp
    Push(c, c.ebp);  // 0055488C push ebp
    CallAt(c, R32(0x92216Cu), 0x00554893);  // 0055488D call [0x0092216C]
    c.ecx = R32(0x921E04u);  // 00554893 mov ecx, [0x00921E04]
    c.eax = R32(c.ecx + 0x89Cu);  // 00554899 mov eax, [ecx+0x89C]
    c.esp = c.esp + 0x18u;  // 0055489F add esp, 0x18
    if (c.eax != 0x7u) goto loc_00554B92;  // 005548A5 jnz 0x00554B92
    Push(c, 0x8045E0u);  // 005548AB push 0x8045E0
    c.ecx = c.esp + 0x18u;  // 005548B0 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005548B9);  // 005548B4 call 0x0011EB50
    Push(c, c.ebp);  // 005548B9 push ebp
    Push(c, c.ebp);  // 005548BA push ebp
    Push(c, c.ebp);  // 005548BB push ebp
    c.edx = c.esp + 0x20u;  // 005548BC lea edx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 005548C0 push 0xD786B4C
    Push(c, c.edx);  // 005548C5 push edx
    W32(c.esp + 0x68u, 0x1u);  // 005548C6 mov dword ptr [esp+0x68], 0x01
    CallAt(c, R32(0x9221C4u), 0x005548D4);  // 005548CE call [0x009221C4]
    Push(c, 0xCu);  // 005548D4 push 0x0C
    c.esi = c.eax;  // 005548D6 mov esi, eax
    CallAt(c, R32(0x922928u), 0x005548DE);  // 005548D8 call [0x00922928]
    c.esp = c.esp + 0x18u;  // 005548DE add esp, 0x18
    if (c.eax != c.ebp) {  // 005548E3 jz 0x005548F7
        W32(c.eax, 0x7F5BA0u);  // 005548E5 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x545550u);  // 005548EB mov dword ptr [eax+0x04], 0x545550
        W32(c.eax + 0x8u, c.esi);  // 005548F2 mov [eax+0x08], esi
        goto loc_005548F9;  // 005548F5 jmp 0x005548F9
    }
    c.eax = 0u;  // 005548F7 xor eax, eax
loc_005548F9:
    Push(c, c.ebp);  // 005548F9 push ebp
    Push(c, c.eax);  // 005548FA push eax
    Push(c, c.esi);  // 005548FB push esi
    Push(c, c.ebp);  // 005548FC push ebp
    Push(c, c.ebp);  // 005548FD push ebp
    Push(c, c.ebp);  // 005548FE push ebp
    CallAt(c, R32(0x92216Cu), 0x00554905);  // 005548FF call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00554905 add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 00554908 lea ecx, [esp+0x14]
    W32(c.esp + 0x54u, c.ebx);  // 0055490C mov [esp+0x54], ebx
    CallAt(c, 0x0011D640, 0x00554915);  // 00554910 call 0x0011D640
    c.eax = R32(0x921E04u);  // 00554915 mov eax, [0x00921E04]
    if (c.eax != c.ebp) {  // 0055491C jz 0x00554923
        c.ecx = c.eax + 0x4u;  // 0055491E lea ecx, [eax+0x04]
        goto loc_00554925;  // 00554921 jmp 0x00554925
    }
    c.ecx = 0u;  // 00554923 xor ecx, ecx
loc_00554925:
    c.eax = 0x5BD86D7Cu;  // 00554925 mov eax, 0x5BD86D7C
    Push(c, c.eax);  // 0055492A push eax
    Push(c, c.ecx);  // 0055492B push ecx
    c.ecx = R32(c.ecx);  // 0055492C mov ecx, [ecx]
    c.eax = c.esp;  // 0055492E mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00554930 mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 00554934 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0055493B);  // 00554936 call 0x0011E570
    c.edx = R32(0x921E04u);  // 0055493B mov edx, [0x00921E04]
    c.esi = R32(c.edx + 0x860u);  // 00554941 mov esi, [edx+0x860]
    Push(c, 0xCu);  // 00554947 push 0x0C
    CallAt(c, R32(0x922928u), 0x0055494F);  // 00554949 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 0055494F add esp, 0x0C
    ua = c.eax; ub = c.ebp;
    c.edi = 0x539AA0u;  // 00554954 mov edi, 0x539AA0
    if (ua != ub) {  // 00554959 jz 0x00554969
        W32(c.eax, 0x7F5BA0u);  // 0055495B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.edi);  // 00554961 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 00554964 mov [eax+0x08], esi
        goto loc_0055496B;  // 00554967 jmp 0x0055496B
    }
    c.eax = 0u;  // 00554969 xor eax, eax
loc_0055496B:
    Push(c, c.ebp);  // 0055496B push ebp
    Push(c, c.eax);  // 0055496C push eax
    Push(c, c.esi);  // 0055496D push esi
    Push(c, c.ebp);  // 0055496E push ebp
    Push(c, c.ebp);  // 0055496F push ebp
    Push(c, c.ebp);  // 00554970 push ebp
    CallAt(c, R32(0x92216Cu), 0x00554977);  // 00554971 call [0x0092216C]
    c.eax = R32(0x921E04u);  // 00554977 mov eax, [0x00921E04]
    c.esi = R32(c.eax + 0x934u);  // 0055497C mov esi, [eax+0x934]
    Push(c, 0xCu);  // 00554982 push 0x0C
    CallAt(c, R32(0x922928u), 0x0055498A);  // 00554984 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 0055498A add esp, 0x1C
    if (c.eax != c.ebp) {  // 0055498F jz 0x0055499F
        W32(c.eax, 0x7F5BA0u);  // 00554991 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.edi);  // 00554997 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 0055499A mov [eax+0x08], esi
        goto loc_005549A1;  // 0055499D jmp 0x005549A1
    }
    c.eax = 0u;  // 0055499F xor eax, eax
loc_005549A1:
    Push(c, c.ebp);  // 005549A1 push ebp
    Push(c, c.eax);  // 005549A2 push eax
    Push(c, c.esi);  // 005549A3 push esi
    Push(c, c.ebp);  // 005549A4 push ebp
    Push(c, c.ebp);  // 005549A5 push ebp
    Push(c, c.ebp);  // 005549A6 push ebp
    CallAt(c, R32(0x92216Cu), 0x005549AD);  // 005549A7 call [0x0092216C]
    c.ecx = R32(0x921E04u);  // 005549AD mov ecx, [0x00921E04]
    c.esi = R32(c.ecx + 0x890u);  // 005549B3 mov esi, [ecx+0x890]
    Push(c, 0xCu);  // 005549B9 push 0x0C
    CallAt(c, R32(0x922928u), 0x005549C1);  // 005549BB call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 005549C1 add esp, 0x1C
    if (c.eax != c.ebp) {  // 005549C6 jz 0x005549D6
        W32(c.eax, 0x7F5BA0u);  // 005549C8 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.edi);  // 005549CE mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 005549D1 mov [eax+0x08], esi
        goto loc_005549D8;  // 005549D4 jmp 0x005549D8
    }
    c.eax = 0u;  // 005549D6 xor eax, eax
loc_005549D8:
    Push(c, c.ebp);  // 005549D8 push ebp
    Push(c, c.eax);  // 005549D9 push eax
    Push(c, c.esi);  // 005549DA push esi
    Push(c, c.ebp);  // 005549DB push ebp
    Push(c, c.ebp);  // 005549DC push ebp
    Push(c, c.ebp);  // 005549DD push ebp
    CallAt(c, R32(0x92216Cu), 0x005549E4);  // 005549DE call [0x0092216C]
    c.edx = R32(0x921E04u);  // 005549E4 mov edx, [0x00921E04]
    c.esi = R32(c.edx + 0x848u);  // 005549EA mov esi, [edx+0x848]
    Push(c, 0xCu);  // 005549F0 push 0x0C
    CallAt(c, R32(0x922928u), 0x005549F8);  // 005549F2 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 005549F8 add esp, 0x1C
    if (c.eax != c.ebp) {  // 005549FD jz 0x00554A0D
        W32(c.eax, 0x7F5BA0u);  // 005549FF mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.edi);  // 00554A05 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 00554A08 mov [eax+0x08], esi
        goto loc_00554A0F;  // 00554A0B jmp 0x00554A0F
    }
    c.eax = 0u;  // 00554A0D xor eax, eax
loc_00554A0F:
    Push(c, c.ebp);  // 00554A0F push ebp
    Push(c, c.eax);  // 00554A10 push eax
    Push(c, c.esi);  // 00554A11 push esi
    Push(c, c.ebp);  // 00554A12 push ebp
    Push(c, c.ebp);  // 00554A13 push ebp
    Push(c, c.ebp);  // 00554A14 push ebp
    CallAt(c, R32(0x92216Cu), 0x00554A1B);  // 00554A15 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00554A1B add esp, 0x18
    Push(c, 0x83D3ACu);  // 00554A1E push 0x83D3AC
    c.ecx = c.esp + 0x18u;  // 00554A23 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00554A2C);  // 00554A27 call 0x0011EB50
    c.edx = R32(0x921E04u);  // 00554A2C mov edx, [0x00921E04]
    LoadSS(c, 0, R32(0x83EB20u));  // 00554A32 movss xmm0, dword ptr [0x0083EB20]
    c.ecx = c.esp + 0x18u;  // 00554A3A lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00554A3E push ecx
    Push(c, c.eax);  // 00554A3F push eax
    Push(c, c.ecx);  // 00554A40 push ecx
    c.ecx = R32(c.edx + 0x860u);  // 00554A41 mov ecx, [edx+0x860]
    c.eax = c.esp;  // 00554A47 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00554A49 mov [esp+0x28], esp
    Push(c, 0x537BB0u);  // 00554A4D push 0x537BB0
    Push(c, c.ebp);  // 00554A52 push ebp
    Push(c, c.ebp);  // 00554A53 push ebp
    Push(c, c.ebp);  // 00554A54 push ebp
    Push(c, c.ebp);  // 00554A55 push ebp
    W32(c.esp + 0x74u, 0x2u);  // 00554A56 mov dword ptr [esp+0x74], 0x02
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00554A5E movss [esp+0x38], xmm0
    W32(c.eax, c.ecx);  // 00554A64 mov [eax], ecx
    CallAt(c, 0x0045AC20, 0x00554A6B);  // 00554A66 call 0x0045AC20
    c.esp = c.esp + 0x20u;  // 00554A6B add esp, 0x20
    c.ecx = c.esp + 0x14u;  // 00554A6E lea ecx, [esp+0x14]
    W32(c.esp + 0x54u, c.ebx);  // 00554A72 mov [esp+0x54], ebx
    CallAt(c, 0x0011D640, 0x00554A7B);  // 00554A76 call 0x0011D640
    Push(c, 0x83D3A4u);  // 00554A7B push 0x83D3A4
    c.ecx = c.esp + 0x18u;  // 00554A80 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00554A89);  // 00554A84 call 0x0011EB50
    LoadSS(c, 0, R32(0x83EB20u));  // 00554A89 movss xmm0, dword ptr [0x0083EB20]
    c.edx = c.esp + 0x18u;  // 00554A91 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00554A95 push edx
    Push(c, c.eax);  // 00554A96 push eax
    Push(c, c.ecx);  // 00554A97 push ecx
    c.ecx = R32(0x921E04u);  // 00554A98 mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x934u);  // 00554A9E mov edx, [ecx+0x934]
    c.eax = c.esp;  // 00554AA4 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00554AA6 mov [esp+0x28], esp
    Push(c, 0x537BB0u);  // 00554AAA push 0x537BB0
    Push(c, c.ebp);  // 00554AAF push ebp
    Push(c, c.ebp);  // 00554AB0 push ebp
    Push(c, c.ebp);  // 00554AB1 push ebp
    Push(c, c.ebp);  // 00554AB2 push ebp
    W32(c.esp + 0x74u, 0x3u);  // 00554AB3 mov dword ptr [esp+0x74], 0x03
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00554ABB movss [esp+0x38], xmm0
    W32(c.eax, c.edx);  // 00554AC1 mov [eax], edx
    CallAt(c, 0x0045AC20, 0x00554AC8);  // 00554AC3 call 0x0045AC20
    c.esp = c.esp + 0x20u;  // 00554AC8 add esp, 0x20
    c.ecx = c.esp + 0x14u;  // 00554ACB lea ecx, [esp+0x14]
    W32(c.esp + 0x54u, c.ebx);  // 00554ACF mov [esp+0x54], ebx
    CallAt(c, 0x0011D640, 0x00554AD8);  // 00554AD3 call 0x0011D640
    Push(c, 0x83D3B8u);  // 00554AD8 push 0x83D3B8
    c.ecx = c.esp + 0x18u;  // 00554ADD lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00554AE6);  // 00554AE1 call 0x0011EB50
    c.edx = R32(0x921E04u);  // 00554AE6 mov edx, [0x00921E04]
    LoadSS(c, 0, R32(0x83EB20u));  // 00554AEC movss xmm0, dword ptr [0x0083EB20]
    c.ecx = c.esp + 0x18u;  // 00554AF4 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00554AF8 push ecx
    Push(c, c.eax);  // 00554AF9 push eax
    Push(c, c.ecx);  // 00554AFA push ecx
    c.ecx = R32(c.edx + 0x890u);  // 00554AFB mov ecx, [edx+0x890]
    c.eax = c.esp;  // 00554B01 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00554B03 mov [esp+0x28], esp
    Push(c, 0x537BB0u);  // 00554B07 push 0x537BB0
    Push(c, c.ebp);  // 00554B0C push ebp
    Push(c, c.ebp);  // 00554B0D push ebp
    Push(c, c.ebp);  // 00554B0E push ebp
    W32(c.esp + 0x70u, 0x4u);  // 00554B0F mov dword ptr [esp+0x70], 0x04
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00554B17 movss [esp+0x34], xmm0
    W32(c.eax, c.ecx);  // 00554B1D mov [eax], ecx
    Push(c, c.ebp);  // 00554B1F push ebp
    CallAt(c, 0x0045AC20, 0x00554B25);  // 00554B20 call 0x0045AC20
    c.esp = c.esp + 0x20u;  // 00554B25 add esp, 0x20
    c.ecx = c.esp + 0x14u;  // 00554B28 lea ecx, [esp+0x14]
    W32(c.esp + 0x54u, c.ebx);  // 00554B2C mov [esp+0x54], ebx
    CallAt(c, 0x0011D640, 0x00554B35);  // 00554B30 call 0x0011D640
    Push(c, 0x83D3C0u);  // 00554B35 push 0x83D3C0
    c.ecx = c.esp + 0x18u;  // 00554B3A lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00554B43);  // 00554B3E call 0x0011EB50
    LoadSS(c, 0, R32(0x83EB20u));  // 00554B43 movss xmm0, dword ptr [0x0083EB20]
    c.edx = c.esp + 0x18u;  // 00554B4B lea edx, [esp+0x18]
    Push(c, c.edx);  // 00554B4F push edx
    Push(c, c.eax);  // 00554B50 push eax
    Push(c, c.ecx);  // 00554B51 push ecx
    c.ecx = R32(0x921E04u);  // 00554B52 mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x848u);  // 00554B58 mov edx, [ecx+0x848]
    c.eax = c.esp;  // 00554B5E mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00554B60 mov [esp+0x28], esp
    Push(c, 0x537BB0u);  // 00554B64 push 0x537BB0
    Push(c, c.ebp);  // 00554B69 push ebp
    Push(c, c.ebp);  // 00554B6A push ebp
    Push(c, c.ebp);  // 00554B6B push ebp
    Push(c, c.ebp);  // 00554B6C push ebp
    W32(c.esp + 0x74u, 0x5u);  // 00554B6D mov dword ptr [esp+0x74], 0x05
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00554B75 movss [esp+0x38], xmm0
    W32(c.eax, c.edx);  // 00554B7B mov [eax], edx
    CallAt(c, 0x0045AC20, 0x00554B82);  // 00554B7D call 0x0045AC20
    c.esp = c.esp + 0x20u;  // 00554B82 add esp, 0x20
    c.ecx = c.esp + 0x14u;  // 00554B85 lea ecx, [esp+0x14]
    W32(c.esp + 0x54u, c.ebx);  // 00554B89 mov [esp+0x54], ebx
    CallAt(c, 0x0011D640, 0x00554B92);  // 00554B8D call 0x0011D640
loc_00554B92:
    Push(c, 0x8045CCu);  // 00554B92 push 0x8045CC
    c.ecx = c.esp + 0x18u;  // 00554B97 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00554BA0);  // 00554B9B call 0x0011EB50
    Push(c, c.ecx);  // 00554BA0 push ecx
    c.ecx = c.esp;  // 00554BA1 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00554BA3 mov [esp+0x20], esp
    c.ebx = 0x6u;  // 00554BA7 mov ebx, 0x06
    Push(c, 0x8045C4u);  // 00554BAC push 0x8045C4
    W32(c.esp + 0x5Cu, c.ebx);  // 00554BB1 mov [esp+0x5C], ebx
    CallAt(c, 0x0011EB50, 0x00554BBA);  // 00554BB5 call 0x0011EB50
    Push(c, c.ecx);  // 00554BBA push ecx
    W32(c.esp + 0x20u, c.esp);  // 00554BBB mov [esp+0x20], esp
    c.esi = c.esp;  // 00554BBF mov esi, esp
    Push(c, c.ebp);  // 00554BC1 push ebp
    Push(c, c.ebp);  // 00554BC2 push ebp
    Push(c, c.ebp);  // 00554BC3 push ebp
    c.eax = c.esp + 0x28u;  // 00554BC4 lea eax, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 00554BC8 push 0xD786B4C
    Push(c, c.eax);  // 00554BCD push eax
    W8(c.esp + 0x70u, uint8_t(0x7u));  // 00554BCE mov byte ptr [esp+0x70], 0x07
    CallAt(c, R32(0x9221C4u), 0x00554BD9);  // 00554BD3 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00554BD9 add esp, 0x14
    W32(c.esi, c.eax);  // 00554BDC mov [esi], eax
    W8(c.esp + 0x5Cu, uint8_t((c.ebx & 0xFF)));  // 00554BDE mov byte ptr [esp+0x5C], bl
    CallAt(c, 0x00531E10, 0x00554BE7);  // 00554BE2 call 0x00531E10
    c.esp = c.esp + 0x8u;  // 00554BE7 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 00554BEA lea ecx, [esp+0x14]
    W32(c.esp + 0x54u, 0xFFFFFFFFu);  // 00554BEE mov dword ptr [esp+0x54], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00554BFB);  // 00554BF6 call 0x0011D640
    c.eax = R32(0x921E04u);  // 00554BFB mov eax, [0x00921E04]
    if (c.eax != c.ebp) {  // 00554C02 jz 0x00554C09
        c.eax = c.eax + 0x4u;  // 00554C04 add eax, 0x04
        goto loc_00554C0B;  // 00554C07 jmp 0x00554C0B
    }
    c.eax = 0u;  // 00554C09 xor eax, eax
loc_00554C0B:
    c.esi = R32(c.eax);  // 00554C0B mov esi, [eax]
    Push(c, 0xCu);  // 00554C0D push 0x0C
    CallAt(c, R32(0x922928u), 0x00554C15);  // 00554C0F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00554C15 add esp, 0x04
    if (c.eax != c.ebp) {  // 00554C1A jz 0x00554C2E
        W32(c.eax, 0x7F5BA0u);  // 00554C1C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x53A1D0u);  // 00554C22 mov dword ptr [eax+0x04], 0x53A1D0
        W32(c.eax + 0x8u, c.esi);  // 00554C29 mov [eax+0x08], esi
        goto loc_00554C30;  // 00554C2C jmp 0x00554C30
    }
    c.eax = 0u;  // 00554C2E xor eax, eax
loc_00554C30:
    Push(c, c.ebp);  // 00554C30 push ebp
    Push(c, c.eax);  // 00554C31 push eax
    Push(c, c.esi);  // 00554C32 push esi
    Push(c, c.ebp);  // 00554C33 push ebp
    Push(c, c.ebp);  // 00554C34 push ebp
    Push(c, c.ebp);  // 00554C35 push ebp
    CallAt(c, R32(0x92216Cu), 0x00554C3C);  // 00554C36 call [0x0092216C]
    c.eax = R32(0x921E04u);  // 00554C3C mov eax, [0x00921E04]
    c.esp = c.esp + 0x18u;  // 00554C41 add esp, 0x18
    if (c.eax != c.ebp) {  // 00554C46 jz 0x00554C4D
        c.ecx = c.eax + 0x4u;  // 00554C48 lea ecx, [eax+0x04]
        goto loc_00554C4F;  // 00554C4B jmp 0x00554C4F
    }
    c.ecx = 0u;  // 00554C4D xor ecx, ecx
loc_00554C4F:
    LoadSS(c, 0, R32(0x83EB24u));  // 00554C4F movss xmm0, dword ptr [0x0083EB24]
    c.esi = R32(c.ecx);  // 00554C57 mov esi, [ecx]
    Push(c, 0x18u);  // 00554C59 push 0x18
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00554C5B movss [esp+0x1C], xmm0
    c.edi = c.eax + 0x8C0u;  // 00554C61 lea edi, [eax+0x8C0]
    CallAt(c, R32(0x922928u), 0x00554C6D);  // 00554C67 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00554C6D add esp, 0x04
    ua = c.eax; ub = c.ebp;
    c.ebx = 0x53C8F0u;  // 00554C72 mov ebx, 0x53C8F0
    if (ua != ub) {  // 00554C77 jz 0x00554C96
        c.edx = R32(c.esp + 0x18u);  // 00554C79 mov edx, [esp+0x18]
        W32(c.eax, 0x8023D4u);  // 00554C7D mov dword ptr [eax], 0x8023D4
        W32(c.eax + 0x4u, c.ebx);  // 00554C83 mov [eax+0x04], ebx
        W32(c.eax + 0x8u, c.esi);  // 00554C86 mov [eax+0x08], esi
        c.ecx = R32(c.edi);  // 00554C89 mov ecx, [edi]
        W32(c.eax + 0xCu, c.ecx);  // 00554C8B mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, c.ebp);  // 00554C8E mov [eax+0x10], ebp
        W32(c.eax + 0x14u, c.edx);  // 00554C91 mov [eax+0x14], edx
        goto loc_00554C98;  // 00554C94 jmp 0x00554C98
    }
    c.eax = 0u;  // 00554C96 xor eax, eax
loc_00554C98:
    Push(c, c.ebp);  // 00554C98 push ebp
    Push(c, c.eax);  // 00554C99 push eax
    Push(c, c.esi);  // 00554C9A push esi
    Push(c, c.ebp);  // 00554C9B push ebp
    Push(c, c.ebp);  // 00554C9C push ebp
    Push(c, c.ebp);  // 00554C9D push ebp
    CallAt(c, R32(0x92216Cu), 0x00554CA4);  // 00554C9E call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00554CA4 add esp, 0x18
    Push(c, 0x8045A4u);  // 00554CA7 push 0x8045A4
    c.ecx = c.esp + 0x18u;  // 00554CAC lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00554CB5);  // 00554CB0 call 0x0011EB50
    Push(c, c.ebp);  // 00554CB5 push ebp
    Push(c, c.ebp);  // 00554CB6 push ebp
    Push(c, c.ebp);  // 00554CB7 push ebp
    c.eax = c.esp + 0x20u;  // 00554CB8 lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 00554CBC push 0xD786B4C
    Push(c, c.eax);  // 00554CC1 push eax
    W32(c.esp + 0x68u, 0x8u);  // 00554CC2 mov dword ptr [esp+0x68], 0x08
    CallAt(c, R32(0x9221C4u), 0x00554CD0);  // 00554CCA call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00554CD0 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 00554CD3 lea ecx, [esp+0x14]
    c.esi = c.eax;  // 00554CD7 mov esi, eax
    W32(c.esp + 0x54u, 0xFFFFFFFFu);  // 00554CD9 mov dword ptr [esp+0x54], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00554CE6);  // 00554CE1 call 0x0011D640
    Push(c, c.ecx);  // 00554CE6 push ecx
    c.eax = c.esp;  // 00554CE7 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00554CE9 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 00554CED mov [eax], esi
    CallAt(c, 0x0019B940, 0x00554CF4);  // 00554CEF call 0x0019B940
    c.esp = c.esp + 0x4u;  // 00554CF4 add esp, 0x04
    c.eax = 0xE2A210CFu;  // 00554CF7 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 00554CFC push eax
    Push(c, c.ecx);  // 00554CFD push ecx
    c.eax = c.esp;  // 00554CFE mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00554D00 mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 00554D04 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00554D0B);  // 00554D06 call 0x0011E570
    c.eax = R32(0x921E04u);  // 00554D0B mov eax, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 00554D10 add esp, 0x08
    if (c.eax != c.ebp) {  // 00554D15 jz 0x00554D1C
        c.eax = c.eax + 0x4u;  // 00554D17 add eax, 0x04
        goto loc_00554D1E;  // 00554D1A jmp 0x00554D1E
    }
    c.eax = 0u;  // 00554D1C xor eax, eax
loc_00554D1E:
    c.esi = R32(c.eax);  // 00554D1E mov esi, [eax]
    Push(c, 0x10u);  // 00554D20 push 0x10
    CallAt(c, R32(0x922928u), 0x00554D28);  // 00554D22 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00554D28 add esp, 0x04
    if (c.eax != c.ebp) {  // 00554D2D jz 0x00554D48
        W32(c.eax, 0x7F4A1Cu);  // 00554D2F mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x545450u);  // 00554D35 mov dword ptr [eax+0x04], 0x545450
        W32(c.eax + 0x8u, c.esi);  // 00554D3C mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x4u);  // 00554D3F mov dword ptr [eax+0x0C], 0x04
        goto loc_00554D4A;  // 00554D46 jmp 0x00554D4A
    }
    c.eax = 0u;  // 00554D48 xor eax, eax
loc_00554D4A:
    Push(c, c.ebp);  // 00554D4A push ebp
    Push(c, c.eax);  // 00554D4B push eax
    Push(c, c.esi);  // 00554D4C push esi
    Push(c, c.ebp);  // 00554D4D push ebp
    Push(c, c.ebp);  // 00554D4E push ebp
    Push(c, c.ebp);  // 00554D4F push ebp
    CallAt(c, R32(0x92216Cu), 0x00554D56);  // 00554D50 call [0x0092216C]
    c.eax = R32(0x921E04u);  // 00554D56 mov eax, [0x00921E04]
    c.esp = c.esp + 0x18u;  // 00554D5B add esp, 0x18
    if (c.eax != c.ebp) {  // 00554D60 jz 0x00554D67
        c.ecx = c.eax + 0x4u;  // 00554D62 lea ecx, [eax+0x04]
        goto loc_00554D69;  // 00554D65 jmp 0x00554D69
    }
    c.ecx = 0u;  // 00554D67 xor ecx, ecx
loc_00554D69:
    LoadSS(c, 0, R32(0x83EBA8u));  // 00554D69 movss xmm0, dword ptr [0x0083EBA8]
    c.esi = R32(c.ecx);  // 00554D71 mov esi, [ecx]
    Push(c, 0x18u);  // 00554D73 push 0x18
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00554D75 movss [esp+0x1C], xmm0
    c.edi = c.eax + 0x8C0u;  // 00554D7B lea edi, [eax+0x8C0]
    CallAt(c, R32(0x922928u), 0x00554D87);  // 00554D81 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00554D87 add esp, 0x04
    if (c.eax != c.ebp) {  // 00554D8C jz 0x00554DAF
        c.edx = R32(c.esp + 0x18u);  // 00554D8E mov edx, [esp+0x18]
        W32(c.eax, 0x8023D4u);  // 00554D92 mov dword ptr [eax], 0x8023D4
        W32(c.eax + 0x4u, c.ebx);  // 00554D98 mov [eax+0x04], ebx
        W32(c.eax + 0x8u, c.esi);  // 00554D9B mov [eax+0x08], esi
        c.ecx = R32(c.edi);  // 00554D9E mov ecx, [edi]
        W32(c.eax + 0xCu, c.ecx);  // 00554DA0 mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, 0x1u);  // 00554DA3 mov dword ptr [eax+0x10], 0x01
        W32(c.eax + 0x14u, c.edx);  // 00554DAA mov [eax+0x14], edx
        goto loc_00554DB1;  // 00554DAD jmp 0x00554DB1
    }
    c.eax = 0u;  // 00554DAF xor eax, eax
loc_00554DB1:
    Push(c, c.ebp);  // 00554DB1 push ebp
    Push(c, c.eax);  // 00554DB2 push eax
    Push(c, c.esi);  // 00554DB3 push esi
    Push(c, c.ebp);  // 00554DB4 push ebp
    Push(c, c.ebp);  // 00554DB5 push ebp
    Push(c, c.ebp);  // 00554DB6 push ebp
    CallAt(c, R32(0x92216Cu), 0x00554DBD);  // 00554DB7 call [0x0092216C]
    c.eax = R32(0x921E04u);  // 00554DBD mov eax, [0x00921E04]
    c.esp = c.esp + 0x18u;  // 00554DC2 add esp, 0x18
    if (c.eax != c.ebp) {  // 00554DC7 jz 0x00554DCE
        c.eax = c.eax + 0x4u;  // 00554DC9 add eax, 0x04
        goto loc_00554DD0;  // 00554DCC jmp 0x00554DD0
    }
    c.eax = 0u;  // 00554DCE xor eax, eax
loc_00554DD0:
    c.esi = R32(c.eax);  // 00554DD0 mov esi, [eax]
    Push(c, 0xCu);  // 00554DD2 push 0x0C
    CallAt(c, R32(0x922928u), 0x00554DDA);  // 00554DD4 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00554DDA add esp, 0x04
    if (c.eax != c.ebp) {  // 00554DDF jz 0x00554DF3
        W32(c.eax, 0x7F5BA0u);  // 00554DE1 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x53AC00u);  // 00554DE7 mov dword ptr [eax+0x04], 0x53AC00
        W32(c.eax + 0x8u, c.esi);  // 00554DEE mov [eax+0x08], esi
        goto loc_00554DF5;  // 00554DF1 jmp 0x00554DF5
    }
    c.eax = 0u;  // 00554DF3 xor eax, eax
loc_00554DF5:
    Push(c, c.ebp);  // 00554DF5 push ebp
    Push(c, c.eax);  // 00554DF6 push eax
    Push(c, c.esi);  // 00554DF7 push esi
    Push(c, c.ebp);  // 00554DF8 push ebp
    Push(c, c.ebp);  // 00554DF9 push ebp
    Push(c, c.ebp);  // 00554DFA push ebp
    CallAt(c, R32(0x92216Cu), 0x00554E01);  // 00554DFB call [0x0092216C]
    c.eax = R32(0x921E04u);  // 00554E01 mov eax, [0x00921E04]
    c.esp = c.esp + 0x18u;  // 00554E06 add esp, 0x18
    if (c.eax != c.ebp) {  // 00554E0B jz 0x00554E12
        c.eax = c.eax + 0x4u;  // 00554E0D add eax, 0x04
        goto loc_00554E14;  // 00554E10 jmp 0x00554E14
    }
    c.eax = 0u;  // 00554E12 xor eax, eax
loc_00554E14:
    c.eax = R32(c.eax);  // 00554E14 mov eax, [eax]
    Push(c, 0x5B5BA628u);  // 00554E16 push 0x5B5BA628
    Push(c, c.eax);  // 00554E1B push eax
    CallAt(c, R32(0x9221A4u), 0x00554E22);  // 00554E1C call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 00554E22 add esp, 0x08
    Push(c, 0x804590u);  // 00554E25 push 0x804590
    c.ecx = c.esp + 0x18u;  // 00554E2A lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00554E33);  // 00554E2E call 0x0011EB50
    Push(c, c.ecx);  // 00554E33 push ecx
    c.ecx = c.esp;  // 00554E34 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00554E36 mov [esp+0x20], esp
    c.ebx = 0x9u;  // 00554E3A mov ebx, 0x09
    Push(c, 0x804588u);  // 00554E3F push 0x804588
    W32(c.esp + 0x5Cu, c.ebx);  // 00554E44 mov [esp+0x5C], ebx
    CallAt(c, 0x0011EB50, 0x00554E4D);  // 00554E48 call 0x0011EB50
    Push(c, c.ecx);  // 00554E4D push ecx
    W32(c.esp + 0x20u, c.esp);  // 00554E4E mov [esp+0x20], esp
    c.esi = c.esp;  // 00554E52 mov esi, esp
    Push(c, c.ebp);  // 00554E54 push ebp
    Push(c, c.ebp);  // 00554E55 push ebp
    Push(c, c.ebp);  // 00554E56 push ebp
    c.eax = c.esp + 0x28u;  // 00554E57 lea eax, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 00554E5B push 0xD786B4C
    Push(c, c.eax);  // 00554E60 push eax
    W8(c.esp + 0x70u, uint8_t(0xAu));  // 00554E61 mov byte ptr [esp+0x70], 0x0A
    CallAt(c, R32(0x9221C4u), 0x00554E6C);  // 00554E66 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00554E6C add esp, 0x14
    W32(c.esi, c.eax);  // 00554E6F mov [esi], eax
    W8(c.esp + 0x5Cu, uint8_t((c.ebx & 0xFF)));  // 00554E71 mov byte ptr [esp+0x5C], bl
    CallAt(c, 0x00531E10, 0x00554E7A);  // 00554E75 call 0x00531E10
    c.esp = c.esp + 0x8u;  // 00554E7A add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 00554E7D lea ecx, [esp+0x14]
    W32(c.esp + 0x54u, 0xFFFFFFFFu);  // 00554E81 mov dword ptr [esp+0x54], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00554E8E);  // 00554E89 call 0x0011D640
    c.ecx = R32(0x921E04u);  // 00554E8E mov ecx, [0x00921E04]
    c.esi = R32(c.ecx + 0x924u);  // 00554E94 mov esi, [ecx+0x924]
    Push(c, 0x14u);  // 00554E9A push 0x14
    CallAt(c, R32(0x922928u), 0x00554EA2);  // 00554E9C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00554EA2 add esp, 0x04
    if (c.eax != c.ebp) {  // 00554EA7 jz 0x00554EC5
        W32(c.eax, 0x7FFB9Cu);  // 00554EA9 mov dword ptr [eax], 0x7FFB9C
        W32(c.eax + 0x4u, 0x5446E0u);  // 00554EAF mov dword ptr [eax+0x04], 0x5446E0
        W32(c.eax + 0x8u, c.esi);  // 00554EB6 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ebp);  // 00554EB9 mov [eax+0x0C], ebp
        W32(c.eax + 0x10u, 0x2u);  // 00554EBC mov dword ptr [eax+0x10], 0x02
        goto loc_00554EC7;  // 00554EC3 jmp 0x00554EC7
    }
    c.eax = 0u;  // 00554EC5 xor eax, eax
loc_00554EC7:
    Push(c, c.ebp);  // 00554EC7 push ebp
    Push(c, c.eax);  // 00554EC8 push eax
    Push(c, c.esi);  // 00554EC9 push esi
    Push(c, c.ebp);  // 00554ECA push ebp
    Push(c, c.ebp);  // 00554ECB push ebp
    Push(c, c.ebp);  // 00554ECC push ebp
    CallAt(c, R32(0x92216Cu), 0x00554ED3);  // 00554ECD call [0x0092216C]
    c.eax = R32(0x921E04u);  // 00554ED3 mov eax, [0x00921E04]
    c.esp = c.esp + 0x18u;  // 00554ED8 add esp, 0x18
    if (c.eax != c.ebp) {  // 00554EDD jz 0x00554EE4
        c.eax = c.eax + 0x4u;  // 00554EDF add eax, 0x04
        goto loc_00554EE6;  // 00554EE2 jmp 0x00554EE6
    }
    c.eax = 0u;  // 00554EE4 xor eax, eax
loc_00554EE6:
    c.esi = R32(c.eax);  // 00554EE6 mov esi, [eax]
    Push(c, 0x10u);  // 00554EE8 push 0x10
    CallAt(c, R32(0x922928u), 0x00554EF0);  // 00554EEA call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00554EF0 add esp, 0x04
    if (c.eax != c.ebp) {  // 00554EF5 jz 0x00554F10
        W32(c.eax, 0x7F4A1Cu);  // 00554EF7 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x5449D0u);  // 00554EFD mov dword ptr [eax+0x04], 0x5449D0
        W32(c.eax + 0x8u, c.esi);  // 00554F04 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x3u);  // 00554F07 mov dword ptr [eax+0x0C], 0x03
        goto loc_00554F12;  // 00554F0E jmp 0x00554F12
    }
    c.eax = 0u;  // 00554F10 xor eax, eax
loc_00554F12:
    Push(c, c.ebp);  // 00554F12 push ebp
    Push(c, c.eax);  // 00554F13 push eax
    Push(c, c.esi);  // 00554F14 push esi
    Push(c, c.ebp);  // 00554F15 push ebp
    Push(c, c.ebp);  // 00554F16 push ebp
    Push(c, c.ebp);  // 00554F17 push ebp
    CallAt(c, R32(0x92216Cu), 0x00554F1E);  // 00554F18 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00554F1E add esp, 0x18
    Push(c, 0x802C84u);  // 00554F21 push 0x802C84
    c.ecx = c.esp + 0x18u;  // 00554F26 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00554F2F);  // 00554F2A call 0x0011EB50
    Push(c, c.ebp);  // 00554F2F push ebp
    Push(c, c.ebp);  // 00554F30 push ebp
    Push(c, c.ebp);  // 00554F31 push ebp
    c.edx = c.esp + 0x20u;  // 00554F32 lea edx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 00554F36 push 0xD786B4C
    Push(c, c.edx);  // 00554F3B push edx
    W32(c.esp + 0x68u, 0xBu);  // 00554F3C mov dword ptr [esp+0x68], 0x0B
    CallAt(c, R32(0x9221C4u), 0x00554F4A);  // 00554F44 call [0x009221C4]
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 00554F4A or ebx, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 00554F4D add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 00554F50 lea ecx, [esp+0x14]
    c.edi = c.eax;  // 00554F54 mov edi, eax
    W32(c.esp + 0x54u, c.ebx);  // 00554F56 mov [esp+0x54], ebx
    CallAt(c, 0x0011D640, 0x00554F5F);  // 00554F5A call 0x0011D640
    c.eax = R32(0x921E04u);  // 00554F5F mov eax, [0x00921E04]
    c.esi = R32(c.eax + 0x924u);  // 00554F64 mov esi, [eax+0x924]
    Push(c, 0x10u);  // 00554F6A push 0x10
    CallAt(c, R32(0x922928u), 0x00554F72);  // 00554F6C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00554F72 add esp, 0x04
    if (c.eax != c.ebp) {  // 00554F77 jz 0x00554F8E
        W32(c.eax, 0x7F4A28u);  // 00554F79 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x536C30u);  // 00554F7F mov dword ptr [eax+0x04], 0x536C30
        W32(c.eax + 0x8u, c.esi);  // 00554F86 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 00554F89 mov [eax+0x0C], edi
        goto loc_00554F90;  // 00554F8C jmp 0x00554F90
    }
    c.eax = 0u;  // 00554F8E xor eax, eax
loc_00554F90:
    Push(c, c.ebp);  // 00554F90 push ebp
    Push(c, c.eax);  // 00554F91 push eax
    Push(c, c.esi);  // 00554F92 push esi
    Push(c, c.ebp);  // 00554F93 push ebp
    Push(c, c.ebp);  // 00554F94 push ebp
    Push(c, c.ebp);  // 00554F95 push ebp
    CallAt(c, R32(0x92216Cu), 0x00554F9C);  // 00554F96 call [0x0092216C]
    c.eax = R32(0x921E04u);  // 00554F9C mov eax, [0x00921E04]
    c.esp = c.esp + 0x18u;  // 00554FA1 add esp, 0x18
    if (c.eax != c.ebp) {  // 00554FA6 jz 0x00554FAD
        c.eax = c.eax + 0x4u;  // 00554FA8 add eax, 0x04
        goto loc_00554FAF;  // 00554FAB jmp 0x00554FAF
    }
    c.eax = 0u;  // 00554FAD xor eax, eax
loc_00554FAF:
    c.esi = R32(c.eax);  // 00554FAF mov esi, [eax]
    Push(c, 0xCu);  // 00554FB1 push 0x0C
    CallAt(c, R32(0x922928u), 0x00554FB9);  // 00554FB3 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00554FB9 add esp, 0x04
    if (c.eax != c.ebp) {  // 00554FBE jz 0x00554FD2
        W32(c.eax, 0x7F5BA0u);  // 00554FC0 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x53A370u);  // 00554FC6 mov dword ptr [eax+0x04], 0x53A370
        W32(c.eax + 0x8u, c.esi);  // 00554FCD mov [eax+0x08], esi
        goto loc_00554FD4;  // 00554FD0 jmp 0x00554FD4
    }
    c.eax = 0u;  // 00554FD2 xor eax, eax
loc_00554FD4:
    Push(c, c.ebp);  // 00554FD4 push ebp
    Push(c, c.eax);  // 00554FD5 push eax
    Push(c, c.esi);  // 00554FD6 push esi
    Push(c, c.ebp);  // 00554FD7 push ebp
    Push(c, c.ebp);  // 00554FD8 push ebp
    Push(c, c.ebp);  // 00554FD9 push ebp
    CallAt(c, R32(0x92216Cu), 0x00554FE0);  // 00554FDA call [0x0092216C]
    c.eax = R32(0x921E04u);  // 00554FE0 mov eax, [0x00921E04]
    c.esp = c.esp + 0x18u;  // 00554FE5 add esp, 0x18
    if (c.eax != c.ebp) {  // 00554FEA jz 0x00554FF1
        c.eax = c.eax + 0x4u;  // 00554FEC add eax, 0x04
        goto loc_00554FF3;  // 00554FEF jmp 0x00554FF3
    }
    c.eax = 0u;  // 00554FF1 xor eax, eax
loc_00554FF3:
    c.esi = R32(c.eax);  // 00554FF3 mov esi, [eax]
    Push(c, 0xCu);  // 00554FF5 push 0x0C
    CallAt(c, R32(0x922928u), 0x00554FFD);  // 00554FF7 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00554FFD add esp, 0x04
    if (c.eax != c.ebp) {  // 00555002 jz 0x00555016
        W32(c.eax, 0x7F5BA0u);  // 00555004 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x536A80u);  // 0055500A mov dword ptr [eax+0x04], 0x536A80
        W32(c.eax + 0x8u, c.esi);  // 00555011 mov [eax+0x08], esi
        goto loc_00555018;  // 00555014 jmp 0x00555018
    }
    c.eax = 0u;  // 00555016 xor eax, eax
loc_00555018:
    Push(c, c.ebp);  // 00555018 push ebp
    Push(c, c.eax);  // 00555019 push eax
    Push(c, c.esi);  // 0055501A push esi
    Push(c, c.ebp);  // 0055501B push ebp
    Push(c, c.ebp);  // 0055501C push ebp
    Push(c, c.ebp);  // 0055501D push ebp
    CallAt(c, R32(0x92216Cu), 0x00555024);  // 0055501E call [0x0092216C]
    c.ecx = R32(0x921E04u);  // 00555024 mov ecx, [0x00921E04]
    c.esp = c.esp + 0x18u;  // 0055502A add esp, 0x18
    W8(c.ecx + 0x85Cu, uint8_t(0x0u));  // 0055502D mov byte ptr [ecx+0x85C], 0x00
    Push(c, 0x80456Cu);  // 00555034 push 0x80456C
    c.ecx = c.esp + 0x18u;  // 00555039 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00555042);  // 0055503D call 0x0011EB50
    Push(c, c.ebp);  // 00555042 push ebp
    Push(c, c.ebp);  // 00555043 push ebp
    Push(c, c.ebp);  // 00555044 push ebp
    c.edx = c.esp + 0x20u;  // 00555045 lea edx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 00555049 push 0xD786B4C
    Push(c, c.edx);  // 0055504E push edx
    W32(c.esp + 0x68u, 0xCu);  // 0055504F mov dword ptr [esp+0x68], 0x0C
    CallAt(c, R32(0x9221C4u), 0x0055505D);  // 00555057 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0055505D add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 00555060 lea ecx, [esp+0x14]
    c.esi = c.eax;  // 00555064 mov esi, eax
    W32(c.esp + 0x54u, c.ebx);  // 00555066 mov [esp+0x54], ebx
    CallAt(c, 0x0011D640, 0x0055506F);  // 0055506A call 0x0011D640
    Push(c, 0xCu);  // 0055506F push 0x0C
    CallAt(c, R32(0x922928u), 0x00555077);  // 00555071 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00555077 add esp, 0x04
    if (c.eax != c.ebp) {  // 0055507C jz 0x00555090
        W32(c.eax, 0x7F5BA0u);  // 0055507E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5312E0u);  // 00555084 mov dword ptr [eax+0x04], 0x5312E0
        W32(c.eax + 0x8u, c.esi);  // 0055508B mov [eax+0x08], esi
        goto loc_00555092;  // 0055508E jmp 0x00555092
    }
    c.eax = 0u;  // 00555090 xor eax, eax
loc_00555092:
    Push(c, c.ebp);  // 00555092 push ebp
    Push(c, c.eax);  // 00555093 push eax
    Push(c, c.esi);  // 00555094 push esi
    Push(c, c.ebp);  // 00555095 push ebp
    Push(c, c.ebp);  // 00555096 push ebp
    Push(c, c.ebp);  // 00555097 push ebp
    CallAt(c, R32(0x92216Cu), 0x0055509E);  // 00555098 call [0x0092216C]
    c.eax = R32(0x921E04u);  // 0055509E mov eax, [0x00921E04]
    c.esp = c.esp + 0x18u;  // 005550A3 add esp, 0x18
    if (c.eax != c.ebp) {  // 005550A8 jz 0x005550AF
        c.ecx = c.eax + 0x4u;  // 005550AA lea ecx, [eax+0x04]
        goto loc_005550B1;  // 005550AD jmp 0x005550B1
    }
    c.ecx = 0u;  // 005550AF xor ecx, ecx
loc_005550B1:
    c.eax = 0xD12D0826u;  // 005550B1 mov eax, 0xD12D0826
    Push(c, c.eax);  // 005550B6 push eax
    Push(c, c.ecx);  // 005550B7 push ecx
    c.ecx = R32(c.ecx);  // 005550B8 mov ecx, [ecx]
    c.eax = c.esp;  // 005550BA mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 005550BC mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 005550C0 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005550C7);  // 005550C2 call 0x0011E570
    c.eax = R32(0x921E04u);  // 005550C7 mov eax, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 005550CC add esp, 0x08
    if (c.eax != c.ebp) {  // 005550D1 jz 0x005550D8
        c.ecx = c.eax + 0x4u;  // 005550D3 lea ecx, [eax+0x04]
        goto loc_005550DA;  // 005550D6 jmp 0x005550DA
    }
    c.ecx = 0u;  // 005550D8 xor ecx, ecx
loc_005550DA:
    LoadSS(c, 0, R32(0x83EB20u));  // 005550DA movss xmm0, dword ptr [0x0083EB20]
    c.esi = R32(c.ecx);  // 005550E2 mov esi, [ecx]
    Push(c, 0x18u);  // 005550E4 push 0x18
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 005550E6 movss [esp+0x1C], xmm0
    c.edi = c.eax + 0x8C0u;  // 005550EC lea edi, [eax+0x8C0]
    CallAt(c, R32(0x922928u), 0x005550F8);  // 005550F2 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005550F8 add esp, 0x04
    if (c.eax != c.ebp) {  // 005550FD jz 0x00555124
        c.ecx = R32(c.esp + 0x18u);  // 005550FF mov ecx, [esp+0x18]
        W32(c.eax, 0x8023D4u);  // 00555103 mov dword ptr [eax], 0x8023D4
        W32(c.eax + 0x4u, 0x53C8F0u);  // 00555109 mov dword ptr [eax+0x04], 0x53C8F0
        W32(c.eax + 0x8u, c.esi);  // 00555110 mov [eax+0x08], esi
        c.edx = R32(c.edi);  // 00555113 mov edx, [edi]
        W32(c.eax + 0xCu, c.edx);  // 00555115 mov [eax+0x0C], edx
        W32(c.eax + 0x10u, 0x2u);  // 00555118 mov dword ptr [eax+0x10], 0x02
        W32(c.eax + 0x14u, c.ecx);  // 0055511F mov [eax+0x14], ecx
        goto loc_00555126;  // 00555122 jmp 0x00555126
    }
    c.eax = 0u;  // 00555124 xor eax, eax
loc_00555126:
    Push(c, c.ebp);  // 00555126 push ebp
    Push(c, c.eax);  // 00555127 push eax
    Push(c, c.esi);  // 00555128 push esi
    Push(c, c.ebp);  // 00555129 push ebp
    Push(c, c.ebp);  // 0055512A push ebp
    Push(c, c.ebp);  // 0055512B push ebp
    CallAt(c, R32(0x92216Cu), 0x00555132);  // 0055512C call [0x0092216C]
    c.eax = R32(0x921E04u);  // 00555132 mov eax, [0x00921E04]
    c.esp = c.esp + 0x18u;  // 00555137 add esp, 0x18
    if (c.eax != c.ebp) {  // 0055513C jz 0x00555143
        c.eax = c.eax + 0x4u;  // 0055513E add eax, 0x04
        goto loc_00555145;  // 00555141 jmp 0x00555145
    }
    c.eax = 0u;  // 00555143 xor eax, eax
loc_00555145:
    c.esi = R32(c.eax);  // 00555145 mov esi, [eax]
    Push(c, 0xCu);  // 00555147 push 0x0C
    CallAt(c, R32(0x922928u), 0x0055514F);  // 00555149 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0055514F add esp, 0x04
    if (c.eax != c.ebp) {  // 00555154 jz 0x00555168
        W32(c.eax, 0x7F5BA0u);  // 00555156 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x53A8F0u);  // 0055515C mov dword ptr [eax+0x04], 0x53A8F0
        W32(c.eax + 0x8u, c.esi);  // 00555163 mov [eax+0x08], esi
        goto loc_0055516A;  // 00555166 jmp 0x0055516A
    }
    c.eax = 0u;  // 00555168 xor eax, eax
loc_0055516A:
    Push(c, c.ebp);  // 0055516A push ebp
    Push(c, c.eax);  // 0055516B push eax
    Push(c, c.esi);  // 0055516C push esi
    Push(c, c.ebp);  // 0055516D push ebp
    Push(c, c.ebp);  // 0055516E push ebp
    Push(c, c.ebp);  // 0055516F push ebp
    CallAt(c, R32(0x92216Cu), 0x00555176);  // 00555170 call [0x0092216C]
    c.edx = R32(0x921E04u);  // 00555176 mov edx, [0x00921E04]
    SetLow8(c.eax, uint32_t(R8(c.edx + 0x85Cu)));  // 0055517C mov al, byte ptr [edx+0x85C]
    c.esp = c.esp + 0x18u;  // 00555182 add esp, 0x18
    if ((c.eax & 0xFF) != 0) goto loc_005551A8;  // 00555187 jnz 0x005551A8
    c.esp = c.esp;  // 00555189 lea esp, [esp]
loc_00555190:
    Push(c, c.ebp);  // 00555190 push ebp
    CallAt(c, 0x0011E540, 0x00555196);  // 00555191 call 0x0011E540
    c.eax = R32(0x921E04u);  // 00555196 mov eax, [0x00921E04]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x85Cu)));  // 0055519B mov cl, byte ptr [eax+0x85C]
    c.esp = c.esp + 0x4u;  // 005551A1 add esp, 0x04
    if ((c.ecx & 0xFF) == 0) goto loc_00555190;  // 005551A6 jz 0x00555190
loc_005551A8:
    Push(c, 0x80454Cu);  // 005551A8 push 0x80454C
    c.ecx = c.esp + 0x18u;  // 005551AD lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005551B6);  // 005551B1 call 0x0011EB50
    Push(c, 0x0u);  // 005551B6 push 0x00
    Push(c, 0x0u);  // 005551B8 push 0x00
    Push(c, 0x0u);  // 005551BA push 0x00
    c.ecx = c.esp + 0x20u;  // 005551BC lea ecx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 005551C0 push 0xD786B4C
    Push(c, c.ecx);  // 005551C5 push ecx
    W32(c.esp + 0x68u, 0xDu);  // 005551C6 mov dword ptr [esp+0x68], 0x0D
    CallAt(c, R32(0x9221C4u), 0x005551D4);  // 005551CE call [0x009221C4]
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 005551D4 or ebx, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 005551D7 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 005551DA lea ecx, [esp+0x14]
    c.ebp = c.eax;  // 005551DE mov ebp, eax
    W32(c.esp + 0x54u, c.ebx);  // 005551E0 mov [esp+0x54], ebx
    CallAt(c, 0x0011D640, 0x005551E9);  // 005551E4 call 0x0011D640
    Push(c, 0x80452Cu);  // 005551E9 push 0x80452C
    c.ecx = c.esp + 0x18u;  // 005551EE lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005551F7);  // 005551F2 call 0x0011EB50
    Push(c, 0x0u);  // 005551F7 push 0x00
    Push(c, 0x0u);  // 005551F9 push 0x00
    Push(c, 0x0u);  // 005551FB push 0x00
    c.edx = c.esp + 0x20u;  // 005551FD lea edx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 00555201 push 0xD786B4C
    Push(c, c.edx);  // 00555206 push edx
    W32(c.esp + 0x68u, 0xEu);  // 00555207 mov dword ptr [esp+0x68], 0x0E
    CallAt(c, R32(0x9221C4u), 0x00555215);  // 0055520F call [0x009221C4]
    c.esi = c.eax;  // 00555215 mov esi, eax
    c.esp = c.esp + 0x14u;  // 00555217 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0055521A lea ecx, [esp+0x14]
    W32(c.esp + 0x1Cu, c.esi);  // 0055521E mov [esp+0x1C], esi
    W32(c.esp + 0x54u, c.ebx);  // 00555222 mov [esp+0x54], ebx
    CallAt(c, 0x0011D640, 0x0055522B);  // 00555226 call 0x0011D640
    c.eax = c.esp + 0x18u;  // 0055522B lea eax, [esp+0x18]
    Push(c, 0x8025C8u);  // 0055522F push 0x8025C8
    Push(c, c.eax);  // 00555234 push eax
    CallAt(c, 0x0011D890, 0x0055523A);  // 00555235 call 0x0011D890
    c.eax = R32(c.eax);  // 0055523A mov eax, [eax]
    Push(c, c.eax);  // 0055523C push eax
    Push(c, 0xE2A210CFu);  // 0055523D push 0xE2A210CF
    Push(c, c.ebp);  // 00555242 push ebp
    CallAt(c, R32(0x9221BCu), 0x00555249);  // 00555243 call [0x009221BC]
    c.ecx = c.esp + 0x2Cu;  // 00555249 lea ecx, [esp+0x2C]
    Push(c, 0x802618u);  // 0055524D push 0x802618
    Push(c, c.ecx);  // 00555252 push ecx
    CallAt(c, 0x0011D890, 0x00555258);  // 00555253 call 0x0011D890
    c.eax = R32(c.eax);  // 00555258 mov eax, [eax]
    Push(c, c.eax);  // 0055525A push eax
    Push(c, 0xE2A210CFu);  // 0055525B push 0xE2A210CF
    Push(c, c.esi);  // 00555260 push esi
    CallAt(c, R32(0x9221BCu), 0x00555267);  // 00555261 call [0x009221BC]
    c.eax = R32(0x921E04u);  // 00555267 mov eax, [0x00921E04]
    c.esi = R32(c.eax + 0x924u);  // 0055526C mov esi, [eax+0x924]
    Push(c, 0x10u);  // 00555272 push 0x10
    c.edi = c.eax + 0x7F8u;  // 00555274 lea edi, [eax+0x7F8]
    CallAt(c, R32(0x922928u), 0x00555280);  // 0055527A call [0x00922928]
    c.esp = c.esp + 0x2Cu;  // 00555280 add esp, 0x2C
    if (c.eax != 0) {  // 00555285 jz 0x0055529E
        W32(c.eax, 0x7F4A28u);  // 00555287 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x536C30u);  // 0055528D mov dword ptr [eax+0x04], 0x536C30
        W32(c.eax + 0x8u, c.esi);  // 00555294 mov [eax+0x08], esi
        c.edx = R32(c.edi);  // 00555297 mov edx, [edi]
        W32(c.eax + 0xCu, c.edx);  // 00555299 mov [eax+0x0C], edx
        goto loc_005552A0;  // 0055529C jmp 0x005552A0
    }
    c.eax = 0u;  // 0055529E xor eax, eax
loc_005552A0:
    Push(c, 0x0u);  // 005552A0 push 0x00
    Push(c, c.eax);  // 005552A2 push eax
    Push(c, c.esi);  // 005552A3 push esi
    Push(c, 0x0u);  // 005552A4 push 0x00
    Push(c, 0x0u);  // 005552A6 push 0x00
    Push(c, 0x0u);  // 005552A8 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005552B0);  // 005552AA call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005552B0 add esp, 0x18
    Push(c, 0x804514u);  // 005552B3 push 0x804514
    c.ecx = c.esp + 0x18u;  // 005552B8 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005552C1);  // 005552BC call 0x0011EB50
    Push(c, 0x0u);  // 005552C1 push 0x00
    Push(c, 0x0u);  // 005552C3 push 0x00
    Push(c, 0x0u);  // 005552C5 push 0x00
    c.eax = c.esp + 0x20u;  // 005552C7 lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 005552CB push 0xD786B4C
    Push(c, c.eax);  // 005552D0 push eax
    W32(c.esp + 0x68u, 0xFu);  // 005552D1 mov dword ptr [esp+0x68], 0x0F
    CallAt(c, R32(0x9221C4u), 0x005552DF);  // 005552D9 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005552DF add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 005552E2 lea ecx, [esp+0x14]
    c.esi = c.eax;  // 005552E6 mov esi, eax
    W32(c.esp + 0x54u, c.ebx);  // 005552E8 mov [esp+0x54], ebx
    CallAt(c, 0x0011D640, 0x005552F1);  // 005552EC call 0x0011D640
    Push(c, c.ecx);  // 005552F1 push ecx
    c.eax = c.esp;  // 005552F2 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005552F4 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 005552F8 mov [eax], esi
    CallAt(c, 0x0019B830, 0x005552FF);  // 005552FA call 0x0019B830
    c.ecx = R32(0x921E04u);  // 005552FF mov ecx, [0x00921E04]
    W8(c.ecx + 0x98Cu, uint8_t(0x0u));  // 00555305 mov byte ptr [ecx+0x98C], 0x00
    c.edx = R32(0x921E04u);  // 0055530C mov edx, [0x00921E04]
    W8(c.edx + 0x864u, uint8_t(0x0u));  // 00555312 mov byte ptr [edx+0x864], 0x00
    c.eax = R32(0x921E04u);  // 00555319 mov eax, [0x00921E04]
    c.esp = c.esp + 0x4u;  // 0055531E add esp, 0x04
    if (c.eax != 0) {  // 00555323 jz 0x0055532A
        c.eax = c.eax + 0x4u;  // 00555325 add eax, 0x04
        goto loc_0055532C;  // 00555328 jmp 0x0055532C
    }
    c.eax = 0u;  // 0055532A xor eax, eax
loc_0055532C:
    c.eax = R32(c.eax);  // 0055532C mov eax, [eax]
    Push(c, 0xBD5D9742u);  // 0055532E push 0xBD5D9742
    Push(c, c.eax);  // 00555333 push eax
    CallAt(c, R32(0x9221A4u), 0x0055533A);  // 00555334 call [0x009221A4]
    c.eax = R32(0x921E04u);  // 0055533A mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x924u);  // 0055533F mov ecx, [eax+0x924]
    Push(c, 0x3E8u);  // 00555345 push 0x3E8
    Push(c, c.ecx);  // 0055534A push ecx
    CallAt(c, R32(0x922B94u), 0x00555351);  // 0055534B call [0x00922B94]
    c.edx = R32(0x921E04u);  // 00555351 mov edx, [0x00921E04]
    W8(c.edx + 0x83Du, uint8_t(0x0u));  // 00555357 mov byte ptr [edx+0x83D], 0x00
    c.eax = R32(0x921E04u);  // 0055535E mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x890u);  // 00555363 mov ecx, [eax+0x890]
    Push(c, c.ecx);  // 00555369 push ecx
    CallAt(c, R32(0x922214u), 0x00555370);  // 0055536A call [0x00922214]
    c.esp = c.esp + 0x14u;  // 00555370 add esp, 0x14
    if (c.eax == 0) goto loc_00555870;  // 00555375 jz 0x00555870
    c.edx = R32(0x921E04u);  // 0055537B mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x848u);  // 00555381 mov eax, [edx+0x848]
    Push(c, c.eax);  // 00555387 push eax
    CallAt(c, R32(0x922214u), 0x0055538E);  // 00555388 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0055538E add esp, 0x04
    if (c.eax == 0) goto loc_00555870;  // 00555393 jz 0x00555870
    c.ecx = R32(0x921E04u);  // 00555399 mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x934u);  // 0055539F mov edx, [ecx+0x934]
    Push(c, c.edx);  // 005553A5 push edx
    CallAt(c, R32(0x922214u), 0x005553AC);  // 005553A6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 005553AC add esp, 0x04
    if (c.eax == 0) goto loc_00555870;  // 005553B1 jz 0x00555870
    c.eax = R32(0x921E04u);  // 005553B7 mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x860u);  // 005553BC mov ecx, [eax+0x860]
    Push(c, c.ecx);  // 005553C2 push ecx
    CallAt(c, R32(0x922214u), 0x005553C9);  // 005553C3 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 005553C9 add esp, 0x04
    if (c.eax == 0) goto loc_00555870;  // 005553CE jz 0x00555870
    Push(c, 0x7F96D8u);  // 005553D4 push 0x7F96D8
    c.ecx = c.esp + 0x18u;  // 005553D9 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005553E2);  // 005553DD call 0x0011EB50
    c.ecx = R32(0x921E04u);  // 005553E2 mov ecx, [0x00921E04]
    c.edx = c.esp + 0x14u;  // 005553E8 lea edx, [esp+0x14]
    Push(c, c.edx);  // 005553EC push edx
    c.ecx = c.ecx + 0x890u;  // 005553ED add ecx, 0x890
    W32(c.esp + 0x58u, 0x10u);  // 005553F3 mov dword ptr [esp+0x58], 0x10
    CallAt(c, 0x0011A140, 0x00555400);  // 005553FB call 0x0011A140
    c.ecx = c.esp + 0x14u;  // 00555400 lea ecx, [esp+0x14]
    W32(c.esp + 0x54u, c.ebx);  // 00555404 mov [esp+0x54], ebx
    CallAt(c, 0x0011D640, 0x0055540D);  // 00555408 call 0x0011D640
    Push(c, 0x7F6024u);  // 0055540D push 0x7F6024
    c.ecx = c.esp + 0x18u;  // 00555412 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0055541B);  // 00555416 call 0x0011EB50
    c.ecx = R32(0x921E04u);  // 0055541B mov ecx, [0x00921E04]
    c.eax = c.esp + 0x14u;  // 00555421 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00555425 push eax
    c.ecx = c.ecx + 0x848u;  // 00555426 add ecx, 0x848
    W32(c.esp + 0x58u, 0x11u);  // 0055542C mov dword ptr [esp+0x58], 0x11
    CallAt(c, 0x0011A140, 0x00555439);  // 00555434 call 0x0011A140
    c.ecx = c.esp + 0x14u;  // 00555439 lea ecx, [esp+0x14]
    W32(c.esp + 0x54u, c.ebx);  // 0055543D mov [esp+0x54], ebx
    CallAt(c, 0x0011D640, 0x00555446);  // 00555441 call 0x0011D640
    Push(c, 0x7F96C0u);  // 00555446 push 0x7F96C0
    c.ecx = c.esp + 0x18u;  // 0055544B lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00555454);  // 0055544F call 0x0011EB50
    c.ecx = c.esp + 0x14u;  // 00555454 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00555458 push ecx
    c.ecx = R32(0x921E04u);  // 00555459 mov ecx, [0x00921E04]
    c.ecx = c.ecx + 0x934u;  // 0055545F add ecx, 0x934
    W32(c.esp + 0x58u, 0x12u);  // 00555465 mov dword ptr [esp+0x58], 0x12
    CallAt(c, 0x0011A140, 0x00555472);  // 0055546D call 0x0011A140
    c.ecx = c.esp + 0x14u;  // 00555472 lea ecx, [esp+0x14]
    W32(c.esp + 0x54u, c.ebx);  // 00555476 mov [esp+0x54], ebx
    CallAt(c, 0x0011D640, 0x0055547F);  // 0055547A call 0x0011D640
    Push(c, 0x7F602Cu);  // 0055547F push 0x7F602C
    c.ecx = c.esp + 0x18u;  // 00555484 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0055548D);  // 00555488 call 0x0011EB50
    c.ecx = R32(0x921E04u);  // 0055548D mov ecx, [0x00921E04]
    c.edx = c.esp + 0x14u;  // 00555493 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00555497 push edx
    c.ecx = c.ecx + 0x860u;  // 00555498 add ecx, 0x860
    W32(c.esp + 0x58u, 0x13u);  // 0055549E mov dword ptr [esp+0x58], 0x13
    CallAt(c, 0x0011A140, 0x005554AB);  // 005554A6 call 0x0011A140
    c.ecx = c.esp + 0x14u;  // 005554AB lea ecx, [esp+0x14]
    W32(c.esp + 0x54u, c.ebx);  // 005554AF mov [esp+0x54], ebx
    CallAt(c, 0x0011D640, 0x005554B8);  // 005554B3 call 0x0011D640
    Push(c, 0x7F5BF8u);  // 005554B8 push 0x7F5BF8
    Push(c, c.ecx);  // 005554BD push ecx
    c.ecx = R32(0x921E04u);  // 005554BE mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x890u);  // 005554C4 mov edx, [ecx+0x890]
    c.eax = c.esp;  // 005554CA mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 005554CC mov [esp+0x20], esp
    W32(c.eax, c.edx);  // 005554D0 mov [eax], edx
    CallAt(c, 0x005375D0, 0x005554D7);  // 005554D2 call 0x005375D0
    c.esp = c.esp + 0x4u;  // 005554D7 add esp, 0x04
    c.ecx = c.eax;  // 005554DA mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005554E1);  // 005554DC call 0x0011DD20
    Push(c, 0x7F5BE8u);  // 005554E1 push 0x7F5BE8
    Push(c, c.ecx);  // 005554E6 push ecx
    c.ecx = R32(0x921E04u);  // 005554E7 mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x848u);  // 005554ED mov edx, [ecx+0x848]
    c.eax = c.esp;  // 005554F3 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 005554F5 mov [esp+0x20], esp
    W32(c.eax, c.edx);  // 005554F9 mov [eax], edx
    CallAt(c, 0x005375D0, 0x00555500);  // 005554FB call 0x005375D0
    c.esp = c.esp + 0x4u;  // 00555500 add esp, 0x04
    c.ecx = c.eax;  // 00555503 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0055550A);  // 00555505 call 0x0011DD20
    Push(c, 0x7FC094u);  // 0055550A push 0x7FC094
    Push(c, c.ecx);  // 0055550F push ecx
    c.ecx = R32(0x921E04u);  // 00555510 mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x934u);  // 00555516 mov edx, [ecx+0x934]
    c.eax = c.esp;  // 0055551C mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0055551E mov [esp+0x20], esp
    W32(c.eax, c.edx);  // 00555522 mov [eax], edx
    CallAt(c, 0x005375D0, 0x00555529);  // 00555524 call 0x005375D0
    c.esp = c.esp + 0x4u;  // 00555529 add esp, 0x04
    c.ecx = c.eax;  // 0055552C mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00555533);  // 0055552E call 0x0011DD20
    Push(c, 0x7FC0BCu);  // 00555533 push 0x7FC0BC
    Push(c, c.ecx);  // 00555538 push ecx
    c.ecx = R32(0x921E04u);  // 00555539 mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x860u);  // 0055553F mov edx, [ecx+0x860]
    c.eax = c.esp;  // 00555545 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00555547 mov [esp+0x20], esp
    W32(c.eax, c.edx);  // 0055554B mov [eax], edx
    CallAt(c, 0x005375D0, 0x00555552);  // 0055554D call 0x005375D0
    c.esp = c.esp + 0x4u;  // 00555552 add esp, 0x04
    c.ecx = c.eax;  // 00555555 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0055555C);  // 00555557 call 0x0011DD20
    c.eax = R32(0x921E04u);  // 0055555C mov eax, [0x00921E04]
    if (c.eax != 0) {  // 00555563 jz 0x0055556A
        c.eax = c.eax + 0x4u;  // 00555565 add eax, 0x04
        goto loc_0055556C;  // 00555568 jmp 0x0055556C
    }
    c.eax = 0u;  // 0055556A xor eax, eax
loc_0055556C:
    c.eax = R32(c.eax);  // 0055556C mov eax, [eax]
    Push(c, 0x8A544F50u);  // 0055556E push 0x8A544F50
    Push(c, c.eax);  // 00555573 push eax
    CallAt(c, R32(0x9221A4u), 0x0055557A);  // 00555574 call [0x009221A4]
    c.eax = R32(0x921E04u);  // 0055557A mov eax, [0x00921E04]
    c.eax = R32(c.eax + 0x890u);  // 0055557F mov eax, [eax+0x890]
    c.edi = 0u;  // 00555585 xor edi, edi
    Push(c, c.edi);  // 00555587 push edi
    Push(c, 0x1u);  // 00555588 push 0x01
    Push(c, 0x1u);  // 0055558A push 0x01
    Push(c, c.eax);  // 0055558C push eax
    CallAt(c, R32(0x9223A0u), 0x00555593);  // 0055558D call [0x009223A0]
    c.ecx = R32(0x921E04u);  // 00555593 mov ecx, [0x00921E04]
    c.eax = R32(c.ecx + 0x848u);  // 00555599 mov eax, [ecx+0x848]
    Push(c, c.edi);  // 0055559F push edi
    Push(c, 0x1u);  // 005555A0 push 0x01
    Push(c, 0x1u);  // 005555A2 push 0x01
    Push(c, c.eax);  // 005555A4 push eax
    CallAt(c, R32(0x9223A0u), 0x005555AB);  // 005555A5 call [0x009223A0]
    c.edx = R32(0x921E04u);  // 005555AB mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x934u);  // 005555B1 mov eax, [edx+0x934]
    Push(c, c.edi);  // 005555B7 push edi
    Push(c, 0x1u);  // 005555B8 push 0x01
    Push(c, 0x1u);  // 005555BA push 0x01
    Push(c, c.eax);  // 005555BC push eax
    CallAt(c, R32(0x9223A0u), 0x005555C3);  // 005555BD call [0x009223A0]
    c.eax = R32(0x921E04u);  // 005555C3 mov eax, [0x00921E04]
    c.eax = R32(c.eax + 0x860u);  // 005555C8 mov eax, [eax+0x860]
    Push(c, c.edi);  // 005555CE push edi
    Push(c, 0x1u);  // 005555CF push 0x01
    Push(c, 0x1u);  // 005555D1 push 0x01
    Push(c, c.eax);  // 005555D3 push eax
    CallAt(c, R32(0x9223A0u), 0x005555DA);  // 005555D4 call [0x009223A0]
    c.ecx = R32(0x921E04u);  // 005555DA mov ecx, [0x00921E04]
    W32(c.ecx + 0x988u, c.edi);  // 005555E0 mov [ecx+0x988], edi
    c.edx = R32(0x921E04u);  // 005555E6 mov edx, [0x00921E04]
    c.esp = c.esp + 0x48u;  // 005555EC add esp, 0x48
    Push(c, 0x82DDA8u);  // 005555EF push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 005555F4 lea ecx, [esp+0x1C]
    W32(c.edx + 0x8A0u, c.edi);  // 005555F8 mov [edx+0x8A0], edi
    CallAt(c, 0x0011EB50, 0x00555603);  // 005555FE call 0x0011EB50
    Push(c, 0x802CE8u);  // 00555603 push 0x802CE8
    c.ecx = c.esp + 0x18u;  // 00555608 lea ecx, [esp+0x18]
    W32(c.esp + 0x58u, 0x14u);  // 0055560C mov dword ptr [esp+0x58], 0x14
    CallAt(c, 0x0011EB50, 0x00555619);  // 00555614 call 0x0011EB50
    Push(c, c.ecx);  // 00555619 push ecx
    c.eax = c.esp;  // 0055561A mov eax, esp
    W32(c.eax, 0x5u);  // 0055561C mov dword ptr [eax], 0x05
    W32(c.esp + 0x24u, c.esp);  // 00555622 mov [esp+0x24], esp
    c.eax = c.esp + 0x1Cu;  // 00555626 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0055562A push eax
    c.ecx = c.esp + 0x1Cu;  // 0055562B lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0055562F push ecx
    c.edx = c.esp + 0x30u;  // 00555630 lea edx, [esp+0x30]
    Push(c, c.edx);  // 00555634 push edx
    W8(c.esp + 0x64u, uint8_t(0x15u));  // 00555635 mov byte ptr [esp+0x64], 0x15
    CallAt(c, 0x0011A310, 0x0055563F);  // 0055563A call 0x0011A310
    c.eax = R32(c.eax);  // 0055563F mov eax, [eax]
    c.esp = c.esp + 0xCu;  // 00555641 add esp, 0x0C
    Push(c, c.eax);  // 00555644 push eax
    Push(c, c.ecx);  // 00555645 push ecx
    c.ecx = R32(0x921E04u);  // 00555646 mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x848u);  // 0055564C mov edx, [ecx+0x848]
    c.eax = c.esp;  // 00555652 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00555654 mov [esp+0x2C], esp
    W32(c.eax, c.edx);  // 00555658 mov [eax], edx
    CallAt(c, 0x005543F0, 0x0055565F);  // 0055565A call 0x005543F0
    c.esp = c.esp + 0xCu;  // 0055565F add esp, 0x0C
    c.ecx = c.esp + 0x14u;  // 00555662 lea ecx, [esp+0x14]
    W8(c.esp + 0x54u, uint8_t(0x14u));  // 00555666 mov byte ptr [esp+0x54], 0x14
    CallAt(c, 0x0011D640, 0x00555670);  // 0055566B call 0x0011D640
    c.edi = c.edi | 0xFFFFFFFFu;  // 00555670 or edi, 0xFFFFFFFF
    c.ecx = c.esp + 0x18u;  // 00555673 lea ecx, [esp+0x18]
    W32(c.esp + 0x54u, c.edi);  // 00555677 mov [esp+0x54], edi
    CallAt(c, 0x0011D640, 0x00555680);  // 0055567B call 0x0011D640
    Push(c, 0x82DDA8u);  // 00555680 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 00555685 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0055568E);  // 00555689 call 0x0011EB50
    c.ebx = 0x16u;  // 0055568E mov ebx, 0x16
    Push(c, 0x802D00u);  // 00555693 push 0x802D00
    c.ecx = c.esp + 0x1Cu;  // 00555698 lea ecx, [esp+0x1C]
    W32(c.esp + 0x58u, c.ebx);  // 0055569C mov [esp+0x58], ebx
    CallAt(c, 0x0011EB50, 0x005556A5);  // 005556A0 call 0x0011EB50
    Push(c, c.ecx);  // 005556A5 push ecx
    c.eax = c.esp;  // 005556A6 mov eax, esp
    W32(c.eax, 0x4u);  // 005556A8 mov dword ptr [eax], 0x04
    W32(c.esp + 0x28u, c.esp);  // 005556AE mov [esp+0x28], esp
    c.eax = c.esp + 0x18u;  // 005556B2 lea eax, [esp+0x18]
    Push(c, c.eax);  // 005556B6 push eax
    c.ecx = c.esp + 0x20u;  // 005556B7 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 005556BB push ecx
    c.edx = c.esp + 0x2Cu;  // 005556BC lea edx, [esp+0x2C]
    Push(c, c.edx);  // 005556C0 push edx
    W8(c.esp + 0x64u, uint8_t(0x17u));  // 005556C1 mov byte ptr [esp+0x64], 0x17
    CallAt(c, 0x0011A310, 0x005556CB);  // 005556C6 call 0x0011A310
    c.eax = R32(c.eax);  // 005556CB mov eax, [eax]
    c.esp = c.esp + 0xCu;  // 005556CD add esp, 0x0C
    Push(c, c.eax);  // 005556D0 push eax
    Push(c, c.ecx);  // 005556D1 push ecx
    c.ecx = R32(0x921E04u);  // 005556D2 mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x890u);  // 005556D8 mov edx, [ecx+0x890]
    c.eax = c.esp;  // 005556DE mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 005556E0 mov [esp+0x30], esp
    W32(c.eax, c.edx);  // 005556E4 mov [eax], edx
    CallAt(c, 0x005543F0, 0x005556EB);  // 005556E6 call 0x005543F0
    c.esp = c.esp + 0xCu;  // 005556EB add esp, 0x0C
    c.ecx = c.esp + 0x18u;  // 005556EE lea ecx, [esp+0x18]
    W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 005556F2 mov byte ptr [esp+0x54], bl
    CallAt(c, 0x0011D640, 0x005556FB);  // 005556F6 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 005556FB lea ecx, [esp+0x14]
    W32(c.esp + 0x54u, c.edi);  // 005556FF mov [esp+0x54], edi
    CallAt(c, 0x0011D640, 0x00555708);  // 00555703 call 0x0011D640
    c.eax = R32(0x921E04u);  // 00555708 mov eax, [0x00921E04]
    if (c.eax != 0) {  // 0055570F jz 0x00555716
        c.ecx = c.eax + 0x4u;  // 00555711 lea ecx, [eax+0x04]
        goto loc_00555718;  // 00555714 jmp 0x00555718
    }
    c.ecx = 0u;  // 00555716 xor ecx, ecx
loc_00555718:
    LoadSS(c, 0, R32(0x83EB20u));  // 00555718 movss xmm0, dword ptr [0x0083EB20]
    c.edx = c.esp + 0x18u;  // 00555720 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00555724 push edx
    c.edx = c.esp + 0x18u;  // 00555725 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00555729 push edx
    c.eax = c.eax + 0x8C0u;  // 0055572A add eax, 0x8C0
    Push(c, c.eax);  // 0055572F push eax
    Push(c, c.ecx);  // 00555730 push ecx
    c.ecx = R32(c.ecx);  // 00555731 mov ecx, [ecx]
    c.eax = c.esp;  // 00555733 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 00555735 mov [esp+0x34], esp
    Push(c, 0x53C8F0u);  // 00555739 push 0x53C8F0
    Push(c, 0x0u);  // 0055573E push 0x00
    Push(c, 0x0u);  // 00555740 push 0x00
    Push(c, 0x0u);  // 00555742 push 0x00
    Push(c, 0x0u);  // 00555744 push 0x00
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00555746 movss [esp+0x3C], xmm0
    W32(c.esp + 0x38u, 0x3u);  // 0055574C mov dword ptr [esp+0x38], 0x03
    W32(c.eax, c.ecx);  // 00555754 mov [eax], ecx
    CallAt(c, 0x005653A0, 0x0055575B);  // 00555756 call 0x005653A0
    c.esp = c.esp + 0x24u;  // 0055575B add esp, 0x24
    Push(c, 0x82DDA8u);  // 0055575E push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 00555763 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0055576C);  // 00555767 call 0x0011EB50
    Push(c, 0x802CD0u);  // 0055576C push 0x802CD0
    c.ecx = c.esp + 0x1Cu;  // 00555771 lea ecx, [esp+0x1C]
    W32(c.esp + 0x58u, 0x18u);  // 00555775 mov dword ptr [esp+0x58], 0x18
    CallAt(c, 0x0011EB50, 0x00555782);  // 0055577D call 0x0011EB50
    Push(c, c.ecx);  // 00555782 push ecx
    c.eax = c.esp;  // 00555783 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00555785 mov [esp+0x28], esp
    c.edx = c.esp + 0x18u;  // 00555789 lea edx, [esp+0x18]
    W32(c.eax, 0x3u);  // 0055578D mov dword ptr [eax], 0x03
    Push(c, c.edx);  // 00555793 push edx
    c.eax = c.esp + 0x20u;  // 00555794 lea eax, [esp+0x20]
    Push(c, c.eax);  // 00555798 push eax
    c.ecx = c.esp + 0x2Cu;  // 00555799 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0055579D push ecx
    W8(c.esp + 0x64u, uint8_t(0x19u));  // 0055579E mov byte ptr [esp+0x64], 0x19
    CallAt(c, 0x0011A310, 0x005557A8);  // 005557A3 call 0x0011A310
    c.edx = R32(c.eax);  // 005557A8 mov edx, [eax]
    c.esp = c.esp + 0xCu;  // 005557AA add esp, 0x0C
    Push(c, c.edx);  // 005557AD push edx
    Push(c, c.ecx);  // 005557AE push ecx
    c.ecx = R32(0x921E04u);  // 005557AF mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x934u);  // 005557B5 mov edx, [ecx+0x934]
    c.eax = c.esp;  // 005557BB mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 005557BD mov [esp+0x30], esp
    W32(c.eax, c.edx);  // 005557C1 mov [eax], edx
    CallAt(c, 0x005543F0, 0x005557C8);  // 005557C3 call 0x005543F0
    c.esp = c.esp + 0xCu;  // 005557C8 add esp, 0x0C
    c.ecx = c.esp + 0x18u;  // 005557CB lea ecx, [esp+0x18]
    W8(c.esp + 0x54u, uint8_t(0x18u));  // 005557CF mov byte ptr [esp+0x54], 0x18
    CallAt(c, 0x0011D640, 0x005557D9);  // 005557D4 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 005557D9 lea ecx, [esp+0x14]
    W32(c.esp + 0x54u, c.edi);  // 005557DD mov [esp+0x54], edi
    CallAt(c, 0x0011D640, 0x005557E6);  // 005557E1 call 0x0011D640
    Push(c, 0x82DDA8u);  // 005557E6 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 005557EB lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005557F4);  // 005557EF call 0x0011EB50
    c.ebx = 0x1Au;  // 005557F4 mov ebx, 0x1A
    Push(c, 0x802CB4u);  // 005557F9 push 0x802CB4
    c.ecx = c.esp + 0x1Cu;  // 005557FE lea ecx, [esp+0x1C]
    W32(c.esp + 0x58u, c.ebx);  // 00555802 mov [esp+0x58], ebx
    CallAt(c, 0x0011EB50, 0x0055580B);  // 00555806 call 0x0011EB50
    Push(c, c.ecx);  // 0055580B push ecx
    c.eax = c.esp;  // 0055580C mov eax, esp
    W32(c.eax, 0x1u);  // 0055580E mov dword ptr [eax], 0x01
    W32(c.esp + 0x28u, c.esp);  // 00555814 mov [esp+0x28], esp
    c.eax = c.esp + 0x18u;  // 00555818 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0055581C push eax
    c.ecx = c.esp + 0x20u;  // 0055581D lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00555821 push ecx
    c.edx = c.esp + 0x2Cu;  // 00555822 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 00555826 push edx
    W8(c.esp + 0x64u, uint8_t(0x1Bu));  // 00555827 mov byte ptr [esp+0x64], 0x1B
    CallAt(c, 0x0011A310, 0x00555831);  // 0055582C call 0x0011A310
    c.eax = R32(c.eax);  // 00555831 mov eax, [eax]
    c.esp = c.esp + 0xCu;  // 00555833 add esp, 0x0C
    Push(c, c.eax);  // 00555836 push eax
    Push(c, c.ecx);  // 00555837 push ecx
    c.ecx = R32(0x921E04u);  // 00555838 mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x860u);  // 0055583E mov edx, [ecx+0x860]
    c.eax = c.esp;  // 00555844 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 00555846 mov [esp+0x30], esp
    W32(c.eax, c.edx);  // 0055584A mov [eax], edx
    CallAt(c, 0x005543F0, 0x00555851);  // 0055584C call 0x005543F0
    c.esp = c.esp + 0xCu;  // 00555851 add esp, 0x0C
    c.ecx = c.esp + 0x18u;  // 00555854 lea ecx, [esp+0x18]
    W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 00555858 mov byte ptr [esp+0x54], bl
    CallAt(c, 0x0011D640, 0x00555861);  // 0055585C call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00555861 lea ecx, [esp+0x14]
    W32(c.esp + 0x54u, c.edi);  // 00555865 mov [esp+0x54], edi
    CallAt(c, 0x0011D640, 0x0055586E);  // 00555869 call 0x0011D640
    goto loc_0055589E;  // 0055586E jmp 0x0055589E
loc_00555870:
    c.eax = R32(0x921E04u);  // 00555870 mov eax, [0x00921E04]
    W8(c.eax + 0x83Du, uint8_t(0x1u));  // 00555875 mov byte ptr [eax+0x83D], 0x01
    c.ecx = R32(0x921E04u);  // 0055587C mov ecx, [0x00921E04]
    c.eax = 0x4u;  // 00555882 mov eax, 0x04
    W32(c.ecx + 0x988u, c.eax);  // 00555887 mov [ecx+0x988], eax
    c.edx = R32(0x921E04u);  // 0055588D mov edx, [0x00921E04]
    W32(c.edx + 0x8A0u, c.eax);  // 00555893 mov [edx+0x8A0], eax
    CallAt(c, 0x0054BAC0, 0x0055589E);  // 00555899 call 0x0054BAC0
loc_0055589E:
    c.eax = R32(0x921E04u);  // 0055589E mov eax, [0x00921E04]
    c.eax = R32(c.eax + 0x988u);  // 005558A3 mov eax, [eax+0x988]
    c.ecx = 0u;  // 005558A9 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0x4u)) ? 1u : 0u);  // 005558AE setl cl
    c.eax = c.ecx;  // 005558B1 mov eax, ecx
    if (c.eax == 0) goto loc_005558E7;  // 005558B5 jz 0x005558E7
    goto loc_005558C0;  // 005558B7 jmp 0x005558C0
loc_005558C0:
    Push(c, 0x3DCCCCCDu);  // 005558C0 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x005558CA);  // 005558C5 call 0x0011E4F0
    c.edx = R32(0x921E04u);  // 005558CA mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x988u);  // 005558D0 mov eax, [edx+0x988]
    c.ecx = 0u;  // 005558D6 xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 005558D8 add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0x4u)) ? 1u : 0u);  // 005558DE setl cl
    c.eax = c.ecx;  // 005558E1 mov eax, ecx
    if (c.eax != 0) goto loc_005558C0;  // 005558E5 jnz 0x005558C0
loc_005558E7:
    Push(c, c.ecx);  // 005558E7 push ecx
    c.eax = c.esp;  // 005558E8 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 005558EA mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 005558EE mov [eax], esi
    CallAt(c, 0x0019B940, 0x005558F5);  // 005558F0 call 0x0019B940
    Push(c, 0x2250C328u);  // 005558F5 push 0x2250C328
    Push(c, c.esi);  // 005558FA push esi
    CallAt(c, R32(0x9225C0u), 0x00555901);  // 005558FB call [0x009225C0]
    c.esp = c.esp + 0xCu;  // 00555901 add esp, 0x0C
    c.eax = 0xE2A210CFu;  // 00555904 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 00555909 push eax
    Push(c, c.ecx);  // 0055590A push ecx
    c.eax = c.esp;  // 0055590B mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0055590D mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 00555911 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00555918);  // 00555913 call 0x0011E570
    c.edx = R32(0x921E04u);  // 00555918 mov edx, [0x00921E04]
    W8(c.edx + 0x98Cu, uint8_t(0x1u));  // 0055591E mov byte ptr [edx+0x98C], 0x01
    CallAt(c, 0x00545720, 0x0055592A);  // 00555925 call 0x00545720
    Push(c, c.esi);  // 0055592A push esi
    CallAt(c, R32(0x922540u), 0x00555931);  // 0055592B call [0x00922540]
    c.eax = c.esp + 0x30u;  // 00555931 lea eax, [esp+0x30]
    Push(c, 0x8025C8u);  // 00555935 push 0x8025C8
    Push(c, c.eax);  // 0055593A push eax
    CallAt(c, 0x0011D890, 0x00555940);  // 0055593B call 0x0011D890
    c.eax = R32(c.eax);  // 00555940 mov eax, [eax]
    Push(c, c.eax);  // 00555942 push eax
    Push(c, 0xE2A210CFu);  // 00555943 push 0xE2A210CF
    Push(c, c.ebp);  // 00555948 push ebp
    CallAt(c, R32(0x9221C0u), 0x0055594F);  // 00555949 call [0x009221C0]
    c.ecx = c.esp + 0x44u;  // 0055594F lea ecx, [esp+0x44]
    Push(c, 0x802618u);  // 00555953 push 0x802618
    Push(c, c.ecx);  // 00555958 push ecx
    CallAt(c, 0x0011D890, 0x0055595E);  // 00555959 call 0x0011D890
    c.eax = R32(c.eax);  // 0055595E mov eax, [eax]
    c.edx = R32(c.esp + 0x44u);  // 00555960 mov edx, [esp+0x44]
    Push(c, c.eax);  // 00555964 push eax
    Push(c, 0xE2A210CFu);  // 00555965 push 0xE2A210CF
    Push(c, c.edx);  // 0055596A push edx
    CallAt(c, R32(0x9221C0u), 0x00555971);  // 0055596B call [0x009221C0]
    c.esp = c.esp + 0x34u;  // 00555971 add esp, 0x34
    Push(c, 0x83AB88u);  // 00555974 push 0x83AB88
    c.ecx = c.esp + 0x1Cu;  // 00555979 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00555982);  // 0055597D call 0x0011EB50
    c.eax = R32(0x921E18u);  // 00555982 mov eax, [0x00921E18]
    Push(c, c.eax);  // 00555987 push eax
    c.ecx = c.esp + 0x44u;  // 00555988 lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 0055598C push ecx
    W32(c.esp + 0x5Cu, 0x1Cu);  // 0055598D mov dword ptr [esp+0x5C], 0x1C
    CallAt(c, R32(0x922B20u), 0x0055599B);  // 00555995 call [0x00922B20]
    c.edx = R32(c.eax);  // 0055599B mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0055599D mov ecx, [eax+0x04]
    W32(c.esp + 0x30u, c.edx);  // 005559A0 mov [esp+0x30], edx
    c.edx = R32(c.eax + 0x8u);  // 005559A4 mov edx, [eax+0x08]
    LoadSS(c, 2, R32(c.esp + 0x30u));  // 005559A7 movss xmm2, dword ptr [esp+0x30]
    W32(c.esp + 0x34u, c.ecx);  // 005559AD mov [esp+0x34], ecx
    LoadSS(c, 1, R32(c.esp + 0x34u));  // 005559B1 movss xmm1, dword ptr [esp+0x34]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(0x7E5BF0u));  // 005559B7 addss xmm1, [0x007E5BF0]
    Push(c, 0x0u);  // 005559BF push 0x00
    c.eax = c.esp + 0x40u;  // 005559C1 lea eax, [esp+0x40]
    W32(c.esp + 0x3Cu, c.edx);  // 005559C5 mov [esp+0x3C], edx
    LoadSS(c, 0, R32(c.esp + 0x3Cu));  // 005559C9 movss xmm0, dword ptr [esp+0x3C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EB3Cu));  // 005559CF addss xmm0, [0x0083EB3C]
    Push(c, c.eax);  // 005559D7 push eax
    c.ecx = c.esp + 0x28u;  // 005559D8 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 005559DC push ecx
    W32(c.esp + 0x48u, c.xmm[2].u[0]);  // 005559DD movss [esp+0x48], xmm2
    W32(c.esp + 0x4Cu, c.xmm[1].u[0]);  // 005559E3 movss [esp+0x4C], xmm1
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 005559E9 movss [esp+0x50], xmm0
    CallAt(c, R32(0x9222F0u), 0x005559F5);  // 005559EF call [0x009222F0]
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 005559F5 or ebx, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 005559F8 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 005559FB lea ecx, [esp+0x18]
    c.esi = c.eax;  // 005559FF mov esi, eax
    W32(c.esp + 0x54u, c.ebx);  // 00555A01 mov [esp+0x54], ebx
    CallAt(c, 0x0011D640, 0x00555A0A);  // 00555A05 call 0x0011D640
    Push(c, 0x83AB88u);  // 00555A0A push 0x83AB88
    c.ecx = c.esp + 0x1Cu;  // 00555A0F lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00555A18);  // 00555A13 call 0x0011EB50
    c.edx = R32(0x921E18u);  // 00555A18 mov edx, [0x00921E18]
    Push(c, c.edx);  // 00555A1E push edx
    c.eax = c.esp + 0x44u;  // 00555A1F lea eax, [esp+0x44]
    Push(c, c.eax);  // 00555A23 push eax
    W32(c.esp + 0x5Cu, 0x1Du);  // 00555A24 mov dword ptr [esp+0x5C], 0x1D
    CallAt(c, R32(0x922B20u), 0x00555A32);  // 00555A2C call [0x00922B20]
    c.ecx = R32(c.eax);  // 00555A32 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00555A34 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00555A37 mov eax, [eax+0x08]
    W32(c.esp + 0x30u, c.ecx);  // 00555A3A mov [esp+0x30], ecx
    LoadSS(c, 2, R32(c.esp + 0x30u));  // 00555A3E movss xmm2, dword ptr [esp+0x30]
    W32(c.esp + 0x34u, c.edx);  // 00555A44 mov [esp+0x34], edx
    LoadSS(c, 1, R32(c.esp + 0x34u));  // 00555A48 movss xmm1, dword ptr [esp+0x34]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(0x7E5BF0u);  // 00555A4E subss xmm1, [0x007E5BF0]
    Push(c, 0x0u);  // 00555A56 push 0x00
    c.ecx = c.esp + 0x40u;  // 00555A58 lea ecx, [esp+0x40]
    W32(c.esp + 0x3Cu, c.eax);  // 00555A5C mov [esp+0x3C], eax
    LoadSS(c, 0, R32(c.esp + 0x3Cu));  // 00555A60 movss xmm0, dword ptr [esp+0x3C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EB3Cu));  // 00555A66 addss xmm0, [0x0083EB3C]
    Push(c, c.ecx);  // 00555A6E push ecx
    c.edx = c.esp + 0x28u;  // 00555A6F lea edx, [esp+0x28]
    Push(c, c.edx);  // 00555A73 push edx
    W32(c.esp + 0x48u, c.xmm[2].u[0]);  // 00555A74 movss [esp+0x48], xmm2
    W32(c.esp + 0x4Cu, c.xmm[1].u[0]);  // 00555A7A movss [esp+0x4C], xmm1
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 00555A80 movss [esp+0x50], xmm0
    CallAt(c, R32(0x9222F0u), 0x00555A8C);  // 00555A86 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 00555A8C add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 00555A8F lea ecx, [esp+0x18]
    c.edi = c.eax;  // 00555A93 mov edi, eax
    W32(c.esp + 0x54u, c.ebx);  // 00555A95 mov [esp+0x54], ebx
    CallAt(c, 0x0011D640, 0x00555A9E);  // 00555A99 call 0x0011D640
    c.eax = R32(0x921E04u);  // 00555A9E mov eax, [0x00921E04]
    c.eax = R32(c.eax + 0x7F8u);  // 00555AA3 mov eax, [eax+0x7F8]
    Push(c, c.eax);  // 00555AA9 push eax
    Push(c, c.esi);  // 00555AAA push esi
    CallAt(c, R32(0x9224FCu), 0x00555AB1);  // 00555AAB call [0x009224FC]
    c.ecx = R32(0x921E04u);  // 00555AB1 mov ecx, [0x00921E04]
    c.eax = R32(c.ecx + 0x7F8u);  // 00555AB7 mov eax, [ecx+0x7F8]
    Push(c, c.eax);  // 00555ABD push eax
    Push(c, c.edi);  // 00555ABE push edi
    CallAt(c, R32(0x9224FCu), 0x00555AC5);  // 00555ABF call [0x009224FC]
    c.esp = c.esp + 0x10u;  // 00555AC5 add esp, 0x10
    Push(c, 0x7FCF38u);  // 00555AC8 push 0x7FCF38
    c.ecx = c.esp + 0x1Cu;  // 00555ACD lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00555AD6);  // 00555AD1 call 0x0011EB50
    c.eax = R32(c.esp + 0x18u);  // 00555AD6 mov eax, [esp+0x18]
    ua = c.eax;
    W32(c.esp + 0x54u, 0x1Eu);  // 00555ADC mov dword ptr [esp+0x54], 0x1E
    if (ua != 0) {  // 00555AE4 jz 0x00555AEB
        c.eax = c.eax + 0x6u;  // 00555AE6 add eax, 0x06
        goto loc_00555AED;  // 00555AE9 jmp 0x00555AED
    }
    c.eax = 0u;  // 00555AEB xor eax, eax
loc_00555AED:
    Push(c, 0x1u);  // 00555AED push 0x01
    Push(c, 0x0u);  // 00555AEF push 0x00
    Push(c, 0x0u);  // 00555AF1 push 0x00
    Push(c, 0x5B1AF321u);  // 00555AF3 push 0x5B1AF321
    Push(c, c.eax);  // 00555AF8 push eax
    CallAt(c, R32(0x922A30u), 0x00555AFF);  // 00555AF9 call [0x00922A30]
    c.esp = c.esp + 0x14u;  // 00555AFF add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 00555B02 lea ecx, [esp+0x18]
    W32(c.esp + 0x1Cu, c.eax);  // 00555B06 mov [esp+0x1C], eax
    W32(c.esp + 0x54u, c.ebx);  // 00555B0A mov [esp+0x54], ebx
    CallAt(c, 0x0011D640, 0x00555B13);  // 00555B0E call 0x0011D640
    c.eax = R32(0x921E04u);  // 00555B13 mov eax, [0x00921E04]
    if (c.eax != 0) {  // 00555B1A jz 0x00555B21
        c.ecx = c.eax + 0x4u;  // 00555B1C lea ecx, [eax+0x04]
        goto loc_00555B23;  // 00555B1F jmp 0x00555B23
    }
    c.ecx = 0u;  // 00555B21 xor ecx, ecx
loc_00555B23:
    c.edx = R32(c.ecx);  // 00555B23 mov edx, [ecx]
    c.eax = 0x5B1AF321u;  // 00555B25 mov eax, 0x5B1AF321
    Push(c, c.eax);  // 00555B2A push eax
    Push(c, c.ecx);  // 00555B2B push ecx
    c.eax = c.esp;  // 00555B2C mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00555B2E mov [esp+0x2C], esp
    W32(c.eax, c.edx);  // 00555B32 mov [eax], edx
    CallAt(c, 0x0011E570, 0x00555B39);  // 00555B34 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00555B39 add esp, 0x08
    Push(c, 0x804508u);  // 00555B3C push 0x804508
    c.ecx = c.esp + 0x1Cu;  // 00555B41 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00555B4A);  // 00555B45 call 0x0011EB50
    Push(c, 0x0u);  // 00555B4A push 0x00
    Push(c, 0x25635B90u);  // 00555B4C push 0x25635B90
    c.eax = c.esp + 0x20u;  // 00555B51 lea eax, [esp+0x20]
    Push(c, c.eax);  // 00555B55 push eax
    Push(c, c.esi);  // 00555B56 push esi
    W32(c.esp + 0x64u, 0x1Fu);  // 00555B57 mov dword ptr [esp+0x64], 0x1F
    CallAt(c, R32(0x9221E8u), 0x00555B65);  // 00555B5F call [0x009221E8]
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 00555B65 or ebx, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 00555B68 add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 00555B6B lea ecx, [esp+0x18]
    c.ebp = c.eax;  // 00555B6F mov ebp, eax
    W32(c.esp + 0x54u, c.ebx);  // 00555B71 mov [esp+0x54], ebx
    CallAt(c, 0x0011D640, 0x00555B7A);  // 00555B75 call 0x0011D640
    c.eax = 0x25635B90u;  // 00555B7A mov eax, 0x25635B90
    Push(c, c.eax);  // 00555B7F push eax
    Push(c, c.ecx);  // 00555B80 push ecx
    c.eax = c.esp;  // 00555B81 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00555B83 mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 00555B87 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00555B8E);  // 00555B89 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00555B8E add esp, 0x08
    Push(c, 0x8044FCu);  // 00555B91 push 0x8044FC
    c.ecx = c.esp + 0x1Cu;  // 00555B96 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00555B9F);  // 00555B9A call 0x0011EB50
    Push(c, 0x0u);  // 00555B9F push 0x00
    Push(c, 0x25635B90u);  // 00555BA1 push 0x25635B90
    c.ecx = c.esp + 0x20u;  // 00555BA6 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00555BAA push ecx
    Push(c, c.edi);  // 00555BAB push edi
    W32(c.esp + 0x64u, 0x20u);  // 00555BAC mov dword ptr [esp+0x64], 0x20
    CallAt(c, R32(0x9221E8u), 0x00555BBA);  // 00555BB4 call [0x009221E8]
    c.esp = c.esp + 0x10u;  // 00555BBA add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 00555BBD lea ecx, [esp+0x18]
    c.esi = c.eax;  // 00555BC1 mov esi, eax
    W32(c.esp + 0x54u, c.ebx);  // 00555BC3 mov [esp+0x54], ebx
    CallAt(c, 0x0011D640, 0x00555BCC);  // 00555BC7 call 0x0011D640
    c.eax = 0x25635B90u;  // 00555BCC mov eax, 0x25635B90
    Push(c, c.eax);  // 00555BD1 push eax
    Push(c, c.ecx);  // 00555BD2 push ecx
    c.eax = c.esp;  // 00555BD3 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00555BD5 mov [esp+0x2C], esp
    W32(c.eax, c.edi);  // 00555BD9 mov [eax], edi
    CallAt(c, 0x0011E570, 0x00555BE0);  // 00555BDB call 0x0011E570
    c.edx = R32(0x921E04u);  // 00555BE0 mov edx, [0x00921E04]
    W8(c.edx + 0x944u, uint8_t(0x0u));  // 00555BE6 mov byte ptr [edx+0x944], 0x00
    c.eax = R32(0x921E04u);  // 00555BED mov eax, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 00555BF2 add esp, 0x08
    if (c.eax != 0) {  // 00555BF7 jz 0x00555BFE
        c.eax = c.eax + 0x4u;  // 00555BF9 add eax, 0x04
        goto loc_00555C00;  // 00555BFC jmp 0x00555C00
    }
    c.eax = 0u;  // 00555BFE xor eax, eax
loc_00555C00:
    c.edi = R32(c.eax);  // 00555C00 mov edi, [eax]
    Push(c, 0xCu);  // 00555C02 push 0x0C
    CallAt(c, R32(0x922928u), 0x00555C0A);  // 00555C04 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00555C0A add esp, 0x04
    if (c.eax != 0) {  // 00555C0F jz 0x00555C23
        W32(c.eax, 0x7F5BA0u);  // 00555C11 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x53B010u);  // 00555C17 mov dword ptr [eax+0x04], 0x53B010
        W32(c.eax + 0x8u, c.edi);  // 00555C1E mov [eax+0x08], edi
        goto loc_00555C25;  // 00555C21 jmp 0x00555C25
    }
    c.eax = 0u;  // 00555C23 xor eax, eax
loc_00555C25:
    Push(c, 0x0u);  // 00555C25 push 0x00
    Push(c, c.eax);  // 00555C27 push eax
    Push(c, c.edi);  // 00555C28 push edi
    Push(c, 0x0u);  // 00555C29 push 0x00
    Push(c, 0x0u);  // 00555C2B push 0x00
    Push(c, 0x0u);  // 00555C2D push 0x00
    CallAt(c, R32(0x92216Cu), 0x00555C35);  // 00555C2F call [0x0092216C]
    c.eax = R32(0x921E04u);  // 00555C35 mov eax, [0x00921E04]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x944u)));  // 00555C3A mov cl, byte ptr [eax+0x944]
    c.esp = c.esp + 0x18u;  // 00555C40 add esp, 0x18
    if ((c.ecx & 0xFF) != 0) goto loc_00555C60;  // 00555C45 jnz 0x00555C60
loc_00555C47:
    Push(c, 0x0u);  // 00555C47 push 0x00
    CallAt(c, 0x0011E540, 0x00555C4E);  // 00555C49 call 0x0011E540
    c.eax = R32(0x921E04u);  // 00555C4E mov eax, [0x00921E04]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x944u)));  // 00555C53 mov cl, byte ptr [eax+0x944]
    c.esp = c.esp + 0x4u;  // 00555C59 add esp, 0x04
    if ((c.ecx & 0xFF) == 0) goto loc_00555C47;  // 00555C5E jz 0x00555C47
loc_00555C60:
    c.eax = R32(c.eax + 0x890u);  // 00555C60 mov eax, [eax+0x890]
    Push(c, 0xAAA2606Bu);  // 00555C66 push 0xAAA2606B
    Push(c, c.eax);  // 00555C6B push eax
    CallAt(c, R32(0x9221A4u), 0x00555C72);  // 00555C6C call [0x009221A4]
    c.eax = R32(0x921E04u);  // 00555C72 mov eax, [0x00921E04]
    c.eax = R32(c.eax + 0x848u);  // 00555C77 mov eax, [eax+0x848]
    Push(c, 0xAAA2606Bu);  // 00555C7D push 0xAAA2606B
    Push(c, c.eax);  // 00555C82 push eax
    CallAt(c, R32(0x9221A4u), 0x00555C89);  // 00555C83 call [0x009221A4]
    c.ecx = R32(0x921E04u);  // 00555C89 mov ecx, [0x00921E04]
    c.eax = R32(c.ecx + 0x934u);  // 00555C8F mov eax, [ecx+0x934]
    Push(c, 0xAAA2606Bu);  // 00555C95 push 0xAAA2606B
    Push(c, c.eax);  // 00555C9A push eax
    CallAt(c, R32(0x9221A4u), 0x00555CA1);  // 00555C9B call [0x009221A4]
    c.edx = R32(0x921E04u);  // 00555CA1 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x860u);  // 00555CA7 mov eax, [edx+0x860]
    Push(c, 0xAAA2606Bu);  // 00555CAD push 0xAAA2606B
    Push(c, c.eax);  // 00555CB2 push eax
    CallAt(c, R32(0x9221A4u), 0x00555CB9);  // 00555CB3 call [0x009221A4]
    c.ecx = R32(0x921E04u);  // 00555CB9 mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x890u);  // 00555CBF mov edx, [ecx+0x890]
    c.esp = c.esp + 0x1Cu;  // 00555CC5 add esp, 0x1C
    c.eax = c.esp;  // 00555CC8 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00555CCA mov [esp+0x28], esp
    W32(c.eax, c.edx);  // 00555CCE mov [eax], edx
    CallAt(c, 0x0053AF90, 0x00555CD5);  // 00555CD0 call 0x0053AF90
    c.ecx = R32(0x921E04u);  // 00555CD5 mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x848u);  // 00555CDB mov edx, [ecx+0x848]
    c.eax = c.esp;  // 00555CE1 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00555CE3 mov [esp+0x28], esp
    W32(c.eax, c.edx);  // 00555CE7 mov [eax], edx
    CallAt(c, 0x0053AF90, 0x00555CEE);  // 00555CE9 call 0x0053AF90
    c.ecx = R32(0x921E04u);  // 00555CEE mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x934u);  // 00555CF4 mov edx, [ecx+0x934]
    c.eax = c.esp;  // 00555CFA mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00555CFC mov [esp+0x28], esp
    W32(c.eax, c.edx);  // 00555D00 mov [eax], edx
    CallAt(c, 0x0053AF90, 0x00555D07);  // 00555D02 call 0x0053AF90
    c.ecx = R32(0x921E04u);  // 00555D07 mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x860u);  // 00555D0D mov edx, [ecx+0x860]
    c.eax = c.esp;  // 00555D13 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00555D15 mov [esp+0x28], esp
    W32(c.eax, c.edx);  // 00555D19 mov [eax], edx
    CallAt(c, 0x0053AF90, 0x00555D20);  // 00555D1B call 0x0053AF90
    c.eax = R32(c.esp + 0x20u);  // 00555D20 mov eax, [esp+0x20]
    Push(c, 0x0u);  // 00555D24 push 0x00
    Push(c, 0xF95C2FCFu);  // 00555D26 push 0xF95C2FCF
    Push(c, c.eax);  // 00555D2B push eax
    CallAt(c, R32(0x922A34u), 0x00555D32);  // 00555D2C call [0x00922A34]
    Push(c, c.ebp);  // 00555D32 push ebp
    CallAt(c, R32(0x9221ECu), 0x00555D39);  // 00555D33 call [0x009221EC]
    Push(c, c.esi);  // 00555D39 push esi
    CallAt(c, R32(0x9221ECu), 0x00555D40);  // 00555D3A call [0x009221EC]
    c.ecx = R32(0x921E04u);  // 00555D40 mov ecx, [0x00921E04]
    c.eax = R32(c.ecx + 0x898u);  // 00555D46 mov eax, [ecx+0x898]
    Push(c, 0x41700000u);  // 00555D4C push 0x41700000
    Push(c, 0x41400000u);  // 00555D51 push 0x41400000
    Push(c, c.eax);  // 00555D56 push eax
    CallAt(c, R32(0x922890u), 0x00555D5D);  // 00555D57 call [0x00922890]
    c.edx = R32(0x921E04u);  // 00555D5D mov edx, [0x00921E04]
    c.esi = R32(c.edx + 0x898u);  // 00555D63 mov esi, [edx+0x898]
    Push(c, 0xCu);  // 00555D69 push 0x0C
    CallAt(c, R32(0x922928u), 0x00555D71);  // 00555D6B call [0x00922928]
    c.esp = c.esp + 0x28u;  // 00555D71 add esp, 0x28
    if (c.eax != 0) {  // 00555D76 jz 0x00555D8A
        W32(c.eax, 0x7F5BA0u);  // 00555D78 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x531360u);  // 00555D7E mov dword ptr [eax+0x04], 0x531360
        W32(c.eax + 0x8u, c.esi);  // 00555D85 mov [eax+0x08], esi
        goto loc_00555D8C;  // 00555D88 jmp 0x00555D8C
    }
    c.eax = 0u;  // 00555D8A xor eax, eax
loc_00555D8C:
    Push(c, 0x0u);  // 00555D8C push 0x00
    Push(c, c.eax);  // 00555D8E push eax
    Push(c, c.esi);  // 00555D8F push esi
    Push(c, 0x0u);  // 00555D90 push 0x00
    Push(c, 0x0u);  // 00555D92 push 0x00
    Push(c, 0x0u);  // 00555D94 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00555D9C);  // 00555D96 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00555D9C add esp, 0x18
    c.eax = 0x447332CDu;  // 00555D9F mov eax, 0x447332CD
    Push(c, c.eax);  // 00555DA4 push eax
    Push(c, c.ecx);  // 00555DA5 push ecx
    c.ecx = R32(0x921E04u);  // 00555DA6 mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x890u);  // 00555DAC mov edx, [ecx+0x890]
    c.eax = c.esp;  // 00555DB2 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00555DB4 mov [esp+0x2C], esp
    W32(c.eax, c.edx);  // 00555DB8 mov [eax], edx
    CallAt(c, 0x0011E570, 0x00555DBF);  // 00555DBA call 0x0011E570
    c.eax = R32(0x921E04u);  // 00555DBF mov eax, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 00555DC4 add esp, 0x08
    if (c.eax != 0) {  // 00555DC9 jz 0x00555DD0
        c.eax = c.eax + 0x4u;  // 00555DCB add eax, 0x04
        goto loc_00555DD2;  // 00555DCE jmp 0x00555DD2
    }
    c.eax = 0u;  // 00555DD0 xor eax, eax
loc_00555DD2:
    c.eax = R32(c.eax);  // 00555DD2 mov eax, [eax]
    Push(c, 0x5B5BA628u);  // 00555DD4 push 0x5B5BA628
    Push(c, c.eax);  // 00555DD9 push eax
    CallAt(c, R32(0x9221A4u), 0x00555DE0);  // 00555DDA call [0x009221A4]
    c.eax = R32(0x921E04u);  // 00555DE0 mov eax, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 00555DE5 add esp, 0x08
    if (c.eax != 0) {  // 00555DEA jz 0x00555DF1
        c.eax = c.eax + 0x4u;  // 00555DEC add eax, 0x04
        goto loc_00555DF3;  // 00555DEF jmp 0x00555DF3
    }
    c.eax = 0u;  // 00555DF1 xor eax, eax
loc_00555DF3:
    LoadSS(c, 0, R32(0x83EB20u));  // 00555DF3 movss xmm0, dword ptr [0x0083EB20]
    c.esi = R32(c.eax);  // 00555DFB mov esi, [eax]
    Push(c, 0x14u);  // 00555DFD push 0x14
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00555DFF movss [esp+0x20], xmm0
    CallAt(c, R32(0x922928u), 0x00555E0B);  // 00555E05 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00555E0B add esp, 0x04
    if (c.eax != 0) {  // 00555E10 jz 0x00555E2F
        c.ecx = R32(c.esp + 0x1Cu);  // 00555E12 mov ecx, [esp+0x1C]
        W32(c.eax, 0x7F4BE4u);  // 00555E16 mov dword ptr [eax], 0x7F4BE4
        W32(c.eax + 0x4u, 0x148CE0u);  // 00555E1C mov dword ptr [eax+0x04], 0x148CE0
        W32(c.eax + 0x8u, c.esi);  // 00555E23 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 00555E26 mov [eax+0x0C], ecx
        W8(c.eax + 0x10u, uint8_t(0x0u));  // 00555E29 mov byte ptr [eax+0x10], 0x00
        goto loc_00555E31;  // 00555E2D jmp 0x00555E31
    }
    c.eax = 0u;  // 00555E2F xor eax, eax
loc_00555E31:
    Push(c, 0x0u);  // 00555E31 push 0x00
    Push(c, c.eax);  // 00555E33 push eax
    Push(c, c.esi);  // 00555E34 push esi
    Push(c, 0x0u);  // 00555E35 push 0x00
    Push(c, 0x0u);  // 00555E37 push 0x00
    Push(c, 0x0u);  // 00555E39 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00555E41);  // 00555E3B call [0x0092216C]
    c.ecx = R32(c.esp + 0x64u);  // 00555E41 mov ecx, [esp+0x64]
    c.esp = c.esp + 0x18u;  // 00555E45 add esp, 0x18
    c.edi = Pop(c);  // 00555E48 pop edi
    c.esi = Pop(c);  // 00555E49 pop esi
    c.ebp = Pop(c);  // 00555E4A pop ebp
    W32(c.fs_base, c.ecx);  // 00555E4B mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00555E52 pop ebx
    c.esp = c.esp + 0x48u;  // 00555E53 add esp, 0x48
    return Ret(c);  // 00555E56 ret
}

// BroLvl_kasserine_Event6_WaitTillLoop_5566C0 (005566C0): the texts ev06_cowardice_warning_trigger, ev06_cowardice_fail_trigger, kasserine::curiosity_killed_the_cat_mother_huffer, kasserine::curiosity_killed_the_cat_and_now_you_too_oh_damn, kasserine_nebelwerfers, ev05_nebelwerfer00, ev05_nebelwerfer01, 3600, p_sta_desert_nebelwerfer_d1.xmp, targetname, ev05_get_on_mg_node0, ev06_pre_tank_yappy_hawkins_node, ev06_pre_tank_yappy_kelly_node, ev06_victory_you_think, 3900, 3800, checkpoint6, ev06_tanks_shoot_mg_buddies, stop magic bullet shield, ev06_destroy_first_exit_target, 4100, ev06_stuff_that_turns_off, ev06_running_away_enemy_spawn01, 4200; calls Scr_WaitTill, ScriptString_FromText, ScriptString_Release, Scr_HashName, Scr_WaitOnObject, DynArray_Resize, BroScr_SpawnVehicleFromEnt, BroScr_GetFriendlyChainNode, Scr_Wait, BroLvl_kassrine_Wait_QueueNotify, ScrString_AppendInt, Scr_StartThread_ent_ent_ent_KASSRINE, BroLvl_kasserine_WaitTill_545240, BroScr_GetFriendlyChainTriggers, BroScr_TriggerOn, Scr_WaitFrames, BroLvl_kassrine_ScrIface_Jump9E8_ScriptKeyTable_Find, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, Scr_GetArgStrings, Scr_Free; the script interface's 0x922928, 0x92216C, 0x9221C4, 0x9221BC, 0x922494, 0x9224A4, 0x922618, 0x9226F8, 0x92268C, 0x92232C, 0x922548, 0x9221A4, 0x922214, 0x922220, 0x922210, 0x9221CC, 0x9221C0, 0x922B90, 0x922558, 0x922B20, 0x9228C8, 0x922CAC, 0x922CA4, 0x922710, 0x9223A0; a loop; an SEH frame
void BroLvl_kasserine_Event6_WaitTillLoop_5566C0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005566C0 push 0xFFFFFFFF
    Push(c, 0x34B4D9u);  // 005566C2 push 0x34B4D9
    c.eax = R32(c.fs_base);  // 005566C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005566CD push eax
    W32(c.fs_base, c.esp);  // 005566CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x44u;  // 005566D5 sub esp, 0x44
    c.eax = R32(0x921E04u);  // 005566D8 mov eax, [0x00921E04]
    ua = c.eax;
    Push(c, c.ebx);  // 005566DF push ebx
    Push(c, c.ebp);  // 005566E0 push ebp
    Push(c, c.esi);  // 005566E1 push esi
    Push(c, c.edi);  // 005566E2 push edi
    W32(c.esp + 0x10u, 0x0u);  // 005566E3 mov dword ptr [esp+0x10], 0x00
    if (ua != 0) {  // 005566EB jz 0x005566F2
        c.eax = c.eax + 0x4u;  // 005566ED add eax, 0x04
        goto loc_005566F4;  // 005566F0 jmp 0x005566F4
    }
    c.eax = 0u;  // 005566F2 xor eax, eax
loc_005566F4:
    c.esi = R32(c.eax);  // 005566F4 mov esi, [eax]
    Push(c, 0xCu);  // 005566F6 push 0x0C
    CallAt(c, R32(0x922928u), 0x005566FE);  // 005566F8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005566FE add esp, 0x04
    if (c.eax != 0) {  // 00556703 jz 0x00556717
        W32(c.eax, 0x7F5BA0u);  // 00556705 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x542BC0u);  // 0055670B mov dword ptr [eax+0x04], 0x542BC0
        W32(c.eax + 0x8u, c.esi);  // 00556712 mov [eax+0x08], esi
        goto loc_00556719;  // 00556715 jmp 0x00556719
    }
    c.eax = 0u;  // 00556717 xor eax, eax
loc_00556719:
    Push(c, 0x0u);  // 00556719 push 0x00
    Push(c, c.eax);  // 0055671B push eax
    Push(c, c.esi);  // 0055671C push esi
    Push(c, 0x0u);  // 0055671D push 0x00
    Push(c, 0x0u);  // 0055671F push 0x00
    Push(c, 0x0u);  // 00556721 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00556729);  // 00556723 call [0x0092216C]
    c.ecx = R32(0x921E04u);  // 00556729 mov ecx, [0x00921E04]
    c.esp = c.esp + 0x18u;  // 0055672F add esp, 0x18
    if (c.ecx != 0) {  // 00556734 jz 0x0055673B
        c.ecx = c.ecx + 0x4u;  // 00556736 add ecx, 0x04
        goto loc_0055673D;  // 00556739 jmp 0x0055673D
    }
    c.ecx = 0u;  // 0055673B xor ecx, ecx
loc_0055673D:
    c.eax = 0x5BD86D7Cu;  // 0055673D mov eax, 0x5BD86D7C
    Push(c, c.eax);  // 00556742 push eax
    Push(c, c.ecx);  // 00556743 push ecx
    c.ecx = R32(c.ecx);  // 00556744 mov ecx, [ecx]
    c.eax = c.esp;  // 00556746 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 00556748 mov [esp+0x30], esp
    W32(c.eax, c.ecx);  // 0055674C mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00556753);  // 0055674E call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00556753 add esp, 0x08
    Push(c, 0x804738u);  // 00556756 push 0x804738
    c.ecx = c.esp + 0x18u;  // 0055675B lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00556764);  // 0055675F call 0x0011EB50
    Push(c, 0x0u);  // 00556764 push 0x00
    Push(c, 0x0u);  // 00556766 push 0x00
    Push(c, 0x0u);  // 00556768 push 0x00
    c.edx = c.esp + 0x20u;  // 0055676A lea edx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 0055676E push 0xD786B4C
    Push(c, c.edx);  // 00556773 push edx
    W32(c.esp + 0x70u, 0x0u);  // 00556774 mov dword ptr [esp+0x70], 0x00
    CallAt(c, R32(0x9221C4u), 0x00556782);  // 0055677C call [0x009221C4]
    c.esi = c.eax;  // 00556782 mov esi, eax
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 00556784 or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 00556787 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0055678A lea ecx, [esp+0x14]
    W32(c.esp + 0x24u, c.esi);  // 0055678E mov [esp+0x24], esi
    W32(c.esp + 0x5Cu, c.ebp);  // 00556792 mov [esp+0x5C], ebp
    CallAt(c, 0x0011D640, 0x0055679B);  // 00556796 call 0x0011D640
    Push(c, 0x80471Cu);  // 0055679B push 0x80471C
    c.ecx = c.esp + 0x18u;  // 005567A0 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005567A9);  // 005567A4 call 0x0011EB50
    Push(c, 0x0u);  // 005567A9 push 0x00
    Push(c, 0x0u);  // 005567AB push 0x00
    Push(c, 0x0u);  // 005567AD push 0x00
    c.eax = c.esp + 0x20u;  // 005567AF lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 005567B3 push 0xD786B4C
    c.ebx = 0x1u;  // 005567B8 mov ebx, 0x01
    Push(c, c.eax);  // 005567BD push eax
    W32(c.esp + 0x70u, c.ebx);  // 005567BE mov [esp+0x70], ebx
    CallAt(c, R32(0x9221C4u), 0x005567C8);  // 005567C2 call [0x009221C4]
    c.edi = c.eax;  // 005567C8 mov edi, eax
    c.esp = c.esp + 0x14u;  // 005567CA add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 005567CD lea ecx, [esp+0x14]
    W32(c.esp + 0x28u, c.edi);  // 005567D1 mov [esp+0x28], edi
    W32(c.esp + 0x5Cu, c.ebp);  // 005567D5 mov [esp+0x5C], ebp
    CallAt(c, 0x0011D640, 0x005567DE);  // 005567D9 call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 005567DE lea ecx, [esp+0x20]
    Push(c, 0x8025C8u);  // 005567E2 push 0x8025C8
    Push(c, c.ecx);  // 005567E7 push ecx
    CallAt(c, 0x0011D890, 0x005567ED);  // 005567E8 call 0x0011D890
    c.eax = R32(c.eax);  // 005567ED mov eax, [eax]
    Push(c, c.eax);  // 005567EF push eax
    Push(c, 0xE2A210CFu);  // 005567F0 push 0xE2A210CF
    Push(c, c.esi);  // 005567F5 push esi
    CallAt(c, R32(0x9221BCu), 0x005567FC);  // 005567F6 call [0x009221BC]
    c.edx = c.esp + 0x34u;  // 005567FC lea edx, [esp+0x34]
    Push(c, 0x802618u);  // 00556800 push 0x802618
    Push(c, c.edx);  // 00556805 push edx
    CallAt(c, 0x0011D890, 0x0055680B);  // 00556806 call 0x0011D890
    c.eax = R32(c.eax);  // 0055680B mov eax, [eax]
    Push(c, c.eax);  // 0055680D push eax
    Push(c, 0xE2A210CFu);  // 0055680E push 0xE2A210CF
    Push(c, c.edi);  // 00556813 push edi
    CallAt(c, R32(0x9221BCu), 0x0055681A);  // 00556814 call [0x009221BC]
    c.eax = R32(0x921E04u);  // 0055681A mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x87Cu);  // 0055681F mov ecx, [eax+0x87C]
    c.esp = c.esp + 0x28u;  // 00556825 add esp, 0x28
    ua = c.ecx; ub = 0x5u;
    c.ebp = 0x6u;  // 0055682B mov ebp, 0x06
    if (ua != ub) {  // 00556830 jz 0x0055683E
        if (R32(c.eax + 0x89Cu) != c.ebp) goto loc_00556F0D;  // 00556838 jnz 0x00556F0D
    }
    Push(c, 0x803AC4u);  // 0055683E push 0x803AC4
    c.ecx = c.esp + 0x18u;  // 00556843 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0055684C);  // 00556847 call 0x0011EB50
    c.eax = c.esp + 0x14u;  // 0055684C lea eax, [esp+0x14]
    Push(c, c.eax);  // 00556850 push eax
    W32(c.esp + 0x60u, 0x2u);  // 00556851 mov dword ptr [esp+0x60], 0x02
    CallAt(c, R32(0x922494u), 0x0055685F);  // 00556859 call [0x00922494]
    c.ecx = R32(0x921E04u);  // 0055685F mov ecx, [0x00921E04]
    W32(c.ecx + 0x90Cu, c.eax);  // 00556865 mov [ecx+0x90C], eax
    c.esp = c.esp + 0x4u;  // 0055686B add esp, 0x04
    c.ecx = c.esp + 0x14u;  // 0055686E lea ecx, [esp+0x14]
    W32(c.esp + 0x5Cu, 0xFFFFFFFFu);  // 00556872 mov dword ptr [esp+0x5C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0055687F);  // 0055687A call 0x0011D640
    c.edx = R32(0x921E04u);  // 0055687F mov edx, [0x00921E04]
    c.esi = R32(c.edx + 0x90Cu);  // 00556885 mov esi, [edx+0x90C]
    Push(c, 0x0u);  // 0055688B push 0x00
    Push(c, c.esi);  // 0055688D push esi
    CallAt(c, R32(0x9224A4u), 0x00556894);  // 0055688E call [0x009224A4]
    Push(c, c.esi);  // 00556894 push esi
    CallAt(c, 0x0011E780, 0x0055689A);  // 00556895 call 0x0011E780
    c.esp = c.esp + 0xCu;  // 0055689A add esp, 0x0C
    Push(c, 0x803AB0u);  // 0055689D push 0x803AB0
    c.ecx = c.esp + 0x18u;  // 005568A2 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005568AB);  // 005568A6 call 0x0011EB50
    Push(c, 0x0u);  // 005568AB push 0x00
    Push(c, 0x0u);  // 005568AD push 0x00
    Push(c, 0x0u);  // 005568AF push 0x00
    c.eax = c.esp + 0x20u;  // 005568B1 lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 005568B5 push 0xD786B4C
    Push(c, c.eax);  // 005568BA push eax
    W32(c.esp + 0x70u, 0x3u);  // 005568BB mov dword ptr [esp+0x70], 0x03
    CallAt(c, R32(0x9221C4u), 0x005568C9);  // 005568C3 call [0x009221C4]
    c.esi = R32(0x921E04u);  // 005568C9 mov esi, [0x00921E04]
    c.esi = c.esi + 0x8B0u;  // 005568CF add esi, 0x8B0
    c.edi = c.eax;  // 005568D5 mov edi, eax
    c.eax = R32(c.esi + 0x8u);  // 005568D7 mov eax, [esi+0x08]
    c.esp = c.esp + 0x14u;  // 005568DA add esp, 0x14
    if (int32_t(c.eax) == 0) {  // 005568DF jnbe 0x005568EB
        Push(c, 0x4u);  // 005568E1 push 0x04
        Push(c, c.ebx);  // 005568E3 push ebx
        c.ecx = c.esi;  // 005568E4 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005568EB);  // 005568E6 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005568EB mov esi, [esi]
    c.ecx = c.esp + 0x14u;  // 005568ED lea ecx, [esp+0x14]
    W32(c.esi, c.edi);  // 005568F1 mov [esi], edi
    W32(c.esp + 0x5Cu, 0xFFFFFFFFu);  // 005568F3 mov dword ptr [esp+0x5C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00556900);  // 005568FB call 0x0011D640
    Push(c, 0x803A9Cu);  // 00556900 push 0x803A9C
    c.ecx = c.esp + 0x18u;  // 00556905 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0055690E);  // 00556909 call 0x0011EB50
    Push(c, 0x0u);  // 0055690E push 0x00
    Push(c, 0x0u);  // 00556910 push 0x00
    Push(c, 0x0u);  // 00556912 push 0x00
    c.ecx = c.esp + 0x20u;  // 00556914 lea ecx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 00556918 push 0xD786B4C
    Push(c, c.ecx);  // 0055691D push ecx
    W32(c.esp + 0x70u, 0x4u);  // 0055691E mov dword ptr [esp+0x70], 0x04
    CallAt(c, R32(0x9221C4u), 0x0055692C);  // 00556926 call [0x009221C4]
    c.esi = R32(0x921E04u);  // 0055692C mov esi, [0x00921E04]
    c.esi = c.esi + 0x8B0u;  // 00556932 add esi, 0x8B0
    c.edi = c.eax;  // 00556938 mov edi, eax
    c.eax = R32(c.esi + 0x8u);  // 0055693A mov eax, [esi+0x08]
    c.esp = c.esp + 0x14u;  // 0055693D add esp, 0x14
    if (c.eax <= c.ebx) {  // 00556942 jnbe 0x0055694F
        Push(c, 0x5u);  // 00556944 push 0x05
        Push(c, 0x2u);  // 00556946 push 0x02
        c.ecx = c.esi;  // 00556948 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0055694F);  // 0055694A call 0x00015A90
    }
    c.esi = R32(c.esi);  // 0055694F mov esi, [esi]
    c.esi = c.esi + 0x4u;  // 00556951 add esi, 0x04
    c.ecx = c.esp + 0x14u;  // 00556954 lea ecx, [esp+0x14]
    W32(c.esi, c.edi);  // 00556958 mov [esi], edi
    W32(c.esp + 0x5Cu, 0xFFFFFFFFu);  // 0055695A mov dword ptr [esp+0x5C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00556967);  // 00556962 call 0x0011D640
    c.edx = R32(0x921E04u);  // 00556967 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x90Cu);  // 0055696D mov eax, [edx+0x90C]
    Push(c, c.eax);  // 00556973 push eax
    Push(c, c.ecx);  // 00556974 push ecx
    c.ecx = c.esp;  // 00556975 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 00556977 mov [esp+0x28], esp
    Push(c, 0x803AB0u);  // 0055697B push 0x803AB0
    CallAt(c, 0x0011EB50, 0x00556985);  // 00556980 call 0x0011EB50
    c.esi = R32(0x921E04u);  // 00556985 mov esi, [0x00921E04]
    c.eax = R32(c.esi + 0x8B8u);  // 0055698B mov eax, [esi+0x8B8]
    c.esi = c.esi + 0x8B0u;  // 00556991 add esi, 0x8B0
    ua = c.eax;
    W32(c.esp + 0x64u, 0x5u);  // 00556999 mov dword ptr [esp+0x64], 0x05
    if (int32_t(ua) == 0) {  // 005569A1 jnbe 0x005569AD
        Push(c, 0x4u);  // 005569A3 push 0x04
        Push(c, c.ebx);  // 005569A5 push ebx
        c.ecx = c.esi;  // 005569A6 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005569AD);  // 005569A8 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005569AD mov esi, [esi]
    Push(c, c.ecx);  // 005569AF push ecx
    c.ecx = R32(c.esi);  // 005569B0 mov ecx, [esi]
    c.eax = c.esp;  // 005569B2 mov eax, esp
    c.edx = c.esp + 0x28u;  // 005569B4 lea edx, [esp+0x28]
    W32(c.esp + 0x2Cu, c.esp);  // 005569B8 mov [esp+0x2C], esp
    Push(c, c.edx);  // 005569BC push edx
    W32(c.eax, c.ecx);  // 005569BD mov [eax], ecx
    W32(c.esp + 0x6Cu, 0xFFFFFFFFu);  // 005569BF mov dword ptr [esp+0x6C], 0xFFFFFFFF
    CallAt(c, 0x00133EB0, 0x005569CC);  // 005569C7 call 0x00133EB0
    c.esi = R32(0x921E04u);  // 005569CC mov esi, [0x00921E04]
    c.esi = c.esi + 0x8B0u;  // 005569D2 add esi, 0x8B0
    c.edi = c.eax;  // 005569D8 mov edi, eax
    c.eax = R32(c.esi + 0x8u);  // 005569DA mov eax, [esi+0x08]
    c.esp = c.esp + 0x10u;  // 005569DD add esp, 0x10
    if (int32_t(c.eax) == 0) {  // 005569E2 jnbe 0x005569EE
        Push(c, 0x4u);  // 005569E4 push 0x04
        Push(c, c.ebx);  // 005569E6 push ebx
        c.ecx = c.esi;  // 005569E7 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005569EE);  // 005569E9 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005569EE mov esi, [esi]
    c.eax = R32(c.edi);  // 005569F0 mov eax, [edi]
    W32(c.esi, c.eax);  // 005569F2 mov [esi], eax
    c.ecx = R32(0x921E04u);  // 005569F4 mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x90Cu);  // 005569FA mov edx, [ecx+0x90C]
    Push(c, c.edx);  // 00556A00 push edx
    Push(c, c.ecx);  // 00556A01 push ecx
    c.ecx = c.esp;  // 00556A02 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 00556A04 mov [esp+0x28], esp
    Push(c, 0x803A9Cu);  // 00556A08 push 0x803A9C
    CallAt(c, 0x0011EB50, 0x00556A12);  // 00556A0D call 0x0011EB50
    c.esi = R32(0x921E04u);  // 00556A12 mov esi, [0x00921E04]
    c.eax = R32(c.esi + 0x8B8u);  // 00556A18 mov eax, [esi+0x8B8]
    c.esi = c.esi + 0x8B0u;  // 00556A1E add esi, 0x8B0
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x64u, c.ebp);  // 00556A26 mov [esp+0x64], ebp
    if (ua <= ub) {  // 00556A2A jnbe 0x00556A37
        Push(c, 0x5u);  // 00556A2C push 0x05
        Push(c, 0x2u);  // 00556A2E push 0x02
        c.ecx = c.esi;  // 00556A30 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00556A37);  // 00556A32 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00556A37 mov eax, [esi]
    Push(c, c.ecx);  // 00556A39 push ecx
    c.eax = c.eax + 0x4u;  // 00556A3A add eax, 0x04
    c.eax = R32(c.eax);  // 00556A3D mov eax, [eax]
    c.ecx = c.esp;  // 00556A3F mov ecx, esp
    W32(c.ecx, c.eax);  // 00556A41 mov [ecx], eax
    c.ecx = c.esp + 0x28u;  // 00556A43 lea ecx, [esp+0x28]
    W32(c.esp + 0x2Cu, c.esp);  // 00556A47 mov [esp+0x2C], esp
    Push(c, c.ecx);  // 00556A4B push ecx
    W32(c.esp + 0x6Cu, 0xFFFFFFFFu);  // 00556A4C mov dword ptr [esp+0x6C], 0xFFFFFFFF
    CallAt(c, 0x00133EB0, 0x00556A59);  // 00556A54 call 0x00133EB0
    c.edi = R32(0x921E04u);  // 00556A59 mov edi, [0x00921E04]
    c.edi = c.edi + 0x8B0u;  // 00556A5F add edi, 0x8B0
    c.esi = c.eax;  // 00556A65 mov esi, eax
    c.eax = R32(c.edi + 0x8u);  // 00556A67 mov eax, [edi+0x08]
    c.esp = c.esp + 0x10u;  // 00556A6A add esp, 0x10
    if (c.eax <= c.ebx) {  // 00556A6F jnbe 0x00556A7C
        Push(c, 0x5u);  // 00556A71 push 0x05
        Push(c, 0x2u);  // 00556A73 push 0x02
        c.ecx = c.edi;  // 00556A75 mov ecx, edi
        CallAt(c, 0x00015A90, 0x00556A7C);  // 00556A77 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00556A7C mov eax, [edi]
    c.edx = R32(c.esi);  // 00556A7E mov edx, [esi]
    Push(c, c.ecx);  // 00556A80 push ecx
    c.eax = c.eax + 0x4u;  // 00556A81 add eax, 0x04
    c.ecx = c.esp;  // 00556A84 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 00556A86 mov [esp+0x24], esp
    Push(c, 0x804714u);  // 00556A8A push 0x804714
    W32(c.eax, c.edx);  // 00556A8F mov [eax], edx
    CallAt(c, 0x0011EB50, 0x00556A96);  // 00556A91 call 0x0011EB50
    c.eax = c.esp + 0x24u;  // 00556A96 lea eax, [esp+0x24]
    Push(c, c.eax);  // 00556A9A push eax
    CallAt(c, 0x001AA3B0, 0x00556AA0);  // 00556A9B call 0x001AA3B0
    c.ecx = R32(c.eax);  // 00556AA0 mov ecx, [eax]
    c.edx = R32(0x921E04u);  // 00556AA2 mov edx, [0x00921E04]
    W32(c.esp + 0x18u, c.ecx);  // 00556AA8 mov [esp+0x18], ecx
    c.eax = R32(c.edx + 0x7F8u);  // 00556AAC mov eax, [edx+0x7F8]
    c.ecx = c.esp + 0x18u;  // 00556AB2 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00556AB6 push ecx
    Push(c, c.eax);  // 00556AB7 push eax
    CallAt(c, R32(0x922618u), 0x00556ABE);  // 00556AB8 call [0x00922618]
    c.xmm[0] = X86Xmm{};  // 00556ABE xorps xmm0, xmm0
    c.edx = R32(0x921E04u);  // 00556AC1 mov edx, [0x00921E04]
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 00556AC7 movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 00556ACD movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 00556AD3 movss [esp+0x54], xmm0
    LoadSS(c, 0, R32(0x804710u));  // 00556AD9 movss xmm0, dword ptr [0x00804710]
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 00556AE1 movss [esp+0x58], xmm0
    LoadSS(c, 0, R32(0x80470Cu));  // 00556AE7 movss xmm0, dword ptr [0x0080470C]
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 00556AEF movss [esp+0x5C], xmm0
    LoadSS(c, 0, R32(0x7F5CE4u));  // 00556AF5 movss xmm0, dword ptr [0x007F5CE4]
    Push(c, c.ebx);  // 00556AFD push ebx
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 00556AFE movss [esp+0x64], xmm0
    c.eax = R32(c.edx + 0x860u);  // 00556B04 mov eax, [edx+0x860]
    c.ecx = c.esp + 0x50u;  // 00556B0A lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 00556B0E push ecx
    c.edx = c.esp + 0x60u;  // 00556B0F lea edx, [esp+0x60]
    Push(c, c.edx);  // 00556B13 push edx
    Push(c, c.eax);  // 00556B14 push eax
    CallAt(c, R32(0x9226F8u), 0x00556B1B);  // 00556B15 call [0x009226F8]
    c.xmm[0] = X86Xmm{};  // 00556B1B xorps xmm0, xmm0
    c.eax = R32(0x921E04u);  // 00556B1E mov eax, [0x00921E04]
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 00556B23 movss [esp+0x68], xmm0
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 00556B29 movss [esp+0x6C], xmm0
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 00556B2F movss [esp+0x70], xmm0
    LoadSS(c, 0, R32(0x804708u));  // 00556B35 movss xmm0, dword ptr [0x00804708]
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 00556B3D movss [esp+0x5C], xmm0
    LoadSS(c, 0, R32(0x804704u));  // 00556B43 movss xmm0, dword ptr [0x00804704]
    Push(c, c.ebx);  // 00556B4B push ebx
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 00556B4C movss [esp+0x64], xmm0
    LoadSS(c, 0, R32(0x7F5CE4u));  // 00556B52 movss xmm0, dword ptr [0x007F5CE4]
    c.ecx = c.esp + 0x6Cu;  // 00556B5A lea ecx, [esp+0x6C]
    Push(c, c.ecx);  // 00556B5E push ecx
    c.edx = c.esp + 0x64u;  // 00556B5F lea edx, [esp+0x64]
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 00556B63 movss [esp+0x6C], xmm0
    c.eax = R32(c.eax + 0x934u);  // 00556B69 mov eax, [eax+0x934]
    Push(c, c.edx);  // 00556B6F push edx
    Push(c, c.eax);  // 00556B70 push eax
    CallAt(c, R32(0x9226F8u), 0x00556B77);  // 00556B71 call [0x009226F8]
    c.eax = R32(0x921E04u);  // 00556B77 mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x7F8u);  // 00556B7C mov ecx, [eax+0x7F8]
    c.eax = R32(c.eax + 0x860u);  // 00556B82 mov eax, [eax+0x860]
    Push(c, c.ecx);  // 00556B88 push ecx
    Push(c, c.eax);  // 00556B89 push eax
    CallAt(c, R32(0x92268Cu), 0x00556B90);  // 00556B8A call [0x0092268C]
    c.eax = R32(0x921E04u);  // 00556B90 mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x7F8u);  // 00556B95 mov ecx, [eax+0x7F8]
    c.eax = R32(c.eax + 0x934u);  // 00556B9B mov eax, [eax+0x934]
    Push(c, c.ecx);  // 00556BA1 push ecx
    Push(c, c.eax);  // 00556BA2 push eax
    CallAt(c, R32(0x92268Cu), 0x00556BA9);  // 00556BA3 call [0x0092268C]
    c.eax = R32(0x921E04u);  // 00556BA9 mov eax, [0x00921E04]
    W8(c.eax + 0x920u, uint8_t(0x1u));  // 00556BAE mov byte ptr [eax+0x920], 0x01
    c.ecx = R32(0x921E04u);  // 00556BB5 mov ecx, [0x00921E04]
    W8(c.ecx + 0x945u, uint8_t(0x1u));  // 00556BBB mov byte ptr [ecx+0x945], 0x01
    c.edx = R32(0x921E04u);  // 00556BC2 mov edx, [0x00921E04]
    W8(c.edx + 0x970u, uint8_t(0x1u));  // 00556BC8 mov byte ptr [edx+0x970], 0x01
    c.eax = R32(0x921E04u);  // 00556BCF mov eax, [0x00921E04]
    c.esp = c.esp + 0x40u;  // 00556BD4 add esp, 0x40
    c.ebp = 0u;  // 00556BD7 xor ebp, ebp
    W32(c.eax + 0x850u, c.ebp);  // 00556BD9 mov [eax+0x850], ebp
    c.ecx = R32(0x921E04u);  // 00556BDF mov ecx, [0x00921E04]
    Push(c, 0xD4843191u);  // 00556BE5 push 0xD4843191
    W32(c.ecx + 0x8F0u, c.ebp);  // 00556BEA mov [ecx+0x8F0], ebp
    CallAt(c, R32(0x92232Cu), 0x00556BF6);  // 00556BF0 call [0x0092232C]
    c.edx = R32(0x921E04u);  // 00556BF6 mov edx, [0x00921E04]
    SetLow8(c.eax, (c.eax != c.ebp) ? 1u : 0u);  // 00556BFE setnz al
    Push(c, 0xD4853191u);  // 00556C01 push 0xD4853191
    W8(c.edx + 0x938u, uint8_t((c.eax & 0xFF)));  // 00556C06 mov byte ptr [edx+0x938], al
    CallAt(c, R32(0x92232Cu), 0x00556C12);  // 00556C0C call [0x0092232C]
    c.ecx = R32(0x921E04u);  // 00556C12 mov ecx, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 00556C18 add esp, 0x08
    SetLow8(c.eax, (c.eax != c.ebp) ? 1u : 0u);  // 00556C1D setnz al
    W8(c.ecx + 0x9A4u, uint8_t((c.eax & 0xFF)));  // 00556C20 mov byte ptr [ecx+0x9A4], al
    c.edx = R32(0x921E04u);  // 00556C26 mov edx, [0x00921E04]
    W8(c.edx + 0x96Eu, uint8_t(0x0u));  // 00556C2C mov byte ptr [edx+0x96E], 0x00
    c.eax = R32(0x921E04u);  // 00556C33 mov eax, [0x00921E04]
    W8(c.eax + 0x960u, uint8_t(0x1u));  // 00556C38 mov byte ptr [eax+0x960], 0x01
    c.eax = R32(0x921E04u);  // 00556C3F mov eax, [0x00921E04]
    if (c.eax != c.ebp) {  // 00556C46 jz 0x00556C4D
        c.eax = c.eax + 0x4u;  // 00556C48 add eax, 0x04
        goto loc_00556C4F;  // 00556C4B jmp 0x00556C4F
    }
    c.eax = 0u;  // 00556C4D xor eax, eax
loc_00556C4F:
    c.esi = R32(c.eax);  // 00556C4F mov esi, [eax]
    Push(c, 0xCu);  // 00556C51 push 0x0C
    CallAt(c, R32(0x922928u), 0x00556C59);  // 00556C53 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00556C59 add esp, 0x04
    if (c.eax != c.ebp) {  // 00556C5E jz 0x00556C72
        W32(c.eax, 0x7F5BA0u);  // 00556C60 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x549850u);  // 00556C66 mov dword ptr [eax+0x04], 0x549850
        W32(c.eax + 0x8u, c.esi);  // 00556C6D mov [eax+0x08], esi
        goto loc_00556C74;  // 00556C70 jmp 0x00556C74
    }
    c.eax = 0u;  // 00556C72 xor eax, eax
loc_00556C74:
    Push(c, c.ebp);  // 00556C74 push ebp
    Push(c, c.eax);  // 00556C75 push eax
    Push(c, c.esi);  // 00556C76 push esi
    Push(c, c.ebp);  // 00556C77 push ebp
    Push(c, c.ebp);  // 00556C78 push ebp
    Push(c, c.ebp);  // 00556C79 push ebp
    CallAt(c, R32(0x92216Cu), 0x00556C80);  // 00556C7A call [0x0092216C]
    Push(c, 0x3DCCCCCDu);  // 00556C80 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x00556C8A);  // 00556C85 call 0x0011E4F0
    c.eax = R32(0x921E04u);  // 00556C8A mov eax, [0x00921E04]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x938u)));  // 00556C8F mov cl, byte ptr [eax+0x938]
    c.esp = c.esp + 0x1Cu;  // 00556C95 add esp, 0x1C
    ua = (c.ecx & 0xFF);
    c.edi = 0x5391E0u;  // 00556C9A mov edi, 0x5391E0
    if (ua == 0) goto loc_00556D53;  // 00556C9F jz 0x00556D53
    W8(c.eax + 0x938u, uint8_t(0x1u));  // 00556CA5 mov byte ptr [eax+0x938], 0x01
    c.eax = R32(0x921E04u);  // 00556CAC mov eax, [0x00921E04]
    W32(c.eax + 0x850u, R32(c.eax + 0x850u) + 1u);  // 00556CB1 inc [eax+0x850]
    c.eax = R32(0x921E04u);  // 00556CB7 mov eax, [0x00921E04]
    c.edx = R32(c.eax + 0x8F0u);  // 00556CBC mov edx, [eax+0x8F0]
    c.edx = c.edx + 1u;  // 00556CC2 inc edx
    Push(c, 0x8027ECu);  // 00556CC3 push 0x8027EC
    c.ecx = c.esp + 0x18u;  // 00556CC8 lea ecx, [esp+0x18]
    W32(c.eax + 0x8F0u, c.edx);  // 00556CCC mov [eax+0x8F0], edx
    CallAt(c, 0x0011EB50, 0x00556CD7);  // 00556CD2 call 0x0011EB50
    c.esi = R32(0x921E04u);  // 00556CD7 mov esi, [0x00921E04]
    c.eax = R32(c.esi + 0x8B8u);  // 00556CDD mov eax, [esi+0x8B8]
    c.esi = c.esi + 0x8B0u;  // 00556CE3 add esi, 0x8B0
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x5Cu, 0x7u);  // 00556CEB mov dword ptr [esp+0x5C], 0x07
    if (ua <= ub) {  // 00556CF3 jnbe 0x00556CFF
        Push(c, 0x4u);  // 00556CF5 push 0x04
        Push(c, c.ebx);  // 00556CF7 push ebx
        c.ecx = c.esi;  // 00556CF8 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00556CFF);  // 00556CFA call 0x00015A90
    }
    c.ecx = R32(0x921E04u);  // 00556CFF mov ecx, [0x00921E04]
    c.eax = R32(c.ecx + 0x90Cu);  // 00556D05 mov eax, [ecx+0x90C]
    c.esi = R32(c.esi);  // 00556D0B mov esi, [esi]
    c.ecx = R32(c.esi);  // 00556D0D mov ecx, [esi]
    Push(c, c.eax);  // 00556D0F push eax
    c.edx = c.esp + 0x18u;  // 00556D10 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00556D14 push edx
    Push(c, c.ecx);  // 00556D15 push ecx
    CallAt(c, R32(0x922548u), 0x00556D1C);  // 00556D16 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 00556D1C add esp, 0x0C
    c.ecx = c.esp + 0x14u;  // 00556D1F lea ecx, [esp+0x14]
    W32(c.esp + 0x5Cu, 0xFFFFFFFFu);  // 00556D23 mov dword ptr [esp+0x5C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00556D30);  // 00556D2B call 0x0011D640
    c.eax = R32(0x921E04u);  // 00556D30 mov eax, [0x00921E04]
    if (c.eax != c.ebp) {  // 00556D37 jz 0x00556D3E
        c.eax = c.eax + 0x4u;  // 00556D39 add eax, 0x04
        goto loc_00556D40;  // 00556D3C jmp 0x00556D40
    }
    c.eax = 0u;  // 00556D3E xor eax, eax
loc_00556D40:
    c.eax = R32(c.eax);  // 00556D40 mov eax, [eax]
    Push(c, 0x5B5BA628u);  // 00556D42 push 0x5B5BA628
    Push(c, c.eax);  // 00556D47 push eax
    CallAt(c, R32(0x9221A4u), 0x00556D4E);  // 00556D48 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 00556D4E add esp, 0x08
    goto loc_00556D9D;  // 00556D51 jmp 0x00556D9D
loc_00556D53:
    c.esi = c.eax + 0x8B0u;  // 00556D53 lea esi, [eax+0x8B0]
    if (R32(c.esi + 0x8u) <= c.ebp) {  // 00556D5C jnbe 0x00556D68
        Push(c, 0x4u);  // 00556D5E push 0x04
        Push(c, c.ebx);  // 00556D60 push ebx
        c.ecx = c.esi;  // 00556D61 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00556D68);  // 00556D63 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 00556D68 mov esi, [esi]
    c.esi = R32(c.esi);  // 00556D6A mov esi, [esi]
    Push(c, 0x10u);  // 00556D6C push 0x10
    CallAt(c, R32(0x922928u), 0x00556D74);  // 00556D6E call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00556D74 add esp, 0x04
    if (c.eax != c.ebp) {  // 00556D79 jz 0x00556D8C
        W32(c.eax, 0x7F4A1Cu);  // 00556D7B mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, c.edi);  // 00556D81 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 00556D84 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ebp);  // 00556D87 mov [eax+0x0C], ebp
        goto loc_00556D8E;  // 00556D8A jmp 0x00556D8E
    }
    c.eax = 0u;  // 00556D8C xor eax, eax
loc_00556D8E:
    Push(c, c.ebp);  // 00556D8E push ebp
    Push(c, c.eax);  // 00556D8F push eax
    Push(c, c.esi);  // 00556D90 push esi
    Push(c, c.ebp);  // 00556D91 push ebp
    Push(c, c.ebp);  // 00556D92 push ebp
    Push(c, c.ebp);  // 00556D93 push ebp
    CallAt(c, R32(0x92216Cu), 0x00556D9A);  // 00556D94 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00556D9A add esp, 0x18
loc_00556D9D:
    Push(c, 0x3DCCCCCDu);  // 00556D9D push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x00556DA7);  // 00556DA2 call 0x0011E4F0
    c.eax = R32(0x921E04u);  // 00556DA7 mov eax, [0x00921E04]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x9A4u)));  // 00556DAC mov cl, byte ptr [eax+0x9A4]
    c.esp = c.esp + 0x4u;  // 00556DB2 add esp, 0x04
    if ((c.ecx & 0xFF) == 0) goto loc_00556E6F;  // 00556DB7 jz 0x00556E6F
    W8(c.eax + 0x9A4u, uint8_t(0x1u));  // 00556DBD mov byte ptr [eax+0x9A4], 0x01
    c.eax = R32(0x921E04u);  // 00556DC4 mov eax, [0x00921E04]
    W32(c.eax + 0x850u, R32(c.eax + 0x850u) + 1u);  // 00556DC9 inc [eax+0x850]
    c.eax = R32(0x921E04u);  // 00556DCF mov eax, [0x00921E04]
    c.edx = R32(c.eax + 0x8F0u);  // 00556DD4 mov edx, [eax+0x8F0]
    c.edx = c.edx + 1u;  // 00556DDA inc edx
    Push(c, 0x8027ECu);  // 00556DDB push 0x8027EC
    c.ecx = c.esp + 0x18u;  // 00556DE0 lea ecx, [esp+0x18]
    W32(c.eax + 0x8F0u, c.edx);  // 00556DE4 mov [eax+0x8F0], edx
    CallAt(c, 0x0011EB50, 0x00556DEF);  // 00556DEA call 0x0011EB50
    c.esi = R32(0x921E04u);  // 00556DEF mov esi, [0x00921E04]
    c.eax = R32(c.esi + 0x8B8u);  // 00556DF5 mov eax, [esi+0x8B8]
    c.esi = c.esi + 0x8B0u;  // 00556DFB add esi, 0x8B0
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x5Cu, 0x8u);  // 00556E03 mov dword ptr [esp+0x5C], 0x08
    if (ua <= ub) {  // 00556E0B jnbe 0x00556E18
        Push(c, 0x5u);  // 00556E0D push 0x05
        Push(c, 0x2u);  // 00556E0F push 0x02
        c.ecx = c.esi;  // 00556E11 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00556E18);  // 00556E13 call 0x00015A90
    }
    c.ecx = R32(0x921E04u);  // 00556E18 mov ecx, [0x00921E04]
    c.eax = R32(c.esi);  // 00556E1E mov eax, [esi]
    c.ecx = R32(c.ecx + 0x90Cu);  // 00556E20 mov ecx, [ecx+0x90C]
    Push(c, c.ecx);  // 00556E26 push ecx
    c.eax = c.eax + 0x4u;  // 00556E27 add eax, 0x04
    c.eax = R32(c.eax);  // 00556E2A mov eax, [eax]
    c.edx = c.esp + 0x18u;  // 00556E2C lea edx, [esp+0x18]
    Push(c, c.edx);  // 00556E30 push edx
    Push(c, c.eax);  // 00556E31 push eax
    CallAt(c, R32(0x922548u), 0x00556E38);  // 00556E32 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 00556E38 add esp, 0x0C
    c.ecx = c.esp + 0x14u;  // 00556E3B lea ecx, [esp+0x14]
    W32(c.esp + 0x5Cu, 0xFFFFFFFFu);  // 00556E3F mov dword ptr [esp+0x5C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00556E4C);  // 00556E47 call 0x0011D640
    c.eax = R32(0x921E04u);  // 00556E4C mov eax, [0x00921E04]
    if (c.eax != c.ebp) {  // 00556E53 jz 0x00556E5A
        c.eax = c.eax + 0x4u;  // 00556E55 add eax, 0x04
        goto loc_00556E5C;  // 00556E58 jmp 0x00556E5C
    }
    c.eax = 0u;  // 00556E5A xor eax, eax
loc_00556E5C:
    c.eax = R32(c.eax);  // 00556E5C mov eax, [eax]
    Push(c, 0x5B5BA628u);  // 00556E5E push 0x5B5BA628
    Push(c, c.eax);  // 00556E63 push eax
    CallAt(c, R32(0x9221A4u), 0x00556E6A);  // 00556E64 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 00556E6A add esp, 0x08
    goto loc_00556EBE;  // 00556E6D jmp 0x00556EBE
loc_00556E6F:
    c.esi = c.eax + 0x8B0u;  // 00556E6F lea esi, [eax+0x8B0]
    if (R32(c.esi + 0x8u) <= c.ebx) {  // 00556E78 jnbe 0x00556E85
        Push(c, 0x5u);  // 00556E7A push 0x05
        Push(c, 0x2u);  // 00556E7C push 0x02
        c.ecx = c.esi;  // 00556E7E mov ecx, esi
        CallAt(c, 0x00015A90, 0x00556E85);  // 00556E80 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00556E85 mov eax, [esi]
    c.esi = R32(c.eax + 0x4u);  // 00556E87 mov esi, [eax+0x04]
    c.eax = c.eax + 0x4u;  // 00556E8A add eax, 0x04
    Push(c, 0x10u);  // 00556E8D push 0x10
    CallAt(c, R32(0x922928u), 0x00556E95);  // 00556E8F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00556E95 add esp, 0x04
    if (c.eax != c.ebp) {  // 00556E9A jz 0x00556EAD
        W32(c.eax, 0x7F4A1Cu);  // 00556E9C mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, c.edi);  // 00556EA2 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 00556EA5 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ebx);  // 00556EA8 mov [eax+0x0C], ebx
        goto loc_00556EAF;  // 00556EAB jmp 0x00556EAF
    }
    c.eax = 0u;  // 00556EAD xor eax, eax
loc_00556EAF:
    Push(c, c.ebp);  // 00556EAF push ebp
    Push(c, c.eax);  // 00556EB0 push eax
    Push(c, c.esi);  // 00556EB1 push esi
    Push(c, c.ebp);  // 00556EB2 push ebp
    Push(c, c.ebp);  // 00556EB3 push ebp
    Push(c, c.ebp);  // 00556EB4 push ebp
    CallAt(c, R32(0x92216Cu), 0x00556EBB);  // 00556EB5 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00556EBB add esp, 0x18
loc_00556EBE:
    c.eax = R32(0x921E04u);  // 00556EBE mov eax, [0x00921E04]
    if (int32_t(R32(c.eax + 0x8F0u)) < int32_t(0x2u)) goto loc_00556F01;  // 00556ECA jl 0x00556F01
    Push(c, 0x3DCCCCCDu);  // 00556ECC push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x00556ED6);  // 00556ED1 call 0x0011E4F0
    c.eax = R32(0x921E04u);  // 00556ED6 mov eax, [0x00921E04]
    c.esp = c.esp + 0x4u;  // 00556EDB add esp, 0x04
    if (c.eax != c.ebp) {  // 00556EE0 jz 0x00556EE7
        c.eax = c.eax + 0x4u;  // 00556EE2 add eax, 0x04
        goto loc_00556EE9;  // 00556EE5 jmp 0x00556EE9
    }
    c.eax = 0u;  // 00556EE7 xor eax, eax
loc_00556EE9:
    c.eax = R32(c.eax);  // 00556EE9 mov eax, [eax]
    Push(c, 0x5B5BA628u);  // 00556EEB push 0x5B5BA628
    Push(c, c.eax);  // 00556EF0 push eax
    CallAt(c, R32(0x9221A4u), 0x00556EF7);  // 00556EF1 call [0x009221A4]
    c.eax = R32(0x921E04u);  // 00556EF7 mov eax, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 00556EFC add esp, 0x08
    goto loc_00556F0F;  // 00556EFF jmp 0x00556F0F
loc_00556F01:
    CallAt(c, 0x005424E0, 0x00556F06);  // 00556F01 call 0x005424E0
    c.eax = R32(0x921E04u);  // 00556F06 mov eax, [0x00921E04]
    goto loc_00556F0F;  // 00556F0B jmp 0x00556F0F
loc_00556F0D:
    c.ebp = 0u;  // 00556F0D xor ebp, ebp
loc_00556F0F:
    c.ecx = R32(c.eax + 0x850u);  // 00556F0F mov ecx, [eax+0x850]
    c.esi = R32(c.eax + 0x4u);  // 00556F15 mov esi, [eax+0x04]
    c.edx = 0u;  // 00556F18 xor edx, edx
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(0x2u)) ? 1u : 0u);  // 00556F1D setl dl
    c.ecx = c.edx;  // 00556F20 mov ecx, edx
    if (c.ecx != c.ebp) {  // 00556F24 jz 0x00556F47
        Push(c, 0xCu);  // 00556F26 push 0x0C
        CallAt(c, R32(0x922928u), 0x00556F2E);  // 00556F28 call [0x00922928]
        c.esp = c.esp + 0x4u;  // 00556F2E add esp, 0x04
        if (c.eax == c.ebp) goto loc_00556F8B;  // 00556F33 jz 0x00556F8B
        W32(c.eax, 0x7F5BA0u);  // 00556F35 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x544DE0u);  // 00556F3B mov dword ptr [eax+0x04], 0x544DE0
        W32(c.eax + 0x8u, c.esi);  // 00556F42 mov [eax+0x08], esi
        goto loc_00556F8D;  // 00556F45 jmp 0x00556F8D
    }
    LoadSS(c, 0, R32(0x83ECE8u));  // 00556F47 movss xmm0, dword ptr [0x0083ECE8]
    Push(c, 0x18u);  // 00556F4F push 0x18
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00556F51 movss [esp+0x1C], xmm0
    c.edi = c.eax + 0x8C0u;  // 00556F57 lea edi, [eax+0x8C0]
    CallAt(c, R32(0x922928u), 0x00556F63);  // 00556F5D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00556F63 add esp, 0x04
    if (c.eax == c.ebp) goto loc_00556F8B;  // 00556F68 jz 0x00556F8B
    c.edx = R32(c.esp + 0x18u);  // 00556F6A mov edx, [esp+0x18]
    W32(c.eax, 0x8023D4u);  // 00556F6E mov dword ptr [eax], 0x8023D4
    W32(c.eax + 0x4u, 0x53C8F0u);  // 00556F74 mov dword ptr [eax+0x04], 0x53C8F0
    W32(c.eax + 0x8u, c.esi);  // 00556F7B mov [eax+0x08], esi
    c.ecx = R32(c.edi);  // 00556F7E mov ecx, [edi]
    W32(c.eax + 0xCu, c.ecx);  // 00556F80 mov [eax+0x0C], ecx
    W32(c.eax + 0x10u, c.ebp);  // 00556F83 mov [eax+0x10], ebp
    W32(c.eax + 0x14u, c.edx);  // 00556F86 mov [eax+0x14], edx
    goto loc_00556F8D;  // 00556F89 jmp 0x00556F8D
loc_00556F8B:
    c.eax = 0u;  // 00556F8B xor eax, eax
loc_00556F8D:
    Push(c, c.ebp);  // 00556F8D push ebp
    Push(c, c.eax);  // 00556F8E push eax
    Push(c, c.esi);  // 00556F8F push esi
    Push(c, c.ebp);  // 00556F90 push ebp
    Push(c, c.ebp);  // 00556F91 push ebp
    Push(c, c.ebp);  // 00556F92 push ebp
    CallAt(c, R32(0x92216Cu), 0x00556F99);  // 00556F93 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00556F99 add esp, 0x18
    c.esi = 0u;  // 00556F9C xor esi, esi
    c.ebx = 0x9u;  // 00556F9E mov ebx, 0x09
loc_00556FA3:
    c.ebp = R32(0x921E04u);  // 00556FA3 mov ebp, [0x00921E04]
    c.eax = R32(c.ebp + 0x88Cu);  // 00556FA9 mov eax, [ebp+0x88C]
    c.ebp = c.ebp + 0x884u;  // 00556FAF add ebp, 0x884
    if (c.esi >= c.eax) {  // 00556FB7 jb 0x00556FC8
        c.eax = c.esi + 0x4u;  // 00556FB9 lea eax, [esi+0x04]
        Push(c, c.eax);  // 00556FBC push eax
        c.ecx = c.esi + 0x1u;  // 00556FBD lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 00556FC0 push ecx
        c.ecx = c.ebp;  // 00556FC1 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x00556FC8);  // 00556FC3 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 00556FC8 mov eax, [ebp]
    c.edi = c.esi * 4;  // 00556FCB lea edi, [esi*4]
    c.edx = R32(c.eax + c.edi * 1);  // 00556FD2 mov edx, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 00556FD5 add eax, edi
    Push(c, c.edx);  // 00556FD7 push edx
    CallAt(c, R32(0x922214u), 0x00556FDE);  // 00556FD8 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00556FDE add esp, 0x04
    if (c.eax == 0) goto loc_0055718A;  // 00556FE3 jz 0x0055718A
    c.ebp = R32(0x921E04u);  // 00556FE9 mov ebp, [0x00921E04]
    c.eax = R32(c.ebp + 0x88Cu);  // 00556FEF mov eax, [ebp+0x88C]
    c.ebp = c.ebp + 0x884u;  // 00556FF5 add ebp, 0x884
    if (c.esi >= c.eax) {  // 00556FFD jb 0x0055700E
        c.eax = c.esi + 0x4u;  // 00556FFF lea eax, [esi+0x04]
        Push(c, c.eax);  // 00557002 push eax
        c.ecx = c.esi + 0x1u;  // 00557003 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 00557006 push ecx
        c.ecx = c.ebp;  // 00557007 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x0055700E);  // 00557009 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 0055700E mov eax, [ebp]
    c.eax = c.eax + c.edi;  // 00557011 add eax, edi
    c.eax = R32(c.eax);  // 00557013 mov eax, [eax]
    Push(c, c.eax);  // 00557015 push eax
    CallAt(c, R32(0x922220u), 0x0055701C);  // 00557016 call [0x00922220]
    c.esp = c.esp + 0x4u;  // 0055701C add esp, 0x04
    if (c.eax == 0) goto loc_0055718A;  // 00557021 jz 0x0055718A
    c.ebp = R32(0x921E04u);  // 00557027 mov ebp, [0x00921E04]
    c.eax = R32(c.ebp + 0x88Cu);  // 0055702D mov eax, [ebp+0x88C]
    c.ebp = c.ebp + 0x884u;  // 00557033 add ebp, 0x884
    if (c.esi >= c.eax) {  // 0055703B jb 0x0055704C
        c.edx = c.esi + 0x4u;  // 0055703D lea edx, [esi+0x04]
        Push(c, c.edx);  // 00557040 push edx
        c.eax = c.esi + 0x1u;  // 00557041 lea eax, [esi+0x01]
        Push(c, c.eax);  // 00557044 push eax
        c.ecx = c.ebp;  // 00557045 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x0055704C);  // 00557047 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 0055704C mov eax, [ebp]
    c.eax = c.eax + c.edi;  // 0055704F add eax, edi
    c.eax = R32(c.eax);  // 00557051 mov eax, [eax]
    Push(c, c.eax);  // 00557053 push eax
    CallAt(c, R32(0x922210u), 0x0055705A);  // 00557054 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 0055705A add esp, 0x04
    if (c.eax == 0) goto loc_0055718A;  // 0055705F jz 0x0055718A
    Push(c, 0x82DDA8u);  // 00557065 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 0055706A lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00557073);  // 0055706E call 0x0011EB50
    Push(c, c.esi);  // 00557073 push esi
    c.ecx = c.esp + 0x1Cu;  // 00557074 lea ecx, [esp+0x1C]
    Push(c, 0x80286Cu);  // 00557078 push 0x80286C
    Push(c, c.ecx);  // 0055707D push ecx
    W32(c.esp + 0x68u, c.ebx);  // 0055707E mov [esp+0x68], ebx
    CallAt(c, 0x0011A7D0, 0x00557087);  // 00557082 call 0x0011A7D0
    Push(c, 0x0u);  // 00557087 push 0x00
    Push(c, 0x0u);  // 00557089 push 0x00
    c.edx = c.esp + 0x28u;  // 0055708B lea edx, [esp+0x28]
    Push(c, c.edx);  // 0055708F push edx
    Push(c, c.eax);  // 00557090 push eax
    W8(c.esp + 0x78u, uint8_t(0xAu));  // 00557091 mov byte ptr [esp+0x78], 0x0A
    CallAt(c, R32(0x9221CCu), 0x0055709C);  // 00557096 call [0x009221CC]
    c.esp = c.esp + 0x1Cu;  // 0055709C add esp, 0x1C
    if (c.eax == 0xFFFFFFFFu) {  // 005570A2 jnz 0x005570A6
        c.eax = 0u;  // 005570A4 xor eax, eax
    }
    c.ecx = c.esp + 0x18u;  // 005570A6 lea ecx, [esp+0x18]
    W32(c.esp + 0x20u, c.eax);  // 005570AA mov [esp+0x20], eax
    W8(c.esp + 0x5Cu, uint8_t((c.ebx & 0xFF)));  // 005570AE mov byte ptr [esp+0x5C], bl
    CallAt(c, 0x0011D640, 0x005570B7);  // 005570B2 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 005570B7 lea ecx, [esp+0x14]
    W32(c.esp + 0x5Cu, 0xFFFFFFFFu);  // 005570BB mov dword ptr [esp+0x5C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005570C8);  // 005570C3 call 0x0011D640
    c.ebp = R32(0x921E04u);  // 005570C8 mov ebp, [0x00921E04]
    c.eax = R32(c.ebp + 0x88Cu);  // 005570CE mov eax, [ebp+0x88C]
    c.ebp = c.ebp + 0x884u;  // 005570D4 add ebp, 0x884
    ua = c.esi; ub = c.eax;
    W32(c.esp + 0x1Cu, 0x1000u);  // 005570DC mov dword ptr [esp+0x1C], 0x1000
    if (ua >= ub) {  // 005570E4 jb 0x005570F5
        c.eax = c.esi + 0x4u;  // 005570E6 lea eax, [esi+0x04]
        Push(c, c.eax);  // 005570E9 push eax
        c.ecx = c.esi + 0x1u;  // 005570EA lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 005570ED push ecx
        c.ecx = c.ebp;  // 005570EE mov ecx, ebp
        CallAt(c, 0x00015A90, 0x005570F5);  // 005570F0 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 005570F5 mov eax, [ebp]
    c.edx = c.esp + 0x1Cu;  // 005570F8 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005570FC push edx
    c.edx = R32(c.eax + c.edi * 1);  // 005570FD mov edx, [eax+edi*1]
    c.ecx = c.esp + 0x24u;  // 00557100 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00557104 push ecx
    Push(c, c.ecx);  // 00557105 push ecx
    c.ecx = c.esp;  // 00557106 mov ecx, esp
    W32(c.esp + 0x38u, c.esp);  // 00557108 mov [esp+0x38], esp
    Push(c, 0x531B70u);  // 0055710C push 0x531B70
    Push(c, 0x0u);  // 00557111 push 0x00
    Push(c, 0x0u);  // 00557113 push 0x00
    c.eax = c.eax + c.edi;  // 00557115 add eax, edi
    Push(c, 0x0u);  // 00557117 push 0x00
    Push(c, 0x0u);  // 00557119 push 0x00
    W32(c.ecx, c.edx);  // 0055711B mov [ecx], edx
    CallAt(c, 0x005652E0, 0x00557122);  // 0055711D call 0x005652E0
    c.ebp = R32(0x921E04u);  // 00557122 mov ebp, [0x00921E04]
    c.eax = R32(c.ebp + 0x88Cu);  // 00557128 mov eax, [ebp+0x88C]
    c.ebp = c.ebp + 0x884u;  // 0055712E add ebp, 0x884
    c.esp = c.esp + 0x20u;  // 00557134 add esp, 0x20
    if (c.esi >= c.eax) {  // 00557139 jb 0x0055714A
        c.eax = c.esi + 0x4u;  // 0055713B lea eax, [esi+0x04]
        Push(c, c.eax);  // 0055713E push eax
        c.ecx = c.esi + 0x1u;  // 0055713F lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 00557142 push ecx
        c.ecx = c.ebp;  // 00557143 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x0055714A);  // 00557145 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 0055714A mov eax, [ebp]
    c.eax = c.eax + c.edi;  // 0055714D add eax, edi
    c.edi = R32(c.eax);  // 0055714F mov edi, [eax]
    Push(c, 0x10u);  // 00557151 push 0x10
    CallAt(c, R32(0x922928u), 0x00557159);  // 00557153 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00557159 add esp, 0x04
    if (c.eax != 0) {  // 0055715E jz 0x00557175
        W32(c.eax, 0x7F4A1Cu);  // 00557160 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x5357F0u);  // 00557166 mov dword ptr [eax+0x04], 0x5357F0
        W32(c.eax + 0x8u, c.edi);  // 0055716D mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 00557170 mov [eax+0x0C], esi
        goto loc_00557177;  // 00557173 jmp 0x00557177
    }
    c.eax = 0u;  // 00557175 xor eax, eax
loc_00557177:
    Push(c, 0x0u);  // 00557177 push 0x00
    Push(c, c.eax);  // 00557179 push eax
    Push(c, c.edi);  // 0055717A push edi
    Push(c, 0x0u);  // 0055717B push 0x00
    Push(c, 0x0u);  // 0055717D push 0x00
    Push(c, 0x0u);  // 0055717F push 0x00
    CallAt(c, R32(0x92216Cu), 0x00557187);  // 00557181 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00557187 add esp, 0x18
loc_0055718A:
    c.esi = c.esi + 1u;  // 0055718A inc esi
    c.eax = 0u;  // 0055718B xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(0x2u)) ? 1u : 0u);  // 00557190 setl al
    if (c.eax != 0) goto loc_00556FA3;  // 00557195 jnz 0x00556FA3
    c.eax = R32(0x921E04u);  // 0055719B mov eax, [0x00921E04]
    if (c.eax != 0) {  // 005571A2 jz 0x005571A9
        c.eax = c.eax + 0x4u;  // 005571A4 add eax, 0x04
        goto loc_005571AB;  // 005571A7 jmp 0x005571AB
    }
    c.eax = 0u;  // 005571A9 xor eax, eax
loc_005571AB:
    c.esi = R32(c.eax);  // 005571AB mov esi, [eax]
    Push(c, 0xCu);  // 005571AD push 0x0C
    CallAt(c, R32(0x922928u), 0x005571B5);  // 005571AF call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005571B5 add esp, 0x04
    if (c.eax != 0) {  // 005571BA jz 0x005571CE
        W32(c.eax, 0x7F5BA0u);  // 005571BC mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x535DC0u);  // 005571C2 mov dword ptr [eax+0x04], 0x535DC0
        W32(c.eax + 0x8u, c.esi);  // 005571C9 mov [eax+0x08], esi
        goto loc_005571D0;  // 005571CC jmp 0x005571D0
    }
    c.eax = 0u;  // 005571CE xor eax, eax
loc_005571D0:
    Push(c, 0x0u);  // 005571D0 push 0x00
    Push(c, c.eax);  // 005571D2 push eax
    Push(c, c.esi);  // 005571D3 push esi
    Push(c, 0x0u);  // 005571D4 push 0x00
    Push(c, 0x0u);  // 005571D6 push 0x00
    Push(c, 0x0u);  // 005571D8 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005571E0);  // 005571DA call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005571E0 add esp, 0x18
    Push(c, 0x82DDA8u);  // 005571E3 push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 005571E8 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x005571F1);  // 005571EC call 0x0011EB50
    c.ebx = 0xBu;  // 005571F1 mov ebx, 0x0B
    Push(c, 0x804060u);  // 005571F6 push 0x804060
    c.ecx = c.esp + 0x18u;  // 005571FB lea ecx, [esp+0x18]
    W32(c.esp + 0x60u, c.ebx);  // 005571FF mov [esp+0x60], ebx
    CallAt(c, 0x0011EB50, 0x00557208);  // 00557203 call 0x0011EB50
    Push(c, 0x0u);  // 00557208 push 0x00
    Push(c, 0x0u);  // 0055720A push 0x00
    c.edx = c.esp + 0x20u;  // 0055720C lea edx, [esp+0x20]
    Push(c, c.edx);  // 00557210 push edx
    c.eax = c.esp + 0x20u;  // 00557211 lea eax, [esp+0x20]
    Push(c, c.eax);  // 00557215 push eax
    W8(c.esp + 0x6Cu, uint8_t(0xCu));  // 00557216 mov byte ptr [esp+0x6C], 0x0C
    CallAt(c, R32(0x9221CCu), 0x00557221);  // 0055721B call [0x009221CC]
    c.esi = c.eax;  // 00557221 mov esi, eax
    c.esp = c.esp + 0x10u;  // 00557223 add esp, 0x10
    if (c.esi == 0xFFFFFFFFu) {  // 00557229 jnz 0x0055722D
        c.esi = 0u;  // 0055722B xor esi, esi
    }
    c.ecx = R32(0x921E04u);  // 0055722D mov ecx, [0x00921E04]
    c.edi = R32(c.ecx + 0x890u);  // 00557233 mov edi, [ecx+0x890]
    Push(c, 0x14u);  // 00557239 push 0x14
    CallAt(c, R32(0x922928u), 0x00557241);  // 0055723B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00557241 add esp, 0x04
    ua = c.eax;
    c.ebp = 0x400u;  // 00557246 mov ebp, 0x400
    if (ua != 0) {  // 0055724B jz 0x00557265
        W32(c.eax, 0x8023BCu);  // 0055724D mov dword ptr [eax], 0x8023BC
        W32(c.eax + 0x4u, 0x531B70u);  // 00557253 mov dword ptr [eax+0x04], 0x531B70
        W32(c.eax + 0x8u, c.edi);  // 0055725A mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 0055725D mov [eax+0x0C], esi
        W32(c.eax + 0x10u, c.ebp);  // 00557260 mov [eax+0x10], ebp
        goto loc_00557267;  // 00557263 jmp 0x00557267
    }
    c.eax = 0u;  // 00557265 xor eax, eax
loc_00557267:
    Push(c, 0x0u);  // 00557267 push 0x00
    Push(c, c.eax);  // 00557269 push eax
    Push(c, c.edi);  // 0055726A push edi
    Push(c, 0x0u);  // 0055726B push 0x00
    Push(c, 0x0u);  // 0055726D push 0x00
    Push(c, 0x0u);  // 0055726F push 0x00
    CallAt(c, R32(0x92216Cu), 0x00557277);  // 00557271 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00557277 add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 0055727A lea ecx, [esp+0x14]
    W8(c.esp + 0x5Cu, uint8_t((c.ebx & 0xFF)));  // 0055727E mov byte ptr [esp+0x5C], bl
    CallAt(c, 0x0011D640, 0x00557287);  // 00557282 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 00557287 lea ecx, [esp+0x18]
    W32(c.esp + 0x5Cu, 0xFFFFFFFFu);  // 0055728B mov dword ptr [esp+0x5C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00557298);  // 00557293 call 0x0011D640
    Push(c, 0x82DDA8u);  // 00557298 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 0055729D lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005572A6);  // 005572A1 call 0x0011EB50
    c.ebx = 0xDu;  // 005572A6 mov ebx, 0x0D
    Push(c, 0x804040u);  // 005572AB push 0x804040
    c.ecx = c.esp + 0x1Cu;  // 005572B0 lea ecx, [esp+0x1C]
    W32(c.esp + 0x60u, c.ebx);  // 005572B4 mov [esp+0x60], ebx
    CallAt(c, 0x0011EB50, 0x005572BD);  // 005572B8 call 0x0011EB50
    Push(c, 0x0u);  // 005572BD push 0x00
    Push(c, 0x0u);  // 005572BF push 0x00
    c.edx = c.esp + 0x1Cu;  // 005572C1 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005572C5 push edx
    c.eax = c.esp + 0x24u;  // 005572C6 lea eax, [esp+0x24]
    Push(c, c.eax);  // 005572CA push eax
    W8(c.esp + 0x6Cu, uint8_t(0xEu));  // 005572CB mov byte ptr [esp+0x6C], 0x0E
    CallAt(c, R32(0x9221CCu), 0x005572D6);  // 005572D0 call [0x009221CC]
    c.esi = c.eax;  // 005572D6 mov esi, eax
    c.esp = c.esp + 0x10u;  // 005572D8 add esp, 0x10
    if (c.esi == 0xFFFFFFFFu) {  // 005572DE jnz 0x005572E2
        c.esi = 0u;  // 005572E0 xor esi, esi
    }
    c.ecx = R32(0x921E04u);  // 005572E2 mov ecx, [0x00921E04]
    c.edi = R32(c.ecx + 0x848u);  // 005572E8 mov edi, [ecx+0x848]
    Push(c, 0x14u);  // 005572EE push 0x14
    CallAt(c, R32(0x922928u), 0x005572F6);  // 005572F0 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005572F6 add esp, 0x04
    if (c.eax != 0) {  // 005572FB jz 0x00557315
        W32(c.eax, 0x8023BCu);  // 005572FD mov dword ptr [eax], 0x8023BC
        W32(c.eax + 0x4u, 0x531B70u);  // 00557303 mov dword ptr [eax+0x04], 0x531B70
        W32(c.eax + 0x8u, c.edi);  // 0055730A mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 0055730D mov [eax+0x0C], esi
        W32(c.eax + 0x10u, c.ebp);  // 00557310 mov [eax+0x10], ebp
        goto loc_00557317;  // 00557313 jmp 0x00557317
    }
    c.eax = 0u;  // 00557315 xor eax, eax
loc_00557317:
    Push(c, 0x0u);  // 00557317 push 0x00
    Push(c, c.eax);  // 00557319 push eax
    Push(c, c.edi);  // 0055731A push edi
    Push(c, 0x0u);  // 0055731B push 0x00
    Push(c, 0x0u);  // 0055731D push 0x00
    Push(c, 0x0u);  // 0055731F push 0x00
    CallAt(c, R32(0x92216Cu), 0x00557327);  // 00557321 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00557327 add esp, 0x18
    c.ecx = c.esp + 0x18u;  // 0055732A lea ecx, [esp+0x18]
    W8(c.esp + 0x5Cu, uint8_t((c.ebx & 0xFF)));  // 0055732E mov byte ptr [esp+0x5C], bl
    CallAt(c, 0x0011D640, 0x00557337);  // 00557332 call 0x0011D640
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 00557337 or ebx, 0xFFFFFFFF
    c.ecx = c.esp + 0x14u;  // 0055733A lea ecx, [esp+0x14]
    W32(c.esp + 0x5Cu, c.ebx);  // 0055733E mov [esp+0x5C], ebx
    CallAt(c, 0x0011D640, 0x00557347);  // 00557342 call 0x0011D640
    c.eax = R32(0x921E04u);  // 00557347 mov eax, [0x00921E04]
    if (c.eax != 0) {  // 0055734E jz 0x00557355
        c.ecx = c.eax + 0x4u;  // 00557350 lea ecx, [eax+0x04]
        goto loc_00557357;  // 00557353 jmp 0x00557357
    }
    c.ecx = 0u;  // 00557355 xor ecx, ecx
loc_00557357:
    LoadSS(c, 0, R32(0x83EB98u));  // 00557357 movss xmm0, dword ptr [0x0083EB98]
    c.esi = R32(c.ecx);  // 0055735F mov esi, [ecx]
    Push(c, 0x18u);  // 00557361 push 0x18
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00557363 movss [esp+0x24], xmm0
    c.edi = c.eax + 0x8C0u;  // 00557369 lea edi, [eax+0x8C0]
    CallAt(c, R32(0x922928u), 0x00557375);  // 0055736F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00557375 add esp, 0x04
    if (c.eax != 0) {  // 0055737A jz 0x005573A1
        c.ecx = R32(c.esp + 0x20u);  // 0055737C mov ecx, [esp+0x20]
        W32(c.eax, 0x8023D4u);  // 00557380 mov dword ptr [eax], 0x8023D4
        W32(c.eax + 0x4u, 0x53C8F0u);  // 00557386 mov dword ptr [eax+0x04], 0x53C8F0
        W32(c.eax + 0x8u, c.esi);  // 0055738D mov [eax+0x08], esi
        c.edx = R32(c.edi);  // 00557390 mov edx, [edi]
        W32(c.eax + 0xCu, c.edx);  // 00557392 mov [eax+0x0C], edx
        W32(c.eax + 0x10u, 0x1u);  // 00557395 mov dword ptr [eax+0x10], 0x01
        W32(c.eax + 0x14u, c.ecx);  // 0055739C mov [eax+0x14], ecx
        goto loc_005573A3;  // 0055739F jmp 0x005573A3
    }
    c.eax = 0u;  // 005573A1 xor eax, eax
loc_005573A3:
    Push(c, 0x0u);  // 005573A3 push 0x00
    Push(c, c.eax);  // 005573A5 push eax
    Push(c, c.esi);  // 005573A6 push esi
    Push(c, 0x0u);  // 005573A7 push 0x00
    Push(c, 0x0u);  // 005573A9 push 0x00
    Push(c, 0x0u);  // 005573AB push 0x00
    CallAt(c, R32(0x92216Cu), 0x005573B3);  // 005573AD call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005573B3 add esp, 0x18
    Push(c, 0x8046ECu);  // 005573B6 push 0x8046EC
    c.ecx = c.esp + 0x1Cu;  // 005573BB lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x005573C4);  // 005573BF call 0x0011EB50
    Push(c, 0x0u);  // 005573C4 push 0x00
    Push(c, 0x0u);  // 005573C6 push 0x00
    Push(c, 0x0u);  // 005573C8 push 0x00
    c.edx = c.esp + 0x24u;  // 005573CA lea edx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 005573CE push 0xD786B4C
    Push(c, c.edx);  // 005573D3 push edx
    W32(c.esp + 0x70u, 0xFu);  // 005573D4 mov dword ptr [esp+0x70], 0x0F
    CallAt(c, R32(0x9221C4u), 0x005573E2);  // 005573DC call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005573E2 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 005573E5 lea ecx, [esp+0x18]
    c.esi = c.eax;  // 005573E9 mov esi, eax
    W32(c.esp + 0x5Cu, c.ebx);  // 005573EB mov [esp+0x5C], ebx
    CallAt(c, 0x0011D640, 0x005573F4);  // 005573EF call 0x0011D640
    Push(c, c.ecx);  // 005573F4 push ecx
    c.eax = c.esp;  // 005573F5 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 005573F7 mov [esp+0x30], esp
    W32(c.eax, c.esi);  // 005573FB mov [eax], esi
    CallAt(c, 0x00545240, 0x00557402);  // 005573FD call 0x00545240
    c.ecx = c.esp;  // 00557402 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 00557404 mov [esp+0x30], esp
    Push(c, 0x8028C4u);  // 00557408 push 0x8028C4
    CallAt(c, 0x0011EB50, 0x00557412);  // 0055740D call 0x0011EB50
    c.eax = c.esp + 0x30u;  // 00557412 lea eax, [esp+0x30]
    Push(c, c.eax);  // 00557416 push eax
    CallAt(c, 0x001AA3B0, 0x0055741C);  // 00557417 call 0x001AA3B0
    c.ecx = R32(c.eax);  // 0055741C mov ecx, [eax]
    c.edx = R32(0x921E04u);  // 0055741E mov edx, [0x00921E04]
    W32(c.esp + 0x18u, c.ecx);  // 00557424 mov [esp+0x18], ecx
    c.eax = R32(c.edx + 0x7F8u);  // 00557428 mov eax, [edx+0x7F8]
    c.ecx = c.esp + 0x18u;  // 0055742E lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00557432 push ecx
    Push(c, c.eax);  // 00557433 push eax
    CallAt(c, R32(0x922618u), 0x0055743A);  // 00557434 call [0x00922618]
    c.esp = c.esp + 0xCu;  // 0055743A add esp, 0x0C
    c.ecx = c.esp;  // 0055743D mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0055743F mov [esp+0x30], esp
    Push(c, 0x8028CCu);  // 00557443 push 0x8028CC
    CallAt(c, 0x0011EB50, 0x0055744D);  // 00557448 call 0x0011EB50
    CallAt(c, 0x001A7A00, 0x00557452);  // 0055744D call 0x001A7A00
    c.ecx = c.esp;  // 00557452 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 00557454 mov [esp+0x30], esp
    Push(c, 0x8028C4u);  // 00557458 push 0x8028C4
    CallAt(c, 0x0011EB50, 0x00557462);  // 0055745D call 0x0011EB50
    CallAt(c, 0x001A7A00, 0x00557467);  // 00557462 call 0x001A7A00
    c.eax = R32(0x921E04u);  // 00557467 mov eax, [0x00921E04]
    c.esp = c.esp + 0x4u;  // 0055746C add esp, 0x04
    if (c.eax != 0) {  // 00557471 jz 0x00557478
        c.eax = c.eax + 0x4u;  // 00557473 add eax, 0x04
        goto loc_0055747A;  // 00557476 jmp 0x0055747A
    }
    c.eax = 0u;  // 00557478 xor eax, eax
loc_0055747A:
    c.esi = R32(c.eax);  // 0055747A mov esi, [eax]
    Push(c, 0xCu);  // 0055747C push 0x0C
    CallAt(c, R32(0x922928u), 0x00557484);  // 0055747E call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00557484 add esp, 0x04
    if (c.eax != 0) {  // 00557489 jz 0x0055749D
        W32(c.eax, 0x7F5BA0u);  // 0055748B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5452C0u);  // 00557491 mov dword ptr [eax+0x04], 0x5452C0
        W32(c.eax + 0x8u, c.esi);  // 00557498 mov [eax+0x08], esi
        goto loc_0055749F;  // 0055749B jmp 0x0055749F
    }
    c.eax = 0u;  // 0055749D xor eax, eax
loc_0055749F:
    Push(c, 0x0u);  // 0055749F push 0x00
    Push(c, c.eax);  // 005574A1 push eax
    Push(c, c.esi);  // 005574A2 push esi
    Push(c, 0x0u);  // 005574A3 push 0x00
    Push(c, 0x0u);  // 005574A5 push 0x00
    Push(c, 0x0u);  // 005574A7 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005574AF);  // 005574A9 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005574AF add esp, 0x18
    Push(c, 0x8046E0u);  // 005574B2 push 0x8046E0
    c.ecx = c.esp + 0x1Cu;  // 005574B7 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x005574C0);  // 005574BB call 0x0011EB50
    Push(c, c.ecx);  // 005574C0 push ecx
    W32(c.esp + 0x30u, c.esp);  // 005574C1 mov [esp+0x30], esp
    c.esi = c.esp;  // 005574C5 mov esi, esp
    Push(c, 0x0u);  // 005574C7 push 0x00
    Push(c, 0x0u);  // 005574C9 push 0x00
    Push(c, 0x0u);  // 005574CB push 0x00
    c.edx = c.esp + 0x28u;  // 005574CD lea edx, [esp+0x28]
    Push(c, 0x93C97595u);  // 005574D1 push 0x93C97595
    Push(c, c.edx);  // 005574D6 push edx
    W32(c.esp + 0x74u, 0x10u);  // 005574D7 mov dword ptr [esp+0x74], 0x10
    CallAt(c, R32(0x9221C4u), 0x005574E5);  // 005574DF call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005574E5 add esp, 0x14
    W32(c.esi, c.eax);  // 005574E8 mov [esi], eax
    CallAt(c, 0x0019B940, 0x005574EF);  // 005574EA call 0x0019B940
    c.esp = c.esp + 0x4u;  // 005574EF add esp, 0x04
    c.ecx = c.esp + 0x18u;  // 005574F2 lea ecx, [esp+0x18]
    W32(c.esp + 0x5Cu, c.ebx);  // 005574F6 mov [esp+0x5C], ebx
    CallAt(c, 0x0011D640, 0x005574FF);  // 005574FA call 0x0011D640
    c.eax = R32(0x921E04u);  // 005574FF mov eax, [0x00921E04]
    W8(c.eax + 0x908u, uint8_t(0x0u));  // 00557504 mov byte ptr [eax+0x908], 0x00
    c.ecx = R32(0x921E04u);  // 0055750B mov ecx, [0x00921E04]
    W8(c.ecx + 0x870u, uint8_t(0x0u));  // 00557511 mov byte ptr [ecx+0x870], 0x00
    c.edx = R32(0x921E04u);  // 00557518 mov edx, [0x00921E04]
    W8(c.edx + 0x8F4u, uint8_t(0x0u));  // 0055751E mov byte ptr [edx+0x8F4], 0x00
    c.eax = R32(0x921E04u);  // 00557525 mov eax, [0x00921E04]
    if (c.eax != 0) {  // 0055752C jz 0x00557533
        c.eax = c.eax + 0x4u;  // 0055752E add eax, 0x04
        goto loc_00557535;  // 00557531 jmp 0x00557535
    }
    c.eax = 0u;  // 00557533 xor eax, eax
loc_00557535:
    c.esi = R32(c.eax);  // 00557535 mov esi, [eax]
    Push(c, 0xCu);  // 00557537 push 0x0C
    CallAt(c, R32(0x922928u), 0x0055753F);  // 00557539 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0055753F add esp, 0x04
    if (c.eax != 0) {  // 00557544 jz 0x00557558
        W32(c.eax, 0x7F5BA0u);  // 00557546 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x54ACB0u);  // 0055754C mov dword ptr [eax+0x04], 0x54ACB0
        W32(c.eax + 0x8u, c.esi);  // 00557553 mov [eax+0x08], esi
        goto loc_0055755A;  // 00557556 jmp 0x0055755A
    }
    c.eax = 0u;  // 00557558 xor eax, eax
loc_0055755A:
    Push(c, 0x0u);  // 0055755A push 0x00
    Push(c, c.eax);  // 0055755C push eax
    Push(c, c.esi);  // 0055755D push esi
    Push(c, 0x0u);  // 0055755E push 0x00
    Push(c, 0x0u);  // 00557560 push 0x00
    Push(c, 0x0u);  // 00557562 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0055756A);  // 00557564 call [0x0092216C]
    c.eax = R32(0x921E04u);  // 0055756A mov eax, [0x00921E04]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x908u)));  // 0055756F mov cl, byte ptr [eax+0x908]
    c.esp = c.esp + 0x18u;  // 00557575 add esp, 0x18
    if ((c.ecx & 0xFF) != 0) goto loc_005575A3;  // 0055757A jnz 0x005575A3
    c.esp = c.esp;  // 0055757C lea esp, [esp]
loc_00557580:
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x870u)));  // 00557580 mov cl, byte ptr [eax+0x870]
    if ((c.ecx & 0xFF) != 0) goto loc_005575A3;  // 00557588 jnz 0x005575A3
    Push(c, 0x0u);  // 0055758A push 0x00
    CallAt(c, 0x0011E540, 0x00557591);  // 0055758C call 0x0011E540
    c.eax = R32(0x921E04u);  // 00557591 mov eax, [0x00921E04]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x908u)));  // 00557596 mov cl, byte ptr [eax+0x908]
    c.esp = c.esp + 0x4u;  // 0055759C add esp, 0x04
    if ((c.ecx & 0xFF) == 0) goto loc_00557580;  // 005575A1 jz 0x00557580
loc_005575A3:
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x8F4u)));  // 005575A3 mov cl, byte ptr [eax+0x8F4]
    if ((c.ecx & 0xFF) != 0) goto loc_005575C9;  // 005575AB jnz 0x005575C9
    c.ecx = c.ecx;  // 005575AD lea ecx, [ecx]
loc_005575B0:
    Push(c, 0x0u);  // 005575B0 push 0x00
    CallAt(c, 0x0011E540, 0x005575B7);  // 005575B2 call 0x0011E540
    c.eax = R32(0x921E04u);  // 005575B7 mov eax, [0x00921E04]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x8F4u)));  // 005575BC mov cl, byte ptr [eax+0x8F4]
    c.esp = c.esp + 0x4u;  // 005575C2 add esp, 0x04
    if ((c.ecx & 0xFF) == 0) goto loc_005575B0;  // 005575C7 jz 0x005575B0
loc_005575C9:
    c.ecx = c.esp + 0x2Cu;  // 005575C9 lea ecx, [esp+0x2C]
    Push(c, 0x8025C8u);  // 005575CD push 0x8025C8
    Push(c, c.ecx);  // 005575D2 push ecx
    CallAt(c, 0x0011D890, 0x005575D8);  // 005575D3 call 0x0011D890
    c.eax = R32(c.eax);  // 005575D8 mov eax, [eax]
    c.edx = R32(c.esp + 0x2Cu);  // 005575DA mov edx, [esp+0x2C]
    Push(c, c.eax);  // 005575DE push eax
    Push(c, 0xE2A210CFu);  // 005575DF push 0xE2A210CF
    Push(c, c.edx);  // 005575E4 push edx
    CallAt(c, R32(0x9221C0u), 0x005575EB);  // 005575E5 call [0x009221C0]
    c.eax = c.esp + 0x40u;  // 005575EB lea eax, [esp+0x40]
    Push(c, 0x802618u);  // 005575EF push 0x802618
    Push(c, c.eax);  // 005575F4 push eax
    CallAt(c, 0x0011D890, 0x005575FA);  // 005575F5 call 0x0011D890
    c.eax = R32(c.eax);  // 005575FA mov eax, [eax]
    c.ecx = R32(c.esp + 0x44u);  // 005575FC mov ecx, [esp+0x44]
    Push(c, c.eax);  // 00557600 push eax
    Push(c, 0xE2A210CFu);  // 00557601 push 0xE2A210CF
    Push(c, c.ecx);  // 00557606 push ecx
    CallAt(c, R32(0x9221C0u), 0x0055760D);  // 00557607 call [0x009221C0]
    c.ecx = R32(0x921E04u);  // 0055760D mov ecx, [0x00921E04]
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x908u)));  // 00557613 mov al, byte ptr [ecx+0x908]
    c.esp = c.esp + 0x28u;  // 00557619 add esp, 0x28
    if ((c.eax & 0xFF) == 0) goto loc_005576B5;  // 0055761E jz 0x005576B5
    c.xmm[0] = X86Xmm{};  // 00557624 xorps xmm0, xmm0
    c.esi = R32(c.ecx + 0x4u);  // 00557627 mov esi, [ecx+0x04]
    Push(c, 0x18u);  // 0055762A push 0x18
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0055762C movss [esp+0x2C], xmm0
    c.edi = c.ecx + 0x8C0u;  // 00557632 lea edi, [ecx+0x8C0]
    CallAt(c, R32(0x922928u), 0x0055763E);  // 00557638 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0055763E add esp, 0x04
    if (c.eax != 0) {  // 00557643 jz 0x0055766A
        c.ecx = R32(c.esp + 0x28u);  // 00557645 mov ecx, [esp+0x28]
        W32(c.eax, 0x8023D4u);  // 00557649 mov dword ptr [eax], 0x8023D4
        W32(c.eax + 0x4u, 0x53C8F0u);  // 0055764F mov dword ptr [eax+0x04], 0x53C8F0
        W32(c.eax + 0x8u, c.esi);  // 00557656 mov [eax+0x08], esi
        c.edx = R32(c.edi);  // 00557659 mov edx, [edi]
        W32(c.eax + 0xCu, c.edx);  // 0055765B mov [eax+0x0C], edx
        W32(c.eax + 0x10u, 0x3u);  // 0055765E mov dword ptr [eax+0x10], 0x03
        W32(c.eax + 0x14u, c.ecx);  // 00557665 mov [eax+0x14], ecx
        goto loc_0055766C;  // 00557668 jmp 0x0055766C
    }
    c.eax = 0u;  // 0055766A xor eax, eax
loc_0055766C:
    Push(c, 0x0u);  // 0055766C push 0x00
    Push(c, c.eax);  // 0055766E push eax
    Push(c, c.esi);  // 0055766F push esi
    Push(c, 0x0u);  // 00557670 push 0x00
    Push(c, 0x0u);  // 00557672 push 0x00
    Push(c, 0x0u);  // 00557674 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0055767C);  // 00557676 call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 0055767C add esp, 0x14
    c.eax = c.esp;  // 0055767F mov eax, esp
    W32(c.eax, 0x19u);  // 00557681 mov dword ptr [eax], 0x19
    W32(c.esp + 0x30u, c.esp);  // 00557687 mov [esp+0x30], esp
    Push(c, c.ecx);  // 0055768B push ecx
    c.eax = c.esp;  // 0055768C mov eax, esp
    W32(c.eax, 0x19u);  // 0055768E mov dword ptr [eax], 0x19
    c.edx = R32(0x921E04u);  // 00557694 mov edx, [0x00921E04]
    W32(c.esp + 0x34u, c.esp);  // 0055769A mov [esp+0x34], esp
    Push(c, c.ecx);  // 0055769E push ecx
    c.ecx = R32(c.edx + 0x924u);  // 0055769F mov ecx, [edx+0x924]
    c.eax = c.esp;  // 005576A5 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 005576A7 mov [esp+0x38], esp
    W32(c.eax, c.ecx);  // 005576AB mov [eax], ecx
    CallAt(c, 0x005394F0, 0x005576B2);  // 005576AD call 0x005394F0
    c.esp = c.esp + 0xCu;  // 005576B2 add esp, 0x0C
loc_005576B5:
    Push(c, 0x802BA0u);  // 005576B5 push 0x802BA0
    c.ecx = c.esp + 0x1Cu;  // 005576BA lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x005576C3);  // 005576BE call 0x0011EB50
    Push(c, 0x0u);  // 005576C3 push 0x00
    Push(c, 0x0u);  // 005576C5 push 0x00
    Push(c, 0x0u);  // 005576C7 push 0x00
    c.edx = c.esp + 0x24u;  // 005576C9 lea edx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 005576CD push 0xD786B4C
    Push(c, c.edx);  // 005576D2 push edx
    W32(c.esp + 0x70u, 0x11u);  // 005576D3 mov dword ptr [esp+0x70], 0x11
    CallAt(c, R32(0x9221C4u), 0x005576E1);  // 005576DB call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005576E1 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 005576E4 lea ecx, [esp+0x18]
    c.edi = c.eax;  // 005576E8 mov edi, eax
    W32(c.esp + 0x5Cu, c.ebx);  // 005576EA mov [esp+0x5C], ebx
    CallAt(c, 0x0011D640, 0x005576F3);  // 005576EE call 0x0011D640
    c.eax = R32(0x921E04u);  // 005576F3 mov eax, [0x00921E04]
    c.esi = R32(c.eax + 0x924u);  // 005576F8 mov esi, [eax+0x924]
    Push(c, 0x14u);  // 005576FE push 0x14
    CallAt(c, R32(0x922928u), 0x00557706);  // 00557700 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00557706 add esp, 0x04
    if (c.eax != 0) {  // 0055770B jz 0x00557726
        W32(c.eax, 0x802434u);  // 0055770D mov dword ptr [eax], 0x802434
        W32(c.eax + 0x4u, 0x539570u);  // 00557713 mov dword ptr [eax+0x04], 0x539570
        W32(c.eax + 0x8u, c.esi);  // 0055771A mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 0055771D mov [eax+0x0C], edi
        W8(c.eax + 0x10u, uint8_t(0x1u));  // 00557720 mov byte ptr [eax+0x10], 0x01
        goto loc_00557728;  // 00557724 jmp 0x00557728
    }
    c.eax = 0u;  // 00557726 xor eax, eax
loc_00557728:
    Push(c, 0x0u);  // 00557728 push 0x00
    Push(c, c.eax);  // 0055772A push eax
    Push(c, c.esi);  // 0055772B push esi
    Push(c, 0x0u);  // 0055772C push 0x00
    Push(c, 0x0u);  // 0055772E push 0x00
    Push(c, 0x0u);  // 00557730 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00557738);  // 00557732 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00557738 add esp, 0x18
    c.edi = 0u;  // 0055773B xor edi, edi
    c.esi = 0x1u;  // 0055773D mov esi, 0x01
loc_00557742:
    c.ebp = R32(0x921E04u);  // 00557742 mov ebp, [0x00921E04]
    c.eax = R32(c.ebp + 0x88Cu);  // 00557748 mov eax, [ebp+0x88C]
    c.ebp = c.ebp + 0x884u;  // 0055774E add ebp, 0x884
    c.ebx = c.esi - 0x1u;  // 00557754 lea ebx, [esi-0x01]
    if (c.ebx >= c.eax) {  // 00557759 jb 0x00557767
        c.ecx = c.esi + 0x3u;  // 0055775B lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 0055775E push ecx
        Push(c, c.esi);  // 0055775F push esi
        c.ecx = c.ebp;  // 00557760 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x00557767);  // 00557762 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 00557767 mov eax, [ebp]
    c.edx = R32(c.eax + c.edi * 1);  // 0055776A mov edx, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 0055776D add eax, edi
    Push(c, c.edx);  // 0055776F push edx
    CallAt(c, R32(0x922214u), 0x00557776);  // 00557770 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00557776 add esp, 0x04
    if (c.eax == 0) goto loc_005578CD;  // 0055777B jz 0x005578CD
    c.ebp = R32(0x921E04u);  // 00557781 mov ebp, [0x00921E04]
    c.eax = R32(c.ebp + 0x88Cu);  // 00557787 mov eax, [ebp+0x88C]
    c.ebp = c.ebp + 0x884u;  // 0055778D add ebp, 0x884
    if (c.ebx >= c.eax) {  // 00557795 jb 0x005577A3
        c.eax = c.esi + 0x3u;  // 00557797 lea eax, [esi+0x03]
        Push(c, c.eax);  // 0055779A push eax
        Push(c, c.esi);  // 0055779B push esi
        c.ecx = c.ebp;  // 0055779C mov ecx, ebp
        CallAt(c, 0x00015A90, 0x005577A3);  // 0055779E call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 005577A3 mov eax, [ebp]
    c.eax = c.eax + c.edi;  // 005577A6 add eax, edi
    c.eax = R32(c.eax);  // 005577A8 mov eax, [eax]
    Push(c, c.eax);  // 005577AA push eax
    CallAt(c, R32(0x922220u), 0x005577B1);  // 005577AB call [0x00922220]
    c.esp = c.esp + 0x4u;  // 005577B1 add esp, 0x04
    if (c.eax == 0) goto loc_005578CD;  // 005577B6 jz 0x005578CD
    c.ebp = R32(0x921E04u);  // 005577BC mov ebp, [0x00921E04]
    c.eax = R32(c.ebp + 0x88Cu);  // 005577C2 mov eax, [ebp+0x88C]
    c.ebp = c.ebp + 0x884u;  // 005577C8 add ebp, 0x884
    if (c.ebx >= c.eax) {  // 005577D0 jb 0x005577DE
        c.ecx = c.esi + 0x3u;  // 005577D2 lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 005577D5 push ecx
        Push(c, c.esi);  // 005577D6 push esi
        c.ecx = c.ebp;  // 005577D7 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x005577DE);  // 005577D9 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 005577DE mov eax, [ebp]
    c.eax = c.eax + c.edi;  // 005577E1 add eax, edi
    c.eax = R32(c.eax);  // 005577E3 mov eax, [eax]
    Push(c, c.eax);  // 005577E5 push eax
    CallAt(c, R32(0x922210u), 0x005577EC);  // 005577E6 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 005577EC add esp, 0x04
    if (c.eax == 0) goto loc_005578CD;  // 005577F1 jz 0x005578CD
    c.ebp = R32(0x921E04u);  // 005577F7 mov ebp, [0x00921E04]
    c.eax = R32(c.ebp + 0x88Cu);  // 005577FD mov eax, [ebp+0x88C]
    c.ebp = c.ebp + 0x884u;  // 00557803 add ebp, 0x884
    if (c.ebx >= c.eax) {  // 0055780B jb 0x00557819
        c.edx = c.esi + 0x3u;  // 0055780D lea edx, [esi+0x03]
        Push(c, c.edx);  // 00557810 push edx
        Push(c, c.esi);  // 00557811 push esi
        c.ecx = c.ebp;  // 00557812 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x00557819);  // 00557814 call 0x00015A90
    }
    c.ebp = R32(c.ebp);  // 00557819 mov ebp, [ebp]
    c.eax = c.esp + 0x2Cu;  // 0055781C lea eax, [esp+0x2C]
    Push(c, 0x7F64F4u);  // 00557820 push 0x7F64F4
    Push(c, c.eax);  // 00557825 push eax
    c.ebp = c.ebp + c.edi;  // 00557826 add ebp, edi
    CallAt(c, 0x0011D890, 0x0055782D);  // 00557828 call 0x0011D890
    c.eax = R32(c.eax);  // 0055782D mov eax, [eax]
    c.ebp = R32(c.ebp);  // 0055782F mov ebp, [ebp]
    Push(c, c.eax);  // 00557832 push eax
    Push(c, c.ebp);  // 00557833 push ebp
    CallAt(c, R32(0x9221A4u), 0x0055783A);  // 00557834 call [0x009221A4]
    c.xmm[0] = X86Xmm{};  // 0055783A xorps xmm0, xmm0
    c.ebp = R32(0x921E04u);  // 0055783D mov ebp, [0x00921E04]
    c.ebp = c.ebp + 0x884u;  // 00557843 add ebp, 0x884
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 00557849 movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 0055784F movss [esp+0x5C], xmm0
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 00557855 movss [esp+0x60], xmm0
    c.eax = R32(c.ebp + 0x8u);  // 0055785B mov eax, [ebp+0x08]
    c.esp = c.esp + 0x10u;  // 0055785E add esp, 0x10
    if (c.ebx >= c.eax) {  // 00557863 jb 0x00557871
        c.ecx = c.esi + 0x3u;  // 00557865 lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 00557868 push ecx
        Push(c, c.esi);  // 00557869 push esi
        c.ecx = c.ebp;  // 0055786A mov ecx, ebp
        CallAt(c, 0x00015A90, 0x00557871);  // 0055786C call 0x00015A90
    }
    c.ebp = R32(c.ebp);  // 00557871 mov ebp, [ebp]
    c.edx = R32(c.ebp + c.edi * 1);  // 00557874 mov edx, [ebp+edi*1]
    c.ebp = c.ebp + c.edi;  // 00557878 add ebp, edi
    Push(c, c.edx);  // 0055787A push edx
    CallAt(c, R32(0x922B90u), 0x00557881);  // 0055787B call [0x00922B90]
    c.ebp = R32(0x921E04u);  // 00557881 mov ebp, [0x00921E04]
    c.eax = c.eax + 0x32u;  // 00557887 add eax, 0x32
    c.ebp = c.ebp + 0x884u;  // 0055788A add ebp, 0x884
    W32(c.esp + 0x2Cu, c.eax);  // 00557890 mov [esp+0x2C], eax
    c.eax = R32(c.ebp + 0x8u);  // 00557894 mov eax, [ebp+0x08]
    c.esp = c.esp + 0x4u;  // 00557897 add esp, 0x04
    if (c.ebx >= c.eax) {  // 0055789C jb 0x005578AA
        c.eax = c.esi + 0x3u;  // 0055789E lea eax, [esi+0x03]
        Push(c, c.eax);  // 005578A1 push eax
        Push(c, c.esi);  // 005578A2 push esi
        c.ecx = c.ebp;  // 005578A3 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x005578AA);  // 005578A5 call 0x00015A90
    }
    { uint32_t ea = (uint32_t)(c.esp + 0x28u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 005578AA fild [esp+0x28]
    c.eax = R32(c.ebp);  // 005578AE mov eax, [ebp]
    c.ecx = c.esp + 0x48u;  // 005578B1 lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 005578B5 push ecx
    FstpF(c, c.esp + 0x2Cu);  // 005578B6 fstp [esp+0x2C]
    c.edx = R32(c.esp + 0x2Cu);  // 005578BA mov edx, [esp+0x2C]
    c.eax = c.eax + c.edi;  // 005578BE add eax, edi
    c.eax = R32(c.eax);  // 005578C0 mov eax, [eax]
    Push(c, c.edx);  // 005578C2 push edx
    Push(c, c.eax);  // 005578C3 push eax
    CallAt(c, R32(0x922558u), 0x005578CA);  // 005578C4 call [0x00922558]
    c.esp = c.esp + 0xCu;  // 005578CA add esp, 0x0C
loc_005578CD:
    c.esi = c.esi + 1u;  // 005578CD inc esi
    c.ecx = 0u;  // 005578CE xor ecx, ecx
    c.eax = c.esi - 0x1u;  // 005578D0 lea eax, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 005578D3 add edi, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0x2u)) ? 1u : 0u);  // 005578D9 setl cl
    c.ebp = 0u;  // 005578DC xor ebp, ebp
    c.eax = c.ecx;  // 005578DE mov eax, ecx
    if (c.eax != c.ebp) goto loc_00557742;  // 005578E2 jnz 0x00557742
    c.edx = R32(0x921E04u);  // 005578E8 mov edx, [0x00921E04]
    c.esi = R32(c.edx + 0x860u);  // 005578EE mov esi, [edx+0x860]
    Push(c, 0xCu);  // 005578F4 push 0x0C
    CallAt(c, R32(0x922928u), 0x005578FC);  // 005578F6 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005578FC add esp, 0x04
    ua = c.eax; ub = c.ebp;
    c.edi = 0x539AA0u;  // 00557901 mov edi, 0x539AA0
    if (ua != ub) {  // 00557906 jz 0x00557916
        W32(c.eax, 0x7F5BA0u);  // 00557908 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.edi);  // 0055790E mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 00557911 mov [eax+0x08], esi
        goto loc_00557918;  // 00557914 jmp 0x00557918
    }
    c.eax = 0u;  // 00557916 xor eax, eax
loc_00557918:
    Push(c, c.ebp);  // 00557918 push ebp
    Push(c, c.eax);  // 00557919 push eax
    Push(c, c.esi);  // 0055791A push esi
    Push(c, c.ebp);  // 0055791B push ebp
    Push(c, c.ebp);  // 0055791C push ebp
    Push(c, c.ebp);  // 0055791D push ebp
    CallAt(c, R32(0x92216Cu), 0x00557924);  // 0055791E call [0x0092216C]
    c.eax = R32(0x921E04u);  // 00557924 mov eax, [0x00921E04]
    c.esi = R32(c.eax + 0x934u);  // 00557929 mov esi, [eax+0x934]
    Push(c, 0xCu);  // 0055792F push 0x0C
    CallAt(c, R32(0x922928u), 0x00557937);  // 00557931 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 00557937 add esp, 0x1C
    if (c.eax != c.ebp) {  // 0055793C jz 0x0055794C
        W32(c.eax, 0x7F5BA0u);  // 0055793E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.edi);  // 00557944 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 00557947 mov [eax+0x08], esi
        goto loc_0055794E;  // 0055794A jmp 0x0055794E
    }
    c.eax = 0u;  // 0055794C xor eax, eax
loc_0055794E:
    Push(c, c.ebp);  // 0055794E push ebp
    Push(c, c.eax);  // 0055794F push eax
    Push(c, c.esi);  // 00557950 push esi
    Push(c, c.ebp);  // 00557951 push ebp
    Push(c, c.ebp);  // 00557952 push ebp
    Push(c, c.ebp);  // 00557953 push ebp
    CallAt(c, R32(0x92216Cu), 0x0055795A);  // 00557954 call [0x0092216C]
    c.ecx = R32(0x921E04u);  // 0055795A mov ecx, [0x00921E04]
    c.esi = R32(c.ecx + 0x890u);  // 00557960 mov esi, [ecx+0x890]
    Push(c, 0xCu);  // 00557966 push 0x0C
    CallAt(c, R32(0x922928u), 0x0055796E);  // 00557968 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 0055796E add esp, 0x1C
    if (c.eax != c.ebp) {  // 00557973 jz 0x00557983
        W32(c.eax, 0x7F5BA0u);  // 00557975 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.edi);  // 0055797B mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 0055797E mov [eax+0x08], esi
        goto loc_00557985;  // 00557981 jmp 0x00557985
    }
    c.eax = 0u;  // 00557983 xor eax, eax
loc_00557985:
    Push(c, c.ebp);  // 00557985 push ebp
    Push(c, c.eax);  // 00557986 push eax
    Push(c, c.esi);  // 00557987 push esi
    Push(c, c.ebp);  // 00557988 push ebp
    Push(c, c.ebp);  // 00557989 push ebp
    Push(c, c.ebp);  // 0055798A push ebp
    CallAt(c, R32(0x92216Cu), 0x00557991);  // 0055798B call [0x0092216C]
    c.edx = R32(0x921E04u);  // 00557991 mov edx, [0x00921E04]
    c.esi = R32(c.edx + 0x848u);  // 00557997 mov esi, [edx+0x848]
    Push(c, 0xCu);  // 0055799D push 0x0C
    CallAt(c, R32(0x922928u), 0x005579A5);  // 0055799F call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 005579A5 add esp, 0x1C
    if (c.eax != c.ebp) {  // 005579AA jz 0x005579BA
        W32(c.eax, 0x7F5BA0u);  // 005579AC mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.edi);  // 005579B2 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 005579B5 mov [eax+0x08], esi
        goto loc_005579BC;  // 005579B8 jmp 0x005579BC
    }
    c.eax = 0u;  // 005579BA xor eax, eax
loc_005579BC:
    Push(c, c.ebp);  // 005579BC push ebp
    Push(c, c.eax);  // 005579BD push eax
    Push(c, c.esi);  // 005579BE push esi
    Push(c, c.ebp);  // 005579BF push ebp
    Push(c, c.ebp);  // 005579C0 push ebp
    Push(c, c.ebp);  // 005579C1 push ebp
    CallAt(c, R32(0x92216Cu), 0x005579C8);  // 005579C2 call [0x0092216C]
    c.eax = R32(0x921E04u);  // 005579C8 mov eax, [0x00921E04]
    c.esp = c.esp + 0x18u;  // 005579CD add esp, 0x18
    if (c.eax != c.ebp) {  // 005579D2 jz 0x005579D9
        c.ecx = c.eax + 0x4u;  // 005579D4 lea ecx, [eax+0x04]
        goto loc_005579DB;  // 005579D7 jmp 0x005579DB
    }
    c.ecx = 0u;  // 005579D9 xor ecx, ecx
loc_005579DB:
    LoadSS(c, 0, R32(0x83EBA8u));  // 005579DB movss xmm0, dword ptr [0x0083EBA8]
    c.esi = R32(c.ecx);  // 005579E3 mov esi, [ecx]
    Push(c, 0x18u);  // 005579E5 push 0x18
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 005579E7 movss [esp+0x2C], xmm0
    c.edi = c.eax + 0x8C0u;  // 005579ED lea edi, [eax+0x8C0]
    CallAt(c, R32(0x922928u), 0x005579F9);  // 005579F3 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005579F9 add esp, 0x04
    if (c.eax != c.ebp) {  // 005579FE jz 0x00557A25
        c.edx = R32(c.esp + 0x28u);  // 00557A00 mov edx, [esp+0x28]
        W32(c.eax, 0x8023D4u);  // 00557A04 mov dword ptr [eax], 0x8023D4
        W32(c.eax + 0x4u, 0x53C8F0u);  // 00557A0A mov dword ptr [eax+0x04], 0x53C8F0
        W32(c.eax + 0x8u, c.esi);  // 00557A11 mov [eax+0x08], esi
        c.ecx = R32(c.edi);  // 00557A14 mov ecx, [edi]
        W32(c.eax + 0xCu, c.ecx);  // 00557A16 mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, 0x4u);  // 00557A19 mov dword ptr [eax+0x10], 0x04
        W32(c.eax + 0x14u, c.edx);  // 00557A20 mov [eax+0x14], edx
        goto loc_00557A27;  // 00557A23 jmp 0x00557A27
    }
    c.eax = 0u;  // 00557A25 xor eax, eax
loc_00557A27:
    Push(c, c.ebp);  // 00557A27 push ebp
    Push(c, c.eax);  // 00557A28 push eax
    Push(c, c.esi);  // 00557A29 push esi
    Push(c, c.ebp);  // 00557A2A push ebp
    Push(c, c.ebp);  // 00557A2B push ebp
    Push(c, c.ebp);  // 00557A2C push ebp
    CallAt(c, R32(0x92216Cu), 0x00557A33);  // 00557A2D call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00557A33 add esp, 0x18
    Push(c, 0x803B60u);  // 00557A36 push 0x803B60
    c.ecx = c.esp + 0x1Cu;  // 00557A3B lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00557A44);  // 00557A3F call 0x0011EB50
    Push(c, c.ebp);  // 00557A44 push ebp
    Push(c, c.ebp);  // 00557A45 push ebp
    Push(c, c.ebp);  // 00557A46 push ebp
    c.eax = c.esp + 0x24u;  // 00557A47 lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 00557A4B push 0xD786B4C
    Push(c, c.eax);  // 00557A50 push eax
    W32(c.esp + 0x70u, 0x12u);  // 00557A51 mov dword ptr [esp+0x70], 0x12
    CallAt(c, R32(0x9221C4u), 0x00557A5F);  // 00557A59 call [0x009221C4]
    c.edi = c.edi | 0xFFFFFFFFu;  // 00557A5F or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 00557A62 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 00557A65 lea ecx, [esp+0x18]
    c.esi = c.eax;  // 00557A69 mov esi, eax
    W32(c.esp + 0x5Cu, c.edi);  // 00557A6B mov [esp+0x5C], edi
    CallAt(c, 0x0011D640, 0x00557A74);  // 00557A6F call 0x0011D640
    c.ecx = c.esp + 0x3Cu;  // 00557A74 lea ecx, [esp+0x3C]
    Push(c, c.esi);  // 00557A78 push esi
    Push(c, c.ecx);  // 00557A79 push ecx
    CallAt(c, R32(0x922B20u), 0x00557A80);  // 00557A7A call [0x00922B20]
    c.edx = R32(c.eax);  // 00557A80 mov edx, [eax]
    W32(c.esp + 0x50u, c.edx);  // 00557A82 mov [esp+0x50], edx
    c.ecx = R32(c.eax + 0x4u);  // 00557A86 mov ecx, [eax+0x04]
    W32(c.esp + 0x54u, c.ecx);  // 00557A89 mov [esp+0x54], ecx
    c.edx = R32(c.eax + 0x8u);  // 00557A8D mov edx, [eax+0x08]
    c.eax = R32(0x921E04u);  // 00557A90 mov eax, [0x00921E04]
    c.ecx = c.esp + 0x50u;  // 00557A95 lea ecx, [esp+0x50]
    W32(c.esp + 0x58u, c.edx);  // 00557A99 mov [esp+0x58], edx
    c.eax = R32(c.eax + 0x924u);  // 00557A9D mov eax, [eax+0x924]
    Push(c, c.ecx);  // 00557AA3 push ecx
    Push(c, c.eax);  // 00557AA4 push eax
    CallAt(c, R32(0x9228C8u), 0x00557AAB);  // 00557AA5 call [0x009228C8]
    Push(c, 0x40000000u);  // 00557AAB push 0x40000000
    CallAt(c, 0x0011E4F0, 0x00557AB5);  // 00557AB0 call 0x0011E4F0
    c.esp = c.esp + 0x10u;  // 00557AB5 add esp, 0x10
    c.ecx = c.esp;  // 00557AB8 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 00557ABA mov [esp+0x30], esp
    Push(c, 0x8046D8u);  // 00557ABE push 0x8046D8
    CallAt(c, 0x0011EB50, 0x00557AC8);  // 00557AC3 call 0x0011EB50
    c.edx = c.esp + 0x30u;  // 00557AC8 lea edx, [esp+0x30]
    Push(c, c.edx);  // 00557ACC push edx
    CallAt(c, 0x001AA3B0, 0x00557AD2);  // 00557ACD call 0x001AA3B0
    c.eax = R32(c.eax);  // 00557AD2 mov eax, [eax]
    c.ecx = R32(0x921E04u);  // 00557AD4 mov ecx, [0x00921E04]
    c.edx = c.esp + 0x18u;  // 00557ADA lea edx, [esp+0x18]
    W32(c.esp + 0x18u, c.eax);  // 00557ADE mov [esp+0x18], eax
    c.eax = R32(c.ecx + 0x7F8u);  // 00557AE2 mov eax, [ecx+0x7F8]
    Push(c, c.edx);  // 00557AE8 push edx
    Push(c, c.eax);  // 00557AE9 push eax
    CallAt(c, R32(0x922618u), 0x00557AF0);  // 00557AEA call [0x00922618]
    c.eax = R32(0x921E04u);  // 00557AF0 mov eax, [0x00921E04]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x908u)));  // 00557AF5 mov cl, byte ptr [eax+0x908]
    c.esp = c.esp + 0x10u;  // 00557AFB add esp, 0x10
    if ((c.ecx & 0xFF) != 0) goto loc_00557B3C;  // 00557B00 jnz 0x00557B3C
    c.esi = R32(c.eax + 0x4u);  // 00557B02 mov esi, [eax+0x04]
    Push(c, 0xCu);  // 00557B05 push 0x0C
    CallAt(c, R32(0x922928u), 0x00557B0D);  // 00557B07 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00557B0D add esp, 0x04
    if (c.eax != c.ebp) {  // 00557B12 jz 0x00557B26
        W32(c.eax, 0x7F5BA0u);  // 00557B14 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x543430u);  // 00557B1A mov dword ptr [eax+0x04], 0x543430
        W32(c.eax + 0x8u, c.esi);  // 00557B21 mov [eax+0x08], esi
        goto loc_00557B28;  // 00557B24 jmp 0x00557B28
    }
    c.eax = 0u;  // 00557B26 xor eax, eax
loc_00557B28:
    Push(c, c.ebp);  // 00557B28 push ebp
    Push(c, c.eax);  // 00557B29 push eax
    Push(c, c.esi);  // 00557B2A push esi
    Push(c, c.ebp);  // 00557B2B push ebp
    Push(c, c.ebp);  // 00557B2C push ebp
    Push(c, c.ebp);  // 00557B2D push ebp
    CallAt(c, R32(0x92216Cu), 0x00557B34);  // 00557B2E call [0x0092216C]
    c.eax = R32(0x921E04u);  // 00557B34 mov eax, [0x00921E04]
    c.esp = c.esp + 0x18u;  // 00557B39 add esp, 0x18
loc_00557B3C:
    c.ecx = R32(c.eax + 0x7F8u);  // 00557B3C mov ecx, [eax+0x7F8]
    c.eax = R32(c.eax + 0x890u);  // 00557B42 mov eax, [eax+0x890]
    Push(c, c.ecx);  // 00557B48 push ecx
    Push(c, c.eax);  // 00557B49 push eax
    CallAt(c, R32(0x92268Cu), 0x00557B50);  // 00557B4A call [0x0092268C]
    c.eax = R32(0x921E04u);  // 00557B50 mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x7F8u);  // 00557B55 mov ecx, [eax+0x7F8]
    c.eax = R32(c.eax + 0x848u);  // 00557B5B mov eax, [eax+0x848]
    Push(c, c.ecx);  // 00557B61 push ecx
    Push(c, c.eax);  // 00557B62 push eax
    CallAt(c, R32(0x92268Cu), 0x00557B69);  // 00557B63 call [0x0092268C]
    c.eax = R32(0x921E04u);  // 00557B69 mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x7F8u);  // 00557B6E mov ecx, [eax+0x7F8]
    c.eax = R32(c.eax + 0x934u);  // 00557B74 mov eax, [eax+0x934]
    Push(c, c.ecx);  // 00557B7A push ecx
    Push(c, c.eax);  // 00557B7B push eax
    CallAt(c, R32(0x92268Cu), 0x00557B82);  // 00557B7C call [0x0092268C]
    c.eax = R32(0x921E04u);  // 00557B82 mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x7F8u);  // 00557B87 mov ecx, [eax+0x7F8]
    c.eax = R32(c.eax + 0x860u);  // 00557B8D mov eax, [eax+0x860]
    Push(c, c.ecx);  // 00557B93 push ecx
    Push(c, c.eax);  // 00557B94 push eax
    CallAt(c, R32(0x92268Cu), 0x00557B9B);  // 00557B95 call [0x0092268C]
    c.eax = R32(0x921E04u);  // 00557B9B mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x890u);  // 00557BA0 mov ecx, [eax+0x890]
    Push(c, c.ebp);  // 00557BA6 push ebp
    Push(c, c.ecx);  // 00557BA7 push ecx
    CallAt(c, R32(0x922CACu), 0x00557BAE);  // 00557BA8 call [0x00922CAC]
    c.edx = R32(0x921E04u);  // 00557BAE mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x890u);  // 00557BB4 mov eax, [edx+0x890]
    Push(c, c.edi);  // 00557BBA push edi
    Push(c, c.eax);  // 00557BBB push eax
    CallAt(c, R32(0x922CA4u), 0x00557BC2);  // 00557BBC call [0x00922CA4]
    c.ecx = R32(0x921E04u);  // 00557BC2 mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x848u);  // 00557BC8 mov edx, [ecx+0x848]
    Push(c, c.ebp);  // 00557BCE push ebp
    Push(c, c.edx);  // 00557BCF push edx
    CallAt(c, R32(0x922CACu), 0x00557BD6);  // 00557BD0 call [0x00922CAC]
    c.eax = R32(0x921E04u);  // 00557BD6 mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x848u);  // 00557BDB mov ecx, [eax+0x848]
    Push(c, 0xFFFFFFFEu);  // 00557BE1 push 0xFFFFFFFE
    Push(c, c.ecx);  // 00557BE3 push ecx
    CallAt(c, R32(0x922CA4u), 0x00557BEA);  // 00557BE4 call [0x00922CA4]
    c.esp = c.esp + 0x40u;  // 00557BEA add esp, 0x40
    Push(c, 0x3F800000u);  // 00557BED push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00557BF7);  // 00557BF2 call 0x0011E4F0
    c.edx = R32(0x921E04u);  // 00557BF7 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x924u);  // 00557BFD mov eax, [edx+0x924]
    Push(c, c.eax);  // 00557C03 push eax
    CallAt(c, 0x0011DB20, 0x00557C09);  // 00557C04 call 0x0011DB20
    c.esi = c.eax;  // 00557C09 mov esi, eax
    c.esp = c.esp + 0x8u;  // 00557C0B add esp, 0x08
    if (c.esi == c.ebp) {  // 00557C10 jnz 0x00557C17
        c.esi = 0x922E94u;  // 00557C12 mov esi, 0x922E94
    }
    Push(c, 0x62B73B4Du);  // 00557C17 push 0x62B73B4D
    c.ecx = c.esi;  // 00557C1C mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00557C23);  // 00557C1E call 0x0011DB70
    if (c.eax == c.ebp) {  // 00557C25 jnz 0x00557C41
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 00557C27 mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x28u, uint8_t((c.eax & 0xFF)));  // 00557C2C mov byte ptr [esp+0x28], al
        c.ecx = R32(c.esp + 0x28u);  // 00557C30 mov ecx, [esp+0x28]
        Push(c, c.ecx);  // 00557C34 push ecx
        Push(c, 0x62B73B4Du);  // 00557C35 push 0x62B73B4D
        c.ecx = c.esi;  // 00557C3A mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00557C41);  // 00557C3C call 0x0011EA10
    }
    Push(c, 0xC1165808u);  // 00557C41 push 0xC1165808
    W8(c.eax, uint8_t(0x0u));  // 00557C46 mov byte ptr [eax], 0x00
    c.edx = R32(0x921E04u);  // 00557C49 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x890u);  // 00557C4F mov eax, [edx+0x890]
    Push(c, 0xC1165808u);  // 00557C55 push 0xC1165808
    Push(c, 0xC1165808u);  // 00557C5A push 0xC1165808
    Push(c, c.eax);  // 00557C5F push eax
    CallAt(c, R32(0x922710u), 0x00557C66);  // 00557C60 call [0x00922710]
    c.eax = R32(0x921E04u);  // 00557C66 mov eax, [0x00921E04]
    c.eax = R32(c.eax + 0x848u);  // 00557C6B mov eax, [eax+0x848]
    Push(c, 0xC1165808u);  // 00557C71 push 0xC1165808
    Push(c, 0xC1165808u);  // 00557C76 push 0xC1165808
    Push(c, 0xC1165808u);  // 00557C7B push 0xC1165808
    Push(c, c.eax);  // 00557C80 push eax
    CallAt(c, R32(0x922710u), 0x00557C87);  // 00557C81 call [0x00922710]
    c.ecx = R32(0x921E04u);  // 00557C87 mov ecx, [0x00921E04]
    c.eax = R32(c.ecx + 0x934u);  // 00557C8D mov eax, [ecx+0x934]
    Push(c, 0xC1165808u);  // 00557C93 push 0xC1165808
    Push(c, 0xC1165808u);  // 00557C98 push 0xC1165808
    Push(c, 0xC1165808u);  // 00557C9D push 0xC1165808
    Push(c, c.eax);  // 00557CA2 push eax
    CallAt(c, R32(0x922710u), 0x00557CA9);  // 00557CA3 call [0x00922710]
    c.edx = R32(0x921E04u);  // 00557CA9 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x860u);  // 00557CAF mov eax, [edx+0x860]
    Push(c, 0xC1165808u);  // 00557CB5 push 0xC1165808
    Push(c, 0xC1165808u);  // 00557CBA push 0xC1165808
    Push(c, 0xC1165808u);  // 00557CBF push 0xC1165808
    Push(c, c.eax);  // 00557CC4 push eax
    CallAt(c, R32(0x922710u), 0x00557CCB);  // 00557CC5 call [0x00922710]
    c.eax = R32(0x921E04u);  // 00557CCB mov eax, [0x00921E04]
    c.eax = R32(c.eax + 0x890u);  // 00557CD0 mov eax, [eax+0x890]
    c.esp = c.esp + 0x40u;  // 00557CD6 add esp, 0x40
    Push(c, c.ebp);  // 00557CD9 push ebp
    Push(c, c.ebp);  // 00557CDA push ebp
    Push(c, 0x1u);  // 00557CDB push 0x01
    Push(c, c.eax);  // 00557CDD push eax
    CallAt(c, R32(0x9223A0u), 0x00557CE4);  // 00557CDE call [0x009223A0]
    c.ecx = R32(0x921E04u);  // 00557CE4 mov ecx, [0x00921E04]
    c.eax = R32(c.ecx + 0x848u);  // 00557CEA mov eax, [ecx+0x848]
    Push(c, c.ebp);  // 00557CF0 push ebp
    Push(c, c.ebp);  // 00557CF1 push ebp
    Push(c, 0x1u);  // 00557CF2 push 0x01
    Push(c, c.eax);  // 00557CF4 push eax
    CallAt(c, R32(0x9223A0u), 0x00557CFB);  // 00557CF5 call [0x009223A0]
    c.edx = R32(0x921E04u);  // 00557CFB mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x934u);  // 00557D01 mov eax, [edx+0x934]
    Push(c, c.ebp);  // 00557D07 push ebp
    Push(c, c.ebp);  // 00557D08 push ebp
    Push(c, 0x1u);  // 00557D09 push 0x01
    Push(c, c.eax);  // 00557D0B push eax
    CallAt(c, R32(0x9223A0u), 0x00557D12);  // 00557D0C call [0x009223A0]
    c.eax = R32(0x921E04u);  // 00557D12 mov eax, [0x00921E04]
    c.eax = R32(c.eax + 0x860u);  // 00557D17 mov eax, [eax+0x860]
    Push(c, c.ebp);  // 00557D1D push ebp
    Push(c, c.ebp);  // 00557D1E push ebp
    Push(c, 0x1u);  // 00557D1F push 0x01
    Push(c, c.eax);  // 00557D21 push eax
    CallAt(c, R32(0x9223A0u), 0x00557D28);  // 00557D22 call [0x009223A0]
    c.eax = R32(0x921E04u);  // 00557D28 mov eax, [0x00921E04]
    c.esp = c.esp + 0x40u;  // 00557D2D add esp, 0x40
    if (c.eax != c.ebp) {  // 00557D32 jz 0x00557D39
        c.eax = c.eax + 0x4u;  // 00557D34 add eax, 0x04
        goto loc_00557D3B;  // 00557D37 jmp 0x00557D3B
    }
    c.eax = 0u;  // 00557D39 xor eax, eax
loc_00557D3B:
    c.eax = R32(c.eax);  // 00557D3B mov eax, [eax]
    Push(c, 0x5B5BA628u);  // 00557D3D push 0x5B5BA628
    Push(c, c.eax);  // 00557D42 push eax
    CallAt(c, R32(0x9221A4u), 0x00557D49);  // 00557D43 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 00557D49 add esp, 0x08
    W32(c.esp + 0x30u, c.ebp);  // 00557D4C mov [esp+0x30], ebp
    W32(c.esp + 0x34u, c.ebp);  // 00557D50 mov [esp+0x34], ebp
    W32(c.esp + 0x38u, c.ebp);  // 00557D54 mov [esp+0x38], ebp
    c.ebx = 0x13u;  // 00557D58 mov ebx, 0x13
    Push(c, 0x8046BCu);  // 00557D5D push 0x8046BC
    c.ecx = c.esp + 0x1Cu;  // 00557D62 lea ecx, [esp+0x1C]
    W32(c.esp + 0x60u, c.ebx);  // 00557D66 mov [esp+0x60], ebx
    CallAt(c, 0x0011EB50, 0x00557D6F);  // 00557D6A call 0x0011EB50
    Push(c, c.ebp);  // 00557D6F push ebp
    c.ecx = c.esp + 0x34u;  // 00557D70 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 00557D74 push ecx
    c.eax = 0x2D36ED4Eu;  // 00557D75 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 00557D7A push eax
    c.edx = c.esp + 0x24u;  // 00557D7B lea edx, [esp+0x24]
    Push(c, c.edx);  // 00557D7F push edx
    W8(c.esp + 0x6Cu, uint8_t(0x14u));  // 00557D80 mov byte ptr [esp+0x6C], 0x14
    CallAt(c, 0x0011F5D0, 0x00557D8A);  // 00557D85 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00557D8A add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 00557D8D lea ecx, [esp+0x18]
    W8(c.esp + 0x5Cu, uint8_t((c.ebx & 0xFF)));  // 00557D91 mov byte ptr [esp+0x5C], bl
    CallAt(c, 0x0011D640, 0x00557D9A);  // 00557D95 call 0x0011D640
    c.eax = R32(c.esp + 0x38u);  // 00557D9A mov eax, [esp+0x38]
    c.ecx = 0u;  // 00557D9E xor ecx, ecx
    c.esi = 0u;  // 00557DA0 xor esi, esi
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebp)) ? 1u : 0u);  // 00557DA4 setnle cl
    if (c.ecx == c.ebp) goto loc_00557DF8;  // 00557DA9 jz 0x00557DF8
    goto loc_00557DB0;  // 00557DAB jmp 0x00557DB0
loc_00557DB0:
    if (c.esi < c.eax) {  // 00557DB2 jnb 0x00557DBD
        c.eax = R32(c.esp + 0x30u);  // 00557DB4 mov eax, [esp+0x30]
        c.eax = c.eax + c.esi * 4;  // 00557DB8 lea eax, [eax+esi*4]
        goto loc_00557DD5;  // 00557DBB jmp 0x00557DD5
    }
    c.eax = c.esi + 0x1u;  // 00557DBD lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 00557DC0 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 00557DC3 push ecx
    Push(c, c.eax);  // 00557DC4 push eax
    c.ecx = c.esp + 0x38u;  // 00557DC5 lea ecx, [esp+0x38]
    CallAt(c, 0x00015A90, 0x00557DCE);  // 00557DC9 call 0x00015A90
    c.edx = R32(c.esp + 0x30u);  // 00557DCE mov edx, [esp+0x30]
    c.eax = c.edx + c.esi * 4;  // 00557DD2 lea eax, [edx+esi*4]
loc_00557DD5:
    c.eax = R32(c.eax);  // 00557DD5 mov eax, [eax]
    Push(c, c.ecx);  // 00557DD7 push ecx
    c.ecx = c.esp;  // 00557DD8 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 00557DDA mov [esp+0x30], esp
    W32(c.ecx, c.eax);  // 00557DDE mov [ecx], eax
    CallAt(c, 0x0019B940, 0x00557DE5);  // 00557DE0 call 0x0019B940
    c.eax = R32(c.esp + 0x3Cu);  // 00557DE5 mov eax, [esp+0x3C]
    c.esp = c.esp + 0x4u;  // 00557DE9 add esp, 0x04
    c.esi = c.esi + 1u;  // 00557DEC inc esi
    c.ecx = 0u;  // 00557DED xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 00557DF1 setl cl
    if (c.ecx != c.ebp) goto loc_00557DB0;  // 00557DF6 jnz 0x00557DB0
loc_00557DF8:
    Push(c, 0x80469Cu);  // 00557DF8 push 0x80469C
    c.ecx = c.esp + 0x1Cu;  // 00557DFD lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00557E06);  // 00557E01 call 0x0011EB50
    Push(c, c.ebp);  // 00557E06 push ebp
    Push(c, c.ebp);  // 00557E07 push ebp
    Push(c, c.ebp);  // 00557E08 push ebp
    c.ecx = c.esp + 0x24u;  // 00557E09 lea ecx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 00557E0D push 0xD786B4C
    Push(c, c.ecx);  // 00557E12 push ecx
    W8(c.esp + 0x70u, uint8_t(0x15u));  // 00557E13 mov byte ptr [esp+0x70], 0x15
    CallAt(c, R32(0x9221C4u), 0x00557E1E);  // 00557E18 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00557E1E add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 00557E21 lea ecx, [esp+0x18]
    c.esi = c.eax;  // 00557E25 mov esi, eax
    W8(c.esp + 0x5Cu, uint8_t((c.ebx & 0xFF)));  // 00557E27 mov byte ptr [esp+0x5C], bl
    CallAt(c, 0x0011D640, 0x00557E30);  // 00557E2B call 0x0011D640
    Push(c, 0xCu);  // 00557E30 push 0x0C
    CallAt(c, R32(0x922928u), 0x00557E38);  // 00557E32 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00557E38 add esp, 0x04
    if (c.eax != c.ebp) {  // 00557E3D jz 0x00557E51
        W32(c.eax, 0x7F5BA0u);  // 00557E3F mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x1B4E40u);  // 00557E45 mov dword ptr [eax+0x04], 0x1B4E40
        W32(c.eax + 0x8u, c.esi);  // 00557E4C mov [eax+0x08], esi
        goto loc_00557E53;  // 00557E4F jmp 0x00557E53
    }
    c.eax = 0u;  // 00557E51 xor eax, eax
loc_00557E53:
    Push(c, c.ebp);  // 00557E53 push ebp
    Push(c, c.eax);  // 00557E54 push eax
    Push(c, c.esi);  // 00557E55 push esi
    Push(c, c.ebp);  // 00557E56 push ebp
    Push(c, c.ebp);  // 00557E57 push ebp
    Push(c, c.ebp);  // 00557E58 push ebp
    CallAt(c, R32(0x92216Cu), 0x00557E5F);  // 00557E59 call [0x0092216C]
    c.eax = R32(0x921E04u);  // 00557E5F mov eax, [0x00921E04]
    c.esp = c.esp + 0x18u;  // 00557E64 add esp, 0x18
    if (c.eax != c.ebp) {  // 00557E69 jz 0x00557E70
        c.eax = c.eax + 0x4u;  // 00557E6B add eax, 0x04
        goto loc_00557E72;  // 00557E6E jmp 0x00557E72
    }
    c.eax = 0u;  // 00557E70 xor eax, eax
loc_00557E72:
    c.esi = R32(c.eax);  // 00557E72 mov esi, [eax]
    Push(c, 0xCu);  // 00557E74 push 0x0C
    CallAt(c, R32(0x922928u), 0x00557E7C);  // 00557E76 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00557E7C add esp, 0x04
    if (c.eax != c.ebp) {  // 00557E81 jz 0x00557E95
        W32(c.eax, 0x7F5BA0u);  // 00557E83 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x543760u);  // 00557E89 mov dword ptr [eax+0x04], 0x543760
        W32(c.eax + 0x8u, c.esi);  // 00557E90 mov [eax+0x08], esi
        goto loc_00557E97;  // 00557E93 jmp 0x00557E97
    }
    c.eax = 0u;  // 00557E95 xor eax, eax
loc_00557E97:
    Push(c, c.ebp);  // 00557E97 push ebp
    Push(c, c.eax);  // 00557E98 push eax
    Push(c, c.esi);  // 00557E99 push esi
    Push(c, c.ebp);  // 00557E9A push ebp
    Push(c, c.ebp);  // 00557E9B push ebp
    Push(c, c.ebp);  // 00557E9C push ebp
    CallAt(c, R32(0x92216Cu), 0x00557EA3);  // 00557E9D call [0x0092216C]
    c.eax = R32(0x921E04u);  // 00557EA3 mov eax, [0x00921E04]
    c.esp = c.esp + 0x18u;  // 00557EA8 add esp, 0x18
    if (c.eax != c.ebp) {  // 00557EAD jz 0x00557EB4
        c.ecx = c.eax + 0x4u;  // 00557EAF lea ecx, [eax+0x04]
        goto loc_00557EB6;  // 00557EB2 jmp 0x00557EB6
    }
    c.ecx = 0u;  // 00557EB4 xor ecx, ecx
loc_00557EB6:
    c.edx = R32(c.ecx);  // 00557EB6 mov edx, [ecx]
    c.eax = 0xED1E5513u;  // 00557EB8 mov eax, 0xED1E5513
    Push(c, c.eax);  // 00557EBD push eax
    Push(c, c.ecx);  // 00557EBE push ecx
    c.eax = c.esp;  // 00557EBF mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 00557EC1 mov [esp+0x34], esp
    W32(c.eax, c.edx);  // 00557EC5 mov [eax], edx
    CallAt(c, 0x0011E570, 0x00557ECC);  // 00557EC7 call 0x0011E570
    c.esp = c.esp + 0x4u;  // 00557ECC add esp, 0x04
    c.eax = c.esp;  // 00557ECF mov eax, esp
    W32(c.eax, 0x19u);  // 00557ED1 mov dword ptr [eax], 0x19
    W32(c.esp + 0x30u, c.esp);  // 00557ED7 mov [esp+0x30], esp
    Push(c, c.ecx);  // 00557EDB push ecx
    c.eax = c.esp;  // 00557EDC mov eax, esp
    W32(c.eax, 0x8u);  // 00557EDE mov dword ptr [eax], 0x08
    W32(c.esp + 0x34u, c.esp);  // 00557EE4 mov [esp+0x34], esp
    Push(c, c.ecx);  // 00557EE8 push ecx
    c.ecx = R32(0x921E04u);  // 00557EE9 mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x924u);  // 00557EEF mov edx, [ecx+0x924]
    c.eax = c.esp;  // 00557EF5 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 00557EF7 mov [esp+0x38], esp
    W32(c.eax, c.edx);  // 00557EFB mov [eax], edx
    CallAt(c, 0x005394F0, 0x00557F02);  // 00557EFD call 0x005394F0
    Push(c, 0x3F800000u);  // 00557F02 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00557F0C);  // 00557F07 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 00557F0C add esp, 0x0C
    c.ecx = c.esp;  // 00557F0F mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 00557F11 mov [esp+0x30], esp
    Push(c, 0x804694u);  // 00557F15 push 0x804694
    CallAt(c, 0x0011EB50, 0x00557F1F);  // 00557F1A call 0x0011EB50
    c.eax = c.esp + 0x30u;  // 00557F1F lea eax, [esp+0x30]
    Push(c, c.eax);  // 00557F23 push eax
    CallAt(c, 0x001AA3B0, 0x00557F29);  // 00557F24 call 0x001AA3B0
    c.ecx = R32(c.eax);  // 00557F29 mov ecx, [eax]
    c.edx = R32(0x921E04u);  // 00557F2B mov edx, [0x00921E04]
    W32(c.esp + 0x18u, c.ecx);  // 00557F31 mov [esp+0x18], ecx
    c.eax = R32(c.edx + 0x7F8u);  // 00557F35 mov eax, [edx+0x7F8]
    c.ecx = c.esp + 0x18u;  // 00557F3B lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00557F3F push ecx
    Push(c, c.eax);  // 00557F40 push eax
    CallAt(c, R32(0x922618u), 0x00557F47);  // 00557F41 call [0x00922618]
    c.eax = R32(0x921E04u);  // 00557F47 mov eax, [0x00921E04]
    c.esp = c.esp + 0x10u;  // 00557F4C add esp, 0x10
    if (c.eax != c.ebp) {  // 00557F51 jz 0x00557F58
        c.eax = c.eax + 0x4u;  // 00557F53 add eax, 0x04
        goto loc_00557F5A;  // 00557F56 jmp 0x00557F5A
    }
    c.eax = 0u;  // 00557F58 xor eax, eax
loc_00557F5A:
    c.eax = R32(c.eax);  // 00557F5A mov eax, [eax]
    Push(c, 0x5B5BA628u);  // 00557F5C push 0x5B5BA628
    Push(c, c.eax);  // 00557F61 push eax
    CallAt(c, R32(0x9221A4u), 0x00557F68);  // 00557F62 call [0x009221A4]
    Push(c, 0x40000000u);  // 00557F68 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x00557F72);  // 00557F6D call 0x0011E4F0
    c.edx = R32(0x921E04u);  // 00557F72 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x890u);  // 00557F78 mov eax, [edx+0x890]
    Push(c, 0x70B89A4u);  // 00557F7E push 0x70B89A4
    Push(c, 0xC1165808u);  // 00557F83 push 0xC1165808
    Push(c, 0x738B1A5u);  // 00557F88 push 0x738B1A5
    Push(c, c.eax);  // 00557F8D push eax
    CallAt(c, R32(0x922710u), 0x00557F94);  // 00557F8E call [0x00922710]
    c.eax = R32(0x921E04u);  // 00557F94 mov eax, [0x00921E04]
    c.eax = R32(c.eax + 0x848u);  // 00557F99 mov eax, [eax+0x848]
    Push(c, 0x70B89A4u);  // 00557F9F push 0x70B89A4
    Push(c, 0xC1165808u);  // 00557FA4 push 0xC1165808
    Push(c, 0x738B1A5u);  // 00557FA9 push 0x738B1A5
    Push(c, c.eax);  // 00557FAE push eax
    CallAt(c, R32(0x922710u), 0x00557FB5);  // 00557FAF call [0x00922710]
    c.ecx = R32(0x921E04u);  // 00557FB5 mov ecx, [0x00921E04]
    c.eax = R32(c.ecx + 0x934u);  // 00557FBB mov eax, [ecx+0x934]
    Push(c, 0x70B89A4u);  // 00557FC1 push 0x70B89A4
    Push(c, 0xC1165808u);  // 00557FC6 push 0xC1165808
    Push(c, 0x738B1A5u);  // 00557FCB push 0x738B1A5
    Push(c, c.eax);  // 00557FD0 push eax
    CallAt(c, R32(0x922710u), 0x00557FD7);  // 00557FD1 call [0x00922710]
    c.edx = R32(0x921E04u);  // 00557FD7 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x860u);  // 00557FDD mov eax, [edx+0x860]
    Push(c, 0x70B89A4u);  // 00557FE3 push 0x70B89A4
    Push(c, 0xC1165808u);  // 00557FE8 push 0xC1165808
    Push(c, 0x738B1A5u);  // 00557FED push 0x738B1A5
    Push(c, c.eax);  // 00557FF2 push eax
    CallAt(c, R32(0x922710u), 0x00557FF9);  // 00557FF3 call [0x00922710]
    c.eax = R32(0x921E04u);  // 00557FF9 mov eax, [0x00921E04]
    c.eax = R32(c.eax + 0x890u);  // 00557FFE mov eax, [eax+0x890]
    c.esp = c.esp + 0x4Cu;  // 00558004 add esp, 0x4C
    Push(c, c.ebp);  // 00558007 push ebp
    Push(c, c.ebp);  // 00558008 push ebp
    Push(c, c.ebp);  // 00558009 push ebp
    Push(c, c.eax);  // 0055800A push eax
    CallAt(c, R32(0x9223A0u), 0x00558011);  // 0055800B call [0x009223A0]
    c.ecx = R32(0x921E04u);  // 00558011 mov ecx, [0x00921E04]
    c.eax = R32(c.ecx + 0x848u);  // 00558017 mov eax, [ecx+0x848]
    Push(c, c.ebp);  // 0055801D push ebp
    Push(c, c.ebp);  // 0055801E push ebp
    Push(c, c.ebp);  // 0055801F push ebp
    Push(c, c.eax);  // 00558020 push eax
    CallAt(c, R32(0x9223A0u), 0x00558027);  // 00558021 call [0x009223A0]
    c.edx = R32(0x921E04u);  // 00558027 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x934u);  // 0055802D mov eax, [edx+0x934]
    Push(c, c.ebp);  // 00558033 push ebp
    Push(c, c.ebp);  // 00558034 push ebp
    Push(c, c.ebp);  // 00558035 push ebp
    Push(c, c.eax);  // 00558036 push eax
    CallAt(c, R32(0x9223A0u), 0x0055803D);  // 00558037 call [0x009223A0]
    c.eax = R32(0x921E04u);  // 0055803D mov eax, [0x00921E04]
    c.eax = R32(c.eax + 0x860u);  // 00558042 mov eax, [eax+0x860]
    Push(c, c.ebp);  // 00558048 push ebp
    Push(c, c.ebp);  // 00558049 push ebp
    Push(c, c.ebp);  // 0055804A push ebp
    Push(c, c.eax);  // 0055804B push eax
    CallAt(c, R32(0x9223A0u), 0x00558052);  // 0055804C call [0x009223A0]
    c.eax = R32(0x921E04u);  // 00558052 mov eax, [0x00921E04]
    c.esp = c.esp + 0x40u;  // 00558057 add esp, 0x40
    if (c.eax != c.ebp) {  // 0055805C jz 0x00558063
        c.eax = c.eax + 0x4u;  // 0055805E add eax, 0x04
        goto loc_00558065;  // 00558061 jmp 0x00558065
    }
    c.eax = 0u;  // 00558063 xor eax, eax
loc_00558065:
    c.esi = R32(c.eax);  // 00558065 mov esi, [eax]
    Push(c, 0xCu);  // 00558067 push 0x0C
    CallAt(c, R32(0x922928u), 0x0055806F);  // 00558069 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0055806F add esp, 0x04
    if (c.eax != c.ebp) {  // 00558074 jz 0x00558088
        W32(c.eax, 0x7F5BA0u);  // 00558076 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x555EA0u);  // 0055807C mov dword ptr [eax+0x04], 0x555EA0
        W32(c.eax + 0x8u, c.esi);  // 00558083 mov [eax+0x08], esi
        goto loc_0055808A;  // 00558086 jmp 0x0055808A
    }
    c.eax = 0u;  // 00558088 xor eax, eax
loc_0055808A:
    Push(c, c.ebp);  // 0055808A push ebp
    Push(c, c.eax);  // 0055808B push eax
    Push(c, c.esi);  // 0055808C push esi
    Push(c, c.ebp);  // 0055808D push ebp
    Push(c, c.ebp);  // 0055808E push ebp
    Push(c, c.ebp);  // 0055808F push ebp
    CallAt(c, R32(0x92216Cu), 0x00558096);  // 00558090 call [0x0092216C]
    c.eax = R32(c.esp + 0x48u);  // 00558096 mov eax, [esp+0x48]
    c.esp = c.esp + 0x18u;  // 0055809A add esp, 0x18
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x5Cu, c.edi);  // 0055809F mov [esp+0x5C], edi
    if (ua != ub) {  // 005580A3 jz 0x005580AE
        Push(c, c.eax);  // 005580A5 push eax
        CallAt(c, 0x002F5E10, 0x005580AB);  // 005580A6 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005580AB add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x54u);  // 005580AE mov ecx, [esp+0x54]
    c.edi = Pop(c);  // 005580B2 pop edi
    c.esi = Pop(c);  // 005580B3 pop esi
    c.ebp = Pop(c);  // 005580B4 pop ebp
    W32(c.fs_base, c.ecx);  // 005580B5 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005580BC pop ebx
    c.esp = c.esp + 0x50u;  // 005580BD add esp, 0x50
    return Ret(c);  // 005580C0 ret
}

// BroLvl_kasserine_Ev03Medic_WaitLoop_55B020 (0055B020): the texts ev03_medic_use_trigger, kass_woundedA_short, kass_woundedA_medic_stand, KAS_E03L10_MED_AlrightTak, 1300, ev03_medic_advance_fchain_switcher, ev03_medic_to_final_position_trigger, targetname, ev03_medic_shot_dead_node00, sniper_position, sniper_fire, sniper_hit, stop magic bullet shield, ev03_medkit, ev03_medkit_pickup_trigger, ev03_tower_sniper, ev03_use_medpack_on_hawkins, ev03_end_shooting_gallery, ev03_last_house_killspawner, ev03_stop_shooting_gallery, ev03_hawkins_goto_node_after_heal, axis, ev03_end_hawkins_node, ev03_end_denley_node, ev03_end_kelly_node, ev03_end_bloomfield_node, ev03_get_back_into_that_house; calls Scr_Wait, BroLvl_kasserine_Event2Dialogue, Scr_WaitTill, ScriptString_FromText, ScriptString_Release, BroScr_TriggerOn, Scr_WaitTillArgs, Scr_HashName, DynArray_Resize, ScrHandle_GetString2C40, Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, Mission_WaitForMessage, BroScr_GetFriendlyChainNode, BroLvl_kassrine_GetOrigin_Spawn_script_origin, Scr_StartThread_ent_str_str_u_u_KASSRINE, BroLvl_kassrine_StartThread_ent_i_PROLOGUE_WaitTill, Scr_Free; the script interface's 0x922928, 0x92216C, 0x9221A4, 0x9221C4, 0x9225C0, 0x922540, 0x922710, 0x922BA0, 0x922B20, 0x9224C0, 0x9226F8, 0x922618, 0x9223A0, 0x92268C, 0x922CAC, 0x922CA4, 0x9221CC, 0x922AB8, 0x922524, 0x92226C, 0x922688, 0x9221E4, 0x9221EC, 0x922B90, 0x922558, 0x922520, 0x922E0C, 0x922210, 0x922D14, 0x922364, 0x9223D0, 0x922730, 0x922AC0, 0x922530, 0x9224A8; a loop; an SEH frame
void BroLvl_kasserine_Ev03Medic_WaitLoop_55B020(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    Push(c, 0xFFFFFFFFu);  // 0055B020 push 0xFFFFFFFF
    Push(c, 0x34B893u);  // 0055B022 push 0x34B893
    c.eax = R32(c.fs_base);  // 0055B027 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0055B02D push eax
    W32(c.fs_base, c.esp);  // 0055B02E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x6Cu;  // 0055B035 sub esp, 0x6C
    Push(c, c.ebx);  // 0055B038 push ebx
    Push(c, c.ebp);  // 0055B039 push ebp
    c.ebx = 0u;  // 0055B03A xor ebx, ebx
    Push(c, c.esi);  // 0055B03C push esi
    W32(c.esp + 0x10u, c.ebx);  // 0055B03D mov [esp+0x10], ebx
    c.eax = R32(0x921E04u);  // 0055B041 mov eax, [0x00921E04]
    Push(c, c.edi);  // 0055B046 push edi
    W32(c.esp + 0x18u, c.ebx);  // 0055B047 mov [esp+0x18], ebx
    Push(c, 0x3F800000u);  // 0055B04B push 0x3F800000
    W8(c.eax + 0x980u, uint8_t((c.ebx & 0xFF)));  // 0055B050 mov byte ptr [eax+0x980], bl
    CallAt(c, 0x0011E4F0, 0x0055B05B);  // 0055B056 call 0x0011E4F0
    c.eax = R32(0x921E04u);  // 0055B05B mov eax, [0x00921E04]
    c.esp = c.esp + 0x4u;  // 0055B060 add esp, 0x04
    if (c.eax != c.ebx) {  // 0055B065 jz 0x0055B06C
        c.eax = c.eax + 0x4u;  // 0055B067 add eax, 0x04
        goto loc_0055B06E;  // 0055B06A jmp 0x0055B06E
    }
    c.eax = 0u;  // 0055B06C xor eax, eax
loc_0055B06E:
    c.esi = R32(c.eax);  // 0055B06E mov esi, [eax]
    Push(c, 0xCu);  // 0055B070 push 0x0C
    CallAt(c, R32(0x922928u), 0x0055B078);  // 0055B072 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0055B078 add esp, 0x04
    if (c.eax != c.ebx) {  // 0055B07D jz 0x0055B091
        W32(c.eax, 0x7F5BA0u);  // 0055B07F mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x54F9A0u);  // 0055B085 mov dword ptr [eax+0x04], 0x54F9A0
        W32(c.eax + 0x8u, c.esi);  // 0055B08C mov [eax+0x08], esi
        goto loc_0055B093;  // 0055B08F jmp 0x0055B093
    }
    c.eax = 0u;  // 0055B091 xor eax, eax
loc_0055B093:
    Push(c, c.ebx);  // 0055B093 push ebx
    Push(c, c.eax);  // 0055B094 push eax
    Push(c, c.esi);  // 0055B095 push esi
    Push(c, c.ebx);  // 0055B096 push ebx
    Push(c, c.ebx);  // 0055B097 push ebx
    Push(c, c.ebx);  // 0055B098 push ebx
    CallAt(c, R32(0x92216Cu), 0x0055B09F);  // 0055B099 call [0x0092216C]
    c.eax = R32(0x921E04u);  // 0055B09F mov eax, [0x00921E04]
    c.esp = c.esp + 0x18u;  // 0055B0A4 add esp, 0x18
    if (c.eax != c.ebx) {  // 0055B0A9 jz 0x0055B0B0
        c.eax = c.eax + 0x4u;  // 0055B0AB add eax, 0x04
        goto loc_0055B0B2;  // 0055B0AE jmp 0x0055B0B2
    }
    c.eax = 0u;  // 0055B0B0 xor eax, eax
loc_0055B0B2:
    c.esi = R32(c.eax);  // 0055B0B2 mov esi, [eax]
    Push(c, 0xCu);  // 0055B0B4 push 0x0C
    CallAt(c, R32(0x922928u), 0x0055B0BC);  // 0055B0B6 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0055B0BC add esp, 0x04
    if (c.eax != c.ebx) {  // 0055B0C1 jz 0x0055B0D5
        W32(c.eax, 0x7F5BA0u);  // 0055B0C3 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x534520u);  // 0055B0C9 mov dword ptr [eax+0x04], 0x534520
        W32(c.eax + 0x8u, c.esi);  // 0055B0D0 mov [eax+0x08], esi
        goto loc_0055B0D7;  // 0055B0D3 jmp 0x0055B0D7
    }
    c.eax = 0u;  // 0055B0D5 xor eax, eax
loc_0055B0D7:
    Push(c, c.ebx);  // 0055B0D7 push ebx
    Push(c, c.eax);  // 0055B0D8 push eax
    Push(c, c.esi);  // 0055B0D9 push esi
    Push(c, c.ebx);  // 0055B0DA push ebx
    Push(c, c.ebx);  // 0055B0DB push ebx
    Push(c, c.ebx);  // 0055B0DC push ebx
    CallAt(c, R32(0x92216Cu), 0x0055B0E3);  // 0055B0DD call [0x0092216C]
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xA8u)));  // 0055B0E3 mov al, byte ptr [esp+0xA8]
    c.esp = c.esp + 0x18u;  // 0055B0EA add esp, 0x18
    if ((c.eax & 0xFF) == 0) goto loc_0055B148;  // 0055B0EF jz 0x0055B148
    c.ecx = R32(0x921E04u);  // 0055B0F1 mov ecx, [0x00921E04]
    if (c.ecx != c.ebx) {  // 0055B0F9 jz 0x0055B100
        c.ecx = c.ecx + 0x4u;  // 0055B0FB add ecx, 0x04
        goto loc_0055B102;  // 0055B0FE jmp 0x0055B102
    }
    c.ecx = 0u;  // 0055B100 xor ecx, ecx
loc_0055B102:
    c.xmm[0] = X86Xmm{};  // 0055B102 xorps xmm0, xmm0
    Push(c, c.ecx);  // 0055B105 push ecx
    c.eax = c.esp;  // 0055B106 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 0055B108 movss [eax], xmm0
    W32(c.esp + 0x94u, c.esp);  // 0055B10C mov [esp+0x94], esp
    Push(c, c.ecx);  // 0055B113 push ecx
    c.eax = c.esp;  // 0055B114 mov eax, esp
    W32(c.eax, 0x5u);  // 0055B116 mov dword ptr [eax], 0x05
    c.edx = R32(0x921E04u);  // 0055B11C mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x8C0u);  // 0055B122 mov eax, [edx+0x8C0]
    W32(c.esp + 0x98u, c.esp);  // 0055B128 mov [esp+0x98], esp
    Push(c, c.eax);  // 0055B12F push eax
    Push(c, c.ecx);  // 0055B130 push ecx
    c.ecx = R32(c.ecx);  // 0055B131 mov ecx, [ecx]
    c.eax = c.esp;  // 0055B133 mov eax, esp
    W32(c.esp + 0xA0u, c.esp);  // 0055B135 mov [esp+0xA0], esp
    W32(c.eax, c.ecx);  // 0055B13C mov [eax], ecx
    CallAt(c, 0x0053C8F0, 0x0055B143);  // 0055B13E call 0x0053C8F0
    c.esp = c.esp + 0x10u;  // 0055B143 add esp, 0x10
    goto loc_0055B174;  // 0055B146 jmp 0x0055B174
loc_0055B148:
    c.eax = R32(0x921E04u);  // 0055B148 mov eax, [0x00921E04]
    if (c.eax != c.ebx) {  // 0055B14F jz 0x0055B156
        c.eax = c.eax + 0x4u;  // 0055B151 add eax, 0x04
        goto loc_0055B158;  // 0055B154 jmp 0x0055B158
    }
    c.eax = 0u;  // 0055B156 xor eax, eax
loc_0055B158:
    c.edx = R32(c.eax);  // 0055B158 mov edx, [eax]
    c.ecx = 0x47635B56u;  // 0055B15A mov ecx, 0x47635B56
    Push(c, c.ecx);  // 0055B15F push ecx
    Push(c, c.ecx);  // 0055B160 push ecx
    c.ecx = c.esp;  // 0055B161 mov ecx, esp
    W32(c.esp + 0x98u, c.esp);  // 0055B163 mov [esp+0x98], esp
    W32(c.ecx, c.edx);  // 0055B16A mov [ecx], edx
    CallAt(c, 0x0011E570, 0x0055B171);  // 0055B16C call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0055B171 add esp, 0x08
loc_0055B174:
    c.eax = R32(0x921E04u);  // 0055B174 mov eax, [0x00921E04]
    if (c.eax != c.ebx) {  // 0055B17B jz 0x0055B182
        c.eax = c.eax + 0x4u;  // 0055B17D add eax, 0x04
        goto loc_0055B184;  // 0055B180 jmp 0x0055B184
    }
    c.eax = 0u;  // 0055B182 xor eax, eax
loc_0055B184:
    c.eax = R32(c.eax);  // 0055B184 mov eax, [eax]
    Push(c, 0x5B5BA628u);  // 0055B186 push 0x5B5BA628
    Push(c, c.eax);  // 0055B18B push eax
    CallAt(c, R32(0x9221A4u), 0x0055B192);  // 0055B18C call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 0055B192 add esp, 0x08
    Push(c, 0x804CE0u);  // 0055B195 push 0x804CE0
    c.ecx = c.esp + 0x94u;  // 0055B19A lea ecx, [esp+0x94]
    CallAt(c, 0x0011EB50, 0x0055B1A6);  // 0055B1A1 call 0x0011EB50
    Push(c, c.ebx);  // 0055B1A6 push ebx
    Push(c, c.ebx);  // 0055B1A7 push ebx
    Push(c, c.ebx);  // 0055B1A8 push ebx
    c.eax = c.esp + 0x9Cu;  // 0055B1A9 lea eax, [esp+0x9C]
    Push(c, 0xD786B4Cu);  // 0055B1B0 push 0xD786B4C
    Push(c, c.eax);  // 0055B1B5 push eax
    W32(c.esp + 0x98u, c.ebx);  // 0055B1B6 mov [esp+0x98], ebx
    CallAt(c, R32(0x9221C4u), 0x0055B1C3);  // 0055B1BD call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0055B1C3 add esp, 0x14
    c.ecx = c.esp + 0x90u;  // 0055B1C6 lea ecx, [esp+0x90]
    c.esi = c.eax;  // 0055B1CD mov esi, eax
    W32(c.esp + 0x84u, 0xFFFFFFFFu);  // 0055B1CF mov dword ptr [esp+0x84], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0055B1DF);  // 0055B1DA call 0x0011D640
    Push(c, c.ecx);  // 0055B1DF push ecx
    c.eax = c.esp;  // 0055B1E0 mov eax, esp
    W32(c.esp + 0x94u, c.esp);  // 0055B1E2 mov [esp+0x94], esp
    W32(c.eax, c.esi);  // 0055B1E9 mov [eax], esi
    CallAt(c, 0x0019B940, 0x0055B1F0);  // 0055B1EB call 0x0019B940
    Push(c, 0x13EE4D09u);  // 0055B1F0 push 0x13EE4D09
    Push(c, c.esi);  // 0055B1F5 push esi
    CallAt(c, R32(0x9225C0u), 0x0055B1FC);  // 0055B1F6 call [0x009225C0]
    c.esp = c.esp + 0xCu;  // 0055B1FC add esp, 0x0C
    c.eax = 0xE2A210CFu;  // 0055B1FF mov eax, 0xE2A210CF
    Push(c, c.eax);  // 0055B204 push eax
    Push(c, c.ecx);  // 0055B205 push ecx
    c.eax = c.esp;  // 0055B206 mov eax, esp
    W32(c.esp + 0x98u, c.esp);  // 0055B208 mov [esp+0x98], esp
    W32(c.eax, c.esi);  // 0055B20F mov [eax], esi
    CallAt(c, 0x0011E570, 0x0055B216);  // 0055B211 call 0x0011E570
    Push(c, c.esi);  // 0055B216 push esi
    CallAt(c, R32(0x922540u), 0x0055B21D);  // 0055B217 call [0x00922540]
    c.eax = R32(0x921E04u);  // 0055B21D mov eax, [0x00921E04]
    c.esp = c.esp + 0xCu;  // 0055B222 add esp, 0x0C
    if (c.eax != c.ebx) {  // 0055B227 jz 0x0055B22E
        c.eax = c.eax + 0x4u;  // 0055B229 add eax, 0x04
        goto loc_0055B230;  // 0055B22C jmp 0x0055B230
    }
    c.eax = 0u;  // 0055B22E xor eax, eax
loc_0055B230:
    c.eax = R32(c.eax);  // 0055B230 mov eax, [eax]
    Push(c, 0x5B5BA628u);  // 0055B232 push 0x5B5BA628
    Push(c, c.eax);  // 0055B237 push eax
    CallAt(c, R32(0x9221A4u), 0x0055B23E);  // 0055B238 call [0x009221A4]
    c.eax = R32(0x921E04u);  // 0055B23E mov eax, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 0055B243 add esp, 0x08
    if (c.eax != c.ebx) {  // 0055B248 jz 0x0055B24F
        c.eax = c.eax + 0x4u;  // 0055B24A add eax, 0x04
        goto loc_0055B251;  // 0055B24D jmp 0x0055B251
    }
    c.eax = 0u;  // 0055B24F xor eax, eax
loc_0055B251:
    c.eax = R32(c.eax);  // 0055B251 mov eax, [eax]
    Push(c, 0xB02B8CEFu);  // 0055B253 push 0xB02B8CEF
    Push(c, c.eax);  // 0055B258 push eax
    CallAt(c, R32(0x9221A4u), 0x0055B25F);  // 0055B259 call [0x009221A4]
    c.esp = c.esp + 0x4u;  // 0055B25F add esp, 0x04
    c.eax = c.esp;  // 0055B262 mov eax, esp
    W32(c.eax, c.ebx);  // 0055B264 mov [eax], ebx
    W32(c.esp + 0x94u, c.esp);  // 0055B266 mov [esp+0x94], esp
    Push(c, c.ecx);  // 0055B26D push ecx
    c.eax = c.esp;  // 0055B26E mov eax, esp
    W32(c.eax, c.ebx);  // 0055B270 mov [eax], ebx
    W32(c.esp + 0x98u, c.esp);  // 0055B272 mov [esp+0x98], esp
    c.eax = 0x199A4u;  // 0055B279 mov eax, 0x199A4
    Push(c, c.eax);  // 0055B27E push eax
    c.ecx = 0x7C70A61Eu;  // 0055B27F mov ecx, 0x7C70A61E
    Push(c, c.ecx);  // 0055B284 push ecx
    Push(c, c.ecx);  // 0055B285 push ecx
    c.ecx = R32(0x921E04u);  // 0055B286 mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x994u);  // 0055B28C mov edx, [ecx+0x994]
    c.eax = c.esp;  // 0055B292 mov eax, esp
    W32(c.esp + 0xA4u, c.esp);  // 0055B294 mov [esp+0xA4], esp
    W32(c.eax, c.edx);  // 0055B29B mov [eax], edx
    CallAt(c, 0x0011E650, 0x0055B2A2);  // 0055B29D call 0x0011E650
    c.eax = R32(0x921E04u);  // 0055B2A2 mov eax, [0x00921E04]
    c.esp = c.esp + 0x14u;  // 0055B2A7 add esp, 0x14
    if (c.eax != c.ebx) {  // 0055B2AC jz 0x0055B2B3
        c.eax = c.eax + 0x4u;  // 0055B2AE add eax, 0x04
        goto loc_0055B2B5;  // 0055B2B1 jmp 0x0055B2B5
    }
    c.eax = 0u;  // 0055B2B3 xor eax, eax
loc_0055B2B5:
    c.esi = R32(c.eax);  // 0055B2B5 mov esi, [eax]
    c.eax = c.esp + 0x90u;  // 0055B2B7 lea eax, [esp+0x90]
    Push(c, 0x803DACu);  // 0055B2BE push 0x803DAC
    Push(c, c.eax);  // 0055B2C3 push eax
    CallAt(c, 0x0011D890, 0x0055B2C9);  // 0055B2C4 call 0x0011D890
    c.ebp = R32(0x921E04u);  // 0055B2C9 mov ebp, [0x00921E04]
    Push(c, 0x14u);  // 0055B2CF push 0x14
    c.edi = c.eax;  // 0055B2D1 mov edi, eax
    c.ebp = c.ebp + 0x8BCu;  // 0055B2D3 add ebp, 0x8BC
    CallAt(c, R32(0x922928u), 0x0055B2DF);  // 0055B2D9 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 0055B2DF add esp, 0x0C
    if (c.eax != c.ebx) {  // 0055B2E4 jz 0x0055B303
        W32(c.eax, 0x7F4A88u);  // 0055B2E6 mov dword ptr [eax], 0x7F4A88
        W32(c.eax + 0x4u, 0x546D40u);  // 0055B2EC mov dword ptr [eax+0x04], 0x546D40
        W32(c.eax + 0x8u, c.esi);  // 0055B2F3 mov [eax+0x08], esi
        c.ecx = R32(c.ebp);  // 0055B2F6 mov ecx, [ebp]
        W32(c.eax + 0xCu, c.ecx);  // 0055B2F9 mov [eax+0x0C], ecx
        c.edx = R32(c.edi);  // 0055B2FC mov edx, [edi]
        W32(c.eax + 0x10u, c.edx);  // 0055B2FE mov [eax+0x10], edx
        goto loc_0055B305;  // 0055B301 jmp 0x0055B305
    }
    c.eax = 0u;  // 0055B303 xor eax, eax
loc_0055B305:
    Push(c, c.ebx);  // 0055B305 push ebx
    Push(c, c.eax);  // 0055B306 push eax
    Push(c, c.esi);  // 0055B307 push esi
    Push(c, c.ebx);  // 0055B308 push ebx
    Push(c, c.ebx);  // 0055B309 push ebx
    Push(c, c.ebx);  // 0055B30A push ebx
    CallAt(c, R32(0x92216Cu), 0x0055B311);  // 0055B30B call [0x0092216C]
    c.eax = R32(0x921E04u);  // 0055B311 mov eax, [0x00921E04]
    c.eax = R32(c.eax + 0x994u);  // 0055B316 mov eax, [eax+0x994]
    Push(c, 0x70B89A4u);  // 0055B31C push 0x70B89A4
    Push(c, 0x70B89A4u);  // 0055B321 push 0x70B89A4
    Push(c, 0x70B89A4u);  // 0055B326 push 0x70B89A4
    Push(c, c.eax);  // 0055B32B push eax
    CallAt(c, R32(0x922710u), 0x0055B332);  // 0055B32C call [0x00922710]
    c.esp = c.esp + 0x28u;  // 0055B332 add esp, 0x28
    W32(c.esp + 0x58u, c.ebx);  // 0055B335 mov [esp+0x58], ebx
    W32(c.esp + 0x5Cu, c.ebx);  // 0055B339 mov [esp+0x5C], ebx
    W32(c.esp + 0x60u, c.ebx);  // 0055B33D mov [esp+0x60], ebx
    Push(c, 0x4u);  // 0055B341 push 0x04
    Push(c, 0x1u);  // 0055B343 push 0x01
    c.ecx = c.esp + 0x60u;  // 0055B345 lea ecx, [esp+0x60]
    W32(c.esp + 0x8Cu, 0x1u);  // 0055B349 mov dword ptr [esp+0x8C], 0x01
    CallAt(c, 0x00015A90, 0x0055B359);  // 0055B354 call 0x00015A90
    c.ecx = R32(0x921E04u);  // 0055B359 mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x994u);  // 0055B35F mov edx, [ecx+0x994]
    c.eax = R32(c.esp + 0x58u);  // 0055B365 mov eax, [esp+0x58]
    c.ecx = c.esp + 0x2Cu;  // 0055B369 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0055B36D push ecx
    W32(c.eax, c.edx);  // 0055B36E mov [eax], edx
    c.ecx = R32(0x921E04u);  // 0055B370 mov ecx, [0x00921E04]
    c.ecx = c.ecx + 0x994u;  // 0055B376 add ecx, 0x994
    CallAt(c, 0x0011A170, 0x0055B381);  // 0055B37C call 0x0011A170
    c.esi = c.eax;  // 0055B381 mov esi, eax
    c.edx = c.esp + 0x30u;  // 0055B383 lea edx, [esp+0x30]
    Push(c, 0x804CC4u);  // 0055B387 push 0x804CC4
    Push(c, c.edx);  // 0055B38C push edx
    W8(c.esp + 0x8Cu, uint8_t(0x2u));  // 0055B38D mov byte ptr [esp+0x8C], 0x02
    CallAt(c, 0x0011D890, 0x0055B39A);  // 0055B395 call 0x0011D890
    c.edi = c.eax;  // 0055B39A mov edi, eax
    c.eax = c.esp + 0x30u;  // 0055B39C lea eax, [esp+0x30]
    Push(c, c.esi);  // 0055B3A0 push esi
    Push(c, c.eax);  // 0055B3A1 push eax
    CallAt(c, 0x0011D8B0, 0x0055B3A7);  // 0055B3A2 call 0x0011D8B0
    c.ecx = R32(0x921E04u);  // 0055B3A7 mov ecx, [0x00921E04]
    c.esp = c.esp + 0x10u;  // 0055B3AD add esp, 0x10
    Push(c, c.eax);  // 0055B3B0 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0055B3B1 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x0055B3BC);  // 0055B3B7 call 0x004641E0
    Push(c, c.edi);  // 0055B3BC push edi
    c.ecx = c.esp + 0x94u;  // 0055B3BD lea ecx, [esp+0x94]
    c.esi = c.eax;  // 0055B3C4 mov esi, eax
    Push(c, c.ecx);  // 0055B3C6 push ecx
    c.ecx = c.esi;  // 0055B3C7 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0055B3CE);  // 0055B3C9 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 0055B3CE mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x90u);  // 0055B3D1 mov eax, [esp+0x90]
    if (c.eax == c.ecx) {  // 0055B3DA jnz 0x0055B3F9
        c.edx = R32(c.edi);  // 0055B3DC mov edx, [edi]
        c.eax = c.esp + 0x34u;  // 0055B3DE lea eax, [esp+0x34]
        Push(c, c.eax);  // 0055B3E2 push eax
        c.ecx = c.esp + 0x20u;  // 0055B3E3 lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 0055B3E7 push ecx
        c.ecx = c.esi;  // 0055B3E8 mov ecx, esi
        W32(c.esp + 0x3Cu, c.edx);  // 0055B3EA mov [esp+0x3C], edx
        W32(c.esp + 0x40u, c.ebx);  // 0055B3EE mov [esp+0x40], ebx
        CallAt(c, 0x004608A0, 0x0055B3F7);  // 0055B3F2 call 0x004608A0
        c.eax = R32(c.eax);  // 0055B3F7 mov eax, [eax]
    }
    c.edx = R32(0x921E04u);  // 0055B3F9 mov edx, [0x00921E04]
    c.esi = R32(c.eax + 0xCu);  // 0055B3FF mov esi, [eax+0x0C]
    c.eax = R32(c.edx + 0x8C8u);  // 0055B402 mov eax, [edx+0x8C8]
    Push(c, c.eax);  // 0055B408 push eax
    c.ecx = c.esp + 0x38u;  // 0055B409 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 0055B40D push ecx
    CallAt(c, R32(0x922BA0u), 0x0055B414);  // 0055B40E call [0x00922BA0]
    c.edx = R32(c.eax);  // 0055B414 mov edx, [eax]
    W32(c.esp + 0x54u, c.edx);  // 0055B416 mov [esp+0x54], edx
    c.ecx = R32(c.eax + 0x4u);  // 0055B41A mov ecx, [eax+0x04]
    W32(c.esp + 0x58u, c.ecx);  // 0055B41D mov [esp+0x58], ecx
    c.edx = R32(c.eax + 0x8u);  // 0055B421 mov edx, [eax+0x08]
    c.eax = R32(0x921E04u);  // 0055B424 mov eax, [0x00921E04]
    W32(c.esp + 0x5Cu, c.edx);  // 0055B429 mov [esp+0x5C], edx
    c.ecx = R32(c.eax + 0x8C8u);  // 0055B42D mov ecx, [eax+0x8C8]
    Push(c, c.ecx);  // 0055B433 push ecx
    c.edx = c.esp + 0x7Cu;  // 0055B434 lea edx, [esp+0x7C]
    Push(c, c.edx);  // 0055B438 push edx
    CallAt(c, R32(0x922B20u), 0x0055B43F);  // 0055B439 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0055B43F mov ecx, [eax]
    W32(c.esp + 0x74u, c.ecx);  // 0055B441 mov [esp+0x74], ecx
    c.edx = R32(c.eax + 0x4u);  // 0055B445 mov edx, [eax+0x04]
    c.ecx = R32(0x921E04u);  // 0055B448 mov ecx, [0x00921E04]
    W32(c.esp + 0x78u, c.edx);  // 0055B44E mov [esp+0x78], edx
    c.eax = R32(c.eax + 0x8u);  // 0055B452 mov eax, [eax+0x08]
    Push(c, c.esi);  // 0055B455 push esi
    W32(c.esp + 0x80u, c.eax);  // 0055B456 mov [esp+0x80], eax
    c.eax = R32(c.ecx + 0x994u);  // 0055B45D mov eax, [ecx+0x994]
    c.edx = c.esp + 0x60u;  // 0055B463 lea edx, [esp+0x60]
    Push(c, c.edx);  // 0055B467 push edx
    c.ecx = c.esp + 0x7Cu;  // 0055B468 lea ecx, [esp+0x7C]
    Push(c, c.ecx);  // 0055B46C push ecx
    Push(c, 0xCE00786Eu);  // 0055B46D push 0xCE00786E
    Push(c, c.eax);  // 0055B472 push eax
    CallAt(c, R32(0x9224C0u), 0x0055B479);  // 0055B473 call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 0055B479 add esp, 0x24
    c.ecx = c.esp + 0x2Cu;  // 0055B47C lea ecx, [esp+0x2C]
    W8(c.esp + 0x84u, uint8_t(0x1u));  // 0055B480 mov byte ptr [esp+0x84], 0x01
    CallAt(c, 0x0011D640, 0x0055B48D);  // 0055B488 call 0x0011D640
    c.edx = c.esp + 0x90u;  // 0055B48D lea edx, [esp+0x90]
    Push(c, 0x8033F0u);  // 0055B494 push 0x8033F0
    Push(c, c.edx);  // 0055B499 push edx
    c.esi = 0xCE00786Eu;  // 0055B49A mov esi, 0xCE00786E
    CallAt(c, 0x0011D890, 0x0055B4A4);  // 0055B49F call 0x0011D890
    c.eax = R32(c.eax);  // 0055B4A4 mov eax, [eax]
    c.esp = c.esp + 0x8u;  // 0055B4A6 add esp, 0x08
    Push(c, c.eax);  // 0055B4A9 push eax
    Push(c, c.esi);  // 0055B4AA push esi
    Push(c, c.ecx);  // 0055B4AB push ecx
    c.ecx = R32(0x921E04u);  // 0055B4AC mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x994u);  // 0055B4B2 mov edx, [ecx+0x994]
    c.eax = c.esp;  // 0055B4B8 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 0055B4BA mov [esp+0x3C], esp
    W32(c.eax, c.edx);  // 0055B4BE mov [eax], edx
    CallAt(c, 0x00135630, 0x0055B4C5);  // 0055B4C0 call 0x00135630
    c.eax = R32(0x921E04u);  // 0055B4C5 mov eax, [0x00921E04]
    c.esp = c.esp + 0xCu;  // 0055B4CA add esp, 0x0C
    if (c.eax != c.ebx) {  // 0055B4CF jz 0x0055B4D6
        c.ecx = c.eax + 0x4u;  // 0055B4D1 lea ecx, [eax+0x04]
        goto loc_0055B4D8;  // 0055B4D4 jmp 0x0055B4D8
    }
    c.ecx = 0u;  // 0055B4D6 xor ecx, ecx
loc_0055B4D8:
    c.xmm[0] = X86Xmm{};  // 0055B4D8 xorps xmm0, xmm0
    c.esi = R32(c.ecx);  // 0055B4DB mov esi, [ecx]
    Push(c, 0x18u);  // 0055B4DD push 0x18
    W32(c.esp + 0x94u, c.xmm[0].u[0]);  // 0055B4DF movss [esp+0x94], xmm0
    c.edi = c.eax + 0x8C0u;  // 0055B4E8 lea edi, [eax+0x8C0]
    CallAt(c, R32(0x922928u), 0x0055B4F4);  // 0055B4EE call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0055B4F4 add esp, 0x04
    ua = c.eax; ub = c.ebx;
    c.ebp = 0x53C8F0u;  // 0055B4F9 mov ebp, 0x53C8F0
    if (ua != ub) {  // 0055B4FE jz 0x0055B524
        c.edx = R32(c.esp + 0x90u);  // 0055B500 mov edx, [esp+0x90]
        W32(c.eax, 0x8023D4u);  // 0055B507 mov dword ptr [eax], 0x8023D4
        W32(c.eax + 0x4u, c.ebp);  // 0055B50D mov [eax+0x04], ebp
        W32(c.eax + 0x8u, c.esi);  // 0055B510 mov [eax+0x08], esi
        c.ecx = R32(c.edi);  // 0055B513 mov ecx, [edi]
        W32(c.eax + 0xCu, c.ecx);  // 0055B515 mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, 0x6u);  // 0055B518 mov dword ptr [eax+0x10], 0x06
        W32(c.eax + 0x14u, c.edx);  // 0055B51F mov [eax+0x14], edx
        goto loc_0055B526;  // 0055B522 jmp 0x0055B526
    }
    c.eax = 0u;  // 0055B524 xor eax, eax
loc_0055B526:
    Push(c, c.ebx);  // 0055B526 push ebx
    Push(c, c.eax);  // 0055B527 push eax
    Push(c, c.esi);  // 0055B528 push esi
    Push(c, c.ebx);  // 0055B529 push ebx
    Push(c, c.ebx);  // 0055B52A push ebx
    Push(c, c.ebx);  // 0055B52B push ebx
    CallAt(c, R32(0x92216Cu), 0x0055B532);  // 0055B52C call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 0055B532 add esp, 0x14
    c.eax = c.esp;  // 0055B535 mov eax, esp
    W32(c.eax, c.ebx);  // 0055B537 mov [eax], ebx
    W32(c.esp + 0x94u, c.esp);  // 0055B539 mov [esp+0x94], esp
    Push(c, c.ecx);  // 0055B540 push ecx
    c.eax = c.esp;  // 0055B541 mov eax, esp
    W32(c.eax, c.ebx);  // 0055B543 mov [eax], ebx
    W32(c.esp + 0x98u, c.esp);  // 0055B545 mov [esp+0x98], esp
    c.eax = 0x199A4u;  // 0055B54C mov eax, 0x199A4
    Push(c, c.eax);  // 0055B551 push eax
    c.ecx = 0xCE00786Eu;  // 0055B552 mov ecx, 0xCE00786E
    Push(c, c.ecx);  // 0055B557 push ecx
    Push(c, c.ecx);  // 0055B558 push ecx
    c.ecx = R32(0x921E04u);  // 0055B559 mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x994u);  // 0055B55F mov edx, [ecx+0x994]
    c.eax = c.esp;  // 0055B565 mov eax, esp
    W32(c.esp + 0xA4u, c.esp);  // 0055B567 mov [esp+0xA4], esp
    W32(c.eax, c.edx);  // 0055B56E mov [eax], edx
    CallAt(c, 0x0011E650, 0x0055B575);  // 0055B570 call 0x0011E650
    c.xmm[0] = X86Xmm{};  // 0055B575 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EFCCu));  // 0055B578 movss xmm1, dword ptr [0x0083EFCC]
    c.eax = R32(0x921E04u);  // 0055B580 mov eax, [0x00921E04]
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 0055B585 movss [esp+0x78], xmm0
    W32(c.esp + 0x7Cu, c.xmm[1].u[0]);  // 0055B58B movss [esp+0x7C], xmm1
    W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 0055B591 movss [esp+0x80], xmm0
    c.ecx = R32(c.eax + 0x994u);  // 0055B59A mov ecx, [eax+0x994]
    Push(c, c.ecx);  // 0055B5A0 push ecx
    c.edx = c.esp + 0x88u;  // 0055B5A1 lea edx, [esp+0x88]
    Push(c, c.edx);  // 0055B5A8 push edx
    CallAt(c, R32(0x922B20u), 0x0055B5AF);  // 0055B5A9 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0055B5AF mov ecx, [eax]
    W32(c.esp + 0x68u, c.ecx);  // 0055B5B1 mov [esp+0x68], ecx
    c.edx = R32(c.eax + 0x4u);  // 0055B5B5 mov edx, [eax+0x04]
    c.ecx = R32(0x921E04u);  // 0055B5B8 mov ecx, [0x00921E04]
    W32(c.esp + 0x6Cu, c.edx);  // 0055B5BE mov [esp+0x6C], edx
    c.eax = R32(c.eax + 0x8u);  // 0055B5C2 mov eax, [eax+0x08]
    Push(c, c.ebx);  // 0055B5C5 push ebx
    W32(c.esp + 0x74u, c.eax);  // 0055B5C6 mov [esp+0x74], eax
    c.eax = R32(c.ecx + 0x994u);  // 0055B5CA mov eax, [ecx+0x994]
    c.edx = c.esp + 0x84u;  // 0055B5D0 lea edx, [esp+0x84]
    Push(c, c.edx);  // 0055B5D7 push edx
    c.ecx = c.esp + 0x70u;  // 0055B5D8 lea ecx, [esp+0x70]
    Push(c, c.ecx);  // 0055B5DC push ecx
    Push(c, c.eax);  // 0055B5DD push eax
    CallAt(c, R32(0x9226F8u), 0x0055B5E4);  // 0055B5DE call [0x009226F8]
    c.esp = c.esp + 0x28u;  // 0055B5E4 add esp, 0x28
    c.ecx = c.esp;  // 0055B5E7 mov ecx, esp
    W32(c.esp + 0x94u, c.esp);  // 0055B5E9 mov [esp+0x94], esp
    Push(c, 0x804CBCu);  // 0055B5F0 push 0x804CBC
    CallAt(c, 0x0011EB50, 0x0055B5FA);  // 0055B5F5 call 0x0011EB50
    c.edx = c.esp + 0x94u;  // 0055B5FA lea edx, [esp+0x94]
    Push(c, c.edx);  // 0055B601 push edx
    CallAt(c, 0x001AA3B0, 0x0055B607);  // 0055B602 call 0x001AA3B0
    c.eax = R32(c.eax);  // 0055B607 mov eax, [eax]
    c.ecx = R32(0x921E04u);  // 0055B609 mov ecx, [0x00921E04]
    c.edx = c.esp + 0x20u;  // 0055B60F lea edx, [esp+0x20]
    W32(c.esp + 0x20u, c.eax);  // 0055B613 mov [esp+0x20], eax
    c.eax = R32(c.ecx + 0x7F8u);  // 0055B617 mov eax, [ecx+0x7F8]
    Push(c, c.edx);  // 0055B61D push edx
    Push(c, c.eax);  // 0055B61E push eax
    CallAt(c, R32(0x922618u), 0x0055B625);  // 0055B61F call [0x00922618]
    c.eax = R32(0x921E04u);  // 0055B625 mov eax, [0x00921E04]
    c.esi = R32(c.eax + 0x994u);  // 0055B62A mov esi, [eax+0x994]
    Push(c, 0xCu);  // 0055B630 push 0x0C
    CallAt(c, R32(0x922928u), 0x0055B638);  // 0055B632 call [0x00922928]
    c.esp = c.esp + 0x14u;  // 0055B638 add esp, 0x14
    if (c.eax != c.ebx) {  // 0055B63D jz 0x0055B651
        W32(c.eax, 0x7F5BA0u);  // 0055B63F mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x531FB0u);  // 0055B645 mov dword ptr [eax+0x04], 0x531FB0
        W32(c.eax + 0x8u, c.esi);  // 0055B64C mov [eax+0x08], esi
        goto loc_0055B653;  // 0055B64F jmp 0x0055B653
    }
    c.eax = 0u;  // 0055B651 xor eax, eax
loc_0055B653:
    Push(c, c.ebx);  // 0055B653 push ebx
    Push(c, c.eax);  // 0055B654 push eax
    Push(c, c.esi);  // 0055B655 push esi
    Push(c, c.ebx);  // 0055B656 push ebx
    Push(c, c.ebx);  // 0055B657 push ebx
    Push(c, c.ebx);  // 0055B658 push ebx
    CallAt(c, R32(0x92216Cu), 0x0055B65F);  // 0055B659 call [0x0092216C]
    c.ecx = R32(0x921E04u);  // 0055B65F mov ecx, [0x00921E04]
    c.eax = R32(c.ecx + 0x994u);  // 0055B665 mov eax, [ecx+0x994]
    Push(c, c.ebx);  // 0055B66B push ebx
    Push(c, 0x1u);  // 0055B66C push 0x01
    Push(c, 0x1u);  // 0055B66E push 0x01
    Push(c, c.eax);  // 0055B670 push eax
    CallAt(c, R32(0x9223A0u), 0x0055B677);  // 0055B671 call [0x009223A0]
    c.eax = R32(0x921E04u);  // 0055B677 mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x7F8u);  // 0055B67C mov ecx, [eax+0x7F8]
    c.eax = R32(c.eax + 0x994u);  // 0055B682 mov eax, [eax+0x994]
    Push(c, c.ecx);  // 0055B688 push ecx
    Push(c, c.eax);  // 0055B689 push eax
    CallAt(c, R32(0x92268Cu), 0x0055B690);  // 0055B68A call [0x0092268C]
    c.edx = R32(0x921E04u);  // 0055B690 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x994u);  // 0055B696 mov eax, [edx+0x994]
    Push(c, 0x1u);  // 0055B69C push 0x01
    Push(c, c.eax);  // 0055B69E push eax
    CallAt(c, R32(0x922CACu), 0x0055B6A5);  // 0055B69F call [0x00922CAC]
    c.ecx = R32(0x921E04u);  // 0055B6A5 mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x994u);  // 0055B6AB mov edx, [ecx+0x994]
    Push(c, c.ebx);  // 0055B6B1 push ebx
    Push(c, c.edx);  // 0055B6B2 push edx
    CallAt(c, R32(0x922CA4u), 0x0055B6B9);  // 0055B6B3 call [0x00922CA4]
    c.eax = R32(0x921E04u);  // 0055B6B9 mov eax, [0x00921E04]
    c.eax = R32(c.eax + 0x994u);  // 0055B6BE mov eax, [eax+0x994]
    c.esp = c.esp + 0x40u;  // 0055B6C4 add esp, 0x40
    Push(c, 0x738B1A5u);  // 0055B6C7 push 0x738B1A5
    Push(c, 0x738B1A5u);  // 0055B6CC push 0x738B1A5
    Push(c, 0xC1165808u);  // 0055B6D1 push 0xC1165808
    Push(c, c.eax);  // 0055B6D6 push eax
    CallAt(c, R32(0x922710u), 0x0055B6DD);  // 0055B6D7 call [0x00922710]
    c.esp = c.esp + 0x10u;  // 0055B6DD add esp, 0x10
    Push(c, 0x804C98u);  // 0055B6E0 push 0x804C98
    c.ecx = c.esp + 0x94u;  // 0055B6E5 lea ecx, [esp+0x94]
    CallAt(c, 0x0011EB50, 0x0055B6F1);  // 0055B6EC call 0x0011EB50
    Push(c, c.ebx);  // 0055B6F1 push ebx
    Push(c, c.ebx);  // 0055B6F2 push ebx
    Push(c, c.ebx);  // 0055B6F3 push ebx
    c.ecx = c.esp + 0x9Cu;  // 0055B6F4 lea ecx, [esp+0x9C]
    Push(c, 0xD786B4Cu);  // 0055B6FB push 0xD786B4C
    Push(c, c.ecx);  // 0055B700 push ecx
    W8(c.esp + 0x98u, uint8_t(0x3u));  // 0055B701 mov byte ptr [esp+0x98], 0x03
    CallAt(c, R32(0x9221C4u), 0x0055B70F);  // 0055B709 call [0x009221C4]
    Push(c, 0xCu);  // 0055B70F push 0x0C
    c.esi = c.eax;  // 0055B711 mov esi, eax
    CallAt(c, R32(0x922928u), 0x0055B719);  // 0055B713 call [0x00922928]
    c.esp = c.esp + 0x18u;  // 0055B719 add esp, 0x18
    if (c.eax != c.ebx) {  // 0055B71E jz 0x0055B732
        W32(c.eax, 0x7F5BA0u);  // 0055B720 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x534FE0u);  // 0055B726 mov dword ptr [eax+0x04], 0x534FE0
        W32(c.eax + 0x8u, c.esi);  // 0055B72D mov [eax+0x08], esi
        goto loc_0055B734;  // 0055B730 jmp 0x0055B734
    }
    c.eax = 0u;  // 0055B732 xor eax, eax
loc_0055B734:
    Push(c, c.ebx);  // 0055B734 push ebx
    Push(c, c.eax);  // 0055B735 push eax
    Push(c, c.esi);  // 0055B736 push esi
    Push(c, c.ebx);  // 0055B737 push ebx
    Push(c, c.ebx);  // 0055B738 push ebx
    Push(c, c.ebx);  // 0055B739 push ebx
    CallAt(c, R32(0x92216Cu), 0x0055B740);  // 0055B73A call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0055B740 add esp, 0x18
    c.ecx = c.esp + 0x90u;  // 0055B743 lea ecx, [esp+0x90]
    W8(c.esp + 0x84u, uint8_t(0x1u));  // 0055B74A mov byte ptr [esp+0x84], 0x01
    CallAt(c, 0x0011D640, 0x0055B757);  // 0055B752 call 0x0011D640
    Push(c, 0x804C70u);  // 0055B757 push 0x804C70
    c.ecx = c.esp + 0x94u;  // 0055B75C lea ecx, [esp+0x94]
    CallAt(c, 0x0011EB50, 0x0055B768);  // 0055B763 call 0x0011EB50
    Push(c, c.ebx);  // 0055B768 push ebx
    Push(c, c.ebx);  // 0055B769 push ebx
    Push(c, c.ebx);  // 0055B76A push ebx
    c.edx = c.esp + 0x9Cu;  // 0055B76B lea edx, [esp+0x9C]
    Push(c, 0xD786B4Cu);  // 0055B772 push 0xD786B4C
    Push(c, c.edx);  // 0055B777 push edx
    W8(c.esp + 0x98u, uint8_t(0x4u));  // 0055B778 mov byte ptr [esp+0x98], 0x04
    CallAt(c, R32(0x9221C4u), 0x0055B786);  // 0055B780 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0055B786 add esp, 0x14
    c.ecx = c.esp + 0x90u;  // 0055B789 lea ecx, [esp+0x90]
    c.esi = c.eax;  // 0055B790 mov esi, eax
    W8(c.esp + 0x84u, uint8_t(0x1u));  // 0055B792 mov byte ptr [esp+0x84], 0x01
    CallAt(c, 0x0011D640, 0x0055B79F);  // 0055B79A call 0x0011D640
    Push(c, 0x82DDA8u);  // 0055B79F push 0x82DDA8
    c.ecx = c.esp + 0x20u;  // 0055B7A4 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0055B7AD);  // 0055B7A8 call 0x0011EB50
    Push(c, 0x804C54u);  // 0055B7AD push 0x804C54
    c.ecx = c.esp + 0x94u;  // 0055B7B2 lea ecx, [esp+0x94]
    W8(c.esp + 0x88u, uint8_t(0x5u));  // 0055B7B9 mov byte ptr [esp+0x88], 0x05
    CallAt(c, 0x0011EB50, 0x0055B7C6);  // 0055B7C1 call 0x0011EB50
    Push(c, c.ebx);  // 0055B7C6 push ebx
    Push(c, c.ebx);  // 0055B7C7 push ebx
    c.eax = c.esp + 0x24u;  // 0055B7C8 lea eax, [esp+0x24]
    Push(c, c.eax);  // 0055B7CC push eax
    c.ecx = c.esp + 0x9Cu;  // 0055B7CD lea ecx, [esp+0x9C]
    Push(c, c.ecx);  // 0055B7D4 push ecx
    W8(c.esp + 0x94u, uint8_t(0x6u));  // 0055B7D5 mov byte ptr [esp+0x94], 0x06
    CallAt(c, R32(0x9221CCu), 0x0055B7E3);  // 0055B7DD call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0055B7E3 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x10u, c.eax);  // 0055B7E9 mov [esp+0x10], eax
    if (ua == ub) {  // 0055B7ED jnz 0x0055B7F3
        W32(c.esp + 0x10u, c.ebx);  // 0055B7EF mov [esp+0x10], ebx
    }
    c.ecx = c.esp + 0x90u;  // 0055B7F3 lea ecx, [esp+0x90]
    W8(c.esp + 0x84u, uint8_t(0x5u));  // 0055B7FA mov byte ptr [esp+0x84], 0x05
    CallAt(c, 0x0011D640, 0x0055B807);  // 0055B802 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 0055B807 lea ecx, [esp+0x1C]
    W8(c.esp + 0x84u, uint8_t(0x1u));  // 0055B80B mov byte ptr [esp+0x84], 0x01
    CallAt(c, 0x0011D640, 0x0055B818);  // 0055B813 call 0x0011D640
    c.eax = 0xE2A210CFu;  // 0055B818 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 0055B81D push eax
    Push(c, c.ecx);  // 0055B81E push ecx
    c.eax = c.esp;  // 0055B81F mov eax, esp
    W32(c.esp + 0x98u, c.esp);  // 0055B821 mov [esp+0x98], esp
    W32(c.eax, c.esi);  // 0055B828 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0055B82F);  // 0055B82A call 0x0011E570
    c.eax = R32(0x921E04u);  // 0055B82F mov eax, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 0055B834 add esp, 0x08
    if (c.eax != c.ebx) {  // 0055B839 jz 0x0055B840
        c.eax = c.eax + 0x4u;  // 0055B83B add eax, 0x04
        goto loc_0055B842;  // 0055B83E jmp 0x0055B842
    }
    c.eax = 0u;  // 0055B840 xor eax, eax
loc_0055B842:
    c.eax = R32(c.eax);  // 0055B842 mov eax, [eax]
    Push(c, 0xB215667u);  // 0055B844 push 0xB215667
    Push(c, c.eax);  // 0055B849 push eax
    CallAt(c, R32(0x9221A4u), 0x0055B850);  // 0055B84A call [0x009221A4]
    c.eax = R32(0x921E04u);  // 0055B850 mov eax, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 0055B855 add esp, 0x08
    if (c.eax != c.ebx) {  // 0055B85A jz 0x0055B861
        c.ecx = c.eax + 0x4u;  // 0055B85C lea ecx, [eax+0x04]
        goto loc_0055B863;  // 0055B85F jmp 0x0055B863
    }
    c.ecx = 0u;  // 0055B861 xor ecx, ecx
loc_0055B863:
    c.xmm[0] = X86Xmm{};  // 0055B863 xorps xmm0, xmm0
    c.esi = R32(c.ecx);  // 0055B866 mov esi, [ecx]
    Push(c, 0x18u);  // 0055B868 push 0x18
    W32(c.esp + 0x94u, c.xmm[0].u[0]);  // 0055B86A movss [esp+0x94], xmm0
    c.edi = c.eax + 0x8C0u;  // 0055B873 lea edi, [eax+0x8C0]
    CallAt(c, R32(0x922928u), 0x0055B87F);  // 0055B879 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0055B87F add esp, 0x04
    ua = c.eax;
    c.ebx = 0x7u;  // 0055B884 mov ebx, 0x07
    if (ua != 0) {  // 0055B889 jz 0x0055B8AB
        c.ecx = R32(c.esp + 0x90u);  // 0055B88B mov ecx, [esp+0x90]
        W32(c.eax, 0x8023D4u);  // 0055B892 mov dword ptr [eax], 0x8023D4
        W32(c.eax + 0x4u, c.ebp);  // 0055B898 mov [eax+0x04], ebp
        W32(c.eax + 0x8u, c.esi);  // 0055B89B mov [eax+0x08], esi
        c.edx = R32(c.edi);  // 0055B89E mov edx, [edi]
        W32(c.eax + 0xCu, c.edx);  // 0055B8A0 mov [eax+0x0C], edx
        W32(c.eax + 0x10u, c.ebx);  // 0055B8A3 mov [eax+0x10], ebx
        W32(c.eax + 0x14u, c.ecx);  // 0055B8A6 mov [eax+0x14], ecx
        goto loc_0055B8AD;  // 0055B8A9 jmp 0x0055B8AD
    }
    c.eax = 0u;  // 0055B8AB xor eax, eax
loc_0055B8AD:
    Push(c, 0x0u);  // 0055B8AD push 0x00
    Push(c, c.eax);  // 0055B8AF push eax
    Push(c, c.esi);  // 0055B8B0 push esi
    Push(c, 0x0u);  // 0055B8B1 push 0x00
    Push(c, 0x0u);  // 0055B8B3 push 0x00
    Push(c, 0x0u);  // 0055B8B5 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0055B8BD);  // 0055B8B7 call [0x0092216C]
    c.edx = R32(0x921E04u);  // 0055B8BD mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x994u);  // 0055B8C3 mov eax, [edx+0x994]
    Push(c, 0x0u);  // 0055B8C9 push 0x00
    Push(c, 0x1u);  // 0055B8CB push 0x01
    Push(c, 0x1u);  // 0055B8CD push 0x01
    Push(c, c.eax);  // 0055B8CF push eax
    CallAt(c, R32(0x9223A0u), 0x0055B8D6);  // 0055B8D0 call [0x009223A0]
    c.eax = R32(c.esp + 0x38u);  // 0055B8D6 mov eax, [esp+0x38]
    Push(c, c.eax);  // 0055B8DA push eax
    c.ecx = c.esp + 0x90u;  // 0055B8DB lea ecx, [esp+0x90]
    Push(c, c.ecx);  // 0055B8E2 push ecx
    CallAt(c, R32(0x922AB8u), 0x0055B8E9);  // 0055B8E3 call [0x00922AB8]
    c.edx = R32(c.eax);  // 0055B8E9 mov edx, [eax]
    LoadSS(c, 0, R32(0x922EB8u));  // 0055B8EB movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x4Cu, c.edx);  // 0055B8F3 mov [esp+0x4C], edx
    c.ecx = R32(c.eax + 0x4u);  // 0055B8F7 mov ecx, [eax+0x04]
    W32(c.esp + 0x50u, c.ecx);  // 0055B8FA mov [esp+0x50], ecx
    c.edx = R32(c.eax + 0x8u);  // 0055B8FE mov edx, [eax+0x08]
    c.eax = R32(0x921E04u);  // 0055B901 mov eax, [0x00921E04]
    c.ecx = c.esp + 0x64u;  // 0055B906 lea ecx, [esp+0x64]
    W32(c.esp + 0x54u, c.edx);  // 0055B90A mov [esp+0x54], edx
    c.eax = R32(c.eax + 0x994u);  // 0055B90E mov eax, [eax+0x994]
    Push(c, c.ecx);  // 0055B914 push ecx
    Push(c, c.eax);  // 0055B915 push eax
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 0055B916 movss [esp+0x6C], xmm0
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 0055B91C movss [esp+0x70], xmm0
    W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 0055B922 movss [esp+0x74], xmm0
    CallAt(c, R32(0x922524u), 0x0055B92E);  // 0055B928 call [0x00922524]
    c.edx = R32(c.esp + 0x6Cu);  // 0055B92E mov edx, [esp+0x6C]
    c.eax = R32(c.esp + 0x70u);  // 0055B932 mov eax, [esp+0x70]
    c.ecx = R32(c.esp + 0x74u);  // 0055B936 mov ecx, [esp+0x74]
    W32(c.esp + 0x84u, c.edx);  // 0055B93A mov [esp+0x84], edx
    c.edx = c.esp + 0x54u;  // 0055B941 lea edx, [esp+0x54]
    W32(c.esp + 0x88u, c.eax);  // 0055B945 mov [esp+0x88], eax
    Push(c, c.edx);  // 0055B94C push edx
    c.eax = c.esp + 0x88u;  // 0055B94D lea eax, [esp+0x88]
    Push(c, c.eax);  // 0055B954 push eax
    W32(c.esp + 0x94u, c.ecx);  // 0055B955 mov [esp+0x94], ecx
    CallAt(c, R32(0x92226Cu), 0x0055B962);  // 0055B95C call [0x0092226C]
    x87_push(c, double(F(0x83EFF8u)));  // 0055B962 fld [0x0083EFF8]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 0055B968 fxch st1
    c.esp = c.esp + 0x40u;  // 0055B96A add esp, 0x40
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0055B96D fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0055B96F fstp st0
    if (!(da > db)) goto loc_0055BA34;  // 0055B971 jbe 0x0055BA34
    goto loc_0055B980;  // 0055B977 jmp 0x0055B980
loc_0055B980:
    c.ecx = R32(0x921E04u);  // 0055B980 mov ecx, [0x00921E04]
    c.eax = R32(c.ecx + 0x994u);  // 0055B986 mov eax, [ecx+0x994]
    c.edx = c.esp + 0x10u;  // 0055B98C lea edx, [esp+0x10]
    Push(c, c.edx);  // 0055B990 push edx
    Push(c, c.eax);  // 0055B991 push eax
    CallAt(c, R32(0x922688u), 0x0055B998);  // 0055B992 call [0x00922688]
    Push(c, 0x3F000000u);  // 0055B998 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x0055B9A2);  // 0055B99D call 0x0011E4F0
    c.eax = R32(c.esp + 0x1Cu);  // 0055B9A2 mov eax, [esp+0x1C]
    Push(c, c.eax);  // 0055B9A6 push eax
    c.ecx = c.esp + 0x74u;  // 0055B9A7 lea ecx, [esp+0x74]
    Push(c, c.ecx);  // 0055B9AB push ecx
    CallAt(c, R32(0x922AB8u), 0x0055B9B2);  // 0055B9AC call [0x00922AB8]
    c.edx = R32(c.eax);  // 0055B9B2 mov edx, [eax]
    LoadSS(c, 0, R32(0x922EB8u));  // 0055B9B4 movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x30u, c.edx);  // 0055B9BC mov [esp+0x30], edx
    c.ecx = R32(c.eax + 0x4u);  // 0055B9C0 mov ecx, [eax+0x04]
    W32(c.esp + 0x34u, c.ecx);  // 0055B9C3 mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x8u);  // 0055B9C7 mov edx, [eax+0x08]
    c.eax = R32(0x921E04u);  // 0055B9CA mov eax, [0x00921E04]
    c.ecx = c.esp + 0x48u;  // 0055B9CF lea ecx, [esp+0x48]
    W32(c.esp + 0x38u, c.edx);  // 0055B9D3 mov [esp+0x38], edx
    c.eax = R32(c.eax + 0x994u);  // 0055B9D7 mov eax, [eax+0x994]
    Push(c, c.ecx);  // 0055B9DD push ecx
    Push(c, c.eax);  // 0055B9DE push eax
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0055B9DF movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 0055B9E5 movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 0055B9EB movss [esp+0x58], xmm0
    CallAt(c, R32(0x922524u), 0x0055B9F7);  // 0055B9F1 call [0x00922524]
    c.edx = R32(c.esp + 0x50u);  // 0055B9F7 mov edx, [esp+0x50]
    c.eax = R32(c.esp + 0x54u);  // 0055B9FB mov eax, [esp+0x54]
    c.ecx = R32(c.esp + 0x58u);  // 0055B9FF mov ecx, [esp+0x58]
    W32(c.esp + 0x68u, c.edx);  // 0055BA03 mov [esp+0x68], edx
    c.edx = c.esp + 0x38u;  // 0055BA07 lea edx, [esp+0x38]
    W32(c.esp + 0x6Cu, c.eax);  // 0055BA0B mov [esp+0x6C], eax
    Push(c, c.edx);  // 0055BA0F push edx
    c.eax = c.esp + 0x6Cu;  // 0055BA10 lea eax, [esp+0x6C]
    Push(c, c.eax);  // 0055BA14 push eax
    W32(c.esp + 0x78u, c.ecx);  // 0055BA15 mov [esp+0x78], ecx
    CallAt(c, R32(0x92226Cu), 0x0055BA1F);  // 0055BA19 call [0x0092226C]
    x87_push(c, double(F(0x83EFF8u)));  // 0055BA1F fld [0x0083EFF8]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 0055BA25 fxch st1
    c.esp = c.esp + 0x24u;  // 0055BA27 add esp, 0x24
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0055BA2A fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0055BA2C fstp st0
    if (da > db) goto loc_0055B980;  // 0055BA2E jnbe 0x0055B980
loc_0055BA34:
    c.ecx = R32(0x921E04u);  // 0055BA34 mov ecx, [0x00921E04]
    c.eax = R32(c.ecx + 0x994u);  // 0055BA3A mov eax, [ecx+0x994]
    Push(c, 0x5DCE489Bu);  // 0055BA40 push 0x5DCE489B
    Push(c, c.eax);  // 0055BA45 push eax
    CallAt(c, R32(0x9221A4u), 0x0055BA4C);  // 0055BA46 call [0x009221A4]
    c.edx = R32(0x921E04u);  // 0055BA4C mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x994u);  // 0055BA52 mov eax, [edx+0x994]
    Push(c, 0x0u);  // 0055BA58 push 0x00
    Push(c, 0x0u);  // 0055BA5A push 0x00
    Push(c, 0x0u);  // 0055BA5C push 0x00
    Push(c, c.eax);  // 0055BA5E push eax
    CallAt(c, R32(0x9223A0u), 0x0055BA65);  // 0055BA5F call [0x009223A0]
    c.eax = R32(c.esp + 0x28u);  // 0055BA65 mov eax, [esp+0x28]
    Push(c, c.eax);  // 0055BA69 push eax
    c.ecx = c.esp + 0x8Cu;  // 0055BA6A lea ecx, [esp+0x8C]
    Push(c, c.ecx);  // 0055BA71 push ecx
    CallAt(c, R32(0x922AB8u), 0x0055BA78);  // 0055BA72 call [0x00922AB8]
    c.ecx = R32(c.eax);  // 0055BA78 mov ecx, [eax]
    c.esp = c.esp + 0x14u;  // 0055BA7A add esp, 0x14
    c.edx = c.esp;  // 0055BA7D mov edx, esp
    W32(c.edx, c.ecx);  // 0055BA7F mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 0055BA81 mov ecx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0055BA84 mov eax, [eax+0x08]
    W32(c.edx + 0x4u, c.ecx);  // 0055BA87 mov [edx+0x04], ecx
    Push(c, c.ecx);  // 0055BA8A push ecx
    c.ecx = R32(0x921E04u);  // 0055BA8B mov ecx, [0x00921E04]
    W32(c.edx + 0x8u, c.eax);  // 0055BA91 mov [edx+0x08], eax
    c.edx = R32(c.ecx + 0x994u);  // 0055BA94 mov edx, [ecx+0x994]
    c.eax = c.esp;  // 0055BA9A mov eax, esp
    W32(c.esp + 0xA0u, c.esp);  // 0055BA9C mov [esp+0xA0], esp
    W32(c.eax, c.edx);  // 0055BAA3 mov [eax], edx
    CallAt(c, 0x00531AA0, 0x0055BAAA);  // 0055BAA5 call 0x00531AA0
    c.eax = R32(0x921E04u);  // 0055BAAA mov eax, [0x00921E04]
    c.esp = c.esp + 0x10u;  // 0055BAAF add esp, 0x10
    if (c.eax != 0) {  // 0055BAB4 jz 0x0055BABB
        c.eax = c.eax + 0x4u;  // 0055BAB6 add eax, 0x04
        goto loc_0055BABD;  // 0055BAB9 jmp 0x0055BABD
    }
    c.eax = 0u;  // 0055BABB xor eax, eax
loc_0055BABD:
    c.eax = R32(c.eax);  // 0055BABD mov eax, [eax]
    Push(c, 0xF08047C6u);  // 0055BABF push 0xF08047C6
    Push(c, c.eax);  // 0055BAC4 push eax
    CallAt(c, R32(0x9221A4u), 0x0055BACB);  // 0055BAC5 call [0x009221A4]
    Push(c, 0x40000000u);  // 0055BACB push 0x40000000
    CallAt(c, 0x0011E4F0, 0x0055BAD5);  // 0055BAD0 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 0055BAD5 add esp, 0x0C
    Push(c, 0x80273Cu);  // 0055BAD8 push 0x80273C
    c.ecx = c.esp + 0x94u;  // 0055BADD lea ecx, [esp+0x94]
    CallAt(c, 0x0011EB50, 0x0055BAE9);  // 0055BAE4 call 0x0011EB50
    Push(c, 0x0u);  // 0055BAE9 push 0x00
    Push(c, 0x0u);  // 0055BAEB push 0x00
    Push(c, 0x0u);  // 0055BAED push 0x00
    c.eax = c.esp + 0x9Cu;  // 0055BAEF lea eax, [esp+0x9C]
    Push(c, 0xD786B4Cu);  // 0055BAF6 push 0xD786B4C
    Push(c, c.eax);  // 0055BAFB push eax
    W8(c.esp + 0x98u, uint8_t((c.ebx & 0xFF)));  // 0055BAFC mov byte ptr [esp+0x98], bl
    CallAt(c, R32(0x9221C4u), 0x0055BB09);  // 0055BB03 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0055BB09 add esp, 0x14
    c.ecx = c.esp + 0x90u;  // 0055BB0C lea ecx, [esp+0x90]
    c.esi = c.eax;  // 0055BB13 mov esi, eax
    W8(c.esp + 0x84u, uint8_t(0x1u));  // 0055BB15 mov byte ptr [esp+0x84], 0x01
    CallAt(c, 0x0011D640, 0x0055BB22);  // 0055BB1D call 0x0011D640
    Push(c, 0x80272Cu);  // 0055BB22 push 0x80272C
    c.ecx = c.esp + 0x94u;  // 0055BB27 lea ecx, [esp+0x94]
    CallAt(c, 0x0011EB50, 0x0055BB33);  // 0055BB2E call 0x0011EB50
    Push(c, 0x0u);  // 0055BB33 push 0x00
    Push(c, 0x1u);  // 0055BB35 push 0x01
    Push(c, 0x25635B90u);  // 0055BB37 push 0x25635B90
    c.ecx = c.esp + 0x9Cu;  // 0055BB3C lea ecx, [esp+0x9C]
    Push(c, c.ecx);  // 0055BB43 push ecx
    c.ebx = 0x8u;  // 0055BB44 mov ebx, 0x08
    Push(c, c.esi);  // 0055BB49 push esi
    W8(c.esp + 0x98u, uint8_t((c.ebx & 0xFF)));  // 0055BB4A mov byte ptr [esp+0x98], bl
    CallAt(c, R32(0x9221E4u), 0x0055BB57);  // 0055BB51 call [0x009221E4]
    c.edx = R32(0x921E04u);  // 0055BB57 mov edx, [0x00921E04]
    c.esp = c.esp + 0x14u;  // 0055BB5D add esp, 0x14
    c.ecx = c.esp + 0x90u;  // 0055BB60 lea ecx, [esp+0x90]
    W32(c.edx + 0x8F8u, c.eax);  // 0055BB67 mov [edx+0x8F8], eax
    W8(c.esp + 0x84u, uint8_t(0x1u));  // 0055BB6D mov byte ptr [esp+0x84], 0x01
    CallAt(c, 0x0011D640, 0x0055BB7A);  // 0055BB75 call 0x0011D640
    c.eax = 0x25635B90u;  // 0055BB7A mov eax, 0x25635B90
    Push(c, c.eax);  // 0055BB7F push eax
    Push(c, c.ecx);  // 0055BB80 push ecx
    c.eax = c.esp;  // 0055BB81 mov eax, esp
    W32(c.esp + 0x98u, c.esp);  // 0055BB83 mov [esp+0x98], esp
    W32(c.eax, c.esi);  // 0055BB8A mov [eax], esi
    CallAt(c, 0x0011E570, 0x0055BB91);  // 0055BB8C call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0055BB91 add esp, 0x08
    Push(c, 0x80048Cu);  // 0055BB94 push 0x80048C
    c.ecx = c.esp + 0x94u;  // 0055BB99 lea ecx, [esp+0x94]
    CallAt(c, 0x0011EB50, 0x0055BBA5);  // 0055BBA0 call 0x0011EB50
    c.eax = R32(0x921E04u);  // 0055BBA5 mov eax, [0x00921E04]
    c.eax = R32(c.eax + 0x994u);  // 0055BBAA mov eax, [eax+0x994]
    Push(c, 0x0u);  // 0055BBB0 push 0x00
    Push(c, 0x1u);  // 0055BBB2 push 0x01
    Push(c, 0x25635B90u);  // 0055BBB4 push 0x25635B90
    c.ecx = c.esp + 0x9Cu;  // 0055BBB9 lea ecx, [esp+0x9C]
    Push(c, c.ecx);  // 0055BBC0 push ecx
    Push(c, c.eax);  // 0055BBC1 push eax
    W8(c.esp + 0x98u, uint8_t(0x9u));  // 0055BBC2 mov byte ptr [esp+0x98], 0x09
    CallAt(c, R32(0x9221E4u), 0x0055BBD0);  // 0055BBCA call [0x009221E4]
    c.edx = R32(0x921E04u);  // 0055BBD0 mov edx, [0x00921E04]
    c.esp = c.esp + 0x14u;  // 0055BBD6 add esp, 0x14
    c.ecx = c.esp + 0x90u;  // 0055BBD9 lea ecx, [esp+0x90]
    W32(c.edx + 0x964u, c.eax);  // 0055BBE0 mov [edx+0x964], eax
    W8(c.esp + 0x84u, uint8_t(0x1u));  // 0055BBE6 mov byte ptr [esp+0x84], 0x01
    CallAt(c, 0x0011D640, 0x0055BBF3);  // 0055BBEE call 0x0011D640
    c.eax = 0x25635B90u;  // 0055BBF3 mov eax, 0x25635B90
    Push(c, c.eax);  // 0055BBF8 push eax
    Push(c, c.ecx);  // 0055BBF9 push ecx
    c.ecx = R32(0x921E04u);  // 0055BBFA mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x994u);  // 0055BC00 mov edx, [ecx+0x994]
    c.eax = c.esp;  // 0055BC06 mov eax, esp
    W32(c.esp + 0x98u, c.esp);  // 0055BC08 mov [esp+0x98], esp
    W32(c.eax, c.edx);  // 0055BC0F mov [eax], edx
    CallAt(c, 0x0011E570, 0x0055BC16);  // 0055BC11 call 0x0011E570
    c.eax = R32(0x921E04u);  // 0055BC16 mov eax, [0x00921E04]
    c.eax = R32(c.eax + 0x8BCu);  // 0055BC1B mov eax, [eax+0x8BC]
    Push(c, c.eax);  // 0055BC21 push eax
    CallAt(c, R32(0x922540u), 0x0055BC28);  // 0055BC22 call [0x00922540]
    c.ecx = R32(0x921E04u);  // 0055BC28 mov ecx, [0x00921E04]
    c.eax = R32(c.ecx + 0x8F8u);  // 0055BC2E mov eax, [ecx+0x8F8]
    Push(c, c.eax);  // 0055BC34 push eax
    CallAt(c, R32(0x9221ECu), 0x0055BC3B);  // 0055BC35 call [0x009221EC]
    Push(c, 0x3DCCCCCDu);  // 0055BC3B push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x0055BC45);  // 0055BC40 call 0x0011E4F0
    c.edx = R32(0x921E04u);  // 0055BC45 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x964u);  // 0055BC4B mov eax, [edx+0x964]
    Push(c, c.eax);  // 0055BC51 push eax
    CallAt(c, R32(0x9221ECu), 0x0055BC58);  // 0055BC52 call [0x009221EC]
    c.esi = R32(0x921E04u);  // 0055BC58 mov esi, [0x00921E04]
    c.eax = c.esp + 0xA8u;  // 0055BC5E lea eax, [esp+0xA8]
    Push(c, 0x7F64F4u);  // 0055BC65 push 0x7F64F4
    Push(c, c.eax);  // 0055BC6A push eax
    c.esi = c.esi + 0x994u;  // 0055BC6B add esi, 0x994
    CallAt(c, 0x0011D890, 0x0055BC76);  // 0055BC71 call 0x0011D890
    c.eax = R32(c.eax);  // 0055BC76 mov eax, [eax]
    c.esi = R32(c.esi);  // 0055BC78 mov esi, [esi]
    Push(c, c.eax);  // 0055BC7A push eax
    Push(c, c.esi);  // 0055BC7B push esi
    CallAt(c, R32(0x9221A4u), 0x0055BC82);  // 0055BC7C call [0x009221A4]
    c.xmm[0] = X86Xmm{};  // 0055BC82 xorps xmm0, xmm0
    c.ecx = R32(0x921E04u);  // 0055BC85 mov ecx, [0x00921E04]
    W32(c.esp + 0x8Cu, c.xmm[0].u[0]);  // 0055BC8B movss [esp+0x8C], xmm0
    W32(c.esp + 0x90u, c.xmm[0].u[0]);  // 0055BC94 movss [esp+0x90], xmm0
    W32(c.esp + 0x94u, c.xmm[0].u[0]);  // 0055BC9D movss [esp+0x94], xmm0
    c.edx = R32(c.ecx + 0x994u);  // 0055BCA6 mov edx, [ecx+0x994]
    Push(c, c.edx);  // 0055BCAC push edx
    CallAt(c, R32(0x922B90u), 0x0055BCB3);  // 0055BCAD call [0x00922B90]
    c.eax = c.eax + 0x32u;  // 0055BCB3 add eax, 0x32
    W32(c.esp + 0xBCu, c.eax);  // 0055BCB6 mov [esp+0xBC], eax
    { uint32_t ea = (uint32_t)(c.esp + 0xBCu); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0055BCBD fild [esp+0xBC]
    c.eax = R32(0x921E04u);  // 0055BCC4 mov eax, [0x00921E04]
    c.eax = R32(c.eax + 0x994u);  // 0055BCC9 mov eax, [eax+0x994]
    c.ecx = c.esp + 0x90u;  // 0055BCCF lea ecx, [esp+0x90]
    FstpF(c, c.esp + 0xBCu);  // 0055BCD6 fstp [esp+0xBC]
    c.edx = R32(c.esp + 0xBCu);  // 0055BCDD mov edx, [esp+0xBC]
    Push(c, c.ecx);  // 0055BCE4 push ecx
    Push(c, c.edx);  // 0055BCE5 push edx
    Push(c, c.eax);  // 0055BCE6 push eax
    CallAt(c, R32(0x922558u), 0x0055BCED);  // 0055BCE7 call [0x00922558]
    c.esp = c.esp + 0x38u;  // 0055BCED add esp, 0x38
    Push(c, 0x80279Cu);  // 0055BCF0 push 0x80279C
    c.ecx = c.esp + 0x94u;  // 0055BCF5 lea ecx, [esp+0x94]
    CallAt(c, 0x0011EB50, 0x0055BD01);  // 0055BCFC call 0x0011EB50
    Push(c, c.ecx);  // 0055BD01 push ecx
    W32(c.esp + 0x34u, c.esp);  // 0055BD02 mov [esp+0x34], esp
    c.esi = c.esp;  // 0055BD06 mov esi, esp
    Push(c, 0x0u);  // 0055BD08 push 0x00
    Push(c, 0x0u);  // 0055BD0A push 0x00
    Push(c, 0x0u);  // 0055BD0C push 0x00
    c.eax = c.esp + 0xA0u;  // 0055BD0E lea eax, [esp+0xA0]
    Push(c, 0xD786B4Cu);  // 0055BD15 push 0xD786B4C
    Push(c, c.eax);  // 0055BD1A push eax
    W8(c.esp + 0x9Cu, uint8_t(0xAu));  // 0055BD1B mov byte ptr [esp+0x9C], 0x0A
    CallAt(c, R32(0x9221C4u), 0x0055BD29);  // 0055BD23 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0055BD29 add esp, 0x14
    W32(c.esi, c.eax);  // 0055BD2C mov [esi], eax
    CallAt(c, 0x0019B940, 0x0055BD33);  // 0055BD2E call 0x0019B940
    c.esp = c.esp + 0x4u;  // 0055BD33 add esp, 0x04
    c.ecx = c.esp + 0x90u;  // 0055BD36 lea ecx, [esp+0x90]
    W8(c.esp + 0x84u, uint8_t(0x1u));  // 0055BD3D mov byte ptr [esp+0x84], 0x01
    CallAt(c, 0x0011D640, 0x0055BD4A);  // 0055BD45 call 0x0011D640
    Push(c, 0x804C38u);  // 0055BD4A push 0x804C38
    c.ecx = c.esp + 0x94u;  // 0055BD4F lea ecx, [esp+0x94]
    CallAt(c, 0x0011EB50, 0x0055BD5B);  // 0055BD56 call 0x0011EB50
    Push(c, c.ecx);  // 0055BD5B push ecx
    W32(c.esp + 0x34u, c.esp);  // 0055BD5C mov [esp+0x34], esp
    c.esi = c.esp;  // 0055BD60 mov esi, esp
    Push(c, 0x0u);  // 0055BD62 push 0x00
    Push(c, 0x0u);  // 0055BD64 push 0x00
    Push(c, 0x0u);  // 0055BD66 push 0x00
    Push(c, 0xD786B4Cu);  // 0055BD68 push 0xD786B4C
    c.ecx = c.esp + 0xA4u;  // 0055BD6D lea ecx, [esp+0xA4]
    W8(c.esp + 0x98u, uint8_t(0xBu));  // 0055BD74 mov byte ptr [esp+0x98], 0x0B
    Push(c, c.ecx);  // 0055BD7C push ecx
    CallAt(c, R32(0x9221C4u), 0x0055BD83);  // 0055BD7D call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0055BD83 add esp, 0x14
    W32(c.esi, c.eax);  // 0055BD86 mov [esi], eax
    CallAt(c, 0x0019B940, 0x0055BD8D);  // 0055BD88 call 0x0019B940
    c.esp = c.esp + 0x4u;  // 0055BD8D add esp, 0x04
    c.ecx = c.esp + 0x90u;  // 0055BD90 lea ecx, [esp+0x90]
    W8(c.esp + 0x84u, uint8_t(0x1u));  // 0055BD97 mov byte ptr [esp+0x84], 0x01
    CallAt(c, 0x0011D640, 0x0055BDA4);  // 0055BD9F call 0x0011D640
    Push(c, 0x804C38u);  // 0055BDA4 push 0x804C38
    c.ecx = c.esp + 0x94u;  // 0055BDA9 lea ecx, [esp+0x94]
    CallAt(c, 0x0011EB50, 0x0055BDB5);  // 0055BDB0 call 0x0011EB50
    Push(c, 0x0u);  // 0055BDB5 push 0x00
    Push(c, 0x0u);  // 0055BDB7 push 0x00
    Push(c, 0x0u);  // 0055BDB9 push 0x00
    c.edx = c.esp + 0x9Cu;  // 0055BDBB lea edx, [esp+0x9C]
    Push(c, 0xD786B4Cu);  // 0055BDC2 push 0xD786B4C
    Push(c, c.edx);  // 0055BDC7 push edx
    W8(c.esp + 0x98u, uint8_t(0xCu));  // 0055BDC8 mov byte ptr [esp+0x98], 0x0C
    CallAt(c, R32(0x9221C4u), 0x0055BDD6);  // 0055BDD0 call [0x009221C4]
    Push(c, 0xCu);  // 0055BDD6 push 0x0C
    c.esi = c.eax;  // 0055BDD8 mov esi, eax
    CallAt(c, R32(0x922928u), 0x0055BDE0);  // 0055BDDA call [0x00922928]
    c.esp = c.esp + 0x18u;  // 0055BDE0 add esp, 0x18
    if (c.eax != 0) {  // 0055BDE5 jz 0x0055BDF9
        W32(c.eax, 0x7F5BA0u);  // 0055BDE7 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x535060u);  // 0055BDED mov dword ptr [eax+0x04], 0x535060
        W32(c.eax + 0x8u, c.esi);  // 0055BDF4 mov [eax+0x08], esi
        goto loc_0055BDFB;  // 0055BDF7 jmp 0x0055BDFB
    }
    c.eax = 0u;  // 0055BDF9 xor eax, eax
loc_0055BDFB:
    Push(c, 0x0u);  // 0055BDFB push 0x00
    Push(c, c.eax);  // 0055BDFD push eax
    Push(c, c.esi);  // 0055BDFE push esi
    Push(c, 0x0u);  // 0055BDFF push 0x00
    Push(c, 0x0u);  // 0055BE01 push 0x00
    Push(c, 0x0u);  // 0055BE03 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0055BE0B);  // 0055BE05 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0055BE0B add esp, 0x18
    c.ecx = c.esp + 0x90u;  // 0055BE0E lea ecx, [esp+0x90]
    W8(c.esp + 0x84u, uint8_t(0x1u));  // 0055BE15 mov byte ptr [esp+0x84], 0x01
    CallAt(c, 0x0011D640, 0x0055BE22);  // 0055BE1D call 0x0011D640
    c.eax = R32(0x921E04u);  // 0055BE22 mov eax, [0x00921E04]
    if (c.eax != 0) {  // 0055BE29 jz 0x0055BE30
        c.eax = c.eax + 0x4u;  // 0055BE2B add eax, 0x04
        goto loc_0055BE32;  // 0055BE2E jmp 0x0055BE32
    }
    c.eax = 0u;  // 0055BE30 xor eax, eax
loc_0055BE32:
    c.eax = R32(c.eax);  // 0055BE32 mov eax, [eax]
    Push(c, 0x5B5BA628u);  // 0055BE34 push 0x5B5BA628
    Push(c, c.eax);  // 0055BE39 push eax
    CallAt(c, R32(0x9221A4u), 0x0055BE40);  // 0055BE3A call [0x009221A4]
    Push(c, 0x40000000u);  // 0055BE40 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x0055BE4A);  // 0055BE45 call 0x0011E4F0
    c.eax = R32(0x921E04u);  // 0055BE4A mov eax, [0x00921E04]
    c.esp = c.esp + 0xCu;  // 0055BE4F add esp, 0x0C
    if (c.eax != 0) {  // 0055BE54 jz 0x0055BE5B
        c.ecx = c.eax + 0x4u;  // 0055BE56 lea ecx, [eax+0x04]
        goto loc_0055BE5D;  // 0055BE59 jmp 0x0055BE5D
    }
    c.ecx = 0u;  // 0055BE5B xor ecx, ecx
loc_0055BE5D:
    c.xmm[0] = X86Xmm{};  // 0055BE5D xorps xmm0, xmm0
    c.esi = R32(c.ecx);  // 0055BE60 mov esi, [ecx]
    Push(c, 0x18u);  // 0055BE62 push 0x18
    W32(c.esp + 0x94u, c.xmm[0].u[0]);  // 0055BE64 movss [esp+0x94], xmm0
    c.edi = c.eax + 0x8C0u;  // 0055BE6D lea edi, [eax+0x8C0]
    CallAt(c, R32(0x922928u), 0x0055BE79);  // 0055BE73 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0055BE79 add esp, 0x04
    if (c.eax != 0) {  // 0055BE7E jz 0x0055BEA4
        c.edx = R32(c.esp + 0x90u);  // 0055BE80 mov edx, [esp+0x90]
        W32(c.eax, 0x8023D4u);  // 0055BE87 mov dword ptr [eax], 0x8023D4
        W32(c.eax + 0x4u, 0x53C8F0u);  // 0055BE8D mov dword ptr [eax+0x04], 0x53C8F0
        W32(c.eax + 0x8u, c.esi);  // 0055BE94 mov [eax+0x08], esi
        c.ecx = R32(c.edi);  // 0055BE97 mov ecx, [edi]
        W32(c.eax + 0xCu, c.ecx);  // 0055BE99 mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, c.ebx);  // 0055BE9C mov [eax+0x10], ebx
        W32(c.eax + 0x14u, c.edx);  // 0055BE9F mov [eax+0x14], edx
        goto loc_0055BEA6;  // 0055BEA2 jmp 0x0055BEA6
    }
    c.eax = 0u;  // 0055BEA4 xor eax, eax
loc_0055BEA6:
    Push(c, 0x0u);  // 0055BEA6 push 0x00
    Push(c, c.eax);  // 0055BEA8 push eax
    Push(c, c.esi);  // 0055BEA9 push esi
    Push(c, 0x0u);  // 0055BEAA push 0x00
    Push(c, 0x0u);  // 0055BEAC push 0x00
    Push(c, 0x0u);  // 0055BEAE push 0x00
    CallAt(c, R32(0x92216Cu), 0x0055BEB6);  // 0055BEB0 call [0x0092216C]
    Push(c, 0x40000000u);  // 0055BEB6 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x0055BEC0);  // 0055BEBB call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 0055BEC0 add esp, 0x1C
    Push(c, 0x804C24u);  // 0055BEC3 push 0x804C24
    c.ecx = c.esp + 0x94u;  // 0055BEC8 lea ecx, [esp+0x94]
    CallAt(c, 0x0011EB50, 0x0055BED4);  // 0055BECF call 0x0011EB50
    Push(c, 0x0u);  // 0055BED4 push 0x00
    Push(c, 0x0u);  // 0055BED6 push 0x00
    Push(c, 0x0u);  // 0055BED8 push 0x00
    c.eax = c.esp + 0x9Cu;  // 0055BEDA lea eax, [esp+0x9C]
    Push(c, 0xD786B4Cu);  // 0055BEE1 push 0xD786B4C
    Push(c, c.eax);  // 0055BEE6 push eax
    W8(c.esp + 0x98u, uint8_t(0xDu));  // 0055BEE7 mov byte ptr [esp+0x98], 0x0D
    CallAt(c, R32(0x9221C4u), 0x0055BEF5);  // 0055BEEF call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0055BEF5 add esp, 0x14
    c.ecx = c.esp + 0x90u;  // 0055BEF8 lea ecx, [esp+0x90]
    c.esi = c.eax;  // 0055BEFF mov esi, eax
    W8(c.esp + 0x84u, uint8_t(0x1u));  // 0055BF01 mov byte ptr [esp+0x84], 0x01
    CallAt(c, 0x0011D640, 0x0055BF0E);  // 0055BF09 call 0x0011D640
    Push(c, 0x0u);  // 0055BF0E push 0x00
    Push(c, c.esi);  // 0055BF10 push esi
    CallAt(c, R32(0x922520u), 0x0055BF17);  // 0055BF11 call [0x00922520]
    c.esi = c.eax;  // 0055BF17 mov esi, eax
    Push(c, 0x1u);  // 0055BF19 push 0x01
    Push(c, c.esi);  // 0055BF1B push esi
    CallAt(c, R32(0x922E0Cu), 0x0055BF22);  // 0055BF1C call [0x00922E0C]
    Push(c, 0x0u);  // 0055BF22 push 0x00
    Push(c, 0x1u);  // 0055BF24 push 0x01
    Push(c, 0x1u);  // 0055BF26 push 0x01
    Push(c, c.esi);  // 0055BF28 push esi
    CallAt(c, R32(0x9223A0u), 0x0055BF2F);  // 0055BF29 call [0x009223A0]
    Push(c, 0xCu);  // 0055BF2F push 0x0C
    CallAt(c, R32(0x922928u), 0x0055BF37);  // 0055BF31 call [0x00922928]
    c.esp = c.esp + 0x24u;  // 0055BF37 add esp, 0x24
    if (c.eax != 0) {  // 0055BF3C jz 0x0055BF50
        W32(c.eax, 0x7F5BA0u);  // 0055BF3E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x538620u);  // 0055BF44 mov dword ptr [eax+0x04], 0x538620
        W32(c.eax + 0x8u, c.esi);  // 0055BF4B mov [eax+0x08], esi
        goto loc_0055BF52;  // 0055BF4E jmp 0x0055BF52
    }
    c.eax = 0u;  // 0055BF50 xor eax, eax
loc_0055BF52:
    Push(c, 0x0u);  // 0055BF52 push 0x00
    Push(c, c.eax);  // 0055BF54 push eax
    Push(c, c.esi);  // 0055BF55 push esi
    Push(c, 0x0u);  // 0055BF56 push 0x00
    Push(c, 0x0u);  // 0055BF58 push 0x00
    Push(c, 0x0u);  // 0055BF5A push 0x00
    CallAt(c, R32(0x92216Cu), 0x0055BF62);  // 0055BF5C call [0x0092216C]
    Push(c, 0xCu);  // 0055BF62 push 0x0C
    CallAt(c, R32(0x922928u), 0x0055BF6A);  // 0055BF64 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 0055BF6A add esp, 0x1C
    if (c.eax != 0) {  // 0055BF6F jz 0x0055BF83
        W32(c.eax, 0x7F5BA0u);  // 0055BF71 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x531FB0u);  // 0055BF77 mov dword ptr [eax+0x04], 0x531FB0
        W32(c.eax + 0x8u, c.esi);  // 0055BF7E mov [eax+0x08], esi
        goto loc_0055BF85;  // 0055BF81 jmp 0x0055BF85
    }
    c.eax = 0u;  // 0055BF83 xor eax, eax
loc_0055BF85:
    Push(c, 0x0u);  // 0055BF85 push 0x00
    Push(c, c.eax);  // 0055BF87 push eax
    Push(c, c.esi);  // 0055BF88 push esi
    Push(c, 0x0u);  // 0055BF89 push 0x00
    Push(c, 0x0u);  // 0055BF8B push 0x00
    Push(c, 0x0u);  // 0055BF8D push 0x00
    CallAt(c, R32(0x92216Cu), 0x0055BF95);  // 0055BF8F call [0x0092216C]
    Push(c, c.esi);  // 0055BF95 push esi
    CallAt(c, R32(0x922210u), 0x0055BF9C);  // 0055BF96 call [0x00922210]
    c.esp = c.esp + 0x1Cu;  // 0055BF9C add esp, 0x1C
    if (c.eax == 0) goto loc_0055BFBB;  // 0055BFA1 jz 0x0055BFBB
loc_0055BFA3:
    Push(c, 0x3F000000u);  // 0055BFA3 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x0055BFAD);  // 0055BFA8 call 0x0011E4F0
    Push(c, c.esi);  // 0055BFAD push esi
    CallAt(c, R32(0x922210u), 0x0055BFB4);  // 0055BFAE call [0x00922210]
    c.esp = c.esp + 0x8u;  // 0055BFB4 add esp, 0x08
    if (c.eax != 0) goto loc_0055BFA3;  // 0055BFB9 jnz 0x0055BFA3
loc_0055BFBB:
    c.eax = R32(0x921E04u);  // 0055BFBB mov eax, [0x00921E04]
    if (c.eax != 0) {  // 0055BFC2 jz 0x0055BFC9
        c.eax = c.eax + 0x4u;  // 0055BFC4 add eax, 0x04
        goto loc_0055BFCB;  // 0055BFC7 jmp 0x0055BFCB
    }
    c.eax = 0u;  // 0055BFC9 xor eax, eax
loc_0055BFCB:
    c.eax = R32(c.eax);  // 0055BFCB mov eax, [eax]
    Push(c, 0xE1C947CCu);  // 0055BFCD push 0xE1C947CC
    Push(c, c.eax);  // 0055BFD2 push eax
    CallAt(c, R32(0x9221A4u), 0x0055BFD9);  // 0055BFD3 call [0x009221A4]
    c.eax = R32(0x921E04u);  // 0055BFD9 mov eax, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 0055BFDE add esp, 0x08
    if (c.eax != 0) {  // 0055BFE3 jz 0x0055BFEA
        c.eax = c.eax + 0x4u;  // 0055BFE5 add eax, 0x04
        goto loc_0055BFEC;  // 0055BFE8 jmp 0x0055BFEC
    }
    c.eax = 0u;  // 0055BFEA xor eax, eax
loc_0055BFEC:
    c.eax = R32(c.eax);  // 0055BFEC mov eax, [eax]
    Push(c, 0x5B5BA628u);  // 0055BFEE push 0x5B5BA628
    Push(c, c.eax);  // 0055BFF3 push eax
    CallAt(c, R32(0x9221A4u), 0x0055BFFA);  // 0055BFF4 call [0x009221A4]
    c.eax = R32(0x921E04u);  // 0055BFFA mov eax, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 0055BFFF add esp, 0x08
    if (c.eax != 0) {  // 0055C004 jz 0x0055C00B
        c.eax = c.eax + 0x4u;  // 0055C006 add eax, 0x04
        goto loc_0055C00D;  // 0055C009 jmp 0x0055C00D
    }
    c.eax = 0u;  // 0055C00B xor eax, eax
loc_0055C00D:
    c.eax = R32(c.eax);  // 0055C00D mov eax, [eax]
    Push(c, 0xA00232DDu);  // 0055C00F push 0xA00232DD
    Push(c, c.eax);  // 0055C014 push eax
    CallAt(c, R32(0x9221A4u), 0x0055C01B);  // 0055C015 call [0x009221A4]
    c.ecx = R32(0x921E04u);  // 0055C01B mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x934u);  // 0055C021 mov edx, [ecx+0x934]
    Push(c, 0x0u);  // 0055C027 push 0x00
    Push(c, c.edx);  // 0055C029 push edx
    CallAt(c, R32(0x922D14u), 0x0055C030);  // 0055C02A call [0x00922D14]
    c.eax = R32(0x921E04u);  // 0055C030 mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x934u);  // 0055C035 mov ecx, [eax+0x934]
    Push(c, 0x0u);  // 0055C03B push 0x00
    Push(c, c.ecx);  // 0055C03D push ecx
    CallAt(c, R32(0x922E0Cu), 0x0055C044);  // 0055C03E call [0x00922E0C]
    c.eax = R32(0x921E04u);  // 0055C044 mov eax, [0x00921E04]
    c.esp = c.esp + 0x18u;  // 0055C049 add esp, 0x18
    if (c.eax != 0) {  // 0055C04E jz 0x0055C055
        c.ecx = c.eax + 0x4u;  // 0055C050 lea ecx, [eax+0x04]
        goto loc_0055C057;  // 0055C053 jmp 0x0055C057
    }
    c.ecx = 0u;  // 0055C055 xor ecx, ecx
loc_0055C057:
    LoadSS(c, 0, R32(0x83EB20u));  // 0055C057 movss xmm0, dword ptr [0x0083EB20]
    c.esi = R32(c.ecx);  // 0055C05F mov esi, [ecx]
    Push(c, 0x18u);  // 0055C061 push 0x18
    W32(c.esp + 0x94u, c.xmm[0].u[0]);  // 0055C063 movss [esp+0x94], xmm0
    c.edi = c.eax + 0x8C0u;  // 0055C06C lea edi, [eax+0x8C0]
    CallAt(c, R32(0x922928u), 0x0055C078);  // 0055C072 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0055C078 add esp, 0x04
    if (c.eax != 0) {  // 0055C07D jz 0x0055C0A7
        c.ecx = R32(c.esp + 0x90u);  // 0055C07F mov ecx, [esp+0x90]
        W32(c.eax, 0x8023D4u);  // 0055C086 mov dword ptr [eax], 0x8023D4
        W32(c.eax + 0x4u, 0x53C8F0u);  // 0055C08C mov dword ptr [eax+0x04], 0x53C8F0
        W32(c.eax + 0x8u, c.esi);  // 0055C093 mov [eax+0x08], esi
        c.edx = R32(c.edi);  // 0055C096 mov edx, [edi]
        W32(c.eax + 0xCu, c.edx);  // 0055C098 mov [eax+0x0C], edx
        W32(c.eax + 0x10u, 0x9u);  // 0055C09B mov dword ptr [eax+0x10], 0x09
        W32(c.eax + 0x14u, c.ecx);  // 0055C0A2 mov [eax+0x14], ecx
        goto loc_0055C0A9;  // 0055C0A5 jmp 0x0055C0A9
    }
    c.eax = 0u;  // 0055C0A7 xor eax, eax
loc_0055C0A9:
    Push(c, 0x0u);  // 0055C0A9 push 0x00
    Push(c, c.eax);  // 0055C0AB push eax
    Push(c, c.esi);  // 0055C0AC push esi
    Push(c, 0x0u);  // 0055C0AD push 0x00
    Push(c, 0x0u);  // 0055C0AF push 0x00
    Push(c, 0x0u);  // 0055C0B1 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0055C0B9);  // 0055C0B3 call [0x0092216C]
    c.edx = R32(0x921E04u);  // 0055C0B9 mov edx, [0x00921E04]
    SetLow8(c.eax, uint32_t(R8(c.edx + 0x96Fu)));  // 0055C0BF mov al, byte ptr [edx+0x96F]
    c.esp = c.esp + 0x18u;  // 0055C0C5 add esp, 0x18
    if ((c.eax & 0xFF) != 0) goto loc_0055C10D;  // 0055C0CA jnz 0x0055C10D
    Push(c, 0x1CF0332u);  // 0055C0CC push 0x1CF0332
    CallAt(c, R32(0x922364u), 0x0055C0D7);  // 0055C0D1 call [0x00922364]
    c.eax = R32(0x921E04u);  // 0055C0D7 mov eax, [0x00921E04]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x96Fu)));  // 0055C0DC mov cl, byte ptr [eax+0x96F]
    c.esp = c.esp + 0x4u;  // 0055C0E2 add esp, 0x04
    if ((c.ecx & 0xFF) != 0) goto loc_0055C10D;  // 0055C0E7 jnz 0x0055C10D
    c.esp = c.esp;  // 0055C0E9 lea esp, [esp]
loc_0055C0F0:
    Push(c, 0x3E4CCCCDu);  // 0055C0F0 push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x0055C0FA);  // 0055C0F5 call 0x0011E4F0
    c.ecx = R32(0x921E04u);  // 0055C0FA mov ecx, [0x00921E04]
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x96Fu)));  // 0055C100 mov al, byte ptr [ecx+0x96F]
    c.esp = c.esp + 0x4u;  // 0055C106 add esp, 0x04
    if ((c.eax & 0xFF) == 0) goto loc_0055C0F0;  // 0055C10B jz 0x0055C0F0
loc_0055C10D:
    Push(c, 0x3DCCCCCDu);  // 0055C10D push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x0055C117);  // 0055C112 call 0x0011E4F0
    c.eax = R32(0x921E04u);  // 0055C117 mov eax, [0x00921E04]
    c.esp = c.esp + 0x4u;  // 0055C11C add esp, 0x04
    if (c.eax != 0) {  // 0055C121 jz 0x0055C128
        c.eax = c.eax + 0x4u;  // 0055C123 add eax, 0x04
        goto loc_0055C12A;  // 0055C126 jmp 0x0055C12A
    }
    c.eax = 0u;  // 0055C128 xor eax, eax
loc_0055C12A:
    c.eax = R32(c.eax);  // 0055C12A mov eax, [eax]
    Push(c, 0x5B5BA628u);  // 0055C12C push 0x5B5BA628
    Push(c, c.eax);  // 0055C131 push eax
    CallAt(c, R32(0x9221A4u), 0x0055C138);  // 0055C132 call [0x009221A4]
    Push(c, 0xCFD6973Au);  // 0055C138 push 0xCFD6973A
    CallAt(c, R32(0x922364u), 0x0055C143);  // 0055C13D call [0x00922364]
    c.esp = c.esp + 0xCu;  // 0055C143 add esp, 0x0C
    Push(c, 0x804C08u);  // 0055C146 push 0x804C08
    c.ecx = c.esp + 0x94u;  // 0055C14B lea ecx, [esp+0x94]
    CallAt(c, 0x0011EB50, 0x0055C157);  // 0055C152 call 0x0011EB50
    Push(c, 0x0u);  // 0055C157 push 0x00
    Push(c, 0x0u);  // 0055C159 push 0x00
    Push(c, 0x0u);  // 0055C15B push 0x00
    c.edx = c.esp + 0x9Cu;  // 0055C15D lea edx, [esp+0x9C]
    Push(c, 0xD786B4Cu);  // 0055C164 push 0xD786B4C
    Push(c, c.edx);  // 0055C169 push edx
    W8(c.esp + 0x98u, uint8_t(0xEu));  // 0055C16A mov byte ptr [esp+0x98], 0x0E
    CallAt(c, R32(0x9221C4u), 0x0055C178);  // 0055C172 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0055C178 add esp, 0x14
    c.ecx = c.esp + 0x90u;  // 0055C17B lea ecx, [esp+0x90]
    c.esi = c.eax;  // 0055C182 mov esi, eax
    W8(c.esp + 0x84u, uint8_t(0x1u));  // 0055C184 mov byte ptr [esp+0x84], 0x01
    CallAt(c, 0x0011D640, 0x0055C191);  // 0055C18C call 0x0011D640
    Push(c, c.ecx);  // 0055C191 push ecx
    c.eax = c.esp;  // 0055C192 mov eax, esp
    W32(c.esp + 0x94u, c.esp);  // 0055C194 mov [esp+0x94], esp
    W32(c.eax, c.esi);  // 0055C19B mov [eax], esi
    CallAt(c, 0x0019B940, 0x0055C1A2);  // 0055C19D call 0x0019B940
    Push(c, 0x3B09A27Du);  // 0055C1A2 push 0x3B09A27D
    Push(c, c.esi);  // 0055C1A7 push esi
    CallAt(c, R32(0x9225C0u), 0x0055C1AE);  // 0055C1A8 call [0x009225C0]
    c.esp = c.esp + 0xCu;  // 0055C1AE add esp, 0x0C
    c.eax = 0xE2A210CFu;  // 0055C1B1 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 0055C1B6 push eax
    Push(c, c.ecx);  // 0055C1B7 push ecx
    c.eax = c.esp;  // 0055C1B8 mov eax, esp
    W32(c.esp + 0x98u, c.esp);  // 0055C1BA mov [esp+0x98], esp
    W32(c.eax, c.esi);  // 0055C1C1 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0055C1C8);  // 0055C1C3 call 0x0011E570
    c.eax = R32(0x921E04u);  // 0055C1C8 mov eax, [0x00921E04]
    Push(c, c.esi);  // 0055C1CD push esi
    W8(c.eax + 0x980u, uint8_t(0x1u));  // 0055C1CE mov byte ptr [eax+0x980], 0x01
    CallAt(c, R32(0x922540u), 0x0055C1DB);  // 0055C1D5 call [0x00922540]
    c.esp = c.esp + 0xCu;  // 0055C1DB add esp, 0x0C
    Push(c, 0x80423Cu);  // 0055C1DE push 0x80423C
    c.ecx = c.esp + 0x94u;  // 0055C1E3 lea ecx, [esp+0x94]
    CallAt(c, 0x0011EB50, 0x0055C1EF);  // 0055C1EA call 0x0011EB50
    Push(c, 0x0u);  // 0055C1EF push 0x00
    Push(c, 0x0u);  // 0055C1F1 push 0x00
    Push(c, 0x0u);  // 0055C1F3 push 0x00
    c.ecx = c.esp + 0x9Cu;  // 0055C1F5 lea ecx, [esp+0x9C]
    Push(c, 0xD786B4Cu);  // 0055C1FC push 0xD786B4C
    Push(c, c.ecx);  // 0055C201 push ecx
    W8(c.esp + 0x98u, uint8_t(0xFu));  // 0055C202 mov byte ptr [esp+0x98], 0x0F
    CallAt(c, R32(0x9221C4u), 0x0055C210);  // 0055C20A call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0055C210 add esp, 0x14
    c.ecx = c.esp + 0x90u;  // 0055C213 lea ecx, [esp+0x90]
    c.edi = c.eax;  // 0055C21A mov edi, eax
    W8(c.esp + 0x84u, uint8_t(0x1u));  // 0055C21C mov byte ptr [esp+0x84], 0x01
    CallAt(c, 0x0011D640, 0x0055C229);  // 0055C224 call 0x0011D640
    Push(c, 0x14u);  // 0055C229 push 0x14
    CallAt(c, R32(0x922928u), 0x0055C231);  // 0055C22B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0055C231 add esp, 0x04
    if (c.eax != 0) {  // 0055C236 jz 0x0055C255
        W32(c.eax, 0x8023C8u);  // 0055C238 mov dword ptr [eax], 0x8023C8
        W32(c.eax + 0x4u, 0x54F3B0u);  // 0055C23E mov dword ptr [eax+0x04], 0x54F3B0
        W32(c.eax + 0x8u, c.edi);  // 0055C245 mov [eax+0x08], edi
        W32(c.eax + 0xCu, 0x2u);  // 0055C248 mov dword ptr [eax+0x0C], 0x02
        W8(c.eax + 0x10u, uint8_t(0x0u));  // 0055C24F mov byte ptr [eax+0x10], 0x00
        goto loc_0055C257;  // 0055C253 jmp 0x0055C257
    }
    c.eax = 0u;  // 0055C255 xor eax, eax
loc_0055C257:
    Push(c, 0x0u);  // 0055C257 push 0x00
    Push(c, c.eax);  // 0055C259 push eax
    Push(c, c.edi);  // 0055C25A push edi
    Push(c, 0x0u);  // 0055C25B push 0x00
    Push(c, 0x0u);  // 0055C25D push 0x00
    Push(c, 0x0u);  // 0055C25F push 0x00
    CallAt(c, R32(0x92216Cu), 0x0055C267);  // 0055C261 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0055C267 add esp, 0x18
    Push(c, 0x8042BCu);  // 0055C26A push 0x8042BC
    c.ecx = c.esp + 0x20u;  // 0055C26F lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0055C278);  // 0055C273 call 0x0011EB50
    c.eax = R32(0x921E04u);  // 0055C278 mov eax, [0x00921E04]
    ua = c.eax;
    W8(c.esp + 0x84u, uint8_t(0x10u));  // 0055C27F mov byte ptr [esp+0x84], 0x10
    if (ua != 0) {  // 0055C287 jz 0x0055C28E
        c.ebp = c.eax + 0x4u;  // 0055C289 lea ebp, [eax+0x04]
        goto loc_0055C290;  // 0055C28C jmp 0x0055C290
    }
    c.ebp = 0u;  // 0055C28E xor ebp, ebp
loc_0055C290:
    Push(c, 0x804258u);  // 0055C290 push 0x804258
    c.ecx = c.esp + 0x34u;  // 0055C295 lea ecx, [esp+0x34]
    CallAt(c, 0x0011EB50, 0x0055C29E);  // 0055C299 call 0x0011EB50
    c.esi = c.eax;  // 0055C29E mov esi, eax
    Push(c, 0x0u);  // 0055C2A0 push 0x00
    Push(c, 0x0u);  // 0055C2A2 push 0x00
    Push(c, 0x0u);  // 0055C2A4 push 0x00
    c.edx = c.esp + 0x28u;  // 0055C2A6 lea edx, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 0055C2AA push 0xD786B4C
    Push(c, c.edx);  // 0055C2AF push edx
    W8(c.esp + 0x98u, uint8_t(0x11u));  // 0055C2B0 mov byte ptr [esp+0x98], 0x11
    CallAt(c, R32(0x9221C4u), 0x0055C2BE);  // 0055C2B8 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0055C2BE add esp, 0x14
    W32(c.esp + 0x2Cu, c.eax);  // 0055C2C1 mov [esp+0x2C], eax
    c.eax = c.esp + 0x2Cu;  // 0055C2C5 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 0055C2C9 push eax
    c.ecx = c.esp + 0x94u;  // 0055C2CA lea ecx, [esp+0x94]
    Push(c, c.ecx);  // 0055C2D1 push ecx
    Push(c, c.esi);  // 0055C2D2 push esi
    c.edx = c.esp + 0x34u;  // 0055C2D3 lea edx, [esp+0x34]
    Push(c, c.edx);  // 0055C2D7 push edx
    Push(c, c.ecx);  // 0055C2D8 push ecx
    c.ecx = R32(c.ebp);  // 0055C2D9 mov ecx, [ebp]
    c.eax = c.esp;  // 0055C2DC mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 0055C2DE mov [esp+0x48], esp
    Push(c, 0x53B780u);  // 0055C2E2 push 0x53B780
    Push(c, 0x0u);  // 0055C2E7 push 0x00
    Push(c, 0x0u);  // 0055C2E9 push 0x00
    Push(c, 0x0u);  // 0055C2EB push 0x00
    Push(c, 0x0u);  // 0055C2ED push 0x00
    W8(c.esp + 0xB8u, uint8_t(0x0u));  // 0055C2EF mov byte ptr [esp+0xB8], 0x00
    W32(c.esp + 0x50u, 0x1DBu);  // 0055C2F7 mov dword ptr [esp+0x50], 0x1DB
    W32(c.eax, c.ecx);  // 0055C2FF mov [eax], ecx
    CallAt(c, 0x005655D0, 0x0055C306);  // 0055C301 call 0x005655D0
    c.esp = c.esp + 0x28u;  // 0055C306 add esp, 0x28
    c.ecx = c.esp + 0x30u;  // 0055C309 lea ecx, [esp+0x30]
    W8(c.esp + 0x84u, uint8_t(0x10u));  // 0055C30D mov byte ptr [esp+0x84], 0x10
    CallAt(c, 0x0011D640, 0x0055C31A);  // 0055C315 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 0055C31A lea ecx, [esp+0x1C]
    W8(c.esp + 0x84u, uint8_t(0x1u));  // 0055C31E mov byte ptr [esp+0x84], 0x01
    CallAt(c, 0x0011D640, 0x0055C32B);  // 0055C326 call 0x0011D640
    c.eax = R32(0x921E04u);  // 0055C32B mov eax, [0x00921E04]
    if (c.eax != 0) {  // 0055C332 jz 0x0055C339
        c.eax = c.eax + 0x4u;  // 0055C334 add eax, 0x04
        goto loc_0055C33B;  // 0055C337 jmp 0x0055C33B
    }
    c.eax = 0u;  // 0055C339 xor eax, eax
loc_0055C33B:
    c.esi = R32(c.eax);  // 0055C33B mov esi, [eax]
    Push(c, 0xCu);  // 0055C33D push 0x0C
    CallAt(c, R32(0x922928u), 0x0055C345);  // 0055C33F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0055C345 add esp, 0x04
    if (c.eax != 0) {  // 0055C34A jz 0x0055C35E
        W32(c.eax, 0x7F5BA0u);  // 0055C34C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x553030u);  // 0055C352 mov dword ptr [eax+0x04], 0x553030
        W32(c.eax + 0x8u, c.esi);  // 0055C359 mov [eax+0x08], esi
        goto loc_0055C360;  // 0055C35C jmp 0x0055C360
    }
    c.eax = 0u;  // 0055C35E xor eax, eax
loc_0055C360:
    Push(c, 0x0u);  // 0055C360 push 0x00
    Push(c, c.eax);  // 0055C362 push eax
    Push(c, c.esi);  // 0055C363 push esi
    Push(c, 0x0u);  // 0055C364 push 0x00
    Push(c, 0x0u);  // 0055C366 push 0x00
    Push(c, 0x0u);  // 0055C368 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0055C370);  // 0055C36A call [0x0092216C]
    Push(c, 0x3F000000u);  // 0055C370 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x0055C37A);  // 0055C375 call 0x0011E4F0
    c.eax = R32(0x921E04u);  // 0055C37A mov eax, [0x00921E04]
    c.esp = c.esp + 0x1Cu;  // 0055C37F add esp, 0x1C
    if (c.eax != 0) {  // 0055C384 jz 0x0055C38B
        c.eax = c.eax + 0x4u;  // 0055C386 add eax, 0x04
        goto loc_0055C38D;  // 0055C389 jmp 0x0055C38D
    }
    c.eax = 0u;  // 0055C38B xor eax, eax
loc_0055C38D:
    c.eax = R32(c.eax);  // 0055C38D mov eax, [eax]
    Push(c, 0x109BDEA0u);  // 0055C38F push 0x109BDEA0
    Push(c, c.eax);  // 0055C394 push eax
    CallAt(c, R32(0x9221A4u), 0x0055C39B);  // 0055C395 call [0x009221A4]
    Push(c, 0x639E6AD3u);  // 0055C39B push 0x639E6AD3
    Push(c, c.edi);  // 0055C3A0 push edi
    CallAt(c, R32(0x9221A4u), 0x0055C3A7);  // 0055C3A1 call [0x009221A4]
    c.edx = R32(0x921E04u);  // 0055C3A7 mov edx, [0x00921E04]
    Push(c, 0x40200000u);  // 0055C3AD push 0x40200000
    W32(c.edx + 0x874u, 0x0u);  // 0055C3B2 mov dword ptr [edx+0x874], 0x00
    CallAt(c, 0x0011E4F0, 0x0055C3C1);  // 0055C3BC call 0x0011E4F0
    c.eax = R32(0x921E04u);  // 0055C3C1 mov eax, [0x00921E04]
    c.esp = c.esp + 0x14u;  // 0055C3C6 add esp, 0x14
    if (c.eax != 0) {  // 0055C3CB jz 0x0055C3D2
        c.eax = c.eax + 0x4u;  // 0055C3CD add eax, 0x04
        goto loc_0055C3D4;  // 0055C3D0 jmp 0x0055C3D4
    }
    c.eax = 0u;  // 0055C3D2 xor eax, eax
loc_0055C3D4:
    c.eax = R32(c.eax);  // 0055C3D4 mov eax, [eax]
    Push(c, 0x5B5BA628u);  // 0055C3D6 push 0x5B5BA628
    Push(c, c.eax);  // 0055C3DB push eax
    CallAt(c, R32(0x9221A4u), 0x0055C3E2);  // 0055C3DC call [0x009221A4]
    c.eax = R32(0x921E04u);  // 0055C3E2 mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x890u);  // 0055C3E7 mov ecx, [eax+0x890]
    c.ebp = 0u;  // 0055C3ED xor ebp, ebp
    Push(c, c.ebp);  // 0055C3EF push ebp
    Push(c, c.ecx);  // 0055C3F0 push ecx
    CallAt(c, R32(0x922D14u), 0x0055C3F7);  // 0055C3F1 call [0x00922D14]
    c.edx = R32(0x921E04u);  // 0055C3F7 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x890u);  // 0055C3FD mov eax, [edx+0x890]
    Push(c, c.ebp);  // 0055C403 push ebp
    Push(c, c.eax);  // 0055C404 push eax
    CallAt(c, R32(0x922E0Cu), 0x0055C40B);  // 0055C405 call [0x00922E0C]
    Push(c, 0x40400000u);  // 0055C40B push 0x40400000
    CallAt(c, 0x0011E4F0, 0x0055C415);  // 0055C410 call 0x0011E4F0
    c.ecx = R32(0x921E04u);  // 0055C415 mov ecx, [0x00921E04]
    c.eax = R32(c.ecx + 0x890u);  // 0055C41B mov eax, [ecx+0x890]
    Push(c, 0xC1165808u);  // 0055C421 push 0xC1165808
    Push(c, 0xC1165808u);  // 0055C426 push 0xC1165808
    Push(c, 0xC1165808u);  // 0055C42B push 0xC1165808
    Push(c, c.eax);  // 0055C430 push eax
    CallAt(c, R32(0x922710u), 0x0055C437);  // 0055C431 call [0x00922710]
    c.edx = R32(0x921E04u);  // 0055C437 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x934u);  // 0055C43D mov eax, [edx+0x934]
    Push(c, 0xC1165808u);  // 0055C443 push 0xC1165808
    Push(c, 0xC1165808u);  // 0055C448 push 0xC1165808
    Push(c, 0xC1165808u);  // 0055C44D push 0xC1165808
    Push(c, c.eax);  // 0055C452 push eax
    CallAt(c, R32(0x922710u), 0x0055C459);  // 0055C453 call [0x00922710]
    c.eax = R32(0x921E04u);  // 0055C459 mov eax, [0x00921E04]
    c.eax = R32(c.eax + 0x890u);  // 0055C45E mov eax, [eax+0x890]
    Push(c, c.ebp);  // 0055C464 push ebp
    Push(c, 0x1u);  // 0055C465 push 0x01
    Push(c, 0x1u);  // 0055C467 push 0x01
    Push(c, c.eax);  // 0055C469 push eax
    CallAt(c, R32(0x9223A0u), 0x0055C470);  // 0055C46A call [0x009223A0]
    c.esp = c.esp + 0x4Cu;  // 0055C470 add esp, 0x4C
    Push(c, 0x82DDA8u);  // 0055C473 push 0x82DDA8
    c.ecx = c.esp + 0x20u;  // 0055C478 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0055C481);  // 0055C47C call 0x0011EB50
    SetLow8(c.ebx, 0x12u);  // 0055C481 mov bl, 0x12
    Push(c, 0x804BE4u);  // 0055C483 push 0x804BE4
    c.ecx = c.esp + 0x94u;  // 0055C488 lea ecx, [esp+0x94]
    W8(c.esp + 0x88u, uint8_t((c.ebx & 0xFF)));  // 0055C48F mov byte ptr [esp+0x88], bl
    CallAt(c, 0x0011EB50, 0x0055C49B);  // 0055C496 call 0x0011EB50
    Push(c, c.ebp);  // 0055C49B push ebp
    Push(c, c.ebp);  // 0055C49C push ebp
    c.ecx = c.esp + 0x24u;  // 0055C49D lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0055C4A1 push ecx
    c.edx = c.esp + 0x9Cu;  // 0055C4A2 lea edx, [esp+0x9C]
    Push(c, c.edx);  // 0055C4A9 push edx
    W8(c.esp + 0x94u, uint8_t(0x13u));  // 0055C4AA mov byte ptr [esp+0x94], 0x13
    CallAt(c, R32(0x9221CCu), 0x0055C4B8);  // 0055C4B2 call [0x009221CC]
    c.esi = c.eax;  // 0055C4B8 mov esi, eax
    c.eax = R32(0x921E04u);  // 0055C4BA mov eax, [0x00921E04]
    c.edi = R32(c.eax + 0x890u);  // 0055C4BF mov edi, [eax+0x890]
    c.esp = c.esp + 0x10u;  // 0055C4C5 add esp, 0x10
    Push(c, 0x14u);  // 0055C4CB push 0x14
    if (c.esi == 0xFFFFFFFFu) c.esi = c.ebp;  // 0055C4CD cmovz esi, ebp (flags of 0055C4C8 cmp esi, 0xFFFFFFFF)
    CallAt(c, R32(0x922928u), 0x0055C4D6);  // 0055C4D0 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0055C4D6 add esp, 0x04
    if (c.eax != c.ebp) {  // 0055C4DB jz 0x0055C4F9
        W32(c.eax, 0x8023BCu);  // 0055C4DD mov dword ptr [eax], 0x8023BC
        W32(c.eax + 0x4u, 0x531B70u);  // 0055C4E3 mov dword ptr [eax+0x04], 0x531B70
        W32(c.eax + 0x8u, c.edi);  // 0055C4EA mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 0055C4ED mov [eax+0x0C], esi
        W32(c.eax + 0x10u, 0x400u);  // 0055C4F0 mov dword ptr [eax+0x10], 0x400
        goto loc_0055C4FB;  // 0055C4F7 jmp 0x0055C4FB
    }
    c.eax = 0u;  // 0055C4F9 xor eax, eax
loc_0055C4FB:
    Push(c, c.ebp);  // 0055C4FB push ebp
    Push(c, c.eax);  // 0055C4FC push eax
    Push(c, c.edi);  // 0055C4FD push edi
    Push(c, c.ebp);  // 0055C4FE push ebp
    Push(c, c.ebp);  // 0055C4FF push ebp
    Push(c, c.ebp);  // 0055C500 push ebp
    CallAt(c, R32(0x92216Cu), 0x0055C507);  // 0055C501 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0055C507 add esp, 0x18
    c.ecx = c.esp + 0x90u;  // 0055C50A lea ecx, [esp+0x90]
    W8(c.esp + 0x84u, uint8_t((c.ebx & 0xFF)));  // 0055C511 mov byte ptr [esp+0x84], bl
    CallAt(c, 0x0011D640, 0x0055C51D);  // 0055C518 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 0055C51D lea ecx, [esp+0x1C]
    W8(c.esp + 0x84u, uint8_t(0x1u));  // 0055C521 mov byte ptr [esp+0x84], 0x01
    CallAt(c, 0x0011D640, 0x0055C52E);  // 0055C529 call 0x0011D640
    Push(c, c.ecx);  // 0055C52E push ecx
    c.eax = c.esp;  // 0055C52F mov eax, esp
    W32(c.esp + 0x94u, c.esp);  // 0055C531 mov [esp+0x94], esp
    Push(c, c.ecx);  // 0055C538 push ecx
    W32(c.eax, 0x28u);  // 0055C539 mov dword ptr [eax], 0x28
    c.eax = c.esp;  // 0055C53F mov eax, esp
    W32(c.esp + 0x98u, c.esp);  // 0055C541 mov [esp+0x98], esp
    W32(c.eax, 0xFu);  // 0055C548 mov dword ptr [eax], 0x0F
    CallAt(c, 0x00537B20, 0x0055C553);  // 0055C54E call 0x00537B20
    c.eax = R32(0x921E04u);  // 0055C553 mov eax, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 0055C558 add esp, 0x08
    if (c.eax != c.ebp) {  // 0055C55D jz 0x0055C564
        c.eax = c.eax + 0x4u;  // 0055C55F add eax, 0x04
        goto loc_0055C566;  // 0055C562 jmp 0x0055C566
    }
    c.eax = 0u;  // 0055C564 xor eax, eax
loc_0055C566:
    c.eax = R32(c.eax);  // 0055C566 mov eax, [eax]
    Push(c, 0x623195FEu);  // 0055C568 push 0x623195FE
    Push(c, c.eax);  // 0055C56D push eax
    CallAt(c, R32(0x9221A4u), 0x0055C574);  // 0055C56E call [0x009221A4]
    c.eax = R32(0x921E04u);  // 0055C574 mov eax, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 0055C579 add esp, 0x08
    if (c.eax != c.ebp) {  // 0055C57E jz 0x0055C585
        c.eax = c.eax + 0x4u;  // 0055C580 add eax, 0x04
        goto loc_0055C587;  // 0055C583 jmp 0x0055C587
    }
    c.eax = 0u;  // 0055C585 xor eax, eax
loc_0055C587:
    c.esi = R32(c.eax);  // 0055C587 mov esi, [eax]
    Push(c, 0x10u);  // 0055C589 push 0x10
    CallAt(c, R32(0x922928u), 0x0055C591);  // 0055C58B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0055C591 add esp, 0x04
    if (c.eax != c.ebp) {  // 0055C596 jz 0x0055C5AE
        W32(c.eax, 0x7F4ADCu);  // 0055C598 mov dword ptr [eax], 0x7F4ADC
        W32(c.eax + 0x4u, 0x541810u);  // 0055C59E mov dword ptr [eax+0x04], 0x541810
        W32(c.eax + 0x8u, c.esi);  // 0055C5A5 mov [eax+0x08], esi
        W8(c.eax + 0xCu, uint8_t(0x1u));  // 0055C5A8 mov byte ptr [eax+0x0C], 0x01
        goto loc_0055C5B0;  // 0055C5AC jmp 0x0055C5B0
    }
    c.eax = 0u;  // 0055C5AE xor eax, eax
loc_0055C5B0:
    Push(c, c.ebp);  // 0055C5B0 push ebp
    Push(c, c.eax);  // 0055C5B1 push eax
    Push(c, c.esi);  // 0055C5B2 push esi
    Push(c, c.ebp);  // 0055C5B3 push ebp
    Push(c, c.ebp);  // 0055C5B4 push ebp
    Push(c, c.ebp);  // 0055C5B5 push ebp
    CallAt(c, R32(0x92216Cu), 0x0055C5BC);  // 0055C5B6 call [0x0092216C]
    Push(c, 0x40000000u);  // 0055C5BC push 0x40000000
    CallAt(c, 0x0011E4F0, 0x0055C5C6);  // 0055C5C1 call 0x0011E4F0
    c.eax = R32(0x921E04u);  // 0055C5C6 mov eax, [0x00921E04]
    c.esp = c.esp + 0x1Cu;  // 0055C5CB add esp, 0x1C
    if (c.eax != c.ebp) {  // 0055C5D0 jz 0x0055C5D7
        c.eax = c.eax + 0x4u;  // 0055C5D2 add eax, 0x04
        goto loc_0055C5D9;  // 0055C5D5 jmp 0x0055C5D9
    }
    c.eax = 0u;  // 0055C5D7 xor eax, eax
loc_0055C5D9:
    c.eax = R32(c.eax);  // 0055C5D9 mov eax, [eax]
    Push(c, 0xAA8EC407u);  // 0055C5DB push 0xAA8EC407
    Push(c, c.eax);  // 0055C5E0 push eax
    CallAt(c, R32(0x9221A4u), 0x0055C5E7);  // 0055C5E1 call [0x009221A4]
    c.eax = R32(0x921E04u);  // 0055C5E7 mov eax, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 0055C5EC add esp, 0x08
    if (c.eax != c.ebp) {  // 0055C5F1 jz 0x0055C5F8
        c.eax = c.eax + 0x4u;  // 0055C5F3 add eax, 0x04
        goto loc_0055C5FA;  // 0055C5F6 jmp 0x0055C5FA
    }
    c.eax = 0u;  // 0055C5F8 xor eax, eax
loc_0055C5FA:
    c.eax = R32(c.eax);  // 0055C5FA mov eax, [eax]
    Push(c, 0xD6ACD94Cu);  // 0055C5FC push 0xD6ACD94C
    Push(c, c.eax);  // 0055C601 push eax
    CallAt(c, R32(0x9221A4u), 0x0055C608);  // 0055C602 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 0055C608 add esp, 0x08
    W32(c.esp + 0x40u, c.ebp);  // 0055C60B mov [esp+0x40], ebp
    W32(c.esp + 0x44u, c.ebp);  // 0055C60F mov [esp+0x44], ebp
    W32(c.esp + 0x48u, c.ebp);  // 0055C613 mov [esp+0x48], ebp
    Push(c, 0x83208Cu);  // 0055C617 push 0x83208C
    c.ecx = c.esp + 0x94u;  // 0055C61C lea ecx, [esp+0x94]
    W8(c.esp + 0x88u, uint8_t(0x14u));  // 0055C623 mov byte ptr [esp+0x88], 0x14
    CallAt(c, 0x0011EB50, 0x0055C630);  // 0055C62B call 0x0011EB50
    c.ecx = c.esp + 0x90u;  // 0055C630 lea ecx, [esp+0x90]
    Push(c, c.ecx);  // 0055C637 push ecx
    c.edx = c.esp + 0x44u;  // 0055C638 lea edx, [esp+0x44]
    Push(c, c.edx);  // 0055C63C push edx
    W8(c.esp + 0x8Cu, uint8_t(0x15u));  // 0055C63D mov byte ptr [esp+0x8C], 0x15
    CallAt(c, R32(0x9223D0u), 0x0055C64B);  // 0055C645 call [0x009223D0]
    c.esp = c.esp + 0x8u;  // 0055C64B add esp, 0x08
    c.ecx = c.esp + 0x90u;  // 0055C64E lea ecx, [esp+0x90]
    W8(c.esp + 0x84u, uint8_t(0x14u));  // 0055C655 mov byte ptr [esp+0x84], 0x14
    CallAt(c, 0x0011D640, 0x0055C662);  // 0055C65D call 0x0011D640
    c.eax = R32(c.esp + 0x48u);  // 0055C662 mov eax, [esp+0x48]
    c.ecx = 0u;  // 0055C666 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebp)) ? 1u : 0u);  // 0055C66A setnle cl
    if (c.ecx == c.ebp) goto loc_0055C71C;  // 0055C66F jz 0x0055C71C
    c.edi = 0u;  // 0055C675 xor edi, edi
    c.esi = 0x1u;  // 0055C677 mov esi, 0x01
    c.esp = c.esp;  // 0055C67C lea esp, [esp]
loc_0055C680:
    c.ebx = c.esi - 0x1u;  // 0055C680 lea ebx, [esi-0x01]
    if (c.ebx < c.eax) {  // 0055C685 jnb 0x0055C68F
        c.eax = R32(c.esp + 0x40u);  // 0055C687 mov eax, [esp+0x40]
        c.eax = c.eax + c.edi;  // 0055C68B add eax, edi
        goto loc_0055C6A4;  // 0055C68D jmp 0x0055C6A4
    }
    c.ecx = c.esi + 0x3u;  // 0055C68F lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0055C692 push ecx
    Push(c, c.esi);  // 0055C693 push esi
    c.ecx = c.esp + 0x48u;  // 0055C694 lea ecx, [esp+0x48]
    CallAt(c, 0x00015A90, 0x0055C69D);  // 0055C698 call 0x00015A90
    c.edx = R32(c.esp + 0x40u);  // 0055C69D mov edx, [esp+0x40]
    c.eax = c.edx + c.edi * 1;  // 0055C6A1 lea eax, [edx+edi*1]
loc_0055C6A4:
    c.eax = R32(c.eax);  // 0055C6A4 mov eax, [eax]
    Push(c, c.eax);  // 0055C6A6 push eax
    CallAt(c, R32(0x922210u), 0x0055C6AD);  // 0055C6A7 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 0055C6AD add esp, 0x04
    if (c.eax == 0) goto loc_0055C702;  // 0055C6B2 jz 0x0055C702
    c.xmm[0] = X86Xmm{};  // 0055C6B4 xorps xmm0, xmm0
    ua = c.ebx; ub = R32(c.esp + 0x48u);
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 0055C6BB movss [esp+0x64], xmm0
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 0055C6C1 movss [esp+0x68], xmm0
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 0055C6C7 movss [esp+0x6C], xmm0
    if (ua < ub) {  // 0055C6CD jnb 0x0055C6D7
        c.eax = R32(c.esp + 0x40u);  // 0055C6CF mov eax, [esp+0x40]
        c.eax = c.eax + c.edi;  // 0055C6D3 add eax, edi
        goto loc_0055C6EC;  // 0055C6D5 jmp 0x0055C6EC
    }
    c.ecx = c.esi + 0x3u;  // 0055C6D7 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0055C6DA push ecx
    Push(c, c.esi);  // 0055C6DB push esi
    c.ecx = c.esp + 0x48u;  // 0055C6DC lea ecx, [esp+0x48]
    CallAt(c, 0x00015A90, 0x0055C6E5);  // 0055C6E0 call 0x00015A90
    c.edx = R32(c.esp + 0x40u);  // 0055C6E5 mov edx, [esp+0x40]
    c.eax = c.edx + c.edi * 1;  // 0055C6E9 lea eax, [edx+edi*1]
loc_0055C6EC:
    c.eax = R32(c.eax);  // 0055C6EC mov eax, [eax]
    c.ecx = c.esp + 0x64u;  // 0055C6EE lea ecx, [esp+0x64]
    Push(c, c.ecx);  // 0055C6F2 push ecx
    Push(c, 0x44FA0000u);  // 0055C6F3 push 0x44FA0000
    Push(c, c.eax);  // 0055C6F8 push eax
    CallAt(c, R32(0x922558u), 0x0055C6FF);  // 0055C6F9 call [0x00922558]
    c.esp = c.esp + 0xCu;  // 0055C6FF add esp, 0x0C
loc_0055C702:
    c.eax = R32(c.esp + 0x48u);  // 0055C702 mov eax, [esp+0x48]
    c.esi = c.esi + 1u;  // 0055C706 inc esi
    c.ecx = 0u;  // 0055C707 xor ecx, ecx
    c.edi = c.edi + 0x4u;  // 0055C709 add edi, 0x04
    c.edx = c.esi - 0x1u;  // 0055C70C lea edx, [esi-0x01]
    SetLow8(c.ecx, (int32_t(c.edx) < int32_t(c.eax)) ? 1u : 0u);  // 0055C711 setl cl
    if (c.ecx != c.ebp) goto loc_0055C680;  // 0055C716 jnz 0x0055C680
loc_0055C71C:
    c.ecx = R32(0x921E04u);  // 0055C71C mov ecx, [0x00921E04]
    if (c.ecx != c.ebp) {  // 0055C724 jz 0x0055C72B
        c.eax = c.ecx + 0x4u;  // 0055C726 lea eax, [ecx+0x04]
        goto loc_0055C72D;  // 0055C729 jmp 0x0055C72D
    }
    c.eax = 0u;  // 0055C72B xor eax, eax
loc_0055C72D:
    LoadSS(c, 0, R32(0x83EC9Cu));  // 0055C72D movss xmm0, dword ptr [0x0083EC9C]
    c.esi = R32(c.eax);  // 0055C735 mov esi, [eax]
    Push(c, 0x18u);  // 0055C737 push 0x18
    W32(c.esp + 0x94u, c.xmm[0].u[0]);  // 0055C739 movss [esp+0x94], xmm0
    c.edi = c.ecx + 0x8C0u;  // 0055C742 lea edi, [ecx+0x8C0]
    CallAt(c, R32(0x922928u), 0x0055C74E);  // 0055C748 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0055C74E add esp, 0x04
    if (c.eax != c.ebp) {  // 0055C753 jz 0x0055C77D
        c.edx = R32(c.esp + 0x90u);  // 0055C755 mov edx, [esp+0x90]
        W32(c.eax, 0x8023D4u);  // 0055C75C mov dword ptr [eax], 0x8023D4
        W32(c.eax + 0x4u, 0x53C8F0u);  // 0055C762 mov dword ptr [eax+0x04], 0x53C8F0
        W32(c.eax + 0x8u, c.esi);  // 0055C769 mov [eax+0x08], esi
        c.ecx = R32(c.edi);  // 0055C76C mov ecx, [edi]
        W32(c.eax + 0xCu, c.ecx);  // 0055C76E mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, 0xBu);  // 0055C771 mov dword ptr [eax+0x10], 0x0B
        W32(c.eax + 0x14u, c.edx);  // 0055C778 mov [eax+0x14], edx
        goto loc_0055C77F;  // 0055C77B jmp 0x0055C77F
    }
    c.eax = 0u;  // 0055C77D xor eax, eax
loc_0055C77F:
    Push(c, c.ebp);  // 0055C77F push ebp
    Push(c, c.eax);  // 0055C780 push eax
    Push(c, c.esi);  // 0055C781 push esi
    Push(c, c.ebp);  // 0055C782 push ebp
    Push(c, c.ebp);  // 0055C783 push ebp
    Push(c, c.ebp);  // 0055C784 push ebp
    CallAt(c, R32(0x92216Cu), 0x0055C78B);  // 0055C785 call [0x0092216C]
    Push(c, 0x40400000u);  // 0055C78B push 0x40400000
    CallAt(c, 0x0011E4F0, 0x0055C795);  // 0055C790 call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 0055C795 add esp, 0x1C
    Push(c, 0x83208Cu);  // 0055C798 push 0x83208C
    c.ecx = c.esp + 0x94u;  // 0055C79D lea ecx, [esp+0x94]
    CallAt(c, 0x0011EB50, 0x0055C7A9);  // 0055C7A4 call 0x0011EB50
    c.eax = c.esp + 0x90u;  // 0055C7A9 lea eax, [esp+0x90]
    Push(c, c.eax);  // 0055C7B0 push eax
    c.ecx = c.esp + 0x44u;  // 0055C7B1 lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 0055C7B5 push ecx
    W8(c.esp + 0x8Cu, uint8_t(0x16u));  // 0055C7B6 mov byte ptr [esp+0x8C], 0x16
    CallAt(c, R32(0x9223D0u), 0x0055C7C4);  // 0055C7BE call [0x009223D0]
    c.esp = c.esp + 0x8u;  // 0055C7C4 add esp, 0x08
    c.ecx = c.esp + 0x90u;  // 0055C7C7 lea ecx, [esp+0x90]
    W8(c.esp + 0x84u, uint8_t(0x14u));  // 0055C7CE mov byte ptr [esp+0x84], 0x14
    CallAt(c, 0x0011D640, 0x0055C7DB);  // 0055C7D6 call 0x0011D640
    c.eax = R32(c.esp + 0x48u);  // 0055C7DB mov eax, [esp+0x48]
    c.ecx = 0u;  // 0055C7DF xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebp)) ? 1u : 0u);  // 0055C7E3 setnle cl
    if (c.ecx == c.ebp) goto loc_0055C895;  // 0055C7E8 jz 0x0055C895
    c.edi = 0u;  // 0055C7EE xor edi, edi
    c.esi = 0x1u;  // 0055C7F0 mov esi, 0x01
loc_0055C7F5:
    c.ebx = c.esi - 0x1u;  // 0055C7F5 lea ebx, [esi-0x01]
    if (c.ebx < c.eax) {  // 0055C7FA jnb 0x0055C805
        c.edx = R32(c.esp + 0x40u);  // 0055C7FC mov edx, [esp+0x40]
        c.eax = c.edx + c.edi * 1;  // 0055C800 lea eax, [edx+edi*1]
        goto loc_0055C81A;  // 0055C803 jmp 0x0055C81A
    }
    c.eax = c.esi + 0x3u;  // 0055C805 lea eax, [esi+0x03]
    Push(c, c.eax);  // 0055C808 push eax
    Push(c, c.esi);  // 0055C809 push esi
    c.ecx = c.esp + 0x48u;  // 0055C80A lea ecx, [esp+0x48]
    CallAt(c, 0x00015A90, 0x0055C813);  // 0055C80E call 0x00015A90
    c.ecx = R32(c.esp + 0x40u);  // 0055C813 mov ecx, [esp+0x40]
    c.eax = c.ecx + c.edi * 1;  // 0055C817 lea eax, [ecx+edi*1]
loc_0055C81A:
    c.eax = R32(c.eax);  // 0055C81A mov eax, [eax]
    Push(c, c.eax);  // 0055C81C push eax
    CallAt(c, R32(0x922210u), 0x0055C823);  // 0055C81D call [0x00922210]
    c.esp = c.esp + 0x4u;  // 0055C823 add esp, 0x04
    if (c.eax == 0) goto loc_0055C879;  // 0055C828 jz 0x0055C879
    c.xmm[0] = X86Xmm{};  // 0055C82A xorps xmm0, xmm0
    ua = c.ebx; ub = R32(c.esp + 0x48u);
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 0055C831 movss [esp+0x64], xmm0
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 0055C837 movss [esp+0x68], xmm0
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 0055C83D movss [esp+0x6C], xmm0
    if (ua < ub) {  // 0055C843 jnb 0x0055C84E
        c.edx = R32(c.esp + 0x40u);  // 0055C845 mov edx, [esp+0x40]
        c.eax = c.edx + c.edi * 1;  // 0055C849 lea eax, [edx+edi*1]
        goto loc_0055C863;  // 0055C84C jmp 0x0055C863
    }
    c.eax = c.esi + 0x3u;  // 0055C84E lea eax, [esi+0x03]
    Push(c, c.eax);  // 0055C851 push eax
    Push(c, c.esi);  // 0055C852 push esi
    c.ecx = c.esp + 0x48u;  // 0055C853 lea ecx, [esp+0x48]
    CallAt(c, 0x00015A90, 0x0055C85C);  // 0055C857 call 0x00015A90
    c.ecx = R32(c.esp + 0x40u);  // 0055C85C mov ecx, [esp+0x40]
    c.eax = c.ecx + c.edi * 1;  // 0055C860 lea eax, [ecx+edi*1]
loc_0055C863:
    c.eax = R32(c.eax);  // 0055C863 mov eax, [eax]
    c.edx = c.esp + 0x64u;  // 0055C865 lea edx, [esp+0x64]
    Push(c, c.edx);  // 0055C869 push edx
    Push(c, 0x44FA0000u);  // 0055C86A push 0x44FA0000
    Push(c, c.eax);  // 0055C86F push eax
    CallAt(c, R32(0x922558u), 0x0055C876);  // 0055C870 call [0x00922558]
    c.esp = c.esp + 0xCu;  // 0055C876 add esp, 0x0C
loc_0055C879:
    c.eax = R32(c.esp + 0x48u);  // 0055C879 mov eax, [esp+0x48]
    c.esi = c.esi + 1u;  // 0055C87D inc esi
    c.edx = 0u;  // 0055C87E xor edx, edx
    c.ecx = c.esi - 0x1u;  // 0055C880 lea ecx, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 0055C883 add edi, 0x04
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 0055C888 setl dl
    c.ecx = c.edx;  // 0055C88B mov ecx, edx
    if (c.ecx != c.ebp) goto loc_0055C7F5;  // 0055C88F jnz 0x0055C7F5
loc_0055C895:
    c.eax = R32(0x921E04u);  // 0055C895 mov eax, [0x00921E04]
    if (c.eax != c.ebp) {  // 0055C89C jz 0x0055C8A3
        c.eax = c.eax + 0x4u;  // 0055C89E add eax, 0x04
        goto loc_0055C8A5;  // 0055C8A1 jmp 0x0055C8A5
    }
    c.eax = 0u;  // 0055C8A3 xor eax, eax
loc_0055C8A5:
    c.eax = R32(c.eax);  // 0055C8A5 mov eax, [eax]
    Push(c, 0x5B5BA628u);  // 0055C8A7 push 0x5B5BA628
    Push(c, c.eax);  // 0055C8AC push eax
    CallAt(c, R32(0x9221A4u), 0x0055C8B3);  // 0055C8AD call [0x009221A4]
    c.eax = R32(0x921E04u);  // 0055C8B3 mov eax, [0x00921E04]
    c.eax = R32(c.eax + 0x890u);  // 0055C8B8 mov eax, [eax+0x890]
    Push(c, c.eax);  // 0055C8BE push eax
    CallAt(c, R32(0x922730u), 0x0055C8C5);  // 0055C8BF call [0x00922730]
    c.esp = c.esp + 0xCu;  // 0055C8C5 add esp, 0x0C
    Push(c, 0x82DDA8u);  // 0055C8C8 push 0x82DDA8
    c.ecx = c.esp + 0x20u;  // 0055C8CD lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0055C8D6);  // 0055C8D1 call 0x0011EB50
    SetLow8(c.ebx, 0x17u);  // 0055C8D6 mov bl, 0x17
    Push(c, 0x804BCCu);  // 0055C8D8 push 0x804BCC
    c.ecx = c.esp + 0x94u;  // 0055C8DD lea ecx, [esp+0x94]
    W8(c.esp + 0x88u, uint8_t((c.ebx & 0xFF)));  // 0055C8E4 mov byte ptr [esp+0x88], bl
    CallAt(c, 0x0011EB50, 0x0055C8F0);  // 0055C8EB call 0x0011EB50
    Push(c, c.ebp);  // 0055C8F0 push ebp
    Push(c, c.ebp);  // 0055C8F1 push ebp
    c.ecx = c.esp + 0x24u;  // 0055C8F2 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0055C8F6 push ecx
    c.edx = c.esp + 0x9Cu;  // 0055C8F7 lea edx, [esp+0x9C]
    Push(c, c.edx);  // 0055C8FE push edx
    W8(c.esp + 0x94u, uint8_t(0x18u));  // 0055C8FF mov byte ptr [esp+0x94], 0x18
    CallAt(c, R32(0x9221CCu), 0x0055C90D);  // 0055C907 call [0x009221CC]
    c.esi = c.eax;  // 0055C90D mov esi, eax
    c.eax = R32(0x921E04u);  // 0055C90F mov eax, [0x00921E04]
    c.edi = R32(c.eax + 0x890u);  // 0055C914 mov edi, [eax+0x890]
    c.esp = c.esp + 0x10u;  // 0055C91A add esp, 0x10
    Push(c, 0x14u);  // 0055C920 push 0x14
    if (c.esi == 0xFFFFFFFFu) c.esi = c.ebp;  // 0055C922 cmovz esi, ebp (flags of 0055C91D cmp esi, 0xFFFFFFFF)
    CallAt(c, R32(0x922928u), 0x0055C92B);  // 0055C925 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0055C92B add esp, 0x04
    ua = c.eax;
    c.ebp = 0x1000u;  // 0055C930 mov ebp, 0x1000
    if (ua != 0) {  // 0055C935 jz 0x0055C94F
        W32(c.eax, 0x8023BCu);  // 0055C937 mov dword ptr [eax], 0x8023BC
        W32(c.eax + 0x4u, 0x531B70u);  // 0055C93D mov dword ptr [eax+0x04], 0x531B70
        W32(c.eax + 0x8u, c.edi);  // 0055C944 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 0055C947 mov [eax+0x0C], esi
        W32(c.eax + 0x10u, c.ebp);  // 0055C94A mov [eax+0x10], ebp
        goto loc_0055C951;  // 0055C94D jmp 0x0055C951
    }
    c.eax = 0u;  // 0055C94F xor eax, eax
loc_0055C951:
    Push(c, 0x0u);  // 0055C951 push 0x00
    Push(c, c.eax);  // 0055C953 push eax
    Push(c, c.edi);  // 0055C954 push edi
    Push(c, 0x0u);  // 0055C955 push 0x00
    Push(c, 0x0u);  // 0055C957 push 0x00
    Push(c, 0x0u);  // 0055C959 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0055C961);  // 0055C95B call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0055C961 add esp, 0x18
    c.ecx = c.esp + 0x90u;  // 0055C964 lea ecx, [esp+0x90]
    W8(c.esp + 0x84u, uint8_t((c.ebx & 0xFF)));  // 0055C96B mov byte ptr [esp+0x84], bl
    CallAt(c, 0x0011D640, 0x0055C977);  // 0055C972 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 0055C977 lea ecx, [esp+0x1C]
    W8(c.esp + 0x84u, uint8_t(0x14u));  // 0055C97B mov byte ptr [esp+0x84], 0x14
    CallAt(c, 0x0011D640, 0x0055C988);  // 0055C983 call 0x0011D640
    Push(c, 0x82DDA8u);  // 0055C988 push 0x82DDA8
    c.ecx = c.esp + 0x20u;  // 0055C98D lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0055C996);  // 0055C991 call 0x0011EB50
    SetLow8(c.ebx, 0x19u);  // 0055C996 mov bl, 0x19
    Push(c, 0x804BB4u);  // 0055C998 push 0x804BB4
    c.ecx = c.esp + 0x94u;  // 0055C99D lea ecx, [esp+0x94]
    W8(c.esp + 0x88u, uint8_t((c.ebx & 0xFF)));  // 0055C9A4 mov byte ptr [esp+0x88], bl
    CallAt(c, 0x0011EB50, 0x0055C9B0);  // 0055C9AB call 0x0011EB50
    Push(c, 0x0u);  // 0055C9B0 push 0x00
    Push(c, 0x0u);  // 0055C9B2 push 0x00
    c.ecx = c.esp + 0x24u;  // 0055C9B4 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0055C9B8 push ecx
    c.edx = c.esp + 0x9Cu;  // 0055C9B9 lea edx, [esp+0x9C]
    Push(c, c.edx);  // 0055C9C0 push edx
    W8(c.esp + 0x94u, uint8_t(0x1Au));  // 0055C9C1 mov byte ptr [esp+0x94], 0x1A
    CallAt(c, R32(0x9221CCu), 0x0055C9CF);  // 0055C9C9 call [0x009221CC]
    c.esi = c.eax;  // 0055C9CF mov esi, eax
    c.esp = c.esp + 0x10u;  // 0055C9D1 add esp, 0x10
    if (c.esi == 0xFFFFFFFFu) {  // 0055C9D7 jnz 0x0055C9DB
        c.esi = 0u;  // 0055C9D9 xor esi, esi
    }
    c.eax = R32(0x921E04u);  // 0055C9DB mov eax, [0x00921E04]
    c.edi = R32(c.eax + 0x934u);  // 0055C9E0 mov edi, [eax+0x934]
    Push(c, 0x14u);  // 0055C9E6 push 0x14
    CallAt(c, R32(0x922928u), 0x0055C9EE);  // 0055C9E8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0055C9EE add esp, 0x04
    if (c.eax != 0) {  // 0055C9F3 jz 0x0055CA0D
        W32(c.eax, 0x8023BCu);  // 0055C9F5 mov dword ptr [eax], 0x8023BC
        W32(c.eax + 0x4u, 0x531B70u);  // 0055C9FB mov dword ptr [eax+0x04], 0x531B70
        W32(c.eax + 0x8u, c.edi);  // 0055CA02 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 0055CA05 mov [eax+0x0C], esi
        W32(c.eax + 0x10u, c.ebp);  // 0055CA08 mov [eax+0x10], ebp
        goto loc_0055CA0F;  // 0055CA0B jmp 0x0055CA0F
    }
    c.eax = 0u;  // 0055CA0D xor eax, eax
loc_0055CA0F:
    Push(c, 0x0u);  // 0055CA0F push 0x00
    Push(c, c.eax);  // 0055CA11 push eax
    Push(c, c.edi);  // 0055CA12 push edi
    Push(c, 0x0u);  // 0055CA13 push 0x00
    Push(c, 0x0u);  // 0055CA15 push 0x00
    Push(c, 0x0u);  // 0055CA17 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0055CA1F);  // 0055CA19 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0055CA1F add esp, 0x18
    c.ecx = c.esp + 0x90u;  // 0055CA22 lea ecx, [esp+0x90]
    W8(c.esp + 0x84u, uint8_t((c.ebx & 0xFF)));  // 0055CA29 mov byte ptr [esp+0x84], bl
    CallAt(c, 0x0011D640, 0x0055CA35);  // 0055CA30 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 0055CA35 lea ecx, [esp+0x1C]
    W8(c.esp + 0x84u, uint8_t(0x14u));  // 0055CA39 mov byte ptr [esp+0x84], 0x14
    CallAt(c, 0x0011D640, 0x0055CA46);  // 0055CA41 call 0x0011D640
    Push(c, 0x82DDA8u);  // 0055CA46 push 0x82DDA8
    c.ecx = c.esp + 0x20u;  // 0055CA4B lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0055CA54);  // 0055CA4F call 0x0011EB50
    SetLow8(c.ebx, 0x1Bu);  // 0055CA54 mov bl, 0x1B
    Push(c, 0x804BA0u);  // 0055CA56 push 0x804BA0
    c.ecx = c.esp + 0x94u;  // 0055CA5B lea ecx, [esp+0x94]
    W8(c.esp + 0x88u, uint8_t((c.ebx & 0xFF)));  // 0055CA62 mov byte ptr [esp+0x88], bl
    CallAt(c, 0x0011EB50, 0x0055CA6E);  // 0055CA69 call 0x0011EB50
    Push(c, 0x0u);  // 0055CA6E push 0x00
    Push(c, 0x0u);  // 0055CA70 push 0x00
    c.ecx = c.esp + 0x24u;  // 0055CA72 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0055CA76 push ecx
    c.edx = c.esp + 0x9Cu;  // 0055CA77 lea edx, [esp+0x9C]
    Push(c, c.edx);  // 0055CA7E push edx
    W8(c.esp + 0x94u, uint8_t(0x1Cu));  // 0055CA7F mov byte ptr [esp+0x94], 0x1C
    CallAt(c, R32(0x9221CCu), 0x0055CA8D);  // 0055CA87 call [0x009221CC]
    c.esi = c.eax;  // 0055CA8D mov esi, eax
    c.esp = c.esp + 0x10u;  // 0055CA8F add esp, 0x10
    if (c.esi == 0xFFFFFFFFu) {  // 0055CA95 jnz 0x0055CA99
        c.esi = 0u;  // 0055CA97 xor esi, esi
    }
    c.eax = R32(0x921E04u);  // 0055CA99 mov eax, [0x00921E04]
    c.edi = R32(c.eax + 0x848u);  // 0055CA9E mov edi, [eax+0x848]
    Push(c, 0x14u);  // 0055CAA4 push 0x14
    CallAt(c, R32(0x922928u), 0x0055CAAC);  // 0055CAA6 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0055CAAC add esp, 0x04
    if (c.eax != 0) {  // 0055CAB1 jz 0x0055CACB
        W32(c.eax, 0x8023BCu);  // 0055CAB3 mov dword ptr [eax], 0x8023BC
        W32(c.eax + 0x4u, 0x531B70u);  // 0055CAB9 mov dword ptr [eax+0x04], 0x531B70
        W32(c.eax + 0x8u, c.edi);  // 0055CAC0 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 0055CAC3 mov [eax+0x0C], esi
        W32(c.eax + 0x10u, c.ebp);  // 0055CAC6 mov [eax+0x10], ebp
        goto loc_0055CACD;  // 0055CAC9 jmp 0x0055CACD
    }
    c.eax = 0u;  // 0055CACB xor eax, eax
loc_0055CACD:
    Push(c, 0x0u);  // 0055CACD push 0x00
    Push(c, c.eax);  // 0055CACF push eax
    Push(c, c.edi);  // 0055CAD0 push edi
    Push(c, 0x0u);  // 0055CAD1 push 0x00
    Push(c, 0x0u);  // 0055CAD3 push 0x00
    Push(c, 0x0u);  // 0055CAD5 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0055CADD);  // 0055CAD7 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0055CADD add esp, 0x18
    c.ecx = c.esp + 0x90u;  // 0055CAE0 lea ecx, [esp+0x90]
    W8(c.esp + 0x84u, uint8_t((c.ebx & 0xFF)));  // 0055CAE7 mov byte ptr [esp+0x84], bl
    CallAt(c, 0x0011D640, 0x0055CAF3);  // 0055CAEE call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 0055CAF3 lea ecx, [esp+0x1C]
    W8(c.esp + 0x84u, uint8_t(0x14u));  // 0055CAF7 mov byte ptr [esp+0x84], 0x14
    CallAt(c, 0x0011D640, 0x0055CB04);  // 0055CAFF call 0x0011D640
    Push(c, 0x82DDA8u);  // 0055CB04 push 0x82DDA8
    c.ecx = c.esp + 0x20u;  // 0055CB09 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0055CB12);  // 0055CB0D call 0x0011EB50
    SetLow8(c.ebx, 0x1Du);  // 0055CB12 mov bl, 0x1D
    Push(c, 0x804B84u);  // 0055CB14 push 0x804B84
    c.ecx = c.esp + 0x94u;  // 0055CB19 lea ecx, [esp+0x94]
    W8(c.esp + 0x88u, uint8_t((c.ebx & 0xFF)));  // 0055CB20 mov byte ptr [esp+0x88], bl
    CallAt(c, 0x0011EB50, 0x0055CB2C);  // 0055CB27 call 0x0011EB50
    Push(c, 0x0u);  // 0055CB2C push 0x00
    Push(c, 0x0u);  // 0055CB2E push 0x00
    c.ecx = c.esp + 0x24u;  // 0055CB30 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0055CB34 push ecx
    c.edx = c.esp + 0x9Cu;  // 0055CB35 lea edx, [esp+0x9C]
    Push(c, c.edx);  // 0055CB3C push edx
    W8(c.esp + 0x94u, uint8_t(0x1Eu));  // 0055CB3D mov byte ptr [esp+0x94], 0x1E
    CallAt(c, R32(0x9221CCu), 0x0055CB4B);  // 0055CB45 call [0x009221CC]
    c.esi = c.eax;  // 0055CB4B mov esi, eax
    c.esp = c.esp + 0x10u;  // 0055CB4D add esp, 0x10
    if (c.esi == 0xFFFFFFFFu) {  // 0055CB53 jnz 0x0055CB57
        c.esi = 0u;  // 0055CB55 xor esi, esi
    }
    c.eax = R32(0x921E04u);  // 0055CB57 mov eax, [0x00921E04]
    c.edi = R32(c.eax + 0x860u);  // 0055CB5C mov edi, [eax+0x860]
    Push(c, 0x14u);  // 0055CB62 push 0x14
    CallAt(c, R32(0x922928u), 0x0055CB6A);  // 0055CB64 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0055CB6A add esp, 0x04
    if (c.eax != 0) {  // 0055CB6F jz 0x0055CB89
        W32(c.eax, 0x8023BCu);  // 0055CB71 mov dword ptr [eax], 0x8023BC
        W32(c.eax + 0x4u, 0x531B70u);  // 0055CB77 mov dword ptr [eax+0x04], 0x531B70
        W32(c.eax + 0x8u, c.edi);  // 0055CB7E mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 0055CB81 mov [eax+0x0C], esi
        W32(c.eax + 0x10u, c.ebp);  // 0055CB84 mov [eax+0x10], ebp
        goto loc_0055CB8B;  // 0055CB87 jmp 0x0055CB8B
    }
    c.eax = 0u;  // 0055CB89 xor eax, eax
loc_0055CB8B:
    Push(c, 0x0u);  // 0055CB8B push 0x00
    Push(c, c.eax);  // 0055CB8D push eax
    Push(c, c.edi);  // 0055CB8E push edi
    Push(c, 0x0u);  // 0055CB8F push 0x00
    Push(c, 0x0u);  // 0055CB91 push 0x00
    Push(c, 0x0u);  // 0055CB93 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0055CB9B);  // 0055CB95 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0055CB9B add esp, 0x18
    c.ecx = c.esp + 0x90u;  // 0055CB9E lea ecx, [esp+0x90]
    W8(c.esp + 0x84u, uint8_t((c.ebx & 0xFF)));  // 0055CBA5 mov byte ptr [esp+0x84], bl
    CallAt(c, 0x0011D640, 0x0055CBB1);  // 0055CBAC call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 0055CBB1 lea ecx, [esp+0x1C]
    W8(c.esp + 0x84u, uint8_t(0x14u));  // 0055CBB5 mov byte ptr [esp+0x84], 0x14
    CallAt(c, 0x0011D640, 0x0055CBC2);  // 0055CBBD call 0x0011D640
    c.xmm[0] = X86Xmm{};  // 0055CBC2 xorps xmm0, xmm0
    c.edi = 0x20u;  // 0055CBC5 mov edi, 0x20
    c.ebp = 0x14u;  // 0055CBCA mov ebp, 0x14
loc_0055CBCF:
    Push(c, 0x82DDA8u);  // 0055CBCF push 0x82DDA8
    c.ecx = c.esp + 0x2Cu;  // 0055CBD4 lea ecx, [esp+0x2C]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0055CBD8 movss [esp+0x30], xmm0
    CallAt(c, 0x0011EB50, 0x0055CBE3);  // 0055CBDE call 0x0011EB50
    c.ebx = R32(c.esp + 0x14u);  // 0055CBE3 mov ebx, [esp+0x14]
    c.ebx = c.ebx | 0x1u;  // 0055CBE7 or ebx, 0x01
    Push(c, 0x804BCCu);  // 0055CBEA push 0x804BCC
    c.ecx = c.esp + 0x20u;  // 0055CBEF lea ecx, [esp+0x20]
    W8(c.esp + 0x88u, uint8_t(0x1Fu));  // 0055CBF3 mov byte ptr [esp+0x88], 0x1F
    W32(c.esp + 0x18u, c.ebx);  // 0055CBFB mov [esp+0x18], ebx
    CallAt(c, 0x0011EB50, 0x0055CC04);  // 0055CBFF call 0x0011EB50
    Push(c, 0x0u);  // 0055CC04 push 0x00
    Push(c, 0x0u);  // 0055CC06 push 0x00
    c.ecx = c.esp + 0x30u;  // 0055CC08 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0055CC0C push ecx
    c.edx = c.esp + 0x28u;  // 0055CC0D lea edx, [esp+0x28]
    c.ebx = c.ebx | 0x2u;  // 0055CC11 or ebx, 0x02
    Push(c, c.edx);  // 0055CC14 push edx
    W32(c.esp + 0x94u, c.edi);  // 0055CC15 mov [esp+0x94], edi
    W32(c.esp + 0x24u, c.ebx);  // 0055CC1C mov [esp+0x24], ebx
    CallAt(c, R32(0x9221CCu), 0x0055CC26);  // 0055CC20 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0055CC26 add esp, 0x10
    if (c.eax == 0xFFFFFFFFu) {  // 0055CC2C jnz 0x0055CC30
        c.eax = 0u;  // 0055CC2E xor eax, eax
    }
    Push(c, c.eax);  // 0055CC30 push eax
    c.eax = c.esp + 0x74u;  // 0055CC31 lea eax, [esp+0x74]
    Push(c, c.eax);  // 0055CC35 push eax
    CallAt(c, R32(0x922AB8u), 0x0055CC3C);  // 0055CC36 call [0x00922AB8]
    c.ecx = R32(c.eax);  // 0055CC3C mov ecx, [eax]
    W32(c.esp + 0x6Cu, c.ecx);  // 0055CC3E mov [esp+0x6C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0055CC42 mov edx, [eax+0x04]
    c.ecx = R32(0x921E04u);  // 0055CC45 mov ecx, [0x00921E04]
    W32(c.esp + 0x70u, c.edx);  // 0055CC4B mov [esp+0x70], edx
    c.eax = R32(c.eax + 0x8u);  // 0055CC4F mov eax, [eax+0x08]
    W32(c.esp + 0x74u, c.eax);  // 0055CC52 mov [esp+0x74], eax
    c.edx = R32(c.ecx + 0x890u);  // 0055CC56 mov edx, [ecx+0x890]
    Push(c, c.edx);  // 0055CC5C push edx
    c.eax = c.esp + 0x40u;  // 0055CC5D lea eax, [esp+0x40]
    Push(c, c.eax);  // 0055CC61 push eax
    CallAt(c, R32(0x922B20u), 0x0055CC68);  // 0055CC62 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0055CC68 mov ecx, [eax]
    W32(c.esp + 0x5Cu, c.ecx);  // 0055CC6A mov [esp+0x5C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0055CC6E mov edx, [eax+0x04]
    W32(c.esp + 0x60u, c.edx);  // 0055CC71 mov [esp+0x60], edx
    c.eax = R32(c.eax + 0x8u);  // 0055CC75 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x74u;  // 0055CC78 lea ecx, [esp+0x74]
    Push(c, c.ecx);  // 0055CC7C push ecx
    c.edx = c.esp + 0x60u;  // 0055CC7D lea edx, [esp+0x60]
    Push(c, c.edx);  // 0055CC81 push edx
    W32(c.esp + 0x6Cu, c.eax);  // 0055CC82 mov [esp+0x6C], eax
    CallAt(c, R32(0x92226Cu), 0x0055CC8C);  // 0055CC86 call [0x0092226C]
    x87_push(c, double(F(0x83ED4Cu)));  // 0055CC8C fld [0x0083ED4C]
    c.esi = R32(c.esp + 0x44u);  // 0055CC92 mov esi, [esp+0x44]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 0055CC96 fxch st1
    c.esp = c.esp + 0x18u;  // 0055CC98 add esp, 0x18
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0055CC9B fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0055CC9D fstp st0
    if (!(da > db)) goto loc_0055CCDC;  // 0055CC9F jbe 0x0055CCDC
    LoadSS(c, 0, R32(0x83EC78u));  // 0055CCA1 movss xmm0, dword ptr [0x0083EC78]
    W32(c.esp + 0x90u, c.esi);  // 0055CCA9 mov [esp+0x90], esi
    if (c.xmm[0].f[0] > F(c.esp + 0x90u)) {  // 0055CCB8 jbe 0x0055CCC1
        c.eax = 0x1u;  // 0055CCBA mov eax, 0x01
        goto loc_0055CCC3;  // 0055CCBF jmp 0x0055CCC3
    }
    c.eax = 0u;  // 0055CCC1 xor eax, eax
loc_0055CCC3:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0055CCC3 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0055CCCE lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W8(c.esp + 0x90u, uint8_t(0x1u));  // 0055CCD2 mov byte ptr [esp+0x90], 0x01
    if (EvenParity(ua & ub)) goto loc_0055CCE4;  // 0055CCDA jp 0x0055CCE4
loc_0055CCDC:
    W8(c.esp + 0x90u, uint8_t(0x0u));  // 0055CCDC mov byte ptr [esp+0x90], 0x00
loc_0055CCE4:
    ua = (c.ebx & 0xFF); ub = 0x2u;
    W32(c.esp + 0x84u, 0x1Fu);  // 0055CCE7 mov dword ptr [esp+0x84], 0x1F
    if ((ua & ub) != 0) {  // 0055CCF2 jz 0x0055CD04
        c.ebx = c.ebx & 0xFFFFFFFDu;  // 0055CCF4 and ebx, 0xFFFFFFFD
        c.ecx = c.esp + 0x1Cu;  // 0055CCF7 lea ecx, [esp+0x1C]
        W32(c.esp + 0x14u, c.ebx);  // 0055CCFB mov [esp+0x14], ebx
        CallAt(c, 0x0011D640, 0x0055CD04);  // 0055CCFF call 0x0011D640
    }
    ua = (c.ebx & 0xFF); ub = 0x1u;
    W32(c.esp + 0x84u, c.ebp);  // 0055CD07 mov [esp+0x84], ebp
    if ((ua & ub) != 0) {  // 0055CD0E jz 0x0055CD20
        c.ebx = c.ebx & 0xFFFFFFFEu;  // 0055CD10 and ebx, 0xFFFFFFFE
        c.ecx = c.esp + 0x28u;  // 0055CD13 lea ecx, [esp+0x28]
        W32(c.esp + 0x14u, c.ebx);  // 0055CD17 mov [esp+0x14], ebx
        CallAt(c, 0x0011D640, 0x0055CD20);  // 0055CD1B call 0x0011D640
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x90u)));  // 0055CD20 mov al, byte ptr [esp+0x90]
    if ((c.eax & 0xFF) != 0) {  // 0055CD29 jz 0x0055CD55
        Push(c, 0x3E4CCCCDu);  // 0055CD2B push 0x3E4CCCCD
        CallAt(c, 0x0011E4F0, 0x0055CD35);  // 0055CD30 call 0x0011E4F0
        W32(c.esp + 0x94u, c.esi);  // 0055CD35 mov [esp+0x94], esi
        LoadSS(c, 0, R32(c.esp + 0x94u));  // 0055CD3C movss xmm0, dword ptr [esp+0x94]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83ECA0u));  // 0055CD45 addss xmm0, [0x0083ECA0]
        c.esp = c.esp + 0x4u;  // 0055CD4D add esp, 0x04
        goto loc_0055CBCF;  // 0055CD50 jmp 0x0055CBCF
    }
    Push(c, 0x82DDA8u);  // 0055CD55 push 0x82DDA8
    c.ecx = c.esp + 0x20u;  // 0055CD5A lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0055CD63);  // 0055CD5E call 0x0011EB50
    Push(c, 0x804BCCu);  // 0055CD63 push 0x804BCC
    c.ecx = c.esp + 0x2Cu;  // 0055CD68 lea ecx, [esp+0x2C]
    W8(c.esp + 0x88u, uint8_t(0x21u));  // 0055CD6C mov byte ptr [esp+0x88], 0x21
    CallAt(c, 0x0011EB50, 0x0055CD79);  // 0055CD74 call 0x0011EB50
    Push(c, 0x82DDA8u);  // 0055CD79 push 0x82DDA8
    c.ecx = c.esp + 0x30u;  // 0055CD7E lea ecx, [esp+0x30]
    W8(c.esp + 0x88u, uint8_t(0x22u));  // 0055CD82 mov byte ptr [esp+0x88], 0x22
    CallAt(c, 0x0011EB50, 0x0055CD8F);  // 0055CD8A call 0x0011EB50
    SetLow8(c.ebx, 0x23u);  // 0055CD8F mov bl, 0x23
    Push(c, 0x804BCCu);  // 0055CD91 push 0x804BCC
    c.ecx = c.esp + 0x94u;  // 0055CD96 lea ecx, [esp+0x94]
    W8(c.esp + 0x88u, uint8_t((c.ebx & 0xFF)));  // 0055CD9D mov byte ptr [esp+0x88], bl
    CallAt(c, 0x0011EB50, 0x0055CDA9);  // 0055CDA4 call 0x0011EB50
    Push(c, 0x0u);  // 0055CDA9 push 0x00
    Push(c, 0x0u);  // 0055CDAB push 0x00
    c.eax = c.esp + 0x24u;  // 0055CDAD lea eax, [esp+0x24]
    Push(c, c.eax);  // 0055CDB1 push eax
    c.ecx = c.esp + 0x34u;  // 0055CDB2 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 0055CDB6 push ecx
    W8(c.esp + 0x94u, uint8_t(0x24u));  // 0055CDB7 mov byte ptr [esp+0x94], 0x24
    CallAt(c, R32(0x9221CCu), 0x0055CDC5);  // 0055CDBF call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0055CDC5 add esp, 0x10
    if (c.eax == 0xFFFFFFFFu) {  // 0055CDCB jnz 0x0055CDCF
        c.eax = 0u;  // 0055CDCD xor eax, eax
    }
    Push(c, c.eax);  // 0055CDCF push eax
    c.edx = c.esp + 0x74u;  // 0055CDD0 lea edx, [esp+0x74]
    Push(c, c.edx);  // 0055CDD4 push edx
    CallAt(c, R32(0x922AC0u), 0x0055CDDB);  // 0055CDD5 call [0x00922AC0]
    c.ecx = R32(c.eax);  // 0055CDDB mov ecx, [eax]
    W32(c.esp + 0x6Cu, c.ecx);  // 0055CDDD mov [esp+0x6C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0055CDE1 mov edx, [eax+0x04]
    Push(c, 0x0u);  // 0055CDE4 push 0x00
    W32(c.esp + 0x74u, c.edx);  // 0055CDE6 mov [esp+0x74], edx
    c.eax = R32(c.eax + 0x8u);  // 0055CDEA mov eax, [eax+0x08]
    Push(c, 0x0u);  // 0055CDED push 0x00
    c.ecx = c.esp + 0x3Cu;  // 0055CDEF lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 0055CDF3 push ecx
    c.edx = c.esp + 0xA4u;  // 0055CDF4 lea edx, [esp+0xA4]
    Push(c, c.edx);  // 0055CDFB push edx
    W32(c.esp + 0x84u, c.eax);  // 0055CDFC mov [esp+0x84], eax
    CallAt(c, R32(0x9221CCu), 0x0055CE09);  // 0055CE03 call [0x009221CC]
    c.esp = c.esp + 0x18u;  // 0055CE09 add esp, 0x18
    if (c.eax == 0xFFFFFFFFu) {  // 0055CE0F jnz 0x0055CE13
        c.eax = 0u;  // 0055CE11 xor eax, eax
    }
    Push(c, c.eax);  // 0055CE13 push eax
    c.eax = c.esp + 0x38u;  // 0055CE14 lea eax, [esp+0x38]
    Push(c, c.eax);  // 0055CE18 push eax
    CallAt(c, R32(0x922AB8u), 0x0055CE1F);  // 0055CE19 call [0x00922AB8]
    c.ecx = R32(c.eax);  // 0055CE1F mov ecx, [eax]
    W32(c.esp + 0x54u, c.ecx);  // 0055CE21 mov [esp+0x54], ecx
    c.edx = R32(c.eax + 0x4u);  // 0055CE25 mov edx, [eax+0x04]
    c.ecx = R32(0x921E04u);  // 0055CE28 mov ecx, [0x00921E04]
    W32(c.esp + 0x58u, c.edx);  // 0055CE2E mov [esp+0x58], edx
    c.eax = R32(c.eax + 0x8u);  // 0055CE32 mov eax, [eax+0x08]
    Push(c, 0x1u);  // 0055CE35 push 0x01
    W32(c.esp + 0x60u, c.eax);  // 0055CE37 mov [esp+0x60], eax
    c.eax = R32(c.ecx + 0x890u);  // 0055CE3B mov eax, [ecx+0x890]
    c.edx = c.esp + 0x70u;  // 0055CE41 lea edx, [esp+0x70]
    Push(c, c.edx);  // 0055CE45 push edx
    c.ecx = c.esp + 0x5Cu;  // 0055CE46 lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 0055CE4A push ecx
    Push(c, c.eax);  // 0055CE4B push eax
    CallAt(c, R32(0x9226F8u), 0x0055CE52);  // 0055CE4C call [0x009226F8]
    c.esp = c.esp + 0x18u;  // 0055CE52 add esp, 0x18
    c.ecx = c.esp + 0x90u;  // 0055CE55 lea ecx, [esp+0x90]
    W8(c.esp + 0x84u, uint8_t((c.ebx & 0xFF)));  // 0055CE5C mov byte ptr [esp+0x84], bl
    CallAt(c, 0x0011D640, 0x0055CE68);  // 0055CE63 call 0x0011D640
    c.ecx = c.esp + 0x2Cu;  // 0055CE68 lea ecx, [esp+0x2C]
    W8(c.esp + 0x84u, uint8_t(0x22u));  // 0055CE6C mov byte ptr [esp+0x84], 0x22
    CallAt(c, 0x0011D640, 0x0055CE79);  // 0055CE74 call 0x0011D640
    c.ecx = c.esp + 0x28u;  // 0055CE79 lea ecx, [esp+0x28]
    W8(c.esp + 0x84u, uint8_t(0x21u));  // 0055CE7D mov byte ptr [esp+0x84], 0x21
    CallAt(c, 0x0011D640, 0x0055CE8A);  // 0055CE85 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 0055CE8A lea ecx, [esp+0x1C]
    W8(c.esp + 0x84u, uint8_t(0x14u));  // 0055CE8E mov byte ptr [esp+0x84], 0x14
    CallAt(c, 0x0011D640, 0x0055CE9B);  // 0055CE96 call 0x0011D640
    Push(c, 0x804B64u);  // 0055CE9B push 0x804B64
    c.ecx = c.esp + 0x94u;  // 0055CEA0 lea ecx, [esp+0x94]
    CallAt(c, 0x0011EB50, 0x0055CEAC);  // 0055CEA7 call 0x0011EB50
    Push(c, 0x0u);  // 0055CEAC push 0x00
    Push(c, 0x0u);  // 0055CEAE push 0x00
    Push(c, 0x0u);  // 0055CEB0 push 0x00
    c.edx = c.esp + 0x9Cu;  // 0055CEB2 lea edx, [esp+0x9C]
    Push(c, 0xD786B4Cu);  // 0055CEB9 push 0xD786B4C
    Push(c, c.edx);  // 0055CEBE push edx
    W8(c.esp + 0x98u, uint8_t(0x25u));  // 0055CEBF mov byte ptr [esp+0x98], 0x25
    CallAt(c, R32(0x9221C4u), 0x0055CECD);  // 0055CEC7 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0055CECD add esp, 0x14
    c.ecx = c.esp + 0x90u;  // 0055CED0 lea ecx, [esp+0x90]
    c.esi = c.eax;  // 0055CED7 mov esi, eax
    W8(c.esp + 0x84u, uint8_t(0x14u));  // 0055CED9 mov byte ptr [esp+0x84], 0x14
    CallAt(c, 0x0011D640, 0x0055CEE6);  // 0055CEE1 call 0x0011D640
    c.eax = R32(0x921E04u);  // 0055CEE6 mov eax, [0x00921E04]
    c.eax = R32(c.eax + 0x7F8u);  // 0055CEEB mov eax, [eax+0x7F8]
    Push(c, c.esi);  // 0055CEF1 push esi
    Push(c, c.eax);  // 0055CEF2 push eax
    CallAt(c, R32(0x922530u), 0x0055CEF9);  // 0055CEF3 call [0x00922530]
    c.esp = c.esp + 0x8u;  // 0055CEF9 add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_0055CF25;  // 0055CEFE jnz 0x0055CF25
loc_0055CF00:
    Push(c, 0x3DCCCCCDu);  // 0055CF00 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x0055CF0A);  // 0055CF05 call 0x0011E4F0
    c.ecx = R32(0x921E04u);  // 0055CF0A mov ecx, [0x00921E04]
    c.eax = R32(c.ecx + 0x7F8u);  // 0055CF10 mov eax, [ecx+0x7F8]
    Push(c, c.esi);  // 0055CF16 push esi
    Push(c, c.eax);  // 0055CF17 push eax
    CallAt(c, R32(0x922530u), 0x0055CF1E);  // 0055CF18 call [0x00922530]
    c.esp = c.esp + 0xCu;  // 0055CF1E add esp, 0x0C
    if ((c.eax & 0xFF) == 0) goto loc_0055CF00;  // 0055CF23 jz 0x0055CF00
loc_0055CF25:
    c.eax = R32(0x921E04u);  // 0055CF25 mov eax, [0x00921E04]
    if (c.eax != 0) {  // 0055CF2C jz 0x0055CF33
        c.eax = c.eax + 0x4u;  // 0055CF2E add eax, 0x04
        goto loc_0055CF35;  // 0055CF31 jmp 0x0055CF35
    }
    c.eax = 0u;  // 0055CF33 xor eax, eax
loc_0055CF35:
    c.eax = R32(c.eax);  // 0055CF35 mov eax, [eax]
    Push(c, 0x5B5A6E37u);  // 0055CF37 push 0x5B5A6E37
    Push(c, c.eax);  // 0055CF3C push eax
    CallAt(c, R32(0x9221A4u), 0x0055CF43);  // 0055CF3D call [0x009221A4]
    c.eax = R32(0x921E04u);  // 0055CF43 mov eax, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 0055CF48 add esp, 0x08
    if (c.eax != 0) {  // 0055CF4D jz 0x0055CF54
        c.eax = c.eax + 0x4u;  // 0055CF4F add eax, 0x04
        goto loc_0055CF56;  // 0055CF52 jmp 0x0055CF56
    }
    c.eax = 0u;  // 0055CF54 xor eax, eax
loc_0055CF56:
    c.esi = R32(c.eax);  // 0055CF56 mov esi, [eax]
    Push(c, 0xCu);  // 0055CF58 push 0x0C
    CallAt(c, R32(0x922928u), 0x0055CF60);  // 0055CF5A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0055CF60 add esp, 0x04
    if (c.eax != 0) {  // 0055CF65 jz 0x0055CF79
        W32(c.eax, 0x7F5BA0u);  // 0055CF67 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x553380u);  // 0055CF6D mov dword ptr [eax+0x04], 0x553380
        W32(c.eax + 0x8u, c.esi);  // 0055CF74 mov [eax+0x08], esi
        goto loc_0055CF7B;  // 0055CF77 jmp 0x0055CF7B
    }
    c.eax = 0u;  // 0055CF79 xor eax, eax
loc_0055CF7B:
    Push(c, 0x0u);  // 0055CF7B push 0x00
    Push(c, c.eax);  // 0055CF7D push eax
    Push(c, c.esi);  // 0055CF7E push esi
    Push(c, 0x0u);  // 0055CF7F push 0x00
    Push(c, 0x0u);  // 0055CF81 push 0x00
    Push(c, 0x0u);  // 0055CF83 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0055CF8B);  // 0055CF85 call [0x0092216C]
    c.ecx = R32(0x921E04u);  // 0055CF8B mov ecx, [0x00921E04]
    c.esp = c.esp + 0x18u;  // 0055CF91 add esp, 0x18
    if (c.ecx != 0) {  // 0055CF96 jz 0x0055CF9D
        c.ecx = c.ecx + 0x4u;  // 0055CF98 add ecx, 0x04
        goto loc_0055CF9F;  // 0055CF9B jmp 0x0055CF9F
    }
    c.ecx = 0u;  // 0055CF9D xor ecx, ecx
loc_0055CF9F:
    LoadSS(c, 0, R32(0x83EAF4u));  // 0055CF9F movss xmm0, dword ptr [0x0083EAF4]
    Push(c, c.ecx);  // 0055CFA7 push ecx
    c.eax = c.esp;  // 0055CFA8 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 0055CFAA movss [eax], xmm0
    W32(c.esp + 0x94u, c.esp);  // 0055CFAE mov [esp+0x94], esp
    Push(c, c.ecx);  // 0055CFB5 push ecx
    c.eax = c.esp;  // 0055CFB6 mov eax, esp
    W32(c.eax, 0xCu);  // 0055CFB8 mov dword ptr [eax], 0x0C
    c.edx = R32(0x921E04u);  // 0055CFBE mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x8C0u);  // 0055CFC4 mov eax, [edx+0x8C0]
    W32(c.esp + 0x98u, c.esp);  // 0055CFCA mov [esp+0x98], esp
    Push(c, c.eax);  // 0055CFD1 push eax
    Push(c, c.ecx);  // 0055CFD2 push ecx
    c.ecx = R32(c.ecx);  // 0055CFD3 mov ecx, [ecx]
    c.eax = c.esp;  // 0055CFD5 mov eax, esp
    W32(c.esp + 0xA0u, c.esp);  // 0055CFD7 mov [esp+0xA0], esp
    W32(c.eax, c.ecx);  // 0055CFDE mov [eax], ecx
    CallAt(c, 0x0053C8F0, 0x0055CFE5);  // 0055CFE0 call 0x0053C8F0
    c.eax = R32(0x921E04u);  // 0055CFE5 mov eax, [0x00921E04]
    c.esp = c.esp + 0x10u;  // 0055CFEA add esp, 0x10
    if (c.eax != 0) {  // 0055CFEF jz 0x0055CFF6
        c.eax = c.eax + 0x4u;  // 0055CFF1 add eax, 0x04
        goto loc_0055CFF8;  // 0055CFF4 jmp 0x0055CFF8
    }
    c.eax = 0u;  // 0055CFF6 xor eax, eax
loc_0055CFF8:
    c.eax = R32(c.eax);  // 0055CFF8 mov eax, [eax]
    Push(c, 0x5B5BA628u);  // 0055CFFA push 0x5B5BA628
    Push(c, c.eax);  // 0055CFFF push eax
    CallAt(c, R32(0x9221A4u), 0x0055D006);  // 0055D000 call [0x009221A4]
    c.edx = R32(0x921E04u);  // 0055D006 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x94Cu);  // 0055D00C mov eax, [edx+0x94C]
    Push(c, c.eax);  // 0055D012 push eax
    CallAt(c, R32(0x9224A8u), 0x0055D019);  // 0055D013 call [0x009224A8]
    c.eax = R32(0x921E04u);  // 0055D019 mov eax, [0x00921E04]
    c.esp = c.esp + 0xCu;  // 0055D01E add esp, 0x0C
    if (c.eax != 0) {  // 0055D023 jz 0x0055D02A
        c.eax = c.eax + 0x4u;  // 0055D025 add eax, 0x04
        goto loc_0055D02C;  // 0055D028 jmp 0x0055D02C
    }
    c.eax = 0u;  // 0055D02A xor eax, eax
loc_0055D02C:
    c.esi = R32(c.eax);  // 0055D02C mov esi, [eax]
    Push(c, 0xCu);  // 0055D02E push 0x0C
    CallAt(c, R32(0x922928u), 0x0055D036);  // 0055D030 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0055D036 add esp, 0x04
    if (c.eax != 0) {  // 0055D03B jz 0x0055D04F
        W32(c.eax, 0x7F5BA0u);  // 0055D03D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x55AFE0u);  // 0055D043 mov dword ptr [eax+0x04], 0x55AFE0
        W32(c.eax + 0x8u, c.esi);  // 0055D04A mov [eax+0x08], esi
        goto loc_0055D051;  // 0055D04D jmp 0x0055D051
    }
    c.eax = 0u;  // 0055D04F xor eax, eax
loc_0055D051:
    Push(c, 0x0u);  // 0055D051 push 0x00
    Push(c, c.eax);  // 0055D053 push eax
    Push(c, c.esi);  // 0055D054 push esi
    Push(c, 0x0u);  // 0055D055 push 0x00
    Push(c, 0x0u);  // 0055D057 push 0x00
    Push(c, 0x0u);  // 0055D059 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0055D061);  // 0055D05B call [0x0092216C]
    c.eax = R32(c.esp + 0x58u);  // 0055D061 mov eax, [esp+0x58]
    c.esp = c.esp + 0x18u;  // 0055D065 add esp, 0x18
    ua = c.eax;
    W8(c.esp + 0x84u, uint8_t(0x1u));  // 0055D06A mov byte ptr [esp+0x84], 0x01
    if (ua != 0) {  // 0055D072 jz 0x0055D07D
        Push(c, c.eax);  // 0055D074 push eax
        CallAt(c, 0x002F5E10, 0x0055D07A);  // 0055D075 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0055D07A add esp, 0x04
    }
    c.eax = R32(c.esp + 0x58u);  // 0055D07D mov eax, [esp+0x58]
    Push(c, c.eax);  // 0055D081 push eax
    W32(c.esp + 0x88u, 0xFFFFFFFFu);  // 0055D082 mov dword ptr [esp+0x88], 0xFFFFFFFF
    CallAt(c, 0x002F5E10, 0x0055D092);  // 0055D08D call 0x002F5E10
    c.ecx = R32(c.esp + 0x80u);  // 0055D092 mov ecx, [esp+0x80]
    c.esp = c.esp + 0x4u;  // 0055D099 add esp, 0x04
    c.edi = Pop(c);  // 0055D09C pop edi
    c.esi = Pop(c);  // 0055D09D pop esi
    c.ebp = Pop(c);  // 0055D09E pop ebp
    W32(c.fs_base, c.ecx);  // 0055D09F mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0055D0A6 pop ebx
    c.esp = c.esp + 0x78u;  // 0055D0A7 add esp, 0x78
    return Ret(c);  // 0055D0AA ret
}

// BroLvl_kasserine_Ev03HawkinsGetShot_WaitNotify_55F240 (0055F240): the texts pvt_kelly, finished spawning, pvt_bloomfield, sgt_hawkins, pvt_denley_for_ev03, targetname, ev03_hawkins_get_shot_node01, ev03_cover_hawkins_as_he_gets_shot_node00, ev03_cover_hawkins_as_he_gets_shot_node01, ev03_hawkins_get_shot_node00, ev03_use_medpack_on_hawkins, ev03_medic_use_trigger, ev03_medkit, ev03_medkit_pickup_trigger, kasserine_ev03_anims, ev03_medic, ev03_wounded_at_start, wounded_soldier, ev03_medic_and_wounded_node, ev03_medic_hes_dead_jim, kass_woundedA_short, ev03_last_house_floodspawner, ev03_last_house_killspawner, ev03_stop_shooting_gallery, ev03_stop_2f_shooting_gallery_guys, hawkins_wounded, ev03_hawkins_healed, idle, denley_scared, ev03_cowardice_warning_trigger01, ev03_cowardice_fail_trigger01, kasserine::curiosity_killed_the_cat_mother_huffer, kasserine::curiosity_killed_the_cat_and_now_you_too_oh_damn; calls ScriptString_FromText, ScriptString_Release, ScrWait_NotifyName, BroScr_TriggerOff, Scr_WaitOnObject, BroLvl_kasserine_SpawnDroneModel, ScriptString_Copy, DynArray_Resize, Scr_HashName, Scr_StartThread_ent_arrent_hash_vec_vec_b_str_KASSRINE, Scr_StartThread_ent_str_str_u_u_KASSRINE, Scr_StartThread_ent_str_f_f_KASSRINE, Scr_Wait, Scr_Free; the script interface's 0x9221C4, 0x922520, 0x9221CC, 0x922688, 0x922AC0, 0x922AB8, 0x9226F8, 0x92255C, 0x922CAC, 0x922CA4, 0x922D24, 0x922D14, 0x922E0C, 0x922710, 0x9221A4, 0x922494, 0x9224A4, 0x92254C, 0x922B90, 0x922928, 0x92216C, 0x922C44, 0x922BA0, 0x922B20, 0x9221BC; an SEH frame
void BroLvl_kasserine_Ev03HawkinsGetShot_WaitNotify_55F240(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0055F240 push 0xFFFFFFFF
    Push(c, 0x34BB77u);  // 0055F242 push 0x34BB77
    c.eax = R32(c.fs_base);  // 0055F247 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0055F24D push eax
    W32(c.fs_base, c.esp);  // 0055F24E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x5Cu;  // 0055F255 sub esp, 0x5C
    Push(c, c.ebx);  // 0055F258 push ebx
    Push(c, c.ebp);  // 0055F259 push ebp
    Push(c, c.esi);  // 0055F25A push esi
    Push(c, c.edi);  // 0055F25B push edi
    Push(c, 0x803768u);  // 0055F25C push 0x803768
    c.ecx = c.esp + 0x1Cu;  // 0055F261 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0055F26A);  // 0055F265 call 0x0011EB50
    c.ebx = 0u;  // 0055F26A xor ebx, ebx
    Push(c, c.ebx);  // 0055F26C push ebx
    Push(c, c.ebx);  // 0055F26D push ebx
    Push(c, c.ebx);  // 0055F26E push ebx
    c.eax = c.esp + 0x24u;  // 0055F26F lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 0055F273 push 0xD786B4C
    Push(c, c.eax);  // 0055F278 push eax
    W32(c.esp + 0x88u, c.ebx);  // 0055F279 mov [esp+0x88], ebx
    CallAt(c, R32(0x9221C4u), 0x0055F286);  // 0055F280 call [0x009221C4]
    c.ecx = R32(0x921E04u);  // 0055F286 mov ecx, [0x00921E04]
    W32(c.ecx + 0x848u, c.eax);  // 0055F28C mov [ecx+0x848], eax
    c.esi = c.esi | 0xFFFFFFFFu;  // 0055F292 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 0055F295 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 0055F298 lea ecx, [esp+0x18]
    W32(c.esp + 0x74u, c.esi);  // 0055F29C mov [esp+0x74], esi
    CallAt(c, 0x0011D640, 0x0055F2A5);  // 0055F2A0 call 0x0011D640
    c.edx = R32(0x921E04u);  // 0055F2A5 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x848u);  // 0055F2AB mov eax, [edx+0x848]
    Push(c, c.ebx);  // 0055F2B1 push ebx
    Push(c, c.eax);  // 0055F2B2 push eax
    CallAt(c, R32(0x922520u), 0x0055F2B9);  // 0055F2B3 call [0x00922520]
    c.ecx = R32(0x921E04u);  // 0055F2B9 mov ecx, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 0055F2BF add esp, 0x08
    W32(c.ecx + 0x848u, c.eax);  // 0055F2C2 mov [ecx+0x848], eax
    c.edx = R32(0x921E04u);  // 0055F2C8 mov edx, [0x00921E04]
    Push(c, 0x7F6000u);  // 0055F2CE push 0x7F6000
    Push(c, c.ecx);  // 0055F2D3 push ecx
    c.ecx = R32(c.edx + 0x848u);  // 0055F2D4 mov ecx, [edx+0x848]
    c.eax = c.esp;  // 0055F2DA mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 0055F2DC mov [esp+0x30], esp
    W32(c.eax, c.ecx);  // 0055F2E0 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x0055F2E7);  // 0055F2E2 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 0055F2E7 add esp, 0x08
    Push(c, 0x802BD0u);  // 0055F2EA push 0x802BD0
    c.ecx = c.esp + 0x1Cu;  // 0055F2EF lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0055F2F8);  // 0055F2F3 call 0x0011EB50
    Push(c, c.ebx);  // 0055F2F8 push ebx
    Push(c, c.ebx);  // 0055F2F9 push ebx
    Push(c, c.ebx);  // 0055F2FA push ebx
    c.edx = c.esp + 0x24u;  // 0055F2FB lea edx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 0055F2FF push 0xD786B4C
    Push(c, c.edx);  // 0055F304 push edx
    W32(c.esp + 0x88u, 0x1u);  // 0055F305 mov dword ptr [esp+0x88], 0x01
    CallAt(c, R32(0x9221C4u), 0x0055F316);  // 0055F310 call [0x009221C4]
    c.ecx = R32(0x921E04u);  // 0055F316 mov ecx, [0x00921E04]
    W32(c.ecx + 0x860u, c.eax);  // 0055F31C mov [ecx+0x860], eax
    c.esp = c.esp + 0x14u;  // 0055F322 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 0055F325 lea ecx, [esp+0x18]
    W32(c.esp + 0x74u, c.esi);  // 0055F329 mov [esp+0x74], esi
    CallAt(c, 0x0011D640, 0x0055F332);  // 0055F32D call 0x0011D640
    c.edx = R32(0x921E04u);  // 0055F332 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x860u);  // 0055F338 mov eax, [edx+0x860]
    Push(c, c.ebx);  // 0055F33E push ebx
    Push(c, c.eax);  // 0055F33F push eax
    CallAt(c, R32(0x922520u), 0x0055F346);  // 0055F340 call [0x00922520]
    c.ecx = R32(0x921E04u);  // 0055F346 mov ecx, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 0055F34C add esp, 0x08
    W32(c.ecx + 0x860u, c.eax);  // 0055F34F mov [ecx+0x860], eax
    c.edx = R32(0x921E04u);  // 0055F355 mov edx, [0x00921E04]
    Push(c, 0x7F6000u);  // 0055F35B push 0x7F6000
    Push(c, c.ecx);  // 0055F360 push ecx
    c.ecx = R32(c.edx + 0x860u);  // 0055F361 mov ecx, [edx+0x860]
    c.eax = c.esp;  // 0055F367 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 0055F369 mov [esp+0x30], esp
    W32(c.eax, c.ecx);  // 0055F36D mov [eax], ecx
    CallAt(c, 0x0011E750, 0x0055F374);  // 0055F36F call 0x0011E750
    c.esp = c.esp + 0x8u;  // 0055F374 add esp, 0x08
    Push(c, 0x803E28u);  // 0055F377 push 0x803E28
    c.ecx = c.esp + 0x1Cu;  // 0055F37C lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0055F385);  // 0055F380 call 0x0011EB50
    W32(c.esp + 0x74u, 0x2u);  // 0055F385 mov dword ptr [esp+0x74], 0x02
    Push(c, c.ebx);  // 0055F38D push ebx
    Push(c, c.ebx);  // 0055F38E push ebx
    Push(c, c.ebx);  // 0055F38F push ebx
    c.edx = c.esp + 0x24u;  // 0055F390 lea edx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 0055F394 push 0xD786B4C
    Push(c, c.edx);  // 0055F399 push edx
    CallAt(c, R32(0x9221C4u), 0x0055F3A0);  // 0055F39A call [0x009221C4]
    c.ecx = R32(0x921E04u);  // 0055F3A0 mov ecx, [0x00921E04]
    W32(c.ecx + 0x890u, c.eax);  // 0055F3A6 mov [ecx+0x890], eax
    c.esp = c.esp + 0x14u;  // 0055F3AC add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 0055F3AF lea ecx, [esp+0x18]
    W32(c.esp + 0x74u, c.esi);  // 0055F3B3 mov [esp+0x74], esi
    CallAt(c, 0x0011D640, 0x0055F3BC);  // 0055F3B7 call 0x0011D640
    c.edx = R32(0x921E04u);  // 0055F3BC mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x890u);  // 0055F3C2 mov eax, [edx+0x890]
    Push(c, c.ebx);  // 0055F3C8 push ebx
    Push(c, c.eax);  // 0055F3C9 push eax
    CallAt(c, R32(0x922520u), 0x0055F3D0);  // 0055F3CA call [0x00922520]
    c.ecx = R32(0x921E04u);  // 0055F3D0 mov ecx, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 0055F3D6 add esp, 0x08
    W32(c.ecx + 0x890u, c.eax);  // 0055F3D9 mov [ecx+0x890], eax
    c.edx = R32(0x921E04u);  // 0055F3DF mov edx, [0x00921E04]
    Push(c, 0x7F6000u);  // 0055F3E5 push 0x7F6000
    Push(c, c.ecx);  // 0055F3EA push ecx
    c.ecx = R32(c.edx + 0x890u);  // 0055F3EB mov ecx, [edx+0x890]
    c.eax = c.esp;  // 0055F3F1 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 0055F3F3 mov [esp+0x30], esp
    W32(c.eax, c.ecx);  // 0055F3F7 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x0055F3FE);  // 0055F3F9 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 0055F3FE add esp, 0x08
    Push(c, 0x802BBCu);  // 0055F401 push 0x802BBC
    c.ecx = c.esp + 0x1Cu;  // 0055F406 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0055F40F);  // 0055F40A call 0x0011EB50
    Push(c, c.ebx);  // 0055F40F push ebx
    Push(c, c.ebx);  // 0055F410 push ebx
    Push(c, c.ebx);  // 0055F411 push ebx
    c.edx = c.esp + 0x24u;  // 0055F412 lea edx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 0055F416 push 0xD786B4C
    Push(c, c.edx);  // 0055F41B push edx
    W32(c.esp + 0x88u, 0x3u);  // 0055F41C mov dword ptr [esp+0x88], 0x03
    CallAt(c, R32(0x9221C4u), 0x0055F42D);  // 0055F427 call [0x009221C4]
    c.ecx = R32(0x921E04u);  // 0055F42D mov ecx, [0x00921E04]
    W32(c.ecx + 0x934u, c.eax);  // 0055F433 mov [ecx+0x934], eax
    c.esp = c.esp + 0x14u;  // 0055F439 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 0055F43C lea ecx, [esp+0x18]
    W32(c.esp + 0x74u, c.esi);  // 0055F440 mov [esp+0x74], esi
    CallAt(c, 0x0011D640, 0x0055F449);  // 0055F444 call 0x0011D640
    c.edx = R32(0x921E04u);  // 0055F449 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x934u);  // 0055F44F mov eax, [edx+0x934]
    Push(c, c.ebx);  // 0055F455 push ebx
    Push(c, c.eax);  // 0055F456 push eax
    CallAt(c, R32(0x922520u), 0x0055F45D);  // 0055F457 call [0x00922520]
    c.ecx = R32(0x921E04u);  // 0055F45D mov ecx, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 0055F463 add esp, 0x08
    W32(c.ecx + 0x934u, c.eax);  // 0055F466 mov [ecx+0x934], eax
    c.edx = R32(0x921E04u);  // 0055F46C mov edx, [0x00921E04]
    Push(c, 0x7F6000u);  // 0055F472 push 0x7F6000
    Push(c, c.ecx);  // 0055F477 push ecx
    c.ecx = R32(c.edx + 0x934u);  // 0055F478 mov ecx, [edx+0x934]
    c.eax = c.esp;  // 0055F47E mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 0055F480 mov [esp+0x30], esp
    W32(c.eax, c.ecx);  // 0055F484 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x0055F48B);  // 0055F486 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 0055F48B add esp, 0x08
    Push(c, 0x82DDA8u);  // 0055F48E push 0x82DDA8
    c.ecx = c.esp + 0x20u;  // 0055F493 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0055F49C);  // 0055F497 call 0x0011EB50
    Push(c, 0x804448u);  // 0055F49C push 0x804448
    c.ecx = c.esp + 0x1Cu;  // 0055F4A1 lea ecx, [esp+0x1C]
    W32(c.esp + 0x78u, 0x4u);  // 0055F4A5 mov dword ptr [esp+0x78], 0x04
    CallAt(c, 0x0011EB50, 0x0055F4B2);  // 0055F4AD call 0x0011EB50
    Push(c, c.ebx);  // 0055F4B2 push ebx
    Push(c, c.ebx);  // 0055F4B3 push ebx
    c.edx = c.esp + 0x24u;  // 0055F4B4 lea edx, [esp+0x24]
    Push(c, c.edx);  // 0055F4B8 push edx
    c.eax = c.esp + 0x24u;  // 0055F4B9 lea eax, [esp+0x24]
    W8(c.esp + 0x80u, uint8_t(0x5u));  // 0055F4BD mov byte ptr [esp+0x80], 0x05
    Push(c, c.eax);  // 0055F4C5 push eax
    CallAt(c, R32(0x9221CCu), 0x0055F4CC);  // 0055F4C6 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0055F4CC add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x14u, c.eax);  // 0055F4D1 mov [esp+0x14], eax
    if (ua == ub) {  // 0055F4D5 jnz 0x0055F4DB
        W32(c.esp + 0x14u, c.ebx);  // 0055F4D7 mov [esp+0x14], ebx
    }
    c.ecx = c.esp + 0x18u;  // 0055F4DB lea ecx, [esp+0x18]
    W8(c.esp + 0x74u, uint8_t(0x4u));  // 0055F4DF mov byte ptr [esp+0x74], 0x04
    CallAt(c, 0x0011D640, 0x0055F4E9);  // 0055F4E4 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 0055F4E9 lea ecx, [esp+0x1C]
    W32(c.esp + 0x74u, c.esi);  // 0055F4ED mov [esp+0x74], esi
    CallAt(c, 0x0011D640, 0x0055F4F6);  // 0055F4F1 call 0x0011D640
    c.ecx = R32(0x921E04u);  // 0055F4F6 mov ecx, [0x00921E04]
    c.eax = R32(c.ecx + 0x934u);  // 0055F4FC mov eax, [ecx+0x934]
    c.edx = c.esp + 0x14u;  // 0055F502 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0055F506 push edx
    Push(c, c.eax);  // 0055F507 push eax
    CallAt(c, R32(0x922688u), 0x0055F50E);  // 0055F508 call [0x00922688]
    c.eax = R32(c.esp + 0x1Cu);  // 0055F50E mov eax, [esp+0x1C]
    Push(c, c.eax);  // 0055F512 push eax
    c.ecx = c.esp + 0x60u;  // 0055F513 lea ecx, [esp+0x60]
    Push(c, c.ecx);  // 0055F517 push ecx
    CallAt(c, R32(0x922AC0u), 0x0055F51E);  // 0055F518 call [0x00922AC0]
    c.edx = R32(c.eax);  // 0055F51E mov edx, [eax]
    W32(c.esp + 0x4Cu, c.edx);  // 0055F520 mov [esp+0x4C], edx
    c.ecx = R32(c.eax + 0x4u);  // 0055F524 mov ecx, [eax+0x04]
    W32(c.esp + 0x50u, c.ecx);  // 0055F527 mov [esp+0x50], ecx
    c.edx = R32(c.eax + 0x8u);  // 0055F52B mov edx, [eax+0x08]
    c.eax = R32(c.esp + 0x24u);  // 0055F52E mov eax, [esp+0x24]
    Push(c, c.eax);  // 0055F532 push eax
    c.ecx = c.esp + 0x5Cu;  // 0055F533 lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 0055F537 push ecx
    W32(c.esp + 0x5Cu, c.edx);  // 0055F538 mov [esp+0x5C], edx
    CallAt(c, R32(0x922AB8u), 0x0055F542);  // 0055F53C call [0x00922AB8]
    c.edx = R32(c.eax);  // 0055F542 mov edx, [eax]
    W32(c.esp + 0x48u, c.edx);  // 0055F544 mov [esp+0x48], edx
    c.ecx = R32(c.eax + 0x4u);  // 0055F548 mov ecx, [eax+0x04]
    W32(c.esp + 0x4Cu, c.ecx);  // 0055F54B mov [esp+0x4C], ecx
    c.edx = R32(c.eax + 0x8u);  // 0055F54F mov edx, [eax+0x08]
    c.eax = R32(0x921E04u);  // 0055F552 mov eax, [0x00921E04]
    Push(c, 0x1u);  // 0055F557 push 0x01
    W32(c.esp + 0x54u, c.edx);  // 0055F559 mov [esp+0x54], edx
    c.eax = R32(c.eax + 0x934u);  // 0055F55D mov eax, [eax+0x934]
    c.ecx = c.esp + 0x58u;  // 0055F563 lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 0055F567 push ecx
    c.edx = c.esp + 0x50u;  // 0055F568 lea edx, [esp+0x50]
    Push(c, c.edx);  // 0055F56C push edx
    Push(c, c.eax);  // 0055F56D push eax
    CallAt(c, R32(0x9226F8u), 0x0055F574);  // 0055F56E call [0x009226F8]
    c.esp = c.esp + 0x28u;  // 0055F574 add esp, 0x28
    Push(c, 0x82DDA8u);  // 0055F577 push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 0055F57C lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0055F585);  // 0055F580 call 0x0011EB50
    Push(c, 0x803920u);  // 0055F585 push 0x803920
    c.ecx = c.esp + 0x20u;  // 0055F58A lea ecx, [esp+0x20]
    W32(c.esp + 0x78u, 0x6u);  // 0055F58E mov dword ptr [esp+0x78], 0x06
    CallAt(c, 0x0011EB50, 0x0055F59B);  // 0055F596 call 0x0011EB50
    Push(c, c.ebx);  // 0055F59B push ebx
    Push(c, c.ebx);  // 0055F59C push ebx
    c.eax = c.esp + 0x20u;  // 0055F59D lea eax, [esp+0x20]
    Push(c, c.eax);  // 0055F5A1 push eax
    c.ecx = c.esp + 0x28u;  // 0055F5A2 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0055F5A6 push ecx
    W8(c.esp + 0x84u, uint8_t(0x7u));  // 0055F5A7 mov byte ptr [esp+0x84], 0x07
    CallAt(c, R32(0x9221CCu), 0x0055F5B5);  // 0055F5AF call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0055F5B5 add esp, 0x10
    if (c.eax == c.esi) c.eax = c.ebx;  // 0055F5BA cmovz eax, ebx (flags of 0055F5B8 cmp eax, esi)
    c.ecx = c.esp + 0x1Cu;  // 0055F5BD lea ecx, [esp+0x1C]
    W32(c.esp + 0x14u, c.eax);  // 0055F5C1 mov [esp+0x14], eax
    W8(c.esp + 0x74u, uint8_t(0x6u));  // 0055F5C5 mov byte ptr [esp+0x74], 0x06
    CallAt(c, 0x0011D640, 0x0055F5CF);  // 0055F5CA call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 0055F5CF lea ecx, [esp+0x18]
    W32(c.esp + 0x74u, c.esi);  // 0055F5D3 mov [esp+0x74], esi
    CallAt(c, 0x0011D640, 0x0055F5DC);  // 0055F5D7 call 0x0011D640
    c.edx = R32(0x921E04u);  // 0055F5DC mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x860u);  // 0055F5E2 mov eax, [edx+0x860]
    c.ecx = c.esp + 0x14u;  // 0055F5E8 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0055F5EC push ecx
    Push(c, c.eax);  // 0055F5ED push eax
    CallAt(c, R32(0x922688u), 0x0055F5F4);  // 0055F5EE call [0x00922688]
    c.edx = R32(c.esp + 0x1Cu);  // 0055F5F4 mov edx, [esp+0x1C]
    Push(c, c.edx);  // 0055F5F8 push edx
    c.eax = c.esp + 0x60u;  // 0055F5F9 lea eax, [esp+0x60]
    Push(c, c.eax);  // 0055F5FD push eax
    CallAt(c, R32(0x922AC0u), 0x0055F604);  // 0055F5FE call [0x00922AC0]
    c.ecx = R32(c.eax);  // 0055F604 mov ecx, [eax]
    W32(c.esp + 0x4Cu, c.ecx);  // 0055F606 mov [esp+0x4C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0055F60A mov edx, [eax+0x04]
    c.ecx = R32(c.esp + 0x24u);  // 0055F60D mov ecx, [esp+0x24]
    W32(c.esp + 0x50u, c.edx);  // 0055F611 mov [esp+0x50], edx
    c.eax = R32(c.eax + 0x8u);  // 0055F615 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 0055F618 push ecx
    c.edx = c.esp + 0x5Cu;  // 0055F619 lea edx, [esp+0x5C]
    Push(c, c.edx);  // 0055F61D push edx
    W32(c.esp + 0x5Cu, c.eax);  // 0055F61E mov [esp+0x5C], eax
    CallAt(c, R32(0x922AB8u), 0x0055F628);  // 0055F622 call [0x00922AB8]
    c.ecx = R32(c.eax);  // 0055F628 mov ecx, [eax]
    W32(c.esp + 0x48u, c.ecx);  // 0055F62A mov [esp+0x48], ecx
    c.edx = R32(c.eax + 0x4u);  // 0055F62E mov edx, [eax+0x04]
    c.ecx = R32(0x921E04u);  // 0055F631 mov ecx, [0x00921E04]
    W32(c.esp + 0x4Cu, c.edx);  // 0055F637 mov [esp+0x4C], edx
    c.eax = R32(c.eax + 0x8u);  // 0055F63B mov eax, [eax+0x08]
    Push(c, 0x1u);  // 0055F63E push 0x01
    W32(c.esp + 0x54u, c.eax);  // 0055F640 mov [esp+0x54], eax
    c.eax = R32(c.ecx + 0x860u);  // 0055F644 mov eax, [ecx+0x860]
    c.edx = c.esp + 0x58u;  // 0055F64A lea edx, [esp+0x58]
    Push(c, c.edx);  // 0055F64E push edx
    c.ecx = c.esp + 0x50u;  // 0055F64F lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 0055F653 push ecx
    Push(c, c.eax);  // 0055F654 push eax
    CallAt(c, R32(0x9226F8u), 0x0055F65B);  // 0055F655 call [0x009226F8]
    c.esp = c.esp + 0x28u;  // 0055F65B add esp, 0x28
    Push(c, 0x82DDA8u);  // 0055F65E push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 0055F663 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0055F66C);  // 0055F667 call 0x0011EB50
    Push(c, 0x80394Cu);  // 0055F66C push 0x80394C
    c.ecx = c.esp + 0x20u;  // 0055F671 lea ecx, [esp+0x20]
    W32(c.esp + 0x78u, 0x8u);  // 0055F675 mov dword ptr [esp+0x78], 0x08
    CallAt(c, 0x0011EB50, 0x0055F682);  // 0055F67D call 0x0011EB50
    Push(c, c.ebx);  // 0055F682 push ebx
    Push(c, c.ebx);  // 0055F683 push ebx
    c.edx = c.esp + 0x20u;  // 0055F684 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0055F688 push edx
    c.eax = c.esp + 0x28u;  // 0055F689 lea eax, [esp+0x28]
    Push(c, c.eax);  // 0055F68D push eax
    W8(c.esp + 0x84u, uint8_t(0x9u));  // 0055F68E mov byte ptr [esp+0x84], 0x09
    CallAt(c, R32(0x9221CCu), 0x0055F69C);  // 0055F696 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0055F69C add esp, 0x10
    if (c.eax == c.esi) c.eax = c.ebx;  // 0055F6A1 cmovz eax, ebx (flags of 0055F69F cmp eax, esi)
    c.ecx = c.esp + 0x1Cu;  // 0055F6A4 lea ecx, [esp+0x1C]
    W32(c.esp + 0x14u, c.eax);  // 0055F6A8 mov [esp+0x14], eax
    W8(c.esp + 0x74u, uint8_t(0x8u));  // 0055F6AC mov byte ptr [esp+0x74], 0x08
    CallAt(c, 0x0011D640, 0x0055F6B6);  // 0055F6B1 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 0055F6B6 lea ecx, [esp+0x18]
    W32(c.esp + 0x74u, c.esi);  // 0055F6BA mov [esp+0x74], esi
    CallAt(c, 0x0011D640, 0x0055F6C3);  // 0055F6BE call 0x0011D640
    c.ecx = R32(0x921E04u);  // 0055F6C3 mov ecx, [0x00921E04]
    c.eax = R32(c.ecx + 0x848u);  // 0055F6C9 mov eax, [ecx+0x848]
    c.edx = c.esp + 0x14u;  // 0055F6CF lea edx, [esp+0x14]
    Push(c, c.edx);  // 0055F6D3 push edx
    Push(c, c.eax);  // 0055F6D4 push eax
    CallAt(c, R32(0x922688u), 0x0055F6DB);  // 0055F6D5 call [0x00922688]
    c.eax = R32(c.esp + 0x1Cu);  // 0055F6DB mov eax, [esp+0x1C]
    Push(c, c.eax);  // 0055F6DF push eax
    c.ecx = c.esp + 0x60u;  // 0055F6E0 lea ecx, [esp+0x60]
    Push(c, c.ecx);  // 0055F6E4 push ecx
    CallAt(c, R32(0x922AC0u), 0x0055F6EB);  // 0055F6E5 call [0x00922AC0]
    c.edx = R32(c.eax);  // 0055F6EB mov edx, [eax]
    W32(c.esp + 0x4Cu, c.edx);  // 0055F6ED mov [esp+0x4C], edx
    c.ecx = R32(c.eax + 0x4u);  // 0055F6F1 mov ecx, [eax+0x04]
    W32(c.esp + 0x50u, c.ecx);  // 0055F6F4 mov [esp+0x50], ecx
    c.edx = R32(c.eax + 0x8u);  // 0055F6F8 mov edx, [eax+0x08]
    c.eax = R32(c.esp + 0x24u);  // 0055F6FB mov eax, [esp+0x24]
    Push(c, c.eax);  // 0055F6FF push eax
    c.ecx = c.esp + 0x5Cu;  // 0055F700 lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 0055F704 push ecx
    W32(c.esp + 0x5Cu, c.edx);  // 0055F705 mov [esp+0x5C], edx
    CallAt(c, R32(0x922AB8u), 0x0055F70F);  // 0055F709 call [0x00922AB8]
    c.edx = R32(c.eax);  // 0055F70F mov edx, [eax]
    W32(c.esp + 0x48u, c.edx);  // 0055F711 mov [esp+0x48], edx
    c.ecx = R32(c.eax + 0x4u);  // 0055F715 mov ecx, [eax+0x04]
    W32(c.esp + 0x4Cu, c.ecx);  // 0055F718 mov [esp+0x4C], ecx
    c.edx = R32(c.eax + 0x8u);  // 0055F71C mov edx, [eax+0x08]
    c.eax = R32(0x921E04u);  // 0055F71F mov eax, [0x00921E04]
    Push(c, 0x1u);  // 0055F724 push 0x01
    W32(c.esp + 0x54u, c.edx);  // 0055F726 mov [esp+0x54], edx
    c.eax = R32(c.eax + 0x848u);  // 0055F72A mov eax, [eax+0x848]
    c.ecx = c.esp + 0x58u;  // 0055F730 lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 0055F734 push ecx
    c.edx = c.esp + 0x50u;  // 0055F735 lea edx, [esp+0x50]
    Push(c, c.edx);  // 0055F739 push edx
    Push(c, c.eax);  // 0055F73A push eax
    CallAt(c, R32(0x9226F8u), 0x0055F741);  // 0055F73B call [0x009226F8]
    c.esp = c.esp + 0x28u;  // 0055F741 add esp, 0x28
    Push(c, 0x82DDA8u);  // 0055F744 push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 0055F749 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0055F752);  // 0055F74D call 0x0011EB50
    Push(c, 0x804D58u);  // 0055F752 push 0x804D58
    c.ecx = c.esp + 0x20u;  // 0055F757 lea ecx, [esp+0x20]
    W32(c.esp + 0x78u, 0xAu);  // 0055F75B mov dword ptr [esp+0x78], 0x0A
    CallAt(c, 0x0011EB50, 0x0055F768);  // 0055F763 call 0x0011EB50
    Push(c, c.ebx);  // 0055F768 push ebx
    Push(c, c.ebx);  // 0055F769 push ebx
    c.eax = c.esp + 0x20u;  // 0055F76A lea eax, [esp+0x20]
    Push(c, c.eax);  // 0055F76E push eax
    c.ecx = c.esp + 0x28u;  // 0055F76F lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0055F773 push ecx
    W8(c.esp + 0x84u, uint8_t(0xBu));  // 0055F774 mov byte ptr [esp+0x84], 0x0B
    CallAt(c, R32(0x9221CCu), 0x0055F782);  // 0055F77C call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0055F782 add esp, 0x10
    if (c.eax == c.esi) c.eax = c.ebx;  // 0055F787 cmovz eax, ebx (flags of 0055F785 cmp eax, esi)
    c.ecx = c.esp + 0x1Cu;  // 0055F78A lea ecx, [esp+0x1C]
    W32(c.esp + 0x14u, c.eax);  // 0055F78E mov [esp+0x14], eax
    W8(c.esp + 0x74u, uint8_t(0xAu));  // 0055F792 mov byte ptr [esp+0x74], 0x0A
    CallAt(c, 0x0011D640, 0x0055F79C);  // 0055F797 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 0055F79C lea ecx, [esp+0x18]
    W32(c.esp + 0x74u, c.esi);  // 0055F7A0 mov [esp+0x74], esi
    CallAt(c, 0x0011D640, 0x0055F7A9);  // 0055F7A4 call 0x0011D640
    c.edx = R32(0x921E04u);  // 0055F7A9 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x890u);  // 0055F7AF mov eax, [edx+0x890]
    c.ecx = c.esp + 0x14u;  // 0055F7B5 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0055F7B9 push ecx
    Push(c, c.eax);  // 0055F7BA push eax
    CallAt(c, R32(0x922688u), 0x0055F7C1);  // 0055F7BB call [0x00922688]
    c.edx = R32(c.esp + 0x1Cu);  // 0055F7C1 mov edx, [esp+0x1C]
    Push(c, c.edx);  // 0055F7C5 push edx
    c.eax = c.esp + 0x60u;  // 0055F7C6 lea eax, [esp+0x60]
    Push(c, c.eax);  // 0055F7CA push eax
    CallAt(c, R32(0x922AC0u), 0x0055F7D1);  // 0055F7CB call [0x00922AC0]
    c.ecx = R32(c.eax);  // 0055F7D1 mov ecx, [eax]
    W32(c.esp + 0x4Cu, c.ecx);  // 0055F7D3 mov [esp+0x4C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0055F7D7 mov edx, [eax+0x04]
    c.ecx = R32(c.esp + 0x24u);  // 0055F7DA mov ecx, [esp+0x24]
    W32(c.esp + 0x50u, c.edx);  // 0055F7DE mov [esp+0x50], edx
    c.eax = R32(c.eax + 0x8u);  // 0055F7E2 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 0055F7E5 push ecx
    c.edx = c.esp + 0x5Cu;  // 0055F7E6 lea edx, [esp+0x5C]
    Push(c, c.edx);  // 0055F7EA push edx
    W32(c.esp + 0x5Cu, c.eax);  // 0055F7EB mov [esp+0x5C], eax
    CallAt(c, R32(0x922AB8u), 0x0055F7F5);  // 0055F7EF call [0x00922AB8]
    c.ecx = R32(c.eax);  // 0055F7F5 mov ecx, [eax]
    W32(c.esp + 0x48u, c.ecx);  // 0055F7F7 mov [esp+0x48], ecx
    c.edx = R32(c.eax + 0x4u);  // 0055F7FB mov edx, [eax+0x04]
    c.ecx = R32(0x921E04u);  // 0055F7FE mov ecx, [0x00921E04]
    W32(c.esp + 0x4Cu, c.edx);  // 0055F804 mov [esp+0x4C], edx
    c.eax = R32(c.eax + 0x8u);  // 0055F808 mov eax, [eax+0x08]
    Push(c, 0x1u);  // 0055F80B push 0x01
    W32(c.esp + 0x54u, c.eax);  // 0055F80D mov [esp+0x54], eax
    c.eax = R32(c.ecx + 0x890u);  // 0055F811 mov eax, [ecx+0x890]
    c.edx = c.esp + 0x58u;  // 0055F817 lea edx, [esp+0x58]
    Push(c, c.edx);  // 0055F81B push edx
    c.ecx = c.esp + 0x50u;  // 0055F81C lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 0055F820 push ecx
    Push(c, c.eax);  // 0055F821 push eax
    CallAt(c, R32(0x9226F8u), 0x0055F828);  // 0055F822 call [0x009226F8]
    c.edx = R32(0x921E04u);  // 0055F828 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x848u);  // 0055F82E mov eax, [edx+0x848]
    Push(c, c.ebx);  // 0055F834 push ebx
    Push(c, c.eax);  // 0055F835 push eax
    CallAt(c, R32(0x92255Cu), 0x0055F83C);  // 0055F836 call [0x0092255C]
    c.eax = R32(0x921E04u);  // 0055F83C mov eax, [0x00921E04]
    c.eax = R32(c.eax + 0x860u);  // 0055F841 mov eax, [eax+0x860]
    Push(c, c.ebx);  // 0055F847 push ebx
    Push(c, c.eax);  // 0055F848 push eax
    CallAt(c, R32(0x92255Cu), 0x0055F84F);  // 0055F849 call [0x0092255C]
    c.ecx = R32(0x921E04u);  // 0055F84F mov ecx, [0x00921E04]
    c.eax = R32(c.ecx + 0x890u);  // 0055F855 mov eax, [ecx+0x890]
    Push(c, c.ebx);  // 0055F85B push ebx
    Push(c, c.eax);  // 0055F85C push eax
    CallAt(c, R32(0x92255Cu), 0x0055F863);  // 0055F85D call [0x0092255C]
    c.edx = R32(0x921E04u);  // 0055F863 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x934u);  // 0055F869 mov eax, [edx+0x934]
    c.esp = c.esp + 0x40u;  // 0055F86F add esp, 0x40
    Push(c, c.ebx);  // 0055F872 push ebx
    Push(c, c.eax);  // 0055F873 push eax
    CallAt(c, R32(0x92255Cu), 0x0055F87A);  // 0055F874 call [0x0092255C]
    c.eax = R32(0x921E04u);  // 0055F87A mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x848u);  // 0055F87F mov ecx, [eax+0x848]
    Push(c, 0x2u);  // 0055F885 push 0x02
    Push(c, c.ecx);  // 0055F887 push ecx
    CallAt(c, R32(0x922CACu), 0x0055F88E);  // 0055F888 call [0x00922CAC]
    c.edx = R32(0x921E04u);  // 0055F88E mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x848u);  // 0055F894 mov eax, [edx+0x848]
    Push(c, 0x2u);  // 0055F89A push 0x02
    Push(c, c.eax);  // 0055F89C push eax
    CallAt(c, R32(0x922CA4u), 0x0055F8A3);  // 0055F89D call [0x00922CA4]
    c.ecx = R32(0x921E04u);  // 0055F8A3 mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x860u);  // 0055F8A9 mov edx, [ecx+0x860]
    Push(c, 0x1u);  // 0055F8AF push 0x01
    Push(c, c.edx);  // 0055F8B1 push edx
    CallAt(c, R32(0x922CACu), 0x0055F8B8);  // 0055F8B2 call [0x00922CAC]
    c.eax = R32(0x921E04u);  // 0055F8B8 mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x860u);  // 0055F8BD mov ecx, [eax+0x860]
    Push(c, 0x1u);  // 0055F8C3 push 0x01
    Push(c, c.ecx);  // 0055F8C5 push ecx
    CallAt(c, R32(0x922CA4u), 0x0055F8CC);  // 0055F8C6 call [0x00922CA4]
    c.edx = R32(0x921E04u);  // 0055F8CC mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x890u);  // 0055F8D2 mov eax, [edx+0x890]
    Push(c, c.ebx);  // 0055F8D8 push ebx
    Push(c, c.eax);  // 0055F8D9 push eax
    CallAt(c, R32(0x922CACu), 0x0055F8E0);  // 0055F8DA call [0x00922CAC]
    c.ecx = R32(0x921E04u);  // 0055F8E0 mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x890u);  // 0055F8E6 mov edx, [ecx+0x890]
    Push(c, c.esi);  // 0055F8EC push esi
    Push(c, c.edx);  // 0055F8ED push edx
    CallAt(c, R32(0x922CA4u), 0x0055F8F4);  // 0055F8EE call [0x00922CA4]
    c.eax = R32(0x921E04u);  // 0055F8F4 mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x934u);  // 0055F8F9 mov ecx, [eax+0x934]
    Push(c, c.ebx);  // 0055F8FF push ebx
    Push(c, c.ecx);  // 0055F900 push ecx
    CallAt(c, R32(0x922CACu), 0x0055F907);  // 0055F901 call [0x00922CAC]
    c.edx = R32(0x921E04u);  // 0055F907 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x934u);  // 0055F90D mov eax, [edx+0x934]
    c.esp = c.esp + 0x40u;  // 0055F913 add esp, 0x40
    Push(c, 0xFFFFFFFEu);  // 0055F916 push 0xFFFFFFFE
    Push(c, c.eax);  // 0055F918 push eax
    CallAt(c, R32(0x922CA4u), 0x0055F91F);  // 0055F919 call [0x00922CA4]
    c.ecx = R32(0x921E04u);  // 0055F91F mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x860u);  // 0055F925 mov edx, [ecx+0x860]
    Push(c, c.ebx);  // 0055F92B push ebx
    Push(c, c.edx);  // 0055F92C push edx
    CallAt(c, R32(0x922D24u), 0x0055F933);  // 0055F92D call [0x00922D24]
    c.eax = R32(0x921E04u);  // 0055F933 mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x848u);  // 0055F938 mov ecx, [eax+0x848]
    Push(c, c.ebx);  // 0055F93E push ebx
    Push(c, c.ecx);  // 0055F93F push ecx
    CallAt(c, R32(0x922D24u), 0x0055F946);  // 0055F940 call [0x00922D24]
    c.edx = R32(0x921E04u);  // 0055F946 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x890u);  // 0055F94C mov eax, [edx+0x890]
    Push(c, c.ebx);  // 0055F952 push ebx
    Push(c, c.eax);  // 0055F953 push eax
    CallAt(c, R32(0x922D24u), 0x0055F95A);  // 0055F954 call [0x00922D24]
    c.ecx = R32(0x921E04u);  // 0055F95A mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x934u);  // 0055F960 mov edx, [ecx+0x934]
    Push(c, c.ebx);  // 0055F966 push ebx
    Push(c, c.edx);  // 0055F967 push edx
    CallAt(c, R32(0x922D24u), 0x0055F96E);  // 0055F968 call [0x00922D24]
    c.eax = R32(0x921E04u);  // 0055F96E mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x860u);  // 0055F973 mov ecx, [eax+0x860]
    Push(c, c.ebx);  // 0055F979 push ebx
    Push(c, c.ecx);  // 0055F97A push ecx
    CallAt(c, R32(0x922D14u), 0x0055F981);  // 0055F97B call [0x00922D14]
    c.edx = R32(0x921E04u);  // 0055F981 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x860u);  // 0055F987 mov eax, [edx+0x860]
    Push(c, c.ebx);  // 0055F98D push ebx
    Push(c, c.eax);  // 0055F98E push eax
    CallAt(c, R32(0x922E0Cu), 0x0055F995);  // 0055F98F call [0x00922E0C]
    c.ecx = R32(0x921E04u);  // 0055F995 mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x848u);  // 0055F99B mov edx, [ecx+0x848]
    Push(c, c.ebx);  // 0055F9A1 push ebx
    Push(c, c.edx);  // 0055F9A2 push edx
    CallAt(c, R32(0x922D14u), 0x0055F9A9);  // 0055F9A3 call [0x00922D14]
    c.eax = R32(0x921E04u);  // 0055F9A9 mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x848u);  // 0055F9AE mov ecx, [eax+0x848]
    c.esp = c.esp + 0x40u;  // 0055F9B4 add esp, 0x40
    Push(c, c.ebx);  // 0055F9B7 push ebx
    Push(c, c.ecx);  // 0055F9B8 push ecx
    CallAt(c, R32(0x922E0Cu), 0x0055F9BF);  // 0055F9B9 call [0x00922E0C]
    c.edx = R32(0x921E04u);  // 0055F9BF mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x890u);  // 0055F9C5 mov eax, [edx+0x890]
    Push(c, 0xC1165808u);  // 0055F9CB push 0xC1165808
    Push(c, 0xC1165808u);  // 0055F9D0 push 0xC1165808
    Push(c, 0xC1165808u);  // 0055F9D5 push 0xC1165808
    Push(c, c.eax);  // 0055F9DA push eax
    CallAt(c, R32(0x922710u), 0x0055F9E1);  // 0055F9DB call [0x00922710]
    c.eax = R32(0x921E04u);  // 0055F9E1 mov eax, [0x00921E04]
    c.eax = R32(c.eax + 0x934u);  // 0055F9E6 mov eax, [eax+0x934]
    Push(c, 0xC1165808u);  // 0055F9EC push 0xC1165808
    Push(c, 0xC1165808u);  // 0055F9F1 push 0xC1165808
    Push(c, 0xC1165808u);  // 0055F9F6 push 0xC1165808
    Push(c, c.eax);  // 0055F9FB push eax
    CallAt(c, R32(0x922710u), 0x0055FA02);  // 0055F9FC call [0x00922710]
    c.eax = R32(0x921E04u);  // 0055FA02 mov eax, [0x00921E04]
    c.esp = c.esp + 0x28u;  // 0055FA07 add esp, 0x28
    if (c.eax != c.ebx) {  // 0055FA0C jz 0x0055FA13
        c.eax = c.eax + 0x4u;  // 0055FA0E add eax, 0x04
        goto loc_0055FA15;  // 0055FA11 jmp 0x0055FA15
    }
    c.eax = 0u;  // 0055FA13 xor eax, eax
loc_0055FA15:
    c.eax = R32(c.eax);  // 0055FA15 mov eax, [eax]
    Push(c, 0x5BD86D7Cu);  // 0055FA17 push 0x5BD86D7C
    Push(c, c.eax);  // 0055FA1C push eax
    CallAt(c, R32(0x9221A4u), 0x0055FA23);  // 0055FA1D call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 0055FA23 add esp, 0x08
    Push(c, 0x804C08u);  // 0055FA26 push 0x804C08
    c.ecx = c.esp + 0x20u;  // 0055FA2B lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0055FA34);  // 0055FA2F call 0x0011EB50
    Push(c, c.ecx);  // 0055FA34 push ecx
    W32(c.esp + 0x2Cu, c.esp);  // 0055FA35 mov [esp+0x2C], esp
    c.edi = c.esp;  // 0055FA39 mov edi, esp
    Push(c, c.ebx);  // 0055FA3B push ebx
    Push(c, c.ebx);  // 0055FA3C push ebx
    Push(c, c.ebx);  // 0055FA3D push ebx
    c.ecx = c.esp + 0x2Cu;  // 0055FA3E lea ecx, [esp+0x2C]
    Push(c, 0xD786B4Cu);  // 0055FA42 push 0xD786B4C
    Push(c, c.ecx);  // 0055FA47 push ecx
    W32(c.esp + 0x8Cu, 0xCu);  // 0055FA48 mov dword ptr [esp+0x8C], 0x0C
    CallAt(c, R32(0x9221C4u), 0x0055FA59);  // 0055FA53 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0055FA59 add esp, 0x14
    W32(c.edi, c.eax);  // 0055FA5C mov [edi], eax
    CallAt(c, 0x0019B830, 0x0055FA63);  // 0055FA5E call 0x0019B830
    c.esp = c.esp + 0x4u;  // 0055FA63 add esp, 0x04
    c.ecx = c.esp + 0x1Cu;  // 0055FA66 lea ecx, [esp+0x1C]
    W32(c.esp + 0x74u, c.esi);  // 0055FA6A mov [esp+0x74], esi
    CallAt(c, 0x0011D640, 0x0055FA73);  // 0055FA6E call 0x0011D640
    Push(c, 0x804CE0u);  // 0055FA73 push 0x804CE0
    c.ecx = c.esp + 0x20u;  // 0055FA78 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0055FA81);  // 0055FA7C call 0x0011EB50
    Push(c, c.ecx);  // 0055FA81 push ecx
    W32(c.esp + 0x2Cu, c.esp);  // 0055FA82 mov [esp+0x2C], esp
    c.edi = c.esp;  // 0055FA86 mov edi, esp
    Push(c, c.ebx);  // 0055FA88 push ebx
    Push(c, c.ebx);  // 0055FA89 push ebx
    Push(c, c.ebx);  // 0055FA8A push ebx
    c.edx = c.esp + 0x2Cu;  // 0055FA8B lea edx, [esp+0x2C]
    Push(c, 0xD786B4Cu);  // 0055FA8F push 0xD786B4C
    Push(c, c.edx);  // 0055FA94 push edx
    W32(c.esp + 0x8Cu, 0xDu);  // 0055FA95 mov dword ptr [esp+0x8C], 0x0D
    CallAt(c, R32(0x9221C4u), 0x0055FAA6);  // 0055FAA0 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0055FAA6 add esp, 0x14
    W32(c.edi, c.eax);  // 0055FAA9 mov [edi], eax
    CallAt(c, 0x0019B830, 0x0055FAB0);  // 0055FAAB call 0x0019B830
    c.esp = c.esp + 0x4u;  // 0055FAB0 add esp, 0x04
    c.ecx = c.esp + 0x1Cu;  // 0055FAB3 lea ecx, [esp+0x1C]
    W32(c.esp + 0x74u, c.esi);  // 0055FAB7 mov [esp+0x74], esi
    CallAt(c, 0x0011D640, 0x0055FAC0);  // 0055FABB call 0x0011D640
    Push(c, 0x80279Cu);  // 0055FAC0 push 0x80279C
    c.ecx = c.esp + 0x20u;  // 0055FAC5 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0055FACE);  // 0055FAC9 call 0x0011EB50
    Push(c, c.ecx);  // 0055FACE push ecx
    W32(c.esp + 0x2Cu, c.esp);  // 0055FACF mov [esp+0x2C], esp
    c.edi = c.esp;  // 0055FAD3 mov edi, esp
    Push(c, c.ebx);  // 0055FAD5 push ebx
    Push(c, c.ebx);  // 0055FAD6 push ebx
    Push(c, c.ebx);  // 0055FAD7 push ebx
    c.eax = c.esp + 0x2Cu;  // 0055FAD8 lea eax, [esp+0x2C]
    Push(c, 0xD786B4Cu);  // 0055FADC push 0xD786B4C
    Push(c, c.eax);  // 0055FAE1 push eax
    W32(c.esp + 0x8Cu, 0xEu);  // 0055FAE2 mov dword ptr [esp+0x8C], 0x0E
    CallAt(c, R32(0x9221C4u), 0x0055FAF3);  // 0055FAED call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0055FAF3 add esp, 0x14
    W32(c.edi, c.eax);  // 0055FAF6 mov [edi], eax
    CallAt(c, 0x0019B830, 0x0055FAFD);  // 0055FAF8 call 0x0019B830
    c.esp = c.esp + 0x4u;  // 0055FAFD add esp, 0x04
    c.ecx = c.esp + 0x1Cu;  // 0055FB00 lea ecx, [esp+0x1C]
    W32(c.esp + 0x74u, c.esi);  // 0055FB04 mov [esp+0x74], esi
    CallAt(c, 0x0011D640, 0x0055FB0D);  // 0055FB08 call 0x0011D640
    Push(c, 0x804C38u);  // 0055FB0D push 0x804C38
    c.ecx = c.esp + 0x20u;  // 0055FB12 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0055FB1B);  // 0055FB16 call 0x0011EB50
    Push(c, c.ecx);  // 0055FB1B push ecx
    W32(c.esp + 0x2Cu, c.esp);  // 0055FB1C mov [esp+0x2C], esp
    c.edi = c.esp;  // 0055FB20 mov edi, esp
    Push(c, c.ebx);  // 0055FB22 push ebx
    W32(c.esp + 0x7Cu, 0xFu);  // 0055FB23 mov dword ptr [esp+0x7C], 0x0F
    Push(c, c.ebx);  // 0055FB2B push ebx
    Push(c, c.ebx);  // 0055FB2C push ebx
    c.ecx = c.esp + 0x2Cu;  // 0055FB2D lea ecx, [esp+0x2C]
    Push(c, 0xD786B4Cu);  // 0055FB31 push 0xD786B4C
    Push(c, c.ecx);  // 0055FB36 push ecx
    CallAt(c, R32(0x9221C4u), 0x0055FB3D);  // 0055FB37 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0055FB3D add esp, 0x14
    W32(c.edi, c.eax);  // 0055FB40 mov [edi], eax
    CallAt(c, 0x0019B830, 0x0055FB47);  // 0055FB42 call 0x0019B830
    c.esp = c.esp + 0x4u;  // 0055FB47 add esp, 0x04
    c.ecx = c.esp + 0x1Cu;  // 0055FB4A lea ecx, [esp+0x1C]
    W32(c.esp + 0x74u, c.esi);  // 0055FB4E mov [esp+0x74], esi
    CallAt(c, 0x0011D640, 0x0055FB57);  // 0055FB52 call 0x0011D640
    Push(c, 0x804FACu);  // 0055FB57 push 0x804FAC
    c.ecx = c.esp + 0x20u;  // 0055FB5C lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0055FB65);  // 0055FB60 call 0x0011EB50
    c.edx = c.esp + 0x1Cu;  // 0055FB65 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0055FB69 push edx
    W32(c.esp + 0x78u, 0x10u);  // 0055FB6A mov dword ptr [esp+0x78], 0x10
    CallAt(c, R32(0x922494u), 0x0055FB78);  // 0055FB72 call [0x00922494]
    c.ecx = R32(0x921E04u);  // 0055FB78 mov ecx, [0x00921E04]
    W32(c.ecx + 0x94Cu, c.eax);  // 0055FB7E mov [ecx+0x94C], eax
    c.esp = c.esp + 0x4u;  // 0055FB84 add esp, 0x04
    c.ecx = c.esp + 0x1Cu;  // 0055FB87 lea ecx, [esp+0x1C]
    W32(c.esp + 0x74u, c.esi);  // 0055FB8B mov [esp+0x74], esi
    CallAt(c, 0x0011D640, 0x0055FB94);  // 0055FB8F call 0x0011D640
    c.edx = R32(0x921E04u);  // 0055FB94 mov edx, [0x00921E04]
    c.edi = R32(c.edx + 0x94Cu);  // 0055FB9A mov edi, [edx+0x94C]
    Push(c, c.ebx);  // 0055FBA0 push ebx
    Push(c, c.edi);  // 0055FBA1 push edi
    CallAt(c, R32(0x9224A4u), 0x0055FBA8);  // 0055FBA2 call [0x009224A4]
    Push(c, c.edi);  // 0055FBA8 push edi
    CallAt(c, 0x0011E780, 0x0055FBAE);  // 0055FBA9 call 0x0011E780
    c.esp = c.esp + 0xCu;  // 0055FBAE add esp, 0x0C
    Push(c, 0x803E1Cu);  // 0055FBB1 push 0x803E1C
    c.ecx = c.esp + 0x20u;  // 0055FBB6 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0055FBBF);  // 0055FBBA call 0x0011EB50
    Push(c, c.ebx);  // 0055FBBF push ebx
    Push(c, c.ebx);  // 0055FBC0 push ebx
    Push(c, c.ebx);  // 0055FBC1 push ebx
    c.eax = c.esp + 0x28u;  // 0055FBC2 lea eax, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 0055FBC6 push 0xD786B4C
    Push(c, c.eax);  // 0055FBCB push eax
    W32(c.esp + 0x88u, 0x11u);  // 0055FBCC mov dword ptr [esp+0x88], 0x11
    CallAt(c, R32(0x9221C4u), 0x0055FBDD);  // 0055FBD7 call [0x009221C4]
    c.ecx = R32(0x921E04u);  // 0055FBDD mov ecx, [0x00921E04]
    W32(c.ecx + 0x994u, c.eax);  // 0055FBE3 mov [ecx+0x994], eax
    c.esp = c.esp + 0x14u;  // 0055FBE9 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 0055FBEC lea ecx, [esp+0x1C]
    W32(c.esp + 0x74u, c.esi);  // 0055FBF0 mov [esp+0x74], esi
    CallAt(c, 0x0011D640, 0x0055FBF9);  // 0055FBF4 call 0x0011D640
    c.edx = R32(0x921E04u);  // 0055FBF9 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x994u);  // 0055FBFF mov eax, [edx+0x994]
    Push(c, c.ebx);  // 0055FC05 push ebx
    Push(c, c.eax);  // 0055FC06 push eax
    CallAt(c, R32(0x922520u), 0x0055FC0D);  // 0055FC07 call [0x00922520]
    c.ecx = R32(0x921E04u);  // 0055FC0D mov ecx, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 0055FC13 add esp, 0x08
    W32(c.ecx + 0x994u, c.eax);  // 0055FC16 mov [ecx+0x994], eax
    c.edx = R32(0x921E04u);  // 0055FC1C mov edx, [0x00921E04]
    Push(c, 0x7F6000u);  // 0055FC22 push 0x7F6000
    Push(c, c.ecx);  // 0055FC27 push ecx
    c.ecx = R32(c.edx + 0x994u);  // 0055FC28 mov ecx, [edx+0x994]
    c.eax = c.esp;  // 0055FC2E mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 0055FC30 mov [esp+0x30], esp
    W32(c.eax, c.ecx);  // 0055FC34 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x0055FC3B);  // 0055FC36 call 0x0011E750
    c.edx = R32(0x921E04u);  // 0055FC3B mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x994u);  // 0055FC41 mov eax, [edx+0x994]
    Push(c, c.ebx);  // 0055FC47 push ebx
    Push(c, c.eax);  // 0055FC48 push eax
    CallAt(c, R32(0x92254Cu), 0x0055FC4F);  // 0055FC49 call [0x0092254C]
    c.eax = R32(0x921E04u);  // 0055FC4F mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x994u);  // 0055FC54 mov ecx, [eax+0x994]
    Push(c, c.ecx);  // 0055FC5A push ecx
    CallAt(c, R32(0x922B90u), 0x0055FC61);  // 0055FC5B call [0x00922B90]
    LoadSS(c, 0, R32(0x83EB20u));  // 0055FC61 movss xmm0, dword ptr [0x0083EB20]
    c.edx = R32(0x921E04u);  // 0055FC69 mov edx, [0x00921E04]
    c.ebp = c.eax;  // 0055FC6F mov ebp, eax
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0055FC71 movss [esp+0x30], xmm0
    c.edi = R32(c.edx + 0x994u);  // 0055FC77 mov edi, [edx+0x994]
    Push(c, 0x1Cu);  // 0055FC7D push 0x1C
    CallAt(c, R32(0x922928u), 0x0055FC85);  // 0055FC7F call [0x00922928]
    c.esp = c.esp + 0x18u;  // 0055FC85 add esp, 0x18
    if (c.eax != c.ebx) {  // 0055FC8A jz 0x0055FCB6
        c.ecx = R32(c.esp + 0x1Cu);  // 0055FC8C mov ecx, [esp+0x1C]
        W32(c.eax, 0x7F49F8u);  // 0055FC90 mov dword ptr [eax], 0x7F49F8
        W32(c.eax + 0x4u, 0x19BBF0u);  // 0055FC96 mov dword ptr [eax+0x04], 0x19BBF0
        W32(c.eax + 0x8u, c.edi);  // 0055FC9D mov [eax+0x08], edi
        W32(c.eax + 0xCu, 0x2710u);  // 0055FCA0 mov dword ptr [eax+0x0C], 0x2710
        W32(c.eax + 0x10u, c.ecx);  // 0055FCA7 mov [eax+0x10], ecx
        W32(c.eax + 0x14u, c.ebp);  // 0055FCAA mov [eax+0x14], ebp
        W32(c.eax + 0x18u, 0x1u);  // 0055FCAD mov dword ptr [eax+0x18], 0x01
        goto loc_0055FCB8;  // 0055FCB4 jmp 0x0055FCB8
    }
    c.eax = 0u;  // 0055FCB6 xor eax, eax
loc_0055FCB8:
    Push(c, c.ebx);  // 0055FCB8 push ebx
    Push(c, c.eax);  // 0055FCB9 push eax
    Push(c, c.edi);  // 0055FCBA push edi
    Push(c, c.ebx);  // 0055FCBB push ebx
    Push(c, c.ebx);  // 0055FCBC push ebx
    Push(c, c.ebx);  // 0055FCBD push ebx
    CallAt(c, R32(0x92216Cu), 0x0055FCC4);  // 0055FCBE call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0055FCC4 add esp, 0x18
    Push(c, 0x803E04u);  // 0055FCC7 push 0x803E04
    c.ecx = c.esp + 0x20u;  // 0055FCCC lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0055FCD5);  // 0055FCD0 call 0x0011EB50
    Push(c, c.ebx);  // 0055FCD5 push ebx
    Push(c, c.ebx);  // 0055FCD6 push ebx
    Push(c, c.ebx);  // 0055FCD7 push ebx
    c.edx = c.esp + 0x28u;  // 0055FCD8 lea edx, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 0055FCDC push 0xD786B4C
    Push(c, c.edx);  // 0055FCE1 push edx
    W32(c.esp + 0x88u, 0x12u);  // 0055FCE2 mov dword ptr [esp+0x88], 0x12
    CallAt(c, R32(0x9221C4u), 0x0055FCF3);  // 0055FCED call [0x009221C4]
    c.ecx = R32(0x921E04u);  // 0055FCF3 mov ecx, [0x00921E04]
    W32(c.ecx + 0x8BCu, c.eax);  // 0055FCF9 mov [ecx+0x8BC], eax
    c.esp = c.esp + 0x14u;  // 0055FCFF add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 0055FD02 lea ecx, [esp+0x1C]
    W32(c.esp + 0x74u, c.esi);  // 0055FD06 mov [esp+0x74], esi
    CallAt(c, 0x0011D640, 0x0055FD0F);  // 0055FD0A call 0x0011D640
    Push(c, c.ecx);  // 0055FD0F push ecx
    c.eax = c.esp;  // 0055FD10 mov eax, esp
    W8(c.eax, uint8_t((c.ebx & 0xFF)));  // 0055FD12 mov byte ptr [eax], bl
    c.edx = R32(0x921E04u);  // 0055FD14 mov edx, [0x00921E04]
    W32(c.esp + 0x2Cu, c.esp);  // 0055FD1A mov [esp+0x2C], esp
    Push(c, c.ecx);  // 0055FD1E push ecx
    c.ecx = R32(c.edx + 0x8BCu);  // 0055FD1F mov ecx, [edx+0x8BC]
    c.eax = c.esp;  // 0055FD25 mov eax, esp
    c.edx = c.esp + 0x2Cu;  // 0055FD27 lea edx, [esp+0x2C]
    W32(c.esp + 0x30u, c.esp);  // 0055FD2B mov [esp+0x30], esp
    Push(c, c.edx);  // 0055FD2F push edx
    W32(c.eax, c.ecx);  // 0055FD30 mov [eax], ecx
    CallAt(c, 0x00532520, 0x0055FD37);  // 0055FD32 call 0x00532520
    c.ecx = R32(0x921E04u);  // 0055FD37 mov ecx, [0x00921E04]
    c.eax = R32(c.eax);  // 0055FD3D mov eax, [eax]
    c.esp = c.esp + 0xCu;  // 0055FD3F add esp, 0x0C
    W32(c.ecx + 0x8BCu, c.eax);  // 0055FD42 mov [ecx+0x8BC], eax
    Push(c, 0x803E1Cu);  // 0055FD48 push 0x803E1C
    c.ecx = c.esp + 0x20u;  // 0055FD4D lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0055FD56);  // 0055FD51 call 0x0011EB50
    c.edi = R32(0x921E04u);  // 0055FD56 mov edi, [0x00921E04]
    Push(c, c.ecx);  // 0055FD5C push ecx
    c.edx = c.esp + 0x20u;  // 0055FD5D lea edx, [esp+0x20]
    c.ecx = c.esp;  // 0055FD61 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0055FD63 mov [esp+0x2C], esp
    Push(c, c.edx);  // 0055FD67 push edx
    W32(c.esp + 0x7Cu, 0x13u);  // 0055FD68 mov dword ptr [esp+0x7C], 0x13
    c.edi = c.edi + 0x994u;  // 0055FD70 add edi, 0x994
    CallAt(c, 0x0011D5E0, 0x0055FD7B);  // 0055FD76 call 0x0011D5E0
    c.eax = R32(c.edi);  // 0055FD7B mov eax, [edi]
    Push(c, c.eax);  // 0055FD7D push eax
    CallAt(c, R32(0x922C44u), 0x0055FD84);  // 0055FD7E call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0055FD84 add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 0055FD87 lea ecx, [esp+0x1C]
    W32(c.esp + 0x74u, c.esi);  // 0055FD8B mov [esp+0x74], esi
    CallAt(c, 0x0011D640, 0x0055FD94);  // 0055FD8F call 0x0011D640
    Push(c, 0x803DF4u);  // 0055FD94 push 0x803DF4
    c.ecx = c.esp + 0x20u;  // 0055FD99 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0055FDA2);  // 0055FD9D call 0x0011EB50
    c.edi = R32(0x921E04u);  // 0055FDA2 mov edi, [0x00921E04]
    Push(c, c.ecx);  // 0055FDA8 push ecx
    c.edx = c.esp + 0x20u;  // 0055FDA9 lea edx, [esp+0x20]
    c.ecx = c.esp;  // 0055FDAD mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0055FDAF mov [esp+0x2C], esp
    Push(c, c.edx);  // 0055FDB3 push edx
    W32(c.esp + 0x7Cu, 0x14u);  // 0055FDB4 mov dword ptr [esp+0x7C], 0x14
    c.edi = c.edi + 0x8BCu;  // 0055FDBC add edi, 0x8BC
    CallAt(c, 0x0011D5E0, 0x0055FDC7);  // 0055FDC2 call 0x0011D5E0
    c.eax = R32(c.edi);  // 0055FDC7 mov eax, [edi]
    Push(c, c.eax);  // 0055FDC9 push eax
    CallAt(c, R32(0x922C44u), 0x0055FDD0);  // 0055FDCA call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0055FDD0 add esp, 0x08
    W32(c.esp + 0x74u, c.esi);  // 0055FDD3 mov [esp+0x74], esi
    c.ecx = c.esp + 0x1Cu;  // 0055FDD7 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011D640, 0x0055FDE0);  // 0055FDDB call 0x0011D640
    Push(c, 0x803DD8u);  // 0055FDE0 push 0x803DD8
    c.ecx = c.esp + 0x20u;  // 0055FDE5 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0055FDEE);  // 0055FDE9 call 0x0011EB50
    Push(c, c.ebx);  // 0055FDEE push ebx
    Push(c, c.ebx);  // 0055FDEF push ebx
    Push(c, c.ebx);  // 0055FDF0 push ebx
    c.ecx = c.esp + 0x28u;  // 0055FDF1 lea ecx, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 0055FDF5 push 0xD786B4C
    Push(c, c.ecx);  // 0055FDFA push ecx
    W32(c.esp + 0x88u, 0x15u);  // 0055FDFB mov dword ptr [esp+0x88], 0x15
    CallAt(c, R32(0x9221C4u), 0x0055FE0C);  // 0055FE06 call [0x009221C4]
    c.edx = R32(0x921E04u);  // 0055FE0C mov edx, [0x00921E04]
    c.esp = c.esp + 0x14u;  // 0055FE12 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 0055FE15 lea ecx, [esp+0x1C]
    W32(c.edx + 0x8C8u, c.eax);  // 0055FE19 mov [edx+0x8C8], eax
    W32(c.esp + 0x74u, c.esi);  // 0055FE1F mov [esp+0x74], esi
    CallAt(c, 0x0011D640, 0x0055FE28);  // 0055FE23 call 0x0011D640
    W32(c.esp + 0x30u, c.ebx);  // 0055FE28 mov [esp+0x30], ebx
    W32(c.esp + 0x34u, c.ebx);  // 0055FE2C mov [esp+0x34], ebx
    W32(c.esp + 0x38u, c.ebx);  // 0055FE30 mov [esp+0x38], ebx
    Push(c, 0x4u);  // 0055FE34 push 0x04
    Push(c, 0x1u);  // 0055FE36 push 0x01
    c.ecx = c.esp + 0x38u;  // 0055FE38 lea ecx, [esp+0x38]
    W32(c.esp + 0x7Cu, 0x16u);  // 0055FE3C mov dword ptr [esp+0x7C], 0x16
    CallAt(c, 0x00015A90, 0x0055FE49);  // 0055FE44 call 0x00015A90
    c.eax = R32(0x921E04u);  // 0055FE49 mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x994u);  // 0055FE4E mov ecx, [eax+0x994]
    c.eax = R32(c.esp + 0x30u);  // 0055FE54 mov eax, [esp+0x30]
    W32(c.eax, c.ecx);  // 0055FE58 mov [eax], ecx
    if (R32(c.esp + 0x38u) <= 0x1u) {  // 0055FE5F jnbe 0x0055FE72
        Push(c, 0x5u);  // 0055FE61 push 0x05
        Push(c, 0x2u);  // 0055FE63 push 0x02
        c.ecx = c.esp + 0x38u;  // 0055FE65 lea ecx, [esp+0x38]
        CallAt(c, 0x00015A90, 0x0055FE6E);  // 0055FE69 call 0x00015A90
        c.eax = R32(c.esp + 0x30u);  // 0055FE6E mov eax, [esp+0x30]
    }
    c.edx = R32(0x921E04u);  // 0055FE72 mov edx, [0x00921E04]
    c.ecx = R32(c.edx + 0x8BCu);  // 0055FE78 mov ecx, [edx+0x8BC]
    c.eax = c.eax + 0x4u;  // 0055FE7E add eax, 0x04
    W32(c.eax, c.ecx);  // 0055FE81 mov [eax], ecx
    Push(c, 0x803DD8u);  // 0055FE83 push 0x803DD8
    c.ecx = c.esp + 0x20u;  // 0055FE88 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0055FE91);  // 0055FE8C call 0x0011EB50
    Push(c, c.ebx);  // 0055FE91 push ebx
    Push(c, c.ebx);  // 0055FE92 push ebx
    Push(c, c.ebx);  // 0055FE93 push ebx
    c.edx = c.esp + 0x28u;  // 0055FE94 lea edx, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 0055FE98 push 0xD786B4C
    Push(c, c.edx);  // 0055FE9D push edx
    W8(c.esp + 0x88u, uint8_t(0x17u));  // 0055FE9E mov byte ptr [esp+0x88], 0x17
    CallAt(c, R32(0x9221C4u), 0x0055FEAC);  // 0055FEA6 call [0x009221C4]
    c.ecx = R32(0x921E04u);  // 0055FEAC mov ecx, [0x00921E04]
    W32(c.ecx + 0x8C8u, c.eax);  // 0055FEB2 mov [ecx+0x8C8], eax
    c.esp = c.esp + 0x14u;  // 0055FEB8 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 0055FEBB lea ecx, [esp+0x1C]
    W8(c.esp + 0x74u, uint8_t(0x16u));  // 0055FEBF mov byte ptr [esp+0x74], 0x16
    CallAt(c, 0x0011D640, 0x0055FEC9);  // 0055FEC4 call 0x0011D640
    c.eax = R32(0x921E04u);  // 0055FEC9 mov eax, [0x00921E04]
    if (c.eax != c.ebx) {  // 0055FED0 jz 0x0055FED7
        c.ebp = c.eax + 0x4u;  // 0055FED2 lea ebp, [eax+0x04]
        goto loc_0055FED9;  // 0055FED5 jmp 0x0055FED9
    }
    c.ebp = 0u;  // 0055FED7 xor ebp, ebp
loc_0055FED9:
    Push(c, 0x803DC0u);  // 0055FED9 push 0x803DC0
    c.ecx = c.esp + 0x20u;  // 0055FEDE lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0055FEE7);  // 0055FEE2 call 0x0011EB50
    c.edi = c.eax;  // 0055FEE7 mov edi, eax
    c.edx = R32(0x921E04u);  // 0055FEE9 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x8C8u);  // 0055FEEF mov eax, [edx+0x8C8]
    Push(c, c.eax);  // 0055FEF5 push eax
    c.ecx = c.esp + 0x58u;  // 0055FEF6 lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 0055FEFA push ecx
    W8(c.esp + 0x7Cu, uint8_t(0x18u));  // 0055FEFB mov byte ptr [esp+0x7C], 0x18
    W8(c.esp + 0x1Bu, uint8_t((c.ebx & 0xFF)));  // 0055FF00 mov byte ptr [esp+0x1B], bl
    CallAt(c, R32(0x922BA0u), 0x0055FF0A);  // 0055FF04 call [0x00922BA0]
    c.edx = R32(c.eax);  // 0055FF0A mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0055FF0C mov ecx, [eax+0x04]
    W32(c.esp + 0x44u, c.edx);  // 0055FF0F mov [esp+0x44], edx
    c.edx = R32(c.eax + 0x8u);  // 0055FF13 mov edx, [eax+0x08]
    c.eax = R32(0x921E04u);  // 0055FF16 mov eax, [0x00921E04]
    W32(c.esp + 0x48u, c.ecx);  // 0055FF1B mov [esp+0x48], ecx
    c.ecx = R32(c.eax + 0x8C8u);  // 0055FF1F mov ecx, [eax+0x8C8]
    W32(c.esp + 0x4Cu, c.edx);  // 0055FF25 mov [esp+0x4C], edx
    Push(c, c.ecx);  // 0055FF29 push ecx
    c.edx = c.esp + 0x6Cu;  // 0055FF2A lea edx, [esp+0x6C]
    Push(c, c.edx);  // 0055FF2E push edx
    CallAt(c, R32(0x922B20u), 0x0055FF35);  // 0055FF2F call [0x00922B20]
    c.ecx = R32(c.eax);  // 0055FF35 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0055FF37 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0055FF3A mov eax, [eax+0x08]
    c.esp = c.esp + 0x10u;  // 0055FF3D add esp, 0x10
    Push(c, c.edi);  // 0055FF40 push edi
    W32(c.esp + 0x4Cu, c.ecx);  // 0055FF41 mov [esp+0x4C], ecx
    c.ecx = c.esp + 0x17u;  // 0055FF45 lea ecx, [esp+0x17]
    Push(c, c.ecx);  // 0055FF49 push ecx
    W32(c.esp + 0x54u, c.edx);  // 0055FF4A mov [esp+0x54], edx
    c.edx = c.esp + 0x44u;  // 0055FF4E lea edx, [esp+0x44]
    Push(c, c.edx);  // 0055FF52 push edx
    W32(c.esp + 0x5Cu, c.eax);  // 0055FF53 mov [esp+0x5C], eax
    c.eax = c.esp + 0x54u;  // 0055FF57 lea eax, [esp+0x54]
    Push(c, c.eax);  // 0055FF5B push eax
    c.ecx = c.esp + 0x38u;  // 0055FF5C lea ecx, [esp+0x38]
    Push(c, 0x803DACu);  // 0055FF60 push 0x803DAC
    Push(c, c.ecx);  // 0055FF65 push ecx
    CallAt(c, 0x0011D890, 0x0055FF6B);  // 0055FF66 call 0x0011D890
    c.esp = c.esp + 0x8u;  // 0055FF6B add esp, 0x08
    Push(c, c.eax);  // 0055FF6E push eax
    c.edx = c.esp + 0x44u;  // 0055FF6F lea edx, [esp+0x44]
    Push(c, c.edx);  // 0055FF73 push edx
    Push(c, c.ecx);  // 0055FF74 push ecx
    c.ecx = R32(c.ebp);  // 0055FF75 mov ecx, [ebp]
    c.eax = c.esp;  // 0055FF78 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 0055FF7A mov [esp+0x40], esp
    Push(c, 0x53B920u);  // 0055FF7E push 0x53B920
    Push(c, c.ebx);  // 0055FF83 push ebx
    Push(c, c.ebx);  // 0055FF84 push ebx
    Push(c, c.ebx);  // 0055FF85 push ebx
    Push(c, c.ebx);  // 0055FF86 push ebx
    W32(c.eax, c.ecx);  // 0055FF87 mov [eax], ecx
    CallAt(c, 0x00565D30, 0x0055FF8E);  // 0055FF89 call 0x00565D30
    c.esp = c.esp + 0x30u;  // 0055FF8E add esp, 0x30
    c.ecx = c.esp + 0x1Cu;  // 0055FF91 lea ecx, [esp+0x1C]
    W8(c.esp + 0x74u, uint8_t(0x16u));  // 0055FF95 mov byte ptr [esp+0x74], 0x16
    CallAt(c, 0x0011D640, 0x0055FF9F);  // 0055FF9A call 0x0011D640
    Push(c, 0x804274u);  // 0055FF9F push 0x804274
    c.ecx = c.esp + 0x20u;  // 0055FFA4 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0055FFAD);  // 0055FFA8 call 0x0011EB50
    Push(c, c.ebx);  // 0055FFAD push ebx
    Push(c, c.ebx);  // 0055FFAE push ebx
    Push(c, c.ebx);  // 0055FFAF push ebx
    c.edx = c.esp + 0x28u;  // 0055FFB0 lea edx, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 0055FFB4 push 0xD786B4C
    Push(c, c.edx);  // 0055FFB9 push edx
    W8(c.esp + 0x88u, uint8_t(0x19u));  // 0055FFBA mov byte ptr [esp+0x88], 0x19
    CallAt(c, R32(0x9221C4u), 0x0055FFC8);  // 0055FFC2 call [0x009221C4]
    c.edi = c.eax;  // 0055FFC8 mov edi, eax
    c.esp = c.esp + 0x14u;  // 0055FFCA add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 0055FFCD lea ecx, [esp+0x1C]
    W32(c.esp + 0x28u, c.edi);  // 0055FFD1 mov [esp+0x28], edi
    W8(c.esp + 0x74u, uint8_t(0x16u));  // 0055FFD5 mov byte ptr [esp+0x74], 0x16
    CallAt(c, 0x0011D640, 0x0055FFDF);  // 0055FFDA call 0x0011D640
    Push(c, 0x14u);  // 0055FFDF push 0x14
    CallAt(c, R32(0x922928u), 0x0055FFE7);  // 0055FFE1 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0055FFE7 add esp, 0x04
    if (c.eax != c.ebx) {  // 0055FFEC jz 0x0056000A
        W32(c.eax, 0x8023C8u);  // 0055FFEE mov dword ptr [eax], 0x8023C8
        W32(c.eax + 0x4u, 0x54F3B0u);  // 0055FFF4 mov dword ptr [eax+0x04], 0x54F3B0
        W32(c.eax + 0x8u, c.edi);  // 0055FFFB mov [eax+0x08], edi
        W32(c.eax + 0xCu, 0x2u);  // 0055FFFE mov dword ptr [eax+0x0C], 0x02
        W8(c.eax + 0x10u, uint8_t((c.ebx & 0xFF)));  // 00560005 mov byte ptr [eax+0x10], bl
        goto loc_0056000C;  // 00560008 jmp 0x0056000C
    }
    c.eax = 0u;  // 0056000A xor eax, eax
loc_0056000C:
    Push(c, c.ebx);  // 0056000C push ebx
    Push(c, c.eax);  // 0056000D push eax
    Push(c, c.edi);  // 0056000E push edi
    Push(c, c.ebx);  // 0056000F push ebx
    Push(c, c.ebx);  // 00560010 push ebx
    Push(c, c.ebx);  // 00560011 push ebx
    CallAt(c, R32(0x92216Cu), 0x00560018);  // 00560012 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00560018 add esp, 0x18
    Push(c, 0x8042BCu);  // 0056001B push 0x8042BC
    c.ecx = c.esp + 0x20u;  // 00560020 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00560029);  // 00560024 call 0x0011EB50
    c.eax = R32(0x921E04u);  // 00560029 mov eax, [0x00921E04]
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x74u, uint8_t(0x1Au));  // 00560030 mov byte ptr [esp+0x74], 0x1A
    if (ua != ub) {  // 00560035 jz 0x0056003C
        c.ebp = c.eax + 0x4u;  // 00560037 lea ebp, [eax+0x04]
        goto loc_0056003E;  // 0056003A jmp 0x0056003E
    }
    c.ebp = 0u;  // 0056003C xor ebp, ebp
loc_0056003E:
    Push(c, 0x804258u);  // 0056003E push 0x804258
    c.ecx = c.esp + 0x28u;  // 00560043 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x0056004C);  // 00560047 call 0x0011EB50
    c.edi = c.eax;  // 0056004C mov edi, eax
    Push(c, c.ebx);  // 0056004E push ebx
    Push(c, c.ebx);  // 0056004F push ebx
    Push(c, c.ebx);  // 00560050 push ebx
    c.eax = c.esp + 0x28u;  // 00560051 lea eax, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 00560055 push 0xD786B4C
    Push(c, c.eax);  // 0056005A push eax
    W8(c.esp + 0x88u, uint8_t(0x1Bu));  // 0056005B mov byte ptr [esp+0x88], 0x1B
    CallAt(c, R32(0x9221C4u), 0x00560069);  // 00560063 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00560069 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 0056006C lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00560070 push ecx
    c.edx = c.esp + 0x17u;  // 00560071 lea edx, [esp+0x17]
    Push(c, c.edx);  // 00560075 push edx
    Push(c, c.edi);  // 00560076 push edi
    W32(c.esp + 0x24u, c.eax);  // 00560077 mov [esp+0x24], eax
    c.eax = c.esp + 0x2Cu;  // 0056007B lea eax, [esp+0x2C]
    Push(c, c.eax);  // 0056007F push eax
    Push(c, c.ecx);  // 00560080 push ecx
    c.ecx = R32(c.ebp);  // 00560081 mov ecx, [ebp]
    c.eax = c.esp;  // 00560084 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 00560086 mov [esp+0x40], esp
    Push(c, 0x53B780u);  // 0056008A push 0x53B780
    Push(c, c.ebx);  // 0056008F push ebx
    Push(c, c.ebx);  // 00560090 push ebx
    Push(c, c.ebx);  // 00560091 push ebx
    Push(c, c.ebx);  // 00560092 push ebx
    W8(c.esp + 0x3Bu, uint8_t((c.ebx & 0xFF)));  // 00560093 mov byte ptr [esp+0x3B], bl
    W32(c.esp + 0x48u, 0x1C2u);  // 00560097 mov dword ptr [esp+0x48], 0x1C2
    W32(c.eax, c.ecx);  // 0056009F mov [eax], ecx
    CallAt(c, 0x005655D0, 0x005600A6);  // 005600A1 call 0x005655D0
    c.esp = c.esp + 0x28u;  // 005600A6 add esp, 0x28
    c.ecx = c.esp + 0x24u;  // 005600A9 lea ecx, [esp+0x24]
    W8(c.esp + 0x74u, uint8_t(0x1Au));  // 005600AD mov byte ptr [esp+0x74], 0x1A
    CallAt(c, 0x0011D640, 0x005600B7);  // 005600B2 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 005600B7 lea ecx, [esp+0x1C]
    W8(c.esp + 0x74u, uint8_t(0x16u));  // 005600BB mov byte ptr [esp+0x74], 0x16
    CallAt(c, 0x0011D640, 0x005600C5);  // 005600C0 call 0x0011D640
    c.eax = R32(0x921E04u);  // 005600C5 mov eax, [0x00921E04]
    if (c.eax != c.ebx) {  // 005600CC jz 0x005600D3
        c.edi = c.eax + 0x4u;  // 005600CE lea edi, [eax+0x04]
        goto loc_005600D5;  // 005600D1 jmp 0x005600D5
    }
    c.edi = 0u;  // 005600D3 xor edi, edi
loc_005600D5:
    Push(c, 0x804DE4u);  // 005600D5 push 0x804DE4
    c.ecx = c.esp + 0x24u;  // 005600DA lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x005600E3);  // 005600DE call 0x0011EB50
    c.edx = c.esp + 0x13u;  // 005600E3 lea edx, [esp+0x13]
    Push(c, c.edx);  // 005600E7 push edx
    Push(c, c.eax);  // 005600E8 push eax
    c.eax = c.esp + 0x2Cu;  // 005600E9 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 005600ED push eax
    Push(c, c.ecx);  // 005600EE push ecx
    c.ecx = R32(c.edi);  // 005600EF mov ecx, [edi]
    c.eax = c.esp;  // 005600F1 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 005600F3 mov [esp+0x3C], esp
    Push(c, 0x53B4E0u);  // 005600F7 push 0x53B4E0
    Push(c, c.ebx);  // 005600FC push ebx
    Push(c, c.ebx);  // 005600FD push ebx
    Push(c, c.ebx);  // 005600FE push ebx
    Push(c, c.ebx);  // 005600FF push ebx
    W8(c.esp + 0x98u, uint8_t(0x1Cu));  // 00560100 mov byte ptr [esp+0x98], 0x1C
    W8(c.esp + 0x37u, uint8_t(0x1u));  // 00560108 mov byte ptr [esp+0x37], 0x01
    W32(c.esp + 0x48u, 0x1DCu);  // 0056010D mov dword ptr [esp+0x48], 0x1DC
    W32(c.eax, c.ecx);  // 00560115 mov [eax], ecx
    CallAt(c, 0x00565250, 0x0056011C);  // 00560117 call 0x00565250
    c.esp = c.esp + 0x24u;  // 0056011C add esp, 0x24
    c.ecx = c.esp + 0x20u;  // 0056011F lea ecx, [esp+0x20]
    W8(c.esp + 0x74u, uint8_t(0x16u));  // 00560123 mov byte ptr [esp+0x74], 0x16
    CallAt(c, 0x0011D640, 0x0056012D);  // 00560128 call 0x0011D640
    c.eax = R32(0x921E04u);  // 0056012D mov eax, [0x00921E04]
    if (c.eax != c.ebx) {  // 00560134 jz 0x0056013B
        c.eax = c.eax + 0x4u;  // 00560136 add eax, 0x04
        goto loc_0056013D;  // 00560139 jmp 0x0056013D
    }
    c.eax = 0u;  // 0056013B xor eax, eax
loc_0056013D:
    c.edi = R32(c.eax);  // 0056013D mov edi, [eax]
    Push(c, 0xCu);  // 0056013F push 0x0C
    CallAt(c, R32(0x922928u), 0x00560147);  // 00560141 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00560147 add esp, 0x04
    if (c.eax != c.ebx) {  // 0056014C jz 0x00560160
        W32(c.eax, 0x7F5BA0u);  // 0056014E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x54FAF0u);  // 00560154 mov dword ptr [eax+0x04], 0x54FAF0
        W32(c.eax + 0x8u, c.edi);  // 0056015B mov [eax+0x08], edi
        goto loc_00560162;  // 0056015E jmp 0x00560162
    }
    c.eax = 0u;  // 00560160 xor eax, eax
loc_00560162:
    Push(c, c.ebx);  // 00560162 push ebx
    Push(c, c.eax);  // 00560163 push eax
    Push(c, c.edi);  // 00560164 push edi
    Push(c, c.ebx);  // 00560165 push ebx
    Push(c, c.ebx);  // 00560166 push ebx
    Push(c, c.ebx);  // 00560167 push ebx
    CallAt(c, R32(0x92216Cu), 0x0056016E);  // 00560168 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0056016E add esp, 0x18
    W32(c.esp + 0x3Cu, c.ebx);  // 00560171 mov [esp+0x3C], ebx
    W32(c.esp + 0x40u, c.ebx);  // 00560175 mov [esp+0x40], ebx
    W32(c.esp + 0x44u, c.ebx);  // 00560179 mov [esp+0x44], ebx
    Push(c, 0x4u);  // 0056017D push 0x04
    Push(c, 0x1u);  // 0056017F push 0x01
    c.ecx = c.esp + 0x44u;  // 00560181 lea ecx, [esp+0x44]
    W8(c.esp + 0x7Cu, uint8_t(0x1Du));  // 00560185 mov byte ptr [esp+0x7C], 0x1D
    CallAt(c, 0x00015A90, 0x0056018F);  // 0056018A call 0x00015A90
    c.edx = R32(0x921E04u);  // 0056018F mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x890u);  // 00560195 mov eax, [edx+0x890]
    c.ecx = R32(c.esp + 0x3Cu);  // 0056019B mov ecx, [esp+0x3C]
    W32(c.ecx, c.eax);  // 0056019F mov [ecx], eax
    Push(c, 0x804D30u);  // 005601A1 push 0x804D30
    c.ecx = c.esp + 0x20u;  // 005601A6 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x005601AF);  // 005601AA call 0x0011EB50
    c.edi = R32(0x921E04u);  // 005601AF mov edi, [0x00921E04]
    Push(c, c.ecx);  // 005601B5 push ecx
    c.edx = c.esp + 0x20u;  // 005601B6 lea edx, [esp+0x20]
    c.ecx = c.esp;  // 005601BA mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 005601BC mov [esp+0x30], esp
    Push(c, c.edx);  // 005601C0 push edx
    W8(c.esp + 0x7Cu, uint8_t(0x1Eu));  // 005601C1 mov byte ptr [esp+0x7C], 0x1E
    c.edi = c.edi + 0x890u;  // 005601C6 add edi, 0x890
    CallAt(c, 0x0011D5E0, 0x005601D1);  // 005601CC call 0x0011D5E0
    c.eax = R32(c.edi);  // 005601D1 mov eax, [edi]
    Push(c, c.eax);  // 005601D3 push eax
    CallAt(c, R32(0x922C44u), 0x005601DA);  // 005601D4 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 005601DA add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 005601DD lea ecx, [esp+0x1C]
    W8(c.esp + 0x74u, uint8_t(0x1Du));  // 005601E1 mov byte ptr [esp+0x74], 0x1D
    CallAt(c, 0x0011D640, 0x005601EB);  // 005601E6 call 0x0011D640
    c.eax = R32(0x921E04u);  // 005601EB mov eax, [0x00921E04]
    if (c.eax != c.ebx) {  // 005601F2 jz 0x005601F9
        c.edi = c.eax + 0x4u;  // 005601F4 lea edi, [eax+0x04]
        goto loc_005601FB;  // 005601F7 jmp 0x005601FB
    }
    c.edi = 0u;  // 005601F9 xor edi, edi
loc_005601FB:
    Push(c, 0x804D04u);  // 005601FB push 0x804D04
    c.ecx = c.esp + 0x28u;  // 00560200 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x00560209);  // 00560204 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 00560209 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EFCCu));  // 0056020C movss xmm1, dword ptr [0x0083EFCC]
    Push(c, c.eax);  // 00560214 push eax
    c.ecx = c.esp + 0x17u;  // 00560215 lea ecx, [esp+0x17]
    Push(c, c.ecx);  // 00560219 push ecx
    c.edx = c.esp + 0x50u;  // 0056021A lea edx, [esp+0x50]
    Push(c, c.edx);  // 0056021E push edx
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 0056021F movss [esp+0x54], xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 00560225 movss [esp+0x5C], xmm0
    LoadSS(c, 0, R32(0x804FDCu));  // 0056022B movss xmm0, dword ptr [0x00804FDC]
    c.eax = c.esp + 0x60u;  // 00560233 lea eax, [esp+0x60]
    Push(c, c.eax);  // 00560237 push eax
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 00560238 movss [esp+0x64], xmm0
    LoadSS(c, 0, R32(0x804D00u));  // 0056023E movss xmm0, dword ptr [0x00804D00]
    c.ecx = c.esp + 0x3Cu;  // 00560246 lea ecx, [esp+0x3C]
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 0056024A movss [esp+0x68], xmm0
    LoadSS(c, 0, R32(0x804430u));  // 00560250 movss xmm0, dword ptr [0x00804430]
    Push(c, 0x804310u);  // 00560258 push 0x804310
    Push(c, c.ecx);  // 0056025D push ecx
    W8(c.esp + 0x8Cu, uint8_t(0x1Fu));  // 0056025E mov byte ptr [esp+0x8C], 0x1F
    W8(c.esp + 0x2Bu, uint8_t((c.ebx & 0xFF)));  // 00560266 mov byte ptr [esp+0x2B], bl
    W32(c.esp + 0x64u, c.xmm[1].u[0]);  // 0056026A movss [esp+0x64], xmm1
    W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 00560270 movss [esp+0x74], xmm0
    CallAt(c, 0x0011D890, 0x0056027B);  // 00560276 call 0x0011D890
    c.esp = c.esp + 0x8u;  // 0056027B add esp, 0x08
    Push(c, c.eax);  // 0056027E push eax
    c.edx = c.esp + 0x50u;  // 0056027F lea edx, [esp+0x50]
    Push(c, c.edx);  // 00560283 push edx
    Push(c, c.ecx);  // 00560284 push ecx
    c.ecx = R32(c.edi);  // 00560285 mov ecx, [edi]
    c.eax = c.esp;  // 00560287 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 00560289 mov [esp+0x3C], esp
    Push(c, 0x53B920u);  // 0056028D push 0x53B920
    Push(c, c.ebx);  // 00560292 push ebx
    Push(c, c.ebx);  // 00560293 push ebx
    Push(c, c.ebx);  // 00560294 push ebx
    Push(c, c.ebx);  // 00560295 push ebx
    W32(c.eax, c.ecx);  // 00560296 mov [eax], ecx
    CallAt(c, 0x00565D30, 0x0056029D);  // 00560298 call 0x00565D30
    c.esp = c.esp + 0x30u;  // 0056029D add esp, 0x30
    c.ecx = c.esp + 0x24u;  // 005602A0 lea ecx, [esp+0x24]
    W8(c.esp + 0x74u, uint8_t(0x1Du));  // 005602A4 mov byte ptr [esp+0x74], 0x1D
    CallAt(c, 0x0011D640, 0x005602AE);  // 005602A9 call 0x0011D640
    Push(c, 0x804D20u);  // 005602AE push 0x804D20
    c.ecx = c.esp + 0x20u;  // 005602B3 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x005602BC);  // 005602B7 call 0x0011EB50
    c.edi = R32(0x921E04u);  // 005602BC mov edi, [0x00921E04]
    Push(c, c.ecx);  // 005602C2 push ecx
    c.edx = c.esp + 0x20u;  // 005602C3 lea edx, [esp+0x20]
    c.ecx = c.esp;  // 005602C7 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 005602C9 mov [esp+0x30], esp
    Push(c, c.edx);  // 005602CD push edx
    W8(c.esp + 0x7Cu, uint8_t(0x20u));  // 005602CE mov byte ptr [esp+0x7C], 0x20
    c.edi = c.edi + 0x934u;  // 005602D3 add edi, 0x934
    CallAt(c, 0x0011D5E0, 0x005602DE);  // 005602D9 call 0x0011D5E0
    c.eax = R32(c.edi);  // 005602DE mov eax, [edi]
    Push(c, c.eax);  // 005602E0 push eax
    CallAt(c, R32(0x922C44u), 0x005602E7);  // 005602E1 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 005602E7 add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 005602EA lea ecx, [esp+0x1C]
    W8(c.esp + 0x74u, uint8_t(0x1Du));  // 005602EE mov byte ptr [esp+0x74], 0x1D
    CallAt(c, 0x0011D640, 0x005602F8);  // 005602F3 call 0x0011D640
    c.eax = R32(0x921E04u);  // 005602F8 mov eax, [0x00921E04]
    if (c.eax != c.ebx) {  // 005602FF jz 0x00560306
        c.eax = c.eax + 0x4u;  // 00560301 add eax, 0x04
        goto loc_00560308;  // 00560304 jmp 0x00560308
    }
    c.eax = 0u;  // 00560306 xor eax, eax
loc_00560308:
    c.edi = R32(c.eax);  // 00560308 mov edi, [eax]
    Push(c, 0xCu);  // 0056030A push 0x0C
    CallAt(c, R32(0x922928u), 0x00560312);  // 0056030C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00560312 add esp, 0x04
    if (c.eax != c.ebx) {  // 00560317 jz 0x0056032B
        W32(c.eax, 0x7F5BA0u);  // 00560319 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x552AD0u);  // 0056031F mov dword ptr [eax+0x04], 0x552AD0
        W32(c.eax + 0x8u, c.edi);  // 00560326 mov [eax+0x08], edi
        goto loc_0056032D;  // 00560329 jmp 0x0056032D
    }
    c.eax = 0u;  // 0056032B xor eax, eax
loc_0056032D:
    Push(c, c.ebx);  // 0056032D push ebx
    Push(c, c.eax);  // 0056032E push eax
    Push(c, c.edi);  // 0056032F push edi
    Push(c, c.ebx);  // 00560330 push ebx
    Push(c, c.ebx);  // 00560331 push ebx
    Push(c, c.ebx);  // 00560332 push ebx
    CallAt(c, R32(0x92216Cu), 0x00560339);  // 00560333 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00560339 add esp, 0x18
    Push(c, 0x804AE8u);  // 0056033C push 0x804AE8
    c.ecx = c.esp + 0x20u;  // 00560341 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0056034A);  // 00560345 call 0x0011EB50
    Push(c, c.ebx);  // 0056034A push ebx
    Push(c, c.ebx);  // 0056034B push ebx
    Push(c, c.ebx);  // 0056034C push ebx
    c.ecx = c.esp + 0x28u;  // 0056034D lea ecx, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 00560351 push 0xD786B4C
    Push(c, c.ecx);  // 00560356 push ecx
    W8(c.esp + 0x88u, uint8_t(0x21u));  // 00560357 mov byte ptr [esp+0x88], 0x21
    CallAt(c, R32(0x9221C4u), 0x00560365);  // 0056035F call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00560365 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 00560368 lea ecx, [esp+0x1C]
    c.edi = c.eax;  // 0056036C mov edi, eax
    W8(c.esp + 0x74u, uint8_t(0x1Du));  // 0056036E mov byte ptr [esp+0x74], 0x1D
    CallAt(c, 0x0011D640, 0x00560378);  // 00560373 call 0x0011D640
    Push(c, 0x804AC8u);  // 00560378 push 0x804AC8
    c.ecx = c.esp + 0x20u;  // 0056037D lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00560386);  // 00560381 call 0x0011EB50
    Push(c, c.ebx);  // 00560386 push ebx
    Push(c, c.ebx);  // 00560387 push ebx
    Push(c, c.ebx);  // 00560388 push ebx
    c.edx = c.esp + 0x28u;  // 00560389 lea edx, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 0056038D push 0xD786B4C
    Push(c, c.edx);  // 00560392 push edx
    W8(c.esp + 0x88u, uint8_t(0x22u));  // 00560393 mov byte ptr [esp+0x88], 0x22
    CallAt(c, R32(0x9221C4u), 0x005603A1);  // 0056039B call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005603A1 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 005603A4 lea ecx, [esp+0x1C]
    c.ebp = c.eax;  // 005603A8 mov ebp, eax
    W8(c.esp + 0x74u, uint8_t(0x1Du));  // 005603AA mov byte ptr [esp+0x74], 0x1D
    CallAt(c, 0x0011D640, 0x005603B4);  // 005603AF call 0x0011D640
    c.eax = c.esp + 0x2Cu;  // 005603B4 lea eax, [esp+0x2C]
    Push(c, 0x8025C8u);  // 005603B8 push 0x8025C8
    Push(c, c.eax);  // 005603BD push eax
    CallAt(c, 0x0011D890, 0x005603C3);  // 005603BE call 0x0011D890
    c.eax = R32(c.eax);  // 005603C3 mov eax, [eax]
    Push(c, c.eax);  // 005603C5 push eax
    Push(c, 0xE2A210CFu);  // 005603C6 push 0xE2A210CF
    Push(c, c.edi);  // 005603CB push edi
    CallAt(c, R32(0x9221BCu), 0x005603D2);  // 005603CC call [0x009221BC]
    c.ecx = c.esp + 0x40u;  // 005603D2 lea ecx, [esp+0x40]
    Push(c, 0x802618u);  // 005603D6 push 0x802618
    Push(c, c.ecx);  // 005603DB push ecx
    CallAt(c, 0x0011D890, 0x005603E1);  // 005603DC call 0x0011D890
    c.eax = R32(c.eax);  // 005603E1 mov eax, [eax]
    Push(c, c.eax);  // 005603E3 push eax
    Push(c, 0xE2A210CFu);  // 005603E4 push 0xE2A210CF
    Push(c, c.ebp);  // 005603E9 push ebp
    CallAt(c, R32(0x9221BCu), 0x005603F0);  // 005603EA call [0x009221BC]
    Push(c, 0x40000000u);  // 005603F0 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x005603FA);  // 005603F5 call 0x0011E4F0
    c.edx = R32(c.esp + 0x54u);  // 005603FA mov edx, [esp+0x54]
    Push(c, 0x639E6AD3u);  // 005603FE push 0x639E6AD3
    Push(c, c.edx);  // 00560403 push edx
    CallAt(c, R32(0x9221A4u), 0x0056040A);  // 00560404 call [0x009221A4]
    c.eax = R32(0x921E04u);  // 0056040A mov eax, [0x00921E04]
    c.esp = c.esp + 0x34u;  // 0056040F add esp, 0x34
    if (c.eax != c.ebx) {  // 00560414 jz 0x0056041B
        c.eax = c.eax + 0x4u;  // 00560416 add eax, 0x04
        goto loc_0056041D;  // 00560419 jmp 0x0056041D
    }
    c.eax = 0u;  // 0056041B xor eax, eax
loc_0056041D:
    c.edi = R32(c.eax);  // 0056041D mov edi, [eax]
    Push(c, 0x10u);  // 0056041F push 0x10
    CallAt(c, R32(0x922928u), 0x00560427);  // 00560421 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00560427 add esp, 0x04
    if (c.eax != c.ebx) {  // 0056042C jz 0x00560444
        W32(c.eax, 0x7F4ADCu);  // 0056042E mov dword ptr [eax], 0x7F4ADC
        W32(c.eax + 0x4u, 0x55B020u);  // 00560434 mov dword ptr [eax+0x04], 0x55B020
        W32(c.eax + 0x8u, c.edi);  // 0056043B mov [eax+0x08], edi
        W8(c.eax + 0xCu, uint8_t(0x1u));  // 0056043E mov byte ptr [eax+0x0C], 0x01
        goto loc_00560446;  // 00560442 jmp 0x00560446
    }
    c.eax = 0u;  // 00560444 xor eax, eax
loc_00560446:
    Push(c, c.ebx);  // 00560446 push ebx
    Push(c, c.eax);  // 00560447 push eax
    Push(c, c.edi);  // 00560448 push edi
    Push(c, c.ebx);  // 00560449 push ebx
    Push(c, c.ebx);  // 0056044A push ebx
    Push(c, c.ebx);  // 0056044B push ebx
    CallAt(c, R32(0x92216Cu), 0x00560452);  // 0056044C call [0x0092216C]
    c.eax = R32(c.esp + 0x54u);  // 00560452 mov eax, [esp+0x54]
    Push(c, c.eax);  // 00560456 push eax
    W8(c.esp + 0x90u, uint8_t(0x16u));  // 00560457 mov byte ptr [esp+0x90], 0x16
    CallAt(c, 0x002F5E10, 0x00560464);  // 0056045F call 0x002F5E10
    c.eax = R32(c.esp + 0x4Cu);  // 00560464 mov eax, [esp+0x4C]
    c.esp = c.esp + 0x1Cu;  // 00560468 add esp, 0x1C
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x74u, c.esi);  // 0056046D mov [esp+0x74], esi
    if (ua != ub) {  // 00560471 jz 0x0056047C
        Push(c, c.eax);  // 00560473 push eax
        CallAt(c, 0x002F5E10, 0x00560479);  // 00560474 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00560479 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x6Cu);  // 0056047C mov ecx, [esp+0x6C]
    c.edi = Pop(c);  // 00560480 pop edi
    c.esi = Pop(c);  // 00560481 pop esi
    c.ebp = Pop(c);  // 00560482 pop ebp
    W32(c.fs_base, c.ecx);  // 00560483 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0056048A pop ebx
    c.esp = c.esp + 0x68u;  // 0056048B add esp, 0x68
    return Ret(c);  // 0056048E ret
}

// BroLvl_kasserine_Event1_WaitOnObject_5622D0 (005622D0): the texts kasserine_gmc_truck, kasserine_willysjeep, ev01_cowardice_warning_trigger, ev01_cowardice_fail_trigger, kasserine::curiosity_killed_the_cat_mother_huffer, kasserine::curiosity_killed_the_cat_and_now_you_too_oh_damn, kasserine_zone02, kasserine_cs_intro, c_hawkafr2_lod0, c_vicafr2_lod0, c_kellyafr2_lod0, c_brookafr2_lod0, script_origin, tag_player, event1, KAS_E01_L, KAS_E01_R, event1a, targetname, ev02_phase1_buddy_cover_node00, ev02_phase1_kelly_cover_node, i_hate_bloomfield_node, c_hawkafr2, c_vicafr2, c_kellyafr2, c_brookafr2, chk1; calls ScriptString_FromText, ScriptString_Release, Scr_WaitOnObject, Scr_WaitTill, Scr_HashName, Scr_WaitOnObjectNoFlag, ScriptString_Copy, Scr_Wait, Scr_StartThread_ent_f_b_PROLOGUE, DynArray_Resize; the script interface's 0x922494, 0x9224A4, 0x922928, 0x92216C, 0x9221C4, 0x9221BC, 0x922548, 0x922B20, 0x9222F0, 0x9224FC, 0x922C44, 0x922A30, 0x9221E8, 0x922A34, 0x9221EC, 0x92250C, 0x922540, 0x9221CC, 0x922688, 0x9224A8, 0x922320; an SEH frame
void BroLvl_kasserine_Event1_WaitOnObject_5622D0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005622D0 push 0xFFFFFFFF
    Push(c, 0x34BE2Bu);  // 005622D2 push 0x34BE2B
    c.eax = R32(c.fs_base);  // 005622D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005622DD push eax
    W32(c.fs_base, c.esp);  // 005622DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x38u;  // 005622E5 sub esp, 0x38
    Push(c, c.ebx);  // 005622E8 push ebx
    Push(c, c.ebp);  // 005622E9 push ebp
    Push(c, c.esi);  // 005622EA push esi
    Push(c, c.edi);  // 005622EB push edi
    Push(c, 0x804B34u);  // 005622EC push 0x804B34
    c.ecx = c.esp + 0x18u;  // 005622F1 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005622FA);  // 005622F5 call 0x0011EB50
    c.eax = c.esp + 0x14u;  // 005622FA lea eax, [esp+0x14]
    Push(c, c.eax);  // 005622FE push eax
    W32(c.esp + 0x54u, 0x0u);  // 005622FF mov dword ptr [esp+0x54], 0x00
    CallAt(c, R32(0x922494u), 0x0056230D);  // 00562307 call [0x00922494]
    c.ecx = R32(0x921E04u);  // 0056230D mov ecx, [0x00921E04]
    W32(c.ecx + 0x968u, c.eax);  // 00562313 mov [ecx+0x968], eax
    c.esi = c.esi | 0xFFFFFFFFu;  // 00562319 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x4u;  // 0056231C add esp, 0x04
    c.ecx = c.esp + 0x14u;  // 0056231F lea ecx, [esp+0x14]
    W32(c.esp + 0x50u, c.esi);  // 00562323 mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x0056232C);  // 00562327 call 0x0011D640
    c.edx = R32(0x921E04u);  // 0056232C mov edx, [0x00921E04]
    c.edi = R32(c.edx + 0x968u);  // 00562332 mov edi, [edx+0x968]
    Push(c, 0x0u);  // 00562338 push 0x00
    Push(c, c.edi);  // 0056233A push edi
    CallAt(c, R32(0x9224A4u), 0x00562341);  // 0056233B call [0x009224A4]
    Push(c, c.edi);  // 00562341 push edi
    CallAt(c, 0x0011E780, 0x00562347);  // 00562342 call 0x0011E780
    c.esp = c.esp + 0xCu;  // 00562347 add esp, 0x0C
    Push(c, 0x8052F4u);  // 0056234A push 0x8052F4
    c.ecx = c.esp + 0x18u;  // 0056234F lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00562358);  // 00562353 call 0x0011EB50
    c.eax = c.esp + 0x14u;  // 00562358 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0056235C push eax
    W32(c.esp + 0x54u, 0x1u);  // 0056235D mov dword ptr [esp+0x54], 0x01
    CallAt(c, R32(0x922494u), 0x0056236B);  // 00562365 call [0x00922494]
    c.ecx = R32(0x921E04u);  // 0056236B mov ecx, [0x00921E04]
    W32(c.ecx + 0x8A8u, c.eax);  // 00562371 mov [ecx+0x8A8], eax
    c.esp = c.esp + 0x4u;  // 00562377 add esp, 0x04
    c.ecx = c.esp + 0x14u;  // 0056237A lea ecx, [esp+0x14]
    W32(c.esp + 0x50u, c.esi);  // 0056237E mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x00562387);  // 00562382 call 0x0011D640
    c.edx = R32(0x921E04u);  // 00562387 mov edx, [0x00921E04]
    c.edi = R32(c.edx + 0x8A8u);  // 0056238D mov edi, [edx+0x8A8]
    Push(c, 0x0u);  // 00562393 push 0x00
    Push(c, c.edi);  // 00562395 push edi
    CallAt(c, R32(0x9224A4u), 0x0056239C);  // 00562396 call [0x009224A4]
    Push(c, c.edi);  // 0056239C push edi
    CallAt(c, 0x0011E780, 0x005623A2);  // 0056239D call 0x0011E780
    c.eax = R32(0x921E04u);  // 005623A2 mov eax, [0x00921E04]
    c.esp = c.esp + 0xCu;  // 005623A7 add esp, 0x0C
    if (c.eax != 0) {  // 005623AC jz 0x005623B3
        c.eax = c.eax + 0x4u;  // 005623AE add eax, 0x04
        goto loc_005623B5;  // 005623B1 jmp 0x005623B5
    }
    c.eax = 0u;  // 005623B3 xor eax, eax
loc_005623B5:
    c.edi = R32(c.eax);  // 005623B5 mov edi, [eax]
    Push(c, 0xCu);  // 005623B7 push 0x0C
    CallAt(c, R32(0x922928u), 0x005623BF);  // 005623B9 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005623BF add esp, 0x04
    if (c.eax != 0) {  // 005623C4 jz 0x005623D8
        W32(c.eax, 0x7F5BA0u);  // 005623C6 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x54DE00u);  // 005623CC mov dword ptr [eax+0x04], 0x54DE00
        W32(c.eax + 0x8u, c.edi);  // 005623D3 mov [eax+0x08], edi
        goto loc_005623DA;  // 005623D6 jmp 0x005623DA
    }
    c.eax = 0u;  // 005623D8 xor eax, eax
loc_005623DA:
    Push(c, 0x0u);  // 005623DA push 0x00
    Push(c, c.eax);  // 005623DC push eax
    Push(c, c.edi);  // 005623DD push edi
    Push(c, 0x0u);  // 005623DE push 0x00
    Push(c, 0x0u);  // 005623E0 push 0x00
    Push(c, 0x0u);  // 005623E2 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005623EA);  // 005623E4 call [0x0092216C]
    c.eax = R32(0x921E04u);  // 005623EA mov eax, [0x00921E04]
    c.esp = c.esp + 0x18u;  // 005623EF add esp, 0x18
    if (c.eax != 0) {  // 005623F4 jz 0x005623FB
        c.eax = c.eax + 0x4u;  // 005623F6 add eax, 0x04
        goto loc_005623FD;  // 005623F9 jmp 0x005623FD
    }
    c.eax = 0u;  // 005623FB xor eax, eax
loc_005623FD:
    c.edi = R32(c.eax);  // 005623FD mov edi, [eax]
    Push(c, 0xCu);  // 005623FF push 0x0C
    CallAt(c, R32(0x922928u), 0x00562407);  // 00562401 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00562407 add esp, 0x04
    if (c.eax != 0) {  // 0056240C jz 0x00562420
        W32(c.eax, 0x7F5BA0u);  // 0056240E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x53EF70u);  // 00562414 mov dword ptr [eax+0x04], 0x53EF70
        W32(c.eax + 0x8u, c.edi);  // 0056241B mov [eax+0x08], edi
        goto loc_00562422;  // 0056241E jmp 0x00562422
    }
    c.eax = 0u;  // 00562420 xor eax, eax
loc_00562422:
    Push(c, 0x0u);  // 00562422 push 0x00
    Push(c, c.eax);  // 00562424 push eax
    Push(c, c.edi);  // 00562425 push edi
    Push(c, 0x0u);  // 00562426 push 0x00
    Push(c, 0x0u);  // 00562428 push 0x00
    Push(c, 0x0u);  // 0056242A push 0x00
    CallAt(c, R32(0x92216Cu), 0x00562432);  // 0056242C call [0x0092216C]
    c.eax = R32(0x921E04u);  // 00562432 mov eax, [0x00921E04]
    c.esp = c.esp + 0x18u;  // 00562437 add esp, 0x18
    if (c.eax != 0) {  // 0056243C jz 0x00562443
        c.ecx = c.eax + 0x4u;  // 0056243E lea ecx, [eax+0x04]
        goto loc_00562445;  // 00562441 jmp 0x00562445
    }
    c.ecx = 0u;  // 00562443 xor ecx, ecx
loc_00562445:
    c.eax = 0x5BD86D7Cu;  // 00562445 mov eax, 0x5BD86D7C
    Push(c, c.eax);  // 0056244A push eax
    Push(c, c.ecx);  // 0056244B push ecx
    c.ecx = R32(c.ecx);  // 0056244C mov ecx, [ecx]
    c.eax = c.esp;  // 0056244E mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00562450 mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 00562454 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0056245B);  // 00562456 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0056245B add esp, 0x08
    Push(c, 0x804A64u);  // 0056245E push 0x804A64
    c.ecx = c.esp + 0x18u;  // 00562463 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0056246C);  // 00562467 call 0x0011EB50
    Push(c, 0x0u);  // 0056246C push 0x00
    Push(c, 0x0u);  // 0056246E push 0x00
    Push(c, 0x0u);  // 00562470 push 0x00
    c.edx = c.esp + 0x20u;  // 00562472 lea edx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 00562476 push 0xD786B4C
    Push(c, c.edx);  // 0056247B push edx
    W32(c.esp + 0x64u, 0x2u);  // 0056247C mov dword ptr [esp+0x64], 0x02
    CallAt(c, R32(0x9221C4u), 0x0056248A);  // 00562484 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0056248A add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0056248D lea ecx, [esp+0x14]
    c.edi = c.eax;  // 00562491 mov edi, eax
    W32(c.esp + 0x50u, c.esi);  // 00562493 mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x0056249C);  // 00562497 call 0x0011D640
    Push(c, 0x804A48u);  // 0056249C push 0x804A48
    c.ecx = c.esp + 0x18u;  // 005624A1 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005624AA);  // 005624A5 call 0x0011EB50
    Push(c, 0x0u);  // 005624AA push 0x00
    Push(c, 0x0u);  // 005624AC push 0x00
    Push(c, 0x0u);  // 005624AE push 0x00
    c.eax = c.esp + 0x20u;  // 005624B0 lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 005624B4 push 0xD786B4C
    Push(c, c.eax);  // 005624B9 push eax
    W32(c.esp + 0x64u, 0x3u);  // 005624BA mov dword ptr [esp+0x64], 0x03
    CallAt(c, R32(0x9221C4u), 0x005624C8);  // 005624C2 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005624C8 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 005624CB lea ecx, [esp+0x14]
    c.ebx = c.eax;  // 005624CF mov ebx, eax
    W32(c.esp + 0x50u, c.esi);  // 005624D1 mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x005624DA);  // 005624D5 call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 005624DA lea ecx, [esp+0x20]
    Push(c, 0x8025C8u);  // 005624DE push 0x8025C8
    Push(c, c.ecx);  // 005624E3 push ecx
    CallAt(c, 0x0011D890, 0x005624E9);  // 005624E4 call 0x0011D890
    c.eax = R32(c.eax);  // 005624E9 mov eax, [eax]
    Push(c, c.eax);  // 005624EB push eax
    Push(c, 0xE2A210CFu);  // 005624EC push 0xE2A210CF
    Push(c, c.edi);  // 005624F1 push edi
    CallAt(c, R32(0x9221BCu), 0x005624F8);  // 005624F2 call [0x009221BC]
    c.edx = c.esp + 0x34u;  // 005624F8 lea edx, [esp+0x34]
    Push(c, 0x802618u);  // 005624FC push 0x802618
    Push(c, c.edx);  // 00562501 push edx
    CallAt(c, 0x0011D890, 0x00562507);  // 00562502 call 0x0011D890
    c.eax = R32(c.eax);  // 00562507 mov eax, [eax]
    Push(c, c.eax);  // 00562509 push eax
    Push(c, 0xE2A210CFu);  // 0056250A push 0xE2A210CF
    Push(c, c.ebx);  // 0056250F push ebx
    CallAt(c, R32(0x9221BCu), 0x00562516);  // 00562510 call [0x009221BC]
    c.eax = R32(0x921E04u);  // 00562516 mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x89Cu);  // 0056251B mov ecx, [eax+0x89C]
    c.esp = c.esp + 0x28u;  // 00562521 add esp, 0x28
    if (c.ecx != 0) goto loc_00563067;  // 00562526 jnz 0x00563067
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x84Du)));  // 0056252C mov cl, byte ptr [eax+0x84D]
    if ((c.ecx & 0xFF) != 0) goto loc_00563067;  // 00562534 jnz 0x00563067
    c.edi = R32(c.eax + 0x4u);  // 0056253A mov edi, [eax+0x04]
    Push(c, 0xCu);  // 0056253D push 0x0C
    CallAt(c, R32(0x922928u), 0x00562545);  // 0056253F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00562545 add esp, 0x04
    if (c.eax != 0) {  // 0056254A jz 0x0056255E
        W32(c.eax, 0x7F5BA0u);  // 0056254C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5339D0u);  // 00562552 mov dword ptr [eax+0x04], 0x5339D0
        W32(c.eax + 0x8u, c.edi);  // 00562559 mov [eax+0x08], edi
        goto loc_00562560;  // 0056255C jmp 0x00562560
    }
    c.eax = 0u;  // 0056255E xor eax, eax
loc_00562560:
    Push(c, 0x0u);  // 00562560 push 0x00
    Push(c, c.eax);  // 00562562 push eax
    Push(c, c.edi);  // 00562563 push edi
    Push(c, 0x0u);  // 00562564 push 0x00
    Push(c, 0x0u);  // 00562566 push 0x00
    Push(c, 0x0u);  // 00562568 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00562570);  // 0056256A call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00562570 add esp, 0x18
    Push(c, 0x8052E0u);  // 00562573 push 0x8052E0
    c.ecx = c.esp + 0x18u;  // 00562578 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00562581);  // 0056257C call 0x0011EB50
    c.eax = c.esp + 0x14u;  // 00562581 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00562585 push eax
    W32(c.esp + 0x54u, 0x4u);  // 00562586 mov dword ptr [esp+0x54], 0x04
    CallAt(c, R32(0x922494u), 0x00562594);  // 0056258E call [0x00922494]
    Push(c, 0xBF800000u);  // 00562594 push 0xBF800000
    Push(c, c.eax);  // 00562599 push eax
    CallAt(c, R32(0x9224A4u), 0x005625A0);  // 0056259A call [0x009224A4]
    c.esp = c.esp + 0xCu;  // 005625A0 add esp, 0x0C
    c.ecx = c.esp + 0x14u;  // 005625A3 lea ecx, [esp+0x14]
    W32(c.esp + 0x50u, c.esi);  // 005625A7 mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x005625B0);  // 005625AB call 0x0011D640
    Push(c, 0x8052E0u);  // 005625B0 push 0x8052E0
    c.ecx = c.esp + 0x18u;  // 005625B5 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005625BE);  // 005625B9 call 0x0011EB50
    c.ecx = c.esp + 0x14u;  // 005625BE lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 005625C2 push ecx
    W32(c.esp + 0x54u, 0x5u);  // 005625C3 mov dword ptr [esp+0x54], 0x05
    CallAt(c, R32(0x922494u), 0x005625D1);  // 005625CB call [0x00922494]
    Push(c, c.eax);  // 005625D1 push eax
    CallAt(c, 0x0011E7C0, 0x005625D7);  // 005625D2 call 0x0011E7C0
    c.esp = c.esp + 0x8u;  // 005625D7 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 005625DA lea ecx, [esp+0x14]
    W32(c.esp + 0x50u, c.esi);  // 005625DE mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x005625E7);  // 005625E2 call 0x0011D640
    Push(c, 0x8052CCu);  // 005625E7 push 0x8052CC
    c.ecx = c.esp + 0x18u;  // 005625EC lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005625F5);  // 005625F0 call 0x0011EB50
    c.edx = c.esp + 0x14u;  // 005625F5 lea edx, [esp+0x14]
    Push(c, c.edx);  // 005625F9 push edx
    W32(c.esp + 0x54u, 0x6u);  // 005625FA mov dword ptr [esp+0x54], 0x06
    CallAt(c, R32(0x922494u), 0x00562608);  // 00562602 call [0x00922494]
    c.ecx = R32(0x921E04u);  // 00562608 mov ecx, [0x00921E04]
    W32(c.ecx + 0x9A0u, c.eax);  // 0056260E mov [ecx+0x9A0], eax
    c.esp = c.esp + 0x4u;  // 00562614 add esp, 0x04
    c.ecx = c.esp + 0x14u;  // 00562617 lea ecx, [esp+0x14]
    W32(c.esp + 0x50u, c.esi);  // 0056261B mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x00562624);  // 0056261F call 0x0011D640
    c.edx = R32(0x921E04u);  // 00562624 mov edx, [0x00921E04]
    c.edi = R32(c.edx + 0x9A0u);  // 0056262A mov edi, [edx+0x9A0]
    Push(c, 0x0u);  // 00562630 push 0x00
    Push(c, c.edi);  // 00562632 push edi
    CallAt(c, R32(0x9224A4u), 0x00562639);  // 00562633 call [0x009224A4]
    Push(c, c.edi);  // 00562639 push edi
    CallAt(c, 0x0011E780, 0x0056263F);  // 0056263A call 0x0011E780
    c.esp = c.esp + 0xCu;  // 0056263F add esp, 0x0C
    Push(c, 0x8052BCu);  // 00562642 push 0x8052BC
    c.ecx = c.esp + 0x18u;  // 00562647 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00562650);  // 0056264B call 0x0011EB50
    c.eax = R32(0x921E04u);  // 00562650 mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x9A0u);  // 00562655 mov ecx, [eax+0x9A0]
    c.eax = R32(c.eax + 0x890u);  // 0056265B mov eax, [eax+0x890]
    Push(c, c.ecx);  // 00562661 push ecx
    c.ecx = c.esp + 0x18u;  // 00562662 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00562666 push ecx
    Push(c, c.eax);  // 00562667 push eax
    W32(c.esp + 0x5Cu, 0x7u);  // 00562668 mov dword ptr [esp+0x5C], 0x07
    CallAt(c, R32(0x922548u), 0x00562676);  // 00562670 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 00562676 add esp, 0x0C
    c.ecx = c.esp + 0x14u;  // 00562679 lea ecx, [esp+0x14]
    W32(c.esp + 0x50u, c.esi);  // 0056267D mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x00562686);  // 00562681 call 0x0011D640
    Push(c, 0x8052ACu);  // 00562686 push 0x8052AC
    c.ecx = c.esp + 0x18u;  // 0056268B lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00562694);  // 0056268F call 0x0011EB50
    W32(c.esp + 0x50u, 0x8u);  // 00562694 mov dword ptr [esp+0x50], 0x08
    c.eax = R32(0x921E04u);  // 0056269C mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x9A0u);  // 005626A1 mov ecx, [eax+0x9A0]
    c.eax = R32(c.eax + 0x934u);  // 005626A7 mov eax, [eax+0x934]
    Push(c, c.ecx);  // 005626AD push ecx
    c.edx = c.esp + 0x18u;  // 005626AE lea edx, [esp+0x18]
    Push(c, c.edx);  // 005626B2 push edx
    Push(c, c.eax);  // 005626B3 push eax
    CallAt(c, R32(0x922548u), 0x005626BA);  // 005626B4 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 005626BA add esp, 0x0C
    c.ecx = c.esp + 0x14u;  // 005626BD lea ecx, [esp+0x14]
    W32(c.esp + 0x50u, c.esi);  // 005626C1 mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x005626CA);  // 005626C5 call 0x0011D640
    Push(c, 0x805298u);  // 005626CA push 0x805298
    c.ecx = c.esp + 0x18u;  // 005626CF lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005626D8);  // 005626D3 call 0x0011EB50
    c.eax = R32(0x921E04u);  // 005626D8 mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x9A0u);  // 005626DD mov ecx, [eax+0x9A0]
    c.eax = R32(c.eax + 0x848u);  // 005626E3 mov eax, [eax+0x848]
    Push(c, c.ecx);  // 005626E9 push ecx
    c.ecx = c.esp + 0x18u;  // 005626EA lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005626EE push ecx
    Push(c, c.eax);  // 005626EF push eax
    W32(c.esp + 0x5Cu, 0x9u);  // 005626F0 mov dword ptr [esp+0x5C], 0x09
    CallAt(c, R32(0x922548u), 0x005626FE);  // 005626F8 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 005626FE add esp, 0x0C
    c.ecx = c.esp + 0x14u;  // 00562701 lea ecx, [esp+0x14]
    W32(c.esp + 0x50u, c.esi);  // 00562705 mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x0056270E);  // 00562709 call 0x0011D640
    Push(c, 0x805284u);  // 0056270E push 0x805284
    c.ecx = c.esp + 0x18u;  // 00562713 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0056271C);  // 00562717 call 0x0011EB50
    c.eax = R32(0x921E04u);  // 0056271C mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x9A0u);  // 00562721 mov ecx, [eax+0x9A0]
    c.eax = R32(c.eax + 0x860u);  // 00562727 mov eax, [eax+0x860]
    Push(c, c.ecx);  // 0056272D push ecx
    c.edx = c.esp + 0x18u;  // 0056272E lea edx, [esp+0x18]
    Push(c, c.edx);  // 00562732 push edx
    Push(c, c.eax);  // 00562733 push eax
    W32(c.esp + 0x5Cu, 0xAu);  // 00562734 mov dword ptr [esp+0x5C], 0x0A
    CallAt(c, R32(0x922548u), 0x00562742);  // 0056273C call [0x00922548]
    c.esp = c.esp + 0xCu;  // 00562742 add esp, 0x0C
    c.ecx = c.esp + 0x14u;  // 00562745 lea ecx, [esp+0x14]
    W32(c.esp + 0x50u, c.esi);  // 00562749 mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x00562752);  // 0056274D call 0x0011D640
    Push(c, 0x83AB88u);  // 00562752 push 0x83AB88
    c.ecx = c.esp + 0x18u;  // 00562757 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00562760);  // 0056275B call 0x0011EB50
    c.eax = R32(0x921E18u);  // 00562760 mov eax, [0x00921E18]
    Push(c, c.eax);  // 00562765 push eax
    c.ecx = c.esp + 0x40u;  // 00562766 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 0056276A push ecx
    W32(c.esp + 0x58u, 0xBu);  // 0056276B mov dword ptr [esp+0x58], 0x0B
    CallAt(c, R32(0x922B20u), 0x00562779);  // 00562773 call [0x00922B20]
    c.edx = R32(c.eax);  // 00562779 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0056277B mov ecx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.edx);  // 0056277E mov [esp+0x2C], edx
    c.edx = R32(c.eax + 0x8u);  // 00562782 mov edx, [eax+0x08]
    LoadSS(c, 2, R32(c.esp + 0x2Cu));  // 00562785 movss xmm2, dword ptr [esp+0x2C]
    W32(c.esp + 0x30u, c.ecx);  // 0056278B mov [esp+0x30], ecx
    LoadSS(c, 1, R32(c.esp + 0x30u));  // 0056278F movss xmm1, dword ptr [esp+0x30]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(0x7E5BF0u));  // 00562795 addss xmm1, [0x007E5BF0]
    Push(c, 0x0u);  // 0056279D push 0x00
    c.eax = c.esp + 0x3Cu;  // 0056279F lea eax, [esp+0x3C]
    W32(c.esp + 0x38u, c.edx);  // 005627A3 mov [esp+0x38], edx
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 005627A7 movss xmm0, dword ptr [esp+0x38]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EB3Cu));  // 005627AD addss xmm0, [0x0083EB3C]
    Push(c, c.eax);  // 005627B5 push eax
    c.ecx = c.esp + 0x24u;  // 005627B6 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 005627BA push ecx
    W32(c.esp + 0x44u, c.xmm[2].u[0]);  // 005627BB movss [esp+0x44], xmm2
    W32(c.esp + 0x48u, c.xmm[1].u[0]);  // 005627C1 movss [esp+0x48], xmm1
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 005627C7 movss [esp+0x4C], xmm0
    CallAt(c, R32(0x9222F0u), 0x005627D3);  // 005627CD call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 005627D3 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 005627D6 lea ecx, [esp+0x14]
    c.edi = c.eax;  // 005627DA mov edi, eax
    W32(c.esp + 0x50u, c.esi);  // 005627DC mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x005627E5);  // 005627E0 call 0x0011D640
    Push(c, 0x83AB88u);  // 005627E5 push 0x83AB88
    c.ecx = c.esp + 0x18u;  // 005627EA lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005627F3);  // 005627EE call 0x0011EB50
    c.edx = R32(0x921E18u);  // 005627F3 mov edx, [0x00921E18]
    Push(c, c.edx);  // 005627F9 push edx
    c.eax = c.esp + 0x40u;  // 005627FA lea eax, [esp+0x40]
    Push(c, c.eax);  // 005627FE push eax
    W32(c.esp + 0x58u, 0xCu);  // 005627FF mov dword ptr [esp+0x58], 0x0C
    CallAt(c, R32(0x922B20u), 0x0056280D);  // 00562807 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0056280D mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0056280F mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00562812 mov eax, [eax+0x08]
    W32(c.esp + 0x2Cu, c.ecx);  // 00562815 mov [esp+0x2C], ecx
    LoadSS(c, 2, R32(c.esp + 0x2Cu));  // 00562819 movss xmm2, dword ptr [esp+0x2C]
    W32(c.esp + 0x30u, c.edx);  // 0056281F mov [esp+0x30], edx
    LoadSS(c, 1, R32(c.esp + 0x30u));  // 00562823 movss xmm1, dword ptr [esp+0x30]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(0x7E5BF0u);  // 00562829 subss xmm1, [0x007E5BF0]
    Push(c, 0x0u);  // 00562831 push 0x00
    c.ecx = c.esp + 0x3Cu;  // 00562833 lea ecx, [esp+0x3C]
    W32(c.esp + 0x38u, c.eax);  // 00562837 mov [esp+0x38], eax
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 0056283B movss xmm0, dword ptr [esp+0x38]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EB3Cu));  // 00562841 addss xmm0, [0x0083EB3C]
    Push(c, c.ecx);  // 00562849 push ecx
    c.edx = c.esp + 0x24u;  // 0056284A lea edx, [esp+0x24]
    Push(c, c.edx);  // 0056284E push edx
    W32(c.esp + 0x44u, c.xmm[2].u[0]);  // 0056284F movss [esp+0x44], xmm2
    W32(c.esp + 0x48u, c.xmm[1].u[0]);  // 00562855 movss [esp+0x48], xmm1
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0056285B movss [esp+0x4C], xmm0
    CallAt(c, R32(0x9222F0u), 0x00562867);  // 00562861 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 00562867 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0056286A lea ecx, [esp+0x14]
    c.ebp = c.eax;  // 0056286E mov ebp, eax
    W32(c.esp + 0x50u, c.esi);  // 00562870 mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x00562879);  // 00562874 call 0x0011D640
    c.eax = R32(0x921E04u);  // 00562879 mov eax, [0x00921E04]
    c.eax = R32(c.eax + 0x7F8u);  // 0056287E mov eax, [eax+0x7F8]
    Push(c, c.eax);  // 00562884 push eax
    Push(c, c.edi);  // 00562885 push edi
    CallAt(c, R32(0x9224FCu), 0x0056288C);  // 00562886 call [0x009224FC]
    c.ecx = R32(0x921E04u);  // 0056288C mov ecx, [0x00921E04]
    c.eax = R32(c.ecx + 0x7F8u);  // 00562892 mov eax, [ecx+0x7F8]
    Push(c, c.eax);  // 00562898 push eax
    Push(c, c.ebp);  // 00562899 push ebp
    CallAt(c, R32(0x9224FCu), 0x005628A0);  // 0056289A call [0x009224FC]
    c.esp = c.esp + 0x10u;  // 005628A0 add esp, 0x10
    Push(c, 0x83AB88u);  // 005628A3 push 0x83AB88
    c.ecx = c.esp + 0x18u;  // 005628A8 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005628B1);  // 005628AC call 0x0011EB50
    c.edx = R32(0x921E18u);  // 005628B1 mov edx, [0x00921E18]
    Push(c, c.edx);  // 005628B7 push edx
    c.eax = c.esp + 0x40u;  // 005628B8 lea eax, [esp+0x40]
    Push(c, c.eax);  // 005628BC push eax
    W32(c.esp + 0x58u, 0xDu);  // 005628BD mov dword ptr [esp+0x58], 0x0D
    CallAt(c, R32(0x922B20u), 0x005628CB);  // 005628C5 call [0x00922B20]
    c.ecx = R32(c.eax);  // 005628CB mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 005628CD mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 005628D0 mov eax, [eax+0x08]
    W32(c.esp + 0x2Cu, c.ecx);  // 005628D3 mov [esp+0x2C], ecx
    LoadSS(c, 2, R32(c.esp + 0x2Cu));  // 005628D7 movss xmm2, dword ptr [esp+0x2C]
    W32(c.esp + 0x30u, c.edx);  // 005628DD mov [esp+0x30], edx
    LoadSS(c, 1, R32(c.esp + 0x30u));  // 005628E1 movss xmm1, dword ptr [esp+0x30]
    Push(c, 0x0u);  // 005628E7 push 0x00
    c.ecx = c.esp + 0x3Cu;  // 005628E9 lea ecx, [esp+0x3C]
    W32(c.esp + 0x38u, c.eax);  // 005628ED mov [esp+0x38], eax
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 005628F1 movss xmm0, dword ptr [esp+0x38]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83ECD0u);  // 005628F7 subss xmm0, [0x0083ECD0]
    Push(c, c.ecx);  // 005628FF push ecx
    c.edx = c.esp + 0x24u;  // 00562900 lea edx, [esp+0x24]
    Push(c, c.edx);  // 00562904 push edx
    W32(c.esp + 0x44u, c.xmm[2].u[0]);  // 00562905 movss [esp+0x44], xmm2
    W32(c.esp + 0x48u, c.xmm[1].u[0]);  // 0056290B movss [esp+0x48], xmm1
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 00562911 movss [esp+0x4C], xmm0
    CallAt(c, R32(0x9222F0u), 0x0056291D);  // 00562917 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 0056291D add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 00562920 lea ecx, [esp+0x14]
    c.ebx = c.eax;  // 00562924 mov ebx, eax
    W32(c.esp + 0x50u, c.esi);  // 00562926 mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x0056292F);  // 0056292A call 0x0011D640
    Push(c, 0x838A54u);  // 0056292F push 0x838A54
    c.ecx = c.esp + 0x18u;  // 00562934 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0056293D);  // 00562938 call 0x0011EB50
    Push(c, c.ecx);  // 0056293D push ecx
    c.eax = c.esp + 0x18u;  // 0056293E lea eax, [esp+0x18]
    c.ecx = c.esp;  // 00562942 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 00562944 mov [esp+0x24], esp
    Push(c, c.eax);  // 00562948 push eax
    W32(c.esp + 0x58u, 0xEu);  // 00562949 mov dword ptr [esp+0x58], 0x0E
    CallAt(c, 0x0011D5E0, 0x00562956);  // 00562951 call 0x0011D5E0
    Push(c, c.ebx);  // 00562956 push ebx
    CallAt(c, R32(0x922C44u), 0x0056295D);  // 00562957 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0056295D add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 00562960 lea ecx, [esp+0x14]
    W32(c.esp + 0x50u, c.esi);  // 00562964 mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x0056296D);  // 00562968 call 0x0011D640
    Push(c, 0x7FC0E4u);  // 0056296D push 0x7FC0E4
    c.ecx = c.esp + 0x18u;  // 00562972 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0056297B);  // 00562976 call 0x0011EB50
    c.eax = R32(c.esp + 0x14u);  // 0056297B mov eax, [esp+0x14]
    ua = c.eax;
    W32(c.esp + 0x50u, 0xFu);  // 00562981 mov dword ptr [esp+0x50], 0x0F
    if (ua != 0) {  // 00562989 jz 0x00562990
        c.eax = c.eax + 0x6u;  // 0056298B add eax, 0x06
        goto loc_00562992;  // 0056298E jmp 0x00562992
    }
    c.eax = 0u;  // 00562990 xor eax, eax
loc_00562992:
    Push(c, 0x1u);  // 00562992 push 0x01
    Push(c, 0x3F000000u);  // 00562994 push 0x3F000000
    Push(c, 0x0u);  // 00562999 push 0x00
    Push(c, 0x635E641Au);  // 0056299B push 0x635E641A
    Push(c, c.eax);  // 005629A0 push eax
    CallAt(c, R32(0x922A30u), 0x005629A7);  // 005629A1 call [0x00922A30]
    c.esp = c.esp + 0x14u;  // 005629A7 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 005629AA lea ecx, [esp+0x14]
    W32(c.esp + 0x1Cu, c.eax);  // 005629AE mov [esp+0x1C], eax
    W32(c.esp + 0x50u, c.esi);  // 005629B2 mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x005629BB);  // 005629B6 call 0x0011D640
    c.eax = R32(0x921E04u);  // 005629BB mov eax, [0x00921E04]
    if (c.eax != 0) {  // 005629C2 jz 0x005629C9
        c.ecx = c.eax + 0x4u;  // 005629C4 lea ecx, [eax+0x04]
        goto loc_005629CB;  // 005629C7 jmp 0x005629CB
    }
    c.ecx = 0u;  // 005629C9 xor ecx, ecx
loc_005629CB:
    c.eax = 0x635E641Au;  // 005629CB mov eax, 0x635E641A
    Push(c, c.eax);  // 005629D0 push eax
    Push(c, c.ecx);  // 005629D1 push ecx
    c.ecx = R32(c.ecx);  // 005629D2 mov ecx, [ecx]
    c.eax = c.esp;  // 005629D4 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 005629D6 mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 005629DA mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005629E1);  // 005629DC call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005629E1 add esp, 0x08
    Push(c, 0x805278u);  // 005629E4 push 0x805278
    c.ecx = c.esp + 0x18u;  // 005629E9 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005629F2);  // 005629ED call 0x0011EB50
    Push(c, 0x0u);  // 005629F2 push 0x00
    Push(c, 0x25635B90u);  // 005629F4 push 0x25635B90
    c.edx = c.esp + 0x1Cu;  // 005629F9 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005629FD push edx
    Push(c, c.edi);  // 005629FE push edi
    W32(c.esp + 0x60u, 0x10u);  // 005629FF mov dword ptr [esp+0x60], 0x10
    CallAt(c, R32(0x9221E8u), 0x00562A0D);  // 00562A07 call [0x009221E8]
    c.esp = c.esp + 0x10u;  // 00562A0D add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 00562A10 lea ecx, [esp+0x14]
    W32(c.esp + 0x18u, c.eax);  // 00562A14 mov [esp+0x18], eax
    W32(c.esp + 0x50u, c.esi);  // 00562A18 mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x00562A21);  // 00562A1C call 0x0011D640
    c.eax = 0x25635B90u;  // 00562A21 mov eax, 0x25635B90
    Push(c, c.eax);  // 00562A26 push eax
    Push(c, c.ecx);  // 00562A27 push ecx
    c.eax = c.esp;  // 00562A28 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00562A2A mov [esp+0x28], esp
    W32(c.eax, c.edi);  // 00562A2E mov [eax], edi
    CallAt(c, 0x0011E570, 0x00562A35);  // 00562A30 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00562A35 add esp, 0x08
    Push(c, 0x80526Cu);  // 00562A38 push 0x80526C
    c.ecx = c.esp + 0x18u;  // 00562A3D lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00562A46);  // 00562A41 call 0x0011EB50
    Push(c, 0x0u);  // 00562A46 push 0x00
    Push(c, 0x25635B90u);  // 00562A48 push 0x25635B90
    c.eax = c.esp + 0x1Cu;  // 00562A4D lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00562A51 push eax
    Push(c, c.ebp);  // 00562A52 push ebp
    W32(c.esp + 0x60u, 0x11u);  // 00562A53 mov dword ptr [esp+0x60], 0x11
    CallAt(c, R32(0x9221E8u), 0x00562A61);  // 00562A5B call [0x009221E8]
    c.esp = c.esp + 0x10u;  // 00562A61 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 00562A64 lea ecx, [esp+0x14]
    W32(c.esp + 0x20u, c.eax);  // 00562A68 mov [esp+0x20], eax
    W32(c.esp + 0x50u, c.esi);  // 00562A6C mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x00562A75);  // 00562A70 call 0x0011D640
    c.eax = 0x25635B90u;  // 00562A75 mov eax, 0x25635B90
    Push(c, c.eax);  // 00562A7A push eax
    Push(c, c.ecx);  // 00562A7B push ecx
    c.eax = c.esp;  // 00562A7C mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00562A7E mov [esp+0x1C], esp
    W32(c.eax, c.ebp);  // 00562A82 mov [eax], ebp
    CallAt(c, 0x0011E570, 0x00562A89);  // 00562A84 call 0x0011E570
    c.ecx = R32(c.esp + 0x24u);  // 00562A89 mov ecx, [esp+0x24]
    Push(c, 0x0u);  // 00562A8D push 0x00
    Push(c, 0x2B85F9CEu);  // 00562A8F push 0x2B85F9CE
    Push(c, c.ecx);  // 00562A94 push ecx
    CallAt(c, R32(0x922A34u), 0x00562A9B);  // 00562A95 call [0x00922A34]
    c.edx = R32(c.esp + 0x2Cu);  // 00562A9B mov edx, [esp+0x2C]
    Push(c, c.edx);  // 00562A9F push edx
    CallAt(c, R32(0x9221ECu), 0x00562AA6);  // 00562AA0 call [0x009221EC]
    c.eax = R32(c.esp + 0x38u);  // 00562AA6 mov eax, [esp+0x38]
    Push(c, c.eax);  // 00562AAA push eax
    CallAt(c, R32(0x9221ECu), 0x00562AB1);  // 00562AAB call [0x009221EC]
    c.ecx = R32(0x921E04u);  // 00562AB1 mov ecx, [0x00921E04]
    c.eax = R32(c.ecx + 0x7F8u);  // 00562AB7 mov eax, [ecx+0x7F8]
    Push(c, c.ebx);  // 00562ABD push ebx
    Push(c, c.eax);  // 00562ABE push eax
    CallAt(c, R32(0x9224FCu), 0x00562AC5);  // 00562ABF call [0x009224FC]
    Push(c, 0x40200000u);  // 00562AC5 push 0x40200000
    CallAt(c, 0x0011E4F0, 0x00562ACF);  // 00562ACA call 0x0011E4F0
    c.edx = R32(0x921E04u);  // 00562ACF mov edx, [0x00921E04]
    W8(c.edx + 0x260u, uint8_t(0x0u));  // 00562AD5 mov byte ptr [edx+0x260], 0x00
    c.eax = R32(0x921E04u);  // 00562ADC mov eax, [0x00921E04]
    c.esp = c.esp + 0x28u;  // 00562AE1 add esp, 0x28
    if (c.eax != 0) {  // 00562AE6 jz 0x00562AED
        c.ecx = c.eax + 0x4u;  // 00562AE8 lea ecx, [eax+0x04]
        goto loc_00562AEF;  // 00562AEB jmp 0x00562AEF
    }
    c.ecx = 0u;  // 00562AED xor ecx, ecx
loc_00562AEF:
    c.xmm[0] = X86Xmm{};  // 00562AEF xorps xmm0, xmm0
    c.eax = c.esp + 0x13u;  // 00562AF2 lea eax, [esp+0x13]
    Push(c, c.eax);  // 00562AF6 push eax
    c.edx = c.esp + 0x24u;  // 00562AF7 lea edx, [esp+0x24]
    Push(c, c.edx);  // 00562AFB push edx
    Push(c, c.ecx);  // 00562AFC push ecx
    c.ecx = R32(c.ecx);  // 00562AFD mov ecx, [ecx]
    c.eax = c.esp;  // 00562AFF mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00562B01 mov [esp+0x28], esp
    Push(c, 0x148CE0u);  // 00562B05 push 0x148CE0
    Push(c, 0x0u);  // 00562B0A push 0x00
    Push(c, 0x0u);  // 00562B0C push 0x00
    Push(c, 0x0u);  // 00562B0E push 0x00
    Push(c, 0x0u);  // 00562B10 push 0x00
    W8(c.esp + 0x33u, uint8_t(0x1u));  // 00562B12 mov byte ptr [esp+0x33], 0x01
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00562B17 movss [esp+0x40], xmm0
    W32(c.eax, c.ecx);  // 00562B1D mov [eax], ecx
    CallAt(c, 0x0045B590, 0x00562B24);  // 00562B1F call 0x0045B590
    c.eax = R32(0x921E04u);  // 00562B24 mov eax, [0x00921E04]
    c.esp = c.esp + 0x20u;  // 00562B29 add esp, 0x20
    if (c.eax != 0) {  // 00562B2E jz 0x00562B35
        c.eax = c.eax + 0x4u;  // 00562B30 add eax, 0x04
        goto loc_00562B37;  // 00562B33 jmp 0x00562B37
    }
    c.eax = 0u;  // 00562B35 xor eax, eax
loc_00562B37:
    c.edx = R32(c.eax);  // 00562B37 mov edx, [eax]
    Push(c, 0xCu);  // 00562B39 push 0x0C
    W32(c.esp + 0x18u, c.edx);  // 00562B3B mov [esp+0x18], edx
    CallAt(c, R32(0x922928u), 0x00562B45);  // 00562B3F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00562B45 add esp, 0x04
    if (c.eax != 0) {  // 00562B4A jz 0x00562B62
        c.ecx = R32(c.esp + 0x14u);  // 00562B4C mov ecx, [esp+0x14]
        W32(c.eax, 0x7F5BA0u);  // 00562B50 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x53F4F0u);  // 00562B56 mov dword ptr [eax+0x04], 0x53F4F0
        W32(c.eax + 0x8u, c.ecx);  // 00562B5D mov [eax+0x08], ecx
        goto loc_00562B64;  // 00562B60 jmp 0x00562B64
    }
    c.eax = 0u;  // 00562B62 xor eax, eax
loc_00562B64:
    c.edx = R32(c.esp + 0x14u);  // 00562B64 mov edx, [esp+0x14]
    Push(c, 0x0u);  // 00562B68 push 0x00
    Push(c, c.eax);  // 00562B6A push eax
    Push(c, c.edx);  // 00562B6B push edx
    Push(c, 0x0u);  // 00562B6C push 0x00
    Push(c, 0x0u);  // 00562B6E push 0x00
    Push(c, 0x0u);  // 00562B70 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00562B78);  // 00562B72 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00562B78 add esp, 0x18
    Push(c, 0x805264u);  // 00562B7B push 0x805264
    c.ecx = c.esp + 0x18u;  // 00562B80 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00562B89);  // 00562B84 call 0x0011EB50
    c.eax = R32(c.esp + 0x14u);  // 00562B89 mov eax, [esp+0x14]
    ua = c.eax;
    W32(c.esp + 0x50u, 0x12u);  // 00562B8F mov dword ptr [esp+0x50], 0x12
    if (ua != 0) {  // 00562B97 jz 0x00562B9E
        c.eax = c.eax + 0x6u;  // 00562B99 add eax, 0x06
        goto loc_00562BA0;  // 00562B9C jmp 0x00562BA0
    }
    c.eax = 0u;  // 00562B9E xor eax, eax
loc_00562BA0:
    Push(c, 0x1u);  // 00562BA0 push 0x01
    Push(c, 0x3F000000u);  // 00562BA2 push 0x3F000000
    Push(c, 0x0u);  // 00562BA7 push 0x00
    Push(c, 0x635E6419u);  // 00562BA9 push 0x635E6419
    Push(c, c.eax);  // 00562BAE push eax
    CallAt(c, R32(0x922A30u), 0x00562BB5);  // 00562BAF call [0x00922A30]
    c.esp = c.esp + 0x14u;  // 00562BB5 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 00562BB8 lea ecx, [esp+0x14]
    W32(c.esp + 0x20u, c.eax);  // 00562BBC mov [esp+0x20], eax
    W32(c.esp + 0x50u, c.esi);  // 00562BC0 mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x00562BC9);  // 00562BC4 call 0x0011D640
    c.eax = R32(0x921E04u);  // 00562BC9 mov eax, [0x00921E04]
    if (c.eax != 0) {  // 00562BD0 jz 0x00562BD7
        c.ecx = c.eax + 0x4u;  // 00562BD2 lea ecx, [eax+0x04]
        goto loc_00562BD9;  // 00562BD5 jmp 0x00562BD9
    }
    c.ecx = 0u;  // 00562BD7 xor ecx, ecx
loc_00562BD9:
    c.eax = 0x635E6419u;  // 00562BD9 mov eax, 0x635E6419
    Push(c, c.eax);  // 00562BDE push eax
    Push(c, c.ecx);  // 00562BDF push ecx
    c.ecx = R32(c.ecx);  // 00562BE0 mov ecx, [ecx]
    c.eax = c.esp;  // 00562BE2 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00562BE4 mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 00562BE8 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00562BEF);  // 00562BEA call 0x0011E570
    c.eax = R32(0x921E04u);  // 00562BEF mov eax, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 00562BF4 add esp, 0x08
    if (c.eax != 0) {  // 00562BF9 jz 0x00562C00
        c.ecx = c.eax + 0x4u;  // 00562BFB lea ecx, [eax+0x04]
        goto loc_00562C02;  // 00562BFE jmp 0x00562C02
    }
    c.ecx = 0u;  // 00562C00 xor ecx, ecx
loc_00562C02:
    c.edx = R32(c.ecx);  // 00562C02 mov edx, [ecx]
    c.eax = 0x2B85F9CEu;  // 00562C04 mov eax, 0x2B85F9CE
    Push(c, c.eax);  // 00562C09 push eax
    Push(c, c.ecx);  // 00562C0A push ecx
    c.eax = c.esp;  // 00562C0B mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00562C0D mov [esp+0x24], esp
    W32(c.eax, c.edx);  // 00562C11 mov [eax], edx
    CallAt(c, 0x0011E570, 0x00562C18);  // 00562C13 call 0x0011E570
    c.eax = R32(0x921E04u);  // 00562C18 mov eax, [0x00921E04]
    c.eax = R32(c.eax + 0x7F8u);  // 00562C1D mov eax, [eax+0x7F8]
    Push(c, c.eax);  // 00562C23 push eax
    CallAt(c, R32(0x92250Cu), 0x00562C2A);  // 00562C24 call [0x0092250C]
    Push(c, c.ebx);  // 00562C2A push ebx
    CallAt(c, R32(0x922540u), 0x00562C31);  // 00562C2B call [0x00922540]
    c.ecx = R32(c.esp + 0x30u);  // 00562C31 mov ecx, [esp+0x30]
    Push(c, 0x0u);  // 00562C35 push 0x00
    Push(c, 0x2B85F9CDu);  // 00562C37 push 0x2B85F9CD
    Push(c, c.ecx);  // 00562C3C push ecx
    CallAt(c, R32(0x922A34u), 0x00562C43);  // 00562C3D call [0x00922A34]
    Push(c, 0x3F000000u);  // 00562C43 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x00562C4D);  // 00562C48 call 0x0011E4F0
    c.esp = c.esp + 0x20u;  // 00562C4D add esp, 0x20
    Push(c, 0x82DDA8u);  // 00562C50 push 0x82DDA8
    c.ecx = c.esp + 0x20u;  // 00562C55 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00562C5E);  // 00562C59 call 0x0011EB50
    Push(c, 0x805204u);  // 00562C5E push 0x805204
    c.ecx = c.esp + 0x1Cu;  // 00562C63 lea ecx, [esp+0x1C]
    W32(c.esp + 0x54u, 0x13u);  // 00562C67 mov dword ptr [esp+0x54], 0x13
    CallAt(c, 0x0011EB50, 0x00562C74);  // 00562C6F call 0x0011EB50
    Push(c, 0x0u);  // 00562C74 push 0x00
    Push(c, 0x0u);  // 00562C76 push 0x00
    c.edx = c.esp + 0x24u;  // 00562C78 lea edx, [esp+0x24]
    Push(c, c.edx);  // 00562C7C push edx
    c.eax = c.esp + 0x24u;  // 00562C7D lea eax, [esp+0x24]
    Push(c, c.eax);  // 00562C81 push eax
    W8(c.esp + 0x60u, uint8_t(0x14u));  // 00562C82 mov byte ptr [esp+0x60], 0x14
    CallAt(c, R32(0x9221CCu), 0x00562C8D);  // 00562C87 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00562C8D add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x14u, c.eax);  // 00562C92 mov [esp+0x14], eax
    if (ua == ub) {  // 00562C96 jnz 0x00562CA0
        W32(c.esp + 0x14u, 0x0u);  // 00562C98 mov dword ptr [esp+0x14], 0x00
    }
    c.ebx = R32(0x921E04u);  // 00562CA0 mov ebx, [0x00921E04]
    c.eax = R32(c.ebx + 0x88Cu);  // 00562CA6 mov eax, [ebx+0x88C]
    c.ebx = c.ebx + 0x884u;  // 00562CAC add ebx, 0x884
    if (int32_t(c.eax) == 0) {  // 00562CB4 jnbe 0x00562CC1
        Push(c, 0x4u);  // 00562CB6 push 0x04
        Push(c, 0x1u);  // 00562CB8 push 0x01
        c.ecx = c.ebx;  // 00562CBA mov ecx, ebx
        CallAt(c, 0x00015A90, 0x00562CC1);  // 00562CBC call 0x00015A90
    }
    c.ebx = R32(c.ebx);  // 00562CC1 mov ebx, [ebx]
    c.eax = R32(c.ebx);  // 00562CC3 mov eax, [ebx]
    c.ecx = c.esp + 0x14u;  // 00562CC5 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00562CC9 push ecx
    Push(c, c.eax);  // 00562CCA push eax
    CallAt(c, R32(0x922688u), 0x00562CD1);  // 00562CCB call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00562CD1 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 00562CD4 lea ecx, [esp+0x18]
    W8(c.esp + 0x50u, uint8_t(0x13u));  // 00562CD8 mov byte ptr [esp+0x50], 0x13
    CallAt(c, 0x0011D640, 0x00562CE2);  // 00562CDD call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 00562CE2 lea ecx, [esp+0x1C]
    W32(c.esp + 0x50u, c.esi);  // 00562CE6 mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x00562CEF);  // 00562CEA call 0x0011D640
    Push(c, 0x82DDA8u);  // 00562CEF push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 00562CF4 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00562CFD);  // 00562CF8 call 0x0011EB50
    c.ebx = 0x15u;  // 00562CFD mov ebx, 0x15
    Push(c, 0x8051E4u);  // 00562D02 push 0x8051E4
    c.ecx = c.esp + 0x1Cu;  // 00562D07 lea ecx, [esp+0x1C]
    W32(c.esp + 0x54u, c.ebx);  // 00562D0B mov [esp+0x54], ebx
    CallAt(c, 0x0011EB50, 0x00562D14);  // 00562D0F call 0x0011EB50
    Push(c, 0x0u);  // 00562D14 push 0x00
    Push(c, 0x0u);  // 00562D16 push 0x00
    c.edx = c.esp + 0x1Cu;  // 00562D18 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00562D1C push edx
    c.eax = c.esp + 0x24u;  // 00562D1D lea eax, [esp+0x24]
    Push(c, c.eax);  // 00562D21 push eax
    W8(c.esp + 0x60u, uint8_t(0x16u));  // 00562D22 mov byte ptr [esp+0x60], 0x16
    CallAt(c, R32(0x9221CCu), 0x00562D2D);  // 00562D27 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00562D2D add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x1Cu, c.eax);  // 00562D32 mov [esp+0x1C], eax
    if (ua == ub) {  // 00562D36 jnz 0x00562D40
        W32(c.esp + 0x1Cu, 0x0u);  // 00562D38 mov dword ptr [esp+0x1C], 0x00
    }
    c.ecx = R32(0x921E04u);  // 00562D40 mov ecx, [0x00921E04]
    c.eax = R32(c.ecx + 0x848u);  // 00562D46 mov eax, [ecx+0x848]
    c.edx = c.esp + 0x1Cu;  // 00562D4C lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00562D50 push edx
    Push(c, c.eax);  // 00562D51 push eax
    CallAt(c, R32(0x922688u), 0x00562D58);  // 00562D52 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00562D58 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 00562D5B lea ecx, [esp+0x18]
    W8(c.esp + 0x50u, uint8_t((c.ebx & 0xFF)));  // 00562D5F mov byte ptr [esp+0x50], bl
    CallAt(c, 0x0011D640, 0x00562D68);  // 00562D63 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00562D68 lea ecx, [esp+0x14]
    W32(c.esp + 0x50u, c.esi);  // 00562D6C mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x00562D75);  // 00562D70 call 0x0011D640
    c.eax = R32(0x921E04u);  // 00562D75 mov eax, [0x00921E04]
    if (c.eax != 0) {  // 00562D7C jz 0x00562D83
        c.eax = c.eax + 0x4u;  // 00562D7E add eax, 0x04
        goto loc_00562D85;  // 00562D81 jmp 0x00562D85
    }
    c.eax = 0u;  // 00562D83 xor eax, eax
loc_00562D85:
    c.ebx = R32(c.eax);  // 00562D85 mov ebx, [eax]
    Push(c, 0xCu);  // 00562D87 push 0x0C
    CallAt(c, R32(0x922928u), 0x00562D8F);  // 00562D89 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00562D8F add esp, 0x04
    if (c.eax != 0) {  // 00562D94 jz 0x00562DA8
        W32(c.eax, 0x7F5BA0u);  // 00562D96 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x537EC0u);  // 00562D9C mov dword ptr [eax+0x04], 0x537EC0
        W32(c.eax + 0x8u, c.ebx);  // 00562DA3 mov [eax+0x08], ebx
        goto loc_00562DAA;  // 00562DA6 jmp 0x00562DAA
    }
    c.eax = 0u;  // 00562DA8 xor eax, eax
loc_00562DAA:
    Push(c, 0x0u);  // 00562DAA push 0x00
    Push(c, c.eax);  // 00562DAC push eax
    Push(c, c.ebx);  // 00562DAD push ebx
    Push(c, 0x0u);  // 00562DAE push 0x00
    Push(c, 0x0u);  // 00562DB0 push 0x00
    Push(c, 0x0u);  // 00562DB2 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00562DBA);  // 00562DB4 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00562DBA add esp, 0x18
    Push(c, 0x82DDA8u);  // 00562DBD push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 00562DC2 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00562DCB);  // 00562DC6 call 0x0011EB50
    c.ebx = 0x17u;  // 00562DCB mov ebx, 0x17
    Push(c, 0x802AF0u);  // 00562DD0 push 0x802AF0
    c.ecx = c.esp + 0x1Cu;  // 00562DD5 lea ecx, [esp+0x1C]
    W32(c.esp + 0x54u, c.ebx);  // 00562DD9 mov [esp+0x54], ebx
    CallAt(c, 0x0011EB50, 0x00562DE2);  // 00562DDD call 0x0011EB50
    Push(c, 0x0u);  // 00562DE2 push 0x00
    Push(c, 0x0u);  // 00562DE4 push 0x00
    c.eax = c.esp + 0x1Cu;  // 00562DE6 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00562DEA push eax
    c.ecx = c.esp + 0x24u;  // 00562DEB lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00562DEF push ecx
    W8(c.esp + 0x60u, uint8_t(0x18u));  // 00562DF0 mov byte ptr [esp+0x60], 0x18
    CallAt(c, R32(0x9221CCu), 0x00562DFB);  // 00562DF5 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00562DFB add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x1Cu, c.eax);  // 00562E00 mov [esp+0x1C], eax
    if (ua == ub) {  // 00562E04 jnz 0x00562E0E
        W32(c.esp + 0x1Cu, 0x0u);  // 00562E06 mov dword ptr [esp+0x1C], 0x00
    }
    c.edx = R32(0x921E04u);  // 00562E0E mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x860u);  // 00562E14 mov eax, [edx+0x860]
    c.ecx = c.esp + 0x1Cu;  // 00562E1A lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00562E1E push ecx
    Push(c, c.eax);  // 00562E1F push eax
    CallAt(c, R32(0x922688u), 0x00562E26);  // 00562E20 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00562E26 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 00562E29 lea ecx, [esp+0x18]
    W8(c.esp + 0x50u, uint8_t((c.ebx & 0xFF)));  // 00562E2D mov byte ptr [esp+0x50], bl
    CallAt(c, 0x0011D640, 0x00562E36);  // 00562E31 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00562E36 lea ecx, [esp+0x14]
    W32(c.esp + 0x50u, c.esi);  // 00562E3A mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x00562E43);  // 00562E3E call 0x0011D640
    c.eax = R32(0x921E04u);  // 00562E43 mov eax, [0x00921E04]
    if (c.eax != 0) {  // 00562E4A jz 0x00562E51
        c.ecx = c.eax + 0x4u;  // 00562E4C lea ecx, [eax+0x04]
        goto loc_00562E53;  // 00562E4F jmp 0x00562E53
    }
    c.ecx = 0u;  // 00562E51 xor ecx, ecx
loc_00562E53:
    LoadSS(c, 0, R32(0x83EB20u));  // 00562E53 movss xmm0, dword ptr [0x0083EB20]
    c.edx = c.esp + 0x13u;  // 00562E5B lea edx, [esp+0x13]
    Push(c, c.edx);  // 00562E5F push edx
    c.eax = c.esp + 0x24u;  // 00562E60 lea eax, [esp+0x24]
    Push(c, c.eax);  // 00562E64 push eax
    Push(c, c.ecx);  // 00562E65 push ecx
    c.ecx = R32(c.ecx);  // 00562E66 mov ecx, [ecx]
    c.eax = c.esp;  // 00562E68 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00562E6A mov [esp+0x28], esp
    Push(c, 0x148CE0u);  // 00562E6E push 0x148CE0
    Push(c, 0x0u);  // 00562E73 push 0x00
    Push(c, 0x0u);  // 00562E75 push 0x00
    Push(c, 0x0u);  // 00562E77 push 0x00
    Push(c, 0x0u);  // 00562E79 push 0x00
    W8(c.esp + 0x33u, uint8_t(0x0u));  // 00562E7B mov byte ptr [esp+0x33], 0x00
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00562E80 movss [esp+0x40], xmm0
    W32(c.eax, c.ecx);  // 00562E86 mov [eax], ecx
    CallAt(c, 0x0045B590, 0x00562E8D);  // 00562E88 call 0x0045B590
    c.ecx = R32(0x921E04u);  // 00562E8D mov ecx, [0x00921E04]
    c.esp = c.esp + 0x20u;  // 00562E93 add esp, 0x20
    if (c.ecx != 0) {  // 00562E98 jz 0x00562E9F
        c.ecx = c.ecx + 0x4u;  // 00562E9A add ecx, 0x04
        goto loc_00562EA1;  // 00562E9D jmp 0x00562EA1
    }
    c.ecx = 0u;  // 00562E9F xor ecx, ecx
loc_00562EA1:
    c.edx = R32(c.ecx);  // 00562EA1 mov edx, [ecx]
    c.eax = 0x2B85F9CDu;  // 00562EA3 mov eax, 0x2B85F9CD
    Push(c, c.eax);  // 00562EA8 push eax
    Push(c, c.ecx);  // 00562EA9 push ecx
    c.eax = c.esp;  // 00562EAA mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00562EAC mov [esp+0x28], esp
    W32(c.eax, c.edx);  // 00562EB0 mov [eax], edx
    CallAt(c, 0x0011E570, 0x00562EB7);  // 00562EB2 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00562EB7 add esp, 0x08
    Push(c, 0x805258u);  // 00562EBA push 0x805258
    c.ecx = c.esp + 0x20u;  // 00562EBF lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00562EC8);  // 00562EC3 call 0x0011EB50
    c.eax = R32(0x921E04u);  // 00562EC8 mov eax, [0x00921E04]
    c.eax = R32(c.eax + 0x890u);  // 00562ECD mov eax, [eax+0x890]
    Push(c, 0x0u);  // 00562ED3 push 0x00
    c.ecx = c.esp + 0x20u;  // 00562ED5 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00562ED9 push ecx
    Push(c, c.eax);  // 00562EDA push eax
    W32(c.esp + 0x5Cu, 0x19u);  // 00562EDB mov dword ptr [esp+0x5C], 0x19
    CallAt(c, R32(0x922548u), 0x00562EE9);  // 00562EE3 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 00562EE9 add esp, 0x0C
    c.ecx = c.esp + 0x1Cu;  // 00562EEC lea ecx, [esp+0x1C]
    W32(c.esp + 0x50u, c.esi);  // 00562EF0 mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x00562EF9);  // 00562EF4 call 0x0011D640
    Push(c, 0x80524Cu);  // 00562EF9 push 0x80524C
    c.ecx = c.esp + 0x20u;  // 00562EFE lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00562F07);  // 00562F02 call 0x0011EB50
    c.edx = R32(0x921E04u);  // 00562F07 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x934u);  // 00562F0D mov eax, [edx+0x934]
    Push(c, 0x0u);  // 00562F13 push 0x00
    c.ecx = c.esp + 0x20u;  // 00562F15 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00562F19 push ecx
    Push(c, c.eax);  // 00562F1A push eax
    W32(c.esp + 0x5Cu, 0x1Au);  // 00562F1B mov dword ptr [esp+0x5C], 0x1A
    CallAt(c, R32(0x922548u), 0x00562F29);  // 00562F23 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 00562F29 add esp, 0x0C
    c.ecx = c.esp + 0x1Cu;  // 00562F2C lea ecx, [esp+0x1C]
    W32(c.esp + 0x50u, c.esi);  // 00562F30 mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x00562F39);  // 00562F34 call 0x0011D640
    Push(c, 0x805240u);  // 00562F39 push 0x805240
    c.ecx = c.esp + 0x20u;  // 00562F3E lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00562F47);  // 00562F42 call 0x0011EB50
    c.edx = R32(0x921E04u);  // 00562F47 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x848u);  // 00562F4D mov eax, [edx+0x848]
    Push(c, 0x0u);  // 00562F53 push 0x00
    c.ecx = c.esp + 0x20u;  // 00562F55 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00562F59 push ecx
    Push(c, c.eax);  // 00562F5A push eax
    W32(c.esp + 0x5Cu, 0x1Bu);  // 00562F5B mov dword ptr [esp+0x5C], 0x1B
    CallAt(c, R32(0x922548u), 0x00562F69);  // 00562F63 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 00562F69 add esp, 0x0C
    c.ecx = c.esp + 0x1Cu;  // 00562F6C lea ecx, [esp+0x1C]
    W32(c.esp + 0x50u, c.esi);  // 00562F70 mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x00562F79);  // 00562F74 call 0x0011D640
    Push(c, 0x805234u);  // 00562F79 push 0x805234
    c.ecx = c.esp + 0x20u;  // 00562F7E lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00562F87);  // 00562F82 call 0x0011EB50
    c.edx = R32(0x921E04u);  // 00562F87 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x860u);  // 00562F8D mov eax, [edx+0x860]
    Push(c, 0x0u);  // 00562F93 push 0x00
    c.ecx = c.esp + 0x20u;  // 00562F95 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00562F99 push ecx
    Push(c, c.eax);  // 00562F9A push eax
    W32(c.esp + 0x5Cu, 0x1Cu);  // 00562F9B mov dword ptr [esp+0x5C], 0x1C
    CallAt(c, R32(0x922548u), 0x00562FA9);  // 00562FA3 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 00562FA9 add esp, 0x0C
    c.ecx = c.esp + 0x1Cu;  // 00562FAC lea ecx, [esp+0x1C]
    W32(c.esp + 0x50u, c.esi);  // 00562FB0 mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x00562FB9);  // 00562FB4 call 0x0011D640
    c.edx = R32(0x921E04u);  // 00562FB9 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x9A0u);  // 00562FBF mov eax, [edx+0x9A0]
    Push(c, c.eax);  // 00562FC5 push eax
    CallAt(c, R32(0x9224A8u), 0x00562FCC);  // 00562FC6 call [0x009224A8]
    c.esp = c.esp + 0x4u;  // 00562FCC add esp, 0x04
    Push(c, 0x8052E0u);  // 00562FCF push 0x8052E0
    c.ecx = c.esp + 0x20u;  // 00562FD4 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00562FDD);  // 00562FD8 call 0x0011EB50
    c.eax = c.esp + 0x1Cu;  // 00562FDD lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00562FE1 push eax
    W32(c.esp + 0x54u, 0x1Du);  // 00562FE2 mov dword ptr [esp+0x54], 0x1D
    CallAt(c, R32(0x922494u), 0x00562FF0);  // 00562FEA call [0x00922494]
    Push(c, c.eax);  // 00562FF0 push eax
    CallAt(c, R32(0x9224A8u), 0x00562FF7);  // 00562FF1 call [0x009224A8]
    c.esp = c.esp + 0x8u;  // 00562FF7 add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 00562FFA lea ecx, [esp+0x1C]
    W32(c.esp + 0x50u, c.esi);  // 00562FFE mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x00563007);  // 00563002 call 0x0011D640
    Push(c, c.edi);  // 00563007 push edi
    CallAt(c, R32(0x92250Cu), 0x0056300E);  // 00563008 call [0x0092250C]
    Push(c, c.ebp);  // 0056300E push ebp
    CallAt(c, R32(0x92250Cu), 0x00563015);  // 0056300F call [0x0092250C]
    Push(c, c.edi);  // 00563015 push edi
    CallAt(c, R32(0x922540u), 0x0056301C);  // 00563016 call [0x00922540]
    Push(c, c.ebp);  // 0056301C push ebp
    CallAt(c, R32(0x922540u), 0x00563023);  // 0056301D call [0x00922540]
    c.esp = c.esp + 0x10u;  // 00563023 add esp, 0x10
    Push(c, 0x801CF0u);  // 00563026 push 0x801CF0
    c.ecx = c.esp + 0x20u;  // 0056302B lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00563034);  // 0056302F call 0x0011EB50
    c.eax = R32(c.esp + 0x1Cu);  // 00563034 mov eax, [esp+0x1C]
    ua = c.eax;
    W32(c.esp + 0x50u, 0x1Eu);  // 0056303A mov dword ptr [esp+0x50], 0x1E
    if (ua != 0) {  // 00563042 jz 0x00563049
        c.eax = c.eax + 0x6u;  // 00563044 add eax, 0x06
        goto loc_0056304B;  // 00563047 jmp 0x0056304B
    }
    c.eax = 0u;  // 00563049 xor eax, eax
loc_0056304B:
    Push(c, c.eax);  // 0056304B push eax
    CallAt(c, R32(0x922320u), 0x00563052);  // 0056304C call [0x00922320]
    c.esp = c.esp + 0x4u;  // 00563052 add esp, 0x04
    c.ecx = c.esp + 0x1Cu;  // 00563055 lea ecx, [esp+0x1C]
    W32(c.esp + 0x50u, c.esi);  // 00563059 mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x00563062);  // 0056305D call 0x0011D640
    c.eax = R32(0x921E04u);  // 00563062 mov eax, [0x00921E04]
loc_00563067:
    if (c.eax != 0) {  // 00563069 jz 0x00563070
        c.eax = c.eax + 0x4u;  // 0056306B add eax, 0x04
        goto loc_00563072;  // 0056306E jmp 0x00563072
    }
    c.eax = 0u;  // 00563070 xor eax, eax
loc_00563072:
    c.esi = R32(c.eax);  // 00563072 mov esi, [eax]
    Push(c, 0xCu);  // 00563074 push 0x0C
    CallAt(c, R32(0x922928u), 0x0056307C);  // 00563076 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0056307C add esp, 0x04
    if (c.eax != 0) {  // 00563081 jz 0x00563095
        W32(c.eax, 0x7F5BA0u);  // 00563083 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x562230u);  // 00563089 mov dword ptr [eax+0x04], 0x562230
        W32(c.eax + 0x8u, c.esi);  // 00563090 mov [eax+0x08], esi
        goto loc_00563097;  // 00563093 jmp 0x00563097
    }
    c.eax = 0u;  // 00563095 xor eax, eax
loc_00563097:
    Push(c, 0x0u);  // 00563097 push 0x00
    Push(c, c.eax);  // 00563099 push eax
    Push(c, c.esi);  // 0056309A push esi
    Push(c, 0x0u);  // 0056309B push 0x00
    Push(c, 0x0u);  // 0056309D push 0x00
    Push(c, 0x0u);  // 0056309F push 0x00
    CallAt(c, R32(0x92216Cu), 0x005630A7);  // 005630A1 call [0x0092216C]
    c.ecx = R32(c.esp + 0x60u);  // 005630A7 mov ecx, [esp+0x60]
    c.esp = c.esp + 0x18u;  // 005630AB add esp, 0x18
    c.edi = Pop(c);  // 005630AE pop edi
    c.esi = Pop(c);  // 005630AF pop esi
    c.ebp = Pop(c);  // 005630B0 pop ebp
    W32(c.fs_base, c.ecx);  // 005630B1 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005630B8 pop ebx
    c.esp = c.esp + 0x44u;  // 005630B9 add esp, 0x44
    return Ret(c);  // 005630BC ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0053C8F0) { decomp::BroLvl_kasserine_Event2Dialogue_Wait_53C8F0(ctx); }
DECOMP_FUNC(005546A0) { decomp::BroLvl_kasserine_Ev06LastRun_WaitTillLoop_5546A0(ctx); }
DECOMP_FUNC(005566C0) { decomp::BroLvl_kasserine_Event6_WaitTillLoop_5566C0(ctx); }
DECOMP_FUNC(0055B020) { decomp::BroLvl_kasserine_Ev03Medic_WaitLoop_55B020(ctx); }
DECOMP_FUNC(0055F240) { decomp::BroLvl_kasserine_Ev03HawkinsGetShot_WaitNotify_55F240(ctx); }
DECOMP_FUNC(005622D0) { decomp::BroLvl_kasserine_Event1_WaitOnObject_5622D0(ctx); }
