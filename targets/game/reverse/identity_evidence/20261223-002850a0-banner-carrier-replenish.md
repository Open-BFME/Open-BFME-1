# 0x002850A0: the banner carrier's replenish scan

Row: `?rva002850A0@BannerCarrierUpdate@@QAEXXZ`, 479 bytes, in place of the byte
dump.

- `BannerCarrierUpdate::update` (0x00285300) calls it through the thunk
  0x0003767D on its own `this`. The body reads +4 as module data and +8 as the
  object, as that update does.
- It is BFME 2's `BannerCarrierUpdate::rva004973CF` step for step: the scan
  within ScanHordeDistance (+0x3C), the UnitSpawnFX at +0x34, and
  ReplenishAllNearbyHordes at +0x39. That name is address-derived, so this is.
- The incremental link table contradicts `BannerCarrierUpdate` for this
  spelling; the class rests on the caller.
