// script/g_scr_runtime: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/fpu.h"
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// Scr_HashName (0011D890)
// *out = the key hash of name; returns out
void Scr_HashName(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 0011D890 mov eax, [esp+0x08]
    Push(c, c.eax);  // 0011D894 push eax
    CallAt(c, R32(0x9229E4u), 0x0011D89B);  // 0011D895 call [0x009229E4]
    c.ecx = R32(c.esp + 0x8u);  // 0011D89B mov ecx, [esp+0x08]
    W32(c.ecx, c.eax);  // 0011D89F mov [ecx], eax
    c.esp = c.esp + 0x4u;  // 0011D8A1 add esp, 0x04
    c.eax = c.ecx;  // 0011D8A4 mov eax, ecx
    return Ret(c);  // 0011D8A6 ret
}

// Scr_HashScriptString (0011D8B0)
// *out = the key hash of a script string's text ({rep}, its text at rep + 6; a null rep hashes no name); returns out
void Scr_HashScriptString(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 0011D8B0 mov eax, [esp+0x08]
    c.eax = R32(c.eax);  // 0011D8B4 mov eax, [eax]
    if (c.eax != 0) {  // 0011D8B8 jz 0x0011D8D0
        c.eax = c.eax + 0x6u;  // 0011D8BA add eax, 0x06
        Push(c, c.eax);  // 0011D8BD push eax
        CallAt(c, R32(0x9229E4u), 0x0011D8C4);  // 0011D8BE call [0x009229E4]
        c.ecx = R32(c.esp + 0x8u);  // 0011D8C4 mov ecx, [esp+0x08]
        W32(c.ecx, c.eax);  // 0011D8C8 mov [ecx], eax
        c.esp = c.esp + 0x4u;  // 0011D8CA add esp, 0x04
        c.eax = c.ecx;  // 0011D8CD mov eax, ecx
        return Ret(c);  // 0011D8CF ret
    }
    c.eax = 0u;  // 0011D8D0 xor eax, eax
    Push(c, c.eax);  // 0011D8D2 push eax
    CallAt(c, R32(0x9229E4u), 0x0011D8D9);  // 0011D8D3 call [0x009229E4]
    c.ecx = R32(c.esp + 0x8u);  // 0011D8D9 mov ecx, [esp+0x08]
    W32(c.ecx, c.eax);  // 0011D8DD mov [ecx], eax
    c.esp = c.esp + 0x4u;  // 0011D8DF add esp, 0x04
    c.eax = c.ecx;  // 0011D8E2 mov eax, ecx
    return Ret(c);  // 0011D8E4 ret
}

// Func_0011D930 (0011D930)
// Scr_EndOnString: the name's hash in place of the name (the second argument), then the game's jump to Scr_EndOn
void Func_0011D930(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 0011D930 mov eax, [esp+0x08]
    Push(c, c.eax);  // 0011D934 push eax
    CallAt(c, R32(0x9229E4u), 0x0011D93B);  // 0011D935 call [0x009229E4]
    c.esp = c.esp + 0x4u;  // 0011D93B add esp, 0x04
    W32(c.esp + 0x8u, c.eax);  // 0011D93E mov [esp+0x08], eax
    return Jump(c, R32(0x922188u));  // 0011D942 jmp [0x00922188]
}

// ScriptStringRep_Create (0011DCD0)
// a rep made from a text of `length` with room for `capacity` (or the length when 0): script memory rounded as
// above, set up by ScriptStringRep_Init with the room as its short; 0 when memory runs out
void ScriptStringRep_Create(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.esp + 0xCu);  // 0011DCD0 mov eax, [esp+0x0C]
    ua = c.eax;
    Push(c, c.edi);  // 0011DCD6 push edi
    c.edi = R32(c.esp + 0xCu);  // 0011DCD7 mov edi, [esp+0x0C]
    if (ua == 0) {  // 0011DCDB jnz 0x0011DCE2
        c.eax = c.edi + 0x1u;  // 0011DCDD lea eax, [edi+0x01]
        goto loc_0011DCE3;  // 0011DCE0 jmp 0x0011DCE3
    }
    c.eax = c.eax + 1u;  // 0011DCE2 inc eax
loc_0011DCE3:
    Push(c, c.esi);  // 0011DCE3 push esi
    c.esi = c.eax + 0x26u;  // 0011DCE4 lea esi, [eax+0x26]
    c.esi = c.esi & 0xFFFFFFE0u;  // 0011DCE7 and esi, 0xFFFFFFE0
    Push(c, 0x4u);  // 0011DCEA push 0x04
    Push(c, c.esi);  // 0011DCEC push esi
    CallAt(c, 0x002FB3D0, 0x0011DCF2);  // 0011DCED call 0x002FB3D0
    c.esp = c.esp + 0x8u;  // 0011DCF2 add esp, 0x08
    ua = c.eax;
    c.ecx = c.esi - 0x6u;  // 0011DCF7 lea ecx, [esi-0x06]
    c.esi = Pop(c);  // 0011DCFA pop esi
    if (ua != 0) {  // 0011DCFB jz 0x0011DD0D
        c.edx = R32(c.esp + 0x8u);  // 0011DCFD mov edx, [esp+0x08]
        Push(c, c.edx);  // 0011DD01 push edx
        Push(c, c.edi);  // 0011DD02 push edi
        Push(c, c.ecx);  // 0011DD03 push ecx
        c.ecx = c.eax;  // 0011DD04 mov ecx, eax
        CallAt(c, 0x0011D540, 0x0011DD0B);  // 0011DD06 call 0x0011D540
        c.edi = Pop(c);  // 0011DD0B pop edi
        return Ret(c);  // 0011DD0C ret
    }
    c.eax = 0u;  // 0011DD0D xor eax, eax
    c.edi = Pop(c);  // 0011DD0F pop edi
    return Ret(c);  // 0011DD10 ret
}

// ScriptString_SetText (0011DD20)
// ScriptString_SetText (ecx the string; text): a rep owned by this string alone is written over when the text fits in
// it; otherwise a new rep of the text (a shared one let go first, an alone one after). Returns the string
void ScriptString_SetText(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 0011DD20 push ebx
    Push(c, c.edi);  // 0011DD21 push edi
    c.edi = c.ecx;  // 0011DD22 mov edi, ecx
    c.ecx = R32(c.edi);  // 0011DD24 mov ecx, [edi]
    if (c.ecx == 0) goto loc_0011DDCF;  // 0011DD28 jz 0x0011DDCF
    if (uint32_t(R16(c.ecx + 0x4u)) != 0x1u) goto loc_0011DDBB;  // 0011DD33 jnz 0x0011DDBB
    Push(c, c.esi);  // 0011DD39 push esi
    c.esi = R32(c.esp + 0x10u);  // 0011DD3A mov esi, [esp+0x10]
    c.eax = 0u;  // 0011DD3E xor eax, eax
    if (c.esi == 0) goto loc_0011DD59;  // 0011DD42 jz 0x0011DD59
    ua = uint32_t(R8(c.esi)); ub = 0x0u;
    c.edx = c.esi;  // 0011DD47 mov edx, esi
    if (ua == ub) goto loc_0011DD59;  // 0011DD49 jz 0x0011DD59
    goto loc_0011DD50;  // 0011DD4B jmp 0x0011DD50
loc_0011DD50:
    SetLow8(c.ebx, uint32_t(R8(c.edx + 0x1u)));  // 0011DD50 mov bl, byte ptr [edx+0x01]
    c.edx = c.edx + 1u;  // 0011DD53 inc edx
    c.eax = c.eax + 1u;  // 0011DD54 inc eax
    if ((c.ebx & 0xFF) != 0) goto loc_0011DD50;  // 0011DD57 jnz 0x0011DD50
loc_0011DD59:
    c.ebx = uint32_t(R16(c.ecx));  // 0011DD59 movzx ebx, word ptr [ecx]
    c.edx = c.eax + 0x1u;  // 0011DD5C lea edx, [eax+0x01]
    if (c.edx >= c.ebx) {  // 0011DD61 jb 0x0011DD90
        Push(c, c.eax);  // 0011DD63 push eax
        Push(c, c.eax);  // 0011DD64 push eax
        Push(c, c.esi);  // 0011DD65 push esi
        CallAt(c, 0x0011DCD0, 0x0011DD6B);  // 0011DD66 call 0x0011DCD0
        c.esi = c.eax;  // 0011DD6B mov esi, eax
        c.eax = R32(c.edi);  // 0011DD6D mov eax, [edi]
        c.esp = c.esp + 0xCu;  // 0011DD6F add esp, 0x0C
        W16(c.eax + 0x4u, uint16_t(uint32_t(R16(c.eax + 0x4u)) - 1u));  // 0011DD72 dec word ptr [eax+0x04]
        if (int16_t(uint32_t(R16(c.eax + 0x4u))) <= int16_t(0x0u)) {  // 0011DD7B jnle 0x0011DD86
            Push(c, c.eax);  // 0011DD7D push eax
            CallAt(c, 0x002F5E10, 0x0011DD83);  // 0011DD7E call 0x002F5E10
            c.esp = c.esp + 0x4u;  // 0011DD83 add esp, 0x04
        }
        W32(c.edi, c.esi);  // 0011DD86 mov [edi], esi
        c.esi = Pop(c);  // 0011DD88 pop esi
        c.eax = c.edi;  // 0011DD89 mov eax, edi
        c.edi = Pop(c);  // 0011DD8B pop edi
        c.ebx = Pop(c);  // 0011DD8C pop ebx
        return Ret(c, 0x4);  // 0011DD8D ret 0x04
    }
    c.eax = c.ecx + 0x6u;  // 0011DD90 lea eax, [ecx+0x06]
    W16(c.ecx + 0x2u, uint16_t(0x0u));  // 0011DD93 mov word ptr [ecx+0x02], 0x00
    SetLow8(c.ecx, uint32_t(R8(c.esi)));  // 0011DD99 mov cl, byte ptr [esi]
    ua = (c.ecx & 0xFF);
    c.edx = c.esi;  // 0011DD9D mov edx, esi
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0011DD9F mov byte ptr [eax], cl
    if (ua == 0) goto loc_0011DDB3;  // 0011DDA1 jz 0x0011DDB3
loc_0011DDA3:
    c.ecx = R32(c.edi);  // 0011DDA3 mov ecx, [edi]
    c.eax = c.eax + 1u;  // 0011DDA5 inc eax
    c.edx = c.edx + 1u;  // 0011DDA6 inc edx
    W16(c.ecx + 0x2u, uint16_t(uint32_t(R16(c.ecx + 0x2u)) + 1u));  // 0011DDA7 inc word ptr [ecx+0x02]
    SetLow8(c.ecx, uint32_t(R8(c.edx)));  // 0011DDAB mov cl, byte ptr [edx]
    ua = (c.ecx & 0xFF);
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0011DDAF mov byte ptr [eax], cl
    if (ua != 0) goto loc_0011DDA3;  // 0011DDB1 jnz 0x0011DDA3
loc_0011DDB3:
    c.esi = Pop(c);  // 0011DDB3 pop esi
    c.eax = c.edi;  // 0011DDB4 mov eax, edi
    c.edi = Pop(c);  // 0011DDB6 pop edi
    c.ebx = Pop(c);  // 0011DDB7 pop ebx
    return Ret(c, 0x4);  // 0011DDB8 ret 0x04
loc_0011DDBB:
    W16(c.ecx + 0x4u, uint16_t(uint32_t(R16(c.ecx + 0x4u)) - 1u));  // 0011DDBB dec word ptr [ecx+0x04]
    if (int16_t(uint32_t(R16(c.ecx + 0x4u))) > int16_t(0x0u)) goto loc_0011DDCF;  // 0011DDC4 jnle 0x0011DDCF
    Push(c, c.ecx);  // 0011DDC6 push ecx
    CallAt(c, 0x002F5E10, 0x0011DDCC);  // 0011DDC7 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0011DDCC add esp, 0x04
loc_0011DDCF:
    c.edx = R32(c.esp + 0xCu);  // 0011DDCF mov edx, [esp+0x0C]
    c.ecx = 0u;  // 0011DDD3 xor ecx, ecx
    if (c.edx == 0) goto loc_0011DDE9;  // 0011DDD7 jz 0x0011DDE9
    ua = uint32_t(R8(c.edx)); ub = 0x0u;
    c.eax = c.edx;  // 0011DDDC mov eax, edx
    if (ua == ub) goto loc_0011DDE9;  // 0011DDDE jz 0x0011DDE9
loc_0011DDE0:
    SetLow8(c.ebx, uint32_t(R8(c.eax + 0x1u)));  // 0011DDE0 mov bl, byte ptr [eax+0x01]
    c.eax = c.eax + 1u;  // 0011DDE3 inc eax
    c.ecx = c.ecx + 1u;  // 0011DDE4 inc ecx
    if ((c.ebx & 0xFF) != 0) goto loc_0011DDE0;  // 0011DDE7 jnz 0x0011DDE0
loc_0011DDE9:
    Push(c, 0x0u);  // 0011DDE9 push 0x00
    Push(c, c.ecx);  // 0011DDEB push ecx
    Push(c, c.edx);  // 0011DDEC push edx
    CallAt(c, 0x0011DCD0, 0x0011DDF2);  // 0011DDED call 0x0011DCD0
    c.esp = c.esp + 0xCu;  // 0011DDF2 add esp, 0x0C
    W32(c.edi, c.eax);  // 0011DDF5 mov [edi], eax
    c.eax = c.edi;  // 0011DDF7 mov eax, edi
    c.edi = Pop(c);  // 0011DDF9 pop edi
    c.ebx = Pop(c);  // 0011DDFA pop ebx
    return Ret(c, 0x4);  // 0011DDFB ret 0x04
}

// ScriptString_AppendN (0011E1C0)
// ScriptString_AppendN (ecx the string; text, length): nothing for no text or no length; a string without a rep gets a
// new one; a rep with room, owned alone, has the text appended; otherwise a new rep of both (the old one let go)
void ScriptString_AppendN(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.esp + 0x4u);  // 0011E1C0 mov eax, [esp+0x04]
    ua = c.eax;
    Push(c, c.esi);  // 0011E1C6 push esi
    c.esi = c.ecx;  // 0011E1C7 mov esi, ecx
    if (ua == 0) goto loc_0011E285;  // 0011E1C9 jz 0x0011E285
    Push(c, c.edi);  // 0011E1CF push edi
    c.edi = R32(c.esp + 0x10u);  // 0011E1D0 mov edi, [esp+0x10]
    if (c.edi == 0) goto loc_0011E284;  // 0011E1D6 jz 0x0011E284
    c.ecx = R32(c.esi);  // 0011E1DC mov ecx, [esi]
    if (c.ecx == 0) {  // 0011E1E0 jnz 0x0011E1F4
        Push(c, c.ecx);  // 0011E1E2 push ecx
        Push(c, c.edi);  // 0011E1E3 push edi
        Push(c, c.eax);  // 0011E1E4 push eax
        CallAt(c, 0x0011DCD0, 0x0011E1EA);  // 0011E1E5 call 0x0011DCD0
        c.esp = c.esp + 0xCu;  // 0011E1EA add esp, 0x0C
        c.edi = Pop(c);  // 0011E1ED pop edi
        W32(c.esi, c.eax);  // 0011E1EE mov [esi], eax
        c.esi = Pop(c);  // 0011E1F0 pop esi
        return Ret(c, 0x8);  // 0011E1F1 ret 0x08
    }
    c.eax = uint32_t(R16(c.ecx + 0x2u));  // 0011E1F4 movzx eax, word ptr [ecx+0x02]
    Push(c, c.ebx);  // 0011E1F8 push ebx
    Push(c, c.ebp);  // 0011E1F9 push ebp
    c.ebp = uint32_t(R16(c.ecx));  // 0011E1FA movzx ebp, word ptr [ecx]
    c.edx = c.eax + c.edi * 1;  // 0011E1FD lea edx, [eax+edi*1]
    c.ebx = c.edx + 0x1u;  // 0011E200 lea ebx, [edx+0x01]
    if (c.ebx >= c.ebp) {  // 0011E205 jb 0x0011E243
        Push(c, c.edx);  // 0011E207 push edx
        Push(c, c.eax);  // 0011E208 push eax
        c.ecx = c.ecx + 0x6u;  // 0011E209 add ecx, 0x06
        Push(c, c.ecx);  // 0011E20C push ecx
        CallAt(c, 0x0011DCD0, 0x0011E212);  // 0011E20D call 0x0011DCD0
        c.esp = c.esp + 0xCu;  // 0011E212 add esp, 0x0C
        c.ebx = c.eax;  // 0011E215 mov ebx, eax
        c.eax = R32(c.esp + 0x14u);  // 0011E217 mov eax, [esp+0x14]
        Push(c, c.edi);  // 0011E21B push edi
        Push(c, c.eax);  // 0011E21C push eax
        c.ecx = c.ebx;  // 0011E21D mov ecx, ebx
        CallAt(c, 0x0011D580, 0x0011E224);  // 0011E21F call 0x0011D580
        c.eax = R32(c.esi);  // 0011E224 mov eax, [esi]
        W16(c.eax + 0x4u, uint16_t(uint32_t(R16(c.eax + 0x4u)) - 1u));  // 0011E226 dec word ptr [eax+0x04]
        if (int16_t(uint32_t(R16(c.eax + 0x4u))) > int16_t(0x0u)) goto loc_0011E280;  // 0011E22F jnle 0x0011E280
        Push(c, c.eax);  // 0011E231 push eax
        CallAt(c, 0x002F5E10, 0x0011E237);  // 0011E232 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0011E237 add esp, 0x04
        c.ebp = Pop(c);  // 0011E23A pop ebp
        W32(c.esi, c.ebx);  // 0011E23B mov [esi], ebx
        c.ebx = Pop(c);  // 0011E23D pop ebx
        c.edi = Pop(c);  // 0011E23E pop edi
        c.esi = Pop(c);  // 0011E23F pop esi
        return Ret(c, 0x8);  // 0011E240 ret 0x08
    }
    if (uint32_t(R16(c.ecx + 0x4u)) == 0x1u) {  // 0011E248 jnz 0x0011E25C
        c.edx = R32(c.esp + 0x14u);  // 0011E24A mov edx, [esp+0x14]
        Push(c, c.edi);  // 0011E24E push edi
        Push(c, c.edx);  // 0011E24F push edx
        CallAt(c, 0x0011D580, 0x0011E255);  // 0011E250 call 0x0011D580
        c.ebp = Pop(c);  // 0011E255 pop ebp
        c.ebx = Pop(c);  // 0011E256 pop ebx
        c.edi = Pop(c);  // 0011E257 pop edi
        c.esi = Pop(c);  // 0011E258 pop esi
        return Ret(c, 0x8);  // 0011E259 ret 0x08
    }
    Push(c, c.edx);  // 0011E25C push edx
    Push(c, c.eax);  // 0011E25D push eax
    c.ecx = c.ecx + 0x6u;  // 0011E25E add ecx, 0x06
    Push(c, c.ecx);  // 0011E261 push ecx
    CallAt(c, 0x0011DCD0, 0x0011E267);  // 0011E262 call 0x0011DCD0
    c.esp = c.esp + 0xCu;  // 0011E267 add esp, 0x0C
    c.ebx = c.eax;  // 0011E26A mov ebx, eax
    c.eax = R32(c.esp + 0x14u);  // 0011E26C mov eax, [esp+0x14]
    Push(c, c.edi);  // 0011E270 push edi
    Push(c, c.eax);  // 0011E271 push eax
    c.ecx = c.ebx;  // 0011E272 mov ecx, ebx
    CallAt(c, 0x0011D580, 0x0011E279);  // 0011E274 call 0x0011D580
    c.ecx = R32(c.esi);  // 0011E279 mov ecx, [esi]
    CallAt(c, 0x0011D5B0, 0x0011E280);  // 0011E27B call 0x0011D5B0
loc_0011E280:
    c.ebp = Pop(c);  // 0011E280 pop ebp
    W32(c.esi, c.ebx);  // 0011E281 mov [esi], ebx
    c.ebx = Pop(c);  // 0011E283 pop ebx
loc_0011E284:
    c.edi = Pop(c);  // 0011E284 pop edi
loc_0011E285:
    c.esi = Pop(c);  // 0011E285 pop esi
    return Ret(c, 0x8);  // 0011E286 ret 0x08
}

// ScriptString_Substr (0011E290)
// ScriptString_Substr (ecx the string; out, start, count): a new string of count characters from start (clamped to
// the text) made in out, or none when the string is empty, start is past its end or count is 0; the character after
// the piece is cut to 0 while it is copied and kept meanwhile in the start argument's slot. Returns out
void ScriptString_Substr(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8u;  // 0011E290 sub esp, 0x08
    Push(c, c.esi);  // 0011E293 push esi
    c.esi = c.ecx;  // 0011E294 mov esi, ecx
    c.ecx = R32(c.esi);  // 0011E296 mov ecx, [esi]
    ua = c.ecx;
    Push(c, c.edi);  // 0011E29A push edi
    W32(c.esp + 0x8u, c.esi);  // 0011E29B mov [esp+0x08], esi
    W32(c.esp + 0xCu, 0x0u);  // 0011E29F mov dword ptr [esp+0x0C], 0x00
    if (ua == 0) goto loc_0011E326;  // 0011E2A7 jz 0x0011E326
    c.edx = uint32_t(R16(c.ecx + 0x2u));  // 0011E2A9 movzx edx, word ptr [ecx+0x02]
    c.eax = R32(c.esp + 0x18u);  // 0011E2AD mov eax, [esp+0x18]
    if (c.eax >= c.edx) goto loc_0011E326;  // 0011E2B3 jnb 0x0011E326
    c.edi = R32(c.esp + 0x1Cu);  // 0011E2B5 mov edi, [esp+0x1C]
    if (c.edi == 0) goto loc_0011E326;  // 0011E2BB jz 0x0011E326
    Push(c, c.ebx);  // 0011E2BD push ebx
    c.ebx = c.eax + c.edi * 1;  // 0011E2BE lea ebx, [eax+edi*1]
    ua = c.ebx; ub = c.edx;
    Push(c, c.ebp);  // 0011E2C3 push ebp
    if (ua > ub) {  // 0011E2C4 jbe 0x0011E2CA
        c.edx = c.edx - c.eax;  // 0011E2C6 sub edx, eax
        c.edi = c.edx;  // 0011E2C8 mov edi, edx
    }
    c.ebp = c.eax + c.edi * 1;  // 0011E2CA lea ebp, [eax+edi*1]
    SetLow8(c.edx, uint32_t(R8(c.ecx + c.ebp * 1 + 0x6u)));  // 0011E2CD mov dl, byte ptr [ecx+ebp*1+0x06]
    W8(c.ecx + c.ebp * 1 + 0x6u, uint8_t(0x0u));  // 0011E2D1 mov byte ptr [ecx+ebp*1+0x06], 0x00
    c.ecx = R32(c.esi);  // 0011E2D6 mov ecx, [esi]
    c.esi = c.edi + 0x27u;  // 0011E2D8 lea esi, [edi+0x27]
    c.esi = c.esi & 0xFFFFFFE0u;  // 0011E2DB and esi, 0xFFFFFFE0
    Push(c, 0x4u);  // 0011E2DE push 0x04
    Push(c, c.esi);  // 0011E2E0 push esi
    W8(c.esp + 0x28u, uint8_t((c.edx & 0xFF)));  // 0011E2E1 mov byte ptr [esp+0x28], dl
    c.ebx = c.ecx + c.eax * 1 + 0x6u;  // 0011E2E5 lea ebx, [ecx+eax*1+0x06]
    CallAt(c, 0x002FB3D0, 0x0011E2EE);  // 0011E2E9 call 0x002FB3D0
    c.esp = c.esp + 0x8u;  // 0011E2EE add esp, 0x08
    c.esi = c.esi + 0xFFFFFFFAu;  // 0011E2F1 add esi, 0xFFFFFFFA
    if (c.eax != 0) {  // 0011E2F6 jz 0x0011E304
        Push(c, c.ebx);  // 0011E2F8 push ebx
        Push(c, c.edi);  // 0011E2F9 push edi
        Push(c, c.esi);  // 0011E2FA push esi
        c.ecx = c.eax;  // 0011E2FB mov ecx, eax
        CallAt(c, 0x0011D540, 0x0011E302);  // 0011E2FD call 0x0011D540
        goto loc_0011E306;  // 0011E302 jmp 0x0011E306
    }
    c.eax = 0u;  // 0011E304 xor eax, eax
loc_0011E306:
    c.edx = R32(c.esp + 0x10u);  // 0011E306 mov edx, [esp+0x10]
    c.ecx = R32(c.edx);  // 0011E30A mov ecx, [edx]
    SetLow8(c.edx, uint32_t(R8(c.esp + 0x20u)));  // 0011E30C mov dl, byte ptr [esp+0x20]
    W8(c.ecx + c.ebp * 1 + 0x6u, uint8_t((c.edx & 0xFF)));  // 0011E310 mov byte ptr [ecx+ebp*1+0x06], dl
    c.ecx = R32(c.esp + 0x1Cu);  // 0011E314 mov ecx, [esp+0x1C]
    c.ebp = Pop(c);  // 0011E318 pop ebp
    c.ebx = Pop(c);  // 0011E319 pop ebx
    c.edi = Pop(c);  // 0011E31A pop edi
    W32(c.ecx, c.eax);  // 0011E31B mov [ecx], eax
    c.eax = c.ecx;  // 0011E31D mov eax, ecx
    c.esi = Pop(c);  // 0011E31F pop esi
    c.esp = c.esp + 0x8u;  // 0011E320 add esp, 0x08
    return Ret(c, 0xC);  // 0011E323 ret 0x0C
loc_0011E326:
    c.eax = R32(c.esp + 0x14u);  // 0011E326 mov eax, [esp+0x14]
    c.edi = Pop(c);  // 0011E32A pop edi
    W32(c.eax, 0x0u);  // 0011E32B mov dword ptr [eax], 0x00
    c.esi = Pop(c);  // 0011E331 pop esi
    c.esp = c.esp + 0x8u;  // 0011E332 add esp, 0x08
    return Ret(c, 0xC);  // 0011E335 ret 0x0C
}

// ScriptString_Concat (0011E340)
// ScriptString_Concat (out, a, b): out made a string of a's text followed by b's; when one is empty out shares the
// other's rep (or has none). Returns out
void ScriptString_Concat(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 0011E340 push ecx
    Push(c, c.esi);  // 0011E341 push esi
    c.esi = R32(c.esp + 0x14u);  // 0011E342 mov esi, [esp+0x14]
    c.eax = R32(c.esi);  // 0011E346 mov eax, [esi]
    ua = c.eax;
    W32(c.esp + 0x4u, 0x0u);  // 0011E34A mov dword ptr [esp+0x04], 0x00
    if (ua != 0) {  // 0011E352 jz 0x0011E35C
        c.edx = uint32_t(R16(c.eax + 0x2u));  // 0011E354 movzx edx, word ptr [eax+0x02]
        if (c.edx != 0) goto loc_0011E379;  // 0011E35A jnz 0x0011E379
    }
    c.eax = R32(c.esp + 0xCu);  // 0011E35C mov eax, [esp+0x0C]
    c.ecx = R32(c.esp + 0x10u);  // 0011E360 mov ecx, [esp+0x10]
    W32(c.eax, 0x0u);  // 0011E364 mov dword ptr [eax], 0x00
    c.ecx = R32(c.ecx);  // 0011E36A mov ecx, [ecx]
    if (c.ecx == 0) goto loc_0011E3EA;  // 0011E36E jz 0x0011E3EA
    W32(c.eax, c.ecx);  // 0011E370 mov [eax], ecx
    W16(c.ecx + 0x4u, uint16_t(uint32_t(R16(c.ecx + 0x4u)) + 1u));  // 0011E372 inc word ptr [ecx+0x04]
    c.esi = Pop(c);  // 0011E376 pop esi
    c.ecx = Pop(c);  // 0011E377 pop ecx
    return Ret(c);  // 0011E378 ret
loc_0011E379:
    c.eax = R32(c.esp + 0x10u);  // 0011E379 mov eax, [esp+0x10]
    c.ecx = R32(c.eax);  // 0011E37D mov ecx, [eax]
    if (c.ecx != 0) {  // 0011E381 jz 0x0011E38B
        c.eax = uint32_t(R16(c.ecx + 0x2u));  // 0011E383 movzx eax, word ptr [ecx+0x02]
        if (c.eax != 0) goto loc_0011E3A4;  // 0011E389 jnz 0x0011E3A4
    }
    c.eax = R32(c.esp + 0xCu);  // 0011E38B mov eax, [esp+0x0C]
    W32(c.eax, 0x0u);  // 0011E38F mov dword ptr [eax], 0x00
    c.ecx = R32(c.esi);  // 0011E395 mov ecx, [esi]
    if (c.ecx == 0) goto loc_0011E3EA;  // 0011E399 jz 0x0011E3EA
    W32(c.eax, c.ecx);  // 0011E39B mov [eax], ecx
    W16(c.ecx + 0x4u, uint16_t(uint32_t(R16(c.ecx + 0x4u)) + 1u));  // 0011E39D inc word ptr [ecx+0x04]
    c.esi = Pop(c);  // 0011E3A1 pop esi
    c.ecx = Pop(c);  // 0011E3A2 pop ecx
    return Ret(c);  // 0011E3A3 ret
loc_0011E3A4:
    c.edx = c.edx + c.eax;  // 0011E3A4 add edx, eax
    Push(c, c.edx);  // 0011E3A6 push edx
    Push(c, c.eax);  // 0011E3A7 push eax
    c.ecx = c.ecx + 0x6u;  // 0011E3A8 add ecx, 0x06
    Push(c, c.ecx);  // 0011E3AB push ecx
    CallAt(c, 0x0011DCD0, 0x0011E3B1);  // 0011E3AC call 0x0011DCD0
    c.ecx = c.eax;  // 0011E3B1 mov ecx, eax
    c.eax = R32(c.esi);  // 0011E3B3 mov eax, [esi]
    c.esp = c.esp + 0xCu;  // 0011E3B5 add esp, 0x0C
    if (c.eax != 0) {  // 0011E3BA jz 0x0011E3C2
        c.edx = uint32_t(R16(c.eax + 0x2u));  // 0011E3BC movzx edx, word ptr [eax+0x02]
        goto loc_0011E3C4;  // 0011E3C0 jmp 0x0011E3C4
    }
    c.edx = 0u;  // 0011E3C2 xor edx, edx
loc_0011E3C4:
    if (c.eax != 0) {  // 0011E3C6 jz 0x0011E3DB
        c.eax = c.eax + 0x6u;  // 0011E3C8 add eax, 0x06
        Push(c, c.edx);  // 0011E3CB push edx
        Push(c, c.eax);  // 0011E3CC push eax
        CallAt(c, 0x0011D580, 0x0011E3D2);  // 0011E3CD call 0x0011D580
        c.eax = R32(c.esp + 0xCu);  // 0011E3D2 mov eax, [esp+0x0C]
        W32(c.eax, c.ecx);  // 0011E3D6 mov [eax], ecx
        c.esi = Pop(c);  // 0011E3D8 pop esi
        c.ecx = Pop(c);  // 0011E3D9 pop ecx
        return Ret(c);  // 0011E3DA ret
    }
    c.eax = 0u;  // 0011E3DB xor eax, eax
    Push(c, c.edx);  // 0011E3DD push edx
    Push(c, c.eax);  // 0011E3DE push eax
    CallAt(c, 0x0011D580, 0x0011E3E4);  // 0011E3DF call 0x0011D580
    c.eax = R32(c.esp + 0xCu);  // 0011E3E4 mov eax, [esp+0x0C]
    W32(c.eax, c.ecx);  // 0011E3E8 mov [eax], ecx
loc_0011E3EA:
    c.esi = Pop(c);  // 0011E3EA pop esi
    c.ecx = Pop(c);  // 0011E3EB pop ecx
    return Ret(c);  // 0011E3EC ret
}

// KeyTable_Clear (0011E910)
// KeyTable_Clear (ecx the table): every value let go through its key's destructor, the pairs freed (the count kept)
void KeyTable_Clear(X86Context& c) {
    Push(c, c.ecx);  // 0011E910 push ecx
    Push(c, c.esi);  // 0011E911 push esi
    c.esi = c.ecx;  // 0011E912 mov esi, ecx
    c.eax = R32(c.esi);  // 0011E914 mov eax, [esi]
    Push(c, c.edi);  // 0011E916 push edi
    c.edi = 0u;  // 0011E917 xor edi, edi
    if (int32_t(c.eax) == 0) goto loc_0011E969;  // 0011E91B jbe 0x0011E969
    // 0011E91D lea ecx, [ecx] (filler)
loc_0011E920:
    c.eax = R32(0x922E70u);  // 0011E920 mov eax, [0x00922E70]
    if (c.eax != 0) {  // 0011E927 jz 0x0011E950
        c.edx = R32(c.esi + 0x8u);  // 0011E929 mov edx, [esi+0x08]
        c.ecx = c.esp + 0x8u;  // 0011E92C lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 0011E930 push ecx
        c.ecx = R32(c.edx + c.edi * 8);  // 0011E931 mov ecx, [edx+edi*8]
        Push(c, 0x0u);  // 0011E934 push 0x00
        Push(c, 0x0u);  // 0011E936 push 0x00
        Push(c, 0x0u);  // 0011E938 push 0x00
        Push(c, c.ecx);  // 0011E93A push ecx
        W32(c.esp + 0x1Cu, 0x0u);  // 0011E93B mov dword ptr [esp+0x1C], 0x00
        CallAt(c, c.eax, 0x0011E945);  // 0011E943 call eax
        c.eax = R32(c.esp + 0x1Cu);  // 0011E945 mov eax, [esp+0x1C]
        c.esp = c.esp + 0x14u;  // 0011E949 add esp, 0x14
        if (c.eax != 0) goto loc_0011E955;  // 0011E94E jnz 0x0011E955
    }
    c.eax = 0x11DB00u;  // 0011E950 mov eax, 0x11DB00
loc_0011E955:
    c.edx = R32(c.esi + 0x8u);  // 0011E955 mov edx, [esi+0x08]
    c.ecx = R32(c.edx + c.edi * 8 + 0x4u);  // 0011E958 mov ecx, [edx+edi*8+0x04]
    Push(c, c.ecx);  // 0011E95C push ecx
    CallAt(c, c.eax, 0x0011E95F);  // 0011E95D call eax
    c.eax = R32(c.esi);  // 0011E95F mov eax, [esi]
    c.esp = c.esp + 0x4u;  // 0011E961 add esp, 0x04
    c.edi = c.edi + 1u;  // 0011E964 inc edi
    if (c.edi < c.eax) goto loc_0011E920;  // 0011E967 jb 0x0011E920
loc_0011E969:
    c.edx = R32(c.esi + 0x8u);  // 0011E969 mov edx, [esi+0x08]
    Push(c, c.edx);  // 0011E96C push edx
    CallAt(c, 0x002F5E10, 0x0011E972);  // 0011E96D call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0011E972 add esp, 0x04
    c.edi = Pop(c);  // 0011E975 pop edi
    W32(c.esi + 0x8u, 0x0u);  // 0011E976 mov dword ptr [esi+0x08], 0x00
    c.esi = Pop(c);  // 0011E97D pop esi
    c.ecx = Pop(c);  // 0011E97E pop ecx
    return Ret(c);  // 0011E97F ret
}

// KeyTable_Remove (0011E980)
// KeyTable_Remove (ecx the table; key): the key's pair, when there is one, has its value let go through the key's
// destructor and the last pair moved into its place
void KeyTable_Remove(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0011E980 push esi
    c.esi = c.ecx;  // 0011E981 mov esi, ecx
    c.eax = R32(c.esi);  // 0011E983 mov eax, [esi]
    Push(c, c.edi);  // 0011E985 push edi
    c.edi = 0u;  // 0011E986 xor edi, edi
    if (int32_t(c.eax) == 0) goto loc_0011EA09;  // 0011E98A jbe 0x0011EA09
    c.ecx = R32(c.esi + 0x8u);  // 0011E98C mov ecx, [esi+0x08]
    c.edx = R32(c.esp + 0xCu);  // 0011E98F mov edx, [esp+0x0C]
    c.eax = c.ecx;  // 0011E993 mov eax, ecx
    Push(c, c.ebx);  // 0011E995 push ebx
loc_0011E996:
    if (R32(c.eax) != c.edx) {  // 0011E998 jz 0x0011E9AA
        c.ebx = R32(c.esi);  // 0011E99A mov ebx, [esi]
        c.edi = c.edi + 1u;  // 0011E99C inc edi
        c.eax = c.eax + 0x8u;  // 0011E99D add eax, 0x08
        if (c.edi < c.ebx) goto loc_0011E996;  // 0011E9A2 jb 0x0011E996
        c.ebx = Pop(c);  // 0011E9A4 pop ebx
        c.edi = Pop(c);  // 0011E9A5 pop edi
        c.esi = Pop(c);  // 0011E9A6 pop esi
        return Ret(c, 0x4);  // 0011E9A7 ret 0x04
    }
    c.eax = R32(0x922E70u);  // 0011E9AA mov eax, [0x00922E70]
    if (c.eax != 0) {  // 0011E9B1 jz 0x0011E9D7
        c.ecx = R32(c.ecx + c.edi * 8);  // 0011E9B3 mov ecx, [ecx+edi*8]
        c.edx = c.esp + 0x10u;  // 0011E9B6 lea edx, [esp+0x10]
        Push(c, c.edx);  // 0011E9BA push edx
        Push(c, 0x0u);  // 0011E9BB push 0x00
        Push(c, 0x0u);  // 0011E9BD push 0x00
        Push(c, 0x0u);  // 0011E9BF push 0x00
        Push(c, c.ecx);  // 0011E9C1 push ecx
        W32(c.esp + 0x24u, 0x0u);  // 0011E9C2 mov dword ptr [esp+0x24], 0x00
        CallAt(c, c.eax, 0x0011E9CC);  // 0011E9CA call eax
        c.eax = R32(c.esp + 0x24u);  // 0011E9CC mov eax, [esp+0x24]
        c.esp = c.esp + 0x14u;  // 0011E9D0 add esp, 0x14
        if (c.eax != 0) goto loc_0011E9DC;  // 0011E9D5 jnz 0x0011E9DC
    }
    c.eax = 0x11DB00u;  // 0011E9D7 mov eax, 0x11DB00
loc_0011E9DC:
    c.edx = R32(c.esi + 0x8u);  // 0011E9DC mov edx, [esi+0x08]
    c.ecx = R32(c.edx + c.edi * 8 + 0x4u);  // 0011E9DF mov ecx, [edx+edi*8+0x04]
    Push(c, c.ecx);  // 0011E9E3 push ecx
    CallAt(c, c.eax, 0x0011E9E6);  // 0011E9E4 call eax
    c.ecx = R32(c.esi);  // 0011E9E6 mov ecx, [esi]
    c.esp = c.esp + 0x4u;  // 0011E9E8 add esp, 0x04
    c.ecx = c.ecx - 1u;  // 0011E9EB dec ecx
    ua = c.edi; ub = c.ecx;
    W32(c.esi, c.ecx);  // 0011E9EE mov [esi], ecx
    if (ua < ub) {  // 0011E9F0 jnb 0x0011EA08
        c.eax = R32(c.esi + 0x8u);  // 0011E9F2 mov eax, [esi+0x08]
        c.edx = R32(c.eax + c.ecx * 8);  // 0011E9F5 mov edx, [eax+ecx*8]
        W32(c.eax + c.edi * 8, c.edx);  // 0011E9F8 mov [eax+edi*8], edx
        c.eax = R32(c.esi + 0x8u);  // 0011E9FB mov eax, [esi+0x08]
        c.ecx = R32(c.esi);  // 0011E9FE mov ecx, [esi]
        c.edx = R32(c.eax + c.ecx * 8 + 0x4u);  // 0011EA00 mov edx, [eax+ecx*8+0x04]
        W32(c.eax + c.edi * 8 + 0x4u, c.edx);  // 0011EA04 mov [eax+edi*8+0x04], edx
    }
    c.ebx = Pop(c);  // 0011EA08 pop ebx
loc_0011EA09:
    c.edi = Pop(c);  // 0011EA09 pop edi
    c.esi = Pop(c);  // 0011EA0A pop esi
    return Ret(c, 0x4);  // 0011EA0B ret 0x04
}

