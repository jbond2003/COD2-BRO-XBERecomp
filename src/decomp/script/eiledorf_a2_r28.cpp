// script / EILEDORF mission section, agent 2 round 28: eiledorf level script functions that do not reach a script wait
// and have no twin decompiled before (one per shape: the lead generates the identical copies in other sections),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/fpu.h"
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_eiledorf_IsLevelAnimTreeName (0073D4F0): calls the script interface's _strncpy ("eilendorf_drones", "flak88", "flakvierling", "flakvierling_base" ...)
void BroLvl_eiledorf_IsLevelAnimTreeName(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x2Cu;  // 0073D4F0 sub esp, 0x2C
    c.eax = R32(c.esp + 0x30u);  // 0073D4F3 mov eax, [esp+0x30]
    ua = c.eax; ub = 0xBu;
    W32(c.esp, 0x81DDE8u);  // 0073D4FA mov dword ptr [esp], 0x81DDE8
    W32(c.esp + 0x4u, 0x7F49D4u);  // 0073D501 mov dword ptr [esp+0x04], 0x7F49D4
    W32(c.esp + 0x8u, 0x7F49C4u);  // 0073D509 mov dword ptr [esp+0x08], 0x7F49C4
    W32(c.esp + 0xCu, 0x7F49B0u);  // 0073D511 mov dword ptr [esp+0x0C], 0x7F49B0
    W32(c.esp + 0x10u, 0x83A894u);  // 0073D519 mov dword ptr [esp+0x10], 0x83A894
    W32(c.esp + 0x14u, 0x7F49A8u);  // 0073D521 mov dword ptr [esp+0x14], 0x7F49A8
    W32(c.esp + 0x18u, 0x7F499Cu);  // 0073D529 mov dword ptr [esp+0x18], 0x7F499C
    W32(c.esp + 0x1Cu, 0x7F4970u);  // 0073D531 mov dword ptr [esp+0x1C], 0x7F4970
    W32(c.esp + 0x20u, 0x7F4960u);  // 0073D539 mov dword ptr [esp+0x20], 0x7F4960
    W32(c.esp + 0x24u, 0x7F4954u);  // 0073D541 mov dword ptr [esp+0x24], 0x7F4954
    W32(c.esp + 0x28u, 0x7F4948u);  // 0073D549 mov dword ptr [esp+0x28], 0x7F4948
    if (int32_t(ua) < int32_t(ub)) {  // 0073D551 jnl 0x0073D573
        c.ecx = R32(c.esp + 0x38u);  // 0073D553 mov ecx, [esp+0x38]
        c.edx = R32(c.esp + c.eax * 4);  // 0073D557 mov edx, [esp+eax*4]
        c.eax = R32(c.esp + 0x34u);  // 0073D55A mov eax, [esp+0x34]
        Push(c, c.ecx);  // 0073D55E push ecx
        Push(c, c.edx);  // 0073D55F push edx
        Push(c, c.eax);  // 0073D560 push eax
        CallAt(c, R32(0x922160u), 0x0073D567);  // 0073D561 call [0x00922160]
        c.esp = c.esp + 0xCu;  // 0073D567 add esp, 0x0C
        SetLow8(c.eax, (c.eax != 0) ? 1u : 0u);  // 0073D56C setnz al
        c.esp = c.esp + 0x2Cu;  // 0073D56F add esp, 0x2C
        return Ret(c);  // 0073D572 ret
    }
    SetLow8(c.eax, 0u);  // 0073D573 xor al, al
    c.esp = c.esp + 0x2Cu;  // 0073D575 add esp, 0x2C
    return Ret(c);  // 0073D578 ret
}

// BroLvl_eiledorf_SetOceanWaves (0073D5B0): calls the script interface's cdOcean_SetBaseHeight, the script interface's cdOcean_SetWaveSetVec04, the script interface's cdOcean_SetWaveSetVec10, the script interface's cdOcean_SetWaveSetVec30, the script interface's cdOcean_SetWaveSetVec10, the script interface's cdOcean_SetWaveSetVec30, the script interface's cdOcean_SetWaveSetVec10, the script interface's cdOcean_SetWaveSetVec30, the script interface's cdOcean_SetWaveOrigin, the script interface's cdOcean_SetWaveDirection, the script interface's cdOcean_SetWaveFalloff, the script interface's cdOcean_SetWaveLength, the script interface's cdOcean_SetWaveAmplitude, the script interface's cdOcean_SetWavePhase, the script interface's cdOcean_SetWaveSpeed, the script interface's cdOcean_SetWaveOrigin, the script interface's cdOcean_SetWaveDirection, the script interface's cdOcean_SetWaveFalloff, the script interface's cdOcean_SetWaveLength, the script interface's cdOcean_SetWaveAmplitude, the script interface's cdOcean_SetWavePhase, the script interface's cdOcean_SetWaveSpeed, the script interface's cdOcean_SetWaveOrigin, the script interface's cdOcean_SetWaveDirection, the script interface's cdOcean_SetWaveFalloff, the script interface's cdOcean_SetWaveLength, the script interface's cdOcean_SetWaveAmplitude, the script interface's cdOcean_SetWavePhase, the script interface's cdOcean_SetWaveSpeed, the script interface's cdOcean_SetWaveOrigin, the script interface's cdOcean_SetWaveDirection, the script interface's cdOcean_SetWaveFalloff, the script interface's cdOcean_SetWaveLength, the script interface's cdOcean_SetWaveAmplitude, the script interface's cdOcean_SetWavePhase, the script interface's cdOcean_SetWaveSpeed
void BroLvl_eiledorf_SetOceanWaves(X86Context& c) {
    Push(c, c.esi);  // 0073D5B0 push esi
    c.esi = R32(c.esp + 0x8u);  // 0073D5B1 mov esi, [esp+0x08]
    Push(c, 0xC380330Eu);  // 0073D5B5 push 0xC380330E
    Push(c, c.esi);  // 0073D5BA push esi
    CallAt(c, R32(0x922E30u), 0x0073D5C1);  // 0073D5BB call [0x00922E30]
    Push(c, 0x3ECCCCCDu);  // 0073D5C1 push 0x3ECCCCCD
    Push(c, 0x3EEB851Fu);  // 0073D5C6 push 0x3EEB851F
    Push(c, c.esi);  // 0073D5CB push esi
    CallAt(c, R32(0x922E34u), 0x0073D5D2);  // 0073D5CC call [0x00922E34]
    Push(c, 0xBD614489u);  // 0073D5D2 push 0xBD614489
    Push(c, 0xBCCCCCCDu);  // 0073D5D7 push 0xBCCCCCCD
    Push(c, 0x0u);  // 0073D5DC push 0x00
    Push(c, c.esi);  // 0073D5DE push esi
    CallAt(c, R32(0x922E3Cu), 0x0073D5E5);  // 0073D5DF call [0x00922E3C]
    Push(c, 0x44480000u);  // 0073D5E5 push 0x44480000
    Push(c, 0x444D8CE6u);  // 0073D5EA push 0x444D8CE6
    Push(c, 0x0u);  // 0073D5EF push 0x00
    Push(c, c.esi);  // 0073D5F1 push esi
    CallAt(c, R32(0x922E38u), 0x0073D5F8);  // 0073D5F2 call [0x00922E38]
    Push(c, 0xBD4CCCCDu);  // 0073D5F8 push 0xBD4CCCCD
    Push(c, 0xBCCCCCCDu);  // 0073D5FD push 0xBCCCCCCD
    Push(c, 0x1u);  // 0073D602 push 0x01
    Push(c, c.esi);  // 0073D604 push esi
    CallAt(c, R32(0x922E3Cu), 0x0073D60B);  // 0073D605 call [0x00922E3C]
    c.esp = c.esp + 0x44u;  // 0073D60B add esp, 0x44
    Push(c, 0x43B20000u);  // 0073D60E push 0x43B20000
    Push(c, 0x43AF530Eu);  // 0073D613 push 0x43AF530E
    Push(c, 0x1u);  // 0073D618 push 0x01
    Push(c, c.esi);  // 0073D61A push esi
    CallAt(c, R32(0x922E38u), 0x0073D621);  // 0073D61B call [0x00922E38]
    Push(c, 0xBD0F5C29u);  // 0073D621 push 0xBD0F5C29
    Push(c, 0xBDAE147Bu);  // 0073D626 push 0xBDAE147B
    Push(c, 0x2u);  // 0073D62B push 0x02
    Push(c, c.esi);  // 0073D62D push esi
    CallAt(c, R32(0x922E3Cu), 0x0073D634);  // 0073D62E call [0x00922E3C]
    Push(c, 0x43D5E661u);  // 0073D634 push 0x43D5E661
    Push(c, 0x43D40000u);  // 0073D639 push 0x43D40000
    Push(c, 0x2u);  // 0073D63E push 0x02
    Push(c, c.esi);  // 0073D640 push esi
    CallAt(c, R32(0x922E38u), 0x0073D647);  // 0073D641 call [0x00922E38]
    Push(c, 0xC52F0000u);  // 0073D647 push 0xC52F0000
    Push(c, 0xC5A28000u);  // 0073D64C push 0xC5A28000
    Push(c, 0x0u);  // 0073D651 push 0x00
    Push(c, c.esi);  // 0073D653 push esi
    CallAt(c, R32(0x922E40u), 0x0073D65A);  // 0073D654 call [0x00922E40]
    c.esp = c.esp + 0x40u;  // 0073D65A add esp, 0x40
    Push(c, 0x4386F344u);  // 0073D65D push 0x4386F344
    Push(c, 0x0u);  // 0073D662 push 0x00
    Push(c, c.esi);  // 0073D664 push esi
    CallAt(c, R32(0x922E44u), 0x0073D66B);  // 0073D665 call [0x00922E44]
    Push(c, 0x471F6100u);  // 0073D66B push 0x471F6100
    Push(c, 0x0u);  // 0073D670 push 0x00
    Push(c, c.esi);  // 0073D672 push esi
    CallAt(c, R32(0x922E48u), 0x0073D679);  // 0073D673 call [0x00922E48]
    Push(c, 0x43C2FFFBu);  // 0073D679 push 0x43C2FFFB
    Push(c, 0x0u);  // 0073D67E push 0x00
    Push(c, c.esi);  // 0073D680 push esi
    CallAt(c, R32(0x922E4Cu), 0x0073D687);  // 0073D681 call [0x00922E4C]
    Push(c, 0x40DE6680u);  // 0073D687 push 0x40DE6680
    Push(c, 0x0u);  // 0073D68C push 0x00
    Push(c, c.esi);  // 0073D68E push esi
    CallAt(c, R32(0x922E50u), 0x0073D695);  // 0073D68F call [0x00922E50]
    Push(c, 0x3F000000u);  // 0073D695 push 0x3F000000
    Push(c, 0x0u);  // 0073D69A push 0x00
    Push(c, c.esi);  // 0073D69C push esi
    CallAt(c, R32(0x922E54u), 0x0073D6A3);  // 0073D69D call [0x00922E54]
    Push(c, 0x3E4CCCCDu);  // 0073D6A3 push 0x3E4CCCCD
    Push(c, 0x0u);  // 0073D6A8 push 0x00
    Push(c, c.esi);  // 0073D6AA push esi
    CallAt(c, R32(0x922E58u), 0x0073D6B1);  // 0073D6AB call [0x00922E58]
    c.esp = c.esp + 0x48u;  // 0073D6B1 add esp, 0x48
    Push(c, 0xC60FC000u);  // 0073D6B4 push 0xC60FC000
    Push(c, 0xC6480000u);  // 0073D6B9 push 0xC6480000
    Push(c, 0x1u);  // 0073D6BE push 0x01
    Push(c, c.esi);  // 0073D6C0 push esi
    CallAt(c, R32(0x922E40u), 0x0073D6C7);  // 0073D6C1 call [0x00922E40]
    Push(c, 0x0u);  // 0073D6C7 push 0x00
    Push(c, 0x1u);  // 0073D6C9 push 0x01
    Push(c, c.esi);  // 0073D6CB push esi
    CallAt(c, R32(0x922E44u), 0x0073D6D2);  // 0073D6CC call [0x00922E44]
    Push(c, 0x471F6100u);  // 0073D6D2 push 0x471F6100
    Push(c, 0x1u);  // 0073D6D7 push 0x01
    Push(c, c.esi);  // 0073D6D9 push esi
    CallAt(c, R32(0x922E48u), 0x0073D6E0);  // 0073D6DA call [0x00922E48]
    Push(c, 0x43A88000u);  // 0073D6E0 push 0x43A88000
    Push(c, 0x1u);  // 0073D6E5 push 0x01
    Push(c, c.esi);  // 0073D6E7 push esi
    CallAt(c, R32(0x922E4Cu), 0x0073D6EE);  // 0073D6E8 call [0x00922E4C]
    Push(c, 0x408198B1u);  // 0073D6EE push 0x408198B1
    Push(c, 0x1u);  // 0073D6F3 push 0x01
    Push(c, c.esi);  // 0073D6F5 push esi
    CallAt(c, R32(0x922E50u), 0x0073D6FC);  // 0073D6F6 call [0x00922E50]
    c.esp = c.esp + 0x40u;  // 0073D6FC add esp, 0x40
    Push(c, 0x0u);  // 0073D6FF push 0x00
    Push(c, 0x1u);  // 0073D701 push 0x01
    Push(c, c.esi);  // 0073D703 push esi
    CallAt(c, R32(0x922E54u), 0x0073D70A);  // 0073D704 call [0x00922E54]
    Push(c, 0x3E7FFFBDu);  // 0073D70A push 0x3E7FFFBD
    Push(c, 0x1u);  // 0073D70F push 0x01
    Push(c, c.esi);  // 0073D711 push esi
    CallAt(c, R32(0x922E58u), 0x0073D718);  // 0073D712 call [0x00922E58]
    Push(c, 0x0u);  // 0073D718 push 0x00
    Push(c, 0x0u);  // 0073D71A push 0x00
    Push(c, 0x2u);  // 0073D71C push 0x02
    Push(c, c.esi);  // 0073D71E push esi
    CallAt(c, R32(0x922E40u), 0x0073D725);  // 0073D71F call [0x00922E40]
    Push(c, 0x0u);  // 0073D725 push 0x00
    Push(c, 0x2u);  // 0073D727 push 0x02
    Push(c, c.esi);  // 0073D729 push esi
    CallAt(c, R32(0x922E44u), 0x0073D730);  // 0073D72A call [0x00922E44]
    Push(c, 0x3F800000u);  // 0073D730 push 0x3F800000
    Push(c, 0x2u);  // 0073D735 push 0x02
    Push(c, c.esi);  // 0073D737 push esi
    CallAt(c, R32(0x922E48u), 0x0073D73E);  // 0073D738 call [0x00922E48]
    c.esp = c.esp + 0x40u;  // 0073D73E add esp, 0x40
    Push(c, 0x3F800000u);  // 0073D741 push 0x3F800000
    Push(c, 0x2u);  // 0073D746 push 0x02
    Push(c, c.esi);  // 0073D748 push esi
    CallAt(c, R32(0x922E4Cu), 0x0073D74F);  // 0073D749 call [0x00922E4C]
    Push(c, 0x0u);  // 0073D74F push 0x00
    Push(c, 0x2u);  // 0073D751 push 0x02
    Push(c, c.esi);  // 0073D753 push esi
    CallAt(c, R32(0x922E50u), 0x0073D75A);  // 0073D754 call [0x00922E50]
    Push(c, 0x0u);  // 0073D75A push 0x00
    Push(c, 0x2u);  // 0073D75C push 0x02
    Push(c, c.esi);  // 0073D75E push esi
    CallAt(c, R32(0x922E54u), 0x0073D765);  // 0073D75F call [0x00922E54]
    Push(c, 0x0u);  // 0073D765 push 0x00
    Push(c, 0x2u);  // 0073D767 push 0x02
    Push(c, c.esi);  // 0073D769 push esi
    CallAt(c, R32(0x922E58u), 0x0073D770);  // 0073D76A call [0x00922E58]
    Push(c, 0x0u);  // 0073D770 push 0x00
    Push(c, 0x0u);  // 0073D772 push 0x00
    Push(c, 0x3u);  // 0073D774 push 0x03
    Push(c, c.esi);  // 0073D776 push esi
    CallAt(c, R32(0x922E40u), 0x0073D77D);  // 0073D777 call [0x00922E40]
    c.esp = c.esp + 0x40u;  // 0073D77D add esp, 0x40
    Push(c, 0x0u);  // 0073D780 push 0x00
    Push(c, 0x3u);  // 0073D782 push 0x03
    Push(c, c.esi);  // 0073D784 push esi
    CallAt(c, R32(0x922E44u), 0x0073D78B);  // 0073D785 call [0x00922E44]
    Push(c, 0x3F800000u);  // 0073D78B push 0x3F800000
    Push(c, 0x3u);  // 0073D790 push 0x03
    Push(c, c.esi);  // 0073D792 push esi
    CallAt(c, R32(0x922E48u), 0x0073D799);  // 0073D793 call [0x00922E48]
    Push(c, 0x3F800000u);  // 0073D799 push 0x3F800000
    Push(c, 0x3u);  // 0073D79E push 0x03
    Push(c, c.esi);  // 0073D7A0 push esi
    CallAt(c, R32(0x922E4Cu), 0x0073D7A7);  // 0073D7A1 call [0x00922E4C]
    Push(c, 0x0u);  // 0073D7A7 push 0x00
    Push(c, 0x3u);  // 0073D7A9 push 0x03
    Push(c, c.esi);  // 0073D7AB push esi
    CallAt(c, R32(0x922E50u), 0x0073D7B2);  // 0073D7AC call [0x00922E50]
    Push(c, 0x0u);  // 0073D7B2 push 0x00
    Push(c, 0x3u);  // 0073D7B4 push 0x03
    Push(c, c.esi);  // 0073D7B6 push esi
    CallAt(c, R32(0x922E54u), 0x0073D7BD);  // 0073D7B7 call [0x00922E54]
    Push(c, 0x0u);  // 0073D7BD push 0x00
    Push(c, 0x3u);  // 0073D7BF push 0x03
    Push(c, c.esi);  // 0073D7C1 push esi
    CallAt(c, R32(0x922E58u), 0x0073D7C8);  // 0073D7C2 call [0x00922E58]
    c.esp = c.esp + 0x48u;  // 0073D7C8 add esp, 0x48
    c.esi = Pop(c);  // 0073D7CB pop esi
    return Ret(c);  // 0073D7CC ret
}

// BroLvl_eilendorf_InitZones (0073D7D0): calls the script interface's GScr_FindZone ("Eilendorf_zone01"), the script interface's GScr_FindZone ("Eilendorf_zone02"), the script interface's GScr_FindZone ("Eilendorf_zone02a"), the script interface's GScr_FindZone ("Eilendorf_zone03"), the script interface's GScr_FindZone ("Eilendorf_zone04"), the script interface's GScr_FindZone ("Eilendorf_zone05"), the script interface's GScr_FindZone ("Eilendorf_zone06"), the script interface's GScr_FindZone ("Eilendorf_zone07"); sets to 1 the byte +0x93F of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_eilendorf_InitZones(X86Context& c) {
    c.eax = R32(c.fs_base);  // 0073D7D0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0073D7D6 push 0xFFFFFFFF
    Push(c, 0x3654A0u);  // 0073D7D8 push 0x3654A0
    Push(c, c.eax);  // 0073D7DD push eax
    c.eax = R32(0x922030u);  // 0073D7DE mov eax, [0x00922030]
    W32(c.fs_base, c.esp);  // 0073D7E3 mov fs:[0x00000000], esp
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x93Fu)));  // 0073D7EA mov cl, byte ptr [eax+0x93F]
    c.esp = c.esp - 0x8u;  // 0073D7F0 sub esp, 0x08
    if ((c.ecx & 0xFF) == 0) {  // 0073D7F5 jnz 0x0073D9EF
        Push(c, c.esi);  // 0073D7FB push esi
        Push(c, 0x81DEACu);  // 0073D7FC push 0x81DEAC
        c.ecx = c.esp + 0x8u;  // 0073D801 lea ecx, [esp+0x08]
        W8(c.eax + 0x93Fu, uint8_t(0x1u));  // 0073D805 mov byte ptr [eax+0x93F], 0x01
        CallAt(c, 0x0011EB50, 0x0073D811);  // 0073D80C call 0x0011EB50
        c.eax = c.esp + 0x4u;  // 0073D811 lea eax, [esp+0x04]
        Push(c, c.eax);  // 0073D815 push eax
        W32(c.esp + 0x18u, 0x0u);  // 0073D816 mov dword ptr [esp+0x18], 0x00
        CallAt(c, R32(0x922494u), 0x0073D824);  // 0073D81E call [0x00922494]
        c.ecx = R32(0x922030u);  // 0073D824 mov ecx, [0x00922030]
        W32(c.ecx + 0x880u, c.eax);  // 0073D82A mov [ecx+0x880], eax
        c.esi = c.esi | 0xFFFFFFFFu;  // 0073D830 or esi, 0xFFFFFFFF
        c.esp = c.esp + 0x4u;  // 0073D833 add esp, 0x04
        c.ecx = c.esp + 0x4u;  // 0073D836 lea ecx, [esp+0x04]
        W32(c.esp + 0x14u, c.esi);  // 0073D83A mov [esp+0x14], esi
        CallAt(c, 0x0011D640, 0x0073D843);  // 0073D83E call 0x0011D640
        Push(c, 0x81DE98u);  // 0073D843 push 0x81DE98
        c.ecx = c.esp + 0x8u;  // 0073D848 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x0073D851);  // 0073D84C call 0x0011EB50
        c.edx = c.esp + 0x4u;  // 0073D851 lea edx, [esp+0x04]
        Push(c, c.edx);  // 0073D855 push edx
        W32(c.esp + 0x18u, 0x1u);  // 0073D856 mov dword ptr [esp+0x18], 0x01
        CallAt(c, R32(0x922494u), 0x0073D864);  // 0073D85E call [0x00922494]
        c.ecx = R32(0x922030u);  // 0073D864 mov ecx, [0x00922030]
        W32(c.ecx + 0x94Cu, c.eax);  // 0073D86A mov [ecx+0x94C], eax
        c.esp = c.esp + 0x4u;  // 0073D870 add esp, 0x04
        c.ecx = c.esp + 0x4u;  // 0073D873 lea ecx, [esp+0x04]
        W32(c.esp + 0x14u, c.esi);  // 0073D877 mov [esp+0x14], esi
        CallAt(c, 0x0011D640, 0x0073D880);  // 0073D87B call 0x0011D640
        Push(c, 0x81DE84u);  // 0073D880 push 0x81DE84
        c.ecx = c.esp + 0x8u;  // 0073D885 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x0073D88E);  // 0073D889 call 0x0011EB50
        c.edx = c.esp + 0x4u;  // 0073D88E lea edx, [esp+0x04]
        Push(c, c.edx);  // 0073D892 push edx
        W32(c.esp + 0x18u, 0x2u);  // 0073D893 mov dword ptr [esp+0x18], 0x02
        CallAt(c, R32(0x922494u), 0x0073D8A1);  // 0073D89B call [0x00922494]
        c.ecx = R32(0x922030u);  // 0073D8A1 mov ecx, [0x00922030]
        W32(c.ecx + 0x984u, c.eax);  // 0073D8A7 mov [ecx+0x984], eax
        c.esp = c.esp + 0x4u;  // 0073D8AD add esp, 0x04
        c.ecx = c.esp + 0x4u;  // 0073D8B0 lea ecx, [esp+0x04]
        W32(c.esp + 0x14u, c.esi);  // 0073D8B4 mov [esp+0x14], esi
        CallAt(c, 0x0011D640, 0x0073D8BD);  // 0073D8B8 call 0x0011D640
        Push(c, 0x81DE70u);  // 0073D8BD push 0x81DE70
        c.ecx = c.esp + 0x8u;  // 0073D8C2 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x0073D8CB);  // 0073D8C6 call 0x0011EB50
        c.edx = c.esp + 0x4u;  // 0073D8CB lea edx, [esp+0x04]
        Push(c, c.edx);  // 0073D8CF push edx
        W32(c.esp + 0x18u, 0x3u);  // 0073D8D0 mov dword ptr [esp+0x18], 0x03
        CallAt(c, R32(0x922494u), 0x0073D8DE);  // 0073D8D8 call [0x00922494]
        c.ecx = R32(0x922030u);  // 0073D8DE mov ecx, [0x00922030]
        W32(c.ecx + 0x900u, c.eax);  // 0073D8E4 mov [ecx+0x900], eax
        c.esp = c.esp + 0x4u;  // 0073D8EA add esp, 0x04
        c.ecx = c.esp + 0x4u;  // 0073D8ED lea ecx, [esp+0x04]
        W32(c.esp + 0x14u, c.esi);  // 0073D8F1 mov [esp+0x14], esi
        CallAt(c, 0x0011D640, 0x0073D8FA);  // 0073D8F5 call 0x0011D640
        Push(c, 0x81DE5Cu);  // 0073D8FA push 0x81DE5C
        c.ecx = c.esp + 0x8u;  // 0073D8FF lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x0073D908);  // 0073D903 call 0x0011EB50
        c.edx = c.esp + 0x4u;  // 0073D908 lea edx, [esp+0x04]
        Push(c, c.edx);  // 0073D90C push edx
        W32(c.esp + 0x18u, 0x4u);  // 0073D90D mov dword ptr [esp+0x18], 0x04
        CallAt(c, R32(0x922494u), 0x0073D91B);  // 0073D915 call [0x00922494]
        c.ecx = R32(0x922030u);  // 0073D91B mov ecx, [0x00922030]
        W32(c.ecx + 0x990u, c.eax);  // 0073D921 mov [ecx+0x990], eax
        c.esp = c.esp + 0x4u;  // 0073D927 add esp, 0x04
        c.ecx = c.esp + 0x4u;  // 0073D92A lea ecx, [esp+0x04]
        W32(c.esp + 0x14u, c.esi);  // 0073D92E mov [esp+0x14], esi
        CallAt(c, 0x0011D640, 0x0073D937);  // 0073D932 call 0x0011D640
        Push(c, 0x81DE48u);  // 0073D937 push 0x81DE48
        c.ecx = c.esp + 0x8u;  // 0073D93C lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x0073D945);  // 0073D940 call 0x0011EB50
        c.edx = c.esp + 0x4u;  // 0073D945 lea edx, [esp+0x04]
        Push(c, c.edx);  // 0073D949 push edx
        W32(c.esp + 0x18u, 0x5u);  // 0073D94A mov dword ptr [esp+0x18], 0x05
        CallAt(c, R32(0x922494u), 0x0073D958);  // 0073D952 call [0x00922494]
        c.ecx = R32(0x922030u);  // 0073D958 mov ecx, [0x00922030]
        W32(c.ecx + 0x8C8u, c.eax);  // 0073D95E mov [ecx+0x8C8], eax
        c.esp = c.esp + 0x4u;  // 0073D964 add esp, 0x04
        c.ecx = c.esp + 0x4u;  // 0073D967 lea ecx, [esp+0x04]
        W32(c.esp + 0x14u, c.esi);  // 0073D96B mov [esp+0x14], esi
        CallAt(c, 0x0011D640, 0x0073D974);  // 0073D96F call 0x0011D640
        Push(c, 0x81DE34u);  // 0073D974 push 0x81DE34
        c.ecx = c.esp + 0x8u;  // 0073D979 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x0073D982);  // 0073D97D call 0x0011EB50
        c.edx = c.esp + 0x4u;  // 0073D982 lea edx, [esp+0x04]
        Push(c, c.edx);  // 0073D986 push edx
        W32(c.esp + 0x18u, 0x6u);  // 0073D987 mov dword ptr [esp+0x18], 0x06
        CallAt(c, R32(0x922494u), 0x0073D995);  // 0073D98F call [0x00922494]
        c.ecx = R32(0x922030u);  // 0073D995 mov ecx, [0x00922030]
        W32(c.ecx + 0x890u, c.eax);  // 0073D99B mov [ecx+0x890], eax
        c.esp = c.esp + 0x4u;  // 0073D9A1 add esp, 0x04
        c.ecx = c.esp + 0x4u;  // 0073D9A4 lea ecx, [esp+0x04]
        W32(c.esp + 0x14u, c.esi);  // 0073D9A8 mov [esp+0x14], esi
        CallAt(c, 0x0011D640, 0x0073D9B1);  // 0073D9AC call 0x0011D640
        Push(c, 0x81DE20u);  // 0073D9B1 push 0x81DE20
        c.ecx = c.esp + 0xCu;  // 0073D9B6 lea ecx, [esp+0x0C]
        CallAt(c, 0x0011EB50, 0x0073D9BF);  // 0073D9BA call 0x0011EB50
        c.edx = c.esp + 0x8u;  // 0073D9BF lea edx, [esp+0x08]
        Push(c, c.edx);  // 0073D9C3 push edx
        W32(c.esp + 0x18u, 0x7u);  // 0073D9C4 mov dword ptr [esp+0x18], 0x07
        CallAt(c, R32(0x922494u), 0x0073D9D2);  // 0073D9CC call [0x00922494]
        c.ecx = R32(0x922030u);  // 0073D9D2 mov ecx, [0x00922030]
        W32(c.ecx + 0x954u, c.eax);  // 0073D9D8 mov [ecx+0x954], eax
        c.esp = c.esp + 0x4u;  // 0073D9DE add esp, 0x04
        c.ecx = c.esp + 0x8u;  // 0073D9E1 lea ecx, [esp+0x08]
        W32(c.esp + 0x14u, c.esi);  // 0073D9E5 mov [esp+0x14], esi
        CallAt(c, 0x0011D640, 0x0073D9EE);  // 0073D9E9 call 0x0011D640
        c.esi = Pop(c);  // 0073D9EE pop esi
    }
    c.ecx = R32(c.esp + 0x8u);  // 0073D9EF mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 0073D9F3 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 0073D9FA add esp, 0x14
    return Ret(c);  // 0073D9FD ret
}

// BroLvl_eilendorf_ActivateCP265 (0073DCF0): calls the script interface's GScr_GetNode ("targetname"), the script interface's ScrPathNode_GetOrigin ("active"), the script interface's GScr_ObjectiveAddLocalizedWithPosition, the script interface's GScr_ObjectiveCurrent; sets to 1 the byte +0x40 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_eilendorf_ActivateCP265(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0073DCF0 push 0xFFFFFFFF
    Push(c, 0x365508u);  // 0073DCF2 push 0x365508
    c.eax = R32(c.fs_base);  // 0073DCF7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0073DCFD push eax
    W32(c.fs_base, c.esp);  // 0073DCFE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 0073DD05 sub esp, 0x24
    Push(c, c.esi);  // 0073DD08 push esi
    Push(c, 0x82DDA8u);  // 0073DD09 push 0x82DDA8
    c.ecx = c.esp + 0xCu;  // 0073DD0E lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0073DD17);  // 0073DD12 call 0x0011EB50
    Push(c, 0x81DF10u);  // 0073DD17 push 0x81DF10
    c.ecx = c.esp + 0x8u;  // 0073DD1C lea ecx, [esp+0x08]
    W32(c.esp + 0x34u, 0x0u);  // 0073DD20 mov dword ptr [esp+0x34], 0x00
    CallAt(c, 0x0011EB50, 0x0073DD2D);  // 0073DD28 call 0x0011EB50
    Push(c, 0x0u);  // 0073DD2D push 0x00
    Push(c, 0x0u);  // 0073DD2F push 0x00
    c.eax = c.esp + 0x10u;  // 0073DD31 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0073DD35 push eax
    c.ecx = c.esp + 0x10u;  // 0073DD36 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0073DD3A push ecx
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 0073DD3B mov byte ptr [esp+0x40], 0x01
    CallAt(c, R32(0x9221CCu), 0x0073DD46);  // 0073DD40 call [0x009221CC]
    c.esi = c.eax;  // 0073DD46 mov esi, eax
    c.esp = c.esp + 0x10u;  // 0073DD48 add esp, 0x10
    if (c.esi == 0xFFFFFFFFu) {  // 0073DD4E jnz 0x0073DD52
        c.esi = 0u;  // 0073DD50 xor esi, esi
    }
    c.ecx = c.esp + 0x4u;  // 0073DD52 lea ecx, [esp+0x04]
    W8(c.esp + 0x30u, uint8_t(0x0u));  // 0073DD56 mov byte ptr [esp+0x30], 0x00
    CallAt(c, 0x0011D640, 0x0073DD60);  // 0073DD5B call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 0073DD60 lea ecx, [esp+0x08]
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 0073DD64 mov dword ptr [esp+0x30], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0073DD71);  // 0073DD6C call 0x0011D640
    Push(c, 0x83AECCu);  // 0073DD71 push 0x83AECC
    c.ecx = c.esp + 0x10u;  // 0073DD76 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0073DD7F);  // 0073DD7A call 0x0011EB50
    c.edx = c.esp + 0x1Cu;  // 0073DD7F lea edx, [esp+0x1C]
    Push(c, c.esi);  // 0073DD83 push esi
    Push(c, c.edx);  // 0073DD84 push edx
    W32(c.esp + 0x38u, 0x2u);  // 0073DD85 mov dword ptr [esp+0x38], 0x02
    CallAt(c, R32(0x922AB8u), 0x0073DD93);  // 0073DD8D call [0x00922AB8]
    c.ecx = R32(c.eax);  // 0073DD93 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0073DD95 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0073DD98 mov eax, [eax+0x08]
    W32(c.esp + 0x18u, c.ecx);  // 0073DD9B mov [esp+0x18], ecx
    c.ecx = c.esp + 0x18u;  // 0073DD9F lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0073DDA3 push ecx
    W32(c.esp + 0x20u, c.edx);  // 0073DDA4 mov [esp+0x20], edx
    Push(c, 0x5C578BA5u);  // 0073DDA8 push 0x5C578BA5
    c.edx = c.esp + 0x1Cu;  // 0073DDAD lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0073DDB1 push edx
    Push(c, 0x2u);  // 0073DDB2 push 0x02
    W32(c.esp + 0x30u, c.eax);  // 0073DDB4 mov [esp+0x30], eax
    CallAt(c, R32(0x9222B4u), 0x0073DDBE);  // 0073DDB8 call [0x009222B4]
    c.esp = c.esp + 0x18u;  // 0073DDBE add esp, 0x18
    c.ecx = c.esp + 0xCu;  // 0073DDC1 lea ecx, [esp+0x0C]
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 0073DDC5 mov dword ptr [esp+0x30], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0073DDD2);  // 0073DDCD call 0x0011D640
    Push(c, 0x2u);  // 0073DDD2 push 0x02
    CallAt(c, R32(0x9222D0u), 0x0073DDDA);  // 0073DDD4 call [0x009222D0]
    c.ecx = R32(c.esp + 0x2Cu);  // 0073DDDA mov ecx, [esp+0x2C]
    c.esp = c.esp + 0x4u;  // 0073DDDE add esp, 0x04
    c.esi = Pop(c);  // 0073DDE1 pop esi
    W32(c.fs_base, c.ecx);  // 0073DDE2 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x30u;  // 0073DDE9 add esp, 0x30
    return Ret(c);  // 0073DDEC ret
}

