// ui/fe_profile: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// Func_003309F0 (003309F0): not in the symbol list
void Func_003309F0(X86Context& c) {
    c.ecx = 0u;  // 003309F0 xor ecx, ecx
    W32(c.eax + 0x2Cu, c.ecx);  // 003309F2 mov [eax+0x2C], ecx
    c.edx = c.edx | 0xFFFFFFFFu;  // 003309F5 or edx, 0xFFFFFFFF
    W32(c.eax + 0xCu, c.ecx);  // 003309F8 mov [eax+0x0C], ecx
    W32(c.eax + 0x10u, c.ecx);  // 003309FB mov [eax+0x10], ecx
    W16(c.eax + 0x26u, uint16_t((c.ecx & 0xFFFF)));  // 003309FE mov word ptr [eax+0x26], cx
    W32(c.eax + 0x14u, c.ecx);  // 00330A02 mov [eax+0x14], ecx
    W32(c.eax + 0x18u, c.ecx);  // 00330A05 mov [eax+0x18], ecx
    W16(c.eax + 0x28u, uint16_t(0x1u));  // 00330A08 mov word ptr [eax+0x28], 0x01
    W16(c.eax + 0x2Au, uint16_t((c.ecx & 0xFFFF)));  // 00330A0E mov word ptr [eax+0x2A], cx
    W32(c.eax + 0x4u, c.ecx);  // 00330A12 mov [eax+0x04], ecx
    W16(c.eax + 0x20u, uint16_t((c.ecx & 0xFFFF)));  // 00330A15 mov word ptr [eax+0x20], cx
    W16(c.eax + 0x22u, uint16_t((c.edx & 0xFFFF)));  // 00330A19 mov word ptr [eax+0x22], dx
    W16(c.eax + 0x24u, uint16_t((c.edx & 0xFFFF)));  // 00330A1D mov word ptr [eax+0x24], dx
    W32(c.eax + 0x8u, c.ecx);  // 00330A21 mov [eax+0x08], ecx
    W8(c.eax + 0x31u, uint8_t(0x1u));  // 00330A24 mov byte ptr [eax+0x31], 0x01
    W8(c.eax + 0x30u, uint8_t((c.ecx & 0xFF)));  // 00330A28 mov byte ptr [eax+0x30], cl
    W32(c.eax, 0x829280u);  // 00330A2B mov dword ptr [eax], 0x829280
    W8(c.eax + 0x33u, uint8_t((c.ecx & 0xFF)));  // 00330A31 mov byte ptr [eax+0x33], cl
    W32(c.eax + 0x34u, c.ecx);  // 00330A34 mov [eax+0x34], ecx
    W32(c.eax + 0x38u, c.ecx);  // 00330A37 mov [eax+0x38], ecx
    return Ret(c);  // 00330A3A ret
}

// Func_00333AB0 (00333AB0): not in the symbol list
void Func_00333AB0(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x95F8FCu);  // 00333AB0 mov eax, [0x0095F8FC]
    c.ecx = R32(c.eax + 0x4u);  // 00333AB5 mov ecx, [eax+0x04]
    c.edx = R32(c.ecx + 0x1Cu);  // 00333AB8 mov edx, [ecx+0x1C]
    SetLow8(c.eax, uint32_t(R8(c.edx + 0x52u)));  // 00333ABB mov al, byte ptr [edx+0x52]
    Push(c, c.esi);  // 00333ABE push esi
    Push(c, c.edi);  // 00333ABF push edi
    Push(c, 0x1u);  // 00333AC0 push 0x01
    Push(c, 0x82DFEBu);  // 00333AC2 push 0x82DFEB
    Push(c, 0x0u);  // 00333AC7 push 0x00
    ua = (c.eax & 0xFF);
    c.eax = R32(0x95F900u);  // 00333ACB mov eax, [0x0095F900]
    Push(c, 0x0u);  // 00333AD0 push 0x00
    Push(c, c.eax);  // 00333AD2 push eax
    if (ua != 0) {  // 00333AD3 jz 0x00333B46
        c.eax = 0x82B050u;  // 00333AD5 mov eax, 0x82B050
        CallAt(c, 0x003319E0, 0x00333ADF);  // 00333ADA call 0x003319E0
        c.eax = R32(0x95F900u);  // 00333ADF mov eax, [0x0095F900]
        c.edx = R32(c.eax + 0xCu);  // 00333AE4 mov edx, [eax+0x0C]
        c.ecx = 0u;  // 00333AE7 xor ecx, ecx
        ua = c.edx;
        c.edx = R32(c.eax + 0x4u);  // 00333AEB mov edx, [eax+0x04]
        SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 00333AEE setnz cl
        Push(c, 0x82B034u);  // 00333AF1 push 0x82B034
        c.esi = R32(c.edx + c.ecx * 4);  // 00333AF6 mov esi, [edx+ecx*4]
        c.eax = R32(c.esi + 0x34u);  // 00333AF9 mov eax, [esi+0x34]
        c.ecx = R32(c.esi + 0x4u);  // 00333AFC mov ecx, [esi+0x04]
        c.ecx = R32(c.ecx + c.eax * 4);  // 00333AFF mov ecx, [ecx+eax*4]
        c.edx = R32(c.ecx);  // 00333B02 mov edx, [ecx]
        CallAt(c, R32(c.edx + 0x30u), 0x00333B07);  // 00333B04 call [edx+0x30]
        c.eax = R32(c.esi + 0x34u);  // 00333B07 mov eax, [esi+0x34]
        W32(c.esi + c.eax * 4 + 0x38u, 0x3125D0u);  // 00333B0A mov dword ptr [esi+eax*4+0x38], 0x3125D0
        c.ecx = R32(c.esi + 0x34u);  // 00333B12 mov ecx, [esi+0x34]
        c.edx = R32(c.esi + 0x4u);  // 00333B15 mov edx, [esi+0x04]
        c.ecx = R32(c.edx + c.ecx * 4);  // 00333B18 mov ecx, [edx+ecx*4]
        c.eax = R32(c.ecx);  // 00333B1B mov eax, [ecx]
        Push(c, 0x0u);  // 00333B1D push 0x00
        CallAt(c, R32(c.eax + 0x20u), 0x00333B22);  // 00333B1F call [eax+0x20]
        W32(c.esi + 0x34u, R32(c.esi + 0x34u) + 1u);  // 00333B22 inc [esi+0x34]
        c.eax = R32(0x95F900u);  // 00333B25 mov eax, [0x0095F900]
        c.edx = R32(c.eax + 0xCu);  // 00333B2A mov edx, [eax+0x0C]
        c.ecx = 0u;  // 00333B2D xor ecx, ecx
        ua = c.edx;
        c.edx = R32(c.eax + 0x4u);  // 00333B31 mov edx, [eax+0x04]
        SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 00333B34 setnz cl
        SetLow8(c.eax, 0x1u);  // 00333B37 mov al, 0x01
        c.edi = R32(c.edx + c.ecx * 4);  // 00333B39 mov edi, [edx+ecx*4]
        CallAt(c, 0x0031F4B0, 0x00333B41);  // 00333B3C call 0x0031F4B0
        c.edi = Pop(c);  // 00333B41 pop edi
        SetLow8(c.eax, 0u);  // 00333B42 xor al, al
        c.esi = Pop(c);  // 00333B44 pop esi
        return Ret(c);  // 00333B45 ret
    }
    c.eax = 0x82B01Cu;  // 00333B46 mov eax, 0x82B01C
    CallAt(c, 0x003319E0, 0x00333B50);  // 00333B4B call 0x003319E0
    c.eax = R32(0x95F900u);  // 00333B50 mov eax, [0x0095F900]
    c.esi = R32(c.eax + 0xCu);  // 00333B55 mov esi, [eax+0x0C]
    c.edx = R32(c.eax + 0x4u);  // 00333B58 mov edx, [eax+0x04]
    c.ecx = 0u;  // 00333B5B xor ecx, ecx
    SetLow8(c.ecx, (c.esi != 0) ? 1u : 0u);  // 00333B5F setnz cl
    SetLow8(c.eax, 0x1u);  // 00333B62 mov al, 0x01
    c.edi = R32(c.edx + c.ecx * 4);  // 00333B64 mov edi, [edx+ecx*4]
    CallAt(c, 0x0031F4B0, 0x00333B6C);  // 00333B67 call 0x0031F4B0
    c.eax = R32(0x95F900u);  // 00333B6C mov eax, [0x0095F900]
    Push(c, 0x1u);  // 00333B71 push 0x01
    Push(c, 0x82DFEBu);  // 00333B73 push 0x82DFEB
    Push(c, 0x0u);  // 00333B78 push 0x00
    Push(c, 0x0u);  // 00333B7A push 0x00
    Push(c, c.eax);  // 00333B7C push eax
    c.eax = 0x82B01Cu;  // 00333B7D mov eax, 0x82B01C
    CallAt(c, 0x003319E0, 0x00333B87);  // 00333B82 call 0x003319E0
    c.eax = R32(0x95F900u);  // 00333B87 mov eax, [0x0095F900]
    c.edx = R32(c.eax + 0xCu);  // 00333B8C mov edx, [eax+0x0C]
    c.ecx = 0u;  // 00333B8F xor ecx, ecx
    ua = c.edx;
    c.edx = R32(c.eax + 0x4u);  // 00333B93 mov edx, [eax+0x04]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 00333B96 setnz cl
    SetLow8(c.eax, 0x1u);  // 00333B99 mov al, 0x01
    c.edi = R32(c.edx + c.ecx * 4);  // 00333B9B mov edi, [edx+ecx*4]
    CallAt(c, 0x0031F4B0, 0x00333BA3);  // 00333B9E call 0x0031F4B0
    CallAt(c, 0x000D13F0, 0x00333BA8);  // 00333BA3 call 0x000D13F0
    c.edi = Pop(c);  // 00333BA8 pop edi
    SetLow8(c.eax, 0u);  // 00333BA9 xor al, al
    c.esi = Pop(c);  // 00333BAB pop esi
    return Ret(c);  // 00333BAC ret
}

