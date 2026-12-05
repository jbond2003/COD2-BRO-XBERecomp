# Decomp batch, agent 1

| Function | Address | File | Checked |
|---|---|---|---|
| G_ClientInVehicle (1 when the player rides a closed vehicle) | 0x0024BAD0 | g_utils.cpp | instruction by instruction; checked in play (1 call) and on 5,000 made-up riders (eax), 3,000 more comparing ecx/edx, 200 through the full checker, all identical |
| G_ClientInOpenVehicle (1 when the player rides a vehicle with an open seat) | 0x0024BA60 | g_utils.cpp | instruction by instruction; checked in play (1 call) and on 5,000 made-up riders (eax), 3,000 more comparing ecx/edx, 200 through the full checker, all identical |
| G_VehicleCountRider (a vehicle's rider count up or down unless the rider is the player) | 0x0024BCE0 | g_utils.cpp | instruction by instruction; not reached in play; 5,000 made-up cases (eax) and 200 through the full checker, all identical |
| G_GetTouchTypeFlag (the contents flag an entity touches as) | 0x00248EE0 | g_utils.cpp | instruction by instruction; checked in play, 300 calls, and on 5,000 made-up cases, all identical |
| Vehicle_GetTankEntityNum (the entity number of the tank in a vehicle slot, or 0) | 0x0024DAD0 | g_utils.cpp | instruction by instruction; not reached in play; 5,000 made-up slots and 200 through the full checker, all identical (a planted change was caught) |
| G_DObjGetTagMatrixPtr (the address of an entity's bone matrix for a tag) | 0x002E3720 | g_utils.cpp | instruction by instruction; checked in play, 10 calls, all identical |
| G_EntityArray_FindByStringField (the first entity in a range whose script string field equals a name) | 0x0024D630 | g_utils.cpp | instruction by instruction, the game's own stack and argument slots; checked in play (50 calls nested in the made-up cases below), all identical |
| G_FindEntityByStringField (the entity of a list whose script string field equals a name, or 0) | 0x0024D6B0 | g_utils.cpp | instruction by instruction, the game's own stack and argument slots; not reached in play; 2,000 made-up cases on the real entity list and its names, 200 through the full checker, all identical |
