# 0x007612D0 is the PristineBoneInfo map's _M_erase

The row was named as `_Rb_tree<unsigned short, pair<const unsigned short,
unsigned char>, ...>::_M_erase`, from a hand-written stand-in template. That
instantiation's own body is 0x00665120, which ConnectionManager calls.

BFME 1 retail facts:

- 0x007612D0 frees 0x48-byte nodes, so the value is 0x38 bytes. A
  `pair<const unsigned short, unsigned char>` node is 0x14 bytes, the size
  0x00665120 frees.
- Thunk 0x00042FDC -> 0x007612D0 is called by the matched destructor of
  `_Rb_tree<NameKeyType, pair<const NameKeyType, PristineBoneInfo>, ...>` at
  0x00768330.
- W3DModelDrawPristineBoneInfoMapDestructor.cpp, compiled from the W3DModelDraw
  headers, emits that tree's `_M_erase`; its 53 bytes equal retail.
- `python3 tools/ilt_oracle.py check` CONFIRMS the PristineBoneInfo name
  (p_false 1.76e-03) and CONTRADICTS the old one at the same body.

The same wrong type sat on three neighbours. The unit now assigns one map to
another, which emits them all, each byte-equal to retail and CONFIRMED:

- 0x0076AB10 (171 bytes) `_M_copy`, p_false 5.22e-04. Matches with
  `_STLP_NO_EXCEPTIONS`; without it the copy carries a try block and is 191 bytes.
- 0x0076ABF0 (178 bytes) `_Rb_tree::operator=`, p_false 4.57e-04. It calls thunks
  0x00442FDC (`_M_erase`) and 0x0042F095 (`_M_copy`).
- 0x0076D0E0 (19 bytes) `map::operator=`, p_false 1.96e-04. It calls thunk
  0x0042C719, which reaches 0x0076ABF0.

The thunk row 0x00042FDC was `forward@Rva00042FDCThunk` with the wrong node type
in its signature. It is a linker thunk without an identity of its own, so it is
now claimed by address as `?j_00042fdc@@YAXXZ`.
