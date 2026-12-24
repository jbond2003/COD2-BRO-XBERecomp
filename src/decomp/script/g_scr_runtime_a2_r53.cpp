// script / g_scr_runtime, agent 2 round 53: large functions of docs/decomp/LARGE.md, instruction by instruction, drafted by
// tools/decomp/draft.py (each line keeps the instruction it comes from): the same registers, pushes and return addresses as
// the game. How each was checked is in its row of the batch table.
#include <cmath>

#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;


// G_SetupLevelScriptImports (0030ADB0): the table through which the level scripts call the engine filled with the engine's functions, and the shared values with it
void G_SetupLevelScriptImports(X86Context& c) {
    Push(c, c.esi);  // 0030ADB0 push esi
    Push(c, c.edi);  // 0030ADB1 push edi
    c.eax = R32(0x95F49Cu);  // 0030ADB2 mov eax, [0x0095F49C]
    W32(c.eax, 0xBFBFBFBFu);  // 0030ADB7 mov dword ptr [eax], 0xBFBFBFBF
    c.ecx = R32(0x95F49Cu);  // 0030ADBD mov ecx, [0x0095F49C]
    W32(c.ecx, 0x2F53F0u);  // 0030ADC3 mov dword ptr [ecx], 0x2F53F0
    c.edx = R32(0x95F49Cu);  // 0030ADC9 mov edx, [0x0095F49C]
    W32(c.edx + 0x4u, 0x2F53E0u);  // 0030ADCF mov dword ptr [edx+0x04], 0x2F53E0
    c.eax = R32(0x95F49Cu);  // 0030ADD6 mov eax, [0x0095F49C]
    W32(c.eax + 0x8u, 0x2FFA10u);  // 0030ADDB mov dword ptr [eax+0x08], 0x2FFA10
    c.ecx = R32(0x95F49Cu);  // 0030ADE2 mov ecx, [0x0095F49C]
    W32(c.ecx + 0xCu, 0x2FF9C0u);  // 0030ADE8 mov dword ptr [ecx+0x0C], 0x2FF9C0
    c.edx = R32(0x95F49Cu);  // 0030ADEF mov edx, [0x0095F49C]
    W32(c.edx + 0x10u, 0x2FBF80u);  // 0030ADF5 mov dword ptr [edx+0x10], 0x2FBF80
    c.eax = R32(0x95F49Cu);  // 0030ADFC mov eax, [0x0095F49C]
    W32(c.eax + 0x14u, 0x2FBF20u);  // 0030AE01 mov dword ptr [eax+0x14], 0x2FBF20
    c.ecx = R32(0x95F49Cu);  // 0030AE08 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x18u, 0x1EE901u);  // 0030AE0E mov dword ptr [ecx+0x18], 0x1EE901
    c.edx = R32(0x95F49Cu);  // 0030AE15 mov edx, [0x0095F49C]
    W32(c.edx + 0x1Cu, 0x1EF4D0u);  // 0030AE1B mov dword ptr [edx+0x1C], 0x1EF4D0
    c.eax = R32(0x95F49Cu);  // 0030AE22 mov eax, [0x0095F49C]
    W32(c.eax + 0x20u, 0x1EED80u);  // 0030AE27 mov dword ptr [eax+0x20], 0x1EED80
    c.ecx = R32(0x95F49Cu);  // 0030AE2E mov ecx, [0x0095F49C]
    W32(c.ecx + 0x34u, 0x2FBEA0u);  // 0030AE34 mov dword ptr [ecx+0x34], 0x2FBEA0
    c.edx = R32(0x95F49Cu);  // 0030AE3B mov edx, [0x0095F49C]
    W32(c.edx + 0x38u, 0x2F5330u);  // 0030AE41 mov dword ptr [edx+0x38], 0x2F5330
    c.eax = R32(0x95F49Cu);  // 0030AE48 mov eax, [0x0095F49C]
    W32(c.eax + 0x3Cu, 0x2FDDB0u);  // 0030AE4D mov dword ptr [eax+0x3C], 0x2FDDB0
    c.ecx = R32(0x95F49Cu);  // 0030AE54 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x40u, 0x2FDE40u);  // 0030AE5A mov dword ptr [ecx+0x40], 0x2FDE40
    c.edx = R32(0x95F49Cu);  // 0030AE61 mov edx, [0x0095F49C]
    W32(c.edx + 0x2Cu, 0x2FDD00u);  // 0030AE67 mov dword ptr [edx+0x2C], 0x2FDD00
    c.eax = R32(0x95F49Cu);  // 0030AE6E mov eax, [0x0095F49C]
    W32(c.eax + 0x28u, 0x2FDC40u);  // 0030AE73 mov dword ptr [eax+0x28], 0x2FDC40
    c.ecx = R32(0x95F49Cu);  // 0030AE7A mov ecx, [0x0095F49C]
    W32(c.ecx + 0x30u, 0x300A40u);  // 0030AE80 mov dword ptr [ecx+0x30], 0x300A40
    c.edx = R32(0x95F49Cu);  // 0030AE87 mov edx, [0x0095F49C]
    W32(c.edx + 0x44u, 0x300850u);  // 0030AE8D mov dword ptr [edx+0x44], 0x300850
    c.eax = R32(0x95F49Cu);  // 0030AE94 mov eax, [0x0095F49C]
    W32(c.eax + 0x48u, 0x3007B0u);  // 0030AE99 mov dword ptr [eax+0x48], 0x3007B0
    c.ecx = R32(0x95F49Cu);  // 0030AEA0 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x4Cu, 0x2F62B0u);  // 0030AEA6 mov dword ptr [ecx+0x4C], 0x2F62B0
    c.edx = R32(0x95F49Cu);  // 0030AEAD mov edx, [0x0095F49C]
    W32(c.edx + 0x50u, 0x2F6270u);  // 0030AEB3 mov dword ptr [edx+0x50], 0x2F6270
    c.eax = R32(0x95F49Cu);  // 0030AEBA mov eax, [0x0095F49C]
    W32(c.eax + 0x54u, 0x2F5310u);  // 0030AEBF mov dword ptr [eax+0x54], 0x2F5310
    c.ecx = R32(0x95F49Cu);  // 0030AEC6 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x58u, 0x2F5320u);  // 0030AECC mov dword ptr [ecx+0x58], 0x2F5320
    c.edx = R32(0x95F49Cu);  // 0030AED3 mov edx, [0x0095F49C]
    W32(c.edx + 0x5Cu, 0x2FDBF0u);  // 0030AED9 mov dword ptr [edx+0x5C], 0x2FDBF0
    c.eax = R32(0x95F49Cu);  // 0030AEE0 mov eax, [0x0095F49C]
    W32(c.eax + 0x60u, 0x2F6220u);  // 0030AEE5 mov dword ptr [eax+0x60], 0x2F6220
    c.ecx = R32(0x95F49Cu);  // 0030AEEC mov ecx, [0x0095F49C]
    W32(c.ecx + 0xECu, 0x142F0u);  // 0030AEF2 mov dword ptr [ecx+0xEC], 0x142F0
    c.edx = R32(0x95F49Cu);  // 0030AEFC mov edx, [0x0095F49C]
    W32(c.edx + 0xF0u, 0x14320u);  // 0030AF02 mov dword ptr [edx+0xF0], 0x14320
    c.eax = R32(0x95F49Cu);  // 0030AF0C mov eax, [0x0095F49C]
    W32(c.eax + 0xF4u, 0x14370u);  // 0030AF11 mov dword ptr [eax+0xF4], 0x14370
    c.ecx = R32(0x95F49Cu);  // 0030AF1B mov ecx, [0x0095F49C]
    W32(c.ecx + 0xF8u, 0x143B0u);  // 0030AF21 mov dword ptr [ecx+0xF8], 0x143B0
    c.edx = R32(0x95F49Cu);  // 0030AF2B mov edx, [0x0095F49C]
    W32(c.edx + 0xFCu, 0x14440u);  // 0030AF31 mov dword ptr [edx+0xFC], 0x14440
    c.eax = R32(0x95F49Cu);  // 0030AF3B mov eax, [0x0095F49C]
    W32(c.eax + 0x100u, 0x11020u);  // 0030AF40 mov dword ptr [eax+0x100], 0x11020
    c.ecx = R32(0x95F49Cu);  // 0030AF4A mov ecx, [0x0095F49C]
    W32(c.ecx + 0x104u, 0x11000u);  // 0030AF50 mov dword ptr [ecx+0x104], 0x11000
    c.edx = R32(0x95F49Cu);  // 0030AF5A mov edx, [0x0095F49C]
    W32(c.edx + 0x108u, 0x11030u);  // 0030AF60 mov dword ptr [edx+0x108], 0x11030
    c.eax = R32(0x95F49Cu);  // 0030AF6A mov eax, [0x0095F49C]
    W32(c.eax + 0x10Cu, 0x139F0u);  // 0030AF6F mov dword ptr [eax+0x10C], 0x139F0
    c.ecx = R32(0x95F49Cu);  // 0030AF79 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x110u, 0x139E0u);  // 0030AF7F mov dword ptr [ecx+0x110], 0x139E0
    c.edx = R32(0x95F49Cu);  // 0030AF89 mov edx, [0x0095F49C]
    W32(c.edx + 0x114u, 0x13A00u);  // 0030AF8F mov dword ptr [edx+0x114], 0x13A00
    c.eax = R32(0x95F49Cu);  // 0030AF99 mov eax, [0x0095F49C]
    W32(c.eax + 0x118u, 0x13A10u);  // 0030AF9E mov dword ptr [eax+0x118], 0x13A10
    c.ecx = R32(0x95F49Cu);  // 0030AFA8 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x11Cu, 0x14470u);  // 0030AFAE mov dword ptr [ecx+0x11C], 0x14470
    c.edx = R32(0x95F49Cu);  // 0030AFB8 mov edx, [0x0095F49C]
    W32(c.edx + 0x120u, 0x11010u);  // 0030AFBE mov dword ptr [edx+0x120], 0x11010
    c.eax = R32(0x95F49Cu);  // 0030AFC8 mov eax, [0x0095F49C]
    W32(c.eax + 0x124u, 0x2F62C0u);  // 0030AFCD mov dword ptr [eax+0x124], 0x2F62C0
    c.ecx = R32(0x95F49Cu);  // 0030AFD7 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x128u, 0x13EF0u);  // 0030AFDD mov dword ptr [ecx+0x128], 0x13EF0
    c.edx = R32(0x95F49Cu);  // 0030AFE7 mov edx, [0x0095F49C]
    W32(c.edx + 0x12Cu, 0x13F50u);  // 0030AFED mov dword ptr [edx+0x12C], 0x13F50
    c.eax = R32(0x95F49Cu);  // 0030AFF7 mov eax, [0x0095F49C]
    W32(c.eax + 0x130u, 0x13E70u);  // 0030AFFC mov dword ptr [eax+0x130], 0x13E70
    c.ecx = R32(0x95F49Cu);  // 0030B006 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x134u, 0x13EA0u);  // 0030B00C mov dword ptr [ecx+0x134], 0x13EA0
    c.edx = R32(0x95F49Cu);  // 0030B016 mov edx, [0x0095F49C]
    W32(c.edx + 0x138u, 0x13FA0u);  // 0030B01C mov dword ptr [edx+0x138], 0x13FA0
    c.eax = R32(0x95F49Cu);  // 0030B026 mov eax, [0x0095F49C]
    W32(c.eax + 0x13Cu, 0x13ED0u);  // 0030B02B mov dword ptr [eax+0x13C], 0x13ED0
    c.ecx = R32(0x95F49Cu);  // 0030B035 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x140u, 0x14030u);  // 0030B03B mov dword ptr [ecx+0x140], 0x14030
    c.edx = R32(0x95F49Cu);  // 0030B045 mov edx, [0x0095F49C]
    W32(c.edx + 0x144u, 0x140B0u);  // 0030B04B mov dword ptr [edx+0x144], 0x140B0
    c.eax = R32(0x95F49Cu);  // 0030B055 mov eax, [0x0095F49C]
    W32(c.eax + 0x148u, 0x140D0u);  // 0030B05A mov dword ptr [eax+0x148], 0x140D0
    c.ecx = R32(0x95F49Cu);  // 0030B064 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x14Cu, 0x14150u);  // 0030B06A mov dword ptr [ecx+0x14C], 0x14150
    c.edx = R32(0x95F49Cu);  // 0030B074 mov edx, [0x0095F49C]
    W32(c.edx + 0x150u, 0x141E0u);  // 0030B07A mov dword ptr [edx+0x150], 0x141E0
    c.eax = R32(0x95F49Cu);  // 0030B084 mov eax, [0x0095F49C]
    W32(c.eax + 0x198u, 0x2FDAB0u);  // 0030B089 mov dword ptr [eax+0x198], 0x2FDAB0
    c.ecx = R32(0x95F49Cu);  // 0030B093 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x19Cu, 0x2FDA90u);  // 0030B099 mov dword ptr [ecx+0x19C], 0x2FDA90
    c.edx = R32(0x95F49Cu);  // 0030B0A3 mov edx, [0x0095F49C]
    W32(c.edx + 0x1A0u, 0x2FDA60u);  // 0030B0A9 mov dword ptr [edx+0x1A0], 0x2FDA60
    c.eax = R32(0x95F49Cu);  // 0030B0B3 mov eax, [0x0095F49C]
    W32(c.eax + 0x1A4u, 0x2FF950u);  // 0030B0B8 mov dword ptr [eax+0x1A4], 0x2FF950
    c.ecx = R32(0x95F49Cu);  // 0030B0C2 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x1A8u, 0x2FF8D0u);  // 0030B0C8 mov dword ptr [ecx+0x1A8], 0x2FF8D0
    c.edx = R32(0x95F49Cu);  // 0030B0D2 mov edx, [0x0095F49C]
    W32(c.edx + 0x1ACu, 0x2FF850u);  // 0030B0D8 mov dword ptr [edx+0x1AC], 0x2FF850
    c.eax = R32(0x95F49Cu);  // 0030B0E2 mov eax, [0x0095F49C]
    W32(c.eax + 0x1B0u, 0x3061E0u);  // 0030B0E7 mov dword ptr [eax+0x1B0], 0x3061E0
    c.ecx = R32(0x95F49Cu);  // 0030B0F1 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x1B4u, 0x306120u);  // 0030B0F7 mov dword ptr [ecx+0x1B4], 0x306120
    c.edx = R32(0x95F49Cu);  // 0030B101 mov edx, [0x0095F49C]
    W32(c.edx + 0x1B8u, 0x3038A0u);  // 0030B107 mov dword ptr [edx+0x1B8], 0x3038A0
    c.eax = R32(0x95F49Cu);  // 0030B111 mov eax, [0x0095F49C]
    W32(c.eax + 0x1BCu, 0x306030u);  // 0030B116 mov dword ptr [eax+0x1BC], 0x306030
    c.ecx = R32(0x95F49Cu);  // 0030B120 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x1C0u, 0x305330u);  // 0030B126 mov dword ptr [ecx+0x1C0], 0x305330
    c.edx = R32(0x95F49Cu);  // 0030B130 mov edx, [0x0095F49C]
    W32(c.edx + 0x1C4u, 0x305280u);  // 0030B136 mov dword ptr [edx+0x1C4], 0x305280
    c.eax = R32(0x95F49Cu);  // 0030B140 mov eax, [0x0095F49C]
    W32(c.eax + 0x1C8u, 0x300780u);  // 0030B145 mov dword ptr [eax+0x1C8], 0x300780
    c.ecx = R32(0x95F49Cu);  // 0030B14F mov ecx, [0x0095F49C]
    W32(c.ecx + 0x1CCu, 0x2FF840u);  // 0030B155 mov dword ptr [ecx+0x1CC], 0x2FF840
    c.edx = R32(0x95F49Cu);  // 0030B15F mov edx, [0x0095F49C]
    W32(c.edx + 0x1D0u, 0x300750u);  // 0030B165 mov dword ptr [edx+0x1D0], 0x300750
    c.eax = R32(0x95F49Cu);  // 0030B16F mov eax, [0x0095F49C]
    W32(c.eax + 0x1D4u, 0x2F6200u);  // 0030B174 mov dword ptr [eax+0x1D4], 0x2F6200
    c.ecx = R32(0x95F49Cu);  // 0030B17E mov ecx, [0x0095F49C]
    W32(c.ecx + 0x1D8u, 0x300710u);  // 0030B184 mov dword ptr [ecx+0x1D8], 0x300710
    c.edx = R32(0x95F49Cu);  // 0030B18E mov edx, [0x0095F49C]
    W32(c.edx + 0x1DCu, 0x3006D0u);  // 0030B194 mov dword ptr [edx+0x1DC], 0x3006D0
    c.eax = R32(0x95F49Cu);  // 0030B19E mov eax, [0x0095F49C]
    W32(c.eax + 0x284u, 0x2F52D0u);  // 0030B1A3 mov dword ptr [eax+0x284], 0x2F52D0
    c.ecx = R32(0x95F49Cu);  // 0030B1AD mov ecx, [0x0095F49C]
    W32(c.ecx + 0x288u, 0x2F61F0u);  // 0030B1B3 mov dword ptr [ecx+0x288], 0x2F61F0
    c.edx = R32(0x95F49Cu);  // 0030B1BD mov edx, [0x0095F49C]
    W32(c.edx + 0x28Cu, 0x2F52B0u);  // 0030B1C3 mov dword ptr [edx+0x28C], 0x2F52B0
    c.eax = R32(0x95F49Cu);  // 0030B1CD mov eax, [0x0095F49C]
    W32(c.eax + 0x290u, 0x2FD9B0u);  // 0030B1D2 mov dword ptr [eax+0x290], 0x2FD9B0
    c.ecx = R32(0x95F49Cu);  // 0030B1DC mov ecx, [0x0095F49C]
    W32(c.ecx + 0x294u, 0x2FF810u);  // 0030B1E2 mov dword ptr [ecx+0x294], 0x2FF810
    c.edx = R32(0x95F49Cu);  // 0030B1EC mov edx, [0x0095F49C]
    W32(c.edx + 0x298u, 0x2FF760u);  // 0030B1F2 mov dword ptr [edx+0x298], 0x2FF760
    c.eax = R32(0x95F49Cu);  // 0030B1FC mov eax, [0x0095F49C]
    W32(c.eax + 0x29Cu, 0x2FF680u);  // 0030B201 mov dword ptr [eax+0x29C], 0x2FF680
    c.ecx = R32(0x95F49Cu);  // 0030B20B mov ecx, [0x0095F49C]
    W32(c.ecx + 0x2A0u, 0x2FBB30u);  // 0030B211 mov dword ptr [ecx+0x2A0], 0x2FBB30
    c.edx = R32(0x95F49Cu);  // 0030B21B mov edx, [0x0095F49C]
    W32(c.edx + 0x2A4u, 0x2FBAD0u);  // 0030B221 mov dword ptr [edx+0x2A4], 0x2FBAD0
    c.eax = R32(0x95F49Cu);  // 0030B22B mov eax, [0x0095F49C]
    W32(c.eax + 0x2A8u, 0x2FBA20u);  // 0030B230 mov dword ptr [eax+0x2A8], 0x2FBA20
    c.ecx = R32(0x95F49Cu);  // 0030B23A mov ecx, [0x0095F49C]
    W32(c.ecx + 0x2ACu, 0x2FB970u);  // 0030B240 mov dword ptr [ecx+0x2AC], 0x2FB970
    c.edx = R32(0x95F49Cu);  // 0030B24A mov edx, [0x0095F49C]
    W32(c.edx + 0x2B0u, 0x2FD8C0u);  // 0030B250 mov dword ptr [edx+0x2B0], 0x2FD8C0
    c.eax = R32(0x95F49Cu);  // 0030B25A mov eax, [0x0095F49C]
    W32(c.eax + 0x2BCu, 0x3043C0u);  // 0030B25F mov dword ptr [eax+0x2BC], 0x3043C0
    c.ecx = R32(0x95F49Cu);  // 0030B269 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x2C0u, 0x304150u);  // 0030B26F mov dword ptr [ecx+0x2C0], 0x304150
    c.edx = R32(0x95F49Cu);  // 0030B279 mov edx, [0x0095F49C]
    W32(c.edx + 0x2C4u, 0x303FE0u);  // 0030B27F mov dword ptr [edx+0x2C4], 0x303FE0
    c.eax = R32(0x95F49Cu);  // 0030B289 mov eax, [0x0095F49C]
    W32(c.eax + 0x2C8u, 0x303F90u);  // 0030B28E mov dword ptr [eax+0x2C8], 0x303F90
    c.ecx = R32(0x95F49Cu);  // 0030B298 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x2CCu, 0x303F30u);  // 0030B29E mov dword ptr [ecx+0x2CC], 0x303F30
    c.edx = R32(0x95F49Cu);  // 0030B2A8 mov edx, [0x0095F49C]
    W32(c.edx + 0x2DCu, 0x2F5240u);  // 0030B2AE mov dword ptr [edx+0x2DC], 0x2F5240
    c.eax = R32(0x95F49Cu);  // 0030B2B8 mov eax, [0x0095F49C]
    W32(c.eax + 0x2E0u, 0x2F5230u);  // 0030B2BD mov dword ptr [eax+0x2E0], 0x2F5230
    c.ecx = R32(0x95F49Cu);  // 0030B2C7 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x2E4u, 0x2FD8A0u);  // 0030B2CD mov dword ptr [ecx+0x2E4], 0x2FD8A0
    c.edx = R32(0x95F49Cu);  // 0030B2D7 mov edx, [0x0095F49C]
    W32(c.edx + 0x2E8u, 0x306FD0u);  // 0030B2DD mov dword ptr [edx+0x2E8], 0x306FD0
    c.eax = R32(0x95F49Cu);  // 0030B2E7 mov eax, [0x0095F49C]
    W32(c.eax + 0x2ECu, 0x306F60u);  // 0030B2EC mov dword ptr [eax+0x2EC], 0x306F60
    c.ecx = R32(0x95F49Cu);  // 0030B2F6 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x2F0u, 0x2F5220u);  // 0030B2FC mov dword ptr [ecx+0x2F0], 0x2F5220
    c.edx = R32(0x95F49Cu);  // 0030B306 mov edx, [0x0095F49C]
    W32(c.edx + 0x2F4u, 0x2FB890u);  // 0030B30C mov dword ptr [edx+0x2F4], 0x2FB890
    c.eax = R32(0x95F49Cu);  // 0030B316 mov eax, [0x0095F49C]
    W32(c.eax + 0x2F8u, 0x300630u);  // 0030B31B mov dword ptr [eax+0x2F8], 0x300630
    c.ecx = R32(0x95F49Cu);  // 0030B325 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x2FCu, 0x2FB7F0u);  // 0030B32B mov dword ptr [ecx+0x2FC], 0x2FB7F0
    c.edx = R32(0x95F49Cu);  // 0030B335 mov edx, [0x0095F49C]
    W32(c.edx + 0x300u, 0x2FB7A0u);  // 0030B33B mov dword ptr [edx+0x300], 0x2FB7A0
    c.eax = R32(0x95F49Cu);  // 0030B345 mov eax, [0x0095F49C]
    W32(c.eax + 0x304u, 0x302320u);  // 0030B34A mov dword ptr [eax+0x304], 0x302320
    c.ecx = R32(0x95F49Cu);  // 0030B354 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x308u, 0x2F5210u);  // 0030B35A mov dword ptr [ecx+0x308], 0x2F5210
    c.edx = R32(0x95F49Cu);  // 0030B364 mov edx, [0x0095F49C]
    W32(c.edx + 0x30Cu, 0x2FD890u);  // 0030B36A mov dword ptr [edx+0x30C], 0x2FD890
    c.eax = R32(0x95F49Cu);  // 0030B374 mov eax, [0x0095F49C]
    W32(c.eax + 0x2D0u, 0x2F51F0u);  // 0030B379 mov dword ptr [eax+0x2D0], 0x2F51F0
    c.ecx = R32(0x95F49Cu);  // 0030B383 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x314u, 0x2FF5A0u);  // 0030B389 mov dword ptr [ecx+0x314], 0x2FF5A0
    c.edx = R32(0x95F49Cu);  // 0030B393 mov edx, [0x0095F49C]
    W32(c.edx + 0x318u, 0x308720u);  // 0030B399 mov dword ptr [edx+0x318], 0x308720
    c.eax = R32(0x95F49Cu);  // 0030B3A3 mov eax, [0x0095F49C]
    W32(c.eax + 0x31Cu, 0x2F51E0u);  // 0030B3A8 mov dword ptr [eax+0x31C], 0x2F51E0
    c.ecx = R32(0x95F49Cu);  // 0030B3B2 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x320u, 0x2F51D0u);  // 0030B3B8 mov dword ptr [ecx+0x320], 0x2F51D0
    c.edx = R32(0x95F49Cu);  // 0030B3C2 mov edx, [0x0095F49C]
    W32(c.edx + 0x324u, 0x3022E0u);  // 0030B3C8 mov dword ptr [edx+0x324], 0x3022E0
    c.eax = R32(0x95F49Cu);  // 0030B3D2 mov eax, [0x0095F49C]
    W32(c.eax + 0x328u, 0x302210u);  // 0030B3D7 mov dword ptr [eax+0x328], 0x302210
    c.ecx = R32(0x95F49Cu);  // 0030B3E1 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x32Cu, 0x2FB750u);  // 0030B3E7 mov dword ptr [ecx+0x32C], 0x2FB750
    c.edx = R32(0x95F49Cu);  // 0030B3F1 mov edx, [0x0095F49C]
    W32(c.edx + 0x330u, 0x2FB700u);  // 0030B3F7 mov dword ptr [edx+0x330], 0x2FB700
    c.eax = R32(0x95F49Cu);  // 0030B401 mov eax, [0x0095F49C]
    W32(c.eax + 0x334u, 0x2FB6C0u);  // 0030B406 mov dword ptr [eax+0x334], 0x2FB6C0
    c.ecx = R32(0x95F49Cu);  // 0030B410 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x338u, 0x2FB680u);  // 0030B416 mov dword ptr [ecx+0x338], 0x2FB680
    c.edx = R32(0x95F49Cu);  // 0030B420 mov edx, [0x0095F49C]
    W32(c.edx + 0x33Cu, 0x2FB620u);  // 0030B426 mov dword ptr [edx+0x33C], 0x2FB620
    c.eax = R32(0x95F49Cu);  // 0030B430 mov eax, [0x0095F49C]
    W32(c.eax + 0x340u, 0x303880u);  // 0030B435 mov dword ptr [eax+0x340], 0x303880
    c.ecx = R32(0x95F49Cu);  // 0030B43F mov ecx, [0x0095F49C]
    W32(c.ecx + 0x344u, 0x303E70u);  // 0030B445 mov dword ptr [ecx+0x344], 0x303E70
    c.edx = R32(0x95F49Cu);  // 0030B44F mov edx, [0x0095F49C]
    W32(c.edx + 0x348u, 0x303D20u);  // 0030B455 mov dword ptr [edx+0x348], 0x303D20
    c.eax = R32(0x95F49Cu);  // 0030B45F mov eax, [0x0095F49C]
    W32(c.eax + 0x34Cu, 0x2FB600u);  // 0030B464 mov dword ptr [eax+0x34C], 0x2FB600
    c.ecx = R32(0x95F49Cu);  // 0030B46E mov ecx, [0x0095F49C]
    W32(c.ecx + 0x350u, 0x2FF590u);  // 0030B474 mov dword ptr [ecx+0x350], 0x2FF590
    c.edx = R32(0x95F49Cu);  // 0030B47E mov edx, [0x0095F49C]
    W32(c.edx + 0x7A4u, 0x2F5140u);  // 0030B484 mov dword ptr [edx+0x7A4], 0x2F5140
    c.eax = R32(0x95F49Cu);  // 0030B48E mov eax, [0x0095F49C]
    W32(c.eax + 0x7A8u, 0x3005A0u);  // 0030B493 mov dword ptr [eax+0x7A8], 0x3005A0
    c.ecx = R32(0x95F49Cu);  // 0030B49D mov ecx, [0x0095F49C]
    W32(c.ecx + 0x7ACu, 0x301C80u);  // 0030B4A3 mov dword ptr [ecx+0x7AC], 0x301C80
    c.edx = R32(0x95F49Cu);  // 0030B4AD mov edx, [0x0095F49C]
    W32(c.edx + 0x7B0u, 0x2FD820u);  // 0030B4B3 mov dword ptr [edx+0x7B0], 0x2FD820
    c.eax = R32(0x95F49Cu);  // 0030B4BD mov eax, [0x0095F49C]
    W32(c.eax + 0x7B4u, 0x2FD7B0u);  // 0030B4C2 mov dword ptr [eax+0x7B4], 0x2FD7B0
    c.ecx = R32(0x95F49Cu);  // 0030B4CC mov ecx, [0x0095F49C]
    W32(c.ecx + 0x7B8u, 0x2FD790u);  // 0030B4D2 mov dword ptr [ecx+0x7B8], 0x2FD790
    c.edx = R32(0x95F49Cu);  // 0030B4DC mov edx, [0x0095F49C]
    W32(c.edx + 0x7BCu, 0x2FD770u);  // 0030B4E2 mov dword ptr [edx+0x7BC], 0x2FD770
    c.eax = R32(0x95F49Cu);  // 0030B4EC mov eax, [0x0095F49C]
    W32(c.eax + 0x7C0u, 0x3021D0u);  // 0030B4F1 mov dword ptr [eax+0x7C0], 0x3021D0
    c.ecx = R32(0x95F49Cu);  // 0030B4FB mov ecx, [0x0095F49C]
    W32(c.ecx + 0x7C4u, 0x302190u);  // 0030B501 mov dword ptr [ecx+0x7C4], 0x302190
    c.edx = R32(0x95F49Cu);  // 0030B50B mov edx, [0x0095F49C]
    W32(c.edx + 0x7C8u, 0x2F6010u);  // 0030B511 mov dword ptr [edx+0x7C8], 0x2F6010
    c.eax = R32(0x95F49Cu);  // 0030B51B mov eax, [0x0095F49C]
    W32(c.eax + 0x7CCu, 0x2F5F90u);  // 0030B520 mov dword ptr [eax+0x7CC], 0x2F5F90
    c.ecx = R32(0x95F49Cu);  // 0030B52A mov ecx, [0x0095F49C]
    W32(c.ecx + 0x7D0u, 0x2F5EF0u);  // 0030B530 mov dword ptr [ecx+0x7D0], 0x2F5EF0
    c.edx = R32(0x95F49Cu);  // 0030B53A mov edx, [0x0095F49C]
    W32(c.edx + 0x7D4u, 0x2F5E60u);  // 0030B540 mov dword ptr [edx+0x7D4], 0x2F5E60
    c.eax = R32(0x95F49Cu);  // 0030B54A mov eax, [0x0095F49C]
    W32(c.eax + 0x7D8u, 0x2FB4E0u);  // 0030B54F mov dword ptr [eax+0x7D8], 0x2FB4E0
    c.ecx = R32(0x95F49Cu);  // 0030B559 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x7DCu, 0x2F5E40u);  // 0030B55F mov dword ptr [ecx+0x7DC], 0x2F5E40
    c.edx = R32(0x95F49Cu);  // 0030B569 mov edx, [0x0095F49C]
    W32(c.edx + 0x7E0u, 0x2F62D0u);  // 0030B56F mov dword ptr [edx+0x7E0], 0x2F62D0
    c.eax = R32(0x95F49Cu);  // 0030B579 mov eax, [0x0095F49C]
    W32(c.eax + 0x7E4u, 0x2F5440u);  // 0030B57E mov dword ptr [eax+0x7E4], 0x2F5440
    c.ecx = R32(0x95F49Cu);  // 0030B588 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x7E8u, 0x2F5420u);  // 0030B58E mov dword ptr [ecx+0x7E8], 0x2F5420
    c.edx = R32(0x95F49Cu);  // 0030B598 mov edx, [0x0095F49C]
    W32(c.edx + 0x7ECu, 0x2F5400u);  // 0030B59E mov dword ptr [edx+0x7EC], 0x2F5400
    c.eax = R32(0x95F49Cu);  // 0030B5A8 mov eax, [0x0095F49C]
    W32(c.eax + 0x7F0u, 0x1EF6A0u);  // 0030B5AD mov dword ptr [eax+0x7F0], 0x1EF6A0
    c.ecx = R32(0x95F49Cu);  // 0030B5B7 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x8A0u, 0x1EEB81u);  // 0030B5BD mov dword ptr [ecx+0x8A0], 0x1EEB81
    c.edx = R32(0x95F49Cu);  // 0030B5C7 mov edx, [0x0095F49C]
    W32(c.edx + 0x89Cu, 0x2F5340u);  // 0030B5CD mov dword ptr [edx+0x89C], 0x2F5340
    c.eax = R32(0x95F49Cu);  // 0030B5D7 mov eax, [0x0095F49C]
    W32(c.eax + 0x7F4u, 0x2F5300u);  // 0030B5DC mov dword ptr [eax+0x7F4], 0x2F5300
    c.ecx = R32(0x95F49Cu);  // 0030B5E6 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x7F8u, 0x2F52F0u);  // 0030B5EC mov dword ptr [ecx+0x7F8], 0x2F52F0
    c.edx = R32(0x95F49Cu);  // 0030B5F6 mov edx, [0x0095F49C]
    W32(c.edx + 0x7FCu, 0x2F52E0u);  // 0030B5FC mov dword ptr [edx+0x7FC], 0x2F52E0
    c.eax = R32(0x95F49Cu);  // 0030B606 mov eax, [0x0095F49C]
    W32(c.eax + 0x8A4u, 0x2F5120u);  // 0030B60B mov dword ptr [eax+0x8A4], 0x2F5120
    c.ecx = R32(0x95F49Cu);  // 0030B615 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x378u, 0x2F51C0u);  // 0030B61B mov dword ptr [ecx+0x378], 0x2F51C0
    c.edx = R32(0x95F49Cu);  // 0030B625 mov edx, [0x0095F49C]
    W32(c.edx + 0x37Cu, 0x2F51B0u);  // 0030B62B mov dword ptr [edx+0x37C], 0x2F51B0
    c.eax = R32(0x95F49Cu);  // 0030B635 mov eax, [0x0095F49C]
    W32(c.eax + 0x354u, 0x2FD840u);  // 0030B63A mov dword ptr [eax+0x354], 0x2FD840
    c.ecx = R32(0x95F49Cu);  // 0030B644 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x358u, 0x2FB5A0u);  // 0030B64A mov dword ptr [ecx+0x358], 0x2FB5A0
    c.edx = R32(0x95F49Cu);  // 0030B654 mov edx, [0x0095F49C]
    W32(c.edx + 0x35Cu, 0x2FF500u);  // 0030B65A mov dword ptr [edx+0x35C], 0x2FF500
    c.eax = R32(0x95F49Cu);  // 0030B664 mov eax, [0x0095F49C]
    W32(c.eax + 0x360u, 0x2F6130u);  // 0030B669 mov dword ptr [eax+0x360], 0x2F6130
    c.ecx = R32(0x95F49Cu);  // 0030B673 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x364u, 0x2F6110u);  // 0030B679 mov dword ptr [ecx+0x364], 0x2F6110
    c.edx = R32(0x95F49Cu);  // 0030B683 mov edx, [0x0095F49C]
    W32(c.edx + 0x368u, 0x2F60F0u);  // 0030B689 mov dword ptr [edx+0x368], 0x2F60F0
    c.eax = R32(0x95F49Cu);  // 0030B693 mov eax, [0x0095F49C]
    W32(c.eax + 0x36Cu, 0x307FA0u);  // 0030B698 mov dword ptr [eax+0x36C], 0x307FA0
    c.ecx = R32(0x95F49Cu);  // 0030B6A2 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x370u, 0x2F51A0u);  // 0030B6A8 mov dword ptr [ecx+0x370], 0x2F51A0
    c.edx = R32(0x95F49Cu);  // 0030B6B2 mov edx, [0x0095F49C]
    W32(c.edx + 0x374u, 0x2F5190u);  // 0030B6B8 mov dword ptr [edx+0x374], 0x2F5190
    c.eax = R32(0x95F49Cu);  // 0030B6C2 mov eax, [0x0095F49C]
    W32(c.eax + 0x64u, 0x2FBE00u);  // 0030B6C7 mov dword ptr [eax+0x64], 0x2FBE00
    c.ecx = R32(0x95F49Cu);  // 0030B6CE mov ecx, [0x0095F49C]
    W32(c.ecx + 0x68u, 0x2FBD70u);  // 0030B6D4 mov dword ptr [ecx+0x68], 0x2FBD70
    c.edx = R32(0x95F49Cu);  // 0030B6DB mov edx, [0x0095F49C]
    W32(c.edx + 0x74u, 0x2FBC40u);  // 0030B6E1 mov dword ptr [edx+0x74], 0x2FBC40
    c.eax = R32(0x95F49Cu);  // 0030B6E8 mov eax, [0x0095F49C]
    W32(c.eax + 0x6Cu, 0x2FBCD0u);  // 0030B6ED mov dword ptr [eax+0x6C], 0x2FBCD0
    c.ecx = R32(0x95F49Cu);  // 0030B6F4 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x70u, 0x2FBBA0u);  // 0030B6FA mov dword ptr [ecx+0x70], 0x2FBBA0
    c.edx = R32(0x95F49Cu);  // 0030B701 mov edx, [0x0095F49C]
    W32(c.edx + 0x78u, 0x2FBEC0u);  // 0030B707 mov dword ptr [edx+0x78], 0x2FBEC0
    c.eax = R32(0x95F49Cu);  // 0030B70E mov eax, [0x0095F49C]
    W32(c.eax + 0x7Cu, 0x2FDB70u);  // 0030B713 mov dword ptr [eax+0x7C], 0x2FDB70
    c.ecx = R32(0x95F49Cu);  // 0030B71A mov ecx, [0x0095F49C]
    W32(c.ecx + 0x80u, 0x2FDB20u);  // 0030B720 mov dword ptr [ecx+0x80], 0x2FDB20
    c.edx = R32(0x95F49Cu);  // 0030B72A mov edx, [0x0095F49C]
    W32(c.edx + 0x8C8u, 0x236A70u);  // 0030B730 mov dword ptr [edx+0x8C8], 0x236A70
    c.eax = R32(0x95F49Cu);  // 0030B73A mov eax, [0x0095F49C]
    W32(c.eax + 0x8CCu, 0x238350u);  // 0030B73F mov dword ptr [eax+0x8CC], 0x238350
    c.ecx = R32(0x95F49Cu);  // 0030B749 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x8D0u, 0x236A20u);  // 0030B74F mov dword ptr [ecx+0x8D0], 0x236A20
    c.edx = R32(0x95F49Cu);  // 0030B759 mov edx, [0x0095F49C]
    W32(c.edx + 0x8D4u, 0x2F5110u);  // 0030B75F mov dword ptr [edx+0x8D4], 0x2F5110
    c.eax = R32(0x95F49Cu);  // 0030B769 mov eax, [0x0095F49C]
    W32(c.eax + 0x8D8u, 0x2F5100u);  // 0030B76E mov dword ptr [eax+0x8D8], 0x2F5100
    c.ecx = R32(0x95F49Cu);  // 0030B778 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x8DCu, 0x2F50F0u);  // 0030B77E mov dword ptr [ecx+0x8DC], 0x2F50F0
    c.edx = R32(0x95F49Cu);  // 0030B788 mov edx, [0x0095F49C]
    W32(c.edx + 0x8E0u, 0x2F50E0u);  // 0030B78E mov dword ptr [edx+0x8E0], 0x2F50E0
    c.eax = R32(0x95F49Cu);  // 0030B798 mov eax, [0x0095F49C]
    W32(c.eax + 0x8E4u, 0x300B30u);  // 0030B79D mov dword ptr [eax+0x8E4], 0x300B30
    c.ecx = R32(0x95F49Cu);  // 0030B7A7 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x8E8u, 0x2F6320u);  // 0030B7AD mov dword ptr [ecx+0x8E8], 0x2F6320
    c.edx = R32(0x95F49Cu);  // 0030B7B7 mov edx, [0x0095F49C]
    W32(c.edx + 0x8ECu, 0x2F5470u);  // 0030B7BD mov dword ptr [edx+0x8EC], 0x2F5470
    c.edi = R32(0x95F49Cu);  // 0030B7C7 mov edi, [0x0095F49C]
    c.edi = c.edi + 0x800u;  // 0030B7CD add edi, 0x800
    c.ecx = 0x27u;  // 0030B7D3 mov ecx, 0x27
    c.esi = 0x9270D0u;  // 0030B7D8 mov esi, 0x9270D0
    x86_rep_movs(c, kernel::g_base, 4);  // 0030B7DD rep movsd
    c.eax = R32(0x95F49Cu);  // 0030B7DF mov eax, [0x0095F49C]
    W32(c.eax + 0x8B4u, 0x2F53B0u);  // 0030B7E4 mov dword ptr [eax+0x8B4], 0x2F53B0
    c.ecx = R32(0x95F49Cu);  // 0030B7EE mov ecx, [0x0095F49C]
    W32(c.ecx + 0x8B8u, 0x2F5350u);  // 0030B7F4 mov dword ptr [ecx+0x8B8], 0x2F5350
    c.edx = R32(0x95F49Cu);  // 0030B7FE mov edx, [0x0095F49C]
    W32(c.edx + 0x79Cu, 0x144D0u);  // 0030B804 mov dword ptr [edx+0x79C], 0x144D0
    c.eax = R32(0x95F49Cu);  // 0030B80E mov eax, [0x0095F49C]
    W32(c.eax + 0x7A0u, 0x14590u);  // 0030B813 mov dword ptr [eax+0x7A0], 0x14590
    c.ecx = R32(0x95F49Cu);  // 0030B81D mov ecx, [0x0095F49C]
    W32(c.ecx + 0x2B4u, 0x234AE0u);  // 0030B823 mov dword ptr [ecx+0x2B4], 0x234AE0
    c.edx = R32(0x95F49Cu);  // 0030B82D mov edx, [0x0095F49C]
    W32(c.edx + 0x2B8u, 0x234AD0u);  // 0030B833 mov dword ptr [edx+0x2B8], 0x234AD0
    c.eax = R32(0x95F49Cu);  // 0030B83D mov eax, [0x0095F49C]
    W32(c.eax + 0x8F0u, 0x2C4110u);  // 0030B842 mov dword ptr [eax+0x8F0], 0x2C4110
    c.ecx = R32(0x95F49Cu);  // 0030B84C mov ecx, [0x0095F49C]
    W32(c.ecx + 0x8F4u, 0x2A8260u);  // 0030B852 mov dword ptr [ecx+0x8F4], 0x2A8260
    c.edx = R32(0x95F49Cu);  // 0030B85C mov edx, [0x0095F49C]
    W32(c.edx + 0x8F8u, 0x2C40C0u);  // 0030B862 mov dword ptr [edx+0x8F8], 0x2C40C0
    c.eax = R32(0x95F49Cu);  // 0030B86C mov eax, [0x0095F49C]
    W32(c.eax + 0x8FCu, 0x2C4070u);  // 0030B871 mov dword ptr [eax+0x8FC], 0x2C4070
    c.ecx = R32(0x95F49Cu);  // 0030B87B mov ecx, [0x0095F49C]
    W32(c.ecx + 0x904u, 0x2B74C0u);  // 0030B881 mov dword ptr [ecx+0x904], 0x2B74C0
    c.edx = R32(0x95F49Cu);  // 0030B88B mov edx, [0x0095F49C]
    W32(c.edx + 0x900u, 0x2CEAD0u);  // 0030B891 mov dword ptr [edx+0x900], 0x2CEAD0
    CallAt(c, 0x003094A0, 0x0030B8A0);  // 0030B89B call 0x003094A0
    CallAt(c, 0x00301DF0, 0x0030B8A5);  // 0030B8A0 call 0x00301DF0
    CallAt(c, 0x003088B0, 0x0030B8AA);  // 0030B8A5 call 0x003088B0
    c.eax = R32(0x95F49Cu);  // 0030B8AA mov eax, [0x0095F49C]
    W32(c.eax + 0xCF0u, 0x44BC0u);  // 0030B8AF mov dword ptr [eax+0xCF0], 0x44BC0
    c.ecx = R32(0x95F49Cu);  // 0030B8B9 mov ecx, [0x0095F49C]
    W32(c.ecx + 0xCF4u, 0x44BE0u);  // 0030B8BF mov dword ptr [ecx+0xCF4], 0x44BE0
    c.edx = R32(0x95F49Cu);  // 0030B8C9 mov edx, [0x0095F49C]
    W32(c.edx + 0xCF8u, 0x44CA0u);  // 0030B8CF mov dword ptr [edx+0xCF8], 0x44CA0
    c.eax = R32(0x95F49Cu);  // 0030B8D9 mov eax, [0x0095F49C]
    W32(c.eax + 0xCFCu, 0x44C10u);  // 0030B8DE mov dword ptr [eax+0xCFC], 0x44C10
    c.ecx = R32(0x95F49Cu);  // 0030B8E8 mov ecx, [0x0095F49C]
    W32(c.ecx + 0xD00u, 0x44D30u);  // 0030B8EE mov dword ptr [ecx+0xD00], 0x44D30
    c.edx = R32(0x95F49Cu);  // 0030B8F8 mov edx, [0x0095F49C]
    W32(c.edx + 0xD04u, 0x44DF0u);  // 0030B8FE mov dword ptr [edx+0xD04], 0x44DF0
    c.eax = R32(0x95F49Cu);  // 0030B908 mov eax, [0x0095F49C]
    W32(c.eax + 0xD08u, 0x44E10u);  // 0030B90D mov dword ptr [eax+0xD08], 0x44E10
    c.ecx = R32(0x95F49Cu);  // 0030B917 mov ecx, [0x0095F49C]
    W32(c.ecx + 0xD0Cu, 0x44E30u);  // 0030B91D mov dword ptr [ecx+0xD0C], 0x44E30
    c.edx = R32(0x95F49Cu);  // 0030B927 mov edx, [0x0095F49C]
    W32(c.edx + 0xD10u, 0x44E50u);  // 0030B92D mov dword ptr [edx+0xD10], 0x44E50
    c.eax = R32(0x95F49Cu);  // 0030B937 mov eax, [0x0095F49C]
    W32(c.eax + 0xD14u, 0x44E70u);  // 0030B93C mov dword ptr [eax+0xD14], 0x44E70
    c.ecx = R32(0x95F49Cu);  // 0030B946 mov ecx, [0x0095F49C]
    c.edi = Pop(c);  // 0030B94C pop edi
    W32(c.ecx + 0xD18u, 0x44E90u);  // 0030B94D mov dword ptr [ecx+0xD18], 0x44E90
    c.esi = Pop(c);  // 0030B957 pop esi
    return Ret(c);  // 0030B958 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0030ADB0) { decomp::G_SetupLevelScriptImports(ctx); }
