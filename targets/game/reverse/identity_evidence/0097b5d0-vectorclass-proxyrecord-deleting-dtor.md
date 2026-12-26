# 0x0097B5D0 is VectorClass<ProxyRecordClass>'s deleting destructor

The ledger named the 72-byte body at `0x0097B5D0`
`??_GProxyArrayClass@@UAEPAXI@Z`. That name belongs to `0x0097C9B0`.

Retail bytes that decide it:

- `0x0097B5D0` stores vftable `0x0113EBAC`, releases the array at `+0x04` when
  the flag at `+0x0D` is set, clears `+0x0D` and `+0x08`, then tests the
  deleting flag. That is `VectorClass<T>::~VectorClass` inlined into its
  scalar deleting destructor: Vector, VectorMax, IsAllocated.
- `??0?$VectorClass@VProxyRecordClass@@@@QAE@HPBVProxyRecordClass@@@Z`
  (`0x0097B320`) stores the same table `0x0113EBAC`, and
  `dir32_addresses.csv` records it as `??_7?$VectorClass@VProxyRecordClass@@@@6B@`.
  Slot 0 of that table is `0x0097B5D0`; slot 2 is the matched
  `?Resize@?$VectorClass@VProxyRecordClass@@@@`.
- Slot 0 of `0x0113EBCC`, recorded as
  `??_7ProxyArrayClass@@6B?$VectorClass@VProxyRecordClass@@@@@`, is
  `0x0097C9B0`: 30 bytes that call the matched `??1ProxyArrayClass@@UAE@XZ`
  (`0x0097C9D0`) and then operator delete.

`hlod.cpp` compiles both deleting destructors byte-exactly from the upstream
class definitions, so it owns both rows. The `0x0097C9B0` row keeps its address
name with that object symbol, because the pin `??_EProxyArrayClass@@UAEPAXI@Z`
(the weak alias its adjustor thunk `0x0097B7B0` reaches) already names the body. The record
`??_7ProxyArrayClass@@6B@` = `0x0113EBAC` in `dir32_addresses.csv` gives
ProxyArrayClass its base's table. No unit references it any more; it stays
because `dir32_record.py retire` refuses while the class name is in use.
