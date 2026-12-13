// renderer / ngl, agent 1 round 35: the resource managers' load and release methods behind the jmp thunks at
// 0x25310-0x25840 and 0x63B60 (skeletons, meshes, animations, grouped animations, palettes and textures): the
// targets have no function of their own (the recompiler takes each thunk with its target's body), so each is
// drafted whole by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes and return addresses as the game. Named from their file
// extensions and callees.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// NAL_AnimState_BlendWeightedThunk (0001CDF0): a jump to NAL_AnimState_BlendWeighted (0x879A0), from a physics vtable's slot
void NAL_AnimState_BlendWeightedThunk(X86Context& c) {
    return Jump(c, 0x000879A0);  // 0001CDF0 jmp 0x000879A0
}

// ZoneManager_ForwardInner14 (000253B0): (ecx the manager) jumps to its inner object's (+4) vtable +0x14 with the same arguments
void ZoneManager_ForwardInner14(X86Context& c) {
    c.ecx = R32(c.ecx + 0x4u);  // 000253B0 mov ecx, [ecx+0x04]
    c.eax = R32(c.ecx);  // 000253B3 mov eax, [ecx]
    return Jump(c, R32(c.eax + 0x14u));  // 000253B5 jmp [eax+0x14]
}

// NAL_SkeletonManager_Load (00025310): (ecx the manager; the record (a 32-byte name block), ret 4) the file "<dir 0x903D80><name>.xbskel" read (nglReadFile, 16-byte aligned); none, 0; else the skeleton (the file's start) given the anim system's vtable (0x903FE0's entry for its type, HashStrMap_Find on +0x28, +0x20, +0x2C) and its two setup methods (+0x10, +8), the file block kept at +0x50..+0x58, and added to the manager (its vtable +0xC); returns it
void NAL_SkeletonManager_Load(X86Context& c) {
    goto loc_0008E190;  // 00025310 jmp 0x0008E190
loc_0008E190:
    c.eax = R32(c.esp + 0x4u);  // 0008E190 mov eax, [esp+0x04]
    c.esp = c.esp - 0x10Cu;  // 0008E194 sub esp, 0x10C
    Push(c, c.edi);  // 0008E19A push edi
    Push(c, 0x7C39E0u);  // 0008E19B push 0x7C39E0
    c.eax = c.eax + 0x4u;  // 0008E1A0 add eax, 0x04
    Push(c, c.eax);  // 0008E1A3 push eax
    Push(c, 0x903D80u);  // 0008E1A4 push 0x903D80
    Push(c, 0x7C3750u);  // 0008E1A9 push 0x7C3750
    c.edi = c.ecx;  // 0008E1AE mov edi, ecx
    c.ecx = c.esp + 0x20u;  // 0008E1B0 lea ecx, [esp+0x20]
    Push(c, 0x100u);  // 0008E1B4 push 0x100
    Push(c, c.ecx);  // 0008E1B9 push ecx
    CallAt(c, 0x001EEBFF, 0x0008E1BF);  // 0008E1BA call 0x001EEBFF
    Push(c, 0x0u);  // 0008E1BF push 0x00
    Push(c, 0x10u);  // 0008E1C1 push 0x10
    c.edx = c.esp + 0x24u;  // 0008E1C3 lea edx, [esp+0x24]
    Push(c, c.edx);  // 0008E1C7 push edx
    c.eax = c.esp + 0x34u;  // 0008E1C8 lea eax, [esp+0x34]
    Push(c, c.eax);  // 0008E1CC push eax
    CallAt(c, 0x00093A50, 0x0008E1D2);  // 0008E1CD call 0x00093A50
    c.esp = c.esp + 0x28u;  // 0008E1D2 add esp, 0x28
    if ((c.eax & 0xFF) == 0) {  // 0008E1D7 jnz 0x0008E1E5
        c.eax = 0u;  // 0008E1D9 xor eax, eax
        c.edi = Pop(c);  // 0008E1DB pop edi
        c.esp = c.esp + 0x10Cu;  // 0008E1DC add esp, 0x10C
        return Ret(c, 0x4);  // 0008E1E2 ret 0x04
    }
    Push(c, c.esi);  // 0008E1E5 push esi
    c.esi = R32(c.esp + 0x8u);  // 0008E1E6 mov esi, [esp+0x08]
    c.ecx = c.esi + 0x28u;  // 0008E1EA lea ecx, [esi+0x28]
    Push(c, c.ecx);  // 0008E1ED push ecx
    c.ecx = 0x903FE0u;  // 0008E1EE mov ecx, 0x903FE0
    CallAt(c, 0x00093F10, 0x0008E1F8);  // 0008E1F3 call 0x00093F10
    c.edx = R32(c.eax + 0x20u);  // 0008E1F8 mov edx, [eax+0x20]
    c.eax = R32(c.edx + 0x2Cu);  // 0008E1FB mov eax, [edx+0x2C]
    c.ecx = c.esi;  // 0008E1FE mov ecx, esi
    W32(c.esi, c.eax);  // 0008E200 mov [esi], eax
    CallAt(c, R32(c.eax + 0x10u), 0x0008E205);  // 0008E202 call [eax+0x10]
    c.eax = R32(c.esi);  // 0008E205 mov eax, [esi]
    c.ecx = c.esi;  // 0008E207 mov ecx, esi
    CallAt(c, R32(c.eax + 0x8u), 0x0008E20C);  // 0008E209 call [eax+0x08]
    W32(c.esi + 0x50u, 0x0u);  // 0008E20C mov dword ptr [esi+0x50], 0x00
    c.ecx = R32(c.esp + 0x8u);  // 0008E213 mov ecx, [esp+0x08]
    W32(c.esi + 0x50u, c.ecx);  // 0008E217 mov [esi+0x50], ecx
    c.edx = R32(c.esp + 0xCu);  // 0008E21A mov edx, [esp+0x0C]
    W32(c.esi + 0x54u, c.edx);  // 0008E21E mov [esi+0x54], edx
    c.eax = R32(c.esp + 0x10u);  // 0008E221 mov eax, [esp+0x10]
    W32(c.esi + 0x58u, c.eax);  // 0008E225 mov [esi+0x58], eax
    c.edx = R32(c.edi);  // 0008E228 mov edx, [edi]
    Push(c, c.esi);  // 0008E22A push esi
    c.ecx = c.edi;  // 0008E22B mov ecx, edi
    CallAt(c, R32(c.edx + 0xCu), 0x0008E230);  // 0008E22D call [edx+0x0C]
    c.eax = c.esi;  // 0008E230 mov eax, esi
    c.esi = Pop(c);  // 0008E232 pop esi
    c.edi = Pop(c);  // 0008E233 pop edi
    c.esp = c.esp + 0x10Cu;  // 0008E234 add esp, 0x10C
    return Ret(c, 0x4);  // 0008E23A ret 0x04
}

// NAL_SkeletonManager_Release (00025320): (ecx the manager; the skeleton, force, ret 0xC) unless forced, its count (+0x48) lowered and kept while above 0; else removed from the manager (vtable +0x10), its own release (vtable +0xC) and its file block (+0x50) freed (nglFreeFileBuffer); returns 0 (or the remaining count's flag path)
void NAL_SkeletonManager_Release(X86Context& c) {
    uint32_t ua = 0;
    goto loc_0008E270;  // 00025320 jmp 0x0008E270
loc_0008E270:
    Push(c, c.esi);  // 0008E270 push esi
    c.esi = R32(c.esp + 0x8u);  // 0008E271 mov esi, [esp+0x08]
    if (c.esi == 0) goto loc_0008E2AC;  // 0008E277 jz 0x0008E2AC
    c.eax = R32(c.esp + 0xCu);  // 0008E279 mov eax, [esp+0x0C]
    if (c.eax == 0) {  // 0008E27F jnz 0x0008E28C
        c.eax = R32(c.esi + 0x48u);  // 0008E281 mov eax, [esi+0x48]
        c.eax = c.eax - 1u;  // 0008E284 dec eax
        ua = c.eax;
        W32(c.esi + 0x48u, c.eax);  // 0008E287 mov [esi+0x48], eax
        if (int32_t(ua) > 0) goto loc_0008E2AE;  // 0008E28A jnle 0x0008E2AE
    }
    c.eax = R32(c.ecx);  // 0008E28C mov eax, [ecx]
    Push(c, c.esi);  // 0008E28E push esi
    CallAt(c, R32(c.eax + 0x10u), 0x0008E292);  // 0008E28F call [eax+0x10]
    c.edx = R32(c.esi);  // 0008E292 mov edx, [esi]
    c.ecx = c.esi;  // 0008E294 mov ecx, esi
    CallAt(c, R32(c.edx + 0xCu), 0x0008E299);  // 0008E296 call [edx+0x0C]
    c.ecx = R32(c.esi + 0x50u);  // 0008E299 mov ecx, [esi+0x50]
    ua = c.ecx;
    c.eax = c.esi + 0x50u;  // 0008E29E lea eax, [esi+0x50]
    if (ua == 0) goto loc_0008E2AC;  // 0008E2A1 jz 0x0008E2AC
    Push(c, c.eax);  // 0008E2A3 push eax
    CallAt(c, 0x00093B90, 0x0008E2A9);  // 0008E2A4 call 0x00093B90
    c.esp = c.esp + 0x4u;  // 0008E2A9 add esp, 0x04
loc_0008E2AC:
    c.eax = 0u;  // 0008E2AC xor eax, eax
loc_0008E2AE:
    c.esi = Pop(c);  // 0008E2AE pop esi
    return Ret(c, 0xC);  // 0008E2AF ret 0x0C
}

