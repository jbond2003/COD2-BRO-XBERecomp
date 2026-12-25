#!/usr/bin/env python3
"""site_pops.py: pops.json, the bytes the callee of each indirect call removes from the stack (its ret N), worked out from
the caller's own code: esp is followed over every path from the entry (a direct call pops what its callee's ret says), and
the one value that makes esp come out right where paths meet and at the ret is the pop. A site it cannot settle (a caller
that ends with leave, a callee that cleans up unevenly) is left out and pops 0; one settled as 0 is written when
something was pushed for it (a cdecl callee). Entries already there are kept.
A stand-in behind a pointer that pops the wrong count shifts the original's frame: a difference that is the test's own."""
import glob, json, os, re, sys

HERE = os.path.dirname(os.path.abspath(__file__))
GEN = os.path.join(HERE, '../../../generated/game')
CALL = re.compile(r'(\w+) 0x([0-9A-Fa-f]+)$')


def functions():
    out = {}
    for f in glob.glob(GEN + '/*.cpp'):
        cur = None
        for l in open(f):
            m = re.match(r'X86_FUNC\(__imp__sub_([0-9A-F]{8})\)', l)
            if m:
                cur = out[int(m.group(1), 16)] = []
            elif l[0] == '}':
                cur = None
            elif cur is not None:
                m = re.match(r'\s*// ([0-9A-F]{8}) (.*?)\s*$', l)
                if m:
                    cur.append((int(m.group(1), 16), m.group(2)))
                    continue
                m = re.match(r'\s*case 0x[0-9A-F]+u: goto loc_([0-9A-F]{8});', l)
                if m:
                    cur.append((None, int(m.group(1), 16)))
    return out


def ret_pop(F, a, memo, deep=0):
    if a in memo:
        return memo[a]
    memo[a] = None
    p = {int(t[4:] or '0', 16) if t[4:] else 0 for va, t in F.get(a, []) if va and re.match(r'ret\b', t)}
    if not p and deep < 8:  # it ends in jumps to other functions
        for va, t in F.get(a, []):
            m = va and re.match(r'jmp 0x([0-9A-Fa-f]+)$', t)
            if m and int(m.group(1), 16) in F and int(m.group(1), 16) != a:
                p.add(ret_pop(F, int(m.group(1), 16), memo, deep + 1))
    memo[a] = p.pop() if len(p) == 1 else None
    return memo[a]


def lin(a, b, k=1):
    r = dict(a)
    for x, v in b.items():
        r[x] = r.get(x, 0) + k * v
    return {x: v for x, v in r.items() if v or x == 0}


