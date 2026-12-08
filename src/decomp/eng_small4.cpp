// Small stream, zone, FX/sound component, network, path node, entity and client helpers in 0x270000-0x2F3FFF, decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/eng_small4.h) and in play.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h): callers and callees see eax, ecx, edx, the SSE registers and
// the guest stack as the game leaves them, pushes land where the game's do, and calls are made at the game's stack
// depth with its return addresses. Each function ends with the game's own ret (or its jump into the next function,
// which returns to the caller).
#include "decomp/regs.h"

namespace decomp {
namespace {

using namespace decomp::regs;

// Weapon_FireBullet (002704C0): one bullet: its random spread applied to the aim and the bullet trace run (in: EAX)
void Weapon_FireBullet(X86Context& c) {
    c.esp = c.esp - 0xCu;
    Push(c, c.ebx);
    c.ebx = R32(c.esp + 0x1Cu);
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0x18u);
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = c.eax;
    c.eax = R32(c.esp + 0x24u);
    Push(c, c.eax);
    c.esi = c.esp + 0x14u;
    CallAt(c, 0x00253CB0, 0x002704DF);
    c.eax = R32(c.ebp + 0x240u);
    c.esp = c.esp + 0x4u;
    if (c.eax == 0) goto loc_00270510;
    c.eax = R32(c.edi + 0x3Cu);
    LoadSS(c, 0, R32(c.eax + 0x808u));
    if (!(c.xmm[0].f[0] > F(0x83EAFCu))) goto loc_00270510;
    c.xmm[0].f[0] = float(int32_t(c.ebx));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.eax + 0x808u);
    c.ebx = uint32_t(sse_cvtt(c.xmm[0].f[0]));
loc_00270510:
    c.eax = R32(c.esp + 0x2Cu);
    if (c.eax == 0) {
        c.ecx = R32(0x95F534u);
        c.edx = R32(c.ecx + 0x8u);
        c.eax = R32(c.edx + 0x224u);
        goto loc_0027052F;
    }
    c.eax = R32(c.eax + 0x224u);
loc_0027052F:
    c.ecx = R32(c.esp + 0x30u);
    Push(c, c.ecx);
    Push(c, c.eax);
    Push(c, c.edi);
    Push(c, 0x0u);
    Push(c, c.ebx);
    c.edx = c.esp + 0x24u;
    Push(c, c.edx);
    c.edi = c.edi + 0x24u;
    Push(c, c.edi);
    Push(c, c.ebp);
    Push(c, c.eax);
    CallAt(c, 0x0026FCB0, 0x00270549);
    c.esp = c.esp + 0x24u;
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.esp + 0xCu;
    return Ret(c);
}

// Stream_SkeletonDirName (0028BE30): returns the name "cdSkeletonDirectory"
void Stream_SkeletonDirName(X86Context& c) {
    c.eax = 0x8383ACu;
    return Ret(c);
}

// Stream_AnimFileDirName (0028BE40): returns the name "cdAnimFileDirectory"
void Stream_AnimFileDirName(X86Context& c) {
    c.eax = 0x8383C0u;
    return Ret(c);
}

// Stream_SceneAnimDirName (0028BE50): returns the name "cdSceneAnimDirectory"
void Stream_SceneAnimDirName(X86Context& c) {
    c.eax = 0x8383D4u;
    return Ret(c);
}

// Stream_AnimDirName (0028BE60): returns the name "cdAnimDirectory"
void Stream_AnimDirName(X86Context& c) {
    c.eax = 0x8383ECu;
    return Ret(c);
}

// Stream_MeshDirName (0028BE70): returns the name "cdMeshDirectory"
void Stream_MeshDirName(X86Context& c) {
    c.eax = 0x8383FCu;
    return Ret(c);
}

// Stream_MeshFileDirName (0028BE80): returns the name "cdMeshFileDirectory"
void Stream_MeshFileDirName(X86Context& c) {
    c.eax = 0x83840Cu;
    return Ret(c);
}

// Stream_TextureDirName (0028BE90): returns the name "cdTextureDirectory"
void Stream_TextureDirName(X86Context& c) {
    c.eax = 0x838420u;
    return Ret(c);
}

// Stream_LoadStb (0028EE00): a string table (.stb) loaded from the stream
void Stream_LoadStb(X86Context& c) {
    c.eax = R32(c.esp + 0x10u);
    c.ecx = R32(c.esp + 0x8u);
    c.edx = R32(0x95F5D8u);
    Push(c, c.eax);
    Push(c, c.ecx);
    Push(c, c.edx);
    CallAt(c, 0x002963F0, 0x0028EE16);
    return Ret(c);
}

// Sys_ReturnFalse_293080 (00293080): returns false in al
void Sys_ReturnFalse_293080(X86Context& c) {
    SetLow8(c.eax, 0u);
    return Ret(c);
}

// Sys_EmptyStub_2930B0 (002930B0): does nothing (ret 4)
void Sys_EmptyStub_2930B0(X86Context& c) {
    return Ret(c, 0x4);
}

// Sys_ReturnFalse_293110 (00293110): returns false in al
void Sys_ReturnFalse_293110(X86Context& c) {
    SetLow8(c.eax, 0u);
    return Ret(c);
}

// IntList16_Add (00293440): (EAX list, EDX value): the value appended to a list of at most 16 (count first) (in: EAX,
// EDX)
void IntList16_Add(X86Context& c) {
    c.ecx = R32(c.eax);
    if (int32_t(c.ecx) < int32_t(0x10u)) {
        W32(c.eax + c.ecx * 4 + 0x4u, c.edx);
        W32(c.eax, R32(c.eax) + 1u);
    }
    return Ret(c);
}

// Sys_EmptyStub_293810 (00293810): does nothing
void Sys_EmptyStub_293810(X86Context& c) {
    return Ret(c);
}

// Sys_EmptyStub_293820 (00293820): does nothing
void Sys_EmptyStub_293820(X86Context& c) {
    return Ret(c);
}

// Com_EmptyStub_296770 (00296770): does nothing
void Com_EmptyStub_296770(X86Context& c) {
    return Ret(c);
}

// Com_ErrorTest_f (00297090): the error test command: a drop error with developer above 1, else a fatal error
void Com_ErrorTest_f(X86Context& c) {
    if (int32_t(R32(0x934248u)) > int32_t(0x1u)) {
        Push(c, 0x837D08u);
        Push(c, 0x1u);
        CallAt(c, 0x002938F0, 0x002970A5);
        c.esp = c.esp + 0x8u;
        return Ret(c);
    }
    Push(c, 0x837CF0u);
    Push(c, 0x0u);
    CallAt(c, 0x002938F0, 0x002970B5);
    c.esp = c.esp + 0x8u;
    return Ret(c);
}

// Zone_FindAssetByName (00298490): (EAX zone index or -1, ECX name hash): the zone's asset of that hash, its loaded
// data (+0x8) or else its default (+0xC); 0 when not found (in: ECX, EAX)
void Zone_FindAssetByName(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);
    Push(c, c.edi);
    c.edi = 0u;
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x4u, c.ecx);
    if (ua != ub) {
        c.edx = R32(0x95F5D8u);
        Push(c, c.esi);
        c.esi = R32(c.edx + c.eax * 4 + 0x4u);
        if (c.esi == 0) goto loc_002984E4;
        c.eax = c.esp + 0x8u;
        Push(c, c.eax);
        c.ecx = c.esi + 0x8u;
        Push(c, c.ecx);
        CallAt(c, 0x000231F0, 0x002984BA);
        if (c.eax == 0) goto loc_002984E4;
        c.eax = R32(c.eax);
        if (c.eax >= R32(c.esi + 0x10u)) {
            c.eax = 0u;
        }
        c.edx = R32(c.esi + 0x14u);
        c.ecx = R32(c.edx + c.eax * 4);
        if (c.ecx == 0) goto loc_002984E4;
        c.eax = R32(c.ecx + 0x8u);
        if (c.eax != 0) goto loc_002984E6;
        c.eax = R32(c.ecx + 0xCu);
        c.esi = Pop(c);
        c.edi = Pop(c);
        c.ecx = Pop(c);
        return Ret(c);
    }
    c.eax = c.edi;
    c.edi = Pop(c);
    c.ecx = Pop(c);
    return Ret(c);
loc_002984E4:
    c.eax = c.edi;
loc_002984E6:
    c.esi = Pop(c);
    c.edi = Pop(c);
    c.ecx = Pop(c);
    return Ret(c);
}

