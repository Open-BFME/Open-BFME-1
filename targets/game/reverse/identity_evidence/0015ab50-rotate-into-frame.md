# 0x0015A2D0 inside AIGroup::prepFollow (0x0015AB50)

The banked attempt called its own static copy of the rotation helper
`rotateIntoFrame`. The helper's body at 0x0015A2D0 is a matched ledger row
named `?Rva0015A2D0Rotate@@YAXPBUCoord2D@@0PAU1@@Z`
(game/GameEngine/Source/GameLogic/AI/Rva0015A2D0.cpp), and both calls in
0x0015AB50 (+0x587 and +0x66A) go straight to 0x0015A2D0. The new file uses the
recorded name for the function, so the call resolves to the ledger row, and
keeps `rotateIntoFrame` as the name of the inline wrapper around it.
