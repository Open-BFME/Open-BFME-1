# The creation helper calls 0x00132200, not Thing::setTransformMatrix

`Rva001D9630CreationHelper.cpp` declared an inline `Thing::setTransformMatrix`
that forwarded to `rva00132200`. The out-of-line copy of that wrapper was a
five-byte jump under the name of a different function.

- Retail's two call sites in `0x001D9630` (at `+0x3E5` and `+0x812`) resolve to
  `0x00132200`, the matched `?rva00132200@Thing@@QAEXPBVMatrix3D@@@Z`.
- `?setTransformMatrix@Thing@@QAEXPBVMatrix3D@@@Z` is the matched 220-byte body
  at `0x00132350` in `Thing.cpp`.

The two bodies differ, so the call sites now name the function they reach.