// BroLvl_eilendorf_FlakvierlingsLeftLine (0073DDF0): calls the script interface's GScr_PlaySoundWithNotify ("EIL_ADDL06_SMI_Onedown"), the script interface's Scr_Call2FE3B0ByName, the script interface's GScr_PlaySoundWithNotify ("EIL_ADDL07_SMI_Onlyonelef"), the script interface's Scr_Call2FE3B0ByName, the script interface's GScr_PlaySoundWithNotify ("EIL_ADDL08_SMI_Ourairsupp"); in an SEH frame, its script strings released
void BroLvl_eilendorf_FlakvierlingsLeftLine(X86Context& c) {
    c.eax = R32(c.fs_base);  // 0073DDF0 mov eax, fs:[0x00000000]
    c.edx = R32(0x922030u);  // 0073DDF6 mov edx, [0x00922030]
    Push(c, 0xFFFFFFFFu);  // 0073DDFC push 0xFFFFFFFF
    Push(c, 0x36552Au);  // 0073DDFE push 0x36552A
    Push(c, c.eax);  // 0073DE03 push eax
    W32(c.fs_base, c.esp);  // 0073DE04 mov fs:[0x00000000], esp
    SetLow8(c.ecx, uint32_t(R8(c.edx + 0x93Du)));  // 0073DE0B mov cl, byte ptr [edx+0x93D]
    c.esp = c.esp - 0x8u;  // 0073DE11 sub esp, 0x08
    c.eax = 0u;  // 0073DE14 xor eax, eax
    if ((c.ecx & 0xFF) == 0) {  // 0073DE18 jnz 0x0073DE1F
        c.eax = 0x1u;  // 0073DE1A mov eax, 0x01
    }
    SetLow8(c.ecx, uint32_t(R8(c.edx + 0x9A0u)));  // 0073DE1F mov cl, byte ptr [edx+0x9A0]
    if ((c.ecx & 0xFF) == 0) {  // 0073DE27 jnz 0x0073DE2A
        c.eax = c.eax + 1u;  // 0073DE29 inc eax
    }
    SetLow8(c.ecx, uint32_t(R8(c.edx + 0x89Cu)));  // 0073DE2A mov cl, byte ptr [edx+0x89C]
    if ((c.ecx & 0xFF) == 0) {  // 0073DE32 jnz 0x0073DE35
        c.eax = c.eax + 1u;  // 0073DE34 inc eax
    }
    if (c.eax == 0x2u) {  // 0073DE38 jnz 0x0073DEA2
        Push(c, 0x81DF50u);  // 0073DE3A push 0x81DF50
        c.ecx = c.esp + 0x4u;  // 0073DE3F lea ecx, [esp+0x04]
        CallAt(c, 0x0011EB50, 0x0073DE48);  // 0073DE43 call 0x0011EB50
        c.eax = R32(0x922030u);  // 0073DE48 mov eax, [0x00922030]
        c.eax = R32(c.eax + 0x908u);  // 0073DE4D mov eax, [eax+0x908]
        Push(c, 0x0u);  // 0073DE53 push 0x00
        Push(c, 0xF7458E42u);  // 0073DE55 push 0xF7458E42
        c.ecx = c.esp + 0x8u;  // 0073DE5A lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 0073DE5E push ecx
        Push(c, c.eax);  // 0073DE5F push eax
        W32(c.esp + 0x20u, 0x0u);  // 0073DE60 mov dword ptr [esp+0x20], 0x00
        CallAt(c, R32(0x92220Cu), 0x0073DE6E);  // 0073DE68 call [0x0092220C]
        c.esp = c.esp + 0x10u;  // 0073DE6E add esp, 0x10
        c.ecx = c.esp;  // 0073DE71 lea ecx, [esp]
        W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0073DE74 mov dword ptr [esp+0x10], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x0073DE81);  // 0073DE7C call 0x0011D640
        Push(c, 0x0u);  // 0073DE81 push 0x00
        Push(c, 0x8AF174E9u);  // 0073DE83 push 0x8AF174E9
        Push(c, 0x3u);  // 0073DE88 push 0x03
        CallAt(c, R32(0x9222C4u), 0x0073DE90);  // 0073DE8A call [0x009222C4]
        c.esp = c.esp + 0xCu;  // 0073DE90 add esp, 0x0C
        c.ecx = R32(c.esp + 0x8u);  // 0073DE93 mov ecx, [esp+0x08]
        W32(c.fs_base, c.ecx);  // 0073DE97 mov fs:[0x00000000], ecx
        c.esp = c.esp + 0x14u;  // 0073DE9E add esp, 0x14
        return Ret(c);  // 0073DEA1 ret
    }
    if (c.eax == 0x1u) {  // 0073DEA5 jnz 0x0073DF10
        Push(c, 0x81DF34u);  // 0073DEA7 push 0x81DF34
        c.ecx = c.esp + 0x4u;  // 0073DEAC lea ecx, [esp+0x04]
        CallAt(c, 0x0011EB50, 0x0073DEB5);  // 0073DEB0 call 0x0011EB50
        c.edx = R32(0x922030u);  // 0073DEB5 mov edx, [0x00922030]
        c.eax = R32(c.edx + 0x908u);  // 0073DEBB mov eax, [edx+0x908]
        Push(c, 0x0u);  // 0073DEC1 push 0x00
        Push(c, 0xF7458E42u);  // 0073DEC3 push 0xF7458E42
        c.ecx = c.esp + 0x8u;  // 0073DEC8 lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 0073DECC push ecx
        Push(c, c.eax);  // 0073DECD push eax
        W32(c.esp + 0x20u, 0x1u);  // 0073DECE mov dword ptr [esp+0x20], 0x01
        CallAt(c, R32(0x92220Cu), 0x0073DEDC);  // 0073DED6 call [0x0092220C]
        c.esp = c.esp + 0x10u;  // 0073DEDC add esp, 0x10
        c.ecx = c.esp;  // 0073DEDF lea ecx, [esp]
        W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0073DEE2 mov dword ptr [esp+0x10], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x0073DEEF);  // 0073DEEA call 0x0011D640
        Push(c, 0x0u);  // 0073DEEF push 0x00
        Push(c, 0x8AF174E8u);  // 0073DEF1 push 0x8AF174E8
        Push(c, 0x3u);  // 0073DEF6 push 0x03
        CallAt(c, R32(0x9222C4u), 0x0073DEFE);  // 0073DEF8 call [0x009222C4]
        c.esp = c.esp + 0xCu;  // 0073DEFE add esp, 0x0C
        c.ecx = R32(c.esp + 0x8u);  // 0073DF01 mov ecx, [esp+0x08]
        W32(c.fs_base, c.ecx);  // 0073DF05 mov fs:[0x00000000], ecx
        c.esp = c.esp + 0x14u;  // 0073DF0C add esp, 0x14
        return Ret(c);  // 0073DF0F ret
    }
    if (c.eax == 0) {  // 0073DF12 jnz 0x0073DF5D
        Push(c, 0x81DF18u);  // 0073DF14 push 0x81DF18
        c.ecx = c.esp + 0x8u;  // 0073DF19 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x0073DF22);  // 0073DF1D call 0x0011EB50
        c.edx = R32(0x922030u);  // 0073DF22 mov edx, [0x00922030]
        c.eax = R32(c.edx + 0x908u);  // 0073DF28 mov eax, [edx+0x908]
        Push(c, 0x0u);  // 0073DF2E push 0x00
        Push(c, 0xF7458E42u);  // 0073DF30 push 0xF7458E42
        c.ecx = c.esp + 0xCu;  // 0073DF35 lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 0073DF39 push ecx
        Push(c, c.eax);  // 0073DF3A push eax
        W32(c.esp + 0x20u, 0x2u);  // 0073DF3B mov dword ptr [esp+0x20], 0x02
        CallAt(c, R32(0x92220Cu), 0x0073DF49);  // 0073DF43 call [0x0092220C]
        c.esp = c.esp + 0x10u;  // 0073DF49 add esp, 0x10
        c.ecx = c.esp + 0x4u;  // 0073DF4C lea ecx, [esp+0x04]
        W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0073DF50 mov dword ptr [esp+0x10], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x0073DF5D);  // 0073DF58 call 0x0011D640
    }
    c.ecx = R32(c.esp + 0x8u);  // 0073DF5D mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 0073DF61 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 0073DF68 add esp, 0x14
    return Ret(c);  // 0073DF6B ret
}

// Bro_eilendorf__event4_rally_area (0073EDA0): calls Scr_HashName ("eilendorf::spawn_cemetary_guys"), the script interface's GScr_GetEntVar, the script interface's Scr_QueueNotify (notify hashes 0xE2A210CF, 0xD5B228BA); sets to 1 the byte +0x896 of an object it holds (the level object for a notify)
void Bro_eilendorf__event4_rally_area(X86Context& c) {
    Push(c, c.ecx);  // 0073EDA0 push ecx
    c.eax = c.esp;  // 0073EDA1 lea eax, [esp]
    Push(c, 0x81E118u);  // 0073EDA4 push 0x81E118
    Push(c, c.eax);  // 0073EDA9 push eax
    CallAt(c, 0x0011D890, 0x0073EDAF);  // 0073EDAA call 0x0011D890
    c.eax = R32(c.eax);  // 0073EDAF mov eax, [eax]
    c.ecx = R32(c.esp + 0x10u);  // 0073EDB1 mov ecx, [esp+0x10]
    Push(c, c.eax);  // 0073EDB5 push eax
    Push(c, 0xE2A210CFu);  // 0073EDB6 push 0xE2A210CF
    Push(c, c.ecx);  // 0073EDBB push ecx
    CallAt(c, R32(0x9221C0u), 0x0073EDC2);  // 0073EDBC call [0x009221C0]
    c.edx = R32(0x922030u);  // 0073EDC2 mov edx, [0x00922030]
    W8(c.edx + 0x896u, uint8_t(0x1u));  // 0073EDC8 mov byte ptr [edx+0x896], 0x01
    c.eax = R32(0x922030u);  // 0073EDCF mov eax, [0x00922030]
    c.ecx = R32(c.eax + 0x4u);  // 0073EDD4 mov ecx, [eax+0x04]
    Push(c, 0xD5B228BAu);  // 0073EDD7 push 0xD5B228BA
    Push(c, c.ecx);  // 0073EDDC push ecx
    CallAt(c, R32(0x9221A4u), 0x0073EDE3);  // 0073EDDD call [0x009221A4]
    c.esp = c.esp + 0x20u;  // 0073EDE3 add esp, 0x20
    return Ret(c);  // 0073EDE6 ret
}

// BroLvl_eilendorf_CemeteryGates (0073EF00): calls the script interface's GScr_GetEntArray ("cemetery_gate_1a"), the script interface's ScrEnt_GetOrigin, the script interface's ScrEnt_SetOrigin, the script interface's GScr_GetEntArray ("cemetery_gate_1b"), the script interface's ScrEnt_GetOrigin, the script interface's ScrEnt_SetOrigin, the script interface's GScr_GetEntArray ("cemetery_gate_1c"), the script interface's ScrEnt_GetOrigin, the script interface's ScrEnt_SetOrigin, the script interface's GScr_GetEntArray ("cemetery_gate_2a"), the script interface's ScrEnt_GetOrigin, the script interface's ScrEnt_SetOrigin, the script interface's GScr_GetEntArray ("cemetery_gate_2b"), the script interface's ScrEnt_GetOrigin, the script interface's ScrEnt_SetOrigin, the script interface's GScr_GetEntArray ("cemetery_gate_2c"), the script interface's ScrEnt_GetOrigin, the script interface's ScrEnt_SetOrigin; sets to 1 the byte +0x995 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_eilendorf_CemeteryGates(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0073EF00 push 0xFFFFFFFF
    Push(c, 0x3656ACu);  // 0073EF02 push 0x3656AC
    c.eax = R32(c.fs_base);  // 0073EF07 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0073EF0D push eax
    W32(c.fs_base, c.esp);  // 0073EF0E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 0073EF15 sub esp, 0x28
    c.eax = R32(0x922030u);  // 0073EF18 mov eax, [0x00922030]
    Push(c, c.esi);  // 0073EF1D push esi
    Push(c, c.edi);  // 0073EF1E push edi
    Push(c, 0x81E1CCu);  // 0073EF1F push 0x81E1CC
    c.ecx = c.esp + 0xCu;  // 0073EF24 lea ecx, [esp+0x0C]
    W8(c.eax + 0x995u, uint8_t(0x1u));  // 0073EF28 mov byte ptr [eax+0x995], 0x01
    CallAt(c, 0x0011EB50, 0x0073EF34);  // 0073EF2F call 0x0011EB50
    Push(c, 0x0u);  // 0073EF34 push 0x00
    Push(c, 0x0u);  // 0073EF36 push 0x00
    Push(c, 0x0u);  // 0073EF38 push 0x00
    c.ecx = c.esp + 0x14u;  // 0073EF3A lea ecx, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 0073EF3E push 0xD786B4C
    Push(c, c.ecx);  // 0073EF43 push ecx
    W32(c.esp + 0x4Cu, 0x0u);  // 0073EF44 mov dword ptr [esp+0x4C], 0x00
    CallAt(c, R32(0x9221C4u), 0x0073EF52);  // 0073EF4C call [0x009221C4]
    c.edi = c.edi | 0xFFFFFFFFu;  // 0073EF52 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 0073EF55 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 0073EF58 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 0073EF5C mov esi, eax
    W32(c.esp + 0x38u, c.edi);  // 0073EF5E mov [esp+0x38], edi
    CallAt(c, 0x0011D640, 0x0073EF67);  // 0073EF62 call 0x0011D640
    c.edx = c.esp + 0x18u;  // 0073EF67 lea edx, [esp+0x18]
    Push(c, c.esi);  // 0073EF6B push esi
    Push(c, c.edx);  // 0073EF6C push edx
    CallAt(c, R32(0x922B20u), 0x0073EF73);  // 0073EF6D call [0x00922B20]
    c.ecx = R32(c.eax);  // 0073EF73 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0073EF75 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0073EF78 mov eax, [eax+0x08]
    W32(c.esp + 0x14u, c.ecx);  // 0073EF7B mov [esp+0x14], ecx
    LoadSS(c, 2, R32(c.esp + 0x14u));  // 0073EF7F movss xmm2, dword ptr [esp+0x14]
    Push(c, c.ecx);  // 0073EF85 push ecx
    W32(c.esp + 0x1Cu, c.edx);  // 0073EF86 mov [esp+0x1C], edx
    LoadSS(c, 1, R32(c.esp + 0x1Cu));  // 0073EF8A movss xmm1, dword ptr [esp+0x1C]
    W32(c.esp + 0x20u, c.eax);  // 0073EF90 mov [esp+0x20], eax
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 0073EF94 movss xmm0, dword ptr [esp+0x20]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x7E5C14u);  // 0073EF9A subss xmm0, [0x007E5C14]
    W32(c.esp + 0x18u, c.xmm[2].u[0]);  // 0073EFA2 movss [esp+0x18], xmm2
    c.edx = R32(c.esp + 0x18u);  // 0073EFA8 mov edx, [esp+0x18]
    c.ecx = c.esp;  // 0073EFAC mov ecx, esp
    W32(c.ecx, c.edx);  // 0073EFAE mov [ecx], edx
    W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 0073EFB0 movss [esp+0x1C], xmm1
    c.eax = R32(c.esp + 0x1Cu);  // 0073EFB6 mov eax, [esp+0x1C]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0073EFBA movss [esp+0x20], xmm0
    c.edx = R32(c.esp + 0x20u);  // 0073EFC0 mov edx, [esp+0x20]
    W32(c.ecx + 0x4u, c.eax);  // 0073EFC4 mov [ecx+0x04], eax
    Push(c, c.esi);  // 0073EFC7 push esi
    W32(c.ecx + 0x8u, c.edx);  // 0073EFC8 mov [ecx+0x08], edx
    CallAt(c, R32(0x922B24u), 0x0073EFD1);  // 0073EFCB call [0x00922B24]
    c.esp = c.esp + 0x10u;  // 0073EFD1 add esp, 0x10
    Push(c, 0x81E1B8u);  // 0073EFD4 push 0x81E1B8
    c.ecx = c.esp + 0xCu;  // 0073EFD9 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0073EFE2);  // 0073EFDD call 0x0011EB50
    Push(c, 0x0u);  // 0073EFE2 push 0x00
    Push(c, 0x0u);  // 0073EFE4 push 0x00
    Push(c, 0x0u);  // 0073EFE6 push 0x00
    c.eax = c.esp + 0x14u;  // 0073EFE8 lea eax, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 0073EFEC push 0xD786B4C
    Push(c, c.eax);  // 0073EFF1 push eax
    W32(c.esp + 0x4Cu, 0x1u);  // 0073EFF2 mov dword ptr [esp+0x4C], 0x01
    CallAt(c, R32(0x9221C4u), 0x0073F000);  // 0073EFFA call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0073F000 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 0073F003 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 0073F007 mov esi, eax
    W32(c.esp + 0x38u, c.edi);  // 0073F009 mov [esp+0x38], edi
    CallAt(c, 0x0011D640, 0x0073F012);  // 0073F00D call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 0073F012 lea ecx, [esp+0x18]
    Push(c, c.esi);  // 0073F016 push esi
    Push(c, c.ecx);  // 0073F017 push ecx
    CallAt(c, R32(0x922B20u), 0x0073F01E);  // 0073F018 call [0x00922B20]
    c.edx = R32(c.eax);  // 0073F01E mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0073F020 mov ecx, [eax+0x04]
    W32(c.esp + 0x14u, c.edx);  // 0073F023 mov [esp+0x14], edx
    c.edx = R32(c.eax + 0x8u);  // 0073F027 mov edx, [eax+0x08]
    LoadSS(c, 2, R32(c.esp + 0x14u));  // 0073F02A movss xmm2, dword ptr [esp+0x14]
    W32(c.esp + 0x1Cu, c.edx);  // 0073F030 mov [esp+0x1C], edx
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 0073F034 movss xmm0, dword ptr [esp+0x1C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x7E5C14u);  // 0073F03A subss xmm0, [0x007E5C14]
    W32(c.esp + 0x18u, c.ecx);  // 0073F042 mov [esp+0x18], ecx
    LoadSS(c, 1, R32(c.esp + 0x18u));  // 0073F046 movss xmm1, dword ptr [esp+0x18]
    Push(c, c.ecx);  // 0073F04C push ecx
    W32(c.esp + 0x18u, c.xmm[2].u[0]);  // 0073F04D movss [esp+0x18], xmm2
    c.ecx = R32(c.esp + 0x18u);  // 0073F053 mov ecx, [esp+0x18]
    c.eax = c.esp;  // 0073F057 mov eax, esp
    W32(c.eax, c.ecx);  // 0073F059 mov [eax], ecx
    W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 0073F05B movss [esp+0x1C], xmm1
    c.edx = R32(c.esp + 0x1Cu);  // 0073F061 mov edx, [esp+0x1C]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0073F065 movss [esp+0x20], xmm0
    c.ecx = R32(c.esp + 0x20u);  // 0073F06B mov ecx, [esp+0x20]
    W32(c.eax + 0x4u, c.edx);  // 0073F06F mov [eax+0x04], edx
    Push(c, c.esi);  // 0073F072 push esi
    W32(c.eax + 0x8u, c.ecx);  // 0073F073 mov [eax+0x08], ecx
    CallAt(c, R32(0x922B24u), 0x0073F07C);  // 0073F076 call [0x00922B24]
    c.esp = c.esp + 0x10u;  // 0073F07C add esp, 0x10
    Push(c, 0x81E1A4u);  // 0073F07F push 0x81E1A4
    c.ecx = c.esp + 0xCu;  // 0073F084 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0073F08D);  // 0073F088 call 0x0011EB50
    Push(c, 0x0u);  // 0073F08D push 0x00
    Push(c, 0x0u);  // 0073F08F push 0x00
    Push(c, 0x0u);  // 0073F091 push 0x00
    c.edx = c.esp + 0x14u;  // 0073F093 lea edx, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 0073F097 push 0xD786B4C
    Push(c, c.edx);  // 0073F09C push edx
    W32(c.esp + 0x4Cu, 0x2u);  // 0073F09D mov dword ptr [esp+0x4C], 0x02
    CallAt(c, R32(0x9221C4u), 0x0073F0AB);  // 0073F0A5 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0073F0AB add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 0073F0AE lea ecx, [esp+0x08]
    c.esi = c.eax;  // 0073F0B2 mov esi, eax
    W32(c.esp + 0x38u, c.edi);  // 0073F0B4 mov [esp+0x38], edi
    CallAt(c, 0x0011D640, 0x0073F0BD);  // 0073F0B8 call 0x0011D640
    c.eax = c.esp + 0x18u;  // 0073F0BD lea eax, [esp+0x18]
    Push(c, c.esi);  // 0073F0C1 push esi
    Push(c, c.eax);  // 0073F0C2 push eax
    CallAt(c, R32(0x922B20u), 0x0073F0C9);  // 0073F0C3 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0073F0C9 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0073F0CB mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0073F0CE mov eax, [eax+0x08]
    W32(c.esp + 0x14u, c.ecx);  // 0073F0D1 mov [esp+0x14], ecx
    LoadSS(c, 2, R32(c.esp + 0x14u));  // 0073F0D5 movss xmm2, dword ptr [esp+0x14]
    Push(c, c.ecx);  // 0073F0DB push ecx
    W32(c.esp + 0x1Cu, c.edx);  // 0073F0DC mov [esp+0x1C], edx
    LoadSS(c, 1, R32(c.esp + 0x1Cu));  // 0073F0E0 movss xmm1, dword ptr [esp+0x1C]
    W32(c.esp + 0x20u, c.eax);  // 0073F0E6 mov [esp+0x20], eax
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 0073F0EA movss xmm0, dword ptr [esp+0x20]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x7E5C14u);  // 0073F0F0 subss xmm0, [0x007E5C14]
    W32(c.esp + 0x18u, c.xmm[2].u[0]);  // 0073F0F8 movss [esp+0x18], xmm2
    c.edx = R32(c.esp + 0x18u);  // 0073F0FE mov edx, [esp+0x18]
    c.ecx = c.esp;  // 0073F102 mov ecx, esp
    W32(c.ecx, c.edx);  // 0073F104 mov [ecx], edx
    W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 0073F106 movss [esp+0x1C], xmm1
    c.eax = R32(c.esp + 0x1Cu);  // 0073F10C mov eax, [esp+0x1C]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0073F110 movss [esp+0x20], xmm0
    c.edx = R32(c.esp + 0x20u);  // 0073F116 mov edx, [esp+0x20]
    W32(c.ecx + 0x4u, c.eax);  // 0073F11A mov [ecx+0x04], eax
    Push(c, c.esi);  // 0073F11D push esi
    W32(c.ecx + 0x8u, c.edx);  // 0073F11E mov [ecx+0x08], edx
    CallAt(c, R32(0x922B24u), 0x0073F127);  // 0073F121 call [0x00922B24]
    c.esp = c.esp + 0x10u;  // 0073F127 add esp, 0x10
    Push(c, 0x81E190u);  // 0073F12A push 0x81E190
    c.ecx = c.esp + 0xCu;  // 0073F12F lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0073F138);  // 0073F133 call 0x0011EB50
    Push(c, 0x0u);  // 0073F138 push 0x00
    Push(c, 0x0u);  // 0073F13A push 0x00
    Push(c, 0x0u);  // 0073F13C push 0x00
    c.eax = c.esp + 0x14u;  // 0073F13E lea eax, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 0073F142 push 0xD786B4C
    Push(c, c.eax);  // 0073F147 push eax
    W32(c.esp + 0x4Cu, 0x3u);  // 0073F148 mov dword ptr [esp+0x4C], 0x03
    CallAt(c, R32(0x9221C4u), 0x0073F156);  // 0073F150 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0073F156 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 0073F159 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 0073F15D mov esi, eax
    W32(c.esp + 0x38u, c.edi);  // 0073F15F mov [esp+0x38], edi
    CallAt(c, 0x0011D640, 0x0073F168);  // 0073F163 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 0073F168 lea ecx, [esp+0x18]
    Push(c, c.esi);  // 0073F16C push esi
    Push(c, c.ecx);  // 0073F16D push ecx
    CallAt(c, R32(0x922B20u), 0x0073F174);  // 0073F16E call [0x00922B20]
    c.edx = R32(c.eax);  // 0073F174 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0073F176 mov ecx, [eax+0x04]
    W32(c.esp + 0x14u, c.edx);  // 0073F179 mov [esp+0x14], edx
    c.edx = R32(c.eax + 0x8u);  // 0073F17D mov edx, [eax+0x08]
    LoadSS(c, 2, R32(c.esp + 0x14u));  // 0073F180 movss xmm2, dword ptr [esp+0x14]
    Push(c, c.ecx);  // 0073F186 push ecx
    W32(c.esp + 0x1Cu, c.ecx);  // 0073F187 mov [esp+0x1C], ecx
    LoadSS(c, 1, R32(c.esp + 0x1Cu));  // 0073F18B movss xmm1, dword ptr [esp+0x1C]
    W32(c.esp + 0x20u, c.edx);  // 0073F191 mov [esp+0x20], edx
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 0073F195 movss xmm0, dword ptr [esp+0x20]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x7E5C14u));  // 0073F19B addss xmm0, [0x007E5C14]
    W32(c.esp + 0x18u, c.xmm[2].u[0]);  // 0073F1A3 movss [esp+0x18], xmm2
    c.ecx = R32(c.esp + 0x18u);  // 0073F1A9 mov ecx, [esp+0x18]
    c.eax = c.esp;  // 0073F1AD mov eax, esp
    W32(c.eax, c.ecx);  // 0073F1AF mov [eax], ecx
    W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 0073F1B1 movss [esp+0x1C], xmm1
    c.edx = R32(c.esp + 0x1Cu);  // 0073F1B7 mov edx, [esp+0x1C]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0073F1BB movss [esp+0x20], xmm0
    c.ecx = R32(c.esp + 0x20u);  // 0073F1C1 mov ecx, [esp+0x20]
    W32(c.eax + 0x4u, c.edx);  // 0073F1C5 mov [eax+0x04], edx
    Push(c, c.esi);  // 0073F1C8 push esi
    W32(c.eax + 0x8u, c.ecx);  // 0073F1C9 mov [eax+0x08], ecx
    CallAt(c, R32(0x922B24u), 0x0073F1D2);  // 0073F1CC call [0x00922B24]
    c.esp = c.esp + 0x10u;  // 0073F1D2 add esp, 0x10
    Push(c, 0x81E17Cu);  // 0073F1D5 push 0x81E17C
    c.ecx = c.esp + 0xCu;  // 0073F1DA lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0073F1E3);  // 0073F1DE call 0x0011EB50
    Push(c, 0x0u);  // 0073F1E3 push 0x00
    Push(c, 0x0u);  // 0073F1E5 push 0x00
    Push(c, 0x0u);  // 0073F1E7 push 0x00
    c.edx = c.esp + 0x14u;  // 0073F1E9 lea edx, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 0073F1ED push 0xD786B4C
    Push(c, c.edx);  // 0073F1F2 push edx
    W32(c.esp + 0x4Cu, 0x4u);  // 0073F1F3 mov dword ptr [esp+0x4C], 0x04
    CallAt(c, R32(0x9221C4u), 0x0073F201);  // 0073F1FB call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0073F201 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 0073F204 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 0073F208 mov esi, eax
    W32(c.esp + 0x38u, c.edi);  // 0073F20A mov [esp+0x38], edi
    CallAt(c, 0x0011D640, 0x0073F213);  // 0073F20E call 0x0011D640
    c.eax = c.esp + 0x18u;  // 0073F213 lea eax, [esp+0x18]
    Push(c, c.esi);  // 0073F217 push esi
    Push(c, c.eax);  // 0073F218 push eax
    CallAt(c, R32(0x922B20u), 0x0073F21F);  // 0073F219 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0073F21F mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0073F221 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0073F224 mov eax, [eax+0x08]
    W32(c.esp + 0x14u, c.ecx);  // 0073F227 mov [esp+0x14], ecx
    LoadSS(c, 2, R32(c.esp + 0x14u));  // 0073F22B movss xmm2, dword ptr [esp+0x14]
    Push(c, c.ecx);  // 0073F231 push ecx
    W32(c.esp + 0x1Cu, c.edx);  // 0073F232 mov [esp+0x1C], edx
    LoadSS(c, 1, R32(c.esp + 0x1Cu));  // 0073F236 movss xmm1, dword ptr [esp+0x1C]
    W32(c.esp + 0x20u, c.eax);  // 0073F23C mov [esp+0x20], eax
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 0073F240 movss xmm0, dword ptr [esp+0x20]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x7E5C14u));  // 0073F246 addss xmm0, [0x007E5C14]
    W32(c.esp + 0x18u, c.xmm[2].u[0]);  // 0073F24E movss [esp+0x18], xmm2
    c.edx = R32(c.esp + 0x18u);  // 0073F254 mov edx, [esp+0x18]
    c.ecx = c.esp;  // 0073F258 mov ecx, esp
    W32(c.ecx, c.edx);  // 0073F25A mov [ecx], edx
    W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 0073F25C movss [esp+0x1C], xmm1
    c.eax = R32(c.esp + 0x1Cu);  // 0073F262 mov eax, [esp+0x1C]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0073F266 movss [esp+0x20], xmm0
    c.edx = R32(c.esp + 0x20u);  // 0073F26C mov edx, [esp+0x20]
    W32(c.ecx + 0x4u, c.eax);  // 0073F270 mov [ecx+0x04], eax
    Push(c, c.esi);  // 0073F273 push esi
    W32(c.ecx + 0x8u, c.edx);  // 0073F274 mov [ecx+0x08], edx
    CallAt(c, R32(0x922B24u), 0x0073F27D);  // 0073F277 call [0x00922B24]
    c.esp = c.esp + 0x10u;  // 0073F27D add esp, 0x10
    Push(c, 0x81E168u);  // 0073F280 push 0x81E168
    c.ecx = c.esp + 0xCu;  // 0073F285 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0073F28E);  // 0073F289 call 0x0011EB50
    Push(c, 0x0u);  // 0073F28E push 0x00
    Push(c, 0x0u);  // 0073F290 push 0x00
    Push(c, 0x0u);  // 0073F292 push 0x00
    c.eax = c.esp + 0x14u;  // 0073F294 lea eax, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 0073F298 push 0xD786B4C
    Push(c, c.eax);  // 0073F29D push eax
    W32(c.esp + 0x4Cu, 0x5u);  // 0073F29E mov dword ptr [esp+0x4C], 0x05
    CallAt(c, R32(0x9221C4u), 0x0073F2AC);  // 0073F2A6 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0073F2AC add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 0073F2AF lea ecx, [esp+0x08]
    c.esi = c.eax;  // 0073F2B3 mov esi, eax
    W32(c.esp + 0x38u, c.edi);  // 0073F2B5 mov [esp+0x38], edi
    CallAt(c, 0x0011D640, 0x0073F2BE);  // 0073F2B9 call 0x0011D640
    c.ecx = c.esp + 0x24u;  // 0073F2BE lea ecx, [esp+0x24]
    Push(c, c.esi);  // 0073F2C2 push esi
    Push(c, c.ecx);  // 0073F2C3 push ecx
    CallAt(c, R32(0x922B20u), 0x0073F2CA);  // 0073F2C4 call [0x00922B20]
    c.edx = R32(c.eax);  // 0073F2CA mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0073F2CC mov ecx, [eax+0x04]
    W32(c.esp + 0x14u, c.edx);  // 0073F2CF mov [esp+0x14], edx
    c.edx = R32(c.eax + 0x8u);  // 0073F2D3 mov edx, [eax+0x08]
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 0073F2D6 movss xmm0, dword ptr [esp+0x14]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0073F2DC movss [esp+0x20], xmm0
    Push(c, c.ecx);  // 0073F2E2 push ecx
    W32(c.esp + 0x1Cu, c.ecx);  // 0073F2E3 mov [esp+0x1C], ecx
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 0073F2E7 movss xmm0, dword ptr [esp+0x1C]
    c.ecx = R32(c.esp + 0x24u);  // 0073F2ED mov ecx, [esp+0x24]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0073F2F1 movss [esp+0x28], xmm0
    W32(c.esp + 0x20u, c.edx);  // 0073F2F7 mov [esp+0x20], edx
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 0073F2FB movss xmm0, dword ptr [esp+0x20]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EC64u));  // 0073F301 addss xmm0, [0x0083EC64]
    c.edx = R32(c.esp + 0x28u);  // 0073F309 mov edx, [esp+0x28]
    c.eax = c.esp;  // 0073F30D mov eax, esp
    W32(c.eax, c.ecx);  // 0073F30F mov [eax], ecx
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0073F311 movss [esp+0x2C], xmm0
    c.ecx = R32(c.esp + 0x2Cu);  // 0073F317 mov ecx, [esp+0x2C]
    W32(c.eax + 0x4u, c.edx);  // 0073F31B mov [eax+0x04], edx
    Push(c, c.esi);  // 0073F31E push esi
    W32(c.eax + 0x8u, c.ecx);  // 0073F31F mov [eax+0x08], ecx
    CallAt(c, R32(0x922B24u), 0x0073F328);  // 0073F322 call [0x00922B24]
    c.ecx = R32(c.esp + 0x40u);  // 0073F328 mov ecx, [esp+0x40]
    c.esp = c.esp + 0x10u;  // 0073F32C add esp, 0x10
    c.edi = Pop(c);  // 0073F32F pop edi
    W32(c.fs_base, c.ecx);  // 0073F330 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0073F337 pop esi
    c.esp = c.esp + 0x34u;  // 0073F338 add esp, 0x34
    return Ret(c);  // 0073F33B ret
}

// Bro_eilendorf__block_cemetery (0073F340): calls Scr_HashName ("eilendorf::block_cemetery"), the script interface's GScr_GetEntVar, BroLvl_eilendorf_CemeteryGates
void Bro_eilendorf__block_cemetery(X86Context& c) {
    Push(c, c.ecx);  // 0073F340 push ecx
    c.eax = c.esp;  // 0073F341 lea eax, [esp]
    Push(c, 0x81E1E0u);  // 0073F344 push 0x81E1E0
    Push(c, c.eax);  // 0073F349 push eax
    CallAt(c, 0x0011D890, 0x0073F34F);  // 0073F34A call 0x0011D890
    c.eax = R32(c.eax);  // 0073F34F mov eax, [eax]
    c.ecx = R32(c.esp + 0x10u);  // 0073F351 mov ecx, [esp+0x10]
    Push(c, c.eax);  // 0073F355 push eax
    Push(c, 0xE2A210CFu);  // 0073F356 push 0xE2A210CF
    Push(c, c.ecx);  // 0073F35B push ecx
    CallAt(c, R32(0x9221C0u), 0x0073F362);  // 0073F35C call [0x009221C0]
    c.eax = R32(0x922030u);  // 0073F362 mov eax, [0x00922030]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x995u)));  // 0073F367 mov cl, byte ptr [eax+0x995]
    c.esp = c.esp + 0x14u;  // 0073F36D add esp, 0x14
    if ((c.ecx & 0xFF) == 0) {  // 0073F372 jnz 0x0073F384
        c.edx = R32(c.eax + 0x4u);  // 0073F374 mov edx, [eax+0x04]
        Push(c, c.ecx);  // 0073F377 push ecx
        c.ecx = c.esp;  // 0073F378 mov ecx, esp
        W32(c.ecx, c.edx);  // 0073F37A mov [ecx], edx
        CallAt(c, 0x0073EF00, 0x0073F381);  // 0073F37C call 0x0073EF00
        c.esp = c.esp + 0x4u;  // 0073F381 add esp, 0x04
    }
    c.ecx = Pop(c);  // 0073F384 pop ecx
    return Ret(c);  // 0073F385 ret
}

// Bro_eilendorf__spawn_trench1_guys (0073F390): calls Scr_HashName ("eilendorf::spawn_trench1_guys"), the script interface's GScr_GetEntVar, the script interface's Scr_QueueNotify (notify hashes 0xE2A210CF, 0xA2158348); sets to 1 the byte +0x9A9 of an object it holds (the level object for a notify)
void Bro_eilendorf__spawn_trench1_guys(X86Context& c) {
    Push(c, c.ecx);  // 0073F390 push ecx
    c.eax = c.esp;  // 0073F391 lea eax, [esp]
    Push(c, 0x81E1FCu);  // 0073F394 push 0x81E1FC
    Push(c, c.eax);  // 0073F399 push eax
    CallAt(c, 0x0011D890, 0x0073F39F);  // 0073F39A call 0x0011D890
    c.eax = R32(c.eax);  // 0073F39F mov eax, [eax]
    c.ecx = R32(c.esp + 0x10u);  // 0073F3A1 mov ecx, [esp+0x10]
    Push(c, c.eax);  // 0073F3A5 push eax
    Push(c, 0xE2A210CFu);  // 0073F3A6 push 0xE2A210CF
    Push(c, c.ecx);  // 0073F3AB push ecx
    CallAt(c, R32(0x9221C0u), 0x0073F3B2);  // 0073F3AC call [0x009221C0]
    c.edx = R32(0x922030u);  // 0073F3B2 mov edx, [0x00922030]
    W8(c.edx + 0x9A9u, uint8_t(0x1u));  // 0073F3B8 mov byte ptr [edx+0x9A9], 0x01
    c.eax = R32(0x922030u);  // 0073F3BF mov eax, [0x00922030]
    c.ecx = R32(c.eax + 0x4u);  // 0073F3C4 mov ecx, [eax+0x04]
    Push(c, 0xA2158348u);  // 0073F3C7 push 0xA2158348
    Push(c, c.ecx);  // 0073F3CC push ecx
    CallAt(c, R32(0x9221A4u), 0x0073F3D3);  // 0073F3CD call [0x009221A4]
    c.esp = c.esp + 0x20u;  // 0073F3D3 add esp, 0x20
    return Ret(c);  // 0073F3D6 ret
}

