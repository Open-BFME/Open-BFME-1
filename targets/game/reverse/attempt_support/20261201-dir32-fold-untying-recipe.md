# Untying a dir32 address fold (measured recipe, 2026-12-01)

## Why a folded address is a wall

`build.unrecorded_dir32_problem(sym, va, identities, symbol_map)` refuses every
reference whose address carries another recorded name:

    others = sorted(at.get(base, set()) - {sym})
    if others and data.get(sym) != base: refuse("already recorded as ...")

So an address with k recorded names can never accept a reference - not even to
one of its own names - until exactly one name is left, or until a **matched
data row** places the referencing symbol at that VA (`data.get(sym) == base`
short-circuits the check). That second escape is why a vtable/data match at the
address also clears the reference; the first is the sweep below.

Consequence measured the hard way: renaming source to emit the retail-primary
spelling does **not** clear such a row (see the 0x010EAD58 / 0x010F3554 entry in
re_attempts.log). Retire aliases first; rename afterwards if you still want to.

## The sweep

1. Group `targets/game/reverse/dir32_addresses.csv` by `va`. Folded addresses are
   common: at the start of this lane 2381 of 11620 addresses carried >1 name
   (k=2: 1652, k=3: 325, k=4: 158, k>=5: 246; the widest was 148 names).
2. For each folded address find the **one** ledger owner:
   a `data_rows.csv` row at that VA, a `?j_` thunk row at that RVA, the single
   matched non-generated `functions.csv` row there, or a primary vtable proven by
   a matched `??_G`/`??_E` row (`dir32_record_guard.function_owner_problem`).
   Addresses with zero or several owners are not sweepable: 605 of 2364 folded
   addresses had exactly one owner.
3. Screen the alias names against `game/`, `inputs/reference/shims/` and
   `inputs/vendor/` for the decorated spelling and `bare_identifier()` (a bulk
   `rg -F -f needles` is ~30 s; the per-name `git grep --cached` inside
   `source_mentions` is ~4.5 s each, which is what makes `dir32_record.py` slow).
   The bulk screen over-accepts: expect roughly 20-30 % of the survivors to be
   refused by the tool anyway (bare identifiers like `m_fieldParseTable`, or a
   mention in a file the bulk pass missed). The tool is the authority; leave
   every refusal in place.
4. Never trade a descriptive name for an address-derived placeholder
   (`is_placeholder(survivor) and not is_placeholder(alias)`): keep that knot.
5. Retire one line at a time, appending the trailer to the commit message:

       python3 tools/dir32_record.py retire OLD --for NEW --msg <message>

   Each call prints `Dir32-Retire: OLD 0x<VA> for NEW`. Hooks re-check the same
   two conditions (`--staged` in pre-commit, `--commit-msg` at commit time) and
   cost ~4.5 s per retired line, so a 90-line commit spends ~7 minutes in hooks.
   A dir32 retire commit **cannot be amended afterwards**: commit-msg compares
   the trailers with the deletions relative to HEAD, and after the commit has
   landed nothing is deleted any more. Put every trailer in the message first.
6. Verify with the predicate itself, not by inspection: re-run
   `build.unrecorded_dir32_problem(survivor, va, ...)` per address after the
   change (16/17, 66/110, 47/120, 59/120 flipped to `None` in the four passes)
   and spot-build two TUs for the DIR32 + body guard. A tiny cache-friendly
   script is `build/s14/dir32_screen.py` (recomputes the predicate for every
   `body_guard_baseline.csv` row in ~1.5 s).

## Refusal families seen (do not chase these)

* `... still appears in game/...` - the alias (or its bare identifier) is
  spelled somewhere: 20-30 % of candidates, including generic names such as
  `s_fieldParseTable@ChallengeGenerals` and `m_fieldParseTable@DebugCommandMapEntry`.
* Names ending in `@@3PADA` beside a `@@3QBDB` twin: the surviving array is the
  datum, the pointer spelling is the alias - retire the pointer.
* A survivor whose name encodes another address keeps the older
  `the name encodes 0x... but retail reads 0x...` refusal even after unfolding
  (three per batch). Unrelated to the fold; not a sweep failure.
* 0x010EAD58 / 0x010F3554 (`??_7BfmeDBaseB@@6B@`, `??_7Gen_0042B9F0@@6BBfmeDBaseB@@@`)
  have **no** ledger owner at all - BfmeDBaseB has no ledger row - so they are
  not sweepable. They need a data match at the vtable address first
  (`tools/add_data_match.py`), which is the only route left for that pair.

## State after the four passes

367 aliases retired (109 + 81 + 87 + 90), 193 addresses unfolded to a single
name, recorded names 17232 -> 16865, folded addresses 2381 -> 2188. 132
fully-resolvable addresses remain with owner+screen already proven
(`/tmp` picks do not survive, recompute steps 1-3); 61 more were dropped only
because their survivor is a placeholder.
