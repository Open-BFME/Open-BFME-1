# 0x0024C530 (820 B): nested-rider launch body, banked at shape 1.000

Status: `partial`, banked as `targets/game/reverse/attempts/0x0024c530.cpp`
(symbol `?rva0024C530@Rva0024C530Owner@@QAEXXZ`). Wave 54, lane lifts-petits,
2026-12-10, model claude-opus-5-5. Toolchain and flags as in the stash's
`// cl:` line (`/DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB`, STLport), the
flags of the matched sibling `Rva0024C940ProcessNestedRiders.cpp`.

## Result

`tools/probe.py` on the stash: `ours=820 retail=820 relocs=26`,
`38 non-reloc byte(s); first at +23`, `shape 1.000 identical once registers and
constants are normalised: the residue is register/stack-slot ALLOCATION only`.
Every differing byte is a frame displacement; the instruction stream, the
call order, the EH states and the x87 sequence are retail's.

## Facts from BFME 1

- Extent: 820 B, `ret` at +0x333, int3 after (earlier verdict, re-read).
- Identity: only reference is ILT 0x0000A862, called once by the
  HordeTransportContain die callback 0x0024CEE0 (`BfmeConv933.cpp`) with
  `ecx = this - 0x28`, so the receiver is the container object; no stack
  argument. The ledger's `??1HordeTransportContain@@UAE@XZ` object symbol is
  wrong (refuted earlier: no vptr store, no base destructor). Name kept
  address-derived. Landing needs the caller in `BfmeConv933.cpp` to call the
  new name (claim 0x0024CEE0 too) or the link stays as today.
- Callees (all already named in the ledger or `symbols.csv`): list copy ctor
  via 0x000385F5, `list<Object*>::operator=` via 0x00049382, `??_H` with
  `??0Vector4@@QAE@XZ` (0x00045561), `OpenContain::getPassengerBoneName`,
  `Object::getMultiLogicalBonePosition(name, 32, 0, transforms, true, &slots)`
  (the last argument is the address of a 0x80-byte local passed through the
  ledger's `int` parameter), `Object::getSingleLogicalBonePosition`,
  `Thing::setPosition`, `GetGameLogicRandomValue(5, 10, __FILE__, 623)`,
  `PhysicsBehavior::rva0029A6A0(true)`, `Object::notifyModelConditionChanged`,
  `PhysicsBehavior::applyMotiveForce`, `Object::kill(8, 0)`.
- Object layout used: transform at +8 (X column read at +8/+0x18),
  model-condition words at +0x110 (bit 120 = +0x11C mask 0x01000000),
  contain +0x1FC, physics +0x208. Owner: object +8, interface at +0x20
  (slot 36 called with `(rider, 0)`), rider list at +0x38.

## Donor evidence

[BFME 2 donor] Open-BFME-2 `e2e99959`,
`Code/GameEngine/Source/GameLogic/Object/Contain/HordeContain/HordeTransportContainRva00477BA2.cpp`
(BFME 2's twin of this body). Carried over: X column of the rider transform
with Z forced to 1, `*=` by a random magnitude, memberwise copy into a
Coord3D, model-condition bit set between the two physics calls, then kill.
Not carried: BFME 2 applies the bone with `setTransformMatrix`, BFME 1 with
`setPosition` of the bone translation; ranges and lines differ.

## Levers measured (each from the previous best)

| Change | Result |
|---|---|
| First draft (direct float members, open-coded mask) | 814/820, 368 diffs, shape 0.935 |
| `getObject()` accessor instead of `m_object->` | bone-query argument order now retail's |
| `_STL::bitset<320>` flags view | worse (shr/test dl) |
| `word[b>>5] & (1U << (b&31))` test/set view | flag block exact (`mov eax,0x1000000; test eax,ecx; or ecx,eax`) |
| Donor direction (3-arg ctor, `Z = 1.0f`, `*=`, memberwise copy) | force block exact up to slots |
| Separate `float dx, dy` (no struct) | frame size right (0x6cc) but the multiply forwards straight into force (800 B) |
| Translation through a 3-arg ctor or by-value `Get_Translation()` | Z read first (814 B) |
| Translation through `Get_Translation(Vector3 *)` (WWMath out pointer), or member writes through a `const Matrix3D &` | **820/820, shape 1.000, 38 diffs** |
| Scalars `tx, ty, tz`; direct `pos.x = m.Row[0].W`; `Coord3D pos = translation` | 816-830 B, wrong copy pattern |
| `__forceinline` on the WWMath views (always.h `WWINLINE`) | no change |
| /O2, /Ox, /G6 | no change; /G7 worse |
| Declaration order or scope of transforms, boneSlots, translation, pos, force | no change |
| Inline Vector3-to-Coord3D helper, named-return getter | no change |
| Direction by direct 3-arg ctor, or `Get_X_Vector(Vector3 *)` through `Set(x, y, z)` | no change (38) |
| Direction as a POD written field by field, `*=` per field | frame 0x6d0 and direction placed before result/temp/nested as in retail, but no Y temp: `fld st(1); fmul [y]` instead of `fld [y]; fmul st(2)` (51 diffs) |
| Field-by-field direction with a named `y` loaded first | 42-50 diffs |

## The remaining mismatch

Slot maps relative to S = esp after the four register pushes (ours from
`/FAsc`, retail from the displacements):

- retail: objects 0x10, cached nested node 0x14, this 0x18, boneName 0x1c,
  outer iterator 0x20, **translation.Z 0x24 (4 bytes)**, direction 0x28-0x30,
  result 0x34, ctor-argument temp for direction.Y 0x38, random int 0x3c,
  nested 0x40, pos 0x44, force 0x50, boneSlots 0x5c, transforms 0xdc;
  `sub esp,0x6cc`.
- ours: same first five, then random int 0x24, nested 0x28, ctor temp 0x2c,
  result 0x30, direction 0x34, pos 0x40, force 0x4c, **translation 0x58 (12
  bytes, only Z stored)**, boneSlots 0x64, transforms 0xe4; `sub esp,0x6d4`.

0x6cc is exactly ours minus 8 (0x6d4 - 12 for the translation aggregate + 4
for a Z home): retail gives the translation only the 4-byte slot of its Z
store (the X and Y stores are forwarded through the FPU in both builds). The
`/FAsc` tables of the variants show that VC7.1 does not order slots by size
alone: the field-by-field direction moved the 12-byte direction ahead of the
4-byte result, temporary and nested slots, as in retail. No source form tried makes VC7.1 drop the 12-byte aggregate while
keeping the X-fld / Y-fld / Z-integer copy. With a 4-byte Z home the 4-byte
slots would sort first, which also fits retail's order. Next leads: find a
matched body with the same `Get_Translation(&v)` then memberwise Coord3D copy
and read its `/FAsc` table; test a compiler temporary as the Z home (Z used
twice, for example `pos.z` and a second consumer); re-read
`docs/shape_levers.md` row "Frame 4 bytes off and a group of locals sits on
the wrong shared slot" (packing rules).
