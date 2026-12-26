// Reference only, not compiled: the readable versions of functions of src/decomp/qcommon/qcommon_fs.cpp. What runs is the exact version,
// written to the original's registers, under the same address (DECOMP_FUNC) in src/decomp.

// FS_ShutdownPackBuffers (0028BC10): File_ShutdownDevices, then the file system memory pointer (0x0095f63c)
// cleared.
void FS_ShutdownPackBuffers(X86Context& c) {
    CallAt(c, 0x000C9910, 0x0028BC15);
    W32(0x95F63Cu, 0x0u);
    return Ret(c);
}

DECOMP_FUNC(0028BC10) { decomp::FS_ShutdownPackBuffers(ctx); }

// CM_WorldTrees_Construct: the world trees record (0x0095f4fc; vtable 0x00832788, first its base's 0x00838220)
// registered in the list of up to 20 (0x009719f8 count, 0x009719fc the list), its debug draw 0x0001d0d0 on the list of
// up to 32 (0x00988780 count, 0x00988784 the list), the rest (+4 .. +0x19c) zeroed and the command 0x00833520 added
// (Cmd_AddCommand 0x002ba5c0, handler 0x002afb90)
uint32_t CM_WorldTrees_Construct(uint32_t trees) {
    at<uint32_t>(trees, 0) = 0x00838220;
    const int32_t count = title_global<int32_t>(0x009719F8);
    if (count < 20) {
        title_global<uint32_t>(0x009719FC + uint32_t(count) * 4) = trees;
        title_global<int32_t>(0x009719F8) += 1;  // read again: a negative count's slot can be the count itself
    }
    at<uint32_t>(trees, 0) = 0x00832788;
    const int32_t draws = title_global<int32_t>(0x00988780);
    if (draws < 32) {
        title_global<uint32_t>(0x00988784 + uint32_t(draws) * 4) = 0x0001D0D0;
        title_global<int32_t>(0x00988780) += 1;
    }
    at<uint32_t>(trees, 0x0C) = 0;
    for (uint32_t i = 0; i < 0x63; i++) at<uint32_t>(trees, 0x10 + i * 4) = 0;
    at<uint32_t>(trees, 4) = 0;
    at<uint32_t>(trees, 8) = 0;
    Call(0x002BA5C0, {0x00833520, 0x002AFB90});
    return trees;
}

// StaticInit_Mat44: the identity matrix at 0x00909880 (its four rows built on the frame as 0 and 0x0083eb20, then
// copied by the matrix constructor 0x260d0); eax the matrix, ecx and edx the last row's last two words, xmm0 0 and
// xmm1 the one
void StaticInit_Mat44() {
    X86Context& ctx = *t_ctx;
    const uint32_t one = title_global<uint32_t>(0x0083EB20);
    for (int i = 0; i < 4; i++) ctx.xmm[0].u[i] = 0;
    ctx.xmm[1].u[0] = one;
    ctx.xmm[1].u[1] = ctx.xmm[1].u[2] = ctx.xmm[1].u[3] = 0;
    for (uint32_t r = 0; r < 4; r++)
        for (uint32_t k = 0; k < 4; k++) title_global<uint32_t>(0x00909880 + r * 16 + k * 4) = r == k ? one : 0;
    ctx.eax = 0x00909880, ctx.ecx = one, ctx.edx = 0;
}

// the record in esi; it is returned in eax
DECOMP_FUNC(002D8A10) {
    ctx.eax = decomp::CM_WorldTrees_Construct(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00378C10) {
    decomp::StaticInit_Mat44();
    decomp::ReturnCdecl(ctx);
}

// StaticInit_Vtable_8bb768: an object's vtable (0x007c4d90) set at 0x008bb768
DECOMP_FUNC(00379DF0) {
    decomp::title_global<uint32_t>(0x008BB768) = 0x007C4D90;
    decomp::ReturnCdecl(ctx);
}

// the box in edi, the axis in esi
DECOMP_FUNC(0023C400) {
    ctx.eax = decomp::Bounds_AddPoints8(ctx.edi, ctx.esi, decomp::Arg(ctx, 0), ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// Msg_Clear (002AA800): (EAX message): its cursor (+0xC) and size (+0x0) cleared (in: EAX)
void Msg_Clear(X86Context& c) {
    W32(c.eax + 0xCu, 0x0u);
    W32(c.eax, 0x0u);
    return Ret(c);
}

DECOMP_FUNC(002AA800) { decomp::Msg_Clear(ctx); }

// the profile's mission totals (Profile_SumMissionStats): 17 counters of each mission record (0x48 bytes from list)
// summed over the missions played ([0x8dce44], all 14 when [0x8dce54] is set), an 18th 0, into out. The game counts
// the missions down in its own first argument's slot, which ends 0 when there were any. eax out
uint32_t Profile_SumMissionStats(uint32_t list, uint32_t out, uint32_t count_slot) {
    uint32_t sums[18] = {};
    const int32_t played = title_global<int32_t>(0x008DCE44);
    if (played >= 1) {
        const int32_t n = title_global<uint8_t>(0x008DCE54) != 0 ? 14 : played;
        if (n > 0) {
            for (int32_t m = 0; m < n; m++) {
                for (uint32_t k = 0; k < 17; k++) sums[k] += at<uint32_t>(list + uint32_t(m) * 0x48, k * 4);
            }
            kernel::W32(count_slot, 0);
        }
    }
    for (uint32_t k = 0; k < 18; k++) at<uint32_t>(out, k * 4) = sums[k];
    return out;
}

// the mission totals: stdcall (the list, out), ret 8
DECOMP_FUNC(00312E30) {
    ctx.eax = decomp::Profile_SumMissionStats(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), ctx.esp + 4);
    ctx.esp += 4 + 8;
}

DECOMP_FUNC(002C5BB0) {
    decomp::Loc_InitCvars();
    decomp::ReturnCdecl(ctx);
}

// SpgManager_Construct: the spg manager registered, its vtable, its 0x20 slots of 0xc bytes emptied (id -1, data 0),
// and its unload function set. ecx past the last slot, edx 0
void SpgManager_Construct(uint32_t manager) {
    X86Context& ctx = *t_ctx;
    ResourceManager_Register(manager);
    at<uint32_t>(manager, 0) = kSpgManagerVtable;
    for (uint32_t i = 0; i < 0x20; i++) {
        at<uint32_t>(manager, 4 + i * 0x0C) = 0xFFFFFFFFu;
        at<uint32_t>(manager, 4 + i * 0x0C + 8) = 0;
    }
    title_global<uint32_t>(kSpgUnloadHook) = kSpgUnload;
    ctx.ecx = manager + 4 + 0x20 * 0x0C;
    ctx.edx = 0;
}

// SpgManager_Unload: the slot holding the id emptied (id -1, data 0). eax and edx that slot, or eax 0x20 and edx
// past the last slot when no slot holds it
void SpgManager_Unload(uint32_t manager, uint32_t id) {
    X86Context& ctx = *t_ctx;
    for (uint32_t i = 0; i < 0x20; i++) {
        const uint32_t slot = manager + 4 + i * 0x0C;
        if (at<uint32_t>(slot, 0) == id) {
            at<uint32_t>(slot, 0) = 0xFFFFFFFFu;
            at<uint32_t>(slot, 8) = 0;
            ctx.eax = slot, ctx.edx = slot;
            return;
        }
    }
    ctx.eax = 0x20, ctx.edx = manager + 4 + 0x20 * 0x0C;
}

// SpgManager_Construct: the manager in eax
DECOMP_FUNC(002B6FC0) {
    decomp::SpgManager_Construct(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// SpgManager_Unload: the manager in ecx, the id on the stack (removed by the function)
DECOMP_FUNC(002AE040) {
    decomp::SpgManager_Unload(ctx.ecx, Arg(ctx, 0));
    ctx.esp += 8;
}

// ProfileSave_Dtor: the save in ecx
DECOMP_FUNC(003124F0) {
    decomp::ProfileSave_Dtor(ctx.esp, ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the socket in eax; the address (five words), the format and its arguments on the stack
DECOMP_FUNC(002BA530) {
    decomp::NET_OutOfBandPrint(ctx.eax, decomp::Arg(ctx, 5), ctx.esp + 0x1C, ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// SetPlaneSignbits (002940C0): the sign bits of the plane normal at ecx into byte +0x11 (in: ECX)
void SetPlaneSignbits(X86Context& c) {
    c.xmm[0] = X86Xmm{};
    SetLow8(c.eax, 0u);
    if (c.xmm[0].f[0] > F(c.ecx)) {
        SetLow8(c.eax, 0x1u);
    }
    if (c.xmm[0].f[0] > F(c.ecx + 0x4u)) {
        SetLow8(c.eax, (c.eax & 0xFF) | 0x2u);
    }
    if (c.xmm[0].f[0] > F(c.ecx + 0x8u)) {
        SetLow8(c.eax, (c.eax & 0xFF) | 0x4u);
    }
    W8(c.ecx + 0x11u, uint8_t((c.eax & 0xFF)));
    return Ret(c);
}

// ProjectPointOnPlane (002940E0): the point at ecx projected onto the plane with the normal at eax, into edx (in:
// EAX, ECX, EDX)
void ProjectPointOnPlane(X86Context& c) {
    LoadSS(c, 2, R32(c.eax + 0x4u));
    LoadSS(c, 1, R32(c.eax + 0x8u));
    LoadSS(c, 0, R32(c.eax));
    LoadSS(c, 4, R32(c.ecx));
    c.xmm[3] = c.xmm[2];
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[0].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];
    c.xmm[2] = c.xmm[1];
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];
    LoadSS(c, 1, R32(0x83EB20u));
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];
    LoadSS(c, 2, R32(c.ecx + 0x4u));
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(c.eax + 0x4u);
    c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[0].f[0];
    LoadSS(c, 0, R32(c.ecx + 0x8u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.eax + 0x8u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];
    LoadSS(c, 2, R32(c.ecx));
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(c.eax);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];
    LoadSS(c, 2, R32(c.eax));
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[0].f[0];
    c.xmm[3] = c.xmm[1];
    c.xmm[3].f[0] = c.xmm[3].f[0] * F(c.eax + 0x4u);
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x8u);
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[2].f[0];
    W32(c.edx, c.xmm[4].u[0]);
    LoadSS(c, 2, R32(c.ecx + 0x4u));
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[0].f[0];
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[3].f[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    W32(c.edx + 0x4u, c.xmm[2].u[0]);
    LoadSS(c, 0, R32(c.ecx + 0x8u));
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];
    W32(c.edx + 0x8u, c.xmm[0].u[0]);
    return Ret(c);
}

// InvTransformPoint (002943D0): the point at edx less the origin +0x24 through the transposed axis at eax, into ecx
// (in: EDX, EAX, ECX)
void InvTransformPoint(X86Context& c) {
    LoadSS(c, 1, R32(c.edx + 0x4u));
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.eax + 0x28u);
    LoadSS(c, 2, R32(c.edx + 0x8u));
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.eax + 0x2Cu);
    LoadSS(c, 3, R32(c.eax + 0x8u));
    LoadSS(c, 4, R32(c.eax + 0x4u));
    LoadSS(c, 0, R32(c.edx));
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.eax + 0x24u);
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

// Vec2DistanceSquared (00295970): the 2D squared distance of eax and ecx in xmm0 (in: EAX, ECX)
void Vec2DistanceSquared(X86Context& c) {
    LoadSS(c, 2, R32(c.eax + 0x4u));
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.ecx + 0x4u);
    LoadSS(c, 1, R32(c.eax));
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.ecx);
    c.xmm[0] = c.xmm[2];
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[2].f[0];
    c.xmm[2] = c.xmm[1];
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];
    return Ret(c);
}

// DistanceSquared (002959A0): the squared distance of eax and ecx in xmm0 (in: EAX, ECX)
void DistanceSquared(X86Context& c) {
    LoadSS(c, 3, R32(c.eax + 0x8u));
    c.xmm[3].f[0] = c.xmm[3].f[0] - F(c.ecx + 0x8u);
    LoadSS(c, 2, R32(c.eax + 0x4u));
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.ecx + 0x4u);
    LoadSS(c, 1, R32(c.eax));
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.ecx);
    c.xmm[0] = c.xmm[3];
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[3].f[0];
    c.xmm[3] = c.xmm[2];
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];
    c.xmm[2] = c.xmm[1];
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];
    return Ret(c);
}

DECOMP_FUNC(002940C0) { decomp::SetPlaneSignbits(ctx); }

DECOMP_FUNC(002940E0) { decomp::ProjectPointOnPlane(ctx); }

DECOMP_FUNC(002943D0) { decomp::InvTransformPoint(ctx); }

DECOMP_FUNC(00295970) { decomp::Vec2DistanceSquared(ctx); }

DECOMP_FUNC(002959A0) { decomp::DistanceSquared(ctx); }

// FS_IsCfgMenuOrDatFile: whether a file extension (past a leading dot) is "cfg" (by the C library's compare at
// 0x001f1443), "menu" or "dat" (Q_stricmpn, without case). ecx and edx as the last call leaves them
uint32_t FS_IsCfgMenuOrDatFile(uint32_t name) {
    if (at<uint8_t>(name, 0) == 0x2E) name++;
    if (CallScratch(0x001F1443, {}, {name, 0x00837FC0}) == 0) return 1;
    if (name == 0) return 0;
    if (CallScratch(0x000441C0, {}, {name, 0x00837FB8, 99999}) == 0) return 1;
    return CallScratch(0x000441C0, {}, {name, 0x00837FB4, 99999}) == 0 ? 1 : 0;
}

// vtos: a vector printed as three whole numbers (truncated) into the next of eight static buffers of 0x20 bytes
// (0x0098ba68, the next one's index at 0x0098bb68) and returned; ecx and edx as Com_sprintf leaves them
uint32_t vtos(uint32_t v) {
    const uint32_t index = title_global<uint32_t>(0x0098BB68);
    const int32_t y = sse_cvtt(at<float>(v, 4));
    const uint32_t buffer = 0x0098BA68 + index * 0x20;
    title_global<uint32_t>(0x0098BB68) = (index + 1) & 7;
    const int32_t z = sse_cvtt(at<float>(v, 8));
    const int32_t x = sse_cvtt(at<float>(v, 0));
    X86Context& c = *t_ctx;
    c.esp -= 8;  // the game's frame (esi and edi saved)
    CallScratch(0x002A9460, {{&X86Context::eax, uint32_t(x)}, {&X86Context::ecx, uint32_t(z)}, {&X86Context::edx, uint32_t(y)},
                             {&X86Context::edi, buffer}, {&X86Context::esi, 0x20}},
                {0x00832864, uint32_t(x), uint32_t(y), uint32_t(z)});  // "(%i %i %i)"
    c.esp += 8;
    return buffer;
}

// the length of a vector for the normalizers: the sum of the squares (x*x + y*y, then + z*z), its square root
float NormLength(uint32_t v, int n) {
    const float x = at<float>(v, 0), y = at<float>(v, 4);
    float sum = x * x;
    const float yy = y * y;
    sum = sum + yy;
    if (n == 3) {
        const float z = at<float>(v, 8);
        const float zz = z * z;
        sum = sum + zz;
    }
    return CrtSqrt(sum);
}

// VectorNormalize: v (esi) scaled to length 1 (1 / length, 0x0083eb20) unless its length is 0 (0x0083eafc); the
// length in xmm0, eax as the game leaves it (ah from its compare)
void VectorNormalize(uint32_t v) {
    const float len = NormLength(v, 3);
    SetXmm0(len);
    LahfCompare(len, g(0x0083EAFC));
    t_ctx->ecx = Bits(len);  // popped from the slot the length was stored in
    if (len == g(0x0083EAFC)) return;
    const float inv = g(0x0083EB20) / len;
    at<float>(v, 0) = at<float>(v, 0) * inv;
    const float y = inv * at<float>(v, 4);
    const float z = inv * at<float>(v, 8);
    at<float>(v, 4) = y;
    at<float>(v, 8) = z;
}

// VectorNormalize2: v (esi) scaled to length 1 into out (edi), out 0 when its length is 0; the length in xmm0
void VectorNormalize2(uint32_t v, uint32_t out) {
    const float len = NormLength(v, 3);
    SetXmm0(len);
    LahfCompare(len, g(0x0083EAFC));
    t_ctx->ecx = Bits(len);  // popped from the slot the length was stored in
    if (len == g(0x0083EAFC)) {
        at<float>(out, 8) = 0.0f;
        at<float>(out, 4) = 0.0f;
        at<float>(out, 0) = 0.0f;
        return;
    }
    const float inv = g(0x0083EB20) / len;
    at<float>(out, 0) = at<float>(v, 0) * inv;
    at<float>(out, 4) = inv * at<float>(v, 4);
    at<float>(out, 8) = inv * at<float>(v, 8);
}

// Vec2Normalize: a 2D vector (esi) scaled to length 1 unless its length is 0; the length in xmm0
void Vec2Normalize(uint32_t v) {
    const float len = NormLength(v, 2);
    SetXmm0(len);
    LahfCompare(len, g(0x0083EAFC));
    t_ctx->ecx = Bits(len);  // popped from the slot the length was stored in
    if (len == g(0x0083EAFC)) return;
    const float inv = g(0x0083EB20) / len;
    const float x = at<float>(v, 0) * inv;
    const float y = inv * at<float>(v, 4);
    at<float>(v, 0) = x;
    at<float>(v, 4) = y;
}

// Com_Filter: whether name matches the filter: "*" a run of anything up to the next literal part (found with
// Com_FilterFind 0x00293d20), "?" any one character, "[...]" one of a set of characters and ranges ("[[" a literal
// "["), others themselves; without casesensitive the characters are compared by the C library's toupper
// (0x001efd6d). The literal part after "*" is copied to a frame buffer as the game does
uint32_t Com_Filter(uint32_t filter, uint32_t name, uint32_t casesensitive) {
    auto upper = [](uint8_t ch) { return Wrap(CallScratch(0x001EFD6D, {}, {uint32_t(int32_t(int8_t(ch)))})); };
    auto same = [&](uint8_t a, uint8_t b) { return casesensitive ? a == b : upper(a) == upper(b); };
    while (at<uint8_t>(filter, 0) != 0) {
        const uint8_t f = at<uint8_t>(filter, 0);
        if (f == '*') {
            filter++;
            GuestArray<uint32_t, 0x40> buf({});
            uint32_t n = 0;
            for (uint8_t ch = at<uint8_t>(filter, 0); ch != 0 && ch != '*' && ch != '?'; ch = at<uint8_t>(++filter, 0))
                at<uint8_t>(buf.addr(), n++) = ch;
            at<uint8_t>(buf.addr(), n) = 0;
            if (n == 0) continue;
            const uint32_t found = CallScratch(0x00293D20, {}, {name, buf.addr(), casesensitive});
            if (found == 0) return 0;
            name = found + n;
            continue;
        }
        if (f == '?') {
            filter++, name++;
            continue;
        }
        if (f == '[') {
            filter++;
            if (at<uint8_t>(filter, 0) == '[') continue;
            bool found = false;
            while (!found) {
                const uint8_t ch = at<uint8_t>(filter, 0);
                if (ch == 0) return 0;
                if (ch == ']' && at<uint8_t>(filter, 1) != ']') return 0;
                const uint8_t hi = at<uint8_t>(filter, 2);
                if (at<uint8_t>(filter, 1) == '-' && hi != 0 && (hi != ']' || at<uint8_t>(filter, 3) == ']')) {
                    const uint8_t c = at<uint8_t>(name, 0);
                    if (casesensitive) {
                        found = int8_t(c) >= int8_t(ch) && int8_t(c) <= int8_t(hi);
                    } else {
                        const int32_t lo_u = upper(ch), c_u = upper(c);
                        if (c_u >= lo_u) {
                            const int32_t hi_u = upper(hi), c_u2 = upper(c);
                            found = c_u2 <= hi_u;
                        }
                    }
                    filter += 3;
                } else {
                    found = same(ch, at<uint8_t>(name, 0));
                    filter++;
                }
            }
            for (uint8_t ch = at<uint8_t>(filter, 0); ch != 0; ch = at<uint8_t>(++filter, 0))
                if (ch == ']' && at<uint8_t>(filter, 1) != ']') break;
            filter++, name++;
            continue;
        }
        if (!same(f, at<uint8_t>(name, 0))) return 0;
        filter++, name++;
    }
    return 1;
}

