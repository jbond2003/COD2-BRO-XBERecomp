// script / ORAN mission section, agent 1 round 48: small oran level script functions that have no PROLOGUE twin,
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. Thread
// starters, script functor runs and constructors, level object (0x921D04) set-up, wrappers that build default
// arguments, and array growth.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_oran_MakeFx466EA0 (00466EA0): (out, ...) the strings of the texts at 0x7F8DA8, 0x7F8D94 and 0x7F8D80; the script interface's 0x922494 on the last, then 0x9222FC with the strings, the arguments and that result; *out set to its result; in an SEH frame, the strings and the name argument released; out returned
void BroLvl_oran_MakeFx466EA0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00466EA0 push 0xFFFFFFFF
    Push(c, 0x33F2A6u);  // 00466EA2 push 0x33F2A6
    c.eax = R32(c.fs_base);  // 00466EA7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00466EAD push eax
    W32(c.fs_base, c.esp);  // 00466EAE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00466EB5 sub esp, 0x0C
    Push(c, c.esi);  // 00466EB8 push esi
    Push(c, 0x7F8DA8u);  // 00466EB9 push 0x7F8DA8
    c.ecx = c.esp + 0x10u;  // 00466EBE lea ecx, [esp+0x10]
    W32(c.esp + 0x1Cu, 0x0u);  // 00466EC2 mov dword ptr [esp+0x1C], 0x00
    CallAt(c, 0x0011EB50, 0x00466ECF);  // 00466ECA call 0x0011EB50
    Push(c, 0x7F8D94u);  // 00466ECF push 0x7F8D94
    c.ecx = c.esp + 0xCu;  // 00466ED4 lea ecx, [esp+0x0C]
    W8(c.esp + 0x1Cu, uint8_t(0x1u));  // 00466ED8 mov byte ptr [esp+0x1C], 0x01
    CallAt(c, 0x0011EB50, 0x00466EE2);  // 00466EDD call 0x0011EB50
    Push(c, 0x7F8D80u);  // 00466EE2 push 0x7F8D80
    c.ecx = c.esp + 0x8u;  // 00466EE7 lea ecx, [esp+0x08]
    W8(c.esp + 0x1Cu, uint8_t(0x2u));  // 00466EEB mov byte ptr [esp+0x1C], 0x02
    CallAt(c, 0x0011EB50, 0x00466EF5);  // 00466EF0 call 0x0011EB50
    c.eax = c.esp + 0xCu;  // 00466EF5 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 00466EF9 push eax
    W8(c.esp + 0x1Cu, uint8_t(0x3u));  // 00466EFA mov byte ptr [esp+0x1C], 0x03
    CallAt(c, R32(0x922494u), 0x00466F05);  // 00466EFF call [0x00922494]
    Push(c, c.eax);  // 00466F05 push eax
    c.ecx = c.esp + 0x3Cu;  // 00466F06 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 00466F0A push ecx
    c.edx = c.esp + 0x34u;  // 00466F0B lea edx, [esp+0x34]
    Push(c, c.edx);  // 00466F0F push edx
    c.eax = c.esp + 0x18u;  // 00466F10 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00466F14 push eax
    c.ecx = c.esp + 0x38u;  // 00466F15 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 00466F19 push ecx
    c.edx = c.esp + 0x1Cu;  // 00466F1A lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00466F1E push edx
    CallAt(c, R32(0x9222FCu), 0x00466F25);  // 00466F1F call [0x009222FC]
    c.esi = R32(c.esp + 0x3Cu);  // 00466F25 mov esi, [esp+0x3C]
    c.esp = c.esp + 0x1Cu;  // 00466F29 add esp, 0x1C
    c.ecx = c.esp + 0x4u;  // 00466F2C lea ecx, [esp+0x04]
    W32(c.esi, c.eax);  // 00466F30 mov [esi], eax
    W8(c.esp + 0x18u, uint8_t(0x2u));  // 00466F32 mov byte ptr [esp+0x18], 0x02
    CallAt(c, 0x0011D640, 0x00466F3C);  // 00466F37 call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 00466F3C lea ecx, [esp+0x08]
    W8(c.esp + 0x18u, uint8_t(0x1u));  // 00466F40 mov byte ptr [esp+0x18], 0x01
    CallAt(c, 0x0011D640, 0x00466F4A);  // 00466F45 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 00466F4A lea ecx, [esp+0x0C]
    W8(c.esp + 0x18u, uint8_t(0x0u));  // 00466F4E mov byte ptr [esp+0x18], 0x00
    CallAt(c, 0x0011D640, 0x00466F58);  // 00466F53 call 0x0011D640
    c.ecx = c.esp + 0x24u;  // 00466F58 lea ecx, [esp+0x24]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 00466F5C mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00466F69);  // 00466F64 call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 00466F69 mov ecx, [esp+0x10]
    c.eax = c.esi;  // 00466F6D mov eax, esi
    c.esi = Pop(c);  // 00466F6F pop esi
    W32(c.fs_base, c.ecx);  // 00466F70 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x18u;  // 00466F77 add esp, 0x18
    return Ret(c);  // 00466F7A ret
}

// BroLvl_oran_MakeFx466F80 (00466F80): (out, ...) the strings of the texts at 0x7F8DA8, 0x7F8DC8 and 0x7F8DB8; the script interface's 0x922494 on the last, then 0x9222FC with the strings, the arguments and that result; *out set to its result; in an SEH frame, the strings and the name argument released; out returned
void BroLvl_oran_MakeFx466F80(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00466F80 push 0xFFFFFFFF
    Push(c, 0x33F2D0u);  // 00466F82 push 0x33F2D0
    c.eax = R32(c.fs_base);  // 00466F87 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00466F8D push eax
    W32(c.fs_base, c.esp);  // 00466F8E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00466F95 sub esp, 0x0C
    Push(c, c.esi);  // 00466F98 push esi
    Push(c, 0x7F8DA8u);  // 00466F99 push 0x7F8DA8
    c.ecx = c.esp + 0x10u;  // 00466F9E lea ecx, [esp+0x10]
    W32(c.esp + 0x1Cu, 0x0u);  // 00466FA2 mov dword ptr [esp+0x1C], 0x00
    CallAt(c, 0x0011EB50, 0x00466FAF);  // 00466FAA call 0x0011EB50
    Push(c, 0x7F8DC8u);  // 00466FAF push 0x7F8DC8
    c.ecx = c.esp + 0xCu;  // 00466FB4 lea ecx, [esp+0x0C]
    W8(c.esp + 0x1Cu, uint8_t(0x1u));  // 00466FB8 mov byte ptr [esp+0x1C], 0x01
    CallAt(c, 0x0011EB50, 0x00466FC2);  // 00466FBD call 0x0011EB50
    Push(c, 0x7F8DB8u);  // 00466FC2 push 0x7F8DB8
    c.ecx = c.esp + 0x8u;  // 00466FC7 lea ecx, [esp+0x08]
    W8(c.esp + 0x1Cu, uint8_t(0x2u));  // 00466FCB mov byte ptr [esp+0x1C], 0x02
    CallAt(c, 0x0011EB50, 0x00466FD5);  // 00466FD0 call 0x0011EB50
    c.eax = c.esp + 0xCu;  // 00466FD5 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 00466FD9 push eax
    W8(c.esp + 0x1Cu, uint8_t(0x3u));  // 00466FDA mov byte ptr [esp+0x1C], 0x03
    CallAt(c, R32(0x922494u), 0x00466FE5);  // 00466FDF call [0x00922494]
    Push(c, c.eax);  // 00466FE5 push eax
    c.ecx = c.esp + 0x3Cu;  // 00466FE6 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 00466FEA push ecx
    c.edx = c.esp + 0x34u;  // 00466FEB lea edx, [esp+0x34]
    Push(c, c.edx);  // 00466FEF push edx
    c.eax = c.esp + 0x18u;  // 00466FF0 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00466FF4 push eax
    c.ecx = c.esp + 0x38u;  // 00466FF5 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 00466FF9 push ecx
    c.edx = c.esp + 0x1Cu;  // 00466FFA lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00466FFE push edx
    CallAt(c, R32(0x9222FCu), 0x00467005);  // 00466FFF call [0x009222FC]
    c.esi = R32(c.esp + 0x3Cu);  // 00467005 mov esi, [esp+0x3C]
    c.esp = c.esp + 0x1Cu;  // 00467009 add esp, 0x1C
    c.ecx = c.esp + 0x4u;  // 0046700C lea ecx, [esp+0x04]
    W32(c.esi, c.eax);  // 00467010 mov [esi], eax
    W8(c.esp + 0x18u, uint8_t(0x2u));  // 00467012 mov byte ptr [esp+0x18], 0x02
    CallAt(c, 0x0011D640, 0x0046701C);  // 00467017 call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 0046701C lea ecx, [esp+0x08]
    W8(c.esp + 0x18u, uint8_t(0x1u));  // 00467020 mov byte ptr [esp+0x18], 0x01
    CallAt(c, 0x0011D640, 0x0046702A);  // 00467025 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 0046702A lea ecx, [esp+0x0C]
    W8(c.esp + 0x18u, uint8_t(0x0u));  // 0046702E mov byte ptr [esp+0x18], 0x00
    CallAt(c, 0x0011D640, 0x00467038);  // 00467033 call 0x0011D640
    c.ecx = c.esp + 0x24u;  // 00467038 lea ecx, [esp+0x24]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0046703C mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00467049);  // 00467044 call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 00467049 mov ecx, [esp+0x10]
    c.eax = c.esi;  // 0046704D mov eax, esi
    c.esi = Pop(c);  // 0046704F pop esi
    W32(c.fs_base, c.ecx);  // 00467050 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x18u;  // 00467057 add esp, 0x18
    return Ret(c);  // 0046705A ret
}

// BroLvl_oran_StaticByKey (00468580): (ecx key, eax out*, edx value) for the keys 0x3D02BA6A, 0x39402D4E, 0x8EE36DB4 and 0xCE6510D4 (the words at 0x8C64F0, 0x8C6508, 0x8C6514, 0x8C64FC): with out, *out and the result set to the word; without, the word set to value and value returned; other keys 0
void BroLvl_oran_StaticByKey(X86Context& c) {
    if (c.ecx <= 0x8EE36DB4u) {  // 00468586 jnbe 0x004685EB
        if (c.ecx != 0x8EE36DB4u) {  // 00468588 jz 0x004685D0
            if (c.ecx != 0x39402D4Eu) {  // 00468590 jz 0x004685B5
                if (c.ecx != 0x3D02BA6Au) goto loc_004685F3;  // 00468598 jnz 0x004685F3
                if (c.eax != 0) {  // 0046859C jz 0x004685AC
                    c.ecx = R32(0x8C64F0u);  // 0046859E mov ecx, [0x008C64F0]
                    W32(c.eax, c.ecx);  // 004685A4 mov [eax], ecx
                    c.eax = R32(0x8C64F0u);  // 004685A6 mov eax, [0x008C64F0]
                    return Ret(c);  // 004685AB ret
                }
                W32(0x8C64F0u, c.edx);  // 004685AC mov [0x008C64F0], edx
                c.eax = c.edx;  // 004685B2 mov eax, edx
                return Ret(c);  // 004685B4 ret
            }
            if (c.eax != 0) {  // 004685B7 jz 0x004685C7
                c.edx = R32(0x8C6508u);  // 004685B9 mov edx, [0x008C6508]
                W32(c.eax, c.edx);  // 004685BF mov [eax], edx
                c.eax = R32(0x8C6508u);  // 004685C1 mov eax, [0x008C6508]
                return Ret(c);  // 004685C6 ret
            }
            W32(0x8C6508u, c.edx);  // 004685C7 mov [0x008C6508], edx
            c.eax = c.edx;  // 004685CD mov eax, edx
            return Ret(c);  // 004685CF ret
        }
        if (c.eax != 0) {  // 004685D2 jz 0x004685E2
            c.ecx = R32(0x8C6514u);  // 004685D4 mov ecx, [0x008C6514]
            W32(c.eax, c.ecx);  // 004685DA mov [eax], ecx
            c.eax = R32(0x8C6514u);  // 004685DC mov eax, [0x008C6514]
            return Ret(c);  // 004685E1 ret
        }
        W32(0x8C6514u, c.edx);  // 004685E2 mov [0x008C6514], edx
        c.eax = c.edx;  // 004685E8 mov eax, edx
        return Ret(c);  // 004685EA ret
    }
    if (c.ecx == 0xCE6510D4u) goto loc_004685F6;  // 004685F1 jz 0x004685F6
loc_004685F3:
    c.eax = 0u;  // 004685F3 xor eax, eax
    return Ret(c);  // 004685F5 ret
loc_004685F6:
    if (c.eax != 0) {  // 004685F8 jz 0x00468608
        c.edx = R32(0x8C64FCu);  // 004685FA mov edx, [0x008C64FC]
        W32(c.eax, c.edx);  // 00468600 mov [eax], edx
        c.eax = R32(0x8C64FCu);  // 00468602 mov eax, [0x008C64FC]
        return Ret(c);  // 00468607 ret
    }
    W32(0x8C64FCu, c.edx);  // 00468608 mov [0x008C64FC], edx
    c.eax = c.edx;  // 0046860E mov eax, edx
    return Ret(c);  // 00468610 ret
}

// BroLvl_oran_EntHasNamedPart (0046A1D0): (i, ent, b) when i is below 17: the script interface's 0x922160 (ent, the i-th of 17 texts (0x7F49D4 .. 0x7F4948), b) is not 0; otherwise false
void BroLvl_oran_EntHasNamedPart(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x44u;  // 0046A1D0 sub esp, 0x44
    c.eax = R32(c.esp + 0x48u);  // 0046A1D3 mov eax, [esp+0x48]
    ua = c.eax; ub = 0x11u;
    W32(c.esp, 0x7F49D4u);  // 0046A1DA mov dword ptr [esp], 0x7F49D4
    W32(c.esp + 0x4u, 0x7F49C4u);  // 0046A1E1 mov dword ptr [esp+0x04], 0x7F49C4
    W32(c.esp + 0x8u, 0x7F49B0u);  // 0046A1E9 mov dword ptr [esp+0x08], 0x7F49B0
    W32(c.esp + 0xCu, 0x83A894u);  // 0046A1F1 mov dword ptr [esp+0x0C], 0x83A894
    W32(c.esp + 0x10u, 0x7F49A8u);  // 0046A1F9 mov dword ptr [esp+0x10], 0x7F49A8
    W32(c.esp + 0x14u, 0x7F8F00u);  // 0046A201 mov dword ptr [esp+0x14], 0x7F8F00
    W32(c.esp + 0x18u, 0x7F8EE8u);  // 0046A209 mov dword ptr [esp+0x18], 0x7F8EE8
    W32(c.esp + 0x1Cu, 0x7F8ECCu);  // 0046A211 mov dword ptr [esp+0x1C], 0x7F8ECC
    W32(c.esp + 0x20u, 0x7F8EB0u);  // 0046A219 mov dword ptr [esp+0x20], 0x7F8EB0
    W32(c.esp + 0x24u, 0x7F8E94u);  // 0046A221 mov dword ptr [esp+0x24], 0x7F8E94
    W32(c.esp + 0x28u, 0x7F8E78u);  // 0046A229 mov dword ptr [esp+0x28], 0x7F8E78
    W32(c.esp + 0x2Cu, 0x7F8E5Cu);  // 0046A231 mov dword ptr [esp+0x2C], 0x7F8E5C
    W32(c.esp + 0x30u, 0x7F499Cu);  // 0046A239 mov dword ptr [esp+0x30], 0x7F499C
    W32(c.esp + 0x34u, 0x7F4970u);  // 0046A241 mov dword ptr [esp+0x34], 0x7F4970
    W32(c.esp + 0x38u, 0x7F4960u);  // 0046A249 mov dword ptr [esp+0x38], 0x7F4960
    W32(c.esp + 0x3Cu, 0x7F4954u);  // 0046A251 mov dword ptr [esp+0x3C], 0x7F4954
    W32(c.esp + 0x40u, 0x7F4948u);  // 0046A259 mov dword ptr [esp+0x40], 0x7F4948
    if (int32_t(ua) < int32_t(ub)) {  // 0046A261 jnl 0x0046A283
        c.ecx = R32(c.esp + 0x50u);  // 0046A263 mov ecx, [esp+0x50]
        c.edx = R32(c.esp + c.eax * 4);  // 0046A267 mov edx, [esp+eax*4]
        c.eax = R32(c.esp + 0x4Cu);  // 0046A26A mov eax, [esp+0x4C]
        Push(c, c.ecx);  // 0046A26E push ecx
        Push(c, c.edx);  // 0046A26F push edx
        Push(c, c.eax);  // 0046A270 push eax
        CallAt(c, R32(0x922160u), 0x0046A277);  // 0046A271 call [0x00922160]
        c.esp = c.esp + 0xCu;  // 0046A277 add esp, 0x0C
        SetLow8(c.eax, (c.eax != 0) ? 1u : 0u);  // 0046A27C setnz al
        c.esp = c.esp + 0x44u;  // 0046A27F add esp, 0x44
        return Ret(c);  // 0046A282 ret
    }
    SetLow8(c.eax, 0u);  // 0046A283 xor al, al
    c.esp = c.esp + 0x44u;  // 0046A285 add esp, 0x44
    return Ret(c);  // 0046A288 ret
}

// BroLvl_oran_PlayerStrings (0046A930): the level object's (0x921D04) player (+0x7F8) given the strings of the texts at 0x7F88C0 and 0x839978 through the script interface's 0x9227C4 and the one at 0x7F88C0 through 0x9227E0; in an SEH frame, each string released
void BroLvl_oran_PlayerStrings(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0046A930 push 0xFFFFFFFF
    Push(c, 0x33F47Fu);  // 0046A932 push 0x33F47F
    c.eax = R32(c.fs_base);  // 0046A937 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0046A93D push eax
    W32(c.fs_base, c.esp);  // 0046A93E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0046A945 sub esp, 0x08
    Push(c, 0x7F88C0u);  // 0046A948 push 0x7F88C0
    c.ecx = c.esp + 0x4u;  // 0046A94D lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x0046A956);  // 0046A951 call 0x0011EB50
    c.eax = R32(0x921D04u);  // 0046A956 mov eax, [0x00921D04]
    c.eax = R32(c.eax + 0x7F8u);  // 0046A95B mov eax, [eax+0x7F8]
    c.ecx = c.esp;  // 0046A961 lea ecx, [esp]
    Push(c, c.ecx);  // 0046A964 push ecx
    Push(c, c.eax);  // 0046A965 push eax
    W32(c.esp + 0x18u, 0x0u);  // 0046A966 mov dword ptr [esp+0x18], 0x00
    CallAt(c, R32(0x9227C4u), 0x0046A974);  // 0046A96E call [0x009227C4]
    c.esp = c.esp + 0x8u;  // 0046A974 add esp, 0x08
    c.ecx = c.esp;  // 0046A977 lea ecx, [esp]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0046A97A mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0046A987);  // 0046A982 call 0x0011D640
    Push(c, 0x839978u);  // 0046A987 push 0x839978
    c.ecx = c.esp + 0x4u;  // 0046A98C lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x0046A995);  // 0046A990 call 0x0011EB50
    c.edx = R32(0x921D04u);  // 0046A995 mov edx, [0x00921D04]
    c.eax = R32(c.edx + 0x7F8u);  // 0046A99B mov eax, [edx+0x7F8]
    c.ecx = c.esp;  // 0046A9A1 lea ecx, [esp]
    Push(c, c.ecx);  // 0046A9A4 push ecx
    Push(c, c.eax);  // 0046A9A5 push eax
    W32(c.esp + 0x18u, 0x1u);  // 0046A9A6 mov dword ptr [esp+0x18], 0x01
    CallAt(c, R32(0x9227C4u), 0x0046A9B4);  // 0046A9AE call [0x009227C4]
    c.esp = c.esp + 0x8u;  // 0046A9B4 add esp, 0x08
    c.ecx = c.esp;  // 0046A9B7 lea ecx, [esp]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0046A9BA mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0046A9C7);  // 0046A9C2 call 0x0011D640
    Push(c, 0x7F88C0u);  // 0046A9C7 push 0x7F88C0
    c.ecx = c.esp + 0x8u;  // 0046A9CC lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0046A9D5);  // 0046A9D0 call 0x0011EB50
    c.edx = R32(0x921D04u);  // 0046A9D5 mov edx, [0x00921D04]
    c.eax = R32(c.edx + 0x7F8u);  // 0046A9DB mov eax, [edx+0x7F8]
    c.ecx = c.esp + 0x4u;  // 0046A9E1 lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 0046A9E5 push ecx
    Push(c, c.eax);  // 0046A9E6 push eax
    W32(c.esp + 0x18u, 0x2u);  // 0046A9E7 mov dword ptr [esp+0x18], 0x02
    CallAt(c, R32(0x9227E0u), 0x0046A9F5);  // 0046A9EF call [0x009227E0]
    c.esp = c.esp + 0x8u;  // 0046A9F5 add esp, 0x08
    c.ecx = c.esp + 0x4u;  // 0046A9F8 lea ecx, [esp+0x04]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0046A9FC mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0046AA09);  // 0046AA04 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0046AA09 mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 0046AA0D mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 0046AA14 add esp, 0x14
    return Ret(c);  // 0046AA17 ret
}

