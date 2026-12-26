// sound / snd, agent 1 round 89: a voice's parameters and the sound system's frame
// Drafted by tools/decomp/draft.py and reviewed against the game's listing (each line keeps the instruction it comes
// from): the same registers, pushes, frames and return addresses as the game.
#include "decomp/fpu.h"
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// st(i) of the x87 stack
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }

// SndSys_Update (000C3700): (the time, the listener, flags) the sound system's frame: the clock, bank loads and the voices' parameters (SndVoice_ApplyParams), then every hardware slot: its buffer set up, started, paused or stopped through DirectSound, its volume, pitch, mix bins and 3D place sent when changed, its guard words tested, finished voices freed; the listener sent and DirectSoundDoWork called
void SndSys_Update(X86Context& c) {
    bool f_C3716 = false, f_C3730 = false, f_C3714 = false, f_C372E = false;
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, c.esi);  // 000C3700 push esi
    c.esi = R32(0x90A89Cu);  // 000C3701 mov esi, [0x0090A89C]
    Push(c, c.edi);  // 000C3707 push edi
    c.ecx = 0x4u;  // 000C3708 mov ecx, 0x04
    c.edi = 0x7CE5B8u;  // 000C370D mov edi, 0x7CE5B8
    c.eax = 0u;  // 000C3712 xor eax, eax
    { const uint32_t d = c.df ? 0xFFFFFFFCu : 4u; f_C3714 = true; while (c.ecx) { f_C3714 = R32(c.esi) == R32(c.edi); c.esi += d, c.edi += d, c.ecx--; if (!f_C3714) break; } }  // 000C3714 repe cmpsd
    f_C3716 = !f_C3714;  // 000C3714 repe cmpsd (the flags 000C3716 uses)
    if (f_C3716) goto loc_000C37DF;  // 000C3716 jnz 0x000C37DF
    c.esi = R32(0x90A8A0u);  // 000C371C mov esi, [0x0090A8A0]
    c.ecx = 0x4u;  // 000C3722 mov ecx, 0x04
    c.edi = 0x7CE5A8u;  // 000C3727 mov edi, 0x7CE5A8
    c.edx = 0u;  // 000C372C xor edx, edx
    { const uint32_t d = c.df ? 0xFFFFFFFCu : 4u; f_C372E = true; while (c.ecx) { f_C372E = R32(c.esi) == R32(c.edi); c.esi += d, c.edi += d, c.ecx--; if (!f_C372E) break; } }  // 000C372E repe cmpsd
    f_C3730 = !f_C372E;  // 000C372E repe cmpsd (the flags 000C3730 uses)
    if (f_C3730) goto loc_000C37DF;  // 000C3730 jnz 0x000C37DF
    c.eax = R32(0x90A8B0u);  // 000C3736 mov eax, [0x0090A8B0]
    ua = c.eax;
    c.eax = R32(0x90A8ACu);  // 000C373D mov eax, [0x0090A8AC]
    if (ua != 0) {  // 000C3742 jz 0x000C3756
        c.edx = R32(0x90A8A8u);  // 000C3744 mov edx, [0x0090A8A8]
        c.ecx = c.eax;  // 000C374A mov ecx, eax
        c.ecx = c.ecx - c.edx;  // 000C374C sub ecx, edx
        W32(0x90A8A4u, c.ecx);  // 000C374E mov [0x0090A8A4], ecx
        goto loc_000C3760;  // 000C3754 jmp 0x000C3760
    }
    W32(0x90A8A4u, 0x0u);  // 000C3756 mov dword ptr [0x0090A8A4], 0x00
loc_000C3760:
    W32(0x90A8A8u, c.eax);  // 000C3760 mov [0x0090A8A8], eax
    CallAt(c, 0x000CB200, 0x000C376A);  // 000C3765 call 0x000CB200
    c.ecx = R32(0x90A8B0u);  // 000C376A mov ecx, [0x0090A8B0]
    c.ecx = c.ecx + 1u;  // 000C3770 inc ecx
    W32(0x90A8ACu, c.eax);  // 000C3771 mov [0x0090A8AC], eax
    W32(0x90A8B0u, c.ecx);  // 000C3776 mov [0x0090A8B0], ecx
    CallAt(c, 0x000C6080, 0x000C3781);  // 000C377C call 0x000C6080
    CallAt(c, 0x000C4AF0, 0x000C3786);  // 000C3781 call 0x000C4AF0
    CallAt(c, 0x000C5100, 0x000C378B);  // 000C3786 call 0x000C5100
    CallAt(c, 0x000C85C0, 0x000C3790);  // 000C378B call 0x000C85C0
    c.eax = R32(0x8BED00u);  // 000C3790 mov eax, [0x008BED00]
    c.esi = 0u;  // 000C3795 xor esi, esi
    if (int32_t(c.eax) <= 0) goto loc_000C37D8;  // 000C3799 jle 0x000C37D8
    c.edi = 0x911610u;  // 000C379B mov edi, 0x911610
loc_000C37A0:
    SetLow8(c.eax, uint32_t(R8(c.edi - 0x8u)));  // 000C37A0 mov al, byte ptr [edi-0x08]
    if ((c.eax & 0xFF) == 0) goto loc_000C37C8;  // 000C37A5 jz 0x000C37C8
    c.edx = R32(c.edi);  // 000C37A7 mov edx, [edi]
    Push(c, c.edx);  // 000C37A9 push edx
    CallAt(c, 0x000C58B0, 0x000C37AF);  // 000C37AA call 0x000C58B0
    c.esp = c.esp + 0x4u;  // 000C37AF add esp, 0x04
    if (c.eax != 0) goto loc_000C37C8;  // 000C37B4 jnz 0x000C37C8
    c.eax = R32(c.edi + 0x4u);  // 000C37B6 mov eax, [edi+0x04]
    Push(c, c.eax);  // 000C37B9 push eax
    CallAt(c, 0x000C3F50, 0x000C37BF);  // 000C37BA call 0x000C3F50
    Push(c, c.esi);  // 000C37BF push esi
    CallAt(c, 0x000C8580, 0x000C37C5);  // 000C37C0 call 0x000C8580
    c.esp = c.esp + 0x8u;  // 000C37C5 add esp, 0x08
loc_000C37C8:
    c.eax = R32(0x8BED00u);  // 000C37C8 mov eax, [0x008BED00]
    c.esi = c.esi + 1u;  // 000C37CD inc esi
    c.edi = c.edi + 0xE0u;  // 000C37CE add edi, 0xE0
    if (int32_t(c.esi) < int32_t(c.eax)) goto loc_000C37A0;  // 000C37D6 jl 0x000C37A0
loc_000C37D8:
    c.edi = Pop(c);  // 000C37D8 pop edi
    c.esi = Pop(c);  // 000C37D9 pop esi
    goto loc_000C7730;  // 000C37DA jmp 0x000C7730
loc_000C37DF:
    c.edi = Pop(c);  // 000C37DF pop edi
    c.esi = Pop(c);  // 000C37E0 pop esi
    goto loc_000CB150;  // 000C37E1 jmp 0x000CB150
loc_000C7730:
    Push(c, c.ebp);  // 000C7730 push ebp
    c.ebp = c.esp;  // 000C7731 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF8u;  // 000C7733 and esp, 0xFFFFFFF8
    c.esp = c.esp - 0x78u;  // 000C7736 sub esp, 0x78
    c.eax = R32(0x8BD650u);  // 000C7739 mov eax, [0x008BD650]
    Push(c, c.ebx);  // 000C773E push ebx
    Push(c, c.ebp);  // 000C773F push ebp
    Push(c, c.esi);  // 000C7740 push esi
    c.esi = 0u;  // 000C7741 xor esi, esi
    ua = c.eax; ub = c.esi;
    Push(c, c.edi);  // 000C7745 push edi
    W32(c.esp + 0x14u, c.esi);  // 000C7746 mov [esp+0x14], esi
    if (int32_t(ua) >= int32_t(ub)) goto loc_000C7793;  // 000C774A jnl 0x000C7793
    c.eax = 0u - c.eax;  // 000C774C neg eax
    ua = c.eax; ub = c.esi;
    W32(0x8BD650u, c.eax);  // 000C7750 mov [0x008BD650], eax
    if (int32_t(ua) <= int32_t(ub)) goto loc_000C777F;  // 000C7755 jle 0x000C777F
    if (int32_t(c.eax) > int32_t(0x3u)) {  // 000C775A jle 0x000C7770
        if (c.eax != 0x4u) goto loc_000C777F;  // 000C775F jnz 0x000C777F
        c.eax = R32(0x911540u);  // 000C7761 mov eax, [0x00911540]
        Push(c, 0x1u);  // 000C7766 push 0x01
        Push(c, c.eax);  // 000C7768 push eax
        CallAt(c, 0x003C7687, 0x000C776E);  // 000C7769 call 0x003C7687
        goto loc_000C7793;  // 000C776E jmp 0x000C7793
    }
    c.ecx = R32(0x911540u);  // 000C7770 mov ecx, [0x00911540]
    Push(c, c.esi);  // 000C7776 push esi
    Push(c, c.ecx);  // 000C7777 push ecx
    CallAt(c, 0x003C7687, 0x000C777D);  // 000C7778 call 0x003C7687
    goto loc_000C7793;  // 000C777D jmp 0x000C7793
loc_000C777F:
    Push(c, 0x7CE694u);  // 000C777F push 0x7CE694
    Push(c, 0x2u);  // 000C7784 push 0x02
    Push(c, 0x7CE620u);  // 000C7786 push 0x7CE620
    CallAt(c, 0x000CB0F0, 0x000C7790);  // 000C778B call 0x000CB0F0
    c.esp = c.esp + 0xCu;  // 000C7790 add esp, 0x0C
loc_000C7793:
    ua = R32(0x8BED00u); ub = c.esi;
    W32(c.esp + 0x2Cu, c.esi);  // 000C7799 mov [esp+0x2C], esi
    if (int32_t(ua) <= int32_t(ub)) goto loc_000C7C9B;  // 000C779D jle 0x000C7C9B
    W32(c.esp + 0x10u, 0x90A940u);  // 000C77A3 mov dword ptr [esp+0x10], 0x90A940
    c.ebp = 0x911608u;  // 000C77AB mov ebp, 0x911608
loc_000C77B0:
    if (uint32_t(R8(c.ebp)) == 0x0u) goto loc_000C7C73;  // 000C77B4 jz 0x000C7C73
    c.edx = R32(c.ebp + 0x8u);  // 000C77BA mov edx, [ebp+0x08]
    Push(c, c.edx);  // 000C77BD push edx
    CallAt(c, 0x000C58B0, 0x000C77C3);  // 000C77BE call 0x000C58B0
    c.edi = c.eax;  // 000C77C3 mov edi, eax
    SetLow8(c.eax, uint32_t(R8(c.ebp + 0x3u)));  // 000C77C5 mov al, byte ptr [ebp+0x03]
    c.esp = c.esp + 0x4u;  // 000C77C8 add esp, 0x04
    SetLow8(c.eax, (c.eax & 0xFF) & 0x2u);  // 000C77CB and al, 0x02
    ua = (c.eax & 0xFF);
    W32(c.esp + 0x28u, c.edi);  // 000C77CD mov [esp+0x28], edi
    if (ua != 0) {  // 000C77D1 jz 0x000C77DC
        c.ecx = R32(c.esp + 0x10u);  // 000C77D3 mov ecx, [esp+0x10]
        c.ebx = R32(c.ecx + 0x30u);  // 000C77D7 mov ebx, [ecx+0x30]
        goto loc_000C77DE;  // 000C77DA jmp 0x000C77DE
    }
    c.ebx = 0u;  // 000C77DC xor ebx, ebx