// nglMeshManager_Load (00025520): (ecx the manager; the record (a 32-byte name block), ret 4) "<0x902980><name>.xbmesh" named, a 0x148-byte mesh (Mem_AlignedAlloc) given the path (+0x20), the name block (+0..+0x1C), count 1 (+0x120) and the file read into +0x124 (nglReadFile, 0x10000 aligned); a failed read or parse (nglParseMesh) frees what was made and returns 0; else the mesh added to the manager (vtable +0xC) and returned
void nglMeshManager_Load(X86Context& c) {
    goto loc_00068280;  // 00025520 jmp 0x00068280
loc_00068280:
    c.esp = c.esp - 0x100u;  // 00068280 sub esp, 0x100
    Push(c, c.ebx);  // 00068286 push ebx
    Push(c, c.ebp);  // 00068287 push ebp
    Push(c, c.esi);  // 00068288 push esi
    Push(c, c.edi);  // 00068289 push edi
    c.edi = R32(c.esp + 0x114u);  // 0006828A mov edi, [esp+0x114]
    Push(c, 0x8386B8u);  // 00068291 push 0x8386B8
    c.ebx = c.edi + 0x4u;  // 00068296 lea ebx, [edi+0x04]
    Push(c, c.ebx);  // 00068299 push ebx
    Push(c, 0x902980u);  // 0006829A push 0x902980
    Push(c, 0x7BD0C0u);  // 0006829F push 0x7BD0C0
    c.eax = c.esp + 0x20u;  // 000682A4 lea eax, [esp+0x20]
    Push(c, 0x100u);  // 000682A8 push 0x100
    Push(c, c.eax);  // 000682AD push eax
    c.ebp = c.ecx;  // 000682AE mov ebp, ecx
    CallAt(c, 0x001EEBFF, 0x000682B5);  // 000682B0 call 0x001EEBFF
    Push(c, 0x0u);  // 000682B5 push 0x00
    Push(c, 0x4u);  // 000682B7 push 0x04
    Push(c, 0x148u);  // 000682B9 push 0x148
    CallAt(c, 0x00093950, 0x000682C3);  // 000682BE call 0x00093950
    c.esi = c.eax;  // 000682C3 mov esi, eax
    c.eax = 0x902980u;  // 000682C5 mov eax, 0x902980
    c.ecx = c.esi + 0x20u;  // 000682CA lea ecx, [esi+0x20]
    c.esp = c.esp + 0x24u;  // 000682CD add esp, 0x24
    c.ecx = c.ecx - c.eax;  // 000682D0 sub ecx, eax
loc_000682D2:
    SetLow8(c.edx, uint32_t(R8(c.eax)));  // 000682D2 mov dl, byte ptr [eax]
    W8(c.ecx + c.eax * 1, uint8_t((c.edx & 0xFF)));  // 000682D4 mov byte ptr [ecx+eax*1], dl
    c.eax = c.eax + 1u;  // 000682D7 inc eax
    if ((c.edx & 0xFF) != 0) goto loc_000682D2;  // 000682DA jnz 0x000682D2
    c.ecx = R32(c.edi);  // 000682DC mov ecx, [edi]
    W32(c.esi, c.ecx);  // 000682DE mov [esi], ecx
    c.edx = R32(c.ebx);  // 000682E0 mov edx, [ebx]
    W32(c.esi + 0x4u, c.edx);  // 000682E2 mov [esi+0x04], edx
    c.eax = R32(c.edi + 0x8u);  // 000682E5 mov eax, [edi+0x08]
    W32(c.esi + 0x8u, c.eax);  // 000682E8 mov [esi+0x08], eax
    c.ecx = R32(c.edi + 0xCu);  // 000682EB mov ecx, [edi+0x0C]
    W32(c.esi + 0xCu, c.ecx);  // 000682EE mov [esi+0x0C], ecx
    c.edx = R32(c.edi + 0x10u);  // 000682F1 mov edx, [edi+0x10]
    W32(c.esi + 0x10u, c.edx);  // 000682F4 mov [esi+0x10], edx
    c.eax = R32(c.edi + 0x14u);  // 000682F7 mov eax, [edi+0x14]
    W32(c.esi + 0x14u, c.eax);  // 000682FA mov [esi+0x14], eax
    c.ecx = R32(c.edi + 0x18u);  // 000682FD mov ecx, [edi+0x18]
    Push(c, 0x10000u);  // 00068300 push 0x10000
    W32(c.esi + 0x18u, c.ecx);  // 00068305 mov [esi+0x18], ecx
    c.edx = R32(c.edi + 0x1Cu);  // 00068308 mov edx, [edi+0x1C]
    Push(c, 0x1u);  // 0006830B push 0x01
    c.ebx = c.esi + 0x124u;  // 0006830D lea ebx, [esi+0x124]
    c.eax = c.esp + 0x18u;  // 00068313 lea eax, [esp+0x18]
    W32(c.esi + 0x1Cu, c.edx);  // 00068317 mov [esi+0x1C], edx
    Push(c, c.ebx);  // 0006831A push ebx
    Push(c, c.eax);  // 0006831B push eax
    W32(c.esi + 0x120u, 0x1u);  // 0006831C mov dword ptr [esi+0x120], 0x01
    W8(c.esi + 0x130u, uint8_t(0x0u));  // 00068326 mov byte ptr [esi+0x130], 0x00
    CallAt(c, 0x00093A50, 0x00068332);  // 0006832D call 0x00093A50
    c.esp = c.esp + 0x10u;  // 00068332 add esp, 0x10
    if ((c.eax & 0xFF) == 0) {  // 00068337 jnz 0x00068351
        Push(c, c.esi);  // 00068339 push esi
        CallAt(c, 0x000939B0, 0x0006833F);  // 0006833A call 0x000939B0
        c.esp = c.esp + 0x4u;  // 0006833F add esp, 0x04
        c.edi = Pop(c);  // 00068342 pop edi
        c.esi = Pop(c);  // 00068343 pop esi
        c.ebp = Pop(c);  // 00068344 pop ebp
        c.eax = 0u;  // 00068345 xor eax, eax
        c.ebx = Pop(c);  // 00068347 pop ebx
        c.esp = c.esp + 0x100u;  // 00068348 add esp, 0x100
        return Ret(c, 0x4);  // 0006834E ret 0x04
    }
    Push(c, 0x8386B8u);  // 00068351 push 0x8386B8
    Push(c, c.esi);  // 00068356 push esi
    Push(c, c.edi);  // 00068357 push edi
    CallAt(c, 0x00067950, 0x0006835D);  // 00068358 call 0x00067950
    c.esp = c.esp + 0xCu;  // 0006835D add esp, 0x0C
    if ((c.eax & 0xFF) == 0) {  // 00068362 jnz 0x00068382
        Push(c, c.ebx);  // 00068364 push ebx
        CallAt(c, 0x00093B90, 0x0006836A);  // 00068365 call 0x00093B90
        Push(c, c.esi);  // 0006836A push esi
        CallAt(c, 0x000939B0, 0x00068370);  // 0006836B call 0x000939B0
        c.esp = c.esp + 0x8u;  // 00068370 add esp, 0x08
        c.edi = Pop(c);  // 00068373 pop edi
        c.esi = Pop(c);  // 00068374 pop esi
        c.ebp = Pop(c);  // 00068375 pop ebp
        c.eax = 0u;  // 00068376 xor eax, eax
        c.ebx = Pop(c);  // 00068378 pop ebx
        c.esp = c.esp + 0x100u;  // 00068379 add esp, 0x100
        return Ret(c, 0x4);  // 0006837F ret 0x04
    }
    c.edx = R32(c.ebp);  // 00068382 mov edx, [ebp]
    Push(c, c.esi);  // 00068385 push esi
    c.ecx = c.ebp;  // 00068386 mov ecx, ebp
    CallAt(c, R32(c.edx + 0xCu), 0x0006838B);  // 00068388 call [edx+0x0C]
    c.edi = Pop(c);  // 0006838B pop edi
    c.eax = c.esi;  // 0006838C mov eax, esi
    c.esi = Pop(c);  // 0006838E pop esi
    c.ebp = Pop(c);  // 0006838F pop ebp
    c.ebx = Pop(c);  // 00068390 pop ebx
    c.esp = c.esp + 0x100u;  // 00068391 add esp, 0x100
    return Ret(c, 0x4);  // 00068397 ret 0x04
}

