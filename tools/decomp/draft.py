#!/usr/bin/env python3
"""draft.py ADDR...: a first draft of each function, instruction for instruction, in the register-exact style of
src/decomp/regs.h (METHOD.md, "Drafting small functions"), from the instruction listing in generated/game, and a
skeleton of its made-up test suite.

The draft keeps the game's registers, pushes, return addresses and jumps; branches become gotos to the game's labels.
It is a starting point to review against the listing, name, comment and turn into ifs and loops, never to commit as
it comes. An instruction it does not know is left as a `// TODO` line and the draft is marked incomplete; flags are
only followed from a compare, test or arithmetic instruction straight before the branch.

  --tests   also print the test suite skeleton: DT_FN lines, the callees' stand-ins (STANDIN or STANDIN_D, by
            tools/decomp/hooked.py; their pops guessed from the call site), and one case per function to fill in
  --list    print each function's size and whether the draft is complete, nothing else
"""
import glob, os, re, subprocess, sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
REGS32 = ['eax', 'ecx', 'edx', 'ebx', 'esp', 'ebp', 'esi', 'edi']
REGS16 = {'ax': 'eax', 'cx': 'ecx', 'dx': 'edx', 'bx': 'ebx', 'sp': 'esp', 'bp': 'ebp', 'si': 'esi', 'di': 'edi'}
REGS8L = {'al': 'eax', 'cl': 'ecx', 'dl': 'edx', 'bl': 'ebx'}
REGS8H = {'ah': 'eax', 'ch': 'ecx', 'dh': 'edx', 'bh': 'ebx'}
SIZE = {'byte': 8, 'word': 16, 'dword': 32, 'qword': 64, 'xmmword': 128}


def listing(addr):
    """[(va, text)] and the set of label addresses of the function at addr, from the generated code"""
    name = 'X86_FUNC(__imp__sub_%08X)' % addr
    for f in sorted(glob.glob(os.path.join(ROOT, 'generated/game/x86_recomp.*.cpp'))):
        src = open(f, errors='replace').read()
        i = src.find(name)
        if i < 0:
            continue
        body = src[i:src.index('\n}\n', i)]
        ins, labels = [], set()
        for line in body.splitlines():
            m = re.match(r'\s+// ([0-9A-F]{8}) (.*)$', line)
            if m:
                ins.append((int(m.group(1), 16), m.group(2).strip()))
            m = re.match(r'loc_([0-9A-F]{8}):', line)
            if m:
                labels.add(int(m.group(1), 16))
        return ins, labels
    return None, None


def names():
    out = {}
    ref = os.path.expanduser('~/ref/src/engine/shared/functions.cpp')
    if os.path.exists(ref):
        for m in re.finditer(r'\{"([A-Za-z0-9_:]+)", 0x([0-9a-fA-F]{8})', open(ref, errors='replace').read()):
            out[int(m.group(2), 16)] = m.group(1)
    return out


