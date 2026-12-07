// The script object's named fields (key tables keyed by a name's hash): the small functions the game has one copy of
// for each field, which give a field its "undefined" value when it is missing (an int, a float, a byte, 0, a
// string), and which tell whether a field is set (an int or a float other than the undefined value, a non-empty
// string, a word other than 0). The copies of one kind differ only in the name hash, the undefined value they use and
// their own return addresses, so one function per kind takes those, and the DECOMP_FUNC lines at the bottom are the
// table of copies.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction: registers, pushes and the game's return addresses (each copy's start plus the
// same offsets) as in its code. The callees: GScr_GetEntScriptObject (0x11db20, cdecl: the entity's key table or 0),
// ScriptKeyTable_Find (0x11db70, thiscall (key): the value's address or 0), the key table's set (0x11ea10, thiscall
// (key, value)), the entity test through the pointer at 0x922214 (cdecl (ent)), and for strings the key table's
// string get (0x52bd10, thiscall (out, key): out), the string field's default (0x458da0 or another, thiscall (key))
// and ScriptString_Release (0x11d640, thiscall).
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

constexpr uint32_t kEmptyKeyTable = 0x00922E94;  // the key table of an entity that has none
constexpr uint32_t kGetScriptObject = 0x0011DB20;
constexpr uint32_t kKeyTableFind = 0x0011DB70;
constexpr uint32_t kKeyTableSet = 0x0011EA10;
constexpr uint32_t kKeyTableGetString = 0x0052BD10;
constexpr uint32_t kScriptStringRelease = 0x0011D640;
constexpr uint32_t kEntityTestPtr = 0x00922214;
constexpr uint32_t kUndefinedFloat = 0x00922EAC;
constexpr uint32_t kUndefinedByte = 0x00922ED0;

// ---- giving a missing field its undefined value (ent) ----

// the entity's key table into esi (0x11db20 on the argument at [esp+arg]), the empty table when it has none
void TableIntoEsi(X86Context& c, uint32_t arg, uint32_t ret) {
    c.eax = R32(c.esp + arg);
    Push(c, c.esi);
    Push(c, c.eax);
    CallAt(c, kGetScriptObject, ret);
    c.esi = c.eax;
    c.esp += 4;
    if (c.esi == 0) c.esi = kEmptyKeyTable;
}

// ScrField_InitInt (ent): the int field hash set to the undefined int at def (0x922ec0, for some fields 0x922eb4)
// when the entity's key table does not have it
void ScrField_InitInt(X86Context& c, uint32_t start, uint32_t hash, uint32_t def) {
    TableIntoEsi(c, 4, start + 0x0B);
    Push(c, hash);
    c.ecx = c.esi;
    CallAt(c, kKeyTableFind, start + 0x25);
    if (c.eax == 0) {
        c.eax = R32(def);
        Push(c, c.eax);
        Push(c, hash);
        c.ecx = c.esi;
        CallAt(c, kKeyTableSet, start + 0x3B);
    }
    c.esi = Pop(c);
    Ret(c);
}

// ScrField_InitZero (ent): the same with 0 (a null object or entity field)
void ScrField_InitZero(X86Context& c, uint32_t start, uint32_t hash) {
    TableIntoEsi(c, 4, start + 0x0B);
    Push(c, hash);
    c.ecx = c.esi;
    CallAt(c, kKeyTableFind, start + 0x25);
    if (c.eax == 0) {
        Push(c, c.eax);
        Push(c, hash);
        c.ecx = c.esi;
        CallAt(c, kKeyTableSet, start + 0x36);
    }
    c.esi = Pop(c);
    Ret(c);
}

