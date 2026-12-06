# Large functions met by agent 3 (collision scope), left for a dedicated agent

| Address | Name | Instructions | Why it is hard |
|---|---|---|---|
| 0x0001D340 | CM_SphereTriangleContact | 335 | sphere against triangle contact: packed SSE edge and face cases, float exactness |
| 0x000ADF20 | CM_Mesh_IntersectRay | 371 | ray against a mesh's triangles through its tree, many float branches |
| 0x000AE500 | CM_TriMesh_TraceSegment | 313 | segment trace through a triangle mesh, aligned frames and packed SSE |
| 0x000B0190 | ClosestPointOnTriangle | 320 | Voronoi region cases on packed SSE, every branch to cover bit for bit |
| 0x002C10E0 | AddWindingToConvexHull | 408 | hull merge with heap windings and plane tests; many error paths stop the game (int3) |
| 0x002C6BF0 | CM_QuadTreeTraceLeafs_r | 499 | recursive quad tree trace, packed SSE in an aligned frame |
| 0x002D2B50 | CM_TraceSegmentThroughCandidates | 305 | candidate triangles and brushes per segment, large trace work |
| 0x002D37F0 | CM_TraceRayThroughWorldTrees | 419 | the world trees' ray walk, large work structure in an aligned frame |
| 0x002E04E0 | CM_TraceThroughWorldTrees | 733 | the world trees' box and capsule trace |
| 0x002E1740 | CM_SightTraceThroughWorldTrees | 576 | the capsule sight walk, a 0x1f8-byte aligned frame |
| 0x002E2F50 | G_PushCapsuleOutOfSolids | 461 | capsule pushed out of brushes and meshes, iteration and float exactness |
