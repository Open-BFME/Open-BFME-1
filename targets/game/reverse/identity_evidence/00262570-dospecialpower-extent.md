# RVA 0x00262570: ManTheWallsSpecialPower::doSpecialPower, extent 630 bytes

`?doSpecialPower@ManTheWallsSpecialPower@@EAEXI@Z`. The dump row `?d_00262570@@YAXXZ` claimed 624 bytes.

## Extent

Retail's epilogue runs past the old end:

- `+0x266` restores `fs:[0]` (seven bytes);
- `+0x26D` is `add esp, 0x98`, six bytes, `+0x26D..+0x272`. The 624-byte claim ends at `+0x270`, inside this instruction;
- `+0x273` is `ret 4`, three bytes, so the body ends at `+0x276`, which is 630 bytes.

`INT3` padding follows. The jumps to the shared epilogue at `+0x248` come from inside the body, and no other row starts between `0x002627E0` and the padding.

## Identity

The matched constructor `0x00260600` installs the table `0x010B5D30` at `+0x10`. Slot 11 of that table reaches this body through ILT `0x000197EA`. The thunk table confirms the private virtual spelling with an unsigned argument and contradicts the public, protected and non-virtual spellings and the `int` argument. Zero Hour's `SpecialPowerModuleInterface::doSpecialPower(UnsignedInt)` gives the signature. Open BFME 2's `ManTheWallsSpecialPower.cpp` has the same control flow in its counterpart at `0x004C799B`.
