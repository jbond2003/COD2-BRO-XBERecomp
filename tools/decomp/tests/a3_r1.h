// cases for agent 3 round 1 (small functions of 0x1E0000 and above, without loops or calls through pointers):
// generated inputs (dt::Soup) for each, and the branch search (autotest.py) for the branches they miss
DT_FN(001E3C60) DT_FN(001E3DA0) DT_FN(001E4610) DT_FN(001E4640) DT_FN(001E4670) DT_FN(001E46A0) DT_FN(001E6300) DT_FN(001E7904)
DT_FN(001E7917) DT_FN(001E792E) DT_FN(001E7C84) DT_FN(001E7CAC) DT_FN(001E86AB) DT_FN(001E86BD) DT_FN(001E881D) DT_FN(001E8A21)
DT_FN(001E8AC7) DT_FN(001EA1BF) DT_FN(001EA228) DT_FN(001EA244) DT_FN(001EA261) DT_FN(001EAC79) DT_FN(001EAE5E) DT_FN(001ED6DB)
DT_FN(001EDFDE) DT_FN(001EE72A) DT_FN(001EEB81) DT_FN(001EECFE) DT_FN(001EF760) DT_FN(001EF783) DT_FN(001EF7DC) DT_FN(001EF7E5)
DT_FN(001EFCA8) DT_FN(001EFCB3) DT_FN(001EFEC9) DT_FN(001EFEF5) DT_FN(001EFF44) DT_FN(001EFF4E) DT_FN(001EFFA9) DT_FN(001F0098)
DT_FN(001F01DC) DT_FN(001F04BF) DT_FN(001F0662) DT_FN(001F073A) DT_FN(001F07D9) DT_FN(001F0AC5) DT_FN(001F0ACE) DT_FN(001F0B9E)
DT_FN(001F0CB8) DT_FN(001F0D14) DT_FN(001F114F) DT_FN(001F195F) DT_FN(001F1D24) DT_FN(001F2747) DT_FN(001F280F) DT_FN(001F281D)
DT_FN(001F2829) DT_FN(001F32FD) DT_FN(001F3A69) DT_FN(001F3C4F) DT_FN(001F3D99) DT_FN(001F3F45) DT_FN(001F4240) DT_FN(001F4302)
DT_FN(001F459F) DT_FN(001F4912) DT_FN(001F4D90) DT_FN(001F4DCE) DT_FN(001F503C) DT_FN(001F5158) DT_FN(001F51AE) DT_FN(001F7394)
DT_FN(001F7697) DT_FN(001F7EF4) DT_FN(001F7F00) DT_FN(001F8128) DT_FN(001F83CF) DT_FN(001F8EC6) DT_FN(001F8FCA) DT_FN(001F9064)
DT_FN(001F9348) DT_FN(001F965E) DT_FN(001FA3A4) DT_FN(001FB270) DT_FN(001FB330) DT_FN(001FB380) DT_FN(001FBEC0) DT_FN(001FD2A0)
DT_FN(003731E0) DT_FN(00376E00) DT_FN(00377A30) DT_FN(00377E00) DT_FN(00379890) DT_FN(003798A0) DT_FN(00379950) DT_FN(00379B10)
DT_FN(00379B30) DT_FN(00379B50) DT_FN(00379B70) DT_FN(00379B90) DT_FN(00379BB0) DT_FN(00379BC0) DT_FN(00379BD0) DT_FN(00379BF0)
DT_FN(00379C60) DT_FN(00379C80) DT_FN(00379CA0) DT_FN(00379CD0) DT_FN(00379CE0) DT_FN(00379D70) DT_FN(00379DA0) DT_FN(00379DB0)
DT_FN(00379DC0) DT_FN(00379DFB) DT_FN(00379E10) DT_FN(00379E1A) DT_FN(00379E24) DT_FN(00379E2E) DT_FN(00379E50) DT_FN(00379E70)

DT_SUITE(a3_r1) {
    using namespace dt;
    X86Context c;
    for (int k = 0; k < 60; k++) {
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001E3C60);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001E3DA0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001E4610);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001E4640);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001E4670);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001E46A0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001E6300);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001E7904);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001E7917);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001E792E);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001E7C84);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001E7CAC);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001E86AB);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001E86BD);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001E881D);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001E8A21);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001E8AC7);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001EA1BF);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001EA228);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001EA244);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001EA261);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001EAC79);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001EAE5E);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001ED6DB);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001EDFDE);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001EE72A);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001EEB81);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001EECFE);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001EF760);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001EF783);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001EF7DC);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001EF7E5);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001EFCA8);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001EFCB3);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001EFEC9);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001EFEF5);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001EFF44);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001EFF4E);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001EFFA9);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001F0098);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001F01DC);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001F04BF);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001F0662);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001F073A);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001F07D9);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001F0AC5);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001F0ACE);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001F0B9E);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001F0CB8);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001F0D14);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001F114F);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001F195F);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001F1D24);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001F2747);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001F280F);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001F281D);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001F2829);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001F32FD);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001F3A69);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001F3C4F);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001F3D99);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001F3F45);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001F4240);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001F4302);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001F459F);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001F4912);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001F4D90);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001F4DCE);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001F503C);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001F5158);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001F51AE);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001F7394);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001F7697);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001F7EF4);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001F7F00);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001F8128);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001F83CF);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001F8EC6);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001F8FCA);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001F9064);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001F9348);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001F965E);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001FA3A4);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001FB270);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001FB330);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001FB380);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001FBEC0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 001FD2A0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 003731E0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00376E00);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00377A30);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00377E00);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00379890);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 003798A0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00379950);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00379B10);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00379B30);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00379B50);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00379B70);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00379B90);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00379BB0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00379BC0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00379BD0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00379BF0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00379C60);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00379C80);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00379CA0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00379CD0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00379CE0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00379D70);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00379DA0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00379DB0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00379DC0);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00379DFB);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00379E10);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00379E1A);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00379E24);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00379E2E);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00379E50);
        Soup(), SoupFrame(c, live), DT_CASE(c, base, 00379E70);
    }
}
