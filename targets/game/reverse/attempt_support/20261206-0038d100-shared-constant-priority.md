# 0x0038D100 GameLogic load-screen finish step (1516 B incl. 8-entry jump table): handoff

Result: NOT exact. The best real source is still the bank (`base.cpp` = `targets/game/reverse/attempts/0x0038d100.cpp`,
`?rva0038D100@GameLogic@@QAE_NXZ`): 1548 vs 1516 B, 998 non-reloc diffs, shape 0.918.
Note: the bank's `// cl:` line is line 3. Move it to line 1 before landing.

## What the residue is (measured)
- Instruction stream, block layout, switch/jump table, EH states and call sequence already equal retail.
  The only difference is register allocation. Ours puts `this` in edi and hoists the loop constant 100
  into ebp (`mov ebp,0x64` before each of the 4 fade loops). `this` is then spilled to [esp+0x14]
  around case 0/7, where edi holds Sleep. Retail puts `this` in ebp and compares with imm 0x64.
- Without the spill slot, the SEH prologue order follows (`push -1; mov eax,fs:[0]; push handler`).
  It is not an independent problem: diag4 reached size 1516 with retail's prologue.
- diag6.cpp (DIAGNOSTIC ONLY, not landable): three extra dummy `this` stores in the tail (`m_x96..98 = false`)
  flip the allocation. `this` goes to ebp and the constant is never enregistered. Only 70 diffs are left,
  all from the 20 extra bytes and shifted jump offsets. With 1 or 2 extra stores (diag5, diag8) nothing flips.
  So the allocator's priority of `this` versus the shared constant-100 candidate is about 3 uses short.
- diag2 / diag3 (different constant per loop, diagnostic): the deciding factor is the 100 that the 95-path
  loop and the case-0 loop SHARE. When case 0's constant differs, `this` wins ebp.
- Minimal tests (diag_m1/m2/min): MSVC hoists a loop constant when it appears in 2 or more loops, or when an already-pushed reg is free.

## Ruled out (all byte-identical to the bank unless noted)
Loop spellings: while, for(;;)+break, goto loop, `!(a||b)`, if+do/while (L7). L3 and L8 are bigger.
Static, forceinline and member-forceinline wait helpers (plain `static inline` did not inline: 1168 B).
Dropping the `mode` or `frame` locals. Where restoreMouse is declared (top, before/after the m_field94 store).
Nested ifs instead of the `m_loadScreen && F0 && !global` chain (n1). An inline updateLoadScreen(100) helper (v3).
A `movie` reference local in case 0. The StringBase isNotEmpty/clear spellings (h1, h2). Guard dtor local (h3).
`isFinished` made const (h4). Dead/redundant `this` reads (diag9, diag10: CSE'd or eliminated before weighting).
Changing update(100) to 99 (diag7). The flags /Os and /Od (the latter only to check that the cl line is honoured).

## Open leads
1. Find NATURAL source that gives `this` about 3 more surviving uses, or lowers the shared 100 candidate.
   Ideas: tail-merged duplicate `this` uses (the same statement in several arms that cross-jumping merges
   after allocation), a different inline-helper IL shape in the unit (2026-11-30 lever "inlined accessor's
   spelling"), and real ZH/BFME canonical headers (AsciiString, Display, GameLogic) instead of private views.
2. A/B the body inside the real home unit (GameLogic.cpp range; siblings GameLogicLoadAllObjects0038F7B0.cpp etc.)
   to test whether unit context moves it.
BFME 2 donor e2e99959950e: the twin `?rva002423E3@GameLogic@@QAE_NXZ` is MATCHED in
Code/GameEngine/Source/GameLogic/System/GameLogicInit.cpp. It has the same statement order as this bank. That build uses an ebp frame,
so it gives no evidence about this register choice. The donor handoff (reverse/attempt_support/0x002423e3-load-screen-stage)
covers that build's frame-slot and EH-state ordering. BFME 1's EH states (case0 = 1, case2 = 2) already match.

## Landing notes
- ilt_oracle check 0x0038D100: CONTRADICTED for `?rva0038D100@GameLogic@@QAE_NXZ`, for the donor-style name and for the
  old deleteLoadScreen. Keep the address-derived name.
- Callees (callees.py): 0x382CC0 is ledgered `?bfmeForward@Gen_00382CC0@@QAEXPAX@Z` (the bank calls GameLogic::rva00382CC0).
  0x382CE0 is `?destroyLoadScreen@GameLogic@@QAEXXZ`. 0x382960 is `??0Rva00382960@@QAE@XZ`. The guard dtor is
  inlined (retail's out-of-line copy is at 0x382980). isNotEmpty 0x5E510. StringBase ctors 0x887B60 / 0x888BC0.
  releaseBuffer 0x887940. 0x38BD90 is the holder ctor. Postop is 0x48A?/ILT 0x3D578 -> 0x5A4B50 (check its name).
  Remaining ILTs are setGroup/reverse/isFinished/rva004893C0/D0/rva00489410/hideBackground/_bfme_setEngineVisibility/bfmeStopMovie.
  Rebind every bank placeholder to its ledger name before landing.
- Globals: Sleep IAT 0x01358F30, TheGameEngine 0x012ED524, TheNetwork 0x012F7714, TheGameLogic 0x012F0898,
  TheDisplay 0x012F1270, TheWritableGlobalData 0x012ED5C8, TheTransitionHandler 0x012F3330, window mgr 0x012F19E8,
  TheMouse 0x012F4C5C, TheAudio 0x012ED668, float 0x012F089C, key 0x012ED588, const 0.25f 0x01083B6C,
  "FadeWholeScreen" 0x010EB50C. Check recorded names with the data ledger.
- EH: SEH frame, 2 unwind states (string temps in case 0/7 and case 2/3/6) plus the guard state 0. Handler 0x0101BE58.
- Jump table: 8 entries at +0x5CC, inside the 1516-byte extent (cases 0,7 -> +0x24F; 2,3,6 -> +0x3B4; 4 -> +0x4A2; 1,5 -> +0x550).
