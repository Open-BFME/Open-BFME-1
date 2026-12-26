# 0x0065CA50 is a ThreadClass::Thread_Function override

Vtable `0x0111988C` holds, in order, the deleting destructor `0x00654890`,
`ThreadClass::Execute` `0x009DB650` and `0x0065CA50`. Slot 2 of a `ThreadClass`
table is `Thread_Function`, so the body is that virtual override and no longer
the non-virtual `dispatchEvents`.

Lead, not applied: the class called `BFMENetworkBackend` is probably EA's
`PSThreadClass`. `ilt_oracle` confirms `??1PSThreadClass@@UAE@XZ` at
`0x006541B0`, `??_GPSThreadClass@@UAEPAXI@Z` at `0x00654890` and
`?Thread_Function@PSThreadClass@@UAEXXZ` at `0x0065CA50`, all exact. The rename
belongs to the naming lane.
