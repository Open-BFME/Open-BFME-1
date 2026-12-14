# 0x00948BD0 `?Render@DX8TextureCategoryClass@@QAEXXZ` — rotation lever exhausted

Date: 2026-12-14. Model: MiniMax-M4. Claim released, no source landed.

## State

Bank: `targets/game/reverse/attempts/0x00948bd0.cpp` (score 0.9918, unchanged).

Re-probed under the current toolchain:

```
ours=4397 retail=4397  relocs=291
diffs 36 non-reloc byte(s); first at +1669
shape 0.996
```

Three divergence runs, all inside the inlined `DX8PolygonRendererClass::Render_Sorted`:

| run | retail | ours |
|---|---|---|
| `+0x685..+0x68d` | `movzx ecx, word ptr [index_base_offset]` / `cmp ecx, esi` / `mov ebp, eax` | `movzx edx, ...` / `cmp edx, esi` / `mov ecx, eax` |
| `+0x6a7..+0x6ca` | loads `field18/3`, `field20`, `field1c`, `field10` into `edx`/`ecx`/`esi`/`eax`, then pushes | `push eax` between loads; `mul` moved after two loads |
| `+0x6d4` | `jmp 0xfe6` | `jmp 0xfea` |

Everything else — the 0x11c-byte EH frame, all 14 exception states, the
`Gen_00945490::bfmeGet` + `BoxSetTexture` prologue — is already exact.

## Root cause (isolated, not a source-shape error)

It is **one allocation residue**, not a wrong statement.

Retail holds the `slot100()` sphere reference in **EBP** and the renderer in
**EBX**. Register writes to EBP before `+0x6a6` are identical in both builds;
retail's last EBP write before the divergence is `+0x480`
(`mov ebp, [esp+0x24]`) and its only EBP read after `+0x480` is the `push ebp`
at `+0x6ca`. Ours has **no** EBP read in `+0x480..+0x780` at all — the
allocator never picked EBP for the sphere because ours needs a scratch for the
`index_base_offset` global load.

With two extra callee-saved registers free, retail materialises **all four**
`Insert_Triangles` arguments into registers **before** any push. Ours has only
four and interleaves load/push.

Values are already correct, so this is not a constant or layout question:

- `INDEX_BUFFER_CHANGED` is `1 << 17` = `0x20000`
  (`game/Libraries/Source/WWVegas/WW3D2/dx8wrapper.h:235`), matching retail's
  `or eax, 0x20000`.
- The ZH twin `GeneralsMD/.../dx8polygonrenderer.h:143` confirms the call
  shape exactly: `Set_Index_Buffer_Index_Offset(base_vertex_offset)` then
  `Insert_Triangles(bounding_sphere, index_offset, index_count/3,
  min_vertex_index, vertex_index_range)`.

## Levers spent this session — all flat at 36 (+0)

**`tools/rotation_sweep.py`** (the documented lever for scratch rotation):

- 67 single toggles — flat at 36.
- 2263 pair toggles (`--pairs`) — flat at 36.

**27 hand variants:**

| variant | result |
|---|---|
| `v3_all_temps` (four argument temporaries, retail order) | 4378 B, 2735 diffs |
| `v5_rev_temps` (reverse order) | 4382 B, 2715 diffs |
| `t1_unsigned_retail_order` | 4373 B, 2735 diffs |
| `t2_short_retail_order` | 4380 B, 2710 diffs |
| `t3_div_and_vcount` (hoist only div + field20) | 4394 B, 1875 diffs |
| `t4_int_div` | 4389 B, 1118 diffs |
| `t5_div_explicit` | 4384 B, 2740 diffs |
| `v4_div_first` | 4397 B, 36 diffs (flat) |
| `v6_sphere_local` / `s3_sphere_hoist` | 4391 B, 1905 diffs |
| `s1_cmp_first`, `s2_neq`, `u2_inline`, `u3_set_plain_inline` | 4397 B, 36 diffs (flat) |
| `u1_noinline` Render_Sorted | 4328 B, 1849 diffs |
| `v7_sphere_and_temps`, `s4_cmp_and_sphere` | 4372 B, 2734 diffs |

**`tools/shape_search.py`**: 13 trials over 3 choice groups — no improving
output, best candidate = the unchanged bank.

Every attempt to name the arguments explicitly makes it **worse**, not
different: naming them adds live ranges that push the allocator further from
retail's register set. The only spellings that hold at 36 are the ones that
change nothing the allocator can see.

## What is ruled out

- Not a constant/offset/layout error — verified against `dx8wrapper.h` and the
  ZH twin.
- Not scratch rotation — 67 single and 2263 pair toggles, flat.
- Not EH state order — the 0x11c frame and all 14 states are already exact.
- Not an inlining decision — `noinline` and plain `inline` both diverge further.
- Not argument evaluation order at the source level — retail's order is what
  the source already spells.

## Remaining prerequisite

EBP must be free for the sphere reference at `+0x68C`. EBP's occupancy comes
from the long-lived `mesh`/`prt` webs assigned earlier in the body, not from
`Render_Sorted`. So the next lever is **upstream**: a statement shape in the
task loop (`+0x200..+0x480`) that lets the allocator release EBP before the
sorted branch. `docs/shape_levers.md` "Regalloc and slot residues: restore the
twin's statement shape (2026-12-10)" is the precedent for that kind of fix —
the `InGameUI::postDraw` 35-byte residue closed only after restoring three
Zero Hour statement shapes upstream of the divergent block, not by touching the
divergent block itself.

Note the ZH `dx8renderer.cpp` body is **not** a usable donor here: retail opens
with `Gen_00945490::bfmeGet` + `BoxSetTexture` and a 0x11c-byte EH frame where
ZH opens with direct texture-stage setters and a 0xe4 frame. That is why this
body is a BFME reconstruction, not a ZH port.

## Reproduce

```
python3 tools/probe.py targets/game/reverse/attempts/0x00948bd0.cpp \
  "?Render@DX8TextureCategoryClass@@QAEXXZ" 0x00948BD0 --size 4397 --all --shape
```

Raw trials stay under `build/wf2/0x00948bd0/` (untracked).
