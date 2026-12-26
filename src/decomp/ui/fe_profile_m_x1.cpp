// ui/fe_profile: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// CreateProfileMenu_MoveRight_31B310 (0031B310): as FE_KEYBOARD(0031B310, CreateProfileMenu_MoveRight(ctx.ecx, ctx.eax)) was
void CreateProfileMenu_MoveRight_31B310(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0031B310 push esi
    c.esi = c.ecx;  // 0031B311 mov esi, ecx
    SetLow16(c.eax, uint32_t(R16(c.esi + 0x22u)));  // 0031B313 mov ax, word ptr [esi+0x22]
    ua = (c.eax & 0xFFFF); ub = 0x24u;
    Push(c, c.edi);  // 0031B31B push edi
    c.edi = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));  // 0031B31C movsx edi, ax
    if (ua != ub) goto loc_0031B340;  // 0031B31F jnz 0x0031B340
    c.eax = R32(c.esi + 0x4u);  // 0031B321 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x4Cu);  // 0031B324 mov ecx, [eax+0x4C]
    c.edx = R32(c.ecx);  // 0031B327 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x24u), 0x0031B32C);  // 0031B329 call [edx+0x24]
    if ((c.eax & 0xFF) == 0) goto loc_0031B340;  // 0031B32E jz 0x0031B340
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x22u)))));  // 0031B330 movsx eax, word ptr [esi+0x22]
    c.ecx = R32(c.esi + 0x4u);  // 0031B334 mov ecx, [esi+0x04]
    c.edx = R32(c.ecx + c.eax * 4);  // 0031B337 mov edx, [ecx+eax*4]
    W16(c.edx + 0xEu, uint16_t(0x27u));  // 0031B33A mov word ptr [edx+0x0E], 0x27
loc_0031B340:
    if (uint32_t(R16(c.esi + 0x22u)) != 0x1Bu) goto loc_0031B369;  // 0031B345 jnz 0x0031B369
    c.eax = R32(c.esi + 0x4u);  // 0031B347 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x90u);  // 0031B34A mov ecx, [eax+0x90]
    c.edx = R32(c.ecx);  // 0031B350 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x24u), 0x0031B355);  // 0031B352 call [edx+0x24]
    if ((c.eax & 0xFF) == 0) goto loc_0031B369;  // 0031B357 jz 0x0031B369
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x22u)))));  // 0031B359 movsx eax, word ptr [esi+0x22]
    c.ecx = R32(c.esi + 0x4u);  // 0031B35D mov ecx, [esi+0x04]
    c.edx = R32(c.ecx + c.eax * 4);  // 0031B360 mov edx, [ecx+eax*4]
    W16(c.edx + 0xEu, uint16_t(0x13u));  // 0031B363 mov word ptr [edx+0x0E], 0x13
loc_0031B369:
    if (uint32_t(R16(c.esi + 0x22u)) == 0x27u) {  // 0031B36E jnz 0x0031B382
        c.eax = R32(c.esi + 0x4u);  // 0031B370 mov eax, [esi+0x04]
        c.ecx = R32(c.eax + 0x94u);  // 0031B373 mov ecx, [eax+0x94]
        c.edx = R32(c.ecx);  // 0031B379 mov edx, [ecx]
        CallAt(c, R32(c.edx + 0x24u), 0x0031B37E);  // 0031B37B call [edx+0x24]
        if ((c.eax & 0xFF) != 0) goto loc_0031B3C3;  // 0031B380 jnz 0x0031B3C3
    }
    c.ecx = c.esi;  // 0031B382 mov ecx, esi
    CallAt(c, 0x003148B0, 0x0031B389);  // 0031B384 call 0x003148B0
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x22u)))));  // 0031B389 movsx eax, word ptr [esi+0x22]
    if (c.edi != c.eax) {  // 0031B38F jz 0x0031B398
        c.edx = R32(c.esi);  // 0031B391 mov edx, [esi]
        c.ecx = c.esi;  // 0031B393 mov ecx, esi
        CallAt(c, R32(c.edx + 0x10u), 0x0031B398);  // 0031B395 call [edx+0x10]
    }
    c.eax = 0x24u;  // 0031B398 mov eax, 0x24
    if (uint32_t(R16(c.esi + 0x22u)) == (c.eax & 0xFFFF)) {  // 0031B3A1 jnz 0x0031B3B2
        c.ecx = R32(c.esi + 0x4u);  // 0031B3A3 mov ecx, [esi+0x04]
        c.edx = R32(c.ecx + 0x90u);  // 0031B3A6 mov edx, [ecx+0x90]
        W16(c.edx + 0xEu, uint16_t(0x13u));  // 0031B3AC mov word ptr [edx+0x0E], 0x13
    }
    if (uint32_t(R16(c.esi + 0x22u)) != 0x1Bu) goto loc_0031B3C3;  // 0031B3B7 jnz 0x0031B3C3
    c.ecx = R32(c.esi + 0x4u);  // 0031B3B9 mov ecx, [esi+0x04]
    c.edx = R32(c.ecx + 0x6Cu);  // 0031B3BC mov edx, [ecx+0x6C]
    W16(c.edx + 0xEu, uint16_t((c.eax & 0xFFFF)));  // 0031B3BF mov word ptr [edx+0x0E], ax