// Zone_FindAssetByHash (0029AD80): (EAX hash): the asset found in any zone, its loaded data (+0x8) or else its
// default (+0xC); 0 when not found (in: EAX)
void Zone_FindAssetByHash(X86Context& c) {
    Push(c, c.esi);
    Push(c, c.eax);
    c.eax = R32(0x95F5D8u);
    c.esi = 0u;
    CallAt(c, 0x002984F0, 0x0029AD8E);
    if (c.eax != 0) {
        c.ecx = R32(c.eax + 0x8u);
        if (c.ecx == 0) {
            c.eax = R32(c.eax + 0xCu);
            c.esi = Pop(c);
            return Ret(c);
        }
        c.eax = c.ecx;
        c.esi = Pop(c);
        return Ret(c);
    }
    c.eax = c.esi;
    c.esi = Pop(c);
    return Ret(c);
}

// RcString_MakeUnique (0029BDD0): a reference-counted string made unique: a copy allocated and the old reference
// dropped when it is shared (in: EDI)
void RcString_MakeUnique(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);
    Push(c, c.esi);
    c.esi = R32(c.edi);
    c.eax = R32(c.esi + 0x4u);
    c.ebx = 0u;
    if (c.eax == c.ebx) goto loc_0029BE4E;
    ua = c.esi; ub = c.ebx;
    Push(c, c.ebp);
    if (ua != ub) {
        c.ebp = R32(c.esi);
        goto loc_0029BDE8;
    }
    c.ebp = 0u;
loc_0029BDE8:
    Push(c, 0x10u);
    CallAt(c, 0x00042C10, 0x0029BDEF);
    c.esp = c.esp + 0x4u;
    if (c.eax != c.ebx) {
        W32(c.eax, c.ebx);
        W32(c.eax + 0x4u, c.ebx);
        W32(c.eax + 0x8u, c.ebx);
        W32(c.eax + 0xCu, c.ebx);
        goto loc_0029BE05;
    }
    c.eax = 0u;
loc_0029BE05:
    Push(c, 0x0u);
    c.ebx = c.ebp + 0x1u;
    Push(c, c.ebx);
    c.ecx = c.edi;
    W32(c.edi, c.eax);
    CallAt(c, 0x0029E2D0, 0x0029BE14);
    c.eax = R32(c.esi + 0x8u);
    c.ecx = R32(c.edi);
    c.edx = R32(c.ecx + 0x8u);
    Push(c, c.ebx);
    Push(c, c.eax);
    Push(c, c.edx);
    CallAt(c, 0x001EED80, 0x0029BE24);
    c.eax = R32(c.edi);
    W32(c.eax, c.ebp);
    c.eax = R32(c.esi + 0x4u);
    c.esp = c.esp + 0xCu;
    c.eax = c.eax - 1u;
    ua = c.eax;
    W32(c.esi + 0x4u, c.eax);
    c.ebp = Pop(c);
    if (int32_t(ua) >= 0) goto loc_0029BE4E;
    c.eax = R32(c.esi + 0x8u);
    if (c.eax != 0) {
        Push(c, c.eax);
        CallAt(c, 0x000428D0, 0x0029BE42);
        c.esp = c.esp + 0x4u;
    }
    Push(c, c.esi);
    CallAt(c, 0x000428D0, 0x0029BE4B);
    c.esp = c.esp + 0x4u;
loc_0029BE4E:
    c.esi = Pop(c);
    c.ebx = Pop(c);
    return Ret(c);
}

// FxComponent_IsDone (0029D650): (ECX effect component): whether it has finished: inactive, its entity gone, its
// delay done or its FX system finished (in: ECX)
void FxComponent_IsDone(X86Context& c) {
    c.eax = c.ecx;
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x2Au)));
    SetLow8(c.ecx, (c.ecx & 0xFF) >> 1u);
    if (((c.ecx & 0xFF) & 0x1u) == 0) {
        SetLow8(c.eax, 0u);
        return Ret(c);
    }
    Push(c, c.esi);
    c.esi = R32(c.eax + 0xCu);
    c.edx = c.esi;
    c.edx = c.edx & 0xFFFu;
    if (int32_t(c.edx) >= int32_t(0x540u)) goto loc_0029D68C;
    c.ecx = R32(c.edx * 8 + 0x97A96Cu);
    c.esi = c.esi >> 12u;
    if (c.esi != c.ecx) goto loc_0029D68C;
    c.ecx = R32(c.edx * 8 + 0x97A968u);
    if (c.ecx != 0) goto loc_0029D692;
loc_0029D68C:
    if ((uint32_t(R8(c.eax + 0x10u)) & 0x1u) == 0) goto loc_0029D6CE;
loc_0029D692:
    SetLow8(c.edx, uint32_t(R8(c.eax + 0x2Au)));
    SetLow8(c.edx, (c.edx & 0xFF) & 0x1u);
    if ((c.edx & 0xFF) != 0) {
        c.xmm[0] = X86Xmm{};
        if (c.xmm[0].f[0] >= F(c.eax + 0x1Cu)) goto loc_0029D6CE;
    }
    c.ecx = R32(c.eax + 0x2Cu);
    if (c.ecx == 0) goto loc_0029D6CE;
    c.esi = R32(c.ecx + 0x4u);
    if (c.esi == 0) goto loc_0029D6CE;
    if ((c.edx & 0xFF) == 0) goto loc_0029D6C0;
    CallAt(c, 0x00024200, 0x0029D6BA);
    if ((c.eax & 0xFF) != 0) goto loc_0029D6C0;
    c.esi = Pop(c);
    return Ret(c);
loc_0029D6C0:
    c.ecx = c.esi;
    CallAt(c, 0x00094EF0, 0x0029D6C7);
    SetLow8(c.eax, (c.eax != 0) ? 1u : 0u);
    c.esi = Pop(c);
    return Ret(c);
loc_0029D6CE:
    SetLow8(c.eax, 0x1u);
    c.esi = Pop(c);
    return Ret(c);
}

// SoundComponent_IsDone (0029D740): (ECX sound component): whether it has finished: inactive, its entity gone, its
// delay passed or its sound done (in: ECX, EBX, EAX)
void SoundComponent_IsDone(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);
    SetLow16(c.ebx, uint32_t(R16(c.ecx + 0x2Au)));
    SetLow8(c.eax, (c.ebx & 0xFF));
    SetLow8(c.eax, (c.eax & 0xFF) >> 1u);
    if (((c.eax & 0xFF) & 0x1u) == 0) {
        SetLow8(c.eax, 0u);
        c.ebx = Pop(c);
        return Ret(c);
    }
    c.edx = R32(c.ecx + 0xCu);
    c.eax = c.edx;
    c.eax = c.eax & 0xFFFu;
    ua = c.eax; ub = 0x540u;
    Push(c, c.esi);
    if (int32_t(ua) >= int32_t(ub)) goto loc_0029D77C;
    c.esi = R32(c.eax * 8 + 0x97A96Cu);
    c.edx = c.edx >> 12u;
    if (c.edx != c.esi) goto loc_0029D77C;
    c.edx = R32(c.eax * 8 + 0x97A968u);
    if (c.edx != 0) goto loc_0029D782;
loc_0029D77C:
    if ((uint32_t(R8(c.ecx + 0x10u)) & 0x1u) == 0) goto loc_0029D7BA;
loc_0029D782:
    if ((uint32_t(R8(c.ecx + 0x2Au)) & 0x1u) != 0) {
        c.xmm[0] = X86Xmm{};
        if (c.xmm[0].f[0] >= F(c.ecx + 0x1Cu)) goto loc_0029D7BA;
    }
    SetLow8(c.ebx, (c.ebx & 0xFF) >> 5u);
    if (((c.ebx & 0xFF) & 0x1u) != 0) {
        c.esi = Pop(c);
        SetLow8(c.eax, 0u);
        c.ebx = Pop(c);
        return Ret(c);
    }
    c.esi = c.ecx + 0x64u;
    c.eax = c.esi;
    CallAt(c, 0x00013890, 0x0029D7A8);
    if (c.eax == 0) goto loc_0029D7BA;
    c.eax = c.esi;
    CallAt(c, 0x00013890, 0x0029D7B3);
    c.esi = Pop(c);
    c.ebx = Pop(c);
    return Jump(c, 0x002B6CD0);
loc_0029D7BA:
    c.esi = Pop(c);
    SetLow8(c.eax, 0x1u);
    c.ebx = Pop(c);
    return Ret(c);
}

// Com_EmptyStub_2A8190 (002A8190): does nothing (ret 4)
void Com_EmptyStub_2A8190(X86Context& c) {
    return Ret(c, 0x4);
}

