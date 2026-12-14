# 0x0024EB00 SlaughterHordeContain::onDie: more inert source variants (worker 21, 2026-12-14)

model=claude-sonnet-5-5. Re-measured the s552 bank (`attempts/0x0024eb00.cpp`, VC7.1
`/DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB`): ours 324 B vs retail 329 B, shape 0.954.
Retail keeps `this` in EBP, the copied list's head node in EDI, and spills the outer iterator
to `[esp+0x18]` (frame 0xC, EH state at `[esp+0x24]`); ours puts the iterator in EBP and
reloads the head into EDX (frame 8).

Additional variants tried, all inert or worse (sizes/shape from tools/probe.py):
- `while(it != end())` with `*it++` in the element read; `for(;it!=end();)` with `++it` hoisted: 324 B / 0.954.
- iterator declared before the `for` (assigned in the init clause); iterator reached through a pointer: 324 B / 0.954.
- `it++` post-increment: 324 B / 0.954.
- `end` as a local iterator (declared outside or in the for-init): 324 B / 0.936.
- `const` end local with a `while` loop: 308 B / 0.908.
- `Object *obj` and/or `contain` declared outside the loop; members iterator declared at the
  top of the inner scope; the list reached through a reference alias: 324 B / 0.954.

Unchanged conclusion: the missing 5 bytes are the iterator spill plus the 12-byte frame; no
source spelling tried makes the register allocator keep the head in EDI and spill the iterator.
Not tried: reproducing retail's real list-iterator class (BFME 1 list iterator wrapper may add
an address-taken temporary); an `Object *` element type instead of the Gen_t struct payload.