// Func_00333D90 (00333D90): not in the symbol list
void Func_00333D90(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x95F900u);  // 00333D90 mov eax, [0x0095F900]
    Push(c, c.esi);  // 00333D95 push esi
    Push(c, c.edi);  // 00333D96 push edi
    Push(c, 0x1u);  // 00333D97 push 0x01
    Push(c, 0x82DFEBu);  // 00333D99 push 0x82DFEB
    Push(c, 0x0u);  // 00333D9E push 0x00
    Push(c, 0x0u);  // 00333DA0 push 0x00
    Push(c, c.eax);  // 00333DA2 push eax
    c.eax = 0x82B0C0u;  // 00333DA3 mov eax, 0x82B0C0
    CallAt(c, 0x003319E0, 0x00333DAD);  // 00333DA8 call 0x003319E0
    c.eax = R32(0x95F900u);  // 00333DAD mov eax, [0x0095F900]
    c.edx = R32(c.eax + 0xCu);  // 00333DB2 mov edx, [eax+0x0C]
    c.ecx = 0u;  // 00333DB5 xor ecx, ecx
    ua = c.edx;
    c.edx = R32(c.eax + 0x4u);  // 00333DB9 mov edx, [eax+0x04]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 00333DBC setnz cl
    Push(c, 0x82B0F4u);  // 00333DBF push 0x82B0F4
    c.esi = R32(c.edx + c.ecx * 4);  // 00333DC4 mov esi, [edx+ecx*4]
    c.eax = R32(c.esi + 0x34u);  // 00333DC7 mov eax, [esi+0x34]
    c.ecx = R32(c.esi + 0x4u);  // 00333DCA mov ecx, [esi+0x04]
    c.ecx = R32(c.ecx + c.eax * 4);  // 00333DCD mov ecx, [ecx+eax*4]
    c.edx = R32(c.ecx);  // 00333DD0 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x30u), 0x00333DD5);  // 00333DD2 call [edx+0x30]
    c.eax = R32(c.esi + 0x34u);  // 00333DD5 mov eax, [esi+0x34]
    W32(c.esi + c.eax * 4 + 0x38u, 0x3125D0u);  // 00333DD8 mov dword ptr [esi+eax*4+0x38], 0x3125D0
    c.ecx = R32(c.esi + 0x34u);  // 00333DE0 mov ecx, [esi+0x34]
    c.edx = R32(c.esi + 0x4u);  // 00333DE3 mov edx, [esi+0x04]
    c.ecx = R32(c.edx + c.ecx * 4);  // 00333DE6 mov ecx, [edx+ecx*4]
    c.eax = R32(c.ecx);  // 00333DE9 mov eax, [ecx]
    Push(c, 0x0u);  // 00333DEB push 0x00
    CallAt(c, R32(c.eax + 0x20u), 0x00333DF0);  // 00333DED call [eax+0x20]
    W32(c.esi + 0x34u, R32(c.esi + 0x34u) + 1u);  // 00333DF0 inc [esi+0x34]
    c.eax = R32(0x95F900u);  // 00333DF3 mov eax, [0x0095F900]
    c.edx = R32(c.eax + 0xCu);  // 00333DF8 mov edx, [eax+0x0C]
    c.ecx = 0u;  // 00333DFB xor ecx, ecx
    ua = c.edx;
    c.edx = R32(c.eax + 0x4u);  // 00333DFF mov edx, [eax+0x04]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 00333E02 setnz cl
    SetLow8(c.eax, 0x1u);  // 00333E05 mov al, 0x01
    c.edi = R32(c.edx + c.ecx * 4);  // 00333E07 mov edi, [edx+ecx*4]
    CallAt(c, 0x0031F4B0, 0x00333E0F);  // 00333E0A call 0x0031F4B0
    c.edi = Pop(c);  // 00333E0F pop edi
    c.esi = Pop(c);  // 00333E10 pop esi
    return Ret(c);  // 00333E11 ret
}

// Func_00333F90 (00333F90): not in the symbol list
void Func_00333F90(X86Context& c) {
    c.eax = 0u;  // 00333F90 xor eax, eax
    Push(c, c.esi);  // 00333F92 push esi
    c.esi = c.ecx;  // 00333F93 mov esi, ecx
    W8(c.esi + 0x35u, uint8_t((c.eax & 0xFF)));  // 00333F95 mov byte ptr [esi+0x35], al
    W8(c.esi + 0x51u, uint8_t((c.eax & 0xFF)));  // 00333F98 mov byte ptr [esi+0x51], al
    W8(c.esi + 0x39u, uint8_t((c.eax & 0xFF)));  // 00333F9B mov byte ptr [esi+0x39], al
    W32(c.esi + 0x44u, c.eax);  // 00333F9E mov [esi+0x44], eax
    CallAt(c, 0x00314B20, 0x00333FA6);  // 00333FA1 call 0x00314B20
    c.ecx = R32(0x8DCE40u);  // 00333FA6 mov ecx, [0x008DCE40]
    c.eax = R32(c.esi);  // 00333FAC mov eax, [esi]
    Push(c, 0x1u);  // 00333FAE push 0x01
    Push(c, c.ecx);  // 00333FB0 push ecx
    c.ecx = c.esi;  // 00333FB1 mov ecx, esi
    CallAt(c, R32(c.eax + 0x88u), 0x00333FB9);  // 00333FB3 call [eax+0x88]
    CallAt(c, 0x00333EE0, 0x00333FBE);  // 00333FB9 call 0x00333EE0
    CallAt(c, 0x0030CCB0, 0x00333FC3);  // 00333FBE call 0x0030CCB0
    c.ecx = R32(c.esi + 0x40u);  // 00333FC3 mov ecx, [esi+0x40]
    c.edx = R32(c.ecx);  // 00333FC6 mov edx, [ecx]
    Push(c, 0x82AC68u);  // 00333FC8 push 0x82AC68
    CallAt(c, R32(c.edx + 0x6Cu), 0x00333FD0);  // 00333FCD call [edx+0x6C]
    c.esi = Pop(c);  // 00333FD0 pop esi
    return Ret(c);  // 00333FD1 ret
}

// Func_00333FE0 (00333FE0): not in the symbol list
void Func_00333FE0(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(c.esi + 0x4u);  // 00333FE0 mov ecx, [esi+0x04]
    SetLow8(c.eax, (c.edi != 0) ? 1u : 0u);  // 00333FE5 setnz al
    W8(c.esi + 0x5Cu, uint8_t((c.eax & 0xFF)));  // 00333FE8 mov byte ptr [esi+0x5C], al
    c.ecx = R32(c.ecx);  // 00333FEB mov ecx, [ecx]
    c.edx = R32(c.ecx);  // 00333FED mov edx, [ecx]
    Push(c, 0x82DFEBu);  // 00333FEF push 0x82DFEB
    CallAt(c, R32(c.edx + 0x34u), 0x00333FF7);  // 00333FF4 call [edx+0x34]
    ua = c.edi;
    W8(c.esi + 0x54u, uint8_t(0x1u));  // 00333FF9 mov byte ptr [esi+0x54], 0x01
    if (ua != 0) {  // 00333FFD jz 0x00334063
        Push(c, 0x1u);  // 00333FFF push 0x01
        Push(c, 0x82E098u);  // 00334001 push 0x82E098
        Push(c, 0x82CA00u);  // 00334006 push 0x82CA00
        W32(0x8D9D48u, 0x1u);  // 0033400B mov dword ptr [0x008D9D48], 0x01
        W8(c.esi + 0x54u, uint8_t(0x0u));  // 00334015 mov byte ptr [esi+0x54], 0x00
        CallAt(c, 0x0029C030, 0x0033401E);  // 00334019 call 0x0029C030
        c.eax = 0x82BC74u;  // 0033401E mov eax, 0x82BC74
        CallAt(c, 0x002AABB0, 0x00334028);  // 00334023 call 0x002AABB0
        Push(c, 0x1u);  // 00334028 push 0x01
        Push(c, 0x82E098u);  // 0033402A push 0x82E098
        Push(c, 0x82BC68u);  // 0033402F push 0x82BC68
        CallAt(c, 0x0029C030, 0x00334039);  // 00334034 call 0x0029C030
        c.eax = R32(0x95F4C4u);  // 00334039 mov eax, [0x0095F4C4]
        c.esp = c.esp + 0x18u;  // 0033403E add esp, 0x18
        W8(0x95F919u, uint8_t(0x0u));  // 00334041 mov byte ptr [0x0095F919], 0x00
        CallAt(c, 0x002C8D30, 0x0033404D);  // 00334048 call 0x002C8D30
        c.eax = R32(0x95F4C4u);  // 0033404D mov eax, [0x0095F4C4]
        CallAt(c, 0x002B6BA0, 0x00334057);  // 00334052 call 0x002B6BA0
        W32(0x92BDF4u, R32(0x92BDF4u) & 0xFFFFFFFDu);  // 00334057 and dword ptr [0x0092BDF4], 0xFFFFFFFD
        return Jump(c, 0x002D57C0);  // 0033405E jmp 0x002D57C0
    }
    return Ret(c);  // 00334063 ret
}

// Func_00334AD0 (00334AD0): not in the symbol list
void Func_00334AD0(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x95F900u);  // 00334AD0 mov eax, [0x0095F900]
    Push(c, c.edi);  // 00334AD5 push edi
    Push(c, 0x1u);  // 00334AD6 push 0x01
    Push(c, 0x82DFEBu);  // 00334AD8 push 0x82DFEB
    Push(c, 0x0u);  // 00334ADD push 0x00
    Push(c, 0x0u);  // 00334ADF push 0x00
    Push(c, c.eax);  // 00334AE1 push eax
    c.eax = 0x82B01Cu;  // 00334AE2 mov eax, 0x82B01C
    CallAt(c, 0x003319E0, 0x00334AEC);  // 00334AE7 call 0x003319E0
    c.eax = R32(0x95F900u);  // 00334AEC mov eax, [0x0095F900]
    c.edx = R32(c.eax + 0xCu);  // 00334AF1 mov edx, [eax+0x0C]
    c.ecx = 0u;  // 00334AF4 xor ecx, ecx
    ua = c.edx;
    c.edx = R32(c.eax + 0x4u);  // 00334AF8 mov edx, [eax+0x04]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 00334AFB setnz cl
    SetLow8(c.eax, 0x1u);  // 00334AFE mov al, 0x01
    c.edi = R32(c.edx + c.ecx * 4);  // 00334B00 mov edi, [edx+ecx*4]
    CallAt(c, 0x0031F4B0, 0x00334B08);  // 00334B03 call 0x0031F4B0
    c.edi = Pop(c);  // 00334B08 pop edi
    return Jump(c, 0x000D13F0);  // 00334B09 jmp 0x000D13F0
}

