// qcommon/stream: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// Stream_LoadZpth (00290DF0)
// Stream_LoadZpth: the zone's path file handed to the level (0x2c6030: the file in eax, the size in ebx)
void Stream_LoadZpth(X86Context& c) {
    c.eax = R32(0x95F4F4u);  // 00290DF0 mov eax, [0x0095F4F4]
    Push(c, c.ebx);  // 00290DF5 push ebx
    c.ebx = R32(c.esp + 0xCu);  // 00290DF6 mov ebx, [esp+0x0C]
    Push(c, c.eax);  // 00290DFA push eax
    c.eax = R32(c.esp + 0xCu);  // 00290DFB mov eax, [esp+0x0C]
    CallAt(c, 0x002C6030, 0x00290E04);  // 00290DFF call 0x002C6030
    c.ebx = Pop(c);  // 00290E04 pop ebx
    return Ret(c);  // 00290E05 ret
}

// Stream_ReleaseZoneResources (00290E70)
// Stream_ReleaseZoneResources(record): in the zone's memory context, its mesh files, fonts, textures, animations,
// skeletons and effects released and its asset list dropped; the context left again (a tail call). eax, ecx and edx
// as that leaves them
void Stream_ReleaseZoneResources(X86Context& c) {
    Push(c, c.esi);  // 00290E70 push esi
    c.esi = R32(0x95F638u);  // 00290E71 mov esi, [0x0095F638]
    Push(c, c.edi);  // 00290E77 push edi
    c.edi = R32(c.ebx + 0x74u);  // 00290E78 mov edi, [ebx+0x74]
    CallAt(c, 0x0028F6C0, 0x00290E80);  // 00290E7B call 0x0028F6C0
    c.eax = R32(c.ebx + 0x74u);  // 00290E80 mov eax, [ebx+0x74]
    c.ecx = R32(0x95F630u);  // 00290E83 mov ecx, [0x0095F630]
    Push(c, c.eax);  // 00290E89 push eax
    Push(c, c.ecx);  // 00290E8A push ecx
    CallAt(c, 0x0028CE60, 0x00290E90);  // 00290E8B call 0x0028CE60
    c.ecx = R32(c.ebx + 0x74u);  // 00290E90 mov ecx, [ebx+0x74]
    c.eax = R32(0x95F630u);  // 00290E93 mov eax, [0x0095F630]
    CallAt(c, 0x0028CEF0, 0x00290E9D);  // 00290E98 call 0x0028CEF0
    c.edx = R32(0x95F630u);  // 00290E9D mov edx, [0x0095F630]
    c.eax = R32(c.ebx + 0x74u);  // 00290EA3 mov eax, [ebx+0x74]
    Push(c, c.edx);  // 00290EA6 push edx
    CallAt(c, 0x0028CF40, 0x00290EAC);  // 00290EA7 call 0x0028CF40
    c.eax = R32(c.ebx + 0x74u);  // 00290EAC mov eax, [ebx+0x74]
    c.ecx = R32(0x95F630u);  // 00290EAF mov ecx, [0x0095F630]
    Push(c, c.eax);  // 00290EB5 push eax
    Push(c, c.ecx);  // 00290EB6 push ecx
    CallAt(c, 0x00290C00, 0x00290EBC);  // 00290EB7 call 0x00290C00
    c.edx = R32(0x95F630u);  // 00290EBC mov edx, [0x0095F630]
    c.eax = R32(c.ebx + 0x74u);  // 00290EC2 mov eax, [ebx+0x74]
    Push(c, c.edx);  // 00290EC5 push edx
    CallAt(c, 0x0028CDE0, 0x00290ECB);  // 00290EC6 call 0x0028CDE0
    c.ecx = R32(c.ebx + 0x74u);  // 00290ECB mov ecx, [ebx+0x74]
    c.eax = R32(0x95F630u);  // 00290ECE mov eax, [0x0095F630]
    CallAt(c, 0x0028CD60, 0x00290ED8);  // 00290ED3 call 0x0028CD60
    c.eax = R32(c.ebx + 0x74u);  // 00290ED8 mov eax, [ebx+0x74]
    c.ecx = R32(0x95F630u);  // 00290EDB mov ecx, [0x0095F630]
    c.edx = R32(0x95F638u);  // 00290EE1 mov edx, [0x0095F638]
    c.edi = Pop(c);  // 00290EE7 pop edi
    W32(c.ecx + c.eax * 4 + 0x5Cu, 0x0u);  // 00290EE8 mov dword ptr [ecx+eax*4+0x5C], 0x00
    c.esi = Pop(c);  // 00290EF0 pop esi
    return Jump(c, 0x0028C690);  // 00290EF1 jmp 0x0028C690
}

