# 0x0072B580: BFME form of W3DTerrainBackground::fillVBRecursive

- `W3DTerrainBackground::doTesselatedUpdate` (0x0072C7F0) calls the body twice through ILT 0x0000FA29 with ecx = this, first with a null index buffer to count and then to fill. The body calls itself and `advanceLeft` (ILT 0x0003B034), as Zero Hour's `fillVBRecursive` does.
- The body takes seven stack arguments (`ret 1Ch`); Zero Hour's method takes six. The added second argument is the height record buffer passed on to `getTriangleIntersection` (0x00729F60).
- `tools/ilt_oracle.py check` contradicts `fillVBRecursive` at 0x0000FA29 with the integer, `VertexFormatXYZDUV2 *` and `Vector3 *` spellings of that argument, and with Zero Hour's six-argument signature.
- So the retail name is not known. The row keeps the address-derived spelling already pinned in `symbols.csv` and used by `W3DTerrainBackgroundTesselatedUpdate.cpp`: `?rva0072B580@W3DTerrainBackground@@IAEXPAGHHHH0AAH@Z`. The attempt file's `fillVBRecursive` was the Zero Hour name for the role, not a proven name.