// Com_SetFlag93FCD0 (002A8870): sets the byte flag 0x93FCD0
void Com_SetFlag93FCD0(X86Context& c) {
    W8(0x93FCD0u, uint8_t(0x1u));
    return Ret(c);
}

// Com_EmptyStub_2A8880 (002A8880): does nothing
void Com_EmptyStub_2A8880(X86Context& c) {
    return Ret(c);
}

// Com_EmptyStub_2AA000 (002AA000): does nothing
void Com_EmptyStub_2AA000(X86Context& c) {
    return Ret(c);
}

// Actor_IsFlag1000Set (002AA0C0): (EAX actor): its flags (+0x2A4) masked with 0x1000 (in: EAX)
void Actor_IsFlag1000Set(X86Context& c) {
    c.eax = R32(c.eax + 0x2A4u);
    c.eax = c.eax & 0x1000u;
    return Ret(c);
}

// Msg_Clear (002AA800): (EAX message): its cursor (+0xC) and size (+0x0) cleared (in: EAX)
void Msg_Clear(X86Context& c) {
    W32(c.eax + 0xCu, 0x0u);
    W32(c.eax, 0x0u);
    return Ret(c);
}

// CL_Disconnect_f (002AB7B0): the disconnect command: does nothing in single player
void CL_Disconnect_f(X86Context& c) {
    return Ret(c);
}

// Actor_GetProneBlend (002AD770): the actor's blend into or out of prone at a time, from its prone timers (in: ESI,
// ECX)
void Actor_GetProneBlend(X86Context& c) {
    uint32_t ua = 0;
    c.edx = R32(c.esi + 0x4u);
    if (c.edx != 0) {
        c.eax = R32(c.esi + 0x8u);
        ua = c.eax;
        if (c.eax != 0) {
            Push(c, c.ebx);
            if (int32_t(ua) < 0) {
                c.ebx = c.edx;
                c.ebx = c.ebx - c.eax;
                if (int32_t(c.ebx) < int32_t(c.ecx)) {
                    c.xmm[0] = X86Xmm{};
                    W32(c.esi + 0x4u, 0x0u);
                    c.ebx = Pop(c);
                    return Ret(c);
                }
                c.ecx = c.ecx - c.edx;
                c.eax = 0u - c.eax;
                c.xmm[1].f[0] = float(int32_t(c.eax));
                c.xmm[0].f[0] = float(int32_t(c.ecx));
                c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];
                LoadSS(c, 1, R32(0x83EB20u));
                c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];
                c.xmm[0] = c.xmm[1];
                c.ebx = Pop(c);
                return Ret(c);
            }
            c.ebx = c.eax + c.edx * 1;
            if (int32_t(c.ebx) < int32_t(c.ecx)) {
                LoadSS(c, 0, R32(0x83EB20u));
                W32(c.esi + 0x8u, 0x0u);
                c.ebx = Pop(c);
                return Ret(c);
            }
            c.ecx = c.ecx - c.edx;
            c.xmm[0].f[0] = float(int32_t(c.ecx));
            c.xmm[1].f[0] = float(int32_t(c.eax));
            c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];
            c.ebx = Pop(c);
            return Ret(c);
        }
        LoadSS(c, 0, R32(0x83EB20u));
        return Ret(c);
    }
    c.xmm[0] = X86Xmm{};
    return Ret(c);
}

// PathNode_DisableLink (002B0C10): a link between two path nodes disabled on both sides (in: ECX, EDX, EAX)
void PathNode_DisableLink(X86Context& c) {
    uint32_t ua = 0;
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x2u)));
    SetLow8(c.edx, (c.edx & 0xFF) + 1u);
    ua = (c.edx & 0xFF);
    W8(c.ecx + 0x2u, uint8_t((c.edx & 0xFF)));
    if (ua == 0) goto loc_002B0C6B;
    if ((c.edx & 0xFF) > 0x1u) goto loc_002B0C6B;
    W16(c.eax + 0x24u, uint16_t(uint32_t(R16(c.eax + 0x24u)) - 1u));
    SetLow16(c.edx, uint32_t(R16(c.eax + 0x24u)));
    Push(c, c.ebx);
    Push(c, c.ebp);
    c.ebp = R32(c.eax + 0x64u);
    c.edx = uint32_t(int32_t(int16_t((c.edx & 0xFFFF))));
    Push(c, c.esi);
    c.edx = c.edx + c.edx * 2;
    c.ebx = c.ecx;
    c.esi = R32(c.ebx);
    Push(c, c.edi);
    c.edi = R32(c.ebx + 0x4u);
    c.ebx = R32(c.ebx + 0x8u);
    c.edx = c.ebp + c.edx * 4;
    c.ebp = R32(c.edx);
    W32(c.ecx, c.ebp);
    c.ebp = R32(c.edx + 0x4u);
    W32(c.ecx + 0x4u, c.ebp);
    c.edx = R32(c.edx + 0x8u);
    W32(c.ecx + 0x8u, c.edx);
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x24u)))));
    c.edx = R32(c.eax + 0x64u);
    c.ecx = c.ecx + c.ecx * 2;
    c.eax = c.edx + c.ecx * 4;
    W32(c.eax, c.esi);
    W32(c.eax + 0x4u, c.edi);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    W32(c.eax + 0x8u, c.ebx);
    c.ebx = Pop(c);
loc_002B0C6B:
    return Ret(c);
}

// PathNode_CanSee_2 (002B0C70): whether one path node can see another, from the node's visibility bits (in: EAX, EDX)
void PathNode_CanSee_2(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    SetLow16(c.eax, uint32_t(R16(c.eax)));
    c.ecx = 0u;
    SetLow16(c.ecx, (c.eax & 0xFFFF));
    SetLow16(c.ecx, (c.ecx & 0xFFFF) >> 9u);
    Push(c, c.ebx);
    Push(c, c.ebp);
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = 0u;
    c.eax = c.eax & 0x1FFu;
    c.esi = c.ecx - 0x1u;
    c.ecx = R32(c.esp + 0x14u);
    SetLow16(c.ecx, uint32_t(R16(c.ecx)));
    SetLow16(c.edi, (c.ecx & 0xFFFF));
    SetLow16(c.edi, (c.edi & 0xFFFF) >> 9u);
    c.ecx = c.ecx & 0x1FFu;
    c.edi = c.edi - 1u;
    ua = (c.esi & 0xFFFF); ub = (c.edi & 0xFFFF);
    c.edi = (c.edi & 0xFFFF);
    c.esi = (c.esi & 0xFFFF);
    if (ua < ub) {
        c.esi = R32(c.edx + c.esi * 4 + 0x8u);
        c.ebx = R32(c.esi + 0x28u);
        c.ebp = R32(c.ebx + c.edi * 8);
        c.ebx = R32(c.esi + 0x4u);
        c.edx = R32(c.edx + c.edi * 4 + 0x8u);
        c.eax = c.eax + c.ebx;
        c.eax = uint32_t(int32_t(c.eax) * int32_t(R32(c.edx + 0x4u)));
        c.eax = c.eax + c.ecx;
        goto loc_002B0CE0;
    }
    c.edi = R32(c.edx + c.edi * 4 + 0x8u);
    c.ebx = R32(c.edi + 0x28u);
    c.ebp = R32(c.ebx + c.esi * 8);
    c.ebx = R32(c.edi + 0x4u);
    c.edx = R32(c.edx + c.esi * 4 + 0x8u);
    c.ecx = c.ecx + c.ebx;
    c.ecx = uint32_t(int32_t(c.ecx) * int32_t(R32(c.edx + 0x4u)));
    c.ecx = c.ecx + c.eax;
    c.eax = c.ecx;
loc_002B0CE0:
    if (c.ebp == 0) goto loc_002B0D06;
    c.ecx = c.eax;
    c.ecx = c.ecx & 0x7u;
    c.edx = 0x1u;
    c.edx = c.edx << (c.ecx & 31);
    c.eax = uint32_t(int32_t(c.eax) >> 3u);
    SetLow8(c.eax, uint32_t(R8(c.eax + c.ebp * 1)));
    if (((c.eax & 0xFF) & (c.edx & 0xFF)) == 0) goto loc_002B0D06;
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.eax = 0x1u;
    c.ebx = Pop(c);
    return Ret(c, 0x4);
loc_002B0D06:
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.eax = 0u;
    c.ebx = Pop(c);
    return Ret(c, 0x4);
}

