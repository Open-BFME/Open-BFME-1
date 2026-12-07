# 0x0034C5E0 and 0x0034E2E0 are one class: two placeholder names collapsed

Date: 2026-12-07. Lane E, dispatch 100 wave 2 (gate-debt data rows).

## Question

`??0Rva0034C5E0@@QAE@XZ` (0x0034C5E0, 84 B) and `??1Rva0034E2E0@@UAE@XZ`
(0x0034E2E0, 110 B) were recovered in different sessions and each kept an
address-derived name of its own body. Both are one class's constructor and
destructor, so one class name has to spell both; the constructor's site names it.

## BFME 1 evidence

1. One element class, one pair of references. The matched row
   `??0ScriptEngine@@QAE@XZ` (0x00347E60, `ScriptEngineRva00347E60.cpp`) pushes
   `??1AttackPriorityInfo@@UAE@XZ` at +0x1b5 and `??0AttackPriorityInfo@@QAE@XZ`
   at +0x1ba: the element destructor and constructor of the same 0x100-element,
   0x10-byte member array at +0x1607C. A single class name covers both, which is
   what `tools/ilt_oracle.py check` reports for both thunk sites (CONFIRMED,
   exact, at slots 0x0040768A and 0x004268F5).
2. The retail bodies agree. The constructor stores the class vtable 0x010E7D00
   and so does the destructor, which then frees the ThingTemplate-keyed
   `_Rb_tree` at +0xC. `targets/game/reverse/dir32_addresses.csv` already
   records 0x010E7D00 under BOTH placeholder names
   (`??_7Rva0034C5E0@@6B@`, `??_7Rva0034E2E0@@6B@`), i.e. the record itself
   states the two names denote the class whose vtable lives there.
3. The two private views in `game/` already have the same layout: vptr, the
   AsciiString at +0x4, an int at +0x8 and the map pointer at +0xC, 0x10 bytes
   total, which is the element stride retail's `__ehvec_ctor` call takes.

## Decision

Rename the destructor row to `??1Rva0034C5E0@@UAE@XZ` and the private class in
`Rva0034E2E0Destructor.cpp` to `Rva0034C5E0`, keeping the better-established
constructor's address-derived name for the class (its site is the lower and the
one the constructor family is known by). No byte changes: the destructor body
keeps its verified 110 bytes and its verified callees.

The 84-byte constructor row is untouched.
