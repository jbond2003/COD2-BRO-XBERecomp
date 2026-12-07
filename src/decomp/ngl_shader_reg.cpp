// The material shaders' (cdGun, cdGlass, cdWorld, cdSky ...) small set-up functions, one copy for each shader class:
// the creator that puts the class's vtable in place, the start-up registration of the class's name with its creator
// in the shader factory map, the Init that makes the class's single instance, and the Register that gives the shader
// its id, its name in the shader map and its shader constants. The copies differ only in their class's vtable, name,
// globals and their own return addresses, so one function per kind takes those, and the DECOMP_FUNC lines at the
// bottom are the table of copies.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction: registers, pushes, the game's return addresses (each copy's start plus the
// same offsets) and its stack frames as in its code.
#include <initializer_list>

#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

constexpr uint32_t kShaderFactoryMap = 0x00902AD4;  // class name -> creator
constexpr uint32_t kShaderMap = 0x00902AC0;         // shader name -> shader
constexpr uint32_t kShaderList = 0x00909904;        // every shader instance, linked through +4
constexpr uint32_t kShaderBaseVtable = 0x007B3EC0;
constexpr uint32_t kShaderNextId = 0x009028EC;
constexpr uint32_t kMapInsert = 0x00093C70;       // thiscall (key, value), ret 8
constexpr uint32_t kNameCtor = 0x00011060;        // the name object made from a C string (thiscall, ret 4)
constexpr uint32_t kAlloc = 0x00042C10;           // the heap allocation (cdecl (size))
constexpr uint32_t kSetVertexConst = 0x000761F0;  // cdecl (slot, name, value)
constexpr uint32_t kSetPixelConst = 0x00076210;   // cdecl (slot, value)

// cdX creator (p): the class's vtable put at p when p is not null
void cd_Construct(X86Context& c, uint32_t, uint32_t vtable) {
    c.eax = R32(c.esp + 4);
    if (c.eax != 0) W32(c.eax, vtable);
    Ret(c);
}

// the class name registration run at start up: the name object made in a 0x20-byte stack frame, and (name, creator)
// put in the shader factory map
void cd_RegisterName(X86Context& c, uint32_t start, uint32_t name, uint32_t creator) {
    c.esp -= 0x20;
    Push(c, name);
    c.ecx = c.esp + 4;
    CallAt(c, kNameCtor, start + 0x11);
    Push(c, creator);
    c.eax = c.esp + 4;
    Push(c, c.eax);
    c.ecx = kShaderFactoryMap;
    CallAt(c, kMapInsert, start + 0x25);
    c.esp += 0x20;
    Ret(c);
}

// cdX_Init: the class's instance allocated (12 bytes), linked at the head of the shader list with the base vtable,
// then given its own, its bit cleared in the shader flags, and stored in its global (0 when the allocation fails)
void cd_Init(X86Context& c, uint32_t start, uint32_t vtable, uint32_t flags, uint32_t mask, uint32_t global) {
    Push(c, 0xC);
    CallAt(c, kAlloc, start + 7);
    c.esp += 4;
    if (c.eax == 0) {
        W32(global, 0);
        Ret(c);
        return;
    }
    W32(c.eax, kShaderBaseVtable);
    c.ecx = R32(kShaderList);
    W32(c.eax + 4, c.ecx);
    W32(kShaderList, c.eax);
    W32(c.eax, vtable);
    W8(flags, uint8_t(R8(flags) & mask));
    W32(global, c.eax);
    Ret(c);
}

