# Lane A wave 9 — the view family is blocked on identities, not bodies

Date: 2026-12-08. Model: deepseek-v4-1-flash-1017. Files owned: `worldbuilder/wbview3d.cpp`,
`worldbuilder/wbview.cpp`.

## Finding

Every one of the 23 open candidates in those two files has a byte-exact
reconstruction within reach, and every one of them stops at the same verifier
rule: `_relocate` accepts a `call` relocation only when the callee is an image
export, an IAT thunk with a matching import, or a **landed ledger row**
(`tools/target_verify.py`, kind 20). The editor's own helper functions are none
of the three: they are plain C++ member functions with no export, no import and
no metadata start, so `candidates.json` never inventories them and no row can be
created for them. `docs/worldbuilder.md` calls this the dependency lane's next
target ("support for independently witnessed unexported callees"); it does not
exist yet.

Measured, not inferred: the reconstruction of `?OnViewShowModels@WbView3d@@IAEXXZ`
(0x000DC0D0, 69 bytes) compiles to exactly 69 bytes that decode and compare with
retail, and `worldbuilder.py probe` then fails with

    ?resetRenderObjects@WbView3d@@IAEXXZ: unresolved target callee at RVA 0x5ca9;
    add independently verified identity

Nothing else differs — no extent, branch, literal, data or compiler-shape doubt
remains. The banked stash is the whole `wbview3d.cpp` at that point
(`attempts/00dc0d0-*.cpp`), so a future verifier with a callee-identity path
reproduces it in one command.

## The exact unresolved dependencies

ILT entry → body, from the image's initial incremental-link table.

| candidate | RVA | bytes | unresolved identity |
| --- | --- | --- | --- |
| `WbView3d::OnViewShowModels` | 0xDC0D0 | 69 | `resetRenderObjects` 0x5CA9→0xDB52A |
| `WbView3d::OnViewGarrisoned` | 0xDC292 | 69 | same |
| `WbView3d::OnViewBoundingBoxes` | 0xDC126 | 73 | same |
| `WbView3d::OnViewSightRanges` | 0xDC181 | 73 | same |
| `WbView3d::OnViewWeaponRanges` | 0xDC1DC | 73 | same |
| `WbView3d::OnHighlightTestArt` | 0xDC237 | 73 | same |
| `WbView3d::OnEditMapSettings` | 0xDBFFA | 87 | `resetRenderObjects`, `MapSettings` ctor 0x8021E, SEH helper 0x7E1FF8 |
| `WbView3d::OnEditShadows` | 0xDC066 | 85 | `resetRenderObjects`, `OnViewShowshadows` 0xDBF14 (also open here), `ShadowOptions` ctor 0xB46E1, 0x7E1FF8 |
| `WbView3d::OnEditSelectmacrotexture` | 0xD8446 | 71 | `SelectMacrotexture` ctor 0xB3F38, dtor 0xB3FFF, 0x7E1FF8 |
| `WbView3d::OnViewShowSoundCircles` | 0xD849E | 71 | 0xB3A1F, 0xB3ACE, 0x7E1FF8 |
| `WbView3d::OnViewShowshadows` | 0xDBF14 | 184 | `WW3D::Get_Device_Resolution` 0x28EBC0→0x2957A0, 0x15F197, `resetRenderObjects`, data 0x1453F14 |
| `WbView3d::OnViewShowtopdownview` | 0xD534B | 82 | `setFlattenHeights` 0xCC6D9 (on `this+0x16C`) |
| `WbView3d::OnViewPartialmapsize96x96` | 0xD58D9 | 120 | `updateHeightMapInView` body 0x15A559, indirect call through data 0x14872FC |
| `WbView3d::OnViewPartialmapsize160x160` | 0xD5A51 | 120 | same |
| `WbView3d::OnViewPartialmapsize192x192` | 0xD5993 | 120 | same |
| `WbView3d::OnViewPartialmapsize128x128` | 0xD5B0F | 120 | same |
| `WbView3d::OnViewShowSoftWater` | 0xD54F9 | 108 | `updateShorelineTiles` 0x1420B7 (data 0x1064B30/0x104AEC0 already rowed) |
| `WbView::OnShowNames` | 0xD164E | 87 | `WbView` helper 0xFAE3E, data 0x14872FC |
| `WbView::OnShowTerrain` | 0xD16BA | 87 | same |
| `WbView::OnViewShowObjects` | 0xD1321 | 95 | same |
| `WbView::OnEditDelete` | 0xD11DE | 186 | 0x7E1FF8, 0x936A1, 0x127BD0, 0x2E1E7, 0xF8D20, 0x12E0E0, data 0x141C8E4/0x1464AE4 |
| `WbView::OnObjectpropertiesReflectsinmirror` | 0xD1557 | 198 | 0x7E1FF8, 0x127BD0, 0x2DA52, 0xF8D20, 0x12E0E0, data 0x1464AE4/0x1446508 |
| `WbView::OnValidationFixTeams` | 0xD26DA | 1493 | 70 relocations; nothing here is landable until the family above is |

