// ui / movie: decompiled functions of this engine module, gathered from the batches they were done in
// (each part below keeps its batch's notes). Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine
// (GPL-2.0-or-later, used here under GPL-3.0); the code is rebuilt from the game's own code.
#include "decomp/decomp.h"
#include "decomp/regs.h"

// ---- from fe_draw.cpp ----
// The front end's menus drawn and updated: the menu's items (all, or a scrolling window of them), a panel's pictures
// and texts, the dialog, the background movie's frame and each screen's own draw (the loading screens, pause, the
// options screens, bonus characters, the Live menus), decompiled.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// A UIMenu (ui_menu.cpp): +4 its items (an array of pointers), +0x1c a timer, +0x20 its first shown item, +0x22 the
// selected one, +0x26 the item count, +0x28 how many are shown at once (all 16-bit), +0x2a its flags (bit 0 a
// scrolling window, bit 1 the window wraps, bit 6 hidden items skipped, bit 7 the timer runs, bit 8 a short timer),
// +0x32 a byte (0xff: the timer stopped), +0x34 its panel. An item: vtable +0x0c draw, +0x10 update (the time),
// +0x24 whether hidden (al). A panel: +0 its pictures, +8 their count, +0xc its texts, +0x14 their count, +0x18 a
// picture not drawn, +0x1c texts hidden. UI objects: vtable +0x3c draw, +0x44 draw (a text; al whether it drew
// nothing), +0x58 set layer, +0x6c set label, +0x7c set alpha. Every method is thiscall; the vtable goes to the
// callee in the register the game's code loads it into.
namespace decomp {
namespace {

constexpr uint32_t kListAddQuad = 0x0005E270;   // nglListAddQuad (quad; cdecl)
constexpr uint32_t kSubtitles = 0x0030FCA0;     // the background movie's subtitles drawn
constexpr uint32_t kMovieTexture = 0x000CF100;  // a movie's frame texture (ecx the movie)
constexpr uint32_t kNoMovie = 0x0095F916;       // the background movie off
constexpr uint32_t kMovie = 0x0095F454;         // the background movie
constexpr uint32_t kMovieQuad = 0x0095F458;     // the quad it is drawn on

// a method of a UI object by its vtable slot (thiscall), the vtable in eax (or in edx, eax then as given)
uint32_t Method(uint32_t object, uint32_t slot, std::initializer_list<uint32_t> args = {}) {
    const uint32_t vtable = at<uint32_t>(object, 0);
    return CallRegs(at<uint32_t>(vtable, slot), {{&X86Context::ecx, object}, {&X86Context::eax, vtable}}, args);
}

// the game's stack depth for the calls made in a scope (the registers its code pushed)
struct Depth {
    uint32_t entry;
    explicit Depth(uint32_t bytes) : entry(t_ctx->esp) { t_ctx->esp = entry - bytes; }
    ~Depth() { t_ctx->esp = entry; }
};
}  // namespace

// Movie_DrawFrame: the same, eax 4 with the movie off, -1 without a movie, else the movie's frame step's
uint32_t Movie_DrawFrame() {
    if (title_global<uint8_t>(kNoMovie)) return 4;
    const uint32_t movie = title_global<uint32_t>(kMovie);
    if (!movie) return 0xFFFFFFFF;
    Depth depth(4);
    const uint32_t step = Method(movie, 8);
    CallEax(kSubtitles, step, {});
    const uint32_t texture = CallRegs(kMovieTexture, {{&X86Context::ecx, title_global<uint32_t>(kMovie)}, {&X86Context::eax, step}}, {});
    const uint32_t quad = title_global<uint32_t>(kMovieQuad);
    at<uint32_t>(quad, 0x60) = texture;
    CallRegs(kListAddQuad, {{&X86Context::ecx, quad}, {&X86Context::eax, texture}}, {quad});
    return step;
}
}  // namespace

