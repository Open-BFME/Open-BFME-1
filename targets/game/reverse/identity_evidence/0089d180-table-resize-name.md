# RVA 0x0089D180: hash table resize name

The old draft called this body `Rva0089D180Table::rebuild`, a guessed class and
method. No retail string or vtable gives either name. `symbols.csv` already pins
the address as `?rva0089D180@Rva8D0D80Table@@QAEXXZ`: the matched
`Rva8D0D80Table::rva0089D5B0` (0x0089D5B0) and `Rva8D0D80Table::add`
(0x0089D890) both call it with their own table in ECX, so it is a method of that
class. BFME 2 calls the counterpart `AptNativeHash::Expand`; the row keeps the
pinned name of this table's class.
