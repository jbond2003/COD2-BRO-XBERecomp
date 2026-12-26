#!/usr/bin/env python3
"""draft.py ADDR...: a first draft of each function, instruction for instruction, in the register-exact style of
src/decomp/regs.h (METHOD.md, "Drafting small functions"), from the instruction listing in generated/game, and a
skeleton of its made-up test suite.

The draft keeps the game's registers, pushes, return addresses and jumps. A forward branch over a stretch with no
labels becomes an if; other branches stay gotos to the game's labels. It is a starting point to review against the
listing and name, never to commit unread. An instruction it does not know is left as a `// TODO` line and the
draft is marked incomplete; flags are only followed from the compare, test or arithmetic instruction that set them.

  --plain   leave out the instruction comment on each line
  --tests   also print the test suite skeleton: DT_FN lines, the callees' stand-ins (STANDIN or STANDIN_D, by
            tools/decomp/hooked.py; what they pop from the callee's own ret) and a suite of generated cases
            (dt::Soup, dt::SoupFrame: METHOD.md, "Generated cases")
  --list    print each function's size, whether the draft is complete, `loop` (a branch backwards) and `icall` (a
            call or jump through a register or memory), nothing else
"""
import glob, os, re, subprocess, sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
REGS32 = ['eax', 'ecx', 'edx', 'ebx', 'esp', 'ebp', 'esi', 'edi']
REGS16 = {'ax': 'eax', 'cx': 'ecx', 'dx': 'edx', 'bx': 'ebx', 'sp': 'esp', 'bp': 'ebp', 'si': 'esi', 'di': 'edi'}
REGS8L = {'al': 'eax', 'cl': 'ecx', 'dl': 'edx', 'bl': 'ebx'}
REGS8H = {'ah': 'eax', 'ch': 'ecx', 'dh': 'edx', 'bh': 'ebx'}
SIZE = {'byte': 8, 'word': 16, 'dword': 32, 'qword': 64, 'xmmword': 128}
SIGNED = {8: 'int8_t', 16: 'int16_t', 32: 'int32_t'}
JCC = {'je': 'jz', 'jne': 'jnz', 'jae': 'jnb', 'jnc': 'jnb', 'jc': 'jb', 'jna': 'jbe', 'ja': 'jnbe', 'jnge': 'jl',
       'jge': 'jnl', 'jng': 'jle', 'jg': 'jnle', 'jpe': 'jp', 'jpo': 'jnp', 'jnae': 'jb', 'jnle': 'jnle', 'jnl': 'jnl'}

_files = None
FALL = {}
CODE = {}  # (function, va): the generated translation of the instruction at va, on one line


def listing(addr):
    """[(va, text)] and the set of label addresses of the function at addr, from the generated code"""
    global _files
    if _files is None:
        _files = [open(f, errors='replace').read() for f in sorted(glob.glob(os.path.join(ROOT, 'generated/game/x86_recomp.*.cpp')))]
    name = 'X86_FUNC(__imp__sub_%08X)' % addr
    for src in _files:
        i = src.find(name)
        if i < 0:
            continue
        body = src[i:src.index('\n}\n', i)]
        ins, labels = [], set()
        # the generated code's fall-through into the function that follows
        m = re.search(r'\bsub_([0-9A-F]{8})\(ctx, base\); return; \}\s*$', body)
        FALL[addr] = int(m.group(1), 16) if m else None
        for line in body.splitlines():
            m = re.match(r'\s+// ([0-9A-F]{8}) (.*)$', line)
            if m:
                ins.append((int(m.group(1), 16), m.group(2).strip()))
                CODE[(addr, ins[-1][0])] = ''
                continue
            if ins and not line.startswith('loc_'):
                CODE[(addr, ins[-1][0])] += ' ' + line.strip()
            # the listing leaves out a memory operand's size when no register gives it (dec [eax+0x24]): the
            # generated code's access says it
            k = re.search(r'X86_MEM(8|16)\(', line)
            if k and ins and '[' in ins[-1][1] and ' ptr ' not in ins[-1][1]:
                va, text = ins[-1]
                ins[-1] = (va, text.replace('[', '%s ptr [' % ('byte' if k.group(1) == '8' else 'word'), 1))
            m = re.match(r'loc_([0-9A-F]{8}):', line)
            if m:
                labels.add(int(m.group(1), 16))
        return ins, labels
    return None, None


