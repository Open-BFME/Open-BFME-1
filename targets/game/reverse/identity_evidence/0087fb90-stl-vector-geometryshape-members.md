# _STL::vector<GeometryShape> members and their helpers, 0x0087E9B0..0x00880400

Fifteen bodies were matched under invented or address-derived spellings:

| RVA | size | was | is |
|---|---|---|---|
| 0x0087FB90 | 77 | `?erase@BfmeVec60@@QAEPAUBfmeElem60@@PAU2@0@Z` | `vector<GeometryShape>::erase(iterator, iterator)` |
| 0x0087FDC0 | 332 | `_STL::vector<Rva0087FDC0Element>::_M_fill_insert` | `vector<GeometryShape>::_M_fill_insert` |
| 0x00880260 | 118 | `?resize@BfmeVec60@@QAEXIUBfmeElem60@@@Z` | `vector<GeometryShape>::resize(size_type, GeometryShape)` |
| 0x00880400 | 59 | `?resize@BfmeVec60@@QAEXI@Z` | `vector<GeometryShape>::resize(size_type)` |
| 0x0087FBE0 | 237 | `?overflow@BfmeVecBE@@...` | `vector<GeometryShape>::_M_insert_overflow(..., __false_type, ...)` |
| 0x0087FFB0 | 5 | `?j_0087ffb0@@YAXXZ` | `vector<GeometryShape>::insert(iterator, size_type, const T&)`, a jmp to `_M_fill_insert` |
| 0x0087E9B0 | 106 | `?bfmeFillE9@@...` | `_STL::fill<GeometryShape*, GeometryShape>` |
| 0x0087EA20 | 123 | `?bfmeCopyA2@@...` | `_STL::__copy<GeometryShape*, GeometryShape*, int>` |
| 0x0087EAA0 | 132 | `?bfmeCopyAA@@...` | `_STL::__copy_backward<GeometryShape*, GeometryShape*, int>` |
| 0x0087EFA0 | 120 | `?bfmeCopyBE@@...` | `_STL::__uninitialized_copy<GeometryShape*, GeometryShape*>` |
| 0x0087F020 | 109 | `?bfmeFillBE@@...` | `_STL::__uninitialized_fill_n<GeometryShape*, unsigned, GeometryShape>` |
| 0x0087F0D0 | 30 | `?rva0087F0D0FillBE@@...` | `_STL::uninitialized_fill_n<GeometryShape*, unsigned, GeometryShape>` |
| 0x0087F090 | 32 | `?rva0087F090CopyA2@@...` | `_STL::__copy_ptrs<GeometryShape*, GeometryShape*>` |
| 0x0087F0B0 | 32 | `?rva0087F0B0CopyAA@@...` | `_STL::__copy_backward_ptrs<GeometryShape*, GeometryShape*>` |
| 0x0087EF90 | 8 | `??1Rva0087EF90Named@@QAE@XZ` | `GeometryShape::~GeometryShape()`, a jmp to the name's destructor at +0x1C |

**Template, from BFME 1 retail.** Each member body is what the vendored STLport
`stl/_vector.h` emits for a 0x24-byte element, with no hand-written body:
`resize(size_type, _Tp)` takes the element by value (retail pushes 0x24 bytes),
calls `erase(begin() + n, end())` or `insert(end(), n - size(), x)` and destroys
the by-value copy; `resize(size_type)` builds a default element in that slot and
forwards. Compiling `m_shapes.resize(1)` in GeometryInfo::set
(game/Libraries/Source/geometry/Geometry.cpp) emits all fifteen as COMDATs, with no hand-written body, and each is byte-exact
at its retail address outside the relocation slots (tools/probe.py, every byte
of every size in the table). `_M_insert_overflow` needs STLport's static-library
configuration (`_STLP_USE_STATIC_LIB`): retail inlines the node allocator's
128-byte test there. Retail's call graph agrees: 0x00880260 calls 0x0087FB90
and 0x0087FDC0; 0x0087FDC0 calls 0x0087EFA0, 0x0087EAA0, 0x0087E9B0, 0x0087F020
and 0x0087FBE0; 0x0087FB90 calls 0x0087EA20.

**Receiver, from BFME 1 retail.** The receiver is the vector at
GeometryInfo+0x2C: the matched `GeometryInfo::set` (0x008804E0) calls
0x00880400 with `lea esi,[edi+0x2C]`, and `GeometryInfo::DoXfer` (0x00880600)
calls it on the same member. The default element the one-argument resize builds
(type 0, three 1.0f, a zeroed triple, a null string, a set byte at +0x20) is the
default shape the matched GeometryInfo constructors build.

**Element name.** `GeometryShape` is the spelling the matched
`?rva0087ED00@GeometryShape@@QBEMXZ` rows already carry for this element; it is
this project's name, not an EA one. The `_STL::vector` and member names are
STLport's own.
