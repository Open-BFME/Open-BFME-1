# Lane H wave 9 — engine-size families are capped by the extent rule and by assert paths

Date: 2026-12-10. Model: deepseek-v4-1-flash-1017. Sources owned:
`coord2d.cpp`, `coord3d.cpp`, `region.cpp`, `icoord.cpp`, `color.cpp`,
`Xfer.cpp`, `fx_particle_system.cpp`, `game_client_random_variable.cpp`
(`Matrix4D` excluded, another lane).

## What this lane landed

Sixteen engine-profile rows, all over `fx_particle_system.cpp` (the commit
subjects carry the exact decorated names and RVAs): the ModuleTemplate default
and copy constructors, the `CategoryModuleInfo<7>` and `CategoryModuleInfo<10>`
constructor pairs, the `CategoryModuleTemplate<10>` and
`CategoryModuleTemplateBase<7|10>` constructor pairs, `getName`,
`getTextureFilename`, `setTextureFilename` and `Snapshot`'s default
constructor. Each one byte-compares under
`engine-size` and each extent ends in RET or a tail JMP followed by INT3.

## Why the other 363 pool members are not landable

Measured, not inferred: the image has 1321 non-forwarder exports. Joining them
with the game ledger leaves 351 open names over the eight owned sources; adding
every name those translation units define raises the pool to 379. Compiling each
owned TU under `engine-size` and taking the object's own body length shows that
**only 24 of the 379 have an INT3 byte immediately after the body**. That is the
binding constraint: `target_verify._extent` requires the byte after the verified
extent to be `0xCC`, and the editor's linker packs the engine text densely, so
most bodies are immediately followed by the next function's first instruction.

Two independent causes explain the remaining rows.

### 1. The editor keeps assertion paths the game release drops

The `engine-size` profile compiles with assertions live. A representative body,
`?normalize@Coord2D@@QAEXXZ` at 0x00015F55, is 144 bytes in the editor against
60 in the game, and its header is a debug-check preamble:

    56              push esi
    8b f1           mov  esi, ecx
    e8 .. .. .. ..  call 0x0000674E
    84 c0           test al, al
    75 56           jne  after-assert
    6a 00           push 0
    e8 .. .. .. ..  call 0x0012E0E0
    ...
    8b 0d 08 65 44 01   mov ecx, dword [0x01046508]
    ...                 virtual call [eax+0x60], then [eax+0x64] with
                        (file string, line, message string)

Every such body therefore differs in extent and in bytes from our assert-free
release reconstructions (which are what the game target verifies). It cannot be
reconciled from one source file: the two rows over the same symbol want two
different bodies.

This blocks 29 `coord2d.cpp`, 37 `coord3d.cpp`, 18 `region.cpp`, 4 `icoord.cpp`
and 3 `game_client_random_variable.cpp` open names. The same three symbols -
`0x0000674E`, `0x0012E0E0` and the debug singleton `0x01046508` - have no
export, no import thunk and no ledger row, so even a byte-exact reconstruction
of the assert-carrying variant would stop at `_relocate`'s identity contract.
That is exactly the gap Lane A's wave-9 note records for the editor files
(`20261208-laneA-view-family-blockers.md`), reached here from the engine side.

### 2. Four Xfer bodies differ from the game by two bytes each

`??8Xfer@@UAEAAV0@AAURegion3D@@@Z` (0x0007B9D10), `...AAUIRegion3D@@@Z`
(0x0007B9D60), `...AAURegion2D@@@Z` (0x0007B9E10) and `...AAUIRegion2D@@@Z`
(0x0007B9E60) all measure 65 bytes with INT3 after, and all four fail with
`relocated bytes differ at offsets [26, 35]`. The editor reuses one pointer
local across the two `XferEnum` calls (`mov edi, [esp+0xC]` then `add edi, 0xC`
before the second), while our source's `XferEnum(0, &v.x_max, 12)` recomputes
the address. The same source reproduces the game row byte-exactly, so changing
it would break that row. Blocked by the shared-source rule, not by evidence.

Similarly `?SetXAxis@Coord3D@@QAEAAV1@XZ` (0x00019803, 17 B) and
`?combine@RealRange@@QAEXAAU1@@Z` (0x0001DCFD, 49 B) mismatch inside the body.

## The two rows that need one data row each

`?SetMinVect@Coord2D@@QAEAAV1@XZ` (0x00017527, 14 B) and
`?SetMaxVect@Coord2D@@QAEAAV1@XZ` (0x00017538, 14 B) fail on nothing but the
absolute operand that loads the float constant, and the numbers are settled:

| row | body | HIGHLOW witness | datum RVA | bytes | object symbol |
| --- | --- | --- | --- | --- | --- |
| `?SetMinVect@Coord2D` | 0x17527 | 0x17529 | 0x00CDC604 | `ff ff 7f ff` | `__real@ff7fffff` |
| `?SetMaxVect@Coord2D` | 0x17538 | 0x1753A | 0x00CDC608 | `ff ff 7f 7f` | `__real@7f7fffff` |

Both datums sit in `.rdata`, and both constants are `+/-FLT_MAX`. The rows were
not added here because this lane has no writer for
`targets/worldbuilder/reverse/data.csv`; `add_data_match.py` only appends to the
game ledger. Give that ledger a writer (or its own `add_data_match` path) and
these two land in one command each.

## The largest untouched engine-size vein, and why it is closed

`game/GameEngine/Source/GameClient/System/FXParticleSystem/` holds one-function
split TUs (`*Thunk.cpp`, `*VectorDeletingDestructor.cpp`, ...) and
`fx_particle_system_bulk.cpp`, which alone has 350 open exported+matched names.
`WWLib/unicode_string.cpp` (11) and `WWLib/ascii_string.cpp` (2) are the same
story. All of them carry non-include `// cl:` flags - `/DNDEBUG /MD /EHsc` - and
`target_verify._compile` refuses those outright with "target profiles own
compiler settings; move non-include // cl flags into a profile". A profile
change would invalidate every landed engine row, so it is not a lane-level
decision.

Note that substituting the parent TU does not work either: for the four
`CategoryModuleTemplate` symbols those split files define,
`fx_particle_system.cpp` defines a *smaller* variant (18/21/23/31 B against the
editor's 24/24/31/52 B), so the parent object cannot stand in for the split one.

## Reproducing the survey

The scratch drivers were untracked and are gone with `build/`; the method is
three steps and cheap to repeat:

1. join the non-forwarder exports (name -> `follow_ilt(entry)`) with the game
   ledger's `matched` rows for the owned sources;
2. compile each owned TU under `engine-size` and take `_object_body`'s length,
   then test `read_rva(body + length, 1) == b'\xCC'`;
3. `worldbuilder.py probe` the survivors - a pass is a landable row.