// Netchan_Process (002B13B0): a received packet: its sequence read and checked against the channel's, out of order
// and duplicate packets dropped (in: EAX, EBX)
void Netchan_Process(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);
    c.esi = c.eax;
    Push(c, c.edi);
    c.eax = c.ebx;
    W32(c.ebx + 0x10u, 0x0u);
    CallAt(c, 0x002AA5B0, 0x002B13C2);
    c.edi = c.eax;
    if (R32(c.esi) == 0x1u) {
        W32(c.ebx + 0x10u, R32(c.ebx + 0x10u) + 0x2u);
    }
    c.eax = R32(c.esi + 0x20u);
    if (int32_t(c.edi) > int32_t(c.eax)) goto loc_002B141E;
    c.eax = R32(0x935118u);
    c.ecx = R32(c.eax + 0x20u);
    if (c.ecx == 0) {
        c.ecx = R32(0x927C30u);
        c.eax = R32(c.ecx + 0x20u);
        if (c.eax == 0) goto loc_002B1419;
    }
    c.esi = c.esi + 0x8u;
    c.eax = R32(c.esi);
    c.ecx = R32(c.esi + 0x4u);
    c.esp = c.esp - 0x14u;
    c.edx = c.esp;
    W32(c.edx, c.eax);
    c.eax = R32(c.esi + 0x8u);
    W32(c.edx + 0x4u, c.ecx);
    c.ecx = R32(c.esi + 0xCu);
    W32(c.edx + 0x8u, c.eax);
    c.eax = R32(c.esi + 0x10u);
    W32(c.edx + 0xCu, c.ecx);
    W32(c.edx + 0x10u, c.eax);
    CallAt(c, 0x002AA2F0, 0x002B1416);
    c.esp = c.esp + 0x14u;
loc_002B1419:
    c.eax = 0u;
    c.edi = Pop(c);
    c.esi = Pop(c);
    return Ret(c);
loc_002B141E:
    c.ecx = c.edi;
    c.ecx = c.ecx - c.eax;
    c.eax = c.ecx - 0x1u;
    ua = c.eax;
    W32(c.esi + 0x4u, c.eax);
    if (int32_t(ua) <= 0) goto loc_002B1471;
    c.edx = R32(0x935118u);
    c.eax = R32(c.edx + 0x20u);
    if (c.eax == 0) {
        c.eax = R32(0x927C30u);
        c.ecx = R32(c.eax + 0x20u);
        if (c.ecx == 0) goto loc_002B1471;
    }
    c.ecx = c.esi + 0x8u;
    c.eax = R32(c.ecx);
    c.esp = c.esp - 0x14u;
    c.edx = c.esp;
    W32(c.edx, c.eax);
    c.eax = R32(c.ecx + 0x4u);
    W32(c.edx + 0x4u, c.eax);
    c.eax = R32(c.ecx + 0x8u);
    W32(c.edx + 0x8u, c.eax);
    c.eax = R32(c.ecx + 0xCu);
    c.ecx = R32(c.ecx + 0x10u);
    W32(c.edx + 0xCu, c.eax);
    W32(c.edx + 0x10u, c.ecx);
    CallAt(c, 0x002AA2F0, 0x002B146E);
    c.esp = c.esp + 0x14u;
loc_002B1471:
    W32(c.esi + 0x20u, c.edi);
    c.edi = Pop(c);
    c.eax = 0x1u;
    c.esi = Pop(c);
    return Ret(c);
}

// Model_GetBounds (002B2790): (EDX model or 0, ECX mins out, EAX maxs out): the model's bounds (+0x10, +0x20), or the
// default box without one (in: EDX, ECX, EAX)
void Model_GetBounds(X86Context& c) {
    if (c.edx == 0) {
        c.edx = R32(0x82E290u);
        W32(c.ecx, c.edx);
        c.edx = R32(0x82E294u);
        W32(c.ecx + 0x4u, c.edx);
        c.edx = R32(0x82E298u);
        W32(c.ecx + 0x8u, c.edx);
        c.edx = R32(0x82E29Cu);
        W32(c.ecx + 0xCu, c.edx);
        c.ecx = R32(0x82E290u);
        W32(c.eax, c.ecx);
        c.edx = R32(0x82E294u);
        W32(c.eax + 0x4u, c.edx);
        c.ecx = R32(0x82E298u);
        W32(c.eax + 0x8u, c.ecx);
        c.edx = R32(0x82E29Cu);
        W32(c.eax + 0xCu, c.edx);
        return Ret(c);
    }
    Push(c, c.esi);
    c.esi = c.edx + 0x10u;
    Push(c, c.edi);
    c.edi = R32(c.esi);
    W32(c.ecx, c.edi);
    c.edi = R32(c.esi + 0x4u);
    W32(c.ecx + 0x4u, c.edi);
    c.edi = R32(c.esi + 0x8u);
    W32(c.ecx + 0x8u, c.edi);
    c.esi = R32(c.esi + 0xCu);
    W32(c.ecx + 0xCu, c.esi);
    c.edx = c.edx + 0x20u;
    c.ecx = R32(c.edx);
    W32(c.eax, c.ecx);
    c.ecx = R32(c.edx + 0x4u);
    W32(c.eax + 0x4u, c.ecx);
    c.ecx = R32(c.edx + 0x8u);
    W32(c.eax + 0x8u, c.ecx);
    c.edx = R32(c.edx + 0xCu);
    c.edi = Pop(c);
    c.esi = Pop(c);
    W32(c.eax + 0xCu, c.edx);
    return Ret(c);
}

// SV_ConnectionlessPacket (002B8200): a connectionless packet: its command line tokenized and the known commands
// handled (in: EAX)
void SV_ConnectionlessPacket(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebx);
    Push(c, c.ebp);
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = c.eax;
    W32(c.edi + 0x10u, 0x0u);
    CallAt(c, 0x002AA5B0, 0x002B8212);
    CallAt(c, 0x002AA480, 0x002B8217);
    Push(c, 0x0u);
    CallAt(c, 0x002AA8B0, 0x002B821E);
    c.eax = R32(0x934248u);
    c.esp = c.esp + 0x4u;
    ua = c.eax;
    c.esi = 0x82DFEBu;
    if (int32_t(ua) != 0) {
        c.esi = R32(0x92DF90u);
    }
    c.edi = R32(c.esp + 0x14u);
    c.ebx = R32(c.esp + 0x18u);
    c.ebp = R32(c.esp + 0x1Cu);
    c.ecx = R32(c.esp + 0x20u);
    c.edx = R32(c.esp + 0x24u);
    c.esp = c.esp - 0x14u;
    c.eax = c.esp;
    W32(c.eax, c.edi);
    W32(c.eax + 0x4u, c.ebx);
    W32(c.eax + 0x8u, c.ebp);
    W32(c.eax + 0xCu, c.ecx);
    W32(c.eax + 0x10u, c.edx);
    CallAt(c, 0x002AA2F0, 0x002B8261);
    c.esp = c.esp + 0x14u;
    if (c.esi != 0) {
        Push(c, 0x1869Fu);
        Push(c, 0x8341E4u);
        Push(c, c.esi);
        CallAt(c, 0x000441C0, 0x002B8278);
        c.esp = c.esp + 0xCu;
        if (c.eax == 0) goto loc_002B82A2;
    }
    c.ecx = R32(c.esp + 0x20u);
    c.edx = R32(c.esp + 0x24u);
    c.esp = c.esp - 0x14u;
    c.eax = c.esp;
    W32(c.eax, c.edi);
    W32(c.eax + 0x4u, c.ebx);
    W32(c.eax + 0x8u, c.ebp);
    W32(c.eax + 0xCu, c.ecx);
    W32(c.eax + 0x10u, c.edx);
    CallAt(c, 0x002AA2F0, 0x002B829F);
    c.esp = c.esp + 0x14u;
loc_002B82A2:
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    return Ret(c);
}