def ret_pop(addr, depth=0):
    """what the function at addr pops past its return address (its ret N, or that of the function it ends by
    jumping into), or None when unknown"""
    ins, _ = listing(addr)
    for _, text in ins or []:
        if text == 'ret':
            return 0
        if text.startswith('ret '):
            return int(text[4:], 16) if text[4:].startswith('0x') else int(text[4:])
    vas = {v for v, _ in ins or []}
    for _, text in ins or []:
        m = re.match(r'jmp (0x[0-9A-Fa-f]+)$', text)
        if m and int(m.group(1), 16) not in vas and depth < 4:
            return ret_pop(int(m.group(1), 16), depth + 1)
    return None


def names():
    out = {}
    ref = os.path.expanduser('~/ref/src/engine/shared/functions.cpp')
    if os.path.exists(ref):
        for m in re.finditer(r'\{"([A-Za-z0-9_:]+)", 0x([0-9a-fA-F]{8})', open(ref, errors='replace').read()):
            out[int(m.group(2), 16)] = m.group(1).replace('::', '_')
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
        self.seg = None
        if t.startswith('fs:['):
            # the thread block (the SEH frame chain at fs:[0]): an address from the thread's fs base
            self.seg, t = 'fs', t[3:]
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
            self.value = int(t, 16) if t.lower().lstrip('-').startswith('0x') else int(t)
            self.value &= 0xFFFFFFFF

    def regs(self):
        """the registers an operand reads (its own, or a memory operand's base and index)"""
        if self.kind == 'reg':
            return {self.text}
        if self.kind in ('reg16', 'reg8l', 'reg8h'):
            return {dict(REGS16, **REGS8L, **REGS8H)[self.text]}
        if self.kind == 'mem':
            return set(re.findall(r'\b(e[a-ds][xip]|e[sd]i|e[bs]p)\b', self.text))
        return set()

    def addr(self):
        """the address expression of a memory operand"""
        parts = []
        for term in re.findall(r'[+-]?[^+-]+', self.text[1:-1].replace(' ', '')):
            sign = '-' if term.startswith('-') else '+'
            term = term.lstrip('+-')
            m = re.match(r'(\w+)\*(\d)$', term)
            if m:
                if m.group(1) not in REGS32:
                    raise ValueError('index ' + term)
                parts.append((sign, 'c.%s * %s' % (m.group(1), m.group(2))))
            elif term in REGS32:
                parts.append((sign, 'c.' + term))
            else:
                parts.append((sign, '0x%Xu' % (int(term, 16) & 0xFFFFFFFF)))
        e = ''
        for i, (s, p) in enumerate(parts):
            e += (p if s == '+' else '0u - ' + p) if i == 0 else ' %s %s' % (s, p)
        if self.seg == 'fs':
            e = 'c.fs_base' if e == '0x0u' else 'c.fs_base + ' + e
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
            return 'c.xmm[%s].u[0]' % self.text[3:]
        if self.kind == 'imm':
            return '0x%Xu' % self.value
        if self.size in (64, 128):
            raise ValueError('%d-bit memory' % self.size)
        return {8: 'uint32_t(R8(%s))', 16: 'uint32_t(R16(%s))', 32: 'R32(%s)', None: 'R32(%s)'}[self.size] % self.addr()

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
            if self.size in (64, 128):
                raise ValueError('%d-bit memory' % self.size)
            return {8: 'W8(%s, uint8_t(%s));', 16: 'W16(%s, uint16_t(%s));', 32: 'W32(%s, %s);', None: 'W32(%s, %s);'}[self.size] % (self.addr(), v)
        raise ValueError('write to ' + self.text)


def xmm(op):
    return 'c.xmm[%s]' % op.text[3:]


