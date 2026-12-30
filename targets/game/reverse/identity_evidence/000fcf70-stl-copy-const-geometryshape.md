# _STL::__copy<const GeometryShape*, GeometryShape*, int> at 0x000FCF70 (was __copy_backward<GeometryShape*, GeometryShape*, int>)

The 123-byte body at 0x000FCF70 was matched under the mangled name of
`_STL::__copy_backward<GeometryShape*, GeometryShape*, int>`.

**Direction, from BFME 1 retail.** The body computes `(last - first) / 0x24`,
then assigns `*result = *first` and steps BOTH pointers up by 0x24 until the
count runs out, returning the advanced result. STLport's `__copy_backward`
steps both pointers down before each assignment. This is `__copy`. The matched
source said so itself: its loop was `++first, ++result` under the wrong name.

**Same bytes as the forward copy.** STLport's `__copy` instantiated over
GeometryShape from game/Libraries/Source/geometry/Geometry.cpp is byte-exact
at 0x000FCF70 outside the relocation slot (tools/probe.py, 123/123), and also
at 0x0087EA20, the copy inside the geometry unit that `vector::erase`
(0x0087FB90) calls. The real `__copy_backward` is the 132-byte body at
0x0087EAA0, which `_M_fill_insert` (0x0087FDC0) calls.

**Which instantiation.** Retail kept two copies of the forward body, so they
carry two names. The caller of 0x000FCF70 is `vector<GeometryShape>::operator=`
(0x000FF8F0), whose source range belongs to a const vector: STLport passes
`const_pointer` first/last there, giving `__copy<const GeometryShape*,
GeometryShape*, int>`. The GeometryRecord rows show the same pair
(0x000FC5D0 const, 0x000FCD80 non-const). The const/non-const split between
the two addresses is this inference; the bytes cannot tell them apart.
