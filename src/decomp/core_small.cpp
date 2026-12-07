// Small core helpers: the compiler's array constructor and destructor loops, scalar deleting destructors of a few
// classes, flag setters, the forwarding of a call through an object's vtable, a pointer table walk, a string copy
// and a sort comparison.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register: callers and callees see eax, ecx, edx and the SSE registers as the game leaves
// them, pushes land where the game's do, and calls are made at the game's stack depth with its return addresses.
#include "decomp/decomp.h"

namespace decomp {
namespace {

uint32_t Raw(uint32_t fn, std::initializer_list<uint32_t> args, uint32_t ret) {
    X86Context& c = *t_ctx;
    const uint32_t esp = c.esp;
    for (const uint32_t* p = args.end(); p != args.begin();) {
        c.esp -= 4;
        kernel::W32(c.esp, *--p);
    }
    c.esp -= 4;
    kernel::W32(c.esp, ret);
    {
        X86GuestFp guest_fp(c);
        x86_icall(c, kernel::g_base, fn);
    }
    c.esp = esp;
    return c.eax;
}

uint32_t R32(uint32_t a) { return kernel::R32(a); }
void W32(uint32_t a, uint32_t v) { kernel::W32(a, v); }
uint8_t R8(uint32_t a) { return kernel::G<uint8_t>(a); }
void W8(uint32_t a, uint8_t v) { kernel::G<uint8_t>(a) = v; }
void SetLow8(uint32_t& r, uint8_t v) { r = (r & 0xFFFFFF00u) | v; }

constexpr uint32_t kPoolFree = 0x00044910;  // a block given back to its pool (ecx the pool; the block, popped)

// a scalar deleting destructor's end: the object (esi) freed into the pool when bit 0 of the flags (the argument) is
// set; returns the object
void DeleteIfFlag(X86Context& c, uint32_t esp0, uint32_t pool, uint32_t ret) {
    if ((R8(esp0 + 4) & 1) != 0) {
        c.ecx = R32(pool);
        Raw(kPoolFree, {c.esi}, ret);
    }
    c.eax = c.esi;
}

}  // namespace

// VectorConstruct (array, element size, count, constructor; popped): the constructor run on each element in turn
// (ecx the element)
void VectorConstruct(X86Context& c) {
    const uint32_t esp0 = c.esp;
    c.eax = R32(esp0 + 0x0C) - 1;
    if (int32_t(c.eax) >= 0) {
        const uint32_t ebx0 = c.ebx, ebp0 = c.ebp, esi0 = c.esi, edi0 = c.edi;
        W32(esp0 - 4, c.ebx);
        c.ebx = R32(esp0 + 0x10);
        W32(esp0 - 8, c.ebp);
        c.ebp = R32(esp0 + 8);
        W32(esp0 - 12, c.esi);
        c.esi = R32(esp0 + 4);
        W32(esp0 - 16, c.edi);
        c.esp = esp0 - 16;
        c.edi = c.eax + 1;
        do {
            c.ecx = c.esi;
            Raw(c.ebx, {}, 0x00011264);
            c.esi += c.ebp;
        } while (--c.edi != 0);
        c.edi = edi0, c.esi = esi0, c.ebp = ebp0, c.ebx = ebx0;
    }
    c.esp = esp0 + 0x14;
}

// VectorDestruct (array, element size, count, destructor; popped): the destructor run on each element from the last
// to the first (ecx the element)
void VectorDestruct(X86Context& c) {
    const uint32_t esp0 = c.esp;
    c.eax = R32(esp0 + 0x0C);
    const uint32_t ebx0 = c.ebx, esi0 = c.esi;
    W32(esp0 - 4, c.ebx);
    c.ebx = R32(esp0 + 8);
    c.ecx = c.ebx * c.eax;
    W32(esp0 - 8, c.esi);
    c.esi = R32(esp0 + 4) + c.ecx;
    c.eax--;
    if (int32_t(c.eax) >= 0) {
        const uint32_t ebp0 = c.ebp, edi0 = c.edi;
        W32(esp0 - 12, c.ebp);
        c.ebp = R32(esp0 + 0x10);
        W32(esp0 - 16, c.edi);
        c.esp = esp0 - 16;
        c.edi = c.eax + 1;
        do {
            c.esi -= c.ebx;
            c.ecx = c.esi;
            Raw(c.ebp, {}, 0x000112A7);
        } while (--c.edi != 0);
        c.edi = edi0, c.ebp = ebp0;
    }
    c.esi = esi0, c.ebx = ebx0;
    c.esp = esp0 + 0x14;
}

// UIElement_SetFlag4 (ecx the element; on, popped): bit 2 of +0x10 set or cleared
void UIElement_SetFlag4(X86Context& c) {
    const bool on = R8(c.esp + 4) != 0;
    uint8_t v = R8(c.ecx + 0x10);
    v = on ? uint8_t(v | 4) : uint8_t(v & 0xFB);
    SetLow8(c.eax, v);
    W8(c.ecx + 0x10, v);
    c.esp += 8;
}

// Flags_Set (ecx the object; bits, on; popped): the bits of +0x5c set or cleared
void Flags_Set(X86Context& c) {
    const uint8_t bits = R8(c.esp + 4);
    if (R8(c.esp + 8) != 0) {
        const uint8_t v = R8(c.ecx + 0x5C) | bits;
        SetLow8(c.edx, v);
        SetLow8(c.eax, bits);
        W8(c.ecx + 0x5C, v);
    } else {
        SetLow8(c.edx, uint8_t(~bits));
        const uint8_t v = R8(c.ecx + 0x5C) & uint8_t(~bits);
        SetLow8(c.eax, v);
        W8(c.ecx + 0x5C, v);
    }
    c.esp += 0xC;
}

// UIElement_ForwardRect (ecx the element; a, b; popped): its vtable's +0x48 with its position (+0x14, +0x18) and a, b
void UIElement_ForwardRect(X86Context& c) {
    const uint32_t esp0 = c.esp;
    c.eax = R32(c.ecx);
    const uint32_t a = R32(esp0 + 4), b = R32(esp0 + 8);
    c.edx = R32(c.ecx + 0x14);
    Raw(R32(c.eax + 0x48), {c.edx, R32(c.ecx + 0x18), a, b}, 0x00011937);
    c.esp = esp0 + 0xC;
}

// UIElement_ForwardOffset (ecx the element; x, y; popped): its vtable's +0xb8 with x and y less its position
void UIElement_ForwardOffset(X86Context& c) {
    const uint32_t esp0 = c.esp;
    c.xmm[0].u[0] = R32(esp0 + 8);
    c.xmm[0].u[1] = c.xmm[0].u[2] = c.xmm[0].u[3] = 0;
    c.xmm[0].f[0] = c.xmm[0].f[0] - kernel::G<float>(c.ecx + 0x18);
    c.eax = R32(c.ecx);
    const uint32_t y = c.xmm[0].u[0];
    c.xmm[0].u[0] = R32(esp0 + 4);
    c.xmm[0].f[0] = c.xmm[0].f[0] - kernel::G<float>(c.ecx + 0x14);
    Raw(R32(c.eax + 0xB8), {c.xmm[0].u[0], y}, 0x000119FC);
    c.esp = esp0 + 0xC;
}

// UIElement_DeletingDtor (ecx the element; flags, popped): destroyed (0x316ec0) and, with bit 0, freed (0x428d0)
void UIElement_DeletingDtor(X86Context& c) {
    const uint32_t esp0 = c.esp, edi0 = c.edi;
    W32(esp0 - 4, c.edi);
    c.esp = esp0 - 4;
    c.edi = c.ecx;
    Raw(0x00316EC0, {}, 0x00011B68);
    if ((R8(esp0 + 4) & 1) != 0) Raw(0x000428D0, {c.edi}, 0x00011B75);
    c.eax = c.edi;
    c.edi = edi0;
    c.esp = esp0 + 8;
}

// ScrWaitBase_DeletingDtor (ecx the object; flags, popped): its vtable back to the base's (0x8317e4) and, with bit 0,
// freed into the pool at 0x95f494
void ScrWaitBase_DeletingDtor(X86Context& c) {
    const uint32_t esp0 = c.esp, esi0 = c.esi;
    W32(esp0 - 4, c.esi);
    c.esp = esp0 - 4;
    c.esi = c.ecx;
    W32(c.esi, 0x008317E4);
    DeleteIfFlag(c, esp0, 0x0095F494, 0x00013D7C);
    c.esi = esi0;
    c.esp = esp0 + 8;
}

// ScrNotify_DeletingDtor (ecx the object; flags, popped): destroyed (0x2fc230) and, with bit 0, freed into the pool at
// 0x95f494
void ScrNotify_DeletingDtor(X86Context& c) {
    const uint32_t esp0 = c.esp, esi0 = c.esi;
    W32(esp0 - 4, c.esi);
    c.esp = esp0 - 4;
    c.esi = c.ecx;
    Raw(0x002FC230, {}, 0x000142C8);
    DeleteIfFlag(c, esp0, 0x0095F494, 0x000142DB);
    c.esi = esi0;
    c.esp = esp0 + 8;
}

// ScrStringHolder_DeletingDtor (ecx the object; flags, popped): its string (+0x0c) released (0x11d640), its vtable
// back to the base's (0x7f48c4) and, with bit 0, freed into the pool at 0x95f574
void ScrStringHolder_DeletingDtor(X86Context& c) {
    const uint32_t esp0 = c.esp, esi0 = c.esi;
    W32(esp0 - 4, c.esi);
    c.esp = esp0 - 4;
    c.esi = c.ecx;
    c.ecx = c.esi + 0x0C;
    Raw(0x0011D640, {}, 0x00014C5B);
    W32(c.esi, 0x007F48C4);
    DeleteIfFlag(c, esp0, 0x0095F574, 0x00014C74);
    c.esi = esi0;
    c.esp = esp0 + 8;
}

// Iter_Nop (a, b, c; popped): reads its arguments' targets and does nothing else (what is left of an inlined
// iterator check)
void Iter_Nop(X86Context& c) {
    const uint32_t esp0 = c.esp;
    c.eax = R32(esp0 + 0x0C);
    W32(esp0 - 4, c.esi);
    (void)R32(c.eax);
    W32(esp0 - 8, c.edi);
    c.ecx = R32(esp0 + 8);
    (void)R32(c.ecx);
    c.esp = esp0 + 0x10;
}

// Loader_Load (ecx the loader; name, popped): the loader's source (+4) loads the name (its vtable +8); when there is
// no source or it fails, the name goes to 0x28e610 with the zone list 0x95f630 (the name argument's low byte cleared
// first, as the game does)
void Loader_Load(X86Context& c) {
    const uint32_t esp0 = c.esp, ebx0 = c.ebx;
    c.eax = R32(c.ecx + 4);
    W32(esp0 - 4, c.ebx);
    c.esp = esp0 - 4;
    c.ebx = R32(esp0 + 4);
    bool done = false;
    if (c.eax != 0) {
        c.ecx = c.eax;
        c.eax = R32(c.ecx);
        Raw(R32(c.eax + 8), {c.ebx}, 0x00025D04);
        done = c.eax != 0;
    }
    if (!done) {
        c.edx = R32(0x0095F630);
        W8(esp0 + 4, 0);
        c.ecx = R32(esp0 + 4);
        Raw(0x0028E610, {c.edx, c.ecx}, 0x00025D1E);
    }
    c.ebx = ebx0;
    c.esp = esp0 + 8;
}

// AnimRef_Clear (ecx the reference): emptied, its two handles (+0, +2) and +0x18 set to -1
void AnimRef_Clear(X86Context& c) {
    c.eax = 0;
    c.edx = 0xFFFFFFFFu;
    const uint32_t r = c.ecx;
    W32(r + 0x0C, 0);
    W32(r + 0x10, 0);
    kernel::G<uint16_t>(r + 0x16) = 0;
    kernel::G<uint16_t>(r) = 0xFFFF;
    kernel::G<uint16_t>(r + 2) = 0xFFFF;
    W32(r + 4, 0);
    W32(r + 8, 0);
    W32(r + 0x18, 0xFFFFFFFFu);
}

// Phys_UpdateAll: 0x228bf0 run on each body of the table at 0x8feb70 (count 0x8feb9c; esi the body)
void Phys_UpdateAll(X86Context& c) {
    const uint32_t esp0 = c.esp, ebx0 = c.ebx, edi0 = c.edi;
    W32(esp0 - 4, c.ebx);
    c.ebx = R32(0x008FEB9C);
    W32(esp0 - 8, c.edi);
    c.edi = 0x008FEB70;
    c.ebx = c.ebx * 4 + 0x008FEB70;
    if (c.ebx != c.edi) {
        const uint32_t esi0 = c.esi;
        W32(esp0 - 12, c.esi);
        c.esp = esp0 - 12;
        do {
            c.esi = R32(c.edi);
            Raw(0x00228BF0, {}, 0x0022A0D7);
            c.edi += 4;
        } while (c.edi != c.ebx);
        c.esi = esi0;
    }
    c.edi = edi0, c.ebx = ebx0;
    c.esp = esp0;
}

// Q_strcpy (dst, src): src copied into dst with its terminator (eax ends past it, edx dst - src)
void Q_strcpy(X86Context& c) {
    c.eax = R32(c.esp + 8);
    c.edx = R32(c.esp + 4) - c.eax;
    uint8_t ch;
    do {
        ch = R8(c.eax);
        SetLow8(c.ecx, ch);
        W8(c.edx + c.eax, ch);
        c.eax++;
    } while (ch != 0);
}

// CompareByY (a, b): -1 when b's +4 is above a's, else 1 (a qsort comparison)
void CompareByY(X86Context& c) {
    c.eax = R32(c.esp + 8);
    c.ecx = R32(c.esp + 4);
    c.xmm[0].u[0] = R32(c.eax + 4);
    c.xmm[0].u[1] = c.xmm[0].u[2] = c.xmm[0].u[3] = 0;
    const float b = c.xmm[0].f[0], a = kernel::G<float>(c.ecx + 4);
    c.eax = (b == b && a == a && b > a) ? 0xFFFFFFFFu : 1;
}

// String_OrEmpty (out, text): out gets the text, or the shared empty string 0x95f4dd when it is ""
void String_OrEmpty(X86Context& c) {
    c.eax = R32(c.esp + 8);
    if (R8(c.eax) == 0) {
        c.eax = R32(c.esp + 4);
        W32(c.eax, 0x0095F4DD);
    } else {
        c.ecx = R32(c.esp + 4);
        W32(c.ecx, c.eax);
    }
}

}  // namespace decomp

