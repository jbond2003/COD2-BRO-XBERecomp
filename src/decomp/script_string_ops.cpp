// Script string operations (set, append, substring, concatenation, trims) and the script key tables (a count +0, a
// capacity +4 and pairs of key and value at +8, each value let go through a destructor the script engine names).
// A string is a pointer to a shared, counted text: +0 its capacity (a short), +2 its length, +4 its count of owners
// (taken and dropped as a short here), the text from +6 (see script_string.cpp).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register: callers and callees see eax, ecx and edx as the game leaves them, calls are made at
// the game's stack depth, and stack slots the game reuses (its argument slots) are written as the game writes them.
#include "decomp/decomp.h"

namespace decomp {
namespace {

constexpr uint32_t kRepCreate = 0x0011DCD0;   // ScriptStringRep_Create(text, length, room): a new rep (cdecl)
constexpr uint32_t kRepInit = 0x0011D540;     // ScriptStringRep_Init (ecx the rep; capacity, length, text; ret 0xc)
constexpr uint32_t kRepAppend = 0x0011D580;   // ScriptStringRep_Append (ecx the rep; text, length; ret 8)
constexpr uint32_t kRepRelease = 0x0011D5B0;  // ScriptStringRep_Release (ecx the rep)
constexpr uint32_t kScrAlloc = 0x002FB3D0;    // script memory allocated (cdecl: size, alignment)
constexpr uint32_t kScrFree = 0x002F5E10;     // script memory freed (cdecl: the block)
constexpr uint32_t kStrchr = 0x001EF5E0;      // strchr (cdecl)
constexpr uint32_t kNop = 0x0011DB00;         // a destructor that does nothing (ret)
constexpr uint32_t kKeyDestructor = 0x00922E70;  // the script engine's query for a key's handlers (a function pointer)
constexpr uint32_t kKeyFromName = 0x009229E4;    // the script engine's key for a name (a function pointer)

// a call into recompiled code from the game's esp: every register as the game has it and left as the callee leaves
// it; the arguments pushed are taken off again (cdecl and callee-popped alike)
uint32_t Raw(uint32_t fn, std::initializer_list<uint32_t> args) {
    X86Context& c = *t_ctx;
    const uint32_t esp = c.esp;
    for (const uint32_t* p = args.end(); p != args.begin();) {
        c.esp -= 4;
        kernel::W32(c.esp, *--p);
    }
    c.esp -= 4;
    kernel::W32(c.esp, 0xFFFFFFF0u);  // calls return through the host stack
    {
        X86GuestFp guest_fp(c);
        x86_icall(c, kernel::g_base, fn);
    }
    c.esp = esp;
    return c.eax;
}

uint32_t R32(uint32_t a) { return kernel::R32(a); }
void W32(uint32_t a, uint32_t v) { kernel::W32(a, v); }
uint16_t R16(uint32_t a) { return kernel::G<uint16_t>(a); }
uint8_t B(uint32_t a) { return kernel::G<uint8_t>(a); }
void Low(uint32_t& r, uint8_t v) { r = (r & 0xFFFFFF00u) | v; }

// a rep's count of owners (a short) taken and dropped; dropped to 0 or below, the rep is freed (eax, ecx, edx as the
// free leaves them)
void Inc16(uint32_t a) { kernel::G<uint16_t>(a) = uint16_t(R16(a) + 1); }
void DropRep(uint32_t rep) {
    kernel::G<uint16_t>(rep + 4) = uint16_t(R16(rep + 4) - 1);
    if (int16_t(R16(rep + 4)) <= 0) Raw(kScrFree, {rep});
}

// the SEH frame the C++ helpers open (push -1; push the scope table; push fs:[0]; fs:[0] = esp), and its close
struct SehFrame {
    uint32_t link, old;
    SehFrame(uint32_t esp0, uint32_t scope_table) {
        X86Context& c = *t_ctx;
        old = R32(c.fs_base);
        link = esp0 - 0xC;
        W32(esp0 - 4, 0xFFFFFFFFu);
        W32(esp0 - 8, scope_table);
        W32(link, old);
        W32(c.fs_base, link);
    }
    // the close: ecx the old link, as the game reloads it
    void Close() {
        X86Context& c = *t_ctx;
        c.ecx = R32(link);
        W32(c.fs_base, c.ecx);
    }
};

}  // namespace

// ScriptString_SetText (ecx the string; text): a rep owned by this string alone is written over when the text fits in
// it; otherwise a new rep of the text (a shared one let go first, an alone one after). Returns the string
void ScriptString_SetText(X86Context& c) {
    const uint32_t esp0 = c.esp, ebx0 = c.ebx, esi0 = c.esi, edi0 = c.edi;
    const uint32_t self = c.ecx, text = R32(esp0 + 4);
    c.edi = self;
    c.ecx = R32(self);
    bool create = true;
    if (c.ecx != 0) {
        if (R16(c.ecx + 4) == 1) {
            create = false;
            c.esp = esp0 - 0xC;
            c.esi = text;
            c.eax = 0;
            if (c.esi != 0 && B(c.esi) != 0) {
                c.edx = c.esi;
                do {
                    Low(c.ebx, B(c.edx + 1));
                    c.edx++, c.eax++;
                } while ((c.ebx & 0xFF) != 0);
            }
            c.ebx = R16(c.ecx);
            c.edx = c.eax + 1;
            if (c.edx < c.ebx) {
                // written over in place
                c.eax = c.ecx + 6;
                kernel::G<uint16_t>(c.ecx + 2) = 0;
                Low(c.ecx, B(c.esi));
                c.edx = c.esi;
                kernel::G<uint8_t>(c.eax) = uint8_t(c.ecx);
                while ((c.ecx & 0xFF) != 0) {
                    c.ecx = R32(c.edi);
                    c.eax++, c.edx++;
                    kernel::G<uint16_t>(c.ecx + 2) = uint16_t(R16(c.ecx + 2) + 1);
                    Low(c.ecx, B(c.edx));
                    kernel::G<uint8_t>(c.eax) = uint8_t(c.ecx);
                }
            } else {
                c.esi = Raw(kRepCreate, {c.esi, c.eax, c.eax});
                c.eax = R32(c.edi);
                DropRep(c.eax);
                W32(c.edi, c.esi);
            }
        } else {
            c.esp = esp0 - 8;
            DropRep(c.ecx);
        }
    }
    if (create) {
        c.esp = esp0 - 8;
        c.edx = R32(esp0 + 4);
        c.ecx = 0;
        if (c.edx != 0 && B(c.edx) != 0) {
            c.eax = c.edx;
            do {
                Low(c.ebx, B(c.eax + 1));
                c.eax++, c.ecx++;
            } while ((c.ebx & 0xFF) != 0);
        }
        W32(c.edi, Raw(kRepCreate, {c.edx, c.ecx, 0}));
    }
    c.eax = c.edi;
    c.ebx = ebx0, c.esi = esi0, c.edi = edi0;
    c.esp = esp0 + 8;
}

// ScriptString_AppendN (ecx the string; text, length): nothing for no text or no length; a string without a rep gets a
// new one; a rep with room, owned alone, has the text appended; otherwise a new rep of both (the old one let go)
void ScriptString_AppendN(X86Context& c) {
    const uint32_t esp0 = c.esp, ebx0 = c.ebx, ebp0 = c.ebp, esi0 = c.esi, edi0 = c.edi;
    c.eax = R32(esp0 + 4);
    c.esi = c.ecx;
    if (c.eax != 0) {
        c.edi = R32(esp0 + 8);
        if (c.edi != 0) {
            c.ecx = R32(c.esi);
            if (c.ecx == 0) {
                c.esp = esp0 - 8;
                W32(c.esi, Raw(kRepCreate, {c.eax, c.edi, c.ecx}));
            } else {
                c.esp = esp0 - 0x10;
                c.eax = R16(c.ecx + 2);
                c.ebp = R16(c.ecx);
                c.edx = c.eax + c.edi;
                c.ebx = c.edx + 1;
                if (c.ebx >= c.ebp) {
                    c.ebx = Raw(kRepCreate, {c.ecx + 6, c.eax, c.edx});
                    c.ecx = c.ebx;
                    c.eax = R32(esp0 + 4);
                    Raw(kRepAppend, {c.eax, c.edi});
                    c.eax = R32(c.esi);
                    DropRep(c.eax);
                    W32(c.esi, c.ebx);
                } else if (R16(c.ecx + 4) == 1) {
                    c.edx = R32(esp0 + 4);
                    Raw(kRepAppend, {c.edx, c.edi});
                } else {
                    c.ebx = Raw(kRepCreate, {c.ecx + 6, c.eax, c.edx});
                    c.ecx = c.ebx;
                    c.eax = R32(esp0 + 4);
                    Raw(kRepAppend, {c.eax, c.edi});
                    c.ecx = R32(c.esi);
                    Raw(kRepRelease, {});
                    W32(c.esi, c.ebx);
                }
            }
        }
    }
    c.ebx = ebx0, c.ebp = ebp0, c.esi = esi0, c.edi = edi0;
    c.esp = esp0 + 0xC;
}

// ScriptString_Substr (ecx the string; out, start, count): a new string of count characters from start (clamped to
// the text) made in out, or none when the string is empty, start is past its end or count is 0; the character after
// the piece is cut to 0 while it is copied and kept meanwhile in the start argument's slot. Returns out
void ScriptString_Substr(X86Context& c) {
    const uint32_t esp0 = c.esp, ebx0 = c.ebx, ebp0 = c.ebp, esi0 = c.esi, edi0 = c.edi;
    const uint32_t out = R32(esp0 + 4), self = c.ecx;
    c.esi = c.ecx;
    c.ecx = R32(c.esi);
    bool none = true;
    if (c.ecx != 0) {
        c.edx = R16(c.ecx + 2);
        c.eax = R32(esp0 + 8);
        if (c.eax < c.edx) {
            c.edi = R32(esp0 + 0xC);
            if (c.edi != 0) {
                none = false;
                c.ebx = c.eax + c.edi;
                if (c.ebx > c.edx) {
                    c.edx -= c.eax;
                    c.edi = c.edx;
                }
                c.ebp = c.eax + c.edi;
                Low(c.edx, B(c.ecx + c.ebp + 6));
                kernel::G<uint8_t>(c.ecx + c.ebp + 6) = 0;
                c.ecx = R32(c.esi);
                c.esi = (c.edi + 0x27) & 0xFFFFFFE0u;
                kernel::G<uint8_t>(esp0 + 8) = uint8_t(c.edx);
                c.ebx = c.ecx + c.eax + 6;
                c.esp = esp0 - 0x18;
                Raw(kScrAlloc, {c.esi, 4});
                c.esi += 0xFFFFFFFAu;
                if (c.eax != 0) {
                    c.ecx = c.eax;
                    Raw(kRepInit, {c.esi, c.edi, c.ebx});
                } else {
                    c.eax = 0;
                }
                c.edx = self;  // from the game's local
                c.ecx = R32(c.edx);
                Low(c.edx, B(esp0 + 8));
                kernel::G<uint8_t>(c.ecx + c.ebp + 6) = uint8_t(c.edx);
                c.ecx = out;
                W32(c.ecx, c.eax);
                c.eax = c.ecx;
            }
        }
    }
    if (none) {
        c.eax = out;
        W32(c.eax, 0);
    }
    c.ebx = ebx0, c.ebp = ebp0, c.esi = esi0, c.edi = edi0;
    c.esp = esp0 + 0x10;
}

// ScriptString_Concat (out, a, b): out made a string of a's text followed by b's; when one is empty out shares the
// other's rep (or has none). Returns out
uint32_t ScriptString_Concat(X86Context& c) {
    const uint32_t esp0 = c.esp, esi0 = c.esi;
    const uint32_t out = R32(esp0 + 4), a = R32(esp0 + 8), b = R32(esp0 + 0xC);
    c.esi = b;
    c.eax = R32(c.esi);
    W32(esp0 - 4, 0);
    bool b_empty = c.eax == 0;
    if (!b_empty) {
        c.edx = R16(c.eax + 2);
        b_empty = c.edx == 0;
    }
    if (b_empty) {
        c.eax = out;
        W32(c.eax, 0);
        c.ecx = R32(a);
        if (c.ecx != 0) {
            W32(c.eax, c.ecx);
            Inc16(c.ecx + 4);
        }
    } else {
        c.ecx = R32(a);
        bool a_empty = c.ecx == 0;
        if (!a_empty) {
            c.eax = R16(c.ecx + 2);
            a_empty = c.eax == 0;
        }
        if (a_empty) {
            c.eax = out;
            W32(c.eax, 0);
            c.ecx = R32(c.esi);
            if (c.ecx != 0) {
                W32(c.eax, c.ecx);
                Inc16(c.ecx + 4);
            }
        } else {
            c.edx += c.eax;
            c.esp = esp0 - 8;
            c.ecx = Raw(kRepCreate, {c.ecx + 6, c.eax, c.edx});
            c.eax = R32(c.esi);
            c.edx = c.eax != 0 ? R16(c.eax + 2) : 0;
            Raw(kRepAppend, {c.eax != 0 ? c.eax + 6 : 0, c.edx});
            c.eax = out;
            W32(c.eax, c.ecx);
        }
    }
    c.ecx = R32(esp0 - 4);  // the game's local, popped into ecx
    c.esi = esi0;
    c.esp = esp0 + 4;
    return c.eax;
}

// ScriptString_FromText (ecx the string; text): the string given a new rep of the text (none for a null text, an
// empty one for ""), whatever it held before not let go. Returns the string
void ScriptString_FromText(X86Context& c) {
    const uint32_t esp0 = c.esp, ebx0 = c.ebx, esi0 = c.esi;
    c.edx = R32(esp0 + 4);
    c.esi = c.ecx;
    c.ecx = 0;
    if (c.edx != 0) {
        if (B(c.edx) != 0) {
            c.eax = c.edx;
            do {
                Low(c.ebx, B(c.eax + 1));
                c.eax++, c.ecx++;
            } while ((c.ebx & 0xFF) != 0);
        }
        c.ebx = ebx0;
    }
    c.esp = esp0 - 4;
    W32(c.esi, Raw(kRepCreate, {c.edx, c.ecx, 0}));
    c.eax = c.esi;
    c.esi = esi0;
    c.esp = esp0 + 8;
}

// ScriptString_AppendText (ecx the string; text): the text appended through ScriptString_AppendN with its length.
// Returns the string
void ScriptString_AppendText(X86Context& c) {
    const uint32_t esp0 = c.esp, ebx0 = c.ebx, esi0 = c.esi;
    c.edx = R32(esp0 + 4);
    c.esi = c.ecx;
    c.ecx = 0;
    if (c.edx != 0) {
        if (B(c.edx) != 0) {
            c.eax = c.edx;
            do {
                Low(c.ebx, B(c.eax + 1));
                c.eax++, c.ecx++;
            } while ((c.ebx & 0xFF) != 0);
        }
        c.ebx = ebx0;
    }
    c.esp = esp0 - 4;
    const uint32_t length = c.ecx;
    c.ecx = c.esi;
    Raw(0x0011E1C0, {c.edx, length});
    c.eax = c.esi;
    c.esi = esi0;
    c.esp = esp0 + 8;
}

// ScriptString_ConcatText (out, a, text): out made a string of a's text followed by the C text; with no text out
// shares a's rep; with a empty out gets a new rep of the text. Returns out
void ScriptString_ConcatText(X86Context& c) {
    const uint32_t esp0 = c.esp, ebx0 = c.ebx, esi0 = c.esi, edi0 = c.edi;
    SehFrame seh(esp0, 0x0036AFED);
    c.edi = R32(esp0 + 0xC);
    W32(esp0 - 0x10, 0);
    if (c.edi == 0) {
        c.eax = R32(esp0 + 4);
        c.ecx = R32(esp0 + 8);
        W32(c.eax, c.edi);
        c.ecx = R32(c.ecx);
        if (c.ecx != 0) {
            W32(c.eax, c.ecx);
            Inc16(c.ecx + 4);
        }
    } else {
        c.edx = R32(R32(esp0 + 8));
        bool a_empty = c.edx == 0;
        if (!a_empty) {
            c.ecx = R16(c.edx + 2);
            a_empty = c.ecx == 0;
        }
        if (a_empty) {
            c.esi = R32(esp0 + 4);
            c.esp = esp0 - 0x18;
            c.ecx = c.esi;
            Raw(0x0011EB50, {c.edi});
            c.eax = c.esi;
        } else {
            c.esp = esp0 - 0x1C;
            Low(c.ebx, B(c.edi));
            c.esi = 0;
            c.eax = c.edi;
            if ((c.ebx & 0xFF) != 0) {
                do {
                    Low(c.ebx, B(c.eax + 1));
                    c.eax++, c.esi++;
                } while ((c.ebx & 0xFF) != 0);
            }
            c.eax = c.ecx + c.esi + 1;
            c.edx += 6;
            c.ecx = Raw(kRepCreate, {c.edx, c.ecx, c.eax});
            Raw(kRepAppend, {c.edi, c.esi});
            c.esi = R32(esp0 + 4);
            W32(c.esi, 0);
            c.ebx = ebx0;
            if (c.ecx != 0) {
                W32(c.esi, c.ecx);
                Inc16(c.ecx + 4);
            }
            W32(esp0 - 0x10, 1);
            if (c.ecx != 0) {
                c.esp = esp0 - 0x18;
                DropRep(c.ecx);
            }
            c.eax = c.esi;
        }
    }
    seh.Close();
    c.ebx = ebx0, c.esi = esi0, c.edi = edi0;
    c.esp = esp0 + 4;
}

namespace {

// the piece (start, count) of the string (edi) made into the argument slot and put in place of the string's rep
void ReplaceWithPiece(X86Context& c, uint32_t esp0, uint32_t start, uint32_t count, SehFrame& seh) {
    c.esp = esp0 - 0x18;
    c.ecx = c.edi;
    Raw(0x0011E290, {esp0 + 4, start, count});  // ScriptString_Substr (eax is esp0 + 4 at the left trim's call)
    c.esi = R32(esp0 + 4);
    c.eax = R32(c.edi);
    W32(esp0 - 4, 0);
    W32(c.edi, c.esi);
    if (c.esi != 0) Inc16(c.esi + 4);
    if (c.eax != 0) DropRep(c.eax);
    W32(esp0 - 4, 0xFFFFFFFFu);
    if (c.esi != 0) DropRep(c.esi);
    seh.Close();
    c.eax = c.edi;
}

}  // namespace

// ScriptString_TrimLeft (ecx the string; characters): the leading characters found in the set cut off. Returns the
// string
void ScriptString_TrimLeft(X86Context& c) {
    const uint32_t esp0 = c.esp, ebx0 = c.ebx, esi0 = c.esi, edi0 = c.edi;
    SehFrame seh(esp0, 0x0036AFB8);
    c.ebx = R32(esp0 + 4);
    c.edi = c.ecx;
    c.esi = 0;
    c.esp = esp0 - 0x18;
    for (;;) {
        c.eax = R32(c.edi);
        if (c.eax == 0) break;
        c.ecx = R16(c.eax + 2);
        if (c.esi >= c.ecx) break;
        c.edx = uint32_t(int32_t(int8_t(B(c.eax + c.esi + 6))));
        Raw(kStrchr, {c.ebx, c.edx});
        if (c.eax == 0) break;
        c.esi++;
    }
    c.eax = R32(c.edi);
    if (c.eax != 0) c.eax = R16(c.eax + 2);
    const uint32_t count = c.eax;
    c.eax = esp0 + 4;
    ReplaceWithPiece(c, esp0, c.esi, count, seh);
    c.ebx = ebx0, c.esi = esi0, c.edi = edi0;
    c.esp = esp0 + 8;
}

// ScriptString_TrimRight (ecx the string; characters): the trailing characters found in the set cut off. Returns the
// string
void ScriptString_TrimRight(X86Context& c) {
    const uint32_t esp0 = c.esp, ebx0 = c.ebx, esi0 = c.esi, edi0 = c.edi;
    SehFrame seh(esp0, 0x0036AFCA);
    c.edi = c.ecx;
    c.esp = esp0 - 0x18;
    c.eax = R32(c.edi);
    if (c.eax == 0) {
        c.esi = 0;
    } else {
        c.esi = R16(c.eax + 2);
        if (c.esi != 0) {
            c.ebx = R32(esp0 + 4);
            do {
                c.eax = R32(c.edi);
                c.eax = c.eax != 0 ? c.eax + 6 : 0;
                c.eax = uint32_t(int32_t(int8_t(B(c.eax + c.esi - 1))));
                Raw(kStrchr, {c.ebx, c.eax});
                if (c.eax == 0) break;
                c.esi--;
            } while (c.esi != 0);
        }
    }
    ReplaceWithPiece(c, esp0, 0, c.esi, seh);
    c.ebx = ebx0, c.esi = esi0, c.edi = edi0;
    c.esp = esp0 + 8;
}

namespace {

// the destructor the script engine names for a key (its query called with the key, three zeros and the slot `slot`
// for the answer, cleared first), or the do-nothing one; eax the destructor
void KeyDestructor(X86Context& c, uint32_t key, uint32_t slot) {
    c.eax = R32(kKeyDestructor);
    if (c.eax != 0) {
        c.esp -= 0x14;
        const uint32_t esp = c.esp;
        W32(esp, key), W32(esp + 4, 0), W32(esp + 8, 0), W32(esp + 0xC, 0), W32(esp + 0x10, slot);
        W32(slot, 0);
        Raw(c.eax, {});
        c.eax = R32(slot);
        c.esp += 0x14;
        if (c.eax != 0) return;
    }
    c.eax = kNop;
}

}  // namespace

// KeyTable_Clear (ecx the table): every value let go through its key's destructor, the pairs freed (the count kept)
void KeyTable_Clear(X86Context& c) {
    const uint32_t esp0 = c.esp, esi0 = c.esi, edi0 = c.edi;
    W32(esp0 - 4, c.ecx);  // the slot for the destructor (push ecx), popped into ecx at the end
    c.esi = c.ecx;
    c.eax = R32(c.esi);
    c.edi = 0;
    c.esp = esp0 - 0xC;
    if (c.eax != 0) {
        do {
            if (R32(kKeyDestructor) != 0) {
                c.edx = R32(c.esi + 8);
                c.ecx = R32(c.edx + c.edi * 8);
            }
            KeyDestructor(c, R32(R32(c.esi + 8) + c.edi * 8), esp0 - 4);
            c.edx = R32(c.esi + 8);
            c.ecx = R32(c.edx + c.edi * 8 + 4);
            Raw(c.eax, {c.ecx});
            c.eax = R32(c.esi);
            c.edi++;
        } while (c.edi < c.eax);
    }
    c.edx = R32(c.esi + 8);
    Raw(kScrFree, {c.edx});
    W32(c.esi + 8, 0);
    c.ecx = R32(esp0 - 4);
    c.esi = esi0, c.edi = edi0;
    c.esp = esp0 + 4;
}

// KeyTable_Remove (ecx the table; key): the key's pair, when there is one, has its value let go through the key's
// destructor and the last pair moved into its place
void KeyTable_Remove(X86Context& c) {
    const uint32_t esp0 = c.esp, esi0 = c.esi, edi0 = c.edi;
    c.esi = c.ecx;
    c.eax = R32(c.esi);
    c.edi = 0;
    if (c.eax != 0) {
        c.ecx = R32(c.esi + 8);
        c.edx = R32(esp0 + 4);
        c.eax = c.ecx;
        const uint32_t ebx0 = c.ebx;
        bool found = false;
        for (;;) {
            if (R32(c.eax) == c.edx) {
                found = true;
                break;
            }
            c.ebx = R32(c.esi);
            c.edi++;
            c.eax += 8;
            if (c.edi >= c.ebx) break;
        }
        if (found) {
            c.esp = esp0 - 0xC;
            const uint32_t key = R32(c.ecx + c.edi * 8);
            if (R32(kKeyDestructor) != 0) c.ecx = key, c.edx = esp0 + 4;
            KeyDestructor(c, key, esp0 + 4);
            c.edx = R32(c.esi + 8);
            c.ecx = R32(c.edx + c.edi * 8 + 4);
            Raw(c.eax, {c.ecx});
            c.ecx = R32(c.esi) - 1;
            W32(c.esi, c.ecx);
            if (c.edi < c.ecx) {
                c.eax = R32(c.esi + 8);
                c.edx = R32(c.eax + c.ecx * 8);
                W32(c.eax + c.edi * 8, c.edx);
                c.eax = R32(c.esi + 8);
                c.ecx = R32(c.esi);
                c.edx = R32(c.eax + c.ecx * 8 + 4);
                W32(c.eax + c.edi * 8 + 4, c.edx);
            }
        }
        c.ebx = ebx0;
    }
    c.esi = esi0, c.edi = edi0;
    c.esp = esp0 + 8;
}

// KeyTable_Set (ecx the table; key, value): the key's value replaced (the old one let go through its destructor), or
// a new pair added at the end, the pairs grown by 8 when full. The script engine's own table (0x922e94) may not be
// changed: it throws. Returns the value's slot
void KeyTable_Set(X86Context& c) {
    const uint32_t esp0 = c.esp, ebx0 = c.ebx, ebp0 = c.ebp, esi0 = c.esi, edi0 = c.edi;
    c.esi = c.ecx;
    if (c.esi == 0x00922E94) {
        c.esp = esp0 - 4;
        Raw(R32(0x0092219C), {});
        Low(c.eax, B(esp0 + 8));
        c.ecx = esp0 + 8;
        kernel::G<uint8_t>(esp0 + 8) = uint8_t(c.eax);
        Raw(0x001F2302, {c.ecx, 0x0088AC80});
    }
    c.ecx = R32(c.esi);
    c.ebx = R32(esp0 + 4);
    c.edi = 0;
    c.esp = esp0 - 0x10;
    bool found = false;
    if (c.ecx != 0) {
        c.edx = R32(c.esi + 8);
        c.eax = c.edx;
        for (;;) {
            if (R32(c.eax) == c.ebx) {
                found = true;
                break;
            }
            c.ebp = R32(c.esi);
            c.edi++;
            c.eax += 8;
            if (c.edi >= c.ebp) break;
        }
    }
    if (found) {
        const uint32_t key = R32(c.edx + c.edi * 8);
        if (R32(kKeyDestructor) != 0) c.edx = key, c.ecx = esp0 + 4;
        KeyDestructor(c, key, esp0 + 4);
        c.ecx = R32(c.esi + 8);
        c.edx = R32(c.ecx + c.edi * 8 + 4);
        Raw(c.eax, {c.edx});
        c.eax = R32(c.esi + 8);
        c.ecx = R32(esp0 + 8);
        W32(c.eax + c.edi * 8 + 4, c.ecx);
        c.edx = R32(c.esi + 8);
        c.eax = c.edx + c.edi * 8 + 4;
    } else {
        c.eax = R32(c.esi + 4);
        if (c.ecx == c.eax) {
            c.edi = R32(c.esi + 8);
            c.eax += 8;
            W32(c.esi + 4, c.eax);
            c.eax <<= 3;
            Raw(kScrAlloc, {c.eax, 4});
            c.ecx = R32(c.esi);
            W32(c.esi + 8, c.eax);
            c.eax = 0;
            if (c.ecx != 0) {
                do {
                    c.edx = R32(c.edi + c.eax * 8);
                    c.ecx = R32(c.esi + 8);
                    W32(c.ecx + c.eax * 8, c.edx);
                    c.edx = R32(c.edi + c.eax * 8 + 4);
                    W32(c.ecx + c.eax * 8 + 4, c.edx);
                    c.ecx = R32(c.esi);
                    c.eax++;
                } while (c.eax < c.ecx);
            }
            Raw(kScrFree, {c.edi});
        }
        c.eax = R32(c.esi);
        c.ecx = R32(c.esi + 8);
        W32(c.ecx + c.eax * 8, c.ebx);
        c.edx = R32(c.esi);
        c.eax = R32(c.esi + 8);
        c.ecx = R32(esp0 + 8);
        W32(c.eax + c.edx * 8 + 4, c.ecx);
        c.ecx = R32(c.esi);
        c.edx = R32(c.esi + 8);
        c.eax = c.edx + c.ecx * 8 + 4;
        c.ecx++;
        W32(c.esi, c.ecx);
    }
    c.ebx = ebx0, c.ebp = ebp0, c.esi = esi0, c.edi = edi0;
    c.esp = esp0 + 0xC;
}

// KeyTable_FromList (pairs, count): a new table, each name of the list made a key by the script engine and its value
// set through the key's converter when the engine names one. Returns the table
void KeyTable_FromList(X86Context& c) {
    const uint32_t esp0 = c.esp, ebx0 = c.ebx, ebp0 = c.ebp, esi0 = c.esi, edi0 = c.edi;
    c.esp = esp0 - 0x10;
    Raw(kScrAlloc, {0xC, 4});
    c.edi = 0;
    if (c.eax != 0) {
        W32(c.eax, 0), W32(c.eax + 4, 0), W32(c.eax + 8, 0);
    }
    W32(esp0 - 0xC, c.eax);
    if (int32_t(R32(esp0 + 8)) > 0) {
        c.ebp = R32(esp0 + 4);
        c.esp = esp0 - 0x1C;
        do {
            c.eax = R32(c.ebp + c.edi * 8);
            c.ebx = R32(c.ebp + c.edi * 8 + 4);
            c.esp = esp0 - 0x20;
            W32(c.esp, c.eax);
            Raw(R32(kKeyFromName), {});
            c.esi = c.eax;
            c.eax = 0;
            c.ecx = esp0 - 4;
            c.edx = esp0 - 8;
            c.esp = esp0 - 0x34;
            W32(c.esp, c.esi), W32(c.esp + 4, c.edx), W32(c.esp + 8, 0), W32(c.esp + 0xC, 0), W32(c.esp + 0x10, c.ecx);
            W32(esp0 - 8, 0), W32(esp0 - 4, 0);
            Raw(R32(kKeyDestructor), {});
            c.eax = R32(esp0 - 8);
            c.esp = esp0 - 0x1C;
            if (c.eax != 0) {
                Raw(c.eax, {c.ebx});
                c.ecx = R32(esp0 - 0xC);
                Raw(0x0011EA10, {c.esi, c.eax});
            }
            c.eax = R32(esp0 + 8);
            c.edi++;
        } while (int32_t(c.edi) < int32_t(c.eax));
    }
    c.eax = R32(esp0 - 0xC);
    c.ebx = ebx0, c.ebp = ebp0, c.esi = esi0, c.edi = edi0;
    c.esp = esp0 + 4;
}

}  // namespace decomp