// BroLvl_oran_CallString3B8_7F9198 (0046C020): the strings of the texts at 0x7F9198 and 0x7F9190 (ScriptString_FromText) passed with 0.8 and 0 to ScrIface_CallString3B8 (the second one as a copy); in an SEH frame, both released
void BroLvl_oran_CallString3B8_7F9198(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0046C020 push 0xFFFFFFFF
    Push(c, 0x33F631u);  // 0046C022 push 0x33F631
    c.eax = R32(c.fs_base);  // 0046C027 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0046C02D push eax
    W32(c.fs_base, c.esp);  // 0046C02E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0046C035 sub esp, 0x0C
    Push(c, 0x7F9198u);  // 0046C038 push 0x7F9198
    c.ecx = c.esp + 0x8u;  // 0046C03D lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0046C046);  // 0046C041 call 0x0011EB50
    Push(c, 0x7F9190u);  // 0046C046 push 0x7F9190
    c.ecx = c.esp + 0x4u;  // 0046C04B lea ecx, [esp+0x04]
    W32(c.esp + 0x18u, 0x0u);  // 0046C04F mov dword ptr [esp+0x18], 0x00
    CallAt(c, 0x0011EB50, 0x0046C05C);  // 0046C057 call 0x0011EB50
    Push(c, 0x0u);  // 0046C05C push 0x00
    Push(c, c.ecx);  // 0046C05E push ecx
    c.eax = c.esp + 0x8u;  // 0046C05F lea eax, [esp+0x08]
    c.ecx = c.esp;  // 0046C063 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 0046C065 mov [esp+0x10], esp
    Push(c, c.eax);  // 0046C069 push eax
    W8(c.esp + 0x20u, uint8_t(0x1u));  // 0046C06A mov byte ptr [esp+0x20], 0x01
    CallAt(c, 0x0011D5E0, 0x0046C074);  // 0046C06F call 0x0011D5E0
    c.ecx = c.esp + 0xCu;  // 0046C074 lea ecx, [esp+0x0C]
    Push(c, 0x3F4CCCCDu);  // 0046C078 push 0x3F4CCCCD
    Push(c, c.ecx);  // 0046C07D push ecx
    CallAt(c, 0x0011B3D0, 0x0046C083);  // 0046C07E call 0x0011B3D0
    c.esp = c.esp + 0x10u;  // 0046C083 add esp, 0x10
    c.ecx = c.esp;  // 0046C086 lea ecx, [esp]
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 0046C089 mov byte ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D640, 0x0046C093);  // 0046C08E call 0x0011D640
    c.ecx = c.esp + 0x4u;  // 0046C093 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0046C097 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0046C0A4);  // 0046C09F call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 0046C0A4 mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 0046C0A8 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x18u;  // 0046C0AF add esp, 0x18
    return Ret(c);  // 0046C0B2 ret
}

// BroLvl_oran_CallString3B8_7F9250 (0046CC60): the strings of the texts at 0x7F9250 and 0x7F924C (ScriptString_FromText) passed with 1.5 and 0 to ScrIface_CallString3B8 (the second one as a copy); in an SEH frame, both released
void BroLvl_oran_CallString3B8_7F9250(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0046CC60 push 0xFFFFFFFF
    Push(c, 0x33F6DBu);  // 0046CC62 push 0x33F6DB
    c.eax = R32(c.fs_base);  // 0046CC67 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0046CC6D push eax
    W32(c.fs_base, c.esp);  // 0046CC6E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0046CC75 sub esp, 0x0C
    Push(c, 0x7F9250u);  // 0046CC78 push 0x7F9250
    c.ecx = c.esp + 0x8u;  // 0046CC7D lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0046CC86);  // 0046CC81 call 0x0011EB50
    Push(c, 0x7F924Cu);  // 0046CC86 push 0x7F924C
    c.ecx = c.esp + 0x4u;  // 0046CC8B lea ecx, [esp+0x04]
    W32(c.esp + 0x18u, 0x0u);  // 0046CC8F mov dword ptr [esp+0x18], 0x00
    CallAt(c, 0x0011EB50, 0x0046CC9C);  // 0046CC97 call 0x0011EB50
    Push(c, 0x0u);  // 0046CC9C push 0x00
    Push(c, c.ecx);  // 0046CC9E push ecx
    c.eax = c.esp + 0x8u;  // 0046CC9F lea eax, [esp+0x08]
    c.ecx = c.esp;  // 0046CCA3 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 0046CCA5 mov [esp+0x10], esp
    Push(c, c.eax);  // 0046CCA9 push eax
    W8(c.esp + 0x20u, uint8_t(0x1u));  // 0046CCAA mov byte ptr [esp+0x20], 0x01
    CallAt(c, 0x0011D5E0, 0x0046CCB4);  // 0046CCAF call 0x0011D5E0
    c.ecx = c.esp + 0xCu;  // 0046CCB4 lea ecx, [esp+0x0C]
    Push(c, 0x3FC00000u);  // 0046CCB8 push 0x3FC00000
    Push(c, c.ecx);  // 0046CCBD push ecx
    CallAt(c, 0x0011B3D0, 0x0046CCC3);  // 0046CCBE call 0x0011B3D0
    c.esp = c.esp + 0x10u;  // 0046CCC3 add esp, 0x10
    c.ecx = c.esp;  // 0046CCC6 lea ecx, [esp]
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 0046CCC9 mov byte ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D640, 0x0046CCD3);  // 0046CCCE call 0x0011D640
    c.ecx = c.esp + 0x4u;  // 0046CCD3 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0046CCD7 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0046CCE4);  // 0046CCDF call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 0046CCE4 mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 0046CCE8 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x18u;  // 0046CCEF add esp, 0x18
    return Ret(c);  // 0046CCF2 ret
}

// BroLvl_oran_SetFieldB8826C68ByKind (0046EAB0): (ent, kind) the entity's field B8826C68 (ScrField_Default_B8826C68) set to the word at 0x921D20 for kind 0x3808A5, at 0x8C6280 for 0x6279A34, at 0x8C6284 for 0xC0C70454, else at 0x922EC0
void BroLvl_oran_SetFieldB8826C68ByKind(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x8u);  // 0046EAB0 mov eax, [esp+0x08]
    ua = c.eax; ub = 0x3808A5u;
    Push(c, c.esi);  // 0046EAB9 push esi
    c.esi = R32(0x922EC0u);  // 0046EABA mov esi, [0x00922EC0]
    if (ua == ub) {  // 0046EAC0 jnz 0x0046EADD
        c.esi = R32(0x921D20u);  // 0046EAC2 mov esi, [0x00921D20]
        Push(c, c.ecx);  // 0046EAC8 push ecx
        c.ecx = R32(c.esp + 0xCu);  // 0046EAC9 mov ecx, [esp+0x0C]
        c.eax = c.esp;  // 0046EACD mov eax, esp
        W32(c.eax, c.ecx);  // 0046EACF mov [eax], ecx
        CallAt(c, 0x0012B8D0, 0x0046EAD6);  // 0046EAD1 call 0x0012B8D0
        c.esp = c.esp + 0x4u;  // 0046EAD6 add esp, 0x04
        W32(c.eax, c.esi);  // 0046EAD9 mov [eax], esi
        c.esi = Pop(c);  // 0046EADB pop esi
        return Ret(c);  // 0046EADC ret
    }
    if (c.eax == 0x6279A34u) {  // 0046EAE2 jnz 0x0046EAFF
        c.esi = R32(0x8C6280u);  // 0046EAE4 mov esi, [0x008C6280]
        Push(c, c.ecx);  // 0046EAEA push ecx
        c.ecx = R32(c.esp + 0xCu);  // 0046EAEB mov ecx, [esp+0x0C]
        c.eax = c.esp;  // 0046EAEF mov eax, esp
        W32(c.eax, c.ecx);  // 0046EAF1 mov [eax], ecx
        CallAt(c, 0x0012B8D0, 0x0046EAF8);  // 0046EAF3 call 0x0012B8D0
        c.esp = c.esp + 0x4u;  // 0046EAF8 add esp, 0x04
        W32(c.eax, c.esi);  // 0046EAFB mov [eax], esi
        c.esi = Pop(c);  // 0046EAFD pop esi
        return Ret(c);  // 0046EAFE ret
    }
    if (c.eax == 0xC0C70454u) {  // 0046EB04 jnz 0x0046EB0C
        c.esi = R32(0x8C6284u);  // 0046EB06 mov esi, [0x008C6284]
    }
    Push(c, c.ecx);  // 0046EB0C push ecx
    c.ecx = R32(c.esp + 0xCu);  // 0046EB0D mov ecx, [esp+0x0C]
    c.eax = c.esp;  // 0046EB11 mov eax, esp
    W32(c.eax, c.ecx);  // 0046EB13 mov [eax], ecx
    CallAt(c, 0x0012B8D0, 0x0046EB1A);  // 0046EB15 call 0x0012B8D0
    c.esp = c.esp + 0x4u;  // 0046EB1A add esp, 0x04
    W32(c.eax, c.esi);  // 0046EB1D mov [eax], esi
    c.esi = Pop(c);  // 0046EB1F pop esi
    return Ret(c);  // 0046EB20 ret
}

// BroLvl_oran_Call466EA0_Zero2 (0046EB30): (out, name string by value) 0x466EA0 (out, a copy of the name, two zero vectors); in an SEH frame, the name released; out returned
void BroLvl_oran_Call466EA0_Zero2(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0046EB30 push 0xFFFFFFFF
    Push(c, 0x33F947u);  // 0046EB32 push 0x33F947
    c.eax = R32(c.fs_base);  // 0046EB37 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0046EB3D push eax
    W32(c.fs_base, c.esp);  // 0046EB3E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 0046EB45 sub esp, 0x10
    Push(c, c.esi);  // 0046EB48 push esi
    c.xmm[0] = X86Xmm{};  // 0046EB49 xorps xmm0, xmm0
    c.esp = c.esp - 0xCu;  // 0046EB4C sub esp, 0x0C
    c.eax = c.esp;  // 0046EB4F mov eax, esp
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0046EB51 movss [esp+0x14], xmm0
    c.ecx = R32(c.esp + 0x14u);  // 0046EB57 mov ecx, [esp+0x14]
    W32(c.eax, c.ecx);  // 0046EB5B mov [eax], ecx
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0046EB5D movss [esp+0x18], xmm0
    c.edx = R32(c.esp + 0x18u);  // 0046EB63 mov edx, [esp+0x18]
    W32(c.eax + 0x4u, c.edx);  // 0046EB67 mov [eax+0x04], edx
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0046EB6A movss [esp+0x1C], xmm0
    c.ecx = R32(c.esp + 0x1Cu);  // 0046EB70 mov ecx, [esp+0x1C]
    W32(c.eax + 0x8u, c.ecx);  // 0046EB74 mov [eax+0x08], ecx
    c.esp = c.esp - 0xCu;  // 0046EB77 sub esp, 0x0C
    c.edx = c.esp;  // 0046EB7A mov edx, esp
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0046EB7C movss [esp+0x20], xmm0
    c.eax = R32(c.esp + 0x20u);  // 0046EB82 mov eax, [esp+0x20]
    W32(c.edx, c.eax);  // 0046EB86 mov [edx], eax
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0046EB88 movss [esp+0x24], xmm0
    c.ecx = R32(c.esp + 0x24u);  // 0046EB8E mov ecx, [esp+0x24]
    W32(c.edx + 0x4u, c.ecx);  // 0046EB92 mov [edx+0x04], ecx
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0046EB95 movss [esp+0x28], xmm0
    c.eax = R32(c.esp + 0x28u);  // 0046EB9B mov eax, [esp+0x28]
    Push(c, c.ecx);  // 0046EB9F push ecx
    W32(c.edx + 0x8u, c.eax);  // 0046EBA0 mov [edx+0x08], eax
    c.edx = c.esp + 0x44u;  // 0046EBA3 lea edx, [esp+0x44]
    c.ecx = c.esp;  // 0046EBA7 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0046EBA9 mov [esp+0x20], esp
    Push(c, c.edx);  // 0046EBAD push edx
    W32(c.esp + 0x3Cu, 0x0u);  // 0046EBAE mov dword ptr [esp+0x3C], 0x00
    CallAt(c, 0x0011D5E0, 0x0046EBBB);  // 0046EBB6 call 0x0011D5E0
    c.esi = R32(c.esp + 0x40u);  // 0046EBBB mov esi, [esp+0x40]
    Push(c, c.esi);  // 0046EBBF push esi
    CallAt(c, 0x00466EA0, 0x0046EBC5);  // 0046EBC0 call 0x00466EA0
    c.esp = c.esp + 0x20u;  // 0046EBC5 add esp, 0x20
    c.ecx = c.esp + 0x28u;  // 0046EBC8 lea ecx, [esp+0x28]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 0046EBCC mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0046EBD9);  // 0046EBD4 call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 0046EBD9 mov ecx, [esp+0x14]
    c.eax = c.esi;  // 0046EBDD mov eax, esi
    W32(c.fs_base, c.ecx);  // 0046EBDF mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0046EBE6 pop esi
    c.esp = c.esp + 0x1Cu;  // 0046EBE7 add esp, 0x1C
    return Ret(c);  // 0046EBEA ret
}

// BroLvl_oran_Call466EA0_Zero (0046EBF0): (out, name string by value, x, y, z) 0x466EA0 (out, a copy of the name, the vector (x, y, z), the zero vector); in an SEH frame, the name released; out returned
void BroLvl_oran_Call466EA0_Zero(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0046EBF0 push 0xFFFFFFFF
    Push(c, 0x33F959u);  // 0046EBF2 push 0x33F959
    c.eax = R32(c.fs_base);  // 0046EBF7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0046EBFD push eax
    W32(c.fs_base, c.esp);  // 0046EBFE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0046EC05 sub esp, 0x0C
    Push(c, c.esi);  // 0046EC08 push esi
    c.xmm[0] = X86Xmm{};  // 0046EC09 xorps xmm0, xmm0
    c.esp = c.esp - 0xCu;  // 0046EC0C sub esp, 0x0C
    c.eax = c.esp;  // 0046EC0F mov eax, esp
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0046EC11 movss [esp+0x10], xmm0
    c.ecx = R32(c.esp + 0x10u);  // 0046EC17 mov ecx, [esp+0x10]
    W32(c.eax, c.ecx);  // 0046EC1B mov [eax], ecx
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0046EC1D movss [esp+0x14], xmm0
    c.edx = R32(c.esp + 0x14u);  // 0046EC23 mov edx, [esp+0x14]
    W32(c.eax + 0x4u, c.edx);  // 0046EC27 mov [eax+0x04], edx
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0046EC2A movss [esp+0x18], xmm0
    c.ecx = R32(c.esp + 0x18u);  // 0046EC30 mov ecx, [esp+0x18]
    W32(c.eax + 0x8u, c.ecx);  // 0046EC34 mov [eax+0x08], ecx
    c.eax = R32(c.esp + 0x34u);  // 0046EC37 mov eax, [esp+0x34]
    c.ecx = R32(c.esp + 0x38u);  // 0046EC3B mov ecx, [esp+0x38]
    c.esp = c.esp - 0xCu;  // 0046EC3F sub esp, 0x0C
    c.edx = c.esp;  // 0046EC42 mov edx, esp
    W32(c.edx, c.eax);  // 0046EC44 mov [edx], eax
    c.eax = R32(c.esp + 0x48u);  // 0046EC46 mov eax, [esp+0x48]
    W32(c.edx + 0x4u, c.ecx);  // 0046EC4A mov [edx+0x04], ecx
    Push(c, c.ecx);  // 0046EC4D push ecx
    W32(c.edx + 0x8u, c.eax);  // 0046EC4E mov [edx+0x08], eax
    c.edx = c.esp + 0x40u;  // 0046EC51 lea edx, [esp+0x40]
    c.ecx = c.esp;  // 0046EC55 mov ecx, esp
    W32(c.esp + 0x44u, c.esp);  // 0046EC57 mov [esp+0x44], esp
    Push(c, c.edx);  // 0046EC5B push edx
    W32(c.esp + 0x38u, 0x0u);  // 0046EC5C mov dword ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D5E0, 0x0046EC69);  // 0046EC64 call 0x0011D5E0
    c.esi = R32(c.esp + 0x3Cu);  // 0046EC69 mov esi, [esp+0x3C]
    Push(c, c.esi);  // 0046EC6D push esi
    CallAt(c, 0x00466EA0, 0x0046EC73);  // 0046EC6E call 0x00466EA0
    c.esp = c.esp + 0x20u;  // 0046EC73 add esp, 0x20
    c.ecx = c.esp + 0x24u;  // 0046EC76 lea ecx, [esp+0x24]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0046EC7A mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0046EC87);  // 0046EC82 call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 0046EC87 mov ecx, [esp+0x10]
    c.eax = c.esi;  // 0046EC8B mov eax, esi
    W32(c.fs_base, c.ecx);  // 0046EC8D mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0046EC94 pop esi
    c.esp = c.esp + 0x18u;  // 0046EC95 add esp, 0x18
    return Ret(c);  // 0046EC98 ret
}

// BroLvl_oran_Call466F80_Zero2 (0046ECA0): (out, name string by value) 0x466F80 (out, a copy of the name, two zero vectors); in an SEH frame, the name released; out returned
void BroLvl_oran_Call466F80_Zero2(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0046ECA0 push 0xFFFFFFFF
    Push(c, 0x33F96Bu);  // 0046ECA2 push 0x33F96B
    c.eax = R32(c.fs_base);  // 0046ECA7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0046ECAD push eax
    W32(c.fs_base, c.esp);  // 0046ECAE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 0046ECB5 sub esp, 0x10
    Push(c, c.esi);  // 0046ECB8 push esi
    c.xmm[0] = X86Xmm{};  // 0046ECB9 xorps xmm0, xmm0
    c.esp = c.esp - 0xCu;  // 0046ECBC sub esp, 0x0C
    c.eax = c.esp;  // 0046ECBF mov eax, esp
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0046ECC1 movss [esp+0x14], xmm0
    c.ecx = R32(c.esp + 0x14u);  // 0046ECC7 mov ecx, [esp+0x14]
    W32(c.eax, c.ecx);  // 0046ECCB mov [eax], ecx
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0046ECCD movss [esp+0x18], xmm0
    c.edx = R32(c.esp + 0x18u);  // 0046ECD3 mov edx, [esp+0x18]
    W32(c.eax + 0x4u, c.edx);  // 0046ECD7 mov [eax+0x04], edx
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0046ECDA movss [esp+0x1C], xmm0
    c.ecx = R32(c.esp + 0x1Cu);  // 0046ECE0 mov ecx, [esp+0x1C]
    W32(c.eax + 0x8u, c.ecx);  // 0046ECE4 mov [eax+0x08], ecx
    c.esp = c.esp - 0xCu;  // 0046ECE7 sub esp, 0x0C
    c.edx = c.esp;  // 0046ECEA mov edx, esp
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0046ECEC movss [esp+0x20], xmm0
    c.eax = R32(c.esp + 0x20u);  // 0046ECF2 mov eax, [esp+0x20]
    W32(c.edx, c.eax);  // 0046ECF6 mov [edx], eax
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0046ECF8 movss [esp+0x24], xmm0
    c.ecx = R32(c.esp + 0x24u);  // 0046ECFE mov ecx, [esp+0x24]
    W32(c.edx + 0x4u, c.ecx);  // 0046ED02 mov [edx+0x04], ecx
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0046ED05 movss [esp+0x28], xmm0
    c.eax = R32(c.esp + 0x28u);  // 0046ED0B mov eax, [esp+0x28]
    Push(c, c.ecx);  // 0046ED0F push ecx
    W32(c.edx + 0x8u, c.eax);  // 0046ED10 mov [edx+0x08], eax
    c.edx = c.esp + 0x44u;  // 0046ED13 lea edx, [esp+0x44]
    c.ecx = c.esp;  // 0046ED17 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0046ED19 mov [esp+0x20], esp
    Push(c, c.edx);  // 0046ED1D push edx
    W32(c.esp + 0x3Cu, 0x0u);  // 0046ED1E mov dword ptr [esp+0x3C], 0x00
    CallAt(c, 0x0011D5E0, 0x0046ED2B);  // 0046ED26 call 0x0011D5E0
    c.esi = R32(c.esp + 0x40u);  // 0046ED2B mov esi, [esp+0x40]
    Push(c, c.esi);  // 0046ED2F push esi
    CallAt(c, 0x00466F80, 0x0046ED35);  // 0046ED30 call 0x00466F80
    c.esp = c.esp + 0x20u;  // 0046ED35 add esp, 0x20
    c.ecx = c.esp + 0x28u;  // 0046ED38 lea ecx, [esp+0x28]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 0046ED3C mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0046ED49);  // 0046ED44 call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 0046ED49 mov ecx, [esp+0x14]
    c.eax = c.esi;  // 0046ED4D mov eax, esi
    W32(c.fs_base, c.ecx);  // 0046ED4F mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0046ED56 pop esi
    c.esp = c.esp + 0x1Cu;  // 0046ED57 add esp, 0x1C
    return Ret(c);  // 0046ED5A ret
}