def cond(jcc, flags):
    """the C++ condition of jcc after the flag setter, or None"""
    if not flags:
        return None
    kind, a, b, size = flags
    if kind == 'ah':
        # sahf: the flags from ah (sf 0x80, zf 0x40, pf 4, cf 1)
        t = {'jz': 0x40, 'jb': 0x1, 'jbe': 0x41, 'jp': 0x4, 'js': 0x80}
        n = {'jnz': 'jz', 'jnb': 'jb', 'jnbe': 'jbe', 'jnp': 'jp', 'jns': 'js'}
        if jcc in t:
            return '(%s & 0x%Xu) != 0' % (a, t[jcc])
        if jcc in n:
            return '(%s & 0x%Xu) == 0' % (a, t[n[jcc]])
        return None
    if jcc in ('jp', 'jnp') and kind != 'fcmp':
        r = {'cmp': '%s - %s', 'test': '%s & %s'}.get(kind, '%s') % ((a, b) if kind in ('cmp', 'test') else (a,))
        return '%sEvenParity(%s)' % ('' if jcc == 'jp' else '!', r)
    m = {8: '0xFFu', 16: '0xFFFFu'}.get(size)
    s = SIGNED.get(size, 'int32_t')
    if kind == 'cmp':
        # byte and word reads come out narrow already; only an immediate needs cutting to the size
        def narrow(x):
            k = re.match(r'0x([0-9A-F]+)u$', x)
            return '0x%Xu' % (int(k.group(1), 16) & int(m[:-1], 16)) if m and k else x
        A, B = narrow(a), narrow(b)
        t = {'jz': '%s == %s', 'jnz': '%s != %s', 'jb': '%s < %s', 'jnb': '%s >= %s', 'jbe': '%s <= %s', 'jnbe': '%s > %s',
             'jl': '%s(%%s) < %s(%%s)' % (s, s), 'jnl': '%s(%%s) >= %s(%%s)' % (s, s),
             'jle': '%s(%%s) <= %s(%%s)' % (s, s), 'jnle': '%s(%%s) > %s(%%s)' % (s, s)}
        if jcc in ('js', 'jns'):
            return '%s(%s - %s) %s 0' % (s, A, B, '<' if jcc == 'js' else '>=')
        return t[jcc] % (A, B) if jcc in t else None
    if kind in ('test', 'logic', 'arith'):
        r = '%s(%s & %s)' % (s, a, b) if kind == 'test' else '%s(%s)' % (s, a)
        if jcc in ('jz', 'jnz'):
            z = '(%s & %s)' % (a, b) if kind == 'test' else a
            return '%s %s 0' % (z, '==' if jcc == 'jz' else '!=')
        t = {'js': '%s < 0', 'jns': '%s >= 0'}
        if kind != 'arith':
            # and, or, xor and test clear the overflow and carry flags
            t.update({'jl': '%s < 0', 'jnl': '%s >= 0', 'jle': '%s <= 0', 'jnle': '%s > 0'})
            if jcc in ('jb', 'jnb', 'jbe', 'jnbe'):
                z = '%s(%s & %s)' % (s, a, b) if kind == 'test' else '%s(%s)' % (s, a)
                return {'jb': 'false', 'jnb': 'true', 'jbe': '%s == 0' % z, 'jnbe': '%s != 0' % z}[jcc]
        return t[jcc] % r if jcc in t else None
    if kind == 'fcmp':
        t = {'jnbe': '%s > %s', 'jnb': '%s >= %s', 'jb': '!(%s >= %s)', 'jbe': '!(%s > %s)', 'jz': '!(%s < %s || %s > %s)',
             'jnz': '(%s < %s || %s > %s)', 'jp': 'std::isnan(%s) || std::isnan(%s)', 'jnp': '!std::isnan(%s) && !std::isnan(%s)'}
        if jcc not in t:
            return None
        return t[jcc] % ((a, b, a, b) if t[jcc].count('%s') == 4 else (a, b))
    return None


def negate(c):
    """!c, written plainly for a single integer comparison"""
    if c.startswith('!(') and c.endswith(')'):
        inner, level = c[2:-1], 0
        for ch in inner:
            level += (ch == '(') - (ch == ')')
            if level < 0:
                break
        if level == 0:
            return inner
    m = re.match(r'(!?)(\w+)\((.*)\)$', c)
    if m and m.group(2) != 'std':
        # a single call (EvenParity(...)): its ! added or taken off
        level = 0
        for ch in m.group(3):
            level += (ch == '(') - (ch == ')')
            if level < 0:
                break
        if level == 0:
            return c[1:] if m.group(1) else '!' + c
    # a float compare (an xmm register, the fa/fb temporaries or the x87 da/db ones) is false on a NaN both ways: ! only
    if '.f[0]' in c or re.search(r'\b[fd][ab]\b', c) or 'isnan' in c or '&&' in c or '||' in c:
        return '!(%s)' % c
    if c in ('true', 'false'):
        return 'false' if c == 'true' else 'true'
    for a, b in ((' == ', ' != '), (' != ', ' == '), (' <= ', ' > '), (' >= ', ' < '), (' < ', ' >= '), (' > ', ' <= ')):
        if c.count(a.strip()) == 1 and a in c and sum(c.count(o) for o in (' == ', ' != ', ' <= ', ' >= ', ' < ', ' > ')) == 1:
            return c.replace(a, b)
    return '!(%s)' % c


ARITH = {'add': '+', 'sub': '-', 'and': '&', 'or': '|', 'xor': '^'}
FLAGNAMES = r'\b(?:cf|zf|sf|of|pf|af)\b'


