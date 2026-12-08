# Salvage range sweep, RVA 00218270 (81 bytes)

BFME 1 ILT 0002CED0 jumps to the first instruction. The fall-through and
exhausted-range paths share POP ESI and RET 4 at +4D/+4E, followed by INT3
at +51. Each non-null entry contributes an Object pointer. The two inlined
iterations read the payload through the stack argument, compare its +0C
cursor to +04, read the first word of the eight-byte entry and advance eight.
The crate's matched executeCrateBehavior (002184D0) independently fetches
Object's tracker at +210 and calls the same gainExpForLevel(1, true, false)
through ILT 0004A12E to 001B2A10. The neighbouring VeterancyCrateCollide
execute body uses a one-pointer range handle, vector of (Object*, distance)
and cursor with these offsets. Only the object word is read by this sweep.

The BFME2-Rebuild donor at 2d1a75fbb has the corresponding range sweep in
src/Code/GameEngine/Source/GameLogic/Object/Collide/CrateCollide/SalvageCrateCollide.cpp
(004BD2D0), in the same roll / nearby-level / money helper cluster. Its
include/GameLogic/ObjectIterator.h and the next() implementation at 00045623
in src/Code/GameEngineDevice/Source/W3DDevice/GameClient/W3DDisplay.cpp place
the advance on the range handle. Open-BFME-2 e2e999599's SalvageCrateCollide.cpp
also places the reward logic in that unit. Zero Hour GeneralsMD's doLevelGain
takes a single Object and supplies a semantic relative only. BFME 1's
SalvageCrateCollide roll returns only 2 or 3. No surviving call from its
executeCrateBehavior to this helper identifies its private member spelling.

The address-derived name from the bank describes the observed stack ABI.
The body never reads incoming ECX. An unused this receiver would emit the
same code; neither the lexical member name nor a free-function identity is
established. No new symbol pin is needed.

One-factor controls against the preferred bank used its original types and
the same peeled loop. Changing only next()'s receiver from the payload to the
handle removed all 22 non-relocation differences. Caching the tracker's
pointer in a local alone left all 22; the handle implementation matched with
or without that local. The native vector version is in the approved SalvageCrateCollide.cpp unit
(tu_map.csv, address continuity 00218200..002182E0). Its Zero Hour Object
accessor reads +1AC; the explicit BFME offset +210 agrees with both local
object.h and the target. The original unit passed 5/5 before the change.
