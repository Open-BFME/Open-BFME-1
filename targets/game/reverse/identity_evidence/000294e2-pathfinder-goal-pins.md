# 0x003E9720: the five-argument goal update of the pathfinder

`updateGoal` was pinned here on `Pathfinder` in two spellings, one with an int
layer and one with `PathfindLayerEnum`. The thunk table contradicts the name:

    python3 tools/ilt_oracle.py check '?updateGoal@Pathfinder@@QAEXPAVObject@@PBUCoord3D@@HPBDH@Z' 0x003E9720
    CONTRADICTED  p_false=1.96e-04  (outside every window of the target's slots 33017:20486-20488)

The enum spelling gets the same verdict. Zero Hour's `updateGoal` takes three
arguments; this body takes five, the last two being the source file and line of
the caller, and ends in `ret 0x14`. Nothing gives its real name, so the method
takes its address: `updateGoal003E9720`.

Every matched caller reaches the body through the thunk 0x000294E2, so both
spellings are pinned there now. The two spellings differ only in the declared
type of the layer argument, which is one dword on the stack either way.

pin-identity-override: ?updateGoal003E9720@Pathfinder@@QAEXPAVObject@@PBUCoord3D@@HPBDH@Z 0x000294E2 caller=0x00156C60 the matched caller's relocation names it at its call to the thunk
pin-identity-override: ?updateGoal003E9720@Pathfinder@@QAEXPAVObject@@PBUCoord3D@@W4PathfindLayerEnum@@PBDH@Z 0x000294E2 caller=0x0024AE60 the matched caller's relocation names it at its call to the thunk
