# 0x004A2500 ControlBar::evaluateContextUI: home-TU reconstruction, shape 0.996 (2026-12-14)

Best source: targets/game/reverse/attempt_support/20261214-004a2500-ControlBar.best.patch.txt, a patch against the tracked ControlBar.cpp (also adds the 0x0049F8B0/0x0049FC90 setter bodies); result 1576/1571 B, 745 non-reloc diffs, shape 0.996, 4 structural; previous best 950 diffs / 0.984).

**Shared residue (investigate first):** in both inlined switchToContext copies (+0x21e, +0x4ad) retail stores the selection cache before loading the chat pointer; ours after. The out-of-line switchToContext 0x0049E780 is exact. The same inline-scheduling residue is the remaining 6 diffs of setControlBarSchemeByPlayerTemplate 0x0049FC90 (and part of 0x0049F8B0's 61). One fix there likely serves all three.

Donors: open-bfme-2 e2e99959950e Code/GameEngine/Source/GameClient/GUI/ControlBar/ControlBarRva0031D230.cpp (BFME 2 evaluateContextUI; its playersKnown form adopted, its flag/trailing-else structure refuted); bfme2-rebuild 9bb461a5 has no body; Zero Hour GeneralsMD for structure.

# wf 0x004A2500: ControlBar::evaluateContextUI (?evaluateContextUI@ControlBar@@IAEXXZ, 1571 B)

2026-12-14, claude-opus-5-5. No tracked edits, no git writes. Result: NOT EXACT.

## Scores (in-TU probe, home copy = sibling 0x0049f8b0 home + body swap)
| source | size | non-reloc diffs | shape | structural |
|---|---|---|---|---|
| tracked ControlBar.cpp body (same as bank splice) | 1563 | 1080 | 0.888 | 31 |
| attempt_history bbf33eac (prior best) | 1570 | 950 | 0.984 | 10 |
| **best (body_best.cpp)** | 1576 | 745 | **0.996** | **4** |
(g / body_g.cpp: 1573 B, 726 diffs, 0.994, 5 structural; f_v5-type variants reach 1571 B / 583 diffs but 0.986.)
Byte counts are dominated by register swaps (EBX/EBP), which also change encodings (+5 B).
Regression check in best: switchToContext 0x0049E780 0 diffs (1300 B obj incl. table), 0x0049F8B0 61 and 0x0049FC90 6 (unchanged sibling residue).

## Files
- home/ControlBar.best.cpp: full private TU. home/evaluateContextUI.best.body.cpp: the replaced region
  (helpers from "// Compares the controlling player's beacon..." through "// end evaluateContextUI").
- home/ControlBar.best.vs_tracked.patch (includes sibling's setter bodies), home/ControlBar.best.vs_siblinghome.patch (this body only).
- mk.py / run.sh / batch.py (variant runner: `python3 batch.py BODY specs.py`, specs are [name,[[old,new],..]]), sh.sh NAME (shape list),
  retail.asm (capstone of retail 0x004A2500..+0x623), results.txt (all ~90 trials), v/*.cpp|.probe.

## What worked (shape 0.888 -> 0.996)
1. Keep explicit `switchToContext(NONE,NULL); return;` early exits (not donor's trailing `else switch(0,0)`): the donor/ZH
   fall-through form merges the two head exits and loses retail's staged push esi/edi/ebx+ebp prologue (+0x49 divergence).
2. ctx6 (under construction) as three `goto` to one `switchToContext(6, draw); return;` block (bank-history form). A Bool
   `special`/`contextSelected` (BFME2 donor) or separate returns both re-break the head (shape ~0.89).
3. Multi-select: `Drawable *drawToEvaluateFor;` then inside count>1 arm `Bool multiSelect = (draw == NULL); if (multiSelect)
   { switchToContext(7, NULL); return; }` — gives retail's sete/test al and the separate slot10 calls (fixed the 0x3ea merge).
4. BFME2-donor first-block tail: `Player *player = localPlayer(); Bool playersKnown = player && otherPlayer; if (!playersKnown)`
   — removes our `mov edi,[esp+0x14]` list reload at the join (retail reloads into eax only in the else arm, 0x301).
5. First beacon compare helper with two locals: `pt = getCP()->playerTemplate; tt = getTemplate(); return pt->beaconTemplate.compare(tt->name);`
   gives retail `mov edi,[eax+4] ... lea ecx,[edi+0xe4]`. Tail compare stays bfmeCompareBeaconTail004A2500 (player, thing locals).

## Remaining residue
A. Inlined switchToContext (two copies, 0x21e and 0x4ad): retail stores the selection cache right after reading old
   (`mov eax,[esi+0x5c]; mov [12F340C],eax; mov [esi+0x5c],ebp; mov eax,[chat]`); ours sinks the cache store after the chat
   test. This is the same CAA/ACA inline-scheduling residue sibling 0x0049f8b0 reports for the setters (out-of-line E780 is exact).
   Shared delta: fix it once for all three inliners.
B. Register allocation: first block draw1/obj1 are EBP/EBX (retail EBX/EBP); second half const-1/drawToEvaluateFor are
   EBP/EBX (retail EBX/EBP). Diagnostics: removing one use of draw1 (ctx5 or ctx3 with NULL) flips the first block to retail;
   removing one use of drawToEvaluateFor (ctx6 NULL) flips the second half. So both are near-ties in VC7.1 weights. Second half
   flips to retail in z4/f_pk (z4 + playersKnown) and n_id (DrawableID local, but that reschedules the TheGameClient vtable load),
   but adding the pt/tt beacon helper or the nested multiSelect flips it back. No found spelling gets both halves.
C. Stack slots: retail update at [esp+0x14] (reusing list slot), multiplier at +0x10 (localPlayer slot); ours swapped.

## Tried with no effect on best/near-best (counts in results.txt)
declaration placement of drawToEvaluateFor/multiplier/update/localPlayer/contain/cmi/obj (8), plain member decls instead of
member-pointer ILT bridges (1), inline accessors getObject/getContain/getLocalPlayer vs casts (6), `==NULL` vs `!`, `==TRUE`,
`1 < count`, count local, controllable flag local, redundant `contain &&`, draw split decl, `// end if` (≈20).
Worse: donor ZH/BFME2 whole second half (0.882-0.886), special/contextSelected flags (0.89), obj/testStatus split (0.886),
DrawableID local (0.992), pt-only helper without tt (spill, 0.988).

## Donor review
- BFME2 open-bfme-2 Code/GameEngine/Source/GameClient/GUI/ControlBar/ControlBarRva0031D230.cpp (BFME2 evaluateContextUI):
  supplied the playersKnown form (applicable, adopted); its special/contextSelected and trailing-else structure inapplicable
  (break BFME1 head exits). bfme2-rebuild src/: no evaluateContextUI (rg). ZH GeneralsMD ControlBar.cpp: structure only.

## Landing notes (once exact)
- Body lives in ControlBar.cpp after switchToContext (already the tracked layout); replace the tracked body/helpers with
  home/evaluateContextUI.best.body.cpp region. No new pins or data rows: all relocations resolve in the probe
  (j_000221e2/j_0002abf8/j_000351d9 bridges, g_obj12F4C38, testStatus/test views already pinned).
- Delete the naked lift in ControlBarEvaluateContextUIThunk.cpp and `add_match --replace-existing` at 0x004A2500/1571.