// Func_00335080 (00335080): not in the symbol list
void Func_00335080(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x95F8F8u);  // 00335080 mov eax, [0x0095F8F8]
    c.ecx = R32(c.eax + 0x4u);  // 00335085 mov ecx, [eax+0x04]
    c.edx = R32(c.ecx + 0x3Cu);  // 00335088 mov edx, [ecx+0x3C]
    SetLow8(c.eax, uint32_t(R8(c.edx + 0x61u)));  // 0033508B mov al, byte ptr [edx+0x61]
    Push(c, c.esi);  // 0033508E push esi
    Push(c, c.edi);  // 0033508F push edi
    Push(c, 0x1u);  // 00335090 push 0x01
    Push(c, 0x82DFEBu);  // 00335092 push 0x82DFEB
    Push(c, 0x0u);  // 00335097 push 0x00
    ua = (c.eax & 0xFF);
    c.eax = R32(0x95F900u);  // 0033509B mov eax, [0x0095F900]
    Push(c, 0x0u);  // 003350A0 push 0x00
    Push(c, c.eax);  // 003350A2 push eax
    if (ua != 0) {  // 003350A3 jz 0x00335116
        c.eax = 0x82B050u;  // 003350A5 mov eax, 0x82B050
        CallAt(c, 0x003319E0, 0x003350AF);  // 003350AA call 0x003319E0
        c.eax = R32(0x95F900u);  // 003350AF mov eax, [0x0095F900]
        c.edx = R32(c.eax + 0xCu);  // 003350B4 mov edx, [eax+0x0C]
        c.ecx = 0u;  // 003350B7 xor ecx, ecx
        ua = c.edx;
        c.edx = R32(c.eax + 0x4u);  // 003350BB mov edx, [eax+0x04]
        SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 003350BE setnz cl
        Push(c, 0x82B034u);  // 003350C1 push 0x82B034
        c.esi = R32(c.edx + c.ecx * 4);  // 003350C6 mov esi, [edx+ecx*4]
        c.eax = R32(c.esi + 0x34u);  // 003350C9 mov eax, [esi+0x34]
        c.ecx = R32(c.esi + 0x4u);  // 003350CC mov ecx, [esi+0x04]
        c.ecx = R32(c.ecx + c.eax * 4);  // 003350CF mov ecx, [ecx+eax*4]
        c.edx = R32(c.ecx);  // 003350D2 mov edx, [ecx]
        CallAt(c, R32(c.edx + 0x30u), 0x003350D7);  // 003350D4 call [edx+0x30]
        c.eax = R32(c.esi + 0x34u);  // 003350D7 mov eax, [esi+0x34]
        W32(c.esi + c.eax * 4 + 0x38u, 0x31B250u);  // 003350DA mov dword ptr [esi+eax*4+0x38], 0x31B250
        c.ecx = R32(c.esi + 0x34u);  // 003350E2 mov ecx, [esi+0x34]
        c.edx = R32(c.esi + 0x4u);  // 003350E5 mov edx, [esi+0x04]
        c.ecx = R32(c.edx + c.ecx * 4);  // 003350E8 mov ecx, [edx+ecx*4]
        c.eax = R32(c.ecx);  // 003350EB mov eax, [ecx]
        Push(c, 0x0u);  // 003350ED push 0x00
        CallAt(c, R32(c.eax + 0x20u), 0x003350F2);  // 003350EF call [eax+0x20]
        W32(c.esi + 0x34u, R32(c.esi + 0x34u) + 1u);  // 003350F2 inc [esi+0x34]
        c.eax = R32(0x95F900u);  // 003350F5 mov eax, [0x0095F900]
        c.edx = R32(c.eax + 0xCu);  // 003350FA mov edx, [eax+0x0C]
        c.ecx = 0u;  // 003350FD xor ecx, ecx
        ua = c.edx;
        c.edx = R32(c.eax + 0x4u);  // 00335101 mov edx, [eax+0x04]
        SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 00335104 setnz cl
        SetLow8(c.eax, 0x1u);  // 00335107 mov al, 0x01
        c.edi = R32(c.edx + c.ecx * 4);  // 00335109 mov edi, [edx+ecx*4]
        CallAt(c, 0x0031F4B0, 0x00335111);  // 0033510C call 0x0031F4B0
        c.edi = Pop(c);  // 00335111 pop edi
        SetLow8(c.eax, 0u);  // 00335112 xor al, al
        c.esi = Pop(c);  // 00335114 pop esi
        return Ret(c);  // 00335115 ret
    }
    c.eax = 0x82B01Cu;  // 00335116 mov eax, 0x82B01C
    CallAt(c, 0x003319E0, 0x00335120);  // 0033511B call 0x003319E0
    c.eax = R32(0x95F900u);  // 00335120 mov eax, [0x0095F900]
    c.esi = R32(c.eax + 0xCu);  // 00335125 mov esi, [eax+0x0C]
    c.edx = R32(c.eax + 0x4u);  // 00335128 mov edx, [eax+0x04]
    c.ecx = 0u;  // 0033512B xor ecx, ecx
    SetLow8(c.ecx, (c.esi != 0) ? 1u : 0u);  // 0033512F setnz cl
    SetLow8(c.eax, 0x1u);  // 00335132 mov al, 0x01
    c.edi = R32(c.edx + c.ecx * 4);  // 00335134 mov edi, [edx+ecx*4]
    CallAt(c, 0x0031F4B0, 0x0033513C);  // 00335137 call 0x0031F4B0
    c.eax = R32(0x95F900u);  // 0033513C mov eax, [0x0095F900]
    Push(c, 0x1u);  // 00335141 push 0x01
    Push(c, 0x82DFEBu);  // 00335143 push 0x82DFEB
    Push(c, 0x0u);  // 00335148 push 0x00
    Push(c, 0x0u);  // 0033514A push 0x00
    Push(c, c.eax);  // 0033514C push eax
    c.eax = 0x82B01Cu;  // 0033514D mov eax, 0x82B01C
    CallAt(c, 0x003319E0, 0x00335157);  // 00335152 call 0x003319E0
    c.eax = R32(0x95F900u);  // 00335157 mov eax, [0x0095F900]
    c.edx = R32(c.eax + 0xCu);  // 0033515C mov edx, [eax+0x0C]
    c.ecx = 0u;  // 0033515F xor ecx, ecx
    ua = c.edx;
    c.edx = R32(c.eax + 0x4u);  // 00335163 mov edx, [eax+0x04]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 00335166 setnz cl
    SetLow8(c.eax, 0x1u);  // 00335169 mov al, 0x01
    c.edi = R32(c.edx + c.ecx * 4);  // 0033516B mov edi, [edx+ecx*4]
    CallAt(c, 0x0031F4B0, 0x00335173);  // 0033516E call 0x0031F4B0
    CallAt(c, 0x000D13F0, 0x00335178);  // 00335173 call 0x000D13F0
    c.edi = Pop(c);  // 00335178 pop edi
    SetLow8(c.eax, 0u);  // 00335179 xor al, al
    c.esi = Pop(c);  // 0033517B pop esi
    return Ret(c);  // 0033517C ret
}

// Func_00335360 (00335360): not in the symbol list
void Func_00335360(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 00335360 push esi
    Push(c, c.edi);  // 00335361 push edi
    Push(c, 0x1u);  // 00335362 push 0x01
    Push(c, 0x82DFEBu);  // 00335364 push 0x82DFEB
    Push(c, 0x0u);  // 00335369 push 0x00
    c.esi = c.eax;  // 0033536B mov esi, eax
    c.eax = R32(0x95F900u);  // 0033536D mov eax, [0x0095F900]
    Push(c, 0x0u);  // 00335372 push 0x00
    Push(c, c.eax);  // 00335374 push eax
    c.eax = 0x82B0C0u;  // 00335375 mov eax, 0x82B0C0
    CallAt(c, 0x003319E0, 0x0033537F);  // 0033537A call 0x003319E0
    c.eax = R32(c.esi + 0x48u);  // 0033537F mov eax, [esi+0x48]
    if (c.eax != 0) goto loc_003353A2;  // 00335384 jnz 0x003353A2
    if (R32(c.esi + 0x4Cu) != 0x1u) goto loc_003353A2;  // 0033538A jnz 0x003353A2
    c.eax = R32(0x95F900u);  // 0033538C mov eax, [0x0095F900]
    Push(c, 0x325870u);  // 00335391 push 0x325870
    Push(c, 0x82B0B0u);  // 00335396 push 0x82B0B0
    CallAt(c, 0x00012320, 0x003353A0);  // 0033539B call 0x00012320
    goto loc_003353E8;  // 003353A0 jmp 0x003353E8
loc_003353A2:
    c.eax = R32(0x95F900u);  // 003353A2 mov eax, [0x0095F900]
    c.edx = R32(c.eax + 0xCu);  // 003353A7 mov edx, [eax+0x0C]
    c.ecx = 0u;  // 003353AA xor ecx, ecx
    ua = c.edx;
    c.edx = R32(c.eax + 0x4u);  // 003353AE mov edx, [eax+0x04]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 003353B1 setnz cl
    Push(c, 0x82B0F4u);  // 003353B4 push 0x82B0F4
    c.esi = R32(c.edx + c.ecx * 4);  // 003353B9 mov esi, [edx+ecx*4]
    c.eax = R32(c.esi + 0x34u);  // 003353BC mov eax, [esi+0x34]
    c.ecx = R32(c.esi + 0x4u);  // 003353BF mov ecx, [esi+0x04]
    c.ecx = R32(c.ecx + c.eax * 4);  // 003353C2 mov ecx, [ecx+eax*4]
    c.edx = R32(c.ecx);  // 003353C5 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x30u), 0x003353CA);  // 003353C7 call [edx+0x30]
    c.eax = R32(c.esi + 0x34u);  // 003353CA mov eax, [esi+0x34]
    W32(c.esi + c.eax * 4 + 0x38u, 0x31B250u);  // 003353CD mov dword ptr [esi+eax*4+0x38], 0x31B250
    c.ecx = R32(c.esi + 0x34u);  // 003353D5 mov ecx, [esi+0x34]
    c.edx = R32(c.esi + 0x4u);  // 003353D8 mov edx, [esi+0x04]
    c.ecx = R32(c.edx + c.ecx * 4);  // 003353DB mov ecx, [edx+ecx*4]
    c.eax = R32(c.ecx);  // 003353DE mov eax, [ecx]
    Push(c, 0x0u);  // 003353E0 push 0x00
    CallAt(c, R32(c.eax + 0x20u), 0x003353E5);  // 003353E2 call [eax+0x20]
    W32(c.esi + 0x34u, R32(c.esi + 0x34u) + 1u);  // 003353E5 inc [esi+0x34]
loc_003353E8:
    c.eax = R32(0x95F900u);  // 003353E8 mov eax, [0x0095F900]
    c.edx = R32(c.eax + 0xCu);  // 003353ED mov edx, [eax+0x0C]
    c.ecx = 0u;  // 003353F0 xor ecx, ecx
    ua = c.edx;
    c.edx = R32(c.eax + 0x4u);  // 003353F4 mov edx, [eax+0x04]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 003353F7 setnz cl
    SetLow8(c.eax, 0x1u);  // 003353FA mov al, 0x01
    c.edi = R32(c.edx + c.ecx * 4);  // 003353FC mov edi, [edx+ecx*4]
    CallAt(c, 0x0031F4B0, 0x00335404);  // 003353FF call 0x0031F4B0
    c.edi = Pop(c);  // 00335404 pop edi
    c.esi = Pop(c);  // 00335405 pop esi
    return Ret(c);  // 00335406 ret
}