// Path_RecordDisconnectedLink (002B9740): a disconnected link between two path nodes recorded and disabled both ways
// (in: EAX, EDI)
void Path_RecordDisconnectedLink(X86Context& c) {
    Push(c, c.ebx);
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0xCu);
    Push(c, c.esi);
    c.esi = c.eax;
    c.eax = R32(c.esi + 0x194u);
    c.edx = R32(c.eax + 0x10u);
    Push(c, c.edi);
    SetLow16(c.edi, uint32_t(R16(c.edx + 0x6u)));
    if ((c.edi & 0xFFFF) == 0) {
        Push(c, 0x8339ACu);
        Push(c, 0x1u);
        CallAt(c, 0x002938F0, 0x002B9768);
        c.esp = c.esp + 0x8u;
    }
    c.eax = R32(c.esi + 0x194u);
    c.ebx = R32(c.eax + 0x10u);
    c.edx = (c.edi & 0xFFFF);
    SetLow16(c.eax, uint32_t(R16(c.ebx + c.edx * 8 + 0x6u)));
    c.edx = c.ebx + c.edx * 8;
    W16(c.ebx + 0x6u, uint16_t((c.eax & 0xFFFF)));
    c.ebx = R32(c.esi + 0x194u);
    c.ebx = R32(c.ebx + 0x10u);
    c.eax = uint32_t(R16(c.edx + 0x6u));
    W16(c.ebx + c.eax * 8 + 0x4u, uint16_t(0x0u));
    c.eax = R32(c.esp + 0x18u);
    SetLow16(c.ebx, uint32_t(R16(c.eax)));
    W16(c.edx, uint16_t((c.ebx & 0xFFFF)));
    SetLow16(c.ebx, uint32_t(R16(c.ecx)));
    W16(c.edx + 0x2u, uint16_t((c.ebx & 0xFFFF)));
    SetLow16(c.ebx, uint32_t(R16(c.ebp + 0x410u)));
    if ((c.ebx & 0xFFFF) == 0) {
        W16(c.ebp + 0x410u, uint16_t((c.edi & 0xFFFF)));
        W16(c.edx + 0x6u, uint16_t((c.edi & 0xFFFF)));
        W16(c.edx + 0x4u, uint16_t((c.edi & 0xFFFF)));
        CallAt(c, 0x002B0C10, 0x002B97C8);
        c.edi = Pop(c);
        c.esi = Pop(c);
        c.ebp = Pop(c);
        c.ebx = Pop(c);
        return Ret(c, 0x8);
    }
    W16(c.edx + 0x4u, uint16_t((c.ebx & 0xFFFF)));
    c.ebx = uint32_t(R16(c.ebp + 0x410u));
    c.ebp = R32(c.esi + 0x194u);
    c.ebp = R32(c.ebp + 0x10u);
    SetLow16(c.ebx, uint32_t(R16(c.ebp + c.ebx * 8 + 0x6u)));
    W16(c.edx + 0x6u, uint16_t((c.ebx & 0xFFFF)));
    c.ebp = R32(c.esi + 0x194u);
    c.ebp = R32(c.ebp + 0x10u);
    c.ebx = (c.ebx & 0xFFFF);
    W16(c.ebp + c.ebx * 8 + 0x4u, uint16_t((c.edi & 0xFFFF)));
    c.esi = R32(c.esi + 0x194u);
    c.edx = uint32_t(R16(c.edx + 0x4u));
    c.esi = R32(c.esi + 0x10u);
    W16(c.esi + c.edx * 8 + 0x6u, uint16_t((c.edi & 0xFFFF)));
    CallAt(c, 0x002B0C10, 0x002B9814);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    return Ret(c, 0x8);
}

// Actor_SetStanceLimitsFromNode (002BA050): the actor's allowed stances taken from its path node's spawn flags (in:
// EAX, EDX, EBX)
void Actor_SetStanceLimitsFromNode(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    SetLow16(c.eax, uint32_t(R16(c.eax + 0x18u)));
    if ((c.eax & 0xFFFF) == 0) goto loc_002BA0C3;
    if ((c.eax & 0xFFFF) == 0xFFFFu) goto loc_002BA0C3;
    c.ecx = 0u;
    SetLow16(c.ecx, (c.eax & 0xFFFF));
    SetLow16(c.ecx, (c.ecx & 0xFFFF) >> 9u);
    Push(c, c.esi);
    c.esi = R32(0x95F4F4u);
    c.ecx = c.ecx - 1u;
    c.ecx = (c.ecx & 0xFFFF);
    c.ecx = R32(c.esi + c.ecx * 4 + 0x8u);
    if (c.ecx == 0) goto loc_002BA0C2;
    c.esi = R32(c.ecx + 0x10u);
    c.eax = c.eax & 0x1FFu;
    c.eax = c.eax << 7u;
    c.eax = c.eax + c.esi;
    if (c.eax == 0) goto loc_002BA0C2;
    if ((uint32_t(R8(c.eax + 0x2Cu)) & 0x10u) != 0) {
        W8(c.edx + 0x46u, uint8_t(uint32_t(R8(c.edx + 0x46u)) | 0x1u));
        goto loc_002BA09A;
    }
    W8(c.edx + 0x46u, uint8_t(uint32_t(R8(c.edx + 0x46u)) & 0xFEu));
loc_002BA09A:
    if ((uint32_t(R8(c.eax + 0x2Cu)) & 0x8u) != 0) {
        W8(c.edx + 0x46u, uint8_t(uint32_t(R8(c.edx + 0x46u)) | 0x2u));
        goto loc_002BA0AA;
    }
    W8(c.edx + 0x46u, uint8_t(uint32_t(R8(c.edx + 0x46u)) & 0xFDu));
loc_002BA0AA:
    Push(c, c.ebx);
    SetLow8(c.ebx, uint32_t(R8(c.eax + 0x2Cu)));
    c.ecx = 0x4u;
    ua = (c.ecx & 0xFF); ub = (c.ebx & 0xFF);
    c.ebx = Pop(c);
    if ((ua & ub) != 0) {
        W16(c.edx + 0x46u, uint16_t(uint32_t(R16(c.edx + 0x46u)) | (c.ecx & 0xFFFF)));
        c.esi = Pop(c);
        return Ret(c);
    }
    W8(c.edx + 0x46u, uint8_t(uint32_t(R8(c.edx + 0x46u)) & 0xFBu));
loc_002BA0C2:
    c.esi = Pop(c);
loc_002BA0C3:
    return Ret(c);
}

// PathNode_RevokeClaim (002BA0D0): a path node's claim taken from the sentient that holds it (in: ESI)
void PathNode_RevokeClaim(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esi + 0x4u);
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0x8u);
    Push(c, c.edi);
    c.edi = 0u;
    if (c.eax == c.edi) goto loc_002BA0E7;
    if (R32(c.eax + 0x4u) != c.ebp) goto loc_002BA0E7;
    W32(c.esi + 0x4u, c.edi);
loc_002BA0E7:
    c.eax = R32(0x98540Cu);
    c.eax = c.eax + 0x1388u;
    W32(c.esi + c.ebp * 4 + 0x8u, c.eax);
    if (uint32_t(R16(c.esi + 0x26u)) != (c.edi & 0xFFFF)) goto loc_002BA1B0;
    W32(c.esi + 0x8u, c.edi);
    SetLow16(c.eax, uint32_t(R16(c.esi + 0x58u)));
    if ((c.eax & 0xFFFF) == (c.edi & 0xFFFF)) goto loc_002BA1B0;
    if ((c.eax & 0xFFFF) == 0xFFFFu) goto loc_002BA1B0;
    ua = (c.eax & 0xFFFF); ub = (c.edi & 0xFFFF);
    c.edx = R32(0x95F4F4u);
    if (ua != ub) {
        if ((c.eax & 0xFFFF) != 0xFFFFu) goto loc_002BA12E;
    }
    c.eax = 0u;
    goto loc_002BA156;
loc_002BA12E:
    c.ecx = 0u;
    SetLow16(c.ecx, (c.eax & 0xFFFF));
    SetLow16(c.ecx, (c.ecx & 0xFFFF) >> 9u);
    c.ecx = c.ecx - 1u;
    c.ecx = (c.ecx & 0xFFFF);
    c.ecx = R32(c.edx + c.ecx * 4 + 0x8u);
    if (c.ecx == c.edi) {
        c.eax = 0u;
        goto loc_002BA156;
    }
    c.eax = c.eax & 0x1FFu;
    Push(c, c.ebx);
    c.ebx = R32(c.ecx + 0x10u);
    c.eax = c.eax << 7u;
    c.eax = c.eax + c.ebx;
    c.ebx = Pop(c);
loc_002BA156:
    if (uint32_t(R16(c.eax + 0x26u)) != (c.edi & 0xFFFF)) goto loc_002BA177;
    if (int32_t(R32(c.eax + 0x8u)) >= int32_t(0x7FFFFFFFu)) goto loc_002BA177;
    c.ecx = R32(c.eax + 0x4u);
    if (c.ecx == c.edi) goto loc_002BA174;
    if (R32(c.ecx + 0x4u) != c.ebp) goto loc_002BA174;
    W32(c.eax + 0x4u, c.edi);
loc_002BA174:
    W32(c.eax + 0x8u, c.edi);
