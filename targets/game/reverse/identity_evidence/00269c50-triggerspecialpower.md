# 0x00269C50 is SpecialPowerModule::triggerSpecialPower, not finishSpecialPower

symbols.csv pinned ?finishSpecialPower@SpecialPowerModule@@QAEXI@Z at ILT
0x000251AD, a name made up from its callers before the body had been read.

- `python3 tools/ilt_oracle.py check "?triggerSpecialPower@SpecialPowerModule@@IAEXPBVCoord3D@@@Z" 0x00269C50`
  reports CONFIRMED (exact, p_false 3.91e-04). The old name is CONTRADICTED there.
- Zero Hour's SpecialPowerModule.cpp calls triggerSpecialPower( loc ) at the same
  place in doSpecialPower and doSpecialPowerAtLocation, and its body starts as this
  one does: aboutToDoSpecialPower, createViewObject, startPowerRecharge.
- Retail's doSpecialPowerAtLocation (0x0026A620) calls ILT 0x000251AD, a jump to
  0x00269C50, with the location as its only argument.

The old pin is removed and its four callers use the real name.

pin-identity-override: ?triggerSpecialPower@SpecialPowerModule@@IAEXPBVCoord3D@@@Z 0x000251AD caller=0x0026A620 ilt_oracle CONFIRMED exact for the body 0x00269C50 this ILT jumps to; doSpecialPowerAtLocation passes it the location
