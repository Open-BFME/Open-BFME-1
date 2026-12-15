# Link queue #222, #223, #224: private vftable views have too few slots

Census 89c4774b53 (index fetched 2026-12-14 22:11). All three rows are the same
cause: the TU's private class view declares fewer virtuals than retail's
vftable, so the emitted COMDAT is not retail's body. Facts below are from retail
.rdata (RVA = dir32 - 0x400000), not donor source.

## #222 ??_7DebugDisplayInterface@@6B@ (RVA 0x00D0F898)
- Retail: 12 slots; slot 0 dtor thunk, slots 1..11 all _purecall (0xC8C500).
- Fix tried (patch alongside this note): add 11 pure virtuals to the TU-local
  DebugDisplayInterface in W3DDebugDisplay.cpp. link_check --census-only then no
  longer flags the interface vftable; it flags ??_7W3DDebugDisplay@@6B@ instead
  (0 -> 0 bytes still).
- Remaining: ??_7W3DDebugDisplay (0xD1E2D0) has 13 slots: dtor, 11 ILT slots shared
  with ??_7DebugDisplay (0xD0F8D4), slot 12 = ILT 0x1A965 -> drawText 0x6E6D30.
  DebugDisplay's 13th slot (idx 12) is _purecall. ILT targets of slots 1..11:
  0x4125D0 (unledgered), 0x641A->0x5BD160, 0x4ABFB->FUN_009bd090,
  0x385B4->0x5BD0B0 (getCursorXPos), 0x4208C->0x5BD0C0 (getCursorYPos),
  0x2C85E, 0x412E0->0x5BD0E0, 0x75C2, 0x33965, 0x1B59A, 0x1172F->0x5BD050 (reset).
  Slot names/mangling (printf, setCursorPos, getWidth, ...) need ILT-confirmed
  identities before a TU-local DebugDisplay can declare them without unresolved
  externals. The DebugDisplay.cpp comment's slot numbering has the extra slot
  at idx 1 or 2 (setCursorPos is idx 3).

## #223 ??_7FXNugget@@6B@ (RVA 0x00CF23A0)
- Retail: 5 slots [dtor thunk, _purecall, 0x43F238 (ILT->0x427C30 doFXObj),
  _purecall, 0x42CA1B]. Slot 4 is identical in all 16 derived vftables, so it is
  a base-class method; its ILT targets 0x4287A0, which the ledger names
  ?bfmeCheckETF@BfmeHostETF@@ (BfmeConv1984.cpp): a wrong-class identity that
  must be repaired before FXNuggetDestructor.cpp can declare the slot. Slot 3 is
  a pure virtual whose name is unknown.

## #224 ??_7OneRingPenaltyUpdateModuleData@@6B@ (RVA 0x00CC0408)
- Retail: 17 slots (all ILT thunks), TU-local Snapshot view has 4. 13 slot
  identities are unproven.
