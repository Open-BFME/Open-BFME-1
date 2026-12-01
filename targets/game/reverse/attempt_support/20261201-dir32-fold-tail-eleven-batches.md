# dir32 fold-knot tail: what eleven retire batches closed, and what it left

Successor of `20261201-dir32-fold-untying-recipe.md`. That recipe's four passes
retired 367 aliases; this note covers the recomputation of its steps 1-3 and the
eleven further batches (squad37, 2026-12-01) that spent the tail it measured.

## Recomputation (the recipe's own picks were in /tmp and are gone)

`python3 tools/dir32_fold_pick.py` re-derives the picks in one read-only pass
(it writes `build/dir32_fold_pick/candidates.json`); run it, do not re-derive:

1. group `dir32_addresses.csv` by VA: **2181 folded addresses / 7426 names**;
2. owner per address (data_rows row, `?j_` row, the one matched authored row, or
   a primary vtable a matched `??_G`/`??_E` row reaches): **642 addresses carry
   exactly one owner**, 2051 alias names sit on them;
3. bulk screen of decorated spelling and bare identifier against `game/`,
   `inputs/reference/shims/`, `inputs/vendor/` and the four non-`game/` row
   sources: **877 aliases pass**.

Two implementation notes that cost hours to learn:

* `git grep -o -F -f needles` gives the per-needle path mapping in one call;
  testing every needle against every matching line is quadratic and an order of
  magnitude slower.
* `git grep` skips binary files, the guard's `source_mentions` does not: the
  ~3 refusals per 90-line batch are all `__real@...` spellings inside
  `inputs/vendor/d3dx9/d3dx9.lib` and the toolchain's `msvcrt.lib`/`libc.lib`.
  Leaving them in place is correct - do not chase them.

## The eleven batches (squad37, 2026-12-01)

881 aliases retired in eleven commits: 233fc0f607 (88), ebe8d63081 (88),
f249699012 (97), 8a5053a97c (90), 0419b89a42 (94), cf4bd79a8b (87),
14074d437c (93), 38e2c28003 (87), 8db6911fd2 (93), df15c517db (57) and
5b3f96e56a (7, the dead-dump-proc slice: 43 candidates, 7 accepted, 36 refused
because those procs are still built or referenced). The record went 16865 ->
15992 names and 2181 -> 2078 folded addresses, and a re-run of
`tools/dir32_fold_pick.py` now leaves only the three `__real@...` aliases above.

Cost per commit, measured: ~4.6 s/line for the tool calls, ~4 min of pre-commit
plus commit-msg hooks per ~90 lines, and `dir32_record_guard --staged` itself is
fast (it does not re-run `source_mentions` per line the way the tool does). A
retire commit cannot be amended, so every `Dir32-Retire:` trailer must be in the
message before it runs; put the `Co-Authored-By:` trailer after the tool has
appended its lines, never before.

## What is left, measured (do not re-derive)

* **~1070 aliases are blocked by a real source mention** (decorated or bare) - the
  name is still spelled in a TU or a file some row builds. That is the normal
  refusal family, not a sweep failure.
* **39 have no plain identifier** (ctors/dtors/operators/templates): the guard
  refuses to trade them because a source search cannot show nothing references
  them.
* **60 aliases over 32 addresses** fail only because their survivor is an
  address-derived placeholder. Every one of those 32 addresses is a **vtable**
  whose only provable owner is a `??_7Rva...Deleting@@6B@`-style stand-in; no
  descriptive vtable name (`??_7PartitionFilter@@6B@`,
  `??_7ThreadClass@@6B@`, ...) passes `function_owner_problem`, because no
  matched `??_G`/`??_E` deleting destructor of that class reaches the table yet
  (each address probed with `guard.function_owner_problem`). So the route is a
  **matched deleting-destructor body first**, then a `data_rows.csv` row at the
  vtable VA, then `retire OLD --for <descriptive>` with the descriptive name as
  NEW. Nothing there is sweepable today.
* **0x010EAD58 / 0x010F3554**: the recipe said "no ledger owner at all". Measured
  more precisely: both now do carry one provable owner, but it is the
  address-derived `??_7Rva003851B0Deleting@@6B@` / `??_7Rva0042E2D0Deleting@@6B@`,
  so the block is the **placeholder rule** (`is_placeholder(NEW) and not
  is_placeholder(OLD)`), not missing ownership. `??_7BfmeDBaseB@@6B@` is
  descriptive and stays; the same dtor-body route as above is what would unlock
  a data row at the VAs.
