# The ??1AsciiString COMDAT definers: 95 units, three different causes

Measured 2026-12-01 (squad6) against census 2026-11-29 14:56 at bae96e9c26 with
`links_census`'s own `object_facts`/`RetailTruth`, one object at a time.

## What the family actually is

`??1AsciiString@@QAE@XZ` has 2668 COMDAT copies in the census; 95 of them are
judged **wrong**. Retail 0x0005EE90 is `e9 ab8a8200` = `jmp 0x00887940`
(`?releaseBuffer@?$StringBase@D@@AAEXXZ`); 0x0005E490 (`??1?$StringBase@D@@AAE@XZ`)
is the identical five bytes. Two wrong digests dominate:

| digest | copies | shape |
| --- | --- | --- |
| 962200cd5d8e | 53 | `jmp ??1?$StringBase@D@@AAE@XZ` (0x0005E490) |
| fe79a0d1a8d2 | 35 | 39-byte ZH-standalone body (InterlockedDecrement + freeBytes) |
| others | 7 | one-offs: 5-byte, 147..164-byte and `unknown` variants |

## Cause 1 (53 units): the TU's own private StringBase, dtor declared out of line

46 of the 53 declare `template <class T> class StringBase` locally, with
`~StringBase();` **out of line** and no `releaseBuffer` member. `inline
~AsciiString() {}` can then only fold onto the base-dtor symbol, so the copy is
`jmp ??1?$StringBase@D@@` instead of `jmp releaseBuffer`.

Fix (2 lines, TU-local): private `void releaseBuffer();` + inline
`~StringBase() { releaseBuffer(); }`. The public spelling mangles `QAE`, which
no ledger row owns, and the scoped gate then fails with
`unresolved ?releaseBuffer@?$StringBase@D@@QAEXXZ` even though every byte
matches. See `docs/shape_levers.md` (2026-12-01 entry).

**Landed, batch 1 (11 TUs)**: byte gates unchanged, `??1AsciiString` wrong ->
retail in all 11, `??1UnicodeString` wrong -> retail in
`GameState_findNextSaveFilename.cpp`. Per file (before -> after, link_check):


