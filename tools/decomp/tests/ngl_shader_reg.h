// made-up cases for src/decomp/ngl_shader_reg.cpp

DT_FN(00046900) DT_FN(00047230) DT_FN(00047A50) DT_FN(00047AD0) DT_FN(00047D70) DT_FN(00047D80) DT_FN(00048260)
DT_FN(000482E0) DT_FN(00048590) DT_FN(00048990) DT_FN(000489D0) DT_FN(000489E0) DT_FN(00049BF0) DT_FN(0004A860)
DT_FN(0004A870) DT_FN(0004ACA0) DT_FN(0004AD20) DT_FN(0004B080) DT_FN(0004B090) DT_FN(0004B4A0) DT_FN(0004B520)
DT_FN(0004B840) DT_FN(0004B850) DT_FN(0004BC40) DT_FN(0004BCC0) DT_FN(0004BF60) DT_FN(0004BF70) DT_FN(0004C410)
DT_FN(0004C690) DT_FN(0004CAF0) DT_FN(0004CB70) DT_FN(0004CBC0) DT_FN(0004D400) DT_FN(0004D520) DT_FN(0004D880)
DT_FN(0004D890) DT_FN(0004DCA0) DT_FN(0004DD10) DT_FN(0004DF50) DT_FN(0004DF60) DT_FN(0004E390) DT_FN(0004E410)
DT_FN(0004E6B0) DT_FN(0004E6C0) DT_FN(0004E9D0) DT_FN(0004E9E0) DT_FN(00051100) DT_FN(00051180) DT_FN(000514C0)
DT_FN(00051910) DT_FN(00051AD0) DT_FN(00051AE0) DT_FN(00052B90) DT_FN(00052C10) DT_FN(00052E50) DT_FN(00053240)
DT_FN(00053400) DT_FN(00053410) DT_FN(000543E0) DT_FN(00054460) DT_FN(000546B0) DT_FN(00054A20) DT_FN(00054A90)
DT_FN(000552D0) DT_FN(000552E0) DT_FN(0007B600) DT_FN(0007B920)