loc_000C77DE:
    if ((c.eax & 0xFF) != 0) {  // 000C77E0 jz 0x000C77E6
        c.esi = 0u;  // 000C77E2 xor esi, esi
        goto loc_000C77EC;  // 000C77E4 jmp 0x000C77EC
    }
    c.edx = R32(c.esp + 0x10u);  // 000C77E6 mov edx, [esp+0x10]
    c.esi = R32(c.edx);  // 000C77EA mov esi, [edx]
loc_000C77EC:
    ua = uint32_t(R8(c.ebp)); ub = 0x1u;
    W32(c.esp + 0x1Cu, c.esi);  // 000C77F0 mov [esp+0x1C], esi
    if (ua == ub) {  // 000C77F4 jnz 0x000C7816
        if (c.edi == 0) {  // 000C77F8 jnz 0x000C7803
            W8(c.ebp, uint8_t(0x6u));  // 000C77FA mov byte ptr [ebp], 0x06
            goto loc_000C7C73;  // 000C77FE jmp 0x000C7C73
        }
        c.ecx = R32(c.esp + 0x10u);  // 000C7803 mov ecx, [esp+0x10]
        c.eax = c.ebp - 0xC0u;  // 000C7807 lea eax, [ebp-0xC0]
        Push(c, c.eax);  // 000C780D push eax
        CallAt(c, 0x000C7300, 0x000C7813);  // 000C780E call 0x000C7300
        c.esp = c.esp + 0x4u;  // 000C7813 add esp, 0x04
    }
    if (uint32_t(R8(c.ebp)) == 0x7u) goto loc_000C7851;  // 000C781A jz 0x000C7851
    SetLow8(c.eax, uint32_t(R8(c.ebp + 0x1u)));  // 000C781C mov al, byte ptr [ebp+0x01]
    if (((c.eax & 0xFF) & 0x8u) == 0) goto loc_000C784A;  // 000C7821 jz 0x000C784A
    SetLow8(c.eax, (c.eax & 0xFF) & 0xF7u);  // 000C7823 and al, 0xF7
    ua = c.ebx;
    W8(c.ebp + 0x1u, uint8_t((c.eax & 0xFF)));  // 000C7827 mov byte ptr [ebp+0x01], al
    W8(c.ebp, uint8_t(0x7u));  // 000C782A mov byte ptr [ebp], 0x07
    if (ua != 0) {  // 000C782E jz 0x000C783E
        Push(c, 0x1u);  // 000C7830 push 0x01
        Push(c, 0x0u);  // 000C7832 push 0x00
        Push(c, 0x0u);  // 000C7834 push 0x00
        Push(c, c.ebx);  // 000C7836 push ebx
        CallAt(c, 0x003C7840, 0x000C783C);  // 000C7837 call 0x003C7840
        goto loc_000C784A;  // 000C783C jmp 0x000C784A
    }
    Push(c, 0x2u);  // 000C783E push 0x02
    Push(c, 0x0u);  // 000C7840 push 0x00
    Push(c, 0x0u);  // 000C7842 push 0x00
    Push(c, c.esi);  // 000C7844 push esi
    CallAt(c, 0x003C778F, 0x000C784A);  // 000C7845 call 0x003C778F
loc_000C784A:
    SetLow8(c.eax, uint32_t(R8(c.ebp)));  // 000C784A mov al, byte ptr [ebp]
    if ((c.eax & 0xFF) != 0x7u) goto loc_000C78A2;  // 000C784F jnz 0x000C78A2
loc_000C7851:
    if (c.ebx == 0) goto loc_000C7895;  // 000C7853 jz 0x000C7895
    c.ecx = R32(c.ebx);  // 000C7855 mov ecx, [ebx]
    c.edx = c.esp + 0x18u;  // 000C7857 lea edx, [esp+0x18]
    Push(c, c.edx);  // 000C785B push edx
    Push(c, c.ebx);  // 000C785C push ebx
    CallAt(c, R32(c.ecx + 0xCu), 0x000C7860);  // 000C785D call [ecx+0x0C]
    if ((R32(c.esp + 0x18u) & 0x30000u) == 0) goto loc_000C787D;  // 000C7868 jz 0x000C787D
loc_000C786A:
    if (c.esi == 0) goto loc_000C7C73;  // 000C786C jz 0x000C7C73
    if ((uint32_t(R8(c.esp + 0x18u)) & 0x3u) != 0) goto loc_000C7C73;  // 000C7877 jnz 0x000C7C73
loc_000C787D:
    SetLow8(c.eax, uint32_t(R8(c.ebp + 0x1u)));  // 000C787D mov al, byte ptr [ebp+0x01]
    SetLow8(c.ecx, (c.eax & 0xFF));  // 000C7880 mov cl, al
    SetLow8(c.ecx, (c.ecx & 0xFF) >> 4u);  // 000C7882 shr cl, 0x04
    SetLow8(c.ecx, (c.ecx & 0xFF) & 0x1u);  // 000C7885 and cl, 0x01
    SetLow8(c.eax, (c.eax & 0xFF) & 0xEFu);  // 000C7888 and al, 0xEF
    W8(c.ebp, uint8_t((c.ecx & 0xFF)));  // 000C788A mov byte ptr [ebp], cl
    W8(c.ebp + 0x1u, uint8_t((c.eax & 0xFF)));  // 000C788D mov byte ptr [ebp+0x01], al
    goto loc_000C7C73;  // 000C7890 jmp 0x000C7C73
loc_000C7895:
    c.eax = c.esp + 0x18u;  // 000C7895 lea eax, [esp+0x18]
    Push(c, c.eax);  // 000C7899 push eax
    Push(c, c.esi);  // 000C789A push esi
    CallAt(c, 0x003C77EF, 0x000C78A0);  // 000C789B call 0x003C77EF
    goto loc_000C786A;  // 000C78A0 jmp 0x000C786A
loc_000C78A2:
    if ((c.eax & 0xFF) == 0x2u) {  // 000C78A4 jnz 0x000C78AF
        c.ecx = R32(c.esp + 0x10u);  // 000C78A6 mov ecx, [esp+0x10]
        CallAt(c, 0x000C7540, 0x000C78AF);  // 000C78AA call 0x000C7540
    }
    SetLow8(c.eax, uint32_t(R8(c.ebp)));  // 000C78AF mov al, byte ptr [ebp]
    if ((c.eax & 0xFF) != 0x3u) goto loc_000C7906;  // 000C78B4 jnz 0x000C7906
    if ((uint32_t(R8(c.ebp + 0x1u)) & 0x1u) == 0) goto loc_000C7906;  // 000C78BA jz 0x000C7906
    c.eax = R32(c.esp + 0x14u);  // 000C78BC mov eax, [esp+0x14]
    c.edx = c.eax;  // 000C78C0 mov edx, eax
    c.eax = c.eax + 1u;  // 000C78C2 inc eax
    ua = c.edx; ub = 0x10u;
    W32(c.esp + 0x14u, c.eax);  // 000C78C6 mov [esp+0x14], eax
    if (int32_t(ua) >= int32_t(ub)) {  // 000C78CA jl 0x000C78DF
        c.eax = R32(0x911540u);  // 000C78CC mov eax, [0x00911540]
        Push(c, c.eax);  // 000C78D1 push eax
        CallAt(c, 0x003C76C3, 0x000C78D7);  // 000C78D2 call 0x003C76C3
        W32(c.esp + 0x14u, 0x0u);  // 000C78D7 mov dword ptr [esp+0x14], 0x00
    }
    if (c.esi != 0) {  // 000C78E1 jz 0x000C78FC
        c.ecx = 0u;  // 000C78E3 xor ecx, ecx
        SetLow8(c.ecx, uint32_t(R8(c.ebp + 0x3u)));  // 000C78E5 mov cl, byte ptr [ebp+0x03]
        c.ecx = c.ecx & 0x8u;  // 000C78E8 and ecx, 0x08
        c.ecx = c.ecx | 0x30u;  // 000C78EB or ecx, 0x30
        c.ecx = c.ecx >> 3u;  // 000C78EE shr ecx, 0x03
        Push(c, c.ecx);  // 000C78F1 push ecx
        Push(c, 0x0u);  // 000C78F2 push 0x00
        Push(c, 0x0u);  // 000C78F4 push 0x00
        Push(c, c.esi);  // 000C78F6 push esi
        CallAt(c, 0x003C772F, 0x000C78FC);  // 000C78F7 call 0x003C772F
    }
    W8(c.ebp + 0x1u, uint8_t(uint32_t(R8(c.ebp + 0x1u)) & 0xFEu));  // 000C78FC and byte ptr [ebp+0x01], 0xFE
    W8(c.ebp, uint8_t(0x4u));  // 000C7900 mov byte ptr [ebp], 0x04
    goto loc_000C7961;  // 000C7904 jmp 0x000C7961
loc_000C7906:
    if ((c.eax & 0xFF) != 0x5u) goto loc_000C7959;  // 000C7908 jnz 0x000C7959
    if ((uint32_t(R8(c.ebp + 0x1u)) & 0x4u) == 0) goto loc_000C7959;  // 000C790E jz 0x000C7959
    c.eax = R32(c.esp + 0x14u);  // 000C7910 mov eax, [esp+0x14]
    c.edx = c.eax;  // 000C7914 mov edx, eax
    c.eax = c.eax + 1u;  // 000C7916 inc eax
    ua = c.edx; ub = 0x10u;
    W32(c.esp + 0x14u, c.eax);  // 000C791A mov [esp+0x14], eax
    if (int32_t(ua) >= int32_t(ub)) {  // 000C791E jl 0x000C7933
        c.eax = R32(0x911540u);  // 000C7920 mov eax, [0x00911540]
        Push(c, c.eax);  // 000C7925 push eax
        CallAt(c, 0x003C76C3, 0x000C792B);  // 000C7926 call 0x003C76C3
        W32(c.esp + 0x14u, 0x0u);  // 000C792B mov dword ptr [esp+0x14], 0x00
    }
    ua = c.ebx;
    Push(c, 0x2u);  // 000C7935 push 0x02
    if (ua != 0) {  // 000C7937 jz 0x000C7949
        Push(c, c.ebx);  // 000C7939 push ebx
        CallAt(c, 0x003C783B, 0x000C793F);  // 000C793A call 0x003C783B
        W8(c.ebp + 0x1u, uint8_t(uint32_t(R8(c.ebp + 0x1u)) & 0xFBu));  // 000C793F and byte ptr [ebp+0x01], 0xFB
        W8(c.ebp, uint8_t(0x4u));  // 000C7943 mov byte ptr [ebp], 0x04
        goto loc_000C7961;  // 000C7947 jmp 0x000C7961
    }
    Push(c, c.esi);  // 000C7949 push esi
    CallAt(c, 0x003C77B3, 0x000C794F);  // 000C794A call 0x003C77B3
    W8(c.ebp + 0x1u, uint8_t(uint32_t(R8(c.ebp + 0x1u)) & 0xFBu));  // 000C794F and byte ptr [ebp+0x01], 0xFB
    W8(c.ebp, uint8_t(0x4u));  // 000C7953 mov byte ptr [ebp], 0x04
    goto loc_000C7961;  // 000C7957 jmp 0x000C7961
