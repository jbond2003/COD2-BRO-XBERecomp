// Small methods of the front end's and the HUD's C++ objects (elements, texts, menu items, menus, dialogs, HUD
// components): getters and setters of single fields, the forwarding of a call to an owned object's vtable, alignment
// and focus setters, and a few wrappers that pass their arguments on.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction: every register the game's code sets is set the same way, pushes land where the
// game's do, calls are made at the game's stack depth with its return addresses, and tail jumps stay tail jumps (the
// callee returns straight to the caller). The objects are thiscall (ecx); a few of the game's helpers take the object
// in esi, eax or edi.
#include "decomp/decomp.h"
#include <cstdio>

namespace decomp {
namespace {

uint32_t R32(uint32_t a) { return kernel::R32(a); }
void W32(uint32_t a, uint32_t v) { kernel::W32(a, v); }
uint8_t R8(uint32_t a) { return kernel::G<uint8_t>(a); }
void W8(uint32_t a, uint8_t v) { kernel::G<uint8_t>(a) = v; }
float RF(uint32_t a) { return kernel::G<float>(a); }
void SetLow8(uint32_t& r, uint8_t v) { r = (r & 0xFFFFFF00u) | v; }

void Push(X86Context& c, uint32_t v) {
    c.esp -= 4;
    W32(c.esp, v);
}
uint32_t Pop(X86Context& c) {
    const uint32_t v = R32(c.esp);
    c.esp += 4;
    return v;
}

// a call: the return address pushed, the function run; esp as the callee leaves it
void CallAt(X86Context& c, uint32_t fn, uint32_t ret) {
    Push(c, ret);
    X86GuestFp guest_fp(c);
    x86_icall(c, kernel::g_base, fn);
}

// a tail jump: the function run on the caller's return address (it returns straight to the caller)
void Jump(X86Context& c, uint32_t fn) {
    X86GuestFp guest_fp(c);
    x86_icall(c, kernel::g_base, fn);
}

// movss from memory: the low lane loaded, the others cleared
void LoadSS(X86Context& c, int x, uint32_t a) {
    c.xmm[x].u[0] = R32(a);
    c.xmm[x].u[1] = c.xmm[x].u[2] = c.xmm[x].u[3] = 0;
}

// comiss a, b: true when a > b (ordered), as jbe falls through
bool Above(float a, float b) { return !(a != a || b != b) && a > b; }
// true when a < b or unordered (jb taken)
bool BelowOrUnordered(float a, float b) { return a != a || b != b || a < b; }

// ---- 0x11000: UI elements, texts and menu items ----

// a jump to Z_Free (the deleting part of a destructor)
void Thunk_ZFree(X86Context& c) { Jump(c, 0x000428D0); }

// a script string (ecx) made empty (ScriptString_Init with 0)
void ScriptString_InitEmpty(X86Context& c) {
    Push(c, 0);
    CallAt(c, 0x0011D5D0, 0x00011277);
    c.esp += 4;
}

// UIElement_GetDepth: +8 on the x87 stack
void UIElement_GetDepth(X86Context& c) {
    x87_push(c, double(RF(c.ecx + 8)));
    c.esp += 4;
}

// UIElement_IsFlag4: bit 2 of +0x10
void UIElement_IsFlag4(X86Context& c) {
    c.eax = (uint32_t(R8(c.ecx + 0x10)) >> 2) & 1;
    c.esp += 4;
}

// UIElement_SetFlag2 (on): vtable +0xdc with (2, on)
void UIElement_SetFlag2(X86Context& c) {
    c.edx = R32(c.esp + 4);
    c.eax = R32(c.ecx);
    Push(c, c.edx);
    Push(c, 2);
    CallAt(c, R32(c.eax + 0xDC), 0x0001138F);
    c.esp += 8;
}

// UIElement_IsFlag2: vtable +0xd8 with 2
void UIElement_IsFlag2(X86Context& c) {
    c.eax = R32(c.ecx);
    Push(c, 2);
    CallAt(c, R32(c.eax + 0xD8), 0x000113AA);
    c.esp += 4;
}

// a word at +0x18 set (ret 4); eax the value
void UIElement_Set18(X86Context& c) {
    c.eax = R32(c.esp + 4);
    W32(c.ecx + 0x18, c.eax);
    c.esp += 8;
}

// UITextBase_SetName / UITextBase_SetText: the script string at off set from a C string (a tail jump)
void UITextBase_AssignString(X86Context& c, uint32_t off) {
    c.ecx += off;
    Jump(c, 0x0011DD20);
}

// a float at off set from the argument (movss through xmm0; ret 4)
void SetFloatField(X86Context& c, uint32_t off) {
    LoadSS(c, 0, c.esp + 4);
    W32(c.ecx + off, c.xmm[0].u[0]);
    c.esp += 8;
}

// UITextBase_SetAlpha (alpha): alpha * 255 (x87, the game's precision) truncated by _ftol into the byte +0x53
void UITextBase_SetAlpha(X86Context& c) {
    const uint32_t esp0 = c.esp;
    x87_push(c, double(RF(esp0 + 4)));
    Push(c, c.esi);
    c.st[c.top] = x87_prec(c, c.st[c.top] * double(RF(0x0083EB8C)));
    c.esi = c.ecx;
    CallAt(c, 0x001F0BF4, 0x000115B2);
    W8(c.esi + 0x53, uint8_t(c.eax));
    c.esi = Pop(c);
    c.esp += 8;
}

// a word set at off (ret 4); eax the value
void SetWordField(X86Context& c, uint32_t off) {
    c.eax = R32(c.esp + 4);
    W32(c.ecx + off, c.eax);
    c.esp += 8;
}

// a float field on the x87 stack
void GetFloatField(X86Context& c, uint32_t off) {
    x87_push(c, double(RF(c.ecx + off)));
    c.esp += 4;
}

// a word field in eax
void GetWordField(X86Context& c, uint32_t off) {
    c.eax = R32(c.ecx + off);
    c.esp += 4;
}

// a byte field in al
void GetByteField(X86Context& c, uint32_t off) {
    SetLow8(c.eax, R8(c.ecx + off));
    c.esp += 4;
}

// a byte field set from the argument's low byte (al; ret 4)
void SetByteField(X86Context& c, uint32_t off) {
    SetLow8(c.eax, R8(c.esp + 4));
    W8(c.ecx + off, uint8_t(c.eax));
    c.esp += 8;
}

// UITextBase_GetColor (out): the word +0x50 into out (ecx ends the color)
void UITextBase_GetColor(X86Context& c) {
    c.ecx = R32(c.ecx + 0x50);
    c.eax = R32(c.esp + 4);
    W32(c.eax, c.ecx);
    c.esp += 8;
}

// UITextBase_HasFlags (bits): the sign-extended flag byte +0x5c tested against bits; al 1 when any is set
void UITextBase_HasFlags(X86Context& c) {
    c.eax = uint32_t(int32_t(int8_t(R8(c.ecx + 0x5C))));
    const bool nz = (R32(c.esp + 4) & c.eax) != 0;
    SetLow8(c.eax, nz ? 1 : 0);
    c.esp += 8;
}

// a pair of words (a handle) cleared; eax the object
void Handle_Clear(X86Context& c) {
    c.eax = c.ecx;
    kernel::G<uint16_t>(c.eax) = 0;
    kernel::G<uint16_t>(c.eax + 2) = 0;
    c.esp += 4;
}

// UIElement_SetRectOf (a, b): vtable +0x50 with its position (+0x14, +0x18), a, a and b (ret 8)
void UIElement_SetRectSquare(X86Context& c) {
    c.eax = R32(c.esp + 8);
    c.edx = R32(c.ecx);
    Push(c, c.eax);
    c.eax = R32(c.esp + 8);
    Push(c, c.eax);
    Push(c, c.eax);
    c.eax = R32(c.ecx + 0x18);
    Push(c, c.eax);
    c.eax = R32(c.ecx + 0x14);
    Push(c, c.eax);
    CallAt(c, R32(c.edx + 0x50), 0x00011958);
    c.esp += 12;
}

// UIPicture_GetColor (out): the first quad's color (+0x50) written to out byte by byte
void UIPicture_GetColor(X86Context& c) {
    c.eax = R32(c.ecx + 0x20);
    c.ecx = R32(c.eax);
    c.ecx = R32(c.ecx + 0x50);
    c.eax = R32(c.esp + 4);
    c.edx = c.ecx >> 8;
    W8(c.eax + 1, uint8_t(c.edx));
    c.edx = c.ecx;
    W8(c.eax, uint8_t(c.ecx));
    c.edx >>= 16;
    c.ecx >>= 24;
    W8(c.eax + 2, uint8_t(c.edx));
    W8(c.eax + 3, uint8_t(c.ecx));
    c.esp += 8;
}

// UIMenuItem_Forward: the item's element (+0x10) gets the call, its vtable slot by a tail jump
void UIMenuItem_Forward(X86Context& c, uint32_t slot) {
    c.ecx = R32(c.ecx + 0x10);
    c.eax = R32(c.ecx);
    Jump(c, R32(c.eax + slot));
}

// UIMenuItem_SetVisible (on): the byte +0x14 set, then vtable +0x94 (ret 4)
void UIMenuItem_SetByteAndRefresh(X86Context& c, uint32_t off, uint32_t ret) {
    SetLow8(c.eax, R8(c.esp + 4));
    c.edx = R32(c.ecx);
    W8(c.ecx + off, uint8_t(c.eax));
    CallAt(c, R32(c.edx + 0x94), ret);
    c.esp += 8;
}

// UIMenuItem_GetBounds (out): the element (+0x10)'s vtable +0xb4 with out; eax out (ret 4)
void UIMenuItem_GetBounds(X86Context& c) {
    c.ecx = R32(c.ecx + 0x10);
    c.eax = R32(c.ecx);
    Push(c, c.esi);
    c.esi = R32(c.esp + 8);
    Push(c, c.esi);
    CallAt(c, R32(c.eax + 0xB4), 0x00011E41);
    c.eax = c.esi;
    c.esi = Pop(c);
    c.esp += 8;
}

// vtable +0x40 called (on the caller's argument; ret 4)
void UIMenuItem_Call40(X86Context& c) {
    c.eax = R32(c.ecx);
    CallAt(c, R32(c.eax + 0x40), 0x00011EE5);
    c.esp += 8;
}

// HudCompHint_SetVisible (on, time): the hint's element (+8, edi) shown or hidden (0x3216e0: bl on, xmm0 time)
void HudCompHint_SetVisible(X86Context& c) {
    Push(c, c.edi);
    c.edi = R32(c.ecx + 8);
    if (c.edi != 0) {
        LoadSS(c, 0, c.esp + 0xC);
        Push(c, c.ebx);
        SetLow8(c.ebx, R8(c.esp + 0xC));
        CallAt(c, 0x003216E0, 0x00012138);
        c.ebx = Pop(c);
    }
    c.edi = Pop(c);
    c.esp += 0xC;
}

// DifficultyMenu's call of 0x32d800 (eax the argument, esi the menu; ret 4)
void DifficultyMenu_Call(X86Context& c) {
    c.eax = R32(c.esp + 4);
    Push(c, c.esi);
    c.esi = c.ecx;
    CallAt(c, 0x0032D800, 0x00012F1C);
    c.esi = Pop(c);
    c.esp += 8;
}

// XModel_GetLodParts (eax the model): +0x220, or when it is -1 the default model's (+0x34 of 0x95f638)
void XModel_GetLodParts(X86Context& c) {
    c.eax = R32(c.eax + 0x220);
    if (c.eax == 0xFFFFFFFFu) {
        c.ecx = R32(0x0095F638);
        c.eax = R32(c.ecx + 0x34);
    }
    c.esp += 4;
}

// HandleTable256_CopyNext (dst): dst's +0xc set to this one's
void HandleTable_CopyC(X86Context& c) {
    c.eax = R32(c.ecx + 0xC);
    c.ecx = R32(c.esp + 4);
    W32(c.ecx + 0xC, c.eax);
    c.esp += 8;
}

// the script string +0xc of the argument set from this one's (ScriptString_Copy; ret 4)
void HandleTable_CopyString(X86Context& c) {
    c.ecx += 0xC;
    Push(c, c.ecx);
    c.ecx = R32(c.esp + 8);
    c.ecx += 0xC;
    CallAt(c, 0x0011D600, 0x00014B80);
    c.esp += 8;
}

// ---- 0x300000: HUD elements, menus and dialogs ----

// NameMap_Insert: 0x2d5ad0 with the map 0x95f4e0 in eax (a tail jump)
void NameMap_InsertGlobal(X86Context& c) {
    c.eax = R32(0x0095F4E0);
    Jump(c, 0x002D5AD0);
}

// HudElem_SetShaderTimer (a0..a4): 0x302fb0 with (0, a1, a2, a3, a4), ecx a0
void HudElem_SetShaderTimer(X86Context& c) {
    c.eax = R32(c.esp + 0x14);
    c.ecx = R32(c.esp + 0x10);
    c.edx = R32(c.esp + 0x0C);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x0C);
    Push(c, c.ecx);
    c.ecx = R32(c.esp + 0x0C);
    Push(c, c.edx);
    Push(c, c.eax);
    Push(c, 0);
    CallAt(c, 0x00302FB0, 0x003039FF);
    c.esp += 0x14;
    c.esp += 4;
}

// HudElem_SetText (a0..a3): 0x268e60 with (a0, s, s, a2, a3, a1, 0, 0x17), s the string table's (+8 of 0x95f534),
// with 0x98600c holding 0x986010 for the call
void HudElem_SetTextFromTable(X86Context& c) {
    c.eax = R32(0x00986010);
    c.ecx = R32(0x0095F534);
    c.edx = R32(c.esp + 8);
    Push(c, 0x17);
    Push(c, 0);
    Push(c, c.edx);
    c.edx = R32(c.esp + 0x18);
    W32(0x0098600C, c.eax);
    c.eax = R32(c.ecx + 8);
    c.ecx = R32(c.esp + 0x1C);
    Push(c, c.ecx);
    Push(c, c.edx);
    Push(c, c.eax);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x20);
    Push(c, c.eax);
    CallAt(c, 0x00268E60, 0x00307002);
    c.esp += 0x20;
    W32(0x0098600C, 0);
    c.esp += 4;
}

