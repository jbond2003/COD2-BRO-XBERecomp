# Decomp batch, agent 2

| Function | Address | File | Checked |
|---|---|---|---|
| CM_SphereTriangleContact (a sphere's contact with a triangle: none when the center is beyond the plane or deeper than the radius; else the nearest corner, edge point or the face, on packed SSE, giving the contact point and the push-out normal) | 0x0001D340 | cm.cpp | instruction by instruction; not reached in play (its caller CM_SphereWorldMeshContacts was, 300 checks, none reached a triangle); 240,000 made-up cases compared directly (real triangles around spheres in every region, center on a corner, degenerate and collinear triangles, zero/negative radius, NaN/inf/denormal/huge, random bits, full-mantissa w lanes, outputs aliased over inputs): memory, eax and kept registers identical, all 13 paths taken; the only differences were NaN against NaN payloads (about 170 words) where two NaN inputs meet in one add; a planted add-order change was caught (2,566 cases differ) |
