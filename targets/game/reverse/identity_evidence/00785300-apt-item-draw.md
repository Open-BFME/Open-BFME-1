# 0x00785300: item draw behind the APT queue flush

- The queue flush 0x00785FD0 calls ILT 0x00049062 for each queued item with the
  item in ECX. That ILT jumps to 0x00785300. The ledger recorded the target as
  `?cleanup@Rva00785FD0Item@@QAEXXZ`; the row keeps that name.
- 0x00785230 (ledger `?bfmeGoRD@BfmeThingRD@@QAEPAPAXPAPAX@Z`) stores one
  reference in a caller-supplied slot and returns the slot. 0x00785300 calls it
  through ILT 0x0003B90D with ECX = shape and one pushed stack address, then
  keeps an unwind state for the slot and releases it at the end. That is a
  member returning a class with a destructor by value, so this caller needs the
  second spelling below; both name the same body.

pin-identity-override: ?bfmeGoRD@BfmeThingRD@@QAE?AVRva00785300TextureRef@@XZ 0x0003B90D caller=0x00785300 same body as bfmeGoRD(void **); the caller owns the returned reference and destroys it
