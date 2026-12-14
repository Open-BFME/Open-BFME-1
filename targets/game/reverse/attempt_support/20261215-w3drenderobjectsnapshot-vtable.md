# W3DRenderObjectSnapshot vtable losers (link queue #112), blocked

Three TUs each emit a private `??_7W3DRenderObjectSnapshot@@6B@` COMDAT (retail 0x0111D024):
Rva006BCD80Constructor.cpp (ctor), Rva006BCE40Destructor.cpp (dtor), Rva006BCE40DeletingDestructor.cpp (`??_G`).

Tested (patch alongside, ctor and dtor only):
- `__declspec(novtable)` plus an explicit vptr store. The same-name extern needs the exact
  compiler type: `extern "C" void (__cdecl *const __identifier("??_7W3DRenderObjectSnapshot@@6B@")[1])(void);`
  (any other type gives C2372/C2373 against the implicit vftable). Ctor: 1/1 byte match, DIR32 OK.
- Dtor: the store schedules after the EH state store; reading `m_member` through `volatile` pointers and a
  volatile vptr store restores retail order. 1/1 byte match, DIR32 OK.
- Deleting dtor (30 B): blocked. MSVC emits `??_G` only alongside a vftable; novtable removes it
  ("symbol not found in object"), `delete p` does not bring it back.
- Alternative of a full 4-slot view so the emitted vtable equals retail: slot 2 is
  `?m@Gen_006bce00@@QAEIXZ` (0x006BCE00 gen-shim, not a W3DRenderObjectSnapshot member), so the vtable reloc
  cannot be spelled with the right name. Slots: 0x000484F0 (`??_G`), 0x00019AE7 (loadPostProcess), 0x0004A282, 0x0002DC45 (xfer).

Landing ctor/dtor alone gives no link gain while the `??_G` TU still emits the wrong copy, so nothing landed.
Row 87 skipped (stlport family owner). Row 71: same blocker as rank 82 (GiantBirdGuardMachine lookForInnerTarget
private PartitionFilter vtables); GiantBirdGuardIdleState.cpp only calls it.
