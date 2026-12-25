# SpecialPowerModuleInterface slots 13 and 14: doSpecialPowerAtLocation / doSpecialPowerAtMultipleLocations

Closes the open question of specialpower-slot11-12-dospecialpower.md. The owner of
the bodies, SpecialPowerModule, is proven there: its table 0x010B7B00 holds
ILT 0x000170DA -> 0x0026A620 in slot 13 and ILT 0x0002A6DF -> 0x0026A690 in slot 14.

## The declaration comes from the first Generals, not from Zero Hour

`Generals/Code/GameEngine/Include/GameLogic/Module/SpecialPowerModule.h:65-68`
declares, in this order after pauseCountdown (slot 10):

    virtual void doSpecialPower( UnsignedInt commandOptions ) = 0;
    virtual void doSpecialPowerAtObject( Object *obj, UnsignedInt commandOptions ) = 0;
    virtual void doSpecialPowerAtLocation( const Coord3D *loc, UnsignedInt commandOptions ) = 0;
    virtual void doSpecialPowerAtMultipleLocations( const Coord3D *locations, Int locCount, UnsignedInt commandOptions ) = 0;

Zero Hour added an angle to the third and replaced the fourth by
doSpecialPowerUsingWaypoints( const Waypoint *, UnsignedInt ).

## Slot 13, 0x0026A620

- `?doSpecialPowerAtLocation@SpecialPowerModule@@UAEXPBVCoord3D@@I@Z`: ilt_oracle CONFIRMED (p_false 6.52e-04).
- The same spelling with the class replaced is CONFIRMED for all 15 overrides of
  slot 13: CashHackSpecialPower 0x002587F0, CloudBreakSpecialPower 0x00259670,
  CombineHordeSpecialPower 0x00259760, DarknessSpecialPower 0x00259DD0,
  DefectorSpecialPower 0x0025A0D0, DevastateSpecialPower 0x0025A9D0,
  ElvenWoodSpecialPower 0x0025CAA0, FreezingRainSpecialPower 0x0025D7E0,
  OCLSpecialPower 0x002632F0, PlayerHealSpecialPower 0x00263CA0,
  PlayerUpgradeSpecialPower 0x00263FC0, RepairSpecialPower 0x00264860,
  SplitHordeSpecialPower 0x0026B0A0, TaintSpecialPower 0x0026BF40,
  WeaponChangeSpecialPowerModule 0x0026CD30.
- The Zero Hour spelling with the angle is CONTRADICTED.

## Slot 14, 0x0026A690

- `?doSpecialPowerAtMultipleLocations@SpecialPowerModule@@UAEXPBVCoord3D@@HI@Z`: ilt_oracle CONFIRMED (p_false 6.52e-04).
- Only WeaponChangeSpecialPowerModule overrides slot 14 (table 0x010B8A50, ILT
  0x00003C29 -> 0x0026CD40, `ret 0xC`). The same spelling with that class is
  CONFIRMED (p_false 2.61e-04).
- `?doSpecialPowerUsingWaypoints@SpecialPowerModule@@UAEXPBVWaypoint@@I@Z` is CONTRADICTED.
- The body ends `ret 0xC` and is Generals' SpecialPowerModule.cpp:598: it calls
  initiateIntentToDoSpecialPower( NULL, locations, commandOptions, locCount ) and
  then triggerSpecialPower( NULL ). The slot-11 to slot-13 bodies pass 0 as the count.

## The caller

Object 0x001C38B0 calls slot 14 (+0x38) with three arguments, and Object
0x001C3850 calls slot 13 (+0x34) with two. The Generals declarations
`?doSpecialPowerAtMultipleLocations@Object@@QAEXPBVSpecialPowerTemplate@@PBVCoord3D@@HI_N@Z`
and `?doSpecialPowerAtLocation@Object@@QAEXPBVSpecialPowerTemplate@@PBVCoord3D@@I_N@Z`
are CONFIRMED at those two addresses. Their rows still carry the Zero Hour names;
this change does not rename them.

## Old names

`?doSpecialPowerAtLocation@SpecialPowerModuleInterface@@QAEXPBVCoord3D@@I@Z` and
`?doSpecialPowerUsingWaypoints@SpecialPowerModuleInterface@@QAEXPBVCoord3D@@II@Z`
named the interface as owner and the methods as non-virtual. The interface's
own slots are pure; the bodies belong to SpecialPowerModule.

The thunk 0x000170DA also carried a pin with placeholder argument types
(SpecialPowerLocation, SpecialPowerCommandOptions). No source used it and
ilt_oracle CONTRADICTS it, so it is gone.

The real name is pinned there instead. The matched TaintSpecialPower body
0x0026BF40 calls that thunk, and its source names the callee
SpecialPowerModule::doSpecialPowerAtLocation.