loc_0031B3C3:
    c.edi = Pop(c);  // 0031B3C3 pop edi
    c.esi = Pop(c);  // 0031B3C4 pop esi
    return Ret(c);  // 0031B3C5 ret
}

// CreateProfileMenu_MoveLeft_31B3D0 (0031B3D0): as FE_KEYBOARD(0031B3D0, CreateProfileMenu_MoveLeft(ctx.ecx, ctx.eax)) was
void CreateProfileMenu_MoveLeft_31B3D0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 0031B3D0 push ebx
    Push(c, c.esi);  // 0031B3D1 push esi
    c.esi = c.ecx;  // 0031B3D2 mov esi, ecx
    SetLow16(c.eax, uint32_t(R16(c.esi + 0x22u)));  // 0031B3D4 mov ax, word ptr [esi+0x22]
    ua = (c.eax & 0xFFFF); ub = 0x27u;
    c.ebx = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));  // 0031B3DC movsx ebx, ax
    if (ua != ub) goto loc_0031B425;  // 0031B3DF jnz 0x0031B425
    c.eax = R32(c.esi + 0x4u);  // 0031B3E1 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x8Cu);  // 0031B3E4 mov ecx, [eax+0x8C]
    c.edx = R32(c.ecx);  // 0031B3EA mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x24u), 0x0031B3EF);  // 0031B3EC call [edx+0x24]
    if ((c.eax & 0xFF) == 0) goto loc_0031B425;  // 0031B3F1 jz 0x0031B425
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x22u)))));  // 0031B3F3 movsx eax, word ptr [esi+0x22]
    c.ecx = R32(c.esi + 0x4u);  // 0031B3F7 mov ecx, [esi+0x04]
    c.edx = R32(c.ecx + c.eax * 4);  // 0031B3FA mov edx, [ecx+eax*4]
    W16(c.edx + 0xCu, uint16_t(0x25u));  // 0031B3FD mov word ptr [edx+0x0C], 0x25
    c.eax = R32(c.esi + 0x4u);  // 0031B403 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x94u);  // 0031B406 mov ecx, [eax+0x94]
    c.edx = R32(c.ecx);  // 0031B40C mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x24u), 0x0031B411);  // 0031B40E call [edx+0x24]
    if ((c.eax & 0xFF) == 0) goto loc_0031B425;  // 0031B413 jz 0x0031B425
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x22u)))));  // 0031B415 movsx eax, word ptr [esi+0x22]
    c.ecx = R32(c.esi + 0x4u);  // 0031B419 mov ecx, [esi+0x04]
    c.edx = R32(c.ecx + c.eax * 4);  // 0031B41C mov edx, [ecx+eax*4]
    W16(c.edx + 0xCu, uint16_t(0x24u));  // 0031B41F mov word ptr [edx+0x0C], 0x24