loc_002BA177:
    SetLow16(c.ecx, uint32_t(R16(c.esi + 0x5Au)));
    ua = (c.ecx & 0xFFFF); ub = (c.edi & 0xFFFF);
    c.eax = c.esi + 0x5Au;
    if (ua == ub) goto loc_002BA1B0;
    if ((c.ecx & 0xFFFF) == 0xFFFFu) goto loc_002BA1B0;
    CallAt(c, 0x000145D0, 0x002BA18F);
    if (uint32_t(R16(c.eax + 0x26u)) != (c.edi & 0xFFFF)) goto loc_002BA1B0;
    if (int32_t(R32(c.eax + 0x8u)) >= int32_t(0x7FFFFFFFu)) goto loc_002BA1B0;
    c.ecx = R32(c.eax + 0x4u);
    if (c.ecx == c.edi) goto loc_002BA1AD;
    if (R32(c.ecx + 0x4u) != c.ebp) goto loc_002BA1AD;
    W32(c.eax + 0x4u, c.edi);
loc_002BA1AD:
    W32(c.eax + 0x8u, c.edi);
loc_002BA1B0:
    c.edi = Pop(c);
    c.ebp = Pop(c);
    return Ret(c);
}

// G_EntUpdateLinkTag (002BE510): (EBX entity, ECX tag name): the tag index of the entity it is linked to looked up
// again; unlinked when the tag is gone (in: EBX, ECX)
void G_EntUpdateLinkTag(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x8u;
    Push(c, c.edi);
    c.edi = R32(c.ebx + 0x3CCu);
    c.eax = R32(c.edi + 0x8u);
    if (c.eax == 0) goto loc_002BE582;
    if (c.ecx == 0) goto loc_002BE576;
    Push(c, c.esi);
    W32(c.esp + 0x8u, c.eax);
    c.ecx = c.esp + 0x8u;
    c.eax = c.esp + 0xCu;
    c.esi = 0x95FE00u;
    CallAt(c, 0x00014E40, 0x002BE53C);
    c.eax = R32(c.esp + 0xCu);
    if (c.eax != R32(0x95FE08u)) {
        c.edx = c.eax + 0xCu;
        goto loc_002BE54F;
    }
    c.edx = 0u;
loc_002BE54F:
    CallAt(c, 0x00292FE0, 0x002BE554);
    c.esi = c.eax;
    c.eax = R32(c.edi);
    c.eax = R32(c.eax + 0x22Cu);
    if (c.eax != 0) {
        CallAt(c, 0x0023AEA0, 0x002BE567);
        goto loc_002BE56C;
    }
    c.eax = c.eax | 0xFFFFFFFFu;
loc_002BE56C:
    ua = (c.eax & 0xFFFF);
    W16(c.edi + 0xCu, uint16_t((c.eax & 0xFFFF)));
    c.esi = Pop(c);
    if (int16_t(ua) >= 0) goto loc_002BE588;
loc_002BE576:
    c.eax = c.ebx;
    CallAt(c, 0x002B7900, 0x002BE57D);
    c.edi = Pop(c);
    c.esp = c.esp + 0x8u;
    return Ret(c);
loc_002BE582:
    W16(c.edi + 0xCu, uint16_t(0xFFFFu));
loc_002BE588:
    c.edi = Pop(c);
    c.esp = c.esp + 0x8u;
    return Ret(c);
}

// Scr_ClearStringSets (002C5AC0): (EBX object): its string map emptied, and with a zero argument its string arrays
// freed and its string sets reset (in: EBX)
void Scr_ClearStringSets(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.ebx + 0x7Cu);
    c.ecx = R32(c.eax + 0x4u);
    Push(c, c.ebp);
    Push(c, c.esi);
    c.esi = c.ebx + 0x78u;
    Push(c, c.ecx);
    c.ecx = c.esi;
    CallAt(c, 0x000200D0, 0x002C5AD3);
    c.eax = R32(c.esi + 0x4u);
    W32(c.eax + 0x4u, c.eax);
    c.eax = R32(c.esi + 0x4u);
    c.ebp = 0u;
    W32(c.esi + 0x8u, c.ebp);
    W32(c.eax, c.eax);
    ua = R32(c.esp + 0xCu); ub = c.ebp;
    c.esi = R32(c.esi + 0x4u);
    W32(c.esi + 0x8u, c.esi);
    if (ua == ub) {
        c.eax = R32(c.ebx + 0x8Cu);
        if (c.eax != c.ebp) {
            c.edx = R32(c.esp + 0xCu);
            Push(c, c.edi);
            c.edi = R32(c.ebx + 0x90u);
            Push(c, c.edx);
            CallAt(c, 0x00023510, 0x002C5B0A);
            c.eax = R32(c.ebx + 0x8Cu);
            Push(c, c.eax);
            CallAt(c, 0x000428D0, 0x002C5B16);
            c.esp = c.esp + 0x8u;
            c.edi = Pop(c);
        }
        W32(c.ebx + 0x8Cu, c.ebp);
        W32(c.ebx + 0x90u, c.ebp);
        W32(c.ebx + 0x94u, c.ebp);
        c.ecx = R32(c.ebx + 0x9Cu);
        c.edx = R32(c.ecx + 0x4u);
        c.esi = c.ebx + 0x98u;
        Push(c, c.edx);
        c.ecx = c.esi;
        CallAt(c, 0x00020610, 0x002C5B43);
        c.eax = R32(c.esi + 0x4u);
        W32(c.eax + 0x4u, c.eax);
        c.eax = R32(c.esi + 0x4u);
        W32(c.esi + 0x8u, c.ebp);
        W32(c.eax, c.eax);
        c.esi = R32(c.esi + 0x4u);
        W32(c.esi + 0x8u, c.esi);
    }
    Push(c, c.ebp);
    Push(c, 0x82DFEBu);
    c.ecx = c.ebx + 0x4u;
    W32(c.ebx, c.ebp);
    CallAt(c, 0x00015920, 0x002C5B67);
    Push(c, c.ebp);
    Push(c, 0x82DFEBu);
    c.ecx = c.ebx + 0x20u;
    CallAt(c, 0x00015920, 0x002C5B75);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    return Ret(c, 0x4);
}

// SP_worldspawn (002C5E30): spawn of worldspawn: the level's config strings and cvars set, its script strings and
// hashes (in: EAX)
void SP_worldspawn(X86Context& c) {
    Push(c, c.esi);
    Push(c, c.edi);
    Push(c, 0x83366Cu);
    Push(c, 0x2u);
    c.esi = c.eax;
    CallAt(c, 0x002BFD80, 0x002C5E40);
    c.eax = R32(c.esi + 0xE0u);
    Push(c, c.eax);
    Push(c, 0x3u);
    CallAt(c, 0x002BFD80, 0x002C5E4E);
    c.ecx = R32(c.esi + 0xE4u);
    Push(c, c.ecx);
    Push(c, 0x4u);
    CallAt(c, 0x002BFD80, 0x002C5E5C);
    c.eax = R32(c.esi + 0xE8u);
    c.esp = c.esp + 0x18u;
    if (c.eax == 0) {
        c.eax = 0x833668u;
    }
    Push(c, 0x1u);
    Push(c, c.eax);
    Push(c, 0x83365Cu);
    CallAt(c, 0x0029C030, 0x002C5E7B);
    c.esi = R32(c.esi + 0xECu);
    c.esp = c.esp + 0xCu;
    if (c.esi == 0) {
        c.esi = 0x82E098u;
    }
    Push(c, c.esi);
    Push(c, 0xBu);
    CallAt(c, 0x002BFD80, 0x002C5E95);
    c.edx = R32(0x95F534u);
    c.esi = R32(c.edx + 0x8u);
    c.esp = c.esp + 0x8u;
    c.edi = c.esi + 0x25Cu;
    Push(c, 0x984C88u);
    c.ecx = c.edi;
    CallAt(c, 0x0011D600, 0x002C5EB3);
    c.edi = R32(c.edi);
    if (c.edi != 0) {
        c.edx = c.edi + 0x6u;
        CallAt(c, 0x00292FE0, 0x002C5EC1);
        W32(c.esi + 0x260u, c.eax);
        CallAt(c, 0x002FB310, 0x002C5ECC);
        c.edi = Pop(c);
        c.esi = Pop(c);
        return Ret(c);
    }
    c.edx = 0u;
    CallAt(c, 0x00292FE0, 0x002C5ED6);
    W32(c.esi + 0x260u, c.eax);
    CallAt(c, 0x002FB310, 0x002C5EE1);
    c.edi = Pop(c);
    c.esi = Pop(c);
    return Ret(c);
}