// nglMeshManager_Release (00025530): (ecx the manager; the mesh, force, ret 0xC) unless forced, its count (+0x120) lowered and kept while not 0; else (resetting the device's vertex input and textures first when the mesh was used in the last frame, +0x144 against 0x9028E0) removed from the manager when registered (+4), every section's buffers freed (nglMeshSection_FreeBuffers, the section lists +0x138), its skins (+0x13C) and materials (+0x140) released through their managers, its file block freed (nglFreeFileBuffer, unless +0x130) and the mesh freed (Mem_AlignedFree); returns 0
void nglMeshManager_Release(X86Context& c) {
    uint32_t ua = 0;
    goto loc_000675E0;  // 00025530 jmp 0x000675E0
loc_000675E0:
    Push(c, c.ebp);  // 000675E0 push ebp
    c.ebp = R32(c.esp + 0x8u);  // 000675E1 mov ebp, [esp+0x08]
    ua = c.ebp;
    Push(c, c.esi);  // 000675E7 push esi
    c.esi = c.ecx;  // 000675E8 mov esi, ecx
    if (ua == 0) goto loc_0006770B;  // 000675EA jz 0x0006770B
    c.eax = R32(c.esp + 0x10u);  // 000675F0 mov eax, [esp+0x10]
    if (c.eax == 0) {  // 000675F6 jnz 0x0006760B
        c.eax = R32(c.ebp + 0x120u);  // 000675F8 mov eax, [ebp+0x120]
        c.eax = c.eax - 1u;  // 000675FE dec eax
        ua = c.eax;
        W32(c.ebp + 0x120u, c.eax);  // 000675FF mov [ebp+0x120], eax
        if (ua != 0) goto loc_0006770D;  // 00067605 jnz 0x0006770D
    }
    c.eax = R32(c.ebp + 0x144u);  // 0006760B mov eax, [ebp+0x144]
    c.ecx = R32(0x9028E0u);  // 00067611 mov ecx, [0x009028E0]
    c.eax = c.eax + 1u;  // 00067617 inc eax
    if (int32_t(c.eax) >= int32_t(c.ecx)) {  // 0006761A jl 0x0006764F
        Push(c, 0x0u);  // 0006761C push 0x00
        Push(c, 0x0u);  // 0006761E push 0x00
        Push(c, 0x0u);  // 00067620 push 0x00
        W32(0x903C88u, 0x0u);  // 00067622 mov dword ptr [0x00903C88], 0x00
        W32(0x903C8Cu, 0x0u);  // 0006762C mov dword ptr [0x00903C8C], 0x00
        W32(0x903C90u, 0x0u);  // 00067636 mov dword ptr [0x00903C90], 0x00
        CallAt(c, 0x003E75E0, 0x00067645);  // 00067640 call 0x003E75E0
        CallAt(c, 0x0006A6C0, 0x0006764A);  // 00067645 call 0x0006A6C0
        CallAt(c, 0x003E6200, 0x0006764F);  // 0006764A call 0x003E6200
    }
    SetLow8(c.eax, uint32_t(R8(c.ebp + 0x4u)));  // 0006764F mov al, byte ptr [ebp+0x04]
    if ((c.eax & 0xFF) != 0) {  // 00067654 jz 0x0006765E
        c.edx = R32(c.esi);  // 00067656 mov edx, [esi]
        Push(c, c.ebp);  // 00067658 push ebp
        c.ecx = c.esi;  // 00067659 mov ecx, esi
        CallAt(c, R32(c.edx + 0x10u), 0x0006765E);  // 0006765B call [edx+0x10]
    }
    c.esi = R32(c.ebp + 0x138u);  // 0006765E mov esi, [ebp+0x138]
    if (c.esi == 0) goto loc_000676AC;  // 00067666 jz 0x000676AC
    Push(c, c.edi);  // 00067668 push edi
    c.esp = c.esp;  // 00067669 lea esp, [esp]
loc_00067670:
    c.eax = R32(c.esi + 0x8u);  // 00067670 mov eax, [esi+0x08]
    c.edi = 0u;  // 00067673 xor edi, edi
    if (int32_t(c.eax) == 0) goto loc_00067698;  // 00067677 jbe 0x00067698
    c.esp = c.esp;  // 00067679 lea esp, [esp]
loc_00067680:
    c.eax = R32(c.esi + 0xCu);  // 00067680 mov eax, [esi+0x0C]
    c.ecx = R32(c.eax + c.edi * 8 + 0x4u);  // 00067683 mov ecx, [eax+edi*8+0x04]
    Push(c, c.ecx);  // 00067687 push ecx
    CallAt(c, 0x0007A4C0, 0x0006768D);  // 00067688 call 0x0007A4C0
    c.eax = R32(c.esi + 0x8u);  // 0006768D mov eax, [esi+0x08]
    c.esp = c.esp + 0x4u;  // 00067690 add esp, 0x04
    c.edi = c.edi + 1u;  // 00067693 inc edi
    if (c.edi < c.eax) goto loc_00067680;  // 00067696 jb 0x00067680
loc_00067698:
    c.ecx = R32(0x902A80u);  // 00067698 mov ecx, [0x00902A80]
    c.edx = R32(c.ecx);  // 0006769E mov edx, [ecx]
    Push(c, c.esi);  // 000676A0 push esi
    CallAt(c, R32(c.edx + 0x10u), 0x000676A4);  // 000676A1 call [edx+0x10]
    c.esi = R32(c.esi + 0x38u);  // 000676A4 mov esi, [esi+0x38]
    if (c.esi != 0) goto loc_00067670;  // 000676A9 jnz 0x00067670
    c.edi = Pop(c);  // 000676AB pop edi
loc_000676AC:
    c.esi = R32(c.ebp + 0x13Cu);  // 000676AC mov esi, [ebp+0x13C]
    if (c.esi == 0) goto loc_000676CC;  // 000676B4 jz 0x000676CC
loc_000676B6:
    c.eax = R32(c.esi + 0x4u);  // 000676B6 mov eax, [esi+0x04]
    if (c.eax != 0) {  // 000676BB jz 0x000676C5
        c.ecx = c.eax;  // 000676BD mov ecx, eax
        c.eax = R32(c.ecx);  // 000676BF mov eax, [ecx]
        Push(c, c.esi);  // 000676C1 push esi
        CallAt(c, R32(c.eax + 0x10u), 0x000676C5);  // 000676C2 call [eax+0x10]
    }
    c.esi = R32(c.esi + 0xCu);  // 000676C5 mov esi, [esi+0x0C]
    if (c.esi != 0) goto loc_000676B6;  // 000676CA jnz 0x000676B6
loc_000676CC:
    c.esi = R32(c.ebp + 0x140u);  // 000676CC mov esi, [ebp+0x140]
    if (c.esi == 0) goto loc_000676E9;  // 000676D4 jz 0x000676E9
loc_000676D6:
    c.ecx = R32(0x902A88u);  // 000676D6 mov ecx, [0x00902A88]
    c.edx = R32(c.ecx);  // 000676DC mov edx, [ecx]
    Push(c, c.esi);  // 000676DE push esi
    CallAt(c, R32(c.edx + 0x10u), 0x000676E2);  // 000676DF call [edx+0x10]
    c.esi = R32(c.esi + 0x10u);  // 000676E2 mov esi, [esi+0x10]
    if (c.esi != 0) goto loc_000676D6;  // 000676E7 jnz 0x000676D6
loc_000676E9:
    SetLow8(c.eax, uint32_t(R8(c.ebp + 0x130u)));  // 000676E9 mov al, byte ptr [ebp+0x130]
    if ((c.eax & 0xFF) == 0) {  // 000676F1 jnz 0x00067702
        c.eax = c.ebp + 0x124u;  // 000676F3 lea eax, [ebp+0x124]
        Push(c, c.eax);  // 000676F9 push eax
        CallAt(c, 0x00093B90, 0x000676FF);  // 000676FA call 0x00093B90
        c.esp = c.esp + 0x4u;  // 000676FF add esp, 0x04
    }
    Push(c, c.ebp);  // 00067702 push ebp
    CallAt(c, 0x000939B0, 0x00067708);  // 00067703 call 0x000939B0
    c.esp = c.esp + 0x4u;  // 00067708 add esp, 0x04
loc_0006770B:
    c.eax = 0u;  // 0006770B xor eax, eax
loc_0006770D:
    c.esi = Pop(c);  // 0006770D pop esi
    c.ebp = Pop(c);  // 0006770E pop ebp
    return Ret(c, 0xC);  // 0006770F ret 0x0C
}

// nglMeshManager_ReturnZero (00025650): eax 0 (one argument popped; the mesh manager's vtable entry)
void nglMeshManager_ReturnZero(X86Context& c) {
    goto loc_00067380;  // 00025650 jmp 0x00067380
loc_00067380:
    c.eax = 0u;  // 00067380 xor eax, eax
    return Ret(c, 0x4);  // 00067382 ret 0x04
}

// nglMeshManager_ReturnOne (00025660): eax 1 (three arguments popped; the mesh manager's vtable entry)
void nglMeshManager_ReturnOne(X86Context& c) {
    goto loc_00067390;  // 00025660 jmp 0x00067390
loc_00067390:
    c.eax = 0x1u;  // 00067390 mov eax, 0x01
    return Ret(c, 0xC);  // 00067395 ret 0x0C
}

// NAL_AnimManager_ReturnZero (000256A0): eax 0 (one argument popped; the anim managers' vtable entry)
void NAL_AnimManager_ReturnZero(X86Context& c) {
    goto loc_0008D930;  // 000256A0 jmp 0x0008D930
loc_0008D930:
    c.eax = 0u;  // 0008D930 xor eax, eax
    return Ret(c, 0x4);  // 0008D932 ret 0x04
}

// NAL_AnimManager_ReturnOne (000256B0): eax 1 (three arguments popped; the anim managers' vtable entry)
void NAL_AnimManager_ReturnOne(X86Context& c) {
    goto loc_0008D940;  // 000256B0 jmp 0x0008D940
loc_0008D940:
    c.eax = 0x1u;  // 0008D940 mov eax, 0x01
    return Ret(c, 0xC);  // 0008D945 ret 0x0C
}

// NAL_GroupedAnimManager_Load (000256F0): (ecx the manager; the record (a 32-byte name block), ret 4) the file "<0x903E80><name>.xbsanim" read (nglReadFile, 16-byte aligned); none, 0; else the grouped anim (the file's start) given the name block (+0x10..+0x2C) and the file block (+0x40..+0x48), its flag 4 (+4) cleared and fixed up (NAL_GroupedAnimFile_Fixup): failing, the block freed and 0; else added to the manager (vtable +0xC) and returned
void NAL_GroupedAnimManager_Load(X86Context& c) {
    goto loc_0008DE50;  // 000256F0 jmp 0x0008DE50
loc_0008DE50:
    c.esp = c.esp - 0x10Cu;  // 0008DE50 sub esp, 0x10C
    Push(c, c.ebx);  // 0008DE56 push ebx
    Push(c, c.ebp);  // 0008DE57 push ebp
    Push(c, c.esi);  // 0008DE58 push esi
    c.esi = R32(c.esp + 0x11Cu);  // 0008DE59 mov esi, [esp+0x11C]
    Push(c, 0x7C3760u);  // 0008DE60 push 0x7C3760
    c.ebx = c.esi + 0x4u;  // 0008DE65 lea ebx, [esi+0x04]
    Push(c, c.ebx);  // 0008DE68 push ebx
    Push(c, 0x903E80u);  // 0008DE69 push 0x903E80
    Push(c, 0x7C3750u);  // 0008DE6E push 0x7C3750
    c.eax = c.esp + 0x28u;  // 0008DE73 lea eax, [esp+0x28]
    Push(c, 0x100u);  // 0008DE77 push 0x100
    Push(c, c.eax);  // 0008DE7C push eax
    c.ebp = c.ecx;  // 0008DE7D mov ebp, ecx
    CallAt(c, 0x001EEBFF, 0x0008DE84);  // 0008DE7F call 0x001EEBFF
    Push(c, 0x0u);  // 0008DE84 push 0x00
    Push(c, 0x10u);  // 0008DE86 push 0x10
    c.ecx = c.esp + 0x2Cu;  // 0008DE88 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0008DE8C push ecx
    c.edx = c.esp + 0x3Cu;  // 0008DE8D lea edx, [esp+0x3C]
    Push(c, c.edx);  // 0008DE91 push edx
    CallAt(c, 0x00093A50, 0x0008DE97);  // 0008DE92 call 0x00093A50
    c.esp = c.esp + 0x28u;  // 0008DE97 add esp, 0x28
    if ((c.eax & 0xFF) == 0) {  // 0008DE9C jnz 0x0008DEAC
        c.esi = Pop(c);  // 0008DE9E pop esi
        c.ebp = Pop(c);  // 0008DE9F pop ebp
        c.eax = 0u;  // 0008DEA0 xor eax, eax
        c.ebx = Pop(c);  // 0008DEA2 pop ebx
        c.esp = c.esp + 0x10Cu;  // 0008DEA3 add esp, 0x10C
        return Ret(c, 0x4);  // 0008DEA9 ret 0x04
    }
    c.ecx = R32(c.esi);  // 0008DEAC mov ecx, [esi]
    Push(c, c.edi);  // 0008DEAE push edi
    c.edi = R32(c.esp + 0x10u);  // 0008DEAF mov edi, [esp+0x10]
    W32(c.edi + 0x10u, c.ecx);  // 0008DEB3 mov [edi+0x10], ecx
    c.edx = R32(c.ebx);  // 0008DEB6 mov edx, [ebx]
    W32(c.edi + 0x14u, c.edx);  // 0008DEB8 mov [edi+0x14], edx
    c.ecx = R32(c.esi + 0x8u);  // 0008DEBB mov ecx, [esi+0x08]
    c.eax = c.edi + 0x10u;  // 0008DEBE lea eax, [edi+0x10]
    W32(c.eax + 0x8u, c.ecx);  // 0008DEC1 mov [eax+0x08], ecx
    c.edx = R32(c.esi + 0xCu);  // 0008DEC4 mov edx, [esi+0x0C]
    W32(c.eax + 0xCu, c.edx);  // 0008DEC7 mov [eax+0x0C], edx
    c.ecx = R32(c.esi + 0x10u);  // 0008DECA mov ecx, [esi+0x10]
    W32(c.eax + 0x10u, c.ecx);  // 0008DECD mov [eax+0x10], ecx
    c.edx = R32(c.esi + 0x14u);  // 0008DED0 mov edx, [esi+0x14]
    W32(c.eax + 0x14u, c.edx);  // 0008DED3 mov [eax+0x14], edx
    c.ecx = R32(c.esi + 0x18u);  // 0008DED6 mov ecx, [esi+0x18]
    W32(c.eax + 0x18u, c.ecx);  // 0008DED9 mov [eax+0x18], ecx
    c.edx = R32(c.esi + 0x1Cu);  // 0008DEDC mov edx, [esi+0x1C]
    W32(c.eax + 0x1Cu, c.edx);  // 0008DEDF mov [eax+0x1C], edx
    c.ecx = R32(c.esp + 0x10u);  // 0008DEE2 mov ecx, [esp+0x10]
    c.ebx = R32(c.edi + 0x4u);  // 0008DEE6 mov ebx, [edi+0x04]
    c.eax = c.edi + 0x40u;  // 0008DEE9 lea eax, [edi+0x40]
    W32(c.eax, c.ecx);  // 0008DEEC mov [eax], ecx
    c.edx = R32(c.esp + 0x14u);  // 0008DEEE mov edx, [esp+0x14]
    W32(c.eax + 0x4u, c.edx);  // 0008DEF2 mov [eax+0x04], edx
    c.ecx = R32(c.esp + 0x18u);  // 0008DEF5 mov ecx, [esp+0x18]
    c.ebx = c.ebx & 0xFFFFFFFBu;  // 0008DEF9 and ebx, 0xFFFFFFFB
    Push(c, c.edi);  // 0008DEFC push edi
    W32(c.eax + 0x8u, c.ecx);  // 0008DEFD mov [eax+0x08], ecx
    W32(c.edi + 0x4u, c.ebx);  // 0008DF00 mov [edi+0x04], ebx
    CallAt(c, 0x0008DD40, 0x0008DF08);  // 0008DF03 call 0x0008DD40
    c.esp = c.esp + 0x4u;  // 0008DF08 add esp, 0x04
    if ((c.eax & 0xFF) == 0) {  // 0008DF0D jnz 0x0008DF2B
        c.edx = c.esp + 0x10u;  // 0008DF0F lea edx, [esp+0x10]
        Push(c, c.edx);  // 0008DF13 push edx
        CallAt(c, 0x00093B90, 0x0008DF19);  // 0008DF14 call 0x00093B90
        c.esp = c.esp + 0x4u;  // 0008DF19 add esp, 0x04
        c.edi = Pop(c);  // 0008DF1C pop edi
        c.esi = Pop(c);  // 0008DF1D pop esi
        c.ebp = Pop(c);  // 0008DF1E pop ebp
        c.eax = 0u;  // 0008DF1F xor eax, eax
        c.ebx = Pop(c);  // 0008DF21 pop ebx
        c.esp = c.esp + 0x10Cu;  // 0008DF22 add esp, 0x10C
        return Ret(c, 0x4);  // 0008DF28 ret 0x04
    }
    c.eax = R32(c.ebp);  // 0008DF2B mov eax, [ebp]
    Push(c, c.edi);  // 0008DF2E push edi
    c.ecx = c.ebp;  // 0008DF2F mov ecx, ebp
    CallAt(c, R32(c.eax + 0xCu), 0x0008DF34);  // 0008DF31 call [eax+0x0C]
    c.eax = c.edi;  // 0008DF34 mov eax, edi
    c.edi = Pop(c);  // 0008DF36 pop edi
    c.esi = Pop(c);  // 0008DF37 pop esi
    c.ebp = Pop(c);  // 0008DF38 pop ebp
    c.ebx = Pop(c);  // 0008DF39 pop ebx
    c.esp = c.esp + 0x10Cu;  // 0008DF3A add esp, 0x10C
    return Ret(c, 0x4);  // 0008DF40 ret 0x04
}

