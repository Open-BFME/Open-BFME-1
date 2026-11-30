# Array-shaped data names: how to classify one before you land it

Measured 2026-12-02 on the census image (2026-11-29, bae96e9c26) by the
array-shaped-data lane (squad 9). Every number below was re-derived in this
session; nothing is carried over from the previous batch's notes.

## The one recipe that works

A dir32 name is landable when *all* of these hold. Each step is a refusal gate,
so run them in this order; the cheap ones first.

1. **Its retail bytes are a pointer run.** Read `Word(VA + 4*i)` for i = 0, 1,
   ... and stop at the first word outside `.rdata`'s string range
   (`0x01073000 .. 0x012A5000`) or at the first word that does not read as a
   NUL-terminated string. That stop is the extent. Use
   `reloc_ledger.Image().read()` -- a hand-rolled `data[rva:rva+n]` reader
   fabricates content past `.data`'s raw extent (see below).
2. **The name's type suffix matches the bytes.** `PAPBDA` = `const char *[]`,
   `QBQBDB` = `const char *const[]` (needs `extern` to escape internal
   linkage), `PAPADA` = `char *[]`, `PAPAXA` = `void *[]`. Verified by compiling
   a probe and reading the COFF symbols back:
   `const char *x[]` -> `PAPBDA`, `extern const char *const x[]` -> `QBQBDB`,
   `char *x[]` -> `PAPADA`, `void *x[]` -> `PAPAXA`, `int *x[]` -> `PAPAHA`.
3. **No data row already covers the VA** -- even under *another* name (23
   aliases, below).
4. **No other dir32 name starts inside the run** (a long pointer run can
   swallow the next table; `?TheShellHookNames` below).
5. **Every slot literal is either unpinned, or pinned at the address that slot
   points at.** Pins are then appended for the rest, at the slot's own target.
6. `add_data_match.py '<mangled>' <VA> --va --size <extent> ...` and then
   `./build.sh <the TU>`.

`game/GameEngine/Source/Common/EnumNameTables.cpp` is this lane's data-only TU.
It now owns 28 rows: 2 from the previous batch and 26 landed today across four
commits, 513 new `??_C@` pins, each table verified byte-equal with its
relocations on target.

## Census (measured after this session's five landing commits)

99 dir32 data names had no owning row and a string-pointer run at their VA.
**30 of them are now owned** by `EnumNameTables.cpp` (32 rows: 4 from the two
previous batches plus 26 landed today), 513 new `??_C@` pins, every one
byte-equal with its relocations on target. 69 remain, and of those:

* **23 are aliases** -- the VA is already in another name's row (class A),
* **33 carry a suffix that contradicts the bytes** (class B),
* **10 are pointer-typed and merely unlanded** (classes C..E, listed below),
* the rest of the ~1500 unowned data names are scalars, structs and numeric
  arrays, which this recipe does not touch.

### Class A (23): the VA is already owned by a different name

| dir32 name | VA | owned by |
|---|---|---|
| `?ModelConditionNames@@3QBQBDB` | 0x012A6918 | `?Rva00EA6918ModelConditionNames@@3PAPBDA` (1220 B, incl. final NULL) |
| `?g_bfmeTokA450@@3QBDB` | 0x012A6918 | same row |
| `?g_012AC510@@3QBQBDB` | 0x012AC510 | `?ThingClassNames012AC510@@3QBQBDB` |
| `?TheRva001ECDC0Names@@3QBQBDB` | 0x012AD678 | `?TheWeaponSlotTypeNames@@3QBQBDB` |
| `?Rva00778000TimeOfDayNames@@3QBQBDB` | 0x012A9FE0 | `?TimeOfDayNames@@3PAPADA` |
| `?Rva012b4f5c@@3PAPBDA` | 0x012B4F5C | `?TheDrawableIconNames@@3PAPBDA` |
| `?g_bfmeTableDJc@@3PAHA`, `?g_bfmeTableEJ`, `?g_bfmeTableENa`, `?g_bfmeTableENb` | 0x012AD6B0, 0x012AA068, 0x012A6670, 0x012A8D40 | the four tables landed today -- the `PAHA` spellings are wrong, the bytes are string pointers |
| `?g_bfmeTableDJb@@3HA` and `?g_bfmeTableDJb@@3PAHA` | 0x012A68D8 | one VA, two dir32 names |
| `?rva0010f820Maps@@3PBDB` / `?rva0010e580MapsPrefix@@3PBDB` (and 5 more) | 0x012ABFC0.. | `?PORTABLE_MAPS@@3PBDB` / `?PORTABLE_USER_MAPS@@3PBDB` |
| `?g_Rva012C839C..AC@@3PBDB` (5) | 0x012C839C.. | `___category_name` |

Also inside a bigger table: `?ShakeIntensities@@3PAPBDA` is Surfaces+12
(0x012B3E40 inside the run starting 0x012B3E34), and `?t2_mask_table@@3QBIB`
at 0x0112EC4C is `?_S_classic_table@?$ctype@D@_STL@@0QBW4mask@ctype_base@2@B`+4.

A row is refused with `0x... already owned by line N; one owner per address`.
That refusal is correct: retail has one symbol there, and our two spellings are
a *naming* problem for the readers, not a second datum. Fix the reader's
declaration, do not add a row.

### Class B (33): the bytes are string pointers, the name says otherwise

`HA` (4), `DA` (3), `IA` (2), `PAHA` (2) and `PBDB` (22) names whose retail bytes
are a run of string pointers. The `PBDB` ones are `const char[]` claims on tables like
`?Rva012B8044Image@@3PBDB` (0x012B8044), `?g_bfmeOnlineProfileImageA..D`,
`?bfmeOnlineHookName@@3PBDB` (0x012B3DE4) and `?g_onlineHomeGadgetsImage`;
the `PAHA`/`HA`/`IA` ones are the `?g_bfmeTable*` / `?g_Va*` / `?g_rva004C84C0_*`
placeholders. A row for these would have to be spelled with the wrong mangling
to keep dir32's name, so it would assert a false identity. They need a rename
first (21 of them are address-derived placeholders that nobody references).