// ScrField_InitFloat (ent): the same with the undefined float (0x922eac), passed through a stack slot (the pushed ecx)
void ScrField_InitFloat(X86Context& c, uint32_t start, uint32_t hash) {
    Push(c, c.ecx);
    TableIntoEsi(c, 8, start + 0x0C);
    Push(c, hash);
    c.ecx = c.esi;
    CallAt(c, kKeyTableFind, start + 0x26);
    if (c.eax == 0) {
        LoadSS(c, 0, R32(kUndefinedFloat));
        W32(c.esp + 4, c.xmm[0].u[0]);
        c.ecx = R32(c.esp + 4);
        Push(c, c.ecx);
        Push(c, hash);
        c.ecx = c.esi;
        CallAt(c, kKeyTableSet, start + 0x49);
    }
    c.esi = Pop(c);
    c.ecx = Pop(c);
    Ret(c);
}

// ScrField_InitByte (ent): the same with the undefined byte (0x922ed0), stored into the low byte of a stack slot (the
// pushed ecx) and passed as that whole word
void ScrField_InitByte(X86Context& c, uint32_t start, uint32_t hash) {
    Push(c, c.ecx);
    TableIntoEsi(c, 8, start + 0x0C);
    Push(c, hash);
    c.ecx = c.esi;
    CallAt(c, kKeyTableFind, start + 0x26);
    if (c.eax == 0) {
        SetLow8(c.ecx, R8(kUndefinedByte));
        W8(c.esp + 4, uint8_t(c.ecx));
        c.edx = R32(c.esp + 4);
        Push(c, c.edx);
        Push(c, hash);
        c.ecx = c.esi;
        CallAt(c, kKeyTableSet, start + 0x45);
    }
    c.esi = Pop(c);
    c.ecx = Pop(c);
    Ret(c);
}

// ScrField_InitString (ent): the entity's key table (or the empty one) passed to the field's own default setter
// (thiscall (hash))
void ScrField_InitString(X86Context& c, uint32_t start, uint32_t hash, uint32_t setter) {
    c.eax = R32(c.esp + 4);
    Push(c, c.eax);
    CallAt(c, kGetScriptObject, start + 0x0A);
    c.esp += 4;
    if (c.eax == 0) c.eax = kEmptyKeyTable;
    Push(c, hash);
    c.ecx = c.eax;
    CallAt(c, setter, start + 0x22);
    Ret(c);
}

// ---- whether a field is set (out, ent): out gets the answer, eax out ----

// the start of each test: the entity test (through 0x922214) and the key table, with esi saved (and ecx too when
// keep_ecx: a stack slot); false when either fails (out set to false and the function returned)
bool TestTable(X86Context& c, bool keep_ecx, uint32_t start) {
    const uint32_t d = keep_ecx ? 1 : 0;
    if (keep_ecx) Push(c, c.ecx);
    Push(c, c.esi);
    c.esi = R32(c.esp + 0xC + d * 4);
    Push(c, c.esi);
    CallAt(c, R32(kEntityTestPtr), start + 0x0C + d);
    c.esp += 4;
    if (c.eax != 0) {
        Push(c, c.esi);
        CallAt(c, kGetScriptObject, start + 0x19 + d);
        c.esp += 4;
        if (c.eax != 0) return true;
    }
    c.eax = R32(c.esp + 8 + d * 4);
    W8(c.eax, 0);
    c.esi = Pop(c);
    if (keep_ecx) c.ecx = Pop(c);
    Ret(c);
    return false;
}

// ScrField_IsIntSet (out, ent): whether the int field is there with a value other than the undefined int at def
// (0x922ec0, for some 0x922eb4); a missing field reads as undefined. ecx is left with the undefined int, its low byte
// the answer
void ScrField_IsIntSet(X86Context& c, uint32_t start, uint32_t hash, uint32_t def) {
    if (!TestTable(c, false, start)) return;
    Push(c, hash);
    c.ecx = c.eax;
    CallAt(c, kKeyTableFind, start + 0x35);
    c.ecx = R32(def);
    c.eax = c.eax != 0 ? R32(c.eax) : c.ecx;
    const bool set = c.eax != c.ecx;
    c.eax = R32(c.esp + 8);
    SetLow8(c.ecx, set ? 1 : 0);
    W8(c.eax, uint8_t(c.ecx));
    c.esi = Pop(c);
    Ret(c);
}