// Stream_UnloadNotifyManagers (00290F00)
// Stream_UnloadNotifyManagers(record): in the zone's memory context, each unload listener told (its second virtual,
// with the zone id), the zone's scripts and code notes freed, the context left again. Returns what the pop leaves
void Stream_UnloadNotifyManagers(X86Context& c) {
    Push(c, c.ebx);  // 00290F00 push ebx
    Push(c, c.ebp);  // 00290F01 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 00290F02 mov ebp, [esp+0x0C]
    Push(c, c.esi);  // 00290F06 push esi
    c.esi = R32(0x95F638u);  // 00290F07 mov esi, [0x0095F638]
    Push(c, c.edi);  // 00290F0D push edi
    c.edi = R32(c.ebp + 0x74u);  // 00290F0E mov edi, [ebp+0x74]
    CallAt(c, 0x0028F6C0, 0x00290F16);  // 00290F11 call 0x0028F6C0
    c.edi = R32(0x9719F8u);  // 00290F16 mov edi, [0x009719F8]
    c.ebx = R32(c.ebp + 0x74u);  // 00290F1C mov ebx, [ebp+0x74]
    c.esi = 0x9719FCu;  // 00290F1F mov esi, 0x9719FC
    c.edi = c.edi * 4 + 0x9719FCu;  // 00290F24 lea edi, [edi*4+0x9719FC]
    if (c.edi == c.esi) goto loc_00290F3F;  // 00290F2D jz 0x00290F3F
loc_00290F30:
    c.ecx = R32(c.esi);  // 00290F30 mov ecx, [esi]
    c.eax = R32(c.ecx);  // 00290F32 mov eax, [ecx]
    Push(c, c.ebx);  // 00290F34 push ebx
    CallAt(c, R32(c.eax + 0x4u), 0x00290F38);  // 00290F35 call [eax+0x04]
    c.esi = c.esi + 0x4u;  // 00290F38 add esi, 0x04
    if (c.esi != c.edi) goto loc_00290F30;  // 00290F3D jnz 0x00290F30
loc_00290F3F:
    c.ecx = R32(c.ebp + 0x74u);  // 00290F3F mov ecx, [ebp+0x74]
    Push(c, c.ecx);  // 00290F42 push ecx
    CallAt(c, 0x0023B5C0, 0x00290F48);  // 00290F43 call 0x0023B5C0
    c.ebx = R32(c.ebp + 0x74u);  // 00290F48 mov ebx, [ebp+0x74]
    c.esp = c.esp + 0x4u;  // 00290F4B add esp, 0x04
    CallAt(c, 0x002C4020, 0x00290F53);  // 00290F4E call 0x002C4020
    c.edx = R32(0x95F638u);  // 00290F53 mov edx, [0x0095F638]
    CallAt(c, 0x0028C690, 0x00290F5E);  // 00290F59 call 0x0028C690
    c.edi = Pop(c);  // 00290F5E pop edi
    c.esi = Pop(c);  // 00290F5F pop esi
    c.ebp = Pop(c);  // 00290F60 pop ebp
    c.ebx = Pop(c);  // 00290F61 pop ebx
    return Ret(c, 0x4);  // 00290F62 ret 0x04
}

// Stream_UpdateUnload (00290F70)
// Stream_UpdateUnload(record): the zone's next unload step: 4 the managers told (then 5), 5 its resources released
// (then 6), 6 its memory freed and its zone info released. eax as the step leaves it (another step: the step less 6)
void Stream_UpdateUnload(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 00290F70 push ebx
    c.ebx = c.eax;  // 00290F71 mov ebx, eax
    c.eax = R32(c.ebx + 0xE0u);  // 00290F73 mov eax, [ebx+0xE0]
    ua = c.eax; ub = 0x4u;
    c.eax = c.eax - 0x4u;  // 00290F79 sub eax, 0x04
    if (ua != ub) {  // 00290F7C jz 0x00290FC5
        c.eax = c.eax - 1u;  // 00290F7E dec eax
        if (c.eax != 0) {  // 00290F7F jz 0x00290FB4
            c.eax = c.eax - 1u;  // 00290F81 dec eax
            if (c.eax != 0) goto loc_00290FD5;  // 00290F82 jnz 0x00290FD5
            Push(c, c.ebx);  // 00290F84 push ebx
            CallAt(c, 0x0028F1A0, 0x00290F8A);  // 00290F85 call 0x0028F1A0
            c.eax = R32(c.ebx + 0x78u);  // 00290F8A mov eax, [ebx+0x78]
            if (c.eax == 0) {  // 00290F8F jnz 0x00290FA3
                c.eax = R32(c.ebx + 0x74u);  // 00290F91 mov eax, [ebx+0x74]
                c.ecx = R32(0x95F638u);  // 00290F94 mov ecx, [0x0095F638]
                Push(c, c.eax);  // 00290F9A push eax
                CallAt(c, 0x0028E550, 0x00290FA0);  // 00290F9B call 0x0028E550
                W32(c.ebx + 0x78u, c.eax);  // 00290FA0 mov [ebx+0x78], eax
            }
            c.ecx = R32(c.ebx + 0x78u);  // 00290FA3 mov ecx, [ebx+0x78]
            c.edx = R32(c.ecx + 0x4u);  // 00290FA6 mov edx, [ecx+0x04]
            Push(c, c.edx);  // 00290FA9 push edx
            CallAt(c, 0x002FB420, 0x00290FAF);  // 00290FAA call 0x002FB420
            c.esp = c.esp + 0x4u;  // 00290FAF add esp, 0x04
            c.ebx = Pop(c);  // 00290FB2 pop ebx
            return Ret(c);  // 00290FB3 ret
        }
        CallAt(c, 0x00290E70, 0x00290FB9);  // 00290FB4 call 0x00290E70
        W32(c.ebx + 0xE0u, 0x6u);  // 00290FB9 mov dword ptr [ebx+0xE0], 0x06
        c.ebx = Pop(c);  // 00290FC3 pop ebx
        return Ret(c);  // 00290FC4 ret
    }
    Push(c, c.ebx);  // 00290FC5 push ebx
    CallAt(c, 0x00290F00, 0x00290FCB);  // 00290FC6 call 0x00290F00
    W32(c.ebx + 0xE0u, 0x5u);  // 00290FCB mov dword ptr [ebx+0xE0], 0x05
loc_00290FD5:
    c.ebx = Pop(c);  // 00290FD5 pop ebx
    return Ret(c);  // 00290FD6 ret
}