// cdX_Register (this): its id (+8) the next shader id, its name (vtable +4, twice: into a 0x20-byte stack frame, then
// for the map) put in the shader map, then its shader constants set: one vertex constant (slot p[2], name p[1], value
// [p[0]]) and one or two pixel constants (slot p[4], value [p[3]]; slot p[6], value [p[5]])
void cd_Register(X86Context& c, uint32_t start, const uint32_t* p, bool three) {
    c.eax = R32(kShaderNextId);
    c.esp -= 0x20;
    Push(c, c.esi);
    c.esi = c.ecx;
    W32(c.esi + 8, c.eax);
    c.edx = R32(kShaderNextId);
    c.edx += 1;
    c.eax = c.esp + 4;
    W32(kShaderNextId, c.edx);
    c.edx = R32(c.esi);
    Push(c, c.eax);
    CallAt(c, R32(c.edx + 4), start + 0x25);
    c.edx = R32(c.esi);
    Push(c, c.esi);
    c.eax = c.esp + 8;
    Push(c, c.eax);
    c.ecx = c.esi;
    CallAt(c, R32(c.edx + 4), start + 0x32);
    Push(c, c.eax);
    c.ecx = kShaderMap;
    CallAt(c, kMapInsert, start + 0x3D);
    c.ecx = R32(p[0]);
    Push(c, c.ecx);
    Push(c, p[1]);
    Push(c, p[2]);
    CallAt(c, kSetVertexConst, start + 0x53);
    c.edx = R32(p[3]);
    Push(c, c.edx);
    Push(c, p[4]);
    CallAt(c, kSetPixelConst, start + 0x64);
    if (three) {
        c.eax = R32(p[5]);
        Push(c, c.eax);
        Push(c, p[6]);
        CallAt(c, kSetPixelConst, start + 0x74);
        c.esp += 0x1C;
    } else {
        c.esp += 0x14;
    }
    c.esi = Pop(c);
    c.esp += 0x20;
    Ret(c);
}
void cd_Register2(X86Context& c, uint32_t start, std::initializer_list<uint32_t> p) { cd_Register(c, start, p.begin(), false); }
void cd_Register3(X86Context& c, uint32_t start, std::initializer_list<uint32_t> p) { cd_Register(c, start, p.begin(), true); }

}  // namespace
}  // namespace decomp

using namespace decomp;

