// Reference only, not compiled: the readable versions of functions of src/decomp/qcommon/q_math.cpp. What runs is the exact version,
// written to the original's registers, under the same address (DECOMP_FUNC) in src/decomp.

// MoveTowards (002359E0): xmm0 moved from xmm1 toward it by eax over edx (rising) or ecx (falling), never past it
// (in: XMM0, XMM1, EDX, EAX, ECX)
void MoveTowards(X86Context& c) {
    if (c.xmm[0].f[0] > c.xmm[1].f[0]) {
        if (int32_t(c.edx) <= 0) goto loc_00235A23;
        c.xmm[2].f[0] = float(int32_t(c.eax));
        c.xmm[3].f[0] = float(int32_t(c.edx));
        c.xmm[2].f[0] = c.xmm[2].f[0] / c.xmm[3].f[0];
        c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[1].f[0];
        c.xmm[1] = c.xmm[2];
        if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_00235A20;
        return Ret(c);
    }
    if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_00235A20;
    if (int32_t(c.ecx) <= 0) goto loc_00235A23;
    c.xmm[2].f[0] = float(int32_t(c.eax));
    c.xmm[3].f[0] = float(int32_t(c.ecx));
    c.xmm[2].f[0] = c.xmm[2].f[0] / c.xmm[3].f[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];
    if (c.xmm[0].f[0] > c.xmm[1].f[0]) goto loc_00235A23;
loc_00235A20:
    c.xmm[0] = c.xmm[1];
loc_00235A23:
    return Ret(c);
}

// Mat3_RotateInPlace (0024C770): the vector at ecx through the 3x3 matrix at eax, in place (in: ECX, EAX)
void Mat3_RotateInPlace(X86Context& c) {
    LoadSS(c, 1, R32(c.ecx + 0x4u));
    LoadSS(c, 2, R32(c.ecx + 0x8u));
    LoadSS(c, 3, R32(c.eax + 0x8u));
    LoadSS(c, 4, R32(c.eax + 0x4u));
    LoadSS(c, 0, R32(c.ecx));
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[4].f[0];
    LoadSS(c, 4, R32(c.eax));
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[0].f[0];
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[4].f[0];
    W32(c.ecx, c.xmm[3].u[0]);
    LoadSS(c, 3, R32(c.eax + 0x14u));
    LoadSS(c, 4, R32(c.eax + 0x10u));
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[4].f[0];
    LoadSS(c, 4, R32(c.eax + 0xCu));
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[0].f[0];
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[4].f[0];
    W32(c.ecx + 0x4u, c.xmm[3].u[0]);
    LoadSS(c, 3, R32(c.eax + 0x20u));
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];
    LoadSS(c, 2, R32(c.eax + 0x1Cu));
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.eax + 0x18u));
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[2].f[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[1].f[0];
    W32(c.ecx + 0x8u, c.xmm[3].u[0]);
    return Ret(c);
}

DECOMP_FUNC(002359E0) { decomp::MoveTowards(ctx); }

// Lerp (00293230): xmm1 plus (xmm0 less xmm1) times the argument (in: XMM0, XMM1)
void Lerp(X86Context& c) {
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    return Ret(c);
}

// LerpAngle (00294270): from xmm1 to xmm0 by the argument fraction, the shorter way round (in: XMM0, XMM1)
void LerpAngle(X86Context& c) {
    float fa = 0, fb = 0;
    c.xmm[2] = c.xmm[0];
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];
    fa = c.xmm[2].f[0]; fb = F(0x83EB60u);
    LoadSS(c, 2, R32(0x83EBCCu));
    if (fa > fb) {
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];
    }
    LoadSS(c, 4, R32(0x83EBD0u));
    c.xmm[3] = c.xmm[0];
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[1].f[0];
    if (c.xmm[4].f[0] > c.xmm[3].f[0]) {
        c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];
    }
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    return Ret(c);
}

