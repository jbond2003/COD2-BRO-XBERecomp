# Decomp batch, agent 5

| Function | Address | File | Checked |
|---|---|---|---|
| DObj_UpdateSkeletons (every model of an object re-posed: from its anim tree into its clip state and bones, or its base pose; then the owner's root motion into its tag link, its record or its axis and origin) | 0x2DF880 | src/decomp/dobj_skel.cpp | register-exact in the game's frame; tester fork test 6000 cases (live, modified and made-up DObjs, 42 of 43 branches both ways, the 43rd unreachable), bad 0; checked in play, 300 calls, all identical; planted changes (0x2DFABF jb to jbe, rsqrtss one ulp) caught; reviewer line-by-line |