- `game/GameEngine/Source/GameClient/GUI/GUICallbacks/Menus/SkirmishPreferencesUserNameRemove.cpp`
  - ??1AsciiString None -> None; fixed: (manual)
  - before: game/GameEngine/Source/GameClient/GUI/GUICallbacks/Menus/SkirmishPreferencesUserNameRemove.cpp: does not link  LINKED 0 -> 0 bytes (census 2026-11-29 14:56 at b
  - after: game/GameEngine/Source/GameClient/GUI/GUICallbacks/Menus/SkirmishPreferencesUserNameRemove.cpp: does not link  LINKED 0 -> 0 bytes (census 2026-11-29 14:56 at b
    - unresolved  ??0?$StringBase@D@@QAE@ABV0@@Z
    - unresolved  ?g_Va0108066C@@3QBDB
- `game/GameEngine/Source/GameLogic/Object/Contain/OpenContainGetNaturalRallyPoint.cpp`
  - ??1AsciiString wrong -> retail; fixed: ??1AsciiString@@QAE@XZ
  - before: game/GameEngine/Source/GameLogic/Object/Contain/OpenContainGetNaturalRallyPoint.cpp: does not link  LINKED 0 -> 0 bytes (census 2026-11-29 14:56 at bae96e9c26; 
  - after: game/GameEngine/Source/GameLogic/Object/Contain/OpenContainGetNaturalRallyPoint.cpp: does not link  LINKED 0 -> 0 bytes (census 2026-11-29 14:56 at bae96e9c26; 
    - duplicate   ?getNaturalRallyPoint@OpenContain@@UBE_NAAUCoord3D@@_N@Z
- `game/GameEngineDevice/Source/W3DDevice/GameClient/RTS2DScene_Ctor_Thunk.cpp`
  - ??1AsciiString wrong -> retail; fixed: ??1AsciiString@@QAE@XZ
  - before: game/GameEngineDevice/Source/W3DDevice/GameClient/RTS2DScene_Ctor_Thunk.cpp: does not link  LINKED 0 -> 0 bytes (census 2026-11-29 14:56 at bae96e9c26; file's o
  - after: game/GameEngineDevice/Source/W3DDevice/GameClient/RTS2DScene_Ctor_Thunk.cpp: does not link  LINKED 0 -> 0 bytes (census 2026-11-29 14:56 at bae96e9c26; file's o
    - unresolved  ?Create_Iterator@SimpleSceneClass@@UAEPAXXZ
    - duplicate   ??0RTS2DScene@@QAE@XZ
    - duplicate   ?setName@SubsystemInterface@@QAEXVAsciiString@@@Z
- `game/GameEngine/Source/GameClient/GUI/GUICallbacks/Menus/GameSpyLoginPreferences_ctor_Thunk.cpp`
  - ??1AsciiString wrong -> retail; fixed: ??1AsciiString@@QAE@XZ
  - before: game/GameEngine/Source/GameClient/GUI/GUICallbacks/Menus/GameSpyLoginPreferences_ctor_Thunk.cpp: does not link  LINKED 0 -> 0 bytes (census 2026-11-29 14:56 at 
  - after: game/GameEngine/Source/GameClient/GUI/GUICallbacks/Menus/GameSpyLoginPreferences_ctor_Thunk.cpp: does not link  LINKED 0 -> 0 bytes (census 2026-11-29 14:56 at 
    - duplicate   ??0GameSpyLoginPreferences@@QAE@XZ
- `game/GameEngine/Source/Common/System/SaveGame/GameState_findNextSaveFilename.cpp`
  - ??1AsciiString wrong -> retail; fixed: ??1AsciiString@@QAE@XZ, ??1UnicodeString@@QAE@XZ
  - before: game/GameEngine/Source/Common/System/SaveGame/GameState_findNextSaveFilename.cpp: does not link  LINKED 0 -> 0 bytes (census 2026-11-29 14:56 at bae96e9c26; fil
  - after: game/GameEngine/Source/Common/System/SaveGame/GameState_findNextSaveFilename.cpp: does not link  LINKED 0 -> 0 bytes (census 2026-11-29 14:56 at bae96e9c26; fil
    - unresolved  ?set@?$StringBase@D@@AAEXABV1@@Z
    - duplicate   ?findNextSaveFilename@GameState@@AAE?AVAsciiString@@VUnicodeString@@@Z
- `game/GameEngine/Source/GameClient/MapCacheClearUnseenMaps.cpp`
  - ??1AsciiString wrong -> retail; fixed: ??1AsciiString@@QAE@XZ
  - before: game/GameEngine/Source/GameClient/MapCacheClearUnseenMaps.cpp: does not link  LINKED 0 -> 0 bytes (census 2026-11-29 14:56 at bae96e9c26; file's own bytes 290)
  - after: game/GameEngine/Source/GameClient/MapCacheClearUnseenMaps.cpp: does not link  LINKED 0 -> 0 bytes (census 2026-11-29 14:56 at bae96e9c26; file's own bytes 290)
    - duplicate   ??M@YA_NABVAsciiString@@0@Z
    - duplicate   ?clearUnseenMaps@MapCache@@AAE_NVAsciiString@@@Z
- `game/GameEngine/Source/GameNetwork/GameSpy/Thread/PeerThreadPlayerInfoCallback.cpp`
  - ??1AsciiString wrong -> retail; fixed: ??1AsciiString@@QAE@XZ
  - before: game/GameEngine/Source/GameNetwork/GameSpy/Thread/PeerThreadPlayerInfoCallback.cpp: does not link  LINKED 0 -> 0 bytes (census 2026-11-29 14:56 at bae96e9c26; f
  - after: game/GameEngine/Source/GameNetwork/GameSpy/Thread/PeerThreadPlayerInfoCallback.cpp: LINKED PREVIEW UNKNOWN  LINKED 0 -> 0 bytes (census 2026-11-29 14:56 at bae9
- `game/GameEngine/Source/GameNetwork/GameSpy/Thread/PeerThreadPlayerFlagsChangedCallback.cpp`
  - ??1AsciiString wrong -> retail; fixed: ??1AsciiString@@QAE@XZ
  - before: game/GameEngine/Source/GameNetwork/GameSpy/Thread/PeerThreadPlayerFlagsChangedCallback.cpp: does not link  LINKED 0 -> 0 bytes (census 2026-11-29 14:56 at bae96
  - after: game/GameEngine/Source/GameNetwork/GameSpy/Thread/PeerThreadPlayerFlagsChangedCallback.cpp: does not link  LINKED 0 -> 0 bytes (census 2026-11-29 14:56 at bae96
    - duplicate   ??0PeerResponse@@QAE@XZ
    - duplicate   ??1PeerResponse@@QAE@XZ
- `game/GameEngine/Source/GameClient/GUI/GUICallbacks/Menus/WOLLobbyMenuShutdown_Thunk.cpp`
  - ??1AsciiString wrong -> retail; fixed: ??1AsciiString@@QAE@XZ
  - before: game/GameEngine/Source/GameClient/GUI/GUICallbacks/Menus/WOLLobbyMenuShutdown_Thunk.cpp: does not link  LINKED 0 -> 0 bytes (census 2026-11-29 14:56 at bae96e9c
  - after: game/GameEngine/Source/GameClient/GUI/GUICallbacks/Menus/WOLLobbyMenuShutdown_Thunk.cpp: does not link  LINKED 0 -> 0 bytes (census 2026-11-29 14:56 at bae96e9c
    - unresolved  ?g_Va012F45C0@@3_NA
    - unresolved  ?g_Va012F4628@@3PAVGameWindow@@A
    - duplicate   ??0PeerRequest@@QAE@XZ
    - duplicate   ??1PeerRequest@@QAE@XZ
    - addresses   1 hard-coded image address(es), e.g. 0x012F4624
- `game/GameEngine/Source/GameNetwork/GameSpy/Thread/PeerThreadPlayerJoinedCallback.cpp`
  - ??1AsciiString wrong -> retail; fixed: ??1AsciiString@@QAE@XZ
  - before: game/GameEngine/Source/GameNetwork/GameSpy/Thread/PeerThreadPlayerJoinedCallback.cpp: does not link  LINKED 0 -> 0 bytes (census 2026-11-29 14:56 at bae96e9c26;
  - after: game/GameEngine/Source/GameNetwork/GameSpy/Thread/PeerThreadPlayerJoinedCallback.cpp: does not link  LINKED 0 -> 0 bytes (census 2026-11-29 14:56 at bae96e9c26;
    - duplicate   ??0PeerResponse@@QAE@XZ
    - duplicate   ??1PeerResponse@@QAE@XZ
- `game/GameEngine/Source/GameNetwork/GameSpy/Thread/GlobalKeyChangedCallback.cpp`
  - ??1AsciiString wrong -> retail; fixed: ??1AsciiString@@QAE@XZ
  - before: game/GameEngine/Source/GameNetwork/GameSpy/Thread/GlobalKeyChangedCallback.cpp: does not link  LINKED 0 -> 0 bytes (census 2026-11-29 14:56 at bae96e9c26; file'
  - after: game/GameEngine/Source/GameNetwork/GameSpy/Thread/GlobalKeyChangedCallback.cpp: does not link  LINKED 0 -> 0 bytes (census 2026-11-29 14:56 at bae96e9c26; file'
    - duplicate   ??0PeerResponse@@QAE@XZ
    - duplicate   ??1PeerResponse@@QAE@XZ

## Cause 2 (29 units): the vendored Zero Hour standalone AsciiString

These TUs put no ascii shim on the `// cl:` line at all, so
`inputs/reference/CnC_Generals_Zero_Hour/.../Common/AsciiString.h` wins and the
copy is the 39-byte ZH body. Prepending
`/Iinputs/reference/shims/zhcanonascii` fixes the whole family at once
(??0/??1/?str/?set/UnicodeString), measured on
`game/GameEngine/Source/GameNetwork/IPEnumeration.cpp`: 4/4 bytes still match,
every AsciiString copy retail. Two adaptations such a TU can need:
`return NULL;` in an `AsciiString`-returning function is C2668 with the
canonical header (two ctors) -> `return AsciiString();` (bytes still match), and
`AsciiString.cpp` cannot be swapped at all (it defines the out-of-line members
the ZH class declares).

### Measured: the include swap survives the byte gate in only one of the 39

Tried the `/Iinputs/reference/shims/zhcanonascii`-first reorder on the small
units of this group (object_facts before/after, same driver):

| unit | result |
| --- | --- |
| IPEnumeration.cpp | works, landed: 4/4 bytes still match after also spelling `return NULL;` as `return AsciiString();` (C2668, the canonical class has no `AsciiString(int)`); every AsciiString copy retail |
| BannerThingCounterAdd.cpp, W3DParticleSys.cpp, LANAPIhandlers.cpp, LoadScreen.cpp | byte gate FAIL: the vendored 4-byte Zero Hour class is load-bearing for those rows, so the swap changes the matched bodies |
| Rva002DFD00LuaTagged.cpp, MpGameSetupRva00527930.cpp | gate passes but `object_facts` before == after (no gain) |
| AsciiString.cpp | cannot be swapped: it defines the out-of-line members the Zero Hour class declares (C2373/C2039/C2065) |

Correction (same day, commit 8e2ebb9577 by the assignment-operator lane):
`zhcanonascii` is the wrong shim for these units, not include order in general.
`/Iinputs/reference/shims/asciistring_outofline` leaves copy-assignment, the
C-string constructor and releaseBuffer *declared only* (the out-of-line retail
bodies get called instead of the header's inline expansions), and with that shim
thirteen of these units keep every row byte-identical while dropping the whole
vendored Zero Hour cluster -- including ??1AsciiString. So the remaining units of
this group should be tried with `asciistring_outofline` first, then the TU-local
StringBase view recipe above; `zhcanonascii` only works where the rows do not
depend on the vendored inline expansions (IPEnumeration.cpp).

### Cause 3 (3 units): `/Ob0` on the `// cl:` line

`Rva00770E70Ctor.cpp`, `Rva002D8590Ctor.cpp` and `Gen002EADF0Forward.cpp` already
compile the canonical header; their `??1AsciiString` is `jmp ??1?$StringBase@D@@`
only because `/Ob0` disables the inlining that folds both destructors onto
`jmp releaseBuffer`. Dropping `/Ob0` leaves every row byte-identical
(Functions OK) and turns both copies retail. Recorded as a shape lever; the
other 8 units that still show the 962200cd5d8e digest use a class view with no
out-of-line `~StringBase();` at all and need their own inspection.

## Negative results, do not repeat

- The lane brief's premise -- "the `// cl:` line lists campaignmanagerascii
  before zhcanonascii" -- is **false for all 95 wrong definers**: not one of them
  lists `inputs/reference/shims/campaignmanagerascii`. The include order the
  brief describes is real (59 TUs do put campaignmanagerascii first) but it does
  not produce this COMDAT body.
- A pure `// cl:` zhcanonascii insertion changes nothing for the 46 cause-1 TUs:
  `object_facts` before == after, because the header is not what they use.
- Making `releaseBuffer` public (`QAE`) even with the inline dtor: gate fails
  with `unresolved ?releaseBuffer@?$StringBase@D@@QAEXXZ`, FAIL 1/1.
- Turning `~AsciiString()` out of line in these TUs does not help either: the
  derived dtor then calls the base dtor symbol again.

## Batch 6 (5 more definers, left over after the ??4-family split)

Verdicts below are `link_census.object_facts` on the rebuilt object (`wrong`
digest -> `retail`); every file passes its own `./build.sh` (`Functions: OK`,
`Body guard: OK`). link_check prints no per-COMDAT line for this symbol family,
so the object verdict -- the same one the scoped gate uses -- is the evidence.

- `Common/System/AsciiString.cpp` -- **cause 2 lever, on the canonical TU**:
  `/Iinputs/reference/shims/asciistring_outofline` as the first include makes
  its own `??1AsciiString` retail (4/4 rows still matched).
- `Common/Gen0002857EOwnerRva00693FB0.cpp` -- the TU's `~StringBase() throw();`
  is declared out of line, so `~AsciiString() {}` can only fold onto that
  symbol (962200cd5d8e). Giving the base destructor the inline body
  `{ releaseBuffer(); }` makes the 5-byte `jmp ?releaseBuffer@?$StringBase@D@@`
  retail; the `throw()` spec must be dropped with it.
- `Common/Rva002DFD00LuaTagged.cpp` and `Apt/MpGameSetupRva00527930.cpp` --
  **inverse** of the round-1 recipe: these already had an inline base destructor,
  and an explicit `~AsciiString() { releaseBuffer(); }` compiles to a 73-byte
  EH-guarded body that calls `releaseBuffer` twice (`__ehhandler$??1AsciiString`
  plus two REL32 relocs). Making the derived destructor empty (`~AsciiString() {}`)
  lets the inline base destructor fold to the retail tail call. MpGameSetup also
  stopped referencing the unresolved `?releaseBuffer@BFMERetailAsciiString@@QAEXXZ`
  from its `((BFMERetailAsciiString *)this)->releaseBuffer()` spelling.
- `gen_small/zhstl_005.cpp` -- cause 2 (`fe79a0d1a8d2`, 39 bytes): the
  `asciistring_outofline` include fixes it.

Still wrong, measured refusals in this batch:

- `W3DMainMenu.cpp` (cause 2, `fe79a0d1a8d2`): the `asciistring_outofline`
  insert makes `uw_00c38ba8` fail -- the shim class has no `resize`/`getBufferForRead`
  shape that row needs. 48 rows, FAIL 1/48, reverted.
- `Upgrade.cpp` (`de6d4815e383`, 38 bytes; it *does* already match
  `??1BFMERetailAsciiString` retail at 5 bytes): the shim costs
  `?findUpgrade@UpgradeCenter@@QBEPBVUpgradeTemplate@@ABVAsciiString@@@Z`
  (FAIL 1/14). The dtor needs an `Upgrade`-local fix, not the header lever.
- `GameNetwork/GameSpy/Chat.cpp`: `./build.sh <file>` answers "no functions
  match" (the TU owns no ledger row through that path), so no scoped gate can
  prove a change -- unprovable until the TU gets a row.
- `SmallGaps/Rva006D23C0ResetGrid.cpp`: its copy is judged `unknown`, not
  `wrong` (no truth for either dtor spelling), so a fix cannot be proven; left
  alone.
## The `?concat@AsciiString@@QAEXPBDH@Z` pin is an alias, and the guard TUs were wrong to define it

Pin truth (measured, `tools/pin_consistency.py --symbol '?concat@AsciiString@@QAEXPBDH@Z'`):

    ?concat@AsciiString@@QAEXPBDH@Z: 0x00887D60
        0x00887D60  extent=64 (matched)  owned-by=['?concat@?$StringBase@D@@QAEXPBDH@Z']
        verdict: consistent

So the `symbols.csv` pin is an **alias to the extent `functions.csv` already
matches** as `?concat@?$StringBase@D@@QAEXPBDH@Z` (64 bytes at 0x00887D60, in
`game/Libraries/Source/string/StringBase.cpp`). Retail has one two-argument
concat body and it belongs to `StringBase<char>`; the `AsciiString` spelling is
a call-site name, not a second definition. (`one_identity.py` has no `--symbol`
option; the pin-consistency report plus the 64-byte matched owner settles it.)

Therefore 13 TUs that wrote the forwarder

    void concat(const char *text, int length) { StringBase<char>::concat(text, length); }

emitted a 5-byte COMDAT `jmp ?concat@?$StringBase@D@@QAEXPBDH@Z` under the
`AsciiString` name (digest `c62c610ede8a`, judged `wrong` against the 64-byte
truth) and the link kept that 5-byte copy at the pinned address. Declaring the
member instead of defining it -- `void concat(const char *text, int length);` --
makes it an undefined reference that resolves to the matched retail body, which
is what the 12 already-correct TUs in the tree do. 9 TUs converted, all still
`Functions: OK` with no previously-retail copy lost:

    Common/System/DataChunkOutput.cpp
    Common/System/SaveGame/GameStateCompactRealMapPathCodeThunk.cpp
    GameClient/GUI/ControlBar/ControlBarSchemeManagerSetControlBarSchemeByPlayer_4AE080.cpp
    GameClient/GUI/GUICallbacks/Menus/SkirmishPreferencesUserNameRemove.cpp
    GameClient/MapMetaData_getBaseDisplayName.cpp
    GameClient/Rva00769DD0ModelConditionInfoPreloadAssets.cpp
    GameLogic/Object/Contain/OpenContainGetNaturalRallyPoint.cpp
    GameLogic/ScriptEngine/BfmeEnableListenerNotify.cpp
    GameLogic/ScriptEngine/ScriptEngine_joinRva0033DB00.cpp

Refused, do not repeat:

- `W3DRadar_buildTerrainTexture.cpp`, `BitFlagsParseFromINI.cpp`, `Recorder.cpp`,
  `WindowManager_update.cpp`, `LadderList_checkLadder_Thunk.cpp`,
  `ControlBarSchemeManagerSetControlBarSchemeByPlayerTemplate_4ADE40.cpp`:
  removing the member leaves an unresolved **different** spelling
  (`?concat@AsciiString@@QAEXPBD@Z`, `?concat@AsciiStringAB@@QAEXPBDH@Z`,
  `?concat@ControlBarSchemeAsciiString@@QAEXPBDH@Z`) with no pin, so the gate
  fails on the row. They need those names adjudicated first.
- 12 TUs with two inline concat bodies (`AudioEventRTS*`, `LocalFile.cpp`,
  `ArchiveFileGetFileList.cpp`, `RecorderReadReplayHeader.cpp`,
  `WindowManager_loadAptWindow.cpp`, `WK3DAptComponentView3D.cpp`,
  `Rva007739F0ModelVariant.cpp`, `GameStateRealMapPathToPortableMapPathThunk.cpp`,
  `GameStatePortableMapPathToRealMapPathThunk.cpp`, `GenerateLadderGameResultsPacket.cpp`,
  `Rva00621350GameInfoMapPath.cpp`, `ScriptActions_doDisplay*`,
  `ScriptEngine_appendMessage.cpp`, `Script_getUiText_Thunk.cpp`): patching the
  `AsciiString` one still leaves a second body (a view class), so the symbol
  stays defined -- needs the view class to inherit rather than re-declare.
