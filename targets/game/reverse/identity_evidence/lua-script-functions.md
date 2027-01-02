# LuaScriptEngine's script functions

The game registers 52 functions for its Lua scripts, in LuaScriptEngine::init (0x002E9220) and in 0x002EC990. 48 of them
are private static members of LuaScriptEngine, with the name that the scripts use:
`?<script name>@LuaScriptEngine@@CAHPAUlua_State@@@Z`.

Established from BFME 1:

- Registration: each `lua_pushcclosure` (0x009904E0) pushes a thunk, and the `lua_setglobal` (0x009907C0) after it pushes
  the script name. The thunk leads to the body.
- Names: retail's thunk table (tools/ilt_oracle.py) confirms this one scheme for 48 of the 52. Of 16320 schemes (prefixes,
  suffixes, classes, access, linkage) the next best fits one function. The chances that a wrong name passes at each
  address multiply to 1e-162. Of 20000 random class names none fits even two of the first three.
- Home: GetRandomNumber (0x002E2B70) passes F:\bfme\Code\gameengine\Source\GameLogic\ScriptEngine\LuaScriptEngine.cpp
  to the random number function, and GetClientRandomNumberReal does too. The other bodies are still in their own sources.

Not established: four that the table contradicts under this scheme. They keep their names: EvaluateCondition (0x002E4760),
ExecuteAction (0x002E49E0), _ALERT (0x002E33B0) and CurDrawableSetTransitionAnimState (0x002E3950).