// the two texts of a split play time (esi +0x40, +0x44) set to the empty string 0x82dfeb (their vtable +0x78)
void FE_ClearSplitTimes(X86Context& c) {
    c.ecx = R32(c.esi + 0x40);
    c.eax = R32(c.ecx);
    Push(c, 0x0082DFEB);
    CallAt(c, R32(c.eax + 0x78), 0x0030CFBD);
    c.ecx = R32(c.esi + 0x44);
    c.edx = R32(c.ecx);
    Push(c, 0x0082DFEB);
    CallAt(c, R32(c.edx + 0x78), 0x0030CFCA);
    c.esp += 4;
}

// an empty method
void Nop(X86Context& c) { c.esp += 4; }

// UIMenu_SetSelectable (on, arg): the byte +0x15 set, vtable +0x94, then when it is set vtable +0x98 with arg (ret 8)
void UIMenu_SetActive(X86Context& c) {
    SetLow8(c.eax, R8(c.esp + 4));
    Push(c, c.esi);
    c.esi = c.ecx;
    c.edx = R32(c.esi);
    W8(c.esi + 0x15, uint8_t(c.eax));
    CallAt(c, R32(c.edx + 0x94), 0x0030F0C2);
    SetLow8(c.eax, R8(c.esi + 0x15));
    if (uint8_t(c.eax) != 0) {
        c.ecx = R32(c.esp + 0xC);
        c.eax = R32(c.esi);
        Push(c, c.ecx);
        c.ecx = c.esi;
        CallAt(c, R32(c.eax + 0x98), 0x0030F0D8);
    }
    c.esi = Pop(c);
    c.esp += 0xC;
}

