# 0x009ED4A0: iterator advance of the asset registry's pointer queues

AssetManagerImpl::UpdateActiveAssets (0x009EFF50) walks the seven
`deque<Rva009EF0D0Element *>` queues at +0x78 and calls 0x009ED4A0 at
0x009F0234, 0x009F0281, 0x009F0562 and 0x009F05B5. The body is
`_Deque_iterator_base<T>::_M_advance` for a four-byte element. The ledger names
it for `int`, whose instantiation has the same bytes and is folded with this
one, so both names are true. The same element type is already pinned at
0x009EF0D0, 0x009EF140 and 0x009EE360 for the other members of this deque.

pin-identity-override: ?_M_advance@?$_Deque_iterator_base@PAVRva009EF0D0Element@@@_STL@@QAEXH@Z 0x009ED4A0 caller=0x009EFF50 pointer-element instantiation folded with the int one; the matched caller's relocations name it
