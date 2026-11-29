# 0x006967A0 is PlayingAudioRef's inline-constructor copy: exact bytes, name blocked by ilt_guard

Status 2026-11-30 (squad2, deepseek-v4-1-flash): identity and bytes are settled;
the row cannot be re-named because `tools/ilt_guard.py` contradicts every name
tried at this address, including the incumbent one.

## What the address is

Retail RVA 0x006967A0 (9 B) is

```
8b c1                 mov     eax, ecx
c7 00 00 00 00 00     mov     dword ptr [eax], 0
c3                    ret
```

It is reached from ILT 0x00031EDF (`?j_00031edf`, target=0x006967A0), and that
thunk VA 0x00431EDF is the constructor argument that `??0MilesAudioManager`
pushes at +0x376 of body 0x00084510:

* `class GlobalData`/`MilesAudioManager` (MilesAudioManagerConstructor.cpp)
  holds `m_ad0[3]` at +0xad0, three 4-byte elements, built through the EH
  vector-constructor iterator.
* The iterator's other (destructor) argument is VA 0x004046F6 = ILT
  0x000046F6 -> `??1PlayingAudioRef@@QAE@XZ` (0x00696870, matched, source
  game/GameEngineDevice/Source/MilesAudioDevice/MilesAudioManagerAllocatePlayingAudio.cpp,
  identity evidence targets/game/reverse/identity_evidence/00696870-playingaudio-return-cleanup.md).
* That TU already spells the class canonically:
  `PlayingAudioRef { PlayingAudioRef() : m_ptr(0) {} ~PlayingAudioRef(); PlayingAudio* m_ptr; }`
  — a 4-byte counted handle, which agrees with the m_ad0[3] slot layout.
* An out-of-line copy of that inline constructor (what the array-construction
  probe needs a function for) compiles to these exact 9 bytes:
  `??0PlayingAudioRef@@QAE@XZ` in a TU that vector-news three elements matches
  39/39... 9/9 bytes via `tools/probe.py` (EXACT, 0 relocations):

```
// cl: /O2 /DNDEBUG /MD /EHsc
typedef unsigned int UnsignedInt;
class PlayingAudioRef { public: PlayingAudioRef() { m_id = 0; } ~PlayingAudioRef(); UnsignedInt m_id; };
PlayingAudioRef *build( void ) { return new PlayingAudioRef[ 3 ]; }
```

So the row at 0x006967A0 should be `??0PlayingAudioRef@@QAE@XZ`, and the opaque
`?m@Gen_006967a0@@QAEPAXXZ` (gen-shim, game/gen_small/fun_004.cpp) would be
retired. **It cannot land.**

## The blocker

`tools/ilt_oracle.py check` -> `CONTRADICTED p_false=7.18e-04 (outside every
window of the target's slots 40082:24251-24261)` for:

* `??0PlayingAudioRef@@QAE@XZ`
* `??0PlayingAudioRef@@IAE@XZ` (protected) and `??0PlayingAudioRef@@QAE@ABV0@@Z` (copy)
* `??0Rva006967A0@@QAE@XZ` and `?Rva006967A0@@QAEPAXXZ`
* and the incumbent `?m@Gen_006967a0@@QAEPAXXZ` itself

The window comes from link.exe's external-symbol hash bucket (see the tool
docstring): a name fits only if `h % maxp` lands inside 24251..24261, i.e. a
fixed ~2.9e-04 window. Decorations and the class dictionary do not move it:
`tools/ilt_oracle.py repair` proposes no repair for this address, and
regenerating the frozen windows (`ilt_oracle.py generate`) reproduces exactly
the same window, so the file is not stale.

`il_oracle`-consistent work is impossible from the source side either: DIR32
verification of the two iterator arguments needs each pushed symbol to be
either ledger-matched at the address its thunk reaches, recorded in
dir32_addresses.csv, or to *encode* the pushed address in its name. One class
name feeds both the constructor and the destructor argument, so an
address-encoding name can satisfy only one of the pair (the constructor push
0x00431EDF and the destructor push 0x004046F6 have different addresses), and a
matched name needs the row above, which the guard refuses.

## If a later revision relaxes the guard

1. Land `??0PlayingAudioRef@@QAE@XZ` 0x006967A0 9 B (bytes above; any TU that
   vector-news PlayingAudioRef emits the copy; keep the helper marked
   `present-unmatched`).
2. In MilesAudioManagerConstructor.cpp replace
   `class Rva006967A0 { ... char m_body[0x4]; }` and its `m_ad0[3]` member with
   the declare-only `PlayingAudioRef` view (`void *m_ptr` keeps the 4-byte size
   and does **not** shift the TU's `$L` funclet labels — adding
   `class PlayingAudio;` or an inline body does, which tripped 11 stale
   funclet pins that then need `tools/eh_state_pins.py --source ... --fix`).
3. Then the DIR32 pair resolves through `body_guard.callee_twin` (thunk at
   0x31EDF -> 0x6967A0, thunk at 0x46F6 -> 0x696870), and baseline line
   `dir32,0x004046F6,??1Rva006967A0@@QAE@XZ,...` can be deleted
   (`repair_queue.py pass-test` reports "no source spells ...; nothing left to
   verify" once the class name is gone, so delete it by hand after the build is
   green).

Everything in steps 2-3 was verified working except the name: with the
declare-only view the scoped build reports `Functions: OK 20/20` and the only
failure is the DIR32 for `??0PlayingAudioRef@@QAE@XZ` (the row the guard
refuses). All of it was reverted so nothing non-matching is left in `game/`.
