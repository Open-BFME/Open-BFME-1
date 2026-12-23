# 0x003EBA30: Pathfinder::moveAllies takes three arguments

The matched row names the body `?moveAllies@Pathfinder@@QAE_NPAVObject@@PAVPath@@@Z`, the
two-argument Zero Hour declaration. The body itself returns with `ret 0x0C`, and
`AIUpdateInterface::computeAttackPath` (0x00275F30) calls it at 0x00276674 through the ILT
thunk 0x000082BA with three pushes: the object, the path and a byte that is
`getCrushableLevel() >= 4`.

The new spelling carries the address and declares the third argument. It claims no new
identity for the body, only the argument count its callers need.

pin-identity-override: ?moveAlliesRva003EBA30@Pathfinder@@QAE_NPAVObject@@PAVPath@@_N@Z 0x000082BA caller=0x00275F30 the same body with the third argument its ret 0x0C and this caller prove
