// script / MONS1 mission section, agent 1 round 71: mons1 level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

}  // namespace
}  // namespace decomp

namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// LevelScript_mons1_AnimHandles_generic_human (006D82E0): the animation handle for a hash (a search tree of compares)
static void LevelScript_mons1_AnimHandles_generic_human(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    if (c.eax <= 0x83E2EB2Fu) {  // 006D82E5 jnbe 0x006D8983
        if (c.eax != 0x83E2EB2Fu) {  // 006D82EB jz 0x006D8968
            if (c.eax <= 0x4C3051D4u) {  // 006D82F6 jnbe 0x006D8643
                if (c.eax != 0x4C3051D4u) {  // 006D82FC jz 0x006D8629
                    if (c.eax <= 0x2233834Au) {  // 006D8307 jnbe 0x006D84BC
                        if (c.eax != 0x2233834Au) {  // 006D830D jz 0x006D84A1
                            if (c.eax <= 0x1241C49Eu) {  // 006D8318 jnbe 0x006D83F0
                                if (c.eax != 0x1241C49Eu) {  // 006D831E jz 0x006D83D5
                                    if (c.eax <= 0x2618256u) {  // 006D8329 jnbe 0x006D838E
                                        if (c.eax != 0x2618256u) {  // 006D832B jz 0x006D8374
                                            if (c.eax != 0x2A170Au) {  // 006D8332 jz 0x006D8359
                                                if (c.eax != 0x1D5F0BEu) goto loc_006D8FB8;  // 006D8339 jnz 0x006D8FB8
                                                if (c.ecx != 0) {  // 006D8341 jz 0x006D8350
                                                    c.eax = R32(0x8CB9F0u);  // 006D8343 mov eax, [0x008CB9F0]
                                                    W32(c.ecx, c.eax);  // 006D8348 mov [ecx], eax
                                                    c.eax = R32(0x8CB9F0u);  // 006D834A mov eax, [0x008CB9F0]
                                                    return Ret(c);  // 006D834F ret
                                                }
                                                W32(0x8CB9F0u, c.edx);  // 006D8350 mov [0x008CB9F0], edx
                                                c.eax = c.edx;  // 006D8356 mov eax, edx
                                                return Ret(c);  // 006D8358 ret
                                            }
                                            if (c.ecx != 0) {  // 006D835B jz 0x006D836B
                                                c.edx = R32(0x8CB9D8u);  // 006D835D mov edx, [0x008CB9D8]
                                                W32(c.ecx, c.edx);  // 006D8363 mov [ecx], edx
                                                c.eax = R32(0x8CB9D8u);  // 006D8365 mov eax, [0x008CB9D8]
                                                return Ret(c);  // 006D836A ret
                                            }
                                            W32(0x8CB9D8u, c.edx);  // 006D836B mov [0x008CB9D8], edx
                                            c.eax = c.edx;  // 006D8371 mov eax, edx
                                            return Ret(c);  // 006D8373 ret
                                        }
                                        if (c.ecx != 0) {  // 006D8376 jz 0x006D8385
                                            c.eax = R32(0x8CBB58u);  // 006D8378 mov eax, [0x008CBB58]
                                            W32(c.ecx, c.eax);  // 006D837D mov [ecx], eax
                                            c.eax = R32(0x8CBB58u);  // 006D837F mov eax, [0x008CBB58]
                                            return Ret(c);  // 006D8384 ret
                                        }
                                        W32(0x8CBB58u, c.edx);  // 006D8385 mov [0x008CBB58], edx
                                        c.eax = c.edx;  // 006D838B mov eax, edx
                                        return Ret(c);  // 006D838D ret
                                    }
                                    if (c.eax != 0x75EB9D4u) {  // 006D8393 jz 0x006D83BB
                                        if (c.eax != 0x10554522u) goto loc_006D8FB8;  // 006D839A jnz 0x006D8FB8
                                        if (c.ecx != 0) {  // 006D83A2 jz 0x006D83B2
                                            c.edx = R32(0x8CBDA4u);  // 006D83A4 mov edx, [0x008CBDA4]
                                            W32(c.ecx, c.edx);  // 006D83AA mov [ecx], edx
                                            c.eax = R32(0x8CBDA4u);  // 006D83AC mov eax, [0x008CBDA4]
                                            return Ret(c);  // 006D83B1 ret
                                        }
                                        W32(0x8CBDA4u, c.edx);  // 006D83B2 mov [0x008CBDA4], edx
                                        c.eax = c.edx;  // 006D83B8 mov eax, edx
                                        return Ret(c);  // 006D83BA ret
                                    }
                                    if (c.ecx != 0) {  // 006D83BD jz 0x006D83CC
                                        c.eax = R32(0x8CBDB0u);  // 006D83BF mov eax, [0x008CBDB0]
                                        W32(c.ecx, c.eax);  // 006D83C4 mov [ecx], eax
                                        c.eax = R32(0x8CBDB0u);  // 006D83C6 mov eax, [0x008CBDB0]
                                        return Ret(c);  // 006D83CB ret
                                    }
                                    W32(0x8CBDB0u, c.edx);  // 006D83CC mov [0x008CBDB0], edx
                                    c.eax = c.edx;  // 006D83D2 mov eax, edx
                                    return Ret(c);  // 006D83D4 ret
                                }
                                if (c.ecx != 0) {  // 006D83D7 jz 0x006D83E7
                                    c.edx = R32(0x8CBD44u);  // 006D83D9 mov edx, [0x008CBD44]
                                    W32(c.ecx, c.edx);  // 006D83DF mov [ecx], edx
                                    c.eax = R32(0x8CBD44u);  // 006D83E1 mov eax, [0x008CBD44]
                                    return Ret(c);  // 006D83E6 ret
                                }
                                W32(0x8CBD44u, c.edx);  // 006D83E7 mov [0x008CBD44], edx
                                c.eax = c.edx;  // 006D83ED mov eax, edx
                                return Ret(c);  // 006D83EF ret
                            }
                            if (c.eax <= 0x200B2302u) {  // 006D83F5 jnbe 0x006D845A
                                if (c.eax != 0x200B2302u) {  // 006D83F7 jz 0x006D8440
                                    if (c.eax != 0x163A17E1u) {  // 006D83FE jz 0x006D8425
                                        if (c.eax != 0x1B5047FBu) goto loc_006D8FB8;  // 006D8405 jnz 0x006D8FB8
                                        if (c.ecx != 0) {  // 006D840D jz 0x006D841C
                                            c.eax = R32(0x8CBC18u);  // 006D840F mov eax, [0x008CBC18]
                                            W32(c.ecx, c.eax);  // 006D8414 mov [ecx], eax
                                            c.eax = R32(0x8CBC18u);  // 006D8416 mov eax, [0x008CBC18]
                                            return Ret(c);  // 006D841B ret
                                        }
                                        W32(0x8CBC18u, c.edx);  // 006D841C mov [0x008CBC18], edx
                                        c.eax = c.edx;  // 006D8422 mov eax, edx
                                        return Ret(c);  // 006D8424 ret
                                    }
                                    if (c.ecx != 0) {  // 006D8427 jz 0x006D8437
                                        c.edx = R32(0x8CBBA0u);  // 006D8429 mov edx, [0x008CBBA0]
                                        W32(c.ecx, c.edx);  // 006D842F mov [ecx], edx
                                        c.eax = R32(0x8CBBA0u);  // 006D8431 mov eax, [0x008CBBA0]
                                        return Ret(c);  // 006D8436 ret
                                    }
                                    W32(0x8CBBA0u, c.edx);  // 006D8437 mov [0x008CBBA0], edx
                                    c.eax = c.edx;  // 006D843D mov eax, edx
                                    return Ret(c);  // 006D843F ret
                                }
                                if (c.ecx != 0) {  // 006D8442 jz 0x006D8451
                                    c.eax = R32(0x8CBBF4u);  // 006D8444 mov eax, [0x008CBBF4]
                                    W32(c.ecx, c.eax);  // 006D8449 mov [ecx], eax
                                    c.eax = R32(0x8CBBF4u);  // 006D844B mov eax, [0x008CBBF4]
                                    return Ret(c);  // 006D8450 ret
                                }
                                W32(0x8CBBF4u, c.edx);  // 006D8451 mov [0x008CBBF4], edx
                                c.eax = c.edx;  // 006D8457 mov eax, edx
                                return Ret(c);  // 006D8459 ret
                            }
                            if (c.eax != 0x200B231Cu) {  // 006D845F jz 0x006D8487
                                if (c.eax != 0x20636EAFu) goto loc_006D8FB8;  // 006D8466 jnz 0x006D8FB8
                                if (c.ecx != 0) {  // 006D846E jz 0x006D847E
                                    c.edx = R32(0x8CBBDCu);  // 006D8470 mov edx, [0x008CBBDC]
                                    W32(c.ecx, c.edx);  // 006D8476 mov [ecx], edx
                                    c.eax = R32(0x8CBBDCu);  // 006D8478 mov eax, [0x008CBBDC]
                                    return Ret(c);  // 006D847D ret
                                }
                                W32(0x8CBBDCu, c.edx);  // 006D847E mov [0x008CBBDC], edx
                                c.eax = c.edx;  // 006D8484 mov eax, edx
                                return Ret(c);  // 006D8486 ret
                            }
                            if (c.ecx != 0) {  // 006D8489 jz 0x006D8498
                                c.eax = R32(0x8CBC00u);  // 006D848B mov eax, [0x008CBC00]
                                W32(c.ecx, c.eax);  // 006D8490 mov [ecx], eax
                                c.eax = R32(0x8CBC00u);  // 006D8492 mov eax, [0x008CBC00]
                                return Ret(c);  // 006D8497 ret
                            }
                            W32(0x8CBC00u, c.edx);  // 006D8498 mov [0x008CBC00], edx
                            c.eax = c.edx;  // 006D849E mov eax, edx
                            return Ret(c);  // 006D84A0 ret
                        }
                        if (c.ecx != 0) {  // 006D84A3 jz 0x006D84B3
                            c.edx = R32(0x8CBC6Cu);  // 006D84A5 mov edx, [0x008CBC6C]
                            W32(c.ecx, c.edx);  // 006D84AB mov [ecx], edx
                            c.eax = R32(0x8CBC6Cu);  // 006D84AD mov eax, [0x008CBC6C]
                            return Ret(c);  // 006D84B2 ret
                        }
                        W32(0x8CBC6Cu, c.edx);  // 006D84B3 mov [0x008CBC6C], edx
                        c.eax = c.edx;  // 006D84B9 mov eax, edx
                        return Ret(c);  // 006D84BB ret
                    }
                    if (c.eax <= 0x3B581034u) {  // 006D84C1 jnbe 0x006D8599
                        if (c.eax != 0x3B581034u) {  // 006D84C7 jz 0x006D857E
                            if (c.eax <= 0x2F3544BFu) {  // 006D84D2 jnbe 0x006D8537
                                if (c.eax != 0x2F3544BFu) {  // 006D84D4 jz 0x006D851D
                                    if (c.eax != 0x2A3A17E1u) {  // 006D84DB jz 0x006D8502
                                        if (c.eax != 0x2D70A8C2u) goto loc_006D8FB8;  // 006D84E2 jnz 0x006D8FB8
                                        if (c.ecx != 0) {  // 006D84EA jz 0x006D84F9
                                            c.eax = R32(0x8CBA08u);  // 006D84EC mov eax, [0x008CBA08]
                                            W32(c.ecx, c.eax);  // 006D84F1 mov [ecx], eax
                                            c.eax = R32(0x8CBA08u);  // 006D84F3 mov eax, [0x008CBA08]
                                            return Ret(c);  // 006D84F8 ret
                                        }
                                        W32(0x8CBA08u, c.edx);  // 006D84F9 mov [0x008CBA08], edx
                                        c.eax = c.edx;  // 006D84FF mov eax, edx
                                        return Ret(c);  // 006D8501 ret
                                    }
                                    if (c.ecx != 0) {  // 006D8504 jz 0x006D8514
                                        c.edx = R32(0x8CBBD0u);  // 006D8506 mov edx, [0x008CBBD0]
                                        W32(c.ecx, c.edx);  // 006D850C mov [ecx], edx
                                        c.eax = R32(0x8CBBD0u);  // 006D850E mov eax, [0x008CBBD0]
                                        return Ret(c);  // 006D8513 ret
                                    }
                                    W32(0x8CBBD0u, c.edx);  // 006D8514 mov [0x008CBBD0], edx
                                    c.eax = c.edx;  // 006D851A mov eax, edx
                                    return Ret(c);  // 006D851C ret
                                }
                                if (c.ecx != 0) {  // 006D851F jz 0x006D852E
                                    c.eax = R32(0x8CBA5Cu);  // 006D8521 mov eax, [0x008CBA5C]
                                    W32(c.ecx, c.eax);  // 006D8526 mov [ecx], eax
                                    c.eax = R32(0x8CBA5Cu);  // 006D8528 mov eax, [0x008CBA5C]
                                    return Ret(c);  // 006D852D ret
                                }
                                W32(0x8CBA5Cu, c.edx);  // 006D852E mov [0x008CBA5C], edx
                                c.eax = c.edx;  // 006D8534 mov eax, edx
                                return Ret(c);  // 006D8536 ret
                            }
                            if (c.eax != 0x30ABD3EDu) {  // 006D853C jz 0x006D8564
                                if (c.eax != 0x3B116454u) goto loc_006D8FB8;  // 006D8543 jnz 0x006D8FB8
                                if (c.ecx != 0) {  // 006D854B jz 0x006D855B
                                    c.edx = R32(0x8CBCD8u);  // 006D854D mov edx, [0x008CBCD8]
                                    W32(c.ecx, c.edx);  // 006D8553 mov [ecx], edx
                                    c.eax = R32(0x8CBCD8u);  // 006D8555 mov eax, [0x008CBCD8]
                                    return Ret(c);  // 006D855A ret
                                }
                                W32(0x8CBCD8u, c.edx);  // 006D855B mov [0x008CBCD8], edx
                                c.eax = c.edx;  // 006D8561 mov eax, edx
                                return Ret(c);  // 006D8563 ret
                            }
                            if (c.ecx != 0) {  // 006D8566 jz 0x006D8575
                                c.eax = R32(0x8CBC30u);  // 006D8568 mov eax, [0x008CBC30]
                                W32(c.ecx, c.eax);  // 006D856D mov [ecx], eax
                                c.eax = R32(0x8CBC30u);  // 006D856F mov eax, [0x008CBC30]
                                return Ret(c);  // 006D8574 ret
                            }
                            W32(0x8CBC30u, c.edx);  // 006D8575 mov [0x008CBC30], edx
                            c.eax = c.edx;  // 006D857B mov eax, edx
                            return Ret(c);  // 006D857D ret
                        }
                        if (c.ecx != 0) {  // 006D8580 jz 0x006D8590
                            c.edx = R32(0x8CB9FCu);  // 006D8582 mov edx, [0x008CB9FC]
                            W32(c.ecx, c.edx);  // 006D8588 mov [ecx], edx
                            c.eax = R32(0x8CB9FCu);  // 006D858A mov eax, [0x008CB9FC]
                            return Ret(c);  // 006D858F ret
                        }
                        W32(0x8CB9FCu, c.edx);  // 006D8590 mov [0x008CB9FC], edx
                        c.eax = c.edx;  // 006D8596 mov eax, edx
                        return Ret(c);  // 006D8598 ret
                    }
                    if (c.eax <= 0x48873823u) {  // 006D859E jnbe 0x006D8603
                        if (c.eax != 0x48873823u) {  // 006D85A0 jz 0x006D85E9
                            if (c.eax != 0x3E302F1Cu) {  // 006D85A7 jz 0x006D85CE
                                if (c.eax != 0x3E30571Cu) goto loc_006D8FB8;  // 006D85AE jnz 0x006D8FB8
                                if (c.ecx != 0) {  // 006D85B6 jz 0x006D85C5
                                    c.eax = R32(0x8CBBB8u);  // 006D85B8 mov eax, [0x008CBBB8]
                                    W32(c.ecx, c.eax);  // 006D85BD mov [ecx], eax
                                    c.eax = R32(0x8CBBB8u);  // 006D85BF mov eax, [0x008CBBB8]
                                    return Ret(c);  // 006D85C4 ret
                                }
                                W32(0x8CBBB8u, c.edx);  // 006D85C5 mov [0x008CBBB8], edx
                                c.eax = c.edx;  // 006D85CB mov eax, edx
                                return Ret(c);  // 006D85CD ret
                            }
                            if (c.ecx != 0) {  // 006D85D0 jz 0x006D85E0
                                c.edx = R32(0x8CBB88u);  // 006D85D2 mov edx, [0x008CBB88]
                                W32(c.ecx, c.edx);  // 006D85D8 mov [ecx], edx
                                c.eax = R32(0x8CBB88u);  // 006D85DA mov eax, [0x008CBB88]
                                return Ret(c);  // 006D85DF ret
                            }
                            W32(0x8CBB88u, c.edx);  // 006D85E0 mov [0x008CBB88], edx
                            c.eax = c.edx;  // 006D85E6 mov eax, edx
                            return Ret(c);  // 006D85E8 ret
                        }
                        if (c.ecx != 0) {  // 006D85EB jz 0x006D85FA
                            c.eax = R32(0x8CBD38u);  // 006D85ED mov eax, [0x008CBD38]
                            W32(c.ecx, c.eax);  // 006D85F2 mov [ecx], eax
                            c.eax = R32(0x8CBD38u);  // 006D85F4 mov eax, [0x008CBD38]
                            return Ret(c);  // 006D85F9 ret
                        }
                        W32(0x8CBD38u, c.edx);  // 006D85FA mov [0x008CBD38], edx
                        c.eax = c.edx;  // 006D8600 mov eax, edx
                        return Ret(c);  // 006D8602 ret
                    }
                    if (c.eax != 0x4B3810C9u) goto loc_006D8FB8;  // 006D8608 jnz 0x006D8FB8
                    if (c.ecx != 0) {  // 006D8610 jz 0x006D8620
                        c.edx = R32(0x8CBDC8u);  // 006D8612 mov edx, [0x008CBDC8]
                        W32(c.ecx, c.edx);  // 006D8618 mov [ecx], edx
                        c.eax = R32(0x8CBDC8u);  // 006D861A mov eax, [0x008CBDC8]
                        return Ret(c);  // 006D861F ret
                    }
                    W32(0x8CBDC8u, c.edx);  // 006D8620 mov [0x008CBDC8], edx
                    c.eax = c.edx;  // 006D8626 mov eax, edx
                    return Ret(c);  // 006D8628 ret
                }
                if (c.ecx != 0) {  // 006D862B jz 0x006D863A
                    c.eax = R32(0x8CBB64u);  // 006D862D mov eax, [0x008CBB64]
                    W32(c.ecx, c.eax);  // 006D8632 mov [ecx], eax
                    c.eax = R32(0x8CBB64u);  // 006D8634 mov eax, [0x008CBB64]
                    return Ret(c);  // 006D8639 ret
                }
                W32(0x8CBB64u, c.edx);  // 006D863A mov [0x008CBB64], edx
                c.eax = c.edx;  // 006D8640 mov eax, edx
                return Ret(c);  // 006D8642 ret
            }
            if (c.eax <= 0x671D0A98u) {  // 006D8648 jnbe 0x006D87FD
                if (c.eax != 0x671D0A98u) {  // 006D864E jz 0x006D87E3
                    if (c.eax <= 0x634D660Cu) {  // 006D8659 jnbe 0x006D8731
                        if (c.eax != 0x634D660Cu) {  // 006D865F jz 0x006D8717
                            if (c.eax <= 0x5AE4F5C7u) {  // 006D866A jnbe 0x006D86D0
                                if (c.eax != 0x5AE4F5C7u) {  // 006D866C jz 0x006D86B5
                                    if (c.eax != 0x4FBEAE8Au) {  // 006D8673 jz 0x006D869B
                                        if (c.eax != 0x56F12F26u) goto loc_006D8FB8;  // 006D867A jnz 0x006D8FB8
                                        if (c.ecx != 0) {  // 006D8682 jz 0x006D8692
                                            c.edx = R32(0x8CBC9Cu);  // 006D8684 mov edx, [0x008CBC9C]
                                            W32(c.ecx, c.edx);  // 006D868A mov [ecx], edx
                                            c.eax = R32(0x8CBC9Cu);  // 006D868C mov eax, [0x008CBC9C]
                                            return Ret(c);  // 006D8691 ret
                                        }
                                        W32(0x8CBC9Cu, c.edx);  // 006D8692 mov [0x008CBC9C], edx
                                        c.eax = c.edx;  // 006D8698 mov eax, edx
                                        return Ret(c);  // 006D869A ret
                                    }
                                    if (c.ecx != 0) {  // 006D869D jz 0x006D86AC
                                        c.eax = R32(0x8CBC84u);  // 006D869F mov eax, [0x008CBC84]
                                        W32(c.ecx, c.eax);  // 006D86A4 mov [ecx], eax
                                        c.eax = R32(0x8CBC84u);  // 006D86A6 mov eax, [0x008CBC84]
                                        return Ret(c);  // 006D86AB ret
                                    }
                                    W32(0x8CBC84u, c.edx);  // 006D86AC mov [0x008CBC84], edx
                                    c.eax = c.edx;  // 006D86B2 mov eax, edx
                                    return Ret(c);  // 006D86B4 ret
                                }
                                if (c.ecx != 0) {  // 006D86B7 jz 0x006D86C7
                                    c.edx = R32(0x8CBD5Cu);  // 006D86B9 mov edx, [0x008CBD5C]
                                    W32(c.ecx, c.edx);  // 006D86BF mov [ecx], edx
                                    c.eax = R32(0x8CBD5Cu);  // 006D86C1 mov eax, [0x008CBD5C]
                                    return Ret(c);  // 006D86C6 ret
                                }
                                W32(0x8CBD5Cu, c.edx);  // 006D86C7 mov [0x008CBD5C], edx
                                c.eax = c.edx;  // 006D86CD mov eax, edx
                                return Ret(c);  // 006D86CF ret
                            }
                            if (c.eax != 0x5ED7FCE5u) {  // 006D86D5 jz 0x006D86FC
                                if (c.eax != 0x6342660Cu) goto loc_006D8FB8;  // 006D86DC jnz 0x006D8FB8
                                if (c.ecx != 0) {  // 006D86E4 jz 0x006D86F3
                                    c.eax = R32(0x8CBD2Cu);  // 006D86E6 mov eax, [0x008CBD2C]
                                    W32(c.ecx, c.eax);  // 006D86EB mov [ecx], eax
                                    c.eax = R32(0x8CBD2Cu);  // 006D86ED mov eax, [0x008CBD2C]
                                    return Ret(c);  // 006D86F2 ret
                                }
                                W32(0x8CBD2Cu, c.edx);  // 006D86F3 mov [0x008CBD2C], edx
                                c.eax = c.edx;  // 006D86F9 mov eax, edx
                                return Ret(c);  // 006D86FB ret
                            }
                            if (c.ecx != 0) {  // 006D86FE jz 0x006D870E
                                c.edx = R32(0x8CBD68u);  // 006D8700 mov edx, [0x008CBD68]
                                W32(c.ecx, c.edx);  // 006D8706 mov [ecx], edx
                                c.eax = R32(0x8CBD68u);  // 006D8708 mov eax, [0x008CBD68]
                                return Ret(c);  // 006D870D ret
                            }
                            W32(0x8CBD68u, c.edx);  // 006D870E mov [0x008CBD68], edx
                            c.eax = c.edx;  // 006D8714 mov eax, edx
                            return Ret(c);  // 006D8716 ret
                        }
                        if (c.ecx != 0) {  // 006D8719 jz 0x006D8728
                            c.eax = R32(0x8CBD08u);  // 006D871B mov eax, [0x008CBD08]
                            W32(c.ecx, c.eax);  // 006D8720 mov [ecx], eax
                            c.eax = R32(0x8CBD08u);  // 006D8722 mov eax, [0x008CBD08]
                            return Ret(c);  // 006D8727 ret
                        }
                        W32(0x8CBD08u, c.edx);  // 006D8728 mov [0x008CBD08], edx
                        c.eax = c.edx;  // 006D872E mov eax, edx
                        return Ret(c);  // 006D8730 ret
                    }
                    if (c.eax <= 0x66022406u) {  // 006D8736 jnbe 0x006D879C
                        if (c.eax != 0x66022406u) {  // 006D8738 jz 0x006D8781
                            if (c.eax != 0x636A5BD9u) {  // 006D873F jz 0x006D8767
                                if (c.eax != 0x66022405u) goto loc_006D8FB8;  // 006D8746 jnz 0x006D8FB8
                                if (c.ecx != 0) {  // 006D874E jz 0x006D875E
                                    c.edx = R32(0x8CBAF8u);  // 006D8750 mov edx, [0x008CBAF8]
                                    W32(c.ecx, c.edx);  // 006D8756 mov [ecx], edx
                                    c.eax = R32(0x8CBAF8u);  // 006D8758 mov eax, [0x008CBAF8]
                                    return Ret(c);  // 006D875D ret
                                }
                                W32(0x8CBAF8u, c.edx);  // 006D875E mov [0x008CBAF8], edx
                                c.eax = c.edx;  // 006D8764 mov eax, edx
                                return Ret(c);  // 006D8766 ret
                            }
                            if (c.ecx != 0) {  // 006D8769 jz 0x006D8778
                                c.eax = R32(0x8CBDECu);  // 006D876B mov eax, [0x008CBDEC]
                                W32(c.ecx, c.eax);  // 006D8770 mov [ecx], eax
                                c.eax = R32(0x8CBDECu);  // 006D8772 mov eax, [0x008CBDEC]
                                return Ret(c);  // 006D8777 ret
                            }
                            W32(0x8CBDECu, c.edx);  // 006D8778 mov [0x008CBDEC], edx
                            c.eax = c.edx;  // 006D877E mov eax, edx
                            return Ret(c);  // 006D8780 ret
                        }
                        if (c.ecx != 0) {  // 006D8783 jz 0x006D8793
                            c.edx = R32(0x8CBB04u);  // 006D8785 mov edx, [0x008CBB04]
                            W32(c.ecx, c.edx);  // 006D878B mov [ecx], edx
                            c.eax = R32(0x8CBB04u);  // 006D878D mov eax, [0x008CBB04]
                            return Ret(c);  // 006D8792 ret
                        }
                        W32(0x8CBB04u, c.edx);  // 006D8793 mov [0x008CBB04], edx
                        c.eax = c.edx;  // 006D8799 mov eax, edx
                        return Ret(c);  // 006D879B ret
                    }
                    if (c.eax != 0x66022407u) {  // 006D87A1 jz 0x006D87C8
                        if (c.eax != 0x66E41EDDu) goto loc_006D8FB8;  // 006D87A8 jnz 0x006D8FB8
                        if (c.ecx != 0) {  // 006D87B0 jz 0x006D87BF
                            c.eax = R32(0x8CBDD4u);  // 006D87B2 mov eax, [0x008CBDD4]
                            W32(c.ecx, c.eax);  // 006D87B7 mov [ecx], eax
                            c.eax = R32(0x8CBDD4u);  // 006D87B9 mov eax, [0x008CBDD4]
                            return Ret(c);  // 006D87BE ret
                        }
                        W32(0x8CBDD4u, c.edx);  // 006D87BF mov [0x008CBDD4], edx
                        c.eax = c.edx;  // 006D87C5 mov eax, edx
                        return Ret(c);  // 006D87C7 ret
                    }
                    if (c.ecx != 0) {  // 006D87CA jz 0x006D87DA
                        c.edx = R32(0x8CBB10u);  // 006D87CC mov edx, [0x008CBB10]
                        W32(c.ecx, c.edx);  // 006D87D2 mov [ecx], edx
                        c.eax = R32(0x8CBB10u);  // 006D87D4 mov eax, [0x008CBB10]
                        return Ret(c);  // 006D87D9 ret
                    }
                    W32(0x8CBB10u, c.edx);  // 006D87DA mov [0x008CBB10], edx
                    c.eax = c.edx;  // 006D87E0 mov eax, edx
                    return Ret(c);  // 006D87E2 ret
                }
                if (c.ecx != 0) {  // 006D87E5 jz 0x006D87F4
                    c.eax = R32(0x8CBA74u);  // 006D87E7 mov eax, [0x008CBA74]
                    W32(c.ecx, c.eax);  // 006D87EC mov [ecx], eax
                    c.eax = R32(0x8CBA74u);  // 006D87EE mov eax, [0x008CBA74]
                    return Ret(c);  // 006D87F3 ret
                }
                W32(0x8CBA74u, c.edx);  // 006D87F4 mov [0x008CBA74], edx
                c.eax = c.edx;  // 006D87FA mov eax, edx
                return Ret(c);  // 006D87FC ret
            }
            if (c.eax <= 0x6D1F0ACCu) {  // 006D8802 jnbe 0x006D88D8
                if (c.eax != 0x6D1F0ACCu) {  // 006D8808 jz 0x006D88BE
                    if (c.eax <= 0x6788CCA2u) {  // 006D8813 jnbe 0x006D8877
                        if (c.eax != 0x6788CCA2u) {  // 006D8815 jz 0x006D885C
                            ua = c.eax; ub = 0x671D0A99u;
                            c.eax = c.eax - 0x671D0A99u;  // 006D8817 sub eax, 0x671D0A99
                            if (ua != ub) {  // 006D881C jz 0x006D8842
                                ua = c.eax; ub = 0x2u;
                                c.eax = c.eax - 0x2u;  // 006D881E sub eax, 0x02
                                if (ua != ub) goto loc_006D8FB8;  // 006D8821 jnz 0x006D8FB8
                                if (c.ecx != 0) {  // 006D8829 jz 0x006D8839
                                    c.edx = R32(0x8CBA68u);  // 006D882B mov edx, [0x008CBA68]
                                    W32(c.ecx, c.edx);  // 006D8831 mov [ecx], edx
                                    c.eax = R32(0x8CBA68u);  // 006D8833 mov eax, [0x008CBA68]
                                    return Ret(c);  // 006D8838 ret
                                }
                                W32(0x8CBA68u, c.edx);  // 006D8839 mov [0x008CBA68], edx
                                c.eax = c.edx;  // 006D883F mov eax, edx
                                return Ret(c);  // 006D8841 ret
                            }
                            if (c.ecx != 0) {  // 006D8844 jz 0x006D8853
                                c.eax = R32(0x8CBA80u);  // 006D8846 mov eax, [0x008CBA80]
                                W32(c.ecx, c.eax);  // 006D884B mov [ecx], eax
                                c.eax = R32(0x8CBA80u);  // 006D884D mov eax, [0x008CBA80]
                                return Ret(c);  // 006D8852 ret
                            }
                            W32(0x8CBA80u, c.edx);  // 006D8853 mov [0x008CBA80], edx
                            c.eax = c.edx;  // 006D8859 mov eax, edx
                            return Ret(c);  // 006D885B ret
                        }
                        if (c.ecx != 0) {  // 006D885E jz 0x006D886E
                            c.edx = R32(0x8CBCB4u);  // 006D8860 mov edx, [0x008CBCB4]
                            W32(c.ecx, c.edx);  // 006D8866 mov [ecx], edx
                            c.eax = R32(0x8CBCB4u);  // 006D8868 mov eax, [0x008CBCB4]
                            return Ret(c);  // 006D886D ret
                        }
                        W32(0x8CBCB4u, c.edx);  // 006D886E mov [0x008CBCB4], edx
                        c.eax = c.edx;  // 006D8874 mov eax, edx
                        return Ret(c);  // 006D8876 ret
                    }
                    if (c.eax != 0x67E53B3Du) {  // 006D887C jz 0x006D88A3
                        if (c.eax != 0x6A08E477u) goto loc_006D8FB8;  // 006D8883 jnz 0x006D8FB8
                        if (c.ecx != 0) {  // 006D888B jz 0x006D889A
                            c.eax = R32(0x8CBC24u);  // 006D888D mov eax, [0x008CBC24]
                            W32(c.ecx, c.eax);  // 006D8892 mov [ecx], eax
                            c.eax = R32(0x8CBC24u);  // 006D8894 mov eax, [0x008CBC24]
                            return Ret(c);  // 006D8899 ret
                        }
                        W32(0x8CBC24u, c.edx);  // 006D889A mov [0x008CBC24], edx
                        c.eax = c.edx;  // 006D88A0 mov eax, edx
                        return Ret(c);  // 006D88A2 ret
                    }
                    if (c.ecx != 0) {  // 006D88A5 jz 0x006D88B5
                        c.edx = R32(0x8CBCCCu);  // 006D88A7 mov edx, [0x008CBCCC]
                        W32(c.ecx, c.edx);  // 006D88AD mov [ecx], edx
                        c.eax = R32(0x8CBCCCu);  // 006D88AF mov eax, [0x008CBCCC]
                        return Ret(c);  // 006D88B4 ret
                    }
                    W32(0x8CBCCCu, c.edx);  // 006D88B5 mov [0x008CBCCC], edx
                    c.eax = c.edx;  // 006D88BB mov eax, edx
                    return Ret(c);  // 006D88BD ret
                }
                if (c.ecx != 0) {  // 006D88C0 jz 0x006D88CF
                    c.eax = R32(0x8CB9E4u);  // 006D88C2 mov eax, [0x008CB9E4]
                    W32(c.ecx, c.eax);  // 006D88C7 mov [ecx], eax
                    c.eax = R32(0x8CB9E4u);  // 006D88C9 mov eax, [0x008CB9E4]
                    return Ret(c);  // 006D88CE ret
                }
                W32(0x8CB9E4u, c.edx);  // 006D88CF mov [0x008CB9E4], edx
                c.eax = c.edx;  // 006D88D5 mov eax, edx
                return Ret(c);  // 006D88D7 ret
            }
            if (c.eax <= 0x7D37213Cu) {  // 006D88DD jnbe 0x006D8943
                if (c.eax != 0x7D37213Cu) {  // 006D88DF jz 0x006D8928
                    if (c.eax != 0x7430EBF8u) {  // 006D88E6 jz 0x006D890E
                        if (c.eax != 0x75967325u) goto loc_006D8FB8;  // 006D88ED jnz 0x006D8FB8
                        if (c.ecx != 0) {  // 006D88F5 jz 0x006D8905
                            c.edx = R32(0x8CBA50u);  // 006D88F7 mov edx, [0x008CBA50]
                            W32(c.ecx, c.edx);  // 006D88FD mov [ecx], edx
                            c.eax = R32(0x8CBA50u);  // 006D88FF mov eax, [0x008CBA50]
                            return Ret(c);  // 006D8904 ret
                        }
                        W32(0x8CBA50u, c.edx);  // 006D8905 mov [0x008CBA50], edx
                        c.eax = c.edx;  // 006D890B mov eax, edx
                        return Ret(c);  // 006D890D ret
                    }
                    if (c.ecx != 0) {  // 006D8910 jz 0x006D891F
                        c.eax = R32(0x8CBB40u);  // 006D8912 mov eax, [0x008CBB40]
                        W32(c.ecx, c.eax);  // 006D8917 mov [ecx], eax
                        c.eax = R32(0x8CBB40u);  // 006D8919 mov eax, [0x008CBB40]
                        return Ret(c);  // 006D891E ret
                    }
                    W32(0x8CBB40u, c.edx);  // 006D891F mov [0x008CBB40], edx
                    c.eax = c.edx;  // 006D8925 mov eax, edx
                    return Ret(c);  // 006D8927 ret
                }
                if (c.ecx != 0) {  // 006D892A jz 0x006D893A
                    c.edx = R32(0x8CBAB0u);  // 006D892C mov edx, [0x008CBAB0]
                    W32(c.ecx, c.edx);  // 006D8932 mov [ecx], edx
                    c.eax = R32(0x8CBAB0u);  // 006D8934 mov eax, [0x008CBAB0]
                    return Ret(c);  // 006D8939 ret
                }
                W32(0x8CBAB0u, c.edx);  // 006D893A mov [0x008CBAB0], edx
                c.eax = c.edx;  // 006D8940 mov eax, edx
                return Ret(c);  // 006D8942 ret
            }
            if (c.eax != 0x7D47EEA4u) goto loc_006D8FB8;  // 006D8948 jnz 0x006D8FB8
            if (c.ecx != 0) {  // 006D8950 jz 0x006D895F
                c.eax = R32(0x8CBA98u);  // 006D8952 mov eax, [0x008CBA98]
                W32(c.ecx, c.eax);  // 006D8957 mov [ecx], eax
                c.eax = R32(0x8CBA98u);  // 006D8959 mov eax, [0x008CBA98]
                return Ret(c);  // 006D895E ret
            }
            W32(0x8CBA98u, c.edx);  // 006D895F mov [0x008CBA98], edx
            c.eax = c.edx;  // 006D8965 mov eax, edx
            return Ret(c);  // 006D8967 ret
        }
        if (c.ecx != 0) {  // 006D896A jz 0x006D897A
            c.edx = R32(0x8CBA38u);  // 006D896C mov edx, [0x008CBA38]
            W32(c.ecx, c.edx);  // 006D8972 mov [ecx], edx
            c.eax = R32(0x8CBA38u);  // 006D8974 mov eax, [0x008CBA38]
            return Ret(c);  // 006D8979 ret
        }
        W32(0x8CBA38u, c.edx);  // 006D897A mov [0x008CBA38], edx
        c.eax = c.edx;  // 006D8980 mov eax, edx
        return Ret(c);  // 006D8982 ret
    }
    if (c.eax <= 0xB72934DCu) {  // 006D8988 jnbe 0x006D8CD5
        if (c.eax != 0xB72934DCu) {  // 006D898E jz 0x006D8CBB
            if (c.eax <= 0x94CFE0DBu) {  // 006D8999 jnbe 0x006D8B4E
                if (c.eax != 0x94CFE0DBu) {  // 006D899F jz 0x006D8B33
                    if (c.eax <= 0x90908C4Fu) {  // 006D89AA jnbe 0x006D8A82
                        if (c.eax != 0x90908C4Fu) {  // 006D89B0 jz 0x006D8A67
                            if (c.eax <= 0x8513C8EAu) {  // 006D89BB jnbe 0x006D8A20
                                if (c.eax != 0x8513C8EAu) {  // 006D89BD jz 0x006D8A06
                                    if (c.eax != 0x83EA3EB4u) {  // 006D89C4 jz 0x006D89EB
                                        if (c.eax != 0x84CA4D58u) goto loc_006D8FB8;  // 006D89CB jnz 0x006D8FB8
                                        if (c.ecx != 0) {  // 006D89D3 jz 0x006D89E2
                                            c.eax = R32(0x8CBD8Cu);  // 006D89D5 mov eax, [0x008CBD8C]
                                            W32(c.ecx, c.eax);  // 006D89DA mov [ecx], eax
                                            c.eax = R32(0x8CBD8Cu);  // 006D89DC mov eax, [0x008CBD8C]
                                            return Ret(c);  // 006D89E1 ret
                                        }
                                        W32(0x8CBD8Cu, c.edx);  // 006D89E2 mov [0x008CBD8C], edx
                                        c.eax = c.edx;  // 006D89E8 mov eax, edx
                                        return Ret(c);  // 006D89EA ret
                                    }
                                    if (c.ecx != 0) {  // 006D89ED jz 0x006D89FD
                                        c.edx = R32(0x8CBAA4u);  // 006D89EF mov edx, [0x008CBAA4]
                                        W32(c.ecx, c.edx);  // 006D89F5 mov [ecx], edx
                                        c.eax = R32(0x8CBAA4u);  // 006D89F7 mov eax, [0x008CBAA4]
                                        return Ret(c);  // 006D89FC ret
                                    }
                                    W32(0x8CBAA4u, c.edx);  // 006D89FD mov [0x008CBAA4], edx
                                    c.eax = c.edx;  // 006D8A03 mov eax, edx
                                    return Ret(c);  // 006D8A05 ret
                                }
                                if (c.ecx != 0) {  // 006D8A08 jz 0x006D8A17
                                    c.eax = R32(0x8CBD74u);  // 006D8A0A mov eax, [0x008CBD74]
                                    W32(c.ecx, c.eax);  // 006D8A0F mov [ecx], eax
                                    c.eax = R32(0x8CBD74u);  // 006D8A11 mov eax, [0x008CBD74]
                                    return Ret(c);  // 006D8A16 ret
                                }
                                W32(0x8CBD74u, c.edx);  // 006D8A17 mov [0x008CBD74], edx
                                c.eax = c.edx;  // 006D8A1D mov eax, edx
                                return Ret(c);  // 006D8A1F ret
                            }
                            if (c.eax != 0x8BACB341u) {  // 006D8A25 jz 0x006D8A4D
                                if (c.eax != 0x8E2CDA35u) goto loc_006D8FB8;  // 006D8A2C jnz 0x006D8FB8
                                if (c.ecx != 0) {  // 006D8A34 jz 0x006D8A44
                                    c.edx = R32(0x8CBD98u);  // 006D8A36 mov edx, [0x008CBD98]
                                    W32(c.ecx, c.edx);  // 006D8A3C mov [ecx], edx
                                    c.eax = R32(0x8CBD98u);  // 006D8A3E mov eax, [0x008CBD98]
                                    return Ret(c);  // 006D8A43 ret
                                }
                                W32(0x8CBD98u, c.edx);  // 006D8A44 mov [0x008CBD98], edx
                                c.eax = c.edx;  // 006D8A4A mov eax, edx
                                return Ret(c);  // 006D8A4C ret
                            }
                            if (c.ecx != 0) {  // 006D8A4F jz 0x006D8A5E
                                c.eax = R32(0x8CBA44u);  // 006D8A51 mov eax, [0x008CBA44]
                                W32(c.ecx, c.eax);  // 006D8A56 mov [ecx], eax
                                c.eax = R32(0x8CBA44u);  // 006D8A58 mov eax, [0x008CBA44]
                                return Ret(c);  // 006D8A5D ret
                            }
                            W32(0x8CBA44u, c.edx);  // 006D8A5E mov [0x008CBA44], edx
                            c.eax = c.edx;  // 006D8A64 mov eax, edx
                            return Ret(c);  // 006D8A66 ret
                        }
                        if (c.ecx != 0) {  // 006D8A69 jz 0x006D8A79
                            c.edx = R32(0x8CBAE0u);  // 006D8A6B mov edx, [0x008CBAE0]
                            W32(c.ecx, c.edx);  // 006D8A71 mov [ecx], edx
                            c.eax = R32(0x8CBAE0u);  // 006D8A73 mov eax, [0x008CBAE0]
                            return Ret(c);  // 006D8A78 ret
                        }
                        W32(0x8CBAE0u, c.edx);  // 006D8A79 mov [0x008CBAE0], edx
                        c.eax = c.edx;  // 006D8A7F mov eax, edx
                        return Ret(c);  // 006D8A81 ret
                    }
                    if (c.eax <= 0x948F8C08u) {  // 006D8A87 jnbe 0x006D8AEC
                        if (c.eax != 0x948F8C08u) {  // 006D8A89 jz 0x006D8AD2
                            if (c.eax != 0x909F8C4Fu) {  // 006D8A90 jz 0x006D8AB7
                                if (c.eax != 0x91F180B9u) goto loc_006D8FB8;  // 006D8A97 jnz 0x006D8FB8
                                if (c.ecx != 0) {  // 006D8A9F jz 0x006D8AAE
                                    c.eax = R32(0x8CBB1Cu);  // 006D8AA1 mov eax, [0x008CBB1C]
                                    W32(c.ecx, c.eax);  // 006D8AA6 mov [ecx], eax
                                    c.eax = R32(0x8CBB1Cu);  // 006D8AA8 mov eax, [0x008CBB1C]
                                    return Ret(c);  // 006D8AAD ret
                                }
                                W32(0x8CBB1Cu, c.edx);  // 006D8AAE mov [0x008CBB1C], edx
                                c.eax = c.edx;  // 006D8AB4 mov eax, edx
                                return Ret(c);  // 006D8AB6 ret
                            }
                            if (c.ecx != 0) {  // 006D8AB9 jz 0x006D8AC9
                                c.edx = R32(0x8CBAC8u);  // 006D8ABB mov edx, [0x008CBAC8]
                                W32(c.ecx, c.edx);  // 006D8AC1 mov [ecx], edx
                                c.eax = R32(0x8CBAC8u);  // 006D8AC3 mov eax, [0x008CBAC8]
                                return Ret(c);  // 006D8AC8 ret
                            }
                            W32(0x8CBAC8u, c.edx);  // 006D8AC9 mov [0x008CBAC8], edx
                            c.eax = c.edx;  // 006D8ACF mov eax, edx
                            return Ret(c);  // 006D8AD1 ret
                        }
                        if (c.ecx != 0) {  // 006D8AD4 jz 0x006D8AE3
                            c.eax = R32(0x8CBB7Cu);  // 006D8AD6 mov eax, [0x008CBB7C]
                            W32(c.ecx, c.eax);  // 006D8ADB mov [ecx], eax
                            c.eax = R32(0x8CBB7Cu);  // 006D8ADD mov eax, [0x008CBB7C]
                            return Ret(c);  // 006D8AE2 ret
                        }
                        W32(0x8CBB7Cu, c.edx);  // 006D8AE3 mov [0x008CBB7C], edx
                        c.eax = c.edx;  // 006D8AE9 mov eax, edx
                        return Ret(c);  // 006D8AEB ret
                    }
                    if (c.eax != 0x948F8C16u) {  // 006D8AF1 jz 0x006D8B19
                        if (c.eax != 0x94CFE0D8u) goto loc_006D8FB8;  // 006D8AF8 jnz 0x006D8FB8
                        if (c.ecx != 0) {  // 006D8B00 jz 0x006D8B10
                            c.edx = R32(0x8CBC3Cu);  // 006D8B02 mov edx, [0x008CBC3C]
                            W32(c.ecx, c.edx);  // 006D8B08 mov [ecx], edx
                            c.eax = R32(0x8CBC3Cu);  // 006D8B0A mov eax, [0x008CBC3C]
                            return Ret(c);  // 006D8B0F ret
                        }
                        W32(0x8CBC3Cu, c.edx);  // 006D8B10 mov [0x008CBC3C], edx
                        c.eax = c.edx;  // 006D8B16 mov eax, edx
                        return Ret(c);  // 006D8B18 ret
                    }
                    if (c.ecx != 0) {  // 006D8B1B jz 0x006D8B2A
                        c.eax = R32(0x8CBBACu);  // 006D8B1D mov eax, [0x008CBBAC]
                        W32(c.ecx, c.eax);  // 006D8B22 mov [ecx], eax
                        c.eax = R32(0x8CBBACu);  // 006D8B24 mov eax, [0x008CBBAC]
                        return Ret(c);  // 006D8B29 ret
                    }
                    W32(0x8CBBACu, c.edx);  // 006D8B2A mov [0x008CBBAC], edx
                    c.eax = c.edx;  // 006D8B30 mov eax, edx
                    return Ret(c);  // 006D8B32 ret
                }
                if (c.ecx != 0) {  // 006D8B35 jz 0x006D8B45
                    c.edx = R32(0x8CBC48u);  // 006D8B37 mov edx, [0x008CBC48]
                    W32(c.ecx, c.edx);  // 006D8B3D mov [ecx], edx
                    c.eax = R32(0x8CBC48u);  // 006D8B3F mov eax, [0x008CBC48]
                    return Ret(c);  // 006D8B44 ret
                }
                W32(0x8CBC48u, c.edx);  // 006D8B45 mov [0x008CBC48], edx
                c.eax = c.edx;  // 006D8B4B mov eax, edx
                return Ret(c);  // 006D8B4D ret
            }
            if (c.eax <= 0xA9B0C687u) {  // 006D8B53 jnbe 0x006D8C2B
                if (c.eax != 0xA9B0C687u) {  // 006D8B59 jz 0x006D8C10
                    if (c.eax <= 0xA49B95DFu) {  // 006D8B64 jnbe 0x006D8BC9
                        if (c.eax != 0xA49B95DFu) {  // 006D8B66 jz 0x006D8BAF
                            if (c.eax != 0x9D24AFBAu) {  // 006D8B6D jz 0x006D8B94
                                if (c.eax != 0xA1DA04FCu) goto loc_006D8FB8;  // 006D8B74 jnz 0x006D8FB8
                                if (c.ecx != 0) {  // 006D8B7C jz 0x006D8B8B
                                    c.eax = R32(0x8CBC54u);  // 006D8B7E mov eax, [0x008CBC54]
                                    W32(c.ecx, c.eax);  // 006D8B83 mov [ecx], eax
                                    c.eax = R32(0x8CBC54u);  // 006D8B85 mov eax, [0x008CBC54]
                                    return Ret(c);  // 006D8B8A ret
                                }
                                W32(0x8CBC54u, c.edx);  // 006D8B8B mov [0x008CBC54], edx
                                c.eax = c.edx;  // 006D8B91 mov eax, edx
                                return Ret(c);  // 006D8B93 ret
                            }
                            if (c.ecx != 0) {  // 006D8B96 jz 0x006D8BA6
                                c.edx = R32(0x8CBDBCu);  // 006D8B98 mov edx, [0x008CBDBC]
                                W32(c.ecx, c.edx);  // 006D8B9E mov [ecx], edx
                                c.eax = R32(0x8CBDBCu);  // 006D8BA0 mov eax, [0x008CBDBC]
                                return Ret(c);  // 006D8BA5 ret
                            }
                            W32(0x8CBDBCu, c.edx);  // 006D8BA6 mov [0x008CBDBC], edx
                            c.eax = c.edx;  // 006D8BAC mov eax, edx
                            return Ret(c);  // 006D8BAE ret
                        }
                        if (c.ecx != 0) {  // 006D8BB1 jz 0x006D8BC0
                            c.eax = R32(0x8CBA2Cu);  // 006D8BB3 mov eax, [0x008CBA2C]
                            W32(c.ecx, c.eax);  // 006D8BB8 mov [ecx], eax
                            c.eax = R32(0x8CBA2Cu);  // 006D8BBA mov eax, [0x008CBA2C]
                            return Ret(c);  // 006D8BBF ret
                        }
                        W32(0x8CBA2Cu, c.edx);  // 006D8BC0 mov [0x008CBA2C], edx
                        c.eax = c.edx;  // 006D8BC6 mov eax, edx
                        return Ret(c);  // 006D8BC8 ret
                    }
                    if (c.eax != 0xA63402C6u) {  // 006D8BCE jz 0x006D8BF6
                        if (c.eax != 0xA7D36D69u) goto loc_006D8FB8;  // 006D8BD5 jnz 0x006D8FB8
                        if (c.ecx != 0) {  // 006D8BDD jz 0x006D8BED
                            c.edx = R32(0x8CBCA8u);  // 006D8BDF mov edx, [0x008CBCA8]
                            W32(c.ecx, c.edx);  // 006D8BE5 mov [ecx], edx
                            c.eax = R32(0x8CBCA8u);  // 006D8BE7 mov eax, [0x008CBCA8]
                            return Ret(c);  // 006D8BEC ret
                        }
                        W32(0x8CBCA8u, c.edx);  // 006D8BED mov [0x008CBCA8], edx
                        c.eax = c.edx;  // 006D8BF3 mov eax, edx
                        return Ret(c);  // 006D8BF5 ret
                    }
                    if (c.ecx != 0) {  // 006D8BF8 jz 0x006D8C07
                        c.eax = R32(0x8CBD50u);  // 006D8BFA mov eax, [0x008CBD50]
                        W32(c.ecx, c.eax);  // 006D8BFF mov [ecx], eax
                        c.eax = R32(0x8CBD50u);  // 006D8C01 mov eax, [0x008CBD50]
                        return Ret(c);  // 006D8C06 ret
                    }
                    W32(0x8CBD50u, c.edx);  // 006D8C07 mov [0x008CBD50], edx
                    c.eax = c.edx;  // 006D8C0D mov eax, edx
                    return Ret(c);  // 006D8C0F ret
                }
                if (c.ecx != 0) {  // 006D8C12 jz 0x006D8C22
                    c.edx = R32(0x8CBD14u);  // 006D8C14 mov edx, [0x008CBD14]
                    W32(c.ecx, c.edx);  // 006D8C1A mov [ecx], edx
                    c.eax = R32(0x8CBD14u);  // 006D8C1C mov eax, [0x008CBD14]
                    return Ret(c);  // 006D8C21 ret
                }
                W32(0x8CBD14u, c.edx);  // 006D8C22 mov [0x008CBD14], edx
                c.eax = c.edx;  // 006D8C28 mov eax, edx
                return Ret(c);  // 006D8C2A ret
            }
            if (c.eax <= 0xAD46D412u) {  // 006D8C30 jnbe 0x006D8C95
                if (c.eax != 0xAD46D412u) {  // 006D8C32 jz 0x006D8C7B
                    if (c.eax != 0xA9B0C699u) {  // 006D8C39 jz 0x006D8C60
                        if (c.eax != 0xA9C00901u) goto loc_006D8FB8;  // 006D8C40 jnz 0x006D8FB8
                        if (c.ecx != 0) {  // 006D8C48 jz 0x006D8C57
                            c.eax = R32(0x8CBCE4u);  // 006D8C4A mov eax, [0x008CBCE4]
                            W32(c.ecx, c.eax);  // 006D8C4F mov [ecx], eax
                            c.eax = R32(0x8CBCE4u);  // 006D8C51 mov eax, [0x008CBCE4]
                            return Ret(c);  // 006D8C56 ret
                        }
                        W32(0x8CBCE4u, c.edx);  // 006D8C57 mov [0x008CBCE4], edx
                        c.eax = c.edx;  // 006D8C5D mov eax, edx
                        return Ret(c);  // 006D8C5F ret
                    }
                    if (c.ecx != 0) {  // 006D8C62 jz 0x006D8C72
                        c.edx = R32(0x8CBCF0u);  // 006D8C64 mov edx, [0x008CBCF0]
                        W32(c.ecx, c.edx);  // 006D8C6A mov [ecx], edx
                        c.eax = R32(0x8CBCF0u);  // 006D8C6C mov eax, [0x008CBCF0]
                        return Ret(c);  // 006D8C71 ret
                    }
                    W32(0x8CBCF0u, c.edx);  // 006D8C72 mov [0x008CBCF0], edx
                    c.eax = c.edx;  // 006D8C78 mov eax, edx
                    return Ret(c);  // 006D8C7A ret
                }
                if (c.ecx != 0) {  // 006D8C7D jz 0x006D8C8C
                    c.eax = R32(0x8CBC0Cu);  // 006D8C7F mov eax, [0x008CBC0C]
                    W32(c.ecx, c.eax);  // 006D8C84 mov [ecx], eax
                    c.eax = R32(0x8CBC0Cu);  // 006D8C86 mov eax, [0x008CBC0C]
                    return Ret(c);  // 006D8C8B ret
                }
                W32(0x8CBC0Cu, c.edx);  // 006D8C8C mov [0x008CBC0C], edx
                c.eax = c.edx;  // 006D8C92 mov eax, edx
                return Ret(c);  // 006D8C94 ret
            }
            if (c.eax != 0xB4C60B2Du) goto loc_006D8FB8;  // 006D8C9A jnz 0x006D8FB8
            if (c.ecx != 0) {  // 006D8CA2 jz 0x006D8CB2
                c.edx = R32(0x8CBE04u);  // 006D8CA4 mov edx, [0x008CBE04]
                W32(c.ecx, c.edx);  // 006D8CAA mov [ecx], edx
                c.eax = R32(0x8CBE04u);  // 006D8CAC mov eax, [0x008CBE04]
                return Ret(c);  // 006D8CB1 ret
            }
            W32(0x8CBE04u, c.edx);  // 006D8CB2 mov [0x008CBE04], edx
            c.eax = c.edx;  // 006D8CB8 mov eax, edx
            return Ret(c);  // 006D8CBA ret
        }
        if (c.ecx != 0) {  // 006D8CBD jz 0x006D8CCC
            c.eax = R32(0x8CBBE8u);  // 006D8CBF mov eax, [0x008CBBE8]
            W32(c.ecx, c.eax);  // 006D8CC4 mov [ecx], eax
            c.eax = R32(0x8CBBE8u);  // 006D8CC6 mov eax, [0x008CBBE8]
            return Ret(c);  // 006D8CCB ret
        }
        W32(0x8CBBE8u, c.edx);  // 006D8CCC mov [0x008CBBE8], edx
        c.eax = c.edx;  // 006D8CD2 mov eax, edx
        return Ret(c);  // 006D8CD4 ret
    }
    if (c.eax <= 0xC605F893u) {  // 006D8CDA jnbe 0x006D8E6E
        if (c.eax != 0xC605F893u) {  // 006D8CE0 jz 0x006D8E53
            if (c.eax <= 0xC31A13E8u) {  // 006D8CEB jnbe 0x006D8DC3
                if (c.eax != 0xC31A13E8u) {  // 006D8CF1 jz 0x006D8DA9
                    if (c.eax <= 0xC05D7A2Cu) {  // 006D8CFC jnbe 0x006D8D62
                        if (c.eax != 0xC05D7A2Cu) {  // 006D8CFE jz 0x006D8D47
                            if (c.eax != 0xB8C47214u) {  // 006D8D05 jz 0x006D8D2D
                                if (c.eax != 0xBFD0402Cu) goto loc_006D8FB8;  // 006D8D0C jnz 0x006D8FB8
                                if (c.ecx != 0) {  // 006D8D14 jz 0x006D8D24
                                    c.edx = R32(0x8CBA8Cu);  // 006D8D16 mov edx, [0x008CBA8C]
                                    W32(c.ecx, c.edx);  // 006D8D1C mov [ecx], edx
                                    c.eax = R32(0x8CBA8Cu);  // 006D8D1E mov eax, [0x008CBA8C]
                                    return Ret(c);  // 006D8D23 ret
                                }
                                W32(0x8CBA8Cu, c.edx);  // 006D8D24 mov [0x008CBA8C], edx
                                c.eax = c.edx;  // 006D8D2A mov eax, edx
                                return Ret(c);  // 006D8D2C ret
                            }
                            if (c.ecx != 0) {  // 006D8D2F jz 0x006D8D3E
                                c.eax = R32(0x8CBD80u);  // 006D8D31 mov eax, [0x008CBD80]
                                W32(c.ecx, c.eax);  // 006D8D36 mov [ecx], eax
                                c.eax = R32(0x8CBD80u);  // 006D8D38 mov eax, [0x008CBD80]
                                return Ret(c);  // 006D8D3D ret
                            }
                            W32(0x8CBD80u, c.edx);  // 006D8D3E mov [0x008CBD80], edx
                            c.eax = c.edx;  // 006D8D44 mov eax, edx
                            return Ret(c);  // 006D8D46 ret
                        }
                        if (c.ecx != 0) {  // 006D8D49 jz 0x006D8D59
                            c.edx = R32(0x8CBB34u);  // 006D8D4B mov edx, [0x008CBB34]
                            W32(c.ecx, c.edx);  // 006D8D51 mov [ecx], edx
                            c.eax = R32(0x8CBB34u);  // 006D8D53 mov eax, [0x008CBB34]
                            return Ret(c);  // 006D8D58 ret
                        }
                        W32(0x8CBB34u, c.edx);  // 006D8D59 mov [0x008CBB34], edx
                        c.eax = c.edx;  // 006D8D5F mov eax, edx
                        return Ret(c);  // 006D8D61 ret
                    }
                    if (c.eax != 0xC09F09C9u) {  // 006D8D67 jz 0x006D8D8E
                        if (c.eax != 0xC200C2B8u) goto loc_006D8FB8;  // 006D8D6E jnz 0x006D8FB8
                        if (c.ecx != 0) {  // 006D8D76 jz 0x006D8D85
                            c.eax = R32(0x8CBDF8u);  // 006D8D78 mov eax, [0x008CBDF8]
                            W32(c.ecx, c.eax);  // 006D8D7D mov [ecx], eax
                            c.eax = R32(0x8CBDF8u);  // 006D8D7F mov eax, [0x008CBDF8]
                            return Ret(c);  // 006D8D84 ret
                        }
                        W32(0x8CBDF8u, c.edx);  // 006D8D85 mov [0x008CBDF8], edx
                        c.eax = c.edx;  // 006D8D8B mov eax, edx
                        return Ret(c);  // 006D8D8D ret
                    }
                    if (c.ecx != 0) {  // 006D8D90 jz 0x006D8DA0
                        c.edx = R32(0x8CBB70u);  // 006D8D92 mov edx, [0x008CBB70]
                        W32(c.ecx, c.edx);  // 006D8D98 mov [ecx], edx
                        c.eax = R32(0x8CBB70u);  // 006D8D9A mov eax, [0x008CBB70]
                        return Ret(c);  // 006D8D9F ret
                    }
                    W32(0x8CBB70u, c.edx);  // 006D8DA0 mov [0x008CBB70], edx
                    c.eax = c.edx;  // 006D8DA6 mov eax, edx
                    return Ret(c);  // 006D8DA8 ret
                }
                if (c.ecx != 0) {  // 006D8DAB jz 0x006D8DBA
                    c.eax = R32(0x8CBD20u);  // 006D8DAD mov eax, [0x008CBD20]
                    W32(c.ecx, c.eax);  // 006D8DB2 mov [ecx], eax
                    c.eax = R32(0x8CBD20u);  // 006D8DB4 mov eax, [0x008CBD20]
                    return Ret(c);  // 006D8DB9 ret
                }
                W32(0x8CBD20u, c.edx);  // 006D8DBA mov [0x008CBD20], edx
                c.eax = c.edx;  // 006D8DC0 mov eax, edx
                return Ret(c);  // 006D8DC2 ret
            }
            if (c.eax <= 0xC6009863u) {  // 006D8DC8 jnbe 0x006D8E2E
                if (c.eax != 0xC6009863u) {  // 006D8DCA jz 0x006D8E13
                    if (c.eax != 0xC31A6BE8u) {  // 006D8DD1 jz 0x006D8DF9
                        if (c.eax != 0xC34BB24Eu) goto loc_006D8FB8;  // 006D8DD8 jnz 0x006D8FB8
                        if (c.ecx != 0) {  // 006D8DE0 jz 0x006D8DF0
                            c.edx = R32(0x8CBA20u);  // 006D8DE2 mov edx, [0x008CBA20]
                            W32(c.ecx, c.edx);  // 006D8DE8 mov [ecx], edx
                            c.eax = R32(0x8CBA20u);  // 006D8DEA mov eax, [0x008CBA20]
                            return Ret(c);  // 006D8DEF ret
                        }
                        W32(0x8CBA20u, c.edx);  // 006D8DF0 mov [0x008CBA20], edx
                        c.eax = c.edx;  // 006D8DF6 mov eax, edx
                        return Ret(c);  // 006D8DF8 ret
                    }
                    if (c.ecx != 0) {  // 006D8DFB jz 0x006D8E0A
                        c.eax = R32(0x8CBCFCu);  // 006D8DFD mov eax, [0x008CBCFC]
                        W32(c.ecx, c.eax);  // 006D8E02 mov [ecx], eax
                        c.eax = R32(0x8CBCFCu);  // 006D8E04 mov eax, [0x008CBCFC]
                        return Ret(c);  // 006D8E09 ret
                    }
                    W32(0x8CBCFCu, c.edx);  // 006D8E0A mov [0x008CBCFC], edx
                    c.eax = c.edx;  // 006D8E10 mov eax, edx
                    return Ret(c);  // 006D8E12 ret
                }
                if (c.ecx != 0) {  // 006D8E15 jz 0x006D8E25
                    c.edx = R32(0x8CBB4Cu);  // 006D8E17 mov edx, [0x008CBB4C]
                    W32(c.ecx, c.edx);  // 006D8E1D mov [ecx], edx
                    c.eax = R32(0x8CBB4Cu);  // 006D8E1F mov eax, [0x008CBB4C]
                    return Ret(c);  // 006D8E24 ret
                }
                W32(0x8CBB4Cu, c.edx);  // 006D8E25 mov [0x008CBB4C], edx
                c.eax = c.edx;  // 006D8E2B mov eax, edx
                return Ret(c);  // 006D8E2D ret
            }
            if (c.eax != 0xC602EB09u) goto loc_006D8FB8;  // 006D8E33 jnz 0x006D8FB8
            if (c.ecx != 0) {  // 006D8E3B jz 0x006D8E4A
                c.eax = R32(0x8CBB28u);  // 006D8E3D mov eax, [0x008CBB28]
                W32(c.ecx, c.eax);  // 006D8E42 mov [ecx], eax
                c.eax = R32(0x8CBB28u);  // 006D8E44 mov eax, [0x008CBB28]
                return Ret(c);  // 006D8E49 ret
            }
            W32(0x8CBB28u, c.edx);  // 006D8E4A mov [0x008CBB28], edx
            c.eax = c.edx;  // 006D8E50 mov eax, edx
            return Ret(c);  // 006D8E52 ret
        }
        if (c.ecx != 0) {  // 006D8E55 jz 0x006D8E65
            c.edx = R32(0x8CBB94u);  // 006D8E57 mov edx, [0x008CBB94]
            W32(c.ecx, c.edx);  // 006D8E5D mov [ecx], edx
            c.eax = R32(0x8CBB94u);  // 006D8E5F mov eax, [0x008CBB94]
            return Ret(c);  // 006D8E64 ret
        }
        W32(0x8CBB94u, c.edx);  // 006D8E65 mov [0x008CBB94], edx
        c.eax = c.edx;  // 006D8E6B mov eax, edx
        return Ret(c);  // 006D8E6D ret
    }
    if (c.eax <= 0xEBB1AEF5u) {  // 006D8E73 jnbe 0x006D8F4B
        if (c.eax != 0xEBB1AEF5u) {  // 006D8E79 jz 0x006D8F30
            if (c.eax <= 0xDC84FCBAu) {  // 006D8E84 jnbe 0x006D8EE9
                if (c.eax != 0xDC84FCBAu) {  // 006D8E86 jz 0x006D8ECF
                    if (c.eax != 0xC60AF893u) {  // 006D8E8D jz 0x006D8EB4
                        if (c.eax != 0xDC8484BAu) goto loc_006D8FB8;  // 006D8E94 jnz 0x006D8FB8
                        if (c.ecx != 0) {  // 006D8E9C jz 0x006D8EAB
                            c.eax = R32(0x8CBAD4u);  // 006D8E9E mov eax, [0x008CBAD4]
                            W32(c.ecx, c.eax);  // 006D8EA3 mov [ecx], eax
                            c.eax = R32(0x8CBAD4u);  // 006D8EA5 mov eax, [0x008CBAD4]
                            return Ret(c);  // 006D8EAA ret
                        }
                        W32(0x8CBAD4u, c.edx);  // 006D8EAB mov [0x008CBAD4], edx
                        c.eax = c.edx;  // 006D8EB1 mov eax, edx
                        return Ret(c);  // 006D8EB3 ret
                    }
                    if (c.ecx != 0) {  // 006D8EB6 jz 0x006D8EC6
                        c.edx = R32(0x8CBBC4u);  // 006D8EB8 mov edx, [0x008CBBC4]
                        W32(c.ecx, c.edx);  // 006D8EBE mov [ecx], edx
                        c.eax = R32(0x8CBBC4u);  // 006D8EC0 mov eax, [0x008CBBC4]
                        return Ret(c);  // 006D8EC5 ret
                    }
                    W32(0x8CBBC4u, c.edx);  // 006D8EC6 mov [0x008CBBC4], edx
                    c.eax = c.edx;  // 006D8ECC mov eax, edx
                    return Ret(c);  // 006D8ECE ret
                }
                if (c.ecx != 0) {  // 006D8ED1 jz 0x006D8EE0
                    c.eax = R32(0x8CBABCu);  // 006D8ED3 mov eax, [0x008CBABC]
                    W32(c.ecx, c.eax);  // 006D8ED8 mov [ecx], eax
                    c.eax = R32(0x8CBABCu);  // 006D8EDA mov eax, [0x008CBABC]
                    return Ret(c);  // 006D8EDF ret
                }
                W32(0x8CBABCu, c.edx);  // 006D8EE0 mov [0x008CBABC], edx
                c.eax = c.edx;  // 006D8EE6 mov eax, edx
                return Ret(c);  // 006D8EE8 ret
            }
            if (c.eax != 0xDF3DBDCBu) {  // 006D8EEE jz 0x006D8F16
                if (c.eax != 0xE4937CFFu) goto loc_006D8FB8;  // 006D8EF5 jnz 0x006D8FB8
                if (c.ecx != 0) {  // 006D8EFD jz 0x006D8F0D
                    c.edx = R32(0x8CBA14u);  // 006D8EFF mov edx, [0x008CBA14]
                    W32(c.ecx, c.edx);  // 006D8F05 mov [ecx], edx
                    c.eax = R32(0x8CBA14u);  // 006D8F07 mov eax, [0x008CBA14]
                    return Ret(c);  // 006D8F0C ret
                }
                W32(0x8CBA14u, c.edx);  // 006D8F0D mov [0x008CBA14], edx
                c.eax = c.edx;  // 006D8F13 mov eax, edx
                return Ret(c);  // 006D8F15 ret
            }
            if (c.ecx != 0) {  // 006D8F18 jz 0x006D8F27
                c.eax = R32(0x8CBAECu);  // 006D8F1A mov eax, [0x008CBAEC]
                W32(c.ecx, c.eax);  // 006D8F1F mov [ecx], eax
                c.eax = R32(0x8CBAECu);  // 006D8F21 mov eax, [0x008CBAEC]
                return Ret(c);  // 006D8F26 ret
            }
            W32(0x8CBAECu, c.edx);  // 006D8F27 mov [0x008CBAEC], edx
            c.eax = c.edx;  // 006D8F2D mov eax, edx
            return Ret(c);  // 006D8F2F ret
        }
        if (c.ecx != 0) {  // 006D8F32 jz 0x006D8F42
            c.edx = R32(0x8CBDE0u);  // 006D8F34 mov edx, [0x008CBDE0]
            W32(c.ecx, c.edx);  // 006D8F3A mov [ecx], edx
            c.eax = R32(0x8CBDE0u);  // 006D8F3C mov eax, [0x008CBDE0]
            return Ret(c);  // 006D8F41 ret
        }
        W32(0x8CBDE0u, c.edx);  // 006D8F42 mov [0x008CBDE0], edx
        c.eax = c.edx;  // 006D8F48 mov eax, edx
        return Ret(c);  // 006D8F4A ret
    }
    if (c.eax <= 0xF1198F58u) {  // 006D8F50 jnbe 0x006D8FB1
        if (c.eax != 0xF1198F58u) {  // 006D8F52 jz 0x006D8F97
            if (c.eax != 0xF1119CC2u) {  // 006D8F59 jz 0x006D8F7C
                if (c.eax != 0xF113EFA8u) goto loc_006D8FB8;  // 006D8F60 jnz 0x006D8FB8
                if (c.ecx != 0) {  // 006D8F64 jz 0x006D8F73
                    c.eax = R32(0x8CBC78u);  // 006D8F66 mov eax, [0x008CBC78]
                    W32(c.ecx, c.eax);  // 006D8F6B mov [ecx], eax
                    c.eax = R32(0x8CBC78u);  // 006D8F6D mov eax, [0x008CBC78]
                    return Ret(c);  // 006D8F72 ret
                }
                W32(0x8CBC78u, c.edx);  // 006D8F73 mov [0x008CBC78], edx
                c.eax = c.edx;  // 006D8F79 mov eax, edx
                return Ret(c);  // 006D8F7B ret
            }
            if (c.ecx != 0) {  // 006D8F7E jz 0x006D8F8E
                c.edx = R32(0x8CBC60u);  // 006D8F80 mov edx, [0x008CBC60]
                W32(c.ecx, c.edx);  // 006D8F86 mov [ecx], edx
                c.eax = R32(0x8CBC60u);  // 006D8F88 mov eax, [0x008CBC60]
                return Ret(c);  // 006D8F8D ret
            }
            W32(0x8CBC60u, c.edx);  // 006D8F8E mov [0x008CBC60], edx
            c.eax = c.edx;  // 006D8F94 mov eax, edx
            return Ret(c);  // 006D8F96 ret
        }
        if (c.ecx != 0) {  // 006D8F99 jz 0x006D8FA8
            c.eax = R32(0x8CBCC0u);  // 006D8F9B mov eax, [0x008CBCC0]
            W32(c.ecx, c.eax);  // 006D8FA0 mov [ecx], eax
            c.eax = R32(0x8CBCC0u);  // 006D8FA2 mov eax, [0x008CBCC0]
            return Ret(c);  // 006D8FA7 ret
        }
        W32(0x8CBCC0u, c.edx);  // 006D8FA8 mov [0x008CBCC0], edx
        c.eax = c.edx;  // 006D8FAE mov eax, edx
        return Ret(c);  // 006D8FB0 ret
    }
    if (c.eax == 0xF7D5CA5Du) goto loc_006D8FBB;  // 006D8FB6 jz 0x006D8FBB
loc_006D8FB8:
    c.eax = 0u;  // 006D8FB8 xor eax, eax
    return Ret(c);  // 006D8FBA ret
loc_006D8FBB:
    if (c.ecx != 0) {  // 006D8FBD jz 0x006D8FCD
        c.edx = R32(0x8CBC90u);  // 006D8FBF mov edx, [0x008CBC90]
        W32(c.ecx, c.edx);  // 006D8FC5 mov [ecx], edx
        c.eax = R32(0x8CBC90u);  // 006D8FC7 mov eax, [0x008CBC90]
        return Ret(c);  // 006D8FCC ret
    }
    W32(0x8CBC90u, c.edx);  // 006D8FCD mov [0x008CBC90], edx
    c.eax = c.edx;  // 006D8FD3 mov eax, edx
    return Ret(c);  // 006D8FD5 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(006D82E0) { decomp::exact::LevelScript_mons1_AnimHandles_generic_human(ctx); }