def from_generated(code):
    """an instruction the draft does not know, taken over from its generated translation when that reads no CPU
    flags and does not branch (x87 loads, stores and arithmetic, fnstsw, rep movs): (code, sets flags), or None"""
    code = code.strip()
    sets = bool(re.search(FLAGNAMES + r' = ', code))
    code = re.sub(FLAGNAMES + r' = [^;]*;\s*', '', code)
    if re.search(FLAGNAMES, code) or re.search(r'\bc[ab]\b|goto|return|x86_icall|X86_PUSH32|X86_POP32', code):
        return None
    for mac, ty in (('X86_MEMF32', 'float'), ('X86_MEMF64', 'double'), ('X86_MEM64', 'uint64_t'), ('X86_MEM32', 'uint32_t'), ('X86_MEM16', 'uint16_t'),
                    ('X86_MEM8', 'uint8_t')):
        code = code.replace(mac + '(', 'kernel::G<%s>(' % ty)
    code = re.sub(r'\*X86_PTR\((\w+), ea\)', r'kernel::G<\1>(ea)', code)
    code = re.sub(r'\bc\b', 'c_', code)  # a local of the generated code named c (shrd's count) would hide the context
    code = re.sub(r'\bX87_ST\(', 'ST(c, ', code)
    code = re.sub(r'\bctx\b', 'c', code)
    code = re.sub(r'\bbase\b', 'kernel::g_base', code)
    if 'X86_' in code:
        return None
    # the common shapes written plainly
    m = re.match(r'\{ uint32_t ea = \(uint32_t\)\((.*?)\); kernel::G<float>\(ea\) = \(float\)ST\(c, 0\); x87_pop\(c\); \}$', code)
    if m:
        code = 'FstpF(c, %s);' % m.group(1)
    m = re.match(r'\{ uint32_t ea = \(uint32_t\)\((.*?)\); x87_push\(c, \(double\)kernel::G<float>\(ea\)\); \}$', code)
    if m:
        code = 'x87_push(c, double(F(%s)));' % m.group(1)
    code = re.sub(r'^\{ (x86_rep_(?:movs|stos)\(c, kernel::g_base, \d\);) \}$', r'\1', code)
    return code, sets


# helpers a draft may use, printed once before the drafts that need them (for the file's anonymous namespace)
HELPERS = [
    ('ST(c,', '// st(i) of the x87 stack\ninline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }'),
    ('FstpF(', '// fstp dword [a]: st0 stored as a float and popped\ninline void FstpF(X86Context& c, uint32_t a) {\n'
               '    kernel::G<float>(a) = float(ST(c, 0));\n    x87_pop(c);\n}'),
    ('LahfOf(', '// lahf after ucomiss a, b (or fucomip with st0 a, st(i) b): ah from the compare\'s flags (zf 0x40, pf 4, cf 1;\n'
                '// bit 1 is always set, sf and af clear)\ninline uint32_t LahfOf(double a, double b) {\n'
                '    const bool un = a != a || b != b;\n'
                '    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);\n}'),
    ('EvenParity(', '// the parity flag: set when the low byte of a result has an even number of bits set\n'
                    'inline bool EvenParity(uint32_t v) {\n    v &= 0xFF;\n    v ^= v >> 4;\n    v ^= v >> 2;\n    v ^= v >> 1;\n'
                    '    return !(v & 1);\n}'),
]


def helpers(text):
    """the helper definitions the drafts in text use"""
    return '\n'.join(h for key, h in HELPERS if key in text or (key == 'ST(c,' and ('FstpF(' in text or 'ST(c, ' in text)))