// ---- from lahf_large.cpp ----
// Larger free functions with ucomiss/fucomip + lahf + test ah + jp compares: the script mover's trajectory setup,
// the effects system's view, the renderer's scene start, an effects draw, the subtitles, the anim parameter
// defaults and a script box test (a1).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction (each line has the instruction it comes from): every register the game's code
// sets is set the same way, pushes land where the game's do, calls are made with the game's return addresses, and the
// branches are the game's. x87 arithmetic is the game's own, at its precision (x87_prec), one operation a line.
namespace decomp {
namespace {
using namespace regs;

// st(i) of the x87 stack
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
// fstp dword [a]: st0 stored as a float and popped
inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}
// lahf after ucomiss a, b (or fucomip with st0 a, st(i) b): ah from the compare's flags (zf 0x40, pf 4, cf 1;
// bit 1 is always set, sf and af clear)
inline uint32_t LahfOf(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}
// the parity flag: set when the low byte of a result has an even number of bits set
inline bool EvenParity(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}

// Subtitle_Start: starts a subtitle unless one is shown ([0x95F5DC], al 0 then): a new speaker name (eax) copied to 0x926E44 resets the line count (0x926E7C) and time (0x92708C); the line's key is made with sprintf from the sound name (stack argument, else the default) and the count, its text found (Zone_FindByHash 0x2984F0, Loc_GetString 0x29D5F0) is copied to 0x926D80, and its times read from it (strtok 0x1EEEA4, atof 0x1EF056) into 0x926E74 on
void Subtitle_Start(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    c.esp = c.esp - 0x38u;  // 0032F650 sub esp, 0x38
    c.ecx = R32(0x95F5DCu);  // 0032F653 mov ecx, [0x0095F5DC]
    Push(c, c.ebx);  // 0032F659 push ebx
    c.ebx = 0u;  // 0032F65A xor ebx, ebx
    ua = c.ecx; ub = c.ebx;
    Push(c, c.ebp);  // 0032F65E push ebp
    c.ebp = R32(c.esp + 0x44u);  // 0032F65F mov ebp, [esp+0x44]
    W8(c.esp + 0xBu, uint8_t((c.ebx & 0xFF)));  // 0032F663 mov byte ptr [esp+0x0B], bl
    if (ua != ub) {  // 0032F667 jz 0x0032F671
        c.ebp = Pop(c);  // 0032F669 pop ebp
        SetLow8(c.eax, 0u);  // 0032F66A xor al, al
        c.ebx = Pop(c);  // 0032F66C pop ebx
        c.esp = c.esp + 0x38u;  // 0032F66D add esp, 0x38
        return Ret(c);  // 0032F670 ret
    }
    if (c.eax != c.ebx) {  // 0032F673 jz 0x0032F6B7
        Push(c, 0x2Du);  // 0032F675 push 0x2D
        Push(c, c.eax);  // 0032F677 push eax
        Push(c, 0x926E44u);  // 0032F678 push 0x926E44
        CallAt(c, 0x001EED80, 0x0032F682);  // 0032F67D call 0x001EED80
        Push(c, 0x926E44u);  // 0032F682 push 0x926E44
        W8(0x926E70u, uint8_t((c.ebx & 0xFF)));  // 0032F687 mov byte ptr [0x00926E70], bl
        CallAt(c, 0x001FA3D5, 0x0032F692);  // 0032F68D call 0x001FA3D5
        Push(c, 0x2Du);  // 0032F692 push 0x2D
        Push(c, c.eax);  // 0032F694 push eax
        Push(c, 0x926E44u);  // 0032F695 push 0x926E44
        CallAt(c, 0x001EED80, 0x0032F69F);  // 0032F69A call 0x001EED80
        c.xmm[0] = X86Xmm{};  // 0032F69F xorps xmm0, xmm0
        c.esp = c.esp + 0x1Cu;  // 0032F6A2 add esp, 0x1C
        W32(0x926E7Cu, 0x1u);  // 0032F6A5 mov dword ptr [0x00926E7C], 0x01
        W32(0x92708Cu, c.xmm[0].u[0]);  // 0032F6AF movss [0x0092708C], xmm0
    }
    if (c.ebp != c.ebx) goto loc_0032F6D9;  // 0032F6B9 jnz 0x0032F6D9
    if (uint32_t(R8(0x988C58u)) != (c.ebx & 0xFF)) {  // 0032F6C1 jz 0x0032F6D4
        Push(c, 0x988C58u);  // 0032F6C3 push 0x988C58
        CallAt(c, 0x001FA3D5, 0x0032F6CD);  // 0032F6C8 call 0x001FA3D5
        c.esp = c.esp + 0x4u;  // 0032F6CD add esp, 0x04
        c.ebp = c.eax;  // 0032F6D0 mov ebp, eax
        goto loc_0032F6D9;  // 0032F6D2 jmp 0x0032F6D9
    }
    c.ebp = 0x82D7F8u;  // 0032F6D4 mov ebp, 0x82D7F8
loc_0032F6D9:
    Push(c, c.esi);  // 0032F6D9 push esi
    Push(c, c.edi);  // 0032F6DA push edi
    Push(c, 0x10u);  // 0032F6DB push 0x10
    Push(c, c.ebp);  // 0032F6DD push ebp
    Push(c, 0x926E30u);  // 0032F6DE push 0x926E30
    CallAt(c, 0x001EED80, 0x0032F6E8);  // 0032F6E3 call 0x001EED80
    c.eax = R32(0x926E7Cu);  // 0032F6E8 mov eax, [0x00926E7C]
    c.ecx = c.eax;  // 0032F6ED mov ecx, eax
    Push(c, c.ecx);  // 0032F6EF push ecx
    Push(c, 0x926E44u);  // 0032F6F0 push 0x926E44
    c.eax = c.eax + 1u;  // 0032F6F5 inc eax
    Push(c, c.ebp);  // 0032F6F6 push ebp
    W32(0x926E7Cu, c.eax);  // 0032F6F7 mov [0x00926E7C], eax
    c.eax = c.esp + 0x2Cu;  // 0032F6FC lea eax, [esp+0x2C]
    Push(c, 0x82D7D8u);  // 0032F700 push 0x82D7D8
    Push(c, c.eax);  // 0032F705 push eax
    CallAt(c, 0x001EE901, 0x0032F70B);  // 0032F706 call 0x001EE901
    c.edi = R32(0x95F5D8u);  // 0032F70B mov edi, [0x0095F5D8]
    c.esi = c.esp + 0x34u;  // 0032F711 lea esi, [esp+0x34]
    c.esp = c.esp + 0x20u;  // 0032F715 add esp, 0x20
    c.eax = c.esi;  // 0032F718 mov eax, esi
    CallAt(c, 0x00024440, 0x0032F71F);  // 0032F71A call 0x00024440
    Push(c, c.eax);  // 0032F71F push eax
    c.eax = c.edi;  // 0032F720 mov eax, edi
    CallAt(c, 0x002984F0, 0x0032F727);  // 0032F722 call 0x002984F0
    if (c.eax == c.ebx) goto loc_0032F737;  // 0032F729 jz 0x0032F737
    c.esi = R32(c.eax + 0x8u);  // 0032F72B mov esi, [eax+0x08]
    if (c.esi != c.ebx) goto loc_0032F737;  // 0032F730 jnz 0x0032F737
    c.esi = 0x8379B4u;  // 0032F732 mov esi, 0x8379B4
loc_0032F737:
    c.ecx = c.esp + 0x14u;  // 0032F737 lea ecx, [esp+0x14]
    ua = c.esi; ub = c.ecx;
    c.eax = c.esi;  // 0032F73D mov eax, esi
    if (ua != ub) {  // 0032F73F jz 0x0032F745
        if (c.esi != c.ebx) goto loc_0032F78A;  // 0032F743 jnz 0x0032F78A
    }
    if (R32(0x926E7Cu) != 0x2u) goto loc_0032F81D;  // 0032F74C jnz 0x0032F81D
    Push(c, 0x926E44u);  // 0032F752 push 0x926E44
    Push(c, c.ebp);  // 0032F757 push ebp
    c.edx = c.esp + 0x1Cu;  // 0032F758 lea edx, [esp+0x1C]
    Push(c, 0x82D7D0u);  // 0032F75C push 0x82D7D0
    Push(c, c.edx);  // 0032F761 push edx
    CallAt(c, 0x001EE901, 0x0032F767);  // 0032F762 call 0x001EE901
    c.esp = c.esp + 0x10u;  // 0032F767 add esp, 0x10
    c.esi = c.esp + 0x14u;  // 0032F76A lea esi, [esp+0x14]
    CallAt(c, 0x0029D5F0, 0x0032F773);  // 0032F76E call 0x0029D5F0
    c.ecx = c.esi;  // 0032F773 mov ecx, esi
    if (c.eax == c.ecx) goto loc_0032F81D;  // 0032F777 jz 0x0032F81D
    if (c.eax == c.ebx) goto loc_0032F81D;  // 0032F77F jz 0x0032F81D
    W8(c.esp + 0x13u, uint8_t(0x1u));  // 0032F785 mov byte ptr [esp+0x13], 0x01
loc_0032F78A:
    Push(c, 0xA3u);  // 0032F78A push 0xA3
    Push(c, c.eax);  // 0032F78F push eax
    Push(c, 0x926D80u);  // 0032F790 push 0x926D80
    CallAt(c, 0x001EED80, 0x0032F79A);  // 0032F795 call 0x001EED80
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x1Fu)));  // 0032F79A mov al, byte ptr [esp+0x1F]
    c.esp = c.esp + 0xCu;  // 0032F79E add esp, 0x0C
    if ((c.eax & 0xFF) != (c.ebx & 0xFF)) goto loc_0032F833;  // 0032F7A3 jnz 0x0032F833
    c.edx = R32(0x8D20A4u);  // 0032F7A9 mov edx, [0x008D20A4]
    Push(c, c.edx);  // 0032F7AF push edx
    Push(c, 0x926D80u);  // 0032F7B0 push 0x926D80
    CallAt(c, 0x001EEEA4, 0x0032F7BA);  // 0032F7B5 call 0x001EEEA4
    c.esp = c.esp + 0x8u;  // 0032F7BA add esp, 0x08
    if (c.eax == c.ebx) goto loc_0032F9E5;  // 0032F7BF jz 0x0032F9E5
    Push(c, c.eax);  // 0032F7C5 push eax
    CallAt(c, 0x001EF056, 0x0032F7CB);  // 0032F7C6 call 0x001EF056
    FstpF(c, 0x926E74u);  // 0032F7CB fstp [0x00926E74]
    c.eax = R32(0x8D20A4u);  // 0032F7D1 mov eax, [0x008D20A4]
    Push(c, c.eax);  // 0032F7D6 push eax
    Push(c, c.ebx);  // 0032F7D7 push ebx
    CallAt(c, 0x001EEEA4, 0x0032F7DD);  // 0032F7D8 call 0x001EEEA4
    c.esp = c.esp + 0xCu;  // 0032F7DD add esp, 0x0C
    if (c.eax == c.ebx) goto loc_0032F9E5;  // 0032F7E2 jz 0x0032F9E5
    Push(c, c.eax);  // 0032F7E8 push eax
    CallAt(c, 0x001EF056, 0x0032F7EE);  // 0032F7E9 call 0x001EF056
    FstpF(c, 0x926E24u);  // 0032F7EE fstp [0x00926E24]
    c.ecx = R32(0x8D20A4u);  // 0032F7F4 mov ecx, [0x008D20A4]
    Push(c, c.ecx);  // 0032F7FA push ecx
    Push(c, c.ebx);  // 0032F7FB push ebx
    CallAt(c, 0x001EEEA4, 0x0032F801);  // 0032F7FC call 0x001EEEA4
    c.esp = c.esp + 0xCu;  // 0032F801 add esp, 0x0C
    ua = c.eax; ub = c.ebx;
    W32(0x95F470u, c.eax);  // 0032F806 mov [0x0095F470], eax
    if (ua == ub) goto loc_0032F9E5;  // 0032F80B jz 0x0032F9E5
    c.edx = R32(0x8D20A4u);  // 0032F811 mov edx, [0x008D20A4]
    Push(c, c.edx);  // 0032F817 push edx
    goto loc_0032F8D2;  // 0032F818 jmp 0x0032F8D2
