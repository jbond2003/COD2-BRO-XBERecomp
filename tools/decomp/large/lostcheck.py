"""lostcheck.py REPO: what a register for register function of src/decomp lost, by its comments against the generated listing,
without running anything: TAIL, the generated function runs on into a piece (the recompiler cut it there) that the file
never names; MISSING, an instruction no comment names (many are folded into the jump or sbb that uses them, or fillers)."""
import re,glob,json,sys,collections
R=sys.argv[1].rstrip('/')+'/'
B={}
for p in glob.glob(R+'generated/game/x86_recomp.*.cpp'):
    for m in re.finditer(r'X86_FUNC\(__imp__sub_(\w{8})\) \{(.*?)\n\}\n',open(p,errors='replace').read(),re.S):
        B[int(m[1],16)]=([(int(a,16),t) for a,t in re.findall(r'// ([0-9A-F]{8}) (.+)',m[2])],{int(x,16) for x in re.findall(r'\bsub_([0-9A-F]{8})\(ctx, base\); return;',m[2])},m[2])
C=collections.Counter(); n=0
for f in sorted(glob.glob(R+'src/decomp/*/*.cpp')):
    s=open(f,errors='replace').read()
    if 'decomp/regs.h' not in s: continue
    seen={int(x,16) for x in re.findall(r'\b(00[0-9A-F]{6})\b',s)}  # any mention
    seen|={int(x,16) for x in re.findall(r'(?:// |; |/ )([0-9A-F]{8}) [a-z]',s)}
    # register for register functions: DECOMP_FUNC(X) whose own first instruction is commented
    cm={int(x,16) for x in re.findall(r'(?:// |; |/ )([0-9A-F]{8}) [a-z]',s)}
    for x in re.findall(r'^DECOMP(?:_HOOKED)?_FUNC\((\w{8})\)',s,re.M):
        a=int(x,16)
        if a not in B or not B[a][0]: continue
        ins,run,_=B[a]
        k=sum(v in cm for v,_ in ins)
        if k<len(ins)*0.4 or k<2 and len(ins)>3: C['not checked (readable)']+=1; continue
        n+=1; todo=[a]; done=set()
        while todo:
            q=todo.pop()
            if q in done or q not in B: continue
            done.add(q); 
            miss=[(v,t) for v,t in B[q][0] if v not in cm and v not in seen and not re.match(r'(cmp|test|u?comis|jmp|nop|fcom|fucom|lahf|fnstsw|bt )',t)]
            miss=[(v,t) for v,t in miss if not re.match(r'(xor|or|and|sub|sbb|add|inc|dec|neg|shr|shl|sar|lea) ',t) or 1]
            for v,t in miss: C['missing']+=1; print('MISSING %s %08X piece %08X: %08X %s'%(f.split('/decomp/')[1],a,q,v,t))
            # falls into another generated function: named in the file as a jump or its instructions are there
            for r in B[q][1]:
                if r in cm: 
                    if r not in done and '%08X'%r not in re.findall(r'^DECOMP(?:_HOOKED)?_FUNC\((\w{8})\)',s,re.M): todo.append(r)
                elif not re.search(r'0x0*%X\b'%r,s): C['tail lost']+=1; print('TAIL %s %08X piece %08X goes on in %08X, not named'%(f.split('/decomp/')[1],a,q,r))
print(n,'functions',dict(C))