DT_SUITE(ngl_shader_reg) {
    using namespace dt;
    X86Context c;
    // the shader list, the shader flags and the instances' globals, the next shader id
    Keep k1(0x00909904, 4), k2(0x00901E80, 0x110), k3(0x009028EC, 4), k4(0x00903D60, 0x10);
    for (int k = 0; k < 40; k++) {
        Reset();
        Frame(c, live, {});
        c.ecx = Buf(0x20);
        {
            const uint32_t vt = Buf(0x10);
            W32(vt + 4, 0x000B34A0);  // the name getter's stand-in pops its argument (ret 4)
            W32(c.ecx, vt);
        }
        DT_CASE(c, base, 00046900);
        Reset();
        Frame(c, live, {});
        c.ecx = Buf(0x20);
        {
            const uint32_t vt = Buf(0x10);
            W32(vt + 4, 0x000B34A0);  // the name getter's stand-in pops its argument (ret 4)
            W32(c.ecx, vt);
        }
        DT_CASE(c, base, 00047230);
        Reset();
        Frame(c, live, {});
        c.ecx = Buf(0x20);
        {
            const uint32_t vt = Buf(0x10);
            W32(vt + 4, 0x000B34A0);  // the name getter's stand-in pops its argument (ret 4)
            W32(c.ecx, vt);
        }
        DT_CASE(c, base, 00047A50);
        Reset();
        g_seq = {MaybeZero(Buf(0x10))};
        Frame(c, live, {});
        DT_CASE(c, base, 00047AD0);
        Reset();
        Frame(c, live, {MaybeZero(Buf(8))});
        DT_CASE(c, base, 00047D70);
        Reset();
        Frame(c, live, {});
        DT_CASE(c, base, 00047D80);
        Reset();
        Frame(c, live, {});
        c.ecx = Buf(0x20);
        {
            const uint32_t vt = Buf(0x10);
            W32(vt + 4, 0x000B34A0);  // the name getter's stand-in pops its argument (ret 4)
            W32(c.ecx, vt);
        }
        DT_CASE(c, base, 00048260);
        Reset();
        g_seq = {MaybeZero(Buf(0x10))};
        Frame(c, live, {});
        DT_CASE(c, base, 000482E0);
        Reset();
        Frame(c, live, {});
        DT_CASE(c, base, 00048590);
        Reset();
        g_seq = {MaybeZero(Buf(0x10))};
        Frame(c, live, {});
        DT_CASE(c, base, 00048990);
        Reset();
        Frame(c, live, {MaybeZero(Buf(8))});
        DT_CASE(c, base, 000489D0);
        Reset();
        Frame(c, live, {});
        DT_CASE(c, base, 000489E0);
        Reset();
        g_seq = {MaybeZero(Buf(0x10))};
        Frame(c, live, {});
        DT_CASE(c, base, 00049BF0);
        Reset();
        Frame(c, live, {MaybeZero(Buf(8))});
        DT_CASE(c, base, 0004A860);
        Reset();
        Frame(c, live, {});
        DT_CASE(c, base, 0004A870);
        Reset();
        Frame(c, live, {});
        c.ecx = Buf(0x20);
        {
            const uint32_t vt = Buf(0x10);
            W32(vt + 4, 0x000B34A0);  // the name getter's stand-in pops its argument (ret 4)
            W32(c.ecx, vt);
        }
        DT_CASE(c, base, 0004ACA0);
        Reset();
        g_seq = {MaybeZero(Buf(0x10))};
        Frame(c, live, {});
        DT_CASE(c, base, 0004AD20);
        Reset();
        Frame(c, live, {MaybeZero(Buf(8))});
        DT_CASE(c, base, 0004B080);
        Reset();
        Frame(c, live, {});
        DT_CASE(c, base, 0004B090);
        Reset();
        Frame(c, live, {});
        c.ecx = Buf(0x20);
        {
            const uint32_t vt = Buf(0x10);
            W32(vt + 4, 0x000B34A0);  // the name getter's stand-in pops its argument (ret 4)
            W32(c.ecx, vt);
        }
        DT_CASE(c, base, 0004B4A0);
        Reset();
        g_seq = {MaybeZero(Buf(0x10))};
        Frame(c, live, {});
        DT_CASE(c, base, 0004B520);
        Reset();
        Frame(c, live, {MaybeZero(Buf(8))});
        DT_CASE(c, base, 0004B840);
        Reset();
        Frame(c, live, {});
        DT_CASE(c, base, 0004B850);
        Reset();
        Frame(c, live, {});
        c.ecx = Buf(0x20);
        {
            const uint32_t vt = Buf(0x10);
            W32(vt + 4, 0x000B34A0);  // the name getter's stand-in pops its argument (ret 4)
            W32(c.ecx, vt);
        }
        DT_CASE(c, base, 0004BC40);
        Reset();
        g_seq = {MaybeZero(Buf(0x10))};
        Frame(c, live, {});
        DT_CASE(c, base, 0004BCC0);
        Reset();
        Frame(c, live, {MaybeZero(Buf(8))});
        DT_CASE(c, base, 0004BF60);
        Reset();
        Frame(c, live, {});
        DT_CASE(c, base, 0004BF70);
        Reset();
        g_seq = {MaybeZero(Buf(0x10))};
        Frame(c, live, {});
        DT_CASE(c, base, 0004C410);
        Reset();
        Frame(c, live, {});
        DT_CASE(c, base, 0004C690);
        Reset();
        Frame(c, live, {});
        c.ecx = Buf(0x20);
        {
            const uint32_t vt = Buf(0x10);
            W32(vt + 4, 0x000B34A0);  // the name getter's stand-in pops its argument (ret 4)
            W32(c.ecx, vt);
        }
        DT_CASE(c, base, 0004CAF0);
        Reset();
        g_seq = {MaybeZero(Buf(0x10))};
        Frame(c, live, {});
        DT_CASE(c, base, 0004CB70);
        Reset();
        Frame(c, live, {});
        DT_CASE(c, base, 0004CBC0);
        Reset();
        Frame(c, live, {});
        c.ecx = Buf(0x20);
        {
            const uint32_t vt = Buf(0x10);
            W32(vt + 4, 0x000B34A0);  // the name getter's stand-in pops its argument (ret 4)
            W32(c.ecx, vt);
        }
        DT_CASE(c, base, 0004D400);
        Reset();
        g_seq = {MaybeZero(Buf(0x10))};
        Frame(c, live, {});
        DT_CASE(c, base, 0004D520);
        Reset();
        Frame(c, live, {MaybeZero(Buf(8))});
        DT_CASE(c, base, 0004D880);
        Reset();
        Frame(c, live, {});
        DT_CASE(c, base, 0004D890);
        Reset();
        Frame(c, live, {});
        c.ecx = Buf(0x20);
        {
            const uint32_t vt = Buf(0x10);
            W32(vt + 4, 0x000B34A0);  // the name getter's stand-in pops its argument (ret 4)
            W32(c.ecx, vt);
        }
        DT_CASE(c, base, 0004DCA0);
        Reset();
        g_seq = {MaybeZero(Buf(0x10))};
        Frame(c, live, {});
        DT_CASE(c, base, 0004DD10);
        Reset();
        Frame(c, live, {MaybeZero(Buf(8))});
        DT_CASE(c, base, 0004DF50);
        Reset();
        Frame(c, live, {});
        DT_CASE(c, base, 0004DF60);
        Reset();
        Frame(c, live, {});
        c.ecx = Buf(0x20);
        {
            const uint32_t vt = Buf(0x10);
            W32(vt + 4, 0x000B34A0);  // the name getter's stand-in pops its argument (ret 4)
            W32(c.ecx, vt);
        }
        DT_CASE(c, base, 0004E390);
        Reset();
        g_seq = {MaybeZero(Buf(0x10))};
        Frame(c, live, {});
        DT_CASE(c, base, 0004E410);
        Reset();
        Frame(c, live, {MaybeZero(Buf(8))});
        DT_CASE(c, base, 0004E6B0);
        Reset();
        Frame(c, live, {});
        DT_CASE(c, base, 0004E6C0);
        Reset();
        Frame(c, live, {MaybeZero(Buf(8))});
        DT_CASE(c, base, 0004E9D0);
        Reset();
        Frame(c, live, {});
        DT_CASE(c, base, 0004E9E0);
        Reset();
        Frame(c, live, {});
        c.ecx = Buf(0x20);
        {
            const uint32_t vt = Buf(0x10);
            W32(vt + 4, 0x000B34A0);  // the name getter's stand-in pops its argument (ret 4)
            W32(c.ecx, vt);
        }
        DT_CASE(c, base, 00051100);
        Reset();
        g_seq = {MaybeZero(Buf(0x10))};
        Frame(c, live, {});
        DT_CASE(c, base, 00051180);
        Reset();
        Frame(c, live, {});
        DT_CASE(c, base, 000514C0);
        Reset();
        g_seq = {MaybeZero(Buf(0x10))};
        Frame(c, live, {});
        DT_CASE(c, base, 00051910);
        Reset();
        Frame(c, live, {MaybeZero(Buf(8))});
        DT_CASE(c, base, 00051AD0);
        Reset();
        Frame(c, live, {});
        DT_CASE(c, base, 00051AE0);
        Reset();
        Frame(c, live, {});
        c.ecx = Buf(0x20);
        {
            const uint32_t vt = Buf(0x10);
            W32(vt + 4, 0x000B34A0);  // the name getter's stand-in pops its argument (ret 4)
            W32(c.ecx, vt);
        }
        DT_CASE(c, base, 00052B90);
        Reset();
        g_seq = {MaybeZero(Buf(0x10))};
        Frame(c, live, {});
        DT_CASE(c, base, 00052C10);
        Reset();
        Frame(c, live, {});
        DT_CASE(c, base, 00052E50);
        Reset();
        g_seq = {MaybeZero(Buf(0x10))};
        Frame(c, live, {});
        DT_CASE(c, base, 00053240);
        Reset();
        Frame(c, live, {MaybeZero(Buf(8))});
        DT_CASE(c, base, 00053400);
        Reset();
        Frame(c, live, {});
        DT_CASE(c, base, 00053410);
        Reset();
        Frame(c, live, {});
        c.ecx = Buf(0x20);
        {
            const uint32_t vt = Buf(0x10);
            W32(vt + 4, 0x000B34A0);  // the name getter's stand-in pops its argument (ret 4)
            W32(c.ecx, vt);
        }
        DT_CASE(c, base, 000543E0);
        Reset();
        g_seq = {MaybeZero(Buf(0x10))};
        Frame(c, live, {});
        DT_CASE(c, base, 00054460);
        Reset();
        Frame(c, live, {});
        DT_CASE(c, base, 000546B0);
        Reset();
        Frame(c, live, {});
        c.ecx = Buf(0x20);
        {
            const uint32_t vt = Buf(0x10);
            W32(vt + 4, 0x000B34A0);  // the name getter's stand-in pops its argument (ret 4)
            W32(c.ecx, vt);
        }
        DT_CASE(c, base, 00054A20);
        Reset();
        g_seq = {MaybeZero(Buf(0x10))};
        Frame(c, live, {});
        DT_CASE(c, base, 00054A90);
        Reset();
        Frame(c, live, {MaybeZero(Buf(8))});
        DT_CASE(c, base, 000552D0);
        Reset();
        Frame(c, live, {});
        DT_CASE(c, base, 000552E0);
        Reset();
        Frame(c, live, {});
        c.ecx = Buf(0x20);
        {
            const uint32_t vt = Buf(0x10);
            W32(vt + 4, 0x000B34A0);  // the name getter's stand-in pops its argument (ret 4)
            W32(c.ecx, vt);
        }
        DT_CASE(c, base, 0007B600);
        Reset();
        Frame(c, live, {});
        DT_CASE(c, base, 0007B920);
    }
}