loc_0032F81D:
    c.edi = Pop(c);  // 0032F81D pop edi
    c.esi = Pop(c);  // 0032F81E pop esi
    c.ebp = Pop(c);  // 0032F81F pop ebp
    W32(0x95F474u, c.ebx);  // 0032F820 mov [0x0095F474], ebx
    W32(0x95F470u, c.ebx);  // 0032F826 mov [0x0095F470], ebx
    SetLow8(c.eax, 0u);  // 0032F82C xor al, al
    c.ebx = Pop(c);  // 0032F82E pop ebx
    c.esp = c.esp + 0x38u;  // 0032F82F add esp, 0x38
    return Ret(c);  // 0032F832 ret
loc_0032F833:
    c.eax = R32(0x8D20A4u);  // 0032F833 mov eax, [0x008D20A4]
    Push(c, c.eax);  // 0032F838 push eax
    Push(c, 0x926D80u);  // 0032F839 push 0x926D80
    CallAt(c, 0x001EEEA4, 0x0032F843);  // 0032F83E call 0x001EEEA4
    c.esi = c.eax;  // 0032F843 mov esi, eax
    c.esp = c.esp + 0x8u;  // 0032F845 add esp, 0x08
    if (c.esi == c.ebx) goto loc_0032F9E5;  // 0032F84A jz 0x0032F9E5
    Push(c, c.esi);  // 0032F850 push esi
    CallAt(c, 0x001EF056, 0x0032F856);  // 0032F851 call 0x001EF056
    FstpF(c, 0x926E74u);  // 0032F856 fstp [0x00926E74]
    x87_push(c, double(F(0x83EAFCu)));  // 0032F85C fld [0x0083EAFC]
    c.esp = c.esp + 0x4u;  // 0032F862 add esp, 0x04
    x87_push(c, double(F(0x926E74u)));  // 0032F865 fld [0x00926E74]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0032F86B fucomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0032F86D fstp st0
    SetHigh8(c.eax, LahfOf(da, db));  // 0032F86F lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0032F873 jnp 0x0032F8B6
        LoadSS(c, 0, R32(0x926E74u));  // 0032F875 movss xmm0, dword ptr [0x00926E74]
        c.ecx = R32(0x8D20A4u);  // 0032F87D mov ecx, [0x008D20A4]
        Push(c, c.ecx);  // 0032F883 push ecx
        W32(0x926E24u, c.xmm[0].u[0]);  // 0032F884 movss [0x00926E24], xmm0
        c.xmm[0] = X86Xmm{};  // 0032F88C xorps xmm0, xmm0
        Push(c, c.ebx);  // 0032F88F push ebx
        W32(0x926E74u, c.xmm[0].u[0]);  // 0032F890 movss [0x00926E74], xmm0
        CallAt(c, 0x001EEEA4, 0x0032F89D);  // 0032F898 call 0x001EEEA4
        c.esp = c.esp + 0x8u;  // 0032F89D add esp, 0x08
        ua = c.eax; ub = c.ebx;
        W32(0x95F470u, c.eax);  // 0032F8A2 mov [0x0095F470], eax
        if (ua == ub) goto loc_0032F9E5;  // 0032F8A7 jz 0x0032F9E5
        c.edx = R32(0x8D20A4u);  // 0032F8AD mov edx, [0x008D20A4]
        Push(c, c.edx);  // 0032F8B3 push edx
        goto loc_0032F8D2;  // 0032F8B4 jmp 0x0032F8D2
    }
    c.eax = R32(0x8D20A4u);  // 0032F8B6 mov eax, [0x008D20A4]
    LoadSS(c, 0, R32(0x83EC9Cu));  // 0032F8BB movss xmm0, dword ptr [0x0083EC9C]
    W32(0x926E24u, c.xmm[0].u[0]);  // 0032F8C3 movss [0x00926E24], xmm0
    W32(0x95F470u, c.esi);  // 0032F8CB mov [0x0095F470], esi
    Push(c, c.eax);  // 0032F8D1 push eax
