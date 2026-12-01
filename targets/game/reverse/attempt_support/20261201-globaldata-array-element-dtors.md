# GlobalData's three array-element destructors: measured, then refused

2026-12-01, squad38, worktree squad-38, census 2026-11-30 16:46 at 0f9e00a444.

## What the unit still blocks on

`game/GameEngine/Source/Common/GlobalDataDestructor.cpp` holds the matched
939-byte `??1GlobalData@@UAE@XZ` (0x00084030) plus five `??_M @YGXPAXIHP6EX0@Z@Z`
calls (the C++ array-destructor iterator). Three private element views are
declared and never defined, so each one is an unresolved name:

    ??1GdCoordSlot@@QAE@XZ          m_coords[3]                  (+0xa04)
    ??1GdElemSlot@@QAE@XZ           m_elemD0/D1/D2[18]           (+0x224/+0x4ac/+0x734)
    ??1GdAsciiStringElem@@QAE@XZ    m_vertexWaterAvailableMaps[4] (+0x9c)

## The measurement (tools/dis_retail.py 0x84030 939)

The iterator's fourth argument is the element destructor, pushed as a DIR32:

    +02a6 push 0x41364c  -> ??_M(ptr=[esi+0xa04], size 0xC, count 3,  dtor=0x1364C)
    +02c0 push 0x4128fa  -> ??_M(ptr=[esi+0x734], size 0x24, count 0x12, dtor=0x128FA)
    +02da push 0x4128fa  -> ??_M(ptr=[esi+0x4ac], ...)
    +02f4 push 0x4128fa  -> ??_M(ptr=[esi+0x224], ...)
    +032e push 0x40d828  -> ??_M(ptr=[esi+0x9c], size 4, count 4, dtor=0xD828)

So the addresses the three names were missing are 0x0001364C, 0x000128FA and
0x0000D828. Pins were written for exactly those addresses.

## Why it was reverted instead of landed

`ilt_guard` (pre-commit) refused all three decorations:

    pins 0x0001364C ??1GdCoordSlot@@QAE@XZ
        outside every window of the target's slots 15067:10940-10946
    pins 0x000128FA ??1GdElemSlot@@QAE@XZ
        outside every window of the target's slots 14385:10555-10558
    pins 0x0000D828 ??1GdAsciiStringElem@@QAE@XZ
        outside every window of the target's slots 10247:8334-8336

A cross-check agrees the two non-string addresses are not element destructors
in the ledger either:

    0x0001364C  ?j_0001364c@@YAXXZ  target 0x0045BC40  = ?resetCamera@View@@UAEXPBUCoord3D@@HMM@Z (3 B)
    0x000128FA  ?j_000128fa@@YAXXZ  target 0x00083450  = ?Rva00083450Return@@YAXXZ (1 B)
    0x0000D828  ??1BFMERetailAsciiString@@QAE@XZ  -> 0x0005EE90 = ??1AsciiString@@QAE@XZ (5 B)

Only the third one is a destructor body. Either the two ILTs are reused
(array destructors whose target rows are still wrong), or retail's `??_M`
argument for these two arrays is a different address that our disassembly pass
mis-resolved.

## What the next agent needs

- Do not simply re-pin these three names on 0x1364C/0x128FA/0xD828: ilt_guard
  refuses them and the refusal is recorded (`re_log.py`, verdict `blocked`,
  `blocker=identity/ilt-oracle`).
- The productive next step is to establish what 0x0045BC40 and 0x00083450
  really are (both rows look like 1-3 byte stubs, which cannot destroy a
  0xC-byte coordinate triple or a 0x24-byte slot), then either fix those rows
  or pin the element views at the true element-destructor bodies and confirm
  them with `tools/ilt_oracle.py check NAME 0xRVA` before rebuilding.
- The `??1GdAsciiStringElem` case is the cleanest: the element destructor is
  AsciiString's own body (0x0005EE90). Pinning it there changes the matched
  body's DIR32 argument from 0x40D828 to 0x405190, so the row must be
  re-verified after the change rather than assumed.