class Op:
    """an operand: a register, an immediate or memory, with its size in bits"""
    def __init__(self, text, size_hint=None):
        t = text.strip()
        self.size = None
        m = re.match(r'(byte|word|dword|qword|xmmword) ptr (.*)', t)
        if m:
            self.size = SIZE[m.group(1)]
            t = m.group(2).strip()
        self.text = t
        if t in REGS32:
            self.kind, self.size = 'reg', 32
        elif t in REGS16:
            self.kind, self.size = 'reg16', 16
        elif t in REGS8L:
            self.kind, self.size = 'reg8l', 8
        elif t in REGS8H:
            self.kind, self.size = 'reg8h', 8
        elif re.match(r'xmm[0-7]$', t):
            self.kind, self.size = 'xmm', 128
        elif t.startswith('['):
            self.kind = 'mem'
            self.size = self.size or size_hint
        else:
            self.kind = 'imm'
            self.value = int(t, 16) if t.lower().startswith('0x') or t.lower().startswith('-0x') else int(t)
            self.value &= 0xFFFFFFFF

    def addr(self):
        """the address expression of a memory operand"""
        parts = []
        for term in re.findall(r'[+-]?[^+-]+', self.text[1:-1].replace(' ', '')):
            sign = '-' if term.startswith('-') else '+'
            term = term.lstrip('+-')
            m = re.match(r'(\w+)\*(\d)$', term)
            if m:
                parts.append((sign, 'c.%s * %s' % (m.group(1), m.group(2))))
            elif term in REGS32:
                parts.append((sign, 'c.' + term))
            else:
                parts.append((sign, '0x%Xu' % (int(term, 16) & 0xFFFFFFFF)))
        e = ''
        for i, (s, p) in enumerate(parts):
            e += (p if s == '+' else '0u - ' + p) if i == 0 else ' %s %s' % (s, p)
        return e

    def read(self):
        if self.kind == 'reg':
            return 'c.' + self.text
        if self.kind == 'reg16':
            return '(c.%s & 0xFFFF)' % REGS16[self.text]
        if self.kind == 'reg8l':
            return '(c.%s & 0xFF)' % REGS8L[self.text]
        if self.kind == 'reg8h':
            return '((c.%s >> 8) & 0xFF)' % REGS8H[self.text]
        if self.kind == 'xmm':
            return 'c.%s.u[0]' % self.text.replace('xmm', 'xmm[') + ']'
        if self.kind == 'imm':
            return '0x%Xu' % self.value
        return {8: 'uint32_t(R8(%s))', 16: 'uint32_t(R16(%s))', 32: 'R32(%s)', None: 'R32(%s)', 128: 'R32(%s)'}[self.size] % self.addr()

    def write(self, v):
        if self.kind == 'reg':
            return 'c.%s = %s;' % (self.text, v)
        if self.kind == 'reg16':
            return 'SetLow16(c.%s, %s);' % (REGS16[self.text], v)
        if self.kind == 'reg8l':
            return 'SetLow8(c.%s, %s);' % (REGS8L[self.text], v)
        if self.kind == 'reg8h':
            return 'SetHigh8(c.%s, %s);' % (REGS8H[self.text], v)
        if self.kind == 'mem':
            return {8: 'W8(%s, uint8_t(%s));', 16: 'W16(%s, uint16_t(%s));', 32: 'W32(%s, %s);', None: 'W32(%s, %s);'}[self.size] % (self.addr(), v)
        raise ValueError('write to ' + self.text)


def xmm(op):
    return 'c.xmm[%s]' % op.text[3:]


SIGNED = {8: 'int8_t', 16: 'int16_t', 32: 'int32_t'}


def cond(jcc, flags):
    """the C++ condition of jcc after the flag setter, or None"""
    if not flags:
        return None
    kind, a, b, size = flags
    m = {8: '0xFFu', 16: '0xFFFFu', 32: '0xFFFFFFFFu'}.get(size, '0xFFFFFFFFu')
    s = SIGNED.get(size, 'int32_t')
    if kind == 'cmp':
        A, B = '(%s & %s)' % (a, m) if size != 32 else a, '(%s & %s)' % (b, m) if size != 32 else b
        t = {'jz': '%s == %s', 'jnz': '%s != %s', 'jb': '%s < %s', 'jnb': '%s >= %s', 'jbe': '%s <= %s', 'jnbe': '%s > %s',
             'jl': '%s(%%s) < %s(%%s)' % (s, s), 'jnl': '%s(%%s) >= %s(%%s)' % (s, s),
             'jle': '%s(%%s) <= %s(%%s)' % (s, s), 'jnle': '%s(%%s) > %s(%%s)' % (s, s)}
        if jcc in ('js', 'jns'):
            return '%s(%s - %s) %s 0' % (s, A, B, '<' if jcc == 'js' else '>=')
        return t[jcc] % (A, B) if jcc in t else None
    if kind in ('test', 'res'):
        r = '(%s & %s)' % (a, b) if kind == 'test' else a
        r = '%s(%s)' % (s, r)
        t = {'jz': '%s == 0', 'jnz': '%s != 0', 'js': '%s < 0', 'jns': '%s >= 0', 'jl': '%s < 0', 'jnl': '%s >= 0',
             'jle': '%s <= 0', 'jnle': '%s > 0'}
        if kind == 'res' and jcc in ('jl', 'jnl', 'jle', 'jnle'):
            return None  # the overflow flag of arithmetic is not followed
        return t[jcc] % r if jcc in t else None
    if kind == 'fcmp':
        t = {'jnbe': '%s > %s', 'jnb': '%s >= %s', 'jb': '!(%s >= %s)', 'jbe': '!(%s > %s)', 'jz': '!(%s < %s || %s > %s)',
             'jnz': '(%s < %s || %s > %s)', 'jp': 'std::isnan(%s) || std::isnan(%s)', 'jnp': '!std::isnan(%s) && !std::isnan(%s)'}
        if jcc not in t:
            return None
        return t[jcc] % ((a, b, a, b) if t[jcc].count('%s') == 4 else (a, b))
    return None


