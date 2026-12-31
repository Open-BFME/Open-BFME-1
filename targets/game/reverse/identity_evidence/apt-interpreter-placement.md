# Apt action handler placement

BFME 1 WorldBuilder stores the path
`Z:\LOTR\Code\Libraries\Source\Apt\AptActionInterpreter.cpp` at VA
`0x0127FD88`. Its code reads an opcode at `0x00DB08B0` and references
that path at `0x00DB08C6`. The table belongs in the same directory as the
existing CallFrame and ImplementsOp handlers. Counting files alone favored
the reconstructed `EA/Apt` directory.

## Reproducing the comparison

Use BFME 1 retail 1.03 and its WorldBuilder. All addresses below are VAs.

| Image | Dispatch instruction | Entry for opcode i |
|---|---|---|
| Retail | `0x00CCCF8B`, call through EAX scaled by 4 | handler at `0x012D5A68 + 4*i` |
| WorldBuilder | `0x00DB8164`, compare EDI, then `0x00DB8195`, call through EDI scaled by 8 | opcode at `0x013F8978 + 8*i`, handler at the next dword |

For each index from 0 through 0xB8, compare the retail pointer with the
editor's pair. All 54 empty retail slots correspond to `{0xFFFFFFFF, 0}`.
The 131 remaining editor entries record their own index. Each image has
131 distinct nonzero targets. Subtract the retail image base of 0x00400000
from each live retail pointer to look up its function row.

The following hex slots moved with this group. Each retail row already
names an AptActionInterpreter member except 69, whose file has direct
`wb1` evidence at RVA `0x008D1CA0`. The comparison establishes the
handler's role in dispatch. It does not assign a method name or establish
an original filename for each fragment.

    00 08 09 0A 0B 0C 0D 0E 0F 10 11 13 18 2B 30 3F 44
    45 49 4A 4D 60 61 62 63 64 66 69 81 87 8A 96 9F

The cleanup routines for 45 and 69 follow the retail unwind maps of
their respective parents. A separate sprite routine at RVA `0x008D2130`
has direct evidence for `Apt/AptCharacterInstSprite.cpp`. Its two
cleanup routines follow that parent. Verify all four with
`tools/eh_state_pins.py` on the rebuilt objects.

BFME2-Rebuild `d4b755ce` groups handlers in
`src/Code/Libraries/Source/Apt/AptActionInterpreter.cpp`. Open-BFME-2
`e2e99959` also has `Code/Libraries/Source/Apt/AptActionInterpreterBitwise.cpp`.
These corroborate the directory. All slot numbers and addresses above
come from BFME 1.
