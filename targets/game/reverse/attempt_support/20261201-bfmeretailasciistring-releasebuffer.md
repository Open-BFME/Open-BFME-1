# `?releaseBuffer@BFMERetailAsciiString@@(AAE|QAE)XXZ` — the stand-in spelling, and the per-TU alias that retires it

Lane: squad6, AsciiString dtor/concat family, 2026-12-01. Symbol claim
`0xF2631219`. Status: the TU-local part is landed for the TUs that carry the
spelling; the class-wide sweep is banked with the plan below.

## What the name is

`symbols.csv` line 87399/87400:

    ?releaseBuffer@BFMERetailAsciiString@@AAEXXZ,0x00887940
    ?releaseBuffer@BFMERetailAsciiString@@QAEXXZ,0x00887940,Open-BFME7 retail REL32 target (ILT thunk) the body at 0x0051D4A0 calls; autopin

Both spellings pin to **0x00887940**, which `functions.csv` already matches as
`?releaseBuffer@?$StringBase@D@@AAEXXZ` (134 bytes, `game/Libraries/Source/string/StringBase.cpp`).
So `BFMERetailAsciiString` is *our* stand-in name for BFME's
`AsciiString : private StringBase<char>` — retail has one releaseBuffer body and
it is owned by the `StringBase<char>` spelling. `??1BFMERetailAsciiString@@QAE@XZ`
is likewise pinned at 0xD828 (see `link14-bfmesharedstring-dtor-20261101.md`).

A pinned alias does **not** satisfy a COMDAT reference: `tools/link_check.py`
still reports

    unresolved  ?releaseBuffer@BFMERetailAsciiString@@AAEXXZ

for a TU that calls it (measured on
`game/GameEngine/Source/GameLogic/ScriptEngine/ScriptActionParseAction.cpp`,
before this commit).

## The spelling has to stay in the source

The dtor/ctor call `((BFMERetailAsciiString *)this)->releaseBuffer();` is a
*relocation inside an already matched row*. Measured refusal (do not repeat):
deleting that call from six TUs and letting the base dtor run instead
(`Gen_006CBA30_UpdateTexture.cpp`, `WorldHeightMap.cpp`, `LANAPIRequestHasMap.cpp`,
`ScriptActionParseAction.cpp`, `ScriptEngine_appendMessage.cpp`,
`Rva0046A870CreateMainWindow.cpp`) fails the scoped gate on the owning row every
time -- FAIL 1/1, FAIL 1/126, ... The fix therefore has to supply the *symbol*,
not reword the call.

## The lever that works: one per-TU `alternatename`

    #pragma comment(linker, "/alternatename:?releaseBuffer@BFMERetailAsciiString@@AAEXXZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")

placed directly under the `// cl:` line (both access spellings listed, an unused
`alternatename` is inert). It adds no code, so every matched row stays
byte-identical, and it is a per-TU source line, not a shared header or build
config edit.

Measured before/after on `ScriptActionParseAction.cpp`:

    before: unresolved  ?releaseBuffer@BFMERetailAsciiString@@AAEXXZ
    after : (line gone)          Functions: OK 1/1 matched

Three TUs already used `alternatename` with this name as a *target*
(`Common/RTS/ProductionPrerequisiteAddUnitPrereq.cpp`,
`Common/Thing/ThingTemplateResolveNames.cpp`,
`GameClient/GUI/Rva0046A870CreateMainWindow.cpp`); this commit makes the target
real. Nine TUs now carry the alias, all with `Functions: OK`:

    GameEngineDevice/Source/Win32Device/Common/Win32CDManager.cpp                 8/8
    GameEngineDevice/Source/W3DDevice/GameClient/Gen_006CBA30_UpdateTexture.cpp   1/1
    GameEngineDevice/Source/W3DDevice/GameClient/WorldHeightMap.cpp             126/126
    GameEngine/Source/GameNetwork/LANAPIRequestHasMap.cpp                        1/1
    GameEngine/Source/GameLogic/ScriptEngine/ScriptActionParseAction.cpp         1/1
    GameEngine/Source/GameLogic/ScriptEngine/ScriptEngine_appendMessage.cpp      5/5
    GameEngine/Source/GameClient/GUI/ControlBar/CommandButtonConstructor.cpp     1/1
    GameEngine/Source/GameClient/GUI/Rva0046A870CreateMainWindow.cpp             1/1
    GameEngine/Source/Common/RTS/ProductionPrerequisiteResolveNames.cpp          1/1

## Banked: the class-wide sweep (needs a quiet board)

Population measured by source grep, not by link_check (241 of the 246 TUs that
mention the name have no object in this worktree):

- 212 TUs declare a TU-local `class BFMERetailAsciiString`; 15 reference it
  through a cast, 9 of them through `releaseBuffer`.
- The lane brief's 116 (`AAE`) + 35 (`QAE`) unresolved units are therefore
  mostly TUs whose *derived* string class forwards to the stand-in, and the
  line only disappears when the name gets a definition.

Two schedules; neither is a single-TU edit, so neither was taken while seven
workers were mid-batch:

1. **Per-TU sweep (recommended, cheap).** Add the same two `alternatename`
   lines to each affected TU. Cost: one 8-12 s scoped gate per TU plus one
   `link_check` (≈80 s) to confirm the `unresolved` line vanished; ≈1.5-2 h for
   the whole population, no shared file, no full gate. It also needs the
   population enumerated from objects (build the 212 TUs once, ~40 min at
   BUILD_POOL=2, or read the next census index).
2. **One shared definition (expensive).** Define the member once — a shim TU
   under `inputs/reference/shims/` with `void BFMERetailAsciiString::releaseBuffer() { ... }`
   is wrong (it must be a `jmp`/alias, not a copy), so the sound version is an
   alias definition in the string library plus a `// cl:`-visible declaration;
   that touches shared build config and pays the **40-60 min full gate** on a
   busy host, and it changes the link for every worker's TU at once. Schedule
   it alone.

Either route must keep `?releaseBuffer@?$StringBase@D@@AAEXXZ` (0x00887940, the
matched 134-byte body) as the single owner; do not invent a second body.
