# GameLogic snapshot transfer and its two hash table walks

The secondary Snapshot table at VA 0x010EB560 has slot 3 pointing through ILT 0x000464BB to RVA 0x00391C40. The Win32-derived table confirms the slot. The RET and following INT3 establish the 2323-byte extent. The ILT check confirms `?DoXfer@GameLogic@@MAEXAAVXfer@@@Z`. The previously banked transfer in `targets/game/reverse/attempts/0x00391c40.cpp` reproduced the instructions but used a const buildable-table begin and address-derived functors.

The retail CALL instructions at +0x487 and +0x6A7 reach ILTs 0x0000C702 and 0x00004C41, whose jumps enter 0x00388070 and 0x003880E0. Both walks call **nonconst** STLport hashtable begin. The returned iterator converts to a const_iterator in each loop. In the BFME 1 GameLogic constructor the +0x0C table maps AsciiString to BuildableStatus and the +0x20 table maps AsciiString to const CommandButton*. Both use rts::hash and rts::equal_to. The map declarations in GameLogicConstructor.cpp and the two for-loops in Zero Hour GeneralsMD/Code/GameEngine/Source/GameLogic/System/GameLogic.cpp support the roles. The donor Open-BFME-2 at 147fd3e52 uses rts::equal_to for the buildable map in Code/GameEngine/Source/GameLogic/System/GameLogic.cpp. BFME2-Rebuild at 910e37523 instead uses _STL::equal_to in include/GameLogic/GameLogic.h. BFME 1's ILT contradicts the latter spelling for 0x00388070.

The existing BFME 1 GameLogic.cpp object defines both native nonconst begin instantiations and reproduces all 78 bytes at each address with zero relocations. The old Player.cpp entries used the same int/Relationship instantiation as object-symbol for both distinct bodies. The matched 2323-byte caller now emits the corresponding two native begin relocations at +0x488 and +0x6A8. Checking their exact compiler-emitted names with ilt_oracle.py returns CONFIRMED (exact) at their respective targets. The old const buildable begin name is CONTRADICTED.

- 0x00388070 proposed replacement (reverted): `tg_00388070` with `?begin@?$hashtable@U?$pair@$$CBVAsciiString@@W4BuildableStatus@@@_STL@@VAsciiString@@U?$hash@VAsciiString@@@rts@@U?$_Select1st@U?$pair@$$CBVAsciiString@@W4BuildableStatus@@@_STL@@@2@U?$equal_to@VAsciiString@@@5@V?$allocator@U?$pair@$$CBVAsciiString@@W4BuildableStatus@@@_STL@@@2@@_STL@@QAE?AU?$_Ht_iterator@U?$pair@$$CBVAsciiString@@W4BuildableStatus@@@_STL@@U?$_Nonconst_traits@U?$pair@$$CBVAsciiString@@W4BuildableStatus@@@_STL@@@2@VAsciiString@@U?$hash@VAsciiString@@@rts@@U?$_Select1st@U?$pair@$$CBVAsciiString@@W4BuildableStatus@@@_STL@@@2@U?$equal_to@VAsciiString@@@6@V?$allocator@U?$pair@$$CBVAsciiString@@W4BuildableStatus@@@_STL@@@2@@2@XZ`.
- 0x003880E0 replaces `tg_003880e0` with `?begin@?$hashtable@U?$pair@$$CBVAsciiString@@PBVCommandButton@@@_STL@@VAsciiString@@U?$hash@VAsciiString@@@rts@@U?$_Select1st@U?$pair@$$CBVAsciiString@@PBVCommandButton@@@_STL@@@2@U?$equal_to@VAsciiString@@@5@V?$allocator@U?$pair@$$CBVAsciiString@@PBVCommandButton@@@_STL@@@2@@_STL@@QAE?AU?$_Ht_iterator@U?$pair@$$CBVAsciiString@@PBVCommandButton@@@_STL@@U?$_Nonconst_traits@U?$pair@$$CBVAsciiString@@PBVCommandButton@@@_STL@@@2@VAsciiString@@U?$hash@VAsciiString@@@rts@@U?$_Select1st@U?$pair@$$CBVAsciiString@@PBVCommandButton@@@_STL@@@2@U?$equal_to@VAsciiString@@@6@V?$allocator@U?$pair@$$CBVAsciiString@@PBVCommandButton@@@_STL@@@2@@2@XZ`.

