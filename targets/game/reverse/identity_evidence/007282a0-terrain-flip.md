# 0x007282A0: the setFlipRecursive overload with a tolerance

The bank draft `targets/game/reverse/attempts/0x007282a0.cpp` called the body
`?setFlipRecursive@W3DTerrainBackground@@IAEXHHHH@Z`. The landed row is
`?rva007282A0@W3DTerrainBackground@@IAEXHHHM@Z`.

- What it is: Zero Hour's `W3DTerrainBackground::setFlipRecursive` has the same
  frame: the clamped walk over the square, the four corner marks and the four
  recursive calls with half the width. BFME adds a height tolerance, the cliff
  test and the two-triangle height prediction.
- The name: `python3 tools/ilt_oracle.py check
  '?setFlipRecursive@W3DTerrainBackground@@IAEXHHHM@Z' 0x007282A0` answers
  CONTRADICTED (p_false 1.30e-03). The thunk 0x0002E735 is outside every window
  that name hashes to, whichever access or fourth parameter type is spelled. The
  thunk order cannot say whether the class or the member is wrong, so the member
  keeps its address and the class keeps the name its neighbours already use.
- The fourth parameter: the body compares it as a float (`fcomp [esp+0x54]`) and
  passes it on unchanged, so it is `Real`, not `Int`.
- The pin that spelled the old name for the thunk was retired before this row. No
  source spells it: `W3DTerrainBackgroundSetFlipExtra.cpp` goes through
  `j_0002e735`. The thunk table contradicts the three-argument name at 0x0001B5F9
  as well; that pin stays until its body 0x00729700 is converted.
