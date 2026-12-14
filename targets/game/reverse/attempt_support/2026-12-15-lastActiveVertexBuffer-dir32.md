# lastActiveVertexBuffer dir32 debt (VA 0x01306F34), worker 46, claude-sonnet-5-5

Baseline line: `dir32,0x01306F34,?lastActiveVertexBuffer@@3PAUShadowBuffer007BC270@@A`
("nothing in the ledger owns 0x01306F34"). The reader is
W3DVolumetricShadowRenderDynamicMeshVolume.cpp (`extern ShadowBuffer007BC270*`);
the only definition is a file-static `LPDIRECT3DVERTEXBUFFER8` in W3DVolumetricShadow.cpp:188.

Tried: define it non-static as `ShadowBuffer007BC270 *lastActiveVertexBuffer` in
W3DVolumetricShadow.cpp with casts at the two assignment/compare sites (lines 1326-1327),
`add_data_match.py --va --size 4` accepted the row (zero-filled 4 B). Build of the TU then
fails two rows: RenderMeshVolume (jz displacement 0x233 vs retail 0x23b, register shift
`lea edi` vs `lea ebx` from +0x14 on) and renderShadows. Both cast placements (cast on
the RHS only, or on both sides) give the same result. Hypothesis (not measured): external
linkage stops MSVC treating the cache as unaliased, changing allocation in RenderMeshVolume.

Open: the retail home TU for the datum is unknown; a second TU defining it (so the static
in W3DVolumetricShadow.cpp stays file-local) or a different type spelling is the next lever.
Everything reverted; no source, data row or baseline line changed.

Other lines examined (not landable cheaply): CRC::_Table (private static, data_rows grammar
refuses private access); gameWindowFieldList (retail table has a WINCLASS entry
-> Rva004867A0 and every pointer needs a global ledger-named parser, ~29 static parsers in
GameWindowManagerScript.cpp); Beacon getModuleNameKey nk/$S guard (dir32_addresses holds stale
getClassMemoryPool names for 0x012F7020/24; retire needs a data row for the function-static,
which data_rows cannot name); g_rva012F0770 (conflicts with TheBfmeObject_00C6FE50, size 8 vs 12).