// G_ClearCheckpoint (002CDBC0): the checkpoint data cleared: script strings, cvars, lists and vectors (in: ECX, EDI)
void G_ClearCheckpoint(X86Context& c) {
    Push(c, c.ecx);
    c.xmm[0] = X86Xmm{};
    Push(c, c.ebx);
    c.ebx = 0u;
    Push(c, c.ebp);
    Push(c, c.esi);
    c.ecx = c.edi + 0x558u;
    W8(c.edi + 0x390u, uint8_t((c.ebx & 0xFF)));
    W8(c.edi, uint8_t((c.ebx & 0xFF)));
    W32(c.edi + 0x554u, c.ebx);
    W32(c.edi + 0x34Cu, c.xmm[0].u[0]);
    W32(c.edi + 0x594u, c.ebx);
    CallAt(c, 0x0011D660, 0x002CDBF0);
    c.ebp = 0x1u;
    Push(c, c.ebp);
    Push(c, 0x82E098u);
    Push(c, 0x8353B8u);
    CallAt(c, 0x0029C030, 0x002CDC05);
    W32(c.edi + 0x4u, c.ebx);
    c.eax = 0u;
    c.ecx = c.edi + 0x20u;
    W32(c.ecx, c.eax);
    W32(c.ecx + 0x4u, c.eax);
    W32(c.ecx + 0x8u, c.eax);
    W32(c.ecx + 0xCu, c.eax);
    W32(c.ecx + 0x10u, c.eax);
    W32(c.ecx + 0x14u, c.eax);
    c.edx = 0u;
    c.eax = c.edi + 0x38u;
    W32(c.eax, c.edx);
    W32(c.eax + 0x4u, c.edx);
    W32(c.eax + 0x8u, c.edx);
    W32(c.eax + 0xCu, c.edx);
    W32(c.eax + 0x10u, c.edx);
    c.esp = c.esp + 0xCu;
    c.esi = c.edi + 0x570u;
    W32(c.eax + 0x14u, c.edx);
    CallAt(c, 0x00015810, 0x002CDC42);
    c.ecx = R32(c.edi + 0x574u);
    Push(c, 0x9u);
    c.edx = c.edi + 0x57Cu;
    c.eax = c.esp + 0x10u;
    W32(c.esp + 0x10u, c.ecx);
    CallAt(c, 0x000209C0, 0x002CDC5D);
    c.esi = c.edi + 0x354u;
    W32(c.edi + 0x58Cu, c.ebp);
    W32(c.edi + 0x590u, c.ebp);
    CallAt(c, 0x00015810, 0x002CDC74);
    c.edx = R32(c.edi + 0x358u);
    W32(c.esp + 0xCu, c.edx);
    Push(c, 0x9u);
    c.edx = c.edi + 0x360u;
    c.eax = c.esp + 0x10u;
    CallAt(c, 0x000209C0, 0x002CDC8F);
    c.esi = Pop(c);
    W32(c.edi + 0x370u, c.ebp);
    W32(c.edi + 0x374u, c.ebp);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    c.ecx = Pop(c);
    return Ret(c);
}

// CL_UpdateGrenadeButton (002D58B0): the grenade key read; after the hold time, the selected grenade weapon chosen
// and cl_greadeButtonDown set, else cl_altFireButtonDown with the alt fire flag
void CL_UpdateGrenadeButton(X86Context& c) {
    Push(c, c.esi);
    c.esi = 0x934038u;
    CallAt(c, 0x002ABFE0, 0x002D58BB);
    c.eax = R32(0x971AA8u);
    if (c.eax == 0) goto loc_002D5943;
    c.eax = R32(0x97257Cu);
    if ((((c.eax >> 8) & 0xFF) & 0x40u) != 0) goto loc_002D5943;
    if ((R32(0x972610u) & 0x106000u) != 0) goto loc_002D5943;
    c.eax = R32(0x97253Cu);
    c.esi = R32(0x94C23Cu);
    c.edx = R32(0x94ABB4u);
    c.ecx = c.eax;
    c.ecx = c.ecx - c.esi;
    if (int32_t(c.ecx) < int32_t(c.edx)) goto loc_002D5943;
    Push(c, c.eax);
    Push(c, 0x82DED4u);
    CallAt(c, 0x002A93D0, 0x002D58FE);
    Push(c, 0x94C230u);
    CallAt(c, 0x0029FE40, 0x002D5908);
    c.esi = uint32_t(int32_t(int8_t(uint32_t(R8(0x97294Cu)))));
    c.esp = c.esp + 0xCu;
    if (c.esi == 0) goto loc_002D5943;
    c.edx = c.esi;
    CallAt(c, 0x00276900, 0x002D591D);
    if (c.eax == 0) goto loc_002D5943;
    CallAt(c, 0x002CDE20, 0x002D5926);
    SetLow8(c.eax, (c.eax != 0) ? 1u : 0u);
    if ((c.eax & 0xFF) == 0) goto loc_002D5943;
    Push(c, 0x3F800000u);
    Push(c, 0x8351A8u);
    CallAt(c, 0x0029FDD0, 0x002D593E);
    c.esp = c.esp + 0x8u;
    c.esi = Pop(c);
    return Ret(c);
loc_002D5943:
    if ((R32(0x972610u) & 0x100000u) != 0) {
        Push(c, 0x3F800000u);
        Push(c, 0x835190u);
        CallAt(c, 0x0029FDD0, 0x002D595E);
        c.esp = c.esp + 0x8u;
    }
    c.esi = Pop(c);
    return Ret(c);
}

// G_DObjCreateForEnt (002E3670): an entity's DObj allocated, built and created; the entity queued for removal when
// there is no memory (in: EDI)
void G_DObjCreateForEnt(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.edi + 0x22Cu);
    if (c.eax != 0) goto loc_002E36E9;
    c.eax = R32(c.edi + 0x220u);
    ua = c.eax; ub = 0xFFFFFFFFu;
    Push(c, c.esi);
    if (ua == ub) goto loc_002E36AF;
    if (int32_t(c.eax) < 0) goto loc_002E369B;
    if (int32_t(c.eax) >= int32_t(0x63u)) goto loc_002E369B;
    c.ecx = R32(0x95F638u);
    c.eax = R32(c.ecx + c.eax * 4 + 0x38u);
    goto loc_002E369D;
loc_002E369B:
    c.eax = 0u;
loc_002E369D:
    Push(c, 0xA0u);
    Push(c, 0x10u);
    c.ecx = c.eax;
    CallAt(c, 0x0028C0F0, 0x002E36AB);
    if (c.eax != 0) goto loc_002E36BE;
loc_002E36AF:
    Push(c, 0xA0u);
    Push(c, 0x10u);
    CallAt(c, 0x00042C50, 0x002E36BB);
    c.esp = c.esp + 0x8u;
loc_002E36BE:
    c.esi = c.eax;
    if (c.esi != 0) {
        c.eax = R32(c.edi + 0x220u);
        CallAt(c, 0x0023AFF0, 0x002E36CF);
        goto loc_002E36D3;
    }
    c.eax = 0u;
loc_002E36D3:
    W32(c.edi + 0x22Cu, c.eax);
    c.eax = R32(c.edi + 0x224u);
    Push(c, c.eax);
    CallAt(c, 0x0024CB10, 0x002E36E5);
    c.esp = c.esp + 0x4u;
    c.esi = Pop(c);
loc_002E36E9:
    c.edx = R32(c.edi + 0x22Cu);
    c.eax = R32(c.esp + 0x8u);
    c.ecx = R32(c.esp + 0x10u);
    Push(c, c.edx);
    c.edx = R32(c.esp + 0x8u);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x14u);
    CallAt(c, 0x00245FF0, 0x002E3706);
    c.ecx = R32(c.edi + 0x22Cu);
    c.esp = c.esp + 0x8u;
    W32(c.ecx + 0x88u, c.edi);
    return Ret(c, 0x10);
}

