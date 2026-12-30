# 0x0087F0F0 is a constructor of the placed-shape record (was ?set@BfmeObjF0@@QAEPAV1@PBUBfmePosF0@@PBUBfmeShapeF0@@H@Z)

## Facts from BFME 1 retail

- The 101-byte body copies a 0x24-byte shape element from its second argument
  (four dwords, three floats one by one, the name through the StringBase<char>
  copy constructor, the enabled byte), then three floats from its first
  argument to +0x24 and its third argument to +0x30, and returns `this`.
- Its only call sites are the two in 0x0087F2F0 (GeometryInfo's shape-pair
  test), each on a fresh stack object whose name is released on the way out.
  Nothing writes those objects before the call.
- The copied element is `GeometryShape`: the caller passes elements of the
  vector at GeometryInfo+0x2C.

## Structural inference

A member that fully initialises a fresh object, returns `this` and is paired
with a destructor at scope exit is a constructor. Written as
`Record(const Coord3D&, const GeometryShape&, Real)` with a member-initialiser
list, the unit's compiler emits the retail bytes, and the caller written with
two constructed locals reproduces 0x0087F2F0 (480 bytes) without the `volatile`
and raw-copy devices the previous file needed. A plain member function named
`set` would compile to the same bytes; the constructor reading is the one that
lets the caller be ordinary code.

## Name

The record's EA name is not established, so it keeps the address:
`Rva0087F0F0PlacedShape`. Leads only: WorldBuilder's assert text
"ciInfoB.GetType() == GEOMETRY_SPHERE || ciInfoB.GetType() == GEOMETRY_CYLINDER"
names a local of this kind `ciInfoB`; BFME2-Rebuild d4b755ce67 calls it
`ShapeCollisionInfo`.

The position member copies member by member, as BFME's Coord3D class does;
Geometry.cpp spells that class `GeometryOffset` until it moves to coord3d.h.

Probe (tools/probe.py, 2026-12-30): 0x0087F0F0 101/101, 0x0087F2F0 480/480,
0x0087F590 1066/1066, all EXACT modulo relocation slots.