// UITextBase_SetFadeTime (t, n): t clamped to [0, 0x83eb9c], then (n * 1000 + t) * 0x83ec68 to vtable +0x24 (ret 8)
void UITextBase_SetFadeTime(X86Context& c) {
    c.xmm[1].u[0] = c.xmm[1].u[1] = c.xmm[1].u[2] = c.xmm[1].u[3] = 0;
    LoadSS(c, 0, c.esp + 4);
    bool take = Above(c.xmm[1].f[0], c.xmm[0].f[0]);
    if (!take) {
        LoadSS(c, 1, 0x0083EB9C);
        take = Above(c.xmm[0].f[0], c.xmm[1].f[0]);
    }
    if (take) c.xmm[0] = c.xmm[1];
    c.edx = R32(c.esp + 8);
    c.eax = R32(c.ecx);
    c.edx = c.edx * 0x3E8u;
    c.xmm[1].f[0] = float(int32_t(c.edx));
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[0].f[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] * RF(0x0083EC68);
    Push(c, c.ecx);
    W32(c.esp, c.xmm[1].u[0]);
    CallAt(c, R32(c.eax + 0x24), 0x0030FC13);
    c.esp += 0xC;
}

// HudManager_UpdateFade: when +0x60 is above 0x83eb34 and there is a component at +0x3c, its vtable +0x3c (a tail jump)
void HudManager_UpdateFade(X86Context& c) {
    LoadSS(c, 0, c.ecx + 0x60);
    if (Above(c.xmm[0].f[0], RF(0x0083EB34))) {
        c.eax = R32(c.ecx + 0x3C);
        if (c.eax != 0) {
            c.ecx = c.eax;
            c.eax = R32(c.ecx);
            Jump(c, R32(c.eax + 0x3C));
            return;
        }
    }
    c.esp += 4;
}

