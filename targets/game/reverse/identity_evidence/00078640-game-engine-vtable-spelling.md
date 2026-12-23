# GameEngine constructor: class spelling

Target: `??0GameEngine@@QAE@XZ`, RVA `00078640`, 502 bytes.
`tools/ilt_oracle.py check '??0GameEngine@@QAE@XZ' 0x78640` returns
CONFIRMED (exact), so the class is GameEngine.

The body stores vtable `01075BC8` at `00078675`. `dir32_addresses.csv` records
that address as `??_7Rva0006B690TailDtor@@6B@`, the spelling of the matched
destructor `0006B690` in `VptrTailJumpDestructors.cpp`, which stores the same
table. `dir32_record_guard` allows one name per address, so the constructor
that stores the table has to use the recorded class name.

The member names of the earlier attempt are unchanged. The class spelling can
go back to GameEngine in one step with the vtable record and the destructor.
