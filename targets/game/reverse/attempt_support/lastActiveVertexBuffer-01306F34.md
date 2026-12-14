# dir32 repair: ?lastActiveVertexBuffer@@3PAUShadowBuffer007BC270@@A (VA 0x01306F34)

Baseline line: body_guard_baseline.csv `dir32,0x01306F34,...` (queue item "no source spells"; the
owner is W3DVolumetricShadow.cpp, where the variable is `static LPDIRECT3DVERTEXBUFFER8`, and the
extern consumer is W3DVolumetricShadowRenderDynamicMeshVolume.cpp:148).

Goal: give the datum one non-static definition (type ShadowBuffer007BC270*) plus a data row.

Findings (build.py, claude-sonnet-5-5, 2026-12-14):
- Static plus casts to/from ShadowBuffer007BC270* in W3DVolumetricShadow.cpp: 67/67 match (types are free).
- Any external linkage (definition in either TU, extern in the other) makes
  W3DVolumetricShadow::RenderMeshVolume (register swap edi/ebx for vbSlot and index, 168 bytes differ)
  and W3DVolumetricShadowManager::renderShadows (the `lastActiveVertexBuffer=NULL` store lands
  before the `mov ebp,[ebp]` load; retail stores after the cmp) fail byte comparison.
- Swapping the two statements in renderShadows, and hoisting ibSlot above `if(!vbSlot)`: no effect on the
  register swap. Retail therefore compiles these bodies with the datum behaving as a file-local.
- Conclusion: the datum is probably a file-static in retail's main TU; the other TU's extern name is a
  mis-spelling to retire (use an address-named reference or a separate owner), not a datum to define.

Also checked: CRC::_Table (0x012D9DF0) and other `@@0` private statics cannot be probed by
add_data_match (`_cpp_data_access` rejects private access digit 0).