// ecx the string, the text on the stack (ret 4)
DECOMP_FUNC(0011DD20) { decomp::ScriptString_SetText(ctx); }
// ecx the string; text and length on the stack (ret 8)
DECOMP_FUNC(0011E1C0) { decomp::ScriptString_AppendN(ctx); }
// ecx the string; out, start and count on the stack (ret 0xc)
DECOMP_FUNC(0011E290) { decomp::ScriptString_Substr(ctx); }
// out, a and b on the stack (cdecl)
DECOMP_FUNC(0011E340) { decomp::ScriptString_Concat(ctx); }
// ecx the string, the text on the stack (ret 4)
DECOMP_FUNC(0011EB50) { decomp::ScriptString_FromText(ctx); }
// ecx the string, the text on the stack (ret 4)
DECOMP_FUNC(0011EBC0) { decomp::ScriptString_AppendText(ctx); }
// out, a and the text on the stack (cdecl)
DECOMP_FUNC(0011EEC0) { decomp::ScriptString_ConcatText(ctx); }
// ecx the string, the set of characters on the stack (ret 4)
DECOMP_FUNC(0011ED20) { decomp::ScriptString_TrimLeft(ctx); }
// ecx the string, the set of characters on the stack (ret 4)
DECOMP_FUNC(0011EDF0) { decomp::ScriptString_TrimRight(ctx); }
// ecx the table
DECOMP_FUNC(0011E910) { decomp::KeyTable_Clear(ctx); }
// ecx the table, the key on the stack (ret 4)
DECOMP_FUNC(0011E980) { decomp::KeyTable_Remove(ctx); }
// ecx the table; key and value on the stack (ret 8)
DECOMP_FUNC(0011EA10) { decomp::KeyTable_Set(ctx); }
// the pairs and their count on the stack (cdecl)
DECOMP_FUNC(0011F060) { decomp::KeyTable_FromList(ctx); }
