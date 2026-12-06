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