def solve(F, a, memo):
    """{return address: pop} of the indirect calls of function a: esp is entry + a sum of the sites' pops"""
    code = [(va, t) for va, t in F[a] if va]
    at = {va: i for i, (va, t) in enumerate(code)}
    jumped = {int(m.group(1), 16) for va, t in code for m in [re.match(r'j\w+ 0x([0-9A-Fa-f]+)$', t)] if m}
    tables, last = {}, None
    for va, t in F[a]:
        if va:
            last = va
        else:
            tables.setdefault(last, []).append(t)
    state, eqs, todo = {}, [], [(0, {0: 0}, None)]
    ret_of = {}
    while todo:
        i, sp, bp = todo.pop()
        while i < len(code):
            va, t = code[i]
            if i in state:
                eqs.append(lin(state[i][0], sp, -1))
                break
            state[i] = (sp, bp)
            op, _, ar = t.partition(' ')
            if op == 'push':
                sp = lin(sp, {0: -4})
            elif op == 'pop':
                sp = lin(sp, {0: 4})
                if ar == 'ebp':
                    bp = None
            elif op in ('add', 'sub') and ar.startswith('esp,'):
                m = re.match(r'esp, (-?)0x([0-9A-Fa-f]+)$', ar)
                if not m:
                    return {}
                v = int(m.group(2), 16)
                v = -v if m.group(1) else v
                v = v - (1 << 32) if v >= 1 << 31 else v
                sp = lin(sp, {0: v if op == 'add' else -v})
            elif t == 'mov ebp, esp':
                bp = sp
            elif t == 'mov esp, ebp' or op == 'leave':
                if bp is None:
                    return {}
                sp = lin(bp, {0: 4}) if op == 'leave' else bp
            elif re.match(r'(mov|lea|and|xchg) (\w+, )?esp\b', t) and (ar.startswith('esp') or op == 'xchg'):
                m = re.match(r'lea esp, \[(esp|ebp)([+-])0x([0-9A-Fa-f]+)\]$', t)
                if op == 'and' or t == 'lea esp, [esp]':
                    pass  # an aligned frame comes back through ebp
                elif m and (m.group(1) == 'esp' or bp):
                    sp = lin(sp if m.group(1) == 'esp' else bp, {0: int(m.group(2) + m.group(3), 16)})
                else:
                    return {}
            elif op == 'call':
                m = CALL.match(t)
                if m:
                    c = int(m.group(2), 16)
                    if c == 0x1F0FB0:
                        return {}
                    p = ret_pop(F, c, memo)
                    if p is None:
                        break  # never returns, or not known
                    sp = lin(sp, {0: p})
                elif i + 1 < len(code):
                    r = code[i + 1][0]
                    ret_of[r], k = 0, i - 1  # what this site can have pushed for it
                    while k >= 0 and not code[k][1].startswith('call'):
                        ret_of[r] += 4 * code[k][1].startswith('push ')
                        k -= 1
                    sp = lin(sp, {r: 1})
                else:
                    break
            elif op == 'ret':
                eqs.append(sp)
                break
            elif op == 'int3':
                break
            elif op == 'jmp':
                m = CALL.match(t)
                if m and int(m.group(2), 16) in at:
                    i = at[int(m.group(2), 16)]
                    continue
                if m:
                    eqs.append(sp) if int(m.group(2), 16) in F else None
                else:
                    todo += [(at[x], sp, bp) for x in tables.get(va, []) if x in at]
                    if va not in tables:
                        eqs.append(sp)
                break
            else:
                m = CALL.match(t)
                if m and op[0] == 'j' and int(m.group(2), 16) in at:
                    todo.append((at[int(m.group(2), 16)], sp, bp))
            i += 1
    known = {}
    while True:
        new = {}
        for e in eqs:
            c = e.get(0, 0) + sum(v * known[x] for x, v in e.items() if x and x in known)
            u = [(x, v) for x, v in e.items() if x and x not in known]
            if len(u) == 1 and -c % u[0][1] == 0 and 0 <= -c // u[0][1] <= 64:
                new[u[0][0]] = -c // u[0][1]
            elif not u and c:
                return {}  # the esp of this function is not followed right: nothing is taken from it
        if not new:
            break
        known.update(new)
    # a sum of pops that is 0 is 0 in each
    for e in eqs:
        u = [(x, v) for x, v in e.items() if x and x not in known]
        c = e.get(0, 0) + sum(v * known[x] for x, v in e.items() if x and x in known)
        if u and c == 0 and all(v > 0 for _, v in u):
            known.update({x: 0 for x, _ in u})
    # two or more unknown sites in one sum: each pops at most what was pushed since the call before it
    low, high = {x: 0 for x in ret_of if x not in known}, {x: v for x, v in ret_of.items() if x not in known}
    for _ in range(50):
        old = dict(low), dict(high)
        for e in eqs:
            u = [(x, v) for x, v in e.items() if x and x not in known]
            c = e.get(0, 0) + sum(v * known[x] for x, v in e.items() if x and x in known)
            for x, v in u:
                rest = [(w * low[y], w * high[y]) for y, w in u if y != x]
                a_, b_ = sorted((-(c + sum(min(r) for r in rest)) / v, -(c + sum(max(r) for r in rest)) / v))
                low[x], high[x] = max(low[x], a_), min(high[x], b_)
        if any(low[x] > high[x] for x in low):
            return known, len(ret_of)
        if old == (low, high):
            break
    known.update({x: int(v) for x, v in low.items() if v == high[x] and ret_of[x]})
    # what is left: what was pushed since the last jump or label, when that fits every sum it is in
    here = {}
    for i, (va, t) in enumerate(code[1:]):
        if va in ret_of:
            k, here[va] = i - 1, 0
            while k >= 0 and code[k][1][0] != 'j' and not code[k][1].startswith('call') and code[k + 1][0] not in jumped:
                here[va] += 4 * code[k][1].startswith('push ')
                k -= 1
    left = [e for e in eqs if any(x and x not in known for x in e)]
    if left and not any(e.get(0, 0) + sum(v * known.get(x, here.get(x, 0)) for x, v in e.items() if x) for e in left):
        known.update({x: here[x] for e in left for x in e if x and x not in known})
    return known, len(ret_of)


def main():
    F = functions()
    path = os.path.join(HERE, 'pops.json')
    old = {int(k, 16): v for k, v in json.load(open(path)).items()}
    memo, got, sites, pushed = {}, {}, 0, set()  # pushed: the sites with a push just before them (a 0 there is worth keeping: cdecl)
    for a in F:
        if not any(va and re.match(r'call (?!0x)', t) for va, t in F[a]):
            continue
        r = solve(F, a, memo)
        n = sum(1 for va, t in F[a] if va and re.match(r'call (?!0x)', t))
        code = [x for x in F[a] if x[0]]
        for i, (va, t) in enumerate(code[:-1]):
            if re.match(r'call (?!0x)', t):
                k = i - 1
                while k >= 0 and code[k][1][0] != 'j' and not code[k][1].startswith(('call', 'push')):
                    k -= 1
                if k >= 0 and code[k][1].startswith('push'):
                    pushed.add(code[i + 1][0])
        sites += n
        if r:
            got.update(r[0])
    clash = [(hex(k), old[k], got[k]) for k in old if k in got and got[k] != old[k]]
    got.update(old)
    print('%d indirect call sites, %d settled, %d that pop something; against the entries already there: %s' % (
        sites, len(got), sum(1 for v in got.values() if v), clash or 'the same'))
    if '--write' in sys.argv:
        json.dump({'%X' % k: v for k, v in sorted(got.items()) if v or k in pushed}, open(path, 'w'), separators=(',', ':'))


if __name__ == '__main__':
    main()