// KeyTable_Set (0011EA10)
// KeyTable_Set (ecx the table; key, value): the key's value replaced (the old one let go through its destructor), or
// a new pair added at the end, the pairs grown by 8 when full. The script engine's own table (0x922e94) may not be
// changed: it throws. Returns the value's slot
void KeyTable_Set(X86Context& c) {
    Push(c, c.esi);  // 0011EA10 push esi
    c.esi = c.ecx;  // 0011EA11 mov esi, ecx
    if (c.esi == 0x922E94u) {  // 0011EA19 jnz 0x0011EA38
        CallAt(c, R32(0x92219Cu), 0x0011EA21);  // 0011EA1B call [0x0092219C]
        SetLow8(c.eax, uint32_t(R8(c.esp + 0xCu)));  // 0011EA21 mov al, byte ptr [esp+0x0C]
        Push(c, 0x88AC80u);  // 0011EA25 push 0x88AC80
        c.ecx = c.esp + 0x10u;  // 0011EA2A lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 0011EA2E push ecx
        W8(c.esp + 0x14u, uint8_t((c.eax & 0xFF)));  // 0011EA2F mov byte ptr [esp+0x14], al
        CallAt(c, 0x001F2302, 0x0011EA38);  // 0011EA33 call 0x001F2302
    }
    c.ecx = R32(c.esi);  // 0011EA38 mov ecx, [esi]
    Push(c, c.ebx);  // 0011EA3A push ebx
    c.ebx = R32(c.esp + 0xCu);  // 0011EA3B mov ebx, [esp+0x0C]
    Push(c, c.ebp);  // 0011EA3F push ebp
    Push(c, c.edi);  // 0011EA40 push edi
    c.edi = 0u;  // 0011EA41 xor edi, edi
    if (int32_t(c.ecx) == 0) goto loc_0011EA5E;  // 0011EA45 jbe 0x0011EA5E
    c.edx = R32(c.esi + 0x8u);  // 0011EA47 mov edx, [esi+0x08]
    c.eax = c.edx;  // 0011EA4A mov eax, edx
    // 0011EA4C lea esp, [esp] (filler)
loc_0011EA50:
    if (R32(c.eax) == c.ebx) goto loc_0011EAD0;  // 0011EA52 jz 0x0011EAD0
    c.ebp = R32(c.esi);  // 0011EA54 mov ebp, [esi]
    c.edi = c.edi + 1u;  // 0011EA56 inc edi
    c.eax = c.eax + 0x8u;  // 0011EA57 add eax, 0x08
    if (c.edi < c.ebp) goto loc_0011EA50;  // 0011EA5C jb 0x0011EA50
loc_0011EA5E:
    c.eax = R32(c.esi + 0x4u);  // 0011EA5E mov eax, [esi+0x04]
    if (c.ecx != c.eax) goto loc_0011EAA8;  // 0011EA63 jnz 0x0011EAA8
    c.edi = R32(c.esi + 0x8u);  // 0011EA65 mov edi, [esi+0x08]
    c.eax = c.eax + 0x8u;  // 0011EA68 add eax, 0x08
    W32(c.esi + 0x4u, c.eax);  // 0011EA6B mov [esi+0x04], eax
    c.eax = c.eax << 3u;  // 0011EA6E shl eax, 0x03
    Push(c, 0x4u);  // 0011EA71 push 0x04
    Push(c, c.eax);  // 0011EA73 push eax
    CallAt(c, 0x002FB3D0, 0x0011EA79);  // 0011EA74 call 0x002FB3D0
    c.ecx = R32(c.esi);  // 0011EA79 mov ecx, [esi]
    W32(c.esi + 0x8u, c.eax);  // 0011EA7B mov [esi+0x08], eax
    c.esp = c.esp + 0x8u;  // 0011EA7E add esp, 0x08
    c.eax = 0u;  // 0011EA81 xor eax, eax
    if (int32_t(c.ecx) == 0) goto loc_0011EA9F;  // 0011EA85 jbe 0x0011EA9F
loc_0011EA87:
    c.edx = R32(c.edi + c.eax * 8);  // 0011EA87 mov edx, [edi+eax*8]
    c.ecx = R32(c.esi + 0x8u);  // 0011EA8A mov ecx, [esi+0x08]
    W32(c.ecx + c.eax * 8, c.edx);  // 0011EA8D mov [ecx+eax*8], edx
    c.edx = R32(c.edi + c.eax * 8 + 0x4u);  // 0011EA90 mov edx, [edi+eax*8+0x04]
    W32(c.ecx + c.eax * 8 + 0x4u, c.edx);  // 0011EA94 mov [ecx+eax*8+0x04], edx
    c.ecx = R32(c.esi);  // 0011EA98 mov ecx, [esi]
    c.eax = c.eax + 1u;  // 0011EA9A inc eax
    if (c.eax < c.ecx) goto loc_0011EA87;  // 0011EA9D jb 0x0011EA87
loc_0011EA9F:
    Push(c, c.edi);  // 0011EA9F push edi
    CallAt(c, 0x002F5E10, 0x0011EAA5);  // 0011EAA0 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0011EAA5 add esp, 0x04
loc_0011EAA8:
    c.eax = R32(c.esi);  // 0011EAA8 mov eax, [esi]
    c.ecx = R32(c.esi + 0x8u);  // 0011EAAA mov ecx, [esi+0x08]
    W32(c.ecx + c.eax * 8, c.ebx);  // 0011EAAD mov [ecx+eax*8], ebx
    c.edx = R32(c.esi);  // 0011EAB0 mov edx, [esi]
    c.eax = R32(c.esi + 0x8u);  // 0011EAB2 mov eax, [esi+0x08]
    c.ecx = R32(c.esp + 0x18u);  // 0011EAB5 mov ecx, [esp+0x18]
    W32(c.eax + c.edx * 8 + 0x4u, c.ecx);  // 0011EAB9 mov [eax+edx*8+0x04], ecx
    c.ecx = R32(c.esi);  // 0011EABD mov ecx, [esi]
    c.edx = R32(c.esi + 0x8u);  // 0011EABF mov edx, [esi+0x08]
    c.edi = Pop(c);  // 0011EAC2 pop edi
    c.ebp = Pop(c);  // 0011EAC3 pop ebp
    c.eax = c.edx + c.ecx * 8 + 0x4u;  // 0011EAC4 lea eax, [edx+ecx*8+0x04]
    c.ecx = c.ecx + 1u;  // 0011EAC8 inc ecx
    c.ebx = Pop(c);  // 0011EAC9 pop ebx
    W32(c.esi, c.ecx);  // 0011EACA mov [esi], ecx
    c.esi = Pop(c);  // 0011EACC pop esi
    return Ret(c, 0x8);  // 0011EACD ret 0x08
loc_0011EAD0:
    c.eax = R32(0x922E70u);  // 0011EAD0 mov eax, [0x00922E70]
    if (c.eax != 0) {  // 0011EAD7 jz 0x0011EAFD
        c.edx = R32(c.edx + c.edi * 8);  // 0011EAD9 mov edx, [edx+edi*8]
        c.ecx = c.esp + 0x14u;  // 0011EADC lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0011EAE0 push ecx
        Push(c, 0x0u);  // 0011EAE1 push 0x00
        Push(c, 0x0u);  // 0011EAE3 push 0x00
        Push(c, 0x0u);  // 0011EAE5 push 0x00
        Push(c, c.edx);  // 0011EAE7 push edx
        W32(c.esp + 0x28u, 0x0u);  // 0011EAE8 mov dword ptr [esp+0x28], 0x00
        CallAt(c, c.eax, 0x0011EAF2);  // 0011EAF0 call eax
        c.eax = R32(c.esp + 0x28u);  // 0011EAF2 mov eax, [esp+0x28]
        c.esp = c.esp + 0x14u;  // 0011EAF6 add esp, 0x14
        if (c.eax != 0) goto loc_0011EB02;  // 0011EAFB jnz 0x0011EB02
    }
    c.eax = 0x11DB00u;  // 0011EAFD mov eax, 0x11DB00
loc_0011EB02:
    c.ecx = R32(c.esi + 0x8u);  // 0011EB02 mov ecx, [esi+0x08]
    c.edx = R32(c.ecx + c.edi * 8 + 0x4u);  // 0011EB05 mov edx, [ecx+edi*8+0x04]
    Push(c, c.edx);  // 0011EB09 push edx
    CallAt(c, c.eax, 0x0011EB0C);  // 0011EB0A call eax
    c.eax = R32(c.esi + 0x8u);  // 0011EB0C mov eax, [esi+0x08]
    c.ecx = R32(c.esp + 0x1Cu);  // 0011EB0F mov ecx, [esp+0x1C]
    W32(c.eax + c.edi * 8 + 0x4u, c.ecx);  // 0011EB13 mov [eax+edi*8+0x04], ecx
    c.edx = R32(c.esi + 0x8u);  // 0011EB17 mov edx, [esi+0x08]
    c.esp = c.esp + 0x4u;  // 0011EB1A add esp, 0x04
    c.eax = c.edx + c.edi * 8 + 0x4u;  // 0011EB1D lea eax, [edx+edi*8+0x04]
    c.edi = Pop(c);  // 0011EB21 pop edi
    c.ebp = Pop(c);  // 0011EB22 pop ebp
    c.ebx = Pop(c);  // 0011EB23 pop ebx
    c.esi = Pop(c);  // 0011EB24 pop esi
    return Ret(c, 0x8);  // 0011EB25 ret 0x08
}

// ScriptString_FromText (0011EB50)
// ScriptString_FromText (ecx the string; text): the string given a new rep of the text (none for a null text, an
// empty one for ""), whatever it held before not let go. Returns the string
void ScriptString_FromText(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.edx = R32(c.esp + 0x4u);  // 0011EB50 mov edx, [esp+0x04]
    Push(c, c.esi);  // 0011EB54 push esi
    c.esi = c.ecx;  // 0011EB55 mov esi, ecx
    c.ecx = 0u;  // 0011EB57 xor ecx, ecx
    if (c.edx == 0) goto loc_0011EB6F;  // 0011EB5B jz 0x0011EB6F
    Push(c, c.ebx);  // 0011EB5D push ebx
    ua = uint32_t(R8(c.edx)); ub = 0x0u;
    c.eax = c.edx;  // 0011EB61 mov eax, edx
    if (ua == ub) goto loc_0011EB6E;  // 0011EB63 jz 0x0011EB6E
loc_0011EB65:
    SetLow8(c.ebx, uint32_t(R8(c.eax + 0x1u)));  // 0011EB65 mov bl, byte ptr [eax+0x01]
    c.eax = c.eax + 1u;  // 0011EB68 inc eax
    c.ecx = c.ecx + 1u;  // 0011EB69 inc ecx
    if ((c.ebx & 0xFF) != 0) goto loc_0011EB65;  // 0011EB6C jnz 0x0011EB65
loc_0011EB6E:
    c.ebx = Pop(c);  // 0011EB6E pop ebx
loc_0011EB6F:
    Push(c, 0x0u);  // 0011EB6F push 0x00
    Push(c, c.ecx);  // 0011EB71 push ecx
    Push(c, c.edx);  // 0011EB72 push edx
    CallAt(c, 0x0011DCD0, 0x0011EB78);  // 0011EB73 call 0x0011DCD0
    W32(c.esi, c.eax);  // 0011EB78 mov [esi], eax
    c.esp = c.esp + 0xCu;  // 0011EB7A add esp, 0x0C
    c.eax = c.esi;  // 0011EB7D mov eax, esi
    c.esi = Pop(c);  // 0011EB7F pop esi
    return Ret(c, 0x4);  // 0011EB80 ret 0x04
}

// ScriptString_AppendText (0011EBC0)
// ScriptString_AppendText (ecx the string; text): the text appended through ScriptString_AppendN with its length.
// Returns the string
void ScriptString_AppendText(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.edx = R32(c.esp + 0x4u);  // 0011EBC0 mov edx, [esp+0x04]
    Push(c, c.esi);  // 0011EBC4 push esi
    c.esi = c.ecx;  // 0011EBC5 mov esi, ecx
    c.ecx = 0u;  // 0011EBC7 xor ecx, ecx
    if (c.edx == 0) goto loc_0011EBDF;  // 0011EBCB jz 0x0011EBDF
    Push(c, c.ebx);  // 0011EBCD push ebx
    ua = uint32_t(R8(c.edx)); ub = 0x0u;
    c.eax = c.edx;  // 0011EBD1 mov eax, edx
    if (ua == ub) goto loc_0011EBDE;  // 0011EBD3 jz 0x0011EBDE
loc_0011EBD5:
    SetLow8(c.ebx, uint32_t(R8(c.eax + 0x1u)));  // 0011EBD5 mov bl, byte ptr [eax+0x01]
    c.eax = c.eax + 1u;  // 0011EBD8 inc eax
    c.ecx = c.ecx + 1u;  // 0011EBD9 inc ecx
    if ((c.ebx & 0xFF) != 0) goto loc_0011EBD5;  // 0011EBDC jnz 0x0011EBD5
loc_0011EBDE:
    c.ebx = Pop(c);  // 0011EBDE pop ebx
loc_0011EBDF:
    Push(c, c.ecx);  // 0011EBDF push ecx
    Push(c, c.edx);  // 0011EBE0 push edx
    c.ecx = c.esi;  // 0011EBE1 mov ecx, esi
    CallAt(c, 0x0011E1C0, 0x0011EBE8);  // 0011EBE3 call 0x0011E1C0
    c.eax = c.esi;  // 0011EBE8 mov eax, esi
    c.esi = Pop(c);  // 0011EBEA pop esi
    return Ret(c, 0x4);  // 0011EBEB ret 0x04
}

// ScriptString_TrimLeft (0011ED20)
// ScriptString_TrimLeft (ecx the string; characters): the leading characters found in the set cut off. Returns the
// string
void ScriptString_TrimLeft(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0011ED20 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0011ED26 push 0xFFFFFFFF
    Push(c, 0x36AFB8u);  // 0011ED28 push 0x36AFB8
    Push(c, c.eax);  // 0011ED2D push eax
    W32(c.fs_base, c.esp);  // 0011ED2E mov fs:[0x00000000], esp
    Push(c, c.ebx);  // 0011ED35 push ebx
    c.ebx = R32(c.esp + 0x14u);  // 0011ED36 mov ebx, [esp+0x14]
    Push(c, c.esi);  // 0011ED3A push esi
    Push(c, c.edi);  // 0011ED3B push edi
    c.edi = c.ecx;  // 0011ED3C mov edi, ecx
    c.esi = 0u;  // 0011ED3E xor esi, esi
loc_0011ED40:
    c.eax = R32(c.edi);  // 0011ED40 mov eax, [edi]
    if (c.eax == 0) goto loc_0011ED70;  // 0011ED44 jz 0x0011ED70
    c.ecx = uint32_t(R16(c.eax + 0x2u));  // 0011ED46 movzx ecx, word ptr [eax+0x02]
    if (c.esi >= c.ecx) goto loc_0011ED64;  // 0011ED4C jnb 0x0011ED64
    c.edx = uint32_t(int32_t(int8_t(uint32_t(R8(c.eax + c.esi * 1 + 0x6u)))));  // 0011ED4E movsx edx, byte ptr [eax+esi*1+0x06]
    Push(c, c.edx);  // 0011ED53 push edx
    Push(c, c.ebx);  // 0011ED54 push ebx
    CallAt(c, 0x001EF5E0, 0x0011ED5A);  // 0011ED55 call 0x001EF5E0
    c.esp = c.esp + 0x8u;  // 0011ED5A add esp, 0x08
    if (c.eax == 0) goto loc_0011ED64;  // 0011ED5F jz 0x0011ED64
    c.esi = c.esi + 1u;  // 0011ED61 inc esi
    goto loc_0011ED40;  // 0011ED62 jmp 0x0011ED40
loc_0011ED64:
    c.eax = R32(c.edi);  // 0011ED64 mov eax, [edi]
    if (c.eax == 0) goto loc_0011ED70;  // 0011ED68 jz 0x0011ED70
    c.eax = uint32_t(R16(c.eax + 0x2u));  // 0011ED6A movzx eax, word ptr [eax+0x02]
    goto loc_0011ED72;  // 0011ED6E jmp 0x0011ED72
loc_0011ED70:
    c.eax = 0u;  // 0011ED70 xor eax, eax
loc_0011ED72:
    Push(c, c.eax);  // 0011ED72 push eax
    Push(c, c.esi);  // 0011ED73 push esi
    c.eax = c.esp + 0x24u;  // 0011ED74 lea eax, [esp+0x24]
    Push(c, c.eax);  // 0011ED78 push eax
    c.ecx = c.edi;  // 0011ED79 mov ecx, edi
    CallAt(c, 0x0011E290, 0x0011ED80);  // 0011ED7B call 0x0011E290
    c.esi = R32(c.esp + 0x1Cu);  // 0011ED80 mov esi, [esp+0x1C]
    ua = c.esi;
    c.eax = R32(c.edi);  // 0011ED86 mov eax, [edi]
    W32(c.esp + 0x14u, 0x0u);  // 0011ED88 mov dword ptr [esp+0x14], 0x00
    W32(c.edi, c.esi);  // 0011ED90 mov [edi], esi
    if (ua != 0) {  // 0011ED92 jz 0x0011ED98
        W16(c.esi + 0x4u, uint16_t(uint32_t(R16(c.esi + 0x4u)) + 1u));  // 0011ED94 inc word ptr [esi+0x04]
    }
    if (c.eax == 0) goto loc_0011EDB0;  // 0011ED9A jz 0x0011EDB0
    W16(c.eax + 0x4u, uint16_t(uint32_t(R16(c.eax + 0x4u)) - 1u));  // 0011ED9C dec word ptr [eax+0x04]
    if (int16_t(uint32_t(R16(c.eax + 0x4u))) > int16_t(0x0u)) goto loc_0011EDB0;  // 0011EDA5 jnle 0x0011EDB0
    Push(c, c.eax);  // 0011EDA7 push eax
    CallAt(c, 0x002F5E10, 0x0011EDAD);  // 0011EDA8 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0011EDAD add esp, 0x04
loc_0011EDB0:
    ua = c.esi;
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0011EDB2 mov dword ptr [esp+0x14], 0xFFFFFFFF
    if (ua == 0) goto loc_0011EDD0;  // 0011EDBA jz 0x0011EDD0
    W16(c.esi + 0x4u, uint16_t(uint32_t(R16(c.esi + 0x4u)) - 1u));  // 0011EDBC dec word ptr [esi+0x04]
    if (int16_t(uint32_t(R16(c.esi + 0x4u))) > int16_t(0x0u)) goto loc_0011EDD0;  // 0011EDC5 jnle 0x0011EDD0
    Push(c, c.esi);  // 0011EDC7 push esi
    CallAt(c, 0x002F5E10, 0x0011EDCD);  // 0011EDC8 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0011EDCD add esp, 0x04
loc_0011EDD0:
    c.ecx = R32(c.esp + 0xCu);  // 0011EDD0 mov ecx, [esp+0x0C]
    c.eax = c.edi;  // 0011EDD4 mov eax, edi
    c.edi = Pop(c);  // 0011EDD6 pop edi
    c.esi = Pop(c);  // 0011EDD7 pop esi
    W32(c.fs_base, c.ecx);  // 0011EDD8 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0011EDDF pop ebx
    c.esp = c.esp + 0xCu;  // 0011EDE0 add esp, 0x0C
    return Ret(c, 0x4);  // 0011EDE3 ret 0x04
}

// ScriptString_TrimRight (0011EDF0)
// ScriptString_TrimRight (ecx the string; characters): the trailing characters found in the set cut off. Returns the
// string
void ScriptString_TrimRight(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0011EDF0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0011EDF6 push 0xFFFFFFFF
    Push(c, 0x36AFCAu);  // 0011EDF8 push 0x36AFCA
    Push(c, c.eax);  // 0011EDFD push eax
    W32(c.fs_base, c.esp);  // 0011EDFE mov fs:[0x00000000], esp
    Push(c, c.ebx);  // 0011EE05 push ebx
    Push(c, c.esi);  // 0011EE06 push esi
    Push(c, c.edi);  // 0011EE07 push edi
    c.edi = c.ecx;  // 0011EE08 mov edi, ecx
    c.eax = R32(c.edi);  // 0011EE0A mov eax, [edi]
    if (c.eax == 0) goto loc_0011EE2B;  // 0011EE0E jz 0x0011EE2B
    c.esi = uint32_t(R16(c.eax + 0x2u));  // 0011EE10 movzx esi, word ptr [eax+0x02]
    if (int32_t(c.esi) == 0) goto loc_0011EE47;  // 0011EE16 jbe 0x0011EE47
    c.ebx = R32(c.esp + 0x1Cu);  // 0011EE18 mov ebx, [esp+0x1C]
    // 0011EE1C lea esp, [esp] (filler)
loc_0011EE20:
    c.eax = R32(c.edi);  // 0011EE20 mov eax, [edi]
    if (c.eax == 0) goto loc_0011EE2F;  // 0011EE24 jz 0x0011EE2F
    c.eax = c.eax + 0x6u;  // 0011EE26 add eax, 0x06
    goto loc_0011EE31;  // 0011EE29 jmp 0x0011EE31
loc_0011EE2B:
    c.esi = 0u;  // 0011EE2B xor esi, esi
    goto loc_0011EE47;  // 0011EE2D jmp 0x0011EE47
loc_0011EE2F:
    c.eax = 0u;  // 0011EE2F xor eax, eax
loc_0011EE31:
    c.eax = uint32_t(int32_t(int8_t(uint32_t(R8(c.eax + c.esi * 1 - 0x1u)))));  // 0011EE31 movsx eax, byte ptr [eax+esi*1-0x01]
    Push(c, c.eax);  // 0011EE36 push eax
    Push(c, c.ebx);  // 0011EE37 push ebx
    CallAt(c, 0x001EF5E0, 0x0011EE3D);  // 0011EE38 call 0x001EF5E0
    c.esp = c.esp + 0x8u;  // 0011EE3D add esp, 0x08
    if (c.eax == 0) goto loc_0011EE47;  // 0011EE42 jz 0x0011EE47
    c.esi = c.esi - 1u;  // 0011EE44 dec esi
    if (c.esi != 0) goto loc_0011EE20;  // 0011EE45 jnz 0x0011EE20
loc_0011EE47:
    Push(c, c.esi);  // 0011EE47 push esi
    Push(c, 0x0u);  // 0011EE48 push 0x00
    c.ecx = c.esp + 0x24u;  // 0011EE4A lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0011EE4E push ecx
    c.ecx = c.edi;  // 0011EE4F mov ecx, edi
    CallAt(c, 0x0011E290, 0x0011EE56);  // 0011EE51 call 0x0011E290
    c.esi = R32(c.esp + 0x1Cu);  // 0011EE56 mov esi, [esp+0x1C]
    ua = c.esi;
    c.eax = R32(c.edi);  // 0011EE5C mov eax, [edi]
    W32(c.esp + 0x14u, 0x0u);  // 0011EE5E mov dword ptr [esp+0x14], 0x00
    W32(c.edi, c.esi);  // 0011EE66 mov [edi], esi
    if (ua != 0) {  // 0011EE68 jz 0x0011EE6E
        W16(c.esi + 0x4u, uint16_t(uint32_t(R16(c.esi + 0x4u)) + 1u));  // 0011EE6A inc word ptr [esi+0x04]
    }
    if (c.eax == 0) goto loc_0011EE86;  // 0011EE70 jz 0x0011EE86
    W16(c.eax + 0x4u, uint16_t(uint32_t(R16(c.eax + 0x4u)) - 1u));  // 0011EE72 dec word ptr [eax+0x04]
    if (int16_t(uint32_t(R16(c.eax + 0x4u))) > int16_t(0x0u)) goto loc_0011EE86;  // 0011EE7B jnle 0x0011EE86
    Push(c, c.eax);  // 0011EE7D push eax
    CallAt(c, 0x002F5E10, 0x0011EE83);  // 0011EE7E call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0011EE83 add esp, 0x04
loc_0011EE86:
    ua = c.esi;
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0011EE88 mov dword ptr [esp+0x14], 0xFFFFFFFF
    if (ua == 0) goto loc_0011EEA6;  // 0011EE90 jz 0x0011EEA6
    W16(c.esi + 0x4u, uint16_t(uint32_t(R16(c.esi + 0x4u)) - 1u));  // 0011EE92 dec word ptr [esi+0x04]
    if (int16_t(uint32_t(R16(c.esi + 0x4u))) > int16_t(0x0u)) goto loc_0011EEA6;  // 0011EE9B jnle 0x0011EEA6
    Push(c, c.esi);  // 0011EE9D push esi
    CallAt(c, 0x002F5E10, 0x0011EEA3);  // 0011EE9E call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0011EEA3 add esp, 0x04
loc_0011EEA6:
    c.ecx = R32(c.esp + 0xCu);  // 0011EEA6 mov ecx, [esp+0x0C]
    c.eax = c.edi;  // 0011EEAA mov eax, edi
    c.edi = Pop(c);  // 0011EEAC pop edi
    c.esi = Pop(c);  // 0011EEAD pop esi
    W32(c.fs_base, c.ecx);  // 0011EEAE mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0011EEB5 pop ebx
    c.esp = c.esp + 0xCu;  // 0011EEB6 add esp, 0x0C
    return Ret(c, 0x4);  // 0011EEB9 ret 0x04
}

// ScriptString_ConcatText (0011EEC0)
// ScriptString_ConcatText (out, a, text): out made a string of a's text followed by the C text; with no text out
// shares a's rep; with a empty out gets a new rep of the text. Returns out
void ScriptString_ConcatText(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0011EEC0 push 0xFFFFFFFF
    Push(c, 0x36AFEDu);  // 0011EEC2 push 0x36AFED
    c.eax = R32(c.fs_base);  // 0011EEC7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0011EECD push eax
    W32(c.fs_base, c.esp);  // 0011EECE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0011EED5 push ecx
    Push(c, c.edi);  // 0011EED6 push edi
    c.edi = R32(c.esp + 0x20u);  // 0011EED7 mov edi, [esp+0x20]
    ua = c.edi;
    W32(c.esp + 0x4u, 0x0u);  // 0011EEDD mov dword ptr [esp+0x04], 0x00
    if (ua == 0) {  // 0011EEE5 jnz 0x0011EF0D
        c.eax = R32(c.esp + 0x18u);  // 0011EEE7 mov eax, [esp+0x18]
        c.ecx = R32(c.esp + 0x1Cu);  // 0011EEEB mov ecx, [esp+0x1C]
        W32(c.eax, c.edi);  // 0011EEEF mov [eax], edi
        c.ecx = R32(c.ecx);  // 0011EEF1 mov ecx, [ecx]
        if (c.ecx != 0) {  // 0011EEF5 jz 0x0011EEFD
            W32(c.eax, c.ecx);  // 0011EEF7 mov [eax], ecx
            W16(c.ecx + 0x4u, uint16_t(uint32_t(R16(c.ecx + 0x4u)) + 1u));  // 0011EEF9 inc word ptr [ecx+0x04]
        }
        c.edi = Pop(c);  // 0011EEFD pop edi
        c.ecx = R32(c.esp + 0x4u);  // 0011EEFE mov ecx, [esp+0x04]
        W32(c.fs_base, c.ecx);  // 0011EF02 mov fs:[0x00000000], ecx
        c.esp = c.esp + 0x10u;  // 0011EF09 add esp, 0x10
        return Ret(c);  // 0011EF0C ret
    }
    c.edx = R32(c.esp + 0x1Cu);  // 0011EF0D mov edx, [esp+0x1C]
    c.edx = R32(c.edx);  // 0011EF11 mov edx, [edx]
    ua = c.edx;
    Push(c, c.esi);  // 0011EF15 push esi
    if (ua != 0) {  // 0011EF16 jz 0x0011EF20
        c.ecx = uint32_t(R16(c.edx + 0x2u));  // 0011EF18 movzx ecx, word ptr [edx+0x02]
        if (c.ecx != 0) goto loc_0011EF3F;  // 0011EF1E jnz 0x0011EF3F
    }
    c.esi = R32(c.esp + 0x1Cu);  // 0011EF20 mov esi, [esp+0x1C]
    Push(c, c.edi);  // 0011EF24 push edi
    c.ecx = c.esi;  // 0011EF25 mov ecx, esi
    CallAt(c, 0x0011EB50, 0x0011EF2C);  // 0011EF27 call 0x0011EB50
    c.eax = c.esi;  // 0011EF2C mov eax, esi
    c.esi = Pop(c);  // 0011EF2E pop esi
    c.edi = Pop(c);  // 0011EF2F pop edi
    c.ecx = R32(c.esp + 0x4u);  // 0011EF30 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0011EF34 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0011EF3B add esp, 0x10
    return Ret(c);  // 0011EF3E ret
loc_0011EF3F:
    Push(c, c.ebx);  // 0011EF3F push ebx
    SetLow8(c.ebx, uint32_t(R8(c.edi)));  // 0011EF40 mov bl, byte ptr [edi]
    c.esi = 0u;  // 0011EF42 xor esi, esi
    ua = (c.ebx & 0xFF);
    c.eax = c.edi;  // 0011EF46 mov eax, edi
    if (ua == 0) goto loc_0011EF59;  // 0011EF48 jz 0x0011EF59
    // 0011EF4A lea ebx, [ebx] (filler)
loc_0011EF50:
    SetLow8(c.ebx, uint32_t(R8(c.eax + 0x1u)));  // 0011EF50 mov bl, byte ptr [eax+0x01]
    c.eax = c.eax + 1u;  // 0011EF53 inc eax
    c.esi = c.esi + 1u;  // 0011EF54 inc esi
    if ((c.ebx & 0xFF) != 0) goto loc_0011EF50;  // 0011EF57 jnz 0x0011EF50
loc_0011EF59:
    c.eax = c.ecx + c.esi * 1 + 0x1u;  // 0011EF59 lea eax, [ecx+esi*1+0x01]
    Push(c, c.eax);  // 0011EF5D push eax
    Push(c, c.ecx);  // 0011EF5E push ecx
    c.edx = c.edx + 0x6u;  // 0011EF5F add edx, 0x06
    Push(c, c.edx);  // 0011EF62 push edx
    CallAt(c, 0x0011DCD0, 0x0011EF68);  // 0011EF63 call 0x0011DCD0
    c.esp = c.esp + 0xCu;  // 0011EF68 add esp, 0x0C
    Push(c, c.esi);  // 0011EF6B push esi
    c.ecx = c.eax;  // 0011EF6C mov ecx, eax
    Push(c, c.edi);  // 0011EF6E push edi
    CallAt(c, 0x0011D580, 0x0011EF74);  // 0011EF6F call 0x0011D580
    ua = c.ecx;
    c.esi = R32(c.esp + 0x20u);  // 0011EF76 mov esi, [esp+0x20]
    W32(c.esi, 0x0u);  // 0011EF7A mov dword ptr [esi], 0x00
    c.ebx = Pop(c);  // 0011EF80 pop ebx
    if (ua != 0) {  // 0011EF81 jz 0x0011EF89
        W32(c.esi, c.ecx);  // 0011EF83 mov [esi], ecx
        W16(c.ecx + 0x4u, uint16_t(uint32_t(R16(c.ecx + 0x4u)) + 1u));  // 0011EF85 inc word ptr [ecx+0x04]
    }
    ua = c.ecx;
    W32(c.esp + 0x8u, 0x1u);  // 0011EF8B mov dword ptr [esp+0x08], 0x01
    if (ua == 0) goto loc_0011EFA9;  // 0011EF93 jz 0x0011EFA9
    W16(c.ecx + 0x4u, uint16_t(uint32_t(R16(c.ecx + 0x4u)) - 1u));  // 0011EF95 dec word ptr [ecx+0x04]
    if (int16_t(uint32_t(R16(c.ecx + 0x4u))) > int16_t(0x0u)) goto loc_0011EFA9;  // 0011EF9E jnle 0x0011EFA9
    Push(c, c.ecx);  // 0011EFA0 push ecx
    CallAt(c, 0x002F5E10, 0x0011EFA6);  // 0011EFA1 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0011EFA6 add esp, 0x04
loc_0011EFA9:
    c.ecx = R32(c.esp + 0xCu);  // 0011EFA9 mov ecx, [esp+0x0C]
    c.eax = c.esi;  // 0011EFAD mov eax, esi
    c.esi = Pop(c);  // 0011EFAF pop esi
    c.edi = Pop(c);  // 0011EFB0 pop edi
    W32(c.fs_base, c.ecx);  // 0011EFB1 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0011EFB8 add esp, 0x10
    return Ret(c);  // 0011EFBB ret
}

// KeyTable_FromList (0011F060)
// KeyTable_FromList (pairs, count): a new table, each name of the list made a key by the script engine and its value
// set through the key's converter when the engine names one. Returns the table
void KeyTable_FromList(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 0011F060 sub esp, 0x0C
    Push(c, c.edi);  // 0011F063 push edi
    Push(c, 0x4u);  // 0011F064 push 0x04
    Push(c, 0xCu);  // 0011F066 push 0x0C
    CallAt(c, 0x002FB3D0, 0x0011F06D);  // 0011F068 call 0x002FB3D0
    c.edi = 0u;  // 0011F06D xor edi, edi
    c.esp = c.esp + 0x8u;  // 0011F06F add esp, 0x08
    if (c.eax != c.edi) {  // 0011F074 jz 0x0011F084
        W32(c.eax, c.edi);  // 0011F076 mov [eax], edi
        W32(c.eax + 0x4u, c.edi);  // 0011F078 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.edi);  // 0011F07B mov [eax+0x08], edi
        W32(c.esp + 0x4u, c.eax);  // 0011F07E mov [esp+0x04], eax
        goto loc_0011F088;  // 0011F082 jmp 0x0011F088
    }
    W32(c.esp + 0x4u, c.edi);  // 0011F084 mov [esp+0x04], edi
loc_0011F088:
    if (int32_t(R32(c.esp + 0x18u)) <= int32_t(c.edi)) goto loc_0011F0EB;  // 0011F08C jle 0x0011F0EB
    Push(c, c.ebx);  // 0011F08E push ebx
    Push(c, c.ebp);  // 0011F08F push ebp
    c.ebp = R32(c.esp + 0x1Cu);  // 0011F090 mov ebp, [esp+0x1C]
    Push(c, c.esi);  // 0011F094 push esi
loc_0011F095:
    c.eax = R32(c.ebp + c.edi * 8);  // 0011F095 mov eax, [ebp+edi*8]
    c.ebx = R32(c.ebp + c.edi * 8 + 0x4u);  // 0011F099 mov ebx, [ebp+edi*8+0x04]
    Push(c, c.eax);  // 0011F09D push eax
    CallAt(c, R32(0x9229E4u), 0x0011F0A4);  // 0011F09E call [0x009229E4]
    c.esi = c.eax;  // 0011F0A4 mov esi, eax
    c.eax = 0u;  // 0011F0A6 xor eax, eax
    c.ecx = c.esp + 0x1Cu;  // 0011F0A8 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0011F0AC push ecx
    Push(c, c.eax);  // 0011F0AD push eax
    Push(c, c.eax);  // 0011F0AE push eax
    c.edx = c.esp + 0x24u;  // 0011F0AF lea edx, [esp+0x24]
    Push(c, c.edx);  // 0011F0B3 push edx
    Push(c, c.esi);  // 0011F0B4 push esi
    W32(c.esp + 0x2Cu, c.eax);  // 0011F0B5 mov [esp+0x2C], eax
    W32(c.esp + 0x30u, c.eax);  // 0011F0B9 mov [esp+0x30], eax
    CallAt(c, R32(0x922E70u), 0x0011F0C3);  // 0011F0BD call [0x00922E70]
    c.eax = R32(c.esp + 0x2Cu);  // 0011F0C3 mov eax, [esp+0x2C]
    c.esp = c.esp + 0x18u;  // 0011F0C7 add esp, 0x18
    if (c.eax != 0) {  // 0011F0CC jz 0x0011F0DF
        Push(c, c.ebx);  // 0011F0CE push ebx
        CallAt(c, c.eax, 0x0011F0D1);  // 0011F0CF call eax
        c.ecx = R32(c.esp + 0x14u);  // 0011F0D1 mov ecx, [esp+0x14]
        c.esp = c.esp + 0x4u;  // 0011F0D5 add esp, 0x04
        Push(c, c.eax);  // 0011F0D8 push eax
        Push(c, c.esi);  // 0011F0D9 push esi
        CallAt(c, 0x0011EA10, 0x0011F0DF);  // 0011F0DA call 0x0011EA10
    }
    c.eax = R32(c.esp + 0x24u);  // 0011F0DF mov eax, [esp+0x24]
    c.edi = c.edi + 1u;  // 0011F0E3 inc edi
    if (int32_t(c.edi) < int32_t(c.eax)) goto loc_0011F095;  // 0011F0E6 jl 0x0011F095
    c.esi = Pop(c);  // 0011F0E8 pop esi
    c.ebp = Pop(c);  // 0011F0E9 pop ebp
    c.ebx = Pop(c);  // 0011F0EA pop ebx
loc_0011F0EB:
    c.eax = R32(c.esp + 0x4u);  // 0011F0EB mov eax, [esp+0x04]
    c.edi = Pop(c);  // 0011F0EF pop edi
    c.esp = c.esp + 0xCu;  // 0011F0F0 add esp, 0x0C
    return Ret(c);  // 0011F0F3 ret
}

