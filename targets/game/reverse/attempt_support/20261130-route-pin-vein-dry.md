# The `route=` vein is dry at this ledger state (measured, 2026-11-30)

Lane: *stale `matched` rows repaired through `route=` pins* — the vein that
0x000DF510 opened (commit 134bf2b736,
`identity_evidence/0x000df510-ilt-thunk-call-aliases.md`). This note records
what was measured before any body was written, so the next worker does not
re-derive it. Nothing here is an identity claim; every number is re-derivable
from `targets/game/reverse/{functions,symbols}.csv` and the baseline EXE.

## What the previous case actually needed

134bf2b736 renamed two *source* calls (`Rva000C9D00::get()` ->
`Player::isPlayerDead()`) and added two `route=` rows. The rename is what made
the row verify; the two `route=` rows were **documentation**, not a repair.
`build.build_call_thunks()` already maps body -> every `E9` stub that jumps to
it, and `load_symbol_map` builds `candidates = thunks[body] + [body]`, so a
pin at the body already includes the stub as a candidate.

## Measurements

Reproduction (untracked, re-create as needed):

```python
thunks = build.build_call_thunks()
# 372 symbols.csv rows carry route=
# 356 unique (name, address) keys; pin_consistency --routes re-derives all 356
```

1. **The 372 `route=` addresses are all `E9` stubs, none is an `FF 25` import
   thunk.** `route=` was introduced for the `FF 25` shape
   (`pin_consistency.py`, "ROUTING IS NOT IDENTITY": `__CxxThrowException@8`
   living at 0x00850600 and imported at 0x009F6D00). The five guarded CRT
   import pins cover that shape; no caller needs a 373rd.
2. **362 of the 372 are stubs `build_call_thunks()` already returns for their
   own route target**, so the resolver's candidate list is unchanged by the
   row. The other 10 route at the first hop of a longer `E9` chain whose
   ultimate body is the route target (`pin_consistency.Image.resolve` follows
   the chain). Net effect on `load_symbol_map`: none. The rows earn only the
   one-name-one-body exemption.
3. **No matched row is blocked on a callee with no row or pin.** Capstone
   disassembly of every matched row (173,473 rows, 168,221 `call rel32` sites
   resolved through the `E9` chain) reached 24,191 distinct call-target bodies
   and found **0** without a `functions.csv` row or a `symbols.csv` pin. The
   brief's premise — "matched rows whose callees have no symbols.csv row" —
   described the ledger before the last wave; it no longer selects a single
   row. What survives is weaker: 1,273 of those bodies (3,713 sites) carry only
   placeholder names, and they are naming work, not routing work —
   `??3/??2` at 0x00897670/0x00897640 (158/135 sites), printf 0x007FE780 (103),
   Lua 0x00990030, a container family at 0x007F01F0/0x007F0210.
4. **The `FF 25` gap scan finds only masked rows and C-level spellings.** 441
   sites in 193 matched rows call an `ff 25` thunk with no pin under the
   import directory's export spelling. Every one is either a `.lib` member row
   (masked compare by construction, so the displacement is never compared) or
   pinned under the C-level name the source really calls:
   `0x008542E0` is GetTickCount's import thunk and is pinned `_current_time`;
   `0x008793A0` is `clock`'s and is pinned `?StartStopwatch@@YAKXZ`. A
   `route=` row would add a *second* spelling, not a repair.
5. **Nothing is currently red for a rebuild to expose.**
   `full_gate_baseline.txt` holds only its header line (no known red rows), and
   a fresh-build sweep of the 721 sources whose files changed in the last four
   days rebuilt from scratch in this worktree (no `build/*.obj` existed, so no
   stale-object escape) and reported **0** failures.

## Ruled out (do not retry)

- `pin_consistency.py --delta` refuses an invented alias at a stub
  (`pin-on-other-identity`) — correct, and unchanged.
- `--candidates` reports 112 candidate-list violations (72 size-disagreement,
  39 divergent-bodies, 1 non-text-pin). All are template/IPL specialisations
  whose candidates carry several legitimate bodies; none is a caller whose
  callee is unnamed, so none is repairable by routing.
- 263 of the 264 catalogue "ILT oracle repair" renames leave the old name
  unresolvable. That is safe for these: every one is a `??_G`/`??1`/`UAEPAXI`
  spelling reached from a vtable `DIR32` slot, not from a source-level call.
  The 55 affected classes (2235 candidate sources) were rebuilt to check this
  and produced no failure in the sources that finished before this note.

## The nearest live sibling, for whoever takes this asset next

`tools/matched_caller.py` is the productive half of the same mechanic: it names
an anonymous body from byte-identical callers and **requires** the proposal's
pin to be at `T`, the body, or an ILT stub of it — i.e. it uses exactly the
route-versus-identity distinction this lane measured. It needs built objects,
so build the callers first.