JCC = {'je': 'jz', 'jne': 'jnz', 'jae': 'jnb', 'jnc': 'jnb', 'jc': 'jb', 'jna': 'jbe', 'ja': 'jnbe', 'jnge': 'jl',
       'jge': 'jnl', 'jng': 'jle', 'jg': 'jnle', 'jpe': 'jp', 'jpo': 'jnp'}


FLAG_SETTERS = ('cmp', 'test', 'add', 'sub', 'and', 'or', 'xor', 'shl', 'shr', 'sar', 'inc', 'dec', 'neg', 'imul',
                'mul', 'comiss', 'ucomiss', 'call', 'ret', 'jmp')


def flags_read_late(ins, i, labels):
    """whether a jcc/setcc reads the flags set at ins[i] after some other instruction has run in between"""
    between = False
    for va, text in ins[i + 1:]:
        if va in labels:
            return False
        mnem = text.partition(' ')[0]
        if mnem.startswith('set') or (mnem.startswith('j') and mnem != 'jmp'):
            if between:
                return True
            continue
        if mnem in FLAG_SETTERS:
            return False
        between = True
    return False


def draft(addr, nm):
    ins, labels = listing(addr)
    if ins is None:
        return None
    end = ins[-1][0] + 16
    nexts = {ins[i][0]: (ins[i + 1][0] if i + 1 < len(ins) else None) for i in range(len(ins))}
    out, todo, flags, calls = [], 0, None, []
    prev_flags = None
    pending_push = 0
    for i, (va, text) in enumerate(ins):
        if va in labels:
            out.append('loc_%08X:' % va)
            flags = None
        mnem, _, rest = text.partition(' ')
        ops = [o.strip() for o in re.split(r',(?![^\[]*\])', rest)] if rest else []
        nxt = nexts[va]
        line = None
        try:
            if mnem in ('mov', 'movzx', 'movsx'):
                d = Op(ops[0])
                s = Op(ops[1], d.size if mnem == 'mov' else None)
                if d.kind == 'mem' and d.size is None:
                    d.size = s.size
                v = s.read()
                if mnem == 'movsx':
                    v = 'uint32_t(int32_t(%s(%s)))' % (SIGNED[s.size], v)
                line = d.write(v)
            elif mnem == 'lea':
                d, s = Op(ops[0]), Op(ops[1])
                line = d.write(s.addr()) if s.addr() != 'c.' + d.text else '// lea %s, [%s]: no change' % (d.text, d.text)
            elif mnem == 'push':
                line = 'Push(c, %s);' % Op(ops[0], 32).read()
                pending_push += 1
            elif mnem == 'pop':
                line = Op(ops[0], 32).write('Pop(c)')
            elif mnem == 'call':
                t = Op(ops[0], 32)
                target = '0x%08X' % t.value if t.kind == 'imm' else t.read()
                if nxt is None:
                    raise ValueError('a call as the last instruction: its return address is not known')
                line = 'CallAt(c, %s, 0x%08X);' % (target, nxt)
                if t.kind == 'imm':
                    calls.append((t.value, nxt, pending_push))
                pending_push = 0
                flags = None
            elif mnem == 'jmp':
                t = Op(ops[0], 32)
                if t.kind == 'imm' and addr <= t.value < end and t.value in labels | {v for v, _ in ins}:
                    line = 'goto loc_%08X;' % t.value
                    labels.add(t.value)
                else:
                    line = 'return Jump(c, %s);' % ('0x%08X' % t.value if t.kind == 'imm' else t.read())
                    if t.kind == 'imm':
                        calls.append((t.value, None, pending_push))
            elif mnem == 'ret':
                line = 'return Ret(c%s);' % (', 0x%X' % Op(ops[0]).value if ops else '')
            elif mnem.startswith('j'):
                j = JCC.get(mnem, mnem)
                t = Op(ops[0], 32)
                cnd = cond(j, flags)
                if cnd is None:
                    line = '// TODO: %s (flags not followed)' % text
                    todo += 1
                else:
                    line = 'if (%s) goto loc_%08X;' % (cnd, t.value)
                    labels.add(t.value)
            elif mnem.startswith('set'):
                j = JCC.get('j' + mnem[3:], 'j' + mnem[3:])
                cnd = cond(j, flags)
                if cnd is None:
                    line = '// TODO: %s (flags not followed)' % text
                    todo += 1
                else:
                    line = Op(ops[0], 8).write('(%s) ? 1u : 0u' % cnd)
            elif mnem in ('cmp', 'test'):
                a = Op(ops[0])
                b = Op(ops[1], a.size)
                if a.kind == 'mem' and a.size is None:
                    a.size = b.size
                flags = (mnem, a.read(), b.read(), a.size or 32)
                line = '// %s' % text
            elif mnem in ('add', 'sub', 'and', 'or', 'xor', 'shl', 'shr', 'sar', 'inc', 'dec', 'neg', 'not', 'imul') and \
                    not (mnem == 'imul' and len(ops) == 1):
                d = Op(ops[0])
                if mnem in ('inc', 'dec', 'neg', 'not'):
                    v = {'inc': '%s + 1u', 'dec': '%s - 1u', 'neg': '0u - %s', 'not': '~%s'}[mnem] % d.read()
                else:
                    s = Op(ops[-1], d.size)
                    if d.kind == 'mem' and d.size is None:
                        d.size = s.size
                    if mnem == 'xor' and ops[0] == ops[1]:
                        v = '0u'
                    elif mnem in ('shl', 'shr', 'sar'):
                        sh = s.read() if s.kind == 'imm' else '(c.ecx & 31)'
                        if mnem == 'sar':
                            v = 'uint32_t(%s(%s) >> %s)' % (SIGNED[d.size or 32], d.read(), sh)
                        else:
                            v = '%s %s %s' % (d.read(), '<<' if mnem == 'shl' else '>>', sh)
                    elif mnem == 'imul':
                        src = Op(ops[1]) if len(ops) >= 2 else d
                        v = 'uint32_t(int32_t(%s) * int32_t(%s))' % ((src.read(), Op(ops[2]).read()) if len(ops) == 3 else (d.read(), src.read()))
                    else:
                        v = '%s %s %s' % (d.read(), {'add': '+', 'sub': '-', 'and': '&', 'or': '|', 'xor': '^'}[mnem], s.read())
                size = d.size or 32
                if size != 32 and d.kind != 'mem':
                    v = '(%s)' % v
                line = d.write(v)
                res = d.read()
                flags = ('res', res, None, size) if mnem not in ('not',) else flags
                if mnem in ('add', 'sub') and d.kind != 'mem':
                    # keep the operands for a carry or signed compare: sub as a cmp when the destination is a register
                    if mnem == 'sub':
                        line = 'flags_a = %s; %s' % (d.read(), line)
                        flags = ('cmp', 'flags_a', Op(ops[1], d.size).read(), size)
            elif mnem in ('movss', 'movd'):
                d, s = Op(ops[0], 32), Op(ops[1], 32)
                if d.kind == 'xmm' and s.kind == 'mem':
                    line = 'LoadSS(c, %s, %s);' % (d.text[3:], s.read())
                elif d.kind == 'xmm' and s.kind == 'xmm':
                    line = '%s.u[0] = %s.u[0];' % (xmm(d), xmm(s))
                elif d.kind == 'xmm' and s.kind == 'reg':
                    line = 'LoadSS(c, %s, %s);' % (d.text[3:], s.read())
                else:
                    line = d.write('%s.u[0]' % xmm(s))
            elif mnem in ('movaps', 'movups', 'movdqa'):
                d, s = Op(ops[0], 128), Op(ops[1], 128)
                if d.kind == 'xmm' and s.kind == 'xmm':
                    line = '%s = %s;' % (xmm(d), xmm(s))
                else:
                    line = '// TODO: %s (128-bit memory)' % text
                    todo += 1
            elif mnem in ('xorps', 'pxor') and ops[0] == ops[1]:
                line = '%s = X86Xmm{};' % xmm(Op(ops[0]))
            elif mnem in ('addss', 'subss', 'mulss', 'divss', 'minss', 'maxss', 'sqrtss'):
                d, s = Op(ops[0]), Op(ops[1], 32)
                sv = '%s.f[0]' % xmm(s) if s.kind == 'xmm' else 'F(%s)' % s.addr()
                if mnem == 'sqrtss':
                    line = '%s.f[0] = std::sqrt(%s);' % (xmm(d), sv)
                elif mnem in ('minss', 'maxss'):
                    line = '%s.f[0] = %s.f[0] %s %s ? %s.f[0] : %s;' % (xmm(d), xmm(d), '<' if mnem == 'minss' else '>', sv, xmm(d), sv)
                else:
                    line = '%s.f[0] = %s.f[0] %s %s;' % (xmm(d), xmm(d), {'addss': '+', 'subss': '-', 'mulss': '*', 'divss': '/'}[mnem], sv)
            elif mnem in ('comiss', 'ucomiss'):
                d, s = Op(ops[0]), Op(ops[1], 32)
                sv = '%s.f[0]' % xmm(s) if s.kind == 'xmm' else 'F(%s)' % s.addr()
                flags = ('fcmp', '%s.f[0]' % xmm(d), sv, 32)
                line = '// %s' % text
            elif mnem == 'cvttss2si':
                d, s = Op(ops[0]), Op(ops[1], 32)
                sv = '%s.f[0]' % xmm(s) if s.kind == 'xmm' else 'F(%s)' % s.addr()
                line = d.write('uint32_t(sse_cvtt(%s))' % sv)
            elif mnem == 'cvtsi2ss':
                d, s = Op(ops[0]), Op(ops[1], 32)
                line = '%s.f[0] = float(int32_t(%s));' % (xmm(d), s.read())
            elif mnem in ('imul', 'mul') and len(ops) == 1:
                s = Op(ops[0], 32)
                if mnem == 'imul':
                    line = '{ const int64_t p = int64_t(int32_t(c.eax)) * int32_t(%s); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }' % s.read()
                else:
                    line = '{ const uint64_t p = uint64_t(c.eax) * %s; c.eax = uint32_t(p); c.edx = uint32_t(p >> 32); }' % s.read()
                flags = None
            elif mnem == 'cdq':
                line = 'c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;'
            elif mnem == 'nop':
                line = '// nop'
            if line is None:
                line = '// TODO: %s' % text
                todo += 1
        except (ValueError, KeyError, IndexError, AttributeError) as e:
            line = '// TODO: %s (%s)' % (text, e)
            todo += 1
        if flags is not None and flags is not prev_flags and flags_read_late(ins, i, labels):
            # an instruction between the flag setter and its jcc/setcc may change what the condition reads: keep the
            # operands as they are now
            kind, a, b, size = flags
            if kind == 'fcmp':
                cap = 'flags_fa = %s; flags_fb = %s;' % (a, b)
                flags = (kind, 'flags_fa', 'flags_fb', size)
            else:
                cap = ('flags_a = %s;' % a if a != 'flags_a' else '') + (' flags_b = %s;' % b if b is not None else '')
                flags = (kind, 'flags_a', 'flags_b' if b is not None else None, size)
            line = cap.strip() if line.startswith('//') else '%s %s' % (line, cap.strip())
        prev_flags = flags
        out.append('    %s  // %08X %s' % (line, va, text) if not line.startswith('//') else '    ' + line + ('' if text in line else '  // %08X %s' % (va, text)))
    # labels never jumped to are dropped
    used = set(int(x, 16) for x in re.findall(r'goto loc_([0-9A-F]{8})', '\n'.join(out)))
    out = [l for l in out if not (re.match(r'loc_[0-9A-F]{8}:$', l) and int(l[4:12], 16) not in used)]
    body = '\n'.join(out)
    pre = ''.join('    %s %s = 0;\n    (void)%s;\n' % (t, v, v) for t, v in
                  (('uint32_t', 'flags_a'), ('uint32_t', 'flags_b'), ('float', 'flags_fa'), ('float', 'flags_fb'))
                  if v in body)
    fn = nm or 'Func_%08X' % addr
    head = '// DRAFT %08X %s: %d instructions%s\n' % (addr, fn, len(ins), ', %d TODO' % todo if todo else ', complete')
    code = head + 'void %s(X86Context& c) {\n%s%s\n}\n' % (fn, pre, body)
    return code, todo, len(ins), calls


