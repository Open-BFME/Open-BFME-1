# Argument order of the shared-edge counter at 0x0075C690

The helper has internal linkage. Its only callers are the three calls in the
1,500-byte body at 0x00763AC0, and VC7.1 gave it a private register convention.

- Old name: `?Rva0075C690CountSharedEdges@@YAHHPBURva0075C690PackedEntry@@PBHHH@Z` at 0x0075C690.
- New name: `?Rva0075C690CountSharedEdges@@YAHHHPBURva0075C690PackedEntry@@HPBH@Z` at 0x0075C690.

The helper's own 125 bytes match with either argument order, so the old order was
not proven by them. The caller decides it. With the helper in the caller's source
and the order (first vertex, second vertex, entries, entry count, remap), the
whole body at 0x00763AC0 matches with 0 of 1,500 raw bytes different. With the old
order (entry count, entries, remap, first vertex, second vertex) the same source
gives 1,490 bytes and different saved registers and stack slots.

The base name keeps its address form. Both rows now come from one source file,
because the private convention needs the helper and its caller together.