loc_0031B425:
    if (uint32_t(R16(c.esi + 0x22u)) == 0x24u) {  // 0031B42A jnz 0x0031B43B
        c.eax = R32(c.esi + 0x4u);  // 0031B42C mov eax, [esi+0x04]
        c.ecx = R32(c.eax + 0x6Cu);  // 0031B42F mov ecx, [eax+0x6C]
        c.edx = R32(c.ecx);  // 0031B432 mov edx, [ecx]
        CallAt(c, R32(c.edx + 0x24u), 0x0031B437);  // 0031B434 call [edx+0x24]
        if ((c.eax & 0xFF) != 0) goto loc_0031B4A8;  // 0031B439 jnz 0x0031B4A8
    }
    if (uint32_t(R16(c.esi + 0x22u)) != 0x25u) goto loc_0031B464;  // 0031B440 jnz 0x0031B464
    c.eax = R32(c.esi + 0x4u);  // 0031B442 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x9Cu);  // 0031B445 mov ecx, [eax+0x9C]
    c.edx = R32(c.ecx);  // 0031B44B mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x24u), 0x0031B450);  // 0031B44D call [edx+0x24]
    if ((c.eax & 0xFF) == 0) goto loc_0031B464;  // 0031B452 jz 0x0031B464
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x22u)))));  // 0031B454 movsx eax, word ptr [esi+0x22]
    c.ecx = R32(c.esi + 0x4u);  // 0031B458 mov ecx, [esi+0x04]
    c.edx = R32(c.ecx + c.eax * 4);  // 0031B45B mov edx, [ecx+eax*4]
    W16(c.edx + 0xCu, uint16_t(0x23u));  // 0031B45E mov word ptr [edx+0x0C], 0x23
loc_0031B464:
    c.ecx = c.esi;  // 0031B464 mov ecx, esi
    CallAt(c, 0x00314920, 0x0031B46B);  // 0031B466 call 0x00314920
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x22u)))));  // 0031B46B movsx eax, word ptr [esi+0x22]
    if (c.ebx != c.eax) {  // 0031B471 jz 0x0031B47A
        c.edx = R32(c.esi);  // 0031B473 mov edx, [esi]
        c.ecx = c.esi;  // 0031B475 mov ecx, esi
        CallAt(c, R32(c.edx + 0x10u), 0x0031B47A);  // 0031B477 call [edx+0x10]
    }
    c.eax = 0x27u;  // 0031B47A mov eax, 0x27
    if (uint32_t(R16(c.esi + 0x22u)) == (c.eax & 0xFFFF)) {  // 0031B483 jnz 0x0031B494
        c.ecx = R32(c.esi + 0x4u);  // 0031B485 mov ecx, [esi+0x04]
        c.edx = R32(c.ecx + 0x9Cu);  // 0031B488 mov edx, [ecx+0x9C]
        W16(c.edx + 0xCu, uint16_t(0x23u));  // 0031B48E mov word ptr [edx+0x0C], 0x23
    }
    if (uint32_t(R16(c.esi + 0x22u)) != 0x25u) goto loc_0031B4A8;  // 0031B499 jnz 0x0031B4A8
    c.ecx = R32(c.esi + 0x4u);  // 0031B49B mov ecx, [esi+0x04]
    c.edx = R32(c.ecx + 0x94u);  // 0031B49E mov edx, [ecx+0x94]
    W16(c.edx + 0xCu, uint16_t((c.eax & 0xFFFF)));  // 0031B4A4 mov word ptr [edx+0x0C], ax
loc_0031B4A8:
    c.esi = Pop(c);  // 0031B4A8 pop esi
    c.ebx = Pop(c);  // 0031B4A9 pop ebx
    return Ret(c);  // 0031B4AA ret
}