// Stream_BeginZoneUnload (00291280)
// Stream_BeginZoneUnload(system, index): the zone at that index of the system (+0x38 its records) becomes the one
// unloading (+0x20 the index, +0x10 set, +0x354 its zone info, looked up once and kept), a kind 6 zone taken off the
// system's count (+0x578); its read cancelled if one is running, unload step 4 and request state 2 set, its cell
// meshes released. Returns what that leaves in eax
void Stream_BeginZoneUnload(X86Context& c) {
    W32(c.edi + 0x20u, c.eax);  // 00291280 mov [edi+0x20], eax
    W32(c.edi + 0x10u, 0x1u);  // 00291283 mov dword ptr [edi+0x10], 0x01
    Push(c, c.esi);  // 0029128A push esi
    c.esi = R32(c.edi + c.eax * 4 + 0x38u);  // 0029128B mov esi, [edi+eax*4+0x38]
    c.eax = R32(c.esi + 0x78u);  // 0029128F mov eax, [esi+0x78]
    if (c.eax == 0) {  // 00291294 jnz 0x002912A8
        c.eax = R32(c.esi + 0x74u);  // 00291296 mov eax, [esi+0x74]
        c.ecx = R32(0x95F638u);  // 00291299 mov ecx, [0x0095F638]
        Push(c, c.eax);  // 0029129F push eax
        CallAt(c, 0x0028E550, 0x002912A5);  // 002912A0 call 0x0028E550
        W32(c.esi + 0x78u, c.eax);  // 002912A5 mov [esi+0x78], eax
    }
    c.eax = R32(c.esi + 0x78u);  // 002912A8 mov eax, [esi+0x78]
    W32(c.edi + 0x354u, c.eax);  // 002912AB mov [edi+0x354], eax
    if (R32(c.esi + 0x48u) == 0x6u) {  // 002912B5 jnz 0x002912BD
        W32(c.edi + 0x578u, R32(c.edi + 0x578u) - 1u);  // 002912B7 dec [edi+0x578]
    }
    if (R32(c.esi + 0xDCu) == 0x1u) {  // 002912C4 jnz 0x002912CC
        Push(c, c.esi);  // 002912C6 push esi
        CallAt(c, 0x0028F2F0, 0x002912CC);  // 002912C7 call 0x0028F2F0
    }
    c.ecx = R32(c.esi + 0x74u);  // 002912CC mov ecx, [esi+0x74]
    c.edx = R32(0x95F640u);  // 002912CF mov edx, [0x0095F640]
    Push(c, c.ecx);  // 002912D5 push ecx
    Push(c, c.edx);  // 002912D6 push edx
    W32(c.esi + 0xE0u, 0x4u);  // 002912D7 mov dword ptr [esi+0xE0], 0x04
    W32(c.esi + 0xDCu, 0x2u);  // 002912E1 mov dword ptr [esi+0xDC], 0x02
    CallAt(c, 0x00290FE0, 0x002912F0);  // 002912EB call 0x00290FE0
    c.esi = Pop(c);  // 002912F0 pop esi
    return Ret(c);  // 002912F1 ret
}

// Stream_LoadXmpb (00291300)
// Stream_LoadXmpb: a skinned model's table (+0x18) relocated, its skeletons resolved (Stream_ResolveXmpbSkeletons),
// the model put in its manager's slot
void Stream_LoadXmpb(X86Context& c) {
    Push(c, c.ebx);  // 00291300 push ebx
    Push(c, c.esi);  // 00291301 push esi
    c.esi = R32(c.esp + 0x10u);  // 00291302 mov esi, [esp+0x10]
    c.ebx = R32(c.esi + 0x18u);  // 00291306 mov ebx, [esi+0x18]
    Push(c, c.edi);  // 00291309 push edi
    c.edi = R32(0x95F6B0u);  // 0029130A mov edi, [0x0095F6B0]
    c.ebx = c.ebx + c.esi;  // 00291310 add ebx, esi
    Push(c, c.esi);  // 00291312 push esi
    c.ecx = c.ebx;  // 00291313 mov ecx, ebx
    W32(c.esi + 0x18u, c.ebx);  // 00291315 mov [esi+0x18], ebx
    CallAt(c, 0x00055B00, 0x0029131D);  // 00291318 call 0x00055B00
    c.ebx = R32(c.esp + 0x1Cu);  // 0029131D mov ebx, [esp+0x1C]
    Push(c, c.ebx);  // 00291321 push ebx
    Push(c, c.esi);  // 00291322 push esi
    CallAt(c, 0x00241D00, 0x00291328);  // 00291323 call 0x00241D00
    W32(c.edi + c.ebx * 4 + 0x4u, c.esi);  // 00291328 mov [edi+ebx*4+0x04], esi
    c.edi = Pop(c);  // 0029132C pop edi
    c.esi = Pop(c);  // 0029132D pop esi
    c.ebx = Pop(c);  // 0029132E pop ebx
    return Ret(c);  // 0029132F ret
}

