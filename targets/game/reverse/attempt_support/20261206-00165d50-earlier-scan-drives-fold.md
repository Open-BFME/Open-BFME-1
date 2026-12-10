# 0x00165D50 AIPlayer::queueSupplyTruck - wave (2026-12-06, claude-opus-5-5)

Result: NOT exact. Best = unchanged bank (targets/game/reverse/attempts/0x00165d50.cpp,
copied to bank.cpp here): 2333/2333 B, 63 relocs, 10 non-reloc diffs at +0x376..+0x389.
Retail: mov ecx,[TheWritableGlobalData]; mov edx,[ecx+0xB24]; imul edx,[eax+0x88]; test edx,edx
Ours:   mov ecx,[eax+0x88]; mov edx,[G]; imul ecx,[edx+0xB24]; test ecx,ecx
All probes: tools/probe.py, logs in v/*.log|*.all, one JSON line each in results.jsonl.

## New measurements (all byte-identical to bank = 10 diffs, fold unchanged, unless noted)
- Flags: /Ow 2340 B 746 diffs; /G7 2295 B 1845 diffs (not levers).
- Callee visibility: real Object::findModule body (0x1BEE60, Object.cpp spelling) visible
  as __declspec(noinline) member -> inert (vis_findmodule).
- Unused-but-touched dummy locals 1..8 at function top / before the key static -> inert.
- Neutral re-spellings that keep all other bytes: ZH DLINK_ITERATOR<TeamInQueue> first loop
  (f1); findObjectByID inline variants (f9a, f9c); BFME2-style temporary filter chain in the
  getClosestObject call, both `(&A(..))->link` and `A(..).link` forms (g10a/g10b: exact
  elsewhere, worth knowing); continue->nested-if/&& forms in the harvester scan (h1-h4);
  dropping team/obj/order locals (s2,s3,s5); getTemplate early-return form (p1);
  long-typed box member / global field (t1,t2); Module->UpdateModule->SupplyWarehouseDockUpdate
  hierarchy with static downcast (q1); non-const static key, no cast at call (k1,k2);
  TU-level function before the body reading TheWritableGlobalData (z1,z2).

## Key new diagnostic finding (context bisection, diagnostic only)
- A standalone micro (m/m1.cpp: loop + out-of-line findUpdateModule call + the multiply +
  getRelationship) emits the RETAIL shape exactly, refuting wave-19's "any preceding call
  gives the bank shape".
- In the bank, deleting the first totalHarvesters scan (bA2, or replacing it with a plain
  assignment keeping totalHarvesters live: c1) flips the fold to retail's global-first order.
  Removing only the truckInQueue loop (bA1), only the inner obj loop body (c3), or the
  post-multiply scan (bB, gives boxes-first into EDX) does not. Partial removals (c4,c5)
  give a 3rd form. So the tie-break depends on the real CFG/loop structure of the earlier
  harvester scan, not on IL spelling: every byte-neutral re-spelling tried stays inert.
- Conclusion: the decision appears to be a function of code that is already byte-exact;
  no source lever found. Next idea worth testing: something structural in that first scan
  that is invisible in bytes (e.g. the DLINK PMF representation in ObjectDlinkPmf.h /
  TeamPrototype iterate, list const_iterator type/operator!= helper selection), or a
  different STLport list iterator compare (BFME2 donor defines a local operator!=).

## Landing notes
- callees.py: 17 targets all ledger-named (ILT j_ thunks + StringBase/link/new). No new pins.
- Home: bank header names AIPlayer split TU (cl line kept); 5-state EH map (3 filters, key
  guard, string temp) per earlier notes.

## 2026-12-10 (wave 54 decoupe, claude-opus-5-5): flag sweep and scan-structure leads refuted

Bank re-probed unchanged: 2333/2333, 63 relocs, 10 non-reloc bytes at +0x376..+0x389.

- `tools/flag_sweep.py` (90 variants): best is /O2 /Ob2 at 10 diffs. /Ox and the /G5 /G6 /GB
  variants tie at 10 diffs. No flag lever.
- BFME 2 donor structure (Open-BFME-2 `AIPlayerQueueSupplyTruck.cpp` moves the first scan
  into `countSupplyHarvesters(Player *const &)`): `static inline` gives 2076 B and 1716 diffs.
  `static __forceinline` gives 2269 B and 1569 diffs. A by-value parameter, or an inline
  AIPlayer member, gives 2061 B. Each one changes the frame (sub esp 0xd4/0xd8). Refuted.
- Visible ZH inline recursive `Overridable::getFinalOverride()` (`if (m_nextOverride) return
  m_nextOverride->getFinalOverride(); return this;`) with `getTemplate()` spelled `if
  (!m_template) return 0; return (const ThingTemplate *)m_template->getFinalOverride();`,
  or with the bank's `d` or `f` locals: byte-identical to the bank (10 diffs, same fold).
  This is a cleaner equivalent spelling, but it is not a lever. Keeping the bank's own
  `?:`-on-`m_nextOverride` getTemplate together with the visible body gives 2391 B and 1837
  diffs.
- Reusing the first scan's `PlayerTeamList::const_iterator it` in the second and third
  scans (dropping their redeclarations): 23, 56 or 29 diffs, because stack slots move. The
  fold at +0x376 does not change.
- Not tested: other DLINK PMF representations. Retail keeps the Object PMF
  {0x401140, -100, 0} in EDI/EBX/EBP across the member loop (+0xA0..+0xAE), and the bank's
  virtual-base PMF from ObjectDlinkPmf.h already reproduces those bytes.
