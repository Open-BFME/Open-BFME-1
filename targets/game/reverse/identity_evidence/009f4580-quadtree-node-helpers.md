# `0x009F4580`, `0x009F45D0`: STLport helpers of the 24-byte quadtree node

`_M_insert_overflow` of `vector<Rva009F56C0Element>` at `0x009F56C0` calls both bodies
directly: `0x009F4580` to copy the ranges on each side of the insertion point, and
`0x009F45D0` to fill the inserted elements. They are that vector's
`__uninitialized_copy` and `__uninitialized_fill_n`.

The rows were `tg_009f4580` and `tg_009f45d0`, aliases of `FlightDeckInfo`'s helpers,
whose code is the same because that element is also 24 bytes.
`BfmeP1050QuadtreeClosest.cpp` emits both under their own names, 75 and 71 bytes, equal to
retail outside relocations.

pin-identity-override: ??$__uninitialized_copy@PAURva009F56C0Element@@PAU1@@_STL@@YAPAURva009F56C0Element@@PAU1@00ABU__false_type@0@@Z 0x009F4580 caller=0x009F56C0 the matched vector insert calls this body directly by this name; the displaced alias spelled FlightDeckInfo, whose own helpers are 0x0022FE20 and 0x0022FE80

pin-identity-override: ??$__uninitialized_fill_n@PAURva009F56C0Element@@IU1@@_STL@@YAPAURva009F56C0Element@@PAU1@IABU1@ABU__false_type@0@@Z 0x009F45D0 caller=0x009F56C0 the matched vector insert calls this body directly by this name; the displaced alias spelled FlightDeckInfo, whose own helpers are 0x0022FE20 and 0x0022FE80
