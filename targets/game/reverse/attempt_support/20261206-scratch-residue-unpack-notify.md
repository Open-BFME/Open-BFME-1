# Scratch-residue probes (2026-12-06)

Fresh `tools/probe.py` measurements. Banks were not replaced: none of the
spellings beat the stashed body. Flags are each file's `// cl:` line unless
noted. Toolchain: VC7.1 via Wine.

## 0x00376590 `?unpack@CastleBehavior@@QAEX_N@Z` — 4 bytes, stable

Bank `targets/game/reverse/attempts/0x00376590.cpp`: 1104/1104, 57 relocs,
4 non-reloc bytes at +0x30F. Second member loop only. Retail loads the
static `CastleMemberBehavior` key into ECX and `m_castleID0A0` into EDX;
the bank swaps those two registers. The following `getID` store already
matches (`mov ecx,[esi+8]` / `mov edx,[ecx+0x74]`).

Inert (still 4 diffs, same site): dropping the volatile on the castle-id
store, a named `Int castleID`, a `NameKeyType` copy of the static key, an
`Int*` to the field, `/G5`, `/G6`, `/Ob1`. `tools/rotation_sweep.py`: 43
toggles, best still 4 (six did not compile). Copying `m_castleID0A0` into a
local for the third payload call, or moving the volatile owner pointer
ahead of the store, shrinks the body to 1102 or 1105 and breaks the early
branch (first diff +0x27). `/G7` and `/Oy-` reshape the whole function.

## 0x00693EC0 `?notify@Gen0002857EOwner@@QAEXPAVGen0002857E@@@Z` — 6 bytes

Bank `targets/game/reverse/attempts/0x00693ec0.cpp`: 191/191, 11 relocs,
6 non-reloc bytes at +0x61. Retail overwrites the object pointer
(`mov edi,[edi+0x38]` then `push edi`, then `lea eax` / `lea ecx`). The
bank keeps the pointer and uses the next scratch (`mov eax,[edi+0x38]`,
`lea ecx`, `lea edx`).

`rotation_sweep.py`: 5 toggles, none under 6. Named stamp/name locals are
worse (16 or 224 bytes). Assigning the stamp back through the pointer
(`key((unsigned)(self = (Gen0002857E *)self->m_stamp), self->m_name)`) does
emit `mov reg,[reg+0x38]`, but it swaps `this` and the parameter (this in
EDI, object in ESI) and lands at 10 diffs from +0x1C. A local `item` copy
with the same assignment is the same 10.

## 0x003664A0 army-collection handle — 7-byte address fold

Bank `targets/game/reverse/attempts/0x003664a0.cpp`: 222/222, 5 relocs,
7 non-reloc bytes at +0x6B. After the self-assign call, retail reloads
begin and does `lea eax,[edi+ecx]` / `mov ecx,[eax+0x20]`. The bank folds
that to `mov ecx,[eax+edi+0x20]` / `add eax,edi`. A char* walk, a void*
cast, a pointer-to-member, and a snapshotted `entries[i]` read all stay at
7 or grow the body. Do not repeat those spellings.

## Stale header scores (re-probe, no new spelling)

- `0x00370DE0` `onTriggerEntered`: header 0.977, probe 543/541, 297
  non-reloc bytes, first at +4 (EDI/ESI prologue swap).
- `0x003DAE40` `expandLinkedCells`: header 0.971, probe 629/633, 525
  non-reloc bytes, first at +3 (saved-register order).
