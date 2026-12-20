// script / TUNISIA mission section, agent 1 round 71: tunisia level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// LevelScript_tunisia_AnimHandles_generic_human (004B9540): the animation handle for a hash (a search tree of compares)
void LevelScript_tunisia_AnimHandles_generic_human(X86Context& c) {
    if (c.eax <= 0x7CD31C15u) {  // 004B9545 jnbe 0x004B9C06
        if (c.eax != 0x7CD31C15u) {  // 004B954B jz 0x004B9BEC
            if (c.eax <= 0x2DC3AE4Bu) {  // 004B9556 jnbe 0x004B98C5
                if (c.eax != 0x2DC3AE4Bu) {  // 004B955C jz 0x004B98AA
                    if (c.eax <= 0x19C9F2DFu) {  // 004B9567 jnbe 0x004B971C
                        if (c.eax != 0x19C9F2DFu) {  // 004B956D jz 0x004B9701
                            if (c.eax <= 0xEE3F8E4u) {  // 004B9578 jnbe 0x004B9650
                                if (c.eax != 0xEE3F8E4u) {  // 004B957E jz 0x004B9635
                                    if (c.eax <= 0xEE378E4u) {  // 004B9589 jnbe 0x004B95EE
                                        if (c.eax != 0xEE378E4u) {  // 004B958B jz 0x004B95D4
                                            if (c.eax != 0x44FF5EAu) {  // 004B9592 jz 0x004B95B9
                                                if (c.eax != 0xEE358E4u) goto loc_004BA27F;  // 004B9599 jnz 0x004BA27F
                                                if (c.ecx != 0) {  // 004B95A1 jz 0x004B95B0
                                                    c.eax = R32(0x8C743Cu);  // 004B95A3 mov eax, [0x008C743C]
                                                    W32(c.ecx, c.eax);  // 004B95A8 mov [ecx], eax
                                                    c.eax = R32(0x8C743Cu);  // 004B95AA mov eax, [0x008C743C]
                                                    return Ret(c);  // 004B95AF ret
                                                }
                                                W32(0x8C743Cu, c.edx);  // 004B95B0 mov [0x008C743C], edx
                                                c.eax = c.edx;  // 004B95B6 mov eax, edx
                                                return Ret(c);  // 004B95B8 ret
                                            }
                                            if (c.ecx != 0) {  // 004B95BB jz 0x004B95CB
                                                c.edx = R32(0x8C7244u);  // 004B95BD mov edx, [0x008C7244]
                                                W32(c.ecx, c.edx);  // 004B95C3 mov [ecx], edx
                                                c.eax = R32(0x8C7244u);  // 004B95C5 mov eax, [0x008C7244]
                                                return Ret(c);  // 004B95CA ret
                                            }
                                            W32(0x8C7244u, c.edx);  // 004B95CB mov [0x008C7244], edx
                                            c.eax = c.edx;  // 004B95D1 mov eax, edx
                                            return Ret(c);  // 004B95D3 ret
                                        }
                                        if (c.ecx != 0) {  // 004B95D6 jz 0x004B95E5
                                            c.eax = R32(0x8C74F0u);  // 004B95D8 mov eax, [0x008C74F0]
                                            W32(c.ecx, c.eax);  // 004B95DD mov [ecx], eax
                                            c.eax = R32(0x8C74F0u);  // 004B95DF mov eax, [0x008C74F0]
                                            return Ret(c);  // 004B95E4 ret
                                        }
                                        W32(0x8C74F0u, c.edx);  // 004B95E5 mov [0x008C74F0], edx
                                        c.eax = c.edx;  // 004B95EB mov eax, edx
                                        return Ret(c);  // 004B95ED ret
                                    }
                                    if (c.eax != 0xEE398E4u) {  // 004B95F3 jz 0x004B961B
                                        if (c.eax != 0xEE3B8E4u) goto loc_004BA27F;  // 004B95FA jnz 0x004BA27F
                                        if (c.ecx != 0) {  // 004B9602 jz 0x004B9612
                                            c.edx = R32(0x8C7388u);  // 004B9604 mov edx, [0x008C7388]
                                            W32(c.ecx, c.edx);  // 004B960A mov [ecx], edx
                                            c.eax = R32(0x8C7388u);  // 004B960C mov eax, [0x008C7388]
                                            return Ret(c);  // 004B9611 ret
                                        }
                                        W32(0x8C7388u, c.edx);  // 004B9612 mov [0x008C7388], edx
                                        c.eax = c.edx;  // 004B9618 mov eax, edx
                                        return Ret(c);  // 004B961A ret
                                    }
                                    if (c.ecx != 0) {  // 004B961D jz 0x004B962C
                                        c.eax = R32(0x8C72D4u);  // 004B961F mov eax, [0x008C72D4]
                                        W32(c.ecx, c.eax);  // 004B9624 mov [ecx], eax
                                        c.eax = R32(0x8C72D4u);  // 004B9626 mov eax, [0x008C72D4]
                                        return Ret(c);  // 004B962B ret
                                    }
                                    W32(0x8C72D4u, c.edx);  // 004B962C mov [0x008C72D4], edx
                                    c.eax = c.edx;  // 004B9632 mov eax, edx
                                    return Ret(c);  // 004B9634 ret
                                }
                                if (c.ecx != 0) {  // 004B9637 jz 0x004B9647
                                    c.edx = R32(0x8C7220u);  // 004B9639 mov edx, [0x008C7220]
                                    W32(c.ecx, c.edx);  // 004B963F mov [ecx], edx
                                    c.eax = R32(0x8C7220u);  // 004B9641 mov eax, [0x008C7220]
                                    return Ret(c);  // 004B9646 ret
                                }
                                W32(0x8C7220u, c.edx);  // 004B9647 mov [0x008C7220], edx
                                c.eax = c.edx;  // 004B964D mov eax, edx
                                return Ret(c);  // 004B964F ret
                            }
                            if (c.eax <= 0x18110BACu) {  // 004B9655 jnbe 0x004B96BA
                                if (c.eax != 0x18110BACu) {  // 004B9657 jz 0x004B96A0
                                    if (c.eax != 0xFAAD04Au) {  // 004B965E jz 0x004B9685
                                        if (c.eax != 0x11466966u) goto loc_004BA27F;  // 004B9665 jnz 0x004BA27F
                                        if (c.ecx != 0) {  // 004B966D jz 0x004B967C
                                            c.eax = R32(0x8C7178u);  // 004B966F mov eax, [0x008C7178]
                                            W32(c.ecx, c.eax);  // 004B9674 mov [ecx], eax
                                            c.eax = R32(0x8C7178u);  // 004B9676 mov eax, [0x008C7178]
                                            return Ret(c);  // 004B967B ret
                                        }
                                        W32(0x8C7178u, c.edx);  // 004B967C mov [0x008C7178], edx
                                        c.eax = c.edx;  // 004B9682 mov eax, edx
                                        return Ret(c);  // 004B9684 ret
                                    }
                                    if (c.ecx != 0) {  // 004B9687 jz 0x004B9697
                                        c.edx = R32(0x8C7304u);  // 004B9689 mov edx, [0x008C7304]
                                        W32(c.ecx, c.edx);  // 004B968F mov [ecx], edx
                                        c.eax = R32(0x8C7304u);  // 004B9691 mov eax, [0x008C7304]
                                        return Ret(c);  // 004B9696 ret
                                    }
                                    W32(0x8C7304u, c.edx);  // 004B9697 mov [0x008C7304], edx
                                    c.eax = c.edx;  // 004B969D mov eax, edx
                                    return Ret(c);  // 004B969F ret
                                }
                                if (c.ecx != 0) {  // 004B96A2 jz 0x004B96B1
                                    c.eax = R32(0x8C7394u);  // 004B96A4 mov eax, [0x008C7394]
                                    W32(c.ecx, c.eax);  // 004B96A9 mov [ecx], eax
                                    c.eax = R32(0x8C7394u);  // 004B96AB mov eax, [0x008C7394]
                                    return Ret(c);  // 004B96B0 ret
                                }
                                W32(0x8C7394u, c.edx);  // 004B96B1 mov [0x008C7394], edx
                                c.eax = c.edx;  // 004B96B7 mov eax, edx
                                return Ret(c);  // 004B96B9 ret
                            }
                            if (c.eax != 0x19B93D59u) {  // 004B96BF jz 0x004B96E7
                                if (c.eax != 0x19C9F2C1u) goto loc_004BA27F;  // 004B96C6 jnz 0x004BA27F
                                if (c.ecx != 0) {  // 004B96CE jz 0x004B96DE
                                    c.edx = R32(0x8C73E8u);  // 004B96D0 mov edx, [0x008C73E8]
                                    W32(c.ecx, c.edx);  // 004B96D6 mov [ecx], edx
                                    c.eax = R32(0x8C73E8u);  // 004B96D8 mov eax, [0x008C73E8]
                                    return Ret(c);  // 004B96DD ret
                                }
                                W32(0x8C73E8u, c.edx);  // 004B96DE mov [0x008C73E8], edx
                                c.eax = c.edx;  // 004B96E4 mov eax, edx
                                return Ret(c);  // 004B96E6 ret
                            }
                            if (c.ecx != 0) {  // 004B96E9 jz 0x004B96F8
                                c.eax = R32(0x8C73D0u);  // 004B96EB mov eax, [0x008C73D0]
                                W32(c.ecx, c.eax);  // 004B96F0 mov [ecx], eax
                                c.eax = R32(0x8C73D0u);  // 004B96F2 mov eax, [0x008C73D0]
                                return Ret(c);  // 004B96F7 ret
                            }
                            W32(0x8C73D0u, c.edx);  // 004B96F8 mov [0x008C73D0], edx
                            c.eax = c.edx;  // 004B96FE mov eax, edx
                            return Ret(c);  // 004B9700 ret
                        }
                        if (c.ecx != 0) {  // 004B9703 jz 0x004B9713
                            c.edx = R32(0x8C740Cu);  // 004B9705 mov edx, [0x008C740C]
                            W32(c.ecx, c.edx);  // 004B970B mov [ecx], edx
                            c.eax = R32(0x8C740Cu);  // 004B970D mov eax, [0x008C740C]
                            return Ret(c);  // 004B9712 ret
                        }
                        W32(0x8C740Cu, c.edx);  // 004B9713 mov [0x008C740C], edx
                        c.eax = c.edx;  // 004B9719 mov eax, edx
                        return Ret(c);  // 004B971B ret
                    }
                    if (c.eax <= 0x27CB0F29u) {  // 004B9721 jnbe 0x004B97F9
                        if (c.eax != 0x27CB0F29u) {  // 004B9727 jz 0x004B97DE
                            if (c.eax <= 0x27CB0829u) {  // 004B9732 jnbe 0x004B9797
                                if (c.eax != 0x27CB0829u) {  // 004B9734 jz 0x004B977D
                                    if (c.eax != 0x1FAAD04Au) {  // 004B973B jz 0x004B9762
                                        if (c.eax != 0x244FF5EAu) goto loc_004BA27F;  // 004B9742 jnz 0x004BA27F
                                        if (c.ecx != 0) {  // 004B974A jz 0x004B9759
                                            c.eax = R32(0x8C73ACu);  // 004B974C mov eax, [0x008C73AC]
                                            W32(c.ecx, c.eax);  // 004B9751 mov [ecx], eax
                                            c.eax = R32(0x8C73ACu);  // 004B9753 mov eax, [0x008C73AC]
                                            return Ret(c);  // 004B9758 ret
                                        }
                                        W32(0x8C73ACu, c.edx);  // 004B9759 mov [0x008C73AC], edx
                                        c.eax = c.edx;  // 004B975F mov eax, edx
                                        return Ret(c);  // 004B9761 ret
                                    }
                                    if (c.ecx != 0) {  // 004B9764 jz 0x004B9774
                                        c.edx = R32(0x8C73B8u);  // 004B9766 mov edx, [0x008C73B8]
                                        W32(c.ecx, c.edx);  // 004B976C mov [ecx], edx
                                        c.eax = R32(0x8C73B8u);  // 004B976E mov eax, [0x008C73B8]
                                        return Ret(c);  // 004B9773 ret
                                    }
                                    W32(0x8C73B8u, c.edx);  // 004B9774 mov [0x008C73B8], edx
                                    c.eax = c.edx;  // 004B977A mov eax, edx
                                    return Ret(c);  // 004B977C ret
                                }
                                if (c.ecx != 0) {  // 004B977F jz 0x004B978E
                                    c.eax = R32(0x8C7340u);  // 004B9781 mov eax, [0x008C7340]
                                    W32(c.ecx, c.eax);  // 004B9786 mov [ecx], eax
                                    c.eax = R32(0x8C7340u);  // 004B9788 mov eax, [0x008C7340]
                                    return Ret(c);  // 004B978D ret
                                }
                                W32(0x8C7340u, c.edx);  // 004B978E mov [0x008C7340], edx
                                c.eax = c.edx;  // 004B9794 mov eax, edx
                                return Ret(c);  // 004B9796 ret
                            }
                            if (c.eax != 0x27CB0929u) {  // 004B979C jz 0x004B97C4
                                if (c.eax != 0x27CB0B29u) goto loc_004BA27F;  // 004B97A3 jnz 0x004BA27F
                                if (c.ecx != 0) {  // 004B97AB jz 0x004B97BB
                                    c.edx = R32(0x8C728Cu);  // 004B97AD mov edx, [0x008C728C]
                                    W32(c.ecx, c.edx);  // 004B97B3 mov [ecx], edx
                                    c.eax = R32(0x8C728Cu);  // 004B97B5 mov eax, [0x008C728C]
                                    return Ret(c);  // 004B97BA ret
                                }
                                W32(0x8C728Cu, c.edx);  // 004B97BB mov [0x008C728C], edx
                                c.eax = c.edx;  // 004B97C1 mov eax, edx
                                return Ret(c);  // 004B97C3 ret
                            }
                            if (c.ecx != 0) {  // 004B97C6 jz 0x004B97D5
                                c.eax = R32(0x8C73F4u);  // 004B97C8 mov eax, [0x008C73F4]
                                W32(c.ecx, c.eax);  // 004B97CD mov [ecx], eax
                                c.eax = R32(0x8C73F4u);  // 004B97CF mov eax, [0x008C73F4]
                                return Ret(c);  // 004B97D4 ret
                            }
                            W32(0x8C73F4u, c.edx);  // 004B97D5 mov [0x008C73F4], edx
                            c.eax = c.edx;  // 004B97DB mov eax, edx
                            return Ret(c);  // 004B97DD ret
                        }
                        if (c.ecx != 0) {  // 004B97E0 jz 0x004B97F0
                            c.edx = R32(0x8C755Cu);  // 004B97E2 mov edx, [0x008C755C]
                            W32(c.ecx, c.edx);  // 004B97E8 mov [ecx], edx
                            c.eax = R32(0x8C755Cu);  // 004B97EA mov eax, [0x008C755C]
                            return Ret(c);  // 004B97EF ret
                        }
                        W32(0x8C755Cu, c.edx);  // 004B97F0 mov [0x008C755C], edx
                        c.eax = c.edx;  // 004B97F6 mov eax, edx
                        return Ret(c);  // 004B97F8 ret
                    }
                    if (c.eax <= 0x27CB7329u) {  // 004B97FE jnbe 0x004B9863
                        if (c.eax != 0x27CB7329u) {  // 004B9800 jz 0x004B9849
                            if (c.eax != 0x27CB7029u) {  // 004B9807 jz 0x004B982E
                                if (c.eax != 0x27CB7129u) goto loc_004BA27F;  // 004B980E jnz 0x004BA27F
                                if (c.ecx != 0) {  // 004B9816 jz 0x004B9825
                                    c.eax = R32(0x8C7418u);  // 004B9818 mov eax, [0x008C7418]
                                    W32(c.ecx, c.eax);  // 004B981D mov [ecx], eax
                                    c.eax = R32(0x8C7418u);  // 004B981F mov eax, [0x008C7418]
                                    return Ret(c);  // 004B9824 ret
                                }
                                W32(0x8C7418u, c.edx);  // 004B9825 mov [0x008C7418], edx
                                c.eax = c.edx;  // 004B982B mov eax, edx
                                return Ret(c);  // 004B982D ret
                            }
                            if (c.ecx != 0) {  // 004B9830 jz 0x004B9840
                                c.edx = R32(0x8C7364u);  // 004B9832 mov edx, [0x008C7364]
                                W32(c.ecx, c.edx);  // 004B9838 mov [ecx], edx
                                c.eax = R32(0x8C7364u);  // 004B983A mov eax, [0x008C7364]
                                return Ret(c);  // 004B983F ret
                            }
                            W32(0x8C7364u, c.edx);  // 004B9840 mov [0x008C7364], edx
                            c.eax = c.edx;  // 004B9846 mov eax, edx
                            return Ret(c);  // 004B9848 ret
                        }
                        if (c.ecx != 0) {  // 004B984B jz 0x004B985A
                            c.eax = R32(0x8C72B0u);  // 004B984D mov eax, [0x008C72B0]
                            W32(c.ecx, c.eax);  // 004B9852 mov [ecx], eax
                            c.eax = R32(0x8C72B0u);  // 004B9854 mov eax, [0x008C72B0]
                            return Ret(c);  // 004B9859 ret
                        }
                        W32(0x8C72B0u, c.edx);  // 004B985A mov [0x008C72B0], edx
                        c.eax = c.edx;  // 004B9860 mov eax, edx
                        return Ret(c);  // 004B9862 ret
                    }
                    if (c.eax != 0x27CB7729u) {  // 004B9868 jz 0x004B9890
                        if (c.eax != 0x2C23AE4Bu) goto loc_004BA27F;  // 004B986F jnz 0x004BA27F
                        if (c.ecx != 0) {  // 004B9877 jz 0x004B9887
                            c.edx = R32(0x8C74B4u);  // 004B9879 mov edx, [0x008C74B4]
                            W32(c.ecx, c.edx);  // 004B987F mov [ecx], edx
                            c.eax = R32(0x8C74B4u);  // 004B9881 mov eax, [0x008C74B4]
                            return Ret(c);  // 004B9886 ret
                        }
                        W32(0x8C74B4u, c.edx);  // 004B9887 mov [0x008C74B4], edx
                        c.eax = c.edx;  // 004B988D mov eax, edx
                        return Ret(c);  // 004B988F ret
                    }
                    if (c.ecx != 0) {  // 004B9892 jz 0x004B98A1
                        c.eax = R32(0x8C7580u);  // 004B9894 mov eax, [0x008C7580]
                        W32(c.ecx, c.eax);  // 004B9899 mov [ecx], eax
                        c.eax = R32(0x8C7580u);  // 004B989B mov eax, [0x008C7580]
                        return Ret(c);  // 004B98A0 ret
                    }
                    W32(0x8C7580u, c.edx);  // 004B98A1 mov [0x008C7580], edx
                    c.eax = c.edx;  // 004B98A7 mov eax, edx
                    return Ret(c);  // 004B98A9 ret
                }
                if (c.ecx != 0) {  // 004B98AC jz 0x004B98BC
                    c.edx = R32(0x8C74D8u);  // 004B98AE mov edx, [0x008C74D8]
                    W32(c.ecx, c.edx);  // 004B98B4 mov [ecx], edx
                    c.eax = R32(0x8C74D8u);  // 004B98B6 mov eax, [0x008C74D8]
                    return Ret(c);  // 004B98BB ret
                }
                W32(0x8C74D8u, c.edx);  // 004B98BC mov [0x008C74D8], edx
                c.eax = c.edx;  // 004B98C2 mov eax, edx
                return Ret(c);  // 004B98C4 ret
            }
            if (c.eax <= 0x58110BACu) {  // 004B98CA jnbe 0x004B9A7F
                if (c.eax != 0x58110BACu) {  // 004B98D0 jz 0x004B9A64
                    if (c.eax <= 0x502B16A0u) {  // 004B98DB jnbe 0x004B99B3
                        if (c.eax != 0x502B16A0u) {  // 004B98E1 jz 0x004B9998
                            if (c.eax <= 0x444FF5EAu) {  // 004B98EC jnbe 0x004B9951
                                if (c.eax != 0x444FF5EAu) {  // 004B98EE jz 0x004B9937
                                    if (c.eax != 0x344FF5EAu) {  // 004B98F5 jz 0x004B991C
                                        if (c.eax != 0x3FAAD04Au) goto loc_004BA27F;  // 004B98FC jnz 0x004BA27F
                                        if (c.ecx != 0) {  // 004B9904 jz 0x004B9913
                                            c.eax = R32(0x8C7250u);  // 004B9906 mov eax, [0x008C7250]
                                            W32(c.ecx, c.eax);  // 004B990B mov [ecx], eax
                                            c.eax = R32(0x8C7250u);  // 004B990D mov eax, [0x008C7250]
                                            return Ret(c);  // 004B9912 ret
                                        }
                                        W32(0x8C7250u, c.edx);  // 004B9913 mov [0x008C7250], edx
                                        c.eax = c.edx;  // 004B9919 mov eax, edx
                                        return Ret(c);  // 004B991B ret
                                    }
                                    if (c.ecx != 0) {  // 004B991E jz 0x004B992E
                                        c.edx = R32(0x8C72F8u);  // 004B9920 mov edx, [0x008C72F8]
                                        W32(c.ecx, c.edx);  // 004B9926 mov [ecx], edx
                                        c.eax = R32(0x8C72F8u);  // 004B9928 mov eax, [0x008C72F8]
                                        return Ret(c);  // 004B992D ret
                                    }
                                    W32(0x8C72F8u, c.edx);  // 004B992E mov [0x008C72F8], edx
                                    c.eax = c.edx;  // 004B9934 mov eax, edx
                                    return Ret(c);  // 004B9936 ret
                                }
                                if (c.ecx != 0) {  // 004B9939 jz 0x004B9948
                                    c.eax = R32(0x8C7514u);  // 004B993B mov eax, [0x008C7514]
                                    W32(c.ecx, c.eax);  // 004B9940 mov [ecx], eax
                                    c.eax = R32(0x8C7514u);  // 004B9942 mov eax, [0x008C7514]
                                    return Ret(c);  // 004B9947 ret
                                }
                                W32(0x8C7514u, c.edx);  // 004B9948 mov [0x008C7514], edx
                                c.eax = c.edx;  // 004B994E mov eax, edx
                                return Ret(c);  // 004B9950 ret
                            }
                            if (c.eax != 0x48873823u) {  // 004B9956 jz 0x004B997E
                                if (c.eax != 0x4F522559u) goto loc_004BA27F;  // 004B995D jnz 0x004BA27F
                                if (c.ecx != 0) {  // 004B9965 jz 0x004B9975
                                    c.edx = R32(0x8C75A4u);  // 004B9967 mov edx, [0x008C75A4]
                                    W32(c.ecx, c.edx);  // 004B996D mov [ecx], edx
                                    c.eax = R32(0x8C75A4u);  // 004B996F mov eax, [0x008C75A4]
                                    return Ret(c);  // 004B9974 ret
                                }
                                W32(0x8C75A4u, c.edx);  // 004B9975 mov [0x008C75A4], edx
                                c.eax = c.edx;  // 004B997B mov eax, edx
                                return Ret(c);  // 004B997D ret
                            }
                            if (c.ecx != 0) {  // 004B9980 jz 0x004B998F
                                c.eax = R32(0x8C7184u);  // 004B9982 mov eax, [0x008C7184]
                                W32(c.ecx, c.eax);  // 004B9987 mov [ecx], eax
                                c.eax = R32(0x8C7184u);  // 004B9989 mov eax, [0x008C7184]
                                return Ret(c);  // 004B998E ret
                            }
                            W32(0x8C7184u, c.edx);  // 004B998F mov [0x008C7184], edx
                            c.eax = c.edx;  // 004B9995 mov eax, edx
                            return Ret(c);  // 004B9997 ret
                        }
                        if (c.ecx != 0) {  // 004B999A jz 0x004B99AA
                            c.edx = R32(0x8C71C0u);  // 004B999C mov edx, [0x008C71C0]
                            W32(c.ecx, c.edx);  // 004B99A2 mov [ecx], edx
                            c.eax = R32(0x8C71C0u);  // 004B99A4 mov eax, [0x008C71C0]
                            return Ret(c);  // 004B99A9 ret
                        }
                        W32(0x8C71C0u, c.edx);  // 004B99AA mov [0x008C71C0], edx
                        c.eax = c.edx;  // 004B99B0 mov eax, edx
                        return Ret(c);  // 004B99B2 ret
                    }
                    if (c.eax <= 0x51799F67u) {  // 004B99B8 jnbe 0x004B9A1D
                        if (c.eax != 0x51799F67u) {  // 004B99BA jz 0x004B9A03
                            if (c.eax != 0x502B16BEu) {  // 004B99C1 jz 0x004B99E8
                                if (c.eax != 0x505BD938u) goto loc_004BA27F;  // 004B99C8 jnz 0x004BA27F
                                if (c.ecx != 0) {  // 004B99D0 jz 0x004B99DF
                                    c.eax = R32(0x8C71A8u);  // 004B99D2 mov eax, [0x008C71A8]
                                    W32(c.ecx, c.eax);  // 004B99D7 mov [ecx], eax
                                    c.eax = R32(0x8C71A8u);  // 004B99D9 mov eax, [0x008C71A8]
                                    return Ret(c);  // 004B99DE ret
                                }
                                W32(0x8C71A8u, c.edx);  // 004B99DF mov [0x008C71A8], edx
                                c.eax = c.edx;  // 004B99E5 mov eax, edx
                                return Ret(c);  // 004B99E7 ret
                            }
                            if (c.ecx != 0) {  // 004B99EA jz 0x004B99FA
                                c.edx = R32(0x8C71E4u);  // 004B99EC mov edx, [0x008C71E4]
                                W32(c.ecx, c.edx);  // 004B99F2 mov [ecx], edx
                                c.eax = R32(0x8C71E4u);  // 004B99F4 mov eax, [0x008C71E4]
                                return Ret(c);  // 004B99F9 ret
                            }
                            W32(0x8C71E4u, c.edx);  // 004B99FA mov [0x008C71E4], edx
                            c.eax = c.edx;  // 004B9A00 mov eax, edx
                            return Ret(c);  // 004B9A02 ret
                        }
                        if (c.ecx != 0) {  // 004B9A05 jz 0x004B9A14
                            c.eax = R32(0x8C716Cu);  // 004B9A07 mov eax, [0x008C716C]
                            W32(c.ecx, c.eax);  // 004B9A0C mov [ecx], eax
                            c.eax = R32(0x8C716Cu);  // 004B9A0E mov eax, [0x008C716C]
                            return Ret(c);  // 004B9A13 ret
                        }
                        W32(0x8C716Cu, c.edx);  // 004B9A14 mov [0x008C716C], edx
                        c.eax = c.edx;  // 004B9A1A mov eax, edx
                        return Ret(c);  // 004B9A1C ret
                    }
                    if (c.eax != 0x51F3EFCDu) {  // 004B9A22 jz 0x004B9A4A
                        if (c.eax != 0x544FF5EAu) goto loc_004BA27F;  // 004B9A29 jnz 0x004BA27F
                        if (c.ecx != 0) {  // 004B9A31 jz 0x004B9A41
                            c.edx = R32(0x8C7460u);  // 004B9A33 mov edx, [0x008C7460]
                            W32(c.ecx, c.edx);  // 004B9A39 mov [ecx], edx
                            c.eax = R32(0x8C7460u);  // 004B9A3B mov eax, [0x008C7460]
                            return Ret(c);  // 004B9A40 ret
                        }
                        W32(0x8C7460u, c.edx);  // 004B9A41 mov [0x008C7460], edx
                        c.eax = c.edx;  // 004B9A47 mov eax, edx
                        return Ret(c);  // 004B9A49 ret
                    }
                    if (c.ecx != 0) {  // 004B9A4C jz 0x004B9A5B
                        c.eax = R32(0x8C719Cu);  // 004B9A4E mov eax, [0x008C719C]
                        W32(c.ecx, c.eax);  // 004B9A53 mov [ecx], eax
                        c.eax = R32(0x8C719Cu);  // 004B9A55 mov eax, [0x008C719C]
                        return Ret(c);  // 004B9A5A ret
                    }
                    W32(0x8C719Cu, c.edx);  // 004B9A5B mov [0x008C719C], edx
                    c.eax = c.edx;  // 004B9A61 mov eax, edx
                    return Ret(c);  // 004B9A63 ret
                }
                if (c.ecx != 0) {  // 004B9A66 jz 0x004B9A76
                    c.edx = R32(0x8C72E0u);  // 004B9A68 mov edx, [0x008C72E0]
                    W32(c.ecx, c.edx);  // 004B9A6E mov [ecx], edx
                    c.eax = R32(0x8C72E0u);  // 004B9A70 mov eax, [0x008C72E0]
                    return Ret(c);  // 004B9A75 ret
                }
                W32(0x8C72E0u, c.edx);  // 004B9A76 mov [0x008C72E0], edx
                c.eax = c.edx;  // 004B9A7C mov eax, edx
                return Ret(c);  // 004B9A7E ret
            }
            if (c.eax <= 0x66CDC82Bu) {  // 004B9A84 jnbe 0x004B9B5C
                if (c.eax != 0x66CDC82Bu) {  // 004B9A8A jz 0x004B9B41
                    if (c.eax <= 0x59C9F2DFu) {  // 004B9A95 jnbe 0x004B9AFA
                        if (c.eax != 0x59C9F2DFu) {  // 004B9A97 jz 0x004B9AE0
                            if (c.eax != 0x59B93D59u) {  // 004B9A9E jz 0x004B9AC5
                                if (c.eax != 0x59C9F2C1u) goto loc_004BA27F;  // 004B9AA5 jnz 0x004BA27F
                                if (c.ecx != 0) {  // 004B9AAD jz 0x004B9ABC
                                    c.eax = R32(0x8C7334u);  // 004B9AAF mov eax, [0x008C7334]
                                    W32(c.ecx, c.eax);  // 004B9AB4 mov [ecx], eax
                                    c.eax = R32(0x8C7334u);  // 004B9AB6 mov eax, [0x008C7334]
                                    return Ret(c);  // 004B9ABB ret
                                }
                                W32(0x8C7334u, c.edx);  // 004B9ABC mov [0x008C7334], edx
                                c.eax = c.edx;  // 004B9AC2 mov eax, edx
                                return Ret(c);  // 004B9AC4 ret
                            }
                            if (c.ecx != 0) {  // 004B9AC7 jz 0x004B9AD7
                                c.edx = R32(0x8C731Cu);  // 004B9AC9 mov edx, [0x008C731C]
                                W32(c.ecx, c.edx);  // 004B9ACF mov [ecx], edx
                                c.eax = R32(0x8C731Cu);  // 004B9AD1 mov eax, [0x008C731C]
                                return Ret(c);  // 004B9AD6 ret
                            }
                            W32(0x8C731Cu, c.edx);  // 004B9AD7 mov [0x008C731C], edx
                            c.eax = c.edx;  // 004B9ADD mov eax, edx
                            return Ret(c);  // 004B9ADF ret
                        }
                        if (c.ecx != 0) {  // 004B9AE2 jz 0x004B9AF1
                            c.eax = R32(0x8C7358u);  // 004B9AE4 mov eax, [0x008C7358]
                            W32(c.ecx, c.eax);  // 004B9AE9 mov [ecx], eax
                            c.eax = R32(0x8C7358u);  // 004B9AEB mov eax, [0x008C7358]
                            return Ret(c);  // 004B9AF0 ret
                        }
                        W32(0x8C7358u, c.edx);  // 004B9AF1 mov [0x008C7358], edx
                        c.eax = c.edx;  // 004B9AF7 mov eax, edx
                        return Ret(c);  // 004B9AF9 ret
                    }
                    if (c.eax != 0x6282DF08u) {  // 004B9AFF jz 0x004B9B27
                        if (c.eax != 0x64CDC82Bu) goto loc_004BA27F;  // 004B9B06 jnz 0x004BA27F
                        if (c.ecx != 0) {  // 004B9B0E jz 0x004B9B1E
                            c.edx = R32(0x8C7544u);  // 004B9B10 mov edx, [0x008C7544]
                            W32(c.ecx, c.edx);  // 004B9B16 mov [ecx], edx
                            c.eax = R32(0x8C7544u);  // 004B9B18 mov eax, [0x008C7544]
                            return Ret(c);  // 004B9B1D ret
                        }
                        W32(0x8C7544u, c.edx);  // 004B9B1E mov [0x008C7544], edx
                        c.eax = c.edx;  // 004B9B24 mov eax, edx
                        return Ret(c);  // 004B9B26 ret
                    }
                    if (c.ecx != 0) {  // 004B9B29 jz 0x004B9B38
                        c.eax = R32(0x8C71B4u);  // 004B9B2B mov eax, [0x008C71B4]
                        W32(c.ecx, c.eax);  // 004B9B30 mov [ecx], eax
                        c.eax = R32(0x8C71B4u);  // 004B9B32 mov eax, [0x008C71B4]
                        return Ret(c);  // 004B9B37 ret
                    }
                    W32(0x8C71B4u, c.edx);  // 004B9B38 mov [0x008C71B4], edx
                    c.eax = c.edx;  // 004B9B3E mov eax, edx
                    return Ret(c);  // 004B9B40 ret
                }
                if (c.ecx != 0) {  // 004B9B43 jz 0x004B9B53
                    c.edx = R32(0x8C7490u);  // 004B9B45 mov edx, [0x008C7490]
                    W32(c.ecx, c.edx);  // 004B9B4B mov [ecx], edx
                    c.eax = R32(0x8C7490u);  // 004B9B4D mov eax, [0x008C7490]
                    return Ret(c);  // 004B9B52 ret
                }
                W32(0x8C7490u, c.edx);  // 004B9B53 mov [0x008C7490], edx
                c.eax = c.edx;  // 004B9B59 mov eax, edx
                return Ret(c);  // 004B9B5B ret
            }
            if (c.eax <= 0x6CCDC82Bu) {  // 004B9B61 jnbe 0x004B9BC6
                if (c.eax != 0x6CCDC82Bu) {  // 004B9B63 jz 0x004B9BAC
                    if (c.eax != 0x68CDC82Bu) {  // 004B9B6A jz 0x004B9B91
                        if (c.eax != 0x6ACDC82Bu) goto loc_004BA27F;  // 004B9B71 jnz 0x004BA27F
                        if (c.ecx != 0) {  // 004B9B79 jz 0x004B9B88
                            c.eax = R32(0x8C7328u);  // 004B9B7B mov eax, [0x008C7328]
                            W32(c.ecx, c.eax);  // 004B9B80 mov [ecx], eax
                            c.eax = R32(0x8C7328u);  // 004B9B82 mov eax, [0x008C7328]
                            return Ret(c);  // 004B9B87 ret
                        }
                        W32(0x8C7328u, c.edx);  // 004B9B88 mov [0x008C7328], edx
                        c.eax = c.edx;  // 004B9B8E mov eax, edx
                        return Ret(c);  // 004B9B90 ret
                    }
                    if (c.ecx != 0) {  // 004B9B93 jz 0x004B9BA3
                        c.edx = R32(0x8C73DCu);  // 004B9B95 mov edx, [0x008C73DC]
                        W32(c.ecx, c.edx);  // 004B9B9B mov [ecx], edx
                        c.eax = R32(0x8C73DCu);  // 004B9B9D mov eax, [0x008C73DC]
                        return Ret(c);  // 004B9BA2 ret
                    }
                    W32(0x8C73DCu, c.edx);  // 004B9BA3 mov [0x008C73DC], edx
                    c.eax = c.edx;  // 004B9BA9 mov eax, edx
                    return Ret(c);  // 004B9BAB ret
                }
                if (c.ecx != 0) {  // 004B9BAE jz 0x004B9BBD
                    c.eax = R32(0x8C7274u);  // 004B9BB0 mov eax, [0x008C7274]
                    W32(c.ecx, c.eax);  // 004B9BB5 mov [ecx], eax
                    c.eax = R32(0x8C7274u);  // 004B9BB7 mov eax, [0x008C7274]
                    return Ret(c);  // 004B9BBC ret
                }
                W32(0x8C7274u, c.edx);  // 004B9BBD mov [0x008C7274], edx
                c.eax = c.edx;  // 004B9BC3 mov eax, edx
                return Ret(c);  // 004B9BC5 ret
            }
            if (c.eax != 0x6FAAD04Au) goto loc_004BA27F;  // 004B9BCB jnz 0x004BA27F
            if (c.ecx != 0) {  // 004B9BD3 jz 0x004B9BE3
                c.edx = R32(0x8C746Cu);  // 004B9BD5 mov edx, [0x008C746C]
                W32(c.ecx, c.edx);  // 004B9BDB mov [ecx], edx
                c.eax = R32(0x8C746Cu);  // 004B9BDD mov eax, [0x008C746C]
                return Ret(c);  // 004B9BE2 ret
            }
            W32(0x8C746Cu, c.edx);  // 004B9BE3 mov [0x008C746C], edx
            c.eax = c.edx;  // 004B9BE9 mov eax, edx
            return Ret(c);  // 004B9BEB ret
        }
        if (c.ecx != 0) {  // 004B9BEE jz 0x004B9BFD
            c.eax = R32(0x8C7190u);  // 004B9BF0 mov eax, [0x008C7190]
            W32(c.ecx, c.eax);  // 004B9BF5 mov [ecx], eax
            c.eax = R32(0x8C7190u);  // 004B9BF7 mov eax, [0x008C7190]
            return Ret(c);  // 004B9BFC ret
        }
        W32(0x8C7190u, c.edx);  // 004B9BFD mov [0x008C7190], edx
        c.eax = c.edx;  // 004B9C03 mov eax, edx
        return Ret(c);  // 004B9C05 ret
    }
    if (c.eax <= 0xB77437BFu) {  // 004B9C0B jnbe 0x004B9F7A
        if (c.eax != 0xB77437BFu) {  // 004B9C11 jz 0x004B9F60
            if (c.eax <= 0x99C9F2DEu) {  // 004B9C1C jnbe 0x004B9DD1
                if (c.eax != 0x99C9F2DEu) {  // 004B9C22 jz 0x004B9DB7
                    if (c.eax <= 0x98110BACu) {  // 004B9C2D jnbe 0x004B9D05
                        if (c.eax != 0x98110BACu) {  // 004B9C33 jz 0x004B9CEB
                            if (c.eax <= 0x8B519AC1u) {  // 004B9C3E jnbe 0x004B9CA4
                                if (c.eax != 0x8B519AC1u) {  // 004B9C40 jz 0x004B9C89
                                    if (c.eax != 0x7FAAD04Au) {  // 004B9C47 jz 0x004B9C6F
                                        if (c.eax != 0x8B46B1A1u) goto loc_004BA27F;  // 004B9C4E jnz 0x004BA27F
                                        if (c.ecx != 0) {  // 004B9C56 jz 0x004B9C66
                                            c.edx = R32(0x8C7598u);  // 004B9C58 mov edx, [0x008C7598]
                                            W32(c.ecx, c.edx);  // 004B9C5E mov [ecx], edx
                                            c.eax = R32(0x8C7598u);  // 004B9C60 mov eax, [0x008C7598]
                                            return Ret(c);  // 004B9C65 ret
                                        }
                                        W32(0x8C7598u, c.edx);  // 004B9C66 mov [0x008C7598], edx
                                        c.eax = c.edx;  // 004B9C6C mov eax, edx
                                        return Ret(c);  // 004B9C6E ret
                                    }
                                    if (c.ecx != 0) {  // 004B9C71 jz 0x004B9C80
                                        c.eax = R32(0x8C7520u);  // 004B9C73 mov eax, [0x008C7520]
                                        W32(c.ecx, c.eax);  // 004B9C78 mov [ecx], eax
                                        c.eax = R32(0x8C7520u);  // 004B9C7A mov eax, [0x008C7520]
                                        return Ret(c);  // 004B9C7F ret
                                    }
                                    W32(0x8C7520u, c.edx);  // 004B9C80 mov [0x008C7520], edx
                                    c.eax = c.edx;  // 004B9C86 mov eax, edx
                                    return Ret(c);  // 004B9C88 ret
                                }
                                if (c.ecx != 0) {  // 004B9C8B jz 0x004B9C9B
                                    c.edx = R32(0x8C71D8u);  // 004B9C8D mov edx, [0x008C71D8]
                                    W32(c.ecx, c.edx);  // 004B9C93 mov [ecx], edx
                                    c.eax = R32(0x8C71D8u);  // 004B9C95 mov eax, [0x008C71D8]
                                    return Ret(c);  // 004B9C9A ret
                                }
                                W32(0x8C71D8u, c.edx);  // 004B9C9B mov [0x008C71D8], edx
                                c.eax = c.edx;  // 004B9CA1 mov eax, edx
                                return Ret(c);  // 004B9CA3 ret
                            }
                            if (c.eax != 0x8B5E9AC1u) {  // 004B9CA9 jz 0x004B9CD0
                                if (c.eax != 0x8E2CDA35u) goto loc_004BA27F;  // 004B9CB0 jnz 0x004BA27F
                                if (c.ecx != 0) {  // 004B9CB8 jz 0x004B9CC7
                                    c.eax = R32(0x8C75B0u);  // 004B9CBA mov eax, [0x008C75B0]
                                    W32(c.ecx, c.eax);  // 004B9CBF mov [ecx], eax
                                    c.eax = R32(0x8C75B0u);  // 004B9CC1 mov eax, [0x008C75B0]
                                    return Ret(c);  // 004B9CC6 ret
                                }
                                W32(0x8C75B0u, c.edx);  // 004B9CC7 mov [0x008C75B0], edx
                                c.eax = c.edx;  // 004B9CCD mov eax, edx
                                return Ret(c);  // 004B9CCF ret
                            }
                            if (c.ecx != 0) {  // 004B9CD2 jz 0x004B9CE2
                                c.edx = R32(0x8C71FCu);  // 004B9CD4 mov edx, [0x008C71FC]
                                W32(c.ecx, c.edx);  // 004B9CDA mov [ecx], edx
                                c.eax = R32(0x8C71FCu);  // 004B9CDC mov eax, [0x008C71FC]
                                return Ret(c);  // 004B9CE1 ret
                            }
                            W32(0x8C71FCu, c.edx);  // 004B9CE2 mov [0x008C71FC], edx
                            c.eax = c.edx;  // 004B9CE8 mov eax, edx
                            return Ret(c);  // 004B9CEA ret
                        }
                        if (c.ecx != 0) {  // 004B9CED jz 0x004B9CFC
                            c.eax = R32(0x8C722Cu);  // 004B9CEF mov eax, [0x008C722C]
                            W32(c.ecx, c.eax);  // 004B9CF4 mov [ecx], eax
                            c.eax = R32(0x8C722Cu);  // 004B9CF6 mov eax, [0x008C722C]
                            return Ret(c);  // 004B9CFB ret
                        }
                        W32(0x8C722Cu, c.edx);  // 004B9CFC mov [0x008C722C], edx
                        c.eax = c.edx;  // 004B9D02 mov eax, edx
                        return Ret(c);  // 004B9D04 ret
                    }
                    if (c.eax <= 0x99B93D59u) {  // 004B9D0A jnbe 0x004B9D70
                        if (c.eax != 0x99B93D59u) {  // 004B9D0C jz 0x004B9D55
                            if (c.eax != 0x98110BADu) {  // 004B9D13 jz 0x004B9D3B
                                if (c.eax != 0x99B93D58u) goto loc_004BA27F;  // 004B9D1A jnz 0x004BA27F
                                if (c.ecx != 0) {  // 004B9D22 jz 0x004B9D32
                                    c.edx = R32(0x8C7538u);  // 004B9D24 mov edx, [0x008C7538]
                                    W32(c.ecx, c.edx);  // 004B9D2A mov [ecx], edx
                                    c.eax = R32(0x8C7538u);  // 004B9D2C mov eax, [0x008C7538]
                                    return Ret(c);  // 004B9D31 ret
                                }
                                W32(0x8C7538u, c.edx);  // 004B9D32 mov [0x008C7538], edx
                                c.eax = c.edx;  // 004B9D38 mov eax, edx
                                return Ret(c);  // 004B9D3A ret
                            }
                            if (c.ecx != 0) {  // 004B9D3D jz 0x004B9D4C
                                c.eax = R32(0x8C74FCu);  // 004B9D3F mov eax, [0x008C74FC]
                                W32(c.ecx, c.eax);  // 004B9D44 mov [ecx], eax
                                c.eax = R32(0x8C74FCu);  // 004B9D46 mov eax, [0x008C74FC]
                                return Ret(c);  // 004B9D4B ret
                            }
                            W32(0x8C74FCu, c.edx);  // 004B9D4C mov [0x008C74FC], edx
                            c.eax = c.edx;  // 004B9D52 mov eax, edx
                            return Ret(c);  // 004B9D54 ret
                        }
                        if (c.ecx != 0) {  // 004B9D57 jz 0x004B9D67
                            c.edx = R32(0x8C7268u);  // 004B9D59 mov edx, [0x008C7268]
                            W32(c.ecx, c.edx);  // 004B9D5F mov [ecx], edx
                            c.eax = R32(0x8C7268u);  // 004B9D61 mov eax, [0x008C7268]
                            return Ret(c);  // 004B9D66 ret
                        }
                        W32(0x8C7268u, c.edx);  // 004B9D67 mov [0x008C7268], edx
                        c.eax = c.edx;  // 004B9D6D mov eax, edx
                        return Ret(c);  // 004B9D6F ret
                    }
                    if (c.eax != 0x99C9F2C0u) {  // 004B9D75 jz 0x004B9D9C
                        if (c.eax != 0x99C9F2C1u) goto loc_004BA27F;  // 004B9D7C jnz 0x004BA27F
                        if (c.ecx != 0) {  // 004B9D84 jz 0x004B9D93
                            c.eax = R32(0x8C7280u);  // 004B9D86 mov eax, [0x008C7280]
                            W32(c.ecx, c.eax);  // 004B9D8B mov [ecx], eax
                            c.eax = R32(0x8C7280u);  // 004B9D8D mov eax, [0x008C7280]
                            return Ret(c);  // 004B9D92 ret
                        }
                        W32(0x8C7280u, c.edx);  // 004B9D93 mov [0x008C7280], edx
                        c.eax = c.edx;  // 004B9D99 mov eax, edx
                        return Ret(c);  // 004B9D9B ret
                    }
                    if (c.ecx != 0) {  // 004B9D9E jz 0x004B9DAE
                        c.edx = R32(0x8C7550u);  // 004B9DA0 mov edx, [0x008C7550]
                        W32(c.ecx, c.edx);  // 004B9DA6 mov [ecx], edx
                        c.eax = R32(0x8C7550u);  // 004B9DA8 mov eax, [0x008C7550]
                        return Ret(c);  // 004B9DAD ret
                    }
                    W32(0x8C7550u, c.edx);  // 004B9DAE mov [0x008C7550], edx
                    c.eax = c.edx;  // 004B9DB4 mov eax, edx
                    return Ret(c);  // 004B9DB6 ret
                }
                if (c.ecx != 0) {  // 004B9DB9 jz 0x004B9DC8
                    c.eax = R32(0x8C7574u);  // 004B9DBB mov eax, [0x008C7574]
                    W32(c.ecx, c.eax);  // 004B9DC0 mov [ecx], eax
                    c.eax = R32(0x8C7574u);  // 004B9DC2 mov eax, [0x008C7574]
                    return Ret(c);  // 004B9DC7 ret
                }
                W32(0x8C7574u, c.edx);  // 004B9DC8 mov [0x008C7574], edx
                c.eax = c.edx;  // 004B9DCE mov eax, edx
                return Ret(c);  // 004B9DD0 ret
            }
            if (c.eax <= 0xA63406C6u) {  // 004B9DD6 jnbe 0x004B9EAE
                if (c.eax != 0xA63406C6u) {  // 004B9DDC jz 0x004B9E94
                    if (c.eax <= 0xA63403C6u) {  // 004B9DE7 jnbe 0x004B9E4D
                        if (c.eax != 0xA63403C6u) {  // 004B9DE9 jz 0x004B9E32
                            if (c.eax != 0x99C9F2DFu) {  // 004B9DF0 jz 0x004B9E18
                                if (c.eax != 0xA63402C6u) goto loc_004BA27F;  // 004B9DF7 jnz 0x004BA27F
                                if (c.ecx != 0) {  // 004B9DFF jz 0x004B9E0F
                                    c.edx = R32(0x8C7508u);  // 004B9E01 mov edx, [0x008C7508]
                                    W32(c.ecx, c.edx);  // 004B9E07 mov [ecx], edx
                                    c.eax = R32(0x8C7508u);  // 004B9E09 mov eax, [0x008C7508]
                                    return Ret(c);  // 004B9E0E ret
                                }
                                W32(0x8C7508u, c.edx);  // 004B9E0F mov [0x008C7508], edx
                                c.eax = c.edx;  // 004B9E15 mov eax, edx
                                return Ret(c);  // 004B9E17 ret
                            }
                            if (c.ecx != 0) {  // 004B9E1A jz 0x004B9E29
                                c.eax = R32(0x8C72A4u);  // 004B9E1C mov eax, [0x008C72A4]
                                W32(c.ecx, c.eax);  // 004B9E21 mov [ecx], eax
                                c.eax = R32(0x8C72A4u);  // 004B9E23 mov eax, [0x008C72A4]
                                return Ret(c);  // 004B9E28 ret
                            }
                            W32(0x8C72A4u, c.edx);  // 004B9E29 mov [0x008C72A4], edx
                            c.eax = c.edx;  // 004B9E2F mov eax, edx
                            return Ret(c);  // 004B9E31 ret
                        }
                        if (c.ecx != 0) {  // 004B9E34 jz 0x004B9E44
                            c.edx = R32(0x8C7454u);  // 004B9E36 mov edx, [0x008C7454]
                            W32(c.ecx, c.edx);  // 004B9E3C mov [ecx], edx
                            c.eax = R32(0x8C7454u);  // 004B9E3E mov eax, [0x008C7454]
                            return Ret(c);  // 004B9E43 ret
                        }
                        W32(0x8C7454u, c.edx);  // 004B9E44 mov [0x008C7454], edx
                        c.eax = c.edx;  // 004B9E4A mov eax, edx
                        return Ret(c);  // 004B9E4C ret
                    }
                    if (c.eax != 0xA63404C6u) {  // 004B9E52 jz 0x004B9E79
                        if (c.eax != 0xA63405C6u) goto loc_004BA27F;  // 004B9E59 jnz 0x004BA27F
                        if (c.ecx != 0) {  // 004B9E61 jz 0x004B9E70
                            c.eax = R32(0x8C72ECu);  // 004B9E63 mov eax, [0x008C72EC]
                            W32(c.ecx, c.eax);  // 004B9E68 mov [ecx], eax
                            c.eax = R32(0x8C72ECu);  // 004B9E6A mov eax, [0x008C72EC]
                            return Ret(c);  // 004B9E6F ret
                        }
                        W32(0x8C72ECu, c.edx);  // 004B9E70 mov [0x008C72EC], edx
                        c.eax = c.edx;  // 004B9E76 mov eax, edx
                        return Ret(c);  // 004B9E78 ret
                    }
                    if (c.ecx != 0) {  // 004B9E7B jz 0x004B9E8B
                        c.edx = R32(0x8C73A0u);  // 004B9E7D mov edx, [0x008C73A0]
                        W32(c.ecx, c.edx);  // 004B9E83 mov [ecx], edx
                        c.eax = R32(0x8C73A0u);  // 004B9E85 mov eax, [0x008C73A0]
                        return Ret(c);  // 004B9E8A ret
                    }
                    W32(0x8C73A0u, c.edx);  // 004B9E8B mov [0x008C73A0], edx
                    c.eax = c.edx;  // 004B9E91 mov eax, edx
                    return Ret(c);  // 004B9E93 ret
                }
                if (c.ecx != 0) {  // 004B9E96 jz 0x004B9EA5
                    c.eax = R32(0x8C7238u);  // 004B9E98 mov eax, [0x008C7238]
                    W32(c.ecx, c.eax);  // 004B9E9D mov [ecx], eax
                    c.eax = R32(0x8C7238u);  // 004B9E9F mov eax, [0x008C7238]
                    return Ret(c);  // 004B9EA4 ret
                }
                W32(0x8C7238u, c.edx);  // 004B9EA5 mov [0x008C7238], edx
                c.eax = c.edx;  // 004B9EAB mov eax, edx
                return Ret(c);  // 004B9EAD ret
            }
            if (c.eax <= 0xB47437BFu) {  // 004B9EB3 jnbe 0x004B9F19
                if (c.eax != 0xB47437BFu) {  // 004B9EB5 jz 0x004B9EFE
                    if (c.eax != 0xAC5A8C0Eu) {  // 004B9EBC jz 0x004B9EE4
                        if (c.eax != 0xAC5AF40Eu) goto loc_004BA27F;  // 004B9EC3 jnz 0x004BA27F
                        if (c.ecx != 0) {  // 004B9ECB jz 0x004B9EDB
                            c.edx = R32(0x8C71F0u);  // 004B9ECD mov edx, [0x008C71F0]
                            W32(c.ecx, c.edx);  // 004B9ED3 mov [ecx], edx
                            c.eax = R32(0x8C71F0u);  // 004B9ED5 mov eax, [0x008C71F0]
                            return Ret(c);  // 004B9EDA ret
                        }
                        W32(0x8C71F0u, c.edx);  // 004B9EDB mov [0x008C71F0], edx
                        c.eax = c.edx;  // 004B9EE1 mov eax, edx
                        return Ret(c);  // 004B9EE3 ret
                    }
                    if (c.ecx != 0) {  // 004B9EE6 jz 0x004B9EF5
                        c.eax = R32(0x8C71CCu);  // 004B9EE8 mov eax, [0x008C71CC]
                        W32(c.ecx, c.eax);  // 004B9EED mov [ecx], eax
                        c.eax = R32(0x8C71CCu);  // 004B9EEF mov eax, [0x008C71CC]
                        return Ret(c);  // 004B9EF4 ret
                    }
                    W32(0x8C71CCu, c.edx);  // 004B9EF5 mov [0x008C71CC], edx
                    c.eax = c.edx;  // 004B9EFB mov eax, edx
                    return Ret(c);  // 004B9EFD ret
                }
                if (c.ecx != 0) {  // 004B9F00 jz 0x004B9F10
                    c.edx = R32(0x8C7430u);  // 004B9F02 mov edx, [0x008C7430]
                    W32(c.ecx, c.edx);  // 004B9F08 mov [ecx], edx
                    c.eax = R32(0x8C7430u);  // 004B9F0A mov eax, [0x008C7430]
                    return Ret(c);  // 004B9F0F ret
                }
                W32(0x8C7430u, c.edx);  // 004B9F10 mov [0x008C7430], edx
                c.eax = c.edx;  // 004B9F16 mov eax, edx
                return Ret(c);  // 004B9F18 ret
            }
            if (c.eax != 0xB4F437BFu) {  // 004B9F1E jz 0x004B9F45
                if (c.eax != 0xB6F437BFu) goto loc_004BA27F;  // 004B9F25 jnz 0x004BA27F
                if (c.ecx != 0) {  // 004B9F2D jz 0x004B9F3C
                    c.eax = R32(0x8C7214u);  // 004B9F2F mov eax, [0x008C7214]
                    W32(c.ecx, c.eax);  // 004B9F34 mov [ecx], eax
                    c.eax = R32(0x8C7214u);  // 004B9F36 mov eax, [0x008C7214]
                    return Ret(c);  // 004B9F3B ret
                }
                W32(0x8C7214u, c.edx);  // 004B9F3C mov [0x008C7214], edx
                c.eax = c.edx;  // 004B9F42 mov eax, edx
                return Ret(c);  // 004B9F44 ret
            }
            if (c.ecx != 0) {  // 004B9F47 jz 0x004B9F57
                c.edx = R32(0x8C74E4u);  // 004B9F49 mov edx, [0x008C74E4]
                W32(c.ecx, c.edx);  // 004B9F4F mov [ecx], edx
                c.eax = R32(0x8C74E4u);  // 004B9F51 mov eax, [0x008C74E4]
                return Ret(c);  // 004B9F56 ret
            }
            W32(0x8C74E4u, c.edx);  // 004B9F57 mov [0x008C74E4], edx
            c.eax = c.edx;  // 004B9F5D mov eax, edx
            return Ret(c);  // 004B9F5F ret
        }
        if (c.ecx != 0) {  // 004B9F62 jz 0x004B9F71
            c.eax = R32(0x8C72C8u);  // 004B9F64 mov eax, [0x008C72C8]
            W32(c.ecx, c.eax);  // 004B9F69 mov [ecx], eax
            c.eax = R32(0x8C72C8u);  // 004B9F6B mov eax, [0x008C72C8]
            return Ret(c);  // 004B9F70 ret
        }
        W32(0x8C72C8u, c.edx);  // 004B9F71 mov [0x008C72C8], edx
        c.eax = c.edx;  // 004B9F77 mov eax, edx
        return Ret(c);  // 004B9F79 ret
    }
    if (c.eax <= 0xF55A092Fu) {  // 004B9F7F jnbe 0x004BA134
        if (c.eax != 0xF55A092Fu) {  // 004B9F85 jz 0x004BA11A
            if (c.eax <= 0xD9C9F2C0u) {  // 004B9F90 jnbe 0x004BA068
                if (c.eax != 0xD9C9F2C0u) {  // 004B9F96 jz 0x004BA04E
                    if (c.eax <= 0xCE6510D4u) {  // 004B9FA1 jnbe 0x004BA007
                        if (c.eax != 0xCE6510D4u) {  // 004B9FA3 jz 0x004B9FEC
                            if (c.eax != 0xB7F437BFu) {  // 004B9FAA jz 0x004B9FD2
                                if (c.eax != 0xC9C85B0Cu) goto loc_004BA27F;  // 004B9FB1 jnz 0x004BA27F
                                if (c.ecx != 0) {  // 004B9FB9 jz 0x004B9FC9
                                    c.edx = R32(0x8C7160u);  // 004B9FBB mov edx, [0x008C7160]
                                    W32(c.ecx, c.edx);  // 004B9FC1 mov [ecx], edx
                                    c.eax = R32(0x8C7160u);  // 004B9FC3 mov eax, [0x008C7160]
                                    return Ret(c);  // 004B9FC8 ret
                                }
                                W32(0x8C7160u, c.edx);  // 004B9FC9 mov [0x008C7160], edx
                                c.eax = c.edx;  // 004B9FCF mov eax, edx
                                return Ret(c);  // 004B9FD1 ret
                            }
                            if (c.ecx != 0) {  // 004B9FD4 jz 0x004B9FE3
                                c.eax = R32(0x8C737Cu);  // 004B9FD6 mov eax, [0x008C737C]
                                W32(c.ecx, c.eax);  // 004B9FDB mov [ecx], eax
                                c.eax = R32(0x8C737Cu);  // 004B9FDD mov eax, [0x008C737C]
                                return Ret(c);  // 004B9FE2 ret
                            }
                            W32(0x8C737Cu, c.edx);  // 004B9FE3 mov [0x008C737C], edx
                            c.eax = c.edx;  // 004B9FE9 mov eax, edx
                            return Ret(c);  // 004B9FEB ret
                        }
                        if (c.ecx != 0) {  // 004B9FEE jz 0x004B9FFE
                            c.edx = R32(0x8C7208u);  // 004B9FF0 mov edx, [0x008C7208]
                            W32(c.ecx, c.edx);  // 004B9FF6 mov [ecx], edx
                            c.eax = R32(0x8C7208u);  // 004B9FF8 mov eax, [0x008C7208]
                            return Ret(c);  // 004B9FFD ret
                        }
                        W32(0x8C7208u, c.edx);  // 004B9FFE mov [0x008C7208], edx
                        c.eax = c.edx;  // 004BA004 mov eax, edx
                        return Ret(c);  // 004BA006 ret
                    }
                    if (c.eax != 0xD8110BADu) {  // 004BA00C jz 0x004BA033
                        if (c.eax != 0xD9B93D58u) goto loc_004BA27F;  // 004BA013 jnz 0x004BA27F
                        if (c.ecx != 0) {  // 004BA01B jz 0x004BA02A
                            c.eax = R32(0x8C7484u);  // 004BA01D mov eax, [0x008C7484]
                            W32(c.ecx, c.eax);  // 004BA022 mov [ecx], eax
                            c.eax = R32(0x8C7484u);  // 004BA024 mov eax, [0x008C7484]
                            return Ret(c);  // 004BA029 ret
                        }
                        W32(0x8C7484u, c.edx);  // 004BA02A mov [0x008C7484], edx
                        c.eax = c.edx;  // 004BA030 mov eax, edx
                        return Ret(c);  // 004BA032 ret
                    }
                    if (c.ecx != 0) {  // 004BA035 jz 0x004BA045
                        c.edx = R32(0x8C7448u);  // 004BA037 mov edx, [0x008C7448]
                        W32(c.ecx, c.edx);  // 004BA03D mov [ecx], edx
                        c.eax = R32(0x8C7448u);  // 004BA03F mov eax, [0x008C7448]
                        return Ret(c);  // 004BA044 ret
                    }
                    W32(0x8C7448u, c.edx);  // 004BA045 mov [0x008C7448], edx
                    c.eax = c.edx;  // 004BA04B mov eax, edx
                    return Ret(c);  // 004BA04D ret
                }
                if (c.ecx != 0) {  // 004BA050 jz 0x004BA05F
                    c.eax = R32(0x8C749Cu);  // 004BA052 mov eax, [0x008C749C]
                    W32(c.ecx, c.eax);  // 004BA057 mov [ecx], eax
                    c.eax = R32(0x8C749Cu);  // 004BA059 mov eax, [0x008C749C]
                    return Ret(c);  // 004BA05E ret
                }
                W32(0x8C749Cu, c.edx);  // 004BA05F mov [0x008C749C], edx
                c.eax = c.edx;  // 004BA065 mov eax, edx
                return Ret(c);  // 004BA067 ret
            }
            if (c.eax <= 0xF55A0923u) {  // 004BA06D jnbe 0x004BA0D3
                if (c.eax != 0xF55A0923u) {  // 004BA06F jz 0x004BA0B8
                    if (c.eax != 0xD9C9F2DEu) {  // 004BA076 jz 0x004BA09E
                        if (c.eax != 0xF55A0921u) goto loc_004BA27F;  // 004BA07D jnz 0x004BA27F
                        if (c.ecx != 0) {  // 004BA085 jz 0x004BA095
                            c.edx = R32(0x8C73C4u);  // 004BA087 mov edx, [0x008C73C4]
                            W32(c.ecx, c.edx);  // 004BA08D mov [ecx], edx
                            c.eax = R32(0x8C73C4u);  // 004BA08F mov eax, [0x008C73C4]
                            return Ret(c);  // 004BA094 ret
                        }
                        W32(0x8C73C4u, c.edx);  // 004BA095 mov [0x008C73C4], edx
                        c.eax = c.edx;  // 004BA09B mov eax, edx
                        return Ret(c);  // 004BA09D ret
                    }
                    if (c.ecx != 0) {  // 004BA0A0 jz 0x004BA0AF
                        c.eax = R32(0x8C74C0u);  // 004BA0A2 mov eax, [0x008C74C0]
                        W32(c.ecx, c.eax);  // 004BA0A7 mov [ecx], eax
                        c.eax = R32(0x8C74C0u);  // 004BA0A9 mov eax, [0x008C74C0]
                        return Ret(c);  // 004BA0AE ret
                    }
                    W32(0x8C74C0u, c.edx);  // 004BA0AF mov [0x008C74C0], edx
                    c.eax = c.edx;  // 004BA0B5 mov eax, edx
                    return Ret(c);  // 004BA0B7 ret
                }
                if (c.ecx != 0) {  // 004BA0BA jz 0x004BA0CA
                    c.edx = R32(0x8C7310u);  // 004BA0BC mov edx, [0x008C7310]
                    W32(c.ecx, c.edx);  // 004BA0C2 mov [ecx], edx
                    c.eax = R32(0x8C7310u);  // 004BA0C4 mov eax, [0x008C7310]
                    return Ret(c);  // 004BA0C9 ret
                }
                W32(0x8C7310u, c.edx);  // 004BA0CA mov [0x008C7310], edx
                c.eax = c.edx;  // 004BA0D0 mov eax, edx
                return Ret(c);  // 004BA0D2 ret
            }
            if (c.eax != 0xF55A0925u) {  // 004BA0D8 jz 0x004BA0FF
                if (c.eax != 0xF55A092Du) goto loc_004BA27F;  // 004BA0DF jnz 0x004BA27F
                if (c.ecx != 0) {  // 004BA0E7 jz 0x004BA0F6
                    c.eax = R32(0x8C752Cu);  // 004BA0E9 mov eax, [0x008C752C]
                    W32(c.ecx, c.eax);  // 004BA0EE mov [ecx], eax
                    c.eax = R32(0x8C752Cu);  // 004BA0F0 mov eax, [0x008C752C]
                    return Ret(c);  // 004BA0F5 ret
                }
                W32(0x8C752Cu, c.edx);  // 004BA0F6 mov [0x008C752C], edx
                c.eax = c.edx;  // 004BA0FC mov eax, edx
                return Ret(c);  // 004BA0FE ret
            }
            if (c.ecx != 0) {  // 004BA101 jz 0x004BA111
                c.edx = R32(0x8C725Cu);  // 004BA103 mov edx, [0x008C725C]
                W32(c.ecx, c.edx);  // 004BA109 mov [ecx], edx
                c.eax = R32(0x8C725Cu);  // 004BA10B mov eax, [0x008C725C]
                return Ret(c);  // 004BA110 ret
            }
            W32(0x8C725Cu, c.edx);  // 004BA111 mov [0x008C725C], edx
            c.eax = c.edx;  // 004BA117 mov eax, edx
            return Ret(c);  // 004BA119 ret
        }
        if (c.ecx != 0) {  // 004BA11C jz 0x004BA12B
            c.eax = R32(0x8C7478u);  // 004BA11E mov eax, [0x008C7478]
            W32(c.ecx, c.eax);  // 004BA123 mov [ecx], eax
            c.eax = R32(0x8C7478u);  // 004BA125 mov eax, [0x008C7478]
            return Ret(c);  // 004BA12A ret
        }
        W32(0x8C7478u, c.edx);  // 004BA12B mov [0x008C7478], edx
        c.eax = c.edx;  // 004BA131 mov eax, edx
        return Ret(c);  // 004BA133 ret
    }
    if (c.eax <= 0xF96E1DAAu) {  // 004BA139 jnbe 0x004BA211
        if (c.eax != 0xF96E1DAAu) {  // 004BA13F jz 0x004BA1F7
            if (c.eax <= 0xF9613E30u) {  // 004BA14A jnbe 0x004BA1B0
                if (c.eax != 0xF9613E30u) {  // 004BA14C jz 0x004BA195
                    if (c.eax != 0xF9611DAAu) {  // 004BA153 jz 0x004BA17B
                        if (c.eax != 0xF9611E30u) goto loc_004BA27F;  // 004BA15A jnz 0x004BA27F
                        if (c.ecx != 0) {  // 004BA162 jz 0x004BA172
                            c.edx = R32(0x8C734Cu);  // 004BA164 mov edx, [0x008C734C]
                            W32(c.ecx, c.edx);  // 004BA16A mov [ecx], edx
                            c.eax = R32(0x8C734Cu);  // 004BA16C mov eax, [0x008C734C]
                            return Ret(c);  // 004BA171 ret
                        }
                        W32(0x8C734Cu, c.edx);  // 004BA172 mov [0x008C734C], edx
                        c.eax = c.edx;  // 004BA178 mov eax, edx
                        return Ret(c);  // 004BA17A ret
                    }
                    if (c.ecx != 0) {  // 004BA17D jz 0x004BA18C
                        c.eax = R32(0x8C74A8u);  // 004BA17F mov eax, [0x008C74A8]
                        W32(c.ecx, c.eax);  // 004BA184 mov [ecx], eax
                        c.eax = R32(0x8C74A8u);  // 004BA186 mov eax, [0x008C74A8]
                        return Ret(c);  // 004BA18B ret
                    }
                    W32(0x8C74A8u, c.edx);  // 004BA18C mov [0x008C74A8], edx
                    c.eax = c.edx;  // 004BA192 mov eax, edx
                    return Ret(c);  // 004BA194 ret
                }
                if (c.ecx != 0) {  // 004BA197 jz 0x004BA1A7
                    c.edx = R32(0x8C7400u);  // 004BA199 mov edx, [0x008C7400]
                    W32(c.ecx, c.edx);  // 004BA19F mov [ecx], edx
                    c.eax = R32(0x8C7400u);  // 004BA1A1 mov eax, [0x008C7400]
                    return Ret(c);  // 004BA1A6 ret
                }
                W32(0x8C7400u, c.edx);  // 004BA1A7 mov [0x008C7400], edx
                c.eax = c.edx;  // 004BA1AD mov eax, edx
                return Ret(c);  // 004BA1AF ret
            }
            if (c.eax != 0xF9617E30u) {  // 004BA1B5 jz 0x004BA1DC
                if (c.eax != 0xF961FE30u) goto loc_004BA27F;  // 004BA1BC jnz 0x004BA27F
                if (c.ecx != 0) {  // 004BA1C4 jz 0x004BA1D3
                    c.eax = R32(0x8C7568u);  // 004BA1C6 mov eax, [0x008C7568]
                    W32(c.ecx, c.eax);  // 004BA1CB mov [ecx], eax
                    c.eax = R32(0x8C7568u);  // 004BA1CD mov eax, [0x008C7568]
                    return Ret(c);  // 004BA1D2 ret
                }
                W32(0x8C7568u, c.edx);  // 004BA1D3 mov [0x008C7568], edx
                c.eax = c.edx;  // 004BA1D9 mov eax, edx
                return Ret(c);  // 004BA1DB ret
            }
            if (c.ecx != 0) {  // 004BA1DE jz 0x004BA1EE
                c.edx = R32(0x8C7298u);  // 004BA1E0 mov edx, [0x008C7298]
                W32(c.ecx, c.edx);  // 004BA1E6 mov [ecx], edx
                c.eax = R32(0x8C7298u);  // 004BA1E8 mov eax, [0x008C7298]
                return Ret(c);  // 004BA1ED ret
            }
            W32(0x8C7298u, c.edx);  // 004BA1EE mov [0x008C7298], edx
            c.eax = c.edx;  // 004BA1F4 mov eax, edx
            return Ret(c);  // 004BA1F6 ret
        }
        if (c.ecx != 0) {  // 004BA1F9 jz 0x004BA208
            c.eax = R32(0x8C74CCu);  // 004BA1FB mov eax, [0x008C74CC]
            W32(c.ecx, c.eax);  // 004BA200 mov [ecx], eax
            c.eax = R32(0x8C74CCu);  // 004BA202 mov eax, [0x008C74CC]
            return Ret(c);  // 004BA207 ret
        }
        W32(0x8C74CCu, c.edx);  // 004BA208 mov [0x008C74CC], edx
        c.eax = c.edx;  // 004BA20E mov eax, edx
        return Ret(c);  // 004BA210 ret
    }
    if (c.eax <= 0xF96E7E30u) {  // 004BA216 jnbe 0x004BA278
        if (c.eax != 0xF96E7E30u) {  // 004BA218 jz 0x004BA25D
            if (c.eax != 0xF96E1E30u) {  // 004BA21F jz 0x004BA243
                if (c.eax != 0xF96E3E30u) goto loc_004BA27F;  // 004BA226 jnz 0x004BA27F
                if (c.ecx != 0) {  // 004BA22A jz 0x004BA23A
                    c.edx = R32(0x8C7424u);  // 004BA22C mov edx, [0x008C7424]
                    W32(c.ecx, c.edx);  // 004BA232 mov [ecx], edx
                    c.eax = R32(0x8C7424u);  // 004BA234 mov eax, [0x008C7424]
                    return Ret(c);  // 004BA239 ret
                }
                W32(0x8C7424u, c.edx);  // 004BA23A mov [0x008C7424], edx
                c.eax = c.edx;  // 004BA240 mov eax, edx
                return Ret(c);  // 004BA242 ret
            }
            if (c.ecx != 0) {  // 004BA245 jz 0x004BA254
                c.eax = R32(0x8C7370u);  // 004BA247 mov eax, [0x008C7370]
                W32(c.ecx, c.eax);  // 004BA24C mov [ecx], eax
                c.eax = R32(0x8C7370u);  // 004BA24E mov eax, [0x008C7370]
                return Ret(c);  // 004BA253 ret
            }
            W32(0x8C7370u, c.edx);  // 004BA254 mov [0x008C7370], edx
            c.eax = c.edx;  // 004BA25A mov eax, edx
            return Ret(c);  // 004BA25C ret
        }
        if (c.ecx != 0) {  // 004BA25F jz 0x004BA26F
            c.edx = R32(0x8C72BCu);  // 004BA261 mov edx, [0x008C72BC]
            W32(c.ecx, c.edx);  // 004BA267 mov [ecx], edx
            c.eax = R32(0x8C72BCu);  // 004BA269 mov eax, [0x008C72BC]
            return Ret(c);  // 004BA26E ret
        }
        W32(0x8C72BCu, c.edx);  // 004BA26F mov [0x008C72BC], edx
        c.eax = c.edx;  // 004BA275 mov eax, edx
        return Ret(c);  // 004BA277 ret
    }
    if (c.eax == 0xF96EFE30u) goto loc_004BA282;  // 004BA27D jz 0x004BA282
loc_004BA27F:
    c.eax = 0u;  // 004BA27F xor eax, eax
    return Ret(c);  // 004BA281 ret
loc_004BA282:
    if (c.ecx != 0) {  // 004BA284 jz 0x004BA293
        c.eax = R32(0x8C758Cu);  // 004BA286 mov eax, [0x008C758C]
        W32(c.ecx, c.eax);  // 004BA28B mov [ecx], eax
        c.eax = R32(0x8C758Cu);  // 004BA28D mov eax, [0x008C758C]
        return Ret(c);  // 004BA292 ret
    }
    W32(0x8C758Cu, c.edx);  // 004BA293 mov [0x008C758C], edx
    c.eax = c.edx;  // 004BA299 mov eax, edx
    return Ret(c);  // 004BA29B ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(004B9540) { decomp::LevelScript_tunisia_AnimHandles_generic_human(ctx); }
