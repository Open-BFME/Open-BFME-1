# Lane D wave 10 round 4 — the Xfer wall 2 was a profile, and it is now one

Date: 2026-12-11. Model: deepseek-v4-1-flash-1017. Sources: `Xfer.cpp`,
`matrix4d.cpp`, `fx_particle_system.cpp`, `fx_particle_system_bulk.cpp`,
`game_client_random_variable.cpp`.

Round 2's note (`20261211-laneD-wave10r2-shadow-tu-vein.md`, wall 2) measured the
`Xfer::operator==` aggregate bodies as a profile decision and stopped there.
This round settled the profile and took the rows.

## Landed: 13 rows

**Twelve `Xfer::operator==` rows from the image's `-O2` copy.** The editor was
linked without identical-COMDAT folding, so it keeps two compilations of
`Xfer.cpp`: `-O1` at 0x15414..0x15A9F (the scalar wrappers, 28 B each) and `-O2`
at 0x7B9B40..0x7B9F70 (the aggregate ones). One switch separates them —
`-Ot`/`-O2` against `-Os`/`-O1`. Measured: `-Ob0`, `-Ob1`, `-Ob2`, `-Oi`, `-Oy`,
`-GF`, `-G6` and `-MD -D_AFXDLL` change no byte of any of the six probes.
A new `engine-speed` profile (`-O2 -Gy -GR- -EHsc`, the game target's own flag
set) reproduces all twelve exactly, and each row's profile names which copy
retail kept. The `-O1` copy's seven existing rows keep `engine-size`.

| retail RVA | size | body |
| --- | --- | --- |
| 0x7B9CB0 | 45 B | `Coord3DBase` — 'c3d' tag + one 12-byte user block |
| 0x7B9CE0 | 45 B | `ICoord3D` — same with the 0x69633364 tag immediate |
| 0x7B9DB0 | 45 B | `Coord2D` — 'c2d' + one 8-byte block |
| 0x7B9DE0 | 45 B | `ICoord2D` — same with 0x69633264 |
| 0x7B9EB0 | 45 B | `RealRange` — 0x726e6765 + one 8-byte block |
| 0x7B9EE0 | 45 B | `RGBColor` — 'rgb' + one 12-byte block |
| 0x7B9F10 | 45 B | `RGBAColorReal` — 0x72676272 + one 16-byte block |
| 0x7B9F40 | 45 B | `RGBAColorInt` — 0x72676269 + one 16-byte block |
| 0x7B9D10 | 65 B | `Region3D` — 'r3d' + two `xferUser` blocks at +0 and +12 |
| 0x7B9D60 | 65 B | `IRegion3D` — same with 0x69723364 |
| 0x7B9E10 | 65 B | `Region2D` — 'r2d' + two blocks at +0 and +8 |
| 0x7B9E60 | 65 B | `IRegion2D` — same with 0x69723264 |

They are eleven commits, not twelve: `0x7B9DE0` shares its commit with
`0x7B9DB0` because the first `land` run was killed by a tool timeout between the
ledger append and the commit, and the retry skipped it as already landed.

**One `matrix4d.cpp` row.** `?IsExactlyEqualTo@Matrix4D@@QAE_NABV1@@Z`
(0x1A291, 79 B) is the last engine-size body that still had an INT3 after it.

Engine ledger 161 rows / 6,947 B -> 178 / 7,868 B; thirteen of the seventeen new
rows are here (699 B).

## What the three remaining families do not give, measured

**1. `fx_particle_system_bulk.cpp` holds three byte-exact boundary rows and the
verifier refuses the TU.** `??4ParticleSystemInfo` (0x351C1, 236 B),
`??4RandomAlphaKeyframe` (0x35080, 19 B) and `??0GameClientRandomVariable`
(0x249C2, 16 B — emitted here because `ParticleSystemInfo` holds that member)
all byte-compare at `engine-size` with an INT3 boundary, but the 9,638-line bulk
TU contains emitted-byte bodies, so `probe`/`land` stop at "contains a naked or
emitted-byte body". Recovering them means porting each body into its own
`worldbuilder/` TU; `ParticleSystemInfo::operator=` needs the bulk file's
`LifeEventAsciiStringAssignShim` and `ThreeDwords`/`FourDwords` views, which is
the private-per-unit AsciiString view AGENTS.md warns against — a class-contract
job, not a body.