// BroLvl_oran_Call466F80_Zero (0046ED60): (out, name string by value, x, y, z) 0x466F80 (out, a copy of the name, the vector (x, y, z), the zero vector); in an SEH frame, the name released; out returned
void BroLvl_oran_Call466F80_Zero(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0046ED60 push 0xFFFFFFFF
    Push(c, 0x33F97Du);  // 0046ED62 push 0x33F97D
    c.eax = R32(c.fs_base);  // 0046ED67 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0046ED6D push eax
    W32(c.fs_base, c.esp);  // 0046ED6E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0046ED75 sub esp, 0x0C
    Push(c, c.esi);  // 0046ED78 push esi
    c.xmm[0] = X86Xmm{};  // 0046ED79 xorps xmm0, xmm0
    c.esp = c.esp - 0xCu;  // 0046ED7C sub esp, 0x0C
    c.eax = c.esp;  // 0046ED7F mov eax, esp
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0046ED81 movss [esp+0x10], xmm0
    c.ecx = R32(c.esp + 0x10u);  // 0046ED87 mov ecx, [esp+0x10]
    W32(c.eax, c.ecx);  // 0046ED8B mov [eax], ecx
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0046ED8D movss [esp+0x14], xmm0
    c.edx = R32(c.esp + 0x14u);  // 0046ED93 mov edx, [esp+0x14]
    W32(c.eax + 0x4u, c.edx);  // 0046ED97 mov [eax+0x04], edx
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0046ED9A movss [esp+0x18], xmm0
    c.ecx = R32(c.esp + 0x18u);  // 0046EDA0 mov ecx, [esp+0x18]
    W32(c.eax + 0x8u, c.ecx);  // 0046EDA4 mov [eax+0x08], ecx
    c.eax = R32(c.esp + 0x34u);  // 0046EDA7 mov eax, [esp+0x34]
    c.ecx = R32(c.esp + 0x38u);  // 0046EDAB mov ecx, [esp+0x38]
    c.esp = c.esp - 0xCu;  // 0046EDAF sub esp, 0x0C
    c.edx = c.esp;  // 0046EDB2 mov edx, esp
    W32(c.edx, c.eax);  // 0046EDB4 mov [edx], eax
    c.eax = R32(c.esp + 0x48u);  // 0046EDB6 mov eax, [esp+0x48]
    W32(c.edx + 0x4u, c.ecx);  // 0046EDBA mov [edx+0x04], ecx
    Push(c, c.ecx);  // 0046EDBD push ecx
    W32(c.edx + 0x8u, c.eax);  // 0046EDBE mov [edx+0x08], eax
    c.edx = c.esp + 0x40u;  // 0046EDC1 lea edx, [esp+0x40]
    c.ecx = c.esp;  // 0046EDC5 mov ecx, esp
    W32(c.esp + 0x44u, c.esp);  // 0046EDC7 mov [esp+0x44], esp
    Push(c, c.edx);  // 0046EDCB push edx
    W32(c.esp + 0x38u, 0x0u);  // 0046EDCC mov dword ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D5E0, 0x0046EDD9);  // 0046EDD4 call 0x0011D5E0
    c.esi = R32(c.esp + 0x3Cu);  // 0046EDD9 mov esi, [esp+0x3C]
    Push(c, c.esi);  // 0046EDDD push esi
    CallAt(c, 0x00466F80, 0x0046EDE3);  // 0046EDDE call 0x00466F80
    c.esp = c.esp + 0x20u;  // 0046EDE3 add esp, 0x20
    c.ecx = c.esp + 0x24u;  // 0046EDE6 lea ecx, [esp+0x24]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0046EDEA mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0046EDF7);  // 0046EDF2 call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 0046EDF7 mov ecx, [esp+0x10]
    c.eax = c.esi;  // 0046EDFB mov eax, esi
    W32(c.fs_base, c.ecx);  // 0046EDFD mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0046EE04 pop esi
    c.esp = c.esp + 0x18u;  // 0046EE05 add esp, 0x18
    return Ret(c);  // 0046EE08 ret
}

// BroLvl_oran_EntFlag6E4EE086 (004705B0): (esi out, ent) *out = whether the entity is valid (the script interface's 0x922214), has a key table (0x11DB20) and the table's entry 6E4EE086 (ScriptKeyTable_Find, else the byte at 0x922ED0) is not 0; out returned
void BroLvl_oran_EntFlag6E4EE086(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.edi);  // 004705B0 push edi
    c.edi = R32(c.esp + 0x8u);  // 004705B1 mov edi, [esp+0x08]
    Push(c, c.edi);  // 004705B5 push edi
    CallAt(c, R32(0x922214u), 0x004705BC);  // 004705B6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004705BC add esp, 0x04
    if (c.eax != 0) {  // 004705C1 jz 0x004705D0
        Push(c, c.edi);  // 004705C3 push edi
        CallAt(c, 0x0011DB20, 0x004705C9);  // 004705C4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 004705C9 add esp, 0x04
        if (c.eax != 0) goto loc_004705D7;  // 004705CE jnz 0x004705D7
    }
    W8(c.esi, uint8_t(0x0u));  // 004705D0 mov byte ptr [esi], 0x00
    c.eax = c.esi;  // 004705D3 mov eax, esi
    c.edi = Pop(c);  // 004705D5 pop edi
    return Ret(c);  // 004705D6 ret
loc_004705D7:
    Push(c, 0x6E4EE086u);  // 004705D7 push 0x6E4EE086
    c.ecx = c.eax;  // 004705DC mov ecx, eax
    CallAt(c, 0x0011DB70, 0x004705E3);  // 004705DE call 0x0011DB70
    ua = c.eax;
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 004705E5 mov cl, byte ptr [0x00922ED0]
    if (ua != 0) {  // 004705EB jz 0x004705FA
        SetLow8(c.eax, uint32_t(R8(c.eax)));  // 004705ED mov al, byte ptr [eax]
        SetLow8(c.eax, ((c.eax & 0xFF) != (c.ecx & 0xFF)) ? 1u : 0u);  // 004705F1 setnz al
        W8(c.esi, uint8_t((c.eax & 0xFF)));  // 004705F4 mov byte ptr [esi], al
        c.eax = c.esi;  // 004705F6 mov eax, esi
        c.edi = Pop(c);  // 004705F8 pop edi
        return Ret(c);  // 004705F9 ret
    }
    SetLow8(c.eax, (c.ecx & 0xFF));  // 004705FA mov al, cl
    SetLow8(c.eax, ((c.eax & 0xFF) != (c.ecx & 0xFF)) ? 1u : 0u);  // 004705FE setnz al
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 00470601 mov byte ptr [esi], al
    c.eax = c.esi;  // 00470603 mov eax, esi
    c.edi = Pop(c);  // 00470605 pop edi
    return Ret(c);  // 00470606 ret
}

// BroLvl_oran_MarkEnt44AF95A3 (00472C30): (ent) the text at 0x7F9A5C hashed (Scr_HashName), the script interface's 0x9221C0 (ent, 0x6730AE8, the hash); the entry 44AF95A3 of the entity's key table (0x11DB20, or the default table 0x922E94) set to 1 (ScriptKeyTable_Find, or KeyTable_Set with the byte at 0x922ED0 when missing)
void BroLvl_oran_MarkEnt44AF95A3(X86Context& c) {
    Push(c, c.ecx);  // 00472C30 push ecx
    Push(c, c.esi);  // 00472C31 push esi
    c.eax = c.esp + 0x4u;  // 00472C32 lea eax, [esp+0x04]
    Push(c, 0x7F9A5Cu);  // 00472C36 push 0x7F9A5C
    Push(c, c.eax);  // 00472C3B push eax
    CallAt(c, 0x0011D890, 0x00472C41);  // 00472C3C call 0x0011D890
    c.eax = R32(c.eax);  // 00472C41 mov eax, [eax]
    c.esi = R32(c.esp + 0x14u);  // 00472C43 mov esi, [esp+0x14]
    Push(c, c.eax);  // 00472C47 push eax
    Push(c, 0x6730AE8u);  // 00472C48 push 0x6730AE8
    Push(c, c.esi);  // 00472C4D push esi
    CallAt(c, R32(0x9221C0u), 0x00472C54);  // 00472C4E call [0x009221C0]
    Push(c, c.esi);  // 00472C54 push esi
    CallAt(c, 0x0011DB20, 0x00472C5A);  // 00472C55 call 0x0011DB20
    c.esi = c.eax;  // 00472C5A mov esi, eax
    c.esp = c.esp + 0x18u;  // 00472C5C add esp, 0x18
    if (c.esi == 0) {  // 00472C61 jnz 0x00472C68
        c.esi = 0x922E94u;  // 00472C63 mov esi, 0x922E94
    }
    Push(c, 0x44AF95A3u);  // 00472C68 push 0x44AF95A3
    c.ecx = c.esi;  // 00472C6D mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00472C74);  // 00472C6F call 0x0011DB70
    if (c.eax == 0) {  // 00472C76 jnz 0x00472C93
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00472C78 mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0xCu, uint8_t((c.ecx & 0xFF)));  // 00472C7E mov byte ptr [esp+0x0C], cl
        c.edx = R32(c.esp + 0xCu);  // 00472C82 mov edx, [esp+0x0C]
        Push(c, c.edx);  // 00472C86 push edx
        Push(c, 0x44AF95A3u);  // 00472C87 push 0x44AF95A3
        c.ecx = c.esi;  // 00472C8C mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00472C93);  // 00472C8E call 0x0011EA10
    }
    W8(c.eax, uint8_t(0x1u));  // 00472C93 mov byte ptr [eax], 0x01
    c.esi = Pop(c);  // 00472C96 pop esi
    c.ecx = Pop(c);  // 00472C97 pop ecx
    return Ret(c);  // 00472C98 ret
}

// BroLvl_oran_NamedEntCall922880 (0047CF60): (name string by value) the entity the name gives (0x47CCC0 on a copy of the name), when valid (the script interface's 0x922214), passed to the script interface's 0x922880; in an SEH frame, the name released
void BroLvl_oran_NamedEntCall922880(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0047CF60 push 0xFFFFFFFF
    Push(c, 0x34089Eu);  // 0047CF62 push 0x34089E
    c.eax = R32(c.fs_base);  // 0047CF67 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0047CF6D push eax
    W32(c.fs_base, c.esp);  // 0047CF6E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0047CF75 push ecx
    Push(c, c.esi);  // 0047CF76 push esi
    Push(c, c.ecx);  // 0047CF77 push ecx
    c.eax = c.esp + 0x1Cu;  // 0047CF78 lea eax, [esp+0x1C]
    c.ecx = c.esp;  // 0047CF7C mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0047CF7E mov [esp+0x08], esp
    Push(c, c.eax);  // 0047CF82 push eax
    W32(c.esp + 0x18u, 0x0u);  // 0047CF83 mov dword ptr [esp+0x18], 0x00
    CallAt(c, 0x0011D5E0, 0x0047CF90);  // 0047CF8B call 0x0011D5E0
    c.ecx = c.esp + 0x8u;  // 0047CF90 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0047CF94 push ecx
    CallAt(c, 0x0047CCC0, 0x0047CF9A);  // 0047CF95 call 0x0047CCC0
    c.esi = R32(c.esp + 0xCu);  // 0047CF9A mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0047CF9E push esi
    CallAt(c, R32(0x922214u), 0x0047CFA5);  // 0047CF9F call [0x00922214]
    c.esp = c.esp + 0xCu;  // 0047CFA5 add esp, 0x0C
    if (c.eax != 0) {  // 0047CFAA jz 0x0047CFB6
        Push(c, c.esi);  // 0047CFAC push esi
        CallAt(c, R32(0x922880u), 0x0047CFB3);  // 0047CFAD call [0x00922880]
        c.esp = c.esp + 0x4u;  // 0047CFB3 add esp, 0x04
    }
    c.ecx = c.esp + 0x18u;  // 0047CFB6 lea ecx, [esp+0x18]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0047CFBA mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0047CFC7);  // 0047CFC2 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0047CFC7 mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 0047CFCB mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0047CFD2 pop esi
    c.esp = c.esp + 0x10u;  // 0047CFD3 add esp, 0x10
    return Ret(c);  // 0047CFD6 ret
}

// BroLvl_oran_NamedEntCall922890 (0047CFE0): (name string by value, a, b) the entity the name gives (0x47CCC0 on a copy of the name), when valid (the script interface's 0x922214), passed with a and b to the script interface's 0x922890; in an SEH frame, the name released
void BroLvl_oran_NamedEntCall922890(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0047CFE0 push 0xFFFFFFFF
    Push(c, 0x3408B0u);  // 0047CFE2 push 0x3408B0
    c.eax = R32(c.fs_base);  // 0047CFE7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0047CFED push eax
    W32(c.fs_base, c.esp);  // 0047CFEE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0047CFF5 push ecx
    Push(c, c.esi);  // 0047CFF6 push esi
    Push(c, c.ecx);  // 0047CFF7 push ecx
    c.eax = c.esp + 0x1Cu;  // 0047CFF8 lea eax, [esp+0x1C]
    c.ecx = c.esp;  // 0047CFFC mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0047CFFE mov [esp+0x08], esp
    Push(c, c.eax);  // 0047D002 push eax
    W32(c.esp + 0x18u, 0x0u);  // 0047D003 mov dword ptr [esp+0x18], 0x00
    CallAt(c, 0x0011D5E0, 0x0047D010);  // 0047D00B call 0x0011D5E0
    c.ecx = c.esp + 0x8u;  // 0047D010 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0047D014 push ecx
    CallAt(c, 0x0047CCC0, 0x0047D01A);  // 0047D015 call 0x0047CCC0
    c.esi = R32(c.esp + 0xCu);  // 0047D01A mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0047D01E push esi
    CallAt(c, R32(0x922214u), 0x0047D025);  // 0047D01F call [0x00922214]
    c.esp = c.esp + 0xCu;  // 0047D025 add esp, 0x0C
    if (c.eax != 0) {  // 0047D02A jz 0x0047D040
        c.edx = R32(c.esp + 0x20u);  // 0047D02C mov edx, [esp+0x20]
        c.eax = R32(c.esp + 0x1Cu);  // 0047D030 mov eax, [esp+0x1C]
        Push(c, c.edx);  // 0047D034 push edx
        Push(c, c.eax);  // 0047D035 push eax
        Push(c, c.esi);  // 0047D036 push esi
        CallAt(c, R32(0x922890u), 0x0047D03D);  // 0047D037 call [0x00922890]
        c.esp = c.esp + 0xCu;  // 0047D03D add esp, 0x0C
    }
    c.ecx = c.esp + 0x18u;  // 0047D040 lea ecx, [esp+0x18]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0047D044 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0047D051);  // 0047D04C call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0047D051 mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 0047D055 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0047D05C pop esi
    c.esp = c.esp + 0x10u;  // 0047D05D add esp, 0x10
    return Ret(c);  // 0047D060 ret
}

// BroLvl_oran_NamedEntCall922894 (0047D070): (name string by value, a) the entity the name gives (0x47CCC0 on a copy of the name), when valid (the script interface's 0x922214), passed with a to the script interface's 0x922894; in an SEH frame, the name released
void BroLvl_oran_NamedEntCall922894(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0047D070 push 0xFFFFFFFF
    Push(c, 0x3408C2u);  // 0047D072 push 0x3408C2
    c.eax = R32(c.fs_base);  // 0047D077 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0047D07D push eax
    W32(c.fs_base, c.esp);  // 0047D07E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0047D085 push ecx
    Push(c, c.esi);  // 0047D086 push esi
    Push(c, c.ecx);  // 0047D087 push ecx
    c.eax = c.esp + 0x1Cu;  // 0047D088 lea eax, [esp+0x1C]
    c.ecx = c.esp;  // 0047D08C mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0047D08E mov [esp+0x08], esp
    Push(c, c.eax);  // 0047D092 push eax
    W32(c.esp + 0x18u, 0x0u);  // 0047D093 mov dword ptr [esp+0x18], 0x00
    CallAt(c, 0x0011D5E0, 0x0047D0A0);  // 0047D09B call 0x0011D5E0
    c.ecx = c.esp + 0x8u;  // 0047D0A0 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0047D0A4 push ecx
    CallAt(c, 0x0047CCC0, 0x0047D0AA);  // 0047D0A5 call 0x0047CCC0
    c.esi = R32(c.esp + 0xCu);  // 0047D0AA mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0047D0AE push esi
    CallAt(c, R32(0x922214u), 0x0047D0B5);  // 0047D0AF call [0x00922214]
    c.esp = c.esp + 0xCu;  // 0047D0B5 add esp, 0x0C
    if (c.eax != 0) {  // 0047D0BA jz 0x0047D0CB
        c.edx = R32(c.esp + 0x1Cu);  // 0047D0BC mov edx, [esp+0x1C]
        Push(c, c.edx);  // 0047D0C0 push edx
        Push(c, c.esi);  // 0047D0C1 push esi
        CallAt(c, R32(0x922894u), 0x0047D0C8);  // 0047D0C2 call [0x00922894]
        c.esp = c.esp + 0x8u;  // 0047D0C8 add esp, 0x08
    }
    c.ecx = c.esp + 0x18u;  // 0047D0CB lea ecx, [esp+0x18]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0047D0CF mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0047D0DC);  // 0047D0D7 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0047D0DC mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 0047D0E0 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0047D0E7 pop esi
    c.esp = c.esp + 0x10u;  // 0047D0E8 add esp, 0x10
    return Ret(c);  // 0047D0EB ret
}

// BroLvl_oran_StartThread4742A0 (0047D7A0): (a, b) a thread of 0x4742A0 started on the level object's (0x921D04) entity (+4) with a, b, 3, 2, 1 and 0 (Scr_StartThread_ent_ent_hash_str_ent_ent_b_ORAN); in an SEH frame, the string argument released
void BroLvl_oran_StartThread4742A0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0047D7A0 push 0xFFFFFFFF
    Push(c, 0x340920u);  // 0047D7A2 push 0x340920
    c.eax = R32(c.fs_base);  // 0047D7A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0047D7AD push eax
    W32(c.fs_base, c.esp);  // 0047D7AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 0047D7B5 sub esp, 0x14
    c.eax = R32(0x921D04u);  // 0047D7B8 mov eax, [0x00921D04]
    c.edx = 0u;  // 0047D7BD xor edx, edx
    ua = c.eax; ub = c.edx;
    W32(c.esp + 0x1Cu, c.edx);  // 0047D7C1 mov [esp+0x1C], edx
    if (ua != ub) {  // 0047D7C5 jz 0x0047D7CC
        c.eax = c.eax + 0x4u;  // 0047D7C7 add eax, 0x04
        goto loc_0047D7CE;  // 0047D7CA jmp 0x0047D7CE
    }
    c.eax = 0u;  // 0047D7CC xor eax, eax
loc_0047D7CE:
    c.eax = R32(c.eax);  // 0047D7CE mov eax, [eax]
    c.ecx = c.esp;  // 0047D7D0 lea ecx, [esp]
    Push(c, c.ecx);  // 0047D7D3 push ecx
    c.ecx = c.esp + 0x8u;  // 0047D7D4 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0047D7D8 push ecx
    c.ecx = c.esp + 0x10u;  // 0047D7D9 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0047D7DD push ecx
    c.ecx = c.esp + 0x18u;  // 0047D7DE lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0047D7E2 push ecx
    c.ecx = c.esp + 0x38u;  // 0047D7E3 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 0047D7E7 push ecx
    c.ecx = c.esp + 0x38u;  // 0047D7E8 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 0047D7EC push ecx
    Push(c, c.ecx);  // 0047D7ED push ecx
    c.ecx = c.esp;  // 0047D7EE mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0047D7F0 mov [esp+0x2C], esp
    Push(c, 0x4742A0u);  // 0047D7F4 push 0x4742A0
    Push(c, c.edx);  // 0047D7F9 push edx
    Push(c, c.edx);  // 0047D7FA push edx
    Push(c, c.edx);  // 0047D7FB push edx
    Push(c, c.edx);  // 0047D7FC push edx
    W32(c.esp + 0x30u, 0x3u);  // 0047D7FD mov dword ptr [esp+0x30], 0x03
    W32(c.esp + 0x34u, 0x2u);  // 0047D805 mov dword ptr [esp+0x34], 0x02
    W32(c.esp + 0x38u, 0x1u);  // 0047D80D mov dword ptr [esp+0x38], 0x01
    W32(c.esp + 0x3Cu, c.edx);  // 0047D815 mov [esp+0x3C], edx
    W32(c.ecx, c.eax);  // 0047D819 mov [ecx], eax
    CallAt(c, 0x004B07B0, 0x0047D820);  // 0047D81B call 0x004B07B0
    c.esp = c.esp + 0x30u;  // 0047D820 add esp, 0x30
    c.ecx = c.esp + 0x24u;  // 0047D823 lea ecx, [esp+0x24]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 0047D827 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0047D834);  // 0047D82F call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 0047D834 mov ecx, [esp+0x14]
    W32(c.fs_base, c.ecx);  // 0047D838 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x20u;  // 0047D83F add esp, 0x20
    return Ret(c);  // 0047D842 ret
}

