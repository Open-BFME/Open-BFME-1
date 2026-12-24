# 0x00729180 callee: `getFlatTexture` to `rva0074C4F0`

`W3DTerrainBackground::updateTexture` (0x00729180) calls ILT thunk 0x00045F66,
which jumps to 0x0074C4F0. The old bank of 0x00729180 called it
`WorldHeightMap::getFlatTexture`, an invented declaration with no pin.

- `functions.csv` and `symbols.csv` name 0x0074C4F0
  `?rva0074C4F0@WorldHeightMap@@QAE?AVShroudTexture@@HHHHH@Z`, matched in
  `WorldHeightMapRva0074C4F0.cpp` and called by `doTesselatedUpdate` (0x0072C7F0).
- `tools/ilt_oracle.py check` on
  `?getFlatTexture@WorldHeightMap@@QAE?AVShroudTexture@@HHHHH@Z` at 0x0074C4F0
  answers CONTRADICTED (p_false=2.61e-03).

The body is the counterpart of Zero Hour's `getFlatTexture`, but its original BFME
signature is not recovered, so the call uses the ledger's name.