## Caller verification and remaining dependencies

On BFME 1 a437a4558, using the native table declarations and both nonconst begin calls reproduces all 2323 bytes with 79 relocations. The more specific checked-in BuildableStatus enum header preserves the result. The ordinary add_match gate reports Functions OK 1/1 and all three string literals verified, then fails DIR32 on the four throw operands (+0x2D3, +0x33F, +0x5AC, +0x7EE). The caller was reverted by the tool. The two begin rows pass the complete GameLogic.cpp byte check.

The COFF defines `__TI1?AVXferException@@` as a 16-byte .rdata section. Its relocations at +4 and +12 refer to the XferException destructor and its catchable-type array. The BFME 1 retail dwords at VA 0x011DFE5C are 0, 0x00440804 (destructor ILT), 0, 0x011DFE54 (array). symbols.csv already identifies the native descriptor at RVA 0x00DDFE5C. data_rows.csv currently owns just the first four bytes there as `?g_guardTargetTypeThrowInfo@@3HA`, defined as an int in Rva001D48A0Xfer.cpp. The one-owner data rule prevents adding the actual descriptor beside that row. Using the four-byte object as a complete throw descriptor would leave both nonzero pointers outside its storage.

## Resolved: the throw descriptor and the 0x00388070 pin (landed)

Both remaining prerequisites are now settled, and `?DoXfer@GameLogic@@MAEXAAVXfer@@@Z` is a
matched 2323-byte row in `game/GameEngine/Source/GameLogic/System/GameLogicDoXfer.cpp`.

**ThrowInfo ownership.** A plain `throw XferException(...)` makes MSVC emit its own
`__TI1?AVXException@@` COMDAT and DIR32-reference it, which the ledger rejects because
`data_rows.csv` already owns VA 0x011DFE5C as `?g_guardTargetTypeThrowInfo@@3HA`. The landed
body follows the sibling TUs (`SequentialScript_xfer.cpp`, `TeamInQueueXfer.cpp`,
`PlayerListXfer.cpp`, `BoneFXUpdateXfer.cpp`, `Rva001D48A0Xfer.cpp`): it declares
`extern int g_guardTargetTypeThrowInfo;`, constructs `XferException` in place into POD storage
(`Rva00391C40ErrorStorage`, two words) and calls `_CxxThrowException(&error,
&g_guardTargetTypeThrowInfo)`. The storage is scoped inside each `if (!entry)` block, not at
function scope: function scope grows the frame to `sub esp, 0x4c` and shifts 72 stack offsets,
while block scope reproduces retail's `sub esp, 0x44` exactly.

**The 0x00388070 pin.** The earlier attempt to correct the *ledger row* `tg_00388070` was
refused by the pin-delta guard, which is a different check from adding a pin. The landed change
adds a `symbols.csv` **pin** for the native nonconst buildable-map `begin` at 0x00388070, which
the guard admits by proof ("a real name the ILT CONFIRMS over rivals that are placeholders or
ILT-refuted"). The facts, measured on this checkout:

- the compiler-emitted name from `GameLogicDoXfer.cpp` is ILT **CONFIRMED** (exact,
  p_false 1.96e-04) at 0x00388070 and **CONTRADICTED** at 0x003880E0;
- the rival `family-emit shared callee` pin at 0x00388070 is ILT **CONTRADICTED** there;
- the COMDAT my object emits is byte-identical to retail's 78 bytes at 0x00388070, with zero
  relocations;
- no `functions.csv` row and no source file under `game/` references the rival pin name, so
  retiring it has no live consumer to break.

The 0x00388070 ledger row itself still reads `tg_00388070` with a `Relationship` object-symbol;
correcting that row is a separate identity change and is not part of this landing.
