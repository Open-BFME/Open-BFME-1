# CollisionManager count map emissions

This extends 009a4740-collision-count-map-family.md. The key type is
the existing BFME 1 address-based sub-object view. The count walk at
0x009A4740 uses one local map of these pointers to unsigned counts.
It iterates the map, clears it between tables, inserts via operator[]
and destroys it. Its matched calls and 0x18-byte node allocation
identify the specialization independently of the generated placeholders.

## Targets and ordering

The game EA file runs place all seven bodies in collisionmanager_impl.cpp.
Each ends before INT3 padding. A scan of the game's direct calls, jumps
and absolute pointers found an incoming edge only for the base destructor.
The other six are emitted template copies. Neither the old generated
template arguments nor their guessed constness establish their identity.

The two 20-byte preincrement and predecrement methods call different
targets, RVAs 0x0082B870 and 0x0082B8E0 respectively. The nonconst
iterator of the count map emits both, in the same sequence as the game
comparator, iterator constructors and pair helpers. The two tree
constructors allocate 0x18 bytes through 0x0082E540. The tree constructor
pops two arguments and the default map constructor pops none.
The destructor at 0x009A4010 has its retail unwind handler at
0x00C60288. The cleanup at 0x00C60280 jumps to 0x009A3840, where
the tree base frees the 0x18-byte sentinel via 0x0082E5F0.

Both clears call the matched 0x009A34A0 erase for this specialization.
Their own 51 bytes and target cannot distinguish map from tree.
The assignment is a structural inference from the complete emission
sequence. Only one ordering preserves the independently anchored
base destructor between them. The original isolated count file and
the combined implementation produce the same order under MSVC 7.1.
Swapping the clears would invert both of their positions relative to
the base destructor and the associated node factory and find methods.
The latter methods are supporting sequence evidence only.

| RVA | Role | Isolated COFF section | Combined COFF section |
|---|---|---:|---:|
| 0x009A2CB0 | iterator increment | 21 | 105 |
| 0x009A2E90 | iterator decrement | 69 | 157 |
| 0x009A34A0 | erase | 97 | 216 |
| 0x009A3520 | construct pair | 101 | 222 |
| 0x009A3800 | tree clear | 107 | 236 |
| 0x009A3840 | tree base destructor | 109 | 238 |
| 0x009A3FB0 | map clear | 121 | 252 |
| 0x009A4010 | tree destructor | 125 | 256 |
| 0x009A40C0 | tree constructor | 130 | 260 |
| 0x009A4130 | insert | 134 | 266 |
| 0x009A41E0 | unique insert | 136 | 268 |
| 0x009A42E0 | map constructor | 140 | 274 |
| 0x009A4350 | hinted unique insert | 144 | 278 |
| 0x009A46A0 | map insert | 146 | 280 |
| 0x009A46C0 | map indexing | 148 | 282 |

The isolated source is Rva009A4740CollisionDataCount.cpp at 7ff8db83f8.
The combined source keeps static STLport, /O2 /Ob2 /EHs and the retail
insert layout. Section numbers describe the two observed objects only.
The old and new object symbols agree on the seven selected methods.

Open-BFME-2 e2e99959 has the analogous count walk at 0x0075A1A0
in Code/Libraries/Source/collisionmanager/CollisionManagerImpl.cpp.
BFME2-Rebuild d4b755ce groups the implementation at
src/Code/Libraries/Source/collisionmanager/collisionmanager_impl.cpp.
Neither donor supplies the game placements. GeneralsMD lacks the library.