loc_000C7959:
    if ((c.eax & 0xFF) != 0x4u) goto loc_000C7C73;  // 000C795B jnz 0x000C7C73
loc_000C7961:
    if ((uint32_t(R8(c.ebp + 0x1u)) & 0x2u) != 0) {  // 000C7965 jz 0x000C7993
        ua = c.ebx;
        Push(c, 0x1u);  // 000C7969 push 0x01
        if (ua != 0) {  // 000C796B jz 0x000C7980
            Push(c, c.ebx);  // 000C796D push ebx
            CallAt(c, 0x003C783B, 0x000C7973);  // 000C796E call 0x003C783B
            W8(c.ebp + 0x1u, uint8_t(uint32_t(R8(c.ebp + 0x1u)) & 0xFDu));  // 000C7973 and byte ptr [ebp+0x01], 0xFD
            W8(c.ebp, uint8_t(0x5u));  // 000C7977 mov byte ptr [ebp], 0x05
            goto loc_000C7C73;  // 000C797B jmp 0x000C7C73
        }
        Push(c, c.esi);  // 000C7980 push esi
        CallAt(c, 0x003C77B3, 0x000C7986);  // 000C7981 call 0x003C77B3
        W8(c.ebp + 0x1u, uint8_t(uint32_t(R8(c.ebp + 0x1u)) & 0xFDu));  // 000C7986 and byte ptr [ebp+0x01], 0xFD
        W8(c.ebp, uint8_t(0x5u));  // 000C798A mov byte ptr [ebp], 0x05
        goto loc_000C7C73;  // 000C798E jmp 0x000C7C73
    }
    if (uint32_t(R8(c.ebp)) != 0x4u) goto loc_000C7C73;  // 000C7997 jnz 0x000C7C73
    if (c.ebx != 0) {  // 000C799F jz 0x000C79B7
        c.ecx = R32(c.ebx);  // 000C79A1 mov ecx, [ebx]
        c.edx = c.esp + 0x18u;  // 000C79A3 lea edx, [esp+0x18]
        Push(c, c.edx);  // 000C79A7 push edx
        Push(c, c.ebx);  // 000C79A8 push ebx
        CallAt(c, R32(c.ecx + 0xCu), 0x000C79AC);  // 000C79A9 call [ecx+0x0C]
        c.ecx = R32(c.esp + 0x10u);  // 000C79AC mov ecx, [esp+0x10]
        CallAt(c, 0x000C7540, 0x000C79B5);  // 000C79B0 call 0x000C7540
        goto loc_000C79CD;  // 000C79B5 jmp 0x000C79CD
    }
    c.eax = c.esp + 0x18u;  // 000C79B7 lea eax, [esp+0x18]
    Push(c, c.eax);  // 000C79BB push eax
    Push(c, c.esi);  // 000C79BC push esi
    CallAt(c, 0x003C77EF, 0x000C79C2);  // 000C79BD call 0x003C77EF
    if ((uint32_t(R8(c.esp + 0x18u)) & 0x3u) != 0) goto loc_000C79CD;  // 000C79C7 jnz 0x000C79CD
    W8(c.ebp, uint8_t(0x6u));  // 000C79C9 mov byte ptr [ebp], 0x06
loc_000C79CD:
    if ((uint32_t(R8(c.ebp + 0x1u)) & 0x20u) != 0) {  // 000C79D1 jz 0x000C79E1
        c.esi = R32(c.esp + 0x10u);  // 000C79D3 mov esi, [esp+0x10]
        c.ecx = 0x1u;  // 000C79D7 mov ecx, 0x01
        CallAt(c, 0x000C6790, 0x000C79E1);  // 000C79DC call 0x000C6790
    }
    if ((uint32_t(R8(c.ebp + 0x1u)) & 0x40u) != 0) {  // 000C79E5 jz 0x000C79F2
        c.esi = R32(c.esp + 0x10u);  // 000C79E7 mov esi, [esp+0x10]
        c.ecx = 0u;  // 000C79EB xor ecx, ecx
        CallAt(c, 0x000C6790, 0x000C79F2);  // 000C79ED call 0x000C6790
    }
    SetLow8(c.ecx, uint32_t(R8(c.ebp + 0x1u)));  // 000C79F2 mov cl, byte ptr [ebp+0x01]
    SetLow8(c.eax, uint32_t(R8(c.ebp + 0x3u)));  // 000C79F5 mov al, byte ptr [ebp+0x03]
    c.esi = R32(c.ebp - 0xC0u);  // 000C79F8 mov esi, [ebp-0xC0]
    SetLow8(c.ecx, (c.ecx & 0xFF) & 0x9Fu);  // 000C79FE and cl, 0x9F
    W8(c.ebp + 0x1u, uint8_t((c.ecx & 0xFF)));  // 000C7A01 mov byte ptr [ebp+0x01], cl
    c.ecx = R32(c.ebp - 0xBCu);  // 000C7A04 mov ecx, [ebp-0xBC]
    W32(c.esp + 0x34u, c.ecx);  // 000C7A0A mov [esp+0x34], ecx
    c.ecx = 0u;  // 000C7A0E xor ecx, ecx
    ua = (c.eax & 0xFF); ub = 0x1u;
    W32(c.ebp - 0xC0u, c.ecx);  // 000C7A12 mov [ebp-0xC0], ecx
    W32(c.ebp - 0xBCu, c.ecx);  // 000C7A18 mov [ebp-0xBC], ecx
    if ((ua & ub) == 0) goto loc_000C7B75;  // 000C7A1E jz 0x000C7B75
    c.eax = c.esi;  // 000C7A24 mov eax, esi
    c.eax = c.eax & 0x1FF80000u;  // 000C7A26 and eax, 0x1FF80000
    c.eax = c.eax | c.ecx;  // 000C7A2B or eax, ecx
    if (c.eax == 0) goto loc_000C7B75;  // 000C7A2D jz 0x000C7B75
    LoadSS(c, 5, R32(c.ebp - 0x4Cu));  // 000C7A33 movss xmm5, dword ptr [ebp-0x4C]
    c.xmm[0] = X86Xmm{};  // 000C7A38 xorps xmm0, xmm0
    fa = c.xmm[0].f[0]; fb = c.xmm[5].f[0];
    LoadSS(c, 4, R32(c.ebp - 0x48u));  // 000C7A3E movss xmm4, dword ptr [ebp-0x48]
    if (fa > fb) {  // 000C7A43 jbe 0x000C7A4A
        c.xmm[5] = c.xmm[0];  // 000C7A45 movaps xmm5, xmm0
        goto loc_000C7A5A;  // 000C7A48 jmp 0x000C7A5A
    }
    LoadSS(c, 1, R32(0x83EB98u));  // 000C7A4A movss xmm1, dword ptr [0x0083EB98]
    if (!(c.xmm[5].f[0] > c.xmm[1].f[0])) goto loc_000C7A5A;  // 000C7A55 jbe 0x000C7A5A
    c.xmm[5] = c.xmm[1];  // 000C7A57 movaps xmm5, xmm1
loc_000C7A5A:
    if (c.xmm[0].f[0] > c.xmm[4].f[0]) {  // 000C7A5D jbe 0x000C7A64
        c.xmm[4] = c.xmm[0];  // 000C7A5F movaps xmm4, xmm0
        goto loc_000C7A74;  // 000C7A62 jmp 0x000C7A74
    }
    LoadSS(c, 1, R32(0x83EB9Cu));  // 000C7A64 movss xmm1, dword ptr [0x0083EB9C]
    if (!(c.xmm[4].f[0] > c.xmm[1].f[0])) goto loc_000C7A74;  // 000C7A6F jbe 0x000C7A74
    c.xmm[4] = c.xmm[1];  // 000C7A71 movaps xmm4, xmm1
