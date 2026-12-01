# ascii_string.h length-form fix: why it is banked, and how to land it

Date: 2026-12-02. Model: deepseek-v4-1-flash. Host: ymo-workstation.
Patch: `targets/game/reverse/attempt_support/20261202-ascii-string-length-form.patch`
(16 files, +45/-213, reverts cleanly against 5de8060d5a).

## The defect is real

`game/Libraries/Source/WWVegas/WWLib/ascii_string.h` declares
`set(const char *)` and `concat(const char *)` on `AsciiString`, which hide
`StringBase<char>`'s `(const char *, int)` overloads. 36 rows of
`targets/game/reverse/header_adopt_blocked.tsv` fail with C2661
"'AsciiString::set' : no overloaded function takes 2 arguments" for exactly that
reason, not because the members are missing: `string_base.h:68` and `:50` already
declare them and `game/Libraries/Source/string/StringBase.cpp:730` defines the
length form.

The patch adds two inline forwarders and nothing else:

    void set(const char *s, int len)    { StringBase<char>::set(s, len); }
    void concat(const char *s, int len) { StringBase<char>::concat(s, len); }

`using StringBase<char>::set;` is NOT equivalent: it also un-hides `set(char)`
and makes an existing `set(0)` call site ambiguous. Length-form forwarders cannot
capture a one-argument call, so no existing matched site changes meaning.

Access specifiers must stay as they are. `??1?$StringBase@D@@AAE@XZ`
(0x0005E490) and `?releaseBuffer@?$StringBase@D@@AAEXXZ` alias
`?releaseBuffer@AsciiString@@IAEXXZ` (0x00887940): retail's own mangling carries
the private/protected digit, so the 96 "cannot access private member" refusals in
the blocked list are correct refusals, not a header gap. Making `m_data`,
`Header`, the ctors or the dtor protected would re-mangle every one of those rows.

## What the patch also contains

- 11 TUs swapped to `ascii_string.h` / `subsystem_interface.h` by
  `python3 tools/adopt_header.py --type AsciiString --count 19 --partial`
  ("byte gate: OK over 11", 8 refused and re-recorded).
- 3 TUs (`CollideModuleModuleDataCtorThunk`, `ScriptConditionsTeamState`,
  `ScriptEngineAppendDebugMessage`) that also drop a TU-local
  `template <class T> class StringBase`; that template existed only so the local
  AsciiString shim's inline dtor could call `releaseBuffer`, which the header's
  StringBase does identically. This is the C2953 family (112 blocked rows, 69
  distinct files; most of the rest are stale rows whose file no longer carries
  the template at all).
- `header_adopt_blocked.tsv`: 20 stale rows dropped, 8 new refusals recorded.

## Why it cannot land today: the full gate

The full gate (pre-commit, triggered by any staged header) on this tree:

    Functions: FAIL 84/173473
    String-ref verify: FAIL 1 mismatch (source 'xfer save failed' vs binary 'xfer load failed' at ?dup_006B7CCF)
    dir32 consistency: ?Rva00C06456Cleanup ... $L8606 does not hold this funclet
    Body guard: FAIL 4 new finding(s), 0 baseline line(s) no longer earned

84 failing rows over 41 TUs, listed at the end of this note. Only 4 are byte
mismatches; 5 are reported as "$L was renumbered by an edit to this TU", and the
overwhelming majority are funclet rows whose pinned `$L` EH-state label no longer
names the body.

**Mechanism.** `$L` numbers are assigned per translation unit in creation order.
Changing the content of a header that 1,670 TUs include shifts that numbering in
every one of them, so every funclet pinned by `$L` in a dependent TU goes stale
at once. The gate reports this as a function failure row, and
`targets/game/reverse/full_gate_baseline.txt` holds no red rows at all, while
`gate_baseline.py --validate` refuses a staged baseline that ADDS a row. A header
commit therefore has to arrive with the whole tree green.

**The reds are introduced here, not pre-existing.** On a clean `origin/master`
checkout in a separate worktree, `AIStateMachineConstructor.cpp` gates
`Functions: OK 64/64` and `Body guard: OK`; in this tree it is `FAIL 14/64`. Same
source, same ledger, different header.

## Measured trap: the deps cache does not prove a rebuild

After reverting the header content (and touching the source), a scoped build of
the same TU still printed

    Compile: 0 of 1 TU(s) (deps-cache: 1 current)
    Functions: FAIL 14/64

so a scoped `Functions: OK` is not evidence that the object was rebuilt after a
header edit — `docs/header_adoption.md` says to check the `Compile:` line, and
here even a content change did not invalidate. Verify prep work in a fresh
worktree or with the cache entry removed. The 14 adopted TUs were verified this
way by `adopt_header.py` (which compiles into its own paths), but the hand
splices were not, and one of them is among the 84
(`BfmeAptScreenOptionsSave.cpp`: `tail ... 143 byte(s) differ from retail`).

## Recipe to land it in one commit

1. Apply the patch.
2. `./build.sh` the tree once so every object is built against the new header
   (~1,670 TUs; the deps cache refuses about 40% of them, so budget hours).
