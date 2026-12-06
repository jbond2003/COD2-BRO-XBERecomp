# Decomp batch, agent 2

| Function | Address | File | Checked |
|---|---|---|---|
| Q_PrintStrlen (a string's printed length without color codes; the game's loop also skips the character after a code) | 0x235CC0 | tr_main.cpp | instruction by instruction; 600 made-up strings (codes, terminators after codes), all identical |
| R_CullPointAndRadius (a point and radius against the view's four side planes: out, crossing or in) | 0x235890 | tr_main.cpp | instruction by instruction; no caller in the game (unreferenced); 600 made-up cases incl. culling off and NaN planes, all identical |
| R_CullLocalPointAndRadius (the same for a point in the entity's space, put in the world first) | 0x235910 | tr_main.cpp | instruction by instruction; unreferenced; 600 made-up cases, all identical |
| R_EntityLodDistance (an entity's distance from the view scaled by the LOD scale and bias, over its own scale; x87) | 0x238750 | tr_main.cpp | instruction by instruction; unreferenced; 600 made-up cases incl. scale 0 and NaN, all identical |
| R_LodDistanceForRadius (a model's distance from the view, by rsqrtss and a Newton step, scaled and over the radius) | 0x23EDA0 | tr_main.cpp | instruction by instruction; unreferenced; 600 made-up cases incl. distance 0, all identical; a planted change caught |
| CM_CellForPoint (the world cell holding a point, down the cell tree's planes) | 0x23CC80 | tr_main.cpp | instruction by instruction; checked in play, 300 calls, all identical |
| R_CellForViewOrigin (the cell of the view origin) | 0x23CD30 | tr_main.cpp | instruction by instruction; checked in play, 300 calls, all identical |
| R_SetupFog (the frame's fog handed to the current scene: range, density and color) | 0x2369C0 | tr_main.cpp | instruction by instruction; checked in play, 300 calls, all identical; fog on by 300 made-up cases |
| RE_DrawText (RE_DrawTextExt with its two defaults put in) | 0x23FC30 | tr_main.cpp | instruction by instruction; checked in play, 100 calls, all identical |
| RE_TextHeight (a font's text height at a scale, measured on its sample text) | 0x237770 | tr_main.cpp | instruction by instruction; checked in play, 300 calls, all identical |
| RE_StretchPic (a 2D picture added to the current scene as a quad: rectangle, texture coordinates, color, shader) | 0x2360F0 | tr_main.cpp | instruction by instruction; checked in play, 300 calls, all identical |
| R_DrawPic (a picture's rectangle put in screen space, then drawn whole by RE_StretchPic) | 0x237590 | tr_main.cpp | instruction by instruction; not reached in play; 300 made-up cases, all identical |
| RE_SetColor (the color for the pictures that follow, packed from four floats; white for none) | 0x2361A0 | tr_main.cpp | instruction by instruction; checked in play, 300 calls, all identical |
| R_AddCellModels (a cell's static models each added once a frame) | 0x243FD0 | tr_main.cpp | instruction by instruction; checked in play, 300 calls, all identical |
| R_SetInstanceColor (an instance's color copied to the frame's scratch memory and its slot marked) | 0x23B2E0 | tr_main.cpp | instruction by instruction; not reached in play; 300 made-up cases incl. no scratch memory, all identical |
| R_ApplyCachedLighting (a model's cached ambient color and directional lights handed to NGL) | 0x23C380 | tr_main.cpp | instruction by instruction; checked in play, 300 calls, all identical |
| GLimp_Init (the renderer's default configuration: strings, 640 x 480, 60 Hz) | 0x235AD0 | tr_main.cpp | instruction by instruction; checked in play (its one call), identical; 300 made-up calls, all identical |
| R_AddFogPass (a scene pushed for the fog pass with its draw as a custom node, then popped) | 0x45EF0 | tr_main.cpp | instruction by instruction; checked in play, 300 calls, all identical; 300 made-up cases, all identical |
| R_CullPortal (a portal's winding against planes: culled when wholly behind one) | 0x235E30 | tr_main.cpp | instruction by instruction; checked in play, 300 calls, all identical; 300 made-up cases, all identical; a planted change caught |
| R_DrawFilledRect (a filled rectangle with a shader and a color as a quad of the scene) | 0x23B230 | tr_main.cpp | instruction by instruction; not reached in play; 300 made-up cases, all identical |
| R_SetDefaultLighting (the default directional light and ambient color, kept once) | 0x23CDA0 | tr_main.cpp | instruction by instruction; checked in play, 300 calls, all identical; 300 made-up cases incl. first calls, all identical |
| nglSetAmbientColor (the light state's ambient color, clamped, alpha the constant) | 0x6F8D0 | ngl.cpp | instruction by instruction; checked in play, 300 calls, all identical |
| nglAddDirectionalLight (a directional light from the frame's scratch memory put on a light set) | 0x6F960 | ngl.cpp | instruction by instruction; checked in play, 300 calls, all identical; 300 made-up cases, all identical |
| nglColorToVec4 (a packed color as four floats 0 to 1) | 0x6E780 | ngl.cpp | instruction by instruction; not reached in play; 300 made-up cases, all identical; a planted change caught |
| nglLightSetAddLight (a light node put on the current light set's lists its mask selects) | 0x6F580 | ngl.cpp | instruction by instruction; checked in play, 300 calls, all identical; 300 made-up cases, all identical |
| nglCreateLightSet (a new light set made current, its lists empty) | 0x6F7C0 | ngl.cpp | instruction by instruction; checked in play, 300 calls, all identical; 300 made-up cases incl. no scratch memory, all identical |
| nglLightVectorWorld (a light's vector at a world position: directional or point) | 0x6F850 | ngl.cpp | instruction by instruction; checked in play, 10 calls, all identical; 300 made-up cases, all identical |
| nglAddPointLight (a point light in view put on a light set) | 0x6F9F0 | ngl.cpp | instruction by instruction; checked in play (1 call), identical; 300 made-up cases, all identical |
| nglDepthToZValue (a view depth as the depth buffer's value, clamped and projected) | 0x6E860 | ngl.cpp | instruction by instruction; checked in play, 300 calls, all identical |
| nglGetTextExtentf (formatted text measured at scale 1) | 0x662C0 | ngl.cpp | instruction by instruction; checked in play, 10 calls, all identical |
| nglGetTextSizef (formatted text measured at a scale) | 0x66310 | ngl.cpp | instruction by instruction; checked in play, 300 calls, all identical |
| nglListAddCustomNode (a custom draw node put on the current scene's lists) | 0x62A10 | ngl.cpp | instruction by instruction; checked in play, 300 calls, all identical; 300 made-up cases, all identical |
| nglPushScene (a new scene from the frame's scratch memory linked under the current one and set up) | 0x62FC0 | ngl.cpp | instruction by instruction; checked in play, 300 calls, all identical; 300 made-up cases, all identical |
| nglProjectPointCopy (a point projected and its four words copied out) | 0x62DB0 | ngl.cpp | instruction by instruction; not reached in play; 300 made-up cases, all identical |
| nglGetSceneTargetScale (the current scene's render target's scale) | 0x73E90 | ngl.cpp | instruction by instruction; checked in play, 300 calls, all identical; 300 made-up cases, all identical |
| MovieVid_McAvg16, McAvg8, McPut16, McPut8 (movie motion compensation: a block copied or averaged from the reference frame) | 0xD03C0, 0xD0400, 0xD0430, 0xD0460 | movie_vid.cpp | instruction by instruction; not reached in play; 200 made-up blocks each (strides, rows, overlapping frames), all identical |
| MovieVid_McAvg16X, McAvg8X, McPut16X, McPut8X (the same at a half horizontal position) | 0xD0490, 0xD04D0, 0xD0500, 0xD0540 | movie_vid.cpp | instruction by instruction (0xD0490's body in its split chunk 0xD049E); 200 made-up blocks each, all identical |
| MovieVid_McAvg16Y, McAvg8Y, McPut16Y, McPut8Y (the same at a half vertical position) | 0xD0570, 0xD05B0, 0xD05E0, 0xD0620 | movie_vid.cpp | instruction by instruction (0xD0570's body in its split chunk 0xD0573); 200 made-up blocks each, all identical |
| MovieVid_McAvg16XY, McAvg8XY, McPut16XY, McPut8XY (the same at a half diagonal position, with the rounding fix) | 0xD0650, 0xD0700, 0xD0760, 0xD0800 | movie_vid.cpp | instruction by instruction; 200 made-up blocks each, all identical; a planted change caught |
| nglStateCache_SetAlphaTestEnable, SetAlphaFunc, SetAlphaRef, SetBlendEnable, SetSrcBlend, SetDestBlend, SetBlendOp (a render state the state cache keeps, put in the push buffer when it changes) | 0x47DC0, 0x47DF0, 0x47E20, 0x47E50, 0x48FD0, 0x49000, 0x49030 | ngl.cpp | instruction by instruction, each one's offset and push buffer method diffed; checked in play, 300 calls each, all identical; a planted change caught |
| nglStateCache_SetBlendColor (the same for the blend color, also kept at 0x3f8454) | 0x76050 | ngl.cpp | instruction by instruction; checked in play, 300 calls, all identical |
| nglSetPixelShaderProgramCached (a shader's pixel shader set on the device unless set last) | 0x760A0 | ngl.cpp | instruction by instruction; checked in play, 300 calls, all identical |
| nglSetVertexShaderCached (a shader's vertex shader and declaration set unless both set last) | 0x760C0 | ngl.cpp | instruction by instruction; checked in play, 300 calls, all identical |