loc_0032F8D2:
    Push(c, c.ebx);  // 0032F8D2 push ebx
    CallAt(c, 0x001EEEA4, 0x0032F8D8);  // 0032F8D3 call 0x001EEEA4
    c.esp = c.esp + 0x8u;  // 0032F8D8 add esp, 0x08
    ua = c.eax; ub = c.ebx;
    W32(0x95F474u, c.eax);  // 0032F8DD mov [0x0095F474], eax
    if (ua == ub) {  // 0032F8E2 jnz 0x0032F8F4
        c.eax = R32(0x95F470u);  // 0032F8E4 mov eax, [0x0095F470]
        W32(0x95F474u, c.eax);  // 0032F8E9 mov [0x0095F474], eax
        W32(0x95F470u, c.ebx);  // 0032F8EE mov [0x0095F470], ebx
    }
    c.ecx = R32(0x95F8E0u);  // 0032F8F4 mov ecx, [0x0095F8E0]
    Push(c, c.eax);  // 0032F8FA push eax
    Push(c, 0x926E2Cu);  // 0032F8FB push 0x926E2C
    Push(c, 0x926E80u);  // 0032F900 push 0x926E80
    Push(c, c.ecx);  // 0032F905 push ecx
    W16(0x926E40u, uint16_t((c.ebx & 0xFFFF)));  // 0032F906 mov word ptr [0x00926E40], bx
    W16(0x926E78u, uint16_t((c.ebx & 0xFFFF)));  // 0032F90D mov word ptr [0x00926E78], bx
    CallAt(c, 0x000662C0, 0x0032F919);  // 0032F914 call 0x000662C0
    c.eax = R32(0x926E80u);  // 0032F919 mov eax, [0x00926E80]
    c.eax = c.eax >> 1u;  // 0032F91E shr eax, 0x01
    c.esp = c.esp + 0x10u;  // 0032F920 add esp, 0x10
    ua = c.eax; ub = 0x134u;
    W32(0x926E2Cu, 0x1A4u);  // 0032F928 mov dword ptr [0x00926E2C], 0x1A4
    if (int32_t(ua) > int32_t(ub)) {  // 0032F932 jle 0x0032F94E
        if (int32_t(c.eax) > int32_t(0x140u)) {  // 0032F939 jle 0x0032F940
            c.eax = 0x140u;  // 0032F93B mov eax, 0x140
        }
        c.esi = 0x1u;  // 0032F940 mov esi, 0x01
        W16(0x926E78u, uint16_t((c.esi & 0xFFFF)));  // 0032F945 mov word ptr [0x00926E78], si
        goto loc_0032F953;  // 0032F94C jmp 0x0032F953
    }
    c.esi = 0x1u;  // 0032F94E mov esi, 0x01
