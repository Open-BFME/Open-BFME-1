# The ?bfme* / ?handle@Gen* / ??1*Member stand-in families (squad32)

Follow-on to `20261201-bfmeretailasciistring-releasebuffer.md`, which left these
three families as the dominant surviving blockers after the string sweep. Lane:
link-side naming only, no shim or shared-header edits.

## What the bytes and the ledger say

Every name in these families is a **spelling without a body**. `symbols.csv`
pins it at the address the call was byte-matched against — usually a five-byte
ILT stub in `0x1000..0x5B000`, sometimes the body itself — while the
`functions.csv` row *at that address* carries the name the tree really emits
there (its `object-symbol=` note where the row is a duplicate COMDAT instance).
So the call site is already right; only the name has nothing behind it, and
`link_check` reports `unresolved  ?bfme…` / `?handle@Gen…`.

## The working shape

One TU-local alias per stand-in, no code change, every row byte-identical:

```
#pragma comment(linker, "/alternatename:<link_check's unresolved spelling>=<the symbol the row's object defines>")
```

Rules measured this session:

* The **left** side must be pasted from `link_check`'s own
  `unresolved <mangled>` line. A wrong spelling is silently ignored.
* The **right** side is `link_check`'s / `alias_guard`'s idea of the row's
  definition, not a guess: `alias_guard.Judge().respell(name)` returns it and
  `Judge().verdict(name, target)` must say `ok` (alias and target are one body;
  ILT jumps are followed, so an alias onto the body is `ok` too).
* Prefer the **`?j_` row at the pinned address** when one exists: that is
  exactly the spelling retail's REL32 encodes, and it resolves where the body
  spelling can fail (0x000650B0, 0x00032C86). One alias per name still.
* A `?d_` dump body at the address is a legitimate target (`?d_00269c50`,
  `?d_003664a0`, `?d_0090df10` — three of the measured codegen walls).
* `tools/alias_guard.py --staged` is the gate: it fails a `wrong` alias and a
  newly declared `unknown` one. Never add a line to its baseline.

Landed: `0074f6681b` (78 aliases in `Common/MemberOffsetTailThunks.cpp`,
81 -> 5 unresolved), the ?bfme* batch of 10 units, and the ?bfme*/??1*Member
batch of 7 units. `hatch_counters` records each alias as a shadow
(non-enforced) alternatename; no baseline moved.

## What is left in the 143-unit sweep, and why an alias cannot fix it

* **`?handle@Gen000DD310`** — the body at 0x000DD310 is that TU's own
  `??1?$vector@UGen000DD310Entry@@…` COMDAT; no ledger row or pin locates that
  name, so the alias is unprovable (`alias_guard`: `unknown`). Needs a row/pin
  for the vector destructor at that address.
* **`?handle@Gen000E5E70`, `?handle@Gen000FD1D0`, `?handle@Gen00975020`** —
  their rows are duplicate COMDAT *instances*; the object symbol they carry is
  already named at another retail address (0x0020ACD0, 0x00960050), so an alias
  would collapse two retail bodies onto one target (`alias_guard`: `wrong`).
  Each needs its own object symbol (a per-TU distinct spelling), which is an
  identity decision on the row, not a link alias.
* **`?bfmeUnusedVirtual@TeamPrototype@@UAEXXZ`** and the eight
  **`?bfmeAptLivingWorldOn*@@YAXXZ`** callbacks of
  `GUI/GUICallbacks/Apt/AptLivingWorldUIRegisterCallbacks.cpp` have **no pin and
  no row** — their defining bodies are still unrecovered, so the repair is
  recovery plus a pin (the register function's matched bytes hold the REL32s),
  not an alias.
* **Census lag, not a defect**: `?bfmeStopCW@ParticleSystemManager` and
  `?bfmeLookupXB@BfmeGameXB` still print `unresolved` on some runs although the
  object carries a correct alias, because the 2026-11-29 census cannot read the
  target's object (22.7k ledger objects are reported stale). One earlier run
  cleared `?bfmeStopCW`, which is that object flipping in and out of the stale
  set. `link_check --refresh` needs `--refresh-compile` (a whole-tree build), so
  the check is deferred to the next published census.

## Handoff

Six of the units this lane touched
(`Common/BfmeConv2151`, `Common/BfmeConv2152`,
`Common/INI/AudioEventInfoDestructor`, `Common/Rva0058BD70CommandPointsCommand`,
`Common/MemberOffsetTailThunks`' ?handle neighbours and `Common/BfmeConv1937`)
are down to **one** line: `duplicate ??1BFMERetailAsciiString@@QAE@XZ`, i.e. the
per-TU dtor eviction of
`20261201-bfmeretailasciistring-releasebuffer.md`. They link the moment that
lands; nothing in this lane blocks them.

## The next slice, and how to enumerate it

`alias_guard`-style enumeration over the whole ledger (not just the
string-sweep units) finds **4,134 pinned `?bfme*` / `?handle@Gen*` names with no
definition in the census, 3,934 of which have a `functions.csv` row at their
pin** — i.e. they are all aliasable in principle. 1,900 of them have their
method stem written somewhere in `game/**/*.cpp`, which is what identifies the
referring TUs:

```
# 1. pinned-but-undefined lane names with a row at the pin
python3 -  # symbols.csv pins ^\?bfme|^\?handle@Gen, no strong/comdat entry in
           # build/link_census/link_index.pkl, and a functions.csv row at the pin
# 2. which TUs mention them (rg -l over game/ on the method stems)
# 3. link_check the top N by mention count, 3 shards -> the real unresolved set
# 4. Judge().respell + verdict ok -> the pragma block, one per TU
```

Pick the TUs where the lane's names are the *only* blockers (they link at once)
before the ones that are 20 blockers deep.
