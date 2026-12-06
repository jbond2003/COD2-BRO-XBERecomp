# Decomp batch, agent 1

| Function | Address | File | Checked |
|---|---|---|---|
| Pak_FindZoneToUnload (of the pak's zone records, the memory context of highest priority that has at most one reference, or none) | 0x0028E3E0 | stream.cpp | instruction by instruction; checked in play, 300 calls, and 5,000 made-up record lists, all identical including eax and ecx |
| Stream_AddSkelToZone (a skeleton put in the current zone's skeleton map; the old entry returned) | 0x0028E690 | stream.cpp | instruction by instruction; checked in play, 10 calls, and 5,000 made-up zones and maps, all identical including eax, ecx and edx |
| Stream_AddClipToZone (the same for a clip) | 0x0028E740 | stream.cpp | instruction by instruction; checked in play, 10 calls, and 5,000 made-up zones and maps, all identical including eax, ecx and edx |
| Stream_AddAnimToZone (the same for an anim) | 0x0028E790 | stream.cpp | instruction by instruction; checked in play, 10 calls, all identical (the same code as the clip's, with the anim map's offsets) |
| Stream_AddMeshFileToZone (a mesh file put in the current zone's map by its name's hash; the key kept in the argument slot) | 0x0028E7E0 | stream.cpp | instruction by instruction; checked in play, 10 calls, and 5,000 made-up zones and maps, all identical including eax, ecx and edx |
| Stream_AddMeshToZone (the same for a mesh, by its pointer) | 0x0028E880 | stream.cpp | instruction by instruction; checked in play, 10 calls, and 5,000 made-up zones and maps, all identical including eax, ecx and edx |
| Stream_AddTextureToZone (the same for a texture; 0 when its key is missing) | 0x0028E930 | stream.cpp | instruction by instruction; checked in play, 10 calls, and 5,000 made-up zones and maps (misses and -1 indexes included), all identical including eax, ecx and edx |
| ZoneTextureManager_Add (a texture returned as it is, passed to the next manager when there is no current zone, or added to the current zone) | 0x00025B50 | stream.cpp | instruction by instruction; checked in play, 10 calls, and 5,000 made-up managers (all three paths), all identical including eax, ecx and edx |
| ZoneMeshFileManager_Add (the same for mesh files) | 0x00025BF0 | stream.cpp | instruction by instruction; checked in play, 10 calls, all identical (the texture manager's code with the mesh file add) |
| ZoneMeshManager_Add (the same for meshes) | 0x00025C90 | stream.cpp | instruction by instruction; checked in play, 10 calls, all identical (the texture manager's code with the mesh add) |
| ZoneClipManager_Add (the same for clips, the asset passed in esi) | 0x00025D30 | stream.cpp | instruction by instruction; checked in play, 10 calls, all identical |
| ZoneAnimManager_Add (the same for anims) | 0x00025E70 | stream.cpp | instruction by instruction; checked in play, 10 calls, all identical |
| ZoneSkelManager_Add (the same for skeletons) | 0x00025F10 | stream.cpp | instruction by instruction; checked in play, 10 calls, all identical |