// BroLvl_oran_EntSetup47B350 (00481B80): (ent, flag, n) the script interface's 0x922B94 (ent, 2000 plus the word at 0x8C62A0); the entity's field E29137E5 cleared (ScrField_Default_E29137E5); the text at 0x7FA6D8 hashed and given to 0x9221BC (ent, 0x6730AE8, hash); a thread of 0x47B350 on the entity; with flag its field E3889522 set (ScrField_E3889522_ORAN); when n > 0 ScrNative_Call4AAA0Empty (ent, true, n)
void BroLvl_oran_EntSetup47B350(X86Context& c) {
    c.eax = R32(0x8C62A0u);  // 00481B80 mov eax, [0x008C62A0]
    Push(c, c.esi);  // 00481B85 push esi
    c.esi = R32(c.esp + 0x8u);  // 00481B86 mov esi, [esp+0x08]
    c.eax = c.eax + 0x7D0u;  // 00481B8A add eax, 0x7D0
    Push(c, c.eax);  // 00481B8F push eax
    Push(c, c.esi);  // 00481B90 push esi
    CallAt(c, R32(0x922B94u), 0x00481B97);  // 00481B91 call [0x00922B94]
    c.esp = c.esp + 0x4u;  // 00481B97 add esp, 0x04
    c.eax = c.esp;  // 00481B9A mov eax, esp
    W32(c.eax, c.esi);  // 00481B9C mov [eax], esi
    CallAt(c, 0x0012EF10, 0x00481BA3);  // 00481B9E call 0x0012EF10
    W8(c.eax, uint8_t(0x0u));  // 00481BA3 mov byte ptr [eax], 0x00
    c.eax = c.esp + 0xCu;  // 00481BA6 lea eax, [esp+0x0C]
    Push(c, 0x7FA6D8u);  // 00481BAA push 0x7FA6D8
    Push(c, c.eax);  // 00481BAF push eax
    CallAt(c, 0x0011D890, 0x00481BB5);  // 00481BB0 call 0x0011D890
    c.eax = R32(c.eax);  // 00481BB5 mov eax, [eax]
    Push(c, c.eax);  // 00481BB7 push eax
    Push(c, 0x6730AE8u);  // 00481BB8 push 0x6730AE8
    Push(c, c.esi);  // 00481BBD push esi
    CallAt(c, R32(0x9221BCu), 0x00481BC4);  // 00481BBE call [0x009221BC]
    c.esp = c.esp + 0x14u;  // 00481BC4 add esp, 0x14
    c.eax = c.esp;  // 00481BC7 mov eax, esp
    Push(c, 0x47B350u);  // 00481BC9 push 0x47B350
    Push(c, 0x0u);  // 00481BCE push 0x00
    Push(c, 0x0u);  // 00481BD0 push 0x00
    Push(c, 0x0u);  // 00481BD2 push 0x00
    Push(c, 0x0u);  // 00481BD4 push 0x00
    W32(c.eax, c.esi);  // 00481BD6 mov [eax], esi
    CallAt(c, 0x0011A910, 0x00481BDD);  // 00481BD8 call 0x0011A910
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x28u)));  // 00481BDD mov al, byte ptr [esp+0x28]
    c.esp = c.esp + 0x18u;  // 00481BE1 add esp, 0x18
    if ((c.eax & 0xFF) != 0) {  // 00481BE6 jz 0x00481BF8
        Push(c, c.ecx);  // 00481BE8 push ecx
        c.eax = c.esp;  // 00481BE9 mov eax, esp
        W32(c.eax, c.esi);  // 00481BEB mov [eax], esi
        CallAt(c, 0x00470420, 0x00481BF2);  // 00481BED call 0x00470420
        c.esp = c.esp + 0x4u;  // 00481BF2 add esp, 0x04
        W8(c.eax, uint8_t(0x1u));  // 00481BF5 mov byte ptr [eax], 0x01
    }
    c.eax = R32(c.esp + 0xCu);  // 00481BF8 mov eax, [esp+0x0C]
    c.ecx = 0u;  // 00481BFC xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 00481C00 setnle cl
    if (c.ecx != 0) {  // 00481C05 jz 0x00481C15
        Push(c, c.eax);  // 00481C07 push eax
        Push(c, c.ecx);  // 00481C08 push ecx
        c.eax = c.esp;  // 00481C09 mov eax, esp
        W32(c.eax, c.esi);  // 00481C0B mov [eax], esi
        CallAt(c, 0x001522E0, 0x00481C12);  // 00481C0D call 0x001522E0
        c.esp = c.esp + 0x8u;  // 00481C12 add esp, 0x08
    }
    c.esi = Pop(c);  // 00481C15 pop esi
    return Ret(c);  // 00481C16 ret
}

// BroLvl_oran_FindAndCall47CDE0 (00481F50): (name string by value) the entity for the text at 0x82DDA8 (the script interface's 0x9221D0); when there is one, 0x47CDE0 (a copy of the name, it); in an SEH frame, the strings released
void BroLvl_oran_FindAndCall47CDE0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00481F50 push 0xFFFFFFFF
    Push(c, 0x340CD6u);  // 00481F52 push 0x340CD6
    c.eax = R32(c.fs_base);  // 00481F57 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00481F5D push eax
    W32(c.fs_base, c.esp);  // 00481F5E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00481F65 sub esp, 0x08
    Push(c, c.esi);  // 00481F68 push esi
    Push(c, 0x82DDA8u);  // 00481F69 push 0x82DDA8
    c.ecx = c.esp + 0x8u;  // 00481F6E lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, 0x1u);  // 00481F72 mov dword ptr [esp+0x18], 0x01
    CallAt(c, 0x0011EB50, 0x00481F7F);  // 00481F7A call 0x0011EB50
    Push(c, 0x0u);  // 00481F7F push 0x00
    Push(c, 0x0u);  // 00481F81 push 0x00
    c.eax = c.esp + 0xCu;  // 00481F83 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 00481F87 push eax
    c.ecx = c.esp + 0x2Cu;  // 00481F88 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 00481F8C push ecx
    W8(c.esp + 0x24u, uint8_t(0x2u));  // 00481F8D mov byte ptr [esp+0x24], 0x02
    CallAt(c, R32(0x9221D0u), 0x00481F98);  // 00481F92 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 00481F98 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 00481F9B lea ecx, [esp+0x04]
    c.esi = c.eax;  // 00481F9F mov esi, eax
    W8(c.esp + 0x14u, uint8_t(0x1u));  // 00481FA1 mov byte ptr [esp+0x14], 0x01
    CallAt(c, 0x0011D640, 0x00481FAB);  // 00481FA6 call 0x0011D640
    if (c.esi != 0xFFFFFFFFu) {  // 00481FAE jz 0x00481FCA
        Push(c, c.esi);  // 00481FB0 push esi
        Push(c, c.ecx);  // 00481FB1 push ecx
        c.edx = c.esp + 0x24u;  // 00481FB2 lea edx, [esp+0x24]
        c.ecx = c.esp;  // 00481FB6 mov ecx, esp
        W32(c.esp + 0x10u, c.esp);  // 00481FB8 mov [esp+0x10], esp
        Push(c, c.edx);  // 00481FBC push edx
        CallAt(c, 0x0011D5E0, 0x00481FC2);  // 00481FBD call 0x0011D5E0
        CallAt(c, 0x0047CDE0, 0x00481FC7);  // 00481FC2 call 0x0047CDE0
        c.esp = c.esp + 0x8u;  // 00481FC7 add esp, 0x08
    }
    c.ecx = c.esp + 0x1Cu;  // 00481FCA lea ecx, [esp+0x1C]
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 00481FCE mov byte ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D640, 0x00481FD8);  // 00481FD3 call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 00481FD8 lea ecx, [esp+0x20]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 00481FDC mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00481FE9);  // 00481FE4 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 00481FE9 mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 00481FED mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00481FF4 pop esi
    c.esp = c.esp + 0x14u;  // 00481FF5 add esp, 0x14
    return Ret(c);  // 00481FF8 ret
}

// BroLvl_oran_FindAndCall481E00 (00485340): (name string by value) the entity for the text at 0x82DDA8 (the script interface's 0x9221D0); when there is one, BroLvl_oran_Call47C050_Str (it, a copy of the name); in an SEH frame, the strings released
void BroLvl_oran_FindAndCall481E00(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00485340 push 0xFFFFFFFF
    Push(c, 0x341062u);  // 00485342 push 0x341062
    c.eax = R32(c.fs_base);  // 00485347 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0048534D push eax
    W32(c.fs_base, c.esp);  // 0048534E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00485355 sub esp, 0x08
    Push(c, c.esi);  // 00485358 push esi
    Push(c, 0x82DDA8u);  // 00485359 push 0x82DDA8
    c.ecx = c.esp + 0x8u;  // 0048535E lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, 0x1u);  // 00485362 mov dword ptr [esp+0x18], 0x01
    CallAt(c, 0x0011EB50, 0x0048536F);  // 0048536A call 0x0011EB50
    Push(c, 0x0u);  // 0048536F push 0x00
    Push(c, 0x0u);  // 00485371 push 0x00
    c.eax = c.esp + 0xCu;  // 00485373 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 00485377 push eax
    c.ecx = c.esp + 0x28u;  // 00485378 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0048537C push ecx
    W8(c.esp + 0x24u, uint8_t(0x2u));  // 0048537D mov byte ptr [esp+0x24], 0x02
    CallAt(c, R32(0x9221D0u), 0x00485388);  // 00485382 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 00485388 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 0048538B lea ecx, [esp+0x04]
    c.esi = c.eax;  // 0048538F mov esi, eax
    W8(c.esp + 0x14u, uint8_t(0x1u));  // 00485391 mov byte ptr [esp+0x14], 0x01
    CallAt(c, 0x0011D640, 0x0048539B);  // 00485396 call 0x0011D640
    if (c.esi != 0xFFFFFFFFu) {  // 0048539E jz 0x004853BA
        Push(c, c.ecx);  // 004853A0 push ecx
        c.edx = c.esp + 0x24u;  // 004853A1 lea edx, [esp+0x24]
        c.ecx = c.esp;  // 004853A5 mov ecx, esp
        W32(c.esp + 0xCu, c.esp);  // 004853A7 mov [esp+0x0C], esp
        Push(c, c.edx);  // 004853AB push edx
        CallAt(c, 0x0011D5E0, 0x004853B1);  // 004853AC call 0x0011D5E0
        Push(c, c.esi);  // 004853B1 push esi
        CallAt(c, 0x00481E00, 0x004853B7);  // 004853B2 call 0x00481E00
        c.esp = c.esp + 0x8u;  // 004853B7 add esp, 0x08
    }
    c.ecx = c.esp + 0x1Cu;  // 004853BA lea ecx, [esp+0x1C]
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 004853BE mov byte ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D640, 0x004853C8);  // 004853C3 call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 004853C8 lea ecx, [esp+0x20]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 004853CC mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004853D9);  // 004853D4 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 004853D9 mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 004853DD mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004853E4 pop esi
    c.esp = c.esp + 0x14u;  // 004853E5 add esp, 0x14
    return Ret(c);  // 004853E8 ret
}

// BroLvl_oran_Call485140_C (004892B0): (out, name string by value, ...) 0x485140 (out, a copy of the name, a vector of its arguments, 0, the zero vector, false); in an SEH frame, the name released; out returned
void BroLvl_oran_Call485140_C(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004892B0 push 0xFFFFFFFF
    Push(c, 0x341300u);  // 004892B2 push 0x341300
    c.eax = R32(c.fs_base);  // 004892B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004892BD push eax
    W32(c.fs_base, c.esp);  // 004892BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 004892C5 sub esp, 0x10
    Push(c, c.esi);  // 004892C8 push esi
    c.xmm[0] = X86Xmm{};  // 004892C9 xorps xmm0, xmm0
    Push(c, c.ecx);  // 004892CC push ecx
    c.eax = c.esp;  // 004892CD mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 004892CF mov [esp+0x08], esp
    W8(c.eax, uint8_t(0x0u));  // 004892D3 mov byte ptr [eax], 0x00
    c.esp = c.esp - 0xCu;  // 004892D6 sub esp, 0x0C
    c.eax = c.esp;  // 004892D9 mov eax, esp
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 004892DB movss [esp+0x18], xmm0
    c.ecx = R32(c.esp + 0x18u);  // 004892E1 mov ecx, [esp+0x18]
    W32(c.eax, c.ecx);  // 004892E5 mov [eax], ecx
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 004892E7 movss [esp+0x1C], xmm0
    c.edx = R32(c.esp + 0x1Cu);  // 004892ED mov edx, [esp+0x1C]
    W32(c.eax + 0x4u, c.edx);  // 004892F1 mov [eax+0x04], edx
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 004892F4 movss [esp+0x20], xmm0
    c.ecx = R32(c.esp + 0x20u);  // 004892FA mov ecx, [esp+0x20]
    W32(c.eax + 0x8u, c.ecx);  // 004892FE mov [eax+0x08], ecx
    Push(c, c.ecx);  // 00489301 push ecx
    c.ecx = R32(c.esp + 0x44u);  // 00489302 mov ecx, [esp+0x44]
    c.eax = c.esp;  // 00489306 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00489308 mov [esp+0x18], esp
    c.esp = c.esp - 0xCu;  // 0048930C sub esp, 0x0C
    W32(c.eax, 0x0u);  // 0048930F mov dword ptr [eax], 0x00
    c.eax = R32(c.esp + 0x4Cu);  // 00489315 mov eax, [esp+0x4C]
    c.edx = c.esp;  // 00489319 mov edx, esp
    W32(c.edx, c.eax);  // 0048931B mov [edx], eax
    c.eax = R32(c.esp + 0x54u);  // 0048931D mov eax, [esp+0x54]
    W32(c.edx + 0x4u, c.ecx);  // 00489321 mov [edx+0x04], ecx
    Push(c, c.ecx);  // 00489324 push ecx
    W32(c.edx + 0x8u, c.eax);  // 00489325 mov [edx+0x08], eax
    c.edx = c.esp + 0x4Cu;  // 00489328 lea edx, [esp+0x4C]
    c.ecx = c.esp;  // 0048932C mov ecx, esp
    W32(c.esp + 0x50u, c.esp);  // 0048932E mov [esp+0x50], esp
    Push(c, c.edx);  // 00489332 push edx
    W32(c.esp + 0x44u, 0x0u);  // 00489333 mov dword ptr [esp+0x44], 0x00
    CallAt(c, 0x0011D5E0, 0x00489340);  // 0048933B call 0x0011D5E0
    c.esi = R32(c.esp + 0x48u);  // 00489340 mov esi, [esp+0x48]
    Push(c, c.esi);  // 00489344 push esi
    CallAt(c, 0x00485140, 0x0048934A);  // 00489345 call 0x00485140
    c.esp = c.esp + 0x28u;  // 0048934A add esp, 0x28
    c.ecx = c.esp + 0x28u;  // 0048934D lea ecx, [esp+0x28]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 00489351 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0048935E);  // 00489359 call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 0048935E mov ecx, [esp+0x14]
    c.eax = c.esi;  // 00489362 mov eax, esi
    W32(c.fs_base, c.ecx);  // 00489364 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0048936B pop esi
    c.esp = c.esp + 0x1Cu;  // 0048936C add esp, 0x1C
    return Ret(c);  // 0048936F ret
}

// BroLvl_oran_Call485140_B (00489370): (out, name string by value, ...) 0x485140 (out, a copy of the name, a vector of its arguments, the zero vector, false); in an SEH frame, the name released; out returned
void BroLvl_oran_Call485140_B(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00489370 push 0xFFFFFFFF
    Push(c, 0x341312u);  // 00489372 push 0x341312
    c.eax = R32(c.fs_base);  // 00489377 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0048937D push eax
    W32(c.fs_base, c.esp);  // 0048937E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 00489385 sub esp, 0x10
    Push(c, c.esi);  // 00489388 push esi
    c.xmm[0] = X86Xmm{};  // 00489389 xorps xmm0, xmm0
    Push(c, c.ecx);  // 0048938C push ecx
    c.eax = c.esp;  // 0048938D mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 0048938F mov [esp+0x08], esp
    W8(c.eax, uint8_t(0x0u));  // 00489393 mov byte ptr [eax], 0x00
    c.esp = c.esp - 0xCu;  // 00489396 sub esp, 0x0C
    c.eax = c.esp;  // 00489399 mov eax, esp
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0048939B movss [esp+0x18], xmm0
    c.ecx = R32(c.esp + 0x18u);  // 004893A1 mov ecx, [esp+0x18]
    W32(c.eax, c.ecx);  // 004893A5 mov [eax], ecx
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 004893A7 movss [esp+0x1C], xmm0
    c.edx = R32(c.esp + 0x1Cu);  // 004893AD mov edx, [esp+0x1C]
    W32(c.eax + 0x4u, c.edx);  // 004893B1 mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x48u);  // 004893B4 mov edx, [esp+0x48]
    Push(c, c.edx);  // 004893B8 push edx
    c.edx = R32(c.esp + 0x44u);  // 004893B9 mov edx, [esp+0x44]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 004893BD movss [esp+0x24], xmm0
    c.ecx = R32(c.esp + 0x24u);  // 004893C3 mov ecx, [esp+0x24]
    W32(c.eax + 0x8u, c.ecx);  // 004893C7 mov [eax+0x08], ecx
    c.ecx = R32(c.esp + 0x40u);  // 004893CA mov ecx, [esp+0x40]
    c.esp = c.esp - 0xCu;  // 004893CE sub esp, 0x0C
    c.eax = c.esp;  // 004893D1 mov eax, esp
    W32(c.eax, c.ecx);  // 004893D3 mov [eax], ecx
    c.ecx = R32(c.esp + 0x54u);  // 004893D5 mov ecx, [esp+0x54]
    W32(c.eax + 0x4u, c.edx);  // 004893D9 mov [eax+0x04], edx
    Push(c, c.ecx);  // 004893DC push ecx
    W32(c.eax + 0x8u, c.ecx);  // 004893DD mov [eax+0x08], ecx
    c.edx = c.esp + 0x4Cu;  // 004893E0 lea edx, [esp+0x4C]
    c.ecx = c.esp;  // 004893E4 mov ecx, esp
    W32(c.esp + 0x5Cu, c.esp);  // 004893E6 mov [esp+0x5C], esp
    Push(c, c.edx);  // 004893EA push edx
    W32(c.esp + 0x44u, 0x0u);  // 004893EB mov dword ptr [esp+0x44], 0x00
    CallAt(c, 0x0011D5E0, 0x004893F8);  // 004893F3 call 0x0011D5E0
    c.esi = R32(c.esp + 0x48u);  // 004893F8 mov esi, [esp+0x48]
    Push(c, c.esi);  // 004893FC push esi
    CallAt(c, 0x00485140, 0x00489402);  // 004893FD call 0x00485140
    c.esp = c.esp + 0x28u;  // 00489402 add esp, 0x28
    c.ecx = c.esp + 0x28u;  // 00489405 lea ecx, [esp+0x28]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 00489409 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00489416);  // 00489411 call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 00489416 mov ecx, [esp+0x14]
    c.eax = c.esi;  // 0048941A mov eax, esi
    W32(c.fs_base, c.ecx);  // 0048941C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00489423 pop esi
    c.esp = c.esp + 0x1Cu;  // 00489424 add esp, 0x1C
    return Ret(c);  // 00489427 ret
}

// BroLvl_oran_Call485140_A (00489430): (out, name string by value, ...) 0x485140 (out, a copy of the name, two vectors of its arguments, false); in an SEH frame, the name released; out returned
void BroLvl_oran_Call485140_A(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00489430 push 0xFFFFFFFF
    Push(c, 0x341324u);  // 00489432 push 0x341324
    c.eax = R32(c.fs_base);  // 00489437 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0048943D push eax
    W32(c.fs_base, c.esp);  // 0048943E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00489445 push ecx
    Push(c, c.esi);  // 00489446 push esi
    c.edx = R32(c.esp + 0x34u);  // 00489447 mov edx, [esp+0x34]
    Push(c, c.ecx);  // 0048944B push ecx
    c.ecx = R32(c.esp + 0x34u);  // 0048944C mov ecx, [esp+0x34]
    c.eax = c.esp;  // 00489450 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 00489452 mov [esp+0x08], esp
    W8(c.eax, uint8_t(0x0u));  // 00489456 mov byte ptr [eax], 0x00
    c.esp = c.esp - 0xCu;  // 00489459 sub esp, 0x0C
    c.eax = c.esp;  // 0048945C mov eax, esp
    W32(c.eax, c.ecx);  // 0048945E mov [eax], ecx
    c.ecx = R32(c.esp + 0x48u);  // 00489460 mov ecx, [esp+0x48]
    W32(c.eax + 0x4u, c.edx);  // 00489464 mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x3Cu);  // 00489467 mov edx, [esp+0x3C]
    Push(c, c.edx);  // 0048946B push edx
    c.edx = R32(c.esp + 0x38u);  // 0048946C mov edx, [esp+0x38]
    W32(c.eax + 0x8u, c.ecx);  // 00489470 mov [eax+0x08], ecx
    c.ecx = R32(c.esp + 0x34u);  // 00489473 mov ecx, [esp+0x34]
    c.esp = c.esp - 0xCu;  // 00489477 sub esp, 0x0C
    c.eax = c.esp;  // 0048947A mov eax, esp
    W32(c.eax, c.ecx);  // 0048947C mov [eax], ecx
    c.ecx = R32(c.esp + 0x48u);  // 0048947E mov ecx, [esp+0x48]
    W32(c.eax + 0x4u, c.edx);  // 00489482 mov [eax+0x04], edx
    Push(c, c.ecx);  // 00489485 push ecx
    W32(c.eax + 0x8u, c.ecx);  // 00489486 mov [eax+0x08], ecx
    c.edx = c.esp + 0x40u;  // 00489489 lea edx, [esp+0x40]
    c.ecx = c.esp;  // 0048948D mov ecx, esp
    W32(c.esp + 0x50u, c.esp);  // 0048948F mov [esp+0x50], esp
    Push(c, c.edx);  // 00489493 push edx
    W32(c.esp + 0x38u, 0x0u);  // 00489494 mov dword ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D5E0, 0x004894A1);  // 0048949C call 0x0011D5E0
    c.esi = R32(c.esp + 0x3Cu);  // 004894A1 mov esi, [esp+0x3C]
    Push(c, c.esi);  // 004894A5 push esi
    CallAt(c, 0x00485140, 0x004894AB);  // 004894A6 call 0x00485140
    c.esp = c.esp + 0x28u;  // 004894AB add esp, 0x28
    c.ecx = c.esp + 0x1Cu;  // 004894AE lea ecx, [esp+0x1C]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 004894B2 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004894BF);  // 004894BA call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 004894BF mov ecx, [esp+0x08]
    c.eax = c.esi;  // 004894C3 mov eax, esi
    W32(c.fs_base, c.ecx);  // 004894C5 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004894CC pop esi
    c.esp = c.esp + 0x10u;  // 004894CD add esp, 0x10
    return Ret(c);  // 004894D0 ret
}