// Stream_SetViewPosition (002914F0)
// Stream_SetViewPosition: the view's cell (-1: nothing done) and position (copied to +0x1b0) given to the pak: each
// zone graph node from the first (+0x1cc, linked by +0x3c) gets its visible cell (+0x44) from its cell list (+0x20,
// count +0x1c; 0x00024da0 with the position in ebx) and each of its portals (+0x38, count +0x34) its open flag
// (0x00024df0); when anything changed (or the graph changed: +0x1c8 against +0x1d0, or force) the zone distances are
// worked out again (Stream_UpdateZoneDistances 0x0028fdb0). The game keeps its changed flag in the low byte of the
// pak argument's slot, as here. eax, ecx and edx as the game leaves them
void Stream_SetViewPosition(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x8u);  // 002914F0 mov ecx, [esp+0x08]
    c.esp = c.esp - 0x8u;  // 002914F4 sub esp, 0x08
    ua = c.ecx; ub = 0xFFFFFFFFu;
    Push(c, c.ebp);  // 002914FA push ebp
    c.ebp = R32(c.esp + 0x10u);  // 002914FB mov ebp, [esp+0x10]
    if (ua == ub) goto loc_00291606;  // 002914FF jz 0x00291606
    c.edx = R32(c.esp + 0x18u);  // 00291505 mov edx, [esp+0x18]
    Push(c, c.esi);  // 00291509 push esi
    c.esi = R32(c.edx);  // 0029150A mov esi, [edx]
    c.eax = c.ebp + 0x1B0u;  // 0029150C lea eax, [ebp+0x1B0]
    W32(c.eax, c.esi);  // 00291512 mov [eax], esi
    c.esi = R32(c.edx + 0x4u);  // 00291514 mov esi, [edx+0x04]
    W32(c.eax + 0x4u, c.esi);  // 00291517 mov [eax+0x04], esi
    c.esi = R32(c.edx + 0x8u);  // 0029151A mov esi, [edx+0x08]
    W32(c.eax + 0x8u, c.esi);  // 0029151D mov [eax+0x08], esi
    c.edx = R32(c.edx + 0xCu);  // 00291520 mov edx, [edx+0x0C]
    W32(c.eax + 0xCu, c.edx);  // 00291523 mov [eax+0x0C], edx
    c.eax = R32(c.ebp + 0x1D0u);  // 00291526 mov eax, [ebp+0x1D0]
    ua = R32(c.ebp + 0x1C8u); ub = c.eax;
    Push(c, c.edi);  // 00291532 push edi
    c.edi = R32(c.ebp + 0x1CCu);  // 00291533 mov edi, [ebp+0x1CC]
    W8(c.esp + 0x18u, uint8_t((ua != ub) ? 1u : 0u));  // 00291539 setnz byte ptr [esp+0x18]
    ua = c.edi; ub = 0xFFFFFFFFu;
    W32(c.ebp + 0x1C4u, c.ecx);  // 00291541 mov [ebp+0x1C4], ecx
    W32(c.ebp + 0x1C8u, c.eax);  // 00291547 mov [ebp+0x1C8], eax
    W32(c.esp + 0xCu, c.edi);  // 0029154D mov [esp+0x0C], edi
    if (ua == ub) goto loc_002915EE;  // 00291551 jz 0x002915EE
    Push(c, c.ebx);  // 00291557 push ebx
    goto loc_00291562;  // 00291558 jmp 0x00291562
loc_0029155A:
    c.edi = R32(c.esp + 0x10u);  // 0029155A mov edi, [esp+0x10]
    c.ecx = R32(c.esp + 0x20u);  // 0029155E mov ecx, [esp+0x20]
loc_00291562:
    c.esi = R32(c.ebp + c.edi * 4 + 0x4u);  // 00291562 mov esi, [ebp+edi*4+0x04]
    c.eax = R32(c.esi + 0x44u);  // 00291566 mov eax, [esi+0x44]
    ua = c.ecx; ub = R32(c.esi + 0x1Cu);
    W32(c.esp + 0x14u, c.eax);  // 0029156C mov [esp+0x14], eax
    c.eax = c.ecx;  // 00291570 mov eax, ecx
    if (ua >= ub) {  // 00291572 jb 0x00291576
        c.eax = 0u;  // 00291574 xor eax, eax
    }
    c.ecx = R32(c.esi + 0x20u);  // 00291576 mov ecx, [esi+0x20]
    c.edx = R32(c.ecx + c.eax * 4);  // 00291579 mov edx, [ecx+eax*4]
    c.ebx = R32(c.esp + 0x24u);  // 0029157C mov ebx, [esp+0x24]
    Push(c, c.edx);  // 00291580 push edx
    CallAt(c, 0x00024DA0, 0x00291586);  // 00291581 call 0x00024DA0
    W32(c.esi + 0x44u, c.eax);  // 00291586 mov [esi+0x44], eax
    c.eax = R32(c.esi + 0x34u);  // 00291589 mov eax, [esi+0x34]
    c.ebx = 0u;  // 0029158C xor ebx, ebx
    if (int32_t(c.eax) == 0) goto loc_002915CB;  // 00291590 jbe 0x002915CB
loc_00291592:
    ua = c.ebx; ub = R32(c.esi + 0x34u);
    c.eax = c.ebx;  // 00291595 mov eax, ebx
    if (ua >= ub) {  // 00291597 jb 0x0029159B
        c.eax = 0u;  // 00291599 xor eax, eax
    }
    c.ecx = R32(c.esi + 0x38u);  // 0029159B mov ecx, [esi+0x38]
    c.edx = R32(c.esp + 0x24u);  // 0029159E mov edx, [esp+0x24]
    c.edi = R32(c.ecx + c.eax * 4);  // 002915A2 mov edi, [ecx+eax*4]
    Push(c, c.edx);  // 002915A5 push edx
    CallAt(c, 0x00024DF0, 0x002915AB);  // 002915A6 call 0x00024DF0
    ua = R32(c.edi); ub = 0x0u;
    c.edx = (c.eax & 0xFF);  // 002915AE movzx edx, al
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 002915B1 setnz cl
    ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
    W32(c.edi, c.edx);  // 002915B6 mov [edi], edx
    if (ua != ub) {  // 002915B8 jz 0x002915BF
        W8(c.esp + 0x1Cu, uint8_t(0x1u));  // 002915BA mov byte ptr [esp+0x1C], 0x01
    }
    c.eax = R32(c.esi + 0x34u);  // 002915BF mov eax, [esi+0x34]
    c.ebx = c.ebx + 1u;  // 002915C2 inc ebx
    if (c.ebx < c.eax) goto loc_00291592;  // 002915C5 jb 0x00291592
    c.edi = R32(c.esp + 0x10u);  // 002915C7 mov edi, [esp+0x10]