// Bro_eilendorf__spawn_cemetary4 (0073F3E0): calls Scr_HashName ("eilendorf::spawn_cemetary4"), the script interface's GScr_GetEntVar, the script interface's Scr_QueueNotify (notify hashes 0xE2A210CF, 0xA742DB01); sets to 1 the byte +0x905 of an object it holds (the level object for a notify)
void Bro_eilendorf__spawn_cemetary4(X86Context& c) {
    Push(c, c.ecx);  // 0073F3E0 push ecx
    c.eax = c.esp;  // 0073F3E1 lea eax, [esp]
    Push(c, 0x81E21Cu);  // 0073F3E4 push 0x81E21C
    Push(c, c.eax);  // 0073F3E9 push eax
    CallAt(c, 0x0011D890, 0x0073F3EF);  // 0073F3EA call 0x0011D890
    c.eax = R32(c.eax);  // 0073F3EF mov eax, [eax]
    c.ecx = R32(c.esp + 0x10u);  // 0073F3F1 mov ecx, [esp+0x10]
    Push(c, c.eax);  // 0073F3F5 push eax
    Push(c, 0xE2A210CFu);  // 0073F3F6 push 0xE2A210CF
    Push(c, c.ecx);  // 0073F3FB push ecx
    CallAt(c, R32(0x9221C0u), 0x0073F402);  // 0073F3FC call [0x009221C0]
    c.edx = R32(0x922030u);  // 0073F402 mov edx, [0x00922030]
    W8(c.edx + 0x905u, uint8_t(0x1u));  // 0073F408 mov byte ptr [edx+0x905], 0x01
    c.eax = R32(0x922030u);  // 0073F40F mov eax, [0x00922030]
    c.ecx = R32(c.eax + 0x4u);  // 0073F414 mov ecx, [eax+0x04]
    Push(c, 0xA742DB01u);  // 0073F417 push 0xA742DB01
    Push(c, c.ecx);  // 0073F41C push ecx
    CallAt(c, R32(0x9221A4u), 0x0073F423);  // 0073F41D call [0x009221A4]
    c.esp = c.esp + 0x20u;  // 0073F423 add esp, 0x20
    return Ret(c);  // 0073F426 ret
}

// Bro_eilendorf__spawn_cemetary5 (0073F430): calls Scr_HashName ("eilendorf::spawn_cemetary5"), the script interface's GScr_GetEntVar, the script interface's Scr_QueueNotify (notify hashes 0xE2A210CF, 0xA742DB00); sets to 1 the byte +0x9B0 of an object it holds (the level object for a notify)
void Bro_eilendorf__spawn_cemetary5(X86Context& c) {
    Push(c, c.ecx);  // 0073F430 push ecx
    c.eax = c.esp;  // 0073F431 lea eax, [esp]
    Push(c, 0x81E238u);  // 0073F434 push 0x81E238
    Push(c, c.eax);  // 0073F439 push eax
    CallAt(c, 0x0011D890, 0x0073F43F);  // 0073F43A call 0x0011D890
    c.eax = R32(c.eax);  // 0073F43F mov eax, [eax]
    c.ecx = R32(c.esp + 0x10u);  // 0073F441 mov ecx, [esp+0x10]
    Push(c, c.eax);  // 0073F445 push eax
    Push(c, 0xE2A210CFu);  // 0073F446 push 0xE2A210CF
    Push(c, c.ecx);  // 0073F44B push ecx
    CallAt(c, R32(0x9221C0u), 0x0073F452);  // 0073F44C call [0x009221C0]
    c.edx = R32(0x922030u);  // 0073F452 mov edx, [0x00922030]
    W8(c.edx + 0x9B0u, uint8_t(0x1u));  // 0073F458 mov byte ptr [edx+0x9B0], 0x01
    c.eax = R32(0x922030u);  // 0073F45F mov eax, [0x00922030]
    c.ecx = R32(c.eax + 0x4u);  // 0073F464 mov ecx, [eax+0x04]
    Push(c, 0xA742DB00u);  // 0073F467 push 0xA742DB00
    Push(c, c.ecx);  // 0073F46C push ecx
    CallAt(c, R32(0x9221A4u), 0x0073F473);  // 0073F46D call [0x009221A4]
    c.esp = c.esp + 0x20u;  // 0073F473 add esp, 0x20
    return Ret(c);  // 0073F476 ret
}

// Bro_eilendorf__spawn_trench1b_guys (0073F480): calls Scr_HashName ("eilendorf::spawn_trench1b_guys"), the script interface's GScr_GetEntVar, the script interface's Scr_QueueNotify (notify hashes 0xE2A210CF, 0x3B395827); sets to 1 the byte +0x942 of an object it holds (the level object for a notify)
void Bro_eilendorf__spawn_trench1b_guys(X86Context& c) {
    Push(c, c.ecx);  // 0073F480 push ecx
    c.eax = c.esp;  // 0073F481 lea eax, [esp]
    Push(c, 0x81E254u);  // 0073F484 push 0x81E254
    Push(c, c.eax);  // 0073F489 push eax
    CallAt(c, 0x0011D890, 0x0073F48F);  // 0073F48A call 0x0011D890
    c.eax = R32(c.eax);  // 0073F48F mov eax, [eax]
    c.ecx = R32(c.esp + 0x10u);  // 0073F491 mov ecx, [esp+0x10]
    Push(c, c.eax);  // 0073F495 push eax
    Push(c, 0xE2A210CFu);  // 0073F496 push 0xE2A210CF
    Push(c, c.ecx);  // 0073F49B push ecx
    CallAt(c, R32(0x9221C0u), 0x0073F4A2);  // 0073F49C call [0x009221C0]
    c.edx = R32(0x922030u);  // 0073F4A2 mov edx, [0x00922030]
    W8(c.edx + 0x942u, uint8_t(0x1u));  // 0073F4A8 mov byte ptr [edx+0x942], 0x01
    c.eax = R32(0x922030u);  // 0073F4AF mov eax, [0x00922030]
    c.ecx = R32(c.eax + 0x4u);  // 0073F4B4 mov ecx, [eax+0x04]
    Push(c, 0x3B395827u);  // 0073F4B7 push 0x3B395827
    Push(c, c.ecx);  // 0073F4BC push ecx
    CallAt(c, R32(0x9221A4u), 0x0073F4C3);  // 0073F4BD call [0x009221A4]
    c.esp = c.esp + 0x20u;  // 0073F4C3 add esp, 0x20
    return Ret(c);  // 0073F4C6 ret
}

// Bro_eilendorf__north_trench_fight3_auto_on (0073F710): calls Scr_HashName ("eilendorf::north_trench_fight3_auto_on"), the script interface's GScr_GetEntVar, the script interface's Scr_QueueNotify (notify hashes 0xE2A210CF, 0xC2070D89)
void Bro_eilendorf__north_trench_fight3_auto_on(X86Context& c) {
    Push(c, c.ecx);  // 0073F710 push ecx
    c.eax = c.esp;  // 0073F711 lea eax, [esp]
    Push(c, 0x81E2F0u);  // 0073F714 push 0x81E2F0
    Push(c, c.eax);  // 0073F719 push eax
    CallAt(c, 0x0011D890, 0x0073F71F);  // 0073F71A call 0x0011D890
    c.eax = R32(c.eax);  // 0073F71F mov eax, [eax]
    c.ecx = R32(c.esp + 0x10u);  // 0073F721 mov ecx, [esp+0x10]
    Push(c, c.eax);  // 0073F725 push eax
    Push(c, 0xE2A210CFu);  // 0073F726 push 0xE2A210CF
    Push(c, c.ecx);  // 0073F72B push ecx
    CallAt(c, R32(0x9221C0u), 0x0073F732);  // 0073F72C call [0x009221C0]
    c.edx = R32(0x922030u);  // 0073F732 mov edx, [0x00922030]
    SetLow8(c.eax, 0x1u);  // 0073F738 mov al, 0x01
    W8(c.edx + 0x978u, uint8_t((c.eax & 0xFF)));  // 0073F73A mov byte ptr [edx+0x978], al
    c.ecx = R32(0x922030u);  // 0073F740 mov ecx, [0x00922030]
    W8(c.ecx + 0x904u, uint8_t((c.eax & 0xFF)));  // 0073F746 mov byte ptr [ecx+0x904], al
    c.edx = R32(0x922030u);  // 0073F74C mov edx, [0x00922030]
    c.eax = R32(c.edx + 0x4u);  // 0073F752 mov eax, [edx+0x04]
    Push(c, 0xC2070D89u);  // 0073F755 push 0xC2070D89
    Push(c, c.eax);  // 0073F75A push eax
    CallAt(c, R32(0x9221A4u), 0x0073F761);  // 0073F75B call [0x009221A4]
    c.esp = c.esp + 0x20u;  // 0073F761 add esp, 0x20
    return Ret(c);  // 0073F764 ret
}

// BroLvl_eiledorf_NotifyE855F446_Flag978 (0073F770): calls a tail jump to the script interface's Scr_QueueNotify (notify hash 0xE855F446)
void BroLvl_eiledorf_NotifyE855F446_Flag978(X86Context& c) {
    c.eax = R32(0x922030u);  // 0073F770 mov eax, [0x00922030]
    W8(c.eax + 0x978u, uint8_t(0x0u));  // 0073F775 mov byte ptr [eax+0x978], 0x00
    c.ecx = R32(0x922030u);  // 0073F77C mov ecx, [0x00922030]
    c.edx = R32(c.ecx + 0x4u);  // 0073F782 mov edx, [ecx+0x04]
    W32(c.esp + 0x8u, 0xE855F446u);  // 0073F785 mov dword ptr [esp+0x08], 0xE855F446
    W32(c.esp + 0x4u, c.edx);  // 0073F78D mov [esp+0x04], edx
    return Jump(c, R32(0x9221A4u));  // 0073F791 jmp [0x009221A4]
}

// BroLvl_eiledorf_NorthTrenchTrig4 (0073F7A0): calls Scr_HashName ("eilendorf::north_trench_trig4"), the script interface's GScr_GetEntVar, the script interface's Scr_QueueNotify (notify hashes 0xE2A210CF, 0xC2070D89); sets to 1 the byte +0x904 of an object it holds (the level object for a notify)
void BroLvl_eiledorf_NorthTrenchTrig4(X86Context& c) {
    Push(c, c.ecx);  // 0073F7A0 push ecx
    c.eax = c.esp;  // 0073F7A1 lea eax, [esp]
    Push(c, 0x81E318u);  // 0073F7A4 push 0x81E318
    Push(c, c.eax);  // 0073F7A9 push eax
    CallAt(c, 0x0011D890, 0x0073F7AF);  // 0073F7AA call 0x0011D890
    c.eax = R32(c.eax);  // 0073F7AF mov eax, [eax]
    c.ecx = R32(c.esp + 0x10u);  // 0073F7B1 mov ecx, [esp+0x10]
    Push(c, c.eax);  // 0073F7B5 push eax
    Push(c, 0xE2A210CFu);  // 0073F7B6 push 0xE2A210CF
    Push(c, c.ecx);  // 0073F7BB push ecx
    CallAt(c, R32(0x9221C0u), 0x0073F7C2);  // 0073F7BC call [0x009221C0]
    c.edx = R32(0x922030u);  // 0073F7C2 mov edx, [0x00922030]
    W8(c.edx + 0x904u, uint8_t(0x1u));  // 0073F7C8 mov byte ptr [edx+0x904], 0x01
    c.eax = R32(0x922030u);  // 0073F7CF mov eax, [0x00922030]
    c.ecx = R32(c.eax + 0x4u);  // 0073F7D4 mov ecx, [eax+0x04]
    Push(c, 0xC2070D89u);  // 0073F7D7 push 0xC2070D89
    Push(c, c.ecx);  // 0073F7DC push ecx
    CallAt(c, R32(0x9221A4u), 0x0073F7E3);  // 0073F7DD call [0x009221A4]
    c.esp = c.esp + 0x20u;  // 0073F7E3 add esp, 0x20
    return Ret(c);  // 0073F7E6 ret
}

// Bro_eilendorf__last_bunker_downstairs (0073F7F0): calls Scr_HashName ("eilendorf::last_bunker_downstairs"), the script interface's GScr_GetEntVar, the script interface's Scr_QueueNotify (notify hashes 0xE2A210CF, 0x5280ABE8); sets to 1 the byte +0x940 of an object it holds (the level object for a notify)
void Bro_eilendorf__last_bunker_downstairs(X86Context& c) {
    Push(c, c.ecx);  // 0073F7F0 push ecx
    c.eax = c.esp;  // 0073F7F1 lea eax, [esp]
    Push(c, 0x81E338u);  // 0073F7F4 push 0x81E338
    Push(c, c.eax);  // 0073F7F9 push eax
    CallAt(c, 0x0011D890, 0x0073F7FF);  // 0073F7FA call 0x0011D890
    c.eax = R32(c.eax);  // 0073F7FF mov eax, [eax]
    c.ecx = R32(c.esp + 0x10u);  // 0073F801 mov ecx, [esp+0x10]
    Push(c, c.eax);  // 0073F805 push eax
    Push(c, 0xE2A210CFu);  // 0073F806 push 0xE2A210CF
    Push(c, c.ecx);  // 0073F80B push ecx
    CallAt(c, R32(0x9221C0u), 0x0073F812);  // 0073F80C call [0x009221C0]
    c.edx = R32(0x922030u);  // 0073F812 mov edx, [0x00922030]
    W8(c.edx + 0x940u, uint8_t(0x1u));  // 0073F818 mov byte ptr [edx+0x940], 0x01
    c.eax = R32(0x922030u);  // 0073F81F mov eax, [0x00922030]
    c.ecx = R32(c.eax + 0x4u);  // 0073F824 mov ecx, [eax+0x04]
    Push(c, 0x5280ABE8u);  // 0073F827 push 0x5280ABE8
    Push(c, c.ecx);  // 0073F82C push ecx
    CallAt(c, R32(0x9221A4u), 0x0073F833);  // 0073F82D call [0x009221A4]
    c.esp = c.esp + 0x20u;  // 0073F833 add esp, 0x20
    return Ret(c);  // 0073F836 ret
}

// Bro_eilendorf__last_bunker_downstairs2 (0073F840): calls Scr_HashName ("eilendorf::last_bunker_downstairs2"), the script interface's GScr_GetEntVar, the script interface's Scr_QueueNotify (notify hashes 0xE2A210CF, 0x50157D38); sets to 1 the byte +0x884 of an object it holds (the level object for a notify)
void Bro_eilendorf__last_bunker_downstairs2(X86Context& c) {
    Push(c, c.ecx);  // 0073F840 push ecx
    c.eax = c.esp;  // 0073F841 lea eax, [esp]
    Push(c, 0x81E35Cu);  // 0073F844 push 0x81E35C
    Push(c, c.eax);  // 0073F849 push eax
    CallAt(c, 0x0011D890, 0x0073F84F);  // 0073F84A call 0x0011D890
    c.eax = R32(c.eax);  // 0073F84F mov eax, [eax]
    c.ecx = R32(c.esp + 0x10u);  // 0073F851 mov ecx, [esp+0x10]
    Push(c, c.eax);  // 0073F855 push eax
    Push(c, 0xE2A210CFu);  // 0073F856 push 0xE2A210CF
    Push(c, c.ecx);  // 0073F85B push ecx
    CallAt(c, R32(0x9221C0u), 0x0073F862);  // 0073F85C call [0x009221C0]
    c.edx = R32(0x922030u);  // 0073F862 mov edx, [0x00922030]
    W8(c.edx + 0x884u, uint8_t(0x1u));  // 0073F868 mov byte ptr [edx+0x884], 0x01
    c.eax = R32(0x922030u);  // 0073F86F mov eax, [0x00922030]
    c.ecx = R32(c.eax + 0x4u);  // 0073F874 mov ecx, [eax+0x04]
    Push(c, 0x50157D38u);  // 0073F877 push 0x50157D38
    Push(c, c.ecx);  // 0073F87C push ecx
    CallAt(c, R32(0x9221A4u), 0x0073F883);  // 0073F87D call [0x009221A4]
    c.esp = c.esp + 0x20u;  // 0073F883 add esp, 0x20
    return Ret(c);  // 0073F886 ret
}

// Bro_eilendorf__left_nb_approach2 (0073FBA0): calls Scr_HashName ("eilendorf::left_nb_approach2"), the script interface's GScr_GetEntVar, the script interface's Scr_QueueNotify (notify hashes 0xE2A210CF, 0x242DB2C3); sets to 1 the byte +0x8FC of an object it holds (the level object for a notify)
void Bro_eilendorf__left_nb_approach2(X86Context& c) {
    Push(c, c.ecx);  // 0073FBA0 push ecx
    c.eax = c.esp;  // 0073FBA1 lea eax, [esp]
    Push(c, 0x81E418u);  // 0073FBA4 push 0x81E418
    Push(c, c.eax);  // 0073FBA9 push eax
    CallAt(c, 0x0011D890, 0x0073FBAF);  // 0073FBAA call 0x0011D890
    c.eax = R32(c.eax);  // 0073FBAF mov eax, [eax]
    c.ecx = R32(c.esp + 0x10u);  // 0073FBB1 mov ecx, [esp+0x10]
    Push(c, c.eax);  // 0073FBB5 push eax
    Push(c, 0xE2A210CFu);  // 0073FBB6 push 0xE2A210CF
    Push(c, c.ecx);  // 0073FBBB push ecx
    CallAt(c, R32(0x9221C0u), 0x0073FBC2);  // 0073FBBC call [0x009221C0]
    c.edx = R32(0x922030u);  // 0073FBC2 mov edx, [0x00922030]
    W8(c.edx + 0x8FCu, uint8_t(0x1u));  // 0073FBC8 mov byte ptr [edx+0x8FC], 0x01
    c.eax = R32(0x922030u);  // 0073FBCF mov eax, [0x00922030]
    c.ecx = R32(c.eax + 0x4u);  // 0073FBD4 mov ecx, [eax+0x04]
    Push(c, 0x242DB2C3u);  // 0073FBD7 push 0x242DB2C3
    Push(c, c.ecx);  // 0073FBDC push ecx
    CallAt(c, R32(0x9221A4u), 0x0073FBE3);  // 0073FBDD call [0x009221A4]
    c.esp = c.esp + 0x20u;  // 0073FBE3 add esp, 0x20
    return Ret(c);  // 0073FBE6 ret
}

// Bro_eilendorf__right_nb_approach2 (0073FBF0): calls Scr_HashName ("eilendorf::right_nb_approach2"), the script interface's GScr_GetEntVar, the script interface's Scr_QueueNotify (notify hashes 0xE2A210CF, 0x2A68A143); sets to 1 the byte +0x943 of an object it holds (the level object for a notify)
void Bro_eilendorf__right_nb_approach2(X86Context& c) {
    Push(c, c.ecx);  // 0073FBF0 push ecx
    c.eax = c.esp;  // 0073FBF1 lea eax, [esp]
    Push(c, 0x81E438u);  // 0073FBF4 push 0x81E438
    Push(c, c.eax);  // 0073FBF9 push eax
    CallAt(c, 0x0011D890, 0x0073FBFF);  // 0073FBFA call 0x0011D890
    c.eax = R32(c.eax);  // 0073FBFF mov eax, [eax]
    c.ecx = R32(c.esp + 0x10u);  // 0073FC01 mov ecx, [esp+0x10]
    Push(c, c.eax);  // 0073FC05 push eax
    Push(c, 0xE2A210CFu);  // 0073FC06 push 0xE2A210CF
    Push(c, c.ecx);  // 0073FC0B push ecx
    CallAt(c, R32(0x9221C0u), 0x0073FC12);  // 0073FC0C call [0x009221C0]
    c.edx = R32(0x922030u);  // 0073FC12 mov edx, [0x00922030]
    W8(c.edx + 0x943u, uint8_t(0x1u));  // 0073FC18 mov byte ptr [edx+0x943], 0x01
    c.eax = R32(0x922030u);  // 0073FC1F mov eax, [0x00922030]
    c.ecx = R32(c.eax + 0x4u);  // 0073FC24 mov ecx, [eax+0x04]
    Push(c, 0x2A68A143u);  // 0073FC27 push 0x2A68A143
    Push(c, c.ecx);  // 0073FC2C push ecx
    CallAt(c, R32(0x9221A4u), 0x0073FC33);  // 0073FC2D call [0x009221A4]
    c.esp = c.esp + 0x20u;  // 0073FC33 add esp, 0x20
    return Ret(c);  // 0073FC36 ret
}

// BroLvl_eilendorf_RaftPaddlers (00741DE0): calls the script interface's GScr_GetEntArray ("genguyaraftc"), the script interface's GScr_Delete, the script interface's GScr_GetEntArray ("genguybraftc"), the script interface's GScr_Delete, the script interface's GScr_GetEntArray ("genguycraftc"), the script interface's GScr_Delete, the script interface's GScr_GetEntArray ("genguyaraftd"), the script interface's GScr_Delete, the script interface's GScr_GetEntArray ("genguybraftd"), the script interface's GScr_Delete, the script interface's GScr_GetEntArray ("genguycraftd"), the script interface's GScr_Delete, the script interface's GScr_GetEntArray ("paddle_a_raft_b"), the script interface's GScr_Unlink, the script interface's GScr_GetEntArray ("paddle_smith"), the script interface's GScr_Unlink, the script interface's GScr_GetEntArray ("paddle_redshirt_sergeant"), the script interface's GScr_Unlink; in an SEH frame, its script strings released
void BroLvl_eilendorf_RaftPaddlers(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00741DE0 push 0xFFFFFFFF
    Push(c, 0x365AFEu);  // 00741DE2 push 0x365AFE
    c.eax = R32(c.fs_base);  // 00741DE7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00741DED push eax
    W32(c.fs_base, c.esp);  // 00741DEE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00741DF5 sub esp, 0x08
    Push(c, c.esi);  // 00741DF8 push esi
    Push(c, 0x81E548u);  // 00741DF9 push 0x81E548
    c.ecx = c.esp + 0x8u;  // 00741DFE lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00741E07);  // 00741E02 call 0x0011EB50
    Push(c, 0x0u);  // 00741E07 push 0x00
    Push(c, 0x0u);  // 00741E09 push 0x00
    Push(c, 0x0u);  // 00741E0B push 0x00
    c.eax = c.esp + 0x10u;  // 00741E0D lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 00741E11 push 0xD786B4C
    Push(c, c.eax);  // 00741E16 push eax
    W32(c.esp + 0x28u, 0x0u);  // 00741E17 mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x9221C4u), 0x00741E25);  // 00741E1F call [0x009221C4]
    Push(c, c.eax);  // 00741E25 push eax
    CallAt(c, R32(0x922540u), 0x00741E2C);  // 00741E26 call [0x00922540]
    c.esi = c.esi | 0xFFFFFFFFu;  // 00741E2C or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x18u;  // 00741E2F add esp, 0x18
    c.ecx = c.esp + 0x4u;  // 00741E32 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 00741E36 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x00741E3F);  // 00741E3A call 0x0011D640
    Push(c, 0x81E538u);  // 00741E3F push 0x81E538
    c.ecx = c.esp + 0x8u;  // 00741E44 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00741E4D);  // 00741E48 call 0x0011EB50
    Push(c, 0x0u);  // 00741E4D push 0x00
    Push(c, 0x0u);  // 00741E4F push 0x00
    Push(c, 0x0u);  // 00741E51 push 0x00
    c.ecx = c.esp + 0x10u;  // 00741E53 lea ecx, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 00741E57 push 0xD786B4C
    Push(c, c.ecx);  // 00741E5C push ecx
    W32(c.esp + 0x28u, 0x1u);  // 00741E5D mov dword ptr [esp+0x28], 0x01
    CallAt(c, R32(0x9221C4u), 0x00741E6B);  // 00741E65 call [0x009221C4]
    Push(c, c.eax);  // 00741E6B push eax
    CallAt(c, R32(0x922540u), 0x00741E72);  // 00741E6C call [0x00922540]
    c.esp = c.esp + 0x18u;  // 00741E72 add esp, 0x18
    c.ecx = c.esp + 0x4u;  // 00741E75 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 00741E79 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x00741E82);  // 00741E7D call 0x0011D640
    Push(c, 0x81E528u);  // 00741E82 push 0x81E528
    c.ecx = c.esp + 0x8u;  // 00741E87 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00741E90);  // 00741E8B call 0x0011EB50
    Push(c, 0x0u);  // 00741E90 push 0x00
    Push(c, 0x0u);  // 00741E92 push 0x00
    Push(c, 0x0u);  // 00741E94 push 0x00
    c.edx = c.esp + 0x10u;  // 00741E96 lea edx, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 00741E9A push 0xD786B4C
    Push(c, c.edx);  // 00741E9F push edx
    W32(c.esp + 0x28u, 0x2u);  // 00741EA0 mov dword ptr [esp+0x28], 0x02
    CallAt(c, R32(0x9221C4u), 0x00741EAE);  // 00741EA8 call [0x009221C4]
    Push(c, c.eax);  // 00741EAE push eax
    CallAt(c, R32(0x922540u), 0x00741EB5);  // 00741EAF call [0x00922540]
    c.esp = c.esp + 0x18u;  // 00741EB5 add esp, 0x18
    c.ecx = c.esp + 0x4u;  // 00741EB8 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 00741EBC mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x00741EC5);  // 00741EC0 call 0x0011D640
    Push(c, 0x81E504u);  // 00741EC5 push 0x81E504
    c.ecx = c.esp + 0x8u;  // 00741ECA lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00741ED3);  // 00741ECE call 0x0011EB50
    Push(c, 0x0u);  // 00741ED3 push 0x00
    Push(c, 0x0u);  // 00741ED5 push 0x00
    Push(c, 0x0u);  // 00741ED7 push 0x00
    c.eax = c.esp + 0x10u;  // 00741ED9 lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 00741EDD push 0xD786B4C
    Push(c, c.eax);  // 00741EE2 push eax
    W32(c.esp + 0x28u, 0x3u);  // 00741EE3 mov dword ptr [esp+0x28], 0x03
    CallAt(c, R32(0x9221C4u), 0x00741EF1);  // 00741EEB call [0x009221C4]
    Push(c, c.eax);  // 00741EF1 push eax
    CallAt(c, R32(0x922540u), 0x00741EF8);  // 00741EF2 call [0x00922540]
    c.esp = c.esp + 0x18u;  // 00741EF8 add esp, 0x18
    c.ecx = c.esp + 0x4u;  // 00741EFB lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 00741EFF mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x00741F08);  // 00741F03 call 0x0011D640
    Push(c, 0x81E4F4u);  // 00741F08 push 0x81E4F4
    c.ecx = c.esp + 0x8u;  // 00741F0D lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00741F16);  // 00741F11 call 0x0011EB50
    Push(c, 0x0u);  // 00741F16 push 0x00
    W32(c.esp + 0x18u, 0x4u);  // 00741F18 mov dword ptr [esp+0x18], 0x04
    Push(c, 0x0u);  // 00741F20 push 0x00
    Push(c, 0x0u);  // 00741F22 push 0x00
    c.ecx = c.esp + 0x10u;  // 00741F24 lea ecx, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 00741F28 push 0xD786B4C
    Push(c, c.ecx);  // 00741F2D push ecx
    CallAt(c, R32(0x9221C4u), 0x00741F34);  // 00741F2E call [0x009221C4]
    Push(c, c.eax);  // 00741F34 push eax
    CallAt(c, R32(0x922540u), 0x00741F3B);  // 00741F35 call [0x00922540]
    c.esp = c.esp + 0x18u;  // 00741F3B add esp, 0x18
    c.ecx = c.esp + 0x4u;  // 00741F3E lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 00741F42 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x00741F4B);  // 00741F46 call 0x0011D640
    Push(c, 0x81E4E4u);  // 00741F4B push 0x81E4E4
    c.ecx = c.esp + 0x8u;  // 00741F50 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00741F59);  // 00741F54 call 0x0011EB50
    Push(c, 0x0u);  // 00741F59 push 0x00
    Push(c, 0x0u);  // 00741F5B push 0x00
    Push(c, 0x0u);  // 00741F5D push 0x00
    c.edx = c.esp + 0x10u;  // 00741F5F lea edx, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 00741F63 push 0xD786B4C
    Push(c, c.edx);  // 00741F68 push edx
    W32(c.esp + 0x28u, 0x5u);  // 00741F69 mov dword ptr [esp+0x28], 0x05
    CallAt(c, R32(0x9221C4u), 0x00741F77);  // 00741F71 call [0x009221C4]
    Push(c, c.eax);  // 00741F77 push eax
    CallAt(c, R32(0x922540u), 0x00741F7E);  // 00741F78 call [0x00922540]
    c.esp = c.esp + 0x18u;  // 00741F7E add esp, 0x18
    c.ecx = c.esp + 0x4u;  // 00741F81 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 00741F85 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x00741F8E);  // 00741F89 call 0x0011D640
    Push(c, 0x81E4C4u);  // 00741F8E push 0x81E4C4
    c.ecx = c.esp + 0x8u;  // 00741F93 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00741F9C);  // 00741F97 call 0x0011EB50
    Push(c, 0x0u);  // 00741F9C push 0x00
    Push(c, 0x0u);  // 00741F9E push 0x00
    Push(c, 0x0u);  // 00741FA0 push 0x00
    c.eax = c.esp + 0x10u;  // 00741FA2 lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 00741FA6 push 0xD786B4C
    Push(c, c.eax);  // 00741FAB push eax
    W32(c.esp + 0x28u, 0x6u);  // 00741FAC mov dword ptr [esp+0x28], 0x06
    CallAt(c, R32(0x9221C4u), 0x00741FBA);  // 00741FB4 call [0x009221C4]
    Push(c, c.eax);  // 00741FBA push eax
    CallAt(c, R32(0x92250Cu), 0x00741FC1);  // 00741FBB call [0x0092250C]
    c.esp = c.esp + 0x18u;  // 00741FC1 add esp, 0x18
    c.ecx = c.esp + 0x4u;  // 00741FC4 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 00741FC8 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x00741FD1);  // 00741FCC call 0x0011D640
    Push(c, 0x81E498u);  // 00741FD1 push 0x81E498
    c.ecx = c.esp + 0x8u;  // 00741FD6 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00741FDF);  // 00741FDA call 0x0011EB50
    Push(c, 0x0u);  // 00741FDF push 0x00
    Push(c, 0x0u);  // 00741FE1 push 0x00
    Push(c, 0x0u);  // 00741FE3 push 0x00
    c.ecx = c.esp + 0x10u;  // 00741FE5 lea ecx, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 00741FE9 push 0xD786B4C
    Push(c, c.ecx);  // 00741FEE push ecx
    W32(c.esp + 0x28u, 0x7u);  // 00741FEF mov dword ptr [esp+0x28], 0x07
    CallAt(c, R32(0x9221C4u), 0x00741FFD);  // 00741FF7 call [0x009221C4]
    Push(c, c.eax);  // 00741FFD push eax
    CallAt(c, R32(0x92250Cu), 0x00742004);  // 00741FFE call [0x0092250C]
    c.esp = c.esp + 0x18u;  // 00742004 add esp, 0x18
    c.ecx = c.esp + 0x4u;  // 00742007 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 0074200B mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x00742014);  // 0074200F call 0x0011D640
    Push(c, 0x81E4A8u);  // 00742014 push 0x81E4A8
    c.ecx = c.esp + 0xCu;  // 00742019 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00742022);  // 0074201D call 0x0011EB50
    Push(c, 0x0u);  // 00742022 push 0x00
    Push(c, 0x0u);  // 00742024 push 0x00
    Push(c, 0x0u);  // 00742026 push 0x00
    c.edx = c.esp + 0x14u;  // 00742028 lea edx, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 0074202C push 0xD786B4C
    Push(c, c.edx);  // 00742031 push edx
    W32(c.esp + 0x28u, 0x8u);  // 00742032 mov dword ptr [esp+0x28], 0x08
    CallAt(c, R32(0x9221C4u), 0x00742040);  // 0074203A call [0x009221C4]
    Push(c, c.eax);  // 00742040 push eax
    CallAt(c, R32(0x92250Cu), 0x00742047);  // 00742041 call [0x0092250C]
    c.esp = c.esp + 0x18u;  // 00742047 add esp, 0x18
    W32(c.esp + 0x14u, c.esi);  // 0074204A mov [esp+0x14], esi
    c.ecx = c.esp + 0x8u;  // 0074204E lea ecx, [esp+0x08]
    CallAt(c, 0x0011D640, 0x00742057);  // 00742052 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 00742057 mov ecx, [esp+0x0C]
    c.esi = Pop(c);  // 0074205B pop esi
    W32(c.fs_base, c.ecx);  // 0074205C mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 00742063 add esp, 0x14
    return Ret(c);  // 00742066 ret
}

// BroLvl_eilendorf_SetLod2Characters (007421E0): calls the script interface's GScr_SetModel ("c_kellyeur1_lod2"), the script interface's GScr_SetModel ("c_schmiteur2_lod2"), the script interface's GScr_SetModel ("c_1stInffall_Multi_4") (2 times), the script interface's GScr_FindZone ("Eilendorf_LOD0_Characters"), the script interface's GameApi_SetFloat34AndBump; in an SEH frame, its script strings released
void BroLvl_eilendorf_SetLod2Characters(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 007421E0 push 0xFFFFFFFF
    Push(c, 0x365B62u);  // 007421E2 push 0x365B62
    c.eax = R32(c.fs_base);  // 007421E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 007421ED push eax
    W32(c.fs_base, c.esp);  // 007421EE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 007421F5 sub esp, 0x08
    Push(c, c.esi);  // 007421F8 push esi
    Push(c, 0x81EA20u);  // 007421F9 push 0x81EA20
    c.ecx = c.esp + 0x8u;  // 007421FE lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00742207);  // 00742202 call 0x0011EB50
    c.eax = R32(0x922030u);  // 00742207 mov eax, [0x00922030]
    c.eax = R32(c.eax + 0x848u);  // 0074220C mov eax, [eax+0x848]
    Push(c, 0x0u);  // 00742212 push 0x00
    c.ecx = c.esp + 0x8u;  // 00742214 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00742218 push ecx
    Push(c, c.eax);  // 00742219 push eax
    W32(c.esp + 0x20u, 0x0u);  // 0074221A mov dword ptr [esp+0x20], 0x00
    CallAt(c, R32(0x922548u), 0x00742228);  // 00742222 call [0x00922548]
    c.esi = c.esi | 0xFFFFFFFFu;  // 00742228 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0xCu;  // 0074222B add esp, 0x0C
    c.ecx = c.esp + 0x4u;  // 0074222E lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 00742232 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x0074223B);  // 00742236 call 0x0011D640
    Push(c, 0x81EA0Cu);  // 0074223B push 0x81EA0C
    c.ecx = c.esp + 0x8u;  // 00742240 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00742249);  // 00742244 call 0x0011EB50
    c.edx = R32(0x922030u);  // 00742249 mov edx, [0x00922030]
    c.eax = R32(c.edx + 0x908u);  // 0074224F mov eax, [edx+0x908]
    Push(c, 0x0u);  // 00742255 push 0x00
    c.ecx = c.esp + 0x8u;  // 00742257 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0074225B push ecx
    Push(c, c.eax);  // 0074225C push eax
    W32(c.esp + 0x20u, 0x1u);  // 0074225D mov dword ptr [esp+0x20], 0x01
    CallAt(c, R32(0x922548u), 0x0074226B);  // 00742265 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 0074226B add esp, 0x0C
    c.ecx = c.esp + 0x4u;  // 0074226E lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 00742272 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x0074227B);  // 00742276 call 0x0011D640
    Push(c, 0x81E9F4u);  // 0074227B push 0x81E9F4
    c.ecx = c.esp + 0x8u;  // 00742280 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00742289);  // 00742284 call 0x0011EB50
    c.edx = R32(0x922030u);  // 00742289 mov edx, [0x00922030]
    c.eax = R32(c.edx + 0x948u);  // 0074228F mov eax, [edx+0x948]
    Push(c, 0x0u);  // 00742295 push 0x00
    c.ecx = c.esp + 0x8u;  // 00742297 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0074229B push ecx
    Push(c, c.eax);  // 0074229C push eax
    W32(c.esp + 0x20u, 0x2u);  // 0074229D mov dword ptr [esp+0x20], 0x02
    CallAt(c, R32(0x922548u), 0x007422AB);  // 007422A5 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 007422AB add esp, 0x0C
    c.ecx = c.esp + 0x4u;  // 007422AE lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 007422B2 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x007422BB);  // 007422B6 call 0x0011D640
    Push(c, 0x81E9F4u);  // 007422BB push 0x81E9F4
    c.ecx = c.esp + 0x8u;  // 007422C0 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x007422C9);  // 007422C4 call 0x0011EB50
    c.edx = R32(0x922030u);  // 007422C9 mov edx, [0x00922030]
    c.eax = R32(c.edx + 0x964u);  // 007422CF mov eax, [edx+0x964]
    Push(c, 0x0u);  // 007422D5 push 0x00
    c.ecx = c.esp + 0x8u;  // 007422D7 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 007422DB push ecx
    Push(c, c.eax);  // 007422DC push eax
    W32(c.esp + 0x20u, 0x3u);  // 007422DD mov dword ptr [esp+0x20], 0x03
    CallAt(c, R32(0x922548u), 0x007422EB);  // 007422E5 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 007422EB add esp, 0x0C
    c.ecx = c.esp + 0x4u;  // 007422EE lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 007422F2 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x007422FB);  // 007422F6 call 0x0011D640
    Push(c, 0x81E9D8u);  // 007422FB push 0x81E9D8
    c.ecx = c.esp + 0xCu;  // 00742300 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00742309);  // 00742304 call 0x0011EB50
    c.edx = c.esp + 0x8u;  // 00742309 lea edx, [esp+0x08]
    Push(c, c.edx);  // 0074230D push edx
    W32(c.esp + 0x18u, 0x4u);  // 0074230E mov dword ptr [esp+0x18], 0x04
    CallAt(c, R32(0x922494u), 0x0074231C);  // 00742316 call [0x00922494]
    Push(c, 0xBF800000u);  // 0074231C push 0xBF800000
    Push(c, c.eax);  // 00742321 push eax
    CallAt(c, R32(0x9224A4u), 0x00742328);  // 00742322 call [0x009224A4]
    c.esp = c.esp + 0xCu;  // 00742328 add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 0074232B lea ecx, [esp+0x08]
    W32(c.esp + 0x14u, c.esi);  // 0074232F mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x00742338);  // 00742333 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 00742338 mov ecx, [esp+0x0C]
    c.esi = Pop(c);  // 0074233C pop esi
    W32(c.fs_base, c.ecx);  // 0074233D mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 00742344 add esp, 0x14
    return Ret(c);  // 00742347 ret
}

