#!/usr/bin/env python3
"""The branch search for large functions: tools/decomp/autotest.py (its options are below) with a stronger search, for
functions of 300 and more instructions. What is new against autotest.py, autotest.h and dtest.h one folder up:
  - about ten times the runs a second (the memory the children share is mapped from files, so a fork is cheap)
  - up to 640 stand-in results set by call number, and memory a stand-in call writes (dt::Poke)
  - an indirect call's target made a stand-in function that pops what that call site needs (pops.json: the sites whose
    callee pops, by return address; made by site_pops.py)
  - a fault mended from the value read last, an index made small when no pointer explains the address
  - the inputs a compare depends on found by changing each place a little (Influence), then solved for
  - callees that the runtime or the port defines are stood in by the linker (STANDIN_HOST)
  - the real _chkstk runs (DT_REAL_CHKSTK): stood in, it left esp alone and the frames of its callers overlapped
  - a stand-in behind a pointer returns a float on the x87 stack where the code after the call takes one from there
  - without --strict (a decomp not written register for register) a stand-in's write into the original's frame goes to
    the same place of the decomp's, by the argument that points at it
  - a function that the recompiler cut in pieces, because a constant in the code looks like a code address, is joined
    again by address (pieces.json), so that its branches are measured as a whole
  - a run that faulted but took a new direction is a start for the search, never a case to compare
  AT_END=N in the environment: a run ends at its Nth stand-in call (500), for functions that loop until something changes
  AT_STAND_ALL=1: without --strict, every callee stood in, for a decomp that calls all of them by address
  AT_DEEP=1: arguments 9-16 made up too, and many inputs mended a little in place of a few mended long (a function that
  loops over a count, or takes more than 8 arguments)
  AT_REAL=1: the same, but the decompiled callees that the decomp calls directly in C++, past their stand-ins, run as they are
  in both runs (they are found by comparing the two runs' calls, then the inputs are searched again; the report names them).
  AT_REAL=all: every decompiled direct callee runs as it is (a caller that counts on a register its callee keeps)
  AT_QUICK=N: a function's compare ends at its Nth case that differs or does not end (it has not passed by then)
  Not register for register, so replayed without --strict: 0001DE20 002A9140 002B7E40 002B8F50 002CC880 002D60D0
  002E01A0 (these with AT_STAND_ALL=1) and 002820F0 (without it)
  --seeds DIR (start from saved cases), --seed N (another random run), --jobs N (functions at a time)
  .local/large/min/ADDR.txt: the kept cases cut down; tools/decomp/large/cases holds those of the functions done, run
  again with: python3 tools/decomp/large/autotest.py ADDR... --snap SNAP --no-hand --strict --replay tools/decomp/large/cases

autotest.py ADDR... --snap SNAPSHOT: branch-covering made-up cases for decompiled functions, found by search
(METHOD.md, "Branch-covering cases").

For each function it reads the generated body (generated/game, sub_ADDR), numbers every direction of every
conditional branch (taken / not taken) and every switch case, and writes an instrumented copy of the body (the
"probe") that marks the directions a run takes and logs compare operands, memory reads and indirect call targets.
It writes a test file (.local/autotest/at_tests.cpp) with the probes, stand-ins for the callees the suites do not
stand in for yet, and the hand-written suites of tools/decomp/tests (all.cpp), and runs it with dtest_run.sh on the
snapshot. In it (tools/decomp/autotest.h) the hand-written cases are measured first (their DT_CASE runs the probe as
the original), then each function's inputs are searched until every direction is taken or the budget is spent, and
the kept inputs are compared original against decomp through the checker. Prints a report per function: directions
taken by the hand-written cases and by the search, out of all, the compare result, and each direction not taken with
its instruction and generated line.

  --snap FILE     the snapshot (tools/decomp/dtest_snap.sh); default .local/autotest/snap.bin
  --execs N       search runs per function (default 4000)        --secs S   seconds per function (default 40)
  --extra N       variants of the kept inputs added to the compared cases (default 40)
  --no-hand       do not run the hand-written suites (no "hand" numbers)
  --hand-listed   build and run only the hand-written suites that hold cases of the listed functions (their headers
                  of tools/decomp/tests, with standins.h, in place of all of all.cpp): the "hand" numbers of those
                  functions in a fraction of the time
  --corpus DIR    write each function's cases to DIR/ADDR.txt (default .local/autotest/corpus)
  --replay DIR    compare the cases saved in DIR instead of searching
  --gen-only      write the files, do not build or run
  --verbose       print each kept input's coverage as the search goes
  --random        a baseline: fresh random inputs only (as many runs), no search
  --strict        stand-ins log every register, return address and stack word, as in the hand-written suites
                  (default: only the registers and arguments each callee reads, frame addresses as one marker)
env: CXX and DTEST_GEN as for dtest_run.sh (the compiler line, the generated objects' folder)
"""
import glob, json, os, pickle, re, struct, subprocess, sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.environ.get('AT_ROOT', os.path.dirname(os.path.dirname(os.path.dirname(HERE))))
TAG = os.environ.get('AT_TAG', 'L')
RUNDIR = os.environ.get('AT_RUNDIR', '.local/dtest')  # where AT_RUNNER (dtest_run.sh) builds and runs
GEN = os.path.join(ROOT, 'generated/game')
OUT = os.path.join(ROOT, '.local/large')
XBE = os.path.join(ROOT, 'assets/default.xbe')
if not os.path.exists(XBE):
    XBE = os.path.join(ROOT, 'assets/assets/default.xbe')

IF_RE = re.compile(r'^(\s*)if \((.*)\) \{ (X86_BARRIER\(\); )?goto (loc_\w+); \}$')
CASE_RE = re.compile(r'^(\s*)case (0x[0-9A-F]+)u: (.*)$')
SWITCH_RE = re.compile(r'^(\s*)switch \((.*)\) \{$')
INSN_RE = re.compile(r'^\s*// ([0-9A-F]{8}) (.*)$')


STUB_BAD = set()


class Image:
    """the xbe's sections, to read the jump tables and the constants the body names"""
    def __init__(self, path):
        self.data, self.secs = b'', []
        if not os.path.exists(path):
            return
        d = self.data = open(path, 'rb').read()
        base = struct.unpack_from('<I', d, 0x104)[0]
        n, sh = struct.unpack_from('<II', d, 0x11C)
        for i in range(n):
            fl, va, vs, ra, rs, na = struct.unpack_from('<IIIIII', d, sh - base + i * 56)
            self.secs.append((va, vs, ra, rs))

    def dword(self, va):
        for v, vs, ra, rs in self.secs:
            if v <= va and va + 4 <= v + min(vs, rs):
                return struct.unpack_from('<I', self.data, ra + va - v)[0]
        return None


def cut_parts(a):
    """the functions the recompiler cut in pieces that run on into each other (.. large/pieces.json)"""
    p = os.path.join(HERE, 'pieces.json')
    return [int(x, 16) for x in json.load(open(p)).get('%08X' % a, [])] if os.path.exists(p) else []


