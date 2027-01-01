# XferSave::Open and the CRC writer

At retail 0x009D8460 (195 bytes), replace
`?bfmeTryActivate@Gen009D6300@@QAE_NPAVBfmeActivationStream@@H_N@Z`
with `?Open@XferSave@@QAE_NPAVBfmeByteStream@@H_N@Z`.

## Identity and boundary

The WorldBuilder 1 file record in `ea_evidence.csv` places the body in
`Libraries/Source/xfer/xfer_save.cpp`. Its aligned chain and direct name
evidence give `XferSave::Open`. The start is the target of four BFME 1 calls
reported by `tools/callers_of.py`. The matched extent and calling convention
are unchanged. GameState::saveGame (0x00110170) passes 1 and TheWriterFlag.
StateSnapshotSave (0x003C3F40) and the MilesAudioManager writer (0x006B7AE0)
pass 0 and false. All three use a save writer constructed at 0x009D8630.

The fourth caller (0x009D6300, 42 bytes) is the wrapper used by
GameLogic::getCRC (0x00383150). With a stream it calls Open with 1 and false.
On success or without a stream it clears +0x44. XferMD5CRC::XferImpl
(0x009D6330, WorldBuilder `xfer_crc.cpp`) updates that same accumulator.
The wrapper belongs with the CRC writer. Its method name remains unresolved.

## Layout and ABI

Open refuses a second stream and checks four slot-4 writes of four bytes each
for the EALA and RTS2 constants, version and normalized flag. The successful
path stores the stream at +0x04 and flag at +0x08, then resets the vector at
+0x0C and tables at +0x18 and +0x2C. These agree with the save constructor,
XferEnum and endBlock. BfmeByteStream is the existing BFME 1 stream view.
The bool result, int and bool arguments and all three reset targets follow
the existing BFME 1 match. No new address pins are needed.

GameStateSaveGame.cpp retains the empty stream tag definition. A forward
declaration changed the compiler's catch continuation from $L917 to $L911
in the isolated build. See `00110170-savegame-catch-blocks.md`.

## Reference checks

Open-BFME-2 e2e99959, `Code/Libraries/Source/xfer/XferSaveOpen.cpp` and
`XferSaveChain.cpp`, and BFME2-Rebuild d4b755ce,
`src/Code/GameEngine/Source/Common/System/XferSave.cpp`, support the save
header and reset sequence. Their stream types differ. Neither donor settles
the BFME 1 parameter type or justifies changing the return type. The BFME 2
CRC wrapper's flag calculation also differs from the constant false here.
Zero Hour GeneralsMD's `Code/GameEngine/Include/Common/XferSave.h` opens by
string and does not supply this ABI.

## Provider checks

The inline string lookup in xfer_save.cpp used a separate StringOffsetPair
type for bfmeInsert. This left the object with an unresolved decorated name.
Use the declaration and pair layout from Gen009D7AF0.cpp (0x009D7AF0), as
the matched operator[] at 0x009D7D30 already calls that exact provider.
The provider accepts a BfmeHashPair with a const char * key and a void *
value. StringOffsetPair remains the typed payload in StringOffsetNode
with a string pointer at +4 and an integer offset at +8. Both views use
two 32-bit words. The new name applies only at the provider boundary.

The unresolved symbol in the original save object was
`?bfmeInsert@Gen009D76F0@@QAEPAUStringOffsetPair@@PBU2@@Z`.
The actual provider and the new reference agree on
`?bfmeInsert@Gen009D76F0@@QAEPAUBfmeHashPair@@PBU2@@Z`.

The vector call uses the ledger's j_0001ef4c thunk with the vector in ECX.
The thunk jumps to 0x003D3C60. The first hash clear uses the emitted type
from tgrid_131 at 0x009D8230. The second retains its exact 0x009D77A0 pin.
The generic Gen_p4pod object name is shared by multiple 86-byte rows and
could not uniquely resolve this relocation. The BFME 2 vector and map
types do not establish identities for these BFME 1 specializations.
