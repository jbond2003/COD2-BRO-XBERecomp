// Reference only, not compiled: the readable versions of functions of src/decomp/renderer/tr_main.cpp. What runs is the exact version,
// written to the original's registers, under the same address (DECOMP_FUNC) in src/decomp.

// RE_EndFrame: nglEndFrame (0x64ec0), then on into 0x234cf0
DECOMP_FUNC(00235FE0) {
    decomp::CallAt(ctx, 0x00064EC0, 0x00235FE5);
    decomp::Jump(ctx, 0x00234CF0);
}

// ResourceManager_ClearSlot (ecx manager, slot; ret 4): the slot's entry (+4) cleared
DECOMP_FUNC(002368B0) {
    ctx.eax = decomp::R32(ctx.esp + 4);
    decomp::W32(ctx.ecx + ctx.eax * 4 + 4, 0);
    decomp::Ret(ctx, 4);
}

// R_TransformPoint (00235730): the point at eax through the 3x4 matrix at 0x95E568, into ecx (in: EAX, ECX)
void R_TransformPoint(X86Context& c) {
    LoadSS(c, 0, R32(c.eax));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x95E574u);
    LoadSS(c, 1, R32(0x95E58Cu));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x8u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(0x95E580u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x95E568u);
    W32(c.ecx, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x95E578u);
    LoadSS(c, 1, R32(0x95E590u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x8u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(0x95E584u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x95E56Cu);
    W32(c.ecx + 0x4u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x95E57Cu);
    LoadSS(c, 1, R32(0x95E594u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x8u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(0x95E588u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x95E570u);
    W32(c.ecx + 0x8u, c.xmm[0].u[0]);
    return Ret(c);
}

// R_RotateVector (002357F0): the vector at eax through the 3x3 part of the matrix at 0x95E568, into ecx (in: EAX,
// ECX)
void R_RotateVector(X86Context& c) {
    LoadSS(c, 0, R32(c.eax));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x95E574u);
    LoadSS(c, 1, R32(0x95E58Cu));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x8u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(0x95E580u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    W32(c.ecx, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x95E578u);
    LoadSS(c, 1, R32(0x95E590u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x8u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(0x95E584u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    W32(c.ecx + 0x4u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x95E57Cu);
    LoadSS(c, 1, R32(0x95E594u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x8u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(0x95E588u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    W32(c.ecx + 0x8u, c.xmm[0].u[0]);
    return Ret(c);
}

// R_InverseTransformPoint (00236280): the point at edx less the matrix origin (eax+0x30) through the transposed 3x3
// matrix at eax, into ecx (in: EDX, EAX, ECX)
void R_InverseTransformPoint(X86Context& c) {
    LoadSS(c, 1, R32(c.edx + 0x4u));
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.eax + 0x34u);
    LoadSS(c, 2, R32(c.edx + 0x8u));
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.eax + 0x38u);
    LoadSS(c, 3, R32(c.eax + 0x8u));
    LoadSS(c, 4, R32(c.eax + 0x4u));
    LoadSS(c, 0, R32(c.edx));
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.eax + 0x30u);
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[4].f[0];
    LoadSS(c, 4, R32(c.eax));
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[0].f[0];
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[4].f[0];
    W32(c.ecx, c.xmm[3].u[0]);
    LoadSS(c, 3, R32(c.eax + 0x18u));
    LoadSS(c, 4, R32(c.eax + 0x14u));
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[4].f[0];
    LoadSS(c, 4, R32(c.eax + 0x10u));
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[0].f[0];
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[4].f[0];
    W32(c.ecx + 0x4u, c.xmm[3].u[0]);
    LoadSS(c, 3, R32(c.eax + 0x28u));
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];
    LoadSS(c, 2, R32(c.eax + 0x24u));
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.eax + 0x20u));
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[2].f[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[1].f[0];
    W32(c.ecx + 0x8u, c.xmm[3].u[0]);
    return Ret(c);
}

// R_TransformPointByMatrix (00236320): the point at ecx through the 4x3 matrix at eax (rows +0, +0x10, +0x20, origin
// +0x30), into edx (in: EAX, ECX, EDX)
void R_TransformPointByMatrix(X86Context& c) {
    LoadSS(c, 0, R32(c.eax + 0x20u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.ecx + 0x8u);
    LoadSS(c, 1, R32(c.eax + 0x10u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.ecx));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.eax + 0x30u);
    W32(c.edx, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax + 0x4u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.ecx);
    LoadSS(c, 1, R32(c.eax + 0x24u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx + 0x8u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.eax + 0x14u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.eax + 0x34u);
    W32(c.edx + 0x4u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax + 0x8u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.ecx);
    LoadSS(c, 1, R32(c.eax + 0x28u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx + 0x8u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.eax + 0x18u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.eax + 0x38u);
    W32(c.edx + 0x8u, c.xmm[0].u[0]);
    return Ret(c);
}

DECOMP_FUNC(00235730) { decomp::R_TransformPoint(ctx); }

DECOMP_FUNC(002357F0) { decomp::R_RotateVector(ctx); }

DECOMP_FUNC(00236280) { decomp::R_InverseTransformPoint(ctx); }

DECOMP_FUNC(00236320) { decomp::R_TransformPointByMatrix(ctx); }

// one cofactor of a 4x4 inverse: (p1 + p2 + p3) - (q1 + q2 + q3), each sum left to right
float Cofactor(float p1, float p2, float p3, float q1, float q2, float q3) {
    float p = p1 + p2;
    p = p + p3;
    float q = q1 + q2;
    q = q + q3;
    return p - q;
}

// MatrixInverse4x4: in in eax, out in ecx
DECOMP_FUNC(00294610) {
    decomp::MatrixInverse4x4(ctx, ctx.eax, ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// eax the point count; cdecl (count, points)
DECOMP_FUNC(00238C50) {
    decomp::R_ClipPortalWinding(ctx);
    decomp::ReturnCdecl(ctx);
}

// the scene cleared for a new view: the counts of entities, lights and polygons put back to where this frame's
// earlier scenes ended
void RE_ClearScene() {
    title_global<uint32_t>(0x0095E6BC) = title_global<uint32_t>(0x0095E628);
    title_global<uint32_t>(0x0095E710) = title_global<uint32_t>(0x0095E60C);
    title_global<uint32_t>(0x0095E6F4) = title_global<uint32_t>(0x0095E738);
}

// the frame's lists emptied (each head pointing at itself) and every scene count cleared
void R_ClearFrameLists() {
    const uint32_t be = title_global<uint32_t>(kBackEnd);
    at<uint32_t>(be, 4) = be + 8;
    at<uint32_t>(be, 0xC) = be + 4;
    at<uint32_t>(be, 8) = 0;
    at<uint32_t>(be, 0) = 0;
    at<uint32_t>(be, 0x14) = be + 0x18;
    at<uint32_t>(be, 0x1C) = be + 0x14;
    title_global<uint32_t>(0x0095E708) = 0;
    title_global<uint32_t>(0x0095E628) = 0;
    title_global<uint32_t>(0x0095E6BC) = 0;
    title_global<uint32_t>(0x0095E60C) = 0;
    title_global<uint32_t>(0x0095E710) = 0;
    at<uint32_t>(be, 0x10) = 0;
    at<uint32_t>(be, 0x18) = 0;
    title_global<uint32_t>(0x0095E738) = 0;
    title_global<uint32_t>(0x0095E6F4) = 0;
    title_global<uint32_t>(0x0095E6E8) = 0;
}

// the far cull distance: none (0) unless above 0
void RE_SetFarCullDist(float dist) {
    title_global<float>(kFarCull) = 0.0f >= dist ? 0.0f : dist;
}

// the far cull distance in use: the client's when it is beyond the view's own (+0x1c of the view at 0x0095e378)
float RE_GetFarCullDist() {
    const float view = at<float>(title_global<uint32_t>(0x0095E378), 0x1C);
    const float far = title_global<float>(kFarCull);
    return far > view ? far : view;
}

// the world map: the world data block (0x00988bd8) made current, given the map's load handle
void RE_LoadWorldMap() {
    title_global<uint32_t>(0x0095E608) = 0x00988BD8;
    title_global<uint32_t>(0x00988CD8) = title_global<uint32_t>(0x0095F6B8);
}

// an entity put last on the frame's scene list in a cell, while the renderer is up; its type (+0) must be below 16
// (ri.Error at 0x0095e634 otherwise). Returns the node, 0 when the renderer is down; `last` the old last node
uint32_t R_AddRefEntityToScene(uint32_t ent, uint32_t cell, uint32_t& last) {
    if (!title_global<uint32_t>(0x0095E390)) return 0;
    const int32_t type = at<int32_t>(ent, 0);
    if (type < 0 || type >= 0x10) Call(title_global<uint32_t>(0x0095E634), {1, 0x0083BEF8, uint32_t(type)});
    const uint32_t node = ent - 0x80;
    const uint32_t be = title_global<uint32_t>(kBackEnd);
    last = LinkEntity(node, cell, be + 4, be);
    return node;
}

// an entity's orientation: the model types 0, 1 and 2 (+0x80) get it worked out by R_RotateForEntity (0x237120:
// eax the entity, esi the out, edi the view); any other has the view's own (0x7c bytes at +0x7c) copied. Returns
// the eax R_RotateForEntity leaves, the entity after a copy
uint32_t R_SetupEntityOrientation(uint32_t ent, uint32_t view, uint32_t out) {
    const uint32_t type = at<uint32_t>(ent, 0x80);
    if (type == 1 || type == 2 || type == 0) {
        StackDepth push_esi_edi(8);
        return CallRegs(0x00237120, {{&X86Context::eax, ent}, {&X86Context::esi, out}, {&X86Context::edi, view}}, {});
    }
    for (uint32_t i = 0; i < 0x7C; i += 4) at<uint32_t>(out, i) = at<uint32_t>(view, 0x7C + i);
    return ent;
}

// a string's printed length: a color code (^ and a digit) is not counted, nor is the character after it (the game's
// loop steps past it). `end` the byte the count stopped at (past a terminator that ends a color code)
uint32_t Q_PrintStrlen(uint32_t str, uint32_t& end) {
    uint32_t p = str;
    uint32_t count = 0;
    if (at<uint8_t>(p, 0)) {
        uint8_t c;
        do {
            bool code = false;
            if (at<uint8_t>(p, 0) == '^') {
                const int8_t next = at<int8_t>(p, 1);
                if (next && next != '^' && next >= '0' && next <= '9') code = true;
            }
            if (code) {
                p += 2;
            } else {
                count++;
            }
            c = at<uint8_t>(p, 1);
            p++;
        } while (c);
    }
    end = p;
    return count;
}

CullResult R_CullPointAndRadius(uint32_t point, float radius) {
    CullResult r{};
    if (at<uint32_t>(title_global<uint32_t>(0x0095E6C8), 0x20)) {
        r.result = 1;
        return r;
    }
    r.tested = true;
    r.neg_radius = 0.0f - radius;
    for (uint32_t plane = 0x0095E518; plane < 0x0095E568; plane += 0x14) {
        float d = at<float>(plane, 0) * at<float>(point, 0);
        float t = at<float>(plane, 8) * at<float>(point, 8);
        d = d + t;
        t = at<float>(point, 4) * at<float>(plane, 4);
        d = d + t;
        d = d - at<float>(plane, 0xC);
        r.dist = d, r.product = t;
        if (r.neg_radius > d) {
            r.result = 2;
            return r;
        }
        if (radius >= d) r.clipped = 1;
    }
    r.result = r.clipped != 0;
    return r;
}

// a point in the entity's space (the matrix at 0x0095e568: its origin, then three axes) put in the world, then culled
// as R_CullPointAndRadius. `local` the world point's three floats (the game's stack); xmm0 and xmm1 as the last
// sums leave them when no plane is tested
CullResult R_CullLocalPointAndRadius(uint32_t point, float radius, uint32_t local, float& last_sum, float& last_product) {
    const float x = at<float>(point, 0), y = at<float>(point, 4), z = at<float>(point, 8);
    float out[3];
    for (uint32_t i = 0; i < 3; i++) {
        float s = x * g(0x0095E574 + i * 4);
        float t = g(0x0095E58C + i * 4) * z;
        s = s + t;
        t = g(0x0095E580 + i * 4) * y;
        s = s + t;
        s = s + g(0x0095E568 + i * 4);
        out[i] = s;
        last_sum = s, last_product = t;
    }
    for (uint32_t i = 0; i < 3; i++) at<float>(local, i * 4) = out[i];
    return R_CullPointAndRadius(local, radius);
}

// an entity's level of detail distance: its distance from the view origin (0x0095e3a0) scaled by the LOD scale and
// bias (0x0095e4d0, 0x0095e4cc), divided by the entity's own scale (+0x38) unless that is 0; x87 at the game's
// precision, the distance through the C library's square root. `flags` the ah lahf leaves from the scale's compare,
// `eax` the square root's
float R_EntityLodDistance(uint32_t ent, uint8_t& flags, uint32_t& eax) {
    X86Context& ctx = *t_ctx;
    const float dx = float(X87(double(g(0x0095E3A0)) - double(at<float>(ent, 0x3C))));
    const float dy = float(X87(double(g(0x0095E3A4)) - double(at<float>(ent, 0x40))));
    const float dz = float(X87(double(g(0x0095E3A8)) - double(at<float>(ent, 0x44))));
    double sum = X87(double(dz) * double(dz));
    sum = X87(sum + X87(double(dy) * double(dy)));
    sum = X87(sum + X87(double(dx) * double(dx)));
    float dist;
    {
        StackDepth locals(0x10);
        x87_push(ctx, sum);
        eax = Call(kCrtSqrt, {});
        dist = float(X87_ST(0));
        x87_pop(ctx);
    }
    const float scale = at<float>(ent, 0x38), zero = g(0x0083EAFC);
    flags = scale != scale || zero != zero ? 0x47 : scale < zero ? 0x03 : scale == zero ? 0x42 : 0x02;
    float lod = float(X87(X87(double(g(0x0095E4D0)) * double(dist)) + double(g(0x0095E4CC))));
    if (!(scale == zero)) lod = lod / scale;
    return lod;
}

float R_LodDistanceForRadius(uint32_t model, float radius, LodRegs& r) {
    for (uint32_t i = 0; i < 4; i++) {
        const float d = at<float>(model, 0x30 + i * 4) - g(0x0095E3A0 + i * 4);
        r.sq[i] = d * d;
    }
    float s = r.sq[0] + r.sq[1];
    s = s + r.sq[2];
    r.sq[0] = s;
    const float zero = g(0x0082E680);
    r.zero = s == zero || s != s || zero != zero;
    if (r.zero) {
        r.length = s;
    } else {
        const float inv = 1.0f / std::sqrt(s);
        const float x = s * inv;
        r.scaled = x;
        r.xr = x * inv;
        float y = g(0x0082E660) - r.xr;
        y = y * x;
        y = y * g(0x0082E670);
        r.length = y;
    }
    float result = g(0x0095E4D0) * r.length;
    result = result + g(0x0095E4CC);
    return result / radius;
}

int32_t CM_CellForPoint(uint32_t point, CellWalk& w) {
    w = CellWalk{};
    uint32_t node = at<uint32_t>(title_global<uint32_t>(0x0095F6B8), 0xC);
    if (at<uint16_t>(node, 0) == 0xFFFF) {
        w.split = true;
        while (at<int16_t>(node, 2) < 0) {
            const uint32_t plane = at<uint32_t>(node, 4);
            const float m0 = at<float>(point, 0) * at<float>(plane, 0);
            const float m1 = at<float>(point, 4) * at<float>(plane, 4);
            const float m2 = at<float>(point, 8) * at<float>(plane, 8);
            float d = m0 + m1;
            d = d + m2;
            d = d - at<float>(plane, 0xC);
            w.tested = true;
            w.dist = d, w.plane_dist = at<float>(plane, 0xC), w.product1 = m1;
            w.side = d > 0.0f ? 0 : 1;
            node = at<uint32_t>(node, 8 + w.side * 4);
            if (at<uint16_t>(node, 0) != 0xFFFF) break;
        }
    }
    return at<int16_t>(node, 2);
}

// the fog of the frame's view (when on, 0x008db100) handed to the current scene: its start (0x0095f698), end
// (0x008db104), 0x0095f69c and half its density (0x008db108), then its color (0x008db10c..0x008db114). Returns the
// eax the game's code leaves: the fog switch when off, else the last call's
uint32_t R_SetupFog() {
    X86Context& ctx = *t_ctx;
    if (!title_global<uint32_t>(0x008DB100)) return 0;
    const float half = g(0x008DB108) * g(0x0083EB24);
    ctx.eax = title_global<uint32_t>(0x0095F69C);
    ctx.edx = title_global<uint32_t>(0x0095F698);
    ctx.ecx = title_global<uint32_t>(0x008DB104);
    SetXmm_tr_main(ctx, 0, Bits(half));
    Call(0x0005E4D0, {ctx.edx, ctx.ecx, ctx.eax, Bits(half)});
    {
        StackDepth pushed(0x10);
        ctx.eax = title_global<uint32_t>(0x008DB114);
        ctx.ecx = title_global<uint32_t>(0x008DB110);
        ctx.edx = title_global<uint32_t>(0x008DB10C);
        return Call(0x0005EB60, {ctx.edx, ctx.ecx, ctx.eax});
    }
}

// a font's text height at a scale: the font (by the call at 0x0095e6b4, given the font and the scale times the
// screen scale 0x008db12c) measured on "M"-like text 0x0083c4d4 by nglGetTextSizef (0x66310). The game's code keeps
// the scaled size in the scale's own argument slot (`scale_slot`). Returns the height's bits
uint32_t RE_TextHeight(uint32_t font, uint32_t scale_slot) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    const float scaled = g(0x008DB12C) * at<float>(scale_slot, 0);
    uint32_t handle;
    {
        StackDepth locals(8);
        ctx.eax = font;
        SetXmm_tr_main(ctx, 0, Bits(scaled));
        handle = Call(title_global<uint32_t>(0x0095E6B4), {font, Bits(scaled)});
    }
    at<float>(scale_slot, 0) = float(X87(double(g(0x008DB12C)) * double(at<float>(scale_slot, 0))));
    const uint32_t size = at<uint32_t>(scale_slot, 0);
    {
        StackDepth locals(0x10);
        ctx.eax = handle, ctx.ecx = entry - 8, ctx.edx = entry - 4;
        Call(0x00066310, {handle, entry - 4, entry - 8, size, size, 0x0083C4D4});
    }
    return at<uint32_t>(entry - 8, 0);
}

// a 2D picture added to the current scene (when there is one, 0x0090259c) as a quad of the frame: (x, y) to
// (x + w, y + h), texture coordinates (s0, t0) to (s1, t1), the color RE_SetColor kept (0x0095e6d0) and the shader as
// its texture; the quad is built in the game's frame (0x64 bytes) by the NGL quad calls and copied by
// nglListAddQuad. Returns the eax the game's code leaves: 0 with no scene, else nglListAddQuad's
uint32_t RE_StretchPic(const uint32_t a[9]) {
    X86Context& ctx = *t_ctx;
    if (!title_global<uint32_t>(0x0090259C)) return 0;
    const uint32_t quad = ctx.esp - 0x64;
    StackDepth frame(0x64);
    ctx.eax = quad;
    Call(0x0005DDB0, {quad});  // nglInitQuad
    const float x1 = std::bit_cast<float>(a[0]) + std::bit_cast<float>(a[2]);
    const float y1 = std::bit_cast<float>(a[1]) + std::bit_cast<float>(a[3]);
    ctx.eax = quad, ctx.ecx = a[1], ctx.edx = a[0];
    SetXmm_tr_main(ctx, 0, Bits(x1));
    Call(0x0005DED0, {quad, a[0], a[1], Bits(x1), Bits(y1)});  // nglSetQuadRect
    StackDepth rect_args(0x14);
    ctx.eax = a[5], ctx.ecx = a[4], ctx.edx = quad;
    Call(0x0005DE60, {quad, a[4], a[5], a[6], a[7]});  // the texture coordinates
    StackDepth uv_args(0x14);
    ctx.eax = title_global<uint32_t>(0x0095E6D0), ctx.ecx = quad, ctx.edx = quad;
    Call(0x0005DEB0, {quad, ctx.eax});  // nglSetQuadColor
    StackDepth color_args(8);
    at<uint32_t>(quad, 0x60) = a[8];
    ctx.eax = quad, ctx.ecx = quad, ctx.edx = a[8];
    return Call(0x0005E270, {quad});  // nglListAddQuad
}

// a picture at (x, y, w, h) with its shader: the rectangle put in screen space by the call at 0x0095e6b0 (on the
// arguments in place), then drawn whole by RE_StretchPic (0x2360f0). Returns its eax
uint32_t R_DrawPic(uint32_t args) {
    X86Context& ctx = *t_ctx;
    ctx.eax = args, ctx.ecx = args + 8, ctx.edx = args + 4;
    Call(title_global<uint32_t>(0x0095E6B0), {args, args + 4, args + 8, args + 0xC});
    StackDepth pushed(0x10);
    const uint32_t x = at<uint32_t>(args, 0), y = at<uint32_t>(args, 4), w = at<uint32_t>(args, 8);
    const uint32_t h = at<uint32_t>(args, 0xC), shader = at<uint32_t>(args, 0x10);
    ctx.eax = w, ctx.ecx = y, ctx.edx = x;
    return Call(0x002360F0, {x, y, w, h, 0, 0, 0x3F800000, 0x3F800000, shader});
}

// the color for the pictures that follow (0x0095e6d0, A8R8G8B8 from four floats times 255 at 0x0083eb8c, through
// the C library's _ftol), white (-1) for none. Returns the last _ftol's eax (the caller's with none)
uint32_t RE_SetColor(uint32_t rgba, uint32_t eax) {
    X86Context& ctx = *t_ctx;
    if (!rgba) {
        title_global<uint32_t>(0x0095E6D0) = 0xFFFFFFFF;
        return eax;
    }
    uint32_t color = 0;
    const uint32_t order[4] = {0xC, 0, 4, 8};
    for (uint32_t i = 0; i < 4; i++) {
        if (i) color <<= 8;
        x87_push(ctx, X87(double(at<float>(rgba, order[i])) * double(g(0x0083EB8C))));
        eax = CallRegs(0x001F0BF4, {{&X86Context::esi, rgba}, {&X86Context::edi, color}}, {});  // _ftol
        color |= eax;
    }
    title_global<uint32_t>(0x0095E6D0) = color;
    return eax;
}

// a cell's static models (its list at +0x34: +0 the model, +4 the next) each added once a frame: a model whose
// frame stamp (+0xe4) is not this frame (0x0095e39c) gets it and goes to R_AddStaticModel (0x2438b0, eax the model),
// counted at 0x0095c190. Returns the eax the game's code leaves (lahf's ah from the last compare)
uint32_t R_AddCellModels(uint32_t cell, uint32_t eax) {
    X86Context& ctx = *t_ctx;
    for (uint32_t link = at<uint32_t>(cell, 0x34); link; link = at<uint32_t>(link, 4)) {
        const uint32_t model = at<uint32_t>(link, 0);
        const float frame = float(title_global<int32_t>(0x0095E39C));
        const float stamp = at<float>(model, 0xE4);
        ctx.xmm[0].f[0] = frame;
        SetXmm_tr_main(ctx, 1, Bits(stamp));
        const uint8_t flags = stamp != stamp ? 0x47 : stamp < frame ? 0x03 : stamp == frame ? 0x42 : 0x02;
        eax = (eax & 0xFFFF00FFu) | (uint32_t(flags) << 8);
        if (stamp == frame) continue;
        at<float>(model, 0xE4) = frame;
        eax = CallEax(0x002438B0, model, {});
        title_global<uint32_t>(0x0095C190) += 1;
    }
    return eax;
}

// an instance's color (four floats, or none) put in the frame's scratch memory (0x009025a8, 16-aligned) and its slot
// (0x00902908) marked in the instance's state (+0: a mask at +0, the slots' pointers from +8). Returns the copy (0
// when the scratch pointer was 0); `state` the state as read again for the slot's store
uint32_t R_SetInstanceColor(uint32_t color, uint32_t inst, uint32_t& state) {
    const uint32_t copy = (title_global<uint32_t>(0x009025A8) + 0xF) & ~0xFu;
    title_global<uint32_t>(0x009025A8) = copy + 0x10;
    if (copy) {
        // through xmm0, which keeps it
        for (uint32_t i = 0; i < 4; i++) t_ctx->xmm[0].u[i] = at<uint32_t>(color, i * 4);
        for (uint32_t i = 0; i < 0x10; i += 4) at<uint32_t>(copy, i) = t_ctx->xmm[0].u[i / 4];
    }
    const uint32_t mask = at<uint32_t>(inst, 0);
    const uint32_t slot = title_global<uint32_t>(0x00902908);
    const uint32_t bits = at<uint32_t>(mask, 0) | (1u << (slot & 31));
    const uint32_t second = at<uint32_t>(mask, 4);
    at<uint32_t>(mask, 0) = bits;
    at<uint32_t>(mask, 4) = second;
    state = at<uint32_t>(inst, 0);
    at<uint32_t>(state, 8 + slot * 4) = copy;
    return copy;
}

// the lighting a model cached (+0 its ambient color, +0x60 its count of directional lights: their colors from +0xc,
// 16 bytes each, their directions from +0x3c, 12 bytes each) handed to NGL: the ambient color (nglSetAmbientColor
// 0x6f8d0), then each light (nglAddDirectionalLight 0x6f960, light set -1) from 16-byte copies in the game's frame.
// Returns the light count (eax)
uint32_t R_ApplyCachedLighting(uint32_t lighting) {
    X86Context& ctx = *t_ctx;
    const uint32_t frame = ((ctx.esp - 4) & ~15u);
    const uint32_t dir = frame - 0x10, color = frame - 0x20;
    {
        const uint32_t saved = ctx.esp;
        ctx.esp = frame - 0x30;
        ctx.eax = at<uint32_t>(lighting, 8), ctx.ecx = at<uint32_t>(lighting, 4), ctx.edx = at<uint32_t>(lighting, 0);
        Call(0x0006F8D0, {ctx.edx, ctx.ecx, ctx.eax});
        ctx.esp = saved;
    }
    const int32_t count = at<int32_t>(lighting, 0x60);
    at<uint32_t>(frame - 0x24, 0) = 0;
    if (count <= 0) return uint32_t(count);
    int32_t i = 0;
    do {
        for (uint32_t k = 0; k < 0x10; k += 4) {
            at<uint32_t>(dir, k) = at<uint32_t>(lighting, 0x3C + i * 0xC + k);
            at<uint32_t>(color, k) = at<uint32_t>(lighting, 0xC + i * 0x10 + k);
        }
        for (uint32_t k = 0; k < 4; k++) ctx.xmm[0].u[k] = at<uint32_t>(color, k * 4);
        const uint32_t saved = ctx.esp;
        ctx.esp = frame - 0x30;
        ctx.eax = color, ctx.ecx = dir;
        Call(0x0006F960, {0xFFFFFFFF, dir, color});
        ctx.esp = saved;
        i++;
        at<int32_t>(frame - 0x24, 0) = i;
    } while (i < at<int32_t>(lighting, 0x60));
    return uint32_t(i);
}

// the renderer's default configuration (glConfig at 0x0095e740): its strings, 640 x 480, 60 Hz, the rest cleared
void GLimp_Init() {
    title_global<uint32_t>(0x0095E760) = 0x18;
    title_global<uint32_t>(0x0095E764) = 0x18;
    title_global<uint32_t>(0x0095E774) = title_global<uint32_t>(0x0083EB20);
    title_global<uint32_t>(0x0095E740) = 0x0083C0E8;
    title_global<uint32_t>(0x0095E744) = 0x0083C0D8;
    title_global<uint32_t>(0x0095E748) = 0x0083C0CC;
    title_global<uint32_t>(0x0095E74C) = 0x0083C0A8;
    title_global<uint32_t>(0x0095E750) = 0x0083C0A0;
    title_global<uint32_t>(0x0095E754) = 0x200;
    title_global<uint32_t>(0x0095E758) = 2;
    title_global<uint32_t>(0x0095E75C) = 8;
    title_global<uint32_t>(0x0095E768) = 8;
    title_global<uint32_t>(0x0095E76C) = 0;
    title_global<uint32_t>(0x0095E770) = 0;
    for (uint32_t a = 0x0095E778; a <= 0x0095E7C0; a += 4) title_global<uint32_t>(a) = 0;
    title_global<uint32_t>(0x0095E7C4) = 0x280;
    title_global<uint32_t>(0x0095E7C8) = 0x1E0;
    title_global<uint32_t>(0x0095E7CC) = title_global<uint32_t>(0x0083EB80);
    title_global<uint32_t>(0x0095E7D0) = 0x3C;
    title_global<uint32_t>(0x0095E7D4) = 0;
    title_global<uint32_t>(0x0095E7D8) = 0;
    title_global<uint32_t>(0x0095E7DC) = 0;
}

// the fog pass queued: a scene pushed (nglPushScene 0x62fc0) with no clearing (0x5e430, 0x5e4b0, 0x5e490 each 0), the
// fog's draw R_DrawFogPass (0x45850) put on it as a custom node with the sort key (1, 0.0) kept in the game's frame,
// and the scene popped (0x5e730). Returns its eax
uint32_t R_AddFogPass() {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    const uint32_t key = entry - 8;
    at<uint32_t>(key, 0) = 1;
    at<float>(key, 4) = 0.0f;
    SetXmm_tr_main(ctx, 0, 0);
    ctx.esp = key;
    Call(0x00062FC0, {0});
    ctx.esp -= 4;
    Call(0x0005E430, {0});
    ctx.esp -= 4;
    Call(0x0005E4B0, {0});
    ctx.esp -= 4;
    Call(0x0005E490, {0});
    ctx.esp -= 4;
    ctx.eax = key;
    Call(0x00062A10, {0x00045850, 0, key});
    ctx.esp -= 0xC;
    const uint32_t eax = Call(0x0005E730, {});
    ctx.esp = entry;
    return eax;
}

PortalCull R_CullPortal(uint32_t portal, uint32_t count, uint32_t planes) {
    PortalCull r{};
    r.plane = planes;
    if (!count) return r;
    const uint32_t points = at<uint32_t>(portal, 0x18);
    const uint32_t n = at<uint32_t>(portal, 0x1C);
    for (uint32_t left = count; left; left--, r.plane += 0x14) {
        uint32_t p = points, k = n;
        for (; k; k--, p += 0x10) {
            float d = at<float>(p, 8) * at<float>(r.plane, 8);
            float t = at<float>(p, 4) * at<float>(r.plane, 4);
            d = d + t;
            t = at<float>(p, 0) * at<float>(r.plane, 0);
            d = d + t;
            r.tested = true, r.dot = d, r.product = t;
            if (d > at<float>(r.plane, 0xC)) break;
        }
        r.points_left = k;
        if (!k) {
            r.result = 1;
            return r;
        }
    }
    return r;
}

// a filled rectangle drawn with a shader: a quad built in the game's frame (nglInitQuad, its texture the shader,
// corners (x0, y0) and (x1, y1), the color A8R8G8B8 from the four floats at `color` times 255 through _ftol) added to
// the current scene (nglListAddQuad). Returns its eax
uint32_t R_DrawFilledRect(uint32_t color, const uint32_t a[5]) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    const uint32_t quad = entry - 0x64;
    ctx.esp = entry - 0x68;
    ctx.eax = quad;
    Call(0x0005DDB0, {quad});  // nglInitQuad
    ctx.esp = entry - 0x6C;
    ctx.ecx = a[4], ctx.edx = quad;
    Call(0x0005DF20, {quad, a[4]});  // nglSetQuadTexture
    ctx.esp = entry - 0x74;
    ctx.eax = a[0], ctx.ecx = quad, ctx.edx = a[1];
    Call(0x0005DED0, {quad, a[0], a[1], a[2], a[3]});  // nglSetQuadRect
    ctx.esp = entry - 0x88;
    uint32_t packed = 0, eax = 0;
    const uint32_t order[4] = {0xC, 0, 4, 8};
    for (uint32_t i = 0; i < 4; i++) {
        if (i) packed <<= 8;
        x87_push(ctx, X87(double(at<float>(color, order[i])) * double(g(0x0083EB8C))));
        eax = CallRegs(0x001F0BF4, {{&X86Context::edi, packed}}, {});  // _ftol
        packed |= eax;
    }
    const uint32_t saved_edi = ctx.edi;
    ctx.edi = packed;
    ctx.eax = eax, ctx.edx = quad;
    Call(0x0005DEB0, {quad, packed});  // nglSetQuadColor
    ctx.esp = entry - 0x90;
    ctx.eax = quad;
    const uint32_t r = Call(0x0005E270, {quad});  // nglListAddQuad
    ctx.edi = saved_edi;
    ctx.esp = entry;
    return r;
}

// the default lighting: a directional light down the direction kept at 0x0098bc70 (0, c, c, 0 with c at 0x0083ef70,
// set once) in the default color (0x0098bc60: 0x0083ef64..0x0083ef6c and 0, set once; flags at 0x0098bc80) times the
// constant at 0x0083ef60, and the ambient color the default color times the scale at 0x008db118. Returns the eax
// nglSetAmbientColor leaves
uint32_t R_SetDefaultLighting() {
    X86Context& ctx = *t_ctx;
    const uint32_t frame = (ctx.esp - 4) & ~15u;
    uint32_t flags = title_global<uint32_t>(0x0098BC80);
    if (!(flags & 1)) {
        flags |= 1;
        const uint32_t c = title_global<uint32_t>(0x0083EF70);
        title_global<uint32_t>(0x0098BC80) = flags;
        const uint32_t dir[4] = {0, c, c, 0};
        for (uint32_t i = 0; i < 4; i++) title_global<uint32_t>(0x0098BC70 + i * 4) = dir[i];
    }
    if (!(flags & 2)) {
        flags |= 2;
        title_global<uint32_t>(0x0098BC80) = flags;
        const uint32_t col[4] = {title_global<uint32_t>(0x0083EF64), title_global<uint32_t>(0x0083EF68),
                                 title_global<uint32_t>(0x0083EF6C), 0};
        for (uint32_t i = 0; i < 4; i++) title_global<uint32_t>(0x0098BC60 + i * 4) = col[i];
    }
    const uint32_t local = frame - 0x30;
    const float scale = g(0x0083EF60);
    X86Xmm color;
    for (uint32_t i = 0; i < 4; i++) color.f[i] = g(0x0098BC60 + i * 4) * scale;
    for (uint32_t i = 0; i < 4; i++) at<uint32_t>(local, i * 4) = color.u[i];
    ctx.esp = local;
    ctx.eax = local;
    for (uint32_t i = 0; i < 4; i++) ctx.xmm[0].f[i] = scale;
    ctx.xmm[1] = color;
    Call(0x0006F960, {0xFFFFFFFF, 0x0098BC70, local});  // nglAddDirectionalLight
    const float ambient_scale = g(0x008DB118);
    X86Xmm ambient;
    for (uint32_t i = 0; i < 4; i++) ambient.f[i] = g(0x0098BC60 + i * 4) * ambient_scale;
    for (uint32_t slot : {local, frame - 0x20, frame - 0x10})
        for (uint32_t i = 0; i < 4; i++) at<uint32_t>(slot, i * 4) = ambient.u[i];
    ctx.esp = frame - 0x3C;
    ctx.eax = ambient.u[0], ctx.ecx = ambient.u[2], ctx.edx = ambient.u[1];
    ctx.xmm[0] = ambient;
    for (uint32_t i = 0; i < 4; i++) ctx.xmm[1].f[i] = ambient_scale;
    const uint32_t eax = Call(0x0006F8D0, {ambient.u[0], ambient.u[1], ambient.u[2]});  // nglSetAmbientColor
    return eax;
}

// RE_ClearScene: eax, ecx and edx the three counts
DECOMP_FUNC(00234CC0) {
    decomp::RE_ClearScene();
    ctx.eax = decomp::title_global<uint32_t>(0x0095E628);
    ctx.ecx = decomp::title_global<uint32_t>(0x0095E60C);
    ctx.edx = decomp::title_global<uint32_t>(0x0095E738);
    decomp::ReturnCdecl(ctx);
}

// R_ClearFrameLists: eax the back end data, ecx 0, edx its view model list's first node field
DECOMP_FUNC(00234CF0) {
    decomp::R_ClearFrameLists();
    ctx.eax = decomp::title_global<uint32_t>(decomp::kBackEnd);
    ctx.ecx = 0;
    ctx.edx = ctx.eax + 0x18;
    decomp::ReturnCdecl(ctx);
}

// RE_SetFarCullDist (dist; cdecl): xmm0 0, xmm1 the distance
DECOMP_FUNC(00235DC0) {
    const float dist = decomp::ArgF(ctx, 0);
    decomp::RE_SetFarCullDist(dist);
    ctx.xmm[0].u[0] = 0, ctx.xmm[0].u[1] = 0, ctx.xmm[0].u[2] = 0, ctx.xmm[0].u[3] = 0;
    ctx.xmm[1].u[0] = decomp::Bits(dist), ctx.xmm[1].u[1] = 0, ctx.xmm[1].u[2] = 0, ctx.xmm[1].u[3] = 0;
    decomp::ReturnCdecl(ctx);
}

// RE_GetFarCullDist: the result on the x87 stack; eax the view, xmm0 and xmm1 the view's and the client's distances
DECOMP_FUNC(00235E90) {
    const float result = decomp::RE_GetFarCullDist();
    ctx.eax = decomp::title_global<uint32_t>(0x0095E378);
    ctx.xmm[0].u[0] = decomp::at<uint32_t>(ctx.eax, 0x1C), ctx.xmm[0].u[1] = 0, ctx.xmm[0].u[2] = 0, ctx.xmm[0].u[3] = 0;
    ctx.xmm[1].u[0] = decomp::title_global<uint32_t>(decomp::kFarCull), ctx.xmm[1].u[1] = 0, ctx.xmm[1].u[2] = 0, ctx.xmm[1].u[3] = 0;
    x87_push(ctx, result);
    decomp::ReturnCdecl(ctx);
}

// RE_LoadWorldMap: eax the load handle
DECOMP_FUNC(00236230) {
    decomp::RE_LoadWorldMap();
    ctx.eax = decomp::title_global<uint32_t>(0x0095F6B8);
    decomp::ReturnCdecl(ctx);
}

// R_AddRefEntityToScene (esi the entity, the cell on the stack; cdecl): eax the node, ecx the back end data, edx
// the old last node; eax 0 when the renderer is down
DECOMP_FUNC(00238820) {
    uint32_t last = 0;
    const uint32_t node = decomp::R_AddRefEntityToScene(ctx.esi, decomp::Arg(ctx, 0), last);
    if (!node) {
        ctx.eax = 0;
    } else {
        ctx.eax = node, ctx.ecx = decomp::title_global<uint32_t>(decomp::kBackEnd), ctx.edx = last;
    }
    decomp::ReturnCdecl(ctx);
}

// R_SetupEntityOrientation (eax the entity, ecx the view, edx the out): ecx 0 after a copy, eax as R_RotateForEntity
// leaves it
DECOMP_FUNC(00238880) {
    const uint32_t type = decomp::at<uint32_t>(ctx.eax, 0x80);
    ctx.eax = decomp::R_SetupEntityOrientation(ctx.eax, ctx.ecx, ctx.edx);
    if (!(type == 1 || type == 2 || type == 0)) ctx.ecx = 0;
    decomp::ReturnCdecl(ctx);
}

// Q_PrintStrlen (edx the string): eax the count, edx where it stopped, cl 0
DECOMP_FUNC(00235CC0) {
    uint32_t end = 0;
    ctx.eax = decomp::Q_PrintStrlen(ctx.edx, end);
    ctx.edx = end;
    ctx.ecx &= ~0xFFu;
    decomp::ReturnCdecl(ctx);
}

// R_CullPointAndRadius's registers: eax the result, edx whether a plane crossed; xmm0, xmm1 and xmm3 the last
// plane's distance, minus the radius and the last product
void SetCullRegs(X86Context& ctx, const decomp::CullResult& r) {
    ctx.eax = r.result;
    ctx.edx = r.clipped;
    if (r.tested) {
        decomp::SetXmm_tr_main(ctx, 0, decomp::Bits(r.dist));
        decomp::SetXmm_tr_main(ctx, 1, decomp::Bits(r.neg_radius));
        decomp::SetXmm_tr_main(ctx, 3, decomp::Bits(r.product));
    }
}

// R_CullPointAndRadius (ecx the point, xmm2 the radius)
DECOMP_FUNC(00235890) {
    SetCullRegs(ctx, decomp::R_CullPointAndRadius(ctx.ecx, ctx.xmm[2].f[0]));
    decomp::ReturnCdecl(ctx);
}

// R_CullLocalPointAndRadius (eax the point, xmm2 the radius): the world point on the game's stack, ecx its address
DECOMP_FUNC(00235910) {
    const uint32_t local = ctx.esp - 0xC;
    float sum = 0, product = 0;
    const decomp::CullResult r = decomp::R_CullLocalPointAndRadius(ctx.eax, ctx.xmm[2].f[0], local, sum, product);
    decomp::SetXmm_tr_main(ctx, 0, decomp::Bits(sum));
    decomp::SetXmm_tr_main(ctx, 1, decomp::Bits(product));
    ctx.ecx = local;
    SetCullRegs(ctx, r);
    decomp::ReturnCdecl(ctx);
}

// R_EntityLodDistance (esi the entity): xmm0 the distance, ah the flags of the scale's compare
DECOMP_FUNC(00238750) {
    uint8_t flags = 0;
    uint32_t eax = 0;
    const float lod = decomp::R_EntityLodDistance(ctx.esi, flags, eax);
    ctx.eax = eax;
    ctx.eax = (ctx.eax & 0xFFFF00FFu) | (uint32_t(flags) << 8);
    decomp::SetXmm_tr_main(ctx, 0, decomp::Bits(lod));
    decomp::ReturnCdecl(ctx);
}

// R_LodDistanceForRadius (ecx the model, the radius on the stack; cdecl): xmm0 the distance; eax the view origin, or
// eax, ecx and edx the squared differences' lanes 1 to 3 at 0; xmm1 to xmm3 as the game's code leaves them
DECOMP_FUNC(0023EDA0) {
    decomp::LodRegs r{};
    const float lod = decomp::R_LodDistanceForRadius(ctx.ecx, decomp::ArgF(ctx, 0), r);
    using decomp::Bits;
    if (r.zero) {
        ctx.eax = Bits(r.sq[1]), ctx.ecx = Bits(r.sq[2]), ctx.edx = Bits(r.sq[3]);
        for (uint32_t i = 0; i < 4; i++) ctx.xmm[1].u[i] = decomp::title_global<uint32_t>(0x0082E680 + i * 4);
        decomp::SetXmm_tr_main(ctx, 2, Bits(r.sq[1]), Bits(r.sq[1]), Bits(r.sq[1]), Bits(r.sq[1]));
    } else {
        ctx.eax = 0x0095E3A0;
        ctx.xmm[1].f[0] = r.length;
        for (uint32_t i = 1; i < 4; i++) ctx.xmm[1].u[i] = decomp::title_global<uint32_t>(0x0082E660 + i * 4);
        for (uint32_t i = 0; i < 4; i++) ctx.xmm[2].u[i] = decomp::title_global<uint32_t>(0x0082E670 + i * 4);
        decomp::SetXmm_tr_main(ctx, 3, Bits(r.xr), Bits(r.sq[1]), Bits(r.sq[2]), Bits(r.sq[3]));
    }
    decomp::SetXmm_tr_main(ctx, 0, Bits(lod));
    decomp::ReturnCdecl(ctx);
}

// CM_CellForPoint's registers: eax the cell; ecx the side, xmm0 to xmm3 as the game's code leaves them
void SetCellRegs(X86Context& ctx, int32_t cell, const decomp::CellWalk& w) {
    using decomp::Bits;
    ctx.eax = uint32_t(cell);
    if (w.split) decomp::SetXmm_tr_main(ctx, 2, 0);
    if (w.tested) {
        ctx.ecx = w.side;
        decomp::SetXmm_tr_main(ctx, 0, Bits(w.dist));
        decomp::SetXmm_tr_main(ctx, 1, Bits(w.plane_dist), Bits(w.plane_dist), Bits(w.plane_dist), Bits(w.plane_dist));
        decomp::SetXmm_tr_main(ctx, 3, Bits(w.product1), Bits(w.product1), Bits(w.product1), Bits(w.product1));
    }
}

// CM_CellForPoint (edx the point, 16-aligned)
DECOMP_FUNC(0023CC80) {
    decomp::CellWalk w;
    const int32_t cell = decomp::CM_CellForPoint(ctx.edx, w);
    SetCellRegs(ctx, cell, w);
    decomp::ReturnCdecl(ctx);
}

// R_CellForViewOrigin: the view origin (0x0095e240, its x again in lane 3) in a 16-aligned slot of the game's frame,
// edx its address; the world must be loaded (0x0095e608, ri.Error otherwise)
DECOMP_FUNC(0023CD30) {
    using decomp::title_global;
    const uint32_t point = ((ctx.esp - 4) & ~15u) - 0x10;
    const uint32_t x = title_global<uint32_t>(0x0095E240);
    decomp::at<uint32_t>(point, 0) = x;
    decomp::at<uint32_t>(point, 4) = title_global<uint32_t>(0x0095E244);
    decomp::at<uint32_t>(point, 8) = title_global<uint32_t>(0x0095E248);
    decomp::at<uint32_t>(point, 0xC) = x;
    decomp::SetXmm_tr_main(ctx, 1, title_global<uint32_t>(0x0095E244));
    decomp::SetXmm_tr_main(ctx, 0, x, decomp::at<uint32_t>(point, 4), decomp::at<uint32_t>(point, 8), x);
    ctx.eax = title_global<uint32_t>(0x0095E608);
    if (!ctx.eax) {
        const uint32_t saved = ctx.esp;
        ctx.esp = point;
        decomp::Call(title_global<uint32_t>(0x0095E634), {1, 0x0083C4DC});
        ctx.esp = saved;
    }
    ctx.edx = point;
    decomp::CellWalk w;
    const int32_t cell = decomp::CM_CellForPoint(point, w);
    SetCellRegs(ctx, cell, w);
    decomp::ReturnCdecl(ctx);
}

// R_SetupFog: eax as the game's code leaves it
DECOMP_FUNC(002369C0) {
    ctx.eax = decomp::R_SetupFog();
    decomp::ReturnCdecl(ctx);
}

// RE_DrawText (font, x, y, text, color, scale, a6, a7, a8; cdecl): RE_DrawTextExt (0x23f570) with -1 and 0 put
// before the last three; eax as it leaves it
DECOMP_FUNC(0023FC30) {
    uint32_t a[9];
    for (uint32_t i = 0; i < 9; i++) a[i] = decomp::Arg(ctx, i);
    ctx.eax = a[2], ctx.ecx = a[1], ctx.edx = a[0];
    ctx.eax = decomp::Call(0x0023F570, {a[0], a[1], a[2], a[3], a[4], a[5], 0xFFFFFFFF, 0, a[6], a[7], a[8]});
    decomp::ReturnCdecl(ctx);
}

// RE_TextHeight (font, scale; cdecl): eax the height's bits
DECOMP_FUNC(00237770) {
    ctx.eax = decomp::RE_TextHeight(decomp::Arg(ctx, 0), ctx.esp + 8);
    decomp::ReturnCdecl(ctx);
}

// RE_StretchPic (x, y, w, h, s0, t0, s1, t1, shader; cdecl)
DECOMP_FUNC(002360F0) {
    uint32_t a[9];
    for (uint32_t i = 0; i < 9; i++) a[i] = decomp::Arg(ctx, i);
    ctx.eax = decomp::RE_StretchPic(a);
    decomp::ReturnCdecl(ctx);
}

// R_DrawPic (x, y, w, h, shader; cdecl): eax as RE_StretchPic leaves it
DECOMP_FUNC(00237590) {
    ctx.eax = decomp::R_DrawPic(ctx.esp + 4);
    decomp::ReturnCdecl(ctx);
}

// RE_SetColor (rgba; cdecl)
DECOMP_FUNC(002361A0) {
    ctx.eax = decomp::RE_SetColor(decomp::Arg(ctx, 0), ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// R_AddCellModels (eax the cell)
DECOMP_FUNC(00243FD0) {
    ctx.eax = decomp::R_AddCellModels(ctx.eax, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// R_SetInstanceColor (ecx the color, esi the instance): eax the copy, ecx the slot, edx the state
DECOMP_FUNC(0023B2E0) {
    uint32_t state = 0;
    ctx.eax = decomp::R_SetInstanceColor(ctx.ecx, ctx.esi, state);
    ctx.ecx = decomp::title_global<uint32_t>(0x00902908);
    ctx.edx = state;
    decomp::ReturnCdecl(ctx);
}

// R_ApplyCachedLighting (esi the cached lighting): eax the light count
DECOMP_FUNC(0023C380) {
    ctx.eax = decomp::R_ApplyCachedLighting(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// GLimp_Init: eax 0, ecx 8, xmm0 the constant at 0x0083eb80
DECOMP_FUNC(00235AD0) {
    decomp::GLimp_Init();
    ctx.eax = 0, ctx.ecx = 8;
    decomp::SetXmm_tr_main(ctx, 0, decomp::title_global<uint32_t>(0x0083EB80));
    decomp::ReturnCdecl(ctx);
}

// R_AddFogPass: eax as nglPopScene leaves it
DECOMP_FUNC(00045EF0) {
    ctx.eax = decomp::R_AddFogPass();
    decomp::ReturnCdecl(ctx);
}

// R_CullPortal (eax the portal, ecx the plane count, edx the planes): eax 1 when culled, else 0; ecx and edx as the
// loops leave them; xmm0 and xmm1 the last point's dot product and last product
DECOMP_FUNC(00235E30) {
    const decomp::PortalCull r = decomp::R_CullPortal(ctx.eax, ctx.ecx, ctx.edx);
    if (ctx.ecx) {
        if (r.result) ctx.ecx = 0;
        else ctx.ecx = r.points_left;
        ctx.edx = r.plane;
    }
    if (r.tested) {
        decomp::SetXmm_tr_main(ctx, 0, decomp::Bits(r.dot));
        decomp::SetXmm_tr_main(ctx, 1, decomp::Bits(r.product));
    }
    ctx.eax = r.result;
    decomp::ReturnCdecl(ctx);
}

// R_DrawFilledRect (esi the color; x0, y0, x1, y1, shader; cdecl): eax as nglListAddQuad leaves it
DECOMP_FUNC(0023B230) {
    uint32_t a[5];
    for (uint32_t i = 0; i < 5; i++) a[i] = decomp::Arg(ctx, i);
    ctx.eax = decomp::R_DrawFilledRect(ctx.esi, a);
    decomp::ReturnCdecl(ctx);
}

// R_SetDefaultLighting: eax as nglSetAmbientColor leaves it
DECOMP_FUNC(0023CDA0) {
    const uint32_t entry = ctx.esp;
    ctx.eax = decomp::R_SetDefaultLighting();
    ctx.esp = entry;
    decomp::ReturnCdecl(ctx);
}

// out = a * b (row-major 4x4 floats, row by row, each element summed in the game's order; out may be a or b, read
// as the game's code reads them). Returns the last element and the last product
void myGLMultMatrix(uint32_t a, uint32_t b, uint32_t out, float& last, float& last_product) {
    auto B = [&](uint32_t i) { return at<float>(b, i * 4); };
    for (uint32_t row = 0; row < 4; row++) {
        const uint32_t A = a + row * 16, O = out + row * 16;
        auto R = [&](uint32_t i) { return at<float>(A, i * 4); };
        float t, p;
        t = R(2) * B(8);
        p = B(12) * R(3);
        t = t + p;
        p = B(4) * R(1);
        t = t + p;
        p = R(0) * B(0);
        t = t + p;
        at<float>(O, 0) = t;
        t = R(3) * B(13);
        p = R(1) * B(5);
        t = t + p;
        p = B(9) * R(2);
        t = t + p;
        p = R(0) * B(1);
        t = t + p;
        at<float>(O, 4) = t;
        t = R(3) * B(14);
        p = R(1) * B(6);
        t = t + p;
        p = R(0) * B(2);
        t = t + p;
        p = B(10) * R(2);
        t = t + p;
        at<float>(O, 8) = t;
        p = R(3) * B(15);
        t = B(11) * R(2);
        t = t + p;
        p = R(1) * B(7);
        t = t + p;
        p = B(3) * R(0);
        t = t + p;
        at<float>(O, 0xC) = t;
        last = t, last_product = p;
    }
}

// myGLMultMatrix (eax a, ecx b, edx out): eax and edx past their last rows (+0x48), xmm0 the last element, xmm1 the
// last product
DECOMP_FUNC(002352C0) {
    float last = 0.0f, product = 0.0f;
    decomp::myGLMultMatrix(ctx.eax, ctx.ecx, ctx.edx, last, product);
    ctx.eax += 0x48, ctx.edx += 0x48;
    ctx.xmm[0].f[0] = last, ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    ctx.xmm[1].f[0] = product, ctx.xmm[1].u[1] = ctx.xmm[1].u[2] = ctx.xmm[1].u[3] = 0;
    decomp::ReturnCdecl(ctx);
}

// RE_DrawQuadPic: a 2D quad with four free corners added to the current scene (when there is one): the quad built in
// a frame (nglInitQuad 0x5ddb0, the colour 0x0095e6d0 by nglSetQuadColor 0x5deb0), corners 0, 1, 3, 2 from the eight
// position floats and the eight texture coordinates in that order, the shader as its texture, then nglListAddQuad
void RE_DrawQuadPic(uint32_t pos, uint32_t uv, uint32_t shader) {
    if (!title_global<uint32_t>(0x0090259C)) return;
    GuestArray<uint32_t, 25> frame({});
    const uint32_t quad = frame.addr();
    Call(0x0005DDB0, {quad});
    Call(0x0005DEB0, {quad, title_global<uint32_t>(0x0095E6D0)});
    const uint32_t corner[4] = {0, 0x14, 0x3C, 0x28};  // the quad's vertices for the corners in the arguments' order
    for (uint32_t i = 0; i < 4; i++) {
        at<uint32_t>(quad, corner[i]) = at<uint32_t>(pos, i * 8);
        at<uint32_t>(quad, corner[i] + 4) = at<uint32_t>(pos, i * 8 + 4);
        at<uint32_t>(quad, corner[i] + 8) = at<uint32_t>(uv, i * 8);
        at<uint32_t>(quad, corner[i] + 0xC) = at<uint32_t>(uv, i * 8 + 4);
    }
    at<uint32_t>(quad, 0x60) = shader;
    Call(0x0005E270, {quad});
}

// RE_DrawQuadPic (positions, texture coordinates, shader; cdecl)
DECOMP_FUNC(00235FF0) {
    using decomp::Arg;
    decomp::RE_DrawQuadPic(Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2));
    decomp::ReturnCdecl(ctx);
}

// RE_StretchPicRotate (x, y, w, h, s0, t0, s1, t1, angle, shader; cdecl): eax and xmm0 as the game leaves them
DECOMP_FUNC(00240590) {
    ctx.eax = decomp::RE_StretchPicRotate(ctx.esp + 4, ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// R_FindEffectByName: the name in eax; eax the effect
DECOMP_FUNC(0023E680) {
    ctx.eax = decomp::R_FindEffectByName(ctx.eax, ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// R_FindFont: the index of the font with this name (eax), 8 when none has it. With strip set the name is cut at its
// first '.' (the short string's substring 0x443e0, whose length goes through the strip argument's own slot)
uint32_t R_FindFont(uint32_t name, uint32_t strip_slot) {
    GuestArray<uint32_t, 0x14> frame({});
    const uint32_t len_slot = frame.addr(), buf = frame.addr() + 4, sub = frame.addr() + 0x24;
    Call(0x000442E0, {buf, len_slot, 0x1F, name});  // the short string from the name
    at<uint8_t>(buf, 0x1F) = at<uint8_t>(len_slot, 0);
    if (at<uint8_t>(strip_slot, 0)) {
        const uint32_t len = at<uint8_t>(buf, 0x1F);
        uint32_t dot = 0;
        while (dot < len && at<uint8_t>(buf, dot) != '.') dot++;
        if (dot < len && dot != 0xFFFFFFFF) {
            at<uint8_t>(sub, 0x1F) = 0;
            at<uint8_t>(sub, 0) = 0;
            Call(0x000443E0, {sub, strip_slot, buf, 0, dot, 0x1F});
            at<uint8_t>(sub, 0x1F) = at<uint8_t>(strip_slot, 0);
            for (uint32_t i = 0; i < 0x20; i += 4) at<uint32_t>(buf, i) = at<uint32_t>(sub, i);
        }
    }
    for (uint32_t i = 0; i < 8; i++)
        if (Call(kStricmp, {buf, kFonts + i * 0x20}) == 0) return i;
    return 8;
}

// R_DrawTextWithShadow: text at (x, y) in the default font (0x82d248; none for fonts 7 and 8), first black with the
// colour's alpha, then in the colour (eax, r g b a floats), each byte the colour times 255 through _ftol. The x
// position as a float goes through the y argument's slot, as the game's code leaves it there
uint32_t R_DrawTextWithShadow(uint32_t color, uint32_t args) {
    GuestArray<uint32_t, 1> no_strip({0});
    const uint32_t font_index = R_FindFont(0x0082D248, no_strip.addr());
    const uint32_t font = (font_index == 7 || font_index == 8) ? 0 : title_global<uint32_t>(kFontHandles + font_index * 4);
    const uint32_t text = at<uint32_t>(args, 0), size = at<uint32_t>(args, 0x10), style = at<uint32_t>(args, 0xC);
    const uint32_t fy = Bits(float(int32_t(at<uint32_t>(args, 8))));
    const uint32_t fx = Bits(float(int32_t(at<uint32_t>(args, 4))));
    at<uint32_t>(args, 8) = fx;
    const float r = at<float>(color, 0), gr = at<float>(color, 4), b = at<float>(color, 8), a = at<float>(color, 0xC);
    const uint32_t shadow = Byte255(a) << 24;
    Call(kListAddText, {font, text, fx, fy, style, shadow, size, size});
    uint32_t c = Byte255(a) << 8;
    c = (c | Byte255(r)) << 8;
    c = (c | Byte255(gr)) << 8;
    c |= Byte255(b);
    return Call(kListAddText, {font, text, fx, fy, style, c, size, size});
}

// R_LayoutTextWithIcons: a run of 16-bit characters (high byte the colour code, low byte the character) laid out
// as text in the shared buffer 0x98b5d8 (*out set to it), at most 255 characters (*count clamped): a new colour code
// as "^" and code + '0'; codes 10, 11 and 12 set the colour (rgb, ebx when given) to the low byte times 0x83eb30;
// codes 13, 16, 17 and 18 (an icon) stop it with *next at that character. The text ends after the last character, or
// at a run of spaces it ends in. *count less the characters used; *next 0 when all were. eax whether it stopped; the
// count argument's slot holds the same
uint32_t R_LayoutTextWithIcons(uint32_t out, uint32_t rgb, uint32_t args, X86Context& ctx) {
    constexpr uint32_t kBuf = 0x0098B5D8;
    const uint32_t text = at<uint32_t>(args, 0), count = at<uint32_t>(args, 4), next = at<uint32_t>(args, 8);
    at<uint32_t>(out, 0) = kBuf;
    if (Wrap(at<uint32_t>(count, 0)) > 0xFF) at<uint32_t>(count, 0) = 0xFF;
    title_global<uint8_t>(kBuf) = 0;
    uint32_t pos = 0, space = 0xFFFFFFFF, i = 0, code_now = 7;
    at<uint32_t>(args, 4) = 0;
    if (Wrap(at<uint32_t>(count, 0)) > 0) {
        const float k = g(0x0083EB30);
        ctx.xmm[0].f[0] = k, ctx.xmm[0].u[1] = 0, ctx.xmm[0].u[2] = 0, ctx.xmm[0].u[3] = 0;
        do {
            const uint16_t ch = at<uint16_t>(text, i * 2);
            const uint32_t code = ch >> 8;
            if (code != code_now) {
                if (code == 0xD || code == 0x10 || code == 0x11 || code == 0x12) {
                    at<uint32_t>(next, 0) = text + i * 2;
                    space = 0xFFFFFFFF;
                    at<uint32_t>(args, 4) = 1;
                    break;
                }
                if (code == 0xA || code == 0xB || code == 0xC) {
                    if (rgb) {
                        const float v = float(int32_t(ch & 0xFF)) * k;
                        at<float>(rgb, (code - 0xA) * 4) = v;
                    }
                    i++;
                    continue;
                }
                title_global<uint8_t>(kBuf + pos) = '^';
                code_now = code;
                pos++;
                title_global<uint8_t>(kBuf + pos) = uint8_t(code + 0x30);
                pos++;
            }
            const uint8_t c = at<uint8_t>(text, i * 2);
            title_global<uint8_t>(kBuf + pos) = c;
            if (c == ' ') {
                if (space == 0xFFFFFFFF) space = pos;
            } else {
                space = 0xFFFFFFFF;
            }
            pos++;
            i++;
        } while (Wrap(i) < Wrap(at<uint32_t>(count, 0)));
    }
    title_global<uint8_t>(kBuf + pos) = 0;
    if (Wrap(space) >= 0) title_global<uint8_t>(kBuf + space) = 0;
    if (i == at<uint32_t>(count, 0)) {
        at<uint32_t>(next, 0) = 0;
    } else {
        at<uint32_t>(next, 0) = text + i * 2;
    }
    at<uint32_t>(count, 0) -= i;
    return at<uint32_t>(args, 4);
}

uint32_t nglGetTextExtent(uint32_t a, uint32_t eax_in);

// an integer the game reads as unsigned: fild, and 2^32 (0x83eb2c) added when negative, stored as a float
float Unsigned(uint32_t v) {
    double d = double(Wrap(v));
    if (Wrap(v) < 0) d = X87(d + double(g(0x0083EB2C)));
    return float(d);
}

void SetXmm0(X86Context& ctx, int r, float v) {
    ctx.xmm[r].f[0] = v, ctx.xmm[r].u[1] = 0, ctx.xmm[r].u[2] = 0, ctx.xmm[r].u[3] = 0;
}

// RE_DrawTextExt: text (6th argument) at (x, y) in the font found for it at this size (0x95e6b4, given the font and
// the scale times the screen scale 0x8db12c), coloured by the rgba floats (5th argument) as an ARGB word, each times
// 255 through _ftol. Text that begins with a colour code ^1 to ^9 is copied to the frame's buffer and drawn from after
// the code in that colour (the table of 11 colours put in the frame; a ^7 that ends it dropped). Each line is drawn
// at its top: y less its measured height (nglGetTextExtent, unsigned). Text holding a "{...}" token is drawn a piece
// at a time (RE_ParseButtonToken, the buttons' text 0x95f5e0): the text before each token, then the button's picture
// (0x23ec30) drawn as R_DrawPic scaled to the height last measured, or its name as text when it has none, x moved
// past each; the rest after the last token. x goes through its own argument slot. Locals in the game's own frame
// (`entry` the return address), since the calls take their addresses. eax: nglListAddText's, 0 when no font, the
// last token search's when nothing follows the last token, as the game's code leaves it otherwise
uint32_t RE_DrawTextExt(uint32_t entry) {
    X86Context& ctx = *t_ctx;
    constexpr uint32_t kGetIcon = 0x0023EC30, kDrawPic = 0x00237590;
    const uint32_t E = entry;
    const uint32_t x_slot = E + 4, y_slot = E + 8;
    const uint32_t buf = E - 0x400, width = E - 0x43C, height = E - 0x440, next = E - 0x430, button = E - 0x434;
    uint32_t text = at<uint32_t>(E, 0x18);
    if (!text) return ctx.eax;
    at<uint32_t>(E - 0x44C, 0) = ctx.ebx;
    at<uint32_t>(E - 0x450, 0) = ctx.esi;
    uint32_t color = 0;
    const int32_t code = int32_t(int8_t(at<uint8_t>(text, 1))) - 0x30;
    if (at<uint8_t>(text, 0) == '^' && code < 10 && code > 0) {
        uint32_t i = 0;
        uint8_t c;
        do {
            c = at<uint8_t>(text, i);
            at<uint8_t>(buf, i) = c;
            i++;
        } while (c);
        static constexpr uint32_t kColors[11] = {0x0082EACC, 0x0082EADC, 0x0082EAEC, 0x0082EB1C, 0x0082EB0C, 0x0082EB5C,
                                                 0x0082EB4C, 0x0082EB9C, 0x0082EBDC, 0x0082EAFC, 0x0082EBEC};
        for (uint32_t k = 0; k < 11; k++) at<uint32_t>(E - 0x42C + k * 4, 0) = kColors[k];
        color = at<uint32_t>(E - 0x42C + uint32_t(code) * 4, 0);
        text = buf + 2;
        uint32_t len = 0;
        while (at<uint8_t>(buf, len)) len++;
        const uint32_t end = buf + len - 2;
        if (at<uint8_t>(end, 0) == '^' && at<uint8_t>(end, 1) == '7') at<uint8_t>(end, 0) = 0;
    } else {
        color = at<uint32_t>(E, 0x14);
    }
    at<uint32_t>(E - 0x454, 0) = ctx.edi;
    uint32_t argb;
    {
        // the four _ftol calls at the game's depth (ebx, esi, edi pushed)
        const uint32_t saved = ctx.esp;
        ctx.esp = E - 0x454;
        argb = Byte255(at<float>(color, 0xC));
        argb = (argb << 8) | Byte255(at<float>(color, 0));
        argb = (argb << 8) | Byte255(at<float>(color, 4));
        argb = (argb << 8) | Byte255(at<float>(color, 8));
        ctx.esp = saved;
    }
    const float scaled = g(0x008DB12C) * at<float>(E, 0x10);
    SetXmm0(ctx, 0, scaled);
    const uint32_t font_arg = at<uint32_t>(E, 0xC);
    const uint32_t font = CallFrom(E - 0x454, 0x0023F6B7, title_global<uint32_t>(0x0095E6B4),
                                   {{&X86Context::eax, font_arg}}, {font_arg, Bits(scaled)});
    if (!font) return 0;
    // the size again through the x87, kept in the frame (0x10 deeper once ebp is pushed)
    auto size = [&]() {
        const float s = float(X87(double(g(0x008DB12C)) * double(at<float>(E, 0x10))));
        at<float>(E - 0x448, 0) = s;
        return Bits(s);
    };
    // nglGetTextExtent into the frame's width and height; eax at the call the size itself when eax_in is 0
    auto measure = [&](uint32_t esp, uint32_t ret, uint32_t str, uint32_t eax_in) {
        const uint32_t s = size();
        GameCall call(esp, ret, {font, str, width, height, s, s});
        nglGetTextExtent(call.addr(), eax_in ? eax_in : s);
    };
    // nglListAddText at the line's top: y less the measured height (kept at hf_slot)
    auto draw = [&](uint32_t esp, uint32_t ret, uint32_t str, uint32_t hf_slot) {
        const uint32_t s = size();
        const float hf = Unsigned(at<uint32_t>(height, 0));
        at<float>(hf_slot, 0) = hf;
        const float top = float(X87(double(at<float>(y_slot, 0)) - double(hf)));
        return CallFrom(esp, ret, kListAddText, {},
                        {font, str, at<uint32_t>(x_slot, 0), Bits(top), 0, argb, s, s});
    };
    // x moved past a measured width
    auto advance = [&]() {
        const float wf = Unsigned(at<uint32_t>(width, 0));
        at<float>(E - 0x444, 0) = wf;
        at<float>(x_slot, 0) = float(X87(double(wf) + double(at<float>(x_slot, 0))));
    };
    auto parse = [&](uint32_t esp, uint32_t ret, uint32_t str, uint32_t eax_in) {
        const uint32_t buttons = title_global<uint32_t>(0x0095F5E0);
        GameCall call(esp, ret, {buttons, str, next, button});
        return RE_ParseButtonToken(eax_in, buf, call.addr());
    };
    const uint32_t open = CallFrom(E - 0x454, 0x0023F6CC, kStrchr, {}, {text, '{'});
    if (!open || !CallFrom(E - 0x454, 0x0023F6DB, kStrchr, {}, {open, '}'})) {
        measure(E - 0x454, 0x0023F70E, text, 0);
        return draw(E - 0x454, 0x0023F75F, text, E - 0x434);
    }
    measure(E - 0x454, 0x0023F798, 0x0082D6E4, width);
    at<uint32_t>(next, 0) = text;
    uint32_t found = parse(E - 0x454, 0x0023F7B9, text, title_global<uint32_t>(0x0095F5E0));
    if (found & 0xFF) {
        at<uint32_t>(E - 0x458, 0) = ctx.ebp;
        do {
            if (at<uint8_t>(buf, 0)) {
                measure(E - 0x458, 0x0023F7FA, buf, buf);
                draw(E - 0x458, 0x0023F84F, buf, E - 0x444);
                advance();
            }
            const uint32_t name = at<uint32_t>(button, 0);
            if (name) {
                const uint32_t icon = CallFrom(E - 0x458, 0x0023F88D, kGetIcon, {{&X86Context::edx, name}}, {});
                if (icon) {
                    const float ih = Unsigned(at<uint32_t>(icon, 0x14));
                    at<float>(E - 0x444, 0) = ih;
                    at<float>(E - 0x448, 0) = Unsigned(at<uint32_t>(height, 0));
                    SetXmm0(ctx, 0, ih);
                    const float ratio = float(X87(double(at<float>(E - 0x448, 0)) / double(ih)));
                    at<uint32_t>(E - 0x45C, 0) = icon;
                    at<float>(E - 0x448, 0) = ratio;
                    const float h = ih * ratio;
                    SetXmm0(ctx, 0, h);
                    at<float>(E - 0x438, 0) = h;
                    const float iw = Unsigned(at<uint32_t>(icon, 0x10));
                    at<float>(E - 0x444, 0) = iw;
                    const float w = float(X87(double(iw) * double(at<float>(E - 0x448, 0))));
                    const float top = at<float>(y_slot, 0) - h;
                    SetXmm0(ctx, 1, top);
                    CallFrom(E - 0x458, 0x0023F927, kDrawPic, {},
                             {at<uint32_t>(x_slot, 0), Bits(top), Bits(w), Bits(h), icon});
                    const float iw2 = Unsigned(at<uint32_t>(icon, 0x10));
                    at<float>(E - 0x444, 0) = iw2;
                    const double t = X87(double(iw2) * double(at<float>(E - 0x448, 0)));
                    at<float>(x_slot, 0) = float(X87(t + double(at<float>(x_slot, 0))));
                } else {
                    measure(E - 0x458, 0x0023F973, name, width);
                    draw(E - 0x458, 0x0023F9C4, name, E - 0x444);
                    advance();
                }
            }
            found = parse(E - 0x458, 0x0023FA0E, at<uint32_t>(next, 0), at<uint32_t>(next, 0));
        } while (found & 0xFF);
    }
    const uint32_t rest = at<uint32_t>(next, 0);
    if (!rest) return found;
    measure(E - 0x454, 0x0023FA47, rest, width);
    return draw(E - 0x454, 0x0023FA98, rest, E - 0x438);
}

// R_FindFont (eax the name, strip; ret 4): eax the index
DECOMP_FUNC(0030F2B0) {
    ctx.eax = decomp::R_FindFont(ctx.eax, ctx.esp + 4);
    ctx.esp += 4 + 4;
}

// R_DrawTextWithShadow (eax the colour; text, x, y, style, size; cdecl): eax as nglListAddText leaves it
DECOMP_FUNC(0023BF30) {
    ctx.eax = decomp::R_DrawTextWithShadow(ctx.eax, ctx.esp + 4);
    decomp::ReturnCdecl(ctx);
}

// the same, a second copy of it
DECOMP_FUNC(0028F740) {
    ctx.eax = decomp::R_DrawTextWithShadow(ctx.eax, ctx.esp + 4);
    decomp::ReturnCdecl(ctx);
}

// RE_ParseButtonToken (ebx out; button text, text, next, button; ret 0x10): al true when found
DECOMP_FUNC(00296350) {
    ctx.eax = decomp::RE_ParseButtonToken(ctx.eax, ctx.ebx, ctx.esp + 4);
    ctx.esp += 4 + 0x10;
}

// R_LayoutTextWithIcons (eax out, ebx the colour or 0; text, count, next; cdecl): eax whether an icon stopped it
DECOMP_FUNC(002375E0) {
    ctx.eax = decomp::R_LayoutTextWithIcons(ctx.eax, ctx.ebx, ctx.esp + 4, ctx);
    decomp::ReturnCdecl(ctx);
}

// RE_DrawTextExt (x, y, font, scale, colour, text, and five more it does not read; cdecl): eax as the game's code
// leaves it
DECOMP_FUNC(0023F570) {
    ctx.eax = decomp::RE_DrawTextExt(ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// an angle of the x87 code: a field of view divided by 0x0083eb60 and times 0x0083ed0c (degrees to radians, halved)
float HalfFovRadians(uint32_t fov) {
    const double d = X87(double(title_global<float>(fov)) / double(g(0x0083EB60)));
    return float(X87(d * double(g(0x0083ED0C))));
}

// tan of a field of view as the x87 code takes it (fptan of the angle times 0x0083ecf0)
float FovTan(uint32_t fov) {
    const double a = X87(double(title_global<float>(fov)) * double(g(0x0083ECF0)));
    return float(std::tan(a));
}

// a * b, then + c, rounded at each step (two statements: no fused multiply-add)
float Mad(float a, float b, float c) {
    const float p = a * b;
    return p + c;
}

// R_SetupProjection: the projection matrix (0x0095e4d4..0x0095e510) from the fields of view (0x0095e5f8 x,
// 0x0095e5f4 y); the far plane at 0x0095e514 (0x0083eb7c with bit 0 of 0x0095e600 set, else the far-plane cvar
// 0x0095e378's value, 0x0083eb78 for 0), the near value the cvar 0x0095e7e0 times 0x0083ec5c. Returns the near cvar
uint32_t R_SetupProjection(uint32_t& ecx) {
    float zfar;
    if (title_global<uint8_t>(0x0095E600) & 1) {
        zfar = g(0x0083EB7C);
    } else {
        ecx = title_global<uint32_t>(0x0095E378);
        zfar = at<float>(ecx, 0x1C);
        if (zfar == 0.0f) zfar = g(0x0083EB78);
    }
    const uint32_t near_cvar = title_global<uint32_t>(0x0095E7E0);
    const float tx = FovTan(0x0095E5F8);
    title_global<float>(0x0095E514) = zfar;
    const float zn = at<float>(near_cvar, 0x1C) * g(0x0083EC5C);
    for (uint32_t a : {0x0095E4E4u, 0x0095E504u, 0x0095E4D8u, 0x0095E508u, 0x0095E4DCu, 0x0095E4ECu})
        title_global<float>(a) = 0.0f;
    title_global<float>(0x0095E50C) = zn;
    for (uint32_t a : {0x0095E4E0u, 0x0095E4F0u, 0x0095E510u}) title_global<float>(a) = 0.0f;
    float xmin = 0.0f - tx;
    const float width = tx - xmin;
    xmin = xmin + tx;
    const float ty = FovTan(0x0095E5F4);
    float ymin = 0.0f - ty;
    const float height = ty - ymin;
    ymin = ymin + ty;
    const float ih = g(kOne) / height;
    const float two = g(0x0083EBA8);
    title_global<float>(0x0095E4F4) = ymin * ih;
    const float iw = g(kOne) / width;
    title_global<float>(0x0095E4F8) = xmin * iw;
    title_global<float>(0x0095E4D4) = ih * two;
    title_global<float>(0x0095E4E8) = iw * two;
    title_global<float>(0x0095E4FC) = g(0x0083EB34);
    title_global<float>(0x0095E500) = g(0x0083EB34);
    return near_cvar;
}

// R_SetupFrustum: the four side planes of the view frustum (0x0095e518, each 0x14 bytes): each normal the view's
// forward axis times the sine of half the field of view plus a side axis times its cosine (left and right from the
// x field of view and the left axis, then bottom and top from y and the up axis), the distance the normal dot the view
// origin, the type 3 and the sign bits. eax the end of the planes, cl and dl as the game leaves them
void R_SetupFrustum(uint32_t& eax, uint32_t& ecx, uint32_t& edx) {
    GuestArray<float, 2> sc({});
    const uint32_t slot = sc.addr();
    const uint32_t vp = 0x0095E3A0;
    auto f = [](uint32_t a) { return title_global<float>(a); };
    auto set = [](uint32_t a, float v) { title_global<float>(a) = v; };
    // sine at slot, cosine at slot + 4
    CallRegs(kSinCos, {{&X86Context::eax, slot}, {&X86Context::ecx, slot + 4}}, {Bits(HalfFovRadians(vp + 0x124))});
    {
        const float s = at<float>(slot, 0), c = at<float>(slot, 4);
        const float x0 = f(vp + 0xC) * s, x2 = f(vp + 0x14) * s, x1 = f(vp + 0x10) * s;
        set(0x0095E518, Mad(f(vp + 0x18), c, x0));
        set(0x0095E51C, Mad(f(vp + 0x1C), c, x1));
        set(0x0095E520, Mad(f(vp + 0x20), c, x2));
        const float nc = 0.0f - c;
        set(0x0095E52C, Mad(nc, f(vp + 0x18), x0));
        set(0x0095E530, Mad(nc, f(vp + 0x1C), x1));
        set(0x0095E534, Mad(nc, f(vp + 0x20), x2));
    }
    const float ya = HalfFovRadians(vp + 0x128);
    CallRegs(kSinCos, {{&X86Context::eax, slot}, {&X86Context::ecx, slot + 4}}, {Bits(ya)});
    {
        const float s = at<float>(slot, 0), c = at<float>(slot, 4);
        const float y1 = f(vp + 0x10) * s, y0 = f(vp + 0xC) * s, y2 = f(vp + 0x14) * s;
        set(0x0095E540, Mad(f(vp + 0x24), c, y0));
        set(0x0095E544, Mad(f(vp + 0x28), c, y1));
        set(0x0095E548, Mad(f(vp + 0x2C), c, y2));
        const float nc = 0.0f - c;
        set(0x0095E554, Mad(nc, f(vp + 0x24), y0));
        set(0x0095E558, Mad(nc, f(vp + 0x28), y1));
        set(0x0095E55C, Mad(nc, f(vp + 0x2C), y2));
    }
    uint8_t bits = 0;
    for (uint32_t p = 0x0095E518; p < 0x0095E568; p += 0x14) {
        at<uint8_t>(p, 0x10) = 3;
        float d = at<float>(p, 8) * f(vp + 8);
        const float b = at<float>(p, 4) * f(vp + 4);
        d = d + b;
        const float a = f(vp) * at<float>(p, 0);
        d = d + a;
        at<float>(p, 0xC) = d;
        bits = 0;
        if (0.0f > at<float>(p, 0)) bits = 1;
        if (0.0f > at<float>(p, 4)) bits |= 2;
        if (0.0f > at<float>(p, 8)) bits |= 4;
        at<uint8_t>(p, 0x11) = bits;
    }
    eax = 0x0095E570;
    ecx = (ecx & ~0xFFu) | bits;
    edx = (edx & ~0xFFu) | 3;
}

// R_RotateForEntity: an entity's (eax) orientation (esi): its origin (+0xbc) and axis (+0x94), the model matrix
// (+0x3c) its matrix times the view's (edi, its world orientation's matrix at +0xb8), and the view origin (+0x30) the
// view's origin (edi +0) in the entity's axis
void R_RotateForEntity(uint32_t ent, uint32_t orient, uint32_t view) {
    for (uint32_t i = 0; i < 3; i++) at<uint32_t>(orient, i * 4) = at<uint32_t>(ent, 0xBC + i * 4);
    for (uint32_t i = 0; i < 9; i++) at<uint32_t>(orient, 0xC + i * 4) = at<uint32_t>(ent, 0x94 + i * 4);
    {
        GuestArray<float, 16> m({});
        const uint32_t gm = m.addr();
        for (uint32_t col = 0; col < 3; col++) {
            at<float>(gm, col * 16 + 0) = at<float>(orient, 0xC + col * 12);
            at<float>(gm, col * 16 + 4) = at<float>(orient, 0x10 + col * 12);
            at<float>(gm, col * 16 + 8) = at<float>(orient, 0x14 + col * 12);
            at<float>(gm, col * 16 + 12) = 0.0f;
        }
        for (uint32_t i = 0; i < 3; i++) at<float>(gm, 0x30 + i * 4) = at<float>(orient, i * 4);
        at<float>(gm, 0x3C) = g(kOne);
        CallRegs(kMultMatrix, {{&X86Context::eax, gm}, {&X86Context::ecx, view + 0xB8}, {&X86Context::edx, orient + 0x3C}}, {});
    }
    auto o = [&](uint32_t off) { return at<float>(orient, off); };
    const float d0 = at<float>(view, 0) - o(0);
    const float d2 = at<float>(view, 8) - o(8);
    const float d1 = at<float>(view, 4) - o(4);
    float v = o(0xC) * d0;
    float t = o(0x14) * d2;
    v = v + t;
    t = d1 * o(0x10);
    at<float>(orient, 0x30) = v + t;
    v = o(0x1C) * d1;
    t = o(0x18) * d0;
    v = v + t;
    t = d2 * o(0x20);
    at<float>(orient, 0x34) = v + t;
    v = o(0x2C) * d2;
    t = o(0x28) * d1;
    v = v + t;
    t = o(0x24) * d0;
    at<float>(orient, 0x38) = v + t;
}

// R_RotateForViewer: the current orientation (0x0095e568) reset to the identity at the view origin, its model matrix
// the view's transform (the view axis through the camera shake 0x2c9270, thiscall on 0x00964b80, then the origin
// moved into it) times the flip matrix 0x008db150, then copied to the view's world orientation (0x0095e41c)
void R_RotateForViewer() {
    const uint32_t vp = 0x0095E3A0, orient = 0x0095E568;
    for (uint32_t i = 0; i < 0x1F; i++) title_global<uint32_t>(orient + i * 4) = 0;
    const float one = g(kOne);
    title_global<float>(orient + 0xC) = one;
    title_global<float>(orient + 0x1C) = one;
    title_global<float>(orient + 0x2C) = one;
    const float o0 = title_global<float>(vp), o1 = title_global<float>(vp + 4), o2 = title_global<float>(vp + 8);
    title_global<float>(orient + 0x30) = o0;
    title_global<float>(orient + 0x34) = o1;
    title_global<float>(orient + 0x38) = o2;
    GuestArray<float, 12> axis({});
    const uint32_t a = axis.addr();
    for (uint32_t r = 0; r < 3; r++)
        for (uint32_t i = 0; i < 4; i++) at<uint32_t>(a, r * 16 + i * 4) = title_global<uint32_t>(vp + 0xC + r * 12 + i * 4);
    CallReg(&X86Context::ecx, 0x00964B80, 0x002C9270, {a});
    GuestArray<float, 16> m({});
    const uint32_t gm = m.addr();
    for (uint32_t r = 0; r < 3; r++) {
        const float x = at<float>(a, r * 16), y = at<float>(a, r * 16 + 4), z = at<float>(a, r * 16 + 8);
        at<float>(gm, r * 4) = x;
        at<float>(gm, 16 + r * 4) = y;
        at<float>(gm, 32 + r * 4) = z;
        float d = z * o2;
        const float b = y * o1;
        d = d + b;
        const float c = x * o0;
        d = d + c;
        at<float>(gm, 48 + r * 4) = 0.0f - d;
    }
    at<float>(gm, 12) = 0.0f;
    at<float>(gm, 28) = 0.0f;
    at<float>(gm, 44) = 0.0f;
    at<float>(gm, 60) = one;
    CallRegs(kMultMatrix, {{&X86Context::eax, gm}, {&X86Context::ecx, 0x008DB150}, {&X86Context::edx, orient + 0x3C}}, {});
    for (uint32_t i = 0; i < 0x1F; i++) title_global<uint32_t>(0x0095E41C + i * 4) = title_global<uint32_t>(orient + i * 4);
}

// R_SetupPortalBevels: the view's model-view-projection (the world orientation's model matrix 0x0095e458 times the
// projection 0x0095e4d4), inverted into 0x0095e318 by 0x294610 (eax the matrix, ecx the out), and stored transposed
// at 0x0095e2d8
void R_SetupPortalBevels() {
    GuestArray<float, 16> m({});
    const uint32_t gm = m.addr();
    for (uint32_t col = 0; col < 4; col++) {
        for (uint32_t row = 0; row < 4; row++) {
            const uint32_t w = 0x0095E458 + row * 16, p = 0x0095E4D4 + col * 4;
            float v = at<float>(w, 0xC) * title_global<float>(p + 0x30);
            float t = at<float>(w, 0) * title_global<float>(p);
            v = v + t;
            t = at<float>(w, 4) * title_global<float>(p + 0x10);
            v = v + t;
            t = title_global<float>(p + 0x20) * at<float>(w, 8);
            at<float>(gm, row * 16 + col * 4) = v + t;
        }
    }
    CallRegs(0x00294610, {{&X86Context::eax, gm}, {&X86Context::ecx, 0x0095E318}}, {});
    for (uint32_t col = 0; col < 4; col++)
        for (uint32_t row = 0; row < 4; row++)
            title_global<uint32_t>(0x0095E2D8 + col * 16 + row * 4) = at<uint32_t>(gm, row * 16 + col * 4);
}

// a cull plane's type byte: 0 for a component that is +0 or reads negative as an integer, else 0xc; plus `add`
uint8_t PlaneType(float v, uint8_t add) { return uint8_t((int32_t(Bits(v)) > 0 ? 0xC : 0) + add); }

// R_SetupCullPlanes: the cull planes when the cull cvar (0x0095e6cc, +0x20) is off or a reset is pending
// (0x008ff018): the view's planes set up again (0x237940), the near plane at 0x0095e29c (the forward axis, its
// distance the axis dot the origin less 0x0083ebf8 and 0x0083eb88; the origin kept at 0x0095e240), the far plane at
// 0x0095e2b0 (the negated axis, at the larger of the far cvar and 0x0095e2cc; none at or below 0x0083eafc), the
// near plane's pointer 0x0095e2c4 (0x0095e4b0 with 0x0095e4a8 set). With the portal cvar (0x0095e6e0) above
// 0x0083eafc, the portal bevels
void R_SetupCullPlanes() {
    if (title_global<uint32_t>(0x008FF018) == 0 && at<uint32_t>(title_global<uint32_t>(0x0095E6CC), 0x20) != 0) return;
    title_global<uint32_t>(0x008FF018) = 0;
    Call(0x00237940, {});
    auto f = [](uint32_t a) { return title_global<float>(a); };
    const float f0 = f(0x0095E3AC), f1 = f(0x0095E3B0), f2 = f(0x0095E3B4);
    title_global<float>(0x0095E29C) = f0;
    title_global<uint8_t>(0x0095E2AC) = PlaneType(f0, 0);
    title_global<float>(0x0095E2A0) = f1;
    title_global<float>(0x0095E244) = f(0x0095E3A4);
    title_global<uint8_t>(0x0095E2AD) = PlaneType(f1, 4);
    title_global<float>(0x0095E2A4) = f2;
    float d = f2 * f(0x0095E3A8);
    float t = f1 * f(0x0095E3A4);
    d = d + t;
    t = f0 * f(0x0095E3A0);
    d = d + t;
    d = d - g(0x0083EBF8);
    d = d - g(0x0083EB88);
    title_global<uint8_t>(0x0095E2AE) = PlaneType(f2, 8);
    title_global<float>(0x0095E248) = f(0x0095E3A8);
    title_global<float>(0x0095E240) = f(0x0095E3A0);
    title_global<float>(0x0095E2A8) = d;
    title_global<uint32_t>(0x0095E2C4) = title_global<uint32_t>(0x0095E4A8) ? 0x0095E4B0 : 0x0095E29C;
    float zfar = at<float>(title_global<uint32_t>(0x0095E378), 0x1C);
    if (f(0x0095E2CC) > zfar) zfar = f(0x0095E2CC);
    if (zfar > g(0x0083EAFC)) {
        const float m1 = g(0x0083EB34);
        const float b0 = f0 * m1, b1 = f1 * m1, b2 = f2 * m1;
        title_global<float>(0x0095E2B0) = b0;
        title_global<float>(0x0095E2B4) = b1;
        title_global<float>(0x0095E2B8) = b2;
        float e = b2 * f(0x0095E3A8);
        float u = b1 * f(0x0095E3A4);
        e = e + u;
        u = b0 * f(0x0095E3A0);
        e = e + u;
        e = e - zfar;
        e = e - g(0x0083EB88);
        title_global<uint8_t>(0x0095E2C0) = PlaneType(b0, 0);
        title_global<uint8_t>(0x0095E2C1) = PlaneType(b1, 4);
        title_global<uint8_t>(0x0095E2C2) = PlaneType(b2, 8);
        title_global<float>(0x0095E2BC) = e;
        title_global<uint32_t>(0x0095E2C8) = 0x0095E2B0;
    } else {
        title_global<uint32_t>(0x0095E2C8) = 0;
    }
    if (at<float>(title_global<uint32_t>(0x0095E6E0), 0x1C) > g(0x0083EAFC)) R_SetupPortalBevels();
}

// R_ClipPolygonToPlane: a polygon (`points`, 16 bytes each, `count` points at the pointer) clipped to a plane's front
// (`plane`: the normal and the distance): each point's distance, its side (1 below 0x0083eef4, 0 above
// 0x0083eb88, 2 between). None in front: the count 0, returns 0; none behind: returns the points as they are. Else
// the points kept (in front or on the plane) and the crossings of edges that change side (at most 32) go to `out`;
// the count set to them. Returns out
uint32_t R_ClipPolygonToPlane(uint32_t plane, uint32_t points, uint32_t count, uint32_t out) {
    float dists[34];
    uint32_t sides[34];
    const int32_t n = at<int32_t>(count, 0);
    uint32_t front = 0, back = 0;
    int32_t i = 0;
    for (; i < at<int32_t>(count, 0); i++) {
        const uint32_t p = points + uint32_t(i) * 16;
        float d = at<float>(p, 8) * at<float>(plane, 8);
        float t = at<float>(p, 0) * at<float>(plane, 0);
        d = d + t;
        t = at<float>(p, 4) * at<float>(plane, 4);
        d = d + t;
        d = d - at<float>(plane, 0xC);
        dists[i] = d;
        sides[i] = 2;
        if (g(0x0083EEF4) > d) {
            sides[i] = 1;
            back++;
        } else if (d > g(0x0083EB88)) {
            sides[i] = 0;
            front++;
        }
    }
    if (n <= 0 || front == 0) {
        at<uint32_t>(count, 0) = 0;
        return 0;
    }
    if (back == 0) return points;
    sides[i] = sides[0];
    dists[i] = dists[0];
    uint32_t k = 0, o = out;
    for (int32_t j = 0; j < at<int32_t>(count, 0); j++) {
        const uint32_t p = points + uint32_t(j) * 16;
        const uint32_t s = sides[j];
        if (s == 2 || s == 0) {
            for (uint32_t c = 0; c < 12; c += 4) at<uint32_t>(o, c) = at<uint32_t>(p, c);
            k++;
            o += 16;
            if (s == 2) continue;
        }
        if (sides[j + 1] == 2 || sides[j + 1] == s) continue;
        const uint32_t q = points + uint32_t((j + 1) % at<int32_t>(count, 0)) * 16;
        const float diff = dists[j] - dists[j + 1];
        const float t = dists[j] / diff;
        for (uint32_t c = 0; c < 12; c += 4) {
            float v = at<float>(q, c) - at<float>(p, c);
            v = v * t;
            at<float>(o, c) = v + at<float>(p, c);
        }
        o += 16;
        if (++k == 32) break;
    }
    at<uint32_t>(count, 0) = k;
    return out;
}

// R_SetupProjection (no arguments): eax the near cvar, ecx the far cvar when it was read
DECOMP_FUNC(00236FB0) {
    ctx.eax = decomp::R_SetupProjection(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// R_SetupFrustum (no arguments)
DECOMP_FUNC(0023F130) {
    decomp::R_SetupFrustum(ctx.eax, ctx.ecx, ctx.edx);
    decomp::ReturnCdecl(ctx);
}

// R_RotateForEntity (eax the entity, esi the orientation, edi the view)
DECOMP_FUNC(00237120) {
    decomp::R_RotateForEntity(ctx.eax, ctx.esi, ctx.edi);
    decomp::ReturnCdecl(ctx);
}

// R_RotateForViewer (no arguments): ecx 0 after the copy
DECOMP_FUNC(0023F380) {
    decomp::R_RotateForViewer();
    ctx.ecx = 0;
    decomp::ReturnCdecl(ctx);
}

// R_SetupPortalBevels and R_SetupCullPlanes (no arguments)
DECOMP_FUNC(002377D0) {
    decomp::R_SetupPortalBevels();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002388C0) {
    decomp::R_SetupCullPlanes();
    decomp::ReturnCdecl(ctx);
}

// R_ClipPolygonToPlane (eax the plane; points, count, out; cdecl): eax the points kept
DECOMP_FUNC(0023BB70) {
    using decomp::Arg;
    ctx.eax = decomp::R_ClipPolygonToPlane(ctx.eax, Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2));
    decomp::ReturnCdecl(ctx);
}

// R_LinkEntityToCell: an entity (`ent`, its key `key`) put on a cell's entity list (+0x34; an 8-byte node from the
// pool 0x0095f6d4 by 0x44850: the key, the next) unless it is already first there
void R_LinkEntityToCell(uint32_t ent, uint32_t index, uint32_t key) {
    const uint32_t world = at<uint32_t>(ent, 0x100);
    if (index >= at<uint32_t>(world, 0x18)) index = 0;
    const uint32_t cell = at<uint32_t>(world, 0x1C) + index * 0x50;
    const uint32_t head = at<uint32_t>(cell, 0x34);
    if (head && at<uint32_t>(head, 0) == key) return;
    const uint32_t node = CallReg(&X86Context::ecx, title_global<uint32_t>(0x0095F6D4), 0x00044850, {8, 0});
    at<uint32_t>(node, 0) = key;
    at<uint32_t>(node, 4) = at<uint32_t>(cell, 0x34);
    at<uint32_t>(cell, 0x34) = node;
}

// R_GetCellLighting: the light set of the cell a point (eax, 16-aligned) is in: the cell (CM_CellForPoint 0x23cc80,
// edx the point) of the point raised by 0x0083eb94, else raised again by 0x0083ec30; stored at `out` (ecx, or the
// game's own slot without one). The cell's lighting index (its +0x2c's +0x24's +0x28; -1 for none) picks a light set
// from 0x0095f6a0 (+4 on); with none there yet, the ambient colour is set (0x6f8d0: 0, 0, 1.0) and 0 returned
uint32_t R_GetCellLighting(uint32_t point, uint32_t out) {
    GuestArray<float, 8> local({});
    const uint32_t p = local.addr();
    if (!out) out = p + 0x10;
    float v[4];
    for (uint32_t i = 0; i < 4; i++) v[i] = at<float>(point, i * 4);
    const float lift[4] = {0.0f, 0.0f, g(0x0083EB94), 0.0f};
    for (uint32_t i = 0; i < 4; i++) v[i] = v[i] + lift[i];
    for (uint32_t i = 0; i < 4; i++) at<float>(p, i * 4) = v[i];
    uint32_t cell = CallReg(&X86Context::edx, p, 0x0023CC80, {});
    at<uint32_t>(out, 0) = cell;
    if (cell == 0xFFFFFFFFu) {
        const float again[4] = {0.0f, 0.0f, g(0x0083EC30), 0.0f};
        for (uint32_t i = 0; i < 4; i++) v[i] = v[i] + again[i];
        for (uint32_t i = 0; i < 4; i++) at<float>(p, i * 4) = v[i];
        cell = CallReg(&X86Context::edx, p, 0x0023CC80, {});
        at<uint32_t>(out, 0) = cell;
    }
    cell = at<uint32_t>(out, 0);
    if (cell == 0xFFFFFFFFu) return 0;
    const uint32_t world = title_global<uint32_t>(0x0095F640);
    const uint32_t list = at<uint32_t>(world, 4 + at<uint32_t>(world, 0x1CC) * 4);
    if (cell >= at<uint32_t>(list, 0x1C)) cell = 0;
    const uint32_t c = at<uint32_t>(at<uint32_t>(list, 0x20), cell * 4);
    const uint32_t index = at<uint32_t>(at<uint32_t>(at<uint32_t>(c, 0x2C), 0x24), 0x28);
    if (index == 0xFFFFFFFFu) return 0;
    const uint32_t set = at<uint32_t>(title_global<uint32_t>(0x0095F6A0), 4 + index * 4);
    if (!set) Call(0x0006F8D0, {0, 0, 0x3F800000});
    return set;
}

// R_AddCellSurfaces: a cell (esi) seen for the first time this frame (+0x30 against 0x95e39c): each of its meshes
// (+0x40 the count, +0x44 the list) put on the frame's lists (nglListAddMesh 0x68850) with the world's matrix (rows
// 0x82e160.. times the scale 0x82e140, the last row 0x82e290), then its entities when entities are drawn
void R_AddCellSurfaces(uint32_t cell, uint32_t planes, uint32_t count) {
    const uint32_t frame = title_global<uint32_t>(0x0095E39C);
    if (at<uint32_t>(cell, 0x30) == frame) return;
    at<uint32_t>(cell, 0x30) = frame;
    GuestArray<uint32_t, 16> m({});
    const float s = g(0x0082E140);
    for (uint32_t r = 0; r < 3; r++)
        for (uint32_t i = 0; i < 4; i++) at<float>(m.addr(), r * 0x10 + i * 4) = g(0x0082E160 + r * 0x10 + i * 4) * s;
    for (uint32_t i = 0; i < 4; i++) at<uint32_t>(m.addr(), 0x30 + i * 4) = title_global<uint32_t>(0x0082E290 + i * 4);
    for (uint32_t i = 0; i < at<uint32_t>(cell, 0x40); i++) {
        const uint32_t k = i < at<uint32_t>(cell, 0x40) ? i : 0;
        Call(0x00068850, {at<uint32_t>(at<uint32_t>(cell, 0x44), k * 4), m.addr(), 0, 0});
    }
    if (at<uint32_t>(title_global<uint32_t>(0x0095E36C), 0x20)) R_AddCellEntities(cell, planes, Wrap(count));
}

// R_AddEntitiesToCells: this frame's entity links cleared (each cell's +0x38, the count 0x95e2d4), then each entity of
// the list 0x8db128 (+4 the first, linked through +0; none when the first is the list's own +8, and the last one, whose
// next is 0, never visited) has its waiting flag (+0xec) cleared. A model entity (+0x80 1), when entities are drawn
// (0x95e234's +0x20, kept on the stack), gets its box: the model's (+0xd4; its +0x38 the bounds, mins at +0, maxs at
// +0x10) times its scale (the x87's sqrt of the largest squared length of its three axis rows, +0x94) plus its origin
// (+0xbc). The box and the model's bounds are the game's stack locals (the slot below the return address aligned down
// to 16, less 0xf0; the box at +0x10, the bounds at +0x30, the flag at +0x48), so with no model, or no bounds, the last
// ones there are used. Outside a portal plane (`count` of them) or the view's two (0x95e2c4, and 0x95e2c8 when there is
// one; as in R_AddCellEntities) the flag is set to 2. Otherwise a box wider than 0x83eb84 on two axes is linked
// nowhere. When the point at +0x120 of its +0xd8 is within that one's radius (+0x12c, less 0x83ece8, past 0x83eafc) of
// its point at +0x140, the entity goes to the cell of that one's leaf (+0x130 in the tree 0x95f6b8; none for a negative
// one) with mins and maxs (x, y, z, x), unless the leaf is a node (0xfffe); otherwise, and for a node, into every cell
// its box touches from the world's top node (+0xc). The flag is then cleared
void R_AddEntitiesToCells(uint32_t frame, uint32_t planes, int32_t count) {
    const uint32_t box = frame + 0x10, bounds = frame + 0x30;
    at<uint32_t>(frame, 0x48) = at<uint32_t>(title_global<uint32_t>(0x0095E234), 0x20);
    for (uint32_t i = 0; i < at<uint32_t>(at<uint32_t>(title_global<uint32_t>(0x0095E608), 0x100), 0x18); i++)
        at<uint32_t>(Cell(int32_t(i)), 0x38) = 0;
    title_global<uint32_t>(0x0095E2D4) = 0;
    const uint32_t list = title_global<uint32_t>(0x008DB128);
    uint32_t ent = at<uint32_t>(list, 4);
    uint32_t next = ent ? at<uint32_t>(ent, 0) : 0;
    at<uint32_t>(frame, 0x2C) = next;
    if (ent == list + 8 || !next) return;
    // a plane's distance to the box's corner its bytes choose (+0x10..+0x12), z first or x first; true when outside
    auto outside = [&](uint32_t p, bool zyx) {
        const float x = at<float>(box + at<uint8_t>(p, 0x10), 0) * at<float>(p, 0);
        const float y = at<float>(box + at<uint8_t>(p, 0x11), 0) * at<float>(p, 4);
        const float z = at<float>(box + at<uint8_t>(p, 0x12), 0) * at<float>(p, 8);
        float d;
        if (zyx) {
            d = z + y;
            d = d + x;
        } else {
            d = x + y;
            d = d + z;
        }
        return at<float>(p, 0xC) > d;
    };
    for (;;) {
        at<uint8_t>(ent, 0xEC) = 0;
        if (at<uint32_t>(ent, 0x80) == 1 && at<uint32_t>(frame, 0x48)) {
            float len[3];
            for (uint32_t r = 0; r < 3; r++) {
                float s = at<float>(ent, 0x94 + r * 0xC) * at<float>(ent, 0x94 + r * 0xC);
                const float b = at<float>(ent, 0x98 + r * 0xC) * at<float>(ent, 0x98 + r * 0xC);
                s = s + b;
                const float c = at<float>(ent, 0x9C + r * 0xC) * at<float>(ent, 0x9C + r * 0xC);
                s = s + c;
                len[r] = s;
            }
            float longest = len[0];
            if (len[1] > longest) longest = len[1];
            if (len[2] > longest) longest = len[2];
            const float scale = float(X87(std::sqrt(double(longest))));
            at<float>(frame, 0xC) = scale;
            const uint32_t model = at<uint32_t>(ent, 0xD4);
            if (model) {
                const uint32_t mb = at<uint32_t>(model, 0x38);
                if (mb) {
                    for (uint32_t i = 0; i < 3; i++) at<uint32_t>(bounds, i * 4) = at<uint32_t>(mb, i * 4);
                    for (uint32_t i = 0; i < 3; i++) at<uint32_t>(bounds, 0xC + i * 4) = at<uint32_t>(mb, 0x10 + i * 4);
                }
                for (uint32_t i = 0; i < 6; i++) {
                    float v = at<float>(bounds, i * 4) * scale;
                    v = v + at<float>(ent, 0xBC + (i % 3) * 4);
                    at<float>(box, i * 4) = v;
                }
            }
            float mn[3], mx[3];
            for (uint32_t i = 0; i < 3; i++) mn[i] = at<float>(box, i * 4), mx[i] = at<float>(box, 0xC + i * 4);
            bool out = false;
            for (int32_t i = 0; i < count && !out; i++) out = outside(planes + uint32_t(i) * 0x14, false);
            if (!out) out = outside(title_global<uint32_t>(0x0095E2C4), true);
            if (!out) {
                const uint32_t far = title_global<uint32_t>(0x0095E2C8);
                if (far) out = outside(far, true);
            }
            if (out) {
                at<uint8_t>(ent, 0xEC) = 2;
            } else {
                const float eps = g(0x0083EB84);
                const float dx = mx[0] - mn[0], dy = mx[1] - mn[1];
                bool wide;
                if (dx > eps) {
                    wide = dy > eps || mx[2] - mn[2] > eps;
                } else {
                    wide = dy > eps && mx[2] - mn[2] > eps;
                }
                if (!wide) {
                    const uint32_t light = at<uint32_t>(ent, 0xD8);
                    const float radius = at<float>(light, 0x12C) - g(0x0083ECE8);
                    at<float>(frame, 0x4C) = radius;
                    bool linked = false;
                    if (radius > g(0x0083EAFC)) {
                        float d[4];
                        for (uint32_t i = 0; i < 4; i++) {
                            at<uint32_t>(frame, 0x90 + i * 4) = at<uint32_t>(light, 0x120 + i * 4);
                            const float v = at<float>(light, 0x120 + i * 4) - at<float>(light, 0x140 + i * 4);
                            d[i] = v * v;
                        }
                        float dist = d[0] + d[1];
                        dist = dist + d[2];
                        at<float>(frame, 0xE0) = dist;
                        for (uint32_t i = 1; i < 4; i++) at<float>(frame, 0xE0 + i * 4) = d[i];
                        const float r2 = radius * radius;
                        if (r2 > dist) {
                            const uint32_t tree = title_global<uint32_t>(0x0095F6B8);
                            uint32_t index = at<uint32_t>(light, 0x130);
                            if (index >= at<uint32_t>(tree, 8)) index = 0;
                            const int16_t leaf = at<int16_t>(at<uint32_t>(tree, 0xC) + index * 16, 2);
                            if (uint16_t(leaf) != 0xFFFE) {
                                if (leaf >= 0) {
                                    const uint32_t cell = Cell(leaf);
                                    const uint32_t lo = frame + 0xD0, hi = frame + 0xA0;
                                    const uint32_t lo2 = frame + 0x50, hi2 = frame + 0x80;  // the same, built here first
                                    for (uint32_t i = 0; i < 4; i++) at<float>(hi, i * 4) = at<float>(hi2, i * 4) = mx[i < 3 ? i : 0];
                                    for (uint32_t i = 0; i < 4; i++) at<float>(lo, i * 4) = at<float>(lo2, i * 4) = mn[i < 3 ? i : 0];
                                    R_AddCellEntityLink(cell, lo, hi, ent);
                                }
                                linked = true;
                            }
                        }
                    }
                    if (!linked) {
                        const uint32_t lo = frame + 0xC0, hi = frame + 0xB0;
                        const uint32_t lo2 = frame + 0x70, hi2 = frame + 0x60;  // the same, built here first
                        for (uint32_t i = 0; i < 4; i++) at<float>(hi, i * 4) = at<float>(hi2, i * 4) = mx[i < 3 ? i : 0];
                        for (uint32_t i = 0; i < 4; i++) at<float>(lo, i * 4) = at<float>(lo2, i * 4) = mn[i < 3 ? i : 0];
                        const uint32_t top = at<uint32_t>(at<uint32_t>(title_global<uint32_t>(0x0095E608), 0x100), 0xC);
                        R_AddEntityToCells_r(top, ent, lo, hi);
                    }
                }
                at<uint8_t>(ent, 0xEC) = 0;
            }
        }
        ent = next;
        if (!ent) return;
        next = at<uint32_t>(ent, 0);
        at<uint32_t>(frame, 0x2C) = next;
        if (!next) return;
    }
}

// R_SetupEntityLighting: an entity's cached lighting (eax: +0 valid, +4 its time left, +8 the origin it was
// sampled at, +0x14 the lights) for an origin (edi): its time less the frame time (0x8ddaa0); still valid and either
// time left or the same origin, the cached lights applied (R_ApplyCachedLighting 0x23c380). Otherwise the origin's
// light grid cell found (0x23e510) and sampled (R_SampleLightGrid 0x242e90), the origin kept and a new time drawn from
// the game's random seed (0x8d5a70) at the x87's precision; the default lighting when no cell. eax as the call left it
uint32_t R_SetupEntityLighting(uint32_t cache, uint32_t origin) {
    GuestArray<uint32_t, 8> frame({});
    const uint32_t cell_out = frame.addr() + 0xC, copy = frame.addr() + 0x10;
    for (uint32_t i = 0; i < 4; i++) at<uint32_t>(copy, i * 4) = at<uint32_t>(origin, i * 4);
    const float left = at<float>(cache, 4) - g(0x008DDAA0);
    at<float>(cache, 4) = left;
    if (at<uint32_t>(cache, 0)) {
        bool cached = left > g(0x0083EAFC);
        if (!cached)
            cached = at<float>(cache, 8) == at<float>(origin, 0) && at<float>(cache, 0xC) == at<float>(origin, 4) &&
                     at<float>(cache, 0x10) == at<float>(origin, 8);
        if (cached) return CallReg(&X86Context::esi, cache + 0x14, 0x0023C380, {});
    }
    const uint32_t grid = CallRegs(0x0023E510, {{&X86Context::eax, copy}, {&X86Context::ecx, cell_out}}, {});
    if (!grid || Wrap(at<uint32_t>(cell_out, 0)) < 0) return Call(0x0023CDA0, {});
    CallEax(0x00242E90, at<uint32_t>(cell_out, 0), {grid, copy, cache + 0x14});
    uint32_t seed = title_global<uint32_t>(0x008D5A70) * 0x343FD;
    at<uint32_t>(cache, 0) = 1;
    at<uint32_t>(cache, 8) = at<uint32_t>(origin, 0);
    seed += 0x269EC3;
    at<uint32_t>(cache, 0xC) = at<uint32_t>(origin, 4);
    title_global<uint32_t>(0x008D5A70) = seed;
    const uint32_t r = seed >> 17;
    at<uint32_t>(cache, 0x10) = at<uint32_t>(origin, 8);
    const float fr = float(int32_t(r));
    double v = X87(double(fr) * double(g(0x0083F0D4)));
    v = X87(v / double(g(0x0083EBC8)));
    v = X87(v + double(g(0x0083F0D0)));
    at<float>(cache, 4) = float(v);
    return r;
}

// R_SampleLightGridStatic: a static model's lighting at a point, from the light grid area (0x20 bytes each: +0 the
// origin, +0xc the cell size x and y, +0x14 the width and height in samples, +0x18 the first sample, +0x1c the cell)
// of the cell `cell` in `grid` (+0 the lights, 0x1c bytes each: +0 the origin or direction, +0xc nonzero for a point
// light, +0x10 the colour; +8 the samples; +0x10 the light references, word pairs {light, weight}; +0x18 the areas,
// +0x1c their count); nothing at all without an area. The point's place in the area clamped to its samples; the four
// samples around it (5-bit r, g, b at bits 0, 5, 10) blended bilinearly into the ambient, (r, g, b, 1) at colors +
// 0x30. Each sample's references (count at bits 15-16, the first at bits 17 and up) merged by light, their weights
// times the corner's weight added at the x87's precision and truncated (_ftol). The three strongest, in turn, go to
// directions and colors (16 bytes each): a directional light's 16 bytes as they are, a point light's direction from
// it to the point, normalized (RSQRTSS and a Newton step; 0x82e6a0 for a zero length), w 0; its colour times its
// weight / 65535 (0x83f03c), w 1. The slots left over are zeroed (0x82e680). eax as the game leaves it
uint32_t R_SampleLightGridStatic(uint32_t cell, uint32_t grid, uint32_t point, uint32_t directions, uint32_t colors) {
    const int32_t area_count = Wrap(at<uint32_t>(grid, 0x1C));
    int32_t found = 0;
    while (found < area_count && at<uint32_t>(at<uint32_t>(grid, 0x18) + uint32_t(found) * 0x20, 0x1C) != cell) found++;
    if (found >= area_count) return uint32_t(area_count);
    const uint32_t area = at<uint32_t>(grid, 0x18) + uint32_t(found) * 0x20;
    if (!area) return uint32_t(area_count);

    // the point's place in the area: sample (x, y) and its fraction (fx, fy)
    const float ox = at<float>(point, 0) - at<float>(area, 0);
    const float oy = at<float>(point, 4) - at<float>(area, 4);
    float fx = ox / at<float>(area, 0xC);
    float fy = oy / at<float>(area, 0x10);
    int32_t x = sse_cvtt(fx), y = sse_cvtt(fy);
    const int32_t wm = int32_t(at<uint16_t>(area, 0x14)) - 1;
    if (x < 0) fx = 0.0f, x = 0;
    if (x >= wm) x = wm - 1, fx = float(x);
    const int32_t hm = int32_t(at<uint16_t>(area, 0x16)) - 1;
    if (y < 0) y = 0, fy = 0.0f;
    if (y >= hm) y = hm - 1, fy = float(y);
    const uint32_t width = at<uint16_t>(area, 0x14);
    const float one = g(0x0083EB20);
    fx = fx - float(x);
    fy = fy - float(y);
    const uint32_t index = width * uint32_t(y) + at<uint32_t>(area, 0x18) + uint32_t(x);
    const uint32_t samples = at<uint32_t>(grid, 8);
    uint32_t corners[4];
    corners[0] = samples + index * 4;
    corners[2] = samples + (width + index) * 4;
    corners[3] = corners[2] + 4;
    corners[1] = corners[0] + 4;
    const float gy = one - fy, gx = one - fx;
    float weights[4];
    weights[0] = gx * gy;
    weights[2] = gx * fy;
    weights[1] = gy * fx;
    weights[3] = fy * fx;

    // the ambient: each corner's (r, g, b) times its weight, summed in corner order
    float rgb[4][3];
    for (int c = 0; c < 4; c++) {
        const uint32_t sample = at<uint32_t>(corners[c], 0);
        rgb[c][0] = GridChannel(sample);
        rgb[c][1] = GridChannel(sample >> 5);
        rgb[c][2] = GridChannel(sample >> 10);
    }
    float ambient[3];
    for (int i = 0; i < 3; i++) {
        float t = rgb[0][i] * weights[0];
        const float b = rgb[1][i] * weights[1];
        t = t + b;
        const float d = rgb[2][i] * weights[2];
        t = t + d;
        const float e = rgb[3][i] * weights[3];
        t = t + e;
        ambient[i] = t;
    }
    for (int i = 0; i < 3; i++) at<float>(colors, 0x30 + i * 4) = ambient[i];
    at<uint32_t>(colors, 0x3C) = title_global<uint32_t>(0x0082ECB0);

    // the corners' light references merged: {light, weight}
    uint16_t light[12] = {}, weight[12] = {};
    int32_t count = 0;
    for (int c = 0; c < 4; c++) {
        const uint32_t sample = at<uint32_t>(corners[c], 0);
        uint32_t n = (sample >> 15) & 3;
        if (!n) continue;
        uint32_t ref = at<uint32_t>(grid, 0x10) + (sample >> 17) * 4;
        for (; n; n--, ref += 4) {
            int32_t i = 0;
            while (i < count && light[i] != at<uint16_t>(ref, 0)) i++;
            if (i < count) {
                const double v = X87(double(int32_t(at<uint16_t>(ref, 2))) * double(weights[c]));
                x87_push(*t_ctx, X87(v + double(int32_t(weight[i]))));
                weight[i] = uint16_t(Call(0x001F0BF4, {}));  // _ftol
                continue;
            }
            light[count] = at<uint16_t>(ref, 0);
            x87_push(*t_ctx, X87(double(int32_t(at<uint16_t>(ref, 2))) * double(weights[c])));
            weight[count] = uint16_t(Call(0x001F0BF4, {}));  // _ftol
            count++;
        }
    }

    // the three strongest, each taken out of the merge in turn
    int32_t n = 0;
    for (; n < (count < 3 ? count : 3); n++) {
        int32_t best = 0, strongest = 0;
        for (int32_t i = 0; i < count; i++) {
            if (int32_t(weight[i]) > strongest) strongest = weight[i], best = i;
        }
        const uint32_t l = at<uint32_t>(grid, 0) + uint32_t(light[best]) * 0x1C;
        weight[best] = 0;
        const uint32_t dir = directions + uint32_t(n) * 16;
        if (at<float>(l, 0xC) == 0.0f) {
            uint32_t v[4];
            for (uint32_t i = 0; i < 4; i++) v[i] = at<uint32_t>(l, i * 4);
            for (uint32_t i = 0; i < 4; i++) at<uint32_t>(dir, i * 4) = v[i];
        } else {
            const float lo[3] = {at<float>(l, 0), at<float>(l, 4), at<float>(l, 8)};
            float d[3];
            for (int i = 0; i < 3; i++) d[i] = at<float>(point, i * 4) - lo[i];
            float sq[3];
            for (int i = 0; i < 3; i++) sq[i] = d[i] * d[i];
            float len = sq[0] + sq[1];
            len = len + sq[2];
            float scale;
            if (len == 0.0f) {
                scale = g(0x0082E6A0);
            } else {
                const float a = std::bit_cast<float>(~title_global<uint32_t>(0x0082E620) & Bits(len));
                const float r = 1.0f / std::sqrt(a);
                float t = r * r;
                t = t * a;
                scale = g(0x0082E660) - t;
                scale = scale * r;
                scale = scale * g(0x0082E670);
            }
            for (int i = 0; i < 3; i++) at<float>(dir, i * 4) = d[i] * scale;
            at<uint32_t>(dir, 0xC) = title_global<uint32_t>(0x0082ECA0);
        }
        const float w = float(strongest) * g(0x0083F03C);
        float col[3];
        for (int i = 0; i < 3; i++) col[i] = at<float>(l, 0x10 + i * 4) * w;
        const uint32_t out = colors + uint32_t(n) * 16;
        for (int i = 0; i < 3; i++) at<float>(out, i * 4) = col[i];
        at<uint32_t>(out, 0xC) = title_global<uint32_t>(0x0082ECB0);
    }
    if (n >= 3) return uint32_t(count);
    for (; n < 3; n++) {
        for (uint32_t i = 0; i < 4; i++) at<uint32_t>(directions + uint32_t(n) * 16, i * 4) = title_global<uint32_t>(0x0082E680 + i * 4);
        for (uint32_t i = 0; i < 4; i++) at<uint32_t>(colors + uint32_t(n) * 16, i * 4) = title_global<uint32_t>(0x0082E680 + i * 4);
    }
    return colors + 0x30;
}

// R_SampleLightGrid: an entity's lighting at a point, from the light grid area of the cell `cell` in `grid` (laid out
// as for R_SampleLightGridStatic) into `out` (+0 the ambient, +0xc three lights' colours, 16 bytes each, +0x3c their
// directions, 12 bytes each, +0x60 their count), or into a buffer of its own when `out` is 0 (its address left in
// that argument's stack slot, `out_slot`). Without an area: the ambient (0, 0, 1) set (nglSetAmbientColor 0x6f8d0)
// and given. Otherwise the ambient and the merged light references as in the static sampling; the three strongest,
// in turn, each colour times its weight / 65535 (0x83f03c) with that in w, its direction (a directional light's
// (x, y, z, x) as it is, a point light's from it to the point, normalized as there), both handed to
// nglAddDirectionalLight (0x6f960), and the colour times 0x8db118 added to the ambient; the ambient then set.
// eax as the last call leaves it, or `out` without an area
uint32_t R_SampleLightGrid(uint32_t cell, uint32_t grid, uint32_t point, uint32_t out, uint32_t out_slot) {
    const int32_t area_count = Wrap(at<uint32_t>(grid, 0x1C));
    uint32_t area = 0;
    for (int32_t i = 0; i < area_count; i++) {
        const uint32_t a = at<uint32_t>(grid, 0x18) + uint32_t(i) * 0x20;
        if (at<uint32_t>(a, 0x1C) == cell) {
            area = a;
            break;
        }
    }
    if (!area) {
        Call(0x0006F8D0, {0, 0, 0x3F800000});  // nglSetAmbientColor
        if (!out) return 0;
        at<uint32_t>(out, 0) = 0;
        at<uint32_t>(out, 4) = 0;
        at<uint32_t>(out, 0x60) = 0;
        at<uint32_t>(out, 8) = title_global<uint32_t>(0x0083EB20);
        return out;
    }

    // the point's place in the area: sample (x, y) and its fraction (fx, fy)
    const float ox = at<float>(point, 0) - at<float>(area, 0);
    const float oy = at<float>(point, 4) - at<float>(area, 4);
    float fx = ox / at<float>(area, 0xC);
    float fy = oy / at<float>(area, 0x10);
    int32_t x = sse_cvtt(fx), y = sse_cvtt(fy);
    const int32_t wm = int32_t(at<uint16_t>(area, 0x14)) - 1;
    if (x < 0) fx = 0.0f, x = 0;
    if (x >= wm) x = wm - 1, fx = float(x);
    const int32_t hm = int32_t(at<uint16_t>(area, 0x16)) - 1;
    if (y < 0) fy = 0.0f, y = 0;
    if (y >= hm) y = hm - 1, fy = float(y);
    const uint32_t width = at<uint16_t>(area, 0x14);
    const float one = g(0x0083EB20);
    fx = fx - float(x);
    fy = fy - float(y);
    const uint32_t index = width * uint32_t(y) + at<uint32_t>(area, 0x18) + uint32_t(x);
    const uint32_t samples = at<uint32_t>(grid, 8);
    uint32_t corners[4];
    corners[0] = samples + index * 4;
    corners[1] = corners[0] + 4;
    corners[2] = samples + (width + index) * 4;
    corners[3] = corners[2] + 4;
    const float gy = one - fy, gx = one - fx;
    float weights[4];
    weights[0] = gx * gy;
    weights[2] = gx * fy;
    weights[1] = gy * fx;
    weights[3] = fy * fx;

    // the ambient: each corner's (r, g, b) times its weight, summed in corner order
    float rgb[4][3];
    for (int c = 0; c < 4; c++) {
        const uint32_t sample = at<uint32_t>(corners[c], 0);
        rgb[c][0] = GridChannel(sample);
        rgb[c][1] = GridChannel(sample >> 5);
        rgb[c][2] = GridChannel(sample >> 10);
    }
    float ambient[3];
    for (int i = 0; i < 3; i++) {
        float t = rgb[0][i] * weights[0];
        const float b = rgb[1][i] * weights[1];
        t = t + b;
        const float d = rgb[2][i] * weights[2];
        t = t + d;
        const float e = rgb[3][i] * weights[3];
        t = t + e;
        ambient[i] = t;
    }
    GuestArray<uint32_t, 0x20> own({});
    if (!out) {
        // the game's own buffer, 0x68 below its 16-aligned frame
        at<uint32_t>(out_slot, 0) = ((out_slot - 0x10) & ~15u) - 0x68;
        out = own.addr();
    }
    at<float>(out, 0) = ambient[0];
    at<float>(out, 4) = ambient[1];
    at<uint32_t>(out, 0x60) = 0;
    at<float>(out, 8) = ambient[2];

    // the corners' light references merged: {light, weight}
    uint16_t light[12] = {}, weight[12] = {};
    int32_t count = 0;
    for (int c = 0; c < 4; c++) {
        const uint32_t sample = at<uint32_t>(corners[c], 0);
        uint32_t n = (sample >> 15) & 3;
        if (!n) continue;
        uint32_t ref = at<uint32_t>(grid, 0x10) + (sample >> 17) * 4;
        for (; n; n--, ref += 4) {
            int32_t i = 0;
            while (i < count && light[i] != at<uint16_t>(ref, 0)) i++;
            if (i < count) {
                const double v = X87(double(int32_t(at<uint16_t>(ref, 2))) * double(weights[c]));
                x87_push(*t_ctx, X87(v + double(int32_t(weight[i]))));
                weight[i] = uint16_t(Call(0x001F0BF4, {}));  // _ftol
                continue;
            }
            light[count] = at<uint16_t>(ref, 0);
            x87_push(*t_ctx, X87(double(int32_t(at<uint16_t>(ref, 2))) * double(weights[c])));
            weight[count] = uint16_t(Call(0x001F0BF4, {}));  // _ftol
            count++;
        }
    }

    // the three strongest, each taken out of the merge in turn and added to the scene
    for (int32_t k = 0; k < (count < 3 ? count : 3); k++) {
        int32_t best = 0, strongest = 0;
        for (int32_t i = 0; i < count; i++) {
            if (int32_t(weight[i]) > strongest) strongest = weight[i], best = i;
        }
        weight[best] = 0;
        const uint32_t l = at<uint32_t>(grid, 0) + uint32_t(light[best]) * 0x1C;
        const uint32_t n = at<uint32_t>(out, 0x60);
        const uint32_t col = out + n * 16 + 0xC;
        const float w = float(strongest) * g(0x0083F03C);
        for (int i = 0; i < 3; i++) at<float>(col, i * 4) = at<float>(l, 0x10 + i * 4) * w;
        at<float>(col, 0xC) = w;
        const uint32_t dir_out = out + (n * 3 + 0xF) * 4;
        GuestArray<uint32_t, 8> args({});
        const uint32_t dir = args.addr(), color = args.addr() + 0x10;
        const uint32_t v[4] = {at<uint32_t>(l, 0), at<uint32_t>(l, 4), at<uint32_t>(l, 8), at<uint32_t>(l, 0)};
        if (at<float>(l, 0xC) == 0.0f) {
            for (int i = 0; i < 4; i++) at<uint32_t>(dir, i * 4) = v[i];
        } else {
            float d[4];
            for (int i = 0; i < 4; i++) d[i] = at<float>(point, i * 4) - std::bit_cast<float>(v[i]);
            float sq[3];
            for (int i = 0; i < 3; i++) sq[i] = d[i] * d[i];
            float len = sq[0] + sq[1];
            len = len + sq[2];
            float scale;
            if (len == 0.0f) {
                scale = g(0x0082E6A0);
            } else {
                const float a = std::bit_cast<float>(~title_global<uint32_t>(0x0082E620) & Bits(len));
                const float r = 1.0f / std::sqrt(a);
                float t = r * r;
                t = t * a;
                scale = g(0x0082E660) - t;
                scale = scale * r;
                scale = scale * g(0x0082E670);
            }
            for (int i = 0; i < 4; i++) at<float>(dir, i * 4) = d[i] * scale;
        }
        for (int i = 0; i < 4; i++) at<uint32_t>(color, i * 4) = at<uint32_t>(col, i * 4);
        Call(0x0006F960, {0xFFFFFFFF, dir, color});  // nglAddDirectionalLight
        for (int i = 0; i < 3; i++) at<uint32_t>(dir_out, i * 4) = at<uint32_t>(dir, i * 4);
        const float s = g(0x008DB118);
        const float c0 = at<float>(col, 0) * s;
        const float c2 = at<float>(col, 8) * s;
        const float c1 = s * at<float>(col, 4);
        const float sum[3] = {at<float>(out, 0) + c0, at<float>(out, 4) + c1, at<float>(out, 8) + c2};
        for (int i = 0; i < 3; i++) at<float>(out, i * 4) = sum[i];
        at<uint32_t>(out, 0x60) = at<uint32_t>(out, 0x60) + 1;
    }
    return Call(0x0006F8D0, {at<uint32_t>(out, 0), at<uint32_t>(out, 4), at<uint32_t>(out, 8)});  // nglSetAmbientColor
}

// R_ModelBoxBounds: a model's bounds (mins, maxs; 0 when it has no meshes, else 1) from each mesh's box (+0x38 the
// count, +0x3c the list; a mesh's +0 maxs, +0x10 mins, +0x28 its bone): all eight corners through the bone's matrix
// (0x40 bytes each in the bone list) and then the axis (ecx, three rows of three), in the game's SSE order
uint32_t R_ModelBoxBounds(uint32_t axis, uint32_t model, uint32_t mins, uint32_t maxs, uint32_t bones) {
    if (!at<uint32_t>(model, 0x38)) return 0;
    for (uint32_t i = 0; i < 3; i++) at<float>(mins, i * 4) = g(0x0082EED0);
    for (uint32_t i = 0; i < 3; i++) at<float>(maxs, i * 4) = g(0x0083EF2C);
    for (uint32_t k = 0; k < at<uint32_t>(model, 0x38); k++) {
        const uint32_t mesh = at<uint32_t>(at<uint32_t>(model, 0x3C), (k < at<uint32_t>(model, 0x38) ? k : 0) * 4);
        const uint32_t bone = (at<uint32_t>(mesh, 0x28) << 6) + bones;
        for (uint32_t c = 0; c < 8; c++) {
            const float x = at<float>(mesh, (c & 1) ? 0 : 0x10);
            const float y = at<float>(mesh, (c & 2) ? 4 : 0x14);
            const float z = at<float>(mesh, (c & 4) ? 8 : 0x18);
            float v[3];
            for (uint32_t i = 0; i < 3; i++) {
                const float a = at<float>(bone, i * 4) * x;
                float t = at<float>(bone, 0x30 + i * 4) + a;
                const float b = at<float>(bone, 0x10 + i * 4) * y;
                t = t + b;
                const float d = at<float>(bone, 0x20 + i * 4) * z;
                t = t + d;
                v[i] = t;
            }
            float o[3];
            for (uint32_t i = 0; i < 3; i++) {
                float t = at<float>(axis, i * 4) * v[0];
                const float b = at<float>(axis, 0x18 + i * 4) * v[2];
                t = t + b;
                const float d = at<float>(axis, 0xC + i * 4) * v[1];
                t = t + d;
                o[i] = t;
            }
            for (uint32_t i = 0; i < 3; i++) {
                if (at<float>(mins, i * 4) > o[i]) at<float>(mins, i * 4) = o[i];
                if (o[i] > at<float>(maxs, i * 4)) at<float>(maxs, i * 4) = o[i];
            }
        }
    }
    return 1;
}

// R_ModelBoneMatrices: a model's bone matrices (four rows of four floats, 0x40 bytes each), worked out in place from
// its first level of detail (the first non-zero pointer from +0x24; its +8 the bone info: +0 the count of local
// transforms, +4 those transforms, 0x30 bytes each, +0x10 the bone count, +0x14 a 12-byte entry per bone with the
// parent's slot at +8). A bone with no parent (negative) gets the rows at 0x0082e160 scaled by 0x0082e140 and the
// origin at 0x0082e290; any other bone its local 3x4 transform times its parent's matrix, rows written before the
// origin is summed (so a bone that is its own parent reads its new rows), sums in the game's SSE order
uint32_t R_ModelBoneMatrices(uint32_t model, uint32_t matrices) {
    uint32_t lod = 0;
    while (!at<uint32_t>(model, 0x24 + lod * 4)) lod++;
    const uint32_t info = at<uint32_t>(at<uint32_t>(model, 0x24 + lod * 4), 8);
    const int32_t count = Wrap(at<uint32_t>(info, 0x10));
    uint32_t i = 0;
    for (; Wrap(i) < count; i++) {
        const uint32_t out = matrices + (i << 6);
        const uint32_t slot = i < at<uint32_t>(info, 0x10) ? i : 0;
        const int32_t parent = Wrap(at<uint32_t>(at<uint32_t>(info, 0x14) + slot * 12, 8));
        if (parent < 0) {
            for (uint32_t r = 0; r < 3; r++) {
                const float s = g(0x0082E140);
                float row[4];
                for (uint32_t j = 0; j < 4; j++) row[j] = g(0x0082E160 + r * 0x10 + j * 4) * s;
                for (uint32_t j = 0; j < 4; j++) at<float>(out, r * 0x10 + j * 4) = row[j];
            }
            for (uint32_t j = 0; j < 4; j++) at<uint32_t>(out, 0x30 + j * 4) = title_global<uint32_t>(0x0082E290 + j * 4);
            continue;
        }
        const uint32_t bone = i < at<uint32_t>(info, 0) ? i : 0;
        const uint32_t local = bone * 0x30 + at<uint32_t>(info, 4);
        const uint32_t m = (uint32_t(parent) << 6) + matrices;
        float q[9], p[3][4];
        for (uint32_t k = 0; k < 9; k++) q[k] = at<float>(local, k * 4);
        for (uint32_t r = 0; r < 3; r++)
            for (uint32_t j = 0; j < 4; j++) p[r][j] = at<float>(m, r * 0x10 + j * 4);
        float rows[3][4];
        for (uint32_t r = 0; r < 3; r++)
            for (uint32_t j = 0; j < 4; j++) {
                const float a = p[0][j] * q[r * 3];
                const float b = p[1][j] * q[r * 3 + 1];
                const float c = p[2][j] * q[r * 3 + 2];
                float t = a + b;
                t = t + c;
                rows[r][j] = t;
            }
        for (uint32_t r = 0; r < 3; r++)
            for (uint32_t j = 0; j < 4; j++) at<float>(out, r * 0x10 + j * 4) = rows[r][j];
        // the origin: read after the rows are written, the parent's rows and the last three floats again
        const float q9 = at<float>(local, 0x24), q10 = at<float>(local, 0x28), q11 = at<float>(local, 0x2C);
        float org[4];
        for (uint32_t j = 0; j < 4; j++) {
            const float c = at<float>(m, 0x20 + j * 4) * q11;
            const float b = at<float>(m, 0x10 + j * 4) * q10;
            const float a = at<float>(m, j * 4) * q9;
            float t = at<float>(m, 0x30 + j * 4) + a;
            t = t + b;
            t = t + c;
            org[j] = t;
        }
        for (uint32_t j = 0; j < 4; j++) at<float>(out, 0x30 + j * 4) = org[j];
    }
    return i;
}

// R_AddStaticModel: a cell's static model (eax; +0x68 its model data, whose first level of detail is the first non-zero
// pointer from +0x24, its +8 the bone info with the bone count at +0x10, +0x28 the mesh count and +0x2c the meshes) put
// on the frame's lists. A model of more than 32 bones is left out (eax that level of detail, or its slot's address when
// the first slot is empty). Otherwise its bone matrices worked out into the game's 32 (0x98dc20, built once, guarded by
// bit 0 of 0x98e420) and the lights made ready (0x6f7c0). The lighting state (+0x64): 0 the first time, when the cell
// of its origin (+0x90, the point (x, y, z, x)) is looked for, the origin moved by 0x83f0d8 (-24) and then by 0x83ef04
// (24) when not found; a cell found with a light set gives the light grid's sample into +0 (R_SampleLightGrid, state
// 2); none gives the default ambient (1, 0, 0) at +0, the state 1 when a light set was found for no cell, else 0. State
// 2 applies the cached lighting (R_ApplyCachedLighting 0x23c380). A model whose alpha (+0x9c) is not 1 gets its colour
// (0x98dbe0: 2 and four of the alpha). The frame's scratch memory (0x9025a8, 8-aligned) gets a light state: two words
// cleared, room for 0x902904 slots, the bit of slot 0x902914 set and the lights put in that slot. Then each bone's mesh
// (by bone index, the first for one past the mesh count) that is there goes to nglListAddMesh (0x68850) with its bone
// matrix times the model's (rows +0x6c, +0x78, +0x84 and the origin +0x90; sums in the game's SSE order), the colour
// (or 0) and the light state. eax the bone count (0 when no bone info)
uint32_t R_AddStaticModel(uint32_t inst) {
    const uint32_t model = at<uint32_t>(inst, 0x68);
    auto lod_info = [&]() {
        uint32_t lod = 0;
        while (!at<uint32_t>(model, 0x24 + lod * 4)) lod++;
        return at<uint32_t>(at<uint32_t>(model, 0x24 + lod * 4), 8);
    };
    {
        uint32_t lod = 0;
        while (!at<uint32_t>(model, 0x24 + lod * 4)) lod++;
        const uint32_t first = at<uint32_t>(model, 0x24 + lod * 4);
        const uint32_t info = at<uint32_t>(first, 8);
        // eax: the level of detail, or the address of its slot when the first slot is empty (the game's search
        // leaves its pointer there)
        const uint32_t eax = lod ? model + 0x24 + lod * 4 : first;
        if (info && Wrap(at<uint32_t>(info, 0x10)) > 0x20) return eax;
    }
    if (!(title_global<uint8_t>(0x0098E420) & 1)) {
        title_global<uint32_t>(0x0098E420) |= 1;
        Call(0x00011240, {0x0098DC20, 0x40, 0x20, 0x0001B920});
    }
    // locals the callees read: +0 the origin, +0x10 a raised origin, +0x20 the cell, +0x24 the light state's
    // address, +0x28 the sample's spare slot, +0x40 a mesh's matrix
    GuestArray<uint32_t, 32> frame({});
    const uint32_t point = frame.addr(), raised = point + 0x10, cell = point + 0x20, state = point + 0x24;
    const uint32_t spare = point + 0x28, matrix = point + 0x40;
    R_ModelBoneMatrices(model, 0x0098DC20);
    // the model's matrix: three rows with w 0, the origin with w 1
    uint32_t mrow[4][4];
    for (uint32_t r = 0; r < 4; r++) {
        for (uint32_t j = 0; j < 3; j++) mrow[r][j] = at<uint32_t>(inst, 0x6C + r * 0xC + j * 4);
        mrow[r][3] = r == 3 ? title_global<uint32_t>(0x0083EB20) : 0;
    }
    const uint32_t lights = Call(0x0006F7C0, {});
    for (uint32_t j = 0; j < 3; j++) at<uint32_t>(point, j * 4) = at<uint32_t>(inst, 0x90 + j * 4);
    at<uint32_t>(point, 0xC) = at<uint32_t>(inst, 0x90);
    const uint32_t lit = at<uint32_t>(inst, 0x64);
    if (!lit) {
        at<uint32_t>(inst, 0x64) = 1;
        uint32_t grid = R_GetCellLighting(point, cell);
        for (uint32_t k = 0; !grid && k < 2; k++) {
            const float lift[4] = {0.0f, 0.0f, g(k ? 0x0083EF04 : 0x0083F0D8), 0.0f};
            for (uint32_t j = 0; j < 4; j++) at<float>(raised, j * 4) = at<float>(point, j * 4) + lift[j];
            grid = R_GetCellLighting(raised, cell);
        }
        if (!grid) at<uint32_t>(inst, 0x64) = 0;
        if (!grid || Wrap(at<uint32_t>(cell, 0)) < 0) {
            at<uint32_t>(inst, 0) = title_global<uint32_t>(0x0083EB20);
            at<uint32_t>(inst, 4) = 0;
            at<uint32_t>(inst, 8) = 0;
        } else {
            R_SampleLightGrid(at<uint32_t>(cell, 0), grid, point, inst, spare);
            at<uint32_t>(inst, 0x64) = 2;
        }
    } else if (lit == 2) {
        CallReg(&X86Context::esi, inst, 0x0023C380, {});
    }
    uint32_t color = 0;
    if (!(at<float>(inst, 0x9C) == g(0x0083EB20))) {
        if (!(title_global<uint8_t>(0x0098E420) & 2)) {
            title_global<uint32_t>(0x0098E420) |= 2;
            title_global<uint32_t>(0x0098DBE0) = 2;
        }
        const uint32_t a = at<uint32_t>(inst, 0x9C);
        for (uint32_t j = 0; j < 4; j++) title_global<uint32_t>(0x0098DBF0 + j * 4) = a;
        color = 0x0098DBE0;
    }
    // the light state in the frame's scratch memory
    const uint32_t s = (title_global<uint32_t>(0x009025A8) + 7) & ~7u;
    at<uint32_t>(state, 0) = s;
    const uint32_t slots = title_global<uint32_t>(0x00902904);
    at<uint32_t>(s, 0) = 0;
    at<uint32_t>(s, 4) = 0;
    const uint32_t mask = at<uint32_t>(s, 0);
    title_global<uint32_t>(0x009025A8) = s + slots * 4 + 8;
    const uint32_t slot = title_global<uint32_t>(0x00902914);
    at<uint32_t>(s, 0) = mask | (1u << (slot & 31));
    at<uint32_t>(s, 4) = at<uint32_t>(s, 4) | 0;
    at<uint32_t>(s, 8 + slot * 4) = lights;
    float m[4][4];
    for (uint32_t r = 0; r < 4; r++)
        for (uint32_t j = 0; j < 4; j++) m[r][j] = std::bit_cast<float>(mrow[r][j]);
    for (uint32_t i = 0;; i++) {
        const uint32_t info = lod_info();
        const int32_t count = info ? Wrap(at<uint32_t>(info, 0x10)) : 0;
        if (Wrap(i) >= count) return uint32_t(count);
        const uint32_t k = i < at<uint32_t>(info, 0x28) ? i : 0;
        const uint32_t mesh = at<uint32_t>(at<uint32_t>(info, 0x2C), k * 4);
        if (!mesh) continue;
        const uint32_t bone = 0x0098DC20 + i * 0x40;
        float b[4][4];
        for (uint32_t r = 0; r < 4; r++)
            for (uint32_t j = 0; j < 4; j++) b[r][j] = at<float>(bone, r * 0x10 + j * 4);
        float out[4][4];
        for (uint32_t r = 0; r < 3; r++)
            for (uint32_t j = 0; j < 4; j++) {
                const float z = m[2][j] * b[r][2];
                const float y = m[1][j] * b[r][1];
                const float x = m[0][j] * b[r][0];
                float t = x + y;
                t = t + z;
                out[r][j] = t;
            }
        for (uint32_t j = 0; j < 4; j++) {
            const float z = m[2][j] * b[3][2];
            const float y = m[1][j] * b[3][1];
            const float x = m[0][j] * b[3][0];
            float t = m[3][j] + x;
            t = t + y;
            t = t + z;
            out[3][j] = t;
        }
        for (uint32_t r = 0; r < 4; r++)
            for (uint32_t j = 0; j < 4; j++) at<float>(matrix, r * 0x10 + j * 4) = out[r][j];
        Call(0x00068850, {mesh, matrix, color, state});
    }
}

// R_LoadFloat / R_LoadInt (unused): the next four bytes of the world file being read (0x95e6f0 its data, 0x95e7e4
// the read offset, moved past them), as a float or a little-endian int
uint32_t R_LoadWord() {
    const uint32_t off = title_global<uint32_t>(0x0095E7E4), p = title_global<uint32_t>(0x0095E6F0) + off;
    const uint32_t v = uint32_t(at<uint8_t>(p, 0)) | uint32_t(at<uint8_t>(p, 1)) << 8 | uint32_t(at<uint8_t>(p, 2)) << 16 |
                       uint32_t(at<uint8_t>(p, 3)) << 24;
    title_global<uint32_t>(0x0095E7E4) = off + 4;
    return v;
}

// R_PointsDiffer (unused): whether a - b (eax, ecx) is past the epsilon 0x83eb84 on enough axes, in the game's
// order: x and y past it, or z past it with x or y past it
uint32_t R_PointsDiffer(uint32_t a, uint32_t b) {
    const float e = g(0x0083EB84);
    const float dx = at<float>(a, 0) - at<float>(b, 0), dy = at<float>(a, 4) - at<float>(b, 4);
    const float dz = at<float>(a, 8) - at<float>(b, 8);
    if (dx > e) return (dy > e || dz > e) ? 1 : 0;
    return (dy > e && dz > e) ? 1 : 0;
}

// R_SetPlaneSignbits (unused): a plane's distance (+0xc) less 0x83eb88 and its three corner choices (+0x10..+0x12:
// for each axis 0, 4, 8 when its normal's word is 0 or negative as an int, else 12 more)
void R_SetPlaneSignbits(uint32_t plane) {
    const float d = at<float>(plane, 0xC) - g(0x0083EB88);
    at<float>(plane, 0xC) = d;
    for (uint32_t i = 0; i < 3; i++) at<uint8_t>(plane, 0x10 + i) = uint8_t((at<int32_t>(plane, i * 4) <= 0 ? 0 : 12) + i * 4);
}

// R_BoxBehindPlane (unused): whether a box's (ecx) corner the plane (eax) chooses is behind it (z + y, then x, in
// the game's order)
uint32_t R_BoxBehindPlane(uint32_t plane, uint32_t box) {
    float d = at<float>(box + at<uint8_t>(plane, 0x12), 0) * at<float>(plane, 8);
    const float y = at<float>(box + at<uint8_t>(plane, 0x11), 0) * at<float>(plane, 4);
    d = d + y;
    const float x = at<float>(box + at<uint8_t>(plane, 0x10), 0) * at<float>(plane, 0);
    d = d + x;
    return at<float>(plane, 0xC) > d ? 1 : 0;
}

// R_MarkCluster (unused): a cluster's bit (eax) set in the view's two marks (+0x20 of the given view: +0 and +0x10)
// unless it is negative or already in its mask at +0x20; 1 when set
uint32_t R_MarkCluster(uint32_t cluster, uint32_t view) {
    if (Wrap(cluster) < 0) return 0;
    const uint8_t bit = uint8_t(1u << (cluster & 7));
    const uint32_t vis = at<uint32_t>(view, 0x20), byte = uint32_t(Wrap(cluster) >> 3);
    if (int32_t(at<int8_t>(vis + byte, 0x20)) & bit) return 0;
    at<uint8_t>(vis + byte, 0x10) |= bit;
    at<uint8_t>(vis + byte, 0) |= bit;
    return 1;
}

// R_LinkEntityToCell (eax the entity, ecx the cell index, edi the key)
DECOMP_FUNC(00236DC0) {
    decomp::R_LinkEntityToCell(ctx.eax, ctx.ecx, ctx.edi);
    decomp::ReturnCdecl(ctx);
}

// R_LinkEntityToCells_r (entity, node, key, mins, maxs; cdecl)
DECOMP_FUNC(0023D690) {
    using decomp::Arg;
    decomp::R_LinkEntityToCells_r(Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2), Arg(ctx, 3), Arg(ctx, 4));
    decomp::ReturnCdecl(ctx);
}

// R_AddCellEntityLink (edi the cell, ecx mins, edx maxs, the entity; cdecl): eax the link
DECOMP_FUNC(0023BA90) {
    ctx.eax = decomp::R_AddCellEntityLink(ctx.edi, ctx.ecx, ctx.edx, decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// R_AddEntityToCells_r (node, entity, mins, maxs; cdecl)
DECOMP_FUNC(0023D8F0) {
    using decomp::Arg;
    decomp::R_AddEntityToCells_r(Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2), Arg(ctx, 3));
    decomp::ReturnCdecl(ctx);
}

// R_GetCellLighting (eax the point, ecx the cell out or 0): eax the light set
DECOMP_FUNC(0023E510) {
    ctx.eax = decomp::R_GetCellLighting(ctx.eax, ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// R_AddCellEntities (cell, planes, count; cdecl)
DECOMP_FUNC(00238AE0) {
    decomp::R_AddCellEntities(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Wrap(decomp::Arg(ctx, 2)));
    decomp::ReturnCdecl(ctx);
}

// R_AddCellSurfaces (esi the cell; planes, count; cdecl)
DECOMP_FUNC(0023FEE0) {
    decomp::R_AddCellSurfaces(ctx.esi, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// R_AddEntitiesToCells (planes, count; cdecl): its locals in the game's own frame, below the return address
DECOMP_FUNC(0023FFB0) {
    const uint32_t ret = ctx.esp;
    const uint32_t frame = ((ret - 4) & ~15u) - 0xF0;
    const uint32_t planes = decomp::Arg(ctx, 0), count = decomp::Arg(ctx, 1);
    decomp::at<uint32_t>(ret - 4, 0) = ctx.ebp;  // the registers it saves, where the game saves them
    decomp::at<uint32_t>(frame, 8) = ctx.ebx, decomp::at<uint32_t>(frame, 4) = ctx.esi, decomp::at<uint32_t>(frame, 0) = ctx.edi;
    ctx.esp = frame;
    decomp::R_AddEntitiesToCells(frame, planes, decomp::Wrap(count));
    ctx.esp = ret;
    decomp::ReturnCdecl(ctx);
}

// R_SetupEntityLighting (eax the cache, edi the origin; cdecl): eax as the last call left it
DECOMP_FUNC(00243770) {
    ctx.eax = decomp::R_SetupEntityLighting(ctx.eax, ctx.edi);
    decomp::ReturnCdecl(ctx);
}

// R_SampleLightGrid (eax the cell; grid, point, out; stdcall): eax as the game leaves it
DECOMP_FUNC(00242E90) {
    using decomp::Arg;
    ctx.eax = decomp::R_SampleLightGrid(ctx.eax, Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2), ctx.esp + 0xC);
    ctx.esp += 4 + 0xC;
}

// R_SampleLightGridStatic (eax the cell; grid, point, directions, colors; stdcall): eax as the game leaves it
DECOMP_FUNC(00242730) {
    using decomp::Arg;
    ctx.eax = decomp::R_SampleLightGridStatic(ctx.eax, Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2), Arg(ctx, 3));
    ctx.esp += 4 + 0x10;
}

// R_ModelBoxBounds (ecx the axis; model, mins, maxs, bones; cdecl): eax 1, or 0 when no meshes
DECOMP_FUNC(00240F70) {
    using decomp::Arg;
    ctx.eax = decomp::R_ModelBoxBounds(ctx.ecx, Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2), Arg(ctx, 3));
    decomp::ReturnCdecl(ctx);
}

// R_ModelBoneMatrices (model, matrices; cdecl): eax the bone count (0 when none)
DECOMP_FUNC(00241FF0) {
    using decomp::Arg;
    ctx.eax = decomp::R_ModelBoneMatrices(Arg(ctx, 0), Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// R_AddStaticModel (eax the static model): eax the bone count, or as above for one with too many bones
DECOMP_FUNC(002438B0) {
    ctx.eax = decomp::R_AddStaticModel(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// R_LoadFloat: xmm0 the float, eax the new offset, cl and dl the last two bytes
DECOMP_FUNC(00235D40) {
    const uint32_t v = decomp::R_LoadWord();
    ctx.xmm[0].u[0] = v, ctx.xmm[0].u[1] = 0, ctx.xmm[0].u[2] = 0, ctx.xmm[0].u[3] = 0;
    ctx.eax = decomp::title_global<uint32_t>(0x0095E7E4);
    ctx.ecx = (decomp::title_global<uint32_t>(0x0095E6F0) & ~0xFFu) | (v >> 24);
    ctx.edx = (ctx.edx & ~0xFFu) | ((v >> 16) & 0xFF);
    decomp::ReturnCdecl(ctx);
}

// R_LoadInt: eax the int, ecx the new offset, edx the first byte
DECOMP_FUNC(00235D80) {
    ctx.eax = decomp::R_LoadWord();
    ctx.ecx = decomp::title_global<uint32_t>(0x0095E7E4);
    ctx.edx = ctx.eax & 0xFF;
    decomp::ReturnCdecl(ctx);
}

// R_PointsDiffer (eax a, ecx b): eax the answer, xmm0 the epsilon
DECOMP_FUNC(00235DE0) {
    ctx.eax = decomp::R_PointsDiffer(ctx.eax, ctx.ecx);
    ctx.xmm[0].f[0] = decomp::g(0x0083EB84), ctx.xmm[0].u[1] = 0, ctx.xmm[0].u[2] = 0, ctx.xmm[0].u[3] = 0;
    decomp::ReturnCdecl(ctx);
}

// R_SetPlaneSignbits (eax the plane): xmm0 the new distance
DECOMP_FUNC(00235EC0) {
    decomp::R_SetPlaneSignbits(ctx.eax);
    ctx.xmm[0].u[0] = decomp::at<uint32_t>(ctx.eax, 0xC), ctx.xmm[0].u[1] = 0, ctx.xmm[0].u[2] = 0, ctx.xmm[0].u[3] = 0;
    ctx.ecx = (decomp::at<uint32_t>(ctx.eax, 8) & ~0xFFu) | decomp::at<uint8_t>(ctx.eax, 0x12);
    ctx.edx = (decomp::at<uint32_t>(ctx.eax, 4) & ~0xFFu) | decomp::at<uint8_t>(ctx.eax, 0x11);
    decomp::ReturnCdecl(ctx);
}

// R_BoxBehindPlane (eax the plane, ecx the box): eax the answer
DECOMP_FUNC(00235F10) {
    ctx.eax = decomp::R_BoxBehindPlane(ctx.eax, ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// R_MarkCluster (eax the cluster; view; cdecl): eax 1 when marked
DECOMP_FUNC(00236410) {
    const uint32_t cluster = ctx.eax;
    ctx.eax = decomp::R_MarkCluster(cluster, decomp::Arg(ctx, 0));
    ctx.edx = 1u << (cluster & 7);
    ctx.ecx = decomp::Wrap(cluster) < 0 ? (cluster & 7) : decomp::at<uint32_t>(decomp::Arg(ctx, 0), 0x20);
    decomp::ReturnCdecl(ctx);
}

// R_EmptyUnused_2349D0 (002349D0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_2349D0(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_2349E0 (002349E0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_2349E0(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_2349F0 (002349F0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_2349F0(X86Context& c) {
    return Ret(c);
}

DECOMP_FUNC(002349D0) { decomp::R_EmptyUnused_2349D0(ctx); }

DECOMP_FUNC(002349E0) { decomp::R_EmptyUnused_2349E0(ctx); }

DECOMP_FUNC(002349F0) { decomp::R_EmptyUnused_2349F0(ctx); }
