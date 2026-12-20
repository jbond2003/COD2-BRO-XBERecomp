// script / TROINA mission section, agent 1 round 69: troina level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_troina_LookupHandleByHash (00669610): a handle for a hash (a search tree of compares)
void BroLvl_troina_LookupHandleByHash(X86Context& c) {
    if (c.ecx <= 0x66E41EDDu) {  // 00669616 jnbe 0x006698CA
        if (c.ecx != 0x66E41EDDu) {  // 0066961C jz 0x006698AF
            if (c.ecx <= 0x36744B7Cu) {  // 00669628 jnbe 0x0066977F
                if (c.ecx != 0x36744B7Cu) {  // 0066962E jz 0x00669764
                    if (c.ecx <= 0x24744B7Cu) {  // 0066963A jnbe 0x006696F7
                        if (c.ecx != 0x24744B7Cu) {  // 00669640 jz 0x006696DC
                            if (c.ecx <= 0x20326153u) {  // 0066964C jnbe 0x006696B5
                                if (c.ecx != 0x20326153u) {  // 0066964E jz 0x0066969A
                                    if (c.ecx != 0x75EB9D4u) {  // 00669656 jz 0x0066967F
                                        if (c.ecx != 0x1379BE13u) goto loc_00669AFE;  // 0066965E jnz 0x00669AFE
                                        if (c.eax != 0) {  // 00669666 jz 0x00669676
                                            c.ecx = R32(0x8CA618u);  // 00669668 mov ecx, [0x008CA618]
                                            W32(c.eax, c.ecx);  // 0066966E mov [eax], ecx
                                            c.eax = R32(0x8CA618u);  // 00669670 mov eax, [0x008CA618]
                                            return Ret(c);  // 00669675 ret
                                        }
                                        W32(0x8CA618u, c.edx);  // 00669676 mov [0x008CA618], edx
                                        c.eax = c.edx;  // 0066967C mov eax, edx
                                        return Ret(c);  // 0066967E ret
                                    }
                                    if (c.eax != 0) {  // 00669681 jz 0x00669691
                                        c.edx = R32(0x8CA5D0u);  // 00669683 mov edx, [0x008CA5D0]
                                        W32(c.eax, c.edx);  // 00669689 mov [eax], edx
                                        c.eax = R32(0x8CA5D0u);  // 0066968B mov eax, [0x008CA5D0]
                                        return Ret(c);  // 00669690 ret
                                    }
                                    W32(0x8CA5D0u, c.edx);  // 00669691 mov [0x008CA5D0], edx
                                    c.eax = c.edx;  // 00669697 mov eax, edx
                                    return Ret(c);  // 00669699 ret
                                }
                                if (c.eax != 0) {  // 0066969C jz 0x006696AC
                                    c.ecx = R32(0x8CA4F8u);  // 0066969E mov ecx, [0x008CA4F8]
                                    W32(c.eax, c.ecx);  // 006696A4 mov [eax], ecx
                                    c.eax = R32(0x8CA4F8u);  // 006696A6 mov eax, [0x008CA4F8]
                                    return Ret(c);  // 006696AB ret
                                }
                                W32(0x8CA4F8u, c.edx);  // 006696AC mov [0x008CA4F8], edx
                                c.eax = c.edx;  // 006696B2 mov eax, edx
                                return Ret(c);  // 006696B4 ret
                            }
                            if (c.ecx != 0x2335546Bu) goto loc_00669AFE;  // 006696BB jnz 0x00669AFE
                            if (c.eax != 0) {  // 006696C3 jz 0x006696D3
                                c.edx = R32(0x8CA4D4u);  // 006696C5 mov edx, [0x008CA4D4]
                                W32(c.eax, c.edx);  // 006696CB mov [eax], edx
                                c.eax = R32(0x8CA4D4u);  // 006696CD mov eax, [0x008CA4D4]
                                return Ret(c);  // 006696D2 ret
                            }
                            W32(0x8CA4D4u, c.edx);  // 006696D3 mov [0x008CA4D4], edx
                            c.eax = c.edx;  // 006696D9 mov eax, edx
                            return Ret(c);  // 006696DB ret
                        }
                        if (c.eax != 0) {  // 006696DE jz 0x006696EE
                            c.ecx = R32(0x8CA5B8u);  // 006696E0 mov ecx, [0x008CA5B8]
                            W32(c.eax, c.ecx);  // 006696E6 mov [eax], ecx
                            c.eax = R32(0x8CA5B8u);  // 006696E8 mov eax, [0x008CA5B8]
                            return Ret(c);  // 006696ED ret
                        }
                        W32(0x8CA5B8u, c.edx);  // 006696EE mov [0x008CA5B8], edx
                        c.eax = c.edx;  // 006696F4 mov eax, edx
                        return Ret(c);  // 006696F6 ret
                    }
                    if (c.ecx != 0x270F12E7u) {  // 006696FD jz 0x00669749
                        if (c.ecx != 0x30744B7Cu) {  // 00669705 jz 0x0066972E
                            if (c.ecx != 0x32744B7Cu) goto loc_00669AFE;  // 0066970D jnz 0x00669AFE
                            if (c.eax != 0) {  // 00669715 jz 0x00669725
                                c.edx = R32(0x8CA540u);  // 00669717 mov edx, [0x008CA540]
                                W32(c.eax, c.edx);  // 0066971D mov [eax], edx
                                c.eax = R32(0x8CA540u);  // 0066971F mov eax, [0x008CA540]
                                return Ret(c);  // 00669724 ret
                            }
                            W32(0x8CA540u, c.edx);  // 00669725 mov [0x008CA540], edx
                            c.eax = c.edx;  // 0066972B mov eax, edx
                            return Ret(c);  // 0066972D ret
                        }
                        if (c.eax != 0) {  // 00669730 jz 0x00669740
                            c.ecx = R32(0x8CA528u);  // 00669732 mov ecx, [0x008CA528]
                            W32(c.eax, c.ecx);  // 00669738 mov [eax], ecx
                            c.eax = R32(0x8CA528u);  // 0066973A mov eax, [0x008CA528]
                            return Ret(c);  // 0066973F ret
                        }
                        W32(0x8CA528u, c.edx);  // 00669740 mov [0x008CA528], edx
                        c.eax = c.edx;  // 00669746 mov eax, edx
                        return Ret(c);  // 00669748 ret
                    }
                    if (c.eax != 0) {  // 0066974B jz 0x0066975B
                        c.edx = R32(0x8CA600u);  // 0066974D mov edx, [0x008CA600]
                        W32(c.eax, c.edx);  // 00669753 mov [eax], edx
                        c.eax = R32(0x8CA600u);  // 00669755 mov eax, [0x008CA600]
                        return Ret(c);  // 0066975A ret
                    }
                    W32(0x8CA600u, c.edx);  // 0066975B mov [0x008CA600], edx
                    c.eax = c.edx;  // 00669761 mov eax, edx
                    return Ret(c);  // 00669763 ret
                }
                if (c.eax != 0) {  // 00669766 jz 0x00669776
                    c.ecx = R32(0x8CA510u);  // 00669768 mov ecx, [0x008CA510]
                    W32(c.eax, c.ecx);  // 0066976E mov [eax], ecx
                    c.eax = R32(0x8CA510u);  // 00669770 mov eax, [0x008CA510]
                    return Ret(c);  // 00669775 ret
                }
                W32(0x8CA510u, c.edx);  // 00669776 mov [0x008CA510], edx
                c.eax = c.edx;  // 0066977C mov eax, edx
                return Ret(c);  // 0066977E ret
            }
            if (c.ecx <= 0x3F77A86Bu) {  // 00669785 jnbe 0x00669842
                if (c.ecx != 0x3F77A86Bu) {  // 0066978B jz 0x00669827
                    if (c.ecx <= 0x3C744B7Cu) {  // 00669797 jnbe 0x00669800
                        if (c.ecx != 0x3C744B7Cu) {  // 00669799 jz 0x006697E5
                            if (c.ecx != 0x38744B7Cu) {  // 006697A1 jz 0x006697CA
                                if (c.ecx != 0x3A744B7Cu) goto loc_00669AFE;  // 006697A9 jnz 0x00669AFE
                                if (c.eax != 0) {  // 006697B1 jz 0x006697C1
                                    c.edx = R32(0x8CA5A0u);  // 006697B3 mov edx, [0x008CA5A0]
                                    W32(c.eax, c.edx);  // 006697B9 mov [eax], edx
                                    c.eax = R32(0x8CA5A0u);  // 006697BB mov eax, [0x008CA5A0]
                                    return Ret(c);  // 006697C0 ret
                                }
                                W32(0x8CA5A0u, c.edx);  // 006697C1 mov [0x008CA5A0], edx
                                c.eax = c.edx;  // 006697C7 mov eax, edx
                                return Ret(c);  // 006697C9 ret
                            }
                            if (c.eax != 0) {  // 006697CC jz 0x006697DC
                                c.ecx = R32(0x8CA588u);  // 006697CE mov ecx, [0x008CA588]
                                W32(c.eax, c.ecx);  // 006697D4 mov [eax], ecx
                                c.eax = R32(0x8CA588u);  // 006697D6 mov eax, [0x008CA588]
                                return Ret(c);  // 006697DB ret
                            }
                            W32(0x8CA588u, c.edx);  // 006697DC mov [0x008CA588], edx
                            c.eax = c.edx;  // 006697E2 mov eax, edx
                            return Ret(c);  // 006697E4 ret
                        }
                        if (c.eax != 0) {  // 006697E7 jz 0x006697F7
                            c.edx = R32(0x8CA558u);  // 006697E9 mov edx, [0x008CA558]
                            W32(c.eax, c.edx);  // 006697EF mov [eax], edx
                            c.eax = R32(0x8CA558u);  // 006697F1 mov eax, [0x008CA558]
                            return Ret(c);  // 006697F6 ret
                        }
                        W32(0x8CA558u, c.edx);  // 006697F7 mov [0x008CA558], edx
                        c.eax = c.edx;  // 006697FD mov eax, edx
                        return Ret(c);  // 006697FF ret
                    }
                    if (c.ecx != 0x3E744B7Cu) goto loc_00669AFE;  // 00669806 jnz 0x00669AFE
                    if (c.eax != 0) {  // 0066980E jz 0x0066981E
                        c.ecx = R32(0x8CA570u);  // 00669810 mov ecx, [0x008CA570]
                        W32(c.eax, c.ecx);  // 00669816 mov [eax], ecx
                        c.eax = R32(0x8CA570u);  // 00669818 mov eax, [0x008CA570]
                        return Ret(c);  // 0066981D ret
                    }
                    W32(0x8CA570u, c.edx);  // 0066981E mov [0x008CA570], edx
                    c.eax = c.edx;  // 00669824 mov eax, edx
                    return Ret(c);  // 00669826 ret
                }
                if (c.eax != 0) {  // 00669829 jz 0x00669839
                    c.edx = R32(0x8CA4C8u);  // 0066982B mov edx, [0x008CA4C8]
                    W32(c.eax, c.edx);  // 00669831 mov [eax], edx
                    c.eax = R32(0x8CA4C8u);  // 00669833 mov eax, [0x008CA4C8]
                    return Ret(c);  // 00669838 ret
                }
                W32(0x8CA4C8u, c.edx);  // 00669839 mov [0x008CA4C8], edx
                c.eax = c.edx;  // 0066983F mov eax, edx
                return Ret(c);  // 00669841 ret
            }
            if (c.ecx != 0x48873823u) {  // 00669848 jz 0x00669894
                if (c.ecx != 0x4B381804u) {  // 00669850 jz 0x00669879
                    if (c.ecx != 0x5BF89259u) goto loc_00669AFE;  // 00669858 jnz 0x00669AFE
                    if (c.eax != 0) {  // 00669860 jz 0x00669870
                        c.ecx = R32(0x8CA630u);  // 00669862 mov ecx, [0x008CA630]
                        W32(c.eax, c.ecx);  // 00669868 mov [eax], ecx
                        c.eax = R32(0x8CA630u);  // 0066986A mov eax, [0x008CA630]
                        return Ret(c);  // 0066986F ret
                    }
                    W32(0x8CA630u, c.edx);  // 00669870 mov [0x008CA630], edx
                    c.eax = c.edx;  // 00669876 mov eax, edx
                    return Ret(c);  // 00669878 ret
                }
                if (c.eax != 0) {  // 0066987B jz 0x0066988B
                    c.edx = R32(0x8CA5F4u);  // 0066987D mov edx, [0x008CA5F4]
                    W32(c.eax, c.edx);  // 00669883 mov [eax], edx
                    c.eax = R32(0x8CA5F4u);  // 00669885 mov eax, [0x008CA5F4]
                    return Ret(c);  // 0066988A ret
                }
                W32(0x8CA5F4u, c.edx);  // 0066988B mov [0x008CA5F4], edx
                c.eax = c.edx;  // 00669891 mov eax, edx
                return Ret(c);  // 00669893 ret
            }
            if (c.eax != 0) {  // 00669896 jz 0x006698A6
                c.ecx = R32(0x8CA4BCu);  // 00669898 mov ecx, [0x008CA4BC]
                W32(c.eax, c.ecx);  // 0066989E mov [eax], ecx
                c.eax = R32(0x8CA4BCu);  // 006698A0 mov eax, [0x008CA4BC]
                return Ret(c);  // 006698A5 ret
            }
            W32(0x8CA4BCu, c.edx);  // 006698A6 mov [0x008CA4BC], edx
            c.eax = c.edx;  // 006698AC mov eax, edx
            return Ret(c);  // 006698AE ret
        }
        if (c.eax != 0) {  // 006698B1 jz 0x006698C1
            c.edx = R32(0x8CA5DCu);  // 006698B3 mov edx, [0x008CA5DC]
            W32(c.eax, c.edx);  // 006698B9 mov [eax], edx
            c.eax = R32(0x8CA5DCu);  // 006698BB mov eax, [0x008CA5DC]
            return Ret(c);  // 006698C0 ret
        }
        W32(0x8CA5DCu, c.edx);  // 006698C1 mov [0x008CA5DC], edx
        c.eax = c.edx;  // 006698C7 mov eax, edx
        return Ret(c);  // 006698C9 ret
    }
    if (c.ecx <= 0xC9753E9Bu) {  // 006698D0 jnbe 0x00669A27
        if (c.ecx != 0xC9753E9Bu) {  // 006698D6 jz 0x00669A0C
            if (c.ecx <= 0x8E2CDA35u) {  // 006698E2 jnbe 0x0066999F
                if (c.ecx != 0x8E2CDA35u) {  // 006698E8 jz 0x00669984
                    if (c.ecx <= 0x743FFDECu) {  // 006698F4 jnbe 0x0066995D
                        if (c.ecx != 0x743FFDECu) {  // 006698F6 jz 0x00669942
                            if (c.ecx != 0x6AE41971u) {  // 006698FE jz 0x00669927
                                if (c.ecx != 0x6F485E11u) goto loc_00669AFE;  // 00669906 jnz 0x00669AFE
                                if (c.eax != 0) {  // 0066990E jz 0x0066991E
                                    c.ecx = R32(0x8CA654u);  // 00669910 mov ecx, [0x008CA654]
                                    W32(c.eax, c.ecx);  // 00669916 mov [eax], ecx
                                    c.eax = R32(0x8CA654u);  // 00669918 mov eax, [0x008CA654]
                                    return Ret(c);  // 0066991D ret
                                }
                                W32(0x8CA654u, c.edx);  // 0066991E mov [0x008CA654], edx
                                c.eax = c.edx;  // 00669924 mov eax, edx
                                return Ret(c);  // 00669926 ret
                            }
                            if (c.eax != 0) {  // 00669929 jz 0x00669939
                                c.edx = R32(0x8CA4E0u);  // 0066992B mov edx, [0x008CA4E0]
                                W32(c.eax, c.edx);  // 00669931 mov [eax], edx
                                c.eax = R32(0x8CA4E0u);  // 00669933 mov eax, [0x008CA4E0]
                                return Ret(c);  // 00669938 ret
                            }
                            W32(0x8CA4E0u, c.edx);  // 00669939 mov [0x008CA4E0], edx
                            c.eax = c.edx;  // 0066993F mov eax, edx
                            return Ret(c);  // 00669941 ret
                        }
                        if (c.eax != 0) {  // 00669944 jz 0x00669954
                            c.ecx = R32(0x8CA5E8u);  // 00669946 mov ecx, [0x008CA5E8]
                            W32(c.eax, c.ecx);  // 0066994C mov [eax], ecx
                            c.eax = R32(0x8CA5E8u);  // 0066994E mov eax, [0x008CA5E8]
                            return Ret(c);  // 00669953 ret
                        }
                        W32(0x8CA5E8u, c.edx);  // 00669954 mov [0x008CA5E8], edx
                        c.eax = c.edx;  // 0066995A mov eax, edx
                        return Ret(c);  // 0066995C ret
                    }
                    if (c.ecx != 0x789EA53Bu) goto loc_00669AFE;  // 00669963 jnz 0x00669AFE
                    if (c.eax != 0) {  // 0066996B jz 0x0066997B
                        c.edx = R32(0x8CA60Cu);  // 0066996D mov edx, [0x008CA60C]
                        W32(c.eax, c.edx);  // 00669973 mov [eax], edx
                        c.eax = R32(0x8CA60Cu);  // 00669975 mov eax, [0x008CA60C]
                        return Ret(c);  // 0066997A ret
                    }
                    W32(0x8CA60Cu, c.edx);  // 0066997B mov [0x008CA60C], edx
                    c.eax = c.edx;  // 00669981 mov eax, edx
                    return Ret(c);  // 00669983 ret
                }
                if (c.eax != 0) {  // 00669986 jz 0x00669996
                    c.ecx = R32(0x8CA5C4u);  // 00669988 mov ecx, [0x008CA5C4]
                    W32(c.eax, c.ecx);  // 0066998E mov [eax], ecx
                    c.eax = R32(0x8CA5C4u);  // 00669990 mov eax, [0x008CA5C4]
                    return Ret(c);  // 00669995 ret
                }
                W32(0x8CA5C4u, c.edx);  // 00669996 mov [0x008CA5C4], edx
                c.eax = c.edx;  // 0066999C mov eax, edx
                return Ret(c);  // 0066999E ret
            }
            if (c.ecx != 0xB1839A57u) {  // 006699A5 jz 0x006699F1
                if (c.ecx != 0xB909F900u) {  // 006699AD jz 0x006699D6
                    if (c.ecx != 0xC9741E9Bu) goto loc_00669AFE;  // 006699B5 jnz 0x00669AFE
                    if (c.eax != 0) {  // 006699BD jz 0x006699CD
                        c.edx = R32(0x8CA5ACu);  // 006699BF mov edx, [0x008CA5AC]
                        W32(c.eax, c.edx);  // 006699C5 mov [eax], edx
                        c.eax = R32(0x8CA5ACu);  // 006699C7 mov eax, [0x008CA5AC]
                        return Ret(c);  // 006699CC ret
                    }
                    W32(0x8CA5ACu, c.edx);  // 006699CD mov [0x008CA5AC], edx
                    c.eax = c.edx;  // 006699D3 mov eax, edx
                    return Ret(c);  // 006699D5 ret
                }
                if (c.eax != 0) {  // 006699D8 jz 0x006699E8
                    c.ecx = R32(0x8CA624u);  // 006699DA mov ecx, [0x008CA624]
                    W32(c.eax, c.ecx);  // 006699E0 mov [eax], ecx
                    c.eax = R32(0x8CA624u);  // 006699E2 mov eax, [0x008CA624]
                    return Ret(c);  // 006699E7 ret
                }
                W32(0x8CA624u, c.edx);  // 006699E8 mov [0x008CA624], edx
                c.eax = c.edx;  // 006699EE mov eax, edx
                return Ret(c);  // 006699F0 ret
            }
            if (c.eax != 0) {  // 006699F3 jz 0x00669A03
                c.edx = R32(0x8CA4ECu);  // 006699F5 mov edx, [0x008CA4EC]
                W32(c.eax, c.edx);  // 006699FB mov [eax], edx
                c.eax = R32(0x8CA4ECu);  // 006699FD mov eax, [0x008CA4EC]
                return Ret(c);  // 00669A02 ret
            }
            W32(0x8CA4ECu, c.edx);  // 00669A03 mov [0x008CA4EC], edx
            c.eax = c.edx;  // 00669A09 mov eax, edx
            return Ret(c);  // 00669A0B ret
        }
        if (c.eax != 0) {  // 00669A0E jz 0x00669A1E
            c.ecx = R32(0x8CA504u);  // 00669A10 mov ecx, [0x008CA504]
            W32(c.eax, c.ecx);  // 00669A16 mov [eax], ecx
            c.eax = R32(0x8CA504u);  // 00669A18 mov eax, [0x008CA504]
            return Ret(c);  // 00669A1D ret
        }
        W32(0x8CA504u, c.edx);  // 00669A1E mov [0x008CA504], edx
        c.eax = c.edx;  // 00669A24 mov eax, edx
        return Ret(c);  // 00669A26 ret
    }
    if (c.ecx <= 0xC975DE9Bu) {  // 00669A2D jnbe 0x00669AE6
        if (c.ecx != 0xC975DE9Bu) {  // 00669A33 jz 0x00669ACB
            if (c.ecx <= 0xC9759E9Bu) {  // 00669A3F jnbe 0x00669AA8
                if (c.ecx != 0xC9759E9Bu) {  // 00669A41 jz 0x00669A8D
                    if (c.ecx != 0xC9755E9Bu) {  // 00669A49 jz 0x00669A72
                        if (c.ecx != 0xC9757E9Bu) goto loc_00669AFE;  // 00669A51 jnz 0x00669AFE
                        if (c.eax != 0) {  // 00669A59 jz 0x00669A69
                            c.edx = R32(0x8CA534u);  // 00669A5B mov edx, [0x008CA534]
                            W32(c.eax, c.edx);  // 00669A61 mov [eax], edx
                            c.eax = R32(0x8CA534u);  // 00669A63 mov eax, [0x008CA534]
                            return Ret(c);  // 00669A68 ret
                        }
                        W32(0x8CA534u, c.edx);  // 00669A69 mov [0x008CA534], edx
                        c.eax = c.edx;  // 00669A6F mov eax, edx
                        return Ret(c);  // 00669A71 ret
                    }
                    if (c.eax != 0) {  // 00669A74 jz 0x00669A84
                        c.ecx = R32(0x8CA51Cu);  // 00669A76 mov ecx, [0x008CA51C]
                        W32(c.eax, c.ecx);  // 00669A7C mov [eax], ecx
                        c.eax = R32(0x8CA51Cu);  // 00669A7E mov eax, [0x008CA51C]
                        return Ret(c);  // 00669A83 ret
                    }
                    W32(0x8CA51Cu, c.edx);  // 00669A84 mov [0x008CA51C], edx
                    c.eax = c.edx;  // 00669A8A mov eax, edx
                    return Ret(c);  // 00669A8C ret
                }
                if (c.eax != 0) {  // 00669A8F jz 0x00669A9F
                    c.edx = R32(0x8CA54Cu);  // 00669A91 mov edx, [0x008CA54C]
                    W32(c.eax, c.edx);  // 00669A97 mov [eax], edx
                    c.eax = R32(0x8CA54Cu);  // 00669A99 mov eax, [0x008CA54C]
                    return Ret(c);  // 00669A9E ret
                }
                W32(0x8CA54Cu, c.edx);  // 00669A9F mov [0x008CA54C], edx
                c.eax = c.edx;  // 00669AA5 mov eax, edx
                return Ret(c);  // 00669AA7 ret
            }
            if (c.ecx != 0xC975BE9Bu) goto loc_00669AFE;  // 00669AAE jnz 0x00669AFE
            if (c.eax != 0) {  // 00669AB2 jz 0x00669AC2
                c.ecx = R32(0x8CA564u);  // 00669AB4 mov ecx, [0x008CA564]
                W32(c.eax, c.ecx);  // 00669ABA mov [eax], ecx
                c.eax = R32(0x8CA564u);  // 00669ABC mov eax, [0x008CA564]
                return Ret(c);  // 00669AC1 ret
            }
            W32(0x8CA564u, c.edx);  // 00669AC2 mov [0x008CA564], edx
            c.eax = c.edx;  // 00669AC8 mov eax, edx
            return Ret(c);  // 00669ACA ret
        }
        if (c.eax != 0) {  // 00669ACD jz 0x00669ADD
            c.edx = R32(0x8CA57Cu);  // 00669ACF mov edx, [0x008CA57C]
            W32(c.eax, c.edx);  // 00669AD5 mov [eax], edx
            c.eax = R32(0x8CA57Cu);  // 00669AD7 mov eax, [0x008CA57C]
            return Ret(c);  // 00669ADC ret
        }
        W32(0x8CA57Cu, c.edx);  // 00669ADD mov [0x008CA57C], edx
        c.eax = c.edx;  // 00669AE3 mov eax, edx
        return Ret(c);  // 00669AE5 ret
    }
    if (c.ecx == 0xC975FE9Bu) goto loc_00669B37;  // 00669AEC jz 0x00669B37
    if (c.ecx == 0xD97BAD67u) goto loc_00669B1C;  // 00669AF4 jz 0x00669B1C
    if (c.ecx == 0xDC49456Eu) goto loc_00669B01;  // 00669AFC jz 0x00669B01
loc_00669AFE:
    c.eax = 0u;  // 00669AFE xor eax, eax
    return Ret(c);  // 00669B00 ret
loc_00669B01:
    if (c.eax != 0) {  // 00669B03 jz 0x00669B13
        c.ecx = R32(0x8CA648u);  // 00669B05 mov ecx, [0x008CA648]
        W32(c.eax, c.ecx);  // 00669B0B mov [eax], ecx
        c.eax = R32(0x8CA648u);  // 00669B0D mov eax, [0x008CA648]
        return Ret(c);  // 00669B12 ret
    }
    W32(0x8CA648u, c.edx);  // 00669B13 mov [0x008CA648], edx
    c.eax = c.edx;  // 00669B19 mov eax, edx
    return Ret(c);  // 00669B1B ret
loc_00669B1C:
    if (c.eax != 0) {  // 00669B1E jz 0x00669B2E
        c.edx = R32(0x8CA63Cu);  // 00669B20 mov edx, [0x008CA63C]
        W32(c.eax, c.edx);  // 00669B26 mov [eax], edx
        c.eax = R32(0x8CA63Cu);  // 00669B28 mov eax, [0x008CA63C]
        return Ret(c);  // 00669B2D ret
    }
    W32(0x8CA63Cu, c.edx);  // 00669B2E mov [0x008CA63C], edx
    c.eax = c.edx;  // 00669B34 mov eax, edx
    return Ret(c);  // 00669B36 ret
loc_00669B37:
    if (c.eax != 0) {  // 00669B39 jz 0x00669B49
        c.ecx = R32(0x8CA594u);  // 00669B3B mov ecx, [0x008CA594]
        W32(c.eax, c.ecx);  // 00669B41 mov [eax], ecx
        c.eax = R32(0x8CA594u);  // 00669B43 mov eax, [0x008CA594]
        return Ret(c);  // 00669B48 ret
    }
    W32(0x8CA594u, c.edx);  // 00669B49 mov [0x008CA594], edx
    c.eax = c.edx;  // 00669B4F mov eax, edx
    return Ret(c);  // 00669B51 ret
}