// CreateProfileMenu_MoveDown_31B4B0 (0031B4B0): as FE_KEYBOARD(0031B4B0, CreateProfileMenu_MoveDown(ctx.ecx, ctx.eax)) was
void CreateProfileMenu_MoveDown_31B4B0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0031B4B0 push esi
    c.esi = c.ecx;  // 0031B4B1 mov esi, ecx
    SetLow16(c.eax, uint32_t(R16(c.esi + 0x22u)));  // 0031B4B3 mov ax, word ptr [esi+0x22]
    ua = (c.eax & 0xFFFF); ub = 0x1Cu;
    Push(c, c.edi);  // 0031B4BB push edi
    c.edi = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));  // 0031B4BC movsx edi, ax
    if (int16_t(ua) < int16_t(ub)) goto loc_0031B50B;  // 0031B4BF jl 0x0031B50B
    if (int16_t((c.eax & 0xFFFF)) > int16_t(0x23u)) goto loc_0031B50B;  // 0031B4C5 jnle 0x0031B50B
    c.eax = R32(c.esi + 0x4u);  // 0031B4C7 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x98u);  // 0031B4CA mov ecx, [eax+0x98]
    c.edx = R32(c.ecx);  // 0031B4D0 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x24u), 0x0031B4D5);  // 0031B4D2 call [edx+0x24]
    if ((c.eax & 0xFF) == 0) goto loc_0031B50B;  // 0031B4D7 jz 0x0031B50B
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x22u)))));  // 0031B4D9 movsx eax, word ptr [esi+0x22]
    c.ecx = R32(c.esi + 0x4u);  // 0031B4DD mov ecx, [esi+0x04]
    c.edx = R32(c.ecx + c.eax * 4);  // 0031B4E0 mov edx, [ecx+eax*4]
    W16(c.edx + 0xAu, uint16_t(0x25u));  // 0031B4E3 mov word ptr [edx+0x0A], 0x25
    c.eax = R32(c.esi + 0x4u);  // 0031B4E9 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x94u);  // 0031B4EC mov ecx, [eax+0x94]
    c.edx = R32(c.ecx);  // 0031B4F2 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x24u), 0x0031B4F7);  // 0031B4F4 call [edx+0x24]
    if ((c.eax & 0xFF) == 0) goto loc_0031B50B;  // 0031B4F9 jz 0x0031B50B
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x22u)))));  // 0031B4FB movsx eax, word ptr [esi+0x22]
    c.ecx = R32(c.esi + 0x4u);  // 0031B4FF mov ecx, [esi+0x04]
    c.edx = R32(c.ecx + c.eax * 4);  // 0031B502 mov edx, [ecx+eax*4]
    W16(c.edx + 0xAu, uint16_t(0x27u));  // 0031B505 mov word ptr [edx+0x0A], 0x27
loc_0031B50B:
    if (uint32_t(R16(c.esi + 0x22u)) != 0x1Bu) goto loc_0031B534;  // 0031B510 jnz 0x0031B534
    c.eax = R32(c.esi + 0x4u);  // 0031B512 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x9Cu);  // 0031B515 mov ecx, [eax+0x9C]
    c.edx = R32(c.ecx);  // 0031B51B mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x24u), 0x0031B520);  // 0031B51D call [edx+0x24]
    if ((c.eax & 0xFF) == 0) goto loc_0031B534;  // 0031B522 jz 0x0031B534
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x22u)))));  // 0031B524 movsx eax, word ptr [esi+0x22]
    c.ecx = R32(c.esi + 0x4u);  // 0031B528 mov ecx, [esi+0x04]
    c.edx = R32(c.ecx + c.eax * 4);  // 0031B52B mov edx, [ecx+eax*4]
    W16(c.edx + 0xAu, uint16_t(0x23u));  // 0031B52E mov word ptr [edx+0x0A], 0x23
loc_0031B534:
    c.ecx = c.esi;  // 0031B534 mov ecx, esi
    CallAt(c, 0x00314990, 0x0031B53B);  // 0031B536 call 0x00314990
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x22u)))));  // 0031B53B movsx eax, word ptr [esi+0x22]
    if (c.edi != c.eax) {  // 0031B541 jz 0x0031B54A
        c.edx = R32(c.esi);  // 0031B543 mov edx, [esi]
        c.ecx = c.esi;  // 0031B545 mov ecx, esi
        CallAt(c, R32(c.edx + 0x10u), 0x0031B54A);  // 0031B547 call [edx+0x10]
    }
    SetLow16(c.eax, uint32_t(R16(c.esi + 0x22u)));  // 0031B54A mov ax, word ptr [esi+0x22]
    if (int16_t((c.eax & 0xFFFF)) < int16_t(0x1Cu)) goto loc_0031B569;  // 0031B552 jl 0x0031B569
    if (int16_t((c.eax & 0xFFFF)) > int16_t(0x23u)) goto loc_0031B569;  // 0031B558 jnle 0x0031B569
    c.ecx = R32(c.esi + 0x4u);  // 0031B55A mov ecx, [esi+0x04]
    c.eax = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));  // 0031B55D movsx eax, ax
    c.edx = R32(c.ecx + c.eax * 4);  // 0031B560 mov edx, [ecx+eax*4]
    W16(c.edx + 0xAu, uint16_t(0x26u));  // 0031B563 mov word ptr [edx+0x0A], 0x26