// Scr_AllocPtrArray (0011F660)
// count pointers of script memory (4-aligned), each zeroed
void Scr_AllocPtrArray(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0011F660 push esi
    c.esi = R32(c.esp + 0x8u);  // 0011F661 mov esi, [esp+0x08]
    c.esi = c.esi << 2u;  // 0011F665 shl esi, 0x02
    Push(c, 0x4u);  // 0011F668 push 0x04
    Push(c, c.esi);  // 0011F66A push esi
    CallAt(c, 0x002FB3D0, 0x0011F670);  // 0011F66B call 0x002FB3D0
    c.edx = c.esi + c.eax * 1;  // 0011F670 lea edx, [esi+eax*1]
    c.esp = c.esp + 0x8u;  // 0011F673 add esp, 0x08
    ua = c.eax; ub = c.edx;
    c.ecx = c.eax;  // 0011F678 mov ecx, eax
    c.esi = Pop(c);  // 0011F67A pop esi
    if (ua == ub) goto loc_0011F691;  // 0011F67B jz 0x0011F691
    // 0011F67D lea ecx, [ecx] (filler)
loc_0011F680:
    if (c.ecx != 0) {  // 0011F682 jz 0x0011F68A
        W32(c.ecx, 0x0u);  // 0011F684 mov dword ptr [ecx], 0x00
    }
    c.ecx = c.ecx + 0x4u;  // 0011F68A add ecx, 0x04
    if (c.ecx != c.edx) goto loc_0011F680;  // 0011F68F jnz 0x0011F680
loc_0011F691:
    return Ret(c, 0x8);  // 0011F691 ret 0x08
}

// HashMap_Insert_3 (0017E8D0): HashMap_Insert of one value type (resize 0x0017DDD0, size check 0x0017D8D0, node 0x0017CD90)
void HashMap_Insert_3(X86Context& c) {
    uint32_t fa = 0, fb = 0;
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 0017E8D0 push ecx
    Push(c, c.ebx);  // 0017E8D1 push ebx
    Push(c, c.ebp);  // 0017E8D2 push ebp
    Push(c, c.esi);  // 0017E8D3 push esi
    c.esi = c.ecx;  // 0017E8D4 mov esi, ecx
    c.eax = R32(c.esi + 0xCu);  // 0017E8D6 mov eax, [esi+0x0C]
    Push(c, c.edi);  // 0017E8D9 push edi
    c.edi = R32(c.esi + 0x24u);  // 0017E8DA mov edi, [esi+0x24]
    c.eax = c.eax >> 2u;  // 0017E8DD shr eax, 0x02
    if (c.edi > c.eax) goto loc_0017EA39;  // 0017E8E2 jnbe 0x0017EA39
    c.edx = R32(c.esi + 0x14u);  // 0017E8E8 mov edx, [esi+0x14]
    ua = c.edx;
    c.ecx = c.esi + 0x10u;  // 0017E8ED lea ecx, [esi+0x10]
    if (ua == 0) {  // 0017E8F0 jnz 0x0017E8F6
        c.eax = 0u;  // 0017E8F2 xor eax, eax
        goto loc_0017E8FE;  // 0017E8F4 jmp 0x0017E8FE
    }
    c.eax = R32(c.ecx + 0x8u);  // 0017E8F6 mov eax, [ecx+0x08]
    c.eax = c.eax - c.edx;  // 0017E8F9 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0017E8FB sar eax, 0x02
loc_0017E8FE:
    c.eax = c.eax - 1u;  // 0017E8FE dec eax
    if (c.eax > c.edi) goto loc_0017E92C;  // 0017E901 jnbe 0x0017E92C
    c.edx = R32(c.ecx + 0x4u);  // 0017E903 mov edx, [ecx+0x04]
    if (c.edx == 0) {  // 0017E908 jnz 0x0017E90E
        c.eax = 0u;  // 0017E90A xor eax, eax
        goto loc_0017E916;  // 0017E90C jmp 0x0017E916
    }
    c.eax = R32(c.ecx + 0x8u);  // 0017E90E mov eax, [ecx+0x08]
    c.eax = c.eax - c.edx;  // 0017E911 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0017E913 sar eax, 0x02
loc_0017E916:
    c.edx = R32(c.esi + 0x8u);  // 0017E916 mov edx, [esi+0x08]
    c.eax = c.eax + c.eax * 1 - 0x3u;  // 0017E919 lea eax, [eax+eax*1-0x03]
    W32(c.esi + 0x20u, c.eax);  // 0017E91D mov [esi+0x20], eax
    Push(c, c.edx);  // 0017E920 push edx
    c.eax = c.eax + 0x2u;  // 0017E921 add eax, 0x02
    Push(c, c.eax);  // 0017E924 push eax
    CallAt(c, 0x0017DDD0, 0x0017E92A);  // 0017E925 call 0x0017DDD0
    goto loc_0017E93A;  // 0017E92A jmp 0x0017E93A
loc_0017E92C:
    c.eax = R32(c.esi + 0x20u);  // 0017E92C mov eax, [esi+0x20]
    if (c.eax >= c.edi) goto loc_0017E93A;  // 0017E931 jnb 0x0017E93A
    c.ecx = c.eax + c.eax * 1 + 0x1u;  // 0017E933 lea ecx, [eax+eax*1+0x01]
    W32(c.esi + 0x20u, c.ecx);  // 0017E937 mov [esi+0x20], ecx
loc_0017E93A:
    c.eax = R32(c.esi + 0x20u);  // 0017E93A mov eax, [esi+0x20]
    c.edx = R32(c.esi + 0x24u);  // 0017E93D mov edx, [esi+0x24]
    c.ecx = R32(c.esi + 0x14u);  // 0017E940 mov ecx, [esi+0x14]
    c.eax = c.eax >> 1u;  // 0017E943 shr eax, 0x01
    c.edx = c.edx - c.eax;  // 0017E945 sub edx, eax
    c.edx = c.edx - 1u;  // 0017E947 dec edx
    c.ebx = c.edx * 4;  // 0017E948 lea ebx, [edx*4]
    c.edi = R32(c.ebx + c.ecx * 1);  // 0017E94F mov edi, [ebx+ecx*1]
    c.eax = c.ebx + c.ecx * 1;  // 0017E952 lea eax, [ebx+ecx*1]
    ua = c.edi; ub = R32(c.eax + 0x4u);
    W32(c.esp + 0x10u, c.edx);  // 0017E958 mov [esp+0x10], edx
    if (ua == ub) goto loc_0017EA36;  // 0017E95C jz 0x0017EA36
loc_0017E962:
    c.eax = R32(c.edi + 0x8u);  // 0017E962 mov eax, [edi+0x08]
    c.ebp = R32(c.esi + 0x20u);  // 0017E965 mov ebp, [esi+0x20]
    c.eax = c.eax ^ 0xDEADBEEFu;  // 0017E968 xor eax, 0xDEADBEEF
    c.eax = c.eax & c.ebp;  // 0017E96D and eax, ebp
    if (c.eax == c.edx) {  // 0017E971 jnz 0x0017E97A
        c.edi = R32(c.edi);  // 0017E973 mov edi, [edi]
        goto loc_0017EA1C;  // 0017E975 jmp 0x0017EA1C
    }
    c.ebp = R32(c.edi);  // 0017E97A mov ebp, [edi]
    if (c.ebp == R32(c.esi + 0x8u)) goto loc_0017E9F2;  // 0017E97F jz 0x0017E9F2
    c.ecx = R32(c.esi + 0x14u);  // 0017E981 mov ecx, [esi+0x14]
    c.ecx = c.ecx + c.ebx;  // 0017E984 add ecx, ebx
    ua = c.edi; ub = R32(c.ecx);
    c.eax = c.edx;  // 0017E988 mov eax, edx
    if (ua != ub) goto loc_0017E9AA;  // 0017E98A jnz 0x0017E9AA
    // 0017E98C lea esp, [esp] (filler)
loc_0017E990:
    ua = c.eax;
    c.ecx = R32(c.esi + 0x14u);  // 0017E992 mov ecx, [esi+0x14]
    c.ecx = c.ecx + c.eax * 4;  // 0017E995 lea ecx, [ecx+eax*4]
    W32(c.ecx, c.ebp);  // 0017E998 mov [ecx], ebp
    if (ua == 0) goto loc_0017E9AA;  // 0017E99A jz 0x0017E9AA
    c.ecx = R32(c.esi + 0x14u);  // 0017E99C mov ecx, [esi+0x14]
    c.eax = c.eax - 1u;  // 0017E99F dec eax
    c.ebx = R32(c.ecx + c.eax * 4);  // 0017E9A0 mov ebx, [ecx+eax*4]
    ua = c.edi; ub = c.ebx;
    c.ecx = c.ecx + c.eax * 4;  // 0017E9A5 lea ecx, [ecx+eax*4]
    if (ua == ub) goto loc_0017E990;  // 0017E9A8 jz 0x0017E990
loc_0017E9AA:
    c.ebx = R32(c.esi + 0x8u);  // 0017E9AA mov ebx, [esi+0x08]
    c.ecx = c.esi + 0x4u;  // 0017E9AD lea ecx, [esi+0x04]
    if (c.ecx != c.ecx) {  // 0017E9B2 jz 0x0017E9BF
        Push(c, 0x0u);  // 0017E9B4 push 0x00
        CallAt(c, 0x0017D8D0, 0x0017E9BB);  // 0017E9B6 call 0x0017D8D0
        c.edx = R32(c.esp + 0x10u);  // 0017E9BB mov edx, [esp+0x10]
    }
    c.eax = R32(c.edi + 0x4u);  // 0017E9BF mov eax, [edi+0x04]
    W32(c.eax, c.ebp);  // 0017E9C2 mov [eax], ebp
    c.ecx = R32(c.ebp + 0x4u);  // 0017E9C4 mov ecx, [ebp+0x04]
    W32(c.ecx, c.ebx);  // 0017E9C7 mov [ecx], ebx
    c.eax = R32(c.ebx + 0x4u);  // 0017E9C9 mov eax, [ebx+0x04]
    W32(c.eax, c.edi);  // 0017E9CC mov [eax], edi
    c.eax = R32(c.ebx + 0x4u);  // 0017E9CE mov eax, [ebx+0x04]
    c.ecx = R32(c.ebp + 0x4u);  // 0017E9D1 mov ecx, [ebp+0x04]
    W32(c.ebx + 0x4u, c.ecx);  // 0017E9D4 mov [ebx+0x04], ecx
    c.ecx = R32(c.edi + 0x4u);  // 0017E9D7 mov ecx, [edi+0x04]
    W32(c.ebp + 0x4u, c.ecx);  // 0017E9DA mov [ebp+0x04], ecx
    W32(c.edi + 0x4u, c.eax);  // 0017E9DD mov [edi+0x04], eax
    c.ecx = R32(c.esi + 0x24u);  // 0017E9E0 mov ecx, [esi+0x24]
    c.ebx = R32(c.esi + 0x14u);  // 0017E9E3 mov ebx, [esi+0x14]
    c.eax = R32(c.esi + 0x8u);  // 0017E9E6 mov eax, [esi+0x08]
    c.edi = R32(c.eax + 0x4u);  // 0017E9E9 mov edi, [eax+0x04]
    c.ecx = c.ebx + c.ecx * 4 + 0x4u;  // 0017E9EC lea ecx, [ebx+ecx*4+0x04]
    W32(c.ecx, c.eax);  // 0017E9F0 mov [ecx], eax
loc_0017E9F2:
    c.eax = R32(c.esi + 0x24u);  // 0017E9F2 mov eax, [esi+0x24]
    if (c.edx >= c.eax) goto loc_0017EA15;  // 0017E9F7 jnb 0x0017EA15
    // 0017E9F9 lea esp, [esp] (filler)
loc_0017EA00:
    c.ecx = R32(c.esi + 0x14u);  // 0017EA00 mov ecx, [esi+0x14]
    c.ebx = R32(c.ecx + c.eax * 4);  // 0017EA03 mov ebx, [ecx+eax*4]
    ua = c.ebx; ub = R32(c.esi + 0x8u);
    c.ecx = c.ecx + c.eax * 4;  // 0017EA09 lea ecx, [ecx+eax*4]
    if (ua != ub) goto loc_0017EA15;  // 0017EA0C jnz 0x0017EA15
    c.eax = c.eax - 1u;  // 0017EA0E dec eax
    ua = c.edx; ub = c.eax;
    W32(c.ecx, c.edi);  // 0017EA11 mov [ecx], edi
    if (ua < ub) goto loc_0017EA00;  // 0017EA13 jb 0x0017EA00
loc_0017EA15:
    if (c.ebp == R32(c.esi + 0x8u)) goto loc_0017EA36;  // 0017EA18 jz 0x0017EA36
    c.edi = c.ebp;  // 0017EA1A mov edi, ebp
loc_0017EA1C:
    c.eax = R32(c.esi + 0x14u);  // 0017EA1C mov eax, [esi+0x14]
    c.ebx = c.edx * 4;  // 0017EA1F lea ebx, [edx*4]
    c.ecx = R32(c.ebx + c.eax * 1 + 0x4u);  // 0017EA26 mov ecx, [ebx+eax*1+0x04]
    ua = c.edi; ub = c.ecx;
    c.eax = c.ebx + c.eax * 1 + 0x4u;  // 0017EA2C lea eax, [ebx+eax*1+0x04]
    if (ua != ub) goto loc_0017E962;  // 0017EA30 jnz 0x0017E962
loc_0017EA36:
    W32(c.esi + 0x24u, R32(c.esi + 0x24u) + 1u);  // 0017EA36 inc [esi+0x24]
loc_0017EA39:
    c.ebp = R32(c.esp + 0x1Cu);  // 0017EA39 mov ebp, [esp+0x1C]
    c.edx = R32(c.ebp);  // 0017EA3D mov edx, [ebp]
    c.ecx = R32(c.esi + 0x20u);  // 0017EA40 mov ecx, [esi+0x20]
    c.edi = R32(c.esi + 0x24u);  // 0017EA43 mov edi, [esi+0x24]
    c.eax = c.edx;  // 0017EA46 mov eax, edx
    c.eax = c.eax ^ 0xDEADBEEFu;  // 0017EA48 xor eax, 0xDEADBEEF
    c.eax = c.eax & c.ecx;  // 0017EA4D and eax, ecx
    if (c.edi <= c.eax) {  // 0017EA51 jnbe 0x0017EA5C
        c.ecx = c.ecx >> 1u;  // 0017EA53 shr ecx, 0x01
        c.edi = c.edi | 0xFFFFFFFFu;  // 0017EA55 or edi, 0xFFFFFFFF
        c.edi = c.edi - c.ecx;  // 0017EA58 sub edi, ecx
        c.eax = c.eax + c.edi;  // 0017EA5A add eax, edi
    }
    c.ecx = R32(c.esi + 0x14u);  // 0017EA5C mov ecx, [esi+0x14]
    c.ebx = c.eax * 4;  // 0017EA5F lea ebx, [eax*4]
    c.edi = R32(c.ecx + c.ebx * 1 + 0x4u);  // 0017EA66 mov edi, [ecx+ebx*1+0x04]
    W32(c.esp + 0x1Cu, c.eax);  // 0017EA6A mov [esp+0x1C], eax
    c.eax = c.ecx + c.ebx * 1;  // 0017EA6E lea eax, [ecx+ebx*1]
    if (c.edi == R32(c.eax)) goto loc_0017EA89;  // 0017EA73 jz 0x0017EA89
loc_0017EA75:
    c.edi = R32(c.edi + 0x4u);  // 0017EA75 mov edi, [edi+0x04]
    fa = R32(c.edi + 0x8u); fb = c.edx;  // 0017EA78 cmp [edi+0x08], edx
    if (R32(c.edi + 0x8u) <= c.edx) goto loc_0017EAF9;  // 0017EA7B jbe 0x0017EAF9
    c.eax = R32(c.esi + 0x14u);  // 0017EA7D mov eax, [esi+0x14]
    c.ecx = R32(c.eax + c.ebx * 1);  // 0017EA80 mov ecx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 0017EA83 add eax, ebx
    if (c.edi != c.ecx) goto loc_0017EA75;  // 0017EA87 jnz 0x0017EA75
loc_0017EA89:
    c.edx = R32(c.edi + 0x4u);  // 0017EA89 mov edx, [edi+0x04]
    Push(c, c.ebp);  // 0017EA8C push ebp
    Push(c, c.edx);  // 0017EA8D push edx
    c.ecx = c.esi + 0x4u;  // 0017EA8E lea ecx, [esi+0x04]
    Push(c, c.edi);  // 0017EA91 push edi
    CallAt(c, 0x0017CD90, 0x0017EA97);  // 0017EA92 call 0x0017CD90
    Push(c, 0x1u);  // 0017EA97 push 0x01
    c.ecx = c.esi + 0x4u;  // 0017EA99 lea ecx, [esi+0x04]
    c.ebp = c.eax;  // 0017EA9C mov ebp, eax
    CallAt(c, 0x0017D8D0, 0x0017EAA3);  // 0017EA9E call 0x0017D8D0
    W32(c.edi + 0x4u, c.ebp);  // 0017EAA3 mov [edi+0x04], ebp
    c.eax = R32(c.ebp + 0x4u);  // 0017EAA6 mov eax, [ebp+0x04]
    W32(c.eax, c.ebp);  // 0017EAA9 mov [eax], ebp
    c.eax = R32(c.esi + 0x14u);  // 0017EAAB mov eax, [esi+0x14]
    c.edx = R32(c.eax + c.ebx * 1);  // 0017EAAE mov edx, [eax+ebx*1]
    c.ecx = R32(c.edi + 0x4u);  // 0017EAB1 mov ecx, [edi+0x04]
    c.eax = c.eax + c.ebx;  // 0017EAB4 add eax, ebx
    if (c.edi != c.edx) goto loc_0017EAE7;  // 0017EAB8 jnz 0x0017EAE7
    // 0017EABA lea ebx, [ebx] (filler)
loc_0017EAC0:
    c.eax = R32(c.esi + 0x14u);  // 0017EAC0 mov eax, [esi+0x14]
    c.eax = c.eax + c.ebx;  // 0017EAC3 add eax, ebx
    W32(c.eax, c.ecx);  // 0017EAC5 mov [eax], ecx
    c.eax = R32(c.esp + 0x1Cu);  // 0017EAC7 mov eax, [esp+0x1C]
    if (c.eax == 0) goto loc_0017EAE7;  // 0017EACD jz 0x0017EAE7
    c.eax = c.eax - 1u;  // 0017EACF dec eax
    W32(c.esp + 0x1Cu, c.eax);  // 0017EAD0 mov [esp+0x1C], eax
    c.ebx = c.eax * 4;  // 0017EAD4 lea ebx, [eax*4]
    c.eax = R32(c.esi + 0x14u);  // 0017EADB mov eax, [esi+0x14]
    c.edx = R32(c.eax + c.ebx * 1);  // 0017EADE mov edx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 0017EAE1 add eax, ebx
    if (c.edi == c.edx) goto loc_0017EAC0;  // 0017EAE5 jz 0x0017EAC0
loc_0017EAE7:
    c.eax = R32(c.esp + 0x18u);  // 0017EAE7 mov eax, [esp+0x18]
    c.edi = Pop(c);  // 0017EAEB pop edi
    c.esi = Pop(c);  // 0017EAEC pop esi
    c.ebp = Pop(c);  // 0017EAED pop ebp
    W32(c.eax, c.ecx);  // 0017EAEE mov [eax], ecx
    W8(c.eax + 0x4u, uint8_t(0x1u));  // 0017EAF0 mov byte ptr [eax+0x04], 0x01
    c.ebx = Pop(c);  // 0017EAF4 pop ebx
    c.ecx = Pop(c);  // 0017EAF5 pop ecx
    return Ret(c, 0x8);  // 0017EAF6 ret 0x08
loc_0017EAF9:
    if (fa >= fb) goto loc_0017EAFF;  // 0017EAF9 jnb 0x0017EAFF
    c.edi = R32(c.edi);  // 0017EAFB mov edi, [edi]
    goto loc_0017EA89;  // 0017EAFD jmp 0x0017EA89
loc_0017EAFF:
    c.eax = R32(c.esp + 0x18u);  // 0017EAFF mov eax, [esp+0x18]
    W32(c.eax, c.edi);  // 0017EB03 mov [eax], edi
    c.edi = Pop(c);  // 0017EB05 pop edi
    c.esi = Pop(c);  // 0017EB06 pop esi
    c.ebp = Pop(c);  // 0017EB07 pop ebp
    W8(c.eax + 0x4u, uint8_t(0x0u));  // 0017EB08 mov byte ptr [eax+0x04], 0x00
    c.ebx = Pop(c);  // 0017EB0C pop ebx
    c.ecx = Pop(c);  // 0017EB0D pop ecx
    return Ret(c, 0x8);  // 0017EB0E ret 0x08
}

// HashMap_Insert_4 (0017FA30): HashMap_Insert of one value type (resize 0x0017E370, size check 0x0017D5E0, node 0x0017F320)
void HashMap_Insert_4(X86Context& c) {
    uint32_t fa = 0, fb = 0;
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 0017FA30 push ecx
    Push(c, c.ebx);  // 0017FA31 push ebx
    Push(c, c.ebp);  // 0017FA32 push ebp
    Push(c, c.esi);  // 0017FA33 push esi
    c.esi = c.ecx;  // 0017FA34 mov esi, ecx
    c.eax = R32(c.esi + 0xCu);  // 0017FA36 mov eax, [esi+0x0C]
    Push(c, c.edi);  // 0017FA39 push edi
    c.edi = R32(c.esi + 0x24u);  // 0017FA3A mov edi, [esi+0x24]
    c.eax = c.eax >> 2u;  // 0017FA3D shr eax, 0x02
    if (c.edi > c.eax) goto loc_0017FB99;  // 0017FA42 jnbe 0x0017FB99
    c.edx = R32(c.esi + 0x14u);  // 0017FA48 mov edx, [esi+0x14]
    ua = c.edx;
    c.ecx = c.esi + 0x10u;  // 0017FA4D lea ecx, [esi+0x10]
    if (ua == 0) {  // 0017FA50 jnz 0x0017FA56
        c.eax = 0u;  // 0017FA52 xor eax, eax
        goto loc_0017FA5E;  // 0017FA54 jmp 0x0017FA5E
    }
    c.eax = R32(c.ecx + 0x8u);  // 0017FA56 mov eax, [ecx+0x08]
    c.eax = c.eax - c.edx;  // 0017FA59 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0017FA5B sar eax, 0x02
loc_0017FA5E:
    c.eax = c.eax - 1u;  // 0017FA5E dec eax
    if (c.eax > c.edi) goto loc_0017FA8C;  // 0017FA61 jnbe 0x0017FA8C
    c.edx = R32(c.ecx + 0x4u);  // 0017FA63 mov edx, [ecx+0x04]
    if (c.edx == 0) {  // 0017FA68 jnz 0x0017FA6E
        c.eax = 0u;  // 0017FA6A xor eax, eax
        goto loc_0017FA76;  // 0017FA6C jmp 0x0017FA76
    }
    c.eax = R32(c.ecx + 0x8u);  // 0017FA6E mov eax, [ecx+0x08]
    c.eax = c.eax - c.edx;  // 0017FA71 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0017FA73 sar eax, 0x02
loc_0017FA76:
    c.edx = R32(c.esi + 0x8u);  // 0017FA76 mov edx, [esi+0x08]
    c.eax = c.eax + c.eax * 1 - 0x3u;  // 0017FA79 lea eax, [eax+eax*1-0x03]
    W32(c.esi + 0x20u, c.eax);  // 0017FA7D mov [esi+0x20], eax
    Push(c, c.edx);  // 0017FA80 push edx
    c.eax = c.eax + 0x2u;  // 0017FA81 add eax, 0x02
    Push(c, c.eax);  // 0017FA84 push eax
    CallAt(c, 0x0017E370, 0x0017FA8A);  // 0017FA85 call 0x0017E370
    goto loc_0017FA9A;  // 0017FA8A jmp 0x0017FA9A
loc_0017FA8C:
    c.eax = R32(c.esi + 0x20u);  // 0017FA8C mov eax, [esi+0x20]
    if (c.eax >= c.edi) goto loc_0017FA9A;  // 0017FA91 jnb 0x0017FA9A
    c.ecx = c.eax + c.eax * 1 + 0x1u;  // 0017FA93 lea ecx, [eax+eax*1+0x01]
    W32(c.esi + 0x20u, c.ecx);  // 0017FA97 mov [esi+0x20], ecx
loc_0017FA9A:
    c.eax = R32(c.esi + 0x20u);  // 0017FA9A mov eax, [esi+0x20]
    c.edx = R32(c.esi + 0x24u);  // 0017FA9D mov edx, [esi+0x24]
    c.ecx = R32(c.esi + 0x14u);  // 0017FAA0 mov ecx, [esi+0x14]
    c.eax = c.eax >> 1u;  // 0017FAA3 shr eax, 0x01
    c.edx = c.edx - c.eax;  // 0017FAA5 sub edx, eax
    c.edx = c.edx - 1u;  // 0017FAA7 dec edx
    c.ebx = c.edx * 4;  // 0017FAA8 lea ebx, [edx*4]
    c.edi = R32(c.ebx + c.ecx * 1);  // 0017FAAF mov edi, [ebx+ecx*1]
    c.eax = c.ebx + c.ecx * 1;  // 0017FAB2 lea eax, [ebx+ecx*1]
    ua = c.edi; ub = R32(c.eax + 0x4u);
    W32(c.esp + 0x10u, c.edx);  // 0017FAB8 mov [esp+0x10], edx
    if (ua == ub) goto loc_0017FB96;  // 0017FABC jz 0x0017FB96
loc_0017FAC2:
    c.eax = R32(c.edi + 0x8u);  // 0017FAC2 mov eax, [edi+0x08]
    c.ebp = R32(c.esi + 0x20u);  // 0017FAC5 mov ebp, [esi+0x20]
    c.eax = c.eax ^ 0xDEADBEEFu;  // 0017FAC8 xor eax, 0xDEADBEEF
    c.eax = c.eax & c.ebp;  // 0017FACD and eax, ebp
    if (c.eax == c.edx) {  // 0017FAD1 jnz 0x0017FADA
        c.edi = R32(c.edi);  // 0017FAD3 mov edi, [edi]
        goto loc_0017FB7C;  // 0017FAD5 jmp 0x0017FB7C
    }
    c.ebp = R32(c.edi);  // 0017FADA mov ebp, [edi]
    if (c.ebp == R32(c.esi + 0x8u)) goto loc_0017FB52;  // 0017FADF jz 0x0017FB52
    c.ecx = R32(c.esi + 0x14u);  // 0017FAE1 mov ecx, [esi+0x14]
    c.ecx = c.ecx + c.ebx;  // 0017FAE4 add ecx, ebx
    ua = c.edi; ub = R32(c.ecx);
    c.eax = c.edx;  // 0017FAE8 mov eax, edx
    if (ua != ub) goto loc_0017FB0A;  // 0017FAEA jnz 0x0017FB0A
    // 0017FAEC lea esp, [esp] (filler)
loc_0017FAF0:
    ua = c.eax;
    c.ecx = R32(c.esi + 0x14u);  // 0017FAF2 mov ecx, [esi+0x14]
    c.ecx = c.ecx + c.eax * 4;  // 0017FAF5 lea ecx, [ecx+eax*4]
    W32(c.ecx, c.ebp);  // 0017FAF8 mov [ecx], ebp
    if (ua == 0) goto loc_0017FB0A;  // 0017FAFA jz 0x0017FB0A
    c.ecx = R32(c.esi + 0x14u);  // 0017FAFC mov ecx, [esi+0x14]
    c.eax = c.eax - 1u;  // 0017FAFF dec eax
    c.ebx = R32(c.ecx + c.eax * 4);  // 0017FB00 mov ebx, [ecx+eax*4]
    ua = c.edi; ub = c.ebx;
    c.ecx = c.ecx + c.eax * 4;  // 0017FB05 lea ecx, [ecx+eax*4]
    if (ua == ub) goto loc_0017FAF0;  // 0017FB08 jz 0x0017FAF0
loc_0017FB0A:
    c.ebx = R32(c.esi + 0x8u);  // 0017FB0A mov ebx, [esi+0x08]
    c.ecx = c.esi + 0x4u;  // 0017FB0D lea ecx, [esi+0x04]
    if (c.ecx != c.ecx) {  // 0017FB12 jz 0x0017FB1F
        Push(c, 0x0u);  // 0017FB14 push 0x00
        CallAt(c, 0x0017D5E0, 0x0017FB1B);  // 0017FB16 call 0x0017D5E0
        c.edx = R32(c.esp + 0x10u);  // 0017FB1B mov edx, [esp+0x10]
    }
    c.eax = R32(c.edi + 0x4u);  // 0017FB1F mov eax, [edi+0x04]
    W32(c.eax, c.ebp);  // 0017FB22 mov [eax], ebp
    c.ecx = R32(c.ebp + 0x4u);  // 0017FB24 mov ecx, [ebp+0x04]
    W32(c.ecx, c.ebx);  // 0017FB27 mov [ecx], ebx
    c.eax = R32(c.ebx + 0x4u);  // 0017FB29 mov eax, [ebx+0x04]
    W32(c.eax, c.edi);  // 0017FB2C mov [eax], edi
    c.eax = R32(c.ebx + 0x4u);  // 0017FB2E mov eax, [ebx+0x04]
    c.ecx = R32(c.ebp + 0x4u);  // 0017FB31 mov ecx, [ebp+0x04]
    W32(c.ebx + 0x4u, c.ecx);  // 0017FB34 mov [ebx+0x04], ecx
    c.ecx = R32(c.edi + 0x4u);  // 0017FB37 mov ecx, [edi+0x04]
    W32(c.ebp + 0x4u, c.ecx);  // 0017FB3A mov [ebp+0x04], ecx
    W32(c.edi + 0x4u, c.eax);  // 0017FB3D mov [edi+0x04], eax
    c.ecx = R32(c.esi + 0x24u);  // 0017FB40 mov ecx, [esi+0x24]
    c.ebx = R32(c.esi + 0x14u);  // 0017FB43 mov ebx, [esi+0x14]
    c.eax = R32(c.esi + 0x8u);  // 0017FB46 mov eax, [esi+0x08]
    c.edi = R32(c.eax + 0x4u);  // 0017FB49 mov edi, [eax+0x04]
    c.ecx = c.ebx + c.ecx * 4 + 0x4u;  // 0017FB4C lea ecx, [ebx+ecx*4+0x04]
    W32(c.ecx, c.eax);  // 0017FB50 mov [ecx], eax
loc_0017FB52:
    c.eax = R32(c.esi + 0x24u);  // 0017FB52 mov eax, [esi+0x24]
    if (c.edx >= c.eax) goto loc_0017FB75;  // 0017FB57 jnb 0x0017FB75
    // 0017FB59 lea esp, [esp] (filler)
loc_0017FB60:
    c.ecx = R32(c.esi + 0x14u);  // 0017FB60 mov ecx, [esi+0x14]
    c.ebx = R32(c.ecx + c.eax * 4);  // 0017FB63 mov ebx, [ecx+eax*4]
    ua = c.ebx; ub = R32(c.esi + 0x8u);
    c.ecx = c.ecx + c.eax * 4;  // 0017FB69 lea ecx, [ecx+eax*4]
    if (ua != ub) goto loc_0017FB75;  // 0017FB6C jnz 0x0017FB75
    c.eax = c.eax - 1u;  // 0017FB6E dec eax
    ua = c.edx; ub = c.eax;
    W32(c.ecx, c.edi);  // 0017FB71 mov [ecx], edi
    if (ua < ub) goto loc_0017FB60;  // 0017FB73 jb 0x0017FB60
loc_0017FB75:
    if (c.ebp == R32(c.esi + 0x8u)) goto loc_0017FB96;  // 0017FB78 jz 0x0017FB96
    c.edi = c.ebp;  // 0017FB7A mov edi, ebp
loc_0017FB7C:
    c.eax = R32(c.esi + 0x14u);  // 0017FB7C mov eax, [esi+0x14]
    c.ebx = c.edx * 4;  // 0017FB7F lea ebx, [edx*4]
    c.ecx = R32(c.ebx + c.eax * 1 + 0x4u);  // 0017FB86 mov ecx, [ebx+eax*1+0x04]
    ua = c.edi; ub = c.ecx;
    c.eax = c.ebx + c.eax * 1 + 0x4u;  // 0017FB8C lea eax, [ebx+eax*1+0x04]
    if (ua != ub) goto loc_0017FAC2;  // 0017FB90 jnz 0x0017FAC2
loc_0017FB96:
    W32(c.esi + 0x24u, R32(c.esi + 0x24u) + 1u);  // 0017FB96 inc [esi+0x24]
loc_0017FB99:
    c.ebp = R32(c.esp + 0x1Cu);  // 0017FB99 mov ebp, [esp+0x1C]
    c.edx = R32(c.ebp);  // 0017FB9D mov edx, [ebp]
    c.ecx = R32(c.esi + 0x20u);  // 0017FBA0 mov ecx, [esi+0x20]
    c.edi = R32(c.esi + 0x24u);  // 0017FBA3 mov edi, [esi+0x24]
    c.eax = c.edx;  // 0017FBA6 mov eax, edx
    c.eax = c.eax ^ 0xDEADBEEFu;  // 0017FBA8 xor eax, 0xDEADBEEF
    c.eax = c.eax & c.ecx;  // 0017FBAD and eax, ecx
    if (c.edi <= c.eax) {  // 0017FBB1 jnbe 0x0017FBBC
        c.ecx = c.ecx >> 1u;  // 0017FBB3 shr ecx, 0x01
        c.edi = c.edi | 0xFFFFFFFFu;  // 0017FBB5 or edi, 0xFFFFFFFF
        c.edi = c.edi - c.ecx;  // 0017FBB8 sub edi, ecx
        c.eax = c.eax + c.edi;  // 0017FBBA add eax, edi
    }
    c.ecx = R32(c.esi + 0x14u);  // 0017FBBC mov ecx, [esi+0x14]
    c.ebx = c.eax * 4;  // 0017FBBF lea ebx, [eax*4]
    c.edi = R32(c.ecx + c.ebx * 1 + 0x4u);  // 0017FBC6 mov edi, [ecx+ebx*1+0x04]
    W32(c.esp + 0x1Cu, c.eax);  // 0017FBCA mov [esp+0x1C], eax
    c.eax = c.ecx + c.ebx * 1;  // 0017FBCE lea eax, [ecx+ebx*1]
    if (c.edi == R32(c.eax)) goto loc_0017FBE9;  // 0017FBD3 jz 0x0017FBE9
loc_0017FBD5:
    c.edi = R32(c.edi + 0x4u);  // 0017FBD5 mov edi, [edi+0x04]
    fa = R32(c.edi + 0x8u); fb = c.edx;  // 0017FBD8 cmp [edi+0x08], edx
    if (R32(c.edi + 0x8u) <= c.edx) goto loc_0017FC59;  // 0017FBDB jbe 0x0017FC59
    c.eax = R32(c.esi + 0x14u);  // 0017FBDD mov eax, [esi+0x14]
    c.ecx = R32(c.eax + c.ebx * 1);  // 0017FBE0 mov ecx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 0017FBE3 add eax, ebx
    if (c.edi != c.ecx) goto loc_0017FBD5;  // 0017FBE7 jnz 0x0017FBD5
loc_0017FBE9:
    c.edx = R32(c.edi + 0x4u);  // 0017FBE9 mov edx, [edi+0x04]
    Push(c, c.ebp);  // 0017FBEC push ebp
    Push(c, c.edx);  // 0017FBED push edx
    c.ecx = c.esi + 0x4u;  // 0017FBEE lea ecx, [esi+0x04]
    Push(c, c.edi);  // 0017FBF1 push edi
    CallAt(c, 0x0017F320, 0x0017FBF7);  // 0017FBF2 call 0x0017F320
    Push(c, 0x1u);  // 0017FBF7 push 0x01
    c.ecx = c.esi + 0x4u;  // 0017FBF9 lea ecx, [esi+0x04]
    c.ebp = c.eax;  // 0017FBFC mov ebp, eax
    CallAt(c, 0x0017D5E0, 0x0017FC03);  // 0017FBFE call 0x0017D5E0
    W32(c.edi + 0x4u, c.ebp);  // 0017FC03 mov [edi+0x04], ebp
    c.eax = R32(c.ebp + 0x4u);  // 0017FC06 mov eax, [ebp+0x04]
    W32(c.eax, c.ebp);  // 0017FC09 mov [eax], ebp
    c.eax = R32(c.esi + 0x14u);  // 0017FC0B mov eax, [esi+0x14]
    c.edx = R32(c.eax + c.ebx * 1);  // 0017FC0E mov edx, [eax+ebx*1]
    c.ecx = R32(c.edi + 0x4u);  // 0017FC11 mov ecx, [edi+0x04]
    c.eax = c.eax + c.ebx;  // 0017FC14 add eax, ebx
    if (c.edi != c.edx) goto loc_0017FC47;  // 0017FC18 jnz 0x0017FC47
    // 0017FC1A lea ebx, [ebx] (filler)
loc_0017FC20:
    c.eax = R32(c.esi + 0x14u);  // 0017FC20 mov eax, [esi+0x14]
    c.eax = c.eax + c.ebx;  // 0017FC23 add eax, ebx
    W32(c.eax, c.ecx);  // 0017FC25 mov [eax], ecx
    c.eax = R32(c.esp + 0x1Cu);  // 0017FC27 mov eax, [esp+0x1C]
    if (c.eax == 0) goto loc_0017FC47;  // 0017FC2D jz 0x0017FC47
    c.eax = c.eax - 1u;  // 0017FC2F dec eax
    W32(c.esp + 0x1Cu, c.eax);  // 0017FC30 mov [esp+0x1C], eax
    c.ebx = c.eax * 4;  // 0017FC34 lea ebx, [eax*4]
    c.eax = R32(c.esi + 0x14u);  // 0017FC3B mov eax, [esi+0x14]
    c.edx = R32(c.eax + c.ebx * 1);  // 0017FC3E mov edx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 0017FC41 add eax, ebx
    if (c.edi == c.edx) goto loc_0017FC20;  // 0017FC45 jz 0x0017FC20
loc_0017FC47:
    c.eax = R32(c.esp + 0x18u);  // 0017FC47 mov eax, [esp+0x18]
    c.edi = Pop(c);  // 0017FC4B pop edi
    c.esi = Pop(c);  // 0017FC4C pop esi
    c.ebp = Pop(c);  // 0017FC4D pop ebp
    W32(c.eax, c.ecx);  // 0017FC4E mov [eax], ecx
    W8(c.eax + 0x4u, uint8_t(0x1u));  // 0017FC50 mov byte ptr [eax+0x04], 0x01
    c.ebx = Pop(c);  // 0017FC54 pop ebx
    c.ecx = Pop(c);  // 0017FC55 pop ecx
    return Ret(c, 0x8);  // 0017FC56 ret 0x08
loc_0017FC59:
    if (fa >= fb) goto loc_0017FC5F;  // 0017FC59 jnb 0x0017FC5F
    c.edi = R32(c.edi);  // 0017FC5B mov edi, [edi]
    goto loc_0017FBE9;  // 0017FC5D jmp 0x0017FBE9
loc_0017FC5F:
    c.eax = R32(c.esp + 0x18u);  // 0017FC5F mov eax, [esp+0x18]
    W32(c.eax, c.edi);  // 0017FC63 mov [eax], edi
    c.edi = Pop(c);  // 0017FC65 pop edi
    c.esi = Pop(c);  // 0017FC66 pop esi
    c.ebp = Pop(c);  // 0017FC67 pop ebp
    W8(c.eax + 0x4u, uint8_t(0x0u));  // 0017FC68 mov byte ptr [eax+0x04], 0x00
    c.ebx = Pop(c);  // 0017FC6C pop ebx
    c.ecx = Pop(c);  // 0017FC6D pop ecx
    return Ret(c, 0x8);  // 0017FC6E ret 0x08
}