// Func_003355C0 (003355C0): not in the symbol list
void Func_003355C0(X86Context& c) {
    uint32_t ua = 0;
    SetLow8(c.eax, uint32_t(R8(0x95F91Eu)));  // 003355C0 mov al, byte ptr [0x0095F91E]
    ua = (c.eax & 0xFF);
    Push(c, c.edi);  // 003355C7 push edi
    c.edi = c.ecx;  // 003355C8 mov edi, ecx
    if (ua == 0) {  // 003355CA jnz 0x003355E0
        c.eax = R32(c.esp + 0x8u);  // 003355CC mov eax, [esp+0x08]
        Push(c, c.eax);  // 003355D0 push eax
        CallAt(c, 0x00314BA0, 0x003355D6);  // 003355D1 call 0x00314BA0
        c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.edi + 0x22u)))));  // 003355D6 movsx ecx, word ptr [edi+0x22]
        Push(c, c.ecx);  // 003355DA push ecx
        CallAt(c, 0x00325D60, 0x003355E0);  // 003355DB call 0x00325D60
    }
    c.edx = uint32_t(int32_t(int16_t(uint32_t(R16(c.edi + 0x22u)))));  // 003355E0 movsx edx, word ptr [edi+0x22]
    if (R32(c.edi + 0x50u) != c.edx) {  // 003355E7 jz 0x003355F7
        c.eax = R32(c.edi);  // 003355E9 mov eax, [edi]
        c.ecx = c.edi;  // 003355EB mov ecx, edi
        CallAt(c, R32(c.eax + 0x10u), 0x003355F0);  // 003355ED call [eax+0x10]
        c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.edi + 0x22u)))));  // 003355F0 movsx ecx, word ptr [edi+0x22]
        W32(c.edi + 0x50u, c.ecx);  // 003355F4 mov [edi+0x50], ecx
    }
    CallAt(c, 0x00331FB0, 0x003355FC);  // 003355F7 call 0x00331FB0
    c.edi = Pop(c);  // 003355FC pop edi
    return Ret(c, 0x4);  // 003355FD ret 0x04
}

// Func_00335600 (00335600): not in the symbol list
void Func_00335600(X86Context& c) {
    Push(c, c.esi);  // 00335600 push esi
    Push(c, c.edi);  // 00335601 push edi
    Push(c, 0x0u);  // 00335602 push 0x00
    c.esi = c.ecx;  // 00335604 mov esi, ecx
    Push(c, c.eax);  // 00335606 push eax
    c.edi = 0x3u;  // 00335607 mov edi, 0x03
    CallAt(c, 0x00331DC0, 0x00335611);  // 0033560C call 0x00331DC0
    c.edi = Pop(c);  // 00335611 pop edi
    W32(c.esi, 0x828C50u);  // 00335612 mov dword ptr [esi], 0x828C50
    W8(c.esi + 0x33u, uint8_t(0x0u));  // 00335618 mov byte ptr [esi+0x33], 0x00
    W32(c.esi + 0x34u, 0x0u);  // 0033561C mov dword ptr [esi+0x34], 0x00
    W32(c.esi + 0x38u, 0x0u);  // 00335623 mov dword ptr [esi+0x38], 0x00
    W32(c.esi + 0x48u, 0xFFFFFFFFu);  // 0033562A mov dword ptr [esi+0x48], 0xFFFFFFFF
    W32(c.esi + 0x50u, 0x1u);  // 00335631 mov dword ptr [esi+0x50], 0x01
    c.eax = c.esi;  // 00335638 mov eax, esi
    c.esi = Pop(c);  // 0033563A pop esi
    return Ret(c);  // 0033563B ret
}

// Func_00338000 (00338000): not in the symbol list
void Func_00338000(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x38u)));  // 00338000 mov al, byte ptr [ecx+0x38]
    if ((c.eax & 0xFF) != 0) goto loc_0033802F;  // 00338005 jnz 0x0033802F
    c.eax = R32(c.ecx + 0x44u);  // 00338007 mov eax, [ecx+0x44]
    if (c.eax == 0x1u) goto loc_0033802F;  // 0033800D jz 0x0033802F
    if (c.eax != 0x2u) goto loc_0033801E;  // 00338012 jnz 0x0033801E
    Push(c, c.esi);  // 00338014 push esi
    c.esi = c.ecx;  // 00338015 mov esi, ecx
    CallAt(c, 0x00333EE0, 0x0033801C);  // 00338017 call 0x00333EE0
    c.esi = Pop(c);  // 0033801C pop esi
loc_0033801D:
    return Ret(c);  // 0033801D ret
loc_0033801E:
    c.eax = R32(c.ecx + 0x48u);  // 0033801E mov eax, [ecx+0x48]
    if (c.eax != 0) {  // 00338023 jz 0x0033802A
        if (c.eax != 0x2u) goto loc_0033801D;  // 00338028 jnz 0x0033801D
    }
    c.eax = R32(c.ecx);  // 0033802A mov eax, [ecx]
    return Jump(c, R32(c.eax + 0x40u));  // 0033802C jmp [eax+0x40]
loc_0033802F:
    c.edx = R32(c.ecx);  // 0033802F mov edx, [ecx]
    return Jump(c, R32(c.edx + 0x40u));  // 00338031 jmp [edx+0x40]
}

// Func_00338330 (00338330): not in the symbol list
void Func_00338330(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x200u;  // 00338330 sub esp, 0x200
    Push(c, c.esi);  // 00338336 push esi
    Push(c, c.edi);  // 00338337 push edi
    Push(c, 0x400u);  // 00338338 push 0x400
    CallAt(c, 0x000D1E10, 0x00338342);  // 0033833D call 0x000D1E10
    c.esi = c.eax;  // 00338342 mov esi, eax
    c.esi = c.esi << 2u;  // 00338344 shl esi, 0x02
    CallAt(c, 0x000D1EC0, 0x0033834C);  // 00338347 call 0x000D1EC0
    c.esi = c.esi + c.eax * 2;  // 0033834C lea esi, [esi+eax*2]
    CallAt(c, 0x000D1EC0, 0x00338354);  // 0033834F call 0x000D1EC0
    c.ecx = c.eax;  // 00338354 mov ecx, eax
    c.eax = c.esi + c.ecx * 4;  // 00338356 lea eax, [esi+ecx*4]
    c.eax = c.eax + c.ecx;  // 00338359 add eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0033835B cdq
    Push(c, c.edx);  // 0033835C push edx
    Push(c, c.eax);  // 0033835D push eax
    CallAt(c, 0x000D1610, 0x00338363);  // 0033835E call 0x000D1610
    c.ecx = R32(0x95F8F8u);  // 00338363 mov ecx, [0x0095F8F8]
    c.esp = c.esp + 0xCu;  // 00338369 add esp, 0x0C
    if (c.ecx != 0) {  // 0033836E jz 0x00338378
        c.ecx = R32(c.ecx + 0x4u);  // 00338370 mov ecx, [ecx+0x04]
        c.ecx = R32(c.ecx + 0x40u);  // 00338373 mov ecx, [ecx+0x40]
        goto loc_00338384;  // 00338376 jmp 0x00338384
    }
    c.edx = R32(0x95F8FCu);  // 00338378 mov edx, [0x0095F8FC]
    c.ecx = R32(c.edx + 0x4u);  // 0033837E mov ecx, [edx+0x04]
    c.ecx = R32(c.ecx + 0x1Cu);  // 00338381 mov ecx, [ecx+0x1C]
loc_00338384:
    c.edx = c.esp + 0x8u;  // 00338384 lea edx, [esp+0x08]
    W32(c.ecx + 0x38u, c.eax);  // 00338388 mov [ecx+0x38], eax
    c.eax = R32(0x95F480u);  // 0033838B mov eax, [0x0095F480]
    Push(c, c.edx);  // 00338390 push edx
    Push(c, c.eax);  // 00338391 push eax
    CallAt(c, 0x0032D130, 0x00338397);  // 00338392 call 0x0032D130
    c.ecx = R32(0x95F900u);  // 00338397 mov ecx, [0x0095F900]
    Push(c, 0x1u);  // 0033839D push 0x01
    Push(c, 0x82DFEBu);  // 0033839F push 0x82DFEB
    Push(c, 0x0u);  // 003383A4 push 0x00
    Push(c, 0x0u);  // 003383A6 push 0x00
    Push(c, c.ecx);  // 003383A8 push ecx
    c.eax = c.esp + 0x1Cu;  // 003383A9 lea eax, [esp+0x1C]
    CallAt(c, 0x003319E0, 0x003383B2);  // 003383AD call 0x003319E0
    c.eax = R32(0x95F900u);  // 003383B2 mov eax, [0x0095F900]
    c.esi = R32(c.eax + 0xCu);  // 003383B7 mov esi, [eax+0x0C]
    c.eax = R32(c.eax + 0x4u);  // 003383BA mov eax, [eax+0x04]
    c.edx = 0u;  // 003383BD xor edx, edx
    SetLow8(c.edx, (c.esi != 0) ? 1u : 0u);  // 003383C1 setnz dl
    Push(c, 0x82B0F4u);  // 003383C4 push 0x82B0F4
    c.esi = R32(c.eax + c.edx * 4);  // 003383C9 mov esi, [eax+edx*4]
    c.ecx = R32(c.esi + 0x34u);  // 003383CC mov ecx, [esi+0x34]
    c.edx = R32(c.esi + 0x4u);  // 003383CF mov edx, [esi+0x04]
    c.ecx = R32(c.edx + c.ecx * 4);  // 003383D2 mov ecx, [edx+ecx*4]
    c.eax = R32(c.ecx);  // 003383D5 mov eax, [ecx]
    CallAt(c, R32(c.eax + 0x30u), 0x003383DA);  // 003383D7 call [eax+0x30]
    c.ecx = R32(c.esi + 0x34u);  // 003383DA mov ecx, [esi+0x34]
    W32(c.esi + c.ecx * 4 + 0x38u, 0x334410u);  // 003383DD mov dword ptr [esi+ecx*4+0x38], 0x334410
    c.edx = R32(c.esi + 0x34u);  // 003383E5 mov edx, [esi+0x34]
    c.eax = R32(c.esi + 0x4u);  // 003383E8 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + c.edx * 4);  // 003383EB mov ecx, [eax+edx*4]
    c.edx = R32(c.ecx);  // 003383EE mov edx, [ecx]
    Push(c, 0x0u);  // 003383F0 push 0x00
    CallAt(c, R32(c.edx + 0x20u), 0x003383F5);  // 003383F2 call [edx+0x20]
    W32(c.esi + 0x34u, R32(c.esi + 0x34u) + 1u);  // 003383F5 inc [esi+0x34]
    c.eax = R32(0x95F900u);  // 003383F8 mov eax, [0x0095F900]
    c.edx = R32(c.eax + 0xCu);  // 003383FD mov edx, [eax+0x0C]
    c.ecx = 0u;  // 00338400 xor ecx, ecx
    ua = c.edx;
    c.edx = R32(c.eax + 0x4u);  // 00338404 mov edx, [eax+0x04]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 00338407 setnz cl
    Push(c, 0x82B0D8u);  // 0033840A push 0x82B0D8
    c.esi = R32(c.edx + c.ecx * 4);  // 0033840F mov esi, [edx+ecx*4]
    c.eax = R32(c.esi + 0x34u);  // 00338412 mov eax, [esi+0x34]
    c.ecx = R32(c.esi + 0x4u);  // 00338415 mov ecx, [esi+0x04]
    c.ecx = R32(c.ecx + c.eax * 4);  // 00338418 mov ecx, [ecx+eax*4]
    c.edx = R32(c.ecx);  // 0033841B mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x30u), 0x00338420);  // 0033841D call [edx+0x30]
    c.eax = R32(c.esi + 0x34u);  // 00338420 mov eax, [esi+0x34]
    W32(c.esi + c.eax * 4 + 0x38u, 0x30D040u);  // 00338423 mov dword ptr [esi+eax*4+0x38], 0x30D040
    c.ecx = R32(c.esi + 0x34u);  // 0033842B mov ecx, [esi+0x34]
    c.edx = R32(c.esi + 0x4u);  // 0033842E mov edx, [esi+0x04]
    c.ecx = R32(c.edx + c.ecx * 4);  // 00338431 mov ecx, [edx+ecx*4]
    c.eax = R32(c.ecx);  // 00338434 mov eax, [ecx]
    Push(c, 0x0u);  // 00338436 push 0x00
    CallAt(c, R32(c.eax + 0x20u), 0x0033843B);  // 00338438 call [eax+0x20]
    W32(c.esi + 0x34u, R32(c.esi + 0x34u) + 1u);  // 0033843B inc [esi+0x34]
    c.eax = R32(0x95F900u);  // 0033843E mov eax, [0x0095F900]
    c.edx = R32(c.eax + 0xCu);  // 00338443 mov edx, [eax+0x0C]
    c.ecx = 0u;  // 00338446 xor ecx, ecx
    ua = c.edx;
    c.edx = R32(c.eax + 0x4u);  // 0033844A mov edx, [eax+0x04]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0033844D setnz cl
    SetLow8(c.eax, 0x1u);  // 00338450 mov al, 0x01
    c.edi = R32(c.edx + c.ecx * 4);  // 00338452 mov edi, [edx+ecx*4]
    CallAt(c, 0x0031F4B0, 0x0033845A);  // 00338455 call 0x0031F4B0
    c.edi = Pop(c);  // 0033845A pop edi
    SetLow8(c.eax, 0x1u);  // 0033845B mov al, 0x01
    c.esi = Pop(c);  // 0033845D pop esi
    c.esp = c.esp + 0x200u;  // 0033845E add esp, 0x200
    return Ret(c);  // 00338464 ret
}

