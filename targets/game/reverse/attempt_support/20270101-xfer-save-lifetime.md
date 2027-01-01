# XferSave constructor and destructor identity

Based on BFME 1 2d6c4f7cce and the XferSave::Open consolidation.
The current Gen_009D83D0 rows remain byte matched. This attempt concerns
their identity and placement only.

## BFME 1 evidence

WorldBuilder 1 associates 0x009D83D0 (137 bytes) with
`XferSave::~XferSave` in `Libraries/Source/xfer/xfer_save.cpp`.
At 0x009D8630 (140 bytes) the constructor installs VA 0x01144090,
initializes stream +4, flag +8 and vector +0x0C and initializes two sets
of 100 buckets at +0x18 and +0x2C. Both the writer and Gen_009D83D0
measure 64 bytes in class_contract. The deleting destructor at 0x009D86C0
(30 bytes) calls the same destructor and conditionally deletes the object.
The table shares endBlock, rva009D7DE0 and XferEnum with XferSave at
slots 6, 11 and 37. The same save, audio and living-world callers use
the constructor, Open and destructor. See also `../identity_evidence/xfer-save-open.md`.

## Trials

MSVC 7.1, private output, no changes to the symbol or address records.
For diagnostics only, the proposed names were resolved to the existing
addresses. The table address is a hypothesis in those comparisons.
With /DNDEBUG /MD /O2 the four save members and both destructors match
using the vector release and destructor table types from
Bfme5VectorMemberDtors.cpp. The constructor also matches separately
in BfmeConv881.cpp with the existing flags.

The companion `20270101-xfer-save-lifetime.patch` tests all seven together, retaining the two real
STLport hash_map members and vector from the constructor. The base has
the three typed slots above and the remaining slot bindings from the
original destructor. With /DNDEBUG /MD /O2 /EHsc /D_STLP_USE_STATIC_LIB,
six rows match. The destructor first differs at +47. Its two hashtable
destructor calls for Gen_t_009d8120_p12cd and Gen_t_009d80b0_p12cd do not
resolve to 0x009D7A70 and 0x009D82D0. Substituting Gen_t_009d7a70_p12cd
and Gen_t_009d82d0_p12cd respectively fixes both calls but breaks the
constructor at +86. Its _M_initialize_buckets providers at 0x009D7FA0
and 0x009D8010 then lack those bindings. Changing type names alone cannot
reconcile both sides. Prove a common pair of specializations with the
actual providers before attempting any pin changes.

The DIR32 check also reports VA 0x01144090 already recorded under
`??_7Gen_009D83D0@@6B@`. The retirement check requires a matched
`??_GXferSave@@UAEPAXI@Z` or equivalent deleting destructor and removal
of all live references to the original class. Coordinate all constructor,
destructor, unwind and table users before attempting the change. The
patch is a diagnostic for one translation unit, not a complete migration.

Open-BFME-2 e2e99959 `Code/Libraries/Source/xfer/XferSaveDeletingDtor.cpp`
and BFME2-Rebuild d4b755ce `include/Common/XferSave.h` support the
writer family. Their table and map types do not prove these BFME 1 symbols.
The earlier unused-declaration trial in
`20261120-both500-0045-deferred-contracts.md` did not test this merge.