// HashMap_Insert_5 (0017FC80): HashMap_Insert of one value type (resize 0x0017DCA0, size check 0x0017D5E0, node 0x0017F3B0)
void HashMap_Insert_5(X86Context& c) {
    uint32_t fa = 0, fb = 0;
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 0017FC80 push ecx
    Push(c, c.ebx);  // 0017FC81 push ebx
    Push(c, c.ebp);  // 0017FC82 push ebp
    Push(c, c.esi);  // 0017FC83 push esi
    c.esi = c.ecx;  // 0017FC84 mov esi, ecx
    c.eax = R32(c.esi + 0xCu);  // 0017FC86 mov eax, [esi+0x0C]
    Push(c, c.edi);  // 0017FC89 push edi
    c.edi = R32(c.esi + 0x24u);  // 0017FC8A mov edi, [esi+0x24]
    c.eax = c.eax >> 2u;  // 0017FC8D shr eax, 0x02
    if (c.edi > c.eax) goto loc_0017FDE9;  // 0017FC92 jnbe 0x0017FDE9
    c.edx = R32(c.esi + 0x14u);  // 0017FC98 mov edx, [esi+0x14]
    ua = c.edx;
    c.ecx = c.esi + 0x10u;  // 0017FC9D lea ecx, [esi+0x10]
    if (ua == 0) {  // 0017FCA0 jnz 0x0017FCA6
        c.eax = 0u;  // 0017FCA2 xor eax, eax
        goto loc_0017FCAE;  // 0017FCA4 jmp 0x0017FCAE
    }
    c.eax = R32(c.ecx + 0x8u);  // 0017FCA6 mov eax, [ecx+0x08]
    c.eax = c.eax - c.edx;  // 0017FCA9 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0017FCAB sar eax, 0x02
loc_0017FCAE:
    c.eax = c.eax - 1u;  // 0017FCAE dec eax
    if (c.eax > c.edi) goto loc_0017FCDC;  // 0017FCB1 jnbe 0x0017FCDC
    c.edx = R32(c.ecx + 0x4u);  // 0017FCB3 mov edx, [ecx+0x04]
    if (c.edx == 0) {  // 0017FCB8 jnz 0x0017FCBE
        c.eax = 0u;  // 0017FCBA xor eax, eax
        goto loc_0017FCC6;  // 0017FCBC jmp 0x0017FCC6
    }
    c.eax = R32(c.ecx + 0x8u);  // 0017FCBE mov eax, [ecx+0x08]
    c.eax = c.eax - c.edx;  // 0017FCC1 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0017FCC3 sar eax, 0x02
loc_0017FCC6:
    c.edx = R32(c.esi + 0x8u);  // 0017FCC6 mov edx, [esi+0x08]
    c.eax = c.eax + c.eax * 1 - 0x3u;  // 0017FCC9 lea eax, [eax+eax*1-0x03]
    W32(c.esi + 0x20u, c.eax);  // 0017FCCD mov [esi+0x20], eax
    Push(c, c.edx);  // 0017FCD0 push edx
    c.eax = c.eax + 0x2u;  // 0017FCD1 add eax, 0x02
    Push(c, c.eax);  // 0017FCD4 push eax
    CallAt(c, 0x0017DCA0, 0x0017FCDA);  // 0017FCD5 call 0x0017DCA0
    goto loc_0017FCEA;  // 0017FCDA jmp 0x0017FCEA
loc_0017FCDC:
    c.eax = R32(c.esi + 0x20u);  // 0017FCDC mov eax, [esi+0x20]
    if (c.eax >= c.edi) goto loc_0017FCEA;  // 0017FCE1 jnb 0x0017FCEA
    c.ecx = c.eax + c.eax * 1 + 0x1u;  // 0017FCE3 lea ecx, [eax+eax*1+0x01]
    W32(c.esi + 0x20u, c.ecx);  // 0017FCE7 mov [esi+0x20], ecx
loc_0017FCEA:
    c.eax = R32(c.esi + 0x20u);  // 0017FCEA mov eax, [esi+0x20]
    c.edx = R32(c.esi + 0x24u);  // 0017FCED mov edx, [esi+0x24]
    c.ecx = R32(c.esi + 0x14u);  // 0017FCF0 mov ecx, [esi+0x14]
    c.eax = c.eax >> 1u;  // 0017FCF3 shr eax, 0x01
    c.edx = c.edx - c.eax;  // 0017FCF5 sub edx, eax
    c.edx = c.edx - 1u;  // 0017FCF7 dec edx
    c.ebx = c.edx * 4;  // 0017FCF8 lea ebx, [edx*4]
    c.edi = R32(c.ebx + c.ecx * 1);  // 0017FCFF mov edi, [ebx+ecx*1]
    c.eax = c.ebx + c.ecx * 1;  // 0017FD02 lea eax, [ebx+ecx*1]
    ua = c.edi; ub = R32(c.eax + 0x4u);
    W32(c.esp + 0x10u, c.edx);  // 0017FD08 mov [esp+0x10], edx
    if (ua == ub) goto loc_0017FDE6;  // 0017FD0C jz 0x0017FDE6
loc_0017FD12:
    c.eax = R32(c.edi + 0x8u);  // 0017FD12 mov eax, [edi+0x08]
    c.ebp = R32(c.esi + 0x20u);  // 0017FD15 mov ebp, [esi+0x20]
    c.eax = c.eax ^ 0xDEADBEEFu;  // 0017FD18 xor eax, 0xDEADBEEF
    c.eax = c.eax & c.ebp;  // 0017FD1D and eax, ebp
    if (c.eax == c.edx) {  // 0017FD21 jnz 0x0017FD2A
        c.edi = R32(c.edi);  // 0017FD23 mov edi, [edi]
        goto loc_0017FDCC;  // 0017FD25 jmp 0x0017FDCC
    }
    c.ebp = R32(c.edi);  // 0017FD2A mov ebp, [edi]
    if (c.ebp == R32(c.esi + 0x8u)) goto loc_0017FDA2;  // 0017FD2F jz 0x0017FDA2
    c.ecx = R32(c.esi + 0x14u);  // 0017FD31 mov ecx, [esi+0x14]
    c.ecx = c.ecx + c.ebx;  // 0017FD34 add ecx, ebx
    ua = c.edi; ub = R32(c.ecx);
    c.eax = c.edx;  // 0017FD38 mov eax, edx
    if (ua != ub) goto loc_0017FD5A;  // 0017FD3A jnz 0x0017FD5A
    // 0017FD3C lea esp, [esp] (filler)
loc_0017FD40:
    ua = c.eax;
    c.ecx = R32(c.esi + 0x14u);  // 0017FD42 mov ecx, [esi+0x14]
    c.ecx = c.ecx + c.eax * 4;  // 0017FD45 lea ecx, [ecx+eax*4]
    W32(c.ecx, c.ebp);  // 0017FD48 mov [ecx], ebp
    if (ua == 0) goto loc_0017FD5A;  // 0017FD4A jz 0x0017FD5A
    c.ecx = R32(c.esi + 0x14u);  // 0017FD4C mov ecx, [esi+0x14]
    c.eax = c.eax - 1u;  // 0017FD4F dec eax
    c.ebx = R32(c.ecx + c.eax * 4);  // 0017FD50 mov ebx, [ecx+eax*4]
    ua = c.edi; ub = c.ebx;
    c.ecx = c.ecx + c.eax * 4;  // 0017FD55 lea ecx, [ecx+eax*4]
    if (ua == ub) goto loc_0017FD40;  // 0017FD58 jz 0x0017FD40
loc_0017FD5A:
    c.ebx = R32(c.esi + 0x8u);  // 0017FD5A mov ebx, [esi+0x08]
    c.ecx = c.esi + 0x4u;  // 0017FD5D lea ecx, [esi+0x04]
    if (c.ecx != c.ecx) {  // 0017FD62 jz 0x0017FD6F
        Push(c, 0x0u);  // 0017FD64 push 0x00
        CallAt(c, 0x0017D5E0, 0x0017FD6B);  // 0017FD66 call 0x0017D5E0
        c.edx = R32(c.esp + 0x10u);  // 0017FD6B mov edx, [esp+0x10]
    }
    c.eax = R32(c.edi + 0x4u);  // 0017FD6F mov eax, [edi+0x04]
    W32(c.eax, c.ebp);  // 0017FD72 mov [eax], ebp
    c.ecx = R32(c.ebp + 0x4u);  // 0017FD74 mov ecx, [ebp+0x04]
    W32(c.ecx, c.ebx);  // 0017FD77 mov [ecx], ebx
    c.eax = R32(c.ebx + 0x4u);  // 0017FD79 mov eax, [ebx+0x04]
    W32(c.eax, c.edi);  // 0017FD7C mov [eax], edi
    c.eax = R32(c.ebx + 0x4u);  // 0017FD7E mov eax, [ebx+0x04]
    c.ecx = R32(c.ebp + 0x4u);  // 0017FD81 mov ecx, [ebp+0x04]
    W32(c.ebx + 0x4u, c.ecx);  // 0017FD84 mov [ebx+0x04], ecx
    c.ecx = R32(c.edi + 0x4u);  // 0017FD87 mov ecx, [edi+0x04]
    W32(c.ebp + 0x4u, c.ecx);  // 0017FD8A mov [ebp+0x04], ecx
    W32(c.edi + 0x4u, c.eax);  // 0017FD8D mov [edi+0x04], eax
    c.ecx = R32(c.esi + 0x24u);  // 0017FD90 mov ecx, [esi+0x24]
    c.ebx = R32(c.esi + 0x14u);  // 0017FD93 mov ebx, [esi+0x14]
    c.eax = R32(c.esi + 0x8u);  // 0017FD96 mov eax, [esi+0x08]
    c.edi = R32(c.eax + 0x4u);  // 0017FD99 mov edi, [eax+0x04]
    c.ecx = c.ebx + c.ecx * 4 + 0x4u;  // 0017FD9C lea ecx, [ebx+ecx*4+0x04]
    W32(c.ecx, c.eax);  // 0017FDA0 mov [ecx], eax
loc_0017FDA2:
    c.eax = R32(c.esi + 0x24u);  // 0017FDA2 mov eax, [esi+0x24]
    if (c.edx >= c.eax) goto loc_0017FDC5;  // 0017FDA7 jnb 0x0017FDC5
    // 0017FDA9 lea esp, [esp] (filler)
loc_0017FDB0:
    c.ecx = R32(c.esi + 0x14u);  // 0017FDB0 mov ecx, [esi+0x14]
    c.ebx = R32(c.ecx + c.eax * 4);  // 0017FDB3 mov ebx, [ecx+eax*4]
    ua = c.ebx; ub = R32(c.esi + 0x8u);
    c.ecx = c.ecx + c.eax * 4;  // 0017FDB9 lea ecx, [ecx+eax*4]
    if (ua != ub) goto loc_0017FDC5;  // 0017FDBC jnz 0x0017FDC5
    c.eax = c.eax - 1u;  // 0017FDBE dec eax
    ua = c.edx; ub = c.eax;
    W32(c.ecx, c.edi);  // 0017FDC1 mov [ecx], edi
    if (ua < ub) goto loc_0017FDB0;  // 0017FDC3 jb 0x0017FDB0
loc_0017FDC5:
    if (c.ebp == R32(c.esi + 0x8u)) goto loc_0017FDE6;  // 0017FDC8 jz 0x0017FDE6
    c.edi = c.ebp;  // 0017FDCA mov edi, ebp
loc_0017FDCC:
    c.eax = R32(c.esi + 0x14u);  // 0017FDCC mov eax, [esi+0x14]
    c.ebx = c.edx * 4;  // 0017FDCF lea ebx, [edx*4]
    c.ecx = R32(c.ebx + c.eax * 1 + 0x4u);  // 0017FDD6 mov ecx, [ebx+eax*1+0x04]
    ua = c.edi; ub = c.ecx;
    c.eax = c.ebx + c.eax * 1 + 0x4u;  // 0017FDDC lea eax, [ebx+eax*1+0x04]
    if (ua != ub) goto loc_0017FD12;  // 0017FDE0 jnz 0x0017FD12
loc_0017FDE6:
    W32(c.esi + 0x24u, R32(c.esi + 0x24u) + 1u);  // 0017FDE6 inc [esi+0x24]
loc_0017FDE9:
    c.ebp = R32(c.esp + 0x1Cu);  // 0017FDE9 mov ebp, [esp+0x1C]
    c.edx = R32(c.ebp);  // 0017FDED mov edx, [ebp]
    c.ecx = R32(c.esi + 0x20u);  // 0017FDF0 mov ecx, [esi+0x20]
    c.edi = R32(c.esi + 0x24u);  // 0017FDF3 mov edi, [esi+0x24]
    c.eax = c.edx;  // 0017FDF6 mov eax, edx
    c.eax = c.eax ^ 0xDEADBEEFu;  // 0017FDF8 xor eax, 0xDEADBEEF
    c.eax = c.eax & c.ecx;  // 0017FDFD and eax, ecx
    if (c.edi <= c.eax) {  // 0017FE01 jnbe 0x0017FE0C
        c.ecx = c.ecx >> 1u;  // 0017FE03 shr ecx, 0x01
        c.edi = c.edi | 0xFFFFFFFFu;  // 0017FE05 or edi, 0xFFFFFFFF
        c.edi = c.edi - c.ecx;  // 0017FE08 sub edi, ecx
        c.eax = c.eax + c.edi;  // 0017FE0A add eax, edi
    }
    c.ecx = R32(c.esi + 0x14u);  // 0017FE0C mov ecx, [esi+0x14]
    c.ebx = c.eax * 4;  // 0017FE0F lea ebx, [eax*4]
    c.edi = R32(c.ecx + c.ebx * 1 + 0x4u);  // 0017FE16 mov edi, [ecx+ebx*1+0x04]
    W32(c.esp + 0x1Cu, c.eax);  // 0017FE1A mov [esp+0x1C], eax
    c.eax = c.ecx + c.ebx * 1;  // 0017FE1E lea eax, [ecx+ebx*1]
    if (c.edi == R32(c.eax)) goto loc_0017FE39;  // 0017FE23 jz 0x0017FE39
loc_0017FE25:
    c.edi = R32(c.edi + 0x4u);  // 0017FE25 mov edi, [edi+0x04]
    fa = R32(c.edi + 0x8u); fb = c.edx;  // 0017FE28 cmp [edi+0x08], edx
    if (R32(c.edi + 0x8u) <= c.edx) goto loc_0017FEA9;  // 0017FE2B jbe 0x0017FEA9
    c.eax = R32(c.esi + 0x14u);  // 0017FE2D mov eax, [esi+0x14]
    c.ecx = R32(c.eax + c.ebx * 1);  // 0017FE30 mov ecx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 0017FE33 add eax, ebx
    if (c.edi != c.ecx) goto loc_0017FE25;  // 0017FE37 jnz 0x0017FE25
loc_0017FE39:
    c.edx = R32(c.edi + 0x4u);  // 0017FE39 mov edx, [edi+0x04]
    Push(c, c.ebp);  // 0017FE3C push ebp
    Push(c, c.edx);  // 0017FE3D push edx
    c.ecx = c.esi + 0x4u;  // 0017FE3E lea ecx, [esi+0x04]
    Push(c, c.edi);  // 0017FE41 push edi
    CallAt(c, 0x0017F3B0, 0x0017FE47);  // 0017FE42 call 0x0017F3B0
    Push(c, 0x1u);  // 0017FE47 push 0x01
    c.ecx = c.esi + 0x4u;  // 0017FE49 lea ecx, [esi+0x04]
    c.ebp = c.eax;  // 0017FE4C mov ebp, eax
    CallAt(c, 0x0017D5E0, 0x0017FE53);  // 0017FE4E call 0x0017D5E0
    W32(c.edi + 0x4u, c.ebp);  // 0017FE53 mov [edi+0x04], ebp
    c.eax = R32(c.ebp + 0x4u);  // 0017FE56 mov eax, [ebp+0x04]
    W32(c.eax, c.ebp);  // 0017FE59 mov [eax], ebp
    c.eax = R32(c.esi + 0x14u);  // 0017FE5B mov eax, [esi+0x14]
    c.edx = R32(c.eax + c.ebx * 1);  // 0017FE5E mov edx, [eax+ebx*1]
    c.ecx = R32(c.edi + 0x4u);  // 0017FE61 mov ecx, [edi+0x04]
    c.eax = c.eax + c.ebx;  // 0017FE64 add eax, ebx
    if (c.edi != c.edx) goto loc_0017FE97;  // 0017FE68 jnz 0x0017FE97
    // 0017FE6A lea ebx, [ebx] (filler)
loc_0017FE70:
    c.eax = R32(c.esi + 0x14u);  // 0017FE70 mov eax, [esi+0x14]
    c.eax = c.eax + c.ebx;  // 0017FE73 add eax, ebx
    W32(c.eax, c.ecx);  // 0017FE75 mov [eax], ecx
    c.eax = R32(c.esp + 0x1Cu);  // 0017FE77 mov eax, [esp+0x1C]
    if (c.eax == 0) goto loc_0017FE97;  // 0017FE7D jz 0x0017FE97
    c.eax = c.eax - 1u;  // 0017FE7F dec eax
    W32(c.esp + 0x1Cu, c.eax);  // 0017FE80 mov [esp+0x1C], eax
    c.ebx = c.eax * 4;  // 0017FE84 lea ebx, [eax*4]
    c.eax = R32(c.esi + 0x14u);  // 0017FE8B mov eax, [esi+0x14]
    c.edx = R32(c.eax + c.ebx * 1);  // 0017FE8E mov edx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 0017FE91 add eax, ebx
    if (c.edi == c.edx) goto loc_0017FE70;  // 0017FE95 jz 0x0017FE70
loc_0017FE97:
    c.eax = R32(c.esp + 0x18u);  // 0017FE97 mov eax, [esp+0x18]
    c.edi = Pop(c);  // 0017FE9B pop edi
    c.esi = Pop(c);  // 0017FE9C pop esi
    c.ebp = Pop(c);  // 0017FE9D pop ebp
    W32(c.eax, c.ecx);  // 0017FE9E mov [eax], ecx
    W8(c.eax + 0x4u, uint8_t(0x1u));  // 0017FEA0 mov byte ptr [eax+0x04], 0x01
    c.ebx = Pop(c);  // 0017FEA4 pop ebx
    c.ecx = Pop(c);  // 0017FEA5 pop ecx
    return Ret(c, 0x8);  // 0017FEA6 ret 0x08
loc_0017FEA9:
    if (fa >= fb) goto loc_0017FEAF;  // 0017FEA9 jnb 0x0017FEAF
    c.edi = R32(c.edi);  // 0017FEAB mov edi, [edi]
    goto loc_0017FE39;  // 0017FEAD jmp 0x0017FE39
loc_0017FEAF:
    c.eax = R32(c.esp + 0x18u);  // 0017FEAF mov eax, [esp+0x18]
    W32(c.eax, c.edi);  // 0017FEB3 mov [eax], edi
    c.edi = Pop(c);  // 0017FEB5 pop edi
    c.esi = Pop(c);  // 0017FEB6 pop esi
    c.ebp = Pop(c);  // 0017FEB7 pop ebp
    W8(c.eax + 0x4u, uint8_t(0x0u));  // 0017FEB8 mov byte ptr [eax+0x04], 0x00
    c.ebx = Pop(c);  // 0017FEBC pop ebx
    c.ecx = Pop(c);  // 0017FEBD pop ecx
    return Ret(c, 0x8);  // 0017FEBE ret 0x08
}

// HashMap_Insert_6 (00180380): HashMap_Insert of one value type (resize 0x0017DDD0, size check 0x0017D8D0, node 0x0017F610)
void HashMap_Insert_6(X86Context& c) {
    uint32_t fa = 0, fb = 0;
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 00180380 push ecx
    Push(c, c.ebx);  // 00180381 push ebx
    Push(c, c.ebp);  // 00180382 push ebp
    Push(c, c.esi);  // 00180383 push esi
    c.esi = c.ecx;  // 00180384 mov esi, ecx
    c.eax = R32(c.esi + 0xCu);  // 00180386 mov eax, [esi+0x0C]
    Push(c, c.edi);  // 00180389 push edi
    c.edi = R32(c.esi + 0x24u);  // 0018038A mov edi, [esi+0x24]
    c.eax = c.eax >> 2u;  // 0018038D shr eax, 0x02
    if (c.edi > c.eax) goto loc_001804E9;  // 00180392 jnbe 0x001804E9
    c.edx = R32(c.esi + 0x14u);  // 00180398 mov edx, [esi+0x14]
    ua = c.edx;
    c.ecx = c.esi + 0x10u;  // 0018039D lea ecx, [esi+0x10]
    if (ua == 0) {  // 001803A0 jnz 0x001803A6
        c.eax = 0u;  // 001803A2 xor eax, eax
        goto loc_001803AE;  // 001803A4 jmp 0x001803AE
    }
    c.eax = R32(c.ecx + 0x8u);  // 001803A6 mov eax, [ecx+0x08]
    c.eax = c.eax - c.edx;  // 001803A9 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 001803AB sar eax, 0x02
loc_001803AE:
    c.eax = c.eax - 1u;  // 001803AE dec eax
    if (c.eax > c.edi) goto loc_001803DC;  // 001803B1 jnbe 0x001803DC
    c.edx = R32(c.ecx + 0x4u);  // 001803B3 mov edx, [ecx+0x04]
    if (c.edx == 0) {  // 001803B8 jnz 0x001803BE
        c.eax = 0u;  // 001803BA xor eax, eax
        goto loc_001803C6;  // 001803BC jmp 0x001803C6
    }
    c.eax = R32(c.ecx + 0x8u);  // 001803BE mov eax, [ecx+0x08]
    c.eax = c.eax - c.edx;  // 001803C1 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 001803C3 sar eax, 0x02
loc_001803C6:
    c.edx = R32(c.esi + 0x8u);  // 001803C6 mov edx, [esi+0x08]
    c.eax = c.eax + c.eax * 1 - 0x3u;  // 001803C9 lea eax, [eax+eax*1-0x03]
    W32(c.esi + 0x20u, c.eax);  // 001803CD mov [esi+0x20], eax
    Push(c, c.edx);  // 001803D0 push edx
    c.eax = c.eax + 0x2u;  // 001803D1 add eax, 0x02
    Push(c, c.eax);  // 001803D4 push eax
    CallAt(c, 0x0017DDD0, 0x001803DA);  // 001803D5 call 0x0017DDD0
    goto loc_001803EA;  // 001803DA jmp 0x001803EA
loc_001803DC:
    c.eax = R32(c.esi + 0x20u);  // 001803DC mov eax, [esi+0x20]
    if (c.eax >= c.edi) goto loc_001803EA;  // 001803E1 jnb 0x001803EA
    c.ecx = c.eax + c.eax * 1 + 0x1u;  // 001803E3 lea ecx, [eax+eax*1+0x01]
    W32(c.esi + 0x20u, c.ecx);  // 001803E7 mov [esi+0x20], ecx
loc_001803EA:
    c.eax = R32(c.esi + 0x20u);  // 001803EA mov eax, [esi+0x20]
    c.edx = R32(c.esi + 0x24u);  // 001803ED mov edx, [esi+0x24]
    c.ecx = R32(c.esi + 0x14u);  // 001803F0 mov ecx, [esi+0x14]
    c.eax = c.eax >> 1u;  // 001803F3 shr eax, 0x01
    c.edx = c.edx - c.eax;  // 001803F5 sub edx, eax
    c.edx = c.edx - 1u;  // 001803F7 dec edx
    c.ebx = c.edx * 4;  // 001803F8 lea ebx, [edx*4]
    c.edi = R32(c.ebx + c.ecx * 1);  // 001803FF mov edi, [ebx+ecx*1]
    c.eax = c.ebx + c.ecx * 1;  // 00180402 lea eax, [ebx+ecx*1]
    ua = c.edi; ub = R32(c.eax + 0x4u);
    W32(c.esp + 0x10u, c.edx);  // 00180408 mov [esp+0x10], edx
    if (ua == ub) goto loc_001804E6;  // 0018040C jz 0x001804E6
loc_00180412:
    c.eax = R32(c.edi + 0x8u);  // 00180412 mov eax, [edi+0x08]
    c.ebp = R32(c.esi + 0x20u);  // 00180415 mov ebp, [esi+0x20]
    c.eax = c.eax ^ 0xDEADBEEFu;  // 00180418 xor eax, 0xDEADBEEF
    c.eax = c.eax & c.ebp;  // 0018041D and eax, ebp
    if (c.eax == c.edx) {  // 00180421 jnz 0x0018042A
        c.edi = R32(c.edi);  // 00180423 mov edi, [edi]
        goto loc_001804CC;  // 00180425 jmp 0x001804CC
    }
    c.ebp = R32(c.edi);  // 0018042A mov ebp, [edi]
    if (c.ebp == R32(c.esi + 0x8u)) goto loc_001804A2;  // 0018042F jz 0x001804A2
    c.ecx = R32(c.esi + 0x14u);  // 00180431 mov ecx, [esi+0x14]
    c.ecx = c.ecx + c.ebx;  // 00180434 add ecx, ebx
    ua = c.edi; ub = R32(c.ecx);
    c.eax = c.edx;  // 00180438 mov eax, edx
    if (ua != ub) goto loc_0018045A;  // 0018043A jnz 0x0018045A
    // 0018043C lea esp, [esp] (filler)
loc_00180440:
    ua = c.eax;
    c.ecx = R32(c.esi + 0x14u);  // 00180442 mov ecx, [esi+0x14]
    c.ecx = c.ecx + c.eax * 4;  // 00180445 lea ecx, [ecx+eax*4]
    W32(c.ecx, c.ebp);  // 00180448 mov [ecx], ebp
    if (ua == 0) goto loc_0018045A;  // 0018044A jz 0x0018045A
    c.ecx = R32(c.esi + 0x14u);  // 0018044C mov ecx, [esi+0x14]
    c.eax = c.eax - 1u;  // 0018044F dec eax
    c.ebx = R32(c.ecx + c.eax * 4);  // 00180450 mov ebx, [ecx+eax*4]
    ua = c.edi; ub = c.ebx;
    c.ecx = c.ecx + c.eax * 4;  // 00180455 lea ecx, [ecx+eax*4]
    if (ua == ub) goto loc_00180440;  // 00180458 jz 0x00180440
loc_0018045A:
    c.ebx = R32(c.esi + 0x8u);  // 0018045A mov ebx, [esi+0x08]
    c.ecx = c.esi + 0x4u;  // 0018045D lea ecx, [esi+0x04]
    if (c.ecx != c.ecx) {  // 00180462 jz 0x0018046F
        Push(c, 0x0u);  // 00180464 push 0x00
        CallAt(c, 0x0017D8D0, 0x0018046B);  // 00180466 call 0x0017D8D0
        c.edx = R32(c.esp + 0x10u);  // 0018046B mov edx, [esp+0x10]
    }
    c.eax = R32(c.edi + 0x4u);  // 0018046F mov eax, [edi+0x04]
    W32(c.eax, c.ebp);  // 00180472 mov [eax], ebp
    c.ecx = R32(c.ebp + 0x4u);  // 00180474 mov ecx, [ebp+0x04]
    W32(c.ecx, c.ebx);  // 00180477 mov [ecx], ebx
    c.eax = R32(c.ebx + 0x4u);  // 00180479 mov eax, [ebx+0x04]
    W32(c.eax, c.edi);  // 0018047C mov [eax], edi
    c.eax = R32(c.ebx + 0x4u);  // 0018047E mov eax, [ebx+0x04]
    c.ecx = R32(c.ebp + 0x4u);  // 00180481 mov ecx, [ebp+0x04]
    W32(c.ebx + 0x4u, c.ecx);  // 00180484 mov [ebx+0x04], ecx
    c.ecx = R32(c.edi + 0x4u);  // 00180487 mov ecx, [edi+0x04]
    W32(c.ebp + 0x4u, c.ecx);  // 0018048A mov [ebp+0x04], ecx
    W32(c.edi + 0x4u, c.eax);  // 0018048D mov [edi+0x04], eax
    c.ecx = R32(c.esi + 0x24u);  // 00180490 mov ecx, [esi+0x24]
    c.ebx = R32(c.esi + 0x14u);  // 00180493 mov ebx, [esi+0x14]
    c.eax = R32(c.esi + 0x8u);  // 00180496 mov eax, [esi+0x08]
    c.edi = R32(c.eax + 0x4u);  // 00180499 mov edi, [eax+0x04]
    c.ecx = c.ebx + c.ecx * 4 + 0x4u;  // 0018049C lea ecx, [ebx+ecx*4+0x04]
    W32(c.ecx, c.eax);  // 001804A0 mov [ecx], eax
loc_001804A2:
    c.eax = R32(c.esi + 0x24u);  // 001804A2 mov eax, [esi+0x24]
    if (c.edx >= c.eax) goto loc_001804C5;  // 001804A7 jnb 0x001804C5
    // 001804A9 lea esp, [esp] (filler)
loc_001804B0:
    c.ecx = R32(c.esi + 0x14u);  // 001804B0 mov ecx, [esi+0x14]
    c.ebx = R32(c.ecx + c.eax * 4);  // 001804B3 mov ebx, [ecx+eax*4]
    ua = c.ebx; ub = R32(c.esi + 0x8u);
    c.ecx = c.ecx + c.eax * 4;  // 001804B9 lea ecx, [ecx+eax*4]
    if (ua != ub) goto loc_001804C5;  // 001804BC jnz 0x001804C5
    c.eax = c.eax - 1u;  // 001804BE dec eax
    ua = c.edx; ub = c.eax;
    W32(c.ecx, c.edi);  // 001804C1 mov [ecx], edi
    if (ua < ub) goto loc_001804B0;  // 001804C3 jb 0x001804B0
loc_001804C5:
    if (c.ebp == R32(c.esi + 0x8u)) goto loc_001804E6;  // 001804C8 jz 0x001804E6
    c.edi = c.ebp;  // 001804CA mov edi, ebp
loc_001804CC:
    c.eax = R32(c.esi + 0x14u);  // 001804CC mov eax, [esi+0x14]
    c.ebx = c.edx * 4;  // 001804CF lea ebx, [edx*4]
    c.ecx = R32(c.ebx + c.eax * 1 + 0x4u);  // 001804D6 mov ecx, [ebx+eax*1+0x04]
    ua = c.edi; ub = c.ecx;
    c.eax = c.ebx + c.eax * 1 + 0x4u;  // 001804DC lea eax, [ebx+eax*1+0x04]
    if (ua != ub) goto loc_00180412;  // 001804E0 jnz 0x00180412
loc_001804E6:
    W32(c.esi + 0x24u, R32(c.esi + 0x24u) + 1u);  // 001804E6 inc [esi+0x24]
loc_001804E9:
    c.ebp = R32(c.esp + 0x1Cu);  // 001804E9 mov ebp, [esp+0x1C]
    c.edx = R32(c.ebp);  // 001804ED mov edx, [ebp]
    c.ecx = R32(c.esi + 0x20u);  // 001804F0 mov ecx, [esi+0x20]
    c.edi = R32(c.esi + 0x24u);  // 001804F3 mov edi, [esi+0x24]
    c.eax = c.edx;  // 001804F6 mov eax, edx
    c.eax = c.eax ^ 0xDEADBEEFu;  // 001804F8 xor eax, 0xDEADBEEF
    c.eax = c.eax & c.ecx;  // 001804FD and eax, ecx
    if (c.edi <= c.eax) {  // 00180501 jnbe 0x0018050C
        c.ecx = c.ecx >> 1u;  // 00180503 shr ecx, 0x01
        c.edi = c.edi | 0xFFFFFFFFu;  // 00180505 or edi, 0xFFFFFFFF
        c.edi = c.edi - c.ecx;  // 00180508 sub edi, ecx
        c.eax = c.eax + c.edi;  // 0018050A add eax, edi
    }
    c.ecx = R32(c.esi + 0x14u);  // 0018050C mov ecx, [esi+0x14]
    c.ebx = c.eax * 4;  // 0018050F lea ebx, [eax*4]
    c.edi = R32(c.ecx + c.ebx * 1 + 0x4u);  // 00180516 mov edi, [ecx+ebx*1+0x04]
    W32(c.esp + 0x1Cu, c.eax);  // 0018051A mov [esp+0x1C], eax
    c.eax = c.ecx + c.ebx * 1;  // 0018051E lea eax, [ecx+ebx*1]
    if (c.edi == R32(c.eax)) goto loc_00180539;  // 00180523 jz 0x00180539
loc_00180525:
    c.edi = R32(c.edi + 0x4u);  // 00180525 mov edi, [edi+0x04]
    fa = R32(c.edi + 0x8u); fb = c.edx;  // 00180528 cmp [edi+0x08], edx
    if (R32(c.edi + 0x8u) <= c.edx) goto loc_001805A9;  // 0018052B jbe 0x001805A9
    c.eax = R32(c.esi + 0x14u);  // 0018052D mov eax, [esi+0x14]
    c.ecx = R32(c.eax + c.ebx * 1);  // 00180530 mov ecx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 00180533 add eax, ebx
    if (c.edi != c.ecx) goto loc_00180525;  // 00180537 jnz 0x00180525
loc_00180539:
    c.edx = R32(c.edi + 0x4u);  // 00180539 mov edx, [edi+0x04]
    Push(c, c.ebp);  // 0018053C push ebp
    Push(c, c.edx);  // 0018053D push edx
    c.ecx = c.esi + 0x4u;  // 0018053E lea ecx, [esi+0x04]
    Push(c, c.edi);  // 00180541 push edi
    CallAt(c, 0x0017F610, 0x00180547);  // 00180542 call 0x0017F610
    Push(c, 0x1u);  // 00180547 push 0x01
    c.ecx = c.esi + 0x4u;  // 00180549 lea ecx, [esi+0x04]
    c.ebp = c.eax;  // 0018054C mov ebp, eax
    CallAt(c, 0x0017D8D0, 0x00180553);  // 0018054E call 0x0017D8D0
    W32(c.edi + 0x4u, c.ebp);  // 00180553 mov [edi+0x04], ebp
    c.eax = R32(c.ebp + 0x4u);  // 00180556 mov eax, [ebp+0x04]
    W32(c.eax, c.ebp);  // 00180559 mov [eax], ebp
    c.eax = R32(c.esi + 0x14u);  // 0018055B mov eax, [esi+0x14]
    c.edx = R32(c.eax + c.ebx * 1);  // 0018055E mov edx, [eax+ebx*1]
    c.ecx = R32(c.edi + 0x4u);  // 00180561 mov ecx, [edi+0x04]
    c.eax = c.eax + c.ebx;  // 00180564 add eax, ebx
    if (c.edi != c.edx) goto loc_00180597;  // 00180568 jnz 0x00180597
    // 0018056A lea ebx, [ebx] (filler)
loc_00180570:
    c.eax = R32(c.esi + 0x14u);  // 00180570 mov eax, [esi+0x14]
    c.eax = c.eax + c.ebx;  // 00180573 add eax, ebx
    W32(c.eax, c.ecx);  // 00180575 mov [eax], ecx
    c.eax = R32(c.esp + 0x1Cu);  // 00180577 mov eax, [esp+0x1C]
    if (c.eax == 0) goto loc_00180597;  // 0018057D jz 0x00180597
    c.eax = c.eax - 1u;  // 0018057F dec eax
    W32(c.esp + 0x1Cu, c.eax);  // 00180580 mov [esp+0x1C], eax
    c.ebx = c.eax * 4;  // 00180584 lea ebx, [eax*4]
    c.eax = R32(c.esi + 0x14u);  // 0018058B mov eax, [esi+0x14]
    c.edx = R32(c.eax + c.ebx * 1);  // 0018058E mov edx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 00180591 add eax, ebx
    if (c.edi == c.edx) goto loc_00180570;  // 00180595 jz 0x00180570
loc_00180597:
    c.eax = R32(c.esp + 0x18u);  // 00180597 mov eax, [esp+0x18]
    c.edi = Pop(c);  // 0018059B pop edi
    c.esi = Pop(c);  // 0018059C pop esi
    c.ebp = Pop(c);  // 0018059D pop ebp
    W32(c.eax, c.ecx);  // 0018059E mov [eax], ecx
    W8(c.eax + 0x4u, uint8_t(0x1u));  // 001805A0 mov byte ptr [eax+0x04], 0x01
    c.ebx = Pop(c);  // 001805A4 pop ebx
    c.ecx = Pop(c);  // 001805A5 pop ecx
    return Ret(c, 0x8);  // 001805A6 ret 0x08
loc_001805A9:
    if (fa >= fb) goto loc_001805AF;  // 001805A9 jnb 0x001805AF
    c.edi = R32(c.edi);  // 001805AB mov edi, [edi]
    goto loc_00180539;  // 001805AD jmp 0x00180539
loc_001805AF:
    c.eax = R32(c.esp + 0x18u);  // 001805AF mov eax, [esp+0x18]
    W32(c.eax, c.edi);  // 001805B3 mov [eax], edi
    c.edi = Pop(c);  // 001805B5 pop edi
    c.esi = Pop(c);  // 001805B6 pop esi
    c.ebp = Pop(c);  // 001805B7 pop ebp
    W8(c.eax + 0x4u, uint8_t(0x0u));  // 001805B8 mov byte ptr [eax+0x04], 0x00
    c.ebx = Pop(c);  // 001805BC pop ebx
    c.ecx = Pop(c);  // 001805BD pop ecx
    return Ret(c, 0x8);  // 001805BE ret 0x08
}