loc_0031B569:
    if (uint32_t(R16(c.esi + 0x22u)) == 0x1Bu) {  // 0031B56E jnz 0x0031B57C
        c.eax = R32(c.esi + 0x4u);  // 0031B570 mov eax, [esi+0x04]
        c.ecx = R32(c.eax + 0x6Cu);  // 0031B573 mov ecx, [eax+0x6C]
        W16(c.ecx + 0xAu, uint16_t(0x27u));  // 0031B576 mov word ptr [ecx+0x0A], 0x27
    }
    c.edi = Pop(c);  // 0031B57C pop edi
    c.esi = Pop(c);  // 0031B57D pop esi
    return Ret(c);  // 0031B57E ret
}

// CreateProfileMenu_MoveUp_31B580 (0031B580): as FE_KEYBOARD(0031B580, CreateProfileMenu_MoveUp(ctx.ecx, ctx.eax)) was
void CreateProfileMenu_MoveUp_31B580(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0031B580 push esi
    c.esi = c.ecx;  // 0031B581 mov esi, ecx
    SetLow16(c.eax, uint32_t(R16(c.esi + 0x22u)));  // 0031B583 mov ax, word ptr [esi+0x22]
    ua = (c.eax & 0xFFFF); ub = 0x25u;
    Push(c, c.edi);  // 0031B58B push edi
    c.edi = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));  // 0031B58C movsx edi, ax
    if (ua != ub) goto loc_0031B5B3;  // 0031B58F jnz 0x0031B5B3
    c.eax = R32(c.esi + 0x4u);  // 0031B591 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x90u);  // 0031B594 mov ecx, [eax+0x90]
    c.edx = R32(c.ecx);  // 0031B59A mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x24u), 0x0031B59F);  // 0031B59C call [edx+0x24]
    if ((c.eax & 0xFF) == 0) goto loc_0031B5B3;  // 0031B5A1 jz 0x0031B5B3
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x22u)))));  // 0031B5A3 movsx eax, word ptr [esi+0x22]
    c.ecx = R32(c.esi + 0x4u);  // 0031B5A7 mov ecx, [esi+0x04]
    c.edx = R32(c.ecx + c.eax * 4);  // 0031B5AA mov edx, [ecx+eax*4]
    W16(c.edx + 0x8u, uint16_t(0x13u));  // 0031B5AD mov word ptr [edx+0x08], 0x13
loc_0031B5B3:
    c.ecx = c.esi;  // 0031B5B3 mov ecx, esi
    CallAt(c, 0x00314A00, 0x0031B5BA);  // 0031B5B5 call 0x00314A00
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x22u)))));  // 0031B5BA movsx eax, word ptr [esi+0x22]
    if (c.edi != c.eax) {  // 0031B5C0 jz 0x0031B5C9
        c.edx = R32(c.esi);  // 0031B5C2 mov edx, [esi]
        c.ecx = c.esi;  // 0031B5C4 mov ecx, esi
        CallAt(c, R32(c.edx + 0x10u), 0x0031B5C9);  // 0031B5C6 call [edx+0x10]
    }
    if (uint32_t(R16(c.esi + 0x22u)) == 0x25u) {  // 0031B5CE jnz 0x0031B5DF
        c.eax = R32(c.esi + 0x4u);  // 0031B5D0 mov eax, [esi+0x04]
        c.ecx = R32(c.eax + 0x94u);  // 0031B5D3 mov ecx, [eax+0x94]
        W16(c.ecx + 0x8u, uint16_t(0x24u));  // 0031B5D9 mov word ptr [ecx+0x08], 0x24
    }
    c.edi = Pop(c);  // 0031B5DF pop edi
    c.esi = Pop(c);  // 0031B5E0 pop esi
    return Ret(c);  // 0031B5E1 ret
}