// the copies: start, then the class's vtable, name, creator, globals and constants
DECOMP_FUNC(00046900) { cd_Register2(ctx, 0x00046900, {0x008996E4, 0x00897AD0, 0x00901F88, 0x008997D8, 0x00901F90}); }  // cdDebug_Register
DECOMP_FUNC(00047230) { cd_Register2(ctx, 0x00047230, {0x008998D4, 0x00897C00, 0x00901F98, 0x008999C8, 0x00901FA0}); }  // ShaderPCUV_Register
DECOMP_FUNC(00047A50) { cd_Register3(ctx, 0x00047A50, {0x00899B44, 0x00897D30, 0x00901FAC, 0x00899C38, 0x00901FB4, 0x00899D30, 0x00901FA8}); }  // cdGunSight_Register
DECOMP_FUNC(00047AD0) { cd_Init(ctx, 0x00047AD0, 0x007B43EC, 0x00901E8D, 0x000000FD, 0x00901ED4); }  // cdGunSight_Init
DECOMP_FUNC(00047D70) { cd_Construct(ctx, 0x00047D70, 0x007B441C); }  // cdGunSight_Draw
DECOMP_FUNC(00047D80) { cd_RegisterName(ctx, 0x00047D80, 0x007B4410, 0x00047D70); }  // cdGunSight_Draw
DECOMP_FUNC(00048260) { cd_Register3(ctx, 0x00048260, {0x00899EB4, 0x00897E70, 0x00901FC0, 0x00899FA8, 0x00901FBC, 0x0089A0A0, 0x00901FC8}); }  // cdGun_Register
DECOMP_FUNC(000482E0) { cd_Init(ctx, 0x000482E0, 0x007B46C8, 0x00901E8D, 0x000000FE, 0x00901EDC); }  // cdGun_Init
DECOMP_FUNC(00048590) { cd_RegisterName(ctx, 0x00048590, 0x007B46EC, 0x00048580); }  // cdGun_Draw
DECOMP_FUNC(00048990) { cd_Init(ctx, 0x00048990, 0x007B4990, 0x00901E8C, 0x000000BF, 0x00901EE4); }  // cdGlass_Init
DECOMP_FUNC(000489D0) { cd_Construct(ctx, 0x000489D0, 0x007B49C4); }  // cdGlass_Init
DECOMP_FUNC(000489E0) { cd_RegisterName(ctx, 0x000489E0, 0x007B49B4, 0x000489D0); }  // cdGlass_Init
DECOMP_FUNC(00049BF0) { cd_Init(ctx, 0x00049BF0, 0x007B4C78, 0x00901E8E, 0x000000FE, 0x00901EEC); }  // cdSimpleAlpha_Init
DECOMP_FUNC(0004A860) { cd_Construct(ctx, 0x0004A860, 0x007B4CAC); }  // cdSimpleAlpha_AddToList
DECOMP_FUNC(0004A870) { cd_RegisterName(ctx, 0x0004A870, 0x007B4C9C, 0x0004A860); }  // cdSimpleAlpha_AddToList
DECOMP_FUNC(0004ACA0) { cd_Register3(ctx, 0x0004ACA0, {0x0089B2A4, 0x00898230, 0x00902024, 0x0089B398, 0x00902030, 0x0089B490, 0x0090202C}); }  // cdPropeller_Register
DECOMP_FUNC(0004AD20) { cd_Init(ctx, 0x0004AD20, 0x007B4F58, 0x00901E8D, 0x000000BF, 0x00901EF4); }  // cdPropeller_Init
DECOMP_FUNC(0004B080) { cd_Construct(ctx, 0x0004B080, 0x007B4F88); }  // cdPropeller_AddToList
DECOMP_FUNC(0004B090) { cd_RegisterName(ctx, 0x0004B090, 0x007B4F7C, 0x0004B080); }  // cdPropeller_AddToList
DECOMP_FUNC(0004B4A0) { cd_Register3(ctx, 0x0004B4A0, {0x0089B594, 0x00898370, 0x00902040, 0x0089B688, 0x0090203C, 0x0089B780, 0x00902038}); }  // cdDecal_Register
DECOMP_FUNC(0004B520) { cd_Init(ctx, 0x0004B520, 0x007B5228, 0x00901E8C, 0x000000EF, 0x00901F00); }  // cdDecal_Init
DECOMP_FUNC(0004B840) { cd_Construct(ctx, 0x0004B840, 0x007B5254); }  // cdDecal_Draw
DECOMP_FUNC(0004B850) { cd_RegisterName(ctx, 0x0004B850, 0x007B524C, 0x0004B840); }  // cdDecal_Draw
DECOMP_FUNC(0004BC40) { cd_Register3(ctx, 0x0004BC40, {0x0089BAA4, 0x008984B0, 0x00902054, 0x0089BB98, 0x0090204C, 0x0089BC90, 0x00902050}); }  // cdChar_Register
DECOMP_FUNC(0004BCC0) { cd_Init(ctx, 0x0004BCC0, 0x007B54F8, 0x00901E8C, 0x000000FB, 0x00901F08); }  // cdChar_Init
DECOMP_FUNC(0004BF60) { cd_Construct(ctx, 0x0004BF60, 0x007B551C); }  // cdChar_Draw
DECOMP_FUNC(0004BF70) { cd_RegisterName(ctx, 0x0004BF70, 0x008329A0, 0x0004BF60); }  // cdChar_Draw
DECOMP_FUNC(0004C410) { cd_Init(ctx, 0x0004C410, 0x007B57C8, 0x00901E8D, 0x000000DF, 0x00901F10); }  // cdPrelit_Init
DECOMP_FUNC(0004C690) { cd_RegisterName(ctx, 0x0004C690, 0x007B57EC, 0x0004C680); }  // cdPrelit_Draw
DECOMP_FUNC(0004CAF0) { cd_Register3(ctx, 0x0004CAF0, {0x0089C2A4, 0x00898730, 0x00902080, 0x0089C398, 0x00902078, 0x0089C490, 0x0090207C}); }  // cdAirplaneMetal_Register
DECOMP_FUNC(0004CB70) { cd_Init(ctx, 0x0004CB70, 0x007B5A98, 0x00901E8C, 0x000000FE, 0x00901F18); }  // cdAirplaneMetal_Init
DECOMP_FUNC(0004CBC0) { cd_RegisterName(ctx, 0x0004CBC0, 0x007B5ABC, 0x0004CBB0); }  // cdAirplaneMetal_Init
DECOMP_FUNC(0004D400) { cd_Register3(ctx, 0x0004D400, {0x0089C624, 0x00898870, 0x00902090, 0x0089C718, 0x0090208C, 0x0089C810, 0x00902098}); }  // cdSimpleUVAnim_Register
DECOMP_FUNC(0004D520) { cd_Init(ctx, 0x0004D520, 0x007B5D78, 0x00901E8E, 0x000000F7, 0x00901F20); }  // cdSimpleUVAnim_Init
DECOMP_FUNC(0004D880) { cd_Construct(ctx, 0x0004D880, 0x007B5DAC); }  // cdSimpleUVAnim_Draw
DECOMP_FUNC(0004D890) { cd_RegisterName(ctx, 0x0004D890, 0x007B5D9C, 0x0004D880); }  // cdSimpleUVAnim_Draw
DECOMP_FUNC(0004DCA0) { cd_Register2(ctx, 0x0004DCA0, {0x0089C914, 0x008989B0, 0x009020A4, 0x0089CA08, 0x009020A0}); }  // cdSimplePrelit_Register
DECOMP_FUNC(0004DD10) { cd_Init(ctx, 0x0004DD10, 0x007B6058, 0x00901E8E, 0x000000FB, 0x00901F28); }  // cdSimplePrelit_Init
DECOMP_FUNC(0004DF50) { cd_Construct(ctx, 0x0004DF50, 0x007B608C); }  // cdSimplePrelit_Draw
DECOMP_FUNC(0004DF60) { cd_RegisterName(ctx, 0x0004DF60, 0x007B607C, 0x0004DF50); }  // cdSimplePrelit_Draw
DECOMP_FUNC(0004E390) { cd_Register3(ctx, 0x0004E390, {0x0089CB84, 0x00898AF0, 0x009020B8, 0x0089CC78, 0x009020B4, 0x0089CD70, 0x009020B0}); }  // cdSimple_Register
DECOMP_FUNC(0004E410) { cd_Init(ctx, 0x0004E410, 0x007B6338, 0x00901E8D, 0x0000007F, 0x00901F30); }  // cdSimple_Init
DECOMP_FUNC(0004E6B0) { cd_Construct(ctx, 0x0004E6B0, 0x007B6368); }  // cdSimple_Draw
DECOMP_FUNC(0004E6C0) { cd_RegisterName(ctx, 0x0004E6C0, 0x007B635C, 0x0004E6B0); }  // cdSimple_Draw
DECOMP_FUNC(0004E9D0) { cd_Construct(ctx, 0x0004E9D0, 0x007B6690); }  // cdRiver_Init
DECOMP_FUNC(0004E9E0) { cd_RegisterName(ctx, 0x0004E9E0, 0x007B6688, 0x0004E9D0); }  // cdRiver_Init
DECOMP_FUNC(00051100) { cd_Register3(ctx, 0x00051100, {0x0089E7F4, 0x00898EB0, 0x009021A4, 0x0089E8E8, 0x009021A0, 0x0089E9E0, 0x009021AC}); }  // cdWater_Register
DECOMP_FUNC(00051180) { cd_Init(ctx, 0x00051180, 0x007B6BD8, 0x00901E8E, 0x000000DF, 0x00901F48); }  // cdWater_Init
DECOMP_FUNC(000514C0) { cd_RegisterName(ctx, 0x000514C0, 0x007B6BFC, 0x000514B0); }  // cdWater_Draw
DECOMP_FUNC(00051910) { cd_Init(ctx, 0x00051910, 0x007B6EA8, 0x00901E8E, 0x000000BF, 0x00901F50); }  // cdWorldBlend_Init
DECOMP_FUNC(00051AD0) { cd_Construct(ctx, 0x00051AD0, 0x007B6EDC); }  // cdWorldBlend_AddToList
DECOMP_FUNC(00051AE0) { cd_RegisterName(ctx, 0x00051AE0, 0x007B6ECC, 0x00051AD0); }  // cdWorldBlend_AddToList
DECOMP_FUNC(00052B90) { cd_Register3(ctx, 0x00052B90, {0x0089F834, 0x00899130, 0x009021F8, 0x0089F928, 0x00902200, 0x0089FA20, 0x009021F4}); }  // cdWorldVertexLit_Register
DECOMP_FUNC(00052C10) { cd_Init(ctx, 0x00052C10, 0x007B7198, 0x00901E8F, 0x000000FE, 0x00901F60); }  // cdWorldVertexLit_Init
DECOMP_FUNC(00052E50) { cd_RegisterName(ctx, 0x00052E50, 0x007B71BC, 0x00052E40); }  // cdWorldVertexLit_Draw
DECOMP_FUNC(00053240) { cd_Init(ctx, 0x00053240, 0x007B7478, 0x00901E8E, 0x0000007F, 0x00901F68); }  // cdWorld_Init
DECOMP_FUNC(00053400) { cd_Construct(ctx, 0x00053400, 0x007B74A4); }  // cdWorld_AddToList
DECOMP_FUNC(00053410) { cd_RegisterName(ctx, 0x00053410, 0x007B749C, 0x00053400); }  // cdWorld_AddToList
DECOMP_FUNC(000543E0) { cd_Register3(ctx, 0x000543E0, {0x008A0844, 0x008993B0, 0x0090224C, 0x008A0938, 0x00902248, 0x008A0A30, 0x00902254}); }  // cdBackground_Register
DECOMP_FUNC(00054460) { cd_Init(ctx, 0x00054460, 0x007B7748, 0x00901E8C, 0x000000FD, 0x00901F78); }  // cdBackground_Init
DECOMP_FUNC(000546B0) { cd_RegisterName(ctx, 0x000546B0, 0x007B776C, 0x000546A0); }  // cdBackground_Draw
DECOMP_FUNC(00054A20) { cd_Register2(ctx, 0x00054A20, {0x008A0AE4, 0x008994F0, 0x0090225C, 0x008A0BD8, 0x00902264}); }  // cdSky_Register
DECOMP_FUNC(00054A90) { cd_Init(ctx, 0x00054A90, 0x007B7A20, 0x00901E8E, 0x000000EF, 0x00901F80); }  // cdSky_Init
DECOMP_FUNC(000552D0) { cd_Construct(ctx, 0x000552D0, 0x007B7A58); }  // cdSky_Draw
DECOMP_FUNC(000552E0) { cd_RegisterName(ctx, 0x000552E0, 0x007B7A48, 0x000552D0); }  // cdSky_Draw
DECOMP_FUNC(0007B600) { cd_Register2(ctx, 0x0007B600, {0x008BAEB4, 0x008BAFE0, 0x00903D68, 0x008BAFA8, 0x00903D64}); }  // nglSwizzleTextureLevels
DECOMP_FUNC(0007B920) { cd_RegisterName(ctx, 0x0007B920, 0x007C19E4, 0x0007B910); }  // a shader class at the end of the ngl code
