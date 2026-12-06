# Decomp batch, agent 1

| Function | Address | File | Checked |
|---|---|---|---|
| BlockTail80_Clear (the words +0x80 to +0xfc of a block cleared) | 0x000261D0 | qcommon_core.cpp | instruction by instruction; checked in play, 300 calls, and 2,000 made-up cases, all identical |
| std_UninitializedFillN4_2 (count words set to one value, with its SEH frame and argument slots as the game leaves them) | 0x0001B810 | qcommon_core.cpp | instruction by instruction; checked in play (1 call) and 20,000 made-up cases, all identical |
| std_UninitializedCopy4_2 (words copied to uninitialized storage, with its SEH frame) | 0x0001B880 | qcommon_core.cpp | instruction by instruction; checked in play (1 call) and 20,000 made-up cases, all identical |
| std_vector_Erase4_2 (a range of words erased from a vector, the rest moved down) | 0x00015790 | qcommon_core.cpp | instruction by instruction; 20,000 made-up cases, all identical |
| HandleTable256_Free (a handle given back to its 256-slot table when its serial matches) | 0x00014850 | qcommon_core.cpp | instruction by instruction; checked in play, 100 calls, and 20,000 made-up cases, all identical |
| NameMap_NodeCtor (a name map node built: links, value and 32-byte fixed name) | 0x000158E0 | qcommon_core.cpp | instruction by instruction; checked in play, 10 calls, and 20,000 made-up cases, all identical |
| Mat44_GetAxis (a 4x4 matrix's three axes copied out) | 0x0029C8C0 | qcommon_fs.cpp | instruction by instruction; 20,000 made-up cases, all identical |
| Com_InitNodeRing (the 512-node ring linked in order, its name set) | 0x002A8410 | qcommon_fs.cpp | instruction by instruction; checked in play (1 call) and 300 made-up cases, all identical |
| Com_ResetNodeRing (the node ring's name released and the ring set up again) | 0x0029C570 | qcommon_fs.cpp | instruction by instruction; checked in play (1 call) and 300 made-up cases, all identical |
| Swap_Init (the little-endian byte order helpers chosen) | 0x002B0140 | qcommon.cpp | instruction by instruction; checked in play (1 call) and 200 made-up cases, all identical |
| PhysBody_RotateVector (a vector turned by a body's rotation, or copied when the body is flagged unrotated) | 0x0002AC30 | qcommon_core.cpp | instruction by instruction; 20,000 made-up cases, all identical |
| AngleWrapNear (an angle brought within a half turn of another, stepped toward it and rounded to 16 bits) | 0x0024C0E0 | qcommon_fs.cpp | instruction by instruction; checked in play, 300 calls, and 20,000 made-up cases, all identical |
| AngleWrapNear2 (the same with a fixed step size) | 0x0024C1D0 | qcommon_fs.cpp | instruction by instruction; checked in play, 300 calls, and 20,000 made-up cases, all identical |
| RandomPointInUnitCircle (a random angle and radius into a point) | 0x002A32E0 | qcommon_fs.cpp | instruction by instruction; 5,000 made-up cases (the random seed compared too), all identical |
| PlaneFromPoints (the plane through three points, false when they are in a line) | 0x00299D50 | qcommon_fs.cpp | instruction by instruction; 20,000 made-up cases (collinear ones included), all identical |
| SegmentMissesBounds (whether a segment misses a box, by clipping its entry and exit fractions) | 0x002C0F60 | sv.cpp | instruction by instruction; checked in play, 300 calls, and 40,000 made-up cases, all identical |
| Com_StringContains (where one string first appears in another, with or without case) | 0x00293D20 | qcommon_fs.cpp | instruction by instruction; 20,000 made-up cases, all identical |
| Loc_StripLineComment (a localization line cut at its first comment mark outside quotes, trailing spaces cleared) | 0x002A8960 | qcommon_fs.cpp | instruction by instruction; 20,000 made-up cases, all identical |
| MSG_ReadStringLine (a message's next string copied into the static line buffer) | 0x002AA480 | qcommon_fs.cpp | instruction by instruction; 20,000 made-up cases, all identical |
| Com_ParseCommaToken (the next comma-separated token, quotes handled) | 0x002A9A60 | qcommon.cpp | instruction by instruction; 20,000 made-up cases, all identical |
| Info_ValueForKey (a key's value in an info string, into one of two static buffers) | 0x002B8F50 | qcommon.cpp | instruction by instruction; checked in play, 10 calls, and 20,000 made-up cases, all identical (the too-long error path is a plain call to Com_Error) |
| NET_GetLoopPacket (a socket's loopback message read into a message, its sender set to loopback) | 0x002AA1C0 | qcommon.cpp | instruction by instruction; checked in play, 300 calls, and 20,000 made-up cases, all identical |
| std_map_string_LowerBound (a string-keyed map's first node not less than a key) | 0x00020DB0 | qcommon_core.cpp | instruction by instruction; 20,000 made-up cases (balanced trees of short and long keys), all identical |
| std_map_string_LowerBound_2 (the same for nodes with the nil flag at +0x2d) | 0x00021200 | qcommon_core.cpp | instruction by instruction; 20,000 made-up cases, all identical |
| std_tree_LowerBound29 (the same for nodes with the nil flag at +0x29) | 0x00022300 | qcommon_core.cpp | instruction by instruction; 20,000 made-up cases, all identical |
| std_tree_UpperBound29 (a string-keyed tree's first node greater than a key) | 0x000223B0 | qcommon_core.cpp | instruction by instruction; 20,000 made-up cases (balanced trees of short and long keys), all identical |
| Stream_FindZoneRawFile (a zone's raw file found by its name's hash: its data and size) | 0x0028EA20 | stream.cpp | instruction by instruction; checked in play (1 call) and 20,000 made-up cases, all identical |
| Stream_FindMeshFile (a mesh file found by name in the zones to search) | 0x00290400 | stream.cpp | instruction by instruction; checked in play, 10 calls, and 20,000 made-up cases (both ways of listing the zones), all identical |
| Stream_FindMapA8 (the same for the zones' +0xa8 map) | 0x00290350 | stream.cpp | instruction by instruction; 20,000 made-up cases (both ways of listing the zones), all identical |
| ZoneStringMap_Lookup (a name looked up in the search zones' string maps: the entry and the zone it was found in) | 0x0002BF80 | stream.cpp | instruction by instruction; checked in play, 300 calls, and 20,000 made-up cases (both ways of listing the zones), all identical |
| MatrixMultiply43 (two 4x3 matrices multiplied, translation included) | 0x002954A0 | qcommon_fs.cpp | instruction by instruction; checked in play, 300 calls, and 20,000 made-up cases (out the same as either input too), all identical |
| MatrixMultiply43To44 (a 4x4's axes and translation times a 4x3 into a 4x4) | 0x00295060 | qcommon_fs.cpp | instruction by instruction; checked in play, 300 calls, and 20,000 made-up cases (out the same as either input too), all identical |
