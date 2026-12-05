# Decomp batch, agent 3

| Function | Address | File | Checked |
|---|---|---|---|
| AnimWeights_Construct (zeroed weights for a tree) | 0x1CD80 | anim_script.cpp | play check, bad 0 |
| AnimWeights_SetAll (every weight to a value) | 0x1CDC0 | anim_script.cpp | fork test, bad 0 |
| AnimWeights_DeletingDtor (free the weights) | 0x1CE00 | anim_script.cpp | fork test, bad 0 |
| AnimScript_ClearFirst (clear the first dword) | 0x1D0E0 | anim_script.cpp | fork test, bad 0 |
| AnimScript_FixupOffset (a stored offset made a pointer) | 0x1DB70 | anim_script.cpp | fork test, bad 0 |
| AnimScriptRef_Construct (an empty script reference) | 0x1DC00 | anim_script.cpp | play check, bad 0 |
| AnimScriptNode_DeletingDtor (vtable 0x832634) | 0x1D880 | anim_script.cpp | fork test, bad 0 |
| AnimScriptNode_DeletingDtor (vtable 0x83261c) | 0x1EBD0 | anim_script.cpp | fork test, bad 0 |
| AnimScriptCmd_DeletingDtor (remove its command) | 0x1D8F0 | anim_script.cpp | fork test, bad 0 |
| AnimScriptManager_DeletingDtor (empty its list) | 0x1D8B0 | anim_script.cpp | fork test, bad 0 |
| NAL_AsGenericClip (the clip if generic) | 0x229D0 | anim_script.cpp | fork test, bad 0 |
| AnimWeightRef_GetA (a reference's weight slot) | 0x23150 | anim_script.cpp | fork test, bad 0 |
| AnimWeightRef_GetB (a reference's weight slot) | 0x23180 | anim_script.cpp | fork test, bad 0 |
| AnimScript_HashName (case-folded name hash) | 0x1D830 | anim_script.cpp | play check, bad 0 |
| AnimScript_FindEntry (table entry by key) | 0x1CFC0 | anim_script.cpp | play check, bad 0 |
| AnimScript_AppendIndices (consecutive indices to a list) | 0x1D230 | anim_script.cpp | play check, bad 0 |
| AnimScriptState_Clear (counts and 0x400 references) | 0x1D1B0 | anim_script.cpp | play check, bad 0 |
| AnimScriptNames_Clear (two short strings emptied) | 0x1DAF0 | anim_script.cpp | fork test, bad 0 |
| AnimScriptObject_Construct (strings, lists, init) | 0x1D930 | anim_script.cpp | play check, bad 0 |
| AnimScript_Destroy (handler, entity flags, references, free) | 0x1EB40 | anim_script.cpp | fork test, bad 0 |
| NAL_Clip_FindPosOriChannel (a clip channel by names and type) | 0x22EB0 | anim_script.cpp | play check + fork test, bad 0 |
| NAL_Clip_FindFloat3Channel (a clip channel by names and type) | 0x23000 | anim_script.cpp | play check + fork test, bad 0 |
| AnimTree_Rightmost (right-most tree node) | 0x22840 | anim_script.cpp | fork test, bad 0 |
| AnimTree_Leftmost (left-most tree node) | 0x22860 | anim_script.cpp | fork test, bad 0 |
| AnimMapNode_Construct (map node with a copied value) | 0x22880 | anim_script.cpp | fork test, bad 0 |
| AnimNameNode_Construct (string-keyed map node) | 0x228B0 | anim_script.cpp | fork test, bad 0 |
| AnimFill32 (fill dwords from a value) | 0x23290 | anim_script.cpp | fork test, bad 0 |
| AnimStrings_FillFrom (assign strings from one) | 0x232D0 | anim_script.cpp | fork test, bad 0 |
| AnimStrings_CopyBackward (copy strings backward) | 0x232F0 | anim_script.cpp | fork test, bad 0 |
| AnimObject_Release (back to its pool or freed) | 0x231B0 | anim_script.cpp | play check, bad 0 |
| AnimTreeIter_Next (tree iterator to the next node) | 0x22970 | anim_script.cpp | fork test, bad 0 |
| AnimMapValue_Copy (three strings and a word) | 0x22900 | anim_script.cpp | fork test, bad 0 |
| AnimLoader_SkipOffsets (follow stored offsets by bits, 4 args) | 0x22A00 | anim_script.cpp | play check, bad 0 |
| AnimLoader_SkipOffsets (the same, 7 args) | 0x22A60 | anim_script.cpp | fork test, bad 0 |