// HashMap_Insert_7 (001805D0): HashMap_Insert of one value type (resize 0x0017DDD0, size check 0x0017D8D0, node 0x0017F6B0)
void HashMap_Insert_7(X86Context& c) {
    uint32_t fa = 0, fb = 0;
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 001805D0 push ecx
    Push(c, c.ebx);  // 001805D1 push ebx
    Push(c, c.ebp);  // 001805D2 push ebp
    Push(c, c.esi);  // 001805D3 push esi
    c.esi = c.ecx;  // 001805D4 mov esi, ecx
    c.eax = R32(c.esi + 0xCu);  // 001805D6 mov eax, [esi+0x0C]
    Push(c, c.edi);  // 001805D9 push edi
    c.edi = R32(c.esi + 0x24u);  // 001805DA mov edi, [esi+0x24]
    c.eax = c.eax >> 2u;  // 001805DD shr eax, 0x02
    if (c.edi > c.eax) goto loc_00180739;  // 001805E2 jnbe 0x00180739
    c.edx = R32(c.esi + 0x14u);  // 001805E8 mov edx, [esi+0x14]
    ua = c.edx;
    c.ecx = c.esi + 0x10u;  // 001805ED lea ecx, [esi+0x10]
    if (ua == 0) {  // 001805F0 jnz 0x001805F6
        c.eax = 0u;  // 001805F2 xor eax, eax
        goto loc_001805FE;  // 001805F4 jmp 0x001805FE
    }
    c.eax = R32(c.ecx + 0x8u);  // 001805F6 mov eax, [ecx+0x08]
    c.eax = c.eax - c.edx;  // 001805F9 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 001805FB sar eax, 0x02
loc_001805FE:
    c.eax = c.eax - 1u;  // 001805FE dec eax
    if (c.eax > c.edi) goto loc_0018062C;  // 00180601 jnbe 0x0018062C
    c.edx = R32(c.ecx + 0x4u);  // 00180603 mov edx, [ecx+0x04]
    if (c.edx == 0) {  // 00180608 jnz 0x0018060E
        c.eax = 0u;  // 0018060A xor eax, eax
        goto loc_00180616;  // 0018060C jmp 0x00180616
    }
    c.eax = R32(c.ecx + 0x8u);  // 0018060E mov eax, [ecx+0x08]
    c.eax = c.eax - c.edx;  // 00180611 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 00180613 sar eax, 0x02
loc_00180616:
    c.edx = R32(c.esi + 0x8u);  // 00180616 mov edx, [esi+0x08]
    c.eax = c.eax + c.eax * 1 - 0x3u;  // 00180619 lea eax, [eax+eax*1-0x03]
    W32(c.esi + 0x20u, c.eax);  // 0018061D mov [esi+0x20], eax
    Push(c, c.edx);  // 00180620 push edx
    c.eax = c.eax + 0x2u;  // 00180621 add eax, 0x02
    Push(c, c.eax);  // 00180624 push eax
    CallAt(c, 0x0017DDD0, 0x0018062A);  // 00180625 call 0x0017DDD0
    goto loc_0018063A;  // 0018062A jmp 0x0018063A
loc_0018062C:
    c.eax = R32(c.esi + 0x20u);  // 0018062C mov eax, [esi+0x20]
    if (c.eax >= c.edi) goto loc_0018063A;  // 00180631 jnb 0x0018063A
    c.ecx = c.eax + c.eax * 1 + 0x1u;  // 00180633 lea ecx, [eax+eax*1+0x01]
    W32(c.esi + 0x20u, c.ecx);  // 00180637 mov [esi+0x20], ecx
loc_0018063A:
    c.eax = R32(c.esi + 0x20u);  // 0018063A mov eax, [esi+0x20]
    c.edx = R32(c.esi + 0x24u);  // 0018063D mov edx, [esi+0x24]
    c.ecx = R32(c.esi + 0x14u);  // 00180640 mov ecx, [esi+0x14]
    c.eax = c.eax >> 1u;  // 00180643 shr eax, 0x01
    c.edx = c.edx - c.eax;  // 00180645 sub edx, eax
    c.edx = c.edx - 1u;  // 00180647 dec edx
    c.ebx = c.edx * 4;  // 00180648 lea ebx, [edx*4]
    c.edi = R32(c.ebx + c.ecx * 1);  // 0018064F mov edi, [ebx+ecx*1]
    c.eax = c.ebx + c.ecx * 1;  // 00180652 lea eax, [ebx+ecx*1]
    ua = c.edi; ub = R32(c.eax + 0x4u);
    W32(c.esp + 0x10u, c.edx);  // 00180658 mov [esp+0x10], edx
    if (ua == ub) goto loc_00180736;  // 0018065C jz 0x00180736
loc_00180662:
    c.eax = R32(c.edi + 0x8u);  // 00180662 mov eax, [edi+0x08]
    c.ebp = R32(c.esi + 0x20u);  // 00180665 mov ebp, [esi+0x20]
    c.eax = c.eax ^ 0xDEADBEEFu;  // 00180668 xor eax, 0xDEADBEEF
    c.eax = c.eax & c.ebp;  // 0018066D and eax, ebp
    if (c.eax == c.edx) {  // 00180671 jnz 0x0018067A
        c.edi = R32(c.edi);  // 00180673 mov edi, [edi]
        goto loc_0018071C;  // 00180675 jmp 0x0018071C
    }
    c.ebp = R32(c.edi);  // 0018067A mov ebp, [edi]
    if (c.ebp == R32(c.esi + 0x8u)) goto loc_001806F2;  // 0018067F jz 0x001806F2
    c.ecx = R32(c.esi + 0x14u);  // 00180681 mov ecx, [esi+0x14]
    c.ecx = c.ecx + c.ebx;  // 00180684 add ecx, ebx
    ua = c.edi; ub = R32(c.ecx);
    c.eax = c.edx;  // 00180688 mov eax, edx
    if (ua != ub) goto loc_001806AA;  // 0018068A jnz 0x001806AA
    // 0018068C lea esp, [esp] (filler)
loc_00180690:
    ua = c.eax;
    c.ecx = R32(c.esi + 0x14u);  // 00180692 mov ecx, [esi+0x14]
    c.ecx = c.ecx + c.eax * 4;  // 00180695 lea ecx, [ecx+eax*4]
    W32(c.ecx, c.ebp);  // 00180698 mov [ecx], ebp
    if (ua == 0) goto loc_001806AA;  // 0018069A jz 0x001806AA
    c.ecx = R32(c.esi + 0x14u);  // 0018069C mov ecx, [esi+0x14]
    c.eax = c.eax - 1u;  // 0018069F dec eax
    c.ebx = R32(c.ecx + c.eax * 4);  // 001806A0 mov ebx, [ecx+eax*4]
    ua = c.edi; ub = c.ebx;
    c.ecx = c.ecx + c.eax * 4;  // 001806A5 lea ecx, [ecx+eax*4]
    if (ua == ub) goto loc_00180690;  // 001806A8 jz 0x00180690
loc_001806AA:
    c.ebx = R32(c.esi + 0x8u);  // 001806AA mov ebx, [esi+0x08]
    c.ecx = c.esi + 0x4u;  // 001806AD lea ecx, [esi+0x04]
    if (c.ecx != c.ecx) {  // 001806B2 jz 0x001806BF
        Push(c, 0x0u);  // 001806B4 push 0x00
        CallAt(c, 0x0017D8D0, 0x001806BB);  // 001806B6 call 0x0017D8D0
        c.edx = R32(c.esp + 0x10u);  // 001806BB mov edx, [esp+0x10]
    }
    c.eax = R32(c.edi + 0x4u);  // 001806BF mov eax, [edi+0x04]
    W32(c.eax, c.ebp);  // 001806C2 mov [eax], ebp
    c.ecx = R32(c.ebp + 0x4u);  // 001806C4 mov ecx, [ebp+0x04]
    W32(c.ecx, c.ebx);  // 001806C7 mov [ecx], ebx
    c.eax = R32(c.ebx + 0x4u);  // 001806C9 mov eax, [ebx+0x04]
    W32(c.eax, c.edi);  // 001806CC mov [eax], edi
    c.eax = R32(c.ebx + 0x4u);  // 001806CE mov eax, [ebx+0x04]
    c.ecx = R32(c.ebp + 0x4u);  // 001806D1 mov ecx, [ebp+0x04]
    W32(c.ebx + 0x4u, c.ecx);  // 001806D4 mov [ebx+0x04], ecx
    c.ecx = R32(c.edi + 0x4u);  // 001806D7 mov ecx, [edi+0x04]
    W32(c.ebp + 0x4u, c.ecx);  // 001806DA mov [ebp+0x04], ecx
    W32(c.edi + 0x4u, c.eax);  // 001806DD mov [edi+0x04], eax
    c.ecx = R32(c.esi + 0x24u);  // 001806E0 mov ecx, [esi+0x24]
    c.ebx = R32(c.esi + 0x14u);  // 001806E3 mov ebx, [esi+0x14]
    c.eax = R32(c.esi + 0x8u);  // 001806E6 mov eax, [esi+0x08]
    c.edi = R32(c.eax + 0x4u);  // 001806E9 mov edi, [eax+0x04]
    c.ecx = c.ebx + c.ecx * 4 + 0x4u;  // 001806EC lea ecx, [ebx+ecx*4+0x04]
    W32(c.ecx, c.eax);  // 001806F0 mov [ecx], eax
loc_001806F2:
    c.eax = R32(c.esi + 0x24u);  // 001806F2 mov eax, [esi+0x24]
    if (c.edx >= c.eax) goto loc_00180715;  // 001806F7 jnb 0x00180715
    // 001806F9 lea esp, [esp] (filler)
loc_00180700:
    c.ecx = R32(c.esi + 0x14u);  // 00180700 mov ecx, [esi+0x14]
    c.ebx = R32(c.ecx + c.eax * 4);  // 00180703 mov ebx, [ecx+eax*4]
    ua = c.ebx; ub = R32(c.esi + 0x8u);
    c.ecx = c.ecx + c.eax * 4;  // 00180709 lea ecx, [ecx+eax*4]
    if (ua != ub) goto loc_00180715;  // 0018070C jnz 0x00180715
    c.eax = c.eax - 1u;  // 0018070E dec eax
    ua = c.edx; ub = c.eax;
    W32(c.ecx, c.edi);  // 00180711 mov [ecx], edi
    if (ua < ub) goto loc_00180700;  // 00180713 jb 0x00180700
loc_00180715:
    if (c.ebp == R32(c.esi + 0x8u)) goto loc_00180736;  // 00180718 jz 0x00180736
    c.edi = c.ebp;  // 0018071A mov edi, ebp
loc_0018071C:
    c.eax = R32(c.esi + 0x14u);  // 0018071C mov eax, [esi+0x14]
    c.ebx = c.edx * 4;  // 0018071F lea ebx, [edx*4]
    c.ecx = R32(c.ebx + c.eax * 1 + 0x4u);  // 00180726 mov ecx, [ebx+eax*1+0x04]
    ua = c.edi; ub = c.ecx;
    c.eax = c.ebx + c.eax * 1 + 0x4u;  // 0018072C lea eax, [ebx+eax*1+0x04]
    if (ua != ub) goto loc_00180662;  // 00180730 jnz 0x00180662
loc_00180736:
    W32(c.esi + 0x24u, R32(c.esi + 0x24u) + 1u);  // 00180736 inc [esi+0x24]
loc_00180739:
    c.ebp = R32(c.esp + 0x1Cu);  // 00180739 mov ebp, [esp+0x1C]
    c.edx = R32(c.ebp);  // 0018073D mov edx, [ebp]
    c.ecx = R32(c.esi + 0x20u);  // 00180740 mov ecx, [esi+0x20]
    c.edi = R32(c.esi + 0x24u);  // 00180743 mov edi, [esi+0x24]
    c.eax = c.edx;  // 00180746 mov eax, edx
    c.eax = c.eax ^ 0xDEADBEEFu;  // 00180748 xor eax, 0xDEADBEEF
    c.eax = c.eax & c.ecx;  // 0018074D and eax, ecx
    if (c.edi <= c.eax) {  // 00180751 jnbe 0x0018075C
        c.ecx = c.ecx >> 1u;  // 00180753 shr ecx, 0x01
        c.edi = c.edi | 0xFFFFFFFFu;  // 00180755 or edi, 0xFFFFFFFF
        c.edi = c.edi - c.ecx;  // 00180758 sub edi, ecx
        c.eax = c.eax + c.edi;  // 0018075A add eax, edi
    }
    c.ecx = R32(c.esi + 0x14u);  // 0018075C mov ecx, [esi+0x14]
    c.ebx = c.eax * 4;  // 0018075F lea ebx, [eax*4]
    c.edi = R32(c.ecx + c.ebx * 1 + 0x4u);  // 00180766 mov edi, [ecx+ebx*1+0x04]
    W32(c.esp + 0x1Cu, c.eax);  // 0018076A mov [esp+0x1C], eax
    c.eax = c.ecx + c.ebx * 1;  // 0018076E lea eax, [ecx+ebx*1]
    if (c.edi == R32(c.eax)) goto loc_00180789;  // 00180773 jz 0x00180789
loc_00180775:
    c.edi = R32(c.edi + 0x4u);  // 00180775 mov edi, [edi+0x04]
    fa = R32(c.edi + 0x8u); fb = c.edx;  // 00180778 cmp [edi+0x08], edx
    if (R32(c.edi + 0x8u) <= c.edx) goto loc_001807F9;  // 0018077B jbe 0x001807F9
    c.eax = R32(c.esi + 0x14u);  // 0018077D mov eax, [esi+0x14]
    c.ecx = R32(c.eax + c.ebx * 1);  // 00180780 mov ecx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 00180783 add eax, ebx
    if (c.edi != c.ecx) goto loc_00180775;  // 00180787 jnz 0x00180775
loc_00180789:
    c.edx = R32(c.edi + 0x4u);  // 00180789 mov edx, [edi+0x04]
    Push(c, c.ebp);  // 0018078C push ebp
    Push(c, c.edx);  // 0018078D push edx
    c.ecx = c.esi + 0x4u;  // 0018078E lea ecx, [esi+0x04]
    Push(c, c.edi);  // 00180791 push edi
    CallAt(c, 0x0017F6B0, 0x00180797);  // 00180792 call 0x0017F6B0
    Push(c, 0x1u);  // 00180797 push 0x01
    c.ecx = c.esi + 0x4u;  // 00180799 lea ecx, [esi+0x04]
    c.ebp = c.eax;  // 0018079C mov ebp, eax
    CallAt(c, 0x0017D8D0, 0x001807A3);  // 0018079E call 0x0017D8D0
    W32(c.edi + 0x4u, c.ebp);  // 001807A3 mov [edi+0x04], ebp
    c.eax = R32(c.ebp + 0x4u);  // 001807A6 mov eax, [ebp+0x04]
    W32(c.eax, c.ebp);  // 001807A9 mov [eax], ebp
    c.eax = R32(c.esi + 0x14u);  // 001807AB mov eax, [esi+0x14]
    c.edx = R32(c.eax + c.ebx * 1);  // 001807AE mov edx, [eax+ebx*1]
    c.ecx = R32(c.edi + 0x4u);  // 001807B1 mov ecx, [edi+0x04]
    c.eax = c.eax + c.ebx;  // 001807B4 add eax, ebx
    if (c.edi != c.edx) goto loc_001807E7;  // 001807B8 jnz 0x001807E7
    // 001807BA lea ebx, [ebx] (filler)
loc_001807C0:
    c.eax = R32(c.esi + 0x14u);  // 001807C0 mov eax, [esi+0x14]
    c.eax = c.eax + c.ebx;  // 001807C3 add eax, ebx
    W32(c.eax, c.ecx);  // 001807C5 mov [eax], ecx
    c.eax = R32(c.esp + 0x1Cu);  // 001807C7 mov eax, [esp+0x1C]
    if (c.eax == 0) goto loc_001807E7;  // 001807CD jz 0x001807E7
    c.eax = c.eax - 1u;  // 001807CF dec eax
    W32(c.esp + 0x1Cu, c.eax);  // 001807D0 mov [esp+0x1C], eax
    c.ebx = c.eax * 4;  // 001807D4 lea ebx, [eax*4]
    c.eax = R32(c.esi + 0x14u);  // 001807DB mov eax, [esi+0x14]
    c.edx = R32(c.eax + c.ebx * 1);  // 001807DE mov edx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 001807E1 add eax, ebx
    if (c.edi == c.edx) goto loc_001807C0;  // 001807E5 jz 0x001807C0
loc_001807E7:
    c.eax = R32(c.esp + 0x18u);  // 001807E7 mov eax, [esp+0x18]
    c.edi = Pop(c);  // 001807EB pop edi
    c.esi = Pop(c);  // 001807EC pop esi
    c.ebp = Pop(c);  // 001807ED pop ebp
    W32(c.eax, c.ecx);  // 001807EE mov [eax], ecx
    W8(c.eax + 0x4u, uint8_t(0x1u));  // 001807F0 mov byte ptr [eax+0x04], 0x01
    c.ebx = Pop(c);  // 001807F4 pop ebx
    c.ecx = Pop(c);  // 001807F5 pop ecx
    return Ret(c, 0x8);  // 001807F6 ret 0x08
loc_001807F9:
    if (fa >= fb) goto loc_001807FF;  // 001807F9 jnb 0x001807FF
    c.edi = R32(c.edi);  // 001807FB mov edi, [edi]
    goto loc_00180789;  // 001807FD jmp 0x00180789
loc_001807FF:
    c.eax = R32(c.esp + 0x18u);  // 001807FF mov eax, [esp+0x18]
    W32(c.eax, c.edi);  // 00180803 mov [eax], edi
    c.edi = Pop(c);  // 00180805 pop edi
    c.esi = Pop(c);  // 00180806 pop esi
    c.ebp = Pop(c);  // 00180807 pop ebp
    W8(c.eax + 0x4u, uint8_t(0x0u));  // 00180808 mov byte ptr [eax+0x04], 0x00
    c.ebx = Pop(c);  // 0018080C pop ebx
    c.ecx = Pop(c);  // 0018080D pop ecx
    return Ret(c, 0x8);  // 0018080E ret 0x08
}

// HashMap_Insert_8 (00180B30): HashMap_Insert of one value type (resize 0x0017DBC0, size check 0x0017D5E0, node 0x00180A10)
void HashMap_Insert_8(X86Context& c) {
    uint32_t fa = 0, fb = 0;
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 00180B30 push ecx
    Push(c, c.ebx);  // 00180B31 push ebx
    Push(c, c.ebp);  // 00180B32 push ebp
    Push(c, c.esi);  // 00180B33 push esi
    c.esi = c.ecx;  // 00180B34 mov esi, ecx
    c.eax = R32(c.esi + 0xCu);  // 00180B36 mov eax, [esi+0x0C]
    Push(c, c.edi);  // 00180B39 push edi
    c.edi = R32(c.esi + 0x24u);  // 00180B3A mov edi, [esi+0x24]
    c.eax = c.eax >> 2u;  // 00180B3D shr eax, 0x02
    if (c.edi > c.eax) goto loc_00180C99;  // 00180B42 jnbe 0x00180C99
    c.edx = R32(c.esi + 0x14u);  // 00180B48 mov edx, [esi+0x14]
    ua = c.edx;
    c.ecx = c.esi + 0x10u;  // 00180B4D lea ecx, [esi+0x10]
    if (ua == 0) {  // 00180B50 jnz 0x00180B56
        c.eax = 0u;  // 00180B52 xor eax, eax
        goto loc_00180B5E;  // 00180B54 jmp 0x00180B5E
    }
    c.eax = R32(c.ecx + 0x8u);  // 00180B56 mov eax, [ecx+0x08]
    c.eax = c.eax - c.edx;  // 00180B59 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 00180B5B sar eax, 0x02
loc_00180B5E:
    c.eax = c.eax - 1u;  // 00180B5E dec eax
    if (c.eax > c.edi) goto loc_00180B8C;  // 00180B61 jnbe 0x00180B8C
    c.edx = R32(c.ecx + 0x4u);  // 00180B63 mov edx, [ecx+0x04]
    if (c.edx == 0) {  // 00180B68 jnz 0x00180B6E
        c.eax = 0u;  // 00180B6A xor eax, eax
        goto loc_00180B76;  // 00180B6C jmp 0x00180B76
    }
    c.eax = R32(c.ecx + 0x8u);  // 00180B6E mov eax, [ecx+0x08]
    c.eax = c.eax - c.edx;  // 00180B71 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 00180B73 sar eax, 0x02
loc_00180B76:
    c.edx = R32(c.esi + 0x8u);  // 00180B76 mov edx, [esi+0x08]
    c.eax = c.eax + c.eax * 1 - 0x3u;  // 00180B79 lea eax, [eax+eax*1-0x03]
    W32(c.esi + 0x20u, c.eax);  // 00180B7D mov [esi+0x20], eax
    Push(c, c.edx);  // 00180B80 push edx
    c.eax = c.eax + 0x2u;  // 00180B81 add eax, 0x02
    Push(c, c.eax);  // 00180B84 push eax
    CallAt(c, 0x0017DBC0, 0x00180B8A);  // 00180B85 call 0x0017DBC0
    goto loc_00180B9A;  // 00180B8A jmp 0x00180B9A
loc_00180B8C:
    c.eax = R32(c.esi + 0x20u);  // 00180B8C mov eax, [esi+0x20]
    if (c.eax >= c.edi) goto loc_00180B9A;  // 00180B91 jnb 0x00180B9A
    c.ecx = c.eax + c.eax * 1 + 0x1u;  // 00180B93 lea ecx, [eax+eax*1+0x01]
    W32(c.esi + 0x20u, c.ecx);  // 00180B97 mov [esi+0x20], ecx
loc_00180B9A:
    c.eax = R32(c.esi + 0x20u);  // 00180B9A mov eax, [esi+0x20]
    c.edx = R32(c.esi + 0x24u);  // 00180B9D mov edx, [esi+0x24]
    c.ecx = R32(c.esi + 0x14u);  // 00180BA0 mov ecx, [esi+0x14]
    c.eax = c.eax >> 1u;  // 00180BA3 shr eax, 0x01
    c.edx = c.edx - c.eax;  // 00180BA5 sub edx, eax
    c.edx = c.edx - 1u;  // 00180BA7 dec edx
    c.ebx = c.edx * 4;  // 00180BA8 lea ebx, [edx*4]
    c.edi = R32(c.ebx + c.ecx * 1);  // 00180BAF mov edi, [ebx+ecx*1]
    c.eax = c.ebx + c.ecx * 1;  // 00180BB2 lea eax, [ebx+ecx*1]
    ua = c.edi; ub = R32(c.eax + 0x4u);
    W32(c.esp + 0x10u, c.edx);  // 00180BB8 mov [esp+0x10], edx
    if (ua == ub) goto loc_00180C96;  // 00180BBC jz 0x00180C96
loc_00180BC2:
    c.eax = R32(c.edi + 0x8u);  // 00180BC2 mov eax, [edi+0x08]
    c.ebp = R32(c.esi + 0x20u);  // 00180BC5 mov ebp, [esi+0x20]
    c.eax = c.eax ^ 0xDEADBEEFu;  // 00180BC8 xor eax, 0xDEADBEEF
    c.eax = c.eax & c.ebp;  // 00180BCD and eax, ebp
    if (c.eax == c.edx) {  // 00180BD1 jnz 0x00180BDA
        c.edi = R32(c.edi);  // 00180BD3 mov edi, [edi]
        goto loc_00180C7C;  // 00180BD5 jmp 0x00180C7C
    }
    c.ebp = R32(c.edi);  // 00180BDA mov ebp, [edi]
    if (c.ebp == R32(c.esi + 0x8u)) goto loc_00180C52;  // 00180BDF jz 0x00180C52
    c.ecx = R32(c.esi + 0x14u);  // 00180BE1 mov ecx, [esi+0x14]
    c.ecx = c.ecx + c.ebx;  // 00180BE4 add ecx, ebx
    ua = c.edi; ub = R32(c.ecx);
    c.eax = c.edx;  // 00180BE8 mov eax, edx
    if (ua != ub) goto loc_00180C0A;  // 00180BEA jnz 0x00180C0A
    // 00180BEC lea esp, [esp] (filler)
loc_00180BF0:
    ua = c.eax;
    c.ecx = R32(c.esi + 0x14u);  // 00180BF2 mov ecx, [esi+0x14]
    c.ecx = c.ecx + c.eax * 4;  // 00180BF5 lea ecx, [ecx+eax*4]
    W32(c.ecx, c.ebp);  // 00180BF8 mov [ecx], ebp
    if (ua == 0) goto loc_00180C0A;  // 00180BFA jz 0x00180C0A
    c.ecx = R32(c.esi + 0x14u);  // 00180BFC mov ecx, [esi+0x14]
    c.eax = c.eax - 1u;  // 00180BFF dec eax
    c.ebx = R32(c.ecx + c.eax * 4);  // 00180C00 mov ebx, [ecx+eax*4]
    ua = c.edi; ub = c.ebx;
    c.ecx = c.ecx + c.eax * 4;  // 00180C05 lea ecx, [ecx+eax*4]
    if (ua == ub) goto loc_00180BF0;  // 00180C08 jz 0x00180BF0
loc_00180C0A:
    c.ebx = R32(c.esi + 0x8u);  // 00180C0A mov ebx, [esi+0x08]
    c.ecx = c.esi + 0x4u;  // 00180C0D lea ecx, [esi+0x04]
    if (c.ecx != c.ecx) {  // 00180C12 jz 0x00180C1F
        Push(c, 0x0u);  // 00180C14 push 0x00
        CallAt(c, 0x0017D5E0, 0x00180C1B);  // 00180C16 call 0x0017D5E0
        c.edx = R32(c.esp + 0x10u);  // 00180C1B mov edx, [esp+0x10]
    }
    c.eax = R32(c.edi + 0x4u);  // 00180C1F mov eax, [edi+0x04]
    W32(c.eax, c.ebp);  // 00180C22 mov [eax], ebp
    c.ecx = R32(c.ebp + 0x4u);  // 00180C24 mov ecx, [ebp+0x04]
    W32(c.ecx, c.ebx);  // 00180C27 mov [ecx], ebx
    c.eax = R32(c.ebx + 0x4u);  // 00180C29 mov eax, [ebx+0x04]
    W32(c.eax, c.edi);  // 00180C2C mov [eax], edi
    c.eax = R32(c.ebx + 0x4u);  // 00180C2E mov eax, [ebx+0x04]
    c.ecx = R32(c.ebp + 0x4u);  // 00180C31 mov ecx, [ebp+0x04]
    W32(c.ebx + 0x4u, c.ecx);  // 00180C34 mov [ebx+0x04], ecx
    c.ecx = R32(c.edi + 0x4u);  // 00180C37 mov ecx, [edi+0x04]
    W32(c.ebp + 0x4u, c.ecx);  // 00180C3A mov [ebp+0x04], ecx
    W32(c.edi + 0x4u, c.eax);  // 00180C3D mov [edi+0x04], eax
    c.ecx = R32(c.esi + 0x24u);  // 00180C40 mov ecx, [esi+0x24]
    c.ebx = R32(c.esi + 0x14u);  // 00180C43 mov ebx, [esi+0x14]
    c.eax = R32(c.esi + 0x8u);  // 00180C46 mov eax, [esi+0x08]
    c.edi = R32(c.eax + 0x4u);  // 00180C49 mov edi, [eax+0x04]
    c.ecx = c.ebx + c.ecx * 4 + 0x4u;  // 00180C4C lea ecx, [ebx+ecx*4+0x04]
    W32(c.ecx, c.eax);  // 00180C50 mov [ecx], eax
loc_00180C52:
    c.eax = R32(c.esi + 0x24u);  // 00180C52 mov eax, [esi+0x24]
    if (c.edx >= c.eax) goto loc_00180C75;  // 00180C57 jnb 0x00180C75
    // 00180C59 lea esp, [esp] (filler)
loc_00180C60:
    c.ecx = R32(c.esi + 0x14u);  // 00180C60 mov ecx, [esi+0x14]
    c.ebx = R32(c.ecx + c.eax * 4);  // 00180C63 mov ebx, [ecx+eax*4]
    ua = c.ebx; ub = R32(c.esi + 0x8u);
    c.ecx = c.ecx + c.eax * 4;  // 00180C69 lea ecx, [ecx+eax*4]
    if (ua != ub) goto loc_00180C75;  // 00180C6C jnz 0x00180C75
    c.eax = c.eax - 1u;  // 00180C6E dec eax
    ua = c.edx; ub = c.eax;
    W32(c.ecx, c.edi);  // 00180C71 mov [ecx], edi
    if (ua < ub) goto loc_00180C60;  // 00180C73 jb 0x00180C60
loc_00180C75:
    if (c.ebp == R32(c.esi + 0x8u)) goto loc_00180C96;  // 00180C78 jz 0x00180C96
    c.edi = c.ebp;  // 00180C7A mov edi, ebp
loc_00180C7C:
    c.eax = R32(c.esi + 0x14u);  // 00180C7C mov eax, [esi+0x14]
    c.ebx = c.edx * 4;  // 00180C7F lea ebx, [edx*4]
    c.ecx = R32(c.ebx + c.eax * 1 + 0x4u);  // 00180C86 mov ecx, [ebx+eax*1+0x04]
    ua = c.edi; ub = c.ecx;
    c.eax = c.ebx + c.eax * 1 + 0x4u;  // 00180C8C lea eax, [ebx+eax*1+0x04]
    if (ua != ub) goto loc_00180BC2;  // 00180C90 jnz 0x00180BC2
loc_00180C96:
    W32(c.esi + 0x24u, R32(c.esi + 0x24u) + 1u);  // 00180C96 inc [esi+0x24]
loc_00180C99:
    c.ebp = R32(c.esp + 0x1Cu);  // 00180C99 mov ebp, [esp+0x1C]
    c.edx = R32(c.ebp);  // 00180C9D mov edx, [ebp]
    c.ecx = R32(c.esi + 0x20u);  // 00180CA0 mov ecx, [esi+0x20]
    c.edi = R32(c.esi + 0x24u);  // 00180CA3 mov edi, [esi+0x24]
    c.eax = c.edx;  // 00180CA6 mov eax, edx
    c.eax = c.eax ^ 0xDEADBEEFu;  // 00180CA8 xor eax, 0xDEADBEEF
    c.eax = c.eax & c.ecx;  // 00180CAD and eax, ecx
    if (c.edi <= c.eax) {  // 00180CB1 jnbe 0x00180CBC
        c.ecx = c.ecx >> 1u;  // 00180CB3 shr ecx, 0x01
        c.edi = c.edi | 0xFFFFFFFFu;  // 00180CB5 or edi, 0xFFFFFFFF
        c.edi = c.edi - c.ecx;  // 00180CB8 sub edi, ecx
        c.eax = c.eax + c.edi;  // 00180CBA add eax, edi
    }
    c.ecx = R32(c.esi + 0x14u);  // 00180CBC mov ecx, [esi+0x14]
    c.ebx = c.eax * 4;  // 00180CBF lea ebx, [eax*4]
    c.edi = R32(c.ecx + c.ebx * 1 + 0x4u);  // 00180CC6 mov edi, [ecx+ebx*1+0x04]
    W32(c.esp + 0x1Cu, c.eax);  // 00180CCA mov [esp+0x1C], eax
    c.eax = c.ecx + c.ebx * 1;  // 00180CCE lea eax, [ecx+ebx*1]
    if (c.edi == R32(c.eax)) goto loc_00180CE9;  // 00180CD3 jz 0x00180CE9
loc_00180CD5:
    c.edi = R32(c.edi + 0x4u);  // 00180CD5 mov edi, [edi+0x04]
    fa = R32(c.edi + 0x8u); fb = c.edx;  // 00180CD8 cmp [edi+0x08], edx
    if (R32(c.edi + 0x8u) <= c.edx) goto loc_00180D59;  // 00180CDB jbe 0x00180D59
    c.eax = R32(c.esi + 0x14u);  // 00180CDD mov eax, [esi+0x14]
    c.ecx = R32(c.eax + c.ebx * 1);  // 00180CE0 mov ecx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 00180CE3 add eax, ebx
    if (c.edi != c.ecx) goto loc_00180CD5;  // 00180CE7 jnz 0x00180CD5
loc_00180CE9:
    c.edx = R32(c.edi + 0x4u);  // 00180CE9 mov edx, [edi+0x04]
    Push(c, c.ebp);  // 00180CEC push ebp
    Push(c, c.edx);  // 00180CED push edx
    c.ecx = c.esi + 0x4u;  // 00180CEE lea ecx, [esi+0x04]
    Push(c, c.edi);  // 00180CF1 push edi
    CallAt(c, 0x00180A10, 0x00180CF7);  // 00180CF2 call 0x00180A10
    Push(c, 0x1u);  // 00180CF7 push 0x01
    c.ecx = c.esi + 0x4u;  // 00180CF9 lea ecx, [esi+0x04]
    c.ebp = c.eax;  // 00180CFC mov ebp, eax
    CallAt(c, 0x0017D5E0, 0x00180D03);  // 00180CFE call 0x0017D5E0
    W32(c.edi + 0x4u, c.ebp);  // 00180D03 mov [edi+0x04], ebp
    c.eax = R32(c.ebp + 0x4u);  // 00180D06 mov eax, [ebp+0x04]
    W32(c.eax, c.ebp);  // 00180D09 mov [eax], ebp
    c.eax = R32(c.esi + 0x14u);  // 00180D0B mov eax, [esi+0x14]
    c.edx = R32(c.eax + c.ebx * 1);  // 00180D0E mov edx, [eax+ebx*1]
    c.ecx = R32(c.edi + 0x4u);  // 00180D11 mov ecx, [edi+0x04]
    c.eax = c.eax + c.ebx;  // 00180D14 add eax, ebx
    if (c.edi != c.edx) goto loc_00180D47;  // 00180D18 jnz 0x00180D47
    // 00180D1A lea ebx, [ebx] (filler)
loc_00180D20:
    c.eax = R32(c.esi + 0x14u);  // 00180D20 mov eax, [esi+0x14]
    c.eax = c.eax + c.ebx;  // 00180D23 add eax, ebx
    W32(c.eax, c.ecx);  // 00180D25 mov [eax], ecx
    c.eax = R32(c.esp + 0x1Cu);  // 00180D27 mov eax, [esp+0x1C]
    if (c.eax == 0) goto loc_00180D47;  // 00180D2D jz 0x00180D47
    c.eax = c.eax - 1u;  // 00180D2F dec eax
    W32(c.esp + 0x1Cu, c.eax);  // 00180D30 mov [esp+0x1C], eax
    c.ebx = c.eax * 4;  // 00180D34 lea ebx, [eax*4]
    c.eax = R32(c.esi + 0x14u);  // 00180D3B mov eax, [esi+0x14]
    c.edx = R32(c.eax + c.ebx * 1);  // 00180D3E mov edx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 00180D41 add eax, ebx
    if (c.edi == c.edx) goto loc_00180D20;  // 00180D45 jz 0x00180D20
loc_00180D47:
    c.eax = R32(c.esp + 0x18u);  // 00180D47 mov eax, [esp+0x18]
    c.edi = Pop(c);  // 00180D4B pop edi
    c.esi = Pop(c);  // 00180D4C pop esi
    c.ebp = Pop(c);  // 00180D4D pop ebp
    W32(c.eax, c.ecx);  // 00180D4E mov [eax], ecx
    W8(c.eax + 0x4u, uint8_t(0x1u));  // 00180D50 mov byte ptr [eax+0x04], 0x01
    c.ebx = Pop(c);  // 00180D54 pop ebx
    c.ecx = Pop(c);  // 00180D55 pop ecx
    return Ret(c, 0x8);  // 00180D56 ret 0x08
loc_00180D59:
    if (fa >= fb) goto loc_00180D5F;  // 00180D59 jnb 0x00180D5F
    c.edi = R32(c.edi);  // 00180D5B mov edi, [edi]
    goto loc_00180CE9;  // 00180D5D jmp 0x00180CE9
loc_00180D5F:
    c.eax = R32(c.esp + 0x18u);  // 00180D5F mov eax, [esp+0x18]
    W32(c.eax, c.edi);  // 00180D63 mov [eax], edi
    c.edi = Pop(c);  // 00180D65 pop edi
    c.esi = Pop(c);  // 00180D66 pop esi
    c.ebp = Pop(c);  // 00180D67 pop ebp
    W8(c.eax + 0x4u, uint8_t(0x0u));  // 00180D68 mov byte ptr [eax+0x04], 0x00
    c.ebx = Pop(c);  // 00180D6C pop ebx
    c.ecx = Pop(c);  // 00180D6D pop ecx
    return Ret(c, 0x8);  // 00180D6E ret 0x08
}

