"""textcheck.py [REPO] [N]: every commented line of the register for register files (src/decomp) against the generated
listing, without running anything: the comment is the instruction at that address, a call pushes the return address the
original pushes, and each constant of the code is one of the instruction (or of those just before it, whose flags it uses).
Prints the counts and the first N lines of each kind to be looked at. The made-up cases do not see a wrong return address."""
import re,glob,collections,sys
import os
R=sys.argv[1] if len(sys.argv)>1 else os.getcwd()
if R[-1]!='/': R+='/'
G=R+'generated/game/x86_recomp.*.cpp'
ins={}; push={}
for p in glob.glob(G):
    for m in re.finditer(r'^\s+// ([0-9A-F]{8}) (.+)$',open(p,errors='replace').read(),re.M): ins[int(m[1],16)]=m[2].strip()
for p in glob.glob(G):
    for m in re.finditer(r'// ([0-9A-F]{8}) call [^\n]*\n[^\n]*?X86_PUSH32\(0x([0-9A-F]+)u\)',open(p,errors='replace').read()): push[int(m[1],16)]=int(m[2],16)
V=sorted(ins); idx={v:i for i,v in enumerate(V)}
norm=lambda t: re.sub(r'\b(byte|word|dword|qword|tbyte|xmmword) ptr ','',t).replace(' ','')
def nums(t): return {int(x,16)&0xffffffff for x in re.findall(r'\b0x([0-9A-Fa-f]+)u?\b',t)}|{int(x) for x in re.findall(r'(?<![\w.\[%])(\d+)u?\b(?![.x])',t)}
C=collections.Counter(); ex=[]; n=0; calls=0; fn=set()
for f in sorted(glob.glob(R+'src/decomp/*/*.cpp')):
    s=open(f,errors='replace').read()
    if 'decomp/regs.h' not in s: continue
    for l in s.split('\n'):
        m=re.match(r'^\s*(\S.*?)  // ([0-9A-F]{8}) (.+)$',l)
        if not m: continue
        code,va,txt=m[1],int(m[2],16),m[3]
        if va not in ins: C['address not in the listing']+=1; ex.append(('noaddr',f,l)); continue
        n+=1; txt=re.sub(r' \((?!0x).*|; .*| / .*|, the caller.s flag$','',txt)
        if re.match('f(cos|sin|ptan|prem|sincos)',ins[va]): code=code.replace('~0x400','')
        if ins[va].endswith(', cl'): code=code.replace('& 31','')
        if 'runs on' in txt or re.match('movmskps|rdtsc|cdq|imul e..$|mul|i?div|shrd|shld',ins[va]): continue
        if norm(ins[va])!=norm(txt) and not txt.startswith('runs on'):
            C['comment differs']+=1; ex.append(('comment',f,l)); continue
        q=re.search(r'\bCall(?:At|Reg|S)?\(c, .*, 0x([0-9A-F]{8}|[0-9A-F]+)u?\);$',code)
        nxt=V[idx[va]+1] if idx[va]+1<len(V) else 0
        if txt.startswith('call') and 'CallAt(' in code:
            calls+=1
            if not q or int(q[1],16)!=push.get(va): C['return address']+=1; ex.append(('ret',f,l))
        own=nums(txt); have=set(own); 
        for k in range(1,16): 
            if idx[va]-k>=0: have|=nums(ins[V[idx[va]-k]])
        have|={nxt,va,push.get(va,0),0,1,2,4,8,16,24,0xFF,0xFFFF,0xFF00,0xFFFF0000,0xFFFFFF00,0xFFFFFFFF,0x80000000,0x7FFFFFFF}
        have|={(-x)&0xffffffff for x in have}
        cc=re.sub(r'loc_\w+|"[^"]*"|c\.(xmm|mm|st)\[\d\]|\.[fuiq]\[\d\]|ST\(c, \d\)|LoadSS\(c, \d|int\d+_t|uint\d+_t','',code)
        bad=nums(cc)-have
        if bad: C['constant not of the instruction']+=1; ex.append(('const',f,l,[hex(b) for b in bad]))
        # what the instruction holds and the code lacks (jumps and calls aside: their targets are labels)
        if not re.match(r'j|call|ret|rep|lea e\w\w, \[e\w\w\]|nop|pshuf|shuf',txt):
            miss={x for x in own if x not in nums(code) and (-x)&0xffffffff not in nums(code)}-{0,1}
            if miss: C['constant missing']+=1; ex.append(('miss',f,l,[hex(b) for b in miss]))
print(n,'lines,',calls,'calls',dict(C))
seen=collections.Counter()
for e in ex:
    seen[e[0]]+=1
    if seen[e[0]]<=int(sys.argv[2] if len(sys.argv)>2 else 8): print(e[0],e[1].split('/decomp/')[-1],e[2].strip()[:190],*e[3:])
