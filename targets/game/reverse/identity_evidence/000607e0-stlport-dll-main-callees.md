# STLport dll_main.cpp callees outside the library block

Scope: the small shared bodies that `game/Libraries/Source/STLport/src/dll_main.cpp`
(STLport 4.6 `src/dll_main.cpp`, unmodified) calls, which retail keeps outside the
library block 0x0082AD50..0x00850600 and the ledger held under placeholder names.

## BFME 1 target evidence

For each name below, bodies of the compiled `dll_main.obj` that equal retail byte for
byte outside their relocations (at the ledger address of the same symbol, or at the
address fixed by order between verified neighbours) carry a REL32 relocation against
that symbol. Retail's displacement at the same offset reaches the incremental-link
thunk listed, whose `jmp` lands on the body listed. Retail was linked without COMDAT
folding, so one body has one identity: the body a matched caller reaches under a
name is that name.

| symbol | body | thunk | call sites | example call sites |
|---|---|---|---|---|
| `??2@YAPAXIPAX@Z` | 0x000607E0 | 0x00030940 | 15 | 0x0082BBFC, 0x0082BC7C, 0x0082BCDE |
| `?__stl_new@_STL@@YAPAXI@Z` | 0x00060800 | 0x00037C54 | 7 | 0x0082ECED, 0x0082EE4D, 0x0082F36C |
| `?__stl_delete@_STL@@YAXPAX@Z` | 0x00060810 | 0x0002AB35 | 4 | 0x0082EA5D, 0x0082EE02, 0x0082EF62 |
| `?_Destroy@_STL@@YAXPAD0@Z` | 0x000A30C0 | 0x000159D8 | 4 | 0x0082FE11, 0x0082FFF5, 0x008303C2 |
| `?uninitialized_copy@_STL@@YAPADPBD0PAD@Z` | 0x000A3100 | 0x0000E8AE | 2 | 0x00830540, 0x00830688 |
| `??$uninitialized_copy@PADPAD@_STL@@YAPADPAD00@Z` | 0x000A3FF0 | 0x00038EAB | 16 | 0x0082FC1F, 0x0082FCE2, 0x0082FDA6 |
| `?_M_clear@?$vector@PAXV?$allocator@PAX@_STL@@@_STL@@IAEXXZ` | 0x00066D50 | 0x00028006 | 2 | 0x0082F527, 0x0082F898 |

Every call site of a symbol reaches one body; none reaches two.

The row for each body is verified by `tools/build.py` against the `dll_main.cpp`
object's own definition of the symbol, so the bytes come from the upstream text.

## Carried from the donor

Source text and compiler flags: BFME2-Rebuild `vendor/stlport-4.6/src` at d4b755ce.
No address, size or name is taken from the donor ledger.

## Not established

`??$uninitialized_copy@PADPAD@_STL@@YAPADPAD00@Z` (0x000A3FF0: the `dll_main.cpp` body does
not reproduce retail's bytes), `?_M_clear@?$vector@PAX...` (0x00066D50),
`??$find_if@PBDU?$_Eq_char_bound...` and `?_Message@?$__stl_debug_engine@_N@_STL@@SAXPBDZZ`
are not covered here.

`?_M_throw_length_error@?$_String_base@DV?$allocator@D@_STL@@@_STL@@QBEXXZ` is reached by
ten such call sites through thunk 0x00042DC0 at 0x000A34E0, where retail has one `ret`.
The `dll_main.cpp` object's own copy is not that body (24 bytes); 151 game objects built
with the game's STLport configuration emit the symbol as one `ret`. The row keeps its
generated name `?m@Gen_000a34e0@@QAEXXZ` for now: three fragments reach it by that name
from inline assembly.

`?length@?$char_traits@D@_STL@@SAIPBD@Z` is reached through thunk 0x00006B9A at 0x000A30D0
and the `dll_main.cpp` body reproduces it, but the row keeps the name
`?stringLength@@YAHPBD@Z`: the same three fragments call it by that name from inline
assembly, which cannot spell the template member.
