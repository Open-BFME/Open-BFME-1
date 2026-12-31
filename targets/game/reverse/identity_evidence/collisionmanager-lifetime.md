# CollisionManager lifetime, Snapshot and statistics

## Evidence in the game and WorldBuilder

WorldBuilder.exe at VA 0x00E26E9D builds the owner with vtables
0x01285E9C and 0x01285E8C, and constructs its implementation at
0x00E2A840. Its destructor at 0x00E26F30 calls 0x00E2A8C0 on the
pointer at +0x0C. The two file strings are at 0x01285EF0 and
0x012860A0. The game has the same two-base shape. The game constructor
at RVA 0x009A25B0 writes 0x01141680 and 0x01141670 at +0 and +8.
It allocates 0xC070 bytes and calls 0x009A45A0 at 0x009A2611.
The name getter at 0x009A2670 returns the CollisionManager literal.

The main table contains the deleting destructor at 0x009A2730,
then init (0x009A2540), two inherited methods, reset (0x009A2550)
and update (0x009A2560). The secondary table starts with the
subtract-eight destructor thunk at 0x009A2650 jumping to 0x009A2730.
Its remaining three slots agree with the shared Snapshot declaration.
The no-argument return at 0x009A2660 is LoadPostProcess, the name
getter is GetSnapshotName and 0x009A2700 is DoXfer. The latter passes
a pair of version bytes (1, 1) to Xfer slot +0x28 and calls 0x009A2FC0
on [secondary this +4], the implementation. That helper passes a
second version pair to the same slot. Retain the helper's existing
identity. The delegate at 0x009A2580 loads [this +0x0C] like its
siblings and jumps to 0x009A2980. Keep its address in the method name.

The complete destructor at 0x009A2680 restores both of these vtables,
loads [this +0x0C] and calls 0x009A4620 before scalar deallocation and
base cleanup. The previous map view cannot explain the allocation,
the two tables or the calls to Update and UnRegisterObject. State 1
at the retail handler 0x00C6024F runs the 39-byte Snapshot cleanup at
0x00C60228. Use the compiler's state map for its local label.

## Implementation and records

The 117-byte 0x009A45A0 initializes table storage at +0x18 and
+0xAE10, with 0x2B7B and 0x493 slots. Their cursor words are at
+0xAE08/+0xAE0C and +0xC060/+0xC064. At +0xC068 the axis count
starts at 3. The next bytes are rebuild and busy. The matched
CollisionManagerImpl::UpdateSort and Update use these fields.
0x009A4740 walks both exact table ranges and counts both pointers
of each node. WorldBuilder's collisionmanager_stat diagnostics and
the map evidence in 009a4740-collision-count-map-family.md support
that role. Keep the address because the method spelling is unknown.

The 127-byte 0x009A4620 removes the root's source using
CollisionManagerImpl::UnRegisterObject, destroys the 0xA4-byte
record at 0x009A2390 and clears the embedded tables in reverse order.
The old record and implementation constructor names conflated two
different sizes and lifetimes. The nonvirtual deleting destructor
at 0x009A2520 calls exactly 0x009A4620, tests bit 0 and conditionally
calls operator delete before RET 4. MSVC emits it from delete m_data.
The facade's separate virtual deleting destructor instead calls
0x009A2680. No virtual pointer is added to the implementation.

## Placement and reference checks

The game EA file records place 0x009A45A0, 0x009A4620 and 0x009A4740
in collisionmanager_impl.cpp. Open-BFME-2 e2e99959 groups these
operations under Code/Libraries/Source/collisionmanager/CollisionManagerImpl.cpp
at donor RVAs 0x0075A000, 0x0075A080 and 0x0075A1A0. The donor keeps
separate views. The shared type here follows the BFME 1 callers,
field accesses and vtables. BFME2-Rebuild d4b755ce groups facade
functions in src/Code/Libraries/Source/collisionmanager/collisionmanager_data.cpp
as hypotheses. Placing the facade with its existing delegates there
is a structural inference. GeneralsMD lacks the corresponding library.

