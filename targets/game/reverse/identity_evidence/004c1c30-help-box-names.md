# Names used by the exact body at 0x004C1C30

The banked attempt `targets/game/reverse/attempts/0x004c1c30.cpp` was a two-argument Zero Hour `ControlBar` method. The exact body replaces it.

- Owner: the landed caller 0x004C1320 passes four `UnicodeString` references to slot +0x0C of the object built by 0x004C1B60, and the body ends in `ret 16`. The object's table is 0x010FD964, whose class is `Rva004C1B60Adapter` in `ControlBarRva004C1B60.cpp`. It is not a `ControlBar`: `this+4` holds the owner, `this+8` the window and `this+0xC` the command button. Hence `ControlBar` becomes `Rva004C1B60Adapter` and the method keeps its address.
- `getNameAndDescription` in the attempt stood for the callee at thunk 0x00046C18 (body 0x0013E4D0). The exact body passes it one `AsciiString` only, so the old name does not describe it, and it keeps its address.
- `tools/ilt_oracle.py check` confirms, with the signatures used here, `getThingTemplate` (0x000205CC), `getTextLabel` (0x00045949), `getDescriptionLabel` (0x00021D0F), `isScienceDisabled` (0x000412BD) and `isScienceHidden` (0x0001BD06).
- The checker also pairs the attempt's `isEmpty` with the new declaration of `rva0013E4D0`. Those are different functions: `isEmpty` is still used under its own name in the exact body.
