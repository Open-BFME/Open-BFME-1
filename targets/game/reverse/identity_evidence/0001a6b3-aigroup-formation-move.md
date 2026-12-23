# ILT 0x0001A6B3: AIGroup formation move, not sendSpecial

The body at 0x00157BE0 moves every member of the group to a position while it
keeps the member's formation offset. It takes five stack words (ret 0x14).
The pin `?sendSpecial@AIGroup@@QAEXPBUCoord3D@@HHHH@Z` was a guess from the
caller tryGroupSpecial (0x001599A0). tools/ilt_oracle.py contradicts it
(p_false 1.30e-04, outside every window of the target's slots), and it also
contradicts the BFME 2 donor's moveFormationToPos, so the method is spelled by
its address.

pin-identity-override: ?rva00157BE0@AIGroup@@QAEXPBUCoord3D@@HHHH@Z 0x0001A6B3 caller=0x001599A0 tryGroupSpecial calls this ILT with five words; replaces the oracle-contradicted sendSpecial pin