// NAL_GroupedAnimManager_Release (00025700): (ecx the manager; the anim, force, ret 0xC) unless forced, its count (+0x4C) lowered and kept while above 0; else removed from the manager (vtable +0x10), its clips released (NAL_GroupedAnimFile_ForEachClip) and, unless flag 4 (+4), its file block (+0x40) freed (nglFreeFileBuffer); returns 0
void NAL_GroupedAnimManager_Release(X86Context& c) {
    uint32_t ua = 0;
    goto loc_0008E010;  // 00025700 jmp 0x0008E010
loc_0008E010:
    Push(c, c.esi);  // 0008E010 push esi
    c.esi = R32(c.esp + 0x8u);  // 0008E011 mov esi, [esp+0x08]
    if (c.esi == 0) goto loc_0008E04E;  // 0008E017 jz 0x0008E04E
    c.eax = R32(c.esp + 0xCu);  // 0008E019 mov eax, [esp+0x0C]
    if (c.eax == 0) {  // 0008E01F jnz 0x0008E02C
        c.eax = R32(c.esi + 0x4Cu);  // 0008E021 mov eax, [esi+0x4C]
        c.eax = c.eax - 1u;  // 0008E024 dec eax
        ua = c.eax;
        W32(c.esi + 0x4Cu, c.eax);  // 0008E027 mov [esi+0x4C], eax
        if (int32_t(ua) > 0) goto loc_0008E050;  // 0008E02A jnle 0x0008E050
    }
    c.eax = R32(c.ecx);  // 0008E02C mov eax, [ecx]
    Push(c, c.esi);  // 0008E02E push esi
    CallAt(c, R32(c.eax + 0x10u), 0x0008E032);  // 0008E02F call [eax+0x10]
    Push(c, c.esi);  // 0008E032 push esi
    CallAt(c, 0x0008DE20, 0x0008E038);  // 0008E033 call 0x0008DE20
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x4u)));  // 0008E038 mov al, byte ptr [esi+0x04]
    c.esp = c.esp + 0x4u;  // 0008E03B add esp, 0x04
    if (((c.eax & 0xFF) & 0x4u) != 0) goto loc_0008E04E;  // 0008E040 jnz 0x0008E04E
    c.esi = c.esi + 0x40u;  // 0008E042 add esi, 0x40
    Push(c, c.esi);  // 0008E045 push esi
    CallAt(c, 0x00093B90, 0x0008E04B);  // 0008E046 call 0x00093B90
    c.esp = c.esp + 0x4u;  // 0008E04B add esp, 0x04
loc_0008E04E:
    c.eax = 0u;  // 0008E04E xor eax, eax
loc_0008E050:
    c.esi = Pop(c);  // 0008E050 pop esi
    return Ret(c, 0xC);  // 0008E051 ret 0x0C
}

// NAL_AnimManager_Load (00025830): (ecx the manager; the record (a 32-byte name block), ret 4) the file "<0x903E80><name>.xbanim" read (nglReadFile, 16-byte aligned); none, 0; else the anim (the file's start) given its file block (+0x38..+0x40), count 1 (+0x44), the name block (+0x10..+0x2C), its flag 4 (+4) cleared and fixed up (NAL_AnimFile_Fixup): failing, the block freed and 0; else added to the manager (vtable +0xC) and returned
void NAL_AnimManager_Load(X86Context& c) {
    goto loc_0008DA80;  // 00025830 jmp 0x0008DA80
loc_0008DA80:
    c.esp = c.esp - 0x10Cu;  // 0008DA80 sub esp, 0x10C
    Push(c, c.ebx);  // 0008DA86 push ebx
    Push(c, c.ebp);  // 0008DA87 push ebp
    Push(c, c.edi);  // 0008DA88 push edi
    c.edi = R32(c.esp + 0x11Cu);  // 0008DA89 mov edi, [esp+0x11C]
    Push(c, 0x7C3758u);  // 0008DA90 push 0x7C3758
    c.ebx = c.edi + 0x4u;  // 0008DA95 lea ebx, [edi+0x04]
    Push(c, c.ebx);  // 0008DA98 push ebx
    Push(c, 0x903E80u);  // 0008DA99 push 0x903E80
    Push(c, 0x7C3750u);  // 0008DA9E push 0x7C3750
    c.eax = c.esp + 0x28u;  // 0008DAA3 lea eax, [esp+0x28]
    Push(c, 0x100u);  // 0008DAA7 push 0x100
    Push(c, c.eax);  // 0008DAAC push eax
    c.ebp = c.ecx;  // 0008DAAD mov ebp, ecx
    CallAt(c, 0x001EEBFF, 0x0008DAB4);  // 0008DAAF call 0x001EEBFF
    Push(c, 0x0u);  // 0008DAB4 push 0x00
    Push(c, 0x10u);  // 0008DAB6 push 0x10
    c.ecx = c.esp + 0x2Cu;  // 0008DAB8 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0008DABC push ecx
    c.edx = c.esp + 0x3Cu;  // 0008DABD lea edx, [esp+0x3C]
    Push(c, c.edx);  // 0008DAC1 push edx
    CallAt(c, 0x00093A50, 0x0008DAC7);  // 0008DAC2 call 0x00093A50
    c.esp = c.esp + 0x28u;  // 0008DAC7 add esp, 0x28
    if ((c.eax & 0xFF) == 0) {  // 0008DACC jnz 0x0008DADC
        c.edi = Pop(c);  // 0008DACE pop edi
        c.ebp = Pop(c);  // 0008DACF pop ebp
        c.eax = 0u;  // 0008DAD0 xor eax, eax
        c.ebx = Pop(c);  // 0008DAD2 pop ebx
        c.esp = c.esp + 0x10Cu;  // 0008DAD3 add esp, 0x10C
        return Ret(c, 0x4);  // 0008DAD9 ret 0x04
    }
    Push(c, c.esi);  // 0008DADC push esi
    c.esi = R32(c.esp + 0x10u);  // 0008DADD mov esi, [esp+0x10]
    c.eax = c.esi + 0x38u;  // 0008DAE1 lea eax, [esi+0x38]
    W32(c.eax, c.esi);  // 0008DAE4 mov [eax], esi
    c.ecx = R32(c.esp + 0x14u);  // 0008DAE6 mov ecx, [esp+0x14]
    W32(c.eax + 0x4u, c.ecx);  // 0008DAEA mov [eax+0x04], ecx
    c.edx = R32(c.esp + 0x18u);  // 0008DAED mov edx, [esp+0x18]
    W32(c.eax + 0x8u, c.edx);  // 0008DAF1 mov [eax+0x08], edx
    W32(c.esi + 0x44u, 0x1u);  // 0008DAF4 mov dword ptr [esi+0x44], 0x01
    c.eax = R32(c.edi);  // 0008DAFB mov eax, [edi]
    W32(c.esi + 0x10u, c.eax);  // 0008DAFD mov [esi+0x10], eax
    c.ecx = R32(c.ebx);  // 0008DB00 mov ecx, [ebx]
    W32(c.esi + 0x14u, c.ecx);  // 0008DB02 mov [esi+0x14], ecx
    c.edx = R32(c.edi + 0x8u);  // 0008DB05 mov edx, [edi+0x08]
    W32(c.esi + 0x18u, c.edx);  // 0008DB08 mov [esi+0x18], edx
    c.eax = R32(c.edi + 0xCu);  // 0008DB0B mov eax, [edi+0x0C]
    W32(c.esi + 0x1Cu, c.eax);  // 0008DB0E mov [esi+0x1C], eax
    c.ecx = R32(c.edi + 0x10u);  // 0008DB11 mov ecx, [edi+0x10]
    W32(c.esi + 0x20u, c.ecx);  // 0008DB14 mov [esi+0x20], ecx
    c.edx = R32(c.edi + 0x14u);  // 0008DB17 mov edx, [edi+0x14]
    W32(c.esi + 0x24u, c.edx);  // 0008DB1A mov [esi+0x24], edx
    c.eax = R32(c.edi + 0x18u);  // 0008DB1D mov eax, [edi+0x18]
    W32(c.esi + 0x28u, c.eax);  // 0008DB20 mov [esi+0x28], eax
    c.ecx = R32(c.edi + 0x1Cu);  // 0008DB23 mov ecx, [edi+0x1C]
    W32(c.esi + 0x2Cu, c.ecx);  // 0008DB26 mov [esi+0x2C], ecx
    c.ebx = R32(c.esi + 0x4u);  // 0008DB29 mov ebx, [esi+0x04]
    c.ebx = c.ebx & 0xFFFFFFFBu;  // 0008DB2C and ebx, 0xFFFFFFFB
    Push(c, c.esi);  // 0008DB2F push esi
    W32(c.esi + 0x4u, c.ebx);  // 0008DB30 mov [esi+0x04], ebx
    CallAt(c, 0x0008D9B0, 0x0008DB38);  // 0008DB33 call 0x0008D9B0
    c.esp = c.esp + 0x4u;  // 0008DB38 add esp, 0x04
    if ((c.eax & 0xFF) == 0) {  // 0008DB3D jnz 0x0008DB5B
        c.edx = c.esp + 0x10u;  // 0008DB3F lea edx, [esp+0x10]
        Push(c, c.edx);  // 0008DB43 push edx
        CallAt(c, 0x00093B90, 0x0008DB49);  // 0008DB44 call 0x00093B90
        c.esp = c.esp + 0x4u;  // 0008DB49 add esp, 0x04
        c.esi = Pop(c);  // 0008DB4C pop esi
        c.edi = Pop(c);  // 0008DB4D pop edi
        c.ebp = Pop(c);  // 0008DB4E pop ebp
        c.eax = 0u;  // 0008DB4F xor eax, eax
        c.ebx = Pop(c);  // 0008DB51 pop ebx
        c.esp = c.esp + 0x10Cu;  // 0008DB52 add esp, 0x10C
        return Ret(c, 0x4);  // 0008DB58 ret 0x04
    }
    c.eax = R32(c.ebp);  // 0008DB5B mov eax, [ebp]
    Push(c, c.esi);  // 0008DB5E push esi
    c.ecx = c.ebp;  // 0008DB5F mov ecx, ebp
    CallAt(c, R32(c.eax + 0xCu), 0x0008DB64);  // 0008DB61 call [eax+0x0C]
    c.eax = c.esi;  // 0008DB64 mov eax, esi
    c.esi = Pop(c);  // 0008DB66 pop esi
    c.edi = Pop(c);  // 0008DB67 pop edi
    c.ebp = Pop(c);  // 0008DB68 pop ebp
    c.ebx = Pop(c);  // 0008DB69 pop ebx
    c.esp = c.esp + 0x10Cu;  // 0008DB6A add esp, 0x10C
    return Ret(c, 0x4);  // 0008DB70 ret 0x04
}

