# Scalar data rows, batch 8: what the tool will not let you own

Lane: scalar `dir32` rows (squad/20-data-scalar2). These four items were measured
today; all are cheaper to read than to re-derive.

## 1. Private static members cannot be rowed: `?s_protectedData@CopyProtect@@0PAXA`

`game/GameEngine/Source/Common/System/CopyProtection.cpp:44` already owns the
single definition (`LPVOID CopyProtect::s_protectedData = NULL;`), the header
declares it **private**, and retail .data at `0x012ED850` is eight zero bytes, so
the object is obviously right. `tools/add_data_match.py` still refuses:

    add_data_match: no size is proven for ?s_protectedData@CopyProtect@@0PAXA:
    ?s_protectedData@CopyProtect@@0PAXA cannot be named from its TU

Cause is `tools/data_rows.py:238 _cpp_data_access`: its mangling grammar admits
access digits **1/2/3 only** ("Private 0 is not admitted by this grammar, so no
derived probe can widen private access"). `?s...@@0PAXA` carries digit 0.
So every private static data member is unrowable through the normal gate, no
matter how clean the evidence is. Two ways out, both decisions above a data row:
widen that grammar (a verifier change: `Verifier-Change:` trailer and the full
gate), or spell the member protected in the owning header when retail's access
digit really is 1. Do not hand-append the row.

## 2. `_g_bfmeHostVSF` (0x012ED4F0) is a 4-byte object in a 12-byte cell

`StaticInit/Rva012ED4F0Global.cpp` defines `extern "C" AsciiString g_bfmeHostVSF;`
and its dynamic initialiser is the matched `?Rva00C6A910Init@@YAXXZ`, so identity
is settled. But this tree's `AsciiString` (ascii_string.h shim) is **4 bytes**
(`sizeof` probe says `[4]`), while the recorded extent is 12
(`0x012ED4F0..0x012ED4FC`, single name, retail all-zero). `add_data_match --size 12`
refuses; `--size 4` would claim a 12-byte retail object with a 4-byte one, i.e. the
under-claim trap already recorded for `?TheBfmeObject_*@@3VGen_*Target@@A`.
Needs a layout decision on the shim's AsciiString, not a row.

The sibling cells in that cluster are clean and were landed:
`_g_bfmeFlagVSF` (0x012ED4E9, 1 B, `extern "C" char`) and `_g_bfmeNameVSF`
(0x012ED4EC, 4 B, `extern "C" BfmeStrVSF`, one `char *`) in `BfmeConv1575.cpp`.

## 3. `BitFlags<116>` cells leave an 8-byte tail

`scoringBuildingMask` 0x012ED7B4, `...DestroyMask` 0x012ED7CC, `...CreateMask`
0x012ED7E4 in `Common/RTS/ScoreKeeperCounters.cpp` are `KindOfMaskType` =
`BitFlags<KINDOF_COUNT>` and this build proves `sizeof = 16` (four dwords), zero at
rest. The dir32 gaps are 24 bytes each, so 8 bytes per gap stays unrecorded; the
next agent should look for a real relocation there before rowing the tails.

## 4. `g_recorderSavedGlobalValue` / `g_recorderSavedGlobalFlag` stay static

`System/RecorderPlaybackFile.cpp:173-174` keeps them `static` on purpose, with an
in-file comment: dropping the static makes MSVC schedule the `GlobalData` loads
around the stores differently, which is the static->external store-reorder wall
already measured on `?NetworkDirectConnectInit@@YAXPAVWindowLayout@@PAX@Z`.
`System/Recorder_restoreGlobalDataFields.cpp:13-14` declares them `extern`, so the
pair shows up as an unresolved symbol; retail really does define them as global
`?g_recorderSavedGlobalValue@@3HA` (0x012ED620, pinned) and
`?g_recorderSavedGlobalFlag@@3EA` (0x012ED624, pinned). Whoever takes that pair
needs the reorder fixed first (order the loads through a local, or move the stores
into a callee), not a row.