3. `python3 tools/eh_state_pins.py --fix` over the 41 TUs at the end of this
   note; it is the sole writer of `$L` labels.
4. Re-check the four real byte mismatches and the `BfmeAptScreenOptionsSave`
   tail by hand: a shim swap that changes an inline body is not byte neutral.
5. Fix the `?dup_006B7CCF` string literal (`xfer save failed` -> `load`).
6. Stage header + 14 TUs + pins + the baseline shrink in one commit and run the
   gate again (~2 h). Do not weaken or re-record the baseline.

## Recommendation

While `full_gate_baseline.txt` is empty, a widely included header edit costs a
full-tree rebuild plus an `$L` avalanche in every dependent TU. Prefer the
per-TU shim repairs that the adoption lane already does, and batch every header
edit anyone wants into a single gate.

## The 41 TUs carrying the 84 red rows

- game/GameEngineDevice/Source/MilesAudioDevice/MilesAudioManagerConstructor.cpp
- game/GameEngineDevice/Source/MilesAudioDevice/Rva00694130AudioWorker.cpp
- game/GameEngineDevice/Source/W3DDevice/GameClient/Drawable/Draw/ModelConditionInfoDestructorThunk.cpp
- game/GameEngineDevice/Source/W3DDevice/GameClient/Drawable/Draw/TextureSelection007781C0.cpp
- game/GameEngineDevice/Source/W3DDevice/GameClient/W3DFileSystem.cpp
- game/GameEngineDevice/Source/W3DDevice/GameClient/Water/WaterRenderObjConstructor.cpp
- game/GameEngineDevice/Source/Win32Device/Common/Win32BIGFileOpenArchived.cpp
- game/GameEngine/Source/Common/BfmeOrderDescribeZH.cpp
- game/GameEngine/Source/Common/BfmeOrderDescribeZP.cpp
- game/GameEngine/Source/Common/BfmeOwnerCDECount.cpp
- game/GameEngine/Source/Common/BfmeSpellWindowZU.cpp
- game/GameEngine/Source/Common/INI/MapMetaDataReader_ctor.cpp
- game/GameEngine/Source/Common/RTS/TeamConstructor.cpp
- game/GameEngine/Source/Common/RTS/TeamPrototypeConstructor.cpp
- game/GameEngine/Source/Common/Rva00197930UniqueStringList.cpp
- game/GameEngine/Source/Common/Rva00359330StringRecordAddDefaultNode.cpp
- game/GameEngine/Source/Common/System/AsciiStringArrayUnwindCleanup.cpp
- game/GameEngine/Source/Common/System/AsciiStringValueUnwindCleanup.cpp
- game/GameEngine/Source/Common/System/RegistryGetStringPublic.cpp
- game/GameEngine/Source/Common/Thing/ThingTemplateBFMERetailDestructor.cpp
- game/GameEngine/Source/GameClient/DrawableStartAmbientSound.cpp
- game/GameEngine/Source/GameClient/GUI/ControlBar/ControlBarSchemeManagerSetControlBarSchemeByPlayer_4AE080.cpp
- game/GameEngine/Source/GameClient/GUI/GUICallbacks/Apt/BfmeAptScreenOptionsSave.cpp
- game/GameEngine/Source/GameClient/GUI/GUICallbacks/Menus/GameSpyLoginPreferencesGetEmails.cpp
- game/GameEngine/Source/GameClient/GUI/Rva00529EC0StateDispatch.cpp
- game/GameEngine/Source/GameClient/InGameUIConstructor.cpp
- game/GameEngine/Source/GameLogic/AI/AIStateMachineConstructor.cpp
- game/GameEngine/Source/GameLogic/AI/TurretAI.cpp
- game/GameEngine/Source/GameLogic/LivingWorld/Rva003A5A10Xfer.cpp
- game/GameEngine/Source/GameLogic/Map/LibraryMapLists_readDataChunk.cpp
- game/GameEngine/Source/GameLogic/Object/Behavior/GateOpenAndCloseBehaviorModuleDataCtorThunk.cpp
- game/GameEngine/Source/GameLogic/Object/Damage/TransitionDamageFXModuleData_ctor_Clean.cpp
- game/GameEngine/Source/GameLogic/Object/Damage/TransitionDamageFXModuleDataDestructorThunk.cpp
- game/GameEngine/Source/GameLogic/Object/Update/AIUpdate/SupplyTruckStateMachineConstructor.cpp
- game/GameEngine/Source/GameLogic/ScriptEngine/Template.cpp
- game/GameEngine/Source/GameLogic/ScriptEngine/XferListAsciiStringUINT.cpp
- game/GameEngine/Source/GameLogic/System/GameLogicGetLoadScreen.cpp
- game/GameEngine/Source/GameNetwork/DisconnectManager.cpp
- game/GameEngine/Source/GameNetwork/GameSpy/GameSpyStagingRoom_ctor.cpp
- game/Libraries/Source/WWVegas/WWLib/AsciiStringUnwindCleanup.cpp
- game/Libraries/Source/WWVegas/WWLib/RvaTreeBoundsAsciiStringLocale.cpp