loc_000C7A74:
    LoadSS(c, 1, R32(c.ebp - 0x6Cu));  // 000C7A74 movss xmm1, dword ptr [ebp-0x6C]
    LoadSS(c, 2, R32(0x83EB20u));  // 000C7A79 movss xmm2, dword ptr [0x0083EB20]
    LoadSS(c, 3, R32(c.ebp - 0x50u));  // 000C7A81 movss xmm3, dword ptr [ebp-0x50]
    c.eax = 0u;  // 000C7A86 xor eax, eax
    c.ecx = 0x13u;  // 000C7A88 mov ecx, 0x13
    c.edi = c.esp + 0x38u;  // 000C7A8D lea edi, [esp+0x38]
    x86_rep_stos(c, kernel::g_base, 4);  // 000C7A91 rep stosd
    W32(c.esp + 0x3Cu, c.xmm[1].u[0]);  // 000C7A93 movss [esp+0x3C], xmm1
    LoadSS(c, 1, R32(c.ebp - 0x68u));  // 000C7A99 movss xmm1, dword ptr [ebp-0x68]
    W32(c.esp + 0x40u, c.xmm[1].u[0]);  // 000C7A9E movss [esp+0x40], xmm1
    LoadSS(c, 1, R32(c.ebp - 0x64u));  // 000C7AA4 movss xmm1, dword ptr [ebp-0x64]
    W32(c.esp + 0x44u, c.xmm[1].u[0]);  // 000C7AA9 movss [esp+0x44], xmm1
    LoadSS(c, 1, R32(c.ebp - 0x60u));  // 000C7AAF movss xmm1, dword ptr [ebp-0x60]
    W32(c.esp + 0x48u, c.xmm[1].u[0]);  // 000C7AB4 movss [esp+0x48], xmm1
    LoadSS(c, 1, R32(c.ebp - 0x5Cu));  // 000C7ABA movss xmm1, dword ptr [ebp-0x5C]
    W32(c.esp + 0x4Cu, c.xmm[1].u[0]);  // 000C7ABF movss [esp+0x4C], xmm1
    LoadSS(c, 1, R32(c.ebp - 0x58u));  // 000C7AC5 movss xmm1, dword ptr [ebp-0x58]
    W32(c.esp + 0x50u, c.xmm[1].u[0]);  // 000C7ACA movss [esp+0x50], xmm1
    LoadSS(c, 1, R32(0x83EBF8u));  // 000C7AD0 movss xmm1, dword ptr [0x0083EBF8]
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 000C7AD8 movss [esp+0x5C], xmm0
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 000C7ADE movss [esp+0x64], xmm0
    LoadSS(c, 0, R32(c.ebp - 0x54u));  // 000C7AE4 movss xmm0, dword ptr [ebp-0x54]
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(c.esp + 0x38u, 0x4Cu);  // 000C7AEC mov dword ptr [esp+0x38], 0x4C
    W32(c.esp + 0x54u, c.eax);  // 000C7AF4 mov [esp+0x54], eax
    W32(c.esp + 0x58u, c.eax);  // 000C7AF8 mov [esp+0x58], eax
    W32(c.esp + 0x60u, c.xmm[2].u[0]);  // 000C7AFC movss [esp+0x60], xmm2
    W32(c.esp + 0x68u, c.eax);  // 000C7B02 mov [esp+0x68], eax
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 000C7B06 movss [esp+0x6C], xmm0
    W32(c.esp + 0x70u, c.xmm[3].u[0]);  // 000C7B0C movss [esp+0x70], xmm3
    if (fa > fb) {  // 000C7B12 jbe 0x000C7B1D
        c.xmm[0] = c.xmm[1];  // 000C7B14 movaps xmm0, xmm1
        W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 000C7B17 movss [esp+0x6C], xmm0
    }
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 000C7B1D addss xmm0, xmm1
    if (c.xmm[0].f[0] > c.xmm[3].f[0]) {  // 000C7B24 jbe 0x000C7B2C
        W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 000C7B26 movss [esp+0x70], xmm0
    }
    ua = c.ebx; ub = c.eax;
    W32(c.esp + 0x74u, c.eax);  // 000C7B2E mov [esp+0x74], eax
    W32(c.esp + 0x78u, c.xmm[2].u[0]);  // 000C7B32 movss [esp+0x78], xmm2
    W32(c.esp + 0x7Cu, c.xmm[4].u[0]);  // 000C7B38 movss [esp+0x7C], xmm4
    W32(c.esp + 0x80u, c.xmm[5].u[0]);  // 000C7B3E movss [esp+0x80], xmm5
    if (ua != ub) {  // 000C7B47 jz 0x000C7B60
        Push(c, 0x1u);  // 000C7B49 push 0x01
        c.edx = c.esp + 0x3Cu;  // 000C7B4B lea edx, [esp+0x3C]
        Push(c, c.edx);  // 000C7B4F push edx
        Push(c, c.ebx);  // 000C7B50 push ebx
        CallAt(c, 0x003C845F, 0x000C7B56);  // 000C7B51 call 0x003C845F
        LoadSS(c, 2, R32(0x83EB20u));  // 000C7B56 movss xmm2, dword ptr [0x0083EB20]
        c.eax = 0u;  // 000C7B5E xor eax, eax
    }
    c.ecx = R32(c.esp + 0x1Cu);  // 000C7B60 mov ecx, [esp+0x1C]
    if (c.ecx == c.eax) goto loc_000C7B7D;  // 000C7B66 jz 0x000C7B7D
    Push(c, 0x1u);  // 000C7B68 push 0x01
    c.eax = c.esp + 0x3Cu;  // 000C7B6A lea eax, [esp+0x3C]
    Push(c, c.eax);  // 000C7B6E push eax
    Push(c, c.ecx);  // 000C7B6F push ecx
    CallAt(c, 0x003C83D1, 0x000C7B75);  // 000C7B70 call 0x003C83D1
loc_000C7B75:
    LoadSS(c, 2, R32(0x83EB20u));  // 000C7B75 movss xmm2, dword ptr [0x0083EB20]
loc_000C7B7D:
    c.eax = c.esi;  // 000C7B7D mov eax, esi
    c.eax = c.eax & 0x1u;  // 000C7B7F and eax, 0x01
    c.ecx = 0u;  // 000C7B82 xor ecx, ecx
    c.eax = c.eax | c.ecx;  // 000C7B84 or eax, ecx
    if (c.eax == 0) goto loc_000C7C1A;  // 000C7B86 jz 0x000C7C1A
    ua = c.ebx;
    LoadSS(c, 1, R32(0x83ED50u));  // 000C7B8E movss xmm1, dword ptr [0x0083ED50]
    LoadSS(c, 0, R32(c.ebp - 0xB8u));  // 000C7B96 movss xmm0, dword ptr [ebp-0xB8]
    if (ua == 0) goto loc_000C7BDC;  // 000C7B9E jz 0x000C7BDC
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 000C7BA3 movss [esp+0x20], xmm0
    if (fa > fb) {  // 000C7BA9 jbe 0x000C7BB3
        W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 000C7BAB movss [esp+0x20], xmm1
        goto loc_000C7BBE;  // 000C7BB1 jmp 0x000C7BBE
    }
    if (!(c.xmm[0].f[0] > c.xmm[2].f[0])) goto loc_000C7BBE;  // 000C7BB6 jbe 0x000C7BBE
    W32(c.esp + 0x20u, c.xmm[2].u[0]);  // 000C7BB8 movss [esp+0x20], xmm2