// G_EntLinkToWithOffset (002E44B0): an entity linked to another's tag, with an origin and angle offset turned into an
// axis (in: EAX, EDX, ECX)
void G_EntLinkToWithOffset(X86Context& c) {
    c.esp = c.esp - 0xCu;
    Push(c, c.esi);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x18u);
    c.esi = c.edx;
    Push(c, c.ecx);
    Push(c, c.esi);
    CallAt(c, 0x002DF740, 0x002E44C2);
    c.esp = c.esp + 0xCu;
    if (c.eax == 0) {
        c.esi = Pop(c);
        c.esp = c.esp + 0xCu;
        return Ret(c);
    }
    c.edx = R32(c.esp + 0x1Cu);
    Push(c, c.ebx);
    Push(c, c.ebp);
    c.ebp = R32(c.esi + 0x3CCu);
    Push(c, c.edi);
    c.ebx = c.ebp + 0x10u;
    Push(c, c.ebx);
    c.esi = c.ebx + 0x18u;
    Push(c, c.edx);
    c.edi = c.esp + 0x18u;
    CallAt(c, 0x002A2AF0, 0x002E44EC);
    c.xmm[0] = X86Xmm{};
    c.eax = R32(c.esp + 0x2Cu);
    c.xmm[1] = c.xmm[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x18u);
    W32(c.ebx + 0xCu, c.xmm[1].u[0]);
    c.xmm[1] = c.xmm[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x1Cu);
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x20u);
    W32(c.ebx + 0x10u, c.xmm[1].u[0]);
    W32(c.ebx + 0x14u, c.xmm[0].u[0]);
    c.ecx = R32(c.eax);
    W32(c.ebp + 0x34u, c.ecx);
    c.edx = R32(c.eax + 0x4u);
    c.esp = c.esp + 0x8u;
    W32(c.ebp + 0x38u, c.edx);
    c.eax = R32(c.eax + 0x8u);
    c.edi = Pop(c);
    W32(c.ebp + 0x3Cu, c.eax);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    c.eax = 0x1u;
    c.esi = Pop(c);
    c.esp = c.esp + 0xCu;
    return Ret(c);
}

// SV_RestartClient (002F2E70): the client restarted: connected again, its game called and a game frame run (in: EDI,
// EDX)
void SV_RestartClient(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x927E8Cu);
    c.ecx = c.edi;
    c.ecx = c.ecx - c.eax;
    c.eax = 0x22B63CBFu;
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.ecx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }
    c.ecx = R32(0x95F534u);
    c.edx = uint32_t(int32_t(c.edx) >> 9u);
    c.eax = c.edx;
    c.eax = c.eax >> 31u;
    Push(c, c.ebx);
    c.ebx = R32(c.esp + 0xCu);
    c.eax = c.eax + c.edx;
    Push(c, c.esi);
    c.esi = R32(c.ecx + c.eax * 4 + 0x4u);
    c.eax = R32(c.esi + 0x224u);
    W32(c.edi + 0x164u, c.eax);
    c.eax = R32(c.esi + 0x224u);
    Push(c, c.eax);
    CallAt(c, 0x00251730, 0x002F2EB2);
    c.edx = R32(0x95F50Cu);
    W32(c.edi + 0x168u, 0xFFFFFFFFu);
    c.esi = R32(c.esi + 0x224u);
    Push(c, c.esi);
    Push(c, 0x3u);
    CallAt(c, 0x002A84E0, 0x002F2ED0);
    c.eax = R32(c.esp + 0x18u);
    c.esp = c.esp + 0xCu;
    if (c.eax != 0) {
        if (c.ebx != 0) goto loc_002F2F45;
    }
    Push(c, 0x32u);
    CallAt(c, 0x002C4E50, 0x002F2EE6);
    c.eax = R32(0x93FC28u);
    c.esp = c.esp + 0x4u;
    c.eax = c.eax + 1u;
    ua = c.eax;
    W32(0x93FC28u, c.eax);
    c.esi = 0x1u;
    if (ua == 0) {
        W32(0x93FC28u, c.esi);
    }
    c.edx = R32(0x95F50Cu);
    Push(c, c.ebx);
    Push(c, 0x7u);
    W32(0x95F510u, c.esi);
    CallAt(c, 0x002A84E0, 0x002F2F15);
    c.eax = R32(0x93FC28u);
    c.esp = c.esp + 0x8u;
    c.eax = c.eax + 1u;
    ua = c.eax;
    W32(0x93FC28u, c.eax);
    if (ua == 0) {
        W32(0x93FC28u, c.esi);
    }
    Push(c, 0x32u);
    W32(0x95F510u, c.esi);
    CallAt(c, 0x00274660, 0x002F2F38);
    c.esp = c.esp + 0x4u;
    W32(0x95F510u, 0x0u);
loc_002F2F45:
    c.esi = Pop(c);
    c.ebx = Pop(c);
    return Ret(c);
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(002704C0) { decomp::Weapon_FireBullet(ctx); }
DECOMP_FUNC(0028BE30) { decomp::Stream_SkeletonDirName(ctx); }
DECOMP_FUNC(0028BE40) { decomp::Stream_AnimFileDirName(ctx); }
DECOMP_FUNC(0028BE50) { decomp::Stream_SceneAnimDirName(ctx); }
DECOMP_FUNC(0028BE60) { decomp::Stream_AnimDirName(ctx); }
DECOMP_FUNC(0028BE70) { decomp::Stream_MeshDirName(ctx); }
DECOMP_FUNC(0028BE80) { decomp::Stream_MeshFileDirName(ctx); }
DECOMP_FUNC(0028BE90) { decomp::Stream_TextureDirName(ctx); }
DECOMP_FUNC(0028EE00) { decomp::Stream_LoadStb(ctx); }
DECOMP_FUNC(00293080) { decomp::Sys_ReturnFalse_293080(ctx); }
DECOMP_FUNC(002930B0) { decomp::Sys_EmptyStub_2930B0(ctx); }
DECOMP_FUNC(00293110) { decomp::Sys_ReturnFalse_293110(ctx); }
DECOMP_FUNC(00293440) { decomp::IntList16_Add(ctx); }
DECOMP_FUNC(00293810) { decomp::Sys_EmptyStub_293810(ctx); }
DECOMP_FUNC(00293820) { decomp::Sys_EmptyStub_293820(ctx); }
DECOMP_FUNC(00296770) { decomp::Com_EmptyStub_296770(ctx); }
DECOMP_FUNC(00297090) { decomp::Com_ErrorTest_f(ctx); }
DECOMP_FUNC(00298490) { decomp::Zone_FindAssetByName(ctx); }
DECOMP_FUNC(0029AD80) { decomp::Zone_FindAssetByHash(ctx); }
DECOMP_FUNC(0029BDD0) { decomp::RcString_MakeUnique(ctx); }
DECOMP_FUNC(0029D650) { decomp::FxComponent_IsDone(ctx); }
DECOMP_FUNC(0029D740) { decomp::SoundComponent_IsDone(ctx); }
DECOMP_FUNC(002A8190) { decomp::Com_EmptyStub_2A8190(ctx); }
DECOMP_FUNC(002A8870) { decomp::Com_SetFlag93FCD0(ctx); }
DECOMP_FUNC(002A8880) { decomp::Com_EmptyStub_2A8880(ctx); }
DECOMP_FUNC(002AA000) { decomp::Com_EmptyStub_2AA000(ctx); }
DECOMP_FUNC(002AA0C0) { decomp::Actor_IsFlag1000Set(ctx); }
DECOMP_FUNC(002AA800) { decomp::Msg_Clear(ctx); }
DECOMP_FUNC(002AB7B0) { decomp::CL_Disconnect_f(ctx); }
DECOMP_FUNC(002AD770) { decomp::Actor_GetProneBlend(ctx); }
DECOMP_FUNC(002B0C10) { decomp::PathNode_DisableLink(ctx); }
DECOMP_FUNC(002B0C70) { decomp::PathNode_CanSee_2(ctx); }
DECOMP_FUNC(002B13B0) { decomp::Netchan_Process(ctx); }
DECOMP_FUNC(002B2790) { decomp::Model_GetBounds(ctx); }
DECOMP_FUNC(002B8200) { decomp::SV_ConnectionlessPacket(ctx); }
DECOMP_FUNC(002B9740) { decomp::Path_RecordDisconnectedLink(ctx); }
DECOMP_FUNC(002BA050) { decomp::Actor_SetStanceLimitsFromNode(ctx); }
DECOMP_FUNC(002BA0D0) { decomp::PathNode_RevokeClaim(ctx); }
DECOMP_FUNC(002BE510) { decomp::G_EntUpdateLinkTag(ctx); }
DECOMP_FUNC(002C5AC0) { decomp::Scr_ClearStringSets(ctx); }
DECOMP_FUNC(002C5E30) { decomp::SP_worldspawn(ctx); }
DECOMP_FUNC(002CDBC0) { decomp::G_ClearCheckpoint(ctx); }
DECOMP_FUNC(002D58B0) { decomp::CL_UpdateGrenadeButton(ctx); }
DECOMP_FUNC(002E3670) { decomp::G_DObjCreateForEnt(ctx); }
DECOMP_FUNC(002E44B0) { decomp::G_EntLinkToWithOffset(ctx); }
DECOMP_FUNC(002F2E70) { decomp::SV_RestartClient(ctx); }