def bodies(addrs):
    """{addr: (file, first line number, [lines])} of the generated functions; one that was cut in pieces is joined
    again by address (a jump into a piece becomes a goto), so that its branches are measured as a whole"""
    out = bodies1(addrs)
    for a in addrs:
        parts = cut_parts(a)
        if not parts or a not in out:
            continue
        sub = bodies1(parts)
        sub[a] = out[a]
        first = next(i for i, l in enumerate(out[a][2]) if re.match(r'\t// [0-9A-F]{8} ', l))
        head, code, labels = out[a][2][:first], {}, set(parts)
        # an exception frame's try goes round the whole
        tail = ['\t} catch (const X86Resume& r) {', '\t\tif (r.esp >= x86_frame) throw;', '\t\tx86_resume(ctx, base, r);', '\t}']
        framed = '\ttry {' in head
        if not framed and any('\ttry {' in sub[q][2] for q in parts):  # a piece alone has the frame
            framed = True
            head = head + ['\tconst uint32_t x86_frame = ctx.esp;', '\ttry {']
        for q in [a] + parts:
            va = None
            ls = sub[q][2][1:-1]
            if ls[-4:] == tail:
                ls = ls[:-4]
            for l in ls:
                m = re.match(r'\t// ([0-9A-F]{8}) ', l)
                if m:
                    va = int(m.group(1), 16) if int(m.group(1), 16) not in code else None
                    if va is not None:
                        code[va] = [l]
                elif va is not None and not l.startswith('loc_'):
                    code[va].append(re.sub(r'\{ X86_SAVE_FLAGS\(\); sub_([0-9A-F]{8})\(ctx, base\); return; \}', lambda k: 'goto loc_%s;' % k.group(1)
                                           if int(k.group(1), 16) in parts else k.group(0), l))
        text = []
        for l in sum(code.values(), []):
            labels |= {int(x, 16) for x in re.findall(r'goto loc_([0-9A-F]{8});', l)}
        for va in sorted(code):
            # a label on filler bytes belongs to the next instruction
            here = [x for x in labels if x <= va]
            text += ['loc_%08X:;' % x for x in here]
            labels -= set(here)
            text += code[va]
        assert not labels, (hex(a), labels)
        out[a] = (out[a][0], out[a][1], head + text + (tail if framed else []) + ['}'])
    return out


def bodies1(addrs):
    """the generated functions as they are"""
    pats = ['X86_FUNC(__imp__sub_%08X) {' % a for a in addrs]
    r = subprocess.run(['grep', '-l', '-F'] + sum([['-e', p] for p in pats], []) + sorted(glob.glob(GEN + '/x86_recomp.*.cpp')),
                       capture_output=True, text=True).stdout.split()
    out = {}
    want = {p: a for p, a in zip(pats, addrs)}
    for f in r:
        lines = open(f, errors='replace').read().split('\n')
        for i, l in enumerate(lines):
            if l in want:
                e = next(j for j in range(i, len(lines)) if lines[j] == '}')
                out[want[l]] = (f, i + 1, lines[i:e + 1])
    return out


def ret_stub():
    """a function that only returns (a known target for a made-up indirect call)"""
    for f in sorted(glob.glob(GEN + '/x86_recomp.*.cpp'))[:40]:
        src = open(f, errors='replace').read()
        for m in re.finditer(r'X86_FUNC\(__imp__sub_([0-9A-F]{8})\) \{\n((?:.*\n){1,8}?)\}\n', src):
            ins = re.findall(r'// [0-9A-F]{8} (.*)', m.group(2))
            if ins == ['ret']:
                return int(m.group(1), 16)
    return 0


X87OP = {'d + s': 'Add', 's + d': 'Add', 'd * s': 'Mul', 's * d': 'Mul', 'd - s': 'Sub', 's - d': 'SubR', 'd / s': 'Div', 's / d': 'DivR'}


def cpu_nan(l):
    """AT_CPU_NAN: a line of the original with the CPU's choice of NaN when both operands are one (decomp/fpu.h): the
    generated a + b and a * b leave it to the host compiler, and then the reference is not what the game does"""
    l = re.sub(r'(x87_push\(ctx, )(?:\(double\)X86_MEMF(32)|X86_MEMF(64))\(ea\)', lambda q: q[1] + 'decomp::regs::Ld%s(ea)' % ('F' if q[2] else 'D'), l)
    if 'double d = ' in l:
        m = re.search(r'double s = (?:\(double\))?X86_MEMF(32|64)\(ea\);', l)
        snan = ', decomp::regs::IsSNaN(uint%s_t(X86_MEM%s(ea)))' % (m[1], m[1]) if m else ''
        l = re.sub(r'\(([ds] [-+*/] [ds])\)', lambda q: 'decomp::regs::X87%s(d, s%s)' % (X87OP[q[1]], snan) if q[1] in X87OP else q[0], l)
    return re.sub(r'(\.f\[\w\] = )a ([+*]) b;', lambda q: q[1] + 'decomp::regs::%s(a, b);' % ('AddSS' if q[2] == '+' else 'MulSS'), l)


def probe(addr, body, img):
    """the instrumented copy, the directions [(addr, insn, which, line)], pair, switch indices, constants"""
    f, first, lines = body
    out, dirs, pair, sw, consts = [], [], [], [], set()
    last = ('', '')
    cases_of = {}  # switch first dir -> table
    bytemap = {}   # switch first dir -> the byte table its index comes from
    hist = []      # (instruction, its comment's place in out)
    cur_switch = None
    for n, l in enumerate(lines):
        line = first + n
        if n == 0:
            out.append('static void at_probe_%08X(X86Context& __restrict ctx, uint8_t* base) {' % addr)
            continue
        m = INSN_RE.match(l)
        if m:
            hist.append((m.group(2), len(out)))
            last = (m.group(1), m.group(2))
            if m.group(2).startswith('set') and re.search(r'\bca\b', lines[n + 1]):
                l += '\n\tat::Cc(ca, cb);'
            for c in re.findall(r'0x([0-9A-Fa-f]+)', m.group(2)):
                v = int(c, 16) & 0xFFFFFFFF
                consts.add(v)
                dv = img.dword(v) if 0x7B2FE0 <= v < 0x98FB80 else None
                if dv is not None:
                    consts.add(dv)
            for c in re.findall(r'(?<![\w.])(-?\d+)(?![\w.])', m.group(2).split(' ', 1)[-1]):
                consts.add(int(c) & 0xFFFFFFFF)
        m = IF_RE.match(l)
        if m:
            k = len(dirs)
            dirs.append((last[0], last[1], 'taken', line))
            dirs.append((last[0], last[1], 'not taken', line))
            pair += [k + 1, k]
            l = '%sif (%s) { at::Hit(%d, ca, cb); %sgoto %s; } at::Hit(%d, ca, cb);' % (m.group(1), m.group(2), k, m.group(3) or '', m.group(4), k + 1)
        m = SWITCH_RE.match(l)
        if m:
            cur_switch = len(dirs)
            t = re.search(r'ctx\.(\w+) \* 4u \+ 0x([0-9A-F]+)u', m.group(2))
            if t:
                cases_of[cur_switch] = int(t.group(2), 16)
                b = re.match(r'movzx (\w+), byte ptr \[(\w+)\+0x([0-9A-F]+)\]$', hist[-2][0]) if len(hist) > 1 else None
                if b and b.group(1) == t.group(1):
                    # the index is a byte of a table at the input register: log that register, before the movzx
                    bytemap[cur_switch] = int(b.group(3), 16)
                    out.insert(hist[-2][1], '%sat::Sw(%d, ctx.%s);' % (m.group(1), cur_switch, b.group(2)))
                else:
                    out.append('%sat::Sw(%d, ctx.%s);' % (m.group(1), cur_switch, t.group(1)))
        m = CASE_RE.match(l)
        if m and cur_switch is not None:
            k = len(dirs)
            dirs.append((last[0], last[1], 'case 0x%08X' % int(m.group(2), 16), line))
            pair.append(-1 - cur_switch)
            l = '%scase %su: at::Hit(%d, 0, 0); %s' % (m.group(1), m.group(2), k, m.group(3))
            table = cases_of.get(cur_switch)
            if table is not None:
                target = int(m.group(2), 16)
                for i in range(1024):
                    v = img.dword(table + 4 * i)
                    if v is None or not (addr <= v < addr + 0x100000):
                        break
                    if v == target:
                        if cur_switch in bytemap:
                            sw += [(k, p) for p in range(256) if (img.dword(bytemap[cur_switch] + p) or 0) & 0xFF == i][:16]
                        else:
                            sw.append((k, i))
        l = l.replace('bool u = a != a || b != b;', 'bool u = a != a || b != b; at::FCmp(a, b);')
        out.append(l)
    consts = sorted(consts)[:600]
    return out, dirs, pair, sw, consts