// NAL_AnimManager_Release (00025840): (ecx the manager; the anim, force, ret 0xC) unless forced, its count (+0x44) lowered and kept while above 0; else removed from the manager (vtable +0x10), each clip of its list (+0x34, linked at +4) released (its vtable +8) and removed from the clip manager (0x909830, vtable +0x10), its file block (+0x38) freed unless flag 4, and flag 8 cleared; returns 0
void NAL_AnimManager_Release(X86Context& c) {
    uint32_t ua = 0;
    goto loc_0008DC40;  // 00025840 jmp 0x0008DC40
loc_0008DC40:
    Push(c, c.edi);  // 0008DC40 push edi
    c.edi = R32(c.esp + 0x8u);  // 0008DC41 mov edi, [esp+0x08]
    if (c.edi == 0) {  // 0008DC47 jnz 0x0008DC4F
        c.eax = 0u;  // 0008DC49 xor eax, eax
        c.edi = Pop(c);  // 0008DC4B pop edi
        return Ret(c, 0xC);  // 0008DC4C ret 0x0C
    }
    c.eax = R32(c.esp + 0xCu);  // 0008DC4F mov eax, [esp+0x0C]
    ua = c.eax;
    Push(c, c.esi);  // 0008DC55 push esi
    if (ua == 0) {  // 0008DC56 jnz 0x0008DC65
        c.esi = R32(c.edi + 0x44u);  // 0008DC58 mov esi, [edi+0x44]
        c.esi = c.esi - 1u;  // 0008DC5B dec esi
        c.eax = c.esi;  // 0008DC5C mov eax, esi
        ua = c.eax;
        W32(c.edi + 0x44u, c.esi);  // 0008DC60 mov [edi+0x44], esi
        if (int32_t(ua) > 0) goto loc_0008DCA4;  // 0008DC63 jnle 0x0008DCA4
    }
    c.eax = R32(c.ecx);  // 0008DC65 mov eax, [ecx]
    Push(c, c.edi);  // 0008DC67 push edi
    CallAt(c, R32(c.eax + 0x10u), 0x0008DC6B);  // 0008DC68 call [eax+0x10]
    c.esi = R32(c.edi + 0x34u);  // 0008DC6B mov esi, [edi+0x34]
    if (c.esi == 0) goto loc_0008DC8C;  // 0008DC70 jz 0x0008DC8C
loc_0008DC72:
    c.edx = R32(c.esi);  // 0008DC72 mov edx, [esi]
    c.ecx = c.esi;  // 0008DC74 mov ecx, esi
    CallAt(c, R32(c.edx + 0x8u), 0x0008DC79);  // 0008DC76 call [edx+0x08]
    c.ecx = R32(0x909830u);  // 0008DC79 mov ecx, [0x00909830]
    c.eax = R32(c.ecx);  // 0008DC7F mov eax, [ecx]
    Push(c, c.esi);  // 0008DC81 push esi
    CallAt(c, R32(c.eax + 0x10u), 0x0008DC85);  // 0008DC82 call [eax+0x10]
    c.esi = R32(c.esi + 0x4u);  // 0008DC85 mov esi, [esi+0x04]
    if (c.esi != 0) goto loc_0008DC72;  // 0008DC8A jnz 0x0008DC72
loc_0008DC8C:
    if ((uint32_t(R8(c.edi + 0x4u)) & 0x4u) == 0) {  // 0008DC90 jnz 0x0008DC9E
        c.ecx = c.edi + 0x38u;  // 0008DC92 lea ecx, [edi+0x38]
        Push(c, c.ecx);  // 0008DC95 push ecx
        CallAt(c, 0x00093B90, 0x0008DC9B);  // 0008DC96 call 0x00093B90
        c.esp = c.esp + 0x4u;  // 0008DC9B add esp, 0x04
    }
    W32(c.edi + 0x4u, R32(c.edi + 0x4u) & 0xFFFFFFF7u);  // 0008DC9E and dword ptr [edi+0x04], 0xFFFFFFF7
    c.eax = 0u;  // 0008DCA2 xor eax, eax
loc_0008DCA4:
    c.esi = Pop(c);  // 0008DCA4 pop esi
    c.edi = Pop(c);  // 0008DCA5 pop edi
    return Ret(c, 0xC);  // 0008DCA6 ret 0x0C
}

// nglTextureManager_Release (000254E0): (ecx the manager; the texture, mode, ret 0xC) a texture with flag 2 (+0x28) kept unless the mode is set; mode 0: its count (+0) lowered and kept while above 0; mode 1 with the type (+4) not 0xF: kept with its count returned; else removed from the manager (vtable +0x10) when registered (+0x58) and freed (nglFreeTexture); returns -1 when it had flag 2, else 0
void nglTextureManager_Release(X86Context& c) {
    uint32_t ua = 0;
    goto loc_00063330;  // 000254E0 jmp 0x00063330
loc_00063330:
    Push(c, c.esi);  // 00063330 push esi
    c.esi = R32(c.esp + 0x8u);  // 00063331 mov esi, [esp+0x08]
    if (c.esi == 0) {  // 00063337 jnz 0x0006333F
        c.eax = 0u;  // 00063339 xor eax, eax
        c.esi = Pop(c);  // 0006333B pop esi
        return Ret(c, 0xC);  // 0006333C ret 0x0C
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x10u)));  // 0006333F mov al, byte ptr [esp+0x10]
    Push(c, c.edi);  // 00063343 push edi
    c.edi = R32(c.esi + 0x28u);  // 00063344 mov edi, [esi+0x28]
    c.edi = c.edi >> 1u;  // 00063347 shr edi, 0x01
    c.edi = c.edi & 0x1u;  // 00063349 and edi, 0x01
    if ((c.eax & 0xFF) != 0) goto loc_0006335E;  // 0006334E jnz 0x0006335E
    if (c.edi == 0) goto loc_0006335E;  // 00063352 jz 0x0006335E
    c.edi = Pop(c);  // 00063354 pop edi
    c.eax = 0x1u;  // 00063355 mov eax, 0x01
    c.esi = Pop(c);  // 0006335A pop esi
    return Ret(c, 0xC);  // 0006335B ret 0x0C
loc_0006335E:
    c.eax = R32(c.esp + 0x10u);  // 0006335E mov eax, [esp+0x10]
    if (c.eax != 0) goto loc_00063390;  // 00063364 jnz 0x00063390
    c.eax = R32(c.esi);  // 00063366 mov eax, [esi]
    c.eax = c.eax - 1u;  // 00063368 dec eax
    ua = c.eax;
    W32(c.esi, c.eax);  // 0006336B mov [esi], eax
    if (int32_t(ua) > 0) goto loc_0006338B;  // 0006336D jnle 0x0006338B
loc_0006336F:
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x58u)));  // 0006336F mov al, byte ptr [esi+0x58]
    if ((c.eax & 0xFF) != 0) {  // 00063374 jz 0x0006337C
        c.eax = R32(c.ecx);  // 00063376 mov eax, [ecx]
        Push(c, c.esi);  // 00063378 push esi
        CallAt(c, R32(c.eax + 0x10u), 0x0006337C);  // 00063379 call [eax+0x10]
    }
    Push(c, c.esi);  // 0006337C push esi
    CallAt(c, 0x0006ECE0, 0x00063382);  // 0006337D call 0x0006ECE0
    c.esp = c.esp + 0x4u;  // 00063382 add esp, 0x04
    c.eax = c.edi;  // 00063385 mov eax, edi
    c.eax = (c.eax != 0) ? 0xFFFFFFFFu : 0u;  // 00063387 neg eax; 00063389 sbb eax, eax (the carry of neg)
