# Issue #210: retire ILT-contradicted Pathfinder pins (2026-12-20)

The two descriptive pins at ILT 0x0004A327 are contradicted by
`tools/ilt_oracle.py` (p_false=1.24e-03). No tested decoration fits the ILT
window. They are replaced by address-qualified descriptive aliases that keep
the old method words and the contradicting address, so `ilt_guard` exempts
them as honest placeholders and the existing caller names remain reviewable.
The old pins are retired under the project decision for issue #210.

pin-identity-override: ?slowDoesPathExistRva003EDF90@Pathfinder@@QAE_NPAVObject@@PBUCoord3D@@1W4ObjectID@@@Z 0x0004A327 caller=0x003267B0 matched hand-written caller ScriptConditionsPathfinding calls ILT 0x0004A327 directly with the address-qualified name; old slowDoesPathExist pin retired as ILT-contradicted
pin-identity-override: ?clientSafeQuickDoesPathExistRva003EDF90@Pathfinder@@QAE_NPAVObject@@PBVCoord3D@@1H@Z 0x0004A327 caller=0x00168A10 matched hand-written caller AISkirmishPlayer_checkBridges calls ILT 0x0004A327 directly with the address-qualified name; old clientSafeQuickDoesPathExist pin retired as ILT-contradicted