loc_000C7BBE:
    x87_push(c, double(F(c.esp + 0x20u)));  // 000C7BBE fld [esp+0x20]
    { x87_push(c, 0.301029995663981195214); }  // 000C7BC2 fldlg2
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 000C7BC4 fxch st1
    { double v = ST(c, 1) * std::log2(ST(c, 0)); x87_pop(c); ST(c, 0) = v; }  // 000C7BC6 fyl2x
    { uint32_t ea = (uint32_t)(0x83ECC8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 000C7BC8 fmul [0x0083ECC8]
    CallAt(c, 0x001F0BF4, 0x000C7BD3);  // 000C7BCE call 0x001F0BF4
    Push(c, c.eax);  // 000C7BD3 push eax
    Push(c, c.ebx);  // 000C7BD4 push ebx
    CallAt(c, 0x003C7827, 0x000C7BDA);  // 000C7BD5 call 0x003C7827
    goto loc_000C7C1A;  // 000C7BDA jmp 0x000C7C1A
loc_000C7BDC:
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 000C7BDF movss [esp+0x24], xmm0
    if (fa > fb) {  // 000C7BE5 jbe 0x000C7BEF
        W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 000C7BE7 movss [esp+0x24], xmm1
        goto loc_000C7BFA;  // 000C7BED jmp 0x000C7BFA
    }
    if (!(c.xmm[0].f[0] > c.xmm[2].f[0])) goto loc_000C7BFA;  // 000C7BF2 jbe 0x000C7BFA
    W32(c.esp + 0x24u, c.xmm[2].u[0]);  // 000C7BF4 movss [esp+0x24], xmm2
loc_000C7BFA:
    x87_push(c, double(F(c.esp + 0x24u)));  // 000C7BFA fld [esp+0x24]
    { x87_push(c, 0.301029995663981195214); }  // 000C7BFE fldlg2
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 000C7C00 fxch st1
    { double v = ST(c, 1) * std::log2(ST(c, 0)); x87_pop(c); ST(c, 0) = v; }  // 000C7C02 fyl2x
    { uint32_t ea = (uint32_t)(0x83ECC8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 000C7C04 fmul [0x0083ECC8]
    CallAt(c, 0x001F0BF4, 0x000C7C0F);  // 000C7C0A call 0x001F0BF4
    c.edx = R32(c.esp + 0x1Cu);  // 000C7C0F mov edx, [esp+0x1C]
    Push(c, c.eax);  // 000C7C13 push eax
    Push(c, c.edx);  // 000C7C14 push edx
    CallAt(c, 0x003C76DB, 0x000C7C1A);  // 000C7C15 call 0x003C76DB
loc_000C7C1A:
    c.esi = c.esi & 0x2u;  // 000C7C1A and esi, 0x02
    c.eax = 0u;  // 000C7C1D xor eax, eax
    c.esi = c.esi | c.eax;  // 000C7C1F or esi, eax
    if (c.esi == 0) goto loc_000C7C73;  // 000C7C21 jz 0x000C7C73
    c.eax = R32(c.esp + 0x28u);  // 000C7C23 mov eax, [esp+0x28]
    if (c.eax == 0) goto loc_000C7C73;  // 000C7C29 jz 0x000C7C73
    c.ecx = uint32_t(R16(c.eax + 0x20u));  // 000C7C2B movzx ecx, word ptr [eax+0x20]
    W32(c.esp + 0x28u, c.ecx);  // 000C7C2F mov [esp+0x28], ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x28u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 000C7C33 fild [esp+0x28]
    { uint32_t ea = (uint32_t)(c.ebp + 0xFFFFFF4Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 000C7C37 fmul [ebp-0xB4]
    CallAt(c, 0x001F0BF4, 0x000C7C42);  // 000C7C3D call 0x001F0BF4
    if (c.eax < 0xBCu) {  // 000C7C47 jnb 0x000C7C50
        c.eax = 0xBCu;  // 000C7C49 mov eax, 0xBC
        goto loc_000C7C5C;  // 000C7C4E jmp 0x000C7C5C
    }
    if (c.eax <= 0x2EDEFu) goto loc_000C7C5C;  // 000C7C55 jbe 0x000C7C5C
    c.eax = 0x2EDEFu;  // 000C7C57 mov eax, 0x2EDEF
loc_000C7C5C:
    ua = c.ebx;
    Push(c, c.eax);  // 000C7C5E push eax
    if (ua != 0) {  // 000C7C5F jz 0x000C7C69
        Push(c, c.ebx);  // 000C7C61 push ebx
        CallAt(c, 0x003C8455, 0x000C7C67);  // 000C7C62 call 0x003C8455
        goto loc_000C7C73;  // 000C7C67 jmp 0x000C7C73
    }
    c.edx = R32(c.esp + 0x20u);  // 000C7C69 mov edx, [esp+0x20]
    Push(c, c.edx);  // 000C7C6D push edx
    CallAt(c, 0x003C8399, 0x000C7C73);  // 000C7C6E call 0x003C8399
loc_000C7C73:
    c.eax = R32(c.esp + 0x2Cu);  // 000C7C73 mov eax, [esp+0x2C]
    c.edx = R32(c.esp + 0x10u);  // 000C7C77 mov edx, [esp+0x10]
    c.ecx = R32(0x8BED00u);  // 000C7C7B mov ecx, [0x008BED00]
    c.eax = c.eax + 1u;  // 000C7C81 inc eax
    c.edx = c.edx + 0x6Cu;  // 000C7C82 add edx, 0x6C
    c.ebp = c.ebp + 0xE0u;  // 000C7C85 add ebp, 0xE0
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x2Cu, c.eax);  // 000C7C8D mov [esp+0x2C], eax
    W32(c.esp + 0x10u, c.edx);  // 000C7C91 mov [esp+0x10], edx
    if (int32_t(ua) < int32_t(ub)) goto loc_000C77B0;  // 000C7C95 jl 0x000C77B0
loc_000C7C9B:
    CallAt(c, 0x000C6390, 0x000C7CA0);  // 000C7C9B call 0x000C6390
    c.esi = c.eax;  // 000C7CA0 mov esi, eax
    c.eax = R32(c.esi + 0x5Cu);  // 000C7CA2 mov eax, [esi+0x5C]
    c.ecx = R32(c.esi + 0x58u);  // 000C7CA5 mov ecx, [esi+0x58]
    c.edx = R32(c.esi + 0x54u);  // 000C7CA8 mov edx, [esi+0x54]
    c.esi = c.esi + 0x8u;  // 000C7CAB add esi, 0x08
    Push(c, 0x1u);  // 000C7CAE push 0x01
    Push(c, c.eax);  // 000C7CB0 push eax
    c.eax = R32(0x911540u);  // 000C7CB1 mov eax, [0x00911540]
    Push(c, c.ecx);  // 000C7CB6 push ecx
    Push(c, c.edx);  // 000C7CB7 push edx
    Push(c, c.eax);  // 000C7CB8 push eax
    CallAt(c, 0x003C934D, 0x000C7CBE);  // 000C7CB9 call 0x003C934D
    c.ecx = R32(c.esi + 0x60u);  // 000C7CBE mov ecx, [esi+0x60]
    c.edx = R32(c.esi + 0x5Cu);  // 000C7CC1 mov edx, [esi+0x5C]
    c.eax = R32(c.esi + 0x58u);  // 000C7CC4 mov eax, [esi+0x58]
    Push(c, 0x1u);  // 000C7CC7 push 0x01
    Push(c, c.ecx);  // 000C7CC9 push ecx
    c.ecx = R32(0x911540u);  // 000C7CCA mov ecx, [0x00911540]
    Push(c, c.edx);  // 000C7CD0 push edx
    Push(c, c.eax);  // 000C7CD1 push eax
    Push(c, c.ecx);  // 000C7CD2 push ecx
    CallAt(c, 0x003C9382, 0x000C7CD8);  // 000C7CD3 call 0x003C9382
    c.edx = R32(c.esi + 0xCCu);  // 000C7CD8 mov edx, [esi+0xCC]
    c.eax = R32(c.esi + 0xC8u);  // 000C7CDE mov eax, [esi+0xC8]
    c.ecx = R32(c.esi + 0xC4u);  // 000C7CE4 mov ecx, [esi+0xC4]
    Push(c, 0x1u);  // 000C7CEA push 0x01
    Push(c, c.edx);  // 000C7CEC push edx
    c.edx = R32(c.esi + 0xC0u);  // 000C7CED mov edx, [esi+0xC0]
    Push(c, c.eax);  // 000C7CF3 push eax
    c.eax = R32(c.esi + 0xBCu);  // 000C7CF4 mov eax, [esi+0xBC]
    Push(c, c.ecx);  // 000C7CFA push ecx
    c.ecx = R32(c.esi + 0xB8u);  // 000C7CFB mov ecx, [esi+0xB8]
    Push(c, c.edx);  // 000C7D01 push edx
    c.edx = R32(0x911540u);  // 000C7D02 mov edx, [0x00911540]
    Push(c, c.eax);  // 000C7D08 push eax
    Push(c, c.ecx);  // 000C7D09 push ecx
    Push(c, c.edx);  // 000C7D0A push edx
    CallAt(c, 0x003C9303, 0x000C7D10);  // 000C7D0B call 0x003C9303
    c.eax = R32(0x911540u);  // 000C7D10 mov eax, [0x00911540]
    Push(c, c.eax);  // 000C7D15 push eax
    CallAt(c, 0x003C8F89, 0x000C7D1B);  // 000C7D16 call 0x003C8F89
    c.ecx = R32(0x911540u);  // 000C7D1B mov ecx, [0x00911540]
    Push(c, c.ecx);  // 000C7D21 push ecx
    CallAt(c, 0x003C76C3, 0x000C7D27);  // 000C7D22 call 0x003C76C3
    CallAt(c, 0x003C7858, 0x000C7D2C);  // 000C7D27 call 0x003C7858
    c.edi = Pop(c);  // 000C7D2C pop edi
    c.esi = Pop(c);  // 000C7D2D pop esi
    c.ebp = Pop(c);  // 000C7D2E pop ebp
    c.ebx = Pop(c);  // 000C7D2F pop ebx
    c.esp = c.ebp;  // 000C7D30 mov esp, ebp
    c.ebp = Pop(c);  // 000C7D32 pop ebp
    return Ret(c);  // 000C7D33 ret
loc_000CB150:
    return Ret(c);  // 000CB150 ret
}

// SndVoice_ApplyParams (000C4AF0): (the voice at a register) a voice's parameters made from its source, its group's and the bank's: volume, pitch and the mix bins' levels, its audibility against the others with the same limits, and its hardware slot asked for or given back
void SndVoice_ApplyParams(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x2Cu;  // 000C4AF0 sub esp, 0x2C
    Push(c, c.edi);  // 000C4AF3 push edi
    CallAt(c, 0x000C6390, 0x000C4AF9);  // 000C4AF4 call 0x000C6390
    CallAt(c, 0x000C63A0, 0x000C4AFE);  // 000C4AF9 call 0x000C63A0
    W32(c.esp + 0x24u, c.eax);  // 000C4AFE mov [esp+0x24], eax
    CallAt(c, 0x000C6390, 0x000C4B07);  // 000C4B02 call 0x000C6390
    c.edi = c.eax;  // 000C4B07 mov edi, eax
    c.edi = c.edi + 0x8u;  // 000C4B09 add edi, 0x08
    Push(c, 0x90A8B4u);  // 000C4B0C push 0x90A8B4
    W32(c.esp + 0x14u, c.edi);  // 000C4B11 mov [esp+0x14], edi
    CallAt(c, 0x000CB5E0, 0x000C4B1A);  // 000C4B15 call 0x000CB5E0
    c.esp = c.esp + 0x4u;  // 000C4B1A add esp, 0x04
    if (c.eax == 0xFFFFFFFFu) goto loc_000C50F4;  // 000C4B20 jz 0x000C50F4
    Push(c, c.ebx);  // 000C4B26 push ebx
    Push(c, c.ebp);  // 000C4B27 push ebp
    Push(c, c.esi);  // 000C4B28 push esi
    goto loc_000C4B30;  // 000C4B29 jmp 0x000C4B30
loc_000C4B2B:
    c.eax = R32(c.esp + 0x20u);  // 000C4B2B mov eax, [esp+0x20]
loc_000C4B30:
    Push(c, c.eax);  // 000C4B30 push eax
    c.ebx = c.eax;  // 000C4B31 mov ebx, eax
    Push(c, 0x90A8B4u);  // 000C4B33 push 0x90A8B4
    W32(c.esp + 0x1Cu, c.ebx);  // 000C4B38 mov [esp+0x1C], ebx
    CallAt(c, 0x000CB600, 0x000C4B41);  // 000C4B3C call 0x000CB600
    Push(c, c.ebx);  // 000C4B41 push ebx
    Push(c, 0x90A8B4u);  // 000C4B42 push 0x90A8B4
    W32(c.esp + 0x30u, c.eax);  // 000C4B47 mov [esp+0x30], eax
    CallAt(c, 0x000CB440, 0x000C4B50);  // 000C4B4B call 0x000CB440
    c.esp = c.esp + 0x10u;  // 000C4B50 add esp, 0x10
    if (c.eax != 0xFFFFFFFFu) {  // 000C4B56 jz 0x000C4B6A
        c.ecx = R32(0x90A8E0u);  // 000C4B58 mov ecx, [0x0090A8E0]
        c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0xF8u));  // 000C4B5E imul eax, eax, 0xF8
        c.eax = c.eax + c.ecx;  // 000C4B64 add eax, ecx
        c.esi = c.eax;  // 000C4B66 mov esi, eax
        goto loc_000C4B6C;  // 000C4B68 jmp 0x000C4B6C
    }
    c.esi = 0u;  // 000C4B6A xor esi, esi
loc_000C4B6C:
    c.eax = R32(c.esi + 0xC8u);  // 000C4B6C mov eax, [esi+0xC8]
    Push(c, c.eax);  // 000C4B72 push eax
    CallAt(c, 0x000C58B0, 0x000C4B78);  // 000C4B73 call 0x000C58B0
    c.ebp = c.eax;  // 000C4B78 mov ebp, eax
    c.eax = 0u;  // 000C4B7A xor eax, eax
    c.esp = c.esp + 0x4u;  // 000C4B7C add esp, 0x04
    ua = c.ebp; ub = c.eax;
    W32(c.esp + 0x18u, c.ebp);  // 000C4B81 mov [esp+0x18], ebp
    if (ua == ub) goto loc_000C50E6;  // 000C4B85 jz 0x000C50E6
    if (uint32_t(R8(c.esi + 0xD4u)) == 0x1u) {  // 000C4B92 jnz 0x000C4BA8
        if ((uint32_t(R8(c.esi + 0xD6u)) & 0x1u) == 0) goto loc_000C50E6;  // 000C4B9B jz 0x000C50E6
        W8(c.esi + 0xD4u, uint8_t(0x2u));  // 000C4BA1 mov byte ptr [esi+0xD4], 0x02
    }
    c.ecx = R32(c.esi + 0x8u);  // 000C4BA8 mov ecx, [esi+0x08]
    c.edx = R32(c.esi + 0xCu);  // 000C4BAB mov edx, [esi+0x0C]
    W32(c.esi + 0x8u, c.eax);  // 000C4BAE mov [esi+0x08], eax
    W32(c.esi + 0xCu, c.eax);  // 000C4BB1 mov [esi+0x0C], eax
    c.eax = R32(c.esi + 0xCCu);  // 000C4BB4 mov eax, [esi+0xCC]
    Push(c, c.eax);  // 000C4BBA push eax
    Push(c, 0x90A8E4u);  // 000C4BBB push 0x90A8E4
    W32(c.esp + 0x3Cu, c.ecx);  // 000C4BC0 mov [esp+0x3C], ecx
    W32(c.esp + 0x40u, c.edx);  // 000C4BC4 mov [esp+0x40], edx
    CallAt(c, 0x000CB440, 0x000C4BCD);  // 000C4BC8 call 0x000CB440
    c.ecx = c.ecx | 0xFFFFFFFFu;  // 000C4BCD or ecx, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 000C4BD0 add esp, 0x08
    if (c.eax == c.ecx) goto loc_000C4D27;  // 000C4BD5 jz 0x000C4D27
    c.edx = R32(0x90A910u);  // 000C4BDB mov edx, [0x0090A910]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0xC8u));  // 000C4BE1 imul eax, eax, 0xC8
    c.eax = c.eax + c.edx;  // 000C4BE7 add eax, edx
    if (c.eax == 0) goto loc_000C4D27;  // 000C4BEB jz 0x000C4D27
    c.ebx = R32(c.eax + 0xCu);  // 000C4BF1 mov ebx, [eax+0x0C]
    c.ebp = R32(c.eax + 0x8u);  // 000C4BF4 mov ebp, [eax+0x08]
    c.edi = R32(c.esp + 0x38u);  // 000C4BF7 mov edi, [esp+0x38]
    c.ecx = c.eax + 0x10u;  // 000C4BFB lea ecx, [eax+0x10]
    c.eax = R32(c.esp + 0x34u);  // 000C4BFE mov eax, [esp+0x34]
    c.eax = c.eax | c.ebp;  // 000C4C02 or eax, ebp
    c.edi = c.edi | c.ebx;  // 000C4C04 or edi, ebx
    W32(c.esp + 0x34u, c.eax);  // 000C4C06 mov [esp+0x34], eax
    c.eax = c.esi + 0x10u;  // 000C4C0A lea eax, [esi+0x10]
    W32(c.esp + 0x38u, c.edi);  // 000C4C0D mov [esp+0x38], edi
    W32(c.esp + 0x24u, c.ecx);  // 000C4C11 mov [esp+0x24], ecx
    c.edi = 0u;  // 000C4C15 xor edi, edi
    c.edx = c.eax + 0x4u;  // 000C4C17 lea edx, [eax+0x04]
    c.ecx = c.ecx - c.eax;  // 000C4C1A sub ecx, eax
    W32(c.esp + 0x10u, c.edx);  // 000C4C1C mov [esp+0x10], edx
    W32(c.esp + 0x28u, c.ecx);  // 000C4C20 mov [esp+0x28], ecx
loc_000C4C24:
    c.eax = 0x1u;  // 000C4C24 mov eax, 0x01
    c.edx = 0u;  // 000C4C29 xor edx, edx
    c.ecx = c.edi;  // 000C4C2B mov ecx, edi
    CallAt(c, 0x001F1220, 0x000C4C32);  // 000C4C2D call 0x001F1220
    c.eax = c.eax & c.ebp;  // 000C4C32 and eax, ebp
    c.edx = c.edx & c.ebx;  // 000C4C34 and edx, ebx
    c.eax = c.eax | c.edx;  // 000C4C36 or eax, edx
    if (c.eax != 0) {  // 000C4C38 jz 0x000C4C48
        c.eax = R32(c.esp + 0x24u);  // 000C4C3A mov eax, [esp+0x24]
        c.ecx = R32(c.eax + c.edi * 4);  // 000C4C3E mov ecx, [eax+edi*4]
        c.edx = R32(c.esp + 0x10u);  // 000C4C41 mov edx, [esp+0x10]
        W32(c.edx - 0x4u, c.ecx);  // 000C4C45 mov [edx-0x04], ecx
    }
    c.ecx = c.edi + 0x1u;  // 000C4C48 lea ecx, [edi+0x01]
    c.eax = 0x1u;  // 000C4C4B mov eax, 0x01
    c.edx = 0u;  // 000C4C50 xor edx, edx
    CallAt(c, 0x001F1220, 0x000C4C57);  // 000C4C52 call 0x001F1220
    c.eax = c.eax & c.ebp;  // 000C4C57 and eax, ebp
    c.edx = c.edx & c.ebx;  // 000C4C59 and edx, ebx
    c.eax = c.eax | c.edx;  // 000C4C5B or eax, edx
    if (c.eax != 0) {  // 000C4C5D jz 0x000C4C6C
        c.eax = R32(c.esp + 0x10u);  // 000C4C5F mov eax, [esp+0x10]
        c.ecx = R32(c.esp + 0x28u);  // 000C4C63 mov ecx, [esp+0x28]
        c.edx = R32(c.ecx + c.eax * 1);  // 000C4C67 mov edx, [ecx+eax*1]
        W32(c.eax, c.edx);  // 000C4C6A mov [eax], edx
    }
    c.ecx = R32(c.esp + 0x10u);  // 000C4C6C mov ecx, [esp+0x10]
    c.edi = c.edi + 0x2u;  // 000C4C70 add edi, 0x02
    c.ecx = c.ecx + 0x8u;  // 000C4C73 add ecx, 0x08
    ua = c.edi; ub = 0x2Eu;
    W32(c.esp + 0x10u, c.ecx);  // 000C4C79 mov [esp+0x10], ecx
    if (int32_t(ua) < int32_t(ub)) goto loc_000C4C24;  // 000C4C7D jl 0x000C4C24
    c.ebp = R32(c.esp + 0x18u);  // 000C4C7F mov ebp, [esp+0x18]
    c.edi = R32(c.esp + 0x1Cu);  // 000C4C83 mov edi, [esp+0x1C]
loc_000C4C87:
    c.eax = R32(c.esp + 0x34u);  // 000C4C87 mov eax, [esp+0x34]
    c.ecx = R32(c.esi);  // 000C4C8B mov ecx, [esi]
    c.ebx = R32(c.esi + 0x4u);  // 000C4C8D mov ebx, [esi+0x04]
    c.ecx = c.ecx | c.eax;  // 000C4C90 or ecx, eax
    W32(c.esi, c.ecx);  // 000C4C92 mov [esi], ecx
    c.ecx = R32(c.esp + 0x38u);  // 000C4C94 mov ecx, [esp+0x38]
    c.ebx = c.ebx | c.ecx;  // 000C4C98 or ebx, ecx
    W32(c.esi + 0x4u, c.ebx);  // 000C4C9A mov [esi+0x04], ebx
    LoadSS(c, 1, R32(c.esi + 0x5Cu));  // 000C4C9D movss xmm1, dword ptr [esi+0x5C]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.edi + 0x4Cu);  // 000C4CA2 subss xmm1, [edi+0x4C]
    SetLow8(c.eax, uint32_t(R8(c.ebp + 0x5u)));  // 000C4CA7 mov al, byte ptr [ebp+0x05]
    LoadSS(c, 2, R32(c.esi + 0x60u));  // 000C4CAA movss xmm2, dword ptr [esi+0x60]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.edi + 0x50u);  // 000C4CAF subss xmm2, [edi+0x50]
    LoadSS(c, 0, R32(c.esi + 0x64u));  // 000C4CB4 movss xmm0, dword ptr [esi+0x64]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edi + 0x54u);  // 000C4CB9 subss xmm0, [edi+0x54]
    LoadSS(c, 3, R32(c.esi + 0x78u));  // 000C4CBE movss xmm3, dword ptr [esi+0x78]
    c.ebx = c.esi + 0x10u;  // 000C4CC3 lea ebx, [esi+0x10]
    c.xmm[4] = c.xmm[1];  // 000C4CC6 movaps xmm4, xmm1
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[1].f[0]);  // 000C4CC9 mulss xmm4, xmm1
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[0].f[0]);  // 000C4CCD mulss xmm0, xmm0
    SetLow8(c.ecx, (c.eax & 0xFF));  // 000C4CD1 mov cl, al
    SetLow8(c.ecx, (c.ecx & 0xFF) & 0x1u);  // 000C4CD3 and cl, 0x01
    ua = (c.ecx & 0xFF);
    c.xmm[1] = c.xmm[2];  // 000C4CD6 movaps xmm1, xmm2
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 000C4CD9 addss xmm0, xmm4
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 000C4CDD mulss xmm1, xmm2
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[3].f[0]);  // 000C4CE1 mulss xmm3, xmm3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 000C4CE5 addss xmm0, xmm1
    if (ua == 0) goto loc_000C4D54;  // 000C4CE9 jz 0x000C4D54
    if (((c.eax & 0xFF) & 0x8u) == 0) goto loc_000C4D54;  // 000C4CED jz 0x000C4D54
    if (!(c.xmm[0].f[0] >= c.xmm[3].f[0])) goto loc_000C4D54;  // 000C4CF2 jb 0x000C4D54
    if (uint32_t(R16(c.esi + 0xD0u)) == 0xFFFFu) goto loc_000C4D62;  // 000C4CFC jz 0x000C4D62
    c.xmm[1] = c.xmm[3];  // 000C4CFE movaps xmm1, xmm3
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83F278u));  // 000C4D01 mulss xmm1, [0x0083F278]
    if (!(c.xmm[0].f[0] >= c.xmm[1].f[0])) goto loc_000C4D54;  // 000C4D0C jb 0x000C4D54
    W8(c.esi + 0xD6u, uint8_t(uint32_t(R8(c.esi + 0xD6u)) | 0x20u));  // 000C4D0E or byte ptr [esi+0xD6], 0x20
    c.edx = R32(c.esp + 0x14u);  // 000C4D15 mov edx, [esp+0x14]
    Push(c, c.edx);  // 000C4D19 push edx
    CallAt(c, 0x000C3F00, 0x000C4D1F);  // 000C4D1A call 0x000C3F00
    c.esp = c.esp + 0x4u;  // 000C4D1F add esp, 0x04
    goto loc_000C50E6;  // 000C4D22 jmp 0x000C50E6