// BroLvl_eiledorf_FadeOutAndDestroyHud (00742EC0): calls the script interface's GScr_HudFadeOverTime, the script interface's GScr_HudDestroy
void BroLvl_eiledorf_FadeOutAndDestroyHud(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 00742EC0 mov eax, [esp+0x08]
    c.ecx = R32(0x922030u);  // 00742EC4 mov ecx, [0x00922030]
    Push(c, c.eax);  // 00742ECA push eax
    c.ecx = c.ecx + 0x2E0u;  // 00742ECB add ecx, 0x2E0
    Push(c, c.ecx);  // 00742ED1 push ecx
    CallAt(c, R32(0x92290Cu), 0x00742ED8);  // 00742ED2 call [0x0092290C]
    c.edx = R32(0x922030u);  // 00742ED8 mov edx, [0x00922030]
    c.edx = c.edx + 0x2E0u;  // 00742EDE add edx, 0x2E0
    Push(c, c.edx);  // 00742EE4 push edx
    CallAt(c, R32(0x92291Cu), 0x00742EEB);  // 00742EE5 call [0x0092291C]
    c.esp = c.esp + 0xCu;  // 00742EEB add esp, 0x0C
    return Ret(c);  // 00742EEE ret
}

// LevelScript_eilendorf_AnimHandle_GetSet (00742FE0): calls BroScr_AnimHandle_GetSet, a tail jump to LevelScript_eilendorf_AnimHandles_eilendorf_drones
void LevelScript_eilendorf_AnimHandle_GetSet(X86Context& c) {
    Push(c, c.ebx);  // 00742FE0 push ebx
    c.ebx = R32(c.esp + 0xCu);  // 00742FE1 mov ebx, [esp+0x0C]
    Push(c, c.ebp);  // 00742FE5 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 00742FE6 mov ebp, [esp+0x0C]
    Push(c, c.esi);  // 00742FEA push esi
    c.esi = R32(c.esp + 0x18u);  // 00742FEB mov esi, [esp+0x18]
    Push(c, c.edi);  // 00742FEF push edi
    c.edi = R32(c.esp + 0x20u);  // 00742FF0 mov edi, [esp+0x20]
    Push(c, c.edi);  // 00742FF4 push edi
    Push(c, c.esi);  // 00742FF5 push esi
    Push(c, c.ebx);  // 00742FF6 push ebx
    Push(c, c.ebp);  // 00742FF7 push ebp
    CallAt(c, 0x00124AB0, 0x00742FFD);  // 00742FF8 call 0x00124AB0
    c.esp = c.esp + 0x10u;  // 00742FFD add esp, 0x10
    if (c.eax != 0) {  // 00743002 jz 0x0074300E
        c.edi = Pop(c);  // 00743004 pop edi
        c.esi = Pop(c);  // 00743005 pop esi
        c.ebp = Pop(c);  // 00743006 pop ebp
        c.eax = 0x1u;  // 00743007 mov eax, 0x01
        c.ebx = Pop(c);  // 0074300C pop ebx
        return Ret(c);  // 0074300D ret
    }
    if (c.ebp != 0x3B8FE918u) {  // 00743014 jz 0x0074302D
        if (c.ebp != 0x6988976Au) goto loc_00743035;  // 0074301C jnz 0x00743035
        c.edx = c.edi;  // 0074301E mov edx, edi
        c.edi = Pop(c);  // 00743020 pop edi
        c.eax = c.esi;  // 00743021 mov eax, esi
        c.esi = Pop(c);  // 00743023 pop esi
        c.ebp = Pop(c);  // 00743024 pop ebp
        c.ecx = c.ebx;  // 00743025 mov ecx, ebx
        c.ebx = Pop(c);  // 00743027 pop ebx
        return Jump(c, 0x00742F20);  // 00743028 jmp 0x00742F20
    }
    if (c.ebx == 0x48873823u) goto loc_0074303C;  // 00743033 jz 0x0074303C
loc_00743035:
    c.edi = Pop(c);  // 00743035 pop edi
    c.esi = Pop(c);  // 00743036 pop esi
    c.ebp = Pop(c);  // 00743037 pop ebp
    c.eax = 0u;  // 00743038 xor eax, eax
    c.ebx = Pop(c);  // 0074303A pop ebx
    return Ret(c);  // 0074303B ret
loc_0074303C:
    if (c.esi != 0) {  // 0074303E jz 0x00743051
        c.eax = R32(0x8CC350u);  // 00743040 mov eax, [0x008CC350]
        c.edi = Pop(c);  // 00743045 pop edi
        W32(c.esi, c.eax);  // 00743046 mov [esi], eax
        c.eax = R32(0x8CC350u);  // 00743048 mov eax, [0x008CC350]
        c.esi = Pop(c);  // 0074304D pop esi
        c.ebp = Pop(c);  // 0074304E pop ebp
        c.ebx = Pop(c);  // 0074304F pop ebx
        return Ret(c);  // 00743050 ret
    }
    W32(0x8CC350u, c.edi);  // 00743051 mov [0x008CC350], edi
    c.eax = c.edi;  // 00743057 mov eax, edi
    c.edi = Pop(c);  // 00743059 pop edi
    c.esi = Pop(c);  // 0074305A pop esi
    c.ebp = Pop(c);  // 0074305B pop ebp
    c.ebx = Pop(c);  // 0074305C pop ebx
    return Ret(c);  // 0074305D ret
}

// LevelScript_eilendorf_AnimHandle_Lookup (00743060): calls BroScr_AnimHandle_Lookup, LevelScript_eilendorf_AnimHandles_eilendorf_drones
void LevelScript_eilendorf_AnimHandle_Lookup(X86Context& c) {
    Push(c, c.ecx);  // 00743060 push ecx
    Push(c, c.esi);  // 00743061 push esi
    c.esi = R32(c.esp + 0x10u);  // 00743062 mov esi, [esp+0x10]
    Push(c, c.edi);  // 00743066 push edi
    c.edi = R32(c.esp + 0x10u);  // 00743067 mov edi, [esp+0x10]
    Push(c, c.esi);  // 0074306B push esi
    Push(c, c.edi);  // 0074306C push edi
    CallAt(c, 0x00124BE0, 0x00743072);  // 0074306D call 0x00124BE0
    c.esp = c.esp + 0x8u;  // 00743072 add esp, 0x08
    if (c.eax == 0) {  // 00743077 jnz 0x007430B2
        if (c.edi != 0x3B8FE918u) {  // 0074307F jz 0x0074309E
            if (c.edi != 0x6988976Au) {  // 00743087 jz 0x0074308D
                c.edi = Pop(c);  // 00743089 pop edi
                c.esi = Pop(c);  // 0074308A pop esi
                c.ecx = Pop(c);  // 0074308B pop ecx
                return Ret(c);  // 0074308C ret
            }
            c.edx = 0u;  // 0074308D xor edx, edx
            c.eax = c.esp + 0x8u;  // 0074308F lea eax, [esp+0x08]
            c.ecx = c.esi;  // 00743093 mov ecx, esi
            CallAt(c, 0x00742F20, 0x0074309A);  // 00743095 call 0x00742F20
            c.edi = Pop(c);  // 0074309A pop edi
            c.esi = Pop(c);  // 0074309B pop esi
            c.ecx = Pop(c);  // 0074309C pop ecx
            return Ret(c);  // 0074309D ret
        }
        c.ecx = R32(0x8CC350u);  // 0074309E mov ecx, [0x008CC350]
        c.eax = 0u;  // 007430A4 xor eax, eax
        SetLow8(c.eax, (c.esi != 0x48873823u) ? 1u : 0u);  // 007430AC setnz al
        c.eax = c.eax - 1u;  // 007430AF dec eax
        c.eax = c.eax & c.ecx;  // 007430B0 and eax, ecx
    }
    c.edi = Pop(c);  // 007430B2 pop edi
    c.esi = Pop(c);  // 007430B3 pop esi
    c.ecx = Pop(c);  // 007430B4 pop ecx
    return Ret(c);  // 007430B5 ret
}

// LevelScript_eilendorf_AnimHandle_SetIndex (007430C0): calls BroScr_AnimHandle_GetSet
void LevelScript_eilendorf_AnimHandle_SetIndex(X86Context& c) {
    Push(c, c.ebx);  // 007430C0 push ebx
    c.ebx = R32(c.esp + 0x14u);  // 007430C1 mov ebx, [esp+0x14]
    Push(c, c.esi);  // 007430C5 push esi
    c.esi = R32(c.esp + 0x10u);  // 007430C6 mov esi, [esp+0x10]
    Push(c, c.edi);  // 007430CA push edi
    c.edi = R32(c.esp + 0x18u);  // 007430CB mov edi, [esp+0x18]
    c.esi = c.esi << 16u;  // 007430CF shl esi, 0x10
    c.esi = c.esi + c.ebx;  // 007430D2 add esi, ebx
    c.ebx = R32(c.esp + 0x10u);  // 007430D4 mov ebx, [esp+0x10]
    Push(c, c.esi);  // 007430D8 push esi
    Push(c, 0x0u);  // 007430D9 push 0x00
    Push(c, c.edi);  // 007430DB push edi
    Push(c, c.ebx);  // 007430DC push ebx
    CallAt(c, 0x00124AB0, 0x007430E2);  // 007430DD call 0x00124AB0
    c.esp = c.esp + 0x10u;  // 007430E2 add esp, 0x10
    if (c.eax != 0) goto loc_00743163;  // 007430E7 jnz 0x00743163
    if (c.ebx != 0x3B8FE918u) {  // 007430EF jz 0x00743155
        if (c.ebx != 0x6988976Au) goto loc_00743163;  // 007430F7 jnz 0x00743163
        if (c.edi <= 0x669AC74Au) {  // 007430FF jnbe 0x00743131
            if (c.edi != 0x669AC74Au) {  // 00743101 jz 0x00743127
                if (c.edi != 0x38B194u) {  // 00743109 jz 0x0074311D
                    if (c.edi != 0x497F4344u) goto loc_00743163;  // 00743111 jnz 0x00743163
                    c.edi = Pop(c);  // 00743113 pop edi
                    W32(0x8CC35Cu, c.esi);  // 00743114 mov [0x008CC35C], esi
                    c.esi = Pop(c);  // 0074311A pop esi
                    c.ebx = Pop(c);  // 0074311B pop ebx
                    return Ret(c);  // 0074311C ret
                }
                c.edi = Pop(c);  // 0074311D pop edi
                W32(0x8CC38Cu, c.esi);  // 0074311E mov [0x008CC38C], esi
                c.esi = Pop(c);  // 00743124 pop esi
                c.ebx = Pop(c);  // 00743125 pop ebx
                return Ret(c);  // 00743126 ret
            }
            c.edi = Pop(c);  // 00743127 pop edi
            W32(0x8CC380u, c.esi);  // 00743128 mov [0x008CC380], esi
            c.esi = Pop(c);  // 0074312E pop esi
            c.ebx = Pop(c);  // 0074312F pop ebx
            return Ret(c);  // 00743130 ret
        }
        if (c.edi != 0xB78DA9E2u) {  // 00743137 jz 0x0074314B
            if (c.edi != 0xE34B069Fu) goto loc_00743163;  // 0074313F jnz 0x00743163
            c.edi = Pop(c);  // 00743141 pop edi
            W32(0x8CC374u, c.esi);  // 00743142 mov [0x008CC374], esi
            c.esi = Pop(c);  // 00743148 pop esi
            c.ebx = Pop(c);  // 00743149 pop ebx
            return Ret(c);  // 0074314A ret
        }
        c.edi = Pop(c);  // 0074314B pop edi
        W32(0x8CC368u, c.esi);  // 0074314C mov [0x008CC368], esi
        c.esi = Pop(c);  // 00743152 pop esi
        c.ebx = Pop(c);  // 00743153 pop ebx
        return Ret(c);  // 00743154 ret
    }
    if (c.edi != 0x48873823u) goto loc_00743163;  // 0074315B jnz 0x00743163
    W32(0x8CC350u, c.esi);  // 0074315D mov [0x008CC350], esi
loc_00743163:
    c.edi = Pop(c);  // 00743163 pop edi
    c.esi = Pop(c);  // 00743164 pop esi
    c.ebx = Pop(c);  // 00743165 pop ebx
    return Ret(c);  // 00743166 ret
}

// Scr_StartThread_ent_i_ent_hash_EILEDORF (007431C0): calls the script interface's Scr_SetStringByName ("active"), the script interface's GScr_ObjectiveCurrent, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; in an SEH frame, its script strings released
void Scr_StartThread_ent_i_ent_hash_EILEDORF(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 007431C0 push 0xFFFFFFFF
    Push(c, 0x365C68u);  // 007431C2 push 0x365C68
    c.eax = R32(c.fs_base);  // 007431C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 007431CD push eax
    W32(c.fs_base, c.esp);  // 007431CE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 007431D5 push ecx
    Push(c, c.esi);  // 007431D6 push esi
    Push(c, c.edi);  // 007431D7 push edi
    Push(c, 0x83AECCu);  // 007431D8 push 0x83AECC
    c.ecx = c.esp + 0xCu;  // 007431DD lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x007431E6);  // 007431E1 call 0x0011EB50
    Push(c, 0x5C578BA7u);  // 007431E6 push 0x5C578BA7
    c.eax = c.esp + 0xCu;  // 007431EB lea eax, [esp+0x0C]
    Push(c, c.eax);  // 007431EF push eax
    Push(c, 0x1u);  // 007431F0 push 0x01
    W32(c.esp + 0x20u, 0x0u);  // 007431F2 mov dword ptr [esp+0x20], 0x00
    CallAt(c, R32(0x9222B0u), 0x00743200);  // 007431FA call [0x009222B0]
    c.esp = c.esp + 0xCu;  // 00743200 add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 00743203 lea ecx, [esp+0x08]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 00743207 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00743214);  // 0074320F call 0x0011D640
    Push(c, 0x1u);  // 00743214 push 0x01
    CallAt(c, R32(0x9222D0u), 0x0074321C);  // 00743216 call [0x009222D0]
    c.ecx = R32(0x922030u);  // 0074321C mov ecx, [0x00922030]
    c.esp = c.esp + 0x4u;  // 00743222 add esp, 0x04
    if (c.ecx != 0) {  // 00743227 jz 0x0074322E
        c.eax = c.ecx + 0x4u;  // 00743229 lea eax, [ecx+0x04]
        goto loc_00743230;  // 0074322C jmp 0x00743230
    }
    c.eax = 0u;  // 0074322E xor eax, eax
loc_00743230:
    c.esi = R32(c.eax);  // 00743230 mov esi, [eax]
    Push(c, 0x18u);  // 00743232 push 0x18
    c.edi = c.ecx + 0x848u;  // 00743234 lea edi, [ecx+0x848]
    CallAt(c, R32(0x922928u), 0x00743240);  // 0074323A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00743240 add esp, 0x04
    if (c.eax != 0) {  // 00743245 jz 0x0074326C
        W32(c.eax, 0x81DE00u);  // 00743247 mov dword ptr [eax], 0x81DE00
        W32(c.eax + 0x4u, 0x73E2F0u);  // 0074324D mov dword ptr [eax+0x04], 0x73E2F0
        W32(c.eax + 0x8u, c.esi);  // 00743254 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x1u);  // 00743257 mov dword ptr [eax+0x0C], 0x01
        c.ecx = R32(c.edi);  // 0074325E mov ecx, [edi]
        W32(c.eax + 0x10u, c.ecx);  // 00743260 mov [eax+0x10], ecx
        W32(c.eax + 0x14u, 0x4BEBE305u);  // 00743263 mov dword ptr [eax+0x14], 0x4BEBE305
        goto loc_0074326E;  // 0074326A jmp 0x0074326E
    }
    c.eax = 0u;  // 0074326C xor eax, eax
loc_0074326E:
    Push(c, 0x0u);  // 0074326E push 0x00
    Push(c, c.eax);  // 00743270 push eax
    Push(c, c.esi);  // 00743271 push esi
    Push(c, 0x0u);  // 00743272 push 0x00
    Push(c, 0x0u);  // 00743274 push 0x00
    Push(c, 0x0u);  // 00743276 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0074327E);  // 00743278 call [0x0092216C]
    c.ecx = R32(c.esp + 0x24u);  // 0074327E mov ecx, [esp+0x24]
    c.esp = c.esp + 0x18u;  // 00743282 add esp, 0x18
    c.edi = Pop(c);  // 00743285 pop edi
    W32(c.fs_base, c.ecx);  // 00743286 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0074328D pop esi
    c.esp = c.esp + 0x10u;  // 0074328E add esp, 0x10
    return Ret(c);  // 00743291 ret
}

// BroLvl_eiledorf_StartEntEntThread (007432A0): calls Scr_StartThread_ent_ent_PROLOGUE
void BroLvl_eiledorf_StartEntEntThread(X86Context& c) {
    c.eax = R32(0x922030u);  // 007432A0 mov eax, [0x00922030]
    if (c.eax != 0) {  // 007432A7 jz 0x007432AE
        c.eax = c.eax + 0x4u;  // 007432A9 add eax, 0x04
        goto loc_007432B0;  // 007432AC jmp 0x007432B0
    }
    c.eax = 0u;  // 007432AE xor eax, eax
loc_007432B0:
    c.edx = R32(c.eax);  // 007432B0 mov edx, [eax]
    c.ecx = c.esp + 0x8u;  // 007432B2 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 007432B6 push ecx
    Push(c, c.ecx);  // 007432B7 push ecx
    c.ecx = c.esp;  // 007432B8 mov ecx, esp
    Push(c, 0x73E1E0u);  // 007432BA push 0x73E1E0
    Push(c, 0x0u);  // 007432BF push 0x00
    Push(c, 0x0u);  // 007432C1 push 0x00
    Push(c, 0x0u);  // 007432C3 push 0x00
    Push(c, 0x0u);  // 007432C5 push 0x00
    W32(c.ecx, c.edx);  // 007432C7 mov [ecx], edx
    CallAt(c, 0x0045A6D0, 0x007432CE);  // 007432C9 call 0x0045A6D0
    c.esp = c.esp + 0x1Cu;  // 007432CE add esp, 0x1C
    return Ret(c);  // 007432D1 ret
}

// BroLvl_eiledorf_StartFv1TriggerThreads (00743AF0): calls Scr_StartThreadFunctor1 (2 times); threads of BroLvl_eilendorf_SetupFv1Triggers, BroLvl_eilendorf_SetupFv3Triggers
void BroLvl_eiledorf_StartFv1TriggerThreads(X86Context& c) {
    c.ecx = R32(0x922030u);  // 00743AF0 mov ecx, [0x00922030]
    SetLow8(c.eax, 0x1u);  // 00743AF6 mov al, 0x01
    W8(c.ecx + 0x93Du, uint8_t((c.eax & 0xFF)));  // 00743AF8 mov byte ptr [ecx+0x93D], al
    c.edx = R32(0x922030u);  // 00743AFE mov edx, [0x00922030]
    W8(c.edx + 0x9A0u, uint8_t((c.eax & 0xFF)));  // 00743B04 mov byte ptr [edx+0x9A0], al
    c.ecx = R32(0x922030u);  // 00743B0A mov ecx, [0x00922030]
    Push(c, c.ecx);  // 00743B10 push ecx
    W8(c.ecx + 0x89Cu, uint8_t((c.eax & 0xFF)));  // 00743B11 mov byte ptr [ecx+0x89C], al
    c.edx = R32(0x922030u);  // 00743B17 mov edx, [0x00922030]
    c.ecx = R32(c.edx + 0x4u);  // 00743B1D mov ecx, [edx+0x04]
    c.eax = c.esp;  // 00743B20 mov eax, esp
    Push(c, 0x740BC0u);  // 00743B22 push 0x740BC0
    Push(c, 0x0u);  // 00743B27 push 0x00
    Push(c, 0x0u);  // 00743B29 push 0x00
    Push(c, 0x0u);  // 00743B2B push 0x00
    Push(c, 0x0u);  // 00743B2D push 0x00
    W32(c.eax, c.ecx);  // 00743B2F mov [eax], ecx
    CallAt(c, 0x0011A910, 0x00743B36);  // 00743B31 call 0x0011A910
    c.eax = R32(0x922030u);  // 00743B36 mov eax, [0x00922030]
    c.esp = c.esp + 0x18u;  // 00743B3B add esp, 0x18
    if (c.eax != 0) {  // 00743B40 jz 0x00743B47
        c.eax = c.eax + 0x4u;  // 00743B42 add eax, 0x04
        goto loc_00743B49;  // 00743B45 jmp 0x00743B49
    }
    c.eax = 0u;  // 00743B47 xor eax, eax
loc_00743B49:
    c.edx = R32(c.eax);  // 00743B49 mov edx, [eax]
    Push(c, c.ecx);  // 00743B4B push ecx
    c.ecx = c.esp;  // 00743B4C mov ecx, esp
    Push(c, 0x740DE0u);  // 00743B4E push 0x740DE0
    Push(c, 0x0u);  // 00743B53 push 0x00
    Push(c, 0x0u);  // 00743B55 push 0x00
    Push(c, 0x0u);  // 00743B57 push 0x00
    Push(c, 0x0u);  // 00743B59 push 0x00
    W32(c.ecx, c.edx);  // 00743B5B mov [ecx], edx
    CallAt(c, 0x0011A910, 0x00743B62);  // 00743B5D call 0x0011A910
    c.esp = c.esp + 0x18u;  // 00743B62 add esp, 0x18
    return Ret(c);  // 00743B65 ret
}

// BroLvl_eilendorf_SmokeFire (007455B0): calls Scr_GetEntArray ("smoke"), DynArray_Resize ("smk_thick_plume_lg_black_a"), the script interface's GScr_PlaySound, Scr_GetEntArray ("fire"), DynArray_Resize ("fire_fuel_plume_lg_a"), the script interface's GScr_PlaySound, Scr_Free (2 times); sets to 1 the byte +0x3C of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_eilendorf_SmokeFire(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 007455B0 push 0xFFFFFFFF
    Push(c, 0x365F8Cu);  // 007455B2 push 0x365F8C
    c.eax = R32(c.fs_base);  // 007455B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 007455BD push eax
    W32(c.fs_base, c.esp);  // 007455BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 007455C5 sub esp, 0x1C
    Push(c, c.ebx);  // 007455C8 push ebx
    c.ebx = 0u;  // 007455C9 xor ebx, ebx
    Push(c, c.esi);  // 007455CB push esi
    W32(c.esp + 0x18u, c.ebx);  // 007455CC mov [esp+0x18], ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 007455D0 mov [esp+0x1C], ebx
    W32(c.esp + 0x20u, c.ebx);  // 007455D4 mov [esp+0x20], ebx
    Push(c, 0x8367B4u);  // 007455D8 push 0x8367B4
    c.ecx = c.esp + 0xCu;  // 007455DD lea ecx, [esp+0x0C]
    W32(c.esp + 0x30u, c.ebx);  // 007455E1 mov [esp+0x30], ebx
    CallAt(c, 0x0011EB50, 0x007455EA);  // 007455E5 call 0x0011EB50
    Push(c, c.ebx);  // 007455EA push ebx
    c.ecx = c.esp + 0x1Cu;  // 007455EB lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 007455EF push ecx
    c.eax = 0xD786B4Cu;  // 007455F0 mov eax, 0xD786B4C
    Push(c, c.eax);  // 007455F5 push eax
    c.edx = c.esp + 0x14u;  // 007455F6 lea edx, [esp+0x14]
    Push(c, c.edx);  // 007455FA push edx
    W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 007455FB mov byte ptr [esp+0x3C], 0x01
    CallAt(c, 0x0011F5D0, 0x00745605);  // 00745600 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00745605 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 00745608 lea ecx, [esp+0x08]
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 0074560C mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x00745615);  // 00745610 call 0x0011D640
    c.edx = R32(c.esp + 0x20u);  // 00745615 mov edx, [esp+0x20]
    c.eax = 0u;  // 00745619 xor eax, eax
    c.esi = 0u;  // 0074561B xor esi, esi
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.ebx)) ? 1u : 0u);  // 0074561F setnle al
    if (c.eax == c.ebx) goto loc_0074569B;  // 00745624 jz 0x0074569B
    goto loc_00745630;  // 00745626 jmp 0x00745630
loc_00745630:
    Push(c, 0x81EBDCu);  // 00745630 push 0x81EBDC
    c.ecx = c.esp + 0xCu;  // 00745635 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0074563E);  // 00745639 call 0x0011EB50
    ua = c.esi; ub = R32(c.esp + 0x20u);
    W8(c.esp + 0x2Cu, uint8_t(0x2u));  // 00745642 mov byte ptr [esp+0x2C], 0x02
    if (ua < ub) {  // 00745647 jnb 0x00745652
        c.eax = R32(c.esp + 0x18u);  // 00745649 mov eax, [esp+0x18]
        c.eax = c.eax + c.esi * 4;  // 0074564D lea eax, [eax+esi*4]
        goto loc_0074566A;  // 00745650 jmp 0x0074566A
    }
    c.eax = c.esi + 0x1u;  // 00745652 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 00745655 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 00745658 push ecx
    Push(c, c.eax);  // 00745659 push eax
    c.ecx = c.esp + 0x20u;  // 0074565A lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x00745663);  // 0074565E call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 00745663 mov edx, [esp+0x18]
    c.eax = c.edx + c.esi * 4;  // 00745667 lea eax, [edx+esi*4]
loc_0074566A:
    c.eax = R32(c.eax);  // 0074566A mov eax, [eax]
    Push(c, c.ebx);  // 0074566C push ebx
    Push(c, c.ebx);  // 0074566D push ebx
    Push(c, c.ebx);  // 0074566E push ebx
    c.ecx = c.esp + 0x14u;  // 0074566F lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00745673 push ecx
    Push(c, c.eax);  // 00745674 push eax
    CallAt(c, R32(0x9221DCu), 0x0074567B);  // 00745675 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0074567B add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 0074567E lea ecx, [esp+0x08]
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 00745682 mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x0074568B);  // 00745686 call 0x0011D640
    c.edx = R32(c.esp + 0x20u);  // 0074568B mov edx, [esp+0x20]
    c.esi = c.esi + 1u;  // 0074568F inc esi
    c.eax = 0u;  // 00745690 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edx)) ? 1u : 0u);  // 00745694 setl al
    if (c.eax != c.ebx) goto loc_00745630;  // 00745699 jnz 0x00745630
loc_0074569B:
    W32(c.esp + 0xCu, c.ebx);  // 0074569B mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 0074569F mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 007456A3 mov [esp+0x14], ebx
    Push(c, 0x82C09Cu);  // 007456A7 push 0x82C09C
    c.ecx = c.esp + 0xCu;  // 007456AC lea ecx, [esp+0x0C]
    W8(c.esp + 0x30u, uint8_t(0x3u));  // 007456B0 mov byte ptr [esp+0x30], 0x03
    CallAt(c, 0x0011EB50, 0x007456BA);  // 007456B5 call 0x0011EB50
    Push(c, c.ebx);  // 007456BA push ebx
    c.edx = c.esp + 0x10u;  // 007456BB lea edx, [esp+0x10]
    Push(c, c.edx);  // 007456BF push edx
    c.eax = 0xD786B4Cu;  // 007456C0 mov eax, 0xD786B4C
    Push(c, c.eax);  // 007456C5 push eax
    c.eax = c.esp + 0x14u;  // 007456C6 lea eax, [esp+0x14]
    Push(c, c.eax);  // 007456CA push eax
    W8(c.esp + 0x3Cu, uint8_t(0x4u));  // 007456CB mov byte ptr [esp+0x3C], 0x04
    CallAt(c, 0x0011F5D0, 0x007456D5);  // 007456D0 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 007456D5 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 007456D8 lea ecx, [esp+0x08]
    W8(c.esp + 0x2Cu, uint8_t(0x3u));  // 007456DC mov byte ptr [esp+0x2C], 0x03
    CallAt(c, 0x0011D640, 0x007456E6);  // 007456E1 call 0x0011D640
    c.edx = R32(c.esp + 0x14u);  // 007456E6 mov edx, [esp+0x14]
    c.eax = 0u;  // 007456EA xor eax, eax
    c.esi = 0u;  // 007456EC xor esi, esi
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.ebx)) ? 1u : 0u);  // 007456F0 setnle al
    if (c.eax == c.ebx) goto loc_0074576C;  // 007456F5 jz 0x0074576C
    goto loc_00745700;  // 007456F7 jmp 0x00745700
loc_00745700:
    Push(c, 0x8136ACu);  // 00745700 push 0x8136AC
    c.ecx = c.esp + 0xCu;  // 00745705 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0074570E);  // 00745709 call 0x0011EB50
    ua = c.esi; ub = R32(c.esp + 0x14u);
    W8(c.esp + 0x2Cu, uint8_t(0x5u));  // 00745712 mov byte ptr [esp+0x2C], 0x05
    if (ua < ub) {  // 00745717 jnb 0x00745722
        c.ecx = R32(c.esp + 0xCu);  // 00745719 mov ecx, [esp+0x0C]
        c.eax = c.ecx + c.esi * 4;  // 0074571D lea eax, [ecx+esi*4]
        goto loc_0074573A;  // 00745720 jmp 0x0074573A
    }
    c.eax = c.esi + 0x1u;  // 00745722 lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 00745725 lea edx, [eax+0x03]
    Push(c, c.edx);  // 00745728 push edx
    Push(c, c.eax);  // 00745729 push eax
    c.ecx = c.esp + 0x14u;  // 0074572A lea ecx, [esp+0x14]
    CallAt(c, 0x00015A90, 0x00745733);  // 0074572E call 0x00015A90
    c.eax = R32(c.esp + 0xCu);  // 00745733 mov eax, [esp+0x0C]
    c.eax = c.eax + c.esi * 4;  // 00745737 lea eax, [eax+esi*4]
loc_0074573A:
    c.eax = R32(c.eax);  // 0074573A mov eax, [eax]
    Push(c, c.ebx);  // 0074573C push ebx
    Push(c, c.ebx);  // 0074573D push ebx
    Push(c, c.ebx);  // 0074573E push ebx
    c.ecx = c.esp + 0x14u;  // 0074573F lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00745743 push ecx
    Push(c, c.eax);  // 00745744 push eax
    CallAt(c, R32(0x9221DCu), 0x0074574B);  // 00745745 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0074574B add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 0074574E lea ecx, [esp+0x08]
    W8(c.esp + 0x2Cu, uint8_t(0x3u));  // 00745752 mov byte ptr [esp+0x2C], 0x03
    CallAt(c, 0x0011D640, 0x0074575C);  // 00745757 call 0x0011D640
    c.edx = R32(c.esp + 0x14u);  // 0074575C mov edx, [esp+0x14]
    c.esi = c.esi + 1u;  // 00745760 inc esi
    c.eax = 0u;  // 00745761 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edx)) ? 1u : 0u);  // 00745765 setl al
    if (c.eax != c.ebx) goto loc_00745700;  // 0074576A jnz 0x00745700
loc_0074576C:
    c.eax = R32(c.esp + 0xCu);  // 0074576C mov eax, [esp+0x0C]
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 00745772 mov byte ptr [esp+0x2C], bl
    if (ua != ub) {  // 00745776 jz 0x00745781
        Push(c, c.eax);  // 00745778 push eax
        CallAt(c, 0x002F5E10, 0x0074577E);  // 00745779 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0074577E add esp, 0x04
    }
    c.eax = R32(c.esp + 0x18u);  // 00745781 mov eax, [esp+0x18]
    c.esi = Pop(c);  // 00745785 pop esi
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 00745788 mov dword ptr [esp+0x28], 0xFFFFFFFF
    c.ebx = Pop(c);  // 00745790 pop ebx
    if (ua != ub) {  // 00745791 jz 0x0074579C
        Push(c, c.eax);  // 00745793 push eax
        CallAt(c, 0x002F5E10, 0x00745799);  // 00745794 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00745799 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x1Cu);  // 0074579C mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 007457A0 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 007457A7 add esp, 0x28
    return Ret(c);  // 007457AA ret
}

// BroLvl_eiledorf_SmokePlumeLoop (00745628): calls DynArray_Resize ("smk_thick_plume_lg_black_a"), the script interface's GScr_PlaySound, Scr_GetEntArray ("fire"), DynArray_Resize ("fire_fuel_plume_lg_a"), the script interface's GScr_PlaySound, Scr_Free (2 times); in an SEH frame, its script strings released
void BroLvl_eiledorf_SmokePlumeLoop(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp;  // 00745628 lea esp, [esp]
loc_00745630:
    Push(c, 0x81EBDCu);  // 00745630 push 0x81EBDC
    c.ecx = c.esp + 0xCu;  // 00745635 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0074563E);  // 00745639 call 0x0011EB50
    ua = c.esi; ub = R32(c.esp + 0x20u);
    W8(c.esp + 0x2Cu, uint8_t(0x2u));  // 00745642 mov byte ptr [esp+0x2C], 0x02
    if (ua < ub) {  // 00745647 jnb 0x00745652
        c.eax = R32(c.esp + 0x18u);  // 00745649 mov eax, [esp+0x18]
        c.eax = c.eax + c.esi * 4;  // 0074564D lea eax, [eax+esi*4]
        goto loc_0074566A;  // 00745650 jmp 0x0074566A
    }
    c.eax = c.esi + 0x1u;  // 00745652 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 00745655 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 00745658 push ecx
    Push(c, c.eax);  // 00745659 push eax
    c.ecx = c.esp + 0x20u;  // 0074565A lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x00745663);  // 0074565E call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 00745663 mov edx, [esp+0x18]
    c.eax = c.edx + c.esi * 4;  // 00745667 lea eax, [edx+esi*4]
loc_0074566A:
    c.eax = R32(c.eax);  // 0074566A mov eax, [eax]
    Push(c, c.ebx);  // 0074566C push ebx
    Push(c, c.ebx);  // 0074566D push ebx
    Push(c, c.ebx);  // 0074566E push ebx
    c.ecx = c.esp + 0x14u;  // 0074566F lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00745673 push ecx
    Push(c, c.eax);  // 00745674 push eax
    CallAt(c, R32(0x9221DCu), 0x0074567B);  // 00745675 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0074567B add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 0074567E lea ecx, [esp+0x08]
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 00745682 mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x0074568B);  // 00745686 call 0x0011D640
    c.edx = R32(c.esp + 0x20u);  // 0074568B mov edx, [esp+0x20]
    c.esi = c.esi + 1u;  // 0074568F inc esi
    c.eax = 0u;  // 00745690 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edx)) ? 1u : 0u);  // 00745694 setl al
    if (c.eax != c.ebx) goto loc_00745630;  // 00745699 jnz 0x00745630
    W32(c.esp + 0xCu, c.ebx);  // 0074569B mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 0074569F mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 007456A3 mov [esp+0x14], ebx
    Push(c, 0x82C09Cu);  // 007456A7 push 0x82C09C
    c.ecx = c.esp + 0xCu;  // 007456AC lea ecx, [esp+0x0C]
    W8(c.esp + 0x30u, uint8_t(0x3u));  // 007456B0 mov byte ptr [esp+0x30], 0x03
    CallAt(c, 0x0011EB50, 0x007456BA);  // 007456B5 call 0x0011EB50
    Push(c, c.ebx);  // 007456BA push ebx
    c.edx = c.esp + 0x10u;  // 007456BB lea edx, [esp+0x10]
    Push(c, c.edx);  // 007456BF push edx
    c.eax = 0xD786B4Cu;  // 007456C0 mov eax, 0xD786B4C
    Push(c, c.eax);  // 007456C5 push eax
    c.eax = c.esp + 0x14u;  // 007456C6 lea eax, [esp+0x14]
    Push(c, c.eax);  // 007456CA push eax
    W8(c.esp + 0x3Cu, uint8_t(0x4u));  // 007456CB mov byte ptr [esp+0x3C], 0x04
    CallAt(c, 0x0011F5D0, 0x007456D5);  // 007456D0 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 007456D5 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 007456D8 lea ecx, [esp+0x08]
    W8(c.esp + 0x2Cu, uint8_t(0x3u));  // 007456DC mov byte ptr [esp+0x2C], 0x03
    CallAt(c, 0x0011D640, 0x007456E6);  // 007456E1 call 0x0011D640
    c.edx = R32(c.esp + 0x14u);  // 007456E6 mov edx, [esp+0x14]
    c.eax = 0u;  // 007456EA xor eax, eax
    c.esi = 0u;  // 007456EC xor esi, esi
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.ebx)) ? 1u : 0u);  // 007456F0 setnle al
    if (c.eax == c.ebx) goto loc_0074576C;  // 007456F5 jz 0x0074576C
    goto loc_00745700;  // 007456F7 jmp 0x00745700
