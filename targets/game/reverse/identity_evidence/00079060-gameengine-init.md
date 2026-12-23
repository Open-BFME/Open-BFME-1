# GameEngine::init, retail 0x00079060 (7322 bytes)

- Slot 9 (+0x24) of the GameEngine vtable 0x01075BC8 reaches 0x00079060 through
  ILT 0x0003F512. Slots +0x10 reset, +0x14 update, +0x2C
  setFramesPerSecondLimit and +0x5C createMessageStream of the same table are
  matched GameEngine rows, and the body calls the +0x2C and +0x5C slots on
  itself. It returns with `ret 8` (argc and argv).
- The body runs from 0x00079060 to 0x0007ACFA. The three catch handlers are
  inside it: 0x0007AA03 (ErrorCode), 0x0007ABB8 (INIException) and 0x0007AC33
  (catch all). The exception record at 0x011E1C30 names them and has 76 unwind states.
  The earlier row `??1GameEngine@@UAE@XZ` at 0x0007AC33 was the third handler,
  written as emitted bytes, and is retired. It ends by returning
  the resume address 0x0047A964, which only a catch handler does.
- Battle for Middle-earth 2 relative: Open-BFME-2 `e2e99959950e`,
  `Code/GameEngine/Source/Common/GameEngineInit.cpp`, `GameEngine::init`.
  Taken from it: the statement structure of the start-up file, map cache,
  headless and catch blocks. The subsystem list, sizes, slots, offsets,
  strings, the `lotrsec.big`/`music.big` checks and the timing tail are
  read from this game's executable.

## Names proven by the registration calls

Each `initSubsystem` call passes the subsystem's own name as a string next to
the object it just built, so the constructor belongs to that subsystem.

| constructor called | body | registered name |
| --- | --- | --- |
| 0x009A1E10 | 0x009A1E10 | stored in TheSubsystemList, 0x10 bytes |
| 0x00026436 | 0x003785E0 | "TheCaveSystem" |
| 0x0002D772 | 0x0039C160 | "TheLightPointSystem" |
| 0x0002AE28 | 0x006171D0 | "TheLivingWorldManager" |
| 0x00001401 | 0x005B6A80 | "TheMetaMap" |

Three subsystems are built in place, so the body itself writes their vtables:
0x01075FC4 "ThePlayerAITypeSet", 0x01075F6C "TheAttributeModifierStore" and
0x01075D24 "TheHouseColorSystem".

- 0x009C87A0 is called on the object that `createFileSystem` (+0x50) returned
  and that was just stored in TheFileSystem: FileSystem::init. Zero Hour makes the
  same call at the same point.
- 0x0001F4A6 (body 0x0061E9D0) is called on TheSkirmishGameInfo with `time(0)`,
  between enterGame and setMap: GameInfo::setSeed, as in Zero Hour.

Where the ledger already files a constructor under another real name (for
example 0x0008A950, 0x000A71C0, 0x0037CC20), the source keeps the ledger's name
and casts. Those older names are not judged here.

## Shape

- compareNoCase must be visible in the file. The compiler then knows it cannot
  throw and tests the result with `test eax,eax`; with a declaration only it
  compares against the register that holds zero (4 bytes different).
- The two timing helpers are called on unnamed temporaries of empty classes.
  A named local takes a separate stack slot and grows the frame by 4 bytes.

## Pins

pin-identity-override: ?init@FileSystem@@QAEXXZ 0x009C87A0 caller=0x00079060 init calls it on the object createFileSystem returned, just stored in TheFileSystem

SubsystemInterfaceList::SubsystemInterfaceList is already matched at
0x0040D800, a different body, so the source uses an address-derived class name
for 0x009A1E10. 0x0061E9D0 keeps the ledger's setter name and gets the seed
through a union, as RecorderClassConstructor.cpp does.
The CaveSystem constructor 0x003785E0 is reached only through its thunk, so it
also keeps an address-derived class name.

Not a rename: when the draft `attempts/0x001043b0.cpp` (a copy of
DataChunk.cpp) is cleared in the same push that adds `GameEngineInit.cpp`, git
pairs the two unrelated files at its 1% similarity floor, and the name check
reads `absoluteSeek`, a stream method in the draft, as renamed to
`_bfme_createNewGameResultsInterface`, a GameEngine method here. No name
changed. The entry in `name_corrections.json` records that pairing.