loc_002915CB:
    c.eax = R32(c.esp + 0x14u);  // 002915CB mov eax, [esp+0x14]
    if (c.eax != R32(c.esi + 0x44u)) {  // 002915D2 jz 0x002915D9
        W8(c.esp + 0x1Cu, uint8_t(0x1u));  // 002915D4 mov byte ptr [esp+0x1C], 0x01
    }
    c.ecx = R32(c.ebp + c.edi * 4 + 0x4u);  // 002915D9 mov ecx, [ebp+edi*4+0x04]
    c.eax = R32(c.ecx + 0x3Cu);  // 002915DD mov eax, [ecx+0x3C]
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x10u, c.eax);  // 002915E3 mov [esp+0x10], eax
    if (ua != ub) goto loc_0029155A;  // 002915E7 jnz 0x0029155A
    c.ebx = Pop(c);  // 002915ED pop ebx
loc_002915EE:
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x18u)));  // 002915EE mov al, byte ptr [esp+0x18]
    ua = (c.eax & 0xFF);
    c.edi = Pop(c);  // 002915F4 pop edi
    c.esi = Pop(c);  // 002915F5 pop esi
    if (ua == 0) {  // 002915F6 jnz 0x00291600
        SetLow8(c.eax, uint32_t(R8(c.esp + 0x1Cu)));  // 002915F8 mov al, byte ptr [esp+0x1C]
        if ((c.eax & 0xFF) == 0) goto loc_00291606;  // 002915FE jz 0x00291606
    }
    Push(c, c.ebp);  // 00291600 push ebp
    CallAt(c, 0x0028FDB0, 0x00291606);  // 00291601 call 0x0028FDB0
loc_00291606:
    c.ebp = Pop(c);  // 00291606 pop ebp
    c.esp = c.esp + 0x8u;  // 00291607 add esp, 0x08
    return Ret(c, 0x10);  // 0029160A ret 0x10
}

// Stream_LoadZbb (00291920)
// Stream_LoadZbb: the zone's bounding boxes parsed (Stream_ParseZbb, removing its arguments)
void Stream_LoadZbb(X86Context& c) {
    c.eax = R32(c.esp + 0x10u);  // 00291920 mov eax, [esp+0x10]
    c.ecx = R32(c.esp + 0x8u);  // 00291924 mov ecx, [esp+0x08]
    c.edx = R32(0x95F640u);  // 00291928 mov edx, [0x0095F640]
    Push(c, c.eax);  // 0029192E push eax
    Push(c, c.ecx);  // 0029192F push ecx
    Push(c, c.edx);  // 00291930 push edx
    CallAt(c, 0x00291610, 0x00291936);  // 00291931 call 0x00291610
    return Ret(c);  // 00291936 ret
}