loc_000C4D27:
    if (R32(c.esi + 0xCCu) == c.ecx) goto loc_000C4C87;  // 000C4D2D jz 0x000C4C87
    ua = uint32_t(R8(c.esi + 0xD6u)); ub = 0x8u;
    W32(c.esi + 0xCCu, c.ecx);  // 000C4D3A mov [esi+0xCC], ecx
    if ((ua & ub) == 0) goto loc_000C4C87;  // 000C4D40 jz 0x000C4C87
    Push(c, c.ebx);  // 000C4D46 push ebx
    CallAt(c, 0x000C3F50, 0x000C4D4C);  // 000C4D47 call 0x000C3F50
    c.esp = c.esp + 0x4u;  // 000C4D4C add esp, 0x04
    goto loc_000C50E6;  // 000C4D4F jmp 0x000C50E6
loc_000C4D54:
    if (uint32_t(R16(c.esi + 0xD0u)) != 0xFFFFu) goto loc_000C4E10;  // 000C4D5C jnz 0x000C4E10
loc_000C4D62:
    if ((c.ecx & 0xFF) == 0) goto loc_000C4D73;  // 000C4D64 jz 0x000C4D73
    if (((c.eax & 0xFF) & 0x8u) == 0) goto loc_000C4D73;  // 000C4D68 jz 0x000C4D73
    if (c.xmm[0].f[0] >= c.xmm[3].f[0]) goto loc_000C50E6;  // 000C4D6D jnb 0x000C50E6
loc_000C4D73:
    c.ecx = R32(c.esp + 0x14u);  // 000C4D73 mov ecx, [esp+0x14]
    c.edx = R32(c.esi + 0xC8u);  // 000C4D77 mov edx, [esi+0xC8]
    c.eax = 0u;  // 000C4D7D xor eax, eax
    SetLow8(c.eax, uint32_t(R8(c.esi + 0xD6u)));  // 000C4D7F mov al, byte ptr [esi+0xD6]
    c.eax = c.eax & 0x40u;  // 000C4D85 and eax, 0x40
    Push(c, c.eax);  // 000C4D88 push eax
    Push(c, c.ecx);  // 000C4D89 push ecx
    Push(c, c.edx);  // 000C4D8A push edx
    CallAt(c, 0x000C84B0, 0x000C4D90);  // 000C4D8B call 0x000C84B0
    c.esp = c.esp + 0xCu;  // 000C4D90 add esp, 0x0C
    ua = (c.eax & 0xFFFF); ub = 0xFFFFu;
    W16(c.esi + 0xD0u, uint16_t((c.eax & 0xFFFF)));  // 000C4D97 mov word ptr [esi+0xD0], ax
    if (ua != ub) goto loc_000C4DD4;  // 000C4D9E jnz 0x000C4DD4
    c.ecx = R32(c.esi + 0xD8u);  // 000C4DA0 mov ecx, [esi+0xD8]
    c.ecx = c.ecx + 1u;  // 000C4DA6 inc ecx
    c.eax = c.ecx;  // 000C4DA7 mov eax, ecx
    ua = c.eax; ub = 0xAu;
    W32(c.esi + 0xD8u, c.ecx);  // 000C4DAC mov [esi+0xD8], ecx
    if (ua <= ub) goto loc_000C50E6;  // 000C4DB2 jbe 0x000C50E6
    if ((uint32_t(R8(c.ebp + 0x5u)) & 0x8u) != 0) goto loc_000C50E6;  // 000C4DBC jnz 0x000C50E6
