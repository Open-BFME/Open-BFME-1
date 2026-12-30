# False name pairings reported for the geometry consolidation

Consolidating the geometry unit into game/Libraries/Source/geometry/Geometry.cpp
deletes many per-function files and removes Zero Hour bodies from Geometry.cpp
that have no BFME counterpart. tools/name_regression.py compares each deleted
or edited file with Geometry.cpp as a whole and pairs a name that disappeared
with an address-derived name that appeared. The sixteen pairs below are not
renames: in each, the old name's body either kept a descriptive name or was a
Zero Hour function that retail does not contain, and the address-derived name
belongs to a different retail body that already carried that placeholder in
its own file before this change.

| reported pair | what happened to the old name | what the new name is |
|---|---|---|
| `get` -> `Rva0087F0F0PlacedShape` | `Rva0087DC00::get` (0x0087DC00) is `GeometryInfo::get`, name kept | the placed-shape record of 0x0087F0F0, formerly `BfmeObjF0` |
| `slot50` -> `bfmeMax` | a private view's label for Xfer's vtable slot at +0x90; 0x0087DC40 now calls `Xfer::XferEnum` | a min/max helper template that was already in Geometry.cpp |
| `overflow` -> `rva0087EBB0` | `BfmeVec2E::overflow` (0x008802E0) is `vector<GeometryInfo>::_M_insert_overflow` | 0x0087EBB0, formerly `bfmeApplyEB` |
| `getValue` -> `rva00880C30` | `Rva0087DBA0Owner::getValue` (0x0087DBA0) is `GeometryShape::getMaxHeightAbovePosition` | 0x00880C30, which already had this name |
| `getMaxHeightBelowPosition` -> `rva00880AF0` | still `GeometryInfo::getMaxHeightBelowPosition` (0x0087E070) | 0x00880AF0, which already had this name |
| `boxMinorRadius` -> `rva00880AF0` | still `GeometryInfo::boxMinorRadius` (0x0087DC30) | as above |
| `GeometryShapeOffset` -> `Rva008809E0Box2D` | a private view's name for the shape's offset member, now `GeometryOffset` | the turned rectangle of 0x008809E0, formerly `BfmeBoxF0` / `Rva008809E0Transform2D` |
| `GeometryShape` -> `Rva008809E0Box2D` (three files) | `GeometryShape` is still the shape element's name, in geometry.h | as above |
| `_M_fill_insert` -> `Rva008809E0Box2D` | still `vector<GeometryShape>::_M_fill_insert` (0x0087FDC0), now emitted from the template | as above |
| `scanIndexList` -> `bfmeMin` | still `INI::scanIndexList`, called by name | a min/max helper template that was already in Geometry.cpp |
| `getCenterPosition` -> `rva0087E190` | Zero Hour's out-of-line `GeometryInfo::getCenterPosition`; no BFME body is located in the unit's range. The inline of that name remains in geometry.h | 0x0087E190, which already had this name in GeometryInfoRva0087E190.cpp |
| `isPointInFootprint` -> `rva0087ED70` | Zero Hour body with no BFME counterpart located | 0x0087ED70, `GeometryShape::rva0087ED70`, already so named |
| `loadPostProcess` -> `rva008800D0` | Zero Hour's Snapshot hook; BFME's is `LoadPostProcess`, inline at 0x000FFE10 | 0x008800D0, formerly `BfmeObjZH::bfmeSetZH` |
| `makeRandomOffsetOnPerimeter` -> `rva0087FA50` | Zero Hour body with no BFME counterpart located | 0x0087FA50, which already had this name |

The Zero Hour bodies were removed because they are written against Zero Hour's
single-shape members (`m_type`, `m_height`, `m_majorRadius`, `m_minorRadius`),
which BFME's GeometryInfo does not have, and they owned no ledger row.

The identity notes for the bodies named in the right-hand column are in this
directory: 0087dc00-geometryinfo-members-owner.md, 0087eb30-geometryshape-members.md,
0087ebb0-contact-point-group.md, 0087f0f0-placed-shape-constructor.md,
0087fa50-geometryinfo-owner.md, 008809e0-footprint-pair-tests.md,
00880780-parsegeometryother-plain.md.