// Stream_GetLoadHandler (00292420)
// Stream_GetLoadHandler: the loader of a stream file type: the type's name (eax) hashed into a key on the frame
// (0x11060, ecx the key), whose hash picks the loader by the game's compare tree; 0 for none. ecx and edx as the
// hash leaves them
void Stream_GetLoadHandler(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x20u;  // 00292420 sub esp, 0x20
    Push(c, c.eax);  // 00292423 push eax
    c.ecx = c.esp + 0x4u;  // 00292424 lea ecx, [esp+0x04]
    CallAt(c, 0x00011060, 0x0029242D);  // 00292428 call 0x00011060
    c.eax = R32(c.eax);  // 0029242D mov eax, [eax]
    if (c.eax <= 0x1EDC2u) {  // 00292434 jnbe 0x0029254F
        if (c.eax != 0x1EDC2u) {  // 0029243A jz 0x00292546
            if (c.eax <= 0x19C07u) {  // 00292445 jnbe 0x002924CE
                if (c.eax != 0x19C07u) {  // 0029244B jz 0x002924C5
                    if (c.eax <= 0x18665u) {  // 00292452 jnbe 0x00292491
                        if (c.eax != 0x18665u) {  // 00292454 jz 0x00292488
                            ua = c.eax; ub = 0xC07u;
                            c.eax = c.eax - 0xC07u;  // 00292456 sub eax, 0xC07
                            if (ua != ub) {  // 0029245B jz 0x0029247F
                                ua = c.eax; ub = 0xDBu;
                                c.eax = c.eax - 0xDBu;  // 0029245D sub eax, 0xDB
                                if (ua != ub) {  // 00292462 jz 0x00292476
                                    ua = c.eax; ub = 0x60u;
                                    c.eax = c.eax - 0x60u;  // 00292464 sub eax, 0x60
                                    if (ua != ub) goto loc_00292629;  // 00292467 jnz 0x00292629
                                    c.eax = 0x28EE50u;  // 0029246D mov eax, 0x28EE50
                                    c.esp = c.esp + 0x20u;  // 00292472 add esp, 0x20
                                    return Ret(c);  // 00292475 ret
                                }
                                c.eax = 0x28EE20u;  // 00292476 mov eax, 0x28EE20
                                c.esp = c.esp + 0x20u;  // 0029247B add esp, 0x20
                                return Ret(c);  // 0029247E ret
                            }
                            c.eax = 0x2D0D40u;  // 0029247F mov eax, 0x2D0D40
                            c.esp = c.esp + 0x20u;  // 00292484 add esp, 0x20
                            return Ret(c);  // 00292487 ret
                        }
                        c.eax = 0x2911C0u;  // 00292488 mov eax, 0x2911C0
                        c.esp = c.esp + 0x20u;  // 0029248D add esp, 0x20
                        return Ret(c);  // 00292490 ret
                    }
                    if (c.eax != 0x186F2u) {  // 00292496 jz 0x002924BC
                        if (c.eax != 0x194E6u) {  // 0029249D jz 0x002924B3
                            if (c.eax != 0x195E9u) goto loc_00292629;  // 002924A4 jnz 0x00292629
                            c.eax = 0x28E030u;  // 002924AA mov eax, 0x28E030
                            c.esp = c.esp + 0x20u;  // 002924AF add esp, 0x20
                            return Ret(c);  // 002924B2 ret
                        }
                        c.eax = 0x28FC60u;  // 002924B3 mov eax, 0x28FC60
                        c.esp = c.esp + 0x20u;  // 002924B8 add esp, 0x20
                        return Ret(c);  // 002924BB ret
                    }
                    c.eax = 0x23A1B0u;  // 002924BC mov eax, 0x23A1B0
                    c.esp = c.esp + 0x20u;  // 002924C1 add esp, 0x20
                    return Ret(c);  // 002924C4 ret
                }
                c.eax = 0x2CABA0u;  // 002924C5 mov eax, 0x2CABA0
                c.esp = c.esp + 0x20u;  // 002924CA add esp, 0x20
                return Ret(c);  // 002924CD ret
            }
            if (c.eax <= 0x1C00Eu) {  // 002924D3 jnbe 0x00292514
                if (c.eax != 0x1C00Eu) {  // 002924D5 jz 0x0029250B
                    if (c.eax != 0x19CF3u) {  // 002924DC jz 0x00292502
                        if (c.eax != 0x19DE7u) {  // 002924E3 jz 0x002924F9
                            if (c.eax != 0x1A8ACu) goto loc_00292629;  // 002924EA jnz 0x00292629
                            c.eax = 0x290E10u;  // 002924F0 mov eax, 0x290E10
                            c.esp = c.esp + 0x20u;  // 002924F5 add esp, 0x20
                            return Ret(c);  // 002924F8 ret
                        }
                        c.eax = 0x299250u;  // 002924F9 mov eax, 0x299250
                        c.esp = c.esp + 0x20u;  // 002924FE add esp, 0x20
                        return Ret(c);  // 00292501 ret
                    }
                    c.eax = 0x290E50u;  // 00292502 mov eax, 0x290E50
                    c.esp = c.esp + 0x20u;  // 00292507 add esp, 0x20
                    return Ret(c);  // 0029250A ret
                }
                c.eax = 0x2EE680u;  // 0029250B mov eax, 0x2EE680
                c.esp = c.esp + 0x20u;  // 00292510 add esp, 0x20
                return Ret(c);  // 00292513 ret
            }
            ua = c.eax; ub = 0x1C267u;
            c.eax = c.eax - 0x1C267u;  // 00292514 sub eax, 0x1C267
            if (ua != ub) {  // 00292519 jz 0x0029253D
                ua = c.eax; ub = 0x7Bu;
                c.eax = c.eax - 0x7Bu;  // 0029251B sub eax, 0x7B
                if (ua != ub) {  // 0029251E jz 0x00292534
                    ua = c.eax; ub = 0x2140u;
                    c.eax = c.eax - 0x2140u;  // 00292520 sub eax, 0x2140
                    if (ua != ub) goto loc_00292629;  // 00292525 jnz 0x00292629
                    c.eax = 0x291920u;  // 0029252B mov eax, 0x291920
                    c.esp = c.esp + 0x20u;  // 00292530 add esp, 0x20
                    return Ret(c);  // 00292533 ret
                }
                c.eax = 0x28EE00u;  // 00292534 mov eax, 0x28EE00
                c.esp = c.esp + 0x20u;  // 00292539 add esp, 0x20
                return Ret(c);  // 0029253C ret
            }
            c.eax = 0x2B7010u;  // 0029253D mov eax, 0x2B7010
            c.esp = c.esp + 0x20u;  // 00292542 add esp, 0x20
            return Ret(c);  // 00292545 ret
        }
        c.eax = 0x290730u;  // 00292546 mov eax, 0x290730
        c.esp = c.esp + 0x20u;  // 0029254B add esp, 0x20
        return Ret(c);  // 0029254E ret
    }
    if (c.eax <= 0x6F24544u) {  // 00292554 jnbe 0x002925DB
        if (c.eax != 0x6F24544u) {  // 0029255A jz 0x002925D2
            if (c.eax <= 0x3CCEE8u) {  // 00292561 jnbe 0x002925A2
                if (c.eax != 0x3CCEE8u) {  // 00292563 jz 0x00292599
                    if (c.eax != 0x312AE2u) {  // 0029256A jz 0x00292590
                        if (c.eax != 0x315E22u) {  // 00292571 jz 0x00292587
                            if (c.eax != 0x37CEE8u) goto loc_00292629;  // 00292578 jnz 0x00292629
                            c.eax = 0x2906F0u;  // 0029257E mov eax, 0x2906F0
                            c.esp = c.esp + 0x20u;  // 00292583 add esp, 0x20
                            return Ret(c);  // 00292586 ret
                        }
                        c.eax = 0x2AEB70u;  // 00292587 mov eax, 0x2AEB70
                        c.esp = c.esp + 0x20u;  // 0029258C add esp, 0x20
                        return Ret(c);  // 0029258F ret
                    }
                    c.eax = 0x28D120u;  // 00292590 mov eax, 0x28D120
                    c.esp = c.esp + 0x20u;  // 00292595 add esp, 0x20
                    return Ret(c);  // 00292598 ret
                }
                c.eax = 0x290DF0u;  // 00292599 mov eax, 0x290DF0
                c.esp = c.esp + 0x20u;  // 0029259E add esp, 0x20
                return Ret(c);  // 002925A1 ret
            }
            if (c.eax != 0x3DBA62u) {  // 002925A7 jz 0x002925C9
                if (c.eax != 0x6172A73u) {  // 002925AE jz 0x002925C0
                    if (c.eax != 0x673C1D0u) goto loc_00292629;  // 002925B5 jnz 0x00292629
                    c.eax = 0x290E30u;  // 002925B7 mov eax, 0x290E30
                    c.esp = c.esp + 0x20u;  // 002925BC add esp, 0x20
                    return Ret(c);  // 002925BF ret
                }
                c.eax = 0x28EE80u;  // 002925C0 mov eax, 0x28EE80
                c.esp = c.esp + 0x20u;  // 002925C5 add esp, 0x20
                return Ret(c);  // 002925C8 ret
            }
            c.eax = 0x291300u;  // 002925C9 mov eax, 0x291300
            c.esp = c.esp + 0x20u;  // 002925CE add esp, 0x20
            return Ret(c);  // 002925D1 ret
        }
        c.eax = 0x28D0E0u;  // 002925D2 mov eax, 0x28D0E0
        c.esp = c.esp + 0x20u;  // 002925D7 add esp, 0x20
        return Ret(c);  // 002925DA ret
    }
    if (c.eax <= 0xF61019ECu) {  // 002925E0 jnbe 0x00292614
        if (c.eax == 0xF61019ECu) goto loc_00292638;  // 002925E2 jz 0x00292638
        if (c.eax != 0x7098805u) {  // 002925E9 jz 0x0029260B
            if (c.eax != 0x73134CCu) {  // 002925F0 jz 0x00292602
                if (c.eax != 0xC05242F2u) goto loc_00292629;  // 002925F7 jnz 0x00292629
                c.eax = 0x298570u;  // 002925F9 mov eax, 0x298570
                c.esp = c.esp + 0x20u;  // 002925FE add esp, 0x20
                return Ret(c);  // 00292601 ret
            }
            c.eax = 0x3393F0u;  // 00292602 mov eax, 0x3393F0
            c.esp = c.esp + 0x20u;  // 00292607 add esp, 0x20
            return Ret(c);  // 0029260A ret
        }
        c.eax = 0x28BEA0u;  // 0029260B mov eax, 0x28BEA0
        c.esp = c.esp + 0x20u;  // 00292610 add esp, 0x20
        return Ret(c);  // 00292613 ret
    }
    if (c.eax == 0xF611354Du) goto loc_00292641;  // 00292619 jz 0x00292641
    if (c.eax == 0xF6171A08u) goto loc_00292638;  // 00292620 jz 0x00292638
    if (c.eax == 0xF61820CCu) goto loc_0029262F;  // 00292627 jz 0x0029262F
loc_00292629:
    c.eax = 0u;  // 00292629 xor eax, eax
    c.esp = c.esp + 0x20u;  // 0029262B add esp, 0x20
    return Ret(c);  // 0029262E ret
loc_0029262F:
    c.eax = 0x2907F0u;  // 0029262F mov eax, 0x2907F0
    c.esp = c.esp + 0x20u;  // 00292634 add esp, 0x20
    return Ret(c);  // 00292637 ret
loc_00292638:
    c.eax = 0x290920u;  // 00292638 mov eax, 0x290920
    c.esp = c.esp + 0x20u;  // 0029263D add esp, 0x20
    return Ret(c);  // 00292640 ret
loc_00292641:
    c.eax = 0x290760u;  // 00292641 mov eax, 0x290760
    c.esp = c.esp + 0x20u;  // 00292646 add esp, 0x20
    return Ret(c);  // 00292649 ret
}