// BroLvl_oran_Call485240_C (004895C0): (out, name string by value, ...) 0x485240 (out, a copy of the name, a vector of its arguments, 0, the zero vector, false); in an SEH frame, the name released; out returned
void BroLvl_oran_Call485240_C(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004895C0 push 0xFFFFFFFF
    Push(c, 0x341348u);  // 004895C2 push 0x341348
    c.eax = R32(c.fs_base);  // 004895C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004895CD push eax
    W32(c.fs_base, c.esp);  // 004895CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 004895D5 sub esp, 0x10
    Push(c, c.esi);  // 004895D8 push esi
    c.xmm[0] = X86Xmm{};  // 004895D9 xorps xmm0, xmm0
    Push(c, c.ecx);  // 004895DC push ecx
    c.eax = c.esp;  // 004895DD mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 004895DF mov [esp+0x08], esp
    W8(c.eax, uint8_t(0x0u));  // 004895E3 mov byte ptr [eax], 0x00
    c.esp = c.esp - 0xCu;  // 004895E6 sub esp, 0x0C
    c.eax = c.esp;  // 004895E9 mov eax, esp
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 004895EB movss [esp+0x18], xmm0
    c.ecx = R32(c.esp + 0x18u);  // 004895F1 mov ecx, [esp+0x18]
    W32(c.eax, c.ecx);  // 004895F5 mov [eax], ecx
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 004895F7 movss [esp+0x1C], xmm0
    c.edx = R32(c.esp + 0x1Cu);  // 004895FD mov edx, [esp+0x1C]
    W32(c.eax + 0x4u, c.edx);  // 00489601 mov [eax+0x04], edx
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00489604 movss [esp+0x20], xmm0
    c.ecx = R32(c.esp + 0x20u);  // 0048960A mov ecx, [esp+0x20]
    W32(c.eax + 0x8u, c.ecx);  // 0048960E mov [eax+0x08], ecx
    Push(c, c.ecx);  // 00489611 push ecx
    c.ecx = R32(c.esp + 0x44u);  // 00489612 mov ecx, [esp+0x44]
    c.eax = c.esp;  // 00489616 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00489618 mov [esp+0x18], esp
    c.esp = c.esp - 0xCu;  // 0048961C sub esp, 0x0C
    W32(c.eax, 0x0u);  // 0048961F mov dword ptr [eax], 0x00
    c.eax = R32(c.esp + 0x4Cu);  // 00489625 mov eax, [esp+0x4C]
    c.edx = c.esp;  // 00489629 mov edx, esp
    W32(c.edx, c.eax);  // 0048962B mov [edx], eax
    c.eax = R32(c.esp + 0x54u);  // 0048962D mov eax, [esp+0x54]
    W32(c.edx + 0x4u, c.ecx);  // 00489631 mov [edx+0x04], ecx
    Push(c, c.ecx);  // 00489634 push ecx
    W32(c.edx + 0x8u, c.eax);  // 00489635 mov [edx+0x08], eax
    c.edx = c.esp + 0x4Cu;  // 00489638 lea edx, [esp+0x4C]
    c.ecx = c.esp;  // 0048963C mov ecx, esp
    W32(c.esp + 0x50u, c.esp);  // 0048963E mov [esp+0x50], esp
    Push(c, c.edx);  // 00489642 push edx
    W32(c.esp + 0x44u, 0x0u);  // 00489643 mov dword ptr [esp+0x44], 0x00
    CallAt(c, 0x0011D5E0, 0x00489650);  // 0048964B call 0x0011D5E0
    c.esi = R32(c.esp + 0x48u);  // 00489650 mov esi, [esp+0x48]
    Push(c, c.esi);  // 00489654 push esi
    CallAt(c, 0x00485240, 0x0048965A);  // 00489655 call 0x00485240
    c.esp = c.esp + 0x28u;  // 0048965A add esp, 0x28
    c.ecx = c.esp + 0x28u;  // 0048965D lea ecx, [esp+0x28]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 00489661 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0048966E);  // 00489669 call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 0048966E mov ecx, [esp+0x14]
    c.eax = c.esi;  // 00489672 mov eax, esi
    W32(c.fs_base, c.ecx);  // 00489674 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0048967B pop esi
    c.esp = c.esp + 0x1Cu;  // 0048967C add esp, 0x1C
    return Ret(c);  // 0048967F ret
}

// BroLvl_oran_Call485240_B (00489680): (out, name string by value, ...) 0x485240 (out, a copy of the name, a vector of its arguments, the zero vector, false); in an SEH frame, the name released; out returned
void BroLvl_oran_Call485240_B(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00489680 push 0xFFFFFFFF
    Push(c, 0x34135Au);  // 00489682 push 0x34135A
    c.eax = R32(c.fs_base);  // 00489687 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0048968D push eax
    W32(c.fs_base, c.esp);  // 0048968E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 00489695 sub esp, 0x10
    Push(c, c.esi);  // 00489698 push esi
    c.xmm[0] = X86Xmm{};  // 00489699 xorps xmm0, xmm0
    Push(c, c.ecx);  // 0048969C push ecx
    c.eax = c.esp;  // 0048969D mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 0048969F mov [esp+0x08], esp
    W8(c.eax, uint8_t(0x0u));  // 004896A3 mov byte ptr [eax], 0x00
    c.esp = c.esp - 0xCu;  // 004896A6 sub esp, 0x0C
    c.eax = c.esp;  // 004896A9 mov eax, esp
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 004896AB movss [esp+0x18], xmm0
    c.ecx = R32(c.esp + 0x18u);  // 004896B1 mov ecx, [esp+0x18]
    W32(c.eax, c.ecx);  // 004896B5 mov [eax], ecx
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 004896B7 movss [esp+0x1C], xmm0
    c.edx = R32(c.esp + 0x1Cu);  // 004896BD mov edx, [esp+0x1C]
    W32(c.eax + 0x4u, c.edx);  // 004896C1 mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x48u);  // 004896C4 mov edx, [esp+0x48]
    Push(c, c.edx);  // 004896C8 push edx
    c.edx = R32(c.esp + 0x44u);  // 004896C9 mov edx, [esp+0x44]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 004896CD movss [esp+0x24], xmm0
    c.ecx = R32(c.esp + 0x24u);  // 004896D3 mov ecx, [esp+0x24]
    W32(c.eax + 0x8u, c.ecx);  // 004896D7 mov [eax+0x08], ecx
    c.ecx = R32(c.esp + 0x40u);  // 004896DA mov ecx, [esp+0x40]
    c.esp = c.esp - 0xCu;  // 004896DE sub esp, 0x0C
    c.eax = c.esp;  // 004896E1 mov eax, esp
    W32(c.eax, c.ecx);  // 004896E3 mov [eax], ecx
    c.ecx = R32(c.esp + 0x54u);  // 004896E5 mov ecx, [esp+0x54]
    W32(c.eax + 0x4u, c.edx);  // 004896E9 mov [eax+0x04], edx
    Push(c, c.ecx);  // 004896EC push ecx
    W32(c.eax + 0x8u, c.ecx);  // 004896ED mov [eax+0x08], ecx
    c.edx = c.esp + 0x4Cu;  // 004896F0 lea edx, [esp+0x4C]
    c.ecx = c.esp;  // 004896F4 mov ecx, esp
    W32(c.esp + 0x5Cu, c.esp);  // 004896F6 mov [esp+0x5C], esp
    Push(c, c.edx);  // 004896FA push edx
    W32(c.esp + 0x44u, 0x0u);  // 004896FB mov dword ptr [esp+0x44], 0x00
    CallAt(c, 0x0011D5E0, 0x00489708);  // 00489703 call 0x0011D5E0
    c.esi = R32(c.esp + 0x48u);  // 00489708 mov esi, [esp+0x48]
    Push(c, c.esi);  // 0048970C push esi
    CallAt(c, 0x00485240, 0x00489712);  // 0048970D call 0x00485240
    c.esp = c.esp + 0x28u;  // 00489712 add esp, 0x28
    c.ecx = c.esp + 0x28u;  // 00489715 lea ecx, [esp+0x28]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 00489719 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00489726);  // 00489721 call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 00489726 mov ecx, [esp+0x14]
    c.eax = c.esi;  // 0048972A mov eax, esi
    W32(c.fs_base, c.ecx);  // 0048972C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00489733 pop esi
    c.esp = c.esp + 0x1Cu;  // 00489734 add esp, 0x1C
    return Ret(c);  // 00489737 ret
}

// BroLvl_oran_Call485240_A (00489740): (out, name string by value, ...) 0x485240 (out, a copy of the name, two vectors of its arguments, false); in an SEH frame, the name released; out returned
void BroLvl_oran_Call485240_A(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00489740 push 0xFFFFFFFF
    Push(c, 0x34136Cu);  // 00489742 push 0x34136C
    c.eax = R32(c.fs_base);  // 00489747 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0048974D push eax
    W32(c.fs_base, c.esp);  // 0048974E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00489755 push ecx
    Push(c, c.esi);  // 00489756 push esi
    c.edx = R32(c.esp + 0x34u);  // 00489757 mov edx, [esp+0x34]
    Push(c, c.ecx);  // 0048975B push ecx
    c.ecx = R32(c.esp + 0x34u);  // 0048975C mov ecx, [esp+0x34]
    c.eax = c.esp;  // 00489760 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 00489762 mov [esp+0x08], esp
    W8(c.eax, uint8_t(0x0u));  // 00489766 mov byte ptr [eax], 0x00
    c.esp = c.esp - 0xCu;  // 00489769 sub esp, 0x0C
    c.eax = c.esp;  // 0048976C mov eax, esp
    W32(c.eax, c.ecx);  // 0048976E mov [eax], ecx
    c.ecx = R32(c.esp + 0x48u);  // 00489770 mov ecx, [esp+0x48]
    W32(c.eax + 0x4u, c.edx);  // 00489774 mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x3Cu);  // 00489777 mov edx, [esp+0x3C]
    Push(c, c.edx);  // 0048977B push edx
    c.edx = R32(c.esp + 0x38u);  // 0048977C mov edx, [esp+0x38]
    W32(c.eax + 0x8u, c.ecx);  // 00489780 mov [eax+0x08], ecx
    c.ecx = R32(c.esp + 0x34u);  // 00489783 mov ecx, [esp+0x34]
    c.esp = c.esp - 0xCu;  // 00489787 sub esp, 0x0C
    c.eax = c.esp;  // 0048978A mov eax, esp
    W32(c.eax, c.ecx);  // 0048978C mov [eax], ecx
    c.ecx = R32(c.esp + 0x48u);  // 0048978E mov ecx, [esp+0x48]
    W32(c.eax + 0x4u, c.edx);  // 00489792 mov [eax+0x04], edx
    Push(c, c.ecx);  // 00489795 push ecx
    W32(c.eax + 0x8u, c.ecx);  // 00489796 mov [eax+0x08], ecx
    c.edx = c.esp + 0x40u;  // 00489799 lea edx, [esp+0x40]
    c.ecx = c.esp;  // 0048979D mov ecx, esp
    W32(c.esp + 0x50u, c.esp);  // 0048979F mov [esp+0x50], esp
    Push(c, c.edx);  // 004897A3 push edx
    W32(c.esp + 0x38u, 0x0u);  // 004897A4 mov dword ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D5E0, 0x004897B1);  // 004897AC call 0x0011D5E0
    c.esi = R32(c.esp + 0x3Cu);  // 004897B1 mov esi, [esp+0x3C]
    Push(c, c.esi);  // 004897B5 push esi
    CallAt(c, 0x00485240, 0x004897BB);  // 004897B6 call 0x00485240
    c.esp = c.esp + 0x28u;  // 004897BB add esp, 0x28
    c.ecx = c.esp + 0x1Cu;  // 004897BE lea ecx, [esp+0x1C]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 004897C2 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004897CF);  // 004897CA call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 004897CF mov ecx, [esp+0x08]
    c.eax = c.esi;  // 004897D3 mov eax, esi
    W32(c.fs_base, c.ecx);  // 004897D5 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004897DC pop esi
    c.esp = c.esp + 0x10u;  // 004897DD add esp, 0x10
    return Ret(c);  // 004897E0 ret
}

// BroLvl_oran_StartThread487D90 (00489EC0): (name string by value, f) a thread of 0x487D90 started on the level object's (0x921D04) entity (+4) with the name and f (Scr_StartThread_ent_str_f_ORAN); in an SEH frame, the name released
void BroLvl_oran_StartThread487D90(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00489EC0 push 0xFFFFFFFF
    Push(c, 0x34140Au);  // 00489EC2 push 0x34140A
    c.eax = R32(c.fs_base);  // 00489EC7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00489ECD push eax
    W32(c.fs_base, c.esp);  // 00489ECE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00489ED5 push ecx
    c.eax = R32(0x921D04u);  // 00489ED6 mov eax, [0x00921D04]
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 00489EDD mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 00489EE5 jz 0x00489EEC
        c.eax = c.eax + 0x4u;  // 00489EE7 add eax, 0x04
        goto loc_00489EEE;  // 00489EEA jmp 0x00489EEE
    }
    c.eax = 0u;  // 00489EEC xor eax, eax
loc_00489EEE:
    c.eax = R32(c.eax);  // 00489EEE mov eax, [eax]
    c.ecx = c.esp + 0x18u;  // 00489EF0 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00489EF4 push ecx
    c.edx = c.esp + 0x18u;  // 00489EF5 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00489EF9 push edx
    Push(c, c.ecx);  // 00489EFA push ecx
    c.ecx = c.esp;  // 00489EFB mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 00489EFD mov [esp+0x0C], esp
    Push(c, 0x487D90u);  // 00489F01 push 0x487D90
    Push(c, 0x0u);  // 00489F06 push 0x00
    Push(c, 0x0u);  // 00489F08 push 0x00
    Push(c, 0x0u);  // 00489F0A push 0x00
    Push(c, 0x0u);  // 00489F0C push 0x00
    W32(c.ecx, c.eax);  // 00489F0E mov [ecx], eax
    CallAt(c, 0x004B0850, 0x00489F15);  // 00489F10 call 0x004B0850
    c.esp = c.esp + 0x20u;  // 00489F15 add esp, 0x20
    c.ecx = c.esp + 0x14u;  // 00489F18 lea ecx, [esp+0x14]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 00489F1C mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00489F29);  // 00489F24 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 00489F29 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 00489F2D mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00489F34 add esp, 0x10
    return Ret(c);  // 00489F37 ret
}

// BroLvl_oran_Call48E320_D (0048EAD0): (out, ent, name string by value, a) 0x48E320 (out, ent, a copy of the name, a, false, 0, false, the word at 0x922EBC twice); in an SEH frame, the name released; out returned
void BroLvl_oran_Call48E320_D(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0048EAD0 push 0xFFFFFFFF
    Push(c, 0x3416ABu);  // 0048EAD2 push 0x3416AB
    c.eax = R32(c.fs_base);  // 0048EAD7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0048EADD push eax
    W32(c.fs_base, c.esp);  // 0048EADE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0048EAE5 push ecx
    Push(c, c.esi);  // 0048EAE6 push esi
    c.eax = R32(0x922EBCu);  // 0048EAE7 mov eax, [0x00922EBC]
    Push(c, c.eax);  // 0048EAEC push eax
    Push(c, c.eax);  // 0048EAED push eax
    Push(c, c.ecx);  // 0048EAEE push ecx
    c.eax = c.esp;  // 0048EAEF mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0048EAF1 mov [esp+0x10], esp
    Push(c, c.ecx);  // 0048EAF5 push ecx
    W8(c.eax, uint8_t(0x0u));  // 0048EAF6 mov byte ptr [eax], 0x00
    c.eax = c.esp;  // 0048EAF9 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0048EAFB mov [esp+0x14], esp
    Push(c, c.ecx);  // 0048EAFF push ecx
    W32(c.eax, 0x0u);  // 0048EB00 mov dword ptr [eax], 0x00
    c.eax = c.esp;  // 0048EB06 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0048EB08 mov [esp+0x18], esp
    W8(c.eax, uint8_t(0x0u));  // 0048EB0C mov byte ptr [eax], 0x00
    c.eax = R32(c.esp + 0x38u);  // 0048EB0F mov eax, [esp+0x38]
    Push(c, c.eax);  // 0048EB13 push eax
    Push(c, c.ecx);  // 0048EB14 push ecx
    c.edx = c.esp + 0x3Cu;  // 0048EB15 lea edx, [esp+0x3C]
    c.ecx = c.esp;  // 0048EB19 mov ecx, esp
    W32(c.esp + 0x40u, c.esp);  // 0048EB1B mov [esp+0x40], esp
    Push(c, c.edx);  // 0048EB1F push edx
    W32(c.esp + 0x30u, 0x0u);  // 0048EB20 mov dword ptr [esp+0x30], 0x00
    CallAt(c, 0x0011D5E0, 0x0048EB2D);  // 0048EB28 call 0x0011D5E0
    c.esi = R32(c.esp + 0x34u);  // 0048EB2D mov esi, [esp+0x34]
    Push(c, c.ecx);  // 0048EB31 push ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 0048EB32 mov ecx, [esp+0x3C]
    c.eax = c.esp;  // 0048EB36 mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 0048EB38 mov [esp+0x44], esp
    Push(c, c.esi);  // 0048EB3C push esi
    W32(c.eax, c.ecx);  // 0048EB3D mov [eax], ecx
    CallAt(c, 0x0048E320, 0x0048EB44);  // 0048EB3F call 0x0048E320
    c.esp = c.esp + 0x24u;  // 0048EB44 add esp, 0x24
    c.ecx = c.esp + 0x20u;  // 0048EB47 lea ecx, [esp+0x20]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0048EB4B mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0048EB58);  // 0048EB53 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0048EB58 mov ecx, [esp+0x08]
    c.eax = c.esi;  // 0048EB5C mov eax, esi
    W32(c.fs_base, c.ecx);  // 0048EB5E mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0048EB65 pop esi
    c.esp = c.esp + 0x10u;  // 0048EB66 add esp, 0x10
    return Ret(c);  // 0048EB69 ret
}

// BroLvl_oran_Call48E320_C (0048EB70): (out, ent, name string by value, a, b) 0x48E320 (out, ent, a copy of the name, a, b, 0, false, the word at 0x922EBC twice); in an SEH frame, the name released; out returned
void BroLvl_oran_Call48E320_C(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0048EB70 push 0xFFFFFFFF
    Push(c, 0x3416BDu);  // 0048EB72 push 0x3416BD
    c.eax = R32(c.fs_base);  // 0048EB77 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0048EB7D push eax
    W32(c.fs_base, c.esp);  // 0048EB7E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0048EB85 push ecx
    Push(c, c.esi);  // 0048EB86 push esi
    c.eax = R32(0x922EBCu);  // 0048EB87 mov eax, [0x00922EBC]
    Push(c, c.eax);  // 0048EB8C push eax
    Push(c, c.eax);  // 0048EB8D push eax
    Push(c, c.ecx);  // 0048EB8E push ecx
    c.eax = c.esp;  // 0048EB8F mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0048EB91 mov [esp+0x10], esp
    Push(c, c.ecx);  // 0048EB95 push ecx
    c.ecx = R32(c.esp + 0x34u);  // 0048EB96 mov ecx, [esp+0x34]
    W8(c.eax, uint8_t(0x0u));  // 0048EB9A mov byte ptr [eax], 0x00
    c.eax = c.esp;  // 0048EB9D mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0048EB9F mov [esp+0x14], esp
    W32(c.eax, 0x0u);  // 0048EBA3 mov dword ptr [eax], 0x00
    c.eax = R32(c.esp + 0x38u);  // 0048EBA9 mov eax, [esp+0x38]
    Push(c, c.eax);  // 0048EBAD push eax
    Push(c, c.ecx);  // 0048EBAE push ecx
    Push(c, c.ecx);  // 0048EBAF push ecx
    c.edx = c.esp + 0x3Cu;  // 0048EBB0 lea edx, [esp+0x3C]
    c.ecx = c.esp;  // 0048EBB4 mov ecx, esp
    W32(c.esp + 0x44u, c.esp);  // 0048EBB6 mov [esp+0x44], esp
    Push(c, c.edx);  // 0048EBBA push edx
    W32(c.esp + 0x30u, 0x0u);  // 0048EBBB mov dword ptr [esp+0x30], 0x00
    CallAt(c, 0x0011D5E0, 0x0048EBC8);  // 0048EBC3 call 0x0011D5E0
    c.esi = R32(c.esp + 0x34u);  // 0048EBC8 mov esi, [esp+0x34]
    Push(c, c.ecx);  // 0048EBCC push ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 0048EBCD mov ecx, [esp+0x3C]
    c.eax = c.esp;  // 0048EBD1 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 0048EBD3 mov [esp+0x48], esp
    Push(c, c.esi);  // 0048EBD7 push esi
    W32(c.eax, c.ecx);  // 0048EBD8 mov [eax], ecx
    CallAt(c, 0x0048E320, 0x0048EBDF);  // 0048EBDA call 0x0048E320
    c.esp = c.esp + 0x24u;  // 0048EBDF add esp, 0x24
    c.ecx = c.esp + 0x20u;  // 0048EBE2 lea ecx, [esp+0x20]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0048EBE6 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0048EBF3);  // 0048EBEE call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0048EBF3 mov ecx, [esp+0x08]
    c.eax = c.esi;  // 0048EBF7 mov eax, esi
    W32(c.fs_base, c.ecx);  // 0048EBF9 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0048EC00 pop esi
    c.esp = c.esp + 0x10u;  // 0048EC01 add esp, 0x10
    return Ret(c);  // 0048EC04 ret
}