**2. `ParticleSystemInfoDestructorThunk.cpp` byte-matches (0x39FDD, 75 B) and is
unverifiable for this target.** Its `// cl:` line is `/DNDEBUG /MD /EHsc`, and
`target_verify._compile` refuses any non-`-I` directive ("target profiles own
compiler settings"). The body also reaches the string through a private
`BFMERetailAsciiString` view plus `/alternatename` linker pragmas, so a
`worldbuilder/` port has to reach `?releaseBuffer@?$StringBase@D@@AAEXXZ` — which
*is* an export — through the real `string_base.h`. That collides with round 2's
wall 1 (the editor's `StringBase::Header` has `length` at +8 against the game's
+4), so check the offsets at +0x10/+0x68/+0x78 against the editor header before
spending time.

**3. `??0?$CategoryModuleTemplate@$07@@QAE@XZ` (0x36D49, 31 B) is one data row
short.** Round 2 recorded it as exact but stopped on
`??_7CategoryModuleTemplate8Sub`: not in the 1,321-entry export list, so
`_relocate` needs a `targets/worldbuilder/reverse/data.csv` row for it with
HIGHLOW witnesses. There is no sanctioned writer for that file — every existing
row was hand-authored — so treat it as a policy question, not a lane one.

**4. The `-O2` profile does not reopen the fx families.** At `engine-speed`
`fx_particle_system.cpp` gives 215 exact-open bodies and `fx_particle_system.cpp`
plus `fx_particle_system_bulk.cpp` give **zero** with an INT3 boundary, so the
round-1 extent wall stands unchanged for them. `game_client_random_variable.cpp`
is 3 exact bodies (`?getMinimumValue` 0x249D6, `?getMaximumValue` 0x249DA,
`?getDistributionType` 0x249DE) that run straight into the next body with no
padding. `??1Xfer`/`?IsLoading`/`?IsStoring`/`?IsCRC`/`?IsLightCRC`/
`?SkipBadBlock` (0x1541F..0x15435) are the same.

**5. Regenerating the export join takes one script.** `tools/worldbuilder_inventory.py`
does not compile; the working method is to compile each TU with
`target_verify._compile` for a chosen profile, take
`build.read_object_symbol_bytes(obj, name, require_code=True)`, `rstrip(b"\xcc")`,
and compare against `candidates.json`'s `target_rva` (the export *body*, not the
PE export RVA — comparing against the export RVA silently reports every
ILT-routed body as a miss). Check `read_rva(rva + len(code), 1) == b"\xcc"`
before believing a hit.

## Do not respend

* `?Version1@Xfer@@QAEXXZ` (0x15435): retail extent 61 B, our body 21 B, and at
  `engine-speed` it is not even the same shape.
* `?XferRawBytes@Xfer@@UAEAAV1@PAXI@Z` (0x7B9B40, 130 B): no game TU in the tree
  emits it. `game/Libraries/Source/xfer/{xfer_crc,xfer_debug,xfer_load,xfer_save}.cpp`
  give zero exact matches at either profile.
* `Matrix4D::Set(Coord3D, float)` (0x1D6B6) and `Matrix4D(Coord3D, float)`
  (0x1EB79): retail 344 B each against our 234/247 B. They are editor-shaped
  bodies, like the four round 1 wrote into `worldbuilder/Libraries/Source/Math/MathMatrix4D.cpp`,
  and want the same treatment at ~344 B each.
* `FXParticleSystem` `Keyframe`/`RGBColorKeyframe`/`RandomAlphaKeyframe`
  constructors and the four `CategoryModuleTemplate` destructors: retail 11/21/44
  and 24 B against our 10/`-`/`-`/18-21 B. `rg 'Keyframe::Keyframe'` finds only
  `fx_particle_system.cpp` (mismatched) and the refused bulk TU.