// AutosaveMenu_Construct_330730 (00330730): as MENU_CTOR(00330730, decomp::AutosaveMenu_Construct(self, owner)) was
void AutosaveMenu_Construct_330730(X86Context& c) {
    Push(c, c.ebx);  // 00330730 push ebx
    Push(c, c.esi);  // 00330731 push esi
    Push(c, c.edi);  // 00330732 push edi
    c.ebx = 0u;  // 00330733 xor ebx, ebx
    Push(c, c.ebx);  // 00330735 push ebx
    Push(c, 0x8u);  // 00330736 push 0x08
    Push(c, 0xF0u);  // 00330738 push 0xF0
    Push(c, 0x140u);  // 0033073D push 0x140
    c.esi = c.ecx;  // 00330742 mov esi, ecx
    Push(c, c.eax);  // 00330744 push eax
    c.edi = 0x4u;  // 00330745 mov edi, 0x04
    CallAt(c, 0x00315210, 0x0033074F);  // 0033074A call 0x00315210
    W32(c.esi, 0x82A130u);  // 0033074F mov dword ptr [esi], 0x82A130
    W8(c.esi + 0x33u, uint8_t((c.ebx & 0xFF)));  // 00330755 mov byte ptr [esi+0x33], bl
    W32(c.esi + 0x3Cu, c.ebx);  // 00330758 mov [esi+0x3C], ebx
    W32(c.esi + 0x40u, c.ebx);  // 0033075B mov [esi+0x40], ebx
    W32(c.esi + 0x44u, c.ebx);  // 0033075E mov [esi+0x44], ebx
    W32(c.esi + 0x48u, 0x1u);  // 00330761 mov dword ptr [esi+0x48], 0x01
    W8(c.esi + 0x84u, uint8_t((c.ebx & 0xFF)));  // 00330768 mov byte ptr [esi+0x84], bl
    W8(c.esi + 0x85u, uint8_t((c.ebx & 0xFF)));  // 0033076E mov byte ptr [esi+0x85], bl
    W8(c.esi + 0x50u, uint8_t((c.ebx & 0xFF)));  // 00330774 mov byte ptr [esi+0x50], bl
    W8(c.esi + 0x51u, uint8_t((c.ebx & 0xFF)));  // 00330777 mov byte ptr [esi+0x51], bl
    W8(c.esi + 0x52u, uint8_t((c.ebx & 0xFF)));  // 0033077A mov byte ptr [esi+0x52], bl
    W8(c.esi + 0x37u, uint8_t((c.ebx & 0xFF)));  // 0033077D mov byte ptr [esi+0x37], bl
    W8(c.esi + 0x34u, uint8_t((c.ebx & 0xFF)));  // 00330780 mov byte ptr [esi+0x34], bl
    W8(c.esi + 0x38u, uint8_t((c.ebx & 0xFF)));  // 00330783 mov byte ptr [esi+0x38], bl
    W8(c.esi + 0x39u, uint8_t((c.ebx & 0xFF)));  // 00330786 mov byte ptr [esi+0x39], bl
    c.eax = c.esi + 0x5Cu;  // 00330789 lea eax, [esi+0x5C]
    c.ecx = c.edi;  // 0033078C mov ecx, edi
    // 0033078E mov edi, edi (filler)
loc_00330790:
    W8(c.eax, uint8_t(0x1u));  // 00330790 mov byte ptr [eax], 0x01
    c.eax = c.eax + 0xCu;  // 00330793 add eax, 0x0C
    c.ecx = c.ecx - 1u;  // 00330796 dec ecx
    if (c.ecx != 0) goto loc_00330790;  // 00330797 jnz 0x00330790
    c.edi = Pop(c);  // 00330799 pop edi
    c.eax = c.esi;  // 0033079A mov eax, esi
    c.esi = Pop(c);  // 0033079C pop esi
    c.ebx = Pop(c);  // 0033079D pop ebx
    return Ret(c);  // 0033079E ret
}