loc_00745700:
    Push(c, 0x8136ACu);  // 00745700 push 0x8136AC
    c.ecx = c.esp + 0xCu;  // 00745705 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0074570E);  // 00745709 call 0x0011EB50
    ua = c.esi; ub = R32(c.esp + 0x14u);
    W8(c.esp + 0x2Cu, uint8_t(0x5u));  // 00745712 mov byte ptr [esp+0x2C], 0x05
    if (ua < ub) {  // 00745717 jnb 0x00745722
        c.ecx = R32(c.esp + 0xCu);  // 00745719 mov ecx, [esp+0x0C]
        c.eax = c.ecx + c.esi * 4;  // 0074571D lea eax, [ecx+esi*4]
        goto loc_0074573A;  // 00745720 jmp 0x0074573A
    }
    c.eax = c.esi + 0x1u;  // 00745722 lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 00745725 lea edx, [eax+0x03]
    Push(c, c.edx);  // 00745728 push edx
    Push(c, c.eax);  // 00745729 push eax
    c.ecx = c.esp + 0x14u;  // 0074572A lea ecx, [esp+0x14]
    CallAt(c, 0x00015A90, 0x00745733);  // 0074572E call 0x00015A90
    c.eax = R32(c.esp + 0xCu);  // 00745733 mov eax, [esp+0x0C]
    c.eax = c.eax + c.esi * 4;  // 00745737 lea eax, [eax+esi*4]
loc_0074573A:
    c.eax = R32(c.eax);  // 0074573A mov eax, [eax]
    Push(c, c.ebx);  // 0074573C push ebx
    Push(c, c.ebx);  // 0074573D push ebx
    Push(c, c.ebx);  // 0074573E push ebx
    c.ecx = c.esp + 0x14u;  // 0074573F lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00745743 push ecx
    Push(c, c.eax);  // 00745744 push eax
    CallAt(c, R32(0x9221DCu), 0x0074574B);  // 00745745 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0074574B add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 0074574E lea ecx, [esp+0x08]
    W8(c.esp + 0x2Cu, uint8_t(0x3u));  // 00745752 mov byte ptr [esp+0x2C], 0x03
    CallAt(c, 0x0011D640, 0x0074575C);  // 00745757 call 0x0011D640
    c.edx = R32(c.esp + 0x14u);  // 0074575C mov edx, [esp+0x14]
    c.esi = c.esi + 1u;  // 00745760 inc esi
    c.eax = 0u;  // 00745761 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edx)) ? 1u : 0u);  // 00745765 setl al
    if (c.eax != c.ebx) goto loc_00745700;  // 0074576A jnz 0x00745700
loc_0074576C:
    c.eax = R32(c.esp + 0xCu);  // 0074576C mov eax, [esp+0x0C]
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 00745772 mov byte ptr [esp+0x2C], bl
    if (ua != ub) {  // 00745776 jz 0x00745781
        Push(c, c.eax);  // 00745778 push eax
        CallAt(c, 0x002F5E10, 0x0074577E);  // 00745779 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0074577E add esp, 0x04
    }
    c.eax = R32(c.esp + 0x18u);  // 00745781 mov eax, [esp+0x18]
    c.esi = Pop(c);  // 00745785 pop esi
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 00745788 mov dword ptr [esp+0x28], 0xFFFFFFFF
    c.ebx = Pop(c);  // 00745790 pop ebx
    if (ua != ub) {  // 00745791 jz 0x0074579C
        Push(c, c.eax);  // 00745793 push eax
        CallAt(c, 0x002F5E10, 0x00745799);  // 00745794 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00745799 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x1Cu);  // 0074579C mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 007457A0 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 007457A7 add esp, 0x28
    return Ret(c);  // 007457AA ret
}

// BroLvl_eiledorf_FirePlumeLoop (007456F9): calls DynArray_Resize ("fire_fuel_plume_lg_a"), the script interface's GScr_PlaySound, Scr_Free (2 times); in an SEH frame, its script strings released
void BroLvl_eiledorf_FirePlumeLoop(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp;  // 007456F9 lea esp, [esp]
loc_00745700:
    Push(c, 0x8136ACu);  // 00745700 push 0x8136AC
    c.ecx = c.esp + 0xCu;  // 00745705 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0074570E);  // 00745709 call 0x0011EB50
    ua = c.esi; ub = R32(c.esp + 0x14u);
    W8(c.esp + 0x2Cu, uint8_t(0x5u));  // 00745712 mov byte ptr [esp+0x2C], 0x05
    if (ua < ub) {  // 00745717 jnb 0x00745722
        c.ecx = R32(c.esp + 0xCu);  // 00745719 mov ecx, [esp+0x0C]
        c.eax = c.ecx + c.esi * 4;  // 0074571D lea eax, [ecx+esi*4]
        goto loc_0074573A;  // 00745720 jmp 0x0074573A
    }
    c.eax = c.esi + 0x1u;  // 00745722 lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 00745725 lea edx, [eax+0x03]
    Push(c, c.edx);  // 00745728 push edx
    Push(c, c.eax);  // 00745729 push eax
    c.ecx = c.esp + 0x14u;  // 0074572A lea ecx, [esp+0x14]
    CallAt(c, 0x00015A90, 0x00745733);  // 0074572E call 0x00015A90
    c.eax = R32(c.esp + 0xCu);  // 00745733 mov eax, [esp+0x0C]
    c.eax = c.eax + c.esi * 4;  // 00745737 lea eax, [eax+esi*4]
loc_0074573A:
    c.eax = R32(c.eax);  // 0074573A mov eax, [eax]
    Push(c, c.ebx);  // 0074573C push ebx
    Push(c, c.ebx);  // 0074573D push ebx
    Push(c, c.ebx);  // 0074573E push ebx
    c.ecx = c.esp + 0x14u;  // 0074573F lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00745743 push ecx
    Push(c, c.eax);  // 00745744 push eax
    CallAt(c, R32(0x9221DCu), 0x0074574B);  // 00745745 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0074574B add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 0074574E lea ecx, [esp+0x08]
    W8(c.esp + 0x2Cu, uint8_t(0x3u));  // 00745752 mov byte ptr [esp+0x2C], 0x03
    CallAt(c, 0x0011D640, 0x0074575C);  // 00745757 call 0x0011D640
    c.edx = R32(c.esp + 0x14u);  // 0074575C mov edx, [esp+0x14]
    c.esi = c.esi + 1u;  // 00745760 inc esi
    c.eax = 0u;  // 00745761 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edx)) ? 1u : 0u);  // 00745765 setl al
    if (c.eax != c.ebx) goto loc_00745700;  // 0074576A jnz 0x00745700
    c.eax = R32(c.esp + 0xCu);  // 0074576C mov eax, [esp+0x0C]
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 00745772 mov byte ptr [esp+0x2C], bl
    if (ua != ub) {  // 00745776 jz 0x00745781
        Push(c, c.eax);  // 00745778 push eax
        CallAt(c, 0x002F5E10, 0x0074577E);  // 00745779 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0074577E add esp, 0x04
    }
    c.eax = R32(c.esp + 0x18u);  // 00745781 mov eax, [esp+0x18]
    c.esi = Pop(c);  // 00745785 pop esi
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 00745788 mov dword ptr [esp+0x28], 0xFFFFFFFF
    c.ebx = Pop(c);  // 00745790 pop ebx
    if (ua != ub) {  // 00745791 jz 0x0074579C
        Push(c, c.eax);  // 00745793 push eax
        CallAt(c, 0x002F5E10, 0x00745799);  // 00745794 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00745799 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x1Cu);  // 0074579C mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 007457A0 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 007457A7 add esp, 0x28
    return Ret(c);  // 007457AA ret
}

// BroLvl_eilendorf_EndingCenterPoint (007481D0): calls the script interface's GScr_GetNode ("targetname", "ending_center_point"), Scr_GetEntArray ("friendly_wave"), DynArray_Resize (2 times), the script interface's GScr_IsAlive, DynArray_Resize, the script interface's GScr_SetGoalPosFromNode, DynArray_Resize, the script interface's ScrSentient_SetFloat_18, Scr_Free; in an SEH frame, its script strings released
void BroLvl_eilendorf_EndingCenterPoint(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 007481D0 push 0xFFFFFFFF
    Push(c, 0x366244u);  // 007481D2 push 0x366244
    c.eax = R32(c.fs_base);  // 007481D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 007481DD push eax
    W32(c.fs_base, c.esp);  // 007481DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 007481E5 sub esp, 0x18
    Push(c, c.ebx);  // 007481E8 push ebx
    Push(c, c.ebp);  // 007481E9 push ebp
    c.ebp = 0u;  // 007481EA xor ebp, ebp
    W32(c.esp + 0x14u, c.ebp);  // 007481EC mov [esp+0x14], ebp
    W32(c.esp + 0x18u, c.ebp);  // 007481F0 mov [esp+0x18], ebp
    W32(c.esp + 0x1Cu, c.ebp);  // 007481F4 mov [esp+0x1C], ebp
    Push(c, 0x82DDA8u);  // 007481F8 push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 007481FD lea ecx, [esp+0x10]
    W32(c.esp + 0x2Cu, c.ebp);  // 00748201 mov [esp+0x2C], ebp
    W32(c.esp + 0x14u, c.ebp);  // 00748205 mov [esp+0x14], ebp
    CallAt(c, 0x0011EB50, 0x0074820E);  // 00748209 call 0x0011EB50
    c.ebx = 0x1u;  // 0074820E mov ebx, 0x01
    Push(c, 0x81EDBCu);  // 00748213 push 0x81EDBC
    c.ecx = c.esp + 0xCu;  // 00748218 lea ecx, [esp+0x0C]
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 0074821C mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011EB50, 0x00748225);  // 00748220 call 0x0011EB50
    Push(c, c.ebp);  // 00748225 push ebp
    Push(c, c.ebp);  // 00748226 push ebp
    c.eax = c.esp + 0x14u;  // 00748227 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0074822B push eax
    c.ecx = c.esp + 0x14u;  // 0074822C lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00748230 push ecx
    W8(c.esp + 0x38u, uint8_t(0x2u));  // 00748231 mov byte ptr [esp+0x38], 0x02
    CallAt(c, R32(0x9221CCu), 0x0074823C);  // 00748236 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0074823C add esp, 0x10
    if (c.eax == 0xFFFFFFFFu) c.eax = c.ebp;  // 0074823F cmp eax, 0xFFFFFFFF; 00748242 cmovz eax, ebp
    c.ecx = c.esp + 0x8u;  // 00748245 lea ecx, [esp+0x08]
    W32(c.esp + 0x10u, c.eax);  // 00748249 mov [esp+0x10], eax
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 0074824D mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x00748256);  // 00748251 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 00748256 lea ecx, [esp+0x0C]
    W8(c.esp + 0x28u, uint8_t(0x0u));  // 0074825A mov byte ptr [esp+0x28], 0x00
    CallAt(c, 0x0011D640, 0x00748264);  // 0074825F call 0x0011D640
    Push(c, 0x81351Cu);  // 00748264 push 0x81351C
    c.ecx = c.esp + 0x10u;  // 00748269 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00748272);  // 0074826D call 0x0011EB50
    Push(c, c.ebp);  // 00748272 push ebp
    c.edx = c.esp + 0x18u;  // 00748273 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00748277 push edx
    c.eax = 0x2D36ED4Eu;  // 00748278 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 0074827D push eax
    c.eax = c.esp + 0x18u;  // 0074827E lea eax, [esp+0x18]
    Push(c, c.eax);  // 00748282 push eax
    W8(c.esp + 0x38u, uint8_t(0x3u));  // 00748283 mov byte ptr [esp+0x38], 0x03
    CallAt(c, 0x0011F5D0, 0x0074828D);  // 00748288 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0074828D add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 00748290 lea ecx, [esp+0x0C]
    W8(c.esp + 0x28u, uint8_t(0x0u));  // 00748294 mov byte ptr [esp+0x28], 0x00
    CallAt(c, 0x0011D640, 0x0074829E);  // 00748299 call 0x0011D640
    c.ecx = R32(c.esp + 0x1Cu);  // 0074829E mov ecx, [esp+0x1C]
    c.eax = 0u;  // 007482A2 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 007482A6 setnle al
    if (c.eax == c.ebp) goto loc_007483AA;  // 007482AB jz 0x007483AA
    Push(c, c.esi);  // 007482B1 push esi
    Push(c, c.edi);  // 007482B2 push edi
    c.edi = 0u;  // 007482B3 xor edi, edi
    c.esi = c.ebx;  // 007482B5 mov esi, ebx
loc_007482B7:
    c.ebx = c.esi - 0x1u;  // 007482B7 lea ebx, [esi-0x01]
    if (c.ebx < c.ecx) {  // 007482BC jnb 0x007482C7
        c.ecx = R32(c.esp + 0x1Cu);  // 007482BE mov ecx, [esp+0x1C]
        c.eax = c.edi + c.ecx * 1;  // 007482C2 lea eax, [edi+ecx*1]
        goto loc_007482DB;  // 007482C5 jmp 0x007482DB
    }
    c.edx = c.esi + 0x3u;  // 007482C7 lea edx, [esi+0x03]
    Push(c, c.edx);  // 007482CA push edx
    Push(c, c.esi);  // 007482CB push esi
    c.ecx = c.esp + 0x24u;  // 007482CC lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x007482D5);  // 007482D0 call 0x00015A90
    c.eax = R32(c.esp + 0x1Cu);  // 007482D5 mov eax, [esp+0x1C]
    c.eax = c.eax + c.edi;  // 007482D9 add eax, edi
loc_007482DB:
    c.ecx = R32(c.eax);  // 007482DB mov ecx, [eax]
    Push(c, c.ecx);  // 007482DD push ecx
    CallAt(c, R32(0x922214u), 0x007482E4);  // 007482DE call [0x00922214]
    c.esp = c.esp + 0x4u;  // 007482E4 add esp, 0x04
    if (c.eax == 0) goto loc_0074838E;  // 007482E9 jz 0x0074838E
    if (c.ebx < R32(c.esp + 0x24u)) {  // 007482F3 jnb 0x007482FE
        c.edx = R32(c.esp + 0x1Cu);  // 007482F5 mov edx, [esp+0x1C]
        c.eax = c.edi + c.edx * 1;  // 007482F9 lea eax, [edi+edx*1]
        goto loc_00748313;  // 007482FC jmp 0x00748313
    }
    c.eax = c.esi + 0x3u;  // 007482FE lea eax, [esi+0x03]
    Push(c, c.eax);  // 00748301 push eax
    Push(c, c.esi);  // 00748302 push esi
    c.ecx = c.esp + 0x24u;  // 00748303 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x0074830C);  // 00748307 call 0x00015A90
    c.ecx = R32(c.esp + 0x1Cu);  // 0074830C mov ecx, [esp+0x1C]
    c.eax = c.edi + c.ecx * 1;  // 00748310 lea eax, [edi+ecx*1]
loc_00748313:
    c.eax = R32(c.eax);  // 00748313 mov eax, [eax]
    Push(c, c.eax);  // 00748315 push eax
    CallAt(c, R32(0x922210u), 0x0074831C);  // 00748316 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 0074831C add esp, 0x04
    if (c.eax == 0) goto loc_0074838E;  // 00748321 jz 0x0074838E
    if (c.ebx < R32(c.esp + 0x24u)) {  // 00748327 jnb 0x00748332
        c.edx = R32(c.esp + 0x1Cu);  // 00748329 mov edx, [esp+0x1C]
        c.eax = c.edi + c.edx * 1;  // 0074832D lea eax, [edi+edx*1]
        goto loc_00748347;  // 00748330 jmp 0x00748347
    }
    c.eax = c.esi + 0x3u;  // 00748332 lea eax, [esi+0x03]
    Push(c, c.eax);  // 00748335 push eax
    Push(c, c.esi);  // 00748336 push esi
    c.ecx = c.esp + 0x24u;  // 00748337 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x00748340);  // 0074833B call 0x00015A90
    c.ecx = R32(c.esp + 0x1Cu);  // 00748340 mov ecx, [esp+0x1C]
    c.eax = c.edi + c.ecx * 1;  // 00748344 lea eax, [edi+ecx*1]
loc_00748347:
    c.eax = R32(c.eax);  // 00748347 mov eax, [eax]
    c.edx = c.esp + 0x18u;  // 00748349 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0074834D push edx
    Push(c, c.eax);  // 0074834E push eax
    CallAt(c, R32(0x922688u), 0x00748355);  // 0074834F call [0x00922688]
    c.eax = R32(c.esp + 0x2Cu);  // 00748355 mov eax, [esp+0x2C]
    c.esp = c.esp + 0x8u;  // 00748359 add esp, 0x08
    if (c.ebx < c.eax) {  // 0074835E jnb 0x00748368
        c.eax = R32(c.esp + 0x1Cu);  // 00748360 mov eax, [esp+0x1C]
        c.eax = c.eax + c.edi;  // 00748364 add eax, edi
        goto loc_0074837D;  // 00748366 jmp 0x0074837D
    }
    c.ecx = c.esi + 0x3u;  // 00748368 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0074836B push ecx
    Push(c, c.esi);  // 0074836C push esi
    c.ecx = c.esp + 0x24u;  // 0074836D lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x00748376);  // 00748371 call 0x00015A90
    c.edx = R32(c.esp + 0x1Cu);  // 00748376 mov edx, [esp+0x1C]
    c.eax = c.edi + c.edx * 1;  // 0074837A lea eax, [edi+edx*1]
loc_0074837D:
    c.eax = R32(c.eax);  // 0074837D mov eax, [eax]
    Push(c, 0x44000000u);  // 0074837F push 0x44000000
    Push(c, c.eax);  // 00748384 push eax
    CallAt(c, R32(0x922DF4u), 0x0074838B);  // 00748385 call [0x00922DF4]
    c.esp = c.esp + 0x8u;  // 0074838B add esp, 0x08
loc_0074838E:
    c.ecx = R32(c.esp + 0x24u);  // 0074838E mov ecx, [esp+0x24]
    c.esi = c.esi + 1u;  // 00748392 inc esi
    c.eax = 0u;  // 00748393 xor eax, eax
    c.edi = c.edi + 0x4u;  // 00748395 add edi, 0x04
    c.edx = c.esi - 0x1u;  // 00748398 lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 0074839D setl al
    if (c.eax != c.ebp) goto loc_007482B7;  // 007483A2 jnz 0x007482B7
    c.edi = Pop(c);  // 007483A8 pop edi
    c.esi = Pop(c);  // 007483A9 pop esi
loc_007483AA:
    c.eax = R32(c.esp + 0x14u);  // 007483AA mov eax, [esp+0x14]
    ua = c.eax; ub = c.ebp;
    c.ebp = Pop(c);  // 007483B0 pop ebp
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 007483B1 mov dword ptr [esp+0x24], 0xFFFFFFFF
    c.ebx = Pop(c);  // 007483B9 pop ebx
    if (ua != ub) {  // 007483BA jz 0x007483C5
        Push(c, c.eax);  // 007483BC push eax
        CallAt(c, 0x002F5E10, 0x007483C2);  // 007483BD call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 007483C2 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x18u);  // 007483C5 mov ecx, [esp+0x18]
    W32(c.fs_base, c.ecx);  // 007483C9 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x24u;  // 007483D0 add esp, 0x24
    return Ret(c);  // 007483D3 ret
}

// BroLvl_eiledorf_AlliesLoop (00749150): calls the script interface's GScr_GetAI ("allies"), DynArray_Resize, the script interface's Ent_SetSightFlags, Scr_Free; sets to 1 the byte +0x28 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_eiledorf_AlliesLoop(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00749150 push 0xFFFFFFFF
    Push(c, 0x366396u);  // 00749152 push 0x366396
    c.eax = R32(c.fs_base);  // 00749157 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0074915D push eax
    W32(c.fs_base, c.esp);  // 0074915E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 00749165 sub esp, 0x10
    Push(c, c.ebx);  // 00749168 push ebx
    c.ebx = 0u;  // 00749169 xor ebx, ebx
    Push(c, c.esi);  // 0074916B push esi
    W32(c.esp + 0xCu, c.ebx);  // 0074916C mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 00749170 mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 00749174 mov [esp+0x14], ebx
    Push(c, 0x832084u);  // 00749178 push 0x832084
    c.ecx = c.esp + 0xCu;  // 0074917D lea ecx, [esp+0x0C]
    W32(c.esp + 0x24u, c.ebx);  // 00749181 mov [esp+0x24], ebx
    CallAt(c, 0x0011EB50, 0x0074918A);  // 00749185 call 0x0011EB50
    c.eax = c.esp + 0x8u;  // 0074918A lea eax, [esp+0x08]
    Push(c, c.eax);  // 0074918E push eax
    c.ecx = c.esp + 0x10u;  // 0074918F lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00749193 push ecx
    W8(c.esp + 0x28u, uint8_t(0x1u));  // 00749194 mov byte ptr [esp+0x28], 0x01
    CallAt(c, R32(0x9223D0u), 0x0074919F);  // 00749199 call [0x009223D0]
    c.esp = c.esp + 0x8u;  // 0074919F add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 007491A2 lea ecx, [esp+0x08]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 007491A6 mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x007491AF);  // 007491AA call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 007491AF mov ecx, [esp+0x14]
    c.eax = 0u;  // 007491B3 xor eax, eax
    c.esi = 0u;  // 007491B5 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 007491B9 setnle al
    if (c.eax == c.ebx) goto loc_007491FE;  // 007491BE jz 0x007491FE
loc_007491C0:
    if (c.esi >= c.ecx) {  // 007491C2 jb 0x007491D5
        c.eax = c.esi + 0x1u;  // 007491C4 lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 007491C7 lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 007491CA push ecx
        Push(c, c.eax);  // 007491CB push eax
        c.ecx = c.esp + 0x14u;  // 007491CC lea ecx, [esp+0x14]
        CallAt(c, 0x00015A90, 0x007491D5);  // 007491D0 call 0x00015A90
    }
    c.edx = R32(c.esp + 0xCu);  // 007491D5 mov edx, [esp+0x0C]
    Push(c, 0x1u);  // 007491D9 push 0x01
    c.eax = c.edx + c.esi * 4;  // 007491DB lea eax, [edx+esi*4]
    c.eax = R32(c.eax);  // 007491DE mov eax, [eax]
    Push(c, 0x1u);  // 007491E0 push 0x01
    Push(c, 0x1u);  // 007491E2 push 0x01
    Push(c, c.eax);  // 007491E4 push eax
    CallAt(c, R32(0x9223A0u), 0x007491EB);  // 007491E5 call [0x009223A0]
    c.ecx = R32(c.esp + 0x24u);  // 007491EB mov ecx, [esp+0x24]
    c.esp = c.esp + 0x10u;  // 007491EF add esp, 0x10
    c.esi = c.esi + 1u;  // 007491F2 inc esi
    c.eax = 0u;  // 007491F3 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 007491F7 setl al
    if (c.eax != c.ebx) goto loc_007491C0;  // 007491FC jnz 0x007491C0
loc_007491FE:
    c.eax = R32(c.esp + 0xCu);  // 007491FE mov eax, [esp+0x0C]
    c.esi = Pop(c);  // 00749202 pop esi
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 00749205 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    c.ebx = Pop(c);  // 0074920D pop ebx
    if (ua != ub) {  // 0074920E jz 0x00749219
        Push(c, c.eax);  // 00749210 push eax
        CallAt(c, 0x002F5E10, 0x00749216);  // 00749211 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00749216 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x10u);  // 00749219 mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 0074921D mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 00749224 add esp, 0x1C
    return Ret(c);  // 00749227 ret
}

// BroLvl_eiledorf_CopyEntArray (00749740): calls Scr_GetEntArray, PtrVector_Assign_PROLOGUE_45C270, 0x749610, Scr_Free; sets to 1 the byte +0x30 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_eiledorf_CopyEntArray(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00749740 push 0xFFFFFFFF
    Push(c, 0x366406u);  // 00749742 push 0x366406
    c.eax = R32(c.fs_base);  // 00749747 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0074974D push eax
    W32(c.fs_base, c.esp);  // 0074974E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 00749755 sub esp, 0x10
    Push(c, c.ebx);  // 00749758 push ebx
    Push(c, c.esi);  // 00749759 push esi
    c.ebx = 0u;  // 0074975A xor ebx, ebx
    W32(c.esp + 0x20u, c.ebx);  // 0074975C mov [esp+0x20], ebx
    W32(c.esp + 0xCu, c.ebx);  // 00749760 mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 00749764 mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 00749768 mov [esp+0x14], ebx
    Push(c, c.ebx);  // 0074976C push ebx
    c.ecx = c.esp + 0x10u;  // 0074976D lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00749771 push ecx
    c.eax = 0x2D36ED4Eu;  // 00749772 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 00749777 push eax
    c.edx = c.esp + 0x38u;  // 00749778 lea edx, [esp+0x38]
    Push(c, c.edx);  // 0074977C push edx
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 0074977D mov byte ptr [esp+0x30], 0x01
    CallAt(c, 0x0011F5D0, 0x00749787);  // 00749782 call 0x0011F5D0
    c.esp = c.esp + 0x4u;  // 00749787 add esp, 0x04
    c.ecx = c.esp;  // 0074978A mov ecx, esp
    c.eax = c.esp + 0x18u;  // 0074978C lea eax, [esp+0x18]
    W32(c.esp + 0x14u, c.esp);  // 00749790 mov [esp+0x14], esp
    Push(c, c.eax);  // 00749794 push eax
    W32(c.ecx, c.ebx);  // 00749795 mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 00749797 mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 0074979A mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x007497A2);  // 0074979D call 0x0045C270
    c.esi = R32(c.esp + 0x34u);  // 007497A2 mov esi, [esp+0x34]
    Push(c, c.esi);  // 007497A6 push esi
    CallAt(c, 0x00749610, 0x007497AC);  // 007497A7 call 0x00749610
    c.eax = R32(c.esp + 0x1Cu);  // 007497AC mov eax, [esp+0x1C]
    c.esp = c.esp + 0x10u;  // 007497B0 add esp, 0x10
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 007497B5 mov byte ptr [esp+0x20], bl
    if (ua != ub) {  // 007497B9 jz 0x007497C4
        Push(c, c.eax);  // 007497BB push eax
        CallAt(c, 0x002F5E10, 0x007497C1);  // 007497BC call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 007497C1 add esp, 0x04
    }
    c.ecx = c.esp + 0x2Cu;  // 007497C4 lea ecx, [esp+0x2C]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 007497C8 mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x007497D5);  // 007497D0 call 0x0011D640
    c.ecx = R32(c.esp + 0x18u);  // 007497D5 mov ecx, [esp+0x18]
    c.eax = c.esi;  // 007497D9 mov eax, esi
    c.esi = Pop(c);  // 007497DB pop esi
    W32(c.fs_base, c.ecx);  // 007497DC mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 007497E3 pop ebx
    c.esp = c.esp + 0x1Cu;  // 007497E4 add esp, 0x1C
    return Ret(c);  // 007497E7 ret
}

// BroLvl_eiledorf_NebelFire (0074A3E0): calls Scr_GetEntArray, the script interface's Scr_RandomInt, DynArray_Resize, DynArray_Resize ("nebel_fire"), the script interface's GScr_PlaySound, DynArray_Resize ("nebelwerfer_muzzleflash"), the script interface's GScr_PlaySound, DynArray_Resize, the script interface's ScrEnt_GetOrigin, the script interface's GScr_Earthquake, Scr_Free; sets to 1 the bytes +0x44, +0x3C, +0x3C of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_eiledorf_NebelFire(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0074A3E0 push 0xFFFFFFFF
    Push(c, 0x36651Eu);  // 0074A3E2 push 0x36651E
    c.eax = R32(c.fs_base);  // 0074A3E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0074A3ED push eax
    W32(c.fs_base, c.esp);  // 0074A3EE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 0074A3F5 sub esp, 0x28
    Push(c, c.ebp);  // 0074A3F8 push ebp
    c.ebp = 0u;  // 0074A3F9 xor ebp, ebp
    W32(c.esp + 0x34u, c.ebp);  // 0074A3FB mov [esp+0x34], ebp
    W32(c.esp + 0x8u, c.ebp);  // 0074A3FF mov [esp+0x08], ebp
    W32(c.esp + 0xCu, c.ebp);  // 0074A403 mov [esp+0x0C], ebp
    W32(c.esp + 0x10u, c.ebp);  // 0074A407 mov [esp+0x10], ebp
    Push(c, c.ebp);  // 0074A40B push ebp
    c.ecx = c.esp + 0xCu;  // 0074A40C lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0074A410 push ecx
    c.eax = 0xD786B4Cu;  // 0074A411 mov eax, 0xD786B4C
    Push(c, c.eax);  // 0074A416 push eax
    c.edx = c.esp + 0x4Cu;  // 0074A417 lea edx, [esp+0x4C]
    Push(c, c.edx);  // 0074A41B push edx
    W8(c.esp + 0x44u, uint8_t(0x1u));  // 0074A41C mov byte ptr [esp+0x44], 0x01
    CallAt(c, 0x0011F5D0, 0x0074A426);  // 0074A421 call 0x0011F5D0
    c.ecx = R32(c.esp + 0x20u);  // 0074A426 mov ecx, [esp+0x20]
    c.eax = 0u;  // 0074A42A xor eax, eax
    c.esp = c.esp + 0x10u;  // 0074A42C add esp, 0x10
    SetLow8(c.eax, (int32_t(c.ecx) < int32_t(0x1u)) ? 1u : 0u);  // 0074A432 setl al
    if (c.eax != c.ebp) goto loc_0074A592;  // 0074A437 jnz 0x0074A592
    Push(c, c.esi);  // 0074A43D push esi
    Push(c, c.edi);  // 0074A43E push edi
    Push(c, c.ecx);  // 0074A43F push ecx
    CallAt(c, R32(0x92222Cu), 0x0074A446);  // 0074A440 call [0x0092222C]
    c.esi = c.eax;  // 0074A446 mov esi, eax
    c.eax = R32(c.esp + 0x1Cu);  // 0074A448 mov eax, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 0074A44C add esp, 0x04
    if (c.esi >= c.eax) {  // 0074A451 jb 0x0074A464
        c.ecx = c.esi + 0x4u;  // 0074A453 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 0074A456 push ecx
        c.edx = c.esi + 0x1u;  // 0074A457 lea edx, [esi+0x01]
        Push(c, c.edx);  // 0074A45A push edx
        c.ecx = c.esp + 0x18u;  // 0074A45B lea ecx, [esp+0x18]
        CallAt(c, 0x00015A90, 0x0074A464);  // 0074A45F call 0x00015A90
    }
    c.eax = R32(c.esp + 0x10u);  // 0074A464 mov eax, [esp+0x10]
    c.edi = c.esi * 4;  // 0074A468 lea edi, [esi*4]
    c.ecx = R32(c.eax + c.edi * 1);  // 0074A46F mov ecx, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 0074A472 add eax, edi
    Push(c, c.ecx);  // 0074A474 push ecx
    CallAt(c, R32(0x922214u), 0x0074A47B);  // 0074A475 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0074A47B add esp, 0x04
    if (c.eax == 0) goto loc_0074A590;  // 0074A480 jz 0x0074A590
    Push(c, 0x81EE60u);  // 0074A486 push 0x81EE60
    c.ecx = c.esp + 0x10u;  // 0074A48B lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0074A494);  // 0074A48F call 0x0011EB50
    ua = c.esi; ub = R32(c.esp + 0x18u);
    W8(c.esp + 0x3Cu, uint8_t(0x2u));  // 0074A498 mov byte ptr [esp+0x3C], 0x02
    if (ua >= ub) {  // 0074A49D jb 0x0074A4B0
        c.eax = c.esi + 0x4u;  // 0074A49F lea eax, [esi+0x04]
        Push(c, c.eax);  // 0074A4A2 push eax
        c.ecx = c.esi + 0x1u;  // 0074A4A3 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 0074A4A6 push ecx
        c.ecx = c.esp + 0x18u;  // 0074A4A7 lea ecx, [esp+0x18]
        CallAt(c, 0x00015A90, 0x0074A4B0);  // 0074A4AB call 0x00015A90
    }
    c.edx = R32(c.esp + 0x10u);  // 0074A4B0 mov edx, [esp+0x10]
    Push(c, c.ebp);  // 0074A4B4 push ebp
    Push(c, c.ebp);  // 0074A4B5 push ebp
    c.eax = c.edi + c.edx * 1;  // 0074A4B6 lea eax, [edi+edx*1]
    c.eax = R32(c.eax);  // 0074A4B9 mov eax, [eax]
    Push(c, c.ebp);  // 0074A4BB push ebp
    c.ecx = c.esp + 0x18u;  // 0074A4BC lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0074A4C0 push ecx
    Push(c, c.eax);  // 0074A4C1 push eax
    CallAt(c, R32(0x9221DCu), 0x0074A4C8);  // 0074A4C2 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0074A4C8 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0074A4CB lea ecx, [esp+0x0C]
    W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 0074A4CF mov byte ptr [esp+0x3C], 0x01
    CallAt(c, 0x0011D640, 0x0074A4D9);  // 0074A4D4 call 0x0011D640
    Push(c, 0x81EE48u);  // 0074A4D9 push 0x81EE48
    c.ecx = c.esp + 0x10u;  // 0074A4DE lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0074A4E7);  // 0074A4E2 call 0x0011EB50
    ua = c.esi; ub = R32(c.esp + 0x18u);
    W8(c.esp + 0x3Cu, uint8_t(0x3u));  // 0074A4EB mov byte ptr [esp+0x3C], 0x03
    if (ua >= ub) {  // 0074A4F0 jb 0x0074A503
        c.eax = c.esi + 0x4u;  // 0074A4F2 lea eax, [esi+0x04]
        Push(c, c.eax);  // 0074A4F5 push eax
        c.ecx = c.esi + 0x1u;  // 0074A4F6 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 0074A4F9 push ecx
        c.ecx = c.esp + 0x18u;  // 0074A4FA lea ecx, [esp+0x18]
        CallAt(c, 0x00015A90, 0x0074A503);  // 0074A4FE call 0x00015A90
    }
    c.edx = R32(c.esp + 0x10u);  // 0074A503 mov edx, [esp+0x10]
    Push(c, c.ebp);  // 0074A507 push ebp
    Push(c, c.ebp);  // 0074A508 push ebp
    c.eax = c.edi + c.edx * 1;  // 0074A509 lea eax, [edi+edx*1]
    c.eax = R32(c.eax);  // 0074A50C mov eax, [eax]
    Push(c, c.ebp);  // 0074A50E push ebp
    c.ecx = c.esp + 0x18u;  // 0074A50F lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0074A513 push ecx
    Push(c, c.eax);  // 0074A514 push eax
    CallAt(c, R32(0x9221DCu), 0x0074A51B);  // 0074A515 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0074A51B add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0074A51E lea ecx, [esp+0x0C]
    W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 0074A522 mov byte ptr [esp+0x3C], 0x01
    CallAt(c, 0x0011D640, 0x0074A52C);  // 0074A527 call 0x0011D640
    if (c.esi < R32(c.esp + 0x18u)) {  // 0074A530 jnb 0x0074A53B
        c.edx = R32(c.esp + 0x10u);  // 0074A532 mov edx, [esp+0x10]
        c.eax = c.edi + c.edx * 1;  // 0074A536 lea eax, [edi+edx*1]
        goto loc_0074A551;  // 0074A539 jmp 0x0074A551
    }
    c.eax = c.esi + 0x4u;  // 0074A53B lea eax, [esi+0x04]
    Push(c, c.eax);  // 0074A53E push eax
    c.esi = c.esi + 1u;  // 0074A53F inc esi
    Push(c, c.esi);  // 0074A540 push esi
    c.ecx = c.esp + 0x18u;  // 0074A541 lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x0074A54A);  // 0074A545 call 0x00015A90
    c.ecx = R32(c.esp + 0x10u);  // 0074A54A mov ecx, [esp+0x10]
    c.eax = c.edi + c.ecx * 1;  // 0074A54E lea eax, [edi+ecx*1]
