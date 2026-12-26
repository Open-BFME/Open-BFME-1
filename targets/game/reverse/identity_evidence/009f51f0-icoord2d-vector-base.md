# 0x009F51F0: _Vector_base<ICoord2D>(size_t, const allocator&)

Facts from BFME 1 retail:

- `PartitionManagerImpl::SetTreeDepth` (0x009F59D0, matched) builds a local
  vector through 0x009F51F0, fills it with zeroed 8-byte elements, passes it to
  `vector<ICoord2D>::operator=` (0x009F5810) and destroys it inline.
- `operator=` takes `const vector<ICoord2D> &`, so the local is a
  `vector<ICoord2D>` and 0x009F51F0 is its `_Vector_base` size constructor.
- 0x009F51F0 has 130 bytes and two callers, 0x009F59D0 and 0x009F54E0, both in
  partitionmanager.
- 0x009F51F0 initializes its end-of-storage member through 0x009F4AA0 (11 B),
  which stores its second argument and drops the first: the
  `_STLP_alloc_proxy<ICoord2D *, ...>` constructor of the same base.
- `vector<ICoord2D> fresh(count, value)` compiled from the vendored STLport
  gives both 0x009F59D0 (308 B) and 0x009F51F0 (130 B) exactly.

The earlier name spelled the element `Gen_t_009f51f0_p8cd`, a placeholder from
`game/gen_small/tgrid_123.cpp`.

## 0x009F51C0: _Vector_base<ICoord2D>(const allocator&)

- 0x009F51C0 (37 B, `ret 4`) zeroes start and finish and calls 0x009F4AA0, the
  proxy constructor 0x009F51F0 also calls.
- The proxy template is parameterized by the element pointer, and retail was
  linked without identical-COMDAT folding, so one proxy body means one element
  type for both callers: ICoord2D.
- The former name, `_Vector_base<Drawable *>` in GameClient.cpp, rested on byte
  placement alone. The body has no caller in retail and lies between
  partitionmanager bodies, not among GameClient's.

pin-identity-override: ??0?$_STLP_alloc_proxy@PAUICoord2D@@U1@V?$allocator@UICoord2D@@@_STL@@@_STL@@QAE@ABV?$allocator@UICoord2D@@@1@PAUICoord2D@@@Z 0x009F4AA0 caller=0x009F51F0 the matched _Vector_base<ICoord2D> size constructor calls this body as its end-of-storage proxy
