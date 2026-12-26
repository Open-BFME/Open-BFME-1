# Object secondary vtables: VaSubobject is architecturally inapplicable

Base: `origin/master` `8378ac0ac93c1deec40333da396b60ed906a7ce1`.
Model: `mistral-5-0-flash`. Result: two blocked rows, no source or ledger repair
landed. This note preserves the focused test of the pattern landed for ProneUpdate
in `e4ae718980a6166ff99a4ee1b92aecc091536b25`.

## Hypothesis tested

Introduce an opaque `Va<VA>Subobject` intermediate base so MSVC spells Object's
secondary vtable with an address-encoding name accepted by `ENCODED_ADDRESS_RE`.
The ProneUpdate precedent works there because its bases are reconstruction-local
and its constructor has no retail-pinned base destructor calls or `$L`-pinned
funclets. Object does not satisfy those prerequisites.

## `??_7Object@@6BSnapshot@@@` — 0x0109EE44

`ObjectConstructor.cpp` already passes with
`class __declspec(novtable) Rva00C9EE44Snapshot : public Snapshot {};`; the RVA-
encoding name is accepted. The remaining reference is in `ObjectDestructor.cpp`.

The matched EH funclet `?dup_00C097A8@@YAXXZ` (`functions.csv:48589`) destroys the
Snapshot base at `this+0x60` through ILT `0x1C80` to `??1Snapshot@@UAE@XZ`.
Introducing `Va0109EE44Subobject` changed that call to
`??1Va0109EE44Subobject@@UAE@XZ`, which has no retail address or ledger row. The
measured build refused the unresolved call and reported the JMP relocation as
target `e9 b1 84 3f ff` versus compiled `e9 00 00 00 00`. The experiment was
reverted; the baseline line remains.

## `??_7Object@@6BThing@@@` — 0x0109EE58

Three independent blockers rule out the same edit:

1. `ObjectConstructor.cpp` has more than ten `uw_` funclets with `$L` pins; for
   example `uw_00c09615` is pinned to `$L20383` (`functions.csv:173333`). The
   hierarchy edit renumbered the labels and measured 10/11 functions failing with
   `byte evidence cannot tell them apart`. This is Wall A in
   `20261211-laneE-wave10-dir32-unowned.md` section 3.
2. `ObjectDestructor.cpp` calls `??1Thing@@MAE@XZ` through retail ILT `0x00029596`.
   That destructor is matched at `0x001320E0` from shipped `Thing.cpp`
   (`functions.csv:8570`), so the call target cannot be renamed.
3. The constructor TU's private `Thing` constructor
   `??0Thing@@QAE@PBVThingTemplate@@@Z` is matched at `0x001328C0` against the
   shipped `Thing.cpp` body (`functions.csv:5868`). Renaming the private view
   breaks that matched identity.

The experiment was reverted; the baseline line remains.

## Verification and remaining prerequisite

After reverting both experiments, the normal scoped build passed 13/13 matched
functions across the two TUs, 75 DIR32 references, and the body guard. It also
reported the pre-existing stale `$L18006` versus current `$L18005` ledger note for
`?dup_00C097A8@@YAXXZ`; that note is not a byte mismatch. `check_csv.py` passed.

Do not repeat this hierarchy rename. Further progress needs a canonical
secondary-vtable ownership/identity decision that preserves the retail-pinned
calls and funclet labels, not another per-TU placeholder base.

Compiler context: the normal MSVC 7.1 `./build.sh` path with each TU's existing
`/DNDEBUG /MD /EHsc` flags; `ObjectConstructor.cpp` additionally uses `/vd1` and
`/D_STLP_USE_STATIC_LIB`. No compiler flags, pins, baselines, or verifier rules
were changed.
