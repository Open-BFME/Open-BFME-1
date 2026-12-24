# CommandTranslator::evaluateContextCommand, 0x005ADE90

`?evaluateContextCommand@CommandTranslator@@QAE?AW4Type@GameMessage@@PAVDrawable@@PBVCoord3D@@W4CommandEvaluateType@1@@Z`
is Zero Hour's public declaration (GameClient/CommandXlat.h). `tools/ilt_oracle.py check`
answers CONFIRMED for it at 0x005ADE90 and CONTRADICTED for the earlier pin
`?evaluateContextCommand@CommandTranslator@@AAE?AW4CommandEvaluateType@@PAVDrawable@@PBVCoord3D@@W42@@Z`.
translateGameMessage (0x005AFFB0) calls it at 0x005B08EA, 0x005B0C52 and 0x005B0CE8 through ILT 0x0002282C.

pin-identity-override: ?evaluateContextCommand@CommandTranslator@@QAE?AW4Type@GameMessage@@PAVDrawable@@PBVCoord3D@@W4CommandEvaluateType@1@@Z 0x0002282C caller=0x005AFFB0 matched translateGameMessage calls it three times, first at 0x005B08EA