loc_0032F953:
    c.ecx = 0x140u;  // 0032F953 mov ecx, 0x140
    c.ecx = c.ecx - c.eax;  // 0032F958 sub ecx, eax
    W32(0x926E80u, c.ecx);  // 0032F95A mov [0x00926E80], ecx
    c.ecx = R32(0x95F470u);  // 0032F960 mov ecx, [0x0095F470]
    if (c.ecx != c.ebx) {  // 0032F968 jz 0x0032F9BB
        c.eax = R32(0x95F8E0u);  // 0032F96A mov eax, [0x0095F8E0]
        Push(c, c.ecx);  // 0032F96F push ecx
        Push(c, 0x927088u);  // 0032F970 push 0x927088
        Push(c, 0x926E28u);  // 0032F975 push 0x926E28
        Push(c, c.eax);  // 0032F97A push eax
        CallAt(c, 0x000662C0, 0x0032F980);  // 0032F97B call 0x000662C0
        c.eax = R32(0x926E28u);  // 0032F980 mov eax, [0x00926E28]
        c.eax = c.eax >> 1u;  // 0032F985 shr eax, 0x01
        c.esp = c.esp + 0x10u;  // 0032F987 add esp, 0x10
        if (int32_t(c.eax) > int32_t(0x134u)) {  // 0032F98F jle 0x0032F9A4
            if (int32_t(c.eax) > int32_t(0x140u)) {  // 0032F996 jle 0x0032F99D
                c.eax = 0x140u;  // 0032F998 mov eax, 0x140
            }
            W16(0x926E40u, uint16_t((c.esi & 0xFFFF)));  // 0032F99D mov word ptr [0x00926E40], si
        }
        c.edx = 0x140u;  // 0032F9A4 mov edx, 0x140
        c.edx = c.edx - c.eax;  // 0032F9A9 sub edx, eax
        W32(0x927088u, 0x190u);  // 0032F9AB mov dword ptr [0x00927088], 0x190
        W32(0x926E28u, c.edx);  // 0032F9B5 mov [0x00926E28], edx
    }
    if (uint32_t(R16(0x926E40u)) != (c.ebx & 0xFFFF)) goto loc_0032F9D7;  // 0032F9C2 jnz 0x0032F9D7
    if (uint32_t(R16(0x926E78u)) != (c.ebx & 0xFFFF)) goto loc_0032F9D7;  // 0032F9CB jnz 0x0032F9D7
    c.edi = Pop(c);  // 0032F9CD pop edi
    c.esi = Pop(c);  // 0032F9CE pop esi
    c.ebp = Pop(c);  // 0032F9CF pop ebp
    SetLow8(c.eax, 0x1u);  // 0032F9D0 mov al, 0x01
    c.ebx = Pop(c);  // 0032F9D2 pop ebx
    c.esp = c.esp + 0x38u;  // 0032F9D3 add esp, 0x38
    return Ret(c);  // 0032F9D6 ret
