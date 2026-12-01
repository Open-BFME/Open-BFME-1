# NetWrapperCommandMsg's destructor is public (both digits)

Retail was linked `/INCREMENTAL`, so an external function's 5-byte thunk slot
fixes the hash bucket of its decorated name (`window/B ~ 2.5e-4`; read the way
`tools/ilt_guard.py` reads it -- the `check` CLI re-bases RVAs above 0x401000, so
the ledger's own integer RVA is the authority).

| body | rva | CONFIRMED | CONTRADICTED |
| --- | --- | --- | --- |
| `??1NetWrapperCommandMsg@@UAE@XZ` | 0x00673E20 | p=6.52e-04 (exact) | `@@MAE` |
| `??_GNetWrapperCommandMsg@@UAEPAXI@Z` | 0x00674670 | p=1.30e-03 (exact) | `@@MAEPAXI` |

The class is declared by the donor header's `MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE`,
so the `protected:` digit is the header's, not retail's. `NetCommandMsg.cpp` is
the unit that emits both bodies, so the access is bridged there only
(`#define protected public` around the one include, per `docs/shape_levers.md`);
`./build.sh` reports `Functions: OK 41/41`, so both bodies are byte-identical and
only their names moved.

The same bridge re-spells the *unrowed* base destructor `??1NetCommandMsg`. That
is not cosmetic: the file's ICF-alias row `??1NetAckBothCommandMsg@@UAE@XZ`
(7 bytes, 0x006737E0) records `object-symbol=??1NetCommandMsg@@MAE@XZ`, so its
object symbol had to follow the base spelling in the same edit
(`tools/ilt_repair.py rewrite_ledger(..., names=...)`). `??1NetCommandMsg` itself
has no ledger row, so no identity claim moves with it.

Both rows were renamed IN PLACE and tombstoned. The seven units that include the
header and touch the class stay green: `Functions: OK 236/236` across NetPacket.cpp,
NetPacket_ConstructBigCommandPacketList.cpp, NetPacketCommandBodies.cpp,
NetPacket_addCommandFamily.cpp, NetCommandMsg_ctors.cpp,
native_connection_timing.cpp and NetCommandWrapperList.cpp.