loc_0006338B:
    c.edi = Pop(c);  // 0006338B pop edi
    c.esi = Pop(c);  // 0006338C pop esi
    return Ret(c, 0xC);  // 0006338D ret 0x0C
loc_00063390:
    if (c.eax != 0x1u) goto loc_0006336F;  // 00063393 jnz 0x0006336F
    if (R32(c.esi + 0x4u) == 0xFu) goto loc_0006336F;  // 00063399 jz 0x0006336F
    c.eax = R32(c.esi);  // 0006339B mov eax, [esi]
    c.edi = Pop(c);  // 0006339D pop edi
    c.esi = Pop(c);  // 0006339E pop esi
    return Ret(c, 0xC);  // 0006339F ret 0x0C
}

// nglTextureManager_ReleaseIfBusy (000253C0): (ecx the manager; three arguments, ret 0xC) while it is busy (+0xA) or loading (+8): busy cleared, the mode (second argument) set to 2 and nglTextureManager_Release's body run; else 1
void nglTextureManager_ReleaseIfBusy(X86Context& c) {
    uint32_t ua = 0;
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0xAu)));  // 000253C0 mov al, byte ptr [ecx+0x0A]
    if ((c.eax & 0xFF) != 0) goto loc_000253D6;  // 000253C5 jnz 0x000253D6
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x8u)));  // 000253C7 mov al, byte ptr [ecx+0x08]
    if ((c.eax & 0xFF) != 0) goto loc_000253D6;  // 000253CC jnz 0x000253D6
    c.eax = 0x1u;  // 000253CE mov eax, 0x01
    return Ret(c, 0xC);  // 000253D3 ret 0x0C
loc_000253D6:
    W8(c.ecx + 0xAu, uint8_t(0x0u));  // 000253D6 mov byte ptr [ecx+0x0A], 0x00
    W32(c.esp + 0x8u, 0x2u);  // 000253DA mov dword ptr [esp+0x08], 0x02
    goto loc_00063330;  // 000253E2 jmp 0x00063330
loc_00063330:
    Push(c, c.esi);  // 00063330 push esi
    c.esi = R32(c.esp + 0x8u);  // 00063331 mov esi, [esp+0x08]
    if (c.esi == 0) {  // 00063337 jnz 0x0006333F
        c.eax = 0u;  // 00063339 xor eax, eax
        c.esi = Pop(c);  // 0006333B pop esi
        return Ret(c, 0xC);  // 0006333C ret 0x0C
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x10u)));  // 0006333F mov al, byte ptr [esp+0x10]
    Push(c, c.edi);  // 00063343 push edi
    c.edi = R32(c.esi + 0x28u);  // 00063344 mov edi, [esi+0x28]
    c.edi = c.edi >> 1u;  // 00063347 shr edi, 0x01
    c.edi = c.edi & 0x1u;  // 00063349 and edi, 0x01
    if ((c.eax & 0xFF) != 0) goto loc_0006335E;  // 0006334E jnz 0x0006335E
    if (c.edi == 0) goto loc_0006335E;  // 00063352 jz 0x0006335E
    c.edi = Pop(c);  // 00063354 pop edi
    c.eax = 0x1u;  // 00063355 mov eax, 0x01
    c.esi = Pop(c);  // 0006335A pop esi
    return Ret(c, 0xC);  // 0006335B ret 0x0C
loc_0006335E:
    c.eax = R32(c.esp + 0x10u);  // 0006335E mov eax, [esp+0x10]
    if (c.eax != 0) goto loc_00063390;  // 00063364 jnz 0x00063390
    c.eax = R32(c.esi);  // 00063366 mov eax, [esi]
    c.eax = c.eax - 1u;  // 00063368 dec eax
    ua = c.eax;
    W32(c.esi, c.eax);  // 0006336B mov [esi], eax
    if (int32_t(ua) > 0) goto loc_0006338B;  // 0006336D jnle 0x0006338B
loc_0006336F:
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x58u)));  // 0006336F mov al, byte ptr [esi+0x58]
    if ((c.eax & 0xFF) != 0) {  // 00063374 jz 0x0006337C
        c.eax = R32(c.ecx);  // 00063376 mov eax, [ecx]
        Push(c, c.esi);  // 00063378 push esi
        CallAt(c, R32(c.eax + 0x10u), 0x0006337C);  // 00063379 call [eax+0x10]
    }
    Push(c, c.esi);  // 0006337C push esi
    CallAt(c, 0x0006ECE0, 0x00063382);  // 0006337D call 0x0006ECE0
    c.esp = c.esp + 0x4u;  // 00063382 add esp, 0x04
    c.eax = c.edi;  // 00063385 mov eax, edi
    c.eax = (c.eax != 0) ? 0xFFFFFFFFu : 0u;  // 00063387 neg eax; 00063389 sbb eax, eax (the carry of neg)
loc_0006338B:
    c.edi = Pop(c);  // 0006338B pop edi
    c.esi = Pop(c);  // 0006338C pop esi
    return Ret(c, 0xC);  // 0006338D ret 0x0C
loc_00063390:
    if (c.eax != 0x1u) goto loc_0006336F;  // 00063393 jnz 0x0006336F
    if (R32(c.esi + 0x4u) == 0xFu) goto loc_0006336F;  // 00063399 jz 0x0006336F
    c.eax = R32(c.esi);  // 0006339B mov eax, [esi]
    c.edi = Pop(c);  // 0006339D pop edi
    c.esi = Pop(c);  // 0006339E pop esi
    return Ret(c, 0xC);  // 0006339F ret 0x0C
}

// nglMeshManager_ReleaseIfBusy (000254F0): (ecx the manager; three arguments, ret 0xC) while it is busy (+0xA) or loading (+8): busy cleared, the force argument set to 2 and nglMeshManager_Release's body run; else 1
void nglMeshManager_ReleaseIfBusy(X86Context& c) {
    uint32_t ua = 0;
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0xAu)));  // 000254F0 mov al, byte ptr [ecx+0x0A]
    if ((c.eax & 0xFF) != 0) goto loc_00025506;  // 000254F5 jnz 0x00025506
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x8u)));  // 000254F7 mov al, byte ptr [ecx+0x08]
    if ((c.eax & 0xFF) != 0) goto loc_00025506;  // 000254FC jnz 0x00025506
    c.eax = 0x1u;  // 000254FE mov eax, 0x01
    return Ret(c, 0xC);  // 00025503 ret 0x0C
loc_00025506:
    W8(c.ecx + 0xAu, uint8_t(0x0u));  // 00025506 mov byte ptr [ecx+0x0A], 0x00
    W32(c.esp + 0x8u, 0x2u);  // 0002550A mov dword ptr [esp+0x08], 0x02
    goto loc_000675E0;  // 00025512 jmp 0x000675E0
loc_000675E0:
    Push(c, c.ebp);  // 000675E0 push ebp
    c.ebp = R32(c.esp + 0x8u);  // 000675E1 mov ebp, [esp+0x08]
    ua = c.ebp;
    Push(c, c.esi);  // 000675E7 push esi
    c.esi = c.ecx;  // 000675E8 mov esi, ecx
    if (ua == 0) goto loc_0006770B;  // 000675EA jz 0x0006770B
    c.eax = R32(c.esp + 0x10u);  // 000675F0 mov eax, [esp+0x10]
    if (c.eax == 0) {  // 000675F6 jnz 0x0006760B
        c.eax = R32(c.ebp + 0x120u);  // 000675F8 mov eax, [ebp+0x120]
        c.eax = c.eax - 1u;  // 000675FE dec eax
        ua = c.eax;
        W32(c.ebp + 0x120u, c.eax);  // 000675FF mov [ebp+0x120], eax
        if (ua != 0) goto loc_0006770D;  // 00067605 jnz 0x0006770D
    }
    c.eax = R32(c.ebp + 0x144u);  // 0006760B mov eax, [ebp+0x144]
    c.ecx = R32(0x9028E0u);  // 00067611 mov ecx, [0x009028E0]
    c.eax = c.eax + 1u;  // 00067617 inc eax
    if (int32_t(c.eax) >= int32_t(c.ecx)) {  // 0006761A jl 0x0006764F
        Push(c, 0x0u);  // 0006761C push 0x00
        Push(c, 0x0u);  // 0006761E push 0x00
        Push(c, 0x0u);  // 00067620 push 0x00
        W32(0x903C88u, 0x0u);  // 00067622 mov dword ptr [0x00903C88], 0x00
        W32(0x903C8Cu, 0x0u);  // 0006762C mov dword ptr [0x00903C8C], 0x00
        W32(0x903C90u, 0x0u);  // 00067636 mov dword ptr [0x00903C90], 0x00
        CallAt(c, 0x003E75E0, 0x00067645);  // 00067640 call 0x003E75E0
        CallAt(c, 0x0006A6C0, 0x0006764A);  // 00067645 call 0x0006A6C0
        CallAt(c, 0x003E6200, 0x0006764F);  // 0006764A call 0x003E6200
    }
    SetLow8(c.eax, uint32_t(R8(c.ebp + 0x4u)));  // 0006764F mov al, byte ptr [ebp+0x04]
    if ((c.eax & 0xFF) != 0) {  // 00067654 jz 0x0006765E
        c.edx = R32(c.esi);  // 00067656 mov edx, [esi]
        Push(c, c.ebp);  // 00067658 push ebp
        c.ecx = c.esi;  // 00067659 mov ecx, esi
        CallAt(c, R32(c.edx + 0x10u), 0x0006765E);  // 0006765B call [edx+0x10]
    }
    c.esi = R32(c.ebp + 0x138u);  // 0006765E mov esi, [ebp+0x138]
    if (c.esi == 0) goto loc_000676AC;  // 00067666 jz 0x000676AC
    Push(c, c.edi);  // 00067668 push edi
    c.esp = c.esp;  // 00067669 lea esp, [esp]
loc_00067670:
    c.eax = R32(c.esi + 0x8u);  // 00067670 mov eax, [esi+0x08]
    c.edi = 0u;  // 00067673 xor edi, edi
    if (int32_t(c.eax) == 0) goto loc_00067698;  // 00067677 jbe 0x00067698
    c.esp = c.esp;  // 00067679 lea esp, [esp]
loc_00067680:
    c.eax = R32(c.esi + 0xCu);  // 00067680 mov eax, [esi+0x0C]
    c.ecx = R32(c.eax + c.edi * 8 + 0x4u);  // 00067683 mov ecx, [eax+edi*8+0x04]
    Push(c, c.ecx);  // 00067687 push ecx
    CallAt(c, 0x0007A4C0, 0x0006768D);  // 00067688 call 0x0007A4C0
    c.eax = R32(c.esi + 0x8u);  // 0006768D mov eax, [esi+0x08]
    c.esp = c.esp + 0x4u;  // 00067690 add esp, 0x04
    c.edi = c.edi + 1u;  // 00067693 inc edi
    if (c.edi < c.eax) goto loc_00067680;  // 00067696 jb 0x00067680
