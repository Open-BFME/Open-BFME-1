# CollisionManager data ownership

## BFME 1

WorldBuilder 1.03 embeds `Libraries/Source/collisionmanager/collisionmanager_data.cpp`
at VA 0x01285EF0. The constructor references the path at VA 0x00E27059
and writes the last two words of the record at 0x00E2718B and 0x00E27196.
The coordinate update references the same path at 0x00E271F0 and tests
the cached word at +0xA0 at 0x00E27212. See the game file anchors for
0x009A2240 and 0x009A2390 in `ea_evidence.csv`.

In retail 1.03, the allocation at 0x009A29A0 supplies a 0xA4-byte
record to 0x009A2240. Its first two pointers are the manager and source.
The live and dirty lists use back-pointers at +8 and +0x10. The six
0x14-byte endpoints start at +0x24 and end at +0x9C. They store the
record pointer, tag and value at +8, +0xC and +0x10. The constructor
sets tags 1, 0, 3, 2, 5 and 4. UpdateSort at 0x009A3AD0 reads these
endpoints as three pairs, calls 0x009A2420 and uses the dirty links.

The 33-byte unlink function at 0x009A2320 includes the store at
0x009A2339 and returns at 0x009A2340. The EA run entry at the store
does not establish another function. The routine at 0x009A2350 inserts
the dirty link. The short forwarder at 0x009A2380 uses the record's
first two pointers to call 0x009A36F0. The deleting wrapper at
0x009A2920 calls the same destructor at 0x009A2390 that the removal
path uses. These relationships support grouping all seven functions.

The 0xC070 allocation in CollisionManager at 0x009A25B0 holds a separate
implementation. The old ledger spelling Rva009A45A0CollisionData appears
on two different layouts. The per-record destructor here unlinks the
0xA4 object. The larger implementation has its own destructor at
0x009A4620. The two allocations must not share a layout.

## Reference comparison

BFME2-Rebuild d4b755ce groups the corresponding unlink, dirty insert,
unregister and coordinate helpers under
`src/Code/Libraries/Source/collisionmanager/collisionmanager_data.cpp`.
Its `include/collisionmanager/CollisionManager.h` describes the same
two-link convention. Open-BFME-2 e2e99959 also carries the data unit in
`Code/Libraries/Source/collisionmanager/`. The 343-byte BFME 2
coordinate routine is different from the 252-byte game routine here.
GeneralsMD has no corresponding CollisionManager library source.
The file grouping is supported by those references. Layout, code and
all addresses above come from BFME 1.

## Verification

MSVC 7.1 with /O2 /DNDEBUG /MD /EHsc matches all seven functions in the
combined source and all three remaining functions in the mixed file.
The scoped rehome check verified both methods from the dirty-list unit,
both destructor entries and the coordinate method before removal.