loc_0074A551:
    c.edx = R32(c.eax);  // 0074A551 mov edx, [eax]
    Push(c, c.edx);  // 0074A553 push edx
    c.eax = c.esp + 0x2Cu;  // 0074A554 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 0074A558 push eax
    CallAt(c, R32(0x922B20u), 0x0074A55F);  // 0074A559 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0074A55F mov ecx, [eax]
    W32(c.esp + 0x24u, c.ecx);  // 0074A561 mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x4u);  // 0074A565 mov edx, [eax+0x04]
    Push(c, 0x44800000u);  // 0074A568 push 0x44800000
    c.ecx = c.esp + 0x28u;  // 0074A56D lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0074A571 push ecx
    W32(c.esp + 0x30u, c.edx);  // 0074A572 mov [esp+0x30], edx
    c.eax = R32(c.eax + 0x8u);  // 0074A576 mov eax, [eax+0x08]
    Push(c, 0x40400000u);  // 0074A579 push 0x40400000
    Push(c, 0x3ECCCCCDu);  // 0074A57E push 0x3ECCCCCD
    W32(c.esp + 0x3Cu, c.eax);  // 0074A583 mov [esp+0x3C], eax
    CallAt(c, R32(0x922444u), 0x0074A58D);  // 0074A587 call [0x00922444]
    c.esp = c.esp + 0x18u;  // 0074A58D add esp, 0x18
loc_0074A590:
    c.edi = Pop(c);  // 0074A590 pop edi
    c.esi = Pop(c);  // 0074A591 pop esi
loc_0074A592:
    c.eax = R32(c.esp + 0x8u);  // 0074A592 mov eax, [esp+0x08]
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x34u, uint8_t(0x0u));  // 0074A598 mov byte ptr [esp+0x34], 0x00
    if (ua != ub) {  // 0074A59D jz 0x0074A5A8
        Push(c, c.eax);  // 0074A59F push eax
        CallAt(c, 0x002F5E10, 0x0074A5A5);  // 0074A5A0 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0074A5A5 add esp, 0x04
    }
    c.ecx = c.esp + 0x40u;  // 0074A5A8 lea ecx, [esp+0x40]
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 0074A5AC mov dword ptr [esp+0x34], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0074A5B9);  // 0074A5B4 call 0x0011D640
    c.ecx = R32(c.esp + 0x2Cu);  // 0074A5B9 mov ecx, [esp+0x2C]
    c.ebp = Pop(c);  // 0074A5BD pop ebp
    W32(c.fs_base, c.ecx);  // 0074A5BE mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x34u;  // 0074A5C5 add esp, 0x34
    return Ret(c);  // 0074A5C8 ret
}

// BroLvl_eilendorf_SpawnGroupByTargetname (0074A5D0): calls Scr_GetEntArray, the script interface's GScr_ForceSpawn, DynArray_Resize, the script interface's GScr_ForceSpawn, DynArray_Resize, the script interface's Scr_DoSpawnUnnamed, DynArray_Resize, ScrCall_ScrEnt_GetTargetname, the script interface's ScrEnt_SetTargetname ("_spawned"), Scr_Free; sets to 1 the bytes +0x40, +0x30 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_eilendorf_SpawnGroupByTargetname(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0074A5D0 push 0xFFFFFFFF
    Push(c, 0x366548u);  // 0074A5D2 push 0x366548
    c.eax = R32(c.fs_base);  // 0074A5D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0074A5DD push eax
    W32(c.fs_base, c.esp);  // 0074A5DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 0074A5E5 sub esp, 0x18
    Push(c, c.ebx);  // 0074A5E8 push ebx
    Push(c, c.ebp);  // 0074A5E9 push ebp
    Push(c, c.esi);  // 0074A5EA push esi
    Push(c, c.edi);  // 0074A5EB push edi
    c.edi = 0u;  // 0074A5EC xor edi, edi
    W32(c.esp + 0x30u, c.edi);  // 0074A5EE mov [esp+0x30], edi
    W32(c.esp + 0x1Cu, c.edi);  // 0074A5F2 mov [esp+0x1C], edi
    W32(c.esp + 0x20u, c.edi);  // 0074A5F6 mov [esp+0x20], edi
    W32(c.esp + 0x24u, c.edi);  // 0074A5FA mov [esp+0x24], edi
    Push(c, c.edi);  // 0074A5FE push edi
    c.ecx = c.esp + 0x20u;  // 0074A5FF lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0074A603 push ecx
    c.eax = 0xD786B4Cu;  // 0074A604 mov eax, 0xD786B4C
    Push(c, c.eax);  // 0074A609 push eax
    c.edx = c.esp + 0x44u;  // 0074A60A lea edx, [esp+0x44]
    Push(c, c.edx);  // 0074A60E push edx
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 0074A60F mov byte ptr [esp+0x40], 0x01
    CallAt(c, 0x0011F5D0, 0x0074A619);  // 0074A614 call 0x0011F5D0
    c.ecx = R32(c.esp + 0x34u);  // 0074A619 mov ecx, [esp+0x34]
    c.eax = 0u;  // 0074A61D xor eax, eax
    c.esp = c.esp + 0x10u;  // 0074A61F add esp, 0x10
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.edi)) ? 1u : 0u);  // 0074A624 setnle al
    if (c.eax == c.edi) goto loc_0074A74E;  // 0074A629 jz 0x0074A74E
    c.esi = 0x1u;  // 0074A62F mov esi, 0x01
loc_0074A634:
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x3Cu)));  // 0074A634 mov al, byte ptr [esp+0x3C]
    ua = (c.eax & 0xFF);
    c.ebx = c.esi - 0x1u;  // 0074A63A lea ebx, [esi-0x01]
    if (ua != 0) {  // 0074A63D jz 0x0074A678
        if (c.ebx < c.ecx) {  // 0074A641 jnb 0x0074A656
            c.eax = R32(c.esp + 0x1Cu);  // 0074A643 mov eax, [esp+0x1C]
            c.eax = c.eax + c.edi;  // 0074A647 add eax, edi
            c.eax = R32(c.eax);  // 0074A649 mov eax, [eax]
            Push(c, 0x0u);  // 0074A64B push 0x00
            Push(c, c.eax);  // 0074A64D push eax
            CallAt(c, R32(0x922520u), 0x0074A654);  // 0074A64E call [0x00922520]
            goto loc_0074A6A4;  // 0074A654 jmp 0x0074A6A4
        }
        c.ecx = c.esi + 0x3u;  // 0074A656 lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 0074A659 push ecx
        Push(c, c.esi);  // 0074A65A push esi
        c.ecx = c.esp + 0x24u;  // 0074A65B lea ecx, [esp+0x24]
        CallAt(c, 0x00015A90, 0x0074A664);  // 0074A65F call 0x00015A90
        c.edx = R32(c.esp + 0x1Cu);  // 0074A664 mov edx, [esp+0x1C]
        c.eax = c.edi + c.edx * 1;  // 0074A668 lea eax, [edi+edx*1]
        c.eax = R32(c.eax);  // 0074A66B mov eax, [eax]
        Push(c, 0x0u);  // 0074A66D push 0x00
        Push(c, c.eax);  // 0074A66F push eax
        CallAt(c, R32(0x922520u), 0x0074A676);  // 0074A670 call [0x00922520]
        goto loc_0074A6A4;  // 0074A676 jmp 0x0074A6A4
    }
    if (c.ebx < c.ecx) {  // 0074A67A jnb 0x0074A684
        c.eax = R32(c.esp + 0x1Cu);  // 0074A67C mov eax, [esp+0x1C]
        c.eax = c.eax + c.edi;  // 0074A680 add eax, edi
        goto loc_0074A699;  // 0074A682 jmp 0x0074A699
    }
    c.ecx = c.esi + 0x3u;  // 0074A684 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0074A687 push ecx
    Push(c, c.esi);  // 0074A688 push esi
    c.ecx = c.esp + 0x24u;  // 0074A689 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x0074A692);  // 0074A68D call 0x00015A90
    c.edx = R32(c.esp + 0x1Cu);  // 0074A692 mov edx, [esp+0x1C]
    c.eax = c.edi + c.edx * 1;  // 0074A696 lea eax, [edi+edx*1]
loc_0074A699:
    c.eax = R32(c.eax);  // 0074A699 mov eax, [eax]
    Push(c, 0x0u);  // 0074A69B push 0x00
    Push(c, c.eax);  // 0074A69D push eax
    CallAt(c, R32(0x922518u), 0x0074A6A4);  // 0074A69E call [0x00922518]
loc_0074A6A4:
    c.ebp = c.eax;  // 0074A6A4 mov ebp, eax
    c.esp = c.esp + 0x8u;  // 0074A6A6 add esp, 0x08
    Push(c, c.ebp);  // 0074A6A9 push ebp
    CallAt(c, R32(0x922214u), 0x0074A6B0);  // 0074A6AA call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0074A6B0 add esp, 0x04
    if (c.eax == 0) goto loc_0074A734;  // 0074A6B5 jz 0x0074A734
    if (c.ebx < R32(c.esp + 0x24u)) {  // 0074A6BB jnb 0x0074A6C6
        c.eax = R32(c.esp + 0x1Cu);  // 0074A6BD mov eax, [esp+0x1C]
        c.ecx = c.edi + c.eax * 1;  // 0074A6C1 lea ecx, [edi+eax*1]
        goto loc_0074A6DB;  // 0074A6C4 jmp 0x0074A6DB
    }
    c.ecx = c.esi + 0x3u;  // 0074A6C6 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0074A6C9 push ecx
    Push(c, c.esi);  // 0074A6CA push esi
    c.ecx = c.esp + 0x24u;  // 0074A6CB lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x0074A6D4);  // 0074A6CF call 0x00015A90
    c.edx = R32(c.esp + 0x1Cu);  // 0074A6D4 mov edx, [esp+0x1C]
    c.ecx = c.edi + c.edx * 1;  // 0074A6D8 lea ecx, [edi+edx*1]
loc_0074A6DB:
    c.eax = c.esp + 0x14u;  // 0074A6DB lea eax, [esp+0x14]
    Push(c, c.eax);  // 0074A6DF push eax
    CallAt(c, 0x00119EF0, 0x0074A6E5);  // 0074A6E0 call 0x00119EF0
    Push(c, 0x814268u);  // 0074A6E5 push 0x814268
    Push(c, c.eax);  // 0074A6EA push eax
    c.ecx = c.esp + 0x18u;  // 0074A6EB lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0074A6EF push ecx
    W8(c.esp + 0x3Cu, uint8_t(0x2u));  // 0074A6F0 mov byte ptr [esp+0x3C], 0x02
    CallAt(c, 0x0011EEC0, 0x0074A6FA);  // 0074A6F5 call 0x0011EEC0
    c.esp = c.esp + 0x8u;  // 0074A6FA add esp, 0x08
    c.ecx = c.esp;  // 0074A6FD mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0074A6FF mov [esp+0x1C], esp
    Push(c, c.eax);  // 0074A703 push eax
    W8(c.esp + 0x38u, uint8_t(0x3u));  // 0074A704 mov byte ptr [esp+0x38], 0x03
    CallAt(c, 0x0011D5E0, 0x0074A70E);  // 0074A709 call 0x0011D5E0
    Push(c, c.ebp);  // 0074A70E push ebp
    CallAt(c, R32(0x922B54u), 0x0074A715);  // 0074A70F call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 0074A715 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0074A718 lea ecx, [esp+0x10]
    W8(c.esp + 0x30u, uint8_t(0x2u));  // 0074A71C mov byte ptr [esp+0x30], 0x02
    CallAt(c, 0x0011D640, 0x0074A726);  // 0074A721 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0074A726 lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 0074A72A mov byte ptr [esp+0x30], 0x01
    CallAt(c, 0x0011D640, 0x0074A734);  // 0074A72F call 0x0011D640
loc_0074A734:
    c.ecx = R32(c.esp + 0x24u);  // 0074A734 mov ecx, [esp+0x24]
    c.esi = c.esi + 1u;  // 0074A738 inc esi
    c.eax = 0u;  // 0074A739 xor eax, eax
    c.edi = c.edi + 0x4u;  // 0074A73B add edi, 0x04
    c.edx = c.esi - 0x1u;  // 0074A73E lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 0074A743 setl al
    if (c.eax != 0) goto loc_0074A634;  // 0074A748 jnz 0x0074A634
loc_0074A74E:
    c.eax = R32(c.esp + 0x1Cu);  // 0074A74E mov eax, [esp+0x1C]
    ua = c.eax;
    W8(c.esp + 0x30u, uint8_t(0x0u));  // 0074A754 mov byte ptr [esp+0x30], 0x00
    if (ua != 0) {  // 0074A759 jz 0x0074A764
        Push(c, c.eax);  // 0074A75B push eax
        CallAt(c, 0x002F5E10, 0x0074A761);  // 0074A75C call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0074A761 add esp, 0x04
    }
    c.ecx = c.esp + 0x38u;  // 0074A764 lea ecx, [esp+0x38]
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 0074A768 mov dword ptr [esp+0x30], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0074A775);  // 0074A770 call 0x0011D640
    c.ecx = R32(c.esp + 0x28u);  // 0074A775 mov ecx, [esp+0x28]
    c.edi = Pop(c);  // 0074A779 pop edi
    c.esi = Pop(c);  // 0074A77A pop esi
    c.ebp = Pop(c);  // 0074A77B pop ebp
    W32(c.fs_base, c.ecx);  // 0074A77C mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0074A783 pop ebx
    c.esp = c.esp + 0x24u;  // 0074A784 add esp, 0x24
    return Ret(c);  // 0074A787 ret
}

// BroLvl_eilendorf_SetTargetnamesFromOrigins (0074A790): calls Scr_GetEntArray, PtrVector_Assign_PROLOGUE_45C270, BroScr_SetTargetnamesFromOrigins, Scr_Free; sets to 1 the byte +0x2C of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_eilendorf_SetTargetnamesFromOrigins(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0074A790 push 0xFFFFFFFF
    Push(c, 0x366562u);  // 0074A792 push 0x366562
    c.eax = R32(c.fs_base);  // 0074A797 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0074A79D push eax
    W32(c.fs_base, c.esp);  // 0074A79E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 0074A7A5 sub esp, 0x10
    Push(c, c.ebx);  // 0074A7A8 push ebx
    c.ebx = 0u;  // 0074A7A9 xor ebx, ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 0074A7AB mov [esp+0x1C], ebx
    W32(c.esp + 0x8u, c.ebx);  // 0074A7AF mov [esp+0x08], ebx
    W32(c.esp + 0xCu, c.ebx);  // 0074A7B3 mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 0074A7B7 mov [esp+0x10], ebx
    Push(c, c.ebx);  // 0074A7BB push ebx
    c.ecx = c.esp + 0xCu;  // 0074A7BC lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0074A7C0 push ecx
    c.eax = 0xD786B4Cu;  // 0074A7C1 mov eax, 0xD786B4C
    Push(c, c.eax);  // 0074A7C6 push eax
    c.edx = c.esp + 0x30u;  // 0074A7C7 lea edx, [esp+0x30]
    Push(c, c.edx);  // 0074A7CB push edx
    W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 0074A7CC mov byte ptr [esp+0x2C], 0x01
    CallAt(c, 0x0011F5D0, 0x0074A7D6);  // 0074A7D1 call 0x0011F5D0
    c.esp = c.esp + 0x4u;  // 0074A7D6 add esp, 0x04
    c.ecx = c.esp;  // 0074A7D9 mov ecx, esp
    c.eax = c.esp + 0x14u;  // 0074A7DB lea eax, [esp+0x14]
    W32(c.esp + 0x10u, c.esp);  // 0074A7DF mov [esp+0x10], esp
    Push(c, c.eax);  // 0074A7E3 push eax
    W32(c.ecx, c.ebx);  // 0074A7E4 mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 0074A7E6 mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 0074A7E9 mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x0074A7F1);  // 0074A7EC call 0x0045C270
    CallAt(c, 0x001B5120, 0x0074A7F6);  // 0074A7F1 call 0x001B5120
    c.eax = R32(c.esp + 0x14u);  // 0074A7F6 mov eax, [esp+0x14]
    c.esp = c.esp + 0xCu;  // 0074A7FA add esp, 0x0C
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x1Cu, uint8_t((c.ebx & 0xFF)));  // 0074A7FF mov byte ptr [esp+0x1C], bl
    if (ua != ub) {  // 0074A803 jz 0x0074A80E
        Push(c, c.eax);  // 0074A805 push eax
        CallAt(c, 0x002F5E10, 0x0074A80B);  // 0074A806 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0074A80B add esp, 0x04
    }
    c.ecx = c.esp + 0x24u;  // 0074A80E lea ecx, [esp+0x24]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 0074A812 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0074A81F);  // 0074A81A call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 0074A81F mov ecx, [esp+0x14]
    W32(c.fs_base, c.ecx);  // 0074A823 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0074A82A pop ebx
    c.esp = c.esp + 0x1Cu;  // 0074A82B add esp, 0x1C
    return Ret(c);  // 0074A82E ret
}

// Bro_eilendorf__cemetary_germans2a_trigger (0074AD70): calls Scr_HashName ("eilendorf::cemetary_germans2a_trigger"), the script interface's GScr_GetEntVar, the script interface's Scr_QueueNotify, BroLvl_eilendorf_SpawnGroupByTargetname ("cemetary_germans2a") (notify hashes 0xE2A210CF, 0x2D9DA94F); sets to 1 the byte +0x88C of an object it holds (the level object for a notify)
void Bro_eilendorf__cemetary_germans2a_trigger(X86Context& c) {
    Push(c, c.ecx);  // 0074AD70 push ecx
    c.eax = c.esp;  // 0074AD71 lea eax, [esp]
    Push(c, 0x81EF00u);  // 0074AD74 push 0x81EF00
    Push(c, c.eax);  // 0074AD79 push eax
    CallAt(c, 0x0011D890, 0x0074AD7F);  // 0074AD7A call 0x0011D890
    c.eax = R32(c.eax);  // 0074AD7F mov eax, [eax]
    c.ecx = R32(c.esp + 0x10u);  // 0074AD81 mov ecx, [esp+0x10]
    Push(c, c.eax);  // 0074AD85 push eax
    Push(c, 0xE2A210CFu);  // 0074AD86 push 0xE2A210CF
    Push(c, c.ecx);  // 0074AD8B push ecx
    CallAt(c, R32(0x9221C0u), 0x0074AD92);  // 0074AD8C call [0x009221C0]
    c.ecx = R32(0x922030u);  // 0074AD92 mov ecx, [0x00922030]
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x88Cu)));  // 0074AD98 mov al, byte ptr [ecx+0x88C]
    c.esp = c.esp + 0x14u;  // 0074AD9E add esp, 0x14
    if ((c.eax & 0xFF) != 0) goto loc_0074ADEF;  // 0074ADA3 jnz 0x0074ADEF
    W8(c.ecx + 0x88Cu, uint8_t(0x1u));  // 0074ADA5 mov byte ptr [ecx+0x88C], 0x01
    c.eax = R32(0x922030u);  // 0074ADAC mov eax, [0x00922030]
    if (c.eax != 0) {  // 0074ADB3 jz 0x0074ADBA
        c.eax = c.eax + 0x4u;  // 0074ADB5 add eax, 0x04
        goto loc_0074ADBC;  // 0074ADB8 jmp 0x0074ADBC
    }
    c.eax = 0u;  // 0074ADBA xor eax, eax
loc_0074ADBC:
    c.eax = R32(c.eax);  // 0074ADBC mov eax, [eax]
    Push(c, 0x2D9DA94Fu);  // 0074ADBE push 0x2D9DA94F
    Push(c, c.eax);  // 0074ADC3 push eax
    CallAt(c, R32(0x9221A4u), 0x0074ADCA);  // 0074ADC4 call [0x009221A4]
    c.esp = c.esp + 0x4u;  // 0074ADCA add esp, 0x04
    W32(c.esp + 0x4u, c.esp);  // 0074ADCD mov [esp+0x04], esp
    c.eax = c.esp;  // 0074ADD1 mov eax, esp
    Push(c, c.ecx);  // 0074ADD3 push ecx
    c.ecx = c.esp;  // 0074ADD4 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0074ADD6 mov [esp+0x08], esp
    Push(c, 0x81EEC4u);  // 0074ADDA push 0x81EEC4
    W8(c.eax, uint8_t(0x1u));  // 0074ADDF mov byte ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x0074ADE7);  // 0074ADE2 call 0x0011EB50
    CallAt(c, 0x0074A5D0, 0x0074ADEC);  // 0074ADE7 call 0x0074A5D0
    c.esp = c.esp + 0x8u;  // 0074ADEC add esp, 0x08
loc_0074ADEF:
    c.ecx = Pop(c);  // 0074ADEF pop ecx
    return Ret(c);  // 0074ADF0 ret
}

// Bro_eilendorf__spawn_trench3a_guys (0074BFF0): calls Scr_HashName ("eilendorf::spawn_trench3a_guys"), the script interface's GScr_GetEntVar, BroLvl_eilendorf_KillGroup ("intersection_germans"), the script interface's Scr_QueueNotify (notify hashes 0xE2A210CF, 0xDD32B51E); sets to 1 the byte +0x8D0 of an object it holds (the level object for a notify)
void Bro_eilendorf__spawn_trench3a_guys(X86Context& c) {
    Push(c, c.ecx);  // 0074BFF0 push ecx
    c.eax = c.esp;  // 0074BFF1 lea eax, [esp]
    Push(c, 0x81F118u);  // 0074BFF4 push 0x81F118
    Push(c, c.eax);  // 0074BFF9 push eax
    CallAt(c, 0x0011D890, 0x0074BFFF);  // 0074BFFA call 0x0011D890
    c.eax = R32(c.eax);  // 0074BFFF mov eax, [eax]
    c.ecx = R32(c.esp + 0x10u);  // 0074C001 mov ecx, [esp+0x10]
    Push(c, c.eax);  // 0074C005 push eax
    Push(c, 0xE2A210CFu);  // 0074C006 push 0xE2A210CF
    Push(c, c.ecx);  // 0074C00B push ecx
    CallAt(c, R32(0x9221C0u), 0x0074C012);  // 0074C00C call [0x009221C0]
    c.esp = c.esp + 0x10u;  // 0074C012 add esp, 0x10
    c.ecx = c.esp;  // 0074C015 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 0074C017 mov [esp+0x04], esp
    Push(c, 0x81F100u);  // 0074C01B push 0x81F100
    CallAt(c, 0x0011EB50, 0x0074C025);  // 0074C020 call 0x0011EB50
    CallAt(c, 0x00749AE0, 0x0074C02A);  // 0074C025 call 0x00749AE0
    c.edx = R32(0x922030u);  // 0074C02A mov edx, [0x00922030]
    W8(c.edx + 0x8D0u, uint8_t(0x1u));  // 0074C030 mov byte ptr [edx+0x8D0], 0x01
    c.eax = R32(0x922030u);  // 0074C037 mov eax, [0x00922030]
    c.ecx = R32(c.eax + 0x4u);  // 0074C03C mov ecx, [eax+0x04]
    Push(c, 0xDD32B51Eu);  // 0074C03F push 0xDD32B51E
    Push(c, c.ecx);  // 0074C044 push ecx
    CallAt(c, R32(0x9221A4u), 0x0074C04B);  // 0074C045 call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 0074C04B add esp, 0x10
    return Ret(c);  // 0074C04E ret
}

// Bro_eilendorf__north_trench_trig4b (0074C950): calls Scr_HashName ("eilendorf::north_trench_trig4b"), the script interface's GScr_GetEntVar, BroLvl_eilendorf_SetTargetnamesFromOrigins ("north_trench_germans4a")
void Bro_eilendorf__north_trench_trig4b(X86Context& c) {
    Push(c, c.ecx);  // 0074C950 push ecx
    c.eax = c.esp;  // 0074C951 lea eax, [esp]
    Push(c, 0x81F280u);  // 0074C954 push 0x81F280
    Push(c, c.eax);  // 0074C959 push eax
    CallAt(c, 0x0011D890, 0x0074C95F);  // 0074C95A call 0x0011D890
    c.eax = R32(c.eax);  // 0074C95F mov eax, [eax]
    c.ecx = R32(c.esp + 0x10u);  // 0074C961 mov ecx, [esp+0x10]
    Push(c, c.eax);  // 0074C965 push eax
    Push(c, 0xE2A210CFu);  // 0074C966 push 0xE2A210CF
    Push(c, c.ecx);  // 0074C96B push ecx
    CallAt(c, R32(0x9221C0u), 0x0074C972);  // 0074C96C call [0x009221C0]
    c.edx = R32(0x922030u);  // 0074C972 mov edx, [0x00922030]
    c.eax = R32(c.edx + 0x938u);  // 0074C978 mov eax, [edx+0x938]
    c.esp = c.esp + 0x14u;  // 0074C97E add esp, 0x14
    if (int32_t(c.eax) < int32_t(0xCu)) {  // 0074C984 jnl 0x0074C99F
        Push(c, c.ecx);  // 0074C986 push ecx
        c.ecx = c.esp;  // 0074C987 mov ecx, esp
        W32(c.esp + 0x4u, c.esp);  // 0074C989 mov [esp+0x04], esp
        Push(c, 0x81F268u);  // 0074C98D push 0x81F268
        CallAt(c, 0x0011EB50, 0x0074C997);  // 0074C992 call 0x0011EB50
        CallAt(c, 0x0074A790, 0x0074C99C);  // 0074C997 call 0x0074A790
        c.esp = c.esp + 0x4u;  // 0074C99C add esp, 0x04
    }
    c.ecx = Pop(c);  // 0074C99F pop ecx
    return Ret(c);  // 0074C9A0 ret
}

// BroLvl_eiledorf_NorthTrenchTrig7 (0074CA70): calls Scr_HashName ("eilendorf::north_trench_trig7"), the script interface's GScr_GetEntVar, BroLvl_eilendorf_SpawnGroupByTargetname ("north_trench_germans6")
void BroLvl_eiledorf_NorthTrenchTrig7(X86Context& c) {
    Push(c, c.ecx);  // 0074CA70 push ecx
    c.eax = c.esp;  // 0074CA71 lea eax, [esp]
    Push(c, 0x81F328u);  // 0074CA74 push 0x81F328
    Push(c, c.eax);  // 0074CA79 push eax
    CallAt(c, 0x0011D890, 0x0074CA7F);  // 0074CA7A call 0x0011D890
    c.eax = R32(c.eax);  // 0074CA7F mov eax, [eax]
    c.ecx = R32(c.esp + 0x10u);  // 0074CA81 mov ecx, [esp+0x10]
    Push(c, c.eax);  // 0074CA85 push eax
    Push(c, 0xE2A210CFu);  // 0074CA86 push 0xE2A210CF
    Push(c, c.ecx);  // 0074CA8B push ecx
    CallAt(c, R32(0x9221C0u), 0x0074CA92);  // 0074CA8C call [0x009221C0]
    c.edx = R32(0x922030u);  // 0074CA92 mov edx, [0x00922030]
    c.eax = R32(c.edx + 0x938u);  // 0074CA98 mov eax, [edx+0x938]
    c.ecx = 0u;  // 0074CA9E xor ecx, ecx
    c.esp = c.esp + 0x14u;  // 0074CAA0 add esp, 0x14
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0xCu)) ? 1u : 0u);  // 0074CAA6 setl cl
    c.eax = c.ecx;  // 0074CAA9 mov eax, ecx
    if (c.eax != 0) {  // 0074CAAD jz 0x0074CAD2
        Push(c, c.ecx);  // 0074CAAF push ecx
        W32(c.esp + 0x4u, c.esp);  // 0074CAB0 mov [esp+0x04], esp
        c.eax = c.esp;  // 0074CAB4 mov eax, esp
        Push(c, c.ecx);  // 0074CAB6 push ecx
        c.ecx = c.esp;  // 0074CAB7 mov ecx, esp
        W32(c.esp + 0x8u, c.esp);  // 0074CAB9 mov [esp+0x08], esp
        Push(c, 0x81F310u);  // 0074CABD push 0x81F310
        W8(c.eax, uint8_t(0x1u));  // 0074CAC2 mov byte ptr [eax], 0x01
        CallAt(c, 0x0011EB50, 0x0074CACA);  // 0074CAC5 call 0x0011EB50
        CallAt(c, 0x0074A5D0, 0x0074CACF);  // 0074CACA call 0x0074A5D0
        c.esp = c.esp + 0x8u;  // 0074CACF add esp, 0x08
    }
    c.ecx = Pop(c);  // 0074CAD2 pop ecx
    return Ret(c);  // 0074CAD3 ret
}

// BroLvl_eiledorf_NorthTrenchTrig8 (0074CAE0): calls Scr_HashName ("eilendorf::north_trench_trig8"), the script interface's GScr_GetEntVar, BroLvl_eilendorf_SpawnGroupByTargetname ("last_trench_germans")
void BroLvl_eiledorf_NorthTrenchTrig8(X86Context& c) {
    Push(c, c.ecx);  // 0074CAE0 push ecx
    c.eax = c.esp;  // 0074CAE1 lea eax, [esp]
    Push(c, 0x81F35Cu);  // 0074CAE4 push 0x81F35C
    Push(c, c.eax);  // 0074CAE9 push eax
    CallAt(c, 0x0011D890, 0x0074CAEF);  // 0074CAEA call 0x0011D890
    c.eax = R32(c.eax);  // 0074CAEF mov eax, [eax]
    c.ecx = R32(c.esp + 0x10u);  // 0074CAF1 mov ecx, [esp+0x10]
    Push(c, c.eax);  // 0074CAF5 push eax
    Push(c, 0xE2A210CFu);  // 0074CAF6 push 0xE2A210CF
    Push(c, c.ecx);  // 0074CAFB push ecx
    CallAt(c, R32(0x9221C0u), 0x0074CB02);  // 0074CAFC call [0x009221C0]
    c.edx = R32(0x922030u);  // 0074CB02 mov edx, [0x00922030]
    c.eax = R32(c.edx + 0x938u);  // 0074CB08 mov eax, [edx+0x938]
    c.ecx = 0u;  // 0074CB0E xor ecx, ecx
    c.esp = c.esp + 0x14u;  // 0074CB10 add esp, 0x14
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0xDu)) ? 1u : 0u);  // 0074CB16 setl cl
    c.eax = c.ecx;  // 0074CB19 mov eax, ecx
    if (c.eax != 0) {  // 0074CB1D jz 0x0074CB42
        Push(c, c.ecx);  // 0074CB1F push ecx
        W32(c.esp + 0x4u, c.esp);  // 0074CB20 mov [esp+0x04], esp
        c.eax = c.esp;  // 0074CB24 mov eax, esp
        Push(c, c.ecx);  // 0074CB26 push ecx
        c.ecx = c.esp;  // 0074CB27 mov ecx, esp
        W32(c.esp + 0x8u, c.esp);  // 0074CB29 mov [esp+0x08], esp
        Push(c, 0x81F348u);  // 0074CB2D push 0x81F348
        W8(c.eax, uint8_t(0x1u));  // 0074CB32 mov byte ptr [eax], 0x01
        CallAt(c, 0x0011EB50, 0x0074CB3A);  // 0074CB35 call 0x0011EB50
        CallAt(c, 0x0074A5D0, 0x0074CB3F);  // 0074CB3A call 0x0074A5D0
        c.esp = c.esp + 0x8u;  // 0074CB3F add esp, 0x08
    }
    c.ecx = Pop(c);  // 0074CB42 pop ecx
    return Ret(c);  // 0074CB43 ret
}

// Bro_eilendorf__spawn_lb_down_germans1 (0074CC30): calls Scr_HashName ("eilendorf::spawn_lb_down_germans1"), the script interface's GScr_GetEntVar, BroLvl_eilendorf_SpawnGroupByTargetname ("lb_down_germans1"), the script interface's Scr_QueueNotify (notify hashes 0xE2A210CF, 0x852C3379); sets to 1 the byte +0x945 of an object it holds (the level object for a notify)
void Bro_eilendorf__spawn_lb_down_germans1(X86Context& c) {
    Push(c, c.ecx);  // 0074CC30 push ecx
    c.eax = c.esp;  // 0074CC31 lea eax, [esp]
    Push(c, 0x81F3E8u);  // 0074CC34 push 0x81F3E8
    Push(c, c.eax);  // 0074CC39 push eax
    CallAt(c, 0x0011D890, 0x0074CC3F);  // 0074CC3A call 0x0011D890
    c.eax = R32(c.eax);  // 0074CC3F mov eax, [eax]
    c.ecx = R32(c.esp + 0x10u);  // 0074CC41 mov ecx, [esp+0x10]
    Push(c, c.eax);  // 0074CC45 push eax
    Push(c, 0xE2A210CFu);  // 0074CC46 push 0xE2A210CF
    Push(c, c.ecx);  // 0074CC4B push ecx
    CallAt(c, R32(0x9221C0u), 0x0074CC52);  // 0074CC4C call [0x009221C0]
    c.edx = R32(0x922030u);  // 0074CC52 mov edx, [0x00922030]
    SetLow8(c.eax, uint32_t(R8(c.edx + 0x945u)));  // 0074CC58 mov al, byte ptr [edx+0x945]
    c.esp = c.esp + 0x14u;  // 0074CC5E add esp, 0x14
    if ((c.eax & 0xFF) == 0) {  // 0074CC63 jnz 0x0074CC88
        Push(c, c.ecx);  // 0074CC65 push ecx
        W32(c.esp + 0x4u, c.esp);  // 0074CC66 mov [esp+0x04], esp
        c.eax = c.esp;  // 0074CC6A mov eax, esp
        Push(c, c.ecx);  // 0074CC6C push ecx
        c.ecx = c.esp;  // 0074CC6D mov ecx, esp
        W32(c.esp + 0x8u, c.esp);  // 0074CC6F mov [esp+0x08], esp
        Push(c, 0x81F3D4u);  // 0074CC73 push 0x81F3D4
        W8(c.eax, uint8_t(0x0u));  // 0074CC78 mov byte ptr [eax], 0x00
        CallAt(c, 0x0011EB50, 0x0074CC80);  // 0074CC7B call 0x0011EB50
        CallAt(c, 0x0074A5D0, 0x0074CC85);  // 0074CC80 call 0x0074A5D0
        c.esp = c.esp + 0x8u;  // 0074CC85 add esp, 0x08
    }
    c.eax = R32(0x922030u);  // 0074CC88 mov eax, [0x00922030]
    W8(c.eax + 0x945u, uint8_t(0x1u));  // 0074CC8D mov byte ptr [eax+0x945], 0x01
    c.ecx = R32(0x922030u);  // 0074CC94 mov ecx, [0x00922030]
    c.edx = R32(c.ecx + 0x4u);  // 0074CC9A mov edx, [ecx+0x04]
    Push(c, 0x852C3379u);  // 0074CC9D push 0x852C3379
    Push(c, c.edx);  // 0074CCA2 push edx
    CallAt(c, R32(0x9221A4u), 0x0074CCA9);  // 0074CCA3 call [0x009221A4]
    c.esp = c.esp + 0xCu;  // 0074CCA9 add esp, 0x0C
    return Ret(c);  // 0074CCAC ret
}

