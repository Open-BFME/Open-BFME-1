# GeometryInfo's inline constructors and destructor compile exactly from geometry.h

Rows 0x00100580 (five-argument constructor), 0x001B3C60 (default constructor),
0x000FFD10 (copy constructor) and 0x000FFCA0 (destructor, still named
`??1Rva000FFCA0@@QAE@XZ`) are matched in four per-function files through
private class views; the five-argument one needs `volatile` writes to order its
tail, the copy constructor `extern template` on both vector copies.

## Result (tools/probe.py, 2026-12-30)

`00100580-geometryinfo-inline-constructors.cpp.txt` includes the canonical
game/GameEngine/Source/Common/System/geometry.h with this unit's flags but
`/EHsc`, and builds, default-constructs and copies a GeometryInfo. The COMDATs
it emits:

| symbol | retail | result |
|---|---|---|
| `??0GeometryInfo@@QAE@W4GeometryType@@_NMMM@Z` | 0x00100580, 170 | EXACT |
| `??0GeometryInfo@@QAE@XZ` | 0x001B3C60, 111 | EXACT |
| `??0GeometryInfo@@QAE@ABV0@@Z` (implicit) | 0x000FFD10, 194 | EXACT |
| `??1GeometryInfo@@UAE@XZ` (implicit) | 0x000FFCA0, 80 | EXACT |

(EXACT modulo relocation slots.) What it took in the header:

- the three coordinate members at +0x18, +0x44 and +0x50 copy member by
  member (the type this header spells `GeometryOffset`); as plain structs the
  implicit copy constructor is 206 bytes;
- the five-argument tail as `m_unknown44.set(0, 0, height * 0.5f);
  m_innermostContactPoint.zero(); m_records.clear();`. Six scalar stores give
  170 bytes with the +0x50 store ahead of the +0x4C one (21 bytes differ).

## Why the rows were not moved

The bodies are inline functions; a row's source must be a unit that emits
them. Geometry.cpp emits its own copies without exception handling (121, 153
and 27 bytes), which are not retail's. The unit retail took them from sits near
0x000FF700 .. 0x00100580 and is not reconstructed, and adding a file whose only
content is a function that forces the instantiation would define a function
retail does not have. When that unit exists and includes geometry.h, the four
per-function files can go.

0x000FFCA0's identity (`GeometryInfo::~GeometryInfo`, virtual) follows from
this exact compile and from its callers destroying GeometryInfo objects; its
row keeps the placeholder name until a source can own it.
