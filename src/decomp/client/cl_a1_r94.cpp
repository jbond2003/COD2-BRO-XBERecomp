// client / cl, agent 1 round 94: the launch command
// Drafted by tools/decomp/draft.py from the game's listing (each line keeps the instruction it comes
// from): the same registers, pushes, frames and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// Sys_BuildLaunchCommand (002221B0): (on the stack the launch type, the launch data and where the command goes) the console text a launch asks for: the level names of the launch data (prologue, oran, kasserine and on) turned into their map or devmap command, the launch type printed
void Sys_BuildLaunchCommand(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0xC04u;  // 002221B0 sub esp, 0xC04
    Push(c, c.ebx);  // 002221B6 push ebx
    Push(c, c.ebp);  // 002221B7 push ebp
    c.ebp = R32(c.esp + 0xC10u);  // 002221B8 mov ebp, [esp+0xC10]
    c.eax = c.esp + 0xCu;  // 002221BF lea eax, [esp+0x0C]
    c.ebx = 0u;  // 002221C3 xor ebx, ebx
    Push(c, c.eax);  // 002221C5 push eax
    c.ecx = c.esp + 0xCu;  // 002221C6 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 002221CA push ecx
    W8(0x95EE01u, uint8_t((c.ebx & 0xFF)));  // 002221CB mov byte ptr [0x0095EE01], bl
    W8(0x95EE09u, uint8_t((c.ebx & 0xFF)));  // 002221D1 mov byte ptr [0x0095EE09], bl
    W8(0x8DD1CFu, uint8_t((c.ebx & 0xFF)));  // 002221D7 mov byte ptr [0x008DD1CF], bl
    CallAt(c, 0x001E6E7F, 0x002221E2);  // 002221DD call 0x001E6E7F
    if (c.eax != 0) goto loc_00222666;  // 002221E4 jnz 0x00222666
    c.edx = R32(c.esp + 0x8u);  // 002221EA mov edx, [esp+0x08]
    Push(c, 0x3u);  // 002221EE push 0x03
    Push(c, 0x2u);  // 002221F0 push 0x02
    Push(c, c.edx);  // 002221F2 push edx
    Push(c, 0x83CBE8u);  // 002221F3 push 0x83CBE8
    CallAt(c, 0x001EFC4D, 0x002221FD);  // 002221F8 call 0x001EFC4D
    c.eax = R32(c.esp + 0x18u);  // 002221FD mov eax, [esp+0x18]
    c.esp = c.esp + 0x10u;  // 00222201 add esp, 0x10
    ua = c.eax; ub = 0x3u;
    W8(c.ebp, uint8_t((c.ebx & 0xFF)));  // 00222207 mov byte ptr [ebp], bl
    if (ua != ub) goto loc_00222229;  // 0022220A jnz 0x00222229
    c.eax = c.esp + 0xCu;  // 0022220C lea eax, [esp+0x0C]
    c.ecx = c.eax;  // 00222210 mov ecx, eax
    c.ebp = c.ebp - c.ecx;  // 00222212 sub ebp, ecx
loc_00222214:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00222214 mov cl, byte ptr [eax]
    W8(c.eax + c.ebp * 1, uint8_t((c.ecx & 0xFF)));  // 00222216 mov byte ptr [eax+ebp*1], cl
    c.eax = c.eax + 1u;  // 00222219 inc eax
    if ((c.ecx & 0xFF) != (c.ebx & 0xFF)) goto loc_00222214;  // 0022221C jnz 0x00222214
    c.ebp = Pop(c);  // 0022221E pop ebp
    c.eax = 0u;  // 0022221F xor eax, eax
    c.ebx = Pop(c);  // 00222221 pop ebx
    c.esp = c.esp + 0xC04u;  // 00222222 add esp, 0xC04
    return Ret(c);  // 00222228 ret
loc_00222229:
    if (c.eax != c.ebx) goto loc_00222666;  // 0022222B jnz 0x00222666
    Push(c, c.esi);  // 00222231 push esi
    Push(c, c.edi);  // 00222232 push edi
    c.ecx = 0xE9u;  // 00222233 mov ecx, 0xE9
    c.esi = c.esp + 0x14u;  // 00222238 lea esi, [esp+0x14]
    c.edi = 0x8DCE30u;  // 0022223C mov edi, 0x8DCE30
    x86_rep_movs(c, kernel::g_base, 4);  // 00222241 rep movsd
    if (uint32_t(R8(0x8DD1CCu)) != (c.ebx & 0xFF)) goto loc_00222657;  // 00222249 jnz 0x00222657
    c.eax = R32(0x8DCE48u);  // 0022224F mov eax, [0x008DCE48]
    if (c.eax > 0xDu) goto loc_00222638;  // 00222257 jnbe 0x00222638
    switch (R32(c.eax * 4 + 0x222674u)) {  // 0022225D jmp [eax*4+0x222674]
    case 0x222264u: goto loc_00222264;
    case 0x2222AEu: goto loc_002222AE;
    case 0x2222F0u: goto loc_002222F0;
    case 0x222332u: goto loc_00222332;
    case 0x222362u: goto loc_00222362;
    case 0x2223AEu: goto loc_002223AE;
    case 0x2223FAu: goto loc_002223FA;
    case 0x22243Cu: goto loc_0022243C;
    case 0x222491u: goto loc_00222491;
    case 0x2224DDu: goto loc_002224DD;
    case 0x222528u: goto loc_00222528;
    case 0x22256Bu: goto loc_0022256B;
    case 0x2225B8u: goto loc_002225B8;
    case 0x222602u: goto loc_00222602;
    default: return Jump(c, R32(c.eax * 4 + 0x222674u));
    }
loc_00222264:
    c.edx = R32(0x83CBD4u);  // 00222264 mov edx, [0x0083CBD4]
    W32(c.ebp, c.edx);  // 0022226A mov [ebp], edx
    c.eax = R32(0x83CBD8u);  // 0022226D mov eax, [0x0083CBD8]
    W32(c.ebp + 0x4u, c.eax);  // 00222272 mov [ebp+0x04], eax
    c.ecx = R32(0x83CBDCu);  // 00222275 mov ecx, [0x0083CBDC]
    W32(c.ebp + 0x8u, c.ecx);  // 0022227B mov [ebp+0x08], ecx
    c.edx = R32(0x83CBE0u);  // 0022227E mov edx, [0x0083CBE0]
    W32(c.ebp + 0xCu, c.edx);  // 00222284 mov [ebp+0x0C], edx
    SetLow8(c.eax, uint32_t(R8(0x83CBE4u)));  // 00222287 mov al, byte ptr [0x0083CBE4]
    c.edi = Pop(c);  // 0022228C pop edi
    W8(c.ebp + 0x10u, uint8_t((c.eax & 0xFF)));  // 0022228D mov byte ptr [ebp+0x10], al
    SetLow8(c.eax, 0x1u);  // 00222290 mov al, 0x01
    c.esi = Pop(c);  // 00222292 pop esi
    c.ebp = Pop(c);  // 00222293 pop ebp
    W8(0x95EE01u, uint8_t((c.eax & 0xFF)));  // 00222294 mov byte ptr [0x0095EE01], al
    W8(0x95EE09u, uint8_t((c.eax & 0xFF)));  // 00222299 mov byte ptr [0x0095EE09], al
    W8(0x8DD1CCu, uint8_t((c.ebx & 0xFF)));  // 0022229E mov byte ptr [0x008DD1CC], bl
    c.eax = 0u;  // 002222A4 xor eax, eax
    c.ebx = Pop(c);  // 002222A6 pop ebx
    c.esp = c.esp + 0xC04u;  // 002222A7 add esp, 0xC04
    return Ret(c);  // 002222AD ret
loc_002222AE:
    c.ecx = R32(0x83CBC4u);  // 002222AE mov ecx, [0x0083CBC4]
    W32(c.ebp, c.ecx);  // 002222B4 mov [ebp], ecx
    c.edx = R32(0x83CBC8u);  // 002222B7 mov edx, [0x0083CBC8]
    W32(c.ebp + 0x4u, c.edx);  // 002222BD mov [ebp+0x04], edx
    c.eax = R32(0x83CBCCu);  // 002222C0 mov eax, [0x0083CBCC]
    W32(c.ebp + 0x8u, c.eax);  // 002222C5 mov [ebp+0x08], eax
    SetLow8(c.ecx, uint32_t(R8(0x83CBD0u)));  // 002222C8 mov cl, byte ptr [0x0083CBD0]
    c.edi = Pop(c);  // 002222CE pop edi
    SetLow8(c.eax, 0x1u);  // 002222CF mov al, 0x01
    c.esi = Pop(c);  // 002222D1 pop esi
    W8(c.ebp + 0xCu, uint8_t((c.ecx & 0xFF)));  // 002222D2 mov byte ptr [ebp+0x0C], cl
    c.ebp = Pop(c);  // 002222D5 pop ebp
    W8(0x95EE01u, uint8_t((c.eax & 0xFF)));  // 002222D6 mov byte ptr [0x0095EE01], al
    W8(0x95EE09u, uint8_t((c.eax & 0xFF)));  // 002222DB mov byte ptr [0x0095EE09], al
    W8(0x8DD1CCu, uint8_t((c.ebx & 0xFF)));  // 002222E0 mov byte ptr [0x008DD1CC], bl
    c.eax = 0u;  // 002222E6 xor eax, eax
    c.ebx = Pop(c);  // 002222E8 pop ebx
    c.esp = c.esp + 0xC04u;  // 002222E9 add esp, 0xC04
    return Ret(c);  // 002222EF ret
loc_002222F0:
    c.edx = R32(0x83CBB4u);  // 002222F0 mov edx, [0x0083CBB4]
    W32(c.ebp, c.edx);  // 002222F6 mov [ebp], edx
    c.eax = R32(0x83CBB8u);  // 002222F9 mov eax, [0x0083CBB8]
    W32(c.ebp + 0x4u, c.eax);  // 002222FE mov [ebp+0x04], eax
    c.ecx = R32(0x83CBBCu);  // 00222301 mov ecx, [0x0083CBBC]
    W32(c.ebp + 0x8u, c.ecx);  // 00222307 mov [ebp+0x08], ecx
    c.edx = R32(0x83CBC0u);  // 0022230A mov edx, [0x0083CBC0]
    c.edi = Pop(c);  // 00222310 pop edi
    SetLow8(c.eax, 0x1u);  // 00222311 mov al, 0x01
    c.esi = Pop(c);  // 00222313 pop esi
    W32(c.ebp + 0xCu, c.edx);  // 00222314 mov [ebp+0x0C], edx
    c.ebp = Pop(c);  // 00222317 pop ebp
    W8(0x95EE01u, uint8_t((c.eax & 0xFF)));  // 00222318 mov byte ptr [0x0095EE01], al
    W8(0x95EE09u, uint8_t((c.eax & 0xFF)));  // 0022231D mov byte ptr [0x0095EE09], al
    W8(0x8DD1CCu, uint8_t((c.ebx & 0xFF)));  // 00222322 mov byte ptr [0x008DD1CC], bl
    c.eax = 0u;  // 00222328 xor eax, eax
    c.ebx = Pop(c);  // 0022232A pop ebx
    c.esp = c.esp + 0xC04u;  // 0022232B add esp, 0xC04
    return Ret(c);  // 00222331 ret
loc_00222332:
    c.edi = c.ebp;  // 00222332 mov edi, ebp
    c.ecx = 0x5u;  // 00222334 mov ecx, 0x05
    c.esi = 0x83CB9Cu;  // 00222339 mov esi, 0x83CB9C
    x86_rep_movs(c, kernel::g_base, 4);  // 0022233E rep movsd
    { int32_t d = c.df ? -2 : 2; kernel::G<uint16_t>(c.edi) = kernel::G<uint16_t>(c.esi); c.esi += d; c.edi += d; }  // 00222340 movsw
    { int32_t d = c.df ? -1 : 1; kernel::G<uint8_t>(c.edi) = kernel::G<uint8_t>(c.esi); c.esi += d; c.edi += d; }  // 00222342 movsb
    c.edi = Pop(c);  // 00222343 pop edi
    SetLow8(c.eax, 0x1u);  // 00222344 mov al, 0x01
    c.esi = Pop(c);  // 00222346 pop esi
    c.ebp = Pop(c);  // 00222347 pop ebp
    W8(0x95EE01u, uint8_t((c.eax & 0xFF)));  // 00222348 mov byte ptr [0x0095EE01], al
    W8(0x95EE09u, uint8_t((c.eax & 0xFF)));  // 0022234D mov byte ptr [0x0095EE09], al
    W8(0x8DD1CCu, uint8_t((c.ebx & 0xFF)));  // 00222352 mov byte ptr [0x008DD1CC], bl
    c.eax = 0u;  // 00222358 xor eax, eax
    c.ebx = Pop(c);  // 0022235A pop ebx
    c.esp = c.esp + 0xC04u;  // 0022235B add esp, 0xC04
    return Ret(c);  // 00222361 ret
loc_00222362:
    c.eax = R32(0x83CB88u);  // 00222362 mov eax, [0x0083CB88]
    W32(c.ebp, c.eax);  // 00222367 mov [ebp], eax
    c.ecx = R32(0x83CB8Cu);  // 0022236A mov ecx, [0x0083CB8C]
    W32(c.ebp + 0x4u, c.ecx);  // 00222370 mov [ebp+0x04], ecx
    c.edx = R32(0x83CB90u);  // 00222373 mov edx, [0x0083CB90]
    W32(c.ebp + 0x8u, c.edx);  // 00222379 mov [ebp+0x08], edx
    c.eax = R32(0x83CB94u);  // 0022237C mov eax, [0x0083CB94]
    W32(c.ebp + 0xCu, c.eax);  // 00222381 mov [ebp+0x0C], eax
    SetLow16(c.ecx, uint32_t(R16(0x83CB98u)));  // 00222384 mov cx, word ptr [0x0083CB98]
    c.edi = Pop(c);  // 0022238B pop edi
    SetLow8(c.eax, 0x1u);  // 0022238C mov al, 0x01
    c.esi = Pop(c);  // 0022238E pop esi
    W16(c.ebp + 0x10u, uint16_t((c.ecx & 0xFFFF)));  // 0022238F mov word ptr [ebp+0x10], cx
    c.ebp = Pop(c);  // 00222393 pop ebp
    W8(0x95EE01u, uint8_t((c.eax & 0xFF)));  // 00222394 mov byte ptr [0x0095EE01], al
    W8(0x95EE09u, uint8_t((c.eax & 0xFF)));  // 00222399 mov byte ptr [0x0095EE09], al
    W8(0x8DD1CCu, uint8_t((c.ebx & 0xFF)));  // 0022239E mov byte ptr [0x008DD1CC], bl
    c.eax = 0u;  // 002223A4 xor eax, eax
    c.ebx = Pop(c);  // 002223A6 pop ebx
    c.esp = c.esp + 0xC04u;  // 002223A7 add esp, 0xC04
    return Ret(c);  // 002223AD ret
loc_002223AE:
    c.edx = R32(0x83CB74u);  // 002223AE mov edx, [0x0083CB74]
    W32(c.ebp, c.edx);  // 002223B4 mov [ebp], edx
    c.eax = R32(0x83CB78u);  // 002223B7 mov eax, [0x0083CB78]
    W32(c.ebp + 0x4u, c.eax);  // 002223BC mov [ebp+0x04], eax
    c.ecx = R32(0x83CB7Cu);  // 002223BF mov ecx, [0x0083CB7C]
    W32(c.ebp + 0x8u, c.ecx);  // 002223C5 mov [ebp+0x08], ecx
    c.edx = R32(0x83CB80u);  // 002223C8 mov edx, [0x0083CB80]
    W32(c.ebp + 0xCu, c.edx);  // 002223CE mov [ebp+0x0C], edx
    SetLow16(c.eax, uint32_t(R16(0x83CB84u)));  // 002223D1 mov ax, word ptr [0x0083CB84]
    c.edi = Pop(c);  // 002223D7 pop edi
    W16(c.ebp + 0x10u, uint16_t((c.eax & 0xFFFF)));  // 002223D8 mov word ptr [ebp+0x10], ax
    SetLow8(c.eax, 0x1u);  // 002223DC mov al, 0x01
    c.esi = Pop(c);  // 002223DE pop esi
    c.ebp = Pop(c);  // 002223DF pop ebp
    W8(0x95EE01u, uint8_t((c.eax & 0xFF)));  // 002223E0 mov byte ptr [0x0095EE01], al
    W8(0x95EE09u, uint8_t((c.eax & 0xFF)));  // 002223E5 mov byte ptr [0x0095EE09], al
    W8(0x8DD1CCu, uint8_t((c.ebx & 0xFF)));  // 002223EA mov byte ptr [0x008DD1CC], bl
    c.eax = 0u;  // 002223F0 xor eax, eax
    c.ebx = Pop(c);  // 002223F2 pop ebx
    c.esp = c.esp + 0xC04u;  // 002223F3 add esp, 0xC04
    return Ret(c);  // 002223F9 ret
loc_002223FA:
    c.ecx = R32(0x83CB64u);  // 002223FA mov ecx, [0x0083CB64]
    W32(c.ebp, c.ecx);  // 00222400 mov [ebp], ecx
    c.edx = R32(0x83CB68u);  // 00222403 mov edx, [0x0083CB68]
    W32(c.ebp + 0x4u, c.edx);  // 00222409 mov [ebp+0x04], edx
    c.eax = R32(0x83CB6Cu);  // 0022240C mov eax, [0x0083CB6C]
    W32(c.ebp + 0x8u, c.eax);  // 00222411 mov [ebp+0x08], eax
    SetLow8(c.ecx, uint32_t(R8(0x83CB70u)));  // 00222414 mov cl, byte ptr [0x0083CB70]
    c.edi = Pop(c);  // 0022241A pop edi
    SetLow8(c.eax, 0x1u);  // 0022241B mov al, 0x01
    c.esi = Pop(c);  // 0022241D pop esi
    W8(c.ebp + 0xCu, uint8_t((c.ecx & 0xFF)));  // 0022241E mov byte ptr [ebp+0x0C], cl
    c.ebp = Pop(c);  // 00222421 pop ebp
    W8(0x95EE01u, uint8_t((c.eax & 0xFF)));  // 00222422 mov byte ptr [0x0095EE01], al
    W8(0x95EE09u, uint8_t((c.eax & 0xFF)));  // 00222427 mov byte ptr [0x0095EE09], al
    W8(0x8DD1CCu, uint8_t((c.ebx & 0xFF)));  // 0022242C mov byte ptr [0x008DD1CC], bl
    c.eax = 0u;  // 00222432 xor eax, eax
    c.ebx = Pop(c);  // 00222434 pop ebx
    c.esp = c.esp + 0xC04u;  // 00222435 add esp, 0xC04
    return Ret(c);  // 0022243B ret
loc_0022243C:
    c.edx = R32(0x83CB50u);  // 0022243C mov edx, [0x0083CB50]
    W32(c.ebp, c.edx);  // 00222442 mov [ebp], edx
    c.eax = R32(0x83CB54u);  // 00222445 mov eax, [0x0083CB54]
    W32(c.ebp + 0x4u, c.eax);  // 0022244A mov [ebp+0x04], eax
    c.ecx = R32(0x83CB58u);  // 0022244D mov ecx, [0x0083CB58]
    W32(c.ebp + 0x8u, c.ecx);  // 00222453 mov [ebp+0x08], ecx
    c.edx = R32(0x83CB5Cu);  // 00222456 mov edx, [0x0083CB5C]
    W32(c.ebp + 0xCu, c.edx);  // 0022245C mov [ebp+0x0C], edx
    SetLow16(c.eax, uint32_t(R16(0x83CB60u)));  // 0022245F mov ax, word ptr [0x0083CB60]
    W16(c.ebp + 0x10u, uint16_t((c.eax & 0xFFFF)));  // 00222465 mov word ptr [ebp+0x10], ax
    SetLow8(c.ecx, uint32_t(R8(0x83CB62u)));  // 00222469 mov cl, byte ptr [0x0083CB62]
    c.edi = Pop(c);  // 0022246F pop edi
    SetLow8(c.eax, 0x1u);  // 00222470 mov al, 0x01
    c.esi = Pop(c);  // 00222472 pop esi
    W8(c.ebp + 0x12u, uint8_t((c.ecx & 0xFF)));  // 00222473 mov byte ptr [ebp+0x12], cl
    c.ebp = Pop(c);  // 00222476 pop ebp
    W8(0x95EE01u, uint8_t((c.eax & 0xFF)));  // 00222477 mov byte ptr [0x0095EE01], al
    W8(0x95EE09u, uint8_t((c.eax & 0xFF)));  // 0022247C mov byte ptr [0x0095EE09], al
    W8(0x8DD1CCu, uint8_t((c.ebx & 0xFF)));  // 00222481 mov byte ptr [0x008DD1CC], bl
    c.eax = 0u;  // 00222487 xor eax, eax
    c.ebx = Pop(c);  // 00222489 pop ebx
    c.esp = c.esp + 0xC04u;  // 0022248A add esp, 0xC04
    return Ret(c);  // 00222490 ret
loc_00222491:
    c.edx = R32(0x83CB40u);  // 00222491 mov edx, [0x0083CB40]
    W32(c.ebp, c.edx);  // 00222497 mov [ebp], edx
    c.eax = R32(0x83CB44u);  // 0022249A mov eax, [0x0083CB44]
    W32(c.ebp + 0x4u, c.eax);  // 0022249F mov [ebp+0x04], eax
    c.ecx = R32(0x83CB48u);  // 002224A2 mov ecx, [0x0083CB48]
    W32(c.ebp + 0x8u, c.ecx);  // 002224A8 mov [ebp+0x08], ecx
    SetLow16(c.edx, uint32_t(R16(0x83CB4Cu)));  // 002224AB mov dx, word ptr [0x0083CB4C]
    W16(c.ebp + 0xCu, uint16_t((c.edx & 0xFFFF)));  // 002224B2 mov word ptr [ebp+0x0C], dx
    SetLow8(c.eax, uint32_t(R8(0x83CB4Eu)));  // 002224B6 mov al, byte ptr [0x0083CB4E]
    c.edi = Pop(c);  // 002224BB pop edi
    W8(c.ebp + 0xEu, uint8_t((c.eax & 0xFF)));  // 002224BC mov byte ptr [ebp+0x0E], al
    SetLow8(c.eax, 0x1u);  // 002224BF mov al, 0x01
    c.esi = Pop(c);  // 002224C1 pop esi
    c.ebp = Pop(c);  // 002224C2 pop ebp
    W8(0x95EE01u, uint8_t((c.eax & 0xFF)));  // 002224C3 mov byte ptr [0x0095EE01], al
    W8(0x95EE09u, uint8_t((c.eax & 0xFF)));  // 002224C8 mov byte ptr [0x0095EE09], al
    W8(0x8DD1CCu, uint8_t((c.ebx & 0xFF)));  // 002224CD mov byte ptr [0x008DD1CC], bl
    c.eax = 0u;  // 002224D3 xor eax, eax
    c.ebx = Pop(c);  // 002224D5 pop ebx
    c.esp = c.esp + 0xC04u;  // 002224D6 add esp, 0xC04
    return Ret(c);  // 002224DC ret
loc_002224DD:
    c.ecx = R32(0x83CB2Cu);  // 002224DD mov ecx, [0x0083CB2C]
    W32(c.ebp, c.ecx);  // 002224E3 mov [ebp], ecx
    c.edx = R32(0x83CB30u);  // 002224E6 mov edx, [0x0083CB30]
    W32(c.ebp + 0x4u, c.edx);  // 002224EC mov [ebp+0x04], edx
    c.eax = R32(0x83CB34u);  // 002224EF mov eax, [0x0083CB34]
    W32(c.ebp + 0x8u, c.eax);  // 002224F4 mov [ebp+0x08], eax
    c.ecx = R32(0x83CB38u);  // 002224F7 mov ecx, [0x0083CB38]
    W32(c.ebp + 0xCu, c.ecx);  // 002224FD mov [ebp+0x0C], ecx
    c.edx = R32(0x83CB3Cu);  // 00222500 mov edx, [0x0083CB3C]
    c.edi = Pop(c);  // 00222506 pop edi
    SetLow8(c.eax, 0x1u);  // 00222507 mov al, 0x01
    c.esi = Pop(c);  // 00222509 pop esi
    W32(c.ebp + 0x10u, c.edx);  // 0022250A mov [ebp+0x10], edx
    c.ebp = Pop(c);  // 0022250D pop ebp
    W8(0x95EE01u, uint8_t((c.eax & 0xFF)));  // 0022250E mov byte ptr [0x0095EE01], al
    W8(0x95EE09u, uint8_t((c.eax & 0xFF)));  // 00222513 mov byte ptr [0x0095EE09], al
    W8(0x8DD1CCu, uint8_t((c.ebx & 0xFF)));  // 00222518 mov byte ptr [0x008DD1CC], bl
    c.eax = 0u;  // 0022251E xor eax, eax
    c.ebx = Pop(c);  // 00222520 pop ebx
    c.esp = c.esp + 0xC04u;  // 00222521 add esp, 0xC04
    return Ret(c);  // 00222527 ret
loc_00222528:
    c.eax = R32(0x83CB1Cu);  // 00222528 mov eax, [0x0083CB1C]
    W32(c.ebp, c.eax);  // 0022252D mov [ebp], eax
    c.ecx = R32(0x83CB20u);  // 00222530 mov ecx, [0x0083CB20]
    W32(c.ebp + 0x4u, c.ecx);  // 00222536 mov [ebp+0x04], ecx
    c.edx = R32(0x83CB24u);  // 00222539 mov edx, [0x0083CB24]
    W32(c.ebp + 0x8u, c.edx);  // 0022253F mov [ebp+0x08], edx
    SetLow16(c.eax, uint32_t(R16(0x83CB28u)));  // 00222542 mov ax, word ptr [0x0083CB28]
    c.edi = Pop(c);  // 00222548 pop edi
    W16(c.ebp + 0xCu, uint16_t((c.eax & 0xFFFF)));  // 00222549 mov word ptr [ebp+0x0C], ax
    SetLow8(c.eax, 0x1u);  // 0022254D mov al, 0x01
    c.esi = Pop(c);  // 0022254F pop esi
    c.ebp = Pop(c);  // 00222550 pop ebp
    W8(0x95EE01u, uint8_t((c.eax & 0xFF)));  // 00222551 mov byte ptr [0x0095EE01], al
    W8(0x95EE09u, uint8_t((c.eax & 0xFF)));  // 00222556 mov byte ptr [0x0095EE09], al
    W8(0x8DD1CCu, uint8_t((c.ebx & 0xFF)));  // 0022255B mov byte ptr [0x008DD1CC], bl
    c.eax = 0u;  // 00222561 xor eax, eax
    c.ebx = Pop(c);  // 00222563 pop ebx
    c.esp = c.esp + 0xC04u;  // 00222564 add esp, 0xC04
    return Ret(c);  // 0022256A ret
loc_0022256B:
    c.ecx = R32(0x83CB08u);  // 0022256B mov ecx, [0x0083CB08]
    W32(c.ebp, c.ecx);  // 00222571 mov [ebp], ecx
    c.edx = R32(0x83CB0Cu);  // 00222574 mov edx, [0x0083CB0C]
    W32(c.ebp + 0x4u, c.edx);  // 0022257A mov [ebp+0x04], edx
    c.eax = R32(0x83CB10u);  // 0022257D mov eax, [0x0083CB10]
    W32(c.ebp + 0x8u, c.eax);  // 00222582 mov [ebp+0x08], eax
    c.ecx = R32(0x83CB14u);  // 00222585 mov ecx, [0x0083CB14]
    W32(c.ebp + 0xCu, c.ecx);  // 0022258B mov [ebp+0x0C], ecx
    SetLow16(c.edx, uint32_t(R16(0x83CB18u)));  // 0022258E mov dx, word ptr [0x0083CB18]
    c.edi = Pop(c);  // 00222595 pop edi
    SetLow8(c.eax, 0x1u);  // 00222596 mov al, 0x01
    c.esi = Pop(c);  // 00222598 pop esi
    W16(c.ebp + 0x10u, uint16_t((c.edx & 0xFFFF)));  // 00222599 mov word ptr [ebp+0x10], dx
    c.ebp = Pop(c);  // 0022259D pop ebp
    W8(0x95EE01u, uint8_t((c.eax & 0xFF)));  // 0022259E mov byte ptr [0x0095EE01], al
    W8(0x95EE09u, uint8_t((c.eax & 0xFF)));  // 002225A3 mov byte ptr [0x0095EE09], al
    W8(0x8DD1CCu, uint8_t((c.ebx & 0xFF)));  // 002225A8 mov byte ptr [0x008DD1CC], bl
    c.eax = 0u;  // 002225AE xor eax, eax
    c.ebx = Pop(c);  // 002225B0 pop ebx
    c.esp = c.esp + 0xC04u;  // 002225B1 add esp, 0xC04
    return Ret(c);  // 002225B7 ret
loc_002225B8:
    c.eax = R32(0x83CAF4u);  // 002225B8 mov eax, [0x0083CAF4]
    W32(c.ebp, c.eax);  // 002225BD mov [ebp], eax
    c.ecx = R32(0x83CAF8u);  // 002225C0 mov ecx, [0x0083CAF8]
    W32(c.ebp + 0x4u, c.ecx);  // 002225C6 mov [ebp+0x04], ecx
    c.edx = R32(0x83CAFCu);  // 002225C9 mov edx, [0x0083CAFC]
    W32(c.ebp + 0x8u, c.edx);  // 002225CF mov [ebp+0x08], edx
    c.eax = R32(0x83CB00u);  // 002225D2 mov eax, [0x0083CB00]
    W32(c.ebp + 0xCu, c.eax);  // 002225D7 mov [ebp+0x0C], eax
    SetLow8(c.ecx, uint32_t(R8(0x83CB04u)));  // 002225DA mov cl, byte ptr [0x0083CB04]
    c.edi = Pop(c);  // 002225E0 pop edi
    SetLow8(c.eax, 0x1u);  // 002225E1 mov al, 0x01
    c.esi = Pop(c);  // 002225E3 pop esi
    W8(c.ebp + 0x10u, uint8_t((c.ecx & 0xFF)));  // 002225E4 mov byte ptr [ebp+0x10], cl
    c.ebp = Pop(c);  // 002225E7 pop ebp
    W8(0x95EE01u, uint8_t((c.eax & 0xFF)));  // 002225E8 mov byte ptr [0x0095EE01], al
    W8(0x95EE09u, uint8_t((c.eax & 0xFF)));  // 002225ED mov byte ptr [0x0095EE09], al
    W8(0x8DD1CCu, uint8_t((c.ebx & 0xFF)));  // 002225F2 mov byte ptr [0x008DD1CC], bl
    c.eax = 0u;  // 002225F8 xor eax, eax
    c.ebx = Pop(c);  // 002225FA pop ebx
    c.esp = c.esp + 0xC04u;  // 002225FB add esp, 0xC04
    return Ret(c);  // 00222601 ret
loc_00222602:
    c.edx = R32(0x83CADCu);  // 00222602 mov edx, [0x0083CADC]
    W32(c.ebp, c.edx);  // 00222608 mov [ebp], edx
    c.eax = R32(0x83CAE0u);  // 0022260B mov eax, [0x0083CAE0]
    W32(c.ebp + 0x4u, c.eax);  // 00222610 mov [ebp+0x04], eax
    c.ecx = R32(0x83CAE4u);  // 00222613 mov ecx, [0x0083CAE4]
    W32(c.ebp + 0x8u, c.ecx);  // 00222619 mov [ebp+0x08], ecx
    c.edx = R32(0x83CAE8u);  // 0022261C mov edx, [0x0083CAE8]
    W32(c.ebp + 0xCu, c.edx);  // 00222622 mov [ebp+0x0C], edx
    c.eax = R32(0x83CAECu);  // 00222625 mov eax, [0x0083CAEC]
    W32(c.ebp + 0x10u, c.eax);  // 0022262A mov [ebp+0x10], eax
    SetLow16(c.ecx, uint32_t(R16(0x83CAF0u)));  // 0022262D mov cx, word ptr [0x0083CAF0]
    W16(c.ebp + 0x14u, uint16_t((c.ecx & 0xFFFF)));  // 00222634 mov word ptr [ebp+0x14], cx
loc_00222638:
    c.edi = Pop(c);  // 00222638 pop edi
    SetLow8(c.eax, 0x1u);  // 00222639 mov al, 0x01
    c.esi = Pop(c);  // 0022263B pop esi
    c.ebp = Pop(c);  // 0022263C pop ebp
    W8(0x95EE01u, uint8_t((c.eax & 0xFF)));  // 0022263D mov byte ptr [0x0095EE01], al
    W8(0x95EE09u, uint8_t((c.eax & 0xFF)));  // 00222642 mov byte ptr [0x0095EE09], al
    W8(0x8DD1CCu, uint8_t((c.ebx & 0xFF)));  // 00222647 mov byte ptr [0x008DD1CC], bl
    c.eax = 0u;  // 0022264D xor eax, eax
    c.ebx = Pop(c);  // 0022264F pop ebx
    c.esp = c.esp + 0xC04u;  // 00222650 add esp, 0xC04
    return Ret(c);  // 00222656 ret
loc_00222657:
    c.edi = Pop(c);  // 00222657 pop edi
    W8(0x95EE09u, uint8_t(0x1u));  // 00222658 mov byte ptr [0x0095EE09], 0x01
    W8(0x8DD1CCu, uint8_t((c.ebx & 0xFF)));  // 0022265F mov byte ptr [0x008DD1CC], bl
    c.esi = Pop(c);  // 00222665 pop esi
loc_00222666:
    c.ebp = Pop(c);  // 00222666 pop ebp
    c.eax = 0u;  // 00222667 xor eax, eax
    c.ebx = Pop(c);  // 00222669 pop ebx
    c.esp = c.esp + 0xC04u;  // 0022266A add esp, 0xC04
    return Ret(c);  // 00222670 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(002221B0) { decomp::Sys_BuildLaunchCommand(ctx); }