// BroLvl_troina_SetCrewTags (006837B0): a piece of BroScr_SetWheelSmokeFxCall_TUNISIA_2 (+0x1C20); the texts tag_leader, ejecter, tag_loader, loader, tag_passer, passer; calls ScrIface_Jump9E8, ScriptKeyTable_GetString, ScriptString_SetText, ScrField_Slot_62BEA65, BroLvl_tunisia_GetHashMapKeyField, HashMap_Index_PROLOGUE_13, ScriptKeyTable_Find, BroLvl_prologue_KeyTable_SetFromPtr; the script interface's 0x9224F4 (the same code as BroLvl_tunisia_SetCrewTags, 0x004DB660, of TUNISIA)
void BroLvl_troina_SetCrewTags(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.esp + 0xCu);  // 006837B0 mov eax, [esp+0x0C]
    c.esp = c.esp - 0x18u;  // 006837B4 sub esp, 0x18
    ua = c.eax;
    Push(c, c.ebx);  // 006837B9 push ebx
    Push(c, c.esi);  // 006837BA push esi
    Push(c, c.edi);  // 006837BB push edi
    if (ua == 0) {  // 006837BC jnz 0x006839CE
        c.esi = R32(c.esp + 0x28u);  // 006837C2 mov esi, [esp+0x28]
        Push(c, 0x7FF398u);  // 006837C6 push 0x7FF398
        Push(c, c.esi);  // 006837CB push esi
        CallAt(c, 0x0011DB20, 0x006837D1);  // 006837CC call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 006837D1 add esp, 0x04
        if (c.eax == 0) {  // 006837D6 jnz 0x006837DD
            c.eax = 0x922E94u;  // 006837D8 mov eax, 0x922E94
        }
        Push(c, 0x1B231515u);  // 006837DD push 0x1B231515
        c.ecx = c.eax;  // 006837E2 mov ecx, eax
        CallAt(c, 0x00458DA0, 0x006837E9);  // 006837E4 call 0x00458DA0
        c.ecx = c.eax;  // 006837E9 mov ecx, eax
        CallAt(c, 0x0011DD20, 0x006837F0);  // 006837EB call 0x0011DD20
        Push(c, 0x7FF390u);  // 006837F0 push 0x7FF390
        Push(c, c.ecx);  // 006837F5 push ecx
        c.eax = c.esp;  // 006837F6 mov eax, esp
        W32(c.eax, c.esi);  // 006837F8 mov [eax], esi
        CallAt(c, 0x0012C840, 0x006837FF);  // 006837FA call 0x0012C840
        c.esp = c.esp + 0x4u;  // 006837FF add esp, 0x04
        c.ecx = c.eax;  // 00683802 mov ecx, eax
        CallAt(c, 0x0011DD20, 0x00683809);  // 00683804 call 0x0011DD20
        c.eax = c.esp + 0x30u;  // 00683809 lea eax, [esp+0x30]
        Push(c, c.eax);  // 0068380D push eax
        Push(c, c.esi);  // 0068380E push esi
        W32(c.esp + 0x38u, 0xE2651DF9u);  // 0068380F mov dword ptr [esp+0x38], 0xE2651DF9
        CallAt(c, 0x0011DB20, 0x0068381C);  // 00683817 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0068381C add esp, 0x04
        if (c.eax == 0) {  // 00683821 jnz 0x00683828
            c.eax = 0x922E94u;  // 00683823 mov eax, 0x922E94
        }
        Push(c, 0xCBA2ABE2u);  // 00683828 push 0xCBA2ABE2
        c.ecx = c.eax;  // 0068382D mov ecx, eax
        CallAt(c, 0x004E9B30, 0x00683834);  // 0068382F call 0x004E9B30
        c.ecx = c.eax;  // 00683834 mov ecx, eax
        CallAt(c, 0x00461030, 0x0068383B);  // 00683836 call 0x00461030
        c.ecx = R32(0x8CD260u);  // 0068383B mov ecx, [0x008CD260]
        c.edx = c.esp + 0x30u;  // 00683841 lea edx, [esp+0x30]
        Push(c, c.edx);  // 00683845 push edx
        Push(c, c.esi);  // 00683846 push esi
        W32(c.eax, c.ecx);  // 00683847 mov [eax], ecx
        W32(c.esp + 0x38u, 0x3BDA2Eu);  // 00683849 mov dword ptr [esp+0x38], 0x3BDA2E
        CallAt(c, 0x0011DB20, 0x00683856);  // 00683851 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00683856 add esp, 0x04
        if (c.eax == 0) {  // 0068385B jnz 0x00683862
            c.eax = 0x922E94u;  // 0068385D mov eax, 0x922E94
        }
        Push(c, 0xCBA2ABE2u);  // 00683862 push 0xCBA2ABE2
        c.ecx = c.eax;  // 00683867 mov ecx, eax
        CallAt(c, 0x004E9B30, 0x0068386E);  // 00683869 call 0x004E9B30
        c.ecx = c.eax;  // 0068386E mov ecx, eax
        CallAt(c, 0x00461030, 0x00683875);  // 00683870 call 0x00461030
        c.ecx = R32(0x8CD278u);  // 00683875 mov ecx, [0x008CD278]
        c.edx = c.esp + 0x30u;  // 0068387B lea edx, [esp+0x30]
        Push(c, c.edx);  // 0068387F push edx
        Push(c, c.esi);  // 00683880 push esi
        W32(c.eax, c.ecx);  // 00683881 mov [eax], ecx
        W32(c.esp + 0x38u, 0x32AA25u);  // 00683883 mov dword ptr [esp+0x38], 0x32AA25
        CallAt(c, 0x0011DB20, 0x00683890);  // 0068388B call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00683890 add esp, 0x04
        if (c.eax == 0) {  // 00683895 jnz 0x0068389C
            c.eax = 0x922E94u;  // 00683897 mov eax, 0x922E94
        }
        Push(c, 0xCBA2ABE2u);  // 0068389C push 0xCBA2ABE2
        c.ecx = c.eax;  // 006838A1 mov ecx, eax
        CallAt(c, 0x004E9B30, 0x006838A8);  // 006838A3 call 0x004E9B30
        c.ecx = c.eax;  // 006838A8 mov ecx, eax
        CallAt(c, 0x00461030, 0x006838AF);  // 006838AA call 0x00461030
        c.ecx = R32(0x8CD23Cu);  // 006838AF mov ecx, [0x008CD23C]
        c.edx = c.esp + 0x30u;  // 006838B5 lea edx, [esp+0x30]
        Push(c, c.edx);  // 006838B9 push edx
        Push(c, c.esi);  // 006838BA push esi
        W32(c.eax, c.ecx);  // 006838BB mov [eax], ecx
        W32(c.esp + 0x38u, 0x351DE5u);  // 006838BD mov dword ptr [esp+0x38], 0x351DE5
        CallAt(c, 0x0011DB20, 0x006838CA);  // 006838C5 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 006838CA add esp, 0x04
        if (c.eax == 0) {  // 006838CF jnz 0x006838D6
            c.eax = 0x922E94u;  // 006838D1 mov eax, 0x922E94
        }
        Push(c, 0xCBA2ABE2u);  // 006838D6 push 0xCBA2ABE2
        c.ecx = c.eax;  // 006838DB mov ecx, eax
        CallAt(c, 0x004E9B30, 0x006838E2);  // 006838DD call 0x004E9B30
        c.ecx = c.eax;  // 006838E2 mov ecx, eax
        CallAt(c, 0x00461030, 0x006838E9);  // 006838E4 call 0x00461030
        c.ecx = R32(0x8CD254u);  // 006838E9 mov ecx, [0x008CD254]
        c.edx = c.esp + 0x30u;  // 006838EF lea edx, [esp+0x30]
        Push(c, c.edx);  // 006838F3 push edx
        Push(c, c.esi);  // 006838F4 push esi
        W32(c.eax, c.ecx);  // 006838F5 mov [eax], ecx
        W32(c.esp + 0x38u, 0xEF455C08u);  // 006838F7 mov dword ptr [esp+0x38], 0xEF455C08
        CallAt(c, 0x0011DB20, 0x00683904);  // 006838FF call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00683904 add esp, 0x04
        if (c.eax == 0) {  // 00683909 jnz 0x00683910
            c.eax = 0x922E94u;  // 0068390B mov eax, 0x922E94
        }
        Push(c, 0xCBA2ABE2u);  // 00683910 push 0xCBA2ABE2
        c.ecx = c.eax;  // 00683915 mov ecx, eax
        CallAt(c, 0x004E9B30, 0x0068391C);  // 00683917 call 0x004E9B30
        c.ecx = c.eax;  // 0068391C mov ecx, eax
        CallAt(c, 0x00461030, 0x00683923);  // 0068391E call 0x00461030
        c.ecx = R32(0x8CD290u);  // 00683923 mov ecx, [0x008CD290]
        c.ebx = R32(c.esp + 0x2Cu);  // 00683929 mov ebx, [esp+0x2C]
        Push(c, c.ebx);  // 0068392D push ebx
        W32(c.eax, c.ecx);  // 0068392E mov [eax], ecx
        CallAt(c, 0x0011DB20, 0x00683935);  // 00683930 call 0x0011DB20
        c.edi = c.eax;  // 00683935 mov edi, eax
        c.esp = c.esp + 0x4u;  // 00683937 add esp, 0x04
        if (c.edi == 0) {  // 0068393C jnz 0x00683943
            c.edi = 0x922E94u;  // 0068393E mov edi, 0x922E94
        }
        Push(c, 0xCC9734DCu);  // 00683943 push 0xCC9734DC
        c.ecx = c.edi;  // 00683948 mov ecx, edi
        CallAt(c, 0x0011DB70, 0x0068394F);  // 0068394A call 0x0011DB70
        if (c.eax == 0) {  // 00683951 jnz 0x00683968
            c.edx = c.esp + 0x30u;  // 00683953 lea edx, [esp+0x30]
            Push(c, c.edx);  // 00683957 push edx
            Push(c, 0xCC9734DCu);  // 00683958 push 0xCC9734DC
            c.ecx = c.edi;  // 0068395D mov ecx, edi
            W32(c.esp + 0x38u, c.eax);  // 0068395F mov [esp+0x38], eax
            CallAt(c, 0x00458E10, 0x00683968);  // 00683963 call 0x00458E10
        }
        c.xmm[0] = X86Xmm{};  // 00683968 xorps xmm0, xmm0
        Push(c, c.esi);  // 0068396B push esi
        W32(c.eax, c.esi);  // 0068396C mov [eax], esi
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0068396E movss [esp+0x10], xmm0
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00683974 movss [esp+0x14], xmm0
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0068397A movss [esp+0x18], xmm0
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00683980 movss [esp+0x1C], xmm0
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00683986 movss [esp+0x20], xmm0
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0068398C movss [esp+0x24], xmm0
        CallAt(c, 0x0011DB20, 0x00683997);  // 00683992 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00683997 add esp, 0x04
        if (c.eax == 0) {  // 0068399C jnz 0x006839A3
            c.eax = 0x922E94u;  // 0068399E mov eax, 0x922E94
        }
        Push(c, 0x1B231515u);  // 006839A3 push 0x1B231515
        c.ecx = c.eax;  // 006839A8 mov ecx, eax
        CallAt(c, 0x00458DA0, 0x006839AF);  // 006839AA call 0x00458DA0
        Push(c, 0x0u);  // 006839AF push 0x00
        c.ecx = c.esp + 0x10u;  // 006839B1 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 006839B5 push ecx
        c.edx = c.esp + 0x20u;  // 006839B6 lea edx, [esp+0x20]
        Push(c, c.edx);  // 006839BA push edx
        Push(c, c.eax);  // 006839BB push eax
        Push(c, c.ebx);  // 006839BC push ebx
        Push(c, c.esi);  // 006839BD push esi
        CallAt(c, R32(0x9224F4u), 0x006839C4);  // 006839BE call [0x009224F4]
        c.esp = c.esp + 0x18u;  // 006839C4 add esp, 0x18
        c.edi = Pop(c);  // 006839C7 pop edi
        c.esi = Pop(c);  // 006839C8 pop esi
        c.ebx = Pop(c);  // 006839C9 pop ebx
        c.esp = c.esp + 0x18u;  // 006839CA add esp, 0x18
        return Ret(c);  // 006839CD ret
    }
    if (c.eax == 0x1u) {  // 006839D1 jnz 0x00683B43
        c.esi = R32(c.esp + 0x28u);  // 006839D7 mov esi, [esp+0x28]
        Push(c, 0x7FF384u);  // 006839DB push 0x7FF384
        Push(c, c.esi);  // 006839E0 push esi
        CallAt(c, 0x0011DB20, 0x006839E6);  // 006839E1 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 006839E6 add esp, 0x04
        if (c.eax == 0) {  // 006839EB jnz 0x006839F2
            c.eax = 0x922E94u;  // 006839ED mov eax, 0x922E94
        }
        Push(c, 0x1B231515u);  // 006839F2 push 0x1B231515
        c.ecx = c.eax;  // 006839F7 mov ecx, eax
        CallAt(c, 0x00458DA0, 0x006839FE);  // 006839F9 call 0x00458DA0
        c.ecx = c.eax;  // 006839FE mov ecx, eax
        CallAt(c, 0x0011DD20, 0x00683A05);  // 00683A00 call 0x0011DD20
        Push(c, 0x7FF37Cu);  // 00683A05 push 0x7FF37C
        Push(c, c.ecx);  // 00683A0A push ecx
        c.eax = c.esp;  // 00683A0B mov eax, esp
        W32(c.eax, c.esi);  // 00683A0D mov [eax], esi
        CallAt(c, 0x0012C840, 0x00683A14);  // 00683A0F call 0x0012C840
        c.esp = c.esp + 0x4u;  // 00683A14 add esp, 0x04
        c.ecx = c.eax;  // 00683A17 mov ecx, eax
        CallAt(c, 0x0011DD20, 0x00683A1E);  // 00683A19 call 0x0011DD20
        c.eax = c.esp + 0x30u;  // 00683A1E lea eax, [esp+0x30]
        Push(c, c.eax);  // 00683A22 push eax
        Push(c, c.esi);  // 00683A23 push esi
        W32(c.esp + 0x38u, 0xE2651DF9u);  // 00683A24 mov dword ptr [esp+0x38], 0xE2651DF9
        CallAt(c, 0x0011DB20, 0x00683A31);  // 00683A2C call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00683A31 add esp, 0x04
        if (c.eax == 0) {  // 00683A36 jnz 0x00683A3D
            c.eax = 0x922E94u;  // 00683A38 mov eax, 0x922E94
        }
        Push(c, 0xCBA2ABE2u);  // 00683A3D push 0xCBA2ABE2
        c.ecx = c.eax;  // 00683A42 mov ecx, eax
        CallAt(c, 0x004E9B30, 0x00683A49);  // 00683A44 call 0x004E9B30
        c.ecx = c.eax;  // 00683A49 mov ecx, eax
        CallAt(c, 0x00461030, 0x00683A50);  // 00683A4B call 0x00461030
        c.ecx = R32(0x8CD314u);  // 00683A50 mov ecx, [0x008CD314]
        c.edx = c.esp + 0x30u;  // 00683A56 lea edx, [esp+0x30]
        Push(c, c.edx);  // 00683A5A push edx
        Push(c, c.esi);  // 00683A5B push esi
        W32(c.eax, c.ecx);  // 00683A5C mov [eax], ecx
        W32(c.esp + 0x38u, 0x3BDA2Eu);  // 00683A5E mov dword ptr [esp+0x38], 0x3BDA2E
        CallAt(c, 0x0011DB20, 0x00683A6B);  // 00683A66 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00683A6B add esp, 0x04
        if (c.eax == 0) {  // 00683A70 jnz 0x00683A77
            c.eax = 0x922E94u;  // 00683A72 mov eax, 0x922E94
        }
        Push(c, 0xCBA2ABE2u);  // 00683A77 push 0xCBA2ABE2
        c.ecx = c.eax;  // 00683A7C mov ecx, eax
        CallAt(c, 0x004E9B30, 0x00683A83);  // 00683A7E call 0x004E9B30
        c.ecx = c.eax;  // 00683A83 mov ecx, eax
        CallAt(c, 0x00461030, 0x00683A8A);  // 00683A85 call 0x00461030
        c.ecx = R32(0x8CD32Cu);  // 00683A8A mov ecx, [0x008CD32C]
        c.edx = c.esp + 0x30u;  // 00683A90 lea edx, [esp+0x30]
        Push(c, c.edx);  // 00683A94 push edx
        Push(c, c.esi);  // 00683A95 push esi
        W32(c.eax, c.ecx);  // 00683A96 mov [eax], ecx
        W32(c.esp + 0x38u, 0x32AA25u);  // 00683A98 mov dword ptr [esp+0x38], 0x32AA25
        CallAt(c, 0x0011DB20, 0x00683AA5);  // 00683AA0 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00683AA5 add esp, 0x04
        if (c.eax == 0) {  // 00683AAA jnz 0x00683AB1
            c.eax = 0x922E94u;  // 00683AAC mov eax, 0x922E94
        }
        Push(c, 0xCBA2ABE2u);  // 00683AB1 push 0xCBA2ABE2
        c.ecx = c.eax;  // 00683AB6 mov ecx, eax
        CallAt(c, 0x004E9B30, 0x00683ABD);  // 00683AB8 call 0x004E9B30
        c.ecx = c.eax;  // 00683ABD mov ecx, eax
        CallAt(c, 0x00461030, 0x00683AC4);  // 00683ABF call 0x00461030
        c.ecx = R32(0x8CD2F0u);  // 00683AC4 mov ecx, [0x008CD2F0]
        c.edx = c.esp + 0x30u;  // 00683ACA lea edx, [esp+0x30]
        Push(c, c.edx);  // 00683ACE push edx
        Push(c, c.esi);  // 00683ACF push esi
        W32(c.eax, c.ecx);  // 00683AD0 mov [eax], ecx
        W32(c.esp + 0x38u, 0x351DE5u);  // 00683AD2 mov dword ptr [esp+0x38], 0x351DE5
        CallAt(c, 0x0011DB20, 0x00683ADF);  // 00683ADA call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00683ADF add esp, 0x04
        if (c.eax == 0) {  // 00683AE4 jnz 0x00683AEB
            c.eax = 0x922E94u;  // 00683AE6 mov eax, 0x922E94
        }
        Push(c, 0xCBA2ABE2u);  // 00683AEB push 0xCBA2ABE2
        c.ecx = c.eax;  // 00683AF0 mov ecx, eax
        CallAt(c, 0x004E9B30, 0x00683AF7);  // 00683AF2 call 0x004E9B30
        c.ecx = c.eax;  // 00683AF7 mov ecx, eax
        CallAt(c, 0x00461030, 0x00683AFE);  // 00683AF9 call 0x00461030
        c.ecx = R32(0x8CD308u);  // 00683AFE mov ecx, [0x008CD308]
        c.edx = c.esp + 0x30u;  // 00683B04 lea edx, [esp+0x30]
        Push(c, c.edx);  // 00683B08 push edx
        Push(c, c.esi);  // 00683B09 push esi
        W32(c.eax, c.ecx);  // 00683B0A mov [eax], ecx
        W32(c.esp + 0x38u, 0xEF455C08u);  // 00683B0C mov dword ptr [esp+0x38], 0xEF455C08
        CallAt(c, 0x0011DB20, 0x00683B19);  // 00683B14 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00683B19 add esp, 0x04
        if (c.eax == 0) {  // 00683B1E jnz 0x00683B25
            c.eax = 0x922E94u;  // 00683B20 mov eax, 0x922E94
        }
        Push(c, 0xCBA2ABE2u);  // 00683B25 push 0xCBA2ABE2
        c.ecx = c.eax;  // 00683B2A mov ecx, eax
        CallAt(c, 0x004E9B30, 0x00683B31);  // 00683B2C call 0x004E9B30
        c.ecx = c.eax;  // 00683B31 mov ecx, eax
        CallAt(c, 0x00461030, 0x00683B38);  // 00683B33 call 0x00461030
        c.ecx = R32(0x8CD344u);  // 00683B38 mov ecx, [0x008CD344]
        goto loc_00683CB3;  // 00683B3E jmp 0x00683CB3
    }
    if (c.eax != 0x2u) goto loc_00683D16;  // 00683B46 jnz 0x00683D16
    c.esi = R32(c.esp + 0x28u);  // 00683B4C mov esi, [esp+0x28]
    Push(c, 0x7FF370u);  // 00683B50 push 0x7FF370
    Push(c, c.esi);  // 00683B55 push esi
    CallAt(c, 0x0011DB20, 0x00683B5B);  // 00683B56 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00683B5B add esp, 0x04
    if (c.eax == 0) {  // 00683B60 jnz 0x00683B67
        c.eax = 0x922E94u;  // 00683B62 mov eax, 0x922E94
    }
    Push(c, 0x1B231515u);  // 00683B67 push 0x1B231515
    c.ecx = c.eax;  // 00683B6C mov ecx, eax
    CallAt(c, 0x00458DA0, 0x00683B73);  // 00683B6E call 0x00458DA0
    c.ecx = c.eax;  // 00683B73 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00683B7A);  // 00683B75 call 0x0011DD20
    Push(c, 0x7FF368u);  // 00683B7A push 0x7FF368
    Push(c, c.ecx);  // 00683B7F push ecx
    c.eax = c.esp;  // 00683B80 mov eax, esp
    W32(c.eax, c.esi);  // 00683B82 mov [eax], esi
    CallAt(c, 0x0012C840, 0x00683B89);  // 00683B84 call 0x0012C840
    c.esp = c.esp + 0x4u;  // 00683B89 add esp, 0x04
    c.ecx = c.eax;  // 00683B8C mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00683B93);  // 00683B8E call 0x0011DD20
    c.eax = c.esp + 0x30u;  // 00683B93 lea eax, [esp+0x30]
    Push(c, c.eax);  // 00683B97 push eax
    Push(c, c.esi);  // 00683B98 push esi
    W32(c.esp + 0x38u, 0xE2651DF9u);  // 00683B99 mov dword ptr [esp+0x38], 0xE2651DF9
    CallAt(c, 0x0011DB20, 0x00683BA6);  // 00683BA1 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00683BA6 add esp, 0x04
    if (c.eax == 0) {  // 00683BAB jnz 0x00683BB2
        c.eax = 0x922E94u;  // 00683BAD mov eax, 0x922E94
    }
    Push(c, 0xCBA2ABE2u);  // 00683BB2 push 0xCBA2ABE2
    c.ecx = c.eax;  // 00683BB7 mov ecx, eax
    CallAt(c, 0x004E9B30, 0x00683BBE);  // 00683BB9 call 0x004E9B30
    c.ecx = c.eax;  // 00683BBE mov ecx, eax
    CallAt(c, 0x00461030, 0x00683BC5);  // 00683BC0 call 0x00461030
    c.ecx = R32(0x8CD368u);  // 00683BC5 mov ecx, [0x008CD368]
    c.edx = c.esp + 0x30u;  // 00683BCB lea edx, [esp+0x30]
    Push(c, c.edx);  // 00683BCF push edx
    Push(c, c.esi);  // 00683BD0 push esi
    W32(c.eax, c.ecx);  // 00683BD1 mov [eax], ecx
    W32(c.esp + 0x38u, 0x3BDA2Eu);  // 00683BD3 mov dword ptr [esp+0x38], 0x3BDA2E
    CallAt(c, 0x0011DB20, 0x00683BE0);  // 00683BDB call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00683BE0 add esp, 0x04
    if (c.eax == 0) {  // 00683BE5 jnz 0x00683BEC
        c.eax = 0x922E94u;  // 00683BE7 mov eax, 0x922E94
    }
    Push(c, 0xCBA2ABE2u);  // 00683BEC push 0xCBA2ABE2
    c.ecx = c.eax;  // 00683BF1 mov ecx, eax
    CallAt(c, 0x004E9B30, 0x00683BF8);  // 00683BF3 call 0x004E9B30
    c.ecx = c.eax;  // 00683BF8 mov ecx, eax
    CallAt(c, 0x00461030, 0x00683BFF);  // 00683BFA call 0x00461030
    c.ecx = R32(0x8CD374u);  // 00683BFF mov ecx, [0x008CD374]
    c.edx = c.esp + 0x30u;  // 00683C05 lea edx, [esp+0x30]
    Push(c, c.edx);  // 00683C09 push edx
    Push(c, c.esi);  // 00683C0A push esi
    W32(c.eax, c.ecx);  // 00683C0B mov [eax], ecx
    W32(c.esp + 0x38u, 0x32AA25u);  // 00683C0D mov dword ptr [esp+0x38], 0x32AA25
    CallAt(c, 0x0011DB20, 0x00683C1A);  // 00683C15 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00683C1A add esp, 0x04
    if (c.eax == 0) {  // 00683C1F jnz 0x00683C26
        c.eax = 0x922E94u;  // 00683C21 mov eax, 0x922E94
    }
    Push(c, 0xCBA2ABE2u);  // 00683C26 push 0xCBA2ABE2
    c.ecx = c.eax;  // 00683C2B mov ecx, eax
    CallAt(c, 0x004E9B30, 0x00683C32);  // 00683C2D call 0x004E9B30
    c.ecx = c.eax;  // 00683C32 mov ecx, eax
    CallAt(c, 0x00461030, 0x00683C39);  // 00683C34 call 0x00461030
    c.ecx = R32(0x8CD350u);  // 00683C39 mov ecx, [0x008CD350]
    c.edx = c.esp + 0x30u;  // 00683C3F lea edx, [esp+0x30]
    Push(c, c.edx);  // 00683C43 push edx
    Push(c, c.esi);  // 00683C44 push esi
    W32(c.eax, c.ecx);  // 00683C45 mov [eax], ecx
    W32(c.esp + 0x38u, 0x351DE5u);  // 00683C47 mov dword ptr [esp+0x38], 0x351DE5
    CallAt(c, 0x0011DB20, 0x00683C54);  // 00683C4F call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00683C54 add esp, 0x04
    if (c.eax == 0) {  // 00683C59 jnz 0x00683C60
        c.eax = 0x922E94u;  // 00683C5B mov eax, 0x922E94
    }
    Push(c, 0xCBA2ABE2u);  // 00683C60 push 0xCBA2ABE2
    c.ecx = c.eax;  // 00683C65 mov ecx, eax
    CallAt(c, 0x004E9B30, 0x00683C6C);  // 00683C67 call 0x004E9B30
    c.ecx = c.eax;  // 00683C6C mov ecx, eax
    CallAt(c, 0x00461030, 0x00683C73);  // 00683C6E call 0x00461030
    c.ecx = R32(0x8CD35Cu);  // 00683C73 mov ecx, [0x008CD35C]
    c.edx = c.esp + 0x30u;  // 00683C79 lea edx, [esp+0x30]
    Push(c, c.edx);  // 00683C7D push edx
    Push(c, c.esi);  // 00683C7E push esi
    W32(c.eax, c.ecx);  // 00683C7F mov [eax], ecx
    W32(c.esp + 0x38u, 0xEF455C08u);  // 00683C81 mov dword ptr [esp+0x38], 0xEF455C08
    CallAt(c, 0x0011DB20, 0x00683C8E);  // 00683C89 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00683C8E add esp, 0x04
    if (c.eax == 0) {  // 00683C93 jnz 0x00683C9A
        c.eax = 0x922E94u;  // 00683C95 mov eax, 0x922E94
    }
    Push(c, 0xCBA2ABE2u);  // 00683C9A push 0xCBA2ABE2
    c.ecx = c.eax;  // 00683C9F mov ecx, eax
    CallAt(c, 0x004E9B30, 0x00683CA6);  // 00683CA1 call 0x004E9B30
    c.ecx = c.eax;  // 00683CA6 mov ecx, eax
    CallAt(c, 0x00461030, 0x00683CAD);  // 00683CA8 call 0x00461030
    c.ecx = R32(0x8CD380u);  // 00683CAD mov ecx, [0x008CD380]
