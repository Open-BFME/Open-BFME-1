# Lane B wave 9 — the doc/view families, and the editor-divergent math path

Date: 2026-12-08. Model: `deepseek-v4-1-flash-1017`. Files owned:
`worldbuilder/WorldBuilderDoc.cpp`, `worldbuilder/WorldBuilderView.cpp`,
`worldbuilder/MainFrm.cpp`, `worldbuilder/WBFrameWnd.cpp`, `worldbuilder/wbview.cpp`,
`worldbuilder/Libraries/Source/Math/*`.

## Every open candidate in these files is blocked on callee identity

`_relocate` (kind 20) accepts a call target only when it is an image export, an IAT
thunk with a matching import, or a landed ledger row. Each open candidate here needs
at least one callee that is none of the three, measured with a per-candidate
relocation classifier over the packet body:

| candidate | RVA | bytes | unresolved callees |
| --- | --- | --- | --- |
| `CWorldBuilderDoc::OnViewReloadtextures` | 0x000F9CA1 | 56 | 0x28F430, 0x750E→0xE6167, 0x570E→0xF9212 |
| `CWorldBuilderDoc::OnTsCanonical` | 0x000FAAFC | 343 | 0x7E1FF8, 0xEB49D, 0xEDBFE, 0x2D448, 0xF8D20, 0x12E0E0 |
| `CWorldBuilderDoc::OnTsRemap` | 0x000FACA8 | 325 | same family with 0xF11F5 in place of 0xEDBFE |
| `CWorldBuilderDoc::OnRemoveclifftexmapping` | 0x000F9E56 | 350 | 0x7E1FF8, 0xEB49D, 0xF0D1F, 0xF9212, 0x2D448, 0xF8D20, 0x12E0E0 |
| `CWorldBuilderDoc::OnViewHome` | 0x0010090C | 309 | 0x7E1FF8, 0x366A3D, 0x366602, 0x371FF3, 0x1FB97, 0x37185B, 0xF8FB6, 0xFAE55 |
| `CWorldBuilderDoc::OnFileResize` | 0x000FB2DE | 1714 | 57 relocation sites, all unexported internals |
| `WbView::OnShowNames` / `OnShowTerrain` / `OnViewShowObjects` | 0xD164E / 0xD16BA / 0xD1321 | 87 / 87 / 95 | 0xFAE3E |
| `WbView::OnEditDelete` | 0x000D11DE | 186 | 0x7E1FF8, 0x936A1, 0x127BD0, 0x2E1E7, 0xF8D20, 0x12E0E0 |
| `WbView::OnObjectpropertiesReflectsinmirror` | 0x000D1557 | 198 | 0x7E1FF8, 0xD1583, 0x127BD0, 0x2DA52, 0xF8D20, 0x12E0E0 |
| `WbView::OnValidationFixTeams` | 0x000D26DA | 1493 | 58 sites, same family |
| `Coord2D::Negate` | 0x00017030 | 116 | 0x15DF3, 0x12E0E0 |

0x12E0E0 is the editor's assert/beep helper, 0x7E1FF8 the SEH frame helper,
0xF9212 `CWorldBuilderDoc::updateHeightMap`, 0xE6167
`WorldHeightMapEdit::reloadTextures`, 0x28F430 `WW3D::_Invalidate_Textures`,
0xFAE3E the WbView helper the three 2D toggles call. None has an export, an import
or a metadata start, so `candidates.json` cannot inventory it and no row can exist
for it. Same conclusion as `20261208-laneA-view-family-blockers.md`: the unblock is
a verifier path for independently witnessed unexported callees, not a different
body. Do not retry these from a different source shape.

## The path that did work: editor-divergent math sources

The editor's engine code keeps the x87 immediate shape where the game's source uses
integer aliases, so four `Coord3D` setters are byte-matching only as editor code:

| row | RVA | bytes | editor shape | game source shape |
| --- | --- | --- | --- | --- |
| `SetXAxis` | 0x00019803 | 17 | `fld1`/`fldz` stores | `and`/integer constant stores |
| `SetZero` | 0x0001986C | 17 | three `fldz` stores, z first | integer aliases, [2]/[1]/[0] |
| `SetMinVect` | 0x00019842 | 17 | one `fld` of 0x00CDC604, `fst/fst/fstp` | three integer constant stores |
| `SetMaxVect` | 0x00019857 | 17 | one `fld` of 0x00CDC608, `fst/fst/fstp` | three integer constant stores |

They live in `worldbuilder/Libraries/Source/Math/MathCoord3D.cpp`, which also carries
the two new data rows `__real@ff7fffff` (0x00CDC604) and `__real@7f7fffff`
(0x00CDC608), each witnessed by the operand site inside its own body (0x00019844 and
0x00019859). One TU per family grows by one definition per commit: `_check_definitions`
requires every authored definition to be a claimed row, so a narrow editor TU is the
only shape that lands incrementally.

## The gate rules behind the rest of the engine pool

Covered in more detail by `20261210-laneH-wave9-engine-families.md`, and worth
restating because it decides every remaining engine row: over all 1,321 code exports,
the binding constraints are

* `_extent` requires the byte after the body to be 0xCC (`read_rva(rva + len, 1)`), and
  the editor's linker packs the text section, so most bodies are followed immediately
  by the next function's first instruction. Measured example: `?getParticleType@ParticleSystemTemplate`
  at 0x000352F2 is 4 bytes, object `8b410cc3` equals retail exactly, next byte 0x56.
* `_compile` refuses any non-`-I` flag on a source's `// cl:` line, so the `string/`,
  `memorypool/`, `debug/` and `taintmanager/` sources never compile for this target.

## Leads handed over (lane H owns these sources)

1. `Xfer`'s `operator>>` family: ten 45-byte bodies (`??8Xfer@@UAEAAV0@AAVCoord2D@@@Z`
   0x7B9DB0 and siblings, `??8Xfer@@UAEAAV0@AAUCoord3DBase@@@Z` 0x7B9CB0) resolve every
   relocation and differ uniformly at offsets 21-39: retail loads the parameter into
   `eax` and the vtable into `edx` once (`8b442408 8b16 6a08 50 6a00 8bce ff92 94000000`)
   where the game source reloads both per call. One source-shape fix likely lands ten.
2. The integer-coordinate default constructors (`??0ICoord3D@@QAE@XZ` 0x1B050 32 B,
   `??0IRegion3D@@QAE@XZ` 0x1BBB5 24 B, `??0Region2D@@QAE@XZ` 0x1A380 44 B,
   `??0Coord2D@@QAE@XZ` 0x15E3E 20 B) are byte-clean leaves that load a shared .rdata
   dword into every field: 0x00CFE3B0 (473 HIGHLOW sites, contents `cffe55ed`) and
   0x00CFE3B8 (14,116 sites, contents `43a2f4c6`). Those contents are not the zeros a
   default constructor implies, so the two datums need their own identity work before
   any data row is recorded; do not name them as a float or int zero.

Diagnostics used here, all in the ignored `build/`: `dis_wb.py` (RVA disassembly with
ledger, import and export labels), `wb_relocs.py` (per-candidate relocation class),
`wb_leaf.py` (boundary-clean unlanded exports), `wb_sweep.py` (the whole-image export
sweep).
