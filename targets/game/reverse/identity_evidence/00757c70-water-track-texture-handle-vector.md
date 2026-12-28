# 0x00756D90..0x00757E20: `vector<BFMEWaterTrackTextureHandle>`

Two of these bodies were filed as copies of `vector<AsciiString>` and one as an
AsciiString `_Construct`. They belong to W3DLaserDraw's texture vector.

- The oracle contradicts the AsciiString names here
  (`pin-candidates-op1-batch3-oracle.md`, `pin-candidates-op1-batch4-oracle.md`).
  The AsciiString vector is elsewhere: `push_back` 0x000638C0, `_M_insert_overflow`
  0x00063700, whose element copy 0x000620B0 calls the StringBase copy constructor
  0x00887B60.
- 0x00756D90, the element copy here, copies one pointer and runs
  `inc word ptr [eax+4]`. That is TextureClass's 16-bit reference count, not a
  string copy.
- 0x007578F0 (`_M_clear`) destroys each element through 0x0005CC00, which calls
  TextureClass::Release_Ref.
- 0x00757C70 is called from `W3DLaserDraw::W3DLaserDraw` (0x00757E70) at +0x189,
  where the constructor appends the handle that `BFMEGetWaterTrackTexture`
  returned to `m_textureVector`. The only other caller is `push_back` 0x00757E20.
- 0x00756DB0 and 0x00756DF0 are the `__uninitialized_copy` and
  `__uninitialized_fill_n` loops over the same element: each calls 0x00756D90.
- tu_map.csv already assigns 0x00757C70 to W3DLaserDraw.cpp, whose constructor
  follows these bodies directly.

With the constructor appending the handle itself instead of casting the vector to
`vector<AsciiString>`, its own unit emits all six templates, and each equals
retail's bytes: 25, 45, 41, 81, 268 and 62.

`AsciiStringInsertOverflowShim` was pinned to 0x00757C70 for a forwarding shim that
no source has any more. The pin is gone.

pin-identity-override: ?_M_insert_overflow@?$vector@VBFMEWaterTrackTextureHandle@@V?$allocator@VBFMEWaterTrackTextureHandle@@@_STL@@@_STL@@IAEXPAVBFMEWaterTrackTextureHandle@@ABV3@ABU__false_type@2@I_N@Z 0x00757C70 caller=0x000112C0 the matched ILT thunk row in AsciiStringVectorInsertThunk000112C0.cpp jumps to the body by this name; the W3DLaserDraw constructor calls that thunk at +0x189 to append a BFMEWaterTrackTextureHandle to m_textureVector