loc_00683CB3:
    c.xmm[0] = X86Xmm{};  // 00683CB3 xorps xmm0, xmm0
    Push(c, c.esi);  // 00683CB6 push esi
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00683CB7 movss [esp+0x18], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00683CBD movss [esp+0x14], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00683CC3 movss [esp+0x10], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00683CC9 movss [esp+0x24], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00683CCF movss [esp+0x20], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00683CD5 movss [esp+0x1C], xmm0
    W32(c.eax, c.ecx);  // 00683CDB mov [eax], ecx
    CallAt(c, 0x0011DB20, 0x00683CE2);  // 00683CDD call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00683CE2 add esp, 0x04
    if (c.eax == 0) {  // 00683CE7 jnz 0x00683CEE
        c.eax = 0x922E94u;  // 00683CE9 mov eax, 0x922E94
    }
    c.ecx = c.eax;  // 00683CEE mov ecx, eax
    Push(c, 0x1B231515u);  // 00683CF0 push 0x1B231515
    CallAt(c, 0x00458DA0, 0x00683CFA);  // 00683CF5 call 0x00458DA0
    Push(c, 0x0u);  // 00683CFA push 0x00
    c.edx = c.esp + 0x1Cu;  // 00683CFC lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00683D00 push edx
    c.edx = R32(c.esp + 0x34u);  // 00683D01 mov edx, [esp+0x34]
    c.ecx = c.esp + 0x14u;  // 00683D05 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00683D09 push ecx
    Push(c, c.eax);  // 00683D0A push eax
    Push(c, c.edx);  // 00683D0B push edx
    Push(c, c.esi);  // 00683D0C push esi
    CallAt(c, R32(0x9224F4u), 0x00683D13);  // 00683D0D call [0x009224F4]
    c.esp = c.esp + 0x18u;  // 00683D13 add esp, 0x18
loc_00683D16:
    c.edi = Pop(c);  // 00683D16 pop edi
    c.esi = Pop(c);  // 00683D17 pop esi
    c.ebx = Pop(c);  // 00683D18 pop ebx
    c.esp = c.esp + 0x18u;  // 00683D19 add esp, 0x18
    return Ret(c);  // 00683D1C ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00669610) { decomp::BroLvl_troina_LookupHandleByHash(ctx); }
DECOMP_FUNC(006837B0) { decomp::BroLvl_troina_SetCrewTags(ctx); }
