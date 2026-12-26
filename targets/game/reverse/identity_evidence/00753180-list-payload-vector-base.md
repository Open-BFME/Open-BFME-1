# 0x00753180 and 0x00753170: base of the vector in List00754E70's payload

Facts from BFME 1 retail:

- `List00754E70::insertDefault` (0x00754E70) copy-constructs its 12-byte node
  payload through ILT 0x000494AE -> 0x00753C60, a vector copy constructor with
  a four-byte element stride.
- 0x00753C60 calls ILT 0x00004AF7 -> 0x00753180 with the element count and the
  source allocator: `_Vector_base(size_t, const allocator &)`, 130 B, `ret 8`.
  It is that body's only caller.
- 0x00753180 calls ILT 0x00042A82 -> 0x00753170, the 11-byte
  `_STLP_alloc_proxy(const allocator &, pointer)` that stores the null
  end-of-storage pointer. A second caller, 0x00753620, is another vector body.

STLport emits exactly these two bodies when `List00754E70InsertDefault.cpp`
instantiates `vector<Element00754E70 *>`; both match retail. The element's EA
name is unknown: `Element00754E70` is the address-derived name already used
there. It replaces the generator's `Gen_t_00753180_p4cd` and `Gen_00753170`.