// InGameScreens_UpdateCurrent: the current screen (+0xc, an index into +4)'s vtable +0x28 by a tail jump, when >= 0
void InGameScreens_UpdateCurrent(X86Context& c) {
    c.eax = R32(c.ecx + 0xC);
    if (int32_t(c.eax) >= 0) {
        c.ecx = R32(c.ecx + 4);
        c.ecx = R32(c.ecx + c.eax * 4);
        c.edx = R32(c.ecx);
        Jump(c, R32(c.edx + 0x28));
        return;
    }
    c.esp += 4;
}

// a menu's direction input (?, dir): when bit 7 of +0x2a is set and dir is 4, 8, 0x10 or 0x20, the direction is kept
// (+0x32) and the repeat delay +0x1c set from 0x83066c (ret 8)
void Menu_SetDirection(X86Context& c) {
    c.eax = uint32_t(R8(c.ecx + 0x2A)) >> 7;
    if ((c.eax & 1) != 0) {
        c.eax = R32(c.esp + 8);
        if (c.eax == 4 || c.eax == 8 || c.eax == 0x10 || c.eax == 0x20) {
            LoadSS(c, 0, 0x0083066C);
            W8(c.ecx + 0x32, uint8_t(c.eax));
            W32(c.ecx + 0x1C, c.xmm[0].u[0]);
        }
    }
    c.esp += 0xC;
}