loc_00067698:
    c.ecx = R32(0x902A80u);  // 00067698 mov ecx, [0x00902A80]
    c.edx = R32(c.ecx);  // 0006769E mov edx, [ecx]
    Push(c, c.esi);  // 000676A0 push esi
    CallAt(c, R32(c.edx + 0x10u), 0x000676A4);  // 000676A1 call [edx+0x10]
    c.esi = R32(c.esi + 0x38u);  // 000676A4 mov esi, [esi+0x38]
    if (c.esi != 0) goto loc_00067670;  // 000676A9 jnz 0x00067670
    c.edi = Pop(c);  // 000676AB pop edi
loc_000676AC:
    c.esi = R32(c.ebp + 0x13Cu);  // 000676AC mov esi, [ebp+0x13C]
    if (c.esi == 0) goto loc_000676CC;  // 000676B4 jz 0x000676CC
loc_000676B6:
    c.eax = R32(c.esi + 0x4u);  // 000676B6 mov eax, [esi+0x04]
    if (c.eax != 0) {  // 000676BB jz 0x000676C5
        c.ecx = c.eax;  // 000676BD mov ecx, eax
        c.eax = R32(c.ecx);  // 000676BF mov eax, [ecx]
        Push(c, c.esi);  // 000676C1 push esi
        CallAt(c, R32(c.eax + 0x10u), 0x000676C5);  // 000676C2 call [eax+0x10]
    }
    c.esi = R32(c.esi + 0xCu);  // 000676C5 mov esi, [esi+0x0C]
    if (c.esi != 0) goto loc_000676B6;  // 000676CA jnz 0x000676B6
loc_000676CC:
    c.esi = R32(c.ebp + 0x140u);  // 000676CC mov esi, [ebp+0x140]
    if (c.esi == 0) goto loc_000676E9;  // 000676D4 jz 0x000676E9
loc_000676D6:
    c.ecx = R32(0x902A88u);  // 000676D6 mov ecx, [0x00902A88]
    c.edx = R32(c.ecx);  // 000676DC mov edx, [ecx]
    Push(c, c.esi);  // 000676DE push esi
    CallAt(c, R32(c.edx + 0x10u), 0x000676E2);  // 000676DF call [edx+0x10]
    c.esi = R32(c.esi + 0x10u);  // 000676E2 mov esi, [esi+0x10]
    if (c.esi != 0) goto loc_000676D6;  // 000676E7 jnz 0x000676D6
loc_000676E9:
    SetLow8(c.eax, uint32_t(R8(c.ebp + 0x130u)));  // 000676E9 mov al, byte ptr [ebp+0x130]
    if ((c.eax & 0xFF) == 0) {  // 000676F1 jnz 0x00067702
        c.eax = c.ebp + 0x124u;  // 000676F3 lea eax, [ebp+0x124]
        Push(c, c.eax);  // 000676F9 push eax
        CallAt(c, 0x00093B90, 0x000676FF);  // 000676FA call 0x00093B90
        c.esp = c.esp + 0x4u;  // 000676FF add esp, 0x04
    }
    Push(c, c.ebp);  // 00067702 push ebp
    CallAt(c, 0x000939B0, 0x00067708);  // 00067703 call 0x000939B0
    c.esp = c.esp + 0x4u;  // 00067708 add esp, 0x04
loc_0006770B:
    c.eax = 0u;  // 0006770B xor eax, eax
loc_0006770D:
    c.esi = Pop(c);  // 0006770D pop esi
    c.ebp = Pop(c);  // 0006770E pop ebp
    return Ret(c, 0xC);  // 0006770F ret 0x0C
}

// NAL_GroupedAnimManager_ReleaseIfBusy (000256C0): (ecx the manager; three arguments, ret 0xC) while it is busy (+0xA) or loading (+8): busy cleared, the force argument set to 2 and NAL_GroupedAnimManager_Release's body run; else 1
void NAL_GroupedAnimManager_ReleaseIfBusy(X86Context& c) {
    uint32_t ua = 0;
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0xAu)));  // 000256C0 mov al, byte ptr [ecx+0x0A]
    if ((c.eax & 0xFF) != 0) goto loc_000256D6;  // 000256C5 jnz 0x000256D6
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x8u)));  // 000256C7 mov al, byte ptr [ecx+0x08]
    if ((c.eax & 0xFF) != 0) goto loc_000256D6;  // 000256CC jnz 0x000256D6
    c.eax = 0x1u;  // 000256CE mov eax, 0x01
    return Ret(c, 0xC);  // 000256D3 ret 0x0C
loc_000256D6:
    W8(c.ecx + 0xAu, uint8_t(0x0u));  // 000256D6 mov byte ptr [ecx+0x0A], 0x00
    W32(c.esp + 0x8u, 0x2u);  // 000256DA mov dword ptr [esp+0x08], 0x02
    goto loc_0008E010;  // 000256E2 jmp 0x0008E010
loc_0008E010:
    Push(c, c.esi);  // 0008E010 push esi
    c.esi = R32(c.esp + 0x8u);  // 0008E011 mov esi, [esp+0x08]
    if (c.esi == 0) goto loc_0008E04E;  // 0008E017 jz 0x0008E04E
    c.eax = R32(c.esp + 0xCu);  // 0008E019 mov eax, [esp+0x0C]
    if (c.eax == 0) {  // 0008E01F jnz 0x0008E02C
        c.eax = R32(c.esi + 0x4Cu);  // 0008E021 mov eax, [esi+0x4C]
        c.eax = c.eax - 1u;  // 0008E024 dec eax
        ua = c.eax;
        W32(c.esi + 0x4Cu, c.eax);  // 0008E027 mov [esi+0x4C], eax
        if (int32_t(ua) > 0) goto loc_0008E050;  // 0008E02A jnle 0x0008E050
    }
    c.eax = R32(c.ecx);  // 0008E02C mov eax, [ecx]
    Push(c, c.esi);  // 0008E02E push esi
    CallAt(c, R32(c.eax + 0x10u), 0x0008E032);  // 0008E02F call [eax+0x10]
    Push(c, c.esi);  // 0008E032 push esi
    CallAt(c, 0x0008DE20, 0x0008E038);  // 0008E033 call 0x0008DE20
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x4u)));  // 0008E038 mov al, byte ptr [esi+0x04]
    c.esp = c.esp + 0x4u;  // 0008E03B add esp, 0x04
    if (((c.eax & 0xFF) & 0x4u) != 0) goto loc_0008E04E;  // 0008E040 jnz 0x0008E04E
    c.esi = c.esi + 0x40u;  // 0008E042 add esi, 0x40
    Push(c, c.esi);  // 0008E045 push esi
    CallAt(c, 0x00093B90, 0x0008E04B);  // 0008E046 call 0x00093B90
    c.esp = c.esp + 0x4u;  // 0008E04B add esp, 0x04
loc_0008E04E:
    c.eax = 0u;  // 0008E04E xor eax, eax
loc_0008E050:
    c.esi = Pop(c);  // 0008E050 pop esi
    return Ret(c, 0xC);  // 0008E051 ret 0x0C
}