// BroLvl_oran_Call48E320_B (0048EC10): (out, ent, name string by value, a, b, c) 0x48E320 (out, ent, a copy of the name, a, b, c, false, the word at 0x922EBC twice); in an SEH frame, the name released; out returned
void BroLvl_oran_Call48E320_B(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0048EC10 push 0xFFFFFFFF
    Push(c, 0x3416CFu);  // 0048EC12 push 0x3416CF
    c.eax = R32(c.fs_base);  // 0048EC17 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0048EC1D push eax
    W32(c.fs_base, c.esp);  // 0048EC1E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0048EC25 push ecx
    Push(c, c.esi);  // 0048EC26 push esi
    c.eax = R32(0x922EBCu);  // 0048EC27 mov eax, [0x00922EBC]
    c.edx = R32(c.esp + 0x24u);  // 0048EC2C mov edx, [esp+0x24]
    Push(c, c.eax);  // 0048EC30 push eax
    Push(c, c.eax);  // 0048EC31 push eax
    Push(c, c.ecx);  // 0048EC32 push ecx
    c.ecx = R32(c.esp + 0x34u);  // 0048EC33 mov ecx, [esp+0x34]
    c.eax = c.esp;  // 0048EC37 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0048EC39 mov [esp+0x10], esp
    W8(c.eax, uint8_t(0x0u));  // 0048EC3D mov byte ptr [eax], 0x00
    c.eax = R32(c.esp + 0x38u);  // 0048EC40 mov eax, [esp+0x38]
    Push(c, c.eax);  // 0048EC44 push eax
    Push(c, c.ecx);  // 0048EC45 push ecx
    Push(c, c.edx);  // 0048EC46 push edx
    Push(c, c.ecx);  // 0048EC47 push ecx
    c.eax = c.esp + 0x3Cu;  // 0048EC48 lea eax, [esp+0x3C]
    c.ecx = c.esp;  // 0048EC4C mov ecx, esp
    W32(c.esp + 0x48u, c.esp);  // 0048EC4E mov [esp+0x48], esp
    Push(c, c.eax);  // 0048EC52 push eax
    W32(c.esp + 0x30u, 0x0u);  // 0048EC53 mov dword ptr [esp+0x30], 0x00
    CallAt(c, 0x0011D5E0, 0x0048EC60);  // 0048EC5B call 0x0011D5E0
    c.esi = R32(c.esp + 0x34u);  // 0048EC60 mov esi, [esp+0x34]
    Push(c, c.ecx);  // 0048EC64 push ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 0048EC65 mov ecx, [esp+0x3C]
    c.eax = c.esp;  // 0048EC69 mov eax, esp
    W32(c.esp + 0x4Cu, c.esp);  // 0048EC6B mov [esp+0x4C], esp
    Push(c, c.esi);  // 0048EC6F push esi
    W32(c.eax, c.ecx);  // 0048EC70 mov [eax], ecx
    CallAt(c, 0x0048E320, 0x0048EC77);  // 0048EC72 call 0x0048E320
    c.esp = c.esp + 0x24u;  // 0048EC77 add esp, 0x24
    c.ecx = c.esp + 0x20u;  // 0048EC7A lea ecx, [esp+0x20]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0048EC7E mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0048EC8B);  // 0048EC86 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0048EC8B mov ecx, [esp+0x08]
    c.eax = c.esi;  // 0048EC8F mov eax, esi
    W32(c.fs_base, c.ecx);  // 0048EC91 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0048EC98 pop esi
    c.esp = c.esp + 0x10u;  // 0048EC99 add esp, 0x10
    return Ret(c);  // 0048EC9C ret
}

// BroLvl_oran_Call48E320_A (0048ECA0): (out, ent, name string by value, a, b, c, d) 0x48E320 (out, ent, a copy of the name, a, b, c, d, the word at 0x922EBC twice); in an SEH frame, the name released; out returned
void BroLvl_oran_Call48E320_A(X86Context& c) {
    c.eax = R32(c.fs_base);  // 0048ECA0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0048ECA6 push 0xFFFFFFFF
    Push(c, 0x3416E1u);  // 0048ECA8 push 0x3416E1
    Push(c, c.eax);  // 0048ECAD push eax
    W32(c.fs_base, c.esp);  // 0048ECAE mov fs:[0x00000000], esp
    Push(c, c.esi);  // 0048ECB5 push esi
    c.eax = R32(0x922EBCu);  // 0048ECB6 mov eax, [0x00922EBC]
    c.ecx = R32(c.esp + 0x28u);  // 0048ECBB mov ecx, [esp+0x28]
    c.edx = R32(c.esp + 0x24u);  // 0048ECBF mov edx, [esp+0x24]
    Push(c, c.eax);  // 0048ECC3 push eax
    Push(c, c.eax);  // 0048ECC4 push eax
    c.eax = R32(c.esp + 0x34u);  // 0048ECC5 mov eax, [esp+0x34]
    Push(c, c.eax);  // 0048ECC9 push eax
    c.eax = R32(c.esp + 0x2Cu);  // 0048ECCA mov eax, [esp+0x2C]
    Push(c, c.ecx);  // 0048ECCE push ecx
    Push(c, c.edx);  // 0048ECCF push edx
    Push(c, c.eax);  // 0048ECD0 push eax
    Push(c, c.ecx);  // 0048ECD1 push ecx
    c.edx = c.esp + 0x38u;  // 0048ECD2 lea edx, [esp+0x38]
    c.ecx = c.esp;  // 0048ECD6 mov ecx, esp
    W32(c.esp + 0x48u, c.esp);  // 0048ECD8 mov [esp+0x48], esp
    Push(c, c.edx);  // 0048ECDC push edx
    W32(c.esp + 0x2Cu, 0x0u);  // 0048ECDD mov dword ptr [esp+0x2C], 0x00
    CallAt(c, 0x0011D5E0, 0x0048ECEA);  // 0048ECE5 call 0x0011D5E0
    c.esi = R32(c.esp + 0x30u);  // 0048ECEA mov esi, [esp+0x30]
    Push(c, c.ecx);  // 0048ECEE push ecx
    c.ecx = R32(c.esp + 0x38u);  // 0048ECEF mov ecx, [esp+0x38]
    c.eax = c.esp;  // 0048ECF3 mov eax, esp
    W32(c.esp + 0x4Cu, c.esp);  // 0048ECF5 mov [esp+0x4C], esp
    Push(c, c.esi);  // 0048ECF9 push esi
    W32(c.eax, c.ecx);  // 0048ECFA mov [eax], ecx
    CallAt(c, 0x0048E320, 0x0048ED01);  // 0048ECFC call 0x0048E320
    c.esp = c.esp + 0x24u;  // 0048ED01 add esp, 0x24
    c.ecx = c.esp + 0x1Cu;  // 0048ED04 lea ecx, [esp+0x1C]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 0048ED08 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0048ED15);  // 0048ED10 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 0048ED15 mov ecx, [esp+0x04]
    c.eax = c.esi;  // 0048ED19 mov eax, esi
    W32(c.fs_base, c.ecx);  // 0048ED1B mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0048ED22 pop esi
    c.esp = c.esp + 0xCu;  // 0048ED23 add esp, 0x0C
    return Ret(c);  // 0048ED26 ret
}

// BroLvl_oran_ResetState (00492490): the level object's (0x921D04) byte +0x98C and words +0x8C4, +0x958, +0x990 and +0x920 cleared; 0x48AD60, 0x48AD90, 0x475640 and 0x46BE50 called; a thread of 0x48F5B0 on the level object's entity (+4, Scr_AddThreadImport)
void BroLvl_oran_ResetState(X86Context& c) {
    c.eax = R32(0x921D04u);  // 00492490 mov eax, [0x00921D04]
    Push(c, c.ebx);  // 00492495 push ebx
    c.ebx = 0u;  // 00492496 xor ebx, ebx
    W8(c.eax + 0x98Cu, uint8_t((c.ebx & 0xFF)));  // 00492498 mov byte ptr [eax+0x98C], bl
    c.ecx = R32(0x921D04u);  // 0049249E mov ecx, [0x00921D04]
    W32(c.ecx + 0x8C4u, c.ebx);  // 004924A4 mov [ecx+0x8C4], ebx
    c.edx = R32(0x921D04u);  // 004924AA mov edx, [0x00921D04]
    W32(c.edx + 0x958u, c.ebx);  // 004924B0 mov [edx+0x958], ebx
    c.eax = R32(0x921D04u);  // 004924B6 mov eax, [0x00921D04]
    W32(c.eax + 0x990u, c.ebx);  // 004924BB mov [eax+0x990], ebx
    c.ecx = R32(0x921D04u);  // 004924C1 mov ecx, [0x00921D04]
    W32(c.ecx + 0x920u, c.ebx);  // 004924C7 mov [ecx+0x920], ebx
    CallAt(c, 0x0048AD60, 0x004924D2);  // 004924CD call 0x0048AD60
    CallAt(c, 0x0048AD90, 0x004924D7);  // 004924D2 call 0x0048AD90
    CallAt(c, 0x00475640, 0x004924DC);  // 004924D7 call 0x00475640
    CallAt(c, 0x0046BE50, 0x004924E1);  // 004924DC call 0x0046BE50
    c.eax = R32(0x921D04u);  // 004924E1 mov eax, [0x00921D04]
    if (c.eax != c.ebx) {  // 004924E8 jz 0x004924EF
        c.eax = c.eax + 0x4u;  // 004924EA add eax, 0x04
        goto loc_004924F1;  // 004924ED jmp 0x004924F1
    }
    c.eax = 0u;  // 004924EF xor eax, eax
loc_004924F1:
    c.edx = R32(c.eax);  // 004924F1 mov edx, [eax]
    Push(c, c.ecx);  // 004924F3 push ecx
    c.ecx = c.esp;  // 004924F4 mov ecx, esp
    Push(c, 0x48F5B0u);  // 004924F6 push 0x48F5B0
    Push(c, c.ebx);  // 004924FB push ebx
    Push(c, c.ebx);  // 004924FC push ebx
    Push(c, c.ebx);  // 004924FD push ebx
    Push(c, c.ebx);  // 004924FE push ebx
    W32(c.ecx, c.edx);  // 004924FF mov [ecx], edx
    CallAt(c, 0x0011A910, 0x00492506);  // 00492501 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 00492506 add esp, 0x18
    c.ebx = Pop(c);  // 00492509 pop ebx
    return Ret(c);  // 0049250A ret
}

// BroLvl_oran_StartThreads4778E0 (0049F690): threads of 0x4778E0 and 0x49AFB0 on the level object's (0x921D04) entity (+4, Scr_AddThreadImport)
void BroLvl_oran_StartThreads4778E0(X86Context& c) {
    c.eax = R32(0x921D04u);  // 0049F690 mov eax, [0x00921D04]
    if (c.eax != 0) {  // 0049F697 jz 0x0049F69E
        c.ecx = c.eax + 0x4u;  // 0049F699 lea ecx, [eax+0x04]
        goto loc_0049F6A0;  // 0049F69C jmp 0x0049F6A0
    }
    c.ecx = 0u;  // 0049F69E xor ecx, ecx
loc_0049F6A0:
    Push(c, c.ecx);  // 0049F6A0 push ecx
    c.ecx = R32(c.ecx);  // 0049F6A1 mov ecx, [ecx]
    c.eax = c.esp;  // 0049F6A3 mov eax, esp
    Push(c, 0x4778E0u);  // 0049F6A5 push 0x4778E0
    Push(c, 0x0u);  // 0049F6AA push 0x00
    Push(c, 0x0u);  // 0049F6AC push 0x00
    Push(c, 0x0u);  // 0049F6AE push 0x00
    Push(c, 0x0u);  // 0049F6B0 push 0x00
    W32(c.eax, c.ecx);  // 0049F6B2 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x0049F6B9);  // 0049F6B4 call 0x0011A910
    c.eax = R32(0x921D04u);  // 0049F6B9 mov eax, [0x00921D04]
    c.esp = c.esp + 0x18u;  // 0049F6BE add esp, 0x18
    if (c.eax != 0) {  // 0049F6C3 jz 0x0049F6CA
        c.eax = c.eax + 0x4u;  // 0049F6C5 add eax, 0x04
        goto loc_0049F6CC;  // 0049F6C8 jmp 0x0049F6CC
    }
    c.eax = 0u;  // 0049F6CA xor eax, eax
loc_0049F6CC:
    c.edx = R32(c.eax);  // 0049F6CC mov edx, [eax]
    Push(c, c.ecx);  // 0049F6CE push ecx
    c.ecx = c.esp;  // 0049F6CF mov ecx, esp
    Push(c, 0x49AFB0u);  // 0049F6D1 push 0x49AFB0
    Push(c, 0x0u);  // 0049F6D6 push 0x00
    Push(c, 0x0u);  // 0049F6D8 push 0x00
    Push(c, 0x0u);  // 0049F6DA push 0x00
    Push(c, 0x0u);  // 0049F6DC push 0x00
    W32(c.ecx, c.edx);  // 0049F6DE mov [ecx], edx
    CallAt(c, 0x0011A910, 0x0049F6E5);  // 0049F6E0 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0049F6E5 add esp, 0x18
    return Ret(c);  // 0049F6E8 ret
}

// BroLvl_oran_Shutdown (004A6E10): the objects at 0x921D0C and 0x921D10, when there are any, deleted (their deleting destructor, flag 1); the words 0x921D04, 0x921D08, 0x921D0C, 0x921D10, 0x922EE0, 0x922EE4, 0x922EF8 and 0x922EFC cleared; the twelve static hash maps destroyed (StaticHashMap_921D3C .. _921D68_CreateOrDestroy_ORAN with 1)
void BroLvl_oran_Shutdown(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(0x921D0Cu);  // 004A6E10 mov ecx, [0x00921D0C]
    Push(c, c.esi);  // 004A6E16 push esi
    c.esi = 0u;  // 004A6E17 xor esi, esi
    if (c.ecx != c.esi) {  // 004A6E1B jz 0x004A6E23
        c.eax = R32(c.ecx);  // 004A6E1D mov eax, [ecx]
        Push(c, 0x1u);  // 004A6E1F push 0x01
        CallAt(c, R32(c.eax), 0x004A6E23);  // 004A6E21 call [eax]
    }
    c.ecx = R32(0x921D10u);  // 004A6E23 mov ecx, [0x00921D10]
    ua = c.ecx; ub = c.esi;
    W32(0x921D0Cu, c.esi);  // 004A6E2B mov [0x00921D0C], esi
    W32(0x921D04u, c.esi);  // 004A6E31 mov [0x00921D04], esi
    W32(0x922EF8u, c.esi);  // 004A6E37 mov [0x00922EF8], esi
    W32(0x922EE0u, c.esi);  // 004A6E3D mov [0x00922EE0], esi
    if (ua != ub) {  // 004A6E43 jz 0x004A6E4B
        c.edx = R32(c.ecx);  // 004A6E45 mov edx, [ecx]
        Push(c, 0x1u);  // 004A6E47 push 0x01
        CallAt(c, R32(c.edx), 0x004A6E4B);  // 004A6E49 call [edx]
    }
    Push(c, 0x1u);  // 004A6E4B push 0x01
    W32(0x921D10u, c.esi);  // 004A6E4D mov [0x00921D10], esi
    W32(0x921D08u, c.esi);  // 004A6E53 mov [0x00921D08], esi
    W32(0x922EFCu, c.esi);  // 004A6E59 mov [0x00922EFC], esi
    W32(0x922EE4u, c.esi);  // 004A6E5F mov [0x00922EE4], esi
    CallAt(c, 0x004B2B90, 0x004A6E6A);  // 004A6E65 call 0x004B2B90
    Push(c, 0x1u);  // 004A6E6A push 0x01
    CallAt(c, 0x004B3690, 0x004A6E71);  // 004A6E6C call 0x004B3690
    Push(c, 0x1u);  // 004A6E71 push 0x01
    CallAt(c, 0x004B3740, 0x004A6E78);  // 004A6E73 call 0x004B3740
    Push(c, 0x1u);  // 004A6E78 push 0x01
    CallAt(c, 0x004B2C40, 0x004A6E7F);  // 004A6E7A call 0x004B2C40
    Push(c, 0x1u);  // 004A6E7F push 0x01
    CallAt(c, 0x004B2CF0, 0x004A6E86);  // 004A6E81 call 0x004B2CF0
    Push(c, 0x1u);  // 004A6E86 push 0x01
    CallAt(c, 0x004B2DA0, 0x004A6E8D);  // 004A6E88 call 0x004B2DA0
    Push(c, 0x1u);  // 004A6E8D push 0x01
    CallAt(c, 0x004B2E50, 0x004A6E94);  // 004A6E8F call 0x004B2E50
    Push(c, 0x1u);  // 004A6E94 push 0x01
    CallAt(c, 0x004B37F0, 0x004A6E9B);  // 004A6E96 call 0x004B37F0
    Push(c, 0x1u);  // 004A6E9B push 0x01
    CallAt(c, 0x004B2F00, 0x004A6EA2);  // 004A6E9D call 0x004B2F00
    Push(c, 0x1u);  // 004A6EA2 push 0x01
    CallAt(c, 0x004B38A0, 0x004A6EA9);  // 004A6EA4 call 0x004B38A0
    Push(c, 0x1u);  // 004A6EA9 push 0x01
    CallAt(c, 0x004B2FB0, 0x004A6EB0);  // 004A6EAB call 0x004B2FB0
    Push(c, 0x1u);  // 004A6EB0 push 0x01
    CallAt(c, 0x004B3060, 0x004A6EB7);  // 004A6EB2 call 0x004B3060
    c.esp = c.esp + 0x30u;  // 004A6EB7 add esp, 0x30
    c.esi = Pop(c);  // 004A6EBA pop esi
    return Ret(c);  // 004A6EBB ret
}

// AeThreadFunctor7_ent_str_u_u_u_u_u_ORAN_Ctor (004AFD50): constructs a script functor (entity, string, five words): vtable 0x7F8F64, the function and arguments stored, the string copied (ScriptString_Copy) (ret 0x20)
void AeThreadFunctor7_ent_str_u_u_u_u_u_ORAN_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004AFD50 push 0xFFFFFFFF
    Push(c, 0x343138u);  // 004AFD52 push 0x343138
    c.eax = R32(c.fs_base);  // 004AFD57 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004AFD5D push eax
    W32(c.fs_base, c.esp);  // 004AFD5E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004AFD65 push ecx
    Push(c, c.esi);  // 004AFD66 push esi
    c.esi = c.ecx;  // 004AFD67 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 004AFD69 mov [esp+0x04], esi
    c.eax = R32(c.esp + 0x18u);  // 004AFD6D mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 004AFD71 mov ecx, [esp+0x1C]
    W32(c.esi + 0x4u, c.eax);  // 004AFD75 mov [esi+0x04], eax
    c.eax = R32(c.esp + 0x20u);  // 004AFD78 mov eax, [esp+0x20]
    W32(c.esi, 0x7F8F64u);  // 004AFD7C mov dword ptr [esi], 0x7F8F64
    c.edx = R32(c.ecx);  // 004AFD82 mov edx, [ecx]
    Push(c, c.eax);  // 004AFD84 push eax
    c.ecx = c.esi + 0xCu;  // 004AFD85 lea ecx, [esi+0x0C]
    W32(c.esp + 0x14u, 0x0u);  // 004AFD88 mov dword ptr [esp+0x14], 0x00
    W32(c.esi + 0x8u, c.edx);  // 004AFD90 mov [esi+0x08], edx
    CallAt(c, 0x0011D5E0, 0x004AFD98);  // 004AFD93 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x24u);  // 004AFD98 mov ecx, [esp+0x24]
    c.edx = R32(c.ecx);  // 004AFD9C mov edx, [ecx]
    c.eax = R32(c.esp + 0x28u);  // 004AFD9E mov eax, [esp+0x28]
    W32(c.esi + 0x10u, c.edx);  // 004AFDA2 mov [esi+0x10], edx
    c.ecx = R32(c.eax);  // 004AFDA5 mov ecx, [eax]
    c.edx = R32(c.esp + 0x2Cu);  // 004AFDA7 mov edx, [esp+0x2C]
    W32(c.esi + 0x14u, c.ecx);  // 004AFDAB mov [esi+0x14], ecx
    c.eax = R32(c.edx);  // 004AFDAE mov eax, [edx]
    c.ecx = R32(c.esp + 0x30u);  // 004AFDB0 mov ecx, [esp+0x30]
    W32(c.esi + 0x18u, c.eax);  // 004AFDB4 mov [esi+0x18], eax
    c.edx = R32(c.ecx);  // 004AFDB7 mov edx, [ecx]
    c.eax = R32(c.esp + 0x34u);  // 004AFDB9 mov eax, [esp+0x34]
    W32(c.esi + 0x1Cu, c.edx);  // 004AFDBD mov [esi+0x1C], edx
    c.ecx = R32(c.eax);  // 004AFDC0 mov ecx, [eax]
    W32(c.esi + 0x20u, c.ecx);  // 004AFDC2 mov [esi+0x20], ecx
    c.ecx = R32(c.esp + 0x8u);  // 004AFDC5 mov ecx, [esp+0x08]
    c.eax = c.esi;  // 004AFDC9 mov eax, esi
    c.esi = Pop(c);  // 004AFDCB pop esi
    W32(c.fs_base, c.ecx);  // 004AFDCC mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 004AFDD3 add esp, 0x10
    return Ret(c, 0x20);  // 004AFDD6 ret 0x20
}

// AeThreadFunctor5_ent_str_str_u_u_ORAN_Ctor (004AFF30): constructs a script functor (entity, string, string, word, word): vtable 0x7F8F88, the function and arguments stored, the strings copied (ScriptString_Copy) (ret 0x18)
void AeThreadFunctor5_ent_str_str_u_u_ORAN_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004AFF30 push 0xFFFFFFFF
    Push(c, 0x3431A3u);  // 004AFF32 push 0x3431A3
    c.eax = R32(c.fs_base);  // 004AFF37 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004AFF3D push eax
    W32(c.fs_base, c.esp);  // 004AFF3E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004AFF45 push ecx
    Push(c, c.esi);  // 004AFF46 push esi
    c.esi = c.ecx;  // 004AFF47 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 004AFF49 mov [esp+0x04], esi
    c.eax = R32(c.esp + 0x18u);  // 004AFF4D mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 004AFF51 mov ecx, [esp+0x1C]
    W32(c.esi + 0x4u, c.eax);  // 004AFF55 mov [esi+0x04], eax
    c.eax = R32(c.esp + 0x20u);  // 004AFF58 mov eax, [esp+0x20]
    W32(c.esi, 0x7F8F88u);  // 004AFF5C mov dword ptr [esi], 0x7F8F88
    c.edx = R32(c.ecx);  // 004AFF62 mov edx, [ecx]
    Push(c, c.eax);  // 004AFF64 push eax
    c.ecx = c.esi + 0xCu;  // 004AFF65 lea ecx, [esi+0x0C]
    W32(c.esp + 0x14u, 0x0u);  // 004AFF68 mov dword ptr [esp+0x14], 0x00
    W32(c.esi + 0x8u, c.edx);  // 004AFF70 mov [esi+0x08], edx
    CallAt(c, 0x0011D5E0, 0x004AFF78);  // 004AFF73 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x24u);  // 004AFF78 mov ecx, [esp+0x24]
    Push(c, c.ecx);  // 004AFF7C push ecx
    c.ecx = c.esi + 0x10u;  // 004AFF7D lea ecx, [esi+0x10]
    W8(c.esp + 0x14u, uint8_t(0x1u));  // 004AFF80 mov byte ptr [esp+0x14], 0x01
    CallAt(c, 0x0011D5E0, 0x004AFF8A);  // 004AFF85 call 0x0011D5E0
    c.edx = R32(c.esp + 0x28u);  // 004AFF8A mov edx, [esp+0x28]
    c.eax = R32(c.edx);  // 004AFF8E mov eax, [edx]
    c.ecx = R32(c.esp + 0x2Cu);  // 004AFF90 mov ecx, [esp+0x2C]
    W32(c.esi + 0x14u, c.eax);  // 004AFF94 mov [esi+0x14], eax
    c.edx = R32(c.ecx);  // 004AFF97 mov edx, [ecx]
    c.ecx = R32(c.esp + 0x8u);  // 004AFF99 mov ecx, [esp+0x08]
    W32(c.esi + 0x18u, c.edx);  // 004AFF9D mov [esi+0x18], edx
    c.eax = c.esi;  // 004AFFA0 mov eax, esi
    c.esi = Pop(c);  // 004AFFA2 pop esi
    W32(c.fs_base, c.ecx);  // 004AFFA3 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 004AFFAA add esp, 0x10
    return Ret(c, 0x18);  // 004AFFAD ret 0x18
}

