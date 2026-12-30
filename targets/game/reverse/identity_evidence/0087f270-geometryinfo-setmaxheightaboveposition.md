# GeometryInfo::setMaxHeightAbovePosition at 0x0087F270 (was ?bfmeOneCNG@BfmeSubCNG@@QAEXPAX@Z)

The 62-byte body at 0x0087F270 (RET 4 at +0x3B) was matched as
`BfmeSubCNG::bfmeOneCNG(void *)`, an invented class and a pointer argument.

**Body, from BFME 1 retail.** It walks the 0x24-byte records from `[ecx+0x2C]`
to `[ecx+0x30]`. For each record whose byte at +0x20 is set it switches on the
dword at +0x00: 0 stores the argument at +0x08, 1 and 2 store it at +0x04, any
other value stores nothing. It then calls 0x0087EE60, the matched
`?calcBoundingStuff@GeometryInfo@@AAEXXZ`, on the same `this`.

That is Zero Hour's `GeometryInfo::setMaxHeightAbovePosition(Real z)`
(GeneralsMD Geometry.cpp): `GEOMETRY_SPHERE` sets `m_majorRadius`,
`GEOMETRY_BOX` and `GEOMETRY_CYLINDER` set `m_height`, then
`calcBoundingStuff()`. BFME runs the same switch once per enabled shape of the
shape vector at +0x2C.

**Owner, from BFME 1 retail.** The receiver is a GeometryInfo:
- the body calls the private `GeometryInfo::calcBoundingStuff` on `this`;
- its one known caller is the matched `?setGeometryInfoZ@Object@@QAEXM@Z`
  (0x001BDF70), which passes `Object+0xAC`. ObjectGeometry.cpp proves that
  +0xAC..+0x107 is Object's GeometryInfo, and
  `001bdf70-object-setgeometryinfoz.md` records that Zero Hour's
  `Object::setGeometryInfoZ` calls `m_geometryInfo.setMaxHeightAbovePosition(newZ)`
  at this point.

**Argument type, from BFME 1 retail.** The caller's own argument is a float
(see the note above: `fstp dword ptr [esp]` at its call sites) and it forwards
those four bytes unchanged. The body only copies the dword, so the bytes cannot
tell a float from a pointer; the type follows the caller and the Zero Hour twin.

**Carried from Zero Hour, not proven by bytes.** The method name. The
BFME2-Rebuild donor (revision d4b755ce67, include/Common/Geometry.h) reaches
the same name for its 0x006BEB00; that is a lead, not BFME 1 evidence.

Probe: 62/62 bytes and 1 relocation site, exact outside the relocation slot, in
game/Libraries/Source/geometry/Geometry.cpp.
