# The unpinned base virtual: what stops 13 TUs the stub lane cleared otherwise

Lane: stub bindings, round two (2-3-blocker population), 2026-11-30,
model=deepseek-v4-1-flash. Thirteen TUs that this lane otherwise unblocked
still fail link_check on exactly one class of name: the virtual of the small
base view their derived class inherits from.

## The measured shape

Each of these TUs declares a private base view with one virtual and no
definition anywhere, and each derived ctor emits a vtable that references it:

```
  ?handle@BfmeAttackNuggetBase@@UAEXXZ       5 TUs  Rva0059{AB00Parse,C450,EDC0,F210,F5C0}
  ?keep@GenBase000426E0@@UAEXXZ              1 TU   S2ModuleDataDerivedCtors
  ?handle@GenBase000426E0@@UAEXXZ            4 TUs  Rva0042{8830,8E10,9840,9BD0}Ctor
  ?handle@Rva007B12F0Base@@UAEXXZ            3 TUs  Rva007B{12F0,1380,3B80}Ctor
```

`grep` in `symbols.csv` and `functions.csv` returns nothing for any of the
four names: no pin, no ledger row, so `/alternatename` cannot bind them and
`alias_guard` would answer `alias_unknown` for any binding attempted. The
sibling destructors are in the same state (`??1Rva007B12F0Base@@QAE@XZ` in
BfmeVolumetricShadowBufferOwnerConstructor.cpp).

## The lead, and why it is not yet a landing

The derived class's retail vtable is already recorded in
`dir32_addresses.csv` (`??_7Rva0059C450@@6B@, 0x0110C708`), and
`python3 tools/vtable_lookup.py --slots 4 0x0110C708` reads its slots:

```
  slot 0 -> 0x00420eaa ?j_00020eaa@@YAXXZ  [gthunks_036.cpp]  (matched row)
  slot 1 -> 0x0040cd65 ?j_0000cd65@@YAXXZ
  slot 2 -> 0x0041f235 ?j_0001f235@@YAXXZ
  slot 3 -> 0x00413be7 ?j_00013be7@@YAXXZ
```

If slot 0 is `handle`, then `?handle@BfmeAttackNuggetBase@@UAEXXZ` binds to
`?j_00020eaa@@YAXXZ` -- a matched five-byte ILT, i.e. exactly the
"in-class forward that calls the pinned thunk" route.

It is left unbind here because the slot ORDER is not established: the TUs'
private views declare `handle` as their only virtual, so slot 0 is slot 0 only
in the view's numbering, and retail's class evidently has four virtuals
(dtor first or not, unknown). No `??_7BfmeAttackNuggetBase@@6B@` row exists in
`dir32_addresses.csv` to cross-check the base table against the derived one,
and nothing in the tree names slots 1-3. Binding the wrong slot would attach a
real identity to the wrong body -- the failure mode `alias_guard` cannot see,
because both addresses are real.

## What would settle it

1. Identity for slots 1-3 (a caller, a matched body that takes
   `(BfmeAttackNuggetBase *)`, or an EA header naming the other three
   virtuals); then slot 0 is whatever remains.
2. Or an independent pin for `?handle@...UAEXXZ` from a REL32 call site, the
   way the ctor pins in this lane were produced (autopin from a matched
   caller).
3. The same shape exists for `?keep@GenBase000426E0@@UAEXXZ` and
   `?handle@Rva007B12F0Base@@UAEXXZ`; check whether one of them has a caller
   that resolves the question for the family.

Batches that cleared everything else in these TUs: fd5e83b9fa, 26254a4242,
1883efddd7, 09f7622129, cde5b609d2, 00b61a293d, f1cecaa2ab, 63c51334e7,
bd2183f390, 9aae8ab1be, dd31a05b4f.
