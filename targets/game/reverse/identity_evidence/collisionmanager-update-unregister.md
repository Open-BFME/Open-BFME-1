# CollisionManagerImpl method identities

## Update at 0x009A4A30

Replace `?bfmeGoCGD@BfmeThingCGD@@QAEXXZ` with
`?Update@CollisionManagerImpl@@QAEXXZ` at 0x009A4A30 (41 bytes).
The BFME 1 WorldBuilder chain alignment in `ea_evidence.csv` names
CollisionManagerImpl::Update. Its placement agrees with the path string
at WorldBuilder VA 0x012860A0. The game facade's virtual update at
0x009A2560 loads the pointer at +0x0C and jumps directly here.
When the first word is nonzero this body sets the busy byte at +0xC06D,
calls 0x009A2FE0, CollisionManagerImpl::UpdateSort at 0x009A3AD0 and
0x009A30B0, then clears the byte. The final RET is at 0x009A4A58.
BfmeThingCGD is a partial view of the same receiver. Its two contact
passes retain their existing ledger names.

## UnRegisterObject at 0x009A36F0

Replace `?apply@Rva009A36F0Owner@@QAEXPAVRva009A36F0Param@@@Z` with
`?UnRegisterObject@CollisionManagerImpl@@QAEXPAVRva009A36F0Param@@@Z`
at 0x009A36F0 (117 bytes). The WorldBuilder chain alignment names
CollisionManagerImpl::UnRegisterObject. Retail 0x009A25A0 forwards
the implementation at +0x0C and one argument. The two-word delegate at 0x009A2380 also calls this function
at +6 with the second word as the parameter. The implementation
destructor calls this function at 0x009A465A with the source attached
to the head record. It obtains that record through slot +0x1C and
clears the association through slot +0x18. It reads the same busy byte
as Update. When busy it queues the record on the dirty list at +8.
Otherwise it unlinks the record at 0x009A3630 and destroys it through
0x009A2390. Both paths pop one argument and the final RET 4 ends at
0x009A3765 exclusive. Keep the opaque argument type and the separate
unlink helper view. The window names in the 0x0028B810 caller are
historical aliases for the pinned delegates.

## References and limits

Open-BFME-2 e2e99959
`Code/Libraries/Source/collisionmanager/CollisionManagerImpl.cpp`
places Update and the UnRegisterObject declaration on the same class.
BFME2-Rebuild d4b755ce
`src/Code/Libraries/Source/collisionmanager/collisionmanager_impl.cpp`
records the 117-byte UnRegisterObject at donor RVA 0x007592E0.
GeneralsMD has no equivalent source unit. Both method names come from
the BFME 1 EA records corroborated by the game call paths. Neither
donor supplies BFME 1 pins, offsets or argument type identities.
MSVC 7.1 /O2 /Ob1 /MD /EHsc reproduces both bodies, including the
direct UpdateSort call. The destructor and virtual update retain the
same call sites and destinations.

## Class comparison in the caller

Both types already exist in both snapshots. The cast to CollisionManagerImpl for UpdateSort disappears when the caller becomes CollisionManagerImpl::Update. Only the calls to the two unchanged contact passes now need casts to their existing BfmeThingCGD view.
