# Carved anonymous lane — queue exhausted, and why (2026-12-06)

A lane-3 session spent its budget re-deriving the carved queue instead of landing
bodies. This records the measurement so no later session repeats it. Nothing here
is a proof of identity; it is a map of open and closed evidence.

## 1. `carve_unclaimed.py` serves 7 rows, none landable

`python3 tools/carve_unclaimed.py --summary` reports 7 candidates / 10,776 bytes
over 83,910 uncovered gaps. `0x00394260` dropped out when
`?startNewGame@GameLogic@@QAEX_N@Z` (7643 B) landed, so a regenerated
`carved.csv` legitimately shrinks.

| rva | size | verdict |
| --- | --- | --- |
| 0x0007AC77 | 131 | not a function — post-try tail of `GameEngine::init`, 4 verdicts (frame-sharing fragment; one jmp from init, the other path falls through 0x0007AC72) |
| 0x00C2C9B7 | 11 | `Unwind@0102c9b7`, jmp-tail stub with 0 callers — SEH unwind data, `$L` territory, not a body |
| 0x00165D50 | 2333 | 25 verdicts, best 10 diffs at `+0x376` (retail loads `GlobalData+0xB24` and `imuls [eax+0x88]`, we load boxes first) |
| 0x00289E50 | 806 | 32 verdicts, best 0.9926 with 6 diffs: retail keeps the sleep time in ESI and the inlined dtor payload in EDI, allocation priority not live range |
| 0x002BB170 | 1261 | 46 verdicts, best 0.98; retail keeps `pos` in EBP / `them` in EDI, disp8 encodings explain most of the 16 B residue |
| 0x0068C400 | 2248 | 374 verdicts, best 0.51; `nothrow` compare rotates callee-saved allocation body-wide |
| 0x00778590 | 3986 | 22 verdicts, best 0.943; AsciiString compare is a third unreproduced shape |

## 2. Two evidence classes nobody had measured: both produce nothing new

`carve_unclaimed.py` proves starts only from direct REL32 call/jump targets and
Ghidra entries. The two remaining positive classes in a linked image are code
addresses stored as pointers in a data section (vtable slots, callback tables)
and code addresses materialised as immediates (`push offset fn`,
`mov reg, offset fn`). Both were scanned against the current ledger:

- pointer runs of >= 3 consecutive 4-aligned dwords into `.text`, in `.rdata`,
  `.data`, `.idata`: 46,900 distinct targets, 2,062 inside uncovered gaps, 22
  whose first byte is not `0xCC`, 3 that pass `BoundaryValidator.check_start`,
  `carve_unclaimed._end_for` and the conditional-escape check:
  `0x0092E4B0` (984 B), `0x009F6F58` (24 B), `0x00A3BA78` (28 B).
- `push imm32` / `mov r32, imm32` whose immediate lands in `.text`: 0 targets
  inside an uncovered gap. Every `offset` operand already names a ledged address.

The three survivors are not new work either:

- `0x009F6F58` is a run of four 6-byte `jmp dword ptr [__imp_...]` import thunks
  (`__imp__bfmeUseDWL@4` is the fourth). Linker-generated, no C++ body.
- `0x00A3BA78` is `??_GCCodecYUV@D3DXTex` (28 B: call `??1CCodecYUV`, test
  `[esp+8]` bit 0, call `??3`, `ret 4`). It sits in the vendored d3dx9 window,
  which `add_match.py` treats as paused.
- `0x0092E4B0` is `?Render@MeshClass@@UAEXAAVRenderInfoClass@@@Z` under a rowless
  bank: `re_attempts.log` line 52801 records five verdicts, best 0.968 with 9
  structural blocks, blocked on x87 order (retail spills `ext.X`/`ext.Y` after
  `Subtract` and keeps Z on the FPU). Boundary re-proved here: gap
  `0x0092E4AE..0x0092E890`, two pad bytes, previous row `??_GMeshClass` at
  `0x0092E490+30`, next row `Render_Material_Pass` at `0x0092E890+1315`,
  terminal `ret 4` at `+0x3D5` followed by `int3`. Its only data reference is a
  dword at `.rdata` 0xD3C3C0 inside a 3-entry thunk table (`0x92E4B0`,
  `?j_00037885`, `?j_0000B177`), so the pointer is not a vtable slot; the vtable
  slot claim comes from `0x0113C390` slot 12 in the earlier verdict, not from
  this table.

