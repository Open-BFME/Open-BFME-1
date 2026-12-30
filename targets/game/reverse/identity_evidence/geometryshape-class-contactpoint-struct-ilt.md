# `class GeometryShape` and `struct ContactPoint`: EA's own names, read from retail's thunk table

The geometry unit's two element types were spelled `struct GeometryShape` and
`struct GeometryRecord` across the ledger (40 rows, 20 pins) and in 35 sources.

## Facts from BFME 1 retail

tools/ilt_oracle.py checks a decorated name against the slot retail's
incremental-link thunk table gives its address; a wrong name fits by chance
about once in a thousand.

- **GeometryShape is a class.** At every testable address the `U` (struct)
  spelling is contradicted and the `V` (class) spelling is confirmed exactly:
  0x000FC640 `??4GeometryShape@@QAEAAV0@ABV0@@Z`, 0x000FCED0
  `??0GeometryShape@@QAE@ABV0@@Z`, 0x000FCF70 (`__copy` over const
  GeometryShape), 0x000FF700 (`~vector<GeometryShape>`), the thunk 0x00014A06
  (`vector<GeometryShape>::_M_clear`), 0x000FCB00, 0x000FCCD0, 0x000FD230,
  0x000FDE60, 0x000FF8F0. The name `GeometryShape` itself is thereby EA's.
- **The contact-point record is `struct ContactPoint`.** Both tags of
  `GeometryRecord` are contradicted at every testable address. Of 9,000
  candidate spellings tested against the destructor at 0x000FD020, one fits,
  `??1ContactPoint@@QAE@XZ`, and it then fits nine further independent
  addresses, always as a struct and never as a class: 0x000FD6F0
  (`??_GContactPoint@@QAEPAXI@Z`), 0x000FF7D0 (`~vector<ContactPoint>`),
  0x000FEB70 and its thunk 0x0000F4A2 (`vector<ContactPoint>::_M_clear`),
  0x000FDF90 (vector copy constructor), 0x000FD650 (`_Construct`), 0x000FF890
  (`erase`), 0x000FCD80 and 0x000FC5D0 (`__copy`). The name agrees with the
  INI keys this record is parsed from (GeometryContactPoint, AttackContactPoint,
  SwoopContactPoint).

The geometry library's own range is not thunked, so its rows are untestable
there; they change spelling because one type can have only one.

## 0x00068A20 is not vector<GeometryShape>::_M_set

The 23-byte body at 0x00068A20 stores three stack arguments at +0, +4 and +8.
It was labelled `vector<GeometryShape>::_M_set` because GeometryShapeVectorAssign.cpp
emits an identical COMDAT. With the class spelling that name is contradicted at
0x00068A20, and nothing in the geometry family calls it
(`vector<GeometryShape>::operator=` at 0x000FF8F0 has `_M_set` in line). The
row returns to an address-derived name, `?set@Rva00068A20@@QAEXHHH@Z`.

## Method

New decorated names were taken from the compiler: each affected source was
rebuilt with the corrected declarations and every row mapped to the one object
symbol that differs from its old name only in these two spellings. Thirteen
testable rows and all twenty pins go from CONTRADICTED to CONFIRMED.

## Three rows the spelling map did not catch

- 0x000FCED0 and 0x000FC640 name the class only through a back-reference:
  `??0GeometryShape@@QAE@ABV0@@Z` and `??4GeometryShape@@QAEAAV0@ABV0@@Z`
  (both CONFIRMED; the `U0` forms are CONTRADICTED).
- 0x00100570 was `?dup_00100570@@YAXXZ` with
  `object-symbol=?clear@?$vector@UGeometryRecord@@...@@QAEXXZ`. The object now
  emits `?clear@?$vector@UContactPoint@@V?$allocator@UContactPoint@@@_STL@@@_STL@@QAEXXZ`,
  which the thunk table confirms at that address, so the row takes the real name.

## Two rows left under their old spelling for now

0x000FCED0 and 0x000FC5D0 (with 0x000FCD80, which shares its file) keep the
names they had: `??0GeometryShape@@QAE@ABU0@@Z` and the two
`__copy` rows over `GeometryRecord`. Retail reaches both bodies only
through thunks, so no matched caller calls them directly, and the pin-delta
check accepts a renamed row at an address that other names still claim only
with such a caller. Their files keep private views. The corrected names are
supplied where the calls actually land: the pin
`??0GeometryShape@@QAE@ABV0@@Z` at thunk 0x00013476 (CONFIRMED there; the
`??0Money@@QAE@ABV0@@Z` pin it replaces is CONTRADICTED) and the existing pin at
0x000FCD80. The two `Money` pins at 0x00013476 and 0x0087FBE0 dated from when
0x0087FF10 was labelled `vector<Money>::push_back` and are removed.

## Identity overrides

Each address below carried an invented element-type name (pins this change
deletes, or the stale Money pin). The cited caller is a matched row in
game/Libraries/Source/geometry/Geometry.cpp whose retail bytes call the address
directly and whose object names exactly this symbol at that call.

pin-identity-override: ?_M_clear@?$vector@VGeometryInfo@@V?$allocator@VGeometryInfo@@@_STL@@@_STL@@IAEXXZ 0x00008A7B caller=0x008802E0 vector<GeometryInfo>::_M_insert_overflow calls this thunk at 0x008803DA under this name; the BfmeVec2E and S4Poly spellings were placeholders for the same 0x5C-stride clear
pin-identity-override: ??$__copy@PAVGeometryShape@@PAV1@H@_STL@@YAPAVGeometryShape@@PAV1@00ABUrandom_access_iterator_tag@0@PAH@Z 0x0087EA20 caller=0x0087FB90 vector<GeometryShape>::erase calls it at 0x0087FBAB; replaces the BfmeElem60 placeholder element
pin-identity-override: ??$__copy_backward@PAVGeometryShape@@PAV1@H@_STL@@YAPAVGeometryShape@@PAV1@00ABUrandom_access_iterator_tag@0@PAH@Z 0x0087EAA0 caller=0x0087FDC0 vector<GeometryShape>::_M_fill_insert calls it at 0x0087FE5A; replaces the Rva0087FDC0Element placeholder element
pin-identity-override: ??$__uninitialized_copy@PAVGeometryShape@@PAV1@@_STL@@YAPAVGeometryShape@@PAV1@00ABU__false_type@0@@Z 0x0087EFA0 caller=0x0087FBE0 vector<GeometryShape>::_M_insert_overflow calls it at 0x0087FC50; replaces the Rva0087FDC0Element placeholder element
pin-identity-override: ??$fill@PAVGeometryShape@@V1@@_STL@@YAXPAVGeometryShape@@0ABV1@@Z 0x0087E9B0 caller=0x0087FDC0 vector<GeometryShape>::_M_fill_insert calls it at 0x0087FE68; replaces the Rva0087FDC0Element placeholder element
pin-identity-override: ?_M_insert_overflow@?$vector@VGeometryShape@@V?$allocator@VGeometryShape@@@_STL@@@_STL@@IAEXPAVGeometryShape@@ABV3@ABU__false_type@2@I_N@Z 0x0087FBE0 caller=0x0087FF10 vector<GeometryShape>::push_back calls it at 0x0087FF42; the Money vector pin here dated from the mislabelled push_back and is removed