loc_000C4DC2:
    c.eax = R32(c.esp + 0x14u);  // 000C4DC2 mov eax, [esp+0x14]
    Push(c, c.eax);  // 000C4DC6 push eax
    CallAt(c, 0x000C3F50, 0x000C4DCC);  // 000C4DC7 call 0x000C3F50
    c.esp = c.esp + 0x4u;  // 000C4DCC add esp, 0x04
    goto loc_000C50E6;  // 000C4DCF jmp 0x000C50E6
loc_000C4DD4:
    SetLow8(c.eax, uint32_t(R8(c.esi + 0xD6u)));  // 000C4DD4 mov al, byte ptr [esi+0xD6]
    if (((c.eax & 0xFF) & 0x20u) != 0) {  // 000C4DDC jz 0x000C4DED
        SetLow8(c.eax, (c.eax & 0xFF) & 0xDFu);  // 000C4DDE and al, 0xDF
        W8(c.esi + 0xD6u, uint8_t((c.eax & 0xFF)));  // 000C4DE0 mov byte ptr [esi+0xD6], al
        W8(c.esi + 0xD4u, uint8_t(0x1u));  // 000C4DE6 mov byte ptr [esi+0xD4], 0x01
    }
    c.edx = R32(c.esp + 0x34u);  // 000C4DED mov edx, [esp+0x34]
    c.ecx = R32(c.esi);  // 000C4DF1 mov ecx, [esi]
    c.eax = R32(c.esp + 0x38u);  // 000C4DF3 mov eax, [esp+0x38]
    c.edx = c.edx | c.ecx;  // 000C4DF7 or edx, ecx
    W32(c.esp + 0x34u, c.edx);  // 000C4DF9 mov [esp+0x34], edx
    c.edx = R32(c.esi + 0x4u);  // 000C4DFD mov edx, [esi+0x04]
    c.eax = c.eax | c.edx;  // 000C4E00 or eax, edx
    W32(c.esp + 0x38u, c.eax);  // 000C4E02 mov [esp+0x38], eax
    W32(c.esi + 0xD8u, 0x0u);  // 000C4E06 mov dword ptr [esi+0xD8], 0x00
loc_000C4E10:
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0xD0u)))));  // 000C4E10 movsx ecx, word ptr [esi+0xD0]
    c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(0xE0u));  // 000C4E17 imul ecx, ecx, 0xE0
    c.ecx = c.ecx + 0x911548u;  // 000C4E1D add ecx, 0x911548
    ua = uint32_t(R8(c.ecx + 0xC0u)); ub = 0x6u;
    W32(c.esp + 0x10u, c.ecx);  // 000C4E2A mov [esp+0x10], ecx
    if (ua == ub) {  // 000C4E2E jnz 0x000C4E42
        if ((uint32_t(R8(c.ebp + 0x5u)) & 0x8u) == 0) goto loc_000C4DC2;  // 000C4E34 jz 0x000C4DC2
        W8(c.ecx + 0xC0u, uint8_t(0x1u));  // 000C4E36 mov byte ptr [ecx+0xC0], 0x01
        goto loc_000C50E6;  // 000C4E3D jmp 0x000C50E6
    }
    SetLow8(c.eax, uint32_t(R8(c.esi + 0xD7u)));  // 000C4E42 mov al, byte ptr [esi+0xD7]
    if (((c.eax & 0xFF) & 0x2u) != 0) {  // 000C4E4A jz 0x000C4E77
        SetLow8(c.eax, (c.eax & 0xFF) & 0xFDu);  // 000C4E4C and al, 0xFD
        W8(c.esi + 0xD7u, uint8_t((c.eax & 0xFF)));  // 000C4E4E mov byte ptr [esi+0xD7], al
        if (uint32_t(R8(c.esi + 0xD4u)) == 0x4u) {  // 000C4E5B jnz 0x000C4E64
            W8(c.ecx + 0xC1u, uint8_t(uint32_t(R8(c.ecx + 0xC1u)) | 0x2u));  // 000C4E5D or byte ptr [ecx+0xC1], 0x02
        }
        SetLow8(c.edx, uint32_t(R8(c.esi + 0xD4u)));  // 000C4E64 mov dl, byte ptr [esi+0xD4]
        W8(c.esi + 0xD5u, uint8_t((c.edx & 0xFF)));  // 000C4E6A mov byte ptr [esi+0xD5], dl
        W8(c.esi + 0xD4u, uint8_t(0x5u));  // 000C4E70 mov byte ptr [esi+0xD4], 0x05
    }
    SetLow8(c.eax, uint32_t(R8(c.esi + 0xD7u)));  // 000C4E77 mov al, byte ptr [esi+0xD7]
    if (((c.eax & 0xFF) & 0x4u) == 0) goto loc_000C4EA0;  // 000C4E7F jz 0x000C4EA0
    SetLow8(c.eax, (c.eax & 0xFF) & 0xFBu);  // 000C4E81 and al, 0xFB
    W8(c.esi + 0xD7u, uint8_t((c.eax & 0xFF)));  // 000C4E83 mov byte ptr [esi+0xD7], al
    SetLow8(c.eax, uint32_t(R8(c.esi + 0xD5u)));  // 000C4E89 mov al, byte ptr [esi+0xD5]
    ua = (c.eax & 0xFF); ub = 0x4u;
    W8(c.esi + 0xD4u, uint8_t((c.eax & 0xFF)));  // 000C4E91 mov byte ptr [esi+0xD4], al
    if (ua != ub) goto loc_000C4EA0;  // 000C4E97 jnz 0x000C4EA0
    W8(c.ecx + 0xC1u, uint8_t(uint32_t(R8(c.ecx + 0xC1u)) | 0x4u));  // 000C4E99 or byte ptr [ecx+0xC1], 0x04
loc_000C4EA0:
    if (uint32_t(R8(c.esi + 0xD4u)) != 0x2u) goto loc_000C4EB9;  // 000C4EA7 jnz 0x000C4EB9
    if (uint32_t(R8(c.ecx + 0xC0u)) != 0x3u) goto loc_000C4EB9;  // 000C4EB0 jnz 0x000C4EB9
    W8(c.esi + 0xD4u, uint8_t(0x3u));  // 000C4EB2 mov byte ptr [esi+0xD4], 0x03
loc_000C4EB9:
    if (uint32_t(R8(c.esi + 0xD4u)) != 0x3u) goto loc_000C4ED9;  // 000C4EC0 jnz 0x000C4ED9
    if ((uint32_t(R8(c.esi + 0xD6u)) & 0x2u) == 0) goto loc_000C4ED9;  // 000C4EC9 jz 0x000C4ED9
    W8(c.esi + 0xD4u, uint8_t(0x4u));  // 000C4ECB mov byte ptr [esi+0xD4], 0x04
    W8(c.ecx + 0xC1u, uint8_t(uint32_t(R8(c.ecx + 0xC1u)) | 0x1u));  // 000C4ED2 or byte ptr [ecx+0xC1], 0x01
loc_000C4ED9:
    SetLow8(c.eax, uint32_t(R8(c.esi + 0xD7u)));  // 000C4ED9 mov al, byte ptr [esi+0xD7]
    if (((c.eax & 0xFF) & 0x8u) == 0) goto loc_000C4F06;  // 000C4EE1 jz 0x000C4F06
    SetLow8(c.eax, (c.eax & 0xFF) & 0xF7u);  // 000C4EE3 and al, 0xF7
    W8(c.esi + 0xD7u, uint8_t((c.eax & 0xFF)));  // 000C4EE5 mov byte ptr [esi+0xD7], al
    ua = uint32_t(R8(c.esi + 0xD6u)); ub = 0x10u;
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0xC1u)));  // 000C4EF2 mov al, byte ptr [ecx+0xC1]
    if ((ua & ub) != 0) {  // 000C4EF8 jz 0x000C4EFE
        SetLow8(c.eax, (c.eax & 0xFF) | 0x20u);  // 000C4EFA or al, 0x20
        goto loc_000C4F00;  // 000C4EFC jmp 0x000C4F00
    }
    SetLow8(c.eax, (c.eax & 0xFF) | 0x40u);  // 000C4EFE or al, 0x40
loc_000C4F00:
    W8(c.ecx + 0xC1u, uint8_t((c.eax & 0xFF)));  // 000C4F00 mov byte ptr [ecx+0xC1], al
loc_000C4F06:
    c.eax = c.ecx + 0x8u;  // 000C4F06 lea eax, [ecx+0x08]
    c.edi = 0u;  // 000C4F09 xor edi, edi
    c.ebp = c.eax + 0x4u;  // 000C4F0B lea ebp, [eax+0x04]
    c.ebx = c.ebx - c.eax;  // 000C4F0E sub ebx, eax
    W32(c.esp + 0x24u, c.ebp);  // 000C4F10 mov [esp+0x24], ebp
    W32(c.esp + 0x28u, c.ebx);  // 000C4F14 mov [esp+0x28], ebx
    goto loc_000C4F20;  // 000C4F18 jmp 0x000C4F20