// ScrField_IsTrue (out, ent): whether the field is there with a word other than 0
void ScrField_IsTrue(X86Context& c, uint32_t start, uint32_t hash) {
    if (!TestTable(c, false, start)) return;
    Push(c, hash);
    c.ecx = c.eax;
    CallAt(c, kKeyTableFind, start + 0x35);
    c.eax = c.eax != 0 ? R32(c.eax) : 0;
    const bool set = c.eax != 0;
    c.eax = R32(c.esp + 8);
    SetLow8(c.ecx, set ? 1 : 0);
    W8(c.eax, uint8_t(c.ecx));
    c.esi = Pop(c);
    Ret(c);
}

// ScrField_IsFloatSet (out, ent): whether the float field is there with a value other than the undefined float
// (0x922eac; a NaN counts as set: ucomiss, then lahf and the parity test of ZF and PF); the value passes through a
// stack slot (the pushed ecx) into xmm1, xmm0 the undefined float
void ScrField_IsFloatSet(X86Context& c, uint32_t start, uint32_t hash) {
    if (!TestTable(c, true, start)) return;
    Push(c, hash);
    c.ecx = c.eax;
    CallAt(c, kKeyTableFind, start + 0x37);
    LoadSS(c, 0, R32(kUndefinedFloat));
    if (c.eax != 0) {
        c.eax = R32(c.eax);
    } else {
        W32(c.esp + 4, c.xmm[0].u[0]);
        c.eax = R32(c.esp + 4);
    }
    W32(c.esp + 4, c.eax);
    LoadSS(c, 1, R32(c.esp + 4));
    const float v = c.xmm[1].f[0], u = c.xmm[0].f[0];
    const bool equal = v == u;  // ordered and equal: ZF set, PF clear (a NaN sets both: not equal here)
    c.eax = equal ? 0 : 1;
    c.eax = R32(c.esp + 0xC);
    SetLow8(c.ecx, equal ? 0 : 1);
    W8(c.eax, uint8_t(c.ecx));
    c.esi = Pop(c);
    c.ecx = Pop(c);
    Ret(c);
}

// ScrField_IsStringSet (out, ent): whether the string field is a non-empty string: the key table's string get
// (0x52bd10) into a script string in the stack slot of the pushed ecx, its rep tested, the string released; dl the
// answer
void ScrField_IsStringSet(X86Context& c, uint32_t start, uint32_t hash) {
    if (!TestTable(c, true, start)) return;
    Push(c, hash);
    c.ecx = c.esp + 8;
    Push(c, c.ecx);
    c.ecx = c.eax;
    CallAt(c, kKeyTableGetString, start + 0x3C);
    c.ecx = R32(c.eax);
    c.esi = R32(c.esp + 0xC);
    SetLow8(c.edx, c.ecx != 0 ? 1 : 0);
    c.ecx = c.esp + 4;
    W8(c.esi, uint8_t(c.edx));
    CallAt(c, kScriptStringRelease, start + 0x52);
    c.eax = c.esi;
    c.esi = Pop(c);
    c.ecx = Pop(c);
    Ret(c);
}

constexpr uint32_t kUndefinedInt = 0x00922EC0;
constexpr uint32_t kUndefinedInt2 = 0x00922EB4;

}  // namespace
}  // namespace decomp

using namespace decomp;

