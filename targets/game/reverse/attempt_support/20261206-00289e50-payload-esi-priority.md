# 0x00289E50 BroadcastStealthUpdate::update: wf session handoff (2026-12-06)

Result: NOT exact. The bank (targets/game/reverse/attempts/0x00289e50.cpp, 0.9926) re-probed
at 806/806, 24 relocs and 6 non-reloc bytes. The only difference is still the ESI/EDI swap at
+0x2B6/+0x2D7/+0x302/+0x312: retail keeps the return value in ESI and the delete payload in
EDI. Every probe is logged in results.jsonl and the sources are in v/*.cpp.

## New levers measured (all 806 B / 6 diffs unless noted)
- Callee visibility: in-class __declspec(noinline) bodies for Object::setStatus,
  PartitionFilter::link, BfmeWideForwardC::bfmeForwardWideC, the
  PartitionFilterAcceptByKindOf ctor and the BfmeWideResult ctor/copy-ctor, each one
  separately: no change. All five at once: 791 B, 582 diffs, because the frame and
  registers change.
- TU context / inline helper spellings: BitFlags kInit via set(); implicit derived
  filter dtors; next() written with an inverted if or a ternary; explicit instantiation of
  vector<Entry> / list<Object*> before update; ResultData derived from vector; class-specific
  inline operator delete on ResultData; throw() on ~BfmeWideResult. No change.
- Typed accessors: Object position/status/flag190 as real members with accessors;
  bfmeForwardWideC typed (const Coord3D*, Real, int, PartitionFilter*, int); ModuleData
  m_kindOf as BitFlags<192>; all of these together (v/all_typed.cpp). Each one: still 6
  diffs, so the typed form costs no bytes and moves the source closer to landing.
- Loop control flow: loop2 if/else in place of continue; loop1 if(other!=self) block. No change.
- `register` local for the return; m_sleepTime as UnsignedInt; non-const m_moduleData. No change.
- Flags: /Ox and /Op make no change; /G7 gives 498 diffs; /Ob1 gives 658 diffs (frame 0xa0).
- getModuleData() accessor in the return: 8 diffs (return coalesces into EBX, payload stays ESI).

## Diagnostics (allocation order)
- Constant return (no competing temp): the payload still takes ESI.
- Payload copied to a local early, so its live range starts before the return value's:
  payload still ESI, return still EDI (92 diffs from the lost reload).
=> The payload's ESI preference holds whatever its live-range length is. To get retail,
   the return temp must be allocated before the payload, and nothing in the source moved
   that order. Range-length priority is ruled out; refs-count or temp-index priority are
   still possible.

## Remaining ideas, not tried
- Replicate the retail TU order: loadPostProcess (0x289D40) sits right before update in
  retail, and the dtor 0x289B00 / xfer come earlier. Compile update after those bodies in one TU.
- Run tools/flag_sweep.py systematically (only spot flags were tried here).

## 2026-12-10 (wave 54 decoupe, claude-opus-5-5): both remaining ideas tested, no lever

Bank re-probed unchanged: 806/806, 24 relocs, 6 non-reloc bytes, first at +695 (the same
ESI/EDI tail swap). Every trial below starts from the bank and changes one thing.

- Retail TU order: a `loadPostProcess()` body (the 0x289D40 logic: empty check and throw,
  `m_ids` walk, `findObjectByID`, `push_back`, `clear`) defined **before** `update()` in the
  same TU, with `_STL::list<Int> m_ids` at +0x30: 6 diffs, unchanged. A non-callee sibling
  earlier in the TU does not steer the tie.
- `tools/flag_sweep.py` (90 variants of /O1 /O2 /Ox x /Ob0-2 x /G5 /G6 /G7 /GB x /Oy-):
  best is /O2 /Ob2 at 6 diffs. /Ox and the /G5 /G6 /GB variants tie at 6 diffs. No flag set
  does better.
- BFME 2 donor accessor (Open-BFME-2 `BroadcastStealthUpdate.cpp`: `return
  getBroadcastStealthUpdateModuleData()->m_28;` with the accessor casting `m_moduleData`),
  using a typed `BroadcastStealthUpdateModuleData : ModuleData`: with the accessor at the top
  and in the return, or in the return only, 8 diffs. The return value coalesces into EBX, as
  the earlier `getModuleData()` trial did. The ZH form of the accessor (via `getModuleData()`)
  also gives 8 diffs. With the accessor at the top only and a cast in the return, the result
  is still 6 diffs.
- Destructor spellings, all 806 B with the same 6 diffs: `--refs; if (refs == 0)`,
  `if (!--refs)`, `refs--;` as a statement, explicit `this->value`, a user-declared inline
  `~ResultData() {}`, `release()` or `destroy()` inline members of BfmeWideResult, and a cast
  `delete (ResultData *)value`. Worse: `ResultData::release()` with `delete this` (803 B, 92
  diffs) and a `doomed` local with `value = 0` (812 B, 96 diffs).

Still untested: nothing from the earlier list. The next attempt needs new target evidence
(another exact body with retail's return-ESI/payload-EDI tail).