// Bro_eilendorf__leaving_last_bunker (0074CCB0): calls Scr_HashName ("eilendorf::leaving_last_bunker"), the script interface's GScr_GetEntVar, BroLvl_eilendorf_SpawnGroupByTargetname ("leaving_last_bunker_germans"), the script interface's Scr_QueueNotify (notify hashes 0xE2A210CF, 0xE1985AFE); sets to 1 the byte +0x93C of an object it holds (the level object for a notify)
void Bro_eilendorf__leaving_last_bunker(X86Context& c) {
    Push(c, c.ecx);  // 0074CCB0 push ecx
    c.eax = c.esp;  // 0074CCB1 lea eax, [esp]
    Push(c, 0x81F428u);  // 0074CCB4 push 0x81F428
    Push(c, c.eax);  // 0074CCB9 push eax
    CallAt(c, 0x0011D890, 0x0074CCBF);  // 0074CCBA call 0x0011D890
    c.eax = R32(c.eax);  // 0074CCBF mov eax, [eax]
    c.ecx = R32(c.esp + 0x10u);  // 0074CCC1 mov ecx, [esp+0x10]
    Push(c, c.eax);  // 0074CCC5 push eax
    Push(c, 0xE2A210CFu);  // 0074CCC6 push 0xE2A210CF
    Push(c, c.ecx);  // 0074CCCB push ecx
    CallAt(c, R32(0x9221C0u), 0x0074CCD2);  // 0074CCCC call [0x009221C0]
    c.edx = R32(0x922030u);  // 0074CCD2 mov edx, [0x00922030]
    SetLow8(c.eax, uint32_t(R8(c.edx + 0x93Cu)));  // 0074CCD8 mov al, byte ptr [edx+0x93C]
    c.esp = c.esp + 0x14u;  // 0074CCDE add esp, 0x14
    if ((c.eax & 0xFF) == 0) {  // 0074CCE3 jnz 0x0074CD08
        Push(c, c.ecx);  // 0074CCE5 push ecx
        W32(c.esp + 0x4u, c.esp);  // 0074CCE6 mov [esp+0x04], esp
        c.eax = c.esp;  // 0074CCEA mov eax, esp
        Push(c, c.ecx);  // 0074CCEC push ecx
        c.ecx = c.esp;  // 0074CCED mov ecx, esp
        W32(c.esp + 0x8u, c.esp);  // 0074CCEF mov [esp+0x08], esp
        Push(c, 0x81F40Cu);  // 0074CCF3 push 0x81F40C
        W8(c.eax, uint8_t(0x0u));  // 0074CCF8 mov byte ptr [eax], 0x00
        CallAt(c, 0x0011EB50, 0x0074CD00);  // 0074CCFB call 0x0011EB50
        CallAt(c, 0x0074A5D0, 0x0074CD05);  // 0074CD00 call 0x0074A5D0
        c.esp = c.esp + 0x8u;  // 0074CD05 add esp, 0x08
    }
    c.eax = R32(0x922030u);  // 0074CD08 mov eax, [0x00922030]
    W8(c.eax + 0x93Cu, uint8_t(0x1u));  // 0074CD0D mov byte ptr [eax+0x93C], 0x01
    c.ecx = R32(0x922030u);  // 0074CD14 mov ecx, [0x00922030]
    c.edx = R32(c.ecx + 0x4u);  // 0074CD1A mov edx, [ecx+0x04]
    Push(c, 0xE1985AFEu);  // 0074CD1D push 0xE1985AFE
    Push(c, c.edx);  // 0074CD22 push edx
    CallAt(c, R32(0x9221A4u), 0x0074CD29);  // 0074CD23 call [0x009221A4]
    c.esp = c.esp + 0xCu;  // 0074CD29 add esp, 0x0C
    return Ret(c);  // 0074CD2C ret
}

// Bro_eilendorf__center_nb_approach (0074CD30): calls Scr_HashName ("eilendorf::center_nb_approach"), the script interface's GScr_GetEntVar, BroLvl_eilendorf_SpawnGroupByTargetname ("more_center_nb_germans"), the script interface's Scr_QueueNotify (notify hashes 0xE2A210CF, 0xE52479D1); sets to 1 the byte +0x96B of an object it holds (the level object for a notify)
void Bro_eilendorf__center_nb_approach(X86Context& c) {
    Push(c, c.ecx);  // 0074CD30 push ecx
    c.eax = c.esp;  // 0074CD31 lea eax, [esp]
    Push(c, 0x81F460u);  // 0074CD34 push 0x81F460
    Push(c, c.eax);  // 0074CD39 push eax
    CallAt(c, 0x0011D890, 0x0074CD3F);  // 0074CD3A call 0x0011D890
    c.eax = R32(c.eax);  // 0074CD3F mov eax, [eax]
    c.ecx = R32(c.esp + 0x10u);  // 0074CD41 mov ecx, [esp+0x10]
    Push(c, c.eax);  // 0074CD45 push eax
    Push(c, 0xE2A210CFu);  // 0074CD46 push 0xE2A210CF
    Push(c, c.ecx);  // 0074CD4B push ecx
    CallAt(c, R32(0x9221C0u), 0x0074CD52);  // 0074CD4C call [0x009221C0]
    c.edx = R32(0x922030u);  // 0074CD52 mov edx, [0x00922030]
    SetLow8(c.eax, uint32_t(R8(c.edx + 0x96Bu)));  // 0074CD58 mov al, byte ptr [edx+0x96B]
    c.esp = c.esp + 0x14u;  // 0074CD5E add esp, 0x14
    if ((c.eax & 0xFF) == 0) {  // 0074CD63 jnz 0x0074CD88
        Push(c, c.ecx);  // 0074CD65 push ecx
        W32(c.esp + 0x4u, c.esp);  // 0074CD66 mov [esp+0x04], esp
        c.eax = c.esp;  // 0074CD6A mov eax, esp
        Push(c, c.ecx);  // 0074CD6C push ecx
        c.ecx = c.esp;  // 0074CD6D mov ecx, esp
        W32(c.esp + 0x8u, c.esp);  // 0074CD6F mov [esp+0x08], esp
        Push(c, 0x81F448u);  // 0074CD73 push 0x81F448
        W8(c.eax, uint8_t(0x1u));  // 0074CD78 mov byte ptr [eax], 0x01
        CallAt(c, 0x0011EB50, 0x0074CD80);  // 0074CD7B call 0x0011EB50
        CallAt(c, 0x0074A5D0, 0x0074CD85);  // 0074CD80 call 0x0074A5D0
        c.esp = c.esp + 0x8u;  // 0074CD85 add esp, 0x08
    }
    c.eax = R32(0x922030u);  // 0074CD88 mov eax, [0x00922030]
    W8(c.eax + 0x96Bu, uint8_t(0x1u));  // 0074CD8D mov byte ptr [eax+0x96B], 0x01
    c.ecx = R32(0x922030u);  // 0074CD94 mov ecx, [0x00922030]
    c.edx = R32(c.ecx + 0x4u);  // 0074CD9A mov edx, [ecx+0x04]
    Push(c, 0xE52479D1u);  // 0074CD9D push 0xE52479D1
    Push(c, c.edx);  // 0074CDA2 push edx
    CallAt(c, R32(0x9221A4u), 0x0074CDA9);  // 0074CDA3 call [0x009221A4]
    c.esp = c.esp + 0xCu;  // 0074CDA9 add esp, 0x0C
    return Ret(c);  // 0074CDAC ret
}

// Bro_eilendorf__left_nb_approach (0074CDB0): calls Scr_HashName ("eilendorf::left_nb_approach"), the script interface's GScr_GetEntVar, BroLvl_eilendorf_SpawnGroupByTargetname ("left_nb_germans"), the script interface's Scr_QueueNotify (notify hashes 0xE2A210CF, 0x89216D97); sets to 1 the byte +0x961 of an object it holds (the level object for a notify)
void Bro_eilendorf__left_nb_approach(X86Context& c) {
    Push(c, c.ecx);  // 0074CDB0 push ecx
    c.eax = c.esp;  // 0074CDB1 lea eax, [esp]
    Push(c, 0x81F490u);  // 0074CDB4 push 0x81F490
    Push(c, c.eax);  // 0074CDB9 push eax
    CallAt(c, 0x0011D890, 0x0074CDBF);  // 0074CDBA call 0x0011D890
    c.eax = R32(c.eax);  // 0074CDBF mov eax, [eax]
    c.ecx = R32(c.esp + 0x10u);  // 0074CDC1 mov ecx, [esp+0x10]
    Push(c, c.eax);  // 0074CDC5 push eax
    Push(c, 0xE2A210CFu);  // 0074CDC6 push 0xE2A210CF
    Push(c, c.ecx);  // 0074CDCB push ecx
    CallAt(c, R32(0x9221C0u), 0x0074CDD2);  // 0074CDCC call [0x009221C0]
    c.edx = R32(0x922030u);  // 0074CDD2 mov edx, [0x00922030]
    SetLow8(c.eax, uint32_t(R8(c.edx + 0x961u)));  // 0074CDD8 mov al, byte ptr [edx+0x961]
    c.esp = c.esp + 0x14u;  // 0074CDDE add esp, 0x14
    if ((c.eax & 0xFF) == 0) {  // 0074CDE3 jnz 0x0074CE08
        Push(c, c.ecx);  // 0074CDE5 push ecx
        W32(c.esp + 0x4u, c.esp);  // 0074CDE6 mov [esp+0x04], esp
        c.eax = c.esp;  // 0074CDEA mov eax, esp
        Push(c, c.ecx);  // 0074CDEC push ecx
        c.ecx = c.esp;  // 0074CDED mov ecx, esp
        W32(c.esp + 0x8u, c.esp);  // 0074CDEF mov [esp+0x08], esp
        Push(c, 0x81F480u);  // 0074CDF3 push 0x81F480
        W8(c.eax, uint8_t(0x1u));  // 0074CDF8 mov byte ptr [eax], 0x01
        CallAt(c, 0x0011EB50, 0x0074CE00);  // 0074CDFB call 0x0011EB50
        CallAt(c, 0x0074A5D0, 0x0074CE05);  // 0074CE00 call 0x0074A5D0
        c.esp = c.esp + 0x8u;  // 0074CE05 add esp, 0x08
    }
    c.eax = R32(0x922030u);  // 0074CE08 mov eax, [0x00922030]
    W8(c.eax + 0x961u, uint8_t(0x1u));  // 0074CE0D mov byte ptr [eax+0x961], 0x01
    c.ecx = R32(0x922030u);  // 0074CE14 mov ecx, [0x00922030]
    c.edx = R32(c.ecx + 0x4u);  // 0074CE1A mov edx, [ecx+0x04]
    Push(c, 0x89216D97u);  // 0074CE1D push 0x89216D97
    Push(c, c.edx);  // 0074CE22 push edx
    CallAt(c, R32(0x9221A4u), 0x0074CE29);  // 0074CE23 call [0x009221A4]
    c.esp = c.esp + 0xCu;  // 0074CE29 add esp, 0x0C
    return Ret(c);  // 0074CE2C ret
}

// Bro_eilendorf__right_nb_approach (0074CE30): calls Scr_HashName ("eilendorf::right_nb_approach"), the script interface's GScr_GetEntVar, BroLvl_eilendorf_SpawnGroupByTargetname ("right_nb_germans"), the script interface's Scr_QueueNotify (notify hashes 0xE2A210CF, 0x8953450B); sets to 1 the byte +0x999 of an object it holds (the level object for a notify)
void Bro_eilendorf__right_nb_approach(X86Context& c) {
    Push(c, c.ecx);  // 0074CE30 push ecx
    c.eax = c.esp;  // 0074CE31 lea eax, [esp]
    Push(c, 0x81F4C0u);  // 0074CE34 push 0x81F4C0
    Push(c, c.eax);  // 0074CE39 push eax
    CallAt(c, 0x0011D890, 0x0074CE3F);  // 0074CE3A call 0x0011D890
    c.eax = R32(c.eax);  // 0074CE3F mov eax, [eax]
    c.ecx = R32(c.esp + 0x10u);  // 0074CE41 mov ecx, [esp+0x10]
    Push(c, c.eax);  // 0074CE45 push eax
    Push(c, 0xE2A210CFu);  // 0074CE46 push 0xE2A210CF
    Push(c, c.ecx);  // 0074CE4B push ecx
    CallAt(c, R32(0x9221C0u), 0x0074CE52);  // 0074CE4C call [0x009221C0]
    c.edx = R32(0x922030u);  // 0074CE52 mov edx, [0x00922030]
    SetLow8(c.eax, uint32_t(R8(c.edx + 0x999u)));  // 0074CE58 mov al, byte ptr [edx+0x999]
    c.esp = c.esp + 0x14u;  // 0074CE5E add esp, 0x14
    if ((c.eax & 0xFF) == 0) {  // 0074CE63 jnz 0x0074CE88
        Push(c, c.ecx);  // 0074CE65 push ecx
        W32(c.esp + 0x4u, c.esp);  // 0074CE66 mov [esp+0x04], esp
        c.eax = c.esp;  // 0074CE6A mov eax, esp
        Push(c, c.ecx);  // 0074CE6C push ecx
        c.ecx = c.esp;  // 0074CE6D mov ecx, esp
        W32(c.esp + 0x8u, c.esp);  // 0074CE6F mov [esp+0x08], esp
        Push(c, 0x81F4ACu);  // 0074CE73 push 0x81F4AC
        W8(c.eax, uint8_t(0x1u));  // 0074CE78 mov byte ptr [eax], 0x01
        CallAt(c, 0x0011EB50, 0x0074CE80);  // 0074CE7B call 0x0011EB50
        CallAt(c, 0x0074A5D0, 0x0074CE85);  // 0074CE80 call 0x0074A5D0
        c.esp = c.esp + 0x8u;  // 0074CE85 add esp, 0x08
    }
    c.eax = R32(0x922030u);  // 0074CE88 mov eax, [0x00922030]
    W8(c.eax + 0x999u, uint8_t(0x1u));  // 0074CE8D mov byte ptr [eax+0x999], 0x01
    c.ecx = R32(0x922030u);  // 0074CE94 mov ecx, [0x00922030]
    c.edx = R32(c.ecx + 0x4u);  // 0074CE9A mov edx, [ecx+0x04]
    Push(c, 0x8953450Bu);  // 0074CE9D push 0x8953450B
    Push(c, c.edx);  // 0074CEA2 push edx
    CallAt(c, R32(0x9221A4u), 0x0074CEA9);  // 0074CEA3 call [0x009221A4]
    c.esp = c.esp + 0xCu;  // 0074CEA9 add esp, 0x0C
    return Ret(c);  // 0074CEAC ret
}

// BroLvl_eiledorf_StartLevelThreads (0074D910): calls Scr_StartThreadFunctor1
void BroLvl_eiledorf_StartLevelThreads(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x922030u);  // 0074D910 mov eax, [0x00922030]
    SetLow8(c.edx, uint32_t(R8(c.eax + 0x9A8u)));  // 0074D915 mov dl, byte ptr [eax+0x9A8]
    ua = (c.edx & 0xFF);
    c.ecx = 0x3u;  // 0074D91D mov ecx, 0x03
    if (ua != 0) {  // 0074D922 jz 0x0074D929
        c.ecx = 0x2u;  // 0074D924 mov ecx, 0x02
    }
    SetLow8(c.edx, uint32_t(R8(c.eax + 0x944u)));  // 0074D929 mov dl, byte ptr [eax+0x944]
    if ((c.edx & 0xFF) != 0) {  // 0074D931 jz 0x0074D934
        c.ecx = c.ecx - 1u;  // 0074D933 dec ecx
    }
    SetLow8(c.edx, uint32_t(R8(c.eax + 0x969u)));  // 0074D934 mov dl, byte ptr [eax+0x969]
    if ((c.edx & 0xFF) != 0) {  // 0074D93C jz 0x0074D93F
        c.ecx = c.ecx - 1u;  // 0074D93E dec ecx
    }
    if (c.ecx == 0) {  // 0074D941 jnz 0x0074D960
        c.eax = R32(c.eax + 0x4u);  // 0074D943 mov eax, [eax+0x04]
        Push(c, c.ecx);  // 0074D946 push ecx
        c.ecx = c.esp;  // 0074D947 mov ecx, esp
        Push(c, 0x749230u);  // 0074D949 push 0x749230
        Push(c, 0x0u);  // 0074D94E push 0x00
        Push(c, 0x0u);  // 0074D950 push 0x00
        Push(c, 0x0u);  // 0074D952 push 0x00
        Push(c, 0x0u);  // 0074D954 push 0x00
        W32(c.ecx, c.eax);  // 0074D956 mov [ecx], eax
        CallAt(c, 0x0011A910, 0x0074D95D);  // 0074D958 call 0x0011A910
        c.esp = c.esp + 0x18u;  // 0074D95D add esp, 0x18
    }
    return Ret(c);  // 0074D960 ret
}

// BroLvl_eiledorf_PanzerIVSetupDefault (00758940): calls BroScr_PanzerIVSetup_4, ScrField_Default_8473DD9D, StringMap_Index_PROLOGUE_461120, BroScr_SetWheelSmokeFx, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; threads of BroScr_SpawnWheelOrigins
void BroLvl_eiledorf_PanzerIVSetupDefault(X86Context& c) {
    Push(c, c.ecx);  // 00758940 push ecx
    Push(c, c.esi);  // 00758941 push esi
    c.esi = R32(c.esp + 0xCu);  // 00758942 mov esi, [esp+0x0C]
    Push(c, c.ecx);  // 00758946 push ecx
    c.eax = c.esp;  // 00758947 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 00758949 mov [esp+0x08], esp
    W32(c.eax, c.esi);  // 0075894D mov [eax], esi
    CallAt(c, 0x001577D0, 0x00758954);  // 0075894F call 0x001577D0
    c.eax = c.esp;  // 00758954 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 00758956 mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 0075895A mov [eax], esi
    CallAt(c, 0x0012B830, 0x00758961);  // 0075895C call 0x0012B830
    W32(c.eax, 0x10u);  // 00758961 mov dword ptr [eax], 0x10
    c.ecx = R32(0x922030u);  // 00758967 mov ecx, [0x00922030]
    c.esp = c.esp + 0x4u;  // 0075896D add esp, 0x04
    c.eax = c.esp + 0xCu;  // 00758970 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 00758974 push eax
    c.ecx = c.ecx + 0x57Cu;  // 00758975 add ecx, 0x57C
    W32(c.esp + 0x10u, 0x438C482Fu);  // 0075897B mov dword ptr [esp+0x10], 0x438C482F
    CallAt(c, 0x00461120, 0x00758988);  // 00758983 call 0x00461120
    if (R32(c.eax) == 0x0u) {  // 0075898B jnz 0x007589AF
        Push(c, c.ecx);  // 0075898D push ecx
        c.ecx = c.esp;  // 0075898E mov ecx, esp
        W32(c.esp + 0x10u, c.esp);  // 00758990 mov [esp+0x10], esp
        Push(c, 0x922E90u);  // 00758994 push 0x922E90
        CallAt(c, 0x0011D5E0, 0x0075899E);  // 00758999 call 0x0011D5E0
        Push(c, c.ecx);  // 0075899E push ecx
        c.eax = c.esp;  // 0075899F mov eax, esp
        W32(c.esp + 0x14u, c.esp);  // 007589A1 mov [esp+0x14], esp
        W32(c.eax, c.esi);  // 007589A5 mov [eax], esi
        CallAt(c, 0x0015D170, 0x007589AC);  // 007589A7 call 0x0015D170
        c.esp = c.esp + 0x8u;  // 007589AC add esp, 0x08
    }
    Push(c, 0xCu);  // 007589AF push 0x0C
    CallAt(c, R32(0x922928u), 0x007589B7);  // 007589B1 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007589B7 add esp, 0x04
    if (c.eax != 0) {  // 007589BC jz 0x007589D0
        W32(c.eax, 0x7F5BA0u);  // 007589BE mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x1655F0u);  // 007589C4 mov dword ptr [eax+0x04], 0x1655F0
        W32(c.eax + 0x8u, c.esi);  // 007589CB mov [eax+0x08], esi
        goto loc_007589D2;  // 007589CE jmp 0x007589D2
    }
    c.eax = 0u;  // 007589D0 xor eax, eax
loc_007589D2:
    Push(c, 0x0u);  // 007589D2 push 0x00
    Push(c, c.eax);  // 007589D4 push eax
    Push(c, c.esi);  // 007589D5 push esi
    Push(c, 0x0u);  // 007589D6 push 0x00
    Push(c, 0x0u);  // 007589D8 push 0x00
    Push(c, 0x0u);  // 007589DA push 0x00
    CallAt(c, R32(0x92216Cu), 0x007589E2);  // 007589DC call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 007589E2 add esp, 0x18
    c.esi = Pop(c);  // 007589E5 pop esi
    c.ecx = Pop(c);  // 007589E6 pop ecx
    return Ret(c);  // 007589E7 ret
}

// BroLvl_eilendorf_IntroSquadSpots (0075A5D0): calls the script interface's GScr_GetNode ("targetname", "kelly_intro_spot"), the script interface's ScrPathNode_GetAngles, the script interface's ScrPathNode_GetOrigin, the script interface's GScr_ActorTryTeleport, the script interface's GScr_GetNode ("targetname", "smith_intro_spot"), the script interface's ScrPathNode_GetAngles, the script interface's ScrPathNode_GetOrigin, the script interface's GScr_ActorTryTeleport, the script interface's GScr_GetNode ("targetname", "player_start_node"), the script interface's ScrPathNode_GetOrigin, the script interface's Player_Teleport, the script interface's ScrPathNode_GetAngles, the script interface's Player_Call24EBF0, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; sets to 1 the byte +0x54 of an object it holds (the level object for a notify); threads of BroLvl_eilendorf_Event1SquadSpots; in an SEH frame, its script strings released
void BroLvl_eilendorf_IntroSquadSpots(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0075A5D0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0075A5D6 push 0xFFFFFFFF
    Push(c, 0x367578u);  // 0075A5D8 push 0x367578
    Push(c, c.eax);  // 0075A5DD push eax
    c.eax = R32(0x922030u);  // 0075A5DE mov eax, [0x00922030]
    W32(c.fs_base, c.esp);  // 0075A5E3 mov fs:[0x00000000], esp
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x84Cu)));  // 0075A5EA mov cl, byte ptr [eax+0x84C]
    c.esp = c.esp - 0x38u;  // 0075A5F0 sub esp, 0x38
    ua = (c.ecx & 0xFF);
    Push(c, c.esi);  // 0075A5F5 push esi
    if (ua == 0) {  // 0075A5F6 jnz 0x0075A862
        Push(c, 0x82DDA8u);  // 0075A5FC push 0x82DDA8
        c.ecx = c.esp + 0xCu;  // 0075A601 lea ecx, [esp+0x0C]
        CallAt(c, 0x0011EB50, 0x0075A60A);  // 0075A605 call 0x0011EB50
        Push(c, 0x81F60Cu);  // 0075A60A push 0x81F60C
        c.ecx = c.esp + 0x8u;  // 0075A60F lea ecx, [esp+0x08]
        W32(c.esp + 0x48u, 0x0u);  // 0075A613 mov dword ptr [esp+0x48], 0x00
        CallAt(c, 0x0011EB50, 0x0075A620);  // 0075A61B call 0x0011EB50
        Push(c, 0x0u);  // 0075A620 push 0x00
        Push(c, 0x0u);  // 0075A622 push 0x00
        c.eax = c.esp + 0x10u;  // 0075A624 lea eax, [esp+0x10]
        Push(c, c.eax);  // 0075A628 push eax
        c.ecx = c.esp + 0x10u;  // 0075A629 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 0075A62D push ecx
        W8(c.esp + 0x54u, uint8_t(0x1u));  // 0075A62E mov byte ptr [esp+0x54], 0x01
        CallAt(c, R32(0x9221CCu), 0x0075A639);  // 0075A633 call [0x009221CC]
        c.esi = c.eax;  // 0075A639 mov esi, eax
        c.esp = c.esp + 0x10u;  // 0075A63B add esp, 0x10
        if (c.esi == 0xFFFFFFFFu) {  // 0075A641 jnz 0x0075A645
            c.esi = 0u;  // 0075A643 xor esi, esi
        }
        c.ecx = c.esp + 0x4u;  // 0075A645 lea ecx, [esp+0x04]
        W8(c.esp + 0x44u, uint8_t(0x0u));  // 0075A649 mov byte ptr [esp+0x44], 0x00
        CallAt(c, 0x0011D640, 0x0075A653);  // 0075A64E call 0x0011D640
        c.ecx = c.esp + 0x8u;  // 0075A653 lea ecx, [esp+0x08]
        W32(c.esp + 0x44u, 0xFFFFFFFFu);  // 0075A657 mov dword ptr [esp+0x44], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x0075A664);  // 0075A65F call 0x0011D640
        c.edx = c.esp + 0x24u;  // 0075A664 lea edx, [esp+0x24]
        Push(c, c.esi);  // 0075A668 push esi
        Push(c, c.edx);  // 0075A669 push edx
        CallAt(c, R32(0x922AC0u), 0x0075A670);  // 0075A66A call [0x00922AC0]
        c.ecx = R32(c.eax);  // 0075A670 mov ecx, [eax]
        W32(c.esp + 0x14u, c.ecx);  // 0075A672 mov [esp+0x14], ecx
        c.edx = R32(c.eax + 0x4u);  // 0075A676 mov edx, [eax+0x04]
        W32(c.esp + 0x18u, c.edx);  // 0075A679 mov [esp+0x18], edx
        c.eax = R32(c.eax + 0x8u);  // 0075A67D mov eax, [eax+0x08]
        c.ecx = c.esp + 0x38u;  // 0075A680 lea ecx, [esp+0x38]
        Push(c, c.esi);  // 0075A684 push esi
        Push(c, c.ecx);  // 0075A685 push ecx
        W32(c.esp + 0x24u, c.eax);  // 0075A686 mov [esp+0x24], eax
        CallAt(c, R32(0x922AB8u), 0x0075A690);  // 0075A68A call [0x00922AB8]
        c.edx = R32(c.eax);  // 0075A690 mov edx, [eax]
        W32(c.esp + 0x28u, c.edx);  // 0075A692 mov [esp+0x28], edx
        c.ecx = R32(c.eax + 0x4u);  // 0075A696 mov ecx, [eax+0x04]
        W32(c.esp + 0x2Cu, c.ecx);  // 0075A699 mov [esp+0x2C], ecx
        c.edx = R32(c.eax + 0x8u);  // 0075A69D mov edx, [eax+0x08]
        c.eax = R32(0x922030u);  // 0075A6A0 mov eax, [0x00922030]
        Push(c, 0x1u);  // 0075A6A5 push 0x01
        W32(c.esp + 0x34u, c.edx);  // 0075A6A7 mov [esp+0x34], edx
        c.eax = R32(c.eax + 0x848u);  // 0075A6AB mov eax, [eax+0x848]
        c.ecx = c.esp + 0x20u;  // 0075A6B1 lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 0075A6B5 push ecx
        c.edx = c.esp + 0x30u;  // 0075A6B6 lea edx, [esp+0x30]
        Push(c, c.edx);  // 0075A6BA push edx
        Push(c, c.eax);  // 0075A6BB push eax
        CallAt(c, R32(0x9226F8u), 0x0075A6C2);  // 0075A6BC call [0x009226F8]
        c.esp = c.esp + 0x20u;  // 0075A6C2 add esp, 0x20
        Push(c, 0x82DDA8u);  // 0075A6C5 push 0x82DDA8
        c.ecx = c.esp + 0x8u;  // 0075A6CA lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x0075A6D3);  // 0075A6CE call 0x0011EB50
        Push(c, 0x81F5F8u);  // 0075A6D3 push 0x81F5F8
        c.ecx = c.esp + 0xCu;  // 0075A6D8 lea ecx, [esp+0x0C]
        W32(c.esp + 0x48u, 0x2u);  // 0075A6DC mov dword ptr [esp+0x48], 0x02
        CallAt(c, 0x0011EB50, 0x0075A6E9);  // 0075A6E4 call 0x0011EB50
        Push(c, 0x0u);  // 0075A6E9 push 0x00
        Push(c, 0x0u);  // 0075A6EB push 0x00
        c.eax = c.esp + 0xCu;  // 0075A6ED lea eax, [esp+0x0C]
        Push(c, c.eax);  // 0075A6F1 push eax
        c.ecx = c.esp + 0x14u;  // 0075A6F2 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0075A6F6 push ecx
        W8(c.esp + 0x54u, uint8_t(0x3u));  // 0075A6F7 mov byte ptr [esp+0x54], 0x03
        CallAt(c, R32(0x9221CCu), 0x0075A702);  // 0075A6FC call [0x009221CC]
        c.esi = c.eax;  // 0075A702 mov esi, eax
        c.esp = c.esp + 0x10u;  // 0075A704 add esp, 0x10
        if (c.esi == 0xFFFFFFFFu) {  // 0075A70A jnz 0x0075A70E
            c.esi = 0u;  // 0075A70C xor esi, esi
        }
        c.ecx = c.esp + 0x8u;  // 0075A70E lea ecx, [esp+0x08]
        W8(c.esp + 0x44u, uint8_t(0x2u));  // 0075A712 mov byte ptr [esp+0x44], 0x02
        CallAt(c, 0x0011D640, 0x0075A71C);  // 0075A717 call 0x0011D640
        c.ecx = c.esp + 0x4u;  // 0075A71C lea ecx, [esp+0x04]
        W32(c.esp + 0x44u, 0xFFFFFFFFu);  // 0075A720 mov dword ptr [esp+0x44], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x0075A72D);  // 0075A728 call 0x0011D640
        c.edx = c.esp + 0x30u;  // 0075A72D lea edx, [esp+0x30]
        Push(c, c.esi);  // 0075A731 push esi
        Push(c, c.edx);  // 0075A732 push edx
        CallAt(c, R32(0x922AC0u), 0x0075A739);  // 0075A733 call [0x00922AC0]
        c.ecx = R32(c.eax);  // 0075A739 mov ecx, [eax]
        W32(c.esp + 0x20u, c.ecx);  // 0075A73B mov [esp+0x20], ecx
        c.edx = R32(c.eax + 0x4u);  // 0075A73F mov edx, [eax+0x04]
        W32(c.esp + 0x24u, c.edx);  // 0075A742 mov [esp+0x24], edx
        c.eax = R32(c.eax + 0x8u);  // 0075A746 mov eax, [eax+0x08]
        c.ecx = c.esp + 0x2Cu;  // 0075A749 lea ecx, [esp+0x2C]
        Push(c, c.esi);  // 0075A74D push esi
        Push(c, c.ecx);  // 0075A74E push ecx
        W32(c.esp + 0x30u, c.eax);  // 0075A74F mov [esp+0x30], eax
        CallAt(c, R32(0x922AB8u), 0x0075A759);  // 0075A753 call [0x00922AB8]
        c.edx = R32(c.eax);  // 0075A759 mov edx, [eax]
        W32(c.esp + 0x1Cu, c.edx);  // 0075A75B mov [esp+0x1C], edx
        c.ecx = R32(c.eax + 0x4u);  // 0075A75F mov ecx, [eax+0x04]
        W32(c.esp + 0x20u, c.ecx);  // 0075A762 mov [esp+0x20], ecx
        c.edx = R32(c.eax + 0x8u);  // 0075A766 mov edx, [eax+0x08]
        c.eax = R32(0x922030u);  // 0075A769 mov eax, [0x00922030]
        Push(c, 0x1u);  // 0075A76E push 0x01
        W32(c.esp + 0x28u, c.edx);  // 0075A770 mov [esp+0x28], edx
        c.eax = R32(c.eax + 0x908u);  // 0075A774 mov eax, [eax+0x908]
        c.ecx = c.esp + 0x2Cu;  // 0075A77A lea ecx, [esp+0x2C]
        Push(c, c.ecx);  // 0075A77E push ecx
        c.edx = c.esp + 0x24u;  // 0075A77F lea edx, [esp+0x24]
        Push(c, c.edx);  // 0075A783 push edx
        Push(c, c.eax);  // 0075A784 push eax
        CallAt(c, R32(0x9226F8u), 0x0075A78B);  // 0075A785 call [0x009226F8]
        c.esp = c.esp + 0x20u;  // 0075A78B add esp, 0x20
        Push(c, 0x82DDA8u);  // 0075A78E push 0x82DDA8
        c.ecx = c.esp + 0x8u;  // 0075A793 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x0075A79C);  // 0075A797 call 0x0011EB50
        Push(c, 0x81EA70u);  // 0075A79C push 0x81EA70
        c.ecx = c.esp + 0xCu;  // 0075A7A1 lea ecx, [esp+0x0C]
        W32(c.esp + 0x48u, 0x4u);  // 0075A7A5 mov dword ptr [esp+0x48], 0x04
        CallAt(c, 0x0011EB50, 0x0075A7B2);  // 0075A7AD call 0x0011EB50
        Push(c, 0x0u);  // 0075A7B2 push 0x00
        Push(c, 0x0u);  // 0075A7B4 push 0x00
        c.eax = c.esp + 0xCu;  // 0075A7B6 lea eax, [esp+0x0C]
        Push(c, c.eax);  // 0075A7BA push eax
        c.ecx = c.esp + 0x14u;  // 0075A7BB lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0075A7BF push ecx
        W8(c.esp + 0x54u, uint8_t(0x5u));  // 0075A7C0 mov byte ptr [esp+0x54], 0x05
        CallAt(c, R32(0x9221CCu), 0x0075A7CB);  // 0075A7C5 call [0x009221CC]
        c.esi = c.eax;  // 0075A7CB mov esi, eax
        c.esp = c.esp + 0x10u;  // 0075A7CD add esp, 0x10
        if (c.esi == 0xFFFFFFFFu) {  // 0075A7D3 jnz 0x0075A7D7
            c.esi = 0u;  // 0075A7D5 xor esi, esi
        }
        c.ecx = c.esp + 0x8u;  // 0075A7D7 lea ecx, [esp+0x08]
        W8(c.esp + 0x44u, uint8_t(0x4u));  // 0075A7DB mov byte ptr [esp+0x44], 0x04
        CallAt(c, 0x0011D640, 0x0075A7E5);  // 0075A7E0 call 0x0011D640
        c.ecx = c.esp + 0x4u;  // 0075A7E5 lea ecx, [esp+0x04]
        W32(c.esp + 0x44u, 0xFFFFFFFFu);  // 0075A7E9 mov dword ptr [esp+0x44], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x0075A7F6);  // 0075A7F1 call 0x0011D640
        c.edx = c.esp + 0x30u;  // 0075A7F6 lea edx, [esp+0x30]
        Push(c, c.esi);  // 0075A7FA push esi
        Push(c, c.edx);  // 0075A7FB push edx
        CallAt(c, R32(0x922AB8u), 0x0075A802);  // 0075A7FC call [0x00922AB8]
        c.ecx = R32(c.eax);  // 0075A802 mov ecx, [eax]
        W32(c.esp + 0x20u, c.ecx);  // 0075A804 mov [esp+0x20], ecx
        c.edx = R32(c.eax + 0x4u);  // 0075A808 mov edx, [eax+0x04]
        W32(c.esp + 0x24u, c.edx);  // 0075A80B mov [esp+0x24], edx
        c.edx = R32(0x922044u);  // 0075A80F mov edx, [0x00922044]
        c.eax = R32(c.eax + 0x8u);  // 0075A815 mov eax, [eax+0x08]
        c.ecx = c.esp + 0x20u;  // 0075A818 lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 0075A81C push ecx
        Push(c, c.edx);  // 0075A81D push edx
        W32(c.esp + 0x30u, c.eax);  // 0075A81E mov [esp+0x30], eax
        CallAt(c, R32(0x9227F4u), 0x0075A828);  // 0075A822 call [0x009227F4]
        c.eax = c.esp + 0x40u;  // 0075A828 lea eax, [esp+0x40]
        Push(c, c.esi);  // 0075A82C push esi
        Push(c, c.eax);  // 0075A82D push eax
        CallAt(c, R32(0x922AC0u), 0x0075A834);  // 0075A82E call [0x00922AC0]
        c.ecx = R32(c.eax);  // 0075A834 mov ecx, [eax]
        W32(c.esp + 0x30u, c.ecx);  // 0075A836 mov [esp+0x30], ecx
        c.edx = R32(c.eax + 0x4u);  // 0075A83A mov edx, [eax+0x04]
        W32(c.esp + 0x34u, c.edx);  // 0075A83D mov [esp+0x34], edx
        c.edx = R32(0x922044u);  // 0075A841 mov edx, [0x00922044]
        c.eax = R32(c.eax + 0x8u);  // 0075A847 mov eax, [eax+0x08]
        c.ecx = c.esp + 0x30u;  // 0075A84A lea ecx, [esp+0x30]
        Push(c, c.ecx);  // 0075A84E push ecx
        Push(c, c.edx);  // 0075A84F push edx
        W32(c.esp + 0x40u, c.eax);  // 0075A850 mov [esp+0x40], eax
        CallAt(c, R32(0x9227FCu), 0x0075A85A);  // 0075A854 call [0x009227FC]
        c.eax = R32(0x922030u);  // 0075A85A mov eax, [0x00922030]
        c.esp = c.esp + 0x20u;  // 0075A85F add esp, 0x20
    }
    if (c.eax != 0) {  // 0075A864 jz 0x0075A86B
        c.eax = c.eax + 0x4u;  // 0075A866 add eax, 0x04
        goto loc_0075A86D;  // 0075A869 jmp 0x0075A86D
    }
    c.eax = 0u;  // 0075A86B xor eax, eax
loc_0075A86D:
    c.esi = R32(c.eax);  // 0075A86D mov esi, [eax]
    Push(c, 0xCu);  // 0075A86F push 0x0C
    CallAt(c, R32(0x922928u), 0x0075A877);  // 0075A871 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0075A877 add esp, 0x04
    if (c.eax != 0) {  // 0075A87C jz 0x0075A890
        W32(c.eax, 0x7F5BA0u);  // 0075A87E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x7597F0u);  // 0075A884 mov dword ptr [eax+0x04], 0x7597F0
        W32(c.eax + 0x8u, c.esi);  // 0075A88B mov [eax+0x08], esi
        goto loc_0075A892;  // 0075A88E jmp 0x0075A892
    }
    c.eax = 0u;  // 0075A890 xor eax, eax
