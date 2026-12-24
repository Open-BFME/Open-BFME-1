# 0x00778590: two names of the banked draft

The byte-exact body in W3DModelDrawRva00778590.cpp replaces the banked draft
`targets/game/reverse/attempts/0x00778590.cpp`. Two spellings of the draft change.

- `Debug` as the class of `TheBfmeAwakenDebug`. dir32_addresses.csv records the
  global at 0x01336E5C as `?TheBfmeAwakenDebug@@3PAVBfmeAwakenDebug@@A`. The
  calls at 0x00778D22 (slot +0x60) and 0x00778D31 (slot +0x6C) go to that
  object, so its class is `BfmeAwakenDebug`. `Debug` stays the class of the
  stream it returns (slots +0x38 and +0x4C, and `operator<<` at 0x0005F590).
- `_Gen_0075FB90` as a C++ function. The matched row at 0x0075FB90 is the C
  symbol `_Gen_0075FB90`, which the source spells `extern "C" Gen_0075FB90`
  (Gen0075FB90RecoilVectorRelease.cpp). The call at 0x00778643 goes there.

The body also corrects two texts of the draft against retail: the message is
"ASSET ERROR: Model " ... " not found in drawable " ... "!" (0x01124214,
0x011241F8, 0x011241F4), the bone prefix is "BAT_" (0x01122774), and the shadow
fade times are scaled by 0.03 (0x01123694).