// Stream_LoadTabled (00299250)
// a file with a pointer table at +0x18 put in slot +4 of a manager (Stream_LoadAitb, Stream_LoadDb). eax the slot
void Stream_LoadTabled(X86Context& c) {
    Push(c, c.esi);  // 00299250 push esi
    c.esi = R32(c.esp + 0xCu);  // 00299251 mov esi, [esp+0x0C]
    c.ecx = R32(c.esi + 0x18u);  // 00299255 mov ecx, [esi+0x18]
    Push(c, c.edi);  // 00299258 push edi
    c.edi = R32(0x95F5ACu);  // 00299259 mov edi, [0x0095F5AC]
    c.ecx = c.ecx + c.esi;  // 0029925F add ecx, esi
    Push(c, c.esi);  // 00299261 push esi
    W32(c.esi + 0x18u, c.ecx);  // 00299262 mov [esi+0x18], ecx
    CallAt(c, 0x00055B00, 0x0029926A);  // 00299265 call 0x00055B00
    c.eax = R32(c.esp + 0x18u);  // 0029926A mov eax, [esp+0x18]
    W32(c.edi + c.eax * 4 + 0x4u, c.esi);  // 0029926E mov [edi+eax*4+0x04], esi
    c.edi = Pop(c);  // 00299272 pop edi
    c.esi = Pop(c);  // 00299273 pop esi
    return Ret(c);  // 00299274 ret
}

