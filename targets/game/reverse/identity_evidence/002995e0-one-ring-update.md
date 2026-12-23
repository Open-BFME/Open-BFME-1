# 0x002995E0: the draft's names against the landed OneRingPenaltyUpdate::update

`tools/ilt_oracle.py check '?update@OneRingPenaltyUpdate@@UAE?AW4UpdateSleepTime@@XZ'
0x002995E0` answers CONFIRMED (p_false 8.48e-04, exact). The body itself moves
from the draft's `?update@Rva002995E0@@QAEIXZ` to that name.

`name_regression.py` pairs two other names of the draft
`targets/game/reverse/attempts/0x002995e0.cpp` wrongly:

- `update -> rva00299080`: the draft's `update` is this body and is still called
  `update`. `rva00299080` is a callee, the matched row
  `?rva00299080@OneRingPenaltyUpdate@@QAEXXZ` (0x00299080), which the draft
  reached as `j0001085c` through the ILT thunk 0x0001085C.
- `j0001085c -> bfmeGo987C`: both are callees. The draft's `j000055a6` (ILT
  0x000055A6) is the matched row `?bfmeGo987C@BfmeC987@@QAEXXZ` (0x002991D0), and
  neither spelling is a descriptive name.