## 3. The convert lane is exhausted too

`python3 tools/list_naked_candidates.py game --ranked` draws from 40 candidates:
359 rows excluded as already matched, 95 as already no-match, 10 refused for
ret/arity conflict. Every one of the 40 prints `deferred_attempts` between 2 and
42 — the picker itself reports "POOL EXHAUSTED: every candidate here has been
attempted before".

Two of the smallest are not bodies at all, only truncated ledger extents, so
their assigned size cannot match:

- `0x008B0B00` (50 B) and `0x008B0CF0` (49 B) are SEH-registered guard fragments
  whose `jle` (`+0x1C` and `+0x1B`) targets the instruction after the assigned
  `ret`, landing on a separate 433-byte dump row: `0x008B0B32` for the first and
  `0x008B0D21` for the second. Both continuations open with the same prologue
  (`push ebx/esi/edi`, `mov edi,[esp+0x20]`), so each pair is one ~483-byte
  function split across two rows, and C++ for the guard emits both halves.
- `0x0083D930` (122 B) is the hot prefix of a 2772-byte
  `money_get<wchar_t>::do_get`: its `je` at `+0x39` enters the continuation at
  `+0x7A`, exactly the row's end, and the body's real `ret 0x24` is at `+0xAD1`.

Those three need a boundary correction against the parent body before any C++
can be written; they are the only cheap-looking items left in that pool and they
are boundary work, not body work.

## 4. What is left for this lane

Nothing in the carved or convert pool can be landed without either

- beating an existing 0.94-0.99 bank (the four walls above), or
- correcting a truncated extent (`0x008B0B00`, `0x008B0CF0`, `0x0083D930`), or
- a donor port for `?Render@MeshClass` (BFME2 ledger has no body for its twin;
  the Zero Hour `GeneralsMD/.../WW3D2/mesh.cpp:660` `MeshClass::Render` lacks
  BFME 1's emissive test and `DX8SkinFVFCategoryContainer::Add_Visible_Skin`
  call, so it is a shape guide, not a port).

New carved rows can only appear when ledger rows shrink or a new vendor/source
row appears; the carver is deterministic, so re-running it after a landing is
the whole maintenance story.

## 5. Scan recipe, if the ledger changes

The two extra classes are cheap to re-derive; both reuse the carver's own
helpers, so they stay consistent with its boundary checks:

```python
import sys; sys.path.insert(0, "tools")
import build, carve_unclaimed as cu
from boundary_validator import BoundaryValidator

image = build.EXE.read_bytes()
sections = build.pe_sections(image)
text = next(s for s in sections if s["name"] == ".text")
lo, hi = text["rva"], text["rva"] + text["size"]                 # .text window
merged = cu.merge_ranges(cu.load_ledger(), lo, hi)
gaps = cu.uncovered_ranges(merged, lo, hi)                       # open bytes
sizes, names = cu.load_ghidra()
file_lo = text["raw_pointer"]
calls = cu._direct_rel_targets(image, file_lo, file_lo + text["size"], text["rva"])
instr = cu._decode_map(image, file_lo, file_lo + text["size"], text["rva"])
read = lambda r, n: image[build.rva_to_file_offset(sections, r):
                          build.rva_to_file_offset(sections, r) + n]
validator = BoundaryValidator(read, sizes)
```

Then collect 4-aligned dwords in non-`.text` sections that equal
`0x400000 + rva`, keep those inside a run of >= 3 such dwords, keep targets in a
gap whose first byte is not `0xCC`, and run each through
`validator.check_start`, `cu._end_for`, `cu._conditional_escapes` and
`validator.check_end`. The immediate class uses the same `instr` map: an
instruction's first operand of type `IMM` whose value is in `[lo, hi)`.