| RVA | Member | Retired name |
|---|---|---|
| 0x002E2A40 | GetFrame | `?bfmeAction2A4@@YAHPAX@Z` |
| 0x002E2A80 | GetClientRandomNumberReal | `?GetClientRandomNumberReal@@YAHPAUlua_State@@@Z` |
| 0x002E2B10 | CurDrawablePrevAnimFraction | `?bfmeAction2B1@@YAHPAX@Z` |
| 0x002E2B50 | CurDrawableAllowToContinue | `?Rva002E2B50Update@@YAHXZ` |
| 0x002E2B70 | GetRandomNumber | `?bfmeAction2B7@@YAHPAX@Z` |
| 0x002E3450 | CurDrawableHideSubObject | `?s4lua002E3450@@YAHPAUlua_State@@@Z` |
| 0x002E3510 | CurDrawableShowSubObject | `?s4lua002E3510@@YAHPAUlua_State@@@Z` |
| 0x002E35D0 | CurDrawableHideSubObjectPermanently | `?s4lua002E35D0@@YAHPAUlua_State@@@Z` |
| 0x002E3690 | CurDrawableShowSubObjectPermanently | `?s4lua002E3690@@YAHPAUlua_State@@@Z` |
| 0x002E3820 | CurDrawableHideModule | `?bfmeGoEFFa@@YAHPAX@Z` |
| 0x002E3840 | CurDrawableShowModule | `?bfmeGoEFFb@@YAHPAX@Z` |
| 0x002E3860 | CurDrawableGetCurrentTargetDistance | `?CurDrawableGetCurrentTargetDistance@@YAHPAUlua_State@@@Z` |
| 0x002E38E0 | CurDrawableGetCurrentTargetHeight | `?CurDrawableGetCurrentTargetHeight@@YAHPAUlua_State@@@Z` |
| 0x002E39A0 | CurDrawablePlaySound | `?CurDrawablePlaySound@@YAHPAUlua_State@@@Z` |
| 0x002E45F0 | CurDrawablePrevAnimationState | `?CurDrawablePrevAnimationState@@YAHPAUlua_State@@@Z` |
| 0x002E46A0 | CurDrawablePrevAnimation | `?CurDrawablePrevAnimation@@YAHPAUlua_State@@@Z` |
| 0x002E5D40 | ObjectHideSubObject | `?ObjectHideSubObject@@YAHPAUlua_State@@@Z` |
| 0x002E5E40 | ObjectHideSubObjectPermanently | `?ObjectHideSubObjectPermanently@@YAHPAUlua_State@@@Z` |
| 0x002E5F40 | ObjectDescription | `?Rva002E5F40ObjectDescribe@@YAHPAUlua_State@@@Z` |
| 0x002E5FF0 | ObjectTeamName | `?Rva002E5FF0ObjectFieldName@@YAHPAUlua_State@@@Z` |
| 0x002E60B0 | ObjectTemplateName | `?Rva002E60B0ObjectOverrideName@@YAHPAUlua_State@@@Z` |
| 0x002E6170 | ObjectTestCanSufferFear | `?Rva002E6170ObjectRandomChance@@YAHPAUlua_State@@@Z` |
| 0x002E6280 | ObjectEnterRunAwayPanicState | `?bfmeHelper6280@@YAHPAUlua_State@@@Z` |
| 0x002E6320 | ObjectEnterCowerState | `?bfmeHelper6320@@YAHPAUlua_State@@@Z` |
| 0x002E63C0 | ObjectEnterAlertState | `?ObjectEnterAlertState@@YAHPAUlua_State@@@Z` |
| 0x002E6420 | ObjectEnterUncontrollableCowerState | `?ObjectEnterUncontrollableCowerState@@YAHPAUlua_State@@@Z` |
| 0x002E64C0 | ObjectDoSpecialPower | `?ObjectDoSpecialPower@@YAHPAUlua_State@@@Z` |
| 0x002E65B0 | ObjectSetDelayedDeath | `?ObjectSetDelayedDeath@@YAHPAUlua_State@@@Z` |
| 0x002E6650 | ObjectCreateAndFireTempWeapon | `?Rva002E6650FireTempWeaponAtObject@@YAHPAUlua_State@@@Z` |
| 0x002E6710 | ObjectGrantUpgrade | `?Rva002E6710GiveUpgrade@@YAHPAUlua_State@@@Z` |
| 0x002E6850 | ObjectPlaySound | `?ObjectPlaySound@@YAHPAUlua_State@@@Z` |
| 0x002E6A00 | ObjectSetChanting | `?ObjectSetChanting@@YAHPAUlua_State@@@Z` |
| 0x002E6AA0 | ObjectSetFearFactor | `?bfmeHelper6AA0@@YAHPAUlua_State@@@Z` |
| 0x002E6B70 | ObjectSetEnragedState | `?ObjectSetEnragedState@@YAHPAUlua_State@@@Z` |
| 0x002E6C10 | ObjectDispatchEvent | `?ObjectDispatchEvent@@YAHPAUlua_State@@@Z` |
| 0x002E6DA0 | HordeBroadcastEventToMembers | `?HordeBroadcastEventToMembers@@YAHPAUlua_State@@@Z` |
| 0x002E6F50 | ObjectSpy | `?ObjectSpy@@YAHPAUlua_State@@@Z` |
| 0x002E7690 | CurDrawableModelcondition | `?Rva002E7690LuaValueLookup@@YAHPAUlua_State@@@Z` |
| 0x002E7740 | CurDrawableObjectStatus | `?rva002E7740@@YAHPAUlua_State@@@Z` |
| 0x002E77F0 | ObjectTestModelCondition | `?ObjectTestModelCondition@@YAHPAUlua_State@@@Z` |
| 0x002E8070 | CurDrawableIsCurrentTargetKindof | `?CurDrawableIsCurrentTargetKindof@@YAHPAUlua_State@@@Z` |
| 0x002E8130 | ObjectCountNearbyEnemies | `?ObjectCountNearbyEnemies@@YAHPAUlua_State@@@Z` |
| 0x002E8370 | ObjectBroadcastEventToEnemies | `?ObjectBroadcastEventToEnemies@@YAHPAUlua_State@@@Z` |
| 0x002E86B0 | ObjectBroadcastEventToAllies | `?ObjectBroadcastEventToAllies@@YAHPAUlua_State@@@Z` |
| 0x002E8950 | ObjectBroadcastEventToCivilians | `?ObjectBroadcastEventToCivilians@@YAHPAUlua_State@@@Z` |
| 0x002E8C30 | ObjectBroadcastEventToUnits | `?ObjectBroadcastEventToUnits@@YAHPAUlua_State@@@Z` |
| 0x002E9EA0 | ObjectEnterFearState | `?Rva002E9EA0CommandObjectAtObject@@YAHPAUlua_State@@@Z` |
| 0x002E9F70 | ObjectEnterRampageState | `?Rva002E9F70ObjectDock@@YAHPAUlua_State@@@Z` |
