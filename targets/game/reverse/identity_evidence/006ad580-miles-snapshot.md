# MilesAudioManager Snapshot ownership

The constructor at RVA 0x006B0E00 +0x39 and destructor at 0x006ACF50
+0x2B both store VA 0x0111C0AC at this +8. Four ILT entries precede a
zero word at 0x0111C0BC and the primary vtable at 0x0111C0C0.
The two tables share the same deleting destructor after adjustment.
All four names below fit their exact BFME 1 ILT slots.

## Slot 0 at ILT RVA 0x0002298A

The 8 bytes at 0x006AD580 subtract 8 from ECX and jump to 0x0003BCAA.
The next byte is INT3. That jump reaches the first entry in the primary
table, RVA 0x006AF7B0, whose 30-byte scalar deleting destructor calls
the complete MilesAudioManager destructor via 0x0002C95D, conditionally
deallocates the receiver and returns with ret 4. In the constructor object
MSVC emits ??_EMilesAudioManager@@W7AEPAXI@Z with a REL32 to the weak
??_EMilesAudioManager@@UAEPAXI@Z spelling of the scalar deleting destructor.
This replaces ?handle@Rva006AD580@@W7AEXXZ, a synthetic adjustor with
an untyped override. Its old name contradicts the ILT slot.

## Slot 1 at ILT RVA 0x00009C0A

?LoadPostProcess@MilesAudioManager@@MAEXXZ at 0x006AA940 replaces
?resolve@ResolveAudioPointers006AA940@@QAEXXZ. The old placeholder
contradicts the slot. The 439-byte body resolves each transferred pointer
through 0x0018ED80, copies its float, clears the temporary vector and
lookup tree, and ends with a non-returning XferException throw.
Its Snapshot receiver is eight bytes into the manager. Offsets +0x62F,
+0x954, +0xAD4, +0xAE0 and +0xAEC therefore select the constructor's
flag +0x637, mutex +0x95C, vectors +0xADC and +0xAE8, and map +0xAF4.
The two-word element view follows this function's loads and stores.

## Slots 2 and 3

ILT 0x000306D4 reaches 0x00696360, which loads the MilesAudioManager
string at VA 0x0111BF98 and returns. Its six bytes and the confirmed
?GetSnapshotName@MilesAudioManager@@MAEPBDXZ fit the shared Snapshot
contract. ILT 0x00003080 reaches the matched DoXfer(Xfer &) at
0x006B4D30. The protected access and reference argument are confirmed
by the BFME 1 ILT and its recovered body.

Open-BFME-2 e2e99959 Code/GameEngineDevice/Include/MilesAudioDevice/
MilesAudioManager.h has conditional Snapshot declarations and a pointer
argument. BFME2-Rebuild d4b755ce include/MilesAudioDevice/
MilesAudioManager.h uses lower-case loadPostProcess. The BFME 1 table,
shared snapshot.h and actual provider bytes determine these declarations.

## Exception lifetime in slot 1

The failure path at VA 0x00AAAAD8 constructs an XferException at a stack
address with tag 5 and a null format. Constructor 0x00DD6220 stores the tag
at +4 and clears the text pointer at +0. The final call at 0x00AAAAF2
passes the same stack address and 0x011DFE5C to the throw helper through
0x00DF6D00. The runtime owns the unwind, with no second automatic destructor.
The retail catchable type at VA 0x011DFE34 describes an eight-byte
XferException with copy constructor 0x00465C50. Its throw record selects
unwind destructor 0x00465C70. The storage and explicit runtime call follow
XferListAsciiStringUINT.cpp at f644879203. The existing data row proves
only the first four bytes of that record. This verifies the reference and
the code sequence, without proving a complete linked runtime record.
