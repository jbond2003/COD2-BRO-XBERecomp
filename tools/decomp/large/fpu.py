"""fpu.py ADDR... | @FILE | --all [--dry]: the adds, multiplies and x87 arithmetic of these functions with the CPU's choice of
NaN (src/decomp/fpu.h). For functions written register for register (void Name(X86Context& c), one instruction a line);
lines that are changed already stay. Prints what it changed, and the arithmetic lines it did not know."""
import collections, glob, os, re, sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))))
OP = {'d + s': 'X87Add', 's + d': 'X87Add', 'd * s': 'X87Mul', 's * d': 'X87Mul', 'd - s': 'X87Sub', 's - d': 'X87SubR',
      'd / s': 'X87Div', 's / d': 'X87DivR'}
LOOP = r'for \(int i = 0; i < 4; i\+\+\) \{ float a = (c\.xmm\[\d\])\.f\[i\], b = v\.f\[i\]; \(void\)a; \%d\.f\[i\] = a ([+*]) b; \} \}(.*)$'


def convert(l):
    """one line of a function"""
    if 'double s =' in l or 'double d =' in l:
        m = re.search(r'double s = (?:\(double\))?kernel::G<(float|double)>\(ea\);', l)
        snan = ', IsSNaN(kernel::G<uint%d_t>(ea))' % (32 if m[1] == 'float' else 64) if m else ''
        l = re.sub(r'\(([ds] [-+*/] [ds])\)', lambda q: '%s(d, s%s)' % (OP[q[1]], snan) if q[1] in OP else q[0], l)
    m = re.match(r'^(\s*)\{ X86Xmm v = (c\.xmm\[\d\]); ' + LOOP % 3, l)
    if m:
        return '%s%s(%s, %s);%s' % (m[1], 'AddPS' if m[4] == '+' else 'MulPS', m[3], m[2], m[5])
    m = re.match(r'^(\s*)\{ (uint32_t ea = .*?;) X86Xmm v = kernel::G<X86Xmm>\(ea\); ' + LOOP % 3, l)
    if m:
        return '%s{ %s %s(%s, kernel::G<X86Xmm>(ea)); }%s' % (m[1], m[2], 'AddPS' if m[4] == '+' else 'MulPS', m[3], m[5])
    l = re.sub(r'(\.f\[\w\] = )a ([+*]) b;', lambda q: q[1] + ('AddSS' if q[2] == '+' else 'MulSS') + '(a, b);', l)
    m = re.match(r'^(\s*(?:if \(.*\) )?)(c\.xmm\[\d\]\.f\[\d\]) = \2 ([+*]) (.*);(\s*//.*)?$', l)
    if m:
        l = '%s%s = %s(%s, %s);%s' % (m[1], m[2], 'AddSS' if m[3] == '+' else 'MulSS', m[2], m[4], m[5] or '')
    return l


def bodies(s):
    """name -> where the text of each function written on the registers is"""
    out = {}
    for m in re.finditer(r'^(?:static |inline )*void (\w+)\(X86Context& c\) \{', s, re.M):
        nl = s.index('\n', m.start())
        l = s[m.start():nl]
        out.setdefault(m[1], (m.start(), s.index('\n}', m.start()) if l.count('{') > l.count('}') else nl))
    return out


def main():
    args = [a for a in sys.argv[1:] if a != '--dry']
    dry = '--dry' in sys.argv
    entry, text, where = {}, {}, {}
    for f in sorted(glob.glob(os.path.join(ROOT, 'src/decomp/**/*.cpp'), recursive=True)):
        s = text[f] = open(f, errors='surrogateescape').read()
        where[f] = bodies(s)
        for m in re.finditer(r'^DECOMP(?:_HOOKED)?_FUNC\((\w{8})\)(.*?)(?=^\S)', s + '\n#', re.M | re.S):
            entry[m[1]] = (f, m[2])
    want = sorted(entry) if args == ['--all'] else open(args[0][1:]).read().split() if args and args[0][0] == '@' else args
    work, files, changed, plain, left = collections.defaultdict(list), 0, 0, [], []
    for a in want:
        if a not in entry:
            print('no entry', a)
            continue
        f, b = entry[a]
        m = re.search(r'(\w+)\((?:ctx|c)\);', b)
        if m and m[1] in where[f]:
            work[f].append((where[f][m[1]], a))
        else:
            plain.append(a)
    for f, fns in work.items():
        s = text[f]
        helpers = False
        for (i, e), a in sorted(set(fns), reverse=True):  # from the end, so the places before stay right
            new = '\n'.join(convert(l) for l in s[i:e].split('\n'))
            changed += new != s[i:e]
            s = s[:i] + new + s[e:]
            for l in new.split('\n'):
                if re.search(r'// [0-9A-F]{8} (?:(?:add|mul)[sp]s|f(?:add|sub|mul|div)r?p?) ', l) and not re.search(r'(?:Add|Mul)(?:SS|PS|Ps)\w*\(|X87\w+\(d, s|\b(?:Add|Sub|Mul)\w*\(', l):
                    left.append('%s %s' % (a, l.strip()[:170]))
            helpers |= bool(re.search(r'\b(?:MulPs|AddPs)\(', new))
        if helpers:  # the file's own MulPs and AddPs
            s = re.sub(r'a\.f\[(\w)\] = a\.f\[\1\] ([+*]) b\.f\[\1\];',
                       lambda q: 'a.f[%s] = %s(a.f[%s], b.f[%s]);' % (q[1], 'AddSS' if q[2] == '+' else 'MulSS', q[1], q[1]), s)
        if s != text[f]:
            files += 1
            if '"decomp/fpu.h"' not in s:
                k = re.search(r'^#include "decomp/(?:decomp|regs)\.h"\n', s, re.M)
                s = s[:k.start()] + '#include "decomp/fpu.h"\n' + s[k.start():]
            if not re.search(r'using namespace (?:decomp::)?regs;', s):
                print('no "using namespace regs" in', os.path.relpath(f, ROOT))
            if not dry:
                open(f, 'w', errors='surrogateescape').write(s)
    print('%d functions %s in %d files; not register for register, left alone: %d' % (changed, 'to change' if dry else 'changed', files, len(plain)))
    for l in left:
        print('unknown form:', l)


main()