def callees(addr, body):
    """the functions the body calls (a return address pushed first), and those it jumps to (no return address)"""
    text = '\n'.join(body[2])
    called = {int(x, 16) for x in re.findall(r'X86_PUSH32\(0x[0-9A-F]+u\); sub_([0-9A-F]{8})\(ctx, base\)', text)}
    every = {int(x, 16) for x in re.findall(r'(?<![_\w])sub_([0-9A-F]{8})\(ctx, base\)', text)}
    return sorted(called - {addr}), sorted(every - called - {addr})


LISTING = {}


def listing(a):
    """[(address or None for a label, text)] of any generated function, all read once and kept in .local/large"""
    if not LISTING:
        fs = sorted(glob.glob(GEN + '/x86_recomp.*.cpp'))
        key = (2, len(fs), max(os.path.getmtime(f) for f in fs))
        p = os.path.join(OUT, 'listing.pkl')
        got = None
        if os.path.exists(p):
            try:
                got = pickle.load(open(p, 'rb'))
            except Exception:
                pass
        if not got or got[0] != key:
            d = {}
            for f in fs:
                cur = None
                for l in open(f, errors='replace'):
                    m = re.match(r'X86_FUNC\(__imp__sub_([0-9A-F]{8})\)', l)
                    if m:
                        cur = d[int(m.group(1), 16)] = []
                    elif l[0] == '}':
                        cur = None
                    elif cur is not None and (l.startswith('loc_') or INSN_RE.match(l)):
                        cur.append(l.rstrip())
                    elif cur and (k := re.match(r'\t\{ X86_SAVE_FLAGS\(\); sub_([0-9A-F]{8})\(ctx, base\); return; \}', l)) and not re.search(r'// [0-9A-F]{8} j', cur[-1]):
                        # runs on into the next piece of a function that the recompiler cut: a jump there
                        cur.append('\t// %s jmp 0x%s' % ((re.search(r'([0-9A-F]{8})', cur[-1]) or k).group(1), k.group(1)))
            got = (key, d)
            pickle.dump(got, open(p + '.%d' % os.getpid(), 'wb'))
            os.replace(p + '.%d' % os.getpid(), p)
        LISTING.update(got[1])
    return LISTING.get(a)


def tail_jumps(ls):
    own = {int(m.group(1), 16) for m in (INSN_RE.match(l) for l in ls) if m}
    out = {int(m.group(1), 16) for m in (re.match(r'\s*// [0-9A-F]{8} j\w+ 0x([0-9A-F]+)$', l) for l in ls) if m}
    return sorted(out - own)


def pops(body, deep=0):
    """what the function's ret pops past its return address (a function that ends in a jump: what the next one pops)"""
    for l in body[2]:
        m = INSN_RE.match(l)
        if m and m.group(2).startswith('ret'):
            a = m.group(2).split()
            return int(a[1], 16) if len(a) > 1 else 0
    if deep < 8:
        for t in tail_jumps(body[2]):
            p = pops((None, 0, listing(t) or []), deep + 1)
            if p is not None:
                return p
    return None


R32 = ['eax', 'ecx', 'edx', 'ebx', 'esi', 'edi', 'ebp']
SUB = {'ax': 'eax', 'al': 'eax', 'ah': 'eax', 'cx': 'ecx', 'cl': 'ecx', 'ch': 'ecx', 'dx': 'edx', 'dl': 'edx',
       'dh': 'edx', 'bx': 'ebx', 'bl': 'ebx', 'bh': 'ebx', 'si': 'esi', 'di': 'edi', 'bp': 'ebp'}
WRITE_ONLY = {'mov', 'movzx', 'movsx', 'lea', 'movss', 'movsd', 'movaps', 'movups', 'movd', 'movq', 'pop', 'cvtsi2ss',
              'cvttss2si', 'cvtss2si', 'cvtss2sd', 'cvtsd2ss', 'cvtsi2sd', 'cvttsd2si', 'sqrtss', 'rsqrtss', 'rcpss'}
READ_ONLY = {'cmp', 'test', 'comiss', 'ucomiss', 'push', 'bt'}


def regs_in(text):
    out = set()
    for w in re.findall(r'\b([a-z]{2,3}|xmm[0-7])\b', text):
        if w in R32:
            out.add(w)
        elif w in SUB:
            out.add(SUB[w])
        elif w.startswith('xmm'):
            out.add(w)
    return out


def insn_regs(t):
    """the registers an instruction reads and writes (approximately: enough to find a callee's register inputs)"""
    if re.match(r'lea (\w+), \[\1(\+0x0+)?\]$|mov (\w+), \3$', t):  # filler
        return 'nop', [], set(), set()
    mn = t.split(' ', 1)[0]
    ops = [o.strip() for o in t.split(' ', 1)[1].split(',')] if ' ' in t else []
    if mn in ('rep', 'repe', 'repne'):
        op = ops[0] if ops else ''
        uses = {'ecx', 'edi'} | ({'eax'} if op.startswith(('stos', 'scas')) else {'esi'})
        return mn, ops, uses, {'ecx', 'edi'} | ({'esi'} if 'esi' in uses else set())
    if (mn == 'mov' and len(ops) == 2 and ops[0] == ops[1]) or (mn == 'lea' and len(ops) == 2 and ops[1] == '[%s]' % ops[0]):
        return mn, ops, set(), set()  # padding (a jump target aligned)
    src, dst = set(), set()
    same = len(ops) == 2 and ops[0] == ops[1] and mn in ('xor', 'sub', 'pxor', 'xorps', 'sbb')
    for k, o in enumerate(ops):
        if '[' in o:
            src |= regs_in(o[o.index('['):])
        elif k == 0:
            r = regs_in(o)
            partial = False  # a write of al, ax and the like counts as a write of the whole register
            if mn == 'push':
                pass  # a register kept, or room made on the stack: not counted as an input
            elif mn in READ_ONLY:
                src |= r
            elif (mn in WRITE_ONLY and not partial) or same or mn.startswith('set'):
                dst |= r
            else:
                src |= r
                dst |= r
        elif not (same and k == 1):
            src |= regs_in(o)
    if mn == 'or' and len(ops) == 2 and ops[1] in ('0xFFFFFFFF', '-1'):
        src -= regs_in(ops[0])
    if mn == 'cdq':
        src.add('eax'), dst.add('edx')
    if mn == 'rdtsc':
        dst.update({'eax', 'edx'})
    if mn == 'lahf' or (mn == 'fnstsw' and ops == ['ax']):
        dst.add('eax')
    if mn == 'sahf':
        src.add('eax')
    if mn in ('div', 'idiv'):
        src |= {'eax', 'edx'}
    if mn in ('div', 'idiv', 'mul') or (mn == 'imul' and len(ops) == 1):
        src.add('eax'), dst.update({'eax', 'edx'})
    if mn == 'call':
        dst |= {'eax', 'ecx', 'edx'} | {'xmm%d' % i for i in range(8)}
    return mn, ops, src, dst


# callees whose listing callee_info reads as more than they take (a push after a middle ret, a jump out, a no-op on a
# register), as read by hand: the registers, the stack arguments, whether they return on the x87 stack
CALLEES = {0x0011DD20: (0x2, 1, 0), 0x00093950: (0, 3, 0), 0x00087DD0: (0x2, 2, 0), 0x001EF5E0: (0, 2, 0),
           0x00022BE0: (0x20, 3, 0), 0x0023DF00: (0, 3, 0), 0x002960A0: (0, 1, 0), 0x001F1443: (0, 2, 0), 0x0005FC90: (0, 1, 0),
           0x0029C2D0: (0, 3, 0), 0x001EEA95: (0, 3, 0), 0x001F0EE6: (0, 3, 0),
           0x001F2AF6: (0, 3, 0),
           0x00293BE0: (0, 3, 0)}  # (test [mem], ebx: a cache line touched, its flags not used)