loc_0075A892:
    Push(c, 0x0u);  // 0075A892 push 0x00
    Push(c, c.eax);  // 0075A894 push eax
    Push(c, c.esi);  // 0075A895 push esi
    Push(c, 0x0u);  // 0075A896 push 0x00
    Push(c, 0x0u);  // 0075A898 push 0x00
    Push(c, 0x0u);  // 0075A89A push 0x00
    CallAt(c, R32(0x92216Cu), 0x0075A8A2);  // 0075A89C call [0x0092216C]
    c.ecx = R32(c.esp + 0x54u);  // 0075A8A2 mov ecx, [esp+0x54]
    c.esp = c.esp + 0x18u;  // 0075A8A6 add esp, 0x18
    c.esi = Pop(c);  // 0075A8A9 pop esi
    W32(c.fs_base, c.ecx);  // 0075A8AA mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x44u;  // 0075A8B1 add esp, 0x44
    return Ret(c);  // 0075A8B4 ret
}

// Bro_eilendorf__spawn_cemetary_guys (0075CA20): calls Scr_HashName ("eilendorf::spawn_cemetary_guys"), the script interface's GScr_GetEntVar, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_eilendorf_KillGroup ("road_germans"); sets to 1 the byte +0x90C of an object it holds (the level object for a notify); threads of BroLvl_eilendorf_Event6Cemetery
void Bro_eilendorf__spawn_cemetary_guys(X86Context& c) {
    Push(c, c.ecx);  // 0075CA20 push ecx
    Push(c, c.esi);  // 0075CA21 push esi
    c.eax = c.esp + 0x4u;  // 0075CA22 lea eax, [esp+0x04]
    Push(c, 0x81E118u);  // 0075CA26 push 0x81E118
    Push(c, c.eax);  // 0075CA2B push eax
    CallAt(c, 0x0011D890, 0x0075CA31);  // 0075CA2C call 0x0011D890
    c.eax = R32(c.eax);  // 0075CA31 mov eax, [eax]
    c.ecx = R32(c.esp + 0x14u);  // 0075CA33 mov ecx, [esp+0x14]
    Push(c, c.eax);  // 0075CA37 push eax
    Push(c, 0xE2A210CFu);  // 0075CA38 push 0xE2A210CF
    Push(c, c.ecx);  // 0075CA3D push ecx
    CallAt(c, R32(0x9221C0u), 0x0075CA44);  // 0075CA3E call [0x009221C0]
    c.eax = R32(0x922030u);  // 0075CA44 mov eax, [0x00922030]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x90Cu)));  // 0075CA49 mov cl, byte ptr [eax+0x90C]
    c.esp = c.esp + 0x14u;  // 0075CA4F add esp, 0x14
    if ((c.ecx & 0xFF) != 0) goto loc_0075CA9C;  // 0075CA54 jnz 0x0075CA9C
    c.esi = R32(c.eax + 0x4u);  // 0075CA56 mov esi, [eax+0x04]
    Push(c, 0xCu);  // 0075CA59 push 0x0C
    CallAt(c, R32(0x922928u), 0x0075CA61);  // 0075CA5B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0075CA61 add esp, 0x04
    if (c.eax != 0) {  // 0075CA66 jz 0x0075CA7A
        W32(c.eax, 0x7F5BA0u);  // 0075CA68 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x75BD10u);  // 0075CA6E mov dword ptr [eax+0x04], 0x75BD10
        W32(c.eax + 0x8u, c.esi);  // 0075CA75 mov [eax+0x08], esi
        goto loc_0075CA7C;  // 0075CA78 jmp 0x0075CA7C
    }
    c.eax = 0u;  // 0075CA7A xor eax, eax
loc_0075CA7C:
    Push(c, 0x0u);  // 0075CA7C push 0x00
    Push(c, c.eax);  // 0075CA7E push eax
    Push(c, c.esi);  // 0075CA7F push esi
    Push(c, 0x0u);  // 0075CA80 push 0x00
    Push(c, 0x0u);  // 0075CA82 push 0x00
    Push(c, 0x0u);  // 0075CA84 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0075CA8C);  // 0075CA86 call [0x0092216C]
    c.edx = R32(0x922030u);  // 0075CA8C mov edx, [0x00922030]
    c.esp = c.esp + 0x18u;  // 0075CA92 add esp, 0x18
    W8(c.edx + 0x90Cu, uint8_t(0x1u));  // 0075CA95 mov byte ptr [edx+0x90C], 0x01
loc_0075CA9C:
    Push(c, c.ecx);  // 0075CA9C push ecx
    c.ecx = c.esp;  // 0075CA9D mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0075CA9F mov [esp+0x08], esp
    Push(c, 0x8201BCu);  // 0075CAA3 push 0x8201BC
    CallAt(c, 0x0011EB50, 0x0075CAAD);  // 0075CAA8 call 0x0011EB50
    CallAt(c, 0x00749AE0, 0x0075CAB2);  // 0075CAAD call 0x00749AE0
    c.esp = c.esp + 0x4u;  // 0075CAB2 add esp, 0x04
    c.esi = Pop(c);  // 0075CAB5 pop esi
    c.ecx = Pop(c);  // 0075CAB6 pop ecx
    return Ret(c);  // 0075CAB7 ret
}

// LevelScript_eilendorf_Main (0075E680): calls Scr_Alloc, 0x75FB90, Scr_Alloc, anim_wad_Anim_Ctor_PROLOGUE, the script interface's GScr_GetLevelEnt8Handle, the script interface's GScr_GetPlayerHandle, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread ("InternalMain", "entrypoint.inl"); threads of LevelScript_eilendorf_InternalMain; in an SEH frame, its script strings released
void LevelScript_eilendorf_Main(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0075E680 push 0xFFFFFFFF
    Push(c, 0x367830u);  // 0075E682 push 0x367830
    c.eax = R32(c.fs_base);  // 0075E687 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0075E68D push eax
    W32(c.fs_base, c.esp);  // 0075E68E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0075E695 push ecx
    Push(c, 0x4u);  // 0075E696 push 0x04
    Push(c, 0x9B8u);  // 0075E698 push 0x9B8
    CallAt(c, 0x002FB3D0, 0x0075E6A2);  // 0075E69D call 0x002FB3D0
    c.esp = c.esp + 0x8u;  // 0075E6A2 add esp, 0x08
    W32(c.esp, c.eax);  // 0075E6A5 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 0075E6AA mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 0075E6B2 jz 0x0075E6BD
        c.ecx = c.eax;  // 0075E6B4 mov ecx, eax
        CallAt(c, 0x0075FB90, 0x0075E6BB);  // 0075E6B6 call 0x0075FB90
        goto loc_0075E6BF;  // 0075E6BB jmp 0x0075E6BF
    }
    c.eax = 0u;  // 0075E6BD xor eax, eax
loc_0075E6BF:
    Push(c, c.esi);  // 0075E6BF push esi
    Push(c, 0x4u);  // 0075E6C0 push 0x04
    Push(c, 0x19Cu);  // 0075E6C2 push 0x19C
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0075E6C7 mov dword ptr [esp+0x18], 0xFFFFFFFF
    W32(0x922038u, c.eax);  // 0075E6CF mov [0x00922038], eax
    W32(0x922030u, c.eax);  // 0075E6D4 mov [0x00922030], eax
    W32(0x922EF8u, c.eax);  // 0075E6D9 mov [0x00922EF8], eax
    W32(0x922EE0u, c.eax);  // 0075E6DE mov [0x00922EE0], eax
    CallAt(c, 0x002FB3D0, 0x0075E6E8);  // 0075E6E3 call 0x002FB3D0
    c.esi = c.eax;  // 0075E6E8 mov esi, eax
    c.esp = c.esp + 0x8u;  // 0075E6EA add esp, 0x08
    W32(c.esp + 0x4u, c.esi);  // 0075E6ED mov [esp+0x04], esi
    ua = c.esi;
    W32(c.esp + 0x10u, 0x1u);  // 0075E6F3 mov dword ptr [esp+0x10], 0x01
    if (ua != 0) {  // 0075E6FB jz 0x0075E70E
        c.ecx = c.esi;  // 0075E6FD mov ecx, esi
        CallAt(c, 0x0045D710, 0x0075E704);  // 0075E6FF call 0x0045D710
        W32(c.esi, 0x81F818u);  // 0075E704 mov dword ptr [esi], 0x81F818
        c.eax = c.esi;  // 0075E70A mov eax, esi
        goto loc_0075E710;  // 0075E70C jmp 0x0075E710
    }
    c.eax = 0u;  // 0075E70E xor eax, eax
loc_0075E710:
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0075E710 mov dword ptr [esp+0x10], 0xFFFFFFFF
    W32(0x92203Cu, c.eax);  // 0075E718 mov [0x0092203C], eax
    W32(0x922034u, c.eax);  // 0075E71D mov [0x00922034], eax
    W32(0x922EFCu, c.eax);  // 0075E722 mov [0x00922EFC], eax
    W32(0x922EE4u, c.eax);  // 0075E727 mov [0x00922EE4], eax
    CallAt(c, R32(0x9229ECu), 0x0075E732);  // 0075E72C call [0x009229EC]
    c.ecx = R32(0x922038u);  // 0075E732 mov ecx, [0x00922038]
    W32(c.ecx + 0x4u, c.eax);  // 0075E738 mov [ecx+0x04], eax
    CallAt(c, R32(0x9229F0u), 0x0075E741);  // 0075E73B call [0x009229F0]
    Push(c, 0xCu);  // 0075E741 push 0x0C
    W32(0x922EECu, c.eax);  // 0075E743 mov [0x00922EEC], eax
    W32(0x9236DCu, c.eax);  // 0075E748 mov [0x009236DC], eax
    W32(0x922044u, c.eax);  // 0075E74D mov [0x00922044], eax
    CallAt(c, R32(0x922928u), 0x0075E758);  // 0075E752 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0075E758 add esp, 0x04
    ua = c.eax;
    c.esi = Pop(c);  // 0075E75D pop esi
    if (ua == 0) goto loc_0075E785;  // 0075E75E jz 0x0075E785
    c.ecx = R32(0x922038u);  // 0075E760 mov ecx, [0x00922038]
    if (c.ecx != 0) {  // 0075E768 jz 0x0075E76F
        c.ecx = c.ecx + 0x4u;  // 0075E76A add ecx, 0x04
        goto loc_0075E771;  // 0075E76D jmp 0x0075E771
    }
    c.ecx = 0u;  // 0075E76F xor ecx, ecx
loc_0075E771:
    W32(c.eax, 0x7F5BA0u);  // 0075E771 mov dword ptr [eax], 0x7F5BA0
    W32(c.eax + 0x4u, 0x75E540u);  // 0075E777 mov dword ptr [eax+0x04], 0x75E540
    c.edx = R32(c.ecx);  // 0075E77E mov edx, [ecx]
    W32(c.eax + 0x8u, c.edx);  // 0075E780 mov [eax+0x08], edx
    goto loc_0075E787;  // 0075E783 jmp 0x0075E787
loc_0075E785:
    c.eax = 0u;  // 0075E785 xor eax, eax
loc_0075E787:
    c.ecx = R32(0x922038u);  // 0075E787 mov ecx, [0x00922038]
    c.ecx = R32(c.ecx + 0x4u);  // 0075E78D mov ecx, [ecx+0x04]
    Push(c, 0x1u);  // 0075E790 push 0x01
    Push(c, c.eax);  // 0075E792 push eax
    Push(c, c.ecx);  // 0075E793 push ecx
    Push(c, 0x7F8B1Cu);  // 0075E794 push 0x7F8B1C
    Push(c, 0x0u);  // 0075E799 push 0x00
    Push(c, 0x7F8B0Cu);  // 0075E79B push 0x7F8B0C
    CallAt(c, R32(0x92216Cu), 0x0075E7A6);  // 0075E7A0 call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 0075E7A6 mov ecx, [esp+0x1C]
    W32(0x9229D8u, c.eax);  // 0075E7AA mov [0x009229D8], eax
    W32(c.fs_base, c.ecx);  // 0075E7AF mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 0075E7B6 add esp, 0x28
    return Ret(c);  // 0075E7B9 ret
}

// AeThreadFunctor4_ent_i_ent_hash_Invoke_EILEDORF (0075EBB0): calls a call through [ecx+0x04]
void AeThreadFunctor4_ent_i_ent_hash_Invoke_EILEDORF(X86Context& c) {
    c.eax = R32(c.ecx + 0x14u);  // 0075EBB0 mov eax, [ecx+0x14]
    c.edx = R32(c.ecx + 0x10u);  // 0075EBB3 mov edx, [ecx+0x10]
    Push(c, c.eax);  // 0075EBB6 push eax
    Push(c, c.ecx);  // 0075EBB7 push ecx
    c.eax = c.esp;  // 0075EBB8 mov eax, esp
    W32(c.eax, c.edx);  // 0075EBBA mov [eax], edx
    c.eax = R32(c.ecx + 0xCu);  // 0075EBBC mov eax, [ecx+0x0C]
    c.edx = R32(c.ecx + 0x8u);  // 0075EBBF mov edx, [ecx+0x08]
    Push(c, c.eax);  // 0075EBC2 push eax
    Push(c, c.ecx);  // 0075EBC3 push ecx
    c.eax = c.esp;  // 0075EBC4 mov eax, esp
    W32(c.eax, c.edx);  // 0075EBC6 mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x0075EBCB);  // 0075EBC8 call [ecx+0x04]
    c.esp = c.esp + 0x10u;  // 0075EBCB add esp, 0x10
    return Ret(c);  // 0075EBCE ret
}

// BroLvl_eiledorf_Level_Ctor (0075FB90): calls util_wad_Level_Ctor_PROLOGUE, HashMap_Ctor_PROLOGUE_4 (3 times), HashMap_Ctor_PROLOGUE; sets to 1 the byte +0x20 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_eiledorf_Level_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0075FB90 push 0xFFFFFFFF
    Push(c, 0x367920u);  // 0075FB92 push 0x367920
    c.eax = R32(c.fs_base);  // 0075FB97 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0075FB9D push eax
    W32(c.fs_base, c.esp);  // 0075FB9E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0075FBA5 sub esp, 0x08
    Push(c, c.esi);  // 0075FBA8 push esi
    c.esi = c.ecx;  // 0075FBA9 mov esi, ecx
    Push(c, c.edi);  // 0075FBAB push edi
    W32(c.esp + 0xCu, c.esi);  // 0075FBAC mov [esp+0x0C], esi
    CallAt(c, 0x00465BD0, 0x0075FBB5);  // 0075FBB0 call 0x00465BD0
    W32(c.esi, 0x820538u);  // 0075FBB5 mov dword ptr [esi], 0x820538
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0075FBBB mov al, byte ptr [0x00922ED0]
    W8(c.esi + 0x83Du, uint8_t((c.eax & 0xFF)));  // 0075FBC0 mov byte ptr [esi+0x83D], al
    c.edi = 0u;  // 0075FBC6 xor edi, edi
    W32(c.esi + 0x840u, c.edi);  // 0075FBC8 mov [esi+0x840], edi
    W32(c.esi + 0x844u, c.edi);  // 0075FBCE mov [esi+0x844], edi
    W32(c.esi + 0x848u, c.edi);  // 0075FBD4 mov [esi+0x848], edi
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0075FBDA mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x84Cu, uint8_t((c.ecx & 0xFF)));  // 0075FBE0 mov byte ptr [esi+0x84C], cl
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 0075FBE6 mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0x84Du, uint8_t((c.edx & 0xFF)));  // 0075FBEC mov byte ptr [esi+0x84D], dl
    c.eax = R32(0x922EC0u);  // 0075FBF2 mov eax, [0x00922EC0]
    W32(c.esi + 0x850u, c.eax);  // 0075FBF7 mov [esi+0x850], eax
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0075FBFD mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x854u, uint8_t((c.ecx & 0xFF)));  // 0075FC03 mov byte ptr [esi+0x854], cl
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 0075FC09 mov dl, byte ptr [0x00922ED0]
    c.eax = c.esp + 0xBu;  // 0075FC0F lea eax, [esp+0x0B]
    W8(c.esi + 0x855u, uint8_t((c.edx & 0xFF)));  // 0075FC13 mov byte ptr [esi+0x855], dl
    Push(c, c.eax);  // 0075FC19 push eax
    c.edx = c.esp + 0xFu;  // 0075FC1A lea edx, [esp+0x0F]
    c.ecx = c.esi + 0x858u;  // 0075FC1E lea ecx, [esi+0x858]
    Push(c, c.edx);  // 0075FC24 push edx
    W32(c.esp + 0x20u, c.edi);  // 0075FC25 mov [esp+0x20], edi
    CallAt(c, 0x0045FA30, 0x0075FC2E);  // 0075FC29 call 0x0045FA30
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0075FC2E mov al, byte ptr [0x00922ED0]
    W8(c.esi + 0x884u, uint8_t((c.eax & 0xFF)));  // 0075FC33 mov byte ptr [esi+0x884], al
    LoadSS(c, 0, R32(0x922EACu));  // 0075FC39 movss xmm0, dword ptr [0x00922EAC]
    W32(c.esi + 0x888u, c.xmm[0].u[0]);  // 0075FC41 movss [esi+0x888], xmm0
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0075FC49 mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x88Cu, uint8_t((c.ecx & 0xFF)));  // 0075FC4F mov byte ptr [esi+0x88C], cl
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 0075FC55 mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0x88Du, uint8_t((c.edx & 0xFF)));  // 0075FC5B mov byte ptr [esi+0x88D], dl
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0075FC61 mov al, byte ptr [0x00922ED0]
    W8(c.esi + 0x894u, uint8_t((c.eax & 0xFF)));  // 0075FC66 mov byte ptr [esi+0x894], al
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0075FC6C mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x895u, uint8_t((c.ecx & 0xFF)));  // 0075FC72 mov byte ptr [esi+0x895], cl
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 0075FC78 mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0x896u, uint8_t((c.edx & 0xFF)));  // 0075FC7E mov byte ptr [esi+0x896], dl
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0075FC84 mov al, byte ptr [0x00922ED0]
    W8(c.esi + 0x897u, uint8_t((c.eax & 0xFF)));  // 0075FC89 mov byte ptr [esi+0x897], al
    W32(c.esi + 0x898u, c.edi);  // 0075FC8F mov [esi+0x898], edi
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0075FC95 mov cl, byte ptr [0x00922ED0]
    c.edx = c.esp + 0xBu;  // 0075FC9B lea edx, [esp+0x0B]
    Push(c, c.edx);  // 0075FC9F push edx
    c.eax = c.esp + 0xFu;  // 0075FCA0 lea eax, [esp+0x0F]
    W8(c.esi + 0x89Cu, uint8_t((c.ecx & 0xFF)));  // 0075FCA4 mov byte ptr [esi+0x89C], cl
    c.ecx = c.esi + 0x8A0u;  // 0075FCAA lea ecx, [esi+0x8A0]
    Push(c, c.eax);  // 0075FCB0 push eax
    W8(c.esp + 0x20u, uint8_t(0x1u));  // 0075FCB1 mov byte ptr [esp+0x20], 0x01
    CallAt(c, 0x0045FA30, 0x0075FCBB);  // 0075FCB6 call 0x0045FA30
    W32(c.esi + 0x8CCu, c.edi);  // 0075FCBB mov [esi+0x8CC], edi
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0075FCC1 mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x8D0u, uint8_t((c.ecx & 0xFF)));  // 0075FCC7 mov byte ptr [esi+0x8D0], cl
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 0075FCCD mov dl, byte ptr [0x00922ED0]
    c.eax = c.esp + 0xBu;  // 0075FCD3 lea eax, [esp+0x0B]
    W8(c.esi + 0x8D1u, uint8_t((c.edx & 0xFF)));  // 0075FCD7 mov byte ptr [esi+0x8D1], dl
    Push(c, c.eax);  // 0075FCDD push eax
    c.edx = c.esp + 0xFu;  // 0075FCDE lea edx, [esp+0x0F]
    c.ecx = c.esi + 0x8D4u;  // 0075FCE2 lea ecx, [esi+0x8D4]
    Push(c, c.edx);  // 0075FCE8 push edx
    W8(c.esp + 0x20u, uint8_t(0x2u));  // 0075FCE9 mov byte ptr [esp+0x20], 0x02
    CallAt(c, 0x0045FA30, 0x0075FCF3);  // 0075FCEE call 0x0045FA30
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0075FCF3 mov al, byte ptr [0x00922ED0]
    W8(c.esi + 0x8FCu, uint8_t((c.eax & 0xFF)));  // 0075FCF8 mov byte ptr [esi+0x8FC], al
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0075FCFE mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x904u, uint8_t((c.ecx & 0xFF)));  // 0075FD04 mov byte ptr [esi+0x904], cl
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 0075FD0A mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0x905u, uint8_t((c.edx & 0xFF)));  // 0075FD10 mov byte ptr [esi+0x905], dl
    W32(c.esi + 0x908u, c.edi);  // 0075FD16 mov [esi+0x908], edi
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0075FD1C mov al, byte ptr [0x00922ED0]
    W8(c.esp + 0x18u, uint8_t(0x3u));  // 0075FD21 mov byte ptr [esp+0x18], 0x03
    W8(c.esi + 0x90Cu, uint8_t((c.eax & 0xFF)));  // 0075FD26 mov byte ptr [esi+0x90C], al
    c.edx = c.esp + 0xBu;  // 0075FD2C lea edx, [esp+0x0B]
    Push(c, c.edx);  // 0075FD30 push edx
    c.eax = c.esp + 0xFu;  // 0075FD31 lea eax, [esp+0x0F]
    c.ecx = c.esi + 0x910u;  // 0075FD35 lea ecx, [esi+0x910]
    Push(c, c.eax);  // 0075FD3B push eax
    CallAt(c, 0x0045F8B0, 0x0075FD41);  // 0075FD3C call 0x0045F8B0
    c.ecx = R32(0x922EC0u);  // 0075FD41 mov ecx, [0x00922EC0]
    W32(c.esi + 0x938u, c.ecx);  // 0075FD47 mov [esi+0x938], ecx
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 0075FD4D mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0x93Cu, uint8_t((c.edx & 0xFF)));  // 0075FD53 mov byte ptr [esi+0x93C], dl
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0075FD59 mov al, byte ptr [0x00922ED0]
    W8(c.esi + 0x93Du, uint8_t((c.eax & 0xFF)));  // 0075FD5E mov byte ptr [esi+0x93D], al
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0075FD64 mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x93Eu, uint8_t((c.ecx & 0xFF)));  // 0075FD6A mov byte ptr [esi+0x93E], cl
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 0075FD70 mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0x93Fu, uint8_t((c.edx & 0xFF)));  // 0075FD76 mov byte ptr [esi+0x93F], dl
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0075FD7C mov al, byte ptr [0x00922ED0]
    W8(c.esi + 0x940u, uint8_t((c.eax & 0xFF)));  // 0075FD81 mov byte ptr [esi+0x940], al
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0075FD87 mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x941u, uint8_t((c.ecx & 0xFF)));  // 0075FD8D mov byte ptr [esi+0x941], cl
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 0075FD93 mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0x942u, uint8_t((c.edx & 0xFF)));  // 0075FD99 mov byte ptr [esi+0x942], dl
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0075FD9F mov al, byte ptr [0x00922ED0]
    W8(c.esi + 0x943u, uint8_t((c.eax & 0xFF)));  // 0075FDA4 mov byte ptr [esi+0x943], al
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0075FDAA mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x944u, uint8_t((c.ecx & 0xFF)));  // 0075FDB0 mov byte ptr [esi+0x944], cl
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 0075FDB6 mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0x945u, uint8_t((c.edx & 0xFF)));  // 0075FDBC mov byte ptr [esi+0x945], dl
    W32(c.esi + 0x948u, c.edi);  // 0075FDC2 mov [esi+0x948], edi
    LoadSS(c, 0, R32(0x922EACu));  // 0075FDC8 movss xmm0, dword ptr [0x00922EAC]
    W32(c.esi + 0x950u, c.xmm[0].u[0]);  // 0075FDD0 movss [esi+0x950], xmm0
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0075FDD8 mov al, byte ptr [0x00922ED0]
    W8(c.esi + 0x958u, uint8_t((c.eax & 0xFF)));  // 0075FDDD mov byte ptr [esi+0x958], al
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0075FDE3 mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x959u, uint8_t((c.ecx & 0xFF)));  // 0075FDE9 mov byte ptr [esi+0x959], cl
    Push(c, c.edi);  // 0075FDEF push edi
    c.ecx = c.esi + 0x95Cu;  // 0075FDF0 lea ecx, [esi+0x95C]
    W8(c.esp + 0x1Cu, uint8_t(0x4u));  // 0075FDF6 mov byte ptr [esp+0x1C], 0x04
    CallAt(c, 0x0011D5D0, 0x0075FE00);  // 0075FDFB call 0x0011D5D0
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 0075FE00 mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0x960u, uint8_t((c.edx & 0xFF)));  // 0075FE06 mov byte ptr [esi+0x960], dl
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0075FE0C mov al, byte ptr [0x00922ED0]
    W8(c.esi + 0x961u, uint8_t((c.eax & 0xFF)));  // 0075FE11 mov byte ptr [esi+0x961], al
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0075FE17 mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x962u, uint8_t((c.ecx & 0xFF)));  // 0075FE1D mov byte ptr [esi+0x962], cl
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 0075FE23 mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0x963u, uint8_t((c.edx & 0xFF)));  // 0075FE29 mov byte ptr [esi+0x963], dl
    W32(c.esi + 0x964u, c.edi);  // 0075FE2F mov [esi+0x964], edi
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0075FE35 mov al, byte ptr [0x00922ED0]
    W8(c.esi + 0x968u, uint8_t((c.eax & 0xFF)));  // 0075FE3A mov byte ptr [esi+0x968], al
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0075FE40 mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x969u, uint8_t((c.ecx & 0xFF)));  // 0075FE46 mov byte ptr [esi+0x969], cl
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 0075FE4C mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0x96Au, uint8_t((c.edx & 0xFF)));  // 0075FE52 mov byte ptr [esi+0x96A], dl
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0075FE58 mov al, byte ptr [0x00922ED0]
    W8(c.esi + 0x96Bu, uint8_t((c.eax & 0xFF)));  // 0075FE5D mov byte ptr [esi+0x96B], al
    W32(c.esi + 0x96Cu, c.edi);  // 0075FE63 mov [esi+0x96C], edi
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0075FE69 mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x970u, uint8_t((c.ecx & 0xFF)));  // 0075FE6F mov byte ptr [esi+0x970], cl
    W32(c.esi + 0x974u, c.edi);  // 0075FE75 mov [esi+0x974], edi
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 0075FE7B mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0x978u, uint8_t((c.edx & 0xFF)));  // 0075FE81 mov byte ptr [esi+0x978], dl
    LoadSS(c, 0, R32(0x922EACu));  // 0075FE87 movss xmm0, dword ptr [0x00922EAC]
    W32(c.esi + 0x97Cu, c.xmm[0].u[0]);  // 0075FE8F movss [esi+0x97C], xmm0
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0075FE97 mov al, byte ptr [0x00922ED0]
    W8(c.esi + 0x980u, uint8_t((c.eax & 0xFF)));  // 0075FE9C mov byte ptr [esi+0x980], al
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0075FEA2 mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x988u, uint8_t((c.ecx & 0xFF)));  // 0075FEA8 mov byte ptr [esi+0x988], cl
    W32(c.esi + 0x98Cu, c.edi);  // 0075FEAE mov [esi+0x98C], edi
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 0075FEB4 mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0x994u, uint8_t((c.edx & 0xFF)));  // 0075FEBA mov byte ptr [esi+0x994], dl
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0075FEC0 mov al, byte ptr [0x00922ED0]
    W8(c.esi + 0x995u, uint8_t((c.eax & 0xFF)));  // 0075FEC5 mov byte ptr [esi+0x995], al
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0075FECB mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x996u, uint8_t((c.ecx & 0xFF)));  // 0075FED1 mov byte ptr [esi+0x996], cl
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 0075FED7 mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0x997u, uint8_t((c.edx & 0xFF)));  // 0075FEDD mov byte ptr [esi+0x997], dl
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0075FEE3 mov al, byte ptr [0x00922ED0]
    W8(c.esi + 0x998u, uint8_t((c.eax & 0xFF)));  // 0075FEE8 mov byte ptr [esi+0x998], al
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0075FEEE mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x999u, uint8_t((c.ecx & 0xFF)));  // 0075FEF4 mov byte ptr [esi+0x999], cl
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 0075FEFA mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0x99Au, uint8_t((c.edx & 0xFF)));  // 0075FF00 mov byte ptr [esi+0x99A], dl
    LoadSS(c, 0, R32(0x922EACu));  // 0075FF06 movss xmm0, dword ptr [0x00922EAC]
    W32(c.esi + 0x99Cu, c.xmm[0].u[0]);  // 0075FF0E movss [esi+0x99C], xmm0
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0075FF16 mov al, byte ptr [0x00922ED0]
    W8(c.esi + 0x9A0u, uint8_t((c.eax & 0xFF)));  // 0075FF1B mov byte ptr [esi+0x9A0], al
    W32(c.esi + 0x9A4u, c.edi);  // 0075FF21 mov [esi+0x9A4], edi
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0075FF27 mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x9A8u, uint8_t((c.ecx & 0xFF)));  // 0075FF2D mov byte ptr [esi+0x9A8], cl
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 0075FF33 mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0x9A9u, uint8_t((c.edx & 0xFF)));  // 0075FF39 mov byte ptr [esi+0x9A9], dl
    W32(c.esi + 0x9ACu, c.edi);  // 0075FF3F mov [esi+0x9AC], edi
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0075FF45 mov al, byte ptr [0x00922ED0]
    W8(c.esi + 0x9B0u, uint8_t((c.eax & 0xFF)));  // 0075FF4A mov byte ptr [esi+0x9B0], al
    c.ecx = R32(0x922EC0u);  // 0075FF50 mov ecx, [0x00922EC0]
    W32(c.esi + 0x9B4u, c.ecx);  // 0075FF56 mov [esi+0x9B4], ecx
    c.ecx = R32(c.esp + 0x10u);  // 0075FF5C mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 0075FF60 pop edi
    c.eax = c.esi;  // 0075FF61 mov eax, esi
    c.esi = Pop(c);  // 0075FF63 pop esi
    W32(c.fs_base, c.ecx);  // 0075FF64 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 0075FF6B add esp, 0x14
    return Ret(c);  // 0075FF6E ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0073D4F0) { decomp::BroLvl_eiledorf_IsLevelAnimTreeName(ctx); }
DECOMP_FUNC(0073D5B0) { decomp::BroLvl_eiledorf_SetOceanWaves(ctx); }
DECOMP_FUNC(0073D7D0) { decomp::BroLvl_eilendorf_InitZones(ctx); }
DECOMP_FUNC(0073DCF0) { decomp::BroLvl_eilendorf_ActivateCP265(ctx); }
DECOMP_FUNC(0073DDF0) { decomp::BroLvl_eilendorf_FlakvierlingsLeftLine(ctx); }
DECOMP_FUNC(0073EDA0) { decomp::Bro_eilendorf__event4_rally_area(ctx); }
DECOMP_FUNC(0073EF00) { decomp::BroLvl_eilendorf_CemeteryGates(ctx); }
DECOMP_FUNC(0073F340) { decomp::Bro_eilendorf__block_cemetery(ctx); }
DECOMP_FUNC(0073F390) { decomp::Bro_eilendorf__spawn_trench1_guys(ctx); }
DECOMP_FUNC(0073F3E0) { decomp::Bro_eilendorf__spawn_cemetary4(ctx); }
DECOMP_FUNC(0073F430) { decomp::Bro_eilendorf__spawn_cemetary5(ctx); }
DECOMP_FUNC(0073F480) { decomp::Bro_eilendorf__spawn_trench1b_guys(ctx); }
DECOMP_FUNC(0073F710) { decomp::Bro_eilendorf__north_trench_fight3_auto_on(ctx); }
DECOMP_FUNC(0073F770) { decomp::BroLvl_eiledorf_NotifyE855F446_Flag978(ctx); }
DECOMP_FUNC(0073F7A0) { decomp::BroLvl_eiledorf_NorthTrenchTrig4(ctx); }
DECOMP_FUNC(0073F7F0) { decomp::Bro_eilendorf__last_bunker_downstairs(ctx); }
DECOMP_FUNC(0073F840) { decomp::Bro_eilendorf__last_bunker_downstairs2(ctx); }
DECOMP_FUNC(0073FBA0) { decomp::Bro_eilendorf__left_nb_approach2(ctx); }
DECOMP_FUNC(0073FBF0) { decomp::Bro_eilendorf__right_nb_approach2(ctx); }
DECOMP_FUNC(00741DE0) { decomp::BroLvl_eilendorf_RaftPaddlers(ctx); }
DECOMP_FUNC(007421E0) { decomp::BroLvl_eilendorf_SetLod2Characters(ctx); }
DECOMP_FUNC(00742EC0) { decomp::BroLvl_eiledorf_FadeOutAndDestroyHud(ctx); }
DECOMP_FUNC(00742FE0) { decomp::LevelScript_eilendorf_AnimHandle_GetSet(ctx); }
DECOMP_FUNC(00743060) { decomp::LevelScript_eilendorf_AnimHandle_Lookup(ctx); }
DECOMP_FUNC(007430C0) { decomp::LevelScript_eilendorf_AnimHandle_SetIndex(ctx); }
DECOMP_FUNC(007431C0) { decomp::Scr_StartThread_ent_i_ent_hash_EILEDORF(ctx); }
DECOMP_FUNC(007432A0) { decomp::BroLvl_eiledorf_StartEntEntThread(ctx); }
DECOMP_FUNC(00743AF0) { decomp::BroLvl_eiledorf_StartFv1TriggerThreads(ctx); }
DECOMP_FUNC(007455B0) { decomp::BroLvl_eilendorf_SmokeFire(ctx); }
DECOMP_FUNC(00745628) { decomp::BroLvl_eiledorf_SmokePlumeLoop(ctx); }
DECOMP_FUNC(007456F9) { decomp::BroLvl_eiledorf_FirePlumeLoop(ctx); }
DECOMP_FUNC(007481D0) { decomp::BroLvl_eilendorf_EndingCenterPoint(ctx); }
DECOMP_FUNC(00749150) { decomp::BroLvl_eiledorf_AlliesLoop(ctx); }
DECOMP_FUNC(00749740) { decomp::BroLvl_eiledorf_CopyEntArray(ctx); }
DECOMP_FUNC(0074A3E0) { decomp::BroLvl_eiledorf_NebelFire(ctx); }
DECOMP_FUNC(0074A5D0) { decomp::BroLvl_eilendorf_SpawnGroupByTargetname(ctx); }
DECOMP_FUNC(0074A790) { decomp::BroLvl_eilendorf_SetTargetnamesFromOrigins(ctx); }
DECOMP_FUNC(0074AD70) { decomp::Bro_eilendorf__cemetary_germans2a_trigger(ctx); }
DECOMP_FUNC(0074BFF0) { decomp::Bro_eilendorf__spawn_trench3a_guys(ctx); }
DECOMP_FUNC(0074C950) { decomp::Bro_eilendorf__north_trench_trig4b(ctx); }
DECOMP_FUNC(0074CA70) { decomp::BroLvl_eiledorf_NorthTrenchTrig7(ctx); }
DECOMP_FUNC(0074CAE0) { decomp::BroLvl_eiledorf_NorthTrenchTrig8(ctx); }
DECOMP_FUNC(0074CC30) { decomp::Bro_eilendorf__spawn_lb_down_germans1(ctx); }
DECOMP_FUNC(0074CCB0) { decomp::Bro_eilendorf__leaving_last_bunker(ctx); }
DECOMP_FUNC(0074CD30) { decomp::Bro_eilendorf__center_nb_approach(ctx); }
DECOMP_FUNC(0074CDB0) { decomp::Bro_eilendorf__left_nb_approach(ctx); }
DECOMP_FUNC(0074CE30) { decomp::Bro_eilendorf__right_nb_approach(ctx); }
DECOMP_FUNC(0074D910) { decomp::BroLvl_eiledorf_StartLevelThreads(ctx); }
DECOMP_FUNC(00758940) { decomp::BroLvl_eiledorf_PanzerIVSetupDefault(ctx); }
DECOMP_FUNC(0075A5D0) { decomp::BroLvl_eilendorf_IntroSquadSpots(ctx); }
DECOMP_FUNC(0075CA20) { decomp::Bro_eilendorf__spawn_cemetary_guys(ctx); }
DECOMP_FUNC(0075E680) { decomp::LevelScript_eilendorf_Main(ctx); }
DECOMP_FUNC(0075EBB0) { decomp::AeThreadFunctor4_ent_i_ent_hash_Invoke_EILEDORF(ctx); }
DECOMP_FUNC(0075FB90) { decomp::BroLvl_eiledorf_Level_Ctor(ctx); }