// the same, with the time 0x8ddaa8 stored at off first
void Menu_SetDirectionTimed(X86Context& c, uint32_t off) {
    LoadSS(c, 0, 0x008DDAA8);
    c.eax = R8(c.ecx + 0x2A);
    W32(c.ecx + off, c.xmm[0].u[0]);
    c.eax >>= 7;
    if ((c.eax & 1) != 0) {
        c.eax = R32(c.esp + 8);
        if (c.eax == 4 || c.eax == 8 || c.eax == 0x10 || c.eax == 0x20) {
            LoadSS(c, 0, 0x0083066C);
            W8(c.ecx + 0x32, uint8_t(c.eax));
            W32(c.ecx + 0x1C, c.xmm[0].u[0]);
        }
    }
    c.esp += 0xC;
}

// GameplayMenu's: only when it has a list (+0x38)
void GameplayMenu_SetDirection(X86Context& c) {
    c.eax = R32(c.ecx + 0x38);
    if (c.eax != 0) {
        Menu_SetDirectionTimed(c, 0x40);
        return;
    }
    c.esp += 0xC;
}

// a word (a1) with its top byte replaced by a2's low byte, stored to a0 (the word built in a1's slot; ret 0xc)
void PackWordTopByte(X86Context& c) {
    c.eax = R32(c.esp + 8);
    SetLow8(c.ecx, R8(c.esp + 0xC));
    W32(c.esp + 8, c.eax);
    c.eax = R32(c.esp + 4);
    W8(c.esp + 0xB, uint8_t(c.ecx));
    c.edx = R32(c.esp + 8);
    W32(c.eax, c.edx);
    c.esp += 0x10;
}

