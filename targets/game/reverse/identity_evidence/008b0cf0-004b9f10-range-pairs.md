# Attempt files paired with the wrong source over a range of commits

`tools/name_regression.py` pairs a deleted attempt file with the added source that looks most
like it. Commit by commit the two files below are paired correctly and pass. Over the whole
range the pairs change, and neither of them is a rename.

- 0x008B0CF0: the attempt described the same record as its twin at 0x008B0B00 with its own
  field names (`field04`, `padding00`, `m_block`). Both bodies landed in
  `game/Libraries/Source/EA/Apt/Rva008B0B00CopyRecord.cpp`, which had one declaration of that
  record already, taken from the attempt for the twin (`m_f4`, `m_pad00`, `m_str`). All these
  names are offsets or filler words; no recovered name was given up.
- 0x004B9F10: the `GadgetListBoxSystem` attempt landed in `GadgetListBox.cpp`, where
  `DisplayString` keeps its name. The pair with `W3DFlatTerrainShaderPixelShaderSet.cpp`
  (0x007C7FD0) is a coincidence of similar tokens; `Rva007DCF00Matrix` there is the
  argument type of the function at 0x007DCF00 and has nothing to do with display strings.
