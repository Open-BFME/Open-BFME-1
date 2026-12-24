# 0x0005C110 family: ATL::CImage

`Rva0005C110Surface` was an address name for the class with vtable 0x01073740.
It is `ATL::CImage` from the VS2003 `atlimage.h`:

- the genuine header, compiled in the WinMain unit, emits the constructor
  (0x0005C110, 90 bytes), `Destroy` (0x0005E160, 48 bytes), the destructor
  (0x0005EC20, 134 bytes) and the scalar deleting destructor (0x0005FA60,
  30 bytes), and all four equal retail outside relocated words;
- WinMain (0x000600F0) builds this object on its stack, inlining the same
  constructor, and passes it as `this` to 0x00060010, the matched
  `ATL::CImage::Load(LPCTSTR)`;
- 0x0005FA60 is slot 0 of the vtable, through ILT 0x0002C18D, which the
  constructor installs; `CImage` has one virtual function, its destructor;
- the critical section at 0x0134FB1C and the count at 0x0134FB34 are the
  header's static `CInitGDIPlus` data, used by the constructor and destructor.

The vtable record at 0x01073740 therefore takes the name `??_7CImage@ATL@@6B@`.

The count and the token live in the header's `CInitGDIPlus` object. Its
`DecreaseCImageCount` (0x0005C020, 65 bytes) also comes out of the header with
retail's bytes and calls `GdiplusShutdown` when the count reaches zero.

| RVA | old name | name |
|---|---|---|
| 0x0005C110 | `??0Rva0005C110Surface@@QAE@XZ` | `??0CImage@ATL@@QAE@XZ` |
| 0x0005E160 | `?reset@Rva0005C110Surface@@QAEXXZ` | `?Destroy@CImage@ATL@@QAEXXZ` |
| 0x0005EC20 | `??1Rva0005C110Surface@@UAE@XZ` | `??1CImage@ATL@@UAE@XZ` |
| 0x0005FA60 | `??_GRva0005C110Surface@@UAEPAXI@Z` | `??_GCImage@ATL@@UAEPAXI@Z` |
| 0x0005C020 | `?release@Rva0005C020Token@@QAEXXZ` | `?DecreaseCImageCount@CInitGDIPlus@CImage@ATL@@QAEXXZ` |