// UI_SetFont (font; esi the text): with a font object (+0x30) whose +0xc is not negative, its vtable +0x10 gets the
// font, +0x4e is set and the text (+0x2c) gets it too when its kind (+0xc) is 7; else +0x4e is cleared and the text
// gets it by a tail jump
void UI_SetFont(X86Context& c) {
    c.ecx = R32(c.esi + 0x30);
    if (c.ecx != 0) {
        c.eax = R32(c.ecx + 0xC);
        if (int32_t(c.eax) >= 0) {
            c.eax = R32(c.ecx);
            Push(c, c.edi);
            c.edi = R32(c.esp + 8);
            Push(c, c.edi);
            CallAt(c, R32(c.eax + 0x10), 0x00315539);
            c.ecx = R32(c.esi + 0x2C);
            W8(c.esi + 0x4E, 1);
            if (R32(c.ecx + 0xC) == 7) {
                c.edx = R32(c.ecx);
                Push(c, c.edi);
                CallAt(c, R32(c.edx + 0x10), 0x0031554C);
            }
            c.edi = Pop(c);
            c.esp += 8;
            return;
        }
    }
    c.ecx = R32(c.esi + 0x2C);
    W8(c.esi + 0x4E, 0);
    c.eax = R32(c.ecx);
    Jump(c, R32(c.eax + 0x10));
}

// UITextLine_SetColor (color): +0x50 set, bit 3 of the flags (+0x5c) cleared and bit 0 set (ret 4)
void UITextLine_SetColor(X86Context& c) {
    c.eax = R32(c.esp + 4);
    W32(c.ecx + 0x50, c.eax);
    SetLow8(c.edx, uint8_t((R8(c.ecx + 0x5C) & 0xF7) | 1));
    W8(c.ecx + 0x5C, uint8_t(c.edx));
    c.esp += 8;
}

// a HUD component's parts (the offsets in turn) shown or hidden by 0x3166a0 (edx the part, al on, xmm0 the time from
// xmm3; ret 8)
void HudComp_ShowParts(X86Context& c, std::initializer_list<uint32_t> offs, std::initializer_list<uint32_t> rets) {
    LoadSS(c, 3, c.esp + 8);
    Push(c, c.ebx);
    SetLow8(c.ebx, R8(c.esp + 8));
    Push(c, c.esi);
    c.esi = c.ecx;
    const uint32_t* r = rets.begin();
    bool first = true;
    for (uint32_t off : offs) {
        c.edx = R32(c.esi + off);
        SetLow8(c.eax, uint8_t(c.ebx));
        if (first) c.xmm[0] = c.xmm[3];
        first = false;
        CallAt(c, 0x003166A0, *r++);
    }
    c.esi = Pop(c);
    c.ebx = Pop(c);
    c.esp += 0xC;
}

// HudCompTankHealth_SetVisible (on, time): its bar (+0xc) shown or hidden by 0x3166a0, then its icon (+8) faded by
// vtable +0x5c (0.405, 0.54; a tail jump on the caller's argument slots) when shown, else its alpha set to 0.54
// (vtable +0x60)
void HudCompTankHealth_SetVisible(X86Context& c) {
    LoadSS(c, 0, c.esp + 8);
    Push(c, c.ebx);
    SetLow8(c.ebx, R8(c.esp + 8));
    Push(c, c.esi);
    c.esi = c.ecx;
    c.edx = R32(c.esi + 0xC);
    SetLow8(c.eax, uint8_t(c.ebx));
    CallAt(c, 0x003166A0, 0x00318AF8);
    const bool on = uint8_t(c.ebx) != 0;
    c.ecx = R32(c.esi + 8);
    if (on) {
        c.eax = R32(c.ecx);
        c.esi = Pop(c);
        c.ebx = Pop(c);
        W32(c.esp + 8, 0x3F0A3D71);
        W32(c.esp + 4, 0x3ECF5C2A);
        Jump(c, R32(c.eax + 0x5C));
        return;
    }
    c.edx = R32(c.ecx);
    Push(c, 0x3F0A3D71);
    CallAt(c, R32(c.edx + 0x60), 0x00318B20);
    c.esi = Pop(c);
    c.ebx = Pop(c);
    c.esp += 0xC;
}

// HudCompTankShells_Setup (menu): its three elements found by name (0x321650, eax the menu) into +8, +0xc, +0x10,
// and +0x14 the second's vtable +0xb0 (on the x87 stack, stored as a float) (ret 4)
void HudCompTankShells_Setup(X86Context& c) {
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = R32(c.esp + 0xC);
    Push(c, 0x0082DDCC);
    c.eax = c.edi;
    c.esi = c.ecx;
    CallAt(c, 0x00321650, 0x003242F4);
    W32(c.esi + 8, c.eax);
    Push(c, 0x0082DDBC);
    c.eax = c.edi;
    CallAt(c, 0x00321650, 0x00324303);
    W32(c.esi + 0xC, c.eax);
    Push(c, 0x0082DDB4);
    c.eax = c.edi;
    CallAt(c, 0x00321650, 0x00324312);
    c.ecx = R32(c.esi + 0xC);
    W32(c.esi + 0x10, c.eax);
    c.eax = R32(c.ecx);
    CallAt(c, R32(c.eax + 0xB0), 0x00324320);
    kernel::G<float>(c.esi + 0x14) = float(c.st[c.top]);
    x87_pop(c);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.esp += 8;
}