def draft(addr, nm, plain=False):
    """(code, todo count, instruction count, [(callee, return address)], loop, icall), or None"""
    ins, labels = listing(addr)
    if ins is None:
        return None
    vas = {v for v, _ in ins}
    nexts = {ins[i][0]: (ins[i + 1][0] if i + 1 < len(ins) else None) for i in range(len(ins))}
    out = []  # [kind, text, va, asm]: kind 'code', 'label', 'goto' (if/goto line), 'flag' (a flag temporary)
    todo, flags, calls, loop, icall = 0, None, [], False, False
    ran_on = None
    used_temps = set()

    def emit(kind, text, va=None, asm=None):
        out.append([kind, text, va, asm])

    def set_flags(kind, a, b, size):
        """a flag setter: its operands now, as expressions; kept as temporaries if something runs before the use"""
        nonlocal flags
        emit('flag', None)
        flags = [kind, a, b, size, len(out) - 1, len(out)]

    def use_flags():
        """the flags for a branch: temporaries when code ran between the setter and here"""
        if not flags:
            return None
        kind, a, b, size, slot, after = flags
        ran = any(o[0] == 'code' for o in out[after:])
        if not ran or a in ('da', 'ua', 'fa'):  # (already in its temporaries: used once before)
            return (kind, a, b, size)
        fl = kind == 'fcmp'
        ta, tb = ('fa', 'fb') if fl else ('ua', 'ub')
        used_temps.add('float' if fl else 'uint32_t')
        out[slot] = ['code', '%s = %s;%s' % (ta, a, (' %s = %s;' % (tb, b)) if b is not None else ''), None, None]
        flags[1], flags[2] = ta, (tb if b is not None else None)
        flags[5] = len(out)
        return (kind, ta, tb if b is not None else None, size)

    if ins and ins[0][0] != addr and addr in vas:
        # a part of the function lies below its entry (a block it jumps back to): start at the entry
        labels.add(addr)
        emit('goto', 'goto loc_%08X;' % addr)
    for va, text in ins:
        if va in labels:
            emit('label', 'loc_%08X' % va)
            flags = None
        mnem, _, rest = text.partition(' ')
        ops = [o.strip() for o in re.split(r',(?![^\[]*\])', rest)] if rest else []
        nxt = nexts[va]
        line, kind = None, 'code'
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
                line = d.write(s.addr())
            elif mnem == 'push':
                line = 'Push(c, %s);' % Op(ops[0], 32).read()
            elif mnem == 'pop':
                line = Op(ops[0], 32).write('Pop(c)')
            elif mnem == 'leave':
                line = 'c.esp = c.ebp; c.ebp = Pop(c);'
            elif mnem == 'call':
                t = Op(ops[0], 32)
                if nxt is None:
                    raise ValueError('a call as the last instruction: its return address is not known')
                if t.kind != 'imm':
                    icall = True
                    line = 'CallAt(c, %s, 0x%08X);' % (t.read(), nxt)
                else:
                    line = 'CallAt(c, 0x%08X, 0x%08X);' % (t.value, nxt)
                    calls.append((t.value, nxt))
                flags = None
            elif mnem == 'jmp':
                t = Op(ops[0], 32)
                if t.kind == 'imm' and t.value in vas:
                    line, kind = 'goto loc_%08X;' % t.value, 'goto'
                    labels.add(t.value)
                    loop |= t.value <= va
                elif t.kind != 'imm' and re.search(r'switch \(X86_MEM32', CODE.get((addr, va), '')):
                    # a jump table: the generated code's switch on the table entry, each case a goto to its label
                    cases = re.findall(r'case (0x[0-9A-F]+)u: goto loc_([0-9A-F]{8});', CODE[(addr, va)])
                    e = t.read()
                    body = ['switch (%s) {  // %08X %s' % (e, va, text)]
                    for cv, lb in cases:
                        body.append('case %su: goto loc_%s;' % (cv, lb))
                        labels.add(int(lb, 16))
                        loop |= int(lb, 16) <= va
                    body.append('default: return Jump(c, %s);' % e)
                    body.append('}')
                    line, kind = '\n'.join(body), 'goto'
                    emit(kind, line, None, None)
                    line = None
                else:
                    icall |= t.kind != 'imm'
                    line = 'return Jump(c, %s);' % ('0x%08X' % t.value if t.kind == 'imm' else t.read())
                    if t.kind == 'imm':
                        calls.append((t.value, None))
            elif mnem == 'ret':
                line = 'return Ret(c%s);' % (', 0x%X' % Op(ops[0]).value if ops else '')
            elif mnem.startswith('j'):
                t = Op(ops[0], 32)
                f = use_flags()
                cnd = cond(JCC.get(mnem, mnem), f)
                if cnd is None:
                    line = '// TODO: %s (flags not followed)' % text
                    todo += 1
                elif t.value in vas:
                    line, kind = 'if (%s) goto loc_%08X;' % (cnd, t.value), 'goto'
                    labels.add(t.value)
                    loop |= t.value <= va
                else:
                    line, kind = 'if (%s) return Jump(c, 0x%08X);' % (cnd, t.value), 'goto'
                    calls.append((t.value, None))
            elif mnem.startswith('set') and len(ops) == 1:
                f = use_flags()
                cnd = cond(JCC.get('j' + mnem[3:], 'j' + mnem[3:]), f)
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
                if mnem == 'test' and ops[0] == ops[1]:
                    set_flags('logic', a.read(), None, a.size or 32)
                else:
                    set_flags(mnem, a.read(), b.read(), a.size or 32)
                line = None
                kind = 'none'
            elif mnem in ('add', 'sub', 'and', 'or', 'xor', 'shl', 'shr', 'sar', 'inc', 'dec', 'neg', 'not', 'imul') and \
                    not (mnem == 'imul' and len(ops) == 1):
                d = Op(ops[0])
                size = d.size
                fl = None
                if mnem in ('inc', 'dec', 'neg', 'not'):
                    v = {'inc': '%s + 1u', 'dec': '%s - 1u', 'neg': '0u - %s', 'not': '~%s'}[mnem] % d.read()
                    fl = None if mnem == 'not' else 'arith'
                else:
                    s = Op(ops[-1], d.size)
                    if d.kind == 'mem' and d.size is None:
                        d.size = size = s.size
                    if mnem in ('xor', 'sub') and ops[0] == ops[1]:
                        v, fl = '0u', 'logic'
                    elif mnem in ('shl', 'shr', 'sar'):
                        if s.kind == 'imm' and s.value & 31 == 0:
                            v, fl = d.read(), None
                        else:
                            sh = '%uu' % (s.value & 31) if s.kind == 'imm' else '(c.ecx & 31)'
                            if mnem == 'sar':
                                v = 'uint32_t(%s(%s) >> %s)' % (SIGNED[size or 32], d.read(), sh)
                            else:
                                v = '%s %s %s' % (d.read(), '<<' if mnem == 'shl' else '>>', sh)
                            fl = 'arith' if s.kind == 'imm' else None
                    elif mnem == 'imul':
                        if len(ops) == 3:
                            v = 'uint32_t(uint32_t(%s) * uint32_t(%s))' % (Op(ops[1]).read(), Op(ops[2]).read())
                        else:
                            v = 'uint32_t(uint32_t(%s) * uint32_t(%s))' % (d.read(), s.read())
                        fl = None
                    elif mnem == 'sub' or mnem == 'add':
                        v = '%s %s %s' % (d.read(), ARITH[mnem], s.read())
                        fl = 'arith'
                    else:
                        v = '%s %s %s' % (d.read(), ARITH[mnem], s.read())
                        fl = 'logic'
                if mnem == 'sub' and ops[0] != ops[1]:
                    # sub sets the flags as cmp does: kept as a compare of the operands before
                    set_flags('cmp', d.read(), Op(ops[1], d.size).read(), size or 32)
                    emit('code', d.write(v), va, text)
                    line, kind = None, 'none'
                else:
                    line = d.write(v)
                    emit('code', line, va, text)
                    line, kind = None, 'none'
                    if fl:
                        set_flags(fl, d.read(), None, size or 32)
                    else:
                        flags = None
            elif mnem in ('imul', 'mul') and len(ops) == 1:
                s = Op(ops[0], 32)
                if s.size in (8, 16):  # al by a byte into ax; ax by a word into dx:ax (the upper halves stay)
                    sg = ('int32_t(int%d_t(%%s))' if mnem == 'imul' else 'uint32_t(uint%d_t(%%s))') % s.size
                    line = 'SetLow16(c.eax, uint32_t(%s * %s));' % (sg % 'c.eax', sg % s.read())
                    if s.size == 16:
                        line = '{ const uint32_t p = uint32_t(%s * %s); SetLow16(c.eax, p); SetLow16(c.edx, p >> 16); }' % (sg % 'c.eax', sg % s.read())
                elif mnem == 'imul':
                    line = '{ const int64_t p = int64_t(int32_t(c.eax)) * int32_t(%s); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }' % s.read()
                else:
                    line = '{ const uint64_t p = uint64_t(c.eax) * %s; c.eax = uint32_t(p); c.edx = uint32_t(p >> 32); }' % s.read()
                flags = None
            elif mnem == 'cdq':
                line = 'c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;'
            elif mnem in ('movss', 'movd'):
                d, s = Op(ops[0], 32), Op(ops[1], 32)
                if d.kind == 'xmm' and s.kind in ('mem', 'reg'):
                    line = 'LoadSS(c, %s, %s);' % (d.text[3:], s.read())
                elif d.kind == 'xmm' and s.kind == 'xmm':
                    line = '%s.u[0] = %s.u[0];' % (xmm(d), xmm(s))
                else:
                    line = d.write('%s.u[0]' % xmm(s))
            elif mnem in ('movaps', 'movups', 'movdqa') and ops[0].startswith('xmm') and ops[1].startswith('xmm'):
                line = '%s = %s;' % (xmm(Op(ops[0])), xmm(Op(ops[1])))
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
                set_flags('fcmp', '%s.f[0]' % xmm(d), sv, 32)
                line, kind = None, 'none'
            elif mnem == 'cvttss2si':
                d, s = Op(ops[0]), Op(ops[1], 32)
                sv = '%s.f[0]' % xmm(s) if s.kind == 'xmm' else 'F(%s)' % s.addr()
                line = d.write('uint32_t(sse_cvtt(%s))' % sv)
            elif mnem == 'cvtsi2ss':
                d, s = Op(ops[0]), Op(ops[1], 32)
                line = '%s.f[0] = float(int32_t(%s));' % (xmm(d), s.read())
            elif mnem in ('fucomip', 'fcomip', 'fucomi', 'fcomi') and re.match(r'st0,st\(?\d\)?$', rest.replace(' ', '')):
                # the compare's operands kept as doubles (the pop takes st0 away)
                i = int(re.findall(r'\d', ops[1])[0])
                emit('code', 'da = ST(c, 0); db = ST(c, %d);%s' % (i, ' x87_pop(c);' if mnem.endswith('p') else ''), va, text)
                set_flags('fcmp', 'da', 'db', 64)
                line, kind = None, 'none'
            elif mnem == 'lahf':
                f = use_flags()
                if f and f[0] == 'fcmp':
                    line = 'SetHigh8(c.eax, LahfOf(%s, %s));' % (f[1], f[2])
                else:
                    line = '// TODO: %s (flags not followed)' % text
                    todo += 1
            elif mnem == 'sahf':
                set_flags('ah', '((c.eax >> 8) & 0xFF)', None, 8)
                line, kind = None, 'none'
            elif mnem == 'sbb' and len(ops) == 2 and ops[0] == ops[1] and ops[0] in REGS32:
                f = use_flags()
                cnd = cond('jb', f)
                if cnd is None:
                    line = '// TODO: %s (flags not followed)' % text
                    todo += 1
                else:
                    line = 'c.%s = (%s) ? 0xFFFFFFFFu : 0u;' % (ops[0], cnd)
                    flags = None
            elif mnem == 'nop':
                line, kind = None, 'none'
            elif kind == 'code':
                g = from_generated(CODE.get((addr, va), ''))
                if g is None:
                    line = '// TODO: %s' % text
                    todo += 1
                elif not g[0]:
                    line, kind = None, 'none'  # no code (fwait)
                else:
                    line = g[0]
                    if g[1]:
                        flags = None
        except (ValueError, KeyError, IndexError, AttributeError) as e:
            line, kind = '// TODO: %s (%s)' % (text, e), 'code'
            todo += 1
        if line is not None:
            emit(kind, line, va, text)
        # the generated code runs on from here into another function (a part of this one the recomp split off):
        # it returns to this function's caller
        m = re.search(r'\bsub_([0-9A-F]{8})\(ctx, base\); return; \}$', CODE.get((addr, va), ''))
        if m and not mnem.startswith('j') and mnem not in ('call', 'ret'):
            t = int(m.group(1), 16)
            emit('code', 'return Jump(c, 0x%08X);' % t, va, 'runs on into %08X' % t)
            calls.append((t, None))
            ran_on = va

    # a call to itself is a loop too (a generated case can recurse without end)
    loop |= any(t == addr for t, _ in calls)
    # a function that runs on into the next one jumps there (it returns to this one's caller)
    last = ins[-1][1].split(' ')[0]
    if last not in ('ret', 'jmp') and FALL.get(addr) and ran_on != ins[-1][0]:
        emit('code', 'return Jump(c, 0x%08X);' % FALL[addr], ins[-1][0], 'runs on into %08X' % FALL[addr])
        calls.append((FALL[addr], None))
    # labels never jumped to are dropped; a forward if-goto over a stretch with no labels and no gotos into it
    # becomes an if
    def targets():
        return [m for o in out if o[0] == 'goto' for m in re.findall(r'goto (loc_[0-9A-F]{8})', o[1])]
    changed = True
    while changed:
        changed = False
        t = targets()
        for i, o in enumerate(out):
            m = re.match(r'if \((.*)\) goto (loc_[0-9A-F]{8});$', o[1] or '') if o[0] == 'goto' else None
            if not m or t.count(m.group(2)) != 1:
                continue
            j = next((k for k in range(i + 1, len(out)) if out[k][0] == 'label' and out[k][1] == m.group(2)), None)
            if j is None or j == i + 1:
                continue
            inner = out[i + 1:j]
            if any(x[0] == 'label' for x in inner):
                continue
            level = 0
            for x in inner:
                level += (x[0] == 'if') - (x[0] == 'end')
                if level < 0:
                    break
            if level != 0:
                continue
            out[i] = ['if', 'if (%s) {' % negate(m.group(1)), o[2], o[3]]
            out[j] = ['end', '}', None, None]
            for x in inner:
                x.append('in')
            changed = True
            break
    t = set(targets())
    lines, depth = [], 1
    for o in out:
        k, text, va, asm = o[0], o[1], o[2], o[3]
        if k in ('none', 'flag') or text is None:
            continue
        if k == 'label':
            if text in t:
                lines.append('%s:' % text)
            continue
        if k == 'end':
            depth -= 1
        pad = '    ' * depth
        if plain or asm is None or text.startswith('// TODO'):
            lines.append(pad + text.replace('\n', '\n' + pad))
        else:
            lines.append('%s%s  // %08X %s' % (pad, text, va, asm))
        if k == 'if':
            depth += 1
    # a label straight before a closing brace needs a statement
    for i in range(len(lines) - 1):
        if lines[i].endswith(':') and lines[i + 1].strip() == '}':
            lines[i] += ';'
    if lines and lines[-1].endswith(':'):
        lines[-1] += ';'
    fn = nm or 'Func_%08X' % addr
    body = '\n'.join(lines)
    # the flag temporaries a branch needed (a compare's operands, kept past the code run between it and the branch)
    temps = ''
    for ty, names_ in (('uint32_t', ('ua', 'ub')), ('float', ('fa', 'fb')), ('double', ('da', 'db'))):
        used = [n for n in names_ if re.search(r'\b%s\b' % n, body)]
        if used:
            temps += '    %s %s;\n' % (ty, ', '.join('%s = 0' % n for n in used))
    head = '' if plain else '// DRAFT %08X %s: %d instructions%s\n' % (addr, fn, len(ins), ', %d TODO' % todo if todo else ', complete')
    code = head + 'void %s(X86Context& c) {\n%s%s\n}\n' % (fn, temps, body)
    return code, todo, len(ins), calls, loop, icall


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
    tests, only_list, plain = '--tests' in sys.argv, '--list' in sys.argv, '--plain' in sys.argv
    nm = names()
    drafts = []
    if not only_list:
        # the helpers come first: draft every function once to see which it uses
        h = helpers(''.join((draft(int(a, 16), nm.get(int(a, 16)), plain) or ('',))[0] for a in args))
        if h:
            print('// helpers the drafts below use (in the file\'s anonymous namespace)\n%s\n' % h)
    for a in args:
        addr = int(a, 16)
        r = draft(addr, nm.get(addr), plain)
        if r is None:
            print('// %08X: no recompiled function' % addr)
            continue
        drafts.append((addr, r))
        if only_list:
            print('%08X %4d %s%s%s %s' % (addr, r[2], 'complete' if not r[1] else '%d-TODO' % r[1],
                                         ' loop' if r[4] else '', ' icall' if r[5] else '', nm.get(addr, '-')))
        else:
            print(r[0])
    if only_list:
        return
    print('// DECOMP_FUNC lines')
    for addr, r in drafts:
        print('DECOMP_FUNC(%08X) { decomp::%s(ctx); }' % (addr, nm.get(addr) or 'Func_%08X' % addr))
    if tests:
        mine = {a for a, _ in drafts}
        callees = sorted({t for _, r in drafts for t, _ in r[3]} - mine)
        kinds = standin_kinds(callees)
        print('\n// test suite skeleton (tools/decomp/tests/): stand-ins for standins.h (the functions drafted here are')
        print('// STANDIN_D once they are decompiled), then the generated cases')
        for t in sorted({t for _, r in drafts for t, _ in r[3]}):
            pop = ret_pop(t)
            print('STANDIN%s(%08X, %s)%s' % ('_D' if kinds.get(t) or t in mine else '', t,
                  '0x%X' % pop if pop is not None else '0', '' if pop is not None else '  // pop not known: check it'))
        print(' '.join('DT_FN(%08X)' % a for a, _ in drafts))
        print('DT_SUITE(NAME) {\n    using namespace dt;\n    X86Context c;\n    for (int k = 0; k < 60; k++) {')
        for a, _ in drafts:
            print('        Soup(), SoupFrame(c, live), DT_CASE(c, base, %08X);' % a)
        print('    }\n}')


if __name__ == '__main__':
    main()