// Func_00338A40 (00338A40): not in the symbol list
void Func_00338A40(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x95F480u);  // 00338A40 mov eax, [0x0095F480]
    Push(c, c.ebx);  // 00338A45 push ebx
    Push(c, c.esi);  // 00338A46 push esi
    c.esi = c.ecx;  // 00338A47 mov esi, ecx
    CallAt(c, 0x0031ACF0, 0x00338A4E);  // 00338A49 call 0x0031ACF0
    c.ebx = 0u;  // 00338A4E xor ebx, ebx
    W8(c.esi + 0x60u, uint8_t((c.ebx & 0xFF)));  // 00338A50 mov byte ptr [esi+0x60], bl
    W8(c.esi + 0x36u, uint8_t((c.ebx & 0xFF)));  // 00338A53 mov byte ptr [esi+0x36], bl
    W8(c.esi + 0x38u, uint8_t((c.ebx & 0xFF)));  // 00338A56 mov byte ptr [esi+0x38], bl
    Push(c, 0x1u);  // 00338A59 push 0x01
    W8(0x8DD1CFu, uint8_t((c.ebx & 0xFF)));  // 00338A5B mov byte ptr [0x008DD1CF], bl
    W8(0x95F91Au, uint8_t((c.ebx & 0xFF)));  // 00338A61 mov byte ptr [0x0095F91A], bl
    CallAt(c, 0x00316320, 0x00338A6C);  // 00338A67 call 0x00316320
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x37u)));  // 00338A6C mov al, byte ptr [esi+0x37]
    c.esp = c.esp + 0x4u;  // 00338A6F add esp, 0x04
    if ((c.eax & 0xFF) == (c.ebx & 0xFF)) {  // 00338A74 jnz 0x00338A8F
        if (R32(c.esi + 0x4Cu) == 0x3u) {  // 00338A7A jnz 0x00338A8B
            W32(c.esi + 0x48u, 0x2u);  // 00338A7C mov dword ptr [esi+0x48], 0x02
            CallAt(c, 0x00338960, 0x00338A88);  // 00338A83 call 0x00338960
            c.esi = Pop(c);  // 00338A88 pop esi
            c.ebx = Pop(c);  // 00338A89 pop ebx
            return Ret(c);  // 00338A8A ret
        }
        if ((c.eax & 0xFF) == (c.ebx & 0xFF)) goto loc_00338AA5;  // 00338A8D jz 0x00338AA5
    }
    if (R32(c.esi + 0x4Cu) == c.ebx) goto loc_00338AA5;  // 00338A92 jz 0x00338AA5
    c.edx = R32(c.esi + 0x5Cu);  // 00338A94 mov edx, [esi+0x5C]
    c.eax = 0u;  // 00338A97 xor eax, eax
    SetLow8(c.eax, (c.edx != c.ebx) ? 1u : 0u);  // 00338A9B setnz al
    W8(c.esi + 0x37u, uint8_t((c.ebx & 0xFF)));  // 00338A9E mov byte ptr [esi+0x37], bl
    c.eax = c.eax + 1u;  // 00338AA1 inc eax
    W32(c.esi + 0x4Cu, c.eax);  // 00338AA2 mov [esi+0x4C], eax
loc_00338AA5:
    c.ecx = c.esi;  // 00338AA5 mov ecx, esi
    W32(c.esi + 0x48u, c.ebx);  // 00338AA7 mov [esi+0x48], ebx
    CallAt(c, 0x00314B20, 0x00338AAF);  // 00338AAA call 0x00314B20
    c.eax = R32(c.esi + 0x44u);  // 00338AAF mov eax, [esi+0x44]
    c.edx = R32(c.esi);  // 00338AB2 mov edx, [esi]
    Push(c, 0x1u);  // 00338AB4 push 0x01
    Push(c, c.eax);  // 00338AB6 push eax
    c.ecx = c.esi;  // 00338AB7 mov ecx, esi
    CallAt(c, R32(c.edx + 0x88u), 0x00338ABF);  // 00338AB9 call [edx+0x88]
    c.eax = R32(c.esi + 0x4Cu);  // 00338ABF mov eax, [esi+0x4C]
    ua = c.eax; ub = 0x2u;
    c.ecx = R32(c.esi + 0x44u);  // 00338AC5 mov ecx, [esi+0x44]
    W32(c.esi + 0x50u, c.ecx);  // 00338AC8 mov [esi+0x50], ecx
    if (ua == ub) {  // 00338ACB jnz 0x00338AE2
        c.edx = R32(c.esi + 0x3Cu);  // 00338ACD mov edx, [esi+0x3C]
        Push(c, c.edx);  // 00338AD0 push edx
        c.ebx = 0x82B13Cu;  // 00338AD1 mov ebx, 0x82B13C
        CallAt(c, 0x003215C0, 0x00338ADB);  // 00338AD6 call 0x003215C0
        Push(c, 0x82C390u);  // 00338ADB push 0x82C390
        goto loc_00338B18;  // 00338AE0 jmp 0x00338B18
    }
    if (c.eax == c.ebx) goto loc_00338B05;  // 00338AE4 jz 0x00338B05
    if (c.eax == 0x3u) goto loc_00338B05;  // 00338AE9 jz 0x00338B05
    if (c.eax != 0x1u) goto loc_00338B21;  // 00338AEE jnz 0x00338B21
    c.eax = R32(c.esi + 0x3Cu);  // 00338AF0 mov eax, [esi+0x3C]
    Push(c, c.eax);  // 00338AF3 push eax
    c.ebx = 0x82B13Cu;  // 00338AF4 mov ebx, 0x82B13C
    CallAt(c, 0x003215C0, 0x00338AFE);  // 00338AF9 call 0x003215C0
    Push(c, 0x82B128u);  // 00338AFE push 0x82B128
    goto loc_00338B18;  // 00338B03 jmp 0x00338B18
loc_00338B05:
    c.eax = R32(c.esi + 0x3Cu);  // 00338B05 mov eax, [esi+0x3C]
    Push(c, c.eax);  // 00338B08 push eax
    c.ebx = 0x82B13Cu;  // 00338B09 mov ebx, 0x82B13C
    CallAt(c, 0x003215C0, 0x00338B13);  // 00338B0E call 0x003215C0
    Push(c, 0x82C3A8u);  // 00338B13 push 0x82C3A8
loc_00338B18:
    c.edx = R32(c.eax);  // 00338B18 mov edx, [eax]
    c.ecx = c.eax;  // 00338B1A mov ecx, eax
    CallAt(c, R32(c.edx + 0x6Cu), 0x00338B1F);  // 00338B1C call [edx+0x6C]
    c.ebx = 0u;  // 00338B1F xor ebx, ebx
loc_00338B21:
    CallAt(c, 0x00338960, 0x00338B26);  // 00338B21 call 0x00338960
    CallAt(c, 0x00312690, 0x00338B2B);  // 00338B26 call 0x00312690
    if (R32(c.esi + 0x4Cu) != c.ebx) {  // 00338B2E jz 0x00338B40
        c.ecx = R32(c.esi + 0x40u);  // 00338B30 mov ecx, [esi+0x40]
        c.eax = R32(c.ecx);  // 00338B33 mov eax, [ecx]
        Push(c, 0x82C37Cu);  // 00338B35 push 0x82C37C
        CallAt(c, R32(c.eax + 0x6Cu), 0x00338B3D);  // 00338B3A call [eax+0x6C]
        c.esi = Pop(c);  // 00338B3D pop esi
        c.ebx = Pop(c);  // 00338B3E pop ebx
        return Ret(c);  // 00338B3F ret
    }
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x22u)))));  // 00338B40 movsx eax, word ptr [esi+0x22]
    c.eax = c.eax + 0x9u;  // 00338B44 add eax, 0x09
    c.ecx = c.eax + c.eax * 2;  // 00338B47 lea ecx, [eax+eax*2]
    if (uint32_t(R8(c.esi + c.ecx * 4)) == 0x1u) {  // 00338B4E jnz 0x00338B60
        c.ecx = R32(c.esi + 0x40u);  // 00338B50 mov ecx, [esi+0x40]
        c.edx = R32(c.ecx);  // 00338B53 mov edx, [ecx]
        Push(c, 0x82C37Cu);  // 00338B55 push 0x82C37C
        CallAt(c, R32(c.edx + 0x6Cu), 0x00338B5D);  // 00338B5A call [edx+0x6C]
        c.esi = Pop(c);  // 00338B5D pop esi
        c.ebx = Pop(c);  // 00338B5E pop ebx
        return Ret(c);  // 00338B5F ret
    }
    c.ecx = R32(c.esi + 0x40u);  // 00338B60 mov ecx, [esi+0x40]
    c.eax = R32(c.ecx);  // 00338B63 mov eax, [ecx]
    Push(c, 0x82B10Cu);  // 00338B65 push 0x82B10C
    CallAt(c, R32(c.eax + 0x6Cu), 0x00338B6D);  // 00338B6A call [eax+0x6C]
    c.esi = Pop(c);  // 00338B6D pop esi
    c.ebx = Pop(c);  // 00338B6E pop ebx
    return Ret(c);  // 00338B6F ret
}

