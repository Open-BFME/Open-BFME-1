# 0x00514A40 AptInGameChat slot 2 (628 B): session 2026-12-06 handoff

Result: NOT exact. Best source is still the bank (`bank.cpp`, a copy of
targets/game/reverse/attempts/0x00514a40.cpp): 628/628 B, 13 non-reloc diffs,
shape 1.000. It needs the `_WriteBarrier`/`_ReadWriteBarrier` arm terminators,
and without them it is 609 B with 160 diffs. That breaks the landing rule, so
it is not landing-ready.

## New finding: what kind of thing retail has (diagnostic-validated)

The scratch registers behave like round-robin allocation across EAX -> ECX -> EDX. The pointer
advances only on free-choice temps. The ?: result of `str()` (EAX) and the
TheGameText receiver (ECX, thiscall) do not move it. Per arm, the free-choice
order is vtable, then slot (hidden return / by-value arg address), then the
tooltip `lea`. The state carries LINEARLY from the previous arm in layout:
- v/s3_a1start (diag load at the start of arm 1) flips only arm 1;
- v/s4_a14start: arm 4's diag load lands in ECX (the pointer follows arm 1's
  final EAX) and arm 4 stays EDX style;
- v/s9_* (diag in an `else { ... }` wrapper before the `status == 1` test)
  flips only arm 1, so the state does not flow down the compare chain.

Retail = arm 2 EDX style (vt edx / slot eax / tooltip ecx), arms 1, 4 and Null
EAX style (vt eax / slot edx / tooltip eax). In this model that needs one extra
free-choice def that lands in EDX in EACH of arms 1, 4 and Null (it has to land
in EDX in arms 4 and Null, so it happens while ECX = TheGameText is live), and
NO such def in arm 2. That def never appears in the final code.
Proof by diagnostic: v/s8_14N.cpp (local `gameText` + `text = name.str()` +
volatile read in arms 1/4/Null only) gives exactly retail's style signature
"daa" (call regs edx, eax, eax) at 628 B. It also merges 1 into 4 and keeps arm 2
separate WITH barriers, and its 38 diffs come only from the diagnostic loads and the hoisted
TheGameText. With the same def in all four arms (s8_214N) every arm is EAX style ("aaa"). So
arm 2 must lack it.
Because MSVC 7.1 cross-jumps after register allocation, once the arm-2 vs 1/4
register difference arises naturally the barriers should become unnecessary.
Retail's arm 2 suffix `call format; add esp,0xc; jmp` is byte-identical to the
1/4 tail yet stays unmerged, which supports post-RA merging gated on the
lea/push register.

## Ruled out this session (results.jsonl; all keep "ddd" call-register style)
- Sibling TU context: bank body compiled inside a copy of the matched
  BfmeAptScreenInGameChatSend.cpp unit (v/sendctx_*): 19 with barriers (copy-ctor
  form of that unit), 160 without. The arms are unchanged.
- str() spellings S2..S9 (if/return, assign-then-test, peek layers, !m_data
  ternary, &m_text[0]) with and without barriers: 13/160, 37/184 or 254.
- Prefix spellings: x/y extraction (5 forms), counter ++/post/+=, nested
  hover condition, inline profileID argument (40/187), split status decl,
  row/column decl order: 13/160.
- Per-arm locals in every subset of arms {2,1,4,N}: `text = name.str()`,
  `label` local, `UnicodeString &out = tooltip`, `bool *exists = 0` local: 13.
  A per-arm `gameText` receiver local hoists the TheGameText load (163-234).
- fetch/format signatures: const return, const by-value format param, int*
  exists, const member fetch, virtual dtor slot 0, an extra wide format
  overload: 13.

## Next ideas
- Find a natural construct giving a dead or rematerialized free-choice temp
  while ECX holds TheGameText, in arms 1/4/Null but not arm 2. It must be
  absent from arm 2, which is the `if` arm while the others are `else` arms.
  Candidates not yet tried: arms 1/4/Null reached through a different receiver
  spelling for TheGameText (e.g. a derived-type global with a base cast);
  a status enum compared through a different type; an inlined helper for the
  else-part that takes `tooltip`/`name` by reference.
- Tools here: sweep.py/body.py (knob generator), s5.py style() prints the
  register of each `call [r+0x28]`. Retail's target signature is "daa".