def x87_slots(body):
    """the pointers (call [0xSLOT]) whose callee returns on the x87 stack: the next x87 instruction takes a value that
    the function itself did not load"""
    out = set()
    ins = [m.group(1) for m in (re.search(r'// [0-9A-F]{8} (.*)', l) for l in body[2]) if m]
    for i, t in enumerate(ins):
        m = re.match(r'call \[0x([0-9A-F]{8})\]', t)
        if not m:
            continue
        loaded = 0
        for u in ins[i + 1:i + 12]:
            mn = u.split()[0]
            if mn in ('call', 'ret', 'jmp'):
                break
            if not mn.startswith('f'):
                continue
            if mn in ('fld', 'fild', 'fldz', 'fld1', 'fldpi') and not re.search(r'\bst\d', u):
                loaded += 1
                continue
            need = 1 + max([int(x) for x in re.findall(r'\bst(\d)', u)] or [0])
            if need > loaded:
                out.add(int(m.group(1), 16))
            break
    return out


SITE_POPS = {}


def site_pop(ret):
    """what the callee of the indirect call that returns here pops (pops.json; 0 when not known)"""
    if not SITE_POPS:
        p = os.path.join(HERE, 'pops.json')
        SITE_POPS.update({int(k, 16): v for k, v in json.load(open(p)).items()} if os.path.exists(p) else {0: 0})
    return SITE_POPS.get(ret, 0)


INFO = {}


def info_of(a):
    """callee_info of any function, with what the functions it calls and jumps to read of the registers it passes on"""
    if a not in INFO:
        if a in CALLEES:
            INFO[a] = CALLEES[a]
        else:
            INFO[a] = (0, 0, 0)  # met again inside itself: what the rest of it reads
            ls = listing(a)
            INFO[a] = callee_info((None, 0, [''] + ls) if ls else None, a)
    return INFO[a]


WRITES = {}


def writes_of(a, path=()):
    """of eax, ecx and edx those a function, or one it calls, may write"""
    if a in WRITES or a in path:
        return WRITES.get(a, set())
    out, ls, cut = set(), listing(a), False
    if ls is None:
        return {'eax', 'ecx', 'edx'}
    for l in ls:
        m = INSN_RE.match(l)
        if not m or out >= {'eax', 'ecx', 'edx'}:
            continue
        mn, ops, _, dst = insn_regs(m.group(2))
        t = re.match(r'0x([0-9A-F]+)$', ops[0]) if ops else None
        if mn == 'call' or (mn[0] == 'j' and t and int(t.group(1), 16) in LISTING and int(t.group(1), 16) != a) or (mn == 'jmp' and not t and '*4' not in l):
            cut |= bool(t) and int(t.group(1), 16) in path
            out |= writes_of(int(t.group(1), 16), path + (a,)) if t else {'eax', 'ecx', 'edx'}
        else:
            out |= dst & {'eax', 'ecx', 'edx'}
            if mn in ('cpuid', 'rdtsc', 'popad', 'lodsd', 'lodsb', 'cwde', 'xchg', 'cmpxchg', 'xadd', 'cbw', 'lods'):
                out |= {'eax', 'ecx', 'edx'}
    if not cut or not path:
        WRITES[a] = out
    return out


def keeps_of(a):
    w = writes_of(a)
    return sum(1 << i for i, r in enumerate(('eax', 'ecx', 'edx')) if r not in w)


def names_of(mask):
    return {r for i, r in enumerate(R32) if mask >> i & 1} | {'xmm%d' % i for i in range(8) if mask >> (8 + i) & 1}