def standin_kinds(addrs):
    if not addrs:
        return {}
    r = subprocess.run([sys.executable, os.path.join(ROOT, 'tools/decomp/hooked.py')] + ['%X' % a for a in addrs],
                       capture_output=True, text=True).stdout
    out = {}
    for line in r.splitlines():
        m = re.match(r'([0-9A-Fa-f]+): (.*)', line)
        if m:
            out[int(m.group(1), 16)] = 'decompiled' in m.group(2)
    return out


def main():
    args = [a for a in sys.argv[1:] if not a.startswith('--')]
    tests, only_list = '--tests' in sys.argv, '--list' in sys.argv
    nm = names()
    drafts = []
    for a in args:
        addr = int(a, 16)
        r = draft(addr, nm.get(addr))
        if r is None:
            print('// %08X: no recompiled function' % addr)
            continue
        drafts.append((addr, r))
        if only_list:
            print('%08X %4d %s %s' % (addr, r[2], 'complete' if not r[1] else '%d TODO' % r[1], nm.get(addr, '-')))
        else:
            print(r[0])
    if only_list:
        return
    print('// DECOMP_FUNC lines')
    for addr, r in drafts:
        print('DECOMP_FUNC(%08X) { decomp::%s(ctx); }' % (addr, nm.get(addr) or 'Func_%08X' % addr))
    if tests:
        callees = sorted({t for _, r in drafts for t, _, _ in r[3]})
        kinds = standin_kinds(callees)
        print('\n// test suite skeleton (tools/decomp/tests/): stand-ins for standins.h, their pops guessed')
        for t in callees:
            pops = sorted({p for _, r in drafts for tt, _, p in r[3] if tt == t})
            print('STANDIN%s(%08X, %s)  // pushes before the call: %s' % ('_D' if kinds.get(t) else '', t,
                  '0x%X' % (pops[0] * 4) if pops else '0', pops))
        print(' '.join('DT_FN(%08X)' % a for a, _ in drafts))
        print('DT_SUITE(NAME) {\n    using namespace dt;\n    X86Context c;\n    for (int k = 0; k < 60; k++) {\n        Reset();')
        for a, _ in drafts:
            print('        Frame(c, live, {/* stack arguments */});\n        // registers and memory the function reads\n        DT_CASE(c, base, %08X);' % a)
        print('    }\n}')


if __name__ == '__main__':
    main()