// the path in eax
DECOMP_FUNC(002A8AE0) {
    ctx.eax = decomp::Com_DirName(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// out in eax, in in ecx
DECOMP_FUNC(00294190) {
    decomp::AxisCopy(ctx.ecx, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// out in eax, in in ecx
DECOMP_FUNC(00295020) {
    decomp::MatrixTranspose(ctx.ecx, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the name in eax
DECOMP_FUNC(0029AB20) {
    ctx.eax = decomp::FS_IsCfgMenuOrDatFile(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the vector in eax
DECOMP_FUNC(002B78B0) {
    ctx.eax = decomp::vtos(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the angles in eax, the axis on the stack (AnglesToAxisLeft2, the same code twice)
DECOMP_FUNC(002A45B0) {
    decomp::AnglesToAxisLeft(ctx.eax, decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the angles in eax, the axis on the stack
DECOMP_FUNC(002A4610) {
    decomp::AnglesToAxisLeft(ctx.eax, decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the angle in xmm0
DECOMP_FUNC(00297470) {
    decomp::AngleNormalize180Quantized();
    decomp::ReturnCdecl(ctx);
}

// the range in xmm0 and xmm1
DECOMP_FUNC(00293E10) {
    decomp::Rand_StepSeed();
    decomp::ReturnCdecl(ctx);
}

// the vector in esi
DECOMP_FUNC(00297770) {
    decomp::VectorNormalize(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the vector in esi, out in edi
DECOMP_FUNC(002975C0) {
    decomp::VectorNormalize2(ctx.esi, ctx.edi);
    decomp::ReturnCdecl(ctx);
}

// the vector in esi
DECOMP_FUNC(00297700) {
    decomp::Vec2Normalize(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the byte in eax, out in ecx
DECOMP_FUNC(00295B40) {
    decomp::ByteToDir(int32_t(ctx.eax), ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// Com_Filter: the filter in eax, the name and casesensitive on the stack
DECOMP_FUNC(00297280) {
    ctx.eax = decomp::Com_Filter(ctx.eax, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// DynArray_Alloc24_FillUndefined(count, unused): stdcall
DECOMP_FUNC(0017AB70) {
    ctx.eax = decomp::Alloc24Fill(decomp::Arg(ctx, 0));
    ctx.esp += 12;
}

// DynArray_AllocBool_FillUndefined(count): stdcall
DECOMP_FUNC(0017AC40) {
    ctx.eax = decomp::AllocBoolFill(decomp::Arg(ctx, 0));
    ctx.esp += 8;
}

// DynArray_Assign4: the array in ecx, the other on the stack (removed by the function)
DECOMP_FUNC(0017BA30) {
    ctx.eax = decomp::Assign(ctx.ecx, decomp::Arg(ctx, 0), false);
    ctx.esp += 8;
}

// DynArray_AssignBytes: the same for bytes
DECOMP_FUNC(0017BB40) {
    ctx.eax = decomp::Assign(ctx.ecx, decomp::Arg(ctx, 0), true);
    ctx.esp += 8;
}

// std_list_BuyNode16(next, prev, value): stdcall
DECOMP_FUNC(0017BC40) {
    ctx.eax = decomp::BuyNode16(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    ctx.esp += 16;
}

// DynArray_Resize4: the array in ecx, the count and the capacity on the stack (removed by the function)
DECOMP_FUNC(0017BCA0) {
    ctx.eax = decomp::Resize4(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), ctx.esp);
    ctx.esp += 12;
}

// a server command (a print) sent to an entity's client: va(format, arg), then SV_GameSendServerCommand
void SendPrint(uint32_t client, uint32_t format, uint32_t arg, bool has_arg) {
    const uint32_t text = has_arg ? CallScratch(kVa, {}, {format, arg}) : CallScratch(kVa, {}, {format});
    CallScratch(kSendServerCommand, {{&X86Context::eax, text}}, {client});
}

// Com_SafeMode: whether a console line's command is "safe" or "cvar_restart" (that line then emptied, 1 returned),
// else the default. ecx and edx as the game leaves them
uint32_t Com_SafeMode() {
    X86Context& ctx = *t_ctx;
    for (uint32_t i = 0; int32_t(i) < int32_t(title_global<uint32_t>(kNumConsoleLines)); i++) {
        CallScratch(kTokenize, {{&X86Context::eax, title_global<uint32_t>(kConsoleLines + i * 4)}}, {0});
        uint32_t cmd = Argc() == 0 ? kEmpty : Argv(0);
        if (cmd != 0) {
            if (CallScratch(kStricmpn, {}, {cmd, kSafe, 0x1869F}) == 0) goto found;
            cmd = Argv(0);
        }
        ctx.ecx = Argc();
        if (ctx.ecx == 0) cmd = kEmpty;
        if (cmd != 0 && CallScratch(kStricmpn, {}, {cmd, kCvarRestart, 0x1869F}) == 0) goto found;
        continue;
    found:
        at<uint8_t>(title_global<uint32_t>(kConsoleLines + i * 4), 0) = 0;
        return 1;
    }
    return title_global<uint32_t>(kSafeModeDefault);
}

// Com_ParseOnLine: the parser's next token on this line: a token put back is given again (its position restored
// when it was saved), else COM_ParseExt without line breaks
uint32_t Com_ParseOnLine(uint32_t data_p) {
    X86Context& ctx = *t_ctx;
    const uint32_t pi = title_global<uint32_t>(kParseInfo);
    ctx.edx = at<uint32_t>(pi, 0x84);
    if (ctx.edx != 0) {
        ctx.edx = at<uint32_t>(pi, 0x88);
        at<uint32_t>(pi, 0x84) = 0;
        if (ctx.edx == 0) return pi;
        ctx.edx = at<uint32_t>(pi, 0x98);
        at<uint32_t>(data_p, 0) = ctx.edx;
        ctx.edx = at<uint32_t>(pi, 0x94);
        at<uint32_t>(pi, 0x80) = ctx.edx;
    }
    return CallScratch(kComParseExt, {}, {data_p, 0});
}

// Cmd_SetSpawnPt_f: "setspawnpt n": the argument copied (0x7f characters at most) into the game's frame and read as
// a number, which nothing keeps
void Cmd_SetSpawnPt_f(uint32_t entry) {
    if (Argc() != 2) {
        t_ctx->eax = Argc();
        return;
    }
    const uint32_t buf = entry - 0x80;
    GameEsp esp(buf);
    CallScratch(kStrncpy, {}, {buf, Argv(1), 0x7F});
    t_ctx->esp = buf - 0x0C;
    at<uint8_t>(buf, 0x7F) = 0;
    CallScratch(kAtoi, {}, {buf});
}

// Cmd_Where_f: the player's origin sent to its client and kept as text (in single player only)
void Cmd_Where_f(uint32_t ent) {
    X86Context& ctx = *t_ctx;
    ctx.eax = title_global<uint32_t>(0x0093FCD8);
    ctx.ecx = at<uint32_t>(ctx.eax, 0x20);
    if (ctx.ecx != 0) return;
    ctx.eax = at<uint32_t>(ent, 0x23C);
    if (ctx.eax == 0) return;
    const uint32_t client = at<uint32_t>(ent, 0x224);
    const uint32_t text = CallScratch(kVtos, {{&X86Context::eax, ctx.eax}}, {});
    SendPrint(client, 0x0083BCBC, text, true);
    uint32_t src = CallScratch(kVtos, {{&X86Context::eax, at<uint32_t>(ent, 0x23C)}}, {});
    uint32_t dst = 0x00947F18;
    for (;;) {
        const uint8_t c = at<uint8_t>(src, 0);
        ctx.ecx = Lo8(ctx.ecx, c);
        src++;
        at<uint8_t>(dst, 0) = c;
        dst++;
        if (c == 0) break;
    }
    ctx.eax = src, ctx.edx = dst;
}

// the cheat commands' common check: cheats allowed and the player alive, else a message why not
bool CheatAllowed(uint32_t ent) {
    if (title_global<uint32_t>(kCheats) == 0) {
        SendPrint(at<uint32_t>(ent, 0x224), 0x0083BD78, 0, false);
        return false;
    }
    if (int32_t(at<uint32_t>(ent, 0x350)) <= 0) {
        SendPrint(at<uint32_t>(ent, 0x224), 0x0083BD58, 0, false);
        return false;
    }
    return true;
}

// Cmd_UFO_f: the client's ufo flag toggled, with its message
void Cmd_UFO_f(uint32_t ent) {
    if (!CheatAllowed(ent)) return;
    const uint32_t client = at<uint32_t>(ent, 0x23C);
    const uint32_t on = at<uint32_t>(client, 0x588);
    at<uint32_t>(client, 0x588) = on == 0;
    SendPrint(at<uint32_t>(ent, 0x224), 0x00831D5C, on ? 0x0083BCD4 : 0x0083BCC8, true);
}

// Cmd_Noclip_f: the client's noclip flag toggled, the global noclip byte set to match, with its message
void Cmd_Noclip_f(uint32_t ent) {
    if (!CheatAllowed(ent)) return;
    const uint32_t client = at<uint32_t>(ent, 0x23C);
    const uint32_t on = at<uint32_t>(client, 0x584);
    title_global<uint8_t>(0x0095F679) = on ? 0 : 1;
    at<uint32_t>(client, 0x584) = on == 0;
    SendPrint(at<uint32_t>(ent, 0x224), 0x00831D5C, on ? 0x00831D78 : 0x00831D68, true);
}

// Cmd_Notarget_f: the entity's notarget flag (2) toggled, the global notarget byte set to match, with its message
void Cmd_Notarget_f(uint32_t ent) {
    if (!CheatAllowed(ent)) return;
    const uint32_t flags = at<uint32_t>(ent, 0x2A4) ^ 2;
    at<uint32_t>(ent, 0x2A4) = flags;
    title_global<uint8_t>(0x0095F67A) = (flags & 2) ? 1 : 0;
    SendPrint(at<uint32_t>(ent, 0x224), 0x00831D5C, (flags & 2) ? 0x0083BCE0 : 0x0083BCF0, true);
}

// Cmd_God_f: the entity's god flag (1) toggled, the global god byte set to match, with its message
void Cmd_God_f(uint32_t ent) {
    if (!CheatAllowed(ent)) return;
    const uint32_t flags = at<uint32_t>(ent, 0x2A4) ^ 1;
    at<uint32_t>(ent, 0x2A4) = flags;
    title_global<uint8_t>(0x0095F678) = (flags & 1) ? 1 : 0;
    SendPrint(at<uint32_t>(ent, 0x224), 0x00831D5C, (flags & 1) ? 0x0083BD04 : 0x0083BD14, true);
}

// Netchan_Init: the two network cvars made (flags 0x100) and the channel state (0x49e words) cleared. eax and ecx
// 0 as the clear leaves them
void Netchan_Init() {
    X86Context& ctx = *t_ctx;
    title_global<uint32_t>(0x00927C30) = CallScratch(kCvarGet, {}, {0x00833C5C, 0x0082E098, 0x100});
    title_global<uint32_t>(0x00935118) = CallScratch(kCvarGet, {}, {0x00833C50, 0x0082E098, 0x100});
    for (uint32_t i = 0; i < 0x49E; i++) title_global<uint32_t>(0x00928590 + i * 4) = 0;
    ctx.eax = 0, ctx.ecx = 0;
}

// Loc_Init: the localization cvar made, the language flag set for languages 8 to 12, the language cvar set, then
// the localized strings loaded (0x2ca5e0)
void Loc_Init() {
    CallScratch(kCvarGet, {}, {0x0083349C, 0x0082E098, 0x21});
    const int32_t lang = int32_t(at<uint32_t>(title_global<uint32_t>(0x0093F7FC), 0x20));
    title_global<uint32_t>(0x0093E750) = lang >= 8 && lang <= 12 ? 1 : 0;
    CallScratch(kCvarSet2, {}, {0x00833484, 0x0082E058, 1});
    CallScratch(0x002CA5E0, {}, {});
}

DECOMP_FUNC(002999E0) {
    ctx.eax = decomp::Com_SafeMode();
    decomp::ReturnCdecl(ctx);
}

// the text pointer in ecx
DECOMP_FUNC(002B9080) {
    ctx.eax = decomp::Com_ParseOnLine(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0024D200) {
    decomp::Cmd_SetSpawnPt_f(ctx.esp);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00250A10) {
    decomp::Cmd_Where_f(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00251450) {
    decomp::Cmd_UFO_f(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002514F0) {
    decomp::Cmd_Noclip_f(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002515A0) {
    decomp::Cmd_Notarget_f(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00251640) {
    decomp::Cmd_God_f(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002C0CE0) {
    decomp::Netchan_Init();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002CA9E0) {
    decomp::Loc_Init();
    decomp::ReturnCdecl(ctx);
}

uint32_t WithLowByte(uint32_t reg, uint8_t b) { return (reg & ~0xFFu) | b; }

// the array in ecx; the count and the capacity on the stack (removed by the function)
DECOMP_FUNC(0017B9A0) {
    decomp::DynArray_ResizeInt(ctx, ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    ctx.esp += 12;
}

DECOMP_FUNC(0017BAA0) {
    decomp::DynArray_ResizeBytes(ctx, ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    ctx.esp += 12;
}

DECOMP_FUNC(0017BF40) {
    decomp::DynArray_ResizeBytesNoFill(ctx, ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), ctx.esp);
    ctx.esp += 12;
}

// the count on the stack (removed by the function); ecx not used
DECOMP_FUNC(0017AC00) {
    ctx.eax = decomp::DynArray_AllocInt_FillUndefined(ctx, decomp::Arg(ctx, 0));
    ctx.esp += 8;
}

// std_Fill4: first, last and the value's address on the stack
DECOMP_FUNC(0017B630) {
    decomp::std_Fill4(ctx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    decomp::ReturnCdecl(ctx);
}

// std_CopyBackward4: first, last and dest on the stack
DECOMP_FUNC(0017B650) {
    ctx.eax = decomp::std_CopyBackward4(ctx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    decomp::ReturnCdecl(ctx);
}

// std_UninitializedCopy4: first, last and dest on the stack
DECOMP_FUNC(0017BBB0) {
    ctx.eax = decomp::std_UninitializedCopy4(ctx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    decomp::ReturnCdecl(ctx);
}

// std_UninitializedFillN4: dest, the count and the value's address on the stack
DECOMP_FUNC(0017C180) {
    ctx.eax = decomp::std_UninitializedFillN4(ctx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    decomp::ReturnCdecl(ctx);
}

// std_vector_UfillN4: std_UninitializedFillN4 of dest, the count and the value's address on the stack (removed by the
// function); returns dest + count words whatever it returned
DECOMP_FUNC(0017CBE0) {
    using decomp::Arg;
    ctx.ecx = Arg(ctx, 2);  // the game's last mov ecx before the call: kept when nothing is filled
    decomp::std_UninitializedFillN4(ctx, Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2));
    ctx.eax = Arg(ctx, 0) + Arg(ctx, 1) * 4;
    ctx.esp += 0x10;
}

DECOMP_FUNC(0017BC80) {
    ctx.eax = decomp::std_list_BuyHead(ctx);
    decomp::ReturnCdecl(ctx);
}

// Loc_IsGb2312Char: a GB 2312 pair (the character's high byte the lead): lead 0xa1 to 0xf7, trail 0xa1 to 0xfe
bool Loc_IsGb2312Char(uint32_t c) {
    const uint8_t lead = uint8_t(c >> 8), trail = uint8_t(c);
    return lead >= 0xA1 && lead <= 0xF7 && trail > 0xA0 && trail < 0xFF;
}

// MatrixInverse43: the inverse of a rotation and translation (4x3, rows of 3): the rotation transposed, the
// translation turned back through it; read and written in the game's order (in and out may be the same matrix)
void MatrixInverse43(X86Context& ctx, uint32_t out, uint32_t in) {
    static const uint8_t kFrom[9] = {0, 3, 6, 1, 4, 7, 2, 5, 8};  // out[i] = in[kFrom[i]]
    for (uint32_t i = 0; i < 9; i++) at<uint32_t>(out, i * 4) = at<uint32_t>(in, kFrom[i] * 4u);
    ctx.edx = at<uint32_t>(in, 0x20);
    const float x = 0.0f - at<float>(in, 0x24);
    const float z = 0.0f - at<float>(in, 0x2C);
    const float y = 0.0f - at<float>(in, 0x28);
    float a = at<float>(out, 0x0C) * y;
    float b = at<float>(out, 0x18) * z;
    a += b;
    b = at<float>(out, 0x00) * x;
    a += b;
    at<float>(out, 0x24) = a;
    a = at<float>(out, 0x10) * y;
    b = at<float>(out, 0x1C) * z;
    a += b;
    b = x * at<float>(out, 0x04);
    a += b;
    at<float>(out, 0x28) = a;
    const float c = y * at<float>(out, 0x14);
    a = at<float>(out, 0x20) * z;
    b = at<float>(out, 0x08) * x;
    a += b;
    a += c;
    at<float>(out, 0x2C) = a;
    ctx.xmm[0] = X86Xmm{}, ctx.xmm[1] = X86Xmm{}, ctx.xmm[2] = X86Xmm{}, ctx.xmm[3] = X86Xmm{};
    ctx.xmm[0].f[0] = c, ctx.xmm[1].f[0] = x, ctx.xmm[2].f[0] = b, ctx.xmm[3].f[0] = a;
}

// Mat43_UntransformPoint: a point brought back into a 4x3 matrix's frame (the point less the origin, through the
// transposed rotation)
void Mat43_UntransformPoint(X86Context& ctx, uint32_t m, uint32_t out, uint32_t p) {
    at<uint32_t>(ctx.esp - 4, 0) = ctx.ebp;  // its push of ebp
    const float d1 = at<float>(p, 4) - at<float>(m, 0x28);
    const float d2 = at<float>(p, 8) - at<float>(m, 0x2C);
    const float d0 = at<float>(p, 0) - at<float>(m, 0x24);
    for (uint32_t r = 0; r < 3; r++) {
        float a = at<float>(m, r * 12 + 8) * d2;
        const float b = at<float>(m, r * 12 + 4) * d1;
        a += b;
        const float c = at<float>(m, r * 12) * d0;
        a += c;
        at<float>(out, r * 4) = a;
        if (r == 2) {
            ctx.xmm[0] = X86Xmm{}, ctx.xmm[1] = X86Xmm{}, ctx.xmm[2] = X86Xmm{}, ctx.xmm[3] = X86Xmm{};
            ctx.xmm[0].f[0] = d0, ctx.xmm[1].f[0] = c, ctx.xmm[2].f[0] = b, ctx.xmm[3].f[0] = a;
        }
    }
}

// Vec3NormalizeSimd: an aligned vector divided by its length (all four lanes), left alone when the length is 0; the
// length in xmm0 (the game's stack frame written as it does)
void Vec3NormalizeSimd(X86Context& ctx, uint32_t v) {
    const uint32_t frame = ((ctx.esp - 4) & ~15u) - 0x20;
    at<uint32_t>(ctx.esp - 4, 0) = ctx.ebp;  // its push of ebp
    X86Xmm x2;
    X86Xmm sq;
    for (int i = 0; i < 4; i++) {
        x2.f[i] = at<float>(v, i * 4);
        sq.f[i] = x2.f[i] * x2.f[i];
    }
    X86Xmm x3;
    x3.u[0] = x3.u[1] = sq.u[1], x3.u[2] = x3.u[3] = sq.u[1];
    sq.f[0] = sq.f[0] + sq.f[1];
    sq.f[0] = sq.f[0] + sq.f[2];
    const float zero_len = title_global<float>(0x0082E680);
    for (int i = 0; i < 4; i++) at<uint32_t>(frame, 0x10 + i * 4) = sq.u[i];
    X86Xmm x1;
    if (!(sq.f[0] < zero_len || sq.f[0] > zero_len)) {  // ucomiss: equal or unordered
        x1 = sq;
        ctx.eax = sq.u[2], ctx.edx = sq.u[3];  // the game's copy through eax and edx
        for (int i = 0; i < 4; i++) at<uint32_t>(frame, i * 4) = sq.u[i];
    } else {
        for (int i = 0; i < 4; i++) x3.u[i] = title_global<uint32_t>(0x0082E670 + i * 4);
        const float r = 1.0f / std::sqrt(sq.f[0]);
        at<float>(frame, 0x10) = r;
        const float sr = sq.f[0] * r;
        const float srr = sr * r;
        for (int i = 0; i < 4; i++) x1.u[i] = title_global<uint32_t>(0x0082E660 + i * 4);
        x1.f[0] = x1.f[0] - srr;
        x1.f[0] = x1.f[0] * sr;
        x1.f[0] = x1.f[0] * x3.f[0];
        for (int i = 0; i < 4; i++) at<uint32_t>(frame, i * 4) = x1.u[i];
    }
    const float len = x1.f[0];
    // lahf after ucomiss len, 0: ah 0x47 unordered, 0x42 equal, 0x03 less, 0x02 greater
    const uint32_t ah = len != len ? 0x47 : len == 0.0f ? 0x42 : len < 0.0f ? 0x03 : 0x02;
    ctx.eax = (ctx.eax & ~0xFF00u) | (ah << 8);
    if (!(len == 0.0f)) {  // the game's lahf test: divides unless equal to 0 (a NaN length divides)
        for (int i = 0; i < 4; i++) {
            x3.f[i] = len;
            x2.f[i] = x2.f[i] / len;
            at<float>(v, i * 4) = x2.f[i];
        }
    }
    ctx.xmm[0].f[0] = len;
    ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    ctx.xmm[1] = x1, ctx.xmm[2] = x2, ctx.xmm[3] = x3;
}

// MemContext_FindById: a memory context by its id (this in ecx: +0x18 the context list, +0x38 the zone records by
// id, +0x1c4 the contexts found so far by id), through the zone record when it has one, else the list searched for
// the id (+0x28); cached for the next time; 0 for none or id -1
uint32_t MemContext_FindById(X86Context& ctx, uint32_t self, int32_t id, uint32_t esp0) {
    at<uint32_t>(esp0, -4) = ctx.ebx;  // its pushes
    at<uint32_t>(esp0, -8) = ctx.edi;
    const uint32_t list = at<uint32_t>(self, 0x18);
    ctx.edx = list;
    if (list == 0 || id == -1) return 0;
    const uint32_t cache = self + uint32_t(id) * 4 + 0x1C4;
    if (const uint32_t found = at<uint32_t>(cache, 0)) return found;
    at<uint32_t>(esp0, -12) = ctx.esi;
    const uint32_t record = at<uint32_t>(self + uint32_t(id) * 4, 0x38);
    if (record != 0 && at<uint32_t>(record, 0x78) != 0) {
        const uint32_t found = CallScratch(0x0028D8B0, {{&X86Context::esi, record},  // ZoneRecord_GetContext
                                                        {&X86Context::eax, at<uint32_t>(record, 0x78)}}, {});
        at<uint32_t>(cache, 0) = found;
        return found;
    }
    at<uint32_t>(esp0, -16) = ctx.ebp;
    const int32_t count = at<int32_t>(list, 0x10);
    uint32_t i = 0;
    ctx.ecx = 0;
    if (count > 0) {
        do {
            const uint32_t index = i < at<uint32_t>(list, 0x10) ? i : 0;
            const uint32_t entry = at<uint32_t>(at<uint32_t>(list, 0x14), index * 4);
            if (at<int32_t>(entry, 0x28) == id) {
                ctx.ecx = i;
                at<uint32_t>(cache, 0) = entry;
                return entry;
            }
            i++;
            ctx.ecx = i;
        } while (int32_t(i) < count);
    }
    return 0;
}

// std_vector_Erase4: words [first, last) taken out of a vector of words (this in ecx, +0x08 its end), the rest moved
// down; the iterator to where they were, at out
uint32_t std_vector_Erase4(X86Context& ctx, uint32_t vec, uint32_t out, uint32_t first, uint32_t last, uint32_t esp0) {
    at<uint32_t>(esp0, -4) = ctx.edi;  // its pushes
    if (first != last) {
        at<uint32_t>(esp0, -8) = ctx.esi;
        const uint32_t end = at<uint32_t>(vec, 8);
        uint32_t dest = first;
        if (last != end) {
            at<uint32_t>(esp0, -12) = ctx.ebx;
            for (uint32_t src = last; src != end; src += 4, dest += 4) at<uint32_t>(dest, 0) = at<uint32_t>(src, 0);
        }
        ctx.edx = dest;
        at<uint32_t>(vec, 8) = dest;
    }
    at<uint32_t>(out, 0) = first;
    return out;
}

// Com_FilterPath: a name matched against a filter (with * and ?) as paths: both copied (at most 127 characters) with
// '\\' and ':' made '/', then Com_Filter (0x00297280: the copied filter in eax; the copied name and the case flag on
// the stack). The copies are the game's frame buffers and the call goes at its esp
uint32_t Com_FilterPath(X86Context& ctx, uint32_t filter, uint32_t name, uint32_t esp0) {
    const uint32_t frame = esp0 - 0x108;  // its esp after sub esp, 0x100 and its pushes of esi and edi
    at<uint32_t>(frame, 4) = ctx.esi;
    at<uint32_t>(frame, 0) = ctx.edi;
    auto copy = [](uint32_t dest, uint32_t src) {
        uint32_t i = 0;
        for (; i < 0x7F; i++) {
            const uint8_t c = at<uint8_t>(src, i);
            if (c == 0) break;
            at<uint8_t>(dest, i) = (c == '\\' || c == ':') ? uint8_t('/') : c;
        }
        at<uint8_t>(dest, i) = 0;
    };
    const uint32_t filter_copy = frame + 0x88, name_copy = frame + 0x08;
    copy(filter_copy, filter);
    copy(name_copy, name);
    const uint32_t entry = ctx.esp;
    ctx.esp = frame;
    const uint32_t r = CallScratch(0x00297280, {{&X86Context::eax, filter_copy}, {&X86Context::ecx, name_copy},
                                                {&X86Context::edx, name_copy - name}},
                                   {name_copy, kernel::R32(esp0 + 4)});
    ctx.esp = entry;
    kernel::W32(frame - 12, 0x00299D41);  // the return address the game's call leaves there
    return r;
}

// Loc_AppendLanguageSuffix: once only, "_" and the language's name (0x008d5a80 by the language index 0x0095f5dc)
// appended to the localization file name (0x0095f828, 31 bytes, its length byte at 0x0095f847) through
// Str_AppendBounded (0x00044330), the length kept in the game's stack slot; the call goes at the game's esp
void Loc_AppendLanguageSuffix(X86Context& ctx, uint32_t esp0) {
    const uint32_t local = esp0 - 4;  // its push of ecx: the slot of the length
    at<uint32_t>(local, 0) = ctx.ecx;
    uint8_t& done = title_global<uint8_t>(0x0098AD11);
    ctx.eax = (ctx.eax & ~0xFFu) | done;
    if (done == 0) {
        uint8_t& len = title_global<uint8_t>(0x0095F847);
        const uint32_t name = 0x0095F828;
        uint8_t n = len;
        done = 1;
        if (n < 0x1E) {
            at<uint8_t>(name, n) = '_';
            n = uint8_t(len + 1);
            len = n;
            at<uint8_t>(name, n) = 0;
            n = len;
        }
        const uint32_t index = title_global<uint32_t>(0x0095F5DC);
        const uint32_t language = at<uint32_t>(index * 4, 0x008D5A80);
        at<uint32_t>(local, 0) = n;
        const uint32_t entry = ctx.esp;
        ctx.esp = local;
        CallScratch(0x00044330, {{&X86Context::eax, index}, {&X86Context::ecx, language}, {&X86Context::edx, local}},
                    {name, local, 0x1F, language});
        ctx.esp = entry;
        kernel::W32(local - 20, 0x0030F454);  // the return address the game's call leaves there
        const uint8_t al = at<uint8_t>(local, 0);
        ctx.eax = (ctx.eax & ~0xFFu) | al;
        len = al;
    }
    ctx.ecx = at<uint32_t>(local, 0);  // its pop of ecx
}

// Mat44_GetAxis: the three axes (rows +0, +0x10, +0x20, their x, y, z) of a 4x4 matrix copied into out's rows (16
// bytes apart). Each row goes through an aligned stack slot with its w taken from the constant at 0x0082eca0, as the
// game does it; xmm0 to xmm2, ecx and edx as the game leaves them
void Mat44_GetAxis(X86Context& ctx, uint32_t out, uint32_t m, uint32_t esp0) {
    at<uint32_t>(esp0, -4) = ctx.ebp;
    const uint32_t slot = ((esp0 - 4) & ~15u) - 0x10;
    at<uint32_t>(slot, -0x10) = ctx.esi;
    X86Xmm& x0 = ctx.xmm[0];
    X86Xmm& x1 = ctx.xmm[1];
    X86Xmm& x2 = ctx.xmm[2];
    for (uint32_t r = 0; r < 3; r++) {
        const uint32_t row = m + r * 0x10;
        for (int i = 0; i < 4; i++) x1.u[i] = at<uint32_t>(0x0082ECA0, uint32_t(i) * 4);
        for (int i = 0; i < 4; i++) x0.u[i] = at<uint32_t>(row, uint32_t(i) * 4);
        x2.u[0] = x2.u[1] = x0.u[2];
        x2.u[2] = x2.u[3] = x1.u[0];
        x0.u[3] = x1.u[0];
        for (int i = 0; i < 4; i++) at<uint32_t>(slot, uint32_t(i) * 4) = x0.u[i];
        for (uint32_t i = 0; i < 3; i++) at<uint32_t>(out, r * 0x10 + i * 4) = x0.u[i];
        LoadSs(x0, x0.u[2]);
    }
    ctx.edx = at<uint32_t>(m, 0x28);
    ctx.ecx = at<uint32_t>(m, 0x2C);
}

// Com_InitNodeRing: the ring of 0x200 nodes (0x30 bytes each, from 0x00965cfa: the previous node's index +0, the
// next one's +2) linked in order, the ring's two floats and two words cleared and its name (the string object at
// 0x00965ce8) set; eax, ecx and edx as the string's assign leaves them
void Com_InitNodeRing(X86Context& ctx, uint32_t esp0) {
    at<uint32_t>(esp0, -4) = ctx.esi;
    for (uint32_t i = 1; i <= 0x200; i++) {
        const uint32_t node = 0x00965CFC + (i - 1) * 0x30;
        at<uint16_t>(node, -2) = uint16_t((i + 0x1FE) & 0x1FF);
        at<uint16_t>(node, 0) = uint16_t(i & 0x1FF);
    }
    title_global<uint32_t>(0x00965D00) = 0;
    title_global<uint32_t>(0x00965D04) = 0;
    title_global<uint16_t>(0x00965D08) = 0;
    title_global<uint16_t>(0x00965D0A) = 0;
    for (int i = 0; i < 4; i++) ctx.xmm[0].u[i] = 0;  // xorps
    // the string's assign (thiscall, removing its argument) at the game's esp
    const uint32_t esp = ctx.esp;
    ctx.esp = esp0 - 4;
    CallScratch(0x0011DD20, {{&X86Context::ecx, 0x00965CE8}, {&X86Context::esi, 0}}, {0x00832B28});  // esi as the loop left it
    ctx.esp = esp;
    at<uint32_t>(esp0, -12) = 0x002A8486;  // the call's return address
}

// Com_ResetNodeRing: the ring set up again: its ready flag (0x0095f590) cleared, the ring's name released when it has
// one, the ring linked again, the flag set
void Com_ResetNodeRing(X86Context& ctx, uint32_t esp0) {
    if (title_global<uint32_t>(0x0095F590) != 0) title_global<uint32_t>(0x0095F590) = 0;
    const uint32_t name = title_global<uint32_t>(0x00965CE8);
    if (name != 0 && name + 6 != 0 && at<uint8_t>(name, 6) != 0)
        CallScratch(0x0011D660, {{&X86Context::ecx, 0x00965CE8}}, {});
    at<uint32_t>(esp0, -4) = 0x0029C5A5;  // the call's return address
    Com_InitNodeRing(ctx, esp0 - 4);
    title_global<uint32_t>(0x0095F590) = 1;
}

// PlaneFromPoints: the plane through a (esi), b (eax) and c (ecx): its normal (b - a) x (c - a) normalized and its
// distance a . normal into plane (edi); false when the normal's length (through the C library's square root) is
// 0x0083eafc, the normal then left unnormalized and the distance unset. The xmm registers, ecx and edx as the game
// leaves them
uint32_t PlaneFromPoints(X86Context& ctx, uint32_t a, uint32_t b, uint32_t c, uint32_t plane, uint32_t esp0) {
    X86Xmm* x = ctx.xmm;
    auto ld = [&](int r, uint32_t addr) { LoadSs(x[r], at<uint32_t>(addr, 0)); };
    const uint32_t loc = esp0 - 0x10;  // its 16 bytes of locals
    ld(2, b + 4); x[2].f[0] = x[2].f[0] - at<float>(a, 4);
    ld(1, b + 8); x[1].f[0] = x[1].f[0] - at<float>(a, 8);
    ld(5, c + 4); x[5].f[0] = x[5].f[0] - at<float>(a, 4);
    ld(6, c + 8); x[6].f[0] = x[6].f[0] - at<float>(a, 8);
    ld(0, b); x[0].f[0] = x[0].f[0] - at<float>(a, 0);
    ld(4, c); x[4].f[0] = x[4].f[0] - at<float>(a, 0);
    x[3] = x[2];
    x[7] = x[1];
    x[7].f[0] = x[7].f[0] * x[5].f[0];
    x[2].f[0] = x[2].f[0] * x[4].f[0];
    x[3].f[0] = x[3].f[0] * x[6].f[0];
    x[3].f[0] = x[3].f[0] - x[7].f[0];
    x[7] = x[0];
    x[0].f[0] = x[0].f[0] * x[5].f[0];
    x[0].f[0] = x[0].f[0] - x[2].f[0];
    x[2] = x[0];
    x[2].f[0] = x[2].f[0] * x[0].f[0];
    at<float>(loc, 0x0C) = x[0].f[0];
    at<float>(plane, 8) = x[0].f[0];
    x[1].f[0] = x[1].f[0] * x[4].f[0];
    x[7].f[0] = x[7].f[0] * x[6].f[0];
    x[1].f[0] = x[1].f[0] - x[7].f[0];
    x[0] = x[1];
    x[0].f[0] = x[0].f[0] * x[1].f[0];
    x[2].f[0] = x[2].f[0] + x[0].f[0];
    x[0] = x[3];
    x[0].f[0] = x[0].f[0] * x[3].f[0];
    x[2].f[0] = x[2].f[0] + x[0].f[0];
    at<float>(loc, 0) = x[2].f[0];
    at<float>(loc, 4) = x[3].f[0];
    at<float>(plane, 0) = x[3].f[0];
    at<float>(loc, 8) = x[1].f[0];
    at<float>(plane, 4) = x[1].f[0];
    // the length through the C library's square root, at the game's esp
    x87_push(ctx, double(x[2].f[0]));
    const uint32_t esp = ctx.esp;
    ctx.esp = loc;
    CallScratch(0x0033ACF4, {}, {});
    ctx.esp = esp;
    kernel::W32(loc - 4, 0x00299E02);
    const float length = float(X87_ST(0));
    x87_pop(ctx);
    at<float>(loc, 0) = length;
    const float zero = g(0x0083EAFC);
    if (length == zero) return 0;
    LoadSs(x[0], Bits(g(0x0083EB20)));
    x[0].f[0] = x[0].f[0] / length;
    LoadSs(x[1], at<uint32_t>(loc, 4));
    LoadSs(x[2], at<uint32_t>(loc, 8));
    LoadSs(x[3], at<uint32_t>(loc, 0x0C));
    x[3].f[0] = x[3].f[0] * x[0].f[0];
    x[1].f[0] = x[1].f[0] * x[0].f[0];
    x[2].f[0] = x[2].f[0] * x[0].f[0];
    x[0] = x[3];
    at<float>(plane, 8) = x[0].f[0];
    at<float>(plane, 0) = x[1].f[0];
    at<float>(plane, 4) = x[2].f[0];
    x[0].f[0] = x[0].f[0] * at<float>(a, 8);
    ld(3, a);
    x[3].f[0] = x[3].f[0] * x[1].f[0];
    x[3].f[0] = x[3].f[0] + x[0].f[0];
    ld(0, a + 4);
    x[0].f[0] = x[0].f[0] * x[2].f[0];
    x[3].f[0] = x[3].f[0] + x[0].f[0];
    at<float>(plane, 0x0C) = x[3].f[0];
    return 1;
}

// Com_StringContains: the first place in str where sub appears (compared as is, or through the C library's toupper
// when casesensitive is 0), or 0. The search runs on the game's own argument slot (str moved on by one each step);
// ecx and edx as the game leaves them
uint32_t Com_StringContains(X86Context& ctx, uint32_t esp0) {
    const uint32_t sub = at<uint32_t>(esp0, 8), casesensitive_slot = esp0 + 0x0C;
    at<uint32_t>(esp0, -0x0C) = ctx.ebx;
    at<uint32_t>(esp0, -0x10) = ctx.ebp;
    at<uint32_t>(esp0, -0x14) = ctx.esi;
    at<uint32_t>(esp0, -0x18) = ctx.edi;
    const uint32_t str = at<uint32_t>(esp0, 4);
    uint32_t len_str = 0, len_sub = 0;
    while (at<uint8_t>(str, len_str) != 0) len_str++;
    while (at<uint8_t>(sub, len_sub) != 0) len_sub++;
    ctx.edx = (str + 1) & ~0xFFu;
    ctx.ecx = len_str - len_sub;
    const int32_t diff = int32_t(ctx.ecx);
    at<int32_t>(esp0, -4) = diff;
    at<uint32_t>(esp0, -8) = 0;
    if (diff < 0) return 0;
    uint32_t edi = str - sub;  // str's offset from sub, moved on with the search
    for (int32_t i = 0;;) {
        uint32_t n = 0;
        for (uint32_t c = at<uint8_t>(sub, 0); c != 0; c = at<uint8_t>(sub, n)) {
            const uint32_t p = sub + n;
            bool same;
            if (at<uint32_t>(casesensitive_slot, 0) != 0) {
                same = at<uint8_t>(edi + p, 0) == at<uint8_t>(p, 0);
            } else {
                const uint32_t esp = ctx.esp;
                ctx.esp = esp0 - 0x18;
                ctx.ecx = uint32_t(int32_t(at<int8_t>(edi + p, 0)));
                // the game's registers at its calls: ebx the count matched, esi the place in sub, edi the offset,
                // ebp sub (then the first result)
                const uint32_t a = CallScratch(0x001EFD6D, {{&X86Context::ebx, n}, {&X86Context::esi, p},
                                                            {&X86Context::edi, edi}, {&X86Context::ebp, sub}}, {ctx.ecx});
                ctx.esp = esp0 - 0x1C;
                ctx.edx = uint32_t(int32_t(at<int8_t>(p, 0)));
                const uint32_t b = CallScratch(0x001EFD6D, {{&X86Context::ebx, n}, {&X86Context::esi, p},
                                                            {&X86Context::edi, edi}, {&X86Context::ebp, a}}, {ctx.edx});
                ctx.esp = esp;
                kernel::W32(esp0 - 0x24, 0x00293D94);  // the second call's return address
                same = a == b;
            }
            if (!same) break;
            n++;
        }
        if (at<uint8_t>(sub, n) == 0) return at<uint32_t>(esp0, 4);
        i++;
        ctx.ecx = uint32_t(diff);
        at<int32_t>(esp0, -8) = i;
        at<uint32_t>(esp0, 4) += 1;
        edi++;
        if (i > diff) return 0;
    }
}

// MSG_ReadStringLine: the string at a message's read position (data +4, read count +0x10) copied into the static
// buffer at 0x0098b3c8 when it is shorter than 0x100 and ends before the message's size (+0xc), the read count moved
// past it and its terminator; else the buffer emptied. Returns the buffer; ecx and edx as the game leaves them
uint32_t MSG_ReadStringLine(X86Context& ctx, uint32_t msg, uint32_t esp0) {
    constexpr uint32_t kBuffer = 0x0098B3C8;
    at<uint32_t>(esp0, -4) = ctx.ebx;
    at<uint32_t>(esp0, -8) = ctx.esi;
    const int32_t read = at<int32_t>(msg, 0x10);
    const uint32_t src = at<uint32_t>(msg, 4) + uint32_t(read);
    int32_t len = 0;
    while (at<uint8_t>(src, uint32_t(len)) != 0) len++;
    ctx.ecx = src;
    ctx.edx &= ~0xFFu;
    if (len >= 0x100 || Wrap(uint32_t(read) + uint32_t(len)) >= at<int32_t>(msg, 0x0C)) {
        title_global<uint8_t>(kBuffer) = 0;
        return kBuffer;
    }
    for (uint32_t i = 0;; i++) {
        const uint8_t c = at<uint8_t>(src, i);
        title_global<uint8_t>(kBuffer + i) = c;
        if (c == 0) break;
    }
    uint32_t copied = 0;
    while (title_global<uint8_t>(kBuffer + copied) != 0) copied++;
    ctx.edx = kBuffer + 1;
    ctx.ecx = uint32_t(at<int32_t>(msg, 0x10)) + copied + 1;
    at<uint32_t>(msg, 0x10) = ctx.ecx;
    return kBuffer;
}

// MatrixMultiply43: out = a * b for 4x3 matrices (three rows of axes, then the translation row: b's translation
// added), each element the sum of its three products in the game's order, element by element in the game's order
// (so out may be one of the inputs as the game allows it); xmm0 and xmm1 the last sum and product
void MatrixMultiply43(X86Context& ctx, uint32_t a, uint32_t b, uint32_t out) {
    struct Element { uint8_t out, a0, b0, a1, b1, a2, b2; };
    static constexpr Element kOrder[12] = {
        {0x00, 0x00, 0x00, 0x04, 0x0C, 0x08, 0x18}, {0x0C, 0x10, 0x0C, 0x0C, 0x00, 0x14, 0x18},
        {0x18, 0x1C, 0x0C, 0x18, 0x00, 0x20, 0x18}, {0x04, 0x04, 0x10, 0x08, 0x1C, 0x00, 0x04},
        {0x10, 0x14, 0x1C, 0x10, 0x10, 0x0C, 0x04}, {0x1C, 0x20, 0x1C, 0x1C, 0x10, 0x18, 0x04},
        {0x08, 0x00, 0x08, 0x04, 0x14, 0x08, 0x20}, {0x14, 0x14, 0x20, 0x10, 0x14, 0x0C, 0x08},
        {0x20, 0x20, 0x20, 0x1C, 0x14, 0x18, 0x08}, {0x24, 0x28, 0x0C, 0x24, 0x00, 0x2C, 0x18},
        {0x28, 0x2C, 0x1C, 0x28, 0x10, 0x24, 0x04}, {0x2C, 0x2C, 0x20, 0x28, 0x14, 0x24, 0x08},
    };
    float sum = 0.0f, term = 0.0f;
    for (const Element& e : kOrder) {
        sum = at<float>(a, e.a0) * at<float>(b, e.b0);
        term = at<float>(a, e.a1) * at<float>(b, e.b1);
        sum = sum + term;
        term = at<float>(a, e.a2) * at<float>(b, e.b2);
        sum = sum + term;
        if (e.out >= 0x24) sum = sum + at<float>(b, e.out);
        at<float>(out, e.out) = sum;
    }
    LoadSs(ctx.xmm[0], Bits(sum));
    LoadSs(ctx.xmm[1], Bits(term));
    ctx.ecx = a;
}

// Loc_ReadLine: the next line of a localization file's text (the cursor at cursor) copied into out: up to its line
// end (the C library's strchr and strncpy, 0x1ef5e0 and 0x1eed80), the cursor moved to the line end and on past the
// characters of 0x008333a8; or, with no line end, the rest copied and the cursor moved to its end. A copied line has
// its trailing white space (isspace) cleared and its comment cut (Loc_StripLineComment). 0 when the text is used up,
// else 1; ecx and edx as the game leaves them. Its stack argument is not read
uint32_t Loc_ReadLine(X86Context& ctx, uint32_t cursor, uint32_t out, uint32_t esp0) {
    const uint32_t text = at<uint32_t>(cursor, 0);
    if (at<uint8_t>(text, 0) == 0) return 0;
    const uint32_t esp = ctx.esp;
    ctx.esp = esp0 - 8;
    const uint32_t nl = CallScratch(0x001EF5E0, {}, {text, 0x0A});
    if (nl) {
        const uint32_t len = nl - text;
        CallScratch(0x001EED80, {}, {out, text, len});
        at<uint8_t>(out, len) = 0;
        ctx.edx = text + len;
        at<uint32_t>(cursor, 0) = ctx.edx;
        ctx.ecx = (ctx.ecx & ~0xFFu) | at<uint8_t>(ctx.edx, 0);
        while (at<uint8_t>(at<uint32_t>(cursor, 0), 0) != 0) {
            const int8_t ch = at<int8_t>(at<uint32_t>(cursor, 0), 0);
            if (!CallScratch(0x001EF5E0, {}, {0x008333A8, uint32_t(int32_t(ch))})) break;
            ctx.edx = at<uint32_t>(cursor, 0) + 1;
            at<uint32_t>(cursor, 0) = ctx.edx;
        }
    } else {
        uint32_t i = 0;
        for (;;) {
            const uint8_t ch = at<uint8_t>(text, i);
            at<uint8_t>(out, i) = ch;
            i++;
            if (!ch) break;
        }
        ctx.ecx = (text + i) & ~0xFFu;
        ctx.edx = text + (i - 1);
        at<uint32_t>(cursor, 0) = ctx.edx;
    }
    ctx.esp = esp0 - 4;
    if (at<uint8_t>(out, 0) != 0) {
        uint32_t len = 0;
        while (at<uint8_t>(out, len)) len++;
        ctx.ecx &= ~0xFFu;  // the inline strlen's registers
        ctx.edx = out + 1;
        for (int32_t i = int32_t(len) - 1; i >= 0; i--) {
            ctx.ecx = uint32_t(int32_t(at<int8_t>(out, uint32_t(i))));
            if (!CallScratch(0x001EEFA0, {}, {ctx.ecx})) break;
            at<uint8_t>(out, uint32_t(i)) = 0;
        }
        CallScratch(0x002A8960, {{&X86Context::eax, out}}, {});
    }
    ctx.esp = esp;
    return 1;
}

// the character in ecx; 1 or 0 in eax
DECOMP_FUNC(002AFA40) {
    ctx.eax = decomp::Loc_IsGb2312Char(ctx.ecx) ? 1 : 0;
    decomp::ReturnCdecl(ctx);
}

// the pak in ecx
DECOMP_FUNC(0028C700) {
    ctx.eax = decomp::Pak_TopZoneId(ctx, ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the key on the stack (its address passed on)
DECOMP_FUNC(002F6320) {
    ctx.eax = decomp::IntHashMap_FindValue(ctx, ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// the direction in esi; the answer in al
DECOMP_FUNC(00295B80) {
    decomp::DirToByte(ctx, ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the string in ecx, the output in eax
DECOMP_FUNC(00248DD0) {
    decomp::Q_CleanStrLower(ctx, ctx.eax, ctx.ecx, ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// the array and the value on the stack
DECOMP_FUNC(0019BA60) {
    decomp::PtrArray_RemoveValue(ctx, Arg(ctx, 0), Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// the pak in eax, the key in ecx
DECOMP_FUNC(0028FAD0) {
    ctx.eax = decomp::Pak_FindZone(ctx, ctx.eax, ctx.ecx, ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// the pak in eax, the fraction on the stack (removed by the function)
DECOMP_FUNC(0028BD30) {
    decomp::Pak_ReportProgress(ctx, ctx.eax, decomp::ArgF(ctx, 0));
    ctx.esp += 8;
}

// the pak in ecx
DECOMP_FUNC(0028BDB0) {
    decomp::Pak_Clear(ctx, ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the keyword in edi, the cursor's address in esi
DECOMP_FUNC(002A89F0) {
    ctx.eax = decomp::Loc_MatchKeyword(ctx, ctx.edi, ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the name in eax
DECOMP_FUNC(002A8A80) {
    ctx.eax = decomp::Loc_StripFileExtension(ctx, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the list in esi
DECOMP_FUNC(0028CCF0) {
    decomp::Pak_CollectLoadedZoneIds(ctx, ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the name in eax, the pak on the stack (removed by the function; the name left in its slot)
DECOMP_FUNC(0028F5C0) {
    ctx.eax = decomp::Pak_FindZoneByName(ctx, ctx.eax, Arg(ctx, 0), ctx.esp);
    ctx.esp += 8;
}

// the pak in ecx, the zone on the stack (removed by the function)
DECOMP_FUNC(0028BC50) {
    decomp::Pak_PushZoneIds_r(ctx, ctx.ecx, Arg(ctx, 0));
    ctx.esp += 8;
}

// out in esi, the yaw on the stack (the game leaves it in radians there)
DECOMP_FUNC(002A4520) {
    decomp::YawToAxis(ctx, ctx.esi, ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// the angles in ecx, out in ebx
DECOMP_FUNC(002DB350) {
    decomp::AnglesToAxisVec4(ctx, ctx.ecx, ctx.ebx, ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// the vector in esi, out on the stack
DECOMP_FUNC(002A2C40) {
    decomp::vectoangles_ToOut(ctx, Arg(ctx, 0), ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// out in eax, the matrix in ecx
DECOMP_FUNC(00297500) {
    decomp::MatrixInverse43(ctx, ctx.eax, ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the matrix in eax, out in ecx, the point on the stack
DECOMP_FUNC(002BFC10) {
    ctx.edx = decomp::Arg(ctx, 0);
    decomp::Mat43_UntransformPoint(ctx, ctx.eax, ctx.ecx, ctx.edx);
    decomp::ReturnCdecl(ctx);
}

// the vector in ecx
DECOMP_FUNC(002A3180) {
    decomp::Vec3NormalizeSimd(ctx, ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// HashMap_Find: this in ecx, out and the key's address on the stack (removed by the function)
DECOMP_FUNC(0017CB40) {
    ctx.eax = decomp::HashMap_FindThis<false>(ctx, ctx.ecx, ctx.esp);
    ctx.esp += 12;
}

// HashMap_Find_2: the same with signed keys
DECOMP_FUNC(001E6330) {
    ctx.eax = decomp::HashMap_FindThis<true>(ctx, ctx.ecx, ctx.esp);
    ctx.esp += 12;
}

// this in ecx, the id on the stack (removed by the function)
DECOMP_FUNC(0028E550) {
    ctx.eax = decomp::MemContext_FindById(ctx, ctx.ecx, int32_t(decomp::Arg(ctx, 0)), ctx.esp);
    ctx.esp += 8;
}

// this in ecx; out, first and last on the stack (removed by the function)
DECOMP_FUNC(0017CD50) {
    using decomp::Arg;
    ctx.eax = decomp::std_vector_Erase4(ctx, ctx.ecx, Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2), ctx.esp);
    ctx.esp += 16;
}

// the filter in edx, the name in eax, the case flag on the stack
DECOMP_FUNC(00299CC0) {
    ctx.eax = decomp::Com_FilterPath(ctx, ctx.edx, ctx.eax, ctx.esp);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0030F3F0) {
    decomp::Loc_AppendLanguageSuffix(ctx, ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// out in eax, the matrix in ecx
DECOMP_FUNC(0029C8C0) {
    decomp::Mat44_GetAxis(ctx, ctx.eax, ctx.ecx, ctx.esp);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002A8410) {
    decomp::Com_InitNodeRing(ctx, ctx.esp);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0029C570) {
    decomp::Com_ResetNodeRing(ctx, ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// x and y on the stack
DECOMP_FUNC(002A32E0) {
    decomp::RandomPointInUnitCircle(ctx, ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// a in esi, b in eax, c in ecx, the plane in edi
DECOMP_FUNC(00299D50) {
    ctx.eax = decomp::PlaneFromPoints(ctx, ctx.esi, ctx.eax, ctx.ecx, ctx.edi, ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// str, sub and casesensitive on the stack
DECOMP_FUNC(00293D20) {
    ctx.eax = decomp::Com_StringContains(ctx, ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// the line in eax
DECOMP_FUNC(002A8960) {
    decomp::Loc_StripLineComment(ctx, ctx.eax, ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// the message in edi
DECOMP_FUNC(002AA480) {
    ctx.eax = decomp::MSG_ReadStringLine(ctx, ctx.edi, ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// b in eax, out in edx, a on the stack
DECOMP_FUNC(002954A0) {
    decomp::MatrixMultiply43(ctx, decomp::Arg(ctx, 0), ctx.eax, ctx.edx);
    decomp::ReturnCdecl(ctx);
}

// the name in esi
DECOMP_FUNC(0029D5F0) {
    ctx.eax = decomp::Loc_GetString(ctx, ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the cursor's address in eax, the line's buffer in ebx; one stack argument, removed by the function
DECOMP_FUNC(002AF930) {
    ctx.eax = decomp::Loc_ReadLine(ctx, ctx.eax, ctx.ebx, ctx.esp);
    ctx.esp += 4 + 4;
}

// MemContext_AllocOrHeap: a block from the zone's memory context (id -1 for none; an id outside 0..0x62 asks a null
// context) or, when that gives nothing, from the zone heap. Returns the block; ecx and edx as the last call leaves
// them
uint32_t MemContext_AllocOrHeap(uint32_t entry, uint32_t id, uint32_t contexts, uint32_t tag, uint32_t size) {
    if (id != 0xFFFFFFFFu) {
        const uint32_t context = int32_t(id) >= 0 && int32_t(id) < 0x63 ? at<uint32_t>(contexts, 0x38 + id * 4) : 0;
        if (CallAt_qcommon_glue(entry, kMemContextAlloc, {{&X86Context::ecx, context}}, {tag, size}) != 0) return t_ctx->eax;
    }
    return CallAt_qcommon_glue(entry, kZMalloc, {}, {tag, size});
}

// MemContextScope_Enter: a scope's memory context id kept, and unless it is -1, the scope flag's next value set,
// the old flag kept in the scope and the flag set while the zone's context is pushed. Returns the scope
uint32_t MemContextScope_Enter(uint32_t entry, uint32_t scope, uint32_t id, uint8_t flag) {
    X86Context& ctx = *t_ctx;
    at<uint32_t>(scope, 0) = id;
    if (id != 0xFFFFFFFFu) {
        title_global<uint8_t>(kScopeFlagNext) = flag;
        const uint8_t old = title_global<uint8_t>(kScopeFlag);
        const uint32_t contexts = title_global<uint32_t>(kZoneMemContexts);
        title_global<uint8_t>(kScopeFlag) = 1;
        at<uint8_t>(scope, 4) = old;
        CallAt_qcommon_glue(entry - 0x0C, kMemContextPush,
               {{&X86Context::eax, Lo8(ctx.eax, old)}, {&X86Context::ebx, scope}, {&X86Context::esi, contexts},
                {&X86Context::edi, id}},
               {});
    }
    return scope;
}

// Com_Prefetch: for the read modes (0 and 2), a block of up to 0x1000 bytes touched one 0x20-byte line at a time (the
// reads only warm the cache, so nothing is read here). eax 0 for those modes, else mode - 2; ecx 0 after the loop
void Com_Prefetch(uint32_t mode) {
    X86Context& ctx = *t_ctx;
    if (mode != 0 && mode != 2) {
        ctx.eax = mode - 2;
        return;
    }
    ctx.eax = 0;
    ctx.ecx = 0;
}

// Profile_ApplySkill: the skill cvars of the profile's difficulty (+0x20: 0, 1 or 2) set, the difficulty read again
// after each
void Profile_ApplySkill(uint32_t entry, uint32_t profile) {
    X86Context& ctx = *t_ctx;
    ctx.eax = at<uint32_t>(profile, 0x20);
    if (ctx.eax == 0) CallAt_qcommon_glue(entry, kSkillEasy, {}, {});
    if (at<uint32_t>(profile, 0x20) == 1) CallAt_qcommon_glue(entry, kSkillNormal, {}, {});
    if (at<uint32_t>(profile, 0x20) == 2) CallAt_qcommon_glue(entry, kSkillHard, {}, {});
}

// MemContext_AllocOrHeap: the id in eax, the contexts in ecx, the tag in edi, the size in esi
DECOMP_FUNC(0028C560) {
    ctx.eax = decomp::MemContext_AllocOrHeap(ctx.esp, ctx.eax, ctx.ecx, ctx.edi, ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// MemContextScope_Enter: the flag in al, the id in ecx, the scope on the stack (removed by the function)
DECOMP_FUNC(0028FCC0) {
    ctx.eax = decomp::MemContextScope_Enter(ctx.esp, Arg(ctx, 0), ctx.ecx, uint8_t(ctx.eax));
    ctx.esp += 8;
}

// Com_Prefetch: the mode in eax; the block and its size on the stack
DECOMP_FUNC(002939D0) {
    decomp::Com_Prefetch(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// Profile_ApplySkill: the profile in esi
DECOMP_FUNC(003304F0) {
    decomp::Profile_ApplySkill(ctx.esp, ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// Vec2Distance and Vec3Distance: the distance between a (eax) and b (ecx), the differences stored as floats and their
// squares summed in x87 from the last, the square root through the C library, stored as a float
double VecDistance(uint32_t a, uint32_t b, uint32_t n) {
    float d[3];
    for (uint32_t i = 0; i < n; i++) d[i] = float(X87(double(at<float>(a, i * 4)) - double(at<float>(b, i * 4))));
    double sum = X87(double(d[n - 1]) * double(d[n - 1]));
    for (uint32_t i = n - 1; i-- > 0;) sum = X87(sum + X87(double(d[i]) * double(d[i])));
    return double(float(CrtSqrt_qcommon_math(sum)));
}

// MatrixToAngles and AxisToAngles: the angles of a rotation's axes (the forward axis at m, the left axis at
// m + left): pitch and yaw from the forward axis (vectoangles 0x002a0850), then the roll from the left axis turned
// back by the yaw and the pitch (FastSinCos of each in radians, x87, as the game passes them through its frame) and
// its pitch (vectopitch 0x002a0ea0, in xmm0), flipped through 180 when the turned axis points down. eax, ecx and edx
// as vectopitch leaves them
void MatrixToAngles(X86Context& c, uint32_t angles, uint32_t m, uint32_t left) {
    CallScratch(0x002A0850, {{&X86Context::eax, angles}, {&X86Context::ecx, m}, {&X86Context::esi, m},
                             {&X86Context::edi, angles}}, {});
    const float l0 = at<float>(m, left), l1 = at<float>(m, left + 4), l2 = at<float>(m, left + 8);
    const double c_rad = double(g(0x0083ED00)), c_180 = double(g(0x0083EB60));
    GuestArray<float, 4> sc({});  // the frame's two FastSinCos outputs: +0 the first lane, +4 the second
    const uint32_t first = sc.addr(), second = sc.addr() + 4;
    const float yaw = float(X87(X87(-double(at<float>(angles, 4)) * c_rad) / c_180));
    CallScratch(0x000110F0, {{&X86Context::eax, first}, {&X86Context::ecx, second}}, {Bits(yaw)});
    const float p1 = at<float>(second, 0), p0 = at<float>(first, 0);
    const float a1 = p1 * l0, a2 = p0 * l1, b1 = p1 * l1, b2 = p0 * l0;
    const float u = a1 - a2, v1 = b1 + b2;
    const float pitch = float(X87(X87(-double(at<float>(angles, 0)) * c_rad) / c_180));
    CallScratch(0x000110F0, {{&X86Context::eax, first}, {&X86Context::ecx, second}}, {Bits(pitch)});
    const float q0 = at<float>(first, 0), q1 = at<float>(second, 0);
    const float e1 = u * q1, e2 = q0 * l2, f1 = q1 * l2, f2 = u * q0;
    GuestArray<float, 4> vec({e1 + e2, v1, f1 - f2});
    CallScratch(0x002A0EA0, {{&X86Context::esi, vec.addr()}}, {});
    const float r = c.xmm[0].f[0];
    for (int i = 0; i < 4; i++) c.xmm[1].u[i] = 0;
    if (0.0f > v1) {
        c.xmm[1].f[0] = 0.0f > r ? g(0x0083EB60) : g(0x0083EBD0);
        c.xmm[1].f[0] = c.xmm[1].f[0] + r;
    } else {
        c.xmm[1].f[0] = 0.0f - r;
    }
    at<float>(angles, 8) = c.xmm[1].f[0];
}

// eax after a compare of a with b (ucomiss, or fucomip at double width) and lahf: ah holds ZF, PF, bit 1 and CF
uint32_t LahfCompareD(uint32_t eax, double a, double b) {
    const bool nan = a != a || b != b;
    const uint32_t ah = ((nan || a == b) ? 0x40u : 0u) | (nan ? 4u : 0u) | 2u | ((nan || a < b) ? 1u : 0u);
    return (eax & 0xFFFF00FFu) | (ah << 8);
}

// the arc sine of t (0 <= t < 0.5, 0x0083eb24) by its odd series t + t^3 c3 + t^5 c5 + t^7 c7 (SSE); xmm0 the
// answer, xmm1 to xmm3 as the game leaves them
void AsinSmall(VecRegs& x, float t) {
    x.set(2, t * t);
    x.set(0, x[2] * t);              // t^3
    x.set(1, x[0]);
    x.set(0, x[0] * g(0x0083EE9C));
    x.set(1, x[1] * x[2]);           // t^5
    x.set(3, x[1]);
    x.set(1, x[1] * g(0x0083EE98));
    x.set(3, x[3] * x[2]);           // t^7
    x.set(3, x[3] * g(0x0083EE94));
    x.set(1, x[1] + x[3]);
    x.set(0, x[0] + x[1]);
    x.set(0, x[0] + t);
}

// the arc sine of t (t >= 0.5, or not a number) as pi/2 (0x0083ee88) less the series in s = sqrt(|(1 - t) / 2|)
// (x87 for s, through the C library's square root); xmm0 and xmm4 the answer, xmm1 to xmm3 as the game leaves them
void AsinLarge(VecRegs& x, float t) {
    double d = X87(double(g(kOne)) - double(t));
    d = X87(d * double(g(kHalf)));
    const float half_gap = std::fabs(float(d));
    const float s = float(CrtSqrt_qcommon_math(double(half_gap)));
    x.set(2, s);
    x.set(3, s * s);
    x.set(0, x[3] * s);              // s^3
    x.set(2, s * g(kTwo));
    x.set(1, x[0]);
    x.set(0, x[0] * g(0x0083EE90));
    x.set(1, x[1] * x[3]);           // s^5
    x.set(4, x[1]);
    x.set(1, x[1] * g(0x0083ED2C));
    x.set(4, x[4] * x[3]);           // s^7
    x.set(4, x[4] * g(0x0083EE8C));
    x.set(4, x[4] - x[1]);
    x.set(4, x[4] - x[0]);
    x.set(4, x[4] - x[2]);
    x.set(4, x[4] + g(0x0083EE88));
    x.set(0, x[4]);
}

// the arc sine of the smaller of a and b (both >= 0) over len, the hypotenuse: t = (1 / len) times it, then the
// series by t's size. When a > b, the angle from b's axis: pi/2 less it. The answer in xmm0 and, when from_b_axis,
// also in xmm1
float AtanFromAsin(VecRegs& x, float a, float b, float len) {
    const float inv = float(X87(double(g(kOne)) / double(len)));
    x.set(0, a);
    x.set(1, b);
    x.set(4, inv);
    const bool from_b_axis = a > b;
    x.set(4, x[4] * (from_b_axis ? b : a));
    const float t = x[4];
    x.set(0, g(kHalf));
    if (g(kHalf) > t) AsinSmall(x, t);
    else AsinLarge(x, t);
    if (from_b_axis) {
        x.set(1, g(kHalfPi));
        x.set(1, x[1] - x[0]);
        x.set(0, x[1]);
    }
    return x[0];
}

// vectoyaw_2: the same without the wrap: (-180, 180]. 0 for no x and y (xmm1 left the coordinate last tested), or
// when |x| + |y| is 0x83ed20
void vectoyaw_2(uint32_t v) {
    X86Context& ctx = *t_ctx;
    const float y = at<float>(v, 4), x = at<float>(v, 0);
    Ss(0, 0.0f);
    Ss(1, y);
    if (y == 0.0f) {
        Ss(1, x);
        if (x == 0.0f) {
            ctx.eax = (ctx.eax & 0xFFFF00FFu) | 0x4200u;
            return;
        }
    }
    ctx.eax = at<uint32_t>(v, 0), ctx.ecx = at<uint32_t>(v, 4);
    if (VecAtan2(x, y)) {
        float a = ctx.xmm[0].f[0] * g(0x0083EB60);
        a = a / g(0x0083ED00);
        Ss(0, a);
    } else {
        float a = 0.0f * g(0x0083EB60);
        a = a / g(0x0083ED00);
        Ss(0, a);
    }
}

// vectopitch: a vector's pitch in degrees (xmm0): straight up or down (0x83efc8 for z above 0, else 0x83eb64) with
// no x and y; else the angle of (forward, z), forward the length of x and y (__CIsqrt), times 0x83ebd0 over pi
void vectopitch(uint32_t v) {
    X86Context& ctx = *t_ctx;
    Ss(0, 0.0f);
    Ss(1, at<float>(v, 4));
    if (at<float>(v, 4) == 0.0f) {
        Ss(1, at<float>(v, 0));
        if (at<float>(v, 0) == 0.0f) {
            ctx.eax = (ctx.eax & 0xFFFF00FFu) | 0x4200u;
            Ss(1, at<float>(v, 8));
            Ss(0, at<float>(v, 8) > 0.0f ? g(0x0083EFC8) : g(0x0083EB64));
            return;
        }
    }
    const float y = at<float>(v, 4), x = at<float>(v, 0);
    float sq = y * y;
    const float xx = x * x;
    sq = sq + xx;
    Ss(0, xx);
    Ss(1, x);
    Ss(2, sq);
    const float forward = float(CrtSqrt_qcommon_math(double(sq)));
    ctx.eax = at<uint32_t>(v, 8);
    float a = 0.0f;
    if (VecAtan2(forward, at<float>(v, 8))) a = ctx.xmm[0].f[0];
    a = a * g(0x0083EBD0);
    a = a / g(0x0083ED00);
    Ss(0, a);
}

// Quat_FromRotationVector: the quaternion in ecx, the vector in edx
DECOMP_FUNC(002C90C0) {
    decomp::Quat_FromRotationVector(ctx, ctx.ecx, ctx.edx);
    decomp::ReturnCdecl(ctx);
}

// AnglesNormalize180: a in edi, b in esi, out on the stack
DECOMP_FUNC(0029A060) {
    decomp::AnglesNormalize180(ctx, ctx.edi, ctx.esi, ctx.esp + 4);
    decomp::ReturnCdecl(ctx);
}

// Angles2Normalize180: the angles in esi
DECOMP_FUNC(002789F0) {
    decomp::Angles2Normalize180(ctx, ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// Vec2Distance: a in eax, b in ecx; the answer in st0
DECOMP_FUNC(00297800) {
    const double r = decomp::VecDistance(ctx.eax, ctx.ecx, 2);
    x87_push(ctx, r);
    decomp::ReturnCdecl(ctx);
}

// Vec3Distance: a in eax, b in ecx; the answer in st0
DECOMP_FUNC(00297840) {
    const double r = decomp::VecDistance(ctx.eax, ctx.ecx, 3);
    x87_push(ctx, r);
    decomp::ReturnCdecl(ctx);
}

// Plane_PitchAlongYaw: the normal in eax, the yaw on the stack; the answer in xmm0
DECOMP_FUNC(002A4440) {
    decomp::Plane_PitchAlongYaw(ctx, ctx.eax, ctx.esp + 4);
    decomp::ReturnCdecl(ctx);
}

// Quat_ToMat44: out in ecx, the translation in edx (or 0), the quaternion on the stack (removed by the function)
DECOMP_FUNC(002BDC80) {
    decomp::Quat_ToMat44(ctx, ctx.ecx, ctx.edx, Arg(ctx, 0));
    ctx.esp += 8;
}

// Mat44_ToQuatTranslation: the matrix in eax, the translation out in edx (or 0), the quaternion on the stack (removed
// by the function); the answer in eax
DECOMP_FUNC(002AE350) {
    ctx.eax = decomp::Mat44_ToQuatTranslation(ctx, ctx.eax, ctx.edx, ctx.esp + 4);
    ctx.esp += 8;
}

// MatrixToAngles: the angles in eax, the 4x4 matrix in ecx (its rows 16 bytes apart)
DECOMP_FUNC(002A26A0) {
    decomp::MatrixToAngles(ctx, ctx.eax, ctx.ecx, 0x10);
    decomp::ReturnCdecl(ctx);
}

// AxisToAngles: the angles in eax, the axes in ecx (three vectors of three floats)
DECOMP_FUNC(002A27F0) {
    decomp::MatrixToAngles(ctx, ctx.eax, ctx.ecx, 0x0C);
    decomp::ReturnCdecl(ctx);
}

// vectoangles: the vector in esi, the angles out in edi
DECOMP_FUNC(002A0850) {
    decomp::VecToAngles(ctx, ctx.esi, ctx.edi);
    decomp::ReturnCdecl(ctx);
}

// vectoangles_2: the vector in esi, the angles out in edi
DECOMP_FUNC(002A0210) {
    decomp::VecToAngles2(ctx, ctx.esi, ctx.edi);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002A7DA0) {
    decomp::Noise_Init();
    decomp::ReturnCdecl(ctx);
}

// the vector in ecx; the yaw in xmm0
DECOMP_FUNC(002A1830) {
    decomp::vectoyaw(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002A1540) {
    decomp::vectoyaw_2(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the vector in esi; the pitch in xmm0
DECOMP_FUNC(002A0EA0) {
    decomp::vectopitch(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// Com_MemcpyPrefetch: n bytes from src to dst: the source's first 4 KiB touched a cache line at a time, then the
// 32-byte blocks copied from the last one down, then the rest (16, 8, 4, 2 and 1 bytes) forward, as the game's
// copy does it (so overlapping blocks come out as the game's do). eax, ecx and edx as the copy leaves them
void Com_MemcpyPrefetch(uint32_t dst, uint32_t src, int32_t n) {
    X86Context& ctx = *t_ctx;
    ctx.ecx = uint32_t(n);
    if (n == 0) return;
    uint32_t d = dst, s = src;
    uint32_t left = uint32_t(n);
    if (n >= 0x20) {
        for (int32_t off = int32_t((uint32_t(n) & ~31u) - 0x20); off >= 0; off -= 0x20) {
            for (uint32_t i = 0; i < 0x20; i += 8) {
                const uint32_t a = at<uint32_t>(s + uint32_t(off), i);
                const uint32_t b = at<uint32_t>(s + uint32_t(off), i + 4);
                at<uint32_t>(d + uint32_t(off), i) = a;
                at<uint32_t>(d + uint32_t(off), i + 4) = b;
                ctx.eax = a;
            }
        }
        s += uint32_t(n) & ~31u;
        d += uint32_t(n) & ~31u;
        left = uint32_t(n) & 31u;
        ctx.ecx = left;
        ctx.edx = d;
        if (!left) return;
    }
    ctx.edx = d;
    int32_t c = int32_t(left);
    if (c >= 0x10) {
        for (uint32_t i = 0; i < 0x10; i += 4) {
            ctx.eax = at<uint32_t>(s, i);
            at<uint32_t>(d, i) = ctx.eax;
        }
        c -= 0x10, s += 0x10, d += 0x10;
    }
    if (c >= 8) {
        ctx.eax = at<uint32_t>(s, 0);
        at<uint32_t>(d, 0) = ctx.eax;
        ctx.eax = at<uint32_t>(s, 4);
        c -= 8;
        at<uint32_t>(d, 4) = ctx.eax;
        s += 8, d += 8;
    }
    if (c >= 4) {
        ctx.eax = at<uint32_t>(s, 0);
        s += 4, c -= 4;
        at<uint32_t>(d, 0) = ctx.eax;
        d += 4;
    }
    if (c >= 2) {
        ctx.eax = (ctx.eax & 0xFFFF0000u) | at<uint16_t>(s, 0);
        at<uint16_t>(d, 0) = uint16_t(ctx.eax);
        if (c >= 3) {
            ctx.eax = (ctx.eax & ~0xFFu) | at<uint8_t>(s, 2);
            at<uint8_t>(d, 2) = uint8_t(ctx.eax);
        }
    } else if (c >= 1) {
        ctx.eax = (ctx.eax & ~0xFFu) | at<uint8_t>(s, 0);
        at<uint8_t>(d, 0) = uint8_t(ctx.eax);
    }
    ctx.ecx = uint32_t(c);
    ctx.edx = d;
}

// Loc_TranslateString: a localized string's text copied into out: with the translate cvar (0x00929b4c, its integer
// +0x20) set and a name of two characters or more, the string table's text (0x0029d5f0, the name in esi), else the
// name itself; with no text found, a warning (Com_Error 7, 0x008333d4) when the two missing-string cvars (0x0093f804,
// 0x00927b2c) are set and mode is not 1, and the name marked (va 0x00835264) or as it is (va "%s"); mode 1 then
// answers 0 without copying. 1 when copied. ecx and edx as the game leaves them
uint32_t Loc_TranslateString(uint32_t name, uint32_t mode, uint32_t out, uint32_t what) {
    X86Context& ctx = *t_ctx;
    uint32_t text = name;
    const uint32_t cvar = title_global<uint32_t>(0x00929B4C);
    if (cvar) {
        ctx.ecx = at<uint32_t>(cvar, 0x20);
        if (ctx.ecx && at<uint8_t>(name, 0) && at<uint8_t>(name, 1))
            text = CallScratch(0x0029D5F0, {{&X86Context::eax, (cvar & ~0xFFu) | at<uint8_t>(name, 1)},
                                            {&X86Context::esi, name}, {&X86Context::edi, mode}},
                               {});
    }
    if (!text) {
        const uint32_t missing = title_global<uint32_t>(0x0093F804);
        uint32_t format = 0x0082DDD4;  // "%s"
        if (missing && (ctx.ecx = at<uint32_t>(missing, 0x20)) != 0) {
            const uint32_t warn = title_global<uint32_t>(0x00927B2C);
            if (warn && (ctx.ecx = at<uint32_t>(warn, 0x20)) != 0 && mode != 1)
                CallScratch(kComError, {{&X86Context::esi, name}, {&X86Context::edi, mode}}, {7, 0x008333D4, what, name});
            format = 0x00835264;
        }
        text = CallScratch(0x002A93D0, {{&X86Context::esi, name}, {&X86Context::edi, mode}}, {format, name});
        if (mode == 1) return 0;
    }
    ctx.edx = out - text;
    uint8_t c;
    do {
        c = at<uint8_t>(text, 0);
        at<uint8_t>(text + ctx.edx, 0) = c;
        text++;
    } while (c);
    ctx.ecx &= ~0xFFu;
    return 1;
}

// Save_CheckVersion: whether a save's header (edi) is this game's: its first 0x19 characters against the magic
// (0x0082ab00 when 0x0095e7f8 is set, else 0x0082aaf8; the C library's strncmp, called with the game's registers),
// then its version (+0x3c0) against the game's (0x000d0c80); al 1 when both match. eax, ecx and edx as the game's
// compares leave them
uint32_t Save_CheckVersion(uint32_t header) {
    X86Context& ctx = *t_ctx;
    const uint32_t magic = title_global<uint8_t>(0x0095E7F8) ? 0x0082AB00 : 0x0082AAF8;
    const RegArg regs[] = {{&X86Context::edi, header}};
    if (CallScratch(0x001EEAF0, {regs[0]}, {header, magic, 0x19})) return ctx.eax & ~0xFFu;
    const uint32_t version = CallScratch(0x000D0C80, {regs[0]}, {});
    uint32_t p = header + 0x3C0, q = version;
    uint32_t result = 0;
    for (;;) {
        uint8_t a = at<uint8_t>(p, 0), b = at<uint8_t>(q, 0);
        ctx.edx = (ctx.edx & ~0xFFu) | a;
        ctx.ecx = p;
        if (a != b) {
            result = a < b ? 0xFFFFFFFFu : 1u;
            break;
        }
        if (!a) break;
        a = at<uint8_t>(p, 1), b = at<uint8_t>(q, 1);
        ctx.edx = (ctx.edx & ~0xFFu) | a;
        if (a != b) {
            result = a < b ? 0xFFFFFFFFu : 1u;
            break;
        }
        p += 2, q += 2;
        ctx.ecx = p;
        if (!a) break;
    }
    return result ? (result & ~0xFFu) : 1u;
}

// the header in edi; the answer in al
DECOMP_FUNC(0030C240) {
    ctx.eax = decomp::Save_CheckVersion(ctx.edi);
    decomp::ReturnCdecl(ctx);
}

// dst, src and the count on the stack
DECOMP_FUNC(00293AB0) {
    decomp::Com_MemcpyPrefetch(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), int32_t(decomp::Arg(ctx, 2)));
    decomp::ReturnCdecl(ctx);
}

// the name in eax, the mode in edi; out and the warning's subject on the stack; the answer in eax
DECOMP_FUNC(002CA7E0) {
    ctx.eax = decomp::Loc_TranslateString(ctx.eax, ctx.edi, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

void LoadFloat(uint32_t va) {
    X86Context& c = *t_ctx;
    c.xmm[0].u[0] = title_global<uint32_t>(va);
    c.xmm[0].u[1] = c.xmm[0].u[2] = c.xmm[0].u[3] = 0;
}

// the filled allocations: the count and an unused word on the stack (stdcall)
DECOMP_FUNC(001E4520) {
    ctx.eax = decomp::Alloc12Fill(decomp::Arg(ctx, 0), ctx.esp);
    ctx.esp += 12;
}

DECOMP_FUNC(001E4570) {
    ctx.eax = decomp::Alloc24Fill2(decomp::Arg(ctx, 0), ctx.esp);
    ctx.esp += 12;
}

DECOMP_FUNC(001E5920) {
    ctx.eax = decomp::Alloc52Fill(decomp::Arg(ctx, 0), ctx.esp);
    ctx.esp += 12;
}

// the pushes: the array in ecx, the slot's value on the stack (the function pops it)
DECOMP_FUNC(001E47E0) {
    decomp::PushBackWords(ctx.ecx, decomp::Arg(ctx, 0), 3, 0x001E4520, ctx.esp);
    ctx.esp += 8;
}

DECOMP_FUNC(0017BE80) {
    decomp::PushBackWords(ctx.ecx, decomp::Arg(ctx, 0), 6, 0x0017AB70, ctx.esp);
    ctx.esp += 8;
}

DECOMP_FUNC(001E48F0) {
    decomp::PushBackWords(ctx.ecx, decomp::Arg(ctx, 0), 6, 0x001E4570, ctx.esp);
    ctx.esp += 8;
}

DECOMP_FUNC(001E5E30) {
    decomp::Push52(ctx.ecx, decomp::Arg(ctx, 0), ctx.esp);
    ctx.esp += 8;
}

// the value and the name on the stack; the answer in eax
DECOMP_FUNC(00300B30) {
    ctx.eax = decomp::NameMap_Insert(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), ctx.esp);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0018F410) { ScrField_InitInt(ctx, 0x0018F410, 0xF3B8DCE5, kUndefinedInt); }

DECOMP_FUNC(0018F450) { ScrField_IsIntSet(ctx, 0x0018F450, 0xF3B8DCE5, kUndefinedInt); }

DECOMP_FUNC(0018F890) { ScrField_InitInt(ctx, 0x0018F890, 0xCE29C482, kUndefinedInt); }

DECOMP_FUNC(0018F8D0) { ScrField_IsIntSet(ctx, 0x0018F8D0, 0xCE29C482, kUndefinedInt); }

DECOMP_FUNC(0018F970) { ScrField_IsIntSet(ctx, 0x0018F970, 0xD66DCF8C, kUndefinedInt); }

DECOMP_FUNC(0018FA70) { ScrField_InitInt(ctx, 0x0018FA70, 0x03375C37, kUndefinedInt); }

DECOMP_FUNC(0018FAB0) { ScrField_IsIntSet(ctx, 0x0018FAB0, 0x03375C37, kUndefinedInt); }

DECOMP_FUNC(0018FB60) { ScrField_IsFloatSet(ctx, 0x0018FB60, 0x6C663F49); }

DECOMP_FUNC(0018FCD0) { ScrField_IsIntSet(ctx, 0x0018FCD0, 0x026E8E55, kUndefinedInt); }

DECOMP_FUNC(0018FE00) { ScrField_IsIntSet(ctx, 0x0018FE00, 0x8BBE4822, kUndefinedInt); }

DECOMP_FUNC(0018FE60) { ScrField_InitFloat(ctx, 0x0018FE60, 0xAFF9C3B8); }

DECOMP_FUNC(0018FEB0) { ScrField_IsFloatSet(ctx, 0x0018FEB0, 0xAFF9C3B8); }

DECOMP_FUNC(0018FF80) { ScrField_IsIntSet(ctx, 0x0018FF80, 0x0BFD0E20, kUndefinedInt); }

DECOMP_FUNC(00190070) { ScrField_InitInt(ctx, 0x00190070, 0x764918AE, kUndefinedInt2); }

DECOMP_FUNC(00190270) { ScrField_InitInt(ctx, 0x00190270, 0x175567A8, kUndefinedInt2); }

DECOMP_FUNC(00190450) { ScrField_InitInt(ctx, 0x00190450, 0x2266F963, kUndefinedInt); }

DECOMP_FUNC(00190490) { ScrField_IsIntSet(ctx, 0x00190490, 0x2266F963, kUndefinedInt); }

DECOMP_FUNC(00190540) { ScrField_IsFloatSet(ctx, 0x00190540, 0x6C663E5F); }

DECOMP_FUNC(00190610) { ScrField_IsIntSet(ctx, 0x00190610, 0x0FEDDBEA, kUndefinedInt); }

DECOMP_FUNC(001909A0) { ScrField_IsIntSet(ctx, 0x001909A0, 0xB7F3F874, kUndefinedInt2); }

DECOMP_FUNC(00190A40) { ScrField_IsIntSet(ctx, 0x00190A40, 0x460BF109, kUndefinedInt); }

DECOMP_FUNC(00190AD0) { ScrField_IsStringSet(ctx, 0x00190AD0, 0x0C4D3FA0); }

DECOMP_FUNC(00190DD0) { ScrField_InitInt(ctx, 0x00190DD0, 0x0CCEE5C1, kUndefinedInt2); }

DECOMP_FUNC(00191230) { ScrField_IsIntSet(ctx, 0x00191230, 0x05A82FED, kUndefinedInt); }

DECOMP_FUNC(001917A0) { ScrField_IsStringSet(ctx, 0x001917A0, 0xE5D3774F); }

DECOMP_FUNC(00191920) { ScrField_InitFloat(ctx, 0x00191920, 0x01757A0E); }

DECOMP_FUNC(00191A30) { ScrField_IsStringSet(ctx, 0x00191A30, 0x9C1519AC); }

DECOMP_FUNC(00191B70) { ScrField_IsIntSet(ctx, 0x00191B70, 0xBF9DC6E4, kUndefinedInt); }

DECOMP_FUNC(00191C10) { ScrField_IsIntSet(ctx, 0x00191C10, 0xDD7E1820, kUndefinedInt); }

DECOMP_FUNC(00191D10) { ScrField_InitInt(ctx, 0x00191D10, 0xBFC60F36, kUndefinedInt2); }

DECOMP_FUNC(00191E80) { ScrField_IsStringSet(ctx, 0x00191E80, 0x210B183C); }

DECOMP_FUNC(00191F20) { ScrField_IsIntSet(ctx, 0x00191F20, 0x7FA1FC35, kUndefinedInt); }

DECOMP_FUNC(001920E0) { ScrField_IsIntSet(ctx, 0x001920E0, 0x77123D19, kUndefinedInt); }

DECOMP_FUNC(001923A0) { ScrField_InitFloat(ctx, 0x001923A0, 0xB3845CC4); }

DECOMP_FUNC(001925B0) { ScrField_InitString(ctx, 0x001925B0, 0xEC0B8919, 0x00458DA0); }

DECOMP_FUNC(001925E0) { ScrField_IsStringSet(ctx, 0x001925E0, 0xEC0B8919); }

DECOMP_FUNC(001927C0) { ScrField_IsFloatSet(ctx, 0x001927C0, 0x14264808); }

DECOMP_FUNC(00192B50) { ScrField_IsStringSet(ctx, 0x00192B50, 0x83048760); }

DECOMP_FUNC(00192BF0) { ScrField_IsIntSet(ctx, 0x00192BF0, 0x4B1FAFE5, kUndefinedInt); }

DECOMP_FUNC(00192C90) { ScrField_IsIntSet(ctx, 0x00192C90, 0xBE5F9A9F, kUndefinedInt); }

DECOMP_FUNC(00194180) { ScrField_IsIntSet(ctx, 0x00194180, 0x60A41C54, kUndefinedInt); }

DECOMP_FUNC(00194220) { ScrField_IsIntSet(ctx, 0x00194220, 0xE5F891D2, kUndefinedInt); }

DECOMP_FUNC(00194280) { ScrField_InitInt(ctx, 0x00194280, 0x810BB259, kUndefinedInt); }

DECOMP_FUNC(001942C0) { ScrField_IsIntSet(ctx, 0x001942C0, 0x810BB259, kUndefinedInt); }

DECOMP_FUNC(00194490) { ScrField_IsStringSet(ctx, 0x00194490, 0xBF1ECAAA); }

DECOMP_FUNC(00194530) { ScrField_IsIntSet(ctx, 0x00194530, 0x629AFC27, kUndefinedInt); }

DECOMP_FUNC(00194680) { ScrField_IsFloatSet(ctx, 0x00194680, 0xC8B638D8); }

DECOMP_FUNC(00194750) { ScrField_IsIntSet(ctx, 0x00194750, 0x227464A0, kUndefinedInt); }

DECOMP_FUNC(001947B0) { ScrField_InitInt(ctx, 0x001947B0, 0xAA35A0B5, kUndefinedInt); }

DECOMP_FUNC(00194930) { ScrField_IsIntSet(ctx, 0x00194930, 0x0E22C955, kUndefinedInt); }

DECOMP_FUNC(00194C50) { ScrField_IsIntSet(ctx, 0x00194C50, 0x95B9EDC3, kUndefinedInt); }

DECOMP_FUNC(00194E20) { ScrField_IsIntSet(ctx, 0x00194E20, 0x77123C0F, kUndefinedInt); }

DECOMP_FUNC(00194ED0) { ScrField_IsFloatSet(ctx, 0x00194ED0, 0x6A80EC39); }

DECOMP_FUNC(00195040) { ScrField_IsIntSet(ctx, 0x00195040, 0xD4133AF2, kUndefinedInt); }

DECOMP_FUNC(001950A0) { ScrField_InitByte(ctx, 0x001950A0, 0xBE944753); }

DECOMP_FUNC(001951F0) { ScrField_InitInt(ctx, 0x001951F0, 0x2861269A, kUndefinedInt); }

DECOMP_FUNC(00195230) { ScrField_IsIntSet(ctx, 0x00195230, 0x2861269A, kUndefinedInt); }

DECOMP_FUNC(001955D0) { ScrField_IsIntSet(ctx, 0x001955D0, 0xEE885A52, kUndefinedInt); }

DECOMP_FUNC(00195780) { ScrField_IsStringSet(ctx, 0x00195780, 0x9F19950C); }

DECOMP_FUNC(001958B0) { ScrField_IsStringSet(ctx, 0x001958B0, 0xEC05B8E0); }

DECOMP_FUNC(001959E0) { ScrField_IsIntSet(ctx, 0x001959E0, 0x8CB5047A, kUndefinedInt2); }

DECOMP_FUNC(00195A80) { ScrField_IsIntSet(ctx, 0x00195A80, 0x0F865995, kUndefinedInt); }

DECOMP_FUNC(00196060) { ScrField_InitInt(ctx, 0x00196060, 0x1DE0C645, kUndefinedInt2); }

DECOMP_FUNC(00196360) { ScrField_IsIntSet(ctx, 0x00196360, 0x7B1E85BA, kUndefinedInt); }

DECOMP_FUNC(001963F0) { ScrField_IsStringSet(ctx, 0x001963F0, 0xA1763CC1); }

DECOMP_FUNC(00196740) { ScrField_InitInt(ctx, 0x00196740, 0x16246D58, kUndefinedInt); }

DECOMP_FUNC(00196780) { ScrField_IsIntSet(ctx, 0x00196780, 0x16246D58, kUndefinedInt); }

DECOMP_FUNC(00196830) { ScrField_IsFloatSet(ctx, 0x00196830, 0x66DB43F0); }

DECOMP_FUNC(00196C70) { ScrField_InitFloat(ctx, 0x00196C70, 0x6937C3B9); }

DECOMP_FUNC(00196CC0) { ScrField_IsFloatSet(ctx, 0x00196CC0, 0x6937C3B9); }

DECOMP_FUNC(00196E70) { ScrField_IsIntSet(ctx, 0x00196E70, 0x599FDCF6, kUndefinedInt); }

DECOMP_FUNC(00196F80) { ScrField_InitInt(ctx, 0x00196F80, 0xBB50E708, kUndefinedInt2); }

DECOMP_FUNC(00197470) { ScrField_InitByte(ctx, 0x00197470, 0x80BDB846); }

DECOMP_FUNC(00197550) { ScrField_IsStringSet(ctx, 0x00197550, 0xEC02FC10); }

DECOMP_FUNC(001975F0) { ScrField_IsIntSet(ctx, 0x001975F0, 0x4C5A47B9, kUndefinedInt); }

DECOMP_FUNC(00197930) { ScrField_IsIntSet(ctx, 0x00197930, 0xEC5D0F65, kUndefinedInt); }

DECOMP_FUNC(001979D0) { ScrField_IsIntSet(ctx, 0x001979D0, 0xAD8F34A0, kUndefinedInt); }

DECOMP_FUNC(001A3E30) { ScrField_InitZero(ctx, 0x001A3E30, 0x66A44409); }

DECOMP_FUNC(001A3F10) { ScrField_IsTrue(ctx, 0x001A3F10, 0xAEB1527D); }

DECOMP_FUNC(001A3FB0) { ScrField_IsTrue(ctx, 0x001A3FB0, 0x66973BEE); }

DECOMP_FUNC(001A4050) { ScrField_IsTrue(ctx, 0x001A4050, 0x93348A05); }

DECOMP_FUNC(001A40F0) { ScrField_IsTrue(ctx, 0x001A40F0, 0xB1812439); }

DECOMP_FUNC(001A4190) { ScrField_IsTrue(ctx, 0x001A4190, 0x3D130364); }

DECOMP_FUNC(001A42C0) { ScrField_InitZero(ctx, 0x001A42C0, 0x682EA6E9); }

DECOMP_FUNC(001A43A0) { ScrField_IsTrue(ctx, 0x001A43A0, 0x9A7145F5); }

DECOMP_FUNC(001A44E0) { ScrField_IsTrue(ctx, 0x001A44E0, 0x9DC74345); }

// Pak_CountActiveSlots: the stream memory slots in use (StreamMem_CountUsed 0x0028d480 of the slot mask at +0x54,
// over the stream memory 0x0095f62c) summed over the pak's zone records (list at +0x368, its head node +0x36c) whose
// priority (Zone_UpdatePriority 0x0028c870 of the record's memory context +0x78, found by its id +0x74 with
// MemContext_FindById over 0x0095f638 the first time) is not 0x0083eafc; the walk stops at a record with no next.
// The calls go at the game's esp
uint32_t Pak_CountActiveSlots(X86Context& ctx, uint32_t pak, uint32_t esp0) {
    at<uint32_t>(esp0, -4) = ctx.ebx;  // its pushes
    at<uint32_t>(esp0, -8) = ctx.ebp;
    at<uint32_t>(esp0, -12) = ctx.esi;
    uint32_t node = at<uint32_t>(pak, 0x368);
    uint32_t next = node ? at<uint32_t>(node, 0) : 0;
    uint32_t total = 0;
    if (node == pak + 0x36C || next == 0) return 0;
    at<uint32_t>(esp0, -16) = ctx.edi;
    const uint32_t entry = ctx.esp;
    const uint32_t saved[4] = {ctx.ebx, ctx.ebp, ctx.esi, ctx.edi};
    ctx.esp = esp0 - 16;
    for (;;) {
        ctx.ebx = next, ctx.ebp = total, ctx.esi = node;  // the game's registers at its calls
        if (at<uint32_t>(node, 0x78) == 0)
            at<uint32_t>(node, 0x78) = CallScratch(0x0028E550, {{&X86Context::eax, at<uint32_t>(node, 0x74)},
                                                                {&X86Context::ecx, title_global<uint32_t>(0x0095F638)}},
                                                   {at<uint32_t>(node, 0x74)});
        kernel::W32(esp0 - 24, 0x0028E079);  // the return address the game's call leaves there (below its argument)
        CallScratch(0x0028C870, {{&X86Context::ecx, at<uint32_t>(node, 0x78)}}, {});
        kernel::W32(esp0 - 20, 0x0028E084);  // the return address the game's call leaves there
        const float priority = ctx.xmm[0].f[0];
        if (!(priority == g(0x0083EAFC))) {  // lahf: all but equal (a NaN counts)
            ctx.edi = node + 0x54;
            total += CallScratch(0x0028D480, {{&X86Context::ecx, title_global<uint32_t>(0x0095F62C)}}, {});
            kernel::W32(esp0 - 20, 0x0028E09F);
        }
        node = next;
        next = at<uint32_t>(next, 0);
        if (next == 0) break;
    }
    ctx.esp = entry;
    ctx.ebx = saved[0], ctx.ebp = saved[1], ctx.esi = saved[2], ctx.edi = saved[3];
    return total;
}

// the memory context in ecx; the tag and the size on the stack (removed by the function)
DECOMP_FUNC(0028C0F0) {
    ctx.eax = decomp::MemContext_Alloc_r(ctx, ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), ctx.esp);
    ctx.esp += 12;
}

// the memory context in ecx, the block on the stack (removed by the function)
DECOMP_FUNC(0028BFC0) {
    decomp::MemContext_Free_r(ctx, ctx.ecx, decomp::Arg(ctx, 0), ctx.esp);
    ctx.esp += 8;
}

// the pak in eax
DECOMP_FUNC(0028E040) {
    ctx.eax = decomp::Pak_CountActiveSlots(ctx, ctx.eax, ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// Pak_FindZoneToUnload: the pak in eax
DECOMP_FUNC(0028E3E0) {
    ctx.eax = decomp::Pak_FindZoneToUnload(ctx, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

void LoadBits_Progress(X86Context& c, uint32_t bits);

// the pak in ebx; the zone in eax
DECOMP_FUNC(0028E460) {
    ctx.eax = decomp::Pak_FindNextZoneToLoad(ctx, ctx.ebx);
    decomp::ReturnCdecl(ctx);
}

// the pak and the zone id on the stack, removed by the function
DECOMP_FUNC(00290FE0) {
    decomp::Pak_SetCellMeshesForZone(ctx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), 1);
    ctx.esp += 4 + 8;
}

DECOMP_FUNC(00291090) {
    decomp::Pak_SetCellMeshesForZone(ctx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), 0);
    ctx.esp += 4 + 8;
}

// the pak in edx
DECOMP_FUNC(0028E180) {
    decomp::Pak_UpdateLoadProgress(ctx, ctx.edx, ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// Pak_AssignZoneIdsByName: for each name of the zone manager's list (+0x368, ended at +0x36c; walked while a node
// has a next one: its id +0x74, its name +8), every zone (the vector at +0x10 of the manager's +0x18 record) whose
// name (+8) holds it gets that id (+0x28) and its use count (+0x2c) made 1 when it was 0
void Pak_AssignZoneIdsByName(uint32_t mgr, uint32_t entry) {
    X86Context& ctx = *t_ctx;
    uint32_t node = at<uint32_t>(mgr, 0x368);
    uint32_t next = node ? at<uint32_t>(node, 0) : 0;
    if (node == mgr + 0x36C) next = 0, node = 0;
    ctx.ecx = next;
    ctx.edx = mgr + 0x36C;
    ctx.eax = node;
    at<uint32_t>(entry - 4, 0) = next;
    if (!next) return;
    GameEsp game(entry - 0x14);
    for (;;) {
        const uint32_t id = at<uint32_t>(node, 0x74);
        const uint32_t name = node + 8;
        for (uint32_t i = 0; i < at<uint32_t>(at<uint32_t>(mgr, 0x18), 0x10); i++) {
            const uint32_t vec = at<uint32_t>(mgr, 0x18);
            const uint32_t zone = at<uint32_t>(at<uint32_t>(vec, 0x14), (i < at<uint32_t>(vec, 0x10) ? i : 0) * 4);
            if (!CallScratch(0x001EFB10, {{&X86Context::eax, at<uint32_t>(zone, 8)}, {&X86Context::ecx, zone},
                                          {&X86Context::ebx, id}, {&X86Context::ebp, name}, {&X86Context::esi, i}},
                             {at<uint32_t>(zone, 8), name}))
                continue;
            at<uint32_t>(zone, 0x28) = id;
            // edx as the game leaves it (the next strstr only writes its low bytes): the old use count, or the
            // vector's data when that count was 0
            ctx.edx = at<uint32_t>(zone, 0x2C);
            if (!ctx.edx) {
                ctx.edx = at<uint32_t>(vec, 0x14);
                at<uint32_t>(zone, 0x2C) += 1;
            }
        }
        const uint32_t vec = at<uint32_t>(mgr, 0x18);
        ctx.ecx = at<uint32_t>(vec, 0x10);
        ctx.eax = vec + 0x10;
        node = at<uint32_t>(entry - 4, 0);
        next = at<uint32_t>(node, 0);
        at<uint32_t>(entry - 4, 0) = next;
        ctx.eax = node, ctx.ecx = next;
        if (!next) return;
    }
}

// the zone manager in edi
DECOMP_FUNC(0028CB00) {
    decomp::Pak_AssignZoneIdsByName(ctx.edi, ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// Msg_EmptyUnused_2AA840 (002AA840)
void Msg_EmptyUnused_2AA840(X86Context& c) {
    return Ret(c);
}

// Msg_EmptyUnused_2AA850 (002AA850)
void Msg_EmptyUnused_2AA850(X86Context& c) {
    return Ret(c);
}

// Msg_EmptyUnused_2AA860 (002AA860)
void Msg_EmptyUnused_2AA860(X86Context& c) {
    return Ret(c);
}

DECOMP_FUNC(002AA840) { decomp::Msg_EmptyUnused_2AA840(ctx); }

DECOMP_FUNC(002AA850) { decomp::Msg_EmptyUnused_2AA850(ctx); }

DECOMP_FUNC(002AA860) { decomp::Msg_EmptyUnused_2AA860(ctx); }

// st(i) of the x87 stack
inline double& ST_a3_r12(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }

// lahf after ucomiss a, b (or fucomip with st0 a, st(i) b): ah from the compare's flags (zf 0x40, pf 4, cf 1;
// bit 1 is always set, sf and af clear)
inline uint32_t LahfOf_a3_r12(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}

// the parity flag: set when the low byte of a result has an even number of bits set
inline bool EvenParity_a3_r12(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}

// QuatMultiply (002942F0): the quaternion product of eax and ecx stored at edx (in: EAX, ECX, EDX)
void QuatMultiply(X86Context& c) {
    LoadSS(c, 0, R32(c.eax + 0xCu));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.ecx);
    LoadSS(c, 1, R32(c.eax + 0x4u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx + 0x8u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.ecx + 0xCu));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.eax + 0x8u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];
    W32(c.edx, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax + 0xCu));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.ecx + 0x4u);
    LoadSS(c, 1, R32(c.eax));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx + 0x8u);
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.eax + 0x8u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.ecx + 0xCu));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    W32(c.edx + 0x4u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.ecx + 0x4u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.eax);
    LoadSS(c, 1, R32(c.eax + 0xCu));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx + 0x8u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.ecx));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.ecx + 0xCu));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x8u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    W32(c.edx + 0x8u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax + 0xCu));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.ecx + 0xCu);
    LoadSS(c, 1, R32(c.ecx));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax);
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.ecx + 0x4u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.eax + 0x8u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ecx + 0x8u);
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];
    W32(c.edx + 0xCu, c.xmm[0].u[0]);
    return Ret(c);
}

DECOMP_FUNC(002942F0) { decomp::QuatMultiply(ctx); }

// Msg_ClearField10 (002AA7F0): the word at eax+0x10 cleared (in: EAX)
void Msg_ClearField10(X86Context& c) {
    W32(c.eax + 0x10u, 0x0u);
    return Ret(c);
}

DECOMP_FUNC(002AA7F0) { decomp::Msg_ClearField10(ctx); }

// ScrField_h41a569d7
DECOMP_FUNC(0018F330) { ScrField_InitFloat(ctx, 0x0018F330, 0x41A569D7); }

// ScrField_h41a569d7_IsDefined
DECOMP_FUNC(0018F380) { ScrField_IsFloatSet(ctx, 0x0018F380, 0x41A569D7); }

// ScrField_script_start
DECOMP_FUNC(0018F4B0) { ScrField_InitInt(ctx, 0x0018F4B0, 0x8109A0A9, kUndefinedInt); }

// ScrField_script_start_IsDefined
DECOMP_FUNC(0018F4F0) { ScrField_IsIntSet(ctx, 0x0018F4F0, 0x8109A0A9, kUndefinedInt); }

// ScrField_h552cfcab
DECOMP_FUNC(0018F550) { ScrField_InitByte(ctx, 0x0018F550, 0x552CFCAB); }

// ScrField_h7bc62f6e
DECOMP_FUNC(0018F6B0) { ScrField_InitInt(ctx, 0x0018F6B0, 0x7BC62F6E, kUndefinedInt2); }

// ScrField_h7bc62f6e_IsDefined
DECOMP_FUNC(0018F6F0) { ScrField_IsIntSet(ctx, 0x0018F6F0, 0x7BC62F6E, kUndefinedInt2); }

// ScrField_script_vehiclegroup
DECOMP_FUNC(0018F750) { ScrField_InitInt(ctx, 0x0018F750, 0xC6C08C3F, kUndefinedInt); }

// ScrField_script_vehiclegroup_IsDefined
DECOMP_FUNC(0018F790) { ScrField_IsIntSet(ctx, 0x0018F790, 0xC6C08C3F, kUndefinedInt); }

// ScrField_chain_pos
DECOMP_FUNC(0018F7F0) { ScrField_InitInt(ctx, 0x0018F7F0, 0x94CE2DCB, kUndefinedInt); }

// ScrField_chain_pos_IsDefined
DECOMP_FUNC(0018F830) { ScrField_IsIntSet(ctx, 0x0018F830, 0x94CE2DCB, kUndefinedInt); }

// ScrField_drophealth
DECOMP_FUNC(0018F930) { ScrField_InitInt(ctx, 0x0018F930, 0xD66DCF8C, kUndefinedInt); }

// ScrField_h60d7df22
DECOMP_FUNC(0018F9D0) { ScrField_InitInt(ctx, 0x0018F9D0, 0x60D7DF22, kUndefinedInt); }

// ScrField_h60d7df22_IsDefined
DECOMP_FUNC(0018FA10) { ScrField_IsIntSet(ctx, 0x0018FA10, 0x60D7DF22, kUndefinedInt); }

// ScrField_script_delay_max
DECOMP_FUNC(0018FB10) { ScrField_InitFloat(ctx, 0x0018FB10, 0x6C663F49); }

// ScrField_hb5ef42c3
DECOMP_FUNC(0018FBF0) { ScrField_InitInt(ctx, 0x0018FBF0, 0xB5EF42C3, kUndefinedInt); }

// ScrField_hb5ef42c3_IsDefined
DECOMP_FUNC(0018FC30) { ScrField_IsIntSet(ctx, 0x0018FC30, 0xB5EF42C3, kUndefinedInt); }

// ScrField_script_battle
DECOMP_FUNC(0018FC90) { ScrField_InitInt(ctx, 0x0018FC90, 0x026E8E55, kUndefinedInt); }

// ScrField_script_animname
DECOMP_FUNC(0018FD30) { ScrField_InitString(ctx, 0x0018FD30, 0x41A849D7, 0x00458DA0); }

// ScrField_script_animname_IsDefined
DECOMP_FUNC(0018FD60) { ScrField_IsStringSet(ctx, 0x0018FD60, 0x41A849D7); }

// ScrField_script_fallback
DECOMP_FUNC(0018FDC0) { ScrField_InitInt(ctx, 0x0018FDC0, 0x8BBE4822, kUndefinedInt); }

// ScrField_h0bfd0e20
DECOMP_FUNC(0018FF40) { ScrField_InitInt(ctx, 0x0018FF40, 0x0BFD0E20, kUndefinedInt); }

// ScrField_h17138232
DECOMP_FUNC(0018FFE0) { ScrField_InitString(ctx, 0x0018FFE0, 0x17138232, 0x00458DA0); }

// ScrField_h17138232_IsDefined
DECOMP_FUNC(00190010) { ScrField_IsStringSet(ctx, 0x00190010, 0x17138232); }

// ScrField_anim_alertness_IsDefined
DECOMP_FUNC(001900B0) { ScrField_IsIntSet(ctx, 0x001900B0, 0x764918AE, kUndefinedInt2); }

// ScrField_he057503b
DECOMP_FUNC(00190110) { ScrField_InitZero(ctx, 0x00190110, 0xE057503B); }

// ScrField_ha066a2f6
DECOMP_FUNC(00190150) { ScrField_InitString(ctx, 0x00190150, 0xA066A2F6, 0x00458DA0); }

// ScrField_ha066a2f6_IsDefined
DECOMP_FUNC(00190180) { ScrField_IsStringSet(ctx, 0x00190180, 0xA066A2F6); }

// ScrField_script_chain
DECOMP_FUNC(001901E0) { ScrField_InitString(ctx, 0x001901E0, 0x8007A3D3, 0x00458DA0); }

// ScrField_script_chain_IsDefined
DECOMP_FUNC(00190210) { ScrField_IsStringSet(ctx, 0x00190210, 0x8007A3D3); }

// ScrField_anim_special_IsDefined
DECOMP_FUNC(001902B0) { ScrField_IsIntSet(ctx, 0x001902B0, 0x175567A8, kUndefinedInt2); }

// ScrField_hac91e5fb
DECOMP_FUNC(00190310) { ScrField_InitInt(ctx, 0x00190310, 0xAC91E5FB, kUndefinedInt); }

// ScrField_hac91e5fb_IsDefined
DECOMP_FUNC(00190350) { ScrField_IsIntSet(ctx, 0x00190350, 0xAC91E5FB, kUndefinedInt); }

// ScrField_hb5ea7cdf
DECOMP_FUNC(001903B0) { ScrField_InitInt(ctx, 0x001903B0, 0xB5EA7CDF, kUndefinedInt); }

// ScrField_hb5ea7cdf_IsDefined
DECOMP_FUNC(001903F0) { ScrField_IsIntSet(ctx, 0x001903F0, 0xB5EA7CDF, kUndefinedInt); }

// ScrField_script_delay_min
DECOMP_FUNC(001904F0) { ScrField_InitFloat(ctx, 0x001904F0, 0x6C663E5F); }

// ScrField_h0feddbea
DECOMP_FUNC(001905D0) { ScrField_InitInt(ctx, 0x001905D0, 0x0FEDDBEA, kUndefinedInt); }

// ScrField_script_tree
DECOMP_FUNC(00190670) { ScrField_InitString(ctx, 0x00190670, 0xEC0BD591, 0x00458DA0); }

// ScrField_script_tree_IsDefined
DECOMP_FUNC(001906A0) { ScrField_IsStringSet(ctx, 0x001906A0, 0xEC0BD591); }

// ScrField_script_sound
DECOMP_FUNC(00190700) { ScrField_InitString(ctx, 0x00190700, 0x81047339, 0x00458DA0); }

// ScrField_script_sound_IsDefined
DECOMP_FUNC(00190730) { ScrField_IsStringSet(ctx, 0x00190730, 0x81047339); }

// ScrField_h0aedcb08
DECOMP_FUNC(00190790) { ScrField_InitString(ctx, 0x00190790, 0x0AEDCB08, 0x00458DA0); }

// ScrField_h0aedcb08_IsDefined
DECOMP_FUNC(001907C0) { ScrField_IsStringSet(ctx, 0x001907C0, 0x0AEDCB08); }

// ScrField_hcaeba6a6
DECOMP_FUNC(00190820) { ScrField_InitInt(ctx, 0x00190820, 0xCAEBA6A6, kUndefinedInt2); }

// ScrField_hcaeba6a6_IsDefined
DECOMP_FUNC(00190860) { ScrField_IsIntSet(ctx, 0x00190860, 0xCAEBA6A6, kUndefinedInt2); }

// ScrField_h3fd9be84
DECOMP_FUNC(001908C0) { ScrField_InitInt(ctx, 0x001908C0, 0x3FD9BE84, kUndefinedInt2); }

// ScrField_h3fd9be84_IsDefined
DECOMP_FUNC(00190900) { ScrField_IsIntSet(ctx, 0x00190900, 0x3FD9BE84, kUndefinedInt2); }

// ScrField_wounded_anim
DECOMP_FUNC(00190960) { ScrField_InitInt(ctx, 0x00190960, 0xB7F3F874, kUndefinedInt2); }

// ScrField_script_killspawner
DECOMP_FUNC(00190A00) { ScrField_InitInt(ctx, 0x00190A00, 0x460BF109, kUndefinedInt); }

// ScrField_h0c4d3fa0
DECOMP_FUNC(00190AA0) { ScrField_InitString(ctx, 0x00190AA0, 0x0C4D3FA0, 0x00458DA0); }

// ScrField_h3bfcf651
DECOMP_FUNC(00190B30) { ScrField_InitString(ctx, 0x00190B30, 0x3BFCF651, 0x00458DA0); }

// ScrField_h3bfcf651_IsDefined
DECOMP_FUNC(00190B60) { ScrField_IsStringSet(ctx, 0x00190B60, 0x3BFCF651); }

// ScrField_h33197128
DECOMP_FUNC(00190BC0) { ScrField_InitString(ctx, 0x00190BC0, 0x33197128, 0x00458DA0); }

// ScrField_h33197128_IsDefined
DECOMP_FUNC(00190BF0) { ScrField_IsStringSet(ctx, 0x00190BF0, 0x33197128); }

// ScrField_h1666e7cf
DECOMP_FUNC(00190C50) { ScrField_InitFloat(ctx, 0x00190C50, 0x1666E7CF); }

// ScrField_h1666e7cf_IsDefined
DECOMP_FUNC(00190CA0) { ScrField_IsFloatSet(ctx, 0x00190CA0, 0x1666E7CF); }

// ScrField_h1aa720d8
DECOMP_FUNC(00190D30) { ScrField_InitInt(ctx, 0x00190D30, 0x1AA720D8, kUndefinedInt); }

// ScrField_h1aa720d8_IsDefined
DECOMP_FUNC(00190D70) { ScrField_IsIntSet(ctx, 0x00190D70, 0x1AA720D8, kUndefinedInt); }

// ScrField_anim_movement_IsDefined
DECOMP_FUNC(00190E10) { ScrField_IsIntSet(ctx, 0x00190E10, 0x0CCEE5C1, kUndefinedInt2); }

// ScrField_script_delay
DECOMP_FUNC(00190E70) { ScrField_InitFloat(ctx, 0x00190E70, 0x807116C4); }

// ScrField_script_delay_IsDefined
DECOMP_FUNC(00190EC0) { ScrField_IsFloatSet(ctx, 0x00190EC0, 0x807116C4); }

// ScrField_h838d6a89
DECOMP_FUNC(00190F50) { ScrField_InitFloat(ctx, 0x00190F50, 0x838D6A89); }

// ScrField_h838d6a89_IsDefined
DECOMP_FUNC(00190FA0) { ScrField_IsFloatSet(ctx, 0x00190FA0, 0x838D6A89); }

// ScrField_h75f8caea
DECOMP_FUNC(00191030) { ScrField_InitString(ctx, 0x00191030, 0x75F8CAEA, 0x00458DA0); }

// ScrField_h75f8caea_IsDefined
DECOMP_FUNC(00191060) { ScrField_IsStringSet(ctx, 0x00191060, 0x75F8CAEA); }

// ScrField_h22950d34
DECOMP_FUNC(001910C0) { ScrField_InitString(ctx, 0x001910C0, 0x22950D34, 0x00458DA0); }

// ScrField_h22950d34_IsDefined
DECOMP_FUNC(001910F0) { ScrField_IsStringSet(ctx, 0x001910F0, 0x22950D34); }

// ScrField_h6067ece3
DECOMP_FUNC(00191150) { ScrField_InitInt(ctx, 0x00191150, 0x6067ECE3, kUndefinedInt); }

// ScrField_h6067ece3_IsDefined
DECOMP_FUNC(00191190) { ScrField_IsIntSet(ctx, 0x00191190, 0x6067ECE3, kUndefinedInt); }

// ScrField_h05a82fed
DECOMP_FUNC(001911F0) { ScrField_InitInt(ctx, 0x001911F0, 0x05A82FED, kUndefinedInt); }

// ScrField_hec299128
DECOMP_FUNC(00191290) { ScrField_InitByte(ctx, 0x00191290, 0xEC299128); }

// ScrField_h02d62a20
DECOMP_FUNC(00191340) { ScrField_InitInt(ctx, 0x00191340, 0x02D62A20, kUndefinedInt); }

// ScrField_h02d62a20_IsDefined
DECOMP_FUNC(00191380) { ScrField_IsIntSet(ctx, 0x00191380, 0x02D62A20, kUndefinedInt); }

// ScrField_h7599373d
DECOMP_FUNC(001913E0) { ScrField_InitInt(ctx, 0x001913E0, 0x7599373D, kUndefinedInt); }

// ScrField_h7599373d_IsDefined
DECOMP_FUNC(00191420) { ScrField_IsIntSet(ctx, 0x00191420, 0x7599373D, kUndefinedInt); }

// ScrField_weaponinfo
DECOMP_FUNC(00191480) { ScrField_InitString(ctx, 0x00191480, 0xD8DBB2BB, 0x00458DA0); }

// ScrField_weaponinfo_IsDefined
DECOMP_FUNC(001914B0) { ScrField_IsStringSet(ctx, 0x001914B0, 0xD8DBB2BB); }

// ScrField_script_animation
DECOMP_FUNC(00191510) { ScrField_InitString(ctx, 0x00191510, 0x35F3ABC6, 0x00458DA0); }

// ScrField_script_animation_IsDefined
DECOMP_FUNC(00191540) { ScrField_IsStringSet(ctx, 0x00191540, 0x35F3ABC6); }

// ScrField_hd82f7174
DECOMP_FUNC(001915A0) { ScrField_InitInt(ctx, 0x001915A0, 0xD82F7174, kUndefinedInt2); }

// ScrField_hd82f7174_IsDefined
DECOMP_FUNC(001915E0) { ScrField_IsIntSet(ctx, 0x001915E0, 0xD82F7174, kUndefinedInt2); }

// ScrField_h33a4ea6c
DECOMP_FUNC(00191640) { ScrField_InitInt(ctx, 0x00191640, 0x33A4EA6C, kUndefinedInt); }

// ScrField_h33a4ea6c_IsDefined
DECOMP_FUNC(00191680) { ScrField_IsIntSet(ctx, 0x00191680, 0x33A4EA6C, kUndefinedInt); }

// ScrField_h16e6cf7e
DECOMP_FUNC(001916E0) { ScrField_InitString(ctx, 0x001916E0, 0x16E6CF7E, 0x00458DA0); }

// ScrField_h16e6cf7e_IsDefined
DECOMP_FUNC(00191710) { ScrField_IsStringSet(ctx, 0x00191710, 0x16E6CF7E); }

// ScrField_he5d3774f
DECOMP_FUNC(00191770) { ScrField_InitString(ctx, 0x00191770, 0xE5D3774F, 0x00458DA0); }

// ScrField_h01757a0e_IsDefined
DECOMP_FUNC(00191970) { ScrField_IsFloatSet(ctx, 0x00191970, 0x01757A0E); }

// ScrField_ambient
DECOMP_FUNC(00191A00) { ScrField_InitString(ctx, 0x00191A00, 0x9C1519AC, 0x00458DA0); }

// ScrField_script_linked
DECOMP_FUNC(00191A90) { ScrField_InitInt(ctx, 0x00191A90, 0x1EE3F374, kUndefinedInt); }

// ScrField_script_linked_IsDefined
DECOMP_FUNC(00191AD0) { ScrField_IsIntSet(ctx, 0x00191AD0, 0x1EE3F374, kUndefinedInt); }

// ScrField_script_explode
DECOMP_FUNC(00191B30) { ScrField_InitInt(ctx, 0x00191B30, 0xBF9DC6E4, kUndefinedInt); }

// ScrField_hdd7e1820
DECOMP_FUNC(00191BD0) { ScrField_InitInt(ctx, 0x00191BD0, 0xDD7E1820, kUndefinedInt); }

// ScrField_hf56955a1
DECOMP_FUNC(00191C70) { ScrField_InitInt(ctx, 0x00191C70, 0xF56955A1, kUndefinedInt); }

// ScrField_hf56955a1_IsDefined
DECOMP_FUNC(00191CB0) { ScrField_IsIntSet(ctx, 0x00191CB0, 0xF56955A1, kUndefinedInt); }

// ScrField_anim_idleset_IsDefined
DECOMP_FUNC(00191D50) { ScrField_IsIntSet(ctx, 0x00191D50, 0xBFC60F36, kUndefinedInt2); }

// ScrField_h80658b23
DECOMP_FUNC(00191DB0) { ScrField_InitInt(ctx, 0x00191DB0, 0x80658B23, kUndefinedInt); }

// ScrField_h80658b23_IsDefined
DECOMP_FUNC(00191DF0) { ScrField_IsIntSet(ctx, 0x00191DF0, 0x80658B23, kUndefinedInt); }

// ScrField_h210b183c
DECOMP_FUNC(00191E50) { ScrField_InitString(ctx, 0x00191E50, 0x210B183C, 0x00458DA0); }

// ScrField_h7fa1fc35
DECOMP_FUNC(00191EE0) { ScrField_InitInt(ctx, 0x00191EE0, 0x7FA1FC35, kUndefinedInt); }

// ScrField_h7c52ac8e
DECOMP_FUNC(00191F80) { ScrField_InitString(ctx, 0x00191F80, 0x7C52AC8E, 0x00458DA0); }

// ScrField_h7c52ac8e_IsDefined
DECOMP_FUNC(00191FB0) { ScrField_IsStringSet(ctx, 0x00191FB0, 0x7C52AC8E); }

// ScrField_ha3d681e3
DECOMP_FUNC(00192010) { ScrField_InitString(ctx, 0x00192010, 0xA3D681E3, 0x00458DA0); }

// ScrField_ha3d681e3_IsDefined
DECOMP_FUNC(00192040) { ScrField_IsStringSet(ctx, 0x00192040, 0xA3D681E3); }

// ScrField_h77123d19
DECOMP_FUNC(001920A0) { ScrField_InitInt(ctx, 0x001920A0, 0x77123D19, kUndefinedInt); }

// ScrField_gun_targ
DECOMP_FUNC(00192260) { ScrField_InitInt(ctx, 0x00192260, 0x99CB8902, kUndefinedInt); }

// ScrField_gun_targ_IsDefined
DECOMP_FUNC(001922A0) { ScrField_IsIntSet(ctx, 0x001922A0, 0x99CB8902, kUndefinedInt); }

// ScrField_anim_script
DECOMP_FUNC(00192300) { ScrField_InitInt(ctx, 0x00192300, 0x2181000B, kUndefinedInt2); }

// ScrField_anim_script_IsDefined
DECOMP_FUNC(00192340) { ScrField_IsIntSet(ctx, 0x00192340, 0x2181000B, kUndefinedInt2); }

// ScrField_hb3845cc4_IsDefined
DECOMP_FUNC(001923F0) { ScrField_IsFloatSet(ctx, 0x001923F0, 0xB3845CC4); }

// ScrField_h8064b64f
DECOMP_FUNC(00192480) { ScrField_InitString(ctx, 0x00192480, 0x8064B64F, 0x00458DA0); }

// ScrField_h8064b64f_IsDefined
DECOMP_FUNC(001924B0) { ScrField_IsStringSet(ctx, 0x001924B0, 0x8064B64F); }

// ScrField_hee367afa
DECOMP_FUNC(00192510) { ScrField_InitInt(ctx, 0x00192510, 0xEE367AFA, kUndefinedInt); }

// ScrField_hee367afa_IsDefined
DECOMP_FUNC(00192550) { ScrField_IsIntSet(ctx, 0x00192550, 0xEE367AFA, kUndefinedInt); }

// ---- a2 round 3 ----
// agent 2, round 3: more copies of the script object's field functions, compared with the helpers' copies as in
// round 2 above (instruction for instruction and offset for offset; the constants differ only in the name hash, the
// undefined value or the string default setter), one line each. Checked with made-up cases
// (tools/decomp/tests/a2_r3.h) and autotest.py.
// ScrField_ha8cd6cb7
DECOMP_FUNC(00192640) { ScrField_InitInt(ctx, 0x00192640, 0xA8CD6CB7, kUndefinedInt); }

// ScrField_ha8cd6cb7_IsDefined
DECOMP_FUNC(00192680) { ScrField_IsIntSet(ctx, 0x00192680, 0xA8CD6CB7, kUndefinedInt); }

// ScrField_h58489939
DECOMP_FUNC(001926E0) { ScrField_InitString(ctx, 0x001926E0, 0x58489939, 0x00458DA0); }

// ScrField_h58489939_IsDefined
DECOMP_FUNC(00192710) { ScrField_IsStringSet(ctx, 0x00192710, 0x58489939); }

// ScrField_script_accuracy
DECOMP_FUNC(00192770) { ScrField_InitFloat(ctx, 0x00192770, 0x14264808); }

// ScrField_scale
DECOMP_FUNC(00192850) { ScrField_InitFloat(ctx, 0x00192850, 0x070009E5); }

// ScrField_scale_IsDefined
DECOMP_FUNC(001928A0) { ScrField_IsFloatSet(ctx, 0x001928A0, 0x070009E5); }

// ScrField_script_damage
DECOMP_FUNC(00192930) { ScrField_InitInt(ctx, 0x00192930, 0x0E625B35, kUndefinedInt); }

// ScrField_script_damage_IsDefined
DECOMP_FUNC(00192970) { ScrField_IsIntSet(ctx, 0x00192970, 0x0E625B35, kUndefinedInt); }

// ScrField_hed6f4ccc
DECOMP_FUNC(001929D0) { ScrField_InitByte(ctx, 0x001929D0, 0xED6F4CCC); }

// ScrField_habc1df0a
DECOMP_FUNC(00192A80) { ScrField_InitInt(ctx, 0x00192A80, 0xABC1DF0A, kUndefinedInt); }

// ScrField_habc1df0a_IsDefined
DECOMP_FUNC(00192AC0) { ScrField_IsIntSet(ctx, 0x00192AC0, 0xABC1DF0A, kUndefinedInt); }

// ScrField_h83048760
DECOMP_FUNC(00192B20) { ScrField_InitString(ctx, 0x00192B20, 0x83048760, 0x00458DA0); }

// ScrField_h4b1fafe5
DECOMP_FUNC(00192BB0) { ScrField_InitInt(ctx, 0x00192BB0, 0x4B1FAFE5, kUndefinedInt); }

// ScrField_hbe5f9a9f
DECOMP_FUNC(00192C50) { ScrField_InitInt(ctx, 0x00192C50, 0xBE5F9A9F, kUndefinedInt); }

// ScrField_radius
DECOMP_FUNC(00192CF0) { ScrField_InitInt(ctx, 0x00192CF0, 0xE223AAD3, kUndefinedInt); }

// ScrField_radius_IsDefined
DECOMP_FUNC(00192D30) { ScrField_IsIntSet(ctx, 0x00192D30, 0xE223AAD3, kUndefinedInt); }

// ScrField_h9e8b61c4
DECOMP_FUNC(00192D90) { ScrField_InitString(ctx, 0x00192D90, 0x9E8B61C4, 0x00458DA0); }

// ScrField_he5f891d2
DECOMP_FUNC(001941E0) { ScrField_InitInt(ctx, 0x001941E0, 0xE5F891D2, kUndefinedInt); }

// ScrField_he0e46b1d
DECOMP_FUNC(00194320) { ScrField_InitString(ctx, 0x00194320, 0xE0E46B1D, 0x00458DA0); }

// ScrField_he0e46b1d_IsDefined
DECOMP_FUNC(00194350) { ScrField_IsStringSet(ctx, 0x00194350, 0xE0E46B1D); }

// ScrField_scripted_dialogue
DECOMP_FUNC(00194460) { ScrField_InitString(ctx, 0x00194460, 0xBF1ECAAA, 0x00458DA0); }

// ScrField_h629afc27
DECOMP_FUNC(001944F0) { ScrField_InitInt(ctx, 0x001944F0, 0x629AFC27, kUndefinedInt); }

// ScrField_h7b74ea2f
DECOMP_FUNC(00194590) { ScrField_InitInt(ctx, 0x00194590, 0x7B74EA2F, kUndefinedInt); }

// ScrField_h7b74ea2f_IsDefined
DECOMP_FUNC(001945D0) { ScrField_IsIntSet(ctx, 0x001945D0, 0x7B74EA2F, kUndefinedInt); }

// ScrField_script_burst_min
DECOMP_FUNC(00194630) { ScrField_InitFloat(ctx, 0x00194630, 0xC8B638D8); }

// ScrField_h227464a0
DECOMP_FUNC(00194710) { ScrField_InitInt(ctx, 0x00194710, 0x227464A0, kUndefinedInt); }

// ScrField_haa35a0b5_IsDefined
DECOMP_FUNC(001947F0) { ScrField_IsIntSet(ctx, 0x001947F0, 0xAA35A0B5, kUndefinedInt); }

// ScrField_h2df5ba35
DECOMP_FUNC(00194850) { ScrField_InitInt(ctx, 0x00194850, 0x2DF5BA35, kUndefinedInt); }

// ScrField_h2df5ba35_IsDefined
DECOMP_FUNC(00194890) { ScrField_IsIntSet(ctx, 0x00194890, 0x2DF5BA35, kUndefinedInt); }

// ScrField_script_delete
DECOMP_FUNC(001948F0) { ScrField_InitInt(ctx, 0x001948F0, 0x0E22C955, kUndefinedInt); }

// ScrField_ha78b2c24
DECOMP_FUNC(00194990) { ScrField_InitZero(ctx, 0x00194990, 0xA78B2C24); }

// ScrField_h99ccf0cc
DECOMP_FUNC(00194A30) { ScrField_InitInt(ctx, 0x00194A30, 0x99CCF0CC, kUndefinedInt); }

// ScrField_h99ccf0cc_IsDefined
DECOMP_FUNC(00194A70) { ScrField_IsIntSet(ctx, 0x00194A70, 0x99CCF0CC, kUndefinedInt); }

// ScrField_h257acba4
DECOMP_FUNC(00194AD0) { ScrField_InitInt(ctx, 0x00194AD0, 0x257ACBA4, kUndefinedInt); }

// ScrField_h257acba4_IsDefined
DECOMP_FUNC(00194B10) { ScrField_IsIntSet(ctx, 0x00194B10, 0x257ACBA4, kUndefinedInt); }

// ScrField_h73623f0d
DECOMP_FUNC(00194B70) { ScrField_InitInt(ctx, 0x00194B70, 0x73623F0D, kUndefinedInt); }

// ScrField_h73623f0d_IsDefined
DECOMP_FUNC(00194BB0) { ScrField_IsIntSet(ctx, 0x00194BB0, 0x73623F0D, kUndefinedInt); }

// ScrField_h95b9edc3
DECOMP_FUNC(00194C10) { ScrField_InitInt(ctx, 0x00194C10, 0x95B9EDC3, kUndefinedInt); }

// ScrField_h93572ac3
DECOMP_FUNC(00194CB0) { ScrField_InitString(ctx, 0x00194CB0, 0x93572AC3, 0x00458DA0); }

// ScrField_h93572ac3_IsDefined
DECOMP_FUNC(00194CE0) { ScrField_IsStringSet(ctx, 0x00194CE0, 0x93572AC3); }

// ScrField_ha7ad4a18
DECOMP_FUNC(00194D40) { ScrField_InitInt(ctx, 0x00194D40, 0xA7AD4A18, kUndefinedInt); }

// ScrField_ha7ad4a18_IsDefined
DECOMP_FUNC(00194D80) { ScrField_IsIntSet(ctx, 0x00194D80, 0xA7AD4A18, kUndefinedInt); }

// ScrField_h77123c0f
DECOMP_FUNC(00194DE0) { ScrField_InitInt(ctx, 0x00194DE0, 0x77123C0F, kUndefinedInt); }

// ScrField_h6a80ec39
DECOMP_FUNC(00194E80) { ScrField_InitFloat(ctx, 0x00194E80, 0x6A80EC39); }

// ScrField_h6f631b0e
DECOMP_FUNC(00194F60) { ScrField_InitInt(ctx, 0x00194F60, 0x6F631B0E, kUndefinedInt2); }

// ScrField_h6f631b0e_IsDefined
DECOMP_FUNC(00194FA0) { ScrField_IsIntSet(ctx, 0x00194FA0, 0x6F631B0E, kUndefinedInt2); }

// ScrField_script_sightrange
DECOMP_FUNC(00195000) { ScrField_InitInt(ctx, 0x00195000, 0xD4133AF2, kUndefinedInt); }

// ScrField_had6d6fd5
DECOMP_FUNC(00195150) { ScrField_InitInt(ctx, 0x00195150, 0xAD6D6FD5, kUndefinedInt); }

// ScrField_had6d6fd5_IsDefined
DECOMP_FUNC(00195190) { ScrField_IsIntSet(ctx, 0x00195190, 0xAD6D6FD5, kUndefinedInt); }

// ScrField_h28ce30a6
DECOMP_FUNC(00195290) { ScrField_InitString(ctx, 0x00195290, 0x28CE30A6, 0x00458DA0); }

// ScrField_h28ce30a6_IsDefined
DECOMP_FUNC(001952C0) { ScrField_IsStringSet(ctx, 0x001952C0, 0x28CE30A6); }

// ScrField_h0ca29c7f
DECOMP_FUNC(00195320) { ScrField_InitInt(ctx, 0x00195320, 0x0CA29C7F, kUndefinedInt2); }

// ScrField_h0ca29c7f_IsDefined
DECOMP_FUNC(00195360) { ScrField_IsIntSet(ctx, 0x00195360, 0x0CA29C7F, kUndefinedInt2); }

// ScrField_hdce273fb
DECOMP_FUNC(001953C0) { ScrField_InitInt(ctx, 0x001953C0, 0xDCE273FB, kUndefinedInt2); }

// ScrField_hdce273fb_IsDefined
DECOMP_FUNC(00195400) { ScrField_IsIntSet(ctx, 0x00195400, 0xDCE273FB, kUndefinedInt2); }

// ScrField_h77f1e6fa
DECOMP_FUNC(00195460) { ScrField_InitInt(ctx, 0x00195460, 0x77F1E6FA, kUndefinedInt); }

// ScrField_h77f1e6fa_IsDefined
DECOMP_FUNC(001954A0) { ScrField_IsIntSet(ctx, 0x001954A0, 0x77F1E6FA, kUndefinedInt); }

// ScrField_h1e0d2e88
DECOMP_FUNC(00195500) { ScrField_InitString(ctx, 0x00195500, 0x1E0D2E88, 0x00458DA0); }

// ScrField_h1e0d2e88_IsDefined
DECOMP_FUNC(00195530) { ScrField_IsStringSet(ctx, 0x00195530, 0x1E0D2E88); }

// ScrField_hee885a52
DECOMP_FUNC(00195590) { ScrField_InitInt(ctx, 0x00195590, 0xEE885A52, kUndefinedInt); }

// ScrField_h1cc76848
DECOMP_FUNC(00195630) { ScrField_InitString(ctx, 0x00195630, 0x1CC76848, 0x00458DA0); }

// ScrField_h1cc76848_IsDefined
DECOMP_FUNC(00195660) { ScrField_IsStringSet(ctx, 0x00195660, 0x1CC76848); }

// ScrField_h6cfad87a
DECOMP_FUNC(001956C0) { ScrField_InitString(ctx, 0x001956C0, 0x6CFAD87A, 0x00458DA0); }

// ScrField_h6cfad87a_IsDefined
DECOMP_FUNC(001956F0) { ScrField_IsStringSet(ctx, 0x001956F0, 0x6CFAD87A); }

// ScrField_h9f19950c
DECOMP_FUNC(00195750) { ScrField_InitString(ctx, 0x00195750, 0x9F19950C, 0x00458DA0); }

// ScrField_hc786fa48
DECOMP_FUNC(001957E0) { ScrField_InitInt(ctx, 0x001957E0, 0xC786FA48, kUndefinedInt); }

// ScrField_hc786fa48_IsDefined
DECOMP_FUNC(00195820) { ScrField_IsIntSet(ctx, 0x00195820, 0xC786FA48, kUndefinedInt); }

// ScrField_script_hint
DECOMP_FUNC(00195880) { ScrField_InitString(ctx, 0x00195880, 0xEC05B8E0, 0x00458DA0); }

// ScrField_hc25f482c
DECOMP_FUNC(00195910) { ScrField_InitString(ctx, 0x00195910, 0xC25F482C, 0x00458DA0); }

// ScrField_hc25f482c_IsDefined
DECOMP_FUNC(00195940) { ScrField_IsStringSet(ctx, 0x00195940, 0xC25F482C); }

// ScrField_desired_anim_pose
DECOMP_FUNC(001959A0) { ScrField_InitInt(ctx, 0x001959A0, 0x8CB5047A, kUndefinedInt2); }

// ScrField_script_ignoreme
DECOMP_FUNC(00195A40) { ScrField_InitInt(ctx, 0x00195A40, 0x0F865995, kUndefinedInt); }

// ScrField_h0bc3efc4
DECOMP_FUNC(00195AE0) { ScrField_InitInt(ctx, 0x00195AE0, 0x0BC3EFC4, kUndefinedInt); }

// ScrField_h0bc3efc4_IsDefined
DECOMP_FUNC(00195B20) { ScrField_IsIntSet(ctx, 0x00195B20, 0x0BC3EFC4, kUndefinedInt); }

// ScrField_hce8a66f4
DECOMP_FUNC(00195B80) { ScrField_InitFloat(ctx, 0x00195B80, 0xCE8A66F4); }

// ScrField_hce8a66f4_IsDefined
DECOMP_FUNC(00195BD0) { ScrField_IsFloatSet(ctx, 0x00195BD0, 0xCE8A66F4); }

// ScrField_h7790b9a1
DECOMP_FUNC(00195C60) { ScrField_InitInt(ctx, 0x00195C60, 0x7790B9A1, kUndefinedInt); }

// ScrField_h7790b9a1_IsDefined
DECOMP_FUNC(00195CA0) { ScrField_IsIntSet(ctx, 0x00195CA0, 0x7790B9A1, kUndefinedInt); }

// ScrField_h93655872
DECOMP_FUNC(00195D00) { ScrField_InitFloat(ctx, 0x00195D00, 0x93655872); }

// ScrField_h93655872_IsDefined
DECOMP_FUNC(00195D50) { ScrField_IsFloatSet(ctx, 0x00195D50, 0x93655872); }

// ScrField_hec2bcfdd
DECOMP_FUNC(00195DE0) { ScrField_InitString(ctx, 0x00195DE0, 0xEC2BCFDD, 0x00458DA0); }

// ScrField_hec2bcfdd_IsDefined
DECOMP_FUNC(00195E10) { ScrField_IsStringSet(ctx, 0x00195E10, 0xEC2BCFDD); }

// ScrField_script_turret
DECOMP_FUNC(00195F20) { ScrField_InitInt(ctx, 0x00195F20, 0x2F2D9764, kUndefinedInt); }

// ScrField_script_turret_IsDefined
DECOMP_FUNC(00195F60) { ScrField_IsIntSet(ctx, 0x00195F60, 0x2F2D9764, kUndefinedInt); }

// ScrField_hfa79d674
DECOMP_FUNC(00195FC0) { ScrField_InitInt(ctx, 0x00195FC0, 0xFA79D674, kUndefinedInt2); }

// ScrField_hfa79d674_IsDefined
DECOMP_FUNC(00196000) { ScrField_IsIntSet(ctx, 0x00196000, 0xFA79D674, kUndefinedInt2); }

// ScrField_anim_gunhand_IsDefined
DECOMP_FUNC(001960A0) { ScrField_IsIntSet(ctx, 0x001960A0, 0x1DE0C645, kUndefinedInt2); }

// ScrField_h80cab64f
DECOMP_FUNC(00196100) { ScrField_InitInt(ctx, 0x00196100, 0x80CAB64F, kUndefinedInt); }

// ScrField_h80cab64f_IsDefined
DECOMP_FUNC(00196140) { ScrField_IsIntSet(ctx, 0x00196140, 0x80CAB64F, kUndefinedInt); }

// ScrField_hb66101f1
DECOMP_FUNC(001961A0) { ScrField_InitInt(ctx, 0x001961A0, 0xB66101F1, kUndefinedInt); }

// ScrField_hb66101f1_IsDefined
DECOMP_FUNC(001961E0) { ScrField_IsIntSet(ctx, 0x001961E0, 0xB66101F1, kUndefinedInt); }

// ScrField_distance
DECOMP_FUNC(00196240) { ScrField_InitFloat(ctx, 0x00196240, 0xA171373F); }

// ScrField_distance_IsDefined
DECOMP_FUNC(00196290) { ScrField_IsFloatSet(ctx, 0x00196290, 0xA171373F); }

// ScrField_h7b1e85ba
DECOMP_FUNC(00196320) { ScrField_InitInt(ctx, 0x00196320, 0x7B1E85BA, kUndefinedInt); }

// ScrField_ha1763cc1
DECOMP_FUNC(001963C0) { ScrField_InitString(ctx, 0x001963C0, 0xA1763CC1, 0x00458DA0); }

// ScrField_alignment_resume
DECOMP_FUNC(00196450) { ScrField_InitString(ctx, 0x00196450, 0x64D387A6, 0x00458DA0); }

// ScrField_alignment_resume_IsDefined
DECOMP_FUNC(00196480) { ScrField_IsStringSet(ctx, 0x00196480, 0x64D387A6); }

// ScrField_h747cde6c
DECOMP_FUNC(00196600) { ScrField_InitInt(ctx, 0x00196600, 0x747CDE6C, kUndefinedInt); }

// ScrField_h747cde6c_IsDefined
DECOMP_FUNC(00196640) { ScrField_IsIntSet(ctx, 0x00196640, 0x747CDE6C, kUndefinedInt); }

// ScrField_h4de32b74
DECOMP_FUNC(001966A0) { ScrField_InitInt(ctx, 0x001966A0, 0x4DE32B74, kUndefinedInt2); }

// ScrField_h4de32b74_IsDefined
DECOMP_FUNC(001966E0) { ScrField_IsIntSet(ctx, 0x001966E0, 0x4DE32B74, kUndefinedInt2); }

// ScrField_h66db43f0
DECOMP_FUNC(001967E0) { ScrField_InitFloat(ctx, 0x001967E0, 0x66DB43F0); }

// ScrField_script_offtime
DECOMP_FUNC(001968C0) { ScrField_InitInt(ctx, 0x001968C0, 0x02F1DFC6, kUndefinedInt); }

// ScrField_script_offtime_IsDefined
DECOMP_FUNC(00196900) { ScrField_IsIntSet(ctx, 0x00196900, 0x02F1DFC6, kUndefinedInt); }

// ---- a2 round 4 ----
// agent 2, round 4: more copies of the script object's field functions, compared with the helpers' copies as in
// round 2 above (instruction for instruction and offset for offset; the constants differ only in the name hash, the
// undefined value or the string default setter), one line each. Checked with made-up cases
// (tools/decomp/tests/a2_r4.h) and autotest.py.
// ScrField_he223c6aa
DECOMP_FUNC(00196960) { ScrField_InitFloat(ctx, 0x00196960, 0xE223C6AA); }

// ScrField_he223c6aa_IsDefined
DECOMP_FUNC(001969B0) { ScrField_IsFloatSet(ctx, 0x001969B0, 0xE223C6AA); }

// ScrField_h9a44df1e
DECOMP_FUNC(00196A40) { ScrField_InitFloat(ctx, 0x00196A40, 0x9A44DF1E); }

// ScrField_h9a44df1e_IsDefined
DECOMP_FUNC(00196A90) { ScrField_IsFloatSet(ctx, 0x00196A90, 0x9A44DF1E); }

// ScrField_ai_size
DECOMP_FUNC(00196B20) { ScrField_InitInt(ctx, 0x00196B20, 0x97C82B3D, kUndefinedInt); }

// ScrField_ai_size_IsDefined
DECOMP_FUNC(00196B60) { ScrField_IsIntSet(ctx, 0x00196B60, 0x97C82B3D, kUndefinedInt); }

// ScrField_h83ccaf2a
DECOMP_FUNC(00196BC0) { ScrField_InitByte(ctx, 0x00196BC0, 0x83CCAF2A); }

// ScrField_h98b54d9f
DECOMP_FUNC(00196D50) { ScrField_InitFloat(ctx, 0x00196D50, 0x98B54D9F); }

// ScrField_h98b54d9f_IsDefined
DECOMP_FUNC(00196DA0) { ScrField_IsFloatSet(ctx, 0x00196DA0, 0x98B54D9F); }

// ScrField_script_grenades
DECOMP_FUNC(00196E30) { ScrField_InitInt(ctx, 0x00196E30, 0x599FDCF6, kUndefinedInt); }

// ScrField_hbb50e708_IsDefined
DECOMP_FUNC(00196FC0) { ScrField_IsIntSet(ctx, 0x00196FC0, 0xBB50E708, kUndefinedInt2); }

// ScrField_anim_meleestate
DECOMP_FUNC(00197020) { ScrField_InitInt(ctx, 0x00197020, 0x2AFA5406, kUndefinedInt2); }

// ScrField_anim_meleestate_IsDefined
DECOMP_FUNC(00197060) { ScrField_IsIntSet(ctx, 0x00197060, 0x2AFA5406, kUndefinedInt2); }

// ScrField_h8177124f
DECOMP_FUNC(001970C0) { ScrField_InitInt(ctx, 0x001970C0, 0x8177124F, kUndefinedInt); }

// ScrField_h8177124f_IsDefined
DECOMP_FUNC(00197100) { ScrField_IsIntSet(ctx, 0x00197100, 0x8177124F, kUndefinedInt); }

// ScrField_h0e297820
DECOMP_FUNC(00197160) { ScrField_InitInt(ctx, 0x00197160, 0x0E297820, kUndefinedInt); }

// ScrField_h0e297820_IsDefined
DECOMP_FUNC(001971A0) { ScrField_IsIntSet(ctx, 0x001971A0, 0x0E297820, kUndefinedInt); }

// ScrField_h42f377f3
DECOMP_FUNC(001972B0) { ScrField_InitInt(ctx, 0x001972B0, 0x42F377F3, kUndefinedInt2); }

// ScrField_h42f377f3_IsDefined
DECOMP_FUNC(001972F0) { ScrField_IsIntSet(ctx, 0x001972F0, 0x42F377F3, kUndefinedInt2); }

// ScrField_script_fxid
DECOMP_FUNC(00197520) { ScrField_InitString(ctx, 0x00197520, 0xEC02FC10, 0x00458DA0); }

// ScrField_script_balcony
DECOMP_FUNC(001975B0) { ScrField_InitInt(ctx, 0x001975B0, 0x4C5A47B9, kUndefinedInt); }

// ScrField_ha3b8e90e
DECOMP_FUNC(00197650) { ScrField_InitFloat(ctx, 0x00197650, 0xA3B8E90E); }

// ScrField_ha3b8e90e_IsDefined
DECOMP_FUNC(001976A0) { ScrField_IsFloatSet(ctx, 0x001976A0, 0xA3B8E90E); }

// ScrField_h0881aad6
DECOMP_FUNC(00197730) { ScrField_InitInt(ctx, 0x00197730, 0x0881AAD6, kUndefinedInt); }

// ScrField_h0881aad6_IsDefined
DECOMP_FUNC(00197770) { ScrField_IsIntSet(ctx, 0x00197770, 0x0881AAD6, kUndefinedInt); }

// ScrField_hc271a9cf
DECOMP_FUNC(001977D0) { ScrField_InitString(ctx, 0x001977D0, 0xC271A9CF, 0x00458DA0); }

// ScrField_hc271a9cf_IsDefined
DECOMP_FUNC(00197800) { ScrField_IsStringSet(ctx, 0x00197800, 0xC271A9CF); }

// ScrField_chain_name
DECOMP_FUNC(00197860) { ScrField_InitString(ctx, 0x00197860, 0x99CA82D7, 0x00458DA0); }

// ScrField_chain_name_IsDefined
DECOMP_FUNC(00197890) { ScrField_IsStringSet(ctx, 0x00197890, 0x99CA82D7); }

// ScrField_generic_dialogue
DECOMP_FUNC(001978F0) { ScrField_InitInt(ctx, 0x001978F0, 0xEC5D0F65, kUndefinedInt); }

// ScrField_had8f34a0
DECOMP_FUNC(00197990) { ScrField_InitInt(ctx, 0x00197990, 0xAD8F34A0, kUndefinedInt); }

// ScrField_h8135a338
DECOMP_FUNC(00197A30) { ScrField_InitInt(ctx, 0x00197A30, 0x8135A338, kUndefinedInt); }

// ScrField_h8135a338_IsDefined
DECOMP_FUNC(00197A70) { ScrField_IsIntSet(ctx, 0x00197A70, 0x8135A338, kUndefinedInt); }

// ScrField_h644536d0
DECOMP_FUNC(00197AD0) { ScrField_InitInt(ctx, 0x00197AD0, 0x644536D0, kUndefinedInt); }

// ScrField_h644536d0_IsDefined
DECOMP_FUNC(00197B10) { ScrField_IsIntSet(ctx, 0x00197B10, 0x644536D0, kUndefinedInt); }

// ScrField_ha1930943
DECOMP_FUNC(00197B70) { ScrField_InitInt(ctx, 0x00197B70, 0xA1930943, kUndefinedInt); }

// ScrField_ha1930943_IsDefined
DECOMP_FUNC(00197BB0) { ScrField_IsIntSet(ctx, 0x00197BB0, 0xA1930943, kUndefinedInt); }

// ScrField_h77749be9
DECOMP_FUNC(00197C10) { ScrField_InitInt(ctx, 0x00197C10, 0x77749BE9, kUndefinedInt); }

// ScrField_h77749be9_IsDefined
DECOMP_FUNC(00197C50) { ScrField_IsIntSet(ctx, 0x00197C50, 0x77749BE9, kUndefinedInt); }

// ScrField_script_grenadeawareness
DECOMP_FUNC(00197CB0) { ScrField_InitFloat(ctx, 0x00197CB0, 0x3DBA7DEA); }

// ScrField_hb8e86881
DECOMP_FUNC(001A3D90) { ScrField_InitZero(ctx, 0x001A3D90, 0xB8E86881); }

// ScrField_hb8e86881_IsDefined
DECOMP_FUNC(001A3DD0) { ScrField_IsTrue(ctx, 0x001A3DD0, 0xB8E86881); }

// ScrField_anim_combatrunanim_IsDefined
DECOMP_FUNC(001A3E70) { ScrField_IsTrue(ctx, 0x001A3E70, 0x66A44409); }

// ScrField_deathanim
DECOMP_FUNC(001A3ED0) { ScrField_InitZero(ctx, 0x001A3ED0, 0xAEB1527D); }

// ScrField_h66973bee
DECOMP_FUNC(001A3F70) { ScrField_InitZero(ctx, 0x001A3F70, 0x66973BEE); }

// ScrField_h93348a05
DECOMP_FUNC(001A4010) { ScrField_InitZero(ctx, 0x001A4010, 0x93348A05); }

// ScrField_walk_combatanim
DECOMP_FUNC(001A40B0) { ScrField_InitZero(ctx, 0x001A40B0, 0xB1812439); }

// ScrField_h3d130364
DECOMP_FUNC(001A4150) { ScrField_InitZero(ctx, 0x001A4150, 0x3D130364); }

// ScrField_h30248704
DECOMP_FUNC(001A41F0) { ScrField_InitZero(ctx, 0x001A41F0, 0x30248704); }

// ScrField_h30248704_IsDefined
DECOMP_FUNC(001A4230) { ScrField_IsTrue(ctx, 0x001A4230, 0x30248704); }

// ScrField_h12993a44
DECOMP_FUNC(001A4290) { ScrField_InitString(ctx, 0x001A4290, 0x12993A44, 0x001E4A20); }

// ScrField_anim_crouchrunanim_IsDefined
DECOMP_FUNC(001A4300) { ScrField_IsTrue(ctx, 0x001A4300, 0x682EA6E9); }

// ScrField_standanim
DECOMP_FUNC(001A4360) { ScrField_InitZero(ctx, 0x001A4360, 0x9A7145F5); }

// ScrField_run_combatanim
DECOMP_FUNC(001A4400) { ScrField_InitZero(ctx, 0x001A4400, 0x230139DE); }

// ScrField_run_combatanim_IsDefined
DECOMP_FUNC(001A4440) { ScrField_IsTrue(ctx, 0x001A4440, 0x230139DE); }

// ScrField_h9dc74345
DECOMP_FUNC(001A44A0) { ScrField_InitZero(ctx, 0x001A44A0, 0x9DC74345); }

// ScrField_h053fe992
DECOMP_FUNC(001BBF70) { ScrField_InitString(ctx, 0x001BBF70, 0x053FE992, 0x001E6070); }

// ScrField_fallback
DECOMP_FUNC(001BC010) { ScrField_InitString(ctx, 0x001BC010, 0x9EF08B23, 0x001E6250); }

// ScrField_h1791f035
DECOMP_FUNC(001BC0B0) { ScrField_InitString(ctx, 0x001BC0B0, 0x1791F035, 0x001E61F0); }