### Class C: the extent is not the longest pointer run

`?TheShellHookNames@@3PAPBDA` (0x012B3DC0) reads as **38** consecutive string
pointers, but the 29th onward is `Surfaces`' vocabulary (`Ground`, `Air`,
`Ground or Air`, `Subtle`, ..., `Cine_Insane`): `?Surfaces@@3PAPBDA` starts at
0x012B3E34, slot 29, and `?bfmeOnlineHookName@@3PBDB` at 0x012B3DE4 is slot 9.
The shell-hook table is **29 slots** (ShellMainMenuCampaignPushed ..
ShellLANEnteredFromGame), ending where Surfaces begins. Landing the 38-slot run
would have taken nine slots of another table -- the only reason it was caught is
step 4 above. Nothing in this lane landed it.

### Class D: the tree already holds a *different* array under the same name

* `GameLOD.cpp:91` defines `static const char *StaticGameLODNames[]` =
  {Low, Medium, High, Custom}. Retail's `?StaticGameLODNames@@3PAPBDA`
  (0x012A73E4) is **17** names: VeryLow, Low, Medium, High, UltraHigh, Custom,
  VeryLow, Low, Medium, High, VeryHigh, Low, High, XX, P3, P4, K7. Same spelling,
  different table: the file's internal-linkage array has to be renamed before
  the external one can be defined, or the two identities stay entangled.
* `GameWindowManagerScript.cpp` already spells all **16** `WindowStyleNames`
  (PUSHBUTTON .. COMBOBOX) and they *are* retail's 16 at 0x012B5A68, followed by
  the NULL that file also writes -- 68 bytes that are simply unowned. A data
  row against that file (not this TU) is the cheapest remaining win in the lane.
  The same file's `WindowStatusNames` has 26 names; retail has **29** -- the
  missing ones are `WIN_STATUS_CIRCULAR`, `WIN_STATUS_AVAIL_FLAG`,
  `WIN_STATUS_BLOCK_INPUT` -- so that row is refused until the three are added.

### Class E: literals this lane's generator cannot spell yet

`?g_bfmeTableSWA@@3PAPAXA` (0x012C6FB8, 27 slots) points at the stlport
assertion messages, which carry embedded newlines and `?`. `land.py` escapes
`\ " \n \t \r` and non-ASCII now, but that table has never been compiled and
byte-verified, so it is deferred rather than assumed.

## Correction: there is no "duplicate-literal pin wall"

The previous handoff recorded that name tables whose literal retail duplicated
(`RANGE`, `NONE`, and all seven of `?Rva012BB88CAnimModeNames`) could not be
verified because the compiler pools one `??_C@` per content. **That was a units
error, and it is wrong.** `symbols.csv` stores `??_C@` pins as **RVAs** while a
table slot holds a **VA**; comparing the two directly reports a mismatch for
every literal and looks like duplication. Normalising (`address >= SizeOfImage
0x1016000` means VA, subtract 0x400000; below it, already an RVA -- both
spellings agree with the image) shows `RANGE` is pinned at RVA 0x00C7511C =
VA 0x0107511C, which is exactly the slot `?TheWeaponBonusFieldNames` holds, and
`NONE` likewise at VA 0x010736D8. All three tables landed today byte-equal. Do
not spend another pass on the "pin wall"; it does not exist.

## The `.data` virtual tail still matters

`.data` is RVA 0x00EA5000, raw 0x00049000, so raw bytes end at VA 0x00EEE000;
0x00EEE000..0x00F58000 is loader-zero. `reloc_ledger.Image().read()` zero-pads
correctly and every reader in this lane must use it (this is what produced the
fabricated float constants at 0x01306978 in an earlier pass).

## What is left for the next agent

1. `?WindowStyleNames@@3PAPBDA` 0x012B5A68, 68 B, row against
   `GameWindowManagerScript.cpp` (already spelled there; add the NULL slot).
2. `?WindowStatusNames@@3PAPBDA` 0x012B59F0, 30 slots / 120 B once the three
   missing `WIN_STATUS_*` names are added to that file.
3. `?g_bfmeTableSWA@@3PAPAXA` 0x012C6FB8, 27 slots, once escapes are proven.
4. `?TheShellHookNames@@3PAPBDA` 0x012B3DC0, **29** slots -- and note the three
   files that `#define TheShellHookNames TheShellHookNamesZHDeclaration`
   (MainMenuUtils.cpp:52, Scripts.cpp:95, MainMenu.cpp:64) reference a
   different mangling than dir32's name, so those readers need aligning too.
5. `?StaticGameLODNames@@3PAPBDA` 0x012A73E4, 17 slots, blocked on class D.
6. The 33 class-B names need renames before any row can exist for them.
7. Seven `PAXA` names whose bytes are string pointers (`?g_bfmeSinkSTA@@3PAXA`
   0x012C6FBC, 26 slots, and the six `?g_rva004C84C0_*` placeholders) are a
   pointer type that can legally hold a string address, but `void *[]` is the
   only spelling this lane proved; they need their own probe first.

One hazard worth repeating: `gen.py` escapes a control byte as `\xNN`, and in
MSVC a literal `\x` consumes *all* following hex digits, so `\x0a` followed by
`'1'` is one character, not two. None of the tables landed today needed a `\xNN`
escape (checked before compiling), so the generator must gain a `""` separator
before it is used on a table that does.
