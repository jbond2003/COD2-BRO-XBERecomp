#!/usr/bin/env python3
"""hooked.py: the functions the decomp must leave alone for now, because our PC features live in them: those
src/game overrides whole (X86_FUNC(sub_...)) and those holding a [[hook]] of config/game.toml (found by the hook's
call in the generated code), plus those already decompiled in src/decomp (and in the src/decomp folders listed in
DECOMP_ALSO, separated by ':', e.g. other worktrees). Prints one address a line with the reason; with an address
argument (or several, in one scan), says whether that function is free to decompile, or that it has no recompiled function of its own."""
import glob, os, re, sys

root = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
out = {}
# functions whose behaviour our features rely on without a hook in them (left for last too)
MANUAL = {0x0027E210: 'menu_mouse.cpp relies on its calls at 0x27E395 and 0x27E3D2',
          0x00282D10: 'sights.cpp relies on it (gun placement when aiming)',
          0x00279BE0: 'pc_settings.cpp relies on it (crosshair)',
          0x0027BB10: 'console.cpp relies on its cvar table'}
for a, why in MANUAL.items():
    out.setdefault(a, set()).add(why)
for f in glob.glob(os.path.join(root, 'src/game/*.cpp')):
    for m in re.finditer(r'X86_FUNC\(sub_([0-9A-Fa-f]{8})\)', open(f, errors='replace').read()):
        out.setdefault(int(m.group(1), 16), set()).add('overridden in ' + os.path.relpath(f, root))
for d in [os.path.join(root, 'src/decomp')] + [x for x in os.environ.get('DECOMP_ALSO', '').split(':') if x]:
    for f in glob.glob(os.path.join(d, '**', '*.cpp'), recursive=True):
        for m in re.finditer(r'^[A-Z][A-Z0-9_]*\(([0-9A-Fa-f]{8})[,)]', open(f, errors='replace').read(), re.M):
            out.setdefault(int(m.group(1), 16), set()).add('decompiled in ' + (os.path.relpath(f, root) if f.startswith(root) else f))
calls = re.findall(r'^\s*call\s*=\s*"(\w+)"', open(os.path.join(root, 'config/game.toml')).read(), re.M)
names = set(calls)
func_re = re.compile(r'^X86_FUNC\(__imp__sub_([0-9A-F]{8})\)')
funcs = set()
for f in glob.glob(os.path.join(root, 'generated/game/x86_recomp.*.cpp')):
    cur = None
    for line in open(f, errors='replace'):
        m = func_re.match(line)
        if m:
            cur = int(m.group(1), 16)
            funcs.add(cur)
            continue
        if cur is not None and '(ctx, base); cf = ctx.cf' in line:
            # "Hook(ctx, base); cf = ..." or, with on_true, "{ bool hook = Hook(ctx, base); cf = ..."
            n = line.split('(ctx, base)')[0].split()[-1]
            if n in names:
                out.setdefault(cur, set()).add('holds the [[hook]] ' + n)
if len(sys.argv) > 1:
    for arg in sys.argv[1:]:
        a = int(arg, 16)
        if a in out:
            print('%08X: %s' % (a, '; '.join(sorted(out[a]))))
        elif a not in funcs:
            print('%08X: no recompiled function of its own (a part of another one)' % a)
        else:
            print('%08X: free' % a)
else:
    for a in sorted(out):
        print('%08X %s' % (a, '; '.join(sorted(out[a]))))