// AeThreadFunctor5_ent_str_str_u_u_Invoke_ORAN (004AFFB0): runs a script functor (entity, string, string, word, word): its function (+4) called with copies of its arguments, the strings (+0xC, +0x10) copied (ScriptString_Copy); in an SEH frame
void AeThreadFunctor5_ent_str_str_u_u_Invoke_ORAN(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004AFFB0 push 0xFFFFFFFF
    Push(c, 0x343158u);  // 004AFFB2 push 0x343158
    c.eax = R32(c.fs_base);  // 004AFFB7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004AFFBD push eax
    W32(c.fs_base, c.esp);  // 004AFFBE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 004AFFC5 sub esp, 0x08
    Push(c, c.esi);  // 004AFFC8 push esi
    c.esi = c.ecx;  // 004AFFC9 mov esi, ecx
    c.eax = R32(c.esi + 0x18u);  // 004AFFCB mov eax, [esi+0x18]
    c.ecx = R32(c.esi + 0x14u);  // 004AFFCE mov ecx, [esi+0x14]
    Push(c, c.eax);  // 004AFFD1 push eax
    Push(c, c.ecx);  // 004AFFD2 push ecx
    Push(c, c.ecx);  // 004AFFD3 push ecx
    c.edx = c.esi + 0x10u;  // 004AFFD4 lea edx, [esi+0x10]
    c.ecx = c.esp;  // 004AFFD7 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 004AFFD9 mov [esp+0x10], esp
    Push(c, c.edx);  // 004AFFDD push edx
    CallAt(c, 0x0011D5E0, 0x004AFFE3);  // 004AFFDE call 0x0011D5E0
    Push(c, c.ecx);  // 004AFFE3 push ecx
    c.eax = c.esi + 0xCu;  // 004AFFE4 lea eax, [esi+0x0C]
    c.ecx = c.esp;  // 004AFFE7 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 004AFFE9 mov [esp+0x18], esp
    Push(c, c.eax);  // 004AFFED push eax
    W32(c.esp + 0x28u, 0x0u);  // 004AFFEE mov dword ptr [esp+0x28], 0x00
    CallAt(c, 0x0011D5E0, 0x004AFFFB);  // 004AFFF6 call 0x0011D5E0
    Push(c, c.ecx);  // 004AFFFB push ecx
    c.ecx = R32(c.esi + 0x8u);  // 004AFFFC mov ecx, [esi+0x08]
    c.eax = c.esp;  // 004AFFFF mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004B0001 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 004B0005 mov [eax], ecx
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 004B0007 mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, R32(c.esi + 0x4u), 0x004B0012);  // 004B000F call [esi+0x04]
    c.ecx = R32(c.esp + 0x20u);  // 004B0012 mov ecx, [esp+0x20]
    c.esp = c.esp + 0x14u;  // 004B0016 add esp, 0x14
    W32(c.fs_base, c.ecx);  // 004B0019 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004B0020 pop esi
    c.esp = c.esp + 0x14u;  // 004B0021 add esp, 0x14
    return Ret(c);  // 004B0024 ret
}

// AeThreadFunctor8_ent_vec_u_u_vec_u_u_u_ORAN_Ctor (004B01F0): constructs a script functor (entity, vector, word, word, vector, word, word, word): vtable 0x7F8FD0, the function and arguments stored (ret 0x24)
void AeThreadFunctor8_ent_vec_u_u_vec_u_u_u_ORAN_Ctor(X86Context& c) {
    c.edx = R32(c.esp + 0x8u);  // 004B01F0 mov edx, [esp+0x08]
    c.eax = c.ecx;  // 004B01F4 mov eax, ecx
    c.ecx = R32(c.esp + 0x4u);  // 004B01F6 mov ecx, [esp+0x04]
    W32(c.eax + 0x4u, c.ecx);  // 004B01FA mov [eax+0x04], ecx
    W32(c.eax, 0x7F8FD0u);  // 004B01FD mov dword ptr [eax], 0x7F8FD0
    c.ecx = R32(c.edx);  // 004B0203 mov ecx, [edx]
    W32(c.eax + 0x8u, c.ecx);  // 004B0205 mov [eax+0x08], ecx
    c.ecx = R32(c.esp + 0xCu);  // 004B0208 mov ecx, [esp+0x0C]
    Push(c, c.esi);  // 004B020C push esi
    c.esi = R32(c.ecx);  // 004B020D mov esi, [ecx]
    c.edx = c.eax + 0xCu;  // 004B020F lea edx, [eax+0x0C]
    W32(c.edx, c.esi);  // 004B0212 mov [edx], esi
    c.esi = R32(c.ecx + 0x4u);  // 004B0214 mov esi, [ecx+0x04]
    W32(c.edx + 0x4u, c.esi);  // 004B0217 mov [edx+0x04], esi
    c.ecx = R32(c.ecx + 0x8u);  // 004B021A mov ecx, [ecx+0x08]
    W32(c.edx + 0x8u, c.ecx);  // 004B021D mov [edx+0x08], ecx
    c.edx = R32(c.esp + 0x14u);  // 004B0220 mov edx, [esp+0x14]
    c.ecx = R32(c.edx);  // 004B0224 mov ecx, [edx]
    c.edx = R32(c.esp + 0x18u);  // 004B0226 mov edx, [esp+0x18]
    W32(c.eax + 0x18u, c.ecx);  // 004B022A mov [eax+0x18], ecx
    c.ecx = R32(c.edx);  // 004B022D mov ecx, [edx]
    W32(c.eax + 0x1Cu, c.ecx);  // 004B022F mov [eax+0x1C], ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 004B0232 mov ecx, [esp+0x1C]
    c.esi = R32(c.ecx);  // 004B0236 mov esi, [ecx]
    c.edx = c.eax + 0x20u;  // 004B0238 lea edx, [eax+0x20]
    W32(c.edx, c.esi);  // 004B023B mov [edx], esi
    c.esi = R32(c.ecx + 0x4u);  // 004B023D mov esi, [ecx+0x04]
    W32(c.edx + 0x4u, c.esi);  // 004B0240 mov [edx+0x04], esi
    c.ecx = R32(c.ecx + 0x8u);  // 004B0243 mov ecx, [ecx+0x08]
    W32(c.edx + 0x8u, c.ecx);  // 004B0246 mov [edx+0x08], ecx
    c.edx = R32(c.esp + 0x20u);  // 004B0249 mov edx, [esp+0x20]
    c.ecx = R32(c.edx);  // 004B024D mov ecx, [edx]
    c.edx = R32(c.esp + 0x24u);  // 004B024F mov edx, [esp+0x24]
    W32(c.eax + 0x2Cu, c.ecx);  // 004B0253 mov [eax+0x2C], ecx
    c.ecx = R32(c.edx);  // 004B0256 mov ecx, [edx]
    c.edx = R32(c.esp + 0x28u);  // 004B0258 mov edx, [esp+0x28]
    W32(c.eax + 0x30u, c.ecx);  // 004B025C mov [eax+0x30], ecx
    c.ecx = R32(c.edx);  // 004B025F mov ecx, [edx]
    W32(c.eax + 0x34u, c.ecx);  // 004B0261 mov [eax+0x34], ecx
    c.esi = Pop(c);  // 004B0264 pop esi
    return Ret(c, 0x24);  // 004B0265 ret 0x24
}

// AeThreadFunctor8_ent_vec_u_u_vec_u_u_u_Invoke_ORAN (004B0270): runs a script functor (entity, vector, word, word, vector, word, word, word): its function (+4) called with copies of its arguments (+8 .. +0x34, the vectors +0xC and +0x20 by value)
void AeThreadFunctor8_ent_vec_u_u_vec_u_u_u_Invoke_ORAN(X86Context& c) {
    c.eax = R32(c.ecx + 0x34u);  // 004B0270 mov eax, [ecx+0x34]
    c.edx = R32(c.ecx + 0x30u);  // 004B0273 mov edx, [ecx+0x30]
    Push(c, c.esi);  // 004B0276 push esi
    Push(c, c.eax);  // 004B0277 push eax
    c.eax = R32(c.ecx + 0x2Cu);  // 004B0278 mov eax, [ecx+0x2C]
    Push(c, c.edx);  // 004B027B push edx
    Push(c, c.eax);  // 004B027C push eax
    c.esp = c.esp - 0xCu;  // 004B027D sub esp, 0x0C
    c.edx = c.ecx + 0x20u;  // 004B0280 lea edx, [ecx+0x20]
    c.esi = R32(c.edx);  // 004B0283 mov esi, [edx]
    c.eax = c.esp;  // 004B0285 mov eax, esp
    W32(c.eax, c.esi);  // 004B0287 mov [eax], esi
    c.esi = R32(c.edx + 0x4u);  // 004B0289 mov esi, [edx+0x04]
    c.edx = R32(c.edx + 0x8u);  // 004B028C mov edx, [edx+0x08]
    W32(c.eax + 0x4u, c.esi);  // 004B028F mov [eax+0x04], esi
    W32(c.eax + 0x8u, c.edx);  // 004B0292 mov [eax+0x08], edx
    c.eax = R32(c.ecx + 0x1Cu);  // 004B0295 mov eax, [ecx+0x1C]
    c.edx = R32(c.ecx + 0x18u);  // 004B0298 mov edx, [ecx+0x18]
    Push(c, c.eax);  // 004B029B push eax
    Push(c, c.edx);  // 004B029C push edx
    c.eax = c.ecx + 0xCu;  // 004B029D lea eax, [ecx+0x0C]
    c.esi = R32(c.eax);  // 004B02A0 mov esi, [eax]
    c.esp = c.esp - 0xCu;  // 004B02A2 sub esp, 0x0C
    c.edx = c.esp;  // 004B02A5 mov edx, esp
    W32(c.edx, c.esi);  // 004B02A7 mov [edx], esi
    c.esi = R32(c.eax + 0x4u);  // 004B02A9 mov esi, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004B02AC mov eax, [eax+0x08]
    W32(c.edx + 0x4u, c.esi);  // 004B02AF mov [edx+0x04], esi
    W32(c.edx + 0x8u, c.eax);  // 004B02B2 mov [edx+0x08], eax
    c.edx = R32(c.ecx + 0x8u);  // 004B02B5 mov edx, [ecx+0x08]
    Push(c, c.ecx);  // 004B02B8 push ecx
    c.eax = c.esp;  // 004B02B9 mov eax, esp
    W32(c.eax, c.edx);  // 004B02BB mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x004B02C0);  // 004B02BD call [ecx+0x04]
    c.esp = c.esp + 0x30u;  // 004B02C0 add esp, 0x30
    c.esi = Pop(c);  // 004B02C3 pop esi
    return Ret(c);  // 004B02C4 ret
}

// Scr_StartThread_ent_u_u_b_u_ORAN (004B06C0): a script functor (entity, word, word, bool, word; vtable 0x7F8F4C) made with memory from the script interface's 0x922928 (none when it gives none) and started through 0x92216C with the other arguments
void Scr_StartThread_ent_u_u_b_u_ORAN(X86Context& c) {
    Push(c, 0x1Cu);  // 004B06C0 push 0x1C
    CallAt(c, R32(0x922928u), 0x004B06C8);  // 004B06C2 call [0x00922928]
    c.ecx = R32(c.esp + 0x1Cu);  // 004B06C8 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 004B06CC add esp, 0x04
    if (c.eax != 0) {  // 004B06D1 jz 0x004B0709
        c.edx = R32(c.esp + 0x14u);  // 004B06D3 mov edx, [esp+0x14]
        W32(c.eax + 0x4u, c.edx);  // 004B06D7 mov [eax+0x04], edx
        c.edx = R32(c.esp + 0x1Cu);  // 004B06DA mov edx, [esp+0x1C]
        W32(c.eax, 0x7F8F4Cu);  // 004B06DE mov dword ptr [eax], 0x7F8F4C
        W32(c.eax + 0x8u, c.ecx);  // 004B06E4 mov [eax+0x08], ecx
        c.edx = R32(c.edx);  // 004B06E7 mov edx, [edx]
        W32(c.eax + 0xCu, c.edx);  // 004B06E9 mov [eax+0x0C], edx
        c.edx = R32(c.esp + 0x20u);  // 004B06EC mov edx, [esp+0x20]
        c.edx = R32(c.edx);  // 004B06F0 mov edx, [edx]
        W32(c.eax + 0x10u, c.edx);  // 004B06F2 mov [eax+0x10], edx
        c.edx = R32(c.esp + 0x24u);  // 004B06F5 mov edx, [esp+0x24]
        SetLow8(c.edx, uint32_t(R8(c.edx)));  // 004B06F9 mov dl, byte ptr [edx]
        W8(c.eax + 0x14u, uint8_t((c.edx & 0xFF)));  // 004B06FB mov byte ptr [eax+0x14], dl
        c.edx = R32(c.esp + 0x28u);  // 004B06FE mov edx, [esp+0x28]
        c.edx = R32(c.edx);  // 004B0702 mov edx, [edx]
        W32(c.eax + 0x18u, c.edx);  // 004B0704 mov [eax+0x18], edx
        goto loc_004B070B;  // 004B0707 jmp 0x004B070B
    }
    c.eax = 0u;  // 004B0709 xor eax, eax
loc_004B070B:
    c.edx = R32(c.esp + 0x4u);  // 004B070B mov edx, [esp+0x04]
    Push(c, c.edx);  // 004B070F push edx
    c.edx = R32(c.esp + 0xCu);  // 004B0710 mov edx, [esp+0x0C]
    Push(c, c.eax);  // 004B0714 push eax
    c.eax = R32(c.esp + 0x18u);  // 004B0715 mov eax, [esp+0x18]
    Push(c, c.ecx);  // 004B0719 push ecx
    c.ecx = R32(c.esp + 0x18u);  // 004B071A mov ecx, [esp+0x18]
    Push(c, c.eax);  // 004B071E push eax
    Push(c, c.ecx);  // 004B071F push ecx
    Push(c, c.edx);  // 004B0720 push edx
    CallAt(c, R32(0x92216Cu), 0x004B0727);  // 004B0721 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004B0727 add esp, 0x18
    return Ret(c);  // 004B072A ret
}

// Scr_StartThread_ent_u_u_b_u_b_ORAN (004B0730): a script functor (entity, word, word, bool, word, bool; vtable 0x7F8F58) made with memory from the script interface's 0x922928 (none when it gives none) and started through 0x92216C with the other arguments
void Scr_StartThread_ent_u_u_b_u_b_ORAN(X86Context& c) {
    Push(c, 0x20u);  // 004B0730 push 0x20
    CallAt(c, R32(0x922928u), 0x004B0738);  // 004B0732 call [0x00922928]
    c.ecx = R32(c.esp + 0x1Cu);  // 004B0738 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 004B073C add esp, 0x04
    if (c.eax != 0) {  // 004B0741 jz 0x004B0782
        c.edx = R32(c.esp + 0x14u);  // 004B0743 mov edx, [esp+0x14]
        W32(c.eax + 0x4u, c.edx);  // 004B0747 mov [eax+0x04], edx
        c.edx = R32(c.esp + 0x1Cu);  // 004B074A mov edx, [esp+0x1C]
        W32(c.eax, 0x7F8F58u);  // 004B074E mov dword ptr [eax], 0x7F8F58
        W32(c.eax + 0x8u, c.ecx);  // 004B0754 mov [eax+0x08], ecx
        c.edx = R32(c.edx);  // 004B0757 mov edx, [edx]
        W32(c.eax + 0xCu, c.edx);  // 004B0759 mov [eax+0x0C], edx
        c.edx = R32(c.esp + 0x20u);  // 004B075C mov edx, [esp+0x20]
        c.edx = R32(c.edx);  // 004B0760 mov edx, [edx]
        W32(c.eax + 0x10u, c.edx);  // 004B0762 mov [eax+0x10], edx
        c.edx = R32(c.esp + 0x24u);  // 004B0765 mov edx, [esp+0x24]
        SetLow8(c.edx, uint32_t(R8(c.edx)));  // 004B0769 mov dl, byte ptr [edx]
        W8(c.eax + 0x14u, uint8_t((c.edx & 0xFF)));  // 004B076B mov byte ptr [eax+0x14], dl
        c.edx = R32(c.esp + 0x28u);  // 004B076E mov edx, [esp+0x28]
        c.edx = R32(c.edx);  // 004B0772 mov edx, [edx]
        W32(c.eax + 0x18u, c.edx);  // 004B0774 mov [eax+0x18], edx
        c.edx = R32(c.esp + 0x2Cu);  // 004B0777 mov edx, [esp+0x2C]
        SetLow8(c.edx, uint32_t(R8(c.edx)));  // 004B077B mov dl, byte ptr [edx]
        W8(c.eax + 0x1Cu, uint8_t((c.edx & 0xFF)));  // 004B077D mov byte ptr [eax+0x1C], dl
        goto loc_004B0784;  // 004B0780 jmp 0x004B0784
    }
    c.eax = 0u;  // 004B0782 xor eax, eax
loc_004B0784:
    c.edx = R32(c.esp + 0x4u);  // 004B0784 mov edx, [esp+0x04]
    Push(c, c.edx);  // 004B0788 push edx
    c.edx = R32(c.esp + 0xCu);  // 004B0789 mov edx, [esp+0x0C]
    Push(c, c.eax);  // 004B078D push eax
    c.eax = R32(c.esp + 0x18u);  // 004B078E mov eax, [esp+0x18]
    Push(c, c.ecx);  // 004B0792 push ecx
    c.ecx = R32(c.esp + 0x18u);  // 004B0793 mov ecx, [esp+0x18]
    Push(c, c.eax);  // 004B0797 push eax
    Push(c, c.ecx);  // 004B0798 push ecx
    Push(c, c.edx);  // 004B0799 push edx
    CallAt(c, R32(0x92216Cu), 0x004B07A0);  // 004B079A call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004B07A0 add esp, 0x18
    return Ret(c);  // 004B07A3 ret
}

// Scr_StartThread_ent_str_str_u_u_ORAN (004B0A50): a script functor (entity, string, string, word, word) made with memory from the script interface's 0x922928 (AeThreadFunctor5_ent_str_str_u_u_ORAN_Ctor; none when it gives none) and started through 0x92216C with the other arguments; in an SEH frame
void Scr_StartThread_ent_str_str_u_u_ORAN(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 004B0A50 push 0xFFFFFFFF
    Push(c, 0x34322Bu);  // 004B0A52 push 0x34322B
    c.eax = R32(c.fs_base);  // 004B0A57 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004B0A5D push eax
    W32(c.fs_base, c.esp);  // 004B0A5E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004B0A65 push ecx
    Push(c, 0x1Cu);  // 004B0A66 push 0x1C
    CallAt(c, R32(0x922928u), 0x004B0A6E);  // 004B0A68 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004B0A6E add esp, 0x04
    W32(c.esp, c.eax);  // 004B0A71 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 004B0A76 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 004B0A7E jz 0x004B0AA7
        c.ecx = R32(c.esp + 0x38u);  // 004B0A80 mov ecx, [esp+0x38]
        c.edx = R32(c.esp + 0x34u);  // 004B0A84 mov edx, [esp+0x34]
        Push(c, c.ecx);  // 004B0A88 push ecx
        c.ecx = R32(c.esp + 0x34u);  // 004B0A89 mov ecx, [esp+0x34]
        Push(c, c.edx);  // 004B0A8D push edx
        c.edx = R32(c.esp + 0x34u);  // 004B0A8E mov edx, [esp+0x34]
        Push(c, c.ecx);  // 004B0A92 push ecx
        Push(c, c.edx);  // 004B0A93 push edx
        c.edx = R32(c.esp + 0x34u);  // 004B0A94 mov edx, [esp+0x34]
        c.ecx = c.esp + 0x38u;  // 004B0A98 lea ecx, [esp+0x38]
        Push(c, c.ecx);  // 004B0A9C push ecx
        Push(c, c.edx);  // 004B0A9D push edx
        c.ecx = c.eax;  // 004B0A9E mov ecx, eax
        CallAt(c, 0x004AFF30, 0x004B0AA5);  // 004B0AA0 call 0x004AFF30
        goto loc_004B0AA9;  // 004B0AA5 jmp 0x004B0AA9
    }
    c.eax = 0u;  // 004B0AA7 xor eax, eax
