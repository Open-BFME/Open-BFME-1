# GeometryShape::getMaxHeightBelowPosition at 0x0087DBD0 (was ?getMaxHeightBelowPosition@BfmeShape@GeometryInfo@@QBEMXZ)

The 17-byte body at 0x0087DBD0 was matched as a member of
`GeometryInfo::BfmeShape`, a nested struct one split file invented for the
0x24-byte shape element.

**Owner, from BFME 1 retail.** The receiver is one element of the shape vector
at GeometryInfo+0x2C: `GeometryInfo::getMaxHeightBelowPosition` (0x0087E070)
walks [+0x2C, +0x30) by 0x24 and applies this body's switch to each enabled
element. The same element is the receiver of the matched
`?rva0087ED00@GeometryShape@@QBEMXZ` and `?rva0087ED70@GeometryShape@@QBEMXZ`,
called from `GeometryInfo::calcBoundingStuff` over the same vector. One element
type cannot be two classes, so the nested spelling is retired in favour of the
`GeometryShape` spelling those rows already carry.

**Method name.** Unchanged from the retired row. It is Zero Hour's
`GeometryInfo::getMaxHeightBelowPosition` switch applied to one shape: a sphere
answers its major radius, a cylinder or box zero.

**Not established.** `GeometryShape` itself is this project's name for the
element (BFME2-Rebuild d4b755ce67 uses the same word; a lead only).

Probe: 17/17 bytes in game/Libraries/Source/geometry/Geometry.cpp.