`0x7E1FF8` is a shared helper that raises an SEH frame (`push -1; push eax; mov
eax, fs:[0]`), entered from the head of every body that owns a function-local
static or a `try`. It appears in `resetRenderObjects` too, so it blocks whichever
body is tried first.

## What this lane landed instead

The editor links the engine statically, so the WorldBuilder ledger also counts
engine bodies whose C++ is already verified for the BFME 1 game target
(`docs/worldbuilder.md`: "an independently verified engine implementation may
reuse its `game/` source"). Sweeping the image's 1321 code exports for bodies
whose relocations all resolve, whose extent decodes completely and ends RET+INT3,
and which already have a `game/` implementation, produced 41 rows that verify in
the editor image today. 21 of them landed here (matrix4d.cpp, color.cpp,
coord2d.cpp, coord3d.cpp, icoord.cpp): 1514 verified bytes in 21 commits.

Still verified-now and unlanded when this note was written — each is a plain
`worldbuilder.py land --profile engine-size --evidence export` with the source
`game/GameEngine/Source/GameClient/System/FXParticleSystem/fx_particle_system.cpp`:

```
??0?$CategoryModuleTemplate@$0A@@FXParticleSystem@@QAE@ABV01@@Z     31 B 0x000360F5
??0?$CategoryModuleTemplateBase@$07@FXParticleSystem@@QAE@ABV01@@Z  25 B 0x00036CAA
??0?$CategoryModuleTemplateBase@$0A@@FXParticleSystem@@QAE@ABV01@@Z 25 B 0x00036017
??0?$CategoryModuleTemplate@$0A@@FXParticleSystem@@QAE@XZ           23 B 0x000360BB
??0?$CategoryModuleTemplateBase@$07@FXParticleSystem@@QAE@XZ        23 B 0x00036C70
??0?$CategoryModuleTemplateBase@$0A@@FXParticleSystem@@QAE@XZ       23 B 0x00035FDD
??0?$CategoryModuleInfo@$07@FXParticleSystem@@QAE@ABV01@@Z          11 B 0x00035165
??0?$CategoryModuleInfo@$0A@@FXParticleSystem@@QAE@ABV01@@Z         11 B 0x000351A8
??0ModuleTemplate@FXParticleSystem@@QAE@ABV01@@Z                    11 B 0x000350A9
??0?$CategoryModuleInfo@$07@FXParticleSystem@@QAE@XZ                 9 B 0x0003515A
??0?$CategoryModuleInfo@$0A@@FXParticleSystem@@QAE@XZ                9 B 0x0003519D
??0ModuleTemplate@FXParticleSystem@@QAE@XZ                           9 B 0x00035097
```

The rest of the 1321 exports split into: bodies that fail on a `// cl:` flag in
the game source that a target profile must own (StringBase.cpp and the
one-function string TUs — `game/Libraries/Source/string/*`), bodies whose editor
shape genuinely diverges from the game's (Trig wrappers 17 vs 10, most `Xfer::`
operators 44 vs 45, `Matrix4D::Matrix4D(Coord3D)` 105 vs 80), and bodies whose
absolute operands address unexported editor data.

## Rule to keep

