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
| G_AllocWorldEntity (the level's world entity from the default pool) | 0x002DDEA0 | g_utils.cpp | instruction by instruction (G_Spawn's allocation); checked in play, 1 call, identical |
| G_AllocPlayerEntity (the level's player entity from the default pool, when there is none) | 0x002DDF10 | g_utils.cpp | instruction by instruction (G_Spawn's allocation); checked in play, 1 call, identical |
| G_EntityRemoveNotifyCallback (clears a key and value from an entity's chain of notify callbacks) | 0x002B6E50 | g_utils.cpp | instruction by instruction; checked in play (10 calls), on 5,000 made-up chains, 3,000 more comparing ecx/edx, 200 through the full checker, all identical |
| G_EntityAddNotifyCallback (adds a key and value to an entity's chain of notify callbacks, a new block when full) | 0x002B6EA0 | g_utils.cpp | instruction by instruction; checked in play (10 calls), on 5,000 made-up chains, 3,000 more comparing ecx/edx, 200 through the full checker with new blocks, all identical (a planted change was caught) |
| G_EntityCallNotifyCallback (the script's notify call for an entity and a callback record) | 0x002F5D60 | g_utils.cpp | instruction by instruction; checked in play, 10 calls, all identical |
| G_FloatOnWater (an entity put on the water's surface) | 0x0024E690 | g_utils.cpp | instruction by instruction; not reached in play; 3,000 made-up entities around the player (eax, xmm0), 500 more comparing xmm0-xmm2 and the x87 stack, 200 through the full checker, all identical |
| G_EntityList_Init (an entity list cleared, every slot free) | 0x00028040 | g_utils.cpp | instruction by instruction; checked in play (1 call) and on 50 made-up lists, all identical |