loc_000C4F20:
    c.eax = 0x1u;  // 000C4F20 mov eax, 0x01
    c.edx = 0u;  // 000C4F25 xor edx, edx
    c.ecx = c.edi;  // 000C4F27 mov ecx, edi
    CallAt(c, 0x001F1220, 0x000C4F2E);  // 000C4F29 call 0x001F1220
    c.ebx = R32(c.esp + 0x34u);  // 000C4F2E mov ebx, [esp+0x34]
    c.ecx = R32(c.esp + 0x38u);  // 000C4F32 mov ecx, [esp+0x38]
    c.eax = c.eax & c.ebx;  // 000C4F36 and eax, ebx
    c.edx = c.edx & c.ecx;  // 000C4F38 and edx, ecx
    c.eax = c.eax | c.edx;  // 000C4F3A or eax, edx
    if (c.eax != 0) {  // 000C4F3C jz 0x000C4F47
        c.eax = c.esi + 0x10u;  // 000C4F3E lea eax, [esi+0x10]
        c.eax = R32(c.eax + c.edi * 4);  // 000C4F41 mov eax, [eax+edi*4]
        W32(c.ebp - 0x4u, c.eax);  // 000C4F44 mov [ebp-0x04], eax
    }
    c.ecx = c.edi + 0x1u;  // 000C4F47 lea ecx, [edi+0x01]
    c.eax = 0x1u;  // 000C4F4A mov eax, 0x01
    c.edx = 0u;  // 000C4F4F xor edx, edx
    CallAt(c, 0x001F1220, 0x000C4F56);  // 000C4F51 call 0x001F1220
    c.ecx = R32(c.esp + 0x38u);  // 000C4F56 mov ecx, [esp+0x38]
    c.eax = c.eax & c.ebx;  // 000C4F5A and eax, ebx
    c.edx = c.edx & c.ecx;  // 000C4F5C and edx, ecx
    c.eax = c.eax | c.edx;  // 000C4F5E or eax, edx
    if (c.eax != 0) {  // 000C4F60 jz 0x000C4F6C
        c.ecx = R32(c.esp + 0x28u);  // 000C4F62 mov ecx, [esp+0x28]
        c.edx = R32(c.ecx + c.ebp * 1);  // 000C4F66 mov edx, [ecx+ebp*1]
        W32(c.ebp, c.edx);  // 000C4F69 mov [ebp], edx
    }
    c.edi = c.edi + 0x2u;  // 000C4F6C add edi, 0x02
    c.ebp = c.ebp + 0x8u;  // 000C4F6F add ebp, 0x08
    if (int32_t(c.edi) < int32_t(0x2Eu)) goto loc_000C4F20;  // 000C4F75 jl 0x000C4F20
    c.ebp = R32(c.esp + 0x18u);  // 000C4F77 mov ebp, [esp+0x18]
    c.edi = R32(c.ebp + 0x14u);  // 000C4F7B mov edi, [ebp+0x14]
    ua = c.edi;
    LoadSS(c, 2, R32(c.esi + 0x10u));  // 000C4F80 movss xmm2, dword ptr [esi+0x10]
    LoadSS(c, 3, R32(c.esi + 0x14u));  // 000C4F85 movss xmm3, dword ptr [esi+0x14]
    LoadSS(c, 4, R32(c.esi + 0x7Cu));  // 000C4F8A movss xmm4, dword ptr [esi+0x7C]
    if (ua == 0) goto loc_000C5060;  // 000C4F8F jz 0x000C5060
    c.eax = R32(c.edi);  // 000C4F95 mov eax, [edi]
    c.eax = c.eax & 0x1u;  // 000C4F97 and eax, 0x01
    ua = c.eax;
    W32(c.esp + 0x28u, c.eax);  // 000C4F9A mov [esp+0x28], eax
    c.eax = 0x0u;  // 000C4F9E mov eax, 0x00
    if (ua == 0) goto loc_000C4FCA;  // 000C4FA3 jz 0x000C4FCA
    if (c.eax != 0) goto loc_000C4FCA;  // 000C4FA7 jnz 0x000C4FCA
    Push(c, c.eax);  // 000C4FA9 push eax
    Push(c, 0x1u);  // 000C4FAA push 0x01
    CallAt(c, 0x000C39A0, 0x000C4FB1);  // 000C4FAC call 0x000C39A0
    c.esp = c.esp + 0x8u;  // 000C4FB1 add esp, 0x08
    c.eax = c.eax - 1u;  // 000C4FB4 dec eax
    if (c.eax == 0xFFFFFFFFu) goto loc_000C4FCA;  // 000C4FB8 jz 0x000C4FCA
    LoadSS(c, 1, R32(c.edi + c.eax * 4 + 0x8u));  // 000C4FBA movss xmm1, dword ptr [edi+eax*4+0x08]
    LoadSS(c, 0, R32(0x83EB20u));  // 000C4FC0 movss xmm0, dword ptr [0x0083EB20]
    goto loc_000C4FD5;  // 000C4FC8 jmp 0x000C4FD5
loc_000C4FCA:
    LoadSS(c, 0, R32(0x83EB20u));  // 000C4FCA movss xmm0, dword ptr [0x0083EB20]
    c.xmm[1] = c.xmm[0];  // 000C4FD2 movaps xmm1, xmm0
loc_000C4FD5:
    c.eax = R32(c.edi);  // 000C4FD5 mov eax, [edi]
    c.ecx = R32(c.edi + 0x4u);  // 000C4FD7 mov ecx, [edi+0x04]
    c.edx = c.eax;  // 000C4FDA mov edx, eax
    c.edx = c.edx & 0x2u;  // 000C4FDC and edx, 0x02
    ua = c.edx;
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 000C4FDF mulss xmm1, xmm2
    W32(c.esp + 0x2Cu, c.ecx);  // 000C4FE3 mov [esp+0x2C], ecx
    c.xmm[2] = c.xmm[1];  // 000C4FE7 movaps xmm2, xmm1
    W32(c.esp + 0x28u, c.edx);  // 000C4FEA mov [esp+0x28], edx
    c.ecx = 0x0u;  // 000C4FEE mov ecx, 0x00
    if (ua == 0) goto loc_000C5014;  // 000C4FF3 jz 0x000C5014
    if (c.ecx != 0) goto loc_000C5014;  // 000C4FF7 jnz 0x000C5014
    c.eax = c.eax & 0x3u;  // 000C4FF9 and eax, 0x03
    Push(c, c.ecx);  // 000C4FFC push ecx
    Push(c, c.eax);  // 000C4FFD push eax
    CallAt(c, 0x000C39A0, 0x000C5003);  // 000C4FFE call 0x000C39A0
    c.esp = c.esp + 0x8u;  // 000C5003 add esp, 0x08
    c.eax = c.eax - 1u;  // 000C5006 dec eax
    if (c.eax == 0xFFFFFFFFu) goto loc_000C5014;  // 000C500A jz 0x000C5014
    LoadSS(c, 1, R32(c.edi + c.eax * 4 + 0x8u));  // 000C500C movss xmm1, dword ptr [edi+eax*4+0x08]
    goto loc_000C5017;  // 000C5012 jmp 0x000C5017
loc_000C5014:
    c.xmm[1] = c.xmm[0];  // 000C5014 movaps xmm1, xmm0
loc_000C5017:
    c.eax = R32(c.edi);  // 000C5017 mov eax, [edi]
    c.ecx = R32(c.edi + 0x4u);  // 000C5019 mov ecx, [edi+0x04]
    c.edx = c.eax;  // 000C501C mov edx, eax
    c.edx = c.edx & 0x8000000u;  // 000C501E and edx, 0x8000000
    ua = c.edx;
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 000C5024 mulss xmm1, xmm3
    W32(c.esp + 0x2Cu, c.ecx);  // 000C5028 mov [esp+0x2C], ecx
    c.xmm[3] = c.xmm[1];  // 000C502C movaps xmm3, xmm1
    W32(c.esp + 0x28u, c.edx);  // 000C502F mov [esp+0x28], edx
    c.ecx = 0x0u;  // 000C5033 mov ecx, 0x00
    if (ua == 0) goto loc_000C5059;  // 000C5038 jz 0x000C5059
    if (c.ecx != 0) goto loc_000C5059;  // 000C503C jnz 0x000C5059
    c.eax = c.eax & 0xFFFFFFFu;  // 000C503E and eax, 0xFFFFFFF
    Push(c, c.ecx);  // 000C5043 push ecx
    Push(c, c.eax);  // 000C5044 push eax
    CallAt(c, 0x000C39A0, 0x000C504A);  // 000C5045 call 0x000C39A0
    c.esp = c.esp + 0x8u;  // 000C504A add esp, 0x08
    c.eax = c.eax - 1u;  // 000C504D dec eax
    if (c.eax == 0xFFFFFFFFu) goto loc_000C5059;  // 000C5051 jz 0x000C5059
    LoadSS(c, 0, R32(c.edi + c.eax * 4 + 0x8u));  // 000C5053 movss xmm0, dword ptr [edi+eax*4+0x08]
loc_000C5059:
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 000C5059 mulss xmm0, xmm4
    c.xmm[4] = c.xmm[0];  // 000C505D movaps xmm4, xmm0
loc_000C5060:
    c.eax = R32(c.ebp + 0x10u);  // 000C5060 mov eax, [ebp+0x10]
    if (c.eax != 0) {  // 000C5065 jz 0x000C507F
        LoadSS(c, 0, R32(c.eax + 0x8u));  // 000C5067 movss xmm0, dword ptr [eax+0x08]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 000C506C mulss xmm0, xmm2
        c.xmm[2] = c.xmm[0];  // 000C5070 movaps xmm2, xmm0
        LoadSS(c, 0, R32(c.eax + 0xCu));  // 000C5073 movss xmm0, dword ptr [eax+0x0C]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 000C5078 mulss xmm0, xmm3
        c.xmm[3] = c.xmm[0];  // 000C507C movaps xmm3, xmm0
    }
    c.eax = R32(c.esp + 0x30u);  // 000C507F mov eax, [esp+0x30]
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 000C5083 movss xmm0, dword ptr [eax+0x08]
    LoadSS(c, 1, R32(c.eax + 0xCu));  // 000C5088 movss xmm1, dword ptr [eax+0x0C]
    c.eax = R32(c.esi + 0xF4u);  // 000C508D mov eax, [esi+0xF4]
    ua = c.eax;
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 000C5095 mulss xmm0, xmm2
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 000C5099 mulss xmm1, xmm3
    if (int32_t(ua) > 0) {  // 000C509D jle 0x000C50AE
        LoadSS(c, 2, R32(0x8BD768u));  // 000C509F movss xmm2, dword ptr [0x008BD768]
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 000C50A7 mulss xmm2, xmm0
        c.xmm[0] = c.xmm[2];  // 000C50AB movaps xmm0, xmm2
    }
    c.eax = R32(c.esp + 0x10u);  // 000C50AE mov eax, [esp+0x10]
    c.ecx = R32(c.esp + 0x24u);  // 000C50B2 mov ecx, [esp+0x24]
    c.edi = R32(c.esp + 0x1Cu);  // 000C50B6 mov edi, [esp+0x1C]
    c.eax = c.eax + 0x8u;  // 000C50BA add eax, 0x08
    W32(c.eax, c.xmm[0].u[0]);  // 000C50BD movss [eax], xmm0
    W32(c.eax + 0x6Cu, c.xmm[4].u[0]);  // 000C50C1 movss [eax+0x6C], xmm4
    c.eax = R32(c.esp + 0x10u);  // 000C50C6 mov eax, [esp+0x10]
    W32(c.ecx, c.xmm[1].u[0]);  // 000C50CA movss [ecx], xmm1
    c.edx = R32(c.eax);  // 000C50CE mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 000C50D0 mov ecx, [eax+0x04]
    c.ebx = c.ebx | 0x8000003u;  // 000C50D3 or ebx, 0x8000003
    c.edx = c.edx | c.ebx;  // 000C50D9 or edx, ebx
    W32(c.eax, c.edx);  // 000C50DB mov [eax], edx
    c.edx = R32(c.esp + 0x38u);  // 000C50DD mov edx, [esp+0x38]
    c.ecx = c.ecx | c.edx;  // 000C50E1 or ecx, edx
    W32(c.eax + 0x4u, c.ecx);  // 000C50E3 mov [eax+0x04], ecx
loc_000C50E6:
    if (R32(c.esp + 0x20u) != 0xFFFFFFFFu) goto loc_000C4B2B;  // 000C50EB jnz 0x000C4B2B
    c.esi = Pop(c);  // 000C50F1 pop esi
    c.ebp = Pop(c);  // 000C50F2 pop ebp
    c.ebx = Pop(c);  // 000C50F3 pop ebx
loc_000C50F4:
    c.edi = Pop(c);  // 000C50F4 pop edi
    c.esp = c.esp + 0x2Cu;  // 000C50F5 add esp, 0x2C
    return Ret(c);  // 000C50F8 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(000C3700) { decomp::SndSys_Update(ctx); }
DECOMP_FUNC(000C4AF0) { decomp::SndVoice_ApplyParams(ctx); }
