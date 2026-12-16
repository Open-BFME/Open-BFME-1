# 0x00450270 is Image::setFilename

Facts from BFME 1 retail evidence:

- `symbols.csv` pins `?setFilename@Image@@QAEXVAsciiString@@@Z` to ILT
  0x00008C15, and the ILT's `jmp` lands on 0x00450270 (gen-thunk row
  `?j_00008c15@@YAXXZ`, target FUN_00850270 = RVA 0x00450270).
- Both matched callers that construct an `Image` and set its file name call
  ILT 0x00008C15 right after `setName` (ILT 0x0003EDBA -> 0x000C2420):
  `getMapPreviewImage` at 0x004516E0 and `_bfme_createMapPictureImage` at
  0x00520BB0. Both pass the image path that the ZH twin (MapUtil.cpp
  `getMapPreviewImage`) passes to `Image::setFilename`.
- The 75-byte body assigns its by-value AsciiString argument through
  StringBase<char>::set (0x00887C90) into `this+8` and destroys the argument
  (0x00887940). In the matched Image layout +8 is `m_filename` (vptr at +0,
  `m_name` at +4; Image.cpp's field table parses "Texture" into m_filename).
- It is the twin of `Image::setName` at 0x000C2420 (same 75-byte shape at
  +4), which BFME also moved out of the header.

Placement: 0x00450270 lies just below `copyFromBigToDir` 0x004508D0 and
`getMapPreviewImage` 0x004516E0, so the body lands in MapPreviewImage.cpp.

Retired placeholder: `?bfmeSet@Gen00450270@@QAEXVAsciiString@@@Z`
(Bfme7NarrowSetterHeads.cpp), whose own notes said the owner was unrecovered.
