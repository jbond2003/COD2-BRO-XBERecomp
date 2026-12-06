| Address | Name | Instructions | Why it is hard |
|---|---|---|---|
| 0x002EA4F0 | S_UpdateAmbientEmitters | 248 | the ambient emitters' state machine (a five-way jump table), sound starts and random waits per emitter; near the size limit and long to set up off the play path |
| 0x000C3700 | SndSys_Update | 527 | the sound system's frame: every voice's hardware slot, DirectSound calls and the sound clock |
| 0x000C4AF0 | SndVoice_ApplyParams | 427 | a voice's parameters pushed to its DirectSound buffer (host state, many float conversions) |
| 0x000886F0 | NAL_GenericAnim_EvaluatePose | 2230 | the whole generic animation pose evaluation |
| 0x0008E630 | NAL_StreamedAnim_Update | 604 | streamed animation reads against the sound clock |
| 0x0023A590 | DObj_TraceBoneBoxes | 510 | traces against every bone box of a model, much float math |
| 0x002DF880 | DObj_UpdateSkeletons | 528 | every model's skeleton rebuilt |
| 0x002F20A0 | CL_Init | 305 | the client's whole init (cvars, commands, renderer); runs once at boot |