def callee_info(body, entry=None):
    """the registers live at a callee's entry (bits 0-6 eax..ebp, 8-15 xmm0-7), its stack arguments, and whether it
    returns on the x87 stack, from its generated listing"""
    if body is None:
        return 0xFF7F, 6, 0
    ins, labels = [], set()
    for l in body[2][1:]:
        m = re.match(r'loc_([0-9A-F]{8}):', l)
        if m:
            labels.add(int(m.group(1), 16))
        m = INSN_RE.match(l)
        if m:
            ins.append((int(m.group(1), 16),) + insn_regs(m.group(2)) + (m.group(2),))
    if not ins:
        return 0xFF7F, 6, 0
    allr = set(R32) | {'xmm%d' % i for i in range(8)}
    for x in ins:
        if x[1] == 'call' and re.match(r'0x[0-9A-F]+$', x[2][0]):
            x[3].update(names_of(info_of(int(x[2][0], 16))[0]) - {'ebp'})  # (the runtime library's exception prologs read ebp)
    # blocks: from each leader (the entry, each label, each instruction after a jump or ret)
    lead = {0} | {i for i, x in enumerate(ins) if x[0] in labels or x[0] == entry}
    lead |= {i + 1 for i, x in enumerate(ins) if (x[1].startswith('j') or x[1] == 'ret') and i + 1 < len(ins)}
    starts = sorted(lead)
    at = {ins[i][0]: k for k, i in enumerate(starts)}
    blocks = []
    for k, i in enumerate(starts):
        e = starts[k + 1] if k + 1 < len(starts) else len(ins)
        use, de = set(), set()
        for x in ins[i:e]:
            use |= x[3] - de
            de |= x[4]
        last = ins[e - 1]
        succ, extra = [], set()
        mn, ops = last[1], last[2]
        if mn == 'ret':
            pass
        elif mn.startswith('j'):
            tgt = int(ops[0], 16) if ops and re.match(r'0x[0-9A-F]+$', ops[0]) else None
            if tgt is not None and tgt in at:
                succ.append(at[tgt])
            elif tgt is None:
                succ += list(range(len(starts)))  # a jump table
            else:
                extra = names_of(info_of(tgt)[0])  # a jump into another function: what that reads
            if mn != 'jmp' and k + 1 < len(starts):
                succ.append(k + 1)
        elif k + 1 < len(starts):
            succ.append(k + 1)
        blocks.append((use | (extra - de), de, succ))
    live = [set() for _ in blocks]
    changed = True
    while changed:
        changed = False
        for k in range(len(blocks) - 1, -1, -1):
            use, de, succ = blocks[k]
            out = set().union(*[live[j] for j in succ]) if succ else set()
            new = (use | (out - de)) & allr
            if new != live[k]:
                live[k], changed = new, True
    reads = live[at.get(entry, 0)]  # (its first instruction may stand below a part it jumps back to)
    # stack arguments: [esp+K] (or [ebp+K] after mov ebp, esp) past the return address; the x87 depth at the rets
    at_all, seen, todo, nargs, retn = {x[0]: i for i, x in enumerate(ins)}, set(), [(starts[at.get(entry, 0)], 0, None)], 0, None
    while todo:
        i, delta, ebp_at = todo.pop()  # along every path: esp and ebp as offsets from the entry's esp
        while i < len(ins) and i not in seen:
            seen.add(i)
            _, mn, ops, _, _, t = ins[i]
            for reg, base in (('esp', delta), ('ebp', ebp_at)):
                if base is None:
                    continue
                for k in re.findall(r'\[' + reg + r'(?:\+\w+\*\d)?\+(0x[0-9A-F]+|\d+)\]', t):
                    off = int(k, 0) - base
                    if off >= 4:
                        nargs = max(nargs, (off - 4) // 4 + 1)
            if mn == 'ret':
                if ops:
                    retn = int(ops[0], 0) // 4
                break
            if delta is None:
                pass
            elif ops and ops[0] == 'esp' and mn in ('and', 'mov', 'lea', 'xchg') and t != 'lea esp, [esp]':
                delta = ebp_at if t == 'mov esp, ebp' else None  # aligned: its offsets are no longer known
            elif mn == 'push':
                delta += 4
            elif mn == 'pop':
                delta -= 4
            elif mn in ('sub', 'add') and len(ops) == 2 and ops[0] == 'esp' and re.match(r'0x[0-9A-F]+$|\d+$', ops[1]):
                delta += int(ops[1], 0) * (1 if mn == 'sub' else -1)
            elif mn == 'call' and re.match(r'0x[0-9A-F]+$', ops[0]):
                delta -= pops((None, 0, listing(int(ops[0], 16)) or [])) or 0
            elif mn == 'call' and i + 1 < len(ins):
                delta -= site_pop(ins[i + 1][0])
            if mn == 'mov' and ops == ['ebp', 'esp']:
                ebp_at = delta
            elif mn == 'pop' and ops == ['ebp']:
                ebp_at = None
            if mn[0] == 'j':
                tgt = int(ops[0], 16) if re.match(r'0x[0-9A-F]+$', ops[0]) else None
                if tgt in at_all:
                    todo.append((at_all[tgt], delta, ebp_at))
                elif tgt is None:
                    todo += [(starts[k], delta, ebp_at) for k in range(len(starts))]
                elif delta is not None:
                    nargs = max(nargs, info_of(tgt)[1] - delta // 4)
                if mn == 'jmp':
                    break
            i += 1
    if retn:  # it takes off its own arguments: that many
        nargs = retn
    depth, x87_rets = 0, []
    for _, mn, ops, _, _, t in ins:
        if re.match(r'f(i?ld|ld[z1]|ldpi|ldl2e|ldlg2|ldln2)$', mn):
            depth += 1
        elif mn in ('fcompp', 'fucompp'):
            depth -= 2
        elif re.match(r'f\w*p$', mn):
            depth -= 1
        if mn == 'ret':
            x87_rets.append(depth)
    mask = 0
    for i, r in enumerate(R32):
        if r in reads:
            mask |= 1 << i
    for i in range(8):
        if 'xmm%d' % i in reads:
            mask |= 1 << (8 + i)
    x87 = 1 if x87_rets and x87_rets[0] == 1 else 0
    return mask, min(nargs, 16), x87


def hooked(addrs):
    if not addrs:
        return {}
    r = subprocess.run([sys.executable, os.path.join(ROOT, 'tools/decomp/hooked.py')] + ['%X' % a for a in addrs],
                       capture_output=True, text=True).stdout
    return {int(m.group(1), 16): m.group(2) for m in re.finditer(r'^([0-9A-Fa-f]+): (.*)$', r, re.M)}


def sdk_overrides(addrs):
    out = set()
    text = subprocess.run(['grep', '-rhoE', r'X86_FUNC\(sub_[0-9A-F]{8}\)', os.path.join(ROOT, 'sdk/runtime')],
                          capture_output=True, text=True).stdout
    for m in re.finditer(r'sub_([0-9A-F]{8})', text):
        out.add(int(m.group(1), 16))
    # library functions the runtime implements itself (HLE_...(Name, ...)), placed by generated/game/image_symbols.h
    hle = set(re.findall(r'HLE_[A-Z_]+\(([A-Za-z0-9_]+)', subprocess.run(
        ['grep', '-rhoE', r'HLE_[A-Z_]+\([A-Za-z0-9_]+', os.path.join(ROOT, 'sdk/runtime')], capture_output=True, text=True).stdout))
    # and functions the runtime overrides by their symbol name (X86_FUNC(GUEST(_CIacos)))
    hle |= set(re.findall(r'GUEST\((\w+)\)\)', subprocess.run(
        ['grep', '-rhoE', r'X86_FUNC\(GUEST\(\w+\)\)', os.path.join(ROOT, 'sdk/runtime')], capture_output=True, text=True).stdout))
    # and those a macro makes (#define COMPLEX_STATE(name, rs) HLE_STDCALL(D3DDevice_SetRenderState_##name, 1)),
    # one for each use of the macro
    for f in subprocess.run(['grep', '-rlE', r'HLE_[A-Z_]+\([A-Za-z0-9_]+##', os.path.join(ROOT, 'sdk/runtime')],
                            capture_output=True, text=True).stdout.split():
        src = open(f, errors='replace').read()
        for m in re.finditer(r'#define (\w+)\((\w+)[^)]*\)[\s\\]*HLE_[A-Z_]+\((\w*)##\2\b', src):
            hle |= {m.group(3) + n for n in re.findall(r'^\s*%s\((\w+)' % m.group(1), src, re.M)}
    syms = os.path.join(GEN, 'image_symbols.h')
    if os.path.exists(syms):
        for m in re.finditer(r'#define SYM_(\w+) ([0-9A-F]{8})', open(syms).read()):
            if m.group(1) in hle:
                out.add(int(m.group(2), 16))
    return out & set(addrs)


def host_symbols():
    # guest functions the runtime or the port defines itself (from the harness build's objects): stood in by the linker
    out = set()
    for d in ('.local/hbuild/host', '.local/dtest/host'):
        d = os.path.join(ROOT, d)
        fs = [os.path.join(d, f) for f in (os.listdir(d) if os.path.isdir(d) else []) if 'sdk_runtime' in f or '_src_game_' in f]
        for i in range(0, len(fs), 200):
            t = subprocess.run(['nm', '--defined-only'] + fs[i:i + 200], capture_output=True, text=True).stdout
            out |= {int(x, 16) for x in re.findall(r' T sub_([0-9A-F]{8})$', t, re.M)}
    return out


def names():
    sys.dont_write_bytecode = True
    sys.path.insert(0, os.path.join(ROOT, 'tools/decomp'))
    try:
        import draft
        return draft.names()
    except Exception:
        return {}


def snap_targets(path, lines):
    """the functions that the memory places named in these lines ([0xADDR]) hold in the snapshot"""
    if not path or not os.path.exists(path):
        return set()
    slots = {int(x, 16) for l in lines if INSN_RE.match(l) for x in re.findall(r'\[0x([0-9A-F]{8})\]', l)}
    out = set()
    with open(path, 'rb') as f:
        f.seek(8 + 0x180)
        while len(h := f.read(8)) == 8:
            a, n = struct.unpack('<II', h)
            at = f.tell()
            if not n or n > 0x10000000:
                break
            for v in slots:
                if a <= v and v + 4 <= a + n:
                    f.seek(at + v - a)
                    out.add(struct.unpack('<I', f.read(4))[0])
            f.seek(at + n)
    return {x for x in out if x and listing(x)}


def icall_sites(lines, pops_all):
    """{return address: what the callee of this indirect call pops | its stack arguments << 8 | 1 << 16 when it may read
    ecx | 1 << 17}. A function behind a pointer has the standard calling convention: no register but ecx, and the
    stack arguments this site pushed (those it pops itself, or those the caller takes off after the call)"""
    out, pushes, code = {}, 0, []
    for l in lines:
        m = INSN_RE.match(l)
        code.append((int(m.group(1), 16), m.group(2).strip()) if m else (None, l)) if m or l.startswith('loc_') else None
    for i, (va, t) in enumerate(code):
        if va is None:
            pushes = 0
        elif t.startswith('push '):
            pushes += 1
        elif t.startswith('call '):
            nxt = next((c for c in code[i + 1:i + 3] if c[0]), None)
            if not t.startswith('call 0x') and nxt:
                pop = pops_all.get('%X' % nxt[0])  # None: not known
                m = re.match(r'add esp, 0x([0-9A-Fa-f]+)$', nxt[1])
                n = int(m.group(1), 16) // 4 if m else 0
                # arguments that a later add esp takes off, with those of the calls after this one: a C call (no ecx),
                # the last words pushed
                if not pop and not n and pushes:
                    since = 0
                    for va2, t2 in code[i + 1:i + 300]:
                        if va2 is None or re.match(r'j|ret|pop|leave|sub esp|lea esp|mov esp|call 0x', t2):
                            break
                        since += t2.startswith('push ')
                        k = re.match(r'call (?!0x)', t2) and next((c for c in code[code.index((va2, t2)) + 1:][:2] if c[0]), None)
                        if k and pops_all.get('%X' % k[0]):
                            break
                        m = re.match(r'add esp, 0x([0-9A-Fa-f]+)$', t2)
                        if m:
                            n = int(m.group(1), 16) // 4 - since
                            n = min(max(n, 0), pushes)
                            break
                n = min(n, pushes)  # (more: those of the calls before too)
                if pop:
                    out[nxt[0]] = pop | pop // 4 << 8 | 3 << 16
                elif 0 < n <= pushes:
                    out[nxt[0]] = n << 8 | 2 << 16
                elif pop == 0 and pushes:  # it takes stack arguments and leaves them: a C call, not a method
                    out[nxt[0]] = pushes << 8 | 2 << 16
                else:
                    out[nxt[0]] = pushes << 8 | 3 << 16
            pushes = 0
    return out


def main():
    argv = sys.argv[1:]
    opt = {}
    addrs = []
    flags = {'--no-hand', '--hand-listed', '--gen-only', '--verbose', '--random', '--strict'}
    i = 0
    while i < len(argv):
        a = argv[i]
        if a in flags:
            opt[a] = True
        elif a.startswith('--'):
            opt[a] = argv[i + 1]
            i += 1
        else:
            addrs.append(int(a, 16))
        i += 1
    if not addrs:
        print(__doc__)
        return 2
    snap = os.path.abspath(opt.get('--snap', os.path.join(OUT, 'snap.bin')))
    os.makedirs(OUT, exist_ok=True)
    img = Image(XBE)
    nm = names()
    found = bodies(addrs)
    for a in addrs:
        if a not in found:
            print('%08X: no generated function' % a)
    addrs = [a for a in addrs if a in found]
    kinds = hooked(addrs)
    for a in addrs:
        if 'decompiled' not in kinds.get(a, ''):
            print('%08X: not decompiled (%s): its cases compare the original with itself' % (a, kinds.get(a, '?')))

    # the hand-written suites' functions and stand-ins
    tests = os.path.join(ROOT, 'tools/decomp/tests')
    # each header of all.cpp (in its order), its DT_FN functions and its suites
    order = re.findall(r'^#include "(\w+\.h)"', open(tests + '/all.cpp').read(), re.M)
    headers = []
    for h in order:
        if h == 'standins.h' or not os.path.exists(os.path.join(tests, h)):
            continue
        t = open(os.path.join(tests, h)).read()
        headers.append((h, {int(x, 16) for x in re.findall(r'DT_FN\(([0-9A-F]{8})\)', t)}, re.findall(r'DT_SUITE\((\w+)\)', t)))
    suites = None  # the hand-written suites to run (None: every one, or those DTEST_SUITES names)
    if opt.get('--no-hand'):
        headers, suites = [], []
    elif opt.get('--hand-listed'):
        headers = [x for x in headers if x[1] & set(addrs)]
        suites = [n for x in headers for n in x[2]]
        print('hand-written suites of the listed functions: %s' % (', '.join(suites) or 'none'))
    have_fn = set().union(*[x[1] for x in headers]) if headers else set()
    have_stand = {int(x, 16) for x in re.findall(r'^STANDIN\w*\(([0-9A-F]{8})', open(tests + '/standins.h').read(), re.M)} - {0x1F0FB0}  # _chkstk: the real one runs
    jumped = sorted({c for a in addrs for c in callees(a, found[a])[1]})
    all_calls = sorted({c for a in addrs for c in callees(a, found[a])[0]} - set(jumped))
    calls = [c for c in all_calls if c not in have_stand]
    cbodies = bodies(all_calls)
    ckinds = hooked(calls)
    sdk = sdk_overrides(calls)
    # the functions themselves that the runtime computes on the host: their decompiled bodies are decomp_sub_X
    own = {int(x, 16) for x in re.findall(r'DECOMP_HOOKED_FUNC\(([0-9A-F]{8})\)', subprocess.run(
        ['grep', '-rhoE', r'^DECOMP_HOOKED_FUNC\([0-9A-F]{8}\)', os.path.join(ROOT, 'src/decomp')], capture_output=True, text=True).stdout)}
    crt = set(re.findall(r'^CRT_MATH\((\w+)', open(os.path.join(ROOT, 'sdk/runtime/xdk/crt_math.cpp')).read(), re.M))
    own &= {int(v, 16) for n, v in re.findall(r'#define SYM_(\w+) ([0-9A-F]{8})', open(os.path.join(GEN, 'image_symbols.h')).read()) if n in crt}
    host = host_symbols()
    stub = ret_stub()

    # linker flags the hand-written suites' stand-ins ask for (sdk/harness/build.sh)
    links = re.findall(r'^// link: .*', open(tests + '/all.cpp').read(), re.M)
    if suites is not None:  # only the flags whose stand-ins this test file holds
        st_ = open(tests + '/standins.h').read() + ''.join(open(os.path.join(tests, x[0])).read() for x in headers)
        links = ['// link: ' + ' '.join(w for l in links for w in l.split()[2:]
                                       if 'STANDIN_HOST(%s,' % w.split('=')[-1].replace('sub_', '') in st_ or '__wrap_' + w.split('=')[-1] in st_)]
    links = ['#define DT_REAL_CHKSTK  // the real _chkstk runs: stood in, it leaves esp and the frames overlap'] + links
    src = links + ['// generated by tools/decomp/autotest.py (never committed): the hand-written suites, stand-ins for the other',
           '// callees, an instrumented copy of each function\'s generated body and the search suite (autotest.h)',
           ] + (['#include "%s/tools/decomp/tests/all.cpp"' % ROOT] if suites is None else
                ['#include "%s/dtest.h"' % HERE, '#include "%s/tools/decomp/tests/standins.h"' % ROOT] +
                ['#include "%s/tools/decomp/tests/%s"' % (ROOT, x[0]) for x in headers]) + [
           '#include "%s/autotest.h"' % HERE,
           '#include "x86_recomp_shared.h"', '']
    notes = ['%08X is jumped to (a part of the function, or a tail call): runs as itself%s' % (
        c, ' (but standins.h stands in for it: the cases may differ)' if c in have_stand else '') for c in jumped]
    for c in calls:
        k = ckinds.get(c, '')
        if c in cbodies and any(re.search(r'// [0-9A-F]{8} (xchg esp,|xchg \w+, esp|mov esp, e[acd]x)', l) for l in cbodies[c][2]):
            notes.append('callee %08X moves esp (a stack probe): runs as itself' % c)
            continue
        if c in host and c in cbodies:
            src.append('// link: -Wl,--wrap=sub_%08X' % c)
            src.append('STANDIN_HOST(%08X, 0x%X)' % (c, pops(cbodies[c]) or 0))
            continue
        if 'overridden' in k or c in sdk:
            notes.append('callee %08X runs as itself (%s)' % (c, k or 'overridden in sdk/runtime'))
            continue
        if c not in cbodies:
            notes.append('callee %08X has no generated function: runs as itself' % c)
            continue
        p = pops(cbodies[c])
        if p is None:
            notes.append('callee %08X: no ret found, stand-in pops 0' % c)
            p = 0
        src.append('STANDIN%s(%08X, 0x%X)' % ('_D' if 'decompiled' in k else '', c, p))
    src += ['DT_FN%s(%08X)' % ('_HOOKED' if a in own else '', a) for a in addrs if a not in have_fn]
    src += ['', '#pragma push_macro("X86_MEM8")', '#pragma push_macro("X86_MEM16")', '#pragma push_macro("X86_MEM32")',
            '#pragma push_macro("X86_MEM64")', '#pragma push_macro("X86_MEMF32")', '#pragma push_macro("X86_MEMF64")',
            '#undef X86_MEM8', '#undef X86_MEM16', '#undef X86_MEM32', '#undef X86_MEM64', '#undef X86_MEMF32', '#undef X86_MEMF64',
            '#define X86_MEM8(a) (*(uint8_t*)at::Rd(base, (uint32_t)(a), 1))',
            '#define X86_MEM16(a) (*(x86_u16u*)at::Rd(base, (uint32_t)(a), 2))',
            '#define X86_MEM32(a) (*(x86_u32u*)at::Rd(base, (uint32_t)(a), 4))',
            '#define X86_MEM64(a) (*(x86_u64u*)at::Rd(base, (uint32_t)(a), 8))',
            '#define X86_MEMF32(a) (*(x86_f32u*)at::Rd(base, (uint32_t)(a), 4))',
            '#define X86_MEMF64(a) (*(x86_f64u*)at::Rd(base, (uint32_t)(a), 8))',
            '#define x87_compare(c, x, y) (at::FCmp((x), (y)), x87_compare(c, x, y))',
            '#define x86_icall(c, b, t) at::ICall(c, b, t)', '#pragma GCC diagnostic push',
            '#pragma GCC diagnostic ignored "-Wunused-variable"', '#pragma GCC diagnostic ignored "-Wunused-label"',
            '#pragma GCC diagnostic ignored "-Wunused-but-set-variable"', '']
    st_text = open(tests + '/standins.h').read()
    direct = set(all_calls) | set(jumped) | set(addrs)
    own_std = {int(m.group(1), 16): int(m.group(2), 0) for m in re.finditer(r'^STANDIN(?:_D)?\(([0-9A-F]{8}), (\w+)\)', st_text, re.M)}
    prov = {int(m.group(1), 16) for m in re.finditer(r'^STANDIN\w*\(([0-9A-F]{8})', '\n'.join(src), re.M)}
    bypop = {}
    # not a piece that a tested function runs on into: the stand-in would take the place of its own rest
    direct |= {int(x, 16) for a in addrs for l in found[a][2] for x in re.findall(r'// ([0-9A-F]{8}) ', l)}
    for a_, p_ in sorted(own_std.items()):
        if a_ not in direct and a_ not in prov and 0x200000 <= a_ < 0x3D0000 and a_ not in STUB_BAD:
            bypop.setdefault(p_, []).append(a_)
    allslots = sorted({int(x, 16) for a in addrs for x in re.findall(r'// [0-9A-F]{8} call \[0x([0-9A-F]{8})\]', '\n'.join(found[a][2]))})
    slotfn = {sl: bypop[0][i] for i, sl in enumerate(allslots)}
    stubs = {v: 0 for v in slotfn.values()}
    pops_all = json.load(open(HERE + '/pops.json')) if os.path.exists(HERE + '/pops.json') else {}
    sites = {a: icall_sites(found[a][2], pops_all) for a in addrs}
    free = {p_: l[len(allslots) if p_ == 0 else 0:] for p_, l in bypop.items()}
    for k_ in [0] + sorted({v for d in sites.values() for v in d.values()} - {0}):  # up to three of its own for each kind of site
        for a_ in free.get(k_ & 0xFF, [])[:3]:
            stubs[a_] = k_
            free[k_ & 0xFF].remove(a_)
    if os.environ.get('AT_CODE_STUBS'):  # functions whose address a tested function loads and may call through a register or a slot
        cand = sorted({int(x, 16) for a in addrs for x in re.findall(r'// [0-9A-F]{8} mov \w+, 0x([0-9A-F]+)$', '\n'.join(found[a][2]), re.M)} - direct)
        kk = hooked(cand) if cand else {}
        for c, b in bodies(cand).items() if cand else ():
            if c not in own_std and c not in host and c not in prov:
                src.append('STANDIN%s(%08X, 0x%X)' % ('_D' if 'decompiled' in kk.get(c, '') else '', c, pops(b) or 0))
            stubs[c] = pops(b) or 0
    src.append('static const struct AtStubs { AtStubs() { ' + ' '.join('at::Stubs()[0x%X] = %d;' % x for x in stubs.items()) + ' } } at_stubs;')
    tables = []
    info = {}
    if os.environ.get('AT_CPU_NAN', '1') != '0':
        src.append('#include "decomp/fpu.h"')
    for a in addrs:
        lines, dirs, pair, sw, consts = probe(a, found[a], img)
        if len(dirs) > 8000:
            print('%08X: %d directions, more than autotest.h keeps (kMaxDirs)' % (a, len(dirs)))
            return 1
        info[a] = dirs
        if os.environ.get('AT_CPU_NAN', '1') != '0':
            lines = [cpu_nan(l) for l in lines]
        src += lines + ['']
        name = nm.get(a, '-')
        tables += ['static const int at_pair_%08X[] = {%s};' % (a, ', '.join(map(str, pair or [0]))),
                   'static const uint32_t at_sw_%08X[] = {%s};' % (a, ', '.join('%du, %du' % x for x in sw) + (', ' if sw else '') + '0xFFFFFFFFu'),
                   'static const uint32_t at_consts_%08X[] = {%s};' % (a, ', '.join('0x%Xu' % c for c in consts) or '0'),
                   'static at::Reg at_reg_%08X(0x%08X, "%s", at_probe_%08X, __imp__sub_%08X, dt_run_%08X, %d, at_pair_%08X, at_sw_%08X, at_consts_%08X, %d, 0x%X, at_slots_%08X, at_pops_%08X);'
                   % (a, a, name, a, a, a, len(dirs), a, a, a, len(consts), stub, a, a)]
        mys = sorted({int(x, 16) for x in re.findall(r'// [0-9A-F]{8} call \[0x([0-9A-F]{8})\]', '\n'.join(found[a][2]))})
        tables[-1:-1] = ['static const uint32_t at_slots_%08X[] = {%s0};' % (a, ''.join('0x%Xu, 0x%Xu, ' % (x, slotfn[x]) for x in mys)),
                         'static const uint32_t at_pops_%08X[] = {%s0};' % (a, ''.join('0x%Xu, %du, ' % x for x in sorted(sites[a].items())))]
        with open(os.path.join(OUT, '%08X.dirs' % a), 'w') as fo:
            for k, (va, insn, which, line) in enumerate(dirs):
                fo.write('%d %s %s | %s | %s:%d\n' % (k, va, insn, which, os.path.relpath(found[a][0], ROOT), line))
    src += ['#pragma GCC diagnostic pop', '#undef x87_compare', '#undef x86_icall', '#pragma pop_macro("X86_MEM8")', '#pragma pop_macro("X86_MEM16")',
            '#pragma pop_macro("X86_MEM32")', '#pragma pop_macro("X86_MEM64")', '#pragma pop_macro("X86_MEMF32")',
            '#pragma pop_macro("X86_MEMF64")', '']
    if os.environ.get('AT_SELF'):  # the original against itself: what differs then is the test's doing
        tables = [re.sub(r'dt_run_(\w{8})', r'at_probe_\1', t) for t in tables]
    src += tables
    # what each callee reads (the loose stand-in log)
    src += ['', 'static const struct AtCallees {', '    AtCallees() {']
    target_files = {kinds[a].split('decompiled in ', 1)[1].split(';')[0] for a in addrs if 'decompiled in ' in kinds.get(a, '')}
    ckinds_all = hooked(all_calls)
    for c in all_calls:
        m_, n_, x_ = info_of(c)
        src.append('        dt::Callees()[0x%08X] = {0x%X, %d, %d, %d};' % (c, m_, n_, x_, keeps_of(c)))
        k = ckinds_all.get(c, '')
        if 'decompiled in ' in k and k.split('decompiled in ', 1)[1].split(';')[0] not in target_files:
            src.append('        dt::StandD().insert(0x%08X);  // decompiled in another file: reached through its stand-in' % c)
    # and what those call in turn, for a decompiled callee that runs as it is
    # (and the functions that the pointers a function names point at in the snapshot)
    named = snap_targets(snap, [l for a in addrs for l in found[a][2]])
    deeper, level = set(all_calls) | named, list(all_calls) + sorted(named)
    for _ in range(4):
        level = sorted({int(m.group(1), 16) for c in level for l in listing(c) or [] for m in [re.search(r'// [0-9A-F]{8} (?:call|jmp) 0x([0-9A-F]+)$', l)] if m} - deeper)
        level = [c for c in level if listing(c)]
        deeper |= set(level)
    src += ['        dt::Callees()[0x%08X] = {0x%X, %d, %d, %d};' % (c, *info_of(c), keeps_of(c)) for c in sorted((deeper | set(CALLEES)) - set(all_calls))]
    # a stand-in behind a pointer: what the kind of its site passes
    src += ['        dt::Callees()[0x%08X] = {0x%X, %d, 0};' % (f_, 2 if k_ >> 16 & 1 else 0, min(k_ >> 8 & 0xFF, 16)) for f_, k_ in stubs.items() if k_ >> 17]
    xs = {sl for a in addrs for sl in x87_slots(found[a])}
    src += ['        dt::Callees()[0x%08X] = {0xFF7F, 6, 1};  // [0x%X]: a float on the x87 stack' % (slotfn[sl], sl) for sl in sorted(xs) if sl in slotfn]
    src += ['    }', '} at_callees;']
    src += ['', 'DT_SUITE(autotest) { at::RunAll(live, base); }', '']
    test = os.path.join(OUT, 'at_tests_%s.cpp' % TAG)
    open(test, 'w').write('\n'.join(src))
    for n_ in notes:
        print(n_)
    print('wrote %s: %d functions, %d directions, %d new stand-ins' % (os.path.relpath(test, ROOT), len(addrs),
          sum(len(d) for d in info.values()), sum(1 for l in src if l.startswith('STANDIN'))))
    if opt.get('--gen-only'):
        return 0
    if not os.path.exists(snap):
        print('no snapshot at %s (tools/decomp/dtest_snap.sh)' % snap)
        return 1

    env = dict(os.environ)
    env.setdefault('DTEST_TIMEOUT', '7200')
    env_args = ['AT_ONLY=' + ','.join('%08X' % a for a in addrs), 'AT_EXECS=' + opt.get('--execs', '4000'),
                'AT_SECS=' + opt.get('--secs', '40'), 'AT_EXTRA=' + opt.get('--extra', '40'), 'AT_JOBS=' + opt.get('--jobs', '2')] + (['AT_SEEDS=' + os.path.abspath(opt['--seeds'])] if '--seeds' in opt else []) + (['AT_SEED=' + opt['--seed']] if '--seed' in opt else [])
    if '--replay' in opt:
        env_args.append('AT_REPLAY=' + os.path.abspath(opt['--replay']))
    else:
        corpus = os.path.abspath(opt.get('--corpus', os.path.join(OUT, 'corpus')))
        os.makedirs(corpus, exist_ok=True)
        env_args.append('AT_CORPUS=' + corpus)
        md = os.path.join(OUT, 'min')
        os.makedirs(md, exist_ok=True)
        env_args.append('AT_MIN=' + md)
    # the suites to run: the autotest suite always (dtest.h runs it whatever DTEST_SUITES says), with the hand-written
    # ones chosen above, or those a DTEST_SUITES in the environment names
    if suites is not None:
        env_args.append('DTEST_SUITES=' + ','.join(suites + ['autotest']))
    elif env.get('DTEST_SUITES'):
        env_args.append('DTEST_SUITES=' + env['DTEST_SUITES'] + ',autotest')
    if opt.get('--verbose'):
        env_args.append('AT_VERBOSE=1')
    if opt.get('--random'):
        env_args.append('AT_RANDOM=1')
    if opt.get('--strict'):
        env_args.append('AT_STRICT=1')
    subprocess.run('rm -f %s/run/fn_*.out' % RUNDIR, shell=True, cwd=ROOT)
    r = subprocess.run(['bash', os.environ.get('AT_RUNNER', os.path.join(ROOT, 'tools/decomp/dtest_run.sh')), test, snap] + env_args, env=env,
                       capture_output=True, text=True)
    run_out = os.path.join(ROOT, RUNDIR, 'run/run.out')
    if r.returncode != 0 or not os.path.exists(run_out):
        print(r.stdout[-4000:], r.stderr[-2000:])
        return 1
    text = open(run_out, errors='replace').read()
    for a in addrs:
        p_ = os.path.join(os.path.dirname(run_out), 'fn_%08X.out' % a)
        if os.path.exists(p_):
            text += open(p_, errors='replace').read()
    report = []
    for a in addrs:
        dirs = info[a]
        cov = re.search(r'^DCOVER %08X (\w+) hand (\d+)/(\d+) auto (\d+)/(\d+) cases (\d+) kept (\d+) execs (\d+) secs ([\d.]+)(.*)$' % a, text, re.M)
        cmp_ = re.search(r'^DTEST %08X auto (.*)$' % a, text, re.M)
        hand_line = re.search(r'^DTEST %08X \S+ (.*)$' % (0xE0000000 | a), text, re.M)
        if not cov:
            report.append('%08X %s: no result (crashed? see .local/dtest/run/run.out)' % (a, nm.get(a, '-')))
            continue
        in_hand, h, n, au = cov.group(1) == 'yes', int(cov.group(2)), int(cov.group(3)), int(cov.group(4))
        report.append('%08X %s: %d directions; hand %s; auto %d/%d (%d cases, %s kept, %s runs, %ss); compare %s'
                      % (a, nm.get(a, '-'), n, '%d/%d' % (h, n) if in_hand else 'none', au, n, int(cov.group(6)),
                         cov.group(7), cov.group(8), cov.group(9), cmp_.group(1) if cmp_ else '?'))
        if cov.group(10).strip():
            report.append('    search runs that failed:' + cov.group(10))
        real = re.search(r'^DREAL %08X (.*)$' % a, text, re.M)
        if real:
            report.append('    callees run as they are: ' + real.group(1))
        if hand_line and in_hand:
            report.append('    hand-written cases: ' + hand_line.group(1))
        miss = sorted(int(x) for x in re.findall(r'^DMISS %08X auto (\d+)$' % a, text, re.M))
        for k in miss:
            va, insn, which, line = dirs[k]
            report.append('    not taken: %s %s | %s | %s:%d' % (va, insn, which, os.path.relpath(found[a][0], ROOT), line))
        only = sorted(int(x) for x in re.findall(r'^DFAULT %08X auto (\d+)$' % a, text, re.M) if int(x) in miss)
        if only:
            report.append('    of these taken by runs that then crash: ' + '; '.join('%s %s' % (dirs[k][0], dirs[k][2]) for k in only))
        bad = re.findall(r'^DAUTO %08X case .*$' % a, text, re.M)
        for b in bad[:3]:
            report.append('    ' + b[:300])
    tot = [re.search(r'^DCOVER %08X \w+ hand (\d+)/(\d+) auto (\d+)/' % a, text, re.M) for a in addrs]
    tot = [t for t in tot if t]
    report.append('total: hand %d, auto %d of %d directions; dtest bad lines %d, crashed %d' % (
        sum(int(t.group(1)) for t in tot), sum(int(t.group(3)) for t in tot), sum(int(t.group(2)) for t in tot),
        len(re.findall(r'^DCHECK E[0-9A-F]* BAD', text, re.M)), len(re.findall(r'^DAUTO \w+ case \d+ crashed', text, re.M))))
    open(os.path.join(OUT, 'report_%s.txt' % TAG), 'w').write('\n'.join(report) + '\n')
    print('\n'.join(report))
    return 0


if __name__ == '__main__':
    sys.exit(main())
