# Decomp batch, agent 1

| Function | Address | File | Checked |
|---|---|---|---|
| Stream_BoundsContainPoint (a point inside a zone's bounding box) | 0x00024CB0 | stream.cpp | instruction by instruction; 20,000 made-up boxes and points (edges, -0, NaN) plus 200 through the full checker, all identical incl. eax/ecx/edx/xmm0; reached in play only inside its callers |
| Stream_NearestPoint (the nearest of a volume's points) | 0x00024D30 | stream.cpp | 20,000 made-up volumes (ties, NaN, none), all identical incl. registers |
| Stream_PickVolumePoint (the nearest point of the volume holding a position) | 0x00024DA0 | stream.cpp | checked in play (300 calls) and 20,000 made-up volume lists incl. its argument slot, all identical |
| Stream_PointInAnyBox (a point inside any of a list of boxes) | 0x00024DF0 | stream.cpp | checked in play (300 calls) and 20,000 made-up lists, all identical |
| Stream_SetLoadProgress (the load progress in KB and its fraction) | 0x00024E40 | stream.cpp | checked in play (10 calls) and 20,000 made-up records (empty, NaN and negative spans, negative counts), all identical incl. eax (lahf) |
| Map_EmptyKey (the shared zero block key maps compare free slots with) | 0x00055A60 | stream.cpp | checked in play (300 calls) and 5,000 made-up cases, all identical |
| UintMap_Find (a key's value in a map kept as a binary tree in an array) | 0x000231F0 | stream.cpp | checked in play (300 calls) and 20,000 made-up maps (empty entries, misses), all identical; a planted change caught |
| ZoneTextureMap_Lookup (a texture's record by name hash) | 0x00024ED0 | stream.cpp | checked in play (200 calls) and 20,000 made-up managers and names, all identical |
| ZoneMeshFileMap_Lookup (a mesh file's record by name hash) | 0x00024FC0 | stream.cpp | checked in play (10 calls) and 20,000 made-up cases, all identical |
| MemContext_Pop (a memory context's top popped down to its mark) | 0x0028C690 | stream.cpp | checked in play (300 calls) and 20,000 made-up stacks, all identical |
| Zone_Release_r (a zone's and its children's reference counts lowered) | 0x0028C780 | stream.cpp | checked in play and 10,000 made-up zone trees, all identical incl. registers |
| Zone_AddRef_r (a zone's and its children's reference counts raised) | 0x0028C7D0 | stream.cpp | checked in play (10 calls) and 10,000 made-up zone trees, all identical |
| Zone_FindUnloadedChild (a zone's first child not loaded in the pak) | 0x0028C820 | stream.cpp | checked in play (300 calls) and 20,000 made-up cases, all identical |
| Zone_UpdatePriority (a zone's load priority, kept per frame) | 0x0028C870 | stream.cpp | checked in play (300 calls) and 20,000 made-up zones (largest float, -1, NaN, every state), all identical incl. eax (lahf) and xmm0 |
| Stream_SeekNextItem (a request moved to its next item's offset) | 0x0028C240 | stream.cpp | checked in play (10 calls) and 20,000 made-up requests, all identical; a planted change caught |
| StreamMem_CountUsed (the stream memory's slots in use) | 0x0028D480 | stream.cpp | checked in play (10 calls) and 20,000 made-up bit sets, all identical |
| Stream_ReadInt (an int read from a stream, byte-swapped when set) | 0x000557C0 | stream.cpp | checked in play (300 calls) and 20,000 made-up memory streams (short reads, swap on and off), all identical |
| Stream_ReadUInt (the same for an unsigned int) | 0x00055800 | stream.cpp | checked in play (100 calls) and 20,000 made-up streams, all identical |
