# CommandTranslator::evaluateContextCommand, 0x005ADE90

`?evaluateContextCommand@CommandTranslator@@QAE?AW4Type@GameMessage@@PAVDrawable@@PBVCoord3D@@W4CommandEvaluateType@1@@Z`
is Zero Hour's public declaration (GameClient/CommandXlat.h). `tools/ilt_oracle.py check`
answers CONFIRMED for it at 0x005ADE90 and CONTRADICTED for the earlier pin
`?evaluateContextCommand@CommandTranslator@@AAE?AW4CommandEvaluateType@@PAVDrawable@@PBVCoord3D@@W42@@Z`.
translateGameMessage (0x005AFFB0) calls it at 0x005B08EA, 0x005B0C52 and 0x005B0CE8 through ILT 0x0002282C.

pin-identity-override: ?evaluateContextCommand@CommandTranslator@@QAE?AW4Type@GameMessage@@PAVDrawable@@PBVCoord3D@@W4CommandEvaluateType@1@@Z 0x0002282C caller=0x005AFFB0 matched translateGameMessage calls it three times, first at 0x005B08EA

The body calls two functions whose existing rows spell `Coord3D` as a struct. This
translation unit compiles it as a class, as the confirmed names of the method itself and of
its other callees require.

- 0x008F7430, PartitionManager::getShroudStatusForPlayer, called at 0x005AEBCF.
- 0x005AD330, CommandTranslator::issueCombatDropCommand: the private class spelling is the
  one the thunk order confirms (p_false 1.17e-03).

pin-identity-override: ?getShroudStatusForPlayer@PartitionManager@@QBE?AW4CellShroudStatus@@HPBVCoord3D@@@Z 0x008F7430 caller=0x005ADE90 the matched body calls it at 0x005AEBCF
pin-identity-override: ?issueCombatDropCommand@CommandTranslator@@AAE?AW4Type@GameMessage@@PBVCommandButton@@W4CommandEvaluateType@1@PAVDrawable@@PBVCoord3D@@@Z 0x000232C7 caller=0x005ADE90 the matched body calls it for command type 0x19 through this ILT thunk