// ProfileMenu_Construct_3308F0 (003308F0): as MENU_CTOR(003308F0, decomp::ProfileMenu_Construct(self, owner)) was
void ProfileMenu_Construct_3308F0(X86Context& c) {
    Push(c, c.ebx);  // 003308F0 push ebx
    Push(c, c.esi);  // 003308F1 push esi
    Push(c, c.edi);  // 003308F2 push edi
    c.ebx = 0u;  // 003308F3 xor ebx, ebx
    Push(c, c.ebx);  // 003308F5 push ebx
    Push(c, 0x8u);  // 003308F6 push 0x08
    Push(c, 0xF0u);  // 003308F8 push 0xF0
    Push(c, 0x140u);  // 003308FD push 0x140
    c.esi = c.ecx;  // 00330902 mov esi, ecx
    Push(c, c.eax);  // 00330904 push eax
    c.edi = 0x4u;  // 00330905 mov edi, 0x04
    CallAt(c, 0x00315210, 0x0033090F);  // 0033090A call 0x00315210
    c.xmm[0] = X86Xmm{};  // 0033090F xorps xmm0, xmm0
    W32(c.esi, 0x828ED0u);  // 00330912 mov dword ptr [esi], 0x828ED0
    W8(c.esi + 0x33u, uint8_t(0x5u));  // 00330918 mov byte ptr [esi+0x33], 0x05
    W32(c.esi + 0x3Cu, c.ebx);  // 0033091C mov [esi+0x3C], ebx
    W32(c.esi + 0x40u, c.ebx);  // 0033091F mov [esi+0x40], ebx
    W32(c.esi + 0x44u, c.ebx);  // 00330922 mov [esi+0x44], ebx
    W32(c.esi + 0x48u, c.ebx);  // 00330925 mov [esi+0x48], ebx
    W32(c.esi + 0x4Cu, 0x1u);  // 00330928 mov dword ptr [esi+0x4C], 0x01
    W8(c.esi + 0x95u, uint8_t((c.ebx & 0xFF)));  // 0033092F mov byte ptr [esi+0x95], bl
    W8(c.esi + 0x96u, uint8_t((c.ebx & 0xFF)));  // 00330935 mov byte ptr [esi+0x96], bl
    W8(c.esi + 0x97u, uint8_t((c.ebx & 0xFF)));  // 0033093B mov byte ptr [esi+0x97], bl
    W32(c.esi + 0x98u, c.xmm[0].u[0]);  // 00330941 movss [esi+0x98], xmm0
    W8(c.esi + 0x54u, uint8_t((c.ebx & 0xFF)));  // 00330949 mov byte ptr [esi+0x54], bl
    c.eax = c.esi + 0x6Cu;  // 0033094C lea eax, [esi+0x6C]
    c.ecx = c.edi;  // 0033094F mov ecx, edi
loc_00330951:
    W8(c.eax, uint8_t(0x1u));  // 00330951 mov byte ptr [eax], 0x01
    c.eax = c.eax + 0xCu;  // 00330954 add eax, 0x0C
    c.ecx = c.ecx - 1u;  // 00330957 dec ecx
    if (c.ecx != 0) goto loc_00330951;  // 00330958 jnz 0x00330951
    c.edi = Pop(c);  // 0033095A pop edi
    W32(c.esi + 0x5Cu, c.ebx);  // 0033095B mov [esi+0x5C], ebx
    W8(c.esi + 0x60u, uint8_t((c.ebx & 0xFF)));  // 0033095E mov byte ptr [esi+0x60], bl
    W8(c.esi + 0x34u, uint8_t((c.ebx & 0xFF)));  // 00330961 mov byte ptr [esi+0x34], bl
    W8(c.esi + 0x61u, uint8_t((c.ebx & 0xFF)));  // 00330964 mov byte ptr [esi+0x61], bl
    W8(c.esi + 0x35u, uint8_t((c.ebx & 0xFF)));  // 00330967 mov byte ptr [esi+0x35], bl
    W8(c.esi + 0x94u, uint8_t((c.ebx & 0xFF)));  // 0033096A mov byte ptr [esi+0x94], bl
    W8(c.esi + 0x37u, uint8_t((c.ebx & 0xFF)));  // 00330970 mov byte ptr [esi+0x37], bl
    W8(c.esi + 0x38u, uint8_t((c.ebx & 0xFF)));  // 00330973 mov byte ptr [esi+0x38], bl
    W8(c.esi + 0x39u, uint8_t((c.ebx & 0xFF)));  // 00330976 mov byte ptr [esi+0x39], bl
    c.eax = c.esi;  // 00330979 mov eax, esi
    c.esi = Pop(c);  // 0033097B pop esi
    c.ebx = Pop(c);  // 0033097C pop ebx
    return Ret(c);  // 0033097D ret
}