// MatrixMultiplyVec (00294500): the vector at ecx through the 3x3 matrix at eax (rows), into edx (in: EAX, ECX, EDX)
void MatrixMultiplyVec(X86Context& c) {
    LoadSS(c, 0, R32(c.eax + 0x4u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.ecx + 0x4u);
    LoadSS(c, 1, R32(c.eax + 0x8u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx + 0x8u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.ecx));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    W32(c.edx, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax + 0xCu));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.ecx);
    LoadSS(c, 1, R32(c.eax + 0x10u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.eax + 0x14u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx + 0x8u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    W32(c.edx + 0x4u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax + 0x18u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.ecx);
    LoadSS(c, 1, R32(c.eax + 0x1Cu));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.eax + 0x20u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx + 0x8u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    W32(c.edx + 0x8u, c.xmm[0].u[0]);
    return Ret(c);
}

// MatrixMultiplyVec2 (00295840): the vector at ecx through the 3x3 matrix at eax (rows), into edx (a second copy)
// (in: EAX, ECX, EDX)
void MatrixMultiplyVec2(X86Context& c) {
    LoadSS(c, 0, R32(c.eax + 0x4u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.ecx + 0x4u);
    LoadSS(c, 1, R32(c.eax + 0x8u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx + 0x8u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.ecx));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    W32(c.edx, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax + 0xCu));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.ecx);
    LoadSS(c, 1, R32(c.eax + 0x10u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.eax + 0x14u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx + 0x8u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    W32(c.edx + 0x4u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax + 0x18u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.ecx);
    LoadSS(c, 1, R32(c.eax + 0x1Cu));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.eax + 0x20u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx + 0x8u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    W32(c.edx + 0x8u, c.xmm[0].u[0]);
    return Ret(c);
}

// VectorMA (00295A20): edx plus ecx times xmm0 into eax (in: ECX, XMM0, EDX, EAX)
void VectorMA(X86Context& c) {
    LoadSS(c, 1, R32(c.ecx));
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] + F(c.edx);
    W32(c.eax, c.xmm[1].u[0]);
    LoadSS(c, 1, R32(c.ecx + 0x4u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] + F(c.edx + 0x4u);
    W32(c.eax + 0x4u, c.xmm[1].u[0]);
    LoadSS(c, 1, R32(c.ecx + 0x8u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] + F(c.edx + 0x8u);
    W32(c.eax + 0x8u, c.xmm[1].u[0]);
    return Ret(c);
}

// VectorScale (00295A60): ecx times xmm0 into eax (in: ECX, XMM0, EAX)
void VectorScale(X86Context& c) {
    LoadSS(c, 1, R32(c.ecx));
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    W32(c.eax, c.xmm[1].u[0]);
    LoadSS(c, 1, R32(c.ecx + 0x4u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    W32(c.eax + 0x4u, c.xmm[1].u[0]);
    LoadSS(c, 1, R32(c.ecx + 0x8u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    W32(c.eax + 0x8u, c.xmm[1].u[0]);
    return Ret(c);
}

// VectorAdd (00295AB0): edx plus ecx into eax (in: EDX, ECX, EAX)
void VectorAdd(X86Context& c) {
    LoadSS(c, 0, R32(c.edx));
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.ecx);
    W32(c.eax, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.edx + 0x4u));
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.ecx + 0x4u);
    W32(c.eax + 0x4u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.edx + 0x8u));
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.ecx + 0x8u);
    W32(c.eax + 0x8u, c.xmm[0].u[0]);
    return Ret(c);
}

// DotProduct (00295B10): the dot product of eax and ecx in xmm0 (in: ECX, EAX)
void DotProduct(X86Context& c) {
    LoadSS(c, 0, R32(c.ecx + 0x8u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.eax + 0x8u);
    LoadSS(c, 1, R32(c.ecx + 0x4u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.ecx));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    return Ret(c);
}

DECOMP_FUNC(00293230) { decomp::Lerp(ctx); }

DECOMP_FUNC(00294270) { decomp::LerpAngle(ctx); }

DECOMP_FUNC(00294500) { decomp::MatrixMultiplyVec(ctx); }

DECOMP_FUNC(00295840) { decomp::MatrixMultiplyVec2(ctx); }

DECOMP_FUNC(00295A20) { decomp::VectorMA(ctx); }

DECOMP_FUNC(00295A60) { decomp::VectorScale(ctx); }

DECOMP_FUNC(00295AB0) { decomp::VectorAdd(ctx); }

DECOMP_FUNC(00295B10) { decomp::DotProduct(ctx); }

// Matrix33_Inverse (00294E80): the inverse of a 3x3 matrix (eax) into ecx: the cofactors divided by the determinant
// (in: EAX, ECX)
void Matrix33_Inverse(X86Context& c) {
    LoadSS(c, 1, R32(c.eax + 0x10u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x20u);
    LoadSS(c, 0, R32(c.eax + 0x1Cu));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.eax + 0x14u);
    LoadSS(c, 3, R32(c.eax + 0x1Cu));
    c.xmm[3].f[0] = c.xmm[3].f[0] * F(c.eax + 0x8u);
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];
    LoadSS(c, 0, R32(c.eax + 0x4u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.eax + 0x20u);
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[3].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.eax + 0xCu);
    LoadSS(c, 3, R32(c.eax + 0x8u));
    c.xmm[3].f[0] = c.xmm[3].f[0] * F(c.eax + 0x10u);
    c.xmm[2] = c.xmm[1];
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(c.eax);
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];
    LoadSS(c, 0, R32(c.eax + 0x4u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.eax + 0x14u);
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[3].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.eax + 0x18u);
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[0].f[0];
    LoadSS(c, 0, R32(0x83EB20u));
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[2].f[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    W32(c.ecx, c.xmm[1].u[0]);
    LoadSS(c, 2, R32(c.eax + 0x4u));
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(c.eax + 0x20u);
    LoadSS(c, 1, R32(c.eax + 0x1Cu));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x8u);
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];
    c.xmm[1] = X86Xmm{};
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[0].f[0];
    c.xmm[3] = c.xmm[1];
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[2].f[0];
    W32(c.ecx + 0x4u, c.xmm[3].u[0]);
    LoadSS(c, 2, R32(c.eax + 0x4u));
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(c.eax + 0x14u);
    LoadSS(c, 3, R32(c.eax + 0x8u));
    c.xmm[3].f[0] = c.xmm[3].f[0] * F(c.eax + 0x10u);
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[3].f[0];
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[0].f[0];
    W32(c.ecx + 0x8u, c.xmm[2].u[0]);
    LoadSS(c, 2, R32(c.eax + 0xCu));
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(c.eax + 0x20u);
    LoadSS(c, 3, R32(c.eax + 0x18u));
    c.xmm[3].f[0] = c.xmm[3].f[0] * F(c.eax + 0x14u);
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[3].f[0];
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[0].f[0];
    c.xmm[3] = c.xmm[1];
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[2].f[0];
    W32(c.ecx + 0xCu, c.xmm[3].u[0]);
    LoadSS(c, 2, R32(c.eax));
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(c.eax + 0x20u);
    LoadSS(c, 3, R32(c.eax + 0x8u));
    c.xmm[3].f[0] = c.xmm[3].f[0] * F(c.eax + 0x18u);
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[3].f[0];
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[0].f[0];
    W32(c.ecx + 0x10u, c.xmm[2].u[0]);
    LoadSS(c, 2, R32(c.eax));
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(c.eax + 0x14u);
    LoadSS(c, 3, R32(c.eax + 0x8u));
    c.xmm[3].f[0] = c.xmm[3].f[0] * F(c.eax + 0xCu);
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[3].f[0];
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[0].f[0];
    c.xmm[3] = c.xmm[1];
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[2].f[0];
    W32(c.ecx + 0x14u, c.xmm[3].u[0]);
    LoadSS(c, 2, R32(c.eax + 0x1Cu));
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(c.eax + 0xCu);
    LoadSS(c, 3, R32(c.eax + 0x18u));
    c.xmm[3].f[0] = c.xmm[3].f[0] * F(c.eax + 0x10u);
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[3].f[0];
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[0].f[0];
    W32(c.ecx + 0x18u, c.xmm[2].u[0]);
    LoadSS(c, 2, R32(c.eax + 0x1Cu));
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(c.eax);
    LoadSS(c, 3, R32(c.eax + 0x4u));
    c.xmm[3].f[0] = c.xmm[3].f[0] * F(c.eax + 0x18u);
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[3].f[0];
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[0].f[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];
    W32(c.ecx + 0x1Cu, c.xmm[1].u[0]);
    LoadSS(c, 1, R32(c.eax + 0x10u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax);
    LoadSS(c, 2, R32(c.eax + 0x4u));
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(c.eax + 0xCu);
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    W32(c.ecx + 0x20u, c.xmm[1].u[0]);
    return Ret(c);
}

DECOMP_FUNC(00294E80) { decomp::Matrix33_Inverse(ctx); }

// Vec4_LengthX87 (002AE320): the length of the 4D vector at eax on the x87 stack (in: EAX)
void Vec4_LengthX87(X86Context& c) {
    x87_push(c, double(F(c.eax + 0xCu)));
    x87_push(c, double(F(c.eax + 0x8u)));
    x87_push(c, double(F(c.eax + 0x4u)));
    x87_push(c, double(F(c.eax)));
    { double v = ST_eng_small6(c, 0); x87_push(c, v); }
    { double s = ST_eng_small6(c, 1); double d = ST_eng_small6(c, 0); ST_eng_small6(c, 0) = x87_prec(c, (d * s)); }
    { double v = ST_eng_small6(c, 2); x87_push(c, v); }
    { double s = ST_eng_small6(c, 3); double d = ST_eng_small6(c, 0); ST_eng_small6(c, 0) = x87_prec(c, (d * s)); }
    { double s = ST_eng_small6(c, 0); double d = ST_eng_small6(c, 1); ST_eng_small6(c, 1) = x87_prec(c, (d + s)); x87_pop(c); }
    { double v = ST_eng_small6(c, 3); x87_push(c, v); }
    { double s = ST_eng_small6(c, 4); double d = ST_eng_small6(c, 0); ST_eng_small6(c, 0) = x87_prec(c, (d * s)); }
    { double s = ST_eng_small6(c, 0); double d = ST_eng_small6(c, 1); ST_eng_small6(c, 1) = x87_prec(c, (d + s)); x87_pop(c); }
    { double v = ST_eng_small6(c, 4); x87_push(c, v); }
    { double s = ST_eng_small6(c, 5); double d = ST_eng_small6(c, 0); ST_eng_small6(c, 0) = x87_prec(c, (d * s)); }
    { double s = ST_eng_small6(c, 0); double d = ST_eng_small6(c, 1); ST_eng_small6(c, 1) = x87_prec(c, (d + s)); x87_pop(c); }
    { ST_eng_small6(c, 0) = x87_prec(c, std::sqrt(ST_eng_small6(c, 0))); }
    { ST_eng_small6(c, 4) = ST_eng_small6(c, 0); x87_pop(c); }
    { ST_eng_small6(c, 0) = ST_eng_small6(c, 0); x87_pop(c); }
    { ST_eng_small6(c, 0) = ST_eng_small6(c, 0); x87_pop(c); }
    { ST_eng_small6(c, 0) = ST_eng_small6(c, 0); x87_pop(c); }
    return Ret(c);
}

// Math_OneMinusSqrtOneMinus (002AFD60): 1 - sqrt(1 - x) of the argument on the x87 stack
void Math_OneMinusSqrtOneMinus(X86Context& c) {
    x87_push(c, double(F(0x83EB20u)));
    { uint32_t ea = (uint32_t)(c.esp + 0x4u); double s = (double)kernel::G<float>(ea); double d = ST_eng_small6(c, 0); ST_eng_small6(c, 0) = x87_prec(c, (d - s)); }
    { ST_eng_small6(c, 0) = x87_prec(c, std::sqrt(ST_eng_small6(c, 0))); }
    { uint32_t ea = (uint32_t)(0x83EB20u); double s = (double)kernel::G<float>(ea); double d = ST_eng_small6(c, 0); ST_eng_small6(c, 0) = x87_prec(c, (s - d)); }
    return Ret(c);
}

DECOMP_FUNC(002AFD60) { decomp::Math_OneMinusSqrtOneMinus(ctx); }

// Math_AcosClamped (002978E0): the arc cosine (_CIacos, 0x1F0FF4, x87) of the argument, returned in xmm0; pi
// (0x83ED00) when above pi or below -pi (0x83ED48)
void Math_AcosClamped(X86Context& c) {
    double da = 0, db = 0;
    x87_push(c, double(F(c.esp + 0x4u)));
    CallAt(c, 0x001F0FF4, 0x002978E9);
    FstpF_qcom_small6(c, c.esp + 0x4u);
    x87_push(c, double(F(c.esp + 0x4u)));
    FstpF_qcom_small6(c, c.esp + 0x4u);
    x87_push(c, double(F(0x83ED00u)));
    x87_push(c, double(F(c.esp + 0x4u)));
    da = ST_qcom_small6(c, 0); db = ST_qcom_small6(c, 1); x87_pop(c);
    { ST_qcom_small6(c, 0) = ST_qcom_small6(c, 0); x87_pop(c); }
    if (!(da > db)) {
        LoadSS(c, 1, R32(0x83ED48u));
        LoadSS(c, 0, R32(c.esp + 0x4u));
        if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_00297920;
    }
    LoadSS(c, 0, R32(0x83ED00u));
loc_00297920:
    return Ret(c);
}

DECOMP_FUNC(002978E0) { decomp::Math_AcosClamped(ctx); }