// Stream_RelocateAnimTrees (002AEAB0)
// Stream_RelocateAnimTrees: an anim tree file (esi): its table (+8) relocated, the file kept at +4 of the given
// record, and every tree's (12 bytes from +4: count +4, nodes +8) nodes (0x38 bytes) given clear +0x24 and +0x28
void Stream_RelocateAnimTrees(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.edx = R32(c.esi + 0x8u);  // 002AEAB0 mov edx, [esi+0x08]
    Push(c, c.ebx);  // 002AEAB3 push ebx
    c.edx = c.edx + c.esi;  // 002AEAB4 add edx, esi
    Push(c, c.edi);  // 002AEAB6 push edi
    Push(c, c.esi);  // 002AEAB7 push esi
    c.ecx = c.edx;  // 002AEAB8 mov ecx, edx
    W32(c.esi + 0x8u, c.edx);  // 002AEABA mov [esi+0x08], edx
    CallAt(c, 0x00055B00, 0x002AEAC2);  // 002AEABD call 0x00055B00
    c.eax = R32(c.esp + 0xCu);  // 002AEAC2 mov eax, [esp+0x0C]
    W32(c.eax + 0x4u, c.esi);  // 002AEAC6 mov [eax+0x04], esi
    c.ecx = R32(c.esi);  // 002AEAC9 mov ecx, [esi]
    c.edi = 0u;  // 002AEACB xor edi, edi
    c.ebx = 0u;  // 002AEACD xor ebx, ebx
    if (c.ecx <= c.edi) goto loc_002AEB16;  // 002AEAD1 jbe 0x002AEB16
    Push(c, c.ebp);  // 002AEAD3 push ebp
loc_002AEAD4:
    c.edx = R32(c.esi + 0x4u);  // 002AEAD4 mov edx, [esi+0x04]
    ua = c.ebx; ub = c.ecx;
    c.eax = c.ebx;  // 002AEAD9 mov eax, ebx
    if (ua >= ub) c.eax = c.edi;  // 002AEADB cmovnb eax, edi
    c.ecx = c.eax + c.eax * 2;  // 002AEADE lea ecx, [eax+eax*2]
    c.eax = R32(c.edx + c.ecx * 4 + 0x4u);  // 002AEAE1 mov eax, [edx+ecx*4+0x04]
    c.edx = c.edx + c.ecx * 4;  // 002AEAE5 lea edx, [edx+ecx*4]
    c.ecx = 0u;  // 002AEAE8 xor ecx, ecx
    if (c.eax <= c.edi) goto loc_002AEB0E;  // 002AEAEC jbe 0x002AEB0E
    // 002AEAEE mov edi, edi (filler)
loc_002AEAF0:
    ua = c.ecx; ub = R32(c.edx + 0x4u);
    c.ebp = R32(c.edx + 0x8u);  // 002AEAF3 mov ebp, [edx+0x08]
    c.eax = c.ecx;  // 002AEAF6 mov eax, ecx
    if (ua >= ub) c.eax = c.edi;  // 002AEAF8 cmovnb eax, edi
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x38u));  // 002AEAFB imul eax, eax, 0x38
    c.eax = c.eax + c.ebp;  // 002AEAFE add eax, ebp
    W32(c.eax + 0x28u, c.edi);  // 002AEB00 mov [eax+0x28], edi
    W32(c.eax + 0x24u, c.edi);  // 002AEB03 mov [eax+0x24], edi
    c.eax = R32(c.edx + 0x4u);  // 002AEB06 mov eax, [edx+0x04]
    c.ecx = c.ecx + 1u;  // 002AEB09 inc ecx
    if (c.ecx < c.eax) goto loc_002AEAF0;  // 002AEB0C jb 0x002AEAF0
loc_002AEB0E:
    c.ecx = R32(c.esi);  // 002AEB0E mov ecx, [esi]
    c.ebx = c.ebx + 1u;  // 002AEB10 inc ebx
    if (c.ebx < c.ecx) goto loc_002AEAD4;  // 002AEB13 jb 0x002AEAD4
    c.ebp = Pop(c);  // 002AEB15 pop ebp
loc_002AEB16:
    c.edi = Pop(c);  // 002AEB16 pop edi
    c.ebx = Pop(c);  // 002AEB17 pop ebx
    return Ret(c, 0x4);  // 002AEB18 ret 0x04
}

// Stream_LoadCg (002D0D40)
// Stream_LoadCg: (name, data, size, zone): the world's collision tree loaded for the zone
void Stream_LoadCg(X86Context& c) {
    c.eax = R32(c.esp + 0x10u);  // 002D0D40 mov eax, [esp+0x10]
    Push(c, c.ebx);  // 002D0D44 push ebx
    c.ebx = R32(0x95F4FCu);  // 002D0D45 mov ebx, [0x0095F4FC]
    Push(c, c.edi);  // 002D0D4B push edi
    c.edi = R32(c.esp + 0x10u);  // 002D0D4C mov edi, [esp+0x10]
    Push(c, c.eax);  // 002D0D50 push eax
    CallAt(c, 0x002D0C60, 0x002D0D56);  // 002D0D51 call 0x002D0C60
    c.edi = Pop(c);  // 002D0D56 pop edi
    c.ebx = Pop(c);  // 002D0D57 pop ebx
    return Ret(c);  // 002D0D58 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00290DF0) { decomp::exact::Stream_LoadZpth(ctx); }
DECOMP_FUNC(00290E70) { decomp::exact::Stream_ReleaseZoneResources(ctx); }
DECOMP_FUNC(00290F00) { decomp::exact::Stream_UnloadNotifyManagers(ctx); }
DECOMP_FUNC(00290F70) { decomp::exact::Stream_UpdateUnload(ctx); }
DECOMP_FUNC(00291280) { decomp::exact::Stream_BeginZoneUnload(ctx); }
DECOMP_FUNC(00291300) { decomp::exact::Stream_LoadXmpb(ctx); }
DECOMP_FUNC(002914F0) { decomp::exact::Stream_SetViewPosition(ctx); }
DECOMP_FUNC(00291920) { decomp::exact::Stream_LoadZbb(ctx); }
DECOMP_FUNC(00292420) { decomp::exact::Stream_GetLoadHandler(ctx); }
DECOMP_FUNC(00299250) { decomp::exact::Stream_LoadTabled(ctx); }
DECOMP_FUNC(002AEAB0) { decomp::exact::Stream_RelocateAnimTrees(ctx); }
DECOMP_FUNC(002D0D40) { decomp::exact::Stream_LoadCg(ctx); }

// Stream_LoadAtrb: (name, data, size, zone): the anim trees relocated into their manager (0x0095f524). Written register
// for register; src/game/mission_weapons.cpp sits on the address and calls this one
DECOMP_HOOKED_FUNC(002AEB70) {
    using namespace decomp::regs;
    ctx.eax = R32(0x95F524u);  // 002AEB70 mov eax, [0x0095F524]
    Push(ctx, ctx.esi);  // 002AEB75 push esi
    ctx.esi = R32(ctx.esp + 0xCu);  // 002AEB76 mov esi, [esp+0x0C]
    Push(ctx, ctx.eax);  // 002AEB7A push eax
    CallAt(ctx, 0x002AEAB0, 0x002AEB80);  // 002AEB7B call 0x002AEAB0
    ctx.esi = Pop(ctx);  // 002AEB80 pop esi
    return Ret(ctx);  // 002AEB81 ret
}