loc_0032F9D7:
    W16(0x926E78u, uint16_t((c.esi & 0xFFFF)));  // 0032F9D7 mov word ptr [0x00926E78], si
    W16(0x926E40u, uint16_t((c.esi & 0xFFFF)));  // 0032F9DE mov word ptr [0x00926E40], si
loc_0032F9E5:
    c.edi = Pop(c);  // 0032F9E5 pop edi
    c.esi = Pop(c);  // 0032F9E6 pop esi
    c.ebp = Pop(c);  // 0032F9E7 pop ebp
    SetLow8(c.eax, 0u);  // 0032F9E8 xor al, al
    c.ebx = Pop(c);  // 0032F9EA pop ebx
    c.esp = c.esp + 0x38u;  // 0032F9EB add esp, 0x38
    return Ret(c);  // 0032F9EE ret
}
}  // namespace
}  // namespace

using namespace decomp;
DECOMP_FUNC(0032F650) { Subtitle_Start(ctx); }

// ---- from movie.cpp ----
// The movie player (the .bik-like streamed movies of the front end): its object's construction, reset, small getters
// and setters, read bookkeeping and destruction, decompiled.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// The objects are C++ objects of the game (thiscall: the object in ecx). A MovieBase (vtable 0x7cf600): +4 its width,
// +8 its height, +0x18 a block, +0x1c a block, +0x20 four frame buffers, +0x30 and +0x34 two textures, +0x3c the frame
// count, +0x40 the frame index, +0x44 its state (-1 stopped), +0x48 the audio track, +0x58 the ids of its four reads
// in flight (-1 none), +0x68 four bytes, each set once that read's buffer is filled, +0x6c the bits of what it owns
// (1 texture +0x34, 2 texture +0x30, 4 block +0x1c, 8 the frame buffers, 0x10 block +0x18), +0x84 the next buffer to
// read. A Movie (vtable 0x7cf390) adds +0x148 whether its audio stream plays, +0x154 an aligned block of 0x80 bytes and
// the decoder's plane sizes from +0x21f8.
namespace decomp {
namespace {

constexpr uint32_t kMovieBaseVtable = 0x007CF600;
constexpr uint32_t kMovieVtable = 0x007CF390;
constexpr uint32_t kSetEndFrameCallback = 0x0005E670;  // nglSetEndFrameCallback (callback, data; cdecl)
constexpr uint32_t kReleaseTexture = 0x00063630;       // nglReleaseTexture (cdecl)
constexpr uint32_t kAlignedAlloc = 0x00093950;         // Mem_AlignedAlloc (size, align, flags; cdecl)
constexpr uint32_t kAlignedFree = 0x000939B0;          // Mem_AlignedFree (cdecl)
constexpr uint32_t kFree = 0x00011050;                 // operator delete (cdecl)
constexpr uint32_t kQueueReads = 0x000CF1E0;           // Movie_QueueReads (ecx the movie)
constexpr uint32_t kStreamStatus = 0x003C77EF;         // the audio stream's status (stream, &status; stdcall)
constexpr uint32_t kStreamStop = 0x003C7777;           // the audio stream stopped (stream; stdcall)
constexpr uint32_t kAudioStream = 0x00920850;          // the movie's audio stream

}  // namespace


}  // namespace

namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// a movie made: the base made, its vtable, a 0x80-byte block (aligned 0x40) zeroed, the decoder's flags and the
// movie globals 0x920854 and 0x92084c cleared, no audio. Returns the movie
static void Movie_Construct(X86Context& c) {
    Push(c, c.ebx);  // 000CBC10 push ebx
    Push(c, c.esi);  // 000CBC11 push esi
    Push(c, c.edi);  // 000CBC12 push edi
    c.esi = c.ecx;  // 000CBC13 mov esi, ecx
    CallAt(c, 0x000CF310, 0x000CBC1A);  // 000CBC15 call 0x000CF310
    c.ebx = 0u;  // 000CBC1A xor ebx, ebx
    Push(c, c.ebx);  // 000CBC1C push ebx
    Push(c, 0x40u);  // 000CBC1D push 0x40
    Push(c, 0x80u);  // 000CBC1F push 0x80
    W32(c.esi, 0x7CF390u);  // 000CBC24 mov dword ptr [esi], 0x7CF390
    CallAt(c, 0x00093950, 0x000CBC2F);  // 000CBC2A call 0x00093950
    c.edi = c.eax;  // 000CBC2F mov edi, eax
    W32(c.esi + 0x154u, c.edi);  // 000CBC31 mov [esi+0x154], edi
    c.eax = 0u;  // 000CBC37 xor eax, eax
    c.esp = c.esp + 0xCu;  // 000CBC39 add esp, 0x0C
    c.ecx = 0x20u;  // 000CBC3C mov ecx, 0x20
    x86_rep_stos(c, kernel::g_base, 4);  // 000CBC41 rep stosd
    W8(c.esi + 0x2245u, uint8_t((c.ebx & 0xFF)));  // 000CBC43 mov byte ptr [esi+0x2245], bl
    W8(c.esi + 0x2244u, uint8_t((c.ebx & 0xFF)));  // 000CBC49 mov byte ptr [esi+0x2244], bl
    W32(0x920854u, c.ebx);  // 000CBC4F mov [0x00920854], ebx
    W32(0x92084Cu, c.ebx);  // 000CBC55 mov [0x0092084C], ebx
    c.edi = Pop(c);  // 000CBC5B pop edi
    W8(c.esi + 0x148u, uint8_t((c.ebx & 0xFF)));  // 000CBC5C mov byte ptr [esi+0x148], bl
    c.eax = c.esi;  // 000CBC62 mov eax, esi
    c.esi = Pop(c);  // 000CBC64 pop esi
    c.ebx = Pop(c);  // 000CBC65 pop ebx
    return Ret(c);  // 000CBC66 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(000CBC10) { decomp::exact::Movie_Construct(ctx); }

// the flags on the stack (ret 4)
namespace decomp::exact {
// the deleting destructors: destroyed, then freed when flags bit 0. Return the movie
static void Movie_DeletingDtor(X86Context& c) {
    Push(c, c.esi);  // 000CEFD0 push esi
    c.esi = c.ecx;  // 000CEFD1 mov esi, ecx
    CallAt(c, 0x000CE1C0, 0x000CEFD8);  // 000CEFD3 call 0x000CE1C0
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 000CEFDD jz 0x000CEFE8
        Push(c, c.esi);  // 000CEFDF push esi
        CallAt(c, 0x00011050, 0x000CEFE5);  // 000CEFE0 call 0x00011050
        c.esp = c.esp + 0x4u;  // 000CEFE5 add esp, 0x04
    }
    c.eax = c.esi;  // 000CEFE8 mov eax, esi
    c.esi = Pop(c);  // 000CEFEA pop esi
    return Ret(c, 0x4);  // 000CEFEB ret 0x04
}
}  // namespace decomp::exact
DECOMP_FUNC(000CEFD0) { decomp::exact::Movie_DeletingDtor(ctx); }
