#!/usr/bin/env python3
"""check_slices.py EXE [SECONDS] [PARTS] [JOBS]: every decompiled function compared with the original in real play.

Checking all of them in one run is too slow for the mission to play, so this makes PARTS runs of check_run.sh (default 8,
three at a time), each comparing its share of the functions. Prints for each run whether the mission played (draws a
frame), then how many functions were compared and the differences of each one that differed. For those, run
check_run.sh with DECOMP_CHECK_ONLY=<them> and once more with DECOMP_CHECK_SELF=<them>: what differs with the original
run against itself too is the test's doing (clock, host handles, push buffer)."""
import glob, os, re, subprocess, sys
from concurrent.futures import ThreadPoolExecutor

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
HERE = os.path.dirname(os.path.abspath(__file__))
exe = os.path.abspath(sys.argv[1])
secs, parts, jobs = (sys.argv[2:] + ['75', '8', '3'][len(sys.argv) - 2:])[:3]
parts, jobs = int(parts), int(jobs)
skip = set(re.search(r'DECOMP_CHECK_SKIP=([0-9A-F,]*)', open(HERE + '/check_run.sh').read())[1].split(','))
skip |= set(re.findall(r'^[0-9A-F]{8}', open(HERE + '/wait_skip.txt').read(), re.M))
funcs = set()
for f in glob.glob(ROOT + '/src/**/*.cpp', recursive=True):
    funcs |= set(re.findall(r'^DECOMP_(?:HOOKED_)?FUNC\(([0-9A-F]{8})\)', open(f, errors='replace').read(), re.M))
funcs = sorted(funcs - skip)


def run(i):
    d = '%s/.local/slice%d' % (ROOT, i)
    # check_run.sh waits for CG_ProcessSnapshots (0x28B220) to know that the mission is up
    only = ','.join(set(funcs[i::parts]) | {'0028B220'})
    with open(d + '.txt', 'w') as log:
        subprocess.run(['bash', HERE + '/check_run.sh', exe, d, secs, 'DECOMP_CHECK_ONLY=' + only], stdout=log,
                       stderr=subprocess.STDOUT, cwd=ROOT)
    o = open(d + '/run.out', errors='replace').read()
    fr = re.findall(r'frame (\d+), (\d+) draws', o)
    draws = (int(fr[-1][1]) - int(fr[-2][1])) / max(1, int(fr[-1][0]) - int(fr[-2][0])) if len(fr) > 1 else 0
    same = set(re.findall(r'DCHECK ([0-9A-F]{8}) ok [1-9]', o))
    print('part %d: %d functions, %d compared, %s (%d draws a frame), %s' % (
        i, len(funcs[i::parts]), len(same), 'played' if draws > 100 else 'DID NOT PLAY', draws,
        open(d + '.txt').read().splitlines()[-1]), flush=True)
    return same, re.findall(r'DCHECK ([0-9A-F]{8}) BAD(.*)', o)


compared, diffs = set(), {}
with ThreadPoolExecutor(jobs) as ex:
    for same, bad in ex.map(run, range(parts)):
        compared |= same
        for a, t in bad:
            diffs.setdefault(a, []).append(t.strip())
print('%d functions, %d compared in play, %d with differences' % (len(funcs), len(compared | set(diffs)), len(diffs)))
for a in sorted(diffs):
    print(a, len(diffs[a]), diffs[a][:4])
