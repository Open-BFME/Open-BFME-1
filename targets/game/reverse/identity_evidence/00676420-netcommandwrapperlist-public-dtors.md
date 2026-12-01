# NetCommandWrapperList's two classes have public destructors

Retail was linked `/INCREMENTAL`, so an external function's 5-byte thunk slot
fixes the hash bucket of its decorated name (`window/B ~ 2.5e-4`;
`tools/ilt_oracle.py check NAME RVA`). All eight readings below are *exact* slot
matches, so the access digit is measured, not guessed:

| body | rva | CONFIRMED | CONTRADICTED |
| --- | --- | --- | --- |
| `??1NetCommandWrapperListNode@@UAE@XZ` | 0x00676420 | p=3.26e-04 | `@@MAE` |
| `??1NetCommandWrapperList@@UAE@XZ` | 0x00676570 | p=4.57e-04 | `@@MAE` |
| `??_GNetCommandWrapperListNode@@UAEPAXI@Z` | 0x00676740 | p=1.30e-03 | `@@MAEPAXI` |
| `??_GNetCommandWrapperList@@UAEPAXI@Z` | 0x00676820 | p=1.17e-03 | `@@MAEPAXI` |

Both destructors are declared by the memory-pool glue macro, so the digit is an
artifact of the donor header, not a reconstruction choice. `NetCommandWrapperList.cpp`
already carries a TU-local `#undef MEMORY_POOL_GLUE_WITHOUT_GCMP` (the de-pooled
`operator delete` the file needs), so the destructor's access moves there: its
`protected:` before `virtual ~ARGCLASS();` becomes `public:`. The override is
TU-local and the file's other 17 rowed bodies are untouched -- `./build.sh`
reports `Functions: OK 21/21`, and the four callers outside the file
(`NetCommandWrapperList_getReadyCommands.cpp`, `ConnectionManagerConstructor.cpp`,
`ConnectionManagerLifecycle.cpp`, `native_connection_timing.cpp`) stay green:
`Functions: OK 57/57`.

The four rows were renamed IN PLACE with `tools/ilt_repair.py` `rewrite_ledger`
(never delete+add) plus its `tombstone`, so a union merge of an earlier branch
cannot resurrect the `@@MAE` spellings. `pin_consistency --check` is OK and
`ilt_guard --prune-baseline` drops the four BASELINE keys.
