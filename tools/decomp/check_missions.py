#!/usr/bin/env python3
"""check_missions.py EXE [--missions 1,2,..] [--parts 4] [--secs 75] [--jobs 3] [--only ADDR,..] [--self]

The decompiled functions compared with the original while each mission plays (check_slices.py does the first one only).
Each run starts a chapter from Chapter Select (0 is the prologue) with every mission unlocked and the player unhurt,
begins checking as the mission loads, and walks, looks, aims and fires. A mission is played PARTS times, each run
comparing its share of the functions. --only compares just those; --self runs their original against itself."""
import argparse, collections, glob, os, re, shutil, signal, subprocess, time
from concurrent.futures import ThreadPoolExecutor

ap = argparse.ArgumentParser()
ap.add_argument('exe')
ap.add_argument('--missions', default=','.join(map(str, range(1, 14))))
ap.add_argument('--parts', type=int, default=4)
ap.add_argument('--part', type=int, default=-1, help='only this part')
ap.add_argument('--secs', type=int, default=75)
ap.add_argument('--jobs', type=int, default=3)
ap.add_argument('--only', default='')
ap.add_argument('--self', action='store_true')
ap.add_argument('--tag', default='mission')
o = ap.parse_args()
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
exe = os.path.abspath(o.exe)
skip = set(re.search(r'DECOMP_CHECK_SKIP=([0-9A-F,]*)', open(HERE + '/check_run.sh').read())[1].split(','))
skip |= set(re.findall(r'^[0-9A-F]{8}', open(HERE + '/wait_skip.txt').read(), re.M))
# These differ now and then against themselves too (--self, missions 2 3 4 7 9 12): they draw, and the graphics chip's
# buffers go on being written by the host, or they read the clock or place a sound bank. 0027CAD0 only by the clock words
# 0x90A8A4 and 0x90A8A8. Listed apart from the differences that need a look
KNOWN = set("""00051B10 00075460 002476B0 0027CAD0 00286BC0 00300710 00313240 003134E0 00313790 00335B80 00335BF0
            00335C60""".split())
funcs = set()
for f in glob.glob(ROOT + '/src/**/*.cpp', recursive=True):
    funcs |= set(re.findall(r'^DECOMP_(?:HOOKED_)?FUNC\(([0-9A-F]{8})\)', open(f, errors='replace').read(), re.M))
funcs = sorted(funcs - skip)
if o.only:
    funcs, skip, o.parts = o.only.split(','), {'001FA400'}, 1


def run(job):
    m, part = job
    d = '%s/.local/%s%d_%d' % (ROOT, o.tag, m, part)
    shutil.rmtree(d, ignore_errors=True)
    os.makedirs(d)
    subprocess.run(['cp', '-aL', ROOT + '/.local/decomp_hdd', d + '/hdd'], check=True)
    only = ','.join(funcs[part::o.parts])
    env = dict(os.environ, DECOMP_CHECK='1', DECOMP_FORCE='1', DECOMP_CHECK_WAIT='1', DECOMP_CHECK_ONLY=only,
               DECOMP_CHECK_SKIP=','.join(sorted(skip)))
    if o.self:
        env['DECOMP_CHECK_SELF'] = only
    log = d + '/run.out'
    p = subprocess.Popen([exe, ROOT + '/assets'], cwd=d, env=env, stdout=open(log, 'w'), stderr=subprocess.STDOUT)

    def put(name, text):
        open(d + '/tmp_' + name, 'w').write(text + '\n')
        os.rename(d + '/tmp_' + name, d + '/' + name)

    def press(b, wait):
        put('cmd', b)
        time.sleep(wait)

    out = lambda: open(log, errors='replace').read()
    time.sleep(17)
    for _ in range(3):
        press('A 100', 3)
    put('con', 'thereisacow1337')
    time.sleep(1)
    for b, w in [('A 60', 3), ('DOWN 60', 1.2), ('DOWN 60', 1.2), ('A 60', 3)] + [('RIGHT 60', 1.5)] * m:
        press(b, w)
    press('A 60', 3)
    put('con', 'sv_cheats 1\ngod')
    put('check', '')
    # the briefing, the loading screen and the start screen: pressed on until the picture is the mission's
    playing = lambda: (lambda f: len(f) > 1 and (int(f[-1][1]) - int(f[-2][1])) > 150 * 60)(
        re.findall(r'frame (\d+), (\d+) draws', out()[-3000:]))
    for _ in range(120):
        press('A 20', 3)
        if p.poll() is not None or playing():
            break
    for _ in range(4):
        press('A 20', 3)
    end = time.time() + o.secs
    while time.time() < end and p.poll() is None:
        for b, w in [('LS 120', 2), ('LSL 60', 1), ('RT 10', 1), ('LT 120', 2), ('LS+L3 1500', 2), ('B 10', 1), ('RT 30', 1), ('X 10', 2)]:
            press(b, w)
    died = p.poll()
    if died is None:
        p.send_signal(signal.SIGKILL)
    p.wait()
    t = out()
    fr = re.findall(r'frame (\d+), (\d+) draws', t)
    draws = (int(fr[-1][1]) - int(fr[-2][1])) / 60 if len(fr) > 1 else 0
    same = set(re.findall(r'DCHECK ([0-9A-F]{8}) ok [1-9]', t))
    name = [x for x in re.findall(r'open D:\\sp\\(\w+)\\', t)]
    faults = len(re.findall(r'(?i)segmentation|terminate called|DCHECK fault', t))
    print('mission %d (%s) part %d: %d compared, %d draws a frame, faults %d%s' % (
        m, collections.Counter(name).most_common(1)[0][0] if name else '?', part, len(same), draws, faults,
        '' if died is None else ', ENDED with %s' % died), flush=True)
    shutil.rmtree(d + '/hdd', ignore_errors=True)
    return m, same, re.findall(r'DCHECK ([0-9A-F]{8}) BAD(.*)', t)


compared, diffs = set(), {}
parts = range(o.parts) if o.part < 0 else [o.part]
with ThreadPoolExecutor(o.jobs) as ex:
    for m, same, bad in ex.map(run, [(int(m), k) for m in o.missions.split(',') for k in parts]):
        compared |= same
        for a, t in bad:
            diffs.setdefault(a, []).append('m%d %s' % (m, t.strip()))
known = sorted(set() if o.self else KNOWN & set(diffs))
print('%d functions, %d compared, %d with differences, and %d that differ against themselves too: %s' % (
    len(funcs), len(compared | set(diffs)), len(diffs) - len(known), len(known), ' '.join(known)))
for a in sorted(set(diffs) - set(known)):
    print(a, len(diffs[a]), 'missions', ','.join(sorted({x.split()[0] for x in diffs[a]})), diffs[a][:4])
open('%s/.local/%s_compared.txt' % (ROOT, o.tag), 'w').write('\n'.join(sorted(compared)))
