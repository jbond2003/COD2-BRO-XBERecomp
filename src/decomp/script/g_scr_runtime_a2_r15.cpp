// agent 2, round 15: the eight copies of the script hash maps' insert (stdext::hash_map::insert of Dinkumware, one
// per value type), drafted by tools/decomp/draft.py from the first copy and reviewed against each copy's listing
// (the copies differ only in their three callees); register for register (src/decomp/regs.h); checked with
// hand-built hash maps (tools/decomp/tests/a2_r15.h) and autotest.py.
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp {
namespace {

using namespace decomp::regs;

// HashMap_Insert (the copies below): (out, &value), this in ecx: the map (+0x08 the list's end node, +0x0C its
// size, +0x14 the bucket vector's begin, +0x18 its end, +0x20 the mask, +0x24 the buckets in use; nodes +0 next,
// +4 prev, +8 the key, sorted within a bucket). When the map holds four entries a bucket or more, one more bucket is
// split off (the vector doubled by kResize when it is full, the mask widened), its entries that hash to the new
// bucket moved to the list's end. Then the key's bucket is walked back from its end for the first node not above the
// key: the key found gives out = {node, 0}, else a node is bought before it (kBuyNode, the size checked by
// kCheckSize), the buckets that began at the old node moved to it, and out = {new node, 1}. B is the copy's address;
// the labels and comments are those of the first copy (0x17E680).
template <uint32_t B, uint32_t kResize, uint32_t kCheckSize, uint32_t kBuyNode>
void HashMap_Insert_a2_r15(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 0017E680 push ecx
    Push(c, c.ebx);  // 0017E681 push ebx
    Push(c, c.ebp);  // 0017E682 push ebp
    Push(c, c.esi);  // 0017E683 push esi
    c.esi = c.ecx;  // 0017E684 mov esi, ecx
    c.eax = R32(c.esi + 0xCu);  // 0017E686 mov eax, [esi+0x0C]
    Push(c, c.edi);  // 0017E689 push edi
    c.edi = R32(c.esi + 0x24u);  // 0017E68A mov edi, [esi+0x24]
    c.eax = c.eax >> 2u;  // 0017E68D shr eax, 0x02
    if (c.edi > c.eax) goto loc_0017E7E9;  // 0017E692 jnbe 0x0017E7E9
    c.edx = R32(c.esi + 0x14u);  // 0017E698 mov edx, [esi+0x14]
    ua = c.edx;
    c.ecx = c.esi + 0x10u;  // 0017E69D lea ecx, [esi+0x10]
    if (ua == 0) {  // 0017E6A0 jnz 0x0017E6A6
        c.eax = 0u;  // 0017E6A2 xor eax, eax
        goto loc_0017E6AE;  // 0017E6A4 jmp 0x0017E6AE
    }
    c.eax = R32(c.ecx + 0x8u);  // 0017E6A6 mov eax, [ecx+0x08]
    c.eax = c.eax - c.edx;  // 0017E6A9 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0017E6AB sar eax, 0x02
loc_0017E6AE:
    c.eax = c.eax - 1u;  // 0017E6AE dec eax
    if (c.eax > c.edi) goto loc_0017E6DC;  // 0017E6B1 jnbe 0x0017E6DC
    c.edx = R32(c.ecx + 0x4u);  // 0017E6B3 mov edx, [ecx+0x04]
    if (c.edx == 0) {  // 0017E6B8 jnz 0x0017E6BE
        c.eax = 0u;  // 0017E6BA xor eax, eax
        goto loc_0017E6C6;  // 0017E6BC jmp 0x0017E6C6
    }
    c.eax = R32(c.ecx + 0x8u);  // 0017E6BE mov eax, [ecx+0x08]
    c.eax = c.eax - c.edx;  // 0017E6C1 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0017E6C3 sar eax, 0x02
loc_0017E6C6:
    c.edx = R32(c.esi + 0x8u);  // 0017E6C6 mov edx, [esi+0x08]
    c.eax = c.eax + c.eax * 1 - 0x3u;  // 0017E6C9 lea eax, [eax+eax*1-0x03]
    W32(c.esi + 0x20u, c.eax);  // 0017E6CD mov [esi+0x20], eax
    Push(c, c.edx);  // 0017E6D0 push edx
    c.eax = c.eax + 0x2u;  // 0017E6D1 add eax, 0x02
    Push(c, c.eax);  // 0017E6D4 push eax
    CallAt(c, kResize, B + 0x5Au);  // 0017E6D5 call 0x0017DC30
    goto loc_0017E6EA;  // 0017E6DA jmp 0x0017E6EA
loc_0017E6DC:
    c.eax = R32(c.esi + 0x20u);  // 0017E6DC mov eax, [esi+0x20]
    if (c.eax >= c.edi) goto loc_0017E6EA;  // 0017E6E1 jnb 0x0017E6EA
    c.ecx = c.eax + c.eax * 1 + 0x1u;  // 0017E6E3 lea ecx, [eax+eax*1+0x01]
    W32(c.esi + 0x20u, c.ecx);  // 0017E6E7 mov [esi+0x20], ecx
loc_0017E6EA:
    c.eax = R32(c.esi + 0x20u);  // 0017E6EA mov eax, [esi+0x20]
    c.edx = R32(c.esi + 0x24u);  // 0017E6ED mov edx, [esi+0x24]
    c.ecx = R32(c.esi + 0x14u);  // 0017E6F0 mov ecx, [esi+0x14]
    c.eax = c.eax >> 1u;  // 0017E6F3 shr eax, 0x01
    c.edx = c.edx - c.eax;  // 0017E6F5 sub edx, eax
    c.edx = c.edx - 1u;  // 0017E6F7 dec edx
    c.ebx = c.edx * 4;  // 0017E6F8 lea ebx, [edx*4]
    c.edi = R32(c.ebx + c.ecx * 1);  // 0017E6FF mov edi, [ebx+ecx*1]
    c.eax = c.ebx + c.ecx * 1;  // 0017E702 lea eax, [ebx+ecx*1]
    ua = c.edi; ub = R32(c.eax + 0x4u);
    W32(c.esp + 0x10u, c.edx);  // 0017E708 mov [esp+0x10], edx
    if (ua == ub) goto loc_0017E7E6;  // 0017E70C jz 0x0017E7E6
loc_0017E712:
    c.eax = R32(c.edi + 0x8u);  // 0017E712 mov eax, [edi+0x08]
    c.ebp = R32(c.esi + 0x20u);  // 0017E715 mov ebp, [esi+0x20]
    c.eax = c.eax ^ 0xDEADBEEFu;  // 0017E718 xor eax, 0xDEADBEEF
    c.eax = c.eax & c.ebp;  // 0017E71D and eax, ebp
    if (c.eax == c.edx) {  // 0017E721 jnz 0x0017E72A
        c.edi = R32(c.edi);  // 0017E723 mov edi, [edi]
        goto loc_0017E7CC;  // 0017E725 jmp 0x0017E7CC
    }
    c.ebp = R32(c.edi);  // 0017E72A mov ebp, [edi]
    if (c.ebp == R32(c.esi + 0x8u)) goto loc_0017E7A2;  // 0017E72F jz 0x0017E7A2
    c.ecx = R32(c.esi + 0x14u);  // 0017E731 mov ecx, [esi+0x14]
    c.ecx = c.ecx + c.ebx;  // 0017E734 add ecx, ebx
    ua = c.edi; ub = R32(c.ecx);
    c.eax = c.edx;  // 0017E738 mov eax, edx
    if (ua != ub) goto loc_0017E75A;  // 0017E73A jnz 0x0017E75A
    c.esp = c.esp;  // 0017E73C lea esp, [esp]
loc_0017E740:
    ua = c.eax;
    c.ecx = R32(c.esi + 0x14u);  // 0017E742 mov ecx, [esi+0x14]
    c.ecx = c.ecx + c.eax * 4;  // 0017E745 lea ecx, [ecx+eax*4]
    W32(c.ecx, c.ebp);  // 0017E748 mov [ecx], ebp
    if (ua == 0) goto loc_0017E75A;  // 0017E74A jz 0x0017E75A
    c.ecx = R32(c.esi + 0x14u);  // 0017E74C mov ecx, [esi+0x14]
    c.eax = c.eax - 1u;  // 0017E74F dec eax
    c.ebx = R32(c.ecx + c.eax * 4);  // 0017E750 mov ebx, [ecx+eax*4]
    ua = c.edi; ub = c.ebx;
    c.ecx = c.ecx + c.eax * 4;  // 0017E755 lea ecx, [ecx+eax*4]
    if (ua == ub) goto loc_0017E740;  // 0017E758 jz 0x0017E740
loc_0017E75A:
    c.ebx = R32(c.esi + 0x8u);  // 0017E75A mov ebx, [esi+0x08]
    c.ecx = c.esi + 0x4u;  // 0017E75D lea ecx, [esi+0x04]
    // 0017E760 cmp ecx, ecx / 0017E762 jz 0x0017E76F: always taken (the list splices into itself), so its size check
    // (0017E764-0017E76B) never runs
    c.eax = R32(c.edi + 0x4u);  // 0017E76F mov eax, [edi+0x04]
    W32(c.eax, c.ebp);  // 0017E772 mov [eax], ebp
    c.ecx = R32(c.ebp + 0x4u);  // 0017E774 mov ecx, [ebp+0x04]
    W32(c.ecx, c.ebx);  // 0017E777 mov [ecx], ebx
    c.eax = R32(c.ebx + 0x4u);  // 0017E779 mov eax, [ebx+0x04]
    W32(c.eax, c.edi);  // 0017E77C mov [eax], edi
    c.eax = R32(c.ebx + 0x4u);  // 0017E77E mov eax, [ebx+0x04]
    c.ecx = R32(c.ebp + 0x4u);  // 0017E781 mov ecx, [ebp+0x04]
    W32(c.ebx + 0x4u, c.ecx);  // 0017E784 mov [ebx+0x04], ecx
    c.ecx = R32(c.edi + 0x4u);  // 0017E787 mov ecx, [edi+0x04]
    W32(c.ebp + 0x4u, c.ecx);  // 0017E78A mov [ebp+0x04], ecx
    W32(c.edi + 0x4u, c.eax);  // 0017E78D mov [edi+0x04], eax
    c.ecx = R32(c.esi + 0x24u);  // 0017E790 mov ecx, [esi+0x24]
    c.ebx = R32(c.esi + 0x14u);  // 0017E793 mov ebx, [esi+0x14]
    c.eax = R32(c.esi + 0x8u);  // 0017E796 mov eax, [esi+0x08]
    c.edi = R32(c.eax + 0x4u);  // 0017E799 mov edi, [eax+0x04]
    c.ecx = c.ebx + c.ecx * 4 + 0x4u;  // 0017E79C lea ecx, [ebx+ecx*4+0x04]
    W32(c.ecx, c.eax);  // 0017E7A0 mov [ecx], eax
loc_0017E7A2:
    c.eax = R32(c.esi + 0x24u);  // 0017E7A2 mov eax, [esi+0x24]
    if (c.edx >= c.eax) goto loc_0017E7C5;  // 0017E7A7 jnb 0x0017E7C5
    c.esp = c.esp;  // 0017E7A9 lea esp, [esp]
loc_0017E7B0:
    c.ecx = R32(c.esi + 0x14u);  // 0017E7B0 mov ecx, [esi+0x14]
    c.ebx = R32(c.ecx + c.eax * 4);  // 0017E7B3 mov ebx, [ecx+eax*4]
    ua = c.ebx; ub = R32(c.esi + 0x8u);
    c.ecx = c.ecx + c.eax * 4;  // 0017E7B9 lea ecx, [ecx+eax*4]
    if (ua != ub) goto loc_0017E7C5;  // 0017E7BC jnz 0x0017E7C5
    c.eax = c.eax - 1u;  // 0017E7BE dec eax
    ua = c.edx; ub = c.eax;
    W32(c.ecx, c.edi);  // 0017E7C1 mov [ecx], edi
    if (ua < ub) goto loc_0017E7B0;  // 0017E7C3 jb 0x0017E7B0
loc_0017E7C5:
    if (c.ebp == R32(c.esi + 0x8u)) goto loc_0017E7E6;  // 0017E7C8 jz 0x0017E7E6
    c.edi = c.ebp;  // 0017E7CA mov edi, ebp
loc_0017E7CC:
    c.eax = R32(c.esi + 0x14u);  // 0017E7CC mov eax, [esi+0x14]
    c.ebx = c.edx * 4;  // 0017E7CF lea ebx, [edx*4]
    c.ecx = R32(c.ebx + c.eax * 1 + 0x4u);  // 0017E7D6 mov ecx, [ebx+eax*1+0x04]
    ua = c.edi; ub = c.ecx;
    c.eax = c.ebx + c.eax * 1 + 0x4u;  // 0017E7DC lea eax, [ebx+eax*1+0x04]
    if (ua != ub) goto loc_0017E712;  // 0017E7E0 jnz 0x0017E712
loc_0017E7E6:
    W32(c.esi + 0x24u, R32(c.esi + 0x24u) + 1u);  // 0017E7E6 inc [esi+0x24]
loc_0017E7E9:
    c.ebp = R32(c.esp + 0x1Cu);  // 0017E7E9 mov ebp, [esp+0x1C]
    c.edx = R32(c.ebp);  // 0017E7ED mov edx, [ebp]
    c.ecx = R32(c.esi + 0x20u);  // 0017E7F0 mov ecx, [esi+0x20]
    c.edi = R32(c.esi + 0x24u);  // 0017E7F3 mov edi, [esi+0x24]
    c.eax = c.edx;  // 0017E7F6 mov eax, edx
    c.eax = c.eax ^ 0xDEADBEEFu;  // 0017E7F8 xor eax, 0xDEADBEEF
    c.eax = c.eax & c.ecx;  // 0017E7FD and eax, ecx
    if (c.edi <= c.eax) {  // 0017E801 jnbe 0x0017E80C
        c.ecx = c.ecx >> 1u;  // 0017E803 shr ecx, 0x01
        c.edi = c.edi | 0xFFFFFFFFu;  // 0017E805 or edi, 0xFFFFFFFF
        c.edi = c.edi - c.ecx;  // 0017E808 sub edi, ecx
        c.eax = c.eax + c.edi;  // 0017E80A add eax, edi
    }
    c.ecx = R32(c.esi + 0x14u);  // 0017E80C mov ecx, [esi+0x14]
    c.ebx = c.eax * 4;  // 0017E80F lea ebx, [eax*4]
    c.edi = R32(c.ecx + c.ebx * 1 + 0x4u);  // 0017E816 mov edi, [ecx+ebx*1+0x04]
    W32(c.esp + 0x1Cu, c.eax);  // 0017E81A mov [esp+0x1C], eax
    c.eax = c.ecx + c.ebx * 1;  // 0017E81E lea eax, [ecx+ebx*1]
    if (c.edi == R32(c.eax)) goto loc_0017E839;  // 0017E823 jz 0x0017E839
loc_0017E825:
    c.edi = R32(c.edi + 0x4u);  // 0017E825 mov edi, [edi+0x04]
    if (R32(c.edi + 0x8u) <= c.edx) goto loc_0017E8A9;  // 0017E82B jbe 0x0017E8A9
    c.eax = R32(c.esi + 0x14u);  // 0017E82D mov eax, [esi+0x14]
    c.ecx = R32(c.eax + c.ebx * 1);  // 0017E830 mov ecx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 0017E833 add eax, ebx
    if (c.edi != c.ecx) goto loc_0017E825;  // 0017E837 jnz 0x0017E825
loc_0017E839:
    c.edx = R32(c.edi + 0x4u);  // 0017E839 mov edx, [edi+0x04]
    Push(c, c.ebp);  // 0017E83C push ebp
    Push(c, c.edx);  // 0017E83D push edx
    c.ecx = c.esi + 0x4u;  // 0017E83E lea ecx, [esi+0x04]
    Push(c, c.edi);  // 0017E841 push edi
    CallAt(c, kBuyNode, B + 0x1C7u);  // 0017E842 call 0x0017BC40
    Push(c, 0x1u);  // 0017E847 push 0x01
    c.ecx = c.esi + 0x4u;  // 0017E849 lea ecx, [esi+0x04]
    c.ebp = c.eax;  // 0017E84C mov ebp, eax
    CallAt(c, kCheckSize, B + 0x1D3u);  // 0017E84E call 0x0017D8D0
    W32(c.edi + 0x4u, c.ebp);  // 0017E853 mov [edi+0x04], ebp
    c.eax = R32(c.ebp + 0x4u);  // 0017E856 mov eax, [ebp+0x04]
    W32(c.eax, c.ebp);  // 0017E859 mov [eax], ebp
    c.eax = R32(c.esi + 0x14u);  // 0017E85B mov eax, [esi+0x14]
    c.edx = R32(c.eax + c.ebx * 1);  // 0017E85E mov edx, [eax+ebx*1]
    c.ecx = R32(c.edi + 0x4u);  // 0017E861 mov ecx, [edi+0x04]
    c.eax = c.eax + c.ebx;  // 0017E864 add eax, ebx
    if (c.edi != c.edx) goto loc_0017E897;  // 0017E868 jnz 0x0017E897
    c.ebx = c.ebx;  // 0017E86A lea ebx, [ebx]
loc_0017E870:
    c.eax = R32(c.esi + 0x14u);  // 0017E870 mov eax, [esi+0x14]
    c.eax = c.eax + c.ebx;  // 0017E873 add eax, ebx
    W32(c.eax, c.ecx);  // 0017E875 mov [eax], ecx
    c.eax = R32(c.esp + 0x1Cu);  // 0017E877 mov eax, [esp+0x1C]
    if (c.eax == 0) goto loc_0017E897;  // 0017E87D jz 0x0017E897
    c.eax = c.eax - 1u;  // 0017E87F dec eax
    W32(c.esp + 0x1Cu, c.eax);  // 0017E880 mov [esp+0x1C], eax
    c.ebx = c.eax * 4;  // 0017E884 lea ebx, [eax*4]
    c.eax = R32(c.esi + 0x14u);  // 0017E88B mov eax, [esi+0x14]
    c.edx = R32(c.eax + c.ebx * 1);  // 0017E88E mov edx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 0017E891 add eax, ebx
    if (c.edi == c.edx) goto loc_0017E870;  // 0017E895 jz 0x0017E870
loc_0017E897:
    c.eax = R32(c.esp + 0x18u);  // 0017E897 mov eax, [esp+0x18]
    c.edi = Pop(c);  // 0017E89B pop edi
    c.esi = Pop(c);  // 0017E89C pop esi
    c.ebp = Pop(c);  // 0017E89D pop ebp
    W32(c.eax, c.ecx);  // 0017E89E mov [eax], ecx
    W8(c.eax + 0x4u, uint8_t(0x1u));  // 0017E8A0 mov byte ptr [eax+0x04], 0x01
    c.ebx = Pop(c);  // 0017E8A4 pop ebx
    c.ecx = Pop(c);  // 0017E8A5 pop ecx
    return Ret(c, 0x8);  // 0017E8A6 ret 0x08
loc_0017E8A9:
    if (R32(c.edi + 0x8u) == c.edx) goto loc_0017E8AF;  // 0017E8A9 jnb 0x0017E8AF (flags of the cmp [edi+0x08], edx at 0x17E828: below or equal, and not below)
    c.edi = R32(c.edi);  // 0017E8AB mov edi, [edi]
    goto loc_0017E839;  // 0017E8AD jmp 0x0017E839
loc_0017E8AF:
    c.eax = R32(c.esp + 0x18u);  // 0017E8AF mov eax, [esp+0x18]
    W32(c.eax, c.edi);  // 0017E8B3 mov [eax], edi
    c.edi = Pop(c);  // 0017E8B5 pop edi
    c.esi = Pop(c);  // 0017E8B6 pop esi
    c.ebp = Pop(c);  // 0017E8B7 pop ebp
    W8(c.eax + 0x4u, uint8_t(0x0u));  // 0017E8B8 mov byte ptr [eax+0x04], 0x00
    c.ebx = Pop(c);  // 0017E8BC pop ebx
    c.ecx = Pop(c);  // 0017E8BD pop ecx
    return Ret(c, 0x8);  // 0017E8BE ret 0x08
}


// std_list_InsertRange (0017E210): (where, first, last, unused), this in ecx: each node of [first, last) copied
// before where: a node bought with where and its prev (0x17cd90, the value at +8), the size checked (0x17d8d0, 1),
// and linked in (ret 0x10; the catch of the game's try block, which frees the nodes on a throw, is not reached here)
void std_list_InsertRange(X86Context& c) {
    Push(c, c.ebp);  // 0017E210 push ebp
    c.ebp = c.esp;  // 0017E211 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 0017E213 push 0xFFFFFFFF
    Push(c, 0x36F620u);  // 0017E215 push 0x36F620
    c.eax = R32(c.fs_base);  // 0017E21A mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0017E220 push eax
    W32(c.fs_base, c.esp);  // 0017E221 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0017E228 sub esp, 0x0C
    Push(c, c.ebx);  // 0017E22B push ebx
    c.ebx = R32(c.ebp + 0x8u);  // 0017E22C mov ebx, [ebp+0x08]
    Push(c, c.esi);  // 0017E22F push esi
    c.esi = R32(c.ebp + 0xCu);  // 0017E230 mov esi, [ebp+0x0C]
    Push(c, c.edi);  // 0017E233 push edi
    W32(c.ebp - 0x10u, c.esp);  // 0017E234 mov [ebp-0x10], esp
    W32(c.ebp - 0x14u, c.ecx);  // 0017E237 mov [ebp-0x14], ecx
    W32(c.ebp - 0x18u, c.esi);  // 0017E23A mov [ebp-0x18], esi
    W32(c.ebp - 0x4u, 0x0u);  // 0017E23D mov dword ptr [ebp-0x04], 0x00
loc_0017E244:
    if (c.esi != R32(c.ebp + 0x10u)) {  // 0017E247 jz 0x0017E2A3
        c.ecx = R32(c.ebp - 0x14u);  // 0017E249 mov ecx, [ebp-0x14]
        c.eax = c.esi + 0x8u;  // 0017E24C lea eax, [esi+0x08]
        Push(c, c.eax);  // 0017E24F push eax
        c.eax = R32(c.ebx + 0x4u);  // 0017E250 mov eax, [ebx+0x04]
        Push(c, c.eax);  // 0017E253 push eax
        Push(c, c.ebx);  // 0017E254 push ebx
        CallAt(c, 0x0017CD90, 0x0017E25A);  // 0017E255 call 0x0017CD90
        c.ecx = R32(c.ebp - 0x14u);  // 0017E25A mov ecx, [ebp-0x14]
        Push(c, 0x1u);  // 0017E25D push 0x01
        c.edi = c.eax;  // 0017E25F mov edi, eax
        CallAt(c, 0x0017D8D0, 0x0017E266);  // 0017E261 call 0x0017D8D0
        W32(c.ebx + 0x4u, c.edi);  // 0017E266 mov [ebx+0x04], edi
        c.ecx = R32(c.edi + 0x4u);  // 0017E269 mov ecx, [edi+0x04]
        W32(c.ecx, c.edi);  // 0017E26C mov [ecx], edi
        c.esi = R32(c.esi);  // 0017E26E mov esi, [esi]
        W32(c.ebp + 0xCu, c.esi);  // 0017E270 mov [ebp+0x0C], esi
        goto loc_0017E244;  // 0017E273 jmp 0x0017E244
    }
    c.ecx = R32(c.ebp - 0xCu);  // 0017E2A3 mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 0017E2A6 pop edi
    c.esi = Pop(c);  // 0017E2A7 pop esi
    W32(c.fs_base, c.ecx);  // 0017E2A8 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0017E2AF pop ebx
    c.esp = c.ebp;  // 0017E2B0 mov esp, ebp
    c.ebp = Pop(c);  // 0017E2B2 pop ebp
    return Ret(c, 0x10);  // 0017E2B3 ret 0x10
}
// std_list_InsertRange_5 (0017F910): the same for another value type (nodes bought by 0x17f6b0)
void std_list_InsertRange_5(X86Context& c) {
    Push(c, c.ebp);  // 0017F910 push ebp
    c.ebp = c.esp;  // 0017F911 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 0017F913 push 0xFFFFFFFF
    Push(c, 0x36F7F0u);  // 0017F915 push 0x36F7F0
    c.eax = R32(c.fs_base);  // 0017F91A mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0017F920 push eax
    W32(c.fs_base, c.esp);  // 0017F921 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0017F928 sub esp, 0x0C
    Push(c, c.ebx);  // 0017F92B push ebx
    c.ebx = R32(c.ebp + 0x8u);  // 0017F92C mov ebx, [ebp+0x08]
    Push(c, c.esi);  // 0017F92F push esi
    c.esi = R32(c.ebp + 0xCu);  // 0017F930 mov esi, [ebp+0x0C]
    Push(c, c.edi);  // 0017F933 push edi
    W32(c.ebp - 0x10u, c.esp);  // 0017F934 mov [ebp-0x10], esp
    W32(c.ebp - 0x14u, c.ecx);  // 0017F937 mov [ebp-0x14], ecx
    W32(c.ebp - 0x18u, c.esi);  // 0017F93A mov [ebp-0x18], esi
    W32(c.ebp - 0x4u, 0x0u);  // 0017F93D mov dword ptr [ebp-0x04], 0x00
loc_0017F944:
    if (c.esi != R32(c.ebp + 0x10u)) {  // 0017F947 jz 0x0017F9A3
        c.ecx = R32(c.ebp - 0x14u);  // 0017F949 mov ecx, [ebp-0x14]
        c.eax = c.esi + 0x8u;  // 0017F94C lea eax, [esi+0x08]
        Push(c, c.eax);  // 0017F94F push eax
        c.eax = R32(c.ebx + 0x4u);  // 0017F950 mov eax, [ebx+0x04]
        Push(c, c.eax);  // 0017F953 push eax
        Push(c, c.ebx);  // 0017F954 push ebx
        CallAt(c, 0x0017F6B0, 0x0017F95A);  // 0017F955 call 0x0017F6B0
        c.ecx = R32(c.ebp - 0x14u);  // 0017F95A mov ecx, [ebp-0x14]
        Push(c, 0x1u);  // 0017F95D push 0x01
        c.edi = c.eax;  // 0017F95F mov edi, eax
        CallAt(c, 0x0017D8D0, 0x0017F966);  // 0017F961 call 0x0017D8D0
        W32(c.ebx + 0x4u, c.edi);  // 0017F966 mov [ebx+0x04], edi
        c.ecx = R32(c.edi + 0x4u);  // 0017F969 mov ecx, [edi+0x04]
        W32(c.ecx, c.edi);  // 0017F96C mov [ecx], edi
        c.esi = R32(c.esi);  // 0017F96E mov esi, [esi]
        W32(c.ebp + 0xCu, c.esi);  // 0017F970 mov [ebp+0x0C], esi
        goto loc_0017F944;  // 0017F973 jmp 0x0017F944
    }
    c.ecx = R32(c.ebp - 0xCu);  // 0017F9A3 mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 0017F9A6 pop edi
    c.esi = Pop(c);  // 0017F9A7 pop esi
    W32(c.fs_base, c.ecx);  // 0017F9A8 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0017F9AF pop ebx
    c.esp = c.ebp;  // 0017F9B0 mov esp, ebp
    c.ebp = Pop(c);  // 0017F9B2 pop ebp
    return Ret(c, 0x10);  // 0017F9B3 ret 0x10
}

// HashMap_Insert_2 (0017E680): HashMap_Insert of one value type (resize 0x0017DC30, size check 0x0017D8D0, node 0x0017BC40)
void HashMap_Insert_2(X86Context& c) { HashMap_Insert_a2_r15<0x0017E680u, 0x0017DC30u, 0x0017D8D0u, 0x0017BC40u>(c); }
// HashMap_Insert_3 (0017E8D0): HashMap_Insert of one value type (resize 0x0017DDD0, size check 0x0017D8D0, node 0x0017CD90)
void HashMap_Insert_3(X86Context& c) { HashMap_Insert_a2_r15<0x0017E8D0u, 0x0017DDD0u, 0x0017D8D0u, 0x0017CD90u>(c); }
// HashMap_Insert_4 (0017FA30): HashMap_Insert of one value type (resize 0x0017E370, size check 0x0017D5E0, node 0x0017F320)
void HashMap_Insert_4(X86Context& c) { HashMap_Insert_a2_r15<0x0017FA30u, 0x0017E370u, 0x0017D5E0u, 0x0017F320u>(c); }
// HashMap_Insert_5 (0017FC80): HashMap_Insert of one value type (resize 0x0017DCA0, size check 0x0017D5E0, node 0x0017F3B0)
void HashMap_Insert_5(X86Context& c) { HashMap_Insert_a2_r15<0x0017FC80u, 0x0017DCA0u, 0x0017D5E0u, 0x0017F3B0u>(c); }
// HashMap_Insert_6 (00180380): HashMap_Insert of one value type (resize 0x0017DDD0, size check 0x0017D8D0, node 0x0017F610)
void HashMap_Insert_6(X86Context& c) { HashMap_Insert_a2_r15<0x00180380u, 0x0017DDD0u, 0x0017D8D0u, 0x0017F610u>(c); }
// HashMap_Insert_7 (001805D0): HashMap_Insert of one value type (resize 0x0017DDD0, size check 0x0017D8D0, node 0x0017F6B0)
void HashMap_Insert_7(X86Context& c) { HashMap_Insert_a2_r15<0x001805D0u, 0x0017DDD0u, 0x0017D8D0u, 0x0017F6B0u>(c); }
// HashMap_Insert_8 (00180B30): HashMap_Insert of one value type (resize 0x0017DBC0, size check 0x0017D5E0, node 0x00180A10)
void HashMap_Insert_8(X86Context& c) { HashMap_Insert_a2_r15<0x00180B30u, 0x0017DBC0u, 0x0017D5E0u, 0x00180A10u>(c); }
// HashMap_Insert_9 (00180D80): HashMap_Insert of one value type (resize 0x0017DD10, size check 0x0017D5E0, node 0x00180AA0)
void HashMap_Insert_9(X86Context& c) { HashMap_Insert_a2_r15<0x00180D80u, 0x0017DD10u, 0x0017D5E0u, 0x00180AA0u>(c); }

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0017E680) { decomp::HashMap_Insert_2(ctx); }
DECOMP_FUNC(0017E8D0) { decomp::HashMap_Insert_3(ctx); }
DECOMP_FUNC(0017FA30) { decomp::HashMap_Insert_4(ctx); }
DECOMP_FUNC(0017FC80) { decomp::HashMap_Insert_5(ctx); }
DECOMP_FUNC(00180380) { decomp::HashMap_Insert_6(ctx); }
DECOMP_FUNC(001805D0) { decomp::HashMap_Insert_7(ctx); }
DECOMP_FUNC(00180B30) { decomp::HashMap_Insert_8(ctx); }
DECOMP_FUNC(00180D80) { decomp::HashMap_Insert_9(ctx); }
DECOMP_FUNC(0017E210) { decomp::std_list_InsertRange(ctx); }
DECOMP_FUNC(0017F910) { decomp::std_list_InsertRange_5(ctx); }
