// script / PIANLUPO mission section, agent 1 round 82: pianlupo level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}

// BroLvl_piano_lupo_SetupCutsceneActors_WaitOnObject_613190 (00613190): the texts piano_lupo_Cutscene, hawkins, bloomfield, denley, c_hawksic1_lod0, c_brooksic1_lod0, c_vicsic1_lod0, soldier, piano_lupo_Characters, c_hawksic1, c_brooksic1, c_vicsic1, redshirt; calls ScriptString_FromText, Scr_WaitOnObject, ScriptString_Release, ScriptString_Copy, ScrObj_SetString_C44, Scr_WaitFrames; the script interface's 0x922494, 0x9224A4, 0x922C44, 0x922A40, 0x922548, 0x922214, 0x922210, 0x92282C, 0x922A44, 0x922830; an SEH frame
void BroLvl_piano_lupo_SetupCutsceneActors_WaitOnObject_613190(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00613190 push 0xFFFFFFFF
    Push(c, 0x3540B6u);  // 00613192 push 0x3540B6
    c.eax = R32(c.fs_base);  // 00613197 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0061319D push eax
    W32(c.fs_base, c.esp);  // 0061319E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006131A5 push ecx
    Push(c, c.ebx);  // 006131A6 push ebx
    SetLow8(c.ebx, uint32_t(R8(c.esp + 0x1Cu)));  // 006131A7 mov bl, byte ptr [esp+0x1C]
    Push(c, c.ebp);  // 006131AB push ebp
    Push(c, c.esi);  // 006131AC push esi
    c.ebp = 0u;  // 006131AD xor ebp, ebp
    c.esi = c.esi | 0xFFFFFFFFu;  // 006131AF or esi, 0xFFFFFFFF
    ua = (c.ebx & 0xFF);
    Push(c, c.edi);  // 006131B4 push edi
    if (ua != 0) {  // 006131B5 jz 0x00613227
        Push(c, 0x80F120u);  // 006131B7 push 0x80F120
        c.ecx = c.esp + 0x2Cu;  // 006131BC lea ecx, [esp+0x2C]
        CallAt(c, 0x0011EB50, 0x006131C5);  // 006131C0 call 0x0011EB50
        c.eax = c.esp + 0x28u;  // 006131C5 lea eax, [esp+0x28]
        Push(c, c.eax);  // 006131C9 push eax
        W32(c.esp + 0x20u, c.ebp);  // 006131CA mov [esp+0x20], ebp
        CallAt(c, R32(0x922494u), 0x006131D4);  // 006131CE call [0x00922494]
        c.edi = c.eax;  // 006131D4 mov edi, eax
        Push(c, c.ebp);  // 006131D6 push ebp
        Push(c, c.edi);  // 006131D7 push edi
        CallAt(c, R32(0x9224A4u), 0x006131DE);  // 006131D8 call [0x009224A4]
        Push(c, c.edi);  // 006131DE push edi
        CallAt(c, 0x0011E780, 0x006131E4);  // 006131DF call 0x0011E780
        c.esp = c.esp + 0x10u;  // 006131E4 add esp, 0x10
        c.ecx = c.esp + 0x28u;  // 006131E7 lea ecx, [esp+0x28]
        W32(c.esp + 0x1Cu, c.esi);  // 006131EB mov [esp+0x1C], esi
        CallAt(c, 0x0011D640, 0x006131F4);  // 006131EF call 0x0011D640
        Push(c, 0x80F120u);  // 006131F4 push 0x80F120
        c.ecx = c.esp + 0x2Cu;  // 006131F9 lea ecx, [esp+0x2C]
        CallAt(c, 0x0011EB50, 0x00613202);  // 006131FD call 0x0011EB50
        c.ecx = c.esp + 0x28u;  // 00613202 lea ecx, [esp+0x28]
        Push(c, c.ecx);  // 00613206 push ecx
        W32(c.esp + 0x20u, 0x1u);  // 00613207 mov dword ptr [esp+0x20], 0x01
        CallAt(c, R32(0x922494u), 0x00613215);  // 0061320F call [0x00922494]
        c.esp = c.esp + 0x4u;  // 00613215 add esp, 0x04
        c.ecx = c.esp + 0x28u;  // 00613218 lea ecx, [esp+0x28]
        c.ebp = c.eax;  // 0061321C mov ebp, eax
        W32(c.esp + 0x1Cu, c.esi);  // 0061321E mov [esp+0x1C], esi
        CallAt(c, 0x0011D640, 0x00613227);  // 00613222 call 0x0011D640
    }
    c.eax = R32(c.esp + 0x24u);  // 00613227 mov eax, [esp+0x24]
    if (c.eax != 0x1u) goto loc_006134C9;  // 0061322E jnz 0x006134C9
    Push(c, 0x7F96D8u);  // 00613234 push 0x7F96D8
    c.ecx = c.esp + 0x2Cu;  // 00613239 lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x00613242);  // 0061323D call 0x0011EB50
    c.edi = R32(0x921F04u);  // 00613242 mov edi, [0x00921F04]
    Push(c, c.ecx);  // 00613248 push ecx
    c.edx = c.esp + 0x2Cu;  // 00613249 lea edx, [esp+0x2C]
    c.ecx = c.esp;  // 0061324D mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0061324F mov [esp+0x14], esp
    Push(c, c.edx);  // 00613253 push edx
    W32(c.esp + 0x24u, 0x2u);  // 00613254 mov dword ptr [esp+0x24], 0x02
    c.edi = c.edi + 0x880u;  // 0061325C add edi, 0x880
    CallAt(c, 0x0011D5E0, 0x00613267);  // 00613262 call 0x0011D5E0
    c.eax = R32(c.edi);  // 00613267 mov eax, [edi]
    Push(c, c.eax);  // 00613269 push eax
    CallAt(c, R32(0x922C44u), 0x00613270);  // 0061326A call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 00613270 add esp, 0x08
    c.ecx = c.esp + 0x28u;  // 00613273 lea ecx, [esp+0x28]
    W32(c.esp + 0x1Cu, c.esi);  // 00613277 mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x00613280);  // 0061327B call 0x0011D640
    Push(c, 0x7F602Cu);  // 00613280 push 0x7F602C
    c.ecx = c.esp + 0x2Cu;  // 00613285 lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x0061328E);  // 00613289 call 0x0011EB50
    c.edi = R32(0x921F04u);  // 0061328E mov edi, [0x00921F04]
    Push(c, c.ecx);  // 00613294 push ecx
    c.edx = c.esp + 0x2Cu;  // 00613295 lea edx, [esp+0x2C]
    c.ecx = c.esp;  // 00613299 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0061329B mov [esp+0x14], esp
    Push(c, c.edx);  // 0061329F push edx
    W32(c.esp + 0x24u, 0x3u);  // 006132A0 mov dword ptr [esp+0x24], 0x03
    c.edi = c.edi + 0x854u;  // 006132A8 add edi, 0x854
    CallAt(c, 0x0011D5E0, 0x006132B3);  // 006132AE call 0x0011D5E0
    c.eax = R32(c.edi);  // 006132B3 mov eax, [edi]
    Push(c, c.eax);  // 006132B5 push eax
    CallAt(c, R32(0x922C44u), 0x006132BC);  // 006132B6 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 006132BC add esp, 0x08
    c.ecx = c.esp + 0x28u;  // 006132BF lea ecx, [esp+0x28]
    W32(c.esp + 0x1Cu, c.esi);  // 006132C3 mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x006132CC);  // 006132C7 call 0x0011D640
    Push(c, 0x7F96C0u);  // 006132CC push 0x7F96C0
    c.ecx = c.esp + 0x2Cu;  // 006132D1 lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x006132DA);  // 006132D5 call 0x0011EB50
    c.edi = R32(0x921F04u);  // 006132DA mov edi, [0x00921F04]
    Push(c, c.ecx);  // 006132E0 push ecx
    c.edx = c.esp + 0x2Cu;  // 006132E1 lea edx, [esp+0x2C]
    c.ecx = c.esp;  // 006132E5 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 006132E7 mov [esp+0x14], esp
    Push(c, c.edx);  // 006132EB push edx
    W32(c.esp + 0x24u, 0x4u);  // 006132EC mov dword ptr [esp+0x24], 0x04
    c.edi = c.edi + 0x960u;  // 006132F4 add edi, 0x960
    CallAt(c, 0x0011D5E0, 0x006132FF);  // 006132FA call 0x0011D5E0
    c.eax = R32(c.edi);  // 006132FF mov eax, [edi]
    Push(c, c.eax);  // 00613301 push eax
    CallAt(c, R32(0x922C44u), 0x00613308);  // 00613302 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 00613308 add esp, 0x08
    c.ecx = c.esp + 0x28u;  // 0061330B lea ecx, [esp+0x28]
    W32(c.esp + 0x1Cu, c.esi);  // 0061330F mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x00613318);  // 00613313 call 0x0011D640
    c.ecx = R32(0x921F04u);  // 00613318 mov ecx, [0x00921F04]
    c.eax = R32(c.ecx + 0x880u);  // 0061331E mov eax, [ecx+0x880]
    Push(c, c.eax);  // 00613324 push eax
    CallAt(c, R32(0x922A40u), 0x0061332B);  // 00613325 call [0x00922A40]
    c.edx = R32(0x921F04u);  // 0061332B mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x854u);  // 00613331 mov eax, [edx+0x854]
    Push(c, c.eax);  // 00613337 push eax
    CallAt(c, R32(0x922A40u), 0x0061333E);  // 00613338 call [0x00922A40]
    c.eax = R32(0x921F04u);  // 0061333E mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x960u);  // 00613343 mov eax, [eax+0x960]
    Push(c, c.eax);  // 00613349 push eax
    CallAt(c, R32(0x922A40u), 0x00613350);  // 0061334A call [0x00922A40]
    c.esp = c.esp + 0xCu;  // 00613350 add esp, 0x0C
    if ((c.ebx & 0xFF) != 0) {  // 00613355 jz 0x00613417
        Push(c, 0x80F110u);  // 0061335B push 0x80F110
        c.ecx = c.esp + 0x2Cu;  // 00613360 lea ecx, [esp+0x2C]
        CallAt(c, 0x0011EB50, 0x00613369);  // 00613364 call 0x0011EB50
        c.ecx = R32(0x921F04u);  // 00613369 mov ecx, [0x00921F04]
        c.eax = R32(c.ecx + 0x880u);  // 0061336F mov eax, [ecx+0x880]
        Push(c, c.ebp);  // 00613375 push ebp
        c.edx = c.esp + 0x2Cu;  // 00613376 lea edx, [esp+0x2C]
        Push(c, c.edx);  // 0061337A push edx
        Push(c, c.eax);  // 0061337B push eax
        W32(c.esp + 0x28u, 0x5u);  // 0061337C mov dword ptr [esp+0x28], 0x05
        CallAt(c, R32(0x922548u), 0x0061338A);  // 00613384 call [0x00922548]
        c.esp = c.esp + 0xCu;  // 0061338A add esp, 0x0C
        c.ecx = c.esp + 0x28u;  // 0061338D lea ecx, [esp+0x28]
        W32(c.esp + 0x1Cu, c.esi);  // 00613391 mov [esp+0x1C], esi
        CallAt(c, 0x0011D640, 0x0061339A);  // 00613395 call 0x0011D640
        Push(c, 0x80F0FCu);  // 0061339A push 0x80F0FC
        c.ecx = c.esp + 0x2Cu;  // 0061339F lea ecx, [esp+0x2C]
        CallAt(c, 0x0011EB50, 0x006133A8);  // 006133A3 call 0x0011EB50
        c.eax = R32(0x921F04u);  // 006133A8 mov eax, [0x00921F04]
        c.eax = R32(c.eax + 0x854u);  // 006133AD mov eax, [eax+0x854]
        Push(c, c.ebp);  // 006133B3 push ebp
        c.ecx = c.esp + 0x2Cu;  // 006133B4 lea ecx, [esp+0x2C]
        Push(c, c.ecx);  // 006133B8 push ecx
        Push(c, c.eax);  // 006133B9 push eax
        W32(c.esp + 0x28u, 0x6u);  // 006133BA mov dword ptr [esp+0x28], 0x06
        CallAt(c, R32(0x922548u), 0x006133C8);  // 006133C2 call [0x00922548]
        c.esp = c.esp + 0xCu;  // 006133C8 add esp, 0x0C
        c.ecx = c.esp + 0x28u;  // 006133CB lea ecx, [esp+0x28]
        W32(c.esp + 0x1Cu, c.esi);  // 006133CF mov [esp+0x1C], esi
        CallAt(c, 0x0011D640, 0x006133D8);  // 006133D3 call 0x0011D640
        Push(c, 0x80F0ECu);  // 006133D8 push 0x80F0EC
        c.ecx = c.esp + 0x2Cu;  // 006133DD lea ecx, [esp+0x2C]
        CallAt(c, 0x0011EB50, 0x006133E6);  // 006133E1 call 0x0011EB50
        c.edx = R32(0x921F04u);  // 006133E6 mov edx, [0x00921F04]
        c.eax = R32(c.edx + 0x960u);  // 006133EC mov eax, [edx+0x960]
        Push(c, c.ebp);  // 006133F2 push ebp
        c.ecx = c.esp + 0x2Cu;  // 006133F3 lea ecx, [esp+0x2C]
        Push(c, c.ecx);  // 006133F7 push ecx
        Push(c, c.eax);  // 006133F8 push eax
        W32(c.esp + 0x28u, 0x7u);  // 006133F9 mov dword ptr [esp+0x28], 0x07
        CallAt(c, R32(0x922548u), 0x00613407);  // 00613401 call [0x00922548]
        c.esp = c.esp + 0xCu;  // 00613407 add esp, 0x0C
        c.ecx = c.esp + 0x28u;  // 0061340A lea ecx, [esp+0x28]
        W32(c.esp + 0x1Cu, c.esi);  // 0061340E mov [esp+0x1C], esi
        CallAt(c, 0x0011D640, 0x00613417);  // 00613412 call 0x0011D640
    }
    c.edx = R32(0x921F04u);  // 00613417 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x8B8u);  // 0061341D mov eax, [edx+0x8B8]
    Push(c, c.eax);  // 00613423 push eax
    CallAt(c, R32(0x922214u), 0x0061342A);  // 00613424 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0061342A add esp, 0x04
    if (c.eax == 0) goto loc_006134AD;  // 0061342F jz 0x006134AD
    c.ecx = R32(0x921F04u);  // 00613431 mov ecx, [0x00921F04]
    c.eax = R32(c.ecx + 0x8B8u);  // 00613437 mov eax, [ecx+0x8B8]
    Push(c, c.eax);  // 0061343D push eax
    CallAt(c, R32(0x922210u), 0x00613444);  // 0061343E call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00613444 add esp, 0x04
    if (c.eax == 0) goto loc_006134AD;  // 00613449 jz 0x006134AD
    Push(c, 0x7FA40Cu);  // 0061344B push 0x7FA40C
    c.ecx = c.esp + 0x2Cu;  // 00613450 lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x00613459);  // 00613454 call 0x0011EB50
    c.edi = R32(0x921F04u);  // 00613459 mov edi, [0x00921F04]
    Push(c, c.ecx);  // 0061345F push ecx
    c.edx = c.esp + 0x2Cu;  // 00613460 lea edx, [esp+0x2C]
    c.ecx = c.esp;  // 00613464 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 00613466 mov [esp+0x14], esp
    Push(c, c.edx);  // 0061346A push edx
    W32(c.esp + 0x24u, 0x8u);  // 0061346B mov dword ptr [esp+0x24], 0x08
    c.edi = c.edi + 0x8B8u;  // 00613473 add edi, 0x8B8
    CallAt(c, 0x0011D5E0, 0x0061347E);  // 00613479 call 0x0011D5E0
    c.eax = R32(c.edi);  // 0061347E mov eax, [edi]
    Push(c, c.eax);  // 00613480 push eax
    CallAt(c, R32(0x922C44u), 0x00613487);  // 00613481 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 00613487 add esp, 0x08
    c.ecx = c.esp + 0x28u;  // 0061348A lea ecx, [esp+0x28]
    W32(c.esp + 0x1Cu, c.esi);  // 0061348E mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x00613497);  // 00613492 call 0x0011D640
    c.ecx = R32(0x921F04u);  // 00613497 mov ecx, [0x00921F04]
    c.edx = R32(c.ecx + 0x8B8u);  // 0061349D mov edx, [ecx+0x8B8]
    Push(c, c.edx);  // 006134A3 push edx
    CallAt(c, R32(0x922A40u), 0x006134AA);  // 006134A4 call [0x00922A40]
    c.esp = c.esp + 0x4u;  // 006134AA add esp, 0x04
loc_006134AD:
    c.eax = R32(0x921F18u);  // 006134AD mov eax, [0x00921F18]
    Push(c, 0x0u);  // 006134B2 push 0x00
    Push(c, c.eax);  // 006134B4 push eax
    CallAt(c, R32(0x92282Cu), 0x006134BB);  // 006134B5 call [0x0092282C]
    c.ecx = R32(0x921F18u);  // 006134BB mov ecx, [0x00921F18]
    Push(c, 0x0u);  // 006134C1 push 0x00
    Push(c, c.ecx);  // 006134C3 push ecx
    goto loc_006137D5;  // 006134C4 jmp 0x006137D5
loc_006134C9:
    if (c.eax != 0) goto loc_006137DE;  // 006134CB jnz 0x006137DE
    Push(c, 0x7F96D8u);  // 006134D1 push 0x7F96D8
    c.ecx = c.esp + 0x2Cu;  // 006134D6 lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x006134DF);  // 006134DA call 0x0011EB50
    c.edi = R32(0x921F04u);  // 006134DF mov edi, [0x00921F04]
    Push(c, c.ecx);  // 006134E5 push ecx
    c.edx = c.esp + 0x2Cu;  // 006134E6 lea edx, [esp+0x2C]
    c.ecx = c.esp;  // 006134EA mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 006134EC mov [esp+0x14], esp
    Push(c, c.edx);  // 006134F0 push edx
    W32(c.esp + 0x24u, 0x9u);  // 006134F1 mov dword ptr [esp+0x24], 0x09
    c.edi = c.edi + 0x880u;  // 006134F9 add edi, 0x880
    CallAt(c, 0x0011D5E0, 0x00613504);  // 006134FF call 0x0011D5E0
    c.eax = R32(c.edi);  // 00613504 mov eax, [edi]
    Push(c, c.eax);  // 00613506 push eax
    CallAt(c, R32(0x922C44u), 0x0061350D);  // 00613507 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0061350D add esp, 0x08
    c.ecx = c.esp + 0x28u;  // 00613510 lea ecx, [esp+0x28]
    W32(c.esp + 0x1Cu, c.esi);  // 00613514 mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x0061351D);  // 00613518 call 0x0011D640
    Push(c, 0x7F602Cu);  // 0061351D push 0x7F602C
    c.ecx = c.esp + 0x2Cu;  // 00613522 lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x0061352B);  // 00613526 call 0x0011EB50
    c.edi = R32(0x921F04u);  // 0061352B mov edi, [0x00921F04]
    Push(c, c.ecx);  // 00613531 push ecx
    c.edx = c.esp + 0x2Cu;  // 00613532 lea edx, [esp+0x2C]
    c.ecx = c.esp;  // 00613536 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 00613538 mov [esp+0x14], esp
    Push(c, c.edx);  // 0061353C push edx
    W32(c.esp + 0x24u, 0xAu);  // 0061353D mov dword ptr [esp+0x24], 0x0A
    c.edi = c.edi + 0x854u;  // 00613545 add edi, 0x854
    CallAt(c, 0x0011D5E0, 0x00613550);  // 0061354B call 0x0011D5E0
    c.eax = R32(c.edi);  // 00613550 mov eax, [edi]
    Push(c, c.eax);  // 00613552 push eax
    CallAt(c, R32(0x922C44u), 0x00613559);  // 00613553 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 00613559 add esp, 0x08
    c.ecx = c.esp + 0x28u;  // 0061355C lea ecx, [esp+0x28]
    W32(c.esp + 0x1Cu, c.esi);  // 00613560 mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x00613569);  // 00613564 call 0x0011D640
    Push(c, 0x7F96C0u);  // 00613569 push 0x7F96C0
    c.ecx = c.esp + 0x2Cu;  // 0061356E lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x00613577);  // 00613572 call 0x0011EB50
    c.edi = R32(0x921F04u);  // 00613577 mov edi, [0x00921F04]
    Push(c, c.ecx);  // 0061357D push ecx
    c.edx = c.esp + 0x2Cu;  // 0061357E lea edx, [esp+0x2C]
    c.ecx = c.esp;  // 00613582 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 00613584 mov [esp+0x14], esp
    Push(c, c.edx);  // 00613588 push edx
    W32(c.esp + 0x24u, 0xBu);  // 00613589 mov dword ptr [esp+0x24], 0x0B
    c.edi = c.edi + 0x960u;  // 00613591 add edi, 0x960
    CallAt(c, 0x0011D5E0, 0x0061359C);  // 00613597 call 0x0011D5E0
    c.eax = R32(c.edi);  // 0061359C mov eax, [edi]
    Push(c, c.eax);  // 0061359E push eax
    CallAt(c, R32(0x922C44u), 0x006135A5);  // 0061359F call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 006135A5 add esp, 0x08
    c.ecx = c.esp + 0x28u;  // 006135A8 lea ecx, [esp+0x28]
    W32(c.esp + 0x1Cu, c.esi);  // 006135AC mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x006135B5);  // 006135B0 call 0x0011D640
    c.ecx = R32(0x921F04u);  // 006135B5 mov ecx, [0x00921F04]
    c.eax = R32(c.ecx + 0x880u);  // 006135BB mov eax, [ecx+0x880]
    Push(c, c.eax);  // 006135C1 push eax
    CallAt(c, R32(0x922A44u), 0x006135C8);  // 006135C2 call [0x00922A44]
    c.edx = R32(0x921F04u);  // 006135C8 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x854u);  // 006135CE mov eax, [edx+0x854]
    Push(c, c.eax);  // 006135D4 push eax
    CallAt(c, R32(0x922A44u), 0x006135DB);  // 006135D5 call [0x00922A44]
    c.eax = R32(0x921F04u);  // 006135DB mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x960u);  // 006135E0 mov eax, [eax+0x960]
    Push(c, c.eax);  // 006135E6 push eax
    CallAt(c, R32(0x922A44u), 0x006135ED);  // 006135E7 call [0x00922A44]
    c.esp = c.esp + 0xCu;  // 006135ED add esp, 0x0C
    if ((c.ebx & 0xFF) != 0) {  // 006135F2 jz 0x006136F1
        Push(c, 0x80F0D4u);  // 006135F8 push 0x80F0D4
        c.ecx = c.esp + 0x2Cu;  // 006135FD lea ecx, [esp+0x2C]
        CallAt(c, 0x0011EB50, 0x00613606);  // 00613601 call 0x0011EB50
        c.ecx = c.esp + 0x28u;  // 00613606 lea ecx, [esp+0x28]
        Push(c, c.ecx);  // 0061360A push ecx
        W32(c.esp + 0x20u, 0xCu);  // 0061360B mov dword ptr [esp+0x20], 0x0C
        CallAt(c, R32(0x922494u), 0x00613619);  // 00613613 call [0x00922494]
        c.esp = c.esp + 0x4u;  // 00613619 add esp, 0x04
        c.ecx = c.esp + 0x28u;  // 0061361C lea ecx, [esp+0x28]
        c.edi = c.eax;  // 00613620 mov edi, eax
        W32(c.esp + 0x1Cu, c.esi);  // 00613622 mov [esp+0x1C], esi
        CallAt(c, 0x0011D640, 0x0061362B);  // 00613626 call 0x0011D640
        Push(c, c.edi);  // 0061362B push edi
        CallAt(c, 0x0011E780, 0x00613631);  // 0061362C call 0x0011E780
        c.esp = c.esp + 0x4u;  // 00613631 add esp, 0x04
        Push(c, 0x80F0C8u);  // 00613634 push 0x80F0C8
        c.ecx = c.esp + 0x2Cu;  // 00613639 lea ecx, [esp+0x2C]
        CallAt(c, 0x0011EB50, 0x00613642);  // 0061363D call 0x0011EB50
        c.edx = R32(0x921F04u);  // 00613642 mov edx, [0x00921F04]
        c.eax = R32(c.edx + 0x880u);  // 00613648 mov eax, [edx+0x880]
        Push(c, c.edi);  // 0061364E push edi
        c.ecx = c.esp + 0x2Cu;  // 0061364F lea ecx, [esp+0x2C]
        Push(c, c.ecx);  // 00613653 push ecx
        Push(c, c.eax);  // 00613654 push eax
        W32(c.esp + 0x28u, 0xDu);  // 00613655 mov dword ptr [esp+0x28], 0x0D
        CallAt(c, R32(0x922548u), 0x00613663);  // 0061365D call [0x00922548]
        c.esp = c.esp + 0xCu;  // 00613663 add esp, 0x0C
        c.ecx = c.esp + 0x28u;  // 00613666 lea ecx, [esp+0x28]
        W32(c.esp + 0x1Cu, c.esi);  // 0061366A mov [esp+0x1C], esi
        CallAt(c, 0x0011D640, 0x00613673);  // 0061366E call 0x0011D640
        Push(c, 0x80F0BCu);  // 00613673 push 0x80F0BC
        c.ecx = c.esp + 0x2Cu;  // 00613678 lea ecx, [esp+0x2C]
        CallAt(c, 0x0011EB50, 0x00613681);  // 0061367C call 0x0011EB50
        c.edx = R32(0x921F04u);  // 00613681 mov edx, [0x00921F04]
        c.eax = R32(c.edx + 0x854u);  // 00613687 mov eax, [edx+0x854]
        Push(c, c.edi);  // 0061368D push edi
        c.ecx = c.esp + 0x2Cu;  // 0061368E lea ecx, [esp+0x2C]
        Push(c, c.ecx);  // 00613692 push ecx
        Push(c, c.eax);  // 00613693 push eax
        W32(c.esp + 0x28u, 0xEu);  // 00613694 mov dword ptr [esp+0x28], 0x0E
        CallAt(c, R32(0x922548u), 0x006136A2);  // 0061369C call [0x00922548]
        c.esp = c.esp + 0xCu;  // 006136A2 add esp, 0x0C
        c.ecx = c.esp + 0x28u;  // 006136A5 lea ecx, [esp+0x28]
        W32(c.esp + 0x1Cu, c.esi);  // 006136A9 mov [esp+0x1C], esi
        CallAt(c, 0x0011D640, 0x006136B2);  // 006136AD call 0x0011D640
        Push(c, 0x80F0B0u);  // 006136B2 push 0x80F0B0
        c.ecx = c.esp + 0x2Cu;  // 006136B7 lea ecx, [esp+0x2C]
        CallAt(c, 0x0011EB50, 0x006136C0);  // 006136BB call 0x0011EB50
        c.edx = R32(0x921F04u);  // 006136C0 mov edx, [0x00921F04]
        c.eax = R32(c.edx + 0x960u);  // 006136C6 mov eax, [edx+0x960]
        Push(c, c.edi);  // 006136CC push edi
        c.ecx = c.esp + 0x2Cu;  // 006136CD lea ecx, [esp+0x2C]
        Push(c, c.ecx);  // 006136D1 push ecx
        Push(c, c.eax);  // 006136D2 push eax
        W32(c.esp + 0x28u, 0xFu);  // 006136D3 mov dword ptr [esp+0x28], 0x0F
        CallAt(c, R32(0x922548u), 0x006136E1);  // 006136DB call [0x00922548]
        c.esp = c.esp + 0xCu;  // 006136E1 add esp, 0x0C
        c.ecx = c.esp + 0x28u;  // 006136E4 lea ecx, [esp+0x28]
        W32(c.esp + 0x1Cu, c.esi);  // 006136E8 mov [esp+0x1C], esi
        CallAt(c, 0x0011D640, 0x006136F1);  // 006136EC call 0x0011D640
    }
    c.edx = R32(0x921F04u);  // 006136F1 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x8B8u);  // 006136F7 mov eax, [edx+0x8B8]
    Push(c, c.eax);  // 006136FD push eax
    CallAt(c, R32(0x922214u), 0x00613704);  // 006136FE call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00613704 add esp, 0x04
    if (c.eax == 0) goto loc_00613773;  // 00613709 jz 0x00613773
    c.ecx = R32(0x921F04u);  // 0061370B mov ecx, [0x00921F04]
    c.eax = R32(c.ecx + 0x8B8u);  // 00613711 mov eax, [ecx+0x8B8]
    Push(c, c.eax);  // 00613717 push eax
    CallAt(c, R32(0x922210u), 0x0061371E);  // 00613718 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 0061371E add esp, 0x04
    if (c.eax == 0) goto loc_00613773;  // 00613723 jz 0x00613773
    Push(c, 0x80C900u);  // 00613725 push 0x80C900
    c.ecx = c.esp + 0x2Cu;  // 0061372A lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x00613733);  // 0061372E call 0x0011EB50
    c.ecx = R32(0x921F04u);  // 00613733 mov ecx, [0x00921F04]
    c.edx = c.esp + 0x28u;  // 00613739 lea edx, [esp+0x28]
    Push(c, c.edx);  // 0061373D push edx
    c.ecx = c.ecx + 0x8B8u;  // 0061373E add ecx, 0x8B8
    W32(c.esp + 0x20u, 0x10u);  // 00613744 mov dword ptr [esp+0x20], 0x10
    CallAt(c, 0x0011A140, 0x00613751);  // 0061374C call 0x0011A140
    c.ecx = c.esp + 0x28u;  // 00613751 lea ecx, [esp+0x28]
    W32(c.esp + 0x1Cu, c.esi);  // 00613755 mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x0061375E);  // 00613759 call 0x0011D640
    c.eax = R32(0x921F04u);  // 0061375E mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x8B8u);  // 00613763 mov eax, [eax+0x8B8]
    Push(c, c.eax);  // 00613769 push eax
    CallAt(c, R32(0x922A44u), 0x00613770);  // 0061376A call [0x00922A44]
    c.esp = c.esp + 0x4u;  // 00613770 add esp, 0x04
loc_00613773:
    if ((c.ebx & 0xFF) != 0) {  // 00613775 jz 0x006137BE
        Push(c, 0x0u);  // 00613777 push 0x00
        CallAt(c, 0x0011E540, 0x0061377E);  // 00613779 call 0x0011E540
        c.esp = c.esp + 0x4u;  // 0061377E add esp, 0x04
        Push(c, 0x80F120u);  // 00613781 push 0x80F120
        c.ecx = c.esp + 0x28u;  // 00613786 lea ecx, [esp+0x28]
        CallAt(c, 0x0011EB50, 0x0061378F);  // 0061378A call 0x0011EB50
        c.ecx = c.esp + 0x24u;  // 0061378F lea ecx, [esp+0x24]
        Push(c, c.ecx);  // 00613793 push ecx
        W32(c.esp + 0x20u, 0x11u);  // 00613794 mov dword ptr [esp+0x20], 0x11
        CallAt(c, R32(0x922494u), 0x006137A2);  // 0061379C call [0x00922494]
        Push(c, 0xBF800000u);  // 006137A2 push 0xBF800000
        Push(c, c.eax);  // 006137A7 push eax
        CallAt(c, R32(0x9224A4u), 0x006137AE);  // 006137A8 call [0x009224A4]
        c.esp = c.esp + 0xCu;  // 006137AE add esp, 0x0C
        c.ecx = c.esp + 0x24u;  // 006137B1 lea ecx, [esp+0x24]
        W32(c.esp + 0x1Cu, c.esi);  // 006137B5 mov [esp+0x1C], esi
        CallAt(c, 0x0011D640, 0x006137BE);  // 006137B9 call 0x0011D640
    }
    c.edx = R32(0x921F18u);  // 006137BE mov edx, [0x00921F18]
    Push(c, 0x1u);  // 006137C4 push 0x01
    Push(c, c.edx);  // 006137C6 push edx
    CallAt(c, R32(0x92282Cu), 0x006137CD);  // 006137C7 call [0x0092282C]
    c.eax = R32(0x921F18u);  // 006137CD mov eax, [0x00921F18]
    Push(c, 0x1u);  // 006137D2 push 0x01
    Push(c, c.eax);  // 006137D4 push eax
loc_006137D5:
    CallAt(c, R32(0x922830u), 0x006137DB);  // 006137D5 call [0x00922830]
    c.esp = c.esp + 0x10u;  // 006137DB add esp, 0x10
loc_006137DE:
    c.ecx = R32(c.esp + 0x14u);  // 006137DE mov ecx, [esp+0x14]
    c.edi = Pop(c);  // 006137E2 pop edi
    c.esi = Pop(c);  // 006137E3 pop esi
    c.ebp = Pop(c);  // 006137E4 pop ebp
    W32(c.fs_base, c.ecx);  // 006137E5 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006137EC pop ebx
    c.esp = c.esp + 0x10u;  // 006137ED add esp, 0x10
    return Ret(c);  // 006137F0 ret
}

// BroLvl_piano_lupo_Ev5MedicMoveUp_WaitNotify_613E30 (00613E30): the texts medic moveup 1, targetname, ev5_medic_node1, medic moveup 2, ev5_medic_node2, medic moveup 3, ev5_medic_node3, medic moveup 4, ev5_medic_node4, medic moveup 5, ev5_medic_node5, medic moveup 6, ev5_medic_node6, medic moveup 7, ev5_medic_node7; calls ScrWait_NotifyName, ScriptString_FromText, ScriptString_Release; the script interface's 0x922928, 0x92216C, 0x922DF4, 0x922D14, 0x9221CC, 0x922688; an SEH frame
void BroLvl_piano_lupo_Ev5MedicMoveUp_WaitNotify_613E30(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00613E30 push 0xFFFFFFFF
    Push(c, 0x35416Eu);  // 00613E32 push 0x35416E
    c.eax = R32(c.fs_base);  // 00613E37 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00613E3D push eax
    W32(c.fs_base, c.esp);  // 00613E3E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 00613E45 sub esp, 0x14
    c.eax = R32(0x922EC0u);  // 00613E48 mov eax, [0x00922EC0]
    LoadSS(c, 0, R32(0x922EACu));  // 00613E4D movss xmm0, dword ptr [0x00922EAC]
    Push(c, c.ebx);  // 00613E55 push ebx
    Push(c, c.ebp);  // 00613E56 push ebp
    Push(c, c.esi);  // 00613E57 push esi
    Push(c, c.edi);  // 00613E58 push edi
    Push(c, 0x1Cu);  // 00613E59 push 0x1C
    c.esi = c.eax;  // 00613E5B mov esi, eax
    c.edi = c.eax;  // 00613E5D mov edi, eax
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00613E5F movss [esp+0x18], xmm0
    c.ebp = c.eax;  // 00613E65 mov ebp, eax
    CallAt(c, R32(0x922928u), 0x00613E6D);  // 00613E67 call [0x00922928]
    c.ebx = R32(c.esp + 0x38u);  // 00613E6D mov ebx, [esp+0x38]
    c.esp = c.esp + 0x4u;  // 00613E71 add esp, 0x04
    if (c.eax != 0) {  // 00613E76 jz 0x00613E9A
        c.ecx = R32(c.esp + 0x14u);  // 00613E78 mov ecx, [esp+0x14]
        W32(c.eax, 0x7F49F8u);  // 00613E7C mov dword ptr [eax], 0x7F49F8
        W32(c.eax + 0x4u, 0x19BBF0u);  // 00613E82 mov dword ptr [eax+0x04], 0x19BBF0
        W32(c.eax + 0x8u, c.ebx);  // 00613E89 mov [eax+0x08], ebx
        W32(c.eax + 0xCu, c.ebp);  // 00613E8C mov [eax+0x0C], ebp
        W32(c.eax + 0x10u, c.ecx);  // 00613E8F mov [eax+0x10], ecx
        W32(c.eax + 0x14u, c.edi);  // 00613E92 mov [eax+0x14], edi
        W32(c.eax + 0x18u, c.esi);  // 00613E95 mov [eax+0x18], esi
        goto loc_00613E9C;  // 00613E98 jmp 0x00613E9C
    }
    c.eax = 0u;  // 00613E9A xor eax, eax
loc_00613E9C:
    Push(c, 0x0u);  // 00613E9C push 0x00
    Push(c, c.eax);  // 00613E9E push eax
    Push(c, c.ebx);  // 00613E9F push ebx
    Push(c, 0x0u);  // 00613EA0 push 0x00
    Push(c, 0x0u);  // 00613EA2 push 0x00
    Push(c, 0x0u);  // 00613EA4 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00613EAC);  // 00613EA6 call [0x0092216C]
    Push(c, 0x41000000u);  // 00613EAC push 0x41000000
    Push(c, c.ebx);  // 00613EB1 push ebx
    CallAt(c, R32(0x922DF4u), 0x00613EB8);  // 00613EB2 call [0x00922DF4]
    Push(c, 0x1u);  // 00613EB8 push 0x01
    Push(c, c.ebx);  // 00613EBA push ebx
    CallAt(c, R32(0x922D14u), 0x00613EC1);  // 00613EBB call [0x00922D14]
    c.ecx = R32(0x921F04u);  // 00613EC1 mov ecx, [0x00921F04]
    c.edi = 0u;  // 00613EC7 xor edi, edi
    c.esp = c.esp + 0x28u;  // 00613EC9 add esp, 0x28
    if (c.ecx != c.edi) {  // 00613ECE jz 0x00613ED5
        c.ecx = c.ecx + 0x4u;  // 00613ED0 add ecx, 0x04
        goto loc_00613ED7;  // 00613ED3 jmp 0x00613ED7
    }
    c.ecx = 0u;  // 00613ED5 xor ecx, ecx
loc_00613ED7:
    c.edx = R32(c.ecx);  // 00613ED7 mov edx, [ecx]
    Push(c, 0x80F284u);  // 00613ED9 push 0x80F284
    Push(c, c.ecx);  // 00613EDE push ecx
    c.eax = c.esp;  // 00613EDF mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 00613EE1 mov [esp+0x3C], esp
    W32(c.eax, c.edx);  // 00613EE5 mov [eax], edx
    CallAt(c, 0x0011E750, 0x00613EEC);  // 00613EE7 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 00613EEC add esp, 0x08
    Push(c, 0x82DDA8u);  // 00613EEF push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 00613EF4 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00613EFD);  // 00613EF8 call 0x0011EB50
    Push(c, 0x80F274u);  // 00613EFD push 0x80F274
    c.ecx = c.esp + 0x14u;  // 00613F02 lea ecx, [esp+0x14]
    W32(c.esp + 0x30u, c.edi);  // 00613F06 mov [esp+0x30], edi
    CallAt(c, 0x0011EB50, 0x00613F0F);  // 00613F0A call 0x0011EB50
    Push(c, c.edi);  // 00613F0F push edi
    Push(c, c.edi);  // 00613F10 push edi
    c.eax = c.esp + 0x1Cu;  // 00613F11 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00613F15 push eax
    c.ecx = c.esp + 0x1Cu;  // 00613F16 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00613F1A push ecx
    W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 00613F1B mov byte ptr [esp+0x3C], 0x01
    CallAt(c, R32(0x9221CCu), 0x00613F26);  // 00613F20 call [0x009221CC]
    c.esi = c.esi | 0xFFFFFFFFu;  // 00613F26 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 00613F29 add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x34u, c.eax);  // 00613F2E mov [esp+0x34], eax
    if (ua == ub) {  // 00613F32 jnz 0x00613F38
        W32(c.esp + 0x34u, c.edi);  // 00613F34 mov [esp+0x34], edi
    }
    c.edx = c.esp + 0x34u;  // 00613F38 lea edx, [esp+0x34]
    Push(c, c.edx);  // 00613F3C push edx
    Push(c, c.ebx);  // 00613F3D push ebx
    CallAt(c, R32(0x922688u), 0x00613F44);  // 00613F3E call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00613F44 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00613F47 lea ecx, [esp+0x10]
    W8(c.esp + 0x2Cu, uint8_t(0x0u));  // 00613F4B mov byte ptr [esp+0x2C], 0x00
    CallAt(c, 0x0011D640, 0x00613F55);  // 00613F50 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00613F55 lea ecx, [esp+0x14]
    W32(c.esp + 0x2Cu, c.esi);  // 00613F59 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x00613F62);  // 00613F5D call 0x0011D640
    c.ecx = R32(0x921F04u);  // 00613F62 mov ecx, [0x00921F04]
    if (c.ecx != c.edi) {  // 00613F6A jz 0x00613F71
        c.ecx = c.ecx + 0x4u;  // 00613F6C add ecx, 0x04
        goto loc_00613F73;  // 00613F6F jmp 0x00613F73
    }
    c.ecx = 0u;  // 00613F71 xor ecx, ecx
loc_00613F73:
    Push(c, 0x80F264u);  // 00613F73 push 0x80F264
    Push(c, c.ecx);  // 00613F78 push ecx
    c.ecx = R32(c.ecx);  // 00613F79 mov ecx, [ecx]
    c.eax = c.esp;  // 00613F7B mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 00613F7D mov [esp+0x3C], esp
    W32(c.eax, c.ecx);  // 00613F81 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x00613F88);  // 00613F83 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 00613F88 add esp, 0x08
    Push(c, 0x82DDA8u);  // 00613F8B push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 00613F90 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00613F99);  // 00613F94 call 0x0011EB50
    Push(c, 0x80F254u);  // 00613F99 push 0x80F254
    c.ecx = c.esp + 0x18u;  // 00613F9E lea ecx, [esp+0x18]
    W32(c.esp + 0x30u, 0x2u);  // 00613FA2 mov dword ptr [esp+0x30], 0x02
    CallAt(c, 0x0011EB50, 0x00613FAF);  // 00613FAA call 0x0011EB50
    Push(c, c.edi);  // 00613FAF push edi
    Push(c, c.edi);  // 00613FB0 push edi
    c.edx = c.esp + 0x18u;  // 00613FB1 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00613FB5 push edx
    c.eax = c.esp + 0x20u;  // 00613FB6 lea eax, [esp+0x20]
    Push(c, c.eax);  // 00613FBA push eax
    W8(c.esp + 0x3Cu, uint8_t(0x3u));  // 00613FBB mov byte ptr [esp+0x3C], 0x03
    CallAt(c, R32(0x9221CCu), 0x00613FC6);  // 00613FC0 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00613FC6 add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x34u, c.eax);  // 00613FCB mov [esp+0x34], eax
    if (ua == ub) {  // 00613FCF jnz 0x00613FD5
        W32(c.esp + 0x34u, c.edi);  // 00613FD1 mov [esp+0x34], edi
    }
    c.ecx = c.esp + 0x34u;  // 00613FD5 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 00613FD9 push ecx
    Push(c, c.ebx);  // 00613FDA push ebx
    CallAt(c, R32(0x922688u), 0x00613FE1);  // 00613FDB call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00613FE1 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 00613FE4 lea ecx, [esp+0x14]
    W8(c.esp + 0x2Cu, uint8_t(0x2u));  // 00613FE8 mov byte ptr [esp+0x2C], 0x02
    CallAt(c, 0x0011D640, 0x00613FF2);  // 00613FED call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00613FF2 lea ecx, [esp+0x10]
    W32(c.esp + 0x2Cu, c.esi);  // 00613FF6 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x00613FFF);  // 00613FFA call 0x0011D640
    c.ecx = R32(0x921F04u);  // 00613FFF mov ecx, [0x00921F04]
    if (c.ecx != c.edi) {  // 00614007 jz 0x0061400E
        c.ecx = c.ecx + 0x4u;  // 00614009 add ecx, 0x04
        goto loc_00614010;  // 0061400C jmp 0x00614010
    }
    c.ecx = 0u;  // 0061400E xor ecx, ecx
loc_00614010:
    c.edx = R32(c.ecx);  // 00614010 mov edx, [ecx]
    Push(c, 0x80F244u);  // 00614012 push 0x80F244
    Push(c, c.ecx);  // 00614017 push ecx
    c.eax = c.esp;  // 00614018 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 0061401A mov [esp+0x3C], esp
    W32(c.eax, c.edx);  // 0061401E mov [eax], edx
    CallAt(c, 0x0011E750, 0x00614025);  // 00614020 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 00614025 add esp, 0x08
    Push(c, 0x82DDA8u);  // 00614028 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0061402D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00614036);  // 00614031 call 0x0011EB50
    Push(c, 0x80F234u);  // 00614036 push 0x80F234
    c.ecx = c.esp + 0x18u;  // 0061403B lea ecx, [esp+0x18]
    W32(c.esp + 0x30u, 0x4u);  // 0061403F mov dword ptr [esp+0x30], 0x04
    CallAt(c, 0x0011EB50, 0x0061404C);  // 00614047 call 0x0011EB50
    Push(c, c.edi);  // 0061404C push edi
    Push(c, c.edi);  // 0061404D push edi
    c.eax = c.esp + 0x18u;  // 0061404E lea eax, [esp+0x18]
    Push(c, c.eax);  // 00614052 push eax
    c.ecx = c.esp + 0x20u;  // 00614053 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00614057 push ecx
    W8(c.esp + 0x3Cu, uint8_t(0x5u));  // 00614058 mov byte ptr [esp+0x3C], 0x05
    CallAt(c, R32(0x9221CCu), 0x00614063);  // 0061405D call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00614063 add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x34u, c.eax);  // 00614068 mov [esp+0x34], eax
    if (ua == ub) {  // 0061406C jnz 0x00614072
        W32(c.esp + 0x34u, c.edi);  // 0061406E mov [esp+0x34], edi
    }
    c.edx = c.esp + 0x34u;  // 00614072 lea edx, [esp+0x34]
    Push(c, c.edx);  // 00614076 push edx
    Push(c, c.ebx);  // 00614077 push ebx
    CallAt(c, R32(0x922688u), 0x0061407E);  // 00614078 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0061407E add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 00614081 lea ecx, [esp+0x14]
    W8(c.esp + 0x2Cu, uint8_t(0x4u));  // 00614085 mov byte ptr [esp+0x2C], 0x04
    CallAt(c, 0x0011D640, 0x0061408F);  // 0061408A call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0061408F lea ecx, [esp+0x10]
    W32(c.esp + 0x2Cu, c.esi);  // 00614093 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x0061409C);  // 00614097 call 0x0011D640
    c.ecx = R32(0x921F04u);  // 0061409C mov ecx, [0x00921F04]
    if (c.ecx != c.edi) {  // 006140A4 jz 0x006140AB
        c.ecx = c.ecx + 0x4u;  // 006140A6 add ecx, 0x04
        goto loc_006140AD;  // 006140A9 jmp 0x006140AD
    }
    c.ecx = 0u;  // 006140AB xor ecx, ecx
loc_006140AD:
    Push(c, 0x80F224u);  // 006140AD push 0x80F224
    Push(c, c.ecx);  // 006140B2 push ecx
    c.ecx = R32(c.ecx);  // 006140B3 mov ecx, [ecx]
    c.eax = c.esp;  // 006140B5 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 006140B7 mov [esp+0x3C], esp
    W32(c.eax, c.ecx);  // 006140BB mov [eax], ecx
    CallAt(c, 0x0011E750, 0x006140C2);  // 006140BD call 0x0011E750
    c.esp = c.esp + 0x8u;  // 006140C2 add esp, 0x08
    Push(c, 0x82DDA8u);  // 006140C5 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 006140CA lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006140D3);  // 006140CE call 0x0011EB50
    Push(c, 0x80F214u);  // 006140D3 push 0x80F214
    c.ecx = c.esp + 0x18u;  // 006140D8 lea ecx, [esp+0x18]
    W32(c.esp + 0x30u, 0x6u);  // 006140DC mov dword ptr [esp+0x30], 0x06
    CallAt(c, 0x0011EB50, 0x006140E9);  // 006140E4 call 0x0011EB50
    Push(c, c.edi);  // 006140E9 push edi
    Push(c, c.edi);  // 006140EA push edi
    c.edx = c.esp + 0x18u;  // 006140EB lea edx, [esp+0x18]
    Push(c, c.edx);  // 006140EF push edx
    c.eax = c.esp + 0x20u;  // 006140F0 lea eax, [esp+0x20]
    Push(c, c.eax);  // 006140F4 push eax
    W8(c.esp + 0x3Cu, uint8_t(0x7u));  // 006140F5 mov byte ptr [esp+0x3C], 0x07
    CallAt(c, R32(0x9221CCu), 0x00614100);  // 006140FA call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00614100 add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x34u, c.eax);  // 00614105 mov [esp+0x34], eax
    if (ua == ub) {  // 00614109 jnz 0x0061410F
        W32(c.esp + 0x34u, c.edi);  // 0061410B mov [esp+0x34], edi
    }
    c.ecx = c.esp + 0x34u;  // 0061410F lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 00614113 push ecx
    Push(c, c.ebx);  // 00614114 push ebx
    CallAt(c, R32(0x922688u), 0x0061411B);  // 00614115 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0061411B add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0061411E lea ecx, [esp+0x14]
    W8(c.esp + 0x2Cu, uint8_t(0x6u));  // 00614122 mov byte ptr [esp+0x2C], 0x06
    CallAt(c, 0x0011D640, 0x0061412C);  // 00614127 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0061412C lea ecx, [esp+0x10]
    W32(c.esp + 0x2Cu, c.esi);  // 00614130 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x00614139);  // 00614134 call 0x0011D640
    c.ecx = R32(0x921F04u);  // 00614139 mov ecx, [0x00921F04]
    if (c.ecx != c.edi) {  // 00614141 jz 0x00614148
        c.ecx = c.ecx + 0x4u;  // 00614143 add ecx, 0x04
        goto loc_0061414A;  // 00614146 jmp 0x0061414A
    }
    c.ecx = 0u;  // 00614148 xor ecx, ecx
loc_0061414A:
    c.edx = R32(c.ecx);  // 0061414A mov edx, [ecx]
    Push(c, 0x80F204u);  // 0061414C push 0x80F204
    Push(c, c.ecx);  // 00614151 push ecx
    c.eax = c.esp;  // 00614152 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 00614154 mov [esp+0x3C], esp
    W32(c.eax, c.edx);  // 00614158 mov [eax], edx
    CallAt(c, 0x0011E750, 0x0061415F);  // 0061415A call 0x0011E750
    c.esp = c.esp + 0x8u;  // 0061415F add esp, 0x08
    Push(c, 0x82DDA8u);  // 00614162 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 00614167 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00614170);  // 0061416B call 0x0011EB50
    Push(c, 0x80F1F4u);  // 00614170 push 0x80F1F4
    c.ecx = c.esp + 0x18u;  // 00614175 lea ecx, [esp+0x18]
    W32(c.esp + 0x30u, 0x8u);  // 00614179 mov dword ptr [esp+0x30], 0x08
    CallAt(c, 0x0011EB50, 0x00614186);  // 00614181 call 0x0011EB50
    Push(c, c.edi);  // 00614186 push edi
    Push(c, c.edi);  // 00614187 push edi
    c.eax = c.esp + 0x18u;  // 00614188 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0061418C push eax
    c.ecx = c.esp + 0x20u;  // 0061418D lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00614191 push ecx
    W8(c.esp + 0x3Cu, uint8_t(0x9u));  // 00614192 mov byte ptr [esp+0x3C], 0x09
    CallAt(c, R32(0x9221CCu), 0x0061419D);  // 00614197 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0061419D add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x34u, c.eax);  // 006141A2 mov [esp+0x34], eax
    if (ua == ub) {  // 006141A6 jnz 0x006141AC
        W32(c.esp + 0x34u, c.edi);  // 006141A8 mov [esp+0x34], edi
    }
    c.edx = c.esp + 0x34u;  // 006141AC lea edx, [esp+0x34]
    Push(c, c.edx);  // 006141B0 push edx
    Push(c, c.ebx);  // 006141B1 push ebx
    CallAt(c, R32(0x922688u), 0x006141B8);  // 006141B2 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 006141B8 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 006141BB lea ecx, [esp+0x14]
    W8(c.esp + 0x2Cu, uint8_t(0x8u));  // 006141BF mov byte ptr [esp+0x2C], 0x08
    CallAt(c, 0x0011D640, 0x006141C9);  // 006141C4 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 006141C9 lea ecx, [esp+0x10]
    W32(c.esp + 0x2Cu, c.esi);  // 006141CD mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x006141D6);  // 006141D1 call 0x0011D640
    c.ecx = R32(0x921F04u);  // 006141D6 mov ecx, [0x00921F04]
    if (c.ecx != c.edi) {  // 006141DE jz 0x006141E5
        c.ecx = c.ecx + 0x4u;  // 006141E0 add ecx, 0x04
        goto loc_006141E7;  // 006141E3 jmp 0x006141E7
    }
    c.ecx = 0u;  // 006141E5 xor ecx, ecx
loc_006141E7:
    Push(c, 0x80ED54u);  // 006141E7 push 0x80ED54
    Push(c, c.ecx);  // 006141EC push ecx
    c.ecx = R32(c.ecx);  // 006141ED mov ecx, [ecx]
    c.eax = c.esp;  // 006141EF mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 006141F1 mov [esp+0x3C], esp
    W32(c.eax, c.ecx);  // 006141F5 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x006141FC);  // 006141F7 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 006141FC add esp, 0x08
    Push(c, 0x82DDA8u);  // 006141FF push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 00614204 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0061420D);  // 00614208 call 0x0011EB50
    Push(c, 0x80F1E4u);  // 0061420D push 0x80F1E4
    c.ecx = c.esp + 0x18u;  // 00614212 lea ecx, [esp+0x18]
    W32(c.esp + 0x30u, 0xAu);  // 00614216 mov dword ptr [esp+0x30], 0x0A
    CallAt(c, 0x0011EB50, 0x00614223);  // 0061421E call 0x0011EB50
    Push(c, c.edi);  // 00614223 push edi
    Push(c, c.edi);  // 00614224 push edi
    c.edx = c.esp + 0x18u;  // 00614225 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00614229 push edx
    c.eax = c.esp + 0x20u;  // 0061422A lea eax, [esp+0x20]
    Push(c, c.eax);  // 0061422E push eax
    W8(c.esp + 0x3Cu, uint8_t(0xBu));  // 0061422F mov byte ptr [esp+0x3C], 0x0B
    CallAt(c, R32(0x9221CCu), 0x0061423A);  // 00614234 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0061423A add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x34u, c.eax);  // 0061423F mov [esp+0x34], eax
    if (ua == ub) {  // 00614243 jnz 0x00614249
        W32(c.esp + 0x34u, c.edi);  // 00614245 mov [esp+0x34], edi
    }
    c.ecx = c.esp + 0x34u;  // 00614249 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 0061424D push ecx
    Push(c, c.ebx);  // 0061424E push ebx
    CallAt(c, R32(0x922688u), 0x00614255);  // 0061424F call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00614255 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 00614258 lea ecx, [esp+0x14]
    W8(c.esp + 0x2Cu, uint8_t(0xAu));  // 0061425C mov byte ptr [esp+0x2C], 0x0A
    CallAt(c, 0x0011D640, 0x00614266);  // 00614261 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00614266 lea ecx, [esp+0x10]
    W32(c.esp + 0x2Cu, c.esi);  // 0061426A mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x00614273);  // 0061426E call 0x0011D640
    c.ecx = R32(0x921F04u);  // 00614273 mov ecx, [0x00921F04]
    if (c.ecx != c.edi) {  // 0061427B jz 0x00614282
        c.ecx = c.ecx + 0x4u;  // 0061427D add ecx, 0x04
        goto loc_00614284;  // 00614280 jmp 0x00614284
    }
    c.ecx = 0u;  // 00614282 xor ecx, ecx
loc_00614284:
    c.edx = R32(c.ecx);  // 00614284 mov edx, [ecx]
    Push(c, 0x80F1D4u);  // 00614286 push 0x80F1D4
    Push(c, c.ecx);  // 0061428B push ecx
    c.eax = c.esp;  // 0061428C mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 0061428E mov [esp+0x3C], esp
    W32(c.eax, c.edx);  // 00614292 mov [eax], edx
    CallAt(c, 0x0011E750, 0x00614299);  // 00614294 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 00614299 add esp, 0x08
    Push(c, 0x82DDA8u);  // 0061429C push 0x82DDA8
    c.ecx = c.esp + 0x24u;  // 006142A1 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x006142AA);  // 006142A5 call 0x0011EB50
    Push(c, 0x80F1C4u);  // 006142AA push 0x80F1C4
    c.ecx = c.esp + 0x20u;  // 006142AF lea ecx, [esp+0x20]
    W32(c.esp + 0x30u, 0xCu);  // 006142B3 mov dword ptr [esp+0x30], 0x0C
    CallAt(c, 0x0011EB50, 0x006142C0);  // 006142BB call 0x0011EB50
    Push(c, c.edi);  // 006142C0 push edi
    Push(c, c.edi);  // 006142C1 push edi
    c.eax = c.esp + 0x28u;  // 006142C2 lea eax, [esp+0x28]
    Push(c, c.eax);  // 006142C6 push eax
    c.ecx = c.esp + 0x28u;  // 006142C7 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 006142CB push ecx
    W8(c.esp + 0x3Cu, uint8_t(0xDu));  // 006142CC mov byte ptr [esp+0x3C], 0x0D
    CallAt(c, R32(0x9221CCu), 0x006142D7);  // 006142D1 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 006142D7 add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x18u, c.eax);  // 006142DC mov [esp+0x18], eax
    if (ua == ub) {  // 006142E0 jnz 0x006142E6
        W32(c.esp + 0x18u, c.edi);  // 006142E2 mov [esp+0x18], edi
    }
    c.edx = c.esp + 0x18u;  // 006142E6 lea edx, [esp+0x18]
    Push(c, c.edx);  // 006142EA push edx
    Push(c, c.ebx);  // 006142EB push ebx
    CallAt(c, R32(0x922688u), 0x006142F2);  // 006142EC call [0x00922688]
    c.esp = c.esp + 0x8u;  // 006142F2 add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 006142F5 lea ecx, [esp+0x1C]
    W8(c.esp + 0x2Cu, uint8_t(0xCu));  // 006142F9 mov byte ptr [esp+0x2C], 0x0C
    CallAt(c, 0x0011D640, 0x00614303);  // 006142FE call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 00614303 lea ecx, [esp+0x20]
    W32(c.esp + 0x2Cu, c.esi);  // 00614307 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x00614310);  // 0061430B call 0x0011D640
    c.ecx = R32(c.esp + 0x24u);  // 00614310 mov ecx, [esp+0x24]
    c.edi = Pop(c);  // 00614314 pop edi
    c.esi = Pop(c);  // 00614315 pop esi
    c.ebp = Pop(c);  // 00614316 pop ebp
    W32(c.fs_base, c.ecx);  // 00614317 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0061431E pop ebx
    c.esp = c.esp + 0x20u;  // 0061431F add esp, 0x20
    return Ret(c);  // 00614322 ret
}

// BroLvl_piano_lupo__event6_tunnel_crash_Wait_614700 (00614700): the texts ev6_tunnel_crash, piano_lupo::event6_tunnel_crash, ev8_rock1, ev8_rock2, ev8_rock3, ev8_rock4, ev8_rock5, ev8_rockpile, ev8_pile_fx, cave_in, dust_cave_in, BG_PIANO_EXT_3, 159, PIA_E07L12_BLO_WRONGONE, 155, PIA_E07L13_HAW_BACKTHEOTH, 160, SQD_BLO_MVT_03_KeepMoving; calls ScriptString_FromText, Scr_HashName, ScriptString_Release, BroScr_MusicStopThenPlay, BroScr_GetFriendlyChainNode, Scr_Wait, ScriptString_Copy, Mission_StartThread13D650, Scr_WaitTill; the script interface's 0x9221C4, 0x9221C0, 0x9221DC, 0x922B20, 0x922444, 0x922618, 0x922564, 0x922268, 0x9221A4, 0x92220C, 0x922928, 0x92216C; an SEH frame
void BroLvl_piano_lupo__event6_tunnel_crash_Wait_614700(X86Context& c) {
    double da = 0, db = 0;
    Push(c, 0xFFFFFFFFu);  // 00614700 push 0xFFFFFFFF
    Push(c, 0x354234u);  // 00614702 push 0x354234
    c.eax = R32(c.fs_base);  // 00614707 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0061470D push eax
    W32(c.fs_base, c.esp);  // 0061470E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x3Cu;  // 00614715 sub esp, 0x3C
    Push(c, c.ebx);  // 00614718 push ebx
    Push(c, c.esi);  // 00614719 push esi
    Push(c, c.edi);  // 0061471A push edi
    Push(c, 0x80F418u);  // 0061471B push 0x80F418
    c.ecx = c.esp + 0x10u;  // 00614720 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00614729);  // 00614724 call 0x0011EB50
    Push(c, 0x0u);  // 00614729 push 0x00
    Push(c, 0x0u);  // 0061472B push 0x00
    Push(c, 0x0u);  // 0061472D push 0x00
    c.eax = c.esp + 0x18u;  // 0061472F lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 00614733 push 0xD786B4C
    Push(c, c.eax);  // 00614738 push eax
    W32(c.esp + 0x64u, 0x0u);  // 00614739 mov dword ptr [esp+0x64], 0x00
    CallAt(c, R32(0x9221C4u), 0x00614747);  // 00614741 call [0x009221C4]
    c.ecx = c.esp + 0x28u;  // 00614747 lea ecx, [esp+0x28]
    Push(c, 0x80F3F8u);  // 0061474B push 0x80F3F8
    Push(c, c.ecx);  // 00614750 push ecx
    c.esi = c.eax;  // 00614751 mov esi, eax
    CallAt(c, 0x0011D890, 0x00614758);  // 00614753 call 0x0011D890
    c.eax = R32(c.eax);  // 00614758 mov eax, [eax]
    Push(c, c.eax);  // 0061475A push eax
    Push(c, 0xE2A210CFu);  // 0061475B push 0xE2A210CF
    Push(c, c.esi);  // 00614760 push esi
    CallAt(c, R32(0x9221C0u), 0x00614767);  // 00614761 call [0x009221C0]
    c.esi = c.esi | 0xFFFFFFFFu;  // 00614767 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x28u;  // 0061476A add esp, 0x28
    c.ecx = c.esp + 0xCu;  // 0061476D lea ecx, [esp+0x0C]
    W32(c.esp + 0x50u, c.esi);  // 00614771 mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x0061477A);  // 00614775 call 0x0011D640
    Push(c, 0x80F3ECu);  // 0061477A push 0x80F3EC
    c.ecx = c.esp + 0x10u;  // 0061477F lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00614788);  // 00614783 call 0x0011EB50
    Push(c, 0x0u);  // 00614788 push 0x00
    Push(c, 0x0u);  // 0061478A push 0x00
    Push(c, 0x0u);  // 0061478C push 0x00
    c.edx = c.esp + 0x18u;  // 0061478E lea edx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 00614792 push 0xD786B4C
    Push(c, c.edx);  // 00614797 push edx
    W32(c.esp + 0x64u, 0x1u);  // 00614798 mov dword ptr [esp+0x64], 0x01
    CallAt(c, R32(0x9221C4u), 0x006147A6);  // 006147A0 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006147A6 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 006147A9 lea ecx, [esp+0x0C]
    W32(c.esp + 0x50u, c.esi);  // 006147AD mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x006147B6);  // 006147B1 call 0x0011D640
    Push(c, 0x80F3E0u);  // 006147B6 push 0x80F3E0
    c.ecx = c.esp + 0x10u;  // 006147BB lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006147C4);  // 006147BF call 0x0011EB50
    Push(c, 0x0u);  // 006147C4 push 0x00
    Push(c, 0x0u);  // 006147C6 push 0x00
    Push(c, 0x0u);  // 006147C8 push 0x00
    c.eax = c.esp + 0x18u;  // 006147CA lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 006147CE push 0xD786B4C
    Push(c, c.eax);  // 006147D3 push eax
    W32(c.esp + 0x64u, 0x2u);  // 006147D4 mov dword ptr [esp+0x64], 0x02
    CallAt(c, R32(0x9221C4u), 0x006147E2);  // 006147DC call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006147E2 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 006147E5 lea ecx, [esp+0x0C]
    W32(c.esp + 0x50u, c.esi);  // 006147E9 mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x006147F2);  // 006147ED call 0x0011D640
    Push(c, 0x80F3D4u);  // 006147F2 push 0x80F3D4
    c.ecx = c.esp + 0x10u;  // 006147F7 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00614800);  // 006147FB call 0x0011EB50
    Push(c, 0x0u);  // 00614800 push 0x00
    Push(c, 0x0u);  // 00614802 push 0x00
    Push(c, 0x0u);  // 00614804 push 0x00
    c.ecx = c.esp + 0x18u;  // 00614806 lea ecx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 0061480A push 0xD786B4C
    Push(c, c.ecx);  // 0061480F push ecx
    W32(c.esp + 0x64u, 0x3u);  // 00614810 mov dword ptr [esp+0x64], 0x03
    CallAt(c, R32(0x9221C4u), 0x0061481E);  // 00614818 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0061481E add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00614821 lea ecx, [esp+0x0C]
    W32(c.esp + 0x50u, c.esi);  // 00614825 mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x0061482E);  // 00614829 call 0x0011D640
    Push(c, 0x80F3C8u);  // 0061482E push 0x80F3C8
    c.ecx = c.esp + 0x10u;  // 00614833 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0061483C);  // 00614837 call 0x0011EB50
    Push(c, 0x0u);  // 0061483C push 0x00
    Push(c, 0x0u);  // 0061483E push 0x00
    Push(c, 0x0u);  // 00614840 push 0x00
    c.edx = c.esp + 0x18u;  // 00614842 lea edx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 00614846 push 0xD786B4C
    Push(c, c.edx);  // 0061484B push edx
    W32(c.esp + 0x64u, 0x4u);  // 0061484C mov dword ptr [esp+0x64], 0x04
    CallAt(c, R32(0x9221C4u), 0x0061485A);  // 00614854 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0061485A add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0061485D lea ecx, [esp+0x0C]
    W32(c.esp + 0x50u, c.esi);  // 00614861 mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x0061486A);  // 00614865 call 0x0011D640
    Push(c, 0x80F3BCu);  // 0061486A push 0x80F3BC
    c.ecx = c.esp + 0x10u;  // 0061486F lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00614878);  // 00614873 call 0x0011EB50
    Push(c, 0x0u);  // 00614878 push 0x00
    Push(c, 0x0u);  // 0061487A push 0x00
    Push(c, 0x0u);  // 0061487C push 0x00
    c.eax = c.esp + 0x18u;  // 0061487E lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 00614882 push 0xD786B4C
    Push(c, c.eax);  // 00614887 push eax
    W32(c.esp + 0x64u, 0x5u);  // 00614888 mov dword ptr [esp+0x64], 0x05
    CallAt(c, R32(0x9221C4u), 0x00614896);  // 00614890 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00614896 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00614899 lea ecx, [esp+0x0C]
    W32(c.esp + 0x50u, c.esi);  // 0061489D mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x006148A6);  // 006148A1 call 0x0011D640
    Push(c, 0x80F3ACu);  // 006148A6 push 0x80F3AC
    c.ecx = c.esp + 0x10u;  // 006148AB lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006148B4);  // 006148AF call 0x0011EB50
    Push(c, 0x0u);  // 006148B4 push 0x00
    Push(c, 0x0u);  // 006148B6 push 0x00
    Push(c, 0x0u);  // 006148B8 push 0x00
    c.ecx = c.esp + 0x18u;  // 006148BA lea ecx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 006148BE push 0xD786B4C
    Push(c, c.ecx);  // 006148C3 push ecx
    W32(c.esp + 0x64u, 0x6u);  // 006148C4 mov dword ptr [esp+0x64], 0x06
    CallAt(c, R32(0x9221C4u), 0x006148D2);  // 006148CC call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006148D2 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 006148D5 lea ecx, [esp+0x0C]
    c.ebx = c.eax;  // 006148D9 mov ebx, eax
    W32(c.esp + 0x50u, c.esi);  // 006148DB mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x006148E4);  // 006148DF call 0x0011D640
    Push(c, 0x80F3A0u);  // 006148E4 push 0x80F3A0
    c.ecx = c.esp + 0x10u;  // 006148E9 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006148F2);  // 006148ED call 0x0011EB50
    Push(c, 0x0u);  // 006148F2 push 0x00
    Push(c, 0x0u);  // 006148F4 push 0x00
    Push(c, 0x0u);  // 006148F6 push 0x00
    c.edx = c.esp + 0x18u;  // 006148F8 lea edx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 006148FC push 0xD786B4C
    Push(c, c.edx);  // 00614901 push edx
    W32(c.esp + 0x64u, 0x7u);  // 00614902 mov dword ptr [esp+0x64], 0x07
    CallAt(c, R32(0x9221C4u), 0x00614910);  // 0061490A call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00614910 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00614913 lea ecx, [esp+0x0C]
    c.edi = c.eax;  // 00614917 mov edi, eax
    W32(c.esp + 0x50u, c.esi);  // 00614919 mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x00614922);  // 0061491D call 0x0011D640
    Push(c, 0x80F398u);  // 00614922 push 0x80F398
    c.ecx = c.esp + 0x10u;  // 00614927 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00614930);  // 0061492B call 0x0011EB50
    Push(c, 0x0u);  // 00614930 push 0x00
    Push(c, 0x0u);  // 00614932 push 0x00
    Push(c, 0x0u);  // 00614934 push 0x00
    c.eax = c.esp + 0x18u;  // 00614936 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0061493A push eax
    Push(c, c.edi);  // 0061493B push edi
    W32(c.esp + 0x64u, 0x8u);  // 0061493C mov dword ptr [esp+0x64], 0x08
    CallAt(c, R32(0x9221DCu), 0x0061494A);  // 00614944 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0061494A add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0061494D lea ecx, [esp+0x0C]
    W32(c.esp + 0x50u, c.esi);  // 00614951 mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x0061495A);  // 00614955 call 0x0011D640
    Push(c, 0x80F388u);  // 0061495A push 0x80F388
    c.ecx = c.esp + 0x10u;  // 0061495F lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00614968);  // 00614963 call 0x0011EB50
    Push(c, 0x0u);  // 00614968 push 0x00
    Push(c, 0x0u);  // 0061496A push 0x00
    Push(c, 0x0u);  // 0061496C push 0x00
    c.ecx = c.esp + 0x18u;  // 0061496E lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00614972 push ecx
    Push(c, c.edi);  // 00614973 push edi
    W32(c.esp + 0x64u, 0x9u);  // 00614974 mov dword ptr [esp+0x64], 0x09
    CallAt(c, R32(0x9221DCu), 0x00614982);  // 0061497C call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00614982 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00614985 lea ecx, [esp+0x0C]
    W32(c.esp + 0x50u, c.esi);  // 00614989 mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x00614992);  // 0061498D call 0x0011D640
    Push(c, 0x80F378u);  // 00614992 push 0x80F378
    c.ecx = c.esp + 0x10u;  // 00614997 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006149A0);  // 0061499B call 0x0011EB50
    c.edx = c.esp + 0xCu;  // 006149A0 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 006149A4 push edx
    W32(c.esp + 0x54u, 0xAu);  // 006149A5 mov dword ptr [esp+0x54], 0x0A
    CallAt(c, 0x00182650, 0x006149B2);  // 006149AD call 0x00182650
    c.esp = c.esp + 0x4u;  // 006149B2 add esp, 0x04
    c.ecx = c.esp + 0xCu;  // 006149B5 lea ecx, [esp+0x0C]
    W32(c.esp + 0x50u, c.esi);  // 006149B9 mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x006149C2);  // 006149BD call 0x0011D640
    c.eax = R32(0x921F04u);  // 006149C2 mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x7F8u);  // 006149C7 mov ecx, [eax+0x7F8]
    Push(c, c.ecx);  // 006149CD push ecx
    c.edx = c.esp + 0x28u;  // 006149CE lea edx, [esp+0x28]
    Push(c, c.edx);  // 006149D2 push edx
    CallAt(c, R32(0x922B20u), 0x006149D9);  // 006149D3 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006149D9 mov ecx, [eax]
    W32(c.esp + 0x20u, c.ecx);  // 006149DB mov [esp+0x20], ecx
    c.edx = R32(c.eax + 0x4u);  // 006149DF mov edx, [eax+0x04]
    Push(c, 0x453B8000u);  // 006149E2 push 0x453B8000
    c.ecx = c.esp + 0x24u;  // 006149E7 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 006149EB push ecx
    W32(c.esp + 0x2Cu, c.edx);  // 006149EC mov [esp+0x2C], edx
    c.eax = R32(c.eax + 0x8u);  // 006149F0 mov eax, [eax+0x08]
    Push(c, 0x40800000u);  // 006149F3 push 0x40800000
    Push(c, 0x3F333333u);  // 006149F8 push 0x3F333333
    W32(c.esp + 0x38u, c.eax);  // 006149FD mov [esp+0x38], eax
    CallAt(c, R32(0x922444u), 0x00614A07);  // 00614A01 call [0x00922444]
    c.esp = c.esp + 0x14u;  // 00614A07 add esp, 0x14
    c.ecx = c.esp;  // 00614A0A mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00614A0C mov [esp+0x18], esp
    Push(c, 0x80F374u);  // 00614A10 push 0x80F374
    CallAt(c, 0x0011EB50, 0x00614A1A);  // 00614A15 call 0x0011EB50
    c.edx = c.esp + 0x18u;  // 00614A1A lea edx, [esp+0x18]
    Push(c, c.edx);  // 00614A1E push edx
    CallAt(c, 0x001AA3B0, 0x00614A24);  // 00614A1F call 0x001AA3B0
    c.ecx = R32(0x921F04u);  // 00614A24 mov ecx, [0x00921F04]
    c.ecx = R32(c.ecx + 0x7F8u);  // 00614A2A mov ecx, [ecx+0x7F8]
    Push(c, c.eax);  // 00614A30 push eax
    Push(c, c.ecx);  // 00614A31 push ecx
    CallAt(c, R32(0x922618u), 0x00614A38);  // 00614A32 call [0x00922618]
    Push(c, 0x3ECCCCCDu);  // 00614A38 push 0x3ECCCCCD
    CallAt(c, 0x0011E4F0, 0x00614A42);  // 00614A3D call 0x0011E4F0
    Push(c, 0x3F800000u);  // 00614A42 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00614A4C);  // 00614A47 call 0x0011E4F0
    Push(c, c.ebx);  // 00614A4C push ebx
    CallAt(c, R32(0x922564u), 0x00614A53);  // 00614A4D call [0x00922564]
    c.edx = c.esp + 0x4Cu;  // 00614A53 lea edx, [esp+0x4C]
    Push(c, c.edi);  // 00614A57 push edi
    Push(c, c.edx);  // 00614A58 push edx
    CallAt(c, R32(0x922B20u), 0x00614A5F);  // 00614A59 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00614A5F mov ecx, [eax]
    W32(c.esp + 0x3Cu, c.ecx);  // 00614A61 mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x4u);  // 00614A65 mov edx, [eax+0x04]
    c.ecx = R32(0x921F04u);  // 00614A68 mov ecx, [0x00921F04]
    W32(c.esp + 0x40u, c.edx);  // 00614A6E mov [esp+0x40], edx
    c.eax = R32(c.eax + 0x8u);  // 00614A72 mov eax, [eax+0x08]
    W32(c.esp + 0x44u, c.eax);  // 00614A75 mov [esp+0x44], eax
    c.edx = R32(c.ecx + 0x7F8u);  // 00614A79 mov edx, [ecx+0x7F8]
    Push(c, c.edx);  // 00614A7F push edx
    c.eax = c.esp + 0x64u;  // 00614A80 lea eax, [esp+0x64]
    Push(c, c.eax);  // 00614A84 push eax
    CallAt(c, R32(0x922B20u), 0x00614A8B);  // 00614A85 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00614A8B mov ecx, [eax]
    W32(c.esp + 0x50u, c.ecx);  // 00614A8D mov [esp+0x50], ecx
    c.edx = R32(c.eax + 0x4u);  // 00614A91 mov edx, [eax+0x04]
    W32(c.esp + 0x54u, c.edx);  // 00614A94 mov [esp+0x54], edx
    c.eax = R32(c.eax + 0x8u);  // 00614A98 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x44u;  // 00614A9B lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 00614A9F push ecx
    c.edx = c.esp + 0x54u;  // 00614AA0 lea edx, [esp+0x54]
    Push(c, c.edx);  // 00614AA4 push edx
    W32(c.esp + 0x60u, c.eax);  // 00614AA5 mov [esp+0x60], eax
    CallAt(c, R32(0x922268u), 0x00614AAF);  // 00614AA9 call [0x00922268]
    x87_push(c, double(F(0x8061C4u)));  // 00614AAF fld [0x008061C4]
    c.esp = c.esp + 0x34u;  // 00614AB5 add esp, 0x34
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00614AB8 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00614ABA fstp st0
    if (da > db) {  // 00614ABC jbe 0x00614B27
        Push(c, c.ecx);  // 00614ABE push ecx
        c.ecx = c.esp;  // 00614ABF mov ecx, esp
        W32(c.esp + 0x18u, c.esp);  // 00614AC1 mov [esp+0x18], esp
        Push(c, 0x922E90u);  // 00614AC5 push 0x922E90
        CallAt(c, 0x0011D5E0, 0x00614ACF);  // 00614ACA call 0x0011D5E0
        Push(c, c.ecx);  // 00614ACF push ecx
        c.eax = c.esp;  // 00614AD0 mov eax, esp
        W32(c.eax, 0x0u);  // 00614AD2 mov dword ptr [eax], 0x00
        W32(c.esp + 0x1Cu, c.esp);  // 00614AD8 mov [esp+0x1C], esp
        Push(c, c.ecx);  // 00614ADC push ecx
        c.eax = c.esp;  // 00614ADD mov eax, esp
        W32(c.eax, 0x0u);  // 00614ADF mov dword ptr [eax], 0x00
        W32(c.esp + 0x20u, c.esp);  // 00614AE5 mov [esp+0x20], esp
        Push(c, c.ecx);  // 00614AE9 push ecx
        c.eax = c.esp;  // 00614AEA mov eax, esp
        W32(c.eax, 0x2u);  // 00614AEC mov dword ptr [eax], 0x02
        W32(c.esp + 0x24u, c.esp);  // 00614AF2 mov [esp+0x24], esp
        Push(c, c.ecx);  // 00614AF6 push ecx
        c.eax = c.esp;  // 00614AF7 mov eax, esp
        W32(c.eax, 0x1u);  // 00614AF9 mov dword ptr [eax], 0x01
        W32(c.esp + 0x28u, c.esp);  // 00614AFF mov [esp+0x28], esp
        Push(c, c.ecx);  // 00614B03 push ecx
        c.eax = c.esp;  // 00614B04 mov eax, esp
        W32(c.esp + 0x2Cu, c.esp);  // 00614B06 mov [esp+0x2C], esp
        Push(c, c.ecx);  // 00614B0A push ecx
        W32(c.eax, 0x3u);  // 00614B0B mov dword ptr [eax], 0x03
        c.ecx = R32(0x921F18u);  // 00614B11 mov ecx, [0x00921F18]
        c.eax = c.esp;  // 00614B17 mov eax, esp
        W32(c.esp + 0x30u, c.esp);  // 00614B19 mov [esp+0x30], esp
        W32(c.eax, c.ecx);  // 00614B1D mov [eax], ecx
        CallAt(c, 0x00145000, 0x00614B24);  // 00614B1F call 0x00145000
        c.esp = c.esp + 0x1Cu;  // 00614B24 add esp, 0x1C
    }
    c.eax = R32(0x921F04u);  // 00614B27 mov eax, [0x00921F04]
    if (c.eax != 0) {  // 00614B2E jz 0x00614B35
        c.eax = c.eax + 0x4u;  // 00614B30 add eax, 0x04
        goto loc_00614B37;  // 00614B33 jmp 0x00614B37
    }
    c.eax = 0u;  // 00614B35 xor eax, eax
loc_00614B37:
    c.eax = R32(c.eax);  // 00614B37 mov eax, [eax]
    Push(c, 0x3297B441u);  // 00614B39 push 0x3297B441
    Push(c, c.eax);  // 00614B3E push eax
    CallAt(c, R32(0x9221A4u), 0x00614B45);  // 00614B3F call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 00614B45 add esp, 0x08
    Push(c, 0x80F35Cu);  // 00614B48 push 0x80F35C
    c.ecx = c.esp + 0x10u;  // 00614B4D lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00614B56);  // 00614B51 call 0x0011EB50
    c.edx = R32(0x921F04u);  // 00614B56 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x854u);  // 00614B5C mov eax, [edx+0x854]
    Push(c, 0x0u);  // 00614B62 push 0x00
    Push(c, 0xD43E19BDu);  // 00614B64 push 0xD43E19BD
    c.ecx = c.esp + 0x14u;  // 00614B69 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00614B6D push ecx
    Push(c, c.eax);  // 00614B6E push eax
    W32(c.esp + 0x60u, 0xBu);  // 00614B6F mov dword ptr [esp+0x60], 0x0B
    CallAt(c, R32(0x92220Cu), 0x00614B7D);  // 00614B77 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 00614B7D add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 00614B80 lea ecx, [esp+0x0C]
    W32(c.esp + 0x50u, c.esi);  // 00614B84 mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x00614B8D);  // 00614B88 call 0x0011D640
    Push(c, c.ecx);  // 00614B8D push ecx
    c.ecx = c.esp;  // 00614B8E mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00614B90 mov [esp+0x18], esp
    Push(c, 0x80F358u);  // 00614B94 push 0x80F358
    CallAt(c, 0x0011EB50, 0x00614B9E);  // 00614B99 call 0x0011EB50
    c.edx = c.esp + 0x18u;  // 00614B9E lea edx, [esp+0x18]
    Push(c, c.edx);  // 00614BA2 push edx
    CallAt(c, 0x001AA3B0, 0x00614BA8);  // 00614BA3 call 0x001AA3B0
    c.ecx = R32(0x921F04u);  // 00614BA8 mov ecx, [0x00921F04]
    c.ecx = R32(c.ecx + 0x7F8u);  // 00614BAE mov ecx, [ecx+0x7F8]
    Push(c, c.eax);  // 00614BB4 push eax
    Push(c, c.ecx);  // 00614BB5 push ecx
    CallAt(c, R32(0x922618u), 0x00614BBC);  // 00614BB6 call [0x00922618]
    c.edx = R32(0x921F04u);  // 00614BBC mov edx, [0x00921F04]
    c.esp = c.esp + 0x10u;  // 00614BC2 add esp, 0x10
    c.eax = 0xD43E19BDu;  // 00614BC5 mov eax, 0xD43E19BD
    Push(c, c.eax);  // 00614BCA push eax
    Push(c, c.ecx);  // 00614BCB push ecx
    c.ecx = R32(c.edx + 0x854u);  // 00614BCC mov ecx, [edx+0x854]
    c.eax = c.esp;  // 00614BD2 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00614BD4 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 00614BD8 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00614BDF);  // 00614BDA call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00614BDF add esp, 0x08
    Push(c, 0x80F33Cu);  // 00614BE2 push 0x80F33C
    c.ecx = c.esp + 0x10u;  // 00614BE7 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00614BF0);  // 00614BEB call 0x0011EB50
    c.edx = R32(0x921F04u);  // 00614BF0 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x880u);  // 00614BF6 mov eax, [edx+0x880]
    Push(c, 0x0u);  // 00614BFC push 0x00
    Push(c, 0xD43E19BDu);  // 00614BFE push 0xD43E19BD
    c.ecx = c.esp + 0x14u;  // 00614C03 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00614C07 push ecx
    Push(c, c.eax);  // 00614C08 push eax
    W32(c.esp + 0x60u, 0xCu);  // 00614C09 mov dword ptr [esp+0x60], 0x0C
    CallAt(c, R32(0x92220Cu), 0x00614C17);  // 00614C11 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 00614C17 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 00614C1A lea ecx, [esp+0x0C]
    W32(c.esp + 0x50u, c.esi);  // 00614C1E mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x00614C27);  // 00614C22 call 0x0011D640
    c.edx = R32(0x921F04u);  // 00614C27 mov edx, [0x00921F04]
    c.eax = 0xD43E19BDu;  // 00614C2D mov eax, 0xD43E19BD
    Push(c, c.eax);  // 00614C32 push eax
    Push(c, c.ecx);  // 00614C33 push ecx
    c.ecx = R32(c.edx + 0x880u);  // 00614C34 mov ecx, [edx+0x880]
    c.eax = c.esp;  // 00614C3A mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00614C3C mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 00614C40 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00614C47);  // 00614C42 call 0x0011E570
    c.esp = c.esp + 0x4u;  // 00614C47 add esp, 0x04
    c.ecx = c.esp;  // 00614C4A mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00614C4C mov [esp+0x18], esp
    Push(c, 0x80F338u);  // 00614C50 push 0x80F338
    CallAt(c, 0x0011EB50, 0x00614C5A);  // 00614C55 call 0x0011EB50
    c.edx = c.esp + 0x18u;  // 00614C5A lea edx, [esp+0x18]
    Push(c, c.edx);  // 00614C5E push edx
    CallAt(c, 0x001AA3B0, 0x00614C64);  // 00614C5F call 0x001AA3B0
    c.ecx = R32(0x921F04u);  // 00614C64 mov ecx, [0x00921F04]
    c.ecx = R32(c.ecx + 0x7F8u);  // 00614C6A mov ecx, [ecx+0x7F8]
    Push(c, c.eax);  // 00614C70 push eax
    Push(c, c.ecx);  // 00614C71 push ecx
    CallAt(c, R32(0x922618u), 0x00614C78);  // 00614C72 call [0x00922618]
    Push(c, 0x3F800000u);  // 00614C78 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00614C82);  // 00614C7D call 0x0011E4F0
    c.esp = c.esp + 0x14u;  // 00614C82 add esp, 0x14
    Push(c, 0x7F592Cu);  // 00614C85 push 0x7F592C
    c.ecx = c.esp + 0x10u;  // 00614C8A lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00614C93);  // 00614C8E call 0x0011EB50
    c.edx = R32(0x921F04u);  // 00614C93 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x854u);  // 00614C99 mov eax, [edx+0x854]
    Push(c, 0x0u);  // 00614C9F push 0x00
    Push(c, 0x0u);  // 00614CA1 push 0x00
    c.ecx = c.esp + 0x14u;  // 00614CA3 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00614CA7 push ecx
    Push(c, c.eax);  // 00614CA8 push eax
    W32(c.esp + 0x60u, 0xDu);  // 00614CA9 mov dword ptr [esp+0x60], 0x0D
    CallAt(c, R32(0x92220Cu), 0x00614CB7);  // 00614CB1 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 00614CB7 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 00614CBA lea ecx, [esp+0x0C]
    W32(c.esp + 0x50u, c.esi);  // 00614CBE mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x00614CC7);  // 00614CC2 call 0x0011D640
    Push(c, 0x80F418u);  // 00614CC7 push 0x80F418
    c.ecx = c.esp + 0x14u;  // 00614CCC lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00614CD5);  // 00614CD0 call 0x0011EB50
    Push(c, 0x0u);  // 00614CD5 push 0x00
    Push(c, 0x0u);  // 00614CD7 push 0x00
    Push(c, 0x0u);  // 00614CD9 push 0x00
    c.edx = c.esp + 0x1Cu;  // 00614CDB lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00614CDF push 0xD786B4C
    Push(c, c.edx);  // 00614CE4 push edx
    W32(c.esp + 0x64u, 0xEu);  // 00614CE5 mov dword ptr [esp+0x64], 0x0E
    CallAt(c, R32(0x9221C4u), 0x00614CF3);  // 00614CED call [0x009221C4]
    Push(c, 0xCu);  // 00614CF3 push 0x0C
    c.edi = c.eax;  // 00614CF5 mov edi, eax
    CallAt(c, R32(0x922928u), 0x00614CFD);  // 00614CF7 call [0x00922928]
    c.esp = c.esp + 0x18u;  // 00614CFD add esp, 0x18
    if (c.eax != 0) {  // 00614D02 jz 0x00614D16
        W32(c.eax, 0x7F5BA0u);  // 00614D04 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x608450u);  // 00614D0A mov dword ptr [eax+0x04], 0x608450
        W32(c.eax + 0x8u, c.edi);  // 00614D11 mov [eax+0x08], edi
        goto loc_00614D18;  // 00614D14 jmp 0x00614D18
    }
    c.eax = 0u;  // 00614D16 xor eax, eax
loc_00614D18:
    Push(c, 0x0u);  // 00614D18 push 0x00
    Push(c, c.eax);  // 00614D1A push eax
    Push(c, c.edi);  // 00614D1B push edi
    Push(c, 0x0u);  // 00614D1C push 0x00
    Push(c, 0x0u);  // 00614D1E push 0x00
    Push(c, 0x0u);  // 00614D20 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00614D28);  // 00614D22 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00614D28 add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 00614D2B lea ecx, [esp+0x10]
    W32(c.esp + 0x50u, c.esi);  // 00614D2F mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x00614D38);  // 00614D33 call 0x0011D640
    c.ecx = R32(c.esp + 0x48u);  // 00614D38 mov ecx, [esp+0x48]
    c.edi = Pop(c);  // 00614D3C pop edi
    c.esi = Pop(c);  // 00614D3D pop esi
    W32(c.fs_base, c.ecx);  // 00614D3E mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00614D45 pop ebx
    c.esp = c.esp + 0x48u;  // 00614D46 add esp, 0x48
    return Ret(c);  // 00614D49 ret
}

// BroLvl_piano_lupo__event8_flying_guys_WaitNotify_614D50 (00614D50): the texts ev8_guys_flying_trig, piano_lupo::event8_flying_guys, ev8_guys_flying3, ev8_guys_flying4, ev8_guys_flying5, ev8_guys_flying6, ev8_guys_flying7, ev8_guys_flying8, finished spawning, targetname; calls ScriptString_FromText, Scr_HashName, ScriptString_Release, ScrWait_NotifyName, ScrHandle_GetString2B48, Scr_Wait; the script interface's 0x9221C4, 0x9221C0, 0x922520, 0x9221CC, 0x922688, 0x922540, 0x922928, 0x92216C; an SEH frame
void BroLvl_piano_lupo__event8_flying_guys_WaitNotify_614D50(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00614D50 push 0xFFFFFFFF
    Push(c, 0x3542DEu);  // 00614D52 push 0x3542DE
    c.eax = R32(c.fs_base);  // 00614D57 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00614D5D push eax
    W32(c.fs_base, c.esp);  // 00614D5E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 00614D65 sub esp, 0x28
    Push(c, c.ebx);  // 00614D68 push ebx
    Push(c, c.ebp);  // 00614D69 push ebp
    Push(c, c.esi);  // 00614D6A push esi
    Push(c, c.edi);  // 00614D6B push edi
    Push(c, 0x80F4C4u);  // 00614D6C push 0x80F4C4
    c.ecx = c.esp + 0x14u;  // 00614D71 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00614D7A);  // 00614D75 call 0x0011EB50
    Push(c, 0x0u);  // 00614D7A push 0x00
    Push(c, 0x0u);  // 00614D7C push 0x00
    Push(c, 0x0u);  // 00614D7E push 0x00
    c.eax = c.esp + 0x1Cu;  // 00614D80 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00614D84 push 0xD786B4C
    Push(c, c.eax);  // 00614D89 push eax
    W32(c.esp + 0x54u, 0x0u);  // 00614D8A mov dword ptr [esp+0x54], 0x00
    CallAt(c, R32(0x9221C4u), 0x00614D98);  // 00614D92 call [0x009221C4]
    c.ecx = c.esp + 0x48u;  // 00614D98 lea ecx, [esp+0x48]
    Push(c, 0x80F4A4u);  // 00614D9C push 0x80F4A4
    Push(c, c.ecx);  // 00614DA1 push ecx
    c.esi = c.eax;  // 00614DA2 mov esi, eax
    CallAt(c, 0x0011D890, 0x00614DA9);  // 00614DA4 call 0x0011D890
    c.eax = R32(c.eax);  // 00614DA9 mov eax, [eax]
    Push(c, c.eax);  // 00614DAB push eax
    Push(c, 0xE2A210CFu);  // 00614DAC push 0xE2A210CF
    Push(c, c.esi);  // 00614DB1 push esi
    CallAt(c, R32(0x9221C0u), 0x00614DB8);  // 00614DB2 call [0x009221C0]
    c.esi = c.esi | 0xFFFFFFFFu;  // 00614DB8 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x28u;  // 00614DBB add esp, 0x28
    c.ecx = c.esp + 0x10u;  // 00614DBE lea ecx, [esp+0x10]
    W32(c.esp + 0x40u, c.esi);  // 00614DC2 mov [esp+0x40], esi
    CallAt(c, 0x0011D640, 0x00614DCB);  // 00614DC6 call 0x0011D640
    Push(c, 0x80F490u);  // 00614DCB push 0x80F490
    c.ecx = c.esp + 0x14u;  // 00614DD0 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00614DD9);  // 00614DD4 call 0x0011EB50
    Push(c, 0x0u);  // 00614DD9 push 0x00
    Push(c, 0x0u);  // 00614DDB push 0x00
    Push(c, 0x0u);  // 00614DDD push 0x00
    c.edx = c.esp + 0x1Cu;  // 00614DDF lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00614DE3 push 0xD786B4C
    Push(c, c.edx);  // 00614DE8 push edx
    W32(c.esp + 0x54u, 0x1u);  // 00614DE9 mov dword ptr [esp+0x54], 0x01
    CallAt(c, R32(0x9221C4u), 0x00614DF7);  // 00614DF1 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00614DF7 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00614DFA lea ecx, [esp+0x10]
    c.ebx = c.eax;  // 00614DFE mov ebx, eax
    W32(c.esp + 0x40u, c.esi);  // 00614E00 mov [esp+0x40], esi
    CallAt(c, 0x0011D640, 0x00614E09);  // 00614E04 call 0x0011D640
    Push(c, 0x80F47Cu);  // 00614E09 push 0x80F47C
    c.ecx = c.esp + 0x14u;  // 00614E0E lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00614E17);  // 00614E12 call 0x0011EB50
    Push(c, 0x0u);  // 00614E17 push 0x00
    Push(c, 0x0u);  // 00614E19 push 0x00
    Push(c, 0x0u);  // 00614E1B push 0x00
    c.eax = c.esp + 0x1Cu;  // 00614E1D lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00614E21 push 0xD786B4C
    Push(c, c.eax);  // 00614E26 push eax
    W32(c.esp + 0x54u, 0x2u);  // 00614E27 mov dword ptr [esp+0x54], 0x02
    CallAt(c, R32(0x9221C4u), 0x00614E35);  // 00614E2F call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00614E35 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00614E38 lea ecx, [esp+0x10]
    c.ebp = c.eax;  // 00614E3C mov ebp, eax
    W32(c.esp + 0x40u, c.esi);  // 00614E3E mov [esp+0x40], esi
    CallAt(c, 0x0011D640, 0x00614E47);  // 00614E42 call 0x0011D640
    Push(c, 0x80F468u);  // 00614E47 push 0x80F468
    c.ecx = c.esp + 0x14u;  // 00614E4C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00614E55);  // 00614E50 call 0x0011EB50
    Push(c, 0x0u);  // 00614E55 push 0x00
    Push(c, 0x0u);  // 00614E57 push 0x00
    Push(c, 0x0u);  // 00614E59 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 00614E5B lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00614E5F push 0xD786B4C
    Push(c, c.ecx);  // 00614E64 push ecx
    W32(c.esp + 0x54u, 0x3u);  // 00614E65 mov dword ptr [esp+0x54], 0x03
    CallAt(c, R32(0x9221C4u), 0x00614E73);  // 00614E6D call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00614E73 add esp, 0x14
    W32(c.esp + 0x28u, c.eax);  // 00614E76 mov [esp+0x28], eax
    W32(c.esp + 0x40u, c.esi);  // 00614E7A mov [esp+0x40], esi
    c.ecx = c.esp + 0x10u;  // 00614E7E lea ecx, [esp+0x10]
    CallAt(c, 0x0011D640, 0x00614E87);  // 00614E82 call 0x0011D640
    Push(c, 0x80F454u);  // 00614E87 push 0x80F454
    c.ecx = c.esp + 0x14u;  // 00614E8C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00614E95);  // 00614E90 call 0x0011EB50
    Push(c, 0x0u);  // 00614E95 push 0x00
    Push(c, 0x0u);  // 00614E97 push 0x00
    Push(c, 0x0u);  // 00614E99 push 0x00
    c.edx = c.esp + 0x1Cu;  // 00614E9B lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00614E9F push 0xD786B4C
    Push(c, c.edx);  // 00614EA4 push edx
    W32(c.esp + 0x54u, 0x4u);  // 00614EA5 mov dword ptr [esp+0x54], 0x04
    CallAt(c, R32(0x9221C4u), 0x00614EB3);  // 00614EAD call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00614EB3 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00614EB6 lea ecx, [esp+0x10]
    W32(c.esp + 0x2Cu, c.eax);  // 00614EBA mov [esp+0x2C], eax
    W32(c.esp + 0x40u, c.esi);  // 00614EBE mov [esp+0x40], esi
    CallAt(c, 0x0011D640, 0x00614EC7);  // 00614EC2 call 0x0011D640
    Push(c, 0x80F440u);  // 00614EC7 push 0x80F440
    c.ecx = c.esp + 0x14u;  // 00614ECC lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00614ED5);  // 00614ED0 call 0x0011EB50
    Push(c, 0x0u);  // 00614ED5 push 0x00
    Push(c, 0x0u);  // 00614ED7 push 0x00
    Push(c, 0x0u);  // 00614ED9 push 0x00
    c.eax = c.esp + 0x1Cu;  // 00614EDB lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00614EDF push 0xD786B4C
    Push(c, c.eax);  // 00614EE4 push eax
    W32(c.esp + 0x54u, 0x5u);  // 00614EE5 mov dword ptr [esp+0x54], 0x05
    CallAt(c, R32(0x9221C4u), 0x00614EF3);  // 00614EED call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00614EF3 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00614EF6 lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, c.eax);  // 00614EFA mov [esp+0x30], eax
    W32(c.esp + 0x40u, c.esi);  // 00614EFE mov [esp+0x40], esi
    CallAt(c, 0x0011D640, 0x00614F07);  // 00614F02 call 0x0011D640
    Push(c, 0x80F42Cu);  // 00614F07 push 0x80F42C
    c.ecx = c.esp + 0x14u;  // 00614F0C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00614F15);  // 00614F10 call 0x0011EB50
    Push(c, 0x0u);  // 00614F15 push 0x00
    Push(c, 0x0u);  // 00614F17 push 0x00
    Push(c, 0x0u);  // 00614F19 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 00614F1B lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00614F1F push 0xD786B4C
    Push(c, c.ecx);  // 00614F24 push ecx
    W32(c.esp + 0x54u, 0x6u);  // 00614F25 mov dword ptr [esp+0x54], 0x06
    CallAt(c, R32(0x9221C4u), 0x00614F33);  // 00614F2D call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00614F33 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00614F36 lea ecx, [esp+0x10]
    W32(c.esp + 0x34u, c.eax);  // 00614F3A mov [esp+0x34], eax
    W32(c.esp + 0x40u, c.esi);  // 00614F3E mov [esp+0x40], esi
    CallAt(c, 0x0011D640, 0x00614F47);  // 00614F42 call 0x0011D640
    Push(c, 0x0u);  // 00614F47 push 0x00
    Push(c, c.ebx);  // 00614F49 push ebx
    CallAt(c, R32(0x922520u), 0x00614F50);  // 00614F4A call [0x00922520]
    c.esp = c.esp + 0x8u;  // 00614F50 add esp, 0x08
    c.edi = c.eax;  // 00614F53 mov edi, eax
    Push(c, 0x7F6000u);  // 00614F55 push 0x7F6000
    Push(c, c.ecx);  // 00614F5A push ecx
    c.eax = c.esp;  // 00614F5B mov eax, esp
    W32(c.esp + 0x20u, c.edi);  // 00614F5D mov [esp+0x20], edi
    W32(c.esp + 0x28u, c.esp);  // 00614F61 mov [esp+0x28], esp
    W32(c.eax, c.edi);  // 00614F65 mov [eax], edi
    CallAt(c, 0x0011E750, 0x00614F6C);  // 00614F67 call 0x0011E750
    Push(c, 0x0u);  // 00614F6C push 0x00
    Push(c, c.ebp);  // 00614F6E push ebp
    CallAt(c, R32(0x922520u), 0x00614F75);  // 00614F6F call [0x00922520]
    c.esp = c.esp + 0x10u;  // 00614F75 add esp, 0x10
    c.ebx = c.eax;  // 00614F78 mov ebx, eax
    Push(c, 0x7F6000u);  // 00614F7A push 0x7F6000
    Push(c, c.ecx);  // 00614F7F push ecx
    c.eax = c.esp;  // 00614F80 mov eax, esp
    W32(c.esp + 0x24u, c.ebx);  // 00614F82 mov [esp+0x24], ebx
    W32(c.esp + 0x28u, c.esp);  // 00614F86 mov [esp+0x28], esp
    W32(c.eax, c.ebx);  // 00614F8A mov [eax], ebx
    CallAt(c, 0x0011E750, 0x00614F91);  // 00614F8C call 0x0011E750
    c.esp = c.esp + 0x8u;  // 00614F91 add esp, 0x08
    Push(c, 0x82DDA8u);  // 00614F94 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 00614F99 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00614FA2);  // 00614F9D call 0x0011EB50
    c.edx = c.esp + 0x20u;  // 00614FA2 lea edx, [esp+0x20]
    Push(c, c.edx);  // 00614FA6 push edx
    c.ecx = c.esp + 0x1Cu;  // 00614FA7 lea ecx, [esp+0x1C]
    W32(c.esp + 0x44u, 0x7u);  // 00614FAB mov dword ptr [esp+0x44], 0x07
    CallAt(c, 0x00119E50, 0x00614FB8);  // 00614FB3 call 0x00119E50
    c.ebp = 0u;  // 00614FB8 xor ebp, ebp
    Push(c, c.ebp);  // 00614FBA push ebp
    Push(c, c.ebp);  // 00614FBB push ebp
    c.ecx = c.esp + 0x1Cu;  // 00614FBC lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00614FC0 push ecx
    Push(c, c.eax);  // 00614FC1 push eax
    W8(c.esp + 0x50u, uint8_t(0x8u));  // 00614FC2 mov byte ptr [esp+0x50], 0x08
    CallAt(c, R32(0x9221CCu), 0x00614FCD);  // 00614FC7 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00614FCD add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x10u, c.eax);  // 00614FD2 mov [esp+0x10], eax
    if (ua == ub) {  // 00614FD6 jnz 0x00614FDC
        W32(c.esp + 0x10u, c.ebp);  // 00614FD8 mov [esp+0x10], ebp
    }
    c.edx = c.esp + 0x10u;  // 00614FDC lea edx, [esp+0x10]
    Push(c, c.edx);  // 00614FE0 push edx
    Push(c, c.edi);  // 00614FE1 push edi
    CallAt(c, R32(0x922688u), 0x00614FE8);  // 00614FE2 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00614FE8 add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 00614FEB lea ecx, [esp+0x20]
    W8(c.esp + 0x40u, uint8_t(0x7u));  // 00614FEF mov byte ptr [esp+0x40], 0x07
    CallAt(c, 0x0011D640, 0x00614FF9);  // 00614FF4 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00614FF9 lea ecx, [esp+0x14]
    W32(c.esp + 0x40u, c.esi);  // 00614FFD mov [esp+0x40], esi
    CallAt(c, 0x0011D640, 0x00615006);  // 00615001 call 0x0011D640
    Push(c, 0x82DDA8u);  // 00615006 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0061500B lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00615014);  // 0061500F call 0x0011EB50
    c.eax = c.esp + 0x20u;  // 00615014 lea eax, [esp+0x20]
    Push(c, c.eax);  // 00615018 push eax
    c.ecx = c.esp + 0x20u;  // 00615019 lea ecx, [esp+0x20]
    W32(c.esp + 0x44u, 0x9u);  // 0061501D mov dword ptr [esp+0x44], 0x09
    CallAt(c, 0x00119E50, 0x0061502A);  // 00615025 call 0x00119E50
    Push(c, c.ebp);  // 0061502A push ebp
    Push(c, c.ebp);  // 0061502B push ebp
    c.ecx = c.esp + 0x18u;  // 0061502C lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00615030 push ecx
    Push(c, c.eax);  // 00615031 push eax
    W8(c.esp + 0x50u, uint8_t(0xAu));  // 00615032 mov byte ptr [esp+0x50], 0x0A
    CallAt(c, R32(0x9221CCu), 0x0061503D);  // 00615037 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0061503D add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x14u, c.eax);  // 00615042 mov [esp+0x14], eax
    if (ua == ub) {  // 00615046 jnz 0x0061504C
        W32(c.esp + 0x14u, c.ebp);  // 00615048 mov [esp+0x14], ebp
    }
    c.edx = c.esp + 0x14u;  // 0061504C lea edx, [esp+0x14]
    Push(c, c.edx);  // 00615050 push edx
    Push(c, c.ebx);  // 00615051 push ebx
    CallAt(c, R32(0x922688u), 0x00615058);  // 00615052 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00615058 add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 0061505B lea ecx, [esp+0x20]
    W8(c.esp + 0x40u, uint8_t(0x9u));  // 0061505F mov byte ptr [esp+0x40], 0x09
    CallAt(c, 0x0011D640, 0x00615069);  // 00615064 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00615069 lea ecx, [esp+0x10]
    W32(c.esp + 0x40u, c.esi);  // 0061506D mov [esp+0x40], esi
    CallAt(c, 0x0011D640, 0x00615076);  // 00615071 call 0x0011D640
    Push(c, 0x40000000u);  // 00615076 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x00615080);  // 0061507B call 0x0011E4F0
    c.eax = R32(c.esp + 0x2Cu);  // 00615080 mov eax, [esp+0x2C]
    Push(c, c.ebp);  // 00615084 push ebp
    Push(c, c.eax);  // 00615085 push eax
    CallAt(c, R32(0x922520u), 0x0061508C);  // 00615086 call [0x00922520]
    c.esp = c.esp + 0xCu;  // 0061508C add esp, 0x0C
    c.ebp = c.eax;  // 0061508F mov ebp, eax
    Push(c, 0x7F6000u);  // 00615091 push 0x7F6000
    Push(c, c.ecx);  // 00615096 push ecx
    c.eax = c.esp;  // 00615097 mov eax, esp
    W32(c.esp + 0x30u, c.ebp);  // 00615099 mov [esp+0x30], ebp
    W32(c.esp + 0x28u, c.esp);  // 0061509D mov [esp+0x28], esp
    W32(c.eax, c.ebp);  // 006150A1 mov [eax], ebp
    CallAt(c, 0x0011E750, 0x006150A8);  // 006150A3 call 0x0011E750
    c.ecx = R32(c.esp + 0x34u);  // 006150A8 mov ecx, [esp+0x34]
    Push(c, 0x0u);  // 006150AC push 0x00
    Push(c, c.ecx);  // 006150AE push ecx
    CallAt(c, R32(0x922520u), 0x006150B5);  // 006150AF call [0x00922520]
    c.esp = c.esp + 0x10u;  // 006150B5 add esp, 0x10
    c.edi = c.eax;  // 006150B8 mov edi, eax
    Push(c, 0x7F6000u);  // 006150BA push 0x7F6000
    Push(c, c.ecx);  // 006150BF push ecx
    c.eax = c.esp;  // 006150C0 mov eax, esp
    W32(c.esp + 0x28u, c.edi);  // 006150C2 mov [esp+0x28], edi
    W32(c.esp + 0x34u, c.esp);  // 006150C6 mov [esp+0x34], esp
    W32(c.eax, c.edi);  // 006150CA mov [eax], edi
    CallAt(c, 0x0011E750, 0x006150D1);  // 006150CC call 0x0011E750
    c.esp = c.esp + 0x8u;  // 006150D1 add esp, 0x08
    Push(c, 0x82DDA8u);  // 006150D4 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 006150D9 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006150E2);  // 006150DD call 0x0011EB50
    c.edx = c.esp + 0x2Cu;  // 006150E2 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 006150E6 push edx
    c.ecx = c.esp + 0x2Cu;  // 006150E7 lea ecx, [esp+0x2C]
    W32(c.esp + 0x44u, 0xBu);  // 006150EB mov dword ptr [esp+0x44], 0x0B
    CallAt(c, 0x00119E50, 0x006150F8);  // 006150F3 call 0x00119E50
    Push(c, 0x0u);  // 006150F8 push 0x00
    Push(c, 0x0u);  // 006150FA push 0x00
    c.ecx = c.esp + 0x18u;  // 006150FC lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00615100 push ecx
    Push(c, c.eax);  // 00615101 push eax
    W8(c.esp + 0x50u, uint8_t(0xCu));  // 00615102 mov byte ptr [esp+0x50], 0x0C
    CallAt(c, R32(0x9221CCu), 0x0061510D);  // 00615107 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0061510D add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x14u, c.eax);  // 00615112 mov [esp+0x14], eax
    if (ua == ub) {  // 00615116 jnz 0x00615120
        W32(c.esp + 0x14u, 0x0u);  // 00615118 mov dword ptr [esp+0x14], 0x00
    }
    c.edx = c.esp + 0x14u;  // 00615120 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00615124 push edx
    Push(c, c.ebp);  // 00615125 push ebp
    CallAt(c, R32(0x922688u), 0x0061512C);  // 00615126 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0061512C add esp, 0x08
    c.ecx = c.esp + 0x2Cu;  // 0061512F lea ecx, [esp+0x2C]
    W8(c.esp + 0x40u, uint8_t(0xBu));  // 00615133 mov byte ptr [esp+0x40], 0x0B
    CallAt(c, 0x0011D640, 0x0061513D);  // 00615138 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0061513D lea ecx, [esp+0x10]
    W32(c.esp + 0x40u, c.esi);  // 00615141 mov [esp+0x40], esi
    CallAt(c, 0x0011D640, 0x0061514A);  // 00615145 call 0x0011D640
    Push(c, 0x82DDA8u);  // 0061514A push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0061514F lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00615158);  // 00615153 call 0x0011EB50
    c.eax = c.esp + 0x2Cu;  // 00615158 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 0061515C push eax
    c.ecx = c.esp + 0x24u;  // 0061515D lea ecx, [esp+0x24]
    W32(c.esp + 0x44u, 0xDu);  // 00615161 mov dword ptr [esp+0x44], 0x0D
    CallAt(c, 0x00119E50, 0x0061516E);  // 00615169 call 0x00119E50
    Push(c, 0x0u);  // 0061516E push 0x00
    Push(c, 0x0u);  // 00615170 push 0x00
    c.ecx = c.esp + 0x18u;  // 00615172 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00615176 push ecx
    Push(c, c.eax);  // 00615177 push eax
    W8(c.esp + 0x50u, uint8_t(0xEu));  // 00615178 mov byte ptr [esp+0x50], 0x0E
    CallAt(c, R32(0x9221CCu), 0x00615183);  // 0061517D call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00615183 add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x14u, c.eax);  // 00615188 mov [esp+0x14], eax
    if (ua == ub) {  // 0061518C jnz 0x00615196
        W32(c.esp + 0x14u, 0x0u);  // 0061518E mov dword ptr [esp+0x14], 0x00
    }
    c.edx = c.esp + 0x14u;  // 00615196 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0061519A push edx
    Push(c, c.edi);  // 0061519B push edi
    CallAt(c, R32(0x922688u), 0x006151A2);  // 0061519C call [0x00922688]
    c.esp = c.esp + 0x8u;  // 006151A2 add esp, 0x08
    c.ecx = c.esp + 0x2Cu;  // 006151A5 lea ecx, [esp+0x2C]
    W8(c.esp + 0x40u, uint8_t(0xDu));  // 006151A9 mov byte ptr [esp+0x40], 0x0D
    CallAt(c, 0x0011D640, 0x006151B3);  // 006151AE call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 006151B3 lea ecx, [esp+0x10]
    W32(c.esp + 0x40u, c.esi);  // 006151B7 mov [esp+0x40], esi
    CallAt(c, 0x0011D640, 0x006151C0);  // 006151BB call 0x0011D640
    Push(c, 0x41200000u);  // 006151C0 push 0x41200000
    CallAt(c, 0x0011E4F0, 0x006151CA);  // 006151C5 call 0x0011E4F0
    c.eax = R32(c.esp + 0x34u);  // 006151CA mov eax, [esp+0x34]
    Push(c, 0x0u);  // 006151CE push 0x00
    Push(c, c.eax);  // 006151D0 push eax
    CallAt(c, R32(0x922520u), 0x006151D7);  // 006151D1 call [0x00922520]
    c.esp = c.esp + 0xCu;  // 006151D7 add esp, 0x0C
    Push(c, 0x7F6000u);  // 006151DA push 0x7F6000
    Push(c, c.ecx);  // 006151DF push ecx
    c.ecx = c.esp;  // 006151E0 mov ecx, esp
    W32(c.esp + 0x24u, c.eax);  // 006151E2 mov [esp+0x24], eax
    W32(c.esp + 0x38u, c.esp);  // 006151E6 mov [esp+0x38], esp
    W32(c.ecx, c.eax);  // 006151EA mov [ecx], eax
    CallAt(c, 0x0011E750, 0x006151F1);  // 006151EC call 0x0011E750
    c.ecx = R32(c.esp + 0x3Cu);  // 006151F1 mov ecx, [esp+0x3C]
    Push(c, 0x0u);  // 006151F5 push 0x00
    Push(c, c.ecx);  // 006151F7 push ecx
    CallAt(c, R32(0x922520u), 0x006151FE);  // 006151F8 call [0x00922520]
    c.esp = c.esp + 0x10u;  // 006151FE add esp, 0x10
    Push(c, 0x7F6000u);  // 00615201 push 0x7F6000
    Push(c, c.ecx);  // 00615206 push ecx
    c.ecx = c.esp;  // 00615207 mov ecx, esp
    W32(c.esp + 0x28u, c.eax);  // 00615209 mov [esp+0x28], eax
    W32(c.esp + 0x3Cu, c.esp);  // 0061520D mov [esp+0x3C], esp
    W32(c.ecx, c.eax);  // 00615211 mov [ecx], eax
    CallAt(c, 0x0011E750, 0x00615218);  // 00615213 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 00615218 add esp, 0x08
    Push(c, 0x82DDA8u);  // 0061521B push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 00615220 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00615229);  // 00615224 call 0x0011EB50
    c.edx = c.esp + 0x34u;  // 00615229 lea edx, [esp+0x34]
    Push(c, c.edx);  // 0061522D push edx
    c.ecx = c.esp + 0x20u;  // 0061522E lea ecx, [esp+0x20]
    W32(c.esp + 0x44u, 0xFu);  // 00615232 mov dword ptr [esp+0x44], 0x0F
    CallAt(c, 0x00119E50, 0x0061523F);  // 0061523A call 0x00119E50
    Push(c, 0x0u);  // 0061523F push 0x00
    Push(c, 0x0u);  // 00615241 push 0x00
    c.ecx = c.esp + 0x18u;  // 00615243 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00615247 push ecx
    Push(c, c.eax);  // 00615248 push eax
    W8(c.esp + 0x50u, uint8_t(0x10u));  // 00615249 mov byte ptr [esp+0x50], 0x10
    CallAt(c, R32(0x9221CCu), 0x00615254);  // 0061524E call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00615254 add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x14u, c.eax);  // 00615259 mov [esp+0x14], eax
    if (ua == ub) {  // 0061525D jnz 0x00615267
        W32(c.esp + 0x14u, 0x0u);  // 0061525F mov dword ptr [esp+0x14], 0x00
    }
    c.edx = c.esp + 0x14u;  // 00615267 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0061526B push edx
    Push(c, c.ebp);  // 0061526C push ebp
    CallAt(c, R32(0x922688u), 0x00615273);  // 0061526D call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00615273 add esp, 0x08
    c.ecx = c.esp + 0x34u;  // 00615276 lea ecx, [esp+0x34]
    W8(c.esp + 0x40u, uint8_t(0xFu));  // 0061527A mov byte ptr [esp+0x40], 0x0F
    CallAt(c, 0x0011D640, 0x00615284);  // 0061527F call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00615284 lea ecx, [esp+0x10]
    W32(c.esp + 0x40u, c.esi);  // 00615288 mov [esp+0x40], esi
    CallAt(c, 0x0011D640, 0x00615291);  // 0061528C call 0x0011D640
    Push(c, 0x82DDA8u);  // 00615291 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 00615296 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0061529F);  // 0061529A call 0x0011EB50
    c.eax = c.esp + 0x34u;  // 0061529F lea eax, [esp+0x34]
    Push(c, c.eax);  // 006152A3 push eax
    c.ecx = c.esp + 0x24u;  // 006152A4 lea ecx, [esp+0x24]
    W32(c.esp + 0x44u, 0x11u);  // 006152A8 mov dword ptr [esp+0x44], 0x11
    CallAt(c, 0x00119E50, 0x006152B5);  // 006152B0 call 0x00119E50
    Push(c, 0x0u);  // 006152B5 push 0x00
    Push(c, 0x0u);  // 006152B7 push 0x00
    c.ecx = c.esp + 0x18u;  // 006152B9 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006152BD push ecx
    Push(c, c.eax);  // 006152BE push eax
    W8(c.esp + 0x50u, uint8_t(0x12u));  // 006152BF mov byte ptr [esp+0x50], 0x12
    CallAt(c, R32(0x9221CCu), 0x006152CA);  // 006152C4 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 006152CA add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x14u, c.eax);  // 006152CF mov [esp+0x14], eax
    if (ua == ub) {  // 006152D3 jnz 0x006152DD
        W32(c.esp + 0x14u, 0x0u);  // 006152D5 mov dword ptr [esp+0x14], 0x00
    }
    c.edx = c.esp + 0x14u;  // 006152DD lea edx, [esp+0x14]
    Push(c, c.edx);  // 006152E1 push edx
    Push(c, c.edi);  // 006152E2 push edi
    CallAt(c, R32(0x922688u), 0x006152E9);  // 006152E3 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 006152E9 add esp, 0x08
    c.ecx = c.esp + 0x34u;  // 006152EC lea ecx, [esp+0x34]
    W8(c.esp + 0x40u, uint8_t(0x11u));  // 006152F0 mov byte ptr [esp+0x40], 0x11
    CallAt(c, 0x0011D640, 0x006152FA);  // 006152F5 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 006152FA lea ecx, [esp+0x10]
    W32(c.esp + 0x40u, c.esi);  // 006152FE mov [esp+0x40], esi
    CallAt(c, 0x0011D640, 0x00615307);  // 00615302 call 0x0011D640
    Push(c, 0x41200000u);  // 00615307 push 0x41200000
    CallAt(c, 0x0011E4F0, 0x00615311);  // 0061530C call 0x0011E4F0
    c.eax = R32(c.esp + 0x1Cu);  // 00615311 mov eax, [esp+0x1C]
    Push(c, c.eax);  // 00615315 push eax
    CallAt(c, R32(0x922540u), 0x0061531C);  // 00615316 call [0x00922540]
    Push(c, c.ebx);  // 0061531C push ebx
    CallAt(c, R32(0x922540u), 0x00615323);  // 0061531D call [0x00922540]
    Push(c, c.ebp);  // 00615323 push ebp
    CallAt(c, R32(0x922540u), 0x0061532A);  // 00615324 call [0x00922540]
    Push(c, c.edi);  // 0061532A push edi
    CallAt(c, R32(0x922540u), 0x00615331);  // 0061532B call [0x00922540]
    c.ecx = R32(c.esp + 0x30u);  // 00615331 mov ecx, [esp+0x30]
    Push(c, c.ecx);  // 00615335 push ecx
    CallAt(c, R32(0x922540u), 0x0061533C);  // 00615336 call [0x00922540]
    c.edx = R32(c.esp + 0x38u);  // 0061533C mov edx, [esp+0x38]
    Push(c, c.edx);  // 00615340 push edx
    CallAt(c, R32(0x922540u), 0x00615347);  // 00615341 call [0x00922540]
    c.esp = c.esp + 0x1Cu;  // 00615347 add esp, 0x1C
    Push(c, 0x80F4C4u);  // 0061534A push 0x80F4C4
    c.ecx = c.esp + 0x28u;  // 0061534F lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x00615358);  // 00615353 call 0x0011EB50
    Push(c, 0x0u);  // 00615358 push 0x00
    Push(c, 0x0u);  // 0061535A push 0x00
    Push(c, 0x0u);  // 0061535C push 0x00
    c.eax = c.esp + 0x30u;  // 0061535E lea eax, [esp+0x30]
    Push(c, 0xD786B4Cu);  // 00615362 push 0xD786B4C
    Push(c, c.eax);  // 00615367 push eax
    W32(c.esp + 0x54u, 0x13u);  // 00615368 mov dword ptr [esp+0x54], 0x13
    CallAt(c, R32(0x9221C4u), 0x00615376);  // 00615370 call [0x009221C4]
    Push(c, 0xCu);  // 00615376 push 0x0C
    c.edi = c.eax;  // 00615378 mov edi, eax
    CallAt(c, R32(0x922928u), 0x00615380);  // 0061537A call [0x00922928]
    c.esp = c.esp + 0x18u;  // 00615380 add esp, 0x18
    if (c.eax != 0) {  // 00615385 jz 0x00615399
        W32(c.eax, 0x7F5BA0u);  // 00615387 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x608450u);  // 0061538D mov dword ptr [eax+0x04], 0x608450
        W32(c.eax + 0x8u, c.edi);  // 00615394 mov [eax+0x08], edi
        goto loc_0061539B;  // 00615397 jmp 0x0061539B
    }
    c.eax = 0u;  // 00615399 xor eax, eax
loc_0061539B:
    Push(c, 0x0u);  // 0061539B push 0x00
    Push(c, c.eax);  // 0061539D push eax
    Push(c, c.edi);  // 0061539E push edi
    Push(c, 0x0u);  // 0061539F push 0x00
    Push(c, 0x0u);  // 006153A1 push 0x00
    Push(c, 0x0u);  // 006153A3 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006153AB);  // 006153A5 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006153AB add esp, 0x18
    c.ecx = c.esp + 0x24u;  // 006153AE lea ecx, [esp+0x24]
    W32(c.esp + 0x40u, c.esi);  // 006153B2 mov [esp+0x40], esi
    CallAt(c, 0x0011D640, 0x006153BB);  // 006153B6 call 0x0011D640
    c.ecx = R32(c.esp + 0x38u);  // 006153BB mov ecx, [esp+0x38]
    c.edi = Pop(c);  // 006153BF pop edi
    c.esi = Pop(c);  // 006153C0 pop esi
    c.ebp = Pop(c);  // 006153C1 pop ebp
    W32(c.fs_base, c.ecx);  // 006153C2 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006153C9 pop ebx
    c.esp = c.esp + 0x34u;  // 006153CA add esp, 0x34
    return Ret(c);  // 006153CD ret
}

// BroLvl_piano_lupo_Ev8HawkinsHit_WaitNotify_616C00 (00616C00): a piece of BroLvl_piano_lupo_Ev8HawkinsHit (+0x850); the texts ev8_redshirt_scene_anim, finished spawning, event8E, ev8e_sceneanim_L, ev8e_sceneanim_R, PIA_08b_L, PIA_08b_R; calls ScriptString_FromText, ScriptString_Release, ScrWait_NotifyName, Ent_Call123900, BroLvl_piano_lupo_SetupCutsceneActors, Scr_WaitTill; the script interface's 0x9221A4, 0x922928, 0x92216C, 0x922214, 0x922210, 0x9221C4, 0x922520, 0x922A30, 0x9221E4, 0x922A34, 0x9221EC; an SEH frame
void BroLvl_piano_lupo_Ev8HawkinsHit_WaitNotify_616C00(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00616C00 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00616C06 push 0xFFFFFFFF
    Push(c, 0x3544E4u);  // 00616C08 push 0x3544E4
    Push(c, c.eax);  // 00616C0D push eax
    c.eax = R32(0x921F04u);  // 00616C0E mov eax, [0x00921F04]
    W32(c.fs_base, c.esp);  // 00616C13 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 00616C1A sub esp, 0x10
    ua = c.eax;
    Push(c, c.ebx);  // 00616C1F push ebx
    Push(c, c.ebp);  // 00616C20 push ebp
    Push(c, c.esi);  // 00616C21 push esi
    Push(c, c.edi);  // 00616C22 push edi
    if (ua != 0) {  // 00616C23 jz 0x00616C2A
        c.eax = c.eax + 0x4u;  // 00616C25 add eax, 0x04
        goto loc_00616C2C;  // 00616C28 jmp 0x00616C2C
    }
    c.eax = 0u;  // 00616C2A xor eax, eax
loc_00616C2C:
    c.eax = R32(c.eax);  // 00616C2C mov eax, [eax]
    Push(c, 0x60B1C519u);  // 00616C2E push 0x60B1C519
    Push(c, c.eax);  // 00616C33 push eax
    CallAt(c, R32(0x9221A4u), 0x00616C3A);  // 00616C34 call [0x009221A4]
    c.eax = R32(0x921F04u);  // 00616C3A mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 00616C3F add esp, 0x08
    if (c.eax != 0) {  // 00616C44 jz 0x00616C4B
        c.eax = c.eax + 0x4u;  // 00616C46 add eax, 0x04
        goto loc_00616C4D;  // 00616C49 jmp 0x00616C4D
    }
    c.eax = 0u;  // 00616C4B xor eax, eax
loc_00616C4D:
    c.esi = R32(c.eax);  // 00616C4D mov esi, [eax]
    Push(c, 0xCu);  // 00616C4F push 0x0C
    CallAt(c, R32(0x922928u), 0x00616C57);  // 00616C51 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00616C57 add esp, 0x04
    if (c.eax != 0) {  // 00616C5C jz 0x00616C70
        W32(c.eax, 0x7F5BA0u);  // 00616C5E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x605C20u);  // 00616C64 mov dword ptr [eax+0x04], 0x605C20
        W32(c.eax + 0x8u, c.esi);  // 00616C6B mov [eax+0x08], esi
        goto loc_00616C72;  // 00616C6E jmp 0x00616C72
    }
    c.eax = 0u;  // 00616C70 xor eax, eax
loc_00616C72:
    Push(c, 0x0u);  // 00616C72 push 0x00
    Push(c, c.eax);  // 00616C74 push eax
    Push(c, c.esi);  // 00616C75 push esi
    Push(c, 0x0u);  // 00616C76 push 0x00
    Push(c, 0x0u);  // 00616C78 push 0x00
    Push(c, 0x0u);  // 00616C7A push 0x00
    CallAt(c, R32(0x92216Cu), 0x00616C82);  // 00616C7C call [0x0092216C]
    c.eax = R32(0x921F04u);  // 00616C82 mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x8B8u);  // 00616C87 mov ecx, [eax+0x8B8]
    Push(c, c.ecx);  // 00616C8D push ecx
    CallAt(c, R32(0x922214u), 0x00616C94);  // 00616C8E call [0x00922214]
    c.esp = c.esp + 0x1Cu;  // 00616C94 add esp, 0x1C
    if (c.eax != 0) {  // 00616C99 jz 0x00616CB5
        c.edx = R32(0x921F04u);  // 00616C9B mov edx, [0x00921F04]
        c.eax = R32(c.edx + 0x8B8u);  // 00616CA1 mov eax, [edx+0x8B8]
        Push(c, c.eax);  // 00616CA7 push eax
        CallAt(c, R32(0x922210u), 0x00616CAE);  // 00616CA8 call [0x00922210]
        c.esp = c.esp + 0x4u;  // 00616CAE add esp, 0x04
        if (c.eax != 0) goto loc_00616D28;  // 00616CB3 jnz 0x00616D28
    }
    Push(c, 0x80F72Cu);  // 00616CB5 push 0x80F72C
    c.ecx = c.esp + 0x14u;  // 00616CBA lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00616CC3);  // 00616CBE call 0x0011EB50
    Push(c, 0x0u);  // 00616CC3 push 0x00
    Push(c, 0x0u);  // 00616CC5 push 0x00
    Push(c, 0x0u);  // 00616CC7 push 0x00
    c.eax = c.esp + 0x1Cu;  // 00616CC9 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00616CCD push 0xD786B4C
    Push(c, c.eax);  // 00616CD2 push eax
    W32(c.esp + 0x3Cu, 0x0u);  // 00616CD3 mov dword ptr [esp+0x3C], 0x00
    CallAt(c, R32(0x9221C4u), 0x00616CE1);  // 00616CDB call [0x009221C4]
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 00616CE1 or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 00616CE4 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00616CE7 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 00616CEB mov esi, eax
    W32(c.esp + 0x28u, c.ebp);  // 00616CED mov [esp+0x28], ebp
    CallAt(c, 0x0011D640, 0x00616CF6);  // 00616CF1 call 0x0011D640
    Push(c, 0x0u);  // 00616CF6 push 0x00
    Push(c, c.esi);  // 00616CF8 push esi
    CallAt(c, R32(0x922520u), 0x00616CFF);  // 00616CF9 call [0x00922520]
    c.esp = c.esp + 0x8u;  // 00616CFF add esp, 0x08
    Push(c, 0x7F6000u);  // 00616D02 push 0x7F6000
    Push(c, c.ecx);  // 00616D07 push ecx
    c.esi = c.eax;  // 00616D08 mov esi, eax
    c.eax = c.esp;  // 00616D0A mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00616D0C mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 00616D10 mov [eax], esi
    CallAt(c, 0x0011E750, 0x00616D17);  // 00616D12 call 0x0011E750
    c.ecx = R32(0x921F04u);  // 00616D17 mov ecx, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 00616D1D add esp, 0x08
    W32(c.ecx + 0x8B8u, c.esi);  // 00616D20 mov [ecx+0x8B8], esi
    goto loc_00616D2B;  // 00616D26 jmp 0x00616D2B
loc_00616D28:
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 00616D28 or ebp, 0xFFFFFFFF
loc_00616D2B:
    c.edx = R32(0x921F04u);  // 00616D2B mov edx, [0x00921F04]
    c.esi = R32(c.edx + 0x8B8u);  // 00616D31 mov esi, [edx+0x8B8]
    Push(c, 0xCu);  // 00616D37 push 0x0C
    CallAt(c, R32(0x922928u), 0x00616D3F);  // 00616D39 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00616D3F add esp, 0x04
    if (c.eax != 0) {  // 00616D44 jz 0x00616D58
        W32(c.eax, 0x7F5BA0u);  // 00616D46 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x606FF0u);  // 00616D4C mov dword ptr [eax+0x04], 0x606FF0
        W32(c.eax + 0x8u, c.esi);  // 00616D53 mov [eax+0x08], esi
        goto loc_00616D5A;  // 00616D56 jmp 0x00616D5A
    }
    c.eax = 0u;  // 00616D58 xor eax, eax
loc_00616D5A:
    Push(c, 0x0u);  // 00616D5A push 0x00
    Push(c, c.eax);  // 00616D5C push eax
    Push(c, c.esi);  // 00616D5D push esi
    Push(c, 0x0u);  // 00616D5E push 0x00
    Push(c, 0x0u);  // 00616D60 push 0x00
    Push(c, 0x0u);  // 00616D62 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00616D6A);  // 00616D64 call [0x0092216C]
    c.eax = R32(0x921F04u);  // 00616D6A mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 00616D6F add esp, 0x18
    if (c.eax != 0) {  // 00616D74 jz 0x00616D7B
        c.eax = c.eax + 0x4u;  // 00616D76 add eax, 0x04
        goto loc_00616D7D;  // 00616D79 jmp 0x00616D7D
    }
    c.eax = 0u;  // 00616D7B xor eax, eax
loc_00616D7D:
    LoadSS(c, 0, R32(0x83EB20u));  // 00616D7D movss xmm0, dword ptr [0x0083EB20]
    c.esi = R32(c.eax);  // 00616D85 mov esi, [eax]
    Push(c, 0x14u);  // 00616D87 push 0x14
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00616D89 movss [esp+0x14], xmm0
    CallAt(c, R32(0x922928u), 0x00616D95);  // 00616D8F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00616D95 add esp, 0x04
    if (c.eax != 0) {  // 00616D9A jz 0x00616DB9
        c.ecx = R32(c.esp + 0x10u);  // 00616D9C mov ecx, [esp+0x10]
        W32(c.eax, 0x7F4BE4u);  // 00616DA0 mov dword ptr [eax], 0x7F4BE4
        W32(c.eax + 0x4u, 0x148CE0u);  // 00616DA6 mov dword ptr [eax+0x04], 0x148CE0
        W32(c.eax + 0x8u, c.esi);  // 00616DAD mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 00616DB0 mov [eax+0x0C], ecx
        W8(c.eax + 0x10u, uint8_t(0x1u));  // 00616DB3 mov byte ptr [eax+0x10], 0x01
        goto loc_00616DBB;  // 00616DB7 jmp 0x00616DBB
    }
    c.eax = 0u;  // 00616DB9 xor eax, eax
loc_00616DBB:
    Push(c, 0x0u);  // 00616DBB push 0x00
    Push(c, c.eax);  // 00616DBD push eax
    Push(c, c.esi);  // 00616DBE push esi
    Push(c, 0x0u);  // 00616DBF push 0x00
    Push(c, 0x0u);  // 00616DC1 push 0x00
    Push(c, 0x0u);  // 00616DC3 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00616DCB);  // 00616DC5 call [0x0092216C]
    c.eax = R32(0x921F04u);  // 00616DCB mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 00616DD0 add esp, 0x18
    if (c.eax != 0) {  // 00616DD5 jz 0x00616DDC
        c.eax = c.eax + 0x4u;  // 00616DD7 add eax, 0x04
        goto loc_00616DDE;  // 00616DDA jmp 0x00616DDE
    }
    c.eax = 0u;  // 00616DDC xor eax, eax
loc_00616DDE:
    c.eax = R32(c.eax);  // 00616DDE mov eax, [eax]
    Push(c, 0x68B01FE4u);  // 00616DE0 push 0x68B01FE4
    Push(c, c.eax);  // 00616DE5 push eax
    CallAt(c, R32(0x9221A4u), 0x00616DEC);  // 00616DE6 call [0x009221A4]
    LoadSS(c, 0, R32(0x83EB20u));  // 00616DEC movss xmm0, dword ptr [0x0083EB20]
    LoadSS(c, 1, R32(0x83EFCCu));  // 00616DF4 movss xmm1, dword ptr [0x0083EFCC]
    c.esp = c.esp + 0x4u;  // 00616DFC add esp, 0x04
    c.eax = c.esp;  // 00616DFF mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 00616E01 movss [eax], xmm0
    c.xmm[0] = X86Xmm{};  // 00616E05 xorps xmm0, xmm0
    W32(c.esp + 0x14u, c.esp);  // 00616E08 mov [esp+0x14], esp
    c.esp = c.esp - 0xCu;  // 00616E0C sub esp, 0x0C
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00616E0F movss [esp+0x24], xmm0
    c.eax = R32(c.esp + 0x24u);  // 00616E15 mov eax, [esp+0x24]
    c.edx = c.esp;  // 00616E19 mov edx, esp
    W32(c.edx, c.eax);  // 00616E1B mov [edx], eax
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 00616E1D movss [esp+0x28], xmm1
    c.ecx = R32(c.esp + 0x28u);  // 00616E23 mov ecx, [esp+0x28]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00616E27 movss [esp+0x2C], xmm0
    c.eax = R32(c.esp + 0x2Cu);  // 00616E2D mov eax, [esp+0x2C]
    W32(c.edx + 0x4u, c.ecx);  // 00616E31 mov [edx+0x04], ecx
    Push(c, c.ecx);  // 00616E34 push ecx
    c.ecx = R32(0x921F18u);  // 00616E35 mov ecx, [0x00921F18]
    W32(c.edx + 0x8u, c.eax);  // 00616E3B mov [edx+0x08], eax
    c.eax = c.esp;  // 00616E3E mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00616E40 mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 00616E44 mov [eax], ecx
    CallAt(c, 0x00128EF0, 0x00616E4B);  // 00616E46 call 0x00128EF0
    c.esp = c.esp + 0x10u;  // 00616E4B add esp, 0x10
    c.eax = c.esp;  // 00616E4E mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00616E50 mov [esp+0x14], esp
    Push(c, c.ecx);  // 00616E54 push ecx
    W8(c.eax, uint8_t(0x1u));  // 00616E55 mov byte ptr [eax], 0x01
    c.eax = c.esp;  // 00616E58 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00616E5A mov [esp+0x18], esp
    W32(c.eax, 0x1u);  // 00616E5E mov dword ptr [eax], 0x01
    CallAt(c, 0x00613190, 0x00616E69);  // 00616E64 call 0x00613190
    c.esp = c.esp + 0x8u;  // 00616E69 add esp, 0x08
    Push(c, 0x80F724u);  // 00616E6C push 0x80F724
    c.ecx = c.esp + 0x14u;  // 00616E71 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00616E7A);  // 00616E75 call 0x0011EB50
    c.eax = R32(c.esp + 0x10u);  // 00616E7A mov eax, [esp+0x10]
    ua = c.eax;
    W32(c.esp + 0x28u, 0x1u);  // 00616E80 mov dword ptr [esp+0x28], 0x01
    if (ua != 0) {  // 00616E88 jz 0x00616E8F
        c.eax = c.eax + 0x6u;  // 00616E8A add eax, 0x06
        goto loc_00616E91;  // 00616E8D jmp 0x00616E91
    }
    c.eax = 0u;  // 00616E8F xor eax, eax
loc_00616E91:
    Push(c, 0x1u);  // 00616E91 push 0x01
    Push(c, 0x3F000000u);  // 00616E93 push 0x3F000000
    Push(c, 0x3F000000u);  // 00616E98 push 0x3F000000
    Push(c, 0x5B1AF321u);  // 00616E9D push 0x5B1AF321
    Push(c, c.eax);  // 00616EA2 push eax
    CallAt(c, R32(0x922A30u), 0x00616EA9);  // 00616EA3 call [0x00922A30]
    c.esp = c.esp + 0x14u;  // 00616EA9 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00616EAC lea ecx, [esp+0x10]
    c.ebx = c.eax;  // 00616EB0 mov ebx, eax
    W32(c.esp + 0x28u, c.ebp);  // 00616EB2 mov [esp+0x28], ebp
    CallAt(c, 0x0011D640, 0x00616EBB);  // 00616EB6 call 0x0011D640
    c.eax = R32(0x921F04u);  // 00616EBB mov eax, [0x00921F04]
    if (c.eax != 0) {  // 00616EC2 jz 0x00616EC9
        c.ecx = c.eax + 0x4u;  // 00616EC4 lea ecx, [eax+0x04]
        goto loc_00616ECB;  // 00616EC7 jmp 0x00616ECB
    }
    c.ecx = 0u;  // 00616EC9 xor ecx, ecx
loc_00616ECB:
    c.edx = R32(c.ecx);  // 00616ECB mov edx, [ecx]
    c.eax = 0x5B1AF321u;  // 00616ECD mov eax, 0x5B1AF321
    Push(c, c.eax);  // 00616ED2 push eax
    Push(c, c.ecx);  // 00616ED3 push ecx
    c.eax = c.esp;  // 00616ED4 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00616ED6 mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 00616EDA mov [eax], edx
    CallAt(c, 0x0011E570, 0x00616EE1);  // 00616EDC call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00616EE1 add esp, 0x08
    Push(c, 0x80F710u);  // 00616EE4 push 0x80F710
    c.ecx = c.esp + 0x14u;  // 00616EE9 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00616EF2);  // 00616EED call 0x0011EB50
    Push(c, 0x0u);  // 00616EF2 push 0x00
    Push(c, 0x0u);  // 00616EF4 push 0x00
    Push(c, 0x0u);  // 00616EF6 push 0x00
    c.eax = c.esp + 0x1Cu;  // 00616EF8 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00616EFC push 0xD786B4C
    Push(c, c.eax);  // 00616F01 push eax
    W32(c.esp + 0x3Cu, 0x2u);  // 00616F02 mov dword ptr [esp+0x3C], 0x02
    CallAt(c, R32(0x9221C4u), 0x00616F10);  // 00616F0A call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00616F10 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00616F13 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 00616F17 mov esi, eax
    W32(c.esp + 0x28u, c.ebp);  // 00616F19 mov [esp+0x28], ebp
    CallAt(c, 0x0011D640, 0x00616F22);  // 00616F1D call 0x0011D640
    Push(c, 0x80F6FCu);  // 00616F22 push 0x80F6FC
    c.ecx = c.esp + 0x14u;  // 00616F27 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00616F30);  // 00616F2B call 0x0011EB50
    Push(c, 0x0u);  // 00616F30 push 0x00
    Push(c, 0x0u);  // 00616F32 push 0x00
    Push(c, 0x0u);  // 00616F34 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 00616F36 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00616F3A push 0xD786B4C
    Push(c, c.ecx);  // 00616F3F push ecx
    W32(c.esp + 0x3Cu, 0x3u);  // 00616F40 mov dword ptr [esp+0x3C], 0x03
    CallAt(c, R32(0x9221C4u), 0x00616F4E);  // 00616F48 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00616F4E add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00616F51 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 00616F55 mov edi, eax
    W32(c.esp + 0x28u, c.ebp);  // 00616F57 mov [esp+0x28], ebp
    CallAt(c, 0x0011D640, 0x00616F60);  // 00616F5B call 0x0011D640
    Push(c, 0x80F6F0u);  // 00616F60 push 0x80F6F0
    c.ecx = c.esp + 0x14u;  // 00616F65 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00616F6E);  // 00616F69 call 0x0011EB50
    Push(c, 0x0u);  // 00616F6E push 0x00
    Push(c, 0x0u);  // 00616F70 push 0x00
    Push(c, 0x25635B90u);  // 00616F72 push 0x25635B90
    c.edx = c.esp + 0x1Cu;  // 00616F77 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00616F7B push edx
    Push(c, c.esi);  // 00616F7C push esi
    W32(c.esp + 0x3Cu, 0x4u);  // 00616F7D mov dword ptr [esp+0x3C], 0x04
    CallAt(c, R32(0x9221E4u), 0x00616F8B);  // 00616F85 call [0x009221E4]
    c.esp = c.esp + 0x14u;  // 00616F8B add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00616F8E lea ecx, [esp+0x10]
    c.ebp = c.eax;  // 00616F92 mov ebp, eax
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 00616F94 mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00616FA1);  // 00616F9C call 0x0011D640
    c.eax = 0x25635B90u;  // 00616FA1 mov eax, 0x25635B90
    Push(c, c.eax);  // 00616FA6 push eax
    Push(c, c.ecx);  // 00616FA7 push ecx
    c.eax = c.esp;  // 00616FA8 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00616FAA mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 00616FAE mov [eax], esi
    CallAt(c, 0x0011E570, 0x00616FB5);  // 00616FB0 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00616FB5 add esp, 0x08
    Push(c, 0x80F6E4u);  // 00616FB8 push 0x80F6E4
    c.ecx = c.esp + 0x14u;  // 00616FBD lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00616FC6);  // 00616FC1 call 0x0011EB50
    Push(c, 0x0u);  // 00616FC6 push 0x00
    Push(c, 0x0u);  // 00616FC8 push 0x00
    Push(c, 0x25635B90u);  // 00616FCA push 0x25635B90
    c.eax = c.esp + 0x1Cu;  // 00616FCF lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00616FD3 push eax
    Push(c, c.edi);  // 00616FD4 push edi
    W32(c.esp + 0x3Cu, 0x5u);  // 00616FD5 mov dword ptr [esp+0x3C], 0x05
    CallAt(c, R32(0x9221E4u), 0x00616FE3);  // 00616FDD call [0x009221E4]
    c.esp = c.esp + 0x14u;  // 00616FE3 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00616FE6 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 00616FEA mov esi, eax
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 00616FEC mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00616FF9);  // 00616FF4 call 0x0011D640
    c.eax = 0x25635B90u;  // 00616FF9 mov eax, 0x25635B90
    Push(c, c.eax);  // 00616FFE push eax
    Push(c, c.ecx);  // 00616FFF push ecx
    c.eax = c.esp;  // 00617000 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00617002 mov [esp+0x18], esp
    W32(c.eax, c.edi);  // 00617006 mov [eax], edi
    CallAt(c, 0x0011E570, 0x0061700D);  // 00617008 call 0x0011E570
    Push(c, 0x0u);  // 0061700D push 0x00
    Push(c, 0xF95C2FCFu);  // 0061700F push 0xF95C2FCF
    Push(c, c.ebx);  // 00617014 push ebx
    CallAt(c, R32(0x922A34u), 0x0061701B);  // 00617015 call [0x00922A34]
    Push(c, c.ebp);  // 0061701B push ebp
    CallAt(c, R32(0x9221ECu), 0x00617022);  // 0061701C call [0x009221EC]
    Push(c, c.esi);  // 00617022 push esi
    CallAt(c, R32(0x9221ECu), 0x00617029);  // 00617023 call [0x009221EC]
    c.eax = R32(0x921F04u);  // 00617029 mov eax, [0x00921F04]
    c.esp = c.esp + 0x1Cu;  // 0061702E add esp, 0x1C
    if (c.eax != 0) {  // 00617033 jz 0x0061703A
        c.ecx = c.eax + 0x4u;  // 00617035 lea ecx, [eax+0x04]
        goto loc_0061703C;  // 00617038 jmp 0x0061703C
    }
    c.ecx = 0u;  // 0061703A xor ecx, ecx
loc_0061703C:
    c.eax = 0xF95C2FCFu;  // 0061703C mov eax, 0xF95C2FCF
    Push(c, c.eax);  // 00617041 push eax
    Push(c, c.ecx);  // 00617042 push ecx
    c.ecx = R32(c.ecx);  // 00617043 mov ecx, [ecx]
    c.eax = c.esp;  // 00617045 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00617047 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 0061704B mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00617052);  // 0061704D call 0x0011E570
    c.eax = R32(0x921F04u);  // 00617052 mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 00617057 add esp, 0x08
    if (c.eax != 0) {  // 0061705C jz 0x00617063
        c.eax = c.eax + 0x4u;  // 0061705E add eax, 0x04
        goto loc_00617065;  // 00617061 jmp 0x00617065
    }
    c.eax = 0u;  // 00617063 xor eax, eax
loc_00617065:
    LoadSS(c, 0, R32(0x83EB20u));  // 00617065 movss xmm0, dword ptr [0x0083EB20]
    c.esi = R32(c.eax);  // 0061706D mov esi, [eax]
    Push(c, 0x14u);  // 0061706F push 0x14
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00617071 movss [esp+0x14], xmm0
    CallAt(c, R32(0x922928u), 0x0061707D);  // 00617077 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0061707D add esp, 0x04
    if (c.eax != 0) {  // 00617082 jz 0x006170A1
        c.edx = R32(c.esp + 0x10u);  // 00617084 mov edx, [esp+0x10]
        W32(c.eax, 0x7F4BE4u);  // 00617088 mov dword ptr [eax], 0x7F4BE4
        W32(c.eax + 0x4u, 0x148CE0u);  // 0061708E mov dword ptr [eax+0x04], 0x148CE0
        W32(c.eax + 0x8u, c.esi);  // 00617095 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edx);  // 00617098 mov [eax+0x0C], edx
        W8(c.eax + 0x10u, uint8_t(0x0u));  // 0061709B mov byte ptr [eax+0x10], 0x00
        goto loc_006170A3;  // 0061709F jmp 0x006170A3
    }
    c.eax = 0u;  // 006170A1 xor eax, eax
loc_006170A3:
    Push(c, 0x0u);  // 006170A3 push 0x00
    Push(c, c.eax);  // 006170A5 push eax
    Push(c, c.esi);  // 006170A6 push esi
    Push(c, 0x0u);  // 006170A7 push 0x00
    Push(c, 0x0u);  // 006170A9 push 0x00
    Push(c, 0x0u);  // 006170AB push 0x00
    CallAt(c, R32(0x92216Cu), 0x006170B3);  // 006170AD call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 006170B3 add esp, 0x14
    c.eax = c.esp;  // 006170B6 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 006170B8 mov [esp+0x14], esp
    Push(c, c.ecx);  // 006170BC push ecx
    W8(c.eax, uint8_t(0x1u));  // 006170BD mov byte ptr [eax], 0x01
    c.eax = c.esp;  // 006170C0 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 006170C2 mov [esp+0x18], esp
    W32(c.eax, 0x0u);  // 006170C6 mov dword ptr [eax], 0x00
    CallAt(c, 0x00613190, 0x006170D1);  // 006170CC call 0x00613190
    c.ecx = R32(c.esp + 0x28u);  // 006170D1 mov ecx, [esp+0x28]
    c.esp = c.esp + 0x8u;  // 006170D5 add esp, 0x08
    c.edi = Pop(c);  // 006170D8 pop edi
    c.esi = Pop(c);  // 006170D9 pop esi
    c.ebp = Pop(c);  // 006170DA pop ebp
    W32(c.fs_base, c.ecx);  // 006170DB mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006170E2 pop ebx
    c.esp = c.esp + 0x1Cu;  // 006170E3 add esp, 0x1C
    return Ret(c);  // 006170E6 ret
}

// BroLvl_piano_lupo_Ev1Redshirts_WaitLoop_61BED0 (0061BED0): a piece of BroLvl_piano_lupo_Ev1Redshirts (+0xBD0); the texts ev2_yeller_1, ev2_yeller_2, ev2_yeller_3, ev2_yeller_4, ev2_yeller_5, ev2_yeller_6, GEN_SPD_GOMEZ_05, GEN_SPD_GOMEZ_06, GEN_SPD_GOMEZ_03, GEN_SPD_GOMEZ_09, GEN_SPD_GOMEZ_10, GEN_SPD_JPSTEW_04, GEN_SPD_JPSTEW_06, GEN_SPD_JPSTEW_10, GEN_SPD_MENVILLE_03, GEN_SPD_MENVILLE_10, GEN_SPD_NORTH_03, GEN_SPD_RMCALL_04, GEN_SPD_RMCALL_09, GEN_SPD_RMCALL_10, GEN_SPD_TATASCIORE_03, GEN_SPD_TATASCIORE_10, GEN_SPD_TATASCIORE_04, GEN_SPD_YURI_05, GEN_TAC_MENVILLE_03, GEN_ENE_JPSTEW_11, GEN_ENE_NORTH_11, GEN_INA_CUNNINGHAM_01, GEN_INA_CUNNINGHAM_02, GEN_INA_JPSTEW_02, GEN_INA_MENVILLE_02, GEN_INA_NORTH_02, GEN_INA_NORTH_01, GEN_INA_TATASCIORE_02, GEN_INA_TATASCIORE_01, GEN_INA_YURI_02, GEN_INA_YURI_01, GEN_MVT_CUNNINGHAM_03, GEN_MVT_CUNNINGHAM_06, GEN_MVT_CUNNINGHAM_08, GEN_MVT_GOMEZ_03, GEN_MVT_GOMEZ_02, GEN_MVT_GOMEZ_04, GEN_MVT_GOMEZ_06, GEN_MVT_GOMEZ_08, GEN_MVT_JPSTEW_04, GEN_MVT_JPSTEW_06, GEN_MVT_JPSTEW_08, GEN_MVT_MENVILLE_02, GEN_MVT_MENVILLE_03, GEN_MVT_MENVILLE_04, GEN_MVT_MENVILLE_06, GEN_MVT_MENVILLE_08, GEN_MVT_NORTH_03, GEN_MVT_NORTH_04, GEN_MVT_RMCALL_06, GEN_MVT_RMCALL_04, GEN_MVT_RMCALL_08, GEN_MVT_TATASCIORE_03, GEN_MVT_TATASCIORE_02, GEN_MVT_TATASCIORE_04, GEN_MVT_TATASCIORE_05, GEN_MVT_TATASCIORE_06, GEN_MVT_TATASCIORE_07, GEN_MVT_TATASCIORE_08, GEN_MVT_YURI_02, GEN_MVT_YURI_03, GEN_MVT_YURI_04, GEN_MVT_YURI_06, GEN_SPD_JPSTEW_05; calls ScriptString_FromText, DynArray_Resize, ScriptString_Release, Scr_Wait, ScriptString_FromRep, ScriptString_SetText; the script interface's 0x922188, 0x9221C4, 0x92222C, 0x92220C, 0x922238; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_piano_lupo_Ev1Redshirts_WaitLoop_61BED0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 0061BED0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0061BED6 push 0xFFFFFFFF
    Push(c, 0x354A36u);  // 0061BED8 push 0x354A36
    Push(c, c.eax);  // 0061BEDD push eax
    c.eax = R32(0x921F04u);  // 0061BEDE mov eax, [0x00921F04]
    W32(c.fs_base, c.esp);  // 0061BEE3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0061BEEA sub esp, 0x0C
    Push(c, c.ebp);  // 0061BEED push ebp
    Push(c, c.esi);  // 0061BEEE push esi
    Push(c, c.edi);  // 0061BEEF push edi
    c.edi = 0u;  // 0061BEF0 xor edi, edi
    if (c.eax != c.edi) {  // 0061BEF4 jz 0x0061BEFB
        c.eax = c.eax + 0x4u;  // 0061BEF6 add eax, 0x04
        goto loc_0061BEFD;  // 0061BEF9 jmp 0x0061BEFD
    }
    c.eax = 0u;  // 0061BEFB xor eax, eax
loc_0061BEFD:
    c.eax = R32(c.eax);  // 0061BEFD mov eax, [eax]
    Push(c, 0x8D6E0F41u);  // 0061BEFF push 0x8D6E0F41
    Push(c, c.eax);  // 0061BF04 push eax
    CallAt(c, R32(0x922188u), 0x0061BF0B);  // 0061BF05 call [0x00922188]
    c.ebp = 0u;  // 0061BF0B xor ebp, ebp
    c.esp = c.esp + 0x8u;  // 0061BF0D add esp, 0x08
    W32(c.esp + 0xCu, c.ebp);  // 0061BF10 mov [esp+0x0C], ebp
    W32(c.esp + 0x10u, c.edi);  // 0061BF14 mov [esp+0x10], edi
    W32(c.esp + 0x14u, c.edi);  // 0061BF18 mov [esp+0x14], edi
    c.eax = R32(c.esp + 0x2Cu);  // 0061BF1C mov eax, [esp+0x2C]
    ua = c.eax; ub = 0x1u;
    W32(c.esp + 0x20u, c.edi);  // 0061BF23 mov [esp+0x20], edi
    if (ua == ub) {  // 0061BF27 jnz 0x0061BFE8
        Push(c, 0x8100B4u);  // 0061BF2D push 0x8100B4
        c.ecx = c.esp + 0x30u;  // 0061BF32 lea ecx, [esp+0x30]
        CallAt(c, 0x0011EB50, 0x0061BF3B);  // 0061BF36 call 0x0011EB50
        Push(c, c.edi);  // 0061BF3B push edi
        Push(c, c.edi);  // 0061BF3C push edi
        Push(c, c.edi);  // 0061BF3D push edi
        c.eax = c.esp + 0x38u;  // 0061BF3E lea eax, [esp+0x38]
        Push(c, 0xD786B4Cu);  // 0061BF42 push 0xD786B4C
        Push(c, c.eax);  // 0061BF47 push eax
        W8(c.esp + 0x34u, uint8_t(0x1u));  // 0061BF48 mov byte ptr [esp+0x34], 0x01
        CallAt(c, R32(0x9221C4u), 0x0061BF53);  // 0061BF4D call [0x009221C4]
        c.esp = c.esp + 0x14u;  // 0061BF53 add esp, 0x14
        Push(c, 0x4u);  // 0061BF56 push 0x04
        Push(c, 0x1u);  // 0061BF58 push 0x01
        c.ecx = c.esp + 0x14u;  // 0061BF5A lea ecx, [esp+0x14]
        c.esi = c.eax;  // 0061BF5E mov esi, eax
        CallAt(c, 0x00015A90, 0x0061BF65);  // 0061BF60 call 0x00015A90
        c.ebp = R32(c.esp + 0xCu);  // 0061BF65 mov ebp, [esp+0x0C]
        c.ecx = c.esp + 0x2Cu;  // 0061BF69 lea ecx, [esp+0x2C]
        W32(c.ebp, c.esi);  // 0061BF6D mov [ebp], esi
        W8(c.esp + 0x20u, uint8_t(0x0u));  // 0061BF70 mov byte ptr [esp+0x20], 0x00
        CallAt(c, 0x0011D640, 0x0061BF7A);  // 0061BF75 call 0x0011D640
        Push(c, 0x8100A4u);  // 0061BF7A push 0x8100A4
        c.ecx = c.esp + 0x30u;  // 0061BF7F lea ecx, [esp+0x30]
        CallAt(c, 0x0011EB50, 0x0061BF88);  // 0061BF83 call 0x0011EB50
        Push(c, c.edi);  // 0061BF88 push edi
        Push(c, c.edi);  // 0061BF89 push edi
        Push(c, c.edi);  // 0061BF8A push edi
        c.ecx = c.esp + 0x38u;  // 0061BF8B lea ecx, [esp+0x38]
        Push(c, 0xD786B4Cu);  // 0061BF8F push 0xD786B4C
        Push(c, c.ecx);  // 0061BF94 push ecx
        W8(c.esp + 0x34u, uint8_t(0x2u));  // 0061BF95 mov byte ptr [esp+0x34], 0x02
        CallAt(c, R32(0x9221C4u), 0x0061BFA0);  // 0061BF9A call [0x009221C4]
        c.esi = c.eax;  // 0061BFA0 mov esi, eax
        c.eax = R32(c.esp + 0x28u);  // 0061BFA2 mov eax, [esp+0x28]
        c.esp = c.esp + 0x14u;  // 0061BFA6 add esp, 0x14
        if (c.eax <= 0x1u) {  // 0061BFAC jnbe 0x0061BFBF
            Push(c, 0x5u);  // 0061BFAE push 0x05
            Push(c, 0x2u);  // 0061BFB0 push 0x02
            c.ecx = c.esp + 0x14u;  // 0061BFB2 lea ecx, [esp+0x14]
            CallAt(c, 0x00015A90, 0x0061BFBB);  // 0061BFB6 call 0x00015A90
            c.ebp = R32(c.esp + 0xCu);  // 0061BFBB mov ebp, [esp+0x0C]
        }
        c.ecx = c.esp + 0x2Cu;  // 0061BFBF lea ecx, [esp+0x2C]
        W32(c.ebp + 0x4u, c.esi);  // 0061BFC3 mov [ebp+0x04], esi
        W8(c.esp + 0x20u, uint8_t(0x0u));  // 0061BFC6 mov byte ptr [esp+0x20], 0x00
        CallAt(c, 0x0011D640, 0x0061BFD0);  // 0061BFCB call 0x0011D640
        Push(c, 0x810094u);  // 0061BFD0 push 0x810094
        c.ecx = c.esp + 0x30u;  // 0061BFD5 lea ecx, [esp+0x30]
        CallAt(c, 0x0011EB50, 0x0061BFDE);  // 0061BFD9 call 0x0011EB50
        W8(c.esp + 0x20u, uint8_t(0x3u));  // 0061BFDE mov byte ptr [esp+0x20], 0x03
        goto loc_0061C0A7;  // 0061BFE3 jmp 0x0061C0A7
    }
    if (c.eax != 0x2u) goto loc_0061C0EA;  // 0061BFEB jnz 0x0061C0EA
    Push(c, 0x810084u);  // 0061BFF1 push 0x810084
    c.ecx = c.esp + 0x30u;  // 0061BFF6 lea ecx, [esp+0x30]
    CallAt(c, 0x0011EB50, 0x0061BFFF);  // 0061BFFA call 0x0011EB50
    Push(c, c.edi);  // 0061BFFF push edi
    Push(c, c.edi);  // 0061C000 push edi
    Push(c, c.edi);  // 0061C001 push edi
    c.eax = c.esp + 0x38u;  // 0061C002 lea eax, [esp+0x38]
    Push(c, 0xD786B4Cu);  // 0061C006 push 0xD786B4C
    Push(c, c.eax);  // 0061C00B push eax
    W8(c.esp + 0x34u, uint8_t(0x4u));  // 0061C00C mov byte ptr [esp+0x34], 0x04
    CallAt(c, R32(0x9221C4u), 0x0061C017);  // 0061C011 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0061C017 add esp, 0x14
    Push(c, 0x4u);  // 0061C01A push 0x04
    Push(c, 0x1u);  // 0061C01C push 0x01
    c.ecx = c.esp + 0x14u;  // 0061C01E lea ecx, [esp+0x14]
    c.esi = c.eax;  // 0061C022 mov esi, eax
    CallAt(c, 0x00015A90, 0x0061C029);  // 0061C024 call 0x00015A90
    c.ebp = R32(c.esp + 0xCu);  // 0061C029 mov ebp, [esp+0x0C]
    c.ecx = c.esp + 0x2Cu;  // 0061C02D lea ecx, [esp+0x2C]
    W32(c.ebp, c.esi);  // 0061C031 mov [ebp], esi
    W8(c.esp + 0x20u, uint8_t(0x0u));  // 0061C034 mov byte ptr [esp+0x20], 0x00
    CallAt(c, 0x0011D640, 0x0061C03E);  // 0061C039 call 0x0011D640
    Push(c, 0x810074u);  // 0061C03E push 0x810074
    c.ecx = c.esp + 0x30u;  // 0061C043 lea ecx, [esp+0x30]
    CallAt(c, 0x0011EB50, 0x0061C04C);  // 0061C047 call 0x0011EB50
    Push(c, c.edi);  // 0061C04C push edi
    Push(c, c.edi);  // 0061C04D push edi
    Push(c, c.edi);  // 0061C04E push edi
    c.ecx = c.esp + 0x38u;  // 0061C04F lea ecx, [esp+0x38]
    Push(c, 0xD786B4Cu);  // 0061C053 push 0xD786B4C
    Push(c, c.ecx);  // 0061C058 push ecx
    W8(c.esp + 0x34u, uint8_t(0x5u));  // 0061C059 mov byte ptr [esp+0x34], 0x05
    CallAt(c, R32(0x9221C4u), 0x0061C064);  // 0061C05E call [0x009221C4]
    c.esi = c.eax;  // 0061C064 mov esi, eax
    c.eax = R32(c.esp + 0x28u);  // 0061C066 mov eax, [esp+0x28]
    c.esp = c.esp + 0x14u;  // 0061C06A add esp, 0x14
    if (c.eax <= 0x1u) {  // 0061C070 jnbe 0x0061C083
        Push(c, 0x5u);  // 0061C072 push 0x05
        Push(c, 0x2u);  // 0061C074 push 0x02
        c.ecx = c.esp + 0x14u;  // 0061C076 lea ecx, [esp+0x14]
        CallAt(c, 0x00015A90, 0x0061C07F);  // 0061C07A call 0x00015A90
        c.ebp = R32(c.esp + 0xCu);  // 0061C07F mov ebp, [esp+0x0C]
    }
    c.ecx = c.esp + 0x2Cu;  // 0061C083 lea ecx, [esp+0x2C]
    W32(c.ebp + 0x4u, c.esi);  // 0061C087 mov [ebp+0x04], esi
    W8(c.esp + 0x20u, uint8_t(0x0u));  // 0061C08A mov byte ptr [esp+0x20], 0x00
    CallAt(c, 0x0011D640, 0x0061C094);  // 0061C08F call 0x0011D640
    Push(c, 0x810064u);  // 0061C094 push 0x810064
    c.ecx = c.esp + 0x30u;  // 0061C099 lea ecx, [esp+0x30]
    CallAt(c, 0x0011EB50, 0x0061C0A2);  // 0061C09D call 0x0011EB50
    W8(c.esp + 0x20u, uint8_t(0x6u));  // 0061C0A2 mov byte ptr [esp+0x20], 0x06
loc_0061C0A7:
    Push(c, c.edi);  // 0061C0A7 push edi
    Push(c, c.edi);  // 0061C0A8 push edi
    Push(c, c.edi);  // 0061C0A9 push edi
    c.edx = c.esp + 0x38u;  // 0061C0AA lea edx, [esp+0x38]
    Push(c, 0xD786B4Cu);  // 0061C0AE push 0xD786B4C
    Push(c, c.edx);  // 0061C0B3 push edx
    CallAt(c, R32(0x9221C4u), 0x0061C0BA);  // 0061C0B4 call [0x009221C4]
    c.esi = c.eax;  // 0061C0BA mov esi, eax
    c.eax = R32(c.esp + 0x28u);  // 0061C0BC mov eax, [esp+0x28]
    c.esp = c.esp + 0x14u;  // 0061C0C0 add esp, 0x14
    if (c.eax <= 0x2u) {  // 0061C0C6 jnbe 0x0061C0D9
        Push(c, 0x6u);  // 0061C0C8 push 0x06
        c.ecx = c.esp + 0x10u;  // 0061C0CA lea ecx, [esp+0x10]
        Push(c, 0x3u);  // 0061C0CE push 0x03
        CallAt(c, 0x00015A90, 0x0061C0D5);  // 0061C0D0 call 0x00015A90
        c.ebp = R32(c.esp + 0xCu);  // 0061C0D5 mov ebp, [esp+0x0C]
    }
    c.ecx = c.esp + 0x2Cu;  // 0061C0D9 lea ecx, [esp+0x2C]
    W8(c.esp + 0x20u, uint8_t(0x0u));  // 0061C0DD mov byte ptr [esp+0x20], 0x00
    W32(c.ebp + 0x8u, c.esi);  // 0061C0E2 mov [ebp+0x08], esi
    CallAt(c, 0x0011D640, 0x0061C0EA);  // 0061C0E5 call 0x0011D640
loc_0061C0EA:
    Push(c, 0x40A00000u);  // 0061C0EA push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x0061C0F4);  // 0061C0EF call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0061C0F4 add esp, 0x04
loc_0061C0F7:
    Push(c, 0x3u);  // 0061C0F7 push 0x03
    CallAt(c, R32(0x92222Cu), 0x0061C0FF);  // 0061C0F9 call [0x0092222C]
    Push(c, 0x40u);  // 0061C0FF push 0x40
    c.edi = c.eax;  // 0061C101 mov edi, eax
    CallAt(c, R32(0x92222Cu), 0x0061C109);  // 0061C103 call [0x0092222C]
    c.esp = c.esp + 0x8u;  // 0061C109 add esp, 0x08
    Push(c, 0x0u);  // 0061C10C push 0x00
    c.ecx = c.esp + 0x30u;  // 0061C10E lea ecx, [esp+0x30]
    c.esi = c.eax;  // 0061C112 mov esi, eax
    CallAt(c, 0x0011D5D0, 0x0061C119);  // 0061C114 call 0x0011D5D0
    ua = c.esi; ub = 0x3Fu;
    W8(c.esp + 0x20u, uint8_t(0x7u));  // 0061C11C mov byte ptr [esp+0x20], 0x07
    if (ua > ub) goto loc_0061C37F;  // 0061C121 jnbe 0x0061C37F
    switch (R32(c.esi * 4 + 0x61C428u)) {  // 0061C127 jmp [esi*4+0x61C428]
    case 0x61C12Eu: goto loc_0061C12E;
    case 0x61C138u: goto loc_0061C138;
    case 0x61C142u: goto loc_0061C142;
    case 0x61C14Cu: goto loc_0061C14C;
    case 0x61C156u: goto loc_0061C156;
    case 0x61C160u: goto loc_0061C160;
    case 0x61C16Au: goto loc_0061C16A;
    case 0x61C174u: goto loc_0061C174;
    case 0x61C17Eu: goto loc_0061C17E;
    case 0x61C188u: goto loc_0061C188;
    case 0x61C192u: goto loc_0061C192;
    case 0x61C19Cu: goto loc_0061C19C;
    case 0x61C1A6u: goto loc_0061C1A6;
    case 0x61C1B0u: goto loc_0061C1B0;
    case 0x61C1BAu: goto loc_0061C1BA;
    case 0x61C1C4u: goto loc_0061C1C4;
    case 0x61C1CEu: goto loc_0061C1CE;
    case 0x61C1D8u: goto loc_0061C1D8;
    case 0x61C1E2u: goto loc_0061C1E2;
    case 0x61C1ECu: goto loc_0061C1EC;
    case 0x61C1F6u: goto loc_0061C1F6;
    case 0x61C200u: goto loc_0061C200;
    case 0x61C20Au: goto loc_0061C20A;
    case 0x61C214u: goto loc_0061C214;
    case 0x61C21Eu: goto loc_0061C21E;
    case 0x61C228u: goto loc_0061C228;
    case 0x61C232u: goto loc_0061C232;
    case 0x61C23Cu: goto loc_0061C23C;
    case 0x61C246u: goto loc_0061C246;
    case 0x61C250u: goto loc_0061C250;
    case 0x61C25Au: goto loc_0061C25A;
    case 0x61C264u: goto loc_0061C264;
    case 0x61C26Eu: goto loc_0061C26E;
    case 0x61C278u: goto loc_0061C278;
    case 0x61C282u: goto loc_0061C282;
    case 0x61C28Cu: goto loc_0061C28C;
    case 0x61C296u: goto loc_0061C296;
    case 0x61C2A0u: goto loc_0061C2A0;
    case 0x61C2AAu: goto loc_0061C2AA;
    case 0x61C2B4u: goto loc_0061C2B4;
    case 0x61C2BEu: goto loc_0061C2BE;
    case 0x61C2C8u: goto loc_0061C2C8;
    case 0x61C2D2u: goto loc_0061C2D2;
    case 0x61C2DCu: goto loc_0061C2DC;
    case 0x61C2E6u: goto loc_0061C2E6;
    case 0x61C2F0u: goto loc_0061C2F0;
    case 0x61C2FAu: goto loc_0061C2FA;
    case 0x61C301u: goto loc_0061C301;
    case 0x61C308u: goto loc_0061C308;
    case 0x61C30Fu: goto loc_0061C30F;
    case 0x61C316u: goto loc_0061C316;
    case 0x61C31Du: goto loc_0061C31D;
    case 0x61C324u: goto loc_0061C324;
    case 0x61C32Bu: goto loc_0061C32B;
    case 0x61C332u: goto loc_0061C332;
    case 0x61C339u: goto loc_0061C339;
    case 0x61C340u: goto loc_0061C340;
    case 0x61C347u: goto loc_0061C347;
    case 0x61C34Eu: goto loc_0061C34E;
    case 0x61C355u: goto loc_0061C355;
    case 0x61C35Cu: goto loc_0061C35C;
    case 0x61C363u: goto loc_0061C363;
    case 0x61C36Au: goto loc_0061C36A;
    case 0x61C371u: goto loc_0061C371;
    default: return Jump(c, R32(c.esi * 4 + 0x61C428u));
    }
loc_0061C12E:
    Push(c, 0x810050u);  // 0061C12E push 0x810050
    goto loc_0061C376;  // 0061C133 jmp 0x0061C376
loc_0061C138:
    Push(c, 0x81003Cu);  // 0061C138 push 0x81003C
    goto loc_0061C376;  // 0061C13D jmp 0x0061C376
loc_0061C142:
    Push(c, 0x810028u);  // 0061C142 push 0x810028
    goto loc_0061C376;  // 0061C147 jmp 0x0061C376
loc_0061C14C:
    Push(c, 0x810014u);  // 0061C14C push 0x810014
    goto loc_0061C376;  // 0061C151 jmp 0x0061C376
loc_0061C156:
    Push(c, 0x810000u);  // 0061C156 push 0x810000
    goto loc_0061C376;  // 0061C15B jmp 0x0061C376
loc_0061C160:
    Push(c, 0x80FFECu);  // 0061C160 push 0x80FFEC
    goto loc_0061C376;  // 0061C165 jmp 0x0061C376
loc_0061C16A:
    Push(c, 0x80FFD8u);  // 0061C16A push 0x80FFD8
    goto loc_0061C376;  // 0061C16F jmp 0x0061C376
loc_0061C174:
    Push(c, 0x80FFC4u);  // 0061C174 push 0x80FFC4
    goto loc_0061C376;  // 0061C179 jmp 0x0061C376
loc_0061C17E:
    Push(c, 0x80FFB0u);  // 0061C17E push 0x80FFB0
    goto loc_0061C376;  // 0061C183 jmp 0x0061C376
loc_0061C188:
    Push(c, 0x80FF9Cu);  // 0061C188 push 0x80FF9C
    goto loc_0061C376;  // 0061C18D jmp 0x0061C376
loc_0061C192:
    Push(c, 0x80FF88u);  // 0061C192 push 0x80FF88
    goto loc_0061C376;  // 0061C197 jmp 0x0061C376
loc_0061C19C:
    Push(c, 0x80FF74u);  // 0061C19C push 0x80FF74
    goto loc_0061C376;  // 0061C1A1 jmp 0x0061C376
loc_0061C1A6:
    Push(c, 0x80FF60u);  // 0061C1A6 push 0x80FF60
    goto loc_0061C376;  // 0061C1AB jmp 0x0061C376
loc_0061C1B0:
    Push(c, 0x80FF4Cu);  // 0061C1B0 push 0x80FF4C
    goto loc_0061C376;  // 0061C1B5 jmp 0x0061C376
loc_0061C1BA:
    Push(c, 0x80FF34u);  // 0061C1BA push 0x80FF34
    goto loc_0061C376;  // 0061C1BF jmp 0x0061C376
loc_0061C1C4:
    Push(c, 0x80FF1Cu);  // 0061C1C4 push 0x80FF1C
    goto loc_0061C376;  // 0061C1C9 jmp 0x0061C376
loc_0061C1CE:
    Push(c, 0x80FF04u);  // 0061C1CE push 0x80FF04
    goto loc_0061C376;  // 0061C1D3 jmp 0x0061C376
loc_0061C1D8:
    Push(c, 0x80FEF4u);  // 0061C1D8 push 0x80FEF4
    goto loc_0061C376;  // 0061C1DD jmp 0x0061C376
loc_0061C1E2:
    Push(c, 0x80FEE0u);  // 0061C1E2 push 0x80FEE0
    goto loc_0061C376;  // 0061C1E7 jmp 0x0061C376
loc_0061C1EC:
    Push(c, 0x80FECCu);  // 0061C1EC push 0x80FECC
    goto loc_0061C376;  // 0061C1F1 jmp 0x0061C376
loc_0061C1F6:
    Push(c, 0x80FEB8u);  // 0061C1F6 push 0x80FEB8
    goto loc_0061C376;  // 0061C1FB jmp 0x0061C376
loc_0061C200:
    Push(c, 0x80FEA0u);  // 0061C200 push 0x80FEA0
    goto loc_0061C376;  // 0061C205 jmp 0x0061C376
loc_0061C20A:
    Push(c, 0x80FE88u);  // 0061C20A push 0x80FE88
    goto loc_0061C376;  // 0061C20F jmp 0x0061C376
loc_0061C214:
    Push(c, 0x80FE74u);  // 0061C214 push 0x80FE74
    goto loc_0061C376;  // 0061C219 jmp 0x0061C376
loc_0061C21E:
    Push(c, 0x80FE60u);  // 0061C21E push 0x80FE60
    goto loc_0061C376;  // 0061C223 jmp 0x0061C376
loc_0061C228:
    Push(c, 0x80FE4Cu);  // 0061C228 push 0x80FE4C
    goto loc_0061C376;  // 0061C22D jmp 0x0061C376
loc_0061C232:
    Push(c, 0x80FE38u);  // 0061C232 push 0x80FE38
    goto loc_0061C376;  // 0061C237 jmp 0x0061C376
loc_0061C23C:
    Push(c, 0x80FE20u);  // 0061C23C push 0x80FE20
    goto loc_0061C376;  // 0061C241 jmp 0x0061C376
loc_0061C246:
    Push(c, 0x80FE08u);  // 0061C246 push 0x80FE08
    goto loc_0061C376;  // 0061C24B jmp 0x0061C376
loc_0061C250:
    Push(c, 0x80FDF8u);  // 0061C250 push 0x80FDF8
    goto loc_0061C376;  // 0061C255 jmp 0x0061C376
loc_0061C25A:
    Push(c, 0x80FDE8u);  // 0061C25A push 0x80FDE8
    goto loc_0061C376;  // 0061C25F jmp 0x0061C376
loc_0061C264:
    Push(c, 0x80FDD0u);  // 0061C264 push 0x80FDD0
    goto loc_0061C376;  // 0061C269 jmp 0x0061C376
loc_0061C26E:
    Push(c, 0x80FDB8u);  // 0061C26E push 0x80FDB8
    goto loc_0061C376;  // 0061C273 jmp 0x0061C376
loc_0061C278:
    Push(c, 0x80FDA0u);  // 0061C278 push 0x80FDA0
    goto loc_0061C376;  // 0061C27D jmp 0x0061C376
loc_0061C282:
    Push(c, 0x80FD8Cu);  // 0061C282 push 0x80FD8C
    goto loc_0061C376;  // 0061C287 jmp 0x0061C376
loc_0061C28C:
    Push(c, 0x80FD78u);  // 0061C28C push 0x80FD78
    goto loc_0061C376;  // 0061C291 jmp 0x0061C376
loc_0061C296:
    Push(c, 0x80FD64u);  // 0061C296 push 0x80FD64
    goto loc_0061C376;  // 0061C29B jmp 0x0061C376
loc_0061C2A0:
    Push(c, 0x80FD50u);  // 0061C2A0 push 0x80FD50
    goto loc_0061C376;  // 0061C2A5 jmp 0x0061C376
loc_0061C2AA:
    Push(c, 0x80FD3Cu);  // 0061C2AA push 0x80FD3C
    goto loc_0061C376;  // 0061C2AF jmp 0x0061C376
loc_0061C2B4:
    Push(c, 0x80FD28u);  // 0061C2B4 push 0x80FD28
    goto loc_0061C376;  // 0061C2B9 jmp 0x0061C376
loc_0061C2BE:
    Push(c, 0x80FD14u);  // 0061C2BE push 0x80FD14
    goto loc_0061C376;  // 0061C2C3 jmp 0x0061C376
loc_0061C2C8:
    Push(c, 0x80FD00u);  // 0061C2C8 push 0x80FD00
    goto loc_0061C376;  // 0061C2CD jmp 0x0061C376
loc_0061C2D2:
    Push(c, 0x80FCECu);  // 0061C2D2 push 0x80FCEC
    goto loc_0061C376;  // 0061C2D7 jmp 0x0061C376
loc_0061C2DC:
    Push(c, 0x80FCD8u);  // 0061C2DC push 0x80FCD8
    goto loc_0061C376;  // 0061C2E1 jmp 0x0061C376
loc_0061C2E6:
    Push(c, 0x80FCC4u);  // 0061C2E6 push 0x80FCC4
    goto loc_0061C376;  // 0061C2EB jmp 0x0061C376
loc_0061C2F0:
    Push(c, 0x80FCB0u);  // 0061C2F0 push 0x80FCB0
    goto loc_0061C376;  // 0061C2F5 jmp 0x0061C376
loc_0061C2FA:
    Push(c, 0x80FC9Cu);  // 0061C2FA push 0x80FC9C
    goto loc_0061C376;  // 0061C2FF jmp 0x0061C376
loc_0061C301:
    Push(c, 0x80FC88u);  // 0061C301 push 0x80FC88
    goto loc_0061C376;  // 0061C306 jmp 0x0061C376
loc_0061C308:
    Push(c, 0x80FC74u);  // 0061C308 push 0x80FC74
    goto loc_0061C376;  // 0061C30D jmp 0x0061C376
loc_0061C30F:
    Push(c, 0x80FC60u);  // 0061C30F push 0x80FC60
    goto loc_0061C376;  // 0061C314 jmp 0x0061C376
loc_0061C316:
    Push(c, 0x80FC4Cu);  // 0061C316 push 0x80FC4C
    goto loc_0061C376;  // 0061C31B jmp 0x0061C376
loc_0061C31D:
    Push(c, 0x80FC38u);  // 0061C31D push 0x80FC38
    goto loc_0061C376;  // 0061C322 jmp 0x0061C376
loc_0061C324:
    Push(c, 0x80FC20u);  // 0061C324 push 0x80FC20
    goto loc_0061C376;  // 0061C329 jmp 0x0061C376
loc_0061C32B:
    Push(c, 0x80FC08u);  // 0061C32B push 0x80FC08
    goto loc_0061C376;  // 0061C330 jmp 0x0061C376
loc_0061C332:
    Push(c, 0x80FBF0u);  // 0061C332 push 0x80FBF0
    goto loc_0061C376;  // 0061C337 jmp 0x0061C376
loc_0061C339:
    Push(c, 0x80FBD8u);  // 0061C339 push 0x80FBD8
    goto loc_0061C376;  // 0061C33E jmp 0x0061C376
loc_0061C340:
    Push(c, 0x80FBC0u);  // 0061C340 push 0x80FBC0
    goto loc_0061C376;  // 0061C345 jmp 0x0061C376
loc_0061C347:
    Push(c, 0x80FBA8u);  // 0061C347 push 0x80FBA8
    goto loc_0061C376;  // 0061C34C jmp 0x0061C376
loc_0061C34E:
    Push(c, 0x80FB90u);  // 0061C34E push 0x80FB90
    goto loc_0061C376;  // 0061C353 jmp 0x0061C376
loc_0061C355:
    Push(c, 0x80FB80u);  // 0061C355 push 0x80FB80
    goto loc_0061C376;  // 0061C35A jmp 0x0061C376
loc_0061C35C:
    Push(c, 0x80FB70u);  // 0061C35C push 0x80FB70
    goto loc_0061C376;  // 0061C361 jmp 0x0061C376
loc_0061C363:
    Push(c, 0x80FB60u);  // 0061C363 push 0x80FB60
    goto loc_0061C376;  // 0061C368 jmp 0x0061C376
loc_0061C36A:
    Push(c, 0x80FB50u);  // 0061C36A push 0x80FB50
    goto loc_0061C376;  // 0061C36F jmp 0x0061C376
loc_0061C371:
    Push(c, 0x80FB3Cu);  // 0061C371 push 0x80FB3C
loc_0061C376:
    c.ecx = c.esp + 0x30u;  // 0061C376 lea ecx, [esp+0x30]
    CallAt(c, 0x0011DD20, 0x0061C37F);  // 0061C37A call 0x0011DD20
loc_0061C37F:
    ua = c.edi;
    c.eax = R32(c.esp + 0x14u);  // 0061C381 mov eax, [esp+0x14]
    if (ua == 0) {  // 0061C385 jnz 0x0061C3A1
        if (int32_t(c.eax) == 0) {  // 0061C389 jnbe 0x0061C39C
            Push(c, 0x4u);  // 0061C38B push 0x04
            Push(c, 0x1u);  // 0061C38D push 0x01
            c.ecx = c.esp + 0x14u;  // 0061C38F lea ecx, [esp+0x14]
            CallAt(c, 0x00015A90, 0x0061C398);  // 0061C393 call 0x00015A90
            c.ebp = R32(c.esp + 0xCu);  // 0061C398 mov ebp, [esp+0x0C]
        }
        c.eax = R32(c.ebp);  // 0061C39C mov eax, [ebp]
        goto loc_0061C3E2;  // 0061C39F jmp 0x0061C3E2
    }
    if (c.edi == 0x1u) {  // 0061C3A4 jnz 0x0061C3C9
        if (c.eax <= c.edi) {  // 0061C3A8 jnbe 0x0061C3BB
            Push(c, 0x5u);  // 0061C3AA push 0x05
            Push(c, 0x2u);  // 0061C3AC push 0x02
            c.ecx = c.esp + 0x14u;  // 0061C3AE lea ecx, [esp+0x14]
            CallAt(c, 0x00015A90, 0x0061C3B7);  // 0061C3B2 call 0x00015A90
            c.ebp = R32(c.esp + 0xCu);  // 0061C3B7 mov ebp, [esp+0x0C]
        }
        c.eax = R32(c.ebp + 0x4u);  // 0061C3BB mov eax, [ebp+0x04]
        Push(c, 0x0u);  // 0061C3BE push 0x00
        Push(c, 0x0u);  // 0061C3C0 push 0x00
        c.edx = c.esp + 0x34u;  // 0061C3C2 lea edx, [esp+0x34]
        Push(c, c.edx);  // 0061C3C6 push edx
        goto loc_0061C3EB;  // 0061C3C7 jmp 0x0061C3EB
    }
    if (c.eax <= 0x2u) {  // 0061C3CC jnbe 0x0061C3DF
        Push(c, 0x6u);  // 0061C3CE push 0x06
        Push(c, 0x3u);  // 0061C3D0 push 0x03
        c.ecx = c.esp + 0x14u;  // 0061C3D2 lea ecx, [esp+0x14]
        CallAt(c, 0x00015A90, 0x0061C3DB);  // 0061C3D6 call 0x00015A90
        c.ebp = R32(c.esp + 0xCu);  // 0061C3DB mov ebp, [esp+0x0C]
    }
    c.eax = R32(c.ebp + 0x8u);  // 0061C3DF mov eax, [ebp+0x08]
loc_0061C3E2:
    Push(c, 0x0u);  // 0061C3E2 push 0x00
    c.ecx = c.esp + 0x30u;  // 0061C3E4 lea ecx, [esp+0x30]
    Push(c, 0x0u);  // 0061C3E8 push 0x00
    Push(c, c.ecx);  // 0061C3EA push ecx
loc_0061C3EB:
    Push(c, c.eax);  // 0061C3EB push eax
    CallAt(c, R32(0x92220Cu), 0x0061C3F2);  // 0061C3EC call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0061C3F2 add esp, 0x10
    Push(c, 0x40400000u);  // 0061C3F5 push 0x40400000
    Push(c, 0x3E4CCCCDu);  // 0061C3FA push 0x3E4CCCCD
    CallAt(c, R32(0x922238u), 0x0061C405);  // 0061C3FF call [0x00922238]
    FstpF(c, c.esp + 0x4u);  // 0061C405 fstp [esp+0x04]
    c.esp = c.esp + 0x4u;  // 0061C409 add esp, 0x04
    CallAt(c, 0x0011E4F0, 0x0061C411);  // 0061C40C call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0061C411 add esp, 0x04
    c.ecx = c.esp + 0x2Cu;  // 0061C414 lea ecx, [esp+0x2C]
    W8(c.esp + 0x20u, uint8_t(0x0u));  // 0061C418 mov byte ptr [esp+0x20], 0x00
    CallAt(c, 0x0011D640, 0x0061C422);  // 0061C41D call 0x0011D640
    goto loc_0061C0F7;  // 0061C422 jmp 0x0061C0F7
}

// BroLvl_piano_lupo_JeepRideExit_WaitOnObject_61C6A0 (0061C6A0): the texts piano_lupo_zone04, jeep ride over, targetname, exit_jeep1_node, exit_jeep1, exit_jeep2_node, exit_jeep2, exit_jeep3_node, exit_jeep4, hawkins, bloomfield, redshirt; calls ScriptString_FromText, Scr_WaitOnObject, ScriptString_Release, Scr_HashName, Scr_WaitFrames, ScriptString_Copy; the script interface's 0x922494, 0x9221A4, 0x9221CC, 0x922688, 0x92250C, 0x9221C4, 0x922BA0, 0x922B20, 0x9226F8, 0x922C44, 0x922928, 0x92216C; an SEH frame
void BroLvl_piano_lupo_JeepRideExit_WaitOnObject_61C6A0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0061C6A0 push 0xFFFFFFFF
    Push(c, 0x354AA8u);  // 0061C6A2 push 0x354AA8
    c.eax = R32(c.fs_base);  // 0061C6A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0061C6AD push eax
    W32(c.fs_base, c.esp);  // 0061C6AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x3Cu;  // 0061C6B5 sub esp, 0x3C
    Push(c, c.ebp);  // 0061C6B8 push ebp
    Push(c, c.esi);  // 0061C6B9 push esi
    Push(c, c.edi);  // 0061C6BA push edi
    Push(c, 0x810128u);  // 0061C6BB push 0x810128
    c.ecx = c.esp + 0x10u;  // 0061C6C0 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0061C6C9);  // 0061C6C4 call 0x0011EB50
    c.eax = c.esp + 0xCu;  // 0061C6C9 lea eax, [esp+0x0C]
    c.ebp = 0u;  // 0061C6CD xor ebp, ebp
    Push(c, c.eax);  // 0061C6CF push eax
    W32(c.esp + 0x54u, c.ebp);  // 0061C6D0 mov [esp+0x54], ebp
    CallAt(c, R32(0x922494u), 0x0061C6DA);  // 0061C6D4 call [0x00922494]
    Push(c, c.eax);  // 0061C6DA push eax
    CallAt(c, 0x0011E780, 0x0061C6E0);  // 0061C6DB call 0x0011E780
    c.esi = c.esi | 0xFFFFFFFFu;  // 0061C6E0 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 0061C6E3 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 0061C6E6 lea ecx, [esp+0x0C]
    W32(c.esp + 0x50u, c.esi);  // 0061C6EA mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x0061C6F3);  // 0061C6EE call 0x0011D640
    c.eax = R32(0x921F04u);  // 0061C6F3 mov eax, [0x00921F04]
    if (c.eax != c.ebp) {  // 0061C6FA jz 0x0061C701
        c.edi = c.eax + 0x4u;  // 0061C6FC lea edi, [eax+0x04]
        goto loc_0061C703;  // 0061C6FF jmp 0x0061C703
    }
    c.edi = 0u;  // 0061C701 xor edi, edi
loc_0061C703:
    c.ecx = c.esp + 0x14u;  // 0061C703 lea ecx, [esp+0x14]
    Push(c, 0x810118u);  // 0061C707 push 0x810118
    Push(c, c.ecx);  // 0061C70C push ecx
    CallAt(c, 0x0011D890, 0x0061C712);  // 0061C70D call 0x0011D890
    c.eax = R32(c.eax);  // 0061C712 mov eax, [eax]
    c.ecx = R32(c.edi);  // 0061C714 mov ecx, [edi]
    Push(c, c.eax);  // 0061C716 push eax
    Push(c, c.ecx);  // 0061C717 push ecx
    CallAt(c, R32(0x9221A4u), 0x0061C71E);  // 0061C718 call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 0061C71E add esp, 0x10
    Push(c, 0x82DDA8u);  // 0061C721 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 0061C726 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0061C72F);  // 0061C72A call 0x0011EB50
    Push(c, 0x810108u);  // 0061C72F push 0x810108
    c.ecx = c.esp + 0x14u;  // 0061C734 lea ecx, [esp+0x14]
    W32(c.esp + 0x54u, 0x1u);  // 0061C738 mov dword ptr [esp+0x54], 0x01
    CallAt(c, 0x0011EB50, 0x0061C745);  // 0061C740 call 0x0011EB50
    Push(c, c.ebp);  // 0061C745 push ebp
    Push(c, c.ebp);  // 0061C746 push ebp
    c.edx = c.esp + 0x1Cu;  // 0061C747 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0061C74B push edx
    c.eax = c.esp + 0x1Cu;  // 0061C74C lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0061C750 push eax
    W8(c.esp + 0x60u, uint8_t(0x2u));  // 0061C751 mov byte ptr [esp+0x60], 0x02
    CallAt(c, R32(0x9221CCu), 0x0061C75C);  // 0061C756 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0061C75C add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0xCu, c.eax);  // 0061C761 mov [esp+0x0C], eax
    if (ua == ub) {  // 0061C765 jnz 0x0061C76B
        W32(c.esp + 0xCu, c.ebp);  // 0061C767 mov [esp+0x0C], ebp
    }
    c.ecx = R32(0x921F04u);  // 0061C76B mov ecx, [0x00921F04]
    c.eax = R32(c.ecx + 0x880u);  // 0061C771 mov eax, [ecx+0x880]
    c.edx = c.esp + 0xCu;  // 0061C777 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0061C77B push edx
    Push(c, c.eax);  // 0061C77C push eax
    CallAt(c, R32(0x922688u), 0x0061C783);  // 0061C77D call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0061C783 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0061C786 lea ecx, [esp+0x10]
    W8(c.esp + 0x50u, uint8_t(0x1u));  // 0061C78A mov byte ptr [esp+0x50], 0x01
    CallAt(c, 0x0011D640, 0x0061C794);  // 0061C78F call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0061C794 lea ecx, [esp+0x14]
    W32(c.esp + 0x50u, c.esi);  // 0061C798 mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x0061C7A1);  // 0061C79C call 0x0011D640
    c.eax = R32(0x921F04u);  // 0061C7A1 mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x880u);  // 0061C7A6 mov eax, [eax+0x880]
    Push(c, c.eax);  // 0061C7AC push eax
    CallAt(c, R32(0x92250Cu), 0x0061C7B3);  // 0061C7AD call [0x0092250C]
    Push(c, c.ebp);  // 0061C7B3 push ebp
    CallAt(c, 0x0011E540, 0x0061C7B9);  // 0061C7B4 call 0x0011E540
    c.esp = c.esp + 0x8u;  // 0061C7B9 add esp, 0x08
    Push(c, 0x8100FCu);  // 0061C7BC push 0x8100FC
    c.ecx = c.esp + 0x18u;  // 0061C7C1 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0061C7CA);  // 0061C7C5 call 0x0011EB50
    Push(c, c.ebp);  // 0061C7CA push ebp
    Push(c, c.ebp);  // 0061C7CB push ebp
    Push(c, c.ebp);  // 0061C7CC push ebp
    c.ecx = c.esp + 0x20u;  // 0061C7CD lea ecx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 0061C7D1 push 0xD786B4C
    Push(c, c.ecx);  // 0061C7D6 push ecx
    W32(c.esp + 0x64u, 0x3u);  // 0061C7D7 mov dword ptr [esp+0x64], 0x03
    CallAt(c, R32(0x9221C4u), 0x0061C7E5);  // 0061C7DF call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0061C7E5 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0061C7E8 lea ecx, [esp+0x14]
    c.edi = c.eax;  // 0061C7EC mov edi, eax
    W32(c.esp + 0x50u, c.esi);  // 0061C7EE mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x0061C7F7);  // 0061C7F2 call 0x0011D640
    c.edx = c.esp + 0x30u;  // 0061C7F7 lea edx, [esp+0x30]
    Push(c, c.edi);  // 0061C7FB push edi
    Push(c, c.edx);  // 0061C7FC push edx
    CallAt(c, R32(0x922BA0u), 0x0061C803);  // 0061C7FD call [0x00922BA0]
    c.ecx = R32(c.eax);  // 0061C803 mov ecx, [eax]
    W32(c.esp + 0x20u, c.ecx);  // 0061C805 mov [esp+0x20], ecx
    c.edx = R32(c.eax + 0x4u);  // 0061C809 mov edx, [eax+0x04]
    W32(c.esp + 0x24u, c.edx);  // 0061C80C mov [esp+0x24], edx
    c.eax = R32(c.eax + 0x8u);  // 0061C810 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x44u;  // 0061C813 lea ecx, [esp+0x44]
    Push(c, c.edi);  // 0061C817 push edi
    Push(c, c.ecx);  // 0061C818 push ecx
    W32(c.esp + 0x30u, c.eax);  // 0061C819 mov [esp+0x30], eax
    CallAt(c, R32(0x922B20u), 0x0061C823);  // 0061C81D call [0x00922B20]
    c.edx = R32(c.eax);  // 0061C823 mov edx, [eax]
    W32(c.esp + 0x34u, c.edx);  // 0061C825 mov [esp+0x34], edx
    c.ecx = R32(c.eax + 0x4u);  // 0061C829 mov ecx, [eax+0x04]
    W32(c.esp + 0x38u, c.ecx);  // 0061C82C mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x8u);  // 0061C830 mov edx, [eax+0x08]
    c.eax = R32(0x921F04u);  // 0061C833 mov eax, [0x00921F04]
    Push(c, 0x1u);  // 0061C838 push 0x01
    W32(c.esp + 0x40u, c.edx);  // 0061C83A mov [esp+0x40], edx
    c.eax = R32(c.eax + 0x880u);  // 0061C83E mov eax, [eax+0x880]
    c.ecx = c.esp + 0x2Cu;  // 0061C844 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0061C848 push ecx
    c.edx = c.esp + 0x3Cu;  // 0061C849 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 0061C84D push edx
    Push(c, c.eax);  // 0061C84E push eax
    CallAt(c, R32(0x9226F8u), 0x0061C855);  // 0061C84F call [0x009226F8]
    c.esp = c.esp + 0x20u;  // 0061C855 add esp, 0x20
    Push(c, 0x82DDA8u);  // 0061C858 push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 0061C85D lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0061C866);  // 0061C861 call 0x0011EB50
    Push(c, 0x8100ECu);  // 0061C866 push 0x8100EC
    c.ecx = c.esp + 0x14u;  // 0061C86B lea ecx, [esp+0x14]
    W32(c.esp + 0x54u, 0x4u);  // 0061C86F mov dword ptr [esp+0x54], 0x04
    CallAt(c, 0x0011EB50, 0x0061C87C);  // 0061C877 call 0x0011EB50
    Push(c, c.ebp);  // 0061C87C push ebp
    Push(c, c.ebp);  // 0061C87D push ebp
    c.eax = c.esp + 0x14u;  // 0061C87E lea eax, [esp+0x14]
    W8(c.esp + 0x58u, uint8_t(0x5u));  // 0061C882 mov byte ptr [esp+0x58], 0x05
    Push(c, c.eax);  // 0061C887 push eax
    c.ecx = c.esp + 0x1Cu;  // 0061C888 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0061C88C push ecx
    CallAt(c, R32(0x9221CCu), 0x0061C893);  // 0061C88D call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0061C893 add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x14u, c.eax);  // 0061C898 mov [esp+0x14], eax
    if (ua == ub) {  // 0061C89C jnz 0x0061C8A2
        W32(c.esp + 0x14u, c.ebp);  // 0061C89E mov [esp+0x14], ebp
    }
    c.edx = R32(0x921F04u);  // 0061C8A2 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x854u);  // 0061C8A8 mov eax, [edx+0x854]
    c.ecx = c.esp + 0x14u;  // 0061C8AE lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0061C8B2 push ecx
    Push(c, c.eax);  // 0061C8B3 push eax
    CallAt(c, R32(0x922688u), 0x0061C8BA);  // 0061C8B4 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0061C8BA add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0061C8BD lea ecx, [esp+0x10]
    W8(c.esp + 0x50u, uint8_t(0x4u));  // 0061C8C1 mov byte ptr [esp+0x50], 0x04
    CallAt(c, 0x0011D640, 0x0061C8CB);  // 0061C8C6 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 0061C8CB lea ecx, [esp+0x0C]
    W32(c.esp + 0x50u, c.esi);  // 0061C8CF mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x0061C8D8);  // 0061C8D3 call 0x0011D640
    c.edx = R32(0x921F04u);  // 0061C8D8 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x854u);  // 0061C8DE mov eax, [edx+0x854]
    Push(c, c.eax);  // 0061C8E4 push eax
    CallAt(c, R32(0x92250Cu), 0x0061C8EB);  // 0061C8E5 call [0x0092250C]
    Push(c, c.ebp);  // 0061C8EB push ebp
    CallAt(c, 0x0011E540, 0x0061C8F1);  // 0061C8EC call 0x0011E540
    Push(c, c.ebp);  // 0061C8F1 push ebp
    CallAt(c, 0x0011E540, 0x0061C8F7);  // 0061C8F2 call 0x0011E540
    c.esp = c.esp + 0xCu;  // 0061C8F7 add esp, 0x0C
    Push(c, 0x8100E0u);  // 0061C8FA push 0x8100E0
    c.ecx = c.esp + 0x18u;  // 0061C8FF lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0061C908);  // 0061C903 call 0x0011EB50
    Push(c, c.ebp);  // 0061C908 push ebp
    Push(c, c.ebp);  // 0061C909 push ebp
    Push(c, c.ebp);  // 0061C90A push ebp
    c.eax = c.esp + 0x20u;  // 0061C90B lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 0061C90F push 0xD786B4C
    Push(c, c.eax);  // 0061C914 push eax
    W32(c.esp + 0x64u, 0x6u);  // 0061C915 mov dword ptr [esp+0x64], 0x06
    CallAt(c, R32(0x9221C4u), 0x0061C923);  // 0061C91D call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0061C923 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0061C926 lea ecx, [esp+0x14]
    c.edi = c.eax;  // 0061C92A mov edi, eax
    W32(c.esp + 0x50u, c.esi);  // 0061C92C mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x0061C935);  // 0061C930 call 0x0011D640
    c.ecx = c.esp + 0x3Cu;  // 0061C935 lea ecx, [esp+0x3C]
    Push(c, c.edi);  // 0061C939 push edi
    Push(c, c.ecx);  // 0061C93A push ecx
    CallAt(c, R32(0x922BA0u), 0x0061C941);  // 0061C93B call [0x00922BA0]
    c.edx = R32(c.eax);  // 0061C941 mov edx, [eax]
    W32(c.esp + 0x2Cu, c.edx);  // 0061C943 mov [esp+0x2C], edx
    c.ecx = R32(c.eax + 0x4u);  // 0061C947 mov ecx, [eax+0x04]
    W32(c.esp + 0x30u, c.ecx);  // 0061C94A mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x8u);  // 0061C94E mov edx, [eax+0x08]
    c.eax = c.esp + 0x38u;  // 0061C951 lea eax, [esp+0x38]
    Push(c, c.edi);  // 0061C955 push edi
    Push(c, c.eax);  // 0061C956 push eax
    W32(c.esp + 0x3Cu, c.edx);  // 0061C957 mov [esp+0x3C], edx
    CallAt(c, R32(0x922B20u), 0x0061C961);  // 0061C95B call [0x00922B20]
    c.ecx = R32(c.eax);  // 0061C961 mov ecx, [eax]
    W32(c.esp + 0x28u, c.ecx);  // 0061C963 mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x4u);  // 0061C967 mov edx, [eax+0x04]
    c.ecx = R32(0x921F04u);  // 0061C96A mov ecx, [0x00921F04]
    W32(c.esp + 0x2Cu, c.edx);  // 0061C970 mov [esp+0x2C], edx
    c.eax = R32(c.eax + 0x8u);  // 0061C974 mov eax, [eax+0x08]
    Push(c, 0x1u);  // 0061C977 push 0x01
    W32(c.esp + 0x34u, c.eax);  // 0061C979 mov [esp+0x34], eax
    c.eax = R32(c.ecx + 0x854u);  // 0061C97D mov eax, [ecx+0x854]
    c.edx = c.esp + 0x38u;  // 0061C983 lea edx, [esp+0x38]
    Push(c, c.edx);  // 0061C987 push edx
    c.ecx = c.esp + 0x30u;  // 0061C988 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0061C98C push ecx
    Push(c, c.eax);  // 0061C98D push eax
    CallAt(c, R32(0x9226F8u), 0x0061C994);  // 0061C98E call [0x009226F8]
    c.esp = c.esp + 0x20u;  // 0061C994 add esp, 0x20
    Push(c, 0x82DDA8u);  // 0061C997 push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 0061C99C lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0061C9A5);  // 0061C9A0 call 0x0011EB50
    Push(c, 0x8100D0u);  // 0061C9A5 push 0x8100D0
    c.ecx = c.esp + 0x14u;  // 0061C9AA lea ecx, [esp+0x14]
    W32(c.esp + 0x54u, 0x7u);  // 0061C9AE mov dword ptr [esp+0x54], 0x07
    CallAt(c, 0x0011EB50, 0x0061C9BB);  // 0061C9B6 call 0x0011EB50
    Push(c, c.ebp);  // 0061C9BB push ebp
    W8(c.esp + 0x54u, uint8_t(0x8u));  // 0061C9BC mov byte ptr [esp+0x54], 0x08
    Push(c, c.ebp);  // 0061C9C1 push ebp
    c.edx = c.esp + 0x14u;  // 0061C9C2 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0061C9C6 push edx
    c.eax = c.esp + 0x1Cu;  // 0061C9C7 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0061C9CB push eax
    CallAt(c, R32(0x9221CCu), 0x0061C9D2);  // 0061C9CC call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0061C9D2 add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x14u, c.eax);  // 0061C9D7 mov [esp+0x14], eax
    if (ua == ub) {  // 0061C9DB jnz 0x0061C9E1
        W32(c.esp + 0x14u, c.ebp);  // 0061C9DD mov [esp+0x14], ebp
    }
    c.ecx = R32(0x921F04u);  // 0061C9E1 mov ecx, [0x00921F04]
    c.eax = R32(c.ecx + 0x8B8u);  // 0061C9E7 mov eax, [ecx+0x8B8]
    c.edx = c.esp + 0x14u;  // 0061C9ED lea edx, [esp+0x14]
    Push(c, c.edx);  // 0061C9F1 push edx
    Push(c, c.eax);  // 0061C9F2 push eax
    CallAt(c, R32(0x922688u), 0x0061C9F9);  // 0061C9F3 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0061C9F9 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0061C9FC lea ecx, [esp+0x10]
    W8(c.esp + 0x50u, uint8_t(0x7u));  // 0061CA00 mov byte ptr [esp+0x50], 0x07
    CallAt(c, 0x0011D640, 0x0061CA0A);  // 0061CA05 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 0061CA0A lea ecx, [esp+0x0C]
    W32(c.esp + 0x50u, c.esi);  // 0061CA0E mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x0061CA17);  // 0061CA12 call 0x0011D640
    c.eax = R32(0x921F04u);  // 0061CA17 mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x8B8u);  // 0061CA1C mov eax, [eax+0x8B8]
    Push(c, c.eax);  // 0061CA22 push eax
    CallAt(c, R32(0x92250Cu), 0x0061CA29);  // 0061CA23 call [0x0092250C]
    Push(c, c.ebp);  // 0061CA29 push ebp
    CallAt(c, 0x0011E540, 0x0061CA2F);  // 0061CA2A call 0x0011E540
    Push(c, c.ebp);  // 0061CA2F push ebp
    CallAt(c, 0x0011E540, 0x0061CA35);  // 0061CA30 call 0x0011E540
    c.esp = c.esp + 0xCu;  // 0061CA35 add esp, 0x0C
    Push(c, 0x8100C4u);  // 0061CA38 push 0x8100C4
    c.ecx = c.esp + 0x18u;  // 0061CA3D lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0061CA46);  // 0061CA41 call 0x0011EB50
    Push(c, c.ebp);  // 0061CA46 push ebp
    Push(c, c.ebp);  // 0061CA47 push ebp
    Push(c, c.ebp);  // 0061CA48 push ebp
    c.ecx = c.esp + 0x20u;  // 0061CA49 lea ecx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 0061CA4D push 0xD786B4C
    Push(c, c.ecx);  // 0061CA52 push ecx
    W32(c.esp + 0x64u, 0x9u);  // 0061CA53 mov dword ptr [esp+0x64], 0x09
    CallAt(c, R32(0x9221C4u), 0x0061CA61);  // 0061CA5B call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0061CA61 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0061CA64 lea ecx, [esp+0x14]
    c.edi = c.eax;  // 0061CA68 mov edi, eax
    W32(c.esp + 0x50u, c.esi);  // 0061CA6A mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x0061CA73);  // 0061CA6E call 0x0011D640
    c.edx = c.esp + 0x3Cu;  // 0061CA73 lea edx, [esp+0x3C]
    Push(c, c.edi);  // 0061CA77 push edi
    Push(c, c.edx);  // 0061CA78 push edx
    CallAt(c, R32(0x922BA0u), 0x0061CA7F);  // 0061CA79 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 0061CA7F mov ecx, [eax]
    W32(c.esp + 0x2Cu, c.ecx);  // 0061CA81 mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0061CA85 mov edx, [eax+0x04]
    W32(c.esp + 0x30u, c.edx);  // 0061CA88 mov [esp+0x30], edx
    c.eax = R32(c.eax + 0x8u);  // 0061CA8C mov eax, [eax+0x08]
    c.ecx = c.esp + 0x38u;  // 0061CA8F lea ecx, [esp+0x38]
    Push(c, c.edi);  // 0061CA93 push edi
    Push(c, c.ecx);  // 0061CA94 push ecx
    W32(c.esp + 0x3Cu, c.eax);  // 0061CA95 mov [esp+0x3C], eax
    CallAt(c, R32(0x922B20u), 0x0061CA9F);  // 0061CA99 call [0x00922B20]
    c.edx = R32(c.eax);  // 0061CA9F mov edx, [eax]
    W32(c.esp + 0x28u, c.edx);  // 0061CAA1 mov [esp+0x28], edx
    c.ecx = R32(c.eax + 0x4u);  // 0061CAA5 mov ecx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.ecx);  // 0061CAA8 mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x8u);  // 0061CAAC mov edx, [eax+0x08]
    c.eax = R32(0x921F04u);  // 0061CAAF mov eax, [0x00921F04]
    Push(c, 0x1u);  // 0061CAB4 push 0x01
    W32(c.esp + 0x34u, c.edx);  // 0061CAB6 mov [esp+0x34], edx
    c.eax = R32(c.eax + 0x8B8u);  // 0061CABA mov eax, [eax+0x8B8]
    c.ecx = c.esp + 0x38u;  // 0061CAC0 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 0061CAC4 push ecx
    c.edx = c.esp + 0x30u;  // 0061CAC5 lea edx, [esp+0x30]
    Push(c, c.edx);  // 0061CAC9 push edx
    Push(c, c.eax);  // 0061CACA push eax
    CallAt(c, R32(0x9226F8u), 0x0061CAD1);  // 0061CACB call [0x009226F8]
    c.esp = c.esp + 0x20u;  // 0061CAD1 add esp, 0x20
    Push(c, 0x7F96D8u);  // 0061CAD4 push 0x7F96D8
    c.ecx = c.esp + 0x18u;  // 0061CAD9 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0061CAE2);  // 0061CADD call 0x0011EB50
    c.edi = R32(0x921F04u);  // 0061CAE2 mov edi, [0x00921F04]
    Push(c, c.ecx);  // 0061CAE8 push ecx
    c.eax = c.esp + 0x18u;  // 0061CAE9 lea eax, [esp+0x18]
    c.ecx = c.esp;  // 0061CAED mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0061CAEF mov [esp+0x14], esp
    W32(c.esp + 0x54u, 0xAu);  // 0061CAF3 mov dword ptr [esp+0x54], 0x0A
    c.edi = c.edi + 0x880u;  // 0061CAFB add edi, 0x880
    Push(c, c.eax);  // 0061CB01 push eax
    CallAt(c, 0x0011D5E0, 0x0061CB07);  // 0061CB02 call 0x0011D5E0
    c.ecx = R32(c.edi);  // 0061CB07 mov ecx, [edi]
    Push(c, c.ecx);  // 0061CB09 push ecx
    CallAt(c, R32(0x922C44u), 0x0061CB10);  // 0061CB0A call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0061CB10 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0061CB13 lea ecx, [esp+0x14]
    W32(c.esp + 0x50u, c.esi);  // 0061CB17 mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x0061CB20);  // 0061CB1B call 0x0011D640
    Push(c, 0x7F602Cu);  // 0061CB20 push 0x7F602C
    c.ecx = c.esp + 0x18u;  // 0061CB25 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0061CB2E);  // 0061CB29 call 0x0011EB50
    c.edi = R32(0x921F04u);  // 0061CB2E mov edi, [0x00921F04]
    Push(c, c.ecx);  // 0061CB34 push ecx
    c.edx = c.esp + 0x18u;  // 0061CB35 lea edx, [esp+0x18]
    c.ecx = c.esp;  // 0061CB39 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0061CB3B mov [esp+0x14], esp
    Push(c, c.edx);  // 0061CB3F push edx
    W32(c.esp + 0x58u, 0xBu);  // 0061CB40 mov dword ptr [esp+0x58], 0x0B
    c.edi = c.edi + 0x854u;  // 0061CB48 add edi, 0x854
    CallAt(c, 0x0011D5E0, 0x0061CB53);  // 0061CB4E call 0x0011D5E0
    c.eax = R32(c.edi);  // 0061CB53 mov eax, [edi]
    Push(c, c.eax);  // 0061CB55 push eax
    CallAt(c, R32(0x922C44u), 0x0061CB5C);  // 0061CB56 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0061CB5C add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0061CB5F lea ecx, [esp+0x14]
    W32(c.esp + 0x50u, c.esi);  // 0061CB63 mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x0061CB6C);  // 0061CB67 call 0x0011D640
    Push(c, 0x80C900u);  // 0061CB6C push 0x80C900
    c.ecx = c.esp + 0x18u;  // 0061CB71 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0061CB7A);  // 0061CB75 call 0x0011EB50
    c.edi = R32(0x921F04u);  // 0061CB7A mov edi, [0x00921F04]
    Push(c, c.ecx);  // 0061CB80 push ecx
    c.edx = c.esp + 0x18u;  // 0061CB81 lea edx, [esp+0x18]
    c.ecx = c.esp;  // 0061CB85 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0061CB87 mov [esp+0x14], esp
    Push(c, c.edx);  // 0061CB8B push edx
    W32(c.esp + 0x58u, 0xCu);  // 0061CB8C mov dword ptr [esp+0x58], 0x0C
    c.edi = c.edi + 0x8B8u;  // 0061CB94 add edi, 0x8B8
    CallAt(c, 0x0011D5E0, 0x0061CB9F);  // 0061CB9A call 0x0011D5E0
    c.eax = R32(c.edi);  // 0061CB9F mov eax, [edi]
    Push(c, c.eax);  // 0061CBA1 push eax
    CallAt(c, R32(0x922C44u), 0x0061CBA8);  // 0061CBA2 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0061CBA8 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0061CBAB lea ecx, [esp+0x14]
    W32(c.esp + 0x50u, c.esi);  // 0061CBAF mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x0061CBB8);  // 0061CBB3 call 0x0011D640
    c.eax = R32(0x921F04u);  // 0061CBB8 mov eax, [0x00921F04]
    if (c.eax != c.ebp) {  // 0061CBBF jz 0x0061CBC6
        c.eax = c.eax + 0x4u;  // 0061CBC1 add eax, 0x04
        goto loc_0061CBC8;  // 0061CBC4 jmp 0x0061CBC8
    }
    c.eax = 0u;  // 0061CBC6 xor eax, eax
loc_0061CBC8:
    c.esi = R32(c.eax);  // 0061CBC8 mov esi, [eax]
    Push(c, 0xCu);  // 0061CBCA push 0x0C
    CallAt(c, R32(0x922928u), 0x0061CBD2);  // 0061CBCC call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0061CBD2 add esp, 0x04
    if (c.eax != c.ebp) {  // 0061CBD7 jz 0x0061CBEB
        W32(c.eax, 0x7F5BA0u);  // 0061CBD9 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x60B710u);  // 0061CBDF mov dword ptr [eax+0x04], 0x60B710
        W32(c.eax + 0x8u, c.esi);  // 0061CBE6 mov [eax+0x08], esi
        goto loc_0061CBED;  // 0061CBE9 jmp 0x0061CBED
    }
    c.eax = 0u;  // 0061CBEB xor eax, eax
loc_0061CBED:
    Push(c, c.ebp);  // 0061CBED push ebp
    Push(c, c.eax);  // 0061CBEE push eax
    Push(c, c.esi);  // 0061CBEF push esi
    Push(c, c.ebp);  // 0061CBF0 push ebp
    Push(c, c.ebp);  // 0061CBF1 push ebp
    Push(c, c.ebp);  // 0061CBF2 push ebp
    CallAt(c, R32(0x92216Cu), 0x0061CBF9);  // 0061CBF3 call [0x0092216C]
    c.ecx = R32(c.esp + 0x60u);  // 0061CBF9 mov ecx, [esp+0x60]
    c.esp = c.esp + 0x18u;  // 0061CBFD add esp, 0x18
    c.edi = Pop(c);  // 0061CC00 pop edi
    c.esi = Pop(c);  // 0061CC01 pop esi
    W32(c.fs_base, c.ecx);  // 0061CC02 mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 0061CC09 pop ebp
    c.esp = c.esp + 0x48u;  // 0061CC0A add esp, 0x48
    return Ret(c);  // 0061CC0D ret
}

// BroLvl_piano_lupo__event5_ruins_end_WaitNotifyLoop_6201C0 (006201C0): a piece of Bro_piano_lupo__event5_ruins_end (+0x130); the texts ev5_fluff_battle_trig, trigger, 100, medic moveup 1, PIA_E05L15_HAW_FindCover, ev5_river_fluff, finished spawning, SQD_HAW_SIT_03_BehindTheW, BAN_HAW_BLO_Watchout, SQD_BLO_MVT_06_MoveIt, 105, medic moveup 2; calls ScriptString_FromText, ScrWait_NotifyName, ScriptString_Release, Scr_WaitFrames, BroScr_GetFriendlyChainNode, Scr_Wait, Scr_HashName, Scr_GetArgStrings, DynArray_Resize, Scr_Free; the script interface's 0x922188, 0x9221C4, 0x9221A4, 0x92268C, 0x922618, 0x922710, 0x92220C, 0x922520, 0x922DF4, 0x922D24, 0x922928, 0x92216C; a loop; an SEH frame
void BroLvl_piano_lupo__event5_ruins_end_WaitNotifyLoop_6201C0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 006201C0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006201C6 push 0xFFFFFFFF
    Push(c, 0x354DE0u);  // 006201C8 push 0x354DE0
    Push(c, c.eax);  // 006201CD push eax
    c.eax = R32(0x921F04u);  // 006201CE mov eax, [0x00921F04]
    W32(c.fs_base, c.esp);  // 006201D3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 006201DA sub esp, 0x24
    Push(c, c.ebx);  // 006201DD push ebx
    Push(c, c.ebp);  // 006201DE push ebp
    c.ebp = 0u;  // 006201DF xor ebp, ebp
    ua = c.eax; ub = c.ebp;
    Push(c, c.esi);  // 006201E3 push esi
    Push(c, c.edi);  // 006201E4 push edi
    if (ua != ub) {  // 006201E5 jz 0x006201EC
        c.eax = c.eax + 0x4u;  // 006201E7 add eax, 0x04
        goto loc_006201EE;  // 006201EA jmp 0x006201EE
    }
    c.eax = 0u;  // 006201EC xor eax, eax
loc_006201EE:
    c.eax = R32(c.eax);  // 006201EE mov eax, [eax]
    Push(c, 0xEFE3B1C7u);  // 006201F0 push 0xEFE3B1C7
    Push(c, c.eax);  // 006201F5 push eax
    CallAt(c, R32(0x922188u), 0x006201FC);  // 006201F6 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 006201FC add esp, 0x08
    Push(c, 0x810470u);  // 006201FF push 0x810470
    c.ecx = c.esp + 0x14u;  // 00620204 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0062020D);  // 00620208 call 0x0011EB50
    Push(c, 0x83AA58u);  // 0062020D push 0x83AA58
    Push(c, c.ecx);  // 00620212 push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 00620213 mov [esp+0x1C], esp
    c.esi = c.esp;  // 00620217 mov esi, esp
    Push(c, c.ebp);  // 00620219 push ebp
    Push(c, c.ebp);  // 0062021A push ebp
    Push(c, c.ebp);  // 0062021B push ebp
    c.eax = c.esp + 0x24u;  // 0062021C lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 00620220 push 0xD786B4C
    Push(c, c.eax);  // 00620225 push eax
    W32(c.esp + 0x58u, c.ebp);  // 00620226 mov [esp+0x58], ebp
    CallAt(c, R32(0x9221C4u), 0x00620230);  // 0062022A call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00620230 add esp, 0x14
    W32(c.esi, c.eax);  // 00620233 mov [esi], eax
    CallAt(c, 0x0011E750, 0x0062023A);  // 00620235 call 0x0011E750
    c.edi = c.edi | 0xFFFFFFFFu;  // 0062023A or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 0062023D add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00620240 lea ecx, [esp+0x10]
    W32(c.esp + 0x3Cu, c.edi);  // 00620244 mov [esp+0x3C], edi
    CallAt(c, 0x0011D640, 0x0062024D);  // 00620248 call 0x0011D640
    c.eax = R32(0x921F04u);  // 0062024D mov eax, [0x00921F04]
    if (c.eax != c.ebp) {  // 00620254 jz 0x0062025B
        c.eax = c.eax + 0x4u;  // 00620256 add eax, 0x04
        goto loc_0062025D;  // 00620259 jmp 0x0062025D
    }
    c.eax = 0u;  // 0062025B xor eax, eax
loc_0062025D:
    c.eax = R32(c.eax);  // 0062025D mov eax, [eax]
    Push(c, 0x8A4E4829u);  // 0062025F push 0x8A4E4829
    Push(c, c.eax);  // 00620264 push eax
    CallAt(c, R32(0x9221A4u), 0x0062026B);  // 00620265 call [0x009221A4]
    c.eax = R32(0x921F04u);  // 0062026B mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x7F8u);  // 00620270 mov ecx, [eax+0x7F8]
    c.eax = R32(c.eax + 0x880u);  // 00620276 mov eax, [eax+0x880]
    Push(c, c.ecx);  // 0062027C push ecx
    Push(c, c.eax);  // 0062027D push eax
    CallAt(c, R32(0x92268Cu), 0x00620284);  // 0062027E call [0x0092268C]
    Push(c, c.ebp);  // 00620284 push ebp
    CallAt(c, 0x0011E540, 0x0062028A);  // 00620285 call 0x0011E540
    c.esp = c.esp + 0x10u;  // 0062028A add esp, 0x10
    c.ecx = c.esp;  // 0062028D mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0062028F mov [esp+0x18], esp
    Push(c, 0x834298u);  // 00620293 push 0x834298
    CallAt(c, 0x0011EB50, 0x0062029D);  // 00620298 call 0x0011EB50
    c.ecx = c.esp + 0x18u;  // 0062029D lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006202A1 push ecx
    CallAt(c, 0x001AA3B0, 0x006202A7);  // 006202A2 call 0x001AA3B0
    c.edx = R32(0x921F04u);  // 006202A7 mov edx, [0x00921F04]
    c.ecx = R32(c.edx + 0x7F8u);  // 006202AD mov ecx, [edx+0x7F8]
    Push(c, c.eax);  // 006202B3 push eax
    Push(c, c.ecx);  // 006202B4 push ecx
    CallAt(c, R32(0x922618u), 0x006202BB);  // 006202B5 call [0x00922618]
    Push(c, 0x40400000u);  // 006202BB push 0x40400000
    CallAt(c, 0x0011E4F0, 0x006202C5);  // 006202C0 call 0x0011E4F0
    c.eax = R32(0x921F04u);  // 006202C5 mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x958u);  // 006202CA mov eax, [eax+0x958]
    Push(c, 0x738B1A5u);  // 006202D0 push 0x738B1A5
    Push(c, 0x70B89A4u);  // 006202D5 push 0x70B89A4
    Push(c, 0xC1165808u);  // 006202DA push 0xC1165808
    Push(c, c.eax);  // 006202DF push eax
    CallAt(c, R32(0x922710u), 0x006202E6);  // 006202E0 call [0x00922710]
    c.ecx = R32(0x921F04u);  // 006202E6 mov ecx, [0x00921F04]
    c.eax = R32(c.ecx + 0x880u);  // 006202EC mov eax, [ecx+0x880]
    Push(c, 0x738B1A5u);  // 006202F2 push 0x738B1A5
    Push(c, 0x70B89A4u);  // 006202F7 push 0x70B89A4
    Push(c, 0xC1165808u);  // 006202FC push 0xC1165808
    Push(c, c.eax);  // 00620301 push eax
    CallAt(c, R32(0x922710u), 0x00620308);  // 00620302 call [0x00922710]
    c.eax = R32(0x921F04u);  // 00620308 mov eax, [0x00921F04]
    c.esp = c.esp + 0x34u;  // 0062030D add esp, 0x34
    if (c.eax != c.ebp) {  // 00620312 jz 0x00620319
        c.esi = c.eax + 0x4u;  // 00620314 lea esi, [eax+0x04]
        goto loc_0062031B;  // 00620317 jmp 0x0062031B
    }
    c.esi = 0u;  // 00620319 xor esi, esi
loc_0062031B:
    c.edx = c.esp + 0x14u;  // 0062031B lea edx, [esp+0x14]
    Push(c, 0x80F284u);  // 0062031F push 0x80F284
    Push(c, c.edx);  // 00620324 push edx
    CallAt(c, 0x0011D890, 0x0062032A);  // 00620325 call 0x0011D890
    c.eax = R32(c.eax);  // 0062032A mov eax, [eax]
    c.ecx = R32(c.esi);  // 0062032C mov ecx, [esi]
    Push(c, c.eax);  // 0062032E push eax
    Push(c, c.ecx);  // 0062032F push ecx
    CallAt(c, R32(0x9221A4u), 0x00620336);  // 00620330 call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 00620336 add esp, 0x10
    Push(c, 0x810454u);  // 00620339 push 0x810454
    c.ecx = c.esp + 0x14u;  // 0062033E lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00620347);  // 00620342 call 0x0011EB50
    c.eax = R32(0x921F04u);  // 00620347 mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x880u);  // 0062034C mov eax, [eax+0x880]
    Push(c, c.ebp);  // 00620352 push ebp
    Push(c, c.ebp);  // 00620353 push ebp
    c.ecx = c.esp + 0x18u;  // 00620354 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00620358 push ecx
    Push(c, c.eax);  // 00620359 push eax
    W32(c.esp + 0x4Cu, 0x1u);  // 0062035A mov dword ptr [esp+0x4C], 0x01
    CallAt(c, R32(0x92220Cu), 0x00620368);  // 00620362 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 00620368 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 0062036B lea ecx, [esp+0x10]
    W32(c.esp + 0x3Cu, c.edi);  // 0062036F mov [esp+0x3C], edi
    CallAt(c, 0x0011D640, 0x00620378);  // 00620373 call 0x0011D640
    W32(c.esp + 0x28u, c.ebp);  // 00620378 mov [esp+0x28], ebp
    W32(c.esp + 0x2Cu, c.ebp);  // 0062037C mov [esp+0x2C], ebp
    W32(c.esp + 0x30u, c.ebp);  // 00620380 mov [esp+0x30], ebp
    W32(c.esp + 0x3Cu, 0x2u);  // 00620384 mov dword ptr [esp+0x3C], 0x02
    W32(c.esp + 0x1Cu, c.ebp);  // 0062038C mov [esp+0x1C], ebp
    W32(c.esp + 0x20u, c.ebp);  // 00620390 mov [esp+0x20], ebp
    W32(c.esp + 0x24u, c.ebp);  // 00620394 mov [esp+0x24], ebp
    SetLow8(c.ebx, 0x3u);  // 00620398 mov bl, 0x03
    Push(c, 0x810444u);  // 0062039A push 0x810444
    c.ecx = c.esp + 0x14u;  // 0062039F lea ecx, [esp+0x14]
    W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 006203A3 mov byte ptr [esp+0x40], bl
    CallAt(c, 0x0011EB50, 0x006203AC);  // 006203A7 call 0x0011EB50
    Push(c, c.ebp);  // 006203AC push ebp
    c.edx = c.esp + 0x20u;  // 006203AD lea edx, [esp+0x20]
    Push(c, c.edx);  // 006203B1 push edx
    c.eax = 0xD786B4Cu;  // 006203B2 mov eax, 0xD786B4C
    Push(c, c.eax);  // 006203B7 push eax
    c.eax = c.esp + 0x1Cu;  // 006203B8 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 006203BC push eax
    W8(c.esp + 0x4Cu, uint8_t(0x4u));  // 006203BD mov byte ptr [esp+0x4C], 0x04
    CallAt(c, 0x0011F5D0, 0x006203C7);  // 006203C2 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006203C7 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 006203CA lea ecx, [esp+0x10]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 006203CE mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x006203D7);  // 006203D2 call 0x0011D640
    c.ecx = R32(0x921F04u);  // 006203D7 mov ecx, [0x00921F04]
    W32(c.ecx + 0x938u, c.ebp);  // 006203DD mov [ecx+0x938], ebp
    c.ecx = R32(c.esp + 0x24u);  // 006203E3 mov ecx, [esp+0x24]
    c.eax = 0u;  // 006203E7 xor eax, eax
    c.edi = 0u;  // 006203E9 xor edi, edi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 006203ED setnle al
    if (c.eax == c.ebp) goto loc_006204B8;  // 006203F2 jz 0x006204B8
loc_006203F8:
    if (c.edi >= c.ecx) {  // 006203FA jb 0x0062040D
        c.eax = c.edi + 0x1u;  // 006203FC lea eax, [edi+0x01]
        c.ecx = c.eax + 0x3u;  // 006203FF lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 00620402 push ecx
        Push(c, c.eax);  // 00620403 push eax
        c.ecx = c.esp + 0x24u;  // 00620404 lea ecx, [esp+0x24]
        CallAt(c, 0x00015A90, 0x0062040D);  // 00620408 call 0x00015A90
    }
    c.edx = R32(c.esp + 0x1Cu);  // 0062040D mov edx, [esp+0x1C]
    c.eax = c.edx + c.edi * 4;  // 00620411 lea eax, [edx+edi*4]
    c.eax = R32(c.eax);  // 00620414 mov eax, [eax]
    Push(c, c.ebp);  // 00620416 push ebp
    Push(c, c.eax);  // 00620417 push eax
    CallAt(c, R32(0x922520u), 0x0062041E);  // 00620418 call [0x00922520]
    c.esp = c.esp + 0x8u;  // 0062041E add esp, 0x08
    Push(c, 0x7F6000u);  // 00620421 push 0x7F6000
    Push(c, c.ecx);  // 00620426 push ecx
    c.esi = c.eax;  // 00620427 mov esi, eax
    c.eax = c.esp;  // 00620429 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0062042B mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 0062042F mov [eax], esi
    CallAt(c, 0x0011E750, 0x00620436);  // 00620431 call 0x0011E750
    c.eax = R32(0x921F04u);  // 00620436 mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x938u);  // 0062043B mov ecx, [eax+0x938]
    c.ecx = c.ecx + 1u;  // 00620441 inc ecx
    Push(c, 0x41000000u);  // 00620442 push 0x41000000
    Push(c, c.esi);  // 00620447 push esi
    W32(c.eax + 0x938u, c.ecx);  // 00620448 mov [eax+0x938], ecx
    CallAt(c, R32(0x922DF4u), 0x00620454);  // 0062044E call [0x00922DF4]
    Push(c, c.ebp);  // 00620454 push ebp
    Push(c, c.esi);  // 00620455 push esi
    CallAt(c, R32(0x922D24u), 0x0062045C);  // 00620456 call [0x00922D24]
    Push(c, 0xC1165808u);  // 0062045C push 0xC1165808
    Push(c, 0xC1165808u);  // 00620461 push 0xC1165808
    Push(c, 0x70B89A4u);  // 00620466 push 0x70B89A4
    Push(c, c.esi);  // 0062046B push esi
    CallAt(c, R32(0x922710u), 0x00620472);  // 0062046C call [0x00922710]
    Push(c, 0xCu);  // 00620472 push 0x0C
    CallAt(c, R32(0x922928u), 0x0062047A);  // 00620474 call [0x00922928]
    c.esp = c.esp + 0x2Cu;  // 0062047A add esp, 0x2C
    if (c.eax != c.ebp) {  // 0062047F jz 0x00620493
        W32(c.eax, 0x7F5BA0u);  // 00620481 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x603DE0u);  // 00620487 mov dword ptr [eax+0x04], 0x603DE0
        W32(c.eax + 0x8u, c.esi);  // 0062048E mov [eax+0x08], esi
        goto loc_00620495;  // 00620491 jmp 0x00620495
    }
    c.eax = 0u;  // 00620493 xor eax, eax
loc_00620495:
    Push(c, c.ebp);  // 00620495 push ebp
    Push(c, c.eax);  // 00620496 push eax
    Push(c, c.esi);  // 00620497 push esi
    Push(c, c.ebp);  // 00620498 push ebp
    Push(c, c.ebp);  // 00620499 push ebp
    Push(c, c.ebp);  // 0062049A push ebp
    CallAt(c, R32(0x92216Cu), 0x006204A1);  // 0062049B call [0x0092216C]
    c.ecx = R32(c.esp + 0x3Cu);  // 006204A1 mov ecx, [esp+0x3C]
    c.esp = c.esp + 0x18u;  // 006204A5 add esp, 0x18
    c.edi = c.edi + 1u;  // 006204A8 inc edi
    c.eax = 0u;  // 006204A9 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(c.ecx)) ? 1u : 0u);  // 006204AD setl al
    if (c.eax != c.ebp) goto loc_006203F8;  // 006204B2 jnz 0x006203F8
loc_006204B8:
    Push(c, 0x40000000u);  // 006204B8 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x006204C2);  // 006204BD call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006204C2 add esp, 0x04
    Push(c, 0x8095D0u);  // 006204C5 push 0x8095D0
    c.ecx = c.esp + 0x14u;  // 006204CA lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006204D3);  // 006204CE call 0x0011EB50
    c.eax = R32(0x921F04u);  // 006204D3 mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x880u);  // 006204D8 mov eax, [eax+0x880]
    Push(c, c.ebp);  // 006204DE push ebp
    Push(c, c.ebp);  // 006204DF push ebp
    c.ecx = c.esp + 0x18u;  // 006204E0 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006204E4 push ecx
    Push(c, c.eax);  // 006204E5 push eax
    W8(c.esp + 0x4Cu, uint8_t(0x5u));  // 006204E6 mov byte ptr [esp+0x4C], 0x05
    CallAt(c, R32(0x92220Cu), 0x006204F1);  // 006204EB call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006204F1 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 006204F4 lea ecx, [esp+0x10]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 006204F8 mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x00620501);  // 006204FC call 0x0011D640
    Push(c, 0x40400000u);  // 00620501 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x0062050B);  // 00620506 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0062050B add esp, 0x04
    Push(c, 0x808868u);  // 0062050E push 0x808868
    c.ecx = c.esp + 0x14u;  // 00620513 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0062051C);  // 00620517 call 0x0011EB50
    c.edx = R32(0x921F04u);  // 0062051C mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x880u);  // 00620522 mov eax, [edx+0x880]
    Push(c, c.ebp);  // 00620528 push ebp
    Push(c, c.ebp);  // 00620529 push ebp
    c.ecx = c.esp + 0x18u;  // 0062052A lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0062052E push ecx
    Push(c, c.eax);  // 0062052F push eax
    W8(c.esp + 0x4Cu, uint8_t(0x6u));  // 00620530 mov byte ptr [esp+0x4C], 0x06
    CallAt(c, R32(0x92220Cu), 0x0062053B);  // 00620535 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0062053B add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 0062053E lea ecx, [esp+0x10]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 00620542 mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x0062054B);  // 00620546 call 0x0011D640
    c.edx = R32(0x921F04u);  // 0062054B mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x938u);  // 00620551 mov eax, [edx+0x938]
    c.ecx = 0u;  // 00620557 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(0x1u)) ? 1u : 0u);  // 0062055C setnle cl
    c.eax = c.ecx;  // 0062055F mov eax, ecx
    if (c.eax == c.ebp) goto loc_0062058C;  // 00620563 jz 0x0062058C
loc_00620565:
    Push(c, 0x3F000000u);  // 00620565 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x0062056F);  // 0062056A call 0x0011E4F0
    c.edx = R32(0x921F04u);  // 0062056F mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x938u);  // 00620575 mov eax, [edx+0x938]
    c.ecx = 0u;  // 0062057B xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 0062057D add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(0x1u)) ? 1u : 0u);  // 00620583 setnle cl
    c.eax = c.ecx;  // 00620586 mov eax, ecx
    if (c.eax != c.ebp) goto loc_00620565;  // 0062058A jnz 0x00620565
loc_0062058C:
    Push(c, 0x7F58E4u);  // 0062058C push 0x7F58E4
    c.ecx = c.esp + 0x14u;  // 00620591 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0062059A);  // 00620595 call 0x0011EB50
    c.edx = R32(0x921F04u);  // 0062059A mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x880u);  // 006205A0 mov eax, [edx+0x880]
    Push(c, c.ebp);  // 006205A6 push ebp
    Push(c, c.ebp);  // 006205A7 push ebp
    c.ecx = c.esp + 0x18u;  // 006205A8 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006205AC push ecx
    Push(c, c.eax);  // 006205AD push eax
    W8(c.esp + 0x4Cu, uint8_t(0x7u));  // 006205AE mov byte ptr [esp+0x4C], 0x07
    CallAt(c, R32(0x92220Cu), 0x006205B9);  // 006205B3 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006205B9 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 006205BC lea ecx, [esp+0x10]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 006205C0 mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x006205C9);  // 006205C4 call 0x0011D640
    Push(c, c.ecx);  // 006205C9 push ecx
    c.ecx = c.esp;  // 006205CA mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 006205CC mov [esp+0x18], esp
    Push(c, 0x810440u);  // 006205D0 push 0x810440
    CallAt(c, 0x0011EB50, 0x006205DA);  // 006205D5 call 0x0011EB50
    c.edx = c.esp + 0x18u;  // 006205DA lea edx, [esp+0x18]
    Push(c, c.edx);  // 006205DE push edx
    CallAt(c, 0x001AA3B0, 0x006205E4);  // 006205DF call 0x001AA3B0
    c.ecx = R32(0x921F04u);  // 006205E4 mov ecx, [0x00921F04]
    c.ecx = R32(c.ecx + 0x7F8u);  // 006205EA mov ecx, [ecx+0x7F8]
    Push(c, c.eax);  // 006205F0 push eax
    Push(c, c.ecx);  // 006205F1 push ecx
    CallAt(c, R32(0x922618u), 0x006205F8);  // 006205F2 call [0x00922618]
    Push(c, 0x3FC00000u);  // 006205F8 push 0x3FC00000
    CallAt(c, 0x0011E4F0, 0x00620602);  // 006205FD call 0x0011E4F0
    c.eax = R32(0x921F04u);  // 00620602 mov eax, [0x00921F04]
    c.esp = c.esp + 0x14u;  // 00620607 add esp, 0x14
    if (c.eax != c.ebp) {  // 0062060C jz 0x00620613
        c.esi = c.eax + 0x4u;  // 0062060E lea esi, [eax+0x04]
        goto loc_00620615;  // 00620611 jmp 0x00620615
    }
    c.esi = 0u;  // 00620613 xor esi, esi
loc_00620615:
    c.edx = c.esp + 0x18u;  // 00620615 lea edx, [esp+0x18]
    Push(c, 0x80F264u);  // 00620619 push 0x80F264
    Push(c, c.edx);  // 0062061E push edx
    CallAt(c, 0x0011D890, 0x00620624);  // 0062061F call 0x0011D890
    c.eax = R32(c.eax);  // 00620624 mov eax, [eax]
    c.ecx = R32(c.esi);  // 00620626 mov ecx, [esi]
    Push(c, c.eax);  // 00620628 push eax
    Push(c, c.ecx);  // 00620629 push ecx
    CallAt(c, R32(0x9221A4u), 0x00620630);  // 0062062A call [0x009221A4]
    c.eax = R32(c.esp + 0x2Cu);  // 00620630 mov eax, [esp+0x2C]
    c.esp = c.esp + 0x10u;  // 00620634 add esp, 0x10
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x3Cu, uint8_t(0x2u));  // 00620639 mov byte ptr [esp+0x3C], 0x02
    if (ua != ub) {  // 0062063E jz 0x00620649
        Push(c, c.eax);  // 00620640 push eax
        CallAt(c, 0x002F5E10, 0x00620646);  // 00620641 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00620646 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x34u);  // 00620649 mov ecx, [esp+0x34]
    c.edi = Pop(c);  // 0062064D pop edi
    c.esi = Pop(c);  // 0062064E pop esi
    c.ebp = Pop(c);  // 0062064F pop ebp
    W32(c.fs_base, c.ecx);  // 00620650 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00620657 pop ebx
    c.esp = c.esp + 0x30u;  // 00620658 add esp, 0x30
    return Ret(c);  // 0062065B ret
}

// BroLvl_piano_lupo_Event5RuinsWave3_WaitTill_62ACE0 (0062ACE0): a piece of BroLvl_piano_lupo_Event5RuinsWave3 (+0x350); the texts ev5_bridge_backside_goal, targetname, ev5_hawk_med_goal, goal, PIA_E05L09_HAW_WheresTheR, PIA_E05L10_MED_TheyrePinn, PIA_E05L11_HAW_LetsGetYou, PIA_E05L05_HAW_GrabThatSn, 100, medic moveup 1; calls ScriptString_FromText, Scr_WaitTill, ScriptString_Release, ScrWait_NotifyName, Scr_WaitFrames, BroScr_GetFriendlyChainNode, Scr_Wait, Scr_HashName; the script interface's 0x922188, 0x9221C4, 0x922928, 0x92216C, 0x9221CC, 0x922DF4, 0x922688, 0x922710, 0x922AC0, 0x922AB8, 0x9224C0, 0x92220C, 0x92268C, 0x922618, 0x9221A4; an SEH frame
void BroLvl_piano_lupo_Event5RuinsWave3_WaitTill_62ACE0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 0062ACE0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0062ACE6 push 0xFFFFFFFF
    Push(c, 0x3558D9u);  // 0062ACE8 push 0x3558D9
    Push(c, c.eax);  // 0062ACED push eax
    c.eax = R32(0x921F04u);  // 0062ACEE mov eax, [0x00921F04]
    W32(c.fs_base, c.esp);  // 0062ACF3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x40u;  // 0062ACFA sub esp, 0x40
    ua = c.eax;
    Push(c, c.ebx);  // 0062ACFF push ebx
    Push(c, c.esi);  // 0062AD00 push esi
    Push(c, c.edi);  // 0062AD01 push edi
    if (ua != 0) {  // 0062AD02 jz 0x0062AD09
        c.eax = c.eax + 0x4u;  // 0062AD04 add eax, 0x04
        goto loc_0062AD0B;  // 0062AD07 jmp 0x0062AD0B
    }
    c.eax = 0u;  // 0062AD09 xor eax, eax
loc_0062AD0B:
    c.eax = R32(c.eax);  // 0062AD0B mov eax, [eax]
    Push(c, 0x8A4E4829u);  // 0062AD0D push 0x8A4E4829
    Push(c, c.eax);  // 0062AD12 push eax
    CallAt(c, R32(0x922188u), 0x0062AD19);  // 0062AD13 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 0062AD19 add esp, 0x08
    Push(c, 0x80F18Cu);  // 0062AD1C push 0x80F18C
    c.ecx = c.esp + 0x14u;  // 0062AD21 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0062AD2A);  // 0062AD25 call 0x0011EB50
    c.eax = 0xE2A210CFu;  // 0062AD2A mov eax, 0xE2A210CF
    Push(c, c.eax);  // 0062AD2F push eax
    Push(c, c.ecx);  // 0062AD30 push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 0062AD31 mov [esp+0x1C], esp
    c.esi = c.esp;  // 0062AD35 mov esi, esp
    Push(c, 0x0u);  // 0062AD37 push 0x00
    Push(c, 0x0u);  // 0062AD39 push 0x00
    Push(c, 0x0u);  // 0062AD3B push 0x00
    c.eax = c.esp + 0x24u;  // 0062AD3D lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 0062AD41 push 0xD786B4C
    Push(c, c.eax);  // 0062AD46 push eax
    W32(c.esp + 0x70u, 0x0u);  // 0062AD47 mov dword ptr [esp+0x70], 0x00
    CallAt(c, R32(0x9221C4u), 0x0062AD55);  // 0062AD4F call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0062AD55 add esp, 0x14
    W32(c.esi, c.eax);  // 0062AD58 mov [esi], eax
    CallAt(c, 0x0011E570, 0x0062AD5F);  // 0062AD5A call 0x0011E570
    c.esi = c.esi | 0xFFFFFFFFu;  // 0062AD5F or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 0062AD62 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0062AD65 lea ecx, [esp+0x10]
    W32(c.esp + 0x54u, c.esi);  // 0062AD69 mov [esp+0x54], esi
    CallAt(c, 0x0011D640, 0x0062AD72);  // 0062AD6D call 0x0011D640
    c.eax = R32(0x921F04u);  // 0062AD72 mov eax, [0x00921F04]
    if (c.eax != 0) {  // 0062AD79 jz 0x0062AD80
        c.eax = c.eax + 0x4u;  // 0062AD7B add eax, 0x04
        goto loc_0062AD82;  // 0062AD7E jmp 0x0062AD82
    }
    c.eax = 0u;  // 0062AD80 xor eax, eax
loc_0062AD82:
    c.edi = R32(c.eax);  // 0062AD82 mov edi, [eax]
    Push(c, 0xCu);  // 0062AD84 push 0x0C
    CallAt(c, R32(0x922928u), 0x0062AD8C);  // 0062AD86 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0062AD8C add esp, 0x04
    if (c.eax != 0) {  // 0062AD91 jz 0x0062ADA5
        W32(c.eax, 0x7F5BA0u);  // 0062AD93 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6201C0u);  // 0062AD99 mov dword ptr [eax+0x04], 0x6201C0
        W32(c.eax + 0x8u, c.edi);  // 0062ADA0 mov [eax+0x08], edi
        goto loc_0062ADA7;  // 0062ADA3 jmp 0x0062ADA7
    }
    c.eax = 0u;  // 0062ADA5 xor eax, eax
loc_0062ADA7:
    Push(c, 0x0u);  // 0062ADA7 push 0x00
    Push(c, c.eax);  // 0062ADA9 push eax
    Push(c, c.edi);  // 0062ADAA push edi
    Push(c, 0x0u);  // 0062ADAB push 0x00
    Push(c, 0x0u);  // 0062ADAD push 0x00
    Push(c, 0x0u);  // 0062ADAF push 0x00
    CallAt(c, R32(0x92216Cu), 0x0062ADB7);  // 0062ADB1 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0062ADB7 add esp, 0x18
    Push(c, 0x82DDA8u);  // 0062ADBA push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 0062ADBF lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0062ADC8);  // 0062ADC3 call 0x0011EB50
    c.ebx = 0x1u;  // 0062ADC8 mov ebx, 0x01
    Push(c, 0x810DBCu);  // 0062ADCD push 0x810DBC
    c.ecx = c.esp + 0x14u;  // 0062ADD2 lea ecx, [esp+0x14]
    W32(c.esp + 0x58u, c.ebx);  // 0062ADD6 mov [esp+0x58], ebx
    CallAt(c, 0x0011EB50, 0x0062ADDF);  // 0062ADDA call 0x0011EB50
    Push(c, 0x0u);  // 0062ADDF push 0x00
    Push(c, 0x0u);  // 0062ADE1 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 0062ADE3 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0062ADE7 push ecx
    c.edx = c.esp + 0x1Cu;  // 0062ADE8 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0062ADEC push edx
    W8(c.esp + 0x64u, uint8_t(0x2u));  // 0062ADED mov byte ptr [esp+0x64], 0x02
    CallAt(c, R32(0x9221CCu), 0x0062ADF8);  // 0062ADF2 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0062ADF8 add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0xCu, c.eax);  // 0062ADFD mov [esp+0x0C], eax
    if (ua == ub) {  // 0062AE01 jnz 0x0062AE0B
        W32(c.esp + 0xCu, 0x0u);  // 0062AE03 mov dword ptr [esp+0x0C], 0x00
    }
    c.ecx = c.esp + 0x10u;  // 0062AE0B lea ecx, [esp+0x10]
    W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 0062AE0F mov byte ptr [esp+0x54], bl
    CallAt(c, 0x0011D640, 0x0062AE18);  // 0062AE13 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0062AE18 lea ecx, [esp+0x14]
    W32(c.esp + 0x54u, c.esi);  // 0062AE1C mov [esp+0x54], esi
    CallAt(c, 0x0011D640, 0x0062AE25);  // 0062AE20 call 0x0011D640
    c.eax = R32(0x921F04u);  // 0062AE25 mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x880u);  // 0062AE2A mov ecx, [eax+0x880]
    Push(c, 0x3F800000u);  // 0062AE30 push 0x3F800000
    Push(c, c.ecx);  // 0062AE35 push ecx
    CallAt(c, R32(0x922DF4u), 0x0062AE3C);  // 0062AE36 call [0x00922DF4]
    c.edx = R32(0x921F04u);  // 0062AE3C mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x880u);  // 0062AE42 mov eax, [edx+0x880]
    c.ecx = c.esp + 0x14u;  // 0062AE48 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0062AE4C push ecx
    Push(c, c.eax);  // 0062AE4D push eax
    CallAt(c, R32(0x922688u), 0x0062AE54);  // 0062AE4E call [0x00922688]
    c.edx = R32(0x921F04u);  // 0062AE54 mov edx, [0x00921F04]
    c.esp = c.esp + 0x10u;  // 0062AE5A add esp, 0x10
    Push(c, 0x83AD18u);  // 0062AE5D push 0x83AD18
    Push(c, c.ecx);  // 0062AE62 push ecx
    c.ecx = R32(c.edx + 0x880u);  // 0062AE63 mov ecx, [edx+0x880]
    c.eax = c.esp;  // 0062AE69 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0062AE6B mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 0062AE6F mov [eax], ecx
    CallAt(c, 0x0011E750, 0x0062AE76);  // 0062AE71 call 0x0011E750
    c.edx = R32(0x921F04u);  // 0062AE76 mov edx, [0x00921F04]
    W8(c.edx + 0x951u, uint8_t(0x0u));  // 0062AE7C mov byte ptr [edx+0x951], 0x00
    c.eax = R32(0x921F04u);  // 0062AE83 mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 0062AE88 add esp, 0x08
    if (c.eax != 0) {  // 0062AE8D jz 0x0062AE94
        c.ecx = c.eax + 0x4u;  // 0062AE8F lea ecx, [eax+0x04]
        goto loc_0062AE96;  // 0062AE92 jmp 0x0062AE96
    }
    c.ecx = 0u;  // 0062AE94 xor ecx, ecx
loc_0062AE96:
    c.eax = 0x3896F36Fu;  // 0062AE96 mov eax, 0x3896F36F
    Push(c, c.eax);  // 0062AE9B push eax
    Push(c, c.ecx);  // 0062AE9C push ecx
    c.ecx = R32(c.ecx);  // 0062AE9D mov ecx, [ecx]
    c.eax = c.esp;  // 0062AE9F mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0062AEA1 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 0062AEA5 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0062AEAC);  // 0062AEA7 call 0x0011E570
    c.edx = R32(0x921F04u);  // 0062AEAC mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x958u);  // 0062AEB2 mov eax, [edx+0x958]
    Push(c, 0xC1165808u);  // 0062AEB8 push 0xC1165808
    Push(c, 0xC1165808u);  // 0062AEBD push 0xC1165808
    Push(c, 0xC1165808u);  // 0062AEC2 push 0xC1165808
    Push(c, c.eax);  // 0062AEC7 push eax
    CallAt(c, R32(0x922710u), 0x0062AECE);  // 0062AEC8 call [0x00922710]
    c.eax = R32(0x921F04u);  // 0062AECE mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x880u);  // 0062AED3 mov eax, [eax+0x880]
    Push(c, 0xC1165808u);  // 0062AED9 push 0xC1165808
    Push(c, 0xC1165808u);  // 0062AEDE push 0xC1165808
    Push(c, 0xC1165808u);  // 0062AEE3 push 0xC1165808
    Push(c, c.eax);  // 0062AEE8 push eax
    CallAt(c, R32(0x922710u), 0x0062AEEF);  // 0062AEE9 call [0x00922710]
    c.ecx = R32(c.esp + 0x34u);  // 0062AEEF mov ecx, [esp+0x34]
    Push(c, c.ecx);  // 0062AEF3 push ecx
    c.edx = c.esp + 0x60u;  // 0062AEF4 lea edx, [esp+0x60]
    Push(c, c.edx);  // 0062AEF8 push edx
    CallAt(c, R32(0x922AC0u), 0x0062AEFF);  // 0062AEF9 call [0x00922AC0]
    c.ecx = R32(c.eax);  // 0062AEFF mov ecx, [eax]
    W32(c.esp + 0x4Cu, c.ecx);  // 0062AF01 mov [esp+0x4C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0062AF05 mov edx, [eax+0x04]
    c.ecx = R32(c.esp + 0x3Cu);  // 0062AF08 mov ecx, [esp+0x3C]
    W32(c.esp + 0x50u, c.edx);  // 0062AF0C mov [esp+0x50], edx
    c.eax = R32(c.eax + 0x8u);  // 0062AF10 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 0062AF13 push ecx
    c.edx = c.esp + 0x74u;  // 0062AF14 lea edx, [esp+0x74]
    Push(c, c.edx);  // 0062AF18 push edx
    W32(c.esp + 0x5Cu, c.eax);  // 0062AF19 mov [esp+0x5C], eax
    CallAt(c, R32(0x922AB8u), 0x0062AF23);  // 0062AF1D call [0x00922AB8]
    c.ecx = R32(c.eax);  // 0062AF23 mov ecx, [eax]
    W32(c.esp + 0x60u, c.ecx);  // 0062AF25 mov [esp+0x60], ecx
    c.edx = R32(c.eax + 0x4u);  // 0062AF29 mov edx, [eax+0x04]
    c.ecx = R32(0x921F04u);  // 0062AF2C mov ecx, [0x00921F04]
    W32(c.esp + 0x64u, c.edx);  // 0062AF32 mov [esp+0x64], edx
    c.eax = R32(c.eax + 0x8u);  // 0062AF36 mov eax, [eax+0x08]
    c.edx = R32(0x8C9F80u);  // 0062AF39 mov edx, [0x008C9F80]
    Push(c, c.edx);  // 0062AF3F push edx
    W32(c.esp + 0x6Cu, c.eax);  // 0062AF40 mov [esp+0x6C], eax
    c.eax = R32(c.ecx + 0x880u);  // 0062AF44 mov eax, [ecx+0x880]
    c.ecx = c.esp + 0x58u;  // 0062AF4A lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 0062AF4E push ecx
    c.edx = c.esp + 0x68u;  // 0062AF4F lea edx, [esp+0x68]
    Push(c, c.edx);  // 0062AF53 push edx
    Push(c, 0x54E3B2B6u);  // 0062AF54 push 0x54E3B2B6
    Push(c, c.eax);  // 0062AF59 push eax
    CallAt(c, R32(0x9224C0u), 0x0062AF60);  // 0062AF5A call [0x009224C0]
    c.esp = c.esp + 0x4Cu;  // 0062AF60 add esp, 0x4C
    Push(c, 0x810DA0u);  // 0062AF63 push 0x810DA0
    c.ecx = c.esp + 0x18u;  // 0062AF68 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0062AF71);  // 0062AF6C call 0x0011EB50
    c.eax = R32(0x921F04u);  // 0062AF71 mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x880u);  // 0062AF76 mov eax, [eax+0x880]
    Push(c, 0x0u);  // 0062AF7C push 0x00
    Push(c, 0x87C3B29Fu);  // 0062AF7E push 0x87C3B29F
    c.ecx = c.esp + 0x1Cu;  // 0062AF83 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0062AF87 push ecx
    Push(c, c.eax);  // 0062AF88 push eax
    W32(c.esp + 0x64u, 0x3u);  // 0062AF89 mov dword ptr [esp+0x64], 0x03
    CallAt(c, R32(0x92220Cu), 0x0062AF97);  // 0062AF91 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0062AF97 add esp, 0x10
    ua = c.eax; ub = c.esi;
    c.ecx = c.esp + 0x14u;  // 0062AF9C lea ecx, [esp+0x14]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 0062AFA0 setnz bl
    W32(c.esp + 0x54u, c.esi);  // 0062AFA3 mov [esp+0x54], esi
    CallAt(c, 0x0011D640, 0x0062AFAC);  // 0062AFA7 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 0062AFAE jz 0x0062AFD3
        c.edx = R32(0x921F04u);  // 0062AFB0 mov edx, [0x00921F04]
        c.eax = 0x87C3B29Fu;  // 0062AFB6 mov eax, 0x87C3B29F
        Push(c, c.eax);  // 0062AFBB push eax
        Push(c, c.ecx);  // 0062AFBC push ecx
        c.ecx = R32(c.edx + 0x880u);  // 0062AFBD mov ecx, [edx+0x880]
        c.eax = c.esp;  // 0062AFC3 mov eax, esp
        W32(c.esp + 0x1Cu, c.esp);  // 0062AFC5 mov [esp+0x1C], esp
        W32(c.eax, c.ecx);  // 0062AFC9 mov [eax], ecx
        CallAt(c, 0x0011E570, 0x0062AFD0);  // 0062AFCB call 0x0011E570
        c.esp = c.esp + 0x8u;  // 0062AFD0 add esp, 0x08
    }
    Push(c, 0x810D84u);  // 0062AFD3 push 0x810D84
    c.ecx = c.esp + 0x18u;  // 0062AFD8 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0062AFE1);  // 0062AFDC call 0x0011EB50
    c.edx = R32(0x921F04u);  // 0062AFE1 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x958u);  // 0062AFE7 mov eax, [edx+0x958]
    Push(c, 0x0u);  // 0062AFED push 0x00
    Push(c, 0x87C3B29Fu);  // 0062AFEF push 0x87C3B29F
    c.ecx = c.esp + 0x1Cu;  // 0062AFF4 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0062AFF8 push ecx
    Push(c, c.eax);  // 0062AFF9 push eax
    W32(c.esp + 0x64u, 0x4u);  // 0062AFFA mov dword ptr [esp+0x64], 0x04
    CallAt(c, R32(0x92220Cu), 0x0062B008);  // 0062B002 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0062B008 add esp, 0x10
    ua = c.eax; ub = c.esi;
    c.ecx = c.esp + 0x14u;  // 0062B00D lea ecx, [esp+0x14]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 0062B011 setnz bl
    W32(c.esp + 0x54u, c.esi);  // 0062B014 mov [esp+0x54], esi
    CallAt(c, 0x0011D640, 0x0062B01D);  // 0062B018 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 0062B01F jz 0x0062B044
        c.edx = R32(0x921F04u);  // 0062B021 mov edx, [0x00921F04]
        c.eax = 0x87C3B29Fu;  // 0062B027 mov eax, 0x87C3B29F
        Push(c, c.eax);  // 0062B02C push eax
        Push(c, c.ecx);  // 0062B02D push ecx
        c.ecx = R32(c.edx + 0x958u);  // 0062B02E mov ecx, [edx+0x958]
        c.eax = c.esp;  // 0062B034 mov eax, esp
        W32(c.esp + 0x1Cu, c.esp);  // 0062B036 mov [esp+0x1C], esp
        W32(c.eax, c.ecx);  // 0062B03A mov [eax], ecx
        CallAt(c, 0x0011E570, 0x0062B041);  // 0062B03C call 0x0011E570
        c.esp = c.esp + 0x8u;  // 0062B041 add esp, 0x08
    }
    Push(c, 0x810D68u);  // 0062B044 push 0x810D68
    c.ecx = c.esp + 0x18u;  // 0062B049 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0062B052);  // 0062B04D call 0x0011EB50
    c.edx = R32(0x921F04u);  // 0062B052 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x880u);  // 0062B058 mov eax, [edx+0x880]
    Push(c, 0x0u);  // 0062B05E push 0x00
    Push(c, 0x87C3B29Fu);  // 0062B060 push 0x87C3B29F
    c.ecx = c.esp + 0x1Cu;  // 0062B065 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0062B069 push ecx
    Push(c, c.eax);  // 0062B06A push eax
    W32(c.esp + 0x64u, 0x5u);  // 0062B06B mov dword ptr [esp+0x64], 0x05
    CallAt(c, R32(0x92220Cu), 0x0062B079);  // 0062B073 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0062B079 add esp, 0x10
    ua = c.eax; ub = c.esi;
    c.ecx = c.esp + 0x14u;  // 0062B07E lea ecx, [esp+0x14]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 0062B082 setnz bl
    W32(c.esp + 0x54u, c.esi);  // 0062B085 mov [esp+0x54], esi
    CallAt(c, 0x0011D640, 0x0062B08E);  // 0062B089 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 0062B090 jz 0x0062B0B5
        c.edx = R32(0x921F04u);  // 0062B092 mov edx, [0x00921F04]
        c.eax = 0x87C3B29Fu;  // 0062B098 mov eax, 0x87C3B29F
        Push(c, c.eax);  // 0062B09D push eax
        Push(c, c.ecx);  // 0062B09E push ecx
        c.ecx = R32(c.edx + 0x880u);  // 0062B09F mov ecx, [edx+0x880]
        c.eax = c.esp;  // 0062B0A5 mov eax, esp
        W32(c.esp + 0x1Cu, c.esp);  // 0062B0A7 mov [esp+0x1C], esp
        W32(c.eax, c.ecx);  // 0062B0AB mov [eax], ecx
        CallAt(c, 0x0011E570, 0x0062B0B2);  // 0062B0AD call 0x0011E570
        c.esp = c.esp + 0x8u;  // 0062B0B2 add esp, 0x08
    }
    Push(c, 0x810D4Cu);  // 0062B0B5 push 0x810D4C
    c.ecx = c.esp + 0x18u;  // 0062B0BA lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0062B0C3);  // 0062B0BE call 0x0011EB50
    c.edx = R32(0x921F04u);  // 0062B0C3 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x880u);  // 0062B0C9 mov eax, [edx+0x880]
    Push(c, 0x0u);  // 0062B0CF push 0x00
    Push(c, 0x87C3B29Fu);  // 0062B0D1 push 0x87C3B29F
    c.ecx = c.esp + 0x1Cu;  // 0062B0D6 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0062B0DA push ecx
    Push(c, c.eax);  // 0062B0DB push eax
    W32(c.esp + 0x64u, 0x6u);  // 0062B0DC mov dword ptr [esp+0x64], 0x06
    CallAt(c, R32(0x92220Cu), 0x0062B0EA);  // 0062B0E4 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0062B0EA add esp, 0x10
    ua = c.eax; ub = c.esi;
    c.ecx = c.esp + 0x14u;  // 0062B0EF lea ecx, [esp+0x14]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 0062B0F3 setnz bl
    W32(c.esp + 0x54u, c.esi);  // 0062B0F6 mov [esp+0x54], esi
    CallAt(c, 0x0011D640, 0x0062B0FF);  // 0062B0FA call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 0062B101 jz 0x0062B126
        c.edx = R32(0x921F04u);  // 0062B103 mov edx, [0x00921F04]
        c.eax = 0x87C3B29Fu;  // 0062B109 mov eax, 0x87C3B29F
        Push(c, c.eax);  // 0062B10E push eax
        Push(c, c.ecx);  // 0062B10F push ecx
        c.ecx = R32(c.edx + 0x880u);  // 0062B110 mov ecx, [edx+0x880]
        c.eax = c.esp;  // 0062B116 mov eax, esp
        W32(c.esp + 0x1Cu, c.esp);  // 0062B118 mov [esp+0x1C], esp
        W32(c.eax, c.ecx);  // 0062B11C mov [eax], ecx
        CallAt(c, 0x0011E570, 0x0062B123);  // 0062B11E call 0x0011E570
        c.esp = c.esp + 0x8u;  // 0062B123 add esp, 0x08
    }
    c.eax = R32(0x921F04u);  // 0062B126 mov eax, [0x00921F04]
    c.edx = R32(c.eax + 0x7F8u);  // 0062B12B mov edx, [eax+0x7F8]
    c.eax = R32(c.eax + 0x880u);  // 0062B131 mov eax, [eax+0x880]
    Push(c, c.edx);  // 0062B137 push edx
    Push(c, c.eax);  // 0062B138 push eax
    CallAt(c, R32(0x92268Cu), 0x0062B13F);  // 0062B139 call [0x0092268C]
    Push(c, 0x0u);  // 0062B13F push 0x00
    CallAt(c, 0x0011E540, 0x0062B146);  // 0062B141 call 0x0011E540
    c.esp = c.esp + 0x8u;  // 0062B146 add esp, 0x08
    c.ecx = c.esp;  // 0062B149 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0062B14B mov [esp+0x18], esp
    Push(c, 0x834298u);  // 0062B14F push 0x834298
    CallAt(c, 0x0011EB50, 0x0062B159);  // 0062B154 call 0x0011EB50
    c.ecx = c.esp + 0x18u;  // 0062B159 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0062B15D push ecx
    CallAt(c, 0x001AA3B0, 0x0062B163);  // 0062B15E call 0x001AA3B0
    c.edx = R32(0x921F04u);  // 0062B163 mov edx, [0x00921F04]
    Push(c, c.eax);  // 0062B169 push eax
    c.eax = R32(c.edx + 0x7F8u);  // 0062B16A mov eax, [edx+0x7F8]
    Push(c, c.eax);  // 0062B170 push eax
    CallAt(c, R32(0x922618u), 0x0062B177);  // 0062B171 call [0x00922618]
    Push(c, 0x40400000u);  // 0062B177 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x0062B181);  // 0062B17C call 0x0011E4F0
    c.ecx = R32(0x921F04u);  // 0062B181 mov ecx, [0x00921F04]
    c.edx = R32(c.ecx + 0x958u);  // 0062B187 mov edx, [ecx+0x958]
    Push(c, 0x738B1A5u);  // 0062B18D push 0x738B1A5
    Push(c, 0x70B89A4u);  // 0062B192 push 0x70B89A4
    Push(c, 0xC1165808u);  // 0062B197 push 0xC1165808
    Push(c, c.edx);  // 0062B19C push edx
    CallAt(c, R32(0x922710u), 0x0062B1A3);  // 0062B19D call [0x00922710]
    c.eax = R32(0x921F04u);  // 0062B1A3 mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x880u);  // 0062B1A8 mov ecx, [eax+0x880]
    Push(c, 0x738B1A5u);  // 0062B1AE push 0x738B1A5
    Push(c, 0x70B89A4u);  // 0062B1B3 push 0x70B89A4
    Push(c, 0xC1165808u);  // 0062B1B8 push 0xC1165808
    Push(c, c.ecx);  // 0062B1BD push ecx
    CallAt(c, R32(0x922710u), 0x0062B1C4);  // 0062B1BE call [0x00922710]
    c.eax = R32(0x921F04u);  // 0062B1C4 mov eax, [0x00921F04]
    c.esp = c.esp + 0x34u;  // 0062B1C9 add esp, 0x34
    if (c.eax != 0) {  // 0062B1CE jz 0x0062B1D5
        c.esi = c.eax + 0x4u;  // 0062B1D0 lea esi, [eax+0x04]
        goto loc_0062B1D7;  // 0062B1D3 jmp 0x0062B1D7
    }
    c.esi = 0u;  // 0062B1D5 xor esi, esi
loc_0062B1D7:
    c.edx = c.esp + 0x18u;  // 0062B1D7 lea edx, [esp+0x18]
    Push(c, 0x80F284u);  // 0062B1DB push 0x80F284
    Push(c, c.edx);  // 0062B1E0 push edx
    CallAt(c, 0x0011D890, 0x0062B1E6);  // 0062B1E1 call 0x0011D890
    c.eax = R32(c.eax);  // 0062B1E6 mov eax, [eax]
    c.ecx = R32(c.esi);  // 0062B1E8 mov ecx, [esi]
    Push(c, c.eax);  // 0062B1EA push eax
    Push(c, c.ecx);  // 0062B1EB push ecx
    CallAt(c, R32(0x9221A4u), 0x0062B1F2);  // 0062B1EC call [0x009221A4]
    c.ecx = R32(c.esp + 0x5Cu);  // 0062B1F2 mov ecx, [esp+0x5C]
    c.esp = c.esp + 0x10u;  // 0062B1F6 add esp, 0x10
    c.edi = Pop(c);  // 0062B1F9 pop edi
    c.esi = Pop(c);  // 0062B1FA pop esi
    W32(c.fs_base, c.ecx);  // 0062B1FB mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0062B202 pop ebx
    c.esp = c.esp + 0x4Cu;  // 0062B203 add esp, 0x4C
    return Ret(c);  // 0062B206 ret
}

// BroLvl_piano_lupo_Event6BunkerRagdolls_Wait_62CD60 (0062CD60): the texts ev6_bunker_ragdoll1, ev6_bunker_ragdoll2, targetname, ev6_ragdoll1_node, ev6_ragdoll2_node, ev6_bunker_blow, trigger, PIA_Scream_1, PIA_Scream_2, Bip01 Spine, 140, ev6_start_battle; calls ScriptString_FromText, ScriptString_Release, Scr_Wait, ScrWait_NotifyName, ScriptString_Copy, Mission_StartThread13D650, Mission_Call128430_EntPos, BroScr_GetFriendlyChainNode, Scr_WaitTill; the script interface's 0x9221C4, 0x922520, 0x9221CC, 0x922928, 0x92216C, 0x922BA0, 0x922B20, 0x9226F8, 0x9221A4, 0x9221DC, 0x922618, 0x922540; an SEH frame
void BroLvl_piano_lupo_Event6BunkerRagdolls_Wait_62CD60(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0062CD60 push 0xFFFFFFFF
    Push(c, 0x355A69u);  // 0062CD62 push 0x355A69
    c.eax = R32(c.fs_base);  // 0062CD67 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0062CD6D push eax
    W32(c.fs_base, c.esp);  // 0062CD6E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x48u;  // 0062CD75 sub esp, 0x48
    Push(c, c.ebx);  // 0062CD78 push ebx
    Push(c, c.ebp);  // 0062CD79 push ebp
    Push(c, c.esi);  // 0062CD7A push esi
    Push(c, c.edi);  // 0062CD7B push edi
    Push(c, 0x810F08u);  // 0062CD7C push 0x810F08
    c.ecx = c.esp + 0x14u;  // 0062CD81 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0062CD8A);  // 0062CD85 call 0x0011EB50
    Push(c, 0x0u);  // 0062CD8A push 0x00
    Push(c, 0x0u);  // 0062CD8C push 0x00
    Push(c, 0x0u);  // 0062CD8E push 0x00
    c.eax = c.esp + 0x1Cu;  // 0062CD90 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0062CD94 push 0xD786B4C
    Push(c, c.eax);  // 0062CD99 push eax
    W32(c.esp + 0x74u, 0x0u);  // 0062CD9A mov dword ptr [esp+0x74], 0x00
    CallAt(c, R32(0x9221C4u), 0x0062CDA8);  // 0062CDA2 call [0x009221C4]
    c.esi = c.eax;  // 0062CDA8 mov esi, eax
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 0062CDAA or ebx, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 0062CDAD add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0062CDB0 lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, c.esi);  // 0062CDB4 mov [esp+0x20], esi
    W32(c.esp + 0x60u, c.ebx);  // 0062CDB8 mov [esp+0x60], ebx
    CallAt(c, 0x0011D640, 0x0062CDC1);  // 0062CDBC call 0x0011D640
    Push(c, 0x0u);  // 0062CDC1 push 0x00
    Push(c, c.esi);  // 0062CDC3 push esi
    CallAt(c, R32(0x922520u), 0x0062CDCA);  // 0062CDC4 call [0x00922520]
    c.esp = c.esp + 0x8u;  // 0062CDCA add esp, 0x08
    Push(c, 0x810EF4u);  // 0062CDCD push 0x810EF4
    c.ecx = c.esp + 0x14u;  // 0062CDD2 lea ecx, [esp+0x14]
    c.edi = c.eax;  // 0062CDD6 mov edi, eax
    CallAt(c, 0x0011EB50, 0x0062CDDD);  // 0062CDD8 call 0x0011EB50
    Push(c, 0x0u);  // 0062CDDD push 0x00
    Push(c, 0x0u);  // 0062CDDF push 0x00
    Push(c, 0x0u);  // 0062CDE1 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 0062CDE3 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0062CDE7 push 0xD786B4C
    Push(c, c.ecx);  // 0062CDEC push ecx
    W32(c.esp + 0x74u, 0x1u);  // 0062CDED mov dword ptr [esp+0x74], 0x01
    CallAt(c, R32(0x9221C4u), 0x0062CDFB);  // 0062CDF5 call [0x009221C4]
    c.esi = c.eax;  // 0062CDFB mov esi, eax
    c.esp = c.esp + 0x14u;  // 0062CDFD add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0062CE00 lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, c.esi);  // 0062CE04 mov [esp+0x24], esi
    W32(c.esp + 0x60u, c.ebx);  // 0062CE08 mov [esp+0x60], ebx
    CallAt(c, 0x0011D640, 0x0062CE11);  // 0062CE0C call 0x0011D640
    Push(c, 0x0u);  // 0062CE11 push 0x00
    Push(c, c.esi);  // 0062CE13 push esi
    CallAt(c, R32(0x922520u), 0x0062CE1A);  // 0062CE14 call [0x00922520]
    c.esp = c.esp + 0x8u;  // 0062CE1A add esp, 0x08
    Push(c, 0x82DDA8u);  // 0062CE1D push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 0062CE22 lea ecx, [esp+0x18]
    c.esi = c.eax;  // 0062CE26 mov esi, eax
    CallAt(c, 0x0011EB50, 0x0062CE2D);  // 0062CE28 call 0x0011EB50
    Push(c, 0x810EE0u);  // 0062CE2D push 0x810EE0
    c.ecx = c.esp + 0x14u;  // 0062CE32 lea ecx, [esp+0x14]
    W32(c.esp + 0x64u, 0x2u);  // 0062CE36 mov dword ptr [esp+0x64], 0x02
    CallAt(c, 0x0011EB50, 0x0062CE43);  // 0062CE3E call 0x0011EB50
    Push(c, 0x0u);  // 0062CE43 push 0x00
    Push(c, 0x0u);  // 0062CE45 push 0x00
    c.edx = c.esp + 0x1Cu;  // 0062CE47 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0062CE4B push edx
    c.eax = c.esp + 0x1Cu;  // 0062CE4C lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0062CE50 push eax
    W8(c.esp + 0x70u, uint8_t(0x3u));  // 0062CE51 mov byte ptr [esp+0x70], 0x03
    CallAt(c, R32(0x9221CCu), 0x0062CE5C);  // 0062CE56 call [0x009221CC]
    c.ebp = c.eax;  // 0062CE5C mov ebp, eax
    c.esp = c.esp + 0x10u;  // 0062CE5E add esp, 0x10
    if (c.ebp == c.ebx) {  // 0062CE63 jnz 0x0062CE67
        c.ebp = 0u;  // 0062CE65 xor ebp, ebp
    }
    c.ecx = c.esp + 0x10u;  // 0062CE67 lea ecx, [esp+0x10]
    W8(c.esp + 0x60u, uint8_t(0x2u));  // 0062CE6B mov byte ptr [esp+0x60], 0x02
    CallAt(c, 0x0011D640, 0x0062CE75);  // 0062CE70 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0062CE75 lea ecx, [esp+0x14]
    W32(c.esp + 0x60u, c.ebx);  // 0062CE79 mov [esp+0x60], ebx
    CallAt(c, 0x0011D640, 0x0062CE82);  // 0062CE7D call 0x0011D640
    Push(c, 0x82DDA8u);  // 0062CE82 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0062CE87 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0062CE90);  // 0062CE8B call 0x0011EB50
    Push(c, 0x810ECCu);  // 0062CE90 push 0x810ECC
    c.ecx = c.esp + 0x18u;  // 0062CE95 lea ecx, [esp+0x18]
    W32(c.esp + 0x64u, 0x4u);  // 0062CE99 mov dword ptr [esp+0x64], 0x04
    CallAt(c, 0x0011EB50, 0x0062CEA6);  // 0062CEA1 call 0x0011EB50
    Push(c, 0x0u);  // 0062CEA6 push 0x00
    Push(c, 0x0u);  // 0062CEA8 push 0x00
    c.ecx = c.esp + 0x18u;  // 0062CEAA lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0062CEAE push ecx
    c.edx = c.esp + 0x20u;  // 0062CEAF lea edx, [esp+0x20]
    Push(c, c.edx);  // 0062CEB3 push edx
    W8(c.esp + 0x70u, uint8_t(0x5u));  // 0062CEB4 mov byte ptr [esp+0x70], 0x05
    CallAt(c, R32(0x9221CCu), 0x0062CEBF);  // 0062CEB9 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0062CEBF add esp, 0x10
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x18u, c.eax);  // 0062CEC4 mov [esp+0x18], eax
    if (ua == ub) {  // 0062CEC8 jnz 0x0062CED2
        W32(c.esp + 0x18u, 0x0u);  // 0062CECA mov dword ptr [esp+0x18], 0x00
    }
    c.ecx = c.esp + 0x14u;  // 0062CED2 lea ecx, [esp+0x14]
    W8(c.esp + 0x60u, uint8_t(0x4u));  // 0062CED6 mov byte ptr [esp+0x60], 0x04
    CallAt(c, 0x0011D640, 0x0062CEE0);  // 0062CEDB call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0062CEE0 lea ecx, [esp+0x10]
    W32(c.esp + 0x60u, c.ebx);  // 0062CEE4 mov [esp+0x60], ebx
    CallAt(c, 0x0011D640, 0x0062CEED);  // 0062CEE8 call 0x0011D640
    Push(c, 0x10u);  // 0062CEED push 0x10
    CallAt(c, R32(0x922928u), 0x0062CEF5);  // 0062CEEF call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0062CEF5 add esp, 0x04
    if (c.eax != 0) {  // 0062CEFA jz 0x0062CF11
        W32(c.eax, 0x7F4AACu);  // 0062CEFC mov dword ptr [eax], 0x7F4AAC
        W32(c.eax + 0x4u, 0x610AB0u);  // 0062CF02 mov dword ptr [eax+0x04], 0x610AB0
        W32(c.eax + 0x8u, c.edi);  // 0062CF09 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.ebp);  // 0062CF0C mov [eax+0x0C], ebp
        goto loc_0062CF13;  // 0062CF0F jmp 0x0062CF13
    }
    c.eax = 0u;  // 0062CF11 xor eax, eax
loc_0062CF13:
    Push(c, 0x0u);  // 0062CF13 push 0x00
    Push(c, c.eax);  // 0062CF15 push eax
    Push(c, c.edi);  // 0062CF16 push edi
    Push(c, 0x0u);  // 0062CF17 push 0x00
    Push(c, 0x0u);  // 0062CF19 push 0x00
    Push(c, 0x0u);  // 0062CF1B push 0x00
    CallAt(c, R32(0x92216Cu), 0x0062CF23);  // 0062CF1D call [0x0092216C]
    Push(c, 0xCu);  // 0062CF23 push 0x0C
    CallAt(c, R32(0x922928u), 0x0062CF2B);  // 0062CF25 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 0062CF2B add esp, 0x1C
    ua = c.eax;
    c.ebp = 0x625290u;  // 0062CF30 mov ebp, 0x625290
    if (ua != 0) {  // 0062CF35 jz 0x0062CF45
        W32(c.eax, 0x7F5BA0u);  // 0062CF37 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.ebp);  // 0062CF3D mov [eax+0x04], ebp
        W32(c.eax + 0x8u, c.edi);  // 0062CF40 mov [eax+0x08], edi
        goto loc_0062CF47;  // 0062CF43 jmp 0x0062CF47
    }
    c.eax = 0u;  // 0062CF45 xor eax, eax
loc_0062CF47:
    Push(c, 0x0u);  // 0062CF47 push 0x00
    Push(c, c.eax);  // 0062CF49 push eax
    Push(c, c.edi);  // 0062CF4A push edi
    Push(c, 0x0u);  // 0062CF4B push 0x00
    Push(c, 0x0u);  // 0062CF4D push 0x00
    Push(c, 0x0u);  // 0062CF4F push 0x00
    CallAt(c, R32(0x92216Cu), 0x0062CF57);  // 0062CF51 call [0x0092216C]
    Push(c, 0x3FC00000u);  // 0062CF57 push 0x3FC00000
    CallAt(c, 0x0011E4F0, 0x0062CF61);  // 0062CF5C call 0x0011E4F0
    Push(c, 0x10u);  // 0062CF61 push 0x10
    CallAt(c, R32(0x922928u), 0x0062CF69);  // 0062CF63 call [0x00922928]
    c.esp = c.esp + 0x20u;  // 0062CF69 add esp, 0x20
    if (c.eax != 0) {  // 0062CF6E jz 0x0062CF89
        c.ecx = R32(c.esp + 0x18u);  // 0062CF70 mov ecx, [esp+0x18]
        W32(c.eax, 0x7F4AACu);  // 0062CF74 mov dword ptr [eax], 0x7F4AAC
        W32(c.eax + 0x4u, 0x610AB0u);  // 0062CF7A mov dword ptr [eax+0x04], 0x610AB0
        W32(c.eax + 0x8u, c.esi);  // 0062CF81 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 0062CF84 mov [eax+0x0C], ecx
        goto loc_0062CF8B;  // 0062CF87 jmp 0x0062CF8B
    }
    c.eax = 0u;  // 0062CF89 xor eax, eax
loc_0062CF8B:
    Push(c, 0x0u);  // 0062CF8B push 0x00
    Push(c, c.eax);  // 0062CF8D push eax
    Push(c, c.esi);  // 0062CF8E push esi
    Push(c, 0x0u);  // 0062CF8F push 0x00
    Push(c, 0x0u);  // 0062CF91 push 0x00
    Push(c, 0x0u);  // 0062CF93 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0062CF9B);  // 0062CF95 call [0x0092216C]
    Push(c, 0xCu);  // 0062CF9B push 0x0C
    CallAt(c, R32(0x922928u), 0x0062CFA3);  // 0062CF9D call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 0062CFA3 add esp, 0x1C
    if (c.eax != 0) {  // 0062CFA8 jz 0x0062CFB8
        W32(c.eax, 0x7F5BA0u);  // 0062CFAA mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.ebp);  // 0062CFB0 mov [eax+0x04], ebp
        W32(c.eax + 0x8u, c.esi);  // 0062CFB3 mov [eax+0x08], esi
        goto loc_0062CFBA;  // 0062CFB6 jmp 0x0062CFBA
    }
    c.eax = 0u;  // 0062CFB8 xor eax, eax
loc_0062CFBA:
    Push(c, 0x0u);  // 0062CFBA push 0x00
    Push(c, c.eax);  // 0062CFBC push eax
    Push(c, c.esi);  // 0062CFBD push esi
    Push(c, 0x0u);  // 0062CFBE push 0x00
    Push(c, 0x0u);  // 0062CFC0 push 0x00
    Push(c, 0x0u);  // 0062CFC2 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0062CFCA);  // 0062CFC4 call [0x0092216C]
    c.edx = R32(c.esp + 0x38u);  // 0062CFCA mov edx, [esp+0x38]
    Push(c, c.edx);  // 0062CFCE push edx
    c.eax = c.esp + 0x5Cu;  // 0062CFCF lea eax, [esp+0x5C]
    Push(c, c.eax);  // 0062CFD3 push eax
    CallAt(c, R32(0x922BA0u), 0x0062CFDA);  // 0062CFD4 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 0062CFDA mov ecx, [eax]
    W32(c.esp + 0x48u, c.ecx);  // 0062CFDC mov [esp+0x48], ecx
    c.edx = R32(c.eax + 0x4u);  // 0062CFE0 mov edx, [eax+0x04]
    W32(c.esp + 0x4Cu, c.edx);  // 0062CFE3 mov [esp+0x4C], edx
    c.eax = R32(c.eax + 0x8u);  // 0062CFE7 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x6Cu;  // 0062CFEA lea ecx, [esp+0x6C]
    Push(c, c.edi);  // 0062CFEE push edi
    Push(c, c.ecx);  // 0062CFEF push ecx
    W32(c.esp + 0x58u, c.eax);  // 0062CFF0 mov [esp+0x58], eax
    CallAt(c, R32(0x922B20u), 0x0062CFFA);  // 0062CFF4 call [0x00922B20]
    c.edx = R32(c.eax);  // 0062CFFA mov edx, [eax]
    W32(c.esp + 0x5Cu, c.edx);  // 0062CFFC mov [esp+0x5C], edx
    c.ecx = R32(c.eax + 0x4u);  // 0062D000 mov ecx, [eax+0x04]
    W32(c.esp + 0x60u, c.ecx);  // 0062D003 mov [esp+0x60], ecx
    c.edx = R32(c.eax + 0x8u);  // 0062D007 mov edx, [eax+0x08]
    Push(c, 0x1u);  // 0062D00A push 0x01
    c.eax = c.esp + 0x54u;  // 0062D00C lea eax, [esp+0x54]
    Push(c, c.eax);  // 0062D010 push eax
    c.ecx = c.esp + 0x64u;  // 0062D011 lea ecx, [esp+0x64]
    Push(c, c.ecx);  // 0062D015 push ecx
    Push(c, c.edi);  // 0062D016 push edi
    W32(c.esp + 0x74u, c.edx);  // 0062D017 mov [esp+0x74], edx
    CallAt(c, R32(0x9226F8u), 0x0062D021);  // 0062D01B call [0x009226F8]
    c.edx = R32(c.esp + 0x5Cu);  // 0062D021 mov edx, [esp+0x5C]
    Push(c, c.edx);  // 0062D025 push edx
    c.eax = c.esp + 0x88u;  // 0062D026 lea eax, [esp+0x88]
    Push(c, c.eax);  // 0062D02D push eax
    CallAt(c, R32(0x922BA0u), 0x0062D034);  // 0062D02E call [0x00922BA0]
    c.ecx = R32(c.eax);  // 0062D034 mov ecx, [eax]
    W32(c.esp + 0x74u, c.ecx);  // 0062D036 mov [esp+0x74], ecx
    c.edx = R32(c.eax + 0x4u);  // 0062D03A mov edx, [eax+0x04]
    c.esp = c.esp + 0x40u;  // 0062D03D add esp, 0x40
    W32(c.esp + 0x38u, c.edx);  // 0062D040 mov [esp+0x38], edx
    c.eax = R32(c.eax + 0x8u);  // 0062D044 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x40u;  // 0062D047 lea ecx, [esp+0x40]
    Push(c, c.esi);  // 0062D04B push esi
    Push(c, c.ecx);  // 0062D04C push ecx
    W32(c.esp + 0x44u, c.eax);  // 0062D04D mov [esp+0x44], eax
    CallAt(c, R32(0x922B20u), 0x0062D057);  // 0062D051 call [0x00922B20]
    c.edx = R32(c.eax);  // 0062D057 mov edx, [eax]
    W32(c.esp + 0x30u, c.edx);  // 0062D059 mov [esp+0x30], edx
    c.ecx = R32(c.eax + 0x4u);  // 0062D05D mov ecx, [eax+0x04]
    W32(c.esp + 0x34u, c.ecx);  // 0062D060 mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x8u);  // 0062D064 mov edx, [eax+0x08]
    Push(c, 0x1u);  // 0062D067 push 0x01
    c.eax = c.esp + 0x40u;  // 0062D069 lea eax, [esp+0x40]
    Push(c, c.eax);  // 0062D06D push eax
    c.ecx = c.esp + 0x38u;  // 0062D06E lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 0062D072 push ecx
    Push(c, c.esi);  // 0062D073 push esi
    W32(c.esp + 0x48u, c.edx);  // 0062D074 mov [esp+0x48], edx
    CallAt(c, R32(0x9226F8u), 0x0062D07E);  // 0062D078 call [0x009226F8]
    c.esp = c.esp + 0x18u;  // 0062D07E add esp, 0x18
    Push(c, 0x8105A8u);  // 0062D081 push 0x8105A8
    c.ecx = c.esp + 0x1Cu;  // 0062D086 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0062D08F);  // 0062D08A call 0x0011EB50
    Push(c, 0x83AA58u);  // 0062D08F push 0x83AA58
    Push(c, c.ecx);  // 0062D094 push ecx
    W32(c.esp + 0x2Cu, c.esp);  // 0062D095 mov [esp+0x2C], esp
    c.ebp = c.esp;  // 0062D099 mov ebp, esp
    Push(c, 0x0u);  // 0062D09B push 0x00
    Push(c, 0x0u);  // 0062D09D push 0x00
    Push(c, 0x0u);  // 0062D09F push 0x00
    c.edx = c.esp + 0x2Cu;  // 0062D0A1 lea edx, [esp+0x2C]
    Push(c, 0xD786B4Cu);  // 0062D0A5 push 0xD786B4C
    Push(c, c.edx);  // 0062D0AA push edx
    W32(c.esp + 0x7Cu, 0x6u);  // 0062D0AB mov dword ptr [esp+0x7C], 0x06
    CallAt(c, R32(0x9221C4u), 0x0062D0B9);  // 0062D0B3 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0062D0B9 add esp, 0x14
    W32(c.ebp, c.eax);  // 0062D0BC mov [ebp], eax
    CallAt(c, 0x0011E750, 0x0062D0C4);  // 0062D0BF call 0x0011E750
    c.esp = c.esp + 0x8u;  // 0062D0C4 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 0062D0C7 lea ecx, [esp+0x18]
    W32(c.esp + 0x60u, c.ebx);  // 0062D0CB mov [esp+0x60], ebx
    CallAt(c, 0x0011D640, 0x0062D0D4);  // 0062D0CF call 0x0011D640
    Push(c, c.ecx);  // 0062D0D4 push ecx
    c.ecx = c.esp;  // 0062D0D5 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0062D0D7 mov [esp+0x28], esp
    Push(c, 0x922E90u);  // 0062D0DB push 0x922E90
    CallAt(c, 0x0011D5E0, 0x0062D0E5);  // 0062D0E0 call 0x0011D5E0
    Push(c, c.ecx);  // 0062D0E5 push ecx
    c.eax = c.esp;  // 0062D0E6 mov eax, esp
    W32(c.eax, 0x0u);  // 0062D0E8 mov dword ptr [eax], 0x00
    W32(c.esp + 0x2Cu, c.esp);  // 0062D0EE mov [esp+0x2C], esp
    Push(c, c.ecx);  // 0062D0F2 push ecx
    c.eax = c.esp;  // 0062D0F3 mov eax, esp
    W32(c.eax, 0x0u);  // 0062D0F5 mov dword ptr [eax], 0x00
    W32(c.esp + 0x30u, c.esp);  // 0062D0FB mov [esp+0x30], esp
    Push(c, c.ecx);  // 0062D0FF push ecx
    c.eax = c.esp;  // 0062D100 mov eax, esp
    W32(c.eax, 0x2u);  // 0062D102 mov dword ptr [eax], 0x02
    W32(c.esp + 0x34u, c.esp);  // 0062D108 mov [esp+0x34], esp
    Push(c, c.ecx);  // 0062D10C push ecx
    c.eax = c.esp;  // 0062D10D mov eax, esp
    W32(c.eax, 0xAu);  // 0062D10F mov dword ptr [eax], 0x0A
    W32(c.esp + 0x38u, c.esp);  // 0062D115 mov [esp+0x38], esp
    Push(c, c.ecx);  // 0062D119 push ecx
    c.eax = c.esp;  // 0062D11A mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 0062D11C mov [esp+0x3C], esp
    Push(c, c.ecx);  // 0062D120 push ecx
    W32(c.eax, 0x5u);  // 0062D121 mov dword ptr [eax], 0x05
    c.ecx = R32(0x921F18u);  // 0062D127 mov ecx, [0x00921F18]
    c.eax = c.esp;  // 0062D12D mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 0062D12F mov [esp+0x40], esp
    W32(c.eax, c.ecx);  // 0062D133 mov [eax], ecx
    CallAt(c, 0x00145000, 0x0062D13A);  // 0062D135 call 0x00145000
    c.eax = R32(0x921F04u);  // 0062D13A mov eax, [0x00921F04]
    c.esp = c.esp + 0x1Cu;  // 0062D13F add esp, 0x1C
    if (c.eax != 0) {  // 0062D144 jz 0x0062D14B
        c.eax = c.eax + 0x4u;  // 0062D146 add eax, 0x04
        goto loc_0062D14D;  // 0062D149 jmp 0x0062D14D
    }
    c.eax = 0u;  // 0062D14B xor eax, eax
loc_0062D14D:
    c.eax = R32(c.eax);  // 0062D14D mov eax, [eax]
    Push(c, 0x50AA40D1u);  // 0062D14F push 0x50AA40D1
    Push(c, c.eax);  // 0062D154 push eax
    CallAt(c, R32(0x9221A4u), 0x0062D15B);  // 0062D155 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 0062D15B add esp, 0x08
    Push(c, 0x810EBCu);  // 0062D15E push 0x810EBC
    c.ecx = c.esp + 0x1Cu;  // 0062D163 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0062D16C);  // 0062D167 call 0x0011EB50
    Push(c, 0x0u);  // 0062D16C push 0x00
    Push(c, 0x0u);  // 0062D16E push 0x00
    Push(c, 0x0u);  // 0062D170 push 0x00
    c.edx = c.esp + 0x24u;  // 0062D172 lea edx, [esp+0x24]
    Push(c, c.edx);  // 0062D176 push edx
    Push(c, c.edi);  // 0062D177 push edi
    W32(c.esp + 0x74u, 0x7u);  // 0062D178 mov dword ptr [esp+0x74], 0x07
    CallAt(c, R32(0x9221DCu), 0x0062D186);  // 0062D180 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0062D186 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 0062D189 lea ecx, [esp+0x18]
    W32(c.esp + 0x60u, c.ebx);  // 0062D18D mov [esp+0x60], ebx
    CallAt(c, 0x0011D640, 0x0062D196);  // 0062D191 call 0x0011D640
    Push(c, 0x810EACu);  // 0062D196 push 0x810EAC
    c.ecx = c.esp + 0x1Cu;  // 0062D19B lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0062D1A4);  // 0062D19F call 0x0011EB50
    Push(c, 0x0u);  // 0062D1A4 push 0x00
    Push(c, 0x0u);  // 0062D1A6 push 0x00
    Push(c, 0x0u);  // 0062D1A8 push 0x00
    c.eax = c.esp + 0x24u;  // 0062D1AA lea eax, [esp+0x24]
    Push(c, c.eax);  // 0062D1AE push eax
    Push(c, c.esi);  // 0062D1AF push esi
    W32(c.esp + 0x74u, 0x8u);  // 0062D1B0 mov dword ptr [esp+0x74], 0x08
    CallAt(c, R32(0x9221DCu), 0x0062D1BE);  // 0062D1B8 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0062D1BE add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 0062D1C1 lea ecx, [esp+0x18]
    W32(c.esp + 0x60u, c.ebx);  // 0062D1C5 mov [esp+0x60], ebx
    CallAt(c, 0x0011D640, 0x0062D1CE);  // 0062D1C9 call 0x0011D640
    Push(c, c.ecx);  // 0062D1CE push ecx
    c.ecx = c.esp;  // 0062D1CF mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0062D1D1 mov [esp+0x28], esp
    Push(c, 0x7F6478u);  // 0062D1D5 push 0x7F6478
    CallAt(c, 0x0011EB50, 0x0062D1DF);  // 0062D1DA call 0x0011EB50
    LoadSS(c, 0, R32(0x83EF08u));  // 0062D1DF movss xmm0, dword ptr [0x0083EF08]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0062D1E7 movss [esp+0x28], xmm0
    c.ecx = R32(c.esp + 0x28u);  // 0062D1ED mov ecx, [esp+0x28]
    LoadSS(c, 0, R32(0x83EBC4u));  // 0062D1F1 movss xmm0, dword ptr [0x0083EBC4]
    Push(c, c.ecx);  // 0062D1F9 push ecx
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0062D1FA movss [esp+0x30], xmm0
    c.xmm[0] = X86Xmm{};  // 0062D200 xorps xmm0, xmm0
    c.eax = R32(c.esp + 0x30u);  // 0062D203 mov eax, [esp+0x30]
    c.esp = c.esp - 0xCu;  // 0062D207 sub esp, 0x0C
    c.edx = c.esp;  // 0062D20A mov edx, esp
    W32(c.edx, c.eax);  // 0062D20C mov [edx], eax
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0062D20E movss [esp+0x40], xmm0
    c.ecx = R32(c.esp + 0x40u);  // 0062D214 mov ecx, [esp+0x40]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0062D218 movss [esp+0x44], xmm0
    c.eax = R32(c.esp + 0x44u);  // 0062D21E mov eax, [esp+0x44]
    W32(c.edx + 0x4u, c.ecx);  // 0062D222 mov [edx+0x04], ecx
    Push(c, c.ecx);  // 0062D225 push ecx
    W32(c.edx + 0x8u, c.eax);  // 0062D226 mov [edx+0x08], eax
    c.eax = c.esp;  // 0062D229 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 0062D22B mov [esp+0x3C], esp
    W32(c.eax, c.edi);  // 0062D22F mov [eax], edi
    CallAt(c, 0x00132BB0, 0x0062D236);  // 0062D231 call 0x00132BB0
    c.esp = c.esp + 0x14u;  // 0062D236 add esp, 0x14
    c.ecx = c.esp;  // 0062D239 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0062D23B mov [esp+0x28], esp
    Push(c, 0x7F6478u);  // 0062D23F push 0x7F6478
    CallAt(c, 0x0011EB50, 0x0062D249);  // 0062D244 call 0x0011EB50
    LoadSS(c, 0, R32(0x83EF08u));  // 0062D249 movss xmm0, dword ptr [0x0083EF08]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0062D251 movss [esp+0x28], xmm0
    c.ecx = R32(c.esp + 0x28u);  // 0062D257 mov ecx, [esp+0x28]
    LoadSS(c, 0, R32(0x83EBC4u));  // 0062D25B movss xmm0, dword ptr [0x0083EBC4]
    Push(c, c.ecx);  // 0062D263 push ecx
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0062D264 movss [esp+0x30], xmm0
    c.xmm[0] = X86Xmm{};  // 0062D26A xorps xmm0, xmm0
    c.eax = R32(c.esp + 0x30u);  // 0062D26D mov eax, [esp+0x30]
    c.esp = c.esp - 0xCu;  // 0062D271 sub esp, 0x0C
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0062D274 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0062D27A movss [esp+0x44], xmm0
    c.edx = c.esp;  // 0062D280 mov edx, esp
    c.ecx = R32(c.esp + 0x40u);  // 0062D282 mov ecx, [esp+0x40]
    W32(c.edx, c.eax);  // 0062D286 mov [edx], eax
    c.eax = R32(c.esp + 0x44u);  // 0062D288 mov eax, [esp+0x44]
    W32(c.edx + 0x4u, c.ecx);  // 0062D28C mov [edx+0x04], ecx
    Push(c, c.ecx);  // 0062D28F push ecx
    W32(c.edx + 0x8u, c.eax);  // 0062D290 mov [edx+0x08], eax
    c.eax = c.esp;  // 0062D293 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 0062D295 mov [esp+0x3C], esp
    W32(c.eax, c.esi);  // 0062D299 mov [eax], esi
    CallAt(c, 0x00132BB0, 0x0062D2A0);  // 0062D29B call 0x00132BB0
    Push(c, 0x3F800000u);  // 0062D2A0 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0062D2AA);  // 0062D2A5 call 0x0011E4F0
    c.esp = c.esp + 0x18u;  // 0062D2AA add esp, 0x18
    c.ecx = c.esp;  // 0062D2AD mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0062D2AF mov [esp+0x28], esp
    Push(c, 0x8343D8u);  // 0062D2B3 push 0x8343D8
    CallAt(c, 0x0011EB50, 0x0062D2BD);  // 0062D2B8 call 0x0011EB50
    c.ecx = c.esp + 0x28u;  // 0062D2BD lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0062D2C1 push ecx
    CallAt(c, 0x001AA3B0, 0x0062D2C7);  // 0062D2C2 call 0x001AA3B0
    c.edx = R32(0x921F04u);  // 0062D2C7 mov edx, [0x00921F04]
    c.ecx = R32(c.edx + 0x7F8u);  // 0062D2CD mov ecx, [edx+0x7F8]
    Push(c, c.eax);  // 0062D2D3 push eax
    Push(c, c.ecx);  // 0062D2D4 push ecx
    CallAt(c, R32(0x922618u), 0x0062D2DB);  // 0062D2D5 call [0x00922618]
    c.esp = c.esp + 0x10u;  // 0062D2DB add esp, 0x10
    Push(c, 0x810E98u);  // 0062D2DE push 0x810E98
    c.ecx = c.esp + 0x20u;  // 0062D2E3 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0062D2EC);  // 0062D2E7 call 0x0011EB50
    c.eax = 0xE2A210CFu;  // 0062D2EC mov eax, 0xE2A210CF
    Push(c, c.eax);  // 0062D2F1 push eax
    Push(c, c.ecx);  // 0062D2F2 push ecx
    W32(c.esp + 0x2Cu, c.esp);  // 0062D2F3 mov [esp+0x2C], esp
    c.ebp = c.esp;  // 0062D2F7 mov ebp, esp
    Push(c, 0x0u);  // 0062D2F9 push 0x00
    Push(c, 0x0u);  // 0062D2FB push 0x00
    Push(c, 0x0u);  // 0062D2FD push 0x00
    c.eax = c.esp + 0x30u;  // 0062D2FF lea eax, [esp+0x30]
    Push(c, 0xD786B4Cu);  // 0062D303 push 0xD786B4C
    Push(c, c.eax);  // 0062D308 push eax
    W32(c.esp + 0x7Cu, 0x9u);  // 0062D309 mov dword ptr [esp+0x7C], 0x09
    CallAt(c, R32(0x9221C4u), 0x0062D317);  // 0062D311 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0062D317 add esp, 0x14
    W32(c.ebp, c.eax);  // 0062D31A mov [ebp], eax
    CallAt(c, 0x0011E570, 0x0062D322);  // 0062D31D call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0062D322 add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 0062D325 lea ecx, [esp+0x1C]
    W32(c.esp + 0x60u, c.ebx);  // 0062D329 mov [esp+0x60], ebx
    CallAt(c, 0x0011D640, 0x0062D332);  // 0062D32D call 0x0011D640
    Push(c, c.edi);  // 0062D332 push edi
    CallAt(c, R32(0x922540u), 0x0062D339);  // 0062D333 call [0x00922540]
    Push(c, c.esi);  // 0062D339 push esi
    CallAt(c, R32(0x922540u), 0x0062D340);  // 0062D33A call [0x00922540]
    c.ecx = R32(c.esp + 0x60u);  // 0062D340 mov ecx, [esp+0x60]
    c.esp = c.esp + 0x8u;  // 0062D344 add esp, 0x08
    c.edi = Pop(c);  // 0062D347 pop edi
    c.esi = Pop(c);  // 0062D348 pop esi
    c.ebp = Pop(c);  // 0062D349 pop ebp
    W32(c.fs_base, c.ecx);  // 0062D34A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0062D351 pop ebx
    c.esp = c.esp + 0x54u;  // 0062D352 add esp, 0x54
    return Ret(c);  // 0062D355 ret
}

// BroLvl_piano_lupo_BunkerDestroy_RunOnLoop_62DA27 (0062DA27): a piece of BroLvl_piano_lupo_BunkerDestroy (+0x1F7); the texts bunker_exp_1, bunker_idle_1, bunker_bust, p_lvl_bkr_destroy_2, bunker_exp_2, bunker_idle_2, p_lvl_bkr_destroy_3, bunker_exp_3, bunker_idle_3, p_lvl_bkr_destroy_4; calls BroLvl_prologue_Scr_WaitTillOutput2_PROLOGUE_WaitTill_45CF40, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, ScriptString_FromText, ScriptString_Release; the script interface's 0x922B20, 0x922444, 0x9221DC, 0x922548, 0x922928, 0x9221F4, 0x92216C; a loop
void BroLvl_piano_lupo_BunkerDestroy_RunOnLoop_62DA27(X86Context& c) {
    c.esp = c.esp;  // 0062DA27 lea esp, [esp]
    c.edi = c.edi;  // 0062DA2E mov edi, edi
loc_0062DA30:
    c.edx = R32(c.esp + 0xACu);  // 0062DA30 mov edx, [esp+0xAC]
    c.eax = c.esp + 0x30u;  // 0062DA37 lea eax, [esp+0x30]
    Push(c, c.eax);  // 0062DA3B push eax
    c.ecx = c.esp + 0x5Cu;  // 0062DA3C lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 0062DA40 push ecx
    c.eax = 0xE2A210CFu;  // 0062DA41 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 0062DA46 push eax
    Push(c, c.ecx);  // 0062DA47 push ecx
    c.eax = c.esp;  // 0062DA48 mov eax, esp
    W32(c.esp + 0x84u, c.esp);  // 0062DA4A mov [esp+0x84], esp
    W32(c.eax, c.edx);  // 0062DA51 mov [eax], edx
    CallAt(c, 0x0045CF40, 0x0062DA58);  // 0062DA53 call 0x0045CF40
    c.eax = R32(0x921F04u);  // 0062DA58 mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x7F8u);  // 0062DA5D mov eax, [eax+0x7F8]
    c.ecx = R32(c.esp + 0x40u);  // 0062DA63 mov ecx, [esp+0x40]
    c.esp = c.esp + 0x10u;  // 0062DA67 add esp, 0x10
    if (c.ecx == c.eax) goto loc_0062DA30;  // 0062DA6C jz 0x0062DA30
    c.edi = R32(c.esp + 0x10u);  // 0062DA6E mov edi, [esp+0x10]
    c.edi = c.edi + 1u;  // 0062DA72 inc edi
    Push(c, c.esi);  // 0062DA73 push esi
    W32(c.esp + 0x14u, c.edi);  // 0062DA74 mov [esp+0x14], edi
    CallAt(c, 0x0011DB20, 0x0062DA7D);  // 0062DA78 call 0x0011DB20
    c.edi = c.eax;  // 0062DA7D mov edi, eax
    c.esp = c.esp + 0x4u;  // 0062DA7F add esp, 0x04
    if (c.edi == 0) {  // 0062DA84 jnz 0x0062DA8B
        c.edi = 0x922E94u;  // 0062DA86 mov edi, 0x922E94
    }
    Push(c, 0x9D222D1u);  // 0062DA8B push 0x9D222D1
    c.ecx = c.edi;  // 0062DA90 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0062DA97);  // 0062DA92 call 0x0011DB70
    if (c.eax == 0) {  // 0062DA99 jnz 0x0062DAAD
        c.eax = R32(0x922EC0u);  // 0062DA9B mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0062DAA0 push eax
        Push(c, 0x9D222D1u);  // 0062DAA1 push 0x9D222D1
        c.ecx = c.edi;  // 0062DAA6 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0062DAAD);  // 0062DAA8 call 0x0011EA10
    }
    if (R32(c.eax) != 0x0u) goto loc_0062DC6D;  // 0062DAB0 jnz 0x0062DC6D
    c.edx = R32(c.esp + 0x10u);  // 0062DAB6 mov edx, [esp+0x10]
    c.eax = 0u;  // 0062DABA xor eax, eax
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(0x3u)) ? 1u : 0u);  // 0062DABF setnle al
    if (c.eax == 0) goto loc_0062DC6D;  // 0062DAC4 jz 0x0062DC6D
    c.ecx = c.esp + 0x78u;  // 0062DACA lea ecx, [esp+0x78]
    Push(c, c.esi);  // 0062DACE push esi
    Push(c, c.ecx);  // 0062DACF push ecx
    CallAt(c, R32(0x922B20u), 0x0062DAD6);  // 0062DAD0 call [0x00922B20]
    c.edx = R32(c.eax);  // 0062DAD6 mov edx, [eax]
    W32(c.esp + 0x54u, c.edx);  // 0062DAD8 mov [esp+0x54], edx
    c.ecx = R32(c.eax + 0x4u);  // 0062DADC mov ecx, [eax+0x04]
    W32(c.esp + 0x58u, c.ecx);  // 0062DADF mov [esp+0x58], ecx
    c.edx = R32(c.eax + 0x8u);  // 0062DAE3 mov edx, [eax+0x08]
    Push(c, 0x44FA0000u);  // 0062DAE6 push 0x44FA0000
    c.eax = c.esp + 0x58u;  // 0062DAEB lea eax, [esp+0x58]
    Push(c, c.eax);  // 0062DAEF push eax
    Push(c, 0x3FC00000u);  // 0062DAF0 push 0x3FC00000
    Push(c, 0x3E99999Au);  // 0062DAF5 push 0x3E99999A
    W32(c.esp + 0x6Cu, c.edx);  // 0062DAFA mov [esp+0x6C], edx
    CallAt(c, R32(0x922444u), 0x0062DB04);  // 0062DAFE call [0x00922444]
    c.esp = c.esp + 0x18u;  // 0062DB04 add esp, 0x18
    Push(c, 0x810FD4u);  // 0062DB07 push 0x810FD4
    c.ecx = c.esp + 0x18u;  // 0062DB0C lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0062DB15);  // 0062DB10 call 0x0011EB50
    Push(c, 0x0u);  // 0062DB15 push 0x00
    Push(c, 0x0u);  // 0062DB17 push 0x00
    Push(c, 0x0u);  // 0062DB19 push 0x00
    c.ecx = c.esp + 0x20u;  // 0062DB1B lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0062DB1F push ecx
    Push(c, c.esi);  // 0062DB20 push esi
    W32(c.esp + 0xB8u, 0x4u);  // 0062DB21 mov dword ptr [esp+0xB8], 0x04
    CallAt(c, R32(0x9221DCu), 0x0062DB32);  // 0062DB2C call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0062DB32 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0062DB35 lea ecx, [esp+0x14]
    W32(c.esp + 0xA4u, c.ebx);  // 0062DB39 mov [esp+0xA4], ebx
    CallAt(c, 0x0011D640, 0x0062DB45);  // 0062DB40 call 0x0011D640
    Push(c, 0x810FC4u);  // 0062DB45 push 0x810FC4
    c.ecx = c.esp + 0x2Cu;  // 0062DB4A lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x0062DB53);  // 0062DB4E call 0x0011EB50
    Push(c, 0x0u);  // 0062DB53 push 0x00
    Push(c, 0x0u);  // 0062DB55 push 0x00
    Push(c, 0x0u);  // 0062DB57 push 0x00
    c.edx = c.esp + 0x34u;  // 0062DB59 lea edx, [esp+0x34]
    Push(c, c.edx);  // 0062DB5D push edx
    Push(c, c.esi);  // 0062DB5E push esi
    W32(c.esp + 0xB8u, 0x5u);  // 0062DB5F mov dword ptr [esp+0xB8], 0x05
    CallAt(c, R32(0x9221DCu), 0x0062DB70);  // 0062DB6A call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0062DB70 add esp, 0x14
    c.ecx = c.esp + 0x28u;  // 0062DB73 lea ecx, [esp+0x28]
    c.ebp = c.eax;  // 0062DB77 mov ebp, eax
    W32(c.esp + 0xA4u, c.ebx);  // 0062DB79 mov [esp+0xA4], ebx
    CallAt(c, 0x0011D640, 0x0062DB85);  // 0062DB80 call 0x0011D640
    Push(c, 0x810FB8u);  // 0062DB85 push 0x810FB8
    c.ecx = c.esp + 0x40u;  // 0062DB8A lea ecx, [esp+0x40]
    CallAt(c, 0x0011EB50, 0x0062DB93);  // 0062DB8E call 0x0011EB50
    Push(c, 0x0u);  // 0062DB93 push 0x00
    Push(c, 0x0u);  // 0062DB95 push 0x00
    Push(c, 0x0u);  // 0062DB97 push 0x00
    c.eax = c.esp + 0x48u;  // 0062DB99 lea eax, [esp+0x48]
    Push(c, c.eax);  // 0062DB9D push eax
    Push(c, c.esi);  // 0062DB9E push esi
    W32(c.esp + 0xB8u, 0x6u);  // 0062DB9F mov dword ptr [esp+0xB8], 0x06
    CallAt(c, R32(0x9221DCu), 0x0062DBB0);  // 0062DBAA call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0062DBB0 add esp, 0x14
    c.ecx = c.esp + 0x3Cu;  // 0062DBB3 lea ecx, [esp+0x3C]
    W32(c.esp + 0xA4u, c.ebx);  // 0062DBB7 mov [esp+0xA4], ebx
    CallAt(c, 0x0011D640, 0x0062DBC3);  // 0062DBBE call 0x0011D640
    Push(c, 0x810FA4u);  // 0062DBC3 push 0x810FA4
    c.ecx = c.esp + 0x30u;  // 0062DBC8 lea ecx, [esp+0x30]
    CallAt(c, 0x0011EB50, 0x0062DBD1);  // 0062DBCC call 0x0011EB50
    c.ecx = R32(c.esp + 0x18u);  // 0062DBD1 mov ecx, [esp+0x18]
    Push(c, c.ecx);  // 0062DBD5 push ecx
    c.edx = c.esp + 0x30u;  // 0062DBD6 lea edx, [esp+0x30]
    Push(c, c.edx);  // 0062DBDA push edx
    Push(c, c.esi);  // 0062DBDB push esi
    W32(c.esp + 0xB0u, 0x7u);  // 0062DBDC mov dword ptr [esp+0xB0], 0x07
    CallAt(c, R32(0x922548u), 0x0062DBED);  // 0062DBE7 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 0062DBED add esp, 0x0C
    c.ecx = c.esp + 0x2Cu;  // 0062DBF0 lea ecx, [esp+0x2C]
    W32(c.esp + 0xA4u, c.ebx);  // 0062DBF4 mov [esp+0xA4], ebx
    CallAt(c, 0x0011D640, 0x0062DC00);  // 0062DBFB call 0x0011D640
    Push(c, c.esi);  // 0062DC00 push esi
    CallAt(c, 0x0011DB20, 0x0062DC06);  // 0062DC01 call 0x0011DB20
    c.edi = c.eax;  // 0062DC06 mov edi, eax
    c.esp = c.esp + 0x4u;  // 0062DC08 add esp, 0x04
    if (c.edi == 0) {  // 0062DC0D jnz 0x0062DC14
        c.edi = 0x922E94u;  // 0062DC0F mov edi, 0x922E94
    }
    Push(c, 0x9D222D1u);  // 0062DC14 push 0x9D222D1
    c.ecx = c.edi;  // 0062DC19 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0062DC20);  // 0062DC1B call 0x0011DB70
    if (c.eax == 0) {  // 0062DC22 jnz 0x0062DC36
        c.eax = R32(0x922EC0u);  // 0062DC24 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0062DC29 push eax
        Push(c, 0x9D222D1u);  // 0062DC2A push 0x9D222D1
        c.ecx = c.edi;  // 0062DC2F mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0062DC36);  // 0062DC31 call 0x0011EA10
    }
    c.ecx = R32(c.eax);  // 0062DC36 mov ecx, [eax]
    c.ecx = c.ecx + 1u;  // 0062DC38 inc ecx
    Push(c, 0x10u);  // 0062DC39 push 0x10
    W32(c.eax, c.ecx);  // 0062DC3B mov [eax], ecx
    CallAt(c, R32(0x922928u), 0x0062DC43);  // 0062DC3D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0062DC43 add esp, 0x04
    if (c.eax == 0) goto loc_0062E069;  // 0062DC48 jz 0x0062E069
    c.ecx = R32(c.esp + 0xB0u);  // 0062DC4E mov ecx, [esp+0xB0]
    W32(c.eax, 0x7F4A1Cu);  // 0062DC55 mov dword ptr [eax], 0x7F4A1C
    W32(c.eax + 0x4u, 0x621CB0u);  // 0062DC5B mov dword ptr [eax+0x04], 0x621CB0
    W32(c.eax + 0x8u, c.esi);  // 0062DC62 mov [eax+0x08], esi
    W32(c.eax + 0xCu, c.ecx);  // 0062DC65 mov [eax+0x0C], ecx
    goto loc_0062E06B;  // 0062DC68 jmp 0x0062E06B
loc_0062DC6D:
    Push(c, c.esi);  // 0062DC6D push esi
    CallAt(c, 0x0011DB20, 0x0062DC73);  // 0062DC6E call 0x0011DB20
    c.edi = c.eax;  // 0062DC73 mov edi, eax
    c.esp = c.esp + 0x4u;  // 0062DC75 add esp, 0x04
    if (c.edi == 0) {  // 0062DC7A jnz 0x0062DC81
        c.edi = 0x922E94u;  // 0062DC7C mov edi, 0x922E94
    }
    Push(c, 0x9D222D1u);  // 0062DC81 push 0x9D222D1
    c.ecx = c.edi;  // 0062DC86 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0062DC8D);  // 0062DC88 call 0x0011DB70
    if (c.eax == 0) {  // 0062DC8F jnz 0x0062DCA3
        c.eax = R32(0x922EC0u);  // 0062DC91 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0062DC96 push eax
        Push(c, 0x9D222D1u);  // 0062DC97 push 0x9D222D1
        c.ecx = c.edi;  // 0062DC9C mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0062DCA3);  // 0062DC9E call 0x0011EA10
    }
    if (R32(c.eax) != 0x1u) goto loc_0062DE70;  // 0062DCA6 jnz 0x0062DE70
    c.edx = R32(c.esp + 0x10u);  // 0062DCAC mov edx, [esp+0x10]
    c.eax = 0u;  // 0062DCB0 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(0x6u)) ? 1u : 0u);  // 0062DCB5 setnle al
    if (c.eax == 0) goto loc_0062DE70;  // 0062DCBA jz 0x0062DE70
    c.edx = c.esp + 0x84u;  // 0062DCC0 lea edx, [esp+0x84]
    Push(c, c.esi);  // 0062DCC7 push esi
    Push(c, c.edx);  // 0062DCC8 push edx
    CallAt(c, R32(0x922B20u), 0x0062DCCF);  // 0062DCC9 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0062DCCF mov ecx, [eax]
    W32(c.esp + 0x70u, c.ecx);  // 0062DCD1 mov [esp+0x70], ecx
    c.edx = R32(c.eax + 0x4u);  // 0062DCD5 mov edx, [eax+0x04]
    Push(c, 0x44FA0000u);  // 0062DCD8 push 0x44FA0000
    c.ecx = c.esp + 0x74u;  // 0062DCDD lea ecx, [esp+0x74]
    Push(c, c.ecx);  // 0062DCE1 push ecx
    W32(c.esp + 0x7Cu, c.edx);  // 0062DCE2 mov [esp+0x7C], edx
    c.eax = R32(c.eax + 0x8u);  // 0062DCE6 mov eax, [eax+0x08]
    Push(c, 0x40000000u);  // 0062DCE9 push 0x40000000
    Push(c, 0x3F000000u);  // 0062DCEE push 0x3F000000
    W32(c.esp + 0x88u, c.eax);  // 0062DCF3 mov [esp+0x88], eax
    CallAt(c, R32(0x922444u), 0x0062DD00);  // 0062DCFA call [0x00922444]
    Push(c, c.ebp);  // 0062DD00 push ebp
    CallAt(c, R32(0x9221F4u), 0x0062DD07);  // 0062DD01 call [0x009221F4]
    c.esp = c.esp + 0x1Cu;  // 0062DD07 add esp, 0x1C
    Push(c, 0x810F94u);  // 0062DD0A push 0x810F94
    c.ecx = c.esp + 0x4Cu;  // 0062DD0F lea ecx, [esp+0x4C]
    CallAt(c, 0x0011EB50, 0x0062DD18);  // 0062DD13 call 0x0011EB50
    Push(c, 0x0u);  // 0062DD18 push 0x00
    Push(c, 0x0u);  // 0062DD1A push 0x00
    Push(c, 0x0u);  // 0062DD1C push 0x00
    c.edx = c.esp + 0x54u;  // 0062DD1E lea edx, [esp+0x54]
    Push(c, c.edx);  // 0062DD22 push edx
    Push(c, c.esi);  // 0062DD23 push esi
    W32(c.esp + 0xB8u, 0x8u);  // 0062DD24 mov dword ptr [esp+0xB8], 0x08
    CallAt(c, R32(0x9221DCu), 0x0062DD35);  // 0062DD2F call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0062DD35 add esp, 0x14
    c.ecx = c.esp + 0x48u;  // 0062DD38 lea ecx, [esp+0x48]
    W32(c.esp + 0xA4u, c.ebx);  // 0062DD3C mov [esp+0xA4], ebx
    CallAt(c, 0x0011D640, 0x0062DD48);  // 0062DD43 call 0x0011D640
    Push(c, 0x810F84u);  // 0062DD48 push 0x810F84
    c.ecx = c.esp + 0x48u;  // 0062DD4D lea ecx, [esp+0x48]
    CallAt(c, 0x0011EB50, 0x0062DD56);  // 0062DD51 call 0x0011EB50
    Push(c, 0x0u);  // 0062DD56 push 0x00
    Push(c, 0x0u);  // 0062DD58 push 0x00
    Push(c, 0x0u);  // 0062DD5A push 0x00
    c.eax = c.esp + 0x50u;  // 0062DD5C lea eax, [esp+0x50]
    Push(c, c.eax);  // 0062DD60 push eax
    Push(c, c.esi);  // 0062DD61 push esi
    W32(c.esp + 0xB8u, 0x9u);  // 0062DD62 mov dword ptr [esp+0xB8], 0x09
    CallAt(c, R32(0x9221DCu), 0x0062DD73);  // 0062DD6D call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0062DD73 add esp, 0x14
    c.ecx = c.esp + 0x44u;  // 0062DD76 lea ecx, [esp+0x44]
    c.ebp = c.eax;  // 0062DD7A mov ebp, eax
    W32(c.esp + 0xA4u, c.ebx);  // 0062DD7C mov [esp+0xA4], ebx
    CallAt(c, 0x0011D640, 0x0062DD88);  // 0062DD83 call 0x0011D640
    Push(c, 0x810FB8u);  // 0062DD88 push 0x810FB8
    c.ecx = c.esp + 0x3Cu;  // 0062DD8D lea ecx, [esp+0x3C]
    CallAt(c, 0x0011EB50, 0x0062DD96);  // 0062DD91 call 0x0011EB50
    Push(c, 0x0u);  // 0062DD96 push 0x00
    Push(c, 0x0u);  // 0062DD98 push 0x00
    Push(c, 0x0u);  // 0062DD9A push 0x00
    c.ecx = c.esp + 0x44u;  // 0062DD9C lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 0062DDA0 push ecx
    Push(c, c.esi);  // 0062DDA1 push esi
    W32(c.esp + 0xB8u, 0xAu);  // 0062DDA2 mov dword ptr [esp+0xB8], 0x0A
    CallAt(c, R32(0x9221DCu), 0x0062DDB3);  // 0062DDAD call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0062DDB3 add esp, 0x14
    c.ecx = c.esp + 0x38u;  // 0062DDB6 lea ecx, [esp+0x38]
    W32(c.esp + 0xA4u, c.ebx);  // 0062DDBA mov [esp+0xA4], ebx
    CallAt(c, 0x0011D640, 0x0062DDC6);  // 0062DDC1 call 0x0011D640
    Push(c, 0x810F70u);  // 0062DDC6 push 0x810F70
    c.ecx = c.esp + 0x44u;  // 0062DDCB lea ecx, [esp+0x44]
    CallAt(c, 0x0011EB50, 0x0062DDD4);  // 0062DDCF call 0x0011EB50
    c.edx = R32(c.esp + 0x18u);  // 0062DDD4 mov edx, [esp+0x18]
    Push(c, c.edx);  // 0062DDD8 push edx
    c.eax = c.esp + 0x44u;  // 0062DDD9 lea eax, [esp+0x44]
    Push(c, c.eax);  // 0062DDDD push eax
    Push(c, c.esi);  // 0062DDDE push esi
    W32(c.esp + 0xB0u, 0xBu);  // 0062DDDF mov dword ptr [esp+0xB0], 0x0B
    CallAt(c, R32(0x922548u), 0x0062DDF0);  // 0062DDEA call [0x00922548]
    c.esp = c.esp + 0xCu;  // 0062DDF0 add esp, 0x0C
    W32(c.esp + 0xA4u, c.ebx);  // 0062DDF3 mov [esp+0xA4], ebx
    c.ecx = c.esp + 0x40u;  // 0062DDFA lea ecx, [esp+0x40]
    CallAt(c, 0x0011D640, 0x0062DE03);  // 0062DDFE call 0x0011D640
    Push(c, c.esi);  // 0062DE03 push esi
    CallAt(c, 0x0011DB20, 0x0062DE09);  // 0062DE04 call 0x0011DB20
    c.edi = c.eax;  // 0062DE09 mov edi, eax
    c.esp = c.esp + 0x4u;  // 0062DE0B add esp, 0x04
    if (c.edi == 0) {  // 0062DE10 jnz 0x0062DE17
        c.edi = 0x922E94u;  // 0062DE12 mov edi, 0x922E94
    }
    Push(c, 0x9D222D1u);  // 0062DE17 push 0x9D222D1
    c.ecx = c.edi;  // 0062DE1C mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0062DE23);  // 0062DE1E call 0x0011DB70
    if (c.eax == 0) {  // 0062DE25 jnz 0x0062DE39
        c.eax = R32(0x922EC0u);  // 0062DE27 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0062DE2C push eax
        Push(c, 0x9D222D1u);  // 0062DE2D push 0x9D222D1
        c.ecx = c.edi;  // 0062DE32 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0062DE39);  // 0062DE34 call 0x0011EA10
    }
    c.ecx = R32(c.eax);  // 0062DE39 mov ecx, [eax]
    c.ecx = c.ecx + 1u;  // 0062DE3B inc ecx
    Push(c, 0x10u);  // 0062DE3C push 0x10
    W32(c.eax, c.ecx);  // 0062DE3E mov [eax], ecx
    CallAt(c, R32(0x922928u), 0x0062DE46);  // 0062DE40 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0062DE46 add esp, 0x04
    if (c.eax == 0) goto loc_0062E069;  // 0062DE4B jz 0x0062E069
    c.ecx = R32(c.esp + 0xB0u);  // 0062DE51 mov ecx, [esp+0xB0]
    W32(c.eax, 0x7F4A1Cu);  // 0062DE58 mov dword ptr [eax], 0x7F4A1C
    W32(c.eax + 0x4u, 0x621CB0u);  // 0062DE5E mov dword ptr [eax+0x04], 0x621CB0
    W32(c.eax + 0x8u, c.esi);  // 0062DE65 mov [eax+0x08], esi
    W32(c.eax + 0xCu, c.ecx);  // 0062DE68 mov [eax+0x0C], ecx
    goto loc_0062E06B;  // 0062DE6B jmp 0x0062E06B
loc_0062DE70:
    Push(c, c.esi);  // 0062DE70 push esi
    CallAt(c, 0x0011DB20, 0x0062DE76);  // 0062DE71 call 0x0011DB20
    c.edi = c.eax;  // 0062DE76 mov edi, eax
    c.esp = c.esp + 0x4u;  // 0062DE78 add esp, 0x04
    if (c.edi == 0) {  // 0062DE7D jnz 0x0062DE84
        c.edi = 0x922E94u;  // 0062DE7F mov edi, 0x922E94
    }
    Push(c, 0x9D222D1u);  // 0062DE84 push 0x9D222D1
    c.ecx = c.edi;  // 0062DE89 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0062DE90);  // 0062DE8B call 0x0011DB70
    if (c.eax == 0) {  // 0062DE92 jnz 0x0062DEA6
        c.eax = R32(0x922EC0u);  // 0062DE94 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0062DE99 push eax
        Push(c, 0x9D222D1u);  // 0062DE9A push 0x9D222D1
        c.ecx = c.edi;  // 0062DE9F mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0062DEA6);  // 0062DEA1 call 0x0011EA10
    }
    if (R32(c.eax) != 0x2u) goto loc_0062E083;  // 0062DEA9 jnz 0x0062E083
    c.edx = R32(c.esp + 0x10u);  // 0062DEAF mov edx, [esp+0x10]
    c.eax = 0u;  // 0062DEB3 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(0x9u)) ? 1u : 0u);  // 0062DEB8 setnle al
    if (c.eax == 0) goto loc_0062E083;  // 0062DEBD jz 0x0062E083
    c.edx = c.esp + 0x90u;  // 0062DEC3 lea edx, [esp+0x90]
    Push(c, c.esi);  // 0062DECA push esi
    Push(c, c.edx);  // 0062DECB push edx
    CallAt(c, R32(0x922B20u), 0x0062DED2);  // 0062DECC call [0x00922B20]
    c.ecx = R32(c.eax);  // 0062DED2 mov ecx, [eax]
    W32(c.esp + 0x64u, c.ecx);  // 0062DED4 mov [esp+0x64], ecx
    c.edx = R32(c.eax + 0x4u);  // 0062DED8 mov edx, [eax+0x04]
    Push(c, 0x44FA0000u);  // 0062DEDB push 0x44FA0000
    c.ecx = c.esp + 0x68u;  // 0062DEE0 lea ecx, [esp+0x68]
    Push(c, c.ecx);  // 0062DEE4 push ecx
    W32(c.esp + 0x70u, c.edx);  // 0062DEE5 mov [esp+0x70], edx
    c.eax = R32(c.eax + 0x8u);  // 0062DEE9 mov eax, [eax+0x08]
    Push(c, 0x40200000u);  // 0062DEEC push 0x40200000
    Push(c, 0x3F333333u);  // 0062DEF1 push 0x3F333333
    W32(c.esp + 0x7Cu, c.eax);  // 0062DEF6 mov [esp+0x7C], eax
    CallAt(c, R32(0x922444u), 0x0062DF00);  // 0062DEFA call [0x00922444]
    Push(c, c.ebp);  // 0062DF00 push ebp
    CallAt(c, R32(0x9221F4u), 0x0062DF07);  // 0062DF01 call [0x009221F4]
    c.esp = c.esp + 0x1Cu;  // 0062DF07 add esp, 0x1C
    Push(c, 0x810F60u);  // 0062DF0A push 0x810F60
    c.ecx = c.esp + 0x24u;  // 0062DF0F lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x0062DF18);  // 0062DF13 call 0x0011EB50
    Push(c, 0x0u);  // 0062DF18 push 0x00
    Push(c, 0x0u);  // 0062DF1A push 0x00
    Push(c, 0x0u);  // 0062DF1C push 0x00
    c.edx = c.esp + 0x2Cu;  // 0062DF1E lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0062DF22 push edx
    Push(c, c.esi);  // 0062DF23 push esi
    W32(c.esp + 0xB8u, 0xCu);  // 0062DF24 mov dword ptr [esp+0xB8], 0x0C
    CallAt(c, R32(0x9221DCu), 0x0062DF35);  // 0062DF2F call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0062DF35 add esp, 0x14
    c.ecx = c.esp + 0x20u;  // 0062DF38 lea ecx, [esp+0x20]
    W32(c.esp + 0xA4u, c.ebx);  // 0062DF3C mov [esp+0xA4], ebx
    CallAt(c, 0x0011D640, 0x0062DF48);  // 0062DF43 call 0x0011D640
    Push(c, 0x80E618u);  // 0062DF48 push 0x80E618
    c.ecx = c.esp + 0x38u;  // 0062DF4D lea ecx, [esp+0x38]
    CallAt(c, 0x0011EB50, 0x0062DF56);  // 0062DF51 call 0x0011EB50
    Push(c, 0x0u);  // 0062DF56 push 0x00
    Push(c, 0x0u);  // 0062DF58 push 0x00
    Push(c, 0x0u);  // 0062DF5A push 0x00
    c.eax = c.esp + 0x40u;  // 0062DF5C lea eax, [esp+0x40]
    Push(c, c.eax);  // 0062DF60 push eax
    Push(c, c.esi);  // 0062DF61 push esi
    W32(c.esp + 0xB8u, 0xDu);  // 0062DF62 mov dword ptr [esp+0xB8], 0x0D
    CallAt(c, R32(0x9221DCu), 0x0062DF73);  // 0062DF6D call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0062DF73 add esp, 0x14
    c.ecx = c.esp + 0x34u;  // 0062DF76 lea ecx, [esp+0x34]
    c.ebp = c.eax;  // 0062DF7A mov ebp, eax
    W32(c.esp + 0xA4u, c.ebx);  // 0062DF7C mov [esp+0xA4], ebx
    CallAt(c, 0x0011D640, 0x0062DF88);  // 0062DF83 call 0x0011D640
    Push(c, 0x810FB8u);  // 0062DF88 push 0x810FB8
    c.ecx = c.esp + 0x28u;  // 0062DF8D lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x0062DF96);  // 0062DF91 call 0x0011EB50
    Push(c, 0x0u);  // 0062DF96 push 0x00
    Push(c, 0x0u);  // 0062DF98 push 0x00
    Push(c, 0x0u);  // 0062DF9A push 0x00
    c.ecx = c.esp + 0x30u;  // 0062DF9C lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0062DFA0 push ecx
    Push(c, c.esi);  // 0062DFA1 push esi
    W32(c.esp + 0xB8u, 0xEu);  // 0062DFA2 mov dword ptr [esp+0xB8], 0x0E
    CallAt(c, R32(0x9221DCu), 0x0062DFB3);  // 0062DFAD call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0062DFB3 add esp, 0x14
    c.ecx = c.esp + 0x24u;  // 0062DFB6 lea ecx, [esp+0x24]
    W32(c.esp + 0xA4u, c.ebx);  // 0062DFBA mov [esp+0xA4], ebx
    CallAt(c, 0x0011D640, 0x0062DFC6);  // 0062DFC1 call 0x0011D640
    Push(c, 0x80E628u);  // 0062DFC6 push 0x80E628
    c.ecx = c.esp + 0x20u;  // 0062DFCB lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0062DFD4);  // 0062DFCF call 0x0011EB50
    c.edx = R32(c.esp + 0x18u);  // 0062DFD4 mov edx, [esp+0x18]
    Push(c, c.edx);  // 0062DFD8 push edx
    c.eax = c.esp + 0x20u;  // 0062DFD9 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0062DFDD push eax
    Push(c, c.esi);  // 0062DFDE push esi
    W32(c.esp + 0xB0u, 0xFu);  // 0062DFDF mov dword ptr [esp+0xB0], 0x0F
    CallAt(c, R32(0x922548u), 0x0062DFF0);  // 0062DFEA call [0x00922548]
    c.esp = c.esp + 0xCu;  // 0062DFF0 add esp, 0x0C
    W32(c.esp + 0xA4u, c.ebx);  // 0062DFF3 mov [esp+0xA4], ebx
    c.ecx = c.esp + 0x1Cu;  // 0062DFFA lea ecx, [esp+0x1C]
    CallAt(c, 0x0011D640, 0x0062E003);  // 0062DFFE call 0x0011D640
    Push(c, c.esi);  // 0062E003 push esi
    CallAt(c, 0x0011DB20, 0x0062E009);  // 0062E004 call 0x0011DB20
    c.edi = c.eax;  // 0062E009 mov edi, eax
    c.esp = c.esp + 0x4u;  // 0062E00B add esp, 0x04
    if (c.edi == 0) {  // 0062E010 jnz 0x0062E017
        c.edi = 0x922E94u;  // 0062E012 mov edi, 0x922E94
    }
    Push(c, 0x9D222D1u);  // 0062E017 push 0x9D222D1
    c.ecx = c.edi;  // 0062E01C mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0062E023);  // 0062E01E call 0x0011DB70
    if (c.eax == 0) {  // 0062E025 jnz 0x0062E039
        c.eax = R32(0x922EC0u);  // 0062E027 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0062E02C push eax
        Push(c, 0x9D222D1u);  // 0062E02D push 0x9D222D1
        c.ecx = c.edi;  // 0062E032 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0062E039);  // 0062E034 call 0x0011EA10
    }
    c.ecx = R32(c.eax);  // 0062E039 mov ecx, [eax]
    c.ecx = c.ecx + 1u;  // 0062E03B inc ecx
    Push(c, 0x10u);  // 0062E03C push 0x10
    W32(c.eax, c.ecx);  // 0062E03E mov [eax], ecx
    CallAt(c, R32(0x922928u), 0x0062E046);  // 0062E040 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0062E046 add esp, 0x04
    if (c.eax == 0) goto loc_0062E069;  // 0062E04B jz 0x0062E069
    c.ecx = R32(c.esp + 0xB0u);  // 0062E04D mov ecx, [esp+0xB0]
    W32(c.eax, 0x7F4A1Cu);  // 0062E054 mov dword ptr [eax], 0x7F4A1C
    W32(c.eax + 0x4u, 0x621CB0u);  // 0062E05A mov dword ptr [eax+0x04], 0x621CB0
    W32(c.eax + 0x8u, c.esi);  // 0062E061 mov [eax+0x08], esi
    W32(c.eax + 0xCu, c.ecx);  // 0062E064 mov [eax+0x0C], ecx
    goto loc_0062E06B;  // 0062E067 jmp 0x0062E06B
loc_0062E069:
    c.eax = 0u;  // 0062E069 xor eax, eax
loc_0062E06B:
    Push(c, 0x0u);  // 0062E06B push 0x00
    Push(c, c.eax);  // 0062E06D push eax
    Push(c, c.esi);  // 0062E06E push esi
    Push(c, 0x0u);  // 0062E06F push 0x00
    Push(c, 0x0u);  // 0062E071 push 0x00
    Push(c, 0x0u);  // 0062E073 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0062E07B);  // 0062E075 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0062E07B add esp, 0x18
    goto loc_0062DA30;  // 0062E07E jmp 0x0062DA30
loc_0062E083:
    Push(c, c.esi);  // 0062E083 push esi
    CallAt(c, 0x0011DB20, 0x0062E089);  // 0062E084 call 0x0011DB20
    c.edi = c.eax;  // 0062E089 mov edi, eax
    c.esp = c.esp + 0x4u;  // 0062E08B add esp, 0x04
    if (c.edi == 0) {  // 0062E090 jnz 0x0062E097
        c.edi = 0x922E94u;  // 0062E092 mov edi, 0x922E94
    }
    Push(c, 0x9D222D1u);  // 0062E097 push 0x9D222D1
    c.ecx = c.edi;  // 0062E09C mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0062E0A3);  // 0062E09E call 0x0011DB70
    if (c.eax == 0) {  // 0062E0A5 jnz 0x0062E0B9
        c.eax = R32(0x922EC0u);  // 0062E0A7 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0062E0AC push eax
        Push(c, 0x9D222D1u);  // 0062E0AD push 0x9D222D1
        c.ecx = c.edi;  // 0062E0B2 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0062E0B9);  // 0062E0B4 call 0x0011EA10
    }
    if (R32(c.eax) != 0x3u) goto loc_0062DA30;  // 0062E0BC jnz 0x0062DA30
    c.ecx = R32(c.esp + 0x9Cu);  // 0062E0C2 mov ecx, [esp+0x9C]
    c.edi = Pop(c);  // 0062E0C9 pop edi
    c.esi = Pop(c);  // 0062E0CA pop esi
    c.ebp = Pop(c);  // 0062E0CB pop ebp
    W32(c.fs_base, c.ecx);  // 0062E0CC mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0062E0D3 pop ebx
    c.esp = c.esp + 0x98u;  // 0062E0D4 add esp, 0x98
    return Ret(c);  // 0062E0DA ret
}

// BroLvl_piano_lupo_HowitzerCrews_WaitTillLoop_633250 (00633250): the texts howitzer_guys_, m2a1_guys_, script_model, c_1stInfsic_01, piano_lupo_howitzer, howitzer, guy; calls ScrString_AppendInt, ScriptString_Release, ScriptString_FromText, Scr_Alloc, Scr_Free, ScriptString_ConcatText, ScrString_CopyAppendInt, ScriptString_Copy, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_SetArray, DynArray_PushBack, DynArray_Resize, Scr_WaitTill; the script interface's 0x9221C4, 0x922B88, 0x922B20, 0x9222F0, 0x922548, 0x9225F0, 0x922B8C, 0x922B54, 0x922C1C, 0x922928, 0x92216C, 0x922540; a loop; an SEH frame
void BroLvl_piano_lupo_HowitzerCrews_WaitTillLoop_633250(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00633250 push 0xFFFFFFFF
    Push(c, 0x3562B5u);  // 00633252 push 0x3562B5
    c.eax = R32(c.fs_base);  // 00633257 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0063325D push eax
    W32(c.fs_base, c.esp);  // 0063325E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x58u;  // 00633265 sub esp, 0x58
    Push(c, c.ebx);  // 00633268 push ebx
    Push(c, c.ebp);  // 00633269 push ebp
    Push(c, c.esi);  // 0063326A push esi
    Push(c, c.edi);  // 0063326B push edi
    c.edi = 0u;  // 0063326C xor edi, edi
    W32(c.esp + 0x38u, c.edi);  // 0063326E mov [esp+0x38], edi
    W32(c.esp + 0x3Cu, c.edi);  // 00633272 mov [esp+0x3C], edi
    W32(c.esp + 0x40u, c.edi);  // 00633276 mov [esp+0x40], edi
    c.ebp = R32(c.esp + 0x7Cu);  // 0063327A mov ebp, [esp+0x7C]
    Push(c, c.ebp);  // 0063327E push ebp
    c.eax = c.esp + 0x28u;  // 0063327F lea eax, [esp+0x28]
    Push(c, 0x801924u);  // 00633283 push 0x801924
    Push(c, c.eax);  // 00633288 push eax
    W32(c.esp + 0x7Cu, c.edi);  // 00633289 mov [esp+0x7C], edi
    W32(c.esp + 0x1Cu, 0x1u);  // 0063328D mov dword ptr [esp+0x1C], 0x01
    CallAt(c, 0x0011A7D0, 0x0063329A);  // 00633295 call 0x0011A7D0
    Push(c, c.ebp);  // 0063329A push ebp
    c.ecx = c.esp + 0x30u;  // 0063329B lea ecx, [esp+0x30]
    Push(c, 0x801934u);  // 0063329F push 0x801934
    Push(c, c.ecx);  // 006332A4 push ecx
    W8(c.esp + 0x88u, uint8_t(0x1u));  // 006332A5 mov byte ptr [esp+0x88], 0x01
    CallAt(c, 0x0011A7D0, 0x006332B2);  // 006332AD call 0x0011A7D0
    Push(c, c.edi);  // 006332B2 push edi
    Push(c, c.edi);  // 006332B3 push edi
    Push(c, c.edi);  // 006332B4 push edi
    Push(c, 0xD786B4Cu);  // 006332B5 push 0xD786B4C
    Push(c, c.eax);  // 006332BA push eax
    W8(c.esp + 0x9Cu, uint8_t(0x2u));  // 006332BB mov byte ptr [esp+0x9C], 0x02
    CallAt(c, R32(0x9221C4u), 0x006332C9);  // 006332C3 call [0x009221C4]
    c.esp = c.esp + 0x2Cu;  // 006332C9 add esp, 0x2C
    c.ecx = c.esp + 0x20u;  // 006332CC lea ecx, [esp+0x20]
    c.ebx = c.eax;  // 006332D0 mov ebx, eax
    W8(c.esp + 0x70u, uint8_t(0x1u));  // 006332D2 mov byte ptr [esp+0x70], 0x01
    CallAt(c, 0x0011D640, 0x006332DC);  // 006332D7 call 0x0011D640
    Push(c, c.ebx);  // 006332DC push ebx
    CallAt(c, R32(0x922B88u), 0x006332E3);  // 006332DD call [0x00922B88]
    c.edx = 0u;  // 006332E3 xor edx, edx
    c.esp = c.esp + 0x4u;  // 006332E5 add esp, 0x04
    SetLow8(c.edx, (int32_t(c.eax) > int32_t(c.edi)) ? 1u : 0u);  // 006332EA setnle dl
    c.eax = c.edx;  // 006332ED mov eax, edx
    if (c.eax == c.edi) goto loc_0063358A;  // 006332F1 jz 0x0063358A
    goto loc_00633300;  // 006332F7 jmp 0x00633300
loc_00633300:
    Push(c, 0x83AB98u);  // 00633300 push 0x83AB98
    c.ecx = c.esp + 0x18u;  // 00633305 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0063330E);  // 00633309 call 0x0011EB50
    c.eax = c.esp + 0x5Cu;  // 0063330E lea eax, [esp+0x5C]
    Push(c, c.ebx);  // 00633312 push ebx
    Push(c, c.eax);  // 00633313 push eax
    W8(c.esp + 0x78u, uint8_t(0x3u));  // 00633314 mov byte ptr [esp+0x78], 0x03
    CallAt(c, R32(0x922B20u), 0x0063331F);  // 00633319 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0063331F mov ecx, [eax]
    W32(c.esp + 0x4Cu, c.ecx);  // 00633321 mov [esp+0x4C], ecx
    c.edx = R32(c.eax + 0x4u);  // 00633325 mov edx, [eax+0x04]
    W32(c.esp + 0x50u, c.edx);  // 00633328 mov [esp+0x50], edx
    c.eax = R32(c.eax + 0x8u);  // 0063332C mov eax, [eax+0x08]
    Push(c, 0x0u);  // 0063332F push 0x00
    c.ecx = c.esp + 0x50u;  // 00633331 lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 00633335 push ecx
    c.edx = c.esp + 0x24u;  // 00633336 lea edx, [esp+0x24]
    Push(c, c.edx);  // 0063333A push edx
    W32(c.esp + 0x60u, c.eax);  // 0063333B mov [esp+0x60], eax
    CallAt(c, R32(0x9222F0u), 0x00633345);  // 0063333F call [0x009222F0]
    c.esi = c.eax;  // 00633345 mov esi, eax
    c.esp = c.esp + 0x14u;  // 00633347 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0063334A lea ecx, [esp+0x14]
    W32(c.esp + 0x34u, c.esi);  // 0063334E mov [esp+0x34], esi
    W8(c.esp + 0x70u, uint8_t(0x1u));  // 00633352 mov byte ptr [esp+0x70], 0x01
    CallAt(c, 0x0011D640, 0x0063335C);  // 00633357 call 0x0011D640
    Push(c, 0x80CFF4u);  // 0063335C push 0x80CFF4
    c.ecx = c.esp + 0x1Cu;  // 00633361 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0063336A);  // 00633365 call 0x0011EB50
    Push(c, 0x0u);  // 0063336A push 0x00
    c.eax = c.esp + 0x1Cu;  // 0063336C lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00633370 push eax
    Push(c, c.esi);  // 00633371 push esi
    W8(c.esp + 0x7Cu, uint8_t(0x4u));  // 00633372 mov byte ptr [esp+0x7C], 0x04
    CallAt(c, R32(0x922548u), 0x0063337D);  // 00633377 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 0063337D add esp, 0x0C
    c.ecx = c.esp + 0x18u;  // 00633380 lea ecx, [esp+0x18]
    W8(c.esp + 0x70u, uint8_t(0x1u));  // 00633384 mov byte ptr [esp+0x70], 0x01
    CallAt(c, 0x0011D640, 0x0063338E);  // 00633389 call 0x0011D640
    Push(c, 0x80E4BCu);  // 0063338E push 0x80E4BC
    c.ecx = c.esp + 0x20u;  // 00633393 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0063339C);  // 00633397 call 0x0011EB50
    c.ecx = c.esp + 0x1Cu;  // 0063339C lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 006333A0 push ecx
    Push(c, c.esi);  // 006333A1 push esi
    W8(c.esp + 0x78u, uint8_t(0x5u));  // 006333A2 mov byte ptr [esp+0x78], 0x05
    CallAt(c, R32(0x9225F0u), 0x006333AD);  // 006333A7 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 006333AD add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 006333B0 lea ecx, [esp+0x1C]
    W8(c.esp + 0x70u, uint8_t(0x1u));  // 006333B4 mov byte ptr [esp+0x70], 0x01
    CallAt(c, 0x0011D640, 0x006333BE);  // 006333B9 call 0x0011D640
    Push(c, c.ebx);  // 006333BE push ebx
    CallAt(c, R32(0x922B88u), 0x006333C5);  // 006333BF call [0x00922B88]
    c.eax = c.eax - 1u;  // 006333C5 dec eax
    Push(c, c.eax);  // 006333C6 push eax
    Push(c, c.ebx);  // 006333C7 push ebx
    CallAt(c, R32(0x922B8Cu), 0x006333CE);  // 006333C8 call [0x00922B8C]
    c.eax = R32(c.esp + 0x48u);  // 006333CE mov eax, [esp+0x48]
    c.esp = c.esp + 0xCu;  // 006333D2 add esp, 0x0C
    if (c.edi < c.eax) goto loc_00633454;  // 006333D7 jb 0x00633454
    c.eax = c.edi + 0x4u;  // 006333D9 lea eax, [edi+0x04]
    c.eax = c.eax << 2u;  // 006333DC shl eax, 0x02
    Push(c, 0x4u);  // 006333DF push 0x04
    Push(c, c.eax);  // 006333E1 push eax
    W32(c.esp + 0x28u, c.eax);  // 006333E2 mov [esp+0x28], eax
    CallAt(c, 0x002FB3D0, 0x006333EB);  // 006333E6 call 0x002FB3D0
    c.edx = R32(c.esp + 0x28u);  // 006333EB mov edx, [esp+0x28]
    c.ebp = c.eax;  // 006333EF mov ebp, eax
    c.ecx = c.edx + c.ebp * 1;  // 006333F1 lea ecx, [edx+ebp*1]
    c.esp = c.esp + 0x8u;  // 006333F4 add esp, 0x08
    if (c.ebp == c.ecx) goto loc_00633411;  // 006333F9 jz 0x00633411
    goto loc_00633400;  // 006333FB jmp 0x00633400
loc_00633400:
    if (c.eax != 0) {  // 00633402 jz 0x0063340A
        W32(c.eax, 0x0u);  // 00633404 mov dword ptr [eax], 0x00
    }
    c.eax = c.eax + 0x4u;  // 0063340A add eax, 0x04
    if (c.eax != c.ecx) goto loc_00633400;  // 0063340F jnz 0x00633400
loc_00633411:
    if (int32_t(c.edi) == 0) goto loc_00633434;  // 00633413 jbe 0x00633434
    c.ecx = R32(c.esp + 0x38u);  // 00633415 mov ecx, [esp+0x38]
    c.eax = c.ebp;  // 00633419 mov eax, ebp
    c.ecx = c.ecx - c.ebp;  // 0063341B sub ecx, ebp
    W32(c.esp + 0x20u, c.edi);  // 0063341D mov [esp+0x20], edi
loc_00633421:
    c.edx = R32(c.ecx + c.eax * 1);  // 00633421 mov edx, [ecx+eax*1]
    W32(c.eax, c.edx);  // 00633424 mov [eax], edx
    c.edx = R32(c.esp + 0x20u);  // 00633426 mov edx, [esp+0x20]
    c.eax = c.eax + 0x4u;  // 0063342A add eax, 0x04
    c.edx = c.edx - 1u;  // 0063342D dec edx
    ua = c.edx;
    W32(c.esp + 0x20u, c.edx);  // 0063342E mov [esp+0x20], edx
    if (ua != 0) goto loc_00633421;  // 00633432 jnz 0x00633421
loc_00633434:
    c.eax = R32(c.esp + 0x38u);  // 00633434 mov eax, [esp+0x38]
    if (c.eax != 0) {  // 0063343A jz 0x00633445
        Push(c, c.eax);  // 0063343C push eax
        CallAt(c, 0x002F5E10, 0x00633442);  // 0063343D call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00633442 add esp, 0x04
    }
    c.eax = c.edi + 0x4u;  // 00633445 lea eax, [edi+0x04]
    W32(c.esp + 0x38u, c.ebp);  // 00633448 mov [esp+0x38], ebp
    c.ebp = R32(c.esp + 0x7Cu);  // 0063344C mov ebp, [esp+0x7C]
    W32(c.esp + 0x3Cu, c.eax);  // 00633450 mov [esp+0x3C], eax
loc_00633454:
    c.eax = R32(c.esp + 0x38u);  // 00633454 mov eax, [esp+0x38]
    Push(c, c.ebp);  // 00633458 push ebp
    W32(c.eax + c.edi * 4, c.esi);  // 00633459 mov [eax+edi*4], esi
    c.ecx = c.esp + 0x34u;  // 0063345C lea ecx, [esp+0x34]
    Push(c, 0x801908u);  // 00633460 push 0x801908
    c.edi = c.edi + 1u;  // 00633465 inc edi
    Push(c, c.ecx);  // 00633466 push ecx
    W32(c.esp + 0x4Cu, c.edi);  // 00633467 mov [esp+0x4C], edi
    CallAt(c, 0x0011A7D0, 0x00633470);  // 0063346B call 0x0011A7D0
    Push(c, 0x801904u);  // 00633470 push 0x801904
    Push(c, c.eax);  // 00633475 push eax
    c.edx = c.esp + 0x40u;  // 00633476 lea edx, [esp+0x40]
    Push(c, c.edx);  // 0063347A push edx
    W8(c.esp + 0x88u, uint8_t(0x6u));  // 0063347B mov byte ptr [esp+0x88], 0x06
    CallAt(c, 0x0011EEC0, 0x00633488);  // 00633483 call 0x0011EEC0
    c.ecx = R32(c.esp + 0x28u);  // 00633488 mov ecx, [esp+0x28]
    Push(c, c.ecx);  // 0063348C push ecx
    Push(c, c.eax);  // 0063348D push eax
    c.edx = c.esp + 0x48u;  // 0063348E lea edx, [esp+0x48]
    Push(c, c.edx);  // 00633492 push edx
    W8(c.esp + 0x94u, uint8_t(0x7u));  // 00633493 mov byte ptr [esp+0x94], 0x07
    CallAt(c, 0x0011B1C0, 0x006334A0);  // 0063349B call 0x0011B1C0
    c.esp = c.esp + 0x20u;  // 006334A0 add esp, 0x20
    c.ecx = c.esp;  // 006334A3 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 006334A5 mov [esp+0x24], esp
    Push(c, c.eax);  // 006334A9 push eax
    W8(c.esp + 0x78u, uint8_t(0x8u));  // 006334AA mov byte ptr [esp+0x78], 0x08
    CallAt(c, 0x0011D5E0, 0x006334B4);  // 006334AF call 0x0011D5E0
    Push(c, c.esi);  // 006334B4 push esi
    CallAt(c, R32(0x922B54u), 0x006334BB);  // 006334B5 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 006334BB add esp, 0x08
    c.ecx = c.esp + 0x28u;  // 006334BE lea ecx, [esp+0x28]
    W8(c.esp + 0x70u, uint8_t(0x7u));  // 006334C2 mov byte ptr [esp+0x70], 0x07
    CallAt(c, 0x0011D640, 0x006334CC);  // 006334C7 call 0x0011D640
    c.ecx = c.esp + 0x2Cu;  // 006334CC lea ecx, [esp+0x2C]
    W8(c.esp + 0x70u, uint8_t(0x6u));  // 006334D0 mov byte ptr [esp+0x70], 0x06
    CallAt(c, 0x0011D640, 0x006334DA);  // 006334D5 call 0x0011D640
    c.ecx = c.esp + 0x30u;  // 006334DA lea ecx, [esp+0x30]
    W8(c.esp + 0x70u, uint8_t(0x1u));  // 006334DE mov byte ptr [esp+0x70], 0x01
    CallAt(c, 0x0011D640, 0x006334E8);  // 006334E3 call 0x0011D640
    Push(c, c.ecx);  // 006334E8 push ecx
    c.eax = c.esp + 0x28u;  // 006334E9 lea eax, [esp+0x28]
    c.ecx = c.esp;  // 006334ED mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 006334EF mov [esp+0x24], esp
    Push(c, c.eax);  // 006334F3 push eax
    CallAt(c, 0x0011D5E0, 0x006334F9);  // 006334F4 call 0x0011D5E0
    Push(c, c.esi);  // 006334F9 push esi
    CallAt(c, R32(0x922C1Cu), 0x00633500);  // 006334FA call [0x00922C1C]
    c.ecx = R32(c.esp + 0x80u);  // 00633500 mov ecx, [esp+0x80]
    Push(c, c.ecx);  // 00633507 push ecx
    CallAt(c, 0x0011DB20, 0x0063350D);  // 00633508 call 0x0011DB20
    c.esi = c.eax;  // 0063350D mov esi, eax
    c.esp = c.esp + 0xCu;  // 0063350F add esp, 0x0C
    if (c.esi == 0) {  // 00633514 jnz 0x0063351B
        c.esi = 0x922E94u;  // 00633516 mov esi, 0x922E94
    }
    Push(c, 0x17930C9Cu);  // 0063351B push 0x17930C9C
    c.ecx = c.esi;  // 00633520 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00633527);  // 00633522 call 0x0011DB70
    c.ecx = 0u;  // 00633527 xor ecx, ecx
    if (c.eax == c.ecx) {  // 0063352B jnz 0x00633554
        W32(c.esp + 0x50u, c.ecx);  // 0063352D mov [esp+0x50], ecx
        W32(c.esp + 0x54u, c.ecx);  // 00633531 mov [esp+0x54], ecx
        W32(c.esp + 0x58u, c.ecx);  // 00633535 mov [esp+0x58], ecx
        c.edx = c.esp + 0x50u;  // 00633539 lea edx, [esp+0x50]
        Push(c, c.edx);  // 0063353D push edx
        Push(c, 0x17930C9Cu);  // 0063353E push 0x17930C9C
        c.ecx = c.esi;  // 00633543 mov ecx, esi
        W8(c.esp + 0x78u, uint8_t(0x9u));  // 00633545 mov byte ptr [esp+0x78], 0x09
        CallAt(c, 0x0045CC80, 0x0063354F);  // 0063354A call 0x0045CC80
        W8(c.esp + 0x70u, uint8_t(0x1u));  // 0063354F mov byte ptr [esp+0x70], 0x01
    }
    c.eax = R32(c.eax);  // 00633554 mov eax, [eax]
    c.ecx = c.esp + 0x34u;  // 00633556 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 0063355A push ecx
    c.ecx = c.eax;  // 0063355B mov ecx, eax
    CallAt(c, 0x00015B50, 0x00633562);  // 0063355D call 0x00015B50
    c.esi = R32(c.esp + 0x10u);  // 00633562 mov esi, [esp+0x10]
    c.esi = c.esi + 1u;  // 00633566 inc esi
    Push(c, c.ebx);  // 00633567 push ebx
    W32(c.esp + 0x14u, c.esi);  // 00633568 mov [esp+0x14], esi
    CallAt(c, R32(0x922B88u), 0x00633572);  // 0063356C call [0x00922B88]
    c.edx = 0u;  // 00633572 xor edx, edx
    c.esp = c.esp + 0x4u;  // 00633574 add esp, 0x04
    SetLow8(c.edx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 00633579 setnle dl
    c.eax = c.edx;  // 0063357C mov eax, edx
    if (c.eax != 0) goto loc_00633300;  // 00633580 jnz 0x00633300
    if (int32_t(c.edi) != 0) goto loc_0063359B;  // 00633588 jnbe 0x0063359B
loc_0063358A:
    Push(c, 0x4u);  // 0063358A push 0x04
    Push(c, 0x1u);  // 0063358C push 0x01
    c.ecx = c.esp + 0x40u;  // 0063358E lea ecx, [esp+0x40]
    CallAt(c, 0x00015A90, 0x00633597);  // 00633592 call 0x00015A90
    c.edi = R32(c.esp + 0x40u);  // 00633597 mov edi, [esp+0x40]
loc_0063359B:
    Push(c, 0x14u);  // 0063359B push 0x14
    CallAt(c, R32(0x922928u), 0x006335A3);  // 0063359D call [0x00922928]
    c.esi = R32(c.esp + 0x7Cu);  // 006335A3 mov esi, [esp+0x7C]
    c.esp = c.esp + 0x4u;  // 006335A7 add esp, 0x04
    ua = c.eax;
    c.ebp = 0x62EE70u;  // 006335AC mov ebp, 0x62EE70
    if (ua != 0) {  // 006335B1 jz 0x006335D1
        c.ecx = R32(c.esp + 0x38u);  // 006335B3 mov ecx, [esp+0x38]
        W32(c.eax, 0x7F4AF4u);  // 006335B7 mov dword ptr [eax], 0x7F4AF4
        W32(c.eax + 0x4u, c.ebp);  // 006335BD mov [eax+0x04], ebp
        W32(c.eax + 0x8u, c.esi);  // 006335C0 mov [eax+0x08], esi
        c.edx = R32(c.ecx);  // 006335C3 mov edx, [ecx]
        W32(c.eax + 0xCu, c.edx);  // 006335C5 mov [eax+0x0C], edx
        W32(c.eax + 0x10u, 0x1u);  // 006335C8 mov dword ptr [eax+0x10], 0x01
        goto loc_006335D3;  // 006335CF jmp 0x006335D3
    }
    c.eax = 0u;  // 006335D1 xor eax, eax
loc_006335D3:
    Push(c, 0x0u);  // 006335D3 push 0x00
    Push(c, c.eax);  // 006335D5 push eax
    Push(c, c.esi);  // 006335D6 push esi
    Push(c, 0x0u);  // 006335D7 push 0x00
    Push(c, 0x0u);  // 006335D9 push 0x00
    Push(c, 0x0u);  // 006335DB push 0x00
    CallAt(c, R32(0x92216Cu), 0x006335E3);  // 006335DD call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006335E3 add esp, 0x18
    if (c.edi <= 0x1u) {  // 006335E9 jnbe 0x006335FC
        Push(c, 0x5u);  // 006335EB push 0x05
        Push(c, 0x2u);  // 006335ED push 0x02
        c.ecx = c.esp + 0x40u;  // 006335EF lea ecx, [esp+0x40]
        CallAt(c, 0x00015A90, 0x006335F8);  // 006335F3 call 0x00015A90
        c.edi = R32(c.esp + 0x40u);  // 006335F8 mov edi, [esp+0x40]
    }
    c.ebx = R32(c.esp + 0x38u);  // 006335FC mov ebx, [esp+0x38]
    Push(c, 0x14u);  // 00633600 push 0x14
    c.ebx = c.ebx + 0x4u;  // 00633602 add ebx, 0x04
    CallAt(c, R32(0x922928u), 0x0063360B);  // 00633605 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0063360B add esp, 0x04
    if (c.eax != 0) {  // 00633610 jz 0x0063362C
        W32(c.eax, 0x7F4AF4u);  // 00633612 mov dword ptr [eax], 0x7F4AF4
        W32(c.eax + 0x4u, c.ebp);  // 00633618 mov [eax+0x04], ebp
        W32(c.eax + 0x8u, c.esi);  // 0063361B mov [eax+0x08], esi
        c.ecx = R32(c.ebx);  // 0063361E mov ecx, [ebx]
        W32(c.eax + 0xCu, c.ecx);  // 00633620 mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, 0x2u);  // 00633623 mov dword ptr [eax+0x10], 0x02
        goto loc_0063362E;  // 0063362A jmp 0x0063362E
    }
    c.eax = 0u;  // 0063362C xor eax, eax
loc_0063362E:
    Push(c, 0x0u);  // 0063362E push 0x00
    Push(c, c.eax);  // 00633630 push eax
    Push(c, c.esi);  // 00633631 push esi
    Push(c, 0x0u);  // 00633632 push 0x00
    Push(c, 0x0u);  // 00633634 push 0x00
    Push(c, 0x0u);  // 00633636 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0063363E);  // 00633638 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0063363E add esp, 0x18
    if (c.edi <= 0x2u) {  // 00633644 jnbe 0x00633657
        Push(c, 0x6u);  // 00633646 push 0x06
        Push(c, 0x3u);  // 00633648 push 0x03
        c.ecx = c.esp + 0x40u;  // 0063364A lea ecx, [esp+0x40]
        CallAt(c, 0x00015A90, 0x00633653);  // 0063364E call 0x00015A90
        c.edi = R32(c.esp + 0x40u);  // 00633653 mov edi, [esp+0x40]
    }
    c.ebx = R32(c.esp + 0x38u);  // 00633657 mov ebx, [esp+0x38]
    Push(c, 0x14u);  // 0063365B push 0x14
    c.ebx = c.ebx + 0x8u;  // 0063365D add ebx, 0x08
    CallAt(c, R32(0x922928u), 0x00633666);  // 00633660 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00633666 add esp, 0x04
    if (c.eax != 0) {  // 0063366B jz 0x0063368B
        W32(c.eax, 0x7F4AF4u);  // 0063366D mov dword ptr [eax], 0x7F4AF4
        W32(c.eax + 0x4u, 0x62EE70u);  // 00633673 mov dword ptr [eax+0x04], 0x62EE70
        W32(c.eax + 0x8u, c.esi);  // 0063367A mov [eax+0x08], esi
        c.edx = R32(c.ebx);  // 0063367D mov edx, [ebx]
        W32(c.eax + 0xCu, c.edx);  // 0063367F mov [eax+0x0C], edx
        W32(c.eax + 0x10u, 0x3u);  // 00633682 mov dword ptr [eax+0x10], 0x03
        goto loc_0063368D;  // 00633689 jmp 0x0063368D
    }
    c.eax = 0u;  // 0063368B xor eax, eax
loc_0063368D:
    Push(c, 0x0u);  // 0063368D push 0x00
    Push(c, c.eax);  // 0063368F push eax
    Push(c, c.esi);  // 00633690 push esi
    Push(c, 0x0u);  // 00633691 push 0x00
    Push(c, 0x0u);  // 00633693 push 0x00
    Push(c, 0x0u);  // 00633695 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0063369D);  // 00633697 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0063369D add esp, 0x18
    if (c.edi <= 0x2u) {  // 006336A3 jnbe 0x006336BD
        Push(c, 0x6u);  // 006336A5 push 0x06
        Push(c, 0x3u);  // 006336A7 push 0x03
        c.ecx = c.esp + 0x40u;  // 006336A9 lea ecx, [esp+0x40]
        CallAt(c, 0x00015A90, 0x006336B2);  // 006336AD call 0x00015A90
        c.ebx = R32(c.esp + 0x38u);  // 006336B2 mov ebx, [esp+0x38]
        c.edi = R32(c.esp + 0x40u);  // 006336B6 mov edi, [esp+0x40]
        c.ebx = c.ebx + 0x8u;  // 006336BA add ebx, 0x08
    }
    if (c.edi <= 0x1u) {  // 006336C0 jnbe 0x006336D3
        Push(c, 0x5u);  // 006336C2 push 0x05
        Push(c, 0x2u);  // 006336C4 push 0x02
        c.ecx = c.esp + 0x40u;  // 006336C6 lea ecx, [esp+0x40]
        CallAt(c, 0x00015A90, 0x006336CF);  // 006336CA call 0x00015A90
        c.edi = R32(c.esp + 0x40u);  // 006336CF mov edi, [esp+0x40]
    }
    c.ebp = R32(c.esp + 0x38u);  // 006336D3 mov ebp, [esp+0x38]
    c.ebp = c.ebp + 0x4u;  // 006336D7 add ebp, 0x04
    if (int32_t(c.edi) == 0) {  // 006336DC jnbe 0x006336EF
        Push(c, 0x4u);  // 006336DE push 0x04
        Push(c, 0x1u);  // 006336E0 push 0x01
        c.ecx = c.esp + 0x40u;  // 006336E2 lea ecx, [esp+0x40]
        CallAt(c, 0x00015A90, 0x006336EB);  // 006336E6 call 0x00015A90
        c.edi = R32(c.esp + 0x40u);  // 006336EB mov edi, [esp+0x40]
    }
    Push(c, 0x18u);  // 006336EF push 0x18
    CallAt(c, R32(0x922928u), 0x006336F7);  // 006336F1 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006336F7 add esp, 0x04
    if (c.eax != 0) {  // 006336FC jz 0x00633724
        c.ecx = R32(c.esp + 0x38u);  // 006336FE mov ecx, [esp+0x38]
        W32(c.eax, 0x7FFB6Cu);  // 00633702 mov dword ptr [eax], 0x7FFB6C
        W32(c.eax + 0x4u, 0x619210u);  // 00633708 mov dword ptr [eax+0x04], 0x619210
        W32(c.eax + 0x8u, c.esi);  // 0063370F mov [eax+0x08], esi
        c.edx = R32(c.ecx);  // 00633712 mov edx, [ecx]
        W32(c.eax + 0xCu, c.edx);  // 00633714 mov [eax+0x0C], edx
        c.ecx = R32(c.ebp);  // 00633717 mov ecx, [ebp]
        W32(c.eax + 0x10u, c.ecx);  // 0063371A mov [eax+0x10], ecx
        c.edx = R32(c.ebx);  // 0063371D mov edx, [ebx]
        W32(c.eax + 0x14u, c.edx);  // 0063371F mov [eax+0x14], edx
        goto loc_00633726;  // 00633722 jmp 0x00633726
    }
    c.eax = 0u;  // 00633724 xor eax, eax
loc_00633726:
    Push(c, 0x0u);  // 00633726 push 0x00
    Push(c, c.eax);  // 00633728 push eax
    Push(c, c.esi);  // 00633729 push esi
    Push(c, 0x0u);  // 0063372A push 0x00
    Push(c, 0x0u);  // 0063372C push 0x00
    Push(c, 0x0u);  // 0063372E push 0x00
    CallAt(c, R32(0x92216Cu), 0x00633736);  // 00633730 call [0x0092216C]
    c.ecx = R32(0x921F04u);  // 00633736 mov ecx, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 0063373C add esp, 0x18
    if (c.ecx != 0) {  // 00633741 jz 0x00633748
        c.ecx = c.ecx + 0x4u;  // 00633743 add ecx, 0x04
        goto loc_0063374A;  // 00633746 jmp 0x0063374A
    }
    c.ecx = 0u;  // 00633748 xor ecx, ecx
loc_0063374A:
    c.eax = 0xB2C71186u;  // 0063374A mov eax, 0xB2C71186
    Push(c, c.eax);  // 0063374F push eax
    Push(c, c.ecx);  // 00633750 push ecx
    c.ecx = R32(c.ecx);  // 00633751 mov ecx, [ecx]
    c.eax = c.esp;  // 00633753 mov eax, esp
    W32(c.esp + 0x80u, c.esp);  // 00633755 mov [esp+0x80], esp
    W32(c.eax, c.ecx);  // 0063375C mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00633763);  // 0063375E call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00633763 add esp, 0x08
    if (int32_t(c.edi) == 0) {  // 00633768 jnbe 0x0063377B
        Push(c, 0x4u);  // 0063376A push 0x04
        Push(c, 0x1u);  // 0063376C push 0x01
        c.ecx = c.esp + 0x40u;  // 0063376E lea ecx, [esp+0x40]
        CallAt(c, 0x00015A90, 0x00633777);  // 00633772 call 0x00015A90
        c.edi = R32(c.esp + 0x40u);  // 00633777 mov edi, [esp+0x40]
    }
    c.esi = R32(c.esp + 0x38u);  // 0063377B mov esi, [esp+0x38]
    c.eax = R32(c.esi);  // 0063377F mov eax, [esi]
    Push(c, c.eax);  // 00633781 push eax
    CallAt(c, R32(0x922540u), 0x00633788);  // 00633782 call [0x00922540]
    c.esp = c.esp + 0x4u;  // 00633788 add esp, 0x04
    if (c.edi > 0x1u) {  // 0063378E jbe 0x00633795
        c.eax = c.esi + 0x4u;  // 00633790 lea eax, [esi+0x04]
        goto loc_006337B1;  // 00633793 jmp 0x006337B1
    }
    Push(c, 0x5u);  // 00633795 push 0x05
    Push(c, 0x2u);  // 00633797 push 0x02
    c.ecx = c.esp + 0x40u;  // 00633799 lea ecx, [esp+0x40]
    CallAt(c, 0x00015A90, 0x006337A2);  // 0063379D call 0x00015A90
    c.eax = R32(c.esp + 0x38u);  // 006337A2 mov eax, [esp+0x38]
    c.edi = R32(c.esp + 0x40u);  // 006337A6 mov edi, [esp+0x40]
    c.esi = R32(c.esp + 0x38u);  // 006337AA mov esi, [esp+0x38]
    c.eax = c.eax + 0x4u;  // 006337AE add eax, 0x04
loc_006337B1:
    c.eax = R32(c.eax);  // 006337B1 mov eax, [eax]
    Push(c, c.eax);  // 006337B3 push eax
    CallAt(c, R32(0x922540u), 0x006337BA);  // 006337B4 call [0x00922540]
    c.esp = c.esp + 0x4u;  // 006337BA add esp, 0x04
    if (c.edi > 0x2u) {  // 006337C0 jbe 0x006337C7
        c.eax = c.esi + 0x8u;  // 006337C2 lea eax, [esi+0x08]
        goto loc_006337DF;  // 006337C5 jmp 0x006337DF
    }
    Push(c, 0x6u);  // 006337C7 push 0x06
    Push(c, 0x3u);  // 006337C9 push 0x03
    c.ecx = c.esp + 0x40u;  // 006337CB lea ecx, [esp+0x40]
    CallAt(c, 0x00015A90, 0x006337D4);  // 006337CF call 0x00015A90
    c.eax = R32(c.esp + 0x38u);  // 006337D4 mov eax, [esp+0x38]
    c.esi = R32(c.esp + 0x38u);  // 006337D8 mov esi, [esp+0x38]
    c.eax = c.eax + 0x8u;  // 006337DC add eax, 0x08
loc_006337DF:
    c.eax = R32(c.eax);  // 006337DF mov eax, [eax]
    Push(c, c.eax);  // 006337E1 push eax
    CallAt(c, R32(0x922540u), 0x006337E8);  // 006337E2 call [0x00922540]
    c.esp = c.esp + 0x4u;  // 006337E8 add esp, 0x04
    c.ecx = c.esp + 0x24u;  // 006337EB lea ecx, [esp+0x24]
    W8(c.esp + 0x70u, uint8_t(0x0u));  // 006337EF mov byte ptr [esp+0x70], 0x00
    CallAt(c, 0x0011D640, 0x006337F9);  // 006337F4 call 0x0011D640
    ua = c.esi;
    W32(c.esp + 0x70u, 0xFFFFFFFFu);  // 006337FB mov dword ptr [esp+0x70], 0xFFFFFFFF
    if (ua != 0) {  // 00633803 jz 0x0063380E
        Push(c, c.esi);  // 00633805 push esi
        CallAt(c, 0x002F5E10, 0x0063380B);  // 00633806 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0063380B add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x68u);  // 0063380E mov ecx, [esp+0x68]
    c.edi = Pop(c);  // 00633812 pop edi
    c.esi = Pop(c);  // 00633813 pop esi
    c.ebp = Pop(c);  // 00633814 pop ebp
    W32(c.fs_base, c.ecx);  // 00633815 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0063381C pop ebx
    c.esp = c.esp + 0x64u;  // 0063381D add esp, 0x64
    return Ret(c);  // 00633820 ret
}

// BroLvl_piano_lupo_HowitzerCrews_WaitTillLoop_6333FD (006333FD): a piece of BroLvl_piano_lupo_HowitzerCrews (+0x1AD); the texts script_model, c_1stInfsic_01, piano_lupo_howitzer, howitzer, guy; calls ScriptString_FromText, ScriptString_Release, Scr_Alloc, Scr_Free, ScrString_AppendInt, ScriptString_ConcatText, ScrString_CopyAppendInt, ScriptString_Copy, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_SetArray, DynArray_PushBack, DynArray_Resize, Scr_WaitTill; the script interface's 0x922B20, 0x9222F0, 0x922548, 0x9225F0, 0x922B88, 0x922B8C, 0x922B54, 0x922C1C, 0x922928, 0x92216C, 0x922540; a loop
void BroLvl_piano_lupo_HowitzerCrews_WaitTillLoop_6333FD(X86Context& c) {
    uint32_t ua = 0;
    goto loc_006333FD;
loc_00633300:
    Push(c, 0x83AB98u);  // 00633300 push 0x83AB98
    c.ecx = c.esp + 0x18u;  // 00633305 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0063330E);  // 00633309 call 0x0011EB50
    c.eax = c.esp + 0x5Cu;  // 0063330E lea eax, [esp+0x5C]
    Push(c, c.ebx);  // 00633312 push ebx
    Push(c, c.eax);  // 00633313 push eax
    W8(c.esp + 0x78u, uint8_t(0x3u));  // 00633314 mov byte ptr [esp+0x78], 0x03
    CallAt(c, R32(0x922B20u), 0x0063331F);  // 00633319 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0063331F mov ecx, [eax]
    W32(c.esp + 0x4Cu, c.ecx);  // 00633321 mov [esp+0x4C], ecx
    c.edx = R32(c.eax + 0x4u);  // 00633325 mov edx, [eax+0x04]
    W32(c.esp + 0x50u, c.edx);  // 00633328 mov [esp+0x50], edx
    c.eax = R32(c.eax + 0x8u);  // 0063332C mov eax, [eax+0x08]
    Push(c, 0x0u);  // 0063332F push 0x00
    c.ecx = c.esp + 0x50u;  // 00633331 lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 00633335 push ecx
    c.edx = c.esp + 0x24u;  // 00633336 lea edx, [esp+0x24]
    Push(c, c.edx);  // 0063333A push edx
    W32(c.esp + 0x60u, c.eax);  // 0063333B mov [esp+0x60], eax
    CallAt(c, R32(0x9222F0u), 0x00633345);  // 0063333F call [0x009222F0]
    c.esi = c.eax;  // 00633345 mov esi, eax
    c.esp = c.esp + 0x14u;  // 00633347 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0063334A lea ecx, [esp+0x14]
    W32(c.esp + 0x34u, c.esi);  // 0063334E mov [esp+0x34], esi
    W8(c.esp + 0x70u, uint8_t(0x1u));  // 00633352 mov byte ptr [esp+0x70], 0x01
    CallAt(c, 0x0011D640, 0x0063335C);  // 00633357 call 0x0011D640
    Push(c, 0x80CFF4u);  // 0063335C push 0x80CFF4
    c.ecx = c.esp + 0x1Cu;  // 00633361 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0063336A);  // 00633365 call 0x0011EB50
    Push(c, 0x0u);  // 0063336A push 0x00
    c.eax = c.esp + 0x1Cu;  // 0063336C lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00633370 push eax
    Push(c, c.esi);  // 00633371 push esi
    W8(c.esp + 0x7Cu, uint8_t(0x4u));  // 00633372 mov byte ptr [esp+0x7C], 0x04
    CallAt(c, R32(0x922548u), 0x0063337D);  // 00633377 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 0063337D add esp, 0x0C
    c.ecx = c.esp + 0x18u;  // 00633380 lea ecx, [esp+0x18]
    W8(c.esp + 0x70u, uint8_t(0x1u));  // 00633384 mov byte ptr [esp+0x70], 0x01
    CallAt(c, 0x0011D640, 0x0063338E);  // 00633389 call 0x0011D640
    Push(c, 0x80E4BCu);  // 0063338E push 0x80E4BC
    c.ecx = c.esp + 0x20u;  // 00633393 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0063339C);  // 00633397 call 0x0011EB50
    c.ecx = c.esp + 0x1Cu;  // 0063339C lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 006333A0 push ecx
    Push(c, c.esi);  // 006333A1 push esi
    W8(c.esp + 0x78u, uint8_t(0x5u));  // 006333A2 mov byte ptr [esp+0x78], 0x05
    CallAt(c, R32(0x9225F0u), 0x006333AD);  // 006333A7 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 006333AD add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 006333B0 lea ecx, [esp+0x1C]
    W8(c.esp + 0x70u, uint8_t(0x1u));  // 006333B4 mov byte ptr [esp+0x70], 0x01
    CallAt(c, 0x0011D640, 0x006333BE);  // 006333B9 call 0x0011D640
    Push(c, c.ebx);  // 006333BE push ebx
    CallAt(c, R32(0x922B88u), 0x006333C5);  // 006333BF call [0x00922B88]
    c.eax = c.eax - 1u;  // 006333C5 dec eax
    Push(c, c.eax);  // 006333C6 push eax
    Push(c, c.ebx);  // 006333C7 push ebx
    CallAt(c, R32(0x922B8Cu), 0x006333CE);  // 006333C8 call [0x00922B8C]
    c.eax = R32(c.esp + 0x48u);  // 006333CE mov eax, [esp+0x48]
    c.esp = c.esp + 0xCu;  // 006333D2 add esp, 0x0C
    if (c.edi < c.eax) goto loc_00633454;  // 006333D7 jb 0x00633454
    c.eax = c.edi + 0x4u;  // 006333D9 lea eax, [edi+0x04]
    c.eax = c.eax << 2u;  // 006333DC shl eax, 0x02
    Push(c, 0x4u);  // 006333DF push 0x04
    Push(c, c.eax);  // 006333E1 push eax
    W32(c.esp + 0x28u, c.eax);  // 006333E2 mov [esp+0x28], eax
    CallAt(c, 0x002FB3D0, 0x006333EB);  // 006333E6 call 0x002FB3D0
    c.edx = R32(c.esp + 0x28u);  // 006333EB mov edx, [esp+0x28]
    c.ebp = c.eax;  // 006333EF mov ebp, eax
    c.ecx = c.edx + c.ebp * 1;  // 006333F1 lea ecx, [edx+ebp*1]
    c.esp = c.esp + 0x8u;  // 006333F4 add esp, 0x08
    if (c.ebp == c.ecx) goto loc_00633411;  // 006333F9 jz 0x00633411
    goto loc_00633400;  // 006333FB jmp 0x00633400
loc_006333FD:
    c.ecx = c.ecx;  // 006333FD lea ecx, [ecx]
loc_00633400:
    if (c.eax != 0) {  // 00633402 jz 0x0063340A
        W32(c.eax, 0x0u);  // 00633404 mov dword ptr [eax], 0x00
    }
    c.eax = c.eax + 0x4u;  // 0063340A add eax, 0x04
    if (c.eax != c.ecx) goto loc_00633400;  // 0063340F jnz 0x00633400
loc_00633411:
    if (int32_t(c.edi) == 0) goto loc_00633434;  // 00633413 jbe 0x00633434
    c.ecx = R32(c.esp + 0x38u);  // 00633415 mov ecx, [esp+0x38]
    c.eax = c.ebp;  // 00633419 mov eax, ebp
    c.ecx = c.ecx - c.ebp;  // 0063341B sub ecx, ebp
    W32(c.esp + 0x20u, c.edi);  // 0063341D mov [esp+0x20], edi
loc_00633421:
    c.edx = R32(c.ecx + c.eax * 1);  // 00633421 mov edx, [ecx+eax*1]
    W32(c.eax, c.edx);  // 00633424 mov [eax], edx
    c.edx = R32(c.esp + 0x20u);  // 00633426 mov edx, [esp+0x20]
    c.eax = c.eax + 0x4u;  // 0063342A add eax, 0x04
    c.edx = c.edx - 1u;  // 0063342D dec edx
    ua = c.edx;
    W32(c.esp + 0x20u, c.edx);  // 0063342E mov [esp+0x20], edx
    if (ua != 0) goto loc_00633421;  // 00633432 jnz 0x00633421
loc_00633434:
    c.eax = R32(c.esp + 0x38u);  // 00633434 mov eax, [esp+0x38]
    if (c.eax != 0) {  // 0063343A jz 0x00633445
        Push(c, c.eax);  // 0063343C push eax
        CallAt(c, 0x002F5E10, 0x00633442);  // 0063343D call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00633442 add esp, 0x04
    }
    c.eax = c.edi + 0x4u;  // 00633445 lea eax, [edi+0x04]
    W32(c.esp + 0x38u, c.ebp);  // 00633448 mov [esp+0x38], ebp
    c.ebp = R32(c.esp + 0x7Cu);  // 0063344C mov ebp, [esp+0x7C]
    W32(c.esp + 0x3Cu, c.eax);  // 00633450 mov [esp+0x3C], eax
loc_00633454:
    c.eax = R32(c.esp + 0x38u);  // 00633454 mov eax, [esp+0x38]
    Push(c, c.ebp);  // 00633458 push ebp
    W32(c.eax + c.edi * 4, c.esi);  // 00633459 mov [eax+edi*4], esi
    c.ecx = c.esp + 0x34u;  // 0063345C lea ecx, [esp+0x34]
    Push(c, 0x801908u);  // 00633460 push 0x801908
    c.edi = c.edi + 1u;  // 00633465 inc edi
    Push(c, c.ecx);  // 00633466 push ecx
    W32(c.esp + 0x4Cu, c.edi);  // 00633467 mov [esp+0x4C], edi
    CallAt(c, 0x0011A7D0, 0x00633470);  // 0063346B call 0x0011A7D0
    Push(c, 0x801904u);  // 00633470 push 0x801904
    Push(c, c.eax);  // 00633475 push eax
    c.edx = c.esp + 0x40u;  // 00633476 lea edx, [esp+0x40]
    Push(c, c.edx);  // 0063347A push edx
    W8(c.esp + 0x88u, uint8_t(0x6u));  // 0063347B mov byte ptr [esp+0x88], 0x06
    CallAt(c, 0x0011EEC0, 0x00633488);  // 00633483 call 0x0011EEC0
    c.ecx = R32(c.esp + 0x28u);  // 00633488 mov ecx, [esp+0x28]
    Push(c, c.ecx);  // 0063348C push ecx
    Push(c, c.eax);  // 0063348D push eax
    c.edx = c.esp + 0x48u;  // 0063348E lea edx, [esp+0x48]
    Push(c, c.edx);  // 00633492 push edx
    W8(c.esp + 0x94u, uint8_t(0x7u));  // 00633493 mov byte ptr [esp+0x94], 0x07
    CallAt(c, 0x0011B1C0, 0x006334A0);  // 0063349B call 0x0011B1C0
    c.esp = c.esp + 0x20u;  // 006334A0 add esp, 0x20
    c.ecx = c.esp;  // 006334A3 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 006334A5 mov [esp+0x24], esp
    Push(c, c.eax);  // 006334A9 push eax
    W8(c.esp + 0x78u, uint8_t(0x8u));  // 006334AA mov byte ptr [esp+0x78], 0x08
    CallAt(c, 0x0011D5E0, 0x006334B4);  // 006334AF call 0x0011D5E0
    Push(c, c.esi);  // 006334B4 push esi
    CallAt(c, R32(0x922B54u), 0x006334BB);  // 006334B5 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 006334BB add esp, 0x08
    c.ecx = c.esp + 0x28u;  // 006334BE lea ecx, [esp+0x28]
    W8(c.esp + 0x70u, uint8_t(0x7u));  // 006334C2 mov byte ptr [esp+0x70], 0x07
    CallAt(c, 0x0011D640, 0x006334CC);  // 006334C7 call 0x0011D640
    c.ecx = c.esp + 0x2Cu;  // 006334CC lea ecx, [esp+0x2C]
    W8(c.esp + 0x70u, uint8_t(0x6u));  // 006334D0 mov byte ptr [esp+0x70], 0x06
    CallAt(c, 0x0011D640, 0x006334DA);  // 006334D5 call 0x0011D640
    c.ecx = c.esp + 0x30u;  // 006334DA lea ecx, [esp+0x30]
    W8(c.esp + 0x70u, uint8_t(0x1u));  // 006334DE mov byte ptr [esp+0x70], 0x01
    CallAt(c, 0x0011D640, 0x006334E8);  // 006334E3 call 0x0011D640
    Push(c, c.ecx);  // 006334E8 push ecx
    c.eax = c.esp + 0x28u;  // 006334E9 lea eax, [esp+0x28]
    c.ecx = c.esp;  // 006334ED mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 006334EF mov [esp+0x24], esp
    Push(c, c.eax);  // 006334F3 push eax
    CallAt(c, 0x0011D5E0, 0x006334F9);  // 006334F4 call 0x0011D5E0
    Push(c, c.esi);  // 006334F9 push esi
    CallAt(c, R32(0x922C1Cu), 0x00633500);  // 006334FA call [0x00922C1C]
    c.ecx = R32(c.esp + 0x80u);  // 00633500 mov ecx, [esp+0x80]
    Push(c, c.ecx);  // 00633507 push ecx
    CallAt(c, 0x0011DB20, 0x0063350D);  // 00633508 call 0x0011DB20
    c.esi = c.eax;  // 0063350D mov esi, eax
    c.esp = c.esp + 0xCu;  // 0063350F add esp, 0x0C
    if (c.esi == 0) {  // 00633514 jnz 0x0063351B
        c.esi = 0x922E94u;  // 00633516 mov esi, 0x922E94
    }
    Push(c, 0x17930C9Cu);  // 0063351B push 0x17930C9C
    c.ecx = c.esi;  // 00633520 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00633527);  // 00633522 call 0x0011DB70
    c.ecx = 0u;  // 00633527 xor ecx, ecx
    if (c.eax == c.ecx) {  // 0063352B jnz 0x00633554
        W32(c.esp + 0x50u, c.ecx);  // 0063352D mov [esp+0x50], ecx
        W32(c.esp + 0x54u, c.ecx);  // 00633531 mov [esp+0x54], ecx
        W32(c.esp + 0x58u, c.ecx);  // 00633535 mov [esp+0x58], ecx
        c.edx = c.esp + 0x50u;  // 00633539 lea edx, [esp+0x50]
        Push(c, c.edx);  // 0063353D push edx
        Push(c, 0x17930C9Cu);  // 0063353E push 0x17930C9C
        c.ecx = c.esi;  // 00633543 mov ecx, esi
        W8(c.esp + 0x78u, uint8_t(0x9u));  // 00633545 mov byte ptr [esp+0x78], 0x09
        CallAt(c, 0x0045CC80, 0x0063354F);  // 0063354A call 0x0045CC80
        W8(c.esp + 0x70u, uint8_t(0x1u));  // 0063354F mov byte ptr [esp+0x70], 0x01
    }
    c.eax = R32(c.eax);  // 00633554 mov eax, [eax]
    c.ecx = c.esp + 0x34u;  // 00633556 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 0063355A push ecx
    c.ecx = c.eax;  // 0063355B mov ecx, eax
    CallAt(c, 0x00015B50, 0x00633562);  // 0063355D call 0x00015B50
    c.esi = R32(c.esp + 0x10u);  // 00633562 mov esi, [esp+0x10]
    c.esi = c.esi + 1u;  // 00633566 inc esi
    Push(c, c.ebx);  // 00633567 push ebx
    W32(c.esp + 0x14u, c.esi);  // 00633568 mov [esp+0x14], esi
    CallAt(c, R32(0x922B88u), 0x00633572);  // 0063356C call [0x00922B88]
    c.edx = 0u;  // 00633572 xor edx, edx
    c.esp = c.esp + 0x4u;  // 00633574 add esp, 0x04
    SetLow8(c.edx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 00633579 setnle dl
    c.eax = c.edx;  // 0063357C mov eax, edx
    if (c.eax != 0) goto loc_00633300;  // 00633580 jnz 0x00633300
    if (int32_t(c.edi) == 0) {  // 00633588 jnbe 0x0063359B
        Push(c, 0x4u);  // 0063358A push 0x04
        Push(c, 0x1u);  // 0063358C push 0x01
        c.ecx = c.esp + 0x40u;  // 0063358E lea ecx, [esp+0x40]
        CallAt(c, 0x00015A90, 0x00633597);  // 00633592 call 0x00015A90
        c.edi = R32(c.esp + 0x40u);  // 00633597 mov edi, [esp+0x40]
    }
    Push(c, 0x14u);  // 0063359B push 0x14
    CallAt(c, R32(0x922928u), 0x006335A3);  // 0063359D call [0x00922928]
    c.esi = R32(c.esp + 0x7Cu);  // 006335A3 mov esi, [esp+0x7C]
    c.esp = c.esp + 0x4u;  // 006335A7 add esp, 0x04
    ua = c.eax;
    c.ebp = 0x62EE70u;  // 006335AC mov ebp, 0x62EE70
    if (ua != 0) {  // 006335B1 jz 0x006335D1
        c.ecx = R32(c.esp + 0x38u);  // 006335B3 mov ecx, [esp+0x38]
        W32(c.eax, 0x7F4AF4u);  // 006335B7 mov dword ptr [eax], 0x7F4AF4
        W32(c.eax + 0x4u, c.ebp);  // 006335BD mov [eax+0x04], ebp
        W32(c.eax + 0x8u, c.esi);  // 006335C0 mov [eax+0x08], esi
        c.edx = R32(c.ecx);  // 006335C3 mov edx, [ecx]
        W32(c.eax + 0xCu, c.edx);  // 006335C5 mov [eax+0x0C], edx
        W32(c.eax + 0x10u, 0x1u);  // 006335C8 mov dword ptr [eax+0x10], 0x01
        goto loc_006335D3;  // 006335CF jmp 0x006335D3
    }
    c.eax = 0u;  // 006335D1 xor eax, eax
loc_006335D3:
    Push(c, 0x0u);  // 006335D3 push 0x00
    Push(c, c.eax);  // 006335D5 push eax
    Push(c, c.esi);  // 006335D6 push esi
    Push(c, 0x0u);  // 006335D7 push 0x00
    Push(c, 0x0u);  // 006335D9 push 0x00
    Push(c, 0x0u);  // 006335DB push 0x00
    CallAt(c, R32(0x92216Cu), 0x006335E3);  // 006335DD call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006335E3 add esp, 0x18
    if (c.edi <= 0x1u) {  // 006335E9 jnbe 0x006335FC
        Push(c, 0x5u);  // 006335EB push 0x05
        Push(c, 0x2u);  // 006335ED push 0x02
        c.ecx = c.esp + 0x40u;  // 006335EF lea ecx, [esp+0x40]
        CallAt(c, 0x00015A90, 0x006335F8);  // 006335F3 call 0x00015A90
        c.edi = R32(c.esp + 0x40u);  // 006335F8 mov edi, [esp+0x40]
    }
    c.ebx = R32(c.esp + 0x38u);  // 006335FC mov ebx, [esp+0x38]
    Push(c, 0x14u);  // 00633600 push 0x14
    c.ebx = c.ebx + 0x4u;  // 00633602 add ebx, 0x04
    CallAt(c, R32(0x922928u), 0x0063360B);  // 00633605 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0063360B add esp, 0x04
    if (c.eax != 0) {  // 00633610 jz 0x0063362C
        W32(c.eax, 0x7F4AF4u);  // 00633612 mov dword ptr [eax], 0x7F4AF4
        W32(c.eax + 0x4u, c.ebp);  // 00633618 mov [eax+0x04], ebp
        W32(c.eax + 0x8u, c.esi);  // 0063361B mov [eax+0x08], esi
        c.ecx = R32(c.ebx);  // 0063361E mov ecx, [ebx]
        W32(c.eax + 0xCu, c.ecx);  // 00633620 mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, 0x2u);  // 00633623 mov dword ptr [eax+0x10], 0x02
        goto loc_0063362E;  // 0063362A jmp 0x0063362E
    }
    c.eax = 0u;  // 0063362C xor eax, eax
loc_0063362E:
    Push(c, 0x0u);  // 0063362E push 0x00
    Push(c, c.eax);  // 00633630 push eax
    Push(c, c.esi);  // 00633631 push esi
    Push(c, 0x0u);  // 00633632 push 0x00
    Push(c, 0x0u);  // 00633634 push 0x00
    Push(c, 0x0u);  // 00633636 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0063363E);  // 00633638 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0063363E add esp, 0x18
    if (c.edi <= 0x2u) {  // 00633644 jnbe 0x00633657
        Push(c, 0x6u);  // 00633646 push 0x06
        Push(c, 0x3u);  // 00633648 push 0x03
        c.ecx = c.esp + 0x40u;  // 0063364A lea ecx, [esp+0x40]
        CallAt(c, 0x00015A90, 0x00633653);  // 0063364E call 0x00015A90
        c.edi = R32(c.esp + 0x40u);  // 00633653 mov edi, [esp+0x40]
    }
    c.ebx = R32(c.esp + 0x38u);  // 00633657 mov ebx, [esp+0x38]
    Push(c, 0x14u);  // 0063365B push 0x14
    c.ebx = c.ebx + 0x8u;  // 0063365D add ebx, 0x08
    CallAt(c, R32(0x922928u), 0x00633666);  // 00633660 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00633666 add esp, 0x04
    if (c.eax != 0) {  // 0063366B jz 0x0063368B
        W32(c.eax, 0x7F4AF4u);  // 0063366D mov dword ptr [eax], 0x7F4AF4
        W32(c.eax + 0x4u, 0x62EE70u);  // 00633673 mov dword ptr [eax+0x04], 0x62EE70
        W32(c.eax + 0x8u, c.esi);  // 0063367A mov [eax+0x08], esi
        c.edx = R32(c.ebx);  // 0063367D mov edx, [ebx]
        W32(c.eax + 0xCu, c.edx);  // 0063367F mov [eax+0x0C], edx
        W32(c.eax + 0x10u, 0x3u);  // 00633682 mov dword ptr [eax+0x10], 0x03
        goto loc_0063368D;  // 00633689 jmp 0x0063368D
    }
    c.eax = 0u;  // 0063368B xor eax, eax
loc_0063368D:
    Push(c, 0x0u);  // 0063368D push 0x00
    Push(c, c.eax);  // 0063368F push eax
    Push(c, c.esi);  // 00633690 push esi
    Push(c, 0x0u);  // 00633691 push 0x00
    Push(c, 0x0u);  // 00633693 push 0x00
    Push(c, 0x0u);  // 00633695 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0063369D);  // 00633697 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0063369D add esp, 0x18
    if (c.edi <= 0x2u) {  // 006336A3 jnbe 0x006336BD
        Push(c, 0x6u);  // 006336A5 push 0x06
        Push(c, 0x3u);  // 006336A7 push 0x03
        c.ecx = c.esp + 0x40u;  // 006336A9 lea ecx, [esp+0x40]
        CallAt(c, 0x00015A90, 0x006336B2);  // 006336AD call 0x00015A90
        c.ebx = R32(c.esp + 0x38u);  // 006336B2 mov ebx, [esp+0x38]
        c.edi = R32(c.esp + 0x40u);  // 006336B6 mov edi, [esp+0x40]
        c.ebx = c.ebx + 0x8u;  // 006336BA add ebx, 0x08
    }
    if (c.edi <= 0x1u) {  // 006336C0 jnbe 0x006336D3
        Push(c, 0x5u);  // 006336C2 push 0x05
        Push(c, 0x2u);  // 006336C4 push 0x02
        c.ecx = c.esp + 0x40u;  // 006336C6 lea ecx, [esp+0x40]
        CallAt(c, 0x00015A90, 0x006336CF);  // 006336CA call 0x00015A90
        c.edi = R32(c.esp + 0x40u);  // 006336CF mov edi, [esp+0x40]
    }
    c.ebp = R32(c.esp + 0x38u);  // 006336D3 mov ebp, [esp+0x38]
    c.ebp = c.ebp + 0x4u;  // 006336D7 add ebp, 0x04
    if (int32_t(c.edi) == 0) {  // 006336DC jnbe 0x006336EF
        Push(c, 0x4u);  // 006336DE push 0x04
        Push(c, 0x1u);  // 006336E0 push 0x01
        c.ecx = c.esp + 0x40u;  // 006336E2 lea ecx, [esp+0x40]
        CallAt(c, 0x00015A90, 0x006336EB);  // 006336E6 call 0x00015A90
        c.edi = R32(c.esp + 0x40u);  // 006336EB mov edi, [esp+0x40]
    }
    Push(c, 0x18u);  // 006336EF push 0x18
    CallAt(c, R32(0x922928u), 0x006336F7);  // 006336F1 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006336F7 add esp, 0x04
    if (c.eax != 0) {  // 006336FC jz 0x00633724
        c.ecx = R32(c.esp + 0x38u);  // 006336FE mov ecx, [esp+0x38]
        W32(c.eax, 0x7FFB6Cu);  // 00633702 mov dword ptr [eax], 0x7FFB6C
        W32(c.eax + 0x4u, 0x619210u);  // 00633708 mov dword ptr [eax+0x04], 0x619210
        W32(c.eax + 0x8u, c.esi);  // 0063370F mov [eax+0x08], esi
        c.edx = R32(c.ecx);  // 00633712 mov edx, [ecx]
        W32(c.eax + 0xCu, c.edx);  // 00633714 mov [eax+0x0C], edx
        c.ecx = R32(c.ebp);  // 00633717 mov ecx, [ebp]
        W32(c.eax + 0x10u, c.ecx);  // 0063371A mov [eax+0x10], ecx
        c.edx = R32(c.ebx);  // 0063371D mov edx, [ebx]
        W32(c.eax + 0x14u, c.edx);  // 0063371F mov [eax+0x14], edx
        goto loc_00633726;  // 00633722 jmp 0x00633726
    }
    c.eax = 0u;  // 00633724 xor eax, eax
loc_00633726:
    Push(c, 0x0u);  // 00633726 push 0x00
    Push(c, c.eax);  // 00633728 push eax
    Push(c, c.esi);  // 00633729 push esi
    Push(c, 0x0u);  // 0063372A push 0x00
    Push(c, 0x0u);  // 0063372C push 0x00
    Push(c, 0x0u);  // 0063372E push 0x00
    CallAt(c, R32(0x92216Cu), 0x00633736);  // 00633730 call [0x0092216C]
    c.ecx = R32(0x921F04u);  // 00633736 mov ecx, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 0063373C add esp, 0x18
    if (c.ecx != 0) {  // 00633741 jz 0x00633748
        c.ecx = c.ecx + 0x4u;  // 00633743 add ecx, 0x04
        goto loc_0063374A;  // 00633746 jmp 0x0063374A
    }
    c.ecx = 0u;  // 00633748 xor ecx, ecx
loc_0063374A:
    c.eax = 0xB2C71186u;  // 0063374A mov eax, 0xB2C71186
    Push(c, c.eax);  // 0063374F push eax
    Push(c, c.ecx);  // 00633750 push ecx
    c.ecx = R32(c.ecx);  // 00633751 mov ecx, [ecx]
    c.eax = c.esp;  // 00633753 mov eax, esp
    W32(c.esp + 0x80u, c.esp);  // 00633755 mov [esp+0x80], esp
    W32(c.eax, c.ecx);  // 0063375C mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00633763);  // 0063375E call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00633763 add esp, 0x08
    if (int32_t(c.edi) == 0) {  // 00633768 jnbe 0x0063377B
        Push(c, 0x4u);  // 0063376A push 0x04
        Push(c, 0x1u);  // 0063376C push 0x01
        c.ecx = c.esp + 0x40u;  // 0063376E lea ecx, [esp+0x40]
        CallAt(c, 0x00015A90, 0x00633777);  // 00633772 call 0x00015A90
        c.edi = R32(c.esp + 0x40u);  // 00633777 mov edi, [esp+0x40]
    }
    c.esi = R32(c.esp + 0x38u);  // 0063377B mov esi, [esp+0x38]
    c.eax = R32(c.esi);  // 0063377F mov eax, [esi]
    Push(c, c.eax);  // 00633781 push eax
    CallAt(c, R32(0x922540u), 0x00633788);  // 00633782 call [0x00922540]
    c.esp = c.esp + 0x4u;  // 00633788 add esp, 0x04
    if (c.edi > 0x1u) {  // 0063378E jbe 0x00633795
        c.eax = c.esi + 0x4u;  // 00633790 lea eax, [esi+0x04]
        goto loc_006337B1;  // 00633793 jmp 0x006337B1
    }
    Push(c, 0x5u);  // 00633795 push 0x05
    Push(c, 0x2u);  // 00633797 push 0x02
    c.ecx = c.esp + 0x40u;  // 00633799 lea ecx, [esp+0x40]
    CallAt(c, 0x00015A90, 0x006337A2);  // 0063379D call 0x00015A90
    c.eax = R32(c.esp + 0x38u);  // 006337A2 mov eax, [esp+0x38]
    c.edi = R32(c.esp + 0x40u);  // 006337A6 mov edi, [esp+0x40]
    c.esi = R32(c.esp + 0x38u);  // 006337AA mov esi, [esp+0x38]
    c.eax = c.eax + 0x4u;  // 006337AE add eax, 0x04
loc_006337B1:
    c.eax = R32(c.eax);  // 006337B1 mov eax, [eax]
    Push(c, c.eax);  // 006337B3 push eax
    CallAt(c, R32(0x922540u), 0x006337BA);  // 006337B4 call [0x00922540]
    c.esp = c.esp + 0x4u;  // 006337BA add esp, 0x04
    if (c.edi > 0x2u) {  // 006337C0 jbe 0x006337C7
        c.eax = c.esi + 0x8u;  // 006337C2 lea eax, [esi+0x08]
        goto loc_006337DF;  // 006337C5 jmp 0x006337DF
    }
    Push(c, 0x6u);  // 006337C7 push 0x06
    Push(c, 0x3u);  // 006337C9 push 0x03
    c.ecx = c.esp + 0x40u;  // 006337CB lea ecx, [esp+0x40]
    CallAt(c, 0x00015A90, 0x006337D4);  // 006337CF call 0x00015A90
    c.eax = R32(c.esp + 0x38u);  // 006337D4 mov eax, [esp+0x38]
    c.esi = R32(c.esp + 0x38u);  // 006337D8 mov esi, [esp+0x38]
    c.eax = c.eax + 0x8u;  // 006337DC add eax, 0x08
loc_006337DF:
    c.eax = R32(c.eax);  // 006337DF mov eax, [eax]
    Push(c, c.eax);  // 006337E1 push eax
    CallAt(c, R32(0x922540u), 0x006337E8);  // 006337E2 call [0x00922540]
    c.esp = c.esp + 0x4u;  // 006337E8 add esp, 0x04
    c.ecx = c.esp + 0x24u;  // 006337EB lea ecx, [esp+0x24]
    W8(c.esp + 0x70u, uint8_t(0x0u));  // 006337EF mov byte ptr [esp+0x70], 0x00
    CallAt(c, 0x0011D640, 0x006337F9);  // 006337F4 call 0x0011D640
    ua = c.esi;
    W32(c.esp + 0x70u, 0xFFFFFFFFu);  // 006337FB mov dword ptr [esp+0x70], 0xFFFFFFFF
    if (ua != 0) {  // 00633803 jz 0x0063380E
        Push(c, c.esi);  // 00633805 push esi
        CallAt(c, 0x002F5E10, 0x0063380B);  // 00633806 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0063380B add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x68u);  // 0063380E mov ecx, [esp+0x68]
    c.edi = Pop(c);  // 00633812 pop edi
    c.esi = Pop(c);  // 00633813 pop esi
    c.ebp = Pop(c);  // 00633814 pop ebp
    W32(c.fs_base, c.ecx);  // 00633815 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0063381C pop ebx
    c.esp = c.esp + 0x64u;  // 0063381D add esp, 0x64
    return Ret(c);  // 00633820 ret
}

// BroLvl_piano_lupo_Ev6SceneAnimNodes_WaitLoop_636810 (00636810): the texts targetname, ev6_sceneanim_node1, ev6_sceneanim_node2, ev6_sceneanim_node3, ev6_sceneanim_node4, ev6_naval_goal3; calls ScriptString_FromText, ScriptString_Release, Scr_Wait, BroLvl_piano_lupo_Ev6SceneAnim; the script interface's 0x9221CC, 0x922928, 0x92216C, 0x922214, 0x922210, 0x922688; a loop; an SEH frame
void BroLvl_piano_lupo_Ev6SceneAnimNodes_WaitLoop_636810(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00636810 push 0xFFFFFFFF
    Push(c, 0x3563E1u);  // 00636812 push 0x3563E1
    c.eax = R32(c.fs_base);  // 00636817 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0063681D push eax
    W32(c.fs_base, c.esp);  // 0063681E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 00636825 sub esp, 0x1C
    Push(c, c.ebx);  // 00636828 push ebx
    Push(c, c.ebp);  // 00636829 push ebp
    Push(c, c.esi);  // 0063682A push esi
    Push(c, c.edi);  // 0063682B push edi
    Push(c, 0x82DDA8u);  // 0063682C push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 00636831 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0063683A);  // 00636835 call 0x0011EB50
    c.edi = 0u;  // 0063683A xor edi, edi
    Push(c, 0x8116A4u);  // 0063683C push 0x8116A4
    c.ecx = c.esp + 0x14u;  // 00636841 lea ecx, [esp+0x14]
    W32(c.esp + 0x38u, c.edi);  // 00636845 mov [esp+0x38], edi
    CallAt(c, 0x0011EB50, 0x0063684E);  // 00636849 call 0x0011EB50
    Push(c, c.edi);  // 0063684E push edi
    Push(c, c.edi);  // 0063684F push edi
    c.eax = c.esp + 0x1Cu;  // 00636850 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00636854 push eax
    c.ecx = c.esp + 0x1Cu;  // 00636855 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00636859 push ecx
    W8(c.esp + 0x44u, uint8_t(0x1u));  // 0063685A mov byte ptr [esp+0x44], 0x01
    CallAt(c, R32(0x9221CCu), 0x00636865);  // 0063685F call [0x009221CC]
    c.esi = c.esi | 0xFFFFFFFFu;  // 00636865 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 00636868 add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x18u, c.eax);  // 0063686D mov [esp+0x18], eax
    if (ua == ub) {  // 00636871 jnz 0x00636877
        W32(c.esp + 0x18u, c.edi);  // 00636873 mov [esp+0x18], edi
    }
    c.ecx = c.esp + 0x10u;  // 00636877 lea ecx, [esp+0x10]
    W8(c.esp + 0x34u, uint8_t(0x0u));  // 0063687B mov byte ptr [esp+0x34], 0x00
    CallAt(c, 0x0011D640, 0x00636885);  // 00636880 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00636885 lea ecx, [esp+0x14]
    W32(c.esp + 0x34u, c.esi);  // 00636889 mov [esp+0x34], esi
    CallAt(c, 0x0011D640, 0x00636892);  // 0063688D call 0x0011D640
    Push(c, 0x82DDA8u);  // 00636892 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 00636897 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006368A0);  // 0063689B call 0x0011EB50
    c.ebx = 0x2u;  // 006368A0 mov ebx, 0x02
    Push(c, 0x80EDB8u);  // 006368A5 push 0x80EDB8
    c.ecx = c.esp + 0x18u;  // 006368AA lea ecx, [esp+0x18]
    W32(c.esp + 0x38u, c.ebx);  // 006368AE mov [esp+0x38], ebx
    CallAt(c, 0x0011EB50, 0x006368B7);  // 006368B2 call 0x0011EB50
    Push(c, c.edi);  // 006368B7 push edi
    Push(c, c.edi);  // 006368B8 push edi
    c.edx = c.esp + 0x18u;  // 006368B9 lea edx, [esp+0x18]
    Push(c, c.edx);  // 006368BD push edx
    c.eax = c.esp + 0x20u;  // 006368BE lea eax, [esp+0x20]
    Push(c, c.eax);  // 006368C2 push eax
    W8(c.esp + 0x44u, uint8_t(0x3u));  // 006368C3 mov byte ptr [esp+0x44], 0x03
    CallAt(c, R32(0x9221CCu), 0x006368CE);  // 006368C8 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 006368CE add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x1Cu, c.eax);  // 006368D3 mov [esp+0x1C], eax
    if (ua == ub) {  // 006368D7 jnz 0x006368DD
        W32(c.esp + 0x1Cu, c.edi);  // 006368D9 mov [esp+0x1C], edi
    }
    c.ecx = c.esp + 0x14u;  // 006368DD lea ecx, [esp+0x14]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 006368E1 mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011D640, 0x006368EA);  // 006368E5 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 006368EA lea ecx, [esp+0x10]
    W32(c.esp + 0x34u, c.esi);  // 006368EE mov [esp+0x34], esi
    CallAt(c, 0x0011D640, 0x006368F7);  // 006368F2 call 0x0011D640
    Push(c, 0x82DDA8u);  // 006368F7 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 006368FC lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00636905);  // 00636900 call 0x0011EB50
    Push(c, 0x80EDA4u);  // 00636905 push 0x80EDA4
    c.ecx = c.esp + 0x18u;  // 0063690A lea ecx, [esp+0x18]
    W32(c.esp + 0x38u, 0x4u);  // 0063690E mov dword ptr [esp+0x38], 0x04
    CallAt(c, 0x0011EB50, 0x0063691B);  // 00636916 call 0x0011EB50
    Push(c, c.edi);  // 0063691B push edi
    Push(c, c.edi);  // 0063691C push edi
    c.ecx = c.esp + 0x18u;  // 0063691D lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00636921 push ecx
    c.edx = c.esp + 0x20u;  // 00636922 lea edx, [esp+0x20]
    Push(c, c.edx);  // 00636926 push edx
    W8(c.esp + 0x44u, uint8_t(0x5u));  // 00636927 mov byte ptr [esp+0x44], 0x05
    CallAt(c, R32(0x9221CCu), 0x00636932);  // 0063692C call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00636932 add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x20u, c.eax);  // 00636937 mov [esp+0x20], eax
    if (ua == ub) {  // 0063693B jnz 0x00636941
        W32(c.esp + 0x20u, c.edi);  // 0063693D mov [esp+0x20], edi
    }
    c.ecx = c.esp + 0x14u;  // 00636941 lea ecx, [esp+0x14]
    W8(c.esp + 0x34u, uint8_t(0x4u));  // 00636945 mov byte ptr [esp+0x34], 0x04
    CallAt(c, 0x0011D640, 0x0063694F);  // 0063694A call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0063694F lea ecx, [esp+0x10]
    W32(c.esp + 0x34u, c.esi);  // 00636953 mov [esp+0x34], esi
    CallAt(c, 0x0011D640, 0x0063695C);  // 00636957 call 0x0011D640
    Push(c, 0x82DDA8u);  // 0063695C push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 00636961 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0063696A);  // 00636965 call 0x0011EB50
    c.ebx = 0x6u;  // 0063696A mov ebx, 0x06
    Push(c, 0x80ED90u);  // 0063696F push 0x80ED90
    c.ecx = c.esp + 0x18u;  // 00636974 lea ecx, [esp+0x18]
    W32(c.esp + 0x38u, c.ebx);  // 00636978 mov [esp+0x38], ebx
    CallAt(c, 0x0011EB50, 0x00636981);  // 0063697C call 0x0011EB50
    Push(c, c.edi);  // 00636981 push edi
    Push(c, c.edi);  // 00636982 push edi
    c.eax = c.esp + 0x18u;  // 00636983 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00636987 push eax
    c.ecx = c.esp + 0x20u;  // 00636988 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0063698C push ecx
    W8(c.esp + 0x44u, uint8_t(0x7u));  // 0063698D mov byte ptr [esp+0x44], 0x07
    CallAt(c, R32(0x9221CCu), 0x00636998);  // 00636992 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00636998 add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x24u, c.eax);  // 0063699D mov [esp+0x24], eax
    if (ua == ub) {  // 006369A1 jnz 0x006369A7
        W32(c.esp + 0x24u, c.edi);  // 006369A3 mov [esp+0x24], edi
    }
    c.ecx = c.esp + 0x14u;  // 006369A7 lea ecx, [esp+0x14]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 006369AB mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011D640, 0x006369B4);  // 006369AF call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 006369B4 lea ecx, [esp+0x10]
    W32(c.esp + 0x34u, c.esi);  // 006369B8 mov [esp+0x34], esi
    CallAt(c, 0x0011D640, 0x006369C1);  // 006369BC call 0x0011D640
    Push(c, 0x82DDA8u);  // 006369C1 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 006369C6 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006369CF);  // 006369CA call 0x0011EB50
    c.ebx = 0x8u;  // 006369CF mov ebx, 0x08
    Push(c, 0x80E26Cu);  // 006369D4 push 0x80E26C
    c.ecx = c.esp + 0x18u;  // 006369D9 lea ecx, [esp+0x18]
    W32(c.esp + 0x38u, c.ebx);  // 006369DD mov [esp+0x38], ebx
    CallAt(c, 0x0011EB50, 0x006369E6);  // 006369E1 call 0x0011EB50
    Push(c, c.edi);  // 006369E6 push edi
    Push(c, c.edi);  // 006369E7 push edi
    c.edx = c.esp + 0x18u;  // 006369E8 lea edx, [esp+0x18]
    Push(c, c.edx);  // 006369EC push edx
    c.eax = c.esp + 0x20u;  // 006369ED lea eax, [esp+0x20]
    Push(c, c.eax);  // 006369F1 push eax
    W8(c.esp + 0x44u, uint8_t(0x9u));  // 006369F2 mov byte ptr [esp+0x44], 0x09
    CallAt(c, R32(0x9221CCu), 0x006369FD);  // 006369F7 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 006369FD add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x28u, c.eax);  // 00636A02 mov [esp+0x28], eax
    if (ua == ub) {  // 00636A06 jnz 0x00636A0C
        W32(c.esp + 0x28u, c.edi);  // 00636A08 mov [esp+0x28], edi
    }
    c.ecx = c.esp + 0x14u;  // 00636A0C lea ecx, [esp+0x14]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 00636A10 mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011D640, 0x00636A19);  // 00636A14 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00636A19 lea ecx, [esp+0x10]
    W32(c.esp + 0x34u, c.esi);  // 00636A1D mov [esp+0x34], esi
    CallAt(c, 0x0011D640, 0x00636A26);  // 00636A21 call 0x0011D640
    c.ecx = R32(0x921F04u);  // 00636A26 mov ecx, [0x00921F04]
    c.esi = R32(c.ecx + 0x8B8u);  // 00636A2C mov esi, [ecx+0x8B8]
    Push(c, 0x14u);  // 00636A32 push 0x14
    CallAt(c, R32(0x922928u), 0x00636A3A);  // 00636A34 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00636A3A add esp, 0x04
    ua = c.eax;
    c.ebp = 0x60C130u;  // 00636A3F mov ebp, 0x60C130
    c.edi = 0x397E0273u;  // 00636A44 mov edi, 0x397E0273
    if (ua != 0) {  // 00636A49 jz 0x00636A5F
        W32(c.eax, 0x7F4B90u);  // 00636A4B mov dword ptr [eax], 0x7F4B90
        W32(c.eax + 0x4u, c.ebp);  // 00636A51 mov [eax+0x04], ebp
        W32(c.eax + 0x8u, c.esi);  // 00636A54 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 00636A57 mov [eax+0x0C], edi
        W32(c.eax + 0x10u, c.ebx);  // 00636A5A mov [eax+0x10], ebx
        goto loc_00636A61;  // 00636A5D jmp 0x00636A61
    }
    c.eax = 0u;  // 00636A5F xor eax, eax
loc_00636A61:
    Push(c, 0x0u);  // 00636A61 push 0x00
    Push(c, c.eax);  // 00636A63 push eax
    Push(c, c.esi);  // 00636A64 push esi
    Push(c, 0x0u);  // 00636A65 push 0x00
    Push(c, 0x0u);  // 00636A67 push 0x00
    Push(c, 0x0u);  // 00636A69 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00636A71);  // 00636A6B call [0x0092216C]
    c.edx = R32(0x921F04u);  // 00636A71 mov edx, [0x00921F04]
    c.esi = R32(c.edx + 0x880u);  // 00636A77 mov esi, [edx+0x880]
    Push(c, 0x14u);  // 00636A7D push 0x14
    CallAt(c, R32(0x922928u), 0x00636A85);  // 00636A7F call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 00636A85 add esp, 0x1C
    if (c.eax != 0) {  // 00636A8A jz 0x00636AA0
        W32(c.eax, 0x7F4B90u);  // 00636A8C mov dword ptr [eax], 0x7F4B90
        W32(c.eax + 0x4u, c.ebp);  // 00636A92 mov [eax+0x04], ebp
        W32(c.eax + 0x8u, c.esi);  // 00636A95 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 00636A98 mov [eax+0x0C], edi
        W32(c.eax + 0x10u, c.ebx);  // 00636A9B mov [eax+0x10], ebx
        goto loc_00636AA2;  // 00636A9E jmp 0x00636AA2
    }
    c.eax = 0u;  // 00636AA0 xor eax, eax
loc_00636AA2:
    Push(c, 0x0u);  // 00636AA2 push 0x00
    Push(c, c.eax);  // 00636AA4 push eax
    Push(c, c.esi);  // 00636AA5 push esi
    Push(c, 0x0u);  // 00636AA6 push 0x00
    Push(c, 0x0u);  // 00636AA8 push 0x00
    Push(c, 0x0u);  // 00636AAA push 0x00
    CallAt(c, R32(0x92216Cu), 0x00636AB2);  // 00636AAC call [0x0092216C]
    c.eax = R32(0x921F04u);  // 00636AB2 mov eax, [0x00921F04]
    c.esi = R32(c.eax + 0x854u);  // 00636AB7 mov esi, [eax+0x854]
    Push(c, 0x14u);  // 00636ABD push 0x14
    CallAt(c, R32(0x922928u), 0x00636AC5);  // 00636ABF call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 00636AC5 add esp, 0x1C
    if (c.eax != 0) {  // 00636ACA jz 0x00636AE0
        W32(c.eax, 0x7F4B90u);  // 00636ACC mov dword ptr [eax], 0x7F4B90
        W32(c.eax + 0x4u, c.ebp);  // 00636AD2 mov [eax+0x04], ebp
        W32(c.eax + 0x8u, c.esi);  // 00636AD5 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 00636AD8 mov [eax+0x0C], edi
        W32(c.eax + 0x10u, c.ebx);  // 00636ADB mov [eax+0x10], ebx
        goto loc_00636AE2;  // 00636ADE jmp 0x00636AE2
    }
    c.eax = 0u;  // 00636AE0 xor eax, eax
loc_00636AE2:
    Push(c, 0x0u);  // 00636AE2 push 0x00
    Push(c, c.eax);  // 00636AE4 push eax
    Push(c, c.esi);  // 00636AE5 push esi
    Push(c, 0x0u);  // 00636AE6 push 0x00
    Push(c, 0x0u);  // 00636AE8 push 0x00
    Push(c, 0x0u);  // 00636AEA push 0x00
    CallAt(c, R32(0x92216Cu), 0x00636AF2);  // 00636AEC call [0x0092216C]
    c.ecx = R32(0x921F04u);  // 00636AF2 mov ecx, [0x00921F04]
    c.esi = R32(c.ecx + 0x960u);  // 00636AF8 mov esi, [ecx+0x960]
    Push(c, 0x14u);  // 00636AFE push 0x14
    CallAt(c, R32(0x922928u), 0x00636B06);  // 00636B00 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 00636B06 add esp, 0x1C
    if (c.eax != 0) {  // 00636B0B jz 0x00636B21
        W32(c.eax, 0x7F4B90u);  // 00636B0D mov dword ptr [eax], 0x7F4B90
        W32(c.eax + 0x4u, c.ebp);  // 00636B13 mov [eax+0x04], ebp
        W32(c.eax + 0x8u, c.esi);  // 00636B16 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 00636B19 mov [eax+0x0C], edi
        W32(c.eax + 0x10u, c.ebx);  // 00636B1C mov [eax+0x10], ebx
        goto loc_00636B23;  // 00636B1F jmp 0x00636B23
    }
    c.eax = 0u;  // 00636B21 xor eax, eax
loc_00636B23:
    Push(c, 0x0u);  // 00636B23 push 0x00
    Push(c, c.eax);  // 00636B25 push eax
    Push(c, c.esi);  // 00636B26 push esi
    Push(c, 0x0u);  // 00636B27 push 0x00
    Push(c, 0x0u);  // 00636B29 push 0x00
    Push(c, 0x0u);  // 00636B2B push 0x00
    CallAt(c, R32(0x92216Cu), 0x00636B33);  // 00636B2D call [0x0092216C]
    c.edx = R32(0x921F04u);  // 00636B33 mov edx, [0x00921F04]
    c.esi = R32(c.edx + 0x95Cu);  // 00636B39 mov esi, [edx+0x95C]
    Push(c, 0x14u);  // 00636B3F push 0x14
    CallAt(c, R32(0x922928u), 0x00636B47);  // 00636B41 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 00636B47 add esp, 0x1C
    if (c.eax != 0) {  // 00636B4C jz 0x00636B62
        W32(c.eax, 0x7F4B90u);  // 00636B4E mov dword ptr [eax], 0x7F4B90
        W32(c.eax + 0x4u, c.ebp);  // 00636B54 mov [eax+0x04], ebp
        W32(c.eax + 0x8u, c.esi);  // 00636B57 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 00636B5A mov [eax+0x0C], edi
        W32(c.eax + 0x10u, c.ebx);  // 00636B5D mov [eax+0x10], ebx
        goto loc_00636B64;  // 00636B60 jmp 0x00636B64
    }
    c.eax = 0u;  // 00636B62 xor eax, eax
loc_00636B64:
    Push(c, 0x0u);  // 00636B64 push 0x00
    Push(c, c.eax);  // 00636B66 push eax
    Push(c, c.esi);  // 00636B67 push esi
    Push(c, 0x0u);  // 00636B68 push 0x00
    Push(c, 0x0u);  // 00636B6A push 0x00
    Push(c, 0x0u);  // 00636B6C push 0x00
    CallAt(c, R32(0x92216Cu), 0x00636B74);  // 00636B6E call [0x0092216C]
    c.eax = R32(0x921F04u);  // 00636B74 mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x8B8u);  // 00636B79 mov ecx, [eax+0x8B8]
    Push(c, c.ecx);  // 00636B7F push ecx
    CallAt(c, R32(0x922214u), 0x00636B86);  // 00636B80 call [0x00922214]
    c.esp = c.esp + 0x1Cu;  // 00636B86 add esp, 0x1C
    ua = c.eax;
    c.edi = 0x60C870u;  // 00636B8B mov edi, 0x60C870
    if (ua == 0) goto loc_00636C29;  // 00636B90 jz 0x00636C29
    c.edx = R32(0x921F04u);  // 00636B96 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x8B8u);  // 00636B9C mov eax, [edx+0x8B8]
    Push(c, c.eax);  // 00636BA2 push eax
    CallAt(c, R32(0x922210u), 0x00636BA9);  // 00636BA3 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00636BA9 add esp, 0x04
    if (c.eax == 0) goto loc_00636C17;  // 00636BAE jz 0x00636C17
    c.ecx = R32(0x921F04u);  // 00636BB0 mov ecx, [0x00921F04]
    c.edx = R32(c.ecx + 0x8B8u);  // 00636BB6 mov edx, [ecx+0x8B8]
    c.eax = c.esp + 0x18u;  // 00636BBC lea eax, [esp+0x18]
    Push(c, c.eax);  // 00636BC0 push eax
    Push(c, c.edx);  // 00636BC1 push edx
    CallAt(c, R32(0x922688u), 0x00636BC8);  // 00636BC2 call [0x00922688]
    c.eax = R32(0x921F04u);  // 00636BC8 mov eax, [0x00921F04]
    c.esi = R32(c.eax + 0x8B8u);  // 00636BCD mov esi, [eax+0x8B8]
    Push(c, 0xCu);  // 00636BD3 push 0x0C
    CallAt(c, R32(0x922928u), 0x00636BDB);  // 00636BD5 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 00636BDB add esp, 0x0C
    if (c.eax != 0) {  // 00636BE0 jz 0x00636BF0
        W32(c.eax, 0x7F5BA0u);  // 00636BE2 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.edi);  // 00636BE8 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 00636BEB mov [eax+0x08], esi
        goto loc_00636BF2;  // 00636BEE jmp 0x00636BF2
    }
    c.eax = 0u;  // 00636BF0 xor eax, eax
loc_00636BF2:
    Push(c, 0x0u);  // 00636BF2 push 0x00
    Push(c, c.eax);  // 00636BF4 push eax
    Push(c, c.esi);  // 00636BF5 push esi
    Push(c, 0x0u);  // 00636BF6 push 0x00
    Push(c, 0x0u);  // 00636BF8 push 0x00
    Push(c, 0x0u);  // 00636BFA push 0x00
    CallAt(c, R32(0x92216Cu), 0x00636C02);  // 00636BFC call [0x0092216C]
    c.ecx = R32(0x921F04u);  // 00636C02 mov ecx, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 00636C08 add esp, 0x18
    W32(c.ecx + 0x938u, 0x5u);  // 00636C0B mov dword ptr [ecx+0x938], 0x05
    goto loc_00636C38;  // 00636C15 jmp 0x00636C38
loc_00636C17:
    c.edx = R32(0x921F04u);  // 00636C17 mov edx, [0x00921F04]
    W32(c.edx + 0x938u, 0x4u);  // 00636C1D mov dword ptr [edx+0x938], 0x04
    goto loc_00636C38;  // 00636C27 jmp 0x00636C38
loc_00636C29:
    c.eax = R32(0x921F04u);  // 00636C29 mov eax, [0x00921F04]
    W32(c.eax + 0x938u, 0x4u);  // 00636C2E mov dword ptr [eax+0x938], 0x04
loc_00636C38:
    c.edx = R32(0x921F04u);  // 00636C38 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x880u);  // 00636C3E mov eax, [edx+0x880]
    c.ecx = c.esp + 0x1Cu;  // 00636C44 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00636C48 push ecx
    Push(c, c.eax);  // 00636C49 push eax
    CallAt(c, R32(0x922688u), 0x00636C50);  // 00636C4A call [0x00922688]
    c.ecx = R32(0x921F04u);  // 00636C50 mov ecx, [0x00921F04]
    c.esi = R32(c.ecx + 0x880u);  // 00636C56 mov esi, [ecx+0x880]
    Push(c, 0xCu);  // 00636C5C push 0x0C
    CallAt(c, R32(0x922928u), 0x00636C64);  // 00636C5E call [0x00922928]
    c.esp = c.esp + 0xCu;  // 00636C64 add esp, 0x0C
    if (c.eax != 0) {  // 00636C69 jz 0x00636C79
        W32(c.eax, 0x7F5BA0u);  // 00636C6B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.edi);  // 00636C71 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 00636C74 mov [eax+0x08], esi
        goto loc_00636C7B;  // 00636C77 jmp 0x00636C7B
    }
    c.eax = 0u;  // 00636C79 xor eax, eax
loc_00636C7B:
    Push(c, 0x0u);  // 00636C7B push 0x00
    Push(c, c.eax);  // 00636C7D push eax
    Push(c, c.esi);  // 00636C7E push esi
    Push(c, 0x0u);  // 00636C7F push 0x00
    Push(c, 0x0u);  // 00636C81 push 0x00
    Push(c, 0x0u);  // 00636C83 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00636C8B);  // 00636C85 call [0x0092216C]
    c.eax = R32(0x921F04u);  // 00636C8B mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x854u);  // 00636C90 mov ecx, [eax+0x854]
    c.edx = c.esp + 0x38u;  // 00636C96 lea edx, [esp+0x38]
    Push(c, c.edx);  // 00636C9A push edx
    Push(c, c.ecx);  // 00636C9B push ecx
    CallAt(c, R32(0x922688u), 0x00636CA2);  // 00636C9C call [0x00922688]
    c.edx = R32(0x921F04u);  // 00636CA2 mov edx, [0x00921F04]
    c.esi = R32(c.edx + 0x854u);  // 00636CA8 mov esi, [edx+0x854]
    Push(c, 0xCu);  // 00636CAE push 0x0C
    CallAt(c, R32(0x922928u), 0x00636CB6);  // 00636CB0 call [0x00922928]
    c.esp = c.esp + 0x24u;  // 00636CB6 add esp, 0x24
    if (c.eax != 0) {  // 00636CBB jz 0x00636CCB
        W32(c.eax, 0x7F5BA0u);  // 00636CBD mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.edi);  // 00636CC3 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 00636CC6 mov [eax+0x08], esi
        goto loc_00636CCD;  // 00636CC9 jmp 0x00636CCD
    }
    c.eax = 0u;  // 00636CCB xor eax, eax
loc_00636CCD:
    Push(c, 0x0u);  // 00636CCD push 0x00
    Push(c, c.eax);  // 00636CCF push eax
    Push(c, c.esi);  // 00636CD0 push esi
    Push(c, 0x0u);  // 00636CD1 push 0x00
    Push(c, 0x0u);  // 00636CD3 push 0x00
    Push(c, 0x0u);  // 00636CD5 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00636CDD);  // 00636CD7 call [0x0092216C]
    c.ecx = R32(0x921F04u);  // 00636CDD mov ecx, [0x00921F04]
    c.edx = R32(c.ecx + 0x960u);  // 00636CE3 mov edx, [ecx+0x960]
    c.eax = c.esp + 0x3Cu;  // 00636CE9 lea eax, [esp+0x3C]
    Push(c, c.eax);  // 00636CED push eax
    Push(c, c.edx);  // 00636CEE push edx
    CallAt(c, R32(0x922688u), 0x00636CF5);  // 00636CEF call [0x00922688]
    c.eax = R32(0x921F04u);  // 00636CF5 mov eax, [0x00921F04]
    c.esi = R32(c.eax + 0x960u);  // 00636CFA mov esi, [eax+0x960]
    Push(c, 0xCu);  // 00636D00 push 0x0C
    CallAt(c, R32(0x922928u), 0x00636D08);  // 00636D02 call [0x00922928]
    c.esp = c.esp + 0x24u;  // 00636D08 add esp, 0x24
    if (c.eax != 0) {  // 00636D0D jz 0x00636D1D
        W32(c.eax, 0x7F5BA0u);  // 00636D0F mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.edi);  // 00636D15 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 00636D18 mov [eax+0x08], esi
        goto loc_00636D1F;  // 00636D1B jmp 0x00636D1F
    }
    c.eax = 0u;  // 00636D1D xor eax, eax
loc_00636D1F:
    Push(c, 0x0u);  // 00636D1F push 0x00
    Push(c, c.eax);  // 00636D21 push eax
    Push(c, c.esi);  // 00636D22 push esi
    Push(c, 0x0u);  // 00636D23 push 0x00
    Push(c, 0x0u);  // 00636D25 push 0x00
    Push(c, 0x0u);  // 00636D27 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00636D2F);  // 00636D29 call [0x0092216C]
    c.edx = R32(0x921F04u);  // 00636D2F mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x95Cu);  // 00636D35 mov eax, [edx+0x95C]
    c.ecx = c.esp + 0x40u;  // 00636D3B lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 00636D3F push ecx
    Push(c, c.eax);  // 00636D40 push eax
    CallAt(c, R32(0x922688u), 0x00636D47);  // 00636D41 call [0x00922688]
    c.ecx = R32(0x921F04u);  // 00636D47 mov ecx, [0x00921F04]
    c.esi = R32(c.ecx + 0x95Cu);  // 00636D4D mov esi, [ecx+0x95C]
    Push(c, 0xCu);  // 00636D53 push 0x0C
    CallAt(c, R32(0x922928u), 0x00636D5B);  // 00636D55 call [0x00922928]
    c.esp = c.esp + 0x24u;  // 00636D5B add esp, 0x24
    if (c.eax != 0) {  // 00636D60 jz 0x00636D70
        W32(c.eax, 0x7F5BA0u);  // 00636D62 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.edi);  // 00636D68 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 00636D6B mov [eax+0x08], esi
        goto loc_00636D72;  // 00636D6E jmp 0x00636D72
    }
    c.eax = 0u;  // 00636D70 xor eax, eax
loc_00636D72:
    Push(c, 0x0u);  // 00636D72 push 0x00
    Push(c, c.eax);  // 00636D74 push eax
    Push(c, c.esi);  // 00636D75 push esi
    Push(c, 0x0u);  // 00636D76 push 0x00
    Push(c, 0x0u);  // 00636D78 push 0x00
    Push(c, 0x0u);  // 00636D7A push 0x00
    CallAt(c, R32(0x92216Cu), 0x00636D82);  // 00636D7C call [0x0092216C]
    c.edx = R32(0x921F04u);  // 00636D82 mov edx, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 00636D88 add esp, 0x18
    W8(c.edx + 0x8F0u, uint8_t(0x0u));  // 00636D8B mov byte ptr [edx+0x8F0], 0x00
loc_00636D92:
    c.eax = R32(0x921F04u);  // 00636D92 mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x938u);  // 00636D97 mov ecx, [eax+0x938]
    if (int32_t(c.ecx) <= 0) {  // 00636D9F jnle 0x00636DAB
        SetLow8(c.ecx, uint32_t(R8(c.eax + 0x8F0u)));  // 00636DA1 mov cl, byte ptr [eax+0x8F0]
        if ((c.ecx & 0xFF) != 0) goto loc_00636DBA;  // 00636DA9 jnz 0x00636DBA
    }
    Push(c, 0x3E4CCCCDu);  // 00636DAB push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x00636DB5);  // 00636DB0 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00636DB5 add esp, 0x04
    goto loc_00636D92;  // 00636DB8 jmp 0x00636D92
loc_00636DBA:
    c.eax = R32(c.eax + 0x4u);  // 00636DBA mov eax, [eax+0x04]
    Push(c, c.ecx);  // 00636DBD push ecx
    c.ecx = c.esp;  // 00636DBE mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00636DC0 mov [esp+0x18], esp
    W32(c.ecx, c.eax);  // 00636DC4 mov [ecx], eax
    CallAt(c, 0x00632560, 0x00636DCB);  // 00636DC6 call 0x00632560
    c.ecx = R32(c.esp + 0x30u);  // 00636DCB mov ecx, [esp+0x30]
    c.esp = c.esp + 0x4u;  // 00636DCF add esp, 0x04
    c.edi = Pop(c);  // 00636DD2 pop edi
    c.esi = Pop(c);  // 00636DD3 pop esi
    c.ebp = Pop(c);  // 00636DD4 pop ebp
    W32(c.fs_base, c.ecx);  // 00636DD5 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00636DDC pop ebx
    c.esp = c.esp + 0x28u;  // 00636DDD add esp, 0x28
    return Ret(c);  // 00636DE0 ret
}

// BroLvl_piano_lupo_Event3Start_WaitFrames_63F7D0 (0063F7D0): the texts 8192, r_zfar, BG_Piano_Ext_1, event3_start, ev5_road_drones2, piano_lupo::event5_road_drones2, piano_lupo_zone04, PIA_E02L08_DEN_IDontSeeAn; calls ScriptString_FromText, BroScr_MusicStopThenPlay, ScriptString_Release, Scr_WaitFrames, Scr_WaitTill, Scr_HashName, Scr_WaitOnObject, BroLvl_piano_lupo_Ev3SkiptoVehicles, Scr_WaitExact, Scr_StartThread_ent_str_PROLOGUE; the script interface's 0x9222E4, 0x922928, 0x92216C, 0x9221A4, 0x9221C4, 0x922B20, 0x9221C0, 0x922494; an SEH frame
void BroLvl_piano_lupo_Event3Start_WaitFrames_63F7D0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0063F7D0 push 0xFFFFFFFF
    Push(c, 0x356FC3u);  // 0063F7D2 push 0x356FC3
    c.eax = R32(c.fs_base);  // 0063F7D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0063F7DD push eax
    W32(c.fs_base, c.esp);  // 0063F7DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 0063F7E5 sub esp, 0x18
    c.eax = R32(0x921F04u);  // 0063F7E8 mov eax, [0x00921F04]
    Push(c, c.ebx);  // 0063F7ED push ebx
    Push(c, c.ebp);  // 0063F7EE push ebp
    Push(c, c.esi);  // 0063F7EF push esi
    Push(c, c.edi);  // 0063F7F0 push edi
    Push(c, 0x83C354u);  // 0063F7F1 push 0x83C354
    c.ebx = 0x1u;  // 0063F7F6 mov ebx, 0x01
    Push(c, 0x83C34Cu);  // 0063F7FB push 0x83C34C
    W8(c.eax + 0x260u, uint8_t((c.ebx & 0xFF)));  // 0063F800 mov byte ptr [eax+0x260], bl
    CallAt(c, R32(0x9222E4u), 0x0063F80C);  // 0063F806 call [0x009222E4]
    c.esp = c.esp + 0x8u;  // 0063F80C add esp, 0x08
    Push(c, 0x80DDFCu);  // 0063F80F push 0x80DDFC
    c.ecx = c.esp + 0x14u;  // 0063F814 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0063F81D);  // 0063F818 call 0x0011EB50
    c.ecx = c.esp + 0x10u;  // 0063F81D lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0063F821 push ecx
    W32(c.esp + 0x34u, 0x0u);  // 0063F822 mov dword ptr [esp+0x34], 0x00
    CallAt(c, 0x00182650, 0x0063F82F);  // 0063F82A call 0x00182650
    c.edi = c.edi | 0xFFFFFFFFu;  // 0063F82F or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x4u;  // 0063F832 add esp, 0x04
    c.ecx = c.esp + 0x10u;  // 0063F835 lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, c.edi);  // 0063F839 mov [esp+0x30], edi
    CallAt(c, 0x0011D640, 0x0063F842);  // 0063F83D call 0x0011D640
    c.edx = R32(0x921F04u);  // 0063F842 mov edx, [0x00921F04]
    LoadSS(c, 0, R32(0x83EB20u));  // 0063F848 movss xmm0, dword ptr [0x0083EB20]
    W8(c.edx + 0x8F0u, uint8_t(0x0u));  // 0063F850 mov byte ptr [edx+0x8F0], 0x00
    c.eax = R32(0x921F04u);  // 0063F857 mov eax, [0x00921F04]
    W32(c.eax + 0x864u, 0x2u);  // 0063F85C mov dword ptr [eax+0x864], 0x02
    c.eax = R32(0x921F04u);  // 0063F866 mov eax, [0x00921F04]
    W32(c.eax + 0x83Cu, R32(c.eax + 0x83Cu) | 0x4u);  // 0063F86B or dword ptr [eax+0x83C], 0x04
    c.ecx = R32(0x921F04u);  // 0063F872 mov ecx, [0x00921F04]
    c.esi = R32(c.ecx + 0x4u);  // 0063F878 mov esi, [ecx+0x04]
    Push(c, 0x14u);  // 0063F87B push 0x14
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0063F87D movss [esp+0x14], xmm0
    CallAt(c, R32(0x922928u), 0x0063F889);  // 0063F883 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0063F889 add esp, 0x04
    if (c.eax != 0) {  // 0063F88E jz 0x0063F8AD
        c.edx = R32(c.esp + 0x10u);  // 0063F890 mov edx, [esp+0x10]
        W32(c.eax, 0x7F4BE4u);  // 0063F894 mov dword ptr [eax], 0x7F4BE4
        W32(c.eax + 0x4u, 0x148CE0u);  // 0063F89A mov dword ptr [eax+0x04], 0x148CE0
        W32(c.eax + 0x8u, c.esi);  // 0063F8A1 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edx);  // 0063F8A4 mov [eax+0x0C], edx
        W8(c.eax + 0x10u, uint8_t(0x0u));  // 0063F8A7 mov byte ptr [eax+0x10], 0x00
        goto loc_0063F8AF;  // 0063F8AB jmp 0x0063F8AF
    }
    c.eax = 0u;  // 0063F8AD xor eax, eax
loc_0063F8AF:
    Push(c, 0x0u);  // 0063F8AF push 0x00
    Push(c, c.eax);  // 0063F8B1 push eax
    Push(c, c.esi);  // 0063F8B2 push esi
    Push(c, 0x0u);  // 0063F8B3 push 0x00
    Push(c, 0x0u);  // 0063F8B5 push 0x00
    Push(c, 0x0u);  // 0063F8B7 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0063F8BF);  // 0063F8B9 call [0x0092216C]
    c.eax = R32(0x921F04u);  // 0063F8BF mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 0063F8C4 add esp, 0x18
    if (c.eax != 0) {  // 0063F8C9 jz 0x0063F8D0
        c.eax = c.eax + 0x4u;  // 0063F8CB add eax, 0x04
        goto loc_0063F8D2;  // 0063F8CE jmp 0x0063F8D2
    }
    c.eax = 0u;  // 0063F8D0 xor eax, eax
loc_0063F8D2:
    c.eax = R32(c.eax);  // 0063F8D2 mov eax, [eax]
    Push(c, 0x1955BF52u);  // 0063F8D4 push 0x1955BF52
    Push(c, c.eax);  // 0063F8D9 push eax
    CallAt(c, R32(0x9221A4u), 0x0063F8E0);  // 0063F8DA call [0x009221A4]
    Push(c, 0x0u);  // 0063F8E0 push 0x00
    CallAt(c, 0x0011E540, 0x0063F8E7);  // 0063F8E2 call 0x0011E540
    c.eax = R32(0x921F04u);  // 0063F8E7 mov eax, [0x00921F04]
    c.esp = c.esp + 0xCu;  // 0063F8EC add esp, 0x0C
    if (c.eax != 0) {  // 0063F8F1 jz 0x0063F8F8
        c.eax = c.eax + 0x4u;  // 0063F8F3 add eax, 0x04
        goto loc_0063F8FA;  // 0063F8F6 jmp 0x0063F8FA
    }
    c.eax = 0u;  // 0063F8F8 xor eax, eax
loc_0063F8FA:
    c.eax = R32(c.eax);  // 0063F8FA mov eax, [eax]
    Push(c, 0xD52CC6B7u);  // 0063F8FC push 0xD52CC6B7
    Push(c, c.eax);  // 0063F901 push eax
    CallAt(c, R32(0x9221A4u), 0x0063F908);  // 0063F902 call [0x009221A4]
    Push(c, 0x0u);  // 0063F908 push 0x00
    CallAt(c, 0x0011E540, 0x0063F90F);  // 0063F90A call 0x0011E540
    c.eax = R32(0x921F04u);  // 0063F90F mov eax, [0x00921F04]
    c.esp = c.esp + 0xCu;  // 0063F914 add esp, 0x0C
    if (c.eax != 0) {  // 0063F919 jz 0x0063F920
        c.eax = c.eax + 0x4u;  // 0063F91B add eax, 0x04
        goto loc_0063F922;  // 0063F91E jmp 0x0063F922
    }
    c.eax = 0u;  // 0063F920 xor eax, eax
loc_0063F922:
    c.eax = R32(c.eax);  // 0063F922 mov eax, [eax]
    Push(c, 0xD52CC6B7u);  // 0063F924 push 0xD52CC6B7
    Push(c, c.eax);  // 0063F929 push eax
    CallAt(c, R32(0x9221A4u), 0x0063F930);  // 0063F92A call [0x009221A4]
    Push(c, 0x0u);  // 0063F930 push 0x00
    CallAt(c, 0x0011E540, 0x0063F937);  // 0063F932 call 0x0011E540
    c.eax = R32(0x921F04u);  // 0063F937 mov eax, [0x00921F04]
    c.esp = c.esp + 0xCu;  // 0063F93C add esp, 0x0C
    if (c.eax != 0) {  // 0063F941 jz 0x0063F948
        c.eax = c.eax + 0x4u;  // 0063F943 add eax, 0x04
        goto loc_0063F94A;  // 0063F946 jmp 0x0063F94A
    }
    c.eax = 0u;  // 0063F948 xor eax, eax
loc_0063F94A:
    c.eax = R32(c.eax);  // 0063F94A mov eax, [eax]
    Push(c, 0xD52CC6B7u);  // 0063F94C push 0xD52CC6B7
    Push(c, c.eax);  // 0063F951 push eax
    CallAt(c, R32(0x9221A4u), 0x0063F958);  // 0063F952 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 0063F958 add esp, 0x08
    Push(c, 0x812068u);  // 0063F95B push 0x812068
    c.ecx = c.esp + 0x14u;  // 0063F960 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0063F969);  // 0063F964 call 0x0011EB50
    Push(c, 0x0u);  // 0063F969 push 0x00
    Push(c, 0x0u);  // 0063F96B push 0x00
    Push(c, 0x0u);  // 0063F96D push 0x00
    c.eax = c.esp + 0x1Cu;  // 0063F96F lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0063F973 push 0xD786B4C
    Push(c, c.eax);  // 0063F978 push eax
    W32(c.esp + 0x44u, c.ebx);  // 0063F979 mov [esp+0x44], ebx
    CallAt(c, R32(0x9221C4u), 0x0063F983);  // 0063F97D call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0063F983 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0063F986 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 0063F98A mov esi, eax
    W32(c.esp + 0x30u, c.edi);  // 0063F98C mov [esp+0x30], edi
    CallAt(c, 0x0011D640, 0x0063F995);  // 0063F990 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 0063F995 lea ecx, [esp+0x1C]
    Push(c, c.esi);  // 0063F999 push esi
    Push(c, c.ecx);  // 0063F99A push ecx
    CallAt(c, R32(0x922B20u), 0x0063F9A1);  // 0063F99B call [0x00922B20]
    c.edx = R32(0x921F04u);  // 0063F9A1 mov edx, [0x00921F04]
    c.edi = R32(c.eax);  // 0063F9A7 mov edi, [eax]
    c.ebp = R32(c.eax + 0x4u);  // 0063F9A9 mov ebp, [eax+0x04]
    c.ebx = R32(c.eax + 0x8u);  // 0063F9AC mov ebx, [eax+0x08]
    c.esi = R32(c.edx + 0x7F8u);  // 0063F9AF mov esi, [edx+0x7F8]
    Push(c, 0x18u);  // 0063F9B5 push 0x18
    CallAt(c, R32(0x922928u), 0x0063F9BD);  // 0063F9B7 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 0063F9BD add esp, 0x0C
    if (c.eax != 0) {  // 0063F9C2 jz 0x0063F9E1
        c.ecx = c.eax + 0xCu;  // 0063F9C4 lea ecx, [eax+0x0C]
        W32(c.eax, 0x7F49E0u);  // 0063F9C7 mov dword ptr [eax], 0x7F49E0
        W32(c.eax + 0x4u, 0x606710u);  // 0063F9CD mov dword ptr [eax+0x04], 0x606710
        W32(c.eax + 0x8u, c.esi);  // 0063F9D4 mov [eax+0x08], esi
        W32(c.ecx, c.edi);  // 0063F9D7 mov [ecx], edi
        W32(c.ecx + 0x4u, c.ebp);  // 0063F9D9 mov [ecx+0x04], ebp
        W32(c.ecx + 0x8u, c.ebx);  // 0063F9DC mov [ecx+0x08], ebx
        goto loc_0063F9E3;  // 0063F9DF jmp 0x0063F9E3
    }
    c.eax = 0u;  // 0063F9E1 xor eax, eax
loc_0063F9E3:
    Push(c, 0x0u);  // 0063F9E3 push 0x00
    Push(c, c.eax);  // 0063F9E5 push eax
    Push(c, c.esi);  // 0063F9E6 push esi
    Push(c, 0x0u);  // 0063F9E7 push 0x00
    Push(c, 0x0u);  // 0063F9E9 push 0x00
    Push(c, 0x0u);  // 0063F9EB push 0x00
    CallAt(c, R32(0x92216Cu), 0x0063F9F3);  // 0063F9ED call [0x0092216C]
    c.eax = R32(0x921F04u);  // 0063F9F3 mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 0063F9F8 add esp, 0x18
    if (c.eax != 0) {  // 0063F9FD jz 0x0063FA04
        c.ecx = c.eax + 0x4u;  // 0063F9FF lea ecx, [eax+0x04]
        goto loc_0063FA06;  // 0063FA02 jmp 0x0063FA06
    }
    c.ecx = 0u;  // 0063FA04 xor ecx, ecx
loc_0063FA06:
    c.edx = R32(c.ecx);  // 0063FA06 mov edx, [ecx]
    c.eax = 0x15A0EF0u;  // 0063FA08 mov eax, 0x15A0EF0
    Push(c, c.eax);  // 0063FA0D push eax
    Push(c, c.ecx);  // 0063FA0E push ecx
    c.eax = c.esp;  // 0063FA0F mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0063FA11 mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 0063FA15 mov [eax], edx
    CallAt(c, 0x0011E570, 0x0063FA1C);  // 0063FA17 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0063FA1C add esp, 0x08
    Push(c, 0x811160u);  // 0063FA1F push 0x811160
    c.ecx = c.esp + 0x14u;  // 0063FA24 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0063FA2D);  // 0063FA28 call 0x0011EB50
    Push(c, 0x0u);  // 0063FA2D push 0x00
    Push(c, 0x0u);  // 0063FA2F push 0x00
    Push(c, 0x0u);  // 0063FA31 push 0x00
    c.eax = c.esp + 0x1Cu;  // 0063FA33 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0063FA37 push 0xD786B4C
    Push(c, c.eax);  // 0063FA3C push eax
    W32(c.esp + 0x44u, 0x2u);  // 0063FA3D mov dword ptr [esp+0x44], 0x02
    CallAt(c, R32(0x9221C4u), 0x0063FA4B);  // 0063FA45 call [0x009221C4]
    c.ecx = c.esp + 0x2Cu;  // 0063FA4B lea ecx, [esp+0x2C]
    Push(c, 0x811140u);  // 0063FA4F push 0x811140
    Push(c, c.ecx);  // 0063FA54 push ecx
    c.esi = c.eax;  // 0063FA55 mov esi, eax
    CallAt(c, 0x0011D890, 0x0063FA5C);  // 0063FA57 call 0x0011D890
    c.eax = R32(c.eax);  // 0063FA5C mov eax, [eax]
    Push(c, c.eax);  // 0063FA5E push eax
    Push(c, 0xE2A210CFu);  // 0063FA5F push 0xE2A210CF
    Push(c, c.esi);  // 0063FA64 push esi
    CallAt(c, R32(0x9221C0u), 0x0063FA6B);  // 0063FA65 call [0x009221C0]
    c.esi = c.esi | 0xFFFFFFFFu;  // 0063FA6B or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x28u;  // 0063FA6E add esp, 0x28
    c.ecx = c.esp + 0x10u;  // 0063FA71 lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, c.esi);  // 0063FA75 mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x0063FA7E);  // 0063FA79 call 0x0011D640
    Push(c, 0x810128u);  // 0063FA7E push 0x810128
    c.ecx = c.esp + 0x14u;  // 0063FA83 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0063FA8C);  // 0063FA87 call 0x0011EB50
    c.edx = c.esp + 0x10u;  // 0063FA8C lea edx, [esp+0x10]
    Push(c, c.edx);  // 0063FA90 push edx
    W32(c.esp + 0x34u, 0x3u);  // 0063FA91 mov dword ptr [esp+0x34], 0x03
    CallAt(c, R32(0x922494u), 0x0063FA9F);  // 0063FA99 call [0x00922494]
    Push(c, c.eax);  // 0063FA9F push eax
    CallAt(c, 0x0011E780, 0x0063FAA5);  // 0063FAA0 call 0x0011E780
    c.esp = c.esp + 0x8u;  // 0063FAA5 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0063FAA8 lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, c.esi);  // 0063FAAC mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x0063FAB5);  // 0063FAB0 call 0x0011D640
    c.eax = R32(0x921F04u);  // 0063FAB5 mov eax, [0x00921F04]
    if (c.eax != 0) {  // 0063FABC jz 0x0063FAC3
        c.eax = c.eax + 0x4u;  // 0063FABE add eax, 0x04
        goto loc_0063FAC5;  // 0063FAC1 jmp 0x0063FAC5
    }
    c.eax = 0u;  // 0063FAC3 xor eax, eax
loc_0063FAC5:
    c.esi = R32(c.eax);  // 0063FAC5 mov esi, [eax]
    Push(c, 0xCu);  // 0063FAC7 push 0x0C
    CallAt(c, R32(0x922928u), 0x0063FACF);  // 0063FAC9 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0063FACF add esp, 0x04
    if (c.eax != 0) {  // 0063FAD4 jz 0x0063FAE8
        W32(c.eax, 0x7F5BA0u);  // 0063FAD6 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6370E0u);  // 0063FADC mov dword ptr [eax+0x04], 0x6370E0
        W32(c.eax + 0x8u, c.esi);  // 0063FAE3 mov [eax+0x08], esi
        goto loc_0063FAEA;  // 0063FAE6 jmp 0x0063FAEA
    }
    c.eax = 0u;  // 0063FAE8 xor eax, eax
loc_0063FAEA:
    Push(c, 0x0u);  // 0063FAEA push 0x00
    Push(c, c.eax);  // 0063FAEC push eax
    Push(c, c.esi);  // 0063FAED push esi
    Push(c, 0x0u);  // 0063FAEE push 0x00
    Push(c, 0x0u);  // 0063FAF0 push 0x00
    Push(c, 0x0u);  // 0063FAF2 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0063FAFA);  // 0063FAF4 call [0x0092216C]
    c.eax = R32(0x921F04u);  // 0063FAFA mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 0063FAFF add esp, 0x18
    if (c.eax != 0) {  // 0063FB04 jz 0x0063FB0B
        c.ecx = c.eax + 0x4u;  // 0063FB06 lea ecx, [eax+0x04]
        goto loc_0063FB0D;  // 0063FB09 jmp 0x0063FB0D
    }
    c.ecx = 0u;  // 0063FB0B xor ecx, ecx
loc_0063FB0D:
    Push(c, c.ecx);  // 0063FB0D push ecx
    c.ecx = R32(c.ecx);  // 0063FB0E mov ecx, [ecx]
    c.eax = c.esp;  // 0063FB10 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0063FB12 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 0063FB16 mov [eax], ecx
    CallAt(c, 0x0063B710, 0x0063FB1D);  // 0063FB18 call 0x0063B710
    c.eax = R32(0x921F04u);  // 0063FB1D mov eax, [0x00921F04]
    c.esp = c.esp + 0x4u;  // 0063FB22 add esp, 0x04
    if (c.eax != 0) {  // 0063FB27 jz 0x0063FB2E
        c.eax = c.eax + 0x4u;  // 0063FB29 add eax, 0x04
        goto loc_0063FB30;  // 0063FB2C jmp 0x0063FB30
    }
    c.eax = 0u;  // 0063FB2E xor eax, eax
loc_0063FB30:
    c.esi = R32(c.eax);  // 0063FB30 mov esi, [eax]
    Push(c, 0xCu);  // 0063FB32 push 0x0C
    CallAt(c, R32(0x922928u), 0x0063FB3A);  // 0063FB34 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0063FB3A add esp, 0x04
    if (c.eax != 0) {  // 0063FB3F jz 0x0063FB53
        W32(c.eax, 0x7F5BA0u);  // 0063FB41 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x61C6A0u);  // 0063FB47 mov dword ptr [eax+0x04], 0x61C6A0
        W32(c.eax + 0x8u, c.esi);  // 0063FB4E mov [eax+0x08], esi
        goto loc_0063FB55;  // 0063FB51 jmp 0x0063FB55
    }
    c.eax = 0u;  // 0063FB53 xor eax, eax
loc_0063FB55:
    Push(c, 0x0u);  // 0063FB55 push 0x00
    Push(c, c.eax);  // 0063FB57 push eax
    Push(c, c.esi);  // 0063FB58 push esi
    Push(c, 0x0u);  // 0063FB59 push 0x00
    Push(c, 0x0u);  // 0063FB5B push 0x00
    Push(c, 0x0u);  // 0063FB5D push 0x00
    CallAt(c, R32(0x92216Cu), 0x0063FB65);  // 0063FB5F call [0x0092216C]
    c.eax = R32(0x921F04u);  // 0063FB65 mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 0063FB6A add esp, 0x18
    if (c.eax != 0) {  // 0063FB6F jz 0x0063FB76
        c.eax = c.eax + 0x4u;  // 0063FB71 add eax, 0x04
        goto loc_0063FB78;  // 0063FB74 jmp 0x0063FB78
    }
    c.eax = 0u;  // 0063FB76 xor eax, eax
loc_0063FB78:
    c.esi = R32(c.eax);  // 0063FB78 mov esi, [eax]
    Push(c, 0xCu);  // 0063FB7A push 0x0C
    CallAt(c, R32(0x922928u), 0x0063FB82);  // 0063FB7C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0063FB82 add esp, 0x04
    if (c.eax != 0) {  // 0063FB87 jz 0x0063FB9B
        W32(c.eax, 0x7F5BA0u);  // 0063FB89 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x61CC10u);  // 0063FB8F mov dword ptr [eax+0x04], 0x61CC10
        W32(c.eax + 0x8u, c.esi);  // 0063FB96 mov [eax+0x08], esi
        goto loc_0063FB9D;  // 0063FB99 jmp 0x0063FB9D
    }
    c.eax = 0u;  // 0063FB9B xor eax, eax
loc_0063FB9D:
    Push(c, 0x0u);  // 0063FB9D push 0x00
    Push(c, c.eax);  // 0063FB9F push eax
    Push(c, c.esi);  // 0063FBA0 push esi
    Push(c, 0x0u);  // 0063FBA1 push 0x00
    Push(c, 0x0u);  // 0063FBA3 push 0x00
    Push(c, 0x0u);  // 0063FBA5 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0063FBAD);  // 0063FBA7 call [0x0092216C]
    c.eax = R32(0x921F04u);  // 0063FBAD mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 0063FBB2 add esp, 0x18
    if (c.eax != 0) {  // 0063FBB7 jz 0x0063FBBE
        c.eax = c.eax + 0x4u;  // 0063FBB9 add eax, 0x04
        goto loc_0063FBC0;  // 0063FBBC jmp 0x0063FBC0
    }
    c.eax = 0u;  // 0063FBBE xor eax, eax
loc_0063FBC0:
    c.esi = R32(c.eax);  // 0063FBC0 mov esi, [eax]
    Push(c, 0xCu);  // 0063FBC2 push 0x0C
    CallAt(c, R32(0x922928u), 0x0063FBCA);  // 0063FBC4 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0063FBCA add esp, 0x04
    if (c.eax != 0) {  // 0063FBCF jz 0x0063FBE3
        W32(c.eax, 0x7F5BA0u);  // 0063FBD1 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6289B0u);  // 0063FBD7 mov dword ptr [eax+0x04], 0x6289B0
        W32(c.eax + 0x8u, c.esi);  // 0063FBDE mov [eax+0x08], esi
        goto loc_0063FBE5;  // 0063FBE1 jmp 0x0063FBE5
    }
    c.eax = 0u;  // 0063FBE3 xor eax, eax
loc_0063FBE5:
    Push(c, 0x0u);  // 0063FBE5 push 0x00
    Push(c, c.eax);  // 0063FBE7 push eax
    Push(c, c.esi);  // 0063FBE8 push esi
    Push(c, 0x0u);  // 0063FBE9 push 0x00
    Push(c, 0x0u);  // 0063FBEB push 0x00
    Push(c, 0x0u);  // 0063FBED push 0x00
    CallAt(c, R32(0x92216Cu), 0x0063FBF5);  // 0063FBEF call [0x0092216C]
    c.eax = R32(0x922EC0u);  // 0063FBF5 mov eax, [0x00922EC0]
    c.edx = R32(0x921F04u);  // 0063FBFA mov edx, [0x00921F04]
    LoadSS(c, 0, R32(0x922EACu));  // 0063FC00 movss xmm0, dword ptr [0x00922EAC]
    c.esi = R32(c.edx + 0x8B8u);  // 0063FC08 mov esi, [edx+0x8B8]
    Push(c, 0x1Cu);  // 0063FC0E push 0x1C
    c.edi = c.eax;  // 0063FC10 mov edi, eax
    c.ebx = c.eax;  // 0063FC12 mov ebx, eax
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0063FC14 movss [esp+0x2C], xmm0
    c.ebp = c.eax;  // 0063FC1A mov ebp, eax
    CallAt(c, R32(0x922928u), 0x0063FC22);  // 0063FC1C call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 0063FC22 add esp, 0x1C
    if (c.eax != 0) {  // 0063FC27 jz 0x0063FC4B
        c.ecx = R32(c.esp + 0x10u);  // 0063FC29 mov ecx, [esp+0x10]
        W32(c.eax, 0x7F49F8u);  // 0063FC2D mov dword ptr [eax], 0x7F49F8
        W32(c.eax + 0x4u, 0x19BBF0u);  // 0063FC33 mov dword ptr [eax+0x04], 0x19BBF0
        W32(c.eax + 0x8u, c.esi);  // 0063FC3A mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ebp);  // 0063FC3D mov [eax+0x0C], ebp
        W32(c.eax + 0x10u, c.ecx);  // 0063FC40 mov [eax+0x10], ecx
        W32(c.eax + 0x14u, c.ebx);  // 0063FC43 mov [eax+0x14], ebx
        W32(c.eax + 0x18u, c.edi);  // 0063FC46 mov [eax+0x18], edi
        goto loc_0063FC4D;  // 0063FC49 jmp 0x0063FC4D
    }
    c.eax = 0u;  // 0063FC4B xor eax, eax
loc_0063FC4D:
    Push(c, 0x0u);  // 0063FC4D push 0x00
    Push(c, c.eax);  // 0063FC4F push eax
    Push(c, c.esi);  // 0063FC50 push esi
    Push(c, 0x0u);  // 0063FC51 push 0x00
    Push(c, 0x0u);  // 0063FC53 push 0x00
    Push(c, 0x0u);  // 0063FC55 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0063FC5D);  // 0063FC57 call [0x0092216C]
    c.edx = R32(0x921F04u);  // 0063FC5D mov edx, [0x00921F04]
    Push(c, 0x40000000u);  // 0063FC63 push 0x40000000
    W8(c.edx + 0x260u, uint8_t(0x0u));  // 0063FC68 mov byte ptr [edx+0x260], 0x00
    CallAt(c, 0x0011E4B0, 0x0063FC74);  // 0063FC6F call 0x0011E4B0
    c.esp = c.esp + 0x1Cu;  // 0063FC74 add esp, 0x1C
    Push(c, 0x81185Cu);  // 0063FC77 push 0x81185C
    c.ecx = c.esp + 0x18u;  // 0063FC7C lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0063FC85);  // 0063FC80 call 0x0011EB50
    Push(c, c.eax);  // 0063FC85 push eax
    Push(c, c.ecx);  // 0063FC86 push ecx
    c.ecx = R32(0x921F04u);  // 0063FC87 mov ecx, [0x00921F04]
    c.edx = R32(c.ecx + 0x960u);  // 0063FC8D mov edx, [ecx+0x960]
    c.eax = c.esp;  // 0063FC93 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0063FC95 mov [esp+0x20], esp
    Push(c, 0x606840u);  // 0063FC99 push 0x606840
    Push(c, 0x0u);  // 0063FC9E push 0x00
    Push(c, 0x0u);  // 0063FCA0 push 0x00
    Push(c, 0x0u);  // 0063FCA2 push 0x00
    Push(c, 0x0u);  // 0063FCA4 push 0x00
    W32(c.esp + 0x4Cu, 0x4u);  // 0063FCA6 mov dword ptr [esp+0x4C], 0x04
    W32(c.eax, c.edx);  // 0063FCAE mov [eax], edx
    CallAt(c, 0x0045A7C0, 0x0063FCB5);  // 0063FCB0 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 0063FCB5 add esp, 0x1C
    c.ecx = c.esp + 0x14u;  // 0063FCB8 lea ecx, [esp+0x14]
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 0063FCBC mov dword ptr [esp+0x30], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0063FCC9);  // 0063FCC4 call 0x0011D640
    c.ecx = R32(c.esp + 0x28u);  // 0063FCC9 mov ecx, [esp+0x28]
    c.edi = Pop(c);  // 0063FCCD pop edi
    c.esi = Pop(c);  // 0063FCCE pop esi
    c.ebp = Pop(c);  // 0063FCCF pop ebp
    W32(c.fs_base, c.ecx);  // 0063FCD0 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0063FCD7 pop ebx
    c.esp = c.esp + 0x24u;  // 0063FCD8 add esp, 0x24
    return Ret(c);  // 0063FCDB ret
}

// BroLvl_piano_lupo__event4_scene_anim_goals_WaitLoop_648A00 (00648A00): the texts ev4_scene_anim_goalsetter, piano_lupo::event4_scene_anim_goals, targetname, ev4_sceneanim_node1, ev4_sceneanim_node2, ev4_sceneanim_node3, ev4_sceneanim_node4; calls ScriptString_FromText, Scr_HashName, ScriptString_Release, Scr_Wait; the script interface's 0x9221C4, 0x9221C0, 0x9221CC, 0x922928, 0x92216C, 0x922688; a loop; an SEH frame
void BroLvl_piano_lupo__event4_scene_anim_goals_WaitLoop_648A00(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00648A00 push 0xFFFFFFFF
    Push(c, 0x357653u);  // 00648A02 push 0x357653
    c.eax = R32(c.fs_base);  // 00648A07 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00648A0D push eax
    W32(c.fs_base, c.esp);  // 00648A0E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 00648A15 sub esp, 0x18
    Push(c, c.ebx);  // 00648A18 push ebx
    Push(c, c.ebp);  // 00648A19 push ebp
    Push(c, c.esi);  // 00648A1A push esi
    Push(c, c.edi);  // 00648A1B push edi
    Push(c, 0x81290Cu);  // 00648A1C push 0x81290C
    c.ecx = c.esp + 0x14u;  // 00648A21 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00648A2A);  // 00648A25 call 0x0011EB50
    c.edi = 0u;  // 00648A2A xor edi, edi
    Push(c, c.edi);  // 00648A2C push edi
    Push(c, c.edi);  // 00648A2D push edi
    Push(c, c.edi);  // 00648A2E push edi
    c.eax = c.esp + 0x1Cu;  // 00648A2F lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00648A33 push 0xD786B4C
    Push(c, c.eax);  // 00648A38 push eax
    W32(c.esp + 0x44u, c.edi);  // 00648A39 mov [esp+0x44], edi
    CallAt(c, R32(0x9221C4u), 0x00648A43);  // 00648A3D call [0x009221C4]
    c.ecx = c.esp + 0x28u;  // 00648A43 lea ecx, [esp+0x28]
    Push(c, 0x8128E8u);  // 00648A47 push 0x8128E8
    Push(c, c.ecx);  // 00648A4C push ecx
    c.esi = c.eax;  // 00648A4D mov esi, eax
    CallAt(c, 0x0011D890, 0x00648A54);  // 00648A4F call 0x0011D890
    c.eax = R32(c.eax);  // 00648A54 mov eax, [eax]
    Push(c, c.eax);  // 00648A56 push eax
    Push(c, 0xE2A210CFu);  // 00648A57 push 0xE2A210CF
    Push(c, c.esi);  // 00648A5C push esi
    CallAt(c, R32(0x9221C0u), 0x00648A63);  // 00648A5D call [0x009221C0]
    c.esi = c.esi | 0xFFFFFFFFu;  // 00648A63 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x28u;  // 00648A66 add esp, 0x28
    c.ecx = c.esp + 0x10u;  // 00648A69 lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, c.esi);  // 00648A6D mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x00648A76);  // 00648A71 call 0x0011D640
    Push(c, 0x82DDA8u);  // 00648A76 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 00648A7B lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00648A84);  // 00648A7F call 0x0011EB50
    c.ebx = 0x1u;  // 00648A84 mov ebx, 0x01
    Push(c, 0x80E7CCu);  // 00648A89 push 0x80E7CC
    c.ecx = c.esp + 0x14u;  // 00648A8E lea ecx, [esp+0x14]
    W32(c.esp + 0x34u, c.ebx);  // 00648A92 mov [esp+0x34], ebx
    CallAt(c, 0x0011EB50, 0x00648A9B);  // 00648A96 call 0x0011EB50
    Push(c, c.edi);  // 00648A9B push edi
    Push(c, c.edi);  // 00648A9C push edi
    c.edx = c.esp + 0x1Cu;  // 00648A9D lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00648AA1 push edx
    c.eax = c.esp + 0x1Cu;  // 00648AA2 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00648AA6 push eax
    W8(c.esp + 0x40u, uint8_t(0x2u));  // 00648AA7 mov byte ptr [esp+0x40], 0x02
    CallAt(c, R32(0x9221CCu), 0x00648AB2);  // 00648AAC call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00648AB2 add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x18u, c.eax);  // 00648AB7 mov [esp+0x18], eax
    if (ua == ub) {  // 00648ABB jnz 0x00648AC1
        W32(c.esp + 0x18u, c.edi);  // 00648ABD mov [esp+0x18], edi
    }
    c.ecx = c.esp + 0x10u;  // 00648AC1 lea ecx, [esp+0x10]
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 00648AC5 mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x00648ACE);  // 00648AC9 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00648ACE lea ecx, [esp+0x14]
    W32(c.esp + 0x30u, c.esi);  // 00648AD2 mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x00648ADB);  // 00648AD6 call 0x0011D640
    Push(c, 0x82DDA8u);  // 00648ADB push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 00648AE0 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00648AE9);  // 00648AE4 call 0x0011EB50
    c.ebx = 0x3u;  // 00648AE9 mov ebx, 0x03
    Push(c, 0x80E7B8u);  // 00648AEE push 0x80E7B8
    c.ecx = c.esp + 0x18u;  // 00648AF3 lea ecx, [esp+0x18]
    W32(c.esp + 0x34u, c.ebx);  // 00648AF7 mov [esp+0x34], ebx
    CallAt(c, 0x0011EB50, 0x00648B00);  // 00648AFB call 0x0011EB50
    Push(c, c.edi);  // 00648B00 push edi
    Push(c, c.edi);  // 00648B01 push edi
    c.ecx = c.esp + 0x18u;  // 00648B02 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00648B06 push ecx
    c.edx = c.esp + 0x20u;  // 00648B07 lea edx, [esp+0x20]
    Push(c, c.edx);  // 00648B0B push edx
    W8(c.esp + 0x40u, uint8_t(0x4u));  // 00648B0C mov byte ptr [esp+0x40], 0x04
    CallAt(c, R32(0x9221CCu), 0x00648B17);  // 00648B11 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00648B17 add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x1Cu, c.eax);  // 00648B1C mov [esp+0x1C], eax
    if (ua == ub) {  // 00648B20 jnz 0x00648B26
        W32(c.esp + 0x1Cu, c.edi);  // 00648B22 mov [esp+0x1C], edi
    }
    c.ecx = c.esp + 0x14u;  // 00648B26 lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 00648B2A mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x00648B33);  // 00648B2E call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00648B33 lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, c.esi);  // 00648B37 mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x00648B40);  // 00648B3B call 0x0011D640
    Push(c, 0x82DDA8u);  // 00648B40 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 00648B45 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00648B4E);  // 00648B49 call 0x0011EB50
    c.ebx = 0x5u;  // 00648B4E mov ebx, 0x05
    Push(c, 0x80E7A4u);  // 00648B53 push 0x80E7A4
    c.ecx = c.esp + 0x18u;  // 00648B58 lea ecx, [esp+0x18]
    W32(c.esp + 0x34u, c.ebx);  // 00648B5C mov [esp+0x34], ebx
    CallAt(c, 0x0011EB50, 0x00648B65);  // 00648B60 call 0x0011EB50
    Push(c, c.edi);  // 00648B65 push edi
    Push(c, c.edi);  // 00648B66 push edi
    c.eax = c.esp + 0x18u;  // 00648B67 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00648B6B push eax
    c.ecx = c.esp + 0x20u;  // 00648B6C lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00648B70 push ecx
    W8(c.esp + 0x40u, uint8_t(0x6u));  // 00648B71 mov byte ptr [esp+0x40], 0x06
    CallAt(c, R32(0x9221CCu), 0x00648B7C);  // 00648B76 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00648B7C add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x20u, c.eax);  // 00648B81 mov [esp+0x20], eax
    if (ua == ub) {  // 00648B85 jnz 0x00648B8B
        W32(c.esp + 0x20u, c.edi);  // 00648B87 mov [esp+0x20], edi
    }
    c.ecx = c.esp + 0x14u;  // 00648B8B lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 00648B8F mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x00648B98);  // 00648B93 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00648B98 lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, c.esi);  // 00648B9C mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x00648BA5);  // 00648BA0 call 0x0011D640
    Push(c, 0x82DDA8u);  // 00648BA5 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 00648BAA lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00648BB3);  // 00648BAE call 0x0011EB50
    c.ebx = 0x7u;  // 00648BB3 mov ebx, 0x07
    Push(c, 0x80E790u);  // 00648BB8 push 0x80E790
    c.ecx = c.esp + 0x18u;  // 00648BBD lea ecx, [esp+0x18]
    W32(c.esp + 0x34u, c.ebx);  // 00648BC1 mov [esp+0x34], ebx
    CallAt(c, 0x0011EB50, 0x00648BCA);  // 00648BC5 call 0x0011EB50
    Push(c, c.edi);  // 00648BCA push edi
    Push(c, c.edi);  // 00648BCB push edi
    c.edx = c.esp + 0x18u;  // 00648BCC lea edx, [esp+0x18]
    Push(c, c.edx);  // 00648BD0 push edx
    c.eax = c.esp + 0x20u;  // 00648BD1 lea eax, [esp+0x20]
    Push(c, c.eax);  // 00648BD5 push eax
    W8(c.esp + 0x40u, uint8_t(0x8u));  // 00648BD6 mov byte ptr [esp+0x40], 0x08
    CallAt(c, R32(0x9221CCu), 0x00648BE1);  // 00648BDB call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00648BE1 add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x24u, c.eax);  // 00648BE6 mov [esp+0x24], eax
    if (ua == ub) {  // 00648BEA jnz 0x00648BF0
        W32(c.esp + 0x24u, c.edi);  // 00648BEC mov [esp+0x24], edi
    }
    c.ecx = c.esp + 0x14u;  // 00648BF0 lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 00648BF4 mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x00648BFD);  // 00648BF8 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00648BFD lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, c.esi);  // 00648C01 mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x00648C0A);  // 00648C05 call 0x0011D640
    c.ecx = R32(0x921F04u);  // 00648C0A mov ecx, [0x00921F04]
    c.esi = R32(c.ecx + 0x8B8u);  // 00648C10 mov esi, [ecx+0x8B8]
    Push(c, 0x14u);  // 00648C16 push 0x14
    CallAt(c, R32(0x922928u), 0x00648C1E);  // 00648C18 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00648C1E add esp, 0x04
    ua = c.eax; ub = c.edi;
    c.ebp = 0x60C130u;  // 00648C23 mov ebp, 0x60C130
    c.ebx = 0x387E0273u;  // 00648C28 mov ebx, 0x387E0273
    c.edi = 0x8u;  // 00648C2D mov edi, 0x08
    if (ua != ub) {  // 00648C32 jz 0x00648C48
        W32(c.eax, 0x7F4B90u);  // 00648C34 mov dword ptr [eax], 0x7F4B90
        W32(c.eax + 0x4u, c.ebp);  // 00648C3A mov [eax+0x04], ebp
        W32(c.eax + 0x8u, c.esi);  // 00648C3D mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ebx);  // 00648C40 mov [eax+0x0C], ebx
        W32(c.eax + 0x10u, c.edi);  // 00648C43 mov [eax+0x10], edi
        goto loc_00648C4A;  // 00648C46 jmp 0x00648C4A
    }
    c.eax = 0u;  // 00648C48 xor eax, eax
loc_00648C4A:
    Push(c, 0x0u);  // 00648C4A push 0x00
    Push(c, c.eax);  // 00648C4C push eax
    Push(c, c.esi);  // 00648C4D push esi
    Push(c, 0x0u);  // 00648C4E push 0x00
    Push(c, 0x0u);  // 00648C50 push 0x00
    Push(c, 0x0u);  // 00648C52 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00648C5A);  // 00648C54 call [0x0092216C]
    c.edx = R32(0x921F04u);  // 00648C5A mov edx, [0x00921F04]
    c.esi = R32(c.edx + 0x880u);  // 00648C60 mov esi, [edx+0x880]
    Push(c, 0x14u);  // 00648C66 push 0x14
    CallAt(c, R32(0x922928u), 0x00648C6E);  // 00648C68 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 00648C6E add esp, 0x1C
    if (c.eax != 0) {  // 00648C73 jz 0x00648C89
        W32(c.eax, 0x7F4B90u);  // 00648C75 mov dword ptr [eax], 0x7F4B90
        W32(c.eax + 0x4u, c.ebp);  // 00648C7B mov [eax+0x04], ebp
        W32(c.eax + 0x8u, c.esi);  // 00648C7E mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ebx);  // 00648C81 mov [eax+0x0C], ebx
        W32(c.eax + 0x10u, c.edi);  // 00648C84 mov [eax+0x10], edi
        goto loc_00648C8B;  // 00648C87 jmp 0x00648C8B
    }
    c.eax = 0u;  // 00648C89 xor eax, eax
loc_00648C8B:
    Push(c, 0x0u);  // 00648C8B push 0x00
    Push(c, c.eax);  // 00648C8D push eax
    Push(c, c.esi);  // 00648C8E push esi
    Push(c, 0x0u);  // 00648C8F push 0x00
    Push(c, 0x0u);  // 00648C91 push 0x00
    Push(c, 0x0u);  // 00648C93 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00648C9B);  // 00648C95 call [0x0092216C]
    c.eax = R32(0x921F04u);  // 00648C9B mov eax, [0x00921F04]
    c.esi = R32(c.eax + 0x854u);  // 00648CA0 mov esi, [eax+0x854]
    Push(c, 0x14u);  // 00648CA6 push 0x14
    CallAt(c, R32(0x922928u), 0x00648CAE);  // 00648CA8 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 00648CAE add esp, 0x1C
    if (c.eax != 0) {  // 00648CB3 jz 0x00648CC9
        W32(c.eax, 0x7F4B90u);  // 00648CB5 mov dword ptr [eax], 0x7F4B90
        W32(c.eax + 0x4u, c.ebp);  // 00648CBB mov [eax+0x04], ebp
        W32(c.eax + 0x8u, c.esi);  // 00648CBE mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ebx);  // 00648CC1 mov [eax+0x0C], ebx
        W32(c.eax + 0x10u, c.edi);  // 00648CC4 mov [eax+0x10], edi
        goto loc_00648CCB;  // 00648CC7 jmp 0x00648CCB
    }
    c.eax = 0u;  // 00648CC9 xor eax, eax
loc_00648CCB:
    Push(c, 0x0u);  // 00648CCB push 0x00
    Push(c, c.eax);  // 00648CCD push eax
    Push(c, c.esi);  // 00648CCE push esi
    Push(c, 0x0u);  // 00648CCF push 0x00
    Push(c, 0x0u);  // 00648CD1 push 0x00
    Push(c, 0x0u);  // 00648CD3 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00648CDB);  // 00648CD5 call [0x0092216C]
    c.ecx = R32(0x921F04u);  // 00648CDB mov ecx, [0x00921F04]
    c.esi = R32(c.ecx + 0x960u);  // 00648CE1 mov esi, [ecx+0x960]
    Push(c, 0x14u);  // 00648CE7 push 0x14
    CallAt(c, R32(0x922928u), 0x00648CEF);  // 00648CE9 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 00648CEF add esp, 0x1C
    if (c.eax != 0) {  // 00648CF4 jz 0x00648D0A
        W32(c.eax, 0x7F4B90u);  // 00648CF6 mov dword ptr [eax], 0x7F4B90
        W32(c.eax + 0x4u, c.ebp);  // 00648CFC mov [eax+0x04], ebp
        W32(c.eax + 0x8u, c.esi);  // 00648CFF mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ebx);  // 00648D02 mov [eax+0x0C], ebx
        W32(c.eax + 0x10u, c.edi);  // 00648D05 mov [eax+0x10], edi
        goto loc_00648D0C;  // 00648D08 jmp 0x00648D0C
    }
    c.eax = 0u;  // 00648D0A xor eax, eax
loc_00648D0C:
    Push(c, 0x0u);  // 00648D0C push 0x00
    Push(c, c.eax);  // 00648D0E push eax
    Push(c, c.esi);  // 00648D0F push esi
    Push(c, 0x0u);  // 00648D10 push 0x00
    Push(c, 0x0u);  // 00648D12 push 0x00
    Push(c, 0x0u);  // 00648D14 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00648D1C);  // 00648D16 call [0x0092216C]
    c.edx = R32(0x921F04u);  // 00648D1C mov edx, [0x00921F04]
    W32(c.edx + 0x938u, 0x4u);  // 00648D22 mov dword ptr [edx+0x938], 0x04
    c.ecx = R32(0x921F04u);  // 00648D2C mov ecx, [0x00921F04]
    c.edx = R32(c.ecx + 0x8B8u);  // 00648D32 mov edx, [ecx+0x8B8]
    c.eax = c.esp + 0x30u;  // 00648D38 lea eax, [esp+0x30]
    Push(c, c.eax);  // 00648D3C push eax
    Push(c, c.edx);  // 00648D3D push edx
    CallAt(c, R32(0x922688u), 0x00648D44);  // 00648D3E call [0x00922688]
    c.eax = R32(0x921F04u);  // 00648D44 mov eax, [0x00921F04]
    c.esi = R32(c.eax + 0x8B8u);  // 00648D49 mov esi, [eax+0x8B8]
    Push(c, 0xCu);  // 00648D4F push 0x0C
    CallAt(c, R32(0x922928u), 0x00648D57);  // 00648D51 call [0x00922928]
    c.esp = c.esp + 0x24u;  // 00648D57 add esp, 0x24
    ua = c.eax;
    c.edi = 0x60C870u;  // 00648D5C mov edi, 0x60C870
    if (ua != 0) {  // 00648D61 jz 0x00648D71
        W32(c.eax, 0x7F5BA0u);  // 00648D63 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.edi);  // 00648D69 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 00648D6C mov [eax+0x08], esi
        goto loc_00648D73;  // 00648D6F jmp 0x00648D73
    }
    c.eax = 0u;  // 00648D71 xor eax, eax
loc_00648D73:
    Push(c, 0x0u);  // 00648D73 push 0x00
    Push(c, c.eax);  // 00648D75 push eax
    Push(c, c.esi);  // 00648D76 push esi
    Push(c, 0x0u);  // 00648D77 push 0x00
    Push(c, 0x0u);  // 00648D79 push 0x00
    Push(c, 0x0u);  // 00648D7B push 0x00
    CallAt(c, R32(0x92216Cu), 0x00648D83);  // 00648D7D call [0x0092216C]
    c.edx = R32(0x921F04u);  // 00648D83 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x880u);  // 00648D89 mov eax, [edx+0x880]
    c.ecx = c.esp + 0x34u;  // 00648D8F lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 00648D93 push ecx
    Push(c, c.eax);  // 00648D94 push eax
    CallAt(c, R32(0x922688u), 0x00648D9B);  // 00648D95 call [0x00922688]
    c.ecx = R32(0x921F04u);  // 00648D9B mov ecx, [0x00921F04]
    c.esi = R32(c.ecx + 0x880u);  // 00648DA1 mov esi, [ecx+0x880]
    Push(c, 0xCu);  // 00648DA7 push 0x0C
    CallAt(c, R32(0x922928u), 0x00648DAF);  // 00648DA9 call [0x00922928]
    c.esp = c.esp + 0x24u;  // 00648DAF add esp, 0x24
    if (c.eax != 0) {  // 00648DB4 jz 0x00648DC4
        W32(c.eax, 0x7F5BA0u);  // 00648DB6 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.edi);  // 00648DBC mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 00648DBF mov [eax+0x08], esi
        goto loc_00648DC6;  // 00648DC2 jmp 0x00648DC6
    }
    c.eax = 0u;  // 00648DC4 xor eax, eax
loc_00648DC6:
    Push(c, 0x0u);  // 00648DC6 push 0x00
    Push(c, c.eax);  // 00648DC8 push eax
    Push(c, c.esi);  // 00648DC9 push esi
    Push(c, 0x0u);  // 00648DCA push 0x00
    Push(c, 0x0u);  // 00648DCC push 0x00
    Push(c, 0x0u);  // 00648DCE push 0x00
    CallAt(c, R32(0x92216Cu), 0x00648DD6);  // 00648DD0 call [0x0092216C]
    c.eax = R32(0x921F04u);  // 00648DD6 mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x854u);  // 00648DDB mov ecx, [eax+0x854]
    c.edx = c.esp + 0x38u;  // 00648DE1 lea edx, [esp+0x38]
    Push(c, c.edx);  // 00648DE5 push edx
    Push(c, c.ecx);  // 00648DE6 push ecx
    CallAt(c, R32(0x922688u), 0x00648DED);  // 00648DE7 call [0x00922688]
    c.edx = R32(0x921F04u);  // 00648DED mov edx, [0x00921F04]
    c.esi = R32(c.edx + 0x854u);  // 00648DF3 mov esi, [edx+0x854]
    Push(c, 0xCu);  // 00648DF9 push 0x0C
    CallAt(c, R32(0x922928u), 0x00648E01);  // 00648DFB call [0x00922928]
    c.esp = c.esp + 0x24u;  // 00648E01 add esp, 0x24
    if (c.eax != 0) {  // 00648E06 jz 0x00648E16
        W32(c.eax, 0x7F5BA0u);  // 00648E08 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.edi);  // 00648E0E mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 00648E11 mov [eax+0x08], esi
        goto loc_00648E18;  // 00648E14 jmp 0x00648E18
    }
    c.eax = 0u;  // 00648E16 xor eax, eax
loc_00648E18:
    Push(c, 0x0u);  // 00648E18 push 0x00
    Push(c, c.eax);  // 00648E1A push eax
    Push(c, c.esi);  // 00648E1B push esi
    Push(c, 0x0u);  // 00648E1C push 0x00
    Push(c, 0x0u);  // 00648E1E push 0x00
    Push(c, 0x0u);  // 00648E20 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00648E28);  // 00648E22 call [0x0092216C]
    c.ecx = R32(0x921F04u);  // 00648E28 mov ecx, [0x00921F04]
    c.edx = R32(c.ecx + 0x960u);  // 00648E2E mov edx, [ecx+0x960]
    c.eax = c.esp + 0x3Cu;  // 00648E34 lea eax, [esp+0x3C]
    Push(c, c.eax);  // 00648E38 push eax
    Push(c, c.edx);  // 00648E39 push edx
    CallAt(c, R32(0x922688u), 0x00648E40);  // 00648E3A call [0x00922688]
    c.eax = R32(0x921F04u);  // 00648E40 mov eax, [0x00921F04]
    c.esi = R32(c.eax + 0x960u);  // 00648E45 mov esi, [eax+0x960]
    Push(c, 0xCu);  // 00648E4B push 0x0C
    CallAt(c, R32(0x922928u), 0x00648E53);  // 00648E4D call [0x00922928]
    c.esp = c.esp + 0x24u;  // 00648E53 add esp, 0x24
    if (c.eax != 0) {  // 00648E58 jz 0x00648E68
        W32(c.eax, 0x7F5BA0u);  // 00648E5A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.edi);  // 00648E60 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 00648E63 mov [eax+0x08], esi
        goto loc_00648E6A;  // 00648E66 jmp 0x00648E6A
    }
    c.eax = 0u;  // 00648E68 xor eax, eax
loc_00648E6A:
    Push(c, 0x0u);  // 00648E6A push 0x00
    Push(c, c.eax);  // 00648E6C push eax
    Push(c, c.esi);  // 00648E6D push esi
    Push(c, 0x0u);  // 00648E6E push 0x00
    Push(c, 0x0u);  // 00648E70 push 0x00
    Push(c, 0x0u);  // 00648E72 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00648E7A);  // 00648E74 call [0x0092216C]
    c.ecx = R32(0x921F04u);  // 00648E7A mov ecx, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 00648E80 add esp, 0x18
    W8(c.ecx + 0x8F0u, uint8_t(0x0u));  // 00648E83 mov byte ptr [ecx+0x8F0], 0x00
    c.ebx = c.ebx;  // 00648E8A lea ebx, [ebx]
loc_00648E90:
    c.eax = R32(0x921F04u);  // 00648E90 mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x938u);  // 00648E95 mov ecx, [eax+0x938]
    if (int32_t(c.ecx) <= 0) {  // 00648E9D jnle 0x00648EA9
        SetLow8(c.ecx, uint32_t(R8(c.eax + 0x8F0u)));  // 00648E9F mov cl, byte ptr [eax+0x8F0]
        if ((c.ecx & 0xFF) != 0) goto loc_00648EB8;  // 00648EA7 jnz 0x00648EB8
    }
    Push(c, 0x3E4CCCCDu);  // 00648EA9 push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x00648EB3);  // 00648EAE call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00648EB3 add esp, 0x04
    goto loc_00648E90;  // 00648EB6 jmp 0x00648E90
loc_00648EB8:
    c.esi = R32(c.eax + 0x4u);  // 00648EB8 mov esi, [eax+0x04]
    Push(c, 0xCu);  // 00648EBB push 0x0C
    CallAt(c, R32(0x922928u), 0x00648EC3);  // 00648EBD call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00648EC3 add esp, 0x04
    if (c.eax != 0) {  // 00648EC8 jz 0x00648EDC
        W32(c.eax, 0x7F5BA0u);  // 00648ECA mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x647970u);  // 00648ED0 mov dword ptr [eax+0x04], 0x647970
        W32(c.eax + 0x8u, c.esi);  // 00648ED7 mov [eax+0x08], esi
        goto loc_00648EDE;  // 00648EDA jmp 0x00648EDE
    }
    c.eax = 0u;  // 00648EDC xor eax, eax
loc_00648EDE:
    Push(c, 0x0u);  // 00648EDE push 0x00
    Push(c, c.eax);  // 00648EE0 push eax
    Push(c, c.esi);  // 00648EE1 push esi
    Push(c, 0x0u);  // 00648EE2 push 0x00
    Push(c, 0x0u);  // 00648EE4 push 0x00
    Push(c, 0x0u);  // 00648EE6 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00648EEE);  // 00648EE8 call [0x0092216C]
    c.eax = R32(0x921F04u);  // 00648EEE mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 00648EF3 add esp, 0x18
    if (c.eax != 0) {  // 00648EF8 jz 0x00648EFF
        c.eax = c.eax + 0x4u;  // 00648EFA add eax, 0x04
        goto loc_00648F01;  // 00648EFD jmp 0x00648F01
    }
    c.eax = 0u;  // 00648EFF xor eax, eax
loc_00648F01:
    c.esi = R32(c.eax);  // 00648F01 mov esi, [eax]
    Push(c, 0xCu);  // 00648F03 push 0x0C
    CallAt(c, R32(0x922928u), 0x00648F0B);  // 00648F05 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00648F0B add esp, 0x04
    if (c.eax != 0) {  // 00648F10 jz 0x00648F24
        W32(c.eax, 0x7F5BA0u);  // 00648F12 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x60C5B0u);  // 00648F18 mov dword ptr [eax+0x04], 0x60C5B0
        W32(c.eax + 0x8u, c.esi);  // 00648F1F mov [eax+0x08], esi
        goto loc_00648F26;  // 00648F22 jmp 0x00648F26
    }
    c.eax = 0u;  // 00648F24 xor eax, eax
loc_00648F26:
    Push(c, 0x0u);  // 00648F26 push 0x00
    Push(c, c.eax);  // 00648F28 push eax
    Push(c, c.esi);  // 00648F29 push esi
    Push(c, 0x0u);  // 00648F2A push 0x00
    Push(c, 0x0u);  // 00648F2C push 0x00
    Push(c, 0x0u);  // 00648F2E push 0x00
    CallAt(c, R32(0x92216Cu), 0x00648F36);  // 00648F30 call [0x0092216C]
    c.ecx = R32(c.esp + 0x40u);  // 00648F36 mov ecx, [esp+0x40]
    c.esp = c.esp + 0x18u;  // 00648F3A add esp, 0x18
    c.edi = Pop(c);  // 00648F3D pop edi
    c.esi = Pop(c);  // 00648F3E pop esi
    c.ebp = Pop(c);  // 00648F3F pop ebp
    W32(c.fs_base, c.ecx);  // 00648F40 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00648F47 pop ebx
    c.esp = c.esp + 0x24u;  // 00648F48 add esp, 0x24
    return Ret(c);  // 00648F4B ret
}

// BroLvl_piano_lupo_LevelScript_piano_lupo_CallFunctionByHash_WaitTill_65BBE0 (0065BBE0): a piece of LevelScript_piano_lupo_CallFunctionByHash (+0x980); the texts 15000, r_zfar, start_loc, ev1_deserter, objectives start, player_on_vehicle; calls BroLvl_pianlupo_DynArray_ReserveString_PROLOGUE_FindZone, BroLvl_piano_lupo_AaTruckStart, ScriptString_FromText, ScriptString_Release, Scr_WaitTill, Scr_HashName, ScrWait_NotifyName; the script interface's 0x9222E4, 0x922928, 0x92216C, 0x9221A4, 0x9221C4, 0x922B20, 0x922568, 0x922540; an SEH frame
void BroLvl_piano_lupo_LevelScript_piano_lupo_CallFunctionByHash_WaitTill_65BBE0(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0065BBE0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0065BBE6 push 0xFFFFFFFF
    Push(c, 0x358516u);  // 0065BBE8 push 0x358516
    Push(c, c.eax);  // 0065BBED push eax
    c.eax = R32(0x921F04u);  // 0065BBEE mov eax, [0x00921F04]
    W32(c.fs_base, c.esp);  // 0065BBF3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 0065BBFA sub esp, 0x10
    Push(c, c.ebx);  // 0065BBFD push ebx
    Push(c, c.ebp);  // 0065BBFE push ebp
    Push(c, c.esi);  // 0065BBFF push esi
    Push(c, c.edi);  // 0065BC00 push edi
    Push(c, 0x8132C4u);  // 0065BC01 push 0x8132C4
    Push(c, 0x83C34Cu);  // 0065BC06 push 0x83C34C
    W8(c.eax + 0x260u, uint8_t(0x1u));  // 0065BC0B mov byte ptr [eax+0x260], 0x01
    CallAt(c, R32(0x9222E4u), 0x0065BC18);  // 0065BC12 call [0x009222E4]
    c.eax = R32(0x921F04u);  // 0065BC18 mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 0065BC1D add esp, 0x08
    if (c.eax != 0) {  // 0065BC22 jz 0x0065BC29
        c.eax = c.eax + 0x4u;  // 0065BC24 add eax, 0x04
        goto loc_0065BC2B;  // 0065BC27 jmp 0x0065BC2B
    }
    c.eax = 0u;  // 0065BC29 xor eax, eax
loc_0065BC2B:
    c.esi = R32(c.eax);  // 0065BC2B mov esi, [eax]
    Push(c, 0xCu);  // 0065BC2D push 0x0C
    CallAt(c, R32(0x922928u), 0x0065BC35);  // 0065BC2F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0065BC35 add esp, 0x04
    if (c.eax != 0) {  // 0065BC3A jz 0x0065BC4E
        W32(c.eax, 0x7F5BA0u);  // 0065BC3C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x603D20u);  // 0065BC42 mov dword ptr [eax+0x04], 0x603D20
        W32(c.eax + 0x8u, c.esi);  // 0065BC49 mov [eax+0x08], esi
        goto loc_0065BC50;  // 0065BC4C jmp 0x0065BC50
    }
    c.eax = 0u;  // 0065BC4E xor eax, eax
loc_0065BC50:
    Push(c, 0x0u);  // 0065BC50 push 0x00
    Push(c, c.eax);  // 0065BC52 push eax
    Push(c, c.esi);  // 0065BC53 push esi
    Push(c, 0x0u);  // 0065BC54 push 0x00
    Push(c, 0x0u);  // 0065BC56 push 0x00
    Push(c, 0x0u);  // 0065BC58 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0065BC60);  // 0065BC5A call [0x0092216C]
    c.ecx = R32(0x921F04u);  // 0065BC60 mov ecx, [0x00921F04]
    LoadSS(c, 0, R32(0x83EB20u));  // 0065BC66 movss xmm0, dword ptr [0x0083EB20]
    W32(c.ecx + 0x864u, 0x1u);  // 0065BC6E mov dword ptr [ecx+0x864], 0x01
    c.edx = R32(0x921F04u);  // 0065BC78 mov edx, [0x00921F04]
    W8(c.edx + 0x8F0u, uint8_t(0x0u));  // 0065BC7E mov byte ptr [edx+0x8F0], 0x00
    c.eax = R32(0x921F04u);  // 0065BC85 mov eax, [0x00921F04]
    W32(c.eax + 0x83Cu, R32(c.eax + 0x83Cu) & 0xFFFFFFFBu);  // 0065BC8A and dword ptr [eax+0x83C], 0xFFFFFFFB
    c.eax = R32(0x921F04u);  // 0065BC91 mov eax, [0x00921F04]
    c.esi = R32(c.eax + 0x4u);  // 0065BC96 mov esi, [eax+0x04]
    Push(c, 0x14u);  // 0065BC99 push 0x14
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0065BC9B movss [esp+0x2C], xmm0
    CallAt(c, R32(0x922928u), 0x0065BCA7);  // 0065BCA1 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 0065BCA7 add esp, 0x1C
    if (c.eax != 0) {  // 0065BCAC jz 0x0065BCCB
        c.ecx = R32(c.esp + 0x10u);  // 0065BCAE mov ecx, [esp+0x10]
        W32(c.eax, 0x7F4BE4u);  // 0065BCB2 mov dword ptr [eax], 0x7F4BE4
        W32(c.eax + 0x4u, 0x148CE0u);  // 0065BCB8 mov dword ptr [eax+0x04], 0x148CE0
        W32(c.eax + 0x8u, c.esi);  // 0065BCBF mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 0065BCC2 mov [eax+0x0C], ecx
        W8(c.eax + 0x10u, uint8_t(0x0u));  // 0065BCC5 mov byte ptr [eax+0x10], 0x00
        goto loc_0065BCCD;  // 0065BCC9 jmp 0x0065BCCD
    }
    c.eax = 0u;  // 0065BCCB xor eax, eax
loc_0065BCCD:
    Push(c, 0x0u);  // 0065BCCD push 0x00
    Push(c, c.eax);  // 0065BCCF push eax
    Push(c, c.esi);  // 0065BCD0 push esi
    Push(c, 0x0u);  // 0065BCD1 push 0x00
    Push(c, 0x0u);  // 0065BCD3 push 0x00
    Push(c, 0x0u);  // 0065BCD5 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0065BCDD);  // 0065BCD7 call [0x0092216C]
    c.eax = R32(0x921F04u);  // 0065BCDD mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 0065BCE2 add esp, 0x18
    if (c.eax != 0) {  // 0065BCE7 jz 0x0065BCEE
        c.eax = c.eax + 0x4u;  // 0065BCE9 add eax, 0x04
        goto loc_0065BCF0;  // 0065BCEC jmp 0x0065BCF0
    }
    c.eax = 0u;  // 0065BCEE xor eax, eax
loc_0065BCF0:
    c.eax = R32(c.eax);  // 0065BCF0 mov eax, [eax]
    Push(c, 0x1955BF52u);  // 0065BCF2 push 0x1955BF52
    Push(c, c.eax);  // 0065BCF7 push eax
    CallAt(c, R32(0x9221A4u), 0x0065BCFE);  // 0065BCF8 call [0x009221A4]
    c.esp = c.esp + 0x4u;  // 0065BCFE add esp, 0x04
    c.eax = c.esp;  // 0065BD01 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0065BD03 mov [esp+0x14], esp
    W32(c.eax, 0x1u);  // 0065BD07 mov dword ptr [eax], 0x01
    CallAt(c, 0x00627AB0, 0x0065BD12);  // 0065BD0D call 0x00627AB0
    c.eax = R32(0x921F04u);  // 0065BD12 mov eax, [0x00921F04]
    c.esp = c.esp + 0x4u;  // 0065BD17 add esp, 0x04
    if (c.eax != 0) {  // 0065BD1C jz 0x0065BD23
        c.ecx = c.eax + 0x4u;  // 0065BD1E lea ecx, [eax+0x04]
        goto loc_0065BD25;  // 0065BD21 jmp 0x0065BD25
    }
    c.ecx = 0u;  // 0065BD23 xor ecx, ecx
loc_0065BD25:
    c.edx = R32(c.ecx);  // 0065BD25 mov edx, [ecx]
    Push(c, c.ecx);  // 0065BD27 push ecx
    c.eax = c.esp;  // 0065BD28 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0065BD2A mov [esp+0x14], esp
    W32(c.eax, c.edx);  // 0065BD2E mov [eax], edx
    CallAt(c, 0x006426E0, 0x0065BD35);  // 0065BD30 call 0x006426E0
    c.eax = R32(0x921F04u);  // 0065BD35 mov eax, [0x00921F04]
    c.esp = c.esp + 0x4u;  // 0065BD3A add esp, 0x04
    if (c.eax != 0) {  // 0065BD3F jz 0x0065BD46
        c.eax = c.eax + 0x4u;  // 0065BD41 add eax, 0x04
        goto loc_0065BD48;  // 0065BD44 jmp 0x0065BD48
    }
    c.eax = 0u;  // 0065BD46 xor eax, eax
loc_0065BD48:
    c.esi = R32(c.eax);  // 0065BD48 mov esi, [eax]
    Push(c, 0xCu);  // 0065BD4A push 0x0C
    CallAt(c, R32(0x922928u), 0x0065BD52);  // 0065BD4C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0065BD52 add esp, 0x04
    if (c.eax != 0) {  // 0065BD57 jz 0x0065BD6B
        W32(c.eax, 0x7F5BA0u);  // 0065BD59 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x643D30u);  // 0065BD5F mov dword ptr [eax+0x04], 0x643D30
        W32(c.eax + 0x8u, c.esi);  // 0065BD66 mov [eax+0x08], esi
        goto loc_0065BD6D;  // 0065BD69 jmp 0x0065BD6D
    }
    c.eax = 0u;  // 0065BD6B xor eax, eax
loc_0065BD6D:
    Push(c, 0x0u);  // 0065BD6D push 0x00
    Push(c, c.eax);  // 0065BD6F push eax
    Push(c, c.esi);  // 0065BD70 push esi
    Push(c, 0x0u);  // 0065BD71 push 0x00
    Push(c, 0x0u);  // 0065BD73 push 0x00
    Push(c, 0x0u);  // 0065BD75 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0065BD7D);  // 0065BD77 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0065BD7D add esp, 0x18
    Push(c, 0x8132B8u);  // 0065BD80 push 0x8132B8
    c.ecx = c.esp + 0x14u;  // 0065BD85 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0065BD8E);  // 0065BD89 call 0x0011EB50
    Push(c, 0x0u);  // 0065BD8E push 0x00
    Push(c, 0x0u);  // 0065BD90 push 0x00
    Push(c, 0x0u);  // 0065BD92 push 0x00
    c.eax = c.esp + 0x1Cu;  // 0065BD94 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0065BD98 push 0xD786B4C
    Push(c, c.eax);  // 0065BD9D push eax
    W32(c.esp + 0x3Cu, 0x0u);  // 0065BD9E mov dword ptr [esp+0x3C], 0x00
    CallAt(c, R32(0x9221C4u), 0x0065BDAC);  // 0065BDA6 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0065BDAC add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0065BDAF lea ecx, [esp+0x10]
    c.esi = c.eax;  // 0065BDB3 mov esi, eax
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 0065BDB5 mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0065BDC2);  // 0065BDBD call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0065BDC2 lea ecx, [esp+0x14]
    Push(c, c.esi);  // 0065BDC6 push esi
    Push(c, c.ecx);  // 0065BDC7 push ecx
    CallAt(c, R32(0x922B20u), 0x0065BDCE);  // 0065BDC8 call [0x00922B20]
    c.edx = R32(0x921F04u);  // 0065BDCE mov edx, [0x00921F04]
    c.edi = R32(c.eax);  // 0065BDD4 mov edi, [eax]
    c.ebp = R32(c.eax + 0x4u);  // 0065BDD6 mov ebp, [eax+0x04]
    c.ebx = R32(c.eax + 0x8u);  // 0065BDD9 mov ebx, [eax+0x08]
    c.esi = R32(c.edx + 0x7F8u);  // 0065BDDC mov esi, [edx+0x7F8]
    Push(c, 0x18u);  // 0065BDE2 push 0x18
    CallAt(c, R32(0x922928u), 0x0065BDEA);  // 0065BDE4 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 0065BDEA add esp, 0x0C
    if (c.eax != 0) {  // 0065BDEF jz 0x0065BE0E
        c.ecx = c.eax + 0xCu;  // 0065BDF1 lea ecx, [eax+0x0C]
        W32(c.eax, 0x7F49E0u);  // 0065BDF4 mov dword ptr [eax], 0x7F49E0
        W32(c.eax + 0x4u, 0x606710u);  // 0065BDFA mov dword ptr [eax+0x04], 0x606710
        W32(c.eax + 0x8u, c.esi);  // 0065BE01 mov [eax+0x08], esi
        W32(c.ecx, c.edi);  // 0065BE04 mov [ecx], edi
        W32(c.ecx + 0x4u, c.ebp);  // 0065BE06 mov [ecx+0x04], ebp
        W32(c.ecx + 0x8u, c.ebx);  // 0065BE09 mov [ecx+0x08], ebx
        goto loc_0065BE10;  // 0065BE0C jmp 0x0065BE10
    }
    c.eax = 0u;  // 0065BE0E xor eax, eax
loc_0065BE10:
    Push(c, 0x0u);  // 0065BE10 push 0x00
    Push(c, c.eax);  // 0065BE12 push eax
    Push(c, c.esi);  // 0065BE13 push esi
    Push(c, 0x0u);  // 0065BE14 push 0x00
    Push(c, 0x0u);  // 0065BE16 push 0x00
    Push(c, 0x0u);  // 0065BE18 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0065BE20);  // 0065BE1A call [0x0092216C]
    c.eax = R32(0x921F04u);  // 0065BE20 mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 0065BE25 add esp, 0x18
    if (c.eax != 0) {  // 0065BE2A jz 0x0065BE31
        c.ecx = c.eax + 0x4u;  // 0065BE2C lea ecx, [eax+0x04]
        goto loc_0065BE33;  // 0065BE2F jmp 0x0065BE33
    }
    c.ecx = 0u;  // 0065BE31 xor ecx, ecx
loc_0065BE33:
    c.edx = R32(c.ecx);  // 0065BE33 mov edx, [ecx]
    c.eax = 0x15A0EF0u;  // 0065BE35 mov eax, 0x15A0EF0
    Push(c, c.eax);  // 0065BE3A push eax
    Push(c, c.ecx);  // 0065BE3B push ecx
    c.eax = c.esp;  // 0065BE3C mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0065BE3E mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 0065BE42 mov [eax], edx
    CallAt(c, 0x0011E570, 0x0065BE49);  // 0065BE44 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0065BE49 add esp, 0x08
    Push(c, 0x8132A8u);  // 0065BE4C push 0x8132A8
    c.ecx = c.esp + 0x14u;  // 0065BE51 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0065BE5A);  // 0065BE55 call 0x0011EB50
    Push(c, 0x0u);  // 0065BE5A push 0x00
    Push(c, 0x0u);  // 0065BE5C push 0x00
    Push(c, 0x0u);  // 0065BE5E push 0x00
    c.eax = c.esp + 0x1Cu;  // 0065BE60 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0065BE64 push 0xD786B4C
    Push(c, c.eax);  // 0065BE69 push eax
    W32(c.esp + 0x3Cu, 0x1u);  // 0065BE6A mov dword ptr [esp+0x3C], 0x01
    CallAt(c, R32(0x9221C4u), 0x0065BE78);  // 0065BE72 call [0x009221C4]
    Push(c, 0x10u);  // 0065BE78 push 0x10
    c.esi = c.eax;  // 0065BE7A mov esi, eax
    CallAt(c, R32(0x922928u), 0x0065BE82);  // 0065BE7C call [0x00922928]
    c.esp = c.esp + 0x18u;  // 0065BE82 add esp, 0x18
    ua = c.eax;
    c.ebx = 0x2u;  // 0065BE87 mov ebx, 0x02
    if (ua != 0) {  // 0065BE8C jz 0x0065BEA3
        W32(c.eax, 0x7F4A1Cu);  // 0065BE8E mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x60FF00u);  // 0065BE94 mov dword ptr [eax+0x04], 0x60FF00
        W32(c.eax + 0x8u, c.esi);  // 0065BE9B mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ebx);  // 0065BE9E mov [eax+0x0C], ebx
        goto loc_0065BEA5;  // 0065BEA1 jmp 0x0065BEA5
    }
    c.eax = 0u;  // 0065BEA3 xor eax, eax
loc_0065BEA5:
    Push(c, 0x0u);  // 0065BEA5 push 0x00
    Push(c, c.eax);  // 0065BEA7 push eax
    Push(c, c.esi);  // 0065BEA8 push esi
    Push(c, 0x0u);  // 0065BEA9 push 0x00
    Push(c, 0x0u);  // 0065BEAB push 0x00
    Push(c, 0x0u);  // 0065BEAD push 0x00
    CallAt(c, R32(0x92216Cu), 0x0065BEB5);  // 0065BEAF call [0x0092216C]
    c.edi = c.edi | 0xFFFFFFFFu;  // 0065BEB5 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x18u;  // 0065BEB8 add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 0065BEBB lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.edi);  // 0065BEBF mov [esp+0x28], edi
    CallAt(c, 0x0011D640, 0x0065BEC8);  // 0065BEC3 call 0x0011D640
    c.eax = R32(0x921F04u);  // 0065BEC8 mov eax, [0x00921F04]
    if (c.eax != 0) {  // 0065BECF jz 0x0065BED6
        c.esi = c.eax + 0x4u;  // 0065BED1 lea esi, [eax+0x04]
        goto loc_0065BED8;  // 0065BED4 jmp 0x0065BED8
    }
    c.esi = 0u;  // 0065BED6 xor esi, esi
loc_0065BED8:
    c.ecx = c.esp + 0x10u;  // 0065BED8 lea ecx, [esp+0x10]
    Push(c, 0x813294u);  // 0065BEDC push 0x813294
    Push(c, c.ecx);  // 0065BEE1 push ecx
    CallAt(c, 0x0011D890, 0x0065BEE7);  // 0065BEE2 call 0x0011D890
    c.eax = R32(c.eax);  // 0065BEE7 mov eax, [eax]
    c.ecx = R32(c.esi);  // 0065BEE9 mov ecx, [esi]
    Push(c, c.eax);  // 0065BEEB push eax
    Push(c, c.ecx);  // 0065BEEC push ecx
    CallAt(c, R32(0x9221A4u), 0x0065BEF3);  // 0065BEED call [0x009221A4]
    c.eax = R32(0x921F04u);  // 0065BEF3 mov eax, [0x00921F04]
    c.esp = c.esp + 0x10u;  // 0065BEF8 add esp, 0x10
    if (c.eax != 0) {  // 0065BEFD jz 0x0065BF04
        c.eax = c.eax + 0x4u;  // 0065BEFF add eax, 0x04
        goto loc_0065BF06;  // 0065BF02 jmp 0x0065BF06
    }
    c.eax = 0u;  // 0065BF04 xor eax, eax
loc_0065BF06:
    c.eax = R32(c.eax);  // 0065BF06 mov eax, [eax]
    Push(c, 0x95AF6204u);  // 0065BF08 push 0x95AF6204
    Push(c, c.eax);  // 0065BF0D push eax
    CallAt(c, R32(0x9221A4u), 0x0065BF14);  // 0065BF0E call [0x009221A4]
    c.eax = R32(0x921F04u);  // 0065BF14 mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 0065BF19 add esp, 0x08
    if (c.eax != 0) {  // 0065BF1E jz 0x0065BF25
        c.eax = c.eax + 0x4u;  // 0065BF20 add eax, 0x04
        goto loc_0065BF27;  // 0065BF23 jmp 0x0065BF27
    }
    c.eax = 0u;  // 0065BF25 xor eax, eax
loc_0065BF27:
    c.esi = R32(c.eax);  // 0065BF27 mov esi, [eax]
    Push(c, 0xCu);  // 0065BF29 push 0x0C
    CallAt(c, R32(0x922928u), 0x0065BF31);  // 0065BF2B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0065BF31 add esp, 0x04
    if (c.eax != 0) {  // 0065BF36 jz 0x0065BF4A
        W32(c.eax, 0x7F5BA0u);  // 0065BF38 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x63B580u);  // 0065BF3E mov dword ptr [eax+0x04], 0x63B580
        W32(c.eax + 0x8u, c.esi);  // 0065BF45 mov [eax+0x08], esi
        goto loc_0065BF4C;  // 0065BF48 jmp 0x0065BF4C
    }
    c.eax = 0u;  // 0065BF4A xor eax, eax
loc_0065BF4C:
    Push(c, 0x0u);  // 0065BF4C push 0x00
    Push(c, c.eax);  // 0065BF4E push eax
    Push(c, c.esi);  // 0065BF4F push esi
    Push(c, 0x0u);  // 0065BF50 push 0x00
    Push(c, 0x0u);  // 0065BF52 push 0x00
    Push(c, 0x0u);  // 0065BF54 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0065BF5C);  // 0065BF56 call [0x0092216C]
    c.eax = R32(0x921F04u);  // 0065BF5C mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 0065BF61 add esp, 0x18
    if (c.eax != 0) {  // 0065BF66 jz 0x0065BF6D
        c.eax = c.eax + 0x4u;  // 0065BF68 add eax, 0x04
        goto loc_0065BF6F;  // 0065BF6B jmp 0x0065BF6F
    }
    c.eax = 0u;  // 0065BF6D xor eax, eax
loc_0065BF6F:
    c.esi = R32(c.eax);  // 0065BF6F mov esi, [eax]
    Push(c, 0xCu);  // 0065BF71 push 0x0C
    CallAt(c, R32(0x922928u), 0x0065BF79);  // 0065BF73 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0065BF79 add esp, 0x04
    if (c.eax != 0) {  // 0065BF7E jz 0x0065BF92
        W32(c.eax, 0x7F5BA0u);  // 0065BF80 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x65A310u);  // 0065BF86 mov dword ptr [eax+0x04], 0x65A310
        W32(c.eax + 0x8u, c.esi);  // 0065BF8D mov [eax+0x08], esi
        goto loc_0065BF94;  // 0065BF90 jmp 0x0065BF94
    }
    c.eax = 0u;  // 0065BF92 xor eax, eax
loc_0065BF94:
    Push(c, 0x0u);  // 0065BF94 push 0x00
    Push(c, c.eax);  // 0065BF96 push eax
    Push(c, c.esi);  // 0065BF97 push esi
    Push(c, 0x0u);  // 0065BF98 push 0x00
    Push(c, 0x0u);  // 0065BF9A push 0x00
    Push(c, 0x0u);  // 0065BF9C push 0x00
    CallAt(c, R32(0x92216Cu), 0x0065BFA4);  // 0065BF9E call [0x0092216C]
    c.eax = R32(0x921F04u);  // 0065BFA4 mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 0065BFA9 add esp, 0x18
    if (c.eax != 0) {  // 0065BFAE jz 0x0065BFB5
        c.eax = c.eax + 0x4u;  // 0065BFB0 add eax, 0x04
        goto loc_0065BFB7;  // 0065BFB3 jmp 0x0065BFB7
    }
    c.eax = 0u;  // 0065BFB5 xor eax, eax
loc_0065BFB7:
    c.esi = R32(c.eax);  // 0065BFB7 mov esi, [eax]
    Push(c, 0xCu);  // 0065BFB9 push 0x0C
    CallAt(c, R32(0x922928u), 0x0065BFC1);  // 0065BFBB call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0065BFC1 add esp, 0x04
    if (c.eax != 0) {  // 0065BFC6 jz 0x0065BFDA
        W32(c.eax, 0x7F5BA0u);  // 0065BFC8 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x60AB30u);  // 0065BFCE mov dword ptr [eax+0x04], 0x60AB30
        W32(c.eax + 0x8u, c.esi);  // 0065BFD5 mov [eax+0x08], esi
        goto loc_0065BFDC;  // 0065BFD8 jmp 0x0065BFDC
    }
    c.eax = 0u;  // 0065BFDA xor eax, eax
loc_0065BFDC:
    Push(c, 0x0u);  // 0065BFDC push 0x00
    Push(c, c.eax);  // 0065BFDE push eax
    Push(c, c.esi);  // 0065BFDF push esi
    Push(c, 0x0u);  // 0065BFE0 push 0x00
    Push(c, 0x0u);  // 0065BFE2 push 0x00
    Push(c, 0x0u);  // 0065BFE4 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0065BFEC);  // 0065BFE6 call [0x0092216C]
    c.edx = R32(0x921F04u);  // 0065BFEC mov edx, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 0065BFF2 add esp, 0x18
    W8(c.edx + 0x260u, uint8_t(0x0u));  // 0065BFF5 mov byte ptr [edx+0x260], 0x00
    Push(c, 0x83A9DCu);  // 0065BFFC push 0x83A9DC
    Push(c, c.ecx);  // 0065C001 push ecx
    c.ecx = R32(0x921F04u);  // 0065C002 mov ecx, [0x00921F04]
    c.edx = R32(c.ecx + 0x990u);  // 0065C008 mov edx, [ecx+0x990]
    c.eax = c.esp;  // 0065C00E mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0065C010 mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 0065C014 mov [eax], edx
    CallAt(c, 0x0011E750, 0x0065C01B);  // 0065C016 call 0x0011E750
    c.eax = R32(0x921F04u);  // 0065C01B mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 0065C020 add esp, 0x08
    if (c.eax != 0) {  // 0065C025 jz 0x0065C02C
        c.eax = c.eax + 0x4u;  // 0065C027 add eax, 0x04
        goto loc_0065C02E;  // 0065C02A jmp 0x0065C02E
    }
    c.eax = 0u;  // 0065C02C xor eax, eax
loc_0065C02E:
    c.eax = R32(c.eax);  // 0065C02E mov eax, [eax]
    Push(c, 0x1462D8B6u);  // 0065C030 push 0x1462D8B6
    Push(c, c.eax);  // 0065C035 push eax
    CallAt(c, R32(0x9221A4u), 0x0065C03C);  // 0065C036 call [0x009221A4]
    c.eax = R32(0x921F04u);  // 0065C03C mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x988u);  // 0065C041 mov eax, [eax+0x988]
    Push(c, c.eax);  // 0065C047 push eax
    CallAt(c, R32(0x922568u), 0x0065C04E);  // 0065C048 call [0x00922568]
    c.esp = c.esp + 0xCu;  // 0065C04E add esp, 0x0C
    Push(c, 0x8132A8u);  // 0065C051 push 0x8132A8
    c.ecx = c.esp + 0x14u;  // 0065C056 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0065C05F);  // 0065C05A call 0x0011EB50
    Push(c, 0x0u);  // 0065C05F push 0x00
    Push(c, 0x0u);  // 0065C061 push 0x00
    Push(c, 0x0u);  // 0065C063 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 0065C065 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0065C069 push 0xD786B4C
    Push(c, c.ecx);  // 0065C06E push ecx
    W32(c.esp + 0x3Cu, c.ebx);  // 0065C06F mov [esp+0x3C], ebx
    CallAt(c, R32(0x9221C4u), 0x0065C079);  // 0065C073 call [0x009221C4]
    Push(c, c.eax);  // 0065C079 push eax
    CallAt(c, R32(0x922540u), 0x0065C080);  // 0065C07A call [0x00922540]
    c.esp = c.esp + 0x18u;  // 0065C080 add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 0065C083 lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.edi);  // 0065C087 mov [esp+0x28], edi
    CallAt(c, 0x0011D640, 0x0065C090);  // 0065C08B call 0x0011D640
    c.eax = R32(0x921F04u);  // 0065C090 mov eax, [0x00921F04]
    if (c.eax != 0) {  // 0065C097 jz 0x0065C09E
        c.eax = c.eax + 0x4u;  // 0065C099 add eax, 0x04
        goto loc_0065C0A0;  // 0065C09C jmp 0x0065C0A0
    }
    c.eax = 0u;  // 0065C09E xor eax, eax
loc_0065C0A0:
    c.esi = R32(c.eax);  // 0065C0A0 mov esi, [eax]
    Push(c, 0xCu);  // 0065C0A2 push 0x0C
    CallAt(c, R32(0x922928u), 0x0065C0AA);  // 0065C0A4 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0065C0AA add esp, 0x04
    if (c.eax != 0) {  // 0065C0AF jz 0x0065C0C3
        W32(c.eax, 0x7F5BA0u);  // 0065C0B1 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x640CA0u);  // 0065C0B7 mov dword ptr [eax+0x04], 0x640CA0
        W32(c.eax + 0x8u, c.esi);  // 0065C0BE mov [eax+0x08], esi
        goto loc_0065C0C5;  // 0065C0C1 jmp 0x0065C0C5
    }
    c.eax = 0u;  // 0065C0C3 xor eax, eax
loc_0065C0C5:
    Push(c, 0x0u);  // 0065C0C5 push 0x00
    Push(c, c.eax);  // 0065C0C7 push eax
    Push(c, c.esi);  // 0065C0C8 push esi
    Push(c, 0x0u);  // 0065C0C9 push 0x00
    Push(c, 0x0u);  // 0065C0CB push 0x00
    Push(c, 0x0u);  // 0065C0CD push 0x00
    CallAt(c, R32(0x92216Cu), 0x0065C0D5);  // 0065C0CF call [0x0092216C]
    c.eax = R32(0x921F04u);  // 0065C0D5 mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 0065C0DA add esp, 0x18
    if (c.eax != 0) {  // 0065C0DF jz 0x0065C0E6
        c.eax = c.eax + 0x4u;  // 0065C0E1 add eax, 0x04
        goto loc_0065C0E8;  // 0065C0E4 jmp 0x0065C0E8
    }
    c.eax = 0u;  // 0065C0E6 xor eax, eax
loc_0065C0E8:
    c.esi = R32(c.eax);  // 0065C0E8 mov esi, [eax]
    Push(c, 0xCu);  // 0065C0EA push 0x0C
    CallAt(c, R32(0x922928u), 0x0065C0F2);  // 0065C0EC call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0065C0F2 add esp, 0x04
    if (c.eax != 0) {  // 0065C0F7 jz 0x0065C10B
        W32(c.eax, 0x7F5BA0u);  // 0065C0F9 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x60AC90u);  // 0065C0FF mov dword ptr [eax+0x04], 0x60AC90
        W32(c.eax + 0x8u, c.esi);  // 0065C106 mov [eax+0x08], esi
        goto loc_0065C10D;  // 0065C109 jmp 0x0065C10D
    }
    c.eax = 0u;  // 0065C10B xor eax, eax
loc_0065C10D:
    Push(c, 0x0u);  // 0065C10D push 0x00
    Push(c, c.eax);  // 0065C10F push eax
    Push(c, c.esi);  // 0065C110 push esi
    Push(c, 0x0u);  // 0065C111 push 0x00
    Push(c, 0x0u);  // 0065C113 push 0x00
    Push(c, 0x0u);  // 0065C115 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0065C11D);  // 0065C117 call [0x0092216C]
    c.eax = R32(0x922EC0u);  // 0065C11D mov eax, [0x00922EC0]
    c.edx = R32(0x921F04u);  // 0065C122 mov edx, [0x00921F04]
    LoadSS(c, 0, R32(0x922EACu));  // 0065C128 movss xmm0, dword ptr [0x00922EAC]
    c.esi = R32(c.edx + 0x8B8u);  // 0065C130 mov esi, [edx+0x8B8]
    Push(c, 0x1Cu);  // 0065C136 push 0x1C
    c.edi = c.eax;  // 0065C138 mov edi, eax
    c.ebx = c.eax;  // 0065C13A mov ebx, eax
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0065C13C movss [esp+0x2C], xmm0
    c.ebp = c.eax;  // 0065C142 mov ebp, eax
    CallAt(c, R32(0x922928u), 0x0065C14A);  // 0065C144 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 0065C14A add esp, 0x1C
    if (c.eax != 0) {  // 0065C14F jz 0x0065C173
        c.ecx = R32(c.esp + 0x10u);  // 0065C151 mov ecx, [esp+0x10]
        W32(c.eax, 0x7F49F8u);  // 0065C155 mov dword ptr [eax], 0x7F49F8
        W32(c.eax + 0x4u, 0x19BBF0u);  // 0065C15B mov dword ptr [eax+0x04], 0x19BBF0
        W32(c.eax + 0x8u, c.esi);  // 0065C162 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ebp);  // 0065C165 mov [eax+0x0C], ebp
        W32(c.eax + 0x10u, c.ecx);  // 0065C168 mov [eax+0x10], ecx
        W32(c.eax + 0x14u, c.ebx);  // 0065C16B mov [eax+0x14], ebx
        W32(c.eax + 0x18u, c.edi);  // 0065C16E mov [eax+0x18], edi
        goto loc_0065C175;  // 0065C171 jmp 0x0065C175
    }
    c.eax = 0u;  // 0065C173 xor eax, eax
loc_0065C175:
    Push(c, 0x0u);  // 0065C175 push 0x00
    Push(c, c.eax);  // 0065C177 push eax
    Push(c, c.esi);  // 0065C178 push esi
    Push(c, 0x0u);  // 0065C179 push 0x00
    Push(c, 0x0u);  // 0065C17B push 0x00
    Push(c, 0x0u);  // 0065C17D push 0x00
    CallAt(c, R32(0x92216Cu), 0x0065C185);  // 0065C17F call [0x0092216C]
    c.ecx = R32(c.esp + 0x38u);  // 0065C185 mov ecx, [esp+0x38]
    c.esp = c.esp + 0x18u;  // 0065C189 add esp, 0x18
    c.edi = Pop(c);  // 0065C18C pop edi
    c.esi = Pop(c);  // 0065C18D pop esi
    c.ebp = Pop(c);  // 0065C18E pop ebp
    W32(c.fs_base, c.ecx);  // 0065C18F mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0065C196 pop ebx
    c.esp = c.esp + 0x1Cu;  // 0065C197 add esp, 0x1C
    return Ret(c);  // 0065C19A ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00613190) { decomp::BroLvl_piano_lupo_SetupCutsceneActors_WaitOnObject_613190(ctx); }
DECOMP_FUNC(00613E30) { decomp::BroLvl_piano_lupo_Ev5MedicMoveUp_WaitNotify_613E30(ctx); }
DECOMP_FUNC(00614700) { decomp::BroLvl_piano_lupo__event6_tunnel_crash_Wait_614700(ctx); }
DECOMP_FUNC(00614D50) { decomp::BroLvl_piano_lupo__event8_flying_guys_WaitNotify_614D50(ctx); }
DECOMP_FUNC(00616C00) { decomp::BroLvl_piano_lupo_Ev8HawkinsHit_WaitNotify_616C00(ctx); }
DECOMP_FUNC(0061BED0) { decomp::BroLvl_piano_lupo_Ev1Redshirts_WaitLoop_61BED0(ctx); }
DECOMP_FUNC(0061C6A0) { decomp::BroLvl_piano_lupo_JeepRideExit_WaitOnObject_61C6A0(ctx); }
DECOMP_FUNC(006201C0) { decomp::BroLvl_piano_lupo__event5_ruins_end_WaitNotifyLoop_6201C0(ctx); }
DECOMP_FUNC(0062ACE0) { decomp::BroLvl_piano_lupo_Event5RuinsWave3_WaitTill_62ACE0(ctx); }
DECOMP_FUNC(0062CD60) { decomp::BroLvl_piano_lupo_Event6BunkerRagdolls_Wait_62CD60(ctx); }
DECOMP_FUNC(0062DA27) { decomp::BroLvl_piano_lupo_BunkerDestroy_RunOnLoop_62DA27(ctx); }
DECOMP_FUNC(00633250) { decomp::BroLvl_piano_lupo_HowitzerCrews_WaitTillLoop_633250(ctx); }
DECOMP_FUNC(006333FD) { decomp::BroLvl_piano_lupo_HowitzerCrews_WaitTillLoop_6333FD(ctx); }
DECOMP_FUNC(00636810) { decomp::BroLvl_piano_lupo_Ev6SceneAnimNodes_WaitLoop_636810(ctx); }
DECOMP_FUNC(0063F7D0) { decomp::BroLvl_piano_lupo_Event3Start_WaitFrames_63F7D0(ctx); }
DECOMP_FUNC(00648A00) { decomp::BroLvl_piano_lupo__event4_scene_anim_goals_WaitLoop_648A00(ctx); }
DECOMP_FUNC(0065BBE0) { decomp::BroLvl_piano_lupo_LevelScript_piano_lupo_CallFunctionByHash_WaitTill_65BBE0(ctx); }