// HashMap_Insert_9 (00180D80): HashMap_Insert of one value type (resize 0x0017DD10, size check 0x0017D5E0, node 0x00180AA0)
void HashMap_Insert_9(X86Context& c) {
    uint32_t fa = 0, fb = 0;
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 00180D80 push ecx
    Push(c, c.ebx);  // 00180D81 push ebx
    Push(c, c.ebp);  // 00180D82 push ebp
    Push(c, c.esi);  // 00180D83 push esi
    c.esi = c.ecx;  // 00180D84 mov esi, ecx
    c.eax = R32(c.esi + 0xCu);  // 00180D86 mov eax, [esi+0x0C]
    Push(c, c.edi);  // 00180D89 push edi
    c.edi = R32(c.esi + 0x24u);  // 00180D8A mov edi, [esi+0x24]
    c.eax = c.eax >> 2u;  // 00180D8D shr eax, 0x02
    if (c.edi > c.eax) goto loc_00180EE9;  // 00180D92 jnbe 0x00180EE9
    c.edx = R32(c.esi + 0x14u);  // 00180D98 mov edx, [esi+0x14]
    ua = c.edx;
    c.ecx = c.esi + 0x10u;  // 00180D9D lea ecx, [esi+0x10]
    if (ua == 0) {  // 00180DA0 jnz 0x00180DA6
        c.eax = 0u;  // 00180DA2 xor eax, eax
        goto loc_00180DAE;  // 00180DA4 jmp 0x00180DAE
    }
    c.eax = R32(c.ecx + 0x8u);  // 00180DA6 mov eax, [ecx+0x08]
    c.eax = c.eax - c.edx;  // 00180DA9 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 00180DAB sar eax, 0x02
loc_00180DAE:
    c.eax = c.eax - 1u;  // 00180DAE dec eax
    if (c.eax > c.edi) goto loc_00180DDC;  // 00180DB1 jnbe 0x00180DDC
    c.edx = R32(c.ecx + 0x4u);  // 00180DB3 mov edx, [ecx+0x04]
    if (c.edx == 0) {  // 00180DB8 jnz 0x00180DBE
        c.eax = 0u;  // 00180DBA xor eax, eax
        goto loc_00180DC6;  // 00180DBC jmp 0x00180DC6
    }
    c.eax = R32(c.ecx + 0x8u);  // 00180DBE mov eax, [ecx+0x08]
    c.eax = c.eax - c.edx;  // 00180DC1 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 00180DC3 sar eax, 0x02
loc_00180DC6:
    c.edx = R32(c.esi + 0x8u);  // 00180DC6 mov edx, [esi+0x08]
    c.eax = c.eax + c.eax * 1 - 0x3u;  // 00180DC9 lea eax, [eax+eax*1-0x03]
    W32(c.esi + 0x20u, c.eax);  // 00180DCD mov [esi+0x20], eax
    Push(c, c.edx);  // 00180DD0 push edx
    c.eax = c.eax + 0x2u;  // 00180DD1 add eax, 0x02
    Push(c, c.eax);  // 00180DD4 push eax
    CallAt(c, 0x0017DD10, 0x00180DDA);  // 00180DD5 call 0x0017DD10
    goto loc_00180DEA;  // 00180DDA jmp 0x00180DEA
loc_00180DDC:
    c.eax = R32(c.esi + 0x20u);  // 00180DDC mov eax, [esi+0x20]
    if (c.eax >= c.edi) goto loc_00180DEA;  // 00180DE1 jnb 0x00180DEA
    c.ecx = c.eax + c.eax * 1 + 0x1u;  // 00180DE3 lea ecx, [eax+eax*1+0x01]
    W32(c.esi + 0x20u, c.ecx);  // 00180DE7 mov [esi+0x20], ecx
loc_00180DEA:
    c.eax = R32(c.esi + 0x20u);  // 00180DEA mov eax, [esi+0x20]
    c.edx = R32(c.esi + 0x24u);  // 00180DED mov edx, [esi+0x24]
    c.ecx = R32(c.esi + 0x14u);  // 00180DF0 mov ecx, [esi+0x14]
    c.eax = c.eax >> 1u;  // 00180DF3 shr eax, 0x01
    c.edx = c.edx - c.eax;  // 00180DF5 sub edx, eax
    c.edx = c.edx - 1u;  // 00180DF7 dec edx
    c.ebx = c.edx * 4;  // 00180DF8 lea ebx, [edx*4]
    c.edi = R32(c.ebx + c.ecx * 1);  // 00180DFF mov edi, [ebx+ecx*1]
    c.eax = c.ebx + c.ecx * 1;  // 00180E02 lea eax, [ebx+ecx*1]
    ua = c.edi; ub = R32(c.eax + 0x4u);
    W32(c.esp + 0x10u, c.edx);  // 00180E08 mov [esp+0x10], edx
    if (ua == ub) goto loc_00180EE6;  // 00180E0C jz 0x00180EE6
loc_00180E12:
    c.eax = R32(c.edi + 0x8u);  // 00180E12 mov eax, [edi+0x08]
    c.ebp = R32(c.esi + 0x20u);  // 00180E15 mov ebp, [esi+0x20]
    c.eax = c.eax ^ 0xDEADBEEFu;  // 00180E18 xor eax, 0xDEADBEEF
    c.eax = c.eax & c.ebp;  // 00180E1D and eax, ebp
    if (c.eax == c.edx) {  // 00180E21 jnz 0x00180E2A
        c.edi = R32(c.edi);  // 00180E23 mov edi, [edi]
        goto loc_00180ECC;  // 00180E25 jmp 0x00180ECC
    }
    c.ebp = R32(c.edi);  // 00180E2A mov ebp, [edi]
    if (c.ebp == R32(c.esi + 0x8u)) goto loc_00180EA2;  // 00180E2F jz 0x00180EA2
    c.ecx = R32(c.esi + 0x14u);  // 00180E31 mov ecx, [esi+0x14]
    c.ecx = c.ecx + c.ebx;  // 00180E34 add ecx, ebx
    ua = c.edi; ub = R32(c.ecx);
    c.eax = c.edx;  // 00180E38 mov eax, edx
    if (ua != ub) goto loc_00180E5A;  // 00180E3A jnz 0x00180E5A
    // 00180E3C lea esp, [esp] (filler)
loc_00180E40:
    ua = c.eax;
    c.ecx = R32(c.esi + 0x14u);  // 00180E42 mov ecx, [esi+0x14]
    c.ecx = c.ecx + c.eax * 4;  // 00180E45 lea ecx, [ecx+eax*4]
    W32(c.ecx, c.ebp);  // 00180E48 mov [ecx], ebp
    if (ua == 0) goto loc_00180E5A;  // 00180E4A jz 0x00180E5A
    c.ecx = R32(c.esi + 0x14u);  // 00180E4C mov ecx, [esi+0x14]
    c.eax = c.eax - 1u;  // 00180E4F dec eax
    c.ebx = R32(c.ecx + c.eax * 4);  // 00180E50 mov ebx, [ecx+eax*4]
    ua = c.edi; ub = c.ebx;
    c.ecx = c.ecx + c.eax * 4;  // 00180E55 lea ecx, [ecx+eax*4]
    if (ua == ub) goto loc_00180E40;  // 00180E58 jz 0x00180E40
loc_00180E5A:
    c.ebx = R32(c.esi + 0x8u);  // 00180E5A mov ebx, [esi+0x08]
    c.ecx = c.esi + 0x4u;  // 00180E5D lea ecx, [esi+0x04]
    if (c.ecx != c.ecx) {  // 00180E62 jz 0x00180E6F
        Push(c, 0x0u);  // 00180E64 push 0x00
        CallAt(c, 0x0017D5E0, 0x00180E6B);  // 00180E66 call 0x0017D5E0
        c.edx = R32(c.esp + 0x10u);  // 00180E6B mov edx, [esp+0x10]
    }
    c.eax = R32(c.edi + 0x4u);  // 00180E6F mov eax, [edi+0x04]
    W32(c.eax, c.ebp);  // 00180E72 mov [eax], ebp
    c.ecx = R32(c.ebp + 0x4u);  // 00180E74 mov ecx, [ebp+0x04]
    W32(c.ecx, c.ebx);  // 00180E77 mov [ecx], ebx
    c.eax = R32(c.ebx + 0x4u);  // 00180E79 mov eax, [ebx+0x04]
    W32(c.eax, c.edi);  // 00180E7C mov [eax], edi
    c.eax = R32(c.ebx + 0x4u);  // 00180E7E mov eax, [ebx+0x04]
    c.ecx = R32(c.ebp + 0x4u);  // 00180E81 mov ecx, [ebp+0x04]
    W32(c.ebx + 0x4u, c.ecx);  // 00180E84 mov [ebx+0x04], ecx
    c.ecx = R32(c.edi + 0x4u);  // 00180E87 mov ecx, [edi+0x04]
    W32(c.ebp + 0x4u, c.ecx);  // 00180E8A mov [ebp+0x04], ecx
    W32(c.edi + 0x4u, c.eax);  // 00180E8D mov [edi+0x04], eax
    c.ecx = R32(c.esi + 0x24u);  // 00180E90 mov ecx, [esi+0x24]
    c.ebx = R32(c.esi + 0x14u);  // 00180E93 mov ebx, [esi+0x14]
    c.eax = R32(c.esi + 0x8u);  // 00180E96 mov eax, [esi+0x08]
    c.edi = R32(c.eax + 0x4u);  // 00180E99 mov edi, [eax+0x04]
    c.ecx = c.ebx + c.ecx * 4 + 0x4u;  // 00180E9C lea ecx, [ebx+ecx*4+0x04]
    W32(c.ecx, c.eax);  // 00180EA0 mov [ecx], eax
loc_00180EA2:
    c.eax = R32(c.esi + 0x24u);  // 00180EA2 mov eax, [esi+0x24]
    if (c.edx >= c.eax) goto loc_00180EC5;  // 00180EA7 jnb 0x00180EC5
    // 00180EA9 lea esp, [esp] (filler)
loc_00180EB0:
    c.ecx = R32(c.esi + 0x14u);  // 00180EB0 mov ecx, [esi+0x14]
    c.ebx = R32(c.ecx + c.eax * 4);  // 00180EB3 mov ebx, [ecx+eax*4]
    ua = c.ebx; ub = R32(c.esi + 0x8u);
    c.ecx = c.ecx + c.eax * 4;  // 00180EB9 lea ecx, [ecx+eax*4]
    if (ua != ub) goto loc_00180EC5;  // 00180EBC jnz 0x00180EC5
    c.eax = c.eax - 1u;  // 00180EBE dec eax
    ua = c.edx; ub = c.eax;
    W32(c.ecx, c.edi);  // 00180EC1 mov [ecx], edi
    if (ua < ub) goto loc_00180EB0;  // 00180EC3 jb 0x00180EB0
loc_00180EC5:
    if (c.ebp == R32(c.esi + 0x8u)) goto loc_00180EE6;  // 00180EC8 jz 0x00180EE6
    c.edi = c.ebp;  // 00180ECA mov edi, ebp
loc_00180ECC:
    c.eax = R32(c.esi + 0x14u);  // 00180ECC mov eax, [esi+0x14]
    c.ebx = c.edx * 4;  // 00180ECF lea ebx, [edx*4]
    c.ecx = R32(c.ebx + c.eax * 1 + 0x4u);  // 00180ED6 mov ecx, [ebx+eax*1+0x04]
    ua = c.edi; ub = c.ecx;
    c.eax = c.ebx + c.eax * 1 + 0x4u;  // 00180EDC lea eax, [ebx+eax*1+0x04]
    if (ua != ub) goto loc_00180E12;  // 00180EE0 jnz 0x00180E12
loc_00180EE6:
    W32(c.esi + 0x24u, R32(c.esi + 0x24u) + 1u);  // 00180EE6 inc [esi+0x24]
loc_00180EE9:
    c.ebp = R32(c.esp + 0x1Cu);  // 00180EE9 mov ebp, [esp+0x1C]
    c.edx = R32(c.ebp);  // 00180EED mov edx, [ebp]
    c.ecx = R32(c.esi + 0x20u);  // 00180EF0 mov ecx, [esi+0x20]
    c.edi = R32(c.esi + 0x24u);  // 00180EF3 mov edi, [esi+0x24]
    c.eax = c.edx;  // 00180EF6 mov eax, edx
    c.eax = c.eax ^ 0xDEADBEEFu;  // 00180EF8 xor eax, 0xDEADBEEF
    c.eax = c.eax & c.ecx;  // 00180EFD and eax, ecx
    if (c.edi <= c.eax) {  // 00180F01 jnbe 0x00180F0C
        c.ecx = c.ecx >> 1u;  // 00180F03 shr ecx, 0x01
        c.edi = c.edi | 0xFFFFFFFFu;  // 00180F05 or edi, 0xFFFFFFFF
        c.edi = c.edi - c.ecx;  // 00180F08 sub edi, ecx
        c.eax = c.eax + c.edi;  // 00180F0A add eax, edi
    }
    c.ecx = R32(c.esi + 0x14u);  // 00180F0C mov ecx, [esi+0x14]
    c.ebx = c.eax * 4;  // 00180F0F lea ebx, [eax*4]
    c.edi = R32(c.ecx + c.ebx * 1 + 0x4u);  // 00180F16 mov edi, [ecx+ebx*1+0x04]
    W32(c.esp + 0x1Cu, c.eax);  // 00180F1A mov [esp+0x1C], eax
    c.eax = c.ecx + c.ebx * 1;  // 00180F1E lea eax, [ecx+ebx*1]
    if (c.edi == R32(c.eax)) goto loc_00180F39;  // 00180F23 jz 0x00180F39
loc_00180F25:
    c.edi = R32(c.edi + 0x4u);  // 00180F25 mov edi, [edi+0x04]
    fa = R32(c.edi + 0x8u); fb = c.edx;  // 00180F28 cmp [edi+0x08], edx
    if (R32(c.edi + 0x8u) <= c.edx) goto loc_00180FA9;  // 00180F2B jbe 0x00180FA9
    c.eax = R32(c.esi + 0x14u);  // 00180F2D mov eax, [esi+0x14]
    c.ecx = R32(c.eax + c.ebx * 1);  // 00180F30 mov ecx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 00180F33 add eax, ebx
    if (c.edi != c.ecx) goto loc_00180F25;  // 00180F37 jnz 0x00180F25
loc_00180F39:
    c.edx = R32(c.edi + 0x4u);  // 00180F39 mov edx, [edi+0x04]
    Push(c, c.ebp);  // 00180F3C push ebp
    Push(c, c.edx);  // 00180F3D push edx
    c.ecx = c.esi + 0x4u;  // 00180F3E lea ecx, [esi+0x04]
    Push(c, c.edi);  // 00180F41 push edi
    CallAt(c, 0x00180AA0, 0x00180F47);  // 00180F42 call 0x00180AA0
    Push(c, 0x1u);  // 00180F47 push 0x01
    c.ecx = c.esi + 0x4u;  // 00180F49 lea ecx, [esi+0x04]
    c.ebp = c.eax;  // 00180F4C mov ebp, eax
    CallAt(c, 0x0017D5E0, 0x00180F53);  // 00180F4E call 0x0017D5E0
    W32(c.edi + 0x4u, c.ebp);  // 00180F53 mov [edi+0x04], ebp
    c.eax = R32(c.ebp + 0x4u);  // 00180F56 mov eax, [ebp+0x04]
    W32(c.eax, c.ebp);  // 00180F59 mov [eax], ebp
    c.eax = R32(c.esi + 0x14u);  // 00180F5B mov eax, [esi+0x14]
    c.edx = R32(c.eax + c.ebx * 1);  // 00180F5E mov edx, [eax+ebx*1]
    c.ecx = R32(c.edi + 0x4u);  // 00180F61 mov ecx, [edi+0x04]
    c.eax = c.eax + c.ebx;  // 00180F64 add eax, ebx
    if (c.edi != c.edx) goto loc_00180F97;  // 00180F68 jnz 0x00180F97
    // 00180F6A lea ebx, [ebx] (filler)
loc_00180F70:
    c.eax = R32(c.esi + 0x14u);  // 00180F70 mov eax, [esi+0x14]
    c.eax = c.eax + c.ebx;  // 00180F73 add eax, ebx
    W32(c.eax, c.ecx);  // 00180F75 mov [eax], ecx
    c.eax = R32(c.esp + 0x1Cu);  // 00180F77 mov eax, [esp+0x1C]
    if (c.eax == 0) goto loc_00180F97;  // 00180F7D jz 0x00180F97
    c.eax = c.eax - 1u;  // 00180F7F dec eax
    W32(c.esp + 0x1Cu, c.eax);  // 00180F80 mov [esp+0x1C], eax
    c.ebx = c.eax * 4;  // 00180F84 lea ebx, [eax*4]
    c.eax = R32(c.esi + 0x14u);  // 00180F8B mov eax, [esi+0x14]
    c.edx = R32(c.eax + c.ebx * 1);  // 00180F8E mov edx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 00180F91 add eax, ebx
    if (c.edi == c.edx) goto loc_00180F70;  // 00180F95 jz 0x00180F70
loc_00180F97:
    c.eax = R32(c.esp + 0x18u);  // 00180F97 mov eax, [esp+0x18]
    c.edi = Pop(c);  // 00180F9B pop edi
    c.esi = Pop(c);  // 00180F9C pop esi
    c.ebp = Pop(c);  // 00180F9D pop ebp
    W32(c.eax, c.ecx);  // 00180F9E mov [eax], ecx
    W8(c.eax + 0x4u, uint8_t(0x1u));  // 00180FA0 mov byte ptr [eax+0x04], 0x01
    c.ebx = Pop(c);  // 00180FA4 pop ebx
    c.ecx = Pop(c);  // 00180FA5 pop ecx
    return Ret(c, 0x8);  // 00180FA6 ret 0x08
loc_00180FA9:
    if (fa >= fb) goto loc_00180FAF;  // 00180FA9 jnb 0x00180FAF
    c.edi = R32(c.edi);  // 00180FAB mov edi, [edi]
    goto loc_00180F39;  // 00180FAD jmp 0x00180F39
loc_00180FAF:
    c.eax = R32(c.esp + 0x18u);  // 00180FAF mov eax, [esp+0x18]
    W32(c.eax, c.edi);  // 00180FB3 mov [eax], edi
    c.edi = Pop(c);  // 00180FB5 pop edi
    c.esi = Pop(c);  // 00180FB6 pop esi
    c.ebp = Pop(c);  // 00180FB7 pop ebp
    W8(c.eax + 0x4u, uint8_t(0x0u));  // 00180FB8 mov byte ptr [eax+0x04], 0x00
    c.ebx = Pop(c);  // 00180FBC pop ebx
    c.ecx = Pop(c);  // 00180FBD pop ecx
    return Ret(c, 0x8);  // 00180FBE ret 0x08
}

// Scr_LinkEntityWaitList (002980F0): (list in EAX, entity in ECX): a new entity wait list for the entity, appended
// to the global list; returns it.
void Scr_LinkEntityWaitList(X86Context& c) {
    W32(c.eax, 0x0u);  // 002980F0 mov dword ptr [eax], 0x00
    W32(c.eax + 0x4u, 0x0u);  // 002980F6 mov dword ptr [eax+0x04], 0x00
    c.edx = R32(c.ecx + 0x224u);  // 002980FD mov edx, [ecx+0x224]
    W32(c.eax + 0x8u, c.edx);  // 00298103 mov [eax+0x08], edx
    W32(c.eax + 0x14u, 0x0u);  // 00298106 mov dword ptr [eax+0x14], 0x00
    W32(c.eax + 0xCu, 0x0u);  // 0029810D mov dword ptr [eax+0x0C], 0x00
    c.ecx = c.eax + 0x14u;  // 00298114 lea ecx, [eax+0x14]
    W32(c.eax + 0x10u, c.ecx);  // 00298117 mov [eax+0x10], ecx
    c.edx = c.eax + 0x10u;  // 0029811A lea edx, [eax+0x10]
    W32(c.eax + 0x18u, c.edx);  // 0029811D mov [eax+0x18], edx
    W32(c.eax + 0x24u, 0x0u);  // 00298120 mov dword ptr [eax+0x24], 0x00
    W32(c.eax + 0x1Cu, 0x0u);  // 00298127 mov dword ptr [eax+0x1C], 0x00
    c.ecx = c.eax + 0x24u;  // 0029812E lea ecx, [eax+0x24]
    W32(c.eax + 0x20u, c.ecx);  // 00298131 mov [eax+0x20], ecx
    c.edx = c.eax + 0x20u;  // 00298134 lea edx, [eax+0x20]
    W32(c.eax + 0x28u, c.edx);  // 00298137 mov [eax+0x28], edx
    W32(c.eax, 0x8DDA90u);  // 0029813A mov dword ptr [eax], 0x8DDA90
    c.ecx = R32(0x8DDA94u);  // 00298140 mov ecx, [0x008DDA94]
    W32(c.eax + 0x4u, c.ecx);  // 00298146 mov [eax+0x04], ecx
    c.edx = R32(0x8DDA94u);  // 00298149 mov edx, [0x008DDA94]
    W32(c.edx, c.eax);  // 0029814F mov [edx], eax
    c.ecx = R32(0x8DDA88u);  // 00298151 mov ecx, [0x008DDA88]
    c.ecx = c.ecx + 1u;  // 00298157 inc ecx
    W32(0x8DDA94u, c.eax);  // 00298158 mov [0x008DDA94], eax
    W32(0x8DDA88u, c.ecx);  // 0029815D mov [0x008DDA88], ecx
    return Ret(c);  // 00298163 ret
}

// VM_EmptyUnused_2A85A0 (002A85A0)
void VM_EmptyUnused_2A85A0(X86Context& c) {
    return Ret(c);  // 002A85A0 ret
}

// VM_EmptyUnused_2A85B0 (002A85B0)
void VM_EmptyUnused_2A85B0(X86Context& c) {
    return Ret(c);  // 002A85B0 ret
}

// Scr_Notify (002B75C0)
// Scr_Notify: queues the notify for the entity (its number +0x224, no value) and runs its script object's handlers.
// eax the handlers' result, or the record (0 when its allocation failed) without them
void Scr_Notify(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(0x95F56Cu);  // 002B75C0 mov ecx, [0x0095F56C]
    Push(c, 0x0u);  // 002B75C6 push 0x00
    Push(c, 0x14u);  // 002B75C8 push 0x14
    CallAt(c, 0x00044850, 0x002B75CF);  // 002B75CA call 0x00044850
    ua = c.eax;
    c.edx = R32(c.esp + 0x4u);  // 002B75D1 mov edx, [esp+0x04]
    if (ua != 0) {  // 002B75D5 jz 0x002B75F9
        c.ecx = R32(c.esi + 0x224u);  // 002B75D7 mov ecx, [esi+0x224]
        W32(c.eax, 0x0u);  // 002B75DD mov dword ptr [eax], 0x00
        W32(c.eax + 0x4u, 0x0u);  // 002B75E3 mov dword ptr [eax+0x04], 0x00
        W32(c.eax + 0x8u, c.edx);  // 002B75EA mov [eax+0x08], edx
        W32(c.eax + 0xCu, c.ecx);  // 002B75ED mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, 0x0u);  // 002B75F0 mov dword ptr [eax+0x10], 0x00
        goto loc_002B75FB;  // 002B75F7 jmp 0x002B75FB
    }
    c.eax = 0u;  // 002B75F9 xor eax, eax
loc_002B75FB:
    W32(c.eax, 0x8DD200u);  // 002B75FB mov dword ptr [eax], 0x8DD200
    c.ecx = R32(0x8DD204u);  // 002B7601 mov ecx, [0x008DD204]
    W32(c.eax + 0x4u, c.ecx);  // 002B7607 mov [eax+0x04], ecx
    W32(c.ecx, c.eax);  // 002B760A mov [ecx], eax
    c.ecx = R32(0x8DD1F8u);  // 002B760C mov ecx, [0x008DD1F8]
    c.ecx = c.ecx + 1u;  // 002B7612 inc ecx
    W32(0x8DD204u, c.eax);  // 002B7613 mov [0x008DD204], eax
    W32(0x8DD1F8u, c.ecx);  // 002B7618 mov [0x008DD1F8], ecx
    c.ecx = R32(c.esi + 0x234u);  // 002B761E mov ecx, [esi+0x234]
    if (c.ecx != 0) {  // 002B7626 jz 0x002B7631
        Push(c, 0x0u);  // 002B7628 push 0x00
        Push(c, c.edx);  // 002B762A push edx
        Push(c, c.esi);  // 002B762B push esi
        CallAt(c, 0x002B6DE0, 0x002B7631);  // 002B762C call 0x002B6DE0
    }
    return Ret(c, 0x4);  // 002B7631 ret 0x04
}

// Scr_FreeTempString (002B80D0): the script string at 0x965CE8 released when it is set and not empty
void Scr_FreeTempString(X86Context& c) {
    c.eax = R32(0x965CE8u);  // 002B80D0 mov eax, [0x00965CE8]
    if (c.eax == 0) goto loc_002B80ED;  // 002B80D7 jz 0x002B80ED
    c.eax = c.eax + 0x6u;  // 002B80D9 add eax, 0x06
    if (c.eax == 0) goto loc_002B80ED;  // 002B80DC jz 0x002B80ED
    if (uint32_t(R8(c.eax)) == 0x0u) goto loc_002B80ED;  // 002B80E1 jz 0x002B80ED
    c.ecx = 0x965CE8u;  // 002B80E3 mov ecx, 0x965CE8
    return Jump(c, 0x0011D660);  // 002B80E8 jmp 0x0011D660
loc_002B80ED:
    return Ret(c);  // 002B80ED ret
}

// Scr_ClearStringSets_CA9C0 (002CA9C0): Scr_ClearStringSets of 0x95FE70 from 0
void Scr_ClearStringSets_CA9C0(X86Context& c) {
    Push(c, c.ebx);  // 002CA9C0 push ebx
    Push(c, 0x0u);  // 002CA9C1 push 0x00
    c.ebx = 0x95FE70u;  // 002CA9C3 mov ebx, 0x95FE70
    CallAt(c, 0x002C5AC0, 0x002CA9CD);  // 002CA9C8 call 0x002C5AC0
    c.ebx = Pop(c);  // 002CA9CD pop ebx
    return Ret(c);  // 002CA9CE ret
}

// Scr_ClearStringSets_CA9D0 (002CA9D0): Scr_ClearStringSets of 0x95FE70 from 0
void Scr_ClearStringSets_CA9D0(X86Context& c) {
    Push(c, c.ebx);  // 002CA9D0 push ebx
    Push(c, 0x0u);  // 002CA9D1 push 0x00
    c.ebx = 0x95FE70u;  // 002CA9D3 mov ebx, 0x95FE70
    CallAt(c, 0x002C5AC0, 0x002CA9DD);  // 002CA9D8 call 0x002C5AC0
    c.ebx = Pop(c);  // 002CA9DD pop ebx
    return Ret(c);  // 002CA9DE ret
}

// ScrField_SetScaleSquared (002F4CA0)
// ScrField_SetScaleSquared (object, -, the value's address): the value, raised to 0 and then to 0x83100c when below
// them, in +0x18 and its square in +0x1c
void ScrField_SetScaleSquared(X86Context& c) {
    c.eax = R32(c.esp + 0xCu);  // 002F4CA0 mov eax, [esp+0x0C]
    c.xmm[0] = X86Xmm{};  // 002F4CA4 xorps xmm0, xmm0
    if (!(c.xmm[0].f[0] > F(c.eax))) {  // 002F4CAA jnbe 0x002F4CB0
        LoadSS(c, 0, R32(c.eax));  // 002F4CAC movss xmm0, dword ptr [eax]
    }
    LoadSS(c, 1, R32(0x83100Cu));  // 002F4CB0 movss xmm1, dword ptr [0x0083100C]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 002F4CBB jbe 0x002F4CC0
        c.xmm[0] = c.xmm[1];  // 002F4CBD movaps xmm0, xmm1
    }
    c.eax = R32(c.esp + 0x4u);  // 002F4CC0 mov eax, [esp+0x04]
    c.xmm[1] = c.xmm[0];  // 002F4CC4 movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002F4CC7 mulss xmm1, xmm0
    W32(c.eax + 0x18u, c.xmm[0].u[0]);  // 002F4CCB movss [eax+0x18], xmm0
    W32(c.eax + 0x1Cu, c.xmm[1].u[0]);  // 002F4CD0 movss [eax+0x1C], xmm1
    return Ret(c);  // 002F4CD5 ret
}

// ScrField_GetTeam (002F4CE0)
// ScrField_GetTeam (entity, _, string): the team's (+4, 1 to 4) name string (0x984cd0 on) set into the script string
void ScrField_GetTeam(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 002F4CE0 mov eax, [esp+0x04]
    c.eax = R32(c.eax + 0x4u);  // 002F4CE4 mov eax, [eax+0x04]
    c.eax = c.eax - 1u;  // 002F4CE7 dec eax
    if (c.eax > 0x3u) goto loc_002F4D2F;  // 002F4CEB jnbe 0x002F4D2F
    switch (R32(c.eax * 4 + 0x2F4D30u)) {  // 002F4CED jmp [eax*4+0x2F4D30]
    case 0x2F4CF4u: goto loc_002F4CF4;
    case 0x2F4D03u: goto loc_002F4D03;
    case 0x2F4D12u: goto loc_002F4D12;
    case 0x2F4D21u: goto loc_002F4D21;
    default: return Jump(c, R32(c.eax * 4 + 0x2F4D30u));
    }
loc_002F4CF4:
    c.ecx = R32(c.esp + 0xCu);  // 002F4CF4 mov ecx, [esp+0x0C]
    Push(c, 0x984CD0u);  // 002F4CF8 push 0x984CD0
    CallAt(c, 0x0011D600, 0x002F4D02);  // 002F4CFD call 0x0011D600
    return Ret(c);  // 002F4D02 ret
loc_002F4D03:
    c.ecx = R32(c.esp + 0xCu);  // 002F4D03 mov ecx, [esp+0x0C]
    Push(c, 0x984CD4u);  // 002F4D07 push 0x984CD4
    CallAt(c, 0x0011D600, 0x002F4D11);  // 002F4D0C call 0x0011D600
    return Ret(c);  // 002F4D11 ret
loc_002F4D12:
    c.ecx = R32(c.esp + 0xCu);  // 002F4D12 mov ecx, [esp+0x0C]
    Push(c, 0x984CD8u);  // 002F4D16 push 0x984CD8
    CallAt(c, 0x0011D600, 0x002F4D20);  // 002F4D1B call 0x0011D600
    return Ret(c);  // 002F4D20 ret
loc_002F4D21:
    c.ecx = R32(c.esp + 0xCu);  // 002F4D21 mov ecx, [esp+0x0C]
    Push(c, 0x984CDCu);  // 002F4D25 push 0x984CDC
    CallAt(c, 0x0011D600, 0x002F4D2F);  // 002F4D2A call 0x0011D600
loc_002F4D2F:
    return Ret(c);  // 002F4D2F ret
}

