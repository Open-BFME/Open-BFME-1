# 0x006A20D0: `resolve` was a draft label, not a recorded name

- The parked draft `attempts/0x006a20d0.cpp` called this body
  `Rva006A20D0Owner::resolve`. Neither the owner nor the method had a ledger
  row or a pin.
- `symbols.csv` already pins the body through ILT 0x00008549 as
  `?rva006A20D0@MilesAudioManager@@QAE_NIPAX0@Z`, and the matched callers in
  `MilesAudioManagerIsCurrentlyPlaying.cpp` use that name.
- `tools/ilt_oracle.py check '?resolve@MilesAudioManager@@QAE_NIPAX0@Z'
  0x006A20D0` answers CONTRADICTED (p_false=1.30e-03).

The landed source therefore uses the pinned name.
