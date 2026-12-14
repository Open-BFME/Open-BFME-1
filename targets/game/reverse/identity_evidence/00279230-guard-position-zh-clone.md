# 0x00279230 is not AIUpdateInterface::privateGuardPosition

Retail's virtual `AIUpdateInterface::privateGuardPosition` is the matched 113 B
body at 0x00279450 (AIUpdateInterfacePrivateCommands.cpp), which uses guard
target value 2. The 242 B body at 0x00279230 is a retained Zero Hour clone: it
uses guard target value 0 and clips player-issued positions to the terrain
extent. It is only reached through the 5 B thunk at 0x000259DC, not through the
vtable slot, so it is a different function that was named after the Zero Hour
spelling. Two rows claiming one symbol were two strong definitions at link
time; the clone keeps its bytes under an opaque address name.
