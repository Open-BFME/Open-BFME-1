# ILT 0x0001A6B3: AIGroup formation move, not sendSpecial

The body at 0x00157BE0 moves every member of the group to a position while it
keeps the member's formation offset. It takes five stack words (ret 0x14).
The pin `?sendSpecial@AIGroup@@QAEXPBUCoord3D@@HHHH@Z` was a guess from the
caller tryGroupSpecial (0x001599A0). tools/ilt_oracle.py contradicts it
(p_false 1.30e-04, outside every window of the target's slots), and it also
contradicts the BFME 2 donor's moveFormationToPos, so the method is spelled by
its address.

pin-identity-override: ?rva00157BE0@AIGroup@@QAEXPBUCoord3D@@HHHH@Z 0x0001A6B3 caller=0x001599A0 tryGroupSpecial calls this ILT with five words; replaces the oracle-contradicted sendSpecial pin

## Draft pairs of the landed source

The landed source `Rva00157BE0AIGroupFormationMove.cpp` replaces the draft
`attempts/0x00157be0.cpp`, so tools/name_regression.py compares the two token by
token. Three of its pairs are not renames:

- `aiBfmeCommand36FollowPath -> rva00157BE0`: the landed source still declares and
  calls `aiBfmeCommand36FollowPath`; `rva00157BE0` is the method of this row.
- `rva000 -> m_bfmeHead` and `rva008 -> m_unmodelled008`: padding members of
  `AIGroup` at +0x00 and +0x08. Both spellings only say that the bytes are not
  modelled.