// CreateProfileMenu_Construct_335570 (00335570): as MENU_CTOR(00335570, decomp::CreateProfileMenu_Construct(self, owner)) was
void CreateProfileMenu_Construct_335570(X86Context& c) {
    Push(c, c.ebx);  // 00335570 push ebx
    Push(c, c.esi);  // 00335571 push esi
    Push(c, c.edi);  // 00335572 push edi
    c.ebx = 0u;  // 00335573 xor ebx, ebx
    Push(c, c.ebx);  // 00335575 push ebx
    c.esi = c.ecx;  // 00335576 mov esi, ecx
    Push(c, c.eax);  // 00335578 push eax
    c.edi = 0x28u;  // 00335579 mov edi, 0x28
    CallAt(c, 0x00331DC0, 0x00335583);  // 0033557E call 0x00331DC0
    W8(c.esi + 0x2Au, uint8_t(uint32_t(R8(c.esi + 0x2Au)) | 0x80u));  // 00335583 or byte ptr [esi+0x2A], 0x80
    c.edi = Pop(c);  // 00335587 pop edi
    W32(c.esi + 0x3Cu, c.ebx);  // 00335588 mov [esi+0x3C], ebx
    W32(c.esi + 0x38u, c.ebx);  // 0033558B mov [esi+0x38], ebx
    W8(c.esi + 0x198u, uint8_t((c.ebx & 0xFF)));  // 0033558E mov byte ptr [esi+0x198], bl
    W8(c.esi + 0x1A8u, uint8_t((c.ebx & 0xFF)));  // 00335594 mov byte ptr [esi+0x1A8], bl
    W32(c.esi + 0x1ACu, c.ebx);  // 0033559A mov [esi+0x1AC], ebx
    W8(c.esi + 0x1B0u, uint8_t((c.ebx & 0xFF)));  // 003355A0 mov byte ptr [esi+0x1B0], bl
    W32(c.esi + 0x194u, c.ebx);  // 003355A6 mov [esi+0x194], ebx
    W8(c.esi + 0x34u, uint8_t((c.ebx & 0xFF)));  // 003355AC mov byte ptr [esi+0x34], bl
    W32(c.esi, 0x82A068u);  // 003355AF mov dword ptr [esi], 0x82A068
    W8(c.esi + 0x33u, uint8_t(0x8u));  // 003355B5 mov byte ptr [esi+0x33], 0x08
    c.eax = c.esi;  // 003355B9 mov eax, esi
    c.esi = Pop(c);  // 003355BB pop esi
    c.ebx = Pop(c);  // 003355BC pop ebx
    return Ret(c);  // 003355BD ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(0031B310) { decomp::exact::CreateProfileMenu_MoveRight_31B310(ctx); }
DECOMP_FUNC(0031B3D0) { decomp::exact::CreateProfileMenu_MoveLeft_31B3D0(ctx); }
DECOMP_FUNC(0031B4B0) { decomp::exact::CreateProfileMenu_MoveDown_31B4B0(ctx); }
DECOMP_FUNC(0031B580) { decomp::exact::CreateProfileMenu_MoveUp_31B580(ctx); }
DECOMP_FUNC(00330730) { decomp::exact::AutosaveMenu_Construct_330730(ctx); }
DECOMP_FUNC(003308F0) { decomp::exact::ProfileMenu_Construct_3308F0(ctx); }
DECOMP_FUNC(00335570) { decomp::exact::CreateProfileMenu_Construct_335570(ctx); }