// ScrField_GetClassName (002F4D50)
// ScrField_GetClassName (entity, _, string): the entity class's (+0x28) name (0x8d3948 table) as the string
void ScrField_GetClassName(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 002F4D50 mov eax, [esp+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 002F4D54 mov ecx, [eax+0x28]
    c.edx = R32(c.ecx * 4 + 0x8D3948u);  // 002F4D57 mov edx, [ecx*4+0x8D3948]
    c.ecx = R32(c.esp + 0xCu);  // 002F4D5E mov ecx, [esp+0x0C]
    Push(c, c.edx);  // 002F4D62 push edx
    CallAt(c, 0x0011DD20, 0x002F4D68);  // 002F4D63 call 0x0011DD20
    return Ret(c);  // 002F4D68 ret
}

// ScrField_GetStateName (002F4D90)
// ScrField_GetStateName (entity, _, string): a state (+0x2c0) from 1 to 22 by its name (0x8d4d08, 16-byte entries),
// another nonzero one as 0x831f70; none leaves the string alone
void ScrField_GetStateName(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 002F4D90 mov eax, [esp+0x04]
    c.eax = R32(c.eax + 0x2C0u);  // 002F4D94 mov eax, [eax+0x2C0]
    if (c.eax == 0) goto loc_002F4DC8;  // 002F4D9C jz 0x002F4DC8
    if (int32_t(c.eax) <= 0) goto loc_002F4DB9;  // 002F4D9E jle 0x002F4DB9
    if (int32_t(c.eax) >= int32_t(0x17u)) goto loc_002F4DB9;  // 002F4DA3 jnl 0x002F4DB9
    c.ecx = R32(c.esp + 0xCu);  // 002F4DA5 mov ecx, [esp+0x0C]
    c.eax = c.eax << 4u;  // 002F4DA9 shl eax, 0x04
    c.eax = R32(c.eax + 0x8D4D08u);  // 002F4DAC mov eax, [eax+0x8D4D08]
    Push(c, c.eax);  // 002F4DB2 push eax
    CallAt(c, 0x0011DD20, 0x002F4DB8);  // 002F4DB3 call 0x0011DD20
    return Ret(c);  // 002F4DB8 ret
loc_002F4DB9:
    c.ecx = R32(c.esp + 0xCu);  // 002F4DB9 mov ecx, [esp+0x0C]
    c.eax = 0x831F70u;  // 002F4DBD mov eax, 0x831F70
    Push(c, c.eax);  // 002F4DC2 push eax
    CallAt(c, 0x0011DD20, 0x002F4DC8);  // 002F4DC3 call 0x0011DD20
loc_002F4DC8:
    return Ret(c);  // 002F4DC8 ret
}

// ScrField_SetFraction (002F4E60)
// ScrField_SetFraction (object, offset, the value's address): the value clamped to 0..0x83eb20 (1) at object+offset
void ScrField_SetFraction(X86Context& c) {
    float fa = 0, fb = 0;
    c.edx = R32(c.esp + 0xCu);  // 002F4E60 mov edx, [esp+0x0C]
    LoadSS(c, 0, R32(c.edx));  // 002F4E64 movss xmm0, dword ptr [edx]
    LoadSS(c, 1, R32(0x83EB20u));  // 002F4E68 movss xmm1, dword ptr [0x0083EB20]
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    c.eax = R32(c.esp + 0x4u);  // 002F4E73 mov eax, [esp+0x04]
    c.ecx = R32(c.esp + 0x8u);  // 002F4E77 mov ecx, [esp+0x08]
    if (!(fa > fb)) {  // 002F4E7B jnbe 0x002F4E85
        c.xmm[1] = X86Xmm{};  // 002F4E7D xorps xmm1, xmm1
        if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_002F4E88;  // 002F4E83 jbe 0x002F4E88
    }
    c.xmm[0] = c.xmm[1];  // 002F4E85 movaps xmm0, xmm1
loc_002F4E88:
    W32(c.eax + c.ecx * 1, c.xmm[0].u[0]);  // 002F4E88 movss [eax+ecx*1], xmm0
    return Ret(c);  // 002F4E8D ret
}

// NameSlot_Add (002F4F90)
// NameSlot_Add (name, value): the first free slot of 0x927170 (52 of {hash, value}) given the name's lower-case
// rotate-left-5 xor hash and the value; none free ends in the debug break (0x42460, a tail jump)
void NameSlot_Add(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 002F4F90 push esi
    c.esi = 0x927170u;  // 002F4F91 mov esi, 0x927170
    c.eax = 0u;  // 002F4F96 xor eax, eax
loc_002F4F98:
    if (R32(c.esi) != 0x0u) {  // 002F4F9B jz 0x002F4FAC
        c.eax = c.eax + 1u;  // 002F4F9D inc eax
        c.esi = c.esi + 0x8u;  // 002F4F9E add esi, 0x08
        if (int32_t(c.eax) < int32_t(0x34u)) goto loc_002F4F98;  // 002F4FA4 jl 0x002F4F98
        c.esi = Pop(c);  // 002F4FA6 pop esi
        return Jump(c, 0x00042460);  // 002F4FA7 jmp 0x00042460
    }
    c.edx = R32(c.esp + 0x8u);  // 002F4FAC mov edx, [esp+0x08]
    c.ecx = 0u;  // 002F4FB0 xor ecx, ecx
    if (c.edx == 0) goto loc_002F4FE4;  // 002F4FB4 jz 0x002F4FE4
    SetLow8(c.eax, uint32_t(R8(c.edx)));  // 002F4FB6 mov al, byte ptr [edx]
    if ((c.eax & 0xFF) == 0) goto loc_002F4FE4;  // 002F4FBA jz 0x002F4FE4
    Push(c, c.edi);  // 002F4FBC push edi
    // 002F4FBD lea ecx, [ecx] (filler)
loc_002F4FC0:
    if (int8_t((c.eax & 0xFF)) < int8_t(0x41u)) goto loc_002F4FCA;  // 002F4FC2 jl 0x002F4FCA
    if (int8_t((c.eax & 0xFF)) > int8_t(0x5Au)) goto loc_002F4FCA;  // 002F4FC6 jnle 0x002F4FCA
    SetLow8(c.eax, (c.eax & 0xFF) + 0x20u);  // 002F4FC8 add al, 0x20
loc_002F4FCA:
    c.edi = c.ecx;  // 002F4FCA mov edi, ecx
    c.edi = c.edi >> 27u;  // 002F4FCC shr edi, 0x1B
    c.ecx = c.ecx << 5u;  // 002F4FCF shl ecx, 0x05
    c.edi = c.edi | c.ecx;  // 002F4FD2 or edi, ecx
    c.eax = uint32_t(int32_t(int8_t((c.eax & 0xFF))));  // 002F4FD4 movsx eax, al
    c.edi = c.edi ^ c.eax;  // 002F4FD7 xor edi, eax
    SetLow8(c.eax, uint32_t(R8(c.edx + 0x1u)));  // 002F4FD9 mov al, byte ptr [edx+0x01]
    c.edx = c.edx + 1u;  // 002F4FDC inc edx
    ua = (c.eax & 0xFF);
    c.ecx = c.edi;  // 002F4FDF mov ecx, edi
    if (ua != 0) goto loc_002F4FC0;  // 002F4FE1 jnz 0x002F4FC0
    c.edi = Pop(c);  // 002F4FE3 pop edi
loc_002F4FE4:
    W32(c.esi, c.ecx);  // 002F4FE4 mov [esi], ecx
    c.ecx = R32(c.esp + 0xCu);  // 002F4FE6 mov ecx, [esp+0x0C]
    W32(c.esi + 0x4u, c.ecx);  // 002F4FEA mov [esi+0x04], ecx
    c.esi = Pop(c);  // 002F4FED pop esi
    return Ret(c);  // 002F4FEE ret
}

// Scr_QueueNotify (002FBE00)
// Scr_Notify by entity handle: the record keeps the handle; the handlers run when the handle names a live entity.
// eax as the game leaves it: the slot, the entity or the handlers' result
void Scr_QueueNotify(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(0x95F56Cu);  // 002FBE00 mov ecx, [0x0095F56C]
    Push(c, c.esi);  // 002FBE06 push esi
    Push(c, 0x0u);  // 002FBE07 push 0x00
    Push(c, 0x14u);  // 002FBE09 push 0x14
    CallAt(c, 0x00044850, 0x002FBE10);  // 002FBE0B call 0x00044850
    ua = c.eax;
    c.esi = R32(c.esp + 0xCu);  // 002FBE12 mov esi, [esp+0x0C]
    c.edx = R32(c.esp + 0x8u);  // 002FBE16 mov edx, [esp+0x08]
    if (ua != 0) {  // 002FBE1A jz 0x002FBE38
        W32(c.eax, 0x0u);  // 002FBE1C mov dword ptr [eax], 0x00
        W32(c.eax + 0x4u, 0x0u);  // 002FBE22 mov dword ptr [eax+0x04], 0x00
        W32(c.eax + 0x8u, c.esi);  // 002FBE29 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edx);  // 002FBE2C mov [eax+0x0C], edx
        W32(c.eax + 0x10u, 0x0u);  // 002FBE2F mov dword ptr [eax+0x10], 0x00
        goto loc_002FBE3A;  // 002FBE36 jmp 0x002FBE3A
    }
    c.eax = 0u;  // 002FBE38 xor eax, eax
loc_002FBE3A:
    W32(c.eax, 0x8DD200u);  // 002FBE3A mov dword ptr [eax], 0x8DD200
    c.ecx = R32(0x8DD204u);  // 002FBE40 mov ecx, [0x008DD204]
    W32(c.eax + 0x4u, c.ecx);  // 002FBE46 mov [eax+0x04], ecx
    W32(c.ecx, c.eax);  // 002FBE49 mov [ecx], eax
    W32(0x8DD204u, c.eax);  // 002FBE4B mov [0x008DD204], eax
    W32(0x8DD1F8u, R32(0x8DD1F8u) + 1u);  // 002FBE50 inc [0x008DD1F8]
    c.eax = c.edx;  // 002FBE56 mov eax, edx
    c.eax = c.eax & 0xFFFu;  // 002FBE58 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FBE90;  // 002FBE62 jnl 0x002FBE90
    c.ecx = R32(c.eax * 8 + 0x97A96Cu);  // 002FBE64 mov ecx, [eax*8+0x97A96C]
    c.edx = c.edx >> 12u;  // 002FBE6B shr edx, 0x0C
    if (c.edx != c.ecx) goto loc_002FBE90;  // 002FBE70 jnz 0x002FBE90
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002FBE72 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002FBE90;  // 002FBE7B jz 0x002FBE90
    c.ecx = R32(c.eax + 0x234u);  // 002FBE7D mov ecx, [eax+0x234]
    if (c.ecx == 0) goto loc_002FBE90;  // 002FBE85 jz 0x002FBE90
    Push(c, 0x0u);  // 002FBE87 push 0x00
    Push(c, c.esi);  // 002FBE89 push esi
    Push(c, c.eax);  // 002FBE8A push eax
    CallAt(c, 0x002B6DE0, 0x002FBE90);  // 002FBE8B call 0x002B6DE0
loc_002FBE90:
    c.esi = Pop(c);  // 002FBE90 pop esi
    return Ret(c);  // 002FBE91 ret
}

// Scr_NotifyLevel (002FBEA0)
// Scr_NotifyLevel (name): the level object's (0x8ddaa2c: list +0x28, set +0x2c) notify of the name (0x2f6670)
void Scr_NotifyLevel(X86Context& c) {
    c.eax = R32(0x8DDA2Cu);  // 002FBEA0 mov eax, [0x008DDA2C]
    c.ecx = c.eax + 0x2Cu;  // 002FBEA5 lea ecx, [eax+0x2C]
    Push(c, c.ecx);  // 002FBEA8 push ecx
    c.ecx = R32(c.eax + 0x28u);  // 002FBEA9 mov ecx, [eax+0x28]
    c.eax = R32(c.esp + 0x8u);  // 002FBEAC mov eax, [esp+0x08]
    CallAt(c, 0x002F6670, 0x002FBEB5);  // 002FBEB0 call 0x002F6670
    return Ret(c);  // 002FBEB5 ret
}

// Scr_EntityNotify (002FBEC0)
// Scr_EntityNotify (handle, name, arg): the handle's entity's script object (+0x230) notified (0x29acb0); the name
// is copied over the handle's argument slot and passed by address. al 0 when there is no object
void Scr_EntityNotify(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002FBEC0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002FBEC4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FBEC6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FBF0F;  // 002FBED0 jnl 0x002FBF0F
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FBED2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FBED9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FBF0F;  // 002FBEDE jnz 0x002FBF0F
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002FBEE0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002FBF0F;  // 002FBEE9 jz 0x002FBF0F
    c.eax = R32(c.eax + 0x230u);  // 002FBEEB mov eax, [eax+0x230]
    if (c.eax == 0) goto loc_002FBF0F;  // 002FBEF3 jz 0x002FBF0F
    c.ecx = R32(c.esp + 0x8u);  // 002FBEF5 mov ecx, [esp+0x08]
    c.edx = R32(c.esp + 0xCu);  // 002FBEF9 mov edx, [esp+0x0C]
    W32(c.esp + 0x4u, c.ecx);  // 002FBEFD mov [esp+0x04], ecx
    Push(c, c.edx);  // 002FBF01 push edx
    c.ecx = c.esp + 0x8u;  // 002FBF02 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 002FBF06 push ecx
    c.edx = c.eax;  // 002FBF07 mov edx, eax
    CallAt(c, 0x0029ACB0, 0x002FBF0E);  // 002FBF09 call 0x0029ACB0
    return Ret(c);  // 002FBF0E ret
loc_002FBF0F:
    SetLow8(c.eax, 0u);  // 002FBF0F xor al, al
    return Ret(c);  // 002FBF11 ret
}

// ScrWaitAny_Check (002FC030)
// ScrWaitAny_Check (ecx the wait, the notify; ret 4): a wait on up to four names (+0x18 on) of the entity (+0x14):
// each not yet seen (bit in +0x28) that the notify (+0x10 bit 7) matches (0x13df0) is either the end (no "all" flag
// +0x2c: done) or marked; all four seen is done too. Done: +0x0c set, the wait's result (+0x10) returned; a gone
// entity: +0x0c set, 3
void ScrWaitAny_Check(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 002FC030 push ecx
    Push(c, c.ebp);  // 002FC031 push ebp
    c.ebp = c.ecx;  // 002FC032 mov ebp, ecx
    c.ecx = R32(c.ebp + 0x14u);  // 002FC034 mov ecx, [ebp+0x14]
    c.eax = c.ecx;  // 002FC037 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FC039 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FC05E;  // 002FC043 jnl 0x002FC05E
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FC045 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FC04C shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FC05E;  // 002FC051 jnz 0x002FC05E
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002FC053 mov eax, [eax*8+0x97A968]
    if (c.eax != 0) goto loc_002FC06C;  // 002FC05C jnz 0x002FC06C
loc_002FC05E:
    W8(c.ebp + 0xCu, uint8_t(0x1u));  // 002FC05E mov byte ptr [ebp+0x0C], 0x01
    c.eax = 0x3u;  // 002FC062 mov eax, 0x03
    c.ebp = Pop(c);  // 002FC067 pop ebp
    c.ecx = Pop(c);  // 002FC068 pop ecx
    return Ret(c, 0x4);  // 002FC069 ret 0x04
loc_002FC06C:
    c.ecx = R32(c.esp + 0xCu);  // 002FC06C mov ecx, [esp+0x0C]
    c.edx = R32(c.ecx + 0x10u);  // 002FC070 mov edx, [ecx+0x10]
    Push(c, c.ebx);  // 002FC073 push ebx
    c.edx = c.edx >> 7u;  // 002FC074 shr edx, 0x07
    ua = (c.edx & 0xFF); ub = 0x1u;
    Push(c, c.esi);  // 002FC07A push esi
    Push(c, c.edi);  // 002FC07B push edi
    if ((ua & ub) == 0) goto loc_002FC0EC;  // 002FC07C jz 0x002FC0EC
    c.eax = R32(c.eax + 0x230u);  // 002FC07E mov eax, [eax+0x230]
    ua = c.eax;
    W32(c.esp + 0x10u, c.eax);  // 002FC086 mov [esp+0x10], eax
    if (ua == 0) goto loc_002FC0EC;  // 002FC08A jz 0x002FC0EC
    c.ecx = 0u;  // 002FC08C xor ecx, ecx
    W32(c.esp + 0x18u, c.ecx);  // 002FC08E mov [esp+0x18], ecx
    c.ebx = c.ebp + 0x18u;  // 002FC092 lea ebx, [ebp+0x18]
    goto loc_002FC0A0;  // 002FC095 jmp 0x002FC0A0
loc_002FC097:
    c.eax = R32(c.esp + 0x10u);  // 002FC097 mov eax, [esp+0x10]
    goto loc_002FC0A0;  // 002FC09B jmp 0x002FC0A0
loc_002FC0A0:
    if (R32(c.ebx) == 0x0u) goto loc_002FC0D1;  // 002FC0A3 jz 0x002FC0D1
    c.edi = R32(c.ebp + 0x28u);  // 002FC0A5 mov edi, [ebp+0x28]
    c.esi = 0x1u;  // 002FC0A8 mov esi, 0x01
    c.esi = c.esi << (c.ecx & 31);  // 002FC0AD shl esi, cl
    if ((c.esi & c.edi) != 0) goto loc_002FC0D1;  // 002FC0B1 jnz 0x002FC0D1
    Push(c, c.ebx);  // 002FC0B3 push ebx
    c.edx = c.eax;  // 002FC0B4 mov edx, eax
    CallAt(c, 0x00013DF0, 0x002FC0BB);  // 002FC0B6 call 0x00013DF0
    if ((c.eax & 0xFF) == 0) goto loc_002FC0D1;  // 002FC0BD jz 0x002FC0D1
    SetLow8(c.eax, uint32_t(R8(c.ebp + 0x2Cu)));  // 002FC0BF mov al, byte ptr [ebp+0x2C]
    if ((c.eax & 0xFF) == 0) goto loc_002FC0F6;  // 002FC0C4 jz 0x002FC0F6
    c.edi = c.edi | c.esi;  // 002FC0C6 or edi, esi
    W32(c.ebp + 0x28u, c.edi);  // 002FC0C8 mov [ebp+0x28], edi
    W32(c.ebx, 0x0u);  // 002FC0CB mov dword ptr [ebx], 0x00
loc_002FC0D1:
    c.ecx = R32(c.esp + 0x18u);  // 002FC0D1 mov ecx, [esp+0x18]
    c.ecx = c.ecx + 1u;  // 002FC0D5 inc ecx
    c.ebx = c.ebx + 0x4u;  // 002FC0D6 add ebx, 0x04
    ua = c.ecx; ub = 0x4u;
    W32(c.esp + 0x18u, c.ecx);  // 002FC0DC mov [esp+0x18], ecx
    if (int32_t(ua) < int32_t(ub)) goto loc_002FC097;  // 002FC0E0 jl 0x002FC097
    c.eax = R32(c.ebp + 0x28u);  // 002FC0E2 mov eax, [ebp+0x28]
    c.eax = c.eax & 0xFu;  // 002FC0E5 and eax, 0x0F
    if ((c.eax & 0xFF) == 0xFu) goto loc_002FC0F6;  // 002FC0EA jz 0x002FC0F6
loc_002FC0EC:
    c.edi = Pop(c);  // 002FC0EC pop edi
    c.esi = Pop(c);  // 002FC0ED pop esi
    c.ebx = Pop(c);  // 002FC0EE pop ebx
    c.eax = 0u;  // 002FC0EF xor eax, eax
    c.ebp = Pop(c);  // 002FC0F1 pop ebp
    c.ecx = Pop(c);  // 002FC0F2 pop ecx
    return Ret(c, 0x4);  // 002FC0F3 ret 0x04
loc_002FC0F6:
    c.eax = R32(c.ebp + 0x10u);  // 002FC0F6 mov eax, [ebp+0x10]
    c.edi = Pop(c);  // 002FC0F9 pop edi
    c.esi = Pop(c);  // 002FC0FA pop esi
    c.ebx = Pop(c);  // 002FC0FB pop ebx
    W8(c.ebp + 0xCu, uint8_t(0x1u));  // 002FC0FC mov byte ptr [ebp+0x0C], 0x01
    c.ebp = Pop(c);  // 002FC100 pop ebp
    c.ecx = Pop(c);  // 002FC101 pop ecx
    return Ret(c, 0x4);  // 002FC102 ret 0x04
}

// ScrWaitOne_Check (002FC1B0)
// ScrWaitOne_Check (ecx the wait, the notify; ret 4): a wait on one name (+0x18) of the entity (+0x14): the notify
// (+0x10 bit 7) matching it (0x13df0, the name copied over the argument) ends the wait (+0x0c set, its result +0x10);
// a gone entity: +0x0c set, 3
void ScrWaitOne_Check(X86Context& c) {
    Push(c, c.esi);  // 002FC1B0 push esi
    c.esi = c.ecx;  // 002FC1B1 mov esi, ecx
    c.ecx = R32(c.esi + 0x14u);  // 002FC1B3 mov ecx, [esi+0x14]
    c.eax = c.ecx;  // 002FC1B6 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FC1B8 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FC1DD;  // 002FC1C2 jnl 0x002FC1DD
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FC1C4 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FC1CB shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FC1DD;  // 002FC1D0 jnz 0x002FC1DD
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002FC1D2 mov eax, [eax*8+0x97A968]
    if (c.eax != 0) goto loc_002FC1EA;  // 002FC1DB jnz 0x002FC1EA
loc_002FC1DD:
    W8(c.esi + 0xCu, uint8_t(0x1u));  // 002FC1DD mov byte ptr [esi+0x0C], 0x01
    c.eax = 0x3u;  // 002FC1E1 mov eax, 0x03
    c.esi = Pop(c);  // 002FC1E6 pop esi
    return Ret(c, 0x4);  // 002FC1E7 ret 0x04
loc_002FC1EA:
    c.ecx = R32(c.esp + 0x8u);  // 002FC1EA mov ecx, [esp+0x08]
    c.edx = R32(c.ecx + 0x10u);  // 002FC1EE mov edx, [ecx+0x10]
    c.edx = c.edx >> 7u;  // 002FC1F1 shr edx, 0x07
    if (((c.edx & 0xFF) & 0x1u) == 0) goto loc_002FC225;  // 002FC1F7 jz 0x002FC225
    c.eax = R32(c.eax + 0x230u);  // 002FC1F9 mov eax, [eax+0x230]
    if (c.eax == 0) goto loc_002FC225;  // 002FC201 jz 0x002FC225
    c.ecx = R32(c.esi + 0x18u);  // 002FC203 mov ecx, [esi+0x18]
    c.edx = c.esp + 0x8u;  // 002FC206 lea edx, [esp+0x08]
    Push(c, c.edx);  // 002FC20A push edx
    c.edx = c.eax;  // 002FC20B mov edx, eax
    W32(c.esp + 0xCu, c.ecx);  // 002FC20D mov [esp+0x0C], ecx
    CallAt(c, 0x00013DF0, 0x002FC216);  // 002FC211 call 0x00013DF0
    if ((c.eax & 0xFF) == 0) goto loc_002FC225;  // 002FC218 jz 0x002FC225
    c.eax = R32(c.esi + 0x10u);  // 002FC21A mov eax, [esi+0x10]
    W8(c.esi + 0xCu, uint8_t(0x1u));  // 002FC21D mov byte ptr [esi+0x0C], 0x01
    c.esi = Pop(c);  // 002FC221 pop esi
    return Ret(c, 0x4);  // 002FC222 ret 0x04
loc_002FC225:
    c.eax = 0u;  // 002FC225 xor eax, eax
    c.esi = Pop(c);  // 002FC227 pop esi
    return Ret(c, 0x4);  // 002FC228 ret 0x04
}

// ScrWait_Destruct (002FC230)
// ScrWait_Destruct (esi the wait): vtable 0x831800; a wait still listed (+0x1c) is unlinked from its entity's
// script object's list (count +0x1c) when the entity is still there, and its node given back to the pool 0x95f498;
// then the base vtable 0x8317e4
void ScrWait_Destruct(X86Context& c) {
    uint32_t ua = 0;
    c.edx = R32(c.esi + 0x1Cu);  // 002FC230 mov edx, [esi+0x1C]
    ua = c.edx;
    W32(c.esi, 0x831800u);  // 002FC235 mov dword ptr [esi], 0x831800
    if (ua == 0) goto loc_002FC294;  // 002FC23B jz 0x002FC294
    c.ecx = R32(c.esi + 0x14u);  // 002FC23D mov ecx, [esi+0x14]
    c.eax = c.ecx;  // 002FC240 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FC242 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FC285;  // 002FC24C jnl 0x002FC285
    Push(c, c.edi);  // 002FC24E push edi
    c.edi = R32(c.eax * 8 + 0x97A96Cu);  // 002FC24F mov edi, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FC256 shr ecx, 0x0C
    if (c.ecx != c.edi) goto loc_002FC284;  // 002FC25B jnz 0x002FC284
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002FC25D mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002FC284;  // 002FC266 jz 0x002FC284
    c.eax = R32(c.eax + 0x230u);  // 002FC268 mov eax, [eax+0x230]
    if (c.eax == 0) goto loc_002FC284;  // 002FC270 jz 0x002FC284
    c.ecx = R32(c.edx);  // 002FC272 mov ecx, [edx]
    c.edi = R32(c.edx + 0x4u);  // 002FC274 mov edi, [edx+0x04]
    W32(c.ecx + 0x4u, c.edi);  // 002FC277 mov [ecx+0x04], edi
    c.ecx = R32(c.edx + 0x4u);  // 002FC27A mov ecx, [edx+0x04]
    c.edx = R32(c.edx);  // 002FC27D mov edx, [edx]
    W32(c.ecx, c.edx);  // 002FC27F mov [ecx], edx
    W32(c.eax + 0x1Cu, R32(c.eax + 0x1Cu) - 1u);  // 002FC281 dec [eax+0x1C]
loc_002FC284:
    c.edi = Pop(c);  // 002FC284 pop edi
loc_002FC285:
    c.eax = R32(c.esi + 0x1Cu);  // 002FC285 mov eax, [esi+0x1C]
    c.ecx = R32(0x95F498u);  // 002FC288 mov ecx, [0x0095F498]
    Push(c, c.eax);  // 002FC28E push eax
    CallAt(c, 0x00044910, 0x002FC294);  // 002FC28F call 0x00044910
loc_002FC294:
    W32(c.esi, 0x8317E4u);  // 002FC294 mov dword ptr [esi], 0x8317E4
    return Ret(c);  // 002FC29A ret
}

// ScrObject_HasWait (002FC3C0)
// ScrObject_HasWait (edx the script object, esi the wait's owner): a listed wait (+0x1c list, head +0x20) of kind 3
// (+0x0c) for the owner (+0x14). Returns al
void ScrObject_HasWait(X86Context& c) {
    c.eax = R32(c.edx + 0x1Cu);  // 002FC3C0 mov eax, [edx+0x1C]
    if (c.eax != 0) {  // 002FC3C5 jz 0x002FC3CB
        c.ecx = R32(c.eax);  // 002FC3C7 mov ecx, [eax]
        goto loc_002FC3CD;  // 002FC3C9 jmp 0x002FC3CD
    }
    c.ecx = 0u;  // 002FC3CB xor ecx, ecx
loc_002FC3CD:
    c.edx = c.edx + 0x20u;  // 002FC3CD add edx, 0x20
    if (c.eax == c.edx) goto loc_002FC3F2;  // 002FC3D2 jz 0x002FC3F2
    if (c.ecx == 0) goto loc_002FC3F2;  // 002FC3D6 jz 0x002FC3F2
    c.edx = 0x3u;  // 002FC3D8 mov edx, 0x03
    // 002FC3DD lea ecx, [ecx] (filler)
loc_002FC3E0:
    if (R32(c.eax + 0xCu) == c.edx) {  // 002FC3E3 jnz 0x002FC3EA
        if (R32(c.eax + 0x14u) == c.esi) goto loc_002FC3F5;  // 002FC3E8 jz 0x002FC3F5
    }
    c.eax = c.ecx;  // 002FC3EA mov eax, ecx
    c.ecx = R32(c.ecx);  // 002FC3EC mov ecx, [ecx]
    if (c.ecx != 0) goto loc_002FC3E0;  // 002FC3F0 jnz 0x002FC3E0
loc_002FC3F2:
    SetLow8(c.eax, 0u);  // 002FC3F2 xor al, al
    return Ret(c);  // 002FC3F4 ret
loc_002FC3F5:
    SetLow8(c.eax, 0x1u);  // 002FC3F5 mov al, 0x01
    return Ret(c);  // 002FC3F7 ret
}

// ScrObject_RunWaits (002FC440)
// ScrObject_RunWaits (esi the script object): with its entity (+0x08) there and not frozen (+0x10 bit 6), each
// listed wait (+0x1c, head +0x20) checked through its virtual (+4): 2 or 3 mark the object's flags (+0x10: 3 sets 8
// and 0x40; both set 4 and clear 0x10); a finished wait (+0x0c) is unlinked (count +0x18) and deleted. A gone or
// frozen entity sets 0x40 and 8, and 4 unless bit 0 is set
void ScrObject_RunWaits(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esi + 0x8u);  // 002FC440 mov ecx, [esi+0x08]
    c.eax = c.ecx;  // 002FC443 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FC445 and eax, 0xFFF
    c.esp = c.esp - 0x8u;  // 002FC44A sub esp, 0x08
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FC517;  // 002FC452 jnl 0x002FC517
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FC458 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FC45F shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FC517;  // 002FC464 jnz 0x002FC517
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002FC46A mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002FC517;  // 002FC473 jz 0x002FC517
    c.eax = R32(c.esi + 0x10u);  // 002FC479 mov eax, [esi+0x10]
    c.eax = c.eax >> 6u;  // 002FC47C shr eax, 0x06
    if (((c.eax & 0xFF) & 0x1u) != 0) goto loc_002FC517;  // 002FC481 jnz 0x002FC517
    Push(c, c.ebx);  // 002FC487 push ebx
    Push(c, c.ebp);  // 002FC488 push ebp
    c.ebp = R32(c.esi + 0x1Cu);  // 002FC489 mov ebp, [esi+0x1C]
    if (c.ebp != 0) {  // 002FC48E jz 0x002FC495
        c.ebx = R32(c.ebp);  // 002FC490 mov ebx, [ebp]
        goto loc_002FC497;  // 002FC493 jmp 0x002FC497
    }
    c.ebx = 0u;  // 002FC495 xor ebx, ebx
loc_002FC497:
    c.ecx = c.esi + 0x20u;  // 002FC497 lea ecx, [esi+0x20]
    if (c.ebp == c.ecx) goto loc_002FC511;  // 002FC49C jz 0x002FC511
    if (c.ebx == 0) goto loc_002FC511;  // 002FC4A0 jz 0x002FC511
    Push(c, c.edi);  // 002FC4A2 push edi
loc_002FC4A3:
    ua = c.ebx;
    c.eax = c.ebp;  // 002FC4A5 mov eax, ebp
    c.ecx = c.ebx;  // 002FC4A7 mov ecx, ebx
    if (ua != 0) {  // 002FC4A9 jz 0x002FC4AF
        c.ebp = c.ebx;  // 002FC4AB mov ebp, ebx
        c.ebx = R32(c.ebx);  // 002FC4AD mov ebx, [ebx]
    }
    c.edx = R32(c.eax - 0x4u);  // 002FC4AF mov edx, [eax-0x04]
    c.edi = c.eax - 0x4u;  // 002FC4B2 lea edi, [eax-0x04]
    W32(c.esp + 0x10u, c.ecx);  // 002FC4B5 mov [esp+0x10], ecx
    Push(c, c.esi);  // 002FC4B9 push esi
    c.ecx = c.edi;  // 002FC4BA mov ecx, edi
    CallAt(c, R32(c.edx + 0x4u), 0x002FC4BF);  // 002FC4BC call [edx+0x04]
    ua = c.eax; ub = 0x2u;
    c.eax = c.eax - 0x2u;  // 002FC4BF sub eax, 0x02
    if (ua != ub) {  // 002FC4C2 jz 0x002FC4D8
        c.eax = c.eax - 1u;  // 002FC4C4 dec eax
        if (c.eax != 0) goto loc_002FC4E9;  // 002FC4C5 jnz 0x002FC4E9
        c.ecx = R32(c.esi + 0x10u);  // 002FC4C7 mov ecx, [esi+0x10]
        c.ecx = c.ecx | 0x8u;  // 002FC4CA or ecx, 0x08
        c.eax = c.ecx;  // 002FC4CD mov eax, ecx
        c.eax = c.eax | 0x40u;  // 002FC4CF or eax, 0x40
        W32(c.esi + 0x10u, c.ecx);  // 002FC4D2 mov [esi+0x10], ecx
        W32(c.esi + 0x10u, c.eax);  // 002FC4D5 mov [esi+0x10], eax
    }
    c.ecx = R32(c.esi + 0x10u);  // 002FC4D8 mov ecx, [esi+0x10]
    c.ecx = c.ecx | 0x4u;  // 002FC4DB or ecx, 0x04
    c.eax = c.ecx;  // 002FC4DE mov eax, ecx
    c.eax = c.eax & 0xFFFFFFEFu;  // 002FC4E0 and eax, 0xFFFFFFEF
    W32(c.esi + 0x10u, c.ecx);  // 002FC4E3 mov [esi+0x10], ecx
    W32(c.esi + 0x10u, c.eax);  // 002FC4E6 mov [esi+0x10], eax
loc_002FC4E9:
    SetLow8(c.eax, uint32_t(R8(c.edi + 0xCu)));  // 002FC4E9 mov al, byte ptr [edi+0x0C]
    if ((c.eax & 0xFF) != 0) {  // 002FC4EE jz 0x002FC50C
        c.eax = R32(c.edi + 0x4u);  // 002FC4F0 mov eax, [edi+0x04]
        c.ecx = R32(c.edi + 0x8u);  // 002FC4F3 mov ecx, [edi+0x08]
        W32(c.eax + 0x4u, c.ecx);  // 002FC4F6 mov [eax+0x04], ecx
        c.edx = R32(c.edi + 0x8u);  // 002FC4F9 mov edx, [edi+0x08]
        c.eax = R32(c.edi + 0x4u);  // 002FC4FC mov eax, [edi+0x04]
        W32(c.edx, c.eax);  // 002FC4FF mov [edx], eax
        W32(c.esi + 0x18u, R32(c.esi + 0x18u) - 1u);  // 002FC501 dec [esi+0x18]
        c.edx = R32(c.edi);  // 002FC504 mov edx, [edi]
        Push(c, 0x1u);  // 002FC506 push 0x01
        c.ecx = c.edi;  // 002FC508 mov ecx, edi
        CallAt(c, R32(c.edx), 0x002FC50C);  // 002FC50A call [edx]
    }
    if (c.ebx != 0) goto loc_002FC4A3;  // 002FC50E jnz 0x002FC4A3
    c.edi = Pop(c);  // 002FC510 pop edi
loc_002FC511:
    c.ebp = Pop(c);  // 002FC511 pop ebp
    c.ebx = Pop(c);  // 002FC512 pop ebx
loc_002FC513:
    c.esp = c.esp + 0x8u;  // 002FC513 add esp, 0x08
    return Ret(c);  // 002FC516 ret
loc_002FC517:
    c.edx = R32(c.esi + 0x10u);  // 002FC517 mov edx, [esi+0x10]
    c.edx = c.edx | 0x40u;  // 002FC51A or edx, 0x40
    c.ecx = c.edx;  // 002FC51D mov ecx, edx
    c.ecx = c.ecx | 0x8u;  // 002FC51F or ecx, 0x08
    SetLow8(c.eax, (c.ecx & 0xFF));  // 002FC522 mov al, cl
    ua = (c.eax & 0xFF); ub = 0x1u;
    W32(c.esi + 0x10u, c.edx);  // 002FC526 mov [esi+0x10], edx
    W32(c.esi + 0x10u, c.ecx);  // 002FC529 mov [esi+0x10], ecx
    if ((ua & ub) != 0) goto loc_002FC513;  // 002FC52C jnz 0x002FC513
    c.eax = c.ecx;  // 002FC52E mov eax, ecx
    c.eax = c.eax | 0x4u;  // 002FC530 or eax, 0x04
    W32(c.esi + 0x10u, c.eax);  // 002FC533 mov [esi+0x10], eax
    c.esp = c.esp + 0x8u;  // 002FC536 add esp, 0x08
    return Ret(c);  // 002FC539 ret
}

// ScrString_GetFieldIndex (002FD3C0)
// ScrString_GetFieldIndex (string, _, out): a string id's (+0x48: block in the top 7 bits, entry in the low 9) entry
// in the string table (0x95f4f4 blocks +8, entries +0x10, 128 bytes each); the id written out when it has one, else 0
void ScrString_GetFieldIndex(X86Context& c) {
    uint32_t ua = 0;
    c.edx = R32(c.esp + 0x4u);  // 002FD3C0 mov edx, [esp+0x04]
    SetLow16(c.eax, uint32_t(R16(c.edx + 0x48u)));  // 002FD3C4 mov ax, word ptr [edx+0x48]
    ua = (c.eax & 0xFFFF);
    Push(c, c.esi);  // 002FD3CB push esi
    if (ua == 0) goto loc_002FD40E;  // 002FD3CC jz 0x002FD40E
    if ((c.eax & 0xFFFF) == 0xFFFFu) goto loc_002FD40E;  // 002FD3D2 jz 0x002FD40E
    c.esi = R32(0x95F4F4u);  // 002FD3D4 mov esi, [0x0095F4F4]
    c.ecx = 0u;  // 002FD3DA xor ecx, ecx
    SetLow16(c.ecx, (c.eax & 0xFFFF));  // 002FD3DC mov cx, ax
    SetLow16(c.ecx, (c.ecx & 0xFFFF) >> 9u);  // 002FD3DF shr cx, 0x09
    c.ecx = c.ecx - 1u;  // 002FD3E3 dec ecx
    c.ecx = (c.ecx & 0xFFFF);  // 002FD3E4 movzx ecx, cx
    c.ecx = R32(c.esi + c.ecx * 4 + 0x8u);  // 002FD3E7 mov ecx, [esi+ecx*4+0x08]
    if (c.ecx == 0) goto loc_002FD40E;  // 002FD3ED jz 0x002FD40E
    c.esi = R32(c.ecx + 0x10u);  // 002FD3EF mov esi, [ecx+0x10]
    c.eax = c.eax & 0x1FFu;  // 002FD3F2 and eax, 0x1FF
    c.eax = c.eax << 7u;  // 002FD3F7 shl eax, 0x07
    c.eax = c.eax + c.esi;  // 002FD3FA add eax, esi
    ua = c.eax;
    W32(c.esp + 0x8u, c.eax);  // 002FD3FC mov [esp+0x08], eax
    if (ua == 0) goto loc_002FD40E;  // 002FD400 jz 0x002FD40E
    c.edx = uint32_t(R16(c.edx + 0x48u));  // 002FD402 movzx edx, word ptr [edx+0x48]
    c.eax = R32(c.esp + 0x10u);  // 002FD406 mov eax, [esp+0x10]
    W32(c.eax, c.edx);  // 002FD40A mov [eax], edx
    c.esi = Pop(c);  // 002FD40C pop esi
    return Ret(c);  // 002FD40D ret
loc_002FD40E:
    c.ecx = R32(c.esp + 0x10u);  // 002FD40E mov ecx, [esp+0x10]
    W32(c.ecx, 0x0u);  // 002FD412 mov dword ptr [ecx], 0x00
    c.esi = Pop(c);  // 002FD418 pop esi
    return Ret(c);  // 002FD419 ret
}

// Scr_LevelNameIndexLookup (002FD840)
// Scr_LevelNameIndexLookup (name string): the name's text looked up in the level's name map (its +0x18, the map at
// +8; the key passed through the argument slot), and the table entry (+0x14) at the index found, at index 0 when it
// is out of range; 0 when there is no map or the name is not in it
void Scr_LevelNameIndexLookup(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.esp + 0x4u);  // 002FD840 mov eax, [esp+0x04]
    c.eax = R32(c.eax);  // 002FD844 mov eax, [eax]
    if (c.eax != 0) {  // 002FD848 jz 0x002FD84F
        c.eax = c.eax + 0x6u;  // 002FD84A add eax, 0x06
        goto loc_002FD851;  // 002FD84D jmp 0x002FD851
    }
    c.eax = 0u;  // 002FD84F xor eax, eax
loc_002FD851:
    c.ecx = R32(0x95F638u);  // 002FD851 mov ecx, [0x0095F638]
    Push(c, c.esi);  // 002FD857 push esi
    c.esi = R32(c.ecx + 0x18u);  // 002FD858 mov esi, [ecx+0x18]
    if (c.esi != 0) {  // 002FD85D jz 0x002FD876
        Push(c, c.ebx);  // 002FD85F push ebx
        c.edx = c.esp + 0xCu;  // 002FD860 lea edx, [esp+0x0C]
        Push(c, c.edx);  // 002FD864 push edx
        c.ebx = c.esi + 0x8u;  // 002FD865 lea ebx, [esi+0x08]
        W32(c.esp + 0x10u, c.eax);  // 002FD868 mov [esp+0x10], eax
        CallAt(c, 0x000249A0, 0x002FD871);  // 002FD86C call 0x000249A0
        ua = c.eax;
        c.ebx = Pop(c);  // 002FD873 pop ebx
        if (ua != 0) goto loc_002FD87A;  // 002FD874 jnz 0x002FD87A
    }
    c.eax = 0u;  // 002FD876 xor eax, eax
    c.esi = Pop(c);  // 002FD878 pop esi
    return Ret(c);  // 002FD879 ret
loc_002FD87A:
    c.eax = R32(c.eax);  // 002FD87A mov eax, [eax]
    if (c.eax >= R32(c.esi + 0x10u)) {  // 002FD87F jb 0x002FD883
        c.eax = 0u;  // 002FD881 xor eax, eax
    }
    c.ecx = R32(c.esi + 0x14u);  // 002FD883 mov ecx, [esi+0x14]
    c.eax = R32(c.ecx + c.eax * 4);  // 002FD886 mov eax, [ecx+eax*4]
    c.esi = Pop(c);  // 002FD889 pop esi
    return Ret(c);  // 002FD88A ret
}

// Scr_GetCvarValue (002FDA90)
// Scr_GetCvarValue (name): the cvar's +0x20 (0x299710 finds it), or 0 when there is none
void Scr_GetCvarValue(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 002FDA90 mov eax, [esp+0x04]
    Push(c, c.eax);  // 002FDA94 push eax
    CallAt(c, 0x00299710, 0x002FDA9A);  // 002FDA95 call 0x00299710
    c.esp = c.esp + 0x4u;  // 002FDA9A add esp, 0x04
    if (c.eax == 0) {  // 002FDA9F jnz 0x002FDAA2
        return Ret(c);  // 002FDAA1 ret
    }
    c.eax = R32(c.eax + 0x20u);  // 002FDAA2 mov eax, [eax+0x20]
    return Ret(c);  // 002FDAA5 ret
}

