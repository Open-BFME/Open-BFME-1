# SList<TagBlockIndex>::Node destructor: 0x009ED2F0

The 8-byte row at 0x009ED2F0 is `?invoke@Rva009ED2F0@@QAEXXZ`, an address-derived
stand-in from the member-offset tail-thunk family. Its real identity is
`??1Node@?$SList@VTagBlockIndex@@@@QAE@XZ`, the node destructor the
`SList<TagBlockIndex>::Remove_All` unit already declares out of line.

## Target evidence (BFME 1 retail 1.03)

1. The body is `add ecx,8 / jmp 0x00C87940` (8 bytes); 0x00C87940 is
   `?releaseBuffer@?$StringBase@D@@AAEXXZ`. So the function releases the string
   member at +8 of the object.
2. The upstream node layout is `{ Node *Next; Node *Prev; T Data; }`
   (`inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib/LISTNODE.H`,
   the layout the sibling unit cites): two pointers, then the payload at +8. For
   `T = TagBlockIndex`, whose payload is an AsciiString, `ecx+8` is exactly the
   payload a node destructor releases.
3. `game/GameEngine/Source/Common/SListTagBlockIndexRemoveAllThunk.cpp` is the
   only unit that references the symbol: it instantiates
   `SList<TagBlockIndex>` (`?Remove_All@?$SList@VTagBlockIndex@@@@UAEXXZ`, matched)
   and declares `Node::~Node()` out of line, which is this body. It carried an
   `/alternatename` because nothing defined the dtor; `link_queue.csv` rank 371
   charges that.
4. `symbols.csv` already pins the name at this address
   (`??1Node@?$SList@VTagBlockIndex@@@@QAE@XZ,0x009ED2F0`, "Open-BFME5 SList
   TagBlockIndex node destructor"). `ilt_oracle.py check` reports the address
   UNTESTABLE (not a thunk target), so the pin is the strongest naming evidence
   available and the tooling cannot contradict it.

## Body and boundary

The stand-in reproduced the same 8 bytes; the entry became the node destructor,
which reaches the same payload through the same tail jump. Extent 8 bytes, ending
at the compiler's `int3` padding.

## Verification

`add_match.py '??1Node@?$SList@VTagBlockIndex@@@@QAE@XZ' 0x009ED2F0 8
game/GameEngine/Source/Common/MemberOffsetTailThunks.cpp --replace-rva 0x009ED2F0
--correct-identity '?invoke@Rva009ED2F0@@QAEXXZ' --identity-evidence <this file>`
re-ran `./build.sh` on the family TU: 212/212 rows (211 unchanged by the edit
before the repoint, measured), scoped byte verification OK.
`SListTagBlockIndexRemoveAllThunk.cpp` then verifies with the `/alternatename`
deleted, and rank 371's `unresolved` line is gone.