MSVC 7.1 /O2 /Ob2 /EHs with static STLport preserves the 750-byte
count walk and all eight map helpers. /Ob1 emits only 734 bytes.
The tail constructor preserves the three stores at +0xC068 and later.
Changing the implementation to /arch:SSE perturbs UpdateSort, the
endpoint sort and the contact pass. The facade uses the existing
BFME 1 SubsystemInterface, Snapshot and Xfer headers.

## Exact replacements

| Game RVA | Previous symbol | Verified symbol |
|---|---|---|
| 0x009A2520 | `??_GGen_dtor_009a2520@@UAEPAXI@Z` | `??_GCollisionManagerImpl@@QAEPAXI@Z` |
| 0x009A2540 | `?Rva009A2540Noop@@YAXXZ` | `?init@CollisionManager@@UAEXXZ` |
| 0x009A2550 | `?Rva009A2550Noop@@YAXXZ` | `?reset@CollisionManager@@UAEXXZ` |
| 0x009A2580 | `?forward@Rva009A2580Forward@@QAEXXZ` | `?rva009A2580@CollisionManager@@QAEXXZ` |
| 0x009A2650 | `?handle@Rva009A2650@@W7AEXXZ` | `??_ECollisionManager@@W7AEPAXI@Z` |
| 0x009A2660 | `?Rva009A2660Noop@@YAXXZ` | `?LoadPostProcess@CollisionManager@@UAEXXZ` |
| 0x009A2670 | `?name@Rva009A2670Named@@QBEPBDXZ` | `?GetSnapshotName@CollisionManager@@UAEPBDXZ` |
| 0x009A2680 | `??1Open2Store9A2680@@UAE@XZ` | `??1CollisionManager@@UAE@XZ` |
| 0x009A2700 | `?bfmeDescribe@Gen_009A2700@@QAEXPAVBfmeFlagTarget@@@Z` | `?DoXfer@CollisionManager@@UAEXAAVXfer@@@Z` |
| 0x009A2730 | `??_GOpen2Store9A2680@@UAEPAXI@Z` | `??_GCollisionManager@@UAEPAXI@Z` |
| 0x009A45A0 | `??0Rva009A45A0CollisionData@@QAE@XZ` | `??0CollisionManagerImpl@@QAE@XZ` |
| 0x009A4620 | `??1Rva009A4620CollisionData@@QAE@XZ` | `??1CollisionManagerImpl@@QAE@XZ` |
| 0x009A4740 | `?rva009A4740@Rva009A45A0CollisionData@@QAEXXZ` | `?rva009A4740@CollisionManagerImpl@@QAEXXZ` |

## Class and field comparisons

The former Rva009A2580Forward::forward was an anonymous delegation view. It jumps to markState3 on the implementation at +0x0C. Preserve the address on the real CollisionManager class as for 0x009A2570, since forward is a description shared by the five delegates.

The constructor clears the byte at +0xC06D. The existing Update method sets m_bfmeBusy there before the contact passes and clears it afterward. UnRegisterObject reads the same byte to decide whether to defer deletion. The other byte at +0xC06C is the rebuild flag.

The eight bytes of padding after the old implicit vptr are now the inherited subsystem name and the Snapshot base. The two vtable stores and the implementation pointer at +0x0C establish this layout. The unrelated m_bfmeHead remains in S3InsertAndDescribe.cpp.

The 72-byte nextNode and 69-byte nextNode2 compiler copies have no
relocations. A byte search of executable sections found no standalone
copy of either. The count walk inlines both cursor advances.

## Implementation helpers

The EA file runs place both 0x009A2FC0 and 0x009A3300 in the
implementation unit. The former receives the implementation pointer
from DoXfer. The latter is called from 0x009A3540 and 0x009A3630.
The lookup key spans 0x2C bytes and the stored link fields follow it.
See docs/shape_levers.md for the merged caller and callee checks.