// nglPaletteManager_Load (00063B60): (ecx the manager; the record (a 32-byte name block), ret 4) "<0x9025F8><name>.ddsp" named, a 0x140-byte palette (Mem_AlignedAlloc) given the path (+0x20), count 1 (+0x124), +0x120 cleared, the name block and the file read into +0x128 (nglReadFile, 0x30000 aligned 0x40); a failed read or parse (nglParseDDSPalette) frees what was made and returns 0; else the palette added to the manager (vtable +0xC) and returned
void nglPaletteManager_Load(X86Context& c) {
    uint32_t ua = 0;
    goto loc_00079100;  // 00063B60 jmp 0x00079100
loc_00079100:
    c.esp = c.esp - 0x100u;  // 00079100 sub esp, 0x100
    Push(c, c.ebx);  // 00079106 push ebx
    Push(c, c.ebp);  // 00079107 push ebp
    Push(c, c.esi);  // 00079108 push esi
    Push(c, c.edi);  // 00079109 push edi
    c.edi = R32(c.esp + 0x114u);  // 0007910A mov edi, [esp+0x114]
    c.ebx = c.edi + 0x4u;  // 00079111 lea ebx, [edi+0x04]
    Push(c, c.ebx);  // 00079114 push ebx
    Push(c, 0x9025F8u);  // 00079115 push 0x9025F8
    Push(c, 0x7C04C8u);  // 0007911A push 0x7C04C8
    c.eax = c.esp + 0x1Cu;  // 0007911F lea eax, [esp+0x1C]
    Push(c, 0x100u);  // 00079123 push 0x100
    Push(c, c.eax);  // 00079128 push eax
    c.ebp = c.ecx;  // 00079129 mov ebp, ecx
    CallAt(c, 0x001EEBFF, 0x00079130);  // 0007912B call 0x001EEBFF
    Push(c, 0x0u);  // 00079130 push 0x00
    Push(c, 0x4u);  // 00079132 push 0x04
    Push(c, 0x140u);  // 00079134 push 0x140
    CallAt(c, 0x00093950, 0x0007913E);  // 00079139 call 0x00093950
    c.esi = c.eax;  // 0007913E mov esi, eax
    c.eax = 0x9025F8u;  // 00079140 mov eax, 0x9025F8
    c.edx = c.esi + 0x20u;  // 00079145 lea edx, [esi+0x20]
    c.esp = c.esp + 0x20u;  // 00079148 add esp, 0x20
    W32(c.esi + 0x124u, 0x1u);  // 0007914B mov dword ptr [esi+0x124], 0x01
    W8(c.esi + 0x120u, uint8_t(0x0u));  // 00079155 mov byte ptr [esi+0x120], 0x00
    c.edx = c.edx - c.eax;  // 0007915C sub edx, eax
    c.edi = c.edi;  // 0007915E mov edi, edi
loc_00079160:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00079160 mov cl, byte ptr [eax]
    W8(c.edx + c.eax * 1, uint8_t((c.ecx & 0xFF)));  // 00079162 mov byte ptr [edx+eax*1], cl
    c.eax = c.eax + 1u;  // 00079165 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_00079160;  // 00079168 jnz 0x00079160
    c.ecx = R32(c.edi);  // 0007916A mov ecx, [edi]
    W32(c.esi, c.ecx);  // 0007916C mov [esi], ecx
    c.edx = R32(c.ebx);  // 0007916E mov edx, [ebx]
    W32(c.esi + 0x4u, c.edx);  // 00079170 mov [esi+0x04], edx
    c.eax = R32(c.edi + 0x8u);  // 00079173 mov eax, [edi+0x08]
    W32(c.esi + 0x8u, c.eax);  // 00079176 mov [esi+0x08], eax
    c.ecx = R32(c.edi + 0xCu);  // 00079179 mov ecx, [edi+0x0C]
    W32(c.esi + 0xCu, c.ecx);  // 0007917C mov [esi+0x0C], ecx
    c.edx = R32(c.edi + 0x10u);  // 0007917F mov edx, [edi+0x10]
    W32(c.esi + 0x10u, c.edx);  // 00079182 mov [esi+0x10], edx
    c.eax = R32(c.edi + 0x14u);  // 00079185 mov eax, [edi+0x14]
    W32(c.esi + 0x14u, c.eax);  // 00079188 mov [esi+0x14], eax
    c.ecx = R32(c.edi + 0x18u);  // 0007918B mov ecx, [edi+0x18]
    Push(c, 0x30000u);  // 0007918E push 0x30000
    Push(c, 0x40u);  // 00079193 push 0x40
    c.ebx = c.esi + 0x128u;  // 00079195 lea ebx, [esi+0x128]
    W32(c.esi + 0x18u, c.ecx);  // 0007919B mov [esi+0x18], ecx
    c.edx = R32(c.edi + 0x1Cu);  // 0007919E mov edx, [edi+0x1C]
    c.eax = c.esp + 0x18u;  // 000791A1 lea eax, [esp+0x18]
    Push(c, c.ebx);  // 000791A5 push ebx
    Push(c, c.eax);  // 000791A6 push eax
    W32(c.esi + 0x1Cu, c.edx);  // 000791A7 mov [esi+0x1C], edx
    CallAt(c, 0x00093A50, 0x000791AF);  // 000791AA call 0x00093A50
    c.esp = c.esp + 0x10u;  // 000791AF add esp, 0x10
    ua = (c.eax & 0xFF);
    Push(c, c.esi);  // 000791B4 push esi
    if (ua == 0) {  // 000791B5 jnz 0x000791CE
        CallAt(c, 0x000939B0, 0x000791BC);  // 000791B7 call 0x000939B0
        c.esp = c.esp + 0x4u;  // 000791BC add esp, 0x04
        c.edi = Pop(c);  // 000791BF pop edi
        c.esi = Pop(c);  // 000791C0 pop esi
        c.ebp = Pop(c);  // 000791C1 pop ebp
        c.eax = 0u;  // 000791C2 xor eax, eax
        c.ebx = Pop(c);  // 000791C4 pop ebx
        c.esp = c.esp + 0x100u;  // 000791C5 add esp, 0x100
        return Ret(c, 0x4);  // 000791CB ret 0x04
    }
    Push(c, c.edi);  // 000791CE push edi
    CallAt(c, 0x00079020, 0x000791D4);  // 000791CF call 0x00079020
    c.esp = c.esp + 0x8u;  // 000791D4 add esp, 0x08
    if ((c.eax & 0xFF) == 0) {  // 000791D9 jnz 0x000791F9
        Push(c, c.ebx);  // 000791DB push ebx
        CallAt(c, 0x00093B90, 0x000791E1);  // 000791DC call 0x00093B90
        Push(c, c.esi);  // 000791E1 push esi
        CallAt(c, 0x000939B0, 0x000791E7);  // 000791E2 call 0x000939B0
        c.esp = c.esp + 0x8u;  // 000791E7 add esp, 0x08
        c.edi = Pop(c);  // 000791EA pop edi
        c.esi = Pop(c);  // 000791EB pop esi
        c.ebp = Pop(c);  // 000791EC pop ebp
        c.eax = 0u;  // 000791ED xor eax, eax
        c.ebx = Pop(c);  // 000791EF pop ebx
        c.esp = c.esp + 0x100u;  // 000791F0 add esp, 0x100
        return Ret(c, 0x4);  // 000791F6 ret 0x04
    }
    c.edx = R32(c.ebp);  // 000791F9 mov edx, [ebp]
    Push(c, c.esi);  // 000791FC push esi
    c.ecx = c.ebp;  // 000791FD mov ecx, ebp
    CallAt(c, R32(c.edx + 0xCu), 0x00079202);  // 000791FF call [edx+0x0C]
    c.edi = Pop(c);  // 00079202 pop edi
    c.eax = c.esi;  // 00079203 mov eax, esi
    c.esi = Pop(c);  // 00079205 pop esi
    c.ebp = Pop(c);  // 00079206 pop ebp
    c.ebx = Pop(c);  // 00079207 pop ebx
    c.esp = c.esp + 0x100u;  // 00079208 add esp, 0x100
    return Ret(c, 0x4);  // 0007920E ret 0x04
}

// nglPaletteManager_Release (00063B70): (ecx the manager; the palette, force, ret 0xC) unless forced, its count (+0x124) lowered and kept while above 0; else removed from the manager when registered (+4), each of its device palettes (+0x13C, count at +0x134's +8) freed (nglFreePalette), the list freed, the file block (+0x128) freed unless +0x120, and the palette freed (Mem_AlignedFree); returns 0
void nglPaletteManager_Release(X86Context& c) {
    uint32_t ua = 0;
    goto loc_00079220;  // 00063B70 jmp 0x00079220
loc_00079220:
    Push(c, c.esi);  // 00079220 push esi
    c.esi = R32(c.esp + 0x8u);  // 00079221 mov esi, [esp+0x08]
    if (c.esi == 0) {  // 00079227 jnz 0x0007922F
        c.eax = 0u;  // 00079229 xor eax, eax
        c.esi = Pop(c);  // 0007922B pop esi
        return Ret(c, 0xC);  // 0007922C ret 0x0C
    }
    c.eax = R32(c.esp + 0xCu);  // 0007922F mov eax, [esp+0x0C]
    ua = c.eax;
    Push(c, c.edi);  // 00079235 push edi
    if (ua == 0) {  // 00079236 jnz 0x0007924B
        c.edi = R32(c.esi + 0x124u);  // 00079238 mov edi, [esi+0x124]
        c.edi = c.edi - 1u;  // 0007923E dec edi
        c.eax = c.edi;  // 0007923F mov eax, edi
        ua = c.eax;
        W32(c.esi + 0x124u, c.edi);  // 00079243 mov [esi+0x124], edi
        if (int32_t(ua) > 0) goto loc_000792B7;  // 00079249 jnle 0x000792B7
    }
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x4u)));  // 0007924B mov al, byte ptr [esi+0x04]
    if ((c.eax & 0xFF) != 0) {  // 00079250 jz 0x00079258
        c.eax = R32(c.ecx);  // 00079252 mov eax, [ecx]
        Push(c, c.esi);  // 00079254 push esi
        CallAt(c, R32(c.eax + 0x10u), 0x00079258);  // 00079255 call [eax+0x10]
    }
    c.ecx = R32(c.esi + 0x134u);  // 00079258 mov ecx, [esi+0x134]
    c.edi = uint32_t(R16(c.ecx + 0x8u));  // 0007925E movzx edi, word ptr [ecx+0x08]
    c.edi = c.edi - 1u;  // 00079262 dec edi
    if (int32_t(c.edi) < 0) goto loc_0007927A;  // 00079263 js 0x0007927A
loc_00079265:
    c.edx = R32(c.esi + 0x13Cu);  // 00079265 mov edx, [esi+0x13C]
    c.eax = R32(c.edx + c.edi * 4);  // 0007926B mov eax, [edx+edi*4]
    Push(c, c.eax);  // 0007926E push eax
    CallAt(c, 0x0007B130, 0x00079274);  // 0007926F call 0x0007B130
    c.esp = c.esp + 0x4u;  // 00079274 add esp, 0x04
    c.edi = c.edi - 1u;  // 00079277 dec edi
    if (int32_t(c.edi) >= 0) goto loc_00079265;  // 00079278 jns 0x00079265
loc_0007927A:
    c.ecx = R32(c.esi + 0x13Cu);  // 0007927A mov ecx, [esi+0x13C]
    Push(c, c.ecx);  // 00079280 push ecx
    CallAt(c, 0x000939B0, 0x00079286);  // 00079281 call 0x000939B0
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x120u)));  // 00079286 mov al, byte ptr [esi+0x120]
    c.esp = c.esp + 0x4u;  // 0007928C add esp, 0x04
    ua = (c.eax & 0xFF);
    W32(c.esi + 0x13Cu, 0x0u);  // 00079291 mov dword ptr [esi+0x13C], 0x00
    if (ua == 0) {  // 0007929B jnz 0x000792AC
        c.edx = c.esi + 0x128u;  // 0007929D lea edx, [esi+0x128]
        Push(c, c.edx);  // 000792A3 push edx
        CallAt(c, 0x00093B90, 0x000792A9);  // 000792A4 call 0x00093B90
        c.esp = c.esp + 0x4u;  // 000792A9 add esp, 0x04
    }
    Push(c, c.esi);  // 000792AC push esi
    CallAt(c, 0x000939B0, 0x000792B2);  // 000792AD call 0x000939B0
    c.esp = c.esp + 0x4u;  // 000792B2 add esp, 0x04
    c.eax = 0u;  // 000792B5 xor eax, eax
loc_000792B7:
    c.edi = Pop(c);  // 000792B7 pop edi
    c.esi = Pop(c);  // 000792B8 pop esi
    return Ret(c, 0xC);  // 000792B9 ret 0x0C
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0001CDF0) { decomp::NAL_AnimState_BlendWeightedThunk(ctx); }
DECOMP_FUNC(000253B0) { decomp::ZoneManager_ForwardInner14(ctx); }
DECOMP_FUNC(00025310) { decomp::NAL_SkeletonManager_Load(ctx); }
DECOMP_FUNC(00025320) { decomp::NAL_SkeletonManager_Release(ctx); }
DECOMP_FUNC(00025520) { decomp::nglMeshManager_Load(ctx); }
DECOMP_FUNC(00025530) { decomp::nglMeshManager_Release(ctx); }
DECOMP_FUNC(00025650) { decomp::nglMeshManager_ReturnZero(ctx); }
DECOMP_FUNC(00025660) { decomp::nglMeshManager_ReturnOne(ctx); }
DECOMP_FUNC(000256A0) { decomp::NAL_AnimManager_ReturnZero(ctx); }
DECOMP_FUNC(000256B0) { decomp::NAL_AnimManager_ReturnOne(ctx); }
DECOMP_FUNC(000256F0) { decomp::NAL_GroupedAnimManager_Load(ctx); }
DECOMP_FUNC(00025700) { decomp::NAL_GroupedAnimManager_Release(ctx); }
DECOMP_FUNC(00025830) { decomp::NAL_AnimManager_Load(ctx); }
DECOMP_FUNC(00025840) { decomp::NAL_AnimManager_Release(ctx); }
DECOMP_FUNC(000254E0) { decomp::nglTextureManager_Release(ctx); }
DECOMP_FUNC(000253C0) { decomp::nglTextureManager_ReleaseIfBusy(ctx); }
DECOMP_FUNC(000254F0) { decomp::nglMeshManager_ReleaseIfBusy(ctx); }
DECOMP_FUNC(000256C0) { decomp::NAL_GroupedAnimManager_ReleaseIfBusy(ctx); }
DECOMP_FUNC(00063B60) { decomp::nglPaletteManager_Load(ctx); }
DECOMP_FUNC(00063B70) { decomp::nglPaletteManager_Release(ctx); }