DECOMP_FUNC(00011240) {
    decomp::VectorConstruct(ctx);
}
DECOMP_FUNC(00011280) {
    decomp::VectorDestruct(ctx);
}
DECOMP_FUNC(00011340) {
    decomp::UIElement_SetFlag4(ctx);
}
DECOMP_FUNC(000116B0) {
    decomp::Flags_Set(ctx);
}
DECOMP_FUNC(00011920) {
    decomp::UIElement_ForwardRect(ctx);
}
DECOMP_FUNC(000119D0) {
    decomp::UIElement_ForwardOffset(ctx);
}
DECOMP_FUNC(00011B60) {
    decomp::UIElement_DeletingDtor(ctx);
}
DECOMP_FUNC(00013D60) {
    decomp::ScrWaitBase_DeletingDtor(ctx);
}
DECOMP_FUNC(000142C0) {
    decomp::ScrNotify_DeletingDtor(ctx);
}
DECOMP_FUNC(00014C50) {
    decomp::ScrStringHolder_DeletingDtor(ctx);
}
DECOMP_FUNC(00022BC0) {
    decomp::Iter_Nop(ctx);
}
DECOMP_FUNC(00025CF0) {
    decomp::Loader_Load(ctx);
}
DECOMP_FUNC(00029650) {
    decomp::AnimRef_Clear(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(0022A0B0) {
    decomp::Phys_UpdateAll(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00248830) {
    decomp::Q_strcpy(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(002AA110) {
    decomp::CompareByY(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(002B5E80) {
    decomp::String_OrEmpty(ctx);
    decomp::ReturnCdecl(ctx);
}
