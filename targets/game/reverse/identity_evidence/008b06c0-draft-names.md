# 0x008B06C0: draft names replaced by the recorded names

The unmatched draft `attempts/0x008b06c0.cpp` invented address-derived names for
every type and global it touched. The matched body uses the names the ledger
already records at the same addresses. Each was read from retail's own bytes
(the relocated operand or call target at the given offset in the body).

| Draft name | Recorded name | Retail evidence |
|---|---|---|
| `AssociateInstance008B06C0` | `BfmeNodeDX` | caller at 0x008BEBF0 passes its `BfmeNodeDX`; pin `?finish008B06C0@BfmeNodeDX@@QAEXXZ` |
| `Value008B06C0` | `Rva008CF740Value` | arguments of the matched `Rva008CF740::run` (0x008CF740), called at +0x230 |
| `Value008B06C0` | `Rva00899C20Registry` | type of the global at 0x013387D8, read at +0xAC |
| `Value008B06C0` | `BfmeNode1279` | result type of the lookup at 0x0089CEF0 |
| `Table0089CEF0`, `find` | `BfmeLookup1279`, `bfmeLookup1279` | row at 0x0089CEF0, called at +0xB8, +0x141 and +0x1B4 |
| `Stack008B06C0`, `stack01338748` | `Rva008AE770Stack`, `Rva008AE770TheStack` | 0x01338748, used at +0x22C, +0x23B and +0x24B |
| `StringPool008B06C0` | `BfmeStringPool3AF0` | 0x01337A30, read at +0x1D2 |
| `KeyRecord008B06C0` | `BfmeSlot1220` | 0x012D5D50 (+4), read at +0x131; end at +0x153 |
| `Registry008B06C0` | `BfmeManager1282` | 0x013377D8, read at +0x270 |
