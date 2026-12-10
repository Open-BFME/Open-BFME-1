# 4-byte handle default constructor at RVA 006967A0

All facts below come from BFME 1 retail 1.03 bytes; no donor source is used.

## Role (established)

The matched `MilesAudioManager::MilesAudioManager` (006B0E00) builds the
three-element member at +0xAD0 with the EH vector constructor iterator:

    +0370  push 0x004046F6   ; ILT 000046F6 -> jmp 00696870
    +0375  push 0x00431EDF   ; ILT 00031EDF -> jmp 006967A0
    +037A  push 3            ; count
    +037C  push 4            ; element size
    +037E  lea  edx,[esi+0xAD0]

The iterator receives one element type's constructor and destructor, so
006967A0 is the default constructor of the type whose destructor is
00696870 (ledgered as `??1PlayingAudioRef@@QAE@XZ`, see
`00696870-playingaudio-return-cleanup.md`). The element is 4 bytes, one
pointer. The 9-byte body, 006967A0 through RET 006967A8, is

    mov eax, ecx
    mov dword ptr [eax], 0
    ret

i.e. a constructor that nulls the handle pointer.

## Name (not established)

`tools/ilt_oracle.py check` contradicts every `PlayingAudioRef` spelling
tested against retail's incremental-link thunk order:

| name | rva | verdict |
|---|---|---|
| `??0PlayingAudioRef@@QAE@XZ` (also `AAE`, `IAE`) | 006967A0 | CONTRADICTED, slot 40082 window 24251-24261 |
| `??1PlayingAudioRef@@QAE@XZ` (existing row) | 00696870 | CONTRADICTED, slot 2813 window 2957-2960 |
| `?allocatePlayingAudio@MilesAudioManager@@QAE?AVPlayingAudioRef@@XZ` (existing row) | 0069AAA0 | CONTRADICTED, slot 31316 window 19580-19584 |

So `PlayingAudioRef` is an agent-inferred class name that retail's thunk
order rules out. A search for one class X with `??0X@@QAE@XZ` fitting the
006967A0 slot and `??1X@@QAE@XZ` fitting the 00696870 slot found no hit in
the oracle's 60,009-word dictionary (expected false pairs 0.011), nor among
`?$T@VU@@@@` ref-pointer templates over 16 common holder names (expected
false 0.36). The real class name stays open; the constructor therefore
keeps the address-derived name `??0Rva006967A0@@QAE@XZ`.

Renaming the destructor and allocator rows away from `PlayingAudioRef`
is left for a change that can prove the real name.

## Change

The row retires the generated placeholder `?m@Gen_006967a0@@QAEPAXXZ`
(gen-shim) at the same 9-byte extent with the constructor's inline body in
the TU that takes its address. That closes the dir32 baseline line for
0x00431EDF; the 0x004046F6 line stays until the destructor's class is named.