Do not "fix" this by declaring a body that calls the helper anyway: `probe`
rejects it in one second and the rejected body must not stay in `worldbuilder/`.
The unblock is a verifier path for unexported callees with independent code
evidence (a caller's witnessed relocation set plus a decodable extent), not a
different body.

## Round 2 (same day, wave 9 re-dispatch of the same lane)

Model `deepseek-v4-1-flash-1017`; this round's lane is `worldbuilder/wbview3d.cpp`
alone. The finding above is unchanged: all 17 open candidates in that file still stop
at the callee-identity rule. What this round adds is the measurement that was missing,
and a tested successor lane.

**The body is shape-exact, not approximate.** `?OnViewShowModels@WbView3d@@IAEXXZ`
(0x000DC0D0, 69 B) compiled from the banked stash with `editor-size` yields a 69-byte
body with 5 relocations; copying every relocated operand from retail leaves an empty
diff (`masked diff offsets: []`, offsets +0x0F, +0x1F, +0x24, +0x2B, +0x32 are the two
MFC imports, the two profile strings and the helper call). `worldbuilder.py probe` on
that source returns only

    ?resetRenderObjects@WbView3d@@IAEXXZ: unresolved target callee at RVA 0x5ca9;
    add independently verified identity

so no extent, branch, literal, data or compiler-shape doubt remains for the family.

**Dependencies are now machine-readable.** `attempts.jsonl` carries one `blocked`
record per open `wbview3d.cpp` candidate naming the exact unresolved RVA, so a future
verifier feature can retry each one directly. One identity buys the most: 0x000DB52A
(`resetRenderObjects`, entered through ILT 0x0005CA9) alone releases
0x000DC0D0, 0x000DC126, 0x000DC181, 0x000DC1DC, 0x000DC237 and 0x000DC292, and is one of
two to four callees each for 0x000DBFFA and 0x000DC066. The four
`OnViewPartialmapsize*` bodies need only 0x0015A559 (`WorldHeightMap` draw-origin
setter); `::InvalidateRect` and vtable slot 0x198 there are already resolvable.

**Tested, not just claimed: the engine-export vein still pays.** All twelve
`FXParticleSystem` constructors listed above pass the whole land path, not only
`probe` — `target_verify.verify` with the row appended validates
`_check_definitions`, the relocations, the extent and the no-op image, for every row
of `game/GameEngine/Source/GameClient/System/FXParticleSystem/fx_particle_system.cpp`
(five rows per trial, one new row at a time, `--profile engine-size --evidence export`).
That is 210 verified bytes in twelve commits with no source edit. They are left unlanded
here only because this round's lane is `worldbuilder/wbview3d.cpp` alone.

### Two callees measured, and a second blocker class

* `0x000DB52A` linear-decodes 384 B to a tail `jmp` (not a clean RET+INT3 extent) and
  has 24 witnessed `E8` call sites; `0x0015A559` decodes 179 B the same way with 6
  call sites, four of which are exactly the four `OnViewPartialmapsize*` handlers
  (0x000D5927, 0x000D59E1, 0x000D5A9F, 0x000D5B5D). Neither is an export, so a
  callee-identity rule would have to rest on witnesses, not on a decodable extent
  alone.
* `0x007E1FF8` is `__EH_prolog`: `push -1; push eax; mov eax, fs:[0]; push eax; ...
  push eax; ret`, 31 B ending RET+INT3 with **7715** call sites. A `try`/`catch` in a
  member function emits `call __EH_prolog` (REL32, kind 20) plus `__ehhandler$...` and
  `__except_list` relocations — measured on a scratch TU compiled with this target's
  `editor-size` profile. So the four handlers that open an SEH frame
  (`OnEditMapSettings` 0x000DBFFA, `OnEditShadows` 0x000DC066,
  `OnEditSelectmacrotexture` 0x000D8446, `OnViewShowSoundCircles` 0x000D849E) need a
  CRT/compiler-helper allowance in addition to callee identity, and that gap will hit
  every future editor body carrying a try block. A compiler-emitted helper with 7715
  witnessed callers is the cheapest and safest thing to admit first.