loc_004B0AA9:
    c.ecx = R32(c.esp + 0x14u);  // 004B0AA9 mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x28u);  // 004B0AAD mov edx, [esp+0x28]
    Push(c, c.ecx);  // 004B0AB1 push ecx
    c.ecx = R32(c.esp + 0x20u);  // 004B0AB2 mov ecx, [esp+0x20]
    Push(c, c.eax);  // 004B0AB6 push eax
    c.eax = R32(c.esp + 0x28u);  // 004B0AB7 mov eax, [esp+0x28]
    Push(c, c.edx);  // 004B0ABB push edx
    c.edx = R32(c.esp + 0x24u);  // 004B0ABC mov edx, [esp+0x24]
    Push(c, c.eax);  // 004B0AC0 push eax
    Push(c, c.ecx);  // 004B0AC1 push ecx
    Push(c, c.edx);  // 004B0AC2 push edx
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 004B0AC3 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x004B0AD1);  // 004B0ACB call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 004B0AD1 mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 004B0AD5 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 004B0ADC add esp, 0x28
    return Ret(c);  // 004B0ADF ret
}

// Scr_StartThread_ent_u_vec_vec_ORAN (004B0CD0): a script functor (entity, word, vector, vector; vtable 0x7F8FDC) made with memory from the script interface's 0x922928 (none when it gives none) and started through 0x92216C with the other arguments
void Scr_StartThread_ent_u_vec_vec_ORAN(X86Context& c) {
    Push(c, 0x28u);  // 004B0CD0 push 0x28
    CallAt(c, R32(0x922928u), 0x004B0CD8);  // 004B0CD2 call [0x00922928]
    c.ecx = R32(c.esp + 0x1Cu);  // 004B0CD8 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 004B0CDC add esp, 0x04
    if (c.eax != 0) {  // 004B0CE1 jz 0x004B0D30
        c.edx = R32(c.esp + 0x14u);  // 004B0CE3 mov edx, [esp+0x14]
        W32(c.eax + 0x4u, c.edx);  // 004B0CE7 mov [eax+0x04], edx
        c.edx = R32(c.esp + 0x1Cu);  // 004B0CEA mov edx, [esp+0x1C]
        Push(c, c.esi);  // 004B0CEE push esi
        c.esi = R32(c.esp + 0x24u);  // 004B0CEF mov esi, [esp+0x24]
        W32(c.eax, 0x7F8FDCu);  // 004B0CF3 mov dword ptr [eax], 0x7F8FDC
        W32(c.eax + 0x8u, c.ecx);  // 004B0CF9 mov [eax+0x08], ecx
        c.edx = R32(c.edx);  // 004B0CFC mov edx, [edx]
        W32(c.eax + 0xCu, c.edx);  // 004B0CFE mov [eax+0x0C], edx
        Push(c, c.edi);  // 004B0D01 push edi
        c.edi = R32(c.esi);  // 004B0D02 mov edi, [esi]
        c.edx = c.eax + 0x10u;  // 004B0D04 lea edx, [eax+0x10]
        W32(c.edx, c.edi);  // 004B0D07 mov [edx], edi
        c.edi = R32(c.esi + 0x4u);  // 004B0D09 mov edi, [esi+0x04]
        W32(c.edx + 0x4u, c.edi);  // 004B0D0C mov [edx+0x04], edi
        c.esi = R32(c.esi + 0x8u);  // 004B0D0F mov esi, [esi+0x08]
        W32(c.edx + 0x8u, c.esi);  // 004B0D12 mov [edx+0x08], esi
        c.esi = R32(c.esp + 0x2Cu);  // 004B0D15 mov esi, [esp+0x2C]
        c.edi = R32(c.esi);  // 004B0D19 mov edi, [esi]
        c.edx = c.eax + 0x1Cu;  // 004B0D1B lea edx, [eax+0x1C]
        W32(c.edx, c.edi);  // 004B0D1E mov [edx], edi
        c.edi = R32(c.esi + 0x4u);  // 004B0D20 mov edi, [esi+0x04]
        W32(c.edx + 0x4u, c.edi);  // 004B0D23 mov [edx+0x04], edi
        c.esi = R32(c.esi + 0x8u);  // 004B0D26 mov esi, [esi+0x08]
        c.edi = Pop(c);  // 004B0D29 pop edi
        W32(c.edx + 0x8u, c.esi);  // 004B0D2A mov [edx+0x08], esi
        c.esi = Pop(c);  // 004B0D2D pop esi
        goto loc_004B0D32;  // 004B0D2E jmp 0x004B0D32
    }
    c.eax = 0u;  // 004B0D30 xor eax, eax
loc_004B0D32:
    c.edx = R32(c.esp + 0x4u);  // 004B0D32 mov edx, [esp+0x04]
    Push(c, c.edx);  // 004B0D36 push edx
    c.edx = R32(c.esp + 0xCu);  // 004B0D37 mov edx, [esp+0x0C]
    Push(c, c.eax);  // 004B0D3B push eax
    c.eax = R32(c.esp + 0x18u);  // 004B0D3C mov eax, [esp+0x18]
    Push(c, c.ecx);  // 004B0D40 push ecx
    c.ecx = R32(c.esp + 0x18u);  // 004B0D41 mov ecx, [esp+0x18]
    Push(c, c.eax);  // 004B0D45 push eax
    Push(c, c.ecx);  // 004B0D46 push ecx
    Push(c, c.edx);  // 004B0D47 push edx
    CallAt(c, R32(0x92216Cu), 0x004B0D4E);  // 004B0D48 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004B0D4E add esp, 0x18
    return Ret(c);  // 004B0D51 ret
}

// PtrArray_PushBack_ORAN (004B1370): (value*) thiscall on an array {data, capacity, count}: when full, a new block of count + 4 words (Scr_Alloc) with the old words copied and the old block freed (Scr_Free); the value appended (ret 4)
void PtrArray_PushBack_ORAN(X86Context& c) {
    Push(c, c.esi);  // 004B1370 push esi
    c.esi = c.ecx;  // 004B1371 mov esi, ecx
    c.eax = R32(c.esi + 0x8u);  // 004B1373 mov eax, [esi+0x08]
    if (c.eax < R32(c.esi + 0x4u)) goto loc_004B13C6;  // 004B1379 jb 0x004B13C6
    Push(c, c.ebx);  // 004B137B push ebx
    Push(c, c.edi);  // 004B137C push edi
    c.ebx = c.eax + 0x4u;  // 004B137D lea ebx, [eax+0x04]
    c.eax = c.ebx * 4;  // 004B1380 lea eax, [ebx*4]
    Push(c, 0x4u);  // 004B1387 push 0x04
    Push(c, c.eax);  // 004B1389 push eax
    CallAt(c, 0x002FB3D0, 0x004B138F);  // 004B138A call 0x002FB3D0
    c.ecx = R32(c.esi + 0x8u);  // 004B138F mov ecx, [esi+0x08]
    c.edi = c.eax;  // 004B1392 mov edi, eax
    c.esp = c.esp + 0x8u;  // 004B1394 add esp, 0x08
    c.eax = 0u;  // 004B1397 xor eax, eax
    if (int32_t(c.ecx) == 0) goto loc_004B13B0;  // 004B139B jbe 0x004B13B0
    c.ecx = c.ecx;  // 004B139D lea ecx, [ecx]
loc_004B13A0:
    c.ecx = R32(c.esi);  // 004B13A0 mov ecx, [esi]
    c.edx = R32(c.ecx + c.eax * 4);  // 004B13A2 mov edx, [ecx+eax*4]
    W32(c.edi + c.eax * 4, c.edx);  // 004B13A5 mov [edi+eax*4], edx
    c.ecx = R32(c.esi + 0x8u);  // 004B13A8 mov ecx, [esi+0x08]
    c.eax = c.eax + 1u;  // 004B13AB inc eax
    if (c.eax < c.ecx) goto loc_004B13A0;  // 004B13AE jb 0x004B13A0
loc_004B13B0:
    c.eax = R32(c.esi);  // 004B13B0 mov eax, [esi]
    if (c.eax != 0) {  // 004B13B4 jz 0x004B13BF
        Push(c, c.eax);  // 004B13B6 push eax
        CallAt(c, 0x002F5E10, 0x004B13BC);  // 004B13B7 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004B13BC add esp, 0x04
    }
    W32(c.esi, c.edi);  // 004B13BF mov [esi], edi
    c.edi = Pop(c);  // 004B13C1 pop edi
    W32(c.esi + 0x4u, c.ebx);  // 004B13C2 mov [esi+0x04], ebx
    c.ebx = Pop(c);  // 004B13C5 pop ebx
loc_004B13C6:
    c.eax = R32(c.esi + 0x8u);  // 004B13C6 mov eax, [esi+0x08]
    c.edx = R32(c.esp + 0x8u);  // 004B13C9 mov edx, [esp+0x08]
    c.ecx = R32(c.esi);  // 004B13CD mov ecx, [esi]
    c.edx = R32(c.edx);  // 004B13CF mov edx, [edx]
    W32(c.ecx + c.eax * 4, c.edx);  // 004B13D1 mov [ecx+eax*4], edx
    W32(c.esi + 0x8u, R32(c.esi + 0x8u) + 1u);  // 004B13D4 inc [esi+0x08]
    c.esi = Pop(c);  // 004B13D7 pop esi
    return Ret(c, 0x4);  // 004B13D8 ret 0x04
}

// PtrPairArray_PushBack_ORAN (004B1470): (pair*) thiscall on an array {data, capacity, count} of 8-byte pairs: when full, a new block of count + 4 pairs (PtrPairs_NewZeroed_ORAN) with the old pairs copied and the old block freed (Scr_Free); the pair appended (ret 4)
void PtrPairArray_PushBack_ORAN(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 004B1470 push esi
    c.esi = c.ecx;  // 004B1471 mov esi, ecx
    c.eax = R32(c.esi + 0x8u);  // 004B1473 mov eax, [esi+0x08]
    ua = c.eax; ub = R32(c.esi + 0x4u);
    Push(c, c.edi);  // 004B1479 push edi
    if (ua < ub) goto loc_004B14C2;  // 004B147A jb 0x004B14C2
    Push(c, c.ebx);  // 004B147C push ebx
    c.ebx = c.eax + 0x4u;  // 004B147D lea ebx, [eax+0x04]
    c.eax = c.eax + 1u;  // 004B1480 inc eax
    Push(c, c.eax);  // 004B1481 push eax
    Push(c, c.ebx);  // 004B1482 push ebx
    c.ecx = c.esi;  // 004B1483 mov ecx, esi
    CallAt(c, 0x004B0340, 0x004B148A);  // 004B1485 call 0x004B0340
    c.ecx = R32(c.esi + 0x8u);  // 004B148A mov ecx, [esi+0x08]
    c.edi = c.eax;  // 004B148D mov edi, eax
    c.eax = 0u;  // 004B148F xor eax, eax
    if (int32_t(c.ecx) == 0) goto loc_004B14AD;  // 004B1493 jbe 0x004B14AD
loc_004B1495:
    c.ecx = R32(c.esi);  // 004B1495 mov ecx, [esi]
    c.edx = R32(c.ecx + c.eax * 8);  // 004B1497 mov edx, [ecx+eax*8]
    W32(c.edi + c.eax * 8, c.edx);  // 004B149A mov [edi+eax*8], edx
    c.ecx = R32(c.ecx + c.eax * 8 + 0x4u);  // 004B149D mov ecx, [ecx+eax*8+0x04]
    W32(c.edi + c.eax * 8 + 0x4u, c.ecx);  // 004B14A1 mov [edi+eax*8+0x04], ecx
    c.ecx = R32(c.esi + 0x8u);  // 004B14A5 mov ecx, [esi+0x08]
    c.eax = c.eax + 1u;  // 004B14A8 inc eax
    if (c.eax < c.ecx) goto loc_004B1495;  // 004B14AB jb 0x004B1495
loc_004B14AD:
    c.eax = R32(c.esi);  // 004B14AD mov eax, [esi]
    if (c.eax != 0) {  // 004B14B1 jz 0x004B14BC
        Push(c, c.eax);  // 004B14B3 push eax
        CallAt(c, 0x002F5E10, 0x004B14B9);  // 004B14B4 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004B14B9 add esp, 0x04
    }
    W32(c.esi + 0x4u, c.ebx);  // 004B14BC mov [esi+0x04], ebx
    W32(c.esi, c.edi);  // 004B14BF mov [esi], edi
    c.ebx = Pop(c);  // 004B14C1 pop ebx
loc_004B14C2:
    c.edx = R32(c.esi + 0x8u);  // 004B14C2 mov edx, [esi+0x08]
    c.eax = R32(c.esp + 0xCu);  // 004B14C5 mov eax, [esp+0x0C]
    c.edi = R32(c.eax);  // 004B14C9 mov edi, [eax]
    c.ecx = R32(c.esi);  // 004B14CB mov ecx, [esi]
    W32(c.ecx + c.edx * 8, c.edi);  // 004B14CD mov [ecx+edx*8], edi
    c.eax = R32(c.eax + 0x4u);  // 004B14D0 mov eax, [eax+0x04]
    W32(c.ecx + c.edx * 8 + 0x4u, c.eax);  // 004B14D3 mov [ecx+edx*8+0x04], eax
    c.eax = R32(c.esi + 0x8u);  // 004B14D7 mov eax, [esi+0x08]
    c.eax = c.eax + 1u;  // 004B14DA inc eax
    c.edi = Pop(c);  // 004B14DB pop edi
    W32(c.esi + 0x8u, c.eax);  // 004B14DC mov [esi+0x08], eax
    c.esi = Pop(c);  // 004B14DF pop esi
    return Ret(c, 0x4);  // 004B14E0 ret 0x04
}

// Scr_StartThread_ent_ptrvec_ORAN (004B1850): a script functor (entity, vector) made with memory from the script interface's 0x922928 (AeThreadFunctor2_ent_ptrvec_ORAN_Ctor; none when it gives none) and started through 0x92216C with the other arguments; in an SEH frame
void Scr_StartThread_ent_ptrvec_ORAN(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 004B1850 push 0xFFFFFFFF
    Push(c, 0x34322Bu);  // 004B1852 push 0x34322B
    c.eax = R32(c.fs_base);  // 004B1857 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004B185D push eax
    W32(c.fs_base, c.esp);  // 004B185E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004B1865 push ecx
    Push(c, 0x18u);  // 004B1866 push 0x18
    CallAt(c, R32(0x922928u), 0x004B186E);  // 004B1868 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004B186E add esp, 0x04
    W32(c.esp, c.eax);  // 004B1871 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 004B1876 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 004B187E jz 0x004B1898
        c.ecx = R32(c.esp + 0x2Cu);  // 004B1880 mov ecx, [esp+0x2C]
        Push(c, c.ecx);  // 004B1884 push ecx
        c.ecx = R32(c.esp + 0x28u);  // 004B1885 mov ecx, [esp+0x28]
        c.edx = c.esp + 0x2Cu;  // 004B1889 lea edx, [esp+0x2C]
        Push(c, c.edx);  // 004B188D push edx
        Push(c, c.ecx);  // 004B188E push ecx
        c.ecx = c.eax;  // 004B188F mov ecx, eax
        CallAt(c, 0x004B1660, 0x004B1896);  // 004B1891 call 0x004B1660
        goto loc_004B189A;  // 004B1896 jmp 0x004B189A
    }
    c.eax = 0u;  // 004B1898 xor eax, eax
loc_004B189A:
    c.edx = R32(c.esp + 0x14u);  // 004B189A mov edx, [esp+0x14]
    c.ecx = R32(c.esp + 0x20u);  // 004B189E mov ecx, [esp+0x20]
    Push(c, c.edx);  // 004B18A2 push edx
    c.edx = R32(c.esp + 0x20u);  // 004B18A3 mov edx, [esp+0x20]
    Push(c, c.eax);  // 004B18A7 push eax
    c.eax = R32(c.esp + 0x30u);  // 004B18A8 mov eax, [esp+0x30]
    Push(c, c.eax);  // 004B18AC push eax
    c.eax = R32(c.esp + 0x24u);  // 004B18AD mov eax, [esp+0x24]
    Push(c, c.ecx);  // 004B18B1 push ecx
    Push(c, c.edx);  // 004B18B2 push edx
    Push(c, c.eax);  // 004B18B3 push eax
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 004B18B4 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x004B18C2);  // 004B18BC call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 004B18C2 mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 004B18C6 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 004B18CD add esp, 0x28
    return Ret(c);  // 004B18D0 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00466EA0) { decomp::BroLvl_oran_MakeFx466EA0(ctx); }
DECOMP_FUNC(00466F80) { decomp::BroLvl_oran_MakeFx466F80(ctx); }
DECOMP_FUNC(00468580) { decomp::BroLvl_oran_StaticByKey(ctx); }
DECOMP_FUNC(0046A1D0) { decomp::BroLvl_oran_EntHasNamedPart(ctx); }
DECOMP_FUNC(0046A930) { decomp::BroLvl_oran_PlayerStrings(ctx); }
DECOMP_FUNC(0046C020) { decomp::BroLvl_oran_CallString3B8_7F9198(ctx); }
DECOMP_FUNC(0046CC60) { decomp::BroLvl_oran_CallString3B8_7F9250(ctx); }
DECOMP_FUNC(0046EAB0) { decomp::BroLvl_oran_SetFieldB8826C68ByKind(ctx); }
DECOMP_FUNC(0046EB30) { decomp::BroLvl_oran_Call466EA0_Zero2(ctx); }
DECOMP_FUNC(0046EBF0) { decomp::BroLvl_oran_Call466EA0_Zero(ctx); }
DECOMP_FUNC(0046ECA0) { decomp::BroLvl_oran_Call466F80_Zero2(ctx); }
DECOMP_FUNC(0046ED60) { decomp::BroLvl_oran_Call466F80_Zero(ctx); }
DECOMP_FUNC(004705B0) { decomp::BroLvl_oran_EntFlag6E4EE086(ctx); }
DECOMP_FUNC(00472C30) { decomp::BroLvl_oran_MarkEnt44AF95A3(ctx); }
DECOMP_FUNC(0047CF60) { decomp::BroLvl_oran_NamedEntCall922880(ctx); }
DECOMP_FUNC(0047CFE0) { decomp::BroLvl_oran_NamedEntCall922890(ctx); }
DECOMP_FUNC(0047D070) { decomp::BroLvl_oran_NamedEntCall922894(ctx); }
DECOMP_FUNC(0047D7A0) { decomp::BroLvl_oran_StartThread4742A0(ctx); }
DECOMP_FUNC(00481B80) { decomp::BroLvl_oran_EntSetup47B350(ctx); }
DECOMP_FUNC(00481F50) { decomp::BroLvl_oran_FindAndCall47CDE0(ctx); }
DECOMP_FUNC(00485340) { decomp::BroLvl_oran_FindAndCall481E00(ctx); }
DECOMP_FUNC(004892B0) { decomp::BroLvl_oran_Call485140_C(ctx); }
DECOMP_FUNC(00489370) { decomp::BroLvl_oran_Call485140_B(ctx); }
DECOMP_FUNC(00489430) { decomp::BroLvl_oran_Call485140_A(ctx); }
DECOMP_FUNC(004895C0) { decomp::BroLvl_oran_Call485240_C(ctx); }
DECOMP_FUNC(00489680) { decomp::BroLvl_oran_Call485240_B(ctx); }
DECOMP_FUNC(00489740) { decomp::BroLvl_oran_Call485240_A(ctx); }
DECOMP_FUNC(00489EC0) { decomp::BroLvl_oran_StartThread487D90(ctx); }
DECOMP_FUNC(0048EAD0) { decomp::BroLvl_oran_Call48E320_D(ctx); }
DECOMP_FUNC(0048EB70) { decomp::BroLvl_oran_Call48E320_C(ctx); }
DECOMP_FUNC(0048EC10) { decomp::BroLvl_oran_Call48E320_B(ctx); }
DECOMP_FUNC(0048ECA0) { decomp::BroLvl_oran_Call48E320_A(ctx); }
DECOMP_FUNC(00492490) { decomp::BroLvl_oran_ResetState(ctx); }
DECOMP_FUNC(0049F690) { decomp::BroLvl_oran_StartThreads4778E0(ctx); }
DECOMP_FUNC(004A6E10) { decomp::BroLvl_oran_Shutdown(ctx); }
DECOMP_FUNC(004AFD50) { decomp::AeThreadFunctor7_ent_str_u_u_u_u_u_ORAN_Ctor(ctx); }
DECOMP_FUNC(004AFF30) { decomp::AeThreadFunctor5_ent_str_str_u_u_ORAN_Ctor(ctx); }
DECOMP_FUNC(004AFFB0) { decomp::AeThreadFunctor5_ent_str_str_u_u_Invoke_ORAN(ctx); }
DECOMP_FUNC(004B01F0) { decomp::AeThreadFunctor8_ent_vec_u_u_vec_u_u_u_ORAN_Ctor(ctx); }
DECOMP_FUNC(004B0270) { decomp::AeThreadFunctor8_ent_vec_u_u_vec_u_u_u_Invoke_ORAN(ctx); }
DECOMP_FUNC(004B06C0) { decomp::Scr_StartThread_ent_u_u_b_u_ORAN(ctx); }
DECOMP_FUNC(004B0730) { decomp::Scr_StartThread_ent_u_u_b_u_b_ORAN(ctx); }
DECOMP_FUNC(004B0A50) { decomp::Scr_StartThread_ent_str_str_u_u_ORAN(ctx); }
DECOMP_FUNC(004B0CD0) { decomp::Scr_StartThread_ent_u_vec_vec_ORAN(ctx); }
DECOMP_FUNC(004B1370) { decomp::PtrArray_PushBack_ORAN(ctx); }
DECOMP_FUNC(004B1470) { decomp::PtrPairArray_PushBack_ORAN(ctx); }
DECOMP_FUNC(004B1850) { decomp::Scr_StartThread_ent_ptrvec_ORAN(ctx); }
