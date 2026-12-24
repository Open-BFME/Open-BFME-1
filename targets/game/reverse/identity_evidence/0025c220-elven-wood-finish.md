# 0x0025C220: the Elven Wood power at a location keeps its address-derived name

The bank draft `targets/game/reverse/attempts/0x0025c220.cpp` called the body
`?finish@ElvenWoodSpecialPower@@QAEXPAVSpecialPowerLocation@@@Z`. The landed row is
`?finish@Rva0025CAA0Primary@@QAEXPAVRva0025CAA0Subject@@@Z`.

- What it is: destroys the other players' objects of one kind in the wide circle,
  taints what stands in the wider one, marks the ground, plays the effects and
  creates the object the module data names. The frame is the one of
  `TaintSpecialPower::after` (0x0026B9D0).
- The name: `python3 tools/ilt_oracle.py check
  '?finish@ElvenWoodSpecialPower@@QAEXPAVSpecialPowerLocation@@@Z' 0x0025C220` answers
  CONTRADICTED (p_false 3.91e-04), and the note of that pin already says the method
  name is a placeholder.
- `symbols.csv` pins the thunk 0x0003E757 with a second, address-derived name, taken
  from the matched caller 0x0025CAA0. The body uses that one, so no new identity is
  added.