// PauseMenu_Select (i): when the HUD's fade (+0x40 of 0x95f900's +0x1c) is at least 0x83eafc and i is below the
// count (+0x34), the handler +0x38[i] runs (eax i) and, when it returns true, the pause menu closes (0x31f6e0, eax
// 0x95f900) (ret 4)
void PauseMenu_Select(X86Context& c) {
    c.eax = R32(0x0095F900);
    c.edx = R32(c.eax + 0x1C);
    LoadSS(c, 0, c.edx + 0x40);
    if (!BelowOrUnordered(c.xmm[0].f[0], RF(0x0083EAFC))) {
        c.eax = R32(c.esp + 4);
        if (int32_t(c.eax) < int32_t(R32(c.ecx + 0x34))) {
            CallAt(c, R32(c.ecx + c.eax * 4 + 0x38), 0x00329FC3);
            if (uint8_t(c.eax) != 0) {
                c.eax = R32(0x0095F900);
                CallAt(c, 0x0031F6E0, 0x00329FD1);
            }
        }
    }
    c.esp += 8;
}

}  // namespace
}  // namespace decomp

using namespace decomp;

DECOMP_FUNC(00011050) { Thunk_ZFree(ctx); }
DECOMP_FUNC(00011270) { ScriptString_InitEmpty(ctx); }
DECOMP_FUNC(00011300) { UIElement_GetDepth(ctx); }
DECOMP_FUNC(00011330) { UIElement_IsFlag4(ctx); }
DECOMP_FUNC(00011380) { UIElement_SetFlag2(ctx); }
DECOMP_FUNC(000113A0) { UIElement_IsFlag2(ctx); }
DECOMP_FUNC(000113C0) { UIElement_Set18(ctx); }
DECOMP_FUNC(000114B0) { UITextBase_AssignString(ctx, 0x54); }
DECOMP_FUNC(00011530) { UITextBase_AssignString(ctx, 0x1C); }
DECOMP_FUNC(00011580) { SetFloatField(ctx, 0x2C); }
DECOMP_FUNC(000115A0) { UITextBase_SetAlpha(ctx); }
DECOMP_FUNC(000115C0) { SetWordField(ctx, 0x58); }
DECOMP_FUNC(00011610) { GetFloatField(ctx, 0x38); }
DECOMP_FUNC(00011640) { GetWordField(ctx, 0x18); }
DECOMP_FUNC(00011650) { UITextBase_GetColor(ctx); }
DECOMP_FUNC(00011690) { GetFloatField(ctx, 0x2C); }
DECOMP_FUNC(000116A0) { UITextBase_HasFlags(ctx); }
DECOMP_FUNC(00011750) { Handle_Clear(ctx); }
DECOMP_FUNC(00011760) { GetWordField(ctx, 0x78); }
DECOMP_FUNC(000118C0) { SetFloatField(ctx, 0x64); }
DECOMP_FUNC(00011940) { UIElement_SetRectSquare(ctx); }
DECOMP_FUNC(00011A20) { GetFloatField(ctx, 0x14); }
DECOMP_FUNC(00011A30) { GetFloatField(ctx, 0x18); }
DECOMP_FUNC(00011A50) { GetFloatField(ctx, 0x30); }
DECOMP_FUNC(00011A60) { UIPicture_GetColor(ctx); }
DECOMP_FUNC(00011C00) { UIMenuItem_Forward(ctx, 0x3C); }
DECOMP_FUNC(00011C10) { UIMenuItem_Forward(ctx, 0x04); }
DECOMP_FUNC(00011C40) { GetByteField(ctx, 0x16); }
DECOMP_FUNC(00011C60) { UIMenuItem_Forward(ctx, 0x7C); }
DECOMP_FUNC(00011C70) { UIMenuItem_Forward(ctx, 0x6C); }
DECOMP_FUNC(00011CC0) { UIMenuItem_Forward(ctx, 0x78); }
DECOMP_FUNC(00011D30) { UIMenuItem_Forward(ctx, 0x54); }
DECOMP_FUNC(00011D60) { UIMenuItem_SetByteAndRefresh(ctx, 0x14, 0x00011D6F); }
DECOMP_FUNC(00011D80) { UIMenuItem_Forward(ctx, 0x60); }
DECOMP_FUNC(00011DD0) { UIMenuItem_Forward(ctx, 0xC8); }
DECOMP_FUNC(00011DE0) { UIMenuItem_Forward(ctx, 0xCC); }
DECOMP_FUNC(00011E00) { UIMenuItem_Forward(ctx, 0xA4); }
DECOMP_FUNC(00011E30) { UIMenuItem_GetBounds(ctx); }
DECOMP_FUNC(00011EC0) { SetByteField(ctx, 0x30); }
DECOMP_FUNC(00011EE0) { UIMenuItem_Call40(ctx); }
DECOMP_FUNC(00011F10) { SetByteField(ctx, 0x33); }
DECOMP_FUNC(00011F20) { GetByteField(ctx, 0x33); }
DECOMP_FUNC(00011F30) { GetWordField(ctx, 0x08); }
DECOMP_FUNC(00011F70) { SetByteField(ctx, 0x1A); }
DECOMP_FUNC(00011F80) { GetByteField(ctx, 0x1A); }
DECOMP_FUNC(00011FB0) { GetByteField(ctx, 0x04); }
DECOMP_FUNC(00012120) { HudCompHint_SetVisible(ctx); }
DECOMP_FUNC(00012F10) { DifficultyMenu_Call(ctx); }
DECOMP_FUNC(000142A0) { XModel_GetLodParts(ctx); }
DECOMP_FUNC(000148A0) { HandleTable_CopyC(ctx); }
DECOMP_FUNC(00014B70) { HandleTable_CopyString(ctx); }
DECOMP_FUNC(00301640) { NameMap_InsertGlobal(ctx); }
DECOMP_FUNC(003039E0) { HudElem_SetShaderTimer(ctx); }
DECOMP_FUNC(00306FD0) { HudElem_SetTextFromTable(ctx); }
DECOMP_FUNC(0030CFB0) { FE_ClearSplitTimes(ctx); }
DECOMP_FUNC(0030E770) { Nop(ctx); }
DECOMP_FUNC(0030F090) { UIMenuItem_SetByteAndRefresh(ctx, 0x16, 0x0030F09F); }
DECOMP_FUNC(0030F0B0) { UIMenu_SetActive(ctx); }
DECOMP_FUNC(0030FBD0) { UITextBase_SetFadeTime(ctx); }
DECOMP_FUNC(00311AB0) { HudManager_UpdateFade(ctx); }
DECOMP_FUNC(00313D10) { InGameScreens_UpdateCurrent(ctx); }
DECOMP_FUNC(00314AE0) { Menu_SetDirection(ctx); }
DECOMP_FUNC(00315310) { PackWordTopByte(ctx); }
DECOMP_FUNC(00315520) { UI_SetFont(ctx); }
DECOMP_FUNC(003159A0) { UITextLine_SetColor(ctx); }
DECOMP_FUNC(003184A0) { HudComp_ShowParts(ctx, {0x08, 0x0C}, {0x003184BB, 0x003184C5}); }
DECOMP_FUNC(00318590) {
    HudComp_ShowParts(ctx, {0x08, 0x0C, 0x10, 0x14, 0x18}, {0x003185AB, 0x003185B5, 0x003185BF, 0x003185C9, 0x003185D3});
}
DECOMP_FUNC(00318810) { HudComp_ShowParts(ctx, {0x0C, 0x08}, {0x0031882B, 0x00318835}); }
DECOMP_FUNC(00318AE0) { HudCompTankHealth_SetVisible(ctx); }
DECOMP_FUNC(0031ED00) { Menu_SetDirectionTimed(ctx, 0x40); }
DECOMP_FUNC(0031EDC0) { GameplayMenu_SetDirection(ctx); }
DECOMP_FUNC(0031F8B0) { Menu_SetDirectionTimed(ctx, 0x38); }
DECOMP_FUNC(003242E0) { HudCompTankShells_Setup(ctx); }
DECOMP_FUNC(00329FA0) { PauseMenu_Select(ctx); }