// Func_00338CA0 (00338CA0): not in the symbol list
void Func_00338CA0(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 00338CA0 push ecx
    Push(c, c.ebx);  // 00338CA1 push ebx
    Push(c, c.esi);  // 00338CA2 push esi
    c.esi = c.ecx;  // 00338CA3 mov esi, ecx
    c.ebx = 0u;  // 00338CA5 xor ebx, ebx
    W32(c.esi + 0x1ACu, c.ebx);  // 00338CA7 mov [esi+0x1AC], ebx
    W8(c.esi + 0x1B0u, uint8_t((c.ebx & 0xFF)));  // 00338CAD mov byte ptr [esi+0x1B0], bl
    CallAt(c, 0x0030D530, 0x00338CB8);  // 00338CB3 call 0x0030D530
    c.ecx = c.esi;  // 00338CB8 mov ecx, esi
    CallAt(c, 0x00314B20, 0x00338CBF);  // 00338CBA call 0x00314B20
    c.eax = R32(c.esi + 0x38u);  // 00338CBF mov eax, [esi+0x38]
    W8(c.esi + 0x198u, uint8_t((c.ebx & 0xFF)));  // 00338CC2 mov byte ptr [esi+0x198], bl
    Push(c, c.eax);  // 00338CC8 push eax
    c.ebx = 0x82B1BCu;  // 00338CC9 mov ebx, 0x82B1BC
    CallAt(c, 0x003215C0, 0x00338CD3);  // 00338CCE call 0x003215C0
    c.edx = R32(c.eax);  // 00338CD3 mov edx, [eax]
    Push(c, 0x82B1B8u);  // 00338CD5 push 0x82B1B8
    c.ecx = c.eax;  // 00338CDA mov ecx, eax
    CallAt(c, R32(c.edx + 0x6Cu), 0x00338CDF);  // 00338CDC call [edx+0x6C]
    c.eax = R32(c.esi);  // 00338CDF mov eax, [esi]
    Push(c, 0x1u);  // 00338CE1 push 0x01
    Push(c, 0xAu);  // 00338CE3 push 0x0A
    c.ecx = c.esi;  // 00338CE5 mov ecx, esi
    CallAt(c, R32(c.eax + 0x88u), 0x00338CED);  // 00338CE7 call [eax+0x88]
    c.ecx = R32(c.esi + 0x38u);  // 00338CED mov ecx, [esi+0x38]
    Push(c, c.ecx);  // 00338CF0 push ecx
    W8(c.esi + 0x1A8u, uint8_t(0x0u));  // 00338CF1 mov byte ptr [esi+0x1A8], 0x00
    CallAt(c, 0x003215C0, 0x00338CFD);  // 00338CF8 call 0x003215C0
    c.edx = R32(c.eax);  // 00338CFD mov edx, [eax]
    W8(c.esp + 0x8u, uint8_t(0x19u));  // 00338CFF mov byte ptr [esp+0x08], 0x19
    W8(c.esp + 0x9u, uint8_t(0x21u));  // 00338D04 mov byte ptr [esp+0x09], 0x21
    W8(c.esp + 0xAu, uint8_t(0x28u));  // 00338D09 mov byte ptr [esp+0x0A], 0x28
    W8(c.esp + 0xBu, uint8_t(0xFFu));  // 00338D0E mov byte ptr [esp+0x0B], 0xFF
    c.ecx = R32(c.esp + 0x8u);  // 00338D13 mov ecx, [esp+0x08]
    Push(c, c.ecx);  // 00338D17 push ecx
    c.ecx = c.eax;  // 00338D18 mov ecx, eax
    CallAt(c, R32(c.edx + 0x90u), 0x00338D20);  // 00338D1A call [edx+0x90]
    SetLow8(c.eax, uint32_t(R8(0x95F91Au)));  // 00338D20 mov al, byte ptr [0x0095F91A]
    ua = (c.eax & 0xFF);
    c.esi = Pop(c);  // 00338D27 pop esi
    c.ebx = Pop(c);  // 00338D28 pop ebx
    if (ua != 0) goto loc_00338D60;  // 00338D29 jnz 0x00338D60
    Push(c, 0x82CACCu);  // 00338D2B push 0x82CACC
    CallAt(c, 0x00332030, 0x00338D35);  // 00338D30 call 0x00332030
    c.esp = c.esp + 0x4u;  // 00338D35 add esp, 0x04
    if ((c.eax & 0xFF) == 0) goto loc_00338D60;  // 00338D3A jz 0x00338D60
    c.edx = R32(0x95F458u);  // 00338D3C mov edx, [0x0095F458]
    Push(c, 0x43F00000u);  // 00338D42 push 0x43F00000
    Push(c, 0x44200000u);  // 00338D47 push 0x44200000
    Push(c, 0x0u);  // 00338D4C push 0x00
    Push(c, 0x0u);  // 00338D4E push 0x00
    Push(c, c.edx);  // 00338D50 push edx
    CallAt(c, 0x0005DED0, 0x00338D56);  // 00338D51 call 0x0005DED0
    c.esp = c.esp + 0x14u;  // 00338D56 add esp, 0x14
    W8(0x95F91Au, uint8_t(0x1u));  // 00338D59 mov byte ptr [0x0095F91A], 0x01
loc_00338D60:
    c.ecx = Pop(c);  // 00338D60 pop ecx
    return Ret(c);  // 00338D61 ret
}

// Func_00339D00 (00339D00): not in the symbol list
void Func_00339D00(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x95F900u);  // 00339D00 mov eax, [0x0095F900]
    Push(c, c.esi);  // 00339D05 push esi
    Push(c, c.edi);  // 00339D06 push edi
    Push(c, 0x1u);  // 00339D07 push 0x01
    Push(c, 0x82DFEBu);  // 00339D09 push 0x82DFEB
    Push(c, 0x0u);  // 00339D0E push 0x00
    Push(c, 0x0u);  // 00339D10 push 0x00
    Push(c, c.eax);  // 00339D12 push eax
    c.eax = 0x82AB98u;  // 00339D13 mov eax, 0x82AB98
    CallAt(c, 0x003319E0, 0x00339D1D);  // 00339D18 call 0x003319E0
    c.eax = R32(0x95F900u);  // 00339D1D mov eax, [0x0095F900]
    c.edx = R32(c.eax + 0xCu);  // 00339D22 mov edx, [eax+0x0C]
    c.ecx = 0u;  // 00339D25 xor ecx, ecx
    ua = c.edx;
    c.edx = R32(c.eax + 0x4u);  // 00339D29 mov edx, [eax+0x04]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 00339D2C setnz cl
    Push(c, 0x82C8B8u);  // 00339D2F push 0x82C8B8
    c.esi = R32(c.edx + c.ecx * 4);  // 00339D34 mov esi, [edx+ecx*4]
    c.eax = R32(c.esi + 0x34u);  // 00339D37 mov eax, [esi+0x34]
    c.ecx = R32(c.esi + 0x4u);  // 00339D3A mov ecx, [esi+0x04]
    c.ecx = R32(c.ecx + c.eax * 4);  // 00339D3D mov ecx, [ecx+eax*4]
    c.edx = R32(c.ecx);  // 00339D40 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x30u), 0x00339D45);  // 00339D42 call [edx+0x30]
    c.eax = R32(c.esi + 0x34u);  // 00339D45 mov eax, [esi+0x34]
    W32(c.esi + c.eax * 4 + 0x38u, 0x312580u);  // 00339D48 mov dword ptr [esi+eax*4+0x38], 0x312580
    c.ecx = R32(c.esi + 0x34u);  // 00339D50 mov ecx, [esi+0x34]
    c.edx = R32(c.esi + 0x4u);  // 00339D53 mov edx, [esi+0x04]
    c.ecx = R32(c.edx + c.ecx * 4);  // 00339D56 mov ecx, [edx+ecx*4]
    c.eax = R32(c.ecx);  // 00339D59 mov eax, [ecx]
    Push(c, 0x0u);  // 00339D5B push 0x00
    CallAt(c, R32(c.eax + 0x20u), 0x00339D60);  // 00339D5D call [eax+0x20]
    W32(c.esi + 0x34u, R32(c.esi + 0x34u) + 1u);  // 00339D60 inc [esi+0x34]
    c.eax = R32(0x95F900u);  // 00339D63 mov eax, [0x0095F900]
    c.edx = R32(c.eax + 0xCu);  // 00339D68 mov edx, [eax+0x0C]
    c.ecx = 0u;  // 00339D6B xor ecx, ecx
    ua = c.edx;
    c.edx = R32(c.eax + 0x4u);  // 00339D6F mov edx, [eax+0x04]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 00339D72 setnz cl
    Push(c, 0x82C8A8u);  // 00339D75 push 0x82C8A8
    c.esi = R32(c.edx + c.ecx * 4);  // 00339D7A mov esi, [edx+ecx*4]
    c.eax = R32(c.esi + 0x34u);  // 00339D7D mov eax, [esi+0x34]
    c.ecx = R32(c.esi + 0x4u);  // 00339D80 mov ecx, [esi+0x04]
    c.ecx = R32(c.ecx + c.eax * 4);  // 00339D83 mov ecx, [ecx+eax*4]
    c.edx = R32(c.ecx);  // 00339D86 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x30u), 0x00339D8B);  // 00339D88 call [edx+0x30]
    c.eax = R32(c.esi + 0x34u);  // 00339D8B mov eax, [esi+0x34]
    W32(c.esi + c.eax * 4 + 0x38u, 0x338190u);  // 00339D8E mov dword ptr [esi+eax*4+0x38], 0x338190
    c.ecx = R32(c.esi + 0x34u);  // 00339D96 mov ecx, [esi+0x34]
    c.edx = R32(c.esi + 0x4u);  // 00339D99 mov edx, [esi+0x04]
    c.ecx = R32(c.edx + c.ecx * 4);  // 00339D9C mov ecx, [edx+ecx*4]
    c.eax = R32(c.ecx);  // 00339D9F mov eax, [ecx]
    Push(c, 0x0u);  // 00339DA1 push 0x00
    CallAt(c, R32(c.eax + 0x20u), 0x00339DA6);  // 00339DA3 call [eax+0x20]
    W32(c.esi + 0x34u, R32(c.esi + 0x34u) + 1u);  // 00339DA6 inc [esi+0x34]
    c.eax = R32(0x95F900u);  // 00339DA9 mov eax, [0x0095F900]
    c.esi = R32(c.eax + 0xCu);  // 00339DAE mov esi, [eax+0x0C]
    c.edx = R32(c.eax + 0x4u);  // 00339DB1 mov edx, [eax+0x04]
    c.ecx = 0u;  // 00339DB4 xor ecx, ecx
    SetLow8(c.ecx, (c.esi != 0) ? 1u : 0u);  // 00339DB8 setnz cl
    c.eax = R32(c.edx + c.ecx * 4);  // 00339DBB mov eax, [edx+ecx*4]
    W16(c.eax + 0x22u, uint16_t(0x1u));  // 00339DBE mov word ptr [eax+0x22], 0x01
    W8(c.eax + 0x5Au, uint8_t(0x1u));  // 00339DC4 mov byte ptr [eax+0x5A], 0x01
    c.eax = R32(0x95F900u);  // 00339DC8 mov eax, [0x0095F900]
    c.edx = R32(c.eax + 0xCu);  // 00339DCD mov edx, [eax+0x0C]
    c.ecx = 0u;  // 00339DD0 xor ecx, ecx
    ua = c.edx;
    c.edx = R32(c.eax + 0x4u);  // 00339DD4 mov edx, [eax+0x04]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 00339DD7 setnz cl
    SetLow8(c.eax, 0x1u);  // 00339DDA mov al, 0x01
    c.edi = R32(c.edx + c.ecx * 4);  // 00339DDC mov edi, [edx+ecx*4]
    CallAt(c, 0x0031F4B0, 0x00339DE4);  // 00339DDF call 0x0031F4B0
    c.edi = Pop(c);  // 00339DE4 pop edi
    SetLow8(c.eax, 0u);  // 00339DE5 xor al, al
    c.esi = Pop(c);  // 00339DE7 pop esi
    return Ret(c);  // 00339DE8 ret
}

