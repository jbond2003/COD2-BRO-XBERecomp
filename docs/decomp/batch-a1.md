# Decomp batch, agent 1

| Function | Address | File | Checked |
|---|---|---|---|
| nglTextureManager_ForEachPass (each texture of the texture manager visited through the visitor's methods, pass by pass while it asks for more) | 0x000253F0 | renderer/ngl.cpp | instruction by instruction (drafted by draft.py, reviewed); made-up cases (a1_r13, a manager and iterator with stand-in vtables built by hand) 40, all identical, 15/16 branch directions; branch search (autotest.py) 6/16 directions, 42 cases, all identical; not reached in play |
| nglMeshManager_ForEachPass (each mesh of the mesh manager visited through the visitor's methods, pass by pass while it asks for more) | 0x00025570 | renderer/ngl.cpp | instruction by instruction (drafted by draft.py, reviewed); made-up cases (a1_r13, a manager and iterator with stand-in vtables built by hand) 40, all identical, 15/16 branch directions; branch search (autotest.py) 6/16 directions, 42 cases, all identical; not reached in play |