// the copies: start, name hash (and the undefined value, or the string field's setter)
DECOMP_FUNC(00129210) { ScrField_InitInt(ctx, 0x00129210, 0xE2C9CCDD, kUndefinedInt); }
DECOMP_FUNC(00129250) { ScrField_IsIntSet(ctx, 0x00129250, 0xE2C9CCDD, kUndefinedInt); }
DECOMP_FUNC(001292B0) { ScrField_InitInt(ctx, 0x001292B0, 0x7F3C9F90, kUndefinedInt); }
DECOMP_FUNC(00129350) { ScrField_InitByte(ctx, 0x00129350, 0x19738AF8); }
DECOMP_FUNC(00129830) { ScrField_IsIntSet(ctx, 0x00129830, 0x9A652FCD, kUndefinedInt); }
DECOMP_FUNC(00129BC0) { ScrField_InitFloat(ctx, 0x00129BC0, 0x8166D37C); }
DECOMP_FUNC(00129C10) { ScrField_IsFloatSet(ctx, 0x00129C10, 0x8166D37C); }
DECOMP_FUNC(00129CF0) { ScrField_IsFloatSet(ctx, 0x00129CF0, 0x2297B461); }
DECOMP_FUNC(00129ED0) { ScrField_InitFloat(ctx, 0x00129ED0, 0xA22FA6BA); }
DECOMP_FUNC(00129F20) { ScrField_IsFloatSet(ctx, 0x00129F20, 0xA22FA6BA); }
DECOMP_FUNC(0012A9E0) { ScrField_InitFloat(ctx, 0x0012A9E0, 0x35EE66AF); }
DECOMP_FUNC(0012AA30) { ScrField_IsFloatSet(ctx, 0x0012AA30, 0x35EE66AF); }
DECOMP_FUNC(0012AD00) { ScrField_InitZero(ctx, 0x0012AD00, 0x6BD99ABB); }
DECOMP_FUNC(0012B400) { ScrField_InitFloat(ctx, 0x0012B400, 0xDF09FD77); }
DECOMP_FUNC(0012B450) { ScrField_IsFloatSet(ctx, 0x0012B450, 0xDF09FD77); }
DECOMP_FUNC(0012B580) { ScrField_InitFloat(ctx, 0x0012B580, 0x3873520A); }
DECOMP_FUNC(0012B660) { ScrField_InitString(ctx, 0x0012B660, 0x1A7E7545, 0x00458DA0); }
DECOMP_FUNC(0012B690) { ScrField_IsStringSet(ctx, 0x0012B690, 0x1A7E7545); }
DECOMP_FUNC(0012B870) { ScrField_IsIntSet(ctx, 0x0012B870, 0x8473DD9D, kUndefinedInt); }
DECOMP_FUNC(0012B970) { ScrField_InitZero(ctx, 0x0012B970, 0x384AD510); }
DECOMP_FUNC(0012BAF0) { ScrField_InitString(ctx, 0x0012BAF0, 0x05D2529A, 0x00458DA0); }
DECOMP_FUNC(0012BB80) { ScrField_InitFloat(ctx, 0x0012BB80, 0x07355C08); }
DECOMP_FUNC(0012BBD0) { ScrField_IsFloatSet(ctx, 0x0012BBD0, 0x07355C08); }
DECOMP_FUNC(0012BE10) { ScrField_InitInt(ctx, 0x0012BE10, 0x380A75C4, kUndefinedInt); }
DECOMP_FUNC(0012C010) { ScrField_InitFloat(ctx, 0x0012C010, 0xB873524F); }
DECOMP_FUNC(0012C190) { ScrField_InitFloat(ctx, 0x0012C190, 0xBE149B8C); }
DECOMP_FUNC(0012C1E0) { ScrField_IsFloatSet(ctx, 0x0012C1E0, 0xBE149B8C); }
DECOMP_FUNC(0012C980) { ScrField_InitFloat(ctx, 0x0012C980, 0x766FE577); }
DECOMP_FUNC(0012DA10) { ScrField_InitInt(ctx, 0x0012DA10, 0x147BEB00, kUndefinedInt); }
DECOMP_FUNC(0012DC90) { ScrField_InitByte(ctx, 0x0012DC90, 0x0FC14A52); }
DECOMP_FUNC(0012DD40) { ScrField_InitByte(ctx, 0x0012DD40, 0x2EECEFB8); }
DECOMP_FUNC(0012DF40) { ScrField_InitInt(ctx, 0x0012DF40, 0x54E90118, kUndefinedInt); }
DECOMP_FUNC(0012DFE0) { ScrField_InitFloat(ctx, 0x0012DFE0, 0x166FE566); }
DECOMP_FUNC(0012E100) { ScrField_IsIntSet(ctx, 0x0012E100, 0x06F63273, kUndefinedInt); }
DECOMP_FUNC(0012E2A0) { ScrField_InitFloat(ctx, 0x0012E2A0, 0x515816FA); }
DECOMP_FUNC(0012E2F0) { ScrField_IsFloatSet(ctx, 0x0012E2F0, 0x515816FA); }
DECOMP_FUNC(0012E510) { ScrField_IsIntSet(ctx, 0x0012E510, 0xC904BB71, kUndefinedInt); }
DECOMP_FUNC(0012EC30) { ScrField_InitZero(ctx, 0x0012EC30, 0x095A5675); }
DECOMP_FUNC(001469C0) { ScrField_InitString(ctx, 0x001469C0, 0x0030B1C2, 0x0045CD50); }
DECOMP_FUNC(0018E320) { ScrField_InitInt(ctx, 0x0018E320, 0x8BBF13FE, kUndefinedInt); }
DECOMP_FUNC(0018E360) { ScrField_IsIntSet(ctx, 0x0018E360, 0x8BBF13FE, kUndefinedInt); }
DECOMP_FUNC(0018E400) { ScrField_IsIntSet(ctx, 0x0018E400, 0x2EBDBC24, kUndefinedInt); }
DECOMP_FUNC(0018E820) { ScrField_InitInt(ctx, 0x0018E820, 0x8EF2AD7C, kUndefinedInt); }
DECOMP_FUNC(0018EC80) { ScrField_InitString(ctx, 0x0018EC80, 0x1FBF2135, 0x00458DA0); }
DECOMP_FUNC(0018ECB0) { ScrField_IsStringSet(ctx, 0x0018ECB0, 0x1FBF2135); }
DECOMP_FUNC(0018ED50) { ScrField_IsIntSet(ctx, 0x0018ED50, 0xC07C63AA, kUndefinedInt); }
DECOMP_FUNC(0018EDF0) { ScrField_IsIntSet(ctx, 0x0018EDF0, 0x95EC6A8D, kUndefinedInt); }
DECOMP_FUNC(0018F410) { ScrField_InitInt(ctx, 0x0018F410, 0xF3B8DCE5, kUndefinedInt); }
DECOMP_FUNC(0018F450) { ScrField_IsIntSet(ctx, 0x0018F450, 0xF3B8DCE5, kUndefinedInt); }
DECOMP_FUNC(0018F890) { ScrField_InitInt(ctx, 0x0018F890, 0xCE29C482, kUndefinedInt); }
DECOMP_FUNC(0018F8D0) { ScrField_IsIntSet(ctx, 0x0018F8D0, 0xCE29C482, kUndefinedInt); }
DECOMP_FUNC(0018F970) { ScrField_IsIntSet(ctx, 0x0018F970, 0xD66DCF8C, kUndefinedInt); }
DECOMP_FUNC(0018FA70) { ScrField_InitInt(ctx, 0x0018FA70, 0x03375C37, kUndefinedInt); }
DECOMP_FUNC(0018FAB0) { ScrField_IsIntSet(ctx, 0x0018FAB0, 0x03375C37, kUndefinedInt); }
DECOMP_FUNC(0018FB60) { ScrField_IsFloatSet(ctx, 0x0018FB60, 0x6C663F49); }
DECOMP_FUNC(0018FCD0) { ScrField_IsIntSet(ctx, 0x0018FCD0, 0x026E8E55, kUndefinedInt); }
DECOMP_FUNC(0018FE00) { ScrField_IsIntSet(ctx, 0x0018FE00, 0x8BBE4822, kUndefinedInt); }
DECOMP_FUNC(0018FE60) { ScrField_InitFloat(ctx, 0x0018FE60, 0xAFF9C3B8); }
DECOMP_FUNC(0018FEB0) { ScrField_IsFloatSet(ctx, 0x0018FEB0, 0xAFF9C3B8); }
DECOMP_FUNC(0018FF80) { ScrField_IsIntSet(ctx, 0x0018FF80, 0x0BFD0E20, kUndefinedInt); }
DECOMP_FUNC(00190070) { ScrField_InitInt(ctx, 0x00190070, 0x764918AE, kUndefinedInt2); }
DECOMP_FUNC(00190270) { ScrField_InitInt(ctx, 0x00190270, 0x175567A8, kUndefinedInt2); }
DECOMP_FUNC(00190450) { ScrField_InitInt(ctx, 0x00190450, 0x2266F963, kUndefinedInt); }
DECOMP_FUNC(00190490) { ScrField_IsIntSet(ctx, 0x00190490, 0x2266F963, kUndefinedInt); }
DECOMP_FUNC(00190540) { ScrField_IsFloatSet(ctx, 0x00190540, 0x6C663E5F); }
DECOMP_FUNC(00190610) { ScrField_IsIntSet(ctx, 0x00190610, 0x0FEDDBEA, kUndefinedInt); }
DECOMP_FUNC(001909A0) { ScrField_IsIntSet(ctx, 0x001909A0, 0xB7F3F874, kUndefinedInt2); }
DECOMP_FUNC(00190A40) { ScrField_IsIntSet(ctx, 0x00190A40, 0x460BF109, kUndefinedInt); }
DECOMP_FUNC(00190AD0) { ScrField_IsStringSet(ctx, 0x00190AD0, 0x0C4D3FA0); }
DECOMP_FUNC(00190DD0) { ScrField_InitInt(ctx, 0x00190DD0, 0x0CCEE5C1, kUndefinedInt2); }
DECOMP_FUNC(00191230) { ScrField_IsIntSet(ctx, 0x00191230, 0x05A82FED, kUndefinedInt); }
DECOMP_FUNC(001917A0) { ScrField_IsStringSet(ctx, 0x001917A0, 0xE5D3774F); }
DECOMP_FUNC(00191920) { ScrField_InitFloat(ctx, 0x00191920, 0x01757A0E); }
DECOMP_FUNC(00191A30) { ScrField_IsStringSet(ctx, 0x00191A30, 0x9C1519AC); }
DECOMP_FUNC(00191B70) { ScrField_IsIntSet(ctx, 0x00191B70, 0xBF9DC6E4, kUndefinedInt); }
DECOMP_FUNC(00191C10) { ScrField_IsIntSet(ctx, 0x00191C10, 0xDD7E1820, kUndefinedInt); }
DECOMP_FUNC(00191D10) { ScrField_InitInt(ctx, 0x00191D10, 0xBFC60F36, kUndefinedInt2); }
DECOMP_FUNC(00191E80) { ScrField_IsStringSet(ctx, 0x00191E80, 0x210B183C); }
DECOMP_FUNC(00191F20) { ScrField_IsIntSet(ctx, 0x00191F20, 0x7FA1FC35, kUndefinedInt); }
DECOMP_FUNC(001920E0) { ScrField_IsIntSet(ctx, 0x001920E0, 0x77123D19, kUndefinedInt); }
DECOMP_FUNC(001923A0) { ScrField_InitFloat(ctx, 0x001923A0, 0xB3845CC4); }
DECOMP_FUNC(001925B0) { ScrField_InitString(ctx, 0x001925B0, 0xEC0B8919, 0x00458DA0); }
DECOMP_FUNC(001925E0) { ScrField_IsStringSet(ctx, 0x001925E0, 0xEC0B8919); }
DECOMP_FUNC(001927C0) { ScrField_IsFloatSet(ctx, 0x001927C0, 0x14264808); }
DECOMP_FUNC(00192B50) { ScrField_IsStringSet(ctx, 0x00192B50, 0x83048760); }
DECOMP_FUNC(00192BF0) { ScrField_IsIntSet(ctx, 0x00192BF0, 0x4B1FAFE5, kUndefinedInt); }
DECOMP_FUNC(00192C90) { ScrField_IsIntSet(ctx, 0x00192C90, 0xBE5F9A9F, kUndefinedInt); }
DECOMP_FUNC(00192DC0) { ScrField_IsStringSet(ctx, 0x00192DC0, 0x9E8B61C4); }
DECOMP_FUNC(001930F0) { ScrField_IsFloatSet(ctx, 0x001930F0, 0x2D4A70B5); }
DECOMP_FUNC(00193360) { ScrField_IsFloatSet(ctx, 0x00193360, 0xC8B639CE); }
DECOMP_FUNC(001935D0) { ScrField_InitByte(ctx, 0x001935D0, 0xC0BB2676); }
DECOMP_FUNC(001937B0) { ScrField_InitInt(ctx, 0x001937B0, 0xFD6181BD, kUndefinedInt); }
DECOMP_FUNC(00193AD0) { ScrField_IsStringSet(ctx, 0x00193AD0, 0x81EA0DD3); }
DECOMP_FUNC(00193B70) { ScrField_IsIntSet(ctx, 0x00193B70, 0xB61A7388, kUndefinedInt); }
DECOMP_FUNC(00193E30) { ScrField_InitInt(ctx, 0x00193E30, 0x4A3B5A6C, kUndefinedInt); }
DECOMP_FUNC(00193E70) { ScrField_IsIntSet(ctx, 0x00193E70, 0x4A3B5A6C, kUndefinedInt); }
DECOMP_FUNC(00194180) { ScrField_IsIntSet(ctx, 0x00194180, 0x60A41C54, kUndefinedInt); }
DECOMP_FUNC(00194220) { ScrField_IsIntSet(ctx, 0x00194220, 0xE5F891D2, kUndefinedInt); }
DECOMP_FUNC(00194280) { ScrField_InitInt(ctx, 0x00194280, 0x810BB259, kUndefinedInt); }
DECOMP_FUNC(001942C0) { ScrField_IsIntSet(ctx, 0x001942C0, 0x810BB259, kUndefinedInt); }
DECOMP_FUNC(00194490) { ScrField_IsStringSet(ctx, 0x00194490, 0xBF1ECAAA); }
DECOMP_FUNC(00194530) { ScrField_IsIntSet(ctx, 0x00194530, 0x629AFC27, kUndefinedInt); }
DECOMP_FUNC(00194680) { ScrField_IsFloatSet(ctx, 0x00194680, 0xC8B638D8); }
DECOMP_FUNC(00194750) { ScrField_IsIntSet(ctx, 0x00194750, 0x227464A0, kUndefinedInt); }
DECOMP_FUNC(001947B0) { ScrField_InitInt(ctx, 0x001947B0, 0xAA35A0B5, kUndefinedInt); }
DECOMP_FUNC(00194930) { ScrField_IsIntSet(ctx, 0x00194930, 0x0E22C955, kUndefinedInt); }
DECOMP_FUNC(00194C50) { ScrField_IsIntSet(ctx, 0x00194C50, 0x95B9EDC3, kUndefinedInt); }
DECOMP_FUNC(00194E20) { ScrField_IsIntSet(ctx, 0x00194E20, 0x77123C0F, kUndefinedInt); }
DECOMP_FUNC(00194ED0) { ScrField_IsFloatSet(ctx, 0x00194ED0, 0x6A80EC39); }
DECOMP_FUNC(00195040) { ScrField_IsIntSet(ctx, 0x00195040, 0xD4133AF2, kUndefinedInt); }
DECOMP_FUNC(001950A0) { ScrField_InitByte(ctx, 0x001950A0, 0xBE944753); }
DECOMP_FUNC(001951F0) { ScrField_InitInt(ctx, 0x001951F0, 0x2861269A, kUndefinedInt); }
DECOMP_FUNC(00195230) { ScrField_IsIntSet(ctx, 0x00195230, 0x2861269A, kUndefinedInt); }
DECOMP_FUNC(001955D0) { ScrField_IsIntSet(ctx, 0x001955D0, 0xEE885A52, kUndefinedInt); }
DECOMP_FUNC(00195780) { ScrField_IsStringSet(ctx, 0x00195780, 0x9F19950C); }
DECOMP_FUNC(001958B0) { ScrField_IsStringSet(ctx, 0x001958B0, 0xEC05B8E0); }
DECOMP_FUNC(001959E0) { ScrField_IsIntSet(ctx, 0x001959E0, 0x8CB5047A, kUndefinedInt2); }
DECOMP_FUNC(00195A80) { ScrField_IsIntSet(ctx, 0x00195A80, 0x0F865995, kUndefinedInt); }
DECOMP_FUNC(00196060) { ScrField_InitInt(ctx, 0x00196060, 0x1DE0C645, kUndefinedInt2); }
DECOMP_FUNC(00196360) { ScrField_IsIntSet(ctx, 0x00196360, 0x7B1E85BA, kUndefinedInt); }
DECOMP_FUNC(001963F0) { ScrField_IsStringSet(ctx, 0x001963F0, 0xA1763CC1); }
DECOMP_FUNC(00196740) { ScrField_InitInt(ctx, 0x00196740, 0x16246D58, kUndefinedInt); }
DECOMP_FUNC(00196780) { ScrField_IsIntSet(ctx, 0x00196780, 0x16246D58, kUndefinedInt); }
DECOMP_FUNC(00196830) { ScrField_IsFloatSet(ctx, 0x00196830, 0x66DB43F0); }
DECOMP_FUNC(00196C70) { ScrField_InitFloat(ctx, 0x00196C70, 0x6937C3B9); }
DECOMP_FUNC(00196CC0) { ScrField_IsFloatSet(ctx, 0x00196CC0, 0x6937C3B9); }
DECOMP_FUNC(00196E70) { ScrField_IsIntSet(ctx, 0x00196E70, 0x599FDCF6, kUndefinedInt); }
DECOMP_FUNC(00196F80) { ScrField_InitInt(ctx, 0x00196F80, 0xBB50E708, kUndefinedInt2); }
DECOMP_FUNC(00197470) { ScrField_InitByte(ctx, 0x00197470, 0x80BDB846); }
DECOMP_FUNC(00197550) { ScrField_IsStringSet(ctx, 0x00197550, 0xEC02FC10); }
DECOMP_FUNC(001975F0) { ScrField_IsIntSet(ctx, 0x001975F0, 0x4C5A47B9, kUndefinedInt); }
DECOMP_FUNC(00197930) { ScrField_IsIntSet(ctx, 0x00197930, 0xEC5D0F65, kUndefinedInt); }
DECOMP_FUNC(001979D0) { ScrField_IsIntSet(ctx, 0x001979D0, 0xAD8F34A0, kUndefinedInt); }
DECOMP_FUNC(00197D00) { ScrField_IsFloatSet(ctx, 0x00197D00, 0x3DBA7DEA); }
DECOMP_FUNC(00197EF0) { ScrField_IsStringSet(ctx, 0x00197EF0, 0x7A6BF1DD); }
DECOMP_FUNC(00197F50) { ScrField_InitInt(ctx, 0x00197F50, 0x32292CF8, kUndefinedInt); }
DECOMP_FUNC(00198570) { ScrField_IsIntSet(ctx, 0x00198570, 0xEC070BE6, kUndefinedInt); }
DECOMP_FUNC(001A3E30) { ScrField_InitZero(ctx, 0x001A3E30, 0x66A44409); }
DECOMP_FUNC(001A3F10) { ScrField_IsTrue(ctx, 0x001A3F10, 0xAEB1527D); }
DECOMP_FUNC(001A3FB0) { ScrField_IsTrue(ctx, 0x001A3FB0, 0x66973BEE); }
DECOMP_FUNC(001A4050) { ScrField_IsTrue(ctx, 0x001A4050, 0x93348A05); }
DECOMP_FUNC(001A40F0) { ScrField_IsTrue(ctx, 0x001A40F0, 0xB1812439); }
DECOMP_FUNC(001A4190) { ScrField_IsTrue(ctx, 0x001A4190, 0x3D130364); }
DECOMP_FUNC(001A42C0) { ScrField_InitZero(ctx, 0x001A42C0, 0x682EA6E9); }
DECOMP_FUNC(001A43A0) { ScrField_IsTrue(ctx, 0x001A43A0, 0x9A7145F5); }
DECOMP_FUNC(001A44E0) { ScrField_IsTrue(ctx, 0x001A44E0, 0x9DC74345); }