// Func_00339DF0 (00339DF0): not in the symbol list
void Func_00339DF0(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 00339DF0 push esi
    Push(c, c.edi);  // 00339DF1 push edi
    Push(c, 0x1u);  // 00339DF2 push 0x01
    Push(c, 0x82DFEBu);  // 00339DF4 push 0x82DFEB
    Push(c, 0x0u);  // 00339DF9 push 0x00
    W8(c.eax + 0x37u, uint8_t(0x1u));  // 00339DFB mov byte ptr [eax+0x37], 0x01
    c.ecx = R32(0x95F900u);  // 00339DFF mov ecx, [0x0095F900]
    Push(c, 0x0u);  // 00339E05 push 0x00
    Push(c, c.ecx);  // 00339E07 push ecx
    c.eax = 0x82ABB0u;  // 00339E08 mov eax, 0x82ABB0
    CallAt(c, 0x003319E0, 0x00339E12);  // 00339E0D call 0x003319E0
    c.eax = R32(0x95F900u);  // 00339E12 mov eax, [0x0095F900]
    c.esi = R32(c.eax + 0xCu);  // 00339E17 mov esi, [eax+0x0C]
    c.eax = R32(c.eax + 0x4u);  // 00339E1A mov eax, [eax+0x04]
    c.edx = 0u;  // 00339E1D xor edx, edx
    SetLow8(c.edx, (c.esi != 0) ? 1u : 0u);  // 00339E21 setnz dl
    Push(c, 0x82C8B8u);  // 00339E24 push 0x82C8B8
    c.esi = R32(c.eax + c.edx * 4);  // 00339E29 mov esi, [eax+edx*4]
    c.ecx = R32(c.esi + 0x34u);  // 00339E2C mov ecx, [esi+0x34]
    c.edx = R32(c.esi + 0x4u);  // 00339E2F mov edx, [esi+0x04]
    c.ecx = R32(c.edx + c.ecx * 4);  // 00339E32 mov ecx, [edx+ecx*4]
    c.eax = R32(c.ecx);  // 00339E35 mov eax, [ecx]
    CallAt(c, R32(c.eax + 0x30u), 0x00339E3A);  // 00339E37 call [eax+0x30]
    c.ecx = R32(c.esi + 0x34u);  // 00339E3A mov ecx, [esi+0x34]
    W32(c.esi + c.ecx * 4 + 0x38u, 0x338190u);  // 00339E3D mov dword ptr [esi+ecx*4+0x38], 0x338190
    c.edx = R32(c.esi + 0x34u);  // 00339E45 mov edx, [esi+0x34]
    c.eax = R32(c.esi + 0x4u);  // 00339E48 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + c.edx * 4);  // 00339E4B mov ecx, [eax+edx*4]
    c.edx = R32(c.ecx);  // 00339E4E mov edx, [ecx]
    Push(c, 0x0u);  // 00339E50 push 0x00
    CallAt(c, R32(c.edx + 0x20u), 0x00339E55);  // 00339E52 call [edx+0x20]
    W32(c.esi + 0x34u, R32(c.esi + 0x34u) + 1u);  // 00339E55 inc [esi+0x34]
    c.eax = R32(0x95F900u);  // 00339E58 mov eax, [0x0095F900]
    c.edx = R32(c.eax + 0xCu);  // 00339E5D mov edx, [eax+0x0C]
    c.ecx = 0u;  // 00339E60 xor ecx, ecx
    ua = c.edx;
    c.edx = R32(c.eax + 0x4u);  // 00339E64 mov edx, [eax+0x04]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 00339E67 setnz cl
    Push(c, 0x82C8A8u);  // 00339E6A push 0x82C8A8
    c.esi = R32(c.edx + c.ecx * 4);  // 00339E6F mov esi, [edx+ecx*4]
    c.eax = R32(c.esi + 0x34u);  // 00339E72 mov eax, [esi+0x34]
    c.ecx = R32(c.esi + 0x4u);  // 00339E75 mov ecx, [esi+0x04]
    c.ecx = R32(c.ecx + c.eax * 4);  // 00339E78 mov ecx, [ecx+eax*4]
    c.edx = R32(c.ecx);  // 00339E7B mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x30u), 0x00339E80);  // 00339E7D call [edx+0x30]
    c.eax = R32(c.esi + 0x34u);  // 00339E80 mov eax, [esi+0x34]
    W32(c.esi + c.eax * 4 + 0x38u, 0x339D00u);  // 00339E83 mov dword ptr [esi+eax*4+0x38], 0x339D00
    c.ecx = R32(c.esi + 0x34u);  // 00339E8B mov ecx, [esi+0x34]
    c.edx = R32(c.esi + 0x4u);  // 00339E8E mov edx, [esi+0x04]
    c.ecx = R32(c.edx + c.ecx * 4);  // 00339E91 mov ecx, [edx+ecx*4]
    c.eax = R32(c.ecx);  // 00339E94 mov eax, [ecx]
    Push(c, 0x0u);  // 00339E96 push 0x00
    CallAt(c, R32(c.eax + 0x20u), 0x00339E9B);  // 00339E98 call [eax+0x20]
    W32(c.esi + 0x34u, R32(c.esi + 0x34u) + 1u);  // 00339E9B inc [esi+0x34]
    c.eax = R32(0x95F900u);  // 00339E9E mov eax, [0x0095F900]
    c.esi = R32(c.eax + 0xCu);  // 00339EA3 mov esi, [eax+0x0C]
    c.edx = R32(c.eax + 0x4u);  // 00339EA6 mov edx, [eax+0x04]
    c.ecx = 0u;  // 00339EA9 xor ecx, ecx
    SetLow8(c.ecx, (c.esi != 0) ? 1u : 0u);  // 00339EAD setnz cl
    c.eax = R32(c.edx + c.ecx * 4);  // 00339EB0 mov eax, [edx+ecx*4]
    W16(c.eax + 0x22u, uint16_t(0x1u));  // 00339EB3 mov word ptr [eax+0x22], 0x01
    W8(c.eax + 0x5Au, uint8_t(0x1u));  // 00339EB9 mov byte ptr [eax+0x5A], 0x01
    c.eax = R32(0x95F900u);  // 00339EBD mov eax, [0x0095F900]
    c.edx = R32(c.eax + 0xCu);  // 00339EC2 mov edx, [eax+0x0C]
    c.ecx = 0u;  // 00339EC5 xor ecx, ecx
    ua = c.edx;
    c.edx = R32(c.eax + 0x4u);  // 00339EC9 mov edx, [eax+0x04]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 00339ECC setnz cl
    SetLow8(c.eax, 0x1u);  // 00339ECF mov al, 0x01
    c.edi = R32(c.edx + c.ecx * 4);  // 00339ED1 mov edi, [edx+ecx*4]
    CallAt(c, 0x0031F4B0, 0x00339ED9);  // 00339ED4 call 0x0031F4B0
    c.edi = Pop(c);  // 00339ED9 pop edi
    c.esi = Pop(c);  // 00339EDA pop esi
    return Ret(c);  // 00339EDB ret
}

// Func_00339EE0 (00339EE0): not in the symbol list
void Func_00339EE0(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x37u)));  // 00339EE0 mov al, byte ptr [ecx+0x37]
    if ((c.eax & 0xFF) != 0) goto loc_00339F14;  // 00339EE5 jnz 0x00339F14
    c.eax = R32(c.ecx + 0x48u);  // 00339EE7 mov eax, [ecx+0x48]
    if (c.eax == 0x1u) goto loc_00339F14;  // 00339EED jz 0x00339F14
    if (c.eax != 0x2u) goto loc_00339EFE;  // 00339EF2 jnz 0x00339EFE
    Push(c, c.esi);  // 00339EF4 push esi
    c.esi = c.ecx;  // 00339EF5 mov esi, ecx
    CallAt(c, 0x00338960, 0x00339EFC);  // 00339EF7 call 0x00338960
    c.esi = Pop(c);  // 00339EFC pop esi
loc_00339EFD:
    return Ret(c);  // 00339EFD ret
loc_00339EFE:
    c.eax = R32(c.ecx + 0x4Cu);  // 00339EFE mov eax, [ecx+0x4C]
    if (c.eax == 0) goto loc_00339F0F;  // 00339F03 jz 0x00339F0F
    if (c.eax == 0x2u) goto loc_00339F0F;  // 00339F08 jz 0x00339F0F
    if (c.eax != 0x1u) goto loc_00339EFD;  // 00339F0D jnz 0x00339EFD
loc_00339F0F:
    c.eax = R32(c.ecx);  // 00339F0F mov eax, [ecx]
    return Jump(c, R32(c.eax + 0x40u));  // 00339F11 jmp [eax+0x40]
loc_00339F14:
    c.edx = R32(c.ecx);  // 00339F14 mov edx, [ecx]
    return Jump(c, R32(c.edx + 0x40u));  // 00339F16 jmp [edx+0x40]
}

