# STLport 4.5.3 FILE stream buffers

The BFME 1 vtable slots below are RVAs relative to image base 0x00400000.
The old names describe temporary stand-ins. Each correction retains the
same range and has a distinct slot or constructor call site.

- 0x0083FB60 (97 bytes)
  `?bfmeBaseTL@BfmeThingTL@@QAEPAV1@PAXH@Z` to
  `??0?$basic_streambuf@DV?$char_traits@D@_STL@@@_STL@@IAE@PAU_iobuf@@0@Z`
- 0x00840010 (20 bytes)
  `?Rva00840010Invalid@@YG?AURva00840010Pair@@HHH@Z` to
  `?seekoff@?$basic_streambuf@DV?$char_traits@D@_STL@@@_STL@@MAE?AV?$fpos@H@2@JHH@Z`
- 0x00840030 (20 bytes)
  `?Rva00840030Invalid@@YG?AURva00840030Pair@@HHH@Z` to
  `?seekpos@?$basic_streambuf@DV?$char_traits@D@_STL@@@_STL@@MAE?AV?$fpos@H@2@V32@H@Z`
- 0x00840110 (35 bytes)
  `?bfmeGetHU@BfmeThingHU@@QAEHXZ` to
  `?uflow@?$basic_streambuf@DV?$char_traits@D@_STL@@@_STL@@MAEHXZ`
- 0x00849970 (32 bytes)
  `?bfmeInitTL@BfmeThingTL@@QAEPAV1@PAX@Z` to
  `??0stdio_streambuf_base@_SgI@@QAE@PAU_iobuf@@@Z`
- 0x00841060 (25 bytes)
  `??0Rva00841060Owner@@QAE@PAX@Z` to
  `??0stdio_istreambuf@_SgI@@QAE@PAU_iobuf@@@Z`
- 0x00849BF0 (49 bytes)
  `?bfmeGoTTE@BfmeThingTTE@@QAEHXZ` to
  `?underflow@stdio_istreambuf@_SgI@@MAEHXZ`
- 0x00849C30 (21 bytes)
  `?getc00849C30@Rva00849C30Owner@@QAEHXZ` to
  `?uflow@stdio_istreambuf@_SgI@@MAEHXZ`

## Evidence in BFME 1

The narrow basic_streambuf vtable at 0x00D2EBD4 is installed at +0x0e
in 0x0083FB60. That constructor accepts two FILE pointers. The zero
arguments select internal buffers at +0x0c and +0x2c. The call at +0x2b
constructs locale at +0x4c via 0x00832120. The mutex at +0x50 is initialized
twice, by its constructor and the explicit initialization. The declaration
order and field layout agree with inputs/vendor/stlport/stl/_streambuf.h.
The previous anonymous lists and flag were an ABI approximation.

The narrow vtable contains 0x00840010 at +8 and 0x00840030 at +0x0c,
between the matched setbuf and sync. The vendor header orders these as
seekoff and seekpos. Their identical 20-byte bodies alone cannot distinguish
them. Each returns fpos(-1) through the hidden result pointer with 16 bytes
of stack cleanup. The slot at +0x20 is 0x00840110. It calls underflow through
+0x1c, returns EOF unchanged, or decrements FILE::_cnt and consumes the
unsigned byte at FILE::_ptr. The member holding the get area is at +4.

The input and output constructors at 0x00841060 and 0x008410A0 call
0x00849970 with a FILE pointer. That function passes the pointer and
zero to 0x0083FB60, stores the pointer at +0x54 and writes the base
vtable at 0x00D2FBDC. The input constructor replaces it with the pinned
stdio_istreambuf vtable at 0x00D2F27C. Its +0x1c slot is 0x00849BF0
(getc and conditional ungetc via the MSVCR71 import slots 0x013593F8
and 0x0135950C). The adjacent +0x20 slot is 0x00849C30 (getc only).
Both access +0x54. These operations and their order match the virtual
members declared in inputs/vendor/stlport/stdio_streambuf.

## Cross-check

Open-BFME-2 e2e99959950e6eebfe1ced5663aa05de320afc52,
Code/Libraries/Source/WWVegas/WWLib/stlport_stdio_streambuf.cpp and
vendor/stlport-4.6/src/streambuf.cpp, and BFME2-Rebuild
d4b755ce67119375ac0f7d1961fd510738682628,
src/stlport-4.6/STLport-4.6/src/{streambuf,stdio_streambuf}.cpp
support the roles. Their version and fgetc spelling do not establish
BFME 1 import targets. BFME 1 uses its own 4.5.3 headers and getc.

The static streambuf build removes incidental allocator instantiations.
The already compiled RvaMapIndexAsciiString.cpp emits the same header
copies of __new_alloc::allocate and deallocate as the previous unit,
including the operator new and delete REL32 relocations at +1 and +6.
They retain 0x0082AD80 (5 bytes) and 0x0082AD90 (12 bytes). These
are separate from the node allocator methods at 0x0082E540 and 0x0082E5F0.