// Scr_GetCvarString (002FDAB0)
// Scr_GetCvarString (string, cvar name): the string set to the cvar's text (its first 127 characters, through a buffer
// on the stack), or to "" when there is no such cvar
void Scr_GetCvarString(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 002FDAB0 mov eax, [esp+0x08]
    c.esp = c.esp - 0x80u;  // 002FDAB4 sub esp, 0x80
    Push(c, c.eax);  // 002FDABA push eax
    CallAt(c, 0x00299710, 0x002FDAC0);  // 002FDABB call 0x00299710
    c.esp = c.esp + 0x4u;  // 002FDAC0 add esp, 0x04
    if (c.eax == 0) {  // 002FDAC5 jnz 0x002FDAE1
        c.ecx = R32(c.esp + 0x84u);  // 002FDAC7 mov ecx, [esp+0x84]
        W8(c.esp, uint8_t((c.eax & 0xFF)));  // 002FDACE mov byte ptr [esp], al
        c.eax = c.esp;  // 002FDAD1 lea eax, [esp]
        Push(c, c.eax);  // 002FDAD4 push eax
        CallAt(c, 0x0011DD20, 0x002FDADA);  // 002FDAD5 call 0x0011DD20
        c.esp = c.esp + 0x80u;  // 002FDADA add esp, 0x80
        return Ret(c);  // 002FDAE0 ret
    }
    c.ecx = R32(c.eax + 0x4u);  // 002FDAE1 mov ecx, [eax+0x04]
    Push(c, 0x7Fu);  // 002FDAE4 push 0x7F
    Push(c, c.ecx);  // 002FDAE6 push ecx
    c.edx = c.esp + 0x8u;  // 002FDAE7 lea edx, [esp+0x08]
    Push(c, c.edx);  // 002FDAEB push edx
    CallAt(c, 0x001EED80, 0x002FDAF1);  // 002FDAEC call 0x001EED80
    c.ecx = R32(c.esp + 0x90u);  // 002FDAF1 mov ecx, [esp+0x90]
    c.esp = c.esp + 0xCu;  // 002FDAF8 add esp, 0x0C
    c.eax = c.esp;  // 002FDAFB lea eax, [esp]
    Push(c, c.eax);  // 002FDAFE push eax
    W8(c.esp + 0x83u, uint8_t(0x0u));  // 002FDAFF mov byte ptr [esp+0x83], 0x00
    CallAt(c, 0x0011DD20, 0x002FDB0C);  // 002FDB07 call 0x0011DD20
    c.esp = c.esp + 0x80u;  // 002FDB0C add esp, 0x80
    return Ret(c);  // 002FDB12 ret
}

// Scr_VehicleCall (002FDB20)
// Scr_VehicleCall (handle, a, b): the handle's entity's vehicle (+0x234) passed (edx) to 0x2b6e50 with a and b; al 0
// when there is none
void Scr_VehicleCall(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002FDB20 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002FDB24 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FDB26 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FDB67;  // 002FDB30 jnl 0x002FDB67
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FDB32 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FDB39 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FDB67;  // 002FDB3E jnz 0x002FDB67
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002FDB40 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002FDB67;  // 002FDB49 jz 0x002FDB67
    c.eax = R32(c.eax + 0x234u);  // 002FDB4B mov eax, [eax+0x234]
    if (c.eax == 0) goto loc_002FDB67;  // 002FDB53 jz 0x002FDB67
    c.ecx = R32(c.esp + 0xCu);  // 002FDB55 mov ecx, [esp+0x0C]
    c.edx = R32(c.esp + 0x8u);  // 002FDB59 mov edx, [esp+0x08]
    Push(c, c.ecx);  // 002FDB5D push ecx
    Push(c, c.edx);  // 002FDB5E push edx
    c.edx = c.eax;  // 002FDB5F mov edx, eax
    CallAt(c, 0x002B6E50, 0x002FDB66);  // 002FDB61 call 0x002B6E50
    return Ret(c);  // 002FDB66 ret
loc_002FDB67:
    SetLow8(c.eax, 0u);  // 002FDB67 xor al, al
    return Ret(c);  // 002FDB69 ret
}

// Scr_GetCurrentThreadHandle (002FDBF0)
// the running thread's handle (+0x14), given one from the handle pool (0x000147e0, eax the pool, ebx the slot it
// fills) on first use; 0 when no thread runs. The pool call gets the game's frame.
void Scr_GetCurrentThreadHandle(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 002FDBF0 push ecx
    Push(c, c.esi);  // 002FDBF1 push esi
    c.esi = R32(0x8DDA2Cu);  // 002FDBF2 mov esi, [0x008DDA2C]
    if (c.esi != 0) {  // 002FDBFA jz 0x002FDC33
        c.eax = R32(c.esi + 0x14u);  // 002FDBFC mov eax, [esi+0x14]
        if (c.eax == 0) {  // 002FDC01 jnz 0x002FDC2D
            Push(c, c.ebx);  // 002FDC03 push ebx
            c.ebx = c.esp + 0x8u;  // 002FDC04 lea ebx, [esp+0x08]
            c.eax = 0x8DD208u;  // 002FDC08 mov eax, 0x8DD208
            CallAt(c, 0x000147E0, 0x002FDC12);  // 002FDC0D call 0x000147E0
            c.ecx = R32(c.eax);  // 002FDC12 mov ecx, [eax]
            c.eax = c.ecx;  // 002FDC14 mov eax, ecx
            c.eax = c.eax & 0xFFu;  // 002FDC16 and eax, 0xFF
            ua = c.eax; ub = 0x100u;
            c.ebx = Pop(c);  // 002FDC20 pop ebx
            if (int32_t(ua) < int32_t(ub)) {  // 002FDC21 jnl 0x002FDC2A
                W32(c.eax * 8 + 0x8DD228u, c.esi);  // 002FDC23 mov [eax*8+0x8DD228], esi
            }
            W32(c.esi + 0x14u, c.ecx);  // 002FDC2A mov [esi+0x14], ecx
        }
        c.eax = R32(c.esi + 0x14u);  // 002FDC2D mov eax, [esi+0x14]
        c.esi = Pop(c);  // 002FDC30 pop esi
        c.ecx = Pop(c);  // 002FDC31 pop ecx
        return Ret(c);  // 002FDC32 ret
    }
    c.eax = 0u;  // 002FDC33 xor eax, eax
    c.esi = Pop(c);  // 002FDC35 pop esi
    c.ecx = Pop(c);  // 002FDC36 pop ecx
    return Ret(c);  // 002FDC37 ret
}

// ScrThread_Create (002FDC40)
// ScrThread_Create (_, _, _, a, b, keep): a script thread object (0x34 bytes from the pool 0x95f488: {a, b} at +8,
// flags +0x10 bit 0, an empty wait list +0x1c..+0x24) put on a thread list (vtable/list head, count); with keep, a
// handle from the handle table 0x8dd208 written over keep's argument and the thread put in its slot. Returns the
// thread's handle (+0x14)
void ScrThread_Create(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(0x95F488u);  // 002FDC40 mov ecx, [0x0095F488]
    Push(c, c.ebx);  // 002FDC46 push ebx
    Push(c, c.esi);  // 002FDC47 push esi
    c.ebx = 0u;  // 002FDC48 xor ebx, ebx
    Push(c, c.ebx);  // 002FDC4A push ebx
    Push(c, 0x34u);  // 002FDC4B push 0x34
    CallAt(c, 0x00044850, 0x002FDC52);  // 002FDC4D call 0x00044850
    if (c.eax != c.ebx) {  // 002FDC54 jz 0x002FDC8E
        c.ecx = R32(c.esp + 0x18u);  // 002FDC56 mov ecx, [esp+0x18]
        c.edx = R32(c.esp + 0x1Cu);  // 002FDC5A mov edx, [esp+0x1C]
        W32(c.eax, c.ebx);  // 002FDC5E mov [eax], ebx
        W32(c.eax + 0x4u, c.ebx);  // 002FDC60 mov [eax+0x04], ebx
        W32(c.eax + 0x8u, c.ecx);  // 002FDC63 mov [eax+0x08], ecx
        W32(c.eax + 0xCu, c.edx);  // 002FDC66 mov [eax+0x0C], edx
        W32(c.eax + 0x10u, c.ebx);  // 002FDC69 mov [eax+0x10], ebx
        W32(c.eax + 0x14u, c.ebx);  // 002FDC6C mov [eax+0x14], ebx
        c.ecx = c.eax + 0x20u;  // 002FDC6F lea ecx, [eax+0x20]
        W32(c.eax + 0x1Cu, c.ecx);  // 002FDC72 mov [eax+0x1C], ecx
        W32(c.ecx, c.ebx);  // 002FDC75 mov [ecx], ebx
        W32(c.eax + 0x18u, c.ebx);  // 002FDC77 mov [eax+0x18], ebx
        c.edx = c.eax + 0x1Cu;  // 002FDC7A lea edx, [eax+0x1C]
        W32(c.eax + 0x24u, c.edx);  // 002FDC7D mov [eax+0x24], edx
        W32(c.eax + 0x2Cu, c.ebx);  // 002FDC80 mov [eax+0x2C], ebx
        W32(c.eax + 0x30u, c.ebx);  // 002FDC83 mov [eax+0x30], ebx
        W32(c.eax + 0x10u, R32(c.eax + 0x10u) | 0x1u);  // 002FDC86 or dword ptr [eax+0x10], 0x01
        c.esi = c.eax;  // 002FDC8A mov esi, eax
        goto loc_002FDC90;  // 002FDC8C jmp 0x002FDC90
    }
    c.esi = 0u;  // 002FDC8E xor esi, esi
loc_002FDC90:
    W32(c.esi, 0x8DD1F0u);  // 002FDC90 mov dword ptr [esi], 0x8DD1F0
    c.eax = R32(0x8DD1F4u);  // 002FDC96 mov eax, [0x008DD1F4]
    W32(c.esi + 0x4u, c.eax);  // 002FDC9B mov [esi+0x04], eax
    W32(c.eax, c.esi);  // 002FDC9E mov [eax], esi
    c.edx = R32(0x8DD1E8u);  // 002FDCA0 mov edx, [0x008DD1E8]
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x20u)));  // 002FDCA6 mov al, byte ptr [esp+0x20]
    c.edx = c.edx + 1u;  // 002FDCAA inc edx
    W32(0x8DD1F4u, c.esi);  // 002FDCAB mov [0x008DD1F4], esi
    W32(0x8DD1E8u, c.edx);  // 002FDCB1 mov [0x008DD1E8], edx
    W32(0x8DDA30u, c.esi);  // 002FDCB7 mov [0x008DDA30], esi
    c.ecx = R32(c.esi + 0x10u);  // 002FDCBD mov ecx, [esi+0x10]
    c.ecx = c.ecx | 0x800u;  // 002FDCC0 or ecx, 0x800
    ua = (c.eax & 0xFF); ub = (c.ebx & 0xFF);
    W32(c.esi + 0x10u, c.ecx);  // 002FDCC8 mov [esi+0x10], ecx
    if (ua != ub) {  // 002FDCCB jz 0x002FDCF5
        c.ebx = c.esp + 0x20u;  // 002FDCCD lea ebx, [esp+0x20]
        c.eax = 0x8DD208u;  // 002FDCD1 mov eax, 0x8DD208
        CallAt(c, 0x000147E0, 0x002FDCDB);  // 002FDCD6 call 0x000147E0
        c.ecx = R32(c.eax);  // 002FDCDB mov ecx, [eax]
        c.eax = c.ecx;  // 002FDCDD mov eax, ecx
        c.eax = c.eax & 0xFFu;  // 002FDCDF and eax, 0xFF
        if (int32_t(c.eax) < int32_t(0x100u)) {  // 002FDCE9 jnl 0x002FDCF2
            W32(c.eax * 8 + 0x8DD228u, c.esi);  // 002FDCEB mov [eax*8+0x8DD228], esi
        }
        W32(c.esi + 0x14u, c.ecx);  // 002FDCF2 mov [esi+0x14], ecx
    }
    c.eax = R32(c.esi + 0x14u);  // 002FDCF5 mov eax, [esi+0x14]
    c.esi = Pop(c);  // 002FDCF8 pop esi
    c.ebx = Pop(c);  // 002FDCF9 pop ebx
    return Ret(c);  // 002FDCFA ret
}

// ScrThread_Create_002FDD00 (002FDD00)
// ScrThread_Create (_, _, _, a, b, keep): a script thread object (0x34 bytes from the pool 0x95f488: {a, b} at +8,
// flags +0x10 bit 0, an empty wait list +0x1c..+0x24) put on a thread list (vtable/list head, count); with keep, a
// handle from the handle table 0x8dd208 written over keep's argument and the thread put in its slot. Returns the
// thread's handle (+0x14)
void ScrThread_Create_002FDD00(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(0x95F488u);  // 002FDD00 mov ecx, [0x0095F488]
    Push(c, c.ebx);  // 002FDD06 push ebx
    Push(c, c.esi);  // 002FDD07 push esi
    c.ebx = 0u;  // 002FDD08 xor ebx, ebx
    Push(c, c.ebx);  // 002FDD0A push ebx
    Push(c, 0x34u);  // 002FDD0B push 0x34
    CallAt(c, 0x00044850, 0x002FDD12);  // 002FDD0D call 0x00044850
    if (c.eax != c.ebx) {  // 002FDD14 jz 0x002FDD4E
        c.ecx = R32(c.esp + 0x18u);  // 002FDD16 mov ecx, [esp+0x18]
        c.edx = R32(c.esp + 0x1Cu);  // 002FDD1A mov edx, [esp+0x1C]
        W32(c.eax, c.ebx);  // 002FDD1E mov [eax], ebx
        W32(c.eax + 0x4u, c.ebx);  // 002FDD20 mov [eax+0x04], ebx
        W32(c.eax + 0x8u, c.ecx);  // 002FDD23 mov [eax+0x08], ecx
        W32(c.eax + 0xCu, c.edx);  // 002FDD26 mov [eax+0x0C], edx
        W32(c.eax + 0x10u, c.ebx);  // 002FDD29 mov [eax+0x10], ebx
        W32(c.eax + 0x14u, c.ebx);  // 002FDD2C mov [eax+0x14], ebx
        c.ecx = c.eax + 0x20u;  // 002FDD2F lea ecx, [eax+0x20]
        W32(c.eax + 0x1Cu, c.ecx);  // 002FDD32 mov [eax+0x1C], ecx
        W32(c.ecx, c.ebx);  // 002FDD35 mov [ecx], ebx
        W32(c.eax + 0x18u, c.ebx);  // 002FDD37 mov [eax+0x18], ebx
        c.edx = c.eax + 0x1Cu;  // 002FDD3A lea edx, [eax+0x1C]
        W32(c.eax + 0x24u, c.edx);  // 002FDD3D mov [eax+0x24], edx
        W32(c.eax + 0x2Cu, c.ebx);  // 002FDD40 mov [eax+0x2C], ebx
        W32(c.eax + 0x30u, c.ebx);  // 002FDD43 mov [eax+0x30], ebx
        W32(c.eax + 0x10u, R32(c.eax + 0x10u) | 0x1u);  // 002FDD46 or dword ptr [eax+0x10], 0x01
        c.esi = c.eax;  // 002FDD4A mov esi, eax
        goto loc_002FDD50;  // 002FDD4C jmp 0x002FDD50
    }
    c.esi = 0u;  // 002FDD4E xor esi, esi
loc_002FDD50:
    W32(c.esi, 0x8DD1E0u);  // 002FDD50 mov dword ptr [esi], 0x8DD1E0
    c.eax = R32(0x8DD1E4u);  // 002FDD56 mov eax, [0x008DD1E4]
    W32(c.esi + 0x4u, c.eax);  // 002FDD5B mov [esi+0x04], eax
    c.ecx = c.eax;  // 002FDD5E mov ecx, eax
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x20u)));  // 002FDD60 mov al, byte ptr [esp+0x20]
    W32(c.ecx, c.esi);  // 002FDD64 mov [ecx], esi
    c.ecx = R32(0x8DD1D8u);  // 002FDD66 mov ecx, [0x008DD1D8]
    c.ecx = c.ecx + 1u;  // 002FDD6C inc ecx
    ua = (c.eax & 0xFF); ub = (c.ebx & 0xFF);
    W32(0x8DD1E4u, c.esi);  // 002FDD6F mov [0x008DD1E4], esi
    W32(0x8DD1D8u, c.ecx);  // 002FDD75 mov [0x008DD1D8], ecx
    if (ua != ub) {  // 002FDD7B jz 0x002FDDA5
        c.ebx = c.esp + 0x20u;  // 002FDD7D lea ebx, [esp+0x20]
        c.eax = 0x8DD208u;  // 002FDD81 mov eax, 0x8DD208
        CallAt(c, 0x000147E0, 0x002FDD8B);  // 002FDD86 call 0x000147E0
        c.ecx = R32(c.eax);  // 002FDD8B mov ecx, [eax]
        c.eax = c.ecx;  // 002FDD8D mov eax, ecx
        c.eax = c.eax & 0xFFu;  // 002FDD8F and eax, 0xFF
        if (int32_t(c.eax) < int32_t(0x100u)) {  // 002FDD99 jnl 0x002FDDA2
            W32(c.eax * 8 + 0x8DD228u, c.esi);  // 002FDD9B mov [eax*8+0x8DD228], esi
        }
        W32(c.esi + 0x14u, c.ecx);  // 002FDDA2 mov [esi+0x14], ecx
    }
    c.eax = R32(c.esi + 0x14u);  // 002FDDA5 mov eax, [esi+0x14]
    c.esi = Pop(c);  // 002FDDA8 pop esi
    c.ebx = Pop(c);  // 002FDDA9 pop ebx
    return Ret(c);  // 002FDDAA ret
}

// ScrObject_GetId (002FDF40)
// ScrObject_GetId (esi the out triple, edi the object): the triple cleared and its third word the object's id
// (+0x14), which a first call gets from the id pool at 0x8dd208 (0x147e0), the object recorded in that id's slot
void ScrObject_GetId(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 002FDF40 push ecx
    c.eax = 0u;  // 002FDF41 xor eax, eax
    W32(c.esi, c.eax);  // 002FDF43 mov [esi], eax
    W32(c.esi + 0x4u, c.eax);  // 002FDF45 mov [esi+0x04], eax
    W32(c.esi + 0x8u, c.eax);  // 002FDF48 mov [esi+0x08], eax
    if (R32(c.edi + 0x14u) == c.eax) {  // 002FDF4E jnz 0x002FDF7A
        Push(c, c.ebx);  // 002FDF50 push ebx
        c.ebx = c.esp + 0x4u;  // 002FDF51 lea ebx, [esp+0x04]
        c.eax = 0x8DD208u;  // 002FDF55 mov eax, 0x8DD208
        CallAt(c, 0x000147E0, 0x002FDF5F);  // 002FDF5A call 0x000147E0
        c.ecx = R32(c.eax);  // 002FDF5F mov ecx, [eax]
        c.eax = c.ecx;  // 002FDF61 mov eax, ecx
        c.eax = c.eax & 0xFFu;  // 002FDF63 and eax, 0xFF
        ua = c.eax; ub = 0x100u;
        c.ebx = Pop(c);  // 002FDF6D pop ebx
        if (int32_t(ua) < int32_t(ub)) {  // 002FDF6E jnl 0x002FDF77
            W32(c.eax * 8 + 0x8DD228u, c.edi);  // 002FDF70 mov [eax*8+0x8DD228], edi
        }
        W32(c.edi + 0x14u, c.ecx);  // 002FDF77 mov [edi+0x14], ecx
    }
    c.eax = R32(c.edi + 0x14u);  // 002FDF7A mov eax, [edi+0x14]
    W32(c.esi + 0x8u, c.eax);  // 002FDF7D mov [esi+0x08], eax
    c.eax = c.esi;  // 002FDF80 mov eax, esi
    c.ecx = Pop(c);  // 002FDF82 pop ecx
    return Ret(c);  // 002FDF83 ret
}

// ScrVar_Free (002FDF90)
// ScrVar_Free (eax the owner, ecx the variable): the variable unlinked, its owner's count (+0x10 for a variable
// with bit 11 of +0x10 set, +0 otherwise) one less, 0x2fc540 run, and the variable freed into the pool at 0x95f488;
// the owner forgets it as its +0x854
void ScrVar_Free(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.edi);  // 002FDF90 push edi
    c.edi = c.ecx;  // 002FDF91 mov edi, ecx
    if (c.edi != 0) {  // 002FDF95 jz 0x002FDFEC
        if (R32(c.eax + 0x854u) == c.edi) {  // 002FDF9D jnz 0x002FDFA9
            W32(c.eax + 0x854u, 0x0u);  // 002FDF9F mov dword ptr [eax+0x854], 0x00
        }
        c.ecx = R32(c.edi + 0x10u);  // 002FDFA9 mov ecx, [edi+0x10]
        c.edx = R32(c.edi);  // 002FDFAC mov edx, [edi]
        c.ecx = c.ecx >> 11u;  // 002FDFAE shr ecx, 0x0B
        ua = (c.ecx & 0xFF); ub = 0x1u;
        c.ecx = R32(c.edi + 0x4u);  // 002FDFB4 mov ecx, [edi+0x04]
        W32(c.edx + 0x4u, c.ecx);  // 002FDFB7 mov [edx+0x04], ecx
        c.ecx = R32(c.edi);  // 002FDFBA mov ecx, [edi]
        c.edx = R32(c.edi + 0x4u);  // 002FDFBC mov edx, [edi+0x04]
        W32(c.edx, c.ecx);  // 002FDFBF mov [edx], ecx
        if ((ua & ub) != 0) {  // 002FDFC1 jz 0x002FDFD9
            W32(c.eax + 0x10u, R32(c.eax + 0x10u) - 1u);  // 002FDFC3 dec [eax+0x10]
            CallAt(c, 0x002FC540, 0x002FDFCB);  // 002FDFC6 call 0x002FC540
            c.ecx = R32(0x95F488u);  // 002FDFCB mov ecx, [0x0095F488]
            Push(c, c.edi);  // 002FDFD1 push edi
            CallAt(c, 0x00044910, 0x002FDFD7);  // 002FDFD2 call 0x00044910
            c.edi = Pop(c);  // 002FDFD7 pop edi
            return Ret(c);  // 002FDFD8 ret
        }
        W32(c.eax, R32(c.eax) - 1u);  // 002FDFD9 dec [eax]
        CallAt(c, 0x002FC540, 0x002FDFE0);  // 002FDFDB call 0x002FC540
        c.ecx = R32(0x95F488u);  // 002FDFE0 mov ecx, [0x0095F488]
        Push(c, c.edi);  // 002FDFE6 push edi
        CallAt(c, 0x00044910, 0x002FDFEC);  // 002FDFE7 call 0x00044910
    }
    c.edi = Pop(c);  // 002FDFEC pop edi
    return Ret(c);  // 002FDFED ret
}

// ScrNotify_ClearList (002FDFF0)
// ScrNotify_ClearList (list; popped): each node of the list (+0x24, its head +0x28, count +0x20) unlinked; a node
// whose handle (+0x0c) is still a live entity goes on to that entity's free list (its +0x230 block, made from the
// pool at 0x95f570 by 0x2980f0 when it has none), any other has its object (+0x10) released (vtable +0, 1) and is
// freed into the pool at 0x95f56c
void ScrNotify_ClearList(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x10u;  // 002FDFF0 sub esp, 0x10
    Push(c, c.ebx);  // 002FDFF3 push ebx
    Push(c, c.ebp);  // 002FDFF4 push ebp
    c.ebp = R32(c.esp + 0x1Cu);  // 002FDFF5 mov ebp, [esp+0x1C]
    Push(c, c.esi);  // 002FDFF9 push esi
    c.esi = R32(c.ebp + 0x24u);  // 002FDFFA mov esi, [ebp+0x24]
    ua = c.esi;
    W32(c.esp + 0xCu, c.esi);  // 002FDFFF mov [esp+0x0C], esi
    if (ua != 0) {  // 002FE003 jz 0x002FE009
        c.ebx = R32(c.esi);  // 002FE005 mov ebx, [esi]
        goto loc_002FE00B;  // 002FE007 jmp 0x002FE00B
    }
    c.ebx = 0u;  // 002FE009 xor ebx, ebx
loc_002FE00B:
    c.eax = c.ebp + 0x28u;  // 002FE00B lea eax, [ebp+0x28]
    if (c.esi == c.eax) goto loc_002FE0E8;  // 002FE010 jz 0x002FE0E8
    if (c.ebx == 0) goto loc_002FE0E8;  // 002FE018 jz 0x002FE0E8
    Push(c, c.edi);  // 002FE01E push edi
    goto loc_002FE025;  // 002FE01F jmp 0x002FE025
loc_002FE021:
    c.esi = R32(c.esp + 0x10u);  // 002FE021 mov esi, [esp+0x10]
loc_002FE025:
    ua = c.ebx;
    c.eax = c.ebx;  // 002FE027 mov eax, ebx
    if (ua != 0) {  // 002FE029 jz 0x002FE031
        W32(c.esp + 0x10u, c.ebx);  // 002FE02B mov [esp+0x10], ebx
        c.ebx = R32(c.ebx);  // 002FE02F mov ebx, [ebx]
    }
    c.ecx = R32(c.esi);  // 002FE031 mov ecx, [esi]
    c.edx = R32(c.esi + 0x4u);  // 002FE033 mov edx, [esi+0x04]
    W32(c.ecx + 0x4u, c.edx);  // 002FE036 mov [ecx+0x04], edx
    c.ecx = R32(c.esi);  // 002FE039 mov ecx, [esi]
    W32(c.esp + 0x1Cu, c.eax);  // 002FE03B mov [esp+0x1C], eax
    c.eax = R32(c.esi + 0x4u);  // 002FE03F mov eax, [esi+0x04]
    W32(c.eax, c.ecx);  // 002FE042 mov [eax], ecx
    W32(c.ebp + 0x20u, R32(c.ebp + 0x20u) - 1u);  // 002FE044 dec [ebp+0x20]
    c.ecx = R32(c.esi + 0xCu);  // 002FE047 mov ecx, [esi+0x0C]
    c.eax = c.ecx;  // 002FE04A mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FE04C and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FE0BF;  // 002FE056 jnl 0x002FE0BF
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FE058 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FE05F shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FE0BF;  // 002FE064 jnz 0x002FE0BF
    c.edi = R32(c.eax * 8 + 0x97A968u);  // 002FE066 mov edi, [eax*8+0x97A968]
    if (c.edi == 0) goto loc_002FE0BF;  // 002FE06F jz 0x002FE0BF
    c.eax = R32(c.edi + 0x230u);  // 002FE071 mov eax, [edi+0x230]
    if (c.eax != 0) goto loc_002FE09F;  // 002FE079 jnz 0x002FE09F
    c.ecx = R32(0x95F570u);  // 002FE07B mov ecx, [0x0095F570]
    Push(c, 0x0u);  // 002FE081 push 0x00
    Push(c, 0x2Cu);  // 002FE083 push 0x2C
    CallAt(c, 0x00044850, 0x002FE08A);  // 002FE085 call 0x00044850
    if (c.eax != 0) {  // 002FE08C jz 0x002FE097
        c.ecx = c.edi;  // 002FE08E mov ecx, edi
        CallAt(c, 0x002980F0, 0x002FE095);  // 002FE090 call 0x002980F0
        goto loc_002FE099;  // 002FE095 jmp 0x002FE099
    }
    c.eax = 0u;  // 002FE097 xor eax, eax
loc_002FE099:
    W32(c.edi + 0x230u, c.eax);  // 002FE099 mov [edi+0x230], eax
loc_002FE09F:
    c.eax = R32(c.edi + 0x230u);  // 002FE09F mov eax, [edi+0x230]
    c.eax = c.eax + 0xCu;  // 002FE0A5 add eax, 0x0C
    c.edx = c.eax + 0x8u;  // 002FE0A8 lea edx, [eax+0x08]
    W32(c.esi, c.edx);  // 002FE0AB mov [esi], edx
    c.ecx = R32(c.eax + 0xCu);  // 002FE0AD mov ecx, [eax+0x0C]
    W32(c.esi + 0x4u, c.ecx);  // 002FE0B0 mov [esi+0x04], ecx
    W32(c.ecx, c.esi);  // 002FE0B3 mov [ecx], esi
    c.ecx = R32(c.eax);  // 002FE0B5 mov ecx, [eax]
    c.ecx = c.ecx + 1u;  // 002FE0B7 inc ecx
    W32(c.eax + 0xCu, c.esi);  // 002FE0B8 mov [eax+0x0C], esi
    W32(c.eax, c.ecx);  // 002FE0BB mov [eax], ecx
    goto loc_002FE0DF;  // 002FE0BD jmp 0x002FE0DF
loc_002FE0BF:
    c.ecx = R32(c.esi + 0x10u);  // 002FE0BF mov ecx, [esi+0x10]
    if (c.ecx != 0) {  // 002FE0C4 jz 0x002FE0CC
        c.eax = R32(c.ecx);  // 002FE0C6 mov eax, [ecx]
        Push(c, 0x1u);  // 002FE0C8 push 0x01
        CallAt(c, R32(c.eax), 0x002FE0CC);  // 002FE0CA call [eax]
    }
    c.ecx = R32(0x95F56Cu);  // 002FE0CC mov ecx, [0x0095F56C]
    Push(c, c.esi);  // 002FE0D2 push esi
    W32(c.esi + 0x10u, 0x0u);  // 002FE0D3 mov dword ptr [esi+0x10], 0x00
    CallAt(c, 0x00044910, 0x002FE0DF);  // 002FE0DA call 0x00044910
loc_002FE0DF:
    if (c.ebx != 0) goto loc_002FE021;  // 002FE0E1 jnz 0x002FE021
    c.edi = Pop(c);  // 002FE0E7 pop edi
loc_002FE0E8:
    c.esi = Pop(c);  // 002FE0E8 pop esi
    c.ebp = Pop(c);  // 002FE0E9 pop ebp
    c.ebx = Pop(c);  // 002FE0EA pop ebx
    c.esp = c.esp + 0x10u;  // 002FE0EB add esp, 0x10
    return Ret(c, 0x4);  // 002FE0EE ret 0x04
}

// Scr_EntityPrintModel (002FF120)
// Scr_EntityPrintModel (handle): for a live handle's entity, a message (0x2a93d0, format 0x8320b8) with its model
// name (+0x25c's text, or none); an entity with flag 0x1000 (+0x2a4) has 0x2c5ef0 run instead (esi 0x95f4f4)
void Scr_EntityPrintModel(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002FF120 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002FF124 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FF126 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FF190;  // 002FF130 jnl 0x002FF190
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FF132 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FF139 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FF190;  // 002FF13E jnz 0x002FF190
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002FF140 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002FF190;  // 002FF149 jz 0x002FF190
    c.ecx = R32(c.eax + 0x2A4u);  // 002FF14B mov ecx, [eax+0x2A4]
    if ((((c.ecx >> 8) & 0xFF) & 0x10u) == 0) {  // 002FF154 jnz 0x002FF183
        c.eax = R32(c.eax + 0x25Cu);  // 002FF156 mov eax, [eax+0x25C]
        if (c.eax != 0) {  // 002FF15E jz 0x002FF172
            c.eax = c.eax + 0x6u;  // 002FF160 add eax, 0x06
            Push(c, c.eax);  // 002FF163 push eax
            Push(c, 0x8320B8u);  // 002FF164 push 0x8320B8
            CallAt(c, 0x002A93D0, 0x002FF16E);  // 002FF169 call 0x002A93D0
            c.esp = c.esp + 0x8u;  // 002FF16E add esp, 0x08
            return Ret(c);  // 002FF171 ret
        }
        c.eax = 0u;  // 002FF172 xor eax, eax
        Push(c, c.eax);  // 002FF174 push eax
        Push(c, 0x8320B8u);  // 002FF175 push 0x8320B8
        CallAt(c, 0x002A93D0, 0x002FF17F);  // 002FF17A call 0x002A93D0
        c.esp = c.esp + 0x8u;  // 002FF17F add esp, 0x08
        return Ret(c);  // 002FF182 ret
    }
    Push(c, c.esi);  // 002FF183 push esi
    c.esi = R32(0x95F4F4u);  // 002FF184 mov esi, [0x0095F4F4]
    CallAt(c, 0x002C5EF0, 0x002FF18F);  // 002FF18A call 0x002C5EF0
    c.esi = Pop(c);  // 002FF18F pop esi
loc_002FF190:
    return Ret(c);  // 002FF190 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(0011D890) { decomp::exact::Scr_HashName(ctx); }
DECOMP_FUNC(0011D8B0) { decomp::exact::Scr_HashScriptString(ctx); }
DECOMP_FUNC(0011D930) { decomp::exact::Func_0011D930(ctx); }
DECOMP_FUNC(0011DCD0) { decomp::exact::ScriptStringRep_Create(ctx); }
DECOMP_FUNC(0011DD20) { decomp::exact::ScriptString_SetText(ctx); }
DECOMP_FUNC(0011E1C0) { decomp::exact::ScriptString_AppendN(ctx); }
DECOMP_FUNC(0011E290) { decomp::exact::ScriptString_Substr(ctx); }
DECOMP_FUNC(0011E340) { decomp::exact::ScriptString_Concat(ctx); }
DECOMP_FUNC(0011E910) { decomp::exact::KeyTable_Clear(ctx); }
DECOMP_FUNC(0011E980) { decomp::exact::KeyTable_Remove(ctx); }
DECOMP_FUNC(0011EA10) { decomp::exact::KeyTable_Set(ctx); }
DECOMP_FUNC(0011EB50) { decomp::exact::ScriptString_FromText(ctx); }
DECOMP_FUNC(0011EBC0) { decomp::exact::ScriptString_AppendText(ctx); }
DECOMP_FUNC(0011ED20) { decomp::exact::ScriptString_TrimLeft(ctx); }
DECOMP_FUNC(0011EDF0) { decomp::exact::ScriptString_TrimRight(ctx); }
DECOMP_FUNC(0011EEC0) { decomp::exact::ScriptString_ConcatText(ctx); }
DECOMP_FUNC(0011F060) { decomp::exact::KeyTable_FromList(ctx); }
DECOMP_FUNC(0011F660) { decomp::exact::Scr_AllocPtrArray(ctx); }
DECOMP_FUNC(0017E8D0) { decomp::exact::HashMap_Insert_3(ctx); }
DECOMP_FUNC(0017FA30) { decomp::exact::HashMap_Insert_4(ctx); }
DECOMP_FUNC(0017FC80) { decomp::exact::HashMap_Insert_5(ctx); }
DECOMP_FUNC(00180380) { decomp::exact::HashMap_Insert_6(ctx); }
DECOMP_FUNC(001805D0) { decomp::exact::HashMap_Insert_7(ctx); }
DECOMP_FUNC(00180B30) { decomp::exact::HashMap_Insert_8(ctx); }
DECOMP_FUNC(00180D80) { decomp::exact::HashMap_Insert_9(ctx); }
DECOMP_FUNC(002980F0) { decomp::exact::Scr_LinkEntityWaitList(ctx); }
DECOMP_FUNC(002A85A0) { decomp::exact::VM_EmptyUnused_2A85A0(ctx); }
DECOMP_FUNC(002A85B0) { decomp::exact::VM_EmptyUnused_2A85B0(ctx); }
DECOMP_FUNC(002B75C0) { decomp::exact::Scr_Notify(ctx); }
DECOMP_FUNC(002B80D0) { decomp::exact::Scr_FreeTempString(ctx); }
DECOMP_FUNC(002CA9C0) { decomp::exact::Scr_ClearStringSets_CA9C0(ctx); }
DECOMP_FUNC(002CA9D0) { decomp::exact::Scr_ClearStringSets_CA9D0(ctx); }
DECOMP_FUNC(002F4CA0) { decomp::exact::ScrField_SetScaleSquared(ctx); }
DECOMP_FUNC(002F4CE0) { decomp::exact::ScrField_GetTeam(ctx); }
DECOMP_FUNC(002F4D50) { decomp::exact::ScrField_GetClassName(ctx); }
DECOMP_FUNC(002F4D90) { decomp::exact::ScrField_GetStateName(ctx); }
DECOMP_FUNC(002F4E60) { decomp::exact::ScrField_SetFraction(ctx); }
DECOMP_FUNC(002F4F90) { decomp::exact::NameSlot_Add(ctx); }
DECOMP_FUNC(002FBE00) { decomp::exact::Scr_QueueNotify(ctx); }
DECOMP_FUNC(002FBEA0) { decomp::exact::Scr_NotifyLevel(ctx); }
DECOMP_FUNC(002FBEC0) { decomp::exact::Scr_EntityNotify(ctx); }
DECOMP_FUNC(002FC030) { decomp::exact::ScrWaitAny_Check(ctx); }
DECOMP_FUNC(002FC1B0) { decomp::exact::ScrWaitOne_Check(ctx); }
DECOMP_FUNC(002FC230) { decomp::exact::ScrWait_Destruct(ctx); }
DECOMP_FUNC(002FC3C0) { decomp::exact::ScrObject_HasWait(ctx); }
DECOMP_FUNC(002FC440) { decomp::exact::ScrObject_RunWaits(ctx); }
DECOMP_FUNC(002FD3C0) { decomp::exact::ScrString_GetFieldIndex(ctx); }
DECOMP_FUNC(002FD840) { decomp::exact::Scr_LevelNameIndexLookup(ctx); }
DECOMP_FUNC(002FDA90) { decomp::exact::Scr_GetCvarValue(ctx); }
DECOMP_FUNC(002FDAB0) { decomp::exact::Scr_GetCvarString(ctx); }
DECOMP_FUNC(002FDB20) { decomp::exact::Scr_VehicleCall(ctx); }
DECOMP_FUNC(002FDBF0) { decomp::exact::Scr_GetCurrentThreadHandle(ctx); }
DECOMP_FUNC(002FDC40) { decomp::exact::ScrThread_Create(ctx); }
DECOMP_FUNC(002FDD00) { decomp::exact::ScrThread_Create_002FDD00(ctx); }
DECOMP_FUNC(002FDF40) { decomp::exact::ScrObject_GetId(ctx); }
DECOMP_FUNC(002FDF90) { decomp::exact::ScrVar_Free(ctx); }
DECOMP_FUNC(002FDFF0) { decomp::exact::ScrNotify_ClearList(ctx); }
DECOMP_FUNC(002FF120) { decomp::exact::Scr_EntityPrintModel(ctx); }