// Func_00339F20 (00339F20): not in the symbol list
void Func_00339F20(X86Context& c) {
    c.eax = R32(0x95F8F8u);  // 00339F20 mov eax, [0x0095F8F8]
    c.ecx = R32(c.eax + 0x4u);  // 00339F25 mov ecx, [eax+0x04]
    c.eax = R32(c.ecx + 0x3Cu);  // 00339F28 mov eax, [ecx+0x3C]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x34u)));  // 00339F2B mov cl, byte ptr [eax+0x34]
    if ((c.ecx & 0xFF) != 0) goto loc_00339F5D;  // 00339F30 jnz 0x00339F5D
    c.ecx = R32(c.eax + 0x4Cu);  // 00339F32 mov ecx, [eax+0x4C]
    if (c.ecx != 0) {  // 00339F37 jz 0x00339F3E
        if (c.ecx != 0x3u) goto loc_00339F5D;  // 00339F3C jnz 0x00339F5D
    }
    W32(c.eax + 0x4Cu, 0x0u);  // 00339F3E mov dword ptr [eax+0x4C], 0x00
    c.edx = R32(0x95F8F8u);  // 00339F45 mov edx, [0x0095F8F8]
    c.eax = R32(c.edx + 0x4u);  // 00339F4B mov eax, [edx+0x04]
    c.eax = R32(c.eax + 0x3Cu);  // 00339F4E mov eax, [eax+0x3C]
    Push(c, c.eax);  // 00339F51 push eax
    c.eax = R32(c.eax + 0x50u);  // 00339F52 mov eax, [eax+0x50]
    CallAt(c, 0x00338710, 0x00339F5A);  // 00339F55 call 0x00338710
    SetLow8(c.eax, 0u);  // 00339F5A xor al, al
    return Ret(c);  // 00339F5C ret
loc_00339F5D:
    c.eax = R32(0x95F900u);  // 00339F5D mov eax, [0x0095F900]
    Push(c, c.esi);  // 00339F62 push esi
    CallAt(c, 0x0031F6E0, 0x00339F68);  // 00339F63 call 0x0031F6E0
    c.ecx = R32(0x95F8F8u);  // 00339F68 mov ecx, [0x0095F8F8]
    c.edx = R32(c.ecx + 0x4u);  // 00339F6E mov edx, [ecx+0x04]
    c.esi = R32(c.edx + 0x3Cu);  // 00339F71 mov esi, [edx+0x3C]
    CallAt(c, 0x00312690, 0x00339F79);  // 00339F74 call 0x00312690
    c.eax = R32(0x95F8F8u);  // 00339F79 mov eax, [0x0095F8F8]
    c.ecx = R32(c.eax + 0x4u);  // 00339F7E mov ecx, [eax+0x04]
    c.edx = R32(c.ecx + 0x3Cu);  // 00339F81 mov edx, [ecx+0x3C]
    W32(c.edx + 0x48u, 0x0u);  // 00339F84 mov dword ptr [edx+0x48], 0x00
    c.eax = R32(0x95F8F8u);  // 00339F8B mov eax, [0x0095F8F8]
    c.ecx = R32(c.eax + 0x4u);  // 00339F90 mov ecx, [eax+0x04]
    c.ecx = R32(c.ecx + 0x3Cu);  // 00339F93 mov ecx, [ecx+0x3C]
    c.edx = R32(c.ecx);  // 00339F96 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x40u), 0x00339F9B);  // 00339F98 call [edx+0x40]
    c.esi = Pop(c);  // 00339F9B pop esi
    SetLow8(c.eax, 0u);  // 00339F9C xor al, al
    return Ret(c);  // 00339F9E ret
}

// Func_0033A040 (0033A040): not in the symbol list
void Func_0033A040(X86Context& c) {
    c.eax = R32(0x95F900u);  // 0033A040 mov eax, [0x0095F900]
    Push(c, c.esi);  // 0033A045 push esi
    CallAt(c, 0x0031F6E0, 0x0033A04B);  // 0033A046 call 0x0031F6E0
    c.eax = R32(0x95F8F8u);  // 0033A04B mov eax, [0x0095F8F8]
    c.ecx = R32(c.eax + 0x4u);  // 0033A050 mov ecx, [eax+0x04]
    c.edx = R32(c.ecx + 0x3Cu);  // 0033A053 mov edx, [ecx+0x3C]
    W32(c.edx + 0x48u, 0x0u);  // 0033A056 mov dword ptr [edx+0x48], 0x00
    c.eax = R32(0x95F8F8u);  // 0033A05D mov eax, [0x0095F8F8]
    c.ecx = R32(c.eax + 0x4u);  // 0033A062 mov ecx, [eax+0x04]
    c.edx = R32(c.ecx + 0x3Cu);  // 0033A065 mov edx, [ecx+0x3C]
    W32(c.edx + 0x4Cu, 0x1u);  // 0033A068 mov dword ptr [edx+0x4C], 0x01
    c.eax = R32(0x95F8F8u);  // 0033A06F mov eax, [0x0095F8F8]
    c.ecx = R32(c.eax + 0x4u);  // 0033A074 mov ecx, [eax+0x04]
    c.esi = R32(c.ecx + 0x3Cu);  // 0033A077 mov esi, [ecx+0x3C]
    CallAt(c, 0x00338960, 0x0033A07F);  // 0033A07A call 0x00338960
    SetLow8(c.eax, 0u);  // 0033A07F xor al, al
    c.esi = Pop(c);  // 0033A081 pop esi
    return Ret(c);  // 0033A082 ret
}

// Func_0033A090 (0033A090): not in the symbol list
void Func_0033A090(X86Context& c) {
    c.eax = R32(0x95F900u);  // 0033A090 mov eax, [0x0095F900]
    Push(c, c.esi);  // 0033A095 push esi
    CallAt(c, 0x0031F6E0, 0x0033A09B);  // 0033A096 call 0x0031F6E0
    c.eax = R32(0x95F8F8u);  // 0033A09B mov eax, [0x0095F8F8]
    c.ecx = R32(c.eax + 0x4u);  // 0033A0A0 mov ecx, [eax+0x04]
    c.edx = R32(c.ecx + 0x3Cu);  // 0033A0A3 mov edx, [ecx+0x3C]
    W32(c.edx + 0x48u, 0x0u);  // 0033A0A6 mov dword ptr [edx+0x48], 0x00
    c.eax = R32(0x95F8F8u);  // 0033A0AD mov eax, [0x0095F8F8]
    c.ecx = R32(c.eax + 0x4u);  // 0033A0B2 mov ecx, [eax+0x04]
    c.esi = R32(c.ecx + 0x3Cu);  // 0033A0B5 mov esi, [ecx+0x3C]
    CallAt(c, 0x00338960, 0x0033A0BD);  // 0033A0B8 call 0x00338960
    SetLow8(c.eax, 0u);  // 0033A0BD xor al, al
    c.esi = Pop(c);  // 0033A0BF pop esi
    return Ret(c);  // 0033A0C0 ret
}

// Func_0033A0D0 (0033A0D0): not in the symbol list
void Func_0033A0D0(X86Context& c) {
    c.eax = R32(0x95F900u);  // 0033A0D0 mov eax, [0x0095F900]
    Push(c, c.esi);  // 0033A0D5 push esi
    CallAt(c, 0x0031F6E0, 0x0033A0DB);  // 0033A0D6 call 0x0031F6E0
    c.eax = R32(0x95F8F8u);  // 0033A0DB mov eax, [0x0095F8F8]
    c.ecx = R32(c.eax + 0x4u);  // 0033A0E0 mov ecx, [eax+0x04]
    c.edx = R32(c.ecx + 0x3Cu);  // 0033A0E3 mov edx, [ecx+0x3C]
    W32(c.edx + 0x48u, 0x2u);  // 0033A0E6 mov dword ptr [edx+0x48], 0x02
    c.eax = R32(0x95F8F8u);  // 0033A0ED mov eax, [0x0095F8F8]
    c.ecx = R32(c.eax + 0x4u);  // 0033A0F2 mov ecx, [eax+0x04]
    c.esi = R32(c.ecx + 0x3Cu);  // 0033A0F5 mov esi, [ecx+0x3C]
    CallAt(c, 0x00338960, 0x0033A0FD);  // 0033A0F8 call 0x00338960
    c.edx = R32(0x95F8F8u);  // 0033A0FD mov edx, [0x0095F8F8]
    c.eax = R32(c.edx + 0x4u);  // 0033A103 mov eax, [edx+0x04]
    c.ecx = R32(c.eax + 0x3Cu);  // 0033A106 mov ecx, [eax+0x3C]
    W8(c.ecx + 0x60u, uint8_t(0x1u));  // 0033A109 mov byte ptr [ecx+0x60], 0x01
    c.edx = R32(0x95F8F8u);  // 0033A10D mov edx, [0x0095F8F8]
    c.eax = R32(c.edx + 0x4u);  // 0033A113 mov eax, [edx+0x04]
    c.ecx = R32(c.eax + 0x3Cu);  // 0033A116 mov ecx, [eax+0x3C]
    W8(c.ecx + 0x34u, uint8_t(0x0u));  // 0033A119 mov byte ptr [ecx+0x34], 0x00
    SetLow8(c.eax, 0u);  // 0033A11D xor al, al
    c.esi = Pop(c);  // 0033A11F pop esi
    return Ret(c);  // 0033A120 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(003309F0) { decomp::exact::Func_003309F0(ctx); }
DECOMP_FUNC(00333AB0) { decomp::exact::Func_00333AB0(ctx); }
DECOMP_FUNC(00333D90) { decomp::exact::Func_00333D90(ctx); }
DECOMP_FUNC(00333F90) { decomp::exact::Func_00333F90(ctx); }
DECOMP_FUNC(00333FE0) { decomp::exact::Func_00333FE0(ctx); }
DECOMP_FUNC(00334AD0) { decomp::exact::Func_00334AD0(ctx); }
DECOMP_FUNC(00335080) { decomp::exact::Func_00335080(ctx); }
DECOMP_FUNC(00335360) { decomp::exact::Func_00335360(ctx); }
DECOMP_FUNC(003355C0) { decomp::exact::Func_003355C0(ctx); }
DECOMP_FUNC(00335600) { decomp::exact::Func_00335600(ctx); }
DECOMP_FUNC(00338000) { decomp::exact::Func_00338000(ctx); }
DECOMP_FUNC(00338330) { decomp::exact::Func_00338330(ctx); }
DECOMP_FUNC(00338A40) { decomp::exact::Func_00338A40(ctx); }
DECOMP_FUNC(00338CA0) { decomp::exact::Func_00338CA0(ctx); }
DECOMP_FUNC(00339D00) { decomp::exact::Func_00339D00(ctx); }
DECOMP_FUNC(00339DF0) { decomp::exact::Func_00339DF0(ctx); }
DECOMP_FUNC(00339EE0) { decomp::exact::Func_00339EE0(ctx); }
DECOMP_FUNC(00339F20) { decomp::exact::Func_00339F20(ctx); }
DECOMP_FUNC(0033A040) { decomp::exact::Func_0033A040(ctx); }
DECOMP_FUNC(0033A090) { decomp::exact::Func_0033A090(ctx); }
DECOMP_FUNC(0033A0D0) { decomp::exact::Func_0033A0D0(ctx); }
